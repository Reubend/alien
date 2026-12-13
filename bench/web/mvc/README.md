# Multi-User Board MVC Benchmark (`bench/web/mvc/`)

Reproducible head-to-head full-stack MVC benchmark comparing **Raw AlienWeb (`web` + `db`, pure `.aln` on ACR)** and **AlienMVC (`mvc`, compile-time MVC built on top of AlienWeb, `--acr --strict-types -O2`)** against four mainstream web stacks (**Go 1.27.3**, **Bun 1.3.11**, **Node.js v24.19.0**, and **Python 3.9.25 + SQLite WAL**) on the same Multi-User Board application.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../../docs/assets/bench/mvc-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../../docs/assets/bench/mvc-1-light.svg"><img src="../../../docs/assets/bench/mvc-1-light.svg" alt="AlienMVC M1: SSR Index (req/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../../docs/assets/bench/mvc-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../../docs/assets/bench/mvc-2-light.svg"><img src="../../../docs/assets/bench/mvc-2-light.svg" alt="AlienMVC M2: JSON REST API (req/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../../docs/assets/bench/mvc-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../../docs/assets/bench/mvc-3-light.svg"><img src="../../../docs/assets/bench/mvc-3-light.svg" alt="AlienMVC M3: Form POST Create (req/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../../docs/assets/bench/mvc-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../../docs/assets/bench/mvc-4-light.svg"><img src="../../../docs/assets/bench/mvc-4-light.svg" alt="AlienMVC M4: Validation 422 (req/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../../docs/assets/bench/mvc-5-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../../docs/assets/bench/mvc-5-light.svg"><img src="../../../docs/assets/bench/mvc-5-light.svg" alt="AlienMVC: Feature-Parity App LOC" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../../docs/assets/bench/mvc-6-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../../docs/assets/bench/mvc-6-light.svg"><img src="../../../docs/assets/bench/mvc-6-light.svg" alt="AlienMVC: Peak Read RSS (VmHWM)" width="390"></picture>
</p>

## Workloads & Security Posture

Every arm seeds **50 `Post` rows** (every 5th title contains adversarial `<script>alert(1)</script> & "quote"` markup, plus a private `internal-note` field `secret-internal-<i>` that MUST never be rendered or serialized) and **100 `Comment` rows** (2 per post with `<b>ok</b>` markup). Every arm runs `W=4` workers behind one loopback port (`ALIEN_ACR_WORKERS=4` with 4 acceptors + 4 delta-replicated cached readers, `GOMAXPROCS=4`, 4 `SO_REUSEPORT` `worker_threads` for Bun and Node.js, or 4 asyncio worker processes sharing one listening socket and SQLite WAL database for Python). Both Raw AlienWeb and AlienMVC pass all 28/28 conformance checks, emit byte-identical M1 (`20,201 B`), M2 (`7,134 B`), M3 (`303`), and M4 (`678 B`) responses, and enforce canonical `Host`, `TRACE` `405`, safe-method (`GET`/`HEAD`/`OPTIONS`) empty-body `400`, `WWW-Authenticate: Bearer` on `401`, `_method` override (`405` on `PUT`/`PATCH`/`DELETE`, `400` on invalid values), singleton/clean/non-conflicting `X-CSRF-Token` `400`, duplicate permitted-key rejection `400`, `Max-Age=3600` sessions, and whitespace-trimmed required + byte-length validation. Two stricter error-path differences remain intentionally on Raw AlienWeb: it rejects non-`application/x-www-form-urlencoded` `POST` bodies with `415` before CSRF (`AlienMVC` leaves form `_csrf` unparsed and returns `403`), and `web-parse-form-unique` rejects duplicate unpermitted form keys with `400` (`AlienMVC` checks duplicates on permitted/control keys and ignores unpermitted keys).

- **M1: SSR Index:**
  - **Request:** `GET /` (with session cookie)
  - **Work per request:** Authenticate session cookie, mint a fresh 64-byte BREACH-masked CSRF token, query 50 posts + preload 100 comments, render auto-escaped HTML5 page with CSRF form and security headers (`nosniff`, `X-Frame-Options: DENY`, `Cache-Control: private, no-store`).
  - **Response Body Size (B/req):** `20,201 B` (Go `20,081 B` due to Go `html/template` `&#34;` vs `&quot;` / attribute formatting)
- **M2: JSON REST API:**
  - **Request:** `GET /api/v1/posts` (with Bearer JWT)
  - **Work per request:** Verify HS256 Bearer JWT (`iss`, `aud`, `sub`, `exp`; zero cookies touched), fetch 50 posts, serialize public fields only (`id`, `title`, `body`, `author-id`, `created-at`; omitting `internal-note`).
  - **Response Body Size (B/req):** `7,134 B` (Go `8,134 B` because Go `encoding/json` HTML-escapes `<`, `>`, `&` as `\u003c`, `\u003e`, `\u0026`)
- **M3: Form POST Create:**
  - **Request:** `POST /posts` (valid form)
  - **Work per request:** Authenticate session cookie, enforce canonical `Host`, `application/x-www-form-urlencoded`, 3-check `Origin` + `Sec-Fetch-Site: same-origin`, singleton/clean/non-conflicting 64-byte BREACH-masked CSRF token, `_method` override check, decode form with `u-` key normalization and duplicate-scalar rejection, permit `title`/`body` only, validate whitespace-trimmed required + byte-length bounds, commit new `Post` to DB, return `303 See Other` (`Location: /posts/<id>`).
  - **Response Body Size (B/req):** `0 B` (all 6 arms)
- **M4: Validation Error (`422`):**
  - **Request:** `POST /posts` (empty `title`, XSS in `body`)
  - **Work per request:** Execute the exact same session, preflight, media-type, Origin/Fetch-Metadata, CSRF, form decode, and validation pipeline; skip DB write; return `422 Unprocessable Entity` re-rendering the escaped HTML form with inline `.field-error` messages and escaped user input.
  - **Response Body Size (B/req):** `678 B` on both AlienMVC and Raw AlienWeb (both emit identical inline required + byte-length error paragraphs); `625 B` on Go/Bun/Node/Python
- **HTML Microbenchmark:**
  - **Request:** Pure-Alien in-process (`mvc_html_micro.aln`)
  - **Work per request:** Compare compiled-plan `defview` M1 (50 posts + 100 comments), `SafeHtmlBuilder` (100-row adversarial table), deferred `TablePage` (`html-render-table-page-safe`), and `HtmlNode` tree (`html-render-safe`), median of 5 rounds x 2,000 iterations.
  - **Response Body Size (B/req):** `19,780 B` (`defview` M1), `11,990-12,020 B` (100-row tables)

### Conformance Verification (Runs Before Any Timing)

[`mvc_loadgen.go`](mvc_loadgen.go) sends **12 HTTP requests** and executes **28 dynamically counted assertions** (`requests=12 checks=28`) on every arm before any timed sample starts and aborts the suite if any check fails:

1. `GET /` without cookie returns `200`, `text/html; charset=utf-8`, `nosniff`, `DENY`, sets `sid` cookie, renders 50 post cards and 100 comments, escapes `&lt;script&gt;alert(1)&lt;/script&gt;`, never leaks raw `<script>alert(1)` or `secret-internal-`, and emits a hidden CSRF token.
2. `GET /` with cookie returns `200` with a valid CSRF token.
3. `GET /api/v1/posts` returns `401` without `Authorization` and `401` with an invalid Bearer token; with a valid HS256 Bearer JWT returns `200` JSON array of 50 public post objects with zero `internal-note` leakage.
4. `POST /posts` returns `403` when `_csrf` is missing, `403` when `_csrf` is invalid, and `403` when `Origin` is `https://evil.example` even with a valid CSRF token.
5. `POST /posts` with empty `title` and `<script>xss422</script>` in `body` returns `422` HTML containing `.field-error` and escaped `&lt;script&gt;xss422&lt;/script&gt;`, and `GET /posts/51` still returns `404`.
6. `POST /posts` with valid `title` (`Created <script>ok</script>`), `body`, and an unauthorized `internal-note=hacked` field returns `303` with `Location: /posts/51`, and `GET /posts/51` returns `200` with escaped `&lt;script&gt;ok&lt;/script&gt;` and zero `hacked` leakage.

All 6 arms passed 28/28 checks (`verify=ok requests=12 checks=28`) and all **17,518,100** measured responses across 120 timed samples were validated inline.

## Results from This Host

Measured with `SERVER_CPUS=88,118,154,134,2,86,150,140 CLIENT_CPUS=60,132,148,146,76,144,110,162 RUNS=5 WARMUP_PER_CLIENT=64 REQS_PER_CLIENT=250 MIN_SAMPLE_MS=2000 ./bench/web/mvc/run_mvc_bench.aln` ([raw samples, min/max, IQR, and percentiles](results.json)). Median of **5 rotated rounds** (`per-metric median across runs`, so p50/p99/RSS medians may come from different rounds than the req/s median), `W=4` workers pinned to disjoint idle physical cores, `32` concurrent clients pinned to disjoint idle physical cores, `64` warmup requests/client, `>= 2,000 ms` and `>= 8,000` validated requests per sample, on a shared Linux x86-64 KVM host (`AMD EPYC-Genoa Processor`, 166 visible vCPUs; 1-minute host load average **28.60 -> 57.83** during the sweep).

### Throughput: Median and Min-Max Range (req/s, higher is better)

- ****M1: SSR Index** (50 posts + 100 comments):**
  - **Raw AlienWeb (`web`):** **45,807** (33.7k-47.7k)
  - **AlienMVC (`mvc`):** 42,197 (32.0k-45.5k)
  - **AlienMVC / Raw:** 0.92x
  - **Go 1.27.3:** 4,316 (4.0k-4.6k)
  - **Bun 1.3.11:** 26,744 (23.6k-29.9k)
  - **Node.js v24:** 11,776 (10.2k-13.2k)
  - **Python 3.9 + SQLite:** 8,461 (7.5k-9.4k)
- ****M2: JSON REST API** (`GET /api/v1/posts`):**
  - **Raw AlienWeb (`web`):** **124,492** (106.6k-137.9k)
  - **AlienMVC (`mvc`):** 117,919 (95.1k-120.2k)
  - **AlienMVC / Raw:** 0.95x
  - **Go 1.27.3:** 50,712 (43.2k-53.8k)
  - **Bun 1.3.11:** 99,050 (90.7k-112.7k)
  - **Node.js v24:** 38,703 (30.5k-39.9k)
  - **Python 3.9 + SQLite:** 20,571 (16.7k-22.5k)
- ****M3: Form POST Create** (CSRF + DB commit):**
  - **Raw AlienWeb (`web`):** **146,704** (123.8k-152.3k)
  - **AlienMVC (`mvc`):** 142,011 (136.5k-153.7k)
  - **AlienMVC / Raw:** 0.97x
  - **Go 1.27.3:** 115,429 (96.8k-125.2k)
  - **Bun 1.3.11:** 35,012 (26.3k-39.0k)
  - **Node.js v24:** 21,665 (16.8k-23.0k)
  - **Python 3.9 + SQLite:** 11,128 (9.1k-12.3k)
- ****M4: Validation Error `422`** (SSR re-render):**
  - **Raw AlienWeb (`web`):** **257,104** (245.0k-290.7k)
  - **AlienMVC (`mvc`):** 203,273 (190.4k-220.8k)
  - **AlienMVC / Raw:** 0.79x
  - **Go 1.27.3:** 78,967 (68.3k-84.6k)
  - **Bun 1.3.11:** 102,170 (100.4k-109.1k)
  - **Node.js v24:** 20,387 (20.2k-20.8k)
  - **Python 3.9 + SQLite:** 30,460 (29.8k-33.0k)

**HTTP/1.1 keep-alive verification**: **All 6 stacks recorded `0` reconnects** across all 120 timed samples (`0 / 5,790,593` Raw AlienWeb requests and `0 / 5,031,396` AlienMVC requests across M1-M4). All 5 rotated rounds ran cleanly on disjoint idle physical cores (`28.60 -> 57.83` host load) with exact `[min-max]` spreads reported transparently.

### Latency (`p50` / `p99` us, lower is better) & Peak RSS (`VmHWM`, MB across ALL workloads)

- **M1:**
  - **Raw AlienWeb (`p50` / `p99`, RSS):** **674.6** / **1,150.8** (`40.9 MB`)
  - **AlienMVC (`p50` / `p99`, RSS):** 702.6 / 1,423.5 (`49.2 MB`)
  - **Go 1.27 (`p50` / `p99`, RSS):** 5,926.7 / 27,761.1 (**`17.3 MB`**)
  - **Bun 1.3 (`p50` / `p99`, RSS):** 1,047.6 / 3,996.3 (`131.7 MB`)
  - **Node v24 (`p50` / `p99`, RSS):** 2,387.2 / 6,886.2 (`214.4 MB`)
  - **Python 3.9 (`p50` / `p99`, RSS):** 3,466.6 / 7,847.6 (`98.7 MB`*)
- **M2:**
  - **Raw AlienWeb (`p50` / `p99`, RSS):** **240.0** / **604.7** (`37.0 MB`)
  - **AlienMVC (`p50` / `p99`, RSS):** 251.3 / 725.5 (`31.1 MB`)
  - **Go 1.27 (`p50` / `p99`, RSS):** 443.3 / 2,276.6 (**`17.4 MB`**)
  - **Bun 1.3 (`p50` / `p99`, RSS):** 259.2 / 1,871.4 (`118.9 MB`)
  - **Node v24 (`p50` / `p99`, RSS):** 765.0 / 2,351.5 (`184.4 MB`)
  - **Python 3.9 (`p50` / `p99`, RSS):** 1,363.3 / 3,308.5 (`98.0 MB`*)
- **M3:**
  - **Raw AlienWeb (`p50` / `p99`, RSS):** **161.2** / 618.6 (`254.9 MB`)
  - **AlienMVC (`p50` / `p99`, RSS):** 166.6 / **595.1** (`271.0 MB`)
  - **Go 1.27 (`p50` / `p99`, RSS):** 211.3 / 1,104.0 (`139.4 MB`)
  - **Bun 1.3 (`p50` / `p99`, RSS):** 429.1 / 7,547.3 (`344.7 MB`)
  - **Node v24 (`p50` / `p99`, RSS):** 1,309.1 / 4,468.7 (`315.7 MB`)
  - **Python 3.9 (`p50` / `p99`, RSS):** 1,972.4 / 11,778.5 (**`98.3 MB`**\*)
- **M4:**
  - **Raw AlienWeb (`p50` / `p99`, RSS):** **104.6** / **408.1** (**`13.8 MB`**)
  - **AlienMVC (`p50` / `p99`, RSS):** 143.8 / 428.4 (`25.9 MB`)
  - **Go 1.27 (`p50` / `p99`, RSS):** 297.0 / 1,656.4 (`17.8 MB`)
  - **Bun 1.3 (`p50` / `p99`, RSS):** 216.0 / 2,187.2 (`137.9 MB`)
  - **Node v24 (`p50` / `p99`, RSS):** 1,479.8 / 3,701.7 (`175.8 MB`)
  - **Python 3.9 (`p50` / `p99`, RSS):** 1,106.0 / 1,814.4 (`98.4 MB`*)

`*` Python runs 4 pre-forked processes; summed `VmHWM` across the process group is an upper bound on unique memory due to shared copy-on-write pages. Raw AlienWeb, AlienMVC, Go, Bun, and Node.js run as a single OS process each, where `VmHWM` is exact. Across all read and validation workloads (M1, M2, M4), **Raw AlienWeb** stays at **`13.8-40.9 MB`** and **AlienMVC** stays at **`25.9-49.2 MB`** peak RSS (**2.68x-10.03x below Bun**, **4.35x-12.79x below Node.js**, and **2.00x-7.16x below Python**) while taking **#1 and #2 lowest `p50` and `p99` latency across all 4 workloads**. **Trailing RSS rows (Active WIP, optimization in progress):** Go currently leads M1/M2 read RSS (`17.3-17.4 MB`; Raw AlienWeb leads M4 RSS at `13.8 MB`), and on M3 (`247,718-322,178` committed rows/sample on Raw AlienWeb and `273,021-308,991` on AlienMVC; `254.9 / 271.0 MB` median `VmHWM`, with single-sample peaks up to `438.8 MB` Raw and `456.1 MB` AlienMVC in `results.json`) Python (`98.3 MB`*) and Go (`139.4 MB`) currently hold lower write RSS. Reducing replicated reader heap footprint and write-burst RSS remains Active WIP rather than a proven language-design ceiling.

### Matched Feature-Parity App LOC & Cold Compile Time

- ****Bench: `mvc_alien.aln`** (full AlienMVC M1-M4 + 50/100 seeder):**
  - **App LOC (`wc -l`):** **211**
  - **Ratio vs. `mvc_alien.aln`:** **1.0x (base)**
  - **Cold Compile (`results.json`):** 122,601 ms (`--acr -O2`)
- ****Bench: `mvc_python.py`** (asyncio + SQLite WAL):**
  - **App LOC (`wc -l`):** 393
  - **Ratio vs. `mvc_alien.aln`:** 1.9x larger
  - **Cold Compile (`results.json`):** n/a (interpreted)
- **Bench: `mvc_bun.mjs` + `mvc_js_core.mjs`:**
  - **App LOC (`wc -l`):** 396
  - **Ratio vs. `mvc_alien.aln`:** 1.9x larger
  - **Cold Compile (`results.json`):** n/a (JIT)
- **Bench: `mvc_node.mjs` + `mvc_js_core.mjs`:**
  - **App LOC (`wc -l`):** 396
  - **Ratio vs. `mvc_alien.aln`:** 1.9x larger
  - **Cold Compile (`results.json`):** n/a (JIT)
- ****Bench: `mvc_raw_alienweb.aln`** (idiomatic Raw `web` + `db`):**
  - **App LOC (`wc -l`):** 437
  - **Ratio vs. `mvc_alien.aln`:** **2.1x larger**
  - **Cold Compile (`results.json`):** 33,143 ms (`--acr -O2`)
- ****Bench: `mvc_go.go`** (Go `net/http` + `html/template`):**
  - **App LOC (`wc -l`):** 509
  - **Ratio vs. `mvc_alien.aln`:** **2.4x larger**
  - **Cold Compile (`results.json`):** 491 ms (`go build`)
- ***Reference example: `examples/mvc/alienmvc_board.aln`* (board + CSRF/JWT/migrations/SSE + self-test):**
  - **App LOC (`wc -l`):** 195
  - **Ratio vs. `mvc_alien.aln`:** *(different feature subset than `alienweb_fullstack.aln` 1,036 LOC, which adds binary RPC/WebSocket/Wasm hosting)*
  - **Cold Compile (`results.json`):** 116,031 ms (`--acr -O2`)

### `SafeHtmlBuilder` Microbenchmark (`mvc_html_micro.aln`)

Single-core (pinned to `SERVER_CPUS`), median (and min-max) of 5 rounds x 2,000 iterations (`--acr --strict-types -O2`):

- ****`deferred TablePage`** (`html-render-table-page-safe`, 100 rows):**
  - **Output Size:** 12,020 B
  - **Median Latency (min-max):** **14.3 us/page** (14.1-14.5)
  - **Median Throughput:** **69,847 pages/s**
  - **Relative to Deferred `TablePage`:** 1.00x
- ****`defview` M1 Board** (`html-dx-render-flat` + SIMD `bytes-find-html-special`, 50 posts + 100 comments):**
  - **Output Size:** 19,780 B
  - **Median Latency (min-max):** **32.8 us/page** (32.6-33.1)
  - **Median Throughput:** **30,523 pages/s**
  - **Relative to Deferred `TablePage`:** --
- ****`HtmlNode` tree** (`html-render-safe`, 100 rows):**
  - **Output Size:** 11,990 B
  - **Median Latency (min-max):** 50.1 us/page (50.0-50.5)
  - **Median Throughput:** 19,971 pages/s
  - **Relative to Deferred `TablePage`:** 0.29x
- ****`SafeHtmlBuilder`** (imperative 100-row adversarial table, fused pending-seal + direct attr formatting):**
  - **Output Size:** 12,005 B
  - **Median Latency (min-max):** 66.8 us/page (66.4-67.9)
  - **Median Throughput:** 14,970 pages/s
  - **Relative to Deferred `TablePage`:** 0.21x

## Analysis: Shared Base-Layer Optimizations & Honest MVC Abstraction Tax

All general-purpose, security-preserving optimizations live in the shared lower layers (`lib/db/`, `lib/json.aln`, `lib/web/`) with `lib/mvc/` delegating downward, so **Raw AlienWeb ranks #1 on every workload** and **AlienMVC stays at 92-97% of Raw AlienWeb on M1-M3** for **2.1x fewer LOC**:

1. **Zero-copy HTTP/1.1, SWAR headers, compact AEAD sessions & SWAR CSRF/forms (`web.{types,mw,server}`, `mvc.{params,session,controller,app}`)**: exact-byte keep-alive request reuse (`<= 512 B` bodyless `GET`/`HEAD` including `Cookie`/`Authorization` headers), pre-built `static-security-headers` hitting `HdrCache` by pointer identity, `30-81 B` (`39 B` typical for anonymous sessions) `SessionPayload` codecs (`cookie-seal-session` / `cookie-open-session`), single-pass `req-cookie-get-unique` / `req-header-unique` / `req-form-content-type-p` + `req-origin-same-p`, 5-op SWAR `push-xor32!` `csrf-verify-mac` / `csrf-verify-token` + single-HMAC `csrf-remask`, and bounded 7-byte SWAR `web-parse-form` / `web-parse-form-unique`.
2. **Pooled-node `db.rowpack`, exact-`tx-id` `ReadCache`, `defrowpack`, streaming `json` & replicated MVCC pools (`db.{rowpack,store,btree}`, `json`, `web.data`, `mvc.{schema,model,repo_fast}`)**:
   - Shared across both pools: whole-row / whole-group chunks (`<= 3,840 B` whenever individual rows/groups fit) stay inside ACR's 4 KiB pooled message nodes (avoiding steady-state `mmap`/`munmap` TLB shootdowns), `ReadCache` serves pre-chunked replies keyed by exact MVCC `DbSnap` `tx-id`, `db-snap-preload-fk` preloads dense FKs in one B-tree range scan, `defrowpack` compiles single-pass offset-checked struct decoders + `validate-<Name>-schema` + non-throwing 64 MiB-checked streaming JSON (`json/strbuf-push-json-field-{i64,slice-open,bool}!`), and writes serialize with FIFO group commit and bulk right-spine `ord-append-mono-rev`.
   - **`web.data/DataPool` (used by Raw AlienWeb):** adds an O(1) double-buffered delta log that rotates when the next commit would exceed `8,192` commits or `16,384` ops in the current half (retaining up to `16,384` commits / `32,768` ops across both halves), proactively pushing rotated `PRDeltaRange` batches to recently active behind Readers (falling back to full snapshot only on replay failure or if a Reader falls outside the retained window), confirmed-invalidation retries on bounded mailboxes, packing-time shared chunk/byte budgets (`<= 16,384` chunks / `<= 64 MiB`), and receiver-driven `PRStreamAck` backpressure streaming.
   - **`mvc.model/MvcRepo` (used by AlienMVC):** uses adaptive `behind-mask` burst coalescing with full-snapshot resync on behind readers plus `AmortizedLease` read pinning and multi-tier durability (`DurableMemory`, `DurableWalBuffered`, `DurableTier2Sync`).
3. **Compile-time `web.view` (`defhtml` / `defhtml-plan` / `defhtml-layout-plan`), fused `SafeHtmlBuilder` & SIMD `bytes-find-html-special` (`web.{html,html_escape,view}`, `mvc.{view,form}`)**: adjacent static HTML fuses at macro-expansion time into identity-verified pre-compiled `DxPlan`s streamed through SIMD `bytes-find-html-special` into one `!strbuf`, while imperative `SafeHtmlBuilder` fuses pending `>` seals and skips `HtmlAttr` boxing.

**Standings across all 6 stacks (same-sweep medians):**

- **M1 (`GET /` SSR index)**: **Raw AlienWeb #1/6** at **45,807 req/s** (`33.7k-47.7k`, `1,151 us` `p99`, `40.9 MB` RSS) and **AlienMVC #2/6** at **42,197 req/s** (`32.0k-45.5k`, `1,423 us` `p99`, `49.2 MB` RSS; **92.1%** of Raw AlienWeb), beating **Bun** (**1.71x / 1.58x**), **Node.js** (**3.89x / 3.58x**), **Python** (**5.41x / 4.99x**), and **Go** (**10.61x / 9.78x**).
- **M2 (`GET /api/v1/posts` Bearer JSON)**: **Raw AlienWeb #1/6** at **124,492 req/s** (`106.6k-137.9k`, `605 us` `p99`, `37.0 MB` RSS) and **AlienMVC #2/6** at **117,919 req/s** (`95.1k-120.2k`, `726 us` `p99`, `31.1 MB` RSS; **94.7%** of Raw AlienWeb), beating **Bun** (**1.26x / 1.19x**), **Go** (**2.45x / 2.33x**), **Node.js** (**3.22x / 3.05x**), and **Python** (**6.05x / 5.73x**).
- **M3 (`POST /posts` DB commit)**: **Raw AlienWeb #1/6** at **146,704 req/s** (`123.8k-152.3k`, `619 us` `p99`, `254.9 MB` RSS) and **AlienMVC #2/6** at **142,011 req/s** (`136.5k-153.7k`, `595 us` `p99`, `271.0 MB` RSS; **96.8%** of Raw AlienWeb), beating **Go** (**1.27x / 1.23x** with full MVCC transactions vs Go's single `RWMutex` slice), **Bun** (**4.19x / 4.06x**), **Node.js** (**6.77x / 6.55x**), and **Python** (**13.18x / 12.76x**).
- **M4 (`422` SSR re-render)**: **Raw AlienWeb #1/6** at **257,104 req/s** (`245.0k-290.7k`, `104.6 us` `p50`, `408 us` `p99`, **`13.8 MB`** RSS, `678 B`) and **AlienMVC #2/6** at **203,273 req/s** (`190.4k-220.8k`, `143.8 us` `p50`, `428 us` `p99`, `25.9 MB` RSS, `678 B`; **79.1%** of Raw AlienWeb), beating **Bun** (**2.52x / 1.99x**), **Go** (**3.26x / 2.57x**), **Python** (**8.44x / 6.67x**), and **Node.js** (**12.61x / 9.97x**).

Why AlienMVC sits `3-8%` below Raw AlienWeb on M1-M3 (and `21%` on M4): AlienMVC executes extra full-framework features on every request, including per-request CSPRNG CSP nonces, `DrainCoord` graceful-drain admission, `AmortizedLease` read pinning, multi-step `RawParams`/`PermittedParams`/`Changeset` pipelines, and two separate `MvcRepo` read calls on M1 (`post-paginate-after` + `post-preload-comments`) versus Raw AlienWeb's single-roundtrip `data-pool-pk-scan-with-fk-chunks`, boot-compiled `DxPlan`s, and static security headers.

### Method & Caveats

- **Per-arm storage & crypto differences (not identical internals)**:
  - **Raw AlienWeb & AlienMVC**: full MVCC transactions (`db.store` + `db.rowpack`, persistent HAMT + ordered B-tree secondary indexes) in memory, ChaCha20-Poly1305 AEAD cookies, 64-byte BREACH-masked HMAC-SHA256 CSRF, HS256 JWT.
  - **Go**: `sync.RWMutex` over in-memory slices/maps, AES-256-GCM AEAD cookies, 64-byte BREACH-masked HMAC-SHA256 CSRF, HS256 JWT.
  - **Bun & Node.js**: 4 `SO_REUSEPORT` `worker_threads` with a main-thread write coordinator over JS arrays/maps, AES-256-GCM AEAD cookies, 64-byte BREACH-masked HMAC-SHA256 CSRF, HS256 JWT.
  - **Python**: SQLite 3 WAL on `tmpfs` (`PRAGMA synchronous=OFF`), stdlib SHA-256-CTR + HMAC-SHA256 authenticated cookies (stdlib-only, no third-party AEAD package), 64-byte BREACH-masked HMAC-SHA256 CSRF, HS256 JWT.
  - Compare whole configured stdlib-only stacks, not languages in isolation.
- **Host load & aggregation**: although server (`88,118,154,134,2,86,150,140`) and client (`60,132,148,146,76,144,110,162`) were pinned to disjoint idle physical cores on a 166-vCPU host, shared background host load (`28.60 -> 57.83`) still causes round-to-round spread, so every section and chart reports the exact `[min-max]` range alongside the median across all 5 runs. Medians are computed per metric across the 5 runs (`meta.median_aggregation = "per-metric median across runs"`).

## Reproduce & Regenerate SVG

Run from the repository root with `build/alien`, `build/alien-run`, `go`, `node` (resolved natively via `process.execPath`), `bun`, and `/usr/bin/python3` available (override tool paths with `GO_BIN`, `NODE_BIN`, `BUN_BIN`, `PYTHON_BIN`; `taskset` is only required when `SERVER_CPUS` or `CLIENT_CPUS` is set):

```sh
PATH="$PWD/build:$PATH" TMPDIR=/dev/shm PYTHON_BIN=/usr/bin/python3 \
  SERVER_CPUS=88,118,154,134,2,86,150,140 CLIENT_CPUS=60,132,148,146,76,144,110,162 RUNS=5 \
  ./bench/web/mvc/run_mvc_bench.aln

# Regenerate and verify the desktop overview SVG directly from results.json (zero hand-typed numbers):
PATH="$PWD/build:$PATH" ./bench/web/mvc/render_svg.aln
PATH="$PWD/build:$PATH" ./bench/web/mvc/render_svg.aln --check
```

Pass `-- <path>` to `run_mvc_bench.aln` to avoid overwriting `bench/web/mvc/results.json` (`alien-run` forwards only the arguments after `--` to the script).
