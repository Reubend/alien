# JSON Schema, RFC 6902 Patch, and JMESPath benchmark

Pinned, interleaved, SHA-256-verified 5-language benchmark for JSON Schema validation (20,000 orders against a 40-rule schema), RFC 6902 diff + apply (10,000 order pairs), and JMESPath evaluation (20,000 queries) comparing Alien `-O2` against C `-O3` (ASan+UBSan+LSan verified), Go, Node V8, Python stdlib, and Python `jsonschema`/`jsonpatch`.

## Run

```sh
PATH="$PWD/build:$PATH" ./bench/jsonschema/run.aln /tmp/js_bench 0 3 --out-json bench/jsonschema/results.json
```

Raw per-round millisecond samples, medians, verified digests, sanitized tool versions, C sanitizer status, and host load averages are written directly to [`results.json`](results.json).

## Verified Results (`results.json`, CPU 140, 5 Rounds, GCC 11.5.0 `-O3`, 3/3 Bit-Exact SHA-256 Parity)

- **`validate` (`#1` across all 5 languages!):** Alien **`49.1 ms`** vs C `-O3` `57.6 ms` (**1.17x** faster), Go `76.1 ms` (**1.55x** faster), Node V8 `114.3 ms` (**2.33x** faster), Python stdlib `726.4 ms` (**14.8x** faster), and Python `jsonschema` `3725.1 ms` (**75.9x** faster), using compiled `FPlan`/DFA validation (`lib/jsonschema*.aln`, SHA-256 `f73442e9b8f9f1e67ca18c0f1938982b57361416942c15394c9647a2d9e4f62a`).
- **`patch` (`#1` across all 5 languages!):** Alien **`53.4 ms`** vs C `-O3` `71.3 ms` (**1.34x** faster), Go `211.6 ms` (**3.96x** faster), Node V8 `311.5 ms` (**5.84x** faster), Python stdlib `659.0 ms` (**12.3x** faster), and Python `jsonpatch` `1391.9 ms` (**26.1x** faster), with all 20,000 `orders.jsonl` documents parsed into live heap identically across all arms (SHA-256 `b882dd767038726b371cf233eef0741e5f201128a123225263b8a586a736c62f`).
- **`query` (parity with C `-O3`):** Alien **`4.00 ms`** vs C `-O3` `3.97 ms` (`0.99x`), beating Go `4.68 ms` (**1.17x** faster), Node V8 `15.7 ms` (**3.93x** faster), and Python stdlib `28.0 ms` (**7.01x** faster) via compiled `JmPlan` evaluation (`lib/jmespath*.aln`, SHA-256 `9432bbc41321b691e0ee4938e4537a0ceda1ad5671c191e742d3dec97cc5a0fe`).
