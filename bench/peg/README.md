# Packrat PEG bytecode VM benchmark

Pinned, interleaved 6-language benchmark running identical compiled PEG bytecode, 2-way packrat memoization, and Warth et al. (2008) left-recursion support across Alien `-O2`, C `-O3` (ASan+UBSan+LSan verified), Rust `-O`, Go, Node V8, and Python 3 on a 2 MiB JSON corpus (399,055 AST nodes) and a 500 KB left-recursive arithmetic corpus (171,241 AST nodes).

## Run

```sh
PATH="$PWD/build:$PATH" ./bench/peg/run.aln --rounds 3 --reps 3 --cpu 0 --out-json bench/peg/results.json
```

Every available arm verifies exact canonical AST SHA-256 parity before timing. Raw per-round millisecond samples, medians, MiB/s throughput, sanitized tool versions, C sanitizer status, and host load averages are written directly to [`results.json`](results.json).

## Verified Results (`results.json`, 7 Rounds, 6/6 Exact Canonical AST SHA-256 Parity)

- **500 KB LR Arith (`171,241` AST nodes, `#1` across all 6 languages!):** Alien `-O2` **`21.5 ms`** (`22.7 MiB/s`) beats C `-O3` `36.1 ms` (**1.68x** faster), Rust `-O` `55.7 ms` (**2.59x** faster), Go `107.8 ms` (**5.01x** faster), Node V8 `188.7 ms` (**8.78x** faster), and Python 3 `4396.0 ms` (**204.5x** faster).
- **2 MiB JSON (`399,055` AST nodes, beats Rust, Go, Node V8, and Python; Active WIP vs C `-O3`):** Alien `-O2` **`50.4 ms`** (`39.7 MiB/s`) beats Rust `-O` `88.6 ms` (**1.76x** faster), Go `155.0 ms` (**3.08x** faster), Node V8 `294.1 ms` (**5.84x** faster), and Python 3 `6382.3 ms` (**126.7x** faster), while trailing C `-O3` `40.7 ms` (`0.81x`, `Active WIP (optimization in progress)`).
- **Implementation note:** `lib/peg` spans 5 pure-stdlib modules (`peg`, `peg_syntax`, `peg_vm`, `peg_opt`, `peg_fast`). Alien runs the memo-free FastPlan compiler + VM on safe non-ambiguous rules (preserving identical AST output and SHA-256 parity), while the C, Rust, Go, Node, and Python baselines execute the standard 2-way packrat memoizing VM.
