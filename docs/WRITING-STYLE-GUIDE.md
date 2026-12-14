<p>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/alien-lang-banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="assets/alien-lang-banner-light.svg">
    <img src="assets/alien-lang-banner-light.svg" alt="Alien Documentation Writing Style Guide" width="440">
  </picture>
</p>

# Alien Documentation & Writing Style Guide

This is the living style guide for `README.md`, user guides (`docs/*.md`), benchmark visuals (`docs/assets/**`), and public documentation across the Alien repository.
Every documentation agent must follow these rules and **update this guide whenever new writing, layout, or visual preferences are established**.

## 1. Mission, Voice & Positioning

- **Lead with the mission:** Unlock extreme performance and efficiency across the entire software stack while improving correctness and trust.
- **Agent-first authoring, human-friendly review:**
  - Frame Alien as enabling AI agents to write succinct, fast-compiling code without sacrificing readability for human reviewers (even improving it, because reviewers can view code in familiar rendered syntax such as TypeScript, Python, SQL, Swift, Kotlin, or Rust).
  - Never say *"so humans never have to read Lisp"* or treat readability as an apology for S-expressions.
- **Use respectful, practical positioning:**
  - Write **"Alternative to"** (never **"Replaces"**) in stack summaries and pillar comparisons.
  - Frame adoption for teams starting small and scaling up (e.g., *"Built for anything from mobile apps to web-scale services"*), avoiding niche enterprise jargon in top-level introductions.
  - Drop generic "experimental" or legacy `exp` branding everywhere; state actual maturity honestly instead.
- **State capability and audit scope directly (no early-stage hedging):**
  - Describe **AlienOS** and **AlienBrowser** directly by their actual architecture, verified performance, and proof counts rather than calling them "early-stage" or "aiming to become".
  - Always pair built-in **Cryptography** claims with the factual disclosure that it is not externally audited or FIPS 140-3 validated, with a link to [`CRYPTO-AUDIT-SCOPE.md`](CRYPTO-AUDIT-SCOPE.md).
- **Explain formal verification in plain English:**
  - Never assume readers know Lean or what `0 sorry` means.
  - Explain verification as effortless, machine-checked prevention of broad classes of bugs across every possible input, linking directly to [real bugs caught in this repo](verification-and-security.md#empirical-proof-real-bugs-caught-by-verification).
  - Whenever citing Lean theorem counts, distinguish **public (non-private)** from **total (including private helpers)** and keep exact counts synced with [`verification-and-security.md`](verification-and-security.md).

## 2. Timelessness & Big-Picture Developer Metrics

- **Keep `README.md` AND all User Guides strictly timeless:**
  - Never include Wave/Phase/Cycle/Round numbers, commit hashes, or time-bound sprint dates/updates in prose or headings across `README.md` or any user guide (the 22 core & pillar user guides: `docs/*-GUIDE.md`, `docs/TOUCH.md`, `docs/ACR.md`, `docs/MULTI-TARGET.md`, `docs/language-{intro,guide}.md`, `docs/api-reference.md`, `docs/cli-and-tooling.md`, `docs/concurrency-guide.md`, `docs/benchmarks.md`, `docs/verification-and-security.md`, and `docs/ALIEN-OS-{API,BOOT,FORMAL,SMP-NET}.md`; `docs/CRYPTOGRAPHY.md` follows the same timelessness guideline once cleaned by its owning crypto workstream).
  - Write strictly in the present tense describing only the latest current state, folding verified results directly into timeless headlines. Prose `Wave`/`Phase`/`Cycle` sprint labels are enforced mechanically by `[README-TIMELESS]` on `README.md` and `[GUIDE-TIMELESS]` across the 22 core & pillar user guides via `./tools/scripts/sync-doc-links.aln --check` (`docs/CRYPTOGRAPHY.md` joins `[GUIDE-TIMELESS]` once cleaned by the crypto workstream).
  - Design and campaign docs (`docs/*-DESIGN.md`, `docs/WAVE-*.md`, `docs/REFACTORING-PLAN.md`) may still document design history and wave schedules.
- **Focus `README.md` on big-picture, end-to-end workloads developers care about:**
  - Lead with whole-model LLM training and inference (single-GPU and multi-GPU Llama-3, FSDP/GPT pre-training, CPU LLM serving), real HTTP/1.1 and full-stack MVC throughput, durable TPCB and multi-shard cluster TPS, full 22-query TPC-H and 10B-row GPU analytics, 1,000-domain KVM boot, 720p full-page browser rendering, and 120 Hz real-app gesture/edit latency.
  - Keep low-level micro-benchmarks (graph compilation latency, small GEMM/RMSNorm ops, synthetic ping-pong hops, nanosecond forks, Parquet footer reads, internal opcode names, internal `.aln` filenames) in deep subsystem guides and [`benchmarks.md`](benchmarks.md), not `README.md`.
- **Use concrete comparisons, not win-rate ratios:**
  - Write specific speed, throughput, latency, memory, or size comparisons (*"**6x faster**"*, *"**15x smaller native binary**"*, *"**5.8x lower RAM**"*) instead of win-rate ratios (*"wins 6/7"*).
  - **Always contextualize numbers relative to the most relevant competition (Mandatory Rule):** Never publish a bare throughput, latency, memory, or binary-size figure without pairing it with the closest competing baseline (or, when no direct rival exists, a concrete hardware/frame budget). For example, write **4,629 MB/s** AES-128-GCM (**1.09x** OpenSSL `4,234 MB/s`, **2.21x** Go `2,097 MB/s`) rather than bare `4,629 MB/s AES-128-GCM`, and **0.21 ms** 10K scroll (**40x** under the **8.33 ms** 120 Hz budget) rather than bare `0.21 ms`. Always **bold** the headline metric and speedup consistently.
- **Keep comparisons honest and apples-to-apples:**
  - **Native binary size:** Compare standalone native executables against native executables (C, Go, Rust); never plot VM bytecode (such as Erlang `.beam`) as a bar on a native binary chart. List VM-hosted runtimes separately below a divider.
  - **Extreme scale gaps:** When one baseline is orders of magnitude slower than the rest, describe it verbally rather than distorting a linear chart.
  - **Macro caching:** Keep a crisp 1-line note explaining that compile times are measured post-expansion (cached by content hash so benchmarks never reward bloated hand-unrolled code) and that comparison baselines do not define custom macros.
  - **Disclose trailing rows honestly (Active WIP vs. proven ceilings):** Never hide benchmark rows where Alien currently trails a baseline, and never frame active in-progress gaps as permanent "Honest tradeoffs" or ceilings. Tag any trailing row that a workstream is still actively closing as **`Active WIP (optimization in progress)`**, reserving permanent tradeoff or ceiling phrasing strictly for disassembly- or counter-proven language-design or hardware/OS ceilings (for example, whole-file mmap without WAL, or hardware AES-NI vs. pure bitsliced crypto).
  - **Freshness:** Re-run the owning benchmark suite in a quiet window and update `bench/**/results*.json`, SVGs, `README.md`, and `docs/benchmarks.md` whenever performance wins land (`AGENTS.md` Rule 13).

## 3. Formatting, Scannability & Mobile-First Markdown

- **Never combine multiple results in one sentence (strict 1 result per line):**
  - Whenever a sentence contains 2 or more distinct benchmark results, speedups, binary/memory footprints, or verification/test counts (even within the same category, such as BF16 vs FP32 vs W8A16 vs W4A16, iOS vs Android, or proofs vs fuzz trials), break each result onto its own bullet or sub-bullet (one result per line; target `<= 150` visible characters per bullet line).
  - Applies equally to hand-written bullets AND auto-generated `<!-- BENCH:HIGHLIGHTS_* -->` blocks.
  - *Avoid:* `474.6k req/s JSON API (2.21x Go, 3.66x Node), 574.8k RPC/s (4.1% faster than C, 1.17x Go), and 110.4k pages/s escaped SSR (1.23x C, 18.0x Go).`
  - *Avoid:* `0.18 ms iOS / 0.30 ms Android touch-to-frame (45x / 28x under 8.33 ms).`
  - *Prefer:*
    - `**474.6k req/s** JSON API (**2.21x** Go, **3.66x** Node)`
    - `**574.8k RPC/s** typed binary RPC (**4.1%** faster than C, **1.17x** Go)`
    - `**110.4k pages/s** escaped SSR (**1.23x** C, **18.0x** Go)`
- **No Run-On Paragraphs or Dense Multi-Number Sentences (All Guides):**
  - Break multi-fact paragraphs (`> ~350` visible characters) into short, scannable sentences or a bold parent bullet with crisp sub-bullets.
  - Break sentences packing `>= 4` distinct numbers or metrics into 1-result-per-line sub-bullets so readers can scan every claim at a glance on both mobile and desktop.
- **Keep unrelated topics in separate bullets:** Never combine orthogonal claims (such as HTTP/1.1 throughput and static binary size, or a Wasm footprint and a Lean theorem count) into one bullet.
- **No-Table Policy (Zero Tables Repo-Wide):**
  - GitHub strips custom CSS, so Markdown pipe tables (`|---|`) and HTML data `<table>` tags force horizontal scrolling on phones and break scannability.
  - **Ban Markdown pipe tables and HTML data `<table>` tags across ALL documentation in the repo** (`README.md`, `docs/`, `bench/`, `lib/`, `examples/`, `tests/`, and `AGENTS.md`), including inside `<details>` blocks (enforced mechanically by `[README-TABLE]` on `README.md` and `[NO-TABLE]` across every other `.md` doc via `./tools/scripts/sync-doc-links.aln --check`).
  - **One narrow layout exception:** `README.md`'s single 2-column icon overview table inside `<!-- README-ICON-TABLE:START/END -->` (strictly `<= 2` `<td>` cells per row, `0` `<th>`, `0` `colspan`/`rowspan`, fixed `64px` icon column so it fits iPhone `358px` with zero horizontal scroll). All Markdown pipe tables and wider HTML tables remain forbidden everywhere.
  - **Always use crisp nested bullet lists instead of tables:**
    - 2-column key/value mappings: `- **Key:** Value`
    - 3+ column comparisons or matrices: `- **Item:**` with `  - **Col:** val` sub-bullets (wrap dense numeric breakdowns inside `<details>` directly beneath responsive `width="390"` Light/Dark SVG charts).
- **Blank line after closing HTML block tags (`</p>`, `</details>`, `</table>`, `</div>`):** Always leave a blank line after any closing HTML block tag before starting a Markdown bullet list or heading; otherwise CommonMark keeps parsing the following list inside the HTML block and collapses it into one unformatted line on GitHub.
- **Avoid prose em dashes (`U+2014`):** Use periods, commas, colons, parentheses, or shorter sentences in prose, headings, bullets, chart titles, and docblocks. Never emit `U+2014` anywhere in docs or SVGs (use `n/a` or `--` for empty/missing values).
- **Add deep links everywhere:** Link every concrete capability, target list, proof inventory, caught-bug list, and benchmark claim directly to the exact owning file or `#anchor`.

## 4. Canonical `README.md` & Guide Structure

### Top of `README.md`

1. **Flush-left hero lockup + concise intro:** Left-aligned `<p>` hero lockup (aligned flush with body text, zero extra left SVG gutter) followed by the mission statement and agent-first / human-reviewer familiar-syntax framing.
2. **The 9 Pillars at a Glance:**
   - Live WebAssembly demos and capture GIFs are linked directly from each pillar row (never as a separate standalone demo block above the table), and every live demo link MUST point directly to its compiled WebAssembly page (`https://alienlang.github.io/alien/<demo>/`), never to a `README.md` file.
   - Render a compact 2-column HTML icon table inside `<!-- README-ICON-TABLE:START/END -->` (`<= 2` `<td>` cells per row, `0` `<th>`, `0` `colspan`/`rowspan`):
     - **Left column (`width="64"`):** clickable `48x48` Light/Dark `<picture>` icon linking directly to `#N-...`.
     - **Right column:** pillar title + concise guide link(s) + direct link(s) to any live WebAssembly demo or showcase GIF that pillar has, 1-line "what it is" description, and 1-line highlight with 3 top big-picture benchmarks plus formal proof count.

### Uniform 9-Section Pattern (`## 1` through `## 9`)

Every pillar section in `README.md` follows the exact same order with **zero repeated speed bullet blocks**:

1. **Full Light/Dark horizontal banner (`width="440"`) + Section Heading (`## N. ...`).**
2. **Intro paragraph:** 1–2 crisp sentences explaining what the pillar is and its mission.
3. **Single concise bullet group:** What it does paired with its headline big-picture numbers (broken onto clean sub-bullets; no second speed list later in the section).
   - In **§6 AlienDB**, place **Built for anything from mobile apps to web-scale services** as the final bullet right above the charts.
4. **Visual showcase immediately following the bullets:**
   - A uniform **2x2 Light/Dark SVG benchmark grid** (`<p align="center">` with 4 `width="390"` cards):
     - **§1 Language:** 1 representative chart each for compile time, runtime, concurrency (HTTP/1.1), and built-in crypto.
     - **§2 Alien-ML:** 4 whole-model GPU inference and multi-GPU training charts.
   - Or for interactive pillars (**§3 Mobile / AlienTouch**, **§4 Games / AlienGames**, **§8 Operating System / AlienOS Desktop**, **§9 Browser / AlienBrowser**, and any future interactive UI/Wasm project), a live-captured showcase GIF (`docs/assets/<project>-showcase.gif` or `docs/assets/touch-iteration-combined.gif`) rendered by a pure-Alien generator with `--check` (and a crisp horizontal divider between stacked multi-device captures).
   - Optional collapsible `<details>` breakdown sits directly under the visual grid.
5. **`**Start here:**` + Code samples:**
   - Show the **Alien** sample first, then complete, idiomatic **rendered target language** output (TypeScript, complete PostgreSQL SQL including functions, Python, Swift & Kotlin, PyTorch, SQL export, Rust).
   - Keep code samples compact and readable: use flat monadic macros (`os-let`, `os-try`, `let-result`) to eliminate deeply nested indentation, and avoid shattering numeric/scalar argument lists across a dozen single-token lines.
   - Every inline `.aln` snippet must compile cleanly or come verbatim from a tested example.
6. **`**Deep links:**`**

### Pillar User Guides (`docs/*.md`)

- Open every pillar user guide with its matching Light/Dark horizontal design banner (`width="440"`).
- Embed the pillar's live-captured showcase GIF near the top of every interactive Pillar User Guide (matching the `README.md` capture and generated by the same pure-Alien `render_showcase_gif.aln --check` script).
- Put architecture stacks, layer breakdowns, and text scorecards in the owning design or user guide as selectable, responsive HTML/Markdown (`<blockquote>` / `<details>` cards + nested bullets), never baked into SVGs or placed in `README.md`.

## 5. Visual Assets, Banners & SVG Chart Grids

- **No stacked text-box, architecture, or scorecard SVGs:** Reserve SVGs strictly for **banners/lockups/icons** and **numeric data charts**. Never bake architecture stacks, layer boxes, or text scorecards into SVG images; render all architecture stacks, layer boxes, and scorecards across every guide as selectable, responsive HTML/Markdown (`<blockquote>` / `<details>` cards + nested bullets) so readers can select, copy, search, and read them cleanly at native font size on both mobile and desktop.
- **Banner wordmark spacing:** Put spaces between distinct English words (`ALIEN BROWSER`, `ALIEN GAMES`, `ALIEN TOUCH`, `ALIEN WEB`, `ALIEN LANGUAGE`), and keep compound product names compact (`ALIENDB`, `ALIENDW`, `ALIENOS`, `ALIEN-ML`).
- **Uniform style & exact equal heights inside every SVG grid:**
  - Every card in a 2-up or 2x2 grid MUST share the exact same visual system (`viewBox="0 0 386 H"`, `width="390"`, `rx="10"`, `16.5px` title at `y="29.0"`, `13.5px` subtitle/badge using middle-dot `·` rather than `|`, `14.5px` row labels, `11.0px rx="4"` bars or uniform paired bars, and matching Light/Dark `<picture>` palettes).
  - Equalize card heights across every sibling grid (`0.0px` height and outer-border variance, with bottom badges aligned flush along the bottom edge).
- **Mobile readability (iPhone 13 rendered-pixel floor):**
  - On a `390px` phone (`358px` GitHub content width), verify `effective_px = font_size * min(1, 358 / viewBox_width)` meets **`>= 12.0px`** for badges/notes, **`>= 13.0px`** for row labels/body, and **`>= 15.0px`** for headings.
  - Wrap long subtitles/badges onto 2 lines rather than shrinking fonts, and verify zero text overlap or clipping under wider fallback fonts (`DejaVu Sans`, `Liberation Sans`).
- **Bar proportionality & truthful dynamic badges:**
  - Linear bar widths must match plotted values exactly (`0.00px` error); never clamp tiny bars to an artificial visual floor that distorts ratios.
  - Compute chart badges dynamically from live benchmark JSON (handling ties, losses, and missing fields honestly; never hardcode `#1` or win claims).
- **Interactive Project Showcase GIFs (`docs/assets/<project>-showcase.gif`):**
  - Every interactive project or live Wasm/UI demo (**AlienTouch/AlienPic**, **AlienGames**, **AlienOS Desktop**, **AlienBrowser**, or any new live UI/Wasm showcase) MUST maintain a real live-captured GIF under `docs/assets/`, built by a reproducible pure-Alien generator (`render_showcase_gif.aln` using `lib/gif_encode` + `lib/png`) with a fail-closed `--check` gate verifying GIF89a magic, dimensions, frame count, and size cap.
  - Standard single-panel capture spec: **`640x400`** (or clean `640x360`-`800x500` UI aspect ratio), infinite loop, **`<= 1.5 MiB`** (`1,572,864 B` default cap), visually inspected via extracted keyframes for crisp text, real interactive state transitions, and zero UI overlap or clipping.
  - Embed every showcase GIF in BOTH `README.md` (linked from its `<!-- README-ICON-TABLE -->` row AND embedded in its pillar section with a 1-line italicized caption) AND the owning Pillar User Guide (`docs/*-GUIDE.md` / `docs/TOUCH.md`).
- **Stacked GIF line break:** Keep a visible horizontal line break (`--gap 28`) between stacked iOS and Android captures in `docs/assets/touch-iteration-combined.gif`.

## 6. Hygiene, Verification & Living Maintenance

- **Public open-source boundary:** Never write employer-internal hostnames, local `/home/<user>/` or `/Users/<user>/` paths, internal URLs, internal model codenames, or internal agent/automation names in any tracked doc, script, SVG, or `AGENTS.md`.
- **Required doc checks before every push:**
  - `./tools/scripts/sync-doc-links.aln --check` (verifies all local links, `#anchors`, `#L<line>` source deep links, `[README-TABLE]`, `[NO-TABLE]`, `[README-TIMELESS]`, `[GUIDE-TIMELESS]`, `[BENCH-MARKER]`, and `[STALE-PATH]`).
  - `./tools/scripts/update-bench-docs.aln --check` (verifies all generated SVGs and `<!-- BENCH:*:START/END -->` blocks stay in sync).
  - `docs/README.md` indexes every non-rendered `docs/*.md` file.
- **Keep this guide current:** Whenever the project maintainer asks for a new documentation, tone, formatting, structure, or visual-style rule, update `docs/WRITING-STYLE-GUIDE.md` alongside the requested edit so future documentation work follows it automatically.
