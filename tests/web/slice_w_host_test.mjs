#!/usr/bin/env node
// tests/web/slice_w_host_test.mjs: Slice W Part 2 browser-host suite (Node 22/24, zero deps).
// Verifies every golden_ui_v1_vectors.json case against the shipped ES modules, then drives
// the host through a scripted 18-export fake core and a minimal fake DOM: 4-phase commit,
// recovery, 3-in-10s breaker, Phase 2 intake/ACK proofs, poisoning discard, gesture ledger
// and cancel handoff, activation permits, native widgets, modal history, scaled LazyList
// scroll, the dev client, and the sw.js multi-generation state machine. Ends with static
// hygiene and the combined <= 24 KiB gzip budget for the seven core modules.
import { readFileSync, existsSync } from "node:fs";
import { gzipSync } from "node:zlib";
import { execFileSync } from "node:child_process";
import { createHash, createHmac, randomBytes, webcrypto } from "node:crypto";
import vm from "node:vm";
import path from "node:path";
import { fileURLToPath } from "node:url";

const ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), "../..");
const WEB = path.join(ROOT, "ext/touch/web");
const GOLDEN = [path.join(ROOT, "tests/touch/golden_ui_v1_vectors.json"),
  path.resolve(ROOT, "../../slice_w_spec/golden_ui_v1_vectors.json"), process.env.ALIEN_UI_GOLDEN || ""].find((p) => p && existsSync(p));
// Shipped codec plus the test-only core-side oracles (AMEV validation, Q16 pinch math) in ./am_web_ref.mjs.
const REF = path.join(ROOT, "tests/web/am_web_ref.mjs");
const P = { ...(await import(path.join(WEB, "am_web_codec.mjs"))), ...(await import(REF)) };
const amId = (k) => (k in P.AM ? P.AM[k] : P[k]);
const N = await import(path.join(WEB, "am_web_native.mjs"));
const M = await import(path.join(WEB, "am_web_measure.mjs"));
const G = await import(path.join(WEB, "am_web_gestures.mjs"));
const R = await import(path.join(WEB, "am_web_reconciler.mjs"));
const H = await import(path.join(WEB, "am_web_host.mjs"));
const D = await import(path.join(WEB, "am_web_dev_client.mjs"));

// ------------------------------------------------------------------ harness
let pass = 0, fail = 0, skip = 0, golden = 0;
const results = [];
const queue = [];
const test = (name, fn) => queue.push([name, fn]);
class AssertError extends Error {}
class SkipError extends Error {}
// Grapheme segmenter stand-in (ZWJ sequences + combining marks): some Node builds ship a small-ICU
// Intl.Segmenter that crashes the process, so the real one is probed in a child process instead.
const fakeSeg = { segment: (s) => Array.from(s.matchAll(/\P{M}\p{M}*(?:\u200D\P{M}\p{M}*)*/gu), (m) => ({ segment: m[0] })) };
const measurer = () => new M.TextMeasurer({ ctx: new FakeDoc().createElement("canvas").getContext("2d"), segmenter: fakeSeg });
const ok = (c, m = "assertion failed") => { if (!c) throw new AssertError(m); };
const show = (v) => (typeof v === "bigint" ? `${v}n` : JSON.stringify(v));
const eq = (a, b, m = "") => { if (!Object.is(a, b)) throw new AssertError(`${m} expected ${show(b)} got ${show(a)}`); };
const deq = (a, b, m = "") => { const x = JSON.stringify(a), y = JSON.stringify(b); if (x !== y) throw new AssertError(`${m} expected ${y} got ${x}`); };
const tick = () => new Promise((r) => setTimeout(r, 0));
const hex = (b) => Buffer.from(b).toString("hex");

// ------------------------------------------------------------- fake DOM
class FakeStyle { constructor() { Object.defineProperty(this, "_", { value: 1 }); } }
class FakeEl {
  constructor(doc, tag) {
    Object.assign(this, { ownerDocument: doc, tagName: tag.toUpperCase(), style: new FakeStyle(), children: [], parentNode: null,
      attrs: {}, dataset: {}, listeners: {}, _text: "", _scrollTop: 0, clientHeight: 0, scrollHeightOverride: null, anims: [] });
  }
  get firstChild() { return this.children[0] || null; }
  get textContent() { return this._text + this.children.map((c) => c.textContent).join(""); }
  set textContent(v) { this.children.forEach((c) => (c.parentNode = null)); this.children = []; this._text = String(v); }
  appendChild(c) {
    if (this.ownerDocument.failAppend && this.ownerDocument.failAppend(this, c)) throw new Error("injected DOM failure");
    c.remove(); c.parentNode = this; this.children.push(c); return c;
  }
  insertBefore(c, ref) {
    if (this.ownerDocument.failAppend && this.ownerDocument.failAppend(this, c)) throw new Error("injected DOM failure");
    if (c === ref) return c;
    c.remove(); c.parentNode = this;
    const i = ref ? this.children.indexOf(ref) : -1;
    if (i < 0) this.children.push(c); else this.children.splice(i, 0, c);
    return c;
  }
  replaceChildren(...cs) {
    if (this.ownerDocument.failReplace && this.ownerDocument.failReplace(this, cs)) throw new Error("injected DOM failure");
    this.children.forEach((c) => (c.parentNode = null)); this.children = []; this._text = "";
    for (const c of cs) this.appendChild(c);
  }
  remove() { if (this.parentNode) { const p = this.parentNode; p.children = p.children.filter((x) => x !== this); this.parentNode = null; } }
  setAttribute(k, v) { this.attrs[k] = String(v); }
  getAttribute(k) { return k in this.attrs ? this.attrs[k] : null; }
  removeAttribute(k) { delete this.attrs[k]; }
  addEventListener(t, f, o) { (this.listeners[t] ||= []).push({ f, o }); }
  dispatch(t, ev = {}) { const e = { type: t, isTrusted: true, eventPhase: 2, preventDefault() { this.defaultPrevented = true; }, ...ev }; for (const l of this.listeners[t] || []) l.f(e); return e; }
  getBoundingClientRect() { return { left: 0, top: 0, width: 0, height: 0 }; }
  get scrollHeight() { return this.scrollHeightOverride ?? (parseFloat(this.children[0]?.style.height) || 0); }
  get scrollTop() { return this._scrollTop; }
  set scrollTop(v) { this._scrollTop = Math.max(0, Math.min(v, Math.max(0, this.scrollHeight - this.clientHeight))); }
  animate(frames, opts) { const a = { frames, opts, playState: "running", cancel() { this.playState = "idle"; } }; this.anims.push(a); return a; }
  setPointerCapture(id) { this.captured = id; }
  click() { this.ownerDocument.clicked.push(this); }
  getContext() {
    return { font: "", measureText: (s) => ({ width: [...s].length * 8 }) };
  }
  find(pred) { if (pred(this)) return this; for (const c of this.children) { const r = c.find(pred); if (r) return r; } return null; }
}
class FakeDoc {
  constructor() { this.clicked = []; this.body = new FakeEl(this, "body"); this.documentElement = new FakeEl(this, "html"); this.activeElement = null; }
  createElement(t) { return new FakeEl(this, t); }
  getElementById() { return null; }
}
const fakeTimers = () => {
  let now = 0, id = 0;
  const t = { list: [], now: () => now,
    setTimeout(f, ms) { t.list.push({ id: ++id, at: now + ms, f }); return id; },
    clearTimeout(i) { t.list = t.list.filter((x) => x.id !== i); },
    advance(ms) { now += ms; for (;;) { const due = t.list.filter((x) => x.at <= now).sort((a, b) => a.at - b.at)[0]; if (!due) break; t.clearTimeout(due.id); due.f(); } } };
  return t;
};

// --------------------------------------------------------- AMBP builder
const u32 = (v) => { const b = Buffer.alloc(4); b.writeUInt32LE(v >>> 0); return b; };
const i32 = (v) => { const b = Buffer.alloc(4); b.writeInt32LE(v | 0); return b; };
const u16 = (v) => { const b = Buffer.alloc(2); b.writeUInt16LE(v); return b; };
const i64 = (v) => { const b = Buffer.alloc(8); b.writeBigInt64LE(BigInt(v)); return b; };
const OP = {
  create: (id, kind) => Buffer.concat([Buffer.from([1]), u32(id), Buffer.from([kind])]),
  root: (id) => Buffer.concat([Buffer.from([2]), u32(id)]),
  present: (entries) => Buffer.concat([Buffer.from([3, entries.length]), ...entries.map((e) => { const t = Buffer.from(e.title || ""); return Buffer.concat([u32(e.screen), u32(e.root), Buffer.from([e.pres]), u16(t.length), t]); })]),
  remove: (p, c) => Buffer.concat([Buffer.from([4]), u32(p), u32(c)]),
  destroy: (id) => Buffer.concat([Buffer.from([5]), u32(id)]),
  move: (p, c, i) => Buffer.concat([Buffer.from([6]), u32(p), u32(c), u32(i)]),
  insert: (p, c, i) => Buffer.concat([Buffer.from([7]), u32(p), u32(c), u32(i)]),
  i32: (id, prop, v) => Buffer.concat([Buffer.from([8]), u32(id), u16(prop), i32(v)]),
  str: (id, prop, s) => { const t = Buffer.from(s); return Buffer.concat([Buffer.from([9]), u32(id), u16(prop), u16(t.length), t]); },
  unset: (id, prop) => Buffer.concat([Buffer.from([10]), u32(id), u16(prop)]),
  bind: (id, ev, h) => Buffer.concat([Buffer.from([11]), u32(id), Buffer.from([ev]), u32(h)]),
  frame: (id, x, y, w, h) => Buffer.concat([Buffer.from([12]), u32(id), i32(x), i32(y), i32(w), i32(h)]),
  list: (id, o) => Buffer.concat([Buffer.from([13]), u32(id), u32(o.list), u32(o.total), u32(o.first), u32(o.end), i32(o.itemH),
    i64(o.total * o.itemH), i64(o.first * o.itemH), i64(o.restore || 0), u32(o.gen || 0), u32(o.jump || 0)]),
  scrollTo: (id, y, j) => Buffer.concat([Buffer.from([14]), u32(id), i64(y), u32(j)]),
};
const ambp = (flags, epoch, seq, ops) => new Uint8Array(Buffer.concat([u32(0x50424d41), u16(1), u16(flags), u32(epoch), u32(seq), u32(ops.length), ...ops]));
const amef = (epoch, effs) => new Uint8Array(Buffer.concat([u32(0x46454d41), u16(1), u16(0), u32(epoch), u32(effs.length),
  ...effs.map((e) => { const p = Buffer.from(e.payload); return Buffer.concat([u32(e.id), Buffer.from([e.kind, 0]), u16(p.length), p]); })]));
const decodeBatch = (b) => {
  const v = new DataView(b.buffer, b.byteOffset, b.length), n = v.getUint32(16, true), recs = [];
  let off = 20;
  for (let i = 0; i < n; i++) { const d = P.decodeEv(b, 2, off); if (d.status) throw new Error("bad AMEV from host " + d.status); recs.push(d.rec); off = d.next; }
  eq(off, b.length, "AMEV batch length");
  return { flags: v.getUint16(6, true), epoch: v.getUint32(8, true), seq: v.getUint32(12, true), recs };
};

// ------------------------------------------------- scripted 18-export fake core
const OUT = 64, BUF = [1024, 16384, 90000], CAP = [8192, 65536, 16384], DATA = 131072;
class FakeCore {
  constructor() {
    this.memory = new WebAssembly.Memory({ initial: 8 });
    Object.assign(this, { calls: [], st: 0, gen: 7, tok: 0n, view: 0, code: 1, seq: 0, unacked: null, staged: null, batches: [], ammrs: [],
      responses: [], recoverySpecs: [], aborts: [], commitScript: [], readScript: [], ackScript: [], trap: null, hasTree: false });
    const ex = { memory: this.memory };
    for (const n of H.WASM_EXPORTS) ex[n] = (...a) => {
      this.calls.push([n, ...a]);
      if (this.trap && this.trap.name === n && (!this.trap.when || this.trap.when())) throw new (this.trap.type || WebAssembly.RuntimeError)("trap");
      return this[n.slice(8)](...a);
    };
    this.exports = ex;
  }
  u8() { return new Uint8Array(this.memory.buffer); }
  setOut(o) {
    const v = new DataView(this.memory.buffer, OUT, 32);
    v.setInt32(0, o.status | 0, true); v.setUint32(4, o.flags | 0, true); v.setBigUint64(8, BigInt(o.token || 0), true);
    v.setUint32(16, o.ptr | 0, true); v.setUint32(20, o.len | 0, true); v.setUint32(24, o.meta0 | 0, true); v.setUint32(28, o.meta1 | 0, true);
  }
  data(b) { this.u8().set(b, DATA); return { ptr: DATA, len: b.length }; }
  stage(spec) {
    if (spec.rc !== undefined && !spec.patch && !spec.measure) { this.setOut({}); return spec.rc; }
    this.tok += 1n;
    if (spec.measure) { this.st = 3; this.pendingThen = spec.then; this.setOut({ status: spec.outStatus ?? 1, flags: 2, token: this.tok, ...this.data(spec.measure), meta0: spec.envGen ?? 1 }); return 1; }
    this.st = 4; this.staged = spec; this.setOut({ status: spec.outStatus ?? 2, flags: 1, token: this.tok, ...this.data(spec.patch) }); return 2;
  }
  respond(evs) { let r = this.responses.shift(); if (typeof r === "function") r = r(evs); return r || { rc: 0 }; }
  init(p, pol, tier) { if (this.st) return -21; if (p > 2 || tier > 2) return -1; this.st = 1; this.prof = [p, pol, tier]; this.setOut({}); return 0; }
  destroy() { this.st = 0; this.gen++; this.destroyed = (this.destroyed || 0) + 1; this.setOut({}); }
  turn_state() { return this.st; }
  instance_gen() { return this.gen; }
  out_ptr() { return OUT; }
  buf_ptr(k) { return BUF[k]; }
  buf_cap(k) { return CAP[k]; }
  load_bytecode(n) { if (this.st !== 1) return -21; this.bc = this.u8().slice(BUF[0], BUF[0] + n); this.st = 2; this.setOut({}); return 0; }
  step(n) {
    if (this.st !== 2) return this.st > 2 ? -16 : -1;
    if (this.unacked) return -17;
    const b = this.u8().slice(BUF[1], BUF[1] + n), d = decodeBatch(b);
    this.batches.push(d);
    return this.stage(this.respond(d.recs));
  }
  provide_measures(tok, n) {
    if (this.st !== 3 || tok !== this.tok) return -1;
    this.ammrs.push(this.u8().slice(BUF[2], BUF[2] + n));
    return this.stage(this.pendingThen);
  }
  commit(tok) {
    if (this.commitScript.length) { const c = this.commitScript.shift(); if (c.rc) { if (c.state !== undefined) this.st = c.state; return c.rc; } }
    if (this.st !== 4 || tok !== this.tok) return -1;
    const v = new DataView(this.staged.patch.buffer, this.staged.patch.byteOffset);
    this.view = v.getUint32(8, true); this.seq = v.getUint32(12, true);
    this.st = 2; this.hasTree = true;
    if (this.staged.effects) this.unacked = this.staged.effects;
    this.setOut({});
    return 0;
  }
  abort(tok, reason) { if ((this.st !== 3 && this.st !== 4) || tok !== this.tok) return -1; this.aborts.push(reason); this.st = 2; this.setOut({}); return 0; }
  emit_recovery_reset() {
    if (this.st !== 2) return -16;
    if (!this.hasTree) return -1;
    this.recoveries = (this.recoveries || 0) + 1;
    const s = this.recoverySpecs.shift() || this.recoverySpec?.();
    return s ? this.stage(s) : -1;
  }
  read_effects() {
    const s = this.readScript.shift();
    if (s) { this.setOut(s.out || {}); return s.rc | 0; }
    if (this.unacked) { this.setOut({ flags: 4, ...this.data(this.unacked), meta0: this.code }); return 0; }
    this.setOut({});
    return 0;
  }
  ack_effects() {
    const s = this.ackScript.shift();
    if (s) { if (s.clears) this.unacked = null; return s.rc; }
    this.unacked = null;
    this.setOut({});
    return 0;
  }
  committed_view_epoch() { return this.view; }
  committed_code_epoch() { return this.code; }
  committed_frame_seq() { return this.seq; }
  count(n) { return this.calls.filter((c) => c[0] === n).length; }
}

// Builds a host on a fake core + DOM with deterministic clocks.
function rig(o = {}) {
  const core = new FakeCore(), doc = new FakeDoc(), mount = doc.createElement("div"), timers = fakeTimers(), rafs = [];
  const nav = o.nav || { userActivation: { isActive: true } };
  const win = { devicePixelRatio: 2, innerWidth: 400, innerHeight: 800, matchMedia: () => ({ matches: false, addEventListener() {} }),
    getComputedStyle: () => ({}) };
  const faults = [];
  const host = new H.AlienWebHost({ wasm: { exports: core.exports }, doc, win, mount, navigator: nav, now: timers.now, timers,
    raf: (f) => rafs.push(f), onFault: (r) => faults.push(r), history: o.history, registry: o.registry, effects: o.effects, measurer: measurer() });
  const flushRaf = () => { const fs = rafs.splice(0); fs.forEach((f) => f()); };
  return { core, doc, mount, host, timers, rafs, flushRaf, faults, nav, win };
}
// Standard tree: root BOX(1) > [TEXT(2), BUTTON(3)] at epoch e.
const baseTree = (e, extra = []) => ambp(1, e, 1, [OP.create(1, 0), OP.create(2, 4), OP.create(3, 5), OP.root(1),
  OP.insert(1, 2, 0), OP.insert(1, 3, 1), OP.str(2, 100, "hello\n\nworld"), OP.str(3, 100, "Go"), OP.bind(3, 2, 77),
  OP.frame(1, 0, 0, 6400, 12800), OP.frame(2, 160, 320, 3200, 800), OP.frame(3, 0, 1600, 1600, 640), ...extra]);
async function booted(o = {}) {
  const r = rig(o);
  r.core.responses.push(() => ({ patch: o.tree || baseTree(1), effects: o.effects0 }));
  eq(r.host.start(new Uint8Array([0x41, 0x4d, 0x42, 0x43])), 0, "start");
  await tick();
  eq(r.host.state, "READY", "booted state");
  return r;
}

// =============================================================== 1. golden vectors
const J = GOLDEN ? JSON.parse(readFileSync(GOLDEN, "utf8")) : null;
test("golden: fixture located (tests/touch or slice_w_spec)", () => ok(J, "golden_ui_v1_vectors.json not found; set ALIEN_UI_GOLDEN"));
test("golden: contract 1.0 + profiles", () => {
  eq(J.contract_version, "1.0");
  for (const [k, v] of Object.entries(J.profiles)) { eq(amId(k), v, k); golden++; }
});
test("golden: every frozen id", () => {
  for (const grp of Object.values(J.frozen_ids)) for (const [k, v] of Object.entries(grp)) { eq(amId(k), v, k); golden++; }
});
test("golden: 91-entry Q16 cos table + symmetry", () => {
  eq(J.cos_q16_quarter_wave_91.length, 91);
  J.cos_q16_quarter_wave_91.forEach((v, k) => { eq(P.COS_Q16[k], v, "cos " + k); eq(Math.round(Math.cos((k * Math.PI) / 180) * 65536), v); golden++; });
  for (let k = 0; k < 360; k++) {
    ok(Math.abs(P.cosDeg(k) - Math.cos((k * Math.PI) / 180) * 65536) <= 0.5 + 1e-9, "cosDeg " + k);
    ok(Math.abs(P.sinDeg(k) - Math.sin((k * Math.PI) / 180) * 65536) <= 0.5 + 1e-9, "sinDeg " + k);
  }
});
test("golden: T*R*S point (140.000, 12.679) + inverse + CSS order", () => {
  const t = J.trs_golden_point;
  const [x, y] = P.trsMap(t.frame_w_pt, t.frame_h_pt, t.tx_q4, t.ty_q4, t.rot_q4, t.scale_q8, t.local_x_pt, t.local_y_pt);
  ok(Math.abs(x - t.expected_x_pt) <= t.epsilon_pt && Math.abs(y - t.expected_y_pt) <= t.epsilon_pt, `got ${x},${y}`);
  const [u, v] = P.trsInvert(t.frame_w_pt, t.frame_h_pt, t.tx_q4, t.ty_q4, t.rot_q4, t.scale_q8, x, y);
  ok(Math.abs(u - t.local_x_pt) < 1e-9 && Math.abs(v - t.local_y_pt) < 1e-9, "inverse");
  eq(P.cssTransform(t.tx_q4, t.ty_q4, t.rot_q4, t.scale_q8), "translate3d(30px, -20px, 0) rotate(30deg) scale(2)");
  golden++;
});
test("golden: rgba signed i32 renders as the same CSS color", async () => {
  for (const c of J.rgba_signed_i32) {
    const tree = ambp(1, 1, 1, [OP.create(1, 0), OP.root(1), OP.i32(1, 1, c.expected_i32), OP.frame(1, 0, 0, 16, 16)]);
    const r = await booted({ tree });
    eq(r.host.rec.els.get(1).el.style.backgroundColor, `rgba(${c.r}, ${c.g}, ${c.b}, ${c.a / 255})`, "rgba " + c.expected_i32);
    golden++;
  }
});
test("golden: 13 pinch-translate-delta vectors bit-exact", () => {
  eq(J.pinch_translate_delta_vectors.length, 13);
  for (const v of J.pinch_translate_delta_vectors) {
    const i = v.input, r = P.pinchTranslateDelta(i.t0x, i.t0y, i.s0, i.rot0, i.scale_q8, i.min_s_q8, i.max_s_q8, i.f0x, i.f0y, i.dfx, i.dfy, i.w_q4, i.h_q4);
    for (const k of Object.keys(v.expected)) eq(r[k], v.expected[k], `${v.name}.${k}`);
    golden++;
  }
});
test("golden: 10 exact 44-byte AMEV records (decode, fields, re-encode)", () => {
  eq(J.amev_wire_vectors.length, 10);
  for (const v of J.amev_wire_vectors) {
    const b = new Uint8Array(Buffer.from(v.hex, "hex")), d = P.decodeEv(b, v.profile);
    eq(d.status, v.expect_status, v.name);
    eq(b.length - 44, b[2] | (b[3] << 8), v.name + " str_len");
    if (d.rec) {
      for (const k of ["kind", "arg0", "arg2", "arg4"]) if (k in v) eq(d.rec[k], v[k], `${v.name}.${k}`);
      if ("arg1_u" in v) eq(d.rec.arg1, v.arg1_u, v.name + ".arg1_u");
      if ("arg3_u" in v) eq(d.rec.arg3, v.arg3_u, v.name + ".arg3_u");
      if ("expected_pinch_fx" in v) eq(P.pinchFx(d.rec.arg1), v.expected_pinch_fx);
      if ("expected_vx" in v) { eq(P.panVx(d.rec.arg1), v.expected_vx); eq(P.panVy(d.rec.arg1), v.expected_vy); eq(P.packVel(v.expected_vx, v.expected_vy), v.arg1_u); }
      if (v.expect_f7_is_empty_str) eq(d.rec.str, "");
      if ("text" in v) eq(d.rec.str, v.text);
      if (!P.STR_EVENTS.has(v.kind)) eq(d.rec.str, null, v.name + " f7 nil");
      eq(hex(P.encodeEv(d.rec)), v.hex, v.name + " re-encode");
      eq(hex(P.encodeEv({ ...d.rec, arg1: v.arg1_u ?? d.rec.arg1 })), v.hex);
    }
    golden++;
  }
});
test("golden: 8 AM_EFF_NATIVE framing vectors", () => {
  eq(J.eff_native_framing_vectors.length, 8);
  for (const v of J.eff_native_framing_vectors) { eq(P.parseNativePayload(v.payload).status, v.expect_status, v.name); golden++; }
});
test("golden: 8 flat JSON / raw-surrogate service vectors (validator + live dispatch)", async () => {
  eq(J.json_service_validation_vectors.length, 8);
  for (const v of J.json_service_validation_vectors) {
    eq(N.validateServiceBody(v.service, v.body) ? 0 : -26, v.expect_status, v.name);
    const calls = [], nav = { userActivation: { isActive: true }, share: async (o) => calls.push(o), clipboard: { writeText: async (t) => calls.push(t) } };
    const reg = N.installStandardServices(new N.AlienWebNativeRegistry(), { navigator: nav, document: new FakeDoc() });
    const r = await N.dispatchNative(reg, `${v.service}\n${v.body}`, new G.ActivationPermit(), nav);
    eq(r.status, v.expect_status, v.name + " dispatch");
    eq(calls.length, v.expect_status ? 0 : 1, v.name + " zero OS side effects on reject");
    golden++;
  }
});
test("golden: 15 https_url accept/reject vectors", () => {
  eq(J.https_url_vectors.length, 15);
  for (const v of J.https_url_vectors) { eq(N.isHttpsUrl(v.url), v.accept, v.url); golden++; }
});

// ======================================================== 2. protocol codecs
test("protocol: profile admission matrix (hole 10, 11..14, 15..18, bindable 18)", () => {
  for (const p of [0, 1, 2]) {
    ok(!P.evAdmitted(p, 10) && !P.evBindable(p, 10), "hole 10");
    for (let k = 1; k <= 9; k++) ok(P.evAdmitted(p, k));
    for (let k = 11; k <= 14; k++) eq(P.evAdmitted(p, k), p >= 1);
    for (let k = 15; k <= 18; k++) eq(P.evAdmitted(p, k), p === 2);
  }
  deq([2, 3, 4, 5, 6, 11, 12, 15, 16, 17, 18].filter((k) => P.evBindable(2, k)).length, 11);
  ok(!P.evBindable(1, 15) && !P.evBindable(0, 11));
  eq(P.viewCount(1), 12); eq(P.viewCount(2), 13); eq(P.capMask(1), 0x1f); eq(P.capMask(2), 0x3f);
  ok(P.effAdmitted(2, 6) && !P.effAdmitted(1, 6));
  ok(P.propValid(2, 23, 16) && !P.propValid(2, 23, 15) && !P.propValid(2, 23, 4097) && !P.propValid(1, 23, 256));
  ok(P.propValid(2, 26, -5760) && !P.propValid(2, 26, 5761) && !P.propValid(2, 28, 4) && !P.propValid(2, 29, 3));
  for (const [id, hi] of [[19, 256], [20, 1], [21, 2], [22, 7]]) {
    ok(!P.propValid(0, id, 0) && P.propValid(1, id, 0) && P.propValid(1, id, hi) && !P.propValid(1, id, -1) && !P.propValid(1, id, hi + 1), `wave3 prop ${id}`);
    ok(P.propValid(2, id, 0) && P.propValid(2, id, hi) && !P.propValid(2, id, -1) && !P.propValid(2, id, hi + 1), `ui_v1 prop ${id}`);
  }
  for (const [id, hi] of [[30, 4], [31, 4], [32, 1]]) {
    ok(!P.propValid(1, id, 0) && P.propValid(2, id, 0) && P.propValid(2, id, hi) && !P.propValid(2, id, -1) && !P.propValid(2, id, hi + 1), `form prop ${id}`);
  }
  ok(P.propIsStr(2, 109) && !P.propIsStr(1, 108) && P.propIsStr(1, 107));
});
test("protocol: AMEV batch header + record framing", () => {
  const b = P.encodeEvBatch(1, 5, 9, [{ kind: 2, target: 3, handler: 4, arg3: 5 }, { kind: 4, target: 1, handler: 2, str: "h\u00e9" }]);
  const d = decodeBatch(b);
  eq(d.flags, 1); eq(d.epoch, 5); eq(d.seq, 9); eq(d.recs[1].str, "h\u00e9"); eq(b.length, 20 + 44 + 44 + 3);
  eq(P.decodeEv(new Uint8Array(44).fill(0).map((x, i) => (i === 0 ? 2 : i === 1 ? 1 : 0)), 2).status, -1, "pad must be 0");
  const bad = P.encodeEv({ kind: 18, target: 1, handler: 1, str: "a\0b" });
  eq(P.decodeEv(bad, 2).status, -1, "NUL in native str");
  const badU = new Uint8Array([...P.encodeEv({ kind: 4, target: 1, handler: 1, str: "ab" })]); badU[44] = 0xff;
  eq(P.decodeEv(badU, 2).status, -24, "invalid utf8");
  eq(P.decodeEv(P.encodeEv({ kind: 17, target: 1, handler: 1, arg1: 1 }), 2).status, -1, "double tap arg1 must be 0");
  eq(P.decodeEv(P.encodeEv({ kind: 16, target: 1, handler: 1, aux: 1 }), 2).status, -1, "aux_seq 0 for 15..18");
  eq(P.decodeEv(P.encodeEv({ kind: 15, target: 0, handler: 1, arg0: 256 }), 2).status, -1, "nonzero target");
  eq(P.decodeEv(P.encodeEv({ kind: 18, target: 1, handler: 1, str: "x".repeat(4097) }), 2).status, -1, "4096 cap");
});
test("protocol: AMBP decode, profile gating and malformed rejection", () => {
  const ok2 = P.decodeAmbp(baseTree(3), 2);
  eq(ok2.ops.length, 12); ok(ok2.reset); eq(ok2.viewEpoch, 3);
  const thr = (b, prof, m) => { let t = false; try { P.decodeAmbp(b, prof); } catch (e) { t = e instanceof P.AmInvalid; } ok(t, m); };
  thr(ambp(0, 1, 1, [OP.create(1, 12)]), 1, "NATIVE view under WAVE3");
  thr(ambp(0, 1, 1, [OP.bind(1, 18, 1)]), 1, "bind 18 under WAVE3");
  thr(ambp(0, 1, 1, [OP.bind(1, 10, 1)]), 2, "bind hole 10");
  thr(ambp(0, 1, 1, [OP.i32(1, 23, 256)]), 0, "UI prop under LEGACY");
  thr(ambp(0, 1, 1, [OP.i32(1, 28, 9)]), 2, "curve range");
  thr(ambp(2, 1, 1, []), 2, "reserved flag");
  thr(ambp(0, 1, 1, [OP.create(0, 0)]), 2, "node id 0");
  thr(ambp(0, 1, 1, [Buffer.from([0x10])]), 2, "unknown opcode");
  thr(ambp(0, 1, 2, [OP.create(1, 0)]).slice(0, 24), 2, "truncated");
  thr(new Uint8Array([...ambp(0, 1, 1, [OP.root(0)]), 0]), 2, "trailing");
  thr(ambp(0, 1, 1, [OP.frame(1, 0, 0, P.AM.AM_Q4_COORD_MAX + 1, 16)]), 2, "SET_FRAME w > Q4MAX");
  thr(ambp(0, 1, 1, [OP.frame(1, 0, 0, 16, P.AM.AM_Q4_COORD_MAX + 1)]), 2, "SET_FRAME h > Q4MAX");
  let err9 = null;
  try { P.decodeAmbp(ambp(0, 1, 1, [Buffer.from([3, 9])]), 2); } catch (e) { err9 = e; }
  ok(err9 instanceof P.AmInvalid && err9.message === "pr", "PRESENT_STACK d > 8 rejected before entry loop");
  const mkStack = (n) => OP.present(Array.from({ length: n }, (_, i) => ({ screen: i + 1, root: i + 1, pres: 1, title: "" })));
  thr(ambp(0, 1, 1, [mkStack(9)]), 2, "PRESENT_STACK with 9 complete entries rejected");
  eq(P.decodeAmbp(ambp(0, 1, 1, [mkStack(8)]), 2).ops[0].entries.length, 8, "PRESENT_STACK depth 8 accepted");
  eq(P.decodeAmbp(ambp(0, 1, 1, [OP.root(0)]), 2).ops[0].id, 0, "SET_ROOT 0 unmounts");
});
test("protocol: AMEF / AMMQ / AMMR codecs", () => {
  const a = P.decodeAmef(amef(4, [{ id: 9, kind: 6, payload: "native.share\n{}" }]));
  eq(a.codeEpoch, 4); eq(a.effects[0].id, 9); eq(Buffer.from(a.effects[0].payload).toString(), "native.share\n{}");
  const q = Buffer.concat([u32(0x514d4d41), u16(1), u16(2), Buffer.from(new BigUint64Array([0x1122334455667788n]).buffer), u32(3), u32(1),
    u32(5), u16(0), u16(400), i32(224), i32(800), u16(0), u16(2), Buffer.from("hi")]);
  const d = P.decodeAmmq(new Uint8Array(q));
  eq(d.token, 0x1122334455667788n); eq(d.envGen, 3); eq(d.reqs[0].text, "hi"); eq(d.reqs[0].maxWQ4, 800);
  const r = P.encodeAmmr(2, d.token, 3, [{ id: 5, w: 10, h: 20 }]);
  eq(r.length, 36); eq(new DataView(r.buffer).getBigUint64(8, true), d.token);
});

// ================================================= 3. host 4-phase transaction
test("host: rejects instances missing any of the 18 exports or memory", () => {
  const core = new FakeCore();
  for (const n of H.WASM_EXPORTS) {
    const ex = { ...core.exports }; delete ex[n];
    let t = false; try { new H.AlienWebHost({ wasm: { exports: ex }, doc: new FakeDoc(), mount: new FakeDoc().createElement("div"), win: {} }); } catch { t = true; }
    ok(t, "missing " + n);
  }
  eq(H.WASM_EXPORTS.length, 18);
});
test("host: boot -> VIEWPORT -> FULL_RESET publish (frames via left/top, ZWSP text plan)", async () => {
  const r = await booted();
  deq(r.core.prof, [2, 63, 1]);
  const ev = r.core.batches[0].recs[0];
  eq(ev.kind, 1); eq(ev.arg0, 32, "dpr 2 -> scale 32"); eq(ev.arg1, 6400); eq(ev.arg2, 12800); eq(ev.aux, 1);
  const t = r.host.rec.els.get(2).el;
  eq(t.style.left, "10px"); eq(t.style.top, "20px"); eq(t.style.width, "200px"); eq(t.style.transform, "");
  eq(t.textContent, "hello\n\u200B\nworld"); eq(t.style.whiteSpace, "pre"); eq(t.style.overflow, "hidden");
  eq(t.style.lineHeight, "17.5px", "ceil(14*1.25*16)/16");
  eq(r.host.rec.main.children[0], r.host.rec.els.get(1).el);
  eq(r.host.applied[0], 1); ok(r.host.hasTree);
});
test("host: AMMQ round answered with Q4-ceil AMMR bound to measure_env_gen", async () => {
  const r = rig();
  const q = Buffer.concat([u32(0x514d4d41), u16(1), u16(1), Buffer.alloc(8), u32(1), u32(1), u32(4), u16(0), u16(400), i32(224), i32(10000), u16(0), u16(5), Buffer.from("abcde")]);
  r.core.responses.push(() => ({ measure: new Uint8Array(q), envGen: 1, then: { patch: baseTree(1) } }));
  r.host.start(new Uint8Array(4)); await tick();
  const a = r.core.ammrs[0], v = new DataView(a.buffer);
  eq(v.getUint32(16, true), 1, "env gen"); eq(v.getUint32(24, true), 4); eq(v.getInt32(28, true), 640, "5 chars * 8px * 16"); eq(v.getInt32(32, true), 280);
  eq(r.host.state, "READY");
});
test("host: stale AMMQ measure_env_gen aborts (VALIDATION) and re-queues VIEWPORT", async () => {
  const r = rig();
  r.core.responses.push(() => ({ measure: new Uint8Array(Buffer.concat([u32(0x514d4d41), u16(1), u16(1), Buffer.alloc(8), u32(9), u32(0)])), envGen: 9 }));
  r.core.responses.push(() => ({ patch: baseTree(1) }));
  r.host.start(new Uint8Array(4)); await tick(); await tick();
  deq(r.core.aborts, [1]); eq(r.core.ammrs.length, 0); eq(r.core.batches.length, 2); eq(r.host.state, "READY");
});
test("host: Phase 1 invalid on first tree -> FAULTED without emit_recovery_reset", async () => {
  const r = rig();
  r.core.responses.push(() => ({ patch: ambp(1, 1, 1, [OP.create(1, 12), OP.root(1)]) })); // NATIVE without kind
  r.host.start(new Uint8Array(4)); await tick();
  eq(r.host.state, "FAULTED"); deq(r.core.aborts, [1]); eq(r.core.count("am_wasm_emit_recovery_reset"), 0); eq(r.core.destroyed, 1);
  eq(r.host.rec.main.children[0].attrs.role, "alert", "static fallback notice");
});
const invalidPatch = (e, s) => ambp(0, e, s, [OP.i32(99, 8, 1)]); // unknown node
test("host: Phase 1 invalid -> abort(VALIDATION) -> recovery FULL_RESET rebuild", async () => {
  const r = await booted();
  r.core.responses.push(() => ({ patch: invalidPatch(1, 2) }));
  r.core.recoverySpecs.push({ patch: baseTree(2) });
  r.host.enqueue({ kind: 8, arg1: 1, arg3: 1 }); await tick();
  deq(r.core.aborts, [1]); eq(r.core.recoveries, 1); eq(r.host.state, "READY"); eq(r.host.applied[0], 2);
  eq(r.host.rec.els.get(2).el.textContent, "hello\n\u200B\nworld");
});
test("host: exact 2-attempt recovery bound -> FAULTED", async () => {
  const r = await booted();
  r.core.responses.push(() => ({ patch: invalidPatch(1, 2) }));
  r.core.recoverySpecs.push({ patch: invalidPatch(2, 1) }, { patch: invalidPatch(3, 1) }, { patch: baseTree(4) });
  r.host.enqueue({ kind: 8, arg3: 1 }); await tick();
  eq(r.core.recoveries, 2, "exactly two attempts"); eq(r.host.state, "FAULTED"); deq(r.core.aborts, [1, 1, 1]);
});
test("host: 3 validation aborts within 10 s trip the breaker -> FAULTED", async () => {
  const r = await booted();
  for (let i = 0; i < 3; i++) {
    r.core.responses.push(() => ({ patch: invalidPatch(r.host.applied[0], 2) }));
    r.core.recoverySpecs.push({ patch: baseTree(10 + i) });
  }
  for (let i = 0; i < 2; i++) { r.host.enqueue({ kind: 8 }); await tick(); eq(r.host.state, "READY"); r.timers.advance(1000); }
  r.host.enqueue({ kind: 8 }); await tick();
  eq(r.host.state, "FAULTED"); eq(r.core.recoveries, 2, "third abort faults before recovery");
});
test("host: aborts spaced > 10 s apart never trip the breaker", async () => {
  const r = await booted();
  for (let i = 0; i < 4; i++) {
    r.core.responses.push(() => ({ patch: invalidPatch(r.host.applied[0], 2) }));
    r.core.recoverySpecs.push({ patch: baseTree(20 + i) });
    r.host.enqueue({ kind: 8 }); await tick(); r.timers.advance(6000);
  }
  eq(r.host.state, "READY"); eq(r.core.recoveries, 4);
});
test("host: Phase 2 known-uncommitted (rc<0, PATCH) -> abort(HOST_RESET) -> recovery", async () => {
  const r = await booted();
  r.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.str(3, 100, "x")]) }));
  r.core.commitScript.push({ rc: -7 });
  r.core.recoverySpecs.push({ patch: baseTree(2) });
  r.host.enqueue({ kind: 8 }); await tick();
  deq(r.core.aborts, [2]); eq(r.core.recoveries, 1); eq(r.host.state, "READY");
});
test("host: Phase 2 rc<0 with turn_state IDLE_READY -> FAULTED", async () => {
  const r = await booted();
  r.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.str(3, 100, "x")]) }));
  r.core.commitScript.push({ rc: -1, state: 2 });
  r.host.enqueue({ kind: 8 }); await tick();
  eq(r.host.state, "FAULTED"); eq(r.core.recoveries, undefined);
});
const shareEff = (id, body = '{"text":"hi"}') => ({ id, kind: 6, payload: "native.share\n" + body });
test("host: Phase 2 empty read skips ACK", async () => {
  const r = await booted();
  eq(r.core.count("am_wasm_ack_effects"), 0); eq(r.core.count("am_wasm_read_effects"), 1);
});
test("host: Phase 2 clean ACK proves completion; effect dispatched once with result event", async () => {
  const shared = [];
  const r = await booted({ nav: { userActivation: { isActive: true }, share: async (o) => shared.push(o) }, effects0: amef(1, [{ id: 5, kind: 6, payload: "native.share\n{}" }]) });
  eq(r.core.count("am_wasm_ack_effects"), 1); eq(r.core.count("am_wasm_read_effects"), 1);
  await tick(); await tick();
  const res = r.core.batches.flatMap((b) => b.recs).find((x) => x.kind === 9);
  ok(res, "EFFECT_RESULT queued"); eq(res.arg1, 5); eq(res.arg2, -31, "boot turn has no permit"); eq(res.arg3, 1); eq(res.str, "");
  eq(shared.length, 0);
});
test("host: Phase 2 initial read error -> FAULTED, no dispatch, no recovery", async () => {
  const shared = [];
  const r = rig({ nav: { userActivation: { isActive: true }, share: async (o) => shared.push(o) } });
  r.core.responses.push(() => ({ patch: baseTree(1), effects: amef(1, [shareEff(1)]) }));
  r.core.readScript.push({ rc: -16 });
  r.host.start(new Uint8Array(4)); await tick();
  eq(r.host.state, "FAULTED"); eq(r.core.count("am_wasm_emit_recovery_reset"), 0); eq(r.core.count("am_wasm_ack_effects"), 0);
  ok(!r.host.rec.els.size, "nothing published");
});
test("host: AmWasmOut.status must match rc (1=measure, 2=patch) per Contract v1.0", async () => {
  const r1 = rig();
  r1.core.responses.push(() => ({ patch: baseTree(1), outStatus: 0 }));
  r1.host.start(new Uint8Array(4)); await tick();
  eq(r1.host.state, "FAULTED");
  const r2 = rig();
  r2.core.responses.push(() => ({ measure: ammq(1, [1]), then: { patch: baseTree(1) }, outStatus: 0 }));
  r2.host.start(new Uint8Array(4)); await tick();
  eq(r2.host.state, "FAULTED");
});
test("host: Phase 2 invalid AmWasmOut bounds -> FAULTED", async () => {
  const r = rig();
  r.core.responses.push(() => ({ patch: baseTree(1), effects: amef(1, [shareEff(1)]) }));
  r.core.readScript.push({ rc: 0, out: { flags: 4, ptr: 0xfffffff0, len: 64 } });
  r.host.start(new Uint8Array(4)); await tick();
  eq(r.host.state, "FAULTED");
});
test("host: Phase 2 ACK fail then proving probe -> success, single dispatch", async () => {
  const r = rig();
  r.core.responses.push(() => ({ patch: baseTree(1), effects: amef(1, [shareEff(1)]) }));
  r.core.readScript.push(null);
  r.core.readScript.length = 0;
  r.core.ackScript.push({ rc: -1, clears: true });
  r.host.start(new Uint8Array(4)); await tick(); await tick(); await tick();
  eq(r.host.state, "READY"); eq(r.core.count("am_wasm_ack_effects"), 1); eq(r.core.count("am_wasm_read_effects"), 2);
  eq(r.core.batches.flatMap((b) => b.recs).filter((x) => x.kind === 9).length, 1);
});
test("host: Phase 2 probe error -> FAULTED (never Recovery), staged FIFO discarded", async () => {
  const r = rig();
  r.core.responses.push(() => ({ patch: baseTree(1), effects: amef(1, [shareEff(1)]) }));
  r.core.ackScript.push({ rc: -1 });
  r.core.readScript.push(null);
  r.core.readScript.length = 0;
  const realRead = r.core.read_effects.bind(r.core);
  let n = 0;
  r.core.read_effects = () => (++n === 2 ? -16 : realRead());
  r.host.start(new Uint8Array(4)); await tick(); await tick();
  eq(r.host.state, "FAULTED"); eq(r.core.count("am_wasm_emit_recovery_reset"), 0); deq(r.host.fifo, []);
});
test("host: Phase 2 unproven final ACK (3 attempts + 3 probes) -> FAULTED without dispatch", async () => {
  const shared = [];
  const r = rig({ nav: { userActivation: { isActive: true }, share: async (o) => shared.push(o) } });
  r.core.responses.push(() => ({ patch: baseTree(1), effects: amef(1, [shareEff(1)]) }));
  r.core.ackScript.push({ rc: -1 }, { rc: -1 }, { rc: -1 });
  r.host.start(new Uint8Array(4)); await tick(); await tick();
  eq(r.host.state, "FAULTED"); eq(r.core.count("am_wasm_ack_effects"), 3); eq(r.core.count("am_wasm_read_effects"), 4);
  eq(r.core.count("am_wasm_emit_recovery_reset"), 0); eq(shared.length, 0);
});
test("host: poisoning trap (RangeError in step) -> zero further export calls, no destroy", async () => {
  const r = await booted();
  r.core.trap = { name: "am_wasm_step", type: RangeError };
  r.host.enqueue({ kind: 8 }); await tick();
  eq(r.host.state, "FAULTED"); eq(r.core.calls.at(-1)[0], "am_wasm_step", "trapping call is the last export call");
  const before = r.core.calls.length;
  r.host.enqueue({ kind: 8 }); r.host.emitDirect({ kind: 2, target: 3, handler: 77, arg3: 1 }, null); r.host.destroy(); await tick();
  eq(r.core.calls.length, before, "zero exports after poisoning"); eq(r.core.destroyed, undefined);
  ok(r.faults[0].startsWith("trap"));
});
test("host: poisoning trap inside commit (RuntimeError) discards instance", async () => {
  const r = await booted();
  r.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.str(3, 100, "x")]) }));
  r.core.trap = { name: "am_wasm_commit" };
  const before = r.core.calls.length;
  r.host.enqueue({ kind: 8 }); await tick();
  eq(r.host.state, "FAULTED"); eq(r.core.calls.at(-1)[0], "am_wasm_commit");
  eq(r.core.calls.length - before, 4, "buf_cap/ptr + step + commit only");
  eq(r.host.rec.els.size, 0, "UI torn down");
});
test("host: normal destroy calls am_wasm_destroy exactly once", async () => {
  const r = await booted();
  r.host.destroy(); r.host.destroy();
  eq(r.core.destroyed, 1); eq(r.host.state, "DESTROYED");
});

// ===================================== 4. Phase 3, gesture ledger and cancel handoff
const pinchTree = (e, h = 50) => baseTree(e, [OP.bind(2, 15, h), OP.bind(2, 16, h + 1)]);
const recsOf = (r, from = 0) => r.core.batches.slice(from).map((b) => b.recs);
test("host: Phase 3 throw before clearing a recognizer -> promote ledger, teardown, recovery, cancel enqueued", async () => {
  const r = await booted({ tree: pinchTree(1) });
  r.host.gesture(2, 15, true);
  const ledger = r.host.ledger;
  ok(Object.isFrozen(ledger));
  r.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.str(3, 100, "boom")]) }));
  let once = true;
  r.doc.failReplace = () => false;
  r.doc.failAppend = () => false;
  const orig = r.host.rec.apply.bind(r.host.rec);
  r.host.rec.apply = (...a) => { if (once) { once = false; throw new Error("injected Phase 3 failure"); } return orig(...a); };
  r.core.recoverySpecs.push({ patch: pinchTree(2, 60) });
  const from = r.core.batches.length;
  r.host.enqueue({ kind: 8 }); await tick(); await tick();
  eq(r.host.state, "READY"); eq(r.core.recoveries, 1); deq(r.core.aborts, [], "token consumed: no abort");
  const cancels = recsOf(r, from).flat().filter((x) => x.kind === 15);
  eq(cancels.length, 1); deq([cancels[0].arg0, cancels[0].arg1, cancels[0].arg2, cancels[0].arg3, cancels[0].arg4, cancels[0].aux, cancels[0].handler], [256, 0, 0, 2, 3, 0, 60]);
  deq(r.host.preReset, [], "snapshot cleared after handoff"); deq(r.host.ledger, [], "ledger swapped to EMPTY on reset");
});
test("host: Phase 3 throw after clearing a recognizer still cancels from the pre-publish snapshot", async () => {
  const r = await booted({ tree: pinchTree(1) });
  r.host.gesture(2, 16, true);
  r.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.bind(2, 16, 0), OP.str(3, 100, "z")]) }));
  const orig = r.host.rec.apply.bind(r.host.rec); let n = 0;
  r.host.rec.apply = (node, ...a) => { const out = orig(node, ...a); if (++n === 2) throw new Error("late Phase 3 failure"); return out; };
  r.core.recoverySpecs.push({ patch: pinchTree(2, 70) });
  const from = r.core.batches.length;
  r.host.enqueue({ kind: 8 }); await tick(); await tick();
  const c = recsOf(r, from).flat().filter((x) => x.kind === 16);
  eq(c.length, 1, "PAN cancel"); eq(c[0].arg0, 0); eq(c[0].arg4, 3); eq(c[0].handler, 71); eq(c[0].arg3, 2);
});
test("host: cancel-enqueue failure keeps preResetActiveGestures and queue intact (failure-atomic)", async () => {
  const r = await booted({ tree: pinchTree(1) });
  r.host.gesture(2, 15, true);
  r.core.responses.push(() => ({ patch: pinchTree(2) }));
  const realQ = r.host.cancelQ;
  r.host.cancelQ = { length: 0, concat() { throw new Error("OOM"); }, splice: () => [] };
  r.host.enqueue({ kind: 8 }); await tick();
  eq(r.host.preReset.length, 1, "snapshot intact"); deq(r.host.preReset[0], [2, 15]);
  r.host.cancelQ = realQ;
  r.core.responses.push(() => ({ patch: pinchTree(3) }));
  const from = r.core.batches.length;
  r.host.enqueue({ kind: 8 }); await tick(); await tick();
  const c = recsOf(r, from).flat().filter((x) => x.kind === 15);
  eq(c.length, 1, "delivered on the next reset"); eq(c[0].arg3, 3); deq(r.host.preReset, []);
});
test("host: clean non-recovery FULL_RESET drains cancels before already-queued fresh input", async () => {
  const r = await booted({ tree: pinchTree(1) });
  r.host.gesture(2, 16, true);
  r.core.responses.push(() => { r.host.queue.push({ kind: 8, arg1: 2 }); return { patch: pinchTree(2, 80) }; }, () => ({ rc: 0 }), () => ({ rc: 0 }));
  const from = r.core.batches.length;
  r.host.enqueue({ kind: 8, arg1: 1 });
  await tick(); await tick();
  const seq = recsOf(r, from).map((b) => b.map((x) => `${x.kind}:${x.kind === 16 ? x.arg4 : x.arg1}`).join(","));
  deq(seq, ["8:1", "16:3", "8:2"], "reset turn, then cancel turn, then fresh input");
});
test("host: FULL_RESET from a flushed rAF turn drains its cancels before the direct event", async () => {
  const r = await booted({ tree: pinchTree(1) });
  r.host.gesture(2, 15, true);
  r.host.emitContinuous({ kind: 15, target: 2, handler: 50, arg0: 300, arg3: 1, arg4: 1 });
  r.core.responses.push(() => ({ patch: pinchTree(2, 50) }), () => ({ rc: 0 }), () => ({ rc: 0 }));
  const from = r.core.batches.length;
  r.host.rec.els.get(3).el.dispatch("click", {});
  deq(recsOf(r, from).map((b) => b.map((x) => `${x.kind}:${x.arg4}`).join(",")), ["15:1", "15:3"],
    "cancel turn runs inside the direct dispatch; the epoch-1 TAP is then revalidated and dropped as stale");
});
test("host: two consecutive FULL_RESETs without an intervening begin emit exactly one cancel", async () => {
  const r = await booted({ tree: pinchTree(1) });
  r.host.gesture(2, 15, true);
  r.core.responses.push(() => ({ patch: pinchTree(2) }), () => ({ rc: 0 }), () => ({ patch: pinchTree(3) }), () => ({ rc: 0 }));
  const from = r.core.batches.length;
  r.host.enqueue({ kind: 8 }); await tick(); await tick();
  r.host.enqueue({ kind: 8 }); await tick(); await tick();
  eq(recsOf(r, from).flat().filter((x) => x.kind === 15).length, 1);
});
test("host: ordinary patch retains only surviving recognizers in nextLiveActiveGestures", async () => {
  const r = await booted({ tree: pinchTree(1) });
  r.host.gesture(2, 15, true); r.host.gesture(2, 16, true); r.host.gesture(3, 16, true);
  r.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.bind(2, 16, 0)]) }));
  r.host.enqueue({ kind: 8 }); await tick();
  deq(r.host.ledger, [[2, 15]]); ok(Object.isFrozen(r.host.ledger));
});

// ============================================ 5. gestures, permits, FIFO flush
test("gestures: touch-action table, ledger immutability, cancel batch", () => {
  eq(G.touchActionFor(false, false), "pan-y"); eq(G.touchActionFor(true, false), "pan-y"); eq(G.touchActionFor(true, true), "none"); eq(G.touchActionFor(false, true), "none");
  const a = G.ledgerAdd(G.EMPTY_LEDGER, 1, 15), b = G.ledgerAdd(a, 2, 16), c = G.ledgerRemove(b, 1, 15);
  ok(Object.isFrozen(a) && Object.isFrozen(b) && Object.isFrozen(c) && Object.isFrozen(b[0]));
  deq(a, [[1, 15]]); deq(b, [[1, 15], [2, 16]]); deq(c, [[2, 16]]); eq(G.ledgerAdd(b, 1, 15), b); eq(G.ledgerRemove(c, 2, 16), G.EMPTY_LEDGER);
  const batch = G.buildCancelBatch(b, (id, k) => (id === 1 ? 9 : 0), 4);
  deq(batch, [{ kind: 15, target: 1, handler: 9, arg0: 256, arg1: 0, arg2: 0, arg3: 4, arg4: 3, aux: 0 }]);
});
test("gestures: permit issued only for trusted click/pointerup/touchend/keydown with live activation; single use", () => {
  const nav = { userActivation: { isActive: true } };
  ok(G.issuePermit({ isTrusted: true, type: "click", eventPhase: 2 }, nav));
  for (const ev of [{ isTrusted: false, type: "click", eventPhase: 2 }, { isTrusted: true, type: "mousedown", eventPhase: 2 },
    { isTrusted: true, type: "click", eventPhase: 0 }, null]) eq(G.issuePermit(ev, nav), null);
  eq(G.issuePermit({ isTrusted: true, type: "keydown", eventPhase: 2 }, { userActivation: { isActive: false } }), null);
  const p = G.issuePermit({ isTrusted: true, type: "touchend", eventPhase: 2 }, {});
  ok(p.tryConsume()); ok(!p.tryConsume()); const q = new G.ActivationPermit(); q.revoke(); ok(!q.tryConsume());
});
test("gestures: coalescer keeps FIFO, coalesces only phase=1 per (target, kind)", () => {
  const out = [], fs = [], c = new G.Coalescer((q) => out.push(q), (f) => fs.push(f));
  c.push({ kind: 15, target: 1, arg4: 0 }); c.push({ kind: 15, target: 1, arg4: 1, arg0: 300 }); c.push({ kind: 16, target: 2, arg4: 1 });
  c.push({ kind: 15, target: 1, arg4: 1, arg0: 400 }); c.push({ kind: 15, target: 1, arg4: 2 });
  eq(fs.length, 1); fs[0]();
  deq(out[0].map((r) => [r.kind, r.arg4, r.arg0 ?? null]), [[15, 0, null], [15, 1, 400], [16, 1, null], [15, 2, null]]);
});
const tapTree = (e, extra = []) => baseTree(e, [OP.bind(2, 17, 41), OP.bind(2, 2, 40), ...extra]);
test("gestures: TAP-only fires immediately with a permit; TAP+DOUBLE_TAP defers 300 ms / 24 px", async () => {
  const r = await booted({ tree: tapTree(1) });
  const btn = r.host.rec.els.get(3).el, txt = r.host.rec.els.get(2).el;
  eq(txt.style.touchAction, "pan-y");
  let from = r.core.batches.length;
  btn.dispatch("click", { clientX: 1, clientY: 1 });
  eq(recsOf(r, from).flat()[0].kind, 2, "immediate TAP"); eq(recsOf(r, from).flat()[0].handler, 77);
  from = r.core.batches.length;
  txt.dispatch("click", { clientX: 10, clientY: 10 });
  eq(r.core.batches.length, from, "TAP deferred");
  r.timers.advance(299); eq(r.core.batches.length, from);
  r.timers.advance(1); await tick();
  eq(recsOf(r, from).flat()[0].kind, 2, "TAP after 300 ms");
  from = r.core.batches.length;
  txt.dispatch("click", { clientX: 10, clientY: 10 }); r.timers.advance(200);
  txt.dispatch("click", { clientX: 20, clientY: 20 }); r.timers.advance(400); await tick();
  const evs = recsOf(r, from).flat();
  eq(evs.length, 1); eq(evs[0].kind, 17); eq(evs[0].arg1, 0); eq(evs[0].arg4, 0);
  from = r.core.batches.length;
  txt.dispatch("click", { clientX: 10, clientY: 10 }); r.timers.advance(100);
  txt.dispatch("click", { clientX: 60, clientY: 10 }); r.timers.advance(400); await tick();
  eq(recsOf(r, from).flat().filter((x) => x.kind === 2).length, 1, "far second click re-arms (no DOUBLE_TAP)");
});
test("gestures: touch pointerup fires TAP immediately (0 ms) and suppresses trailing ghost click; drag/cancel ignored", async () => {
  const r = await booted({ tree: tapTree(1) });
  const btn = r.host.rec.els.get(3).el;
  eq(btn.style.cursor, "pointer");
  let from = r.core.batches.length;
  btn.dispatch("pointerdown", { pointerType: "touch", pointerId: 5, isPrimary: true, clientX: 50, clientY: 60 });
  btn.dispatch("pointerup", { pointerType: "touch", pointerId: 5, isPrimary: true, isTrusted: true, eventPhase: 2, clientX: 52, clientY: 61 });
  deq(recsOf(r, from).flat().map((x) => x.kind), [2], "immediate TAP on touch pointerup");
  btn.dispatch("click", { isTrusted: true, eventPhase: 2, clientX: 52, clientY: 61 });
  eq(recsOf(r, from).flat().length, 1, "trailing synthetic click suppressed (no double-fire)");
  // Drag > 10px + trailing synthetic click must NOT fire TAP
  from = r.core.batches.length;
  btn.dispatch("pointerdown", { pointerType: "touch", pointerId: 6, isPrimary: true, clientX: 50, clientY: 60 });
  btn.dispatch("pointermove", { pointerType: "touch", pointerId: 6, clientX: 50, clientY: 85 });
  btn.dispatch("pointerup", { pointerType: "touch", pointerId: 6, clientX: 50, clientY: 85 });
  btn.dispatch("click", { isTrusted: true, detail: 1, clientX: 50, clientY: 85 });
  eq(recsOf(r, from).flat().length, 0, "scroll drag + trailing click does not fire TAP");
  // Keyboard activation (detail: 0) near (0,0) is NEVER swallowed by touch ghost-click suppression
  from = r.core.batches.length;
  btn.dispatch("pointerdown", { pointerType: "touch", pointerId: 8, isPrimary: true, clientX: 4, clientY: 4 });
  btn.dispatch("pointerup", { pointerType: "touch", pointerId: 8, isPrimary: true, isTrusted: true, eventPhase: 2, clientX: 4, clientY: 4 });
  btn.dispatch("click", { isTrusted: true, detail: 0, eventPhase: 2, clientX: 0, clientY: 0 });
  deq(recsOf(r, from).flat().map((x) => x.kind), [2, 2], "keyboard detail=0 click is never swallowed");
  // Ghost-click suppression survives tree reset() and mount capture listener blocks ghost click on new button
  r.host.gestures.reset();
  const cap = r.mount.dispatch("click", { isTrusted: true, detail: 1, clientX: 4, clientY: 4 });
  eq(cap.defaultPrevented, true, "mount capture listener suppresses post-reset ghost click");
  // pointercancel must NOT fire touch tap
  from = r.core.batches.length;
  btn.dispatch("pointerdown", { pointerType: "touch", pointerId: 7, isPrimary: true, clientX: 50, clientY: 60 });
  btn.dispatch("pointercancel", { pointerType: "touch", pointerId: 7, clientX: 50, clientY: 60 });
  btn.dispatch("pointerup", { pointerType: "touch", pointerId: 7, clientX: 50, clientY: 60 });
  eq(recsOf(r, from).flat().length, 0, "pointercancel clears pending touch tap");
  // Unbinding TAP clears cursor
  r.host.rec.gestures.sync(btn, 3, {});
  eq(btn.style.cursor, "", "unbinding TAP clears pointer cursor");
  // Pre-reset LONG timer is cancelled on reset() (proved BEFORE any second pointerdown)
  const r2 = await booted({ tree: baseTree(1, [OP.bind(2, 3, 90), OP.bind(3, 2, 77)]) });
  const lpEl = r2.host.rec.els.get(2).el, b2 = r2.host.rec.els.get(3).el;
  from = r2.core.batches.length;
  lpEl.dispatch("pointerdown", { pointerType: "touch", pointerId: 9, isPrimary: true, clientX: 20, clientY: 20 });
  r2.host.gestures.reset();
  r2.timers.advance(600);
  eq(recsOf(r2, from).flat().length, 0, "reset() cancels pre-reset LONG timer before any later event");
  // Bubbling pointerdown on a TAP parent does NOT cancel child's LONG timer (same event object)
  const evB = { type: "pointerdown", pointerType: "touch", pointerId: 11, isPrimary: true, clientX: 20, clientY: 20 };
  for (const l of lpEl.listeners.pointerdown) l.f(evB);
  for (const l of b2.listeners.pointerdown) l.f(evB);
  r2.timers.advance(500);
  deq(recsOf(r2, from).flat().map((x) => x.kind), [3], "bubbling pointerdown on TAP parent preserves child LONG timer");
  // Touch on a <span> child of a native <button> inside a TAP ancestor clears stale guard & is NOT hijacked on pointerup or click
  b2.dispatch("pointerdown", { pointerType: "touch", pointerId: 12, isPrimary: true, clientX: 40, clientY: 40 });
  b2.dispatch("pointerup", { pointerType: "touch", pointerId: 12, isPrimary: true, isTrusted: true, eventPhase: 2, clientX: 40, clientY: 40 });
  const natBtn = { tagName: "BUTTON", parentNode: b2 }, natSpan = { tagName: "SPAN", parentNode: natBtn };
  r2.mount.dispatch("pointerdown", { pointerType: "touch", target: natSpan, clientX: 40, clientY: 40 });
  from = r2.core.batches.length;
  b2.dispatch("pointerdown", { pointerType: "touch", pointerId: 13, isPrimary: true, target: natSpan, clientX: 40, clientY: 40 });
  b2.dispatch("pointerup", { pointerType: "touch", pointerId: 13, isPrimary: true, target: natSpan, clientX: 40, clientY: 40 });
  const natClick = r2.mount.dispatch("click", { isTrusted: true, detail: 1, target: natSpan, clientX: 40, clientY: 40 });
  b2.dispatch("click", { isTrusted: true, detail: 1, target: natSpan, clientX: 40, clientY: 40 });
  eq(natClick.defaultPrevented, undefined, "new touch on native button child clears stale guard & keeps click live");
  eq(recsOf(r2, from).flat().length, 0, "TAP ancestor does not emit TAP on native button child pointerup or click");
});
test("gestures: PINCH-only touchmove preventDefault only with >= 2 touches; ctrl+wheel only", async () => {
  const r = await booted({ tree: baseTree(1, [OP.bind(2, 15, 50)]) });
  const el = r.host.rec.els.get(2).el;
  eq(el.style.touchAction, "pan-y");
  eq(el.dispatch("touchmove", { touches: [{ clientX: 1, clientY: 1 }] }).defaultPrevented, undefined);
  el.dispatch("touchstart", { touches: [{ clientX: 0, clientY: 0 }, { clientX: 100, clientY: 0 }] });
  eq(el.dispatch("touchmove", { touches: [{ clientX: 0, clientY: 0 }, { clientX: 200, clientY: 0 }] }).defaultPrevented, true);
  deq(r.host.ledger, [[2, 15]]);
  el.dispatch("touchend", { touches: [] }); deq(r.host.ledger, []);
  r.flushRaf(); await tick();
  const ev = r.core.batches.at(-1).recs.filter((x) => x.kind === 15).map((x) => [x.arg4, x.arg0]);
  deq(ev, [[0, 256], [1, 512], [2, 512]]);
  eq(el.dispatch("wheel", { ctrlKey: false, deltaY: 5 }).defaultPrevented, undefined);
  eq(el.dispatch("wheel", { ctrlKey: true, deltaY: -10, clientX: 5, clientY: 5 }).defaultPrevented, true);
});
test("gestures: PAN-bound uses touch-action none + pointer capture, cumulative parent-space deltas, cancel", async () => {
  const r = await booted({ tree: baseTree(1, [OP.bind(2, 16, 51), OP.i32(1, 23, 512)]) });
  const el = r.host.rec.els.get(2).el;
  eq(el.style.touchAction, "none");
  el.dispatch("pointerdown", { pointerId: 1, clientX: 10, clientY: 10 }); eq(el.captured, 1);
  r.timers.advance(100);
  el.dispatch("pointermove", { pointerId: 1, clientX: 30, clientY: 10 });
  el.dispatch("pointercancel", { pointerId: 1 });
  r.flushRaf(); await tick();
  const ev = r.core.batches.at(-1).recs.map((x) => [x.arg4, x.arg0, x.arg2]);
  deq(ev, [[0, 0, 0], [1, 160, 0], [3, 0, 0]], "parent scale 2x halves the delta (20px -> 10pt = 160 Q4)");
  eq(P.panVx(r.core.batches.at(-1).recs[1].arg1), 100);
});
test("host: direct event flushes pending rAF turns first (permit null), then revalidates and runs", async () => {
  const r = await booted({ tree: baseTree(1, [OP.bind(2, 15, 50)]) });
  r.host.emitContinuous({ kind: 15, target: 2, handler: 50, arg0: 256, arg3: 1, arg4: 0 });
  const from = r.core.batches.length;
  r.host.rec.els.get(3).el.dispatch("click", {});
  const order = recsOf(r, from).map((b) => b.map((x) => x.kind).join(","));
  deq(order, ["15", "2"]);
  r.host.emitContinuous({ kind: 15, target: 2, handler: 50, arg0: 256, arg3: 1, arg4: 0 });
  r.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.bind(3, 2, 0)]) }));
  const f2 = r.core.batches.length;
  r.host.emitDirect({ kind: 2, target: 3, handler: 77, arg3: 1 }, { isTrusted: true, type: "click", eventPhase: 2 });
  deq(recsOf(r, f2).map((b) => b.length), [1], "TAP dropped: binding removed by the flushed turn");
});
const shareTree = (e) => baseTree(e, [OP.bind(3, 2, 77)]);
test("host: trusted click permit reaches activation-sensitive effect; scripted click gets -31; single-use exhaustion", async () => {
  const shared = [];
  const nav = { userActivation: { isActive: true }, share: async (o) => shared.push(o) };
  const r = await booted({ nav, tree: shareTree(1) });
  r.core.responses.push(() => ({ patch: ambp(0, 1, 2, []), effects: amef(1, [shareEff(11), shareEff(12)]) }));
  r.host.rec.els.get(3).el.dispatch("click", { isTrusted: true });
  await tick(); await tick();
  eq(shared.length, 1, "exactly one share per permit");
  const res = r.core.batches.flatMap((b) => b.recs).filter((x) => x.kind === 9).map((x) => [x.arg1, x.arg2]);
  deq(res.sort(), [[11, 0], [12, -31]]);
  r.core.responses.push(() => ({ patch: ambp(0, 1, 3, []), effects: amef(1, [shareEff(13)]) }));
  r.host.rec.els.get(3).el.dispatch("click", { isTrusted: false });
  await tick(); await tick();
  eq(shared.length, 1, "scripted el.click() never reaches navigator.share");
  ok(r.core.batches.flatMap((b) => b.recs).some((x) => x.kind === 9 && x.arg1 === 13 && x.arg2 === -31));
});
test("host: flushed rAF turn effects run with permit = null (-31) in FIFO order", async () => {
  const shared = [], logs = [];
  const r = await booted({ nav: { userActivation: { isActive: true }, share: async (o) => shared.push(o) }, tree: baseTree(1, [OP.bind(2, 15, 50)]),
    effects: { 2: (p) => logs.push(Buffer.from(p).toString()) } });
  r.core.responses.push(() => ({ patch: ambp(0, 1, 2, []), effects: amef(1, [{ id: 1, kind: 2, payload: "a" }, shareEff(2), { id: 3, kind: 2, payload: "b" }]) }));
  r.host.emitContinuous({ kind: 15, target: 2, handler: 50, arg0: 256, arg3: 1, arg4: 0 });
  r.host.rec.els.get(3).el.dispatch("click", { isTrusted: true });
  await tick(); await tick();
  deq(logs, ["a", "b"]); eq(shared.length, 0);
  ok(r.core.batches.flatMap((b) => b.recs).some((x) => x.kind === 9 && x.arg1 === 2 && x.arg2 === -31));
});

// ================================================ 6. native widgets + services
function widgetRegistry(log, o = {}) {
  const reg = new N.AlienWebNativeRegistry();
  reg.registerView("alienpic.world_card", { create(kind, ctx) {
    log.push("create:" + kind); log.ctx = ctx;
    if (o.failCreate) throw new Error("factory create failed");
    const el = new FakeDoc().createElement("div");
    return { el, updateConfig(c) { log.push("cfg:" + c); if (o.failCfg && c === o.failCfg) throw new Error("bad cfg"); },
      setFrame(w, h) { log.push(`frame:${w}x${h}`); }, destroy() { log.push("destroy"); } };
  } });
  return reg;
}
const nativeTree = (e, cfg = '{"id":1}', extra = []) => ambp(1, e, 1, [OP.create(1, 0), OP.create(2, 12), OP.root(1), OP.insert(1, 2, 0),
  OP.str(2, 108, "alienpic.world_card"), OP.str(2, 109, cfg), OP.bind(2, 18, 33), OP.frame(1, 0, 0, 6400, 6400), OP.frame(2, 0, 0, 3200, 1600), ...extra]);
test("native: registry is per-instance default-deny with strict ids", () => {
  const a = new N.AlienWebNativeRegistry(), b = new N.AlienWebNativeRegistry();
  a.registerEffect("x.y", () => 0);
  ok(a.effect("x.y") && !b.effect("x.y") && !a.view("alienpic.world_card"));
  let t = 0; for (const bad of ["Bad", "", "a".repeat(65), "a b"]) { try { a.registerView(bad, { create() {} }); } catch { t++; } }
  eq(t, 4);
  ok(Object.isFrozen(a.effect("x.y")) && a.effect("x.y").activationSensitive === false);
});
test("native: create -> updateConfig -> setFrame; NATIVE_EVENT with captured mount_gen + bind_gen revalidation", async () => {
  const log = [], reg = widgetRegistry(log);
  const r = await booted({ registry: reg, tree: nativeTree(1) });
  deq(log.slice(0, 3), ["create:alienpic.world_card", 'cfg:{"id":1}', "frame:200x100"]);
  const from = r.core.batches.length;
  ok(log.ctx.emitEvent(7, 3, -4, '{"bookmarked":true}', null)); await tick();
  const ev = recsOf(r, from).flat()[0];
  deq([ev.kind, ev.target, ev.handler, ev.arg0, ev.arg1, ev.arg2, ev.arg3, ev.arg4, ev.str], [18, 2, 33, 7, 3, -4, 1, 0, '{"bookmarked":true}']);
  ok(!log.ctx.emitEvent(2 ** 31, 0, 0, "", null), "event_code pinned to int32");
  ok(!log.ctx.emitEvent(1, 0, 0, "a\0b", null), "NUL rejected");
  r.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.bind(2, 18, 34)]) }));
  log.ctx.emitEvent(1, 0, 0, "", null); // snapshot taken under bind_gen g, queued
  r.host.guard(() => r.host.turn([{ kind: 8 }], null)); // a rebind turn commits first
  await tick(); await tick();
  eq(r.core.batches.flatMap((b) => b.recs).filter((x) => x.kind === 18 && x.handler === 33).length, 1, "stale bind_gen snapshot dropped");
  r.core.responses.push(() => ({ patch: ambp(0, 1, 3, [OP.str(2, 109, "")]) }));
  r.host.enqueue({ kind: 8 }); await tick();
  ok(log.includes("cfg:"), "config change -> updateConfig");
});
test("native: factory create throw -> inert placeholder, generations invalidated, events ignored", async () => {
  const log = [], reg = widgetRegistry(log, { failCreate: true });
  const r = await booted({ registry: reg, tree: nativeTree(1) });
  const rr = r.host.rec.els.get(2);
  eq(rr.el.children.length, 0); eq(rr.nat.mount, -1); ok(rr.nat.scope.signal.aborted);
  ok(!log.ctx.emitEvent(1, 0, 0, "", null)); eq(r.host.state, "READY");
});
test("native: retained updateConfig throw -> invalidate, destroy, placeholder; unregistered kind stays inert", async () => {
  const log = [], reg = widgetRegistry(log, { failCfg: "bad" });
  const r = await booted({ registry: reg, tree: nativeTree(1) });
  r.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.str(2, 109, "bad")]) }));
  r.host.enqueue({ kind: 8 }); await tick();
  ok(log.includes("destroy")); const rr = r.host.rec.els.get(2); eq(rr.nat.mount, -1); eq(rr.el.children.length, 0);
  ok(!log.ctx.emitEvent(1, 0, 0, "", null)); eq(r.host.state, "READY");
  const r2 = await booted({ tree: nativeTree(1) });
  eq(r2.host.rec.els.get(2).el.children.length, 0, "unregistered kind -> placeholder");
});
test("native: Phase 1 rejects NATIVE_KIND swap, non-leaf native, native in LazyList, bad config, 18 on non-native", async () => {
  const sh = R.prepare(P.decodeAmbp(nativeTree(1), 2), R.emptyShadow()).sh;
  const bad = (ops, m, reset = 0, base = sh) => { let t = false; try { R.prepare(P.decodeAmbp(ambp(reset, 1, 2, ops), 2), base); } catch (e) { t = e instanceof P.AmInvalid; } ok(t, m); };
  bad([OP.str(2, 108, "other.kind")], "kind swap");
  bad([OP.create(9, 0), OP.insert(2, 9, 0)], "native leaf");
  bad([OP.unset(2, 108)], "unset kind");
  bad([OP.str(2, 109, "x".repeat(8193))], "config cap");
  bad([OP.str(2, 109, "a\0")], "config NUL");
  bad([OP.bind(1, 18, 1)], "18 on non-native");
  bad([OP.str(1, 108, "a.b")], "kind on non-native");
  bad([OP.create(5, 9), OP.create(6, 12), OP.str(6, 108, "a.b"), OP.root(5), OP.insert(5, 6, 0)], "native in LazyList", 1);
  bad([OP.create(5, 12), OP.root(5)], "missing kind", 1);
});
test("native: standard services map browser errors and use a detached noopener anchor", async () => {
  const doc = new FakeDoc(), mk = (name) => { const e = new Error(name); e.name = name; return e; };
  const run = async (svc, body, nav) => (await N.dispatchNative(N.installStandardServices(new N.AlienWebNativeRegistry(), { navigator: nav, document: doc }), `${svc}\n${body}`, new G.ActivationPermit(), nav)).status;
  for (const [n, st] of [["AbortError", -30], ["NotAllowedError", -31], ["InvalidStateError", -26]]) eq(await run("native.share", '{"text":"a"}', { share: async () => { throw mk(n); } }), st);
  eq(await run("native.share", '{"title":"t"}', { share: async () => 0 }), -26, "text or url required");
  eq(await run("native.share", '{"text":"a"}', {}), -31, "no Web Share: no silent clipboard fallback");
  eq(await run("native.clipboard", '{"text":"a"}', { clipboard: { writeText: async () => { throw mk("NotAllowedError"); } } }), -25);
  eq(await run("native.clipboard", '{"text":""}', { clipboard: { writeText: async () => 0 } }), -26);
  eq(await run("native.open_url", '{"url":"https://example.com/@zorp"}', {}), 0);
  const a = doc.clicked[0];
  eq(a.href, "https://example.com/@zorp"); eq(a.target, "_blank"); eq(a.rel, "noopener noreferrer"); eq(a.parentNode, null, "detached");
  eq(await run("native.open_url", '{"url":"javascript:alert(1)"}', {}), -26);
  eq(await run("native.unknown", "{}", {}), -25, "default-deny service");
  const reg = N.installStandardServices(new N.AlienWebNativeRegistry(), { navigator: {}, document: doc });
  eq((await N.dispatchNative(reg, 'native.open_url\n{"url":"https://example.com"}', null, {})).status, -31, "no permit");
  eq((await N.dispatchNative(reg, 'native.open_url\n{"url":"https://example.com"}', new G.ActivationPermit(), { userActivation: { isActive: false } })).status, -31, "inactive activation");
});

// ====================================== 7. reconciler: modal history, scroll, sheet
function fakeHistory() {
  const h = { entries: [{ state: null }], i: 0, pending: [], log: [] };
  Object.defineProperty(h, "state", { get: () => h.entries[h.i].state });
  Object.assign(h, {
    pushState(s) { h.entries.splice(h.i + 1); h.entries.push({ state: s }); h.i++; h.log.push("push"); },
    replaceState(s) { h.entries[h.i] = { state: s }; h.log.push("replace"); },
    back() { h.log.push("back"); h.pending.push(-1); },
    forward() { h.pending.push(1); },
    settle(mh) { while (h.pending.length) { h.i = Math.max(0, Math.min(h.entries.length - 1, h.i + h.pending.shift())); mh.pop({ state: h.state }); } },
  });
  return h;
}
function modalRig(declines = false) {
  const h = fakeHistory(), m = { count: 0, pops: 0 };
  const mh = new R.ModalHistory(h, "H1", () => m.count, (done) => { m.pops++; if (!declines) m.count = Math.max(0, m.count - 1); done(); });
  return { h, m, mh, set(n) { const p = m.count; m.count = n; mh.changed(p, n); } };
}
test("modal history: open pushes marker on tagged base; app close -> single back", () => {
  const { h, m, mh, set } = modalRig();
  mh.resume(); set(1);
  eq(h.entries.length, 2); ok(h.entries[0].state.amBase && h.entries[0].state.hostId === "H1"); deq(h.state, { amModal: true, amBase: false, hostId: "H1", markerSeq: 1 });
  set(0); eq(h.log.filter((x) => x === "back").length, 1); ok(mh.cleanup);
  h.settle(mh); ok(!mh.cleanup); eq(mh.active, 0); eq(m.pops, 0, "no NAV_POP for app close");
});
test("modal history: Back-driven close emits NAV_POP once, no double-Back", () => {
  const { h, m, mh, set } = modalRig();
  mh.resume(); set(1); h.back(); h.settle(mh);
  eq(m.pops, 1); eq(m.count, 0); eq(h.log.filter((x) => x === "back").length, 1); eq(mh.active, 0);
});
test("modal history: declined pop re-pushes; stacked 2 -> 1 re-pushes", () => {
  const d = modalRig(true); d.mh.resume(); d.set(1); d.h.back(); d.h.settle(d.mh);
  eq(d.m.pops, 1); eq(d.mh.active > 0, true); eq(d.h.state.amModal, true, "declined: marker restored");
  const s = modalRig(); s.mh.resume(); s.set(2); s.h.back(); s.h.settle(s.mh);
  eq(s.m.count, 1); ok(s.mh.active > 0 && s.h.state.amModal, "stacked 2 -> 1 keeps one live marker");
});
test("modal history: Escape close; open->close->open->close within one popstate latency leaves zero dead marker", () => {
  const { h, mh, set } = modalRig();
  mh.resume(); set(1); set(0); set(1); set(0);
  h.settle(mh);
  eq(h.i, 0); ok(h.state.amBase, "settled on the tagged base"); eq(h.log.filter((x) => x === "push").length, 1, "no second marker pushed");
  eq(mh.active, 0); ok(!mh.cleanup);
});
test("modal history: racing traversal lands on stale marker while modal reopened -> reclaim in place", () => {
  const { h, mh, set } = modalRig();
  mh.resume(); set(1); set(0); set(1);
  h.i = 1; const n = h.entries.length; h.pending = [];
  mh.pop({ state: h.state });
  eq(h.entries.length, n, "replaceState, not push"); ok(mh.active > 1); eq(h.state.markerSeq, mh.active);
});
test("modal history: Forward onto dead marker with modalCount 0 -> back, no NAV_POP", () => {
  const { h, m, mh, set } = modalRig();
  mh.resume(); set(1); set(0); h.settle(mh);
  h.i = 1; mh.pop({ state: h.state });
  eq(h.log.at(-1), "back"); eq(m.pops, 0); ok(mh.cleanup); h.settle(mh); ok(!mh.cleanup);
});
test("modal history: pageshow/init reconciliation (count 0 clears in place; count>0 reclaims or pushes)", () => {
  const a = modalRig(); a.h.entries[0].state = { amModal: true, hostId: "OLD", markerSeq: 4 }; a.mh.cleanup = true; a.mh.resume();
  ok(!a.mh.cleanup); eq(a.h.state.amModal, false); eq(a.h.state.markerSeq, 0); eq(a.h.entries.length, 1);
  const b = modalRig(); b.m.count = 1; b.h.entries = [{ state: { amBase: true, hostId: "OLD" } }, { state: { amModal: true, hostId: "OLD", markerSeq: 9 } }];
  b.h.i = 1; b.mh.resume();
  eq(b.h.entries.length, 2, "reclaimed in place (no push on a stale marker)"); eq(b.h.state.hostId, "H1"); eq(b.h.state.markerSeq, b.mh.active);
  b.h.back(); b.h.settle(b.mh); eq(b.m.pops, 1, "Back closes reclaimed modal");
  const c = modalRig(); c.m.count = 1; c.h.entries[0].state = { app: 1 }; c.mh.resume();
  eq(c.h.entries.length, 2); eq(c.h.entries[0].state.app, 1); ok(c.h.entries[0].state.amBase);
  c.h.back(); c.h.settle(c.mh); eq(c.m.pops, 1);
});
test("scroll: sentinel clip, 10K rows unscaled, reachable-range scaled mapping with exact bottom", () => {
  eq(R.sentinelPx(10000 * 340 * 16), 3400000); eq(R.sentinelPx(6e6 * 16), R.AM_WEB_MAX_SENTINEL_PX);
  const maxLog = 6e6 * 16 - 800 * 16, maxPhys = 4194304 - 800;
  eq(R.fwdScroll(0, maxLog, maxPhys), 0); eq(R.fwdScroll(maxLog, maxLog, maxPhys), maxPhys); eq(R.fwdScroll(5, 0, 100), 0);
  eq(R.invScroll(maxPhys - 0.6, maxLog, maxPhys, 1), maxLog, "bottom within eps"); eq(R.invScroll(0, maxLog, maxPhys, 1), 0);
  const mid = R.fwdScroll(maxLog / 2, maxLog, maxPhys); eq(R.invScroll(mid, maxLog, maxPhys, 1), maxLog / 2);
  eq(R.invScroll(10, 0, 0, 1), 0, "collapsed range");
});
test("scroll: LazyList track/window DOM, restore, echo suppression, no-patch window transform, SCROLL emission", async () => {
  const lw = { list: 7, total: 10000, first: 0, end: 10, itemH: 340 * 16, restore: 0 };
  const tree = ambp(1, 1, 1, [OP.create(1, 9), OP.create(2, 0), OP.root(1), OP.insert(1, 2, 0), OP.frame(1, 0, 0, 6400, 12800), OP.frame(2, 0, 0, 6400, 5440), OP.list(1, lw)]);
  const r = await booted({ tree });
  const L = r.host.rec.els.get(1), outer = L.el;
  eq(outer.attrs.role, "list"); eq(outer.style.overscrollBehaviorY, "contain"); eq(L.track.style.height, "3400000px"); eq(L.track.style.overflow, "hidden");
  eq(L.win.parentNode, L.track); eq(r.host.rec.els.get(2).el.parentNode, L.win);
  outer.clientHeight = 800;
  outer._scrollTop = 1000; outer.dispatch("scroll");
  r.flushRaf(); await tick();
  const ev = r.core.batches.at(-1).recs[0];
  deq([ev.kind, ev.target, ev.arg0, ev.arg1, ev.arg3, ev.arg4, ev.aux], [6, 1, 16000, 12800, 1, 0, 1]);
  eq(L.win.style.transform, "translate3d(0, 0px, 0)", "1:1 window anchored at origin");
  r.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.scrollTo(1, 32000, 1)]) }));
  r.host.enqueue({ kind: 8 }); await tick();
  eq(outer.scrollTop, 2000); const n = r.core.batches.length;
  outer.dispatch("scroll"); r.flushRaf(); await tick();
  eq(r.core.batches.length, n, "programmatic echo suppressed");
});
test("sheet: large top gap = safe_top + 54 px; medium ~50%; sheet layer scrolls", async () => {
  const vp = { hQ4: 800 * 16, safeTopQ4: 47 * 16 };
  const g = R.sheetGeometry(vp, 0); eq(800 - g.height, 47 + 54); eq(R.sheetGeometry(vp, 1).height, Math.round(g.large / 2));
  const tree = ambp(1, 1, 1, [OP.create(1, 0), OP.create(5, 1), OP.root(1), OP.present([{ screen: 0, root: 5, pres: 2, title: "Photo" }]),
    OP.i32(5, 29, 1), OP.frame(1, 0, 0, 6400, 12800), OP.frame(5, 0, 0, 6400, 10000)]);
  const r = await booted({ tree });
  const layer = r.host.rec.layers[0];
  eq(layer.attrs.role, "dialog"); eq(layer.style.overflowY, "auto"); eq(layer.style.bottom, "0");
  eq(layer.style.height, R.sheetGeometry(r.host.rec.vp, 1).height + "px");
});
test("animations: WAAPI one-shot from presented value, spring linear() ends at exactly 1, snaps on create", async () => {
  const e = R.springEasing(2); ok(e.startsWith("linear(0, ") && e.endsWith(", 1)")); eq(e.split(",").length, 16);
  const r = await booted();
  const el = r.host.rec.els.get(2).el;
  eq(el.anims.length, 0, "no animation on CREATE / FULL_RESET");
  r.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.i32(2, 23, 512), OP.i32(2, 27, 260), OP.i32(2, 28, 2)]) }));
  r.host.enqueue({ kind: 8 }); await tick();
  eq(el.style.transform, "translate3d(0px, 0px, 0) rotate(0deg) scale(2)", "final committed style set");
  const a = el.anims.find((x) => x.frames[0].transform);
  eq(a.opts.duration, 260); ok(a.opts.easing.startsWith("linear(")); eq(a.frames[1].transform, el.style.transform);
});
test("animations: ANIM_DURATION_MS=0 cancels both in-flight WAAPI animations and starts none", async () => {
  const r = await booted();
  const el = r.host.rec.els.get(2).el;
  r.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.i32(2, 23, 512), OP.i32(2, 27, 260), OP.i32(2, 1, 128)]) }));
  r.host.enqueue({ kind: 8 }); await tick();
  eq(el.anims.length, 2, "transform + opacity animations"); ok(el.anims.every((a) => a.playState === "running"));
  r.core.responses.push(() => ({ patch: ambp(0, 1, 3, [OP.i32(2, 27, 0), OP.i32(2, 23, 256)]) }));
  r.host.enqueue({ kind: 8 }); await tick();
  eq(el.anims.length, 2, "no new animation at duration 0"); ok(el.anims.every((a) => a.playState === "idle"), "both cancelled (snap)");
  const rr = r.host.rec.els.get(2); eq(rr.anim, null); eq(rr.anim2, null);
});
test("animations: reparenting cancels both in-flight WAAPI animations and skips new ones", async () => {
  const r = await booted({ tree: baseTree(1, [OP.create(4, 0), OP.insert(1, 4, 2), OP.frame(4, 0, 0, 3200, 3200)]) });
  const el = r.host.rec.els.get(2).el;
  r.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.i32(2, 23, 512), OP.i32(2, 27, 260), OP.i32(2, 1, 128)]) }));
  r.host.enqueue({ kind: 8 }); await tick();
  eq(el.anims.length, 2);
  r.core.responses.push(() => ({ patch: ambp(0, 1, 3, [OP.remove(1, 2), OP.insert(4, 2, 0), OP.i32(2, 23, 256), OP.i32(2, 1, 200)]) }));
  r.host.enqueue({ kind: 8 }); await tick();
  eq(el.parentNode, r.host.rec.els.get(4).box, "reparented");
  eq(el.anims.length, 2, "no animation started on reparent"); ok(el.anims.every((a) => a.playState === "idle"), "both cancelled");
});
test("gestures: unbinding the last PAN event resets touch-action to pan-y", async () => {
  const r = await booted({ tree: baseTree(1, [OP.bind(2, 16, 51)]) });
  const el = r.host.rec.els.get(2).el;
  eq(el.style.touchAction, "none");
  r.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.bind(2, 16, 0)]) }));
  r.host.enqueue({ kind: 8 }); await tick();
  deq(r.host.rec.committed.nodes.get(2).b, {}, "empty binding map"); eq(el.style.touchAction, "pan-y");
});
test("gestures: TEXT_CHANGE amRev is always non-zero even, heals odd values, and rolls over cleanly at uint32 max", async () => {
  const r = await booted({
    tree: ambp(1, 1, 1, [OP.create(1, 0), OP.create(4, 6), OP.root(1), OP.insert(1, 4, 0),
      OP.bind(4, 4, 88), OP.frame(1, 0, 0, 6400, 12800), OP.frame(4, 0, 2400, 3200, 640)]),
  });
  const el = r.host.rec.els.get(4).el;
  const from = r.core.batches.length;
  const fire = (val) => { el.value = val; el.dispatch("input", {}); };
  fire("a"); fire("ab"); fire("abc");
  el.amRev = 3; fire("odd-healed");
  el.amRev = 0xfffffffe; fire("roll-even");
  el.amRev = 0xffffffff; fire("roll-odd");
  await tick();
  const evs = recsOf(r, from).flat().filter((x) => x.kind === 4 && x.target === 4 && x.handler === 88);
  deq(evs.map((x) => [x.arg1, x.str]), [[2, "a"], [4, "ab"], [6, "abc"], [4, "odd-healed"], [2, "roll-even"], [2, "roll-odd"]]);
  ok(evs.every((x) => x.arg1 > 0 && (x.arg1 & 1) === 0), "every TEXT_CHANGE revision must be non-zero even");
});
test("host: FULL_RESET from a standalone rAF turn drains its cancels right after Phase 4", async () => {
  const r = await booted({ tree: pinchTree(1) });
  r.host.gesture(2, 15, true);
  r.host.emitContinuous({ kind: 15, target: 2, handler: 50, arg0: 300, arg3: 1, arg4: 1 });
  r.core.responses.push(() => ({ patch: pinchTree(2, 50) }), () => ({ rc: 0 }));
  const from = r.core.batches.length;
  r.flushRaf();
  deq(recsOf(r, from).map((b) => b.map((x) => `${x.kind}:${x.arg4}`).join(",")), ["15:1", "15:3"], "cancel turn runs without waiting for the next event");
  eq(r.host.cancelQ.length, 0);
});
test("native: schema lookups reject inherited Object.prototype keys", async () => {
  for (const k of ["__proto__", "constructor", "toString", "valueOf", "hasOwnProperty"]) {
    eq(N.validateServiceBody("native.share", `{"${k}":"evil","text":"ok"}`), null, "share " + k);
    eq(N.validateServiceBody("native.clipboard", `{"${k}":"evil","text":"ok"}`), null, "clipboard " + k);
    eq(N.validateServiceBody("native.open_url", `{"${k}":"evil","url":"https://example.com"}`), null, "open_url " + k);
    eq(N.validateServiceBody(k, '{"text":"ok"}'), null, "service " + k);
  }
  deq(N.validateServiceBody("native.share", '{"text":"ok"}'), { text: "ok" });
  let shared = 0;
  const reg = N.installStandardServices(new N.AlienWebNativeRegistry(), { navigator: { share: async () => { shared++; } } });
  const body = '{"constructor":"evil","text":"ok"}';
  eq((await N.dispatchNative(reg, `native.share\n${body}`, new G.ActivationPermit(), { userActivation: { isActive: true } })).status, -26);
  eq(shared, 0, "no OS side effect");
  eq(N.scanFlatJson('{"text":"a\\u0000b"}'), null, "scanFlatJson rejects escaped NUL value");
  eq(N.scanFlatJson('{"a\\u0000b":"ok"}'), null, "scanFlatJson rejects escaped NUL key");
  eq(N.validateServiceBody("native.clipboard", '{"text":"hello\\u0000world"}'), null, "clipboard rejects escaped NUL");
});

test("measure: whitespace wrap, grapheme split of overlong tokens, ZWJ kept whole, no-wrap bounds, maxLines", () => {
  const m = measurer();
  deq(m.wrap("hello world", 224, 400, 6 * 8 * 16).lines, ["hello", "world"]);
  deq(m.wrap("abcdefghij", 224, 400, 4 * 8 * 16).lines, ["abcd", "efgh", "ij"]);
  const fam = "\u{1F468}\u200D\u{1F469}\u200D\u{1F467}", p = m.wrap("ab" + fam + "cd", 224, 400, 3 * 8 * 16);
  ok(p.lines.some((l) => l.includes(fam)), "ZWJ cluster never split");
  deq(m.wrap("a b c", 224, 400, 0).lines, ["a b c"]); deq(m.wrap("a b c", 224, 400, P.AM.AM_Q4_COORD_MAX).lines, ["a b c"]);
  deq(m.wrap("a\n\nb", 224, 400, 9999).lines, ["a", "", "b"]);
  eq(m.wrap("aa bb cc dd", 224, 400, 2 * 8 * 16, 2).lines.length, 2);
  const q = m.wrap("hi", 224, 400, 9999); eq(q.wQ4, 2 * 8 * 16); eq(q.hQ4, 280); eq(M.lineHQ4(224), 280); eq(M.lineHQ4(300), Math.ceil(300 / 16 * 1.25 * 16));
  ok(M.fontCss(224, 700).startsWith("700 14px -apple-system, BlinkMacSystemFont"));
});
test("measure: real Intl.Segmenter keeps ZWJ clusters whole (child-process probe)", () => {
  const code = `import(${JSON.stringify(path.join(WEB, "am_web_measure.mjs"))}).then((M) => { const m = new M.TextMeasurer({ ctx: { measureText: (s) => ({ width: [...s].length * 8 }) } });`
    + `const f = "\\u{1F468}\\u200D\\u{1F469}"; process.stdout.write(JSON.stringify(m.wrap("ab" + f + "cd", 224, 400, 384).lines)); })`;
  let out;
  try { out = execFileSync(process.execPath, ["-e", code], { stdio: ["ignore", "pipe", "ignore"] }).toString(); } catch (e) {
    throw new SkipError(`Intl.Segmenter unusable in this Node build (${e.signal || e.status}); covered by the code-point fallback + fake segmenter`);
  }
  ok(JSON.parse(out).some((l) => l.includes("\u{1F468}\u200D\u{1F469}")), out);
});
test("measure: node-pinned plans + explicit frame_w reflow fallback on a shared-cache miss", () => {
  const m = measurer();
  const q = Buffer.concat([u32(0x514d4d41), u16(1), u16(1), Buffer.alloc(8), u32(1), u32(1), u32(1), u16(0), u16(400), i32(224), i32(12 * 8 * 16), u16(0), u16(11), Buffer.from("hello world")]);
  m.measureAmmq(new Uint8Array(q), 1);
  const pinned = m.planFor(10, "hello world", 224, 400, 0, 12 * 8 * 16);
  deq(pinned.lines, ["hello world"]); eq(m.planFor(10, "hello world", 224, 400, 0, 12 * 8 * 16), pinned, "stable while mounted");
  const fresh = m.planFor(11, "hello world", 224, 400, 0, 6 * 8 * 16);
  deq(fresh.lines, ["hello", "world"], "cache-miss node reflowed at committed frame_w != max_w"); eq(fresh.maxWQ4, 6 * 8 * 16);
  m.unpin(10); ok(!m.pinned.has(10));
});
test("measure: document.fonts + re-armed DPR matchMedia bump measure_env_gen and re-send VIEWPORT", async () => {
  const mqs = [], fl = {};
  const win = { devicePixelRatio: 1, matchMedia: (q) => { const o = { q, l: null, addEventListener: (t, f) => (o.l = f) }; mqs.push(o); return o; } };
  const doc = { fonts: { ready: Promise.resolve(), addEventListener: (t, f) => (fl[t] = f), removeEventListener() {} } };
  const why = [];
  const stop = M.watchMeasureEnv((w) => why.push(w), { win, doc });
  await tick(); deq(why, ["fonts"]);
  win.devicePixelRatio = 2; mqs[0].l(); eq(mqs[1].q, "(resolution: 2dppx)", "re-armed at the new DPR"); deq(why, ["fonts", "dpr"]);
  fl.loadingdone(); eq(why.length, 3); stop(); fl.loadingdone(); eq(why.length, 3);
  const r = await booted(); const n = r.core.batches.length;
  r.host.envGen++; r.host.viewport(); await tick();
  eq(r.core.batches[n].recs[0].aux, 2, "VIEWPORT aux_seq = new measure_env_gen");
});
test("scroll: scaled LazyList (> 4,194,304 px) maps exact bottom and updates the window on no-patch scrolls", async () => {
  const lw = { list: 3, total: 16000000, first: 0, end: 10, itemH: 16 * 16, restore: 0 };
  const tree = ambp(1, 1, 1, [OP.create(1, 9), OP.root(1), OP.frame(1, 0, 0, 6400, 12800), OP.list(1, lw)]);
  const r = await booted({ tree });
  const L = r.host.rec.els.get(1), outer = L.el;
  eq(L.track.style.height, "4194304px");
  outer.clientHeight = 800; outer.scrollHeightOverride = 4194304;
  outer._scrollTop = 4194304 - 800 - 0.5; outer.dispatch("scroll"); r.flushRaf(); await tick();
  const maxLog = 16000000 * 256 - 800 * 16;
  eq(r.core.batches.at(-1).recs[0].arg0, maxLog, "bottom within eps maps to maxLogQ4");
  const t = L.win.style.transform; ok(/^translate3d\(0, -?[\d.]+px, 0\)$/.test(t));
  eq(parseFloat(t.slice(15)), outer.scrollTop - maxLog / 16, "window placed from OBSERVED scrollTop");
  outer._scrollTop = 1000; outer.dispatch("scroll");
  ok(L.win.style.transform !== t, "transform updated immediately inside the scroll handler");
});
// ============================================================ 8. dev client
function devRig(o = {}) {
  const socks = [], timers = fakeTimers();
  class WS { constructor(url, proto) { Object.assign(this, { url, proto }); socks.push(this); } close() { this.closed = true; } }
  const applied = [];
  const host = o.host || { x: { am_wasm_hot_reload() {} }, state: "READY", busy: false, guard: (f) => f(), write: () => true, drain() {},
    pump: (rc) => rc, call: (n, len) => { applied.push(len); return 0; }, transact() {} };
  const doc = { getElementById: (id) => (id === "aw-dev-cfg" && o.cfg !== null ? { textContent: JSON.stringify(o.cfg ?? { path: "/__alien_dev/ws" }) } : null) };
  const win = { location: { hostname: o.hostname ?? "127.0.0.1", search: o.search ?? "?dev=1", protocol: "http:", host: "127.0.0.1:8080" }, document: doc, setTimeout: timers.setTimeout };
  const c = D.connectDevClient({ host, win, WS });
  return { c, socks, applied, timers, host };
}
const frame = (rev, n) => { const b = new Uint8Array(4 + n); new DataView(b.buffer).setUint32(0, rev, true); return { data: b.buffer }; };
test("dev client: loopback + ?dev=1 + same-origin cfg path + hot_reload export gates", () => {
  eq(devRig({ hostname: "example.com" }).c, null); eq(devRig({ search: "" }).c, null); eq(devRig({ cfg: null }).c, null);
  eq(devRig({ cfg: { path: "//evil/ws" } }).c, null); eq(devRig({ cfg: { path: "ws://x" } }).c, null);
  eq(devRig({ host: { x: {}, state: "READY" } }).c, null, "Release instance lacks am_wasm_hot_reload");
  const d = devRig(); eq(d.socks[0].url, "ws://127.0.0.1:8080/__alien_dev/ws"); eq(d.socks[0].proto, "alien-dev-v1"); eq(d.socks[0].binaryType, "arraybuffer");
});
test("dev client: session-scoped latest-wins catch-up, error frames, superseded sockets", () => {
  const d = devRig(), s = d.socks[0];
  s.onmessage({ data: JSON.stringify({ type: "hello", protocol: "alien-dev-v1", sessionId: "a1", app: "alienpic", rev: 2 }) });
  s.onmessage(frame(2, 10)); deq(d.applied, [10]); eq(d.c.state.lastAppliedRev, 2);
  s.onmessage(frame(2, 11)); s.onmessage(frame(1, 12)); deq(d.applied, [10], "older/equal revs ignored");
  d.host.busy = true; s.onmessage(frame(3, 13)); s.onmessage(frame(4, 14)); d.host.busy = false; d.timers.advance(1);
  deq(d.applied, [10, 14], "latest-wins pending slot");
  s.onmessage({ data: JSON.stringify({ type: "error", rev: 5 }) }); s.onmessage(frame(5, 15)); deq(d.applied, [10, 14], "error advanced watermark");
  s.onmessage({ data: JSON.stringify({ type: "hello", protocol: "alien-dev-v1", sessionId: "b2", rev: 1 }) });
  eq(d.c.state.lastAppliedRev, 0, "sessionId change resets"); s.onmessage(frame(1, 16)); deq(d.applied, [10, 14, 16]);
  s.onclose(); d.timers.advance(250); eq(d.socks.length, 2);
  s.onmessage(frame(9, 17)); deq(d.applied, [10, 14, 16], "superseded socket ignored");
  d.c.close(); ok(d.socks[1].closed);
});
test("dev client: hotReload drives the full transaction through a Dev core", async () => {
  const r = await booted();
  r.core.exports.am_wasm_hot_reload = (bc, vp) => { r.core.calls.push(["am_wasm_hot_reload", bc, vp]); return r.core.stage({ patch: baseTree(5) }); };
  r.host.x = r.core.exports;
  eq(D.hotReload(r.host, new Uint8Array(16)), 2); eq(r.host.applied[0], 5); eq(r.host.state, "READY");
  r.host.busy = true; eq(D.hotReload(r.host, new Uint8Array(1)), -21); r.host.busy = false;
});
// Independent AMDV v2 hub model on node:crypto: HELLO out, AUTH checked, frames tagged per connection.
function amdvHub(key) {
  const sid = randomBytes(8), mac = (k, ...p) => createHmac("sha256", k).update(Buffer.concat(p)).digest();
  const le = (v) => { const b = Buffer.alloc(8); b.writeBigUInt64LE(BigInt(v)); return b; };
  const hdr = (kind, seq, n) => { const h = Buffer.alloc(17); h.writeUInt32LE(0x56444D41); h[4] = kind; h.writeBigUInt64LE(BigInt(seq), 5); h.writeUInt32LE(n, 13); return h; };
  return {
    sid, hdr,
    hello(sock, nh = randomBytes(32), version = 2) {
      const p = Buffer.alloc(44); p.writeUInt32LE(version); sid.copy(p, 4); nh.copy(p, 12);
      sock.conn = { nh, ctr: 0n };
      sock.onmessage({ data: new Uint8Array(Buffer.concat([hdr(6, 0, 44), p])).buffer });
    },
    // Verifies the client's AUTH exactly as the C hub does; returns {resume, prevSid} or null.
    auth(sock) {
      const a = Buffer.from(sock.sent.at(-1) ?? []);
      if (a.length !== 89 || a.readUInt32LE(0) !== 0x56444D41 || a[4] !== 7 || a.readUInt32LE(13) !== 72) return null;
      const nc = a.subarray(17, 49), prev = a.subarray(49, 57), resume = a.readBigUInt64LE(5);
      if (!mac(key, Buffer.from("AMDV2 auth"), sock.conn.nh, nc, prev, le(resume)).equals(a.subarray(57, 89))) return null;
      sock.conn.kc = mac(key, Buffer.from("AMDV2 conn"), sock.conn.nh, nc);
      return { resume, prevSid: Buffer.from(prev) };
    },
    frame(sock, kind, seq, body = Buffer.alloc(0), tamper = false) {
      const h = hdr(kind, seq, body.length), tag = mac(sock.conn.kc, le(sock.conn.ctr++), h, createHash("sha256").update(body).digest());
      if (tamper) tag[0] ^= 1;
      const bytes = new Uint8Array(Buffer.concat([h, body, tag]));
      sock.onmessage({ data: bytes.buffer });
      return bytes;
    },
  };
}
function keyedRig(o = {}) {
  const key = o.key ?? randomBytes(32), socks = [], timers = fakeTimers(), calls = [];
  class WS { constructor(url, proto) { Object.assign(this, { url, proto, sent: [] }); socks.push(this); } send(b) { this.sent.push(Uint8Array.from(b)); } close() { this.closed = true; } }
  const fn = () => {};
  const host = { x: { am_wasm_hot_reload: fn, am_wasm_hot_reload_live: fn, am_wasm_apply_delta: fn, am_wasm_tape_count: fn }, state: "READY", busy: false,
    guard: (f) => f(), drain() {}, pump: (rc) => rc, transact() {}, out: () => ({}),
    write: (k, b) => { if (k === 1) host.base = Array.from(b.subarray(0, b.length - host.dlen)); return true; },
    span: () => Uint8Array.from([...host.base, host.dlen]),
    call: (n, a, b2) => { if (n === "am_wasm_apply_delta") { calls.push(`delta:${host.base.join(".")}`); return 0; } if (n !== "am_wasm_tape_count") calls.push(`${n.replace("am_wasm_", "")}:${a}`); return 0; } };
  const doc = { getElementById: (id) => (id === "aw-dev-cfg" ? { textContent: JSON.stringify(o.cfg ?? { path: "/__alien_dev/ws" }) } : null) };
  const win = { location: { hostname: "127.0.0.1", search: "?dev=1", protocol: "http:", host: "127.0.0.1:8080" }, document: doc, setTimeout: timers.setTimeout };
  const c = D.connectDevClient({ host, win, WS, bc: o.bc, amdvKey: o.amdvKey ?? key.toString("hex") });
  return { c, socks, timers, calls, host, key, hub: amdvHub(key) };
}
test("dev client: keyed AMDV v2 answers HELLO, applies only tagged frames, closes on a forged or replayed tag", () => {
  eq(keyedRig({ amdvKey: "zz" }).c, null, "malformed key fails closed");
  const r = keyedRig(), s = r.socks[0], { hub } = r;
  s.onmessage({ data: JSON.stringify({ type: "hello", protocol: "alien-dev-v1", sessionId: "x" }) });
  eq(s.sent.length, 0); deq(r.calls, [], "keyed mode ignores a legacy hello");
  hub.hello(s);
  const a = hub.auth(s); ok(a, "AUTH verifies under node:crypto"); eq(a.resume, 0n); deq([...a.prevSid], [0, 0, 0, 0, 0, 0, 0, 0], "fresh client");
  hub.frame(s, 1, 0, Buffer.from([1, 2, 3]));
  hub.frame(s, 5, 0);
  deq(r.calls, ["hot_reload:3"], "epoch-0 image applied; SYNC ignored");
  r.host.dlen = 2;
  const d1 = hub.frame(s, 2, 1, Buffer.from([9, 9]));
  deq(r.calls.slice(1), ["delta:1.2.3", "hot_reload_live:4"], "tagged delta patches the epoch-0 image");
  s.onmessage({ data: d1.slice().buffer });
  ok(s.closed, "a replayed frame fails the per-connection counter and closes the socket");
  eq(r.calls.length, 3, "replayed delta never applied");
  const r2 = keyedRig(), s2 = r2.socks[0];
  r2.hub.hello(s2); r2.hub.auth(s2);
  r2.hub.frame(s2, 1, 0, Buffer.from([5]), true);
  ok(s2.closed); deq(r2.calls, [], "forged tag: nothing applied");
  const r3 = keyedRig({ key: Buffer.alloc(32, 7) }), s3 = r3.socks[0];
  amdvHub(Buffer.alloc(32, 8)).hello(s3);
  eq(amdvHub(Buffer.alloc(32, 8)).auth(s3), null, "a hub with another key cannot accept this client's AUTH");
  const r4 = keyedRig(), s4 = r4.socks[0];
  r4.hub.hello(s4, randomBytes(32), 1);
  ok(s4.closed); eq(s4.sent.length, 0, "a v1 HELLO is refused");
  const r5 = keyedRig(), s5 = r5.socks[0];
  s5.onmessage(frame(1, 4)); r5.hub.hello(s5);
  ok(s5.closed); eq(s5.sent.length, 0, "a legacy rev frame kills the socket; a HELLO behind it is never answered"); deq(r5.calls, []);
});
test("dev client: keyed reconnect resumes from the newest seq, a new hub session starts fresh", () => {
  const r = keyedRig(), { hub } = r;
  let s = r.socks[0];
  hub.hello(s); hub.auth(s);
  hub.frame(s, 1, 0, Buffer.from([1])); r.host.dlen = 1; hub.frame(s, 2, 1, Buffer.from([2]));
  s.onclose(); r.timers.advance(250);
  s = r.socks[1]; hub.hello(s);
  const a = hub.auth(s); eq(a.resume, 1n); ok(a.prevSid.equals(hub.sid), "same session id echoed");
  hub.frame(s, 2, 2, Buffer.from([3])); hub.frame(s, 5, 2);
  deq(r.calls.slice(-2), ["delta:1.1", "hot_reload_live:3"], "replayed delta patches the image the client holds");
  s.onclose(); r.timers.advance(500);
  const other = amdvHub(r.key); s = r.socks[2]; other.hello(s);
  const b = other.auth(s); eq(b.resume, 2n); ok(b.prevSid.equals(hub.sid), "old session id tells the new hub to start fresh");
  other.frame(s, 1, 0, Buffer.from([7, 7]));
  eq(r.calls.at(-1), "hot_reload:2", "new session's epoch-0 image applies despite the old watermark");
  eq(r.c.state.lastAppliedAmdvSeq, 0n);
});
test("dev client: AMDV deltas queued behind a busy host apply in order; DIAG_ERR waits its turn", () => {
  const r = keyedRig(), s = r.socks[0], { hub } = r;
  hub.hello(s); hub.auth(s); hub.frame(s, 1, 0, Buffer.from([1]));
  r.host.busy = true; r.host.dlen = 1;
  hub.frame(s, 2, 1, Buffer.from([2])); hub.frame(s, 2, 2, Buffer.from([3])); hub.frame(s, 3, 3, Buffer.from("boom"));
  eq(r.calls.length, 1, "nothing runs mid-turn");
  r.host.busy = false; r.timers.advance(1);
  deq(r.calls.slice(1), ["delta:1", "hot_reload_live:2", "delta:1.1", "hot_reload_live:3"], "both deltas, chained, in order");
  eq(r.c.state.diagError, "boom", "the newer compile error stays on the HUD after the older deltas apply");
});
// Runs the one scheduled reconnect alone and returns its delay: advance() would spin on the zero-delay apply
// retry a busy host keeps re-arming.
const reconnect = (r) => {
  const ts = r.timers.list.filter((x) => x.f.name === "open");
  eq(ts.length, 1, "one reconnect is scheduled");
  r.timers.clearTimeout(ts[0].id); ts[0].f();
  return ts[0].at - r.timers.now();
};
// A frame tagged under a key the client does not hold, after a HELLO from `rogue`.
const rogueFrame = (rogue, s, kind, seq, body) => { s.conn.kc = randomBytes(32); return rogue.frame(s, kind, seq, Buffer.from(body)); };
test("dev client: an unauthenticated HELLO keeps the resume state and queued deltas; a failed socket reads nothing more", () => {
  const r = keyedRig(), { hub } = r, st = r.c.state;
  let s = r.socks[0];
  hub.hello(s); hub.auth(s); hub.frame(s, 1, 0, Buffer.from([1]));
  r.host.busy = true; r.host.dlen = 1;
  hub.frame(s, 2, 1, Buffer.from([2]));
  eq(st.queue.length, 1); eq(st.highestSeenAmdvSeq, 1n);
  const sid = Buffer.from(st.amdvSid), session = st.sessionId;
  s.onclose(); reconnect(r);
  // A listener without the key takes the port: one 61-byte HELLO for another session, then a frame it cannot tag.
  s = r.socks[1];
  const rogue = amdvHub(randomBytes(32));
  rogue.hello(s);
  eq(s.sent.length, 1, "the HELLO is answered");
  eq(st.queue.length, 1, "queued delta kept"); eq(st.highestSeenAmdvSeq, 1n, "resume point kept"); eq(st.lastAppliedAmdvSeq, 0n);
  ok(sid.equals(Buffer.from(st.amdvSid)), "hub session id kept"); eq(st.sessionId, session);
  rogueFrame(rogue, s, 1, 9, [6]);
  ok(s.closed, "an untagged frame kills the socket");
  rogue.hello(s);
  eq(s.sent.length, 1, "a HELLO buffered behind the bad frame is never answered");
  eq(st.queue.length, 1); eq(st.highestSeenAmdvSeq, 1n); ok(sid.equals(Buffer.from(st.amdvSid)));
  eq(reconnect(r), 500, "the failed socket backs off");
  r.host.busy = false; r.timers.advance(1);
  deq(r.calls.slice(1), ["delta:1", "hot_reload_live:2"], "the queued delta applies once the host is free");
  s = r.socks[2]; hub.hello(s);
  const a = hub.auth(s); eq(a.resume, 1n); ok(a.prevSid.equals(hub.sid), "the real hub resumes the client where it left off");
  hub.frame(s, 2, 2, Buffer.from([3]));
  deq(r.calls.slice(-2), ["delta:1.1", "hot_reload_live:3"]);
  eq(st.lastAppliedAmdvSeq, 2n);
});
test("dev client: a keyed DIAG_ERR is a resume point, so a reconnect never replays it", () => {
  const r = keyedRig(), { hub } = r, errs = [];
  r.host.onDevError = (e) => errs.push(e.seq);
  let s = r.socks[0];
  hub.hello(s); hub.auth(s); hub.frame(s, 1, 0, Buffer.from([1])); hub.frame(s, 3, 1, Buffer.from("boom"));
  deq(errs, [1]); eq(r.c.state.highestSeenAmdvSeq, 1n, "DIAG_ERR 1 advances the resume point");
  s.onclose(); r.timers.advance(250);
  s = r.socks[1]; hub.hello(s);
  eq(hub.auth(s).resume, 1n, "the hub replays only what follows the diagnostic");
  hub.frame(s, 5, 1);
  deq(errs, [1]); eq(r.c.state.diagError, "boom");
});
test("dev client: keyed reconnects back off until a frame verifies; a peer that proves nothing in 5 s loses the socket", () => {
  const r = keyedRig(), { hub } = r, delays = [];
  for (let i = 0; i < 6; i++) {
    const s = r.socks.at(-1), rogue = amdvHub(randomBytes(32));
    s.onopen(); rogue.hello(s); rogueFrame(rogue, s, 1, 0, [1]);
    ok(s.closed); s.onclose();
    delays.push(reconnect(r));
  }
  deq(delays, [250, 500, 1000, 2000, 4000, 4000], "auth failures back off although every socket opened");
  let s = r.socks.at(-1);
  s.onopen(); hub.hello(s); hub.auth(s); hub.frame(s, 5, 0);
  s.onclose();
  eq(reconnect(r), 250, "a verified frame restarts the backoff");
  s = r.socks.at(-1); s.onopen();
  r.timers.advance(4999); ok(!s.closed);
  r.timers.advance(1); ok(s.closed, "no HELLO within 5 s: the socket is dropped");
  eq(reconnect(r), 500);
  s = r.socks.at(-1); amdvHub(randomBytes(32)).hello(s); eq(s.sent.length, 1);
  r.timers.advance(5000); ok(s.closed, "a HELLO but no verified frame within 5 s: the socket is dropped");
  eq(reconnect(r), 1000);
  s = r.socks.at(-1); hub.hello(s); hub.auth(s); hub.frame(s, 5, 0);
  r.timers.advance(60000); ok(!s.closed, "a verified connection may stay idle");
  eq(r.timers.list.length, 0, "no reconnect is pending");
  r.c.close();
});

test("dev client: AMDV REPLAY_AMBC replays the gesture tape, else live-reloads; DELTA_AMDP rebuilds from the base", () => {
  const amdv = (kind, seq, body) => {
    const b = new Uint8Array(17 + body.length), v = new DataView(b.buffer);
    v.setUint32(0, 0x56444D41, true); b[4] = kind; v.setUint32(5, seq, true); v.setUint32(13, body.length, true); b.set(body, 17);
    return { data: b.buffer };
  };
  const calls = [], st = { tape: 0, rc: 2, meta1: 0 };
  const fn = () => {};
  const x = { am_wasm_hot_reload: fn, am_wasm_hot_reload_live: fn, am_wasm_apply_delta: fn, am_wasm_tape_start: fn,
    am_wasm_tape_stop: fn, am_wasm_tape_count: fn, am_wasm_tape_replay_reload: fn };
  const host = { x, state: "READY", busy: false, guard: (f) => f(), drain() {}, pump: (rc) => rc, transact() { calls.push("transact"); },
    write: (k, b) => { calls.push(`write${k}:${b.length}`); return true; }, out: () => ({ status: 0 }), span: () => new Uint8Array([7, 7, 7]),
    call: (n, ...a) => {
      calls.push([n.replace("am_wasm_", ""), ...a].join(":"));
      if (n === "am_wasm_tape_count") return st.tape;
      if (n === "am_wasm_tape_start") { st.tape = 0; return 0; }
      if (n === "am_wasm_tape_stop" || n === "am_wasm_apply_delta") return 0;
      if (n === "am_wasm_tape_replay_reload" && host.mem) new DataView(host.mem.buffer).setUint32(28, st.meta1, true);
      return st.rc;
    } };
  const socks = [], timers = fakeTimers();
  class WS { constructor() { socks.push(this); } close() {} }
  const doc = { getElementById: (id) => (id === "aw-dev-cfg" ? { textContent: '{"path":"/__alien_dev/ws"}' } : null) };
  const win = { location: { hostname: "127.0.0.1", search: "?dev=1", protocol: "http:", host: "127.0.0.1:8080" }, document: doc, setTimeout: timers.setTimeout };
  const c = D.connectDevClient({ host, win, WS, bc: new Uint8Array([1, 2]) }), s = socks[0];
  for (const k of ["startGestureTape", "stopGestureTape", "gestureTapeCount", "hotReloadReplayTape", "hotReloadLive", "applyDeltaAmdp"]) eq(typeof host[k], "function", k);
  eq(host.startGestureTape(), 0); eq(host.gestureTapeCount(), 0);
  s.onmessage(amdv(4, 1, new Uint8Array(5)));
  deq(calls.splice(0), ["tape_start", "tape_count", "tape_count", "write0:5", "hot_reload_live:5:0:3", "transact"], "empty tape falls back to live reload");
  st.tape = 2;
  s.onmessage(amdv(4, 2, new Uint8Array(6)));
  deq(calls.splice(0), ["tape_count", "write0:6", "tape_replay_reload:6:3", "transact"], "recorded tape replays");
  s.onmessage(amdv(1, 3, new Uint8Array(4)));
  deq(calls.splice(0), ["write0:4", "hot_reload:4:0", "transact"], "FULL_AMBC keeps the full-reset path");
  s.onmessage(amdv(2, 4, new Uint8Array(3)));
  deq(calls.splice(0), ["write1:7", "apply_delta:4:3", "write0:3", "hot_reload_live:3:0:3", "transact"], "delta rebuilds from the last applied AMBC");
  deq(Array.from(c.state.lastBc), [7, 7, 7]);
  st.rc = -3; st.meta1 = 2; host.mem = { buffer: new Uint8Array(32).fill(0).buffer }; host.outPtr = 0;
  const hud = []; win.document.body = { appendChild: (n) => hud.push(n) }; win.document.createElement = () => ({ style: {}, setAttribute() {} });
  s.onmessage(amdv(4, 5, new Uint8Array(2)));
  eq(host.devReplayFailedTurn, 1); eq(c.state.diagError, "gesture replay trapped at turn 1 (rc=-3)");
  eq(host.stopGestureTape(), 0); host.busy = true; eq(host.gestureTapeCount(), 0, "busy host reports no tape"); eq(host.applyDeltaAmdp(new Uint8Array(1), new Uint8Array(1)), null);
  c.close();
});

test("dev client: a replay refused before any turn ran never reports an earlier trap", () => {
  const out = new DataView(new ArrayBuffer(32)), st = { rc: -1, write: true, meta1: 0, tape: 1 };
  const fn = () => {};
  const host = { x: { am_wasm_tape_replay_reload: fn, am_wasm_tape_count: fn, am_wasm_hot_reload_live: fn }, state: "READY", busy: false,
    mem: { buffer: out.buffer }, outPtr: 0, guard: (f) => f(), drain() {}, pump: (rc) => rc, transact() {}, write: () => st.write,
    call: (n) => {
      if (n === "am_wasm_tape_count") return st.tape;
      // The core writes meta1 = failed turn + 1 only once the replay ran; a refusal leaves out untouched.
      if (n === "am_wasm_tape_replay_reload" && st.meta1) out.setUint32(28, st.meta1, true);
      return st.rc;
    } };
  const trap = () => { st.meta1 = 3; st.rc = -3; eq(D.hotReloadReplayTape(host, new Uint8Array(1)), -3); eq(host.devReplayFailedTurn, 2, "trap names its turn"); };
  trap();
  st.meta1 = 0; st.rc = -1;
  eq(D.hotReloadReplayTape(host, new Uint8Array(1)), -1); eq(host.devReplayFailedTurn, -1, "core refusal over a stale meta1");
  trap(); st.meta1 = 0; st.write = false;
  eq(D.hotReloadReplayTape(host, new Uint8Array(1)), -1); eq(host.devReplayFailedTurn, -1, "AMBC the BC buffer cannot stage");
  st.write = true; trap(); st.meta1 = 0; st.tape = 0; st.rc = -7;
  eq(D.dispatchReplay(host, new Uint8Array(1)), -7); eq(host.devReplayFailedTurn, -1, "empty tape live-reloads, replaying nothing");
});

test("dev client: the replay failed turn comes from the export alone, never a host refusal or a later phase", () => {
  const out = new DataView(new ArrayBuffer(32)), st = { rc: -3, meta1: 3, queued: null }, calls = [];
  const fn = () => {};
  const host = { x: { am_wasm_tape_replay_reload: fn }, state: "READY", busy: false, mem: { buffer: out.buffer }, outPtr: 0,
    guard: (f) => f(), transact() {}, write: () => true,
    // A measure round whose provide_measures refuses early (AM_ERR_INVALID before resetting out) ends the turn.
    pump: (rc) => (rc === 1 ? -1 : rc),
    // AlienWebHost.drain() then runs the queued event turns, which rewrite out (a commit zeroes it).
    drain() { if (st.queued !== null) out.setUint32(28, st.queued, true); },
    call: (n) => {
      calls.push(n);
      // The export writes meta1 = measure round or failed turn + 1; a core refusal (null) leaves out untouched.
      if (st.meta1 !== null) out.setUint32(28, st.meta1, true);
      return st.rc;
    } };
  const replay = (rc, turn, m) => { eq(D.hotReloadReplayTape(host, new Uint8Array(1)), rc, m); eq(host.devReplayFailedTurn, turn, m); };
  replay(-3, 2, "trap names its turn");
  host.busy = true; replay(-21, -1, "busy host over a stale meta1");
  host.busy = false; host.state = "FAULTED"; replay(-1, -1, "FAULTED host over a stale meta1");
  host.state = "READY"; host.x = {}; replay(-1, -1, "missing export over a stale meta1");
  eq(calls.length, 1, "host refusals never call the export"); eq(out.getUint32(28, true), 3, "host refusals leave out untouched");
  host.x = { am_wasm_tape_replay_reload: fn }; st.queued = 0;
  replay(-3, 2, "a queued turn's commit zeroes out after the trap");
  st.meta1 = null; st.rc = -1; st.queued = 2;
  replay(-1, -1, "a queued turn writes code epoch 2 after a core refusal");
  st.meta1 = 1; st.rc = 1; st.queued = null;
  replay(-1, -1, "MEASURE_PENDING round 1, then provide_measures refuses");
});

test("dev client: a queued turn the real host drains after a replay keeps the trapped turn", async () => {
  const r = await booted();
  r.core.exports.am_wasm_tape_replay_reload = (n, flags) => {
    r.core.calls.push(["am_wasm_tape_replay_reload", n, flags]);
    r.core.setOut({ status: -3, meta0: 2, meta1: 3 }); // rolled back after replaying 2 turns: recorded turn 2 trapped
    return -3;
  };
  r.host.x = r.core.exports;
  r.core.responses.push(() => ({ patch: baseTree(2) }));
  r.host.viewport();
  eq(D.hotReloadReplayTape(r.host, new Uint8Array(4)), -3);
  eq(r.host.applied[0], 2, "the queued VIEWPORT turn committed after the replay");
  eq(new DataView(r.core.memory.buffer, OUT, 32).getUint32(28, true), 0, "its commit zeroed out");
  eq(r.host.devReplayFailedTurn, 2);
});

// ========================================================== 9. sw.js state machine
const SCOPE = "https://ex.test/alienpic/";
const sha = (b) => createHash("sha256").update(b).digest("hex");
function swWorld() {
  const w = { now: 1e12, stores: new Map(), matchCalls: [], deletes: [], puts: [], net: new Map(), offline: false, clients: [], updates: 0, lockLog: [], tail: Promise.resolve() };
  class Cache {
    constructor() { this.m = new Map(); }
    async match(k) { const r = this.m.get(typeof k === "string" ? k : k.url); return r ? r.clone() : undefined; }
    async put(k, res) { const key = typeof k === "string" ? k : k.url; w.puts.push(key); this.m.set(key, new Response(await res.arrayBuffer(), { headers: res.headers })); }
  }
  w.caches = {
    async open(n) { if (!w.stores.has(n)) w.stores.set(n, new Cache()); return w.stores.get(n); },
    async has(n) { return w.stores.has(n); },
    async delete(n) { w.deletes.push(n); return w.stores.delete(n); },
    async keys() { return [...w.stores.keys()]; },
    async match(k, o) { w.matchCalls.push(o?.cacheName); ok(o?.cacheName, "global caches.match without cacheName"); const c = w.stores.get(o.cacheName); return c ? c.match(k) : undefined; },
  };
  w.locks = { request(name, fn) { eq(name, "alienpic-sw-state"); const p = w.tail.then(() => { w.lockLog.push("enter"); return fn(); }).finally(() => w.lockLog.push("exit")); w.tail = p.catch(() => {}); return p; } };
  w.fetch = async (req) => {
    const url = typeof req === "string" ? req : req.url;
    if (w.offline) throw new TypeError("offline");
    const body = w.net.get(url);
    if (w.netHook) await w.netHook(url);
    return body === undefined ? new Response("", { status: 404 }) : new Response(body, { headers: { "content-type": "text/plain" } });
  };
  w.state = async () => { const c = w.stores.get("alienpic-pins"); const r = c && (await c.match(SCOPE + "__sw_state.json")); return r ? r.json() : null; };
  return w;
}
const SRC = readFileSync(path.join(WEB, "sw.js"), "utf8");
function swWorker(w, gen, files) {
  const listeners = {}, reg = { scope: SCOPE, installing: null, waiting: null, update: async () => { w.updates++; } };
  const manifest = { gen, files: Object.fromEntries(Object.entries(files).map(([rel, body]) => [rel, sha(body)])) };
  class FakeDate extends Date { static now() { return w.now; } }
  const ctx = vm.createContext({ caches: w.caches, navigator: { locks: w.locks }, crypto: webcrypto, Response, Request, URL, TextDecoder, console,
    fetch: w.fetch, Date: FakeDate, __ALIEN_RELEASE__: manifest, registration: reg, clients: { matchAll: async () => w.clients.map((id) => ({ id })) },
    addEventListener: (t, f) => (listeners[t] = f), skipWaiting: () => { ctx.skipped = true; } });
  ctx.self = ctx;
  vm.runInContext(SRC, ctx, { filename: "sw.js" });
  const run = async (t, ev) => { let p; listeners[t]({ ...ev, waitUntil: (x) => (p = x), respondWith: (x) => (p = x) }); return p ? await p : undefined; };
  return { ctx, reg, gen, files, install: () => run("install", {}), activate: () => run("activate", {}),
    nav: (cid, q = "") => run("fetch", { request: { url: SCOPE + q, method: "GET", mode: "navigate" }, resultingClientId: cid, clientId: "" }),
    get: (rel, cid) => run("fetch", { request: { url: SCOPE + rel.slice(2), method: "GET", mode: "cors" }, clientId: cid }),
    msg: (data, id) => run("message", { data, source: { id } }) };
}
const G1 = "aaaaaaaaaaa1", G2 = "bbbbbbbbbbb2", G3 = "ccccccccccc3";
const relFiles = (g) => ({ "./index.html": `<html><meta name="alien-gen" content="${g}"><body>${g}</body></html>`, [`./v/${g}/app.mjs`]: `export default "${g}";` });
const publish = (w, g) => { for (const [rel, b] of Object.entries(relFiles(g))) w.net.set(SCOPE + rel.slice(2), b); };
const text = async (r) => (r ? [r.status, await r.text()] : [0, ""]);
async function deployed(w, g, prev) {
  publish(w, g);
  const sw = swWorker(w, g, relFiles(g));
  if (prev) prev.reg.waiting = {};
  sw.reg.installing = {};
  await sw.install();
  sw.reg.installing = null;
  if (prev) { prev.reg.waiting = null; }
  await sw.activate();
  return sw;
}
test("sw: install publishes reservation-scoped readiness + gen_cache in ONE state blob; activate prunes", async () => {
  const w = swWorld(); publish(w, G1);
  const sw = swWorker(w, G1, relFiles(G1)); sw.reg.installing = {};
  await sw.install();
  const s = await w.state();
  ok(/^alienpic-rel-aaaaaaaaaaa1-[0-9a-f]{16}$/.test(s.gen_cache[G1])); eq(s.pending_gen[G1].ready, true); eq(s.pending_gen[G1].stageName, s.gen_cache[G1]);
  deq(Object.keys(s).sort(), ["activated_gens", "client_pin", "gen_cache", "pending_gen"]); ok(!("ready" in s), "no top-level ready map");
  sw.reg.installing = null; await sw.activate();
  const s2 = await w.state(); deq(s2.activated_gens, [G1]); deq(s2.pending_gen, {});
  eq(w.puts.filter((k) => k.endsWith("__sw_state.json")).length >= 3, true);
});
test("sw: reinstall of an already complete generation is ready without refetching", async () => {
  const w = swWorld(); const sw = await deployed(w, G1);
  w.offline = true;
  const again = swWorker(w, G1, relFiles(G1)); again.reg.installing = {};
  await again.install();
  const s = await w.state(); eq(s.pending_gen[G1].ready, true); ok(!s.activated_gens.includes(G1), "removed while reserved"); eq(s.pending_gen[G1].wasActive, true);
  ok(sw);
});
test("sw: locked navigation lookup+pin, versioned subresource CAS, cross-gen + bogus gen 503 without cache creation", async () => {
  const w = swWorld(); const sw = await deployed(w, G1); w.offline = true;
  deq(await text(await sw.nav("tab1")), [200, relFiles(G1)["./index.html"]]);
  deq((await w.state()).client_pin.tab1, { gen: G1, ts: w.now, mode: "cached" });
  deq(await text(await sw.get(`./v/${G1}/app.mjs`, "tab1")), [200, relFiles(G1)[`./v/${G1}/app.mjs`]]);
  const stores = w.stores.size;
  eq((await sw.get(`./v/${G2}/app.mjs`, "tab1")).status, 503); eq((await w.state()).client_pin.tab1.gen, G1, "pin not overwritten");
  eq((await sw.get("./v/NOTAGEN/app.mjs", "tab1")).status, 503); eq((await sw.get("./v/ABCDEFabcdef/x", "tab1")).status, 503);
  eq(w.stores.size, stores, "no cache created");
});
test("sw: concurrent unpinned first requests for N and N+1 serve only the CAS winner", async () => {
  const w = swWorld(); const a = await deployed(w, G1); w.clients = ["keep", "t"]; await a.nav("keep");
  const b = await deployed(w, G2, a);
  const [r1, r2] = await Promise.all([b.get(`./v/${G1}/app.mjs`, "t"), b.get(`./v/${G2}/app.mjs`, "t")]);
  deq([r1.status, r2.status].sort(), [200, 503]); eq((await w.state()).client_pin.t.gen, r1.status === 200 ? G1 : G2);
});
test("sw: tab pinned to N gets exact N bytes after N+1 AND N+2 activate; prune keeps pinned N", async () => {
  const w = swWorld(); const a = await deployed(w, G1); w.clients = ["tab1"];
  await a.nav("tab1");
  const b = await deployed(w, G2, a); const c = await deployed(w, G3, b);
  w.offline = true;
  deq(await text(await c.get(`./v/${G1}/app.mjs`, "tab1")), [200, relFiles(G1)[`./v/${G1}/app.mjs`]]);
  const s = await w.state(); ok(s.gen_cache[G1] && s.activated_gens.includes(G1)); ok(!s.gen_cache[G2], "unpinned superseded N+1 pruned");
});
test("sw: ALIEN_PIN_GEN while N+1 waits does not prune N+1; boot-first pin never overwrites passthrough", async () => {
  const w = swWorld(); const a = await deployed(w, G1); publish(w, G2);
  const b = swWorker(w, G2, relFiles(G2)); a.reg.waiting = {}; b.reg.installing = {}; await b.install(); b.reg.installing = null; b.reg.waiting = {};
  w.clients = ["x", "y"];
  await a.msg({ type: "ALIEN_PIN_GEN", gen: G1 }, "x");
  const s = await w.state(); ok(s.pending_gen[G2]?.ready && s.gen_cache[G2] && w.stores.has(s.gen_cache[G2]), "waiting release intact");
  deq(s.client_pin.x, { gen: G1, ts: w.now, mode: "cached" });
  await a.msg({ type: "ALIEN_PIN_GEN", gen: G1 }, "y");
  const c0 = await w.state(); c0.client_pin.z = { gen: G2, ts: w.now, mode: "passthrough" };
  await (await w.caches.open("alienpic-pins")).put(SCOPE + "__sw_state.json", new Response(JSON.stringify(c0)));
  await a.msg({ type: "ALIEN_PIN_GEN", gen: G1 }, "z"); eq((await w.state()).client_pin.z.mode, "passthrough");
  await a.msg({ type: "ALIEN_ACTIVATE_UPDATE" }, "x"); ok(a.ctx.skipped);
});
test("sw: rollback waiting > 24 h survives prune; incomplete reinstall expires after 24 h", async () => {
  const w = swWorld(); const a = await deployed(w, G1); const b = await deployed(w, G2, a);
  publish(w, G1);
  const back = swWorker(w, G1, relFiles(G1)); b.reg.installing = {}; await back.install(); b.reg.installing = null; b.reg.waiting = {};
  w.now += 2 * 86400000; w.clients = [];
  await b.msg({ type: "ALIEN_PIN_GEN", gen: G2 }, "p");
  let s = await w.state(); ok(s.pending_gen[G1]?.ready, "ready rollback kept past 24 h"); ok(w.stores.has(s.gen_cache[G1]));
  w.offline = true; back.reg.installing = null; b.reg.waiting = null; await back.activate();
  deq(await text(await back.nav("n")), [200, relFiles(G1)["./index.html"]], "offline launch of rollback");
  s = await w.state(); s.pending_gen[G3] = { ts: w.now - 86400001, wasActive: true, stageName: "alienpic-rel-ccccccccccc3-0000000000000000", ready: false };
  s.client_pin.g3tab = { gen: G3, ts: w.now, mode: "cached" }; w.clients = ["n", "g3tab"];
  await (await w.caches.open("alienpic-pins")).put(SCOPE + "__sw_state.json", new Response(JSON.stringify(s)));
  back.reg.waiting = {}; await back.msg({ type: "ALIEN_PIN_GEN", gen: G1 }, "n");
  s = await w.state(); ok(!s.pending_gen[G3], "expired incomplete install retired"); ok(s.activated_gens.includes(G3), "wasActive restored");
});
test("sw: failed reinstall deletes only its stage, restores wasActive, leaves live cache", async () => {
  const w = swWorld(); const a = await deployed(w, G1); const live = (await w.state()).gen_cache[G1];
  (await w.caches.open(live)).m.delete(SCOPE + "index.html"); // incomplete -> real refetch
  w.net.set(SCOPE + `v/${G1}/app.mjs`, "tampered");
  const re = swWorker(w, G1, relFiles(G1));
  let threw = false; try { await re.install(); } catch { threw = true; }
  ok(threw); const s = await w.state();
  eq(s.gen_cache[G1], live); ok(w.stores.has(live)); ok(!s.pending_gen[G1]); ok(s.activated_gens.includes(G1));
  eq([...w.stores.keys()].filter((k) => k.startsWith("alienpic-rel-")).length, 1, "orphan stage removed"); ok(a);
});
test("sw: install paused after staging while reservation expires + prunes aborts without publishing", async () => {
  const w = swWorld(); const a = await deployed(w, G1); publish(w, G2);
  const b = swWorker(w, G2, relFiles(G2));
  let release; const gate = new Promise((r) => (release = r)); let n = 0;
  w.netHook = async () => { if (++n === 2) await gate; };
  const inst = b.install().then(() => "ok", (e) => e.message);
  await tick(); await tick();
  w.now += 86400001; w.clients = [];
  await a.msg({ type: "ALIEN_PIN_GEN", gen: G1 }, "q");
  ok(!(await w.state()).pending_gen[G2], "reservation retired");
  w.netHook = null; release();
  eq(await inst, "reservation lost");
  const s = await w.state(); ok(!s.gen_cache[G2]); eq([...w.stores.keys()].filter((k) => k.includes(G2)).length, 0);
});
test("sw: eviction while network serves N+1 -> passthrough pin, update(), zero 503, tamper 503, upgrade to cached", async () => {
  const w = swWorld(); const a = await deployed(w, G1);
  await w.caches.delete((await w.state()).gen_cache[G1]); publish(w, G2);
  deq(await text(await a.nav("t2")), [200, relFiles(G2)["./index.html"]]);
  deq((await w.state()).client_pin.t2, { gen: G2, ts: w.now, mode: "passthrough" }); eq(w.updates, 1);
  deq(await text(await a.get(`./v/${G2}/app.mjs`, "t2")), [200, relFiles(G2)[`./v/${G2}/app.mjs`]], "forwarded to network");
  publish(w, G2);
  const b = swWorker(w, G2, relFiles(G2)); await b.install();
  const s0 = await w.state(); await w.caches.delete(s0.gen_cache[G2]);
  deq(await text(await a.get(`./v/${G2}/app.mjs`, "t2")), [200, relFiles(G2)[`./v/${G2}/app.mjs`]], "gen_cache[N+1] evicted while N active");
  await b.activate();
  w.net.set(SCOPE + `v/${G2}/app.mjs`, "tampered");
  eq((await b.get(`./v/${G2}/app.mjs`, "t2")).status, 503, "SHA-256 verified passthrough miss");
  eq((await w.state()).client_pin.t2.mode, "passthrough", "mode unchanged on miss");
  publish(w, G2); const fresh = swWorker(w, G2, relFiles(G2)); await fresh.install(); await fresh.activate();
  w.offline = true;
  deq(await text(await fresh.get(`./v/${G2}/app.mjs`, "t2")), [200, relFiles(G2)[`./v/${G2}/app.mjs`]]);
  eq((await w.state()).client_pin.t2.mode, "cached", "verified hit upgrades passthrough");
});
test("sw: empty clientId allows only activeGen (no pin writes); missing pointer never consults staging caches", async () => {
  const w = swWorld(); const a = await deployed(w, G1); const b = await deployed(w, G2, a);
  const pins = JSON.stringify((await w.state()).client_pin);
  w.offline = true;
  eq((await b.get(`./v/${G2}/app.mjs`, "")).status, 200); eq((await b.get(`./v/${G1}/app.mjs`, "")).status, 503);
  eq(JSON.stringify((await w.state()).client_pin), pins, "zero client_pin writes");
  const stage = await w.caches.open("alienpic-rel-ccccccccccc3-1111111111111111");
  await stage.put(SCOPE + `v/${G3}/app.mjs`, new Response("leak"));
  w.matchCalls.length = 0;
  eq((await b.get(`./v/${G3}/app.mjs`, "t9")).status, 503);
  ok(!w.matchCalls.some((n) => n?.includes(G3)), "Scoped-Lookup Guard: no caches.match for a missing pointer");
});
test("sw: active-gen re-hydration never recreates a retired cache; write-before-delete; unknown pin deletes nothing", async () => {
  const w = swWorld(); const a = await deployed(w, G1);
  const name = (await w.state()).gen_cache[G1]; (await w.caches.open(name)).m.delete(SCOPE + `v/${G1}/app.mjs`);
  deq(await text(await a.get(`./v/${G1}/app.mjs`, "c")), [200, relFiles(G1)[`./v/${G1}/app.mjs`]]); ok(w.puts.includes(SCOPE + `v/${G1}/app.mjs`));
  await w.caches.delete(name); const before = w.stores.size;
  deq(await text(await a.get(`./v/${G1}/app.mjs`, "c")), [200, relFiles(G1)[`./v/${G1}/app.mjs`]]); eq(w.stores.size, before, "retired cache not recreated");
  const w2 = swWorld(); const x = await deployed(w2, G1); w2.clients = ["keep"]; await x.nav("keep");
  const y = await deployed(w2, G2, x);
  ok((await w2.state()).gen_cache[G1], "pinned N kept");
  w2.clients = ["stranger"]; w2.now += 31000; w2.deletes.length = 0;
  await y.msg({ type: "ALIEN_PIN_GEN", gen: G2 }, "other");
  eq(w2.deletes.length, 0, "fail closed: a live client has an unknown pin"); ok((await w2.state()).gen_cache[G1]);
  const order = [], del = w2.caches.delete;
  w2.caches.delete = async (n) => { order.push((await w2.state()).gen_cache[G1] ?? null); return del(n); };
  await y.msg({ type: "ALIEN_PIN_GEN", gen: G2 }, "stranger");
  ok(order.length >= 1 && order.every((v) => v === null), "state committed (pointer removed) BEFORE caches.delete");
  ok(!(await w2.state()).activated_gens.includes(G1));
});
test("sw: 30 s reserved-navigation grace keeps a dead client's pin and its generation", async () => {
  const w = swWorld(); const a = await deployed(w, G1); await a.nav("nav1");
  w.clients = []; const b = await deployed(w, G2, a);
  let s = await w.state(); ok(s.client_pin.nav1 && s.gen_cache[G1], "within 30 s");
  w.now += 30001; await b.msg({ type: "ALIEN_PIN_GEN", gen: G2 }, "late");
  s = await w.state(); ok(!s.client_pin.nav1 && !s.gen_cache[G1], "expired pin -> N pruned");
});

test("reconciler: AM_P_CONTENT_MODE (prop 18) maps 0/1/2/unknown onto img.style.objectFit only", async () => {
  const modeProp = P.AM.AM_PROP_IMAGE_FIT;
  eq(modeProp, 18, "AM_P_CONTENT_MODE id");
  const imgTree = (mode) => ambp(1, 1, 1, [
    OP.create(1, 0), OP.create(2, 7), OP.create(3, 0), OP.root(1),
    OP.insert(1, 2, 0), OP.insert(1, 3, 1),
    OP.frame(1, 0, 0, 1600, 1600), OP.frame(2, 0, 0, 800, 800), OP.frame(3, 0, 0, 800, 800),
    ...(mode === undefined ? [] : [OP.i32(2, modeProp, mode)]),
    OP.i32(3, modeProp, 1),
  ]);
  for (const [mode, want] of [[undefined, "contain"], [0, "contain"], [1, "cover"], [2, "fill"], [99, "contain"], [-1, "contain"]]) {
    const r = await booted({ tree: imgTree(mode) });
    const img = r.host.rec.els.get(2).el, box = r.host.rec.els.get(3).el;
    eq(img.tagName, "IMG");
    eq(img.style.objectFit, want, `img mode ${mode}`);
    eq(box.style.objectFit, undefined, `non-img untouched for mode ${mode}`);
  }
});

test("reconciler: AM_P_CONTENT_MODE updates objectFit on the same image without leaving a stale style", async () => {
  const r = await booted({ tree: ambp(1, 1, 1, [OP.create(1, 7), OP.root(1), OP.frame(1, 0, 0, 800, 800)]) });
  const img = r.host.rec.els.get(1).el;
  eq(img.tagName, "IMG");
  eq(img.style.objectFit, "contain", "unset mode");
  let rev = 1;
  for (const [mode, want] of [[1, "cover"], [2, "fill"], [99, "contain"], [1, "cover"], [0, "contain"]]) {
    const patch = ambp(0, 1, ++rev, [OP.i32(1, P.AM.AM_PROP_IMAGE_FIT, mode)]);
    r.core.responses.push(() => ({ patch }));
    r.host.enqueue({ kind: 8 }); await tick();
    eq(r.host.rec.els.get(1).el, img, "image reused across updates");
    eq(img.style.objectFit, want, `updated img mode ${mode}`);
  }
});

// ============================================================ 10. static gates
const CORE = ["am_web_protocol", "am_web_codec", "am_web_measure", "am_web_native", "am_web_reconciler", "am_web_gestures", "am_web_host"].map((m) => m + ".mjs");
const ALL = [...CORE, "am_web_dev_client.mjs", "sw.js", "index.html", "manifest.webmanifest"];
export const SIZES = {};
test("static: node --check on every .mjs/.js", () => {
  for (const f of ALL.filter((x) => /\.(m?js)$/.test(x))) execFileSync(process.execPath, ["--check", path.join(WEB, f)]);
});
test("static: zero innerHTML / eval / new Function / style attribute strings / document.write", () => {
  for (const f of ALL) {
    const s = readFileSync(path.join(WEB, f), "utf8");
    for (const re of [/innerHTML/, /outerHTML/, /\beval\s*\(/, /new\s+Function/, /setAttribute\(\s*["']style/, /document\.write/, /insertAdjacentHTML/]) ok(!re.test(s), `${f}: ${re}`);
  }
});
test("static: index.html Profile B CSP meta first, zero inline script/style, relative manifest", () => {
  const h = readFileSync(path.join(WEB, "index.html"), "utf8"), head = h.slice(h.indexOf("<head>"));
  const csp = head.indexOf('http-equiv="Content-Security-Policy"');
  ok(csp > 0 && csp < head.indexOf("<script") && csp < head.indexOf("<link") && csp < head.indexOf("<meta charset"), "CSP before every script/link");
  ok(h.includes(`content="default-src 'none'; script-src 'self' 'wasm-unsafe-eval'; connect-src 'self'; img-src 'self'; style-src 'self'; worker-src 'self'; manifest-src 'self'; base-uri 'none'; form-action 'none'"`), "exact Profile B policy");
  for (const m of h.matchAll(/<script\b[^>]*>([\s\S]*?)<\/script>/g)) { ok(/\bsrc="\.\//.test(m[0]), "script must be external + relative"); eq(m[1].trim(), "", "no inline JS"); }
  ok(!/<style|\sstyle=|\son[a-z]+=/i.test(h), "no inline style/handlers"); ok(!/am_web_dev_client/.test(h), "dev client omitted");
  const man = JSON.parse(readFileSync(path.join(WEB, "manifest.webmanifest"), "utf8")); eq(man.start_url, "./"); eq(man.scope, "./");
});
test("static: OSS hygiene (no em/en dashes, banned terms, only public example URLs) in all owned files", () => {
  for (const f of [...ALL.map((x) => path.join(WEB, x)), REF, fileURLToPath(import.meta.url)]) {
    const s = readFileSync(f, "utf8");
    ok(!/[\u2013\u2014]/.test(s), f + ": em/en dash"); ok(!new RegExp("Live" + "View").test(s), f + ": banned term");
    ok(!/https?:\/\/(?!example\.com|ex\.test|alienlang\.github\.io|127\.0\.0\.1)[a-z0-9.-]+/i.test(s), f + ": unexpected absolute URL");
  }
});
test("wave16b red-team: same-patch create+delete, delete+recreate, native throw destroy, host teardown", async () => {
  const r = await booted();
  const rec = r.host.rec;
  // 1. Same-patch create + delete of detached node must NOT crash publish() with create(undefined)
  const p1 = R.prepare({ reset: true, viewEpoch: 1, frameSeq: 1, ops: [
    { op: 1, id: 1, kind: 1 }, { op: 2, id: 1 },
    { op: 1, id: 99, kind: 1 }, { op: 5, id: 99 },
  ] }, rec.committed, []);
  rec.publish(p1);
  ok(rec.els.has(1) && !rec.els.has(99), "detached create+delete leaves no dangling cr entry");
  // 2. Same-patch delete + recreate of live committed node must reject fail-closed
  const p2 = R.prepare({ reset: false, viewEpoch: 2, frameSeq: 2, ops: [
    { op: 1, id: 2, kind: 1 }, { op: 7, parent: 1, child: 2, index: 0 },
  ] }, rec.committed, []);
  rec.publish(p2);
  let threw = false;
  try {
    R.prepare({ reset: false, viewEpoch: 3, frameSeq: 3, ops: [
      { op: 4, parent: 1, child: 2 }, { op: 5, id: 2 }, { op: 1, id: 2, kind: 1 },
    ] }, rec.committed, []);
  } catch { threw = true; }
  ok(threw, "same-patch delete+recreate of live committed node rejected");
  // 3. Native view throwing in updateConfig still invokes destroy()
  let destroyed = 0;
  const reg = { view: () => ({ create: () => ({ el: r.host.doc.createElement("div"), updateConfig() { throw new Error("boom"); }, setFrame() {}, destroy() { destroyed++; } }) }) };
  const recN = new R.Reconciler({ doc: r.host.doc, mount: r.host.doc.createElement("div"), win: r.host.win, registry: reg, cb: r.host });
  recN.publish(R.prepare({ reset: true, viewEpoch: 1, frameSeq: 1, ops: [
    { op: 1, id: 1, kind: 12 }, { op: 9, id: 1, prop: 108, str: "test.v" }, { op: 2, id: 1 },
  ] }, recN.committed, []));
  ok(destroyed === 1, "native mount throw still invokes destroy()");
  // 4. AlienWebHost.viewport() is no-op after destroy() and ac is aborted
  r.host.ac = new AbortController();
  r.host.destroy();
  ok(r.host.ac.signal.aborted === true, "destroy() aborts ac");
  const qBefore = r.host.queue.length;
  r.host.viewport();
  ok(r.host.queue.length === qBefore, "viewport() after destroy() does not enqueue");
});
test("wave22b audit: rAF receiver binding, wheel/PAN NaN guard, 65KB paste clamp, wheel/LP timer cleanup & scroll+destroy", async () => {
  // 1. AlienWebPhysics default globalThis.requestAnimationFrame binds globalThis receiver (no Illegal invocation)
  const { AlienWebPhysics } = await import("../../ext/touch/web/am_web_anim.mjs");
  const { GestureController } = await import("../../ext/touch/web/am_web_gestures.mjs");
  const prevRaf = globalThis.requestAnimationFrame;
  let rafCalled = 0;
  globalThis.requestAnimationFrame = function strictRaf(cb) {
    if (this !== globalThis) throw new TypeError("Illegal invocation");
    rafCalled++;
    return 1;
  };
  try {
    const phys = new AlienWebPhysics({
      am_wasm_anim_start_spring: () => 1,
      am_wasm_anim_active_count: () => 0,
      am_wasm_anim_tick: () => 0,
    });
    phys.startSpring(1, 0, 0, 0, 0, 100, 320, 28, () => {});
    ok(rafCalled === 1, "AlienWebPhysics invokes requestAnimationFrame with globalThis receiver");
  } finally {
    if (prevRaf === undefined) delete globalThis.requestAnimationFrame;
    else globalThis.requestAnimationFrame = prevRaf;
  }

  // 2. GestureController: wheel during active PAN never produces NaN; end()/reset() clear wheel timers;
  //    >65KB text paste clamps UTF-8 cleanly; nested LONG pointerdown keeps single timer.
  const fired = [];
  let nextTid = 1;
  const activeTimers = new Map();
  const fakeTimers = {
    setTimeout(fn) { const id = nextTid++; activeTimers.set(id, fn); return id; },
    clearTimeout(id) { activeTimers.delete(id); },
  };
  const activeLedger = new Set();
  const fakeHost = {
    epoch: () => 1,
    bound: (id, k) => (k === 16 || k === 15 || k === 4 || k === 3 ? 1 : 0),
    transform: () => [0, 0, 0, 256],
    parentInv: () => (x, y) => [x, y],
    local: (_id, x, y) => [x, y],
    gesture: (id, k, on) => { const key = `${id}:${k}`; if (on) activeLedger.add(key); else activeLedger.delete(key); },
    emitContinuous: (r) => fired.push(r),
    emitDirect: (r) => fired.push(r),
    mount: { addEventListener() {}, removeEventListener() {} },
  };
  const gc = new GestureController(fakeHost, { timers: fakeTimers, now: () => 1000 });
  // Start active PAN on node 7, then dispatch ctrl+wheel on node 7
  gc.begin(7, 16, [{ x: 10, y: 10 }]);
  gc.wheel({ ctrlKey: true, deltaY: -10, clientX: 10, clientY: 10, preventDefault() {} }, 7);
  ok(fired.every((r) => !Number.isNaN(r.arg0)), "ctrl+wheel during active PAN never produces NaN");
  gc.end(7, 2);
  // Wheel pinch timer cleared AND ledger retired when begin() hands off to PAN
  gc.wheel({ ctrlKey: true, deltaY: -10, clientX: 10, clientY: 10, preventDefault() {} }, 8);
  ok(activeTimers.size === 1 && activeLedger.has("8:15"), "wheel pinch armed timeout & registered PINCH in ledger");
  const wheelCb = [...activeTimers.values()][0];
  fired.length = 0;
  gc.begin(8, 16, [{ x: 20, y: 20 }]);
  ok(activeTimers.size === 0 && !activeLedger.has("8:15") && activeLedger.has("8:16"),
     "begin() retires prior PINCH from ledger, cancels its timer, and registers PAN");
  ok(fired.some((r) => r.kind === 15 && r.arg4 === 2), "begin() emits terminal PINCH phase-2 event at handoff");
  wheelCb(); // even if stale callback already queued, ownership check protects PAN
  ok(gc.sess.get(8)?.kind === 16 && activeLedger.has("8:16"), "stale wheel callback cannot terminate replacement PAN session");
  gc.end(8, 2);
  ok(activeLedger.size === 0, "ending PAN leaves ledger completely empty");
  gc.reset();
  ok(activeTimers.size === 0, "reset() cancels active timeouts");
  // >65535 B UTF-8 input clamped cleanly without surrogate split
  const bigStr = "a".repeat(65534) + "👽" + "z".repeat(100);
  const elIn = { value: bigStr, amRev: 0 };
  fired.length = 0;
  gc.input({}, 9, elIn);
  ok(fired.length === 1 && Buffer.byteLength(fired[0].str, "utf8") <= 65535 && fired[0].str.length === 65534,
     "oversized paste clamped cleanly at UTF-8 & surrogate boundary");
  // Nested LONG pointerdown keeps only child timer
  const evDown = { pointerId: 1, pointerType: "mouse", clientX: 5, clientY: 5, target: {} };
  const fakeEl = { amG: new Map() };
  gc.down(evDown, 10, fakeEl);
  const tidCountAfterChild = activeTimers.size;
  gc.down(evDown, 11, fakeEl);
  ok(tidCountAfterChild === 1 && activeTimers.size === 1, "bubbled LONG pointerdown does not leak child timer");
  gc.lift(evDown, 10, fakeEl, 2);
  ok(activeTimers.size === 0, "pointerup clears single LONG timer");
  // reset() clears active pointer map so surviving elements do not jump into bogus PINCH
  const elR = { amG: new Map() };
  gc.down({ pointerId: 101, pointerType: "touch", clientX: 10, clientY: 10, target: elR }, 12, elR);
  gc.reset();
  ok(elR.amG.size === 0, "reset() clears tracked element pointer maps");
  fired.length = 0;
  gc.down({ pointerId: 102, pointerType: "touch", clientX: 20, clientY: 20, target: elR }, 12, elR);
  ok(gc.sess.get(12)?.kind === 16 && fired.at(-1)?.kind === 16, "single touch after reset() starts PAN, not bogus PINCH");
  // Duplicate pointerdown for already-tracked pointer updates position without re-beginning session
  fired.length = 0;
  gc.down({ pointerId: 102, pointerType: "touch", clientX: 25, clientY: 25, target: elR }, 12, elR);
  ok(fired.length === 0 && elR.amG.size === 1 && gc.sess.get(12)?.kind === 16, "duplicate pointerdown does not re-begin active PAN");
  // 3rd finger down/up during active 2-finger PINCH does not abort active PINCH
  gc.down({ pointerId: 103, pointerType: "touch", clientX: 60, clientY: 20, target: elR }, 12, elR);
  ok(gc.sess.get(12)?.kind === 15, "2nd finger upgrades PAN to PINCH");
  gc.down({ pointerId: 104, pointerType: "touch", clientX: 90, clientY: 20, target: elR }, 12, elR);
  gc.lift({ pointerId: 104, pointerType: "touch", clientX: 90, clientY: 20, target: elR }, 12, elR, 2);
  ok(gc.sess.get(12)?.kind === 15 && elR.amG.size === 2, "3rd finger down/up preserves active 2-finger PINCH");
  gc.reset();
  // Extreme/NaN ctrl+wheel deltaY never produces NaN focal point or wedges scale at Infinity/0
  fired.length = 0;
  gc.wheel({ ctrlKey: true, deltaY: Number.NaN, clientX: 50, clientY: 40, preventDefault() {} }, 13);
  ok(!gc.sess.has(13), "NaN wheel deltaY is ignored");
  gc.wheel({ ctrlKey: true, deltaY: -1e9, clientX: 50, clientY: 40, preventDefault() {} }, 13);
  const wMax = fired.at(-1);
  ok(wMax && wMax.arg0 === 4096 && wMax.arg1 === 50 && wMax.arg2 === 40, "huge negative deltaY clamps scale without NaN focal teleport");
  eq(gc.sess.get(13).k, 16, "wheel max zoom k clamped at 16");
  gc.wheel({ ctrlKey: true, deltaY: 50, clientX: 50, clientY: 40, preventDefault() {} }, 13);
  ok(fired.at(-1).arg0 < 4096, "wheel zoom-out recovers immediately from 16x max clamp");
  gc.wheel({ ctrlKey: true, deltaY: 1e9, clientX: 50, clientY: 40, preventDefault() {} }, 13);
  ok(fired.at(-1).arg0 === 16, "huge positive deltaY clamps cleanly at min scale 16");
  eq(gc.sess.get(13).k, 1 / 16, "wheel min zoom k clamped at 1/16");
  gc.wheel({ ctrlKey: true, deltaY: -50, clientX: 50, clientY: 40, preventDefault() {} }, 13);
  ok(fired.at(-1).arg0 > 16, "wheel zoom-in recovers immediately from 1/16x min clamp");
  gc.reset();

  // 3. Reconciler: SCROLL_TO + DESTROY of same node in one patch does not crash publish()
  const rEnv = await booted();
  const r2 = rEnv.host.rec;
  const pInit = R.prepare({
    reset: true, viewEpoch: 1, frameSeq: 1, ops: [
      { op: 1, id: 1, kind: 1 }, { op: 2, id: 1 }, { op: 12, id: 1, x: 0, y: 0, w: 100, h: 100 },
      { op: 1, id: 2, kind: 8 }, { op: 7, parent: 1, child: 2, index: 0 }, { op: 12, id: 2, x: 0, y: 0, w: 100, h: 100 },
    ],
  }, r2.committed, []);
  r2.publish(pInit);
  const pDel = R.prepare({
    reset: false, viewEpoch: 2, frameSeq: 2, ops: [
      { op: 14, id: 2, target: 40, jump: 1 },
      { op: 4, parent: 1, child: 2 },
      { op: 5, id: 2 },
    ],
  }, r2.committed, []);
  r2.publish(pDel);
  ok(!r2.committed.nodes.has(2), "SCROLL_TO + DESTROY in same patch succeeds without post-commit crash");
  rEnv.host.destroy();
});
test("wave24b: protocol predicates reject non-integers/strings/BigInt/Symbol & host.write survives memory.grow in buf_cap", async () => {
  for (const bad of [1.5, 100.5, "1", "100", NaN, Infinity, -Infinity, null, undefined, 1n, Symbol("x")]) {
    eq(P.AM.amProfilePropI32Admitted(2, bad), false, `propI32 rejects ${String(bad)}`);
    eq(P.AM.amProfilePropStrAdmitted(2, bad), false, `propStr rejects ${String(bad)}`);
    eq(P.AM.amProfileEventAdmitted(2, bad), false, `evAdmitted rejects ${String(bad)}`);
    eq(P.AM.amProfileEventBindable(2, 0, bad), false, `evBindable rejects ${String(bad)}`);
    eq(P.AM.amProfileEffectAdmitted(2, bad), false, `effAdmitted rejects ${String(bad)}`);
  }
  const env = await booted();
  const mem = new WebAssembly.Memory({ initial: 1, maximum: 4 });
  env.host.mem = mem;
  env.host.x.memory = mem;
  let grew = 0;
  env.host.x.am_wasm_buf_ptr = () => 64;
  env.host.x.am_wasm_buf_cap = () => { if (!grew) { grew = 1; mem.grow(1); } return 256; };
  ok(env.host.write(1, new Uint8Array([1, 2, 3, 4])), "host.write refreshes mem.buffer after buf_cap grows memory");
  eq(new Uint8Array(mem.buffer, 64, 4)[3], 4, "written bytes land in grown buffer");
  env.host.destroy();
});
test("wave25c: unreachable node, zero-id AMEF, ModalHistory.dispose, GestureController.drop/epoch, live() kind-9 & dispatch() containment", async () => {
  // 1. Valid 1-node patch passes, adding unreachable node #2 fails with AmInvalid("0")
  const okPatch = { reset: true, viewEpoch: 1, frameSeq: 1, ops: [{ op: 1, id: 1, kind: 1 }, { op: 2, id: 1 }] };
  ok(R.prepare(okPatch, R.emptyShadow()).sh.root === 1, "baseline 1-node patch must pass");
  const badPatch = { reset: true, viewEpoch: 1, frameSeq: 1, ops: [{ op: 1, id: 1, kind: 1 }, { op: 1, id: 2, kind: 4 }, { op: 2, id: 1 }] };
  let threw = false;
  try { R.prepare(badPatch, R.emptyShadow()); } catch (e) { threw = e instanceof P.AmInvalid && e.message === "0"; }
  ok(threw, "prepare must reject unreachable node");
  // 2. Zero effect ID rejected by decodeAmef() with tag "id"
  const amef = new Uint8Array(24);
  const dv = new DataView(amef.buffer);
  dv.setUint32(0, P.AM.AM_MAGIC_AMEF, true); dv.setUint16(4, 1, true); dv.setUint16(6, 0, true);
  dv.setUint32(8, 1, true); dv.setUint32(12, 1, true);
  dv.setUint32(16, 0, true); amef[20] = 3; amef[21] = 0; dv.setUint16(22, 0, true);
  let amefThrew = false;
  try { P.decodeAmef(amef); } catch (e) { amefThrew = e instanceof P.AmInvalid && e.message === "id"; }
  ok(amefThrew, "decodeAmef must reject effect id 0");
  // 3. ModalHistory.dispose neutralizes owned active modal state
  let st = { amModal: true, amBase: false, hostId: "h25", markerSeq: 1 };
  const hist = { get state() { return st; }, replaceState(s) { st = s; }, pushState(s) { st = s; }, back() {} };
  const mh = new R.ModalHistory(hist, "h25", () => 1, () => {});
  mh.active = 1; mh.dispose();
  ok(st.amModal === false && st.amBase === true && mh.active === 0, "ModalHistory.dispose must neutralize marker");
  // 4. GestureController.drop clears timer, session ledger, amG/els; tap timer respects epoch pin
  let cleared = 0, ledOff = 0, tapSent = 0, ep = 1, tapCb = null;
  const gc = new G.GestureController(
    { mount: null, bound: () => 1, epoch: () => ep, emitDirect: () => { tapSent++; }, gesture: (_i, _k, on) => { if (!on) ledOff++; } },
    { now: () => 0, timers: { setTimeout: (fn) => { tapCb = fn; return 77; }, clearTimeout: (t) => { if (t === 77) cleared++; } } });
  gc.click({ type: "pointerup", clientX: 5, clientY: 5 }, 5);
  ep = 2; tapCb();
  ok(tapSent === 0, "single-tap timer must not fire after epoch advances");
  gc.taps.set(9, { timer: 77 });
  gc.sess.set(9, { kind: 16, timer: 77 });
  const amG = new Map([[1, {}]]);
  const el = { amG, remove() {} };
  gc.els.add(el);
  const recFake = Object.create(R.Reconciler.prototype);
  recFake.gestures = gc; recFake.measurer = null; recFake.els = new Map([[9, { el }]]);
  recFake.drop(9, { el });
  ok(cleared === 2 && ledOff === 1 && !gc.taps.has(9) && !gc.sess.has(9) && amG.size === 0 && !gc.els.has(el), "Reconciler.drop must wire gestures.drop and clear ledger");
  // 5. Host live() verifies kind-9 codeEpoch & dispatch() completes sync throw / async rejection with -26
  const hFake = Object.create(H.AlienWebHost.prototype);
  hFake.state = "READY"; hFake.call = () => 7;
  ok(hFake.live({ kind: 9, arg3: 7 }) === true && hFake.live({ kind: 9, arg3: 6 }) === false, "live() must enforce kind-9 codeEpoch");
  const doneCalls = [];
  const amef2 = new Uint8Array(32);
  const dv2 = new DataView(amef2.buffer);
  dv2.setUint32(0, P.AM.AM_MAGIC_AMEF, true); dv2.setUint16(4, 1, true); dv2.setUint16(6, 0, true);
  dv2.setUint32(8, 7, true); dv2.setUint32(12, 2, true);
  dv2.setUint32(16, 1, true); amef2[20] = 1; amef2[21] = 0; dv2.setUint16(22, 0, true);
  dv2.setUint32(24, 2, true); amef2[28] = 3; amef2[29] = 0; dv2.setUint16(30, 0, true);
  hFake.fifo = [{ key: "k", bytes: amef2 }];
  hFake.effects = { 1: () => { throw new Error("boom"); }, 3: () => Promise.reject(new Error("rej")) };
  hFake.complete = (id, _e, st2) => { doneCalls.push([id, st2]); };
  hFake.dispatch(null);
  await Promise.resolve(); await Promise.resolve();
  ok(doneCalls.length === 2 && doneCalls[0][0] === 1 && doneCalls[0][1] === -26 && doneCalls[1][0] === 2 && doneCalls[1][1] === -26, "dispatch must complete throwing & rejecting effects with -26");
  // 6. R357: trsInvert(sc=0), parentInv scale underflow/clamp, encodeEv(Inf) safety, PAN-only 2nd pointer guard
  const inv0 = P.trsInvert(100, 80, 0, 0, 0, 0, 10, 20);
  ok(Number.isFinite(inv0[0]) && Number.isFinite(inv0[1]) && inv0[0] === 50 && inv0[1] === 40, "trsInvert(sc=0) stays finite");
  eq(P.packVel(Number.NaN, Number.POSITIVE_INFINITY), 0, "packVel guards non-finite velocities");
  ok(P.encodeEv({ kind: 16, target: 1, handler: 1, arg0: Number.POSITIVE_INFINITY, arg1: 0, arg2: 0 }).length === 44, "encodeEv guards non-finite arg0");
  const hScale = Object.create(H.AlienWebHost.prototype);
  const deepNodes = new Map();
  for (let i = 1; i <= 260; i++) deepNodes.set(i, { id: i, parent: i === 1 ? 0 : i - 1, p: { 23: 16 } });
  hScale.node = (id) => deepNodes.get(id);
  const pinvDeep = hScale.parentInv(260)(160, -160);
  ok(Number.isFinite(pinvDeep[0]) && Number.isFinite(pinvDeep[1]) && Math.abs(pinvDeep[0]) <= P.AM.AM_Q4_COORD_MAX, "parentInv guards deep scale underflow and clamps to Q4 envelope");
  const panOnlyFired = [];
  const gcPan = new G.GestureController(
    { mount: null, bound: (_i, k) => (k === 16 ? 1 : 0), epoch: () => 1, transform: () => [0, 0, 0, 256], parentInv: () => (x, y) => [x, y], local: (_i, x, y) => [x, y], gesture() {}, emitContinuous: (r) => panOnlyFired.push(r), emitDirect() {} },
    { now: () => 100 });
  const elPan = { amG: new Map() };
  gcPan.down({ pointerId: 1, pointerType: "touch", clientX: 10, clientY: 10, target: elPan }, 5, elPan);
  gcPan.down({ pointerId: 2, pointerType: "touch", clientX: 90, clientY: 90, target: elPan }, 5, elPan);
  ok(elPan.amG.size === 1 && !elPan.amG.has(2) && gcPan.sess.get(5)?.kind === 16, "PAN-only node rejects 2nd pointer without leaking capture");
});
test("wave26d: form input_type/return_key/focused props, IME composition guard, and AM_EV_LIFECYCLE singleton", async () => {
  // 1. Codec & protocol validation for props 30..32 and event 19
  ok(P.propValid(2, 30, 0) && P.propValid(2, 30, 4) && !P.propValid(2, 30, 5) && !P.propValid(1, 30, 0), "INPUT_TYPE bounds & profile gate");
  ok(P.propValid(2, 31, 0) && P.propValid(2, 31, 4) && !P.propValid(2, 31, 5) && !P.propValid(1, 31, 0), "RETURN_KEY bounds & profile gate");
  ok(P.propValid(2, 32, 0) && P.propValid(2, 32, 1) && !P.propValid(2, 32, 2) && !P.propValid(1, 32, 0), "FOCUSED bounds & profile gate");
  ok(P.AM.amProfileEventAdmitted(2, 19) && !P.AM.amProfileEventAdmitted(1, 19) && !P.AM.amProfileEventAdmitted(2, 20), "AM_EV_LIFECYCLE profile gate");
  eq(P.AM.amPropI32Default("constructor"), 0, "amPropI32Default rejects prototype keys");
  eq(P.AM.amPropI32Default(23), 256, "amPropI32Default(SCALE_Q8) == 256");
  // 2. Reconciler form props + focus/blur transition + IME composition guard
  const doc = new FakeDoc(), mount = doc.createElement("div"), hostRecs = [];
  const gHost = { mount, bound: (_id, k) => (k === 4 ? 7 : 0), epoch: () => 1, emitDirect: (r) => hostRecs.push(r) };
  const gc = new G.GestureController(gHost, { now: () => 1 });
  const rec = new R.Reconciler({ doc, mount, gestures: gc, measurer: { planFor: () => ({ lines: [""], lineH: 20 }), unpin: () => {} }, cb: { modalChanged() {}, now: () => 1 } });
  const tf = (it, rk, fc, txt) => [
    { op: 1, id: 1, kind: 6 }, { op: 2, id: 1 }, { op: 11, id: 1, ev: 4, handler: 7 },
    { op: 8, id: 1, prop: 30, val: it }, { op: 8, id: 1, prop: 31, val: rk }, { op: 8, id: 1, prop: 32, val: fc },
    { op: 9, id: 1, prop: 100, str: txt }, { op: 12, id: 1, x: 0, y: 0, w: 3200, h: 640 },
  ];
  rec.publish(R.prepare({ reset: true, viewEpoch: 1, frameSeq: 1, ops: tf(4, 4, 1, "init") }, R.emptyShadow()));
  const el = rec.els.get(1).el;
  let focusN = 0, blurN = 0; el.focus = () => focusN++; el.blur = () => blurN++;
  eq(el.type, "password", "INPUT_PASSWORD -> type=password");
  eq(el.enterKeyHint, "send", "RETURN_SEND -> enterKeyHint=send");
  eq(el.value, "init", "initial text applied");
  // Transition focused 1 -> 0 -> 1 and verify number inputMode
  rec.publish(R.prepare({ reset: false, viewEpoch: 1, frameSeq: 2, ops: [{ op: 8, id: 1, prop: 30, val: 2 }, { op: 8, id: 1, prop: 32, val: 0 }] }, rec.committed));
  eq(el.type, "text", "INPUT_NUMBER -> type=text"); eq(el.inputMode, "numeric", "INPUT_NUMBER -> inputMode=numeric");
  eq(blurN, 1, "focused 1->0 triggers blur()");
  rec.publish(R.prepare({ reset: false, viewEpoch: 1, frameSeq: 3, ops: [{ op: 8, id: 1, prop: 32, val: 1 }] }, rec.committed));
  eq(focusN, 1, "focused 0->1 triggers focus()");
  // IME compositionstart suppresses intermediate input & shields DOM .value; compositionend flushes once
  el.value = "nihon";
  el.dispatch("compositionstart");
  el.dispatch("input");
  eq(hostRecs.length, 0, "mid-IME input must not emit TEXT_CHANGE");
  rec.publish(R.prepare({ reset: false, viewEpoch: 1, frameSeq: 4, ops: [{ op: 9, id: 1, prop: 100, str: "clobber" }] }, rec.committed));
  eq(el.value, "nihon", "mid-IME patch must not clobber active composition buffer");
  el.value = "日本";
  el.dispatch("compositionend");
  eq(hostRecs.length, 1, "compositionend emits final committed TEXT_CHANGE once");
  eq(hostRecs[0].str, "日本", "compositionend carries committed UTF-8 string");
  // Changing el.type mid-composition clears amIme so subsequent input is not permanently stuck (L2)
  el.dispatch("compositionstart");
  rec.publish(R.prepare({ reset: false, viewEpoch: 1, frameSeq: 5, ops: [{ op: 8, id: 1, prop: 30, val: 1 }] }, rec.committed));
  eq(el.type, "email", "INPUT_EMAIL -> type=email");
  el.value = "a@b.c"; el.dispatch("input");
  eq(hostRecs.length, 2, "type change clears stuck amIme so input resumes cleanly");
  // 3. AlienWebHost.lifecycle(k) validation, busy queueing & destroyed fail-closed
  const r = await booted();
  const before = r.core.batches.length;
  eq(r.host.lifecycle(-1), false, "lifecycle(-1) rejected");
  eq(r.host.lifecycle(5), false, "lifecycle(5) rejected");
  eq(r.host.lifecycle(1.5), false, "lifecycle(1.5) rejected");
  r.host.busy = true;
  eq(r.host.lifecycle(1), true, "lifecycle(BACKGROUND=1) queues cleanly while busy");
  r.host.busy = false;
  eq(r.host.lifecycle(4), true, "lifecycle(THEME_DARK=4) accepted");
  await tick();
  const lcBatches = recsOf(r, before);
  ok(lcBatches.length >= 2 && lcBatches[0].length === 1 && lcBatches[0][0].kind === 19 && lcBatches[0][0].arg0 === 1,
     "AM_EV_LIFECYCLE dispatched as flags-0 singleton batch with arg0=1");
  ok(lcBatches[1].length === 1 && lcBatches[1][0].kind === 19 && lcBatches[1][0].arg0 === 4,
     "AM_EV_LIFECYCLE(THEME_DARK=4) dispatched as singleton batch");
  r.host.destroy();
  eq(r.host.lifecycle(0), false, "lifecycle rejected after destroy()");
});
test("web scroll & gesture polish: iOS momentum, incremental child diff, async decode, 0-vel, inList pan-y, nested tap dedup, and 8px/650ms guards", async () => {
  // 1. SCR iOS momentum styles, async image decoding, incremental child diff preserves untouched siblings
  const lw = { list: 9, total: 100, first: 0, end: 3, itemH: 200 * 16, restore: 0 };
  const tree = ambp(1, 1, 1, [
    OP.create(1, 9), OP.create(2, 0), OP.create(3, 0), OP.create(4, 7),
    OP.root(1), OP.insert(1, 2, 0), OP.insert(1, 3, 1), OP.insert(2, 4, 0),
    OP.frame(1, 0, 0, 6400, 12800), OP.frame(2, 0, 0, 6400, 3200), OP.frame(3, 0, 3200, 6400, 3200), OP.frame(4, 0, 0, 1600, 1600),
    OP.bind(2, 16, 81), OP.bind(2, 2, 82), OP.bind(4, 2, 83), OP.list(1, lw),
  ]);
  const r = await booted({ tree });
  const L = r.host.rec.els.get(1), outer = L.el, row2 = r.host.rec.els.get(2).el, row3 = r.host.rec.els.get(3).el, img4 = r.host.rec.els.get(4).el;
  eq(outer.style.WebkitOverflowScrolling, "touch", "SCR enables native iOS momentum");
  eq(outer.style.touchAction, "pan-y", "SCR sets touch-action: pan-y");
  eq(img4.decoding, "async", "AM_VIEW_IMAGE sets decoding=async");
  eq(row2.style.touchAction, "pan-y", "PAN node inside [role=list] never forces touch-action: none");

  // Incremental child diff: sliding window (remove row 2, append row 5) never detaches surviving row 3
  let row3Removes = 0;
  const origRm = row3.remove.bind(row3);
  row3.remove = () => { row3Removes++; origRm(); };
  r.core.responses.push(() => ({
    patch: ambp(0, 1, 2, [
      OP.remove(1, 2), OP.remove(2, 4), OP.destroy(4), OP.destroy(2),
      OP.create(5, 0), OP.insert(1, 5, 1), OP.frame(5, 0, 6400, 6400, 3200),
      OP.list(1, { list: 9, total: 100, first: 1, end: 4, itemH: 200 * 16, restore: 3200 }),
    ]),
  }));
  r.host.enqueue({ kind: 8 }); await tick();
  eq(row3Removes, 0, "incremental syncKids must not detach untouched sibling row 3");
  deq(L.win.children.map((x) => Number(x.dataset.amId)), [3, 5], "list window children updated cleanly in order");

  // 2. onScroll emits arg2=0 (no raw Q4 velocity overscan thrash), caches 1:1 winY, guards fling restore vs forced jump
  outer.clientHeight = 800;
  outer.dispatch("touchstart");
  outer._scrollTop = 400; outer.dispatch("scroll");
  r.flushRaf(); await tick();
  const sEv = r.core.batches.at(-1).recs[0];
  eq(sEv.kind, 6); eq(sEv.arg2, 0, "web onScroll emits velocity 0 to prevent overscan thrash");
  r.host.rec.setScroll(L, 0, 0);
  eq(outer.scrollTop, 400, "non-forced scroll restore skipped during active touch");
  outer.dispatch("touchend");
  r.host.rec.setScroll(L, 0, 0);
  eq(outer.scrollTop, 400, "non-forced scroll restore skipped during 650 ms fling window");
  r.host.rec.setScroll(L, 1600, 1);
  eq(outer.scrollTop, 100, "forced OP_SCROLL_TO jump still applies immediately");

  // 3. Nested TAP VNodes fire strictly once (__amTapHandled + stopPropagation); 8px slop; 650ms/48px synthetic detail=0 ghost-click dedup
  const r2 = await booted({ tree: ambp(1, 1, 1, [
    OP.create(1, 0), OP.create(2, 0), OP.create(3, 0),
    OP.root(1), OP.insert(1, 2, 0), OP.insert(2, 3, 0),
    OP.bind(2, 2, 10), OP.bind(3, 2, 11),
    OP.frame(1, 0, 0, 6400, 6400), OP.frame(2, 0, 0, 6400, 6400), OP.frame(3, 0, 0, 3200, 3200),
  ]) });
  const parentEl = r2.host.rec.els.get(2).el, childEl = r2.host.rec.els.get(3).el;
  let from = r2.core.batches.length;
  const sharedClick = { isTrusted: true, detail: 1, clientX: 20, clientY: 20, stopPropagation() { this.stopped = true; } };
  const ev1 = childEl.dispatch("click", sharedClick);
  parentEl.dispatch("click", ev1); // simulate bubble delivery of the same event object
  const fired = recsOf(r2, from).flat();
  deq(fired.map((x) => [x.target, x.handler]), [[3, 11]], "nested TAP dispatches once for innermost child only");
  eq(ev1.stopped, true, "click stops propagation once handled");
  eq(ev1.__amTapHandled, 1, "click stamps __amTapHandled");

  // Synthetic detail=0 ghost click at non-zero touch coords within 650 ms / 48 px is swallowed
  from = r2.core.batches.length;
  childEl.dispatch("pointerdown", { pointerType: "touch", pointerId: 11, isPrimary: true, clientX: 100, clientY: 120 });
  childEl.dispatch("pointerup", { pointerType: "touch", pointerId: 11, isPrimary: true, clientX: 102, clientY: 121 });
  r2.timers.advance(550);
  childEl.dispatch("click", { isTrusted: true, detail: 0, clientX: 130, clientY: 125 });
  eq(recsOf(r2, from).flat().length, 1, "650 ms / 48 px dedup swallows synthetic detail=0 ghost click at touch coords");

  // 9 px touch drag cancels tap (8 px slop)
  from = r2.core.batches.length;
  childEl.dispatch("pointerdown", { pointerType: "touch", pointerId: 12, isPrimary: true, clientX: 100, clientY: 100 });
  childEl.dispatch("pointermove", { pointerType: "touch", pointerId: 12, clientX: 100, clientY: 109 });
  childEl.dispatch("pointerup", { pointerType: "touch", pointerId: 12, clientX: 100, clientY: 109 });
  eq(recsOf(r2, from).flat().length, 0, "9 px touch drag cancels tap under 8 px slop");

  // 4. DOUBLE_TAP-only node never emits spurious handler=0 TAP; TAP+DOUBLE_TAP survives same-epoch frame updates
  const r3 = await booted({ tree: baseTree(1, [OP.bind(2, 17, 50), OP.bind(3, 17, 51), OP.bind(3, 2, 52)]) });
  const dtOnly = r3.host.rec.els.get(2).el, both = r3.host.rec.els.get(3).el;
  from = r3.core.batches.length;
  dtOnly.dispatch("click", { clientX: 15, clientY: 15 });
  r3.timers.advance(350); await tick();
  eq(recsOf(r3, from).flat().length, 0, "DOUBLE_TAP-only node does not emit spurious TAP on timer expiry");
  from = r3.core.batches.length;
  both.dispatch("click", { clientX: 15, clientY: 15 });
  // Simulate unrelated same-epoch frame commit (frameSeq 1 -> 2, viewEpoch stays 1) during 300 ms window
  r3.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.i32(2, 8, 200)]) }));
  r3.host.enqueue({ kind: 8 }); await tick();
  r3.timers.advance(300); await tick();
  const tapAfterCommit = recsOf(r3, from).flat().filter((x) => x.kind === 2);
  deq(tapAfterCommit.map((x) => [x.target, x.handler]), [[3, 52]], "delayed single-tap survives same-epoch frame commits");

  // 5. Round-1 audit regressions:
  // (a) TAP+DOUBLE_TAP+PAN node: automatic lostpointercapture right after pointerup must NOT clear single-tap or double-tap
  const r4 = await booted({ tree: baseTree(1, [OP.bind(2, 2, 60), OP.bind(2, 17, 61), OP.bind(2, 16, 62)]) });
  const panDt = r4.host.rec.els.get(2).el;
  from = r4.core.batches.length;
  panDt.dispatch("pointerdown", { pointerType: "touch", pointerId: 21, isPrimary: true, clientX: 50, clientY: 50 });
  panDt.dispatch("pointerup", { pointerType: "touch", pointerId: 21, isPrimary: true, clientX: 50, clientY: 50 });
  panDt.dispatch("lostpointercapture", { pointerType: "touch", pointerId: 21, isPrimary: true, clientX: 50, clientY: 50 });
  r4.timers.advance(310); await tick();
  const singleAfterLpc = recsOf(r4, from).flat().filter((x) => x.kind === 2);
  deq(singleAfterLpc.map((x) => [x.target, x.handler]), [[2, 60]], "single TAP survives automatic lostpointercapture after pointerup");

  from = r4.core.batches.length;
  panDt.dispatch("pointerdown", { pointerType: "touch", pointerId: 22, isPrimary: true, clientX: 50, clientY: 50 });
  panDt.dispatch("pointerup", { pointerType: "touch", pointerId: 22, isPrimary: true, clientX: 50, clientY: 50 });
  panDt.dispatch("lostpointercapture", { pointerType: "touch", pointerId: 22, isPrimary: true, clientX: 50, clientY: 50 });
  r4.timers.advance(100);
  panDt.dispatch("pointerdown", { pointerType: "touch", pointerId: 23, isPrimary: true, clientX: 51, clientY: 51 });
  panDt.dispatch("pointerup", { pointerType: "touch", pointerId: 23, isPrimary: true, clientX: 51, clientY: 51 });
  panDt.dispatch("lostpointercapture", { pointerType: "touch", pointerId: 23, isPrimary: true, clientX: 51, clientY: 51 });
  await tick();
  const dblAfterLpc = recsOf(r4, from).flat().filter((x) => x.kind === 17);
  deq(dblAfterLpc.map((x) => [x.target, x.handler]), [[2, 61]], "DOUBLE_TAP survives automatic lostpointercapture between taps");

  // (b) TAP child inside PAN parent: pointerup must NOT call stopPropagation so parent PAN cleans up cleanly
  const r5 = await booted({ tree: ambp(1, 1, 1, [
    OP.create(1, 0), OP.create(2, 0), OP.create(3, 0),
    OP.root(1), OP.insert(1, 2, 0), OP.insert(2, 3, 0),
    OP.str(1, 104, "list"), // app-authored role="list" on non-scroll BOX must NOT force pan-y
    OP.bind(2, 16, 70), OP.bind(3, 2, 71),
    OP.frame(1, 0, 0, 6400, 6400), OP.frame(2, 0, 0, 6400, 6400), OP.frame(3, 0, 0, 3200, 3200),
  ]) });
  const panParent = r5.host.rec.els.get(2).el, tapChild = r5.host.rec.els.get(3).el;
  eq(panParent.style.touchAction, "none", "non-scroll BOX with app-authored role=list preserves PAN touch-action: none");
  const downEv = { pointerType: "touch", pointerId: 31, isPrimary: true, clientX: 40, clientY: 40 };
  tapChild.dispatch("pointerdown", downEv);
  panParent.dispatch("pointerdown", downEv);
  const upObj = { pointerType: "touch", pointerId: 31, isPrimary: true, clientX: 40, clientY: 40, stopPropagation() { this.stopped = true; } };
  const up1 = tapChild.dispatch("pointerup", upObj);
  eq(up1.stopped, undefined, "pointerup tap handling must not stopPropagation");
  panParent.dispatch("pointerup", up1);
  eq(panParent.amG.size, 0, "ancestor PAN cleans up active pointer cleanly after child TAP pointerup");
  deq(r5.host.ledger, [], "no leaked PAN session in active gesture ledger");

  // 6. Adversarial regressions:
  // (a) syncKids permutations (reverse, rotate, partial remove+insert, empty) keep DOM order exact
  const r6 = await booted({ tree: ambp(1, 1, 1, [
    OP.create(1, 0), OP.create(2, 0), OP.create(3, 0), OP.create(4, 0),
    OP.root(1), OP.insert(1, 2, 0), OP.insert(1, 3, 1), OP.insert(1, 4, 2),
    OP.frame(1, 0, 0, 6400, 6400), OP.frame(2, 0, 0, 1600, 1600), OP.frame(3, 0, 1600, 1600, 1600), OP.frame(4, 0, 3200, 1600, 1600),
  ]) });
  const box6 = r6.host.rec.els.get(1).box;
  const kidsOf = () => box6.children.map((x) => Number(x.dataset.amId));
  deq(kidsOf(), [2, 3, 4], "initial child order");
  // Reverse [2,3,4] -> [4,3,2] via OP_MOVE
  r6.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.move(1, 4, 0), OP.move(1, 3, 1)]) }));
  r6.host.enqueue({ kind: 8 }); await tick();
  deq(kidsOf(), [4, 3, 2], "syncKids reverse order");
  // Rotate left [4,3,2] -> [3,2,4]
  r6.core.responses.push(() => ({ patch: ambp(0, 1, 3, [OP.move(1, 4, 2)]) }));
  r6.host.enqueue({ kind: 8 }); await tick();
  deq(kidsOf(), [3, 2, 4], "syncKids rotate-left");
  // Remove all -> empty []
  r6.core.responses.push(() => ({ patch: ambp(0, 1, 4, [OP.remove(1, 3), OP.remove(1, 2), OP.remove(1, 4), OP.destroy(3), OP.destroy(2), OP.destroy(4)]) }));
  r6.host.enqueue({ kind: 8 }); await tick();
  deq(kidsOf(), [], "syncKids empty");

  // (b) Multi-touch ScrollView guard: lifting 1 of 2 fingers keeps L.touch > 0 past 650 ms
  outer.dispatch("touchstart", { touches: [{}, {}] });
  outer.dispatch("touchend", { touches: [{}] });
  r.timers.advance(700);
  r.host.rec.setScroll(L, 0, 0);
  eq(outer.scrollTop, 100, "non-forced restore stays blocked while second finger remains down past 650 ms");
  outer.dispatch("touchend", { touches: [] });
  r.timers.advance(651);
  r.host.rec.setScroll(L, 0, 0);
  eq(outer.scrollTop, 0, "non-forced restore resumes once all fingers lift and 650 ms fling window elapses");

  // (c) Reparenting container with PAN-bound descendant into & out of ScrollView syncs touchAction
  const r7 = await booted({ tree: ambp(1, 1, 1, [
    OP.create(1, 0), OP.create(2, 8), OP.create(3, 0), OP.create(4, 0),
    OP.root(1), OP.insert(1, 2, 0), OP.insert(1, 3, 1), OP.insert(3, 4, 0),
    OP.bind(4, 16, 90),
    OP.frame(1, 0, 0, 6400, 6400), OP.frame(2, 0, 0, 6400, 3200), OP.frame(3, 0, 0, 3200, 1600), OP.frame(4, 0, 0, 1600, 1600),
  ]) });
  const panDesc = r7.host.rec.els.get(4).el;
  eq(panDesc.style.touchAction, "none", "PAN descendant outside ScrollView starts with touch-action: none");
  r7.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.remove(1, 3), OP.insert(2, 3, 0)]) }));
  r7.host.enqueue({ kind: 8 }); await tick();
  eq(panDesc.style.touchAction, "pan-y", "reparenting PAN subtree into ScrollView updates descendant touchAction to pan-y");
  r7.core.responses.push(() => ({ patch: ambp(0, 1, 3, [OP.remove(2, 3), OP.insert(1, 3, 1)]) }));
  r7.host.enqueue({ kind: 8 }); await tick();
  eq(panDesc.style.touchAction, "none", "reparenting PAN subtree out of ScrollView restores descendant touchAction to none");

  // (d) Keyboard Enter/Space click at (0,0) survives 650ms/48px ghost-click dedup; real pointercancel clears pending single-tap;
  //     rebinding TAP during 300ms DOUBLE_TAP window suppresses stale callback
  from = r2.core.batches.length;
  childEl.dispatch("pointerdown", { pointerType: "touch", pointerId: 41, isPrimary: true, clientX: 10, clientY: 10 });
  childEl.dispatch("pointerup", { pointerType: "touch", pointerId: 41, isPrimary: true, clientX: 10, clientY: 10 });
  childEl.dispatch("click", { isTrusted: true, detail: 0, clientX: 0, clientY: 0 });
  eq(recsOf(r2, from).flat().length, 2, "keyboard Enter/Space click at (0,0) is never swallowed by ghost-click dedup");

  from = r4.core.batches.length;
  panDt.dispatch("pointerdown", { pointerType: "touch", pointerId: 42, isPrimary: true, clientX: 50, clientY: 50 });
  panDt.dispatch("pointerup", { pointerType: "touch", pointerId: 42, isPrimary: true, clientX: 50, clientY: 50 });
  panDt.dispatch("pointercancel", { pointerType: "touch", pointerId: 43, isPrimary: true, clientX: 50, clientY: 50 });
  r4.timers.advance(310); await tick();
  eq(recsOf(r4, from).flat().filter((x) => x.kind === 2).length, 0, "real pointercancel clears pending delayed single-tap timer");

  from = r4.core.batches.length;
  panDt.dispatch("pointerdown", { pointerType: "touch", pointerId: 44, isPrimary: true, clientX: 50, clientY: 50 });
  panDt.dispatch("pointerup", { pointerType: "touch", pointerId: 44, isPrimary: true, clientX: 50, clientY: 50 });
  r4.core.responses.push(() => ({ patch: ambp(0, 1, 2, [OP.bind(2, 2, 65)]) }));
  r4.host.enqueue({ kind: 8 }); await tick();
  r4.timers.advance(310); await tick();
  eq(recsOf(r4, from).flat().filter((x) => x.kind === 2).length, 0, "rebinding TAP handler during 300ms window suppresses stale delayed TAP");

  // 7. UX polish: -webkit-tap-highlight-color transparent on mount + AM_PRES_NAV default slide transition (honoring explicit NONE=0)
  eq(r5.mount.style.webkitTapHighlightColor, "transparent", "mount disables WebKit blue tap-highlight box");
  r5.core.responses.push(() => ({
    patch: ambp(0, 2, 2, [
      OP.create(4, 0), OP.frame(4, 0, 0, 6400, 6400),
      OP.present([{ screen: 101, root: 4, pres: 1, title: "Chat" }]),
    ]),
  }));
  r5.host.enqueue({ kind: 8 }); await tick();
  eq(r5.host.rec.layers.length, 1, "AM_PRES_NAV layer presented");
  eq(r5.host.rec.layers[0].dataset.amTx, "slide", "AM_PRES_NAV defaults to smooth slide when PROP_NAV_TRANSITION is unset");
  eq(r5.host.rec.layers[0].className, "am-l am-in", "AM_PRES_NAV plays slide-in animation");
  r5.core.responses.push(() => ({
    patch: ambp(0, 3, 3, [
      OP.create(5, 0), OP.frame(5, 0, 0, 6400, 6400), OP.i32(5, 21, 0),
      OP.present([{ screen: 101, root: 4, pres: 1, title: "Chat" }, { screen: 102, root: 5, pres: 1, title: "Snap" }]),
    ]),
  }));
  r5.host.enqueue({ kind: 8 }); await tick();
  eq(r5.host.rec.layers[1].dataset.amTx, undefined, "explicit AM_PROP_NAV_TRANSITION=0 snaps cleanly");
  eq(r5.host.rec.layers[1].className, "am-l", "explicit NONE skips am-in animation");
});
test("static: combined seven core modules <= 24 KiB gzip (gzip -9 and -6)", () => {
  let t9 = 0, t6 = 0;
  for (const f of CORE) {
    // + FNAME header bytes so the figure matches `gzip -9 -c <file> | wc -c` exactly as the CLI reports it
    const b = readFileSync(path.join(WEB, f)), fn = f.length + 1, z9 = gzipSync(b, { level: 9 }).length + fn, z6 = gzipSync(b, { level: 6 }).length + fn;
    SIZES[f] = [b.length, z9, z6]; t9 += z9; t6 += z6;
  }
  SIZES.total = [Object.values(SIZES).reduce((a, v) => a + v[0], 0), t9, t6];
  ok(t9 <= 24576 && t6 <= 24576, `core gzip ${t9}/${t6} > 24576`);
  let shell = 0;
  for (const f of ["index.html", "manifest.webmanifest", "sw.js"]) shell += gzipSync(readFileSync(path.join(WEB, f)), { level: 6 }).length;
  SIZES.shell = [0, shell, shell]; ok(shell <= 5120, `shell glue ${shell} > 5 KiB`);
});

// ================================================================== runner
for (const [name, fn] of queue) {
  try { await fn(); pass++; results.push(["PASS", name]); } catch (e) {
    if (e instanceof SkipError) { skip++; results.push(["SKIP", name + ": " + e.message]); } else { fail++; results.push(["FAIL", name, e?.stack || String(e)]); }
  }
}
for (const [st, name, err] of results) { console.log(`[${st}] ${name}`); if (err) console.log("    " + err.split("\n").slice(0, 4).join("\n    ")); }
for (const [f, v] of Object.entries(SIZES)) console.log(`  size ${f}: raw ${v[0]} B, gzip-9 ${v[1]} B, gzip-6 ${v[2]} B`);
console.log(`golden vectors verified: ${golden}`);
console.log(`${pass} passed, ${fail} failed, ${skip} skipped`);
process.exit(fail ? 1 : 0);
