// ext/game/web/game_audio.mjs -- Lazy Alien audio_rt Wasm synthesizer + WebAudio SFX engine.
// Runs the audited 64-voice polyphonic SVF+ADSR Wasm DSP kernel (adsp_game_sfx.unshared.wasm)
// emitted directly from lib/audio_rt/kernels_w2.aln to synthesize procedural harmonic Alien cues.
// Zero dependencies, graceful headless fallback, commit_seq-keyed deduplication.

const CUE_SPECS = {
  1:  { freq: 293.66, dur: 0.11, svfG: 0.42, svfK: 0.65, rel: 0.04, gain: 0.45 }, // Paddle bounce
  2:  { freq: 440.00, dur: 0.12, svfG: 0.55, svfK: 0.50, rel: 0.05, gain: 0.48 }, // Crystal break
  3:  { freq: 659.25, dur: 0.22, svfG: 0.68, svfK: 0.40, rel: 0.08, gain: 0.52 }, // Powerup
  4:  { freq: 220.00, dur: 0.09, svfG: 0.30, svfK: 0.80, rel: 0.03, gain: 0.42 }, // Orb drop
  10: { freq: 261.63, dur: 0.16, svfG: 0.36, svfK: 0.60, rel: 0.06, gain: 0.46 }, // Spore
  11: { freq: 293.66, dur: 0.17, svfG: 0.40, svfK: 0.58, rel: 0.06, gain: 0.46 }, // Jelly
  12: { freq: 329.63, dur: 0.18, svfG: 0.44, svfK: 0.55, rel: 0.07, gain: 0.48 }, // Ice Comet
  13: { freq: 392.00, dur: 0.19, svfG: 0.48, svfK: 0.52, rel: 0.07, gain: 0.48 }, // Mini-Zorp
  14: { freq: 440.00, dur: 0.21, svfG: 0.52, svfK: 0.48, rel: 0.08, gain: 0.50 }, // Blue Ramen
  15: { freq: 523.25, dur: 0.23, svfG: 0.56, svfK: 0.45, rel: 0.08, gain: 0.50 }, // Twin Moon
  16: { freq: 587.33, dur: 0.25, svfG: 0.62, svfK: 0.42, rel: 0.09, gain: 0.52 }, // Ringed Titan
  17: { freq: 659.25, dur: 0.28, svfG: 0.68, svfK: 0.38, rel: 0.10, gain: 0.54 }, // Europa Giant
  18: { freq: 783.99, dur: 0.32, svfG: 0.74, svfK: 0.35, rel: 0.11, gain: 0.56 }, // Alien Core
  19: { freq: 1046.5, dur: 0.42, svfG: 0.85, svfK: 0.30, rel: 0.14, gain: 0.60 }, // Cosmic Supernova
  20: { freq: 880.00, dur: 0.35, svfG: 0.78, svfK: 0.35, rel: 0.12, gain: 0.55 }, // World clear
  21: { freq: 554.37, dur: 0.14, svfG: 0.72, svfK: 0.40, rel: 0.05, gain: 0.46 }, // Zap
  22: { freq: 146.83, dur: 0.32, svfG: 0.22, svfK: 0.90, rel: 0.10, gain: 0.50 }, // Game over
};

export class AlienAudioRtEngine {
  constructor(opts = {}) {
    this.ctx = null;
    this.dspEx = null;
    this.wasmModule = null;
    this.workletNode = null;
    this.workletReady = false;
    this._workletInitPromise = null;
    this.workletUrl = opts.workletUrl || new URL('./game_audio_worklet.mjs', import.meta.url).href;
    this.sampleRate = 48000;
    this._muted = false;
    this.enabled = false;
    this.musicEnabled = false;
    this.lastMutatorGen = 0;
    this.bufferCache = new Map();
    this.lastDispatchedCommitSeq = -1;
    this.lastEpoch = -1;
    this.dispatchedCount = 0;
  }

  async loadWasm(wasmBytes) {
    return this.initWasm(wasmBytes);
  }

  dispatchAgdl(frame, epoch = 0) {
    return this.dispatchFrame(frame, epoch, 1);
  }

  async initWasm(wasmBytes) {
    const mod = await WebAssembly.compile(wasmBytes);
    if (WebAssembly.Module.imports(mod).length !== 0) {
      throw new Error('adsp_game_sfx.unshared.wasm must have zero imports');
    }
    this.wasmModule = mod;
    const inst = await WebAssembly.instantiate(mod, {});
    const ex = inst.exports;
    if (typeof ex.init !== 'function' || typeof ex.process !== 'function' || typeof ex.param_set !== 'function' ||
        typeof ex.max_frames !== 'function' || typeof ex.channels_out !== 'function' ||
        typeof ex.abi_version !== 'function' || typeof ex.io_out_offset !== 'function' ||
        !(ex.memory instanceof WebAssembly.Memory)) {
      throw new Error('Invalid audio_rt synth64 Wasm exports');
    }
    const maxFrames = Number(ex.max_frames());
    const channelsOut = Number(ex.channels_out());
    if (!Number.isInteger(maxFrames) || maxFrames < 1 || !Number.isInteger(channelsOut) || channelsOut < 2) {
      throw new Error('Invalid audio_rt synth64 Wasm geometry');
    }
    this.dspEx = ex;
    this.dspEx.init(this.sampleRate);
    this.bufferCache.clear();
    if (this.ctx && !this.workletNode) this._initWorklet();
    return {
      maxFrames,
      channelsOut,
      abiVersion: ex.abi_version(),
      workletSupported: !!(this.ctx && this.ctx.audioWorklet),
    };
  }

  _initWorklet() {
    if (!this.ctx || !this.ctx.audioWorklet || !this.wasmModule) return Promise.resolve(false);
    if (this.workletNode) return Promise.resolve(true);
    if (this._workletInitPromise) return this._workletInitPromise;
    const WorkletCtor = typeof AudioWorkletNode === 'function' ? AudioWorkletNode : globalThis.AudioWorkletNode;
    if (typeof WorkletCtor !== 'function') return Promise.resolve(false);
    this._workletInitPromise = (async () => {
      try {
        await this.ctx.audioWorklet.addModule(this.workletUrl);
        if (this.workletNode) return true;
        const node = new WorkletCtor(this.ctx, 'alien-audio-rt', {
          numberOfInputs: 0,
          numberOfOutputs: 1,
          outputChannelCount: [2],
        });
        node.port.onmessage = (ev) => {
          if (ev.data && ev.data.type === 'ready') {
            this.workletReady = true;
            node.port.postMessage({ type: 'gain', value: this.muted ? 0 : 0.42 });
            node.port.postMessage({ type: 'music', enabled: !this.muted && this.musicEnabled });
            if (this.lastMutatorGen > 0) node.port.postMessage({ type: 'mut_gen', gen: this.lastMutatorGen });
            if (this.lastSynthPatch) node.port.postMessage({ type: 'synth_patch', patch: this.lastSynthPatch });
          }
        };
        node.connect(this.ctx.destination);
        node.port.postMessage({ type: 'init', module: this.wasmModule });
        this.workletNode = node;
        return true;
      } catch (_) {
        this.workletNode = null;
        this.workletReady = false;
        return false;
      } finally {
        this._workletInitPromise = null;
      }
    })();
    return this._workletInitPromise;
  }

  // Every page toggles `audio.muted` directly, so the property itself keeps the worklet's gain and music in sync
  // (the 'ready' handler posts gain 0 while muted; without this a later unmute would leave the worklet silent).
  get muted() { return this._muted; }
  set muted(on) { this.setMuted(on); }

  setMuted(on) {
    this._muted = !!on;
    if (this.workletNode) {
      try {
        this.workletNode.port.postMessage({ type: 'gain', value: this.muted ? 0 : 0.42 });
        this.workletNode.port.postMessage({ type: 'music', enabled: !this.muted && this.musicEnabled });
      } catch (_) {}
    }
  }

  setMusicEnabled(on) {
    this.musicEnabled = !!on;
    if (this.workletNode) {
      try { this.workletNode.port.postMessage({ type: 'music', enabled: !this.muted && this.musicEnabled }); } catch (_) {}
    }
  }

  setMutatorGen(gen) {
    const g = Math.max(0, (Number(gen) || 0) | 0);
    if (g !== this.lastMutatorGen) {
      this.lastMutatorGen = g;
      if (this.workletNode) {
        try { this.workletNode.port.postMessage({ type: 'mut_gen', gen: g }); } catch (_) {}
      }
    }
  }

  setSynthPatch(patch) {
    if (!patch || typeof patch !== 'object') return;
    const num = (v, def, lo, hi) => (typeof v === 'number' && Number.isFinite(v) ? Math.max(lo, Math.min(hi, v)) : def);
    const clean = {
      bpm: num(patch.bpm, 132, 60, 220),
      cutoff: num(patch.cutoff, 0.58, 0.15, 0.92),
      resonance: num(patch.resonance, 0.55, 0.15, 0.92),
      transpose: Math.round(num(patch.transpose, 0, -12, 12)),
      subGain: num(patch.subGain, 0.26, 0, 0.45),
    };
    this.lastSynthPatch = clean;
    if (this.workletNode) {
      try { this.workletNode.port.postMessage({ type: 'synth_patch', patch: clean }); } catch (_) {}
    }
  }

  unlock(AudioContextCtor = (typeof globalThis !== 'undefined' ? (globalThis.AudioContext || globalThis.webkitAudioContext) : null)) {
    if (this.muted) return false;
    if (!this.ctx && AudioContextCtor) {
      try {
        this.ctx = new AudioContextCtor();
        if (Number.isFinite(this.ctx.sampleRate) && this.ctx.sampleRate >= 8000) {
          this.sampleRate = Math.round(this.ctx.sampleRate);
          if (this.dspEx) {
            this.dspEx.init(this.sampleRate);
            this.bufferCache.clear();
          }
        }
      } catch (_) {
        this.ctx = null;
      }
    }
    if (this.ctx && this.ctx.state === 'suspended') {
      try { Promise.resolve(this.ctx.resume()).catch(() => {}); } catch (_) {}
    }
    if (!this._visBound && typeof document !== 'undefined' && typeof document.addEventListener === 'function') {
      this._visBound = true;
      this._onVisibilityChange = () => {
        if (document.visibilityState === 'visible' && this.ctx && !this.muted && this.ctx.state === 'suspended') {
          try { Promise.resolve(this.ctx.resume()).catch(() => {}); } catch (_) {}
        }
      };
      document.addEventListener('visibilitychange', this._onVisibilityChange);
    }
    if (this.ctx && this.wasmModule && !this.workletNode) this._initWorklet();
    this.enabled = true;
    return !!this.ctx;
  }

  dispose() {
    if (this._visBound && this._onVisibilityChange && typeof document !== 'undefined' && typeof document.removeEventListener === 'function') {
      document.removeEventListener('visibilitychange', this._onVisibilityChange);
    }
    this._visBound = false;
    this._onVisibilityChange = null;
    if (this.workletNode) {
      try { this.workletNode.disconnect(); } catch (_) {}
      this.workletNode = null;
      this.workletReady = false;
    }
    if (this.ctx && typeof this.ctx.close === 'function') {
      try { Promise.resolve(this.ctx.close()).catch(() => {}); } catch (_) {}
    }
    this.ctx = null;
  }

  resetDedupe(epoch, commitSeq = -1) {
    this.lastEpoch = epoch;
    this.lastDispatchedCommitSeq = commitSeq;
  }

  // Synthesize stereo PCM directly through the real audio_rt synth64_unfused Wasm DSP kernel.
  renderCuePcm(cueId, pitchScale = 1.0) {
    if (!this.dspEx || !(this.dspEx.memory instanceof WebAssembly.Memory)) return null;
    const spec = CUE_SPECS[cueId] || { freq: 330.0, dur: 0.14, svfG: 0.45, svfK: 0.6, rel: 0.05, gain: 0.45 };
    const sr = Number.isFinite(this.sampleRate) && this.sampleRate >= 8000 ? Math.round(this.sampleRate) : 48000;
    const rawMax = Number(this.dspEx.max_frames());
    if (!Number.isFinite(rawMax) || rawMax < 1) return null;
    const block = Math.min(128, Math.floor(rawMax));
    const totalFrames = Math.max(block, Math.ceil((spec.dur * sr) / block) * block);
    const left = new Float32Array(totalFrames);
    const right = new Float32Array(totalFrames);

    // Reset synth state for clean deterministic single-cue render
    this.dspEx.init(sr);
    const freq = Math.max(55, Math.min(4000, spec.freq * (Number.isFinite(pitchScale) ? Math.max(0.5, Math.min(2.5, pitchScale)) : 1.0)));
    this.dspEx.param_set(128, spec.svfG);
    this.dspEx.param_set(129, spec.svfK);
    this.dspEx.param_set(130, 0.08);
    this.dspEx.param_set(131, 0.015);
    this.dspEx.param_set(132, 0.55);
    this.dspEx.param_set(133, spec.rel);
    // Primary voice + harmonic fifth shimmer voice
    this.dspEx.param_set(0, freq / sr);
    this.dspEx.param_set(64, 1.0);
    this.dspEx.param_set(1, Math.min(0.45, (freq * 1.498) / sr));
    this.dspEx.param_set(65, 0.55);

    const raw0 = this.dspEx.io_out_offset(0);
    const raw1 = this.dspEx.io_out_offset(1);
    const out0 = Number.isInteger(raw0) ? (raw0 >>> 0) : -1;
    const out1 = Number.isInteger(raw1) ? (raw1 >>> 0) : -1;
    const blockBytes = block * 4;
    if (out0 < 0 || out1 < 0 || (out0 & 3) !== 0 || (out1 & 3) !== 0) {
      return null;
    }
    const relStart = Math.floor(totalFrames * 0.45);
    for (let off = 0; off < totalFrames; off += block) {
      if (off >= relStart) {
        this.dspEx.param_set(64, 0.0);
        this.dspEx.param_set(65, 0.0);
      }
      this.dspEx.process(block);
      const mem = this.dspEx.memory.buffer;
      if (out0 + blockBytes > mem.byteLength || out1 + blockBytes > mem.byteLength) return null;
      const bL = new Float32Array(mem, out0, block);
      const bR = new Float32Array(mem, out1, block);
      const g = spec.gain;
      for (let i = 0; i < block; i++) {
        const env = 1.0 - (off + i) / totalFrames;
        const l = Number.isFinite(bL[i]) ? Math.max(-1, Math.min(1, bL[i] * g * env)) : 0;
        const r = Number.isFinite(bR[i]) ? Math.max(-1, Math.min(1, bR[i] * g * env)) : 0;
        left[off + i] = l;
        right[off + i] = r;
      }
    }
    return { left, right, sampleRate: sr, frames: totalFrames };
  }

  playCue(cueId, vol = 0.4, pitch = 1.0) {
    if (this.muted || !this.ctx || this.ctx.state !== 'running') return false;
    if (this.workletReady && this.workletNode) {
      const spec = CUE_SPECS[cueId] || { freq: 330.0, dur: 0.14, svfG: 0.45, svfK: 0.6, gain: 0.45 };
      const p = Number.isFinite(pitch) ? Math.max(0.5, Math.min(2.5, pitch)) : 1.0;
      try {
        this.workletNode.port.postMessage({
          type: 'cue',
          freq: spec.freq * p,
          dur: spec.dur,
          svfG: spec.svfG,
          svfK: spec.svfK,
          gain: Math.max(0.05, Math.min(1.0, (Number.isFinite(vol) ? vol : 0.4) * 1.4)),
        });
        return true;
      } catch (_) {}
    }
    const pBucket = Math.round(Math.max(0.5, Math.min(2.5, Number.isFinite(pitch) ? pitch : 1.0)) * 20) / 20;
    const key = `${cueId}:${pBucket}`;
    let buf = this.bufferCache.get(key);
    if (!buf && this.dspEx) {
      const pcm = this.renderCuePcm(cueId, pBucket);
      if (pcm) {
        buf = this.ctx.createBuffer(2, pcm.frames, pcm.sampleRate);
        buf.copyToChannel(pcm.left, 0);
        buf.copyToChannel(pcm.right, 1);
        if (this.bufferCache.size > 64) this.bufferCache.clear();
        this.bufferCache.set(key, buf);
      }
    }
    if (!buf) return false;
    try {
      const src = this.ctx.createBufferSource();
      src.buffer = buf;
      const gain = this.ctx.createGain();
      gain.gain.value = Math.max(0.02, Math.min(0.8, Number.isFinite(vol) ? vol : 0.4));
      src.connect(gain);
      gain.connect(this.ctx.destination);
      src.start();
      return true;
    } catch (_) {
      return false;
    }
  }

  // §7.1 Normative commit_seq-keyed audio deduplication across retries/multi-substeps/rollbacks.
  // Walks AGDL v1 binary records (opcode 10 = SFX_TRIGGER) directly with zero allocations.
  dispatchFrame(frame, epoch, frameStepsCommitted) {
    if (!frame || frameStepsCommitted <= 0) return 0;
    if (epoch !== this.lastEpoch) {
      this.lastEpoch = epoch;
      this.lastDispatchedCommitSeq = -1;
    }
    if (frame.commitSeq === this.lastDispatchedCommitSeq) return 0;
    this.lastDispatchedCommitSeq = frame.commitSeq;
    const mg = Number.isFinite(frame.mutatorGen) ? frame.mutatorGen : frame.activeMutatorGen;
    if (Number.isFinite(mg)) this.setMutatorGen(mg);
    let played = 0;
    if (frame.dv && Number.isFinite(frame.totalBytes) && frame.totalBytes >= 40) {
      const dv = frame.dv;
      let off = 40;
      const end = Math.min(Math.floor(frame.totalBytes), dv.byteLength);
      while (off + 8 <= end) {
        const hdr = dv.getUint32(off, true);
        const op = hdr & 255;
        let recBytes = 8;
        if (op === 1) recBytes = 8;
        else if (op === 2) recBytes = 28;
        else if (op === 3) recBytes = 24;
        else if (op === 4) recBytes = 28;
        else if (op === 5) recBytes = 32;
        else if (op === 6) {
          const tlen = (hdr >>> 16) & 65535;
          if (tlen > 128) break;
          recBytes = 24 + ((tlen + 3) & ~3);
        } else if (op === 7) recBytes = 20;
        else if (op === 8) recBytes = 28;
        else if (op === 9) recBytes = 36;
        else if (op === 10) {
          recBytes = 20;
          if (off + 20 > end) break;
          const cueId = (hdr >>> 8) & 255;
          const pitch = dv.getFloat32(off + 4, true);
          const gain = dv.getFloat32(off + 8, true);
          this.dispatchedCount++;
          if (this.playCue(cueId, gain, pitch)) played++;
        } else if (op === 11) recBytes = 12;
        else if (op === 12) recBytes = 20;
        else break;
        if (off + recBytes > end) break;
        off += recBytes;
      }
    }
    return played;
  }
}
