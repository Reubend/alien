/* AMPK WebAssembly SIMD128 tier (docs/ALIEN-ML-MOBILE-DESIGN.md, Sections 7.9 and 8.1).
 * Built with -msimd128 only (zero relaxed-SIMD opcodes); bit-identical to scalar on every call. */
#include "ampk_kernels.h"

#if defined(__wasm_simd128__)
#define AMPK_WASM_TIER wasm
#include "ampk_wasm_impl.h"

const ampk_tier ampk_tier_wasm = {
    "wasm_simd128",
    ampk_quant_a8_32_wasm,
    ampk_quant_a8_256_wasm,
    ampk_dot_q8_0_a8_32_wasm,
    ampk_dot_q8_0_4r_a8_32_wasm,
    ampk_dot_q4_0_a8_32_wasm,
    ampk_dot_q8_0_l1_a8_32_wasm,
    ampk_dot_q8_0_l1_mt_a8_32_wasm,
    ampk_dot_q4_0_l1_a8_32_wasm,
    ampk_dot_q4_0_l1_mt_a8_32_wasm,
    ampk_dot_q8_0_l2_a8_32_wasm,
    ampk_dot_q8_0_l2_rg_a8_32_wasm,
    ampk_dot_q4_0_l2_a8_32_wasm,
    ampk_dot_q4_k_a8_256_wasm,
    ampk_dot_q4_k_l3_a8_256_wasm,
    ampk_dot_q4_k_mt_a8_256_wasm,
    ampk_dot_q6_k_a8_256_wasm,
    ampk_dot_q6_k_l3_a8_256_wasm,
    ampk_dot_q6_k_mt_a8_256_wasm,
    ampk_dot_q4_k_4r_a8_256_wasm,
    ampk_dot_q6_k_4r_a8_256_wasm,
    ampk_dot_f32_wasm,
};
#else
/* Non-SIMD128 targets compile this unit to nothing. */
typedef int ampk_tier_wasm_absent;
#endif
