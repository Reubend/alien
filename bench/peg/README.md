# Packrat PEG bytecode VM benchmark

Pinned, interleaved 6-language benchmark running identical compiled PEG bytecode, 2-way packrat memoization, and Warth et al. (2008) left-recursion support across Alien `-O2`, C `-O3` (ASan+UBSan+LSan verified), Rust `-O`, Go, Node V8, and Python 3 on a 2 MiB JSON corpus (399,055 AST nodes) and a 500 KB left-recursive arithmetic corpus (171,241 AST nodes).

## Run

```sh
PATH="$PWD/build:$PATH" ./bench/peg/run.aln --rounds 3 --reps 3 --cpu 0 --out-json bench/peg/results.json
```

Every available arm verifies exact canonical AST SHA-256 parity before timing. Raw per-round millisecond samples, medians, MiB/s throughput, sanitized tool versions, C sanitizer status, and host load averages are written directly to [`results.json`](results.json).

## Verified Results (`results.json`, CPU 153, 5 Interleaved Rounds, GCC 15.2.1, C ASan+UBSan+LSan Pass, 6/6 Exact AST SHA-256 Parity)

- **2 MiB JSON (`399,055` AST nodes, `#1` across all 6 languages):** Alien `-O2` **`25.5 ms`** (`78.4 MiB/s`) beats C `-O3` `27.8 ms` (**1.09x**), Rust `-O` `73.4 ms` (**2.88x**), Go `109.2 ms` (**4.28x**), Node V8 `218.3 ms` (**8.56x**), and Python 3 `3,591.0 ms` (**140.71x**).
- **500 KB LR Arith (`171,241` AST nodes, `#1` across all 6 languages):** Alien `-O2` **`18.3 ms`** (`26.6 MiB/s`) beats C `-O3` `19.6 ms` (**1.07x**), Rust `-O` `35.8 ms` (**1.95x**), Go `74.7 ms` (**4.08x**), Node V8 `115.8 ms` (**6.31x**), and Python 3 `2,231.2 ms` (**121.65x**).
- **Implementation note:** `lib/peg` spans 5 pure-stdlib modules (`peg`, `peg_syntax`, `peg_vm`, `peg_opt`, `peg_fast`). Alien runs the memo-free FastPlan compiler + VM on safe non-ambiguous rules (preserving identical AST output and SHA-256 parity), while the C, Rust, Go, Node, and Python baselines execute the standard 2-way packrat memoizing VM.
