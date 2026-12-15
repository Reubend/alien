// tests/audio_rt/web_worklet_harness.mjs -- Node (V8) and Bun (JSC) functional & 10^6-quanta --trace-gc
// test harness for ext/audio_rt/web/{adsp_ring,adsp_processor,adsp_main}.mjs (design §§5.5, 5.6, 8.3, 8.5, 12).
import fs from "node:fs";
import { webcrypto } from "node:crypto";
import {
  ADSP_ERR_ARG,
  ADSP_ERR_FULL,
  ADSP_ERR_MALFORMED,
  ADSP_ERR_SLAB,
  ADSP_EV_STRIDE,
  ADSP_OK,
  EV_BANK,
  EV_BANK_COEF,
  EV_FLAG_HEAD,
  EV_FLAG_MEMBER,
  EV_FLAG_SINGLE,
  EV_PARAM,
  EV_PARAM_GROUP,
  GEN_MAX,
  GEN_MIN,
  MAX_REL_OFFSET,
  SharedRingProducer,
  UnsharedGrantProducer,
  writeEventRecord,
} from "../../ext/audio_rt/web/adsp_ring.mjs";
import { createAdspProcessorClass } from "../../ext/audio_rt/web/adsp_processor.mjs";
import { createAdspWorklet } from "../../ext/audio_rt/web/adsp_main.mjs";

if (!globalThis.crypto || !globalThis.crypto.subtle) {
  globalThis.crypto = webcrypto;
}

const engine = typeof Bun !== "undefined" ? `bun-${Bun.version}` : `node-${process.version}`;

function fail(name, msg) {
  console.error(`[FAIL] ${engine} ${name}: ${msg}`);
  process.exit(1);
}

function assert(name, cond, msg) {
  if (!cond) fail(name, msg);
}

function assertNear(name, got, want, tol, label) {
  if (!(Math.abs(got - want) <= tol)) {
    fail(name, `${label}: got=${got} want=${want} tol=${tol}`);
  }
}

function loadBundle(entry) {
  return {
    manifest: JSON.parse(fs.readFileSync(entry.manifest, "utf8")),
    wasmUnshared: new Uint8Array(fs.readFileSync(entry.unshared)),
    wasmShared: new Uint8Array(fs.readFileSync(entry.shared)),
  };
}

function makePortPair() {
  let closed = false;
  const makeSide = (otherRef) => {
    const q = [];
    let handler = null;
    let scheduled = false;
    const drain = () => {
      scheduled = false;
      while (!closed && handler && q.length > 0) {
        const data = q.shift();
        handler({ data });
      }
    };
    return {
      get onmessage() { return handler; },
      set onmessage(fn) {
        handler = fn;
        if (fn && q.length > 0 && !scheduled) {
          scheduled = true;
          queueMicrotask(drain);
        }
      },
      postMessage(data) {
        if (closed) return;
        otherRef()._enqueue(data);
      },
      _enqueue(data) {
        if (closed) return;
        q.push(data);
        if (handler && !scheduled) {
          scheduled = true;
          queueMicrotask(drain);
        }
      },
      close() { closed = true; },
      get isClosed() { return closed; },
    };
  };
  let b;
  const a = makeSide(() => b);
  b = makeSide(() => a);
  return [a, b];
}

class FakeTrack {
  constructor(sampleValue = 0.25, opts = {}, orderLog = null) {
    this.readyState = opts.readyState || "live";
    this.muted = Boolean(opts.muted);
    this._enabled = opts.enabled !== undefined ? Boolean(opts.enabled) : true;
    this.sampleValue = sampleValue;
    this._listeners = new Map();
    this.stopCalls = 0;
    this._orderLog = orderLog;
  }
  get enabled() { return this._enabled; }
  set enabled(v) {
    this._enabled = Boolean(v);
    if (this._orderLog) this._orderLog.push(`track.enabled=${this._enabled}`);
  }
  addEventListener(type, fn) {
    let set = this._listeners.get(type);
    if (!set) { set = new Set(); this._listeners.set(type, set); }
    set.add(fn);
  }
  removeEventListener(type, fn) {
    const set = this._listeners.get(type);
    if (set) set.delete(fn);
  }
  listenerCount() {
    let n = 0;
    for (const s of this._listeners.values()) n += s.size;
    return n;
  }
  emit(type) {
    const set = this._listeners.get(type);
    if (!set) return;
    for (const fn of Array.from(set)) fn({ type, target: this });
  }
  setMuted(v) {
    this.muted = Boolean(v);
    this.emit(this.muted ? "mute" : "unmute");
  }
  endTrack() {
    this.readyState = "ended";
    this.emit("ended");
  }
  stop() {
    if (this._orderLog) this._orderLog.push("track.stop");
    this.stopCalls++;
    this.readyState = "ended";
  }
}

class FakeAudioNode {
  constructor(kind, orderLog = null) {
    this.kind = kind;
    this.outgoing = [];
    this.incoming = new Map();
    this.channelCountMode = "max";
    this.channelCount = 2;
    this.channelInterpretation = "speakers";
    this.disconnected = false;
    this._orderLog = orderLog;
  }
  connect(dest, outIdx = 0, inIdx = 0) {
    if (this._orderLog && this.kind === "merger" && dest && dest.kind === "worklet") {
      this._orderLog.push("merger.connect");
    }
    this.outgoing.push({ dest, outIdx, inIdx });
    if (dest && typeof dest._addIncoming === "function") {
      dest._addIncoming(this, outIdx, inIdx);
    }
    return dest;
  }
  disconnect(dest) {
    if (this._orderLog && this.kind === "merger" && dest && dest.kind === "worklet") {
      this._orderLog.push("merger.disconnect");
    }
    if (!dest) {
      for (const e of this.outgoing) {
        if (e.dest && typeof e.dest._removeIncoming === "function") {
          e.dest._removeIncoming(this, e.inIdx);
        }
      }
      this.outgoing = [];
      this.disconnected = true;
      return;
    }
    this.outgoing = this.outgoing.filter((e) => {
      if (e.dest === dest) {
        if (typeof dest._removeIncoming === "function") dest._removeIncoming(this, e.inIdx);
        return false;
      }
      return true;
    });
  }
  _addIncoming(src, outIdx, inIdx) {
    this.incoming.set(inIdx, { src, outIdx });
  }
  _removeIncoming(src, inIdx) {
    const cur = this.incoming.get(inIdx);
    if (cur && cur.src === src) this.incoming.delete(inIdx);
  }
}

class FakeAudioContext {
  constructor(sampleRate = 48000, renderQuantumSize = 128, orderLog = null) {
    this.sampleRate = sampleRate;
    this.renderQuantumSize = renderQuantumSize;
    this.currentFrame = 0;
    this.state = "running";
    this.lastCreatedNode = null;
    this._orderLog = orderLog;
  }
  createGain() { return new FakeAudioNode("gain", this._orderLog); }
  createChannelSplitter(n) { const x = new FakeAudioNode("splitter", this._orderLog); x.n = n; return x; }
  createChannelMerger(n) { const x = new FakeAudioNode("merger", this._orderLog); x.n = n; return x; }
  createConstantSource() {
    const x = new FakeAudioNode("const", this._orderLog);
    x.offset = { value: 1 };
    x.started = false;
    x.stopped = false;
    x.start = () => {
      x.started = true;
      if (this._orderLog) this._orderLog.push("const.start");
    };
    x.stop = () => {
      x.stopped = true;
      if (this._orderLog) this._orderLog.push("const.stop");
    };
    return x;
  }
  createMediaStreamSource(stream) {
    const x = new FakeAudioNode("media", this._orderLog);
    x.stream = stream;
    x.track = stream.tracks[0];
    return x;
  }
  createWorkletNode(_name, opts, { rejectModuleClone = false, throwOther = null, deferDispose = null, dropDispose = false } = {}) {
    if (throwOther) throw throwOther;
    if (rejectModuleClone && opts.processorOptions && opts.processorOptions.wasmModule) {
      const e = new Error("cannot clone WebAssembly.Module");
      e.name = "DataCloneError";
      throw e;
    }
    const [mainPort, workletPort] = makePortPair();
    const Base = class { constructor() { this.port = workletPort; } };
    const ProcCls = createAdspProcessorClass(Base, () => this.sampleRate, () => this.currentFrame);
    const proc = new ProcCls(opts);
    if (dropDispose || deferDispose) {
      const orig = workletPort.onmessage;
      workletPort.onmessage = (ev) => {
        if (ev.data && ev.data.type === "dispose") {
          if (deferDispose) {
            deferDispose.release = () => orig(ev);
          }
          return;
        }
        orig(ev);
      };
    }
    const node = new FakeAudioNode("worklet", this._orderLog);
    node.port = mainPort;
    node.opts = opts;
    node.processor = proc;
    node.incomingByBus = new Map();
    node._addIncoming = (src, outIdx, inIdx) => {
      let arr = node.incomingByBus.get(inIdx);
      if (!arr) { arr = []; node.incomingByBus.set(inIdx, arr); }
      arr.push({ src, outIdx });
    };
    node._removeIncoming = (src, inIdx) => {
      const arr = node.incomingByBus.get(inIdx);
      if (!arr) return;
      node.incomingByBus.set(inIdx, arr.filter((e) => e.src !== src));
    };
    this.lastCreatedNode = node;
    return node;
  }
}

// Walk merger <- splitter <- gain <- media to read the REAL FakeTrack.sampleValue!
function traceMergerSampleValue(merger) {
  const sp = merger.incoming.get(0);
  const gn = sp && sp.src && sp.src.incoming.get(0);
  const md = gn && gn.src && gn.src.incoming.get(0);
  if (md && md.src && md.src.track) return md.src.track.sampleValue;
  return 0;
}

function renderCaptureBusFromMergers(mergers, capWidth, frames) {
  if (!mergers || mergers.length === 0) return [];
  const out = [];
  for (let c = 0; c < capWidth + 1; c++) out.push(new Float32Array(frames));
  for (const m of mergers) {
    const cSrcEntry = m.incoming.get(capWidth);
    const cSrc = cSrcEntry && cSrcEntry.src;
    const genVal = cSrc && cSrc.started && !cSrc.stopped ? cSrc.offset.value : 0;
    const sampleVal = traceMergerSampleValue(m);
    for (let c = 0; c < capWidth; c++) {
      for (let f = 0; f < frames; f++) out[c][f] += sampleVal;
    }
    for (let f = 0; f < frames; f++) out[capWidth][f] += genVal;
  }
  return out;
}

async function flushMicrotasks(n = 10) {
  for (let i = 0; i < n; i++) await Promise.resolve();
}

// Run a raw batch through the native Wasm `ring_push_n` export for exact differential parity.
function wasmNativePush(ex, manifest, events) {
  const dv = new DataView(ex.memory.buffer);
  const mb = manifest.wasm_offsets.mailbox >>> 0;
  for (let i = 0; i < events.length; i++) {
    const e = events[i];
    writeEventRecord(dv, mb + i * ADSP_EV_STRIDE, e.kind, e.flags, e.target, e.when, e.group, e.value);
  }
  return ex.ring_push_n(events.length) | 0;
}

async function runFunctional(spec) {
  const bGain = loadBundle(spec.gain_mix);
  const bGainR7 = loadBundle(spec.gain_mix_r7);
  const bGain64 = loadBundle(spec.gain_mix_64);
  const bBiq = loadBundle(spec.biquad8);
  const bWhole = loadBundle(spec.whole_bank);
  const bSynth = loadBundle(spec.synth64);
  const bTwoBus = loadBundle(spec.two_bus);
  const bDuplex = loadBundle(spec.duplex);

  // 1. Startup fail-closed checks: SHA mismatch, TOCTOU buffer mutation across async hash/compile,
  //    layout_hash mismatch, single-getter mutation (io_in, table_stage, bank_stage, ring overlap),
  //    64-frame kernel on 128-frame context, unsupported/non-integer sampleRate, DataCloneError fallback vs
  //    non-clone error, and failed-startup cleanup!
  {
    const ctx = new FakeAudioContext(48000, 128);
    // (a) SHA-256 mismatch
    const tampered = bGain.wasmUnshared.slice();
    tampered[tampered.length - 1] ^= 0x01;
    let err1 = "";
    try {
      await createAdspWorklet(ctx, bGain.manifest, { wasmUnshared: tampered }, {
        forceVariant: "unshared",
        createWorkletNode: (c, n, o) => c.createWorkletNode(n, o),
      });
    } catch (e) { err1 = String(e); }
    assert("startup_sha", err1.includes("SHA-256 mismatch"), `expected SHA mismatch, got: ${err1}`);

    // (b) TOCTOU mutation of caller buffer immediately after calling createAdspWorklet must NOT corrupt verified copy!
    const mutBuf = bGain.wasmUnshared.slice();
    const pMut = createAdspWorklet(ctx, bGain.manifest, { wasmUnshared: mutBuf }, {
      forceVariant: "unshared",
      createWorkletNode: (c, n, o) => c.createWorkletNode(n, o, { rejectModuleClone: true }),
    });
    mutBuf.fill(0); // wipe caller buffer immediately after call!
    const hMut = await pMut;
    assert("startup_private_copy", hMut.variant === "unshared", "private copy shields against caller mutation");
    await hMut.retire();

    // (c) Two valid builds with identical bus shape and different ring layouts -> LAYOUT_HASH mismatch!
    const badManifest = JSON.parse(JSON.stringify(bGain.manifest));
    badManifest.artifacts.wasm_unshared.sha256 = bGainR7.manifest.artifacts.wasm_unshared.sha256;
    let err2 = "";
    try {
      await createAdspWorklet(ctx, badManifest, { wasmUnshared: bGainR7.wasmUnshared }, {
        forceVariant: "unshared",
        createWorkletNode: (c, n, o) => c.createWorkletNode(n, o),
      });
    } catch (e) { err2 = String(e); }
    assert("startup_layout_hash", err2.includes("LAYOUT_HASH"), `expected LAYOUT_HASH, got: ${err2}`);
    assert("startup_fail_cleanup", ctx.lastCreatedNode.port.isClosed, "failed startup must close port");

    // (d) Single-getter mismatch BEFORE init: mutated io_in, bank_stage, table_stage, ring overlapping io_in!
    for (const [label, mutate, wantCode] of [
      ["bad_io_in", (m) => { m.wasm_offsets.io_in[0] += 4; }, "IO_IN_ADDR"],
      ["bad_table_stage", (m) => { m.wasm_offsets.table_stage[0] += 4; m.tables[0].stage_offset += 4; }, "TABLE_STAGE_ADDR"],
      ["bad_bank_stage", (m) => { m.wasm_offsets.bank_stage[0] += 8; }, "BANK_STAGE_ADDR"],
      ["bad_ring_io", (m) => { m.wasm_offsets.ring = m.wasm_offsets.io_in[0]; }, "LAYOUT_BOUNDS"],
      ["bad_hdr_off", (m) => { m.header_offsets.prod = 132; }, "LAYOUT_BOUNDS"],
    ]) {
      const mBad = JSON.parse(JSON.stringify(bWhole.manifest));
      mutate(mBad);
      let em = "";
      try {
        await createAdspWorklet(ctx, mBad, { wasmUnshared: bWhole.wasmUnshared }, {
          forceVariant: "unshared",
          createWorkletNode: (c, n, o) => c.createWorkletNode(n, o),
        });
      } catch (e) { em = String(e); }
      assert(label, em.includes(wantCode), `${label}: expected ${wantCode}, got ${em}`);
    }

    // (e) 64-frame kernel on 128-frame context MUST fail closed even if caller passes smaller option!
    let err3 = "";
    try {
      await createAdspWorklet(ctx, bGain64.manifest, { wasmUnshared: bGain64.wasmUnshared }, {
        forceVariant: "unshared",
        renderQuantumSize: 64, // context is 128 -> must prefer context quantum!
        createWorkletNode: (c, n, o) => c.createWorkletNode(n, o),
      });
    } catch (e) { err3 = String(e); }
    assert("startup_quantum_64", err3.includes("QUANTUM_SIZE"), `expected QUANTUM_SIZE, got: ${err3}`);

    // Direct processor instantiation with bad sampleRate (12345) outputs silence while alive.
    const [mp, wp] = makePortPair();
    const ProcCls = createAdspProcessorClass(class { constructor() { this.port = wp; } }, () => 12345, () => 0);
    const badProc = new ProcCls({
      processorOptions: { manifest: bGain.manifest, variant: "unshared", wasmBytes: bGain.wasmUnshared, renderQuantumSize: 128 },
    });
    const sOut = [[new Float32Array(128).fill(9.0), new Float32Array(128).fill(9.0)]];
    assert("startup_bad_sr_silence", badProc.process([], sOut, {}) === true && sOut[0][0][0] === 0, "failed proc zeroes output");
    mp.close();

    // (f) Non-DataCloneError MUST NOT trigger bytes fallback!
    let calls = 0;
    let errOther = "";
    try {
      await createAdspWorklet(ctx, bGain.manifest, { wasmUnshared: bGain.wasmUnshared }, {
        forceVariant: "unshared",
        createWorkletNode: (c, n, o) => {
          calls++;
          const e = new Error("NotSupported");
          e.name = "NotSupportedError";
          return c.createWorkletNode(n, o, { throwOther: e });
        },
      });
    } catch (e) { errOther = String(e); }
    assert("startup_no_fallback_other", calls === 1 && errOther.includes("NotSupported"), "only DataCloneError falls back");
  }

  // 2. `_applySetup` valid (setupParams + setupTables + setupBanks) AND oversized/non-integer rejection
  //    leaving adjacent linear memory untouched!
  {
    const ctx = new FakeAudioContext(48000, 128);
    const goodCoeffs = [1, 0, 0, 0, 0, 1, 0, 0, 0, 0];
    const goodTable = new Float32Array(16).fill(0.5);
    const hGood = await createAdspWorklet(ctx, bWhole.manifest, { wasmUnshared: bWhole.wasmUnshared }, {
      forceVariant: "unshared",
      setupTables: [{ id: 0, values: goodTable }],
      setupBanks: [{ id: 0, coeffs: goodCoeffs }],
      createWorkletNode: (c, n, o) => c.createWorkletNode(n, o),
    });
    assert("setup_valid_ok", hGood.variant === "unshared", "valid setupTables + setupBanks succeeded");
    await hGood.retire();

    // Oversized table array (length 32 > declared 16) MUST fail BEFORE writing linear memory!
    const [mp, wp] = makePortPair();
    const ProcCls = createAdspProcessorClass(class { constructor() { this.port = wp; } }, () => 48000, () => 0);
    const msgs = [];
    mp.onmessage = (ev) => msgs.push(ev.data);
    // Verify via a direct WebAssembly.Module instance that oversized setup rejects cleanly and writes 0 staging bytes.
    const rawMod = new WebAssembly.Module(bWhole.wasmUnshared);
    const badSetupProc = new ProcCls({
      processorOptions: {
        manifest: bWhole.manifest,
        variant: "unshared",
        wasmModule: rawMod,
        renderQuantumSize: 128,
        setupTables: [{ id: 0, values: new Float32Array(32).fill(99.0) }],
      },
    });
    await flushMicrotasks();
    assert("setup_oversize_table_rej", !badSetupProc._ready && msgs.some((x) => x.type === "error" && x.code === "SETUP_TABLE"), "oversized table rejected");

    // Non-integer id (1.5 or 2^32) MUST NOT silently alias id 0!
    msgs.length = 0;
    new ProcCls({
      processorOptions: {
        manifest: bGain.manifest,
        variant: "unshared",
        wasmBytes: bGain.wasmUnshared,
        renderQuantumSize: 128,
        setupParams: [{ id: 4294967296, value: 0.25 }],
      },
    });
    await flushMicrotasks();
    assert("setup_alias_id_rej", msgs.some((x) => x.type === "error" && x.code === "SETUP_PARAM"), "2^32 id rejected");
    mp.close();
  }

  // 3. Output-only synth (`adsp_w3_synth64`) + Two-bus asymmetric kernel (manifest-driven `buses`, contradicting
  //    caller layout rejected!).
  {
    const ctx = new FakeAudioContext(48000, 128);
    const h = await createAdspWorklet(ctx, bSynth.manifest, { wasmShared: bSynth.wasmShared, wasmUnshared: bSynth.wasmUnshared }, {
      crossOriginIsolated: true,
      createWorkletNode: (c, n, o) => c.createWorkletNode(n, o),
    });
    assert("synth_no_inputs", h.node.opts.numberOfInputs === 0 && !("channelCount" in h.node.opts) && h.inputGains.length === 0, "output-only synth");
    const out = [[new Float32Array(128), new Float32Array(128)]];
    h.node.processor.process([], out, {});
    let maxAbs = 0;
    for (let i = 0; i < 128; i++) maxAbs = Math.max(maxAbs, Math.abs(out[0][0][i]));
    assert("synth_audible", maxAbs > 0.001 && Number.isFinite(maxAbs), "synth audible");
    await h.retire();

    // Two-bus kernel loads WITHOUT caller busLayout because `manifest.buses` declares [1, 6]!
    const h2 = await createAdspWorklet(ctx, bTwoBus.manifest, { wasmUnshared: bTwoBus.wasmUnshared }, {
      forceVariant: "unshared",
      createWorkletNode: (c, n, o) => c.createWorkletNode(n, o),
    });
    assert("twobus_from_manifest", h2.inputGains[0].channelCount === 1 && h2.inputGains[1].channelCount === 6, "manifest buses");
    const in0 = [new Float32Array(128).fill(1.0)];
    const in1 = Array.from({ length: 6 }, (_, c) => new Float32Array(128).fill(c + 2));
    const out2 = [[new Float32Array(128)], Array.from({ length: 6 }, () => new Float32Array(128))];
    h2.node.processor.process([in0, in1], out2, {});
    assertNear("twobus_b0", out2[0][0][0], 0.5, 1e-6, "mono bus");
    for (let c = 0; c < 6; c++) assertNear("twobus_b1", out2[1][c][0], (c + 2) * 0.25, 1e-6, `6ch lane ${c}`);
    await h2.retire();

    // Contradictory caller busLayout rejected!
    let errBus = "";
    try {
      await createAdspWorklet(ctx, bTwoBus.manifest, { wasmUnshared: bTwoBus.wasmUnshared }, {
        forceVariant: "unshared",
        busLayout: { inputs: [{ kind: "audio", width: 7 }], outputs: [{ kind: "audio", width: 7 }] },
        createWorkletNode: (c, n, o) => c.createWorkletNode(n, o),
      });
    } catch (e) { errBus = String(e); }
    assert("twobus_reject_contradict", errBus.includes("disagree with caller busLayout"), `expected bus mismatch, got ${errBus}`);
  }

  // 4. SharedRingProducer vs native Wasm `ring_push_n` DIFFERENTIAL CONFORMANCE across identical batches:
  //    EV_PARAM, EV_PARAM_GROUP (incl. gr=1 & multi-param), partial bank, whole-bank-only rejecting 1 section,
  //    group=0 & group=G+1 followed by valid unit, decreasing/dup bank index, NaN/Inf admissible, null member &
  //    BigInt value rejected cleanly without throwing or writing slab!
  {
    const ctx = new FakeAudioContext(48000, 128);
    // (a) Partial-bank conformance (`biquad8`)
    const hJs = await createAdspWorklet(ctx, bBiq.manifest, { wasmShared: bBiq.wasmShared }, {
      crossOriginIsolated: true, forceVariant: "shared", createWorkletNode: (c, n, o) => c.createWorkletNode(n, o),
    });
    const instNative = new WebAssembly.Instance(new WebAssembly.Module(bBiq.wasmUnshared));
    const exNat = instNative.exports;
    assert("nat_biq_init", exNat.init(48000) === 0, "native biquad init");

    const mkSec = (base, wh) => [
      { kind: EV_BANK, flags: EV_FLAG_HEAD, target: 0, when: wh, group: 6, value: 0 },
      { kind: EV_BANK_COEF, flags: EV_FLAG_MEMBER, target: base + 0, when: wh, group: 0, value: 1.0 },
      { kind: EV_BANK_COEF, flags: EV_FLAG_MEMBER, target: base + 1, when: wh, group: 0, value: 0.0 },
      { kind: EV_BANK_COEF, flags: EV_FLAG_MEMBER, target: base + 2, when: wh, group: 0, value: 0.0 },
      { kind: EV_BANK_COEF, flags: EV_FLAG_MEMBER, target: base + 3, when: wh, group: 0, value: 0.0 },
      { kind: EV_BANK_COEF, flags: EV_FLAG_MEMBER, target: base + 4, when: wh, group: 0, value: 0.0 },
    ];
    const goodBank = mkSec(0, 4);
    const dupIdx = mkSec(0, 4); dupIdx[2].target = 0;
    const decIdx = mkSec(5, 4); decIdx[2].target = 4;
    const splitSec = mkSec(0, 4).slice(0, 4); splitSec[0].group = 4;
    const badFinal = mkSec(0, 4); badFinal[5].when = 9;
    const grp0Follow = [{ kind: EV_BANK, flags: EV_FLAG_HEAD, target: 0, when: 4, group: 0, value: 0 }, ...mkSec(0, 4)];
    const grpOver = [{ kind: EV_BANK, flags: EV_FLAG_HEAD, target: 0, when: 4, group: bBiq.manifest.group_cap + 1, value: 0 }, ...mkSec(0, 4)];
    const nanBank = mkSec(0, 8); nanBank[1].value = Number.NaN; // grammar-valid, kernel rejects at validate!

    for (const [tag, batch] of [
      ["goodBank", goodBank], ["dupIdx", dupIdx], ["decIdx", decIdx], ["splitSec", splitSec],
      ["badFinal", badFinal], ["grp0Follow", grp0Follow], ["grpOver", grpOver], ["nanBank", nanBank],
    ]) {
      const rJs = hJs.producer.pushBatch(batch);
      const rNat = wasmNativePush(exNat, bBiq.manifest, batch);
      assert(`diff_biq_${tag}`, rJs === rNat, `${tag}: js=${rJs} native=${rNat}`);
    }
    // Null member & BigInt value must return MALFORMED without throwing or mutating ring!
    const ringOff = bBiq.manifest.wasm_offsets.ring;
    const snapBefore = new Uint8Array(hJs.node.processor._memBuf.slice(ringOff, ringOff + 192));
    assert("null_member_rej", hJs.producer.pushBatch([goodBank[0], null]) === ADSP_ERR_MALFORMED, "null member rejected");
    const bigBatch = goodBank.map((e) => ({ ...e }));
    bigBatch[0].value = 1n;
    assert("bigint_val_rej", hJs.producer.pushBatch(bigBatch) === ADSP_ERR_MALFORMED, "BigInt value rejected");
    const snapAfter = new Uint8Array(hJs.node.processor._memBuf.slice(ringOff, ringOff + 192));
    assert("no_slab_write_on_rej", snapBefore.every((v, i) => v === snapAfter[i]), "rejection must not write ring");
    await hJs.retire();

    // (b) Whole-bank-only (`partial: false`) rejects stable 1-section group on BOTH JS and native Wasm!
    const hW = await createAdspWorklet(ctx, bWhole.manifest, { wasmShared: bWhole.wasmShared }, {
      crossOriginIsolated: true, forceVariant: "shared", createWorkletNode: (c, n, o) => c.createWorkletNode(n, o),
    });
    const exW = new WebAssembly.Instance(new WebAssembly.Module(bWhole.wasmUnshared)).exports;
    assert("nat_whole_init", exW.init(48000) === 0, "native whole init");
    const oneSecOnWhole = mkSec(0, 0); // covers only 0..4, omits 5..9!
    assert("whole_rejects_partial", hW.producer.pushBatch(oneSecOnWhole) === ADSP_ERR_MALFORMED && wasmNativePush(exW, bWhole.manifest, oneSecOnWhole) === ADSP_ERR_MALFORMED, "whole-only rejects partial");
    const fullWhole = [
      { kind: EV_BANK, flags: EV_FLAG_HEAD, target: 0, when: 0, group: 11, value: 0 },
      ...Array.from({ length: 10 }, (_, j) => ({
        kind: EV_BANK_COEF, flags: EV_FLAG_MEMBER, target: j, when: 0, group: 0, value: j % 5 === 0 ? 0.5 : 0.0,
      })),
    ];
    assert("whole_accepts_full", hW.producer.pushBatch(fullWhole) === ADSP_OK && wasmNativePush(exW, bWhole.manifest, fullWhole) === ADSP_OK, "whole-only accepts full");
    const wIn = [[new Float32Array(128).fill(1.0)]];
    const wOut = [[new Float32Array(128)]];
    hW.node.processor.process(wIn, wOut, {});
    // Two cascaded biquad sections with b0=0.5 each -> gain = 0.25!
    assertNear("whole_bank_applied", wOut[0][0][0], 0.25, 1e-6, "whole bank updated active coefficients");
    await hW.retire();

    // (c) `EV_PARAM_GROUP` (gr=1 & multi-param) + ring wraparound + stopped `position() === -1` on `gain_mix`!
    const hg = await createAdspWorklet(ctx, bGain.manifest, { wasmShared: bGain.wasmShared }, {
      crossOriginIsolated: true, forceVariant: "shared", createWorkletNode: (c, n, o) => c.createWorkletNode(n, o),
    });
    const exG = new WebAssembly.Instance(new WebAssembly.Module(bGain.wasmUnshared)).exports;
    exG.init(48000);
    const pgBatch = [
      { kind: EV_PARAM_GROUP, flags: EV_FLAG_HEAD, target: 0, when: 2, group: 3, value: 0 },
      { kind: EV_PARAM, flags: EV_FLAG_MEMBER, target: 0, when: 2, group: 0, value: 0.25 },
      { kind: EV_PARAM, flags: EV_FLAG_MEMBER, target: 1, when: 2, group: 0, value: 0.75 },
    ];
    const pg1 = [{ kind: EV_PARAM_GROUP, flags: EV_FLAG_HEAD, target: 0, when: 2, group: 1, value: 0 }];
    assert("diff_pg3", hg.producer.pushBatch(pgBatch) === ADSP_OK && wasmNativePush(exG, bGain.manifest, pgBatch) === ADSP_OK, "PARAM_GROUP 3");
    assert("diff_pg1", hg.producer.pushBatch(pg1) === ADSP_OK && wasmNativePush(exG, bGain.manifest, pg1) === ADSP_OK, "PARAM_GROUP 1");
    const gIn = [[new Float32Array(128).fill(1.0), new Float32Array(128).fill(1.0)]];
    const gOut = [[new Float32Array(128), new Float32Array(128)]];
    hg.node.processor.process(gIn, gOut, {});
    assertNear("pg3_ch0", gOut[0][0][2], 0.25, 1e-6, "param group ch0");
    assertNear("pg3_ch1", gOut[0][1][2], 0.75, 1e-6, "param group ch1");
    hg.producer.stop();
    assert("shared_pos_stopped", hg.producer.position() === -1, "stopped position() returns -1");
    await hg.retire();
  }

  // 5. Unshared single-grant protocol: invalid maxQueuedUnits throws, real grant depletion & multi-record drop,
  //    EV_PARAM_GROUP stamps all members at head's when, lead unchanged on kernel negative status AND failed
  //    ring_push_n, null/BigInt/OOB/decreasing answers release grant (verified by grantsReceived++!), and
  //    nonzero eff wrapping `(pos + eff) >>> 0` across 2^32!
  {
    assert("bad_queue_nan", (() => { try { new UnsharedGrantProducer({}, bGain.manifest, { maxQueuedUnits: NaN }); return false; } catch (_) { return true; } })(), "NaN queue cap throws");
    assert("bad_queue_inf", (() => { try { new UnsharedGrantProducer({}, bGain.manifest, { maxQueuedUnits: Infinity }); return false; } catch (_) { return true; } })(), "Inf queue cap throws");

    const ctx = new FakeAudioContext(48000, 128);
    const h = await createAdspWorklet(ctx, bGain.manifest, { wasmUnshared: bGain.wasmUnshared }, {
      forceVariant: "unshared",
      maxQueuedUnits: 2,
      createWorkletNode: (c, n, o) => c.createWorkletNode(n, o),
    });
    await flushMicrotasks();
    assert("unshared_init_grant", h.producer.grantsReceived === 1 && h.producer.hasGrant, "1 initial grant");

    // Enqueue EV_PARAM_GROUP with offset=200 (consumes grant -> re-granted!).
    assert("unshared_pg_enq", h.producer.enqueueUnit([
      { kind: EV_PARAM_GROUP, flags: EV_FLAG_HEAD, target: 0, offset: 200, group: 3, value: 0 },
      { kind: EV_PARAM, flags: EV_FLAG_MEMBER, target: 0, offset: 200, group: 0, value: 0.25 },
      { kind: EV_PARAM, flags: EV_FLAG_MEMBER, target: 1, offset: 200, group: 0, value: 0.5 },
    ]) === ADSP_OK, "enqueue PARAM_GROUP");
    await flushMicrotasks();
    assert("unshared_lead_200", h.node.processor._lead === 200 && h.producer.grantsReceived === 2, "lead=200 & re-granted");

    // Inject NEGATIVE KERNEL STATUS (`ex.process` returns -2): lead MUST stay 200 and kernelErrors === 1!
    const origProc = h.node.processor._ex.process;
    h.node.processor._ex = { ...h.node.processor._ex, process: () => -2 };
    const in1 = [[new Float32Array(128).fill(1.0), new Float32Array(128).fill(1.0)]];
    const out1 = [[new Float32Array(128).fill(9.0), new Float32Array(128).fill(9.0)]];
    h.node.processor.process(in1, out1, {});
    assert("unshared_kern_rej", h.node.processor.kernelErrors === 1 && h.node.processor._lead === 200 && out1[0][0][0] === 0, "kernel rejection keeps lead=200 & zeroes out");
    h.node.processor._ex = { ...h.node.processor._ex, process: origProc };

    // Immediate event raised to eff=200, then 2 valid quanta apply both at frame 200 (0.75 on ch0, 0.5 on ch1).
    assert("unshared_enq2", h.producer.enqueueUnit([
      { kind: EV_PARAM, flags: EV_FLAG_SINGLE, target: 0, offset: 0, group: 0, value: 0.75 },
    ]) === ADSP_OK, "enqueue raised immediate");
    await flushMicrotasks();
    assert("unshared_raised", h.node.processor.raisedStamps === 1, "raisedStamps===1");
    h.node.processor.process(in1, out1, {});
    h.node.processor.process(in1, out1, {});
    assertNear("unshared_pg_ch0", out1[0][0][127], 0.75, 1e-5, "ch0 raised event");
    assertNear("unshared_pg_ch1", out1[0][1][127], 0.5, 1e-5, "ch1 group member");

    // Malformed answers (null member, BigInt, OOB offset, decreasing offset) MUST release grant and increment grantsReceived!
    for (const badEvs of [
      [{ kind: EV_PARAM_GROUP, flags: EV_FLAG_HEAD, target: 0, offset: 0, group: 2, value: 0 }, null],
      [{ kind: EV_PARAM, flags: EV_FLAG_SINGLE, target: 0, offset: 0, group: 0, value: 1n }],
      [{ kind: EV_PARAM, flags: EV_FLAG_SINGLE, target: 0, offset: MAX_REL_OFFSET, group: 0, value: 0.5 }],
      [
        { kind: EV_PARAM, flags: EV_FLAG_SINGLE, target: 0, offset: 10, group: 0, value: 0.5 },
        { kind: EV_PARAM, flags: EV_FLAG_SINGLE, target: 0, offset: 5, group: 0, value: 0.5 },
      ],
    ]) {
      const gBefore = h.producer.grantsReceived;
      h.producer.hasGrant = false;
      h.node.port.postMessage({ type: "answer", events: badEvs });
      await flushMicrotasks();
      assert("unshared_bad_regrant", h.producer.grantsReceived === gBefore + 1 && h.producer.hasGrant, "rejected answer must re-grant");
    }

    // Failed `ring_push_n` MUST leave `_lead` unchanged!
    const origPush = h.node.processor._ex.ring_push_n;
    h.node.processor._ex = { ...h.node.processor._ex, ring_push_n: () => ADSP_ERR_FULL };
    h.producer.enqueueUnit([{ kind: EV_PARAM, flags: EV_FLAG_SINGLE, target: 0, offset: 50, group: 0, value: 0.5 }]);
    await flushMicrotasks();
    assert("unshared_push_fail_lead", h.node.processor._lead === 0, "failed ring_push_n must not commit lead");
    h.node.processor._ex = { ...h.node.processor._ex, ring_push_n: origPush };

    // Nonzero `eff = 80` wrapping `(pos + eff) >>> 0` across 2^32 (`pos = 0xffffffc0 -> when = 0x10`)!
    const posIdx = ((bGain.manifest.slab_offset >>> 0) + (bGain.manifest.header_offsets.pos >>> 0)) >>> 2;
    const hdrU32 = new Uint32Array(h.node.processor._memBuf);
    hdrU32[posIdx] = 0xffffffc0 >>> 0;
    h.producer.enqueueUnit([{ kind: EV_PARAM, flags: EV_FLAG_SINGLE, target: 0, offset: 80, group: 0, value: 0.125 }]);
    await flushMicrotasks();
    h.node.processor.process(in1, out1, {});
    assertNear("unshared_wrap_before", out1[0][0][79], 0.75, 1e-5, "before wrapped frame 80");
    assertNear("unshared_wrap_after", out1[0][0][80], 0.125, 1e-5, "at wrapped frame 80");

    // Natural grant depletion by saturating ring + multi-record unit overflow drop!
    const gCap = bGain.manifest.group_cap;
    const rCap = bGain.manifest.ring_cap;
    for (let k = 0; k < rCap / gCap; k++) {
      const grp = [
        { kind: EV_PARAM_GROUP, flags: EV_FLAG_HEAD, target: 0, offset: 0, group: gCap, value: 0 },
        ...Array.from({ length: gCap - 1 }, () => ({
          kind: EV_PARAM, flags: EV_FLAG_MEMBER, target: 0, offset: 0, group: 0, value: 0.5,
        })),
      ];
      h.producer.enqueueUnit(grp);
      await flushMicrotasks();
    }
    assert("unshared_depleted_no_grant", !h.producer.hasGrant, "ring full -> processor withholds grant");
    const grantsBeforeDrain = h.producer.grantsReceived;
    const u3 = [
      { kind: EV_PARAM_GROUP, flags: EV_FLAG_HEAD, target: 0, offset: 0, group: 3, value: 0 },
      { kind: EV_PARAM, flags: EV_FLAG_MEMBER, target: 0, offset: 0, group: 0, value: 0.5 },
      { kind: EV_PARAM, flags: EV_FLAG_MEMBER, target: 1, offset: 0, group: 0, value: 0.5 },
    ];
    assert("unshared_q1", h.producer.enqueueUnit(u3) === ADSP_OK, "queue slot 1");
    assert("unshared_q2", h.producer.enqueueUnit(u3) === ADSP_OK, "queue slot 2");
    assert("unshared_q3_drop", h.producer.enqueueUnit(u3) === ADSP_ERR_FULL && h.producer.droppedUnits === 1, "whole multi-record unit dropped");
    // Process drains ring and automatically posts next grant (strictly advancing grantsReceived)!
    h.node.processor.process(in1, out1, {});
    await flushMicrotasks();
    assert("unshared_regranted_after_drain", h.producer.grantsReceived > grantsBeforeDrain, "drain frees ring & re-grants");
    await h.retire();
  }

  // 6. Retirement: concurrent single-flight retire(), 2-point probe ("quiescent" vs "no_progress" in suspended
  //    context), post-ack quantum touches 0 slab bytes, and timeout retains node!
  {
    const ctx = new FakeAudioContext(48000, 128);
    const h = await createAdspWorklet(ctx, bGain.manifest, { wasmUnshared: bGain.wasmUnshared }, {
      forceVariant: "unshared",
      createWorkletNode: (c, n, o) => c.createWorkletNode(n, o),
    });
    const proc = h.node.processor;
    const out = [[new Float32Array(128), new Float32Array(128)]];
    proc.process([[new Float32Array(128).fill(0.5), new Float32Array(128).fill(0.5)]], out, {});
    ctx.currentFrame += 128;
    const slabSnap = new Uint8Array(proc._memBuf.slice(0));

    // Concurrent retire() calls share one flight! Advance frame during probe interval -> "quiescent"!
    setTimeout(() => { ctx.currentFrame += 128; }, 2);
    const [r1, r2] = await Promise.all([
      h.retire({ runProbe: true, probeIntervalMs: 10 }),
      h.retire({ runProbe: true, probeIntervalMs: 10 }),
    ]);
    assert("retire_single_flight", r1 === r2 && r1.ok && r1.acked && r1.probe.status === "quiescent", `expected quiescent, got ${JSON.stringify(r1.probe)}`);
    assert("post_ack_false", proc.process([], out, {}) === false && proc.postDisposeProcessCalls === 1, "post-ack false");
    const slabAfter = new Uint8Array(proc._memBuf);
    assert("post_ack_slab_zero_diff", slabSnap.every((v, i) => v === slabAfter[i]), "slab untouched after ack");

    // Suspended context (currentFrame never advances during probe) -> probe reports "no_progress"!
    const hSusp = await createAdspWorklet(ctx, bGain.manifest, { wasmUnshared: bGain.wasmUnshared }, {
      forceVariant: "unshared",
      createWorkletNode: (c, n, o) => c.createWorkletNode(n, o),
    });
    const rSusp = await hSusp.retire({ runProbe: true, probeIntervalMs: 5 });
    assert("retire_suspended_probe", rSusp.ok && rSusp.probe.status === "no_progress", `expected no_progress, got ${JSON.stringify(rSusp.probe)}`);

    // Post-ack quantum invoked between the 2 diagnostic probes -> probe reports "invoked_after_ack" with 0 kernel calls!
    const hInv = await createAdspWorklet(ctx, bGain.manifest, { wasmUnshared: bGain.wasmUnshared }, {
      forceVariant: "unshared",
      createWorkletNode: (c, n, o) => c.createWorkletNode(n, o),
    });
    const invProc = hInv.node.processor;
    const invSnap = new Uint8Array(invProc._memBuf.slice(0));
    setTimeout(() => { invProc.process([], out, {}); }, 2);
    const rInv = await hInv.retire({ runProbe: true, probeIntervalMs: 12 });
    assert("retire_invoked_after_ack_probe", rInv.ok && rInv.probe.status === "invoked_after_ack" && invProc.kernelCalls === 0, `expected invoked_after_ack, got ${JSON.stringify(rInv.probe)}`);
    assert("retire_invoked_slab_untouched", invSnap.every((v, i) => v === new Uint8Array(invProc._memBuf)[i]), "slab untouched during invoked_after_ack");

    // Missing ack timeout retains node reference.
    const hDrop = await createAdspWorklet(ctx, bGain.manifest, { wasmUnshared: bGain.wasmUnshared }, {
      forceVariant: "unshared",
      createWorkletNode: (c, n, o) => c.createWorkletNode(n, o, { dropDispose: true }),
    });
    const rDrop = await hDrop.retire({ timeoutMs: 25 });
    assert("retire_timeout_retains", !rDrop.ok && hDrop.retainedOnTimeout && hDrop.node !== null, "timeout retains ref");
  }

  // 7. §8.5 Capture-Generation Controller FULL MATRIX (real track samples, chain-local ordering log,
  //    connected-from-first-render, silent vs muted, absent->immediate-event exact frame, all 3 swap orders
  //    incl. simultaneous & real-chain overlap, mid-quantum marker transition, reconnect(), disabled attach,
  //    current-track ended, attach while old node disposal ack is genuinely PENDING, repeated live replacement,
  //    same-node replaceNode rejected, GEN_MAX single-flight exhaustion, and zero leaked chain refs!).
  {
    const orderLog = [];
    const ctx = new FakeAudioContext(48000, 128, orderLog);
    let genExhaustCount = 0;
    const mkDuplex = (extra = {}) => createAdspWorklet(ctx, bDuplex.manifest, { wasmUnshared: bDuplex.wasmUnshared }, {
      forceVariant: "unshared",
      createMediaStream: (t) => ({ tracks: [t] }),
      onGenerationExhausted: () => { genExhaustCount++; },
      createWorkletNode: (c, n, o) => c.createWorkletNode(n, o, extra.nodeOpts || {}),
      ...extra,
    });

    // (a) Capture connected from first render: frame 0 = 0.0, frames 1..127 = 1.0, next quantum all 1.0!
    const h0 = await mkDuplex();
    const t0 = new FakeTrack(0.0, {}, orderLog); // truly silent (0.0) live track!
    orderLog.length = 0;
    h0.captureController.attach(t0);
    // Verify chain-local ordering: const.start BEFORE merger.connect!
    const iStart = orderLog.indexOf("const.start");
    const iConn = orderLog.indexOf("merger.connect");
    assert("cap_order_start_before_conn", iStart >= 0 && iConn > iStart, `ordering violated: ${orderLog}`);

    const runDuplex = (nodeObj, customMergers = null, farVal = 0.5) => {
      const mergers = customMergers !== null
        ? customMergers
        : (nodeObj.incomingByBus.get(0) || []).map((e) => e.src);
      const capIn = renderCaptureBusFromMergers(mergers, 1, 128);
      const farIn = [new Float32Array(128).fill(farVal)];
      const out = [[new Float32Array(128)], [new Float32Array(128)]];
      nodeObj.processor.process([capIn, farIn], out, {});
      // speaker = g_spk * far_end + g_cap * capture; send = capture_valid!
      return { spk: out[0][0], val: out[1][0] };
    };
    const r0a = runDuplex(h0.node, null, 0.0);
    assert("cap_first_render_connected", r0a.val[0] === 0 && r0a.val[1] === 1 && r0a.val[127] === 1 && r0a.spk[0] === 0, "connected from first render (silent 0.0)");
    const r0b = runDuplex(h0.node, null, 0.0);
    assert("cap_silent_valid_all1", r0b.val[0] === 1 && r0b.val[127] === 1 && r0b.spk[0] === 0, "live silent track valid=1.0, sample=0.0");
    await h0.retire();

    // (b) Pre-connect silence, then live capture with sample=0.3, muted differs from live silence, ordering on disable/enable/stop!
    const h = await mkDuplex();
    const cc = h.captureController;
    assert("cap_manifest_no_val_port", h.node.opts.numberOfInputs === 2 && h.inputGains[0] === null && h.node.opts.channelCount === 2, "manifest-driven capture node");
    const rPre = runDuplex(h.node);
    assert("cap_pre_connect_0", rPre.val[0] === 0 && rPre.val[127] === 0, "pre-connect all 0");

    const tSilent = new FakeTrack(0.0, {}, orderLog);
    cc.attach(tSilent);
    runDuplex(h.node);
    const rLiveSil = runDuplex(h.node, null, 0.0);
    tSilent.setMuted(true);
    const rMutedSil = runDuplex(h.node, null, 0.0);
    assert("cap_muted_differs_live_silence", rLiveSil.spk[0] === 0 && rMutedSil.spk[0] === 0 && rLiveSil.val[1] === 1 && rMutedSil.val[1] === 0, "muted differs from live silence on validity");
    tSilent.setMuted(false);

    // Ordering on setEnabled(false) -> merger.disconnect -> const.stop -> track.enabled=false;
    // Ordering on setEnabled(true) -> track.enabled=true -> const.start -> merger.connect!
    orderLog.length = 0;
    cc.setEnabled(false);
    assert("cap_order_disable", orderLog.indexOf("merger.disconnect") < orderLog.indexOf("const.stop") && orderLog.indexOf("const.stop") < orderLog.indexOf("track.enabled=false"), `disable order: ${orderLog}`);
    orderLog.length = 0;
    cc.setEnabled(true);
    assert("cap_order_enable", orderLog.indexOf("track.enabled=true") < orderLog.indexOf("const.start") && orderLog.indexOf("const.start") < orderLog.indexOf("merger.connect"), `enable order: ${orderLog}`);

    // Already-disabled track stays detached; current-track ended detaches!
    const tDis = new FakeTrack(0.2, { enabled: false }, orderLog);
    cc.attach(tDis);
    assert("cap_attach_disabled", !cc.hasActiveChain, "already-disabled track stays detached");
    const tEnd = new FakeTrack(0.25, {}, orderLog);
    cc.attach(tEnd);
    assert("cap_end_attached", cc.hasActiveChain, "live attached");
    tEnd.endTrack();
    assert("cap_end_detaches", !cc.hasActiveChain, "ended detaches");

    // (c) All 3 swap orders (disconnect-first, simultaneous, connect-first real overlap) + cc.reconnect() + mid-quantum marker transition!
    const tA = new FakeTrack(0.1, {}, orderLog);
    const tB = new FakeTrack(0.2, {}, orderLog);
    const tC = new FakeTrack(0.3, {}, orderLog);
    cc.attach(tA);
    runDuplex(h.node); runDuplex(h.node);
    // Capture real chainA nodes BEFORE retireChain disconnects them, to simulate real connect-first overlap!
    const realMergerA = cc._chain.merger;
    const realConstA = cc._chain.constSrc;
    const realSplitA = cc._chain.splitter;
    // Rapid reconnect of same track allocates new gen!
    const gBeforeRec = cc.activeGeneration;
    assert("cap_reconnect", cc.reconnect() && cc.activeGeneration === gBeforeRec + 1, "reconnect allocates fresh gen");
    const rSimul = runDuplex(h.node);
    assert("cap_swap_simul", rSimul.val[0] === 0 && rSimul.val[1] === 1, "simultaneous reconnect marks frame 0");

    // Live-to-live swap to tB (disconnect-first):
    cc.attach(tB);
    const realMergerB = cc._chain.merger;
    const rDisc = runDuplex(h.node, [realMergerB]);
    assert("cap_swap_disc", rDisc.val[0] === 0 && rDisc.val[1] === 1, "disconnect-first marks frame 0");
    // Connect-first overlap using realMergerA (re-armed locally) + realMergerB:
    realConstA.stopped = false;
    realMergerA.incoming.set(0, { src: realSplitA, outIdx: 0 });
    realMergerA.incoming.set(1, { src: realConstA, outIdx: 0 });
    const rOv1 = runDuplex(h.node, [realMergerA, realMergerB]);
    const rOv2 = runDuplex(h.node, [realMergerA, realMergerB]);
    assert("cap_real_overlap", rOv1.val[0] === 0 && rOv1.val[127] === 0 && rOv2.val[0] === 0 && rOv2.val[127] === 0, "real overlap all 0");
    cc.attach(tC);
    const rThird = runDuplex(h.node);
    assert("cap_third_after_ov", rThird.val[0] === 0 && rThird.val[1] === 1, "3rd attachment after overlap marks frame 0");
    // Verify real sample 0.3 propagated to speaker (far=0.0, g_cap=1.0)!
    assertNear("cap_real_sample", runDuplex(h.node, null, 0.0).spk[0], 0.3, 1e-6, "real FakeTrack.sampleValue 0.3");

    // Mid-quantum marker change (`mCh[64] !== mCh[0]`) -> whole quantum absent 0.0 + next quantum frame 0 = 0.0!
    const midCap = [new Float32Array(128).fill(0.3), new Float32Array(128).fill(cc.activeGeneration)];
    midCap[1][64] = cc.activeGeneration + 1;
    const midOut = [[new Float32Array(128)], [new Float32Array(128)]];
    h.node.processor.process([midCap, [new Float32Array(128)]], midOut, {});
    assert("cap_mid_quantum_change", midOut[1][0][0] === 0 && midOut[1][0][127] === 0, "mid-quantum marker change rejected");
    assert("cap_post_mid_gap", runDuplex(h.node).val[0] === 0, "post mid-quantum marks frame 0");

    // (d) Absent capture quantum drops unshared lead (128 -> 0), then immediate event (`offset: 0`) applies at EXACT frame 0!
    await flushMicrotasks();
    assert("cap_enq_fut", h.producer.enqueueUnit([
      { kind: EV_PARAM, flags: EV_FLAG_SINGLE, target: 0, offset: 128, group: 0, value: 0.25 },
    ]) === ADSP_OK, "future event before absent quantum");
    await flushMicrotasks();
    assert("cap_lead_128", h.node.processor._lead === 128, "lead===128");
    runDuplex(h.node, [], 1.0); // successful kernel call with ABSENT capture -> pos advances 128, lead drops to 0!
    assert("cap_lead_dropped_absent", h.node.processor._lead === 0, "lead dropped to 0 on absent capture");
    assert("cap_enq_imm_after_absent", h.producer.enqueueUnit([
      { kind: EV_PARAM, flags: EV_FLAG_SINGLE, target: 0, offset: 0, group: 0, value: 0.75 },
    ]) === ADSP_OK, "immediate event after absent capture");
    await flushMicrotasks();
    const rImm = runDuplex(h.node, [], 1.0); // speaker = 0.75 * 1.0 + 0.0 = 0.75 AT FRAME 0!
    assertNear("cap_imm_exact_frame0", rImm.spk[0], 0.75, 1e-6, "immediate event applied at exact frame 0");

    // (e) Live node replacement while disposal ack is genuinely PENDING + attach during pending ack connects NOTHING
    //     to old node + same-node replaceNode rejected + repeated replacements!
    const deferAck = { release: null };
    const hPend = await mkDuplex({ nodeOpts: { deferDispose: deferAck } });
    const ccP = hPend.captureController;
    const tLive = new FakeTrack(0.4, {}, orderLog);
    ccP.attach(tLive);
    assert("cap_pend_attached", ccP.hasActiveChain, "attached before retire");
    const oldPendingNode = hPend.node;
    const retireP = hPend.retire({ keepAttachment: true, timeoutMs: 2000 });
    await flushMicrotasks();
    // Disposal ack has NOT arrived yet; try attaching a new live track while pending -> MUST NOT connect to oldPendingNode!
    const tDuring = new FakeTrack(0.5, {}, orderLog);
    ccP.attach(tDuring);
    assert("cap_attach_while_pending_zero", !ccP.hasActiveChain && (oldPendingNode.incomingByBus.get(0) || []).length === 0, "attach during pending disposal connects nothing");
    assert("cap_same_node_rejected", ccP.replaceNode(oldPendingNode) === false, "same-node replaceNode rejected");
    deferAck.release();
    const rPend = await retireP;
    assert("cap_pend_acked", rPend.ok && rPend.acked, "deferred ack resolved");

    // Replace node twice in one context (first with live attachment, second while muted then unmuted)!
    const hRep1 = await mkDuplex({ reuseCaptureController: ccP });
    assert("cap_rep1_live", ccP.hasActiveChain && ccP.activeGeneration === GEN_MIN, "rep1 live gen=2^23");
    tDuring.setMuted(true);
    await hRep1.retire({ keepAttachment: true });
    const hRep2 = await mkDuplex({ reuseCaptureController: ccP });
    assert("cap_rep2_muted", !ccP.hasActiveChain, "rep2 stays detached while muted");
    tDuring.setMuted(false);
    assert("cap_rep2_unmuted", ccP.hasActiveChain && ccP.activeGeneration === GEN_MIN, "rep2 fresh gen=2^23 on unmute");

    // (f) GEN_MAX exhaustion fires onGenerationExhausted ONCE (single-flight latch)!
    ccP._nextGen = GEN_MAX;
    ccP.reconnect();
    ccP.reconnect();
    assert("cap_gen_exhaust_once", genExhaustCount === 1 && !ccP.hasActiveChain, "GEN_MAX fires single-flight exhaustion");

    // (g) stopTrack ordering: merger.disconnect -> const.stop -> track.stop!
    ccP._nextGen = GEN_MIN;
    ccP._exhausted = false;
    ccP.reconnect();
    orderLog.length = 0;
    ccP.stopTrack();
    assert("cap_order_stop", orderLog.indexOf("merger.disconnect") < orderLog.indexOf("const.stop") && orderLog.indexOf("const.stop") < orderLog.indexOf("track.stop"), `stop order: ${orderLog}`);

    // Clean up remaining handles.
    await h.retire();
    await hRep2.retire();

    // Regression: adsp_processor.mjs uses unsigned Wasm32 offsets (Uint32Array / >>> 0) so >=2 GiB addresses do not wrap negative.
    const procSrc = fs.readFileSync(new URL("../../ext/audio_rt/web/adsp_processor.mjs", import.meta.url), "utf8");
    assert("u32_in_addrs", procSrc.includes("new Uint32Array(chIn)") && procSrc.includes("new Uint32Array(chOut)"), "inAddrs/outAddrs must be Uint32Array");
    assert("u32_io_offsets", procSrc.includes("ex.io_in_offset(i) >>> 0") && procSrc.includes("ex.io_out_offset(i) >>> 0"), "io offsets must normalize with >>> 0");
    assert("u32_stage_offsets", procSrc.includes("ex.table_stage_offset(t) >>> 0") && procSrc.includes("ex.bank_stage_offset(b) >>> 0"), "stage offsets must normalize with >>> 0");
  }

  console.log(`[OK] web_worklet (${engine}): all functional, conformance, retirement & §8.5 capture scenarios PASSED`);
}

async function runGcSingleVariant(spec, variant, quanta, injectAlloc) {
  const bGain = loadBundle(spec.gain_mix);
  const ctx = new FakeAudioContext(48000, 128);
  const h = await createAdspWorklet(
    ctx,
    bGain.manifest,
    { wasmShared: bGain.wasmShared, wasmUnshared: bGain.wasmUnshared },
    {
      crossOriginIsolated: variant === "shared",
      forceVariant: variant,
      createWorkletNode: (c, n, o) => c.createWorkletNode(n, o),
    },
  );
  await flushMicrotasks();
  const proc = h.node.processor;
  const inBus = [new Float32Array(128).fill(0.5), new Float32Array(128).fill(-0.25)];
  const inputs = [inBus];
  const outBus = [new Float32Array(128), new Float32Array(128)];
  const outputs = [outBus];
  const params = {};

  // Warmup + deliberate pre-window allocation burst so `--trace-gc` proves tracing is active BEFORE GC_WINDOW_START!
  for (let i = 0; i < 5000; i++) proc.process(inputs, outputs, params);
  let sink = null;
  for (let i = 0; i < 40000; i++) sink = new Float32Array(64);
  if (!sink || sink.length !== 64) fail("gc_warmup", "unreachable");
  sink = null;

  const t0 = performance.now();
  fs.writeSync(1, `GC_WINDOW_START ${variant}\n`);
  if (injectAlloc) {
    for (let i = 0; i < 60000; i++) {
      proc.process(inputs, outputs, params);
      sink = new Float32Array(64);
    }
  } else {
    for (let i = 0; i < quanta; i++) {
      proc.process(inputs, outputs, params);
    }
  }
  const ms = performance.now() - t0;
  fs.writeSync(1, `GC_WINDOW_END ${variant}\n`);

  assert(`gc_${variant}_resizes`, proc.viewResizeCount === 0, `unexpected viewResizeCount=${proc.viewResizeCount}`);
  assert(`gc_${variant}_errors`, proc.shapeErrors === 0 && proc.kernelErrors === 0, "errors during GC run");
  assertNear(`gc_${variant}_audio`, outBus[0][0], 0.5, 1e-6, "output audio");
  fs.writeSync(
    1,
    `[OK] gc_gate[${variant}]: ${injectAlloc ? 60000 : quanta} quanta in ${ms.toFixed(1)} ms (viewResizes=0)\n`,
  );
}

const mode = process.argv[2];
const specPath = process.argv[3];
if (!mode || !specPath) {
  console.error("usage: web_worklet_harness.mjs (--functional|--gc-gate|--gc-neg) <spec.json> [variant] [quanta]");
  process.exit(2);
}
const spec = JSON.parse(fs.readFileSync(specPath, "utf8"));
if (mode === "--functional") {
  await runFunctional(spec);
} else if (mode === "--gc-gate") {
  const variant = process.argv[4] || "shared";
  const quanta = parseInt(process.argv[5] || "1000000", 10);
  await runGcSingleVariant(spec, variant, quanta, false);
} else if (mode === "--gc-neg") {
  await runGcSingleVariant(spec, "shared", 60000, true);
} else {
  console.error(`unknown mode: ${mode}`);
  process.exit(2);
}
