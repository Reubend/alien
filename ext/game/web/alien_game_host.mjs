// ext/game/web/alien_game_host.mjs -- Zero-dependency AlienGames Wasm32 Web Host Shell.
import { AlienCompositeRenderer, renderAgdlToCanvas2D } from './game_render_gl.mjs';
import {
  AlienAudio, FramePacer,
  encodeAgmpShareUrl, decodeAgmpFromLocation,
  encodeReplayShareUrl, decodeReplayFromLocation,
  pollGamepadMask, prefersReducedMotion,
} from './game_share.mjs';
export {
  renderAgdlToCanvas2D, AlienAudio, FramePacer,
  encodeAgmpShareUrl, decodeAgmpFromLocation,
  encodeReplayShareUrl, decodeReplayFromLocation,
  pollGamepadMask, prefersReducedMotion,
};

export const AG_ABI_VERSION = 1;
export const AG_ERR_INTERNAL = -1;
export const AG_ERR_BAD_INPUT = -2;
export const AG_ERR_UNINIT = -3;
export const AG_ERR_LIMIT = -4;
export const AG_ERR_SCHEMA = -5;
export const AG_ERR_BUF_TOO_SMALL = -6;
export const AG_ERR_CORRUPT = -7;
export const AG_ERR_FUEL = -10;
export const AG_ERR_DEPTH = -11;
export const AG_ERR_MISSING_EXEC = -1001; // Host-only, disjoint from [-16, -1]

export const AG_MAX_RELOAD_WASM_BYTES = 2 * 1024 * 1024;
export const AG_WASM_CACHE_MAX_SEGMENTS = 8;
export const AG_WASM_CACHE_MAX_BYTES = 16 * 1024 * 1024;
export const AG_MAX_AGDL_BYTES = 131072;
export const AG_MAX_AGST_BYTES = 262144;
export const AG_MAX_RECOVERIES = 3;
export const AG_PROBATION_TICKS = 120;
export const AG_CHECKPOINT_INTERVAL_TICKS = 60;
export const AG_REPLAY_MAX_TICKS = 36000;
export const AG_REPLAY_MAX_BYTES = 8 * 1024 * 1024;

const MAGIC_AGIN = 0x4e494741; // "AGIN" LE
const MAGIC_AGOV = 0x564f4741; // "AGOV" LE
const MAGIC_AGDL = 0x4c444741; // "AGDL" LE
const MAGIC_AGPC = 0x43504741; // "AGPC" LE

const AGDL_FIXED_SIZES = new Uint8Array([0, 8, 28, 24, 28, 32, 0, 20, 28, 36, 20, 12, 20]);
const TD = new TextDecoder();

export function rgbaCss(u) {
  const r = (u >>> 24) & 255, g = (u >>> 16) & 255, b = (u >>> 8) & 255, a = (u & 255) / 255;
  return `rgba(${r},${g},${b},${a.toFixed(3)})`;
}

export function u32Delta(a, b) {
  return ((a >>> 0) - (b >>> 0)) >>> 0;
}

export function encodeAgin({
  flags = 0, keysDown = 0, keysPressed = 0,
  ptrX = 0, ptrY = 0, ptrFlags = 0,
  vw = 360, vh = 640, dprQ16 = 65536, touches = [],
} = {}) {
  const tc = Math.min(4, touches.length | 0);
  const buf = new ArrayBuffer(64 + tc * 16);
  const dv = new DataView(buf);
  dv.setUint32(0, MAGIC_AGIN, true);
  dv.setUint16(4, 1, true);
  dv.setUint16(6, flags & 3, true);
  dv.setUint32(8, keysDown >>> 0, true);
  dv.setUint32(12, keysPressed >>> 0, true);
  dv.setFloat32(16, Number.isFinite(ptrX) ? ptrX : 0, true);
  dv.setFloat32(20, Number.isFinite(ptrY) ? ptrY : 0, true);
  dv.setUint32(24, ptrFlags & 7, true);
  dv.setUint32(28, vw >>> 0, true);
  dv.setUint32(32, vh >>> 0, true);
  dv.setUint32(36, Math.max(65536, dprQ16 >>> 0), true);
  dv.setUint32(40, tc, true);
  for (let i = 0; i < tc; i++) {
    const t = touches[i], o = 64 + i * 16;
    dv.setUint32(o, (t.id >>> 0), true);
    dv.setUint32(o + 4, (t.phase & 3) | (t.coalesced ? 4 : 0), true);
    dv.setFloat32(o + 8, Number.isFinite(t.x) ? t.x : 0, true);
    dv.setFloat32(o + 12, Number.isFinite(t.y) ? t.y : 0, true);
  }
  return new Uint8Array(buf);
}

export function encodeAgovParamsOnly(gen, params64) {
  const buf = new ArrayBuffer(528);
  const dv = new DataView(buf);
  dv.setUint32(0, MAGIC_AGOV, true);
  dv.setUint16(4, 1, true);
  dv.setUint16(6, 1, true); // HAS_PARAMS
  dv.setUint32(8, gen >>> 0, true);
  dv.setUint16(12, 0, true);
  dv.setUint16(14, 0, true);
  for (let i = 0; i < 64; i++) {
    const v = params64[i];
    dv.setFloat64(16 + i * 8, Number.isFinite(v) ? (Object.is(v, -0) ? 0 : v) : 0, true);
  }
  return new Uint8Array(buf);
}

export function parseParamContract(bytes) {
  if (!bytes || bytes.byteLength !== 1544) return null;
  const dv = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
  if (dv.getUint32(0, true) !== MAGIC_AGPC || dv.getUint32(4, true) !== 1) return null;
  const slots = new Array(64);
  const defaults = new Float64Array(64);
  for (let i = 0; i < 64; i++) {
    const o = 8 + i * 24;
    const min = dv.getFloat64(o, true);
    const max = dv.getFloat64(o + 8, true);
    const def = dv.getFloat64(o + 16, true);
    if (!Number.isFinite(min) || !Number.isFinite(max) || !Number.isFinite(def) || min > max || def < min || def > max) {
      return null;
    }
    slots[i] = { index: i, min, max, def };
    defaults[i] = Object.is(def, -0) ? 0 : def;
  }
  return { slots, defaults };
}

export function validateAgdl(bytes) {
  if (!bytes || bytes.byteLength < 40 || bytes.byteLength > AG_MAX_AGDL_BYTES || (bytes.byteLength & 3) !== 0) {
    return null;
  }
  const dv = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
  if (dv.getUint32(0, true) !== MAGIC_AGDL) return null;
  const version = dv.getUint16(4, true);
  const flags = dv.getUint16(6, true);
  const cmdCount = dv.getUint32(8, true);
  const totalBytes = dv.getUint32(12, true);
  const vw = dv.getUint32(16, true);
  const vh = dv.getUint32(20, true);
  const alphaQ16 = dv.getUint32(24, true);
  const tick = dv.getUint32(28, true);
  const commitSeq = dv.getUint32(32, true);
  const mutatorGen = dv.getUint32(36, true);
  if (version !== 1 || flags !== 0 || cmdCount > 4096 || totalBytes !== bytes.byteLength ||
      vw === 0 || vw > 8192 || vh === 0 || vh > 8192 || alphaQ16 > 65535) {
    return null;
  }
  let off = 40;
  let totalStars = 0;
  const f32ok = (o) => Number.isFinite(dv.getFloat32(o, true));
  for (let i = 0; i < cmdCount; i++) {
    if (off + 4 > totalBytes) return null;
    const hdr = dv.getUint32(off, true);
    const op = hdr & 255;
    if (op < 1 || op > 12) return null;
    let recBytes;
    if (op === 6) {
      const tlen = (hdr >>> 16) & 65535;
      if (tlen > 128) return null;
      recBytes = 24 + ((tlen + 3) & ~3);
    } else {
      recBytes = AGDL_FIXED_SIZES[op];
    }
    if (off + recBytes > totalBytes) return null;
    if (op === 2) {
      if (!f32ok(off + 4) || !f32ok(off + 8) || !f32ok(off + 12) || !f32ok(off + 16) ||
          dv.getFloat32(off + 12, true) < 0 || dv.getFloat32(off + 16, true) < 0) return null;
    } else if (op === 3) {
      if (!f32ok(off + 4) || !f32ok(off + 8) || !f32ok(off + 12) || dv.getFloat32(off + 12, true) < 0) return null;
    } else if (op === 4) {
      if (!f32ok(off + 4) || !f32ok(off + 8) || !f32ok(off + 12) || !f32ok(off + 16) || !f32ok(off + 20)) return null;
    } else if (op === 5) {
      if (!f32ok(off + 4) || !f32ok(off + 8) || !f32ok(off + 12) || !f32ok(off + 16) || !f32ok(off + 20) || !f32ok(off + 24)) return null;
    } else if (op === 6) {
      if (!f32ok(off + 4) || !f32ok(off + 8) || !f32ok(off + 12)) return null;
    } else if (op === 7) {
      const stars = (hdr >>> 16) & 65535;
      totalStars += stars;
      if (totalStars > 2048 || !f32ok(off + 8) || !f32ok(off + 12)) return null;
    } else if (op === 8) {
      if (!f32ok(off + 4) || !f32ok(off + 8) || !f32ok(off + 12) || !f32ok(off + 16) ||
          dv.getFloat32(off + 12, true) < 0 || dv.getFloat32(off + 16, true) < 0) return null;
    } else if (op === 9) {
      if (!f32ok(off + 4) || !f32ok(off + 8) || !f32ok(off + 12) || !f32ok(off + 16) || !f32ok(off + 20) ||
          dv.getFloat32(off + 12, true) < 0 || dv.getFloat32(off + 16, true) < 0) return null;
    } else if (op === 10) {
      if (!f32ok(off + 4) || !f32ok(off + 8) || !f32ok(off + 12)) return null;
    } else if (op === 11) {
      if (!f32ok(off + 4)) return null;
    }
    off += recBytes;
  }
  if (off !== totalBytes) return null;
  return { dv, bytes, cmdCount, totalBytes, vw, vh, alphaQ16, tick, commitSeq, mutatorGen };
}

// ===========================================================================
// SlabRegistry: leak-free Wasm linear-memory slab manager
// ===========================================================================

export class SlabRegistry {
  constructor(exports) {
    this.ex = exports;
    this.slabs = new Map();
  }
  alloc(name, size) {
    this.free(name);
    if (!Number.isInteger(size) || size < 0 || size > 0x7ffffff0) {
      throw new Error(`SlabRegistry: invalid size for ${name} (${size} B)`);
    }
    const cap = Math.max(16, (size + 15) & ~15);
    const ptr = this.ex.alien_wasm_alloc(cap) >>> 0;
    const memLen = this.ex.memory?.buffer?.byteLength ?? 0;
    if (!ptr || ptr + cap > memLen) {
      throw new Error(`SlabRegistry: alloc failed for ${name} (${cap} B)`);
    }
    this.slabs.set(name, { ptr, cap });
    return this.slabs.get(name);
  }
  ensure(name, minCap) {
    const cur = this.slabs.get(name);
    if (cur && cur.cap >= minCap) return cur;
    return this.alloc(name, minCap);
  }
  get(name) { return this.slabs.get(name) || null; }
  free(name) {
    const cur = this.slabs.get(name);
    if (!cur) return;
    this.slabs.delete(name);
    try { this.ex.alien_wasm_free(cur.ptr); } catch (_) { /* instance may have trapped */ }
  }
  freeAll() {
    for (const name of [...this.slabs.keys()]) this.free(name);
  }
  get count() { return this.slabs.size; }
  get totalBytes() {
    let s = 0;
    for (const v of this.slabs.values()) s += v.cap;
    return s;
  }
}

// ===========================================================================
// AlienGameHost: Full lifecycle, checkpoints, recovery, wasmCache, replay ring
// ===========================================================================

export class AlienGameHost {
  constructor(opts = {}) {
    this.lifecycleState = 'halted'; // running | reloading_prep | probation | recovering | halted
    this.wasmCache = new Map();     // exec_cid -> { bytes, refCount }
    this.activeExecCid = null;
    this.instance = null;
    this.ex = null;
    this.slabs = null;
    this.gameId = '';
    this.schemaHash = null;
    this.contract = null;
    this.params = new Float64Array(64);
    this.paramsDirty = false;
    this.mutatorGen = 0;
    this.fixedDtUs = 16667;
    this.seed = (opts.seed ?? 1337) >>> 0;
    this.vw = opts.vw ?? opts.virtualW ?? 360;
    this.vh = opts.vh ?? opts.virtualH ?? 640;
    this.canvas = opts.canvas || null;
    this.audio = new AlienAudio();
    this.lastSfxCommit = { seq: -1 };
    this.hapticsEnabled = opts.hapticsEnabled !== false;
    this.renderer = this.canvas ? new AlienCompositeRenderer(this.canvas, { webgl2: opts.webgl2 !== false, bloom: opts.bloom !== false, bloomStrength: opts.bloomStrength }) : null;

    // Checkpoint, Probation & Fresh-Instance Recovery state (Sections 4.1, 5.1)
    this.checkpoint = null; // { bytes, tick, execCid, logCursor }
    this.probation = null;  // { startTick, prevExecCid, prevSnapshot, prevLogCursor, candExecCid }
    this.pendingCandidate = null; // single coalescing slot { wasmBytes, execCid }
    this.reloadCount = 0;
    this.rollbackCount = 0;
    this.consecutiveRecoveries = 0;
    this.totalRecoveries = 0;
    this.lastFault = null;
    this.onFatal = opts.onFatal || null;

    // Opt-in production replay ring log (36,000 ticks / <= 8 MiB cap, R15-2)
    this.replayEnabled = Boolean(opts.replayEnabled);
    this.replayInitialAgst = null;
    this.replayRecords = [];
    this.replayBytes = 0;

    // Last rendered AGDL buffer
    this.lastFrame = null;
    this.lastTick = 0;
  }

  _bytesEqual(a, b) {
    if (a.byteLength !== b.byteLength) return false;
    for (let i = 0; i < a.byteLength; i++) if (a[i] !== b[i]) return false;
    return true;
  }

  _cacheAcquire(execCid, bytes) {
    let entry = this.wasmCache.get(execCid);
    if (entry) {
      if (!this._bytesEqual(entry.bytes, bytes)) {
        throw new Error(`wasmCache execCid collision for ${execCid}: content differs`);
      }
      entry.refCount++;
      return entry;
    }
    const copy = new Uint8Array(bytes);
    let totalBytes = copy.byteLength;
    for (const v of this.wasmCache.values()) totalBytes += v.bytes.byteLength;
    for (const [k, v] of this.wasmCache.entries()) {
      if (this.wasmCache.size < AG_WASM_CACHE_MAX_SEGMENTS && totalBytes <= AG_WASM_CACHE_MAX_BYTES) break;
      if (v.refCount === 0) {
        totalBytes -= v.bytes.byteLength;
        this.wasmCache.delete(k);
      }
    }
    if (this.wasmCache.size >= AG_WASM_CACHE_MAX_SEGMENTS) {
      throw new Error(`wasmCache segment cap exceeded (${this.wasmCache.size} >= ${AG_WASM_CACHE_MAX_SEGMENTS})`);
    }
    if (totalBytes > AG_WASM_CACHE_MAX_BYTES) {
      throw new Error(`wasmCache budget exceeded (${totalBytes} > ${AG_WASM_CACHE_MAX_BYTES})`);
    }
    entry = { bytes: copy, refCount: 1 };
    this.wasmCache.set(execCid, entry);
    return entry;
  }

  _cacheRelease(execCid) {
    if (!execCid) return;
    const entry = this.wasmCache.get(execCid);
    if (!entry) return;
    entry.refCount = Math.max(0, entry.refCount - 1);
    if (entry.refCount === 0) this.wasmCache.delete(execCid);
  }

  async _instantiateFresh(wasmBytes) {
    const mod = await WebAssembly.compile(wasmBytes);
    if (WebAssembly.Module.imports(mod).length !== 0) {
      throw new Error('AlienGames Wasm module must have zero imports');
    }
    const inst = await WebAssembly.instantiate(mod, {});
    const ex = inst.exports;
    if (typeof ex.alien_lib_init === 'function') ex.alien_lib_init();
    if (ex.ag_abi_version() !== AG_ABI_VERSION) {
      throw new Error(`Unsupported ag_abi_version: ${ex.ag_abi_version()}`);
    }
    const slabs = new SlabRegistry(ex);
    slabs.alloc('in', 128);
    slabs.alloc('ovr', 2320);
    slabs.alloc('dl', 16384);
    slabs.alloc('snap', 4096);
    slabs.alloc('meta', 2048);
    return { inst, ex, slabs };
  }

  _readExportBytes(ex, slabs, slabName, fn, maxCap) {
    let slab = slabs.get(slabName);
    let rc = fn(slab.ptr, slab.cap);
    if (rc === AG_ERR_BUF_TOO_SMALL) {
      const needed = ex.ag_last_needed();
      if (needed <= 0 || needed > maxCap) return { rc: AG_ERR_LIMIT, bytes: null };
      slab = slabs.alloc(slabName, needed);
      rc = fn(slab.ptr, slab.cap);
    }
    if (rc < 0) return { rc, bytes: null };
    const buf = ex.memory.buffer;
    if (rc > slab.cap || slab.ptr + rc > buf.byteLength) {
      return { rc: AG_ERR_CORRUPT, bytes: null };
    }
    const view = new Uint8Array(buf, slab.ptr, rc);
    return { rc, bytes: new Uint8Array(view) };
  }

  async boot(wasmBytes, execCid = 'boot-v1') {
    if (this.lifecycleState === 'reloading_prep' || this.lifecycleState === 'recovering') {
      throw new Error(`Cannot boot while in ${this.lifecycleState}`);
    }
    if (!(wasmBytes instanceof Uint8Array)) wasmBytes = new Uint8Array(wasmBytes);
    if (wasmBytes.byteLength === 0 || wasmBytes.byteLength > AG_MAX_RELOAD_WASM_BYTES) {
      throw new Error(`Invalid Wasm size: ${wasmBytes.byteLength}`);
    }
    this._cacheAcquire(execCid, wasmBytes);
    try {
      const fresh = await this._instantiateFresh(wasmBytes);
      const idRes = this._readExportBytes(fresh.ex, fresh.slabs, 'meta', fresh.ex.ag_game_id, 256);
      const hashRes = this._readExportBytes(fresh.ex, fresh.slabs, 'meta', fresh.ex.ag_schema_hash, 64);
      const pcRes = this._readExportBytes(fresh.ex, fresh.slabs, 'meta', fresh.ex.ag_param_contract, 2048);
      if (idRes.rc < 0 || hashRes.rc !== 32 || pcRes.rc !== 1544) {
        fresh.slabs.freeAll();
        throw new Error('Metadata/contract export failed');
      }
      const contract = parseParamContract(pcRes.bytes);
      if (!contract) {
        fresh.slabs.freeAll();
        throw new Error('Invalid ag_param_contract');
      }
      const initRc = fresh.ex.ag_init(this.seed | 0, this.vw | 0, this.vh | 0);
      if (initRc !== 0) {
        fresh.slabs.freeAll();
        throw new Error(`ag_init failed: ${initRc}`);
      }
      const snap0 = this._readExportBytes(fresh.ex, fresh.slabs, 'snap', fresh.ex.ag_snapshot, AG_MAX_AGST_BYTES);
      if (snap0.rc <= 0) {
        fresh.slabs.freeAll();
        throw new Error(`Boot tick-0 checkpoint failed: ${snap0.rc}`);
      }
      const render0 = this._readExportBytes(fresh.ex, fresh.slabs, 'dl', fresh.ex.ag_render, AG_MAX_AGDL_BYTES);
      const frame0 = render0.rc > 0 ? validateAgdl(render0.bytes) : null;
      if (!frame0) {
        fresh.slabs.freeAll();
        throw new Error(`Boot ag_render invalid: ${render0.rc}`);
      }
      // Atomic publication (release any prior probation/pending state cleanly)
      if (this.slabs) this.slabs.freeAll();
      if (this.probation) {
        this._cacheRelease(this.probation.prevExecCid);
        this.probation = null;
      }
      this.pendingCandidate = null;
      if (this.activeExecCid) this._cacheRelease(this.activeExecCid);
      this.instance = fresh.inst;
      this.ex = fresh.ex;
      this.slabs = fresh.slabs;
      this.activeExecCid = execCid;
      this.gameId = TD.decode(idRes.bytes);
      this.schemaHash = hashRes.bytes;
      this.contract = contract;
      this.params = new Float64Array(contract.defaults);
      this.paramsDirty = false;
      this.mutatorGen = 0;
      this.fixedDtUs = fresh.ex.ag_fixed_dt_us();
      this.lastFrame = frame0;
      this.lastTick = frame0.tick;
      this.consecutiveRecoveries = 0;
      this.lifecycleState = 'running';

      // Pin checkpoint's execCid independently (R14-3 / Section 4.1)
      if (this.checkpoint) this._cacheRelease(this.checkpoint.execCid);
      this._cacheAcquire(execCid, wasmBytes);
      this.checkpoint = {
        bytes: snap0.bytes,
        tick: frame0.tick,
        execCid,
        logCursor: 0,
        params: new Float64Array(this.params),
      };
      if (this.replayEnabled) {
        this.replayInitialAgst = snap0.bytes;
        this.replayRecords = [];
        this.replayBytes = 0;
      }
      return frame0;
    } catch (err) {
      this._cacheRelease(execCid);
      if (!this.instance) this.lifecycleState = 'halted';
      throw err;
    }
  }

  setParam(index, value) {
    if (!this.contract || index < 0 || index >= 64 || !Number.isFinite(value)) return false;
    const slot = this.contract.slots[index];
    const clamped = Math.min(slot.max, Math.max(slot.min, Object.is(value, -0) ? 0 : value));
    this.params[index] = clamped;
    this.paramsDirty = true;
    return true;
  }

  resetParams() {
    if (!this.contract) return;
    this.params.set(this.contract.defaults);
    this.paramsDirty = true;
  }

  resetParamsToDefault() {
    this.resetParams();
  }

  render(frame, ghostFrame = null) {
    if (!frame || !this.canvas) return;
    if (this.renderer) {
      const dpr = (typeof window !== 'undefined' && window.devicePixelRatio) ? Math.min(2, window.devicePixelRatio) : 1;
      const cw = Math.round((frame.vw || this.vw) * dpr);
      const ch = Math.round((frame.vh || this.vh) * dpr);
      this.renderer.syncSize(cw, ch);
      this.renderer.render(frame, (ctx, f, au, hap, lsc) => {
        ctx.save();
        ctx.scale(cw / (f.vw || this.vw), ch / (f.vh || this.vh));
        renderAgdlToCanvas2D(ctx, f, au, hap, lsc);
        ctx.restore();
      }, this.audio, this.hapticsEnabled, this.lastSfxCommit, ghostFrame);
    } else if (typeof this.canvas.getContext === 'function') {
      const ctx = this.canvas.getContext('2d');
      if (ctx) renderAgdlToCanvas2D(ctx, frame, this.audio, this.hapticsEnabled, this.lastSfxCommit);
    }
  }

  readTelemetry() {
    if ((this.lifecycleState !== 'running' && this.lifecycleState !== 'probation') || !this.ex) return null;
    const res = this._readExportBytes(this.ex, this.slabs, 'meta', this.ex.ag_telemetry, 512);
    if (res.rc !== 512) return null;
    const dv = new DataView(res.bytes.buffer, res.bytes.byteOffset, 512);
    const out = new Float64Array(64);
    for (let i = 0; i < 64; i++) out[i] = dv.getFloat64(i * 8, true);
    return out;
  }

  snapshot() {
    if ((this.lifecycleState !== 'running' && this.lifecycleState !== 'probation') || !this.ex) return null;
    const res = this._readExportBytes(this.ex, this.slabs, 'snap', this.ex.ag_snapshot, AG_MAX_AGST_BYTES);
    return res.rc > 0 ? res.bytes : null;
  }

  restore(agstBytes) {
    if (this.lifecycleState !== 'running' || !this.ex || !(agstBytes instanceof Uint8Array)) return AG_ERR_BAD_INPUT;
    if (agstBytes.byteLength === 0 || agstBytes.byteLength > AG_MAX_AGST_BYTES) return AG_ERR_LIMIT;
    const slab = this.slabs.ensure('snap', agstBytes.byteLength);
    new Uint8Array(this.ex.memory.buffer, slab.ptr, agstBytes.byteLength).set(agstBytes);
    const rc = this.ex.ag_restore(slab.ptr, agstBytes.byteLength);
    if (rc !== 0) return rc;
    const rdl = this._readExportBytes(this.ex, this.slabs, 'dl', this.ex.ag_render, AG_MAX_AGDL_BYTES);
    const frame = rdl.rc > 0 ? validateAgdl(rdl.bytes) : null;
    if (!frame) return AG_ERR_INTERNAL;
    this.lastFrame = frame;
    this.lastTick = frame.tick;
    this.mutatorGen = frame.mutatorGen;
    this.paramsDirty = false;
    const oldCid = this.checkpoint ? this.checkpoint.execCid : null;
    if (oldCid !== this.activeExecCid) {
      this._cacheAcquire(this.activeExecCid, this.wasmCache.get(this.activeExecCid).bytes);
      if (oldCid) this._cacheRelease(oldCid);
    }
    const copy = new Uint8Array(agstBytes);
    this.checkpoint = {
      bytes: copy,
      tick: frame.tick,
      execCid: this.activeExecCid,
      logCursor: 0,
      params: new Float64Array(this.params),
    };
    if (this.replayEnabled) {
      this.replayInitialAgst = copy;
      this.replayRecords = [];
      this.replayBytes = 0;
    }
    return 0;
  }

  _recordReplay(aginBytes, ovrBytes, dtUs) {
    if (!this.replayEnabled) return;
    const rec = {
      execCid: this.activeExecCid,
      in: new Uint8Array(aginBytes),
      ovr: ovrBytes ? new Uint8Array(ovrBytes) : null,
      dtUs,
    };
    const sz = rec.in.byteLength + (rec.ovr ? rec.ovr.byteLength : 0) + 16;
    this.replayRecords.push(rec);
    this.replayBytes += sz;
    if (this.replayRecords.length > AG_REPLAY_MAX_TICKS || this.replayBytes > AG_REPLAY_MAX_BYTES) {
      // Trim oldest records up to active verified checkpoint boundary (R15-2).
      // During probation, keep prevLogCursor aligned or defer trim until commit/rollback.
      const cut = this.checkpoint ? this.checkpoint.logCursor : 0;
      const safeCut = this.probation ? Math.min(cut, this.probation.prevLogCursor) : cut;
      if (safeCut > 0 && safeCut === cut && safeCut <= this.replayRecords.length) {
        let freed = 0;
        for (let i = 0; i < safeCut; i++) {
          const r = this.replayRecords[i];
          freed += r.in.byteLength + (r.ovr ? r.ovr.byteLength : 0) + 16;
        }
        this.replayRecords.splice(0, safeCut);
        this.replayBytes = Math.max(0, this.replayBytes - freed);
        this.replayInitialAgst = this.checkpoint.bytes;
        this.checkpoint.logCursor = Math.max(0, this.checkpoint.logCursor - safeCut);
        if (this.probation) this.probation.prevLogCursor = Math.max(0, this.probation.prevLogCursor - safeCut);
      } else {
        // Hard cap reached without an advancing checkpoint: stop recording cleanly instead of corrupting replay base
        this.replayRecords.pop();
        this.replayBytes = Math.max(0, this.replayBytes - sz);
        this.replayEnabled = false;
      }
    }
  }

  async recoverFromFault(reason) {
    this.lastFault = reason;
    if (!this.checkpoint) {
      this.lifecycleState = 'halted';
      if (this.onFatal) this.onFatal(reason);
      return null;
    }
    if (this.consecutiveRecoveries >= AG_MAX_RECOVERIES) {
      this.lifecycleState = 'halted';
      if (this.onFatal) this.onFatal(`Recovery cap reached (${AG_MAX_RECOVERIES}): ${reason}`);
      return null;
    }
    this.lifecycleState = 'recovering';
    this.consecutiveRecoveries++;
    this.totalRecoveries++;
    const cp = this.checkpoint;
    const entry = this.wasmCache.get(cp.execCid);
    if (!entry) {
      this.lifecycleState = 'halted';
      if (this.onFatal) this.onFatal(`AG_ERR_MISSING_EXEC (${AG_ERR_MISSING_EXEC})`);
      return null;
    }
    try {
      // All-or-nothing Fresh-Instance Recovery bring-up (Section 4.1)
      const fresh = await this._instantiateFresh(entry.bytes);
      const pcRes = this._readExportBytes(fresh.ex, fresh.slabs, 'meta', fresh.ex.ag_param_contract, 2048);
      const contract = pcRes.rc === 1544 ? parseParamContract(pcRes.bytes) : null;
      if (!contract) {
        fresh.slabs.freeAll();
        throw new Error('Recovery ag_param_contract failed');
      }
      const snapSlab = fresh.slabs.ensure('snap', cp.bytes.byteLength);
      new Uint8Array(fresh.ex.memory.buffer, snapSlab.ptr, cp.bytes.byteLength).set(cp.bytes);
      const rrc = fresh.ex.ag_restore(snapSlab.ptr, cp.bytes.byteLength);
      if (rrc !== 0) {
        fresh.slabs.freeAll();
        throw new Error(`Recovery ag_restore failed: ${rrc}`);
      }
      const rdl = this._readExportBytes(fresh.ex, fresh.slabs, 'dl', fresh.ex.ag_render, AG_MAX_AGDL_BYTES);
      const frame = rdl.rc > 0 ? validateAgdl(rdl.bytes) : null;
      if (!frame) {
        fresh.slabs.freeAll();
        throw new Error(`Recovery post-restore ag_render invalid: ${rdl.rc}`);
      }
      // Atomic publication
      if (this.slabs) this.slabs.freeAll();
      if (this.activeExecCid !== cp.execCid) {
        this._cacheAcquire(cp.execCid, entry.bytes);
        this._cacheRelease(this.activeExecCid);
        this.activeExecCid = cp.execCid;
      }
      this.instance = fresh.inst;
      this.ex = fresh.ex;
      this.slabs = fresh.slabs;
      this.contract = contract;
      if (cp.params) this.params.set(cp.params);
      this.paramsDirty = false;
      this.lastFrame = frame;
      this.lastTick = frame.tick;
      this.mutatorGen = frame.mutatorGen;
      if (this.replayEnabled && cp.logCursor <= this.replayRecords.length) {
        this.replayRecords.length = cp.logCursor;
        let rb = 0;
        for (const r of this.replayRecords) rb += r.in.byteLength + (r.ovr ? r.ovr.byteLength : 0) + 16;
        this.replayBytes = rb;
      }
      this.lifecycleState = 'running';
      return frame;
    } catch (err) {
      this.lifecycleState = 'halted';
      if (this.onFatal) this.onFatal(String(err));
      return null;
    }
  }

  _cacheBytes() {
    let total = 0;
    for (const v of this.wasmCache.values()) total += v.bytes.byteLength;
    return total;
  }

  // Section 5.1 Hot-Reload with R14-3 budget gate, R15-1 pre-swap snapshot authority,
  // 120-tick probation, and single pendingCandidate coalescing slot.
  async hotReload(wasmBytes, execCid) {
    if (!(wasmBytes instanceof Uint8Array)) wasmBytes = new Uint8Array(wasmBytes);
    // R14-3: enforce hard MAX_RELOAD_WASM_BYTES = 2 MiB and wasmCache 16 MiB budget before probation
    if (wasmBytes.byteLength === 0 || wasmBytes.byteLength > AG_MAX_RELOAD_WASM_BYTES) {
      return { ok: false, code: AG_ERR_LIMIT, reason: `Candidate size ${wasmBytes.byteLength} exceeds 2 MiB limit` };
    }
    const alreadyCached = this.wasmCache.has(execCid);
    if (alreadyCached && !this._bytesEqual(this.wasmCache.get(execCid).bytes, wasmBytes)) {
      return { ok: false, code: AG_ERR_BAD_INPUT, reason: `wasmCache execCid collision for ${execCid}: content differs` };
    }
    if (!alreadyCached && (this._cacheBytes() + wasmBytes.byteLength > AG_WASM_CACHE_MAX_BYTES ||
                           this.wasmCache.size >= AG_WASM_CACHE_MAX_SEGMENTS)) {
      return { ok: false, code: AG_ERR_LIMIT, reason: 'Candidate + active pinned bytes exceed wasmCache 16 MiB / 8-segment budget' };
    }
    if (this.lifecycleState === 'probation') {
      // Single pendingCandidate coalescing slot (Section 5.1)
      this.pendingCandidate = { wasmBytes: new Uint8Array(wasmBytes), execCid };
      return { ok: true, queued: true };
    }
    if (this.lifecycleState !== 'running' || !this.ex) {
      return { ok: false, code: AG_ERR_UNINIT, reason: `Cannot hot-reload in state ${this.lifecycleState}` };
    }
    this.lifecycleState = 'reloading_prep';
    // Step 1 (R15-1): pre-swap old.ag_snapshot capture.
    // Non-trapping failure aborts reload keeping old intact in same epoch; thrown trap triggers §4.1 recovery.
    let preSnap;
    try {
      preSnap = this._readExportBytes(this.ex, this.slabs, 'snap', this.ex.ag_snapshot, AG_MAX_AGST_BYTES);
    } catch (err) {
      this.lifecycleState = 'running';
      await this.recoverFromFault(`Pre-swap snapshot trap: ${err.message || err}`);
      return { ok: false, code: AG_ERR_INTERNAL, reason: 'Pre-swap snapshot trapped; recovered' };
    }
    if (preSnap.rc <= 0) {
      this.lifecycleState = 'running';
      return { ok: false, code: preSnap.rc, reason: `Pre-swap old.ag_snapshot failed (${preSnap.rc}); old instance preserved` };
    }
    // Step 2: compile, instantiate, verify ABI/schema/contract, restore pre-swap AGST, render
    try {
      this._cacheAcquire(execCid, wasmBytes);
    } catch (err) {
      this.lifecycleState = 'running';
      return { ok: false, code: AG_ERR_LIMIT, reason: String(err) };
    }
    try {
      const fresh = await this._instantiateFresh(wasmBytes);
      const idRes = this._readExportBytes(fresh.ex, fresh.slabs, 'meta', fresh.ex.ag_game_id, 256);
      const hashRes = this._readExportBytes(fresh.ex, fresh.slabs, 'meta', fresh.ex.ag_schema_hash, 64);
      const pcRes = this._readExportBytes(fresh.ex, fresh.slabs, 'meta', fresh.ex.ag_param_contract, 2048);
      if (idRes.rc < 0 || hashRes.rc !== 32 || pcRes.rc !== 1544 ||
          TD.decode(idRes.bytes) !== this.gameId || !this._bytesEqual(hashRes.bytes, this.schemaHash)) {
        fresh.slabs.freeAll();
        throw new Error('Hot-reload schema hash or game_id mismatch');
      }
      const contract = parseParamContract(pcRes.bytes);
      if (!contract) {
        fresh.slabs.freeAll();
        throw new Error('Hot-reload invalid ag_param_contract');
      }
      const sSlab = fresh.slabs.ensure('snap', preSnap.bytes.byteLength);
      new Uint8Array(fresh.ex.memory.buffer, sSlab.ptr, preSnap.bytes.byteLength).set(preSnap.bytes);
      const rrc = fresh.ex.ag_restore(sSlab.ptr, preSnap.bytes.byteLength);
      if (rrc !== 0) {
        fresh.slabs.freeAll();
        throw new Error(`Hot-reload candidate ag_restore failed: ${rrc}`);
      }
      const rdl = this._readExportBytes(fresh.ex, fresh.slabs, 'dl', fresh.ex.ag_render, AG_MAX_AGDL_BYTES);
      const frame = rdl.rc > 0 ? validateAgdl(rdl.bytes) : null;
      if (!frame) {
        fresh.slabs.freeAll();
        throw new Error(`Hot-reload candidate ag_render invalid: ${rdl.rc}`);
      }
      // Step 3: atomic swap into probation (keep prevExecCid pinned until probation commits!)
      const prevExecCid = this.activeExecCid;
      if (this.slabs) this.slabs.freeAll();
      this.instance = fresh.inst;
      this.ex = fresh.ex;
      this.slabs = fresh.slabs;
      this.activeExecCid = execCid;
      this.contract = contract;
      this.lastFrame = frame;
      this.lastTick = frame.tick;
      this.probation = {
        startTick: frame.tick,
        healthyTicks: 0,
        prevExecCid,
        prevSnapshot: preSnap.bytes,
        prevParams: new Float64Array(this.params),
        prevLogCursor: this.replayRecords.length,
        candExecCid: execCid,
      };
      this.reloadCount++;
      this.lifecycleState = 'probation';
      return { ok: true, frame };
    } catch (err) {
      this._cacheRelease(execCid);
      this.lifecycleState = 'running';
      return { ok: false, code: AG_ERR_SCHEMA, reason: String(err) };
    }
  }

  async _revertProbation(reason) {
    const prob = this.probation;
    this.probation = null;
    this.pendingCandidate = null;
    this.rollbackCount++;
    this.lastFault = reason;
    const prevEntry = prob ? this.wasmCache.get(prob.prevExecCid) : null;
    if (!prob || !prevEntry) {
      this.lifecycleState = 'halted';
      if (this.onFatal) this.onFatal(`Probation rollback missing prev exec: ${reason}`);
      return null;
    }
    try {
      const fresh = await this._instantiateFresh(prevEntry.bytes);
      const pcRes = this._readExportBytes(fresh.ex, fresh.slabs, 'meta', fresh.ex.ag_param_contract, 2048);
      const contract = pcRes.rc === 1544 ? parseParamContract(pcRes.bytes) : null;
      if (!contract) { fresh.slabs.freeAll(); throw new Error('Rollback contract invalid'); }
      const sSlab = fresh.slabs.ensure('snap', prob.prevSnapshot.byteLength);
      new Uint8Array(fresh.ex.memory.buffer, sSlab.ptr, prob.prevSnapshot.byteLength).set(prob.prevSnapshot);
      const rrc = fresh.ex.ag_restore(sSlab.ptr, prob.prevSnapshot.byteLength);
      if (rrc !== 0) { fresh.slabs.freeAll(); throw new Error(`Rollback restore failed: ${rrc}`); }
      const rdl = this._readExportBytes(fresh.ex, fresh.slabs, 'dl', fresh.ex.ag_render, AG_MAX_AGDL_BYTES);
      const frame = rdl.rc > 0 ? validateAgdl(rdl.bytes) : null;
      if (!frame) { fresh.slabs.freeAll(); throw new Error('Rollback render invalid'); }
      if (this.slabs) this.slabs.freeAll();
      this._cacheRelease(prob.candExecCid);
      this.instance = fresh.inst;
      this.ex = fresh.ex;
      this.slabs = fresh.slabs;
      this.activeExecCid = prob.prevExecCid;
      this.contract = contract;
      if (prob.prevParams) this.params.set(prob.prevParams);
      this.paramsDirty = false;
      this.lastFrame = frame;
      this.lastTick = frame.tick;
      this.mutatorGen = frame.mutatorGen;
      if (this.replayEnabled && prob.prevLogCursor <= this.replayRecords.length) {
        this.replayRecords.length = prob.prevLogCursor;
        let rb = 0;
        for (const r of this.replayRecords) rb += r.in.byteLength + (r.ovr ? r.ovr.byteLength : 0) + 16;
        this.replayBytes = rb;
      }
      this.lifecycleState = 'running';
      return frame;
    } catch (err) {
      this._cacheRelease(prob.candExecCid);
      this._cacheRelease(prob.prevExecCid);
      this.activeExecCid = null;
      this.lifecycleState = 'halted';
      if (this.onFatal) this.onFatal(`Probation rollback failed: ${err}`);
      return null;
    }
  }

  async stepAndRender(aginInput, dtUs, overrideBytes = null) {
    if ((this.lifecycleState !== 'running' && this.lifecycleState !== 'probation') || !this.ex) return null;
    const inProbation = this.lifecycleState === 'probation';
    const onFault = (msg) => (inProbation ? this._revertProbation(msg) : this.recoverFromFault(msg));
    const aginBytes = aginInput instanceof Uint8Array ? aginInput : encodeAgin(aginInput);
    if (aginBytes.byteLength > 128) return await onFault('AGIN exceeds 128 B cap');
    let ovrBytes = overrideBytes;
    if (ovrBytes && ovrBytes.byteLength > 2320) ovrBytes = null;
    if (!ovrBytes && this.paramsDirty) {
      this.mutatorGen = (this.mutatorGen + 1) >>> 0;
      ovrBytes = encodeAgovParamsOnly(this.mutatorGen, this.params);
      this.paramsDirty = false;
    }
    try {
      const inSlab = this.slabs.ensure('in', aginBytes.byteLength);
      new Uint8Array(this.ex.memory.buffer, inSlab.ptr, aginBytes.byteLength).set(aginBytes);
      let ovrPtr = 0, ovrLen = 0;
      if (ovrBytes && ovrBytes.byteLength > 0) {
        const ovrSlab = this.slabs.ensure('ovr', ovrBytes.byteLength);
        new Uint8Array(this.ex.memory.buffer, ovrSlab.ptr, ovrBytes.byteLength).set(ovrBytes);
        ovrPtr = ovrSlab.ptr;
        ovrLen = ovrBytes.byteLength;
      }
      let rc = this.ex.ag_step(inSlab.ptr, aginBytes.byteLength, ovrPtr, ovrLen, dtUs | 0);
      if (rc === AG_ERR_BAD_INPUT && ovrLen > 0) {
        // Unified two-retry rule across running & probation
        rc = this.ex.ag_step(inSlab.ptr, aginBytes.byteLength, 0, 0, dtUs | 0);
        ovrBytes = null;
      }
      if (rc < 0) return await onFault(`ag_step returned ${rc}`);

      const rdl = this._readExportBytes(this.ex, this.slabs, 'dl', this.ex.ag_render, AG_MAX_AGDL_BYTES);
      if (rdl.rc < 0) return await onFault(`ag_render returned ${rdl.rc}`);
      const frame = validateAgdl(rdl.bytes);
      if (!frame) return await onFault('ag_render emitted invalid AGDL v1');

      const prevTick = this.lastTick;
      if (inProbation && this.probation) {
        const stepDelta = u32Delta(frame.tick, prevTick);
        if (stepDelta >= 0x80000000) {
          return await this._revertProbation('Candidate tick regressed during probation');
        }
        this.probation.healthyTicks++;
      }

      this.lastFrame = frame;
      this.lastTick = frame.tick;
      this._recordReplay(aginBytes, ovrBytes, dtUs | 0);

      // Probation completion requires BOTH AG_PROBATION_TICKS (120) healthy steps AND monotonic tick progress
      const probTickDelta = (inProbation && this.probation) ? u32Delta(frame.tick, this.probation.startTick) : 0;
      if (inProbation && this.probation &&
          this.probation.healthyTicks >= AG_PROBATION_TICKS &&
          probTickDelta >= AG_PROBATION_TICKS && probTickDelta < 0x80000000) {
        const snap = this._readExportBytes(this.ex, this.slabs, 'snap', this.ex.ag_snapshot, AG_MAX_AGST_BYTES);
        if (snap.rc <= 0) return await this._revertProbation(`Probation commit snapshot failed (${snap.rc})`);
        const oldProb = this.probation;
        this.probation = null;
        this.lifecycleState = 'running';
        const oldCpCid = this.checkpoint ? this.checkpoint.execCid : null;
        if (oldCpCid !== this.activeExecCid) {
          this._cacheAcquire(this.activeExecCid, this.wasmCache.get(this.activeExecCid).bytes);
          if (oldCpCid) this._cacheRelease(oldCpCid);
        }
        this.checkpoint = {
          bytes: snap.bytes,
          tick: frame.tick,
          execCid: this.activeExecCid,
          logCursor: this.replayRecords.length,
          params: new Float64Array(this.params),
        };
        this._cacheRelease(oldProb.prevExecCid);
        this.consecutiveRecoveries = 0;
        if (this.pendingCandidate) {
          const next = this.pendingCandidate;
          this.pendingCandidate = null;
          await this.hotReload(next.wasmBytes, next.execCid);
        }
        return this.lastFrame;
      } else if (!inProbation && this.checkpoint) {
        const cpDelta = u32Delta(frame.tick, this.checkpoint.tick);
        if (cpDelta >= AG_CHECKPOINT_INTERVAL_TICKS && cpDelta < 0x80000000) {
          const snap = this._readExportBytes(this.ex, this.slabs, 'snap', this.ex.ag_snapshot, AG_MAX_AGST_BYTES);
          if (snap.rc > 0) {
            const oldCid = this.checkpoint.execCid;
            if (oldCid !== this.activeExecCid) {
              this._cacheAcquire(this.activeExecCid, this.wasmCache.get(this.activeExecCid).bytes);
              this._cacheRelease(oldCid);
            }
            this.checkpoint = {
              bytes: snap.bytes,
              tick: frame.tick,
              execCid: this.activeExecCid,
              logCursor: this.replayRecords.length,
              params: new Float64Array(this.params),
            };
            this.consecutiveRecoveries = 0;
          }
        }
      }
      return frame;
    } catch (err) {
      return await onFault(`Wasm trap: ${err.message || err}`);
    }
  }

  destroy() {
    if (this.renderer) {
      this.renderer.dispose();
      this.renderer = null;
    }
    if (this.slabs) this.slabs.freeAll();
    if (this.probation) {
      this._cacheRelease(this.probation.prevExecCid);
      this.probation = null;
    }
    this.pendingCandidate = null;
    if (this.activeExecCid) this._cacheRelease(this.activeExecCid);
    if (this.checkpoint) this._cacheRelease(this.checkpoint.execCid);
    this.slabs = null;
    this.ex = null;
    this.instance = null;
    this.activeExecCid = null;
    this.checkpoint = null;
    this.lifecycleState = 'halted';
  }
}
