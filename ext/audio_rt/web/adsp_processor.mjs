// Alien audio_rt AudioWorkletProcessor core (docs/ALIEN-AUDIO-DSP-DESIGN.md §§5.6, 8.3, 8.5).
// Steady-state `process()` allocates zero JS objects, closures, or typed-array views.

import {
  ADSP_ABI,
  ADSP_EV_STRIDE,
  ADSP_OK,
  EV_BANK,
  EV_FLAG_HEAD,
  EV_FLAG_MEMBER,
  EV_FLAG_SINGLE,
  EV_PARAM,
  EV_PARAM_GROUP,
  GEN_MAX,
  GEN_MIN,
  classifyEventUnit,
  snapshotEvents,
  validateEventBatch,
  validateManifestLayoutBounds,
  writeEventRecord,
} from "./adsp_ring.mjs";

// Phase 3 Track D (§6.3) modular dual-slot rack hot-swap constants.
export const ADSP_RACK_LATENCY = 512;
export const ADSP_SWAP_FADE_FRAMES = 64;

// Build exact endpoint-continuous 64-frame raised-cosine blend table:
// w(t) = 0.5 - 0.5 * cos(pi * t / 63), with w(0) === 0.0 and w(63) === 1.0 exact.
export function buildSwapFadeTable() {
  const tbl = new Float64Array(ADSP_SWAP_FADE_FRAMES);
  const denom = ADSP_SWAP_FADE_FRAMES - 1;
  for (let t = 0; t < ADSP_SWAP_FADE_FRAMES; t++) {
    tbl[t] = 0.5 - 0.5 * Math.cos((Math.PI * t) / denom);
  }
  tbl[0] = 0.0;
  tbl[denom] = 1.0;
  return tbl;
}

const REQUIRED_FN_EXPORTS = [
  "abi_version",
  "layout_hash",
  "slab_offset",
  "slab_bytes",
  "max_frames",
  "channels_in",
  "channels_out",
  "latency_frames",
  "ring_capacity",
  "mailbox_offset",
  "io_in_offset",
  "io_out_offset",
  "table_stage_offset",
  "bank_stage_offset",
  "init",
  "param_set",
  "table_commit",
  "bank_commit",
  "position",
  "ring_push_n",
  "process",
];

function busesMatch(a, b) {
  if (!a || !b || !Array.isArray(a.inputs) || !Array.isArray(b.inputs)) return false;
  if (!Array.isArray(a.outputs) || !Array.isArray(b.outputs)) return false;
  if (a.inputs.length !== b.inputs.length || a.outputs.length !== b.outputs.length) return false;
  for (let i = 0; i < a.inputs.length; i++) {
    if (!a.inputs[i] || !b.inputs[i]) return false;
    if (a.inputs[i].kind !== b.inputs[i].kind || a.inputs[i].width !== b.inputs[i].width) return false;
  }
  for (let i = 0; i < a.outputs.length; i++) {
    if (!a.outputs[i] || !b.outputs[i]) return false;
    const ak = a.outputs[i].kind || "audio";
    const bk = b.outputs[i].kind || "audio";
    if (ak !== bk || a.outputs[i].width !== b.outputs[i].width) return false;
  }
  return true;
}

// Resolve and validate bus descriptors from `manifest.buses` (rejecting any contradictory caller `busLayout`).
export function resolveBusLayout(manifest, callerLayout) {
  if (!manifest || !Number.isInteger(manifest.channels_in) || !Number.isInteger(manifest.channels_out)) {
    return null;
  }
  const chIn = manifest.channels_in;
  const chOut = manifest.channels_out;
  if (chIn < 0 || chOut <= 0) return null;

  const mBuses = manifest.buses;
  if (
    !mBuses ||
    !Array.isArray(mBuses.inputs) ||
    !Array.isArray(mBuses.outputs)
  ) {
    return null;
  }
  if (callerLayout && !busesMatch(mBuses, callerLayout)) {
    return null;
  }

  let audioInCount = 0;
  let totalIn = 0;
  let capBusIdx = -1;
  let capWidth = 0;
  let capFlatBase = -1;
  let valFlatIdx = -1;
  const inBusWidths = [];
  const inBusBases = [];
  const inBusIsCap = [];

  for (let i = 0; i < mBuses.inputs.length; i++) {
    const b = mBuses.inputs[i];
    if (!b || !Number.isInteger(b.width) || b.width <= 0) return null;
    if (b.offset !== undefined && b.offset !== totalIn) return null;
    if (b.kind === "validity") {
      if (b.width !== 1 || valFlatIdx >= 0) return null;
      valFlatIdx = totalIn;
      totalIn += 1;
    } else if (b.kind === "capture") {
      if (capBusIdx >= 0) return null;
      capBusIdx = audioInCount;
      capWidth = b.width;
      capFlatBase = totalIn;
      inBusWidths.push(b.width);
      inBusBases.push(totalIn);
      inBusIsCap.push(1);
      audioInCount += 1;
      totalIn += b.width;
    } else if (b.kind === "audio") {
      inBusWidths.push(b.width);
      inBusBases.push(totalIn);
      inBusIsCap.push(0);
      audioInCount += 1;
      totalIn += b.width;
    } else {
      return null;
    }
  }
  if (totalIn !== chIn) return null;
  if ((capBusIdx >= 0) !== (valFlatIdx >= 0)) return null;

  let totalOut = 0;
  const outBusWidths = [];
  const outBusBases = [];
  for (let i = 0; i < mBuses.outputs.length; i++) {
    const b = mBuses.outputs[i];
    if (!b || (b.kind && b.kind !== "audio") || !Number.isInteger(b.width) || b.width <= 0) return null;
    if (b.offset !== undefined && b.offset !== totalOut) return null;
    outBusWidths.push(b.width);
    outBusBases.push(totalOut);
    totalOut += b.width;
  }
  if (totalOut !== chOut) return null;

  return {
    inBusWidths: new Int32Array(inBusWidths),
    inBusBases: new Int32Array(inBusBases),
    inBusIsCap: new Uint8Array(inBusIsCap),
    outBusWidths: new Int32Array(outBusWidths),
    outBusBases: new Int32Array(outBusBases),
    hasCapture: capBusIdx >= 0,
    capBusIdx,
    capWidth,
    capFlatBase,
    valFlatIdx,
  };
}

function zeroAllOutputs(outputs) {
  if (!outputs) return;
  for (let b = 0; b < outputs.length; b++) {
    const bus = outputs[b];
    if (!bus) continue;
    for (let c = 0; c < bus.length; c++) {
      if (bus[c]) bus[c].fill(0);
    }
  }
}

// Apply persistent power-of-two (512-frame) compensation delay line across all output channels (zero allocation).
function applyCompDelay(srcViews, rings, wp0, delay, dstViews, frames) {
  const nCh = srcViews.length;
  if (delay <= 0) {
    for (let c = 0; c < nCh; c++) dstViews[c].set(srcViews[c]);
    return wp0;
  }
  const mask = ADSP_RACK_LATENCY - 1;
  const off = ADSP_RACK_LATENCY - delay;
  let wpEnd = wp0;
  for (let c = 0; c < nCh; c++) {
    const src = srcViews[c];
    const dst = dstViews[c];
    const ring = rings[c];
    let p = wp0;
    for (let i = 0; i < frames; i++) {
      dst[i] = ring[(p + off) & mask];
      ring[p] = src[i];
      p = (p + 1) & mask;
    }
    wpEnd = p;
  }
  return wpEnd;
}

// Build an AudioWorkletProcessor subclass bound to the given host base class and clock getters.
export function createAdspProcessorClass(BaseClass, getSampleRate, getCurrentFrame) {
  return class AdspAudioWorkletProcessor extends BaseClass {
    constructor(options) {
      super(options);
      this._ready = false;
      this._disposed = false;
      this._variant = "unshared";
      this._sampleRate = 0;
      this._manifest = null;
      this._ex = null;
      this._memBuf = null;
      this._hdrI32 = null;
      this._mbDv = null;
      this._ioInViews = null;
      this._ioOutViews = null;
      this._ioInAddrs = null;
      this._ioOutAddrs = null;
      this._viewFrames = 0;
      this._maxFrames = 0;
      this._ringCap = 0;
      this._groupCap = 0;
      this._prodIdx = 0;
      this._consIdx = 0;
      this._mbBase = 0;
      this._ringBase = 0;
      this._ringMask = 0;
      this._bus = null;
      this._pendingGap = true;
      this._lastValidGen = -1;
      this._lead = 0;
      this._grantOut = false;
      this._grantMsg = null;

      // Dual-slot modular rack hot-swap state (active only when processorOptions.rackMode === true).
      this._rackMode = false;
      this._rackLatency = ADSP_RACK_LATENCY;
      this._compA = null;
      this._compB = null;
      this._compWpA = 0;
      this._compWpB = 0;
      this._delayA = 0;
      this._delayB = 0;
      this._scratchA = null;
      this._scratchB = null;
      this._fadeTable = null;
      this._slotB = null;
      this._paramMapAtoB = null;
      this._bankMapAtoB = null;
      this._swapId = 0;
      this._swapPrerollLeft = 0;
      this._swapFadePos = 0;
      this._paramVals = null;
      this._paramHas = null;
      this._mirrorCursorA = 0;
      this._mirrorPoolA = null;
      this._mirrorPoolB = null;
      this._mirrorIn = null;
      this._mirrorOut = null;
      this._mirrorMem = null;

      this.processCalls = 0;
      this.postDisposeProcessCalls = 0;
      this.kernelCalls = 0;
      this.shapeErrors = 0;
      this.kernelErrors = 0;
      this.viewResizeCount = 0;
      this.raisedStamps = 0;
      this.rejectedAnswers = 0;
      this.captureAbsentQuanta = 0;
      this.swapCount = 0;
      this.rejectedSwaps = 0;

      this.port.onmessage = (ev) => this._onMessage(ev.data);
      try {
        this._initFromOptions(options && options.processorOptions);
      } catch (err) {
        this._failStart("EXCEPTION", String(err));
      }
    }

    _failStart(code, message) {
      this._ready = false;
      this._ex = null;
      this.port.postMessage({ type: "error", code, message });
    }

    _instantiateSlot(po, sr, qSize) {
      if (!po || !po.manifest || po.manifest.schema !== "adsp-wasm32-bundle-v1") {
        return { ok: false, code: "MANIFEST", message: "missing or invalid adsp-wasm32-bundle-v1 manifest" };
      }
      const m = po.manifest;
      const variant = po.variant === "shared" ? "shared" : "unshared";
      const bus = resolveBusLayout(m, po.busLayout);
      if (!bus) {
        return { ok: false, code: "BUS_LAYOUT", message: "bus layout missing or disagrees with manifest" };
      }

      let mod = po.wasmModule || null;
      if (!mod) {
        if (!(po.wasmBytes instanceof Uint8Array)) {
          return { ok: false, code: "MODULE", message: "missing wasmModule and wasmBytes" };
        }
        mod = new WebAssembly.Module(po.wasmBytes);
      }

      const inst = new WebAssembly.Instance(mod);
      const ex = inst.exports;
      if (!(ex.memory instanceof WebAssembly.Memory)) {
        return { ok: false, code: "EXPORT", message: "missing or invalid memory export" };
      }
      for (let i = 0; i < REQUIRED_FN_EXPORTS.length; i++) {
        if (typeof ex[REQUIRED_FN_EXPORTS[i]] !== "function") {
          return { ok: false, code: "EXPORT", message: `missing or non-function export ${REQUIRED_FN_EXPORTS[i]}` };
        }
      }

      const buf = ex.memory.buffer;
      const isSab = typeof SharedArrayBuffer !== "undefined" && buf instanceof SharedArrayBuffer;
      if ((variant === "shared") !== isSab) {
        return { ok: false, code: "MEMORY_VARIANT", message: `memory buffer does not match ${variant} variant` };
      }

      const boundsErr = validateManifestLayoutBounds(m, buf.byteLength);
      if (boundsErr) {
        return { ok: false, code: "LAYOUT_BOUNDS", message: boundsErr };
      }

      let manifestHash;
      try {
        if (typeof m.layout_hash !== "string" || !/^[0-9]+$/.test(m.layout_hash)) {
          return { ok: false, code: "LAYOUT_HASH", message: "malformed manifest layout_hash" };
        }
        manifestHash = BigInt(m.layout_hash);
      } catch (err) {
        return { ok: false, code: "LAYOUT_HASH", message: String(err) };
      }

      // §5.6: compare EVERY scalar and indexed getter with the manifest BEFORE `init` or any setup write.
      if ((ex.abi_version() | 0) !== ADSP_ABI || m.abi_version !== ADSP_ABI) {
        return { ok: false, code: "ABI", message: "ABI version mismatch" };
      }
      if (BigInt.asUintN(64, ex.layout_hash()) !== manifestHash) {
        return { ok: false, code: "LAYOUT_HASH", message: "module layout_hash does not match manifest" };
      }
      if (
        (ex.slab_offset() >>> 0) !== m.slab_offset ||
        (ex.slab_bytes() >>> 0) !== m.slab_bytes ||
        (ex.max_frames() | 0) !== m.max_frames ||
        (ex.channels_in() | 0) !== m.channels_in ||
        (ex.channels_out() | 0) !== m.channels_out ||
        (ex.latency_frames() | 0) !== m.latency_frames ||
        (ex.ring_capacity() >>> 0) !== m.ring_cap ||
        (ex.mailbox_offset() >>> 0) !== m.wasm_offsets.mailbox
      ) {
        return { ok: false, code: "GETTER_MISMATCH", message: "module scalar getters disagree with manifest" };
      }

      const chIn = m.channels_in;
      const chOut = m.channels_out;
      const inAddrs = new Uint32Array(chIn);
      const outAddrs = new Uint32Array(chOut);
      for (let i = 0; i < chIn; i++) {
        const a = ex.io_in_offset(i) >>> 0;
        if (a !== m.wasm_offsets.io_in[i]) {
          return { ok: false, code: "IO_IN_ADDR", message: `io_in_offset(${i}) mismatch` };
        }
        inAddrs[i] = a;
      }
      for (let i = 0; i < chOut; i++) {
        const a = ex.io_out_offset(i) >>> 0;
        if (a !== m.wasm_offsets.io_out[i]) {
          return { ok: false, code: "IO_OUT_ADDR", message: `io_out_offset(${i}) mismatch` };
        }
        outAddrs[i] = a;
      }

      const nTables = Array.isArray(m.tables) ? m.tables.length : 0;
      if (m.table_count !== nTables || !Array.isArray(m.wasm_offsets.table_stage) || m.wasm_offsets.table_stage.length !== nTables) {
        return { ok: false, code: "TABLE_META", message: "manifest table metadata mismatch" };
      }
      for (let t = 0; t < nTables; t++) {
        const off = ex.table_stage_offset(t) >>> 0;
        const mOff = m.wasm_offsets.table_stage[t];
        const tb = m.tables[t];
        if (
          off !== mOff ||
          !tb || tb.id !== t || tb.stage_offset !== mOff ||
          !Number.isInteger(tb.length) || tb.length <= 0 ||
          (off & 3) !== 0 || off + tb.length * 4 > buf.byteLength
        ) {
          return { ok: false, code: "TABLE_STAGE_ADDR", message: `table_stage_offset(${t}) mismatch or out of bounds` };
        }
      }

      const nBanks = Array.isArray(m.banks) ? m.banks.length : 0;
      if (m.bank_count !== nBanks || !Array.isArray(m.wasm_offsets.bank_stage) || m.wasm_offsets.bank_stage.length !== nBanks) {
        return { ok: false, code: "BANK_META", message: "manifest bank metadata mismatch" };
      }
      for (let b = 0; b < nBanks; b++) {
        const off = ex.bank_stage_offset(b) >>> 0;
        const mOff = m.wasm_offsets.bank_stage[b];
        const bk = m.banks[b];
        if (
          off !== mOff ||
          !bk || bk.id !== b ||
          !Number.isInteger(bk.size) || bk.size <= 0 ||
          (off & 7) !== 0 || off + bk.size * 8 > buf.byteLength
        ) {
          return { ok: false, code: "BANK_STAGE_ADDR", message: `bank_stage_offset(${b}) mismatch or out of bounds` };
        }
      }

      const maxFrames = m.max_frames;
      if (maxFrames < qSize) {
        return { ok: false, code: "QUANTUM_SIZE", message: `max_frames (${maxFrames}) < renderQuantumSize (${qSize})` };
      }

      const irc = ex.init(sr) | 0;
      if (irc !== ADSP_OK) {
        return { ok: false, code: "INIT", message: `kernel init(${sr}) failed with rc=${irc}` };
      }

      const setupErr = this._applySetupSlot(ex, buf, m, po);
      if (setupErr) return setupErr;

      const inViews = new Array(chIn);
      const outViews = new Array(chOut);
      for (let i = 0; i < chIn; i++) inViews[i] = new Float32Array(buf, inAddrs[i], qSize);
      for (let i = 0; i < chOut; i++) outViews[i] = new Float32Array(buf, outAddrs[i], qSize);

      const nParams = Number.isInteger(m.param_count) && m.param_count > 0 ? m.param_count : 0;
      const paramVals = new Float64Array(nParams);
      const paramHas = new Uint8Array(nParams);
      if (Array.isArray(po.setupParams)) {
        for (let i = 0; i < po.setupParams.length; i++) {
          const sp = po.setupParams[i];
          if (sp && sp.id >= 0 && sp.id < nParams) {
            paramVals[sp.id] = sp.value;
            paramHas[sp.id] = 1;
          }
        }
      }

      return {
        ok: true,
        slot: {
          variant,
          manifest: m,
          ex,
          memBuf: buf,
          hdrI32: new Int32Array(buf),
          mbDv: new DataView(buf),
          ioInAddrs: inAddrs,
          ioOutAddrs: outAddrs,
          ioInViews: inViews,
          ioOutViews: outViews,
          viewFrames: qSize,
          maxFrames,
          latencyFrames: m.latency_frames | 0,
          ringCap: m.ring_cap >>> 0,
          groupCap: m.group_cap | 0,
          prodIdx: ((m.slab_offset >>> 0) + (m.header_offsets.prod >>> 0)) >>> 2,
          consIdx: ((m.slab_offset >>> 0) + (m.header_offsets.cons >>> 0)) >>> 2,
          mbBase: m.wasm_offsets.mailbox >>> 0,
          ringBase: m.wasm_offsets.ring >>> 0,
          ringMask: ((m.ring_cap >>> 0) - 1) >>> 0,
          bus,
          lead: 0,
          paramVals,
          paramHas,
        },
      };
    }

    _initFromOptions(po) {
      const qSize = po && Number.isInteger(po.renderQuantumSize) && po.renderQuantumSize > 0
        ? po.renderQuantumSize
        : 128;
      const sr = getSampleRate();
      if (!Number.isInteger(sr) || sr <= 0) {
        this._failStart("INIT", `unsupported non-integer sampleRate (${sr})`);
        return;
      }
      const rackMode = Boolean(po && po.rackMode);
      if (rackMode && po && po.manifest) {
        const lat = po.manifest.latency_frames;
        if (!Number.isInteger(lat) || lat < 0 || lat > ADSP_RACK_LATENCY) {
          this._failStart("RACK_LATENCY", `initial latency_frames (${lat}) exceeds L_rack (${ADSP_RACK_LATENCY})`);
          return;
        }
      }
      const res = this._instantiateSlot(po, sr, qSize);
      if (!res.ok) {
        this._failStart(res.code, res.message);
        return;
      }
      const s = res.slot;
      if (rackMode && (s.latencyFrames < 0 || s.latencyFrames > ADSP_RACK_LATENCY)) {
        this._failStart("RACK_LATENCY", `initial latency_frames (${s.latencyFrames}) exceeds L_rack (${ADSP_RACK_LATENCY})`);
        return;
      }

      this._sampleRate = sr;
      this._applyActiveSlot(s);
      this._pendingGap = true;
      this._lastValidGen = -1;
      this._grantOut = false;
      this._grantMsg = { type: "grant", slots: this._groupCap };
      this._rackMode = rackMode;

      if (rackMode) {
        const chOut = s.manifest.channels_out;
        this._compA = new Array(chOut);
        this._compB = new Array(chOut);
        this._scratchA = new Array(chOut);
        this._scratchB = new Array(chOut);
        for (let c = 0; c < chOut; c++) {
          this._compA[c] = new Float32Array(ADSP_RACK_LATENCY);
          this._compB[c] = new Float32Array(ADSP_RACK_LATENCY);
          this._scratchA[c] = new Float32Array(s.maxFrames);
          this._scratchB[c] = new Float32Array(s.maxFrames);
        }
        this._compWpA = 0;
        this._compWpB = 0;
        this._delayA = ADSP_RACK_LATENCY - s.latencyFrames;
        this._delayB = 0;
        this._fadeTable = buildSwapFadeTable();
      }
      this._ready = true;

      const reportedLatency = rackMode ? ADSP_RACK_LATENCY : s.latencyFrames;
      if (s.variant === "shared") {
        this.port.postMessage({
          type: "ready",
          variant: "shared",
          sampleRate: sr,
          maxFrames: s.maxFrames,
          latencyFrames: reportedLatency,
          rackMode,
          memoryBuffer: s.memBuf,
        });
      } else {
        this.port.postMessage({
          type: "ready",
          variant: "unshared",
          sampleRate: sr,
          maxFrames: s.maxFrames,
          latencyFrames: reportedLatency,
          rackMode,
        });
        this._maybeGrant();
      }
    }

    _applyActiveSlot(s) {
      this._variant = s.variant;
      this._manifest = s.manifest;
      this._ex = s.ex;
      this._memBuf = s.memBuf;
      this._hdrI32 = s.hdrI32;
      this._mbDv = s.mbDv;
      this._ioInAddrs = s.ioInAddrs;
      this._ioOutAddrs = s.ioOutAddrs;
      this._ioInViews = s.ioInViews;
      this._ioOutViews = s.ioOutViews;
      this._viewFrames = s.viewFrames;
      this._maxFrames = s.maxFrames;
      this._ringCap = s.ringCap;
      this._groupCap = s.groupCap;
      this._prodIdx = s.prodIdx;
      this._consIdx = s.consIdx;
      this._mbBase = s.mbBase;
      this._ringBase = s.ringBase;
      this._ringMask = s.ringMask;
      this._bus = s.bus;
      this._lead = s.lead;
      this._paramVals = s.paramVals;
      this._paramHas = s.paramHas;
      this._shadowCursorA = undefined;
      this._grantMsg = { type: "grant", slots: s.groupCap };
    }

    _applySetupSlot(ex, buf, m, po) {
      if (po.setupParams !== undefined && po.setupParams !== null) {
        if (!Array.isArray(po.setupParams)) {
          return { ok: false, code: "SETUP_PARAM", message: "setupParams must be an array" };
        }
        for (let i = 0; i < po.setupParams.length; i++) {
          const sp = po.setupParams[i];
          if (
            !sp ||
            !Number.isInteger(sp.id) ||
            sp.id < 0 ||
            sp.id >= m.param_count ||
            typeof sp.value !== "number" ||
            !Number.isFinite(sp.value)
          ) {
            return { ok: false, code: "SETUP_PARAM", message: `invalid setupParams[${i}]` };
          }
          const rc = ex.param_set(sp.id, sp.value) | 0;
          if (rc !== ADSP_OK) {
            return { ok: false, code: "SETUP_PARAM", message: `param_set(${sp.id}) failed rc=${rc}` };
          }
        }
      }

      if (po.setupTables !== undefined && po.setupTables !== null) {
        if (!Array.isArray(po.setupTables)) {
          return { ok: false, code: "SETUP_TABLE", message: "setupTables must be an array" };
        }
        for (let i = 0; i < po.setupTables.length; i++) {
          const st = po.setupTables[i];
          if (!st || !Number.isInteger(st.id) || st.id < 0 || st.id >= m.table_count) {
            return { ok: false, code: "SETUP_TABLE", message: `invalid setupTables[${i}] id` };
          }
          const tb = m.tables[st.id];
          const vals = st.values;
          if (!vals || typeof vals.length !== "number" || vals.length !== tb.length) {
            return { ok: false, code: "SETUP_TABLE", message: `setupTables[${i}] length mismatch` };
          }
          const off = m.wasm_offsets.table_stage[st.id];
          if ((off & 3) !== 0 || off + tb.length * 4 > buf.byteLength) {
            return { ok: false, code: "SETUP_TABLE", message: `setupTables[${i}] stage out of bounds` };
          }
          const view = new Float32Array(buf, off, tb.length);
          view.set(vals);
          const rc = ex.table_commit(st.id, tb.length) | 0;
          if (rc !== ADSP_OK) {
            return { ok: false, code: "SETUP_TABLE", message: `table_commit(${st.id}) failed rc=${rc}` };
          }
        }
      }

      if (po.setupBanks !== undefined && po.setupBanks !== null) {
        if (!Array.isArray(po.setupBanks)) {
          return { ok: false, code: "SETUP_BANK", message: "setupBanks must be an array" };
        }
        for (let i = 0; i < po.setupBanks.length; i++) {
          const sb = po.setupBanks[i];
          if (!sb || !Number.isInteger(sb.id) || sb.id < 0 || sb.id >= m.bank_count) {
            return { ok: false, code: "SETUP_BANK", message: `invalid setupBanks[${i}] id` };
          }
          const bk = m.banks[sb.id];
          const coeffs = sb.coeffs;
          if (!coeffs || typeof coeffs.length !== "number" || coeffs.length !== bk.size) {
            return { ok: false, code: "SETUP_BANK", message: `setupBanks[${i}] length mismatch` };
          }
          const off = m.wasm_offsets.bank_stage[sb.id];
          if ((off & 7) !== 0 || off + bk.size * 8 > buf.byteLength) {
            return { ok: false, code: "SETUP_BANK", message: `setupBanks[${i}] stage out of bounds` };
          }
          const view = new Float64Array(buf, off, bk.size);
          view.set(coeffs);
          const rc = ex.bank_commit(sb.id, bk.size) | 0;
          if (rc !== ADSP_OK) {
            return { ok: false, code: "SETUP_BANK", message: `bank_commit(${sb.id}) failed rc=${rc}` };
          }
        }
      }
      return null;
    }

    _buildViews(frames) {
      const buf = this._memBuf;
      const inA = this._ioInAddrs;
      const outA = this._ioOutAddrs;
      const inV = new Array(inA.length);
      const outV = new Array(outA.length);
      for (let i = 0; i < inA.length; i++) inV[i] = new Float32Array(buf, inA[i], frames);
      for (let i = 0; i < outA.length; i++) outV[i] = new Float32Array(buf, outA[i], frames);
      this._ioInViews = inV;
      this._ioOutViews = outV;
      this._viewFrames = frames;
      if (this._slotB !== null) {
        const sb = this._slotB;
        const bIn = new Array(sb.ioInAddrs.length);
        const bOut = new Array(sb.ioOutAddrs.length);
        for (let i = 0; i < sb.ioInAddrs.length; i++) bIn[i] = new Float32Array(sb.memBuf, sb.ioInAddrs[i], frames);
        for (let i = 0; i < sb.ioOutAddrs.length; i++) bOut[i] = new Float32Array(sb.memBuf, sb.ioOutAddrs[i], frames);
        sb.ioInViews = bIn;
        sb.ioOutViews = bOut;
        sb.viewFrames = frames;
      }
    }

    _freeSlots() {
      const a = this._hdrI32;
      const prod = this._variant === "shared"
        ? (Atomics.load(a, this._prodIdx) >>> 0)
        : (a[this._prodIdx] >>> 0);
      const cons = this._variant === "shared"
        ? (Atomics.load(a, this._consIdx) >>> 0)
        : (a[this._consIdx] >>> 0);
      const used = (prod - cons) >>> 0;
      return used >= this._ringCap ? 0 : (this._ringCap - used);
    }

    _maybeGrant() {
      if (this._disposed || !this._ready || this._variant !== "unshared") return;
      if (this._grantOut) return;
      if (this._freeSlots() >= this._groupCap) {
        this._grantOut = true;
        this.port.postMessage(this._grantMsg);
      }
    }

    _onMessage(msg) {
      if (!msg || typeof msg !== "object") return;
      if (msg.type === "probe") {
        this.port.postMessage({
          type: "probe_reply",
          probeId: msg.probeId ?? 0,
          processCalls: this.processCalls,
          postDisposeProcessCalls: this.postDisposeProcessCalls,
          kernelCalls: this.kernelCalls,
          currentFrame: getCurrentFrame(),
          disposed: this._disposed,
          rackMode: this._rackMode,
          swapCount: this.swapCount,
          rejectedSwaps: this.rejectedSwaps,
          swapActive: this._slotB !== null,
          activeLatencyFrames: this._manifest ? (this._manifest.latency_frames | 0) : -1,
        });
        return;
      }
      if (this._disposed) return;
      if (msg.type === "dispose") {
        this._disposed = true;
        this._ready = false;
        this._ex = null;
        this._slotB = null;
        this._paramMapAtoB = null;
        this._bankMapAtoB = null;
        this._mirrorCursorA = 0;
        this._shadowCursorA = undefined;
        this._swapPrerollLeft = 0;
        this._swapFadePos = 0;
        this._delayB = 0;
        this._compWpB = 0;
        this._grantOut = false;
        this.port.postMessage({ type: "disposed" });
        return;
      }
      if (msg.type === "swap") {
        this._handleSwap(msg);
        return;
      }
      if (msg.type === "answer" && this._variant === "unshared" && this._ready) {
        this._handleAnswer(msg.events);
      }
    }

    _rejectSwap(swapId, code, message) {
      this.rejectedSwaps++;
      this.port.postMessage({ type: "swap_rejected", swapId, code, message });
    }

    // Dual-slot modular rack hot-swap admission gate (§6.3):
    // requires equal channels_in/out/sample_rate/max_frames + bus layout AND latency_frames <= L_rack (512).
    _handleSwap(msg) {
      const swapId = msg.swapId ?? 0;
      if (!this._rackMode) {
        this._rejectSwap(swapId, "RACK_DISABLED", "hot-swap requires processorOptions.rackMode === true");
        return;
      }
      if (!this._ready || !this._manifest) {
        this._rejectSwap(swapId, "NOT_READY", "processor is not ready");
        return;
      }
      if (this._slotB !== null) {
        this._rejectSwap(swapId, "SWAP_BUSY", "a dual-slot swap is already in progress");
        return;
      }
      const mA = this._manifest;
      const mB = msg.manifest;
      if (!mB || mB.schema !== "adsp-wasm32-bundle-v1") {
        this._rejectSwap(swapId, "MANIFEST", "missing or invalid incoming manifest");
        return;
      }
      if (mB.channels_in !== mA.channels_in) {
        this._rejectSwap(swapId, "CHANNELS_IN", `channels_in mismatch (${mB.channels_in} !== ${mA.channels_in})`);
        return;
      }
      if (mB.channels_out !== mA.channels_out) {
        this._rejectSwap(swapId, "CHANNELS_OUT", `channels_out mismatch (${mB.channels_out} !== ${mA.channels_out})`);
        return;
      }
      if (mB.max_frames !== mA.max_frames) {
        this._rejectSwap(swapId, "MAX_FRAMES", `max_frames mismatch (${mB.max_frames} !== ${mA.max_frames})`);
        return;
      }
      if (!Number.isInteger(mB.latency_frames) || mB.latency_frames < 0 || mB.latency_frames > ADSP_RACK_LATENCY) {
        this._rejectSwap(swapId, "RACK_LATENCY", `latency_frames (${mB.latency_frames}) exceeds L_rack (${ADSP_RACK_LATENCY})`);
        return;
      }
      const inVariant = msg.variant === "shared" ? "shared" : "unshared";
      if (inVariant !== this._variant) {
        this._rejectSwap(swapId, "VARIANT", `variant mismatch (${inVariant} !== ${this._variant})`);
        return;
      }
      if (!busesMatch(mA.buses, mB.buses)) {
        this._rejectSwap(swapId, "BUS_LAYOUT", "incoming bus layout does not match active slot");
        return;
      }

      if (!(msg.wasmModule instanceof WebAssembly.Module)) {
        this._rejectSwap(swapId, "WASM_MODULE", "swap requires pre-compiled WebAssembly.Module (sync compile on audio thread forbidden)");
        return;
      }

      let res;
      try {
        res = this._instantiateSlot(msg, this._sampleRate, this._viewFrames || 128);
      } catch (err) {
        this._rejectSwap(swapId, "EXCEPTION", String(err));
        return;
      }
      if (!res.ok) {
        this._rejectSwap(swapId, res.code, res.message);
        return;
      }
      const sb = res.slot;
      if (sb.latencyFrames < 0 || sb.latencyFrames > ADSP_RACK_LATENCY) {
        this._rejectSwap(swapId, "RACK_LATENCY", `module latency_frames (${sb.latencyFrames}) exceeds L_rack (${ADSP_RACK_LATENCY})`);
        return;
      }

      // Build O(1) A-param-id -> B-param-id map (by parameter name when manifests carry `params`,
      // or identity map strictly when swapping identical `layout_hash` bundles) & replicate snapshot to slot B.
      const nParamsA = this._paramHas ? this._paramHas.length : 0;
      const paramMapAtoB = new Int32Array(nParamsA);
      paramMapAtoB.fill(-1);
      if (Array.isArray(mA.params) && Array.isArray(mB.params)) {
        for (let i = 0; i < mA.params.length; i++) {
          const pA = mA.params[i];
          if (!pA || !Number.isInteger(pA.id) || pA.id < 0 || pA.id >= nParamsA) continue;
          for (let j = 0; j < mB.params.length; j++) {
            const pB = mB.params[j];
            if (pB && pB.name === pA.name && Number.isInteger(pB.id) && pB.id >= 0 && pB.id < sb.paramHas.length) {
              paramMapAtoB[pA.id] = pB.id;
              break;
            }
          }
        }
      } else if (mA.layout_hash === mB.layout_hash && mA.param_count === mB.param_count) {
        const nShared = nParamsA < sb.paramHas.length ? nParamsA : sb.paramHas.length;
        for (let id = 0; id < nShared; id++) paramMapAtoB[id] = id;
      }
      if (msg.replicateParams !== false) {
        for (let aId = 0; aId < nParamsA; aId++) {
          const bId = paramMapAtoB[aId];
          if (bId >= 0 && this._paramHas[aId] && sb.paramHas[bId] === 0) {
            const v = this._paramVals[aId];
            if (Number.isFinite(v)) {
              const rc = sb.ex.param_set(bId, v) | 0;
              if (rc === ADSP_OK) {
                sb.paramVals[bId] = v;
                sb.paramHas[bId] = 1;
              }
            }
          }
        }
      }

      // Build O(1) A-bank-id -> B-bank-id map strictly matching (name, size, unit_size, partial).
      const nBanksA = Number.isInteger(mA.bank_count) && mA.bank_count > 0 ? mA.bank_count : 0;
      const bankMapAtoB = new Int32Array(nBanksA);
      bankMapAtoB.fill(-1);
      if (Array.isArray(mA.banks) && Array.isArray(mB.banks)) {
        for (let i = 0; i < mA.banks.length; i++) {
          const bA = mA.banks[i];
          if (!bA || !Number.isInteger(bA.id) || bA.id < 0 || bA.id >= nBanksA) continue;
          for (let j = 0; j < mB.banks.length; j++) {
            const bB = mB.banks[j];
            if (
              bB &&
              typeof bA.name === "string" &&
              bB.name === bA.name &&
              bB.size === bA.size &&
              bB.unit_size === bA.unit_size &&
              Boolean(bB.partial) === Boolean(bA.partial) &&
              Number.isInteger(bB.id) &&
              bB.id >= 0 &&
              bB.id < mB.bank_count
            ) {
              bankMapAtoB[bA.id] = bB.id;
              break;
            }
          }
        }
      }

      // Zero incoming slot B's pre-allocated compensation delay line and arm 512-sample pre-roll.
      for (let c = 0; c < this._compB.length; c++) this._compB[c].fill(0);
      this._compWpB = 0;
      this._delayB = ADSP_RACK_LATENCY - sb.latencyFrames;
      this._slotB = sb;
      this._paramMapAtoB = paramMapAtoB;
      this._bankMapAtoB = bankMapAtoB;
      this._swapId = swapId;
      this._swapPrerollLeft = ADSP_RACK_LATENCY;
      this._swapFadePos = 0;

      // Pre-allocate zero-GC fixed-capacity scratch pools for shared-mode SAB ring event mirroring during the swap window.
      if (this._variant === "shared") {
        const cap = this._ringCap;
        if (!this._mirrorPoolA || this._mirrorPoolA.length < cap) {
          this._mirrorPoolA = new Array(cap);
          this._mirrorPoolB = new Array(cap);
          for (let k = 0; k < cap; k++) {
            this._mirrorPoolA[k] = { kind: 0, flags: 0, target: 0, when: 0, offset: 0, group: 0, value: 0 };
            this._mirrorPoolB[k] = { kind: 0, flags: 0, target: 0, when: 0, offset: 0, group: 0, value: 0 };
          }
          this._mirrorMem = new Int32Array(cap);
        }
        this._mirrorCursorA = Atomics.load(this._hdrI32, this._consIdx) >>> 0;
      }

      this.port.postMessage({
        type: "swap_accepted",
        swapId,
        latencyFrames: sb.latencyFrames,
        rackLatency: ADSP_RACK_LATENCY,
        memoryBuffer: sb.variant === "shared" ? sb.memBuf : null,
      });
    }

    _replicateEventsToSlotB(snap) {
      const sb = this._slotB;
      if (!sb || sb.variant !== "unshared") return;
      const mA = this._manifest;
      const mB = sb.manifest;
      const pMap = this._paramMapAtoB;
      const bMap = this._bankMapAtoB;
      const mapped = [];
      let si = 0;
      while (si < snap.length) {
        const sz = classifyEventUnit(mA, snap, si, true);
        if (sz <= 0) break;
        const head = snap[si];
        if (head.kind === EV_PARAM_GROUP) {
          const members = [];
          for (let j = 1; j < sz; j++) {
            const m = snap[si + j];
            if (pMap && m.target >= 0 && m.target < pMap.length && pMap[m.target] >= 0) {
              members.push({ kind: EV_PARAM, flags: EV_FLAG_MEMBER, target: pMap[m.target], offset: m.offset, group: 0, value: m.value });
            }
          }
          if (members.length === 1) {
            mapped.push({ kind: EV_PARAM, flags: EV_FLAG_SINGLE, target: members[0].target, offset: members[0].offset, group: 0, value: members[0].value });
          } else if (members.length > 1) {
            mapped.push({ kind: EV_PARAM_GROUP, flags: EV_FLAG_HEAD, target: head.target, offset: head.offset, group: members.length + 1, value: head.value });
            for (const mm of members) mapped.push(mm);
          }
        } else if (head.kind === EV_PARAM) {
          if (pMap && head.target >= 0 && head.target < pMap.length && pMap[head.target] >= 0) {
            mapped.push({ kind: EV_PARAM, flags: EV_FLAG_SINGLE, target: pMap[head.target], offset: head.offset, group: 0, value: head.value });
          }
        } else if (head.kind === EV_BANK) {
          if (bMap && head.target >= 0 && head.target < bMap.length && bMap[head.target] >= 0) {
            mapped.push({ kind: head.kind, flags: head.flags, target: bMap[head.target], offset: head.offset, group: head.group, value: head.value });
            for (let j = 1; j < sz; j++) mapped.push(snap[si + j]);
          }
        }
        si += sz;
      }
      if (mapped.length === 0) return;
      if (validateEventBatch(mB, mapped, true) !== ADSP_OK) return;
      const pos = sb.ex.position() >>> 0;
      let lead = sb.lead;
      const dv = sb.mbDv;
      const mb = sb.mbBase;
      const n = mapped.length;
      let i = 0;
      while (i < n) {
        const sz = classifyEventUnit(mB, mapped, i, true);
        if (sz <= 0) return;
        const off = mapped[i].offset | 0;
        const eff = off < lead ? lead : off;
        const when = (pos + eff) >>> 0;
        for (let j = 0; j < sz; j++) {
          const e = mapped[i + j];
          writeEventRecord(dv, mb + (i + j) * ADSP_EV_STRIDE, e.kind, e.flags, e.target, when, e.group, e.value);
        }
        lead = eff;
        i += sz;
      }
      if ((sb.ex.ring_push_n(n) | 0) === ADSP_OK) {
        sb.lead = lead;
        for (let k = 0; k < n; k++) {
          const e = mapped[k];
          if (e.kind === EV_PARAM && e.target >= 0 && e.target < sb.paramVals.length) {
            sb.paramVals[e.target] = e.value;
            sb.paramHas[e.target] = 1;
          }
        }
      }
    }

    // Zero-allocation steady-state shared-mode parameter tracker so _handleSwap snapshots live SAB params.
    _trackSharedParams() {
      if (this._variant !== "shared" || !this._paramVals) return;
      const a = this._hdrI32;
      const prodA = Atomics.load(a, this._prodIdx) >>> 0;
      const consA = Atomics.load(a, this._consIdx) >>> 0;
      let cursor = this._shadowCursorA === undefined ? consA : (this._shadowCursorA >>> 0);
      if (((prodA - cursor) >>> 0) > this._ringCap) cursor = consA;
      const n = (prodA - cursor) >>> 0;
      if (n === 0 || n > this._ringCap) return;
      const dvA = this._mbDv;
      const rBaseA = this._ringBase;
      const rMaskA = this._ringMask;
      const pv = this._paramVals;
      const ph = this._paramHas;
      const np = pv.length;
      for (let k = 0; k < n; k++) {
        const off = rBaseA + (((cursor + k) & rMaskA) >>> 0) * ADSP_EV_STRIDE;
        const kind = dvA.getUint16(off + 0, true);
        if (kind === EV_PARAM) {
          const tgt = dvA.getUint32(off + 4, true);
          if (tgt < np) {
            pv[tgt] = dvA.getFloat64(off + 16, true);
            ph[tgt] = 1;
          }
        }
      }
      this._shadowCursorA = prodA;
    }

    // Zero-allocation shared-mode SAB ring event mirroring from Slot A -> Slot B during the swap window.
    // Commits `_mirrorCursorA` and `sb.paramVals` ONLY after confirming Slot B ring capacity (no dropped batches).
    _mirrorSharedEventsToSlotB() {
      const sb = this._slotB;
      if (!sb || this._variant !== "shared" || sb.variant !== "shared") return;
      const a = this._hdrI32;
      const prodA = Atomics.load(a, this._prodIdx) >>> 0;
      const consA = Atomics.load(a, this._consIdx) >>> 0;
      let cursor = this._mirrorCursorA >>> 0;
      if (((prodA - cursor) >>> 0) > this._ringCap) cursor = consA;
      const n = (prodA - cursor) >>> 0;
      if (n === 0 || n > this._ringCap) return;

      const dvA = this._mbDv;
      const rBaseA = this._ringBase;
      const rMaskA = this._ringMask;
      const poolA = this._mirrorPoolA;
      const poolB = this._mirrorPoolB;
      const memBuf = this._mirrorMem;

      for (let k = 0; k < n; k++) {
        const off = rBaseA + (((cursor + k) & rMaskA) >>> 0) * ADSP_EV_STRIDE;
        const rec = poolA[k];
        rec.kind = dvA.getUint16(off + 0, true);
        rec.flags = dvA.getUint16(off + 2, true);
        rec.target = dvA.getUint32(off + 4, true);
        rec.when = dvA.getUint32(off + 8, true);
        rec.group = dvA.getUint32(off + 12, true);
        rec.value = dvA.getFloat64(off + 16, true);
      }

      const mA = this._manifest;
      const mB = sb.manifest;
      const pMap = this._paramMapAtoB;
      const bMap = this._bankMapAtoB;
      const posA = this._ex.position() >>> 0;
      const posB = sb.ex.position() >>> 0;
      const gbB = mB.group_cap | 0;
      let outCnt = 0;
      let si = 0;
      while (si < n) {
        const sz = classifyEventUnit(mA, poolA, si, false, n);
        if (sz <= 0) {
          si++;
          continue;
        }
        const head = poolA[si];
        const delta = (head.when - posA) | 0;
        const whenB = (posB + (delta > 0 ? delta : 0)) >>> 0;

        if (head.kind === EV_PARAM_GROUP) {
          let mCnt = 0;
          for (let j = 1; j < sz; j++) {
            const m = poolA[si + j];
            if (pMap && m.target >= 0 && m.target < pMap.length && pMap[m.target] >= 0) {
              memBuf[mCnt++] = si + j;
            }
          }
          if (mCnt === 1 && outCnt < poolB.length) {
            const m = poolA[memBuf[0]];
            const tgt = pMap[m.target];
            const dst = poolB[outCnt++];
            dst.kind = EV_PARAM;
            dst.flags = EV_FLAG_SINGLE;
            dst.target = tgt;
            dst.when = whenB;
            dst.group = 0;
            dst.value = m.value;
          } else if (mCnt > 1 && (mCnt + 1) <= gbB && outCnt + 1 + mCnt <= poolB.length) {
            const dstH = poolB[outCnt++];
            dstH.kind = EV_PARAM_GROUP;
            dstH.flags = EV_FLAG_HEAD;
            dstH.target = head.target;
            dstH.when = whenB;
            dstH.group = mCnt + 1;
            dstH.value = head.value;
            for (let j = 0; j < mCnt; j++) {
              const m = poolA[memBuf[j]];
              const tgt = pMap[m.target];
              const dstM = poolB[outCnt++];
              dstM.kind = EV_PARAM;
              dstM.flags = EV_FLAG_MEMBER;
              dstM.target = tgt;
              dstM.when = whenB;
              dstM.group = 0;
              dstM.value = m.value;
            }
          } else if (mCnt > 1 && (mCnt + 1) > gbB && outCnt + mCnt <= poolB.length) {
            // Downgrade oversized EV_PARAM_GROUP into valid individual EV_PARAM records for Slot B.
            for (let j = 0; j < mCnt; j++) {
              const m = poolA[memBuf[j]];
              const tgt = pMap[m.target];
              const dstM = poolB[outCnt++];
              dstM.kind = EV_PARAM;
              dstM.flags = EV_FLAG_SINGLE;
              dstM.target = tgt;
              dstM.when = whenB;
              dstM.group = 0;
              dstM.value = m.value;
            }
          }
        } else if (head.kind === EV_PARAM) {
          if (pMap && head.target >= 0 && head.target < pMap.length && pMap[head.target] >= 0 && outCnt < poolB.length) {
            const tgt = pMap[head.target];
            const dst = poolB[outCnt++];
            dst.kind = EV_PARAM;
            dst.flags = EV_FLAG_SINGLE;
            dst.target = tgt;
            dst.when = whenB;
            dst.group = 0;
            dst.value = head.value;
          }
        } else if (head.kind === EV_BANK) {
          if (bMap && head.target >= 0 && head.target < bMap.length && bMap[head.target] >= 0 && outCnt + sz <= poolB.length) {
            const baseOut = outCnt;
            const dstH = poolB[outCnt++];
            dstH.kind = head.kind;
            dstH.flags = head.flags;
            dstH.target = bMap[head.target];
            dstH.when = whenB;
            dstH.group = head.group;
            dstH.value = head.value;
            for (let j = 1; j < sz; j++) {
              const src = poolA[si + j];
              const dst = poolB[outCnt++];
              dst.kind = src.kind;
              dst.flags = src.flags;
              dst.target = src.target;
              dst.when = whenB;
              dst.group = src.group;
              dst.value = src.value;
            }
            if (classifyEventUnit(mB, poolB, baseOut, false, outCnt) !== sz) {
              outCnt = baseOut;
            }
          }
        }
        si += sz;
      }

      if (outCnt === 0) {
        this._mirrorCursorA = prodA;
        return;
      }
      const bI32 = sb.hdrI32;
      const prodB = Atomics.load(bI32, sb.prodIdx) >>> 0;
      const consB = Atomics.load(bI32, sb.consIdx) >>> 0;
      const usedB = (prodB - consB) >>> 0;
      if (usedB > sb.ringCap || (sb.ringCap - usedB) < outCnt) {
        // Slot B ring temporarily full: leave `_mirrorCursorA` unchanged to retry on the next quantum.
        return;
      }
      const dvB = sb.mbDv;
      const rBaseB = sb.ringBase;
      const rMaskB = sb.ringMask;
      for (let k = 0; k < outCnt; k++) {
        const e = poolB[k];
        const off = rBaseB + (((prodB + k) & rMaskB) >>> 0) * ADSP_EV_STRIDE;
        writeEventRecord(dvB, off, e.kind, e.flags, e.target, e.when, e.group, e.value);
        if (e.kind === EV_PARAM && e.target >= 0 && e.target < sb.paramVals.length) {
          sb.paramVals[e.target] = e.value;
          sb.paramHas[e.target] = 1;
        }
      }
      Atomics.store(bI32, sb.prodIdx, (prodB + outCnt) | 0);
      this._mirrorCursorA = prodA;
    }

    _handleAnswer(events) {
      if (!this._grantOut) {
        this.rejectedAnswers++;
        return;
      }
      try {
        const m = this._manifest;
        if (!Array.isArray(events)) {
          this.rejectedAnswers++;
          return;
        }
        const snap = snapshotEvents(events, true);
        const vrc = validateEventBatch(m, snap, true);
        if (vrc !== ADSP_OK) {
          this.rejectedAnswers++;
          return;
        }
        const pos = this._ex.position() >>> 0;
        let lead = this._lead;
        let raised = 0;
        const dv = this._mbDv;
        const mb = this._mbBase;
        const n = snap.length;
        let i = 0;
        while (i < n) {
          const sz = classifyEventUnit(m, snap, i, true);
          const off = snap[i].offset | 0;
          const eff = off < lead ? lead : off;
          if (eff > off) raised++;
          const when = (pos + eff) >>> 0;
          for (let j = 0; j < sz; j++) {
            const e = snap[i + j];
            writeEventRecord(dv, mb + (i + j) * ADSP_EV_STRIDE, e.kind, e.flags, e.target, when, e.group, e.value);
          }
          lead = eff;
          i += sz;
        }
        const rc = this._ex.ring_push_n(n) | 0;
        if (rc === ADSP_OK) {
          this._lead = lead;
          this.raisedStamps += raised;
          if (this._paramVals) {
            for (let k = 0; k < n; k++) {
              const e = snap[k];
              if (e.kind === EV_PARAM && e.target >= 0 && e.target < this._paramVals.length) {
                this._paramVals[e.target] = e.value;
                this._paramHas[e.target] = 1;
              }
            }
          }
          if (this._slotB !== null) {
            try {
              this._replicateEventsToSlotB(snap);
            } catch (_) {}
          }
        } else {
          this.rejectedAnswers++;
        }
      } catch (_) {
        this.rejectedAnswers++;
      } finally {
        this._grantOut = false;
        this._maybeGrant();
      }
    }

    // Zero-GC steady-state audio callback (§§8.3, 8.5).
    process(inputs, outputs, _parameters) {
      if (this._disposed) {
        this.postDisposeProcessCalls++;
        return false;
      }
      this.processCalls++;
      if (!this._ready) {
        zeroAllOutputs(outputs);
        return true;
      }

      const bus = this._bus;
      const outW = bus.outBusWidths;
      const outBase = bus.outBusBases;
      const nOutBuses = outW.length;

      // 1. Validate output bus shape before touching slab.
      let frames = -1;
      let shapeOk = outputs !== null && outputs !== undefined && outputs.length >= nOutBuses;
      if (shapeOk) {
        for (let b = 0; b < nOutBuses; b++) {
          const ob = outputs[b];
          const w = outW[b];
          if (!ob || ob.length !== w) {
            shapeOk = false;
            break;
          }
          for (let c = 0; c < w; c++) {
            const ch = ob[c];
            if (!ch) {
              shapeOk = false;
              break;
            }
            const len = ch.length | 0;
            if (frames < 0) frames = len;
            else if (len !== frames) {
              shapeOk = false;
              break;
            }
          }
          if (!shapeOk) break;
        }
      }
      if (!shapeOk || frames <= 0 || frames > this._maxFrames) {
        this.shapeErrors++;
        if (bus.hasCapture) this._pendingGap = true;
        zeroAllOutputs(outputs);
        return true;
      }

      if (frames !== this._viewFrames) {
        this._buildViews(frames);
        this.viewResizeCount++;
      }

      // 2. Copy declared input buses + evaluate §8.5 capture-generation validity.
      const inV = this._ioInViews;
      const inW = bus.inBusWidths;
      const inBase = bus.inBusBases;
      const inCap = bus.inBusIsCap;
      const nInBuses = inW.length;
      let capValid = false;
      let capGen = -1;

      for (let b = 0; b < nInBuses; b++) {
        const w = inW[b];
        const base = inBase[b];
        const ib = inputs && b < inputs.length ? inputs[b] : null;
        if (inCap[b] === 0) {
          for (let c = 0; c < w; c++) {
            const src = ib && c < ib.length ? ib[c] : null;
            if (src && src.length === frames) inV[base + c].set(src);
            else inV[base + c].fill(0);
          }
        } else {
          let ok = ib !== null && ib !== undefined && ib.length > w;
          let m0 = 0;
          if (ok) {
            const mCh = ib[w];
            if (!mCh || mCh.length !== frames) {
              ok = false;
            } else {
              m0 = mCh[0];
              if (!(m0 >= GEN_MIN && m0 < GEN_MAX) || m0 !== (m0 | 0)) {
                ok = false;
              } else {
                for (let f = 1; f < frames; f++) {
                  if (mCh[f] !== m0) {
                    ok = false;
                    break;
                  }
                }
              }
            }
            if (ok) {
              for (let c = 0; c < w; c++) {
                if (!ib[c] || ib[c].length !== frames) {
                  ok = false;
                  break;
                }
              }
            }
          }
          const valView = inV[bus.valFlatIdx];
          if (!ok) {
            for (let c = 0; c < w; c++) inV[base + c].fill(0);
            valView.fill(0);
            this._pendingGap = true;
            this.captureAbsentQuanta++;
          } else {
            for (let c = 0; c < w; c++) inV[base + c].set(ib[c]);
            valView.fill(1);
            if (this._pendingGap || (this._lastValidGen >= 0 && m0 !== this._lastValidGen)) {
              valView[0] = 0;
            }
            capValid = true;
            capGen = m0;
          }
        }
      }

      // 3. Track shared-mode SAB params & mirror events to incoming Slot B before Slot A drains them.
      if (this._variant === "shared") {
        this._trackSharedParams();
        if (this._slotB !== null) this._mirrorSharedEventsToSlotB();
      }
      this.kernelCalls++;
      const rc = this._ex.process(frames) | 0;
      if (rc < 0) {
        this.kernelErrors++;
        if (bus.hasCapture) this._pendingGap = true;
        zeroAllOutputs(outputs);
        return true;
      }

      let swappedThisQuantum = false;
      const outV = this._ioOutViews;
      if (!this._rackMode) {
        // 4a. Non-rack steady-state path: zero extra delay, zero allocation.
        for (let b = 0; b < nOutBuses; b++) {
          const ob = outputs[b];
          const w = outW[b];
          const base = outBase[b];
          for (let c = 0; c < w; c++) ob[c].set(outV[base + c]);
        }
      } else {
        // 4b. Modular rack path: persistent 512-frame latency alignment + dual-slot raised-cosine crossfade.
        const scrA = this._scratchA;
        this._compWpA = applyCompDelay(outV, this._compA, this._compWpA, this._delayA, scrA, frames);

        const sb = this._slotB;
        if (sb === null) {
          for (let b = 0; b < nOutBuses; b++) {
            const ob = outputs[b];
            const w = outW[b];
            const base = outBase[b];
            for (let c = 0; c < w; c++) {
              const dst = ob[c];
              const src = scrA[base + c];
              for (let i = 0; i < frames; i++) dst[i] = src[i];
            }
          }
        } else {
          // Replicate exact sanitized inputs to incoming slot B.
          const bInV = sb.ioInViews;
          for (let i = 0; i < inV.length; i++) bInV[i].set(inV[i]);
          const rcB = sb.ex.process(frames) | 0;
          if (rcB < 0) {
            this.kernelErrors++;
            this._slotB = null;
            this._paramMapAtoB = null;
            this._bankMapAtoB = null;
            this._mirrorCursorA = 0;
            this._swapPrerollLeft = 0;
            this._swapFadePos = 0;
            this._delayB = 0;
            this._compWpB = 0;
            this.port.postMessage({ type: "swap_aborted", swapId: this._swapId, rc: rcB });
            for (let b = 0; b < nOutBuses; b++) {
              const ob = outputs[b];
              const w = outW[b];
              const base = outBase[b];
              for (let c = 0; c < w; c++) {
                const dst = ob[c];
                const src = scrA[base + c];
                for (let i = 0; i < frames; i++) dst[i] = src[i];
              }
            }
          } else {
            const scrB = this._scratchB;
            this._compWpB = applyCompDelay(sb.ioOutViews, this._compB, this._compWpB, this._delayB, scrB, frames);
            const fadeTbl = this._fadeTable;
            let preroll = this._swapPrerollLeft;
            let fadePos = this._swapFadePos;
            for (let i = 0; i < frames; i++) {
              if (preroll > 0) {
                for (let b = 0; b < nOutBuses; b++) {
                  const ob = outputs[b];
                  const w = outW[b];
                  const base = outBase[b];
                  for (let c = 0; c < w; c++) ob[c][i] = scrA[base + c][i];
                }
                preroll--;
              } else if (fadePos < ADSP_SWAP_FADE_FRAMES) {
                const wt = fadeTbl[fadePos];
                const omw = 1.0 - wt;
                for (let b = 0; b < nOutBuses; b++) {
                  const ob = outputs[b];
                  const w = outW[b];
                  const base = outBase[b];
                  for (let c = 0; c < w; c++) {
                    const idx = base + c;
                    ob[c][i] = omw * scrA[idx][i] + wt * scrB[idx][i];
                  }
                }
                fadePos++;
              } else {
                for (let b = 0; b < nOutBuses; b++) {
                  const ob = outputs[b];
                  const w = outW[b];
                  const base = outBase[b];
                  for (let c = 0; c < w; c++) ob[c][i] = scrB[base + c][i];
                }
              }
            }
            this._swapPrerollLeft = preroll;
            this._swapFadePos = fadePos;
            if (sb.lead > frames) sb.lead -= frames;
            else sb.lead = 0;

            // Retire A quiescently strictly AFTER t == 63 completes (fadePos === 64).
            if (fadePos >= ADSP_SWAP_FADE_FRAMES) {
              const oldComp = this._compA;
              this._compA = this._compB;
              this._compB = oldComp;
              this._compWpA = this._compWpB;
              this._compWpB = 0;
              this._delayA = this._delayB;
              this._delayB = 0;
              this._applyActiveSlot(sb);
              this._slotB = null;
              this._paramMapAtoB = null;
              this._bankMapAtoB = null;
              this._mirrorCursorA = 0;
              this._swapPrerollLeft = 0;
              this._swapFadePos = 0;
              swappedThisQuantum = true;
              this.swapCount++;
              const doneId = this._swapId;
              const doneMsg = {
                type: "swap_complete",
                swapId: doneId,
                latencyFrames: this._manifest.latency_frames | 0,
                rackLatency: ADSP_RACK_LATENCY,
              };
              if (this._variant === "shared") doneMsg.memoryBuffer = this._memBuf;
              this.port.postMessage(doneMsg);
            }
          }
        }
      }

      if (!swappedThisQuantum) {
        if (this._lead > frames) this._lead -= frames;
        else this._lead = 0;
      }

      if (capValid) {
        this._lastValidGen = capGen;
        this._pendingGap = false;
      }

      // In steady-state zero-event unshared mode, _grantOut stays true (zero postMessage / zero GC).
      if (this._variant === "unshared" && !this._grantOut) {
        this._maybeGrant();
      }
      return true;
    }
  };
}

// Register the production AudioWorkletProcessor when loaded inside an AudioWorkletGlobalScope.
export function registerAdspProcessor(name = "adsp-audio-worklet") {
  if (typeof globalThis.AudioWorkletProcessor === "function" && typeof globalThis.registerProcessor === "function") {
    const Cls = createAdspProcessorClass(
      globalThis.AudioWorkletProcessor,
      () => globalThis.sampleRate,
      () => globalThis.currentFrame,
    );
    globalThis.registerProcessor(name, Cls);
    return Cls;
  }
  return null;
}

registerAdspProcessor();
