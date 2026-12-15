// ext/game/web/game_mutator_worker.mjs -- Sandboxed AGMP v1 live mutator engine.
// Runs in a zero-network Web Worker (browser) or directly as an ES module (Node/Bun E2E).
// Compiles live Alien (.aln) AGMP v1 code via alien_games_livec.wasm, audits the resulting
// Wasm 1.0 binary fail-closed, executes agmp_mutate(gen), and returns a verified AGOV v1 buffer.

const TE = new TextEncoder();

export class AgmpLiveEngine {
  constructor() {
    this.livecMod = null;
    this.ex = null;
    this.srcPtr = 0;
    this.srcCap = 0;
    this.outPtr = 0;
    this.outCap = 0;
    this.compileSeq = 0;
    this.activeMutInst = null;
    this.activeMutWasmBytes = 0;
  }

  async _spawnLivec() {
    const inst = await WebAssembly.instantiate(this.livecMod, {});
    this.ex = inst.exports;
    if (typeof this.ex.alien_lib_init === 'function') this.ex.alien_lib_init();
    this.srcCap = 16384;
    this.outCap = 65536;
    this.srcPtr = this.ex.alien_wasm_alloc(this.srcCap) >>> 0;
    this.outPtr = this.ex.alien_wasm_alloc(this.outCap) >>> 0;
    const memLen = this.ex.memory?.buffer?.byteLength ?? 0;
    if (!this.srcPtr || !this.outPtr ||
        this.srcPtr + this.srcCap > memLen || this.outPtr + this.outCap > memLen) {
      throw new Error('AgmpLiveEngine: livec slab allocation failed or out of bounds');
    }
  }

  async init(livecWasmBytes) {
    const mod = await WebAssembly.compile(livecWasmBytes);
    if (WebAssembly.Module.imports(mod).length !== 0) {
      throw new Error('alien_games_livec.wasm must have zero imports');
    }
    this.livecMod = mod;
    await this._spawnLivec();
    return this.ex.agmp_livec_version();
  }

  async compileSource(source) {
    if (!this.ex) throw new Error('AgmpLiveEngine not initialized');
    if (typeof source !== 'string') {
      return { ok: false, code: -2, error: 'Source must be a string' };
    }
    const mySeq = ++this.compileSeq;
    const t0 = performance.now();
    const srcBytes = TE.encode(source);
    if (srcBytes.byteLength === 0 || srcBytes.byteLength > this.srcCap) {
      return { ok: false, code: -2, error: 'Source empty or exceeds 16 KiB limit' };
    }
    let n;
    try {
      new Uint8Array(this.ex.memory.buffer, this.srcPtr, srcBytes.byteLength).set(srcBytes);
      n = this.ex.agmp_livec_compile(this.srcPtr, srcBytes.byteLength, this.outPtr, this.outCap);
    } catch (err) {
      await this._spawnLivec();
      return { ok: false, code: -1, error: `livec trapped & respawned: ${err.message || err}` };
    }
    if (n <= 0 || n > this.outCap) {
      return { ok: false, code: n > 0 ? -4 : n, error: `AGMP compile/audit rejected (rc=${n})` };
    }
    const wasmBytes = new Uint8Array(this.ex.memory.buffer, this.outPtr, n).slice();
    const tCompileMs = performance.now() - t0;
    let mod, inst;
    try {
      mod = await WebAssembly.compile(wasmBytes);
      if (WebAssembly.Module.imports(mod).length !== 0) {
        return { ok: false, code: -2, error: 'Compiled mutator must have zero imports' };
      }
      inst = await WebAssembly.instantiate(mod, {});
    } catch (err) {
      return { ok: false, code: -7, error: `Wasm compile/instantiate failed: ${err.message || err}` };
    }
    const tTotalMs = performance.now() - t0;
    if (mySeq !== this.compileSeq) {
      return { ok: false, code: -2, superseded: true, error: 'Superseded by newer compile' };
    }
    this.activeMutInst = inst;
    this.activeMutWasmBytes = wasmBytes.byteLength;
    return { ok: true, wasmBytes, compileMs: tCompileMs, totalMs: tTotalMs };
  }

  runActive(telemetry64, params64, gen) {
    if (!this.activeMutInst) return { ok: false, code: -3, agov: null };
    if (!telemetry64 || telemetry64.length < 64 || !params64 || params64.length < 64) {
      return { ok: false, code: -2, agov: null };
    }
    const t0 = performance.now();
    const ex = this.activeMutInst.exports;
    if (!ex || !ex.memory || typeof ex.agmp_mutate !== 'function' || ex.memory.buffer.byteLength < 6144) {
      return { ok: false, code: -7, agov: null };
    }
    const dv = new DataView(ex.memory.buffer);
    for (let i = 0; i < 64; i++) {
      dv.setFloat64(i * 8, Number.isFinite(telemetry64[i]) ? telemetry64[i] : 0, true);
      dv.setFloat64(512 + i * 8, Number.isFinite(params64[i]) ? params64[i] : 0, true);
    }
    let n;
    try {
      n = ex.agmp_mutate(gen >>> 0);
    } catch (_) {
      return { ok: false, code: -1, agov: null, runMs: performance.now() - t0 };
    }
    if (n < 528 || n > 2320 || 1024 + n > ex.memory.buffer.byteLength) {
      return { ok: false, code: n <= 0 ? n : -7, agov: null, runMs: performance.now() - t0 };
    }
    const agov = new Uint8Array(ex.memory.buffer, 1024, n).slice();
    const adv = new DataView(agov.buffer, agov.byteOffset, agov.byteLength);
    if (adv.getUint32(0, true) !== 0x564f4741 || adv.getUint16(4, true) !== 1) {
      return { ok: false, code: -7, agov: null, runMs: performance.now() - t0 };
    }
    return { ok: true, code: n, agov, runMs: performance.now() - t0 };
  }

  auditRawWasm(wasmBytes) {
    if (!this.ex) return -3;
    if (!(wasmBytes instanceof Uint8Array) || wasmBytes.byteLength === 0) return -2;
    if (wasmBytes.byteLength > this.outCap) return -4;
    try {
      new Uint8Array(this.ex.memory.buffer, this.outPtr, wasmBytes.byteLength).set(wasmBytes);
      return this.ex.agmp_livec_audit(this.outPtr, wasmBytes.byteLength);
    } catch (_) {
      return -1;
    }
  }
}

// Web Worker message handler (when loaded via `new Worker(..., { type: 'module' })`)
if (typeof self !== 'undefined' && typeof self.postMessage === 'function' && typeof window === 'undefined') {
  // Defense-in-depth: strip network APIs inside the mutator worker
  try {
    for (const k of ['fetch', 'XMLHttpRequest', 'WebSocket', 'EventSource', 'importScripts']) {
      if (k in self) Object.defineProperty(self, k, { value: undefined, writable: false, configurable: false });
    }
  } catch (_) {}

  const engine = new AgmpLiveEngine();
  self.onmessage = async (ev) => {
    const msg = ev.data || {};
    try {
      if (msg.type === 'init') {
        const ver = await engine.init(new Uint8Array(msg.livecBytes));
        self.postMessage({ type: 'init_ok', id: msg.id, version: ver });
      } else if (msg.type === 'compile') {
        const res = await engine.compileSource(msg.source || '');
        self.postMessage({
          type: 'compile_res',
          id: msg.id,
          ok: res.ok,
          code: res.code ?? 0,
          error: res.error || null,
          wasmBytesLen: res.wasmBytes ? res.wasmBytes.byteLength : 0,
          compileMs: res.compileMs ?? 0,
          totalMs: res.totalMs ?? 0,
        });
      } else if (msg.type === 'run') {
        const res = engine.runActive(msg.telemetry, msg.params, msg.gen >>> 0);
        if (res.ok && res.agov) {
          self.postMessage({ type: 'run_res', id: msg.id, epoch: msg.epoch, ok: true, agov: res.agov.buffer, runMs: res.runMs }, [res.agov.buffer]);
        } else {
          self.postMessage({ type: 'run_res', id: msg.id, epoch: msg.epoch, ok: false, code: res.code, runMs: res.runMs ?? 0 });
        }
      }
    } catch (err) {
      self.postMessage({ type: 'error', id: msg.id, error: String(err) });
    }
  };
}
