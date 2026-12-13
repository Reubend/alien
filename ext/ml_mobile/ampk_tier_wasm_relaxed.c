/* AMPK WebAssembly Relaxed-SIMD tier (docs/ALIEN-ML-MOBILE-DESIGN.md, Sections 7.9 and 8.1).
 * Built with -msimd128 -mrelaxed-simd ONLY in this translation unit; uses
 * i32x4.relaxed_dot_i8x16_i7x16_add_s strictly on unsigned 4-bit nibbles (0..15 <= 127) for Q4_0
 * (with exact -8*s correction, Theorem B11) and Q4_K, and unsigned 6-bit weights (0..63 <= 127)
 * for Q6_K (including 4-row batched Q4_K/Q6_K), sharing all other kernels (A8_32, A8_256, Q8_0
 * L1/L2/L2_rg, f32) from SIMD128. */
#include "ampk_kernels.h"

#if defined(__wasm_simd128__) && defined(__wasm_relaxed_simd__)
#define AMPK_WASM_TIER wasm_relaxed
#define AMPK_WASM_RELAXED 1
#include "ampk_wasm_impl.h"

const ampk_tier ampk_tier_wasm_relaxed = {
    "wasm_relaxed",
    ampk_quant_a8_32_wasm,
    ampk_quant_a8_256_wasm,
    ampk_dot_q8_0_a8_32_wasm,
    ampk_dot_q8_0_4r_a8_32_wasm,
    ampk_dot_q4_0_a8_32_wasm_relaxed,
    ampk_dot_q8_0_l1_a8_32_wasm,
    ampk_dot_q8_0_l1_mt_a8_32_wasm,
    ampk_dot_q4_0_l1_a8_32_wasm_relaxed,
    ampk_dot_q4_0_l1_mt_a8_32_wasm_relaxed,
    ampk_dot_q8_0_l2_a8_32_wasm,
    ampk_dot_q8_0_l2_rg_a8_32_wasm,
    ampk_dot_q4_0_l2_a8_32_wasm_relaxed,
    ampk_dot_q4_k_a8_256_wasm_relaxed,
    ampk_dot_q4_k_l3_a8_256_wasm_relaxed,
    ampk_dot_q4_k_mt_a8_256_wasm_relaxed,
    ampk_dot_q6_k_a8_256_wasm_relaxed,
    ampk_dot_q6_k_l3_a8_256_wasm_relaxed,
    ampk_dot_q6_k_mt_a8_256_wasm_relaxed,
    ampk_dot_q4_k_4r_a8_256_wasm_relaxed,
    ampk_dot_q6_k_4r_a8_256_wasm_relaxed,
    ampk_dot_f32_wasm,
};
#else
/* Non-relaxed targets compile this unit to nothing. */
typedef int ampk_tier_wasm_relaxed_absent;
#endif
