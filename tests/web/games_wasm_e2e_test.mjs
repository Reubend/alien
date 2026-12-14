// tests/web/games_wasm_e2e_test.mjs -- End-to-end Wasm32 + Host Shell verification for AlienGames.
import assert from 'node:assert/strict';
import fs from 'node:fs';
import zlib from 'node:zlib';
import path from 'node:path';
import {
  AlienGameHost,
  AG_ABI_VERSION,
  AG_ERR_BUF_TOO_SMALL,
  AG_ERR_CORRUPT,
  AG_MAX_RECOVERIES,
  encodeAgin,
  validateAgdl,
} from '../../ext/game/web/alien_game_host.mjs';

const ROOT = path.resolve(import.meta.dirname, '..', '..');
const WASM_PATH = path.join(ROOT, 'build', 'games', 'saucer_breaker.wasm');
const HOST_PATH = path.join(ROOT, 'ext', 'game', 'web', 'alien_game_host.mjs');

async function main() {
  assert.ok(fs.existsSync(WASM_PATH), `Missing ${WASM_PATH}; run build-games-site.aln first`);
  const wasmBytes = new Uint8Array(fs.readFileSync(WASM_PATH));
  const wasmGz = zlib.gzipSync(wasmBytes, { level: 9 }).byteLength;
  const hostGz = zlib.gzipSync(fs.readFileSync(HOST_PATH), { level: 9 }).byteLength;
  assert.ok(hostGz <= 12288, `Host shell gzip-9 exceeded 12 KiB budget: ${hostGz} B`);

  // 1. Verify zero imports and all 12 canonical ag_* exports
  const mod = await WebAssembly.compile(wasmBytes);
  assert.equal(WebAssembly.Module.imports(mod).length, 0, 'Wasm module must have zero imports');
  const expNames = new Set(WebAssembly.Module.exports(mod).map((e) => e.name));
  for (const req of [
    'memory', 'ag_abi_version', 'ag_game_id', 'ag_schema_hash', 'ag_param_contract',
    'ag_fixed_dt_us', 'ag_last_needed', 'ag_init', 'ag_telemetry',
    'ag_step', 'ag_render', 'ag_snapshot', 'ag_restore',
  ]) {
    assert.ok(expNames.has(req), `Missing export: ${req}`);
  }

  // 2. Boot host A and host B with identical seed & verify bit-exact 300-tick determinism
  const hostA = new AlienGameHost({ seed: 20261209, vw: 360, vh: 640, replayEnabled: true });
  const hostB = new AlienGameHost({ seed: 20261209, vw: 360, vh: 640 });
  const fA0 = await hostA.boot(wasmBytes, 'sb-e2e-v1');
  const fB0 = await hostB.boot(wasmBytes, 'sb-e2e-v1');
  assert.equal(hostA.gameId, 'saucer_breaker');
  assert.equal(hostA.ex.ag_abi_version(), AG_ABI_VERSION);
  assert.equal(hostA.schemaHash.byteLength, 32);
  assert.equal(hostA.fixedDtUs, 16667);
  assert.equal(hostA.lifecycleState, 'running');
  assert.ok(hostA.checkpoint && hostA.checkpoint.bytes.byteLength === 1200);
  assert.deepEqual(fA0.bytes, fB0.bytes, 'Boot frame must be bit-identical');

  // Launch orb on tick 1, then run 300 deterministic ticks with steering
  const tStart = performance.now();
  for (let i = 0; i < 300; i++) {
    const inp = encodeAgin({
      keysDown: i === 0 ? 4 : (i % 40 < 20 ? 2 : 1),
      keysPressed: i === 0 ? 4 : 0,
      ptrX: 180 + Math.sin(i * 0.1) * 90,
      ptrY: 560,
      ptrFlags: i % 3 === 0 ? 1 : 0,
      vw: 360,
      vh: 640,
      dprQ16: 131072,
    });
    const fa = await hostA.stepAndRender(inp, 16667);
    const fb = await hostB.stepAndRender(inp, 16667);
    assert.ok(fa && fb, `Frame failed at tick ${i}`);
    assert.ok(validateAgdl(fa.bytes), `Invalid AGDL at tick ${i}`);
    if (i === 299) {
      assert.deepEqual(fa.bytes, fb.bytes, 'Tick 300 AGDL must be bit-identical across instances');
    }
  }
  const avgStepUs = ((performance.now() - tStart) * 1000) / 600;
  assert.equal(hostA.lastTick, 300);
  assert.ok(hostA.checkpoint.tick >= 240, `Expected wrap-safe 60-tick checkpoint >= 240, got ${hostA.checkpoint.tick}`);
  assert.equal(hostA.replayRecords.length, 300);

  // 3. Test -6 buffer-too-small + non-consuming ag_last_needed() resize contract
  const tiny = hostA.slabs.alloc('tiny', 16);
  const rcSmall = hostA.ex.ag_render(tiny.ptr, 16);
  assert.equal(rcSmall, AG_ERR_BUF_TOO_SMALL, 'ag_render into 16 B slab must return -6');
  const needed1 = hostA.ex.ag_last_needed();
  const needed2 = hostA.ex.ag_last_needed();
  assert.ok(needed1 > 16, `ag_last_needed must report required bytes > 16, got ${needed1}`);
  assert.equal(needed1, needed2, 'ag_last_needed must be non-consuming');
  hostA.slabs.free('tiny');

  // 4. Test live AGOV v1 parameter mutation + AGST v1 snapshot/restore + fail-closed corruption
  assert.equal(hostA.setParam(0, 460.0), true);
  const fTuned = await hostA.stepAndRender(encodeAgin({ vw: 360, vh: 640 }), 16667);
  assert.equal(fTuned.mutatorGen, 1);
  const snapTuned = hostA.snapshot();
  assert.equal(snapTuned.byteLength, 1728, 'Snapshot with active AGOV must be 1728 B');

  const badSnap = new Uint8Array(snapTuned);
  badSnap[badSnap.byteLength - 1] ^= 0xff;
  assert.equal(hostA.restore(badSnap), AG_ERR_CORRUPT, 'Corrupted AGST CRC32 must return -7');
  assert.equal(hostA.restore(snapTuned), 0, 'Valid AGST snapshot must restore cleanly');

  // 5. Test Fresh-Instance Recovery & bounded AG_MAX_RECOVERIES cap -> halted
  const recFrame = await hostA.recoverFromFault('synthetic-fault-1');
  assert.ok(recFrame, 'Fresh-Instance Recovery must restore from latest verified checkpoint');
  assert.equal(hostA.lifecycleState, 'running');
  assert.equal(hostA.totalRecoveries, 1);

  let fatalHit = false;
  hostA.onFatal = () => { fatalHit = true; };
  for (let k = 0; k < AG_MAX_RECOVERIES; k++) {
    await hostA.recoverFromFault(`synthetic-burst-${k}`);
  }
  assert.equal(hostA.lifecycleState, 'halted', 'Exceeding AG_MAX_RECOVERIES must transition to halted');
  assert.equal(fatalHit, true);

  // 6. Destroy cleans up SlabRegistry and wasmCache refCounts
  hostA.destroy();
  hostB.destroy();
  assert.equal(hostA.wasmCache.size, 0, 'wasmCache must release all entries on destroy');

  console.log(
    `[PASS] games_wasm_e2e: 12 exports, 0 imports, 300-tick bit-exact determinism (${avgStepUs.toFixed(1)} us/frame), ` +
    `-6 resize, AGOV+AGST round-trip, recovery cap, wasm=${wasmBytes.byteLength}B (${wasmGz}B gz9), host=${hostGz}B gz9`
  );
}

main().catch((err) => {
  console.error('[FAIL] games_wasm_e2e:', err);
  process.exit(1);
});
