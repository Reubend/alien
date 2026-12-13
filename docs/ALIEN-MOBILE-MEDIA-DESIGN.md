# Alien Mobile Media Design: Memory-Safe Codecs and Camera Pipelines

Status: **Approved, v1.** Three independent adversarial reviewers approved this design in the same review round, each with zero critical, high, or medium findings, after 28 rounds; that round's low-severity wording fixes are applied. Implementation proceeds in the waves of Section 10.

These items need their own reviewed addendum before the wave that implements them starts:

- PNG Phase P2 and the deflate work (Sections 4.3 and 6.4): W4.
- The W5 addendum (Sections 4.6, 5, and 7.2): the filter formulas and presets, the public `media_yuv` conversion entry points and their output admission, the per-format admission bounds, and the pipeline working-memory and work formulas.
- The H4 Wasm hook and its ABI (Section 5): W6.
- VP8L decode (Section 4.4): W7.
- VP8 lossy, the WebP container, `ALPH`, and animation (Section 4.5): W8.
- The VP8L and PNG encoders (Sections 4.5 and 6.4): W9.

## 0. Scope and Ownership

- **Owned modules:** `lib/png*.aln`, `lib/webp*.aln`, `lib/image*.aln`, and new `lib/media_*.aln` files.
  - `lib/gif_quant.aln` is assigned to this workstream for maintenance only; this design plans no change to it.
- **Owned tests and benchmarks:** new `tests/media/`, new `tests/data/media/` (the golden set of Section 9.5), new `bench/media/`, new `bench/verify/media/`, and regression cases appended to the existing family suites of the owned modules: [`tests/png_test.aln`](../tests/png_test.aln), [`tests/image_test.aln`](../tests/image_test.aln), [`tests/image_scale_test.aln`](../tests/image_scale_test.aln), [`tests/gif_webp_test.aln`](../tests/gif_webp_test.aln), and [`tests/gif_webp_hostile_test.aln`](../tests/gif_webp_hostile_test.aln).
- **Downstream consumers kept stable:** `jpeg`, `jpeg_color`, `jpeg_scan`, `gif`, `gif_encode`, `bmp`, `qr_render`, `raster`, `raytrace`, `vision`, `vision_conv`, `vision_core`, and `browser/decode` import `image`, `image_ops`, or `png`. Public signatures and output bytes of existing `image` and `png` functions do not change; new behavior arrives as new functions. Every wave runs these consumers' suites (Section 9.4).
- **Not edited by this workstream:** the compiler and runtime (`src/`), AlienTouch (`lib/touch/`, `ext/touch/`), AlienBrowser (`lib/browser/`), the playground sources, every cryptography file, and [`lib/deflate.aln`](../lib/deflate.aln) (Section 6.4 defines the hand-off).
- **Shared files that get small appended edits**, each announced on the coordination channel before it lands and listed again in the wave that needs it (Section 10):
  - `Makefile`: append `MediaProofs.lean` to `VERIFY_DOMAIN_FILES`, name both media Lean files (`bench/verify/media/MediaExtracted.lean` and `bench/verify/media/MediaProofs.lean`) in a `MEDIA_LEAN_FILES` list that `verify-domains` checks for existence (which also satisfies the Lean-wiring scan of `check-test-hygiene.aln`), and add `test-media` and `bench-media` targets.
  - [`tests/run_pkg_test.aln`](../tests/run_pkg_test.aln): one `media` section that runs the media runner, in both dispatch lists.
  - [`tools/xa_run_tests_lib.aln`](../tools/xa_run_tests_lib.aln): one `media` package job in the manifest `alien-runner` uses for `make test`, and the formatter-manifest entries for new `.aln` files (Section 7.5).
  - [`tools/scripts/check-test-hygiene.aln`](../tools/scripts/check-test-hygiene.aln): add `tests/media/` to its wired-directory scan.
  - [`bench/verify/run_verify.aln`](../bench/verify/run_verify.aln): register the media extraction module, sources, and roots, and the media names in its required-theorem check; add a media regeneration selector (modeled on `--alienfs-extract`), exclude `bench/verify/media/` from the `--crypto-extract` filter, and point the stale-extraction hint for media entries at the media selector.
  - `docs/benchmarks.md`: one generated `BENCH:MEDIA` block; `README.md` headlines go through the documentation owner.
  - `docs/cli-and-tooling.md` and `docs/verification-and-security.md`: the new targets and the proof inventory, plus the theorem-count sync of `AGENTS.md` rule 2, in the same change that adds them.
  - [`bench/gif_webp/`](../bench/gif_webp/README.md): its VP8L rows are refreshed in any wave that changes VP8L (Section 9.4).

## 1. Goals

Mission: make Alien's pure, memory-safe PNG and WebP codecs and camera pipelines faster than the reference C libraries they are measured against (stock libpng with zlib, libwebp, and libyuv), on AArch64, `wasm32`, and x86-64, with identical output and enforced resource limits.

Platform builds that ship tuned forks (for example Android's Chromium-derived SIMD zlib, or the iOS system image decoder) are not measured by this design; claims name the exact libraries and versions measured.

### 1.1 How goals are judged

- Each goal is measured and reported per platform. A goal is met only on the platforms whose job ran.
- Primary platform for G1 to G4: AArch64 on Apple Silicon macOS under the default scheduler (the closest available proxy for recent iPhone cores). A claim about performance-core execution needs recorded residency evidence; without it, results are stated for the default scheduler only. G5 needs an eligible AArch64 device on one of the two tracks of Section 4.6 (Section 9.3). Android AArch64 hardware is added when available. x86-64 and `wasm32` are secondary platforms, reported separately.
- Every number comes from `bench/media/` with byte-exact parity (or a tolerance declared before timing, Sections 4.5 and 4.6) and the run contract of Section 9.
- A **merge gate** must pass for a wave to land. A **target** is reported every wave until met. A **stretch** goal is reported but never blocks.

### 1.2 Goals

- **G1 PNG decode (target):** faster than libpng 1.6.59 + zlib 1.3.1 on every scored corpus workload, pixels identical to libpng.
  - Scored track: each library's default validation (API-default). The validation policies differ in both directions (Section 2.1); on the scored fixtures the extra Alien work is its end-of-input check and, for palette images, its palette-index check.
  - Reported alongside: a strict track with libpng set to fail on any chunk CRC error (`png_set_crc_action` with `PNG_CRC_ERROR_QUIT` for critical and ancillary chunks).
  - Met when the geometric-mean speedup is `>= 1.10x` and no workload is below `1.00x`.
  - Depends on the inflate hand-off (Section 6.4) for photo workloads; Section 10 gives the phase budgets.
- **G2 PNG encode (target):** faster than libpng at zlib level 6, output at most `2%` larger. Requires the deflate encoder addendum (Section 6.4, W9).
- **G3 VP8L lossless WebP (target, staged):**
  - Decode stage 1: within `1.5x` of libwebp 1.6.0, identical RGBA.
  - Decode stage 2: faster than libwebp.
  - Encode: a fast preset faster than libwebp lossless preset 0 (with `exact = 1`) at equal or smaller size (stretch until an encoder prototype is measured).
- **G4 VP8 lossy WebP (stretch):** a new decoder with bit-identical YUV planes and pinned RGB conversion (Section 4.5), first within `1.5x` of libwebp, later faster. Needs its own addendum and vector kernels.
- **G5 60 FPS camera pipeline (target):** resident 1080p NV21 frame to RGBA, 33-point 3D LUT, contrast, vignette, and 720p preview.
  - Met when p50 `<= 8.3 ms` and p99 `<= 16.6 ms` over 600 frames on an eligible AArch64 device, under the timing boundaries of Section 9.3, on one of two tracks: a 4-CPU affinity budget with the stock pool (the observed thread count is reported, not claimed), or at most 4 threads including the caller once R5 enforces a hard pool cap. The result records the track and the device's core mix.
  - A claim for a specific phone class (for example recent iPhones, with 2 performance and 4 efficiency cores) needs a run on that class.
  - Depends on the vector primitives of Section 6.3 for the conversion, filter, and resampling stages, and on a measured faster LUT path (W6), since the primitives do not speed up the LUT's table reads; scalar code alone is not expected to meet it (Section 2.6).
- **G6 Safety (merge gate):** totality, resource budgets, fuzzing, and proofs as defined in Sections 7 and 8.
- **G7 Portability (merge gate):** identical results on the release matrix of Section 9.5.

Non-goals: GIF codec changes (other than decode-only module extraction in Wave 11), AVIF and HEIC, GPU shaders, and video. (Wave 10 extends the original scope to add pure-Alien JPEG encoding, R4 SIMD JPEG decode acceleration, Lean proofs P12..P14, Wasm32 promotion, and a pinned `libjpeg-turbo` oracle per [W10 Addendum](ALIEN-MOBILE-MEDIA-JPEG-ADDENDUM.md). Wave 11 extends scope to unified EXIF orientation & packed-frame `D4` auto-orient, opt-in pure-Alien RFC 6386 VP8 lossy WebP keyframe encoding, Lean proofs P15..P16, and the modular `ext/media_mobile/` C11/iOS/Android/Web SDK per [W11 Addendum](ALIEN-MOBILE-MEDIA-W11-ADDENDUM.md).)

## 2. Measured Baseline (x86-64, directional)

### 2.1 Method

- **Host:** shared Linux x86-64 server, AMD EPYC Genoa, 192 vCPUs, 1-minute load average 18 to 25 across the runs.
- **Pinning:** every timed benchmark process pinned to one core with `taskset`.
- **Rounds:** 3 rounds per workload, arm order rotated every round.
- **Repetitions:** decode 7 timed repetitions per round (12 MP: 3), encode 3, camera stages 15 in both arms. Every Alien, libpng, Wuffs, and libwebp decode and encode measurement follows one untimed in-process warm-up. Two scratch arms have no separate warm-up, and their medians absorb the first cold repetition: the libyuv camera arm and the zlib CRC timing. Reported values are the median of the 3 round medians; Section 2.2 also shows the min to max range of the round medians, and W1 records ranges for every workload in `results.json`.
- **Alien:** `-O2` at commit `69b03b567`, default limits, CRC-32 and Adler-32 verification on.
- **C arms:** every library and harness built with clang 23.1.3 `-O3` as static libraries with each project's default SIMD options:
  - libpng 1.6.59 (SSE2 filters on) with zlib 1.3.1, low-level `png_read_image` API, default CRC handling, `png_read_end` called.
  - Wuffs `0.4.0-alpha.12` (`release/c/wuffs-v0.4.c` generated from revision `0d8b52336e4c5a27d885f62bc8c4be996a024d70`, as its header records), checksums verified (its default).
  - libwebp 1.6.0 (SSE2, SSE4.1, AVX2 dispatch).
  - libyuv at commit `71532fdadc99176c54241cc23b54e47d9371104c` (`LIBYUV_VERSION` 1990), default build options.
- **Validation work differs by arm, in both directions.**
  - Alien and libpng both compute every chunk CRC, including `IEND` (libpng through `png_read_end`).
  - Alien treats every CRC error as fatal; libpng warns on ancillary chunks and handles an `IEND` CRC error as ancillary.
  - Alien rejects bytes after `IEND`; libpng ignores them.
  - Alien checks every palette index before expansion and rejects indices at or above the palette length; the timed libpng arm expands palette rows to RGB (`png_set_palette_to_rgb`) before its own index check would run, so it does not do this work. On the palette fixture this is extra Alien validation work.
  - libpng rejects chunk names whose reserved third letter is lowercase; Alien accepts them for unknown ancillary chunks.
  - libpng can treat a zlib error found after the last row (for example a bad Adler-32 trailer) as benign; Alien rejects it.
  - Alien rejects ancillary-chunk errors that libpng skips, with a warning or silently depending on placement and read configuration (the timed arm passes no info object to `png_read_end`, so ancillary chunks after `IDAT` are checksummed but not interpreted): a misplaced, duplicated, or wrong-length `gAMA` (its value is stored unchecked, so a `gAMA` value libpng considers invalid is kept as metadata by Alien and ignored by libpng); a misplaced, duplicated, or wrong-length `sRGB`, or an `sRGB` intent above 3; and a misplaced, duplicated, wrong-length, or color-type-forbidden `tRNS`.
  - Wuffs stops after the image data without reading `IEND`.
  - On the scored fixtures (only `IHDR`, `PLTE`, `IDAT`, and `IEND`, all valid) the checksum work is the same for Alien and libpng; Alien adds an end-of-input check and, on the palette fixture, the palette-index check. This is an API-default comparison.
- **Fixtures:** derived from files in this repository (pinned by commit and by SHA-256 in W1):
  - `photo`: mosaics of the AlienPic photo tiles ([`examples/alienpic/assets/`](../examples/alienpic/assets/), decoded by Alien `jpeg`) at 1920x1080 and 4032x3024.
  - `ui`: the first frame of the AlienTouch iOS capture ([`docs/assets/touch-iteration-ios.gif`](assets/touch-iteration-ios.gif)), 840x630, as RGBA8, RGB8, and exact 8-bit palette.
  - `sticker`: a 1024x1024 RGBA8 crop with a feathered circular alpha mask.
  - `gray`: BT.601 luma of the 1080p photo.
  - PNG files by libpng (level 6, default adaptive filters). Lossless WebP by libwebp (quality 70, method 4, `exact = 1`). Lossy WebP at quality 75.
- **Parity:** every scored decode compared byte for byte across all arms, and one separately generated output per scored encoder and fixture decoded by the other library and compared with the original raster (the timed repetitions recorded latency and output size only; the W1 parity gate is separate). Every check passed:
  - PNG decode: 16 checks (Alien and Wuffs against libpng on 8 workloads).
  - PNG round trips: 8 checks.
  - VP8L decode: 6 checks (against libwebp and against the original raster).
  - VP8L cross-decodes: 9 checks (Alien output by libwebp, preset 0 and preset 6 outputs by Alien).
  - VP8L self-decodes: 3 checks (libwebp decoding its own preset 6 output).
- **Runs:** the codec runs used one load window with a resumed tail: the VP8L encode section of the first run aborted on a script error and was re-run; the resumed log ends at load 18.5. The camera rows come from a separate run at load 23 to 25. All 68 generated fixtures are recorded by full SHA-256 in the scratch logs, and the source archives by the digests below; W1 moves both into `results.json`.
- **Not yet measured:** AArch64 and `wasm32` (Wave 1), other encoders' PNG files, icons, 16-bit, tRNS, and sub-byte images (Section 9.2).

<details>
<summary>Source archive SHA-256 digests</summary>

- `libpng-1.6.59.tar.gz`: `2540302a1844ad2b2b501977abecfa850f265f97b78f065a712ab4074a89f5b5`
- `zlib-1.3.1.tar.gz`: `17e88863f3600672ab49182f217281b6fc4d3c762bde361935e436a95214d05c`
- `libwebp-1.6.0.tar.gz`: `93a852c2b3efafee3723efd4636de855b46f9fe1efddd607e1f42f60fc8f2136`
- `wuffs-v0.4.c`: `458066457347bd6d9bc3c906aa8292bea4488577727569ddd9436fdd89d5f04d`
- libyuv `71532fd` archive: `66a178dbe060b79af10523c303541d9daf02d3b637533f6112b2e6f9c8cdbb83`

</details>

### 2.2 PNG decode

- **photo 1920x1080 RGB8:**
  - **Alien (ms):** 83.8 (82.5 to 88.3)
  - **libpng (ms):** 42.0 (41.9 to 42.0)
- **photo 1920x1080 RGB8 Adam7:**
  - **Alien (ms):** 114.8 (114.8 to 115.7)
  - **libpng (ms):** 53.2 (52.7 to 57.3)
- **photo 4032x3024 RGB8:**
  - **Alien (ms):** 556.7 (539.2 to 576.2)
  - **libpng (ms):** 255.5 (255.2 to 256.2)
- **gray 1920x1080 G8:**
  - **Alien (ms):** 40.0 (39.8 to 40.1)
  - **libpng (ms):** 22.3 (22.3 to 22.3)
- **sticker 1024x1024 RGBA8:**
  - **Alien (ms):** 39.7 (39.4 to 40.3)
  - **libpng (ms):** 24.2 (24.1 to 24.3)
- **ui 840x630 RGBA8:**
  - **Alien (ms):** 10.0 (10.0 to 11.0)
  - **libpng (ms):** 7.12 (7.10 to 7.21)
- **ui 840x630 RGB8:**
  - **Alien (ms):** 9.68 (9.42 to 12.4)
  - **libpng (ms):** 6.10 (6.06 to 6.56)
- **ui 840x630 palette8:**
  - **Alien (ms):** 7.25 (6.65 to 9.26)
  - **libpng (ms):** 2.14 (2.14 to 2.17)

- Alien is slower than libpng on every workload.
  - Smallest gap: `1.41x` (ui RGBA8).
  - Photos: `2.00x` to `2.18x`.
  - Largest gap: `3.38x` (palette8).

- **photo 1920x1080 RGB8:**
  - **Wuffs (ms):** 37.6
  - **Wuffs vs libpng:** 1.12x faster
- **photo 1920x1080 RGB8 Adam7:**
  - **Wuffs (ms):** 46.9
  - **Wuffs vs libpng:** 1.13x faster
- **photo 4032x3024 RGB8:**
  - **Wuffs (ms):** 228.5
  - **Wuffs vs libpng:** 1.12x faster
- **gray 1920x1080 G8:**
  - **Wuffs (ms):** 23.1
  - **Wuffs vs libpng:** 1.04x slower
- **sticker 1024x1024 RGBA8:**
  - **Wuffs (ms):** 21.0
  - **Wuffs vs libpng:** 1.15x faster
- **ui 840x630 RGBA8:**
  - **Wuffs (ms):** 4.94
  - **Wuffs vs libpng:** 1.44x faster
- **ui 840x630 RGB8:**
  - **Wuffs (ms):** 4.66
  - **Wuffs vs libpng:** 1.31x faster
- **ui 840x630 palette8:**
  - **Wuffs (ms):** 0.92
  - **Wuffs vs libpng:** 2.34x faster

Ratios are computed from unrounded medians.

### 2.3 PNG decode phases

Each phase was timed in its own loop inside one Alien process (one round, medians of 7, 12 MP: 3): the whole decode, the IDAT join, one CRC-32 pass over the whole file, and the inflate. The remainder is the whole decode minus the other three, so it is directional: it also contains parsing, unfiltering, row assembly, allocation, and collection, and per-chunk CRC work inside the decoder differs slightly from one pass over the file. W1 replaces it with harness-timed stages of the pure decoder (Sections 10.1 and 10.2).

- **photo 1080p:**
  - **Alien inflate (ms):** 30.5
  - **zlib inflate (ms):** 26.0
- **photo 12 MP:**
  - **Alien inflate (ms):** 194.1
  - **zlib inflate (ms):** 165.3
- **sticker:**
  - **Alien inflate (ms):** 18.7
  - **zlib inflate (ms):** 16.1
- **ui RGBA8:**
  - **Alien inflate (ms):** 3.80
  - **zlib inflate (ms):** 4.64

- **photo 1080p:**
  - **Alien CRC-32 (ms):** 2.83
  - **zlib CRC-32 (ms):** 0.61
- **photo 12 MP:**
  - **Alien CRC-32 (ms):** 17.6
  - **zlib CRC-32 (ms):** 3.77
- **sticker:**
  - **Alien CRC-32 (ms):** 1.72
  - **zlib CRC-32 (ms):** 0.36
- **ui RGBA8:**
  - **Alien CRC-32 (ms):** 0.24
  - **zlib CRC-32 (ms):** 0.05

- **photo 1080p:**
  - **Alien remainder (ms):** 50.0
  - **Share of Alien total:** 60%
- **photo 12 MP:**
  - **Alien remainder (ms):** 328.8
  - **Share of Alien total:** 61%
- **sticker:**
  - **Alien remainder (ms):** 16.5
  - **Share of Alien total:** 45%
- **ui RGBA8:**
  - **Alien remainder (ms):** 5.07
  - **Share of Alien total:** 56%

- IDAT join cost:
  - 1080p: `0.13 ms`.
  - 12 MP: `0.87 ms`.
- Both inflate arms include output allocation and Adler-32. Alien's grows a string from 4 KiB; the zlib arm allocates the exact size once.
- libpng's encoder chose Paeth for `1046` of `1080` photo rows, so the Paeth path dominates photo unfiltering.

Code-level causes found by reading [`lib/png_filter.aln`](../lib/png_filter.aln) (hypotheses until W1 profiles them):

1. The 3-byte-per-pixel Sub, Average, and Paeth row loops built every pair of pixels into a temporary 8-byte string (resolved in W2 inside `s-paeth3-sb` using inline word pushes).
2. [`paeth`](../lib/png_geom.aln#L139) selected with branches, which mispredicted on photo data (resolved in W2 with branchless compare-and-select and SWAR lanes).
3. Paeth and Average at 1 byte per pixel took the generic path (`s-gen-row`) with a scratch row and a second copy (resolved in W2 with dedicated `bpp=1` and `bpp=2` loops).
4. Every row is frozen to a string, then copied into the output `u8-vec` ([`decode-direct-str-rows`](../lib/png_filter.aln#L267)).
5. Palette rows call [`unpack-plte-row`](../lib/png_filter.aln#L545) per pixel, re-reading the palette and `has-trns` and issuing 3 or 4 separate stores.
6. The zlib inflate in [`zlib-decompress-limit`](../lib/deflate.aln#L775) starts its output at 4 KiB, grows by copying, and runs Adler-32 as a second pass.
7. CRC-32 uses slicing-by-8 tables at about `1 GB/s`, about 4.7x slower than zlib's braided CRC.

### 2.4 PNG encode (zlib level 6, adaptive filters)

Timing boundaries differ slightly: the Alien arm builds its `Image` and copies the raster before timing, while the libpng arm builds its row-pointer table inside the timer. W1 times both arms from a resident packed raster to a resident compressed result, including each arm's input adapter and excluding file I/O.

- **photo 1080p RGB8:**
  - **Alien (ms):** 1266
  - **libpng (ms):** 686
- **sticker RGBA8:**
  - **Alien (ms):** 370
  - **libpng (ms):** 387
- **ui RGB8:**
  - **Alien (ms):** 73.0
  - **libpng (ms):** 32.1
- **gray 1080p:**
  - **Alien (ms):** 478
  - **libpng (ms):** 256

- **photo 1080p RGB8:** 1.47% larger
- **sticker RGBA8:** 1.28% smaller
- **ui RGB8:** 3.46% smaller
- **gray 1080p:** 4.86% larger

### 2.5 WebP

- **VP8L decode, photo 1080p:**
  - **Alien (ms):** 145.4
  - **libwebp (ms):** 41.3
- **VP8L decode, sticker:**
  - **Alien (ms):** 77.4
  - **libwebp (ms):** 23.3
- **VP8L decode, ui:**
  - **Alien (ms):** 10.4
  - **libwebp (ms):** 2.94
- **VP8 lossy decode, photo 1080p q75:**
  - **Alien (ms):** unsupported
  - **libwebp (ms):** 17.9

- Lossy and animated WebP are rejected today ([`find-chunk`](../lib/webp_lossless_decode.aln#L17)).
- At W1 baseline, the VP8L fast loop ran only when the image had no color cache and one Huffman group (now unified in [`dispatch-tile`](../lib/webp_pixels.aln#L864)). Every fixture missed it because it uses multiple Huffman groups, a color cache, or both (the photo has 23 Huffman groups and no color cache); W1 records the flags per fixture.
- `CodecLimits` caps default WebP rasters at 8 MP ([`codec-limits`](../lib/image_codec.aln#L26)), and the default VP8L reader repeats that cap ([`decode-pixels`](../lib/webp_pixels.aln#L1133)), so a 12 MP WebP is rejected under default limits (Wave 7 adds opt-in `webp-16mp-limits`).

- **Alien VP8L:**
  - **photo 1080p (ms):** 42.0
  - **photo 1080p size:** 5.33 MB
- **libwebp preset 0:**
  - **photo 1080p (ms):** 98.3
  - **photo 1080p size:** 2.13 MB
- **libwebp preset 6:**
  - **photo 1080p (ms):** 990.9
  - **photo 1080p size:** 1.88 MB

- Timing boundaries differ slightly: the libwebp timer includes `WebPPictureImportRGBA`, while the Alien arm builds its `Image` before timing. W1 times both arms from resident raw RGBA, including each arm's input adapter.
- Alien VP8L encode speed against libwebp preset 0:
  - Slowest margin: `1.30x` faster (ui).
  - Fastest margin: `2.51x` faster (sticker).
- Alien VP8L file size against libwebp preset 0:
  - Smallest gap: `2.00x` larger (ui).
  - Largest gap: `2.83x` larger (sticker).

### 2.6 Camera building blocks (1080p RGBA8)

These are throughput references, not equal-output comparisons: no pixels were compared, and the destination-allocation contracts differ. The resampling rows also use different sampling positions and rounding. The gray row's portable formulas match (Alien and libyuv's `ABGRToJ400` C path both compute `(77 * R + 150 * G + 29 * B + 128) >> 8` and ignore alpha), but the timed libyuv build dispatches SIMD code whose parity was not checked. Both arms ran 15 repetitions per round over 3 rounds with rotated order. The Alien arm allocates zeroed outputs and runs its `pmap-vec` strips on the single pinned core. libyuv is shown with reused output buffers (the camera ring-buffer contract) and with a fresh zeroed allocation per call.

- **bilinear 1080p to 720p:**
  - **Alien (ms):** 46.1
  - **libyuv reused (ms):** 0.70
- **box 1080p to 480x270:**
  - **Alien (ms):** 34.4
  - **libyuv reused (ms):** 0.30
- **RGBA to gray:**
  - **Alien (ms):** 12.2
  - **libyuv reused (ms):** 0.16
- **NV21 to RGBA:**
  - **Alien (ms):** missing
  - **libyuv reused (ms):** 0.34

- **bilinear 1080p to 720p:** 1.64
- **box 1080p to 480x270:** 0.50
- **RGBA to gray:** 0.65
- **NV21 to RGBA:** 1.99

- The box row uses a 1/4 scale because libyuv replaces its box filter with bilinear at scales of 0.5 or larger and with point sampling at odd integer steps. At 1/4 it runs `ScaleARGBDown4Box`, two cascaded rounded 2x2 box passes, which is close to but not exactly a single rounded 4x4 mean.
- A scalar C `-O3` tetrahedral 33-point 3D LUT reference (validated: an identity table is exact and a constant-white table returns 255) takes `28.5 ms` per frame with reused buffers. libyuv has no 3D LUT. The scratch reference precomputes floor positions, not the rounded positions of Section 4.6, so for non-affine tables its bytes can differ by one (input `(0, 13, 7)` on the timed grade table gives `(1, 3, 0)` instead of `(2, 3, 0)`); the timing is directional, and an equal-output comparison needs the rounded rule and a non-affine check first.
- Cause on the Alien side: [`image_ops`](../lib/image_ops.aln) reads and writes every sample through generic [`read-sample`](../lib/image_ops.aln#L53) and [`write-sample`](../lib/image_ops.aln#L59) calls that branch on bit depth, inside per-channel recursion ([`bilin-px-ch`](../lib/image_ops.aln#L386)).
- Implication for G5, for the scalar C LUT alone and before any other stage:
  - One core: `28.5 ms`.
  - Four cores with perfect scaling: about `7.1 ms`.
  - Scalar code is therefore not expected to meet G5.

## 3. Design Principles

1. **No unsafe code in the media modules.** Codec and pipeline code is pure Alien (`--caps none --strict-types`): bounds-checked vectors, no FFI, no raw pointers. The trusted base is the compiler and runtime, including any runtime primitives requested in Section 6, which are verified by their owners (AIR verifier, differential tests, fuzzing), not by this workstream's proofs.
2. **One written integer specification per kernel.** Every kernel has an exact fixed-point definition in this document or in its module docblock, a pure Alien reference implementation, and differential tests that compare every faster path against it.
3. **Specialize hot formats, keep the generic path.** Unfiltering is byte-wise, so its kernels dispatch on bytes per pixel alone (1 to 4), which covers 8-bit formats and 16-bit gray and gray-alpha alike. Expansion (palette, sub-byte, tRNS, 16-bit) keeps the tested generic code, which also serves as an oracle.
4. **Stream and fuse only where measured.** Bounded-memory streaming and stage fusion are adopted only where the benchmark shows a win and the output is unchanged.
5. **Portable first.** Scalar and SWAR kernels run on every target. Vector primitives come from the runtime owners (Section 6) and are adopted only after parity and a measured win.
6. **Deterministic parallelism.** Band parallelism produces the same bytes for every band size and worker count that admits the call (Section 4.6).
7. **No claim without a run.** Every performance statement names its platform, library versions, and `bench/media/` result.

## 4. Architecture

```text
APIs      png   webp (container)   webp_lossless   media_decode   media_pipeline
Engines   png_filter + png_zlib    VP8L decoder    media_yuv / media_lut / media_resize / media_filter
Kernels   media_row: scalar and SWAR references, runtime vector primitives when present
Runtime   compiler-owned builtins and auto-vectorizer (x86-64 SSE2/AVX2, AArch64 NEON, wasm32 SIMD128)
```

### 4.1 Frame model (`lib/media_frame.aln`)

- **Backing buffers and plane descriptors:** a `Frame` holds a table of backing buffers (a `vec` of `u8-vec`), and each plane descriptor names its buffer by slot index: `(slot i64)`, `(offset i64)`, `(row-stride i64)`, `(pixel-stride i64)`, `(width i64)`, `(rows i64)`, `(sample-bytes i64)`. Whether two planes share storage is decided only by their slot numbers, never by comparing buffer contents or object identity (heap `eq` on equal-content objects is implementation-defined). Adapters that wrap several views of one platform buffer use one slot; two buffers with identical bytes in two slots are two buffers.
- **Formats and planes:**
  - `rgba8`, `bgra8`: 1 plane, sample-bytes 4, pixel-stride 4, straight alpha.
  - `rgba8-premul`: the same layout with premultiplied alpha. Only `media_frame/premultiply` produces it: `frame-make` rejects the format, `premultiply` accepts only `rgba8` (every other format is a format error; its integer rounding, for example `(c * a + 127) / 255`, is fixed in its module docblock), and every straight-alpha stage (filters, resampling, LUT, `media_pipeline` with any preset including `none`, and `premultiply` itself) rejects it with a format error, so an accidental second premultiplication is impossible; a regression applies `premultiply` twice and expects that error.
  - `rgb8`: 1 plane, sample-bytes 3, pixel-stride 3.
  - `gray8`: 1 plane, sample-bytes 1, pixel-stride 1.
  - `nv12`, `nv21`: Y plane plus one interleaved chroma plane of `ceil(w/2)` pairs per row, `ceil(h/2)` rows, sample-bytes 2, pixel-stride 2.
  - `i420`: Y plane plus U and V planes of `ceil(w/2)` by `ceil(h/2)` samples, pixel-stride 1.
  - `yuv420-888`: Y plane plus separate U and V plane descriptors (Android's layout) with a shared chroma pixel stride. Two layouts are accepted: pixel stride 1 (planar), and pixel stride 2 where U and V are adjacent views of one buffer with equal row strides (`V = U + 1`, NV12-like, or `U = V + 1`, NV21-like). Every other layout, including pixel stride 2 with non-adjacent views, is rejected with an error that names it; callers repack.
- **Limits records (both in `media_frame`, which imports neither `image` nor any pool-using module):**
  - `FrameLimits`: max width, max height, max pixels, and max bytes, clamped like `image-limits` (negative inputs clamp to 0) to the same hard ceilings (width and height at most 1,048,576, pixels at most 1,073,741,824, bytes at most 8,589,934,592). `frame-make` takes it.
  - `PipelineLimits`: max working bytes (peak live scratch) and max work units (tap visits and per-sample operations), clamped to `0..8,589,934,592` bytes and `0..2^40` units (negative inputs clamp to 0) so every product stays in the fixnum range. Defaults: 1 GiB and 2^34 units. `media_resize`, `media_filter`, and `media_pipeline` take it.
  - Both raw struct constructors are module-private; the exported constructors clamp, and `frame-default-limits` and `pipeline-default-limits` return the defaults.
  - `MediaLimits` (in `media_decode`, Section 5) holds an input cap, a `FrameLimits`, and a `PipelineLimits`. `media_image` maps `ImageLimits` to and from `FrameLimits`; `media_decode` maps `CodecLimits` and assembles `MediaLimits`, so `media_image` never imports `media_decode`.
- **Validation, once, in the only exported constructor** (`frame-make`, returning a `Result`; the raw struct constructor is module-private):
  - Frame width and height are positive and within the `FrameLimits` caps.
  - Each plane's `width`, `rows`, `sample-bytes`, and allowed `pixel-stride` values are derived from the format and the frame size (for example `ceil(w/2)` chroma pairs for `nv12`); a caller-supplied descriptor that disagrees is an error.
  - `width * height <= max-pixels` is checked.
  - Per plane, the slot index is checked first (`0 <= slot < len(buffers)`), then `0 <= offset <= len(buffer)`. `row-stride` must be at least the row span `(width - 1) * pixel-stride + sample-bytes` and at most `max-bytes`. The plane span `(rows - 1) * row-stride + row-span` is then formed from capped factors (so it stays far below the fixnum range) and must be at most `len(buffer) - offset`.
  - `nv12` and `nv21`: the chroma is one pair-plane descriptor (sample-bytes 2) whose byte order is fixed by the format (U then V for `nv12`, V then U for `nv21`); its row stride must be at least `2 * ceil(w/2)`.
  - `yuv420-888` with pixel stride 2: the two views must use the same slot and one row stride of at least `2 * ceil(w/2)` bytes and start one byte apart, so the last pair of one row never aliases the first pair of the next.
  - Planar chroma (`i420`, and `yuv420-888` with pixel stride 1): the U and V plane spans must not overlap each other.
  - No chroma byte may overlap the Y plane.
  - Budget: per slot, the union of the validated byte intervals (adjacent or overlapping views counted once) is charged, and the total over all slots must be at most `max-bytes`. Every slot index is checked to be in range, and every slot in the table must be referenced by at least one plane descriptor (no unused slots). Tests cover adjacent views of one slot, disjoint spans in one slot, separate slots, identical-content buffers in distinct slots, and an unused slot, across the release matrix.
  - Kernels read each row only through the validated row span; word-wide accesses stay inside it, and the final partial word of a row uses a checked scalar tail.
  - Tests cover invalid descriptors, offsets near the buffer end, odd chroma edges, and tails of every width modulo 8.
- **Conversions:**
  - These conversions live in `media_image`, not `media_frame`, so `wasm32` builds of the pipeline do not import `image` (Section 6.5).
  - `img/Image` to `Frame`: zero-copy for packed 8-bit gray, RGB, and RGBA images stored in one `u8-vec`; other images go through H1's normalization (Section 5).
  - `Frame` to `img/Image`: `gray8`, `rgb8`, and `rgba8` are zero-copy when packed with offset 0 and an exact buffer length, and one bounded copy otherwise; `bgra8` is a swizzle copy to RGBA; `rgba8-premul` (an upload format) and the YUV formats return an unsupported-layout error, the YUV formats unless converted explicitly with `media_yuv`.
- **Ownership:** stages that update in place take an affine `!u8-vec` and use FBIP. Parallel bands write private band buffers that are concatenated once; they never share a mutable buffer (Section 4.6).

### 4.2 PNG decode, Phase P1 (Wave 2)

- **Inflate stays as it is, and whole-file acceptance does not change** except for the packed-span limit error of Section 7.2; the exported stage helpers additionally reject the invalid inputs listed below (no module outside `png*` calls them today). W2 keeps today's routing in [`zlib-inflate-png-slices`](../lib/png_zlib.aln#L1403): the joined IDAT bytes go to the shared fast loop through [`zlib-decompress-limit`](../lib/deflate.aln#L775) when both the compressed IDAT total and the expected scanline bytes are at most 64 MiB, and the private chunked inflater in [`png_zlib`](../lib/png_zlib.aln) handles the rest. W2 adds no new block budget, because the existing budgeted entry point ([`zlib-decompress-budget`](../lib/deflate.aln#L880)) caps non-empty blocks at `1 + cap / 1024` and would reject valid streams that libpng accepts (for example two non-empty blocks for a 2-byte image). Exact initial output capacity and any budget change go through the deflate hand-off (Section 6.4).
- **Files:** W2 changes [`lib/png_filter.aln`](../lib/png_filter.aln), [`lib/png.aln`](../lib/png.aln), and [`lib/png_zlib.aln`](../lib/png_zlib.aln), and adds new `lib/png_*.aln` shards if a file would exceed its size cap. Besides the kernels, W2 makes every exported stage helper validate its inputs per Section 7.1, keeping its exported name and signature (all already return a `Result`): `zlib-inflate-png-slices` in `png_zlib` (span ranges, totals, and the expected size), `png-decode-pixels-str` in `png_filter` (the `PngSpec` fields and the raw length), and `png-decode-pixels` in `png_filter` (the `PngSpec` fields and the page layout: exactly `ceil(S / 32768)` pages, every non-final page exactly 32,768 bytes, and the final page exactly `S - 32768 * (ceil(S / 32768) - 1)` bytes, which is 32,768 when `S` is a multiple of 32,768, since reconstruction finds pages by shifting the byte position). The `PngSpec` invariants checked by both reconstruction exports, in this order:
  - `1 <= w, h <= 2^31 - 1`, a valid color type and bit depth pair, and interlace 0 or 1.
  - `S = png-expected-bytes(...)` is positive; `-1` (over 2 GiB) is an error checked before the raw-length or page-layout check.
  - `png-expected-bytes` itself (exported today, returning `i64`) keeps its name, signature, and results for valid inputs, and returns `-1` before any arithmetic for invalid dimensions, an invalid color type and bit depth pair, or an interlace value other than 0 or 1, so a direct call can never divide by zero. Regressions, each expecting `-1`: `(-1, 1, 0, 8, 0)` (today a division by zero), `(0, 1, 0, 8, 1)` (today `0`, because every Adam7 pass is empty), and an invalid color type and bit depth pair. It moves into `png_geom` (Section 8.1), and `png_filter` keeps `png-expected-bytes` as a one-line delegating export, so `png.aln` and other callers are unchanged.
  - The derived output width, height, pixel count, and raster bytes are within the hard ceilings of `image-limits` (width and height at most 1,048,576, pixels at most 1,073,741,824, bytes at most 8,589,934,592), checked before any allocation or page conversion; caller-specific lower limits stay with the whole-file entry points.
  - `out-ch`, `out-depth`, and `out-cs` equal the values derived from the color type, bit depth, and `has-trns`.
  - For color type 3: `1 <= plte-n <= 256`, a palette of exactly `3 * plte-n` bytes, and, when `has-trns` is set, exactly `plte-n` alpha bytes (the chunk parser pads a short tRNS chunk with 255, as today).
  - For color types 0 and 2: the tRNS keys are unsigned 16-bit values compared at full precision, as today; no value-range check against the bit depth is added, so a gray8 PNG with key 300 still decodes as a non-matching key.
  - For color types 4 and 6: `has-trns` is false.
  - Raw input: the string export requires `len(raw) = S` exactly; the paged export requires the page layout above.
  - Regressions: on the paged export, pages with the correct total length but a wrong layout and an empty page vector; on the string export, a wrong raw length and an empty string; on both, a valid image whose `S` is a multiple of 32,768 (for example gray8 255x128), an inconsistent spec, a spec whose `S` is `-1`, an indexed spec with fewer alpha bytes than palette entries, and a 1,048,577x1 gray 1-bit spec just over the hard width ceiling. A separate whole-file fixture keeps today's behavior for short tRNS chunks and for out-of-range gray keys (a listed pixel divergence from libpng, Section 7.4). `zlib-inflate-png-slices` also rejects any range with `start > end` or outside the input, requires its `tot-idat` argument to equal the sum of the range lengths and `expected` to be positive (both checked before routing, with distinct error messages fixed in the W2 suite, for example `png: invalid IDAT range`, `png: IDAT total mismatch`, and `png: non-positive expected size`; the sum is validated by decrementing a non-negative `tot-idat` remainder and rejecting any range longer than what remains, so repeated ranges cannot overflow the tally), omits empty ranges before packing, and checks the packed-span limit of Section 7.2 against the number of ranges it actually packs, which is the same count it uses to allocate and fill both arrays. The guard is a private helper that takes the ceiling as a parameter; `png_zlib` exports one self-check function (the pattern of `rga-check-selftest` in [`lib/crdt_rga.aln`](../lib/crdt_rga.aln)) that runs the guarded path with a small ceiling, so the regression needs no list of tens of millions of ranges: a few non-empty ranges plus more empty ranges than the ceiling must decode, and more non-empty ranges than the ceiling must fail with the packed-span limit error. Further regressions: a negative `tot-idat`, a `tot-idat` that disagrees with the ranges, and a non-positive `expected`. The single-range export `zlib-inflate-png`, which delegates to it, inherits the same checks (an empty stream with `expected = 0` now returns an error instead of `Ok`; no module outside `png_zlib` calls it).
- **Raw rows and display rows are distinct.** Unfiltering works on raw filtered bytes: the separate bytes of 16-bit samples and the packed bytes of sub-byte rows. The previous row of every filter is the previous raw row of the same pass. Palette lookup, gray scaling, and tRNS expansion run after unfiltering, on the raw row.
- **Filters (ISO/IEC 15948, arithmetic modulo 256):**
  - None: copy.
  - Sub: `out[i] = raw[i] + out[i - bpp]`, a recurrence along the row; prefix-sum implementations are allowed if they match it.
  - Up: `out[i] = raw[i] + prev[i]`, independent per byte, so 4-lane SWAR applies across the whole row: `(x & 0x7f7f7f7f) + (y & 0x7f7f7f7f)` XOR `((x ^ y) & 0x80808080)`.
  - Average: `out[i] = raw[i] + floor((out[i - bpp] + prev[i]) / 2)`. It is pixel-serial, so SWAR runs only within one pixel, using `(a & b) + ((a ^ b) >> 1 & 0x7f7f7f7f)`. Rounding-up average instructions do not match this floor.
  - Paeth: per byte, `p = a + b - c`, `pa = |p - a|`, `pb = |p - b|`, `pc = |p - c|`; the predictor is `a` when `pa <= pb` and `pa <= pc`, else `b` when `pb <= pc`, else `c`. Paeth is pixel-serial.
  - At the first pixel `a = c = 0`; in the first row of each pass `b = c = 0`. Filter type bytes above 4 are an error.
- **Kernels (W2):**
  - Dedicated loops for 1, 2, 3, and 4 bytes per pixel (any depth, since filters are byte-wise); 6 and 8 (16-bit RGB and RGBA) stay on the generic path.
  - Word loads never read past the raw row; the final partial group of a row runs through a checked scalar tail. Tests cover widths 1 to 17 and every filter on the first row.
  - Output words appended with `strbuf-push-u32!` and `strbuf-push-u16!`, replacing the temporary 8-byte strings.
  - Branchless Paeth through compare-and-select (no data-dependent branch). A 16-bit-lane SWAR Paeth is adopted only if it measures faster.
  - One reused row builder per image instead of one per row, if the builder API allows it without extra copies; otherwise rows keep today's single copy into the output.
- **Palette, sub-byte, and tRNS:**
  - Palette rows expand through a table built once per image; an index at or above the palette length is an error, checked per row before expansion.
  - Sub-byte rows unpack through 256-entry tables (1, 2, and 4-bit).
  - Gray and truecolor tRNS compare full-precision raw samples (16-bit samples at 16 bits), exactly as today.
- **Adam7:** each pass row is unfiltered against the previous row of the same pass and scattered into the output immediately; no whole-pass buffer is kept for images that fit one `u8-vec`.
- **Budgets:** Section 7.2.

### 4.3 PNG decode, Phase P2, and inflate (Wave 4, addendum required)

These need the deflate hand-off (Section 6.4) and a reviewed addendum. The addendum must specify at least:

- An incremental inflate interface: maximum input bytes and output bytes per step, a final short step, error states, and the resumable cursor (bit position, block type, remaining stored length, pending match length and distance, Huffman tables).
- Filtered-byte history (32 KiB) kept separate from reconstructed rows, so in-place unfiltering never corrupts future matches or Adler-32. Rows longer than 32 KiB must work.
- Success only after the exact output length, Adler-32, every chunk CRC, and the `IEND` check pass.
- Adoption only if streaming wins at least `10%` on the 12 MP photo with no regression elsewhere.

### 4.4 VP8L decode (Wave 7, addendum required)

The addendum must address, at least:

- A fast interior loop that supports a color cache and multiple Huffman groups, choosing the group from the token's first pixel (per RFC 9649), without per-pixel division or cross-module calls.
- Color-cache insertion of every emitted pixel in scan order, including each pixel of an overlapping backward reference; copies may skip per-pixel insertion only when the cache is disabled.
- Inverse transforms in reverse order with width changes, signed color deltas, and the rightmost-column top-right rule of RFC 9649.
- Exact Huffman table sizes computed and checked before allocation, with hostile cases modeled on the 2023 libwebp Huffman overflow (CVE-2023-4863); in Alien an undersized table would trap, which breaks totality.
- `CodecLimits` raised (or a separate WebP limit added) so 12 MP images decode, with the old 8 MP behavior kept for existing callers.

### 4.5 VP8 lossy, WebP container, animation, and VP8L encode (Wave 8 and later, addenda required)

Each item gets its own addendum; this design only fixes the requirements.

- **VP8 lossy decoder:** frame and partition headers (1 to 8 token partitions with checked sizes), segmentation, quantizer and dequantization tables, token probabilities and their updates, coefficient contexts, skip flags, intra modes, reconstruction order, loop-filter level, sharpness, and delta derivation.
  - Parity stage 1: Y, U, and V planes bit-identical to libwebp's YUV output (RFC 6386 decoding is exact).
  - Parity stage 2: RGB pinned to libwebp's portable C conversion and fancy upsampler at the pinned version. libwebp's SIMD paths may differ from its C path by 1 in rare cases; comparisons against a SIMD build use a declared tolerance of 1 per channel.
  - Bit-reader end-of-partition behavior copied from libwebp and tested differentially.
- **Container:** the RFC 9649 grammar for simple lossy, simple lossless, and extended files (`VP8X` flags consistent with the chunks present, optional `ICCP`, `ALPH` only before `VP8 `, `ANIM` with `ANMF` frames, metadata chunks ignored), outer and inner chunk extents checked separately. `webp-lossless-decode` keeps its current behavior; a new `webp-decode` handles every form.
- **`ALPH`:** a headerless VP8L stream or raw alpha, alpha filtering (none, horizontal, vertical, gradient), with the alpha plane size fixed by the frame size.
- **Animation:** a fold API like `gif-decode-fold` plus a capped frame list, cumulative budgets on frames, decoded pixels, composited pixels, and retained bytes, blend and dispose rules, and parity against libwebp's animation decoder output.
- **VP8L encoder:** staged checkpoints for adaptive length-limited Huffman codes, bounded hash-chain matching, transforms and the color cache, then presets, with tuning and holdout corpora, work limits, deterministic tie-breaking, and `exact` preservation of RGB under zero alpha.

### 4.6 Camera pipeline (`lib/media_*.aln`, Wave 5)

All arithmetic is integer, so every stage has one exact definition and can be extracted for proofs.

- **`media_yuv` (YUV to RGB; BT.601 and BT.709, full and limited range):**
  - Alien reference mode: Q14 coefficients from the ITU matrices, each output channel computed as `clamp((C_y * (Y - y0) + C_u * (U - 128) + C_v * (V - 128) + 2^13) >> 14, 0, 255)` with `y0 = 16` (limited) or `0` (full), and the coefficient table written in the module. Proof obligation P7 applies to this mode only.
  - libyuv-compatible mode for BT.601 limited range: the same integer steps as libyuv's portable C row functions at the pinned commit with default build options (in particular without `LIBYUV_UNLIMITED_DATA` or `LIBYUV_UNLIMITED_BT601`, either of which changes the blue coefficient from 128 to 129), checked byte for byte against libyuv's C path (selected with `MaskCpuFlags(1)`, which disables every SIMD path). A libyuv SIMD build is accepted only if at most `0.1%` of output bytes differ and none by more than 1; this threshold is fixed before any timing.
  - Chroma: each 2x2 luma block uses one chroma sample (nearest), the last chroma sample extends odd edges, alpha is 255.
  - RGB to YUV is not needed by the G5 pipeline and is deferred to a reviewed addition.
  - Output admission (public conversion entry points, named in the W5 addendum; band kernels are internal and their checks live on the public wrapper): an allocating entry point checks the output against the caller's `FrameLimits` and the packed-size ceiling before allocating (a 16384x8192 NV12 frame fits its 192 MiB of planes but needs a 512 MiB RGBA output, which is rejected), and an entry point that writes into a reused destination validates the destination's whole write span before any write and leaves it unchanged on rejection. Tests cover the oversized output and a destination one byte too short.
- **`media_lut`:**
  - Tables hold `N` points per axis (`2 <= N <= 65`, typically 17 or 33), entries are 8-bit-scale values in Q8 (`0..65280`), red varies fastest.
  - Position: `p = (v * (N - 1) * 256 + 127) / 255` (rounded integer division) for each 8-bit input `v`; index `i = min(p >> 8, N - 2)`; fraction `f = p - 256 * i` in `0..256`, so `v = 0` and `v = 255` land exactly on the first and last points.
  - Tetrahedral interpolation: order the three fractions as `f_hi >= f_mid >= f_lo` (ties broken red, green, blue; any tie order gives the same output because the weight between tied axes is 0). Walk from the cell's low corner `c0`, step the `f_hi` axis to reach `c1`, then the `f_mid` axis to reach `c2`, ending at the opposite corner `c3`. Weights `256 - f_hi`, `f_hi - f_mid`, `f_mid - f_lo`, and `f_lo` are non-negative and sum to 256; output `(sum of weight * entry + 2^15) >> 16`.
  - Exactness: an identity table (entries `round(i * 65280 / (N - 1))`) returns every input unchanged for every `N` from 2 to 65 (checked exhaustively over all 256 inputs per axis; each output channel of an identity table depends only on its own axis, because the tetrahedral weights that step that axis sum to its fraction). A constant table returns its constant rounded half up to 8 bits (`(c + 128) >> 8` for a Q8 entry `c`) for every `N`; the oracle tests include a fractional constant such as `128` (0.5), which returns 1.
  - Tests cover identity and constant tables (integral and fractional constants) for every `N` from 2 to 65. For random non-affine tables, a byte oracle computes the exact rational tetrahedral interpolation at the same quantized positions `p / 256`, rounded half up. Because most interior lattice points are not reachable from byte inputs (for `N = 33` only `v = 0` and `v = 255` land exactly on lattice points), the oracle drives the interpolation kernel directly with supplied Q8 fractions for all eight cell corners, all six tetrahedra, and the ties between fractions, and separately runs end-to-end tests at reachable byte positions for the position mapping and the whole LUT path; a further check bounds the difference from interpolation at the unquantized position `v / 255`.
  - Adobe `.cube` subset: `TITLE`, `LUT_3D_SIZE` (2 to 65), `DOMAIN_MIN 0 0 0` and `DOMAIN_MAX 1 1 1` only, `#` comments, then exactly `N^3` lines of three numbers. A number matches `[+-]?[0-9]+(\.[0-9]+)?([eE][+-]?[0-9]+)?` with at most 32 characters and an exponent of at most 3 digits; anything else is an error. Values outside `0..1` are clamped. Each number is converted exactly (as a rational) and rounded half-even to Q8 of the 0..255 scale. A file longer than `4096 + 104 * N^3` bytes (room for three 32-character numbers per line) or 32 MiB is rejected, so legal 65-point files with long decimals are accepted.
- **`media_resize`:**
  - Pixel-center coordinates and clamp-to-edge borders; straight alpha is resampled as an independent channel (no premultiplication; a premultiplied option is a later addition).
  - Bilinear: for output index `d` of `n_dst` from `n_src`, the source position is `num / (2 * n_dst)` with `num = (2 * d + 1) * n_src - n_dst`. If `num < 0`, tap 0 gets weight `2^14`; otherwise `x0 = num / (2 * n_dst)` (integer division), `r = num - x0 * 2 * n_dst`, the upper weight is `w1 = (r * 2^14 + n_dst) / (2 * n_dst)` (rounded half up), and the lower weight is `2^14 - w1`; when `x0 >= n_src - 1` the last source sample gets weight `2^14`. Horizontal and vertical use the same rule, followed by a two-row vertical blend.
  - Area: exact integer overlap weighting (never quantized weights), with a Q8 horizontal intermediate. Along an axis of `n_src` source and `n_dst` output samples, measure positions in units of `1 / n_dst` source pixels, so source sample `i` spans `[i * n_dst, (i + 1) * n_dst)` and output `d` spans `[d * n_src, (d + 1) * n_src)`; each tap's overlap is an integer in `0..n_dst`, and an output's overlaps sum to exactly `n_src`. Each pass divides `sum(overlap * value)` by `n_src` exactly and rounds once per pass (half up, formulas below), so no source sample can lose its share (a 32,768-to-1 reduction of a half-black, half-white row returns 128). Because the horizontal pass rounds to Q8, the result can differ by one from rounding the exact two-dimensional box average once; the test oracle reproduces the intermediate rounding.
  - Bilinear and area both use a fixed pass order (horizontal, then vertical), so the output never depends on a cost choice. The horizontal pass keeps 16-bit intermediates `h` (the value times 256), and the vertical pass rounds once to 8 bits:
    - Bilinear: `h = (w0 * v0 + w1 * v1 + 32) >> 6`, then `out = (w0 * h0 + w1 * h1 + 2^21) >> 22`.
    - Area: `h = (sum(overlap_x * v) * 256 + floor(n_src_x / 2)) / n_src_x`, then `out = (sum(overlap_y * h) + 128 * n_src_y) / (256 * n_src_y)`. Area accumulators stay at most `n_src * 65535`, which the dimension ceilings keep far inside the fixnum range.
  - Destination checks come first: the output width and height must be positive and within the caller's `FrameLimits` (dimensions, pixels, and bytes) and the packed-output ceiling, all before any tap index is formed or anything is allocated. An intermediate larger than one `u8-vec` is rejected with a size error even when the scratch cap would allow it. Tests cover zero and above-cap dimensions and an oversized intermediate behind a small valid output.
  - Work bound: tap tables hold at most `(ceil(src / dst) + 1)` taps per output sample per axis (an index and an overlap or weight each), built in time linear in their size. Tap visits are at most `src_h * dst_w * taps_x` horizontally plus `dst_h * dst_w * taps_y` vertically, plus the halo rows that bands recompute (at most `(bands - 1) * taps_y * dst_w * taps_x`), each multiplied by the channel count (1 to 4). Tap visits are checked against the `PipelineLimits` work limit before allocation.
  - Before dispatch the executor checks the final output representation: a packed result must fit one `u8-vec` (256 MiB), so a larger output (for example 16384x8192 RGBA8, 512 MiB) is rejected with a size error instead of returning a packed `Frame`. Its peak live scratch, including the band phase (band intermediates with shared halo rows, tap tables, band outputs and their stock-pool transfer copies at their backing size class) and the assembly phase, is checked against the `PipelineLimits` working-bytes limit using the formulas of the W5 admission addendum (Section 7.2).
  - Lanczos-3: deferred to its own reviewed addition (signed taps, clamping).
  - The existing `image-resize-*` functions keep their current output bytes; the new kernels are new functions.
- **`media_filter`:** brightness, contrast, saturation, a 3x4 color matrix, vignette through a radial gain table, and grain from a counter-based hash of the global pixel coordinates and a frame seed. Each stage quantizes to 8 bits at its output, and fused execution keeps those quantization points, so fusion never changes bytes. The exact integer formula, parameter encoding, and parameter range of each filter stage, and the preset table, are fixed in a W5 addendum reviewed before W5 starts.
- **`media_pipeline`:**
  - A preset is a versioned list of stage specifications with parameter ranges; alpha is straight and never modified by color stages.
  - Bands are row ranges. 4:2:0 inputs use even band boundaries; resampling bands carry the source rows their taps need; position-dependent stages use global coordinates.
  - Bands run through an executor chosen at build time by import: `media_pipeline` contains only a serial band loop, and the native-only module `media_par` runs the same band function through `pmap-vec`. `pmap-vec` does not build for `wasm32` today (the build fails on an unsupported `prlimit64` syscall), so `wasm32` entry points import only `media_pipeline`. Each band produces a private output buffer, then one concatenation. Parity policy: whenever two configurations (band sizes, worker counts, or executors) both admit a call, their output bytes must be identical (tested). Their admission can differ, because halo recomputation and stock-pool transfer copies change the charge, so budget errors are tested separately at each configuration's declared boundary, and typed-error parity across targets compares the same executor and admission policy. Admission is a function only of the call's inputs, its limits, the build-time executor, and a band plan derived from frame geometry or an explicit parameter, never of the runtime worker count; the stock-executor charge is conservative for any worker count.
  - `pmap-vec` has no worker-count argument on the stock pool. The stock pool normally sizes itself from the CPU affinity mask but falls back to the online CPU count if reading it fails, and sampling can miss short-lived participants, so affinity proves a CPU budget, not a thread count. G5 therefore has two tracks: the stock track, with the whole process restricted to 4 CPUs (Linux and Android) and its sampled thread count reported, and the thread-capped track, which needs R5 (a hard cap that counts the caller). An `--acr` build with a sampled working-thread count at or below 4 (for example `ALIEN_ACR_WORKERS=3` plus the caller) is exploratory until its scratch budget exists (below).
  - Apple and Android ACR object builds do not accept `--caps none`, so the pure code is verified with a stock `--caps none` build and timed with a separate ACR build. Embedded `--lib` runs on phones stay exploratory until an enforced cap is demonstrated there.
  - Every G5 result records its runtime mode (stock pool or ACR), and results are compared only within the same mode, since ACR's `pmap-vec` copies captures into actor heaps.
  - The W5 scratch budget is specified and tested for the stock executor and the serial executor. Under ACR, queued chunks can each hold a copy of their captures (with 3 workers and 12 bands, 11 chunks can be queued before the caller runs its own), so ACR runs stay exploratory, and do not count for G5, until an ACR scratch budget and preflight are specified and tested.

## 5. Integration Hooks

This workstream ships pure APIs, tests, and benchmarks. Each integration is a proposal to its owner, who changes their own files.

- **H1 `media_decode/decode-image` (W5):** format sniffing for PNG, static lossless WebP, JPEG, GIF, and BMP, one `MediaLimits` record, the first frame of animated GIF, EXIF orientation for JPEG, and a `Frame` result in straight alpha.
  - Limits: `MediaLimits` (input cap, `FrameLimits`, `PipelineLimits`). The input cap is checked before sniffing or dispatch for every format. Raster limits are mapped onto `ImageLimits` or `CodecLimits` for the decoder and checked again on the final frame. Raster limits are not working-memory limits: JPEG budgets its component planes against `max-bytes` and then allocates the output, and VP8L's raster check does not cover its transform and Huffman storage.
  - Working-bytes and work limits apply to a decoder only once its per-format admission bound (a conservative pre-dispatch bound on peak live bytes and work units, with boundary tests, covering orientation and normalization) is specified in the reviewed W5 admission addendum. PNG's bound comes first (Section 7.2).
  - The bounded entry points (`decode-image`, and `thumbnail` in H3) fail closed: for a format without an admitted bound they return a typed `unsupported-budget` error before dispatch. Callers that accept raster-only limits use a separate, explicitly named entry point (`decode-image-raster-limits-only`) that states which limits do not apply.
  - JPEG orientation: the decoder receives `max(max-width, max-height)` as both dimension caps (pixel and byte caps unchanged) and is asked for the orientation without applying it; the post-orientation width, height, and normalized byte size are then checked against the limits, and only then is the transform applied. Test with caps 4000 wide and 3000 high: a stored 3000x4000 image with orientation 6 (rotated to 4000x3000) is accepted, and a stored 4000x3000 image with orientation 6 (rotated to 3000x4000) is rejected by the post-orientation check.
  - Decoded images map to frames as follows:
  - 8-bit gray, RGB, and RGBA in one `u8-vec`: zero-copy `gray8`, `rgb8`, `rgba8`.
  - 8-bit gray-alpha: expanded to `rgba8`.
  - 16-bit samples: converted to 8 bits with the existing rounding of [`image-to-8bit`](../lib/image.aln#L255) (`(v * 255 + 32895) >> 16`), then mapped as above.
  - JPEG CMYK and YCCK (the JPEG decoder returns both as `cmyk`): converted with the same conversion [`image-to-rgb`](../lib/image.aln#L285) uses (`image_ops/convert-to-rgb`), called after the caller-limit check rather than through `image-to-rgb`, whose fixed default limits would reject panoramas wider or taller than 16,384 pixels; then mapped as `rgb8`.
  - Before any conversion allocates, the normalized raster size is checked against the caller's limits and the 256 MiB single-vector ceiling.
  - Chunked images over 256 MiB: rejected with a size error.
  - Lossy or animated WebP: rejected until their decoders land (Section 4.5).
  - `media_frame/premultiply` is an explicit conversion for platforms that upload premultiplied pixels; it returns an `rgba8-premul` frame (Section 4.1), and the AlienTouch owner decides where to call it.
- **H2 camera presets (W5 addendum):** the versioned preset table (`none`, `warm-film`, `mono`, `vivid`, `vignette`); capture and display stay in AlienTouch.
- **H3 `media_decode/thumbnail` (W5):** decode, then area downscale. The whole call has one budget: admission, decode, and resize draw on the same work limit, and the decoded raster counts against the working-bytes limit while resize scratch is live. `thumbnail` fails closed like `decode-image`, and a regression test covers a call whose phases each fit but whose combination does not. Fused decode and downscale is limited to formats with a tested row producer and comes later.
- **H4 Wasm demo module:** a `wasm32-web` entry module for the playground. Its exported ABI (buffer ownership, stride, bounds checks, and error returns) and the hook itself are deferred together to the W6 addendum; the playground owner builds the page, camera permission flow, and assets.

## 6. Vector Strategy and Runtime Requests

### 6.1 What exists and what is missing

- Exists: `u8-vec` byte `ref` and `set`, `u8-vec-copy-str` (string into vector), `u8-vec-copy-str-2d` and `u8-vec-blit-2d` (strided 2D rectangle fills and blits), `bytes-from-tvec` (vector into string), `u8-vec-find`, `u8-vec-sum`; `bytes-u16-at` to `bytes-u56-at` and `bytes-u64-at` word loads on strings; `strbuf-push-u16!` to `strbuf-push-u64!` appends and `strbuf-push-backref!` (forward LZ77 copy); seeded CRC32C (`crc32c-str`, `crc32c-u8-vec`, `bytes-crc32c`).
- Missing: fixed-width loads and stores on `u8-vec`, `u8-vec` to `u8-vec` copy, fill, an IEEE CRC-32 builtin, and any byte-lane vector operation callable from library code. The auto-vectorizer covers `u8-vec` XOR, AND, and OR maps but not wrapping add, average, widening multiply-add, or shuffles ([AIR passes](AIR.md#10-passes)).
- Fixnums are 61-bit signed, so SWAR words carry at most 7 byte lanes (`bytes-u56-at`); this design uses 4 byte lanes (32-bit) for lane-wise math.

### 6.2 Requests R1 to R3 and R5 to R7 (scalar runtime additions)

- **R1 `u8-vec` word access:** little-endian `u16`, `u32`, and `u56` loads and stores, `u8-vec` to `u8-vec` copy, and fill.
  - Ranges: every load, store, copy, and fill checks `0 <= start <= len` and `0 <= count <= len - start` (with `count` the fixed width for loads and stores) before touching memory, for the source and the destination span alike, and never reads or writes outside them, including at tails. An empty span is a no-op; any failed check raises the standard index error before any byte changes.
  - Copy has memmove semantics (overlapping source and destination are allowed).
  - Acceptance tests cover negative counts, offsets at and past the end, overlap in both directions, and shared versus affine destinations.
  - Stores and fill update an affine `!u8-vec` in place and copy a shared one first, like `u8-vec-set`.
  - Expected benefit, to be measured: fewer calls and checks than one `u8-vec-set` per byte in row kernels (the optimizer already hoists some checks out of simple counted loops).
- **R2 IEEE CRC-32:** `crc32-ieee-str seed s off len` and `crc32-ieee-u8-vec seed v off len`, shaped like the CRC32C builtins, with pre- and post-inversion inside (seed 0 starts a stream) and errors for out-of-range spans. x86-64 uses `PCLMULQDQ` folding (the x86 `CRC32` instruction computes only CRC32C); AArch64 uses the ARMv8 `CRC32` instructions or `PMULL`; `wasm32` uses a table. Feature-gated with a scalar fallback.
- **R3 Adler-32:** `adler32-update adler s off len` over string and `u8-vec` slices, plus `adler32-combine adler1 adler2 len2`.
  - State: `(b << 16) | a`, initial value 1 (not 0, unlike the CRC seed). Update and combine accept only canonical states, with both `a` and `b` in `0..65520`; any other seed is an error. The empty-span identity test uses canonical states.
  - Update from state `(a, b)` over bytes `x_0..x_(n-1)`: `a' = a + sum(x_i)` and `b' = b + n * a + sum((n - i) * x_i)`, both modulo 65521. The implementation may reduce at any interval that keeps intermediates in range; results must equal this definition.
  - Combine follows zlib's `adler32_combine`: `adler2` is the checksum of the suffix computed from seed 1, and `len2` is the suffix length, which must be nonnegative (a negative length is an argument error, not zlib's `0xffffffff` sentinel). Tests: the empty span returns the input state, every split of a span combines to the whole, and a split with a nondefault prefix seed and a seed-1 suffix combines to the update of the whole from that prefix seed.
- **R5 worker-count control:** a way to cap the stock `pmap-vec` pool at a given number of workers for one process, so 1-core and 4-core runs are enforceable (Section 9.3).
- **R6 serial parallel primitives on `wasm32`:** Section 6.5.
- **R7 operation-scoped charged-capacity counter:** a test-only diagnostic mode that reports, for one operation, the high-water mark of the backing capacity (allocation size classes, including off-heap byte buffers) of objects that operation allocated and that were still reachable, separately from objects that already existed when it started (such as the resident input). A copying collector knows reachability only at a collection, so the runtime owners choose the mechanism (for example forced or very frequent collections in that mode). An unscoped or sampled reading is telemetry only.

### 6.3 Request R4 (generic byte-lane primitives)

Decision: R4 asks only for **general-purpose** span primitives; codec logic (Paeth, tetrahedral selection, YUV formulas, PNG and WebP control flow) stays in `lib/`. The compiler owners choose the mechanism (runtime leaf builtins, auto-vectorizer patterns, or both).

- Wrapping add and subtract of two byte spans.
- Floor average of two byte spans.
- Absolute difference and min and max of byte spans.
- 256-entry byte-table lookup over a span.
- Interleave and deinterleave of 2, 3, and 4 channels, and fixed byte swizzles (RGBA to BGRA).
- Widening multiply-accumulate of up to 4 byte spans by small signed constants with a rounding shift and saturation to bytes (YUV conversion, color matrices). The vertical resampling pass reads 16-bit intermediates, so it needs a separate wide-input primitive with enough accumulator width for the exact formulas of Section 4.6, and stays scalar until one passes parity.
- Horizontal weighted sums with per-output tap tables (resampling).

Every primitive has a pure Alien reference in `media_row`, a written specification, differential tests on all three targets, and a benchmark. Owners and decision points are tracked in Section 10.

### 6.4 Deflate hand-off

Decision: inflate and deflate performance work lives in the shared [`lib/deflate.aln`](../lib/deflate.aln), not in a private PNG inflater, so gzip, zip, and HTTP users benefit too. The module's designated owner (named on the coordination channel) authors any change to it in a separate, reviewed deflate addendum; this workstream supplies measurements, test vectors, and review. Until then PNG uses the current inflater unchanged.

Items proposed for the addendum:

- An optional exact initial output capacity for zlib decoding (PNG knows the scanline byte count), removing the 4 KiB growth copies.
- Adler-32 fused into the output loop, or R3.
- A multi-symbol literal table (two literals per lookup when both codes fit) and refill checked once per iteration.
- The incremental interface of Section 4.3.
- `strbuf-push-backref!` stays the match-copy primitive of the flat path; R1 does not replace it.
- Encoder work for G2 (hash-chain matching at level 6, lazy matching, Huffman cost estimation), measured after a profile shows where PNG encode time goes.
- Gates: every deflate, gzip, zip, and HTTP compression suite in every mode, and no regression on match-heavy, literal-heavy, tiny-block, and boundary workloads.

### 6.5 `wasm32` builds and the parallel pool

- **R6 & Wasm32 parity status (completed in W5/W6):** single-threaded serial lowering of pure `pmap-vec`, `pfold`, `par-let`, and `future` on `wasm32` landed in `931405f0d`. All 21 codec, R4, and media probes are promoted onto [`tests/media/wasm_parity_test.aln`](../tests/media/wasm_parity_test.aln) under the 256 MiB (`--wasm-max-pages 4096`) common resource envelope across all 4 `(wasm32-wasi | wasm32-web) x (simd | nosimd)` cells on pinned Node and Bun, `wasm-blocker` is retired, and the H4 zero-import camera demo (`examples/media/wasm_camera_demo.aln`) passes the 512 KiB size cap and 20-frame 1080p soak gate.
- Measured at design time (before R6 landed): any `wasm32-wasi` or `wasm32-web` program that imported `image` (and therefore `png`, `webp_lossless`, `jpeg`, `gif`, or `bmp`) failed to build with `unsupported on wasm32: syscall prlimit64`, even if it called no parallel code. An exported function that used `pmap-vec` (the resize strips in `image_ops`) pulled the native pool into the build; an uncalled private one did not.
- **R6 (preferred, compiler and runtime owners):** `pmap-vec`, `pfold`, `par-let`, and related primitives build on `wasm32` and run serially there, with identical results. Pruning unreferenced exports instead would cover every codec except JPEG, which calls `pmap-vec` on its decode path.
- **Fallback (owned files, its own reviewed addendum):** an import-graph split so that `wasm32` entry points never import a pool-using export, keeping every existing public signature and output byte unchanged on native targets. It enables only the codec entry points its addendum lists; the combined H1 dispatcher, which includes JPEG, stays blocked on `wasm32` until R6, unless that addendum defines a separate JPEG-free `wasm32` entry point.
- JPEG calls `pmap-vec` on its decode path (`jpeg_scan`, `jpeg_color`), so H1 with JPEG on `wasm32` needs R6; the fallback cannot cover it.
- Until R6 or the fallback lands, `wasm32` codec cells (PNG, WebP, `image`, H1) are blocked and make no claims. New media code stays buildable: `png_geom`, `media_geom`, `media_frame`, `media_row`, `media_lut`, `media_yuv`, `media_resize`, `media_filter`, and the serial `media_pipeline` import neither `image` nor any pool-using module; `Image` and `ImageLimits` conversions live in a separate bridge module, `media_image`, that `wasm32` entry points do not import. The `wasm32` build check that W1 installs covers each of them from the wave that lands it (`png_geom` in W2, the `media_*` modules in W5); a module already on its list that disappears or stops building fails the check.

## 7. Safety and Robustness

### 7.1 Totality

- Every public decoder and pipeline function returns a `Result` for every input of its declared types, provided allocations within the declared budgets succeed. A run that exhausts memory beyond those budgets is outside this model.
- Helper functions that trust their caller's spans are module-private (`def-`), or validate their spans when exported (for example `zlib-inflate-png`).
- Errors are checked in a fixed order (container, header, limits, data), so the same input always yields the same error.

### 7.2 Budgets

Every budget is checked before the allocation or work it bounds.

- **Input:** `max-input` bytes for codecs that take `CodecLimits`. PNG takes no input limit today; its input is a string the caller already holds, and W2 adds no new rejection.
- **Structure:** at most `max-blocks` RIFF chunks for WebP. PNG chunk count is at most `len / 12`, and each IDAT span costs a fixed small record.
- **Raster:** `ImageLimits` or `CodecLimits` dimensions, pixels, and bytes, as today.
- **Live memory (PNG decode and the camera pipeline):** this design fixes the accounting rules and the measurement; the exact admission formulas, which depend on allocation details that only the implementation pins down, belong to the reviewed W5 admission addendum. That addendum must:
  - Charge, per stage, everything simultaneously live: allocated capacities (not payloads; including minimum builder capacities and allocation size classes), scratch, metadata, Huffman tables and inflate workspace, and every list, vector, or substring a stage builds.
  - For PNG, treat the inflate route and the reconstruction route as independent choices; charge the span list and its reversed copy on both inflate routes, the packed span arrays through the large-route inflate and trailer check, the flat-to-page conversion whenever a one-shot inflate feeds page-based reconstruction, the Adam7 rows retained by the strip path (`sum over p = 0..5 of pass_height(p) * raw_row_bytes(pass_width(p))` plus per-row overhead), and live row scratch; any term left out because a reference is dropped needs that lifetime stated and tested.
  - For the pipeline, charge every stage's band-local buffers (converted source rows with their halos, and any stage output that is not in place), the LUT and gain tables, tap tables while workers read them, and the stock pool's result transfers at their backing size class; define the work units per sample of every stage.
  - Start from a count-only preflight that allocates nothing before the bound is checked.
  - Test rejection just below and acceptance at each computed bound, on tiny images, fragmented one-shot streams, flat-to-strip images, and the full G5 preset.
- **Measurement now (telemetry only):** for every fixture, hostile input, fragmented-IDAT stream, and flat-to-strip image, each in its own process with a fixed small `--gc-size` (for example 64 KiB), W1 and W2 record these values, with no memory-based rejection:
  - From `--gc-stats`: the live-byte field (`PEAK_LIVE` on x86-64, `LIVE_BYTES` on AArch64), which is the old-generation occupancy after the last collection (live old-generation bytes after a major collection, all occupied old-generation bytes including garbage after a minor one) and `0` when no collection ran, so it is neither a peak nor a lower bound; `ALLOC_BYTES`; and the collection count.
  - On Linux and Android, the raw process RSS high-water mark (`VmHWM`) and the `VmHWM` of a control run that loads the same input without decoding.
- **Showing a bound is conservative:** no RSS or GC reading can validate a live-byte bound (the copying collector briefly holds two copies of the old generation, RSS includes nurseries, stacks, and the input, and a difference of two high-water marks is not an upper bound). The W5 admission addendum therefore admits a bound only on its analytic argument from allocation sizes and overlapping lifetimes, and tests that accounting with capacity-aware instrumentation in the bench harness or explicit conservative bounds for components the harness cannot observe. An operation-scoped charged-capacity counter is requested from the runtime owners as R7. In the first media wave in which both R7 and admitted bounds exist, the bench harness validates every admitted bound against it on the fixtures, hostile inputs, and G5 frames, and from then on each new or changed bound is validated in the wave that introduces it; a bound the counter shows exceeded is revoked, so its format fails closed with `unsupported-budget`, until the bound is corrected and re-reviewed.
- **Admission work:** the W5 addendum also bounds the work of admission itself: a fixed amount of work is debited from the caller's work limit before each preflight step (for example per chunk header), and only the remainder passes to decoding and normalization, so a work limit too small even for admission fails during admission. Tested with a fragmented input.
- **Representation limits:** an `i64-vec` or a `vec` holds at most 33,554,432 elements, an `i32-vec` at most 134,217,724, and a `u8-vec` at most 256 MiB; a larger request traps. Every allocation whose size depends on the input (span arrays, inflate pages, row and pass buffers, strips) is checked against these limits first. On the large path, which packs the non-empty IDAT spans into arrays (empty IDAT chunks are not recorded), more than 33,554,432 non-empty spans then fail with a packed-span limit error instead of a trap. This is a documented divergence from libpng (Section 7.4), reachable through whole-file decoding only with inputs of at least 400 MB; the one-shot path joins spans instead of packing them and is unaffected, and direct callers of `zlib-inflate-png-slices` get the same check on the ranges it packs (Section 4.2).
- **Routing boundaries:** tests cover streams just below and above 64 MiB (inflate routing) and rasters just below and above 256 MiB (strip storage), checking the result and the error, not host out-of-memory behavior. These production-size tests are native-only and run in the full tier on native x86-64 (and on native AArch64 once that publication job exists); the fast tier and `qemu-aarch64` run the reduced-ceiling self-checks instead. A `wasm32` instance has at most 256 MiB of memory in total, including the runtime, heap, and static data. `wasm32` runs the same routing logic through reduced-ceiling tests (the routing thresholds passed as parameters of private helpers, reached through an exported self-check as in Section 4.2) and uses parity fixtures that fit the instance.
- **Work:** for whole-file decoding, linear, `<= c1 * input + c2 * output-cap` for constants derived analytically and recorded in the suite (every span there is backed by a chunk header in the file). For direct calls of `zlib-inflate-png-slices`, whose caller-supplied range list is independent of the input length, the bound is `<= c0 * ranges + c1 * tot-idat + c2 * expected`, charging every supplied range, empty ones included, plus the validated logical compressed length and the output cap. Table construction per DEFLATE block is bounded, and blocks are bounded by input size, so the work stays linear in the input without a block budget.
- **WebP and animation:** frame count, decoded and composited pixel totals, retained bytes (Section 4.5).
- **`.cube`:** at most `4096 + 104 * N^3` bytes and 32 MiB, `N <= 65`, exactly `N^3` data lines.

### 7.3 Fuzzing

- The existing 60,000-mutant GIF and WebP hostile coverage stays as is; new tiers add to it.
- **Presubmit tier** (in `make test`, under 60 seconds per codec): a fixed corpus plus 2,000 seeded mutants per codec.
- **Full tier** (before every codec wave lands, and on a schedule by this workstream): 100,000 mutants per codec.
- **Structure-aware mutations:** chunk splices and duplicates, length edits, CRC fix-ups so mutants reach pixel code, valid zlib headers with corrupted blocks, Huffman tables at their size limits, and every PNG color type, bit depth, filter, and interlace mode.
- **Each mutant checks (W1 onward):** no trap, a typed outcome (the error value or the decoded result), output dimensions within the raster limits, and completion under a per-process timeout and memory cap. The linear work bound of Section 7.2 is argued analytically; the shared inflater exposes no work count, so no counted check is claimed. Counted work arrives with the W5 admission addendum's work accounting (Section 7.2: preflight debits and the pre-dispatch decode and pipeline work bounds), without instrumenting the shared inflater; a per-decode count is claimed only if that addendum also specifies a decode-time fuel. Until then any partial counter (for example chunk counts) is labeled partial. Seeds are recorded, and failing inputs are minimized into regression cases in the family suites.

### 7.4 Differential oracles

- libpng, Wuffs, libwebp, and libyuv arms run in the benchmark suite, the oracle evidence jobs (Section 9.5), and an opt-in `--oracles` test mode, never in the required offline tests, which check checked-in golden vectors instead. When absent they print `[SKIP]`.
- Outcomes are classified as both-accept (pixels must match), both-reject, or a listed divergence. Known divergences include Alien rejecting ancillary-chunk CRC errors that libpng only warns about, Alien rejecting data after `IEND`, Alien rejecting palette indices at or above the palette length (libpng's outcome depends on its configuration; each fixture records the outcome under the timed expand-to-RGB configuration and, separately, an unexpanded diagnostic configuration), libpng rejecting chunk names with a lowercase reserved letter (which Alien accepts for unknown ancillary chunks), libpng accepting some zlib errors found after the last row and extra bytes after the zlib trailer (Alien rejects both), and the packed-span limit error of Section 7.2. Each divergence fixture records the observed outcome under the API-default and the strict libpng tracks. The packed-span limit divergence is W2-only: the W1 build has no guard and traps on it, so W1 records it as a known baseline defect outside the required parity corpus (never as a rejection), and W2 activates its reduced-ceiling regression and requires the typed rejection.
- Two further listed divergences, each with its own fixtures:
  - **tRNS key masking (both accept, pixels differ):** for gray and truecolor images libpng masks each tRNS key to the low bit-depth bits before matching (gray8 key 300 matches sample 44), while Alien compares at full 16-bit precision (key 300 matches nothing). Pixels differ only when a key exceeds `2^bd - 1`. These fixtures stay out of scored parity, and Alien's comparison is unchanged; matching libpng's masking would change output, so it would be a separate reviewed change outside W2's identical-output gate.
  - **Ancillary chunks Alien rejects and libpng ignores:** the per-chunk cases of Section 2.1 (`gAMA`: misplaced, duplicated, or wrong length; `sRGB`: those plus an intent above 3; `tRNS`: those plus forbidden for the color type), which libpng skips with a benign warning or silently (Section 2.1); a diagnostic track that passes an info object to `png_read_end` is recorded separately from the timed arm. Fixtures include `gAMA` after `PLTE`, a palette `tRNS` longer than the palette, a 3-byte `tRNS` on a gray image, a `tRNS` on an RGBA image, and an `sRGB` rendering intent of 4.
- Arms: PNG accept and reject outcomes are classified against libpng. Wuffs pixels must equal libpng's byte for byte on the scored fixtures. On diagnostic fixtures and mutants, three-way acceptance does not imply equal pixels (for example Wuffs zeroes the RGB of pixels that tRNS makes fully transparent, which Alien and libpng keep), so the manifest records Wuffs's expected bytes per fixture, each Wuffs class has a decidable membership predicate for mutants (for example "the image has a `tRNS` chunk") or a documented Wuffs-only normalization (RGB set to zero where alpha is 0) applied before comparing, and listed Alien and libpng pixel divergences never require three-way equality. Wuffs classes must be disjoint, and the manifest loader rejects any overlap. Mutants that match a predicate-only class are excluded from the Wuffs pixel comparison (their accept and reject outcomes are still recorded), and mutants in a normalization class are compared with libpng after the normalization. A Wuffs-only pixel mismatch outside every class fails the oracle job. Wuffs's own accept and reject splits (it stops before `IEND`) are recorded, not classified. WebP outcomes are classified against libwebp.
- The W1 oracle job enumerates the complete divergence list on its fixtures and mutants before any gate cites the oracle. The list is a checked-in manifest under `bench/media/` (each class with its fixtures and expected per-arm outcomes), and every result in `results.json` records its class. From then on, any unlisted both-accept pixel mismatch or accept or reject split fails the oracle job; a new class found later (for example by full-tier mutants) is added only in a reviewed change that includes its fixture, before the failing job is re-run.
- Every encoder output is decoded by the other library and compared with the original raster.

### 7.5 Test runner contract

- Regression cases for existing modules go into their family suites (`png`, `image`, `image_scale`, `gif_webp`, `gif_webp_hostile`), which `tests/run_pkg_test.aln` already runs.
- New suites live in `tests/media/*_test.aln` and run only through one executable runner, `tests/media/run_media_tests.aln`, reached three ways that each run the suites once:
  - `make test` and the test part of `make check`: through the package-job manifest that `alien-runner` uses (`tools/xa_run_tests_lib.aln`), with a new `media` selector job, run in the fast tier.
  - `make test-lib` and `make test-lib-fast`: through a new `media` section in `tests/run_pkg_test.aln`, added to both its single-selector and its parallel `all` dispatch lists.
  - `make test-media`: the runner directly, with `MEDIA_TIER=full` selecting the full tier.
- The fast tier is the default everywhere; the full tier runs before each codec wave lands and on the workstream's schedule.
- Chart freshness (`gen_charts.aln --check`) is active from W1. The extraction freshness check (Section 8.1) becomes active in W2, in the same change that adds the registration and the generated file; from then on, a missing input fails it. It needs `alien-lean`, which `make test`, `make check`, and `make test-media` build first. `make test-lib` does not build it, so there the check reports `[SKIP]` and the run reports `PASSED-WITH-SKIPS`.
- Formatting: every wave that adds `.aln` files under `tests/media/`, `bench/media/`, or `bench/verify/media/` also adds them to the formatter manifests in `tools/xa_run_tests_lib.aln`, so the consolidated `alien-fmt --check` job covers them (an announced shared edit).
- W1 verifies from a clean checkout that a failing media suite or a stale chart fails `make test`.
- The runner uses `sh/run-parallel` with an isolated temp directory per suite, has `--fast` (presubmit) and `--full` tiers, passes every child `[SKIP]` line through and reports `PASSED-WITH-SKIPS`, and fails on a missing or wrong `ALL_TESTS_PASSED`-style marker even when the process exit code is 0.
- Oracle arms and network fetches never run in the required offline tiers; they run under `--oracles` and in the oracle evidence jobs (Section 9.5). The offline tiers check the golden vectors instead.

## 8. Formal Verification Plan

### 8.1 Mechanism

- **Extraction:** proofs cover `_typed` code that `alien-lean` extracts from pure integer shards: `lib/png_geom.aln` (scanline arithmetic, Adam7 geometry and scatter indices, Paeth) and `lib/media_geom.aln` (raster limit arithmetic, frame plane spans, resampling taps, LUT positions and weights, YUV formulas). These shards use no `f64` and no builtins that `alien-lean` rejects.
- **Connection to shipped code:** each obligation names its extracted root and the shipped caller that must use it. `png-expected-bytes` and the Adam7 helpers move into `png_geom` and are called by `png_filter`; the integer core of `image-check-dims` moves into `media_geom` and `image-check-dims` delegates to it (its signature and results are unchanged); `frame-make` and every kernel's row addressing call the `media_geom` span helpers. A test asserts each caller still calls the extracted root.
- **Fixnum model:** the 61-bit wrapping model of `alien-lean` (`aFxWrap`), with in-range side conditions discharged as in existing extracted proofs.
- **Files:** `bench/verify/media/MediaExtracted.lean` (generated) and `bench/verify/media/MediaProofs.lean` (theorems, every public theorem under `#print axioms`, `0 sorry`, Init-only).
- **Wiring:** both Lean files are named in the `Makefile` `MEDIA_LEAN_FILES` list (checked for existence by `verify-domains`, and the reference the Lean-wiring scan of `check-test-hygiene.aln` requires for a new `bench/verify/` subdirectory). Only `MediaProofs.lean` is appended to `VERIFY_DOMAIN_FILES`, so `make verify-domains`, `make verify`, and `make check` run it through `run_verify.aln --verify-acr-file`; the generated `MediaExtracted.lean` it imports is registered in `run_verify.aln` (module, sources, and roots), as the AlienDB extracted bridge is, with its own regeneration selector, so the registration does not add media files to the write set of `make crypto-extract`; the media theorem names are registered with `run_verify.aln`'s required-theorem check (as for the Wave 6, Wave 7.5, and touch proofs), so a deleted theorem fails `make verify-domains`, `make verify`, and `make check` alike; `check-media-extraction.aln` checks the same list in the media runner.
- **Freshness:** `bench/verify/media/check-media-extraction.aln --check` re-extracts from the shipped sources and fails on any byte difference. It needs `alien-lean` but not `lean`, and runs in the `tests/media/` runner, so `make test` and `make check` both reach it. Negative tests: a stale extraction must fail the media runner, and a removed theorem must fail a standalone `make verify-domains`.
- **Staging:** W1 runs a scratch-only spike (P1 extracted and proved end to end) and lands no proof files. W2 lands `png_geom`, the registration of its roots in `run_verify.aln`, `MediaProofs.lean` with P1 to P3, the theorem manifest, and the inventory entry in `docs/verification-and-security.md`. W5 adds the `media_geom` roots, P4 to P8, and the matching manifest and inventory updates.

### 8.2 Obligations

- **P1 scanline bytes:** for valid color type and bit depth, `1 <= w, h <= 2^31 - 1`, and interlace 0 or 1, the result equals the specification's byte count when it is at most 2 GiB, and `-1` otherwise, with no intermediate wrap; for every other input the result is `-1`.
- **P2 Adam7:** every pixel `(x, y)` of a `w` by `h` image belongs to exactly one pass, its pass coordinates are in range and map back to `(x, y)`, and for the output bytes per pixel `out_bpp` (after palette, tRNS, and gray expansion) the destination span `[((y0 + py * dy) * w + (x0 + px * dx)) * out_bpp, + out_bpp)` lies inside the `w * h * out_bpp` raster. This covers the contiguous output path; the strip-relative offsets of the over-256-MiB path are tested, not proved.
- **P3 Paeth:** the compare-and-select predictor equals the specification's predictor for every `a`, `b`, `c` in `0..255` (the scalar selector; SWAR variants are tested, not proved).
- **P4 raster bound:** a successful `image-check-dims` implies each dimension, the pixel count (`width * height <= max-pixels`), and the raster byte count are within the limits.
- **P5 resampling taps:** every tap index is in `0..n-1`; bilinear weights are in `0..2^14` and sum to exactly `2^14`; area overlaps are integers in `0..n_dst` that sum to exactly `n_src`; and accumulators stay within the fixnum range.
- **P6 frame bounds:** for a frame accepted by `frame-make`, the row span that the `media_geom` row helper returns for every row of every plane lies inside its buffer. Word-wide accesses inside a row span and their tails are tested, not proved.
- **P7 YUV (Alien reference mode only):** for every 8-bit input, intermediates stay in range, outputs are in `0..255`, and the result is within 1 of the exact rational BT.601 or BT.709 value clamped to `0..255` (an independent specification).
- **P8 3D LUT:** for every `N` in `2..65`, indices are in `0..N-2`, fractions in `0..256`, the four weights are non-negative and sum to 256, an identity table returns its input exactly, and interpolating any table built from an affine function whose values stay in `0..255` over the whole cube (lattice entries rounded to Q8 without clipping) returns that function within 1. Tables whose imported values were clamped are tested against interpolation of their stored entries instead.

### 8.3 Not proved

Parser control flow, inflate and Huffman decoding, unfiltering loops, VP8L and VP8 decoding, SWAR identities, runtime primitives, vector dispatch, allocation, and collection. These are covered by differential oracles, fuzzing, unit tests, and the owners' runtime verification.

## 9. Benchmark Suite (`bench/media/`)

### 9.1 Runner

- `bench/media/run.aln`, an executable Alien script modeled on [`bench/gif_webp/run.aln`](../bench/gif_webp/run.aln): preflight with `[SKIP]` for every missing tool, round rotation of arm order, raw per-repetition samples, medians, and min-to-max ranges.
- **Sources:** a fetch step downloads each library once at a pinned tag or commit, verifies its SHA-256, and builds it in a scratch directory (or uses `ALIEN_MEDIA_DEPS_DIR`). Offline without an override, the C arms print `[SKIP]`. Library sources are never vendored.
- **Sanitizers:** before timing, the native libraries and harnesses are built together with AddressSanitizer and UndefinedBehaviorSanitizer and run on the input set of the oracle evidence jobs (Section 9.5): every scored workload, every divergence fixture, and the presubmit mutant subset; any report fails the run. The timed build is separate. `wasm32` arms are checked for parity only, not sanitized.
- **Oracle harness limits:** every oracle harness applies Alien's effective raster limits as explicit checks of width, height, pixel count, and transformed raster bytes before the decoder allocates anything sized by them.
  - libpng: after `png_read_info` and before `png_read_update_info` (which allocates row buffers), the checked output size is computed from `IHDR`, the parsed transform-relevant metadata (for example whether a valid `tRNS` turns RGB into RGBA), and the arm's selected transforms; after the update, the harness asserts that libpng's row size equals the prediction. A boundary test uses otherwise identical RGB8 files with and without `tRNS`.
  - Wuffs: from the decoded image configuration before the pixel buffer is allocated, and its `workbuf_len` is checked against the scratch cap before the work buffer is allocated.
  - libwebp: from the configuration that `WebPGetFeatures` fills into an initialized `WebPDecoderConfig`, before decoding with the allocating `WebPDecode` (`MODE_RGBA`, library-owned output), whose `VP8StatusCode` is kept for classification (the scratch baseline's `WebPDecodeRGBA` returns only a pointer and stays labeled as such); the arm is built with `WEBP_MAX_ALLOCABLE_MEMORY` below the sanitizer `max_allocation_size_mb`, because its internal scratch (Huffman tables, transform images, the ARGB cache) has no runtime cap.
  - Scratch and configuration parsing are capped independently (for libpng, `png_set_user_limits`, `png_set_chunk_malloc_max`, and `png_set_chunk_cache_max`), under an aggregate scratch bound derived conservatively from the pinned settings and each decoder's workspace. Each scratch cap, including `WEBP_MAX_ALLOCABLE_MEMORY`, is at or above the largest single allocation an in-limit image needs (for example `4 * (pixels + 17 * width)` bytes for the libwebp ARGB cache and `height * (1 + bytes_per_row)` for the Wuffs work buffer) and below `max_allocation_size_mb`, whose margin over `max-bytes` is therefore at least `68 * max-width` and at least `max-height` bytes, so an in-limit image never lands in the scratch-limit class.
  - Outcome classes stay distinct: an over-limit image is a deterministic limit rejection (classified as both-reject when Alien also rejects it on limits); a deliberate scratch-cap refusal, identified only by a positive cap signal (below), is a deterministic scratch-limit rejection in its own divergence class; an actual allocation failure is a harness failure (below). libpng's intentional metadata skips under its chunk caps remain normal API behavior: with benign errors downgraded to warnings on read (the pinned default; neither libpng track calls `png_set_benign_errors`), every libpng chunk-cap refusal is a warning and the decode continues (in 1.6.59 the capped chunks are all ancillary, and `IDAT` reads are clamped to the cap rather than refused), so a successful decode with a cap warning is the API outcome, its pixels are still compared, and the skip is recorded as a diagnostic, never as a scratch-limit refusal. libpng's user width and height limits, set to Alien's limits, emit an "exceeds user limit" warning followed by the fatal `IHDR` error, which together are a limit rejection.
  - Because a decoder's public status cannot tell a cap refusal from a real allocator failure (libwebp takes the same error path for both, and libpng can warn and still succeed after a failed metadata allocation), the unsanitized arms, where a NULL return is not an abort, carry an independent allocation-failure signal that works with both the ELF and the Mach-O linkers (so on the macOS publication platform too), at the cost of one comparison per allocation call:
    - libpng: allocator callbacks through `png_create_read_struct_2`, which also cover zlib's allocations through libpng's `png_zalloc`.
    - libwebp: the harness builds the pinned CMake static libraries; the decode oracle arms link the decoder-only `libwebpdecoder.a`, and the encode arms link `libwebp.a` and `libsharpyuv.a`. In both, every libwebp heap allocation goes through `WebPSafeMalloc` and `WebPSafeCalloc` in `src/utils/utils.c` (on the scratch build, `nm` shows `utils.c.o` as the only object in either archive that references `malloc` or `calloc`). The harness build applies one small reviewed patch to that file, recorded by digest in `results.json`, that routes its `malloc` and `calloc` through recording functions (which call the standard allocator, so ASan's interception stays intact) and calls a recording hook with the requested size whenever the `WEBP_MAX_ALLOCABLE_MEMORY` check refuses a request; the hook runs only on the refusal path. A build step checks with `nm`, over exactly the library objects each arm links, that the patched `utils.c` object references only the recording functions and that no other object references `malloc`, `calloc`, or `realloc`, with one documented exception: `libsharpyuv.a` (`sharpyuv.c`) allocates directly and is linked only into the encode arms, where only lossy RGB-to-YUV conversion with sharp YUV enabled reaches it, which no scored or oracle arm uses; an arm that enables it needs its own instrumentation first.
    - libpng: the harness's error and warning callbacks (`png_set_error_fn`) record diagnostics, kept separate as warnings and the fatal error. Generic out-of-memory text is never a cap signal, because a cap refusal and a real allocator NULL produce the same message.
    - Diagnostics are bounded and source-tagged, because libpng's caps do not bound its warning count: the fatal message is kept, warnings are counted per tag (user limit, chunk cap, other), the first 16 warnings are kept as examples, and the number omitted is reported. This fixed-size storage is part of the aggregate scratch bound. A warning is tagged "user limit" when it matches libpng's "exceeds user limit" text, and "chunk cap" when it is "length exceeds libpng limit" or "out of memory" with no recorded allocator NULL; tags are diagnostics only, never classification signals, except that step 3 below uses the user-limit tag. A test feeds a warning-heavy input (for example 4,096 zero-length `gAMA` chunks, which libpng warns about and decodes) and expects the libpng arm to return its raster with bounded diagnostics, and the outcome to be classified normally (here the listed ancillary divergence, since Alien rejects the first `gAMA` for its invalid length); a both-accept companion (4,096 zero-length `pHYs` chunks, which Alien skips and libpng warns about) must reach pixel comparison.
    - Wuffs's decode path allocates nothing: the harness allocates the decoder, the work buffer, and the pixels itself (never through the `wuffs_*__alloc` helpers, which call `calloc`) and checks those returns.
    - The hooks are compiled into both the sanitized and the unsanitized builds; in the sanitized build a real allocator failure aborts before a hook sees a NULL, so the recorded signal matters in the unsanitized build. Only a NULL return from a nonzero-size request counts (`malloc(0)` and `calloc(0, n)` may legally return NULL). The chosen path is exercised on macOS before its first published results.
    - Classification precedence:
      1. An allocator abort or a recorded allocator NULL return is a harness failure, whatever the decoder reports.
      2. Otherwise a successful decode is the API outcome.
      3. Otherwise a harness preflight rejection or a decoder limit rejection (for libpng, the recorded "exceeds user limit" warning followed by the fatal `IHDR` error) is a limit rejection.
      4. Otherwise a failed decode with a positive cap signal (the libwebp refusal hook fired, or the harness's own Wuffs `workbuf_len` check refused) is a scratch-limit refusal, whatever status it surfaces as (libwebp can report a refused Huffman-table allocation as `VP8_STATUS_BITSTREAM_ERROR`).
      5. Otherwise a failed decode whose terminal status (the libwebp `VP8StatusCode`, the Wuffs status, or the fatal libpng `error_fn` message) reports out-of-memory is an unexplained out-of-memory and a harness failure. Recorded warnings never trigger this clause.
      6. Anything else is the decoder's ordinary rejection.
    - Classifier tests: an out-of-memory terminal status with neither signal expects a harness failure, and a mixed case (a libpng chunk-cap warning followed by a fatal data error) expects an ordinary rejection.
  - Fault tests, compiled only into fault-test builds and never into scored builds, check that each path is reached: a cap refusal (a libwebp fault build with a lower test-only `WEBP_MAX_ALLOCABLE_MEMORY` and a fixture whose output buffer and every earlier allocation fit under it while its ARGB cache does not, for example 512x512 under 1 MiB: the 1,048,576-byte output is accepted and the 1,083,392-byte cache refused; the refusal hook must record that size, no such request may reach the allocator, and the same fixture must decode with the normal cap); a libpng chunk-cap skip (a lower `png_set_chunk_malloc_max` on a fixture with a large `zTXt` or `iCCP`, expecting the warning, no recorded NULL, a successful decode classified as the API outcome, and pixels equal to the normal-cap run and to Alien's); an injected NULL from the libwebp recording hook inside `WebPSafeMalloc`, expecting a harness failure rather than a cap refusal; a warning-only libpng failure (an injected NULL from the callback on a metadata allocation such as `zTXt` decompression in the unsanitized build, expecting a harness failure although decoding succeeds); and an allocator abort (a sanitized subprocess forced to request more than `max_allocation_size_mb`, whose abort the parent must classify as a harness failure).
- **Allocation failures:** sanitized arms keep ASan's default `allocator_may_return_null=0` and set `max_allocation_size_mb` to `max-bytes` plus the margin above, so a real allocator failure or an oversized request aborts instead of reaching a library path that would downgrade it to a warning or a decode error, while every deliberate cap (the libpng chunk caps, the Wuffs `workbuf_len` check, and libwebp's `WEBP_MAX_ALLOCABLE_MEMORY` check) refuses before calling the allocator and returns cleanly. The process memory cap is at least the resident input plus `max-bytes` of output plus the aggregate scratch bound plus the recorded sanitizer overhead. An allocator abort, a recorded NULL return, or an out-of-memory kill despite the limit checks is a harness failure that fails the oracle job, never a codec rejection.
- **Oracle defects:** a reproducible sanitizer report, crash, or timeout inside a pinned upstream library is triaged in a reviewed change that adds an entry to the oracle-defect list: the affected arm, the pinned library version, the exact input SHA-256, and the report signature. Listed inputs are not run through that arm (sanitized or timed) at that version; Alien's totality checks and every other arm still run on them, the exclusion never counts as a parity pass, and a version bump re-tests the entry. The defect is reported upstream.
- **Buffers:** every harness-owned fixed-size raster destination is sized to its exact output (the scratch baseline corrected only the fresh-allocation box buffer); variable-length compressed outputs keep their normal allocation and growth inside the common timer.
- **Checks:** every arm's return values are checked, every scored decode is compared across arms (bytes, dimensions, channels, and depth), and every scored encoder output is cross-decoded. Explicit fixtures cover the CRC, Adler-32, `IEND`, and trailing-data divergences of Section 7.4. Camera stages are checked against their integer specifications (Section 4.6) before any timing.

### 9.2 Fixtures

- Generated from repository files at a pinned commit, each recorded by SHA-256 in `results.json`, so later changes to the AlienTouch captures or the JPEG decoder cannot change them silently.
- Scored set: the authoritative per-wave list in Section 10.2 (W1 defines the first one).
- Report-only set: 32x32 to 256x256 icons, 16-bit RGB and RGBA, gray with alpha, tRNS, 1, 2, and 4-bit images, palette Adam7, and PNG files re-encoded with other filter strategies and with many small IDAT chunks.
- Acceptance set (checked for identical accept or reject decisions and pixels, not timed): zlib streams with one stored block per row, a sync flush per row, empty stored blocks, and 1 MiB of IDAT for a 1x1 image built from valid extra DEFLATE blocks inside the stream. Bytes after the zlib trailer inside the last IDAT are a separate known-divergence fixture (libpng warns "Extra compressed data"; Alien rejects), with per-track expectations.

### 9.3 Run contract per platform

- **Linux x86-64 and AArch64:** `taskset` pinning; published only when the 1-minute load average is below `0.10 *` online CPUs and the coefficient of variation of the repetitions is below `3%`.
- **macOS on Apple Silicon:** no core pinning exists, so runs use the default scheduler at user-interactive priority, after 10 seconds of warm-up. Results are published only with at least 5 rounds and a coefficient of variation below `3%`; otherwise they are labeled noisy. G1 to G4 are single-thread; G5 runs here are exploratory (Section 4.6).
- **Android AArch64:** performance cores selected with `taskset` when the device allows it, otherwise unpinned and labeled.
- **`wasm32`:** Node and Bun versions pinned and reported separately; `wasm32-wasi` and `wasm32-web` reported separately. Input and output buffers are resident in linear memory before timing, memory is pre-grown, and the timed region is the exported call only, after warm-up calls that cover tier-up. Instantiation is a separate metric. C arms are compiled for `wasm32` with SIMD128 enabled when a pinned WASI toolchain is installed (otherwise `[SKIP]`), and each library's observed SIMD dispatch is recorded.
- **`qemu-aarch64`:** correctness only, never timings.
- **Native decode timing boundary:** from resident compressed input to a resident decoded raster, including in every arm the configuration read, the limit checks, every output allocation, the decode, and any output adapter, and excluding file I/O. libpng: read-struct creation, `png_read_info`, the preflight, `png_read_update_info`, the raster and row-pointer allocations, `png_read_image`, `png_read_end`, and teardown (`png_destroy_read_struct` and the row-pointer table). Wuffs: decoder allocation, the configuration decode, the checks, the work and pixel buffer allocations, the frame decode, and the decoder and work-buffer release. libwebp: `WebPGetFeatures`, the checks, and the allocating `WebPDecode`, which frees its own scratch. Alien: the whole decode call, including any collection during it. Releasing the output raster is excluded from every C arm. The scratch baseline arms also allocated their outputs inside the timer (its libwebp arm used `WebPDecodeRGBA`). A prevalidated or reused-destination track is reported separately and never used for the allocating decode score.
- **G5 frame timing:** from a resident NV21 frame in a `u8-vec` to a resident RGBA preview, including every allocation and collection, excluding capture and display. 60 warm-up frames, then 600 measured frames of a moving sequence, reporting p50, p99, frames exceeding 16.6 ms (a paced run would be needed to count dropped frames), bytes allocated per frame, and the observed thread count, after 10 seconds of sustained load.
  - An eligible G5 run needs a native AArch64 device, one of the two tracks of Section 4.6 (a 4-CPU affinity restriction with the stock executor, or the R5 thread cap), and a stable thermal state: the median of the last 100 frames within `5%` of the first 100.
  - Until such a device is attached, G5 numbers are labeled exploratory.

### 9.4 Results, charts, and related suites

- `bench/media/results.json` records every sample, library versions and digests, compiler flags, CPU model, load, and fixture hashes.
- `bench/media/gen_charts.aln` renders Light and Dark `width="390"` SVG cards under `docs/assets/bench/media/` that meet the mobile rendered-pixel floor, plus the `BENCH:MEDIA` block in `docs/benchmarks.md`. Its `--check` mode reads only the checked-in `results.json`, never fetches or re-times, and runs in the media test runner.
- [`bench/gif_webp/`](../bench/gif_webp/README.md) keeps its hand-written C baseline; `bench/media/` is the source for libwebp comparisons, and both are refreshed in any wave that changes VP8L.
- Each wave also runs the downstream suites of Section 0 (JPEG, GIF, BMP, vision, raster, raytrace, QR, and browser decode).

### 9.5 Release matrix (G7)

- **Required merge jobs** (a wave cannot land if one is missing or fails): x86-64 Linux at `-O1`, `-O2`, and `GC64K`; AArch64 `-O2` correctness under `qemu-aarch64` or native; and `wasm32-wasi` and `wasm32-web` builds with and without SIMD128, run under the pinned Node and Bun, for every module that builds for `wasm32` (Section 6.5): the new pool-free media modules always, and the codecs once R6 or the fallback lands. Before the codec cells are enabled, the suite defines the common resource envelope (inputs and outputs that fit a 256 MiB instance with its runtime and scratch); a fixture outside it is a listed platform exclusion, never a passing parity result. Each compares output bytes, image metadata (dimensions, channels, depth, color space), and typed error values against the x86-64 `-O2` result (for `wasm32`, the x86-64 serial-executor result). A W1 check builds every module the `wasm32` jobs claim, so the set cannot shrink silently.
- **Publication jobs** (needed before a platform's numbers or goals are claimed, not to merge): native AArch64 on Apple Silicon macOS, native Android AArch64, and the eligible G5 device. `qemu-aarch64` cannot stand in for a native platform.
- **Oracle evidence jobs** (required for every wave whose gate cites an oracle or sanitizer, including W1, W2, W5, and any wave that changes codec output): the pinned native C arms and the sanitizer build of Section 9.1, with results and library digests recorded in `results.json`. Besides the scored workloads, the sanitized oracle arms run every checked-in divergence fixture and a bounded, seeded mutant subset (the presubmit-tier mutants), because those inputs establish the divergence manifest; a sanitizer report, crash, or timeout in an oracle arm fails the oracle job and is never counted as a codec rejection. The full 100,000-mutant tier need not run under sanitizers. A `[SKIP]` here fails the wave.
- **Golden vectors:** the required offline suites guard oracle parity without the C arms through a checked-in golden set of at most 1 MiB under `tests/data/media/`:
  - Small and cropped PNG and VP8L files written by libpng and libwebp, covering every PNG color type, bit depth, filter, and interlace mode and every VP8L transform and color-cache case, each with its oracle decode hash.
  - For the libyuv-compatible YUV mode: the test regenerates in Alien every Y, U, V triple on a grid of every 4th value per channel plus the extremes 0 and 255 (`65^3` triples), and the golden set stores only the SHA-256 of libyuv's C-path RGBA output for that grid, plus a small checked-in NV21 frame (64x48) with its RGBA output hash.
  - The large scored fixtures stay bench-only and are regenerated with the C arms.
- **Optional local jobs:** ad hoc oracle and sanitizer runs on developer machines.
- A `[SKIP]` in a required job fails the wave; a `[SKIP]` in a publication job means that platform's claims stay unmade.

## 10. Wave Plan

Every wave passes `alien-fmt --check`, Phase 0 size lint, `make check-test-hygiene`, its suites on the release matrix, the downstream suites, `sync-doc-links --check`, chart `--check`, a scan for private identifiers, and an independent adversarial review with zero critical, high, or medium findings.

### 10.1 Phase budgets for G1

These are directional estimates from the scratch phase loops of Section 2.3. W1 replaces them with standalone stage microbenchmarks on matched before and after builds: the inflate entry point (including Adler-32 and its output allocation) and the pixel reconstruction entry point (unfiltering, expansion, and raster allocation), next to the whole decode, with the difference reported as unassigned time. An isolated CRC timing over the file is a separate diagnostic, and allocation and collection are not separated from the stages that incur them. W1 freezes the phase metric and its noise rule before W2 starts. With today's inflate and CRC, libpng is matched when the remainder falls to the following budgets (libpng's decode minus Alien's inflate, CRC, and join, from unrounded medians):

- photo 1080p: `8.5 ms` (from `50.0 ms`, `5.9x` faster).
- sticker: `3.7 ms` (from `16.5 ms`, `4.5x` faster).
- ui RGBA8: `3.07 ms` (from `5.07 ms`, `1.65x` faster).
- photo 12 MP: `42.9 ms` (from `328.8 ms`, `7.7x` faster). In practice this needs the inflate hand-off and R2.

### 10.2 Waves

1. **W1 benchmarks, tests, proof spike.**
   - Delivers: `bench/media/` (all arms, fixtures, results, charts), phase timing that keeps the decoder pure (the harness, which has `!io`, derives the ordered IDAT spans and the `PngSpec` with its own chunk walk, times the existing exported stage functions [`zlib-inflate-png-slices`](../lib/png_zlib.aln#L1403) and [`png-decode-pixels-str`](../lib/png_filter.aln#L901) as standalone microbenchmarks on those inputs, and checks that their composition reproduces the whole decode byte for byte; the difference from the whole decode is reported as unassigned time; whole-decode merge comparisons always use the uninstrumented decode entry point; input validation for these exports is W2 work, Section 4.2), the `tests/media/` runner and its wiring, the P1 extraction spike (scratch-only, no committed Lean file; its result is recorded in the W1 review), x86-64 baselines, AArch64 baselines, and `wasm32` baselines for every scored workload that builds there (none of the existing codecs until R6 or the Section 6.5 fallback lands).
   - Shared edits (announced first): `Makefile` (`test-media`, `bench-media`), the `media` section of `tests/run_pkg_test.aln`, the `media` job and formatter-manifest entries in `tools/xa_run_tests_lib.aln`, the `tests/media/` scan in `check-test-hygiene.aln`, the `docs/cli-and-tooling.md` entries for the new targets, and the generated `BENCH:MEDIA` block in `docs/benchmarks.md`.
   - Scored in W1 (parity required, decode rows timed at the native decode timing boundary of Section 9.3), the authoritative list until a later wave extends it: PNG decode (Alien, libpng, Wuffs) on the eight rows of Section 2.2, PNG encode (Alien, libpng) on the four rows of Section 2.4, VP8L decode (Alien, libwebp) on the three decode rows of Section 2.5, and VP8L encode (Alien, libwebp lossless presets 0 and 6, each with `exact = 1` set and recorded, since `WebPConfigLosslessPreset` leaves `exact` at 0 and would zero the RGB of fully transparent pixels) on its three fixtures, with round trips compared against the original RGBA bytes, including RGB under zero alpha. The W1 manifest freezes each row's fixture ID and SHA-256, and every row has one vote in any aggregate; a missing or noisy row makes a gate incomplete instead of shrinking its denominator. Reference-only until their Alien implementation and oracle exist: VP8 lossy decode (W8) and the camera rows (W5).
   - `wasm32` build and parity check: W1 installed the initial `wasm32-wasi` and `wasm32-web` check; following R6 (`931405f0d`) and the W5/W6 addenda, all 21 codec, R4, and media probes plus the H4 zero-import camera demo are promoted onto [`tests/media/wasm_parity_test.aln`](../tests/media/wasm_parity_test.aln) under the 256 MiB (`--wasm-max-pages 4096`) envelope on pinned Node and Bun, and `wasm-blocker` is retired.
   - Merge gate: the suite runs end to end with every check of Section 9.1 on the W1 scored set.
   - If AArch64 hardware is unavailable, W1 lands in two parts and AArch64 targets wait for the second part.
2. **W2 PNG decode P1.**
   - Delivers: Section 4.2, `png_geom` with P1 to P3, regression and hostile cases.
   - Shared edits (announced first): `VERIFY_DOMAIN_FILES` and `MEDIA_LEAN_FILES` in `Makefile`, the media registration, regeneration selector, `--crypto-extract` exclusion, and stale-hint change in `run_verify.aln`, the proof inventory in `docs/verification-and-security.md`, and the theorem-count sync of `AGENTS.md` rule 2 (every file that cites the public or total theorem counts).
   - Merge gate (performance measured under the x86-64 Linux publication rules of Section 9.3): identical output and identical accept or reject decisions on every fixture and mutant, except that inputs routed to the packed (large) inflater with more than 33,554,432 non-empty IDAT spans now return the packed-span limit error (Section 7.2) instead of trapping (over-count inputs on the one-shot route keep W1 parity); the unchanged W1 build and the W2 candidate run interleaved on the same host, core, fixtures, and build settings, both meeting the noise rule; no workload's candidate median of round medians is more than `max(2%, spread)` above the W1 build's, where `spread` is that workload's W1-build (max - min) / median of its round medians; and the whole-decode geometric-mean speedup over the W1 build is at least `1.20x` on the scored PNG workloads. The archived W1 results are history only.
   - Reported: the W1 phase metric for unfiltering and row assembly (target: `2x` faster).
   - Target: G1 on ui RGBA8 and RGB8.
3. **W3 runtime adoption.** Adopts R1, R2, and R3 as each lands (R3 in `png_zlib`'s large path; R3 inside `deflate` waits for the deflate owner in W4). The compiler and runtime owners implement them under their own gates (fixed point, template regeneration, API reference updates, and their benchmark refreshes); the decision point is the W1 review. Merge gate: parity and a measured win in the affected phase. Target: G1 on ui, palette, and sticker. Fallback: without R1 to R3 the W2 code stays and the target is reported as blocked.
4. **W4 inflate.** Split into Wave 4A ([`ALIEN-MOBILE-MEDIA-W4-ADDENDUM.md`](ALIEN-MOBILE-MEDIA-W4-ADDENDUM.md): zero-API flat-path `lib/deflate.aln` inflate and R2/R3 hardware-checksum speedup) and deferred Wave 4B (Phase P2 incremental streaming cursor with 32 KiB sliding history per Section 4.3). Target: G1 on every workload. Fallback: photo targets reported as blocked on the hand-off or compiler/runtime inlining.
5. **W5 camera pipeline, scalar and banded.**
   - Starts only after the W5 addendum is reviewed: the filter formulas and presets (Section 4.6), the public `media_yuv` conversion entry points and their output admission (Section 4.6), the per-format admission bounds, PNG first (Sections 5 and 7.2), and the pipeline working-memory and work formulas (Section 7.2).
   - Delivers: Section 4.6, `media_geom` with P4 to P8, and H1 and H3 (`media_decode`).
   - Shared edits (announced first): the `media_geom` roots in `run_verify.aln`, the proof inventory in `docs/verification-and-security.md`, the theorem-count sync, and the camera rows of the `BENCH:MEDIA` block in `docs/benchmarks.md`.
   - Merge gate: exact parity with the integer specifications, the libyuv-compatible YUV mode matching libyuv's C path, band invariance, and published 1-core and 4-core frame times on x86-64 Linux (restricted with `taskset`). AArch64 frame times are a publication job (Section 9.5).
   - G5 is not a W5 gate.
6. **W6 vector primitives.** Adopts R4 as each primitive lands (owner: compiler runtime), plus the H4 addendum.
   - Targets: G5, and the libyuv-compatible NV21 conversion within `1.25x` of libyuv, both arms writing into a reused destination (the Alien arm into a reused affine `!u8-vec`). An allocation-inclusive Alien arm is reported separately and never compared with the reused libyuv arm. Resampling stages, which have no equal-output libyuv mode, and gray, whose libyuv SIMD parity is unchecked, report absolute times only unless a byte comparison under matched destination ownership passes first.
   - R4 does not speed up the 3D LUT's table reads, so any G5 forecast uses a measured scalar or hybrid LUT path.
   - Fallback: report G5 as blocked; offer a preview preset that downscales before grading (a separately specified output).
7. **W7 VP8L decode** (addendum first). Targets: G3 decode stages 1 and 2.
8. **W8 VP8 lossy, container, and animation** (addenda first). Target: G4 stage 1.
9. **W9 encoders** (VP8L and PNG; addenda first, after profiles). Targets: G2 and G3 encode.
10. **W10 JPEG** ([W10 Addendum](ALIEN-MOBILE-MEDIA-JPEG-ADDENDUM.md)): opt-in pure-Alien Baseline DCT JPEG encoder (`lib/jpeg_enc*.aln`, `lib/jpeg_fdct.aln`), R4 SIMD YCbCr-to-RGB decode acceleration, Lean proofs P12..P14, Wasm32 promotion, 2,000-mutant fuzzing, and 4 scored JPEG rows against pinned `libjpeg-turbo 3.1.0` (migrating the scored set from 19 to 23 rows).
11. **W11 EXIF Auto-Orient, VP8 Lossy Encode & Mobile/Web SDK** ([W11 Addendum](ALIEN-MOBILE-MEDIA-W11-ADDENDUM.md)): decode-only splits (`lib/png_decode.aln`, `lib/gif_decode.aln`, `lib/bmp_decode.aln`, `lib/media_decode_core.aln`), unified TIFF IFD0 EXIF orientation & packed-frame `D4` auto-orient (`lib/media_exif*.aln`, `frame-orient`), opt-in pure-Alien RFC 6386 VP8 lossy WebP keyframe encoder (`lib/webp_vp8_enc*.aln`), Lean proofs P15..P16, and modular `ext/media_mobile/` C11/iOS/Android/Web embeddable SDK.

### 10.3 Planned new files

Each new media file stays `<= 2,000` lines with functions `<= 150` lines, with no new ratchet entries or waivers, and modified owned files stay within the same caps. Existing shared files (Section 0) keep their applicable repository caps and get only the minimal edits listed there. `png_geom`, `media_geom`, `media_frame`, `media_row`, `media_yuv`, `media_lut`, `media_resize`, `media_filter`, `media_pipeline`, `media_par` (native-only band executor), `media_image` (the `img/Image` bridge), and `media_decode` are planned now. `webp` and the `webp_vp8_*` shards are sized in their addenda.

## 11. Risks

- **Runtime requests may not land.** The scalar and SWAR paths still ship; dependent targets are reported as blocked with measured numbers.
- **Inflate may need compiler work** (tagged arithmetic, bounds-check elimination). Profiles go to the compiler owners under the performance-gap rule.
- **x86-64 does not predict phones.** Goals are judged per platform, and every result records its CPU model.
- **libwebp and libyuv SIMD paths can differ from their C paths.** Parity is pinned to the C paths; SIMD builds are compared under tolerances fixed before timing (Sections 4.5 and 4.6).
- **Shared files** get the minimal edits of Section 0, announced first, on a freshly rebased branch.
- **`wasm32` has no threads by default.** `wasm32` results are single-thread.

## 12. Repository Rules Compliance

- **Open-source boundary:** every component is general purpose with standard open-source equivalents (libpng, Wuffs, libwebp, libyuv); no private names, hosts, paths, or tools appear in code, tests, benchmarks, or docs.
- **Naming:** flat `lib/png*.aln`, `lib/webp*.aln`, `lib/image*.aln`, and `lib/media_*.aln` modules, with no experimental namespace.
- **Cryptography:** no cryptography file is changed; CRC-32 and Adler-32 are non-cryptographic checksums.
- **Size caps:** Section 10.3.
- **Test hygiene:** every new suite wired into a runner, every new `lib/` module covered, every proof wired into `make verify` (`MediaProofs.lean` in `VERIFY_DOMAIN_FILES`, its extracted module registered in `run_verify.aln`), and regressions appended to family suites.
- **Benchmark freshness:** every performance wave refreshes `results.json`, the SVG cards, the `BENCH:MEDIA` block, and the matching headlines in the same change.

## 13. Decisions

1. **Inflate location:** the shared `deflate` module (Section 6.4); no private PNG inflater beyond the existing over-64-MiB path.
2. **Vector mechanism:** generic byte-lane primitives (Section 6.3), mechanism chosen by the compiler owners; codec logic stays in `lib/`.
3. **Alpha:** straight alpha by default, with an explicit premultiply conversion that returns the distinct `rgba8-premul` format (Sections 4.1 and 5).
