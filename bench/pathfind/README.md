# Spatial Pathfinding and Road-Network Routing Benchmark

Pinned, interleaved five-language benchmark comparing Alien (`pathfind`, `-O2`) against C (`gcc -std=c11 -O3 -march=native`), Go (`go build`, `GOMAXPROCS=1`), Node.js (V8), and CPython 3.

## Running

```bash
PATH="$PWD/build:$PATH" ./bench/pathfind/run.aln --cpu 0 --rounds 5
```

Pass `--cpu N` for an idle logical CPU and an odd `--rounds` between 3 and 11 (default 3). The runner prints toolchain versions, `uptime` before and after, every sample, and per-arm median/min/max durations in nanoseconds. Every timed sample must reproduce the exact rolling distance checksum produced during fixture preparation; the C reference also runs every workload under AddressSanitizer, UndefinedBehaviorSanitizer, and LeakSanitizer (`detect_leaks=1:halt_on_error=1`) before timing.

## Workloads

- **`grid_astar`:**
  - **Fixture:** 512x512 room-and-pillar building floorplan, 200 cross-map queries
  - **Measure:** 8-way strict no-corner-cutting Octile 4-ary heap A* with path reconstruction
- **`grid_jps`:**
  - **Fixture:** Exact same 512x512 floorplan and 200 queries
  - **Measure:** 8-way strict no-corner-cutting Jump Point Search with jump-segment expansion (identical distance checksum to `grid_astar`)
- **`road_bidir`:**
  - **Fixture:** 50,000-node (250x200), 199,100-edge directed arterial+local road grid, 200 queries
  - **Measure:** Bidirectional Dijkstra (`mu <= top_f + top_b`) with full path reconstruction
- **`road_ch`:**
  - **Fixture:** Exact same 50,000-node / 199,100-edge road grid and preprocessed CH, 2,000 queries
  - **Measure:** Bidirectional upward CH query with Stall-on-Demand and iterative shortcut unpacking

All five arms load identical binary fixtures (`grid.bin`, `road.bin`, `ch.bin`) outside the timed region and reuse generation-stamped search buffers across batch queries. Input I/O and offline CH preprocessing (`pathfind/ch-build`) run outside the query timing window.

## Reference Results (5 Interleaved Rounds, Pinned Core)

Medians of 5 interleaved rounds pinned to one core on an x86-64 host (pass `--out-json <path>` or set `ALIEN_OUT_JSON`; CPU 144, GCC 15.2.1 `-O3 -march=native`, Go 1.27.3, Node v24.19.0, system `/usr/bin/python3` CPython 3.9.25, Clang 21.1.0 ASan+UBSan+LSan clean; all 20 arms `med/min <= 1.13`; see [`results.json`](results.json)). Single-core `taskset` pinning serializes V8's background JIT/GC threads onto the same core as JS execution, so relative Node.js timings shift on quiet or multi-core runs:

- **`grid_astar` (512x512, 200 queries, #1 overall):**
  - **Alien `-O2`:** 77.1 ms (**1.45x** faster than C `111.5 ms`, **2.24x** Go `172.5 ms`, **4.08x** Node `314.8 ms`, **73.0x** Python `5,624.8 ms`)
- **`grid_jps` (512x512, 200 queries, #1 overall):**
  - **Alien `-O2`:** 7.92 ms (**2.10x** faster than C `16.60 ms`, **2.60x** Go `20.60 ms`, **11.76x** Node `93.15 ms`, **219.4x** Python `1,737.4 ms`)
- **`road_bidir` (50k nodes, 200 queries, #1 overall):**
  - **Alien `-O2`:** 241.8 ms (**1.05x** faster than C `253.0 ms`, **1.79x** Go `432.8 ms`, **2.64x** Node `638.1 ms`, **25.8x** Python `6,241.5 ms`)
- **`road_ch` (50k nodes, 2,000 queries, #1 overall):**
  - **Alien `-O2`:** 135.6 ms (**1.12x** faster than C `152.0 ms`, **1.42x** Go `192.0 ms`, **2.52x** Node `341.6 ms`, **28.5x** Python `3,864.5 ms`)

In pure Alien `-O2`, JPS runs **9.7x** faster than A* on the 512x512 map with identical optimal path costs, and Contraction Hierarchies runs **17.8x** faster per query than Bidirectional Dijkstra on the 50,000-node road network with identical shortest-path distances and unpacked paths.

## Pure-Stdlib Optimizations Driving the 4/4 #1 Sweep

- **64-bit JPS bitset scanning (`lib/pathfind_grid.aln`):** Packs grid rows and columns into split 32-bit fixnum word pairs (avoiding BigInt allocation on bit-word fills) so Jump Point Search scans up to 64 cells per step with bitwise forced-neighbor detection.
- **62-bit A* and 256-bucket Dial road queues (`lib/pathfind_grid.aln`, `lib/pathfind_road.aln`):** Uses compact generation-stamped priority buckets with automatic tier-2 fallback above `2^19` cells / `2^37` cost and fast stamp resets across batch queries.
- **Contraction Hierarchies Stall-on-Demand (`lib/pathfind_road.aln`):** Prunes suboptimal settled upward vertices using generation-stamped downward neighbor checks and iterative shortcut unpacking.
