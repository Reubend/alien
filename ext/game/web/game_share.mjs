// ext/game/web/game_share.mjs -- Zero-dependency URL share codecs (?agmp=, ?replay=),
// procedural WebAudio fallback (AlienAudio), and Mobile Safari rAF FramePacer telemetry.

export class AlienAudio {
  constructor() {
    this.ctx = null;
    this.muted = false;
  }
  unlock() {
    if (this.muted || (typeof globalThis.AudioContext === 'undefined' && typeof globalThis.webkitAudioContext === 'undefined')) return;
    if (!this.ctx) {
      const AC = globalThis.AudioContext || globalThis.webkitAudioContext;
      this.ctx = new AC();
    }
    if (this.ctx.state === 'suspended') this.ctx.resume().catch(() => {});
  }
  trigger(sfxId, pitch = 1, gain = 0.5, pan = 0) {
    if (this.muted || !this.ctx || this.ctx.state !== 'running') return;
    if (!Number.isFinite(pitch) || !Number.isFinite(gain) || !Number.isFinite(pan)) return;
    const now = this.ctx.currentTime;
    const osc = this.ctx.createOscillator();
    const amp = this.ctx.createGain();
    const g = Math.min(0.35, Math.max(0.01, gain * 0.25));
    const p = Math.min(3, Math.max(0.25, pitch));
    let f0 = 330 * p, f1 = 220 * p, dur = 0.08, type = 'triangle';
    if (sfxId === 1) { type = 'sine'; f0 = 520 * p; f1 = 880 * p; dur = 0.07; }
    else if (sfxId === 2) { type = 'square'; f0 = 260 * p; f1 = 180 * p; dur = 0.05; }
    else if (sfxId === 3) { type = 'sawtooth'; f0 = 240 * p; f1 = 640 * p; dur = 0.14; }
    else if (sfxId === 4) { type = 'sine'; f0 = 440 * p; f1 = 1046 * p; dur = 0.16; }
    else if (sfxId === 5) { type = 'triangle'; f0 = 392 * p; f1 = 1175 * p; dur = 0.28; }
    else if (sfxId === 6) { type = 'sawtooth'; f0 = 220 * p; f1 = 72 * p; dur = 0.26; }
    osc.type = type;
    osc.frequency.setValueAtTime(f0, now);
    osc.frequency.exponentialRampToValueAtTime(Math.max(40, f1), now + dur);
    amp.gain.setValueAtTime(g, now);
    amp.gain.exponentialRampToValueAtTime(0.0008, now + dur);
    if (typeof this.ctx.createStereoPanner === 'function') {
      const panner = this.ctx.createStereoPanner();
      panner.pan.setValueAtTime(Math.max(-1, Math.min(1, pan)), now);
      osc.connect(amp).connect(panner).connect(this.ctx.destination);
    } else {
      osc.connect(amp).connect(this.ctx.destination);
    }
    osc.start(now);
    osc.stop(now + dur + 0.01);
  }
}

export class FramePacer {
  constructor(windowSize = 120) {
    this.cap = Math.max(16, Math.min(240, windowSize | 0));
    this.ring = new Float32Array(this.cap);
    this.len = 0;
    this.idx = 0;
    this.dropped = 0;
    this.lastTs = null;
  }
  tick(tsMs) {
    if (!Number.isFinite(tsMs)) return 0;
    if (this.lastTs === null) { this.lastTs = tsMs; return 0; }
    const raw = tsMs - this.lastTs;
    if (raw <= 0) return 0;
    const dt = Math.max(0.1, Math.min(250, raw));
    this.lastTs = tsMs;
    this.record(dt);
    return dt;
  }
  record(dtMs) {
    if (!Number.isFinite(dtMs) || dtMs <= 0) return;
    const clamped = Math.max(0.1, Math.min(10000, dtMs));
    this.ring[this.idx] = clamped;
    this.idx = (this.idx + 1) % this.cap;
    if (this.len < this.cap) this.len++;
    if (clamped > 22.0 && this.dropped < 0x7fffffff) this.dropped++;
  }
  stats() {
    if (this.len === 0) return { fps: 60, p50: 16.7, p95: 16.7, p99: 16.7, dropped: 0, samples: 0 };
    const s = Array.from(this.ring.subarray(0, this.len)).sort((a, b) => a - b);
    const q = (p) => s[Math.min(s.length - 1, Math.floor(p * (s.length - 1)))];
    const p50 = q(0.50);
    const p95 = q(0.95);
    const p99 = q(0.99);
    const fps = p50 > 0 ? Math.min(120, Math.round(1000 / p50)) : 60;
    return { fps, p50: +p50.toFixed(1), p95: +p95.toFixed(1), p99: +p99.toFixed(1), dropped: this.dropped, samples: this.len };
  }
  formatBadge() {
    const st = this.stats();
    return `${st.fps} FPS | p95 ${st.p95.toFixed(1)}ms | p99 ${st.p99.toFixed(1)}ms`;
  }
}

function toBase64Url(bytes) {
  let bin = '';
  for (let i = 0; i < bytes.length; i++) bin += String.fromCharCode(bytes[i]);
  return btoa(bin).replace(/\+/g, '-').replace(/\//g, '_').replace(/=+$/, '');
}

function fromBase64Url(str) {
  if (typeof str !== 'string' || str.length === 0 || str.length > 8192) return null;
  const pad = str.replace(/-/g, '+').replace(/_/g, '/');
  const padded = pad + '='.repeat((4 - (pad.length % 4)) % 4);
  try {
    const bin = atob(padded);
    const out = new Uint8Array(bin.length);
    for (let i = 0; i < bin.length; i++) out[i] = bin.charCodeAt(i);
    return out;
  } catch (_) {
    return null;
  }
}

export function encodeAgmpShareUrl(baseUrl, source) {
  const full = new TextEncoder().encode(String(source || ''));
  const bytes = full.byteLength > 4096 ? full.subarray(0, 4096) : full;
  const u = new URL(baseUrl, 'https://alienlang.github.io/alien/games/');
  if (u.protocol !== 'https:' && u.protocol !== 'http:') throw new Error('Unsupported URL scheme');
  u.searchParams.set('agmp', toBase64Url(bytes));
  return u.toString();
}

export function decodeAgmpFromLocation(search) {
  try {
    const p = new URLSearchParams(search || '');
    const raw = p.get('agmp');
    if (!raw) return null;
    const bytes = fromBase64Url(raw);
    if (!bytes || bytes.byteLength === 0 || bytes.byteLength > 4096) return null;
    return new TextDecoder().decode(bytes);
  } catch (_) {
    return null;
  }
}

export function encodeReplayShareUrl(baseUrl, seed, compactInputs) {
  const list = Array.isArray(compactInputs) ? compactInputs : [];
  const cap = Math.min(list.length, 300);
  const buf = new Uint8Array(8 + cap * 10);
  const dv = new DataView(buf.buffer);
  dv.setUint32(0, seed >>> 0, true);
  dv.setUint32(4, cap >>> 0, true);
  let o = 8;
  for (let i = 0; i < cap; i++) {
    const r = list[i] || [];
    dv.setUint16(o, (r[0] || 0) & 0xffff, true);
    dv.setUint16(o + 2, (r[1] || 0) & 0xffff, true);
    dv.setInt16(o + 4, Math.max(-32768, Math.min(32767, Math.round(r[2] || 0))), true);
    dv.setInt16(o + 6, Math.max(-32768, Math.min(32767, Math.round(r[3] || 0))), true);
    const rawDt = Number.isFinite(r[4]) ? r[4] : 16667;
    dv.setUint16(o + 8, Math.max(0, Math.min(65535, Math.round(rawDt / 10))), true);
    o += 10;
  }
  const u = new URL(baseUrl, 'https://alienlang.github.io/alien/games/');
  if (u.protocol !== 'https:' && u.protocol !== 'http:') throw new Error('Unsupported URL scheme');
  u.searchParams.set('replay', toBase64Url(buf));
  return u.toString();
}

export function decodeReplayFromLocation(search) {
  try {
    const p = new URLSearchParams(search || '');
    const raw = p.get('replay');
    if (!raw) return null;
    const bytes = fromBase64Url(raw);
    if (!bytes || bytes.byteLength < 8) return null;
    const dv = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
    const seed = (dv.getUint32(0, true) >>> 0) || 2049;
    const n = dv.getUint32(4, true);
    if (n > 300 || bytes.byteLength !== 8 + n * 10) return null;
    const inputs = [];
    let o = 8;
    for (let i = 0; i < n; i++) {
      const rawDt = dv.getUint16(o + 8, true) * 10;
      inputs.push({
        keysDown: dv.getUint16(o, true),
        keysPressed: dv.getUint16(o + 2, true),
        ptrX: dv.getInt16(o + 4, true),
        ptrY: dv.getInt16(o + 6, true),
        dtUs: Math.max(1000, Math.min(50000, rawDt)),
      });
      o += 10;
    }
    return { seed, inputs };
  } catch (_) {
    return null;
  }
}

// Standard Gamepad API poller returning canonical AGIN v1 key bitmask (UP=1, DOWN=2, LEFT=4, RIGHT=8, ACTION=16).
export function pollGamepadMask() {
  try {
    if (typeof navigator === 'undefined' || typeof navigator.getGamepads !== 'function') return 0;
    const pads = navigator.getGamepads();
    if (!pads) return 0;
    const n = Math.min(pads.length | 0, 16);
    let mask = 0;
    for (let i = 0; i < n; i++) {
      const p = pads[i];
      if (!p || !p.connected) continue;
      const ax0 = p.axes && p.axes.length > 0 ? p.axes[0] : 0;
      const ax1 = p.axes && p.axes.length > 1 ? p.axes[1] : 0;
      const b = p.buttons || [];
      if (ax1 < -0.35 || (b[12] && b[12].pressed)) mask |= 1;
      if (ax1 > 0.35 || (b[13] && b[13].pressed)) mask |= 2;
      if (ax0 < -0.35 || (b[14] && b[14].pressed)) mask |= 4;
      if (ax0 > 0.35 || (b[15] && b[15].pressed)) mask |= 8;
      if ((b[0] && b[0].pressed) || (b[1] && b[1].pressed) || (b[2] && b[2].pressed) || (b[7] && b[7].pressed)) mask |= 16;
    }
    return mask;
  } catch (_) {
    return 0;
  }
}

export function prefersReducedMotion() {
  try {
    return typeof window !== 'undefined' && typeof window.matchMedia === 'function'
      && !!window.matchMedia('(prefers-reduced-motion: reduce)')?.matches;
  } catch (_) {
    return false;
  }
}
