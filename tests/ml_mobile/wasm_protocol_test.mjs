// Wave 3 WebAssembly open-protocol, feature-detection, zero-growth E2E parity, and WASI RGB8 test
// driver (docs/ALIEN-ML-MOBILE-DESIGN.md, Sections 7.5, 7.6, 7.9 and 10.2).
// Usage: node|bun wasm_protocol_test.mjs LOADER_JS SIMD_WASM RELAXED_WASM WASI_WASM LLAMA_AMPK WANT_HASH VISION_AMPK EXTRAS_AMPK
import fs from 'node:fs';
import path from 'node:path';
import { createRequire } from 'node:module';

const require = createRequire(import.meta.url);
const [loaderPath, simdPath, relaxedPath, wasiPath, llamaPath, wantHash, visionPath, extrasPath] = process.argv.slice(2);
if (!loaderPath || !simdPath || !relaxedPath || !wasiPath || !llamaPath || !wantHash || !visionPath || !extrasPath) {
  console.error('usage: wasm_protocol_test.mjs LOADER SIMD RELAXED WASI LLAMA HASH VISION EXTRAS');
  process.exit(2);
}
const AmpkWasm = require(path.resolve(loaderPath));
const simdBytes = new Uint8Array(fs.readFileSync(simdPath));
const relaxedBytes = new Uint8Array(fs.readFileSync(relaxedPath));
const wasiBytes = new Uint8Array(fs.readFileSync(wasiPath));
const llamaBytes = new Uint8Array(fs.readFileSync(llamaPath));
const visionBytes = new Uint8Array(fs.readFileSync(visionPath));
const extrasBytes = new Uint8Array(fs.readFileSync(extrasPath));

function fail(msg) {
  console.error('[FAIL] wasm_protocol: ' + msg);
  process.exit(1);
}
function assert(cond, msg) {
  if (!cond) fail(msg);
}

function hashF32(f32) {
  const u32 = new Uint32Array(f32.buffer, f32.byteOffset, f32.length);
  let h = 14695981039346656037n;
  const P = 1099511628211n, M = (1n << 64n) - 1n;
  for (let i = 0; i < u32.length; i++) {
    h ^= BigInt(u32[i]);
    h = (h * P) & M;
  }
  return h.toString(16).padStart(16, '0');
}

async function expectCode(fn, wantCode, label) {
  try {
    await fn();
  } catch (e) {
    if (e && e.code === wantCode) return;
    fail(label + ': expected code ' + wantCode + ', got ' + (e ? e.code + ' ' + e.message : String(e)));
  }
  fail(label + ': unexpectedly succeeded');
}

function writeOptsRaw(rt, ceil, overrides) {
  const o = Object.assign({}, overrides || {});
  return rt._writeOpts(o, ceil);
}

function parseReqs(rt, rp) {
  const dv = rt._dv();
  const cnt = dv.getUint32(rp, true);
  const scnt = dv.getUint32(rp + 4, true);
  const reqs = [];
  for (let i = 0; i < cnt; i++) {
    const b = rp + 8 + i * 24;
    reqs.push({
      id: dv.getUint32(b, true),
      stage: dv.getUint32(b + 4, true),
      offset: Number(dv.getBigUint64(b + 8, true)),
      length: Number(dv.getBigUint64(b + 16, true)),
    });
  }
  return { cnt, scnt, reqs };
}

async function testFeatureAndDefaults() {
  // Wave M3 zero-import Wasm32 runtime gate: browser SIMD128 & Relaxed-SIMD modules must declare
  // strictly 0 imports, and WASI module must declare ONLY wasi_snapshot_preview1.{fd_filestat_get,fd_pread}.
  const simdImps = WebAssembly.Module.imports(new WebAssembly.Module(simdBytes));
  assert(simdImps.length === 0, 'simd128 browser runtime must have 0 imports, got ' + simdImps.length);
  const tier = AmpkWasm.detectWasmTier();
  assert(tier === 'relaxed' || tier === 'simd128', 'detectWasmTier failed: ' + tier);
  if (tier === 'relaxed') {
    const relImps = WebAssembly.Module.imports(new WebAssembly.Module(relaxedBytes));
    assert(relImps.length === 0, 'relaxed browser runtime must have 0 imports, got ' + relImps.length);
  }
  const wasiImps = WebAssembly.Module.imports(new WebAssembly.Module(wasiBytes))
    .map((x) => `${x.module}.${x.name}:${x.kind}`).sort();
  const wantWasi = [
    'wasi_snapshot_preview1.fd_filestat_get:function',
    'wasi_snapshot_preview1.fd_pread:function',
  ];
  assert(wasiImps.length === 2 && wasiImps[0] === wantWasi[0] && wasiImps[1] === wantWasi[1],
    'unexpected WASI imports: ' + wasiImps.join(', '));
  const GIB = 1024 * 1024 * 1024;
  assert(AmpkWasm.defaultCeilingBytes({ deviceMemory: 4 }) === 2 * GIB, 'deviceMemory=4 -> 2 GiB');
  assert(AmpkWasm.defaultCeilingBytes({ deviceMemory: 16 }) === 4 * GIB, 'deviceMemory=16 -> 4 GiB cap');
  assert(AmpkWasm.defaultCeilingBytes({}) === GIB, 'missing deviceMemory -> 1 GiB fallback');
  // Fractional (0, 1) memoryCeiling must fail closed with AMPK_ERR_ARG (1), never floor to 0.
  await expectCode(
    () => AmpkWasm.instantiate({ relaxed: relaxedBytes, simd128: simdBytes }, { memoryCeiling: 0.5 }),
    1,
    'memoryCeiling=0.5 -> ARG'
  );
  assert(AmpkWasm.defaultCeilingBytes(null) === GIB, 'null navigator -> 1 GiB fallback');
  const initExt = AmpkWasm.parseInitialMemoryBytes(simdBytes);
  assert(initExt >= 8 * 1024 * 1024, 'initial extent must include 8 MiB staging buffer: ' + initExt);
  await expectCode(() => AmpkWasm.instantiate({ simd128: simdBytes }, { memoryCeiling: initExt - 65536 }),
    3, 'pre-instantiation initial-extent ceiling check');
  await expectCode(() => AmpkWasm.instantiate({ simd128: simdBytes }, { memoryCeiling: 0 }),
    1, 'zero memoryCeiling before instantiation');
  await expectCode(() => AmpkWasm.instantiate({ simd128: simdBytes }, { memoryCeiling: -1 }),
    1, 'negative memoryCeiling before instantiation');
  await expectCode(() => AmpkWasm.instantiate({ simd128: simdBytes }, { memoryCeiling: Infinity }),
    1, 'Infinity memoryCeiling before instantiation');
  // Strict parseInitialMemoryBytes negatives: missing memory section, imported memory, multi-memory, memory64, bad leb
  await expectCode(() => AmpkWasm.parseInitialMemoryBytes(new Uint8Array([0,0x61,0x73,0x6d,1,0,0,0])),
    2, 'missing memory section rejected');
  await expectCode(() => AmpkWasm.parseInitialMemoryBytes(new Uint8Array([0,0x61,0x73,0x6d,1,0,0,0, 2,7,1,1,97,1,98,2,0,1])),
    4, 'imported memory rejected');
  await expectCode(() => AmpkWasm.parseInitialMemoryBytes(new Uint8Array([0,0x61,0x73,0x6d,1,0,0,0, 5,5,2,0,1,0,1])),
    4, 'multi-memory section rejected');
  await expectCode(() => AmpkWasm.parseInitialMemoryBytes(new Uint8Array([0,0x61,0x73,0x6d,1,0,0,0, 5,3,1,4,1])),
    4, 'memory64 flags rejected');
  // Retained instance ceiling enforcement: instantiate at exact initExt -> open() without options MUST fail MEMORY!
  const tightRt = await AmpkWasm.instantiate({ simd128: simdBytes }, { forceModule: 'simd128', memoryCeiling: initExt });
  await expectCode(() => tightRt.open(llamaBytes), 3, 'open() inherits tight instance ceiling');
  await expectCode(() => tightRt.open(llamaBytes, { memoryCeiling: initExt + 1024 * 1024 }),
    3, 'open() cannot raise ceiling above instance ceiling');
  await expectCode(() => tightRt.open(llamaBytes, { forceTier: 'a'.repeat(129) }),
    1, 'oversized forceTier rejected');
  await expectCode(() => tightRt.open({ size: llamaBytes.length, readAt: async (o, l) => llamaBytes.subarray(o, o + l) }),
    1, 'custom source missing finalSize() rejected');
  return tier;
}

async function testProtocolNegativesAndReuse(forceMod) {
  const CEIL = 256 * 1024 * 1024;
  const rt = await AmpkWasm.instantiate({ simd128: simdBytes, relaxed: relaxedBytes },
    { forceModule: forceMod, memoryCeiling: CEIL });
  const e = rt.e, ctl = rt._ctl, stage = rt._stage;
  const rp = ctl + 512, gp = ctl + 224, mp = ctl + 228, ep = ctl + 64;

  // 1. Missing ceiling (0) -> AMPK_ERR_ARG (1)
  rt._u8().set(llamaBytes.subarray(0, 1152), stage);
  let op = writeOptsRaw(rt, 0);
  assert(e.ampk_wasm_open_begin(stage, 1152, BigInt(llamaBytes.length), op, rp, gp, ep) === 1, 'zero ceiling -> ARG');

  // 2. Unsupported weights=MAP / backend=METAL_REQUIRED / bad force_tier -> AMPK_ERR_UNSUPPORTED (4);
  //    invalid metal_profile_policy > 1 -> AMPK_ERR_ARG (1); ampk_metal_active_profile == 0 (NONE).
  assert(e.ampk_metal_active_profile(0) === 0, 'ampk_metal_active_profile(NULL) == NONE');
  op = writeOptsRaw(rt, CEIL, { metalProfilePolicy: 2 });
  assert(e.ampk_wasm_open_begin(stage, 1152, BigInt(llamaBytes.length), op, rp, gp, ep) === 1, 'policy=2 begin -> ARG');
  assert(e.ampk_wasm_open_begin(stage, 1152, 0n, op, rp, gp, ep) === 1, 'policy=2 begin size=0 -> ARG (before size check)');
  assert(e.ampk_wasm_budget_prefix(stage, 1152, BigInt(llamaBytes.length), op, ctl + 128, ep) === 1, 'policy=2 budget -> ARG');
  assert(e.ampk_wasm_budget_prefix(stage, 0, 0n, op, ctl + 128, ep) === 1, 'policy=2 budget bad prefix/size -> ARG first');
  await expectCode(() => rt.budgetPrefix(llamaBytes.subarray(0, 1152), llamaBytes.length, { memoryCeiling: CEIL, metalProfilePolicy: 2 }),
    1, 'JS budgetPrefix policy=2 -> ARG');
  await expectCode(() => rt.open(llamaBytes, { memoryCeiling: CEIL, metalProfilePolicy: -1 }),
    1, 'JS open negative metalProfilePolicy -> ARG');
  assert(rt.budgetPrefix(llamaBytes.subarray(0, 1152), llamaBytes.length, { memoryCeiling: CEIL, metalProfilePolicy: 1 }).totalBytes > 0,
    'policy=STRICT_ONLY budget ok on wasm');
  op = writeOptsRaw(rt, CEIL);
  rt._dv().setUint32(op + 0, 1, true);
  assert(e.ampk_wasm_open_begin(stage, 1152, BigInt(llamaBytes.length), op, rp, gp, ep) === 4, 'weights=MAP -> UNSUPPORTED');
  op = writeOptsRaw(rt, CEIL, { backend: 3 });
  assert(e.ampk_wasm_open_begin(stage, 1152, BigInt(llamaBytes.length), op, rp, gp, ep) === 4, 'Metal required -> UNSUPPORTED');
  op = writeOptsRaw(rt, CEIL, { forceTier: 'nonexistent' });
  assert(e.ampk_wasm_open_begin(stage, 1152, BigInt(llamaBytes.length), op, rp, gp, ep) === 4, 'bad force_tier -> UNSUPPORTED');

  // 3. Valid begin -> reject concurrent second begin, reject WEIGHTS before struct, reject bad offset/len/req, reject stale gen after abort
  op = writeOptsRaw(rt, CEIL);
  assert(e.ampk_wasm_open_begin(stage, 1152, BigInt(llamaBytes.length), op, rp, gp, ep) === 0, 'begin #1 ok');
  const gen1 = rt._dv().getUint32(gp, true);
  const p1 = parseReqs(rt, rp);
  assert(p1.cnt > 0 && p1.scnt >= 3, 'valid read plan');
  assert(e.ampk_wasm_open_begin(stage, 1152, BigInt(llamaBytes.length), op, rp, gp, ep) === 1, 'second begin while pending -> ARG');
  const wReq = p1.reqs.find((q) => q.stage === 4);
  const sReq = p1.reqs.find((q) => q.stage === 1);
  assert(wReq && sReq, 'have WEIGHTS and STRUCT requests');
  assert(e.ampk_wasm_open_write(gen1, wReq.id, 0, Math.min(16, wReq.length), ep) === 1, 'WEIGHTS before struct -> ARG');
  assert(e.ampk_wasm_open_write(gen1, sReq.id, 1, 1, ep) === 1, 'out-of-order offset -> ARG');
  assert(e.ampk_wasm_open_write(gen1, sReq.id, 0, 0, ep) === 1, 'zero len -> ARG');
  assert(e.ampk_wasm_open_write(gen1, sReq.id, 0, sReq.length + 1, ep) === 1, 'len past end -> ARG');
  assert(e.ampk_wasm_open_write(gen1, sReq.id, 0, 8 * 1024 * 1024 + 1, ep) === 1, 'len > 8 MiB -> ARG');
  assert(e.ampk_wasm_open_write(gen1, 999, 0, 1, ep) === 1, 'bad request id -> ARG');
  assert(e.ampk_wasm_open_finish(gen1, BigInt(llamaBytes.length), mp, ep) === 2, 'finish before struct -> FORMAT');
  // Failed finish aborts gen1; stale write must fail closed
  assert(e.ampk_wasm_open_write(gen1, sReq.id, 0, 1, ep) === 1, 'stale gen after failed finish -> ARG');

  // 4. Abort + stale chunk during a NEW active generation + finish with missing WEIGHTS request
  rt._u8().set(llamaBytes.subarray(0, 1152), stage);
  assert(e.ampk_wasm_open_begin(stage, 1152, BigInt(llamaBytes.length), op, rp, gp, ep) === 0, 'begin #2 ok');
  const gen2 = rt._dv().getUint32(gp, true);
  assert(gen2 !== gen1, 'monotonic generation');
  e.ampk_wasm_open_abort(gen2);
  assert(e.ampk_wasm_open_write(gen2, sReq.id, 0, 1, ep) === 1, 'late chunk after abort -> ARG');
  // Start gen2b, send stale gen2 write during active gen2b, complete struct ONLY, then finish missing WEIGHTS -> FORMAT
  rt._u8().set(llamaBytes.subarray(0, 1152), stage);
  assert(e.ampk_wasm_open_begin(stage, 1152, BigInt(llamaBytes.length), op, rp, gp, ep) === 0, 'begin #2b ok');
  const gen2b = rt._dv().getUint32(gp, true);
  assert(e.ampk_wasm_open_write(gen2, sReq.id, 0, 1, ep) === 1, 'stale gen2 rejected during active gen2b');
  for (const q of p1.reqs) {
    if (q.stage !== 1) continue;
    rt._u8().set(llamaBytes.subarray(q.offset, q.offset + q.length), stage);
    assert(e.ampk_wasm_open_write(gen2b, q.id, 0, q.length, ep) === 0, 'gen2b struct write ok');
  }
  assert(e.ampk_wasm_open_finish(gen2b, BigInt(llamaBytes.length), mp, ep) === 2, 'finish missing bulk request -> FORMAT');

  // 5. Non-zero gap rejection
  const gReq = p1.reqs.find((q) => q.stage === 2);
  if (gReq) {
    rt._u8().set(llamaBytes.subarray(0, 1152), stage);
    assert(e.ampk_wasm_open_begin(stage, 1152, BigInt(llamaBytes.length), op, rp, gp, ep) === 0, 'begin #3 gap test');
    const gen3 = rt._dv().getUint32(gp, true);
    rt._u8().fill(0, stage, stage + gReq.length);
    rt._u8()[stage] = 0x7f;
    assert(e.ampk_wasm_open_write(gen3, gReq.id, 0, gReq.length, ep) === 2, 'non-zero gap -> FORMAT');
    assert(e.ampk_wasm_open_write(gen3, sReq.id, 0, 1, ep) === 1, 'write after gap failure -> ARG');
  }

  // 6. Corrupted structural section fails BEFORE Stage 2 bulk growth (memory.size must not expand to bulk)
  const memBeforeBad = rt.memoryBytes();
  const badBytes = llamaBytes.slice();
  badBytes[sReq.offset] ^= 0xff;
  await expectCode(() => rt.open(badBytes, { memoryCeiling: CEIL }), 2, 'corrupted structural section -> FORMAT');
  assert(rt.memoryBytes() === memBeforeBad, 'rejected structure must not grow memory to bulk stage');

  // 7. Truncated and extended final_length at open_finish -> AMPK_ERR_FORMAT (2)
  const truncSrc = {
    size: llamaBytes.length,
    readAt: async (o, l) => llamaBytes.subarray(o, o + l),
    finalSize: async () => llamaBytes.length - 1,
  };
  await expectCode(() => rt.open(truncSrc, { memoryCeiling: CEIL }), 2, 'truncated final_length -> FORMAT');
  const extSrc = {
    size: llamaBytes.length,
    readAt: async (o, l) => llamaBytes.subarray(o, o + l),
    finalSize: async () => llamaBytes.length + 1,
  };
  await expectCode(() => rt.open(extSrc, { memoryCeiling: CEIL }), 2, 'extended final_length -> FORMAT');

  // 8. Valid open + budget reporting (incl. reconciled owned==total and vision default maxInput=2048 12 MiB) + zero-growth inference
  const budBefore = rt.budgetPrefix(llamaBytes.subarray(0, 1152), llamaBytes.length, { memoryCeiling: CEIL });
  assert(budBefore.wasmInitialExtent === rt.initialExtent(), 'budget reports initialExtent');
  assert(budBefore.totalBytes === budBefore.ownedBytes && budBefore.totalBytes === budBefore.wasmInitialExtent + budBefore.slabBytes,
    'budget totalBytes == ownedBytes == initialExtent + slabBytes');
  const vBudDef = rt.budgetPrefix(visionBytes.subarray(0, 1152), visionBytes.length, { memoryCeiling: CEIL });
  assert(vBudDef.slabBytes >= 3 * 2048 * 2048, 'vision default max_input=2048 reserves >= 12 MiB ingress');
  await rt.open(llamaBytes, { memoryCeiling: CEIL });
  assert(rt.metalActiveProfile() === 0, 'open wasm model ampk_metal_active_profile == NONE');
  await expectCode(() => rt.open(llamaBytes, { memoryCeiling: CEIL }), 1, 'open while already open -> ARG');

  const memAfterOpen = rt.memoryBytes();
  const ids = rt.tokenize("hello hi 1234'S jeho<|eot_id|>", true);
  assert(ids.length > 0, 'tokenize produced tokens');
  rt.prefill(ids);
  const hash1 = hashF32(rt.logits());
  assert(hash1 === wantHash, forceMod + ' prefill logit hash ' + hash1 + ' != ' + wantHash);
  const t0 = rt.decode({ temperature: 0 });
  const t1 = rt.decode({ temperature: 0 });
  assert(rt.tokenBytes(t0).length >= 0, 'tokenBytes ok');
  rt.reset(0);
  rt.prefill(ids);
  assert(hashF32(rt.logits()) === wantHash, forceMod + ' reset(0) parity');
  assert(rt.decode({ temperature: 0 }) === t0 && rt.decode({ temperature: 0 }) === t1, forceMod + ' reset decode parity');
  assert(rt.memoryBytes() === memAfterOpen, forceMod + ' zero memory.grow during inference');
  // Text-only modules lack the speech exports: the loader reports UNSUPPORTED (4), never a TypeError.
  await expectCode(() => rt.audioEncode(new Float32Array(16)), 4, forceMod + ' audioEncode on text-only module -> UNSUPPORTED');
  await expectCode(() => rt.vadStep(new Float32Array(512)), 4, forceMod + ' vadStep on text-only module -> UNSUPPORTED');
  await expectCode(() => rt.vadReset(), 4, forceMod + ' vadReset on text-only module -> UNSUPPORTED');
  rt.close();

  // 9. Retained high-water reuse + lower-ceiling refusal (Section 7.9)
  const retained = rt.retainedBytes();
  assert(retained === memAfterOpen, 'retained high-water matches memoryBytes');
  await expectCode(() => rt.open(llamaBytes, { memoryCeiling: retained - 65536 }),
    3, 'reopen inside larger retained range under lower ceiling -> MEMORY');
  await rt.open(llamaBytes, { memoryCeiling: retained });
  assert(rt.memoryBytes() === retained, 'reopen reuses retained memory with 0 new memory.grow');
  rt.close();

  // 10. Optional unknown section package (extras.ampk) opens cleanly (unknown optional section counted & discarded)
  await rt.open(extrasBytes, { memoryCeiling: CEIL });
  rt.close();
  return { tier: rt.tier, hash: hash1, mem: retained, dec: [t0, t1] };
}

async function testWasiOpenAndRgb8() {
  // Minimal WASI preview1 host shim supporting real fd_filestat_get/fd_pread/fd_read + fault injection.
  const fds = new Map();
  let memory = null;
  const wasiImports = {
    wasi_snapshot_preview1: {
      fd_filestat_get: (fd, bufPtr) => {
        const ent = fds.get(fd);
        if (!ent) return 8; // EBADF
        const dv = new DataView(memory.buffer);
        new Uint8Array(memory.buffer, bufPtr, 64).fill(0);
        dv.setUint8(bufPtr + 16, ent.filetype !== undefined ? ent.filetype : 4);
        const sz = (ent.statSeq && ent.statCalls < ent.statSeq.length) ? ent.statSeq[ent.statCalls++] : ent.statSize;
        dv.setBigUint64(bufPtr + 32, BigInt(sz), true);
        return 0;
      },
      fd_pread: (fd, iovsPtr, iovsLen, offset, nreadPtr) => {
        const ent = fds.get(fd);
        if (!ent) return 8;
        const dv = new DataView(memory.buffer);
        let total = 0;
        let off = Number(offset);
        for (let i = 0; i < iovsLen; i++) {
          const bp = dv.getUint32(iovsPtr + i * 8, true);
          let bl = dv.getUint32(iovsPtr + i * 8 + 4, true);
          if (ent.maxChunk && bl > ent.maxChunk) bl = ent.maxChunk;
          const avail = Math.max(0, Math.min(bl, ent.data.length - off));
          if (avail > 0) new Uint8Array(memory.buffer, bp, avail).set(ent.data.subarray(off, off + avail));
          off += avail;
          total += avail;
        }
        dv.setUint32(nreadPtr, total, true);
        return 0;
      },
    },
  };
  const rt = await AmpkWasm.instantiate({ simd128: wasiBytes },
    { forceModule: 'simd128', memoryCeiling: 256 * 1024 * 1024, imports: wasiImports });
  memory = rt.e.memory;
  const e = rt.e, ctl = rt._ctl, ep = ctl + 64, mp = ctl + 228;

  // A0. Changing file size between provisional & final WASI filestat -> AMPK_ERR_FORMAT (2)
  fds.set(2, { data: llamaBytes, statSize: llamaBytes.length, statSeq: [llamaBytes.length, llamaBytes.length + 1], statCalls: 0 });
  const op = writeOptsRaw(rt, 256 * 1024 * 1024);
  assert(e.ampk_wasi_open_fd(2, op, mp, ep) === 2, 'WASI changing final filestat -> FORMAT');

  // A. Open real Llama package through shipped ampk_wasi_open_fd with forced short-reads (maxChunk=4096) and verify bit-exact logit hash!
  fds.set(3, { data: llamaBytes, statSize: llamaBytes.length, maxChunk: 4096 });
  assert(e.ampk_wasi_open_fd(3, op, mp, ep) === 0, 'ampk_wasi_open_fd(llama, short-reads) ok');
  rt._m = rt._dv().getUint32(mp, true);
  const memBefore = rt.memoryBytes();
  const ids = rt.tokenize("hello hi 1234'S jeho<|eot_id|>", true);
  rt.prefill(ids);
  const whash = hashF32(rt.logits());
  assert(whash === wantHash, 'WASI open_fd logit hash ' + whash + ' != ' + wantHash);
  assert(rt.memoryBytes() === memBefore, 'WASI zero growth during inference');
  rt.close();

  // B. Open vision package (max_input=16 -> 768 B ingress) and verify Section 7.6 RGB8 ingress checks!
  fds.set(4, { data: visionBytes, statSize: visionBytes.length, pos: 0 });
  const vop = writeOptsRaw(rt, 256 * 1024 * 1024, { maxInput: 16 });
  assert(e.ampk_wasi_open_fd(4, vop, mp, ep) === 0, 'ampk_wasi_open_fd(vision, maxInput=16) ok');
  const vm = rt._dv().getUint32(mp, true);
  const capPtr = ctl + 256, wPtr = ctl + 260, hPtr = ctl + 264;
  const ingPtr = e.ampk_wasm_image_ingress(capPtr);
  const ingCap = rt._dv().getUint32(capPtr, true);
  assert(ingPtr > 0 && ingCap === 3 * 16 * 16, 'vision ingress buffer cap == 768, got ' + ingCap);

  const mkRgb = (magic, w, h, payloadBytes) => {
    const out = new Uint8Array(16 + payloadBytes.length);
    for (let i = 0; i < 8; i++) out[i] = magic.charCodeAt(i);
    const dv = new DataView(out.buffer);
    dv.setUint32(8, w, true);
    dv.setUint32(12, h, true);
    out.set(payloadBytes, 16);
    return out;
  };
  const resetCanary = () => {
    rt._u8().fill(0x5a, ingPtr, ingPtr + ingCap);
    rt._u8().fill(0xa5, ingPtr - 16, ingPtr);
  };
  const checkUntouched = (lbl) => {
    const u = rt._u8();
    for (let i = 0; i < ingCap; i++) if (u[ingPtr + i] !== 0x5a) fail(lbl + ': ingress touched at ' + i);
    for (let i = 0; i < 16; i++) if (u[ingPtr - 16 + i] !== 0xa5) fail(lbl + ': pre-guard corrupted');
  };

  // B1. Bad magic -> FORMAT, ingress untouched
  resetCanary();
  const badMagic = mkRgb('BADMAGIC', 4, 3, new Uint8Array(36));
  fds.set(5, { data: badMagic, statSize: badMagic.length, pos: 0 });
  assert(e.ampk_wasi_load_image_rgb8(5, vm, wPtr, hPtr, ep) === 2, 'bad magic -> FORMAT');
  checkUntouched('bad magic');

  // B2. Oversized width (17 > max_input=16) -> FORMAT, ingress untouched
  resetCanary();
  const overW = mkRgb('AMPKRGB8', 17, 1, new Uint8Array(51));
  fds.set(6, { data: overW, statSize: overW.length, pos: 0 });
  assert(e.ampk_wasi_load_image_rgb8(6, vm, wPtr, hPtr, ep) === 2, 'oversized width -> FORMAT');
  checkUntouched('oversized width');

  // B3. Size mismatch (header 4x3=36 B but file has 20 B payload) -> FORMAT, ingress untouched
  resetCanary();
  const shortHdr = mkRgb('AMPKRGB8', 4, 3, new Uint8Array(20));
  fds.set(7, { data: shortHdr, statSize: shortHdr.length, pos: 0 });
  assert(e.ampk_wasi_load_image_rgb8(7, vm, wPtr, hPtr, ep) === 2, 'short payload vs stat -> FORMAT');
  checkUntouched('short payload');

  // B0. Foreign/stale model pointer rejected with AMPK_ERR_ARG (1)
  resetCanary();
  const foreignImg = mkRgb('AMPKRGB8', 4, 3, new Uint8Array(36));
  fds.set(10, { data: foreignImg, statSize: foreignImg.length });
  assert(e.ampk_wasi_load_image_rgb8(10, vm + 64, wPtr, hPtr, ep) === 1, 'foreign model ptr -> ARG');
  checkUntouched('foreign model ptr');

  // B4. File truncated AFTER fd_filestat_get -> FORMAT, partial bytes zeroed, guard bytes intact!
  resetCanary();
  const truncMid = mkRgb('AMPKRGB8', 4, 3, new Uint8Array(10).fill(0x33));
  fds.set(8, { data: truncMid, statSize: 52, maxChunk: 7 });
  assert(e.ampk_wasi_load_image_rgb8(8, vm, wPtr, hPtr, ep) === 2, 'truncated after stat -> FORMAT');
  for (let i = 0; i < 16; i++) assert(rt._u8()[ingPtr - 16 + i] === 0xa5, 'pre-guard intact after mid-truncation');
  for (let i = 0; i < 36; i++) assert(rt._u8()[ingPtr + i] === 0, 'partial payload zeroed after mid-truncation');
  for (let i = 36; i < ingCap; i++) assert(rt._u8()[ingPtr + i] === 0x5a, 'tail untouched after mid-truncation');

  // B5. Valid 4x3 RGB8 image with short reads (maxChunk=7) -> AMPK_OK, exact 36 bytes landed, guard bytes intact!
  resetCanary();
  const goodPay = new Uint8Array(36);
  for (let i = 0; i < 36; i++) goodPay[i] = (i * 7 + 3) & 0xff;
  const goodImg = mkRgb('AMPKRGB8', 4, 3, goodPay);
  fds.set(9, { data: goodImg, statSize: goodImg.length, maxChunk: 7 });
  assert(e.ampk_wasi_load_image_rgb8(9, vm, wPtr, hPtr, ep) === 0, 'valid RGB8 load ok');
  assert(rt._dv().getInt32(wPtr, true) === 4 && rt._dv().getInt32(hPtr, true) === 3, 'valid RGB8 dims 4x3');
  for (let i = 0; i < 36; i++) assert(rt._u8()[ingPtr + i] === goodPay[i], 'valid RGB8 byte ' + i);
  for (let i = 0; i < 16; i++) assert(rt._u8()[ingPtr - 16 + i] === 0xa5, 'pre-guard intact after valid load');
  for (let i = 36; i < ingCap; i++) assert(rt._u8()[ingPtr + i] === 0x5a, 'post-tail intact after valid load');
  e.ampk_close(vm);
  return whash;
}

function testLoaderInputAndPtrGuards() {
  const mem = new WebAssembly.Memory({ initial: 2 });
  const mock = new AmpkWasm.AmpkInstance({
    exports: {
      memory: mem,
      ampk_wasm_ctl_buf: () => 0,
      ampk_wasm_stage: () => 4096,
      ampk_logits: (_m, vp) => { new DataView(mem.buffer).setUint32(vp, 4, true); return -2147483648; },
      ampk_token_bytes: (_m, id, pp, lp) => {
        const dv = new DataView(mem.buffer);
        dv.setUint32(pp, mem.buffer.byteLength - 2, true);
        dv.setUint32(lp, 8, true);
        return id === 0 ? 0 : 1;
      },
      ampk_prefill: () => 0,
      ampk_append: () => 0,
      ampk_sample: () => 0,
      ampk_reset: () => 0,
    },
  }, 'wasm_simd128', 1 << 30);
  const mustCode = (fn, want, lbl) => {
    try { fn(); } catch (e) { assert(e && e.code === want, lbl + ' expected code ' + want + ', got ' + (e && e.code)); return; }
    fail(lbl + ' did not throw');
  };
  mustCode(() => mock.logits(), 2, 'logits >=2GiB / OOB ptr rejected with FORMAT');
  mustCode(() => mock.tokenBytes(NaN), 1, 'tokenBytes(NaN) rejected');
  mustCode(() => mock.tokenBytes(4294967296), 1, 'tokenBytes(2^32) rejected');
  mustCode(() => mock.tokenBytes(-1), 1, 'tokenBytes(-1) rejected');
  mustCode(() => mock.tokenBytes(1.5), 1, 'tokenBytes(1.5) rejected');
  mustCode(() => mock.tokenBytes(0), 2, 'tokenBytes OOB slice rejected with FORMAT');
  mustCode(() => mock.prefill([NaN]), 1, 'prefill([NaN]) rejected');
  mustCode(() => mock.append(1.5), 1, 'append(1.5) rejected');
  mustCode(() => mock.budgetPrefix(new Uint8Array(1152), NaN), 1, 'budgetPrefix(NaN) rejected');
  mustCode(() => mock.budgetPrefix(new Uint8Array(1152), -1), 1, 'budgetPrefix(-1) rejected');
  mustCode(() => mock.sample({ seed: -1 }), 1, 'sample(seed:-1) rejected');
  mustCode(() => mock.reset(-1), 1, 'reset(-1) rejected');
}

(async () => {
  testLoaderInputAndPtrGuards();
  const detected = await testFeatureAndDefaults();
  const rSimd = await testProtocolNegativesAndReuse('simd128');
  let relMsg = 'skipped (engine lacks relaxed SIMD)';
  if (detected === 'relaxed') {
    const rRel = await testProtocolNegativesAndReuse('relaxed');
    assert(rRel.hash === rSimd.hash && rRel.dec[0] === rSimd.dec[0] && rRel.dec[1] === rSimd.dec[1],
      'relaxed != simd128 E2E mismatch');
    relMsg = 'hash=' + rRel.hash + ' dec=' + rRel.dec.join(',');
  } else {
    console.log('[SKIP] wasm_protocol relaxed: engine lacks WebAssembly relaxed SIMD');
  }
  const whash = await testWasiOpenAndRgb8();
  console.log('[PASS] wasm_protocol: detected=' + detected + ' simd128(hash=' + rSimd.hash + ' dec=' +
    rSimd.dec.join(',') + ') relaxed(' + relMsg + ') wasi(hash=' + whash + ' + RGB8 ingress guards) 0-grow');
})();
