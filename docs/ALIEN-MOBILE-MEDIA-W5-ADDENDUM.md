# Alien Mobile Media W5 Addendum: Camera Pipeline, Presets, YUV Admission, and Resource Bounds

Status: approved v1.

This addendum closes every specification item that [Alien Mobile Media Design](ALIEN-MOBILE-MEDIA-DESIGN.md) delegates to a reviewed W5 addendum before Wave 5 implementation begins: exact integer filter formulas and versioned presets (Sections 4.6 and 5 H2), `media_frame/premultiply` rounding and limit clamping (Section 4.1), public `media_yuv` entry points, Q14 reference tables, and libyuv C-path equations (Section 4.6), conservative per-format PNG admission accounting and H1/H3 fail-closed rules (Sections 5 and 7.2), pipeline working-memory and work formulas for serial and stock-parallel execution (Section 7.2), fixture-scoped `wasm32` codec promotion and default `wasm32` operation-admission limits (Section 6.5), and `lib/media_geom.aln` Lean 4 proof obligations P4 through P8 (Section 8.2).

- **Parent design:** [Alien Mobile Media Design](ALIEN-MOBILE-MEDIA-DESIGN.md#102-waves) (Sections 1.2, 4.1, 4.6, 5, 6.5, 7.2, 8.2, 9.5, 10.2).
- **Bridge alignment:** [`lib/touch/bridges.aln`](../lib/touch/bridges.aln#L140) (`touch.bridge.media.v1`, `bridge-media-spec`, `mediabridgecfg-filter-chain`, and `bridge-valid-id?`).
- **Golden YUV manifest:** [`tests/data/media/yuv_golden.manifest`](../tests/data/media/yuv_golden.manifest) and [`bench/media/c/yuv_arm.c`](../bench/media/c/yuv_arm.c#L114).
- **Execution-mode and arena scope (applies uniformly to all admission bounds in Sections 3, 4, 5, and 6):** all working-memory and work admission bounds apply to standard AOT native (`sandbox = 0`) and `wasm32` builds executed outside any open `with-arena` frame (`arena-depth = 0`), where runtime FBIP updates both affine `!u8-vec` and affine `!strbuf` buffers in place (matching [Design Section 9.5](ALIEN-MOBILE-MEDIA-DESIGN.md#95-release-matrix-g7)). Because pure `--caps none` library code cannot query runtime sandbox mode or arena depth, the following execution modes are explicitly outside the W5 bounded-admission contract (no memory or work bound is claimed under them): JIT sandbox mode 2 (`sandbox = 2`), `--acr` parallel builds (Design Section 4.6), and any call invoked under an open `with-arena` frame (`arena-depth > 0`), where old-space allocations (including fresh operation-owned `!u8-vec` buffers that spill out of the nursery under `--gc-size 64K`) disable in-place FBIP updates in [`rt_fbip_u8_vec_set`](../src/xa_air_rt_w1_data_pvec.aln#L1983) (while arena-born old-gen `!strbuf` builders stamped with the active `arena-epoch` remain writable inside their originating arena via [`rt_w1d_strbuf_writable`](../src/xa_air_rt_w1_data_bytes.aln#L873), pre-arena/outer/sibling builders still copy) and can trigger repeated destination clones.

---

## 1. Exact Integer Filter Formulas (`lib/media_filter.aln`)

All filter stages operate on straight-alpha `rgba8` (4 bytes/pixel) or `rgb8` (3 bytes/pixel) frames. Any other format (`rgba8-premul`, `bgra8`, `gray8`, or any YUV format) is rejected with a typed format error before any allocation or write. Alpha (`A`) is copied unchanged by every color stage. Every stage quantizes RGB channels to `0..255` at its output; fused execution keeps the exact same per-stage quantization points so stage fusion never alters output bytes.

All arithmetic uses exact 61-bit signed fixnums (`i64`, no `f64`). Shared helpers:

- `clamp8(x)`: `0` when `x < 0`, `255` when `x > 255`, else `x`.
- `rshift_q8(x)`: `fxshr(x + 128, 8)`, arithmetic floor division by 256 after adding 128 (half-towards-plus-infinity rounding).
- `mul32(a, b)`: exact unsigned 32-bit wraparound product `(a * b) mod 2^32` split into 16-bit halves so no intermediate ever exceeds `2^50 << 2^60`:
  - `lo = (a & 0xFFFF) * (b & 0xFFFFFFFF)` (at most `65535 * 4294967295 < 2^49`)
  - `hi = (((a >> 16) & 0xFFFF) * (b & 0xFFFF)) << 16` (at most `65535^2 * 65536 < 2^49`)
  - `mul32(a, b) = (lo + hi) & 0xFFFFFFFF`

### 1.1 Stage specifications and parameter ranges

1. **Brightness (`FilterBrightness delta`):**
   - Parameter: `delta` in `[-255, 255]`; outside this range returns a typed parameter error.
   - Formula for `c in {R, G, B}`: `c' = clamp8(c + delta)`.
   - Identity: `delta = 0` yields `c' = c`.
   - Work units: `3` per pixel.

2. **Contrast (`FilterContrast gain_q8`):**
   - Parameter: `gain_q8` in `[0, 1024]` (`256` = 1.0x identity, `0` = flat 128 gray, `1024` = 4.0x); outside this range returns a typed parameter error.
   - Pivot: `128`.
   - Formula for `c in {R, G, B}`: `c' = clamp8(128 + rshift_q8((c - 128) * gain_q8))`.
   - Identity: at `gain_q8 = 256`, `rshift_q8((c - 128) * 256) = c - 128`, so `c' = c` for all `c in 0..255`.
   - Work units: `6` per pixel.

3. **Saturation (`FilterSaturation sat_q8`):**
   - Parameter: `sat_q8` in `[0, 1024]` (`256` = 1.0x identity, `0` = monochrome filter luma, `1024` = 4.0x); outside this range returns a typed parameter error.
   - Filter Q8 luma definition (using the `77/150/29` Q8 approximation to BT.601 luma from [Design Section 2.6](ALIEN-MOBILE-MEDIA-DESIGN.md#26-camera-building-blocks-1080p-rgba8); this integer formula is the authoritative filter specification, not exact rounded ITU luma): `y = rshift_q8(77 * R + 150 * G + 29 * B)` (always in `0..255` since `77 + 150 + 29 = 256`).
   - Formula for `c in {R, G, B}`: `c' = clamp8(y + rshift_q8((c - y) * sat_q8))`.
   - Identity: at `sat_q8 = 256`, `c' = c` for all `(R, G, B)`; at `sat_q8 = 0`, `R' = G' = B' = y`.
   - Work units: `10` per pixel.

4. **3x4 Color Matrix (`FilterColorMatrix m`):**
   - Parameter: 12 signed Q8 integers `(m00 m01 m02 b0 m10 m11 m12 b1 m20 m21 m22 b2)` where each matrix entry `m_ij` is in `[-1024, 1024]` (`[-4.0, +4.0]`) and each bias entry `b_i` is in `[-65536, 65536]` (`[-256.0, +256.0]` in Q8); any entry outside range returns a typed parameter error.
   - Formulas:
     - `R' = clamp8(rshift_q8(m00 * R + m01 * G + m02 * B + b0))`
     - `G' = clamp8(rshift_q8(m10 * R + m11 * G + m12 * B + b1))`
     - `B' = clamp8(rshift_q8(m20 * R + m21 * G + m22 * B + b2))`
   - Overflow margin: `|m_i0 * R + m_i1 * G + m_i2 * B + b_i + 128| <= 3 * 1024 * 255 + 65536 + 128 = 849,024 << 2^60`.
   - Work units: `18` per pixel.

5. **Vignette (`FilterVignette strength_q8 inner_q8 outer_q8`):**
   - Parameters: `strength_q8` in `[0, 256]`, `inner_q8` in `[0, 255]`, `outer_q8` in `[inner_q8 + 1, 256]`; any violation returns a typed parameter error.
   - Normalized squared radius for global pixel `(x, y)` in a `w x h` frame (`0 <= x < w`, `0 <= y < h`, `1 <= w, h <= 1,048,576`):
     - `dx2 = 2 * x + 1 - w` (in `[-(w - 1), w - 1]`)
     - `dy2 = 2 * y + 1 - h` (in `[-(h - 1), h - 1]`)
     - `max_r2 = max(1, (w - 1) * (w - 1) + (h - 1) * (h - 1))`
     - `r2_q8 = min(256, ((dx2 * dx2 + dy2 * dy2) * 256 + (max_r2 >> 1)) / max_r2)` (integer quotient; for `w = h = 1`, `dx2 = dy2 = 0` and `r2_q8 = 0`; for any `w > 1` or `h > 1`, all four corners give `r2_q8 = 256` with exact four-quadrant symmetry).
     - Overflow margin: for `w = h = 1,048,576`, `max_r2 < 2.20 * 10^12` and numerator `< 5.65 * 10^14 << 2^60`.
   - Precomputed 257-entry gain table `G[0..256]` (stored in an `i32-vec`, `G[r2]` in `0..256`):
     - If `r2 <= inner_q8`: `t = 0`.
     - Else if `r2 >= outer_q8`: `t = 256`.
     - Else: `t = ((r2 - inner_q8) * 256 + ((outer_q8 - inner_q8) >> 1)) / (outer_q8 - inner_q8)`.
     - Quadratic ease: `s = rshift_q8(t * t)` (in `0..256`).
     - Gain: `G[r2] = 256 - rshift_q8(strength_q8 * s)` (in `0..256`).
   - Formula for `c in {R, G, B}`: `c' = rshift_q8(c * G[r2_q8])` (always in `0..255`).
   - Band invariance: uses global `(x, y)` and full-frame `(w, h)`, so band splitting never changes `r2_q8`.
   - Work units: `8` per pixel plus `257` table-build units.

6. **Film Grain (`FilterGrain amount seed`):**
   - Parameters: `amount` in `[0, 64]`, `seed` in `[0, 2,147,483,647]`; any violation returns a typed parameter error.
   - Pure 32-bit counter hash over global `(x, y)` and `seed` (overflow-free via `mul32`, identical across x86-64, AArch64, and `wasm32`):
     - `h0 = (mul32(x, 374761393) + mul32(y, 668265263) + mul32(seed, 2654435761)) & 0xFFFFFFFF`
     - `h1 = mul32(h0 ^ (h0 >> 13), 1274126177)`
     - `h2 = (h1 ^ (h1 >> 16)) & 0xFFFFFFFF`
   - Division-free triangular signed offset from two 8-bit lanes `u0 = h2 & 255` and `u1 = (h2 >> 8) & 255`:
     - `d = u0 - u1` (in `[-255, 255]`)
     - `noise = rshift_q8(d * amount)` (inclusively in `[-amount, +amount]`, reaching both endpoints at `d = +-255`, and `0` whenever `amount = 0` or `u0 = u1`).
   - Formula for `c in {R, G, B}`: `c' = clamp8(c + noise)` (monochrome luma grain applied equally to R, G, and B; alpha unchanged).
   - Band invariance: depends only on global `(x, y)` and `seed`.
   - Work units: `12` per pixel.

---

## 2. Versioned Camera Presets and G5 Benchmark Specification (H2, `lib/media_pipeline.aln`)

Schema version constant: `MEDIA_PRESET_VERSION = 1`. Preset identifiers match `[a-z0-9-]` with length `1..64` (lowercase ASCII letters, digits, and hyphens, a strict subset of [`bridge-valid-id?`](../lib/touch/bridges.aln#L85)), so every preset ID passes `mediabridgecfg-filter-chain` validation in [`bridge-media-spec`](../lib/touch/bridges.aln#L140) (`touch.bridge.media.v1`). Unknown preset IDs return a typed preset error.

- **`none`:** empty stage list `()` (identity pass; straight-alpha format validation still runs and rejects `rgba8-premul` and YUV formats).
- **`warm-film`:**
  1. `FilterColorMatrix (274 10 0 0  0 260 6 0  0 0 236 0)`
  2. `FilterContrast 276`
  3. `FilterVignette 90 96 256`
  4. `FilterGrain 8 frame_seed`
- **`mono`:**
  1. `FilterSaturation 0`
  2. `FilterContrast 294`
  3. `FilterVignette 64 112 256`
- **`vivid`:**
  1. `FilterSaturation 346`
  2. `FilterContrast 282`
  3. `FilterBrightness 6`
- **`vignette`:**
  1. `FilterVignette 154 64 256`

The `preset-stages ((name str) (frame-seed i64)) -> (res/Result (list FilterStage) str)` entry point validates both `name` and `frame-seed` (`0 <= frame-seed <= 2,147,483,647`) before returning the stage list.

**W5 static camera baseline pipeline (G5 stage order per [Design Section 1.2](ALIEN-MOBILE-MEDIA-DESIGN.md#12-goals)):**

- Row label: `camera/w5_static_1080p_grade_to_720p` (1-core and 4-core `taskset` static single-frame baseline in W5; the 600-frame moving-sequence G5 contract of [Design Section 9.3](ALIEN-MOBILE-MEDIA-DESIGN.md#93-run-contract-per-platform) and the 60 FPS G5 gate remain in W6 and are not compared against this static row).
- Input: resident `1920x1080` NV21 frame derived deterministically from the pinned `photo_1920x1080.rgb` fixture by calling `MaskCpuFlags(1)` (portable C path) before `load_frame` in [`bench/media/c/yuv_arm.c`](../bench/media/c/yuv_arm.c#L51), with the derived NV21 byte SHA-256 pinned and recorded in `bench/media/results.json`.
- Exact stage order (grading at full `1080p`, then downscale to `720p` preview):
  1. `media_yuv` (`YuvLibyuvBt601`, straight-alpha `1920x1080` `rgba8`)
  2. `media_lut` (33-point deterministic warm-contrast 3D LUT at `1920x1080`, generated by `media_lut/lut-g5-reference-33`: for grid indices `ir, ig, ib in 0..32`, let `r0 = (ir * 65280 + 16) / 32`, `g0 = (ig * 65280 + 16) / 32`, `b0 = (ib * 65280 + 16) / 32`, and store `clamp(0, 65280, (268 * r0 + 8 * g0 + 128) >> 8)`, `clamp(0, 65280, (256 * g0 + 6 * b0 + 128) >> 8)`, `clamp(0, 65280, (238 * b0 + 128) >> 8)`; table SHA-256 and final output SHA-256 pinned in `bench/media/results.json`)
  3. `FilterContrast 282` (1.10x at `1920x1080`)
  4. `FilterVignette 90 96 256` (at `1920x1080`)
  5. `media_resize` (`ResizeArea` downscale `1920x1080 -> 1280x720` straight-alpha `rgba8`)
- Any resize-before-LUT configuration uses a separate row label (`camera/preview_720p_resize_then_grade`, W6 fallback per Design Section 10.2) and never replaces `camera/w5_static_1080p_grade_to_720p` or the W6 moving-sequence G5 row. `media_pipeline` supports both stage orderings cleanly via its explicit `PipeOrder` selector (`OrderGradeThenResize` or `OrderResizeThenGrade`).

---

## 3. Frame Limits and Explicit Premultiplication (`lib/media_frame.aln`)

- **Clamped limit constructors:** raw struct constructors for `FrameLimits` and `PipelineLimits` are module-private.
  - `frame-limits ((max-w i64) (max-h i64) (max-px i64) (max-bytes i64)) -> FrameLimits`: clamps each field to `[0, cap]` with caps `1,048,576`, `1,048,576`, `1,073,741,824`, and `8,589,934,592` (matching `image-limits`). Default `frame-default-limits`: `(16384, 16384, 67108864, 268435456)`.
  - `pipeline-limits ((max-working-bytes i64) (max-work i64)) -> PipelineLimits`: clamps `max-working-bytes` to `[0, 8,589,934,592]` and `max-work` to `[0, 1,099,511,627,776]` (`2^40`). Default `pipeline-default-limits`: `(1073741824, 17179869184)` (`1 GiB`, `2^34`).
- **Fixed Frame metadata charge:** `B_frame_meta = 1024` bytes conservatively covers one `Frame` struct, up to 3 `Plane` descriptors, its `(vec u8-vec)` buffer table, and the enclosing `Result` wrapper.
- **Explicit premultiplication (`media_frame/premultiply`):**
  - Signature: `premultiply ((src Frame) (flim FrameLimits) (plim PipelineLimits)) -> (res/Result Frame str)`.
  - Accepts only `rgba8`; every other format, including `rgba8-premul`, returns `"media: premultiply requires straight rgba8"`.
  - Admission checks `(w, h, 4, 8)` against `flim` and `256 MiB` single-vector cap, `working_bytes = cap_align(w * h * 4) + B_frame_meta <= plim.max-working-bytes`, and `work = 16 + 4 * w * h <= plim.max-work` before allocating.
  - Exact integer rounding for `c in {R, G, B}` and alpha `a`: `c' = (c * a + 127) / 255`, `a' = a`. Exact boundary properties: `a = 0 => c' = 0`, `a = 255 => c' = c`, `c = 255 => c' = a`, and `0 <= c' <= a <= 255` for all 65,536 `(c, a)` pairs.
  - Returns a validated `rgba8-premul` frame constructed through the module-private constructor (`frame-make` rejects `rgba8-premul`).

---

## 4. Public `media_yuv` Entry Points, Equations, and Admission (`lib/media_yuv.aln`)

### 4.1 Modes, independent rational specification, and exact integer equations

- **Independent rational ITU specification (for Lean P7):** with exact rational primaries `Kr, Kb` and `Kg = 1 - Kr - Kb`, range scales `sy = 255/219, sc = 255/224, y0 = 16` (limited) or `sy = 1, sc = 1, y0 = 0` (full), and `dy = Y - y0, du = U - 128, dv = V - 128`:
  - `R_exact = clamp_Q(0, 255, sy * dy + sc * 2 * (1 - Kr) * dv)`
  - `G_exact = clamp_Q(0, 255, sy * dy - sc * (2 * Kb * (1 - Kb) / Kg) * du - sc * (2 * Kr * (1 - Kr) / Kg) * dv)`
  - `B_exact = clamp_Q(0, 255, sy * dy + sc * 2 * (1 - Kb) * du)`
  - BT.601 uses `Kr = 299/1000, Kb = 114/1000`; BT.709 uses `Kr = 2126/10000, Kb = 722/10000`. Clamping is applied to the exact rational value before taking the absolute difference `|Q14_out - exact_clamped|`.

`YuvRefMode` is a 4-constructor ADT for the Q14 reference modes (`RefBt601Limited`, `RefBt601Full`, `RefBt709Limited`, `RefBt709Full`). `YuvMode` is a 2-constructor ADT (`(YuvRef (m YuvRefMode))` and `YuvLibyuvBt601`) representing all five semantic conversion modes:

- **Alien Q14 reference modes (`YuvRefMode`, proved by Lean P7):** for each channel, `clamp8((Cy * (Y - y0) + Cu * (U - 128) + Cv * (V - 128) + 8192) >> 14)` where `>>` is arithmetic right shift (`fxshr`), `Cr_u = 0`, `Cb_v = 0`, and alpha is `255` (every coefficient is `round(exact * 16384)`; analytic upper bounds below hold over all `256^3` triples and satisfy `<= 1.0`):
  - `RefBt601Limited`: `y0 = 16`, `Cy = 19077`, `Cr_v = 26149`, `Cg_u = -6419`, `Cg_v = -13320`, `Cb_u = 33050` (exhaustive `256^3` max error `0.5087`, analytic UB `0.5094 <= 1.0`).
  - `RefBt601Full`: `y0 = 0`, `Cy = 16384`, `Cr_v = 22970`, `Cg_u = -5638`, `Cg_v = -11700`, `Cb_u = 29032` (exhaustive `256^3` max error `0.5052`, analytic UB `0.5058 <= 1.0`).
  - `RefBt709Limited`: `y0 = 16`, `Cy = 19077`, `Cr_v = 29372`, `Cg_u = -3494`, `Cg_v = -8731`, `Cb_u = 34610` (exhaustive `256^3` max error `0.5056`, analytic UB `0.5070 <= 1.0`).
  - `RefBt709Full`: `y0 = 0`, `Cy = 16384`, `Cr_v = 25802`, `Cg_u = -3069`, `Cg_v = -7670`, `Cb_u = 30402` (exhaustive `256^3` max error `0.5022`, analytic UB `0.5038 <= 1.0`).
- **libyuv-compatible BT.601 limited mode (`YuvLibyuvBt601`):** reproduces the pinned libyuv portable C row function (`kYuvI601Constants` with default `UB = 128`, `MaskCpuFlags(1)`):
  - `y1 = ((Y * 257 * 18997) >> 16) - 1160`
  - `ui = U - 128`, `vi = V - 128`
  - `R = clamp8((y1 + vi * 102) >> 6)`
  - `G = clamp8((y1 - (ui * 25 + vi * 52)) >> 6)`
  - `B = clamp8((y1 + ui * 128) >> 6)`
  - `A = 255`
  - Checked bit-for-bit against both digests in [`tests/data/media/yuv_golden.manifest`](../tests/data/media/yuv_golden.manifest) (`65^3` grid `I444ToABGR` and `nv21_64x48.yuv` `NV21ToABGR`).
- **Chroma sampling (all modes):** each `2x2` luma block reads chroma `(x >> 1, y >> 1)` from the validated chroma plane(s), which extends odd right and bottom edges automatically.

### 4.2 Public entry points and output admission

Accepted source formats: `nv12`, `nv21`, `i420`, and `yuv420-888` (validated `Frame` from `frame-make`). Any other format returns a typed format error.

1. **Allocating entry point:**
   `yuv-to-rgba ((src Frame) (mode YuvMode) (flim FrameLimits) (plim PipelineLimits)) -> (res/Result Frame str)`
   - Validates `src` format.
   - Checks output `(w, h, 4, 8)` via `media_geom/check-dims-bytes` against `flim` (width, height, `w * h <= max-pixels`, `w * h * 4 <= max-bytes`) and the `256 MiB` (`268,435,456` bytes) single-`u8-vec` ceiling before allocating.
   - Checks `work = 16 + 16 * w * h <= plim.max-work` and `working_bytes = cap_align(w * h * 4) + B_frame_meta <= plim.max-working-bytes` before allocating.
   - Allocates one exact `w * h * 4` `!u8-vec`, converts all rows, and wraps it into a validated `rgba8` `Frame`.

2. **Reused-destination entry points (affine `!u8-vec` reuse accepted by `--caps none --strict-types`):**
   Because the shipped Alien compiler rejects uniqueness annotations (`!`) inside ADT, struct, or tuple fields (allowing them on top-level function parameters, return types, and explicit affine `let` bindings), reused-destination conversion exposes a two-step validated plan + prevalidated affine executor pair for multi-frame ring-buffer reuse on both error and success, plus a single-call `Result` convenience wrapper:
   - `yuv-to-rgba-plan ((src Frame) (mode YuvMode) (dst-len i64) (dst-off i64) (dst-stride i64) (plim PipelineLimits)) -> (res/Result YuvIntoPlan str)` (returns an opaque validated `YuvIntoPlan` whose raw constructor is module-private, plus accessor `yuv-into-plan-min-len ((p YuvIntoPlan)) -> i64` returning exact `min-len = dst-off + (h - 1) * dst-stride + 4 * w`). The caller passes `(u8-vec-len dst)` without relinquishing ownership of `dst !u8-vec`. Validates `src` format, `0 <= dst-len <= 268,435,456` (256 MiB single-`u8-vec` ceiling, rejecting unrealizable lengths such as `536,870,912` with `"media: destination length exceeds 256 MiB single-vector limit"`), `0 <= dst-off <= dst-len`, `4 * w <= dst-stride <= 8,589,934,592`, and `(h - 1) * dst-stride + 4 * w <= dst-len - dst-off` (via `media_geom/plane-in-bounds?` without fixnum overflow), plus `work = 16 + 16 * w * h <= plim.max-work` and `working_bytes = 128 <= plim.max-working-bytes` (`128` bytes covers the `YuvIntoPlan` and `Result` wrappers). On any error, returns `(res/Err msg)` while the caller's `!u8-vec` remains untouched, unique, and reusable.
   - `yuv-to-rgba-into-planned ((plan YuvIntoPlan) (dst !u8-vec)) -> !u8-vec`: documented **prevalidated affine executor exception** to [Design Section 7.1](ALIEN-MOBILE-MEDIA-DESIGN.md#71-totality)'s `Result`-return rule (needed to return `!u8-vec` without wrapping it in an ADT). Callers must pass the same `dst` whose length was planned or verify `(fx>= (u8-vec-len dst) (yuv-into-plan-min-len plan))` before executing and publishing the frame; callers requiring an explicit `Result` rejection on a mismatched buffer use `yuv-to-rgba-into`. As a totality guard, `yuv-to-rgba-into-planned` re-checks `(u8-vec-len dst) >= (yuv-into-plan-min-len plan)` in O(1) and returns `dst` untouched without writing (never trapping) if a shorter buffer is passed. On match, it converts `plan`'s validated `src` directly into `dst` in place (supporting nonzero `dst-off` and padded `dst-stride > 4 * w`, with zero heap allocation inside `yuv-to-rgba-into-planned` under the global execution-mode and arena scope; calls under sandbox mode 2 or an open `with-arena` frame are outside the bounded-admission contract) and returns the updated affine `!u8-vec` for repeated ring-buffer reuse.
   - `yuv-to-rgba-into ((src Frame) (mode YuvMode) (dst !u8-vec) (dst-off i64) (dst-stride i64) (plim PipelineLimits)) -> (res/Result u8-vec str)`: single-call `Result` convenience wrapper delegating to `yuv-to-rgba-plan` and `yuv-to-rgba-into-planned` (working-bytes charge `128`, returning `(res/Ok dst)` or `(res/Err msg)` without writing `dst` on error; note that `dst` is consumed on `Err`, so callers that reuse an affine `!u8-vec` across errors and repeated frames use `yuv-to-rgba-plan` + `yuv-to-rgba-into-planned`).

3. **Validated 4:4:4 single-pixel helpers (for oracle grid testing):**
   `yuv-pixel-ref ((y i64) (u i64) (v i64) (mode YuvRefMode)) -> (res/Result i64 str)` and `yuv-pixel-libyuv ((y i64) (u i64) (v i64)) -> (res/Result i64 str)` validate `0 <= y, u, v <= 255` before delegating to the proved `media_geom` Q14 core (or libyuv core), returning packed `0xFFBBGGRR` (`R | (G << 8) | (B << 16) | (255 << 24)`) or `"media: YUV sample out of 0..255"`. The unchecked inner arithmetic stays inside `media_geom` and `def-` row loops.

---

## 5. Per-Format Admission Bounds and H1/H3 Policy (`lib/media_decode.aln`)

### 5.1 Conservative allocation size-class accounting and separate checked sentinels

Every heap vector, string, or `strbuf` allocation of payload `n` bytes is charged at a conservative backing capacity:

- `cap_align(n)`: `0` when `n <= 0`, else `((n + 63) & ~63) + 64` (covers object header, length word, and 64-byte size-class rounding).
- `pow2_cap(init, target)`: smallest `init * 2^k >= target` (for doubling `strbuf` growth starting from `init`).
- **Separate saturating arithmetic for bytes vs work:**
  - `sat_bytes(x)`: checked `i64` arithmetic clamped to `BYTE_SENTINEL = 8,589,934,593` (`8 GiB + 1`, strictly above `max-working-bytes`'s `8 GiB` hard ceiling).
  - `sat_work(x)`: checked `i64` arithmetic clamped to `WORK_SENTINEL = 1,099,511,627,777` (`2^40 + 1`, strictly above `max-work`'s `2^40` hard ceiling).
  - Byte formulas never use `WORK_SENTINEL`, and work formulas never use `BYTE_SENTINEL`.
- **Single shared preflight work counter (`rem_work`):** every budgeted entry point (`png-admit-budget`, `decode-image`, `thumbnail`, `media_resize`, `media_filter`, `lut-parse-cube`, `media_pipeline`, `media_par`) initializes one remaining-work counter `rem_work = plim.max-work` at API entry and threads it sequentially through every preflight phase (sniffing, signature check, chunk walk, stage-list validation walk, band-span walk). Before each preflight step of cost `k`, it checks `rem_work >= k` and decrements `rem_work -= k`, failing immediately with `"media: work limit exceeded during admission"` before executing any step that would cross `rem_work`. After preflight completes with `W_preflight_spent = plim.max-work - rem_work`, the final admission check verifies the remaining total work `W_total - W_preflight_spent <= rem_work` (equivalently `W_total <= plim.max-work`).

### 5.2 PNG decode admission bound (`media_decode/png-admit-budget`)

`png-admit-budget` walks the PNG byte string `data` with **zero heap allocations** (no `idats` list, no slices, no vectors) before deciding admission.

1. **Count-only preflight, hard ceilings, and admission work:**
   - Check `len(data) <= mlim.max-input` first; reject oversized inputs with `"media: input exceeds limit"`.
   - Debit `8` work units **before** inspecting the 8-byte PNG signature (`W_preflight = 8`, plus any prior `16`-unit sniff debit when called through H1/H3; if cumulative `W_preflight > plim.max-work`, fail immediately with `"media: work limit exceeded during admission"`).
   - Walk chunks by integer offset (`pos = 8`): before inspecting each chunk header, debit `32` work units against `plim.max-work` (failing immediately if `W_preflight > plim.max-work`).
   - **Preflight vs decoder responsibility:** preflight validates container framing (signature, non-truncated chunk length/type/CRC bounds, no trailing bytes after `IEND`), first-chunk `IHDR` placement and 13-byte length, `1 <= w, h <= 2^31 - 1`, `valid-ct-bd?`, `im in {0, 1}`, `S = png-expected-bytes(w, h, ct, bd, im) > 0`, `PLTE` length (`1..256` entries, multiple of 3), effective transparency mirroring [`lib/png_decode.aln`](../lib/png_decode.aln#L157) (setting `has-trns = t` only when `ct in {0, 2}` or `(ct = 3 and clen > 0)`, so a zero-length indexed `tRNS` chunk leaves `has-trns = nil` and `out-ch = 3`), `idat-count` (all `IDAT` chunks), `nonempty-idat-count`, and `tot-idat` (requiring an `IEND`, at least one `IDAT` so `idat-count = 0` rejects with `"png: missing IDAT chunk"` matching [`lib/png_decode.aln`](../lib/png_decode.aln#L251), and at least one non-empty `IDAT` so `idat-count > 0` with `nonempty-idat-count = 0` rejects before inflate routing with `"png: empty IDAT stream"` matching [`lib/png_zlib.aln`](../lib/png_zlib.aln#L641) and line 595). Chunk CRCs, ancillary chunk semantics (`gAMA`, `sRGB`, invalid `tRNS` length or placement), DEFLATE syntax, Adler-32, and filter bytes are left to the PNG decoder; delegated validation retains the decoder's acceptance and error semantics after admission succeeds (preflight may report framing or `IHDR`-dimension errors before the decoder checks chunk CRCs).
   - Derive `(out-ch, out-depth, out-bytes)` using the shipped PNG output derivation and **always** enforce PNG's shipped hard raster ceilings via `media_geom/check-dims-bytes` (`w, h <= 1,048,576`, `w * h <= 1,073,741,824`, `out-bytes <= 8,589,934,592`) independently of H1's caller `flim` and 256 MiB checks.
   - For H1 (`decode-image` / `thumbnail`): also enforce `flim` on both `(w, h, out-ch, out-depth)` and normalized `(w, h, norm-ch, 8)` (`norm-ch = 1` for `gray`, `3` for `rgb`, `4` for `gray-alpha` or `rgba`), and reject before dispatch if `out-bytes > 268,435,456` or `norm-bytes > 268,435,456` with `"media: decoded raster exceeds 256 MiB frame limit"`.
   - Standalone `png-admit-budget` also computes the conservative bound for strip-stored PNGs (`out-bytes > 268,435,456`) so all four `(inflate route) x (reconstruction route)` combinations are specified and tested.

2. **Conservative phase-max peak live working bytes (independent inflate and reconstruction routes):**
   Let `n_pages = (S + 32767) >> 15` unconditionally (defined for both inflate routes), `raw_rb = raw_row_bytes(w, ct, bd)`, and `out_rb = w * out-ch * (out-depth >> 3)`.

   - **Parser metadata & IDAT span lists (`B_meta`, held across inflate and reconstruction):**
     `B_meta = cap_align(3 * plte-n) + (if has-trns and ct = 3 then cap_align(plte-n) else 0) + 144 * idat-count + 1024`
     (covers `plte` `u8-vec`, `trns-alpha` `u8-vec`, three cons/pair cells per IDAT at `48` bytes/cell for `(cons (cons off end) list)` plus the `reverse` spine copy in [`lib/png_decode.aln`](../lib/png_decode.aln#L211), and `PngSt`/`PngSpec` structs).
   - **Inflate phase peak (`B_inf`) and retained inflated output (`B_inf_live`):**
     - **One-shot inflate route** (`S <= 67,108,864` and `tot-idat <= 67,108,864`):
       - **Join/freeze phase:** for `nonempty-idat-count > 1`, `join-slices` builds a `strbuf` of capacity `max(32, tot-idat)` and freezes via `strbuf-to-str`, holding both simultaneously: `B_join_peak = 2 * cap_align(max(32, tot-idat))`; for `nonempty-idat-count = 1`, `str-slice` allocates `B_join_peak = cap_align(tot-idat)`. Retained joined input entering inflate: `B_joined = cap_align(tot-idat)`.
       - **Inflate/finalize phase:** `lib/deflate.aln` starts at `init = max(32, min(S, 4096))` and doubles up to `sb_cap = pow2_cap(init, max(32, S))`. `B_deflate_out = cap_align(sb_cap) + cap_align(max(sb_cap >> 1, S))` strictly dominates both doubling (`sb_cap/2 + sb_cap`) and `strbuf-to-str` (`sb_cap + S`). `B_deflate_ws = 65536` covers `DeflateCtx` plus dynamic Huffman `i32-vec` tables (`<= 24 KiB` actual).
       - `B_inf = max(B_join_peak, B_joined + B_deflate_out + B_deflate_ws)`.
       - Retained inflated scanlines entering reconstruction: `B_inf_live = cap_align(S)`.
     - **Large chunked inflate route** (`S > 67,108,864` or `tot-idat > 67,108,864`):
       - Require `nonempty-idat-count <= 33,554,432` (packed-span limit; else `"png: IDAT packed-span limit exceeded"`).
       - `B_pack = 2 * cap_align(8 * nonempty-idat-count)` (`starts` + `ends` `i64-vec`s, live through inflate and trailer check).
       - `B_pages = n_pages * cap_align(32768) + cap_align(8 * n_pages) + 96 * n_pages` (32 KiB `u8-vec` pages + `(vec u8-vec)` spine + `acc` and `reverse acc` cons lists in `infc-done`).
       - `B_inf = B_pack + B_pages + 131072` (Huffman `i64-vec` tables + 32 KiB active scratch page + `InfCDone`/`Cctx` state).
       - Retained inflated scanlines entering reconstruction: `B_inf_live = B_pages`.
   - **Reconstruction phase peak (`B_rec`, chosen independently of inflate route):**
     - **Flat-to-page phase (`B_flat_to_page`):** when one-shot inflate (`S <= 64 MiB` and `tot-idat <= 64 MiB`) feeds strip reconstruction (`out-bytes > 256 MiB`), [`png-decode-pixels-str-with`](../lib/png_filter.aln#L812) runs `str-to-chunks`, holding `raw`, the growing page list + `reverse` copy, the page `vec`, and one temporary `sub` string per page simultaneously:
       `B_flat_to_page = n_pages * cap_align(32768) + cap_align(8 * n_pages) + 96 * n_pages + cap_align(32768)`; otherwise `0`.
     - **Output pixel storage (`B_out`):**
       - Contiguous (`out-bytes <= 268,435,456`): `B_out = cap_align(out-bytes)`.
       - Strip-based (`out-bytes > 268,435,456`): using the shipped `64 MiB` strip target (`chunk-target-bytes = 67,108,864` in [`lib/image_ops.aln`](../lib/image_ops.aln#L20)): `crows = max(1, 67108864 / out_rb)`, `n_strips = ceil(h / crows)`, `B_out = n_strips * cap_align(crows * out_rb) + cap_align(8 * n_strips) + 96 * n_strips` (covers strip `u8-vec`s, `(vec u8-vec)` spine, and `acc` + `reverse acc` cons lists).
     - **Retained Adam7 passes on strip path (`B_a7_strip`):** when `im = 1` and `out-bytes > 268,435,456`, `decode-a7-chunked` retains passes `p = 0..5` simultaneously; each pass holds `ph` row `u8-vec`s, `acc` + `reverse acc` (`96 * ph`), and its `(vec u8-vec)` spine (`cap_align(8 * ph)`):
       `B_a7_strip = sum_{p=0..5} (ph * (cap_align(raw_row_bytes(pw, ct, bd)) + 96) + cap_align(8 * ph) + 128)` where `pw = a7_pass_w(w, p)` and `ph = a7_pass_h(h, p)`; otherwise `0`.
     - **Expand lookup tables (`B_tables`):** `make-expand-ctx` allocates up to three 256-entry `i64-vec` tables (`3 * cap_align(2048) = 6,336` bytes for `ct = 3, bd = 1`), conservatively charged as `8192`.
     - **Live row scratch (`B_row`):** `4 * cap_align(raw_rb + 1) + 2 * cap_align(out_rb)` (dominates all row unfilter/expand paths including 6/8-bpp generic flat unfilter, which can momentarily hold `prev`, current `u8-vec`, `strbuf`, and snapshot string).
     - `B_rec = B_inf_live + B_flat_to_page + B_out + B_a7_strip + B_tables + B_row`.
   - **Normalization & wrapping peak (`B_norm_peak`, post-`png-decode-opts` scope boundary):**
     - Scope boundary: once `png/png-decode-opts` returns `PngDecoded`, `PngDecoded` holds only `image` (`Image`), `gamma`, `srgb-intent`, `interlaced`, `color-type`, and `bit-depth`; zero references to `PngSt`, `idats`, `raw`/`chunks`, or `ExpandCtx` remain reachable (explicitly verified by a regression test inspecting `PngDecoded` structure and H3 handoff).
     - `B_norm`: `0` for 8-bit `gray`, `rgb`, `rgba` (zero-copy into `Frame`); `cap_align(w * h * 4)` for 8-bit `gray-alpha -> rgba8`; `cap_align(w * h * norm-ch)` for 16-bit -> 8-bit (performed in one fused pass for 16-bit `gray-alpha -> rgba8`, so only one destination buffer is allocated).
     - `B_norm_peak = B_out + B_norm + B_frame_meta + 512` (includes `PngDecoded` + `Image` + `Frame` wrappers).
   - **Total PNG working-bytes charge:** `B_png = max(B_meta + max(B_inf, B_rec), B_norm_peak)` (computed via `sat_bytes`).
   - **Total PNG work units (proved loop-body upper bound across both inflaters):**
     - Work unit definition: one loop-body iteration (vector element read/write, bit-reversal step, Huffman table-slot write, decode step, or byte copy/checksum step).
     - Universal dynamic-block bit-length lower bound (minimized exhaustively over all `HCLEN in 1..15` and all feasible non-zero literal/length symbol counts `m in [min_nz, 286]`): a dynamic block accepted by `hb-build` must supply `>= 257` literal/length code lengths containing a non-zero EOB code (symbol `256`) preceded by `17 + 3 * (HCLEN + 4)` header bits. `HCLEN = 0` exposes only `{16, 17, 18, 0}` (no non-zero length, rejected). For each `HCLEN in 1..15`, let `lmin` be the smallest code length in `1..15` exposed by the RFC 1951 permutation prefix of length `HCLEN + 4`. If `lmin = 1` (`HCLEN >= 14`), `min_nz = 1` (lone 1-bit EOB is valid); if `2 <= lmin <= 8`, `hb-build` rejects incomplete trees with `mx > 1`, so Kraft sum `= 1` requires `m >= min_nz = 2^lmin` non-zero literal/length codes. Under the relaxed per-entry cost floor (allowing repeat-16 after zero and any mix of explicit and repeat symbols): the first non-zero length takes `>= 1` bit; every remaining non-zero length costs `>= 1/2` bit (repeat-16 emits `<= 6` copies in `>= 3` bits, explicit codes take `>= 1` bit), giving `>= ceil((m - 1) / 2)` bits; each zero in `z = max(0, 257 - m)` costs `>= 8/138` bit (repeat-18 emits `<= 138` zeros in `>= 8` bits, strictly cheaper than repeat-17, repeat-16, or literal `0`), giving `>= ceil(8 * z / 138)` bits; and emitting EOB takes `>= lmin` bits. Exhaustive minimization of `17 + 3 * (HCLEN + 4) + 1 + ceil((m - 1) / 2) + ceil(8 * z / 138) + lmin` over all `HCLEN in 1..15` and all `m in [min_nz, 286]` bottoms out at exactly **`80` bits (`10` bytes)** at `HCLEN = 8, lmin = 4, m = 16, z = 241` (`17 + 36 + 1 + 8 + 14 + 4 = 80`).
     - Auditable worst-case loop-body tally per dynamic block setup (covering `nlen <= 288, ndist <= 32`, `cl` reading `<= 19`, `unpack <= 320 * 16 = 5,120`, and every loop in `hb-build`):
       - One-shot [`lib/deflate.aln`](../lib/deflate.aln#L261) (`hb-count: n`, `hb-left: 15`, `hb-maxlen: 15`, `hc-next x2: 30`, `hb-widths + rev15: n * 2 <= n * (1 + max_l)`, `hb-size: 2^fb`, `hb-links: 2^fb`, `hb-fast + rev15 + hb-fill: n * 2 + max_size <= n * (1 + max_l) + max_size`): because Alien's `hb-widths`/`hb-size` allocates `2^k` secondary slots per occupied prefix of depth `k` and any complete depth-`k` secondary tree needs at least `k + 1` leaves, the maximum ratio `2^k / (k + 1)` occurs at `k = 5` for `fb = 10` (`32/6`, giving `size_lit <= 1,024 + 288 * 32 / 6 = 2,560`) and at `k = 6` for `fb = 9` (`64/7`, giving `size_dist <= 512 + floor(32 * 64 / 7) = 804 < 1,024`). Thus `hdr = 19`, `cl(19, fb=7, max_l=7, sz=128) = 767`, `unpack = 5,120`, `lit(288, fb=10, max_l=15, sz<=2560) = 14,172`, `dist(32, fb=9, max_l=15, sz<=1024) = 3,164`; total **`23,242 <= 24,576`** loop-body visits.
       - Chunked [`lib/png_zlib.aln`](../lib/png_zlib.aln#L210) (`hb-count: n`, `hb-left: 15`, `hb-maxlen: 15`, `hb-coded: 15`, `hb-put-counts: 15`, `hb-sort` scanning `n` plus 1 outer length-advance per length `1..15`: `15 * (n + 1)`, `hb-fast + rev-bits + hb-fill: n * (1 + min(fb, max_l)) + 2^fb`): `hdr = 19`, `cl(19, fb=7) = 659`, `unpack = 5,120`, `lit(288, fb=10) = 8,875`, `dist(32, fb=10) = 1,963`; total **`16,636 <= 24,576`** loop-body visits.
     - Bit-level partition separating block setup, EOB, body decoding, and terminal failures (zero bit double-counting):
       - Partition all `8 * tot-idat` compressed bit positions into strictly disjoint sets of bit positions:
         1. **Completed dynamic block setup + EOB bits:** each completed dynamic block consumes `>= 80` disjoint bit positions (header + code-length trees + EOB symbol bits, counted once here and never in the body) for at most `23,242` setup visits + `15` EOB lookup visits = `23,257 <= 24,576` visits, i.e., `<= 307.2` visits/bit (`<= 2,457.6 <= 2,560` visits per byte of `tot-idat`). Cached fixed blocks incur `<= 16` visits/byte.
         2. **Non-EOB body bits (completed slow-path symbols in any block, including before a mid-block abort):** every completed slow-path lookup (`11..15` bits, where chunked [`hd-sym`](../lib/png_zlib.aln#L171) starts `hd-slow` at length `1` for `<= 15` loop visits per symbol) consumes `>= 11` disjoint non-EOB body bit positions, incurring at most `15 / 11` visits/bit (`8 * 15 / 11 = 120 / 11 < 11 << 2,560` visits per byte of `tot-idat`), covering both slow literal/length and slow distance lookups.
         3. **One-time fixed setup and terminal failed block / incomplete lookup (without consuming full code bits):** the `49,152` base allowance covers one-time fixed-table initialization (`<= 24,576` visits) plus at most one terminal dynamic block's setup (`<= 23,242` visits) plus at most two terminal failed/truncated `hd-slow` lookups that abort before consuming 11 bits (`<= 30` visits, e.g., truncated length or invalid distance in [`infc-codes`](../lib/png_zlib.aln#L410) before the buffered-length check; `23,242 + 30 = 23,272 <= 24,576`).
       - **Per-output-byte body work, copies, checksums, and reconstruction (both routes, including up to any mid-block abort):** both inflaters enforce `olen <= S` on every emitted literal and back-reference byte (aborting immediately if output exceeds `S`). Each emitted output byte incurs at most `1` fast lookup + `1` output/backref write + `1` Adler-32 step + `<= 2` amortized `strbuf` doubling-copy steps + `<= 2` flat-to-page copy steps + `<= 8` unfilter visits (`<= 15 <= 24` visits per byte of `S`), paid by `24 * S`. Input CRC-32, join/slice copies, and bit-stream reads are paid by `8 * len(data)`. Pixel expansion and normalization are paid by `16 * w * h * out-ch`.
     - Total PNG work formula:
       `W_png = sat_work(W_preflight + 49152 + 8 * len(data) + 2560 * tot-idat + 24 * S + 16 * w * h * out-ch)`.
     - This universally dominates empty or full dynamic-block streams (including any terminal block that decodes up to `S` bytes or executes a truncated slow lookup before aborting), fixed/stored blocks, CRC-32, inflate, unfilter, expansion, and normalization on both routes.

### 5.3 H1 and H3 fail-closed policy, per-codec limits, and EXIF orientation

- **Fail-closed budgeted entry points (`decode-image`, `thumbnail`):**
  - Check `len(data) <= mlim.max-input` first.
  - Debit `16` work units against `mlim.plim.max-work` **before** sniffing the container signature (if `16 > mlim.plim.max-work`, fail immediately with `"media: work limit exceeded during admission"`).
  - Sniff container signature (`PNG`, `RIFF..WEBP`, `JPEG`, `GIF`, `BMP`).
  - For `PNG`: run `png-admit-budget` (carrying forward the `16`-unit sniff debit into `W_preflight`), check `B_png <= mlim.plim.max-working-bytes` and `W_png <= mlim.plim.max-work` (or combined H3 budget for `thumbnail`), then decode and normalize to straight-alpha `Frame`.
  - For `JPEG`, `WEBP` (VP8L), `GIF`, and `BMP`: return `(res/Err "media: unsupported-budget")` before dispatching to any decoder.
- **Explicit raster-only entry point (`decode-image-raster-limits-only`):**
  - Accepts `MediaLimits`, checks `len(data) <= mlim.max-input`, explicitly documents that `PipelineLimits` (`max-working-bytes`, `max-work`) are NOT enforced for decoding, and maps `(mlim.max-input, mlim.flim)` per codec as follows:
    - `PNG`: `ImageLimits` from `mlim.flim`.
    - `WEBP` (static lossless): `CodecLimits` from `(mlim.max-input, mlim.flim)` with default `max-blocks`, inheriting [`lib/image_codec.aln`](../lib/image_codec.aln#L26)'s shipped hard ceilings (`64 MiB` input, `65,535 x 65,535`, `8 MP / 32 MiB` raster) until W7 raises them; rejects lossy (`VP8 `) or animated (`ANIM`/`ANMF`) WebP with `"media: unsupported webp feature"`.
    - `JPEG`: `ImageLimits` with `max_dim = max(flim.max-width, flim.max-height)` for both width and height caps (pixel and byte caps unchanged) and orientation deferred; applies the common guard below (rejecting chunked storage such as a 312.5 MiB `8192x10000` CMYK JPEG before normalization) and checks post-orientation `(rot-w, rot-h, norm-ch, 8)` against `flim` and `256 MiB` before applying EXIF orientation and CMYK-to-RGB (`image_ops/convert-to-rgb`, bypassing `image-to-rgb`'s fixed 16,384 default cap).
    - `GIF`: [`gif-decode-opts`](../lib/gif.aln) (first frame) with `CodecLimits` from `(mlim.max-input, mlim.flim)` and default `max-blocks`, normalized to `rgba8`.
    - `BMP`: [`bmp-decode-opts`](../lib/bmp.aln#L11) with `CodecLimits` from `(mlim.max-input, mlim.flim)` and default `max-blocks` (inheriting `image_codec/CodecLimits`'s `64 MiB` input and `8 MP / 32 MiB` raster caps, returning contiguous `rgba8`).
  - **Common post-decode / pre-normalization guard (all five codecs):** after decoding and **before** any normalization allocation (e.g., `1x1` gray-alpha PNG `2` bytes expanding to `rgba8` `4` bytes, 16-bit -> 8-bit, or JPEG CMYK -> RGB), reject if `image-chunk-rows > 0` OR if normalized `(norm-w, norm-h, norm-ch, 8)` violates `mlim.flim` or the `256 MiB` single-vector ceiling.
  - 16-bit images in both H1 entry points use [`image-to-8bit`](../lib/image.aln#L255)'s rounding (`(v * 255 + 32895) >> 16`).

---

## 6. Pipeline Working-Memory and Work Formulas (`media_resize`, `media_lut`, `media_filter`, `media_pipeline`, `media_par`)

### 6.1 Deterministic band plan and balanced endpoints

A band plan partitions output height `dst_h` into `B` contiguous disjoint row bands `[y0_b, y1_b)` (`b = 0..B-1`):

- **Balanced endpoints:** `y0_b = (b * dst_h) / B`, `y1_b = ((b + 1) * dst_h) / B` (every band has height `floor(dst_h / B)` or `ceil(dst_h / B)`, non-empty whenever `1 <= B <= dst_h`).
- **Serial executor (`media_pipeline`):** `B = 1` by default, or explicit caller `bands` in `[1, dst_h]`.
- **Stock parallel executor (`media_par`):**
  - Default `B`: `min(dst_h, max(16, ceil(dst_w * dst_h * pipe_ch / 983040)))` clamped to `[1, min(dst_h, 126)]` (gives `B = 16` for 720p/1080p, `B = 34` for `3840x2160` RGBA, and `B = 36` for `4096x2160` RGBA, keeping every band at most `983,104` charged bytes `< 1 MiB`); or explicit caller `bands` in `[1, min(dst_h, 126)]`. Passing `bands > 126` or `bands < 1` returns `"media: invalid parallel band count"`.
  - **Sub-1-MiB band transfer cap (excluding `rt_w2p_xf_leaf_snapshot` and state-dependent `rt_w2p_sbin_grow`):** `media_par` enforces `cap_align(band_out_bytes) < 1,048,576` (i.e., `<= 1,048,512` bytes per band output) before entering the pool, rejecting any call whose planned band output reaches `1 MiB` (e.g., an output above `~125 MiB` or a single row `>= 1 MiB`) with `"media: parallel band output exceeds 1 MiB transfer cap; use serial media_pipeline"`.
  - Together, `B <= 126` and `cap_align(band_out_bytes) < 1,048,576` guarantee that execution stays strictly on `rt_b_pmap_vec`'s direct pool or sequential fallback path ([`src/xa_air_rt_w2_par_pool.aln`](../src/xa_air_rt_w2_par_pool.aln#L1716)) and that every worker result transfers exclusively through either the small-leaf path [`rt_w2p_xf_small_msg`](../src/xa_air_rt_w2_par_tcp.aln#L587) (`totb <= 4048`) or the medium-leaf path [`rt_w2p_xf_pack_medium`](../src/xa_air_rt_w2_par_tcp.aln#L656) (`4048 < totb < 1,048,576`). Neither copied-leaf path ever triggers [`rt_w2p_xf_leaf_snapshot`](../src/xa_air_rt_w2_par_tcp.aln#L281) or caller-side [`rt_w2p_sbin_grow`](../src/xa_air_rt_w2_par_lock.aln#L937) receiver slab-table growth, regardless of prior live slabs held by the caller. Callers needing single-shot outputs `> ~125 MiB` (up to `256 MiB`) use serial `media_pipeline`.
- **Allocation-free band span computation & shared preflight debit:** during admission (before allocating tap tables), each band `b`'s exact vertical source span `[sy0_b, sy1_b)` is computed directly from allocation-free `media_geom` endpoint helpers (`bilinear-x0` / `bilinear-x1` or `area-tap-start` / `area-tap-end` applied to `y0_b` and `y1_b - 1`), debiting `8` work units per band from the single shared `rem_work` counter (Section 5.1) before each iteration of `b = 0..B-1`, so a caller passing huge `B` with insufficient remaining work fails immediately before the crossing iteration.
- **No-resize YUV band slicing (superseding Design Section 4.6 even-boundary rule):** when there is no resize, each band `b` reads shared read-only Y and chroma planes directly at `(x, y)` and `(x >> 1, y >> 1)` for `y in [y0_b, y1_b)`, converting exact rows `y1_b - y0_b` (zero duplicate row conversion). When resize is present, `media_yuv` converts only rows `[sy0_b, sy1_b)` from the read-only YUV planes. Because chroma reads are direct and read-only rather than sub-frame slices, this section explicitly supersedes [Design Section 4.6](ALIEN-MOBILE-MEDIA-DESIGN.md#46-camera-pipeline-libmedia_aln-wave-5)'s even-row boundary rule for 4:2:0 bands so all executors share the same balanced band plan and admission charge.
- **Parity contract:** whenever two band plans or executors both admit a call, output bytes are bit-identical. Admission depends only on inputs, limits, executor, and `B`, never on runtime worker count.

### 6.2 Stock-pool transfer backing-capacity function (`xfer_cap`)

Because `media_par` enforces `cap_align(band_out_bytes) < 1,048,576` (Section 6.1), every worker band `u8-vec` transfers exclusively through either:

- [`rt_w2p_xf_small_msg`](../src/xa_air_rt_w2_par_tcp.aln#L587) (`totb <= 4048`), backed by [`rt_w2p_poa_alloc`](../src/xa_air_rt_w2_par_tcp.aln#L561) (a cold 1 MiB or warm 4 MiB output arena chunk), [`rt_w2p_smsg_alloc`](../src/xa_air_rt_w2_par_tcp.aln#L601) (16 KiB slab), or [`rt_w2p_msg_alloc`](../src/xa_air_rt_w2_par_lock.aln#L694) (4 KiB nodes on x86-64 / 16 KiB nodes on AArch64, refilled from 64 KiB mappings), or
- [`rt_w2p_xf_pack_medium`](../src/xa_air_rt_w2_par_tcp.aln#L656) (`4048 < totb < 1,048,576`), backed by [`rt_w2p_poa_alloc`](../src/xa_air_rt_w2_par_tcp.aln#L561) (`<= 4 MiB`) or [`rt_w2p_xf_map_bytes`](../src/xa_air_rt_w2_par_tcp.aln#L271) (`<= 4 MiB`).

Neither path triggers `rt_w2p_xf_leaf_snapshot` or `rt_w2p_sbin_grow`. Therefore every admitted parallel band has a single exact, worker-count-independent and receiver-state-independent transfer backing-capacity bound:

- `xfer_cap(totb) = 4,194,304` (4 MiB per band, dominating both small and medium paths across cold/warm arenas, 16 KiB/64 KiB slabs, and fallback blocks).

### 6.3 Per-stage memory, representation limits, and work bounds

- **`media_resize` (`src_w x src_h -> dst_w x dst_h`, channels `ch in 1..4`, mode `ResizeBilinear` or `ResizeArea`):**
  - Destination checks first: `1 <= dst_w <= flim.max-width`, `1 <= dst_h <= flim.max-height`, `dst_w * dst_h <= flim.max-pixels`, `dst_w * dst_h * ch <= min(flim.max-bytes, 268,435,456)` (256 MiB `u8-vec` cap).
  - Tap counts per axis: Bilinear `taps_x = 2, taps_y = 2`; Area `taps_x = ceil(src_w / dst_w) + 1, taps_y = ceil(src_h / dst_h) + 1`.
  - Representation limits (checked before allocating any tap table or intermediate):
    - Tap arrays (`i64-vec`): `dst_w * taps_x <= 33,554,432` and `dst_h * taps_y <= 33,554,432`.
    - Max band source height `max_band_src_h = max_{b=0..B-1} (sy1_b - sy0_b)` (computed via allocation-free endpoint helpers with per-band `8`-unit preflight debit).
    - Horizontal Q8 intermediate element count `band_h_elems = max_band_src_h * dst_w * ch` stored in an `i32-vec` (4 bytes/element, exact range `0..65280`). Must satisfy `4 * band_h_elems <= 268,435,456` (i.e., `band_h_elems <= 67,108,864`, satisfying both Design Section 4.6's 256 MiB single-`u8-vec` byte cap and `i32-vec`'s 134,217,724 element cap). Any larger intermediate fails with `"media: resize intermediate exceeds 256 MiB single-vector limit"`.
  - Tap table memory: `B_taps = 2 * cap_align(8 * dst_w * taps_x) + 2 * cap_align(8 * dst_h * taps_y) + 2 * cap_align(8 * (dst_w + 1)) + 2 * cap_align(8 * (dst_h + 1))`.
  - Per-band intermediate memory: `B_band_h = cap_align(4 * band_h_elems)`.
  - Per-band output memory: `max_band_dst_h = ceil(dst_h / B)`, `band_out_bytes = max_band_dst_h * dst_w * ch`, `B_band_out = cap_align(band_out_bytes)`.
  - Banded metadata, transfer & assembly overhead: for every `B >= 1` (including `B = 1` on sequential fallback of `media_par`), `B_band_meta = cap_align(8 * B) + 96 * B + 128 * B`, and for `B > 1`, `W_band_assemble = 64 * B + dst_w * dst_h * ch`. On the stock parallel executor (`media_par`), transferring sub-1-MiB band results through the pool copies every output byte twice (worker pack in [`rt_w2p_xf_small_msg`](../src/xa_air_rt_w2_par_tcp.aln#L587) / [`rt_w2p_xf_pack_medium`](../src/xa_air_rt_w2_par_tcp.aln#L656) plus caller decode in [`rt_w2p_pmap_vec_dec_direct`](../src/xa_air_rt_w2_par_pool.aln#L1920)), charged worker-count-independently as `W_par_xfer = 64 * B + 2 * dst_w * dst_h * ch` (`0` on serial executors).
  - Final output memory: `B_final = cap_align(dst_w * dst_h * ch) + B_frame_meta`.
  - **Working bytes (`sat_bytes`):**
    - Serial (`B = 1`): `B_resize_serial = B_taps + B_band_h + B_final`.
    - Serial banded (`B > 1`): `B_resize_serial_b = B_taps + B_band_h + B * B_band_out + B_band_meta + B_final`.
    - Stock parallel (`media_par`, `1 <= B <= 126`): `B_resize_par = B_taps + B * (B_band_h + 2 * B_band_out + xfer_cap(B_band_out)) + B_band_meta + B_final`.
  - **Work units (`sat_work`):** let `tot_band_src_h = sum_{b=0..B-1} (sy1_b - sy0_b)`:
    `W_resize = 64 + 8 * B + (dst_w * taps_x + dst_h * taps_y) + ch * (tot_band_src_h * dst_w * taps_x + dst_h * dst_w * taps_y) + (if B > 1 then W_band_assemble else 0) + (if par_exec then W_par_xfer else 0)`.

- **`media_lut` (3D tetrahedral LUT of grid size `N in 2..65`):**
  - Stored in an `i32-vec` of `3 * N^3` Q8 integers (`0..65280`; for `N = 65`, `823,875` entries = `3,295,500` bytes, about `3.14 MiB << i32-vec` cap).
  - Prebuilt `Lut3D` is passed to `media_pipeline`; `.cube` parsing is a separate budgeted entry point `lut-parse-cube ((text str) (plim PipelineLimits)) -> (res/Result Lut3D str)`:
    - Before scanning `text`, check `len(text) <= 33,554,432` AND **`64 + 4 * len(text) <= plim.max-work`** (preventing an unbounded comment scan on a small `max-work`).
    - Once `LUT_3D_SIZE N` is read, enforce `2 <= N <= 65`, `len(text) <= min(33,554,432, 4096 + 104 * N^3)`, `B_cube = cap_align(4 * 3 * N^3) + 2048 <= plim.max-working-bytes`, and `W_cube = sat_work(64 + 4 * len(text) + 32 * N^3) <= plim.max-work`.
    - **Exact digitwise decimal-to-Q8 conversion (for every legal `<= 32`-char token):** parse optional sign, all significant decimal digits `d[0..k-1]` (`k <= 32`, stripping leading/trailing zeros), and the written lexical exponent `lex_exp` (at most 3 written digits: `[-999, +999]` per Design Section 4.6). Adjust `lex_exp` by at most `31` for the decimal point position and stripped trailing zeros to obtain the normalized `i64` exponent `exp10` (within conservative envelope `[-1030, +1030]`, e.g., `0.1e-999` gives `exp10 = -1000` and `10e+999` gives `exp10 = 1000`), so the value is `(sum d[j] * 10^(k-1-j)) * 10^exp10` with leading magnitude `mag = (k - 1) + exp10`.
      - If negative or `k == 0` or `mag <= -7`: return `0` (since `< 10^-6 * 65280 = 0.06528 < 0.5`, exact half-even Q8 is always `0`; handles `0.1e-999` and `1e-999` in O(32)).
      - If `mag > 0`, or `(mag == 0 and (d[0] > 1 or k > 1))`: return `65280` (value `> 1`, clamped; handles `10e+999` and `1e+999` in O(32)). If `mag == 0` and `k == 1` and `d[0] == 1`: return `65280` (exact `1.0`).
      - Otherwise (`-6 <= mag <= -1`, so `0 < value < 1`): because `mag >= -6` and `k <= 32`, we have `exp10 = mag - (k - 1) >= -6 - 31 = -37`, so `frac_digits = -exp10 <= 37` (strictly `<= 38`). Multiply the `k`-digit decimal array `d` by `65280` (5 decimal digits) in base 10 into a fixed 44-slot `i32-vec` (at most `k + 5 <= 37` digits, fitting easily inside 44 slots), split at `frac_digits` into integer quotient `q in 0..65280` and remaining fractional digits `f[0..frac_digits-1]`, and round half-even by exact lexicographic comparison against `[5, 0, 0, ...]`: round up iff `f[0] > 5`, or `(f[0] == 5 and any f[j > 0] > 0)`, or `(f[0] == 5 and all f[j > 0] == 0 and q is odd)`. This is exact to infinite precision for every legal 32-character `.cube` token, including tokens straddling `1/130560` and exact half-even ties.
  - Per-pixel LUT application work at resolution `(w, h)`: `W_lut = 32 * w * h`.

- **`media_filter` (list of `FilterStage` items):**
  - Preflight walks the stage list debiting `16` work units per stage from the shared `rem_work` counter (Section 5.1) before inspecting each stage, validating every stage's parameter bounds, counting `n_vig` vignette stages, and accumulating per-pixel work `w_px`.
  - Shared vignette gain table memory: `B_vig_tabs = n_vig * cap_align(4 * 257)`.
  - Filter work at resolution `(w, h)` (never zero even for empty stage list `()`, charging for materializing the packed output):
    `W_filter = sat_work(16 + 16 * n_stages + 257 * n_vig + max(ch, w_px) * w * h)`.
  - Serial output working bytes: `B_filter_serial = B_vig_tabs + cap_align(w * h * ch) + B_frame_meta`.

### 6.4 Whole pipeline (`media_pipeline` / `media_par`) and `thumbnail` (H3)

- **Accepted formats, uniform channel preservation, and in-place grading (both `PipeOrder`s):**
  - Accepted inputs of `media_pipeline` and `media_par`: YUV 4:2:0 (`nv12`, `nv21`, `i420`, `yuv420-888`, converting to `rgba8` with `pipe_ch = 4`), straight-alpha `rgba8` (`pipe_ch = 4`), and `rgb8` (`pipe_ch = 3`). Every other format (`rgba8-premul`, `bgra8`, `gray8`) returns a typed format error.
  - `rgb8` inputs stay 3-channel `rgb8` (`out_ch = pipe_ch = 3`) through every stage (source strip, LUT, filters, resize intermediate, band output, and final output) in both `OrderGradeThenResize` and `OrderResizeThenGrade`; `rgb8` is never widened to `rgba8`. `rgba8` and YUV inputs use `out_ch = pipe_ch = 4` throughout.
  - In every `PipeOrder`, `media_lut` and every stage in `media_filter` mutate the band-local affine `!u8-vec` buffer **in place** (the band `pipe_ch`-byte/pixel strip before resize in `OrderGradeThenResize`, or the band output buffer `B_band_out` after resize / without resize in `OrderResizeThenGrade`), with zero per-stage pixel-buffer allocation.
- **Common destination geometry and 256 MiB packed-output guard (both `has_resize = true` and `has_resize = false`):**
  - Before any stage admission or allocation, every `media_pipeline` and `media_par` call validates `(dst_w, dst_h, pipe_ch, 8)` via `media_geom/check-dims-bytes` against the caller's `FrameLimits` AND enforces `dst_w * dst_h * pipe_ch <= 268,435,456` (256 MiB single-`u8-vec` ceiling), rejecting larger outputs (such as a no-resize `16384x8192` NV12 source whose RGBA8 output is 512 MiB) with `"media: pipeline output exceeds 256 MiB single-vector limit"`.
- **Whole camera pipeline (`OrderGradeThenResize` or `OrderResizeThenGrade`):**
  - Let `(grade_w, grade_h)` be `(src_w, src_h)` for `OrderGradeThenResize` (primary G5) or `(dst_w, dst_h)` for `OrderResizeThenGrade` (W6 preview fallback).
  - Let `has_grade = (has_lut or n_stages > 0)`.
  - For each band `b = 0..B-1`: output rows `[y0_b, y1_b)` (`h_out_b = y1_b - y0_b`) and source rows `[sy0_b, sy1_b)` (`h_src_b = sy1_b - sy0_b`, equal to `h_out_b` when no resize runs).
  - Per-band scratch `B_band_work`:
    - Let `need_src_strip = (yuv_in and has_resize) or (not yuv_in and OrderGradeThenResize and has_resize and has_grade)`.
    - If `need_src_strip`: allocate one band-local `pipe_ch`-byte/pixel strip `cap_align(max_band_src_h * src_w * pipe_ch)` (verified `<= 256 MiB`). When `not yuv_in` and `not has_grade`, resize reads the immutable `rgb8` or `rgba8` source directly with no strip allocated. When `not has_resize`, YUV conversion or `rgb8`/`rgba8` copy writes directly into the band output buffer (`B_band_out` for `B > 1`, or `B_final` for `B = 1`) and grading mutates it in place.
    - If `has_resize`: add `+ B_band_h` (the horizontal Q8 `i32-vec`, using `ch = pipe_ch`).
  - Shared read-only tables (charging tap, LUT, and vignette gain tables per [Design Section 7.2](ALIEN-MOBILE-MEDIA-DESIGN.md#72-budgets)):
    `B_shared = (if has_resize then B_taps else 0) + (if has_lut then cap_align(4 * 3 * N * N * N) else 0) + B_vig_tabs`.
  - Band output buffer: `B_band_out = cap_align(max_band_dst_h * dst_w * pipe_ch)`. Final output: `B_final = cap_align(dst_w * dst_h * pipe_ch) + B_frame_meta`.
  - **Working bytes (`sat_bytes`):**
    - Serial (`B = 1`): `B_pipe_serial = B_shared + B_band_work + B_final`.
    - Serial banded (`B > 1`): `B_pipe_serial_b = B_shared + B_band_work + B * B_band_out + B_band_meta + B_final`.
    - Stock parallel (`media_par`, `1 <= B <= 126`): `B_pipe_par = B_shared + B * (B_band_work + 2 * B_band_out + xfer_cap(B_band_out)) + B_band_meta + B_final`.
  - **Total work (`sat_work`, exact match to the shared `rem_work` ledger):** sum exact per-band source rows `tot_src_h = sum_{b=0..B-1} h_src_b`, with `W_stage_preflight = 16 * n_stages` (debited during the filter stage-list walk):
    - `W_yuv = (if yuv_in then 16 * tot_src_h * src_w else 0)`
    - `W_strip_copy = (if (not yuv_in) and need_src_strip then pipe_ch * src_w * tot_src_h else 0)`
    - `W_direct_copy = (if (not yuv_in) and (not has_resize) then dst_w * dst_h * pipe_ch else 0)` (charges copying/packing from potentially padded/strided `rgb8` or `rgba8` source into packed output, even when preset is `none` and `B = 1`)
    - `W_grade_rows = (if OrderGradeThenResize then tot_src_h else dst_h)`
    - `W_par_xfer_pipe = (if par_exec and not has_resize then 64 * B + 2 * dst_w * dst_h * pipe_ch else 0)` (when `has_resize` is true, `W_resize` already includes `W_par_xfer` and the `8 * B` band-span walk charge for `ch = pipe_ch`)
    - `W_pipe = sat_work(16 + (if has_resize then 0 else 8 * B) + W_stage_preflight + W_yuv + W_strip_copy + W_direct_copy + (if has_resize then W_resize else 0) + (if has_lut then 32 * grade_w * W_grade_rows else 0) + 257 * n_vig + w_px * grade_w * W_grade_rows + (if B > 1 and not has_resize then W_band_assemble else 0) + W_par_xfer_pipe)`.
- **`thumbnail` (H3: `media_decode/thumbnail`):**
  - Signature: `thumbnail ((data str) (max-w i64) (max-h i64) (mlim MediaLimits)) -> (res/Result Frame str)`.
  - Uses `ResizeArea` downscaling (per [Design Section 5 H3](ALIEN-MOBILE-MEDIA-DESIGN.md#5-integration-hooks)) with `flim = mlim.flim` and `plim = mlim.plim`.
  - Target validation first (before sniffing or any product/division): require `1 <= max-w <= mlim.flim.max-width` and `1 <= max-h <= mlim.flim.max-height`; otherwise return `"media: invalid thumbnail target dimensions"`.
  - Debit `16` sniff work units, then run `png-admit-budget` (failing closed with `"media: unsupported-budget"` for non-PNG formats).
  - Exact deterministic target geometry from decoded `(src_w, src_h)` (no-upscale policy, half-up rounding, identical for admission and execution):
    - If `src_w <= max-w` and `src_h <= max-h`: `dst_w = src_w`, `dst_h = src_h` (no resize runs: `B_resize_serial = 0`, `W_resize = 0`).
    - Else if `src_w * max-h >= src_h * max-w` (width-constrained or exact tie):
      `dst_w = max-w`, `dst_h = max(1, min(max-h, (src_h * max-w + (src_w >> 1)) / src_w))`.
    - Else (height-constrained):
      `dst_h = max-h`, `dst_w = max(1, min(max-w, (src_w * max-h + (src_h >> 1)) / src_h))`.
    - Example: `8x5` into `4x4` has `8 * 4 = 32 >= 5 * 4 = 20`, so `dst_w = 4`, `dst_h = (5 * 4 + 4) / 8 = 3` (`4x3`).
  - Single combined budget checked before decoding starts (with decoded `PngDecoded` out of scope once normalized into `Frame`, and only `norm_frame` live alongside `ResizeArea` scratch):
    - `W_total = sat_work(W_png + W_resize) <= mlim.plim.max-work`
    - `B_total = max(B_png, cap_align(norm_bytes) + B_frame_meta + B_resize_serial) <= mlim.plim.max-working-bytes`.

---

## 7. `wasm32` Codec Promotion and Default `wasm32` Admission Limits (Section 6.5)

Request R6 (`931405f0d`) landed single-threaded serial lowering of pure `pmap-vec`, `pfold`, `par-let`, and `future` on `wasm32`. Wave 5 executes the `wasm32` promotion specified in [Design Section 6.5](ALIEN-MOBILE-MEDIA-DESIGN.md#65-wasm32-builds-and-the-parallel-pool) with fixture-scoped runtime parity and explicit version-pinned engine verification:

- **Module classification on `wasm32`:**
  - **Promoted to `wasm-allowlist` (built and runtime-verified across all four `(wasm32-wasi | wasm32-web) x (simd | nosimd)` cells):**
    - Existing codecs (fixture-scoped parity): `png` (decode + encode) and `webp_lossless` (decode + encode).
    - Existing W2 modules: `png_geom`, `png_unfilter` (plus reduced routing checks in `png_zlib`, `png_filter`).
    - New W5 pool-free modules: `media_geom`, `media_frame`, `media_row`, `media_yuv`, `media_lut`, `media_resize`, `media_filter`, `media_pipeline`.
    - New W5 integration modules (buildable after R6): `media_image` and `media_decode` (exercising PNG H1/H3 admission + fail-closed `unsupported-budget` checks; JPEG/GIF/BMP via `image` remain covered by `decode-image-raster-limits-only` on small fixtures).
  - **Explicitly native-only (excluded from `wasm-allowlist`):** `media_par` (multi-core `pmap-vec` band executor; `wasm32` callers import `media_pipeline` directly).
- **Retire `wasm-blocker`:** remove the dead `prlimit64` `[BLOCKED]` path from [`tests/media/run_media_tests.aln`](../tests/media/run_media_tests.aln#L516); any build or runtime failure on an allowlisted module fails the suite.
- **Fail-closed parity transcript transport & pinned engine verification:**
  - Each promoted codec and media probe computes a single canonical SHA-256 transcript line (`MEDIA_WASM_PARITY <tag> <64-hex>`) covering decoded pixel digests, dimensions/channels/metadata, expected typed-error strings, and encoder cross-decoding, compared against **both** live native x86-64 `-O2` output **and** a pinned expected digest constant (preventing native and `wasm32` from both returning a failure sentinel and matching).
  - **Transport per target (single exact UTF-8 record `MEDIA_WASM_PARITY <tag> <64-hex>\n`):**
    - `wasm32-wasi`: the JS harness captures all bytes written through WASI `fd_write(fd=1, ...)` into a UTF-8 buffer and outputs them verbatim (never discarding `fd_write` payloads), rejecting nonzero `proc_exit`, traps, missing records, or extra trailing records.
    - `wasm32-web`: the probe writes the exact UTF-8 record bytes `MEDIA_WASM_PARITY <tag> <64-hex>\n` into linear memory, returns `0` from `main () -> i32` on success (nonzero on error), and exports `transcript_ptr () -> i32` and `transcript_len () -> i32` pointing to that UTF-8 byte slice. The JS harness runs `main()`, requires return `=== 0`, validates `0 <= ptr`, `0 < len <= 256`, and `len <= memory.buffer.byteLength - ptr` (rejecting signed negative `i32` pointers before slicing), decodes `memory.buffer.slice(ptr, ptr + len)` as UTF-8, and rejects traps, missing records, or extra records.
  - **Exact engine version pinning & merge-blocking enforcement:** `run_media_tests.aln` pins exact supported engine versions (`node v24.19.0` and `bun 1.3.11`, recorded in `results.json`) by querying `--version` before running probes. Both the required W5 merge jobs (per [Design Section 9.5](ALIEN-MOBILE-MEDIA-DESIGN.md#95-release-matrix-g7)) and release-matrix runs pass `--require-wasm-rt`, so any missing or non-matching engine version (including a same-minor wrong-patch release) fails closed with exit 1. Local offline runs without `--require-wasm-rt` report `[SKIP]` -> `PASSED-WITH-SKIPS` only when an engine binary is absent, and still fail closed on a version mismatch or digest mismatch.
- **Two distinct `wasm32` memory scopes (no false instance-fit guarantee):**
  1. **Fixture-scoped codec parity (`png`, `webp_lossless`):** bare codec entry points keep their shipped limits (`webp_lossless` keeps `lib/image_codec.aln`'s `8 MP / 32 MiB` cap) and do not claim whole-domain admission inside `256 MiB`; parity is verified specifically over the checked-in golden corpus (`<= 150 KiB`), W5 camera fixtures, and reduced-ceiling self-checks under an explicit `4,096`-page (`256 MiB`) Wasm linear-memory cap. Production-size `> 64 MiB` IDAT and `> 256 MiB` strip tests remain recorded platform exclusions (`tests/media/routing_scale_test.aln`, native x86-64 full tier).
  2. **Default `wasm32` operation-admission limits (`media_decode/wasm32-default-limits` and `media_pipeline`):** conservative operation-admission defaults for `wasm32` callers (`max-input = 8 MiB`, `max-width = 4096`, `max-height = 4096`, `max-pixels = 8,388,608`, `max-bytes = 32 MiB`, `max-working-bytes = 64 MiB`, `max-work = 2^32`). These are default per-operation admission caps, not a mathematical whole-instance memory guarantee: Alien's major copying collector sizes to-space from occupied old space plus nursery occupancy plus the pending allocation ([`src/xa_air_rt_w1_sys_gc_b.aln`](../src/xa_air_rt_w1_sys_gc_b.aln#L430)), resident heap inputs (e.g., an 8 MiB input string) are also copied during collection, and caller-owned `Frame` backing buffers can exceed their active plane spans. Near-limit repeated-call tests verify empirically that representative in-limit calls complete cleanly under the explicit `4,096`-page cap with pinned runtime/GC settings.

---

## 8. Formal Verification Plan (`lib/media_geom.aln`, Obligations P4-P8)

Wave 5 adds pure, zero-allocation, division-safe integer module `lib/media_geom.aln` (`--caps none --strict-types`, no `f64`, no unsupported builtins), appends its roots to [`bench/verify/run_verify.aln`](../bench/verify/run_verify.aln), regenerates [`bench/verify/media/MediaExtracted.lean`](../bench/verify/media/MediaExtracted.lean) via `./bench/verify/run_verify.aln --media-extract`, proves P4 through P8 in [`bench/verify/media/MediaProofs.lean`](../bench/verify/media/MediaProofs.lean) (Init-only, `0 sorry`, 100% `#print axioms` audited), freezes every new spec and theorem signature in [`bench/verify/media/MediaContract.txt`](../bench/verify/media/MediaContract.txt), and extends [`bench/verify/media/check-media-extraction.aln`](../bench/verify/media/check-media-extraction.aln):

- **Structural caller drift check:** `check-media-extraction.aln` parses stripped S-expressions of every required shipped adapter/caller function and checks two structural invariants (explicitly labeled a structural drift check, not a formal proof of caller semantics):
  1. Every proved predicate (`check-dims-code`, `check-frame-dims`, `plane-in-bounds?`, `spans-disjoint?`) controls a conditional whose accept and reject branches are syntactically distinct (rejecting both discarded `(_ (mg/...))` calls and identical-branch mocks).
  2. Every proved computed value feeds a live non-discarded return or downstream expression (binding/allocator/offset/tap/pixel sink).
  Both rules are verified by negative `--self-test` cases (a discarded call and an identical-branches conditional).
- **P4 (packed raster bound & planar geometry split):**
  - `media_geom/check-dims-code` / `check-dims-bytes` (called by `image/image-check-dims`, preserving its exact 7-way error ordering, and by packed single-plane checks in `frame-make` and `yuv-to-rgba`): returns exact byte count `>= 0` iff `1 <= w <= max_w`, `1 <= h <= max_h`, `ch in 1..4`, `depth in {8, 16}`, `w * h <= max_px`, and `w * h * ch * (depth / 8) <= max_bytes` (with hard ceilings `1,048,576`, `1,073,741,824`, `8,589,934,592`), zero fixnum wrap; returns negative error code matching `image-check-dims` otherwise.
  - `media_geom/check-frame-dims` (called by planar `frame-make`): checks `1 <= w <= max_w`, `1 <= h <= max_h`, `w * h <= max_px` separately from per-slot plane span budgets (P6), so a valid `16384x8192` NV12 source (`192 MiB` planes, with caller limits permitting its source geometry and planes: `max-width >= 16384`, `max-height >= 8192`, `max-pixels >= 134,217,728`, `max-bytes >= 201,326,592`) is accepted by `frame-make`, while `yuv-to-rgba` (and `media_pipeline`) rejects its `512 MiB` RGBA output via `check-dims-bytes` when `flim.max-bytes < 512 MiB` and via the separate `256 MiB` single-vector guard (Sections 4.2 and 6.4) when `flim.max-bytes >= 512 MiB`.
- **P5 (`media_geom/bilinear-x0`, `bilinear-x1`, `bilinear-w0`, `bilinear-w1`, `bilinear-h-q8`, `bilinear-v-u8`, `area-tap-start`, `area-tap-end`, `area-overlap`, `area-h-q8`, `area-v-u8`, called by `media_resize`):** for `1 <= n_src, n_dst <= 1,048,576` and `0 <= d < n_dst`, tap indices lie in `[0, n_src - 1]`, bilinear weights lie in `[0, 16384]` summing to `16384`, area overlaps lie in `[0, n_dst]` summing to `n_src`, and rounded horizontal Q8 (`0..65280`) and vertical `u8` (`0..255`) accumulators never wrap 61-bit fixnums.
- **P6 (`media_geom/plane-row-span`, `plane-total-span`, `plane-in-bounds?`, `plane-row-offset`, `spans-disjoint?`, called by `media_frame/frame-make`, `media_yuv/yuv-to-rgba-plan`, and `media_row`):** for every plane accepted by `plane-in-bounds?` and every row `0 <= r < rows`, the half-open row span `[start, end)` with `start = plane-row-offset(off, stride, r)` and `end = start + row_span` satisfies `0 <= start` and `end <= buf_len` with no fixnum wrap; and when `spans-disjoint?` accepts two intervals on the same slot, no byte index belongs to both.
- **P7 (`media_geom/yuv-ref-r`, `yuv-ref-g`, `yuv-ref-b`, called by `media_yuv`):** for all four reference modes (`0..3`) and all `Y, U, V in 0..255`, no intermediate wraps 61-bit fixnum, outputs lie in `[0, 255]`, and every output is within `1` of the clamped exact rational ITU-R BT.601 or BT.709 specification (Section 4.1).
- **P8 (`media_geom/lut-pos`, `lut-idx`, `lut-frac`, `lut-tet-w0..w3`, `lut-tet-interp`, called by `media_lut`):** for all `N in 2..65` and `v in 0..255`, `lut-idx` is in `[0, N - 2]`, `lut-frac` is in `[0, 256]` (with last lattice point `v = 255 -> idx = N - 2, frac = 256`, reading corner `idx + 1 = N - 1` with weight `256` and zero weight on `idx`), the four tetrahedral weights are non-negative and sum to `256`, an identity lattice returns `v` identically for all `v in 0..255`, and any table built from an affine function whose values stay in `0..255` over the whole cube (lattice entries rounded to Q8 without clipping) is reproduced within `1`.

---

## 9. Wave 5 Acceptance and Benchmark Plan

Before Wave 5 merges to `main`, every item below must pass in addition to the standing repository gates (`alien-fmt --check`, Phase 0 size caps `<= 2,000` LOC / `<= 150` LOC per def, `make check-test-hygiene`, `make verify-media`, `make verify-domains`, `sync-doc-links --check`, `update-bench-docs --check`, IP scan, and 3-way adversarial code review):

- **Filter, premultiply & preset parity:** exact byte-for-byte match against an independent integer reference for all 6 filter stages (including parameter boundary rejections, identity points, quadrant symmetry of vignette, overflow-free `mul32` grain at large coordinates and `seed = 2^31 - 1`), all 5 presets, and double-premultiply rejection (`rgba8-premul` rejected by every straight-alpha stage and by `premultiply` itself).
- **YUV & LUT parity:** exact SHA-256 match against [`tests/data/media/yuv_golden.manifest`](../tests/data/media/yuv_golden.manifest) for both the `65^3` grid and `nv21_64x48.yuv`; end-to-end exact integer oracle tests through all public conversion APIs (`yuv-to-rgba`, `yuv-to-rgba-plan` + `yuv-to-rgba-into-planned`, and `yuv-to-rgba-into`) for all four `YuvRefMode` variants (`RefBt601Limited`, `RefBt601Full`, `RefBt709Limited`, `RefBt709Full`) on inputs that distinguish BT.601 vs BT.709 matrices and limited vs full range across `nv12`, `nv21`, `i420`, and `yuv420-888`; live libyuv C-path (`MaskCpuFlags(1)`) parity in the sanitized oracle job and optional `--oracles` run (preserving Design Section 4.6's `<= 0.1%` / `<= 1` libyuv SIMD tolerance and matched reused-destination comparison rule); LUT identity and integral/fractional constant exactness for every `N in 2..65`, tetrahedral corner/tie/6-tetrahedra oracle tests, and `.cube` parser bounds/error tests including `1e-999`, `0.1e-999`, `1e+999`, `10e+999`, the 28-char `1/130560` straddling pair (`0.00000765931372549019607843` -> `0` vs `...44` -> `1`), an exact half-even tie, and a late `LUT_3D_SIZE` header under small `max-work`.
- **Resize & band invariance:** exact match against 2-pass Q8 rational oracle for bilinear and area (including 32,768-to-1 half-black/half-white = 128, odd dimensions, and `1024x100,000 -> 1024x1` gray8 oversized-intermediate rejection behind a small valid output under permissive scratch limits); bit-identical output across `B = 1`, `B = 2`, `B = 7`, `B = 16`, serial `media_pipeline`, and parallel `media_par` on 1-core and 4-core `taskset` runs; `B = 126` accepted and `B = 127` rejected by `media_par`; high-band-count tiny-budget preflight rejection.
- **Separate PNG and pipeline admission tests & accounting validation:**
  - PNG boundary tests (`bound - 1` rejected, `bound` accepted) across all four composed `(one-shot | chunked) x (contiguous | strip)` routes and both interlace modes (`0` and `1`), including tiny images, fragmented one-shot streams, missing-IDAT rejection (`"png: missing IDAT chunk"`), all-empty-IDAT rejection (`"png: empty IDAT stream"`), the 1,024-empty-dynamic-block work test (11,789-byte stream), a chunked PNG stream reaching a slow `hd-slow` lookup that fails without consuming a full 11-bit code, `1,048,577x1` hard-width rejection in standalone `png-admit-budget`, `1x1` indexed PNG with zero-length `tRNS` accepted at `flim.max-bytes = 3`, flat-to-strip, Adam7 strip, and zero-budget sniffing / chunk-preflight work rejections.
  - Pipeline boundary tests (`bound - 1` rejected, `bound` accepted) for serial, banded, and stock parallel (`media_par`, including tiny `1x4` RGBA `B = 4` direct-pool small-leaf transfer, cold small-band `128x144` transfer, warm large-then-small `4 MiB` arena reuse, `128x576` RGBA `B = 4` direct-pool transfer-work boundary, `1x1` no-resize + 65-point LUT `B_shared` boundary, no-resize `16384x8192` NV12 -> 512 MiB packed-output rejection under permissive `flim`/`plim`, and `media_par` rejecting `cap_align(band_out_bytes) >= 1,048,576` while accepting `<= 1,048,512` cleanly even with pre-existing live large slabs held by the caller) on both `OrderGradeThenResize` (W5 static baseline) and `OrderResizeThenGrade` (including both `rgba8` and padded `rgb8` inputs with empty and non-empty presets); shared `rem_work` cross-phase preflight tests (verifying stage walk -> band-span walk and `thumbnail` PNG chunk preflight -> resize preflight each abort before the step that would cross `rem_work`); separate `thumbnail` combined-work and combined-memory rejections where each phase fits alone (plus `8x5 -> 4x4` = `4x3` and no-upscale checks).
  - H1 tests: `decode-image` fail-closed `"media: unsupported-budget"` on JPEG/VP8L/GIF/BMP; `decode-image-raster-limits-only` JPEG EXIF orientation 6 (`4000x3000` caps accepting stored `3000x4000` and rejecting stored `4000x3000`), chunked `8192x10000` CMYK JPEG rejection before normalization, `1x1` gray-alpha PNG rejected at `flim.max-bytes = 2` before RGBA expansion, and BMP `CodecLimits` enforcement; `yuv-to-rgba` accepting valid `16384x8192` NV12 `Frame` source and rejecting its 512 MiB RGBA output; `yuv-to-rgba-plan` rejecting `dst-len = 536,870,912` (`> 256 MiB`) on the valid `16384x8192` NV12 source; a `--caps none --strict-types -O2` ring-buffer reuse probe exercising `yuv-to-rgba-plan` + `yuv-to-rgba-into-planned` across a 1-byte-short rejection (keeping `!u8-vec` untouched and reusable), two consecutive in-place writes at nonzero offset and padded stride (with `max-working-bytes = 128` outside `with-arena`), caller pre-check via `yuv-into-plan-min-len` preventing publication of a stale short buffer plus the `yuv-to-rgba-into-planned` short-`dst` untouched totality guard, and `yuv-to-rgba-into`; plus `--gc-size 64K` functional parity regressions inside `with-arena` (covering both an operation-owned `256x256` `premultiply` buffer allocated inside the arena and a pre-arena `yuv-to-rgba-into-planned` destination, explicitly outside the bounded-admission contract).
  - Accounting validation per [Design Section 7.2](ALIEN-MOBILE-MEDIA-DESIGN.md#72-budgets): verify analytic PNG and pipeline bounds via capacity-aware harness instrumentation in W5, and carry forward R7 activation and bound revocation (`unsupported-budget` fallback if R7 ever shows a bound exceeded) once R7 lands.
- **Wasm32 parity:** pinned-transcript Node (`v24.19.0`) and Bun (`1.3.11`) runtime parity across all four cells under the explicit `4,096`-page (`256 MiB`) cap for `png`, `webp_lossless`, `media_image`, `media_decode`, and all pool-free `media_*` modules, with `wasm-blocker` retired, `--require-wasm-rt` enforced in both W5 merge jobs and release runs, near-limit repeated-call checks under pinned GC settings, and automated self-tests verifying same-minor wrong-patch version rejection and that a WASI probe exiting `0` with a mismatched `fd_write` digest, a `wasm32-web` probe returning `0` with a corrupted linear-memory digest, and a `wasm32-web` probe returning `0` with a negative `transcript_ptr` (`-2 * len`) each make the checked runner invocation fail with exit 1.
- **Benchmarks (`bench/media/`):** add Alien W5 camera rows (`nv21-rgba` reused and fresh, `bilinear-720p`, `box-480x270`, `rgba-gray`, and static single-frame `camera/w5_static_1080p_grade_to_720p` on 1-core and 4-core `taskset` with pinned `MaskCpuFlags(1)` NV21 input, 33-point LUT, and output SHA-256 digests), refresh `bench/media/results.json`, SVG cards, and `BENCH:MEDIA` in `docs/benchmarks.md`.
