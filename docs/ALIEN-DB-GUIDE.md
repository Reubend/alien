<p>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/alien-db-banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="assets/alien-db-banner-light.svg">
    <img src="assets/alien-db-banner-light.svg" alt="AlienDB: Embedded and Distributed Verified Database" width="440">
  </picture>
</p>

# AlienDB User Guide (`db`)

**AlienDB** (`lib/db/`) is a pure-by-default, formally verified, high-performance database built directly on the Alien language, type system, compiler, Lean 4 verifier, and ACR green-actor runtime. One immutable storage core serves:

- **Embedded workloads** (in-process Linux, macOS, iOS, and Android `--lib` C-ABI native libraries with zero libc/FFI overhead for Alien callers).
- **Distributed backend workloads** (multi-process `ALNR` shard clusters over TCP / mTLS with 2PC, quorum replication and online split / merge, plus 3-process loopback TCP Raft with Tier 2 `fdatasync` WAL).
- **Unified AlienGraph entity-link workloads** (typed Objects, time-ordered Edges, `O(1)` counts, bidirectional inverses, 2-hop traversals, and opt-in SQL rendering through `db.graph_sql`).
- **Native typed network clients** (`db.acr_alnr_srv`: the binary `ALNR` v1 TCP RPC server, one `DiskDb` owner actor with WAL group commit, `OP_PIPELINE` batching, plus an `alnr-srv-dispatch` adapter for `acr_mtls` TLS listeners).
- **Multi-process distributed clusters and live streams**:
  - `db.acr_dist_alnr` + `db.acr_dist_alnr_node`: independent shard processes over loopback TCP with 2PC, quorum log shipping, online split / merge, and rolling `ADD_REPLICA` / `REMOVE_REPLICA` membership with snapshot-stream rejoin.
  - `db.acr_dist_aql_alnr` & `db.acr_dist_aql_join`: opt-in distributed AQL scan, `GROUP BY`, top-k, RRF pushdown, broadcast/co-partitioned joins, and secondary-index scatter-gather over TCP or keep-alive mTLS.
  - `db.acr_dist_stream`: exactly-once multi-shard change streams.
- **Planning and versioning** (`db.aql_opt`: a pure cost-based AQL optimizer; `db.branch`: O(1) copy-on-write database branches with time travel, diff and 3-way merge).
- **Browser, edge and mobile embedding**:
  - `db.embed_wasm`: a pure `--caps none` `wasm32` / ARM64 AQL library with `DbSnap`, B+Tree, `ColSegment`, HNSW, BM25, and reactive views.
  - `db.embed_lite_wasm`: `32.6 KiB` gzip lite profile built with native `--wasm-strip` (`33,387 B`, `10.08x` smaller than `sql.js`, `16`-page `1.0 MiB` startup).
  - `db.embed_wasm_wal`: opt-in pure WAL codec with `ADBW` v3 binary checkpoints and torn-tail replay for Wasm hosts.
- **SQL rendering for external databases and exports** (`db.sql_render` emits parameterized PostgreSQL / SQLite DDL and queries from AlienDB schemas and AQL plans; it never executes SQL).
- **Pay-for-what-you-use modularity**: a 27-module core / lite profile that never imports the 37 opt-in extensions (enforced by `tests/db/w12_lite_import_gate_test.aln`), so an app needing only tables, indexes, and a WAL ships zero vector, FTS, JSONB GIN, graph, agent-memory, or cluster code ([section 2](#pay-for-what-you-use-core-vs-opt-in-modules)).
- **Live Zero-ETL HTAP**: opt-in `db.dw_htap_delta` streams committed OLTP micro-batches and `ADBW` WAL replay into an AlienDW `DwDeltaTable`, and `db.dw_dist_htap` merges multi-shard CDC into one table so analytical queries see every commit without a rebuild ([section 8](#opt-in-live-zero-etl-htap-into-aliendw-dwdeltatable-dbdw_htap_delta)).
- **Online maintenance & encrypted backups**: opt-in `db.pager_vacuum` compacts pager files online ([section 5](#opt-in-online-vacuum-dbpager_vacuum)), and `db.backup_enc` seals `ADBE` v1 authenticated encrypted backups ([section 8](#opt-in-encrypted-backups-dbbackup_enc-adbe-v1)).
- **Extracted-code proofs & self-tested apps**: 68 Lean theorems run directly over `alien-lean` extractions of 11 shipped `lib/db` modules ([section 10](#10-formal-verification-deterministic-chaos--differential-fuzzing)), and two full applications in `examples/db/` run in CI ([section 9](#dogfooding-apps-examplesdb)).

AlienDB executes **AlienQL (AQL)** only: the native typed path (`deftable` / `defquery-*` / `deftxn`, `db.store`, the composable `db.aql` engine with `db.cidx` composite indexes, distributed AQL over live `ALNR` shards (`db.acr_dist_aql_alnr`), the `ALNR` v1 RPC server, and the pager, `pager_schema`, vector, FTS, JSONB and graph APIs).

There is no SQL execution engine and no PostgreSQL wire protocol; SQL text exists only as rendered output (see [section 8](#8-alienql-aql-query-engine-distributed-aql--sql-rendering)).

For full architectural rationale, binary format layouts, and formal proof tables, see the [AlienDB Design Specification](ALIEN-DB-DESIGN.md).

**AlienDB Pay-For-What-You-Use Architecture** (`64` `lib/db/*.aln` modules · `42,248 LOC` · `64/64` `--strict-types -O2`: `27` core/lite + `37` opt-in, plus `55` `lib/db_mobile/*.aln` mobile storage modules · `44,444 LOC`; AlienQL only, SQL is rendered, never executed):

<blockquote>

**`CORE / LITE` · 27 modules**

- **Engine:** `types`, `btree`, `cidx`, `store`, `dense`, `dsl`, `ssi`, `aql`, `aql_opt`
- **Storage:** `wal`, `wal_fast`, `storage`, `pitr`, `pager*`
- **Embedded:** `embed_lite_core`, `embed_lite_wasm`, `embed_lite_c`, `embed_c`, `embed_reactive*`, `embed_wasm_accounts`
- **Network:** `acr_alnr_srv`
- **Footprints & gate:** `32.6 KiB` gz `wasm32` (`33,387 B`, `10.08x` smaller than `sql.js`) via `--wasm-strip`, `177.5 KiB` gz arm64 Darwin (`181.5 KiB` AArch64 Linux) C-ABI, enforced by `w12_lite_import_gate` (`0` disallowed imports)

</blockquote>

<blockquote>

**`OPT-IN` · 37 extensions + 55 `lib/db_mobile/` modules**

Linked only when imported (opt-in modules import core, never the reverse):

- **Edge:** `embed_wasm_wal` (`ADBW` v3 binary snapshots), `embed_wasm`, `embed_wasm_host_rows`
- **Mobile storage (`lib/db_mobile/`):** `ADMN` v1 manifests, `ADMS` v1/v2 (64 KiB lazy block-CRC) segments, R2 `ext-bytes` POSIX `mmap` zero-copy `ADRS` v2, `ADMF`/`ADMD`, & `ADMH` v1 HNSW vector views, `ADMQ`/`ADMR` v1 codecs, crash recovery, Merkle/ADMC v1 sync, BM25 search, end-to-end opt-in `ADME` v1 encryption with online DEK rotation, opt-in SQL join/migration adapter & admission control (`55` modules)
- **Storage:** `pager_vacuum`, `backup_enc` (`ADBE` v1), `vector_1m_io`
- **HTAP:** `dw_dist_htap`, `dw_htap_delta`, `dw_live_bridge`, `dw_bridge`
- **Cluster (`11` ACR modules):** `ALNR`, Raft, 2PC, distributed AQL/joins, change streams, mTLS
- **Multimodal:** `aql_multi`, `ai_memory`, `jsonb_gin`, `vector`, `fts`, `graph`, `branch`

</blockquote>

<blockquote>

**`VERIFIED & CHAOS-TESTED`**

- **Formal proofs:** `434` public proofs (`356` Lean 4.36.0 model theorems + `68` theorems over `alien-lean` extractions of `11` shipped `lib/db` modules with `0`-drift gate + `10` `--verify` contracts; `0 sorry`, Init-only)
- **Chaos & fuzzing:** `12,100` chaos-swarm trials (`0` lingering processes) and `4,000+` fuzz seeds
- **CI coverage:** `63/63` CI suites (`make test-db`)

</blockquote>

<blockquote>

**`DOGFOODED APPS` · `examples/db/`**

- **`notes_web_app`:** AlienWeb service over `pager_schema`, `embed_reactive_core`, and encrypted backups (verified in CI)
- **`offline_wasm_app`:** `embed_wasm_wal` ledger with torn-tail recovery on Node & Bun (verified in CI)

</blockquote>

---

## Table of Contents

1. [60-Second Quickstart](#1-60-second-quickstart)
2. [Module Map](#2-module-map)
3. [Schema & Query DSL (`db.dsl`)](#3-schema--query-dsl-dbdsl)
4. [Authoritative MVCC Store, Indexes, SIMD Analytics & SI (`db.store`)](#4-authoritative-mvcc-store-indexes-simd-analytics--si-dbstore)
5. [Durability Tiers, WAL, Checkpoints & Crash Recovery (`db.storage`, `db.wal`)](#5-durability-tiers-wal-checkpoints--crash-recovery-dbstorage-dbwal)
6. [Unified AlienGraph (`db.graph`, `db.graph_sql`)](#6-unified-aliengraph-dbgraph-dbgraph_sql)
7. [Distributed Clusters: Multi-Process `ALNR`, TCP Raft & Change Streams (`db.acr_dist_alnr`, `db.acr_raft_tcp`)](#7-distributed-clusters-multi-process-alnr-tcp-raft--change-streams-dbacr_dist_alnr-dbacr_raft_tcp)
8. [AlienQL (AQL) Query Engine, Distributed AQL & SQL Rendering](#8-alienql-aql-query-engine-distributed-aql--sql-rendering)
9. [Embedded Mobile & C-ABI (`--lib` for iOS, macOS, Android, Linux)](#9-embedded-mobile--c-abi---lib-for-ios-macos-android-linux)
10. [Formal Verification, Deterministic Chaos & Differential Fuzzing](#10-formal-verification-deterministic-chaos--differential-fuzzing)
11. [Head-to-Head Benchmarks (7 Databases + Mobile Hardware)](#11-head-to-head-benchmarks-7-databases--mobile-hardware)

---

## 1. 60-Second Quickstart

Run the full AlienDB verification, test, fuzzing, distributed Raft, and benchmark suites directly from the repository root:

```bash
# 1. Core store, packed B+Tree, MVCC/SI, 100-seed ChaosDisk, SQL rendering, Tier 1/2 fd-* storage
build/alien -O2 --lib-dir lib --file tests/db/run_db_tests.aln --run main

# 2. Deterministic 1,400-seed differential fuzz suite (B+Tree, WAL codecs, SI, AQL aggregates, AlienGraph)
build/alien -O2 --lib-dir lib --file tests/db/fuzz_db_test.aln --run main

# 3. Multi-process distributed ALNR cluster: 2PC, quorum replication, live kill -9 Jepsen failover
build/alien --acr --strict-types -O2 --lib-dir lib --file tests/db/w11_dist_alnr_jepsen_test.aln --run main

# 4. Real 3-process loopback TCP Raft cluster with SIGKILL leader failover & restart catch-up
build/alien --acr -O2 --lib-dir lib --file tests/db/raft_tcp_test.aln --run main

# 5. Unified AlienGraph: objects, time-ordered edges, O(1) counts, inverses, 2-hop traversal & SQL render
build/alien -O2 --lib-dir lib --file tests/db/graph_test.aln --run main

# 6. Formal verification: native verifier + 10 --verify contracts + 356 model theorems (AlienDbSafety.lean)
#    + 68 extracted-code theorems across 11 shipped modules (AlienDbExtractedProof.lean) = 434 public proofs, 0 sorry; `make verify-db` runs all three
build/alien --strict-types --caps none --file tests/db/verify_txns.aln --verify-native --json
build/alien --strict-types --caps none --file tests/db/verify_txns.aln --verify --json
build/alien-run --lib-dir lib bench/verify/run_verify.aln --verify-acr-file bench/verify/db/AlienDbSafety.lean
./bench/verify/db/check-db-extraction.aln --check   # 0-drift gate: AlienDbExtracted.lean == fresh alien-lean output
build/alien-run --lib-dir lib bench/verify/run_verify.aln --verify-acr-file bench/verify/db/AlienDbExtractedProof.lean

# 7. Native -O2 relational, AlienGraph entity-link, and 8-shard ACR benchmarks
build/alien -O2 --lib-dir lib --file bench/db/bench_aliendb.aln --out-elf /tmp/bench_alndb && /tmp/bench_alndb --call main
build/alien -O2 --lib-dir lib --file bench/db/bench_graph_alndb.aln --out-elf /tmp/bench_graph && /tmp/bench_graph --call main
build/alien --acr -O2 --lib-dir lib --file bench/db/bench_aliendb_acr.aln --out-elf /tmp/bench_acr && ALIEN_ACR_WORKERS=8 /tmp/bench_acr --call main

# 8. --strict-types embedded stack (store, sql_render, aql + cidx, fts, jsonb, vector, pager) as a zero-clang AArch64 ELF
build/alien --target aarch64-linux -O2 --strict-types --lib-dir lib --file tests/db/w9_strict_aot_test.aln --bin /tmp/w9_aot
qemu-aarch64 /tmp/w9_aot   # or run natively on an AArch64 Linux host; prints W9_STRICT_AOT_OK

# 9. AlienQL engine + composite index + SQL rendering
build/alien --strict-types -O2 --lib-dir lib --file tests/db/aql_engine_w10_test.aln --run main

# 10. AQL chaos swarm (1,300 trials), storage floors + pager_schema, live ALNR RPC, wasm32 embed
build/alien --lib-dir lib --strict-types -O2 --file tests/db/w10_aql_chaos_c6_test.aln --run main
build/alien -O2 --strict-types --lib-dir lib --file tests/db/w10_storage_floors_test.aln --run main
build/alien --acr -O2 --lib-dir lib --file tests/db/acr_alnr_srv_w10_test.aln --run main
build/alien-run --lib-dir lib tests/db/w10_wasm32_test.aln   # needs node and/or bun; prints [SKIP] otherwise

# 11. Optimizer + branching, pager_mmap + covering indexes, 3-tier WalWriter, and 1,800-trial swarm
build/alien --acr --strict-types -O2 --lib-dir lib --file tests/db/w11_chaos_c7_test.aln --run main
build/alien -O2 --strict-types --lib-dir lib --file tests/db/w11_pager_mmap_test.aln --run main
build/alien --strict-types -O2 --lib-dir lib --file tests/db/w11_wal_buf_test.aln --run main
build/alien --strict-types -O2 --lib-dir lib --file tests/db/w11_opt_stream_branch_test.aln --run main

# 12. Lite import gate, fast KV WAL + JSONB GIN, inline pager leaves, dist rejoin + mTLS pool,
#     agent memory + live HTAP, and 2,500-trial swarm
build/alien --strict-types -O2 --lib-dir lib --file tests/db/w12_lite_import_gate_test.aln --run main
build/alien --strict-types -O2 --lib-dir lib --file tests/db/w12_wal_gin_test.aln --run main
build/alien -O2 --strict-types --lib-dir lib --file tests/db/w12_pager_inline_test.aln --run main
build/alien --acr --strict-types -O2 --lib-dir lib --file tests/db/w12_dist_rejoin_mtls_test.aln --run main
build/alien --strict-types -O2 --lib-dir lib --file tests/db/w12_aimem_htap_test.aln --run main
build/alien --acr --strict-types -O2 --lib-dir lib --file tests/db/w12_chaos_c8_test.aln --run main

# 13. Pager write buffer + no-WAL bulk ingest, portable Wasm WAL, distributed AQL over TCP / mTLS
#     with rolling membership, live HTAP into AlienDW DwDeltaTable, and 3,000-trial swarm
build/alien -O2 --strict-types --lib-dir lib --file tests/db/w13_pager_ceilings_test.aln --run main
build/alien --caps none --strict-types -O2 --lib-dir lib --file tests/db/w13_wasm_wal_test.aln --run main
node tests/db/fixtures/w13_wasm_wal_host.cjs   # real wasm32 --lib checks on Node and Bun; needs node
build/alien --acr --strict-types -O2 --lib-dir lib --file tests/db/w13_dist_aql_membership_test.aln --run main
build/alien --strict-types -O2 --lib-dir lib --file tests/db/w13_htap_dw_delta_test.aln --run main
build/alien --acr --strict-types -O2 --lib-dir lib --file tests/db/w13_chaos_c9_test.aln --run main

# 14. Online vacuum, distributed joins + secondary-index scatter-gather + change streams,
#     multi-shard HTAP + encrypted backups, and 3,500-trial swarm (strace and node optional)
build/alien -O2 --strict-types --lib-dir lib --file tests/db/w14_pager_vacuum_test.aln --run main
build/alien --acr --strict-types -O2 --lib-dir lib --file tests/db/w14_dist_join_stream_test.aln --run main
build/alien --strict-types -O2 --lib-dir lib --file tests/db/w14_dist_htap_backup_enc_test.aln --run main
build/alien --acr --strict-types -O2 --lib-dir lib --file tests/db/w14_chaos_c10_test.aln --run main

# 15. Self-tested examples/db apps (AlienWeb notes service + offline Wasm ledger on Node / Bun) and full suite
build/alien --acr --strict-types -O2 --lib-dir lib --file tests/db/w15_dogfood_apps_test.aln --run main
make test-db   # all 62 suites in tests/db/, in parallel
```

---

## 2. Module Map

All AlienDB library code lives under `lib/db/` as **64 modules** (`42,248 LOC`; the largest files are `pager.aln` at `1,996 LOC` and `wal.aln` at `1,993 LOC`, both within the `2,000 LOC` cap), split cleanly between a pure `--caps none --strict-types` core and thin host/ACR shells.

- **Strict build & format gate (`64/64 PASS`):** every module builds under `--strict-types -O2` and passes `alien-fmt --check`:
  - ACR modules build with `--acr` (with `acr_dist_alnr`, `acr_dist_aql_alnr`, `acr_dist_aql_join`, and `acr_dist_stream` built as `--acr` ELFs for `!exec`).
  - C-ABI and Wasm `--lib` modules (`embed_c`, `embed_reactive`, `embed_wasm`, `embed_lite_wasm`, `embed_lite_c`) build as stock `--strict-types -O2 --lib` objects and as `--acr -O2 --lib` objects (`embed_reactive_core` and `embed_lite_core` are export-free cores for `--acr` and `--out-elf` programs).
- **Unified architecture:** the distributed stack runs over the multi-process TCP / mTLS `ALNR` engine (`acr_dist_alnr*`, `acr_raft_tcp`, `acr_dist_aql_{alnr,push,join}`, `acr_dist_stream`, `acr_mtls`), graph workloads use pure `graph` / `graph_sql`, release Wasm stripping uses native `--wasm-strip`, and the `ChaosDisk` simulator lives in `tests/db/fixtures/chaos_disk.aln`.

### Pay-For-What-You-Use Core vs Opt-In Modules

AlienDB splits its 64 modules into two strict profiles so nothing outside the core is linked unless your program imports it:

- **Core / lite** (27 modules, 18,536 LOC)
  - **Engine & AQL:** `types`, `btree`, `cidx`, `store`, `dense`, `dsl`, `ssi`, `aql`, `aql_opt`
  - **Storage & pager:** `wal`, `wal_fast`, `storage`, `pager`, `pager_wb`, `pager_gap`, `pager_inline`, `pager_mmap`, `pager_schema`, `pitr`
  - **Embedding & network:** `embed_c`, `embed_reactive`, `embed_reactive_core`, `embed_wasm_accounts`, `embed_lite_core`, `embed_lite_wasm`, `embed_lite_c`, `acr_alnr_srv`
  - **Use it for:** Typed tables, MVCC, SI and SSI, composite indexes, AQL with the cost-based optimizer, WALs, the larger-than-RAM pager, PITR, lite embedding, and the `ALNR` v1 server
- **Opt-in** (37 modules)
  - **Storage, RowPack, HTAP & edge:** `rowpack`, `backup_enc`, `pager_vacuum`, `dw_bridge`, `dw_live_bridge`, `dw_htap_delta`, `dw_dist_htap`, `embed_wasm`, `embed_wasm_host_rows`, `embed_wasm_wal`
  - **Multimodal & SQL export:** `aql_multi`, `branch`, `sql_render`, `graph`, `graph_sql`, `vector`, `vector_quant`, `vector_1m`, `vector_1m_io`, `fts`, `fts_codec`, `jsonb`, `jsonb_gin`, `ai_memory`, `pitr_multi`, `pager_schema_jsonb`
  - **Cluster (11 ACR modules):** `acr_raft_tcp`, `acr_mtls`, `acr_dist_alnr_node`, `acr_dist_alnr_side`, `acr_dist_alnr`, `acr_dist_aql_push`, `acr_dist_aql_alnr`, `acr_dist_aql_join`, `acr_dist_stream`, `acr_alnr_client`, `vector_acr`
  - **Use it for:** Multimodal search, JSONB, graph, branching, SQL export, online vacuum, encrypted backups, agent memory, single/multi-shard HTAP, full-featured Wasm, and multi-process `ALNR` clusters with distributed AQL, joins, and change streams
- **Import-graph gate:** `tests/db/w12_lite_import_gate_test.aln` computes each core module's transitive closure and fails on any disallowed import (currently **27/27** core modules with `0` violations, modeled in Lean section 33), and builds/runs both lite profiles on Node, Bun, and C11 (`[SKIP]` when absent).
- **Measured profile footprints** (`gzip -9 -n`, [`results_lite_sizes_w12.json`](../bench/db/results_lite_sizes_w12.json), via `bench/db/bench_lite_sizes_w12.aln`):
  - **`wasm32` (`--wasm-strip --wasm-compact --wasm-no-eh --wasm-min-pages 16`):** `embed_lite_wasm` **32.6 KiB** (`33,387 B` gzip / `84,732 B` raw, `16`-page `1.0 MiB` startup), **60.38%** smaller than `embed_wasm` (`82.3 KiB` gz / `219,118 B` raw) and **10.08x** smaller than `sql.js` (`328.5 KiB`).
  - **Standalone ELF:** `aql` core **319.2 KiB** vs `aql_multi` `588.3 KiB` on x86-64 (**45.74%** smaller) and **253.1 KiB** vs `459.4 KiB` on AArch64 Linux (**44.90%** smaller).
  - **C-ABI objects:** `embed_lite_c` **177.5 KiB** on arm64 Darwin, **181.5 KiB** on AArch64 Linux, and **193.1 KiB** on x86-64 (comparable to `embed_wasm` on native targets where the shared store and runtime dominate).
- **Opt-in API modules:** import `db.jsonb_gin` for GIN containment, `db.aql_multi` for multimodal AQL helpers, `db.pager_schema_jsonb` for AJNB-validated `pager_schema` `jsonb` columns, `db.pitr_multi` for HNSW/BM25 tombstone vacuum, and `db.graph_sql` for AlienGraph SQL rendering.

- **`lib/db/types.aln`** (`Pure (--caps none)`)
  - `DbErr`, `DbVal`, `ColDef`, `TableSchema`, 61-bit checked math (`db-i64-*`), RFC 3629 UTF-8/NUL validation, fail-closed LE binary codecs, L1 Slicing-by-4 Castagnoli CRC32C (`crc32c-*`).
- **`lib/db/btree.aln`** (`Pure (--caps none)`)
  - Persistent packed cache-line B+Tree (`IntOrdTree`, fanout 16..32, O(1) `iord-size`, zero-`reverse` `iord-top-desc`, `iord-range-desc`) and generic AVL `OrdTree` (`ord-append-asc` adds a strictly ascending run above the current maximum in O(k + log N)).
- **`lib/db/store.aln`** (`Pure (--caps none)`)
  - Authoritative `DbSnap` root, hash & ordered secondary indexes with HOT skip-unchanged updates, snapshot-keyed SIMD `ColSegment` (`i64-vec`).
  - Strictly serializable `db-exec-txn` and 4-precondition First-Committer-Wins SI (`db-begin-si`, `db-commit-si`, `db-prune-expired`).
  - `db-snap-bulk-put-rows` builds ordered secondary indexes in bulk (O(N) counting sort when keys allow it, heapsort otherwise).
- **`lib/db/wal.aln`** (`Pure codec + fd writer`)
  - 64B `ADBM v1` manifest, `ADBC v1` checkpoint, 36B `ADBW v1` WAL header, 32B header-CRC32C `ADBF` frames (both `WAL-F-SINGLE-OP` compact atomic frames and multi-op `BEGIN`/`OP`/`COMMIT` frames).
  - Strict replay FSM (`wal-replay`), offline prefix recovery (`wal-salvage`), 3-tier positional `WalWriter` (`WalSyncUnbuffered`, opt-in 32 KiB `WalSyncBuffered`, `WalSyncAlways`) with generation-tagged fencing, and the `WalDb` handle (`wal-db-*`).
- **[`db.wal_fast`](../lib/db/wal_fast.aln)** (`!fs !fs-ro !try`)
  - Opt-in fixed-width integer KV WAL, not a replacement for relational `WalDb`. One writer owns a preallocated affine buffer combining reusable frame scratch with a dense index. Its file format is separate from the relational WAL.
- **`tests/db/fixtures/chaos_disk.aln`** (test fixture, `Pure (--caps none)`)
  - Deterministic crash/power-loss/torn-append/bit-flip/EIO disk simulator (`ChaosDisk`) for reproducible recovery testing.
- **`lib/db/dsl.aln`** (`Pure (--caps none)`)
  - Hygienic compile-time schema & query macros: `deftable`, `deftxn`, `defquery-pk`, `defquery-sum-ge`.
- **`lib/db/sql_render.aln`** (`Pure (--caps none)`)
  - SQL rendering only: relational query optimizer (`opt-query-plan`), SQLi-immune identifier quoting (`sql-quote-ident`), parameterized PostgreSQL (`$1`) and SQLite (`?1`) DDL/query/EXPLAIN renderers for external databases and exports (AlienDB never executes SQL).
- **`lib/db/cidx.aln`** (`Pure (--caps none)`)
  - Multi-column composite B+Tree index (`Cidx`): order-preserving, NUL-free `(v1, ..., vn, pk)` key encoding (exact IEEE-754 `f64` order, `-0.0 == +0.0`, `NaN` last), `cidx-seek` / `cidx-prefix-scan` / `cidx-range-scan`, `UNIQUE`, and `TxnOp` maintenance.
- **`lib/db/aql.aln`** (`Pure (--caps none)`)
  - AlienQL (AQL) core engine over `DbSnap`: PK / secondary / composite access, typed three-valued predicates, project / order / limit / distinct / top-k, overflow-checked aggregates and `GROUP BY`, window functions, hash and sort-merge joins (`INNER` / `LEFT`), data-defined plans, and materialized views.
- **`lib/db/aql_opt.aln`** (`Pure (--caps none)`)
  - Cost-based AQL core optimizer: `aql-analyze` statistics with equi-depth histograms, access-path choice (PK, secondary, composite), join ordering, and `aql-explain` plan trees.
- **`lib/db/aql_multi.aln`** (`Pure (--caps none)`)
  - Opt-in multimodal AQL and optimizer facade: vector k-NN (`aql-vec-knn`, `aql-vec-knn-where`, `aql-vec-exact`), BM25 FTS (`aql-fts`), hybrid RRF (`aql-hybrid`), JSONB / graph AQL helpers, and multimodal / SQL-render optimizer entry points (`aql-opt-vector`, `aql-opt-fts`, `aql-opt-render-sql`).
- **`lib/db/branch.aln`** (`Pure (--caps none)`)
  - O(1) zero-copy copy-on-write branches over `DbSnap` (`branch-fork`), LSN / timestamp time travel (`branch-as-of`), structural `branch-diff`, and 3-way `branch-merge` with explicit conflicts.
- **`lib/db/graph.aln`** (`Pure (--caps none)`)
  - Unified AlienGraph entity-link store: `GraphObj`, `GraphEdge`, dual `by-id2` HAMT + packed B+Tree `by-time` indexes, O(1) `edge_count`, bidirectional inverses, versioned tombstones, refill-fence predicate, and 2-hop neighbor traversal.
- **`lib/db/graph_sql.aln`** (`Pure (--caps none)`)
  - Opt-in AlienGraph SQL rendering (`graph-render-ddl`, `graph-render-edge-range-sql`) over `sql_render` for external DBA review and export.
- **`lib/db/storage.aln`** (`!fs !fs-ro !try`)
  - Tier 0 (`DurableMemory`), Tier 1 (`DurableWalBuffered`, persistent open WAL fd), and Tier 2 (`DurableTier2Sync`, persistent `<dir>/LOCK` `flock`, `fdatasync`, `fd-fsync-dir`, `disk-db-exec-batch-checked` group commit, writer fencing via `DiskTxnOut`).
- **`lib/db/acr_raft_tcp.aln`** (`!actors !net !fs !fs-ro !try`)
  - Real multi-process loopback TCP Raft database cluster over `acr_net` + Tier 2 `DiskDb`, content-CRC32C snapshots, ReadIndex linearizable reads, and `raft-tcp-node-main` CLI runner.
- **`lib/db/pitr.aln`** (`!fs !fs-ro !io !try`)
  - Online MVCC hot backup (`APIT` v1 atomic `.tmp`+`fdatasync`+`rename`), continuous live `DiskDb` `ADBW` WAL archiving (`APWS`/`APIA` v1, CRC32C-authenticated headers & segments).
  - Exact Point-in-Time Recovery (`pitr-restore-to-lsn` / `pitr-restore-to-ts`) and `DiskDb` WAL epoch vacuum.
- **`lib/db/pitr_multi.aln`** (`Pure (--caps none)`)
  - Opt-in multimodal tombstone vacuum (`pitr-vacuum-vector`, `pitr-vacuum-fts`) for HNSW and BM25 indexes.
- **`lib/db/embed_c.aln`** (`Pure (--caps none, --lib)`)
  - Stateless C-ABI `(export-c ...)` library surface cross-compilable to Linux x86-64, macOS/iOS/iOS-Sim arm64, and Android aarch64.
- **`lib/db/embed_lite_c.aln`** (`Pure (--caps none, --lib)`)
  - Featherweight core-only C-ABI `(export-c ...)` profile (PK, B+Tree, `ColSegment`, WAL roundtrip, reactive deltas) with zero multimodal dependencies.
- **`lib/db/embed_lite_wasm.aln`** (`Pure (--caps none, --lib)`)
  - Featherweight core-only `wasm32` AQL library (`DbSnap`, B+Tree, `ColSegment`, packed `alndb_put_batch`, reactive views) with zero vector/FTS bloat (`32.6 KiB` gzip native `--wasm-strip` release, `16`-page `1.0 MiB` startup, `10.08x` smaller than `sql.js`).
- **`lib/db/embed_wasm.aln`** (`Pure (--caps none, --lib)`)
  - Full multimodal AlienQL (AQL) `wasm32` / ARM64 edge library (`alndb-wasm-*` exports): `db.store` (`DbSnap`), ordered B+Tree secondary index, `ColSegment`, HNSW / flat recall, BM25, and incremental reactive views.
- **[`db.embed_lite_core`](../lib/db/embed_lite_core.aln)** (core, `Pure (--caps none)`, no `export-c`)
  - Shared deterministic fixture generators and PK / secondary-index / `ColSegment` / reactive benchmark kernels linked by `embed_lite_wasm` and `embed_lite_c`. Release Wasm stripping uses the compiler's native `--wasm-strip` flag ([section 9](#stripped-release-wasm--wasm-wal-persistence---wasm-strip)).
- **[`db.backup_enc`](../lib/db/backup_enc.aln)** (opt-in, `Pure (--caps none)`, native, mobile and `wasm32`)
  - `ADBE` v1 authenticated encrypted backups over `lib/crypto.aln` and `lib/crypto_safe.aln`: Suite 1 ChaCha20-Poly1305 and Suite 2 RFC 8452 AES-256-GCM-SIV, both keyed by HKDF-SHA256 ([section 8](#opt-in-encrypted-backups-dbbackup_enc-adbe-v1)).
- **[`db.dw_dist_htap`](../lib/db/dw_dist_htap.aln)** (opt-in, `Pure (--caps none)`)
  - Multi-shard HTAP collector: ordered CDC batches from many shards land in one AlienDW `DwDeltaTable` through `db.dw_htap_delta`, fenced by a per-shard LSN vector watermark ([section 8](#opt-in-multi-shard-htap-collector-dbdw_dist_htap)).
- **`lib/db/acr_alnr_srv.aln`** (`!actors !fs !fs-ro !io !try`)
  - Native typed binary `ALNR` v1 RPC server: persistent loopback TCP sessions, 13-byte `ALDB` frame header with a 1 MiB body cap, and an `alnr-srv-dispatch` adapter for `acr_mtls` TLS listeners.
  - One `DiskDb` owner actor drains its mailbox into WAL group commits (`fdatasync` per group, or OS append before ack plus periodic `fdatasync` in async mode) across 12 opcodes (`PING`, `GET`, `PUT`, `DEL`, `RANGE`, AQL `SUM >=`, `TRANSFER`, `BATCH`, `CHECKPOINT`, sync mode, `STATS`, and `PIPELINE`).
- **`lib/db/acr_dist_alnr_node.aln`** (`!actors !io !fs !fs-ro !try`)
  - One durable `ALNR` v1 shard node process: a contiguous route-key interval in one `DiskDb` (KV rows, 2PC intents, documents, commit records, ownership, membership), quorum log shipping to followers (`REPL`), online `ADD_REPLICA` / `REMOVE_REPLICA`, CRC-checked `SNAP_CHUNK` rejoin, the zero-wait async fast path, and node-side search and AQL pushdown.
- **`lib/db/acr_dist_alnr.aln`** (`!actors !io !exec !try`)
  - Multi-process cluster coordinator: launches, kills (`dist-alnr-kill9`), restarts and promotes shard processes; range or hash routing from `HEALTH` replies; 2PC transfers with `dist-alnr-recover`; scatter-gather vector, BM25 and RRF hybrid search; online `dist-alnr-split` / `dist-alnr-merge`; rolling `dist-alnr-add-replica` / `dist-alnr-remove-replica` membership.
- **`lib/db/acr_dist_alnr_side.aln`** (`Pure`)
  - Shard search sidecars shared by every node and the coordinator's oracle: BM25 postings, the L2 HNSW index and the deterministic `(value, pk)` top-k order.
- **`lib/db/acr_dist_aql_push.aln`** (`Pure`)
  - Shard-side AQL pushdown: value and `AqlPred` wire codecs and the `SCAN_FILTER` / `AGG` / `TOPK` evaluators over a node's owned KV rows, with mergeable `DaqPart` partials.
- **`lib/db/acr_dist_aql_alnr.aln`** (`!actors !io !fs-ro !try`; the mTLS helpers add `!fs !exec`)
  - Opt-in coordinator for distributed AQL scan, aggregate, top-k and RRF over live shard processes (plaintext TCP or keep-alive mTLS), single-node oracles, and the shard-side mTLS front end (`dist-aql-node-main`).
- **[`db.acr_dist_aql_join`](../lib/db/acr_dist_aql_join.aln)** (opt-in, `!actors`, `--acr`)
  - Distributed broadcast and co-partitioned joins and secondary-index equality / range lookups over live shard processes (`BJOIN` 69, `CJOIN` 70, `SIDX` 71), with single-node oracles.
- **[`db.acr_dist_stream`](../lib/db/acr_dist_stream.aln)** (opt-in, `!actors !io !fs-ro !try`, `--acr`)
  - Live multi-shard change streams: `CDC_SINCE` (72) log-tail polls and a `DistChangeStream` with a per-shard LSN watermark vector, exactly-once delivery and failover resume.
- **`lib/db/pager_schema.aln`** (`!fs !fs-ro !try`)
  - Variable-schema larger-than-RAM tables (`i64` / `f64` / `str` / `bool` / `jsonb`, nullable) over `db.pager` with an append-only 4 KiB CRC32C record heap.
  - One pager B+Tree for the primary index plus up to 7 disk secondary indexes committed atomically through one WAL, crash-safe step order, and atomic `schema.aps` (10M rows in a 16 MiB pool; failed writes or `sys-rename` errors fail the open and unlink `schema.aps.tmp`).
  - Supports covering indexes (`pschema-add-covering-index`, rebuilt after a crash), mmap read mode (`pschema-open-mmap`), `pschema-nowal` bulk ingest, and a type-checked inline load fast path.
- **`lib/db/dw_bridge.aln`** (`Pure + !actors`)
  - Zero-ETL AlienDB <-> AlienDW `ColSegment` fast path (72x-83x vs row ingest) and isolated-RPC live concurrent ACR HTAP view (178k tx/s OLTP + 1.1k rollups/s OLAP).
- **`lib/db/vector.aln`** (`Pure (--caps none)`)
  - Native SIMD Vector Search (`HnswIndex`, `FlatVecIndex`, `IvfSq8Index`, fused `f32-beam-search`, L2/Cosine/IP, tombstones, hybrid `DbSnap` filter, `AVEC` v1) beating C++ `hnswlib` on both uniform & clustered.
- **`lib/db/vector_quant.aln`** (`Pure (--caps none)`)
  - Compressed ANN quantization (`Bq1Index` 32x smaller 1-bit codes + rerank, `Pq8Index` 8x-16x product quantization, `AVQ1` CRC32C codec).
- **`lib/db/vector_acr.aln`** (`!actors`)
  - Multi-core ACR parallel HNSW search pools, `pmap` shared-index search (beating 8-thread `hnswlib` at 100k x 128-d), and parallel sharded builds.
- **`lib/db/ssi.aln`** (`Pure (--caps none)`)
  - True Serializable Snapshot Isolation (Cahill et al. `SIREAD` key/range/table locks, rw-antidependency pivot abort `40001`, sticky GC conflict flags, 18 Lean 4 SSI proofs).
- **`lib/db/pager.aln`** (`!fs !fs-ro !try`)
  - Larger-than-RAM 4 KiB slotted-page (`APG1`) CLOCK buffer-pool B+Tree with persistent `io_uring`, physiological CRC32C WAL, dual-meta fuzzy checkpoint, and `flock`.
  - Key-sorted `pager-update-batch`, cascading leaf redistribution, single-put leaf/parent cursor hints, `pager-open-wb` bounded write buffer, streaming sorted-run leaf builder, and opt-in `pager-nowal` bulk ingest (durable at checkpoints).
  - One-pass batch inline encoder, identity batch order for strictly ascending batches, and one-builder WAL blocks.
- **[`db.pager_vacuum`](../lib/db/pager_vacuum.aln)** (opt-in, `!fs !fs-ro !try`)
  - Online compaction of a `db.pager` or `db.pager_schema` database: `pager-vacuum-stats`, `pager-vacuum`, `pschema-vacuum` (and the test hook `pager-vacuum-at`). Imported by no core module ([section 5](#opt-in-online-vacuum-dbpager_vacuum)).
- **`lib/db/pager_mmap.aln`** (`!fs !fs-ro !try`)
  - Opt-in read-only `mmap` read path (`pager-mmap-open`, `pager-mmap-get`, `pager-mmap-scan`): pages are CRC32C-swept once when mapped, resident pool frames win over the mapping, and a failed `fd-mmap-ro` (such as `-ENOSYS` on the Apple PAL) falls back to the pool.
- **`lib/db/fts.aln`** (`Pure (--caps none)`)
  - Pure BM25 full-text search (delta-varint `AFTS` v1 codec, AND/OR/phrase/prefix, stemming, stopwords, tombstones) + Hybrid Vector+BM25 RRF beating SQLite FTS5 1.5x-55x.
- **`lib/db/jsonb.aln`** (`Pure (--caps none)`)
  - Compact binary `JSONB` (`AJNB` v1, sorted binary-searchable keys, `->`/`->>`/`#>`/`#>>`/`@>`/`?`/`?|`/`?&`/`jsonb-set`) and `JsonbExprIdx` path-expression index.
- **[`db.jsonb_gin`](../lib/db/jsonb_gin.aln)** (`--caps none --strict-types`)
  - Opt-in `JsonbGinIdx` and `jsonb-gin-*` containment index. Intersects sorted path/value postings and confirms with exact `jsonb-contains?`, so matches across distinct array elements never combine into false positives. `put` and `del` return new persistent snapshots copying only affected posting lists.
- **`lib/db/acr_mtls.aln`** (`!actors !io !fs-ro !try`)
  - Authenticated loopback/inter-node TLS 1.3 framed RPC adapter over `lib/acr_tls.aln` with pinned server keys, 32-byte PSK transcript MAC, and exact 4 MiB frame cap.
- **`lib/db/embed_reactive.aln`** (`--lib C-ABI`) over **`lib/db/embed_reactive_core.aln`** (export-free, importable from `--acr` and `--out-elf` programs)
  - Ultra-compact (`214 KiB` arm64 `.o`) zero-dependency reactive query/subscription C-ABI layer (`alndb_react_*`) with dirty-table tracking, exact 128-bit sums, and slot-reusing unsubscribe.
- **`lib/db/vector_1m.aln`** (`Pure (--caps none)`)
  - 1M-scale compact quantized vector index (`CompactVecIndex`: `CompactSq8` 128 B/vec, residual `CompactSq2` 32 B/vec, residual `CompactBq1` 16 B/vec) over IVF coarse lists (up to 4,096), L2/Cosine/IP, tombstones, and CRC32C-sealed `AV1M` v1 fail-closed codec.
- **`lib/db/vector_1m_io.aln`** (`!fs !fs-ro !try`)
  - 2-pass streaming `CompactVecIndex` build from raw `.f32` files (512-vector chunks), exact `f32` rerank via `fd-pread-u8` / `fd-mmap-ro`, and atomic `AV1M` save (`.tmp` + `fdatasync` + `rename`) and load.
- **`lib/db/fts_codec.aln`** (`Pure (--caps none)`)
  - `AFTS` v1 wire codec and bytewise token normalization split out of `db.fts` (exports unchanged; non-Boolean tombstones rejected even under a valid CRC).
- **`lib/db/pager_wb.aln`** (`Pure + fd helpers`)
  - `pager-put-batch` ordering (stable LSD radix sort, last put of a repeated key wins) plus the CRC32C page seal, layout checks, meta page codec and positional I/O helpers of `db.pager`.
- **`lib/db/dense.aln`** (`Pure (--caps none)`)
  - Single-owner in-place dense-key table of fixed-width `i64` rows in one affine `!i64-vec`: borrowing `dense-ref`/`dense-has` read macros, all-or-nothing ordered `dense-set-batch` (last write of a repeated key wins).
  - `dense-from-snap` loads from a committed `db.store` table and `dense-export-rows` writes back into MVCC. No snapshot history: the owning actor serializes reads and writes.
- **`lib/db/pager_gap.aln`** (core, `Pure (--caps none)`)
  - In-page `APG1` entry layout split out of `db.pager`: shifts, re-lays and a frame-local leaf gap at the insert cursor, so a cluster of nearby single puts moves fewer entries. The gap is closed before any page image, eviction, scan, batch, delete, split or sibling shift sees the leaf.
- **`lib/db/pager_inline.aln`** (core, `Pure (--caps none)`)
  - Compact inline-row codec for `pager_schema` inline tables: a 2-bit null / bool bitmap, varint integers, half-integer `f64` varints and length-prefixed strings, with strict decoding. Rows up to 64 encoded bytes live in the primary B+Tree.
- **`lib/db/pager_schema_jsonb.aln`** (opt-in, `!fs !fs-ro !try`)
  - AJNB validation for `pager_schema` `jsonb` columns (`pschema-jsonb`, `pschema-val-jsonb`, `pschema-put-jsonb`, `pschema-put-batch-jsonb`); the core table module stores raw `DbBytes` and never imports `db.jsonb`.
- **`lib/db/acr_alnr_client.aln`** (opt-in, `!actors !io !fs-ro !try`, `--acr`)
  - Keep-alive `ALNR` v1 client pool over plaintext TCP or mTLS (TLS 1.3, pinned Ed25519 server key, one PSK proof per connection), with automatic reconnect for requests that provably did not execute, plus a keep-alive server adapter for `acr_alnr_srv`.
- **`lib/db/ai_memory.aln`** (opt-in, `Pure (--caps none)`)
  - Hybrid agent memory over `db.store`, `vector`, `fts`, `graph` and `branch`: `mem-put` / `mem-recall` with namespace, metadata and 2-hop graph scopes, recency decay, `mem-as-of` time travel and O(1) `mem-fork-episode` / `mem-diff-episode` / `mem-commit-episode`.
- **`lib/db/dw_live_bridge.aln`** (opt-in, `Pure (--caps none)`)
  - Incremental AlienDB to AlienDW CDC: each signed 512-PK range owns one immutable columnar stripe, and a committed micro-batch (`live-apply-ops`, `live-apply-snap`, `live-apply-wal`) repacks only the touched ranges.
- **`lib/db/embed_wasm_accounts.aln`** (core, `Pure (--caps none)`)
  - Shared accounts schema and bulk-load path used by the Wasm embeddings.
- **`lib/db/embed_wasm_host_rows.aln`** (opt-in, `--caps ffi --lib`)
  - Optional `wasm32` host staging ABI (`alndb_stage_row`, `alndb_put_staged_batch`): rows are staged in caller-owned linear memory with null, alignment and 4 GiB bounds checks, then committed in one batch. No host imports and no persistent database roots.
- **[`db.embed_wasm_wal`](../lib/db/embed_wasm_wal.aln)** (opt-in, `Pure (--caps none)`, native or `wasm32 --lib`)
  - Portable `ADBW` v2 / v3 WAL codec for Wasm and other hosts that own their own storage: `wasm-wal-init`, `wasm-wal-append-put` / `-del` / `-batch` (one frame per commit, consecutive LSNs), `wasm-wal-checkpoint` (v3 packed binary table snapshots), `wasm-wal-replay` (v2 and v3 bases, bulk-load replay) and `wasm-wal-encode-header-version`.
  - Contains zero I/O, host imports, or retained roots; the host persists bytes and acknowledges only after a durable write.
- **[`db.dw_htap_delta`](../lib/db/dw_htap_delta.aln)** (opt-in, `Pure (--caps none)`)
  - Live Zero-ETL HTAP session over the AlienDW `DwDeltaTable` (`lib/dw/htap_delta.aln`): `htap-delta-open`, `htap-delta-apply-batch`, `htap-delta-apply-wal`, `htap-delta-compact` and AlienDW AQL / `DwPlan` queries on an O(1) live snapshot, with `DwStrDict` string columns and strict `(tx-id, lsn)` fencing.

---

## 3. Schema & Query DSL (`db.dsl`)

`db.dsl` compiles table declarations and hot queries into native Alien structs, checked schemas, typed functions, SIMD loops, and SQL ASTs at compile time:

```lisp
(import db.types :as dbt)
(import db.dsl :as dsl)
(import db.sql_render :as sr)

;; 1. Declare a typed table: emits struct Account, account-schema, account->dbrow, and HAMT helpers
(dsl/deftable Account
  (:id 1) (:version 1) (:sync raft)
  (:pk id i64)
  (:col name str)
  (:col balance i64 (>= balance 0))
  (:col tier i64)
  (:index idx_tier tier))

;; 2. Compile a typed PK point lookup (first-class function + SQL QueryAst)
(dsl/defquery-pk q-get-account Account "id")

;; 3. Compile a 4x-unrolled SIMD filtered-SUM scan over packed i64-vec + SQL QueryAst
(dsl/defquery-sum-ge q-sum-rich Account "balance")

;; 4. Pure transaction with inline refinement contract verified by --verify-native and Lean 4 --verify
(dsl/deftxn transfer-balance
    ((src-bal i64 (and (>= src-bal 0) (<= src-bal 500000000000000000)))
     (dst-bal i64 (and (>= dst-bal 0) (<= dst-bal 500000000000000000)))
     (amount i64 (and (>= amount 0) (<= amount src-bal))))
    -> (i64 (= result (+ src-bal dst-bal)))
  (+ (- src-bal amount) (+ dst-bal amount)))

;; 5. Render the exact same schema & query to parameterized PostgreSQL or SQLite SQL
(let* ((ddl-pg (sr/db-render-ddl (sr/DialectPostgres) (account-schema)))
       (sql-pg (sr/db-render-query (sr/DialectPostgres) (q-sum-rich-ast 500))))
  ...)
```

**Numeric contract**: Alien `i64` is a signed 61-bit fixnum (`[-2^60, 2^60 - 1]`). Use `dbt/db-i64-add`, `dbt/db-i64-sub`, and `dbt/db-i64-mul` when checked overflow detection is required; non-finite `DbReal` (`NaN`, `+/-Inf`) and invalid UTF-8 / embedded NUL strings fail closed at the store and codec boundaries.

---

## 4. Authoritative MVCC Store, Indexes, SIMD Analytics & SI (`db.store`)

All tables, primary key HAMTs, secondary hash/ordered indexes, schema versions, and commit history live under one immutable root (`DbSnap`), giving **lock-free MVCC snapshot reads** with zero copy-on-read overhead.

### Single-Writer Strictly Serializable Transactions (`db-exec-txn`)

```lisp
(import result :as res)
(import db.store :as st)

(let* ((eng0 (st/db-empty-engine "0123456789abcdef" 100000))
       (res1 (st/db-exec-txn eng0
               (lambda ((tx st/DbTxn))
                 (match (st/db-txn-create-table tx (account-schema))
                   ((res/Err e) (res/Err e))
                   ((res/Ok tx1)
                    (match (st/db-txn-put tx1 1 (account->dbrow (make-account 1 "alice" 500 1)))
                      ((res/Err e) (res/Err e))
                      ((res/Ok tx2) (res/Ok (cons tx2 'ok))))))))))
  ;; On Ok: returns (tuple eng1 'ok committed-ops)
  ...)
```

### Optimistic First-Committer-Wins Snapshot Isolation (`db-begin-si` / `db-commit-si`)

For concurrent readers/writers, `db-begin-si` issues a bounded lease (`lease-id`, `snap-tx`, `deadline-ms`). At commit time, `db-commit-si` enforces **4 fail-closed preconditions**:
1. Active lease exists (`lid > 0`, registered in `leases`, not expired against `now-ms`).
2. `db-uuid` and `snap-tx` match the engine's committed state.
3. No schema version drift occurred on any touched table since `snap-tx`.
4. **First-Committer-Wins**: no committed transaction after `snap-tx` modified any `(table-id, pk)` in the staged write set (overlapping writes return `DbErrConflict`; disjoint writes both commit cleanly).

Call `(st/db-prune-expired eng now-ms)` periodically to reclaim abandoned leases and advance the MVCC history watermark.

### Snapshot-Keyed SIMD Analytics (`ColSegment`)

`(st/db-ensure-col-segment snap tid col-idx)` materializes a contiguous `i64-vec` column projection cached by `(tid, col-idx)` inside `snap` and automatically invalidated on table writes.

Pair it with `dsl/defquery-sum-ge` or `st/db-col-sum-where-ge` for **1.38 ms** 1,000,000-row filtered scans (**5.8x** faster than DuckDB, **29.7x** faster than SQLite3).

---

## 5. Durability Tiers, WAL, Checkpoints & Crash Recovery (`db.storage`, `db.wal`)

AlienDB distinguishes three explicit durability tiers so applications never mistake buffered writes for power-loss durability:

- **`DurableMemory` (Tier 0)**
  - **Mechanism**: in-memory `DbEngine` only.
  - **Writer Lock**: none.
  - **Recovery**: volatile.
- **`DurableWalBuffered` (Tier 1)**
  - **Mechanism**: persistent open `O_APPEND` WAL fd (`fd-write-append`; one `pwrite` per commit, falling back to `append-file` when it is `ENOSYS`, as on the Apple PAL).
  - **Writer Lock**: `<dir>/LOCK` (`LOCK_EX | LOCK_NB`; kept unlocked where `flock` is `ENOSYS`, as on the Apple and Windows PAL).
  - **Recovery**: survives process crash; no per-txn `fdatasync`.
- **`DurableTier2Sync` (Tier 2)**
  - **Mechanism**: persistent open WAL fd + one real `fd-fdatasync` per commit + `fd-fsync-dir` on epoch roll; the WAL extent grows in 256 KiB `fd-fallocate-keep-size` chunks so EOF always equals the logical WAL end.
  - **Writer Lock**: `<dir>/LOCK` (`LOCK_EX | LOCK_NB`).
  - **Recovery**: crash & power-loss durable.

### Opening, Transacting, Group Commit & Fencing

```lisp
(import db.storage :as stor)

;; Create or reopen a Tier 2 fdatasync database
(match (stor/disk-db-create "/tmp/my_alndb" "0123456789abcdef"
                            (stor/DurableTier2Sync) 100000 1048576)
  ((res/Err e) ...)
  ((res/Ok ddb0)
   ;; Always prefer disk-db-exec-txn-checked so uncertain I/O errors fence the handle!
   (match (stor/disk-db-exec-txn-checked ddb0
            (lambda ((tx st/DbTxn)) ...))
     ((stor/DiskTxnOk ddb1 ret)
      ;; Group-commit N transactions into ONE fdatasync (one write per 64 MiB chunk)
      (match (stor/disk-db-exec-batch-checked ddb1 txn-bodies)
        ((stor/DiskTxnOk ddb2 rets) (stor/disk-db-close ddb2))
        ((stor/DiskTxnErr ddb-fenced e) (stor/disk-db-close ddb-fenced))))
     ((stor/DiskTxnErr ddb-fenced e)
      ;; Handle is fenced: close and reopen via disk-db-open-mode to recover active epoch
      (stor/disk-db-close ddb-fenced)))))
```

### On-Disk Format & Offline Salvage

- **Epoch pairing**: `MANIFEST` (`64B` `ADBM v1`, atomically renamed after `fdatasync` + `fd-fsync-dir`) points to immutable `ckpt.<E>.adbc` + `wal.<E>.adbw`.
- **Compact & multi-op WAL frames**: Single-op transactions write one self-contained `WAL-F-SINGLE-OP` frame (`107 B` for a 4-int row, header CRC32C + payload CRC32C); multi-op transactions write non-interleaved `BEGIN`/`OP`/`COMMIT` frames.
- **Torn tail vs mid-log corruption**:
  - `disk-db-open-mode` automatically discards an incomplete EOF tail and rolls epoch `E -> E+1` cleanly; any mid-log CRC or FSM violation fails closed (`DbErrCorruptWal`).
  - For offline disaster recovery, `(wal/wal-salvage base-snap epoch raw-wal)` recovers the longest valid committed prefix before corruption.

### Shared Low-Level `fd-*`, Read-Only `mmap`, and Persistent `io_uring` Builtins (Linux x86-64 & AArch64)

Alien provides 29 portable storage I/O builtins shared across AlienDB and AlienDW, plus two pure CRC32C builtins:

- **15 fd syscalls (`src/xa_air_rt_w1_fd.aln`)**:
  - `fd-open` (`0=RDONLY, 1=WRONLY, 2=RDWR, 4=CREAT, 8=EXCL, 16=TRUNC, 32=APPEND, 64=NOFOLLOW`, always forcing `O_CLOEXEC`), `fd-close`, `fd-size`, `fd-pread`, `fd-pwrite`, `fd-write-append`, `fd-pread-u8`, `fd-pwrite-u8` (alias `fd-pwrite-u8-slice`), `fd-fdatasync`, `fd-ftruncate`, `fd-fsync-dir`, and `fd-flock`.
  - Allocation calls: `fd-fallocate` (`fallocate(fd, 0, off, len)`: reserves and zero-extends EOF) and `fd-fallocate-keep-size` (`FALLOC_FL_KEEP_SIZE`: reserves blocks, EOF unchanged).
  - Error guards: a descriptor outside `0..2^31-1` fails with `-9` (`-EBADF`) before reaching the kernel, or raises in `fd-pread`/`fd-pread-u8`, preventing 32-bit truncation aliasing; `fd-fallocate*` return `-22` for `off < 0` or `len <= 0` and `-38` (`-ENOSYS`) on the Apple and Windows PAL.
- **2 pure CRC32C builtins (`src/xa_air_rt_w1_fd.aln`, allowed under `--caps none`)**:
  - `(crc32c-u8-vec seed buf off len)` and `(crc32c-str seed s off len)` chain a finished Castagnoli CRC exactly like `dbt/crc32c-update`.
  - x86-64 uses the SSE4.2 `crc32` instruction (`rt_crc32c_hw`, about 18 ns per 128 bytes) when the startup CPUID probe (or, in C-hosted objects and libraries, the first call) finds SSE4.2 and `ALIEN_NO_SSE42=1` is unset; AArch64, Wasm and older x86-64 CPUs use a bit-identical slicing-by-4 loop (about 0.9 ns per byte).
- **7 read-only `mmap` handle builtins (`src/xa_air_rt_w1_uring.aln`)**:
  - `fd-mmap-ro` (`S_IFREG` + `fstat` EOF guard `offset + len <= st_size` against `SIGBUS`, returning an opaque spinlock-protected generation-checked handle `(gen << 8) | slot_idx`), `fd-munmap`, `fd-mmap-len`, `fd-mmap-read-u8`, and `fd-mmap-read-i64`.
  - Zero-decode bulk typed readers `fd-mmap-read-i64-vec` & `fd-mmap-read-f64-vec` allocate genuine `i64-vec`/`f64-vec` slices for checkpoints and columnar stripes.
- **7 `io_uring` batch & persistent-ring builtins (`src/xa_air_rt_w1_uring.aln`)**:
  - Ephemeral `uring-probe`, `uring-batch-pwrite-sync`, and `uring-batch-pread-u8`.
  - 64-slot persistent mapped ring handles: `uring-open` (maps SQ/CQ/SQEs once with `IORING_FEAT_SINGLE_MMAP` & transparent fallback) and `uring-close` (drains active users before unmap/close while preserving monotonic generation).
  - Direct submission: `uring-ring-pwrite-sync` and `uring-ring-pread-u8` (zero-GC direct `io_uring_enter` submission with `-EBUSY` concurrency guard and `>sq_entries` chunking).
  - In `db.storage`, `disk-db-read-ckpt-mmap`, `disk-db-put-row-fast`, and `disk-db-exec-batch-uring` build directly on these primitives.
- **8 pure SIMD gather-dot & best-first beam builtins (`src/xa_air_rt_w1_data.aln`, `src/xa_air_rt_w1_data_bytes.aln`, allowed under `--caps none`)**:
  - `f32-vec-dot-batch`, `f32-vec-dot-rows`, `f32-vec-dot-at` (4-row interleaved AVX2+FMA / NEON / scalar), `f64-beam-{reset,merge,pop,sort}`, `f32-beam-step`, and `f32-vec-rng-select`.
  - Powers `db.vector` with zero-allocation old-space FBIP updates when unshared and live `qemu-aarch64` parity.

### Variable-Schema Larger-than-RAM Paged Tables (`db.pager_schema`)

- **Layout**: one directory per table holds `pager.db` / `pager.wal` (a single `db.pager` B+Tree, so the primary index and every secondary index commit atomically through one WAL).
  - Row payloads live in `heap.dat` (append-only 4 KiB pages of `[u32 len][u32 CRC32C][i64 pk][row bytes]` records) and `schema.aps` (columns and indexes, written atomically).
- **Columns**: `i64`, `f64`, `str`, `bool` and `jsonb`, all nullable, encoded as compact tagged values.
- **Up to 7 disk secondary indexes** (`pschema-idx-create`, `pschema-idx-lookup`, `pschema-idx-range`):
  - Each entry is keyed by slot, a 26-bit order-preserving prefix of the value and the pk, and maps to the row location.
  - Every candidate is re-checked against the pk's current location (and, for inexact prefix buckets, against the stored value), so entries left by an overwrite or delete never match.
- **Durability**:
  - Changes are staged in the WAL and become durable at `pschema-commit` (in sync mode the heap is `fdatasync`ed before the WAL); every update orders its steps (new index entries, the pk entry, then old entries) so any crash prefix only leaves entries the location check filters.
  - Covered by `tests/db/w10_storage_floors_test.aln`; scales to **10M rows in a 16 MiB pool** (`168 MiB` VmHWM, [section 11](#larger-than-ram-pager--online-vacuum-vs-rocksdb-lmdb--sqlite3)).
- **Covering indexes**: `pschema-add-covering-index` keeps an index exact under every put, batch (overwrites and repeated pks) and delete, so a query skips the per-candidate primary lookup.
  - A dirty marker (pager key `-1`) is staged before the first change after each commit and reset at every commit point; an open that finds it set rebuilds the covering slots.

### Opt-In `mmap` Read Path (`db.pager_mmap`)

- **Open**: `pager-mmap-open` is `pager-open` plus a read-only mapping of `pager.db`; `pschema-open-mmap` also maps `heap.dat`. The default `pager-open` keeps the bounded pool.
- **Coherence**: a page resident in the pool is always read from its frame (it may be newer than the file); a non-resident page is current in `pager.db`, because an eviction writes a dirty page before it leaves the pool.
- **Safety**: every mapped page passed its magic, page id, layout and CRC32C check when it was first mapped; headers and child page ids are rechecked before use, so a mapped page can never steer a read outside the mapping.
- **Fallback**: a page past the mapped length, a bad header, or a failed `fd-mmap-ro` (for example `-ENOSYS` on the Apple PAL) falls back to the pool path, which also reports any error. Writes always go through the 16 MiB pool; `pager-mmap-remap` picks up growth after commits.
- **Cost**: the mapping trades memory for read speed (`618-621 MiB` VmHWM for inline tables at 10M rows vs `168 MiB` in pool mode). Covered by `tests/db/w11_pager_mmap_test.aln`.

### 3-Tier `WalWriter` Durability (`db.wal`)

`wal-writer-open` takes one `WalSyncMode`, so every handle states exactly what a commit acknowledgement means:
- **`WalSyncUnbuffered`**: one positional `pwrite` per commit. Survives `SIGKILL` (the bytes are in the OS page cache); comparable to LevelDB 1.23 `sync=false`.
- **`WalSyncBuffered`** (opt-in): a 32 KiB userspace buffer flushed when full, on a `sync=true` override, and on `wal-writer-flush`, checkpoint and close. Up to 32 KiB of acknowledged commits can be lost on `SIGKILL`.
- **`WalSyncAlways`**: `pwrite` + `fdatasync` per commit, power-loss durable; comparable to LevelDB 1.23 `sync=true`.
- **Fencing**: every writer operation returns `WalWriteOk` or `WalWriteErr` with a fenced writer, and generation-tagged tokens stop a stale handle from writing after a fence (Lean section 25). The `WalDb` handle (`wal-db-create`, `wal-db-put-row-checked`, `wal-db-flush-checked`, `wal-db-checkpoint-checked`, `wal-db-close`) builds on it.
- Covered by `tests/db/w11_wal_buf_test.aln`; benchmarked in [section 11](#fast-kv-wal-relational-wal--opt-in-jsonb-containment).

### Opt-In Fast KV WAL (`db.wal_fast`)

`wal_fast` is a separate, workload-specific WAL for dense integer keys (an account or counter table). It does not replace the relational `WalDb`, and its `ADBW/KV v1` file format is distinct:
- **Format**: a 24-byte header (magic, base LSN, checkpoint count, CRC32C), then fixed 48-byte records (magic, LSN, PK, three signed 61-bit values, CRC32C), all little-endian, so record `n` sits at offset `24 + 48 * n`.
- **Ownership**: `wal-fast-create` / `wal-fast-open` return a `WalFastLog`; claim its affine buffer once with `wal-fast-state` and thread the returned `!u8-vec` through every `wal-fast-put` / `wal-fast-flush`.
  - One owner per log (no shared handles across actors). Keys lie in `[0, capacity)`, and the buffer holds frame scratch plus the dense key index, avoiding hashing, allocation, and schema checks per put.
- **Modes** (`WalFastMode`):
  - `FastUnbuffered`: one positional write before each acknowledgement (survives `SIGKILL`).
  - `FastSync`: adds `fdatasync` (power-loss durable).
  - `FastBuffered` (opt-in): buffers up to 32 KiB in userspace (can lose acknowledged commits on `SIGKILL`).
- **Recovery and fencing**:
  - A CRC-bad or partial final record of at most 48 bytes is a torn tail and is dropped; corruption anywhere else fails closed.
  - Uncertain I/O fences every alias via a generation-tagged one-shot token. `wal-fast-checkpoint` uses temp file + `rename` + directory `fsync` and returns a fresh generation; close via `wal-fast-close` or discard buffered writes via `wal-fast-abort`.
- Covered by `tests/db/w12_wal_gin_test.aln`, Lean section 29, and 500 chaos-swarm trials; benchmarked in [section 11](#fast-kv-wal-relational-wal--opt-in-jsonb-containment).

### Inline Small-Row Leaves, Gap Leaves & Opt-In JSONB Columns (`pager_inline`, `pager_gap`, `pager_schema_jsonb`)

- **Inline tables** (`pschema-open-inline`): rows whose compact `pager_inline` encoding is at most 64 bytes live directly in the primary B+Tree (`pk * 32` to `pk * 32 + 31`, slot 31 holding the head word), so lookups are a single leaf range read with zero heap writes; larger rows overflow to `heap.dat`.
  - Updates write new data words into slots disjoint from the old row before updating the head, so every crash prefix retains a complete row; read rows with `pschema-cur-row`.
- **Gap leaves** (`pager_gap`): a second insert next to a leaf's insert cursor re-lays the leaf with a gap at the cursor, cutting instructions on clustered single puts (`7.39 G` to `6.68 G` over 1M puts, `9.6%`). Sorted batches skip the radix sort, 4+ appended keys log as one bulk record, and sequential appends split without shifting entries.
- **Opt-in JSONB columns** (`pager_schema_jsonb`): core `pager_schema` stores `jsonb` values as raw `DbBytes` without importing `db.jsonb`. Import `db.pager_schema_jsonb` for `pschema-jsonb`, `pschema-val-jsonb`, and validating `pschema-put-jsonb` / `pschema-put-batch-jsonb`.
- **mmap helpers**: `pager-mmap-run` serves short ranges from one window read, and `pager-mmap-scan-mask` scans inline row heads.
- Covered by `tests/db/w12_pager_inline_test.aln`; benchmarked in [section 11](#larger-than-ram-pager--online-vacuum-vs-rocksdb-lmdb--sqlite3).

### Write Buffer, Streaming Sorted Runs & No-WAL Bulk Ingest (`pager-open-wb`, `pager-nowal`, `pschema-nowal`)

- **Write buffer (`pg/pager-open-wb dir cap sync rows`)**:
  - `pager-put` and `pager-put-batch` log each put to the WAL immediately (preserving commit durability) and buffer updates inside borrowed tail frames of the same pool (at most one-eighth of the pool, zero extra memory; pools below 64 frames disable buffering).
  - Full buffers flush via the sorted batch path (also flushed before scans, deletes, update batches, checkpoints, close, or `pager-wb-flush`). `pager-get` and `pager-mmap-get` read buffered keys directly, and crash recovery replays logged puts past the last flush marker.
- **Streaming sorted runs**: strictly ascending runs past a leaf's last key copy straight into the leaf tail as one bulk record; append splits log only the old leaf's sibling link, and merged runs emit one multi-insert record.
- **No-WAL bulk ingest (`pg/pager-nowal st 1`, `pschema-nowal`)**:
  - Disables per-commit WAL writes so changes become durable at the next checkpoint (`pager-checkpoint`, close, switching off, or boundary checkpoint). Pre-checkpoint pages are never overwritten in place, and each checkpoint commits via one WAL block so crashes recover atomically.
  - Requires at least 512 pool frames; use for restartable bulk loads, not acknowledged transactions.
- **One-pass batch load path**: `inl-encode-batch` fuses column type checks into one-pass string encoding, strictly ascending batches fill leaves directly without rescanning or sorting, and each WAL block builds in one payload buffer (`26.82 G` user instructions for a 10M no-WAL load; `30.23 G` with WAL).
- Covered by `tests/db/w13_pager_ceilings_test.aln`, Lean section 34, and 600 chaos-swarm trials; benchmarked in [section 11](#larger-than-ram-pager--online-vacuum-vs-rocksdb-lmdb--sqlite3).

### Opt-In Online Vacuum (`db.pager_vacuum`)

`db.pager` keeps allocated pages after deletes or bulk-load cutoffs. Import `db.pager_vacuum` (never imported by core modules) to measure and reclaim slack online:

- **`pv/pager-vacuum-stats st`**: checkpoints (flushing any write buffer), walks the on-disk tree, and populates `pv/pager-vacuum-ix` registers (`PV-*`): live keys, file bytes/pages, reachable vs dead pages, free leaf slots, compacted page count, and `PV-DEAD-PCT`.
- **`pv/pager-vacuum st`**:
  - Checkpoints, streams live entries along the leaf chain into `pager.db.vac` as a freshly bulk-built tree (95% full leaves, both meta slots, zero holes), `fdatasync`s it, confirms an empty WAL, atomically renames over `pager.db`, `fsync`s the directory, and reopens with the same pool, sync flag, write buffer, and mapping (in WAL mode).
  - Returns found `1` with reclaimed bytes, or found `0` with a `PV-ERR-*` code leaving the original database open and untouched.
- **`pv/pschema-vacuum st`**: compacts a `db.pager_schema` table's primary rows and covering/secondary indexes in one pass while preserving schema registers, heap fd, and heap mapping (`heap.dat` is append-only).
- **Crash contract**: `pager.db` is untouched until the atomic rename. Crashes before rename leave only an unused `pager.db.vac`; crashes after rename leave the `fdatasync`ed compact file beside an empty WAL. Failed `sys-rename` (`EIO`) rolls back to the original cleanly.
- **Measured compaction** ([`results_pager_w11.json`](../bench/db/results_pager_w11.json)): a 50,000-row inline table with 80% of rows deleted shrinks from `2,478,080` to **`528,384 B`** (**78.7%** smaller, **4.69x**) with full row, index, and scan parity across reopen and subsequent mutations.
- Verified by `tests/db/w14_pager_vacuum_test.aln` (including 20 `strace` fault-injection children covering `fdatasync` `EIO`, `pwrite` `ENOSPC`, and `rename` `EIO`/`SIGKILL`), Lean section 39, and 700 chaos-swarm trials.

---

## 6. Unified AlienGraph (`db.graph`, `db.graph_sql`)

Instead of stitching together separate relational, graph, and invalidation stacks, AlienDB implements the AlienGraph Object/Edge model natively over its packed cache-line B+Tree (`IntOrdTree`):

```lisp
(import db.graph :as gr)
(import db.graph_sql :as gsql)

;; Pure embedded AlienGraph
(let* ((g0 (gr/graph-register-inverse (gr/graph-empty) 'peer 'peer))
       (g1 (gr/graph-obj-add g0 1 'service "gateway"))
       (g2 (gr/graph-obj-add g1 2 'service "router"))
       ;; Atomic bidirectional inverse maintenance + O(1) count + time-ordered B+Tree
       (g3 (gr/graph-edge-add g2 1 'peer 2 1700000001 "primary"))
       (cnt (gr/graph-edge-count g3 1 'peer))                    ;; => 1 in O(1)
       (top (gr/graph-edge-range g3 1 'peer 0 10))               ;; => newest-first (time DESC, id2 DESC)
       (hop2 (gr/graph-2hop-neighbors g3 1 'peer 5 5)))          ;; => 2-hop distinct neighbor count
  ...)
```

**Consistency guarantees**:
- **Atomic inverses**: forward + inverse updates land in one persistent snapshot (proved in Lean 4 for both distinct and self-inverse types).
- **Exact counts**: `edge_count` stays exact across add, overwrite and delete, with versioned tombstones.
- **SQL export**: the opt-in `gsql/graph-render-ddl` and `gsql/graph-render-edge-range-sql` render the graph schema and edge-range queries as parameterized PostgreSQL / SQLite SQL for review and export.

For multi-node AlienDB deployments, use the `ALNR` cluster of [section 7](#7-distributed-clusters-multi-process-alnr-tcp-raft--change-streams-dbacr_dist_alnr-dbacr_raft_tcp).

---

## 7. Distributed Clusters: Multi-Process `ALNR`, TCP Raft & Change Streams (`db.acr_dist_alnr`, `db.acr_raft_tcp`)

AlienDB's distributed stack runs on the multi-process TCP / mTLS `ALNR` engine: every shard replica is an independent OS process with its own durable `DiskDb`.

Opt-in modules layer sharding, 2PC, quorum replication, online split/merge, and rolling membership (`acr_dist_alnr*`), plus multi-process TCP Raft (`acr_raft_tcp`).

Additional opt-in layers add distributed AQL and joins (`acr_dist_aql_{alnr,push,join}`, [section 8](#distributed-aql-over-live-alnr-shards-dbacr_dist_aql_alnr)), exactly-once change streams (`acr_dist_stream`), and authenticated transport (`acr_mtls`, `acr_alnr_client`).

### Real Multi-Process TCP Raft (`db.acr_raft_tcp`)

`acr_raft_tcp.aln` runs each Raft replica in an independent OS process over loopback `127.0.0.1` TCP sockets (`lib/acr_net.aln`) with:
- Length-prefixed CRC32C-framed RPCs (`<= 4 MiB`), monotonic deadlines, and fail-closed `fdatasync` persistence of `raft_meta.bin` (`term`, `voted_for`, `applied_idx`) and `raft_log.bin` before granting votes or acknowledging `AppendEntries`.
- Content-CRC32C-verified `SnapReq` snapshot installation and Raft Section 6.4 ReadIndex linearizable reads.
- Tested end-to-end in `tests/db/raft_tcp_test.aln` with real `SIGKILL` (`kill -9`) leader termination (**~327 ms** failover election, **~78 ms** restarted-leader catch-up to byte-identical CRC32C state).

### Native Binary `ALNR` v1 RPC Server & WAL Group Commit (`db.acr_alnr_srv`)

`acr_alnr_srv.aln` serves AlienDB to network clients without SQL text or the PostgreSQL wire protocol:
- **Framing**:
  - Every request and reply starts with a 13-byte little-endian header (`"ALDB"`, `u32` body length, `u8` opcode, `u32` request id) with a 1 MiB body cap enforced before accumulation; replies echo opcode/id and lead with a status byte (`0` OK, `1` not found, `2` invalid, `3` rejected, `4` unavailable/uncertain, `5` response too large).
  - Keys, deltas and sums are canonical signed 61-bit integers; trailing bytes and unknown nested opcodes are rejected before anything reaches storage.
- **Opcodes**: `PING`, `GET`, `PUT`, `DEL`, `RANGE` (up to 4,096 rows), AQL `SUM >=` (`aq/aql-sum-ge`), the 4-write `TRANSFER` (account, branch, teller, history), `BATCH`, `CHECKPOINT`, sync mode and `STATS` (commits, batches, active clients, mode, max batch).
- **`OP_PIPELINE` (opcode 12)**: one exchange carries a `u32` count of `(u8 opcode, u32 size, body)` entries for opcodes 1..8; the reply repeats that layout with status-prefixed sub-bodies in request order.
  - Entries are independent transactions and reads observe earlier successful writes; consecutive writes share one WAL flush, and reads or malformed sub-bodies act as ordering barriers, not pipeline-wide rollbacks.
  - Nested pipelines and control opcodes are rejected, an invalid envelope executes nothing, and an oversized sub-reply becomes status `5` (Lean section 24).
- **Group commit**:
  - One `DiskDb` owner actor processes requests in mailbox order and commits each drained group in one WAL write; with `fsync` every group ends in one `fdatasync` before any reply, while `async` acknowledges after the OS append and runs a periodic `fdatasync`.
  - Application errors in one request never discard the other valid requests of its group, and an uncertain I/O error fences the handle. Request ids are correlation only: never blindly retry an uncertain non-idempotent write.
- **TLS**: `rpc/alnr-srv-dispatch` adapts a complete authenticated payload to an `acr_mtls` listener (TLS 1.3 with a pinned server key and a client PSK); the caller authenticates and authorizes every operation.
- Verified live by `tests/db/acr_alnr_srv_w10_test.aln` (`--acr`); benchmarked against PostgreSQL 17.2, with separate pipeline and mTLS arms, in [section 11](#alnr-v1-rpc-vs-postgresql-172-tpcb-1-rtt--6-rtt).

### Multi-Process Distributed `ALNR` Cluster (`db.acr_dist_alnr`)

Every shard replica is an independent OS process (the same binary started with `--dan-node`, routed by `da/dist-alnr-child-p`) with its own durable `DiskDb` WAL directory and TCP port:
- **Nodes (`db.acr_dist_alnr_node`)**: a node owns one contiguous route-key interval (the key itself, or a 30-bit mix in hash mode); every mutation, including its ownership sequence bump, is one WAL transaction.
  - A primary ships each committed mutation to its followers as a `REPL` frame and acknowledges only after a strict majority of its replica group holds it. Reply status `6` means not owner, `7` migrating and `8` not primary.
- **Sessions and routing**: `da/dist-alnr-session` keeps persistent TCP sessions and a routing view rebuilt from `HEALTH` replies, so ownership changes from splits, merges and failover are discovered, never assumed. Point calls are `da/dist-alnr-put` / `-get` / `-del` / `-range` / `-agg-sum`.
- **2PC**: `da/dist-alnr-transfer` certifies read versions at `PREPARE` and records the commit decision durably on the primary participant (presumed abort); it returns `TxCommitted`, `TxAborted` or `TxInDoubt`, and `da/dist-alnr-recover` resolves every in-doubt prepare after crashes (Lean section 26).
- **Search**: `da/dist-alnr-vec-search`, `da/dist-alnr-fts-search` (a statistics round, then globally normalized BM25 scoring) and `da/dist-alnr-hybrid` (RRF) fan out in parallel and merge at the coordinator; `dist-alnr-oracle-*` give single-node reference answers for tests.
- **Elasticity and faults**: `da/dist-alnr-split` / `da/dist-alnr-merge` freeze the moved interval, export, import and drop with checksum verification; `da/dist-alnr-kill9`, `-restart` and `-promote` drive failover.
- Verified by the live Jepsen-style `tests/db/w11_dist_alnr_jepsen_test.aln` (real `kill -9` of shard processes); benchmarked in [section 11](#multi-process-distributed-alnr-scaling--keep-alive-mtls-pool).

### Pipelined Group Commit, Paged Moves, Follower Rejoin & Keep-Alive mTLS Pool (`acr_dist_alnr*`, `db.acr_alnr_client`)

- **Shard group commit**:
  - Connection workers forward every buffered frame as one batch; the owner plans queued writes against a virtual snapshot and appends them in one WAL write.
  - On the `fsync` tier without followers, a syncer actor runs `fdatasync` while the owner keeps appending, pure reads serve from the last durable snapshot, and write replies wait for a covering `fdatasync` (fail-stop status `4` on error). Replicating primaries batch with a 100 µs window and ship one `REPL` burst.
- **Last-agent 2PC**: `COMMIT_LA` certifies, applies and records the decision at the primary participant in one durable transaction; delta writes need no read round, and abort tombstones fence a late `PREPARE` or `COMMIT_LA` against recovery and the reaper.
- **Online moves and rejoin**:
  - `da/dist-alnr-move-paged` copies a range in 256 KiB cursor pages with dirty-key tracking and delta sync, verified by `(rows, KV sum)` checksums.
  - `da/dist-alnr-rejoin` pins a primary snapshot, installs it on a restarted follower, and replays the WAL tail (`da/dist-alnr-wait-followers` awaits attach); `da/dist-alnr-reap-online` resolves aged in-doubt prepares under live 2PC traffic.
- **Keep-alive mTLS pool (`db.acr_alnr_client`)**:
  - `alnr-pool-open` with `alnr-pool-mtls-cfg` holds one TLS 1.3 session per slot (pinned Ed25519 key, PSK proof once per connection) for `alnr-pool-call` and `alnr-pool-pipeline`; `alnr-mtls-srv-start` is the matching keep-alive server adapter.
  - Requests that provably did not execute reconnect automatically; uncertain outcomes are reported without blind retry (20 connect/`PING`/close cycles verified with zero descriptor growth).
- Verified by `tests/db/w12_dist_rejoin_mtls_test.aln`, Lean section 31, and 400 live-cluster chaos-swarm trials; benchmarked in [section 11](#multi-process-distributed-alnr-scaling--keep-alive-mtls-pool).

### Async Fast Path, Rolling Membership & Snapshot-Stream Rejoin (`acr_dist_alnr*`)

- **Zero-wait async fast path**: on the buffered (`async`) tier, a primary without followers commits each batch directly against the committed snapshot (one in-memory execution, one buffered WAL append, zero commit window) and replies immediately.
  - The `fsync` tier keeps coalesced group commit with `fdatasync` before every ack, and client sessions skip per-call liveness probes within 2 ms of the last reply.
- **Durable membership (table 6)**:
  - One row stores the group's epoch, replica count, and member ports. `OP_ADD_REPLICA` (62) and `OP_REMOVE_REPLICA` (63) carry expected epoch, target port, and new member set as ordinary replicated writes that bump the epoch and shift the quorum base without pausing writers.
  - Stale epochs fail with status `3`, idempotent repeats answer `0` without bumping epoch, and the primary attaches or streams snapshots only to member ports.
- **Coordinator**: `da/dist-alnr-remove-replica` removes a failed or decommissioned replica, `da/dist-alnr-add-replica` spawns and joins a fresh follower with an empty directory, and `da/dist-alnr-members` reports epoch, replica count, ports, and installed snapshot chunks.
- **Snapshot-stream rejoin (`OP_SNAP_CHUNK`, 64)**:
  - A follower past the 4,096-entry replication log pins the primary snapshot (`REJOIN` stage 0) and pulls tables 1, 2, 3, 4, and 6 in CRC32C-checked `<= 64 KiB` cursor chunks (retrying a bad CRC up to 3 times).
  - Installs are idempotent and hold seq at 0 until the final ownership row lands (preventing half-installed promotion), after which the primary replays the WAL tail and attaches the follower to quorum.
- Verified by `tests/db/w13_dist_aql_membership_test.aln` (live `rf = 3` writers, follower `kill -9`, `REMOVE_REPLICA`/`ADD_REPLICA`, snapshot-stream rejoin past WAL retention, leader `kill -9` failover, exact `SUM`/`COUNT` durability, and stale-epoch fencing).

### Live Multi-Shard Change Streams (`db.acr_dist_stream`)

The opt-in `db.acr_dist_stream` streams committed KV mutations from every shard of a multi-process `db.acr_dist_alnr` cluster through one `db.acr_dist_aql_alnr` session (plaintext TCP or keep-alive mTLS, every shard polled in parallel):
- **`CDC_SINCE` (72)**: given a cursor seq and max count (`ds/dist-stream-max-seqs`, 4,096), a shard primary reads committed mutations `(seq, op, key, value)` and high-water seq from its replication log without blocking writers (including 2PC rows). Replicated primaries answer only with a majority attached; non-primaries refuse.
- **`DistChangeStream` API**: `ds/dist-stream-open` starts from high water and `ds/dist-stream-resume` resumes from saved `(group id . seq)` watermarks; `ds/dist-stream-poll` returns per-shard ascending `DStreamEv` events.
  - Manage lifecycle with `ds/dist-stream-watermarks`, `-high-water`, `-groups`, and `-close`, or push `SEvents` batches to a subscriber actor via `ds/dist-stream-subscribe` / `-unsubscribe`.
- **Delivery contract**: exactly once per `(shard, seq)`. Watermarks advance only past delivered events; failed or leaderless shards rediscover the new primary from `HEALTH` with continuous seq numbering, while cursors outside the 4,096-seq window fail closed with a gap error.
- **Measured** ([`results_dist_aql_w13.json`](../bench/db/results_dist_aql_w13.json)): 4 shards, 4 writers, `4,000/4,000` events delivered exactly once (0 duplicates), `51,668` events/s, publish to receive **p50 132 us**, p99 `702 us`.
- Verified by `tests/db/w14_dist_join_stream_test.aln` (mTLS stream + 4x3 `fdatasync` failover resume), Lean section 42, and 700 chaos-swarm trials.

---

## 8. AlienQL (AQL) Query Engine, Distributed AQL & SQL Rendering

AlienDB executes AlienQL only. Queries are typed Alien values (`aq/AqlPred`, `aq/AqlPlan`) evaluated directly over immutable `DbSnap` snapshots; there is no SQL parser, no SQL executor and no PostgreSQL wire server.

### AQL Engine (`db.aql`) & Composite Indexes (`db.cidx`)
- **Access paths**: `aq/aql-pk`, `aq/aql-pk-range`, `aq/aql-idx-eq` / `aq/aql-idx-range` (hash and ordered secondary indexes) and `aq/aql-cidx-seek` / `aq/aql-cidx-prefix` / `aq/aql-cidx-range` over a `cx/Cidx` composite index. Rows are the snapshot's own `(vec DbVal)` value vectors (zero copy).
- **Composite indexes**:
  - `cx/cidx-of-snap` builds a persistent `(a, b, ...)` index whose keys use an order-preserving, NUL-free encoding (exact IEEE-754 `f64` order with `-0.0 == +0.0` and `NaN` last, sign-correct 61-bit integers, escaped text and bytes).
  - `cx/cidx-put` enforces `UNIQUE` (NULL tuples exempt) and `cx/cidx-maintain` replays staged `TxnOp`s.
- **Pipeline**: `aq/aql-filter` / `aq/aql-where` with SQL three-valued logic (`AqlEq` ... `AqlBetween`, `AqlIn`, `AqlIsNull`, `AqlAnd` / `AqlOr` / `AqlNot`), `aq/aql-project`, stable `aq/aql-order-by`, `aq/aql-limit`, `aq/aql-distinct`, `aq/aql-top-k`.
- **Aggregates**: `aq/aql-agg` (`COUNT(*)`, `COUNT`, `SUM`, `MIN`, `MAX`, `AVG`; integer sums are exact and fail with `DbErrRange` past 61 bits, real sums are Neumaier-compensated), `aq/aql-agg-merge` for distributed partials, `aq/aql-agg-group`, and the columnar SIMD `aq/aql-sum-ge`.
- **Windows**: `aq/aql-win-row-number`, `aq/aql-win-rank`, `aq/aql-win-dense-rank`, `aq/aql-win-running-sum` (overflow-checked), `aq/aql-win-moving-avg` and `aq/aql-win-lag-lead` over sorted partitions.
- **Joins**: `aq/aql-hash-join` (O(N+M)) and `aq/aql-sort-merge-join`, `INNER` / `LEFT`, multi-key, with `-0.0 == +0.0` and NULL / `NaN` keys never matching; both return the same multiset.
- **Plans & materialized views**: `aq/aql-run` evaluates an `AqlPlan` tree (scan, ranges, filter, project, order, limit, distinct, hash / merge join, group); `aq/aql-matview-create` / `-refresh` / `-query` / `-drop` keep precomputed results with advisory `aq/aql-matview-stale-p`.
- **Multimodal (`db.aql_multi`)**: `am/aql-vec-knn`, filtered `am/aql-vec-knn-where` (adaptive HNSW), exact `am/aql-vec-exact`, `am/aql-fts` (BM25), `aq/aql-rrf` / `am/aql-hybrid` (Reciprocal Rank Fusion), `am/aql-jsonb-contains` / `am/aql-jsonb-path-eq`, and `am/aql-graph-1hop` / `-2hop` / `-bfs`.
- Verified by `tests/db/aql_engine_w10_test.aln` (`--strict-types -O2`).

### Distributed AQL over Live `ALNR` Shards (`db.acr_dist_aql_alnr`)

This opt-in module runs typed AQL over the KV table `(id, val, ver)` of a live multi-process `db.acr_dist_alnr` cluster (never imported by core or lite modules). Shards evaluate pushdown (`db.acr_dist_aql_push`), and every result matches the single-node reference `daq/dist-aql-oracle-*` over the union of rows:

- **Sessions**: `daq/dist-aql-open` spawns one shard client actor per replica with a keep-alive TCP or mTLS (`DaqTls`) connection. Rounds issue requests to all primaries in parallel and retry on a refreshed `HEALTH` view if a shard is migrating (`7`), no longer primary (`8`), or unreachable.
- **`daq/dist-aql-scan`**: `SELECT * WHERE id BETWEEN lo AND hi AND pred ORDER BY id LIMIT n` via `SCAN_FILTER` (65), returning `<= n` rows per shard in `<= 4,096`-row cursor pages merged in pk order.
- **`daq/dist-aql-agg`**: `COUNT(*)`, `COUNT`, `SUM`, `MIN`, `MAX`, and `AVG` (optionally `GROUP BY floor(col / width)`) via `AGG` (66); shards return mergeable per-group partials matching `aq/aql-agg-group` / `aq/aql-agg`.
- **`daq/dist-aql-topk`**: `ORDER BY keys, id LIMIT k` via `TOPK` (67), k-way merged at the coordinator to match a global sort + `LIMIT k`.
- **`daq/dist-aql-rrf`**: pushes multiple rankings to every shard in one round, merges globally per ranking, and fuses via Reciprocal Rank Fusion (`1 / (k + rank)`, ties by pk).
- **mTLS**: `daq/dist-aql-tls-new` and `daq/dist-aql-tls-write` write `<cluster base>/mtls.cfg` (`0600`) with an Ed25519 identity and PSK before `da/dist-alnr-launch`. Children routed to `daq/dist-aql-node-main` expose a keep-alive TLS 1.3 front end on the 4th `READY` port (`da/danproc-tport`).
- Verified by `tests/db/w13_dist_aql_membership_test.aln` (9 query shapes across 4 live shards over TCP and mTLS, wrong-PSK rejection, zero descriptor growth across 10 mTLS cycles); benchmarked in [section 11](#distributed-aql-pushdown-joins-secondary-indexes--change-streams).

### Distributed AQL Joins & Secondary-Index Scatter-Gather (`db.acr_dist_aql_join`)

The opt-in `db.acr_dist_aql_join` runs over `daq/DaqSess` (never imported by core or lite modules) with three shard opcodes matching single-node `dj/dist-aql-oracle-*` semantics (`probe ++ build`, `NULL`/`NaN` non-matching, `LEFT` NULL padding, pk-ordered cursor-paginated replies):

- **`dj/dist-aql-broadcast-join` (`BJOIN`, 69)**: ships a compact build relation (`dj/dist-aql-build-norm`) to every primary for local hash join (`INNER`/`LEFT`) and k-way merges in pk order (fails closed with `nil` if the build relation exceeds one frame).
- **`dj/dist-aql-copart-join` / `dj/dist-aql-copart-agg` (`CJOIN`, 70)**: shard-local join of KV rows with the co-partitioned document table on `id` (zero shuffle); `copart-agg` pushes down `COUNT`, `SUM(val)`, and body bytes with fail-closed 61-bit overflow checks.
- **`dj/dist-aql-sec-idx-eq` / `dj/dist-aql-sec-idx-range` (`SIDX`, 71)**: `val = v` or `lo <= val <= hi` via each shard's lazily built sorted `(val, pk)` index over the committed snapshot, merged in pk order.
- Verified by `tests/db/w14_dist_join_stream_test.aln` (4 shards over TCP and mTLS), Lean section 41, and 700 chaos-swarm trials; benchmarked in [section 11](#distributed-aql-pushdown-joins-secondary-indexes--change-streams).

### Cost-Based Optimizer (`db.aql_opt`)
- **Statistics**: `ao/aql-analyze` gathers the row count and, per column, distinct non-null values, nulls, extrema and at most sixteen equi-depth buckets. `ao/aql-opt-catalog` binds statistics to one exact immutable `DbSnap`, so indexes and estimates cannot drift; `ao/aql-opt-add-composite` builds a composite index from the catalog's own rows.
- **Planning**: `ao/aql-opt-plan` takes relations with local predicates, join edges and a projection, picks access paths (PK, secondary, composite or scan) and an inner-join order by estimated cost (relative page and tuple work, not time), and `ao/aql-opt-execute` runs the plan through `db.aql`. Results are unordered bags unless the caller orders them.
- **Explain and render**: `ao/aql-explain` returns the plan tree (node, estimated rows, cost, index, children) without executing it; opt-in `am/aql-opt-render-sql` (`db.aql_multi`) delegates parameterized SQL generation to `sql_render` and never executes SQL.
- **Multimodal (`db.aql_multi`)**: `am/aql-opt-vector` builds a verified bitmap for narrow filters and uses adaptive HNSW traversal for broad ones; `am/aql-opt-fts` uses the BM25 inverted index.
- Plan equivalence is modeled in Lean section 27; benchmarked in [section 11](#cost-based-optimizer-copy-on-write-branching--agent-memory).

### O(1) Copy-on-Write Branching & Time Travel (`db.branch`)
- `br/branch-create` starts a branch at a root and time; `br/branch-fork` shares the entire persistent root and history with no traversal or copying (`7.36 ns` at 100k rows).
- `br/branch-commit` appends a monotonically numbered revision with a caller-supplied LSN and timestamp (branch-local), and the previous branch value stays valid.
- `br/branch-as-of` returns the historical `DbSnap` at or before an LSN for ordinary read-only AQL; `br/branch-revision-as-of` returns the revision itself.
- `br/branch-diff` computes an exact row-only diff (`Inserted`, `Updated`, `Deleted`) in table-id then PK order; DDL is not a row change.
- `br/branch-merge` performs a 3-way merge from an explicit common ancestor and returns `Merged` or `Conflicted` with `MergeConflict` rows (table, key, base, ours, theirs); commit the merged root separately. Modeled in Lean section 28.

### SQL Rendering Only (`db.sql_render`)
- `sr/db-render-ddl` renders `TableSchema` to PostgreSQL or SQLite DDL with strict `CHECK` whitelisting; every `CHECK` body is parenthesized, so a bare bool column or `t`/`nil` renders as `CHECK (active)` or `CHECK (TRUE)`.
- `sr/db-render-query` optimizes `QueryAst` via `opt-query-plan` and emits **mandatory parameterized SQL** (`$1` for PostgreSQL, `?1` for SQLite) plus `sr/db-render-explain` (`PkSeek`, `HashIdxSeek`, `OrdIdxRange`, `SeqScan`).
- `sr/sql-quote-ident` rejects control bytes, NUL bytes, empty identifiers, and oversized names fail-closed.
- The rendered text is for external databases and exports; AlienDB itself never parses or executes it.

### 1M Vectors & Zero-Clang AArch64 AOT (`db.vector_1m`)
- **1M vectors (`vector_1m`, `vector_1m_io`) and adaptive filtered HNSW (`vector`)**:
  - `CompactSq8` / `CompactSq2` / `CompactBq1` IVF indexes hold 1,000,000 x 128-d vectors in **133.5 / 42.0 / 26.7 MiB** of index RAM (peak RSS `209-263 MiB` with exact `f32` disk rerank).
  - `hnsw-search-filtered-adaptive` picks an exact SIMD pre-filter scan (selectivity `<= 2%`), an ACORN-style 2-hop expansion (`2%-30%`) or an inline-bitmap beam (`> 30%`); `am/aql-vec-knn-where` (`db.aql_multi`) uses it for predicate-filtered k-NN.
- **Pager write batches**: `pg/pager-put-batch` applies a batch in ascending key order (stable LSD radix sort in `pager_wb`, the last put of a repeated key wins) and merges each run of keys that falls into one cached leaf in one pass, while every key is still WAL-logged as its own record.
- **Zero-clang AArch64 AOT**:
  - `tests/db/w9_strict_aot_test.aln` (store, `sql_render` `CHECK`, `aql` + `cidx`, `fts`, `jsonb`, `vector` and a 5,000-key file-backed pager with reopen) passes 7/7 sections under `--strict-types -O2` on x86-64.
  - Also passes as an `--target aarch64-linux --bin` ELF under `qemu-aarch64` without any external assembler, linker or C compiler.

### Native SIMD Vector Search & Zero-ETL AlienDW HTAP (`db.vector`, `db.dw_bridge`)

Cross-shard transactions run as `ALNR` 2PC with durable decisions and `da/dist-alnr-recover` ([section 7](#multi-process-distributed-alnr-cluster-dbacr_dist_alnr)).

- **Native SIMD Vector Search (`db.vector`)**:
  - Pure `--caps none --strict-types` `HnswIndex`, `FlatVecIndex`, and `IvfSq8Index` over contiguous `f32-vec` slabs with L2 (`<->`), Cosine (`<=>`), and Inner-Product (`<#>`) metrics, tombstone deletion, filtered hybrid `DbSnap` metadata+vector search, and `AVEC` v1 binary codec.
  - Beats C++ `-O3 -march=native` `hnswlib` v0.8.0 on 10k x 128-d HNSW (**23,528 QPS / 956 ms build** vs `16,866 QPS / 1,274 ms build` at higher Recall@10) and runs **38x-46x** faster than DuckDB 1.1.3 on exact flat SIMD (`10,614 QPS`).
- **Zero-ETL AlienDB <-> AlienDW HTAP (`db.dw_bridge`)**:
  - `db-colseg->dw-stripe` and `db-snap->dw-table-fast` hand AlienDB's packed `ColSegment` vectors directly into AlienDW `DwStripe`/`DwTable` (**71.8x-82.7x faster** than row-by-row ingest: `1.48-1.63 ms` vs `117-123 ms` for 50k rows).
  - `htap-actor-*` (with ephemeral-proxy RPC mailbox isolation) streams committed CDC deltas to lock-free analytical snapshots (**178,312 tx/s** OLTP + **1,099 rollups/s** OLAP concurrently with bit-exact checksum parity).

### Opt-In JSONB GIN & Covering Tuples (`db.jsonb_gin`)

- **Containment**: `jsonb-gin-build` indexes leaf path / value and container-type postings over a `(vec Jsonb)`; `jsonb-gin-contains` intersects sorted postings and confirms with exact `jsonb-contains?`, so matches on different elements of one array never combine into a false result. `jsonb-gin-has-key` answers key existence.
- **Persistence**: `jsonb-gin-put` and `jsonb-gin-del` return new snapshots that share the base and copy only the affected posting lists.
- **Covering tuples (`JsonbMultiExprIdx`)**: `jsonb-multi-expr-idx-build` (or `jsonb-gin-add-composite-path`) keys documents by a tuple of paths such as `(city, role, active)`; `jsonb-multi-expr-idx-lookup` encodes from JSONB, and `jsonb-multi-expr-idx-lookup-key` takes a prepared key from `jsonb-multi-expr-idx-key` (with numeric canonicalization so `1` and `1.0` match).
- Covered by `tests/db/w12_wal_gin_test.aln`, Lean section 30, and 600 chaos-swarm trials; benchmarked in [section 11](#fast-kv-wal-relational-wal--opt-in-jsonb-containment).

### Opt-In Agent Memory (`db.ai_memory`)

- **Model**: `mem-new` creates a `MemSpace` for one embedding dimension; `MemItem` rows carry namespace, text, `f32` embedding, timestamp, importance weight, entity ids, and opaque metadata. `mem-put`, `mem-put-batch`, and `mem-delete` publish the relational root alongside HNSW, BM25, and graph indexes with explicit LSNs and clocks.
- **Recall**: `mem-recall` ranks dense, BM25 and 2-hop graph evidence with recency decay (`lambda-per-ms`, future timestamps clamped), optionally scoped by namespace or metadata, in a deterministic `(score desc, pk asc)` order. A candidate pool of `0` selects exhaustive ranking.
- **Episodes**: `mem-fork-episode` is an O(1) copy-on-write fork over `db.branch`; `mem-diff-episode` lists changes and `mem-commit-episode` merges back, returning `MemConflicted` instead of a partial merge. `mem-as-of` reads an earlier revision.
- Covered by `tests/db/w12_aimem_htap_test.aln`, Lean section 32, and 500 chaos-swarm trials; benchmarked in [section 11](#cost-based-optimizer-copy-on-write-branching--agent-memory).

### Opt-In Live HTAP CDC (`db.dw_live_bridge`)

- `live-open` builds an AlienDW table from one `DbSnap` table. Each signed 512-PK range owns one immutable columnar stripe with zone maps.
- `live-apply-ops`, `live-apply-snap` and `live-apply-wal` apply a committed micro-batch (inserts, updates and deletes) and repack only the touched ranges; the next snapshot must advance the LSN and transaction id strictly. `live-query-exact` runs AlienDW AQL on the live table, and `live-watermark` reports the applied LSN.
- `COUNT` / `SUM` / `MIN` / `MAX` parity with a full `dw-db-ingest-snap` rebuild is checked by 500 chaos-swarm trials and proved for `COUNT` / `SUM` in Lean section 32.

### Opt-In Live Zero-ETL HTAP into AlienDW `DwDeltaTable` (`db.dw_htap_delta`)

- **Open**: `htap-delta-open` builds an `HtapDeltaSession` from one `DbSnap` table and its `TableSchema`, packing columns directly (zero `DwVal` boxing) with `DwStrDict` string dictionary encoding (`htap-delta-open-opts` toggles it) backed by AlienDW `DwDeltaTable` (`lib/dw/htap_delta.aln`).
- **Apply**:
  - `htap-delta-apply-batch` ingests a committed `TxnOp` micro-batch with strictly increasing `(tx-id, lsn)`; upserts and deletes suppress replaced rows via exact PK liveness and zone-map pruning.
  - `htap-delta-apply-wal` replays raw `ADBW` bytes through `db.wal/wal-replay`, streaming commits past the watermark, truncating torn tails, and failing closed on corruption, stale epochs, or schema/PK mismatches.
- **Query and compact**: `htap-delta-query-aql`, `htap-delta-query-plan`, and `htap-delta-query-exact` query an O(1) live snapshot (`htap-delta-query-snapshot`); `htap-delta-compact` folds delta stripes into the base while preserving watermark and results.
- Verified by `tests/db/w13_htap_dw_delta_test.aln`, Lean section 38, and 600 chaos-swarm trials; benchmarked in [section 11](#live-zero-etl-htap-dwdeltatable-multi-shard-cdc--encrypted-backups).

### Opt-In Multi-Shard HTAP Collector (`db.dw_dist_htap`)

- **Open**: `dist-htap-open` (or `dist-htap-open-opts`) takes disjoint `ShardRange`s (`dist-htap-uniform-ranges`), one `DbSnap` per shard, and the `TableSchema`, building one `DistHtapCollector` over an AlienDW `DwDeltaTable` (`db.dw_htap_delta`, `DwStrDict` on by default).
- **Apply**: `dist-htap-apply-shard-batch` accepts out-of-order shard arrivals while requiring each shard's LSN to strictly increase (`dist-htap-watermark` / `-watermarks`) and checking PK range membership. Stale, duplicate, and out-of-range batches fail closed without modifying state.
- **Query and verify**: `dist-htap-query-aql`, `-plan`, `-exact`, and `-snapshot` query the live table; `dist-htap-compact` folds stripes (also automatic past threshold); `dist-htap-rebuild-union` and `dist-htap-verify-parity` cross-check against a full union rebuild.
- Verified by `tests/db/w14_dist_htap_backup_enc_test.aln` (4- and 8-shard interleaved batches across `DwStrDict`, `i64`, and `f64`), Lean section 43, and 700 chaos-swarm trials; benchmarked in [section 11](#live-zero-etl-htap-dwdeltatable-multi-shard-cdc--encrypted-backups).

### Opt-In Encrypted Backups (`db.backup_enc`, `ADBE` v1)

`db.backup_enc` is pure (`--caps none --strict-types`), running identically on native, mobile, and `wasm32` hosts over `lib/crypto.aln` and `lib/crypto_safe.aln` (never imported by core modules; callers perform file I/O):

- **Format**: a 64-byte authenticated header (magic `ADBE`, version `1`, cipher suite, monotonic generation, base LSN, 16-byte salt, chunk size, chunk count, plaintext length, reserved zero), followed by plaintext chunks (64 KiB default, up to 16 MiB) each sealed with a 16-byte tag.
- **Suites**: Suite 1 (`BACKUP-CIPHER-CHACHA20-POLY1305`) uses ChaCha20-Poly1305; Suite 2 (`BACKUP-CIPHER-AES256-GCM-SIV`) uses RFC 8452 AES-256-GCM-SIV for nonce-misuse resistance. Both derive a 32-byte subkey and 12-byte base nonce via HKDF-SHA256 over `"aliendb-backup-v1" || header`.
- **Integrity & anti-rollback**:
  - Chunk nonces XOR the base nonce with the little-endian chunk index, and AAD binds header, chunk index, and final-chunk flag so reordering, duplication, truncation, trailing bytes, or header edits fail closed.
  - All-zero keys and salts fail in constant time, `backup-enc-open` guards chunk-size and length arithmetic against fixnum wrap, and `min-expected-gen` enforces anti-rollback.
- **API**:
  - Payload sealing/opening: `backup-enc-seal` / `-opts` (Suite 1), `backup-enc-seal-siv` / `-opts` (Suite 2), `backup-enc-seal-suite-opts`, `backup-enc-open`, and `backup-enc-parse-header`.
  - Database export/restore: `backup-enc-snap-export` / `-siv` (live `DbSnap` + optional WAL tail) and `backup-enc-snap-restore` / `-with-wal`. Supply a fresh CSPRNG 16-byte salt per backup.
- **Measured throughput**: about **150 MB/s** (`151.6` seal / `140.7 MB/s` open on a 1 MiB Suite 1 payload).
- Verified by `tests/db/w14_dist_htap_backup_enc_test.aln`, Lean section 43, and chaos-swarm trials.

---

## 9. Embedded Mobile & C-ABI (`--lib` for iOS, macOS, Android, Linux)

Compile `lib/db/embed_c.aln` (or your own `(export-c ...)` module importing `db.*`) with `--lib` to embed AlienDB natively inside Swift, Objective-C, Kotlin/JNI, C, or C++ apps with zero external assembler:

```bash
# Linux x86-64 relocatable .o + deterministic C99/C++ header + Clang modulemap
build/alien --target x86-64-linux --lib -O2 --lib-dir lib \
  --file lib/db/embed_c.aln --out-obj build/alndb_linux.o \
  --emit-header build/alndb.h --emit-modulemap build/module.modulemap

# Apple Silicon macOS / iOS / iOS Simulator Mach-O arm64 .o
build/alien --target aarch64-apple-darwin --lib -O2 --lib-dir lib \
  --file lib/db/embed_c.aln --out-obj build/alndb_darwin.o --emit-header build/alndb.h
build/alien --target aarch64-apple-ios --lib -O2 --lib-dir lib \
  --file lib/db/embed_c.aln --out-obj build/alndb_ios.o --emit-header build/alndb.h

# Android AArch64 ELF64 .o
build/alien --target aarch64-linux-android --lib -O2 --lib-dir lib \
  --file lib/db/embed_c.aln --out-obj build/alndb_android.o --emit-header build/alndb.h
```

From C / Swift / JNI, call `alien_lib_init()` once, invoke exported `alndb_*` functions directly (checking `alien_last_error()`), and tear down cleanly with `alien_lib_thread_detach()` + `alien_lib_shutdown()`.

See `bench/db/bench_embed_c.c` for a complete same-process C harness compiling cleanly under `-O3 -Wall -Wextra -Werror`.

### Pure AQL `wasm32` & ARM64 Edge Library (`db.embed_wasm`)

`embed_wasm.aln` is a pure `--caps none --strict-types` AlienQL library with zero SQL parser and zero JS glue.

It bundles `DbSnap` tables over `db.store`, ordered B+Tree secondary indexes, `ColSegment` SIMD sums, HNSW and flat vector recall, BM25 full-text search and incremental reactive views, exported as `alndb-wasm-*` functions:

```bash
build/alien --target wasm32 --caps none --strict-types -O2 --lib-dir lib \
  --file lib/db/embed_wasm.aln --out-obj /tmp/alndb.wasm
```

`tests/db/w10_wasm32_test.aln` compiles it and checks every export against independent JS ground-truth checksums on Node.js and Bun (each reported as `[SKIP]` when absent).

The same module builds as AOT `--lib` objects for 6 targets (`gzip`; recorded sizes in `bench/db/results_edge_w10.json`):
- `wasm32-unknown-unknown`: `224.5 KiB` (stripped `--lib --wasm-strip`: `167.6 KiB`)
- `aarch64-apple-darwin`: `195.4 KiB`
- `aarch64-apple-ios`: `198.4 KiB`
- `aarch64-linux-android`: `195.9 KiB`
- `aarch64-linux`: `195.9 KiB`
- `x86-64-linux`: `219 KiB`

### Featherweight Lite Profiles (`db.embed_lite_wasm`, `db.embed_lite_c`)

Both lite profiles import only core modules (`db.types`, `db.store`, `db.embed_wasm_accounts`, and `db.embed_lite_core`, plus `db.wal` for C-ABI), shipping zero vector, FTS, JSONB, graph, or SQL-render code:
- **`embed_lite_wasm`**: pure `--caps none --strict-types` `wasm32` library with `DbSnap`, ordered B+Tree secondary index, `ColSegment` sums, packed `alndb_put_batch`, in-Wasm staged builds, and reactive views (10 exports). Size: **32.6 KiB** gzip (`33,387 B` gz / `84,732 B` raw with `--wasm-strip --wasm-compact --wasm-no-eh --wasm-min-pages 16`, `16`-page `1.0 MiB` startup) vs `82.3 KiB` full `embed_wasm` (`219,118 B` raw), **10.08x** smaller than `sql.js`.
- **`embed_lite_c`**: C-ABI profile (PK lookups, B+Tree, `ColSegment`, pure WAL/checkpoint round trip, reactive aggregates) at **177.5 KiB** gzip on arm64 Darwin, **181.5 KiB** on AArch64 Linux, and **193.1 KiB** on x86-64.

```bash
build/alien --target wasm32 --caps none --strict-types -O2 --lib --wasm-strip --wasm-min-pages 16 --lib-dir lib \
  --file lib/db/embed_lite_wasm.aln --out-obj /tmp/alndb_lite.wasm
build/alien --target aarch64-apple-darwin --strict-types -O2 --lib --lib-dir lib \
  --file lib/db/embed_lite_c.aln --out-obj /tmp/alndb_lite_darwin.o
```

### Affine Host-Row Staging (`db.embed_wasm_host_rows`)

`embed_wasm_host_rows` targets hosts that produce rows one at a time in JavaScript. Build it with `--caps ffi` (not `--caps none`):
- `alndb_stage_row(ptr, idx, pk, balance, code)` writes one 24-byte little-endian row into caller-owned linear memory after rejecting null, misaligned and wrapping spans (up to 4 GiB); `alndb_put_staged_batch(ptr, n, thresh)` commits the staged rows into one snapshot and secondary index.
- The module has no Wasm imports and keeps no persistent database roots: only the caller's buffer survives a call. Overflow past 200k rows poisons the batch, and a duplicate PK aborts it atomically (Lean section 33).
- Measured on 10,000 rows with a 16 MiB Wasm nursery: **6.85 ms** vs `19.49 ms` for `sql.js` on Node and **7.55 ms** vs `16.54 ms` on Bun ([section 11](#edge-webassembly-wasm32-vs-sqljs--adbw-v3-wasm-wal)).

### Crash-Safe Portable Wasm WAL (`db.embed_wasm_wal`)

`embed_wasm_wal` lets a browser, edge or mobile host keep a durable log of a Wasm `DbSnap` without giving the module any I/O. It is pure (`--caps none --strict-types`) and builds native or as `wasm32 --lib`:
- **Format (`ADBW` v2 / v3, little-endian)**:
  - 36-byte header (magic, version, caller schema id, generation, base LSN, base length, header CRC32C) plus a mandatory CRC-checked base holding every row (v3 binary snapshots, see [below](#adbw-v3-binary-snapshots-dbembed_wasm_wal)).
  - Followed by one frame per commit (length, opcode `1` put / `2` delete / `3` batch, LSN, header CRC32C, payload, whole-frame CRC32C); separate from `db.wal` v1 and `wal_fast`.
- **Write**: `wasm-wal-init` starts a zero-LSN generation from an empty schema template; `wasm-wal-append-put`, `wasm-wal-append-del` and `wasm-wal-append-batch` encode one commit each with the next consecutive LSN; `wasm-wal-checkpoint` serializes all rows as a new base and keeps the snapshot LSN.
- **Recover**: `wasm-wal-replay` returns the snapshot, the last LSN and the valid byte offset. Only a truncated final append is dropped; any complete corrupt frame, wrong schema id or generation, or LSN gap is an error.
- **Host contract**: serialize writers, append at the returned offset after durably truncating a recovered tail, and acknowledge a commit only after its bytes are durable. A checkpoint writes the new generation to staging, persists and publishes it atomically, and only then deletes the old one.
- Verified by `tests/db/w13_wasm_wal_test.aln` (native), `tests/db/fixtures/w13_wasm_wal_host.cjs` (real `wasm32 --lib` builds with zero imports on Node 24 and Bun 1.3.11), Lean section 35, and 600 chaos-swarm trials.

### Stripped Release Wasm & Wasm WAL Persistence (`--wasm-strip`)

- **Native release stripping (`--wasm-strip`)**: the compiler omits debug custom sections (`name`) directly during `--wasm-strip --wasm-min-pages 16` builds (modeled in Lean section 40 and differential-checked against plain builds minus debug sections).
- **Sizes** ([`results_lite_sizes_w12.json`](../bench/db/results_lite_sizes_w12.json)):
  - `embed_lite_wasm`: **32.6 KiB** gzip (`33,387 B` gz / `84,732 B` raw, `16`-page `1.0 MiB` startup, **10.08x** smaller than `sql.js`).
  - `embed_lite_c`: **177.5 KiB** (`181,807 B`) arm64 Darwin, **181.5 KiB** (`185,875 B`) AArch64 Linux, **193.1 KiB** (`197,712 B`) x86-64.
  - Peak solo linear memory on `sum_ge(50000)` dropped to **193 pages (`12.1 MiB`)** from `2,395 pages` (`149.7 MiB`, **-137.6 MiB**), staying within `<= 1,010 / 1,024` pages across 20x repeated `build_10k_single` + 20x `sum_ge(50000)` (`results_edge_w10.json`).
- **Zero-allocation ingestion fast path**: `embed_wasm_accounts` loads ordered lanes into an empty snapshot when PKs are strictly ascending (falling back to general puts otherwise) and fills `ColSegment` PKs directly (Lean section 40).
- **Persistence vs `sql.js`** ([`results_wasm_wal_w14.json`](../bench/db/results_wasm_wal_w14.json)): persisting a 100-row commit appends and `fdatasync`s a `6,228 B` `embed_wasm_wal` delta vs `sql.js`'s `278,528 B` full export (**44.7x** fewer bytes; full timings in [section 11](#edge-webassembly-wasm32-vs-sqljs--adbw-v3-wasm-wal)).

### `ADBW` v3 Binary Snapshots (`db.embed_wasm_wal`)

- **Binary table layout**: `wasm-wal-checkpoint` writes a v3 base with a table count and one section per nonempty table (table id, schema version, codec, row count, payload length).
  - Codec 1 packs PK and schema-order signed `i61` values in 8-byte lanes; codec 0 preserves length-prefixed canonical rows for other column types.
  - Because rows are stored in ascending PK order, `wasm-wal-replay` bulk-loads each table and rebuilds indexes in one pass (empty snapshots still write the 4-byte v2 base; commit frames are unchanged).
- **Compatibility**: v2 logs replay unchanged, while nonempty v3 bases require v3-capable recovery readers (**upgrade every recovery reader before publishing nonempty v3 checkpoints**).
  - Hosts storing headers separately use `wasm-wal-encode-header-version` (version `2` or `3`) and preserve the version alongside base size, LSN, and generation; the 16 MiB budget includes v3 table headers.
- **Measured `ADBW` v3 vs v2** (16 MiB nursery, 9 samples; [`results_wasm_wal_w14.json`](../bench/db/results_wasm_wal_w14.json)):
  - **Cold checkpoint reload:** **8.33 ms** vs `97.85 ms` on Node (**11.7x**); **12.24 ms** vs `121.13 ms` on Bun (**9.9x**).
  - **Full reload (1,000 commits + query + torn-tail repair):** **24.48 ms** vs `116.24 ms` on Node (**4.75x**); **26.23 ms** vs `129.27 ms` on Bun (**4.93x**).
  - **Checkpoint publish & codec:** **12.87 ms** (Node, `4.89 ms` single-buffer codec) / **15.53 ms** (Bun, `6.71 ms` codec); size drops from `682,044 B` to `440,064 B`.
  - **100-row commit persistence:** writes `6,228 B` vs `278,528 B` (**44.7x** less write amplification) and runs **3.38x** (Node, `4.24` vs `14.31 ms`) and **3.56x** (Bun, `1.84` vs `6.53 ms`) faster than `sql.js` `db.export()`.
- Covered by `tests/db/w13_wasm_wal_test.aln` and `tests/db/fixtures/w13_wasm_wal_host.cjs`, with frame bounds proved over extracted code in `AlienDbExtractedProof.lean`.

### Dogfooding Apps (`examples/db/`)

Two self-tested applications exercise AlienDB end to end ([`examples/db/README.md`](../examples/db/README.md)):
- **[`notes_web_app.aln`](../examples/db/notes_web_app.aln)**: an AlienWeb notes service (`web.router`, `web.server`, `web.html`, `web.types`) backed by `db.pager_schema`, live `db.embed_reactive_core` subscriptions, and `POST /api/backup` sealing rows with `db.backup_enc` Suite 2 (AES-256-GCM-SIV).
  - `--self-test` drives live HTTP on an ephemeral port and checks recompute parity, escaping, tamper/key/rollback rejection, fresh-directory restore, and restart durability.
- **[`offline_wasm_app.aln`](../examples/db/offline_wasm_app.aln)** with **[`offline_wasm_demo.mjs`](../examples/db/offline_wasm_demo.mjs)**: an offline-first task ledger built as `wasm32 --lib --caps none --wasm-strip --wasm-min-pages 16` over `db.embed_wasm_wal`.
  - The zero-dependency ESM host only persists bytes (portable to IndexedDB, OPFS, or `localStorage`), tearing tails, recovering committed prefixes, rejecting corruption, checkpointing to new generations, and rejecting stale ones on Node and Bun.
- **CI**: [`tests/db/w15_dogfood_apps_test.aln`](../tests/db/w15_dogfood_apps_test.aln) builds and runs both apps (plus a non-ACR `db.embed_reactive` driver via `--link-exe`, `[SKIP]` without `cc`; Bun `[SKIP]` when absent) requiring exit `0` and `lingering=0`, wired into `make test-db` (**63/63** suites).

```bash
build/alien --acr --strict-types -O2 --lib-dir lib --file examples/db/notes_web_app.aln --out-elf /tmp/notes-app
/tmp/notes-app -- --self-test
build/alien --target wasm32 --lib --caps none --strict-types -O2 --wasm-strip --wasm-min-pages 16 \
  --lib-dir lib --file examples/db/offline_wasm_app.aln --out-obj /tmp/offline.wasm
node examples/db/offline_wasm_demo.mjs /tmp/offline.wasm
```

---

## 10. Formal Verification, Deterministic Chaos & Differential Fuzzing

- **Native Certifying Verifier (`--verify-native`)**
  - **Artifact**: `tests/db/verify_txns.aln`
  - **Scope & Guarantee**: **10 contracts, 215 VCs, 150 kernel certs** (~35 ms, pure `--caps none`): 61-bit balance transfer conservation, FCW SI commit guard, WAL non-interleaved FSM, AlienGraph refill-version fencing, O(1) `edge_count` non-negativity, overflow-safe shard modulo.
- **Extracted Lean 4 Contracts (`--verify`)**
  - **Artifact**: `tests/db/verify_txns.aln`
  - **Scope & Guarantee**: **10 mechanically extracted Lean 4 theorems (`0 sorry`)** compiled directly from the Alien AST.
- **Hand-Modeled Lean 4 Safety Proofs (`--verify-acr-file`)**
  - **Artifact**: `bench/verify/db/AlienDbSafety.lean`
  - **Proof count & audit**: **356 sealed public theorems** (`154` private helpers, `510` total; `0 sorry`, `0` custom axioms, `#print axioms` audited on every public theorem under Lean 4.36.0). Combined with the `68` extracted-code theorems and `10` `--verify` contracts, AlienDB totals **`434` public proofs** (`424` sealed Lean 4.36.0 theorems).
  - **Core storage, MVCC, SSI & graph**: secondary index coherence, WAL crash-recovery atomicity and fail-closed FSM, MVCC immutability, FCW SI lease/schema guards, Cahill et al. True SSI (write-skew, read-only, phantom-range, sticky-GC), relational optimizer rewrites, and AlienGraph count exactness & refill safety.
  - **2PC, mmap & delta replay**: stateful cross-shard 2PC `CoordLog` recovery and conservation, stateful `MmapTable` lifecycle ABA immunity and reader/close mutual exclusion, and multi-key delta+WAL replay with fail-closed LZ4 decoding.
  - **Distributed SSI, AQL & `cidx`**: broadcast/left join equivalence with `NULL` padding, distributed SSI cross-shard pivot aborts, elastic shard merge linearizability, `cidx` order-preserving NUL-free keys, `aql` hash/sort-merge/nested-loop join equivalence, aggregate shard homomorphism, and materialized-view refresh.
  - **`ADBW`, `APG1` & `ALNR` pipelines (sections 24-28, 40 theorems)**:
    - `ADBW` group-commit framing and torn-tail recovery, `APG1` leaf packing and `pager_schema` coherence, coalesced `ALNR` `OP_PIPELINE` fencing (8), and generation-tagged `WalWriter` tokens / bulk `OrdTree` ingest (8).
    - Multi-process `ALNR` 2PC recovery and quorum safety (8), `aql_opt` plan equivalence (7), and O(1) CoW branching / 3-way merge / reactive deltas (9).
  - **Fast WAL, GIN, rejoin, agent memory & lite gate (sections 29-33, 44 theorems)**:
    - `wal_fast` durability, fencing, and torn-tail recovery (9); `jsonb_gin` zero false negatives/positives and covering-tuple exactness (9).
    - Pipelined group commit, paged split/merge, follower rejoin, and exact-once mTLS close (9); `ai_memory` hybrid ranking and `dw_live_bridge` parity (9); core/lite import-graph allowlist and affine Wasm staging (8).
  - **Pager ceilings, Wasm WAL, membership, dist AQL & HTAP delta (sections 34-38, 50 theorems)**:
    - Pager write buffer, no-WAL crash barrier, mmap fencing, and 16 MiB pool budget (10); portable Wasm WAL codec and accounts fast-path fallback (10).
    - Async fast-path guard, rolling membership, and snapshot-chunk rejoin (10); distributed AQL pushdown merge soundness (10); live HTAP `DwDeltaTable` parity (10).
  - **Online vacuum, release stripping, joins, change streams & encrypted backups (sections 39-43, 50 theorems, 35 private lemmas)**:
    - Online vacuum (`pager.db` preserved on pre-rename errors, empty WAL before rename, key conservation, zero dead pages) and staged-block `EIO` fixes (10).
    - Native `--wasm-strip` preservation and zero-allocation ordered-lane load equivalence (10).
    - Broadcast `INNER`/`LEFT` and co-partitioned join oracle parity, aggregate homomorphism, `SIDX` exactness, and 2PC `COMMIT` reply holding (10).
    - Change-stream watermark monotonicity, exact dedup, quorum/high-water gating, fail-closed gaps, and leaderless-window rediscovery (10).
    - `dw_dist_htap` vector watermarks plus `ADBE` suite dispatch, header-bound HKDF info, zero key/salt rejection, fixnum length guard, unique chunk nonces, and anti-rollback (10).
- **Extracted-Code Lean 4 Proofs**
  - **Artifacts**: `bench/verify/db/AlienDbExtracted.lean` (extracted by `alien-lean` from 11 shipped `lib/db` modules), `bench/verify/db/AlienDbExtractedProof.lean`, `bench/verify/db/check-db-extraction.aln`
  - **Proof count & audit**: **68 sealed public theorems** (`48` private lemmas, `116` total; `0 sorry`, Init-only, every public theorem `#print axioms` audited) stated directly over the extracted Alien definitions with no hand-written model in between.
  - **Scope (storage & edge):** `backup_enc` `ADBE` v1 bounds; `embed_wasm_wal` `ADBW` v2/v3 frame and overflow bounds; `types` u60/i61 caps; `pager_wb` `APG1` `fixp`/`layout_word` injectivity; `pager_vacuum` error-code distinctness; `pager_inline` entry/word bounds.
  - **Scope (HTAP, Wasm & cluster):** `dw_dist_htap` `ShardRange` ownership and disjointness; `embed_reactive_core` PAL buffer disjointness and 128-bit sum; `embed_wasm_accounts` row-count cap and linear-memory bounds; `acr_dist_alnr` interval routing and `move-ranges`; `sql_render` SQLi identifier whitelist.
  - **Drift gate**: `check-db-extraction.aln --check` re-runs `alien-lean` and fails on any byte drift; `make verify-db` runs it before checking both Lean files.
- **Deterministic Crash Simulation & Live Jepsen**
  - **Artifacts**: `tests/db/run_db_tests.aln`, `tests/db/w11_dist_alnr_jepsen_test.aln`
  - **Scope & Guarantee**: **100 deterministic `ChaosDisk` crash seeds** (power loss, torn WAL tails, bit flips, EIO fencing) plus a live multi-process `ALNR` Jepsen suite (real `kill -9`, 2PC recovery, quorum replication, and failover).
- **Corruption, SSI & AQL Suites**
  - **Artifacts**: `tests/db/w9_chaos_suite_test.aln`, `tests/db/aql_engine_w10_test.aln`
  - **Scope & Guarantee**: **600/600** corruption and torn-frame cases, **500/500** SSI chaos schedules, and full AQL engine, composite-index, join, window, aggregate, and materialized-view checks.
- **Chaos & Property Swarms (`12,100` total trials, `0` failures, `lingering=0` processes)**
  - **AQL & storage swarm (`tests/db/w10_aql_chaos_c6_test.aln`, `1,300` trials):** 500 `cidx` ordering/range trials, 500 `aql` differential join/aggregate/matview trials, and 300 adversarial pager/WAL/JSONB/FTS/HNSW corruption inputs.
  - **Optimizer, branching, WAL & live 6-process cluster swarm (`tests/db/w11_chaos_c7_test.aln`, `1,800` trials):** 500 `aql_opt` oracle plans, 400 branching/merge trials, 400 bulk `OrdTree` trials, 400 3-tier `WalWriter` trials, and 100 live 2x3 `acr_dist_alnr` 2PC/quorum trials.
  - **Fast WAL, GIN, agent memory, HTAP & mTLS cluster swarm (`tests/db/w12_chaos_c8_test.aln`, `2,500` trials):** 500 `wal_fast`, 600 `jsonb_gin`, 500 `ai_memory`, 500 `dw_live_bridge`, and 400 live `acr_dist_alnr` TCP/mTLS + Wasm staging trials.
  - **Pager ceilings, Wasm WAL, HTAP delta, dist AQL & membership swarm (`tests/db/w13_chaos_c9_test.aln`, `3,000` trials):** 600 pager (`pager-open-wb`, `pager-nowal`, `pager-mmap-get`), 600 `embed_wasm_wal` (400 native + 200 live `wasm32 --lib` under Node), 600 `dw_htap_delta`, 600 live 4-shard dist AQL (TCP/mTLS), and 600 live `rf = 3` rolling-membership trials.
  - **Vacuum, release Wasm, multi-shard HTAP, joins & streams swarm (`tests/db/w14_chaos_c10_test.aln`, `3,500` trials; `strace`/Node `[SKIP]` if absent):**
    - 700 `pager_vacuum` / `pschema-vacuum` trials including real `strace` fault injection (`fdatasync` `EIO`, `pwrite64` `ENOSPC`, `renameat` `EIO`/`SIGKILL`).
    - 700 native `--wasm-strip`, ordered-lane load, and `embed_wasm_wal` trials (200 live `wasm32 --lib` under Node).
    - 700 4-/8-shard `dw_dist_htap` + `backup_enc` Suite 1/2 trials.
    - 700 live 4-shard broadcast/co-partitioned join and `SIDX` trials alternating TCP and mTLS.
    - 700 live 4x3 replicated change-stream trials with leader failover and leaderless-window rediscovery.
- **Differential & Storage/Wire Chaos Fuzzers**
  - **Artifacts**: `tests/db/fuzz_db_test.aln`, `tests/db/fuzz_storage_wire_test.aln`
  - **Scope & Guarantee**: **3,150+ seeded fuzz cases** testing packed B+Tree bulk delete/reinsert, 500 corrupt mutations + every-offset truncation across Manifest/Ckpt/WAL codecs (`xa-try` 0 traps), multi-table SI schedules, and SQL rendering quoting.
  - Also verifies AQL SIMD/index/scalar aggregate parity, 256-slot `fd-mmap-*` ABA exhaustion, and 1..128-entry `io_uring` batch boundaries under `--gc-size 65536`.
- **Durability & Security Hardening Invariants (verified across `63/63` CI suites):**
  - **Pager & `pager_schema`:** `sync=0` WAL `fdatasync` barrier before checkpoint publication, single-`pwrite` WAL block writes, per-file vacuum generation word to fence stale readers across online compaction, and `O_CREAT|O_EXCL|O_NOFOLLOW` temp staging for `schema.aps.tmp`.
  - **WAL & `wal_fast`:** 32 KiB batched checkpoint writes in `wal_fast`, streaming chunked WAL replay to bound recovery memory, and sticky `last-ckpt-err` latching so failed checkpoints never silently advance.
  - **Distributed 2PC & Raft:** 2PC payload digest verification and durable primary epoch fencing across `acr_dist_alnr*`, plus Raft torn-tail atomic truncation and corrupt-metadata fail-closed startup in `acr_raft_tcp`.
  - **Dogfooded apps:** persisted monotonic `backup_gen` anti-rollback counter and atomic `CDashboard` state updates in `examples/db/notes_web_app.aln`.

---

## 11. Head-to-Head Benchmarks (7 Databases + Mobile Hardware)

All comparisons use identical datasets, schemas, and strictly asserted bit-exact checksums (`bench/db/bench_aliendb.aln`, `bench/db/bench_graph_alndb.aln`, `bench/db/bench_oss_dbs.cpp`, `bench/db/bench_embed_c.c`).

**AlienDB (AlienQL)** is the native typed path (`db.dsl` queries, `db.store`, `db.aql`, `db.pager`, `db.vector`, `db.fts` and `db.jsonb` called directly); AlienDB has no SQL execution path to benchmark. OSS rows come from the recorded runs named in each table; where a row was not measured it shows `--`.

<blockquote>

**`OLTP, WAL & DISTRIBUTED`**

- **Durable OLTP:** `14,323 TPS` durable TPCB with `fsync` (`1.6x-1.7x` PostgreSQL 17.2 across all `8` configs)
- **Distributed `ALNR`:** `262.9k` 8-shard async ops/s and `6,330` `fsync` 2PC transfers/s (`4,604` on 2x3 quorum, quiet-window baseline)
- **10M bulk ingest:** `1.62x` faster than LMDB (no-WAL `mmap`, `7/7` sweep) and `2.80x` faster than RocksDB (WAL-logged pool)
- **Live Zero-ETL HTAP:** `202.8x` faster incremental delta apply vs stock rebuild (`331 us` apply, `1.46 ms` E2E; `1.10 ms` 4-shard 50k)

</blockquote>

<blockquote>

**`EMBEDDED, EDGE WASM & SIZE`**

- **Embedded reads & analytics:** `2.9x-9.1x` faster `500k` PK lookups (`55.01 ms`) and `5.8x-57.8x` faster `1M` columnar aggs (`1.38 ms`)
- **Compact footprints:** `32.6 KiB` gz `embed_lite_wasm` (`10.08x` smaller than `sql.js`; `82.3 KiB` full multimodal) and `177.5 KiB` gz arm64 Darwin C-ABI
- **Edge Wasm queries & WAL:** Bun `5/5` `#1` (`16m` `1.31x` full / `1.61x` lite, `2.04x` staged); `ADBW` v3 single-buffer checkpoint codec `4.89 ms` (`4x` faster) and `3.38x-3.56x` faster 100-row commit persist (`4.24` / `1.84 ms`)

</blockquote>

<blockquote>

**`PROOFS & RELIABILITY`**

- **Machine-checked proofs:** `434` public proofs (`356` model + `68` extracted-code across `11` modules + `10` `--verify`, `0 sorry`)
- **Strict build gate:** `64/64` `lib/db` modules passing `--strict-types -O2` and `63/63` CI suites
- **Chaos testing:** `12,100` chaos-swarm trials (`0` lingering processes)

</blockquote>

Every number above comes from `bench/db/results_*.json`; jump to a full breakdown below:
- [Pager & Vacuum](#larger-than-ram-pager--online-vacuum-vs-rocksdb-lmdb--sqlite3) · [`ALNR` vs PostgreSQL 17.2](#alnr-v1-rpc-vs-postgresql-172-tpcb-1-rtt--6-rtt) · [Edge `wasm32` & Wasm WAL](#edge-webassembly-wasm32-vs-sqljs--adbw-v3-wasm-wal) · [Lite Profile Sizes](#lite-profile-binary-sizes)
- [WAL & JSONB GIN](#fast-kv-wal-relational-wal--opt-in-jsonb-containment) · [Distributed `ALNR` & mTLS](#multi-process-distributed-alnr-scaling--keep-alive-mtls-pool) · [Distributed AQL, Joins & Streams](#distributed-aql-pushdown-joins-secondary-indexes--change-streams)
- [Live HTAP & Encrypted Backups](#live-zero-etl-htap-dwdeltatable-multi-shard-cdc--encrypted-backups) · [Current Ceilings & Known Limits](#current-ceilings--known-limits)

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/db-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/db-1-light.svg"><img src="assets/bench/db-1-light.svg" alt="AlienDB: 500k PK Lookup (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/db-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/db-2-light.svg"><img src="assets/bench/db-2-light.svg" alt="AlienDB: 50k Secondary Index (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/db-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/db-3-light.svg"><img src="assets/bench/db-3-light.svg" alt="AlienDB: 1M Columnar Agg (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/db-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/db-4-light.svg"><img src="assets/bench/db-4-light.svg" alt="AlienDB: 50k Bulk Load (ms)" width="390"></picture>
</p>

### Linux x86-64: AlienDB (AlienQL) `-O2` vs 6 Popular Open-Source Databases (3-run median, ms)

**Headline results:**
- **500k PK lookups:** **55.01 ms** (**2.9x** LMDB, **4.5x** SQLite 3.54.1 `:memory:`, **5.7x** LevelDB, **9.1x** RocksDB).
- **50k secondary index lookups:** **11.66 ms** (**4.0x** LMDB, **4.3x** SQLite `:memory:`, **9.0x** LevelDB, **9.7x** RocksDB).
- **1M columnar aggregation:** **1.38 ms** (**5.8x** DuckDB, **6.9x** LMDB, **28.2x** LevelDB, **29.7x** SQLite, **57.8x** RocksDB).
- **50k bulk load:** **21.16 ms** (**1.2x** DuckDB, **1.9x** LMDB, **2.3x** LevelDB, **2.4x** SQLite, **5.1x** RocksDB).
- **2k transactions (in-memory & buffered WAL):** **1.39 ms** `:mem` (**1.5x** SQLite `:mem`); buffered WAL `gc100` (**3.22 ms**) beats LevelDB `sync=off` (`3.39 ms`) and RocksDB `sync=off` (`5.00 ms`), while single-txn buffered WAL (`t1_buf`) is **6.34 ms**.
- **2k transactions (Tier 2 `fdatasync`):** 50-txn group commit `gc50` takes **101.72 ms** (**47.5x** vs RocksDB per-txn sync `4,830.12 ms`, **50.4x** vs LevelDB per-txn sync `5,126.21 ms`, **135.6x** vs LMDB per-txn sync `13,795.80 ms`; note `gc50` amortizes 50 transactions per `fdatasync` vs rivals' per-txn sync). Single-txn `aliendb_t2_sync` is **5,847.19 ms** on shared btrfs (where 2,000 individual `fdatasync` calls dominate ~99% of wall time at ~2.4-2.9 ms/call), while dedicated `db.wal_fast` `FastSync` beats LevelDB `sync=true` (**5,242.6** vs `5,729.8 ms`, **1.09x**, [`results_wal_w11.json`](../bench/db/results_wal_w11.json)).

<details>
<summary>Full Linux x86-64 7-database benchmark breakdown (3-run median, ms)</summary>

- **AlienDB (AlienQL) `-O2`**
  - **W1: 500k PK:** **55.01**
  - **W2: 50k SecIdx:** **11.66**
  - **W3: 20x Agg (1M):** **1.38** col (32.5 row)
  - **W4a: 50k Bulk:** **21.16**
  - **W4b: 2k Tx (`:mem` / buffered WAL / `fdatasync`):** **1.39** `:mem` / **6.34** `t1_buf` (**3.22** `gc100`) / **5,847.19** single-txn T2 sync (**101.72** 50-txn `gc50`)
- **LMDB 0.9.33**
  - **W1: 500k PK:** 161.59
  - **W2: 50k SecIdx:** 46.62
  - **W3: 20x Agg (1M):** 9.56
  - **W4a: 50k Bulk:** 39.28
  - **W4b: 2k Tx (`:mem` / buffered WAL / `fdatasync`):** 14.13 (`NOSYNC`) / 13,795.80 (`SYNC`)
- **SQLite3 3.54.1 (`:memory:` & WAL)**
  - **W1: 500k PK:** 247.41
  - **W2: 50k SecIdx:** 50.00
  - **W3: 20x Agg (1M):** 41.01
  - **W4a: 50k Bulk:** 51.35
  - **W4b: 2k Tx (`:mem` / buffered WAL / `fdatasync`):** 2.09 (`:mem`) / 16.04 (`WAL OFF`) / 53.61 (`WAL NORMAL`)
- **LevelDB 1.23**
  - **W1: 500k PK:** 311.12
  - **W2: 50k SecIdx:** 104.78
  - **W3: 20x Agg (1M):** 38.95
  - **W4a: 50k Bulk:** 49.20
  - **W4b: 2k Tx (`:mem` / buffered WAL / `fdatasync`):** 3.39 (`off`) / 5,126.21 (`on`)
- **RocksDB 9.7.3**
  - **W1: 500k PK:** 501.83
  - **W2: 50k SecIdx:** 113.38
  - **W3: 20x Agg (1M):** 79.74
  - **W4a: 50k Bulk:** 108.62
  - **W4b: 2k Tx (`:mem` / buffered WAL / `fdatasync`):** 5.00 (`off`) / 4,830.12 (`on`)
- **Valkey / Redis 8.0.1 (pipe)**
  - **W1: 500k PK:** 283.45
  - **W2: 50k SecIdx:** --
  - **W3: 20x Agg (1M):** --
  - **W4a: 50k Bulk:** 38.78
  - **W4b: 2k Tx (`:mem` / buffered WAL / `fdatasync`):** 1.60 (pipelined) / 43.77 (1-RTT)
- **DuckDB 1.1.3 (`:memory:`)**
  - **W1: 500k PK:** 65,937.55
  - **W2: 50k SecIdx:** 6,606.99
  - **W3: 20x Agg (1M):** 7.96
  - **W4a: 50k Bulk:** 26.15
  - **W4b: 2k Tx (`:mem` / buffered WAL / `fdatasync`):** 523.15

</details>

AlienDB (AlienQL) is measured via `bench/db/bench_aliendb.aln`. Where OSS leads: LevelDB `sync=false` (`2.612 ms`) beats the relational `WalSyncUnbuffered` path (`4.771 ms`), while opt-in `wal_fast` beats LevelDB (`1.847 ms` unbuffered, `5,242.6` vs `5,729.8 ms` `fdatasync`, [WAL & JSONB GIN](#fast-kv-wal-relational-wal--opt-in-jsonb-containment)).

### AlienGraph Entity-Link Graph (10k Nodes, 200k Edges; 3-run median, ms)

**Headline results:**
- **Load 200k edges:** **21.83 ms** (**2.2x** DuckDB, **2.6x** LMDB).
- **`obj_get` 200k:** **3.24 ms** (**13.6x** LMDB, **25.6x** SQLite3).
- **`edge_range` 50k:** **6.03 ms** (**4.7x** LMDB, **11.1x** SQLite3).
- **`edge_count` 200k (`O(1)`):** **4.96 ms** (**8.5x** LMDB, **48.4x** SQLite3).
- **2-hop 5k traversals:** **2.42 ms** (**5.7x** LMDB, **12.2x** SQLite3).

<details>
<summary>Full AlienGraph 6-database benchmark breakdown (3-run median, ms)</summary>

- **AlienDB (AlienQL) AlienGraph `-O2`**
  - **G0: Load 200k:** **21.83**
  - **G1: `obj_get` 200k:** **3.24**
  - **G2: `edge_range` 50k:** **6.03**
  - **G3: `edge_count` 200k:** **4.96**
  - **G4: 2-Hop 5k:** **2.42**
- **LMDB 0.9.33 Graph**
  - **G0: Load 200k:** 56.69
  - **G1: `obj_get` 200k:** 44.22
  - **G2: `edge_range` 50k:** 28.49
  - **G3: `edge_count` 200k:** 42.19
  - **G4: 2-Hop 5k:** 13.91
- **SQLite3 Graph (`:memory:`)**
  - **G0: Load 200k:** 200.79
  - **G1: `obj_get` 200k:** 82.86
  - **G2: `edge_range` 50k:** 66.70
  - **G3: `edge_count` 200k:** 239.94
  - **G4: 2-Hop 5k:** 29.43
- **RocksDB 9.7.3 Graph**
  - **G0: Load 200k:** 105.42
  - **G1: `obj_get` 200k:** 103.03
  - **G2: `edge_range` 50k:** 73.97
  - **G3: `edge_count` 200k:** 104.34
  - **G4: 2-Hop 5k:** 34.59
- **Valkey 8.0.1 Graph (pipe)**
  - **G0: Load 200k:** 145.23
  - **G1: `obj_get` 200k:** 109.51
  - **G2: `edge_range` 50k:** 67.76
  - **G3: `edge_count` 200k:** 87.05
  - **G4: 2-Hop 5k:** 30.12
- **DuckDB 1.1.3 Graph**
  - **G0: Load 200k:** 48.84
  - **G1: `obj_get` 200k:** 26,361.56
  - **G2: `edge_range` 50k:** 21,762.17
  - **G3: `edge_count` 200k:** 59,557.48
  - **G4: 2-Hop 5k:** 13,138.50

</details>

AlienGraph rows use the native `db.graph` API (`db.graph_sql` renders AlienGraph SQL for export only).

### Native SIMD Vector Search (`db.vector`, `vector_quant`, `vector_acr`)

**10k x 128-d (`M=16, ef_con=100, ef_search=64, K=10`, single pinned core, median of 3 interleaved runs):**
- **Uniform HNSW vs C++ `hnswlib` v0.8.0 (`-O3 -march=native`):** **23,528 QPS** (**1.39x** `hnswlib` `16,866 QPS`), **956 ms** build (vs `1,274 ms`), Recall@10 **0.7098** (vs `0.7094`).
- **Clustered HNSW vs C++ `hnswlib`:** **69,799 QPS** (**1.44x** `hnswlib` `48,470 QPS`), **307 ms** build (vs `380 ms`), Recall@10 **0.9999**.
- **Exact Flat SIMD:** **10,614 QPS** Uniform (`0.28 ms` build, **38x-46x** DuckDB 1.1.3) and **12,550 QPS** Clustered.
- **IVF-SQ8 (`nprobe=8`):** **29,143 QPS** Uniform and **20,532 QPS** Clustered (`284 ms` build).

<details>
<summary>Full 10k x 128-d SIMD vector search breakdown</summary>

- **AlienDB (AlienQL) HNSW (`-O2`, pure `--caps none`)**
  - **Uniform Build (ms):** **956**
  - **Uniform QPS (Recall@10):** **23,528** (**0.7098**)
  - **Clustered Build (ms):** **307**
  - **Clustered QPS (Recall@10):** **69,799** (**0.9999**)
- **`hnswlib` v0.8.0 (C++ `-O3 -march=native`)**
  - **Uniform Build (ms):** 1,274
  - **Uniform QPS (Recall@10):** 16,866 (0.7094)
  - **Clustered Build (ms):** 380
  - **Clustered QPS (Recall@10):** 48,470 (0.9999)
- **AlienDB Flat Exact SIMD (`-O2`)**
  - **Uniform Build (ms):** **0.28**
  - **Uniform QPS (Recall@10):** **10,614** (1.000)
  - **Clustered Build (ms):** 0.28
  - **Clustered QPS (Recall@10):** 12,550 (1.000)
- **AlienDB IVF-SQ8 (`-O2`, nprobe=8)**
  - **Uniform Build (ms):** 284
  - **Uniform QPS (Recall@10):** **29,143** (0.502)
  - **Clustered Build (ms):** 284
  - **Clustered QPS (Recall@10):** 20,532
- **DuckDB 1.1.3 (exact scan)**
  - **Uniform Build (ms):** 5,531
  - **Uniform QPS (Recall@10):** 230-278 (1.000)
  - **Clustered Build (ms):** --
  - **Clustered QPS (Recall@10):** --

</details>

**100k x 128-d Multi-Core Scaling & Compressed Quantization (`10,000` HNSW / `1,000` quant queries, 8 pinned cores):**
- **1 core (Clustered):** build **7.76-8.10 s** (vs `hnswlib` `9.24 s`), QPS **14,585-14,884** (vs `11,695`).
- **1 core (Uniform):** build **18.7-20.8 s** (vs `hnswlib` `23.9 s`), QPS **9,725-10,347** (vs `7,878`).
- **4 cores:** Clustered **55,186 QPS** `vec-shared-pool` / **54,794** `--acr` (vs `hnswlib` `42,485`); Uniform **37,189 QPS** / **34,104** `--acr` (vs `30,282`).
- **8 cores (`vec-shared-pool`, `67.6 MB` RAM, `0.7 ms` start):** Clustered **111,499 QPS** (**+33.5%** vs `hnswlib` `83,520`) and Uniform **76,128 QPS** (**+22.8%** vs `62,035`); `--acr` replicated pool hits **66,715** Clustered / **48,888** Uniform.
- **1M x 128-d (`bench/db/bench_vector_1m.aln` vs `bench/db/bench_vector_1m_oss.cpp`, `taskset -c 0-7`):**
  - `CompactSq8` (`nlist=64`, `nprobe=3`, rerank 64): **1,860 ms** 1T build, **133.5 MiB** index RAM (`216-263 MiB` RSS), **202 QPS** (1T) / **951 QPS** (8T) at Recall@10 **0.9665**.
  - `CompactBq1`: **3,134 QPS** (1T) / **5,594 QPS** (8T) in **26.7 MiB** RAM.
  - C++ `hnswlib`: **36,016 ms** 8T build, **1,228.6 MiB** RSS, **6,464 / 22,859 QPS** at Recall@10 **0.6375** (`hnswlib` leads raw QPS; AlienDB leads build time, RAM, and recall).
- **100k x 128-d filtered HNSW (1T build `7,914 ms` vs `hnswlib` `10,419 ms`):**
  - 1% selectivity: adaptive exact SIMD pre-filter **29,789 QPS** (Recall@10 **1.0000**) vs `hnswlib` **451 QPS** (`0.9995`).
  - 5% selectivity: ACORN 2-hop **1,900 QPS** (`0.9405`) vs `hnswlib` **3,125 QPS** (`0.9995`; `hnswlib` leads at 5%).
- **100k x 128-d compressed quantization (`bench/db/bench_vector_quant.aln`, raw `f32` = `51.2 MB`):**
  - `Bq1Index` (`1.6 MB`, **32x smaller**): **25,082 QPS** raw / **8,965 QPS** (`nl=64, np=8, os=20`) + rerank.
  - `Pq8Index`: **0.9705** Recall@10 at `3.2 MB` (**16x smaller**) and **1.0000** Recall@10 at `6.4 MB` (**8x smaller**).

### Pure BM25 Full-Text Search, Hybrid RRF & Binary JSONB (`db.fts`, `db.jsonb`, 5-run median, pinned core)

**Headline results:**
- **FTS index build (20k docs):** **86.13 ms** (**1.51x** SQLite 3.46.1 FTS5 at `129.68 ms`).
- **1-term BM25 Top-10:** **312,379 QPS** (**55.0x** SQLite FTS5).
- **2-term AND BM25 Top-10:** **239,774 QPS** (**12.9x** SQLite FTS5).
- **3-term OR BM25 Top-10:** **36,121 QPS** (**21.2x** SQLite FTS5).
- **Hybrid HNSW + BM25 RRF:** **12,321 QPS** (`0.081 ms/q`).
- **JSONB GIN `@>`:** **39,534 QPS** (**162x** unindexed SQLite; for specialized path queries, see [JSONB Path-Expression Index](#jsonb-path-expression-index-jsonbexpridx-10k-docs-median-of-5) and [Opt-In JSONB Containment](#fast-kv-wal-relational-wal--opt-in-jsonb-containment)).

<details>
<summary>Full BM25 FTS, Hybrid RRF & JSONB breakdown (5-run median)</summary>

- **FTS Index Build (20k docs)**
  - **AlienDB (AlienQL) (`-O2`, `--caps none`):** **86.13 ms**
  - **SQLite 3.46.1 FTS5 / JSON (`-O3`):** 129.68 ms
  - **AlienQL speedup vs SQLite:** **1.51x**
- **1-term BM25 Top-10 (500q)**
  - **AlienDB (AlienQL) (`-O2`, `--caps none`):** **1.60 ms (312,379 QPS)**
  - **SQLite 3.46.1 FTS5 / JSON (`-O3`):** 88.00 ms (5,682 QPS)
  - **AlienQL speedup vs SQLite:** **55.0x**
- **2-term AND BM25 Top-10 (500q)**
  - **AlienDB (AlienQL) (`-O2`, `--caps none`):** **2.09 ms (239,774 QPS)**
  - **SQLite 3.46.1 FTS5 / JSON (`-O3`):** 26.85 ms (18,624 QPS)
  - **AlienQL speedup vs SQLite:** **12.9x**
- **3-term OR BM25 Top-10 (500q)**
  - **AlienDB (AlienQL) (`-O2`, `--caps none`):** **13.84 ms (36,121 QPS)**
  - **SQLite 3.46.1 FTS5 / JSON (`-O3`):** 292.94 ms (1,707 QPS)
  - **AlienQL speedup vs SQLite:** **21.2x**
- **JSONB GIN Build (10k docs)**
  - **AlienDB (AlienQL) (`-O2`, `--caps none`):** **7.62 ms** (full GIN)
  - **SQLite 3.46.1 FTS5 / JSON (`-O3`):** 9.26 ms (3-col expr idx; +5.76 ms load)
  - **AlienQL speedup vs SQLite:** **1.22x**
- **JSONB GIN `@>` (1,000q)**
  - **AlienDB (AlienQL) (`-O2`, `--caps none`):** **25.29 ms (39,534 QPS)**
  - **SQLite 3.46.1 FTS5 / JSON (`-O3`):** 4,105.48 ms unidx (244 QPS) / 7.57 ms 3-col expr idx
  - **AlienQL speedup vs SQLite:** **162x** vs unidx (expr idx wins **3.3x**)
- **Hybrid HNSW + BM25 RRF (10k x 128-d, 500q)**
  - **AlienDB (AlienQL) (`-O2`, `--caps none`):** **40.58 ms (12,321 QPS, 0.081 ms/q)**
  - **SQLite 3.46.1 FTS5 / JSON (`-O3`):** --
  - **AlienQL speedup vs SQLite:** --

</details>

### Larger-than-RAM Pager & Online Vacuum vs RocksDB, LMDB & SQLite3

Measured with `bench/db/bench_10m_pager.aln` vs `bench/db/bench_10m_oss.cpp` and `bench/db/bench_pager_alndb.aln` vs `bench/db/bench_pager_oss.cpp` ([`results_pager_w11.json`](../bench/db/results_pager_w11.json), ms) on a shared 192-vCPU x86-64 VM (load average `39.9` to `71.2`).

Every 10M Alien run verifies all four read checksums against closed forms and re-checks 1,000 reopened rows, and OSS checksums match identically. RocksDB runs with `sync=false` WAL writes, LMDB runs with `MDB_NOSYNC | MDB_NOMETASYNC`, and checkpoints (`Flush` / `mdb_env_sync(force)`) are timed separately:

- **10M rows, no-WAL inline `mmap` vs LMDB 0.9.33 (median of 5 interleaved runs):**
  - **Load 10M:** **2,791.6 ms** vs LMDB `4,526.1 ms` (**1.62x**, `7/7` sweep).
  - **Load + `fdatasync` checkpoint:** **2,943.9 ms** vs `4,560.1 ms` (**1.55x**).
  - **Reads & memory:** Get 1M **1,379.6 ms** (vs `1,714.3`), Index Eq **178.8 ms** (`156.6 ms` WAL-logged inline `mmap`, vs `172.8`), Index Range **21.9 ms** (vs `28.9`), Scan **34.2 ms** (`31.6 ms` WAL-logged inline `mmap`, vs `33.5`), VmHWM **574 MiB** (vs `646 MiB`).
- **10M rows, WAL-logged 16 MiB pool vs RocksDB 9.7.3 (median of 5 interleaved runs):**
  - **Load 10M:** **5,196.8 ms** vs RocksDB `14,568.8 ms` (**2.80x**; WAL-logged inline `mmap` **4,530.1 ms** = **3.22x**).
  - **Reads:** Get 1M **12,815.3 ms** (vs `15,455.2`; inline `mmap` **1,390.2 ms**), Index Eq **1,360.7 ms** (vs `6,674.7`), Index Range **60.6 ms** (vs `201.0`), Scan **56.7 ms** (vs `226.0`); RocksDB keeps a smaller VmHWM (`47` vs `158 MiB` pool / `594 MiB` mmap).
- **10M instruction profile:** `26.82 G` user instructions for no-WAL load and `30.23 G` with WAL.
- **1M scattered keys, 16 MiB pool:** write-buffered single-row load hits **1,062.4 ms** and `mmap` hits **1,052.0 ms** (vs RocksDB `1,334.8 ms`, SQLite3 `2,917.6 ms`, LMDB `3,328.8 ms`), with `mmap` 1M gets **542.0 ms** (vs LMDB `1,098.4 ms`) and `wb-single` 200k random updates **308.0 ms** (vs RocksDB `309.3 ms`).
- **Clustered single puts (`pager_gap`) & larger-than-pool scaling (`--run scale`, 16 MiB pool):**
  - `pager_gap` cuts 1M clustered single puts across 64 interleaved ascending streams from `7.39 G` to `6.68 G` user instructions (**9.6%**).
  - 2M rows (`2.2x` pool): load `5.63 s` (`355k puts/s`), get `1.87 s` (`535k gets/s`), scan `32.1 ms`, update `947 ms`. 5M rows (`5.5x` pool): `22,606` pages, `2.58 s` 1M gets, `44.8 ms` scan (`fd 3->3, err=0`).
- **Online vacuum (`db.pager_vacuum`):** a 50,000-row inline table with 80% of its rows deleted compacts from `2,478,080 B` to **`528,384 B`** (**78.7%** smaller, **4.69x**) with full row, index, and scan parity (`tests/db/w14_pager_vacuum_test.aln`).

<details>
<summary>Full 10M-row and 1M-row pager benchmark breakdown (ms)</summary>

**10M rows, 16 MiB pool, interleaved sweep (median of 5, [`results_pager_w11.json`](../bench/db/results_pager_w11.json)):**

- **AlienDB inline mmap, no-WAL bulk ingest**
  - **Load:** **2,791.6**
  - **Load + ckpt:** **2,943.9**
  - **Get 1M:** **1,379.6**
  - **Index Eq 100k:** 178.8
  - **Index Range 10k x 25:** **21.9**
  - **Scan 10k x 100:** 34.2
  - **VmHWM:** **574 MiB**
- **AlienDB inline mmap, WAL-logged**
  - **Load:** 4,530.1
  - **Load + ckpt:** 4,629.5
  - **Get 1M:** 1,390.2
  - **Index Eq 100k:** **156.6**
  - **Index Range 10k x 25:** 21.9
  - **Scan 10k x 100:** **31.6**
  - **VmHWM:** 594 MiB
- **AlienDB pool + covering, heap layout, WAL-logged**
  - **Load:** **5,196.8**
  - **Load + ckpt:** **5,339.1**
  - **Get 1M:** **12,815.3**
  - **Index Eq 100k:** **1,360.7**
  - **Index Range 10k x 25:** **60.6**
  - **Scan 10k x 100:** **56.7**
  - **VmHWM:** 158 MiB
- **LMDB 0.9.33 (`MDB_NOSYNC`, whole-file mmap)**
  - **Load:** 4,526.1
  - **Load + ckpt:** 4,560.1
  - **Get 1M:** 1,714.3
  - **Index Eq 100k:** 172.8
  - **Index Range 10k x 25:** 28.9
  - **Scan 10k x 100:** 33.5
  - **VmHWM:** 646 MiB
- **RocksDB 9.7.3 (`sync=false` WAL)**
  - **Load:** 14,568.8
  - **Load + ckpt:** 14,661.8
  - **Get 1M:** 15,455.2
  - **Index Eq 100k:** 6,674.7
  - **Index Range 10k x 25:** 201.0
  - **Scan 10k x 100:** 226.0
  - **VmHWM:** **47 MiB**

**1M scattered keys, 16 MiB pool (median of 5 interleaved rounds, [`results_pager_w11.json`](../bench/db/results_pager_w11.json)):**

- **AlienDB write-buffered single-row (`pager-open-wb`)**
  - **Load 1M:** **1,062.4**
  - **Point Get 1M:** 640.2
  - **Range Scan 10k x 100:** 21.6
  - **Random Update 200k:** **308.0**
- **AlienDB write-buffered batch**
  - **Load 1M:** 1,307.5
  - **Point Get 1M:** 940.5
  - **Range Scan 10k x 100:** 18.8
  - **Random Update 200k:** 408.4
- **AlienDB batch (`pager-put-batch` / `pager-update-batch`)**
  - **Load 1M:** 1,223.7
  - **Point Get 1M:** 626.9
  - **Range Scan 10k x 100:** **15.9**
  - **Random Update 200k:** 340.1
- **AlienDB single-row, unbuffered**
  - **Load 1M:** 1,712.4
  - **Point Get 1M:** 685.9
  - **Range Scan 10k x 100:** 19.2
  - **Random Update 200k:** 378.0
- **AlienDB opt-in mmap**
  - **Load 1M:** **1,052.0**
  - **Point Get 1M:** **542.0**
  - **Range Scan 10k x 100:** 16.9
  - **Random Update 200k:** 369.4
- **RocksDB 9.7.3**
  - **Load 1M:** 1,334.8
  - **Point Get 1M:** 5,629.4
  - **Range Scan 10k x 100:** 276.0
  - **Random Update 200k:** 309.3
- **LMDB 0.9.33**
  - **Load 1M:** 3,328.8
  - **Point Get 1M:** 1,098.4
  - **Range Scan 10k x 100:** 34.1
  - **Random Update 200k:** 1,906.4
- **SQLite3 (system library, WAL)**
  - **Load 1M:** 2,917.6
  - **Point Get 1M:** 2,058.2
  - **Range Scan 10k x 100:** 99.2
  - **Random Update 200k:** 2,306.3

</details>

Tradeoffs: no-WAL bulk ingest is durable only at checkpoints (matching LMDB `MDB_NOSYNC`); mmap modes use `574-594 MiB` VmHWM vs `158 MiB` for the pool and `47 MiB` for RocksDB; and heap-layout pool reads take `12,815 ms` on 10M point gets (still beating RocksDB `15,455 ms`).

### JSONB Path-Expression Index (`JsonbExprIdx`, 10k Docs, Median of 5)

Measured with `bench/db/bench_jsonb_expr.aln` vs `bench/db/bench_jsonb_expr_sqlite.c` (SQLite 3.54.1 expression index), every result verified against an independent full scan:

- **Equality:** **317 ns** vs SQLite 3.54.1 `705 ns` (**2.22x** faster).
- **10-key Range:** **1,074 ns** vs SQLite 3.54.1 `1,799 ns` (**1.68x** faster).

<details>
<summary>Full JSONB path-expression index breakdown</summary>

- **Equality**
  - **AlienDB (AlienQL):** **317 ns**
  - **SQLite 3.54.1:** 705 ns
  - **AlienQL speedup:** **2.22x**
- **10-key Range**
  - **AlienDB (AlienQL):** **1,074 ns**
  - **SQLite 3.54.1:** 1,799 ns
  - **AlienQL speedup:** **1.68x**

</details>

### `ALNR` v1 RPC vs PostgreSQL 17.2 (TPCB, 1-RTT & 6-RTT)

Measured with `bench/db/bench_alnr_srv.aln` + `bench/db/bench_alnr_vs_pg17.aln` ([`results_alnr_vs_pg17.json`](../bench/db/results_alnr_vs_pg17.json)):
- **Workload & verification:** pgbench-style transaction (account, teller, branch updates + history insert) over loopback TCP on `100,000` accounts (`1,000` txns/client, x86-64, `btrfs`, 4 `ALNR` workers), verifying row counts and balance sums after every trial in rotating arm order.
- **Three arms & durability modes:** AlienDB `ALNR` v1 (1-RTT binary RPC), PostgreSQL 17.2 1-RTT PL/pgSQL, and PostgreSQL 17.2 6-RTT `pgbench` SQL. `fsync` compares `fdatasync` per group vs `synchronous_commit=on`; `async` compares OS append + periodic `fdatasync` vs `synchronous_commit=off` (median TPS of 3 trials, 72 verified trials + 12 extra-arm trials).

**Headline results:**
- **`fsync` 1 client:** **2,033 TPS** (**1.33x** PL/pgSQL, **1.69x** SQL).
- **`fsync` 8 clients:** **9,924 TPS** (**1.38x** PL/pgSQL, **1.52x** SQL).
- **`fsync` 16 clients:** **14,323 TPS** (**1.59x** PL/pgSQL, **1.71x** SQL).
- **`async` 1 client:** **27,070 TPS** (**1.90x** PL/pgSQL, **5.85x** SQL).
- **`async` 8 clients:** **76,302 TPS** (**1.21x** PL/pgSQL, **3.15x** SQL).
- **`async` 16 clients:** **84,579 TPS** (**1.08x** PL/pgSQL, **1.85x** SQL).

<details>
<summary>Full ALNR v1 vs PostgreSQL 17.2 breakdown (72 verified trials)</summary>

- **`fsync` · 1 client**
  - **`ALNR` v1 TPS (ms):** **2,033.2** (0.492)
  - **PG 17.2 PL/pgSQL TPS (ms):** 1,533.7 (0.652)
  - **PG 17.2 SQL TPS (ms):** 1,200.5 (0.833)
  - **`ALNR` vs PL/pgSQL:** **1.33x**
  - **`ALNR` vs SQL:** **1.69x**
- **`fsync` · 4 clients**
  - **`ALNR` v1 TPS (ms):** **6,505.4** (0.610)
  - **PG 17.2 PL/pgSQL TPS (ms):** 3,450.7 (1.159)
  - **PG 17.2 SQL TPS (ms):** 3,446.6 (1.161)
  - **`ALNR` vs PL/pgSQL:** **1.89x**
  - **`ALNR` vs SQL:** **1.89x**
- **`fsync` · 8 clients**
  - **`ALNR` v1 TPS (ms):** **9,924.0** (0.774)
  - **PG 17.2 PL/pgSQL TPS (ms):** 7,213.3 (1.109)
  - **PG 17.2 SQL TPS (ms):** 6,515.7 (1.228)
  - **`ALNR` vs PL/pgSQL:** **1.38x**
  - **`ALNR` vs SQL:** **1.52x**
- **`fsync` · 16 clients**
  - **`ALNR` v1 TPS (ms):** **14,322.9** (1.099)
  - **PG 17.2 PL/pgSQL TPS (ms):** 8,992.3 (1.779)
  - **PG 17.2 SQL TPS (ms):** 8,358.4 (1.914)
  - **`ALNR` vs PL/pgSQL:** **1.59x**
  - **`ALNR` vs SQL:** **1.71x**
- **`async` · 1 client**
  - **`ALNR` v1 TPS (ms):** **27,069.9** (0.037)
  - **PG 17.2 PL/pgSQL TPS (ms):** 14,250.1 (0.070)
  - **PG 17.2 SQL TPS (ms):** 4,625.1 (0.216)
  - **`ALNR` vs PL/pgSQL:** **1.90x**
  - **`ALNR` vs SQL:** **5.85x**
- **`async` · 4 clients**
  - **`ALNR` v1 TPS (ms):** **53,253.8** (0.073)
  - **PG 17.2 PL/pgSQL TPS (ms):** 37,492.9 (0.107)
  - **PG 17.2 SQL TPS (ms):** 15,354.1 (0.261)
  - **`ALNR` vs PL/pgSQL:** **1.42x**
  - **`ALNR` vs SQL:** **3.47x**
- **`async` · 8 clients**
  - **`ALNR` v1 TPS (ms):** **76,302.1** (0.102)
  - **PG 17.2 PL/pgSQL TPS (ms):** 63,136.3 (0.127)
  - **PG 17.2 SQL TPS (ms):** 24,231.7 (0.330)
  - **`ALNR` vs PL/pgSQL:** **1.21x**
  - **`ALNR` vs SQL:** **3.15x**
- **`async` · 16 clients**
  - **`ALNR` v1 TPS (ms):** **84,579.2** (0.183)
  - **PG 17.2 PL/pgSQL TPS (ms):** 78,129.2 (0.205)
  - **PG 17.2 SQL TPS (ms):** 45,686.6 (0.350)
  - **`ALNR` vs PL/pgSQL:** **1.08x**
  - **`ALNR` vs SQL:** **1.85x**

</details>

**Extra arms (reported separately, no PostgreSQL counterpart):**
- **`OP_PIPELINE`** (8 clients, 16 transactions per exchange, persistent TCP): **25,111.7 TPS** with `fsync` (`5.030 ms` per exchange) and **96,606.7 TPS** `async` (`1.250 ms`).
- **Fresh-handshake mTLS** (1 client, full TCP + TLS 1.3 + PSK handshake per exchange): `466.9 TPS` with `fsync` (`2.141 ms`) and `666.4 TPS` `async` (`1.500 ms`); see the keep-alive mTLS pool benchmarks below.

`ALNR` latency is the mean client RPC duration from in-memory timings; `pgbench` latency is its summary average, so latency columns are indicative rather than percentiles.

### Edge WebAssembly (`wasm32`) vs `sql.js` & `ADBW` v3 Wasm WAL

Measured with `bench/db/bench_wasm_vs_sqljs.mjs` ([`results_edge_w10.json`](../bench/db/results_edge_w10.json)) and `bench/db/bench_wasm_wal_vs_sqljs.mjs` ([`results_wasm_wal_w14.json`](../bench/db/results_wasm_wal_w14.json)) against `sql.js` 1.17.0 on Node 24.19.0 and Bun 1.3.11 (nine samples per arm, four-core affinity, checksums verified outside the timer).

**Query & ingest sweep (`16 MiB` Wasm nursery, `alien_gc_size_bytes = 16777216`):**
- **Packed 10k build:** lite **9.40 ms** (`13.40 ms` full) vs `sql.js` `11.41 ms` on Node (**1.21x** lite); lite **8.54 ms** (`10.48 ms` full) vs `13.75 ms` on Bun (**1.61x** lite / **1.31x** full).
- **10k per-row host calls (`embed_wasm_host_rows`):** **11.71 ms** vs `16.25 ms` on Node (**1.39x**); **9.13 ms** vs `18.66 ms` on Bun (**2.04x**).
- **50k PK lookups (in-Wasm batch):** **11.30 ms** vs `595.20 ms` on Node (**52.7x**; **149.0x** at 4 MiB stock nursery); **8.42 ms** vs `868.75 ms` on Bun (**103.2x**).
- **10k secondary lookups (in-Wasm batch):** **16.07 ms** vs `127.33 ms` on Node (**7.92x**); **20.14 ms** vs `195.72 ms` on Bun (**9.72x**).
- **50x `SUM` aggregate (`sum_ge`):** **1.23 ms** vs `34.11 ms` on Node (**27.7x**; `29.5x` at 4 MiB); **1.12 ms** vs `34.48 ms` on Bun (**30.7x**; `29.6x` at 4 MiB).
- **Peak linear memory (`sum_ge(50000)`):** **193 pages (`12.1 MiB`)** solo vs `2,395 pages` (`149.7 MiB`) prior (**-137.6 MiB**), staying `<= 1,010 / 1,024` pages across 20x repeated `build_10k_single` + 20x `sum_ge(50000)`.
- **Stock 4 MiB nursery:** **149.0x** (Node) / **59.3x** (Bun) PK lookups, **29.5x** / **29.6x** `SUM`, **6.75x** / **11.92x** secondary lookups; packed 10k build is `14.44` full / `11.43` lite vs `11.01 ms` on Node, and **17.57** full / **11.75** lite vs `19.99 ms` on Bun (**1.14x** / **1.70x**).
- **Cold start (Node):** **2.58 ms** (lite) / **3.00 ms** (full) vs `13.09 ms` `sql.js` (**4.37x** full).
- **Multimodal in-Wasm (Node / Bun):** HNSW 1k x 64-d (`99.4%` Recall@10, `0.52 / 16.47 ms` for 50 queries), BM25 2k docs (`4.29 / 5.07 ms` for 200 queries), and 10k reactive ticks (`9.90 / 9.61 ms`).

**`ADBW` v3 Wasm WAL persistence vs `sql.js` `db.export()` (10,000 base rows, `16 MiB` nursery):**
- **100-row commit persistence:** **4.238 ms** vs `14.306 ms` on Node (**3.38x**) and **1.836 ms** vs `6.530 ms` on Bun (**3.56x**), writing `6,228 B` vs `278,528 B` (**44.7x** less write amplification).
- **1,000-row commit persistence:** **4.704 ms** vs `9.016 ms` on Node (**1.92x**) and **4.059 ms** vs `8.386 ms` on Bun (**2.07x**), writing `62,028 B` vs `303,104 B`.
- **Cold checkpoint reload (`ADBW` v3 vs v2):** **8.326 ms** vs `97.850 ms` on Node (**11.7x**); **12.239 ms** vs `121.127 ms` on Bun (**9.9x**).
- **Full reload (1,000 commits + query + torn tail):** **24.476 ms** vs `116.243 ms` on Node (**4.75x**); **26.231 ms** vs `129.267 ms` on Bun (**4.93x**).
- **Checkpoint publish & codec:** **12.874 ms** (Node, `4.886 ms` single-buffer codec) / **15.529 ms** (Bun, `6.713 ms` codec), checkpoint size `440,064 B` (down from `682,044 B` in v2).

<details>
<summary>Full Edge WebAssembly & ADBW v3 Wasm WAL breakdown (median of 9, ms)</summary>

**`ADBW` v2 vs v3 vs `sql.js` (16 MiB nursery):**

- **Persist 100-row commit**
  - **Node v2:** 0.687
  - **Node v3:** **4.238**
  - **`sql.js` Node:** 14.306
  - **Bun v2:** 0.853
  - **Bun v3:** **1.836**
  - **`sql.js` Bun:** 6.530
- **Persist 1,000-row commit**
  - **Node v2:** 2.182
  - **Node v3:** **4.704**
  - **`sql.js` Node:** 9.016
  - **Bun v2:** 2.481
  - **Bun v3:** **4.059**
  - **`sql.js` Bun:** 8.386
- **Cold checkpoint reload**
  - **Node v2:** 97.850
  - **Node v3:** 8.326
  - **`sql.js` Node:** **0.344**
  - **Bun v2:** 121.127
  - **Bun v3:** 12.239
  - **`sql.js` Bun:** **0.433**
- **Reload 1,000 commits + query + torn tail**
  - **Node v2:** 116.243
  - **Node v3:** 24.476
  - **`sql.js` Node:** **2.141**
  - **Bun v2:** 129.267
  - **Bun v3:** 26.231
  - **`sql.js` Bun:** **2.265**
- **Checkpoint publish (new generation)**
  - **Node v2:** 28.262
  - **Node v3:** 12.874 (`4.886` codec)
  - **`sql.js` Node:** **8.351**
  - **Bun v2:** 29.298
  - **Bun v3:** 15.529 (`6.713` codec)
  - **`sql.js` Bun:** **8.421**

**`wasm32` vs `sql.js` sweep:**

- **Packed 10k build (16 MiB nursery)**
  - **AlienDB Node:** **9.399** lite (`13.403` full)
  - **`sql.js` Node:** 11.408
  - **AlienDB Bun:** **8.544** lite (`10.480` full)
  - **`sql.js` Bun:** 13.752
- **10k per-row host calls (staged, 16 MiB)**
  - **AlienDB Node:** **11.714**
  - **`sql.js` Node:** 16.247
  - **AlienDB Bun:** **9.132**
  - **`sql.js` Bun:** 18.662
- **50k PK lookups, in-Wasm batch (16 MiB)**
  - **AlienDB Node:** **11.303**
  - **`sql.js` Node:** 595.203
  - **AlienDB Bun:** **8.420**
  - **`sql.js` Bun:** 868.751
- **10k secondary lookups, in-Wasm batch (16 MiB)**
  - **AlienDB Node:** **16.067**
  - **`sql.js` Node:** 127.329
  - **AlienDB Bun:** **20.141**
  - **`sql.js` Bun:** 195.720
- **50x `SUM` aggregate, in-Wasm batch (16 MiB)**
  - **AlienDB Node:** **1.231**
  - **`sql.js` Node:** 34.111
  - **AlienDB Bun:** **1.123**
  - **`sql.js` Bun:** 34.480
- **Packed 10k build (4 MiB stock nursery)**
  - **AlienDB Node:** 11.431 lite (`14.439` full)
  - **`sql.js` Node:** **11.010**
  - **AlienDB Bun:** **11.749** lite (`17.574` full)
  - **`sql.js` Bun:** 19.991
- **10k per-row host calls (stock)**
  - **AlienDB Node:** 16.465
  - **`sql.js` Node:** **13.890**
  - **AlienDB Bun:** 19.908
  - **`sql.js` Bun:** **18.354**
- **50k PK lookups (stock)**
  - **AlienDB Node:** **3.957**
  - **`sql.js` Node:** 589.590
  - **AlienDB Bun:** **15.325**
  - **`sql.js` Bun:** 909.193
- **5k secondary lookups (stock)**
  - **AlienDB Node:** **19.670**
  - **`sql.js` Node:** 59.231
  - **AlienDB Bun:** **19.181**
  - **`sql.js` Bun:** 92.604
- **50k-row aggregate (stock)**
  - **AlienDB Node:** **0.121**
  - **`sql.js` Node:** 3.545
  - **AlienDB Bun:** **0.111**
  - **`sql.js` Bun:** 3.458

</details>

Comparability notes: AlienDB batches lookups inside one Wasm call (whereas `sql.js` crosses JS once per lookup; adding the measured crossing cost still leaves AlienDB at `17.33 ms` vs `595.20 ms` on Node), and the aggregate row reports marginal per-scan cost.

Opening a pre-paged `sql.js` image remains faster than `ADBW` v3 reload (`0.344` vs `8.326 ms` cold; `2.141` vs `24.476 ms` full reload + query) and checkpoint publish (`8.351` vs `12.874 ms`), and the persistence harness proxies through POSIX files rather than OPFS/IndexedDB.

### Native x86-64 & AArch64 Static ELF Embedding

Measured with `bench/db/bench_mobile_w10.aln` compiling the same AQL module as a static ELF:
- **x86-64 native highlights (`1.59 MB` static ELF):**
  - 50k PK: **5.635 ms** (vs `67.330 ms` SQLite3/CPython).
  - 10k secondary index: **10.553 ms**; 50x `SUM >=`: **0.910 ms**.
  - Durable pager (10k load / 50k get): **3.014 ms** / **3.822 ms**.
- **AArch64 portability:** passes under `qemu-aarch64` 11.0.3 (`1.17 MB` static ELF) with identical checksums and `99.40%` HNSW Recall@10.

<details>
<summary>Full native x86-64 & AArch64 static ELF benchmark breakdown (ms)</summary>

- **Build 10k rows**
  - **x86-64 Linux (median of 5):** 21.307
  - **AArch64 Linux under `qemu-aarch64` 11.0.3 (median of 3):** 200.517
  - **SQLite3 3.34.1 via CPython, x86-64 (reference):** **8.700**
- **50k PK lookups**
  - **x86-64 Linux (median of 5):** **5.635**
  - **AArch64 Linux under `qemu-aarch64` 11.0.3 (median of 3):** 27.730
  - **SQLite3 3.34.1 via CPython, x86-64 (reference):** 67.330
- **10k secondary lookups**
  - **x86-64 Linux (median of 5):** **10.553**
  - **AArch64 Linux under `qemu-aarch64` 11.0.3 (median of 3):** 69.458
  - **SQLite3 3.34.1 via CPython, x86-64 (reference):** 22.153
- **50x columnar `SUM >=`**
  - **x86-64 Linux (median of 5):** **0.910**
  - **AArch64 Linux under `qemu-aarch64` 11.0.3 (median of 3):** 16.091
  - **SQLite3 3.34.1 via CPython, x86-64 (reference):** 16.831
- **Reactive 10k ticks**
  - **x86-64 Linux (median of 5):** 1.448
  - **AArch64 Linux under `qemu-aarch64` 11.0.3 (median of 3):** 17.649
  - **SQLite3 3.34.1 via CPython, x86-64 (reference):** --
- **HNSW 1k x 64-d build / 50 queries (Recall@10 99.40%)**
  - **x86-64 Linux (median of 5):** 25.323 / 1.024
  - **AArch64 Linux under `qemu-aarch64` 11.0.3 (median of 3):** 642.139 / 20.100
  - **SQLite3 3.34.1 via CPython, x86-64 (reference):** --
- **BM25 2k docs build / 200 queries**
  - **x86-64 Linux (median of 5):** 0.829 / 1.608
  - **AArch64 Linux under `qemu-aarch64` 11.0.3 (median of 3):** 8.451 / 26.349
  - **SQLite3 3.34.1 via CPython, x86-64 (reference):** --
- **Durable pager load 10k / get 50k**
  - **x86-64 Linux (median of 5):** 3.014 / 3.822
  - **AArch64 Linux under `qemu-aarch64` 11.0.3 (median of 3):** 29.056 / 86.136
  - **SQLite3 3.34.1 via CPython, x86-64 (reference):** 7.533 / 103.690 (WAL)
- **Static ELF size**
  - **x86-64 Linux (median of 5):** 1,588,960 B
  - **AArch64 Linux under `qemu-aarch64` 11.0.3 (median of 3):** 1,174,816 B
  - **SQLite3 3.34.1 via CPython, x86-64 (reference):** --

</details>

The AArch64 column runs under user-mode emulation (showing portability rather than hardware speed). The SQLite3 reference includes per-lookup CPython overhead on point queries and builds the 10k-row table faster.

### Lite Profile Binary Sizes

Measured with `bench/db/bench_lite_sizes_w12.aln` ([`results_lite_sizes_w12.json`](../bench/db/results_lite_sizes_w12.json), deterministic `gzip -9 -n`):

- **`wasm32` (`--caps none --strict-types -O2 --lib --wasm-strip --wasm-compact --wasm-no-eh --wasm-min-pages 16`):** `embed_lite_wasm` **32.6 KiB** (`33,387 B` gzip / `84,732 B` raw, `16`-page `1.0 MiB` startup), **60.38%** smaller than `embed_wasm` (`82.3 KiB` gz / `219,118 B` raw) and **10.08x** smaller than `sql.js` (`328.5 KiB`).
- **C-ABI objects (`--strict-types -O2 --lib`):** `embed_lite_c` **177.5 KiB** arm64 Darwin, **181.5 KiB** AArch64 Linux, and **193.1 KiB** x86-64 Linux (comparable to `embed_wasm` on native targets where the store and runtime dominate).
- **Standalone ELF (`--caps none --strict-types -O2`):** `aql` core **319.2 KiB** vs `aql_multi` `588.3 KiB` on x86-64 (**45.74%** smaller) and **253.1 KiB** vs `459.4 KiB` on AArch64 Linux (**44.90%** smaller).

### Fast KV WAL, Relational WAL & Opt-In JSONB Containment

For dense integer workloads, call `wal-fast-create` or `wal-fast-open`, claim `wal-fast-state` once, and thread the returned `!u8-vec` through puts and flushes (single owner; keys in `[0, capacity)`, three signed fixnum values).

Creation stages the synced header under `fast.adbw.tmp` before atomic rename, checkpoints return a fresh generation, and `wal-fast-close` / `wal-fast-abort` release the lock.

- **[WAL benchmark](../bench/db/results_wal_w11.json):** 5 interleaved samples of 2,000 updates over 2,000 prefilled keys, verifying every fast KV and LevelDB value after reopen. Profile the relational path with `bench/db/bench_wal_w11.aln --profile-json --run profile-relational`.
- **[JSONB GIN benchmark](../bench/db/results_jsonb_w12.json):** 5 samples of 10,000 prepared JSONB probes over 10,000 documents vs SQLite 3.54.1 (expression index + `json_tree`, with a predicate-specific covering index reported separately), checking exact IDs including the array correlation decoy.

**Headline results:**
- **`wal_fast` `FastUnbuffered` (`SIGKILL`-safe):** **1.847 ms** vs LevelDB 1.23 `sync=false` `2.612 ms` (**1.41x**).
- **`wal_fast` `FastSync` (power-loss durable):** **5,242.6 ms** vs LevelDB 1.23 `sync=true` `5,729.8 ms` (**1.09x**).
- **`wal_fast` `FastBuffered` (32 KiB userspace buffer):** **0.295 ms** (**8.85x** faster than LevelDB `sync=false`; weaker crash guarantee than `sync=false`).
- **Relational `WalWriter`:** **5,401.6 ms** `fdatasync` (beats LevelDB `5,729.8 ms`); `4.771 ms` unbuffered; `2.641 ms` buffered.
- **`jsonb_gin` nested `@>`:** **595 ns** vs SQLite 3.54.1 `616 ns` (covering expression index, **1.04x**) and `2,106 ns` (`json_tree`, **3.54x**).
- **`jsonb_gin` array `@>`:** **1,172 ns** vs SQLite 3.54.1 `4,150 ns` (**3.54x**).
- **`jsonb_gin` covering tuple `(city, role, active)`:** **465 ns** (`48 ns` with prepared key) vs SQLite 3.54.1 `616 ns` (**1.32x**).

<details>
<summary>Full WAL and JSONB GIN benchmark breakdown (median of 5)</summary>

**2,000 commits, ms ([`results_wal_w11.json`](../bench/db/results_wal_w11.json)):**

- **`wal_fast` `FastUnbuffered` (`SIGKILL`)**
  - **AlienDB:** **1.847**
  - **LevelDB 1.23:** 2.612 (`sync=false`)
- **`wal_fast` `FastSync` (power loss)**
  - **AlienDB:** **5,242.569**
  - **LevelDB 1.23:** 5,729.794 (`sync=true`)
- **`wal_fast` `FastBuffered` 32 KiB (up to 32 KiB loss on `SIGKILL`)**
  - **AlienDB:** **0.295**
  - **LevelDB 1.23:** --
- **Relational `WalWriter` unbuffered (`SIGKILL`)**
  - **AlienDB:** 4.771
  - **LevelDB 1.23:** **2.612** (`sync=false`)
- **Relational `WalWriter` buffered 32 KiB**
  - **AlienDB:** 2.641
  - **LevelDB 1.23:** --
- **Relational `WalWriter` `fdatasync` (power loss)**
  - **AlienDB:** **5,401.626**
  - **LevelDB 1.23:** 5,729.794 (`sync=true`)
- **`db.storage` unbuffered reference (`SIGKILL`)**
  - **AlienDB:** 3.435
  - **LevelDB 1.23:** **2.561** (`sync=false`)

**10,000 probes over 10,000 documents, ns per probe ([`results_jsonb_w12.json`](../bench/db/results_jsonb_w12.json)):**

- **Nested `@>`**
  - **AlienDB `jsonb_gin`:** **595**
  - **SQLite 3.54.1:** 2,106 (index + `json_tree`) / 616 (covering index for this exact predicate)
- **Array `@>`**
  - **AlienDB `jsonb_gin`:** **1,172**
  - **SQLite 3.54.1:** 4,150 (index + `json_tree`)
- **Covering tuple `(city, role, active)`**
  - **AlienDB `jsonb_gin`:** **465** (`48` prepared key)
  - **SQLite 3.54.1:** 616 (covering expression index)

</details>

### Multi-Process Distributed `ALNR` Scaling & Keep-Alive mTLS Pool

Measured with `bench/db/bench_dist_alnr_scale.aln` ([`results_dist_alnr_w11.json`](../bench/db/results_dist_alnr_w11.json), median of 5 runs) and the mTLS pool benchmark ([`results_mtls_pool_w12.json`](../bench/db/results_mtls_pool_w12.json), median of 3 runs) on a 192-CPU Linux host.

Each distributed run drives 16 point clients x 500 ops (50% `PUT`, 50% `GET`), 16 transfer clients x 80 cross-shard 2PC transfers over 256 accounts, and 8 search clients x 16 RRF hybrid top-10 queries over 400 documents.

Every run verifies exact `SUM`/`COUNT`, zero in-doubt intents, and single-node oracle parity. Shard nodes run 2 ACR scheduler workers with `chattr +C` on `btrfs` where supported and 1 ms coalesced secondary `COMMIT` batching on the `fsync` tier.

**Headline results:**
- **`async` point operations:** **113,941 ops/s** (1x1), **149,061 ops/s** (2x1), **244,666 ops/s** (4x1), and **262,938 ops/s** (8x1).
- **`async` 2PC transfers:** **56,814** (1x1) up to **85,960** committed/s (8x1).
- **`fsync` point & 2PC:** **45,638 ops/s** / **21,107** 2PC/s on 1x1; **34,036 ops/s** / **6,330** 2PC/s on 8x1.
- **2x3 replicated quorum cluster (`fsync`, 6 processes):** **11,202** point ops/s, **4,604** 2PC/s, and **6,307** hybrid queries/s (quiet-window baseline at `loadavg=30.82`; a post-hardening verification run with 2PC payload digest and durable primary epoch fencing active on a busy host at `loadavg=63.17` passed `9/9` checksum-verified configs at `215.8k` 8x1 async point / `5,234` 8x1 `fsync` 2PC / `3,431` 2x3 quorum).
- **Keep-alive mTLS pool (`acr_alnr_client`, 100k accounts):**
  - `fsync`: **2,247** (1c), **4,264** (4c), and **9,018 TPS** (8c) vs `426.5 / 1,550.4 / 2,409.1 TPS` with fresh handshakes (**5.27x** at 1 client); **15,534 TPS** pipelined (8c x 16).
  - `async`: **19,521** (1c), **48,281** (4c), and **29,690 TPS** (8c); **32,995 TPS** pipelined.

<details>
<summary>Full distributed ALNR scaling & keep-alive mTLS pool breakdown</summary>

**Multi-process distributed `ALNR` (median of 5):**

- **1x1 (`fsync`)**
  - **Point ops/s:** **45,638.2**
  - **2PC committed/s:** **21,107.0**
  - **Hybrid queries/s:** 2,907.4
- **2x1 (`fsync`)**
  - **Point ops/s:** 43,863.8
  - **2PC committed/s:** 12,499.5
  - **Hybrid queries/s:** 6,710.5
- **4x1 (`fsync`)**
  - **Point ops/s:** 36,248.7
  - **2PC committed/s:** 8,438.9
  - **Hybrid queries/s:** **7,990.7**
- **8x1 (`fsync`)**
  - **Point ops/s:** 34,035.9
  - **2PC committed/s:** 6,329.8
  - **Hybrid queries/s:** 7,091.4
- **1x1 (`async`)**
  - **Point ops/s:** 113,940.5
  - **2PC committed/s:** 56,814.4
  - **Hybrid queries/s:** 3,281.5
- **2x1 (`async`)**
  - **Point ops/s:** 149,060.5
  - **2PC committed/s:** 47,278.5
  - **Hybrid queries/s:** 5,564.2
- **4x1 (`async`)**
  - **Point ops/s:** 244,665.5
  - **2PC committed/s:** 69,884.3
  - **Hybrid queries/s:** **8,229.1**
- **8x1 (`async`)**
  - **Point ops/s:** **262,938.4**
  - **2PC committed/s:** **85,959.7**
  - **Hybrid queries/s:** 6,432.6
- **2x3 quorum (`fsync`, 6 processes)**
  - **Point ops/s:** 11,202.3
  - **2PC committed/s:** 4,603.7
  - **Hybrid queries/s:** 6,307.4

**Keep-alive mTLS pool (TPS, median of 3; every transfer matched by a server history row):**

- **`fsync` plaintext TCP**
  - **1 client:** 2,421.3
  - **4 clients:** 6,169.8
  - **8 clients:** 10,586.1
- **`fsync` keep-alive mTLS**
  - **1 client:** 2,247.2
  - **4 clients:** 4,264.1
  - **8 clients:** 9,017.5
- **`fsync` fresh-handshake mTLS**
  - **1 client:** 426.5
  - **4 clients:** 1,550.4
  - **8 clients:** 2,409.1
- **`async` plaintext TCP**
  - **1 client:** 30,090.3
  - **4 clients:** 52,186.3
  - **8 clients:** 68,821.5
- **`async` keep-alive mTLS**
  - **1 client:** 19,521.2
  - **4 clients:** 48,281.1
  - **8 clients:** 29,689.8
- **`async` fresh-handshake mTLS**
  - **1 client:** 550.0
  - **4 clients:** 2,402.0
  - **8 clients:** 3,210.3

Pipelined (8 clients x 16 transfers per exchange): keep-alive mTLS **15,534.3** `fsync` / **32,994.6** `async`; plaintext `15,421.2` / `25,650.8`.

</details>

### Distributed AQL Pushdown, Joins, Secondary Indexes & Change Streams

Measured with `bench/db/bench_dist_aql_w13.aln` ([`results_dist_aql_w13.json`](../bench/db/results_dist_aql_w13.json), 40,000 KV rows and 4,000 documents, 4 concurrent sessions, median of 3, every result matched against the single-node oracle):

- **Distributed AQL pushdown on 8 shards (vs 1 shard):**
  - **Filtered scan:** **779.9 q/s** (**10.93x**, p50 `4.6 ms`, p99 `9.0 ms`).
  - **`GROUP BY` partials:** **532.0 q/s** (**13.71x**, p50 `7.7 ms`, p99 `13.5 ms`).
  - **`ORDER BY val DESC LIMIT 10`:** **967.1 q/s** (**14.11x**, p50 `4.2 ms`, p99 `8.2 ms`).
  - **RRF over two rankings:** **550.3 q/s** (**16.42x**, p50 `8.2 ms`, p99 `14.1 ms`).
  - **4-shard keep-alive mTLS:** `400.8 / 209.9 / 296.8 / 217.7 q/s`.
- **Distributed joins & secondary-index scatter-gather on 8 shards (vs 1 shard):**
  - **Broadcast join (500-row dim):** **430 q/s** (`429.5`, **9.85x**).
  - **Co-partitioned KV x document aggregate:** **6,085 q/s** (`6,085.2`, **11.86x**).
  - **Co-partitioned row output:** **3,383 q/s** (`3,382.8`, **6.88x**).
  - **`SIDX` range (101 values):** **6,885 q/s** (`6,884.6`, **1.52x**).
  - **`SIDX` equality:** `23,896 q/s` (`0.33x` of 1-shard `72,306 q/s` because point lookups fan out to all shards).
- **Multi-shard change stream (4 shards, 4 writers):** `4,000/4,000` puts delivered exactly once (0 duplicates), **51,668 events/s**, publish-to-receive **p50 132 us**, p99 `702 us`.

<details>
<summary>Full distributed AQL pushdown, join & SIDX breakdown (median of 3)</summary>

**Distributed AQL pushdown (queries/s; p50 / p99 latency in ms for 1 and 8 shards):**

- **1 shard (`tcp`)**
  - **Filtered scan:** 71.3 (58.1 / 95.7)
  - **`GROUP BY` partials:** 38.8 (101.0 / 113.7)
  - **Top-10:** 68.5 (55.5 / 81.2)
  - **RRF (2 rankings):** 33.5 (117.6 / 156.4)
- **2 shards (`tcp`)**
  - **Filtered scan:** 96.0 (1.34x)
  - **`GROUP BY` partials:** 84.8 (2.18x)
  - **Top-10:** 112.4 (1.64x)
  - **RRF (2 rankings):** 48.3 (1.44x)
- **4 shards (`tcp`)**
  - **Filtered scan:** 469.4 (6.58x)
  - **`GROUP BY` partials:** 320.5 (8.26x)
  - **Top-10:** 704.8 (10.28x)
  - **RRF (2 rankings):** 291.9 (8.71x)
- **4 shards (keep-alive mTLS)**
  - **Filtered scan:** 400.8 (5.62x)
  - **`GROUP BY` partials:** 209.9 (5.40x)
  - **Top-10:** 296.8 (4.33x)
  - **RRF (2 rankings):** 217.7 (6.49x)
- **8 shards (`tcp`)**
  - **Filtered scan:** **779.9**, 10.93x (4.6 / 9.0)
  - **`GROUP BY` partials:** **532.0**, 13.71x (7.7 / 13.5)
  - **Top-10:** **967.1**, 14.11x (4.2 / 8.2)
  - **RRF (2 rankings):** **550.3**, 16.42x (8.2 / 14.1)

**Distributed joins and secondary-index lookups (QPS):**

- **1 shard**
  - **Broadcast join (500-row dim):** 43.6
  - **Co-partitioned agg:** 512.9
  - **Co-partitioned rows:** 491.0
  - **`SIDX` eq:** **72,306.1**
  - **`SIDX` range (101 values):** 4,517.1
- **2 shards**
  - **Broadcast join (500-row dim):** 109.4 (2.50x)
  - **Co-partitioned agg:** 1,820.8 (3.55x)
  - **Co-partitioned rows:** 1,363.2 (2.77x)
  - **`SIDX` eq:** 45,967.7 (0.63x)
  - **`SIDX` range (101 values):** 5,636.9 (1.24x)
- **4 shards**
  - **Broadcast join (500-row dim):** 215.4 (4.94x)
  - **Co-partitioned agg:** 2,733.9 (5.33x)
  - **Co-partitioned rows:** 2,006.1 (4.08x)
  - **`SIDX` eq:** 32,957.8 (0.45x)
  - **`SIDX` range (101 values):** 5,576.8 (1.23x)
- **8 shards**
  - **Broadcast join (500-row dim):** **429.5**, 9.85x
  - **Co-partitioned agg:** **6,085.2**, 11.86x
  - **Co-partitioned rows:** **3,382.8**, 6.88x
  - **`SIDX` eq:** 23,895.8, 0.33x
  - **`SIDX` range (101 values):** **6,884.6**, 1.52x

</details>

### Cost-Based Optimizer, Copy-on-Write Branching & Agent Memory

Measured with `bench/db/bench_opt_stream_branch.aln` ([`results_opt_stream_w11.json`](../bench/db/results_opt_stream_w11.json)) and `bench/db/bench_aimem_htap.aln` ([`results_aimem_htap_w12.json`](../bench/db/results_aimem_htap_w12.json)), comparing against unoptimized/exhaustive paths on the same engine:

- **Cost-based `aql_opt`:**
  - Prepared PK plan: **94.2 ns** vs residual-filtered 100k-row full scan `26,678,208 ns` (**283,228x**).
  - Optimized 3-way join: **39,687 ns** vs fixed bad join order `20,463,873 ns` (**515.6x**).
- **`branch` O(1) forks:** **7.43 ns** at 100 rows and **7.36 ns** at 100k rows (zero-copy root sharing).
- **`ai_memory` (20k rows, 8-d, 128 queries, pool 128):**
  - **100%** Recall@10 at **3,294 QPS**, p50 **302 µs**, p99 `370 µs` (vs exhaustive `1,471 µs`).
  - `mem-fork-episode` **12.89 ns**; index build `335 ms`.
- **`dw_live_bridge` (100k base rows, 2 contiguous PK ranges, median of 5):**
  - 100 mutations: **0.300 ms** (**548.7x** full ingest).
  - 1,000 mutations: **0.675 ms** (**239.0x** full ingest, **45.2x** layout rebuild).
  - 5,000 mutations: **2.461 ms** (**71.8x** full ingest).

### Live Zero-ETL HTAP (`DwDeltaTable`, Multi-Shard CDC) & Encrypted Backups

Measured with `bench/db/bench_htap_dw_delta_w13.aln` ([`results_htap_dw_delta_w13.json`](../bench/db/results_htap_dw_delta_w13.json), 100k base rows with `id:i64`, `region:DwStrDict`, `category:DwStrDict`, `amount:i64`, median of 5, checksum-verified against rebuilt tables):

- **Single-shard `dw_htap_delta` (100k rows, end-to-end apply + query):**
  - **100 mutations:** **1.46 ms** (`331 us` apply, `1.11 ms` query) vs `295.4 ms` stock AlienDW rebuild (**202.8x**) and `124.6 ms` dictionary rebuild (**85.5x**).
  - **1,000 mutations:** **3.50 ms** (`2.297 ms` apply) vs `289.7 ms` stock rebuild (**82.7x**) and `124.7 ms` dictionary rebuild (**35.6x**).
  - **5,000 mutations:** **13.92 ms** (`12.740 ms` apply) vs `258.3 ms` stock rebuild (**18.6x**) and `116.3 ms` dictionary rebuild (**8.4x**).
  - **Compaction & open:** folding 10 delta stripes of 100 mutations takes `0.113 ms`; opening a 100k-row session takes `34.4 ms`.
- **Multi-shard `dw_dist_htap` CDC (out-of-order shard batches + unified `GROUP BY`):**
  - **50k base rows:** **1.10 ms** (4 shards x 25 mutations, `0.57 ms` ingest) and **1.54 ms** (8 shards x 12 mutations, `1.00 ms` ingest).
  - **100k base rows:** **1.94 ms** (4 shards, `0.77 ms` ingest) and **2.34 ms** (8 shards, `1.14 ms` ingest).
- **`db.backup_enc` Suite 1 (`ADBE` v1 ChaCha20-Poly1305):** about **150 MB/s** (`151.6 MB/s` seal / `140.7 MB/s` open on a 1 MiB payload).

<details>
<summary>Full Live Zero-ETL HTAP breakdown (median of 5, ms)</summary>

**Single shard, 100k base rows:**

- **100 mutations**
  - **Apply:** 0.331
  - **Query:** 1.107
  - **Incremental end to end:** **1.457**
  - **Stock rebuild:** 295.401
  - **Dictionary rebuild:** 124.593
  - **Speedup (stock / dict):** 202.8x / 85.5x
- **1,000 mutations**
  - **Apply:** 2.297
  - **Query:** 1.233
  - **Incremental end to end:** **3.501**
  - **Stock rebuild:** 289.670
  - **Dictionary rebuild:** 124.723
  - **Speedup (stock / dict):** 82.7x / 35.6x
- **5,000 mutations**
  - **Apply:** 12.740
  - **Query:** 1.172
  - **Incremental end to end:** **13.916**
  - **Stock rebuild:** 258.306
  - **Dictionary rebuild:** 116.307
  - **Speedup (stock / dict):** 18.6x / 8.4x

**Multi-shard `dw_dist_htap` CDC:**

- **4 shards · 50,000 base rows · 100 mutations**
  - **Ingest:** 0.572
  - **Query:** 0.531
  - **End to end:** **1.103**
- **8 shards · 50,000 base rows · 96 mutations**
  - **Ingest:** 1.005
  - **Query:** 0.544
  - **End to end:** **1.541**
- **4 shards · 100,000 base rows · 100 mutations**
  - **Ingest:** 0.769
  - **Query:** 1.183
  - **End to end:** **1.939**
- **8 shards · 100,000 base rows · 96 mutations**
  - **Ingest:** 1.141
  - **Query:** 1.136
  - **End to end:** **2.336**

</details>

### Multi-Shard ACR, HTAP & Real Mobile Hardware

- **Multi-Shard ACR Scaling (`bench/db/bench_aliendb_acr.aln`, 1 -> 32 shards):**
  - Reads: **55.2M reads/s** (1 shard) -> **214.1M reads/s** (4 shards).
  - Writes: **3.43M writes/s** (1 shard) -> **11.43M writes/s** (4 shards), **10.03M writes/s** (32 shards).
- **Zero-ETL AlienDB <-> AlienDW HTAP (`bench/db/bench_htap_dw.aln`):**
  - 50k-row zero-copy `ColSegment` handoff: **1.48-1.63 ms** (**71.8x-82.7x** vs row ingest).
  - Live concurrent ACR HTAP: **178,312 tx/s** OLTP + **1,099 rollups/s** OLAP with bit-exact checksum parity (`dw=243513136 == db=243513136`).
- **8-Shard ACR Cluster (160k parallel reads):** AlienDB ACR (8 workers) **1.03 ms** (`155.3M ops/s`) vs 8-file SQLite3 pthreads `65.0 ms` (**~63x**).
- **Apple Silicon M4 Pro (`arm64` macOS, Apple `clang -O3`, `214 KiB` reactive / `263 KiB` full `--lib` Mach-O `.o`, vs system `-lsqlite3`, 3-run median):**
  - 500k PK (including table build): **12.28 ms** vs SQLite3 `161.63 ms` (**13.2x**).
  - 50k secondary index (including index build): **11.37 ms** vs SQLite3 `30.80 ms` (**2.7x**).
  - 20x columnar agg (1M row visits): **0.60 ms** vs SQLite3 `19.81 ms` (**33.0x**).
  - AlienGraph 200k edges (full load + G1 + G2 + G3): **16.46 ms**; `embed_reactive.aln` (`214 KiB` `.o`) verified live with Apple `clang -O3`.
- **Android 15 AArch64 (`arm64-v8a`, static zero-libc ELF64; `425 KiB` AlienGraph, `460 KiB` Pager, `679 KiB` Vector, `902 KiB` FTS):**
  - **Core & WAL:** 1M SIMD col agg **0.96 ms**; 2k WAL **2.91 ms** (Tier 2 `fdatasync` **4.09 ms**, `gc50` **2.26 ms**).
  - **AlienGraph:** 200k load **22.03 ms**; 2-hop **3.77 ms**.
  - **Pager + PITR (1M rows, 16 MiB pool):** random load **1,178 ms**, point get **695.9 ms** (`1.44M/s`), range scan **16.19 ms**, update 200k **256.2 ms**.
  - **Pager sorted WAL bulk load:** **47.02 ms** (`21.3M rows/s`) + `25.0 ms` ckpt; 36/36 `pitr_test` PASS.
  - **BM25 FTS (20k docs):** build **109.28 ms**, 1-term **260,630 QPS** (`1.92 ms`), 2-term AND **159,275 QPS** (`3.14 ms`), 3-term OR **32,010 QPS** (`15.62 ms`).
  - **JSONB & Vector:** JSONB GIN `@>` **36,489 QPS** (`27.41 ms`), Hybrid RRF **8,616 QPS** (`58.03 ms`), IVF-SQ8 (Recall 1.0) **19,735 QPS**, filtered HNSW **10,500 QPS**.

### Current Ceilings & Known Limits

- **No-WAL durability:** 10M no-WAL `mmap` bulk ingest sweeps LMDB 7/7 (`2,792` vs `4,526 ms`, `574` vs `646 MiB` VmHWM) but is durable only at checkpoints (matching LMDB `MDB_NOSYNC`); acknowledged transactions require WAL-logged modes.
- **Pager reads, unbuffered load & copying-GC memory:**
  - Unbuffered `single_load1M` (`1,712.4` vs RocksDB `1,334.8 ms`) is a documented loss (not a verified ceiling): process-wide `strace -c` totals on the isolated `single_load1M` run measure `17` `fdatasync` (`17.8 ms`), `4,632` `pwrite64` (`30.95 ms`), `108` `io_uring_enter` (`33.1 ms`), and `5` `fsync` (`231.3 ms`, of which `4` `fsync` calls occur outside the timed load; total syscalls `336.6 ms`), leaving the residual gap unattributed. Within the same 16 MiB pool budget, `wb_single` (`1,062.4 ms`), `batch` (`1,223.7 ms`), `wb_batch`, and `mmap` all win `#1` over RocksDB (`1,052-1,307 ms` load, `308.0` vs `309.3 ms` `update200k`).
  - 10M pool VmHWM (`158 MiB` vs RocksDB `47 MiB`) reflects Alien's 2-space copying GC reserving `2 x 64 MiB` (`128 MiB` `RssAnon`) once `27.9 MB` of live state crosses 50% of the 32 MiB semispace (`--gc-stats`).
- **Relational `SIGKILL`-safe WAL commits:** LevelDB 1.23 `sync=false` (`2.612 ms`) leads relational `WalSyncUnbuffered` (`4.771 ms`); for dense fixed-width integer KV tables, `wal_fast` achieves **2/2 matched-durability `#1` wins** (`FastUnbuffered` `1.847` vs `2.612 ms` = `1.41x` `SIGKILL`-safe; `FastSync` `5,242.6` vs `5,729.8 ms` = `1.09x` power-loss durable), while opt-in `FastBuffered` (`0.295 ms` = `8.85x`, 32 KiB userspace buffer, NOT `SIGKILL`-safe) is reported separately.
- **Edge WebAssembly (`wasm32`):**
  - `build_10k_single_row_ms` runs 10,000 separate persistent immutable MVCC transactions (passing only the latest root forward, incurring per-commit persistent HAMT + AVL path-copy allocations) vs `sql.js` mutating 1 B-tree in place inside 1 single `BEGIN...COMMIT` transaction (mismatched transaction granularity, not an unavoidable MVCC ceiling).
  - Opening a pre-paged `sql.js` image remains faster than `ADBW` v3 reload (`0.344` vs `8.33 ms` cold, `2.14` vs `24.48 ms` full reload + query on Node) and `checkpoint_codec` (`0.78` vs `4.89 ms`) because AlienDB eagerly validates full CRC32C and rehydrates all rows/trees while `sql.js` defers page parsing until query time; nonempty v3 checkpoints require upgraded readers.
- **Native C-ABI binary size:** `embed_lite_c` is within a few percent of `embed_wasm` on native targets (compared to `60.38%` savings on Wasm) because the shared store and runtime dominate native objects.
- **Benchmark provenance:** All 13 runnable benchmark suites are freshly measured on this host against live SQLite 3.54.1, LMDB 0.9.33, LevelDB 1.23, RocksDB 9.7.3, and `sql.js`; unavailable host engines (DuckDB 1.1.3, Valkey 8.0.1, PostgreSQL 17.2) are carried forward explicitly untouched.
- **Distributed cluster scaling:** `SIDX` equality loses throughput as shards increase (`0.34x` at 8 shards due to all-shard fan-out), hybrid search peaks at 4 shards, `438-578` contended multi-shard 2PC transfers per run abort cleanly, scaling stays sublinear on a single host, and there is no external distributed DB baseline yet.
- **Same-engine baselines:** `dw_htap_delta`, `dw_dist_htap`, `pager_vacuum`, `ai_memory`, `dw_live_bridge`, `aql_opt`, and `branch` compare against other AlienDB/AlienDW paths, and `backup_enc` throughput comes from a 1 MiB local probe without an external baseline.
- **Shared-host variance:** benchmarks run on a shared 192-vCPU Linux VM (load averages `30` to `71`) using multi-run medians; compare rows within each matched sweep rather than across unrelated runs.

---

## Using AlienDB with Universal AlienMVC (Web, AlienTouch, Desktop & AlienOS)

**[Universal AlienMVC (`mvc`)](ALIEN-MVC-GUIDE.md)** uses AlienDB (`db.types`, `db.store`, `db.storage/DiskDb`, and typed AQL/MVCC queries) as its single storage layer across all four application targets:

- **Web servers (`mvc.model`)**: single-writer `DiskDb` (`MvcRepo`) with `O(|ops|)` delta-replicated reader actors, `AmortizedLease`, optimistic `row-ver` CAS, and forward-only migrations (`mvc.migrate`).
- **AlienTouch & WebAssembly**: direct `--caps none --strict-types` import of pure `db.store` repositories and `defschema`/`Changeset` codecs for AOT and `wasm32-web` builds (or `alien-mvc gen touch-schema` for `.ambc`).
- **Native Desktop (`mvc.desktop`)**: one authoritative local `DiskDb` opened explicitly via `disk-db-open-mode` / empty-dir-only `disk-db-create`, executing app writes and local sync metadata (reserved table `65500`) in one atomic `disk-db-exec-txn-checked` transaction.
- **AlienOS (`mvc.os`)**: pure `db.store` MVCC tables persisted as compact versioned JSON snapshots (`<= 65,536 B`) through an injected `/app` `FileCap`.

See the **[AlienMVC User Guide](ALIEN-MVC-GUIDE.md)**, **[Alien App Builder Guide](ALIEN-APP-BUILDER-GUIDE.md)**, and the 4-platform **[Universal AlienPic](../examples/alienpic/mvc/README.md)** sample sharing [`alienpic_store.aln`](../examples/alienpic/mvc/alienpic_store.aln) across every platform.

For Level 2-4 apps, AlienDB also hosts the restart-durable privacy deny fence and cleanup journal (`lib/privacy/erasure.aln`, tables `65510..65511`) feeding privacy-filtered AlienDW CDC (`lib/mvc/warehouse.aln`) and Alien-ML (`lib/mvc/ml.aln`); see the **[Verified Privacy Guide](ALIEN-PRIVACY-GUIDE.md)**.
