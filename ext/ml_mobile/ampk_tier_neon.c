/* AMPK NEON tier: baseline ARMv8-A Advanced SIMD kernels (docs/ALIEN-ML-MOBILE-DESIGN.md, Section 7.1).
 * Built with -march=armv8-a (no DotProd, no I8MM, no FP16 arithmetic, no LSE). */
#include "ampk_kernels.h"

#if defined(__aarch64__)
#define AMPK_NEON_TIER neon
#include "ampk_neon_impl.h"

const ampk_tier ampk_tier_neon = {
    "neon",
    ampk_quant_a8_32_neon,
    ampk_quant_a8_256_neon,
    ampk_dot_q8_0_a8_32_neon,
    NULL,
    ampk_dot_q4_0_a8_32_neon,
    ampk_dot_q8_0_l1_a8_32_neon,
    ampk_dot_q8_0_l1_mt_a8_32_neon,
    ampk_dot_q4_0_l1_a8_32_neon,
    ampk_dot_q4_0_l1_mt_a8_32_neon,
    ampk_dot_q8_0_l2_a8_32_neon,
    NULL,
    ampk_dot_q4_0_l2_a8_32_neon,
    ampk_dot_q4_k_a8_256_neon,
    ampk_dot_q4_k_l3_a8_256_neon,
    ampk_dot_q4_k_mt_a8_256_neon,
    ampk_dot_q6_k_a8_256_neon,
    ampk_dot_q6_k_l3_a8_256_neon,
    ampk_dot_q6_k_mt_a8_256_neon,
    NULL,
    NULL,
    ampk_dot_f32_neon,
};
#else
/* Other targets compile this unit to nothing. */
typedef int ampk_tier_neon_absent;
#endif
