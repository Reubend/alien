# HTML5 Parse, Query and Sanitize Benchmark

Head-to-head benchmark of [`html5`](../../lib/html5.aln), [`css_selector`](../../lib/css_selector.aln) and [`html5_sanitize`](../../lib/html5_sanitize.aln) against self-contained ports in C, Go, Node.js and Python 3.

```sh
PATH="$PWD/build:$PATH" ./bench/html5/run.aln /tmp/html5-bench [cpu] [rounds]
```

## Workloads

[`alien_arm.aln`](alien_arm.aln) generates a deterministic 2,082,022-byte HTML5 document from a fixed LCG seed: a head with meta, title, style and script raw text, navigation, sections of articles (titles, meta lines with links of varying schemes, paragraphs with inline formatting, tag lists, images, comments), data tables, forms, quotes, UTF-8 prose and markup that the sanitizer must remove (`<script>`, `<iframe>`, `on*` handlers, `javascript:` and `data:` URLs). It holds 39,791 start tags, 53,653 attributes, 28,612 character references and 1,763 comments, and parses into 94,496 nodes. It also writes 200 selectors (5 variants of 40 templates covering type, class, id and attribute selectors with every operator, `:not()`, the child-indexed and typed structural pseudo-classes with An+B, all four combinators and selector lists), which match 136,980 elements in total.

- **Parse:** Full parse of the document into a DOM (tokenizer, tree construction, finalized node index)
- **Query:** 200 `querySelectorAll` calls on a parsed document, with selectors parsed before timing
- **Sanitize:** Parse the document as a body fragment, apply the allowlist, serialize the result (one pass in every arm; the library's default options add a verification pass that re-parses and re-sanitizes the output)

## Arms and Verification

- **Alien `-O2`** runs the full WHATWG algorithms of the library (every insertion mode, adoption agency, foster parenting, the complete named reference table, Selectors 4 matching).
- **C `-O3`** ([`baseline.c`](baseline.c)), **Go** ([`baseline.go`](baseline.go), standard library only), **Node.js** ([`baseline.cjs`](baseline.cjs), V8) and **Python 3** ([`baseline.py`](baseline.py), the standard `html.parser` tokenizer with a tree builder on top) implement the benchmark profile: the explicit-end-tag, explicit-`tbody` markup the generator emits, raw-text and RCDATA elements, the named references the document uses plus numeric references, the selector forms above and the same sanitizer allowlists and URL scheme rules. They are therefore lighter than a complete HTML5 parser, which favors them.
- Before timing, the runner writes every arm's DOM serialization, query results (match counts and document-order element indices) and sanitized output, and aborts unless all five SHA-256 digests agree for each workload. The C arm is also built with `-fsanitize=address,undefined` and run on all three workloads with leak detection (`[SKIP]` when no compiler links a sanitizer build).
- Each round runs every arm pinned to one CPU with `taskset`, rotating the arm order; each arm reports milliseconds per operation after a warmup (5 repetitions for parse and sanitize, 3 for query; Python runs fewer). The table reports the median over rounds, and the runner prints the load average at the start and end.

## Results

Five interleaved rounds on pinned logical CPU 130 (`gcc 15.2.1 -O3`, `go1.27.3`, Node `v24.19.0`, Python `3.14.10`; `clang 21.1.0` C ASan+UBSan clean 3/3; see [`results.json`](results.json)). SHA-256 digests were identical across all five arms: parse `20701ec18413344b7465b67b7129e003bfa89d8dba2cd383f5f537de2ed371d2`, query `ae2290a71cc79887ff28419584b532cb6e5ab93601bfd740b491dd9ac4a207f1`, sanitize `6823c0f49bafe12b774e1a5ebba722dfbeb4e49689011480c59812228577e5f8`.

- **Sanitize + serialize (`#1` overall across all 5 languages, median ms):**
  - **Alien `-O2`:** **8.73** (**1.65x** faster than C `-O3`, **2.75x** faster than Go, **12.7x** faster than Node.js, **65.0x** faster than Python 3.14)
  - **C `-O3` (ASan/UBSan clean):** 14.39
  - **Go:** 24.04
  - **Node.js (V8):** 111.19
  - **Python 3.14:** 567.53
- **Parse (2 MiB document, Active WIP vs C `-O3`, median ms):**
  - **Alien `-O2`:** **7.58** (**2.25x** faster than Go, **7.29x** faster than Node.js, **64.0x** faster than Python 3.14; within `1.22x` of the stripped profile C `-O3` baseline)
  - **C `-O3` (ASan/UBSan clean):** 6.23
  - **Go:** 17.06
  - **Node.js (V8):** 55.21
  - **Python 3.14:** 485.11
- **200 `querySelectorAll` queries (Active WIP vs C `-O3`, median ms):**
  - **Alien `-O2`:** **123.07** (best `100.07`; **1.62x** faster than Go, **2.43x** faster than Node.js, **37.8x** faster than Python 3.14)
  - **C `-O3` (ASan/UBSan clean):** 94.03
  - **Go:** 199.13
  - **Node.js (V8):** 299.11
  - **Python 3.14:** 4,651.61

## Open Compiler Optimization Opportunities (Active WIP)

- **Parse (`7.58 ms` vs stripped profile C `-O3` `6.23 ms`):** Alien runs the complete WHATWG HTML5 tokenizer and tree builder (`lib/html5*.aln`) while C implements only the benchmark markup subset; closing the remaining `1.35 ms` gap requires borrowed zero-copy string slices and inter-procedural bounds-check hoisting.
- **Query (`123.07 ms` vs C `94.03 ms`):** Right-to-left matching with an L2-compact packed `[id<<20|tag, cls, anc]` element index, specialized 2/3-branch hoisted scans (`scan2`/`scan3`), inline `val-src`, and ancestor bloom prefilter beats Go, Node, and Python cleanly; further tightening the inner selector loop under register pressure remains Active WIP.
