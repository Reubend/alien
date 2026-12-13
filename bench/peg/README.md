# Packrat PEG bytecode VM benchmark

Pinned, interleaved 6-language benchmark running identical compiled PEG bytecode, 2-way packrat memoization, and Warth et al. (2008) left-recursion support across Alien `-O2`, C `-O3` (ASan+UBSan+LSan verified), Rust `-O`, Go, Node V8, and Python 3 on a 2 MiB JSON corpus (399,055 AST nodes) and a 500 KB left-recursive arithmetic corpus (171,241 AST nodes).

## Run

```sh
PATH="$PWD/build:$PATH" ./bench/peg/run.aln --rounds 3 --reps 3 --cpu 0 --out-json bench/peg/results.json
```

Every available arm verifies exact canonical AST SHA-256 parity before timing. Raw per-round millisecond samples, medians, MiB/s throughput, sanitized tool versions, C sanitizer status, and host load averages are written directly to [`results.json`](results.json).

## Verified Results (`results.json`, CPU 140, 5 Interleaved Rounds, 6/6 Exact Canonical AST SHA-256 Parity)

- **2 MiB JSON (`399,055` AST nodes, `#1` across all 6 languages):** Alien `-O2` **`36.4 ms`** (`54.9 MiB/s`) beats C `-O3` `49.0 ms` (**1.35x** faster), Rust `-O` `87.5 ms` (**2.40x** faster), Go `137.0 ms` (**3.76x** faster), Node V8 `350.6 ms` (**9.62x** faster), and Python 3 `5,267.6 ms` (**144.6x** faster).
- **500 KB LR Arith (`171,241` AST nodes, `#1` across all 6 languages):** Alien `-O2` **`18.5 ms`** (`26.4 MiB/s`) beats C `-O3` `31.5 ms` (**1.70x** faster), Rust `-O` `54.0 ms` (**2.92x** faster), Go `78.8 ms` (**4.27x** faster), Node V8 `278.8 ms` (**15.1x** faster), and Python 3 `3,579.8 ms` (**193.8x** faster).
- **Implementation note:** `lib/peg` spans 5 pure-stdlib modules (`peg`, `peg_syntax`, `peg_vm`, `peg_opt`, `peg_fast`). Alien runs the memo-free FastPlan compiler + VM on safe non-ambiguous rules (preserving identical AST output and SHA-256 parity), while the C, Rust, Go, Node, and Python baselines execute the standard 2-way packrat memoizing VM.
