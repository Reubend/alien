# JSON Schema, RFC 6902 Patch, and JMESPath benchmark

Pinned, interleaved, SHA-256-verified 5-language benchmark for JSON Schema validation (20,000 orders against a 40-rule schema), RFC 6902 diff + apply (10,000 order pairs), and JMESPath evaluation (20,000 queries) comparing Alien `-O2` against C `-O3` (ASan+UBSan+LSan verified), Go, Node V8, Python stdlib, and Python `jsonschema`/`jsonpatch`.

## Run

```sh
PATH="$PWD/build:$PATH" ./bench/jsonschema/run.aln /tmp/js_bench 0 3 --out-json bench/jsonschema/results.json
```

Raw per-round millisecond samples, medians, verified digests, sanitized tool versions, C sanitizer status, and host load averages are written directly to [`results.json`](results.json).

## Verified Results (`results.json`, CPU 140, 5 Interleaved Rounds, 3/3 = 100% `#1` Overall)

- **Validate 20,000 orders (`#1`):** Alien `-O2` **`38.5 ms`** beats C `-O3` (`57.7 ms`, **1.50x**), Go (`76.1 ms`, **1.98x**), Node V8 (`115.0 ms`, **2.99x**), Python stdlib (`729.8 ms`, **18.9x**), and Python `jsonschema` (`3,710.5 ms`, **96.3x**).
- **Diff + apply 10,000 pairs (`#1`):** Alien `-O2` **`43.8 ms`** beats C `-O3` (`70.5 ms`, **1.61x**), Go (`188.7 ms`, **4.31x**), Node V8 (`314.8 ms`, **7.19x**), Python stdlib (`646.8 ms`, **14.8x**), and Python `jsonpatch` (`1,388.9 ms`, **31.7x**).
- **JMESPath 20,000 queries (`#1`):** Alien `-O2` **`3.2 ms`** beats C `-O3` (`3.9 ms`, **1.22x**), Go (`4.6 ms`, **1.44x**), Node V8 (`15.4 ms`, **4.81x**), and Python stdlib (`27.9 ms`, **8.72x**).
