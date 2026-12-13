/* AMPK CPU kernel entry points shared by every tier (docs/ALIEN-ML-MOBILE-DESIGN.md, Sections 5.4,
 * 5.5 and 8). Each tier provides the same functions with a tier suffix (sharing lower-tier kernels
 * that use only features the tier's dispatch already requires); the results are bit-identical across
 * tiers for every successful call.
 *
 * Precondition: CPU tier kernels MUST be called with the contract FP environment active (FPCR == 0
 * on AArch64, MXCSR == 0x1F80 on x86-64), as established by ampk_fenv_call at every public entry
 * point and pool worker task. On AArch64, NEON/DotProd/I8MM kernels widen f16 scales with baseline
 * fcvtl, which requires FPCR.AHP == 0 and FPCR.DN == 0. */
#ifndef AMPK_KERNELS_H
#define AMPK_KERNELS_H

#include <stddef.h>
#include <stdint.h>

#include "ampk_numerics.h"

/* Quantize k binary32 activations to k / 32 A8_32 blocks (Section 5.4), block by block in order. */
typedef int (*ampk_quant_a8_32_fn)(const float *x, size_t k, uint8_t *out);

/* Quantize k binary32 activations to k / 256 A8_256 blocks (Section 5.4), block by block in order. */
typedef int (*ampk_quant_a8_256_fn)(const float *x, size_t k, uint8_t *out);

/* Dot product of one row of nb layout-0 weight blocks with nb activation blocks (Section 5.5). */
typedef float (*ampk_dot_qa8_fn)(const uint8_t *w, const uint8_t *a, size_t nb);
typedef void (*ampk_dot_q8_0_4r_fn)(const uint8_t *w, size_t w_row_stride, const uint8_t *a, size_t nb, float out[4]);

/* Layout-1 (R=4, C=Bq) 4-row group dot product of Q8_0 or XOR-0x88 Q4_0 with nb A8_32 blocks. */
typedef void (*ampk_dot_qa8_l1_fn)(const uint8_t *wq, const uint8_t *ws, const uint8_t *a, size_t nb, float out[4]);

/* Multi-token Layout-1 (R=4) 4-row group x m-token dot product of Q8_0 or XOR-0x88 Q4_0 with nb A8_32 blocks.
 * out[t * 4 + l] receives row l for token t (0 <= t < m, 0 <= l < 4). */
typedef void (*ampk_dot_qa8_l1_mt_fn)(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                      size_t m, size_t nb, float *out);

/* Layout-2 (R=8, C=8) 8-row group x m-token dot product of Q8_0 or XOR-0x88 Q4_0 with nb A8_32
 * blocks (Sections 4.3, 8.1 and 8.2). out[t * 8 + l] receives row l for token t (0 <= t < m). */
typedef void (*ampk_dot_qa8_l2_fn)(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                   size_t m, size_t nb, float *out);

/* Optional batched multi-row-group Layout-2 Q8_0 GEMM microkernel with pre-packed 2x8 activation tiles
 * (fast path: m == 4 with n_rg <= 16 for nb <= 32 or n_rg <= 8 for nb > 32; NULL when absent).
 * Writes out[(rg * m + t) * 8 + l]. */
typedef void (*ampk_dot_qa8_l2_rg_fn)(const uint8_t *wq, const uint8_t *ws,
                                      size_t q_rg_bytes, size_t s_rg_bytes, size_t n_rg,
                                      const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);

/* Layout-3 split-array Q4_K / Q6_K dot product with nb A8_256 blocks (Section 4.3, Appendix A.4). */
typedef float (*ampk_dot_qa8_l3_fn)(const uint8_t *wq, const uint8_t *wh, const uint8_t *a, size_t nb);

/* Multi-token strided Q4_K / Q6_K dot product (Layout 0 or Layout 3) of 1 weight row x m tokens. */
typedef void (*ampk_dot_qk_mt_fn)(const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                  const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);

/* Optional batched 4-row-group x m-token strided Q4_K / Q6_K GEMM microkernel (NULL when tier uses
 * 1-row fallback). Computes n_rg consecutive 4-row groups x m tokens; writes out[(rg * m + t) * 4 + r]
 * (bit-identical, 0 ULP, to scalar). When n_rg == 1, writes out[t * 4 + r]. */
typedef void (*ampk_dot_qk_4r_fn)(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                  const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                                  const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);

/* Dot product of two binary32 vectors of length n with the eight-partial rule (Section 5.5). */
typedef float (*ampk_dot_f32_fn)(const float *x, const float *y, size_t n);

int ampk_quant_a8_32_scalar(const float *x, size_t k, uint8_t *out);
int ampk_quant_a8_256_scalar(const float *x, size_t k, uint8_t *out);
float ampk_dot_q8_0_a8_32_scalar(const uint8_t *w, const uint8_t *a, size_t nb);
float ampk_dot_q4_0_a8_32_scalar(const uint8_t *w, const uint8_t *a, size_t nb);
void ampk_dot_q8_0_l1_a8_32_scalar(const uint8_t *wq, const uint8_t *ws, const uint8_t *a, size_t nb, float out[4]);
void ampk_dot_q8_0_l1_mt_a8_32_scalar(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                      size_t m, size_t nb, float *out);
void ampk_dot_q4_0_l1_a8_32_scalar(const uint8_t *wq, const uint8_t *ws, const uint8_t *a, size_t nb, float out[4]);
void ampk_dot_q4_0_l1_mt_a8_32_scalar(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                      size_t m, size_t nb, float *out);
void ampk_dot_q8_0_l2_a8_32_scalar(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                   size_t m, size_t nb, float *out);
void ampk_dot_q4_0_l2_a8_32_scalar(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                   size_t m, size_t nb, float *out);
float ampk_dot_q4_k_a8_256_scalar(const uint8_t *w, const uint8_t *a, size_t nb);
float ampk_dot_q4_k_l3_a8_256_scalar(const uint8_t *wq, const uint8_t *wh, const uint8_t *a, size_t nb);
void ampk_dot_q4_k_mt_a8_256_scalar(const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                    const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
float ampk_dot_q6_k_a8_256_scalar(const uint8_t *w, const uint8_t *a, size_t nb);
float ampk_dot_q6_k_l3_a8_256_scalar(const uint8_t *wq, const uint8_t *wh, const uint8_t *a, size_t nb);
void ampk_dot_q6_k_mt_a8_256_scalar(const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                    const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
float ampk_dot_f32_scalar(const float *x, const float *y, size_t n);

/* One CPU tier: its name and its kernel entry points (Section 8 dispatch picks one per process). */
typedef struct {
    const char *name;
    ampk_quant_a8_32_fn quant_a8_32;
    ampk_quant_a8_256_fn quant_a8_256;
    ampk_dot_qa8_fn dot_q8_0;
    ampk_dot_q8_0_4r_fn dot_q8_0_4r;
    ampk_dot_qa8_fn dot_q4_0;
    ampk_dot_qa8_l1_fn dot_q8_0_l1;
    ampk_dot_qa8_l1_mt_fn dot_q8_0_l1_mt;
    ampk_dot_qa8_l1_fn dot_q4_0_l1;
    ampk_dot_qa8_l1_mt_fn dot_q4_0_l1_mt;
    ampk_dot_qa8_l2_fn dot_q8_0_l2;
    ampk_dot_qa8_l2_rg_fn dot_q8_0_l2_rg;
    ampk_dot_qa8_l2_fn dot_q4_0_l2;
    ampk_dot_qa8_fn dot_q4_k;
    ampk_dot_qa8_l3_fn dot_q4_k_l3;
    ampk_dot_qk_mt_fn dot_q4_k_mt;
    ampk_dot_qa8_fn dot_q6_k;
    ampk_dot_qa8_l3_fn dot_q6_k_l3;
    ampk_dot_qk_mt_fn dot_q6_k_mt;
    ampk_dot_qk_4r_fn dot_q4_k_4r;
    ampk_dot_qk_4r_fn dot_q6_k_4r;
    ampk_dot_f32_fn dot_f32;
} ampk_tier;

extern const ampk_tier ampk_tier_scalar;
#if defined(__aarch64__)
extern const ampk_tier ampk_tier_neon;
extern const ampk_tier ampk_tier_dotprod;
extern const ampk_tier ampk_tier_i8mm;

int ampk_quant_a8_32_neon(const float *x, size_t k, uint8_t *out);
int ampk_quant_a8_256_neon(const float *x, size_t k, uint8_t *out);
float ampk_dot_q8_0_a8_32_neon(const uint8_t *w, const uint8_t *a, size_t nb);
float ampk_dot_q4_0_a8_32_neon(const uint8_t *w, const uint8_t *a, size_t nb);
void ampk_dot_q8_0_l1_a8_32_neon(const uint8_t *wq, const uint8_t *ws, const uint8_t *a, size_t nb, float out[4]);
void ampk_dot_q8_0_l1_mt_a8_32_neon(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                    size_t m, size_t nb, float *out);
void ampk_dot_q4_0_l1_a8_32_neon(const uint8_t *wq, const uint8_t *ws, const uint8_t *a, size_t nb, float out[4]);
void ampk_dot_q4_0_l1_mt_a8_32_neon(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                    size_t m, size_t nb, float *out);
void ampk_dot_q8_0_l2_a8_32_neon(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                 size_t m, size_t nb, float *out);
void ampk_dot_q4_0_l2_a8_32_neon(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                 size_t m, size_t nb, float *out);
float ampk_dot_q4_k_a8_256_neon(const uint8_t *w, const uint8_t *a, size_t nb);
float ampk_dot_q4_k_l3_a8_256_neon(const uint8_t *wq, const uint8_t *wh, const uint8_t *a, size_t nb);
void ampk_dot_q4_k_mt_a8_256_neon(const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                  const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
float ampk_dot_q6_k_a8_256_neon(const uint8_t *w, const uint8_t *a, size_t nb);
float ampk_dot_q6_k_l3_a8_256_neon(const uint8_t *wq, const uint8_t *wh, const uint8_t *a, size_t nb);
void ampk_dot_q6_k_mt_a8_256_neon(const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                  const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
float ampk_dot_f32_neon(const float *x, const float *y, size_t n);

float ampk_dot_q8_0_a8_32_dotprod(const uint8_t *w, const uint8_t *a, size_t nb);
void ampk_dot_q8_0_4r_a8_32_dotprod(const uint8_t *w, size_t w_row_stride, const uint8_t *a, size_t nb, float out[4]);
float ampk_dot_q4_0_a8_32_dotprod(const uint8_t *w, const uint8_t *a, size_t nb);
void ampk_dot_q8_0_l1_a8_32_dotprod(const uint8_t *wq, const uint8_t *ws, const uint8_t *a, size_t nb, float out[4]);
void ampk_dot_q8_0_l1_mt_a8_32_dotprod(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                       size_t m, size_t nb, float *out);
void ampk_dot_q4_0_l1_a8_32_dotprod(const uint8_t *wq, const uint8_t *ws, const uint8_t *a, size_t nb, float out[4]);
void ampk_dot_q4_0_l1_mt_a8_32_dotprod(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                       size_t m, size_t nb, float *out);
void ampk_dot_q8_0_l2_a8_32_dotprod(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                    size_t m, size_t nb, float *out);
void ampk_dot_q4_0_l2_a8_32_dotprod(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                    size_t m, size_t nb, float *out);
float ampk_dot_q4_k_a8_256_dotprod(const uint8_t *w, const uint8_t *a, size_t nb);
float ampk_dot_q4_k_l3_a8_256_dotprod(const uint8_t *wq, const uint8_t *wh, const uint8_t *a, size_t nb);
void ampk_dot_q4_k_mt_a8_256_dotprod(const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                     const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
float ampk_dot_q6_k_a8_256_dotprod(const uint8_t *w, const uint8_t *a, size_t nb);
float ampk_dot_q6_k_l3_a8_256_dotprod(const uint8_t *wq, const uint8_t *wh, const uint8_t *a, size_t nb);
void ampk_dot_q6_k_mt_a8_256_dotprod(const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                     const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
void ampk_dot_q4_k_4r_a8_256_dotprod(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                     const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                                     const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
void ampk_dot_q6_k_4r_a8_256_dotprod(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                     const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                                     const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);

void ampk_dot_q8_0_l2_a8_32_i8mm(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                 size_t m, size_t nb, float *out);
void ampk_dot_q8_0_l2_rg_a8_32_i8mm(const uint8_t *wq, const uint8_t *ws,
                                    size_t q_rg_bytes, size_t s_rg_bytes, size_t n_rg,
                                    const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
void ampk_dot_q4_0_l2_a8_32_i8mm(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                 size_t m, size_t nb, float *out);
void ampk_dot_q4_k_4r_a8_256_i8mm(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                  const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                                  const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
void ampk_dot_q6_k_4r_a8_256_i8mm(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                  const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                                  const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
#endif

#if defined(__wasm_simd128__)
extern const ampk_tier ampk_tier_wasm;

int ampk_quant_a8_32_wasm(const float *x, size_t k, uint8_t *out);
int ampk_quant_a8_256_wasm(const float *x, size_t k, uint8_t *out);
float ampk_dot_q8_0_a8_32_wasm(const uint8_t *w, const uint8_t *a, size_t nb);
void ampk_dot_q8_0_4r_a8_32_wasm(const uint8_t *w, size_t w_row_stride, const uint8_t *a, size_t nb, float out[4]);
float ampk_dot_q4_0_a8_32_wasm(const uint8_t *w, const uint8_t *a, size_t nb);
void ampk_dot_q8_0_l1_a8_32_wasm(const uint8_t *wq, const uint8_t *ws, const uint8_t *a, size_t nb, float out[4]);
void ampk_dot_q8_0_l1_mt_a8_32_wasm(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                    size_t m, size_t nb, float *out);
void ampk_dot_q4_0_l1_a8_32_wasm(const uint8_t *wq, const uint8_t *ws, const uint8_t *a, size_t nb, float out[4]);
void ampk_dot_q4_0_l1_mt_a8_32_wasm(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                    size_t m, size_t nb, float *out);
void ampk_dot_q8_0_l2_a8_32_wasm(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                 size_t m, size_t nb, float *out);
void ampk_dot_q8_0_l2_rg_a8_32_wasm(const uint8_t *wq, const uint8_t *ws,
                                    size_t q_rg_bytes, size_t s_rg_bytes, size_t n_rg,
                                    const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
void ampk_dot_q4_0_l2_a8_32_wasm(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                 size_t m, size_t nb, float *out);
float ampk_dot_q4_k_a8_256_wasm(const uint8_t *w, const uint8_t *a, size_t nb);
float ampk_dot_q4_k_l3_a8_256_wasm(const uint8_t *wq, const uint8_t *wh, const uint8_t *a, size_t nb);
void ampk_dot_q4_k_mt_a8_256_wasm(const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                  const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
float ampk_dot_q6_k_a8_256_wasm(const uint8_t *w, const uint8_t *a, size_t nb);
float ampk_dot_q6_k_l3_a8_256_wasm(const uint8_t *wq, const uint8_t *wh, const uint8_t *a, size_t nb);
void ampk_dot_q6_k_mt_a8_256_wasm(const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                  const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
void ampk_dot_q4_k_4r_a8_256_wasm(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                  const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                                  const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
void ampk_dot_q6_k_4r_a8_256_wasm(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                  const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                                  const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
float ampk_dot_f32_wasm(const float *x, const float *y, size_t n);

#if defined(__wasm_relaxed_simd__) || defined(AMPK_WASM_RELAXED_BUILD)
extern const ampk_tier ampk_tier_wasm_relaxed;

float ampk_dot_q4_0_a8_32_wasm_relaxed(const uint8_t *w, const uint8_t *a, size_t nb);
void ampk_dot_q4_0_l1_a8_32_wasm_relaxed(const uint8_t *wq, const uint8_t *ws, const uint8_t *a,
                                         size_t nb, float out[4]);
void ampk_dot_q4_0_l1_mt_a8_32_wasm_relaxed(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                            size_t m, size_t nb, float *out);
void ampk_dot_q4_0_l2_a8_32_wasm_relaxed(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                         size_t m, size_t nb, float *out);
float ampk_dot_q4_k_a8_256_wasm_relaxed(const uint8_t *w, const uint8_t *a, size_t nb);
float ampk_dot_q4_k_l3_a8_256_wasm_relaxed(const uint8_t *wq, const uint8_t *wh, const uint8_t *a, size_t nb);
void ampk_dot_q4_k_mt_a8_256_wasm_relaxed(const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                          const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
void ampk_dot_q4_k_4r_a8_256_wasm_relaxed(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                          const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                                          const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
float ampk_dot_q6_k_a8_256_wasm_relaxed(const uint8_t *w, const uint8_t *a, size_t nb);
float ampk_dot_q6_k_l3_a8_256_wasm_relaxed(const uint8_t *wq, const uint8_t *wh, const uint8_t *a, size_t nb);
void ampk_dot_q6_k_mt_a8_256_wasm_relaxed(const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                          const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
void ampk_dot_q6_k_4r_a8_256_wasm_relaxed(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                          const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                                          const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);
#endif
#endif

/* The compiled-in tier with this name, or a null pointer (ampk_tiers.c). */
const ampk_tier *ampk_find_tier(const char *name);

/* CPU features that dispatch checks (ampk_cpu.c). */
typedef struct {
    unsigned dotprod;
    unsigned i8mm;
} ampk_cpu_features;

/* Linux and Android auxiliary-vector keys and bits (AT_HWCAP, AT_HWCAP2, HWCAP_ASIMDDP, HWCAP2_I8MM). */
#define AMPK_AT_HWCAP 16ul
#define AMPK_AT_HWCAP2 26ul
#define AMPK_HWCAP_ASIMDDP (1ul << 20)
#define AMPK_HWCAP2_I8MM (1ul << 13)

/* The features in a Linux hwcap pair. */
ampk_cpu_features ampk_cpu_from_hwcap(unsigned long hwcap, unsigned long hwcap2);

/* The running CPU's features: getauxval on Linux and Android, sysctlbyname on Apple, none elsewhere. */
ampk_cpu_features ampk_cpu_detect(void);

/* The best tier whose every required feature f reports (scalar off AArch64). */
const ampk_tier *ampk_select_tier(ampk_cpu_features f);

/* True when every CPU feature required by tier t is present in f (shared by select and force_tier). */
int ampk_tier_supported(const ampk_tier *t, ampk_cpu_features f);

#endif /* AMPK_KERNELS_H */
