// tests/web/desktop_fs_sync_e2e.mjs -- Node v24 Wasm32 Desktop AlienFS Persistence E2E Suite
// Verifies:
//   - Zero-import alien_os_desktop.wasm ABI (0 imports, exact 18 exports with pinned signatures, 1 memory
//     128..4096 pages) and a 64 MiB peak linear-memory ceiling across a 1 MiB seed/persist + 64 KiB put
//   - Security fences: rejected afs_* clock rewinds never move kernel time, watchdog gaps lock + fence,
//     supplied now_ms validated on every host_fs_* op, strict afs_* schemas, FS handle k_read ERR_PERM,
//     JS delivery fence (deliverAppFs) and pagehide persist_uncertain latch
//   - Kernel-derived security-fence OPFS double write surviving loss of the newest slot, fail-stop writer
//     queue after an injected save failure, trusted-gesture-gated recovery, export-before-discard, Web Lock
//     ERR_BUSY, IDB onabort, exact-UUID CAS, conflicting sidecars, legacy oversize and partial deletion
//   - Live fs_mode persistence reload with monotonic fs_boot_id, awaiting_restore & mounted_pending_persist gates
//   - Authenticated app-endpoint afs_* ops (put/query/windowed-read/rename/tag/delete/snapshot/rollback/inspect_caps),
//     k_read_id refusal of FS handles, resize-safe single-use slice probe, dom=11 confinement, Space 3 non-bricking
//   - Live boot-local slot revocation & durable irreversible Space epoch revocation (confirm_token verified)
//   - Simulated mid-write OPFS A/B torn-slot recovery, double-corrupt fail-closed, degraded CRC-valid slot fallback +
//     repairDegradedSlot, write-ahead intent crash recovery + confirmIntentRecovery, persist_uncertain receipt failure,
//     replay-only quarantine fs_boot_id=0 sentinel, and strict IDB writeGen CAS!

import assert from 'node:assert/strict';
import fs from 'node:fs';
import path from 'node:path';
import http from 'node:http';
import { createRequire } from 'node:module';
import { execFileSync } from 'node:child_process';
import crypto from 'node:crypto';
import { fileURLToPath } from 'node:url';
import { WasmDesktopKernel, DesktopHostShim, mountRecoveryControls } from '../../examples/alien_os/desktop/web/desktop_host.mjs';
import { DesktopFsBridge, selectPinnedDesktopBackend } from '../../examples/alien_os/desktop/web/desktop_fs_bridge.mjs';
import { AlienFsSyncBridge, mapWasmSentinel, SYNC_ATTACK_KINDS } from '../../examples/alien_os/desktop/web/desktop_fs_sync_bridge.mjs';
import { mountFsLabPanel } from '../../examples/alien_os/desktop/web/desktop_fs_lab_ui.mjs';
import { OpfsPersistBackend, IdbPersistBackend, MemoryPersistBackend, crc32c } from '../../examples/alien_os/web_fs_persist.mjs';

// Test-only trusted-gesture capability (production uses the default `ev instanceof Event && ev.isTrusted` check).
const TRUSTED = Object.freeze({ testTrustedGesture: true });
const mkBridge = (k, be, extra = {}) => new DesktopFsBridge(k, { backend: be, requireWebLock: false, gestureCheck: (ev) => ev === TRUSTED, ...extra });

const ARGS = process.argv.slice(2);
const WASM_PATH = ARGS.find((a) => !a.startsWith('--'));
const REQUIRE_BROWSER = ARGS.includes('--require-browser') || process.env.ALIEN_REQUIRE_BROWSER === '1';
const BROWSER_ONLY = ARGS.includes('--browser-only');
const REPO_ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..', '..');
assert.ok(BROWSER_ONLY || (WASM_PATH && fs.existsSync(WASM_PATH)), `missing wasm path arg: ${WASM_PATH}`);
const WASM_BYTES = BROWSER_ONLY ? new Uint8Array(0) : new Uint8Array(fs.readFileSync(WASM_PATH));

const EXPECTED_EXPORTS = [
  'memory:memory',
  'os_k_boot:function', 'os_k_exec:function', 'os_k_read:function',
  'alien_wasm_alloc:function', 'alien_wasm_free:function', 'alien_wasm_reset:function',
  'alien_abi_version:function', 'alien_last_error:function', 'alien_wasm_gc_stress:function',
  'alien_wasm_gc_stress_count:function', 'alien_out_ptr:function', 'alien_out_len:function',
  'alien_out_reset:function', 'alien_exit_code:function', 'alien_lib_init:function',
  'alien_lib_thread_detach:function', 'alien_lib_shutdown:function',
].sort();

// Mock OPFS with a real durability model: write() lands in the volatile view, flush() publishes it to the durable view,
// crash() discards every unflushed byte, and failFlush(pred) injects a flush failure (simulated power loss) for matching files.
function makeMockOpfsStorage() {
  const files = new Map();
  const durable = new Map();
  const locks = new Set();
  let flushFail = null;
  const rootDir = {
    async getFileHandle(name, { create = false } = {}) {
      if (!files.has(name)) {
        if (!create) {
          const e = new Error(`ENOENT: ${name}`);
          e.name = 'NotFoundError';
          throw e;
        }
        files.set(name, new Uint8Array(0));
      }
      return {
        async createSyncAccessHandle() {
          if (locks.has(name)) {
            const e = new Error(`ERR_BUSY: ${name}`);
            e.name = 'NoModificationAllowedError';
            throw e;
          }
          locks.add(name);
          let closed = false;
          return {
            async getSize() { return files.get(name).byteLength; },
            async read(buf, { at = 0 } = {}) {
              const cur = files.get(name);
              const take = Math.min(buf.byteLength, Math.max(0, cur.byteLength - at));
              buf.set(cur.subarray(at, at + take), 0);
              return take;
            },
            async truncate(n) {
              const cur = files.get(name);
              const next = new Uint8Array(n);
              next.set(cur.subarray(0, Math.min(n, cur.byteLength)));
              files.set(name, next);
            },
            async write(buf, { at = 0 } = {}) {
              const cur = files.get(name);
              const end = at + buf.byteLength;
              const next = new Uint8Array(Math.max(cur.byteLength, end));
              next.set(cur);
              next.set(buf, at);
              files.set(name, next);
              return buf.byteLength;
            },
            async flush() {
              if (flushFail && flushFail(name)) { flushFail = null; throw new Error(`ERR_IO: injected flush failure on ${name}`); }
              durable.set(name, files.get(name).slice());
            },
            async close() { if (!closed) { closed = true; locks.delete(name); } },
          };
        },
      };
    },
    async removeEntry(name) { files.delete(name); durable.delete(name); },
  };
  const crash = () => { files.clear(); for (const [n, b] of durable) files.set(n, b.slice()); locks.clear(); };
  // Tests that corrupt media write through both views (an at-rest corruption, not an unflushed write).
  const setFile = (n, b) => { files.set(n, b); durable.set(n, b.slice()); };
  return { files, durable, locks, crash, setFile, failFlush: (p) => { flushFail = p; }, storage: { async getDirectory() { return rootDir; }, async persist() { return true; } } };
}

function makeMockIdb(opts = {}) {
  const stores = new Map();
  return {
    stores,
    indexedDB: {
      open(dbName) {
        const req = { result: null, error: null, onupgradeneeded: null, onsuccess: null, onerror: null, onblocked: null };
        queueMicrotask(() => {
          if (!stores.has(dbName)) stores.set(dbName, new Map());
          const dbMap = stores.get(dbName);
          const db = {
            objectStoreNames: { contains: (n) => dbMap.has(n) },
            createObjectStore: (n) => { if (!dbMap.has(n)) dbMap.set(n, new Map()); },
            transaction: ([storeName], mode) => {
              const tx = { oncomplete: null, onerror: null, onabort: null, error: null, _aborted: false };
              const map = dbMap.get(storeName) || new Map();
              const pending = [];
              tx.abort = () => { tx._aborted = true; queueMicrotask(() => tx.onabort && tx.onabort()); };
              tx.objectStore = () => ({
                get(k) {
                  const r = { result: map.get(k), onsuccess: null, onerror: null };
                  queueMicrotask(() => {
                    if (tx._aborted) return;
                    if (r.onsuccess) r.onsuccess();
                    if (mode === 'readonly') queueMicrotask(() => !tx._aborted && tx.oncomplete && tx.oncomplete());
                  });
                  return r;
                },
                put(v, k) {
                  const r = { onsuccess: null, onerror: null };
                  if (opts.abortPut) { tx.error = new Error('ERR_IO: IDB tx abort'); tx.abort(); return r; }
                  pending.push(() => map.set(k, v));
                  queueMicrotask(() => {
                    if (tx._aborted) return;
                    for (const fn of pending.splice(0)) fn();
                    if (r.onsuccess) r.onsuccess();
                    if (tx.oncomplete) tx.oncomplete();
                  });
                  return r;
                },
                delete(k) {
                  queueMicrotask(() => { if (!tx._aborted) { map.delete(k); if (tx.oncomplete) tx.oncomplete(); } });
                },
              });
              return tx;
            },
            close() {},
          };
          req.result = db;
          if (req.onupgradeneeded) req.onupgradeneeded();
          if (req.onsuccess) req.onsuccess();
        });
        return req;
      },
    },
  };
}

async function bootLiveKernel(nowMs = 1000) {
  const k = await WasmDesktopKernel.fromBytes(WASM_BYTES);
  const shim = new DesktopHostShim(k, { framedRo: false, fsMode: 'live' });
  // Deterministic logical host clock (never wall time): shim-originated ops advance 1 ms past the kernel clock.
  shim._nextHostNowMs = (minMs) => (shim._lastHostNowMs = Math.max(Number.isSafeInteger(minMs) ? minMs : 0, Math.max(shim._lastHostNowMs, kNow(k)) + 1));
  const boot = shim.bootDesktop(512, 300, nowMs);
  assert.equal(boot.ok, true);
  assert.equal(boot.fs_mode, 'live');
  assert.equal(boot.mount_phase, 'awaiting_restore');
  k.bindAppPort('files', { ep: 'alien-files', inc: 1, dom: 'alien-files', gen: 1 });
  k.bindAppPort('inspector', { ep: 'sec-inspector', inc: 1, dom: 'sec-inspector', gen: 1 });
  return { k, shim };
}

// The authoritative kernel clock (host_status.now_ms) and a now_ms strictly after it.
const kNow = (k) => { const s = k.execHostCtrl({ op: 'host_status' }); return Math.max(s && Number.isSafeInteger(s.now_ms) ? s.now_ms : 0, k._lastNowMs); };
const nowAfter = (k, d = 10) => kNow(k) + d;

function unlockLive(shim, nowMs = 1200) {
  const u = shim.unlockWithFixture('alien-demo-unlock', nowMs);
  assert.equal(u.lock_state, 1, 'live unlock must reach SESSION-UNLOCKED (1)');
}

const EXPECTED_SIGS = {
  os_k_boot: '(i64,i64,i32,i64,i32,i64)->(i64)', os_k_exec: '(i32,i64)->(i64)', os_k_read: '(i64,i32,i64)->(i64)',
  alien_wasm_alloc: '(i32)->(i32)', alien_wasm_free: '(i32,i32)->()', alien_wasm_reset: '()->()', alien_abi_version: '()->(i32)',
  alien_last_error: '()->(i32)', alien_wasm_gc_stress: '(i32)->()', alien_wasm_gc_stress_count: '()->(i64)', alien_out_ptr: '()->(i32)',
  alien_out_len: '()->(i32)', alien_out_reset: '()->()', alien_exit_code: '()->(i32)', alien_lib_init: '()->(i32)',
  alien_lib_thread_detach: '()->(i32)', alien_lib_shutdown: '()->(i32)',
};

// Minimal Wasm binary reader returning { imports, memories, sigs } (type/import/function/memory/export sections).
function readWasmAbi(b) {
  let p = 8;
  const leb = () => { let r = 0, sh = 0, x; do { x = b[p++]; r += (x & 0x7f) * 2 ** sh; sh += 7; } while (x & 0x80); return r; };
  const vt = { 0x7f: 'i32', 0x7e: 'i64', 0x7d: 'f32', 0x7c: 'f64' };
  const types = [], funcs = [], memories = [], sigs = {};
  let imports = 0;
  while (p < b.length) {
    const id = b[p++], size = leb(), end = p + size;
    if (id === 1) {
      for (let n = leb(), i = 0; i < n; i++) {
        p++;
        const ps = []; for (let np = leb(), j = 0; j < np; j++) ps.push(vt[b[p++]]);
        const rs = []; for (let nr = leb(), j = 0; j < nr; j++) rs.push(vt[b[p++]]);
        types.push(`(${ps.join(',')})->(${rs.join(',')})`);
      }
    } else if (id === 2) imports = leb();
    else if (id === 3) { for (let n = leb(), i = 0; i < n; i++) funcs.push(leb()); }
    else if (id === 5) { for (let n = leb(), i = 0; i < n; i++) { const fl = b[p++]; const min = leb(); memories.push({ min, max: (fl & 1) ? leb() : null }); } }
    else if (id === 7) {
      for (let n = leb(), i = 0; i < n; i++) {
        const l = leb(); const nm = Buffer.from(b.subarray(p, p + l)).toString(); p += l;
        const kind = b[p++]; const idx = leb();
        if (kind === 0) sigs[nm] = types[funcs[idx - imports]];
      }
    }
    p = end;
  }
  return { imports, memories, sigs };
}

async function testAbiAllowlist() {
  const mod = await WebAssembly.compile(WASM_BYTES);
  assert.equal(WebAssembly.Module.imports(mod).length, 0, 'desktop kernel must have 0 Wasm imports');
  const gotExports = WebAssembly.Module.exports(mod).map((e) => `${e.name}:${e.kind}`).sort();
  assert.deepEqual(gotExports, EXPECTED_EXPORTS, 'exact 18-export ABI allowlist mismatch');
  const abi = readWasmAbi(WASM_BYTES);
  assert.equal(abi.imports, 0);
  assert.deepEqual(abi.sigs, EXPECTED_SIGS, 'exported function signatures drifted');
  assert.deepEqual(abi.memories, [{ min: 128, max: 4096 }], 'exactly one defined memory with 128..4096 pages');
  assert.ok(WASM_BYTES.byteLength <= 1800000, 'raw kernel bytes ceiling');
  console.log(`[PASS] Node E2E 1: Wasm ABI (0 imports, 18 exports + pinned signatures, memory 128..4096 pages, ${WASM_BYTES.byteLength} B raw)`);
}

async function testPersistenceReloadAndOps() {
  const mock = makeMockOpfsStorage();
  const be1 = new OpfsPersistBackend('desktop.img', mock.storage, { desktopMeta: true });
  const { k: k1, shim: s1 } = await bootLiveKernel(1000);

  // Unlock & afs_* must fail closed while awaiting_restore!
  const earlyUnlock = k1.execHostCtrl({ op: 'host_unlock', passphrase: 'alien-demo-unlock', now_ms: 1050 });
  assert.equal(earlyUnlock.ok, null);
  assert.equal(earlyUnlock.code, 'ERR_STATE');
  assert.equal(k1.execHostCtrl({ op: 'host_register_oneshot', dom: 6, gen: 1, slot: 77, space_id: 1, obj_id: 7, sink: 16 }).code, 'ERR_STATE');

  const br1 = mkBridge(k1, be1);
  const stRest = await br1.restoreOrSeedPersist(1100);
  assert.equal(stRest.mount_phase, 'writable', 'restoreOrSeedPersist must promote kernel to writable after durable save');
  const bid1 = stRest.fs_boot_id;
  assert.ok(bid1 >= 1);

  unlockLive(s1, 1200);

  // Query seeded Space 1 photos via authenticated execAppFs:
  let reqF = 1;
  const q0 = k1.execAppFs('files', reqF++, 'afs_query', { space_id: 1, tag: 'fav' }, { nowMs: 1210 });
  assert.equal(q0.body.ok, true);
  assert.equal(q0.body.total_matched, 1);
  assert.equal(q0.body.rows[0].label, 'beach.png');
  const beachId = q0.body.rows[0].obj_id;

  // Unauthenticated afs_* without host_token must fail ERR_PERM!
  const unauth = k1.execJson({ ep: 'alien-files', inc: 1, dom: 'alien-files', gen: 1, req_id: 99, body: JSON.stringify({ op: 'afs_query', args: { space_id: 1 } }) });
  assert.equal(unauth.code, 'ERR_PERM');

  // dom=11 sec-inspector can inspect_caps & telemetry, NEVER read/put/delete!
  const inspOk = k1.execAppFs('inspector', 1, 'afs_inspect_caps', { cap_offset: 0, cap_limit: 64 }, { nowMs: 1215 });
  assert.equal(inspOk.body.ok, true);
  assert.equal(inspOk.body.spaces.length, 3);
  const inspDeny = k1.execAppFs('inspector', 2, 'afs_read', { space_id: 1, obj_id: beachId }, { nowMs: 1216 });
  assert.equal(inspDeny.body.ok, false);
  assert.equal(inspDeny.body.code, 'ERR_RIGHTS');

  // Windowed afs_read on CLS-SENSITIVE Space 1 photo + Space 3 app_state write AFTER HWM=3!
  const rd0 = k1.execAppFs('files', reqF++, 'afs_read', { space_id: 1, obj_id: beachId, offset: 0, max_bytes: 9 }, { nowMs: 1220 });
  assert.equal(rd0.body.ok, true);
  assert.equal(rd0.body.len, 9);
  assert.equal(rd0.body.eof, false);
  assert.equal(Buffer.from(rd0.body.payload_hex, 'hex').toString('utf8'), 'AOSPHOTO1');

  const sp3Put = await br1.runMutatingOp(() =>
    k1.execHostCtrl({ op: 'host_fs_app_state_put', label: 'layout.json', payload_hex: Buffer.from('{"grid":2}').toString('hex'), now_ms: 1230 })
  );
  assert.equal(sp3Put.ok, true, 'Space 3 (dom=2) write must succeed even after dom=3 reads CLS-SENSITIVE Space 1');

  // Snapshot -> put + rename + delete -> rollback -> put durable file:
  const snapRes = await br1.runMutatingOp(() => k1.execAppFs('files', reqF++, 'afs_snapshot', { space_id: 1, name: 'snap-v1' }, { nowMs: 1240 }).body);
  assert.equal(snapRes.ok, true);
  const putRes = await br1.runMutatingOp(() =>
    k1.execAppFs('files', reqF++, 'afs_put', {
      space_id: 1, type_bit: 32, req_cls: 3, req_sinks: 7, label: 'alps.png', tags: ['photo', 'winter'],
      payload_hex: Buffer.from('AOSPHOTO1:alps_payload').toString('hex'),
    }, { nowMs: 1250 }).body
  );
  assert.equal(putRes.ok, true);
  const renRes = await br1.runMutatingOp(() =>
    k1.execAppFs('files', reqF++, 'afs_rename', { space_id: 1, obj_id: putRes.obj_id, new_label: 'alps_renamed.png' }, { nowMs: 1260 }).body
  );
  assert.equal(renRes.ok, true);
  assert.notEqual(renRes.obj_id, putRes.obj_id);

  // Roll back to snap-v1 -> alps_renamed.png disappears, then put final persisted photo 'persisted_ok.png':
  const rbRes = await br1.runMutatingOp(() =>
    k1.execAppFs('files', reqF++, 'afs_rollback', { space_id: 1, snap_id: snapRes.snap_id }, { nowMs: 1270 }).body
  );
  assert.equal(rbRes.ok, true);
  const putFinal = await br1.runMutatingOp(() =>
    k1.execAppFs('files', reqF++, 'afs_put', {
      space_id: 1, type_bit: 32, req_cls: 3, req_sinks: 7, label: 'persisted_ok.png', tags: ['photo', 'keep'],
      payload_hex: Buffer.from('AOSPHOTO1:persisted_bytes').toString('hex'),
    }, { nowMs: 1280 }).body
  );
  assert.equal(putFinal.ok, true);

  // Test non-monotonic now_ms rejection:
  assert.equal(k1.execHostCtrl({ op: 'host_fs_compact', now_ms: 900 }).code, 'ERR_ARG');

  await br1.close();

  // Cold reload into brand-new Wasm Instance 2:
  const be2 = new OpfsPersistBackend('desktop.img', mock.storage, { desktopMeta: true });
  const { k: k2, shim: s2 } = await bootLiveKernel(2000);
  const br2 = mkBridge(k2, be2);
  const st2 = await br2.restoreOrSeedPersist(2100);
  assert.equal(st2.mount_phase, 'writable');
  assert.equal(st2.cold_reloaded, true);
  assert.ok(st2.fs_boot_id > bid1, `fs_boot_id must advance monotonically (${st2.fs_boot_id} > ${bid1})`);
  unlockLive(s2, 2200);

  const q2 = k2.execAppFs('files', 1, 'afs_query', { space_id: 1, tag: 'keep' }, { nowMs: 2210 });
  assert.equal(q2.body.ok, true);
  assert.equal(q2.body.total_matched, 1);
  assert.equal(q2.body.rows[0].label, 'persisted_ok.png');

  // Verify live Space 1 epoch revocation (with confirm_token) survives reload!
  const cb = k2.execHostCtrl({ op: 'host_fs_confirm_begin', action: 'revoke_space', space_id: 1, now_ms: 2220 });
  assert.equal(cb.ok, true);
  const badRev = k2.execHostCtrl({ op: 'host_fs_revoke_space', space_id: 1, confirm_token: 'deadbeef', now_ms: 2221 });
  assert.equal(badRev.code, 'ERR_RIGHTS');
  const revSp = await br2.runMutatingOp(() =>
    k2.execHostCtrl({ op: 'host_fs_revoke_space', space_id: 1, confirm_token: cb.confirm_token, now_ms: 2225 })
  );
  assert.equal(revSp.ok, true);
  assert.equal(revSp.op_revoked, true);
  assert.equal(revSp.obj_epoch, 2);
  // Immediately after revocation, Space 1 query fails closed!
  const qAfter = k2.execAppFs('files', 2, 'afs_query', { space_id: 1 }, { nowMs: 2230 });
  assert.equal(qAfter.body.ok, false);
  await br2.close();

  // Reload Instance 3: Space 1 revocation MUST survive durably with 0 Space 1 work slots!
  const be3 = new OpfsPersistBackend('desktop.img', mock.storage, { desktopMeta: true });
  const { k: k3, shim: s3 } = await bootLiveKernel(3000);
  const br3 = mkBridge(k3, be3);
  const st3 = await br3.restoreOrSeedPersist(3100);
  assert.ok(st3.fs_boot_id > st2.fs_boot_id);
  unlockLive(s3, 3200);
  const insp3 = k3.execAppFs('inspector', 1, 'afs_inspect_caps', { cap_offset: 0, cap_limit: 64 }, { nowMs: 3210 });
  assert.equal(insp3.body.spaces[0].op_revoked, true);
  assert.equal(insp3.body.spaces[0].obj_epoch, 2);
  await br3.close();
  console.log(`[PASS] Node E2E 2: Wasm32 reload, snapshot/rollback, confirm_token Space revocation (boot ${bid1}->${st2.fs_boot_id}->${st3.fs_boot_id})`);
}

async function testOpfsTornSlotIntentAndQuarantine() {
  const mock = makeMockOpfsStorage();
  const be1 = new OpfsPersistBackend('crash.img', mock.storage, { desktopMeta: true });
  const { k: k1, shim: s1 } = await bootLiveKernel(1000);
  const br1 = mkBridge(k1, be1);
  await br1.restoreOrSeedPersist(1100);
  unlockLive(s1, 1200);

  // V1 commit -> slot .b, V2 commit -> slot .a:
  await br1.runMutatingOp(() => k1.execAppFs('files', 1, 'afs_put', {
    space_id: 1, type_bit: 32, req_cls: 3, req_sinks: 7, label: 'v1_safe.png', tags: ['v1'],
    payload_hex: Buffer.from('V1').toString('hex'),
  }, { nowMs: 1210 }).body);
  await br1.runMutatingOp(() => k1.execAppFs('files', 2, 'afs_put', {
    space_id: 1, type_bit: 32, req_cls: 3, req_sinks: 7, label: 'v2_torn.png', tags: ['v2'],
    payload_hex: Buffer.from('V2').toString('hex'),
  }, { nowMs: 1220 }).body);
  const activeSlot = be1.getState().activeSlot;
  await br1.close();

  // 1. Corrupt active slot -> fresh reload MUST recover older intact slot with v1_safe.png and WITHOUT v2_torn.png!
  const activeKey = `crash.img.${activeSlot}`;
  const savedActive = mock.files.get(activeKey).slice();
  const flipped = savedActive.slice();
  flipped[64] ^= 0xff;
  mock.setFile(activeKey, flipped);

  const be2 = new OpfsPersistBackend('crash.img', mock.storage, { desktopMeta: true });
  const { k: k2, shim: s2 } = await bootLiveKernel(2000);
  const br2 = mkBridge(k2, be2);
  const st2 = await br2.restoreOrSeedPersist(2100);
  assert.equal(st2.mount_phase, 'writable');
  unlockLive(s2, 2200);
  const qv1 = k2.execAppFs('files', 1, 'afs_query', { space_id: 1, tag: 'v1' }, { nowMs: 2210 });
  const qv2 = k2.execAppFs('files', 2, 'afs_query', { space_id: 1, tag: 'v2' }, { nowMs: 2215 });
  assert.equal(qv1.body.total_matched, 1, 'torn-slot recovery must keep v1_safe.png');
  assert.equal(qv2.body.total_matched, 0, 'torn-slot recovery must drop torn v2_torn.png');

  // 2. Write-ahead intent crash recovery (crashAfterIntent: true):
  await assert.rejects(() => br2.runMutatingOp(() => {}, { crashAfterIntent: true }), /simulated crash after beginWriteIntent/);
  await br2.close();

  const be3 = new OpfsPersistBackend('crash.img', mock.storage, { desktopMeta: true });
  const { k: k3, shim: s3 } = await bootLiveKernel(3000);
  const br3 = mkBridge(k3, be3);
  const st3 = await br3.restoreOrSeedPersist(3100);
  assert.equal(st3.mount_phase, 'degraded_ro', 'surviving intentActive must open read-only degraded_ro');
  assert.equal(br3.recoveryReason, 'intent');
  unlockLive(s3, 3200);
  const roPut = k3.execAppFs('files', 1, 'afs_put', {
    space_id: 1, type_bit: 32, req_cls: 3, req_sinks: 7, label: 'blocked.png', tags: [], payload_hex: '00',
  }, { nowMs: 3210 });
  assert.equal(roPut.body.code, 'ERR_RO', 'degraded_ro must refuse writes with ERR_RO');
  await assert.rejects(() => br3.confirmIntentRecovery(), /ERR_RIGHTS/, 'recovery without a gesture must fail');
  await assert.rejects(() => br3.confirmIntentRecovery({ isTrusted: true }), /ERR_RIGHTS/, 'forged plain-object gesture must fail');
  const conf = await br3.confirmIntentRecovery(TRUSTED);
  assert.equal(conf.ok, true);
  await br3.close();

  // 3. Replay-only quarantine on surviving quarantined marker (fs_boot_id == 0 sentinel!):
  const beQ = new OpfsPersistBackend('crash.img', mock.storage, { desktopMeta: true });
  const lcQ = await beQ.loadCandidates();
  await beQ.markQuarantined({ expectedWriteGen: lcQ.meta.writeGen, storeUuid: lcQ.meta.storeUuid, bootId: lcQ.meta.highestBootId });
  await beQ.close();

  const be4 = new OpfsPersistBackend('crash.img', mock.storage, { desktopMeta: true });
  const { k: k4 } = await bootLiveKernel(4000);
  const br4 = mkBridge(k4, be4);
  const st4 = await br4.restoreOrSeedPersist(4100);
  assert.equal(st4.mount_phase, 'quarantined_ro');
  assert.equal(st4.quarantined, true);
  assert.equal(st4.fs_boot_id, 0, 'replay-only quarantine MUST report fs_boot_id=0 sentinel');
  const tel4 = k4.execHostCtrl({ op: 'host_fs_telemetry' });
  assert.equal(tel4.fs_boot_id, 0);
  assert.equal(tel4.session_prog_bytes, 0);
  assert.equal(tel4.session_erase_count, 0);
  await br4.close();

  // 4. Double-corrupt OPFS -> fail closed ERR_CORRUPT without overwriting!
  mock.setFile('crash.img.a', new Uint8Array(128));
  mock.setFile('crash.img.b', new Uint8Array(128));
  const be5 = new OpfsPersistBackend('crash.img', mock.storage, { desktopMeta: true });
  const { k: k5 } = await bootLiveKernel(5000);
  const br5 = mkBridge(k5, be5);
  await assert.rejects(() => br5.restoreOrSeedPersist(5100), /ERR_CORRUPT/);
  await br5.close();

  // 5. Strict IDB CAS + persist_uncertain receipt failure:
  const midb = makeMockIdb();
  const idb1 = new IdbPersistBackend({ dbName: 'tdb', storeName: 'imgs', key: 'k', indexedDB: midb.indexedDB, desktopMeta: true });
  const { k: k6, shim: s6 } = await bootLiveKernel(6000);
  const br6 = mkBridge(k6, idb1);
  await br6.restoreOrSeedPersist(6100);
  unlockLive(s6, 6200);
  await assert.rejects(() => idb1.save(new Uint8Array(16), 99, { expectedWriteGen: 0, storeUuid: br6.storeUuid, clearIntent: true }), /ERR_CAS/);
  // The mutation must commit (dirty) and reach the receipt call before the injected receipt failure is expected (no clock flake).
  let unc = null;
  await assert.rejects(() => br6.runMutatingOp(() => (unc = k6.execAppFs('files', 1, 'afs_put', {
    space_id: 1, type_bit: 32, req_cls: 3, req_sinks: 7, label: 'uncertain.png', tags: [], payload_hex: '4142',
  }, { nowMs: nowAfter(k6) }).body), { failReceipt: true }), /host_fs_mark_persisted failed/);
  assert.equal(unc && unc.ok, true, `mutation must commit before the receipt failure (${unc && unc.code})`);
  assert.equal(k6.execHostCtrl({ op: 'host_fs_status' }).mount_phase, 'persist_uncertain');
  await br6.close();
  await testDegradedSlotAndFenceCrash();

  console.log('[PASS] Node E2E 3: OPFS A/B torn-slot, write-ahead intent, replay-only quarantine (fs_boot_id=0), double-corrupt & IDB CAS/persist_uncertain');
}


// E2E 3 (cont.): CRC-valid newest slot that fails mount -> degraded_ro fallback with cross-slot highestBootId, pinned repair,
// a crash between the two security-fence writes, and power loss between the image flush and the .meta flush.
async function testDegradedSlotAndFenceCrash() {
  const mock = makeMockOpfsStorage();
  const { k: k1, shim: s1 } = await bootLiveKernel(1000);
  const br1 = mkBridge(k1, new OpfsPersistBackend('deg.img', mock.storage, { desktopMeta: true }));
  await br1.restoreOrSeedPersist(1100);
  unlockLive(s1, 1200);
  await br1.runMutatingOp(() => k1.execAppFs('files', 1, 'afs_put', { space_id: 2, type_bit: 32, req_cls: 3, req_sinks: 7, label: 'keep.md', tags: ['deg'],
    payload_hex: '4b' }, { nowMs: nowAfter(k1) }).body);
  const newest = br1.backend.getState().activeSlot;
  await br1.close();
  // Rewrite the newest slot as a CRC-valid frame (same gen, higher boot id) whose image cannot mount.
  const raw = mock.files.get(`deg.img.${newest}`), dvr = new DataView(raw.buffer, raw.byteOffset, raw.byteLength);
  const plen = dvr.getUint32(24, true), bogusBoot = Number(dvr.getBigUint64(16, true)) + 5000;
  const fr = new Uint8Array(raw.byteLength); fr.set(raw.subarray(0, 28)); const dvf = new DataView(fr.buffer);
  dvf.setBigUint64(16, BigInt(bogusBoot), true); dvf.setUint32(28 + plen, crc32c(fr, 0, 28 + plen), true);
  mock.setFile(`deg.img.${newest}`, fr);
  const { k: k2, shim: s2 } = await bootLiveKernel(2000);
  const br2 = mkBridge(k2, new OpfsPersistBackend('deg.img', mock.storage, { desktopMeta: true }));
  const st2 = await br2.restoreOrSeedPersist(2100);
  assert.equal(st2.mount_phase, 'degraded_ro', 'CRC-valid unmountable newest slot must fall back to degraded_ro');
  assert.equal(br2.recoveryReason, 'degraded_slot');
  assert.ok(st2.fs_boot_id > bogusBoot, `degraded mount must exceed the cross-slot highestBootId (${st2.fs_boot_id} > ${bogusBoot})`);
  unlockLive(s2, nowAfter(k2, 100));
  assert.equal(k2.execAppFs('files', 1, 'afs_put', { space_id: 2, type_bit: 32, req_cls: 3, req_sinks: 7, label: 'x.md', tags: [], payload_hex: '41' },
    { nowMs: nowAfter(k2) }).body.code, 'ERR_RO');
  const rep2 = await br2.repairDegradedSlot(TRUSTED);
  assert.equal(rep2.ok, true);
  await br2.close();
  const { k: k3, shim: s3 } = await bootLiveKernel(3000);
  const br3 = mkBridge(k3, new OpfsPersistBackend('deg.img', mock.storage, { desktopMeta: true }));
  const st3 = await br3.restoreOrSeedPersist(3100);
  assert.equal(st3.mount_phase, 'writable', 'repaired store reopens writable');
  assert.ok(st3.fs_boot_id > st2.fs_boot_id);
  unlockLive(s3, nowAfter(k3, 100));
  assert.equal(k3.execAppFs('files', 1, 'afs_query', { space_id: 2, tag: 'deg' }, { nowMs: nowAfter(k3) }).body.total_matched, 0, 'repair republishes the older intact slot, never the unmountable newest image');
  // Crash between the two security-fence OPFS writes: the revocation is never acknowledged and the store reopens read-only.
  const cb = k3.execHostCtrl({ op: 'host_fs_confirm_begin', action: 'revoke_space', space_id: 1, now_ms: nowAfter(k3) });
  await assert.rejects(() => br3.runMutatingOp(() => k3.execHostCtrl({ op: 'host_fs_revoke_space', space_id: 1, confirm_token: cb.confirm_token, now_ms: nowAfter(k3) }),
    { crashAfterFirstFenceWrite: true }), /simulated crash between fence writes/);
  await br3.close();
  const { k: k4, shim: s4 } = await bootLiveKernel(4000);
  const br4 = mkBridge(k4, new OpfsPersistBackend('deg.img', mock.storage, { desktopMeta: true }));
  const st4 = await br4.restoreOrSeedPersist(4100);
  assert.equal(st4.mount_phase, 'degraded_ro');
  assert.equal(br4.recoveryReason, 'intent', 'interrupted fence double write leaves intentActive (read-only recovery)');
  unlockLive(s4, nowAfter(k4, 100));
  assert.equal(k4.execAppFs('inspector', 1, 'afs_inspect_caps', { cap_offset: 0, cap_limit: 8 }, { nowMs: nowAfter(k4) }).body.spaces[0].op_revoked, true,
    'the first fenced write already carries the revocation');
  await br4.close();
  // Power loss between the image flush and the .meta flush: the new image is durable but intent stays armed on disk.
  const m2 = makeMockOpfsStorage();
  const { k: k5, shim: s5 } = await bootLiveKernel(5000);
  const br5 = mkBridge(k5, new OpfsPersistBackend('pl.img', m2.storage, { desktopMeta: true }));
  await br5.restoreOrSeedPersist(5100);
  unlockLive(s5, nowAfter(k5, 100));
  // Meta write #1 arms the intent; #2 is the image save's sidecar update (flushed only after the image slot): fail that flush.
  const be5 = br5.backend, origWrite = be5._writeMetaSlot.bind(be5);
  let metaWrites = 0;
  be5._writeMetaSlot = async (...a) => { metaWrites += 1; if (metaWrites === 2) m2.failFlush((n) => n.startsWith('pl.img.meta.')); return origWrite(...a); };
  await assert.rejects(() => br5.runMutatingOp(() => k5.execAppFs('files', 1, 'afs_put', { space_id: 2, type_bit: 32, req_cls: 3, req_sinks: 7, label: 'pl.md',
    tags: ['pl'], payload_hex: '50' }, { nowMs: nowAfter(k5) }).body), /injected flush failure/);
  await br5.close();
  m2.crash();
  const lc = await new OpfsPersistBackend('pl.img', m2.storage, { desktopMeta: true }).loadCandidates();
  assert.equal(lc.status, 'ok');
  assert.equal(lc.meta.intentActive, true, 'power loss before the .meta flush must leave intentActive=true on durable media');
  console.log('[PASS] Node E2E 3b: CRC-valid degraded slot fallback (cross-slot highestBootId) + pinned repair, fence-write crash, image/.meta power loss');
}

// E2E 4: Kernel clock/watchdog/schema/handle fences and the JS delivery fence.
async function testKernelFences() {
  const mock = makeMockOpfsStorage();
  const { k, shim } = await bootLiveKernel(1000);
  const br = mkBridge(k, new OpfsPersistBackend('fence.img', mock.storage, { desktopMeta: true }));
  await br.restoreOrSeedPersist(1100);
  unlockLive(shim, 1200);
  let rq = 1;
  assert.equal(k.execHostCtrl({ op: 'host_tick', now_ms: 1800, wall_ms: 1800 }).ok, true);
  // Rejected rewind must not move kernel time: a later host op at an even earlier clock still fails.
  const rew = k.execAppFs('files', rq++, 'afs_query', { space_id: 1 }, { nowMs: 1500 });
  assert.equal(rew.body.code, 'ERR_ARG', 'rewound afs_* now_ms must be rejected');
  assert.equal(k.execHostCtrl({ op: 'host_fs_confirm_begin', action: 'revoke_slot', space_id: 1, target_slot: 1, now_ms: 1501 }).code, 'ERR_ARG',
    'rejected rewind must not have rewound the kernel clock');
  assert.equal(k.execHostCtrl({ op: 'host_fs_status', now_ms: 1700 }).code, 'ERR_ARG', 'host_fs_status validates supplied now_ms');
  assert.equal(k.execHostCtrl({ op: 'host_fs_export_meta', purpose: 'normal', now_ms: 'x' }).code, 'ERR_ARG', 'non-integer now_ms rejected');
  // Strict schemas: malformed types never default.
  assert.equal(k.execAppFs('files', rq++, 'afs_tag', { space_id: 1, obj_id: 1, tags: 'photo' }, { nowMs: 1810 }).body.code, 'ERR_ARG');
  assert.equal(k.execAppFs('files', rq++, 'afs_put', { space_id: 1, label: 'x.png', payload_hex: 5 }, { nowMs: 1811 }).body.code, 'ERR_ARG');
  assert.equal(k.execAppFs('files', rq++, 'afs_query', { space_id: 1, limit: 100 }, { nowMs: 1812 }).body.code, 'ERR_ARG');
  assert.equal(k.execAppFs('files', rq++, 'afs_read', { space_id: '1', obj_id: 1 }, { nowMs: 1813 }).body.code, 'ERR_ARG');
  // FS response handles are unreadable through the generic app k_read path.
  const hid = k.execRawHandle({ ep: 'alien-files', inc: 1, dom: 'alien-files', gen: 1, req_id: rq++, host_token: undefined,
    body: JSON.stringify({ op: 'afs_query', args: { space_id: 1 } }) });
  assert.ok(hid > 0);
  assert.equal(k.execJson({ ep: 'alien-files', inc: 1, dom: 'alien-files', gen: 1, req_id: rq++, k_read_id: hid }).code, 'ERR_PERM');
  // Required schema fields and object-shaped args (Sol M3 / Neon L3).
  assert.equal(k.execAppFs('files', rq++, 'afs_put', { space_id: 1, label: 'y.png', payload_hex: '41' }, { nowMs: 1814 }).body.code, 'ERR_ARG', 'afs_put without type/class/sinks');
  assert.equal(k.execAppFs('files', rq++, 'afs_put', { label: 'y.png', payload_hex: '41', type_bit: 32, req_cls: 3, req_sinks: 7 }, { nowMs: 1815 }).body.code, 'ERR_ARG', 'afs_put without space_id');
  assert.equal(k.execAppFs('files', rq++, 'afs_read', { space_id: 1 }, { nowMs: 1816 }).body.code, 'ERR_ARG', 'afs_read without obj_id');
  assert.equal(k.execAppFs('files', rq++, 'afs_query', [1], { nowMs: 1817 }).body.code, 'ERR_ARG', 'non-object args rejected, never reinterpreted');
  // Destination binding uses an irreversible monotonic generation: rebinding back to the original tuple NEVER re-admits old replies (Sol H1).
  const r0 = k.execAppFs('files', rq++, 'afs_query', { space_id: 1, tag: 'fav' }, { nowMs: 1817 });
  assert.equal(r0.body.ok, true);
  k.bindAppPort('files', { ep: 'alien-files', inc: 1, dom: 'alien-files', gen: 2 });
  assert.equal(k.deliverAppFs(r0), null, 'reply must not be delivered to a re-bound destination');
  k.bindAppPort('files', { ep: 'alien-files', inc: 1, dom: 'alien-files', gen: 1 });
  assert.equal(k.deliverAppFs(r0), null, 'rebinding back to original tuple must STILL reject stale reply (irreversible bindGen)');
  // Unread kernel handles re-authorize at read time: a tag change makes an afs_read handle ERR_STALE, resize-safe and sticky.
  const beach = k.execAppFs('files', rq++, 'afs_query', { space_id: 1, tag: 'fav' }, { nowMs: 1818 }).body.rows[0].obj_id;
  const dr = k.execAppFs('files', rq++, 'afs_read', { space_id: 1, obj_id: beach, offset: 0, max_bytes: 4 }, { nowMs: 1819, deferRead: true });
  await br.runMutatingOp(() => k.execAppFs('files', rq++, 'afs_tag', { space_id: 1, obj_id: beach, tags: ['photo'] }, { nowMs: 1820 }).body);
  const tiny = k.e.alien_wasm_alloc(4);
  assert.ok(Number(k.e.os_k_read(BigInt(dr.rid), tiny, 4n)) < -4, 'undersized read of a fenced handle reports the needed size');
  k.e.alien_wasm_free(tiny, 4);
  assert.equal(k.readHandleJson(dr.rid).code, 'ERR_STALE', 'fenced handle stays readable as a sticky ERR_STALE after an undersized read');
  assert.throws(() => k.readHandleJson(dr.rid), /kernel read returned -2/, 'a consumed fenced handle cannot be replayed');
  // Live ui_object_tile / net_flow_export prechecks + ACTUAL committed tile job pinning, completion, retirement, and resident-byte restoration (Neon M4).
  const fw = shim.launchApp('alien-files');
  assert.equal(fw.ok, true, `launchApp failed: ${fw.code}`);
  const tile = (oid, sl) => k.execJson({ ep: 'alien-files', inc: 1, dom: 'alien-files', gen: 1, req_id: rq++, body: JSON.stringify({ op: 'ui_object_tile', args: [fw.surface_handle, [8, 8, 64, 64], oid, sl] }) });
  const tj1 = tile(beach, 1);
  assert.equal(tj1.status, 'OK', 'live Space 1 work slot + object admits tile job 1');
  const stJ1 = k.execHostCtrl({ op: 'host_status' });
  const jid1 = stJ1.tile_job_ids[0];
  assert.ok(jid1 > 0, 'committed tile job 1 has a positive job_id');
  assert.equal(stJ1.tile_resident_3, 16384, 'committed tile job 1 charges 64*64*4 resident bytes');
  const tj2 = tile(beach, 1);
  assert.equal(tj2.status, 'OK', 'live Space 1 work slot + object admits tile job 2');
  const stJ2 = k.execHostCtrl({ op: 'host_status' });
  const jid2 = stJ2.tile_job_ids.find((id) => id !== jid1);
  assert.ok(jid2 > 0, 'committed tile job 2 has a distinct positive job_id');
  assert.equal(stJ2.tile_resident_3, 32768, 'two pinned tile jobs charge 32,768 resident bytes');
  assert.equal(k.execJson({ ep: 'ui-decode', inc: 1, dom: 'ui-decode', gen: 1, req_id: rq++, body: JSON.stringify({ op: 'ui_decode_reply', args: [jid1, 64, 64, 16384] }) }).status, 'OK',
    'ui_decode_reply succeeds for pinned live job 1');
  assert.equal(k.execJson({ ep: 'ui-decode', inc: 1, dom: 'ui-decode', gen: 1, req_id: rq++, body: JSON.stringify({ op: 'ui_decode_reply', args: [jid1, 64, 64, 16384] }) }).status, 'ERR_STALE',
    'duplicate ui_decode_reply for completed job 1 is rejected ERR_STALE');
  // Tightening beach's tags (removing 'photo') bumps policy_epoch -> kernel synchronously retires pinned job 2 (and completed job 1) and restores resident bytes to 0.
  await br.runMutatingOp(() => k.execAppFs('files', rq++, 'afs_tag', { space_id: 1, obj_id: beach, tags: [] }, { nowMs: nowAfter(k) }).body);
  const stAfterRetire = k.execHostCtrl({ op: 'host_status' });
  assert.equal(stAfterRetire.tile_jobs_count, 0, 'policy_epoch mutation retires pinned tile jobs');
  assert.equal(stAfterRetire.tile_resident_3, 0, 'retired tile jobs restore resident bytes to 0');
  assert.equal(k.execJson({ ep: 'ui-decode', inc: 1, dom: 'ui-decode', gen: 1, req_id: rq++, body: JSON.stringify({ op: 'ui_decode_reply', args: [jid2, 64, 64, 16384] }) }).status, 'ERR_STALE',
    'ui_decode_reply for retired job 2 is rejected ERR_STALE');
  assert.equal(tile(beach, 77).status, 'ERR_STALE', 'unknown FS slot refused');
  assert.equal(tile(99999, 1).status, 'ERR_STALE', 'unknown object refused');
  assert.equal(k.execJson({ ep: 'alien-pic', inc: 1, dom: 'alien-pic', gen: 1, req_id: rq++, body: JSON.stringify({ op: 'net_flow_export', args: [99999, beach] }) }).status, 'ERR_STALE',
    'net_flow_export validates the requested live slot');
  // REAL kernel lock (watchdog gap) fences an already-read reply, retires rows, AND synchronously repaints framebuffer pixels (Neon M1 / Sol H1).
  // The shim and this test share the alien-files endpoint req_id high-water mark: continue the shim counter above it.
  shim._afsReq = rq + 1; shim._liveRows = null;
  const rows = shim._fileItems();
  assert.ok(rows.length >= 4, 'live Files rows cached');
  const fbBeforeLock = k.readFramebufferRgba(512, 300);
  const pre = k.execAppFs('shim:files', shim._afsReq++, 'afs_query', { space_id: 1 }, { nowMs: nowAfter(k) });
  assert.equal(pre.body.rows.length >= 4, true);
  const unread = k.execAppFs('shim:files', shim._afsReq++, 'afs_query', { space_id: 1 }, { nowMs: nowAfter(k), deferRead: true });
  const gap = k.execAppFs('shim:files', shim._afsReq++, 'afs_query', { space_id: 1 }, { nowMs: nowAfter(k, 5000) });
  assert.equal(gap.body.code, 'ERR_STATE', 'watchdog gap must fence the afs_* request');
  const fbAfterLock = k.readFramebufferRgba(512, 300);
  assert.notEqual(Buffer.compare(fbBeforeLock, fbAfterLock), 0, 'watchdog lock must synchronously retire/repaint kernel framebuffer pixels to lock screen');
  assert.notEqual(k.execHostCtrl({ op: 'host_status' }).lock_state, 1, 'watchdog gap must leave SESSION-UNLOCKED');
  // Sol H1: With shim fence callback completely detached, kernel ITSELF must retire application-region pixels on watchdog lock.
  const { k: kDet, shim: sDet } = await bootLiveKernel(8000);
  const brDet = mkBridge(kDet, new OpfsPersistBackend('det_lock.img', makeMockOpfsStorage().storage, { desktopMeta: true }), { lockName: 'det-lock-test' });
  await brDet.restoreOrSeedPersist(8100);
  unlockLive(sDet, 8200);
  assert.equal(sDet.launchApp('alien-files').ok, true);
  sDet.recomposeViewport(512, 300);
  const fbDetBefore = kDet.readFramebufferRgba(512, 300);
  kDet.onFence = null; // Completely detach JS shim fence callback to isolate kernel repaint-fb-now.
  const detGap = kDet.execAppFs('shim:files', 1, 'afs_query', { space_id: 1 }, { nowMs: nowAfter(kDet, 5000), deferRead: true });
  const detSt = kDet.execHostCtrl({ op: 'host_status' });
  assert.equal(detSt.lock_state, 3, 'detached watchdog lock must enter SESSION-LOCKING(3)');
  assert.equal(detSt.pending_handoff, 'lock', 'detached watchdog lock must set pending_handoff=lock');
  const fbDetAfter = kDet.readFramebufferRgba(512, 300);
  let sameAppPx = 0, totalAppPx = 0;
  for (let y = 40; y < 280; y++) {
    for (let x = 20; x < 492; x++) {
      const o = (y * 512 + x) * 4;
      totalAppPx++;
      if (fbDetBefore[o] === fbDetAfter[o] && fbDetBefore[o + 1] === fbDetAfter[o + 1] && fbDetBefore[o + 2] === fbDetAfter[o + 2]) sameAppPx++;
    }
  }
  assert.ok(sameAppPx < totalAppPx * 0.15, `kernel repaint-fb-now must retire app pixels without JS fence (unchanged=${sameAppPx}/${totalAppPx})`);
  assert.equal(kDet.deliverAppFs(detGap), null);
  await brDet.close();
  // Sol New M1: degraded_ro (cold restore with durable intent armed) allows read-only deliverAppFs while blocking mutating ops.
  const droMock = makeMockOpfsStorage();
  const { k: kd1, shim: sd1 } = await bootLiveKernel(8500);
  const brD1 = mkBridge(kd1, new OpfsPersistBackend('dro_ro.img', droMock.storage, { desktopMeta: true }), { lockName: 'dro-ro-test' });
  await brD1.restoreOrSeedPersist(8600);
  unlockLive(sd1, 8700);
  await assert.rejects(() => brD1.runMutatingOp(() => ({ ok: true }), { crashAfterIntent: true }), /ERR_IO/);
  await brD1.close();
  const { k: kd2, shim: sd2 } = await bootLiveKernel(8800);
  const brD2 = mkBridge(kd2, new OpfsPersistBackend('dro_ro.img', droMock.storage, { desktopMeta: true }), { lockName: 'dro-ro-test' });
  assert.equal((await brD2.restoreOrSeedPersist(8900)).mount_phase, 'degraded_ro');
  unlockLive(sd2, 9000);
  kd2.bindAppPort('files', { ep: 'alien-files', inc: 1, dom: 'alien-files', gen: 1 });
  const droQ = kd2.deliverAppFs(kd2.execAppFs('files', 1, 'afs_query', { space_id: 1 }, { nowMs: 9010 }));
  assert.ok(droQ && droQ.ok === true && Array.isArray(droQ.rows) && droQ.rows.length >= 4, 'degraded_ro must deliver permitted read-only afs_query rows');
  const droMut = kd2.deliverAppFs(kd2.execAppFs('files', 2, 'afs_put', { space_id: 2, type_bit: 32, req_cls: 3, req_sinks: 7, label: 'nope.md', tags: [], payload_hex: '41' }, { nowMs: 9020 }));
  assert.equal(droMut, null, 'degraded_ro must still refuse mutating afs_put delivery');
  await brD2.close();
  assert.equal(k.deliverAppFs(pre), null, 'reply read before the watchdog lock must never be delivered after it');
  assert.equal(k.deliverAppFs(unread), null, 'deferred reply must not be delivered after watchdog lock');
  assert.throws(() => k.readHandleJson(unread.rid), /kernel read returned -2/, 'unread kernel FS handle was purged by the watchdog lock fence');
  assert.equal(shim._liveRows, null, 'cached sensitive rows purged synchronously');
  assert.equal(shim.locked, true, 'JS lock state latched from the kernel fence');
  assert.equal(shim._afs('shim:files', 'afs_query', { space_id: 1 }), null);
  assert.equal(k.execAppFs('shim:files', shim._afsReq++, 'afs_query', { space_id: 1 }, { nowMs: nowAfter(k) }).body.code, 'ERR_STATE');
  // pagehide closes the bridge and latches persist_uncertain.
  await shim.destroy({ pagehide: false });
  shim.fsBridge = br;
  await shim.destroy({ pagehide: true });
  assert.equal(k.execHostCtrl({ op: 'host_fs_status' }).mount_phase, 'persist_uncertain', 'pagehide must latch persist_uncertain');
  // framed_ro live boot refuses every live FS path.
  const kf = await WasmDesktopKernel.fromBytes(WASM_BYTES);
  const sf = new DesktopHostShim(kf, { framedRo: true, fsMode: 'live' });
  assert.equal(sf.bootDesktop(512, 300, 1000).framed_ro, true);
  const brf = mkBridge(kf, new OpfsPersistBackend('fr.img', makeMockOpfsStorage().storage, { desktopMeta: true }));
  await assert.rejects(() => brf.restoreOrSeedPersist(1100), /ERR_STATE/);
  await brf.close();
  kf.bindAppPort('files', { ep: 'alien-files', inc: 1, dom: 'alien-files', gen: 1 });
  const fq = kf.execAppFs('files', 1, 'afs_query', { space_id: 1 }, { nowMs: 1200 });
  assert.notEqual(fq.body.ok, true);
  assert.equal(kf.deliverAppFs(fq), null, 'framed_ro never delivers FS replies');
  console.log('[PASS] Node E2E 4: clock-rewind isolation, required schemas, destination + live-kernel delivery fence, sticky resize-safe ERR_STALE handles, live tile/flow prechecks, real watchdog-lock fence, pagehide latch, framed_ro');
}

// E2E 5: Automatic security-fence double write, fail-stop queue, recovery gating, and backend identity rules.
async function testBridgeAndBackendHardening() {
  // (a) Revocation without any caller flag is double-written: losing the newest slot keeps Space 1 revoked.
  const mock = makeMockOpfsStorage();
  const { k: k1, shim: s1 } = await bootLiveKernel(1000);
  const br1 = mkBridge(k1, new OpfsPersistBackend('fence2.img', mock.storage, { desktopMeta: true }));
  await br1.restoreOrSeedPersist(1100);
  unlockLive(s1, 1200);
  const cb = k1.execHostCtrl({ op: 'host_fs_confirm_begin', action: 'revoke_space', space_id: 1, now_ms: 1210 });
  const rev = await br1.runMutatingOp(() => k1.execHostCtrl({ op: 'host_fs_revoke_space', space_id: 1, confirm_token: cb.confirm_token, now_ms: 1220 }));
  assert.equal(rev.ok, true);
  const newest = br1.backend.getState().activeSlot;
  await br1.close();
  const f = mock.files.get(`fence2.img.${newest}`).slice(); f[40] ^= 0xff; mock.setFile(`fence2.img.${newest}`, f);
  const { k: k2, shim: s2 } = await bootLiveKernel(2000);
  const br2 = mkBridge(k2, new OpfsPersistBackend('fence2.img', mock.storage, { desktopMeta: true }));
  await br2.restoreOrSeedPersist(2100);
  unlockLive(s2, 2200);
  const insp = k2.execAppFs('inspector', 1, 'afs_inspect_caps', { cap_offset: 0, cap_limit: 8 }, { nowMs: 2210 });
  assert.equal(insp.body.spaces[0].op_revoked, true, 'revocation must survive loss of either OPFS slot');
  assert.equal(k2.execAppFs('files', 1, 'afs_query', { space_id: 1 }, { nowMs: 2220 }).body.ok, false);
  // (b) Injected save failure after intent: kernel latched, bridge refuses every later operation.
  const origSave = br2.backend.save.bind(br2.backend);
  br2.backend.save = async () => { throw new Error('ERR_IO: injected save failure'); };
  await assert.rejects(() => br2.runMutatingOp(() => k2.execAppFs('files', 2, 'afs_put', {
    space_id: 2, type_bit: 32, req_cls: 3, req_sinks: 7, label: 'n.md', tags: [], payload_hex: '41' }, { nowMs: 2230 }).body), /injected save failure/);
  br2.backend.save = origSave;
  assert.equal(k2.execHostCtrl({ op: 'host_fs_status' }).mount_phase, 'persist_uncertain');
  assert.ok(br2.poisoned);
  await assert.rejects(() => br2.runMutatingOp(() => ({})), /persistence uncertain/);
  await assert.rejects(() => br2.persistIfDirty(), /persistence uncertain/);
  await br2.close();
  // (c) Recovery gating: no gesture, forged gesture, untrusted Event, or a healthy store never discards.
  const { k: k3 } = await bootLiveKernel(3000);
  const be3 = new OpfsPersistBackend('fence3.img', mock.storage, { desktopMeta: true });
  const br3 = new DesktopFsBridge(k3, { backend: be3, requireWebLock: false });
  await br3.restoreOrSeedPersist(3100);
  await assert.rejects(() => br3.discardQuarantinedStore(), /ERR_RIGHTS/);
  await assert.rejects(() => br3.discardQuarantinedStore({ isTrusted: true }), /ERR_RIGHTS/);
  await assert.rejects(() => br3.discardQuarantinedStore(new Event('click')), /ERR_RIGHTS/);
  const br3t = mkBridge(k3, be3);
  await assert.rejects(() => br3t.discardQuarantinedStore(TRUSTED), /ERR_STATE/, 'healthy store must never be discarded');
  assert.ok(mock.files.has('fence3.img.a') || mock.files.has('fence3.img.b'), 'healthy store still present');
  await br3.close();
  // (d) Quarantined store: discard requires an offline export first; export then discard succeeds.
  const beQ = new OpfsPersistBackend('fence3.img', mock.storage, { desktopMeta: true });
  const lq = await beQ.loadCandidates();
  await beQ.markQuarantined({ expectedWriteGen: lq.meta.writeGen, storeUuid: lq.meta.storeUuid, bootId: lq.meta.highestBootId });
  await beQ.close();
  const { k: k4 } = await bootLiveKernel(4000);
  const br4 = mkBridge(k4, new OpfsPersistBackend('fence3.img', mock.storage, { desktopMeta: true }));
  await br4.restoreOrSeedPersist(4100);
  await assert.rejects(() => br4.discardQuarantinedStore(TRUSTED), /offline export required/);
  const ex = await br4.exportQuarantinedStore(TRUSTED);
  assert.ok(ex.rawExport.byteLength > 0);
  assert.ok(ex.candidates.length >= 1 && ex.candidates.some((c) => c.bytes.byteLength === ex.rawExport.byteLength), 'export offers the mounted candidate plus every candidate');
  assert.equal((await br4.discardQuarantinedStore(TRUSTED)).ok, true);
  assert.ok(!mock.files.has('fence3.img.a') && !mock.files.has('fence3.img.b'));
  await br4.close();
  // (e) Web Lock exclusivity: required by default and ERR_BUSY when another tab holds it.
  const { k: k5 } = await bootLiveKernel(5000);
  const be5 = new OpfsPersistBackend('lock.img', makeMockOpfsStorage().storage, { desktopMeta: true });
  await assert.rejects(() => new DesktopFsBridge(k5, { backend: be5, locksApi: null }).restoreOrSeedPersist(5100), /ERR_BUSY/);
  const busyLocks = { request: async (_n, _o, cb) => cb(null) };
  await assert.rejects(() => new DesktopFsBridge(k5, { backend: be5, locksApi: busyLocks }).restoreOrSeedPersist(5100), /ERR_BUSY/);
  assert.throws(() => selectPinnedDesktopBackend({}), /ERR_NOSYS/, 'no silent RAM fallback');
  // (f) Backend identity: exact UUID on initialized stores, conflicting sidecars, partial deletion, legacy oversize.
  const m6 = makeMockOpfsStorage();
  const be6 = new OpfsPersistBackend('id.img', m6.storage, { desktopMeta: true });
  const uuid = '0123456789abcdef0123456789abcdef';
  await be6.save(new Uint8Array(64), 1, { expectedWriteGen: 0, storeUuid: uuid, clearIntent: true });
  await assert.rejects(() => be6.beginWriteIntent({ expectedWriteGen: 1, storeUuid: '' }), /ERR_CAS/, 'empty UUID must not bypass CAS');
  await be6.close();
  m6.setFile('id.img.meta.b', m6.files.get('id.img.meta.a').slice());
  const bad = m6.files.get('id.img.meta.b'); bad[24] ^= 1;
  const dv = new DataView(bad.buffer); dv.setUint32(49, crc32c(bad, 0, 49), true);
  const be6b = new OpfsPersistBackend('id.img', m6.storage, { desktopMeta: true });
  assert.equal((await be6b.loadCandidates()).status, 'corrupt', 'equal-gen sidecar disagreement is corrupt');
  await be6b.close();
  // Same UUID, writeGen, and bootId but a different intent flag at equal metaGen is still a conflict (Sol M5).
  const flag = m6.files.get('id.img.meta.a').slice(); flag[32] ^= 1; new DataView(flag.buffer).setUint32(49, crc32c(flag, 0, 49), true);
  m6.setFile('id.img.meta.b', flag);
  const be6c = new OpfsPersistBackend('id.img', m6.storage, { desktopMeta: true });
  assert.equal((await be6c.loadCandidates()).status, 'corrupt', 'equal-gen sidecars differing only in intent/quarantine flags are corrupt');
  await be6c.close();
  // Existing but wholly invalid sidecars are never treated as generation 0 by CAS.
  m6.setFile('id.img.meta.a', new Uint8Array(53)); m6.setFile('id.img.meta.b', new Uint8Array(53));
  const be6d = new OpfsPersistBackend('id.img', m6.storage, { desktopMeta: true });
  await assert.rejects(() => be6d.beginWriteIntent({ expectedWriteGen: 0, storeUuid: uuid }), /ERR_CORRUPT/);
  await be6d.close();
  const rm = m6.storage; const root = await rm.getDirectory(); const origRm = root.removeEntry;
  root.removeEntry = async (n) => { if (n.endsWith('.b')) { const e = new Error('denied'); e.name = 'NoModificationAllowedError'; throw e; } return origRm(n); };
  await assert.rejects(() => be6.deleteStore(), /ERR_IO: partial/);
  root.removeEntry = origRm;
  const legacy = new OpfsPersistBackend('legacy.img', makeMockOpfsStorage().storage);
  await assert.rejects(() => legacy.save(new Uint8Array(16777216 + 1), 1), /ERR_SIZE/);
  const m7 = makeMockOpfsStorage(); m7.setFile('big.img.a', new Uint8Array(16777216 + 64));
  await assert.rejects(() => new OpfsPersistBackend('big.img', m7.storage).load(), /ERR_SIZE/, 'oversize legacy slot is an explicit error, not absent');
  // (g) IDB onabort fails the save.
  const midb = makeMockIdb({ abortPut: true });
  const idb = new IdbPersistBackend({ dbName: 'ab', storeName: 's', key: 'k', indexedDB: midb.indexedDB, desktopMeta: true });
  await assert.rejects(() => idb.save(new Uint8Array(8), 1, { expectedWriteGen: 0, storeUuid: uuid, clearIntent: true }), /abort/);
  const midb2 = makeMockIdb();
  const idb2 = new IdbPersistBackend({ dbName: 'iv', storeName: 's', key: 'k', indexedDB: midb2.indexedDB, desktopMeta: true });
  await idb2.save(new Uint8Array(8), 1, { expectedWriteGen: 0, storeUuid: uuid, clearIntent: true });
  midb2.stores.get('iv').get('s').get('k').writeGen = 'x';
  await assert.rejects(() => idb2.beginWriteIntent({ expectedWriteGen: 0, storeUuid: uuid }), /ERR_CORRUPT/, 'invalid IDB writeGen is never generation 0');
  await testPersistenceHardening();
  await testPagehideDuringSaveAndProductionCallers();
  console.log('[PASS] Node E2E 5: automatic fence double write vs slot loss, fail-stop writer queue, gesture-gated export-before-discard, Web Lock ERR_BUSY, exact-UUID CAS, sidecar conflict, partial delete, legacy oversize, IDB onabort');
}

// Regression test for non-corrupt slot anti-rollback in DesktopFsBridge.
async function testPersistenceHardening() {
  const U = 'c'.repeat(32);
  // DesktopFsBridge must NOT fall back to older slot on non-ERR_CORRUPT (ERR_STATE, ERR_LIMIT, ERR_ARG, ERR_IO).
  let mCalls = 0;
  const fKern = {
    execHostCtrl(ctrl) {
      if (ctrl.op === 'host_fs_status') return { ok: true, mount_phase: 'awaiting_restore', fence_seq: 0 };
      if (ctrl.op === 'host_fs_load_begin' || ctrl.op === 'host_fs_load_chunk') return { ok: true };
      if (ctrl.op === 'host_fs_mount') { mCalls++; return { ok: false, code: 'ERR_STATE', detail: 'non-corrupt' }; }
      return { ok: true };
    },
  };
  const fBe = {
    async loadCandidates() {
      return {
        status: 'ok',
        candidates: [
          { slot: 'b', gen: 2, bootId: 5, bytes: new Uint8Array(64).fill(2), storeUuid: U },
          { slot: 'a', gen: 1, bootId: 4, bytes: new Uint8Array(64).fill(1), storeUuid: U },
        ],
        meta: { storeUuid: U, writeGen: 2, highestBootId: 5, intentActive: false, quarantined: false },
      };
    },
  };
  const brNoFb = new DesktopFsBridge(fKern, { backend: fBe, locksApi: null, requireWebLock: false });
  await assert.rejects(() => brNoFb.restoreOrSeedPersist(1000), /ERR_STATE/, 'must fail closed on non-corrupt newest slot');
  assert.equal(mCalls, 1, 'must not roll back to older slot on ERR_STATE');
  await brNoFb.close();
  for (const code of ['ERR_LIMIT', 'ERR_ARG', 'ERR_IO']) {
    let n = 0;
    const k2 = { execHostCtrl(ctrl) { if (ctrl.op === 'host_fs_mount') { n++; return { ok: false, code, detail: 'non-corrupt' }; } return fKern.execHostCtrl(ctrl); } };
    const br2 = new DesktopFsBridge(k2, { backend: fBe, locksApi: null, requireWebLock: false });
    await assert.rejects(() => br2.restoreOrSeedPersist(1000), new RegExp(code), `must fail closed on ${code} newest slot`);
    assert.equal(n, 1, `must not roll back to older slot on ${code}`);
    await br2.close();
  }
}

// E2E 5b (Sol H2 / M4): pagehide while a save is in flight keeps the recovery intent; production mutateFs callers (note save,
// two-step TCB-confirmed Space revocation) drive durable writes through the shim.
async function testPagehideDuringSaveAndProductionCallers() {
  const mock = makeMockOpfsStorage();
  const { k, shim } = await bootLiveKernel(1000);
  const br = mkBridge(k, new OpfsPersistBackend('ph.img', mock.storage, { desktopMeta: true }));
  await br.restoreOrSeedPersist(1100);
  unlockLive(shim, 1200);
  const origSave = br.backend.save.bind(br.backend);
  let release, entered;
  const gate = new Promise((r) => { release = r; }), inSave = new Promise((r) => { entered = r; });
  br.backend.save = async (...a) => { entered(); await gate; return origSave(...a); };
  const mut = br.runMutatingOp(() => k.execAppFs('files', 1, 'afs_put', { space_id: 2, type_bit: 32, req_cls: 3, req_sinks: 7, label: 'ph.md', tags: [],
    payload_hex: '41' }, { nowMs: nowAfter(k) }).body);
  await inSave;
  const closing = br.close({ fromPagehide: true });
  release();
  await assert.rejects(() => mut, /ERR_STATE/);
  await closing;
  const lc = await new OpfsPersistBackend('ph.img', mock.storage, { desktopMeta: true }).loadCandidates();
  assert.equal(lc.meta.intentActive, true, 'a save racing pagehide must never clear the durable recovery intent');
  // Production callers through DesktopHostShim (restoreFsPersistence -> saveLiveNote / revokeLiveSpaceConfirmed).
  const { k: k2, shim: s2 } = await bootLiveKernel(2000);
  await s2.restoreFsPersistence(2100, { backend: new OpfsPersistBackend('prod.img', makeMockOpfsStorage().storage, { desktopMeta: true }), requireWebLock: false });
  unlockLive(s2, nowAfter(k2, 100));
  const note = await s2.saveLiveNote('hello from AlienFiles');
  assert.equal(note && note.ok, true, `production note save failed: ${note && note.code}`);
  assert.equal(k2.execHostCtrl({ op: 'host_fs_status' }).dirty, false, 'note durably persisted');
  const arm = await s2.revokeLiveSpaceConfirmed(1);
  assert.equal(arm.armed, true, 'first click only arms the TCB confirmation');
  assert.equal(k2.execAppFs('files', 9, 'afs_query', { space_id: 1 }, { nowMs: nowAfter(k2) }).body.ok, true, 'armed but unconfirmed revocation changes nothing');
  const rv = await s2.revokeLiveSpaceConfirmed(1);
  assert.equal(rv.ok, true);
  assert.equal(rv.op_revoked, true);
  assert.equal(k2.execAppFs('files', 10, 'afs_query', { space_id: 1 }, { nowMs: nowAfter(k2) }).body.ok, false, 'confirmed revocation is live');
  const fw2 = s2.launchApp('alien-files');
  assert.equal(k2.execJson({ ep: 'alien-files', inc: 1, dom: 'alien-files', gen: 1, req_id: 90, body: JSON.stringify({ op: 'ui_object_tile', args: [fw2.surface_handle, [8, 8, 64, 64], 1, 1] }) }).status,
    'ERR_STALE', 'tile admission is retired once the Space is revoked');
  await s2.destroy();
  // Sol New M1: Desktop Wave 2 Files "New" (BOTH keyboard & pointer) in live mode persists into AlienFS across cold reload!
  const liveMock = makeMockOpfsStorage();
  const { k: kn1, shim: sn1 } = await bootLiveKernel(3000);
  await sn1.restoreFsPersistence(3100, { backend: new OpfsPersistBackend('newlive.img', liveMock.storage, { desktopMeta: true }), requireWebLock: false });
  unlockLive(sn1, nowAfter(kn1, 100));
  const fwNew = sn1.launchApp('alien-files');
  assert.equal(fwNew.ok, true);
  const wg0 = sn1.fsBridge.writeGen;
  // Keyboard New: open input, type "kbd_live.txt", press Enter via handleRoutedKey.
  sn1.filesInputActive = true; sn1.filesNewName = 'kbd_live.txt';
  const kbdHandled = sn1.handleRoutedKey({ kind: 'KEY-DOWN', key: 'Enter', ime: 'ordinary' }, { status: 'OK', result: { routed: true, focused_dom: 3 } });
  assert.equal(kbdHandled, true);
  const kbdRes = await sn1._lastFilesCreate;
  assert.equal(kbdRes.ok, true, `live keyboard New failed: ${kbdRes && kbdRes.code}`);
  assert.ok(sn1.fsBridge.writeGen > wg0, 'keyboard New bumped durable writeGen');
  assert.ok(sn1._fileItems().some((it) => it.name === 'kbd_live.txt'), 'keyboard New visible in live list');
  // Pointer New: open input, set name "ptr_live.txt", click New button via handleCanvasPointer.
  const wg1 = sn1.fsBridge.writeGen;
  const fWin = sn1.getWindows().windows.find((w) => w.dom === 3);
  sn1.filesInputActive = true; sn1.filesNewName = 'ptr_live.txt';
  sn1.handleCanvasPointer({ kind: 'PTR-DOWN', x: fWin.x + fWin.w - 30, y: fWin.y + 20, pointerId: 1, button: 0 });
  const ptrRes = await sn1._lastFilesCreate;
  assert.equal(ptrRes.ok, true, `live pointer New failed: ${ptrRes && ptrRes.code}`);
  assert.ok(sn1.fsBridge.writeGen > wg1, 'pointer New bumped durable writeGen');
  assert.ok(sn1._fileItems().some((it) => it.name === 'ptr_live.txt'), 'pointer New visible in live list');
  const finalWg = sn1.fsBridge.writeGen;
  await sn1.destroy();
  // Cold reload verifies both keyboard & pointer New entries survived in live AlienFS.
  const { k: kn2, shim: sn2 } = await bootLiveKernel(4000);
  await sn2.restoreFsPersistence(4100, { backend: new OpfsPersistBackend('newlive.img', liveMock.storage, { desktopMeta: true }), requireWebLock: false });
  unlockLive(sn2, nowAfter(kn2, 100));
  assert.ok(sn2.fsBridge.writeGen >= finalWg, `cold reload writeGen (${sn2.fsBridge.writeGen}) must be >= pre-reload writeGen (${finalWg})`);
  const reloadedNames = sn2._fileItems().map((it) => it.name);
  assert.ok(reloadedNames.includes('kbd_live.txt') && reloadedNames.includes('ptr_live.txt'), `cold reload missing live New entries: ${reloadedNames}`);
  await sn2.destroy();
  // Sol H2: close between 1st & 2nd OPFS fence writes, close during quarantine, and close during restore.
  const fMock = makeMockOpfsStorage();
  const { k: kf1, shim: sf1 } = await bootLiveKernel(5000);
  const brF = mkBridge(kf1, new OpfsPersistBackend('fw_close.img', fMock.storage, { desktopMeta: true }));
  await brF.restoreOrSeedPersist(5100);
  unlockLive(sf1, 5200);
  const cbF = kf1.execHostCtrl({ op: 'host_fs_confirm_begin', action: 'revoke_space', space_id: 1, now_ms: 5210 });
  const origSaveF = brF.backend.save.bind(brF.backend);
  let fenceSaves = 0, relF, hitF;
  const gateF = new Promise((r) => { relF = r; }), inF1 = new Promise((r) => { hitF = r; });
  brF.backend.save = async (...a) => { fenceSaves++; if (fenceSaves === 1) { hitF(); await gateF; } return origSaveF(...a); };
  const fMut = brF.runMutatingOp(() => kf1.execHostCtrl({ op: 'host_fs_revoke_space', space_id: 1, confirm_token: cbF.confirm_token, now_ms: 5220 }));
  await inF1;
  const closeF = brF.close({ fromPagehide: true });
  relF();
  await assert.rejects(() => fMut, /ERR_STATE/);
  await closeF;
  assert.equal(fenceSaves, 1, 'close during 1st fence write must prevent 2nd fence write from starting (Sol H2)');
  // Close during restoreOrSeedPersist prevents mount from running.
  const { k: kr1 } = await bootLiveKernel(6000);
  const beR = new OpfsPersistBackend('fw_close.img', fMock.storage, { desktopMeta: true });
  const brR = mkBridge(kr1, beR);
  const origLoad = beR.loadCandidates.bind(beR);
  let relR, hitR; const gateR = new Promise((r) => { relR = r; }), inR = new Promise((r) => { hitR = r; });
  beR.loadCandidates = async () => { hitR(); await gateR; return origLoad(); };
  const restP = brR.restoreOrSeedPersist(6100);
  await inR;
  const closeR = brR.close();
  relR();
  await assert.rejects(() => restP, /ERR_STATE/);
  await closeR;
  assert.equal(kr1.execHostCtrl({ op: 'host_fs_status' }).mount_phase, 'awaiting_restore', 'close during restore must not mount kernel FS');
  // Sol H2: Entering persist_uncertain during runMutatingOp must NEVER clear durable write intent (neither clean nor dirty branch).
  const puBe = new MemoryPersistBackend({ desktopMeta: true });
  const { k: kpu, shim: spu } = await bootLiveKernel(6500);
  const brPu = mkBridge(kpu, puBe);
  await brPu.restoreOrSeedPersist(6600);
  unlockLive(spu, 6700);
  await assert.rejects(() => brPu.runMutatingOp(() => {
    kpu.execHostCtrl({ op: 'host_fs_mark_persist_uncertain', reason: 'injected_during_op' });
    return { ok: true };
  }), /ERR_STATE/);
  assert.equal(kpu.execHostCtrl({ op: 'host_fs_status' }).mount_phase, 'persist_uncertain');
  assert.equal((await puBe.loadCandidates()).meta.intentActive, true, 'durable write intent must remain true when kernel leaves writable (Sol H2)');
  await brPu.close();
  // Sol H2 (R6): pagehide latching persist_uncertain WHILE backend.clearWriteIntent is paused/in-flight must reject mutation and keep durable intentActive===true.
  const puBe2 = new MemoryPersistBackend({ desktopMeta: true });
  const { k: kpu2, shim: spu2 } = await bootLiveKernel(6800);
  const brPu2 = mkBridge(kpu2, puBe2);
  await brPu2.restoreOrSeedPersist(6900);
  unlockLive(spu2, 6950);
  let hitClr, relClr;
  const inClr = new Promise((r) => { hitClr = r; }), gateClr = new Promise((r) => { relClr = r; });
  const origClr = puBe2.clearWriteIntent.bind(puBe2);
  puBe2.clearWriteIntent = async (opts) => { hitClr(); await gateClr; return origClr(opts); };
  const mutP2 = brPu2.runMutatingOp(() => ({ ok: true }));
  await inClr;
  const closeP2 = brPu2.close({ fromPagehide: true });
  relClr();
  await assert.rejects(() => mutP2, /ERR_STATE/, 'mutation must NOT fulfill { ok: true } when pagehide latched during clearWriteIntent (Sol H2)');
  await closeP2;
  assert.equal(kpu2.execHostCtrl({ op: 'host_status' }).fs_mount_phase, 'persist_uncertain');
  assert.equal((await puBe2.loadCandidates()).meta.intentActive, true, 'durable intentActive must stay true after pagehide mid-clearWriteIntent (Sol H2)');
  // Sol H2 (R7/R8): OPFS paused destination write-open (create === true) during clearWriteIntent -- closing guard aborts BEFORE handle.write and keeps intentActive: true.
  const opfsPuMock = makeMockOpfsStorage();
  const opfsPuBe = new OpfsPersistBackend('opfs-h2.img', opfsPuMock.storage, { desktopMeta: true });
  const { k: kopfsPu, shim: sopfsPu } = await bootLiveKernel(6960);
  const brOpfsPu = mkBridge(kopfsPu, opfsPuBe, { lockName: 'opfs-h2-lock' });
  await brOpfsPu.restoreOrSeedPersist(6970);
  unlockLive(sopfsPu, 6980);
  let hitOpfsOpen, relOpfsOpen, pauseNextMetaOpen = false, destWriteCalls = 0;
  const inOpfsOpen = new Promise((r) => { hitOpfsOpen = r; }), gateOpfsOpen = new Promise((r) => { relOpfsOpen = r; });
  const origOpenSync = opfsPuBe._openSyncHandle.bind(opfsPuBe);
  opfsPuBe._openSyncHandle = async (name, create) => {
    if (pauseNextMetaOpen && create === true && name.includes('.meta.')) {
      pauseNextMetaOpen = false;
      hitOpfsOpen();
      await gateOpfsOpen;
      const opened = await origOpenSync(name, create);
      const origWrite = opened.handle.write.bind(opened.handle);
      opened.handle.write = async (...args) => { destWriteCalls++; return origWrite(...args); };
      return opened;
    }
    return origOpenSync(name, create);
  };
  const origOpfsClr = opfsPuBe.clearWriteIntent.bind(opfsPuBe);
  opfsPuBe.clearWriteIntent = async (opts) => { pauseNextMetaOpen = true; return origOpfsClr(opts); };
  const opfsMutP = brOpfsPu.runMutatingOp(() => ({ ok: true }));
  await inOpfsOpen;
  const opfsCloseP = brOpfsPu.close({ fromPagehide: true });
  relOpfsOpen();
  await assert.rejects(() => opfsMutP, /ERR_STATE/, 'OPFS clearWriteIntent must abort when guard closes during destination write-open (Sol H2/M1)');
  await opfsCloseP;
  assert.equal(destWriteCalls, 0, 'OPFS destination handle.write must NOT be called when guard closes during write-open (Sol M1)');
  assert.equal((await opfsPuBe.loadCandidates()).meta.intentActive, true, 'OPFS durable intentActive must remain true after destination write-open race (Sol H2/M1)');
  // Sol New M3 + M5: Host DOM recovery controls (data-alien-confirm) + true awaited operator confirmation before enabling Discard + Memory/IDB export identity & tamper check.
  const makeMockDom = () => {
    const mkEl = (tag) => {
      const ls = new Map();
      return { tag, id: '', className: '', type: '', textContent: '', hidden: false, disabled: false, dataset: {}, children: [], href: '', download: '', clicked: 0,
        appendChild(c) { this.children.push(c); return c; },
        addEventListener(t, fn) { ls.set(t, fn); },
        click() { this.clicked++; },
        clickUntrusted() { const fn = ls.get('click'); if (fn) fn({ type: 'click', isTrusted: false, target: this }); },
        clickTrusted() { const fn = ls.get('click'); if (fn) fn({ type: 'click', isTrusted: true, target: this }); } };
    };
    return { createElement: mkEl, root: mkEl('div') };
  };
  const memBe = new MemoryPersistBackend({ desktopMeta: true });
  const { k: km1, shim: sm1 } = await bootLiveKernel(7000);
  const brM1 = mkBridge(km1, memBe);
  await brM1.restoreOrSeedPersist(7100);
  const lockRecomp = km1.execHostCtrl({ op: 'host_recompose', w: 512, h: 300 });
  assert.equal(lockRecomp.ok, true);
  const fbLockedNormal = km1.readFramebufferRgba(512, 300);
  unlockLive(sm1, 7120);
  assert.equal(sm1.launchApp('alien-files').ok, true);
  sm1.recomposeViewport(512, 300);
  const fbUnlockedApp = km1.readFramebufferRgba(512, 300);
  // Same-kernel unlocked quarantine transition + ordinary host_recompose pixel check (Sol L3): transition unlocked km1 into quarantined_ro and verify < 15% unchanged app pixels AND distinct from normal lock.
  const puSame = km1.execHostCtrl({ op: 'host_fs_mark_persist_uncertain', reason: 'same_kernel_h1' });
  assert.equal(puSame.ok, true);
  assert.equal(km1.execHostCtrl({ op: 'host_fs_status' }).mount_phase, 'persist_uncertain');
  await memBe.markQuarantined({ expectedWriteGen: brM1.writeGen, storeUuid: brM1.storeUuid, bootId: 1 });
  const qpSame = km1.execHostCtrl({ op: 'host_fs_mark_quarantined_persisted', store_uuid_hex: brM1.storeUuid });
  assert.equal(qpSame.ok, true);
  assert.equal(km1.execHostCtrl({ op: 'host_fs_status' }).mount_phase, 'quarantined_ro');
  const qRecompSame = km1.execHostCtrl({ op: 'host_recompose', w: 512, h: 300 });
  assert.equal(qRecompSame.ok, true); assert.equal(qRecompSame.strip_verified, true);
  const fbQuarSame = km1.readFramebufferRgba(512, 300);
  let sameQSame = 0, diffLockSame = 0, totQSame = 0;
  for (let y = 40; y < 280; y++) {
    for (let x = 20; x < 492; x++) {
      const o = (y * 512 + x) * 4; totQSame++;
      if (fbUnlockedApp[o] === fbQuarSame[o] && fbUnlockedApp[o + 1] === fbQuarSame[o + 1] && fbUnlockedApp[o + 2] === fbQuarSame[o + 2]) sameQSame++;
      if (fbLockedNormal[o] !== fbQuarSame[o] || fbLockedNormal[o + 1] !== fbQuarSame[o + 1] || fbLockedNormal[o + 2] !== fbQuarSame[o + 2]) diffLockSame++;
    }
  }
  assert.ok(sameQSame < totQSame * 0.15, `same-kernel unlocked host_recompose in quarantined_ro must retire app pixels (unchanged=${sameQSame}/${totQSame}) (Sol L3)`);
  assert.ok(diffLockSame > 0, 'same-kernel unlocked host_recompose in quarantined_ro must render quarantine overlay distinct from normal lock (Sol L3)');
  await brM1.close();
  const { k: km2, shim: sm2 } = await bootLiveKernel(7200);
  const brM2 = new DesktopFsBridge(km2, { backend: memBe, requireWebLock: false,
    gestureCheck: (ev, act) => ev?.isTrusted === true && ev?.type === 'click' &&
      (ev.target?.dataset?.alienConfirm === act || ev.target?.dataset?.alienConfirm === { export_quarantined_store: 'export-quarantine', discard_quarantined_store: 'discard-quarantine' }[act]) });
  await brM2.restoreOrSeedPersist(7300);
  // Sol H1 (R7): quarantined_ro refuses unlock (ERR_STATE) AND ordinary host_recompose renders the quarantine overlay (retiring app pixels < 15% AND distinct from the normal lock overlay).
  assert.ok(!sm2.unlockWithFixture('alien-demo-unlock', 7310)?.ok, 'quarantined_ro must refuse unlock');
  assert.equal(km2.execHostCtrl({ op: 'host_fs_status' }).mount_phase, 'quarantined_ro');
  const qRecomp = km2.execHostCtrl({ op: 'host_recompose', w: 512, h: 300 });
  assert.equal(qRecomp.ok, true); assert.equal(qRecomp.strip_verified, true);
  const fbQuarRecomp = km2.readFramebufferRgba(512, 300);
  let sameQPx = 0, diffLockPx = 0, totQPx = 0;
  for (let y = 40; y < 280; y++) {
    for (let x = 20; x < 492; x++) {
      const o = (y * 512 + x) * 4; totQPx++;
      if (fbUnlockedApp[o] === fbQuarRecomp[o] && fbUnlockedApp[o + 1] === fbQuarRecomp[o + 1] && fbUnlockedApp[o + 2] === fbQuarRecomp[o + 2]) sameQPx++;
      if (fbLockedNormal[o] !== fbQuarRecomp[o] || fbLockedNormal[o + 1] !== fbQuarRecomp[o + 1] || fbLockedNormal[o + 2] !== fbQuarRecomp[o + 2]) diffLockPx++;
    }
  }
  assert.ok(sameQPx < totQPx * 0.15, `host_recompose in quarantined_ro must retire app pixels (unchanged=${sameQPx}/${totQPx}) (Sol H1)`);
  assert.ok(diffLockPx > 0, 'host_recompose in quarantined_ro must render the quarantine overlay rather than the normal lock overlay (Sol H1)');
  // Neon M1 + Sol New M1 (R7): Intent-only sidecar (quarantined: false, intentActive: true) whose image mounts into quarantined_ro must succeed, sync recoveryReason='quarantined', AND allow BOTH export AND discard!
  const intentQuarBe = new MemoryPersistBackend({ desktopMeta: true });
  intentQuarBe._record = { bytes: memBe._record.bytes.slice(), bootId: 1, storeUuid: memBe._record.storeUuid, writeGen: 2, intentActive: true, quarantined: false };
  const { k: kmIQ } = await bootLiveKernel(7350);
  const origExecIQ = kmIQ.execHostCtrl.bind(kmIQ);
  kmIQ.execHostCtrl = (ctrl, nowMs) => origExecIQ(ctrl?.op === 'host_fs_load_begin' ? { ...ctrl, force_ro_quarantine: true } : ctrl, nowMs);
  const brIQ = mkBridge(kmIQ, intentQuarBe, { lockName: 'intent-quar-test' });
  const stIQ = await brIQ.restoreOrSeedPersist(7360);
  assert.equal(stIQ.mount_phase, 'quarantined_ro', 'intent-only restore of quarantined image must land in quarantined_ro (Sol New M1)');
  assert.equal(brIQ.recoveryReason, 'quarantined', 'bridge recoveryReason must synchronize to quarantined (Sol New M1)');
  const expIQ = await brIQ.exportQuarantinedStore(TRUSTED);
  assert.equal(expIQ.ok, true, 'intent-only quarantined_ro must cleanly export without ERR_CAS deadlock (Neon M1 + Sol New M1)');
  assert.equal(expIQ.rawExport.byteLength, memBe._record.bytes.byteLength);
  const discIQ = await brIQ.discardQuarantinedStore(TRUSTED);
  assert.equal(discIQ.ok, true, 'intent-only quarantined_ro must cleanly discard after export (Neon M1 + Sol New M1)');
  assert.equal(intentQuarBe._record, null, 'intent-only quarantined store deleted after discard');
  await brIQ.close();
  // Sol New M3 (R7): No-op a.click() Blob download path MUST NOT unlock Discard until explicit trusted operator confirmation click on confirm-export-saved!
  const domNoopDl = makeMockDom();
  const noopDlEvs = [];
  const uiNoopDl = mountRecoveryControls(domNoopDl, domNoopDl.root, brM2, (act, res, err) => noopDlEvs.push({ act, ok: Boolean(res?.ok), err: err?.message || '' }), {
    urlApi: { createObjectURL: () => 'blob:noop-1', revokeObjectURL: () => {} },
  });
  uiNoopDl.buttons['export-quarantine'].clickTrusted();
  await new Promise((r) => setTimeout(r, 20));
  assert.equal(noopDlEvs[0]?.act, 'export-quarantine'); assert.equal(noopDlEvs[0]?.ok, true);
  assert.equal(uiNoopDl.buttons['discard-quarantine'].hidden, true, 'no-op a.click() alone MUST NOT unlock Discard Quarantine (Sol New M3)');
  assert.equal(uiNoopDl.buttons['discard-quarantine'].disabled, true, 'no-op a.click() alone MUST keep Discard Quarantine disabled (Sol New M3)');
  assert.equal(uiNoopDl.buttons['confirm-export-saved'].hidden, false, 'confirm-export-saved control appears after download trigger (Sol New M3)');
  uiNoopDl.buttons['confirm-export-saved'].clickUntrusted();
  assert.equal(uiNoopDl.buttons['discard-quarantine'].hidden, true, 'untrusted confirm-export-saved click MUST NOT unlock Discard (Sol New M3)');
  uiNoopDl.buttons['confirm-export-saved'].clickTrusted();
  assert.equal(uiNoopDl.buttons['discard-quarantine'].hidden, false, 'trusted confirm-export-saved click unlocks Discard Quarantine (Sol New M3)');
  assert.equal(uiNoopDl.buttons['discard-quarantine'].disabled, false);
  assert.equal(uiNoopDl.buttons['confirm-export-saved'].hidden, true);
  const domNoSink = makeMockDom();
  const noSinkEvents = [];
  const uiNoSink = mountRecoveryControls(domNoSink, domNoSink.root, brM2, (act, res, err) => noSinkEvents.push({ act, ok: Boolean(res?.ok), err: err?.message || '' }), { urlApi: null });
  uiNoSink.buttons['export-quarantine'].clickTrusted();
  await new Promise((r) => setTimeout(r, 20));
  assert.equal(noSinkEvents[0]?.ok, false, 'export without download channel or onExport sink must fail closed');
  assert.equal(uiNoSink.buttons['discard-quarantine'].hidden, true, 'failed export delivery must keep discard-quarantine disabled');
  // Sol New M3 (R6): Async pending onExport Promise must keep Discard disabled while pending AND if it resolves false.
  const domAsyncFalse = makeMockDom();
  let resolveExportFalse;
  const asyncFalseEvs = [];
  const uiAsyncFalse = mountRecoveryControls(domAsyncFalse, domAsyncFalse.root, brM2, (act, res, err) => asyncFalseEvs.push({ act, ok: Boolean(res?.ok), err: err?.message || '' }), {
    urlApi: null, onExport: () => new Promise((r) => { resolveExportFalse = r; }),
  });
  uiAsyncFalse.buttons['export-quarantine'].clickTrusted();
  await new Promise((r) => setTimeout(r, 20));
  assert.equal(uiAsyncFalse.buttons['discard-quarantine'].hidden, true, 'Discard must stay hidden while async onExport Promise is pending (Sol New M3)');
  assert.equal(uiAsyncFalse.buttons['discard-quarantine'].disabled, true, 'Discard must stay disabled while async onExport Promise is pending (Sol New M3)');
  resolveExportFalse(false);
  await new Promise((r) => setTimeout(r, 20));
  assert.equal(asyncFalseEvs[0]?.ok, false, 'onExport resolving false must reject delivery');
  assert.equal(uiAsyncFalse.buttons['discard-quarantine'].hidden, true, 'Discard must stay hidden after async onExport resolves false (Sol New M3)');
  assert.equal(uiAsyncFalse.buttons['discard-quarantine'].disabled, true, 'Discard must stay disabled after async onExport resolves false (Sol New M3)');
  // Async onExport resolving true after inspecting exact quarantined bytes enables Discard.
  const dom = makeMockDom();
  const recEvents = [], deliveredExports = [];
  let resolveExportTrue;
  const ui = mountRecoveryControls(dom, dom.root, brM2, (act, res, err) => recEvents.push({ act, ok: Boolean(res?.ok), err: err?.message || '' }), {
    urlApi: null,
    onExport: (payload) => new Promise((r) => { deliveredExports.push(payload); resolveExportTrue = r; }),
  });
  assert.equal(ui.buttons['export-quarantine'].hidden, false, 'quarantined phase shows export-quarantine control');
  assert.equal(ui.buttons['discard-quarantine'].hidden, true, 'discard-quarantine hidden until export succeeds');
  assert.equal(ui.buttons['confirm-intent'].hidden, true);
  // Tamper check on Memory backend: altering stored bytes before export must fail ERR_CAS (Sol M5).
  const savedRec = memBe._record.bytes.slice();
  memBe._record.bytes[0] ^= 0xff;
  await assert.rejects(() => brM2.exportQuarantinedStore({ type: 'click', isTrusted: true, target: ui.buttons['export-quarantine'] }), /ERR_CAS/);
  memBe._record.bytes = savedRec;
  // Trigger export -> stays disabled while async confirm pending -> resolves true after exact byte check -> enables discard -> trigger discard.
  ui.buttons['export-quarantine'].clickTrusted();
  await new Promise((r) => setTimeout(r, 20));
  assert.equal(deliveredExports.length, 1, 'operator export sink must receive the exported bundle');
  assert.equal(Buffer.compare(deliveredExports[0].bytes, savedRec), 0, 'operator must receive exact quarantined store bytes before discard unlocks');
  assert.equal(ui.buttons['discard-quarantine'].hidden, true, 'Discard stays hidden until async onExport resolves true');
  resolveExportTrue(true);
  await new Promise((r) => setTimeout(r, 20));
  assert.equal(recEvents[0]?.act, 'export-quarantine'); assert.equal(recEvents[0]?.ok, true);
  assert.ok(ui.lastExport && ui.lastExport.bytes.byteLength === savedRec.byteLength && ui.lastExport.sha256.length === 64, 'controller retains verified export bundle');
  assert.equal(ui.buttons['discard-quarantine'].hidden, false, 'confirmed export enables discard-quarantine control');
  ui.buttons['discard-quarantine'].clickTrusted();
  await new Promise((r) => setTimeout(r, 20));
  assert.equal(recEvents[1]?.act, 'discard-quarantine'); assert.equal(recEvents[1]?.ok, true);
  assert.equal(ui.lastExport, null, 'discard clears retained export reference');
  assert.equal(memBe._record, null, 'Memory quarantined store deleted after export + discard via host recovery controls');
  await brM2.close();
  console.log('[PASS] Node E2E 5b: pagehide during save, close-between-fence-writes/restore, live Files New (kbd+ptr+reload), host recovery controls & Memory/IDB export identity');
}

// E2E 6: Peak linear memory stays under 64 MiB across a 1 MiB seed/persist, a 64 KiB put request, and a durable put.
async function testPeakMemory() {
  const { k, shim } = await bootLiveKernel(1000);
  const br = mkBridge(k, new OpfsPersistBackend('mem.img', makeMockOpfsStorage().storage, { desktopMeta: true }));
  await br.restoreOrSeedPersist(1100, { usableBytes: 1048576 });
  unlockLive(shim, 1200);
  // A full 64 KiB put exceeds the pinned 48 KiB Space quota (refused ERR_QUOTA after decoding); a 40 KiB put commits.
  const big = k.execAppFs('files', 1, 'afs_put', {
    space_id: 2, type_bit: 32, req_cls: 3, req_sinks: 7, label: 'big.md', tags: [], payload_hex: '61'.repeat(65536) }, { nowMs: 1205 });
  assert.equal(big.body.code, 'ERR_QUOTA');
  const put = await br.runMutatingOp(() => k.execAppFs('files', 2, 'afs_put', {
    space_id: 2, type_bit: 32, req_cls: 3, req_sinks: 7, label: 'big2.md', tags: [], payload_hex: '61'.repeat(40960) }, { nowMs: 1210 }).body);
  assert.equal(put.ok, true, `40 KiB put failed: ${put.code} ${put.detail || ''}`);
  const peak = k.e.memory.buffer.byteLength;
  assert.ok(peak <= 64 * 1048576, `peak linear memory ${peak} B exceeds 64 MiB`);
  await br.close();
  console.log(`[PASS] Node E2E 6: 1 MiB seed/persist + 64 KiB request + 40 KiB put peak linear memory ${peak} B <= 64 MiB`);
}

// Locate Playwright (env override or repo node_modules), or null.
function findPlaywright() {
  const req = createRequire(import.meta.url);
  for (const c of [process.env.PLAYWRIGHT_CORE_PATH, path.join(REPO_ROOT, 'node_modules', 'playwright-core'), path.join(REPO_ROOT, 'node_modules', 'playwright')].filter(Boolean)) {
    if (fs.existsSync(c)) { try { return req(c); } catch (_) {} }
  }
  return null;
}

// Synthesized same-origin probe modules: main-thread strict IDB + Web Lock, and a Dedicated Worker OPFS SyncAccessHandle backend.
const PROBE_MJS = `import { IdbPersistBackend } from '/examples/alien_os/web_fs_persist.mjs';
import { DesktopFsBridge } from '/examples/alien_os/desktop/web/desktop_fs_bridge.mjs';
const U = '0123456789abcdef0123456789abcdef';
const idb = () => new IdbPersistBackend({ dbName: 'aos-probe', storeName: 's', key: 'k', desktopMeta: true });
window.__idbWrite = async () => { const be = idb();
  const r0 = await be.save(new Uint8Array(64).fill(0x11), 1, { expectedWriteGen: 0, storeUuid: U, clearIntent: true });
  const r = await be.beginWriteIntent({ expectedWriteGen: r0.writeGen, storeUuid: U, bootId: 1 });
  let cas = ''; try { await be.save(new Uint8Array(64).fill(0x99), 2, { expectedWriteGen: 0, storeUuid: U, clearIntent: true }); } catch (e) { cas = String(e.message).slice(0, 7); }
  const afterAbort = await be.loadCandidates();
  const r2 = await be.save(new Uint8Array(64).fill(0x22), 2, { expectedWriteGen: r.writeGen, storeUuid: U, quarantined: false, clearIntent: false });
  return { wg: r2.writeGen, cas, intentWg: r.writeGen, afterAbortWg: afterAbort.meta?.writeGen, afterAbortByte: afterAbort.candidates?.[0]?.bytes?.[0] }; };
window.__idbRead = async () => { const lc = await idb().loadCandidates(); return { status: lc.status, wg: lc.meta?.writeGen, intent: lc.meta?.intentActive, firstByte: lc.candidates?.[0]?.bytes?.[0] }; };
window.__holdLock = () => new Promise((res) => navigator.locks.request('alien-os-desktop-fs-writer', { ifAvailable: true }, (l) => { res(Boolean(l)); return new Promise(() => {}); }));
window.__bridgeBusy = async () => { try { await new DesktopFsBridge({ execHostCtrl: () => ({ ok: false }) }, { backend: idb() }).restoreOrSeedPersist(1000); return 'resolved'; } catch (e) { return String(e.message); } };
window.__opfsWorker = () => new Promise((res) => { const w = new Worker('/fsprobe_worker.mjs', { type: 'module' }); w.onmessage = (ev) => { res(ev.data); w.terminate(); }; w.onerror = (e) => res({ error: String(e.message) }); });`;
const PROBE_WORKER = `import { OpfsPersistBackend } from '/examples/alien_os/web_fs_persist.mjs';
const U = '0123456789abcdef0123456789abcdef';
(async () => { const out = {}; try {
  const root = await navigator.storage.getDirectory();
  for (const n of ['w.img.a', 'w.img.b', 'w.img.meta.a', 'w.img.meta.b']) { try { await root.removeEntry(n); } catch (_) {} }
  const a = new OpfsPersistBackend('w.img', { desktopMeta: true });
  let r = await a.save(new Uint8Array(4096).fill(1), 1, { expectedWriteGen: 0, storeUuid: U, clearIntent: true });
  r = await a.save(new Uint8Array(4096).fill(2), 2, { expectedWriteGen: r.writeGen, storeUuid: U, clearIntent: true });
  const b = new OpfsPersistBackend('w.img', { desktopMeta: true });
  try { await b.loadCandidates(); out.busy = 'none'; } catch (e) { out.busy = String(e.message).slice(0, 8); }
  const lc0 = await a.loadCandidates(); out.cands = lc0.candidates.length; out.active = a.getState().activeSlot;
  await a.markQuarantined({ expectedWriteGen: r.writeGen, storeUuid: U, bootId: 2 }); await a.close();
  const fh = await root.getFileHandle('w.img.' + out.active); const h = await fh.createSyncAccessHandle();
  const buf = new Uint8Array(1); h.read(buf, { at: 40 }); buf[0] ^= 255; h.write(buf, { at: 40 }); h.flush(); h.close();
  const c = new OpfsPersistBackend('w.img', { desktopMeta: true }); const lc = await c.loadCandidates(); await c.close();
  Object.assign(out, { status: lc.status, left: lc.candidates.length, firstByte: lc.candidates[0]?.bytes[0], quarantined: lc.meta?.quarantined });
} catch (e) { out.error = String(e && e.message); } postMessage(out); })();`;

// Real-browser persistence gate (Chromium): strict IDB CAS + write-ahead intent + reload durability, cross-tab Web Lock ERR_BUSY,
// and Dedicated Worker OPFS (SyncAccessHandle session fence, A/B torn-slot fallback, quarantine sidecar). Fails closed with --require-browser.
async function testRealBrowserPersistence() {
  const pw = findPlaywright();
  const skip = (why) => {
    if (REQUIRE_BROWSER) throw new Error(`real-browser persistence gate required but ${why}`);
    console.log(`[SKIP] REAL-BROWSER PERSISTENCE GATE: ${why}`);
    return false;
  };
  if (!pw) return skip('playwright-core / Chromium not installed');
  const server = http.createServer((req, res) => {
    const u = (req.url || '/').split('?')[0];
    const send = (type, body) => { res.writeHead(200, { 'Content-Type': type }); res.end(body); };
    if (u === '/fsprobe.html') return send('text/html; charset=utf-8', '<!doctype html><script type="module" src="/fsprobe.mjs"></script>');
    if (u === '/fsprobe.mjs') return send('application/javascript', PROBE_MJS);
    if (u === '/fsprobe_worker.mjs') return send('application/javascript', PROBE_WORKER);
    const full = path.join(REPO_ROOT, u);
    if (!u.startsWith('/examples/alien_os/') || !full.startsWith(REPO_ROOT) || !fs.existsSync(full)) { res.writeHead(404); res.end(); return; }
    send('application/javascript; charset=utf-8', fs.readFileSync(full));
  });
  await new Promise((r) => server.listen(0, '127.0.0.1', r));
  const base = `http://127.0.0.1:${server.address().port}`;
  let browser = null;
  try {
    try { browser = await pw.chromium.launch({ headless: true, args: ['--no-sandbox'] }); } catch (e) { return skip(`Chromium launch failed (${String(e.message).slice(0, 60)})`); }
    const ctx = await browser.newContext();
    const p1 = await ctx.newPage();
    await p1.goto(`${base}/fsprobe.html`);
    await p1.waitForFunction(() => typeof window.__idbWrite === 'function');
    const w = await p1.evaluate(() => window.__idbWrite());
    assert.equal(w.cas, 'ERR_CAS', 'stale IDB writer aborted by the in-transaction writeGen CAS');
    assert.equal(w.afterAbortWg, w.intentWg, 'CAS abort must leave writeGen completely unchanged');
    assert.equal(w.afterAbortByte, 0x11, 'CAS abort must leave stored image bytes completely unchanged');
    await p1.reload();
    await p1.waitForFunction(() => typeof window.__idbRead === 'function');
    const r = await p1.evaluate(() => window.__idbRead());
    assert.deepEqual(r, { status: 'ok', wg: w.wg, intent: true, firstByte: 0x22 }, 'strict IDB record + armed intent survive reload');
    assert.equal(await p1.evaluate(() => window.__holdLock()), true);
    const p2 = await ctx.newPage();
    await p2.goto(`${base}/fsprobe.html`);
    await p2.waitForFunction(() => typeof window.__bridgeBusy === 'function');
    assert.match(await p2.evaluate(() => window.__bridgeBusy()), /ERR_BUSY/, 'second tab refused while the first holds the writer lock');
    const o = await p1.evaluate(() => window.__opfsWorker());
    assert.equal(o.error, undefined, `OPFS worker probe failed: ${o.error}`);
    assert.match(o.busy, /ERR_BUSY/, 'session-held SyncAccessHandles fence a second backend');
    assert.equal(o.cands, 2);
    assert.equal(o.status, 'ok');
    assert.equal(o.left, 1, 'torn newest OPFS slot dropped by CRC-32C');
    assert.equal(o.firstByte, 1, 'older intact slot survives');
    assert.equal(o.quarantined, true, 'quarantine sidecar persisted');
    console.log('[PASS] REAL-BROWSER PERSISTENCE GATE (Chromium): strict IDB CAS/intent/reload, cross-tab Web Lock ERR_BUSY, Worker OPFS session fence + A/B torn slot + quarantine sidecar');
    return true;
  } finally {
    if (browser) await browser.close();
    server.close();
  }
}

// Minimal DOM stub for headless Node testing of mountFsLabPanel (trusted/untrusted clicks, 600ms delay, fences).
function makeMiniDom() {
  const mkNode = (tag) => {
    const node = {
      tagName: tag.toUpperCase(), className: '', textContent: '', value: '', placeholder: '', type: '',
      disabled: false, hidden: false, dataset: {}, children: [], _listeners: new Map(), ownerDocument: null,
      setAttribute(k, v) { this[k] = v; },
      appendChild(c) { this.children.push(c); return c; },
      append(...cs) { for (const c of cs) this.children.push(c); },
      replaceChildren(...cs) { this.children = [...cs]; },
      addEventListener(ev, fn) { if (!this._listeners.has(ev)) this._listeners.set(ev, []); this._listeners.get(ev).push(fn); },
      dispatch(evName, evObj = {}) { for (const fn of (this._listeners.get(evName) || [])) fn(evObj); },
    };
    return node;
  };
  const doc = {
    _listeners: new Map(),
    createElement(tag) { const n = mkNode(tag); n.ownerDocument = doc; return n; },
    addEventListener(ev, fn) { if (!this._listeners.has(ev)) this._listeners.set(ev, []); this._listeners.get(ev).push(fn); },
    dispatch(evName, evObj = {}) { for (const fn of (this._listeners.get(evName) || [])) fn(evObj); },
  };
  return doc;
}
function findButtons(root, pred, out = []) {
  if (root.tagName === 'BUTTON' && pred(root)) out.push(root);
  for (const c of (root.children || [])) findButtons(c, pred, out);
  return out;
}

// E2E 7 (Track 4 afs-live-sync-ui): Zero-sink gate, CoW snapshot/delete/rollback + cold reload,
// 3 paused-beginWriteIntent execution-fence tests (lock->unlock, UI-only fence, confirm expiry),
// Space 1 slot-revoke cache-retirement, Space 2 slot-revoke ephemerality across durable write + reload,
// Space 2 durable 3:FENCE revoke + rollback non-reversal + reload, and lazy alien_fs_sync.wasm
// (0-fetch before Tab 3, CID tamper, extra-export reject, -3n/0n post-compute atomicity, 4 exact probes, reset).
async function testTrack4FsLabAndSyncWasm() {
  // 1. Static zero-DOM-sink & LOC checks on both new JS modules
  const brSrc = fs.readFileSync(path.join(REPO_ROOT, 'examples/alien_os/desktop/web/desktop_fs_sync_bridge.mjs'), 'utf8');
  const uiSrc = fs.readFileSync(path.join(REPO_ROOT, 'examples/alien_os/desktop/web/desktop_fs_lab_ui.mjs'), 'utf8');
  assert.ok(brSrc.split('\n').length <= 245, `desktop_fs_sync_bridge.mjs LOC ${brSrc.split('\n').length} > 245`);
  for (const [nm, src] of [['desktop_fs_sync_bridge.mjs', brSrc], ['desktop_fs_lab_ui.mjs', uiSrc]]) {
    assert.ok(!/(\.(innerHTML|outerHTML|insertAdjacentHTML)|document\.write|\beval\s*\(|\bnew\s+Function\s*\()/.test(src), `forbidden DOM/eval sink in ${nm}`);
  }

  // 2. CoW Snapshot -> Delete -> Time-Travel Rollback -> Cold Reload persistence
  const be1 = new MemoryPersistBackend({ desktopMeta: true });
  let { k, shim } = await bootLiveKernel(2000);
  await shim.restoreFsPersistence(2100, { backend: be1, requireWebLock: false });
  unlockLive(shim, 2200);
  const putR = await shim.mutateFs(() => shim._afs('shim:files', 'afs_put', {
    space_id: 2, type_bit: 32, req_cls: 3, req_sinks: 7, label: 'tt.md', tags: ['v2'], payload_hex: '68656c6c6f',
  }));
  assert.equal(putR.ok, true);
  const snapR = await shim.mutateFs(() => shim._afs('shim:files', 'afs_snapshot', { space_id: 2, name: 'before-del' }));
  assert.equal(snapR.ok, true);
  const delR = await shim.mutateFs(() => shim._afs('shim:files', 'afs_delete', { space_id: 2, obj_id: putR.obj_id }));
  assert.equal(delR.ok, true);
  const qGone = shim._afs('shim:files', 'afs_query', { space_id: 2, limit: 32 });
  assert.ok(!qGone.rows.some((r) => r.label === 'tt.md'), 'deleted object must be absent before rollback');
  const rbR = await shim.mutateFs(() => shim._afs('shim:files', 'afs_rollback', { space_id: 2, snap_id: snapR.snap_id }));
  assert.equal(rbR.ok, true);
  const qBack = shim._afs('shim:files', 'afs_query', { space_id: 2, limit: 32 });
  assert.ok(qBack.rows.some((r) => r.label === 'tt.md'), 'rollback must resurrect deleted object');
  await shim.destroy();
  // Cold reload verifies rollback survived durability
  ({ k, shim } = await bootLiveKernel(3000));
  await shim.restoreFsPersistence(3100, { backend: be1, requireWebLock: false });
  unlockLive(shim, 3200);
  const qReload = shim._afs('shim:files', 'afs_query', { space_id: 2, limit: 32 });
  assert.ok(qReload.rows.some((r) => r.label === 'tt.md'), 'rolled-back object must survive cold reload');

  // 3. Space 1 slot-revoke cache retirement (AlienFiles open -> drops _liveRows immediately)
  const itemsBefore = shim._fileItems();
  assert.ok(itemsBefore.length >= 1, 'Space 1 AlienFiles should have seeded objects');
  const insp1 = shim._afs('shim:inspector', 'afs_inspect_caps', { cap_offset: 0, cap_limit: 64, snap_offset: 0, snap_limit: 16 });
  const sp1Slot = insp1.caps.find((c) => c.owner_dom === 3 && c.space_id === 1 && c.active);
  assert.ok(sp1Slot, 'Space 1 dom=3 working slot must exist');
  const armS1 = k.execHostCtrl({ op: 'host_fs_confirm_begin', action: 'revoke_slot', space_id: 1, target_slot: sp1Slot.slot_id, now_ms: shim._nextHostNowMs() });
  assert.equal(armS1.ok, true);
  const revS1 = k.execHostCtrl({ op: 'host_fs_revoke_slot', space_id: 1, target_slot: sp1Slot.slot_id, confirm_token: armS1.confirm_token, now_ms: shim._nextHostNowMs() });
  assert.equal(revS1.ok, true);
  shim.bumpUiFence('fs_revoke_slot');
  assert.deepEqual(shim._fileItems(), [], 'AlienFiles cached Space 1 rows must immediately retire after slot revoke');
  assert.equal(shim._afs('shim:files', 'afs_query', { space_id: 1, limit: 1 }).code, 'ERR_RIGHTS');
  await shim.destroy();

  // 4. Space 2 boot-local slot-revoke ephemerality across durable write on Space 1 + cold reload
  ({ k, shim } = await bootLiveKernel(4000));
  await shim.restoreFsPersistence(4100, { backend: be1, requireWebLock: false });
  unlockLive(shim, 4200);
  const insp2 = shim._afs('shim:inspector', 'afs_inspect_caps', { cap_offset: 0, cap_limit: 64, snap_offset: 0, snap_limit: 16 });
  const sp2Slot = insp2.caps.find((c) => c.owner_dom === 3 && c.space_id === 2 && c.active);
  assert.ok(sp2Slot, 'Space 2 dom=3 slot must be active after cold reload');
  const armS2 = k.execHostCtrl({ op: 'host_fs_confirm_begin', action: 'revoke_slot', space_id: 2, target_slot: sp2Slot.slot_id, now_ms: shim._nextHostNowMs() });
  const revS2 = k.execHostCtrl({ op: 'host_fs_revoke_slot', space_id: 2, target_slot: sp2Slot.slot_id, confirm_token: armS2.confirm_token, now_ms: shim._nextHostNowMs() });
  assert.equal(revS2.ok, true);
  assert.equal(shim._afs('shim:files', 'afs_query', { space_id: 2, limit: 1 }).code, 'ERR_RIGHTS');
  // Durable write on Space 1 persists image after Space 2 slot revocation
  const sp1Put = await shim.mutateFs(() => shim._afs('shim:files', 'afs_put', {
    space_id: 1, type_bit: 1, req_cls: 3, req_sinks: 7, label: 'persist_other.txt', tags: ['p'], payload_hex: '6f6b',
  }));
  assert.equal(sp1Put.ok, true);
  await shim.destroy();
  // Cold reload must re-mint Space 2 working slot cleanly (CapTable is ephemeral / boot-local!)
  ({ k, shim } = await bootLiveKernel(5000));
  await shim.restoreFsPersistence(5100, { backend: be1, requireWebLock: false });
  unlockLive(shim, 5200);
  assert.equal(shim._afs('shim:files', 'afs_query', { space_id: 2, limit: 1 }).ok, true, 'Space 2 boot-local slot revoke must restore after cold reload');

  // 5. Three paused-beginWriteIntent execution-time fencing tests (lock->unlock, UI-only fence, confirm expiry) + untrusted click & 600ms delay!
  const bePause = new MemoryPersistBackend({ desktopMeta: true });
  let pauseRelease = null, pauseArmed = null;
  const origBegin = bePause.beginWriteIntent.bind(bePause);
  bePause.beginWriteIntent = async (opts) => {
    const r = await origBegin(opts);
    if (pauseArmed) { const gate = pauseArmed; pauseArmed = null; await gate; }
    return r;
  };
  await shim.destroy();
  ({ k, shim } = await bootLiveKernel(6000));
  await shim.restoreFsPersistence(6100, { backend: bePause, requireWebLock: false });
  unlockLive(shim, 6200);
  const doc = makeMiniDom();
  const panel = doc.createElement('section');
  let fetchCount = 0;
  const syncPath = path.join(path.dirname(WASM_PATH), 'alien_fs_sync.wasm');
  let syncWasmBytes;
  if (fs.existsSync(syncPath)) {
    syncWasmBytes = new Uint8Array(fs.readFileSync(syncPath));
  } else {
    const tmpW = path.join('/tmp', `e2e_fs_sync_${process.pid}.wasm`);
    execFileSync(path.join(REPO_ROOT, 'build/alien'), [
      '--target', 'wasm32-web', '--lib', '-O1', '--wasm-compact', '--wasm-strip', '--wasm-no-eh',
      '--wasm-min-pages', '32', '--wasm-max-pages', '512', '--lib-dir', path.join(REPO_ROOT, 'lib'),
      '--file', path.join(REPO_ROOT, 'examples/alien_os/desktop/fs_sync_wasm.aln'), '--out-obj', tmpW,
    ]);
    syncWasmBytes = new Uint8Array(fs.readFileSync(tmpW));
    fs.unlinkSync(tmpW);
  }
  const syncCid = crypto.createHash('sha256').update(syncWasmBytes).digest('hex');
  const fsSync = new AlienFsSyncBridge({
    manifest: { fs_sync: { file: 'alien_fs_sync.wasm', cid: syncCid } },
    testHarness: true,
    fetchFn: function (u) {
      // Safari/WebKit regression: Window.fetch throws if called with `this === AlienFsSyncBridge`!
      assert.notEqual(this, fsSync, 'fetchFn must never be called with AlienFsSyncBridge as `this` (Safari Window.fetch)');
      fetchCount++;
      return Promise.resolve({ ok: true, arrayBuffer: async () => syncWasmBytes.buffer.slice(syncWasmBytes.byteOffset, syncWasmBytes.byteOffset + syncWasmBytes.byteLength) });
    },
  });
  fsSync.setAuthEpoch(shim.authEpoch);
  const ctrl = mountFsLabPanel(panel, shim, fsSync, {});
  assert.equal(fetchCount, 0, 'cold mount + Tab 1 must perform ZERO fetches of alien_fs_sync.wasm');

  // Untrusted click must be dropped and counted
  const dropBefore = shim.input.droppedUntrusted;
  const putBtn0 = findButtons(panel, (b) => b.textContent === '+ Put File')[0];
  putBtn0.dispatch('click', { isTrusted: false });
  assert.equal(shim.input.droppedUntrusted, dropBefore + 1, 'untrusted click must be dropped');

  // (5a) Paused beginWriteIntent + lock -> unlock (authEpoch advance) -> zero mutation, NOT poisoned!
  const countBefore5a = shim._afs('shim:files', 'afs_query', { space_id: 2, limit: 32 }).total_matched;
  pauseArmed = new Promise((r) => { pauseRelease = r; });
  putBtn0.dispatch('click', { isTrusted: true });
  await new Promise((r) => setTimeout(r, 15));
  shim.authEpoch++; // simulates lock -> unlock session generation advance
  pauseRelease();
  await new Promise((r) => setTimeout(r, 30));
  assert.equal(k.execHostCtrl({ op: 'host_fs_status' }).mount_phase, 'writable', '5a stale lock->unlock must clear write intent without poisoning');
  assert.equal(shim._afs('shim:files', 'afs_query', { space_id: 2, limit: 32 }).total_matched, countBefore5a, '5a must commit zero kernel mutation');
  assert.equal(panel.children.length, 0, '5a lock-fence cleanup must clear drawer DOM behind lock screen');
  ctrl.refresh(); // simulates reopening drawer after re-unlock

  // Switch to Tab 2 (Revoke & Caps): STILL 0 fetches of alien_fs_sync.wasm!
  findButtons(panel, (b) => b.textContent === 'Revoke & Caps')[0].dispatch('click', { isTrusted: true });
  assert.equal(fetchCount, 0, 'Tab 2 must still perform ZERO fetches of alien_fs_sync.wasm');

  // Arm Space 2 revoke -> verify 600ms ghost-tap guard blocks immediate click
  const armBtns = findButtons(panel, (b) => b.textContent === 'Arm Space Revoke');
  armBtns[1].dispatch('click', { isTrusted: true });
  let cfBtn = findButtons(panel, (b) => b.dataset.alienConfirm === 'revoke-space')[0];
  assert.equal(cfBtn.disabled, true, 'confirm button must start disabled for 600 ms ghost-tap guard');
  cfBtn.dispatch('click', { isTrusted: true }); // handler enforces 600ms even if invoked directly
  assert.equal(shim._afs('shim:files', 'afs_query', { space_id: 2, limit: 1 }).ok, true, '600ms handler guard must prevent premature revoke');

  // (5b) Wait 650ms, pause beginWriteIntent, trigger UI-only fence (uiGen advance, authEpoch unchanged!) -> zero revoke, NOT poisoned!
  await new Promise((r) => setTimeout(r, 660));
  cfBtn = findButtons(panel, (b) => b.dataset.alienConfirm === 'revoke-space')[0];
  assert.equal(cfBtn.disabled, false);
  pauseArmed = new Promise((r) => { pauseRelease = r; });
  cfBtn.dispatch('click', { isTrusted: true });
  await new Promise((r) => setTimeout(r, 15));
  ctrl.onFence('fs_mutation'); // UI-only fence: bumps uiGen WITHOUT changing authEpoch
  pauseRelease();
  await new Promise((r) => setTimeout(r, 30));
  assert.equal(k.execHostCtrl({ op: 'host_fs_status' }).mount_phase, 'writable', '5b UI-only fence must not poison mount');
  assert.equal(shim._afs('shim:files', 'afs_query', { space_id: 2, limit: 1 }).ok, true, '5b UI-only fence must prevent Space 2 revocation');

  // (5c) Paused beginWriteIntent + confirmation deadline expiry (expiresAtMs passes during pause) -> ERR_STALE, zero revoke, NOT poisoned!
  const panelExp = doc.createElement('section');
  mountFsLabPanel(panelExp, shim, fsSync, { confirmDelayMs: 20, confirmTtlMs: 80 });
  findButtons(panelExp, (b) => b.textContent === 'Revoke & Caps')[0].dispatch('click', { isTrusted: true });
  findButtons(panelExp, (b) => b.textContent === 'Arm Space Revoke')[1].dispatch('click', { isTrusted: true });
  await new Promise((r) => setTimeout(r, 30));
  pauseArmed = new Promise((r) => { pauseRelease = r; });
  findButtons(panelExp, (b) => b.dataset.alienConfirm === 'revoke-space')[0].dispatch('click', { isTrusted: true });
  await new Promise((r) => setTimeout(r, 75)); // expiresAtMs (80ms) passes while paused in beginWriteIntent!
  pauseRelease();
  await new Promise((r) => setTimeout(r, 30));
  assert.equal(k.execHostCtrl({ op: 'host_fs_status' }).mount_phase, 'writable', '5c paused expiry must not poison mount');
  assert.equal(shim._afs('shim:files', 'afs_query', { space_id: 2, limit: 1 }).ok, true, '5c expired confirm inside queued callback must NOT revoke Space 2');

  // (5d) Durable Space 2 3:FENCE revocation via UI + rollback non-reversal + cold reload!
  const snapPreRev = await shim.mutateFs(() => shim._afs('shim:files', 'afs_snapshot', { space_id: 2, name: 'pre-revoke' }));
  assert.equal(snapPreRev.ok, true);
  const fencePre = k.execHostCtrl({ op: 'host_fs_status' }).fence_seq;
  findButtons(panel, (b) => b.textContent === 'Arm Space Revoke')[1].dispatch('click', { isTrusted: true });
  await new Promise((r) => setTimeout(r, 660));
  findButtons(panel, (b) => b.dataset.alienConfirm === 'revoke-space')[0].dispatch('click', { isTrusted: true });
  await new Promise((r) => setTimeout(r, 15));
  await shim.fsBridge.runSerialized(() => {}); // deterministically wait for durable write + receipt!
  assert.ok(k.execHostCtrl({ op: 'host_fs_status' }).fence_seq > fencePre, 'durable Space revoke must bump fence_seq');
  assert.equal(shim._afs('shim:files', 'afs_query', { space_id: 2, limit: 1 }).code, 'ERR_RIGHTS');
  assert.equal(shim._afs('shim:files', 'afs_rollback', { space_id: 2, snap_id: snapPreRev.snap_id }).code, 'ERR_RIGHTS', 'rollback MUST NOT undo 3:FENCE Space revocation');
  await shim.destroy();
  // Cold reload confirms durable Space 2 revocation persists!
  ({ k, shim } = await bootLiveKernel(7000));
  await shim.restoreFsPersistence(7100, { backend: bePause, requireWebLock: false });
  unlockLive(shim, 7200);
  const inspAfter = shim._afs('shim:inspector', 'afs_inspect_caps', { cap_offset: 0, cap_limit: 64, snap_offset: 0, snap_limit: 16 });
  assert.equal(inspAfter.spaces.find((s) => s.space_id === 2).op_revoked, true, 'durable Space 2 revocation must survive cold reload');
  await shim.destroy();

  // 6. Lazy alien_fs_sync.wasm: CID tamper, extra-export reject, sentinels, -3n/0n post-compute atomicity, 4 exact probes, reset
  const badBytes = syncWasmBytes.slice(); badBytes[12] ^= 1;
  const badBridge = new AlienFsSyncBridge({
    manifest: { fs_sync: { file: 'alien_fs_sync.wasm', cid: syncCid } },
    fetchFn: async () => ({ ok: true, arrayBuffer: async () => badBytes.buffer }),
  });
  await assert.rejects(() => badBridge.ensureLoaded(), /ERR_CORRUPT/, 'tampered alien_fs_sync.wasm SHA-256 must fail closed');
  // N2 regression: execCmd resolves with structured {ok:false, code:'ERR_CORRUPT'} instead of rejecting on load failure!
  const rBadExec = await badBridge.execCmd({ op: 'init' });
  assert.equal(rBadExec.ok, false, 'N2: execCmd must resolve to structured error on tampered Wasm');
  assert.equal(rBadExec.code, 'ERR_CORRUPT');
  // Extra-export Wasm module (minimal valid 0-import module with 1 memory + 1 unexpected export "evil")
  const extraModBytes = new Uint8Array([0x00, 0x61, 0x73, 0x6d, 0x01, 0x00, 0x00, 0x00, 0x05, 0x03, 0x01, 0x00, 0x01, 0x07, 0x08, 0x01, 0x04, 0x65, 0x76, 0x69, 0x6c, 0x02, 0x00]);
  const extraCid = crypto.createHash('sha256').update(extraModBytes).digest('hex');
  const extraBridge = new AlienFsSyncBridge({
    manifest: { fs_sync: { file: 'alien_fs_sync.wasm', cid: extraCid } },
    fetchFn: async () => ({ ok: true, arrayBuffer: async () => extraModBytes.buffer }),
  });
  await assert.rejects(() => extraBridge.ensureLoaded(), /ERR_CORRUPT/, 'extra/mismatched export set must fail closed');
  // Negative sentinel mapping
  assert.equal(mapWasmSentinel(-1n).code, 'ERR_ARG');
  assert.equal(mapWasmSentinel(-3n).code, 'ERR_SIZE');
  assert.equal(mapWasmSentinel(-4n).code, 'ERR_NOMEM');

  // Full live 2-node sync via AlienFsSyncBridge (fetch happens now!)
  const rInit = await fsSync.initDemo();
  assert.equal(fetchCount, 1, 'alien_fs_sync.wasm must be fetched once lazily on first sync use');
  assert.equal(rInit.ok, true);
  assert.equal(rInit.node_a.obj_count, 3);
  assert.equal(rInit.node_b.obj_count, 0);

  // Deterministic post-compute guest-side reply-failure atomicity (raw BigInt === -3n and === 0n!)
  const rawE = fsSync.rawExports;
  const atomicReq = new TextEncoder().encode(JSON.stringify({ op: 'put_a', label: 'atomic.md', text: 'hello', syncable: true, max_resp_bytes: 16 }));
  const aPtr = Number(rawE.fs_sync_req_ptr(BigInt(atomicReq.byteLength)));
  new Uint8Array(rawE.memory.buffer, aPtr, atomicReq.byteLength).set(atomicReq);
  assert.equal(rawE.fs_sync_cmd(BigInt(atomicReq.byteLength)), -3n, 'post-compute tight max_resp_bytes MUST return raw -3n');
  assert.equal(rawE.fs_sync_resp_len(), 0n, 'failed fs_sync_cmd MUST leave fs_sync_resp_len() === 0n');
  const stAfterAtom = await fsSync.fetchState();
  assert.equal(stAfterAtom.node_a.obj_count, 3, 'failed post-compute reply must leave Node A obj_count unchanged');
  assert.ok(!stAfterAtom.node_a.objects.some((o) => o.label === 'atomic.md'), 'atomic.md must be ABSENT after -3n reply failure');
  // Retry exact same put_a without tight cap -> commits cleanly!
  const rPutOk = await fsSync.putNodeA('atomic.md', 'hello', true);
  assert.equal(rPutOk.ok, true);
  assert.ok(rPutOk.node_a.objects.some((o) => o.label === 'atomic.md'));

  // Multi-chunk Round 1 -> separated import/ACK -> Round 2 partial CID reuse -> tombstone -> 4 exact probes -> onLockFence reset!
  const rExp1 = await fsSync.exportDelta();
  assert.equal(rExp1.export.nodes_sent, 1);
  assert.equal(rExp1.export.leaves_sent, 4);
  assert.equal(rExp1.export.filtered_local_only, 1);
  const rImp1 = await fsSync.importNodeB();
  assert.equal(rImp1.phase, 'applied_unacked');
  assert.equal((await fsSync.exportDelta()).code, 'ERR_PRECONDITION');
  const rAck1 = await fsSync.ackNodeA();
  assert.equal(rAck1.phase, 'idle');
  assert.equal(rAck1.outbound_acked, 3);
  const rPutR2 = await fsSync.putNodeA('r2.md', 'reuse', true);
  assert.equal(rPutR2.ok, true);
  const rExp2 = await fsSync.exportDelta();
  assert.equal(rExp2.export.cids_reused, 5, 'Round 2 must reuse all 5 existing Merkle CIDs (incl. internal node)');
  assert.equal(rExp2.export.leaves_sent, 1);
  assert.equal(rExp2.export.nodes_sent, 0);
  const probes = await fsSync.runAllAttackProbes();
  assert.equal(probes.length, 4);
  for (const p of probes) assert.equal(p.exact_match, true, `probe ${p.kind} failed exact match: ${JSON.stringify(p)}`);
  fsSync.onLockFence();
  assert.equal(rawE.fs_sync_resp_len(), 0n, 'onLockFence fs_sync_reset() must zero resp_len');
  assert.equal((await fsSync.fetchState()).ready, false, 'onLockFence fs_sync_reset() must clear sandbox state');

  // M1 regression: strictly monotonic authEpoch prevents ABA under interleaved onLockFence + setAuthEpoch!
  const ep0 = fsSync.authEpoch;
  fsSync.onLockFence(); fsSync.onLockFence();
  const epHigh = fsSync.authEpoch;
  assert.ok(epHigh >= ep0 + 2);
  fsSync.setAuthEpoch(1); // lower host value must NEVER move bridge epoch backwards!
  assert.ok(fsSync.authEpoch > epHigh, 'setAuthEpoch must be strictly monotonic (no ABA wrap-back)');

  // M2 regression: Wasm trap discards poisoned instance and next call cleanly re-instantiates from cached verified module!
  let instCount = 0;
  const trapBridge = new AlienFsSyncBridge({
    manifest: { fs_sync: { file: 'alien_fs_sync.wasm', cid: syncCid } },
    fetchFn: async () => ({ ok: true, arrayBuffer: async () => syncWasmBytes.buffer.slice(syncWasmBytes.byteOffset, syncWasmBytes.byteOffset + syncWasmBytes.byteLength) }),
    instantiateFn: async (mod) => {
      instCount++;
      const inst = await WebAssembly.instantiate(mod, {});
      if (instCount === 1) {
        return { exports: { ...inst.exports, fs_sync_cmd: () => { throw new WebAssembly.RuntimeError('simulated OOM trap'); } } };
      }
      return inst;
    },
  });
  const rTrap = await trapBridge.initDemo();
  assert.equal(rTrap.ok, false);
  assert.equal(rTrap.code, 'ERR_STATE');
  assert.equal(trapBridge.loaded, false, 'M2: Wasm trap must discard poisoned instance');
  const rRecover = await trapBridge.initDemo();
  assert.equal(rRecover.ok, true, 'M2: next call must cleanly re-instantiate from cached verified module');
  assert.equal(instCount, 2, 'M2: verified re-instantiation occurred after trap');
  assert.equal(trapBridge.loaded, true);

  // L6 regression: rawExports is hidden unless testHarness === true
  const prodBridge = new AlienFsSyncBridge({ manifest: { fs_sync: { file: 'alien_fs_sync.wasm', cid: syncCid } } });
  assert.equal(prodBridge.rawExports, null, 'L6: rawExports must be null outside testHarness');

  // Mobile Safari regression: unlock syncs watchdog_ms & 250 ms tickHost() keeps live mode alive past 1,500 ms without false lock!
  const beTick = new MemoryPersistBackend({ desktopMeta: true });
  ({ k, shim } = await bootLiveKernel(10000));
  await shim.restoreFsPersistence(10100, { backend: beTick, requireWebLock: false });
  // Simulate user taking 5 seconds on lock screen before unlocking!
  unlockLive(shim, 15200);
  // Advance 1,600 ms in 250 ms tickHost() steps (like startTickTimer(250)): must stay unlocked and afs_put must succeed!
  let simT = 15200;
  shim._nextHostNowMs = (minMs) => (shim._lastHostNowMs = Math.max(minMs || simT, shim._lastHostNowMs + 1));
  for (let i = 0; i < 7; i++) { simT += 250; const tr = shim.tickHost(); assert.equal(tr.ok, true); assert.equal(shim.locked, false); }
  simT += 50;
  const rAfterTicks = await shim.mutateFs(() => shim._afs('shim:files', 'afs_put', {
    space_id: 2, type_bit: 32, req_cls: 3, req_sinks: 7, label: 'after_idle.md', tags: ['t'], payload_hex: '6f6b',
  }));
  assert.equal(rAfterTicks.ok, true, 'live afs_put must succeed after 5s lock-screen pause + 1.75s ticked idle');
  // Genuine >1,000 ms unticked stall must STILL trigger the real kernel watchdog lock fence!
  simT += 1500;
  const rStall = shim._afs('shim:files', 'afs_query', { space_id: 2, limit: 1 });
  assert.equal(shim.locked, true, 'genuine >1000 ms unticked stall must still fire kernel watchdog lock fence');
  assert.equal(rStall, null, 'fenced delivery must drop response on watchdog lock');
  await shim.destroy();

  console.log('[PASS] Node E2E 7 (Track 4 afs-live-sync-ui): zero-sink, CoW rollback+reload, 3 paused-queue fences, Space 1/2 slot & Space 3:FENCE revoke, lazy alien_fs_sync.wasm -3n/0n atomicity, M1/M2/L6, watchdog-tick, partial CID reuse & 4 exact probes');
}

async function main() {
  if (BROWSER_ONLY) { await testRealBrowserPersistence(); return; }
  await testAbiAllowlist();
  await testPersistenceReloadAndOps();
  await testOpfsTornSlotIntentAndQuarantine();
  await testKernelFences();
  await testBridgeAndBackendHardening();
  await testPeakMemory();
  await testTrack4FsLabAndSyncWasm();
  const ran = await testRealBrowserPersistence();
  console.log(ran ? '[PASS] desktop_fs_sync_e2e: ALL Node v24 Wasm32 persistence & crash-recovery checks + real-browser persistence gate passed'
    : '[PASS] desktop_fs_sync_e2e: ALL Node v24 Wasm32 persistence & crash-recovery checks passed (real-browser gate skipped)');
}

main().catch((err) => {
  console.error('[FAIL] desktop_fs_sync_e2e:', err);
  process.exit(1);
});
