/* Shared WebAssembly SIMD128 binary16-to-binary32 widening helper (bit-exact across all 65,536
 * binary16 encodings: normal and +-0.0 lanes stay on the fast SIMD path; subnormal/inf/NaN lanes
 * fall back to exact scalar ampk_f16_to_f32). Zero relaxed-SIMD opcodes. */
#ifndef AMPK_WASM_F16_H
#define AMPK_WASM_F16_H

#include <stdint.h>
#include <wasm_simd128.h>

#include "ampk_numerics.h"

/* Cold fallback for subnormal/inf/NaN binary16 lanes given zero-extended u32x4 lanes. */
__attribute__((noinline, unused))
static v128_t ampk_wasm_f16x4_slow_u32(v128_t h4) {
    return wasm_f32x4_make(
        ampk_f16_to_f32((uint16_t)wasm_u32x4_extract_lane(h4, 0)),
        ampk_f16_to_f32((uint16_t)wasm_u32x4_extract_lane(h4, 1)),
        ampk_f16_to_f32((uint16_t)wasm_u32x4_extract_lane(h4, 2)),
        ampk_f16_to_f32((uint16_t)wasm_u32x4_extract_lane(h4, 3)));
}

/* Cold fallback for subnormal/inf/NaN binary16 lanes from pointer p. */
__attribute__((noinline, unused))
static v128_t ampk_wasm_f16x4_slow(const uint8_t *p) {
    return ampk_wasm_f16x4_slow_u32(wasm_u32x4_extend_low_u16x8(wasm_v128_load64_zero(p)));
}

/* Register-only SIMD128 f16x4 -> f32x4 from u32x4 lanes (zero stack memory, bit-exact fallback). */
static inline v128_t ampk_wasm_f16x4_from_u32x4(v128_t h4) {
    v128_t ax = wasm_v128_and(h4, wasm_i32x4_splat(0x7FFF));
    v128_t is_zero = wasm_i32x4_eq(ax, wasm_i32x4_splat(0));
    v128_t non_norm = wasm_u32x4_ge(wasm_i32x4_sub(ax, wasm_i32x4_splat(0x0400)),
                                    wasm_i32x4_splat(0x7800));
    if (__builtin_expect(wasm_v128_any_true(wasm_v128_andnot(non_norm, is_zero)), 0)) {
        return ampk_wasm_f16x4_slow_u32(h4);
    }
    v128_t mag = wasm_v128_andnot(
        wasm_i32x4_shl(wasm_i32x4_add(ax, wasm_i32x4_splat(0x1C000)), 13), is_zero);
    v128_t sign = wasm_i32x4_shl(wasm_v128_and(h4, wasm_i32x4_splat(0x8000)), 16);
    return wasm_v128_or(sign, mag);
}

/* Fast SIMD128 f16x4 -> f32x4 for normal and +-0.0 lanes (exact fallback for subnormal/inf/NaN). */
static inline v128_t ampk_wasm_f16x4_to_f32x4(const uint8_t *p) {
    return ampk_wasm_f16x4_from_u32x4(wasm_u32x4_extend_low_u16x8(wasm_v128_load64_zero(p)));
}

/* Fast SIMD128 f16x8 -> two f32x4 for normal and +-0.0 lanes (one 8-lane check, exact fallback for
 * subnormal/inf/NaN). Zero relaxed-SIMD opcodes. */
static inline void ampk_wasm_f16x8_to_f32x4x2(const uint8_t *p, v128_t *out0, v128_t *out1) {
    v128_t h8 = wasm_v128_load(p);
    v128_t ax8 = wasm_v128_and(h8, wasm_i16x8_splat(0x7FFF));
    v128_t z8 = wasm_i16x8_eq(ax8, wasm_i16x8_splat(0));
    v128_t non_norm = wasm_u16x8_ge(wasm_i16x8_sub(ax8, wasm_i16x8_splat(0x0400)),
                                    wasm_i16x8_splat(0x7800));
    if (__builtin_expect(wasm_v128_any_true(wasm_v128_andnot(non_norm, z8)), 0)) {
        *out0 = ampk_wasm_f16x4_slow(p);
        *out1 = ampk_wasm_f16x4_slow(p + 8u);
        return;
    }
    const v128_t bias = wasm_i32x4_splat(0x1C000);
    const v128_t smask = wasm_i32x4_splat((int32_t)0x80000000u);
    v128_t mag0 = wasm_v128_andnot(wasm_i32x4_shl(wasm_i32x4_add(wasm_u32x4_extend_low_u16x8(ax8), bias), 13),
                                   wasm_i32x4_extend_low_i16x8(z8));
    v128_t mag1 = wasm_v128_andnot(wasm_i32x4_shl(wasm_i32x4_add(wasm_u32x4_extend_high_u16x8(ax8), bias), 13),
                                   wasm_i32x4_extend_high_i16x8(z8));
    v128_t s0 = wasm_v128_and(wasm_i32x4_extend_low_i16x8(h8), smask);
    v128_t s1 = wasm_v128_and(wasm_i32x4_extend_high_i16x8(h8), smask);
    *out0 = wasm_v128_or(s0, mag0);
    *out1 = wasm_v128_or(s1, mag1);
}

/* Cold scalar fallback for subnormal, underflow, overflow, inf, NaN, or tail lanes in ampk_wasm_store_f16_row. */
__attribute__((noinline, unused))
static int ampk_wasm_f32_to_f16_slow_n(const float *src, uint8_t *dst, uint32_t count) {
    for (uint32_t k = 0u; k < count; k++) {
        uint16_t h = ampk_f32_to_f16(src[k]);
        if ((h & 0x7C00u) == 0x7C00u) return AMPK_ERR_NONFINITE;
        ampk_store_u16(dst + 2u * k, h);
    }
    return AMPK_OK;
}

/* Fast SIMD128 f32 -> f16 row store for normal binary16 and +-0.0 lanes (exact scalar fallback for
 * subnormals, underflow, overflow, inf, NaN, and n % 4 tails). Zero relaxed-SIMD opcodes. */
static inline int ampk_wasm_store_f16_row(const float *src, uint8_t *dst, uint32_t n) {
    uint32_t j = 0u;
    const v128_t abs_mask = wasm_i32x4_splat(0x7FFFFFFF);
    const v128_t min_norm = wasm_i32x4_splat(0x38800000);
    const v128_t norm_span = wasm_i32x4_splat(0x0EFFF000);
    const v128_t bias = wasm_i32x4_splat(0x38000000);
    const v128_t rbase = wasm_i32x4_splat(0x0FFF);
    const v128_t one = wasm_i32x4_splat(1);
    const v128_t zero = wasm_i32x4_splat(0);
    const v128_t smask = wasm_i32x4_splat(0x8000);
    for (; j + 4u <= n; j += 4u) {
        v128_t x = wasm_v128_load(src + j);
        v128_t ax = wasm_v128_and(x, abs_mask);
        v128_t is_zero = wasm_i32x4_eq(ax, zero);
        v128_t non_norm = wasm_u32x4_ge(wasm_i32x4_sub(ax, min_norm), norm_span);
        if (__builtin_expect(wasm_v128_any_true(wasm_v128_andnot(non_norm, is_zero)), 0)) {
            int rc = ampk_wasm_f32_to_f16_slow_n(src + j, dst + 2u * j, 4u);
            if (rc != AMPK_OK) return rc;
            continue;
        }
        v128_t shifted = wasm_i32x4_sub(ax, bias);
        v128_t lsb = wasm_v128_and(wasm_u32x4_shr(ax, 13), one);
        v128_t mag = wasm_v128_andnot(
            wasm_u32x4_shr(wasm_i32x4_add(shifted, wasm_i32x4_add(rbase, lsb)), 13), is_zero);
        v128_t sign = wasm_v128_and(wasm_u32x4_shr(x, 16), smask);
        v128_t h32 = wasm_v128_or(sign, mag);
        wasm_v128_store64_lane(dst + 2u * j, wasm_u16x8_narrow_i32x4(h32, h32), 0);
    }
    if (j < n) return ampk_wasm_f32_to_f16_slow_n(src + j, dst + 2u * j, n - j);
    return AMPK_OK;
}

#endif /* AMPK_WASM_F16_H */
