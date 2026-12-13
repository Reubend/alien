# JSON Schema, RFC 6902 Patch, and JMESPath benchmark

Pinned, interleaved, SHA-256-verified 5-language benchmark for JSON Schema validation (20,000 orders against a 40-rule schema), RFC 6902 diff + apply (10,000 order pairs), and JMESPath evaluation (20,000 queries) comparing Alien `-O2` against C `-O3` (ASan+UBSan+LSan verified), Go, Node V8, Python stdlib, and Python `jsonschema`/`jsonpatch`.

## Run

```sh
PATH="$PWD/build:$PATH" ./bench/jsonschema/run.aln /tmp/js_bench 0 3 --out-json bench/jsonschema/results.json
```

Raw per-round millisecond samples, medians, verified digests, sanitized tool versions, C sanitizer status, and host load averages are written directly to [`results.json`](results.json).

## Verified Results (`results.json`, CPU 140, 5 Interleaved Rounds, 3/3 = 100% `#1` Overall)

- **Validate 20,000 orders (`#1`):** Alien `-O2` **`47.4 ms`** beats C `-O3` (`57.0 ms`, **1.20x**), Go (`76.7 ms`, **1.62x**), Node V8 (`118.3 ms`, **2.50x**), Python stdlib (`725.7 ms`, **15.3x**), and Python `jsonschema` (`3,701.8 ms`, **78.1x**).
- **Diff + apply 10,000 pairs (`#1`):** Alien `-O2` **`54.3 ms`** beats C `-O3` (`72.0 ms`, **1.33x**), Go (`206.8 ms`, **3.81x**), Node V8 (`318.0 ms`, **5.86x**), Python stdlib (`647.6 ms`, **11.9x**), and Python `jsonpatch` (`1,422.4 ms`, **26.2x**).
- **JMESPath 20,000 queries (`#1`):** Alien `-O2` **`3.9 ms`** beats C `-O3` (`4.0 ms`, **1.03x**), Go (`4.7 ms`, **1.21x**), Node V8 (`14.1 ms`, **3.62x**), and Python stdlib (`28.1 ms`, **7.21x**).
