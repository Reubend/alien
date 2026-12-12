# JSON Schema, RFC 6902 Patch, and JMESPath benchmark

Pinned, interleaved, SHA-256-verified 5-language benchmark for JSON Schema validation (20,000 orders against a 40-rule schema), RFC 6902 diff + apply (10,000 order pairs), and JMESPath evaluation (20,000 queries) comparing Alien `-O2` against C `-O3` (ASan+UBSan+LSan verified), Go, Node V8, Python stdlib, and Python `jsonschema`/`jsonpatch`.

## Run

```sh
PATH="$PWD/build:$PATH" ./bench/jsonschema/run.aln /tmp/js_bench 0 3 --out-json bench/jsonschema/results.json
```

Raw per-round millisecond samples, medians, verified digests, sanitized tool versions, C sanitizer status, and host load averages are written directly to [`results.json`](results.json).

## Verified Results (`results.json`, CPU 144, 5 Rounds, GCC 15.2.1 `-O3`, Python 3.14.10, Clang 21.1.0 C ASan+UBSan+LSan Pass, 3/3 Bit-Exact SHA-256 Parity)

- **`validate` (`#1` across all 5 languages!):** Alien **`49.9 ms`** vs C `-O3` `55.8 ms` (**1.12x** faster), Go `73.3 ms` (**1.47x** faster), Node V8 `107.2 ms` (**2.15x** faster), and Python 3.14.10 stdlib `572.1 ms` (**11.46x** faster), using compiled `FPlan`/DFA validation (`lib/jsonschema*.aln`, SHA-256 `f73442e9b8f9f1e67ca18c0f1938982b57361416942c15394c9647a2d9e4f62a`).
- **`patch` (`#1` across all 5 languages!):** Alien **`51.8 ms`** vs C `-O3` `67.2 ms` (**1.30x** faster), Go `195.9 ms` (**3.78x** faster), Node V8 `293.3 ms` (**5.66x** faster), and Python 3.14.10 stdlib `399.7 ms` (**7.71x** faster), with all 20,000 `orders.jsonl` documents parsed into live heap identically across all arms (SHA-256 `b882dd767038726b371cf233eef0741e5f201128a123225263b8a586a736c62f`).
- **`query` (`Active WIP (optimization in progress)` vs C `-O3`):** Alien **`4.00 ms`** beats Go `4.30 ms` (**1.07x** faster), Node V8 `14.99 ms` (**3.75x** faster), and Python 3.14.10 stdlib `17.12 ms` (**4.28x** faster), while trailing C `-O3` `3.73 ms` (`1.07x`) via compiled `JmPlan` evaluation (`lib/jmespath*.aln`, SHA-256 `9432bbc41321b691e0ee4938e4537a0ceda1ad5671c191e742d3dec97cc5a0fe`).
- **Optional Python library arms:** Optional third-party Python `jsonschema`/`jsonpatch` packages were not installed in the Python 3.14.10 benchmark environment (`[SKIP]`), so `results.json` records the 5 installed arms cleanly without synthetic numbers.
