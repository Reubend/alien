# Persistent Rope & RGA CRDT Benchmark (`bench/rope_crdt/`)

Pinned, rotated, interleaved five-language benchmark comparing Alien (`lib/rope.aln` and `lib/crdt_rga.aln`, `-O2 --strict-types`) against C11 (`-O3 -march=native`, verified clean under ASan + UBSan + LSan with leak detection enabled), Go, Node.js, and Python across two text-editing workloads with exact final-document SHA-256 parity:

- **`rope`:** 100,000 random edits (45% inserts, 45% deletes, 10% line fetches, persistent snapshot every 10,000 ops) on a ~1 MiB UTF-8 document.
- **`rga`:** 50,000 collaborative edits across 3 RGA replicas exchanging ops one round late in shuffled order, then converging.

## Reproducing

Run from the repository root with `build/` on `PATH`:

```sh
export PATH="$PWD/build:$PATH"
./bench/rope_crdt/run.aln --cpu 80 --reps 5 --out-json bench/rope_crdt/results.json
```

Optional overrides: `ALIEN_CC` / `ALIEN_GCC`, `ALIEN_SANITIZER_CC`, `ALIEN_PYTHON_BIN`, `ALIEN_OUT_JSON`.

## Latest Verified Results (`bench/rope_crdt/results.json`, CPU 140, 5 Rounds)

- **`rope`:** Alien **77.3 ms (`#1`: `1.76x` faster than C -O3 `136.2 ms`, `3.02x` faster than Go `233.6 ms`, `6.06x` faster than Node.js `468.4 ms`, `34.91x` faster than Python `2698.2 ms`)**.
- **`rga`:** Alien **101.7 ms** (self-contained 16B/32B blocks and 4-slot replica interning in `lib/crdt_rga_fast.aln`; beats Go `395.4 ms` by `3.89x`, Node.js `801.4 ms` by `7.88x`, Python `3228.0 ms` by `31.75x`; Active WIP vs C -O3 `75.7 ms`).

## Open Compiler Optimization Opportunities (Active WIP)

- **Persistent RGA path-copying allocation (`rga` `101.7 ms` vs C `75.7 ms` = `1.34x`):** Alien's persistent `RgaText` API preserves value immutability across 150,000 replica apply operations vs C's in-place mutable arrays. Further linear/affine `!RgaText` in-place FBIP mutation and compact unboxed B-tree node layouts are Active WIP.
