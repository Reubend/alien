#ifndef ALIEN_ML_RT_CUDA_FLASH_FA4_CG2_SM100_H
#define ALIEN_ML_RT_CUDA_FLASH_FA4_CG2_SM100_H

/* Native Blackwell (sm_100 / sm_103) 2-CTA Cluster (cta_group::2) FlashAttention-4 BF16 Forward
 * built on 2-CTA tcgen05.mma.cta_group::2 (UTCHMMA.2CTA):
 *   - 512 Q-rows/cluster, 384 threads, 208/208/80 setmaxnreg, 6-stage K / 4-stage V half-K/V TMA,
 *     pure MUFU + f32x2 softmax, conditional O rescaling (diff_l2 <= 12), balanced causal pair-shift LPT,
 *     zero inner-loop mb_o_mma commits/waits (in-order tcgen05 pipeline completion via mb_s_full),
 *     optional norm output for training, and compact non-unrolled epilogue recovery for masked nonfinite V.
 *
 * Entry kernels (all 3 verified 0 B stack / 0 B spill across ptxas 13.0 sm_100a & sm_103a):
 *   - fa4_fwd_cg2_bf16_bhsd_d128 : BF16 2-CTA cta_group::2 persistent fwd (BHSD 3D TMA, 231,424 B SMEM)
 *   - fa4_fwd_cg2_bf16_bshd_d128 : BF16 2-CTA cta_group::2 persistent fwd (BSHD 4D TMA, 231,424 B SMEM)
 *   - fa4_fwd_cg2_fp8_bhsd_d128  : Native E4M3 FP8 2-CTA cta_group::2.kind::f8f6f4 fwd (BHSD 3D TMA, 165,888 B SMEM)
 *
 * Gating:
 *   - Auto-dispatches on physical Blackwell GPUs (cc >= 10, Sq >= 512, >= 8 clusters); ALIEN_ML_FA4_CG2=0/1 overrides.
 *   - Bypassed under SET_DETERMINISTIC 1.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>

enum {
    RT_FA4_CG2_LAUNCH_ATTR_CLUSTER_DIM = 4,
    RT_FA4_CG2_TMAP_SWIZZLE_64B        = 2,
    RT_FA4_CG2_SMEM_FWD_BF16           = 231424, /* 64 KB Q0/Q1 + 96 KB 6-stg K + 64 KB 4-stg V + mbarriers + align */
    RT_FA4_CG2_SMEM_FWD_FP8            = 165888  /* 32 KB Q0/Q1 + 64 KB 8-stg K + 64 KB 8-stg V + mbarriers + align */
};

typedef struct {
    int id;
    char pad[4];
    union {
        struct { unsigned int x, y, z; } cluster_dim;
        uint64_t pad64[8]; /* CUlaunchAttributeValue is 64 bytes -> CUlaunchAttribute is 72 bytes */
    } value;
} RtFa4Cg2LaunchAttr;

_Static_assert(sizeof(RtFa4Cg2LaunchAttr) == 72, "CUlaunchAttribute must be 72 bytes");

typedef struct {
    unsigned int gx, gy, gz;
    unsigned int bx, by, bz;
    unsigned int smem;
    CUstream stream;
    RtFa4Cg2LaunchAttr *attrs;
    unsigned int nattrs;
} RtFa4Cg2LaunchConfig;

typedef CUresult (*RtFa4Cg2LaunchExFn)(
    const RtFa4Cg2LaunchConfig *, CUfunction, void **, void **
);

/* === Reference CUDA source for RT_FLASH_FA4_CG2_SM100_PTX (do not compile directly) ===
 * Regeneration recipe (CUDA 13.0+ toolkit):
 *   nvcc -arch=compute_100f -ptx -O3 --use_fast_math fa4_fwd_cg2_sm100.cu -o fa4_fwd_cg2_sm100.ptx
 *   ptxas -arch=sm_100a -v fa4_fwd_cg2_sm100.ptx -o /dev/null   # verify 0 B stack / 0 B spill
 *   ptxas -arch=sm_103a -v fa4_fwd_cg2_sm100.ptx -o /dev/null   # verify 0 B stack / 0 B spill
 *
 * #include <stdint.h>
 *
 * struct alignas(64) Fa4TensorMap { uint64_t data[16]; };
 * extern __shared__ __align__(128) uint8_t fa4_dyn_smem[];
 *
 * __device__ __forceinline__ float fa4_max_nan(float a, float b) { float r; asm("max.NaN.f32 %0, %1, %2;" : "=f"(r) : "f"(a), "f"(b)); return r; }
 * __device__ __forceinline__ float fa4_exp2(float x) { float r; asm("ex2.approx.ftz.f32 %0, %1;" : "=f"(r) : "f"(x)); return r; }
 * __device__ __forceinline__ float fa4_lg2(float x) { float r; asm("lg2.approx.ftz.f32 %0, %1;" : "=f"(r) : "f"(x)); return r; }
 * __device__ __forceinline__ float fa4_logf(float x) { return fa4_lg2(x) * 0.6931471805599453f; }
 * __device__ __forceinline__ float fa4_rcp(float x) { float r; asm("rcp.rn.f32 %0, %1;" : "=f"(r) : "f"(x)); return r; }
 * __device__ __forceinline__ uint32_t fa4_pack_bf16(float lo, float hi) { uint32_t r; asm("cvt.rn.bf16x2.f32 %0, %2, %1;" : "=r"(r) : "f"(lo), "f"(hi)); return r; }
 * __device__ __forceinline__ float fa4_bf16_to_f32(uint16_t h) { uint32_t u = (uint32_t)h << 16; float r; asm("mov.b32 %0, %1;" : "=f"(r) : "r"(u)); return r; }
 * __device__ __forceinline__ float fa4_mul_zero_safe(float p, float x) {
 *     float r;
 *     asm("{\n .reg .pred nz;\n .reg .f32 prod;\n"
 *         " setp.neu.f32 nz, %1, 0f00000000;\n mul.f32 prod, %1, %2;\n selp.f32 %0, prod, 0f00000000, nz;\n}\n"
 *         : "=f"(r) : "f"(p), "f"(x));
 *     return r;
 * }
 * __device__ __forceinline__ void fa4_fma_f32x2(float &o0, float &o1, float a0, float a1, float b0, float b1, float c0, float c1) {
 *     asm("{\n .reg .b64 va, vb, vc, vd;\n"
 *         " mov.b64 va, {%2, %3}; mov.b64 vb, {%4, %5}; mov.b64 vc, {%6, %7};\n"
 *         " fma.rn.f32x2 vd, va, vb, vc;\n"
 *         " mov.b64 {%0, %1}, vd;\n}\n"
 *         : "=f"(o0), "=f"(o1) : "f"(a0), "f"(a1), "f"(b0), "f"(b1), "f"(c0), "f"(c1));
 * }
 * __device__ __forceinline__ void fa4_add_f32x2(float &o0, float &o1, float a0, float a1, float b0, float b1) {
 *     asm("{\n .reg .b64 va, vb, vd;\n"
 *         " mov.b64 va, {%2, %3}; mov.b64 vb, {%4, %5};\n"
 *         " add.rn.f32x2 vd, va, vb;\n"
 *         " mov.b64 {%0, %1}, vd;\n}\n"
 *         : "=f"(o0), "=f"(o1) : "f"(a0), "f"(a1), "f"(b0), "f"(b1));
 * }
 * __device__ __forceinline__ uint32_t fa4_ctarank() { uint32_t r; asm("mov.u32 %0, %%cluster_ctarank;" : "=r"(r)); return r; }
 * __device__ __forceinline__ uint32_t fa4_mapa_cta0(uint32_t addr) { uint32_t r; asm("mapa.shared::cluster.u32 %0, %1, 0;" : "=r"(r) : "r"(addr)); return r; }
 * __device__ __forceinline__ bool fa4_elect_one() {
 *     uint32_t pred;
 *     asm volatile("{\n .reg .pred p; .reg .u32 d; elect.sync d|p, 0xffffffff; selp.u32 %0, 1, 0, p;\n}\n" : "=r"(pred));
 *     return pred != 0u;
 * }
 * __device__ __forceinline__ void fa4_cluster_sync() { asm volatile("barrier.cluster.arrive.aligned;\n barrier.cluster.wait.aligned;\n" ::: "memory"); }
 * __device__ __forceinline__ void fa4_mb_init(uint32_t mb, uint32_t cnt) { asm volatile("mbarrier.init.shared::cta.b64 [%0], %1;\n" :: "r"(mb), "r"(cnt) : "memory"); }
 * __device__ __forceinline__ void fa4_mb_fence_init() { asm volatile("fence.mbarrier_init.release.cluster;\n" ::: "memory"); }
 * __device__ __forceinline__ void fa4_mb_arrive_cta0(uint32_t mb_cta0) { asm volatile("mbarrier.arrive.shared::cluster.b64 _, [%0];\n" :: "r"(mb_cta0) : "memory"); }
 * __device__ __forceinline__ void fa4_mb_arrive_tx_cta0(uint32_t mb_cta0, uint32_t tx_bytes) { asm volatile("mbarrier.arrive.expect_tx.shared::cluster.b64 _, [%0], %1;\n" :: "r"(mb_cta0), "r"(tx_bytes) : "memory"); }
 * __device__ __forceinline__ void fa4_mb_wait(uint32_t mb, uint32_t phase) {
 *     asm volatile("{\n .reg .pred p;\nL_W_%=:\n mbarrier.try_wait.parity.shared::cta.b64 p, [%0], %1, 10000000;\n @!p bra L_W_%=;\n}\n"
 *                  :: "r"(mb), "r"(phase) : "memory");
 * }
 * __device__ __forceinline__ void fa4_tma_3d_cg2(uint32_t dst, const void *tmap, uint32_t mb_cta0, int c0, int c1, int c2) {
 *     asm volatile("cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%0], [%1, {%2, %3, %4}], [%5];\n"
 *                  :: "r"(dst), "l"(tmap), "r"(c0), "r"(c1), "r"(c2), "r"(mb_cta0) : "memory");
 * }
 * __device__ __forceinline__ void fa4_tma_4d_cg2(uint32_t dst, const void *tmap, uint32_t mb_cta0, int c0, int c1, int c2, int c3) {
 *     asm volatile("cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%0], [%1, {%2, %3, %4, %5}], [%6];\n"
 *                  :: "r"(dst), "l"(tmap), "r"(c0), "r"(c1), "r"(c2), "r"(c3), "r"(mb_cta0) : "memory");
 * }
 * __device__ __forceinline__ void fa4_tmem_alloc_cg2(uint32_t smem_dst) {
 *     asm volatile("tcgen05.alloc.cta_group::2.sync.aligned.shared::cta.b32 [%0], 512;\n" :: "r"(smem_dst) : "memory");
 *     asm volatile("tcgen05.relinquish_alloc_permit.cta_group::2.sync.aligned;\n" ::: "memory");
 * }
 * __device__ __forceinline__ void fa4_tmem_dealloc_cg2(uint32_t taddr) { asm volatile("tcgen05.dealloc.cta_group::2.sync.aligned.b32 %0, 512;\n" :: "r"(taddr) : "memory"); }
 * __device__ __forceinline__ void fa4_tmem_fence_after() { asm volatile("tcgen05.fence::after_thread_sync;\n" ::: "memory"); }
 * __device__ __forceinline__ void fa4_tmem_fence_before() { asm volatile("tcgen05.fence::before_thread_sync;\n" ::: "memory"); }
 * __device__ __forceinline__ void fa4_umma_commit_cg2_both(uint32_t mb_cta0) {
 *     uint16_t mask = 0x3u;
 *     asm volatile("tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%0], %1;\n"
 *                  :: "r"(mb_cta0), "h"(mask) : "memory");
 * }
 * template <int N> __device__ __forceinline__ void fa4_reg_inc() { asm volatile("setmaxnreg.inc.sync.aligned.u32 %0;\n" :: "n"(N)); }
 * template <int N> __device__ __forceinline__ void fa4_reg_dec() { asm volatile("setmaxnreg.dec.sync.aligned.u32 %0;\n" :: "n"(N)); }
 * __device__ __forceinline__ void fa4_tmem_ld_x32_nowait(uint32_t taddr, float r[32]) {
 *     asm volatile(
 *         "tcgen05.ld.sync.aligned.32x32b.x32.b32 "
 *         "{%0,%1,%2,%3,%4,%5,%6,%7,%8,%9,%10,%11,%12,%13,%14,%15,"
 *         "%16,%17,%18,%19,%20,%21,%22,%23,%24,%25,%26,%27,%28,%29,%30,%31}, [%32];\n"
 *         : "=f"(r[0]),"=f"(r[1]),"=f"(r[2]),"=f"(r[3]),"=f"(r[4]),"=f"(r[5]),"=f"(r[6]),"=f"(r[7]),
 *           "=f"(r[8]),"=f"(r[9]),"=f"(r[10]),"=f"(r[11]),"=f"(r[12]),"=f"(r[13]),"=f"(r[14]),"=f"(r[15]),
 *           "=f"(r[16]),"=f"(r[17]),"=f"(r[18]),"=f"(r[19]),"=f"(r[20]),"=f"(r[21]),"=f"(r[22]),"=f"(r[23]),
 *           "=f"(r[24]),"=f"(r[25]),"=f"(r[26]),"=f"(r[27]),"=f"(r[28]),"=f"(r[29]),"=f"(r[30]),"=f"(r[31])
 *         : "r"(taddr));
 * }
 * __device__ __forceinline__ void fa4_tmem_wait_ld() { asm volatile("tcgen05.wait::ld.sync.aligned;\n" ::: "memory"); }
 * __device__ __forceinline__ void fa4_tmem_wait_st() { asm volatile("tcgen05.wait::st.sync.aligned;\n" ::: "memory"); }
 * __device__ __forceinline__ void fa4_tmem_ld_x32(uint32_t taddr, float r[32]) { fa4_tmem_ld_x32_nowait(taddr, r); fa4_tmem_wait_ld(); }
 * __device__ __forceinline__ void fa4_tmem_st_x32_f32_nowait(uint32_t taddr, const float r[32]) {
 *     asm volatile(
 *         "tcgen05.st.sync.aligned.32x32b.x32.b32 [%0], "
 *         "{%1,%2,%3,%4,%5,%6,%7,%8,%9,%10,%11,%12,%13,%14,%15,%16,"
 *         "%17,%18,%19,%20,%21,%22,%23,%24,%25,%26,%27,%28,%29,%30,%31,%32};\n"
 *         :: "r"(taddr),
 *            "f"(r[0]),"f"(r[1]),"f"(r[2]),"f"(r[3]),"f"(r[4]),"f"(r[5]),"f"(r[6]),"f"(r[7]),
 *            "f"(r[8]),"f"(r[9]),"f"(r[10]),"f"(r[11]),"f"(r[12]),"f"(r[13]),"f"(r[14]),"f"(r[15]),
 *            "f"(r[16]),"f"(r[17]),"f"(r[18]),"f"(r[19]),"f"(r[20]),"f"(r[21]),"f"(r[22]),"f"(r[23]),
 *            "f"(r[24]),"f"(r[25]),"f"(r[26]),"f"(r[27]),"f"(r[28]),"f"(r[29]),"f"(r[30]),"f"(r[31])
 *         : "memory");
 * }
 * __device__ __forceinline__ void fa4_tmem_st_x16_u32_nowait(uint32_t taddr, const uint32_t r[16]) {
 *     asm volatile(
 *         "tcgen05.st.sync.aligned.32x32b.x16.b32 [%0], "
 *         "{%1,%2,%3,%4,%5,%6,%7,%8,%9,%10,%11,%12,%13,%14,%15,%16};\n"
 *         :: "r"(taddr),
 *            "r"(r[0]),"r"(r[1]),"r"(r[2]),"r"(r[3]),"r"(r[4]),"r"(r[5]),"r"(r[6]),"r"(r[7]),
 *            "r"(r[8]),"r"(r[9]),"r"(r[10]),"r"(r[11]),"r"(r[12]),"r"(r[13]),"r"(r[14]),"r"(r[15])
 *         : "memory");
 * }
 * __device__ __forceinline__ uint64_t fa4_sdesc_kmajor_128b(uint32_t smem_addr) { return 0x4000404000010000ULL | (uint64_t)((smem_addr & 0x3FFFFu) >> 4); }
 * __device__ __forceinline__ uint64_t fa4_sdesc_mn_bf16_128b(uint32_t smem_addr) { return 0x4000404004000000ULL | (uint64_t)((smem_addr & 0x3FFFFu) >> 4); }
 * __device__ __forceinline__ void fa4_umma_cg2_ss_bf16_kk(uint32_t d_tmem, uint32_t sa_q, uint32_t sa_k_half) {
 *     uint64_t da = fa4_sdesc_kmajor_128b(sa_q);
 *     uint64_t db = fa4_sdesc_kmajor_128b(sa_k_half);
 *     const uint32_t idesc = 0x10200490u;
 *     #pragma unroll
 *     for (int slab = 0; slab < 2; ++slab) {
 *         uint64_t da_s = da + (uint64_t)(slab * 1024);
 *         uint64_t db_s = db + (uint64_t)(slab * 512);
 *         #pragma unroll
 *         for (int k = 0; k < 4; ++k) {
 *             if (slab == 0 && k == 0)
 *                 asm volatile("tcgen05.mma.cta_group::2.kind::f16 [%0], %1, %2, %3, 0;\n" :: "r"(d_tmem), "l"(da_s+k*2), "l"(db_s+k*2), "r"(idesc) : "memory");
 *             else
 *                 asm volatile("tcgen05.mma.cta_group::2.kind::f16 [%0], %1, %2, %3, 1;\n" :: "r"(d_tmem), "l"(da_s+k*2), "l"(db_s+k*2), "r"(idesc) : "memory");
 *         }
 *     }
 * }
 * __device__ __forceinline__ void fa4_umma_cg2_ts_bf16_mn(uint32_t d_tmem, uint32_t a_tmem, uint32_t sa_v_half, bool acc_d) {
 *     uint64_t db = fa4_sdesc_mn_bf16_128b(sa_v_half);
 *     const uint32_t idesc = 0x10210490u;
 *     #pragma unroll
 *     for (int k = 0; k < 8; ++k) {
 *         uint32_t a_k = a_tmem + (uint32_t)(k * 8);
 *         uint64_t b_k = db + (uint64_t)(k * 128);
 *         if (k == 0 && !acc_d)
 *             asm volatile("tcgen05.mma.cta_group::2.kind::f16 [%0], [%1], %2, %3, 0;\n" :: "r"(d_tmem), "r"(a_k), "l"(b_k), "r"(idesc) : "memory");
 *         else
 *             asm volatile("tcgen05.mma.cta_group::2.kind::f16 [%0], [%1], %2, %3, 1;\n" :: "r"(d_tmem), "r"(a_k), "l"(b_k), "r"(idesc) : "memory");
 *     }
 * }
 *
 * // V11c Production 2-CTA Cluster BF16 Forward (0 inner-loop mb_o_mma, 0 B stack/spill):
 * //   - Cluster-symmetric 512 Q-rows/cluster (6K/4V half-K/V TMA), causal masked non-finite V recovery
 * template <bool BSHD>
 * __device__ __forceinline__ void fa4_fwd_cg2_prod_impl(
 *     const Fa4TensorMap &tmq, const Fa4TensorMap &tmk_h, const Fa4TensorMap &tmv_h,
 *     const uint16_t *__restrict__ Q, const uint16_t *__restrict__ K, const uint16_t *__restrict__ V,
 *     uint16_t *__restrict__ O, float *__restrict__ LSE, float *__restrict__ norm,
 *     int B, int Hq, int Hkv, int Sq, int Sk, float scale, int causal
 * ) {
 *     constexpr int K_STAGES = 6;
 *     constexpr int V_STAGES = 4;
 *     const uint32_t raw_sa = (uint32_t)__cvta_generic_to_shared(fa4_dyn_smem);
 *     const uint32_t sm = (raw_sa + 1023u) & ~1023u;
 *     const uint32_t s_Q0     = sm +      0u;
 *     const uint32_t s_Q1     = sm +  32768u;
 *     const uint32_t s_K_base = sm +  65536u;
 *     const uint32_t s_V_base = s_K_base + (uint32_t)K_STAGES * 16384u;
 *     const uint32_t mb_base  = s_V_base + (uint32_t)V_STAGES * 16384u;
 *
 *     const uint32_t mb_q0_full = mb_base +   0u;
 *     const uint32_t mb_q0_free = mb_base +   8u;
 *     const uint32_t mb_q1_full = mb_base +  16u;
 *     const uint32_t mb_q1_free = mb_base +  24u;
 *     const uint32_t mb_k_full  = mb_base +  32u;
 *     const uint32_t mb_k_free  = mb_k_full + (uint32_t)K_STAGES * 8u;
 *     const uint32_t mb_v_full  = mb_k_free + (uint32_t)K_STAGES * 8u;
 *     const uint32_t mb_v_free  = mb_v_full + (uint32_t)V_STAGES * 8u;
 *     const uint32_t mb_s0_full = mb_v_free + (uint32_t)V_STAGES * 8u;
 *     const uint32_t mb_s1_full = mb_s0_full +  8u;
 *     const uint32_t mb_p0_full = mb_s0_full + 16u;
 *     const uint32_t mb_p1_full = mb_s0_full + 24u;
 *     const uint32_t mb_o0_mma  = mb_s0_full + 32u;
 *     const uint32_t mb_o1_mma  = mb_s0_full + 40u;
 *     const uint32_t mb_o0_done = mb_s0_full + 48u;
 *     const uint32_t mb_o1_done = mb_s0_full + 56u;
 *     uint32_t *s_tmem = reinterpret_cast<uint32_t *>(fa4_dyn_smem + (mb_base - raw_sa) + 512u);
 *
 *     const uint32_t cta = fa4_ctarank();
 *     const int tid = threadIdx.x;
 *     const int warp = tid >> 5;
 *     const int wg = tid >> 7;
 *     const int ltid = tid & 127;
 *     const int lwarp = warp & 3;
 *
 *     if (tid == 0) {
 *         fa4_mb_init(mb_q0_full, 2u); fa4_mb_init(mb_q0_free, 1u);
 *         fa4_mb_init(mb_q1_full, 2u); fa4_mb_init(mb_q1_free, 1u);
 *         #pragma unroll
 *         for (int s = 0; s < K_STAGES; ++s) { fa4_mb_init(mb_k_full + (uint32_t)s * 8u, 2u); fa4_mb_init(mb_k_free + (uint32_t)s * 8u, 1u); }
 *         #pragma unroll
 *         for (int s = 0; s < V_STAGES; ++s) { fa4_mb_init(mb_v_full + (uint32_t)s * 8u, 2u); fa4_mb_init(mb_v_free + (uint32_t)s * 8u, 1u); }
 *         fa4_mb_init(mb_s0_full, 1u); fa4_mb_init(mb_s1_full, 1u);
 *         fa4_mb_init(mb_p0_full, 256u); fa4_mb_init(mb_p1_full, 256u);
 *         fa4_mb_init(mb_o0_mma, 1u); fa4_mb_init(mb_o1_mma, 1u);
 *         fa4_mb_init(mb_o0_done, 256u); fa4_mb_init(mb_o1_done, 256u);
 *         fa4_mb_fence_init();
 *     }
 *     __syncthreads();
 *     if (warp == 8) { fa4_tmem_alloc_cg2(mb_base + 512u); fa4_tmem_fence_before(); }
 *     __syncthreads();
 *     fa4_cluster_sync();
 *     fa4_tmem_fence_after();
 *     const uint32_t tmem_base = s_tmem[0];
 *
 *     const int nqp = (Sq + 511) >> 9;
 *     const int groups = Hq / Hkv;
 *     const int nwork = B * Hq * nqp;
 *     const int nclusters = gridDim.x >> 1;
 *     const int cid = blockIdx.x >> 1;
 *     const int nwaves = (nwork + nclusters - 1) / nclusters;
 *
 *     auto decode_w = [&](int widx, int &b, int &h, int &kh, int &q0, int &nt0, int &nt1, int &nt) {
 *         int bh_tot = B * Hq;
 *         int qp_rev = widx / bh_tot;
 *         int bh = widx - qp_rev * bh_tot;
 *         int qp_ord = causal ? (nqp - 1 - qp_rev) : qp_rev;
 *         b = bh / Hq; h = bh - b * Hq; kh = h / groups;
 *         q0 = qp_ord << 9;
 *         int q0_end = (q0 + 256) < Sq ? (q0 + 256) : Sq;
 *         int q1_end = (q0 + 512) < Sq ? (q0 + 512) : Sq;
 *         int lim0 = (q0 < Sq) ? (causal ? (q0_end < Sk ? q0_end : Sk) : Sk) : 0;
 *         int lim1 = (q0 + 256 < Sq) ? (causal ? (q1_end < Sk ? q1_end : Sk) : Sk) : 0;
 *         nt0 = (lim0 + 127) >> 7;
 *         nt1 = (lim1 + 127) >> 7;
 *         nt  = (nt1 > nt0) ? nt1 : nt0;
 *     };
 *
 *     if (wg == 2) {
 *         fa4_reg_dec<80>();
 *         if (warp == 9) {
 *             if (fa4_elect_one()) {
 *                 const uint32_t mb_q0_full_0 = fa4_mapa_cta0(mb_q0_full);
 *                 const uint32_t mb_q1_full_0 = fa4_mapa_cta0(mb_q1_full);
 *                 uint32_t w0_iter = 0u, w1_iter = 0u, kv_step = 0u;
 *                 int k_stg = 0, v_stg = 0; uint32_t k_ph = 0u, v_ph = 0u;
 *                 for (int wave = 0; wave < nwaves; ++wave) {
 *                     int sh = (causal && (B * Hq) > nclusters && nqp <= 8 && nclusters >= 8) ? ((nclusters >> 1) - 2) : 0;
 *                     int base_c = (sh > 0) ? ((cid + (wave >> 1) * sh) % nclusters) : cid;
 *                     int slot = (causal && (wave & 1)) ? (nclusters - 1 - base_c) : base_c;
 *                     int widx = wave * nclusters + slot;
 *                     if (widx >= nwork) continue;
 *                     int b, h, kh, q0, nt0, nt1, nt;
 *                     decode_w(widx, b, h, kh, q0, nt0, nt1, nt);
 *                     if (nt <= 0) continue;
 *                     int bh = b * Hq + h;
 *                     if (nt0 > 0) {
 *                         if (w0_iter > 0u) fa4_mb_wait(mb_q0_free, (w0_iter - 1u) & 1u);
 *                         int q0_my = q0 + (int)(cta << 7);
 *                         fa4_mb_arrive_tx_cta0(mb_q0_full_0, 32768u);
 *                         if constexpr (!BSHD) {
 *                             fa4_tma_3d_cg2(s_Q0,          &tmq, mb_q0_full_0,  0, q0_my, bh);
 *                             fa4_tma_3d_cg2(s_Q0 + 16384u, &tmq, mb_q0_full_0, 64, q0_my, bh);
 *                         } else {
 *                             fa4_tma_4d_cg2(s_Q0,          &tmq, mb_q0_full_0,  0, h, q0_my, b);
 *                             fa4_tma_4d_cg2(s_Q0 + 16384u, &tmq, mb_q0_full_0, 64, h, q0_my, b);
 *                         }
 *                         ++w0_iter;
 *                     }
 *                     if (nt1 > 0) {
 *                         if (w1_iter > 0u) fa4_mb_wait(mb_q1_free, (w1_iter - 1u) & 1u);
 *                         int q1_my = q0 + 256 + (int)(cta << 7);
 *                         fa4_mb_arrive_tx_cta0(mb_q1_full_0, 32768u);
 *                         if constexpr (!BSHD) {
 *                             fa4_tma_3d_cg2(s_Q1,          &tmq, mb_q1_full_0,  0, q1_my, bh);
 *                             fa4_tma_3d_cg2(s_Q1 + 16384u, &tmq, mb_q1_full_0, 64, q1_my, bh);
 *                         } else {
 *                             fa4_tma_4d_cg2(s_Q1,          &tmq, mb_q1_full_0,  0, h, q1_my, b);
 *                             fa4_tma_4d_cg2(s_Q1 + 16384u, &tmq, mb_q1_full_0, 64, h, q1_my, b);
 *                         }
 *                         ++w1_iter;
 *                     }
 *                     int bkh = b * Hkv + kh;
 *                     for (int ti = 0; ti < nt; ++ti, ++kv_step) {
 *                         int k0 = ti << 7;
 *                         uint32_t mb_kf_0 = fa4_mapa_cta0(mb_k_full + (uint32_t)k_stg * 8u);
 *                         if (kv_step >= (uint32_t)K_STAGES) fa4_mb_wait(mb_k_free + (uint32_t)k_stg * 8u, k_ph ^ 1u);
 *                         fa4_mb_arrive_tx_cta0(mb_kf_0, 16384u);
 *                         if constexpr (!BSHD) {
 *                             fa4_tma_3d_cg2(s_K_base + (uint32_t)k_stg * 16384u,         &tmk_h, mb_kf_0,  0, k0 + (int)(cta << 6), bkh);
 *                             fa4_tma_3d_cg2(s_K_base + (uint32_t)k_stg * 16384u + 8192u, &tmk_h, mb_kf_0, 64, k0 + (int)(cta << 6), bkh);
 *                         } else {
 *                             fa4_tma_4d_cg2(s_K_base + (uint32_t)k_stg * 16384u,         &tmk_h, mb_kf_0,  0, kh, k0 + (int)(cta << 6), b);
 *                             fa4_tma_4d_cg2(s_K_base + (uint32_t)k_stg * 16384u + 8192u, &tmk_h, mb_kf_0, 64, kh, k0 + (int)(cta << 6), b);
 *                         }
 *                         uint32_t mb_vf_0 = fa4_mapa_cta0(mb_v_full + (uint32_t)v_stg * 8u);
 *                         if (kv_step >= (uint32_t)V_STAGES) fa4_mb_wait(mb_v_free + (uint32_t)v_stg * 8u, v_ph ^ 1u);
 *                         fa4_mb_arrive_tx_cta0(mb_vf_0, 16384u);
 *                         if constexpr (!BSHD) {
 *                             fa4_tma_3d_cg2(s_V_base + (uint32_t)v_stg * 16384u, &tmv_h, mb_vf_0, (int)(cta << 6), k0, bkh);
 *                         } else {
 *                             fa4_tma_4d_cg2(s_V_base + (uint32_t)v_stg * 16384u, &tmv_h, mb_vf_0, (int)(cta << 6), kh, k0, b);
 *                         }
 *                         if (++k_stg == K_STAGES) { k_stg = 0; k_ph ^= 1u; }
 *                         if (++v_stg == V_STAGES) { v_stg = 0; v_ph ^= 1u; }
 *                     }
 *                 }
 *             }
 *         } else if (warp == 8) {
 *             if (cta == 0u && fa4_elect_one()) {
 *                 uint32_t w0_iter = 0u, w1_iter = 0u, s0_step = 0u, s1_step = 0u;
 *                 int k_stg = 0, v_stg = 0; uint32_t k_ph = 0u, v_ph = 0u;
 *                 for (int wave = 0; wave < nwaves; ++wave) {
 *                     int sh = (causal && (B * Hq) > nclusters && nqp <= 8 && nclusters >= 8) ? ((nclusters >> 1) - 2) : 0;
 *                     int base_c = (sh > 0) ? ((cid + (wave >> 1) * sh) % nclusters) : cid;
 *                     int slot = (causal && (wave & 1)) ? (nclusters - 1 - base_c) : base_c;
 *                     int widx = wave * nclusters + slot;
 *                     if (widx >= nwork) continue;
 *                     int b, h, kh, q0, nt0, nt1, nt;
 *                     decode_w(widx, b, h, kh, q0, nt0, nt1, nt);
 *                     if (nt <= 0) continue;
 *                     if (nt0 > 0) fa4_mb_wait(mb_q0_full, w0_iter & 1u);
 *                     if (nt1 > 0) fa4_mb_wait(mb_q1_full, w1_iter & 1u);
 *                     {
 *                         fa4_mb_wait(mb_k_full + (uint32_t)k_stg * 8u, k_ph);
 *                         if (nt0 > 0) {
 *                             fa4_umma_cg2_ss_bf16_kk(tmem_base + 256u, s_Q0, s_K_base + (uint32_t)k_stg * 16384u);
 *                             fa4_umma_commit_cg2_both(mb_s0_full);
 *                             if (nt0 == 1) fa4_umma_commit_cg2_both(mb_q0_free);
 *                         }
 *                         if (nt1 > 0) {
 *                             fa4_umma_cg2_ss_bf16_kk(tmem_base + 384u, s_Q1, s_K_base + (uint32_t)k_stg * 16384u);
 *                             fa4_umma_commit_cg2_both(mb_s1_full);
 *                             if (nt1 == 1) fa4_umma_commit_cg2_both(mb_q1_free);
 *                         }
 *                         fa4_umma_commit_cg2_both(mb_k_free + (uint32_t)k_stg * 8u);
 *                         if (++k_stg == K_STAGES) { k_stg = 0; k_ph ^= 1u; }
 *                     }
 *                     for (int ti = 0; ti < nt; ++ti) {
 *                         bool has_nxt_k = (ti + 1 < nt);
 *                         bool waited_v = false, waited_kn = false;
 *                         if (ti < nt0) {
 *                             if (w0_iter > 0u && ti == 0) { fa4_mb_wait(mb_o0_done, (w0_iter - 1u) & 1u); fa4_tmem_fence_after(); }
 *                             fa4_mb_wait(mb_p0_full, s0_step & 1u); fa4_tmem_fence_after();
 *                             fa4_mb_wait(mb_v_full + (uint32_t)v_stg * 8u, v_ph); waited_v = true;
 *                             fa4_umma_cg2_ts_bf16_mn(tmem_base + 0u, tmem_base + 256u, s_V_base + (uint32_t)v_stg * 16384u, ti > 0);
 *                             if (ti == nt0 - 1) fa4_umma_commit_cg2_both(mb_o0_mma);
 *                             ++s0_step;
 *                             if (ti + 1 < nt0) {
 *                                 fa4_mb_wait(mb_k_full + (uint32_t)k_stg * 8u, k_ph); waited_kn = true;
 *                                 fa4_umma_cg2_ss_bf16_kk(tmem_base + 256u, s_Q0, s_K_base + (uint32_t)k_stg * 16384u);
 *                                 fa4_umma_commit_cg2_both(mb_s0_full);
 *                                 if (ti + 1 == nt0 - 1) fa4_umma_commit_cg2_both(mb_q0_free);
 *                             }
 *                         }
 *                         if (ti < nt1) {
 *                             if (w1_iter > 0u && ti == 0) { fa4_mb_wait(mb_o1_done, (w1_iter - 1u) & 1u); fa4_tmem_fence_after(); }
 *                             fa4_mb_wait(mb_p1_full, s1_step & 1u); fa4_tmem_fence_after();
 *                             if (!waited_v) { fa4_mb_wait(mb_v_full + (uint32_t)v_stg * 8u, v_ph); waited_v = true; }
 *                             fa4_umma_cg2_ts_bf16_mn(tmem_base + 128u, tmem_base + 384u, s_V_base + (uint32_t)v_stg * 16384u, ti > 0);
 *                             if (ti == nt1 - 1) fa4_umma_commit_cg2_both(mb_o1_mma);
 *                             ++s1_step;
 *                             if (ti + 1 < nt1) {
 *                                 if (!waited_kn) { fa4_mb_wait(mb_k_full + (uint32_t)k_stg * 8u, k_ph); waited_kn = true; }
 *                                 fa4_umma_cg2_ss_bf16_kk(tmem_base + 384u, s_Q1, s_K_base + (uint32_t)k_stg * 16384u);
 *                                 fa4_umma_commit_cg2_both(mb_s1_full);
 *                                 if (ti + 1 == nt1 - 1) fa4_umma_commit_cg2_both(mb_q1_free);
 *                             }
 *                         }
 *                         fa4_umma_commit_cg2_both(mb_v_free + (uint32_t)v_stg * 8u);
 *                         if (++v_stg == V_STAGES) { v_stg = 0; v_ph ^= 1u; }
 *                         if (has_nxt_k) {
 *                             fa4_umma_commit_cg2_both(mb_k_free + (uint32_t)k_stg * 8u);
 *                             if (++k_stg == K_STAGES) { k_stg = 0; k_ph ^= 1u; }
 *                         }
 *                     }
 *                     if (nt0 > 0) ++w0_iter;
 *                     if (nt1 > 0) ++w1_iter;
 *                 }
 *             }
 *         }
 *         fa4_tmem_fence_before();
 *         fa4_cluster_sync();
 *         if (warp == 8) { fa4_tmem_fence_after(); fa4_tmem_dealloc_cg2(tmem_base); }
 *         return;
 *     } else {
 *         fa4_reg_inc<208>();
 *         const uint32_t warp_lane_off = (uint32_t)lwarp << 21;
 *         const uint32_t tmem_o     = (tmem_base + (wg == 0 ?   0u : 128u)) | warp_lane_off;
 *         const uint32_t tmem_s     = (tmem_base + (wg == 0 ? 256u : 384u)) | warp_lane_off;
 *         const uint32_t mb_s_full  = (wg == 0) ? mb_s0_full : mb_s1_full;
 *         const uint32_t mb_p_full0 = fa4_mapa_cta0((wg == 0) ? mb_p0_full : mb_p1_full);
 *         const uint32_t mb_o_mma   = (wg == 0) ? mb_o0_mma  : mb_o1_mma;
 *         const uint32_t mb_o_done0 = fa4_mapa_cta0((wg == 0) ? mb_o0_done : mb_o1_done);
 *         const float sl2 = scale * 1.4426950408889634f;
 *         const float ninf = -__int_as_float(0x7f800000);
 *         uint32_t s_step = 0u, w_iter = 0u;
 *
 *         for (int wave = 0; wave < nwaves; ++wave) {
 *             int sh = (causal && (B * Hq) > nclusters && nqp <= 8 && nclusters >= 8) ? ((nclusters >> 1) - 2) : 0;
 *             int base_c = (sh > 0) ? ((cid + (wave >> 1) * sh) % nclusters) : cid;
 *             int slot = (causal && (wave & 1)) ? (nclusters - 1 - base_c) : base_c;
 *             int widx = wave * nclusters + slot;
 *             if (widx >= nwork) continue;
 *             int b, h, kh, q0, nt0, nt1, nt;
 *             decode_w(widx, b, h, kh, q0, nt0, nt1, nt);
 *             const int nt_my = (wg == 0) ? nt0 : nt1;
 *             const int q0_grp = q0 + (wg == 0 ? 0 : 256);
 *             const int q_base = q0_grp + (int)(cta << 7);
 *             const int qi = q_base + ltid;
 *             float m_row = ninf;
 *             float l_row = 0.0f;
 *
 *             for (int ti = 0; ti < nt_my; ++ti, ++s_step) {
 *                 const int k0 = ti << 7;
 *                 fa4_mb_wait(mb_s_full, s_step & 1u);
 *                 fa4_tmem_fence_after();
 *
 *                 float s0[32], s1[32], s2[32], s3[32];
 *                 fa4_tmem_ld_x32_nowait(tmem_s +  0u, s0);
 *                 fa4_tmem_ld_x32_nowait(tmem_s + 32u, s1);
 *                 fa4_tmem_ld_x32_nowait(tmem_s + 64u, s2);
 *                 fa4_tmem_ld_x32_nowait(tmem_s + 96u, s3);
 *                 fa4_tmem_wait_ld();
 *
 *                 const bool full = (k0 + 128 <= Sk) && (q_base + 128 <= Sq) && (!causal || (k0 + 127 <= q_base));
 *                 const int lim_k = (qi < Sq) ? (causal ? ((qi + 1) < Sk ? (qi + 1) : Sk) : Sk) : 0;
 *                 float mx0 = m_row, mx1 = ninf, mx2 = ninf, mx3 = ninf;
 *                 if (full) {
 *                     #pragma unroll
 *                     for (int j = 0; j < 32; ++j) {
 *                         mx0 = fa4_max_nan(mx0, s0[j]); mx1 = fa4_max_nan(mx1, s1[j]);
 *                         mx2 = fa4_max_nan(mx2, s2[j]); mx3 = fa4_max_nan(mx3, s3[j]);
 *                     }
 *                 } else {
 *                     #pragma unroll
 *                     for (int j = 0; j < 32; ++j) {
 *                         if (k0 +  0 + j >= lim_k) s0[j] = ninf;
 *                         if (k0 + 32 + j >= lim_k) s1[j] = ninf;
 *                         if (k0 + 64 + j >= lim_k) s2[j] = ninf;
 *                         if (k0 + 96 + j >= lim_k) s3[j] = ninf;
 *                         mx0 = fa4_max_nan(mx0, s0[j]); mx1 = fa4_max_nan(mx1, s1[j]);
 *                         mx2 = fa4_max_nan(mx2, s2[j]); mx3 = fa4_max_nan(mx3, s3[j]);
 *                     }
 *                 }
 *                 const float m_cand = fa4_max_nan(fa4_max_nan(mx0, mx1), fa4_max_nan(mx2, mx3));
 *                 float alpha = 1.0f;
 *                 if (m_row == ninf) {
 *                     m_row = m_cand;
 *                 } else if (m_cand != m_row) {
 *                     float diff_l2 = (m_cand - m_row) * sl2;
 *                     if (!(isfinite(m_cand) && isfinite(m_row) && (diff_l2 <= 12.0f))) {
 *                         alpha = fa4_exp2(m_row * sl2 - m_cand * sl2);
 *                         m_row = m_cand;
 *                     }
 *                 }
 *                 const float neg_mm = (m_row == ninf) ? 0.0f : (-m_row * sl2);
 *                 l_row *= alpha;
 *
 *                 float la0 = 0.0f, la1 = 0.0f;
 *                 uint32_t pq[16];
 *                 #define PROD_EXP(ARR, TOFF) do { \
 *                     _Pragma("unroll") \
 *                     for (int j = 0; j < 16; j += 2) { \
 *                         float x0, x1, x2, x3; \
 *                         fa4_fma_f32x2(x0, x1, (ARR)[2*j+0], (ARR)[2*j+1], sl2, sl2, neg_mm, neg_mm); \
 *                         fa4_fma_f32x2(x2, x3, (ARR)[2*j+2], (ARR)[2*j+3], sl2, sl2, neg_mm, neg_mm); \
 *                         float a0 = fa4_exp2(x0), a1 = fa4_exp2(x1), a2 = fa4_exp2(x2), a3 = fa4_exp2(x3); \
 *                         fa4_add_f32x2(la0, la1, la0, la1, a0, a1); \
 *                         fa4_add_f32x2(la0, la1, la0, la1, a2, a3); \
 *                         pq[j + 0] = fa4_pack_bf16(a0, a1); \
 *                         pq[j + 1] = fa4_pack_bf16(a2, a3); \
 *                     } \
 *                     fa4_tmem_st_x16_u32_nowait(tmem_s + (TOFF), pq); \
 *                 } while (0)
 *                 PROD_EXP(s0,  0u); PROD_EXP(s1, 16u); PROD_EXP(s2, 32u); PROD_EXP(s3, 48u);
 *                 fa4_tmem_wait_st();
 *                 #undef PROD_EXP
 *                 l_row += la0 + la1;
 *
 *                 // O_{ti-1} was issued before S_{ti} on the in-order tcgen05 pipeline, so mb_s_full ALREADY guarantees O_{ti-1} completion!
 *                 if (ti > 0 && __any_sync(0xffffffffu, alpha != 1.0f)) {
 *                     #pragma unroll
 *                     for (int blk = 0; blk < 4; ++blk) {
 *                         float ob[32];
 *                         fa4_tmem_ld_x32(tmem_o + (uint32_t)(blk * 32), ob);
 *                         #pragma unroll
 *                         for (int j = 0; j < 32; j += 2) fa4_fma_f32x2(ob[j], ob[j+1], ob[j], ob[j+1], alpha, alpha, 0.0f, 0.0f);
 *                         fa4_tmem_st_x32_f32_nowait(tmem_o + (uint32_t)(blk * 32), ob);
 *                         fa4_tmem_wait_st();
 *                     }
 *                 }
 *                 fa4_tmem_fence_before();
 *                 fa4_mb_arrive_cta0(mb_p_full0);
 *             }
 *
 *             if (nt_my > 0) {
 *                 fa4_mb_wait(mb_o_mma, w_iter & 1u);
 *                 fa4_tmem_fence_after();
 *                 ++w_iter;
 *             }
 *             const float inv_l = (l_row == 0.0f) ? 0.0f : fa4_rcp(l_row);
 *             const uint64_t q_off = BSHD
 *                 ? ((((uint64_t)b * (uint64_t)Sq + (uint64_t)qi) * (uint64_t)Hq + (uint64_t)h) * 128ULL)
 *                 : ((((uint64_t)b * (uint64_t)Hq + (uint64_t)h) * (uint64_t)Sq + (uint64_t)qi) * 128ULL);
 *             uint32_t *dst = reinterpret_cast<uint32_t *>(O + q_off);
 *             float chk0 = 0.0f, chk1 = 0.0f;
 *             #pragma unroll
 *             for (int blk = 0; blk < 4; ++blk) {
 *                 float ob[32];
 *                 if (nt_my > 0) fa4_tmem_ld_x32(tmem_o + (uint32_t)(blk * 32), ob);
 *                 else { for (int j = 0; j < 32; ++j) ob[j] = 0.0f; }
 *                 if (qi < Sq) {
 *                     #pragma unroll
 *                     for (int j = 0; j < 16; j += 4) {
 *                         float x0 = ob[2*j+0]*inv_l, x1 = ob[2*j+1]*inv_l, x2 = ob[2*j+2]*inv_l, x3 = ob[2*j+3]*inv_l;
 *                         float x4 = ob[2*j+4]*inv_l, x5 = ob[2*j+5]*inv_l, x6 = ob[2*j+6]*inv_l, x7 = ob[2*j+7]*inv_l;
 *                         fa4_add_f32x2(chk0, chk1, chk0, chk1, x0 + x2, x1 + x3);
 *                         fa4_add_f32x2(chk0, chk1, chk0, chk1, x4 + x6, x5 + x7);
 *                         uint4 v4 = { fa4_pack_bf16(x0, x1), fa4_pack_bf16(x2, x3), fa4_pack_bf16(x4, x5), fa4_pack_bf16(x6, x7) };
 *                         *reinterpret_cast<uint4 *>(dst + blk * 16 + j) = v4;
 *                     }
 *                 }
 *             }
 *             if (qi < Sq) {
 *                 if (__builtin_expect(!isfinite(chk0 + chk1) && isfinite(m_row) && isfinite(l_row) && l_row > 0.0f, 0)) {
 *                     const int lim_k = causal ? ((qi + 1) < Sk ? (qi + 1) : Sk) : Sk;
 *                     const float neg_mm = -m_row * sl2;
 *                     const uint64_t kv_base = BSHD
 *                         ? (((uint64_t)b * (uint64_t)Sk * (uint64_t)Hkv + (uint64_t)kh) * 128ULL)
 *                         : (((uint64_t)b * (uint64_t)Hkv + (uint64_t)kh) * (uint64_t)Sk * 128ULL);
 *                     const uint64_t kv_stride = BSHD ? ((uint64_t)Hkv * 128ULL) : 128ULL;
 *                     const uint16_t *qr = Q + q_off;
 *                     #pragma unroll 1
 *                     for (int d = 0; d < 128; d += 2) {
 *                         float acc0 = 0.0f, acc1 = 0.0f;
 *                         #pragma unroll 1
 *                         for (int k = 0; k < lim_k; ++k) {
 *                             const uint16_t *kr = K + kv_base + (uint64_t)k * kv_stride;
 *                             float dot = 0.0f;
 *                             #pragma unroll 1
 *                             for (int c = 0; c < 128; ++c) dot = fmaf(fa4_bf16_to_f32(qr[c]), fa4_bf16_to_f32(kr[c]), dot);
 *                             float p = fa4_exp2(fmaf(dot, sl2, neg_mm));
 *                             const uint16_t *vr = V + kv_base + (uint64_t)k * kv_stride;
 *                             acc0 += fa4_mul_zero_safe(p, fa4_bf16_to_f32(vr[d]));
 *                             acc1 += fa4_mul_zero_safe(p, fa4_bf16_to_f32(vr[d + 1]));
 *                         }
 *                         dst[d >> 1] = fa4_pack_bf16(acc0 * inv_l, acc1 * inv_l);
 *                     }
 *                 }
 *                 const float m_nat = (m_row == ninf) ? ninf : (m_row * scale);
 *                 const uint64_t row_idx = ((uint64_t)b * (uint64_t)Hq + (uint64_t)h) * (uint64_t)Sq + (uint64_t)qi;
 *                 if (LSE) LSE[row_idx] = (l_row == 0.0f) ? ninf : (m_nat + fa4_logf(l_row));
 *                 if (norm) { norm[2ULL * row_idx + 0ULL] = m_nat; norm[2ULL * row_idx + 1ULL] = inv_l; }
 *             }
 *             if (nt_my > 0) { fa4_tmem_fence_before(); fa4_mb_arrive_cta0(mb_o_done0); }
 *         }
 *         fa4_tmem_fence_before();
 *         fa4_cluster_sync();
 *         return;
 *     }
 * }
 *
 * extern "C" __global__ __launch_bounds__(384, 1) void fa4_fwd_cg2_bf16_bhsd_d128(
 *     const __grid_constant__ Fa4TensorMap q, const __grid_constant__ Fa4TensorMap k, const __grid_constant__ Fa4TensorMap v,
 *     const uint16_t *Q, const uint16_t *K, const uint16_t *V,
 *     uint16_t *O, float *L, float *N, int B, int Hq, int Hkv, int Sq, int Sk, float sc, int c
 * ) { fa4_fwd_cg2_prod_impl<false>(q,k,v,Q,K,V,O,L,N,B,Hq,Hkv,Sq,Sk,sc,c); }
 *
 * extern "C" __global__ __launch_bounds__(384, 1) void fa4_fwd_cg2_bf16_bshd_d128(
 *     const __grid_constant__ Fa4TensorMap q, const __grid_constant__ Fa4TensorMap k, const __grid_constant__ Fa4TensorMap v,
 *     const uint16_t *Q, const uint16_t *K, const uint16_t *V,
 *     uint16_t *O, float *L, float *N, int B, int Hq, int Hkv, int Sq, int Sk, float sc, int c
 * ) { fa4_fwd_cg2_prod_impl<true>(q,k,v,Q,K,V,O,L,N,B,Hq,Hkv,Sq,Sk,sc,c); }
 *
 * // Native E4M3 FP8 2-CTA Cluster Forward (fa4_fwd_cg2_fp8_bhsd_d128):
 * //   Reuses shared helpers above; compiles verbatim together with BF16 CG2 kernels via nvcc/NVRTC 13.0:
 * //     nvcc -arch=compute_100f -ptx -O3 --use_fast_math fa4_fwd_cg2_sm100.cu -o fa4_fwd_cg2_sm100.ptx
 * __device__ __forceinline__ uint32_t fa4_pack_e4m3x4(float a0, float a1, float a2, float a3) {
 *     uint32_t r;
 *     asm("{\n .reg .b16 lo, hi;\n cvt.rn.satfinite.e4m3x2.f32 lo, %2, %1;\n"
 *         " cvt.rn.satfinite.e4m3x2.f32 hi, %4, %3;\n mov.b32 %0, {lo, hi};\n}\n"
 *         : "=r"(r) : "f"(a0), "f"(a1), "f"(a2), "f"(a3));
 *     return r;
 * }
 * __device__ __forceinline__ float fa4_e4m3_to_f32(uint8_t b) {
 *     uint16_t p = (uint16_t)b; uint32_t h2;
 *     asm("cvt.rn.f16x2.e4m3x2 %0, %1;" : "=r"(h2) : "h"(p));
 *     uint16_t h0 = (uint16_t)(h2 & 0xffffu); float f;
 *     asm("cvt.f32.f16 %0, %1;" : "=f"(f) : "h"(h0));
 *     return f;
 * }
 * __device__ __forceinline__ void fa4_tmem_st_x8_u32_nowait(uint32_t taddr, const uint32_t r[8]) {
 *     asm volatile("tcgen05.st.sync.aligned.32x32b.x8.b32 [%0], {%1,%2,%3,%4,%5,%6,%7,%8};\n"
 *                  :: "r"(taddr), "r"(r[0]),"r"(r[1]),"r"(r[2]),"r"(r[3]),"r"(r[4]),"r"(r[5]),"r"(r[6]),"r"(r[7]) : "memory");
 * }
 * __device__ __forceinline__ uint64_t fa4_sdesc_mn_fp8_64b(uint32_t smem_addr) { return 0x8000402000010000ULL | (uint64_t)((smem_addr & 0x3FFFFu) >> 4); }
 * __device__ __forceinline__ void fa4_umma_cg2_ss_fp8_kk(uint32_t d_tmem, uint32_t sa_q, uint32_t sa_k_half) {
 *     uint64_t da = fa4_sdesc_kmajor_128b(sa_q), db = fa4_sdesc_kmajor_128b(sa_k_half);
 *     const uint32_t idesc = 0x10200010u;
 *     #pragma unroll
 *     for (int k = 0; k < 4; ++k) {
 *         if (k == 0) asm volatile("tcgen05.mma.cta_group::2.kind::f8f6f4 [%0], %1, %2, %3, 0;\n" :: "r"(d_tmem), "l"(da+k*2), "l"(db+k*2), "r"(idesc) : "memory");
 *         else        asm volatile("tcgen05.mma.cta_group::2.kind::f8f6f4 [%0], %1, %2, %3, 1;\n" :: "r"(d_tmem), "l"(da+k*2), "l"(db+k*2), "r"(idesc) : "memory");
 *     }
 * }
 * __device__ __forceinline__ void fa4_umma_cg2_ts_fp8_mn(uint32_t d_tmem, uint32_t a_tmem, uint32_t sa_v_half, bool acc_d) {
 *     uint64_t db = fa4_sdesc_mn_fp8_64b(sa_v_half);
 *     const uint32_t idesc = 0x10210010u;
 *     #pragma unroll
 *     for (int k = 0; k < 4; ++k) {
 *         uint32_t a_k = a_tmem + (uint32_t)(k * 8);
 *         uint64_t b_k = db + (uint64_t)(k * 128);
 *         if (k == 0 && !acc_d) asm volatile("tcgen05.mma.cta_group::2.kind::f8f6f4 [%0], [%1], %2, %3, 0;\n" :: "r"(d_tmem), "r"(a_k), "l"(b_k), "r"(idesc) : "memory");
 *         else                  asm volatile("tcgen05.mma.cta_group::2.kind::f8f6f4 [%0], [%1], %2, %3, 1;\n" :: "r"(d_tmem), "r"(a_k), "l"(b_k), "r"(idesc) : "memory");
 *     }
 * }
 * extern "C" __global__ __launch_bounds__(384, 1) void fa4_fwd_cg2_fp8_bhsd_d128(
 *     const __grid_constant__ Fa4TensorMap tmq, const __grid_constant__ Fa4TensorMap tmk_h, const __grid_constant__ Fa4TensorMap tmv_h,
 *     const uint8_t *__restrict__ Q, const uint8_t *__restrict__ K, const uint8_t *__restrict__ V,
 *     uint16_t *__restrict__ O, float *__restrict__ LSE,
 *     int B, int Hq, int Hkv, int Sq, int Sk, float qk_scale, float v_scale, int causal
 * ) {
 *     constexpr int STAGES = 8;
 *     constexpr float BIAS_F = 7.0f, DIFF_LIM = 1.75f, LN_BIAS = 4.852030263919617f;
 *     const uint32_t raw_sa = (uint32_t)__cvta_generic_to_shared(fa4_dyn_smem);
 *     const uint32_t sm = (raw_sa + 1023u) & ~1023u;
 *     const uint32_t s_Q0 = sm, s_Q1 = sm + 16384u, s_K_base = sm + 32768u;
 *     const uint32_t s_V_base = s_K_base + (uint32_t)STAGES * 8192u, mb_base = s_V_base + (uint32_t)STAGES * 8192u;
 *     const uint32_t mb_q0_full = mb_base, mb_q0_free = mb_base + 8u, mb_q1_full = mb_base + 16u, mb_q1_free = mb_base + 24u;
 *     const uint32_t mb_k_full = mb_base + 32u, mb_k_free = mb_k_full + (uint32_t)STAGES * 8u;
 *     const uint32_t mb_v_full = mb_k_free + (uint32_t)STAGES * 8u, mb_v_free = mb_v_full + (uint32_t)STAGES * 8u;
 *     const uint32_t mb_s0_full = mb_v_free + (uint32_t)STAGES * 8u, mb_s1_full = mb_s0_full + 8u;
 *     const uint32_t mb_p0_full = mb_s0_full + 16u, mb_p1_full = mb_s0_full + 24u;
 *     const uint32_t mb_o0_mma = mb_s0_full + 32u, mb_o1_mma = mb_s0_full + 40u;
 *     const uint32_t mb_o0_done = mb_s0_full + 48u, mb_o1_done = mb_s0_full + 56u;
 *     uint32_t *s_tmem = reinterpret_cast<uint32_t *>(fa4_dyn_smem + (mb_base - raw_sa) + 512u);
 *     const uint32_t cta = fa4_ctarank();
 *     const int tid = threadIdx.x, warp = tid >> 5, wg = tid >> 7, ltid = tid & 127, lwarp = warp & 3;
 *     if (tid == 0) {
 *         fa4_mb_init(mb_q0_full, 2u); fa4_mb_init(mb_q0_free, 1u);
 *         fa4_mb_init(mb_q1_full, 2u); fa4_mb_init(mb_q1_free, 1u);
 *         #pragma unroll
 *         for (int s = 0; s < STAGES; ++s) {
 *             fa4_mb_init(mb_k_full + (uint32_t)s * 8u, 2u); fa4_mb_init(mb_k_free + (uint32_t)s * 8u, 1u);
 *             fa4_mb_init(mb_v_full + (uint32_t)s * 8u, 2u); fa4_mb_init(mb_v_free + (uint32_t)s * 8u, 1u);
 *         }
 *         fa4_mb_init(mb_s0_full, 1u); fa4_mb_init(mb_s1_full, 1u);
 *         fa4_mb_init(mb_p0_full, 256u); fa4_mb_init(mb_p1_full, 256u);
 *         fa4_mb_init(mb_o0_mma, 1u); fa4_mb_init(mb_o1_mma, 1u);
 *         fa4_mb_init(mb_o0_done, 256u); fa4_mb_init(mb_o1_done, 256u);
 *         fa4_mb_fence_init();
 *         int nqp0 = (Sq + 511) >> 9, nwork0 = B * Hq * nqp0, ncl0 = gridDim.x >> 1;
 *         s_tmem[1] = (uint32_t)nqp0; s_tmem[2] = (uint32_t)nwork0;
 *         s_tmem[3] = (uint32_t)((nwork0 + ncl0 - 1) / ncl0); s_tmem[4] = (uint32_t)(Hq / Hkv);
 *     }
 *     __syncthreads();
 *     if (warp == 8) { fa4_tmem_alloc_cg2(mb_base + 512u); fa4_tmem_fence_before(); }
 *     __syncthreads();
 *     fa4_cluster_sync(); fa4_tmem_fence_after();
 *     const uint32_t tmem_base = s_tmem[0];
 *     const int nclusters = gridDim.x >> 1, cid = blockIdx.x >> 1;
 *     auto decode_w = [&](int widx, int &b, int &h, int &kh, int &q0, int &nt0, int &nt1, int &nt) {
 *         int nqp = (int)s_tmem[1], groups = (int)s_tmem[4], bh_tot = B * Hq;
 *         int qp_rev = widx / bh_tot, bh = widx - qp_rev * bh_tot;
 *         int qp_ord = causal ? (nqp - 1 - qp_rev) : qp_rev;
 *         b = bh / Hq; h = bh - b * Hq; kh = h / groups; q0 = qp_ord << 9;
 *         int q0_end = (q0 + 256) < Sq ? (q0 + 256) : Sq, q1_end = (q0 + 512) < Sq ? (q0 + 512) : Sq;
 *         int lim0 = (q0 < Sq) ? (causal ? (q0_end < Sk ? q0_end : Sk) : Sk) : 0;
 *         int lim1 = (q0 + 256 < Sq) ? (causal ? (q1_end < Sk ? q1_end : Sk) : Sk) : 0;
 *         nt0 = (lim0 + 127) >> 7; nt1 = (lim1 + 127) >> 7; nt = (nt1 > nt0) ? nt1 : nt0;
 *     };
 *     if (wg == 2) {
 *         fa4_reg_dec<80>();
 *         const int nqp = (int)s_tmem[1], nwork = (int)s_tmem[2], nwaves = (int)s_tmem[3];
 *         if (warp == 9) {
 *             if (fa4_elect_one()) {
 *                 const uint32_t mb_q0_full_0 = fa4_mapa_cta0(mb_q0_full), mb_q1_full_0 = fa4_mapa_cta0(mb_q1_full);
 *                 uint32_t w0_iter = 0u, w1_iter = 0u, kv_step = 0u;
 *                 for (int wave = 0; wave < nwaves; ++wave) {
 *                     int sh = (causal && (B * Hq) > nclusters && nqp <= 8 && nclusters >= 8) ? ((nclusters >> 1) - 2) : 0;
 *                     int base_c = (sh > 0) ? ((cid + (wave >> 1) * sh) % nclusters) : cid;
 *                     int slot = (causal && (wave & 1)) ? (nclusters - 1 - base_c) : base_c;
 *                     int widx = wave * nclusters + slot;
 *                     if (widx >= nwork) continue;
 *                     int b, h, kh, q0, nt0, nt1, nt; decode_w(widx, b, h, kh, q0, nt0, nt1, nt);
 *                     if (nt <= 0) continue;
 *                     int bh = b * Hq + h, bkh = b * Hkv + kh;
 *                     if (nt0 > 0) {
 *                         if (w0_iter > 0u) fa4_mb_wait(mb_q0_free, (w0_iter - 1u) & 1u);
 *                         fa4_mb_arrive_tx_cta0(mb_q0_full_0, 16384u);
 *                         fa4_tma_3d_cg2(s_Q0, &tmq, mb_q0_full_0, 0, q0 + (int)(cta << 7), bh); ++w0_iter;
 *                     }
 *                     if (nt1 > 0) {
 *                         if (w1_iter > 0u) fa4_mb_wait(mb_q1_free, (w1_iter - 1u) & 1u);
 *                         fa4_mb_arrive_tx_cta0(mb_q1_full_0, 16384u);
 *                         fa4_tma_3d_cg2(s_Q1, &tmq, mb_q1_full_0, 0, q0 + 256 + (int)(cta << 7), bh); ++w1_iter;
 *                     }
 *                     for (int ti = 0; ti < nt; ++ti, ++kv_step) {
 *                         int k0 = ti << 7; uint32_t stg = kv_step & 7u, ph = (kv_step >> 3) & 1u;
 *                         uint32_t mb_kf_0 = fa4_mapa_cta0(mb_k_full + stg * 8u);
 *                         if (kv_step >= (uint32_t)STAGES) fa4_mb_wait(mb_k_free + stg * 8u, ph ^ 1u);
 *                         fa4_mb_arrive_tx_cta0(mb_kf_0, 8192u);
 *                         fa4_tma_3d_cg2(s_K_base + stg * 8192u, &tmk_h, mb_kf_0, 0, k0 + (int)(cta << 6), bkh);
 *                         uint32_t mb_vf_0 = fa4_mapa_cta0(mb_v_full + stg * 8u);
 *                         if (kv_step >= (uint32_t)STAGES) fa4_mb_wait(mb_v_free + stg * 8u, ph ^ 1u);
 *                         fa4_mb_arrive_tx_cta0(mb_vf_0, 8192u);
 *                         fa4_tma_3d_cg2(s_V_base + stg * 8192u, &tmv_h, mb_vf_0, (int)(cta << 6), k0, bkh);
 *                     }
 *                 }
 *             }
 *         } else if (warp == 8) {
 *             if (cta == 0u && fa4_elect_one()) {
 *                 uint32_t w0_iter = 0u, w1_iter = 0u, s0_step = 0u, s1_step = 0u, k_step = 0u, v_step = 0u;
 *                 for (int wave = 0; wave < nwaves; ++wave) {
 *                     int sh = (causal && (B * Hq) > nclusters && nqp <= 8 && nclusters >= 8) ? ((nclusters >> 1) - 2) : 0;
 *                     int base_c = (sh > 0) ? ((cid + (wave >> 1) * sh) % nclusters) : cid;
 *                     int slot = (causal && (wave & 1)) ? (nclusters - 1 - base_c) : base_c;
 *                     int widx = wave * nclusters + slot;
 *                     if (widx >= nwork) continue;
 *                     int b, h, kh, q0, nt0, nt1, nt; decode_w(widx, b, h, kh, q0, nt0, nt1, nt);
 *                     if (nt <= 0) continue;
 *                     if (nt0 > 0) fa4_mb_wait(mb_q0_full, w0_iter & 1u);
 *                     if (nt1 > 0) fa4_mb_wait(mb_q1_full, w1_iter & 1u);
 *                     {
 *                         uint32_t ks = k_step & 7u, kph = (k_step >> 3) & 1u;
 *                         fa4_mb_wait(mb_k_full + ks * 8u, kph);
 *                         if (nt0 > 0) { fa4_umma_cg2_ss_fp8_kk(tmem_base + 256u, s_Q0, s_K_base + ks * 8192u); fa4_umma_commit_cg2_both(mb_s0_full); if (nt0 == 1) fa4_umma_commit_cg2_both(mb_q0_free); }
 *                         if (nt1 > 0) { fa4_umma_cg2_ss_fp8_kk(tmem_base + 384u, s_Q1, s_K_base + ks * 8192u); fa4_umma_commit_cg2_both(mb_s1_full); if (nt1 == 1) fa4_umma_commit_cg2_both(mb_q1_free); }
 *                         fa4_umma_commit_cg2_both(mb_k_free + ks * 8u); ++k_step;
 *                     }
 *                     for (int ti = 0; ti < nt; ++ti) {
 *                         bool has_nxt_k = (ti + 1 < nt), waited_v = false, waited_kn = false;
 *                         uint32_t vs = v_step & 7u, vph = (v_step >> 3) & 1u, ks = k_step & 7u, kph = (k_step >> 3) & 1u;
 *                         if (ti < nt0) {
 *                             if (w0_iter > 0u && ti == 0) { fa4_mb_wait(mb_o0_done, (w0_iter - 1u) & 1u); fa4_tmem_fence_after(); }
 *                             fa4_mb_wait(mb_p0_full, s0_step & 1u); fa4_tmem_fence_after();
 *                             fa4_mb_wait(mb_v_full + vs * 8u, vph); waited_v = true;
 *                             fa4_umma_cg2_ts_fp8_mn(tmem_base + 0u, tmem_base + 256u, s_V_base + vs * 8192u, ti > 0);
 *                             if (ti == nt0 - 1) fa4_umma_commit_cg2_both(mb_o0_mma);
 *                             ++s0_step;
 *                             if (ti + 1 < nt0) {
 *                                 fa4_mb_wait(mb_k_full + ks * 8u, kph); waited_kn = true;
 *                                 fa4_umma_cg2_ss_fp8_kk(tmem_base + 256u, s_Q0, s_K_base + ks * 8192u);
 *                                 fa4_umma_commit_cg2_both(mb_s0_full);
 *                                 if (ti + 1 == nt0 - 1) fa4_umma_commit_cg2_both(mb_q0_free);
 *                             }
 *                         }
 *                         if (ti < nt1) {
 *                             if (w1_iter > 0u && ti == 0) { fa4_mb_wait(mb_o1_done, (w1_iter - 1u) & 1u); fa4_tmem_fence_after(); }
 *                             fa4_mb_wait(mb_p1_full, s1_step & 1u); fa4_tmem_fence_after();
 *                             if (!waited_v) { fa4_mb_wait(mb_v_full + vs * 8u, vph); waited_v = true; }
 *                             fa4_umma_cg2_ts_fp8_mn(tmem_base + 128u, tmem_base + 384u, s_V_base + vs * 8192u, ti > 0);
 *                             if (ti == nt1 - 1) fa4_umma_commit_cg2_both(mb_o1_mma);
 *                             ++s1_step;
 *                             if (ti + 1 < nt1) {
 *                                 if (!waited_kn) { fa4_mb_wait(mb_k_full + ks * 8u, kph); waited_kn = true; }
 *                                 fa4_umma_cg2_ss_fp8_kk(tmem_base + 384u, s_Q1, s_K_base + ks * 8192u);
 *                                 fa4_umma_commit_cg2_both(mb_s1_full);
 *                                 if (ti + 1 == nt1 - 1) fa4_umma_commit_cg2_both(mb_q1_free);
 *                             }
 *                         }
 *                         fa4_umma_commit_cg2_both(mb_v_free + vs * 8u); ++v_step;
 *                         if (has_nxt_k) { fa4_umma_commit_cg2_both(mb_k_free + ks * 8u); ++k_step; }
 *                     }
 *                     if (nt0 > 0) ++w0_iter; if (nt1 > 0) ++w1_iter;
 *                 }
 *             }
 *         }
 *         fa4_tmem_fence_before(); fa4_cluster_sync();
 *         if (warp == 8) { fa4_tmem_fence_after(); fa4_tmem_dealloc_cg2(tmem_base); }
 *         return;
 *     } else {
 *         fa4_reg_inc<208>();
 *         const uint32_t warp_lane_off = (uint32_t)lwarp << 21;
 *         const uint32_t tmem_o = (tmem_base + (wg == 0 ? 0u : 128u)) | warp_lane_off;
 *         const uint32_t tmem_s = (tmem_base + (wg == 0 ? 256u : 384u)) | warp_lane_off;
 *         const uint32_t mb_s_full = (wg == 0) ? mb_s0_full : mb_s1_full;
 *         const float sl2 = qk_scale * 1.4426950408889634f, ninf = -__int_as_float(0x7f800000);
 *         uint32_t s_step = 0u, w_iter = 0u;
 *         for (int wave = 0; wave < (int)s_tmem[3]; ++wave) {
 *             int nqp_w = (int)s_tmem[1];
 *             int sh = (causal && (B * Hq) > nclusters && nqp_w <= 8 && nclusters >= 8) ? ((nclusters >> 1) - 2) : 0;
 *             int base_c = (sh > 0) ? ((cid + (wave >> 1) * sh) % nclusters) : cid;
 *             int slot = (causal && (wave & 1)) ? (nclusters - 1 - base_c) : base_c;
 *             int widx = wave * nclusters + slot;
 *             if (widx >= (int)s_tmem[2]) continue;
 *             int q0_w, nt_my;
 *             {
 *                 int bh_tot = B * Hq, qp_rev = widx / bh_tot, qp_ord = causal ? (nqp_w - 1 - qp_rev) : qp_rev;
 *                 q0_w = (qp_ord << 9) + (wg == 0 ? 0 : 256);
 *                 int q_end = (q0_w + 256) < Sq ? (q0_w + 256) : Sq;
 *                 int lim = (q0_w < Sq) ? (causal ? (q_end < Sk ? q_end : Sk) : Sk) : 0;
 *                 nt_my = (lim + 127) >> 7;
 *             }
 *             const int q_base = q0_w + (int)(cta << 7), qi = q_base + ltid;
 *             float m_row = ninf, l_row = 0.0f;
 *             for (int ti = 0; ti < nt_my; ++ti, ++s_step) {
 *                 const int k0 = ti << 7;
 *                 fa4_mb_wait(mb_s_full, s_step & 1u); fa4_tmem_fence_after();
 *                 float s0[32], s1[32], s2[32], s3[32];
 *                 fa4_tmem_ld_x32_nowait(tmem_s + 0u, s0); fa4_tmem_ld_x32_nowait(tmem_s + 32u, s1);
 *                 fa4_tmem_ld_x32_nowait(tmem_s + 64u, s2); fa4_tmem_ld_x32_nowait(tmem_s + 96u, s3);
 *                 fa4_tmem_wait_ld();
 *                 const bool full = (k0 + 128 <= Sk) && (q_base + 128 <= Sq) && (!causal || (k0 + 127 <= q_base));
 *                 float mx0 = m_row, mx1 = ninf, mx2 = ninf, mx3 = ninf;
 *                 if (full) {
 *                     #pragma unroll
 *                     for (int j = 0; j < 32; ++j) { mx0 = fa4_max_nan(mx0, s0[j]); mx1 = fa4_max_nan(mx1, s1[j]); mx2 = fa4_max_nan(mx2, s2[j]); mx3 = fa4_max_nan(mx3, s3[j]); }
 *                 } else {
 *                     const int lim_k = (qi < Sq) ? (causal ? ((qi + 1) < Sk ? (qi + 1) : Sk) : Sk) : 0;
 *                     #pragma unroll
 *                     for (int j = 0; j < 32; ++j) {
 *                         if (k0 + 0 + j >= lim_k) s0[j] = ninf; if (k0 + 32 + j >= lim_k) s1[j] = ninf;
 *                         if (k0 + 64 + j >= lim_k) s2[j] = ninf; if (k0 + 96 + j >= lim_k) s3[j] = ninf;
 *                         mx0 = fa4_max_nan(mx0, s0[j]); mx1 = fa4_max_nan(mx1, s1[j]); mx2 = fa4_max_nan(mx2, s2[j]); mx3 = fa4_max_nan(mx3, s3[j]);
 *                     }
 *                 }
 *                 const float m_cand = fa4_max_nan(fa4_max_nan(mx0, mx1), fa4_max_nan(mx2, mx3));
 *                 float alpha = 1.0f;
 *                 if (m_row == ninf) { m_row = m_cand; }
 *                 else if (m_cand != m_row) {
 *                     float diff_l2 = (m_cand - m_row) * sl2;
 *                     if (!(isfinite(m_cand) && isfinite(m_row) && (diff_l2 <= DIFF_LIM))) {
 *                         alpha = fa4_exp2((m_row - m_cand) * sl2);
 *                         m_row = m_cand;
 *                     }
 *                 }
 *                 const float neg_m = (m_row == ninf) ? 0.0f : (-m_row);
 *                 l_row *= alpha;
 *                 float la0 = 0.0f, la1 = 0.0f, la2 = 0.0f, la3 = 0.0f;
 *                 #define PROD_EXP8(ARR, TOFF) do { \
 *                     uint32_t pq[8]; _Pragma("unroll") \
 *                     for (int j = 0; j < 8; ++j) { \
 *                         float d0, d1, d2, d3, x0, x1, x2, x3; \
 *                         fa4_add_f32x2(d0, d1, (ARR)[4*j+0], (ARR)[4*j+1], neg_m, neg_m); \
 *                         fa4_add_f32x2(d2, d3, (ARR)[4*j+2], (ARR)[4*j+3], neg_m, neg_m); \
 *                         fa4_fma_f32x2(x0, x1, d0, d1, sl2, sl2, BIAS_F, BIAS_F); \
 *                         fa4_fma_f32x2(x2, x3, d2, d3, sl2, sl2, BIAS_F, BIAS_F); \
 *                         float a0 = fa4_exp2(x0), a1 = fa4_exp2(x1), a2 = fa4_exp2(x2), a3 = fa4_exp2(x3); \
 *                         fa4_add_f32x2(la0, la1, la0, la1, a0, a1); fa4_add_f32x2(la2, la3, la2, la3, a2, a3); \
 *                         pq[j] = fa4_pack_e4m3x4(a0, a1, a2, a3); \
 *                     } \
 *                     fa4_tmem_st_x8_u32_nowait(tmem_s + (TOFF), pq); \
 *                 } while (0)
 *                 PROD_EXP8(s0, 0u); PROD_EXP8(s1, 8u); PROD_EXP8(s2, 16u); PROD_EXP8(s3, 24u);
 *                 #undef PROD_EXP8
 *                 fa4_tmem_wait_st();
 *                 l_row += (la0 + la1) + (la2 + la3);
 *                 if (ti > 0 && __any_sync(0xffffffffu, alpha != 1.0f)) {
 *                     #pragma unroll
 *                     for (int blk = 0; blk < 4; ++blk) {
 *                         float ob[32]; fa4_tmem_ld_x32(tmem_o + (uint32_t)(blk * 32), ob);
 *                         #pragma unroll
 *                         for (int j = 0; j < 32; j += 2) fa4_fma_f32x2(ob[j], ob[j+1], ob[j], ob[j+1], alpha, alpha, 0.0f, 0.0f);
 *                         fa4_tmem_st_x32_f32_nowait(tmem_o + (uint32_t)(blk * 32), ob); fa4_tmem_wait_st();
 *                     }
 *                 }
 *                 fa4_tmem_fence_before(); fa4_mb_arrive_cta0(fa4_mapa_cta0(mb_s_full + 16u));
 *             }
 *             if (nt_my > 0) { fa4_mb_wait(mb_s_full + 32u, w_iter & 1u); fa4_tmem_fence_after(); ++w_iter; }
 *             int bh_tot = B * Hq, bh = widx - (widx / bh_tot) * bh_tot;
 *             int b = bh / Hq, h = bh - b * Hq, kh = h / (int)s_tmem[4];
 *             const float inv_l = (l_row == 0.0f) ? 0.0f : (fa4_rcp(l_row) * v_scale);
 *             const uint64_t row_idx = (uint64_t)bh * (uint64_t)Sq + (uint64_t)qi, q_off = row_idx * 128ULL;
 *             uint32_t *dst = reinterpret_cast<uint32_t *>(O + q_off);
 *             float chk0 = 0.0f, chk1 = 0.0f;
 *             #pragma unroll
 *             for (int blk = 0; blk < 4; ++blk) {
 *                 float ob[32];
 *                 if (nt_my > 0) fa4_tmem_ld_x32(tmem_o + (uint32_t)(blk * 32), ob);
 *                 else { for (int j = 0; j < 32; ++j) ob[j] = 0.0f; }
 *                 if (qi < Sq) {
 *                     #pragma unroll
 *                     for (int j = 0; j < 16; j += 4) {
 *                         float x0 = ob[2*j+0]*inv_l, x1 = ob[2*j+1]*inv_l, x2 = ob[2*j+2]*inv_l, x3 = ob[2*j+3]*inv_l;
 *                         float x4 = ob[2*j+4]*inv_l, x5 = ob[2*j+5]*inv_l, x6 = ob[2*j+6]*inv_l, x7 = ob[2*j+7]*inv_l;
 *                         fa4_add_f32x2(chk0, chk1, chk0, chk1, x0 + x2, x1 + x3);
 *                         fa4_add_f32x2(chk0, chk1, chk0, chk1, x4 + x6, x5 + x7);
 *                         uint4 v4 = { fa4_pack_bf16(x0, x1), fa4_pack_bf16(x2, x3), fa4_pack_bf16(x4, x5), fa4_pack_bf16(x6, x7) };
 *                         *reinterpret_cast<uint4 *>(dst + blk * 16 + j) = v4;
 *                     }
 *                 }
 *             }
 *             if (qi < Sq) {
 *                 if (__builtin_expect(!isfinite(chk0 + chk1) && isfinite(m_row) && isfinite(l_row) && l_row > 0.0f, 0)) {
 *                     const int lim_k = causal ? ((qi + 1) < Sk ? (qi + 1) : Sk) : Sk;
 *                     const uint64_t kv_base = ((uint64_t)b * (uint64_t)Hkv + (uint64_t)kh) * (uint64_t)Sk * 128ULL;
 *                     const uint8_t *qr = Q + q_off;
 *                     #pragma unroll 1
 *                     for (int d = 0; d < 128; d += 2) {
 *                         float acc0 = 0.0f, acc1 = 0.0f;
 *                         #pragma unroll 1
 *                         for (int k = 0; k < lim_k; ++k) {
 *                             const uint8_t *kr = K + kv_base + (uint64_t)k * 128ULL; float dot = 0.0f;
 *                             #pragma unroll 1
 *                             for (int c = 0; c < 128; ++c) dot = fmaf(fa4_e4m3_to_f32(qr[c]), fa4_e4m3_to_f32(kr[c]), dot);
 *                             float p = fa4_exp2(fmaf(dot - m_row, sl2, BIAS_F));
 *                             const uint8_t *vr = V + kv_base + (uint64_t)k * 128ULL;
 *                             acc0 += fa4_mul_zero_safe(p, fa4_e4m3_to_f32(vr[d]));
 *                             acc1 += fa4_mul_zero_safe(p, fa4_e4m3_to_f32(vr[d + 1]));
 *                         }
 *                         dst[d >> 1] = fa4_pack_bf16(acc0 * inv_l, acc1 * inv_l);
 *                     }
 *                 }
 *                 if (LSE) {
 *                     const float m_nat = (m_row == ninf) ? ninf : (m_row * qk_scale);
 *                     LSE[row_idx] = (l_row == 0.0f) ? ninf : (m_nat + fa4_logf(l_row) - LN_BIAS);
 *                 }
 *             }
 *             if (nt_my > 0) { fa4_tmem_fence_before(); fa4_mb_arrive_cta0(fa4_mapa_cta0(mb_s_full + 48u)); }
 *         }
 *         fa4_tmem_fence_before(); fa4_cluster_sync(); return;
 *     }
 * }
 */

static const char RT_FLASH_FA4_CG2_SM100_PTX[] =
    ".version 9.0\n.target sm_100f\n.address_size 64\n.extern .shared .align 128 .b8 fa4_dyn_smem[];\n.visible .entry fa4_fwd_cg2_bf16_bhsd_d128(\n.param .align 64 .b8 fa4_fwd_cg2_bf16_bhsd_d128_param_0[128],\n"
    ".param .align 64 .b8 fa4_fwd_cg2_bf16_bhsd_d128_param_1[128],\n.param .align 64 .b8 fa4_fwd_cg2_bf16_bhsd_d128_param_2[128],\n.param .u64 .ptr .align 1 fa4_fwd_cg2_bf16_bhsd_d128_param_3,\n"
    ".param .u64 .ptr .align 1 fa4_fwd_cg2_bf16_bhsd_d128_param_4,\n.param .u64 .ptr .align 1 fa4_fwd_cg2_bf16_bhsd_d128_param_5,\n.param .u64 .ptr .align 1 fa4_fwd_cg2_bf16_bhsd_d128_param_6,\n"
    ".param .u64 .ptr .align 1 fa4_fwd_cg2_bf16_bhsd_d128_param_7,\n.param .u64 .ptr .align 1 fa4_fwd_cg2_bf16_bhsd_d128_param_8,\n.param .u32 fa4_fwd_cg2_bf16_bhsd_d128_param_9,\n"
    ".param .u32 fa4_fwd_cg2_bf16_bhsd_d128_param_10,\n.param .u32 fa4_fwd_cg2_bf16_bhsd_d128_param_11,\n.param .u32 fa4_fwd_cg2_bf16_bhsd_d128_param_12,\n.param .u32 fa4_fwd_cg2_bf16_bhsd_d128_param_13,\n"
    ".param .f32 fa4_fwd_cg2_bf16_bhsd_d128_param_14,\n.param .u32 fa4_fwd_cg2_bf16_bhsd_d128_param_15\n)\n.maxntid 384\n.minnctapersm 1\n{\n.reg .pred %p<321>;\n.reg .b16 %rs<17>;\n.reg .b32 %r<1420>;\n.reg .b32 %f<4438>;\n"
    ".reg .b64 %rd<201>;\nmov.b64 %rd43, fa4_fwd_cg2_bf16_bhsd_d128_param_0;\nmov.b64 %rd44, fa4_fwd_cg2_bf16_bhsd_d128_param_1;\nmov.b64 %rd45, fa4_fwd_cg2_bf16_bhsd_d128_param_2;\n"
    "ld.param.u32 %r274, [fa4_fwd_cg2_bf16_bhsd_d128_param_9];\nld.param.u32 %r277, [fa4_fwd_cg2_bf16_bhsd_d128_param_12];\nld.param.u32 %r278, [fa4_fwd_cg2_bf16_bhsd_d128_param_13];\n"
    "ld.param.u32 %r279, [fa4_fwd_cg2_bf16_bhsd_d128_param_15];\nmov.u64 %rd1, %rd45;\nmov.u64 %rd2, %rd44;\nmov.u64 %rd3, %rd43;\nmov.u32 %r281, fa4_dyn_smem;\ncvt.u64.u32 %rd46, %r281;\ncvta.shared.u64 %rd42, %rd46;\n"
    "cvta.to.shared.u64 %rd41, %rd42;\ncvt.u32.u64 %r282, %rd41;\nadd.s32 %r1, %r282, 1023;\nand.b32 %r2, %r1, -1024;\nadd.s32 %r3, %r2, 32768;\nadd.s32 %r4, %r2, 65536;\nadd.s32 %r5, %r2, 163840;\nadd.s32 %r6, %r2, 229376;\n"
    "add.s32 %r7, %r2, 229384;\nadd.s32 %r8, %r2, 229392;\nadd.s32 %r9, %r2, 229400;\nadd.s32 %r10, %r2, 229408;\nadd.s32 %r11, %r2, 229456;\nadd.s32 %r12, %r2, 229504;\nadd.s32 %r13, %r2, 229536;\n"
    "add.s32 %r14, %r2, 229568;\nadd.s32 %r15, %r2, 229576;\nadd.s32 %r16, %r2, 229584;\nadd.s32 %r17, %r2, 229592;\nadd.s32 %r18, %r2, 229600;\nadd.s32 %r19, %r2, 229608;\nadd.s32 %r20, %r2, 229616;\n"
    "add.s32 %r21, %r2, 229624;\nsub.s32 %r22, %r2, %r282;\nmov.u32 %r280, %cluster_ctarank;\nmov.u32 %r24, %tid.x;\nshr.u32 %r25, %r24, 5;\nsetp.ne.s32 %p9, %r24, 0;\n@%p9 bra $L__BB0_2;\nmov.b32 %r328, 2;\n"
    "mbarrier.init.shared::cta.b64 [%r6], %r328;\nmov.b32 %r342, 1;\nmbarrier.init.shared::cta.b64 [%r7], %r342;\nmbarrier.init.shared::cta.b64 [%r8], %r328;\nmbarrier.init.shared::cta.b64 [%r9], %r342;\n"
    "mbarrier.init.shared::cta.b64 [%r10], %r328;\nmbarrier.init.shared::cta.b64 [%r11], %r342;\nadd.s32 %r295, %r2, 229416;\nmbarrier.init.shared::cta.b64 [%r295], %r328;\nadd.s32 %r297, %r2, 229464;\n"
    "mbarrier.init.shared::cta.b64 [%r297], %r342;\nadd.s32 %r299, %r2, 229424;\nmbarrier.init.shared::cta.b64 [%r299], %r328;\nadd.s32 %r301, %r2, 229472;\nmbarrier.init.shared::cta.b64 [%r301], %r342;\n"
    "add.s32 %r303, %r2, 229432;\nmbarrier.init.shared::cta.b64 [%r303], %r328;\nadd.s32 %r305, %r2, 229480;\nmbarrier.init.shared::cta.b64 [%r305], %r342;\nadd.s32 %r307, %r2, 229440;\n"
    "mbarrier.init.shared::cta.b64 [%r307], %r328;\nadd.s32 %r309, %r2, 229488;\nmbarrier.init.shared::cta.b64 [%r309], %r342;\nadd.s32 %r311, %r2, 229448;\nmbarrier.init.shared::cta.b64 [%r311], %r328;\n"
    "add.s32 %r313, %r2, 229496;\nmbarrier.init.shared::cta.b64 [%r313], %r342;\nmbarrier.init.shared::cta.b64 [%r12], %r328;\nmbarrier.init.shared::cta.b64 [%r13], %r342;\nadd.s32 %r319, %r2, 229512;\n"
    "mbarrier.init.shared::cta.b64 [%r319], %r328;\nadd.s32 %r321, %r2, 229544;\nmbarrier.init.shared::cta.b64 [%r321], %r342;\nadd.s32 %r323, %r2, 229520;\nmbarrier.init.shared::cta.b64 [%r323], %r328;\n"
    "add.s32 %r325, %r2, 229552;\nmbarrier.init.shared::cta.b64 [%r325], %r342;\nadd.s32 %r327, %r2, 229528;\nmbarrier.init.shared::cta.b64 [%r327], %r328;\nadd.s32 %r329, %r2, 229560;\n"
    "mbarrier.init.shared::cta.b64 [%r329], %r342;\nmbarrier.init.shared::cta.b64 [%r14], %r342;\nmbarrier.init.shared::cta.b64 [%r15], %r342;\nmov.b32 %r346, 256;\nmbarrier.init.shared::cta.b64 [%r16], %r346;\n"
    "mbarrier.init.shared::cta.b64 [%r17], %r346;\nmbarrier.init.shared::cta.b64 [%r18], %r342;\nmbarrier.init.shared::cta.b64 [%r19], %r342;\nmbarrier.init.shared::cta.b64 [%r20], %r346;\n"
    "mbarrier.init.shared::cta.b64 [%r21], %r346;\nfence.mbarrier_init.release.cluster;\n$L__BB0_2:\nbar.sync 0;\nsetp.ne.s32 %p10, %r25, 8;\n@%p10 bra $L__BB0_4;\nadd.s32 %r347, %r2, 229888;\n"
    "tcgen05.alloc.cta_group::2.sync.aligned.shared::cta.b32 [%r347], 512;\ntcgen05.relinquish_alloc_permit.cta_group::2.sync.aligned;\ntcgen05.fence::before_thread_sync;\n$L__BB0_4:\n"
    "ld.param.u32 %r1337, [fa4_fwd_cg2_bf16_bhsd_d128_param_11];\nld.param.u32 %r1333, [fa4_fwd_cg2_bf16_bhsd_d128_param_10];\nbar.sync 0;\nbarrier.cluster.arrive.aligned;\nbarrier.cluster.wait.aligned;\n"
    "tcgen05.fence::after_thread_sync;\nadd.s32 %r349, %r281, %r22;\nld.shared.u32 %r26, [%r349+229888];\nadd.s32 %r350, %r277, 511;\nshr.s32 %r27, %r350, 9;\ndiv.s32 %r28, %r1333, %r1337;\nmul.lo.s32 %r29, %r1333, %r274;\n"
    "mul.lo.s32 %r30, %r27, %r29;\nmov.u32 %r31, %nctaid.x;\nshr.u32 %r32, %r31, 1;\nmov.u32 %r351, %ctaid.x;\nshr.u32 %r33, %r351, 1;\nadd.s32 %r352, %r32, %r30;\nadd.s32 %r353, %r352, -1;\ndiv.s32 %r34, %r353, %r32;\n"
    "and.b32 %r354, %r24, 896;\nsetp.ne.s32 %p11, %r354, 256;\n@%p11 bra $L__BB0_110;\nsetmaxnreg.dec.sync.aligned.u32 80;\nsetp.eq.s32 %p210, %r25, 8;\n@%p210 bra $L__BB0_59;\nsetp.ne.s32 %p211, %r25, 9;\n"
    "@%p211 bra $L__BB0_108;\n{\n.reg .pred p; .reg .u32 d; elect.sync d|p, 0xffffffff; selp.u32 %r1012, 1, 0, p;\n}\nsetp.eq.s32 %p264, %r1012, 0;\n@%p264 bra $L__BB0_108;\nmapa.shared::cluster.u32 %r1013, %r6, 0;\n"
    "mapa.shared::cluster.u32 %r1015, %r8, 0;\nsetp.lt.s32 %p265, %r34, 1;\n@%p265 bra $L__BB0_108;\nsetp.ne.s32 %p266, %r279, 0;\nsetp.gt.s32 %p267, %r29, %r32;\nsetp.lt.s32 %p268, %r27, 9;\nsetp.gt.u32 %p269, %r31, 15;\n"
    "shr.u32 %r1020, %r31, 2;\nadd.s32 %r1021, %r1020, -2;\nselp.b32 %r1022, %r1021, 0, %p269;\nselp.b32 %r1023, %r1022, 0, %p268;\nselp.b32 %r1024, %r1023, 0, %p267;\nselp.b32 %r37, %r1024, 0, %p266;\n"
    "shl.b32 %r38, %r280, 7;\nadd.s32 %r39, %r2, 16384;\nadd.s32 %r40, %r2, 49152;\nshl.b32 %r41, %r280, 6;\nmov.b32 %r1340, 0;\ncvta.param.u64 %rd169, %rd3;\ncvta.param.u64 %rd185, %rd2;\ncvta.param.u64 %rd186, %rd1;\n"
    "mov.u32 %r1376, %r1340;\nmov.u32 %r1375, %r1340;\nmov.u32 %r1374, %r1340;\nmov.u32 %r1373, %r1340;\nmov.u32 %r1372, %r1340;\nmov.u32 %r1371, %r1340;\nmov.u32 %r1370, %r1340;\n$L__BB0_10:\nsetp.lt.s32 %p270, %r37, 1;\n"
    "mov.u32 %r1348, %r33;\n@%p270 bra $L__BB0_12;\nshr.u32 %r1025, %r1340, 1;\nmad.lo.s32 %r1026, %r1025, %r37, %r33;\nrem.u32 %r1348, %r1026, %r32;\n$L__BB0_12:\nsetp.ne.s32 %p271, %r279, 0;\nand.b32 %r1027, %r1340, 1;\n"
    "setp.eq.b32 %p272, %r1027, 1;\nnot.b32 %r1028, %r1348;\nadd.s32 %r1029, %r32, %r1028;\nselp.b32 %r1030, %r1029, %r1348, %p272;\nselp.b32 %r1031, %r1030, %r1348, %p271;\nmad.lo.s32 %r52, %r1340, %r32, %r1031;\n"
    "setp.ge.s32 %p273, %r52, %r30;\n@%p273 bra $L__BB0_58;\nsetp.eq.s32 %p274, %r279, 0;\ndiv.s32 %r1032, %r52, %r29;\nmul.lo.s32 %r1033, %r1032, %r29;\nsub.s32 %r53, %r52, %r1033;\nnot.b32 %r1034, %r1032;\n"
    "add.s32 %r1035, %r27, %r1034;\nselp.b32 %r1036, %r1032, %r1035, %p274;\nshl.b32 %r54, %r1036, 9;\nor.b32 %r55, %r54, 256;\nsetp.lt.s32 %p275, %r55, %r277;\nmin.s32 %r1037, %r55, %r277;\nadd.s32 %r1038, %r54, 512;\n"
    "min.s32 %r1039, %r1038, %r277;\nsetp.lt.s32 %p276, %r54, %r277;\nmin.s32 %r1040, %r1037, %r278;\nselp.b32 %r1041, %r278, %r1040, %p274;\nmin.s32 %r1042, %r1039, %r278;\nselp.b32 %r1043, %r278, %r1042, %p274;\n"
    "add.s32 %r1044, %r1041, 127;\nshr.s32 %r1045, %r1044, 7;\nselp.b32 %r56, %r1045, 0, %p276;\nadd.s32 %r1046, %r1043, 127;\nshr.s32 %r1047, %r1046, 7;\nselp.b32 %r57, %r1047, 0, %p275;\nmax.s32 %r58, %r57, %r56;\n"
    "setp.lt.s32 %p277, %r58, 1;\n@%p277 bra $L__BB0_58;\nsetp.lt.s32 %p278, %r56, 1;\n@%p278 bra $L__BB0_18;\nsetp.eq.s32 %p279, %r1370, 0;\n@%p279 bra $L__BB0_17;\nnot.b32 %r1050, %r1370;\nand.b32 %r1049, %r1050, 1;\n{\n"
    ".reg .pred p;\nL_W_0:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r7], %r1049, 10000000;\n@!p bra L_W_0;\n}\n$L__BB0_17:\nadd.s32 %r1060, %r54, %r38;\nmov.b32 %r1052, 32768;\n"
    "mbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1013], %r1052;\nmov.b32 %r1054, 0;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r2], [%rd169, {%r1054, %r1060, %r53}], [%r1013];\nmov.b32 %r1059, 64;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r39], [%rd169, {%r1059, %r1060, %r53}], [%r1013];\nadd.s32 %r1370, %r1370, 1;\n$L__BB0_18:\nsetp.lt.s32 %p280, %r57, 1;\n"
    "@%p280 bra $L__BB0_22;\nsetp.eq.s32 %p281, %r1371, 0;\n@%p281 bra $L__BB0_21;\nnot.b32 %r1065, %r1371;\nand.b32 %r1064, %r1065, 1;\n{\n.reg .pred p;\nL_W_1:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r9], %r1064, 10000000;\n@!p bra L_W_1;\n}\n$L__BB0_21:\nadd.s32 %r1075, %r55, %r38;\nmov.b32 %r1067, 32768;\n"
    "mbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1015], %r1067;\nmov.b32 %r1069, 0;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r3], [%rd169, {%r1069, %r1075, %r53}], [%r1015];\nmov.b32 %r1074, 64;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r40], [%rd169, {%r1074, %r1075, %r53}], [%r1015];\nadd.s32 %r1371, %r1371, 1;\n$L__BB0_22:\n"
    "ld.param.u32 %r1339, [fa4_fwd_cg2_bf16_bhsd_d128_param_11];\nld.param.u32 %r1336, [fa4_fwd_cg2_bf16_bhsd_d128_param_10];\ndiv.s32 %r1080, %r53, %r1336;\nmul.lo.s32 %r1081, %r1080, %r1336;\nsub.s32 %r1082, %r53, %r1081;\n"
    "div.s32 %r1083, %r1082, %r28;\nmad.lo.s32 %r63, %r1080, %r1339, %r1083;\nand.b32 %r64, %r58, 3;\nsetp.lt.u32 %p282, %r58, 4;\nmov.b32 %r1364, 0;\n@%p282 bra $L__BB0_42;\nand.b32 %r1085, %r58, 2147483644;\n"
    "neg.s32 %r1353, %r1085;\nmov.b32 %r1352, 256;\nmov.u32 %r1351, %r41;\n$L__BB0_24:\nmov.u32 %r73, %r1372;\nshl.b32 %r1088, %r1373, 3;\nadd.s32 %r1087, %r1088, %r10;\nmapa.shared::cluster.u32 %r1086, %r1087, 0;\n"
    "setp.lt.u32 %p283, %r73, 6;\n@%p283 bra $L__BB0_26;\nadd.s32 %r1089, %r1087, 48;\nxor.b32 %r1090, %r1375, 1;\n{\n.reg .pred p;\nL_W_2:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r1089], %r1090, 10000000;\n"
    "@!p bra L_W_2;\n}\n$L__BB0_26:\nmov.b32 %r1092, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1086], %r1092;\nshl.b32 %r1105, %r1373, 14;\nadd.s32 %r1093, %r1105, %r4;\nmov.b32 %r1094, 0;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1093], [%rd185, {%r1094, %r1351, %r63}], [%r1086];\nadd.s32 %r1098, %r1093, 8192;\nmov.b32 %r1099, 64;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1098], [%rd185, {%r1099, %r1351, %r63}], [%r1086];\nshl.b32 %r1106, %r1374, 3;\nadd.s32 %r1104, %r1106, %r12;\n"
    "mapa.shared::cluster.u32 %r1103, %r1104, 0;\nsetp.lt.u32 %p284, %r73, 4;\n@%p284 bra $L__BB0_28;\nadd.s32 %r1107, %r1104, 32;\nxor.b32 %r1108, %r1376, 1;\n{\n.reg .pred p;\nL_W_3:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1107], %r1108, 10000000;\n@!p bra L_W_3;\n}\n$L__BB0_28:\nmov.b32 %r1110, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1103], %r1110;\n"
    "shl.b32 %r1118, %r1374, 14;\nadd.s32 %r1111, %r1118, %r5;\nadd.s32 %r1113, %r1352, -256;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1111], [%rd186, {%r41, %r1113, %r63}], [%r1103];\nadd.s32 %r1119, %r1373, 1;\nsetp.eq.s32 %p285, %r1119, 6;\n"
    "selp.b32 %r78, 0, %r1119, %p285;\nselp.u32 %r1120, 1, 0, %p285;\nxor.b32 %r79, %r1375, %r1120;\nadd.s32 %r1121, %r1374, 1;\nsetp.eq.s32 %p286, %r1121, 4;\nselp.b32 %r80, 0, %r1121, %p286;\nselp.u32 %r1122, 1, 0, %p286;\n"
    "xor.b32 %r81, %r1376, %r1122;\nadd.s32 %r82, %r73, 1;\nshl.b32 %r1123, %r78, 3;\nadd.s32 %r1117, %r1123, %r10;\nmapa.shared::cluster.u32 %r1116, %r1117, 0;\nsetp.lt.u32 %p287, %r82, 6;\n@%p287 bra $L__BB0_30;\n"
    "add.s32 %r1124, %r1117, 48;\nxor.b32 %r1125, %r79, 1;\n{\n.reg .pred p;\nL_W_4:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r1124], %r1125, 10000000;\n@!p bra L_W_4;\n}\n$L__BB0_30:\nmov.b32 %r1127, 16384;\n"
    "mbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1116], %r1127;\nshl.b32 %r1140, %r78, 14;\nadd.s32 %r1128, %r1140, %r4;\nadd.s32 %r1135, %r1351, 128;\nmov.b32 %r1129, 0;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1128], [%rd185, {%r1129, %r1135, %r63}], [%r1116];\nadd.s32 %r1133, %r1128, 8192;\nmov.b32 %r1134, 64;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1133], [%rd185, {%r1134, %r1135, %r63}], [%r1116];\nshl.b32 %r1141, %r80, 3;\nadd.s32 %r1139, %r1141, %r12;\n"
    "mapa.shared::cluster.u32 %r1138, %r1139, 0;\nsetp.lt.u32 %p288, %r82, 4;\n@%p288 bra $L__BB0_32;\nadd.s32 %r1142, %r1139, 32;\nxor.b32 %r1143, %r81, 1;\n{\n.reg .pred p;\nL_W_5:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1142], %r1143, 10000000;\n@!p bra L_W_5;\n}\n$L__BB0_32:\nmov.b32 %r1145, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1138], %r1145;\n"
    "shl.b32 %r1153, %r80, 14;\nadd.s32 %r1146, %r1153, %r5;\nadd.s32 %r1148, %r1352, -128;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1146], [%rd186, {%r41, %r1148, %r63}], [%r1138];\nadd.s32 %r1154, %r78, 1;\nsetp.eq.s32 %p289, %r1154, 6;\n"
    "selp.b32 %r87, 0, %r1154, %p289;\nselp.u32 %r1155, 1, 0, %p289;\nxor.b32 %r88, %r79, %r1155;\nadd.s32 %r1156, %r80, 1;\nsetp.eq.s32 %p290, %r1156, 4;\nselp.b32 %r89, 0, %r1156, %p290;\nselp.u32 %r1157, 1, 0, %p290;\n"
    "xor.b32 %r90, %r81, %r1157;\nshl.b32 %r1158, %r87, 3;\nadd.s32 %r1152, %r1158, %r10;\nmapa.shared::cluster.u32 %r1151, %r1152, 0;\nadd.s32 %r93, %r82, 1;\nsetp.lt.u32 %p291, %r93, 6;\n@%p291 bra $L__BB0_34;\n"
    "add.s32 %r1159, %r1152, 48;\nxor.b32 %r1160, %r88, 1;\n{\n.reg .pred p;\nL_W_6:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r1159], %r1160, 10000000;\n@!p bra L_W_6;\n}\n$L__BB0_34:\nmov.b32 %r1162, 16384;\n"
    "mbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1151], %r1162;\nshl.b32 %r1175, %r87, 14;\nadd.s32 %r1163, %r1175, %r4;\nadd.s32 %r1170, %r1351, 256;\nmov.b32 %r1164, 0;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1163], [%rd185, {%r1164, %r1170, %r63}], [%r1151];\nadd.s32 %r1168, %r1163, 8192;\nmov.b32 %r1169, 64;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1168], [%rd185, {%r1169, %r1170, %r63}], [%r1151];\nshl.b32 %r1176, %r89, 3;\nadd.s32 %r1174, %r1176, %r12;\n"
    "mapa.shared::cluster.u32 %r1173, %r1174, 0;\nsetp.lt.u32 %p292, %r93, 4;\n@%p292 bra $L__BB0_36;\nadd.s32 %r1177, %r1174, 32;\nxor.b32 %r1178, %r90, 1;\n{\n.reg .pred p;\nL_W_7:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1177], %r1178, 10000000;\n@!p bra L_W_7;\n}\n$L__BB0_36:\nmov.b32 %r1180, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1173], %r1180;\n"
    "shl.b32 %r1188, %r89, 14;\nadd.s32 %r1181, %r1188, %r5;\ncp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1181], [%rd186, {%r41, %r1352, %r63}], [%r1173];\n"
    "add.s32 %r1189, %r87, 1;\nsetp.eq.s32 %p293, %r1189, 6;\nselp.b32 %r96, 0, %r1189, %p293;\nselp.u32 %r1190, 1, 0, %p293;\nxor.b32 %r97, %r88, %r1190;\nadd.s32 %r1191, %r89, 1;\nsetp.eq.s32 %p294, %r1191, 4;\n"
    "selp.b32 %r98, 0, %r1191, %p294;\nselp.u32 %r1192, 1, 0, %p294;\nxor.b32 %r99, %r90, %r1192;\nshl.b32 %r1193, %r96, 3;\nadd.s32 %r1187, %r1193, %r10;\nmapa.shared::cluster.u32 %r1186, %r1187, 0;\n"
    "add.s32 %r102, %r93, 1;\nsetp.lt.u32 %p295, %r102, 6;\n@%p295 bra $L__BB0_38;\nadd.s32 %r1194, %r1187, 48;\nxor.b32 %r1195, %r97, 1;\n{\n.reg .pred p;\nL_W_8:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1194], %r1195, 10000000;\n@!p bra L_W_8;\n}\n$L__BB0_38:\nmov.b32 %r1197, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1186], %r1197;\n"
    "shl.b32 %r1210, %r96, 14;\nadd.s32 %r1198, %r1210, %r4;\nadd.s32 %r1205, %r1351, 384;\nmov.b32 %r1199, 0;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1198], [%rd185, {%r1199, %r1205, %r63}], [%r1186];\nadd.s32 %r1203, %r1198, 8192;\nmov.b32 %r1204, 64;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1203], [%rd185, {%r1204, %r1205, %r63}], [%r1186];\nshl.b32 %r1211, %r98, 3;\nadd.s32 %r1209, %r1211, %r12;\n"
    "mapa.shared::cluster.u32 %r1208, %r1209, 0;\nsetp.lt.u32 %p296, %r102, 4;\n@%p296 bra $L__BB0_40;\nadd.s32 %r1212, %r1209, 32;\nxor.b32 %r1213, %r99, 1;\n{\n.reg .pred p;\nL_W_9:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1212], %r1213, 10000000;\n@!p bra L_W_9;\n}\n$L__BB0_40:\nmov.b32 %r1215, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1208], %r1215;\n"
    "shl.b32 %r1221, %r98, 14;\nadd.s32 %r1216, %r1221, %r5;\nadd.s32 %r1218, %r1352, 128;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1216], [%rd186, {%r41, %r1218, %r63}], [%r1208];\nadd.s32 %r1222, %r96, 1;\nsetp.eq.s32 %p297, %r1222, 6;\n"
    "selp.b32 %r1373, 0, %r1222, %p297;\nselp.u32 %r1223, 1, 0, %p297;\nxor.b32 %r1375, %r97, %r1223;\nadd.s32 %r1224, %r98, 1;\nsetp.eq.s32 %p298, %r1224, 4;\nselp.b32 %r1374, 0, %r1224, %p298;\n"
    "selp.u32 %r1225, 1, 0, %p298;\nxor.b32 %r1376, %r99, %r1225;\nadd.s32 %r1353, %r1353, 4;\nadd.s32 %r1352, %r1352, 512;\nadd.s32 %r1351, %r1351, 512;\nsetp.ne.s32 %p299, %r1353, 0;\nadd.s32 %r1372, %r102, 1;\n"
    "@%p299 bra $L__BB0_24;\nadd.s32 %r1372, %r73, 4;\nshl.b32 %r1226, %r58, 7;\nand.b32 %r1364, %r1226, -512;\n$L__BB0_42:\nmov.u32 %r125, %r1372;\nsetp.eq.s32 %p300, %r64, 0;\n@%p300 bra $L__BB0_58;\n"
    "shl.b32 %r1229, %r1373, 3;\nadd.s32 %r1228, %r1229, %r10;\nmapa.shared::cluster.u32 %r1227, %r1228, 0;\nsetp.lt.u32 %p301, %r125, 6;\n@%p301 bra $L__BB0_45;\nadd.s32 %r1230, %r1228, 48;\nxor.b32 %r1231, %r1375, 1;\n{\n"
    ".reg .pred p;\nL_W_10:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r1230], %r1231, 10000000;\n@!p bra L_W_10;\n}\n$L__BB0_45:\nmov.b32 %r1233, 16384;\n"
    "mbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1227], %r1233;\nshl.b32 %r1246, %r1373, 14;\nadd.s32 %r1234, %r1246, %r4;\nadd.s32 %r1241, %r1364, %r41;\nmov.b32 %r1235, 0;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1234], [%rd185, {%r1235, %r1241, %r63}], [%r1227];\nadd.s32 %r1239, %r1234, 8192;\nmov.b32 %r1240, 64;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1239], [%rd185, {%r1240, %r1241, %r63}], [%r1227];\nshl.b32 %r1247, %r1374, 3;\nadd.s32 %r1245, %r1247, %r12;\n"
    "mapa.shared::cluster.u32 %r1244, %r1245, 0;\nsetp.lt.u32 %p302, %r125, 4;\n@%p302 bra $L__BB0_47;\nadd.s32 %r1248, %r1245, 32;\nxor.b32 %r1249, %r1376, 1;\n{\n.reg .pred p;\nL_W_11:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1248], %r1249, 10000000;\n@!p bra L_W_11;\n}\n$L__BB0_47:\nmov.b32 %r1251, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1244], %r1251;\n"
    "shl.b32 %r1257, %r1374, 14;\nadd.s32 %r1252, %r1257, %r5;\ncp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1252], [%rd186, {%r41, %r1364, %r63}], [%r1244];\n"
    "add.s32 %r1258, %r1373, 1;\nsetp.eq.s32 %p303, %r1258, 6;\nselp.b32 %r1373, 0, %r1258, %p303;\nselp.u32 %r1259, 1, 0, %p303;\nxor.b32 %r1375, %r1375, %r1259;\nadd.s32 %r1260, %r1374, 1;\nsetp.eq.s32 %p304, %r1260, 4;\n"
    "selp.b32 %r1374, 0, %r1260, %p304;\nselp.u32 %r1261, 1, 0, %p304;\nxor.b32 %r1376, %r1376, %r1261;\nadd.s32 %r1372, %r125, 1;\nsetp.eq.s32 %p305, %r64, 1;\n@%p305 bra $L__BB0_58;\nshl.b32 %r1264, %r1373, 3;\n"
    "add.s32 %r1263, %r1264, %r10;\nmapa.shared::cluster.u32 %r1262, %r1263, 0;\nsetp.lt.u32 %p306, %r1372, 6;\n@%p306 bra $L__BB0_50;\nadd.s32 %r1265, %r1263, 48;\nxor.b32 %r1266, %r1375, 1;\n{\n.reg .pred p;\nL_W_12:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1265], %r1266, 10000000;\n@!p bra L_W_12;\n}\n$L__BB0_50:\nmov.b32 %r1268, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1262], %r1268;\n"
    "shl.b32 %r1281, %r1373, 14;\nadd.s32 %r1269, %r1281, %r4;\nadd.s32 %r1276, %r1241, 128;\nmov.b32 %r1270, 0;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1269], [%rd185, {%r1270, %r1276, %r63}], [%r1262];\nadd.s32 %r1274, %r1269, 8192;\nmov.b32 %r1275, 64;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1274], [%rd185, {%r1275, %r1276, %r63}], [%r1262];\nshl.b32 %r1282, %r1374, 3;\nadd.s32 %r1280, %r1282, %r12;\n"
    "mapa.shared::cluster.u32 %r1279, %r1280, 0;\nsetp.lt.u32 %p307, %r1372, 4;\n@%p307 bra $L__BB0_52;\nadd.s32 %r1283, %r1280, 32;\nxor.b32 %r1284, %r1376, 1;\n{\n.reg .pred p;\nL_W_13:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1283], %r1284, 10000000;\n@!p bra L_W_13;\n}\n$L__BB0_52:\nmov.b32 %r1286, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1279], %r1286;\n"
    "shl.b32 %r1292, %r1374, 14;\nadd.s32 %r1287, %r1292, %r5;\nadd.s32 %r1289, %r1364, 128;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1287], [%rd186, {%r41, %r1289, %r63}], [%r1279];\nadd.s32 %r1293, %r1373, 1;\nsetp.eq.s32 %p308, %r1293, 6;\n"
    "selp.b32 %r1373, 0, %r1293, %p308;\nselp.u32 %r1294, 1, 0, %p308;\nxor.b32 %r1375, %r1375, %r1294;\nadd.s32 %r1295, %r1374, 1;\nsetp.eq.s32 %p309, %r1295, 4;\nselp.b32 %r1374, 0, %r1295, %p309;\n"
    "selp.u32 %r1296, 1, 0, %p309;\nxor.b32 %r1376, %r1376, %r1296;\nadd.s32 %r1372, %r125, 2;\nsetp.eq.s32 %p310, %r64, 2;\n@%p310 bra $L__BB0_58;\nshl.b32 %r1299, %r1373, 3;\nadd.s32 %r1298, %r1299, %r10;\n"
    "mapa.shared::cluster.u32 %r1297, %r1298, 0;\nsetp.lt.u32 %p311, %r1372, 6;\n@%p311 bra $L__BB0_55;\nadd.s32 %r1300, %r1298, 48;\nxor.b32 %r1301, %r1375, 1;\n{\n.reg .pred p;\nL_W_14:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1300], %r1301, 10000000;\n@!p bra L_W_14;\n}\n$L__BB0_55:\nmov.b32 %r1303, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1297], %r1303;\n"
    "shl.b32 %r1316, %r1373, 14;\nadd.s32 %r1304, %r1316, %r4;\nadd.s32 %r1311, %r1241, 256;\nmov.b32 %r1305, 0;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1304], [%rd185, {%r1305, %r1311, %r63}], [%r1297];\nadd.s32 %r1309, %r1304, 8192;\nmov.b32 %r1310, 64;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1309], [%rd185, {%r1310, %r1311, %r63}], [%r1297];\nshl.b32 %r1317, %r1374, 3;\nadd.s32 %r1315, %r1317, %r12;\n"
    "mapa.shared::cluster.u32 %r1314, %r1315, 0;\nsetp.lt.u32 %p312, %r1372, 4;\n@%p312 bra $L__BB0_57;\nadd.s32 %r1318, %r1315, 32;\nxor.b32 %r1319, %r1376, 1;\n{\n.reg .pred p;\nL_W_15:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1318], %r1319, 10000000;\n@!p bra L_W_15;\n}\n$L__BB0_57:\nmov.b32 %r1321, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1314], %r1321;\n"
    "shl.b32 %r1327, %r1374, 14;\nadd.s32 %r1322, %r1327, %r5;\nadd.s32 %r1324, %r1364, 256;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1322], [%rd186, {%r41, %r1324, %r63}], [%r1314];\nadd.s32 %r1328, %r1373, 1;\nsetp.eq.s32 %p313, %r1328, 6;\n"
    "selp.b32 %r1373, 0, %r1328, %p313;\nselp.u32 %r1329, 1, 0, %p313;\nxor.b32 %r1375, %r1375, %r1329;\nadd.s32 %r1330, %r1374, 1;\nsetp.eq.s32 %p314, %r1330, 4;\nselp.b32 %r1374, 0, %r1330, %p314;\n"
    "selp.u32 %r1331, 1, 0, %p314;\nxor.b32 %r1376, %r1376, %r1331;\nadd.s32 %r1372, %r125, 3;\n$L__BB0_58:\nadd.s32 %r1340, %r1340, 1;\nsetp.eq.s32 %p315, %r1340, %r34;\n@%p315 bra $L__BB0_108;\nbra.uni $L__BB0_10;\n"
    "$L__BB0_59:\nsetp.ne.s32 %p212, %r280, 0;\n@%p212 bra $L__BB0_108;\n{\n.reg .pred p; .reg .u32 d; elect.sync d|p, 0xffffffff; selp.u32 %r780, 1, 0, p;\n}\nsetp.eq.s32 %p213, %r780, 0;\nsetp.lt.s32 %p214, %r34, 1;\n"
    "or.pred %p215, %p213, %p214;\n@%p215 bra $L__BB0_108;\nsetp.ne.s32 %p216, %r279, 0;\nsetp.gt.s32 %p217, %r29, %r32;\nsetp.lt.s32 %p218, %r27, 9;\nsetp.gt.u32 %p219, %r31, 15;\nshr.u32 %r784, %r31, 2;\n"
    "add.s32 %r785, %r784, -2;\nselp.b32 %r786, %r785, 0, %p219;\nselp.b32 %r787, %r786, 0, %p218;\nselp.b32 %r788, %r787, 0, %p217;\nselp.b32 %r162, %r788, 0, %p216;\nadd.s32 %r163, %r26, 256;\nshr.u32 %r789, %r1, 4;\n"
    "and.b32 %r790, %r789, 16320;\ncvt.u64.u32 %rd80, %r790;\nor.b64 %rd8, %rd80, 4611756662049538048;\nadd.s32 %r164, %r26, 384;\nshr.u32 %r791, %r3, 4;\nand.b32 %r792, %r791, 16320;\ncvt.u64.u32 %rd81, %r792;\n"
    "or.b64 %rd9, %rd81, 4611756662049538048;\nadd.s32 %r165, %r26, 128;\nor.b64 %rd10, %rd80, 4611756662049538050;\nor.b64 %rd11, %rd80, 4611756662049538052;\nor.b64 %rd12, %rd80, 4611756662049538054;\n"
    "add.s64 %rd13, %rd80, 4611756662049539072;\nadd.s64 %rd14, %rd80, 4611756662049539074;\nadd.s64 %rd15, %rd80, 4611756662049539076;\nadd.s64 %rd16, %rd80, 4611756662049539078;\nor.b64 %rd17, %rd81, 4611756662049538050;\n"
    "or.b64 %rd18, %rd81, 4611756662049538052;\nor.b64 %rd19, %rd81, 4611756662049538054;\nadd.s64 %rd20, %rd81, 4611756662049539072;\nadd.s64 %rd21, %rd81, 4611756662049539074;\nadd.s64 %rd22, %rd81, 4611756662049539076;\n"
    "add.s64 %rd23, %rd81, 4611756662049539078;\nadd.s32 %r166, %r26, 264;\nadd.s32 %r167, %r26, 272;\nadd.s32 %r168, %r26, 280;\nadd.s32 %r169, %r26, 288;\nadd.s32 %r170, %r26, 296;\nadd.s32 %r171, %r26, 304;\n"
    "add.s32 %r172, %r26, 312;\nadd.s32 %r173, %r26, 392;\nadd.s32 %r174, %r26, 400;\nadd.s32 %r175, %r26, 408;\nadd.s32 %r176, %r26, 416;\nadd.s32 %r177, %r26, 424;\nadd.s32 %r178, %r26, 432;\nadd.s32 %r179, %r26, 440;\n"
    "mov.b32 %r1377, 0;\nmov.u32 %r1378, %r1377;\nmov.u32 %r1379, %r1377;\nmov.u32 %r1380, %r1377;\nmov.u32 %r1381, %r1377;\nmov.u32 %r1395, %r1377;\nmov.u32 %r1394, %r1377;\nmov.u32 %r1384, %r1377;\nmov.u32 %r1385, %r1377;\n"
    "$L__BB0_62:\nsetp.lt.s32 %p220, %r162, 1;\nmov.u32 %r1386, %r33;\n@%p220 bra $L__BB0_64;\nshr.u32 %r793, %r1377, 1;\nmad.lo.s32 %r794, %r793, %r162, %r33;\nrem.u32 %r1386, %r794, %r32;\n$L__BB0_64:\n"
    "setp.ne.s32 %p221, %r279, 0;\nand.b32 %r795, %r1377, 1;\nsetp.eq.b32 %p222, %r795, 1;\nnot.b32 %r796, %r1386;\nadd.s32 %r797, %r32, %r796;\nselp.b32 %r798, %r797, %r1386, %p222;\nselp.b32 %r799, %r798, %r1386, %p221;\n"
    "mad.lo.s32 %r191, %r1377, %r32, %r799;\nsetp.ge.s32 %p223, %r191, %r30;\n@%p223 bra $L__BB0_107;\nsetp.eq.s32 %p224, %r279, 0;\ndiv.s32 %r800, %r191, %r29;\nnot.b32 %r801, %r800;\nadd.s32 %r802, %r27, %r801;\n"
    "selp.b32 %r803, %r800, %r802, %p224;\nshl.b32 %r804, %r803, 9;\nor.b32 %r805, %r804, 256;\nsetp.lt.s32 %p225, %r805, %r277;\nmin.s32 %r806, %r805, %r277;\nadd.s32 %r807, %r804, 512;\nmin.s32 %r808, %r807, %r277;\n"
    "setp.lt.s32 %p226, %r804, %r277;\nmin.s32 %r809, %r806, %r278;\nselp.b32 %r810, %r278, %r809, %p224;\nmin.s32 %r811, %r808, %r278;\nselp.b32 %r812, %r278, %r811, %p224;\nadd.s32 %r813, %r810, 127;\n"
    "shr.s32 %r814, %r813, 7;\nselp.b32 %r192, %r814, 0, %p226;\nadd.s32 %r815, %r812, 127;\nshr.s32 %r816, %r815, 7;\nselp.b32 %r193, %r816, 0, %p225;\nmax.s32 %r194, %r193, %r192;\nsetp.lt.s32 %p227, %r194, 1;\n"
    "@%p227 bra $L__BB0_107;\nsetp.lt.s32 %p228, %r192, 1;\n@%p228 bra $L__BB0_68;\nand.b32 %r818, %r1385, 1;\n{\n.reg .pred p;\nL_W_16:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r6], %r818, 10000000;\n@!p bra L_W_16;\n"
    "}\n$L__BB0_68:\nsetp.lt.s32 %p229, %r193, 1;\n@%p229 bra $L__BB0_70;\nand.b32 %r820, %r1384, 1;\n{\n.reg .pred p;\nL_W_17:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r8], %r820, 10000000;\n@!p bra L_W_17;\n}\n"
    "$L__BB0_70:\nsetp.lt.s32 %p230, %r192, 1;\nshl.b32 %r823, %r1381, 3;\nadd.s32 %r821, %r823, %r10;\n{\n.reg .pred p;\nL_W_18:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r821], %r1379, 10000000;\n@!p bra L_W_18;\n}\n"
    "@%p230 bra $L__BB0_73;\nshl.b32 %r841, %r1381, 14;\nadd.s32 %r842, %r841, %r4;\nshr.u32 %r843, %r842, 4;\nand.b32 %r844, %r843, 16320;\ncvt.u64.u32 %rd98, %r844;\nor.b64 %rd83, %rd98, 4611756662049538048;\n"
    "mov.b32 %r839, 270533776;\ntcgen05.mma.cta_group::2.kind::f16 [%r163], %rd8, %rd83, %r839, 0;\nor.b64 %rd85, %rd98, 4611756662049538050;\ntcgen05.mma.cta_group::2.kind::f16 [%r163], %rd10, %rd85, %r839, 1;\n"
    "or.b64 %rd87, %rd98, 4611756662049538052;\ntcgen05.mma.cta_group::2.kind::f16 [%r163], %rd11, %rd87, %r839, 1;\nor.b64 %rd89, %rd98, 4611756662049538054;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r163], %rd12, %rd89, %r839, 1;\nadd.s64 %rd91, %rd98, 4611756662049538560;\ntcgen05.mma.cta_group::2.kind::f16 [%r163], %rd13, %rd91, %r839, 1;\n"
    "add.s64 %rd93, %rd98, 4611756662049538562;\ntcgen05.mma.cta_group::2.kind::f16 [%r163], %rd14, %rd93, %r839, 1;\nadd.s64 %rd95, %rd98, 4611756662049538564;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r163], %rd15, %rd95, %r839, 1;\nadd.s64 %rd97, %rd98, 4611756662049538566;\ntcgen05.mma.cta_group::2.kind::f16 [%r163], %rd16, %rd97, %r839, 1;\nmov.b16 %rs4, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r14], %rs4;\nsetp.ne.s32 %p231, %r192, 1;\n@%p231 bra $L__BB0_73;\nmov.b16 %rs5, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r7], %rs5;\n$L__BB0_73:\nsetp.lt.s32 %p232, %r193, 1;\n@%p232 bra $L__BB0_76;\nshl.b32 %r863, %r1381, 14;\n"
    "add.s32 %r864, %r863, %r4;\nshr.u32 %r865, %r864, 4;\nand.b32 %r866, %r865, 16320;\ncvt.u64.u32 %rd115, %r866;\nor.b64 %rd100, %rd115, 4611756662049538048;\nmov.b32 %r861, 270533776;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r164], %rd9, %rd100, %r861, 0;\nor.b64 %rd102, %rd115, 4611756662049538050;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd17, %rd102, %r861, 1;\n"
    "or.b64 %rd104, %rd115, 4611756662049538052;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd18, %rd104, %r861, 1;\nor.b64 %rd106, %rd115, 4611756662049538054;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r164], %rd19, %rd106, %r861, 1;\nadd.s64 %rd108, %rd115, 4611756662049538560;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd20, %rd108, %r861, 1;\n"
    "add.s64 %rd110, %rd115, 4611756662049538562;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd21, %rd110, %r861, 1;\nadd.s64 %rd112, %rd115, 4611756662049538564;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r164], %rd22, %rd112, %r861, 1;\nadd.s64 %rd114, %rd115, 4611756662049538566;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd23, %rd114, %r861, 1;\nmov.b16 %rs6, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r15], %rs6;\nsetp.ne.s32 %p233, %r193, 1;\n@%p233 bra $L__BB0_76;\nmov.b16 %rs7, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r9], %rs7;\n$L__BB0_76:\nadd.s32 %r868, %r821, 48;\nmov.b16 %rs8, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r868], %rs8;\nadd.s32 %r870, %r1381, 1;\nsetp.eq.s32 %p234, %r870, 6;\nselp.b32 %r1381, 0, %r870, %p234;\n"
    "selp.u32 %r871, 1, 0, %p234;\nxor.b32 %r1379, %r1379, %r871;\nnot.b32 %r872, %r1385;\nand.b32 %r198, %r872, 1;\nadd.s32 %r199, %r192, -1;\nadd.s32 %r200, %r192, -2;\nnot.b32 %r873, %r1384;\nand.b32 %r201, %r873, 1;\n"
    "add.s32 %r202, %r193, -1;\nadd.s32 %r203, %r193, -2;\nmov.b32 %r1387, 0;\n$L__BB0_77:\nadd.s32 %r211, %r1387, 1;\nsetp.ge.s32 %p236, %r1387, %r192;\nmov.pred %p317, -1;\n@%p236 bra $L__BB0_88;\n"
    "setp.eq.s32 %p237, %r1385, 0;\nsetp.ne.s32 %p238, %r1387, 0;\nor.pred %p239, %p237, %p238;\n@%p239 bra $L__BB0_80;\n{\n.reg .pred p;\nL_W_19:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r20], %r198, 10000000;\n"
    "@!p bra L_W_19;\n}\ntcgen05.fence::after_thread_sync;\n$L__BB0_80:\nsetp.ne.s32 %p240, %r1387, 0;\nand.b32 %r877, %r1394, 1;\n{\n.reg .pred p;\nL_W_20:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r16], %r877, 10000000;\n@!p bra L_W_20;\n}\ntcgen05.fence::after_thread_sync;\nshl.b32 %r880, %r1380, 3;\nadd.s32 %r878, %r880, %r12;\n{\n.reg .pred p;\nL_W_21:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r878], %r1378, 10000000;\n@!p bra L_W_21;\n}\nshl.b32 %r881, %r1380, 14;\nadd.s32 %r882, %r881, %r5;\nshr.u32 %r883, %r882, 4;\nand.b32 %r884, %r883, 16320;\n"
    "cvt.u64.u32 %rd24, %r884;\nor.b64 %rd25, %rd24, 4611756662116581376;\n@%p240 bra $L__BB0_82;\nmov.b32 %r890, 270599312;\ntcgen05.mma.cta_group::2.kind::f16 [%r26], [%r163], %rd25, %r890, 0;\nbra.uni $L__BB0_83;\n"
    "$L__BB0_82:\nmov.b32 %r887, 270599312;\ntcgen05.mma.cta_group::2.kind::f16 [%r26], [%r163], %rd25, %r887, 1;\n$L__BB0_83:\nadd.s64 %rd118, %rd24, 4611756662116581504;\nmov.b32 %r911, 270599312;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r26], [%r166], %rd118, %r911, 1;\nadd.s64 %rd119, %rd24, 4611756662116581632;\ntcgen05.mma.cta_group::2.kind::f16 [%r26], [%r167], %rd119, %r911, 1;\n"
    "add.s64 %rd120, %rd24, 4611756662116581760;\ntcgen05.mma.cta_group::2.kind::f16 [%r26], [%r168], %rd120, %r911, 1;\nadd.s64 %rd121, %rd24, 4611756662116581888;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r26], [%r169], %rd121, %r911, 1;\nadd.s64 %rd122, %rd24, 4611756662116582016;\ntcgen05.mma.cta_group::2.kind::f16 [%r26], [%r170], %rd122, %r911, 1;\n"
    "add.s64 %rd123, %rd24, 4611756662116582144;\ntcgen05.mma.cta_group::2.kind::f16 [%r26], [%r171], %rd123, %r911, 1;\nadd.s64 %rd124, %rd24, 4611756662116582272;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r26], [%r172], %rd124, %r911, 1;\nsetp.ne.s32 %p241, %r1387, %r199;\n@%p241 bra $L__BB0_85;\nmov.b16 %rs9, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r18], %rs9;\n$L__BB0_85:\nadd.s32 %r1394, %r1394, 1;\nsetp.ge.s32 %p243, %r211, %r192;\n@%p243 bra $L__BB0_88;\n"
    "shl.b32 %r932, %r1381, 3;\nadd.s32 %r913, %r932, %r10;\n{\n.reg .pred p;\nL_W_22:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r913], %r1379, 10000000;\n@!p bra L_W_22;\n}\nshl.b32 %r933, %r1381, 14;\n"
    "add.s32 %r934, %r933, %r4;\nshr.u32 %r935, %r934, 4;\nand.b32 %r936, %r935, 16320;\ncvt.u64.u32 %rd141, %r936;\nor.b64 %rd126, %rd141, 4611756662049538048;\nmov.b32 %r930, 270533776;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r163], %rd8, %rd126, %r930, 0;\nor.b64 %rd128, %rd141, 4611756662049538050;\ntcgen05.mma.cta_group::2.kind::f16 [%r163], %rd10, %rd128, %r930, 1;\n"
    "or.b64 %rd130, %rd141, 4611756662049538052;\ntcgen05.mma.cta_group::2.kind::f16 [%r163], %rd11, %rd130, %r930, 1;\nor.b64 %rd132, %rd141, 4611756662049538054;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r163], %rd12, %rd132, %r930, 1;\nadd.s64 %rd134, %rd141, 4611756662049538560;\ntcgen05.mma.cta_group::2.kind::f16 [%r163], %rd13, %rd134, %r930, 1;\n"
    "add.s64 %rd136, %rd141, 4611756662049538562;\ntcgen05.mma.cta_group::2.kind::f16 [%r163], %rd14, %rd136, %r930, 1;\nadd.s64 %rd138, %rd141, 4611756662049538564;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r163], %rd15, %rd138, %r930, 1;\nadd.s64 %rd140, %rd141, 4611756662049538566;\ntcgen05.mma.cta_group::2.kind::f16 [%r163], %rd16, %rd140, %r930, 1;\nmov.b16 %rs10, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r14], %rs10;\nsetp.ne.s32 %p245, %r1387, %r200;\nmov.pred %p317, 0;\n@%p245 bra $L__BB0_88;\nmov.b16 %rs11, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r7], %rs11;\n$L__BB0_88:\nsetp.ge.s32 %p247, %r1387, %r193;\n@%p247 bra $L__BB0_103;\nsetp.eq.s32 %p248, %r1384, 0;\n"
    "setp.ne.s32 %p249, %r1387, 0;\nor.pred %p250, %p248, %p249;\n@%p250 bra $L__BB0_91;\n{\n.reg .pred p;\nL_W_23:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r21], %r201, 10000000;\n@!p bra L_W_23;\n}\n"
    "tcgen05.fence::after_thread_sync;\n$L__BB0_91:\nsetp.lt.s32 %p251, %r1387, %r192;\nand.b32 %r941, %r1395, 1;\n{\n.reg .pred p;\nL_W_24:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r17], %r941, 10000000;\n"
    "@!p bra L_W_24;\n}\ntcgen05.fence::after_thread_sync;\n@%p251 bra $L__BB0_93;\nshl.b32 %r944, %r1380, 3;\nadd.s32 %r942, %r944, %r12;\n{\n.reg .pred p;\nL_W_25:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r942], %r1378, 10000000;\n@!p bra L_W_25;\n}\n$L__BB0_93:\nsetp.ne.s32 %p252, %r1387, 0;\nshl.b32 %r945, %r1380, 14;\nadd.s32 %r946, %r945, %r5;\nshr.u32 %r947, %r946, 4;\n"
    "and.b32 %r948, %r947, 16320;\ncvt.u64.u32 %rd26, %r948;\nor.b64 %rd27, %rd26, 4611756662116581376;\n@%p252 bra $L__BB0_95;\nmov.b32 %r954, 270599312;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r165], [%r164], %rd27, %r954, 0;\nbra.uni $L__BB0_96;\n$L__BB0_95:\nmov.b32 %r951, 270599312;\ntcgen05.mma.cta_group::2.kind::f16 [%r165], [%r164], %rd27, %r951, 1;\n$L__BB0_96:\n"
    "add.s64 %rd144, %rd26, 4611756662116581504;\nmov.b32 %r975, 270599312;\ntcgen05.mma.cta_group::2.kind::f16 [%r165], [%r173], %rd144, %r975, 1;\nadd.s64 %rd145, %rd26, 4611756662116581632;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r165], [%r174], %rd145, %r975, 1;\nadd.s64 %rd146, %rd26, 4611756662116581760;\ntcgen05.mma.cta_group::2.kind::f16 [%r165], [%r175], %rd146, %r975, 1;\n"
    "add.s64 %rd147, %rd26, 4611756662116581888;\ntcgen05.mma.cta_group::2.kind::f16 [%r165], [%r176], %rd147, %r975, 1;\nadd.s64 %rd148, %rd26, 4611756662116582016;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r165], [%r177], %rd148, %r975, 1;\nadd.s64 %rd149, %rd26, 4611756662116582144;\ntcgen05.mma.cta_group::2.kind::f16 [%r165], [%r178], %rd149, %r975, 1;\n"
    "add.s64 %rd150, %rd26, 4611756662116582272;\ntcgen05.mma.cta_group::2.kind::f16 [%r165], [%r179], %rd150, %r975, 1;\nsetp.ne.s32 %p253, %r1387, %r202;\n@%p253 bra $L__BB0_98;\nmov.b16 %rs12, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r19], %rs12;\n$L__BB0_98:\nadd.s32 %r1395, %r1395, 1;\nsetp.ge.s32 %p254, %r211, %r193;\n@%p254 bra $L__BB0_103;\n"
    "not.pred %p255, %p317;\n@%p255 bra $L__BB0_101;\nshl.b32 %r979, %r1381, 3;\nadd.s32 %r977, %r979, %r10;\n{\n.reg .pred p;\nL_W_26:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r977], %r1379, 10000000;\n"
    "@!p bra L_W_26;\n}\n$L__BB0_101:\nshl.b32 %r997, %r1381, 14;\nadd.s32 %r998, %r997, %r4;\nshr.u32 %r999, %r998, 4;\nand.b32 %r1000, %r999, 16320;\ncvt.u64.u32 %rd167, %r1000;\n"
    "or.b64 %rd152, %rd167, 4611756662049538048;\nmov.b32 %r995, 270533776;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd9, %rd152, %r995, 0;\nor.b64 %rd154, %rd167, 4611756662049538050;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r164], %rd17, %rd154, %r995, 1;\nor.b64 %rd156, %rd167, 4611756662049538052;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd18, %rd156, %r995, 1;\n"
    "or.b64 %rd158, %rd167, 4611756662049538054;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd19, %rd158, %r995, 1;\nadd.s64 %rd160, %rd167, 4611756662049538560;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r164], %rd20, %rd160, %r995, 1;\nadd.s64 %rd162, %rd167, 4611756662049538562;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd21, %rd162, %r995, 1;\n"
    "add.s64 %rd164, %rd167, 4611756662049538564;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd22, %rd164, %r995, 1;\nadd.s64 %rd166, %rd167, 4611756662049538566;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r164], %rd23, %rd166, %r995, 1;\nmov.b16 %rs13, 3;\ntcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r15], %rs13;\n"
    "setp.ne.s32 %p256, %r1387, %r203;\n@%p256 bra $L__BB0_103;\nmov.b16 %rs14, 3;\ntcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r9], %rs14;\n$L__BB0_103:\n"
    "setp.ge.s32 %p257, %r211, %r194;\nshl.b32 %r1003, %r1380, 3;\nadd.s32 %r1002, %r1003, %r13;\nmov.b16 %rs15, 3;\ntcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r1002], %rs15;\n"
    "add.s32 %r1004, %r1380, 1;\nsetp.eq.s32 %p258, %r1004, 4;\nselp.b32 %r1380, 0, %r1004, %p258;\nselp.u32 %r1005, 1, 0, %p258;\nxor.b32 %r1378, %r1378, %r1005;\n@%p257 bra $L__BB0_105;\nshl.b32 %r1007, %r1381, 3;\n"
    "add.s32 %r1006, %r1007, %r11;\nmov.b16 %rs16, 3;\ntcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r1006], %rs16;\nadd.s32 %r1008, %r1381, 1;\nsetp.eq.s32 %p259, %r1008, 6;\n"
    "selp.b32 %r1381, 0, %r1008, %p259;\nselp.u32 %r1009, 1, 0, %p259;\nxor.b32 %r1379, %r1379, %r1009;\n$L__BB0_105:\nsetp.lt.s32 %p260, %r211, %r194;\nmov.u32 %r1387, %r211;\n@%p260 bra $L__BB0_77;\n"
    "setp.gt.s32 %p261, %r193, 0;\nsetp.gt.s32 %p262, %r192, 0;\nselp.u32 %r1010, 1, 0, %p262;\nadd.s32 %r1385, %r1385, %r1010;\nselp.u32 %r1011, 1, 0, %p261;\nadd.s32 %r1384, %r1384, %r1011;\n$L__BB0_107:\n"
    "add.s32 %r1377, %r1377, 1;\nsetp.ne.s32 %p263, %r1377, %r34;\n@%p263 bra $L__BB0_62;\n$L__BB0_108:\nsetp.ne.s32 %p316, %r25, 8;\ntcgen05.fence::before_thread_sync;\nbarrier.cluster.arrive.aligned;\n"
    "barrier.cluster.wait.aligned;\n@%p316 bra $L__BB0_178;\ntcgen05.fence::after_thread_sync;\ntcgen05.dealloc.cta_group::2.sync.aligned.b32 %r26, 512;\nbra.uni $L__BB0_178;\n$L__BB0_110:\n"
    "ld.param.f32 %f4154, [fa4_fwd_cg2_bf16_bhsd_d128_param_14];\nsetmaxnreg.inc.sync.aligned.u32 208;\nshl.b32 %r360, %r25, 21;\nand.b32 %r361, %r360, 6291456;\nsetp.lt.u32 %p12, %r24, 128;\nselp.b32 %r362, 0, 128, %p12;\n"
    "add.s32 %r363, %r26, %r362;\nor.b32 %r233, %r363, %r361;\nselp.b32 %r364, 256, 384, %p12;\nadd.s32 %r365, %r26, %r364;\nor.b32 %r234, %r365, %r361;\nselp.b32 %r235, %r14, %r15, %p12;\nselp.b32 %r356, %r16, %r17, %p12;\n"
    "mapa.shared::cluster.u32 %r355, %r356, 0;\nselp.b32 %r237, %r18, %r19, %p12;\nselp.b32 %r358, %r20, %r21, %p12;\nmapa.shared::cluster.u32 %r357, %r358, 0;\nmul.ftz.f32 %f1, %f4154, 0f3FB8AA3B;\n"
    "mov.b32 %r359, 2139095040;\nmov.b32 %f695, %r359;\nneg.ftz.f32 %f2, %f695;\nsetp.lt.s32 %p13, %r34, 1;\n@%p13 bra $L__BB0_177;\nsetp.lt.u32 %p14, %r24, 128;\nsetp.ne.s32 %p15, %r279, 0;\nsetp.gt.s32 %p16, %r29, %r32;\n"
    "setp.lt.s32 %p17, %r27, 9;\nsetp.gt.u32 %p18, %r31, 15;\nshr.u32 %r369, %r31, 2;\nadd.s32 %r370, %r369, -2;\nselp.b32 %r371, %r370, 0, %p18;\nselp.b32 %r372, %r371, 0, %p17;\nselp.b32 %r373, %r372, 0, %p16;\n"
    "selp.b32 %r239, %r373, 0, %p15;\nselp.b32 %r374, 0, 256, %p14;\nshl.b32 %r375, %r280, 7;\nadd.s32 %r240, %r375, %r374;\nmov.b32 %r1406, 0;\ncvt.s64.s32 %rd50, %r277;\ncvt.s64.s32 %rd57, %r278;\nmov.u32 %r1407, %r1406;\n"
    "mov.u32 %r1408, %r1406;\n$L__BB0_112:\nsetp.lt.s32 %p19, %r239, 1;\nmov.u32 %r1409, %r33;\n@%p19 bra $L__BB0_114;\nshr.u32 %r376, %r1406, 1;\nmad.lo.s32 %r377, %r376, %r239, %r33;\nrem.u32 %r1409, %r377, %r32;\n"
    "$L__BB0_114:\nsetp.ne.s32 %p20, %r279, 0;\nand.b32 %r378, %r1406, 1;\nsetp.eq.b32 %p21, %r378, 1;\nnot.b32 %r379, %r1409;\nadd.s32 %r380, %r32, %r379;\nselp.b32 %r381, %r380, %r1409, %p21;\n"
    "selp.b32 %r382, %r381, %r1409, %p20;\nmad.lo.s32 %r246, %r1406, %r32, %r382;\nsetp.ge.s32 %p22, %r246, %r30;\n@%p22 bra $L__BB0_176;\nld.param.u32 %r1334, [fa4_fwd_cg2_bf16_bhsd_d128_param_10];\n"
    "setp.eq.s32 %p23, %r279, 0;\nsetp.lt.u32 %p24, %r24, 128;\ndiv.s32 %r383, %r246, %r29;\nmul.lo.s32 %r384, %r383, %r29;\nsub.s32 %r385, %r246, %r384;\nnot.b32 %r386, %r383;\nadd.s32 %r387, %r27, %r386;\n"
    "selp.b32 %r388, %r383, %r387, %p23;\ndiv.s32 %r247, %r385, %r1334;\nmul.lo.s32 %r389, %r247, %r1334;\nsub.s32 %r248, %r385, %r389;\nshl.b32 %r390, %r388, 9;\nor.b32 %r391, %r390, 256;\nsetp.lt.s32 %p25, %r391, %r277;\n"
    "min.s32 %r392, %r391, %r277;\nadd.s32 %r393, %r390, 512;\nmin.s32 %r394, %r393, %r277;\nsetp.lt.s32 %p26, %r390, %r277;\nmin.s32 %r395, %r392, %r278;\nselp.b32 %r396, %r278, %r395, %p23;\n"
    "selp.b32 %r397, %r396, 0, %p26;\nmin.s32 %r398, %r394, %r278;\nselp.b32 %r399, %r278, %r398, %p23;\nselp.b32 %r400, %r399, 0, %p25;\nselp.b32 %r401, %r397, %r400, %p24;\nadd.s32 %r402, %r401, 127;\n"
    "shr.s32 %r249, %r402, 7;\nadd.s32 %r250, %r240, %r390;\nand.b32 %r403, %r24, 127;\nadd.s32 %r251, %r250, %r403;\nsetp.lt.s32 %p27, %r249, 1;\nmov.f32 %f4294, 0f00000000;\nmov.u32 %r1413, %r1408;\nmov.f32 %f4291, %f2;\n"
    "@%p27 bra $L__BB0_136;\nsetp.eq.s32 %p28, %r279, 0;\nsetp.ge.s32 %p29, %r251, %r277;\nor.pred %p2, %p28, %p29;\nadd.s32 %r405, %r251, 1;\nmin.s32 %r252, %r405, %r278;\nmov.f32 %f4294, 0f00000000;\nmov.b32 %r1410, 0;\n"
    "mov.f32 %f4291, %f2;\n$L__BB0_117:\nmov.f32 %f4, %f4291;\nadd.s32 %r412, %r250, 128;\nsetp.gt.s32 %p30, %r412, %r277;\nadd.s32 %r413, %r1410, %r1408;\nshl.b32 %r254, %r1410, 7;\nand.b32 %r407, %r413, 1;\n{\n"
    ".reg .pred p;\nL_W_27:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r235], %r407, 10000000;\n@!p bra L_W_27;\n}\ntcgen05.fence::after_thread_sync;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4255,%f4256,%f4257,%f4258,%f4259,%f4260,%f4261,%f4262,%f4263,%f4264,%f4265,%f4266,%f4267,%f4268,%f4269,%f4270,%f4271,%f4272,%f4273,%f4274,%f4275,%f4276,%f4277,%f4278,%f4279,%f4280,%f4281,%f4282,%f4283,%f4284,%f4285,%f4286}, [%r234];\n"
    "add.s32 %r409, %r234, 32;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4174,%f4173,%f4172,%f4171,%f4170,%f4169,%f4168,%f4167,%f4166,%f4165,%f4164,%f4163,%f4162,%f4161,%f4160,%f4159,%f4239,%f4240,%f4241,%f4242,%f4243,%f4244,%f4245,%f4246,%f4247,%f4248,%f4249,%f4250,%f4251,%f4252,%f4253,%f4254}, [%r409];\n"
    "add.s32 %r410, %r234, 64;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4206,%f4205,%f4204,%f4203,%f4202,%f4201,%f4200,%f4199,%f4198,%f4197,%f4196,%f4195,%f4194,%f4193,%f4192,%f4191,%f4190,%f4189,%f4188,%f4187,%f4186,%f4185,%f4184,%f4183,%f4182,%f4181,%f4180,%f4179,%f4178,%f4177,%f4176,%f4175}, [%r410];\n"
    "add.s32 %r411, %r234, 96;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4238,%f4237,%f4236,%f4235,%f4234,%f4233,%f4232,%f4231,%f4230,%f4229,%f4228,%f4227,%f4226,%f4225,%f4224,%f4223,%f4222,%f4221,%f4220,%f4219,%f4218,%f4217,%f4216,%f4215,%f4214,%f4213,%f4212,%f4211,%f4210,%f4209,%f4208,%f4207}, [%r411];\n"
    "tcgen05.wait::ld.sync.aligned;\nadd.s32 %r414, %r254, 128;\nsetp.gt.s32 %p31, %r414, %r278;\nor.pred %p32, %p31, %p30;\n@%p32 bra $L__BB0_123;\nsetp.eq.s32 %p35, %r279, 0;\n@%p35 bra $L__BB0_119;\nbra.uni $L__BB0_120;\n"
    "$L__BB0_119:\nsetp.lt.s32 %p39, %r251, %r277;\nmov.b32 %r1412, 0;\nmov.pred %p318, -1;\n@%p39 bra $L__BB0_125;\nbra.uni $L__BB0_124;\n$L__BB0_120:\nsetp.ge.s32 %p36, %r251, %r277;\nadd.s32 %r256, %r254, 127;\n"
    "setp.le.s32 %p318, %r256, %r250;\nmov.b32 %r1412, 0;\n@%p36 bra $L__BB0_124;\nsetp.le.s32 %p37, %r256, %r250;\nmov.u32 %r1411, %r252;\n@%p37 bra $L__BB0_125;\n$L__BB0_122:\nadd.s32 %r417, %r254, 32;\n"
    "add.s32 %r418, %r254, 64;\nadd.s32 %r419, %r254, 96;\nsetp.lt.s32 %p41, %r254, %r1411;\nselp.f32 %f4255, %f4255, %f2, %p41;\nsetp.lt.s32 %p42, %r417, %r1411;\nselp.f32 %f4174, %f4174, %f2, %p42;\n"
    "setp.lt.s32 %p43, %r418, %r1411;\nselp.f32 %f4206, %f4206, %f2, %p43;\nsetp.lt.s32 %p44, %r419, %r1411;\nselp.f32 %f4238, %f4238, %f2, %p44;\nmax.NaN.f32 %f826, %f4, %f4255;\nmax.NaN.f32 %f829, %f2, %f4174;\n"
    "max.NaN.f32 %f832, %f2, %f4206;\nmax.NaN.f32 %f835, %f2, %f4238;\nadd.s32 %r420, %r254, 1;\nsetp.lt.s32 %p45, %r420, %r1411;\nselp.f32 %f4256, %f4256, %f2, %p45;\nadd.s32 %r421, %r254, 33;\n"
    "setp.lt.s32 %p46, %r421, %r1411;\nselp.f32 %f4173, %f4173, %f2, %p46;\nadd.s32 %r422, %r254, 65;\nsetp.lt.s32 %p47, %r422, %r1411;\nselp.f32 %f4205, %f4205, %f2, %p47;\nadd.s32 %r423, %r254, 97;\n"
    "setp.lt.s32 %p48, %r423, %r1411;\nselp.f32 %f4237, %f4237, %f2, %p48;\nmax.NaN.f32 %f838, %f826, %f4256;\nmax.NaN.f32 %f841, %f829, %f4173;\nmax.NaN.f32 %f844, %f832, %f4205;\nmax.NaN.f32 %f847, %f835, %f4237;\n"
    "add.s32 %r424, %r254, 2;\nsetp.lt.s32 %p49, %r424, %r1411;\nselp.f32 %f4257, %f4257, %f2, %p49;\nadd.s32 %r425, %r254, 34;\nsetp.lt.s32 %p50, %r425, %r1411;\nselp.f32 %f4172, %f4172, %f2, %p50;\n"
    "add.s32 %r426, %r254, 66;\nsetp.lt.s32 %p51, %r426, %r1411;\nselp.f32 %f4204, %f4204, %f2, %p51;\nadd.s32 %r427, %r254, 98;\nsetp.lt.s32 %p52, %r427, %r1411;\nselp.f32 %f4236, %f4236, %f2, %p52;\n"
    "max.NaN.f32 %f850, %f838, %f4257;\nmax.NaN.f32 %f853, %f841, %f4172;\nmax.NaN.f32 %f856, %f844, %f4204;\nmax.NaN.f32 %f859, %f847, %f4236;\nadd.s32 %r428, %r254, 3;\nsetp.lt.s32 %p53, %r428, %r1411;\n"
    "selp.f32 %f4258, %f4258, %f2, %p53;\nadd.s32 %r429, %r254, 35;\nsetp.lt.s32 %p54, %r429, %r1411;\nselp.f32 %f4171, %f4171, %f2, %p54;\nadd.s32 %r430, %r254, 67;\nsetp.lt.s32 %p55, %r430, %r1411;\n"
    "selp.f32 %f4203, %f4203, %f2, %p55;\nadd.s32 %r431, %r254, 99;\nsetp.lt.s32 %p56, %r431, %r1411;\nselp.f32 %f4235, %f4235, %f2, %p56;\nmax.NaN.f32 %f862, %f850, %f4258;\nmax.NaN.f32 %f865, %f853, %f4171;\n"
    "max.NaN.f32 %f868, %f856, %f4203;\nmax.NaN.f32 %f871, %f859, %f4235;\nadd.s32 %r432, %r254, 4;\nsetp.lt.s32 %p57, %r432, %r1411;\nselp.f32 %f4259, %f4259, %f2, %p57;\nadd.s32 %r433, %r254, 36;\n"
    "setp.lt.s32 %p58, %r433, %r1411;\nselp.f32 %f4170, %f4170, %f2, %p58;\nadd.s32 %r434, %r254, 68;\nsetp.lt.s32 %p59, %r434, %r1411;\nselp.f32 %f4202, %f4202, %f2, %p59;\nadd.s32 %r435, %r254, 100;\n"
    "setp.lt.s32 %p60, %r435, %r1411;\nselp.f32 %f4234, %f4234, %f2, %p60;\nmax.NaN.f32 %f874, %f862, %f4259;\nmax.NaN.f32 %f877, %f865, %f4170;\nmax.NaN.f32 %f880, %f868, %f4202;\nmax.NaN.f32 %f883, %f871, %f4234;\n"
    "add.s32 %r436, %r254, 5;\nsetp.lt.s32 %p61, %r436, %r1411;\nselp.f32 %f4260, %f4260, %f2, %p61;\nadd.s32 %r437, %r254, 37;\nsetp.lt.s32 %p62, %r437, %r1411;\nselp.f32 %f4169, %f4169, %f2, %p62;\n"
    "add.s32 %r438, %r254, 69;\nsetp.lt.s32 %p63, %r438, %r1411;\nselp.f32 %f4201, %f4201, %f2, %p63;\nadd.s32 %r439, %r254, 101;\nsetp.lt.s32 %p64, %r439, %r1411;\nselp.f32 %f4233, %f4233, %f2, %p64;\n"
    "max.NaN.f32 %f886, %f874, %f4260;\nmax.NaN.f32 %f889, %f877, %f4169;\nmax.NaN.f32 %f892, %f880, %f4201;\nmax.NaN.f32 %f895, %f883, %f4233;\nadd.s32 %r440, %r254, 6;\nsetp.lt.s32 %p65, %r440, %r1411;\n"
    "selp.f32 %f4261, %f4261, %f2, %p65;\nadd.s32 %r441, %r254, 38;\nsetp.lt.s32 %p66, %r441, %r1411;\nselp.f32 %f4168, %f4168, %f2, %p66;\nadd.s32 %r442, %r254, 70;\nsetp.lt.s32 %p67, %r442, %r1411;\n"
    "selp.f32 %f4200, %f4200, %f2, %p67;\nadd.s32 %r443, %r254, 102;\nsetp.lt.s32 %p68, %r443, %r1411;\nselp.f32 %f4232, %f4232, %f2, %p68;\nmax.NaN.f32 %f898, %f886, %f4261;\nmax.NaN.f32 %f901, %f889, %f4168;\n"
    "max.NaN.f32 %f904, %f892, %f4200;\nmax.NaN.f32 %f907, %f895, %f4232;\nadd.s32 %r444, %r254, 7;\nsetp.lt.s32 %p69, %r444, %r1411;\nselp.f32 %f4262, %f4262, %f2, %p69;\nadd.s32 %r445, %r254, 39;\n"
    "setp.lt.s32 %p70, %r445, %r1411;\nselp.f32 %f4167, %f4167, %f2, %p70;\nadd.s32 %r446, %r254, 71;\nsetp.lt.s32 %p71, %r446, %r1411;\nselp.f32 %f4199, %f4199, %f2, %p71;\nadd.s32 %r447, %r254, 103;\n"
    "setp.lt.s32 %p72, %r447, %r1411;\nselp.f32 %f4231, %f4231, %f2, %p72;\nmax.NaN.f32 %f910, %f898, %f4262;\nmax.NaN.f32 %f913, %f901, %f4167;\nmax.NaN.f32 %f916, %f904, %f4199;\nmax.NaN.f32 %f919, %f907, %f4231;\n"
    "add.s32 %r448, %r254, 8;\nsetp.lt.s32 %p73, %r448, %r1411;\nselp.f32 %f4263, %f4263, %f2, %p73;\nadd.s32 %r449, %r254, 40;\nsetp.lt.s32 %p74, %r449, %r1411;\nselp.f32 %f4166, %f4166, %f2, %p74;\n"
    "add.s32 %r450, %r254, 72;\nsetp.lt.s32 %p75, %r450, %r1411;\nselp.f32 %f4198, %f4198, %f2, %p75;\nadd.s32 %r451, %r254, 104;\nsetp.lt.s32 %p76, %r451, %r1411;\nselp.f32 %f4230, %f4230, %f2, %p76;\n"
    "max.NaN.f32 %f922, %f910, %f4263;\nmax.NaN.f32 %f925, %f913, %f4166;\nmax.NaN.f32 %f928, %f916, %f4198;\nmax.NaN.f32 %f931, %f919, %f4230;\nadd.s32 %r452, %r254, 9;\nsetp.lt.s32 %p77, %r452, %r1411;\n"
    "selp.f32 %f4264, %f4264, %f2, %p77;\nadd.s32 %r453, %r254, 41;\nsetp.lt.s32 %p78, %r453, %r1411;\nselp.f32 %f4165, %f4165, %f2, %p78;\nadd.s32 %r454, %r254, 73;\nsetp.lt.s32 %p79, %r454, %r1411;\n"
    "selp.f32 %f4197, %f4197, %f2, %p79;\nadd.s32 %r455, %r254, 105;\nsetp.lt.s32 %p80, %r455, %r1411;\nselp.f32 %f4229, %f4229, %f2, %p80;\nmax.NaN.f32 %f934, %f922, %f4264;\nmax.NaN.f32 %f937, %f925, %f4165;\n"
    "max.NaN.f32 %f940, %f928, %f4197;\nmax.NaN.f32 %f943, %f931, %f4229;\nadd.s32 %r456, %r254, 10;\nsetp.lt.s32 %p81, %r456, %r1411;\nselp.f32 %f4265, %f4265, %f2, %p81;\nadd.s32 %r457, %r254, 42;\n"
    "setp.lt.s32 %p82, %r457, %r1411;\nselp.f32 %f4164, %f4164, %f2, %p82;\nadd.s32 %r458, %r254, 74;\nsetp.lt.s32 %p83, %r458, %r1411;\nselp.f32 %f4196, %f4196, %f2, %p83;\nadd.s32 %r459, %r254, 106;\n"
    "setp.lt.s32 %p84, %r459, %r1411;\nselp.f32 %f4228, %f4228, %f2, %p84;\nmax.NaN.f32 %f946, %f934, %f4265;\nmax.NaN.f32 %f949, %f937, %f4164;\nmax.NaN.f32 %f952, %f940, %f4196;\nmax.NaN.f32 %f955, %f943, %f4228;\n"
    "add.s32 %r460, %r254, 11;\nsetp.lt.s32 %p85, %r460, %r1411;\nselp.f32 %f4266, %f4266, %f2, %p85;\nadd.s32 %r461, %r254, 43;\nsetp.lt.s32 %p86, %r461, %r1411;\nselp.f32 %f4163, %f4163, %f2, %p86;\n"
    "add.s32 %r462, %r254, 75;\nsetp.lt.s32 %p87, %r462, %r1411;\nselp.f32 %f4195, %f4195, %f2, %p87;\nadd.s32 %r463, %r254, 107;\nsetp.lt.s32 %p88, %r463, %r1411;\nselp.f32 %f4227, %f4227, %f2, %p88;\n"
    "max.NaN.f32 %f958, %f946, %f4266;\nmax.NaN.f32 %f961, %f949, %f4163;\nmax.NaN.f32 %f964, %f952, %f4195;\nmax.NaN.f32 %f967, %f955, %f4227;\nadd.s32 %r464, %r254, 12;\nsetp.lt.s32 %p89, %r464, %r1411;\n"
    "selp.f32 %f4267, %f4267, %f2, %p89;\nadd.s32 %r465, %r254, 44;\nsetp.lt.s32 %p90, %r465, %r1411;\nselp.f32 %f4162, %f4162, %f2, %p90;\nadd.s32 %r466, %r254, 76;\nsetp.lt.s32 %p91, %r466, %r1411;\n"
    "selp.f32 %f4194, %f4194, %f2, %p91;\nadd.s32 %r467, %r254, 108;\nsetp.lt.s32 %p92, %r467, %r1411;\nselp.f32 %f4226, %f4226, %f2, %p92;\nmax.NaN.f32 %f970, %f958, %f4267;\nmax.NaN.f32 %f973, %f961, %f4162;\n"
    "max.NaN.f32 %f976, %f964, %f4194;\nmax.NaN.f32 %f979, %f967, %f4226;\nadd.s32 %r468, %r254, 13;\nsetp.lt.s32 %p93, %r468, %r1411;\nselp.f32 %f4268, %f4268, %f2, %p93;\nadd.s32 %r469, %r254, 45;\n"
    "setp.lt.s32 %p94, %r469, %r1411;\nselp.f32 %f4161, %f4161, %f2, %p94;\nadd.s32 %r470, %r254, 77;\nsetp.lt.s32 %p95, %r470, %r1411;\nselp.f32 %f4193, %f4193, %f2, %p95;\nadd.s32 %r471, %r254, 109;\n"
    "setp.lt.s32 %p96, %r471, %r1411;\nselp.f32 %f4225, %f4225, %f2, %p96;\nmax.NaN.f32 %f982, %f970, %f4268;\nmax.NaN.f32 %f985, %f973, %f4161;\nmax.NaN.f32 %f988, %f976, %f4193;\nmax.NaN.f32 %f991, %f979, %f4225;\n"
    "add.s32 %r472, %r254, 14;\nsetp.lt.s32 %p97, %r472, %r1411;\nselp.f32 %f4269, %f4269, %f2, %p97;\nadd.s32 %r473, %r254, 46;\nsetp.lt.s32 %p98, %r473, %r1411;\nselp.f32 %f4160, %f4160, %f2, %p98;\n"
    "add.s32 %r474, %r254, 78;\nsetp.lt.s32 %p99, %r474, %r1411;\nselp.f32 %f4192, %f4192, %f2, %p99;\nadd.s32 %r475, %r254, 110;\nsetp.lt.s32 %p100, %r475, %r1411;\nselp.f32 %f4224, %f4224, %f2, %p100;\n"
    "max.NaN.f32 %f994, %f982, %f4269;\nmax.NaN.f32 %f997, %f985, %f4160;\nmax.NaN.f32 %f1000, %f988, %f4192;\nmax.NaN.f32 %f1003, %f991, %f4224;\nadd.s32 %r476, %r254, 15;\nsetp.lt.s32 %p101, %r476, %r1411;\n"
    "selp.f32 %f4270, %f4270, %f2, %p101;\nadd.s32 %r477, %r254, 47;\nsetp.lt.s32 %p102, %r477, %r1411;\nselp.f32 %f4159, %f4159, %f2, %p102;\nadd.s32 %r478, %r254, 79;\nsetp.lt.s32 %p103, %r478, %r1411;\n"
    "selp.f32 %f4191, %f4191, %f2, %p103;\nadd.s32 %r479, %r254, 111;\nsetp.lt.s32 %p104, %r479, %r1411;\nselp.f32 %f4223, %f4223, %f2, %p104;\nmax.NaN.f32 %f1006, %f994, %f4270;\nmax.NaN.f32 %f1009, %f997, %f4159;\n"
    "max.NaN.f32 %f1012, %f1000, %f4191;\nmax.NaN.f32 %f1015, %f1003, %f4223;\nadd.s32 %r480, %r254, 16;\nsetp.lt.s32 %p105, %r480, %r1411;\nselp.f32 %f4271, %f4271, %f2, %p105;\nadd.s32 %r481, %r254, 48;\n"
    "setp.lt.s32 %p106, %r481, %r1411;\nselp.f32 %f4239, %f4239, %f2, %p106;\nadd.s32 %r482, %r254, 80;\nsetp.lt.s32 %p107, %r482, %r1411;\nselp.f32 %f4190, %f4190, %f2, %p107;\nadd.s32 %r483, %r254, 112;\n"
    "setp.lt.s32 %p108, %r483, %r1411;\nselp.f32 %f4222, %f4222, %f2, %p108;\nmax.NaN.f32 %f1018, %f1006, %f4271;\nmax.NaN.f32 %f1021, %f1009, %f4239;\nmax.NaN.f32 %f1024, %f1012, %f4190;\n"
    "max.NaN.f32 %f1027, %f1015, %f4222;\nadd.s32 %r484, %r254, 17;\nsetp.lt.s32 %p109, %r484, %r1411;\nselp.f32 %f4272, %f4272, %f2, %p109;\nadd.s32 %r485, %r254, 49;\nsetp.lt.s32 %p110, %r485, %r1411;\n"
    "selp.f32 %f4240, %f4240, %f2, %p110;\nadd.s32 %r486, %r254, 81;\nsetp.lt.s32 %p111, %r486, %r1411;\nselp.f32 %f4189, %f4189, %f2, %p111;\nadd.s32 %r487, %r254, 113;\nsetp.lt.s32 %p112, %r487, %r1411;\n"
    "selp.f32 %f4221, %f4221, %f2, %p112;\nmax.NaN.f32 %f1030, %f1018, %f4272;\nmax.NaN.f32 %f1033, %f1021, %f4240;\nmax.NaN.f32 %f1036, %f1024, %f4189;\nmax.NaN.f32 %f1039, %f1027, %f4221;\nadd.s32 %r488, %r254, 18;\n"
    "setp.lt.s32 %p113, %r488, %r1411;\nselp.f32 %f4273, %f4273, %f2, %p113;\nadd.s32 %r489, %r254, 50;\nsetp.lt.s32 %p114, %r489, %r1411;\nselp.f32 %f4241, %f4241, %f2, %p114;\nadd.s32 %r490, %r254, 82;\n"
    "setp.lt.s32 %p115, %r490, %r1411;\nselp.f32 %f4188, %f4188, %f2, %p115;\nadd.s32 %r491, %r254, 114;\nsetp.lt.s32 %p116, %r491, %r1411;\nselp.f32 %f4220, %f4220, %f2, %p116;\nmax.NaN.f32 %f1042, %f1030, %f4273;\n"
    "max.NaN.f32 %f1045, %f1033, %f4241;\nmax.NaN.f32 %f1048, %f1036, %f4188;\nmax.NaN.f32 %f1051, %f1039, %f4220;\nadd.s32 %r492, %r254, 19;\nsetp.lt.s32 %p117, %r492, %r1411;\nselp.f32 %f4274, %f4274, %f2, %p117;\n"
    "add.s32 %r493, %r254, 51;\nsetp.lt.s32 %p118, %r493, %r1411;\nselp.f32 %f4242, %f4242, %f2, %p118;\nadd.s32 %r494, %r254, 83;\nsetp.lt.s32 %p119, %r494, %r1411;\nselp.f32 %f4187, %f4187, %f2, %p119;\n"
    "add.s32 %r495, %r254, 115;\nsetp.lt.s32 %p120, %r495, %r1411;\nselp.f32 %f4219, %f4219, %f2, %p120;\nmax.NaN.f32 %f1054, %f1042, %f4274;\nmax.NaN.f32 %f1057, %f1045, %f4242;\nmax.NaN.f32 %f1060, %f1048, %f4187;\n"
    "max.NaN.f32 %f1063, %f1051, %f4219;\nadd.s32 %r496, %r254, 20;\nsetp.lt.s32 %p121, %r496, %r1411;\nselp.f32 %f4275, %f4275, %f2, %p121;\nadd.s32 %r497, %r254, 52;\nsetp.lt.s32 %p122, %r497, %r1411;\n"
    "selp.f32 %f4243, %f4243, %f2, %p122;\nadd.s32 %r498, %r254, 84;\nsetp.lt.s32 %p123, %r498, %r1411;\nselp.f32 %f4186, %f4186, %f2, %p123;\nadd.s32 %r499, %r254, 116;\nsetp.lt.s32 %p124, %r499, %r1411;\n"
    "selp.f32 %f4218, %f4218, %f2, %p124;\nmax.NaN.f32 %f1066, %f1054, %f4275;\nmax.NaN.f32 %f1069, %f1057, %f4243;\nmax.NaN.f32 %f1072, %f1060, %f4186;\nmax.NaN.f32 %f1075, %f1063, %f4218;\nadd.s32 %r500, %r254, 21;\n"
    "setp.lt.s32 %p125, %r500, %r1411;\nselp.f32 %f4276, %f4276, %f2, %p125;\nadd.s32 %r501, %r254, 53;\nsetp.lt.s32 %p126, %r501, %r1411;\nselp.f32 %f4244, %f4244, %f2, %p126;\nadd.s32 %r502, %r254, 85;\n"
    "setp.lt.s32 %p127, %r502, %r1411;\nselp.f32 %f4185, %f4185, %f2, %p127;\nadd.s32 %r503, %r254, 117;\nsetp.lt.s32 %p128, %r503, %r1411;\nselp.f32 %f4217, %f4217, %f2, %p128;\nmax.NaN.f32 %f1078, %f1066, %f4276;\n"
    "max.NaN.f32 %f1081, %f1069, %f4244;\nmax.NaN.f32 %f1084, %f1072, %f4185;\nmax.NaN.f32 %f1087, %f1075, %f4217;\nadd.s32 %r504, %r254, 22;\nsetp.lt.s32 %p129, %r504, %r1411;\nselp.f32 %f4277, %f4277, %f2, %p129;\n"
    "add.s32 %r505, %r254, 54;\nsetp.lt.s32 %p130, %r505, %r1411;\nselp.f32 %f4245, %f4245, %f2, %p130;\nadd.s32 %r506, %r254, 86;\nsetp.lt.s32 %p131, %r506, %r1411;\nselp.f32 %f4184, %f4184, %f2, %p131;\n"
    "add.s32 %r507, %r254, 118;\nsetp.lt.s32 %p132, %r507, %r1411;\nselp.f32 %f4216, %f4216, %f2, %p132;\nmax.NaN.f32 %f1090, %f1078, %f4277;\nmax.NaN.f32 %f1093, %f1081, %f4245;\nmax.NaN.f32 %f1096, %f1084, %f4184;\n"
    "max.NaN.f32 %f1099, %f1087, %f4216;\nadd.s32 %r508, %r254, 23;\nsetp.lt.s32 %p133, %r508, %r1411;\nselp.f32 %f4278, %f4278, %f2, %p133;\nadd.s32 %r509, %r254, 55;\nsetp.lt.s32 %p134, %r509, %r1411;\n"
    "selp.f32 %f4246, %f4246, %f2, %p134;\nadd.s32 %r510, %r254, 87;\nsetp.lt.s32 %p135, %r510, %r1411;\nselp.f32 %f4183, %f4183, %f2, %p135;\nadd.s32 %r511, %r254, 119;\nsetp.lt.s32 %p136, %r511, %r1411;\n"
    "selp.f32 %f4215, %f4215, %f2, %p136;\nmax.NaN.f32 %f1102, %f1090, %f4278;\nmax.NaN.f32 %f1105, %f1093, %f4246;\nmax.NaN.f32 %f1108, %f1096, %f4183;\nmax.NaN.f32 %f1111, %f1099, %f4215;\nadd.s32 %r512, %r254, 24;\n"
    "setp.lt.s32 %p137, %r512, %r1411;\nselp.f32 %f4279, %f4279, %f2, %p137;\nadd.s32 %r513, %r254, 56;\nsetp.lt.s32 %p138, %r513, %r1411;\nselp.f32 %f4247, %f4247, %f2, %p138;\nadd.s32 %r514, %r254, 88;\n"
    "setp.lt.s32 %p139, %r514, %r1411;\nselp.f32 %f4182, %f4182, %f2, %p139;\nadd.s32 %r515, %r254, 120;\nsetp.lt.s32 %p140, %r515, %r1411;\nselp.f32 %f4214, %f4214, %f2, %p140;\nmax.NaN.f32 %f1114, %f1102, %f4279;\n"
    "max.NaN.f32 %f1117, %f1105, %f4247;\nmax.NaN.f32 %f1120, %f1108, %f4182;\nmax.NaN.f32 %f1123, %f1111, %f4214;\nadd.s32 %r516, %r254, 25;\nsetp.lt.s32 %p141, %r516, %r1411;\nselp.f32 %f4280, %f4280, %f2, %p141;\n"
    "add.s32 %r517, %r254, 57;\nsetp.lt.s32 %p142, %r517, %r1411;\nselp.f32 %f4248, %f4248, %f2, %p142;\nadd.s32 %r518, %r254, 89;\nsetp.lt.s32 %p143, %r518, %r1411;\nselp.f32 %f4181, %f4181, %f2, %p143;\n"
    "add.s32 %r519, %r254, 121;\nsetp.lt.s32 %p144, %r519, %r1411;\nselp.f32 %f4213, %f4213, %f2, %p144;\nmax.NaN.f32 %f1126, %f1114, %f4280;\nmax.NaN.f32 %f1129, %f1117, %f4248;\nmax.NaN.f32 %f1132, %f1120, %f4181;\n"
    "max.NaN.f32 %f1135, %f1123, %f4213;\nadd.s32 %r520, %r254, 26;\nsetp.lt.s32 %p145, %r520, %r1411;\nselp.f32 %f4281, %f4281, %f2, %p145;\nadd.s32 %r521, %r254, 58;\nsetp.lt.s32 %p146, %r521, %r1411;\n"
    "selp.f32 %f4249, %f4249, %f2, %p146;\nadd.s32 %r522, %r254, 90;\nsetp.lt.s32 %p147, %r522, %r1411;\nselp.f32 %f4180, %f4180, %f2, %p147;\nadd.s32 %r523, %r254, 122;\nsetp.lt.s32 %p148, %r523, %r1411;\n"
    "selp.f32 %f4212, %f4212, %f2, %p148;\nmax.NaN.f32 %f1138, %f1126, %f4281;\nmax.NaN.f32 %f1141, %f1129, %f4249;\nmax.NaN.f32 %f1144, %f1132, %f4180;\nmax.NaN.f32 %f1147, %f1135, %f4212;\nadd.s32 %r524, %r254, 27;\n"
    "setp.lt.s32 %p149, %r524, %r1411;\nselp.f32 %f4282, %f4282, %f2, %p149;\nadd.s32 %r525, %r254, 59;\nsetp.lt.s32 %p150, %r525, %r1411;\nselp.f32 %f4250, %f4250, %f2, %p150;\nadd.s32 %r526, %r254, 91;\n"
    "setp.lt.s32 %p151, %r526, %r1411;\nselp.f32 %f4179, %f4179, %f2, %p151;\nadd.s32 %r527, %r254, 123;\nsetp.lt.s32 %p152, %r527, %r1411;\nselp.f32 %f4211, %f4211, %f2, %p152;\nmax.NaN.f32 %f1150, %f1138, %f4282;\n"
    "max.NaN.f32 %f1153, %f1141, %f4250;\nmax.NaN.f32 %f1156, %f1144, %f4179;\nmax.NaN.f32 %f1159, %f1147, %f4211;\nadd.s32 %r528, %r254, 28;\nsetp.lt.s32 %p153, %r528, %r1411;\nselp.f32 %f4283, %f4283, %f2, %p153;\n"
    "add.s32 %r529, %r254, 60;\nsetp.lt.s32 %p154, %r529, %r1411;\nselp.f32 %f4251, %f4251, %f2, %p154;\nadd.s32 %r530, %r254, 92;\nsetp.lt.s32 %p155, %r530, %r1411;\nselp.f32 %f4178, %f4178, %f2, %p155;\n"
    "add.s32 %r531, %r254, 124;\nsetp.lt.s32 %p156, %r531, %r1411;\nselp.f32 %f4210, %f4210, %f2, %p156;\nmax.NaN.f32 %f1162, %f1150, %f4283;\nmax.NaN.f32 %f1165, %f1153, %f4251;\nmax.NaN.f32 %f1168, %f1156, %f4178;\n"
    "max.NaN.f32 %f1171, %f1159, %f4210;\nadd.s32 %r532, %r254, 29;\nsetp.lt.s32 %p157, %r532, %r1411;\nselp.f32 %f4284, %f4284, %f2, %p157;\nadd.s32 %r533, %r254, 61;\nsetp.lt.s32 %p158, %r533, %r1411;\n"
    "selp.f32 %f4252, %f4252, %f2, %p158;\nadd.s32 %r534, %r254, 93;\nsetp.lt.s32 %p159, %r534, %r1411;\nselp.f32 %f4177, %f4177, %f2, %p159;\nadd.s32 %r535, %r254, 125;\nsetp.lt.s32 %p160, %r535, %r1411;\n"
    "selp.f32 %f4209, %f4209, %f2, %p160;\nmax.NaN.f32 %f1174, %f1162, %f4284;\nmax.NaN.f32 %f1177, %f1165, %f4252;\nmax.NaN.f32 %f1180, %f1168, %f4177;\nmax.NaN.f32 %f1183, %f1171, %f4209;\nadd.s32 %r536, %r254, 30;\n"
    "setp.lt.s32 %p161, %r536, %r1411;\nselp.f32 %f4285, %f4285, %f2, %p161;\nadd.s32 %r537, %r254, 62;\nsetp.lt.s32 %p162, %r537, %r1411;\nselp.f32 %f4253, %f4253, %f2, %p162;\nadd.s32 %r538, %r254, 94;\n"
    "setp.lt.s32 %p163, %r538, %r1411;\nselp.f32 %f4176, %f4176, %f2, %p163;\nadd.s32 %r539, %r254, 126;\nsetp.lt.s32 %p164, %r539, %r1411;\nselp.f32 %f4208, %f4208, %f2, %p164;\nmax.NaN.f32 %f1186, %f1174, %f4285;\n"
    "max.NaN.f32 %f1189, %f1177, %f4253;\nmax.NaN.f32 %f1192, %f1180, %f4176;\nmax.NaN.f32 %f1195, %f1183, %f4208;\nadd.s32 %r540, %r254, 31;\nsetp.lt.s32 %p165, %r540, %r1411;\nselp.f32 %f4286, %f4286, %f2, %p165;\n"
    "add.s32 %r541, %r254, 63;\nsetp.lt.s32 %p166, %r541, %r1411;\nselp.f32 %f4254, %f4254, %f2, %p166;\nadd.s32 %r542, %r254, 95;\nsetp.lt.s32 %p167, %r542, %r1411;\nselp.f32 %f4175, %f4175, %f2, %p167;\n"
    "add.s32 %r543, %r254, 127;\nsetp.lt.s32 %p168, %r543, %r1411;\nselp.f32 %f4207, %f4207, %f2, %p168;\nmax.NaN.f32 %f4287, %f1186, %f4286;\nmax.NaN.f32 %f4288, %f1189, %f4254;\nmax.NaN.f32 %f4289, %f1192, %f4175;\n"
    "max.NaN.f32 %f4290, %f1195, %f4207;\nbra.uni $L__BB0_126;\n$L__BB0_123:\nsetp.ge.s32 %p34, %r251, %r277;\nselp.b32 %r1412, 0, %r278, %p34;\nmov.pred %p318, 0;\nmov.u32 %r1411, %r252;\n@%p2 bra $L__BB0_124;\n"
    "bra.uni $L__BB0_122;\n$L__BB0_124:\nnot.pred %p40, %p318;\nmov.u32 %r1411, %r1412;\n@%p40 bra $L__BB0_122;\n$L__BB0_125:\nmax.NaN.f32 %f1210, %f4, %f4255;\nmax.NaN.f32 %f1213, %f2, %f4174;\n"
    "max.NaN.f32 %f1216, %f2, %f4206;\nmax.NaN.f32 %f1219, %f2, %f4238;\nmax.NaN.f32 %f1222, %f1210, %f4256;\nmax.NaN.f32 %f1225, %f1213, %f4173;\nmax.NaN.f32 %f1228, %f1216, %f4205;\nmax.NaN.f32 %f1231, %f1219, %f4237;\n"
    "max.NaN.f32 %f1234, %f1222, %f4257;\nmax.NaN.f32 %f1237, %f1225, %f4172;\nmax.NaN.f32 %f1240, %f1228, %f4204;\nmax.NaN.f32 %f1243, %f1231, %f4236;\nmax.NaN.f32 %f1246, %f1234, %f4258;\n"
    "max.NaN.f32 %f1249, %f1237, %f4171;\nmax.NaN.f32 %f1252, %f1240, %f4203;\nmax.NaN.f32 %f1255, %f1243, %f4235;\nmax.NaN.f32 %f1258, %f1246, %f4259;\nmax.NaN.f32 %f1261, %f1249, %f4170;\n"
    "max.NaN.f32 %f1264, %f1252, %f4202;\nmax.NaN.f32 %f1267, %f1255, %f4234;\nmax.NaN.f32 %f1270, %f1258, %f4260;\nmax.NaN.f32 %f1273, %f1261, %f4169;\nmax.NaN.f32 %f1276, %f1264, %f4201;\n"
    "max.NaN.f32 %f1279, %f1267, %f4233;\nmax.NaN.f32 %f1282, %f1270, %f4261;\nmax.NaN.f32 %f1285, %f1273, %f4168;\nmax.NaN.f32 %f1288, %f1276, %f4200;\nmax.NaN.f32 %f1291, %f1279, %f4232;\n"
    "max.NaN.f32 %f1294, %f1282, %f4262;\nmax.NaN.f32 %f1297, %f1285, %f4167;\nmax.NaN.f32 %f1300, %f1288, %f4199;\nmax.NaN.f32 %f1303, %f1291, %f4231;\nmax.NaN.f32 %f1306, %f1294, %f4263;\n"
    "max.NaN.f32 %f1309, %f1297, %f4166;\nmax.NaN.f32 %f1312, %f1300, %f4198;\nmax.NaN.f32 %f1315, %f1303, %f4230;\nmax.NaN.f32 %f1318, %f1306, %f4264;\nmax.NaN.f32 %f1321, %f1309, %f4165;\n"
    "max.NaN.f32 %f1324, %f1312, %f4197;\nmax.NaN.f32 %f1327, %f1315, %f4229;\nmax.NaN.f32 %f1330, %f1318, %f4265;\nmax.NaN.f32 %f1333, %f1321, %f4164;\nmax.NaN.f32 %f1336, %f1324, %f4196;\n"
    "max.NaN.f32 %f1339, %f1327, %f4228;\nmax.NaN.f32 %f1342, %f1330, %f4266;\nmax.NaN.f32 %f1345, %f1333, %f4163;\nmax.NaN.f32 %f1348, %f1336, %f4195;\nmax.NaN.f32 %f1351, %f1339, %f4227;\n"
    "max.NaN.f32 %f1354, %f1342, %f4267;\nmax.NaN.f32 %f1357, %f1345, %f4162;\nmax.NaN.f32 %f1360, %f1348, %f4194;\nmax.NaN.f32 %f1363, %f1351, %f4226;\nmax.NaN.f32 %f1366, %f1354, %f4268;\n"
    "max.NaN.f32 %f1369, %f1357, %f4161;\nmax.NaN.f32 %f1372, %f1360, %f4193;\nmax.NaN.f32 %f1375, %f1363, %f4225;\nmax.NaN.f32 %f1378, %f1366, %f4269;\nmax.NaN.f32 %f1381, %f1369, %f4160;\n"
    "max.NaN.f32 %f1384, %f1372, %f4192;\nmax.NaN.f32 %f1387, %f1375, %f4224;\nmax.NaN.f32 %f1390, %f1378, %f4270;\nmax.NaN.f32 %f1393, %f1381, %f4159;\nmax.NaN.f32 %f1396, %f1384, %f4191;\n"
    "max.NaN.f32 %f1399, %f1387, %f4223;\nmax.NaN.f32 %f1402, %f1390, %f4271;\nmax.NaN.f32 %f1405, %f1393, %f4239;\nmax.NaN.f32 %f1408, %f1396, %f4190;\nmax.NaN.f32 %f1411, %f1399, %f4222;\n"
    "max.NaN.f32 %f1414, %f1402, %f4272;\nmax.NaN.f32 %f1417, %f1405, %f4240;\nmax.NaN.f32 %f1420, %f1408, %f4189;\nmax.NaN.f32 %f1423, %f1411, %f4221;\nmax.NaN.f32 %f1426, %f1414, %f4273;\n"
    "max.NaN.f32 %f1429, %f1417, %f4241;\nmax.NaN.f32 %f1432, %f1420, %f4188;\nmax.NaN.f32 %f1435, %f1423, %f4220;\nmax.NaN.f32 %f1438, %f1426, %f4274;\nmax.NaN.f32 %f1441, %f1429, %f4242;\n"
    "max.NaN.f32 %f1444, %f1432, %f4187;\nmax.NaN.f32 %f1447, %f1435, %f4219;\nmax.NaN.f32 %f1450, %f1438, %f4275;\nmax.NaN.f32 %f1453, %f1441, %f4243;\nmax.NaN.f32 %f1456, %f1444, %f4186;\n"
    "max.NaN.f32 %f1459, %f1447, %f4218;\nmax.NaN.f32 %f1462, %f1450, %f4276;\nmax.NaN.f32 %f1465, %f1453, %f4244;\nmax.NaN.f32 %f1468, %f1456, %f4185;\nmax.NaN.f32 %f1471, %f1459, %f4217;\n"
    "max.NaN.f32 %f1474, %f1462, %f4277;\nmax.NaN.f32 %f1477, %f1465, %f4245;\nmax.NaN.f32 %f1480, %f1468, %f4184;\nmax.NaN.f32 %f1483, %f1471, %f4216;\nmax.NaN.f32 %f1486, %f1474, %f4278;\n"
    "max.NaN.f32 %f1489, %f1477, %f4246;\nmax.NaN.f32 %f1492, %f1480, %f4183;\nmax.NaN.f32 %f1495, %f1483, %f4215;\nmax.NaN.f32 %f1498, %f1486, %f4279;\nmax.NaN.f32 %f1501, %f1489, %f4247;\n"
    "max.NaN.f32 %f1504, %f1492, %f4182;\nmax.NaN.f32 %f1507, %f1495, %f4214;\nmax.NaN.f32 %f1510, %f1498, %f4280;\nmax.NaN.f32 %f1513, %f1501, %f4248;\nmax.NaN.f32 %f1516, %f1504, %f4181;\n"
    "max.NaN.f32 %f1519, %f1507, %f4213;\nmax.NaN.f32 %f1522, %f1510, %f4281;\nmax.NaN.f32 %f1525, %f1513, %f4249;\nmax.NaN.f32 %f1528, %f1516, %f4180;\nmax.NaN.f32 %f1531, %f1519, %f4212;\n"
    "max.NaN.f32 %f1534, %f1522, %f4282;\nmax.NaN.f32 %f1537, %f1525, %f4250;\nmax.NaN.f32 %f1540, %f1528, %f4179;\nmax.NaN.f32 %f1543, %f1531, %f4211;\nmax.NaN.f32 %f1546, %f1534, %f4283;\n"
    "max.NaN.f32 %f1549, %f1537, %f4251;\nmax.NaN.f32 %f1552, %f1540, %f4178;\nmax.NaN.f32 %f1555, %f1543, %f4210;\nmax.NaN.f32 %f1558, %f1546, %f4284;\nmax.NaN.f32 %f1561, %f1549, %f4252;\n"
    "max.NaN.f32 %f1564, %f1552, %f4177;\nmax.NaN.f32 %f1567, %f1555, %f4209;\nmax.NaN.f32 %f1570, %f1558, %f4285;\nmax.NaN.f32 %f1573, %f1561, %f4253;\nmax.NaN.f32 %f1576, %f1564, %f4176;\n"
    "max.NaN.f32 %f1579, %f1567, %f4208;\nmax.NaN.f32 %f4287, %f1570, %f4286;\nmax.NaN.f32 %f4288, %f1573, %f4254;\nmax.NaN.f32 %f4289, %f1576, %f4175;\nmax.NaN.f32 %f4290, %f1579, %f4207;\n$L__BB0_126:\n"
    "max.NaN.f32 %f1594, %f4287, %f4288;\nmax.NaN.f32 %f1597, %f4289, %f4290;\nmax.NaN.f32 %f1600, %f1594, %f1597;\nsetp.eq.ftz.f32 %p169, %f4, %f2;\nmov.f32 %f4292, 0f3F800000;\nmov.f32 %f4291, %f1600;\n"
    "@%p169 bra $L__BB0_132;\nsetp.eq.ftz.f32 %p170, %f1600, %f4;\nmov.f32 %f4291, %f4;\n@%p170 bra $L__BB0_132;\n{\n.reg .pred p;\ntestp.finite.f32 p, %f1600;\nselp.s32 %r544, 1, 0, p;\n}\nsetp.eq.s32 %p172, %r544, 0;\n"
    "mov.pred %p319, -1;\n@%p172 bra $L__BB0_130;\n{\n.reg .pred p;\ntestp.finite.f32 p, %f4;\nselp.s32 %r545, 1, 0, p;\n}\nsetp.eq.s32 %p319, %r545, 0;\n$L__BB0_130:\nsub.ftz.f32 %f1608, %f1600, %f4;\n"
    "mul.ftz.f32 %f1609, %f1, %f1608;\nsetp.le.ftz.f32 %p173, %f1609, 0f41400000;\nnot.pred %p174, %p319;\nand.pred %p175, %p174, %p173;\nmov.f32 %f4291, %f4;\n@%p175 bra $L__BB0_132;\nmul.ftz.f32 %f1613, %f1, %f4;\n"
    "mul.ftz.f32 %f1614, %f1, %f1600;\nsub.ftz.f32 %f1612, %f1613, %f1614;\nex2.approx.ftz.f32 %f4292, %f1612;\nmov.f32 %f4291, %f1600;\n$L__BB0_132:\nsetp.eq.ftz.f32 %p176, %f4291, %f2;\nneg.ftz.f32 %f2895, %f4291;\n"
    "mul.ftz.f32 %f2896, %f1, %f2895;\nselp.f32 %f2870, 0f00000000, %f2896, %p176;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4255, %f4256}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1615, %f1616}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4257, %f4258}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f1623, %f1624}, vd;\n}\nex2.approx.ftz.f32 %f1631, %f1615;\nex2.approx.ftz.f32 %f1633, %f1616;\nex2.approx.ftz.f32 %f1635, %f1623;\nex2.approx.ftz.f32 %f1637, %f1624;\nmov.f32 %f1642, 0f00000000;\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f1642, %f1642}; mov.b64 vb, {%f1631, %f1633};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1639, %f1640}, vd;\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f1639, %f1640}; mov.b64 vb, {%f1635, %f1637};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1645, %f1646}, vd;\n}\ncvt.rn.bf16x2.f32 %r546, %f1633, %f1631;\ncvt.rn.bf16x2.f32 %r547, %f1637, %f1635;\n{\n"
    ".reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4259, %f4260}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1655, %f1656}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4261, %f4262}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1663, %f1664}, vd;\n}\nex2.approx.ftz.f32 %f1671, %f1655;\n"
    "ex2.approx.ftz.f32 %f1673, %f1656;\nex2.approx.ftz.f32 %f1675, %f1663;\nex2.approx.ftz.f32 %f1677, %f1664;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1645, %f1646}; mov.b64 vb, {%f1671, %f1673};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1679, %f1680}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1679, %f1680}; mov.b64 vb, {%f1675, %f1677};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1685, %f1686}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r548, %f1673, %f1671;\ncvt.rn.bf16x2.f32 %r549, %f1677, %f1675;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4263, %f4264}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1695, %f1696}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4265, %f4266}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f1703, %f1704}, vd;\n}\nex2.approx.ftz.f32 %f1711, %f1695;\nex2.approx.ftz.f32 %f1713, %f1696;\nex2.approx.ftz.f32 %f1715, %f1703;\nex2.approx.ftz.f32 %f1717, %f1704;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f1685, %f1686}; mov.b64 vb, {%f1711, %f1713};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1719, %f1720}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1719, %f1720}; mov.b64 vb, {%f1715, %f1717};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1725, %f1726}, vd;\n}\ncvt.rn.bf16x2.f32 %r550, %f1713, %f1711;\ncvt.rn.bf16x2.f32 %r551, %f1717, %f1715;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4267, %f4268}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1735, %f1736}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4269, %f4270}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1743, %f1744}, vd;\n}\nex2.approx.ftz.f32 %f1751, %f1735;\n"
    "ex2.approx.ftz.f32 %f1753, %f1736;\nex2.approx.ftz.f32 %f1755, %f1743;\nex2.approx.ftz.f32 %f1757, %f1744;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1725, %f1726}; mov.b64 vb, {%f1751, %f1753};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1759, %f1760}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1759, %f1760}; mov.b64 vb, {%f1755, %f1757};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1765, %f1766}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r552, %f1753, %f1751;\ncvt.rn.bf16x2.f32 %r553, %f1757, %f1755;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4271, %f4272}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1775, %f1776}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4273, %f4274}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f1783, %f1784}, vd;\n}\nex2.approx.ftz.f32 %f1791, %f1775;\nex2.approx.ftz.f32 %f1793, %f1776;\nex2.approx.ftz.f32 %f1795, %f1783;\nex2.approx.ftz.f32 %f1797, %f1784;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f1765, %f1766}; mov.b64 vb, {%f1791, %f1793};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1799, %f1800}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1799, %f1800}; mov.b64 vb, {%f1795, %f1797};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1805, %f1806}, vd;\n}\ncvt.rn.bf16x2.f32 %r554, %f1793, %f1791;\ncvt.rn.bf16x2.f32 %r555, %f1797, %f1795;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4275, %f4276}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1815, %f1816}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4277, %f4278}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1823, %f1824}, vd;\n}\nex2.approx.ftz.f32 %f1831, %f1815;\n"
    "ex2.approx.ftz.f32 %f1833, %f1816;\nex2.approx.ftz.f32 %f1835, %f1823;\nex2.approx.ftz.f32 %f1837, %f1824;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1805, %f1806}; mov.b64 vb, {%f1831, %f1833};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1839, %f1840}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1839, %f1840}; mov.b64 vb, {%f1835, %f1837};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1845, %f1846}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r556, %f1833, %f1831;\ncvt.rn.bf16x2.f32 %r557, %f1837, %f1835;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4279, %f4280}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1855, %f1856}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4281, %f4282}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f1863, %f1864}, vd;\n}\nex2.approx.ftz.f32 %f1871, %f1855;\nex2.approx.ftz.f32 %f1873, %f1856;\nex2.approx.ftz.f32 %f1875, %f1863;\nex2.approx.ftz.f32 %f1877, %f1864;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f1845, %f1846}; mov.b64 vb, {%f1871, %f1873};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1879, %f1880}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1879, %f1880}; mov.b64 vb, {%f1875, %f1877};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1885, %f1886}, vd;\n}\ncvt.rn.bf16x2.f32 %r558, %f1873, %f1871;\ncvt.rn.bf16x2.f32 %r559, %f1877, %f1875;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4283, %f4284}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1895, %f1896}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4285, %f4286}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1903, %f1904}, vd;\n}\nex2.approx.ftz.f32 %f1911, %f1895;\n"
    "ex2.approx.ftz.f32 %f1913, %f1896;\nex2.approx.ftz.f32 %f1915, %f1903;\nex2.approx.ftz.f32 %f1917, %f1904;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1885, %f1886}; mov.b64 vb, {%f1911, %f1913};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1919, %f1920}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1919, %f1920}; mov.b64 vb, {%f1915, %f1917};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1925, %f1926}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r560, %f1913, %f1911;\ncvt.rn.bf16x2.f32 %r561, %f1917, %f1915;\n"
    "tcgen05.st.sync.aligned.32x32b.x16.b32 [%r234], {%r546,%r547,%r548,%r549,%r550,%r551,%r552,%r553,%r554,%r555,%r556,%r557,%r558,%r559,%r560,%r561};\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4174, %f4173}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1935, %f1936}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4172, %f4171}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1943, %f1944}, vd;\n}\nex2.approx.ftz.f32 %f1951, %f1935;\n"
    "ex2.approx.ftz.f32 %f1953, %f1936;\nex2.approx.ftz.f32 %f1955, %f1943;\nex2.approx.ftz.f32 %f1957, %f1944;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1925, %f1926}; mov.b64 vb, {%f1951, %f1953};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1959, %f1960}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1959, %f1960}; mov.b64 vb, {%f1955, %f1957};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1965, %f1966}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r579, %f1953, %f1951;\ncvt.rn.bf16x2.f32 %r580, %f1957, %f1955;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4170, %f4169}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1975, %f1976}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4168, %f4167}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f1983, %f1984}, vd;\n}\nex2.approx.ftz.f32 %f1991, %f1975;\nex2.approx.ftz.f32 %f1993, %f1976;\nex2.approx.ftz.f32 %f1995, %f1983;\nex2.approx.ftz.f32 %f1997, %f1984;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f1965, %f1966}; mov.b64 vb, {%f1991, %f1993};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1999, %f2000}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1999, %f2000}; mov.b64 vb, {%f1995, %f1997};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2005, %f2006}, vd;\n}\ncvt.rn.bf16x2.f32 %r581, %f1993, %f1991;\ncvt.rn.bf16x2.f32 %r582, %f1997, %f1995;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4166, %f4165}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2015, %f2016}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4164, %f4163}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2023, %f2024}, vd;\n}\nex2.approx.ftz.f32 %f2031, %f2015;\n"
    "ex2.approx.ftz.f32 %f2033, %f2016;\nex2.approx.ftz.f32 %f2035, %f2023;\nex2.approx.ftz.f32 %f2037, %f2024;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2005, %f2006}; mov.b64 vb, {%f2031, %f2033};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2039, %f2040}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2039, %f2040}; mov.b64 vb, {%f2035, %f2037};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2045, %f2046}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r583, %f2033, %f2031;\ncvt.rn.bf16x2.f32 %r584, %f2037, %f2035;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4162, %f4161}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2055, %f2056}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4160, %f4159}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2063, %f2064}, vd;\n}\nex2.approx.ftz.f32 %f2071, %f2055;\nex2.approx.ftz.f32 %f2073, %f2056;\nex2.approx.ftz.f32 %f2075, %f2063;\nex2.approx.ftz.f32 %f2077, %f2064;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2045, %f2046}; mov.b64 vb, {%f2071, %f2073};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2079, %f2080}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2079, %f2080}; mov.b64 vb, {%f2075, %f2077};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2085, %f2086}, vd;\n}\ncvt.rn.bf16x2.f32 %r585, %f2073, %f2071;\ncvt.rn.bf16x2.f32 %r586, %f2077, %f2075;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4239, %f4240}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2095, %f2096}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4241, %f4242}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2103, %f2104}, vd;\n}\nex2.approx.ftz.f32 %f2111, %f2095;\n"
    "ex2.approx.ftz.f32 %f2113, %f2096;\nex2.approx.ftz.f32 %f2115, %f2103;\nex2.approx.ftz.f32 %f2117, %f2104;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2085, %f2086}; mov.b64 vb, {%f2111, %f2113};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2119, %f2120}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2119, %f2120}; mov.b64 vb, {%f2115, %f2117};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2125, %f2126}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r587, %f2113, %f2111;\ncvt.rn.bf16x2.f32 %r588, %f2117, %f2115;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4243, %f4244}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2135, %f2136}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4245, %f4246}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2143, %f2144}, vd;\n}\nex2.approx.ftz.f32 %f2151, %f2135;\nex2.approx.ftz.f32 %f2153, %f2136;\nex2.approx.ftz.f32 %f2155, %f2143;\nex2.approx.ftz.f32 %f2157, %f2144;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2125, %f2126}; mov.b64 vb, {%f2151, %f2153};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2159, %f2160}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2159, %f2160}; mov.b64 vb, {%f2155, %f2157};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2165, %f2166}, vd;\n}\ncvt.rn.bf16x2.f32 %r589, %f2153, %f2151;\ncvt.rn.bf16x2.f32 %r590, %f2157, %f2155;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4247, %f4248}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2175, %f2176}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4249, %f4250}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2183, %f2184}, vd;\n}\nex2.approx.ftz.f32 %f2191, %f2175;\n"
    "ex2.approx.ftz.f32 %f2193, %f2176;\nex2.approx.ftz.f32 %f2195, %f2183;\nex2.approx.ftz.f32 %f2197, %f2184;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2165, %f2166}; mov.b64 vb, {%f2191, %f2193};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2199, %f2200}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2199, %f2200}; mov.b64 vb, {%f2195, %f2197};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2205, %f2206}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r591, %f2193, %f2191;\ncvt.rn.bf16x2.f32 %r592, %f2197, %f2195;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4251, %f4252}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2215, %f2216}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4253, %f4254}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2223, %f2224}, vd;\n}\nex2.approx.ftz.f32 %f2231, %f2215;\nex2.approx.ftz.f32 %f2233, %f2216;\nex2.approx.ftz.f32 %f2235, %f2223;\nex2.approx.ftz.f32 %f2237, %f2224;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2205, %f2206}; mov.b64 vb, {%f2231, %f2233};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2239, %f2240}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2239, %f2240}; mov.b64 vb, {%f2235, %f2237};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2245, %f2246}, vd;\n}\ncvt.rn.bf16x2.f32 %r593, %f2233, %f2231;\ncvt.rn.bf16x2.f32 %r594, %f2237, %f2235;\nadd.s32 %r595, %r234, 16;\n"
    "tcgen05.st.sync.aligned.32x32b.x16.b32 [%r595], {%r579,%r580,%r581,%r582,%r583,%r584,%r585,%r586,%r587,%r588,%r589,%r590,%r591,%r592,%r593,%r594};\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4206, %f4205}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2255, %f2256}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4204, %f4203}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2263, %f2264}, vd;\n}\nex2.approx.ftz.f32 %f2271, %f2255;\n"
    "ex2.approx.ftz.f32 %f2273, %f2256;\nex2.approx.ftz.f32 %f2275, %f2263;\nex2.approx.ftz.f32 %f2277, %f2264;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2245, %f2246}; mov.b64 vb, {%f2271, %f2273};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2279, %f2280}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2279, %f2280}; mov.b64 vb, {%f2275, %f2277};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2285, %f2286}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r612, %f2273, %f2271;\ncvt.rn.bf16x2.f32 %r613, %f2277, %f2275;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4202, %f4201}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2295, %f2296}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4200, %f4199}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2303, %f2304}, vd;\n}\nex2.approx.ftz.f32 %f2311, %f2295;\nex2.approx.ftz.f32 %f2313, %f2296;\nex2.approx.ftz.f32 %f2315, %f2303;\nex2.approx.ftz.f32 %f2317, %f2304;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2285, %f2286}; mov.b64 vb, {%f2311, %f2313};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2319, %f2320}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2319, %f2320}; mov.b64 vb, {%f2315, %f2317};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2325, %f2326}, vd;\n}\ncvt.rn.bf16x2.f32 %r614, %f2313, %f2311;\ncvt.rn.bf16x2.f32 %r615, %f2317, %f2315;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4198, %f4197}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2335, %f2336}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4196, %f4195}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2343, %f2344}, vd;\n}\nex2.approx.ftz.f32 %f2351, %f2335;\n"
    "ex2.approx.ftz.f32 %f2353, %f2336;\nex2.approx.ftz.f32 %f2355, %f2343;\nex2.approx.ftz.f32 %f2357, %f2344;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2325, %f2326}; mov.b64 vb, {%f2351, %f2353};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2359, %f2360}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2359, %f2360}; mov.b64 vb, {%f2355, %f2357};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2365, %f2366}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r616, %f2353, %f2351;\ncvt.rn.bf16x2.f32 %r617, %f2357, %f2355;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4194, %f4193}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2375, %f2376}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4192, %f4191}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2383, %f2384}, vd;\n}\nex2.approx.ftz.f32 %f2391, %f2375;\nex2.approx.ftz.f32 %f2393, %f2376;\nex2.approx.ftz.f32 %f2395, %f2383;\nex2.approx.ftz.f32 %f2397, %f2384;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2365, %f2366}; mov.b64 vb, {%f2391, %f2393};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2399, %f2400}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2399, %f2400}; mov.b64 vb, {%f2395, %f2397};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2405, %f2406}, vd;\n}\ncvt.rn.bf16x2.f32 %r618, %f2393, %f2391;\ncvt.rn.bf16x2.f32 %r619, %f2397, %f2395;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4190, %f4189}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2415, %f2416}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4188, %f4187}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2423, %f2424}, vd;\n}\nex2.approx.ftz.f32 %f2431, %f2415;\n"
    "ex2.approx.ftz.f32 %f2433, %f2416;\nex2.approx.ftz.f32 %f2435, %f2423;\nex2.approx.ftz.f32 %f2437, %f2424;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2405, %f2406}; mov.b64 vb, {%f2431, %f2433};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2439, %f2440}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2439, %f2440}; mov.b64 vb, {%f2435, %f2437};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2445, %f2446}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r620, %f2433, %f2431;\ncvt.rn.bf16x2.f32 %r621, %f2437, %f2435;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4186, %f4185}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2455, %f2456}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4184, %f4183}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2463, %f2464}, vd;\n}\nex2.approx.ftz.f32 %f2471, %f2455;\nex2.approx.ftz.f32 %f2473, %f2456;\nex2.approx.ftz.f32 %f2475, %f2463;\nex2.approx.ftz.f32 %f2477, %f2464;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2445, %f2446}; mov.b64 vb, {%f2471, %f2473};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2479, %f2480}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2479, %f2480}; mov.b64 vb, {%f2475, %f2477};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2485, %f2486}, vd;\n}\ncvt.rn.bf16x2.f32 %r622, %f2473, %f2471;\ncvt.rn.bf16x2.f32 %r623, %f2477, %f2475;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4182, %f4181}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2495, %f2496}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4180, %f4179}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2503, %f2504}, vd;\n}\nex2.approx.ftz.f32 %f2511, %f2495;\n"
    "ex2.approx.ftz.f32 %f2513, %f2496;\nex2.approx.ftz.f32 %f2515, %f2503;\nex2.approx.ftz.f32 %f2517, %f2504;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2485, %f2486}; mov.b64 vb, {%f2511, %f2513};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2519, %f2520}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2519, %f2520}; mov.b64 vb, {%f2515, %f2517};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2525, %f2526}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r624, %f2513, %f2511;\ncvt.rn.bf16x2.f32 %r625, %f2517, %f2515;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4178, %f4177}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2535, %f2536}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4176, %f4175}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2543, %f2544}, vd;\n}\nex2.approx.ftz.f32 %f2551, %f2535;\nex2.approx.ftz.f32 %f2553, %f2536;\nex2.approx.ftz.f32 %f2555, %f2543;\nex2.approx.ftz.f32 %f2557, %f2544;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2525, %f2526}; mov.b64 vb, {%f2551, %f2553};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2559, %f2560}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2559, %f2560}; mov.b64 vb, {%f2555, %f2557};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2565, %f2566}, vd;\n}\ncvt.rn.bf16x2.f32 %r626, %f2553, %f2551;\ncvt.rn.bf16x2.f32 %r627, %f2557, %f2555;\nadd.s32 %r628, %r234, 32;\n"
    "tcgen05.st.sync.aligned.32x32b.x16.b32 [%r628], {%r612,%r613,%r614,%r615,%r616,%r617,%r618,%r619,%r620,%r621,%r622,%r623,%r624,%r625,%r626,%r627};\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4238, %f4237}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2575, %f2576}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4236, %f4235}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2583, %f2584}, vd;\n}\nex2.approx.ftz.f32 %f2591, %f2575;\n"
    "ex2.approx.ftz.f32 %f2593, %f2576;\nex2.approx.ftz.f32 %f2595, %f2583;\nex2.approx.ftz.f32 %f2597, %f2584;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2565, %f2566}; mov.b64 vb, {%f2591, %f2593};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2599, %f2600}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2599, %f2600}; mov.b64 vb, {%f2595, %f2597};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2605, %f2606}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r645, %f2593, %f2591;\ncvt.rn.bf16x2.f32 %r646, %f2597, %f2595;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4234, %f4233}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2615, %f2616}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4232, %f4231}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2623, %f2624}, vd;\n}\nex2.approx.ftz.f32 %f2631, %f2615;\nex2.approx.ftz.f32 %f2633, %f2616;\nex2.approx.ftz.f32 %f2635, %f2623;\nex2.approx.ftz.f32 %f2637, %f2624;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2605, %f2606}; mov.b64 vb, {%f2631, %f2633};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2639, %f2640}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2639, %f2640}; mov.b64 vb, {%f2635, %f2637};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2645, %f2646}, vd;\n}\ncvt.rn.bf16x2.f32 %r647, %f2633, %f2631;\ncvt.rn.bf16x2.f32 %r648, %f2637, %f2635;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4230, %f4229}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2655, %f2656}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4228, %f4227}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2663, %f2664}, vd;\n}\nex2.approx.ftz.f32 %f2671, %f2655;\n"
    "ex2.approx.ftz.f32 %f2673, %f2656;\nex2.approx.ftz.f32 %f2675, %f2663;\nex2.approx.ftz.f32 %f2677, %f2664;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2645, %f2646}; mov.b64 vb, {%f2671, %f2673};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2679, %f2680}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2679, %f2680}; mov.b64 vb, {%f2675, %f2677};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2685, %f2686}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r649, %f2673, %f2671;\ncvt.rn.bf16x2.f32 %r650, %f2677, %f2675;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4226, %f4225}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2695, %f2696}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4224, %f4223}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2703, %f2704}, vd;\n}\nex2.approx.ftz.f32 %f2711, %f2695;\nex2.approx.ftz.f32 %f2713, %f2696;\nex2.approx.ftz.f32 %f2715, %f2703;\nex2.approx.ftz.f32 %f2717, %f2704;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2685, %f2686}; mov.b64 vb, {%f2711, %f2713};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2719, %f2720}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2719, %f2720}; mov.b64 vb, {%f2715, %f2717};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2725, %f2726}, vd;\n}\ncvt.rn.bf16x2.f32 %r651, %f2713, %f2711;\ncvt.rn.bf16x2.f32 %r652, %f2717, %f2715;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4222, %f4221}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2735, %f2736}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4220, %f4219}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2743, %f2744}, vd;\n}\nex2.approx.ftz.f32 %f2751, %f2735;\n"
    "ex2.approx.ftz.f32 %f2753, %f2736;\nex2.approx.ftz.f32 %f2755, %f2743;\nex2.approx.ftz.f32 %f2757, %f2744;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2725, %f2726}; mov.b64 vb, {%f2751, %f2753};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2759, %f2760}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2759, %f2760}; mov.b64 vb, {%f2755, %f2757};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2765, %f2766}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r653, %f2753, %f2751;\ncvt.rn.bf16x2.f32 %r654, %f2757, %f2755;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4218, %f4217}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2775, %f2776}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4216, %f4215}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2783, %f2784}, vd;\n}\nex2.approx.ftz.f32 %f2791, %f2775;\nex2.approx.ftz.f32 %f2793, %f2776;\nex2.approx.ftz.f32 %f2795, %f2783;\nex2.approx.ftz.f32 %f2797, %f2784;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2765, %f2766}; mov.b64 vb, {%f2791, %f2793};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2799, %f2800}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2799, %f2800}; mov.b64 vb, {%f2795, %f2797};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2805, %f2806}, vd;\n}\ncvt.rn.bf16x2.f32 %r655, %f2793, %f2791;\ncvt.rn.bf16x2.f32 %r656, %f2797, %f2795;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4214, %f4213}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2815, %f2816}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4212, %f4211}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2823, %f2824}, vd;\n}\nex2.approx.ftz.f32 %f2831, %f2815;\n"
    "ex2.approx.ftz.f32 %f2833, %f2816;\nex2.approx.ftz.f32 %f2835, %f2823;\nex2.approx.ftz.f32 %f2837, %f2824;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2805, %f2806}; mov.b64 vb, {%f2831, %f2833};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2839, %f2840}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2839, %f2840}; mov.b64 vb, {%f2835, %f2837};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2845, %f2846}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r657, %f2833, %f2831;\ncvt.rn.bf16x2.f32 %r658, %f2837, %f2835;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4210, %f4209}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2855, %f2856}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4208, %f4207}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2863, %f2864}, vd;\n}\nex2.approx.ftz.f32 %f2871, %f2855;\nex2.approx.ftz.f32 %f2873, %f2856;\nex2.approx.ftz.f32 %f2875, %f2863;\nex2.approx.ftz.f32 %f2877, %f2864;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2845, %f2846}; mov.b64 vb, {%f2871, %f2873};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2879, %f2880}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2879, %f2880}; mov.b64 vb, {%f2875, %f2877};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2885, %f2886}, vd;\n}\ncvt.rn.bf16x2.f32 %r659, %f2873, %f2871;\ncvt.rn.bf16x2.f32 %r660, %f2877, %f2875;\nadd.s32 %r661, %r234, 48;\n"
    "tcgen05.st.sync.aligned.32x32b.x16.b32 [%r661], {%r645,%r646,%r647,%r648,%r649,%r650,%r651,%r652,%r653,%r654,%r655,%r656,%r657,%r658,%r659,%r660};\ntcgen05.wait::st.sync.aligned;\nadd.ftz.f32 %f2897, %f2886, %f2885;\n"
    "fma.rn.ftz.f32 %f4294, %f4294, %f4292, %f2897;\nsetp.eq.s32 %p177, %r1410, 0;\n@%p177 bra $L__BB0_135;\nsetp.neu.ftz.f32 %p178, %f4292, 0f3F800000;\nselp.u32 %r680, 1, 0, %p178;\nmov.b32 %r679, -1;\n{\n.reg .pred p, q;\n"
    "setp.ne.s32 p, %r680, 0;\nvote.sync.any.pred q, p, %r679;\nselp.s32 %r678, 1, 0, q;\n}\nsetp.eq.s32 %p179, %r678, 0;\n@%p179 bra $L__BB0_135;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f2898,%f2899,%f2900,%f2901,%f2902,%f2903,%f2904,%f2905,%f2906,%f2907,%f2908,%f2909,%f2910,%f2911,%f2912,%f2913,%f2914,%f2915,%f2916,%f2917,%f2918,%f2919,%f2920,%f2921,%f2922,%f2923,%f2924,%f2925,%f2926,%f2927,%f2928,%f2929}, [%r233];\n"
    "tcgen05.wait::ld.sync.aligned;\nmov.f32 %f3633, 0f00000000;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2898, %f2899}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2930, %f2931}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2900, %f2901}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2938, %f2939}, vd;\n}\n"
    "{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2902, %f2903}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2946, %f2947}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2904, %f2905}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2954, %f2955}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2906, %f2907}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2962, %f2963}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2908, %f2909}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2970, %f2971}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2910, %f2911}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2978, %f2979}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2912, %f2913}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2986, %f2987}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2914, %f2915}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2994, %f2995}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2916, %f2917}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3002, %f3003}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2918, %f2919}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3010, %f3011}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2920, %f2921}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3018, %f3019}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2922, %f2923}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3026, %f3027}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2924, %f2925}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3034, %f3035}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2926, %f2927}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3042, %f3043}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2928, %f2929}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3050, %f3051}, vd;\n}\n"
    "tcgen05.st.sync.aligned.32x32b.x32.b32 [%r233], {%f2930,%f2931,%f2938,%f2939,%f2946,%f2947,%f2954,%f2955,%f2962,%f2963,%f2970,%f2971,%f2978,%f2979,%f2986,%f2987,%f2994,%f2995,%f3002,%f3003,%f3010,%f3011,%f3018,%f3019,%f3026,%f3027,%f3034,%f3035,%f3042,%f3043,%f3050,%f3051};\n"
    "tcgen05.wait::st.sync.aligned;\nadd.s32 %r684, %r233, 32;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f3090,%f3091,%f3092,%f3093,%f3094,%f3095,%f3096,%f3097,%f3098,%f3099,%f3100,%f3101,%f3102,%f3103,%f3104,%f3105,%f3106,%f3107,%f3108,%f3109,%f3110,%f3111,%f3112,%f3113,%f3114,%f3115,%f3116,%f3117,%f3118,%f3119,%f3120,%f3121}, [%r684];\n"
    "tcgen05.wait::ld.sync.aligned;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3090, %f3091}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3122, %f3123}, vd;\n}\n{\n"
    ".reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3092, %f3093}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3130, %f3131}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3094, %f3095}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3138, %f3139}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3096, %f3097}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3146, %f3147}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3098, %f3099}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3154, %f3155}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3100, %f3101}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3162, %f3163}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3102, %f3103}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3170, %f3171}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3104, %f3105}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3178, %f3179}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3106, %f3107}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3186, %f3187}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3108, %f3109}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3194, %f3195}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3110, %f3111}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3202, %f3203}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3112, %f3113}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3210, %f3211}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3114, %f3115}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3218, %f3219}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3116, %f3117}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3226, %f3227}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3118, %f3119}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3234, %f3235}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3120, %f3121}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3242, %f3243}, vd;\n}\n"
    "tcgen05.st.sync.aligned.32x32b.x32.b32 [%r684], {%f3122,%f3123,%f3130,%f3131,%f3138,%f3139,%f3146,%f3147,%f3154,%f3155,%f3162,%f3163,%f3170,%f3171,%f3178,%f3179,%f3186,%f3187,%f3194,%f3195,%f3202,%f3203,%f3210,%f3211,%f3218,%f3219,%f3226,%f3227,%f3234,%f3235,%f3242,%f3243};\n"
    "tcgen05.wait::st.sync.aligned;\nadd.s32 %r686, %r233, 64;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f3282,%f3283,%f3284,%f3285,%f3286,%f3287,%f3288,%f3289,%f3290,%f3291,%f3292,%f3293,%f3294,%f3295,%f3296,%f3297,%f3298,%f3299,%f3300,%f3301,%f3302,%f3303,%f3304,%f3305,%f3306,%f3307,%f3308,%f3309,%f3310,%f3311,%f3312,%f3313}, [%r686];\n"
    "tcgen05.wait::ld.sync.aligned;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3282, %f3283}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3314, %f3315}, vd;\n}\n{\n"
    ".reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3284, %f3285}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3322, %f3323}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3286, %f3287}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3330, %f3331}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3288, %f3289}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3338, %f3339}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3290, %f3291}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3346, %f3347}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3292, %f3293}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3354, %f3355}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3294, %f3295}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3362, %f3363}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3296, %f3297}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3370, %f3371}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3298, %f3299}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3378, %f3379}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3300, %f3301}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3386, %f3387}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3302, %f3303}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3394, %f3395}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3304, %f3305}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3402, %f3403}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3306, %f3307}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3410, %f3411}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3308, %f3309}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3418, %f3419}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3310, %f3311}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3426, %f3427}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3312, %f3313}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3434, %f3435}, vd;\n}\n"
    "tcgen05.st.sync.aligned.32x32b.x32.b32 [%r686], {%f3314,%f3315,%f3322,%f3323,%f3330,%f3331,%f3338,%f3339,%f3346,%f3347,%f3354,%f3355,%f3362,%f3363,%f3370,%f3371,%f3378,%f3379,%f3386,%f3387,%f3394,%f3395,%f3402,%f3403,%f3410,%f3411,%f3418,%f3419,%f3426,%f3427,%f3434,%f3435};\n"
    "tcgen05.wait::st.sync.aligned;\nadd.s32 %r688, %r233, 96;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f3474,%f3475,%f3476,%f3477,%f3478,%f3479,%f3480,%f3481,%f3482,%f3483,%f3484,%f3485,%f3486,%f3487,%f3488,%f3489,%f3490,%f3491,%f3492,%f3493,%f3494,%f3495,%f3496,%f3497,%f3498,%f3499,%f3500,%f3501,%f3502,%f3503,%f3504,%f3505}, [%r688];\n"
    "tcgen05.wait::ld.sync.aligned;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3474, %f3475}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3506, %f3507}, vd;\n}\n{\n"
    ".reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3476, %f3477}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3514, %f3515}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3478, %f3479}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3522, %f3523}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3480, %f3481}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3530, %f3531}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3482, %f3483}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3538, %f3539}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3484, %f3485}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3546, %f3547}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3486, %f3487}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3554, %f3555}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3488, %f3489}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3562, %f3563}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3490, %f3491}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3570, %f3571}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3492, %f3493}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3578, %f3579}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3494, %f3495}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3586, %f3587}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3496, %f3497}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3594, %f3595}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3498, %f3499}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3602, %f3603}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3500, %f3501}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3610, %f3611}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3502, %f3503}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3618, %f3619}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3504, %f3505}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3626, %f3627}, vd;\n}\n"
    "tcgen05.st.sync.aligned.32x32b.x32.b32 [%r688], {%f3506,%f3507,%f3514,%f3515,%f3522,%f3523,%f3530,%f3531,%f3538,%f3539,%f3546,%f3547,%f3554,%f3555,%f3562,%f3563,%f3570,%f3571,%f3578,%f3579,%f3586,%f3587,%f3594,%f3595,%f3602,%f3603,%f3610,%f3611,%f3618,%f3619,%f3626,%f3627};\n"
    "tcgen05.wait::st.sync.aligned;\n$L__BB0_135:\ntcgen05.fence::before_thread_sync;\nmbarrier.arrive.shared::cluster.b64 _, [%r355];\nadd.s32 %r1410, %r1410, 1;\nadd.s32 %r1413, %r1410, %r1408;\n"
    "setp.ne.s32 %p180, %r1410, %r249;\n@%p180 bra $L__BB0_117;\n$L__BB0_136:\nmov.u32 %r1408, %r1413;\nsetp.lt.s32 %p181, %r249, 1;\n@%p181 bra $L__BB0_138;\nand.b32 %r691, %r1407, 1;\n{\n.reg .pred p;\nL_W_28:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r237], %r691, 10000000;\n@!p bra L_W_28;\n}\ntcgen05.fence::after_thread_sync;\nadd.s32 %r1407, %r1407, 1;\n$L__BB0_138:\nsetp.eq.ftz.f32 %p182, %f4294, 0f00000000;\n"
    "mov.f32 %f4295, 0f00000000;\n@%p182 bra $L__BB0_140;\nrcp.rn.f32 %f4295, %f4294;\n$L__BB0_140:\nld.param.u32 %r1335, [fa4_fwd_cg2_bf16_bhsd_d128_param_10];\nsetp.lt.s32 %p183, %r249, 1;\n"
    "mul.wide.s32 %rd47, %r247, %r1335;\ncvt.s64.s32 %rd48, %r248;\nadd.s64 %rd49, %rd47, %rd48;\ncvt.s64.s32 %rd51, %r251;\nmad.lo.s64 %rd28, %rd49, %rd50, %rd51;\nshl.b64 %rd29, %rd28, 7;\nmov.f32 %f4296, 0f00000000;\n"
    "mov.f32 %f4297, %f4296;\nmov.f32 %f4298, %f4296;\nmov.f32 %f4299, %f4296;\nmov.f32 %f4300, %f4296;\nmov.f32 %f4301, %f4296;\nmov.f32 %f4302, %f4296;\nmov.f32 %f4303, %f4296;\nmov.f32 %f4304, %f4296;\n"
    "mov.f32 %f4305, %f4296;\nmov.f32 %f4306, %f4296;\nmov.f32 %f4307, %f4296;\nmov.f32 %f4308, %f4296;\nmov.f32 %f4309, %f4296;\nmov.f32 %f4310, %f4296;\nmov.f32 %f4311, %f4296;\nmov.f32 %f4312, %f4296;\n"
    "mov.f32 %f4313, %f4296;\nmov.f32 %f4314, %f4296;\nmov.f32 %f4315, %f4296;\nmov.f32 %f4316, %f4296;\nmov.f32 %f4317, %f4296;\nmov.f32 %f4318, %f4296;\nmov.f32 %f4319, %f4296;\nmov.f32 %f4320, %f4296;\n"
    "mov.f32 %f4321, %f4296;\nmov.f32 %f4322, %f4296;\nmov.f32 %f4323, %f4296;\nmov.f32 %f4324, %f4296;\nmov.f32 %f4325, %f4296;\nmov.f32 %f4326, %f4296;\nmov.f32 %f4327, %f4296;\n@%p183 bra $L__BB0_142;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4327,%f4326,%f4325,%f4324,%f4323,%f4322,%f4321,%f4320,%f4319,%f4318,%f4317,%f4316,%f4315,%f4314,%f4313,%f4312,%f4311,%f4310,%f4309,%f4308,%f4307,%f4306,%f4305,%f4304,%f4303,%f4302,%f4301,%f4300,%f4299,%f4298,%f4297,%f4296}, [%r233];\n"
    "tcgen05.wait::ld.sync.aligned;\n$L__BB0_142:\nld.param.u64 %rd196, [fa4_fwd_cg2_bf16_bhsd_d128_param_6];\ncvta.to.global.u64 %rd52, %rd196;\nshl.b64 %rd53, %rd29, 1;\nadd.s64 %rd30, %rd52, %rd53;\n"
    "setp.ge.s32 %p184, %r251, %r277;\nmov.f32 %f4362, 0f00000000;\nmov.f32 %f4363, %f4362;\n@%p184 bra $L__BB0_144;\nmul.ftz.f32 %f3715, %f4295, %f4327;\nmul.ftz.f32 %f3716, %f4295, %f4326;\n"
    "mul.ftz.f32 %f3717, %f4295, %f4325;\nmul.ftz.f32 %f3718, %f4295, %f4324;\nmul.ftz.f32 %f3719, %f4295, %f4323;\nmul.ftz.f32 %f3720, %f4295, %f4322;\nmul.ftz.f32 %f3721, %f4295, %f4321;\n"
    "mul.ftz.f32 %f3722, %f4295, %f4320;\nadd.ftz.f32 %f3707, %f3715, %f3717;\nadd.ftz.f32 %f3708, %f3716, %f3718;\nmov.f32 %f3706, 0f00000000;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f3706, %f3706}; mov.b64 vb, {%f3707, %f3708};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3703, %f3704}, vd;\n}\nadd.ftz.f32 %f3713, %f3719, %f3721;\nadd.ftz.f32 %f3714, %f3720, %f3722;\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f3703, %f3704}; mov.b64 vb, {%f3713, %f3714};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3709, %f3710}, vd;\n}\ncvt.rn.bf16x2.f32 %r693, %f3716, %f3715;\n"
    "cvt.rn.bf16x2.f32 %r694, %f3718, %f3717;\ncvt.rn.bf16x2.f32 %r695, %f3720, %f3719;\ncvt.rn.bf16x2.f32 %r696, %f3722, %f3721;\nst.global.v4.u32 [%rd30], {%r693, %r694, %r695, %r696};\nmul.ftz.f32 %f3735, %f4295, %f4319;\n"
    "mul.ftz.f32 %f3736, %f4295, %f4318;\nmul.ftz.f32 %f3737, %f4295, %f4317;\nmul.ftz.f32 %f3738, %f4295, %f4316;\nmul.ftz.f32 %f3739, %f4295, %f4315;\nmul.ftz.f32 %f3740, %f4295, %f4314;\n"
    "mul.ftz.f32 %f3741, %f4295, %f4313;\nmul.ftz.f32 %f3742, %f4295, %f4312;\nadd.ftz.f32 %f3727, %f3735, %f3737;\nadd.ftz.f32 %f3728, %f3736, %f3738;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f3709, %f3710}; mov.b64 vb, {%f3727, %f3728};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3723, %f3724}, vd;\n}\nadd.ftz.f32 %f3733, %f3739, %f3741;\nadd.ftz.f32 %f3734, %f3740, %f3742;\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f3723, %f3724}; mov.b64 vb, {%f3733, %f3734};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3729, %f3730}, vd;\n}\ncvt.rn.bf16x2.f32 %r697, %f3736, %f3735;\n"
    "cvt.rn.bf16x2.f32 %r698, %f3738, %f3737;\ncvt.rn.bf16x2.f32 %r699, %f3740, %f3739;\ncvt.rn.bf16x2.f32 %r700, %f3742, %f3741;\nst.global.v4.u32 [%rd30+16], {%r697, %r698, %r699, %r700};\n"
    "mul.ftz.f32 %f3755, %f4295, %f4311;\nmul.ftz.f32 %f3756, %f4295, %f4310;\nmul.ftz.f32 %f3757, %f4295, %f4309;\nmul.ftz.f32 %f3758, %f4295, %f4308;\nmul.ftz.f32 %f3759, %f4295, %f4307;\n"
    "mul.ftz.f32 %f3760, %f4295, %f4306;\nmul.ftz.f32 %f3761, %f4295, %f4305;\nmul.ftz.f32 %f3762, %f4295, %f4304;\nadd.ftz.f32 %f3747, %f3755, %f3757;\nadd.ftz.f32 %f3748, %f3756, %f3758;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f3729, %f3730}; mov.b64 vb, {%f3747, %f3748};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3743, %f3744}, vd;\n}\nadd.ftz.f32 %f3753, %f3759, %f3761;\nadd.ftz.f32 %f3754, %f3760, %f3762;\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f3743, %f3744}; mov.b64 vb, {%f3753, %f3754};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3749, %f3750}, vd;\n}\ncvt.rn.bf16x2.f32 %r701, %f3756, %f3755;\n"
    "cvt.rn.bf16x2.f32 %r702, %f3758, %f3757;\ncvt.rn.bf16x2.f32 %r703, %f3760, %f3759;\ncvt.rn.bf16x2.f32 %r704, %f3762, %f3761;\nst.global.v4.u32 [%rd30+32], {%r701, %r702, %r703, %r704};\n"
    "mul.ftz.f32 %f3775, %f4295, %f4303;\nmul.ftz.f32 %f3776, %f4295, %f4302;\nmul.ftz.f32 %f3777, %f4295, %f4301;\nmul.ftz.f32 %f3778, %f4295, %f4300;\nmul.ftz.f32 %f3779, %f4295, %f4299;\n"
    "mul.ftz.f32 %f3780, %f4295, %f4298;\nmul.ftz.f32 %f3781, %f4295, %f4297;\nmul.ftz.f32 %f3782, %f4295, %f4296;\nadd.ftz.f32 %f3767, %f3775, %f3777;\nadd.ftz.f32 %f3768, %f3776, %f3778;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f3749, %f3750}; mov.b64 vb, {%f3767, %f3768};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3763, %f3764}, vd;\n}\nadd.ftz.f32 %f3773, %f3779, %f3781;\nadd.ftz.f32 %f3774, %f3780, %f3782;\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f3763, %f3764}; mov.b64 vb, {%f3773, %f3774};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4363, %f4362}, vd;\n}\ncvt.rn.bf16x2.f32 %r705, %f3776, %f3775;\n"
    "cvt.rn.bf16x2.f32 %r706, %f3778, %f3777;\ncvt.rn.bf16x2.f32 %r707, %f3780, %f3779;\ncvt.rn.bf16x2.f32 %r708, %f3782, %f3781;\nst.global.v4.u32 [%rd30+48], {%r705, %r706, %r707, %r708};\n$L__BB0_144:\n"
    "setp.lt.s32 %p185, %r249, 1;\nmov.f32 %f4330, 0f00000000;\nmov.f32 %f4331, %f4330;\nmov.f32 %f4332, %f4330;\nmov.f32 %f4333, %f4330;\nmov.f32 %f4334, %f4330;\nmov.f32 %f4335, %f4330;\nmov.f32 %f4336, %f4330;\n"
    "mov.f32 %f4337, %f4330;\nmov.f32 %f4338, %f4330;\nmov.f32 %f4339, %f4330;\nmov.f32 %f4340, %f4330;\nmov.f32 %f4341, %f4330;\nmov.f32 %f4342, %f4330;\nmov.f32 %f4343, %f4330;\nmov.f32 %f4344, %f4330;\n"
    "mov.f32 %f4345, %f4330;\nmov.f32 %f4346, %f4330;\nmov.f32 %f4347, %f4330;\nmov.f32 %f4348, %f4330;\nmov.f32 %f4349, %f4330;\nmov.f32 %f4350, %f4330;\nmov.f32 %f4351, %f4330;\nmov.f32 %f4352, %f4330;\n"
    "mov.f32 %f4353, %f4330;\nmov.f32 %f4354, %f4330;\nmov.f32 %f4355, %f4330;\nmov.f32 %f4356, %f4330;\nmov.f32 %f4357, %f4330;\nmov.f32 %f4358, %f4330;\nmov.f32 %f4359, %f4330;\nmov.f32 %f4360, %f4330;\n"
    "mov.f32 %f4361, %f4330;\n@%p185 bra $L__BB0_146;\nadd.s32 %r709, %r233, 32;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4361,%f4360,%f4359,%f4358,%f4357,%f4356,%f4355,%f4354,%f4353,%f4352,%f4351,%f4350,%f4349,%f4348,%f4347,%f4346,%f4345,%f4344,%f4343,%f4342,%f4341,%f4340,%f4339,%f4338,%f4337,%f4336,%f4335,%f4334,%f4333,%f4332,%f4331,%f4330}, [%r709];\n"
    "tcgen05.wait::ld.sync.aligned;\n$L__BB0_146:\nsetp.ge.s32 %p186, %r251, %r277;\n@%p186 bra $L__BB0_148;\nmul.ftz.f32 %f3828, %f4295, %f4361;\nmul.ftz.f32 %f3829, %f4295, %f4360;\nmul.ftz.f32 %f3830, %f4295, %f4359;\n"
    "mul.ftz.f32 %f3831, %f4295, %f4358;\nmul.ftz.f32 %f3832, %f4295, %f4357;\nmul.ftz.f32 %f3833, %f4295, %f4356;\nmul.ftz.f32 %f3834, %f4295, %f4355;\nmul.ftz.f32 %f3835, %f4295, %f4354;\n"
    "add.ftz.f32 %f3820, %f3828, %f3830;\nadd.ftz.f32 %f3821, %f3829, %f3831;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4363, %f4362}; mov.b64 vb, {%f3820, %f3821};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3816, %f3817}, vd;\n"
    "}\nadd.ftz.f32 %f3826, %f3832, %f3834;\nadd.ftz.f32 %f3827, %f3833, %f3835;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3816, %f3817}; mov.b64 vb, {%f3826, %f3827};\nadd.rn.f32x2 vd, va, vb;\n"
    "mov.b64 {%f3822, %f3823}, vd;\n}\ncvt.rn.bf16x2.f32 %r710, %f3829, %f3828;\ncvt.rn.bf16x2.f32 %r711, %f3831, %f3830;\ncvt.rn.bf16x2.f32 %r712, %f3833, %f3832;\ncvt.rn.bf16x2.f32 %r713, %f3835, %f3834;\n"
    "st.global.v4.u32 [%rd30+64], {%r710, %r711, %r712, %r713};\nmul.ftz.f32 %f3848, %f4295, %f4353;\nmul.ftz.f32 %f3849, %f4295, %f4352;\nmul.ftz.f32 %f3850, %f4295, %f4351;\nmul.ftz.f32 %f3851, %f4295, %f4350;\n"
    "mul.ftz.f32 %f3852, %f4295, %f4349;\nmul.ftz.f32 %f3853, %f4295, %f4348;\nmul.ftz.f32 %f3854, %f4295, %f4347;\nmul.ftz.f32 %f3855, %f4295, %f4346;\nadd.ftz.f32 %f3840, %f3848, %f3850;\n"
    "add.ftz.f32 %f3841, %f3849, %f3851;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3822, %f3823}; mov.b64 vb, {%f3840, %f3841};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3836, %f3837}, vd;\n}\n"
    "add.ftz.f32 %f3846, %f3852, %f3854;\nadd.ftz.f32 %f3847, %f3853, %f3855;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3836, %f3837}; mov.b64 vb, {%f3846, %f3847};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3842, %f3843}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r714, %f3849, %f3848;\ncvt.rn.bf16x2.f32 %r715, %f3851, %f3850;\ncvt.rn.bf16x2.f32 %r716, %f3853, %f3852;\ncvt.rn.bf16x2.f32 %r717, %f3855, %f3854;\n"
    "st.global.v4.u32 [%rd30+80], {%r714, %r715, %r716, %r717};\nmul.ftz.f32 %f3868, %f4295, %f4345;\nmul.ftz.f32 %f3869, %f4295, %f4344;\nmul.ftz.f32 %f3870, %f4295, %f4343;\nmul.ftz.f32 %f3871, %f4295, %f4342;\n"
    "mul.ftz.f32 %f3872, %f4295, %f4341;\nmul.ftz.f32 %f3873, %f4295, %f4340;\nmul.ftz.f32 %f3874, %f4295, %f4339;\nmul.ftz.f32 %f3875, %f4295, %f4338;\nadd.ftz.f32 %f3860, %f3868, %f3870;\n"
    "add.ftz.f32 %f3861, %f3869, %f3871;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3842, %f3843}; mov.b64 vb, {%f3860, %f3861};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3856, %f3857}, vd;\n}\n"
    "add.ftz.f32 %f3866, %f3872, %f3874;\nadd.ftz.f32 %f3867, %f3873, %f3875;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3856, %f3857}; mov.b64 vb, {%f3866, %f3867};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3862, %f3863}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r718, %f3869, %f3868;\ncvt.rn.bf16x2.f32 %r719, %f3871, %f3870;\ncvt.rn.bf16x2.f32 %r720, %f3873, %f3872;\ncvt.rn.bf16x2.f32 %r721, %f3875, %f3874;\n"
    "st.global.v4.u32 [%rd30+96], {%r718, %r719, %r720, %r721};\nmul.ftz.f32 %f3888, %f4295, %f4337;\nmul.ftz.f32 %f3889, %f4295, %f4336;\nmul.ftz.f32 %f3890, %f4295, %f4335;\nmul.ftz.f32 %f3891, %f4295, %f4334;\n"
    "mul.ftz.f32 %f3892, %f4295, %f4333;\nmul.ftz.f32 %f3893, %f4295, %f4332;\nmul.ftz.f32 %f3894, %f4295, %f4331;\nmul.ftz.f32 %f3895, %f4295, %f4330;\nadd.ftz.f32 %f3880, %f3888, %f3890;\n"
    "add.ftz.f32 %f3881, %f3889, %f3891;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3862, %f3863}; mov.b64 vb, {%f3880, %f3881};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3876, %f3877}, vd;\n}\n"
    "add.ftz.f32 %f3886, %f3892, %f3894;\nadd.ftz.f32 %f3887, %f3893, %f3895;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3876, %f3877}; mov.b64 vb, {%f3886, %f3887};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4363, %f4362}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r722, %f3889, %f3888;\ncvt.rn.bf16x2.f32 %r723, %f3891, %f3890;\ncvt.rn.bf16x2.f32 %r724, %f3893, %f3892;\ncvt.rn.bf16x2.f32 %r725, %f3895, %f3894;\n"
    "st.global.v4.u32 [%rd30+112], {%r722, %r723, %r724, %r725};\n$L__BB0_148:\nsetp.lt.s32 %p187, %r249, 1;\nmov.f32 %f4364, 0f00000000;\nmov.f32 %f4365, %f4364;\nmov.f32 %f4366, %f4364;\nmov.f32 %f4367, %f4364;\n"
    "mov.f32 %f4368, %f4364;\nmov.f32 %f4369, %f4364;\nmov.f32 %f4370, %f4364;\nmov.f32 %f4371, %f4364;\nmov.f32 %f4372, %f4364;\nmov.f32 %f4373, %f4364;\nmov.f32 %f4374, %f4364;\nmov.f32 %f4375, %f4364;\n"
    "mov.f32 %f4376, %f4364;\nmov.f32 %f4377, %f4364;\nmov.f32 %f4378, %f4364;\nmov.f32 %f4379, %f4364;\nmov.f32 %f4380, %f4364;\nmov.f32 %f4381, %f4364;\nmov.f32 %f4382, %f4364;\nmov.f32 %f4383, %f4364;\n"
    "mov.f32 %f4384, %f4364;\nmov.f32 %f4385, %f4364;\nmov.f32 %f4386, %f4364;\nmov.f32 %f4387, %f4364;\nmov.f32 %f4388, %f4364;\nmov.f32 %f4389, %f4364;\nmov.f32 %f4390, %f4364;\nmov.f32 %f4391, %f4364;\n"
    "mov.f32 %f4392, %f4364;\nmov.f32 %f4393, %f4364;\nmov.f32 %f4394, %f4364;\nmov.f32 %f4395, %f4364;\n@%p187 bra $L__BB0_150;\nadd.s32 %r726, %r233, 64;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4395,%f4394,%f4393,%f4392,%f4391,%f4390,%f4389,%f4388,%f4387,%f4386,%f4385,%f4384,%f4383,%f4382,%f4381,%f4380,%f4379,%f4378,%f4377,%f4376,%f4375,%f4374,%f4373,%f4372,%f4371,%f4370,%f4369,%f4368,%f4367,%f4366,%f4365,%f4364}, [%r726];\n"
    "tcgen05.wait::ld.sync.aligned;\n$L__BB0_150:\nsetp.ge.s32 %p188, %r251, %r277;\n@%p188 bra $L__BB0_152;\nmul.ftz.f32 %f3941, %f4295, %f4395;\nmul.ftz.f32 %f3942, %f4295, %f4394;\nmul.ftz.f32 %f3943, %f4295, %f4393;\n"
    "mul.ftz.f32 %f3944, %f4295, %f4392;\nmul.ftz.f32 %f3945, %f4295, %f4391;\nmul.ftz.f32 %f3946, %f4295, %f4390;\nmul.ftz.f32 %f3947, %f4295, %f4389;\nmul.ftz.f32 %f3948, %f4295, %f4388;\n"
    "add.ftz.f32 %f3933, %f3941, %f3943;\nadd.ftz.f32 %f3934, %f3942, %f3944;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4363, %f4362}; mov.b64 vb, {%f3933, %f3934};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3929, %f3930}, vd;\n"
    "}\nadd.ftz.f32 %f3939, %f3945, %f3947;\nadd.ftz.f32 %f3940, %f3946, %f3948;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3929, %f3930}; mov.b64 vb, {%f3939, %f3940};\nadd.rn.f32x2 vd, va, vb;\n"
    "mov.b64 {%f3935, %f3936}, vd;\n}\ncvt.rn.bf16x2.f32 %r727, %f3942, %f3941;\ncvt.rn.bf16x2.f32 %r728, %f3944, %f3943;\ncvt.rn.bf16x2.f32 %r729, %f3946, %f3945;\ncvt.rn.bf16x2.f32 %r730, %f3948, %f3947;\n"
    "st.global.v4.u32 [%rd30+128], {%r727, %r728, %r729, %r730};\nmul.ftz.f32 %f3961, %f4295, %f4387;\nmul.ftz.f32 %f3962, %f4295, %f4386;\nmul.ftz.f32 %f3963, %f4295, %f4385;\nmul.ftz.f32 %f3964, %f4295, %f4384;\n"
    "mul.ftz.f32 %f3965, %f4295, %f4383;\nmul.ftz.f32 %f3966, %f4295, %f4382;\nmul.ftz.f32 %f3967, %f4295, %f4381;\nmul.ftz.f32 %f3968, %f4295, %f4380;\nadd.ftz.f32 %f3953, %f3961, %f3963;\n"
    "add.ftz.f32 %f3954, %f3962, %f3964;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3935, %f3936}; mov.b64 vb, {%f3953, %f3954};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3949, %f3950}, vd;\n}\n"
    "add.ftz.f32 %f3959, %f3965, %f3967;\nadd.ftz.f32 %f3960, %f3966, %f3968;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3949, %f3950}; mov.b64 vb, {%f3959, %f3960};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3955, %f3956}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r731, %f3962, %f3961;\ncvt.rn.bf16x2.f32 %r732, %f3964, %f3963;\ncvt.rn.bf16x2.f32 %r733, %f3966, %f3965;\ncvt.rn.bf16x2.f32 %r734, %f3968, %f3967;\n"
    "st.global.v4.u32 [%rd30+144], {%r731, %r732, %r733, %r734};\nmul.ftz.f32 %f3981, %f4295, %f4379;\nmul.ftz.f32 %f3982, %f4295, %f4378;\nmul.ftz.f32 %f3983, %f4295, %f4377;\nmul.ftz.f32 %f3984, %f4295, %f4376;\n"
    "mul.ftz.f32 %f3985, %f4295, %f4375;\nmul.ftz.f32 %f3986, %f4295, %f4374;\nmul.ftz.f32 %f3987, %f4295, %f4373;\nmul.ftz.f32 %f3988, %f4295, %f4372;\nadd.ftz.f32 %f3973, %f3981, %f3983;\n"
    "add.ftz.f32 %f3974, %f3982, %f3984;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3955, %f3956}; mov.b64 vb, {%f3973, %f3974};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3969, %f3970}, vd;\n}\n"
    "add.ftz.f32 %f3979, %f3985, %f3987;\nadd.ftz.f32 %f3980, %f3986, %f3988;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3969, %f3970}; mov.b64 vb, {%f3979, %f3980};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3975, %f3976}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r735, %f3982, %f3981;\ncvt.rn.bf16x2.f32 %r736, %f3984, %f3983;\ncvt.rn.bf16x2.f32 %r737, %f3986, %f3985;\ncvt.rn.bf16x2.f32 %r738, %f3988, %f3987;\n"
    "st.global.v4.u32 [%rd30+160], {%r735, %r736, %r737, %r738};\nmul.ftz.f32 %f4001, %f4295, %f4371;\nmul.ftz.f32 %f4002, %f4295, %f4370;\nmul.ftz.f32 %f4003, %f4295, %f4369;\nmul.ftz.f32 %f4004, %f4295, %f4368;\n"
    "mul.ftz.f32 %f4005, %f4295, %f4367;\nmul.ftz.f32 %f4006, %f4295, %f4366;\nmul.ftz.f32 %f4007, %f4295, %f4365;\nmul.ftz.f32 %f4008, %f4295, %f4364;\nadd.ftz.f32 %f3993, %f4001, %f4003;\n"
    "add.ftz.f32 %f3994, %f4002, %f4004;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3975, %f3976}; mov.b64 vb, {%f3993, %f3994};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3989, %f3990}, vd;\n}\n"
    "add.ftz.f32 %f3999, %f4005, %f4007;\nadd.ftz.f32 %f4000, %f4006, %f4008;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3989, %f3990}; mov.b64 vb, {%f3999, %f4000};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4363, %f4362}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r739, %f4002, %f4001;\ncvt.rn.bf16x2.f32 %r740, %f4004, %f4003;\ncvt.rn.bf16x2.f32 %r741, %f4006, %f4005;\ncvt.rn.bf16x2.f32 %r742, %f4008, %f4007;\n"
    "st.global.v4.u32 [%rd30+176], {%r739, %r740, %r741, %r742};\n$L__BB0_152:\nsetp.lt.s32 %p189, %r249, 1;\nmov.f32 %f4398, 0f00000000;\nmov.f32 %f4399, %f4398;\nmov.f32 %f4400, %f4398;\nmov.f32 %f4401, %f4398;\n"
    "mov.f32 %f4402, %f4398;\nmov.f32 %f4403, %f4398;\nmov.f32 %f4404, %f4398;\nmov.f32 %f4405, %f4398;\nmov.f32 %f4406, %f4398;\nmov.f32 %f4407, %f4398;\nmov.f32 %f4408, %f4398;\nmov.f32 %f4409, %f4398;\n"
    "mov.f32 %f4410, %f4398;\nmov.f32 %f4411, %f4398;\nmov.f32 %f4412, %f4398;\nmov.f32 %f4413, %f4398;\nmov.f32 %f4414, %f4398;\nmov.f32 %f4415, %f4398;\nmov.f32 %f4416, %f4398;\nmov.f32 %f4417, %f4398;\n"
    "mov.f32 %f4418, %f4398;\nmov.f32 %f4419, %f4398;\nmov.f32 %f4420, %f4398;\nmov.f32 %f4421, %f4398;\nmov.f32 %f4422, %f4398;\nmov.f32 %f4423, %f4398;\nmov.f32 %f4424, %f4398;\nmov.f32 %f4425, %f4398;\n"
    "mov.f32 %f4426, %f4398;\nmov.f32 %f4427, %f4398;\nmov.f32 %f4428, %f4398;\nmov.f32 %f4429, %f4398;\n@%p189 bra $L__BB0_154;\nadd.s32 %r743, %r233, 96;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4429,%f4428,%f4427,%f4426,%f4425,%f4424,%f4423,%f4422,%f4421,%f4420,%f4419,%f4418,%f4417,%f4416,%f4415,%f4414,%f4413,%f4412,%f4411,%f4410,%f4409,%f4408,%f4407,%f4406,%f4405,%f4404,%f4403,%f4402,%f4401,%f4400,%f4399,%f4398}, [%r743];\n"
    "tcgen05.wait::ld.sync.aligned;\n$L__BB0_154:\nsetp.ge.s32 %p190, %r251, %r277;\n@%p190 bra $L__BB0_156;\nmul.ftz.f32 %f4054, %f4295, %f4429;\nmul.ftz.f32 %f4055, %f4295, %f4428;\nmul.ftz.f32 %f4056, %f4295, %f4427;\n"
    "mul.ftz.f32 %f4057, %f4295, %f4426;\nmul.ftz.f32 %f4058, %f4295, %f4425;\nmul.ftz.f32 %f4059, %f4295, %f4424;\nmul.ftz.f32 %f4060, %f4295, %f4423;\nmul.ftz.f32 %f4061, %f4295, %f4422;\n"
    "add.ftz.f32 %f4046, %f4054, %f4056;\nadd.ftz.f32 %f4047, %f4055, %f4057;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4363, %f4362}; mov.b64 vb, {%f4046, %f4047};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4042, %f4043}, vd;\n"
    "}\nadd.ftz.f32 %f4052, %f4058, %f4060;\nadd.ftz.f32 %f4053, %f4059, %f4061;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4042, %f4043}; mov.b64 vb, {%f4052, %f4053};\nadd.rn.f32x2 vd, va, vb;\n"
    "mov.b64 {%f4048, %f4049}, vd;\n}\ncvt.rn.bf16x2.f32 %r744, %f4055, %f4054;\ncvt.rn.bf16x2.f32 %r745, %f4057, %f4056;\ncvt.rn.bf16x2.f32 %r746, %f4059, %f4058;\ncvt.rn.bf16x2.f32 %r747, %f4061, %f4060;\n"
    "st.global.v4.u32 [%rd30+192], {%r744, %r745, %r746, %r747};\nmul.ftz.f32 %f4074, %f4295, %f4421;\nmul.ftz.f32 %f4075, %f4295, %f4420;\nmul.ftz.f32 %f4076, %f4295, %f4419;\nmul.ftz.f32 %f4077, %f4295, %f4418;\n"
    "mul.ftz.f32 %f4078, %f4295, %f4417;\nmul.ftz.f32 %f4079, %f4295, %f4416;\nmul.ftz.f32 %f4080, %f4295, %f4415;\nmul.ftz.f32 %f4081, %f4295, %f4414;\nadd.ftz.f32 %f4066, %f4074, %f4076;\n"
    "add.ftz.f32 %f4067, %f4075, %f4077;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4048, %f4049}; mov.b64 vb, {%f4066, %f4067};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4062, %f4063}, vd;\n}\n"
    "add.ftz.f32 %f4072, %f4078, %f4080;\nadd.ftz.f32 %f4073, %f4079, %f4081;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4062, %f4063}; mov.b64 vb, {%f4072, %f4073};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4068, %f4069}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r748, %f4075, %f4074;\ncvt.rn.bf16x2.f32 %r749, %f4077, %f4076;\ncvt.rn.bf16x2.f32 %r750, %f4079, %f4078;\ncvt.rn.bf16x2.f32 %r751, %f4081, %f4080;\n"
    "st.global.v4.u32 [%rd30+208], {%r748, %r749, %r750, %r751};\nmul.ftz.f32 %f4094, %f4295, %f4413;\nmul.ftz.f32 %f4095, %f4295, %f4412;\nmul.ftz.f32 %f4096, %f4295, %f4411;\nmul.ftz.f32 %f4097, %f4295, %f4410;\n"
    "mul.ftz.f32 %f4098, %f4295, %f4409;\nmul.ftz.f32 %f4099, %f4295, %f4408;\nmul.ftz.f32 %f4100, %f4295, %f4407;\nmul.ftz.f32 %f4101, %f4295, %f4406;\nadd.ftz.f32 %f4086, %f4094, %f4096;\n"
    "add.ftz.f32 %f4087, %f4095, %f4097;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4068, %f4069}; mov.b64 vb, {%f4086, %f4087};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4082, %f4083}, vd;\n}\n"
    "add.ftz.f32 %f4092, %f4098, %f4100;\nadd.ftz.f32 %f4093, %f4099, %f4101;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4082, %f4083}; mov.b64 vb, {%f4092, %f4093};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4088, %f4089}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r752, %f4095, %f4094;\ncvt.rn.bf16x2.f32 %r753, %f4097, %f4096;\ncvt.rn.bf16x2.f32 %r754, %f4099, %f4098;\ncvt.rn.bf16x2.f32 %r755, %f4101, %f4100;\n"
    "st.global.v4.u32 [%rd30+224], {%r752, %r753, %r754, %r755};\nmul.ftz.f32 %f4114, %f4295, %f4405;\nmul.ftz.f32 %f4115, %f4295, %f4404;\nmul.ftz.f32 %f4116, %f4295, %f4403;\nmul.ftz.f32 %f4117, %f4295, %f4402;\n"
    "mul.ftz.f32 %f4118, %f4295, %f4401;\nmul.ftz.f32 %f4119, %f4295, %f4400;\nmul.ftz.f32 %f4120, %f4295, %f4399;\nmul.ftz.f32 %f4121, %f4295, %f4398;\nadd.ftz.f32 %f4106, %f4114, %f4116;\n"
    "add.ftz.f32 %f4107, %f4115, %f4117;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4088, %f4089}; mov.b64 vb, {%f4106, %f4107};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4102, %f4103}, vd;\n}\n"
    "add.ftz.f32 %f4112, %f4118, %f4120;\nadd.ftz.f32 %f4113, %f4119, %f4121;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4102, %f4103}; mov.b64 vb, {%f4112, %f4113};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4363, %f4362}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r756, %f4115, %f4114;\ncvt.rn.bf16x2.f32 %r757, %f4117, %f4116;\ncvt.rn.bf16x2.f32 %r758, %f4119, %f4118;\ncvt.rn.bf16x2.f32 %r759, %f4121, %f4120;\n"
    "st.global.v4.u32 [%rd30+240], {%r756, %r757, %r758, %r759};\n$L__BB0_156:\nsetp.ge.s32 %p191, %r251, %r277;\n@%p191 bra $L__BB0_174;\nadd.ftz.f32 %f4122, %f4362, %f4363;\n{\n.reg .pred p;\ntestp.finite.f32 p, %f4122;\n"
    "selp.s32 %r760, 1, 0, p;\n}\nsetp.ne.s32 %p193, %r760, 0;\nmov.pred %p320, 0;\n@%p193 bra $L__BB0_160;\n{\n.reg .pred p;\ntestp.finite.f32 p, %f4291;\nselp.s32 %r761, 1, 0, p;\n}\nsetp.eq.s32 %p195, %r761, 0;\n"
    "@%p195 bra $L__BB0_160;\n{\n.reg .pred p;\ntestp.finite.f32 p, %f4294;\nselp.s32 %r762, 1, 0, p;\n}\nsetp.ne.s32 %p320, %r762, 0;\n$L__BB0_160:\nsetp.leu.ftz.f32 %p196, %f4294, 0f00000000;\nnot.pred %p197, %p320;\n"
    "or.pred %p198, %p197, %p196;\n@%p198 bra $L__BB0_168;\nld.param.u32 %r1338, [fa4_fwd_cg2_bf16_bhsd_d128_param_11];\nld.param.u64 %rd195, [fa4_fwd_cg2_bf16_bhsd_d128_param_5];\n"
    "ld.param.u64 %rd194, [fa4_fwd_cg2_bf16_bhsd_d128_param_4];\nsetp.eq.s32 %p199, %r279, 0;\nadd.s32 %r764, %r251, 1;\nmin.s32 %r765, %r764, %r278;\nselp.b32 %r264, %r278, %r765, %p199;\nneg.ftz.f32 %f4125, %f4291;\n"
    "mul.ftz.f32 %f682, %f1, %f4125;\nmul.wide.s32 %rd54, %r247, %r1338;\ndiv.s32 %r766, %r248, %r28;\ncvt.s64.s32 %rd55, %r766;\nadd.s64 %rd56, %rd54, %rd55;\nmul.lo.s64 %rd58, %rd57, %rd56;\n"
    "cvta.to.global.u64 %rd59, %rd194;\nshl.b64 %rd60, %rd58, 8;\nadd.s64 %rd31, %rd59, %rd60;\ncvta.to.global.u64 %rd61, %rd195;\nadd.s64 %rd32, %rd61, %rd60;\nmov.b32 %r1415, 0;\n$L__BB0_162:\n.pragma \"nounroll\";\n"
    "setp.lt.s32 %p200, %r264, 1;\nmov.f32 %f4435, 0f00000000;\nmov.f32 %f4436, %f4435;\n@%p200 bra $L__BB0_167;\nmov.f32 %f4436, 0f00000000;\nmov.b32 %r1416, 0;\nmov.f32 %f4435, %f4436;\n$L__BB0_164:\n.pragma \"nounroll\";\n"
    "mul.wide.u32 %rd33, %r1416, 256;\nadd.s64 %rd34, %rd31, %rd33;\nmov.f32 %f4434, 0f00000000;\nmov.b32 %r1417, 0;\n$L__BB0_165:\n.pragma \"nounroll\";\nld.param.u64 %rd193, [fa4_fwd_cg2_bf16_bhsd_d128_param_3];\n"
    "cvt.u64.u32 %rd62, %r1417;\nadd.s64 %rd63, %rd29, %rd62;\ncvta.to.global.u64 %rd64, %rd193;\nshl.b64 %rd65, %rd63, 1;\nadd.s64 %rd66, %rd64, %rd65;\nld.global.u16 %r771, [%rd66];\nshl.b32 %r769, %r771, 16;\n"
    "mov.b32 %f4129, %r769;\nmul.wide.u32 %rd67, %r1417, 2;\nadd.s64 %rd68, %rd34, %rd67;\nld.global.nc.u16 %rs1, [%rd68];\ncvt.u32.u16 %r772, %rs1;\nshl.b32 %r770, %r772, 16;\nmov.b32 %f4130, %r770;\n"
    "fma.rn.f32 %f4434, %f4129, %f4130, %f4434;\nadd.s32 %r1417, %r1417, 1;\nsetp.ne.s32 %p201, %r1417, 128;\n@%p201 bra $L__BB0_165;\nfma.rn.f32 %f4135, %f4434, %f1, %f682;\nex2.approx.ftz.f32 %f4139, %f4135;\n"
    "add.s64 %rd69, %rd32, %rd33;\nmul.wide.u32 %rd70, %r1415, 2;\nadd.s64 %rd71, %rd69, %rd70;\nld.global.nc.u16 %rs2, [%rd71];\ncvt.u32.u16 %r775, %rs2;\nshl.b32 %r773, %r775, 16;\nmov.b32 %f4141, %r773;\n{\n"
    ".reg .pred nz;\n.reg .f32 prod;\nsetp.neu.f32 nz, %f4139, 0f00000000;\nmul.f32 prod, %f4139, %f4141;\nselp.f32 %f4142, prod, 0f00000000, nz;\n}\nadd.ftz.f32 %f4435, %f4435, %f4142;\nld.global.nc.u16 %rs3, [%rd71+2];\n"
    "cvt.u32.u16 %r776, %rs3;\nshl.b32 %r774, %r776, 16;\nmov.b32 %f4145, %r774;\n{\n.reg .pred nz;\n.reg .f32 prod;\nsetp.neu.f32 nz, %f4139, 0f00000000;\nmul.f32 prod, %f4139, %f4145;\n"
    "selp.f32 %f4146, prod, 0f00000000, nz;\n}\nadd.ftz.f32 %f4436, %f4436, %f4146;\nadd.s32 %r1416, %r1416, 1;\nsetp.ne.s32 %p202, %r1416, %r264;\n@%p202 bra $L__BB0_164;\n$L__BB0_167:\nmul.ftz.f32 %f4149, %f4295, %f4435;\n"
    "mul.ftz.f32 %f4150, %f4295, %f4436;\ncvt.rn.bf16x2.f32 %r777, %f4150, %f4149;\nshr.u32 %r778, %r1415, 1;\nmul.wide.u32 %rd72, %r778, 4;\nadd.s64 %rd73, %rd30, %rd72;\nst.global.u32 [%rd73], %r777;\n"
    "add.s32 %r270, %r1415, 2;\nsetp.lt.u32 %p203, %r1415, 126;\nmov.u32 %r1415, %r270;\n@%p203 bra $L__BB0_162;\n$L__BB0_168:\nld.param.f32 %f4155, [fa4_fwd_cg2_bf16_bhsd_d128_param_14];\n"
    "ld.param.u64 %rd197, [fa4_fwd_cg2_bf16_bhsd_d128_param_7];\nsetp.eq.s64 %p204, %rd197, 0;\nsetp.eq.ftz.f32 %p205, %f4291, %f2;\nmul.ftz.f32 %f4151, %f4155, %f4291;\nselp.f32 %f691, %f2, %f4151, %p205;\n"
    "@%p204 bra $L__BB0_172;\nsetp.eq.ftz.f32 %p206, %f4294, 0f00000000;\nmov.f32 %f4437, %f2;\n@%p206 bra $L__BB0_171;\nlg2.approx.ftz.f32 %f4152, %f4294;\nfma.rn.ftz.f32 %f4437, %f4152, 0f3F317218, %f691;\n$L__BB0_171:\n"
    "ld.param.u64 %rd198, [fa4_fwd_cg2_bf16_bhsd_d128_param_7];\ncvta.to.global.u64 %rd74, %rd198;\nshl.b64 %rd75, %rd28, 2;\nadd.s64 %rd76, %rd74, %rd75;\nst.global.f32 [%rd76], %f4437;\n$L__BB0_172:\n"
    "ld.param.u64 %rd199, [fa4_fwd_cg2_bf16_bhsd_d128_param_8];\nsetp.eq.s64 %p207, %rd199, 0;\n@%p207 bra $L__BB0_174;\nld.param.u64 %rd200, [fa4_fwd_cg2_bf16_bhsd_d128_param_8];\nshl.b64 %rd77, %rd28, 3;\n"
    "cvta.to.global.u64 %rd78, %rd200;\nadd.s64 %rd79, %rd78, %rd77;\nst.global.f32 [%rd79], %f691;\nst.global.f32 [%rd79+4], %f4295;\n$L__BB0_174:\nsetp.lt.s32 %p208, %r249, 1;\n@%p208 bra $L__BB0_176;\n"
    "tcgen05.fence::before_thread_sync;\nmbarrier.arrive.shared::cluster.b64 _, [%r357];\n$L__BB0_176:\nadd.s32 %r1406, %r1406, 1;\nsetp.ne.s32 %p209, %r1406, %r34;\n@%p209 bra $L__BB0_112;\n$L__BB0_177:\n"
    "tcgen05.fence::before_thread_sync;\nbarrier.cluster.arrive.aligned;\nbarrier.cluster.wait.aligned;\n$L__BB0_178:\nret;\n}\n.visible .entry fa4_fwd_cg2_bf16_bshd_d128(\n"
    ".param .align 64 .b8 fa4_fwd_cg2_bf16_bshd_d128_param_0[128],\n.param .align 64 .b8 fa4_fwd_cg2_bf16_bshd_d128_param_1[128],\n.param .align 64 .b8 fa4_fwd_cg2_bf16_bshd_d128_param_2[128],\n"
    ".param .u64 .ptr .align 1 fa4_fwd_cg2_bf16_bshd_d128_param_3,\n.param .u64 .ptr .align 1 fa4_fwd_cg2_bf16_bshd_d128_param_4,\n.param .u64 .ptr .align 1 fa4_fwd_cg2_bf16_bshd_d128_param_5,\n"
    ".param .u64 .ptr .align 1 fa4_fwd_cg2_bf16_bshd_d128_param_6,\n.param .u64 .ptr .align 1 fa4_fwd_cg2_bf16_bshd_d128_param_7,\n.param .u64 .ptr .align 1 fa4_fwd_cg2_bf16_bshd_d128_param_8,\n"
    ".param .u32 fa4_fwd_cg2_bf16_bshd_d128_param_9,\n.param .u32 fa4_fwd_cg2_bf16_bshd_d128_param_10,\n.param .u32 fa4_fwd_cg2_bf16_bshd_d128_param_11,\n.param .u32 fa4_fwd_cg2_bf16_bshd_d128_param_12,\n"
    ".param .u32 fa4_fwd_cg2_bf16_bshd_d128_param_13,\n.param .f32 fa4_fwd_cg2_bf16_bshd_d128_param_14,\n.param .u32 fa4_fwd_cg2_bf16_bshd_d128_param_15\n)\n.maxntid 384\n.minnctapersm 1\n{\n.reg .pred %p<321>;\n"
    ".reg .b16 %rs<14>;\n.reg .b32 %r<1444>;\n.reg .b32 %f<4438>;\n.reg .b64 %rd<206>;\nmov.b64 %rd47, fa4_fwd_cg2_bf16_bshd_d128_param_0;\nmov.b64 %rd48, fa4_fwd_cg2_bf16_bshd_d128_param_1;\n"
    "mov.b64 %rd49, fa4_fwd_cg2_bf16_bshd_d128_param_2;\nld.param.u32 %r275, [fa4_fwd_cg2_bf16_bshd_d128_param_9];\nld.param.u32 %r278, [fa4_fwd_cg2_bf16_bshd_d128_param_12];\n"
    "ld.param.u32 %r279, [fa4_fwd_cg2_bf16_bshd_d128_param_13];\nld.param.u32 %r280, [fa4_fwd_cg2_bf16_bshd_d128_param_15];\nmov.u64 %rd1, %rd49;\nmov.u64 %rd2, %rd48;\nmov.u64 %rd3, %rd47;\nmov.u32 %r282, fa4_dyn_smem;\n"
    "cvt.u64.u32 %rd50, %r282;\ncvta.shared.u64 %rd46, %rd50;\ncvta.to.shared.u64 %rd45, %rd46;\ncvt.u32.u64 %r283, %rd45;\nadd.s32 %r1, %r283, 1023;\nand.b32 %r2, %r1, -1024;\nadd.s32 %r3, %r2, 32768;\n"
    "add.s32 %r4, %r2, 65536;\nadd.s32 %r5, %r2, 163840;\nadd.s32 %r6, %r2, 229376;\nadd.s32 %r7, %r2, 229384;\nadd.s32 %r8, %r2, 229392;\nadd.s32 %r9, %r2, 229400;\nadd.s32 %r10, %r2, 229408;\nadd.s32 %r11, %r2, 229456;\n"
    "add.s32 %r12, %r2, 229504;\nadd.s32 %r13, %r2, 229536;\nadd.s32 %r14, %r2, 229568;\nadd.s32 %r15, %r2, 229576;\nadd.s32 %r16, %r2, 229584;\nadd.s32 %r17, %r2, 229592;\nadd.s32 %r18, %r2, 229600;\n"
    "add.s32 %r19, %r2, 229608;\nadd.s32 %r20, %r2, 229616;\nadd.s32 %r21, %r2, 229624;\nsub.s32 %r22, %r2, %r283;\nmov.u32 %r281, %cluster_ctarank;\nmov.u32 %r24, %tid.x;\nshr.u32 %r25, %r24, 5;\nsetp.ne.s32 %p9, %r24, 0;\n"
    "@%p9 bra $L__BB1_2;\nmov.b32 %r329, 2;\nmbarrier.init.shared::cta.b64 [%r6], %r329;\nmov.b32 %r343, 1;\nmbarrier.init.shared::cta.b64 [%r7], %r343;\nmbarrier.init.shared::cta.b64 [%r8], %r329;\n"
    "mbarrier.init.shared::cta.b64 [%r9], %r343;\nmbarrier.init.shared::cta.b64 [%r10], %r329;\nmbarrier.init.shared::cta.b64 [%r11], %r343;\nadd.s32 %r296, %r2, 229416;\nmbarrier.init.shared::cta.b64 [%r296], %r329;\n"
    "add.s32 %r298, %r2, 229464;\nmbarrier.init.shared::cta.b64 [%r298], %r343;\nadd.s32 %r300, %r2, 229424;\nmbarrier.init.shared::cta.b64 [%r300], %r329;\nadd.s32 %r302, %r2, 229472;\n"
    "mbarrier.init.shared::cta.b64 [%r302], %r343;\nadd.s32 %r304, %r2, 229432;\nmbarrier.init.shared::cta.b64 [%r304], %r329;\nadd.s32 %r306, %r2, 229480;\nmbarrier.init.shared::cta.b64 [%r306], %r343;\n"
    "add.s32 %r308, %r2, 229440;\nmbarrier.init.shared::cta.b64 [%r308], %r329;\nadd.s32 %r310, %r2, 229488;\nmbarrier.init.shared::cta.b64 [%r310], %r343;\nadd.s32 %r312, %r2, 229448;\n"
    "mbarrier.init.shared::cta.b64 [%r312], %r329;\nadd.s32 %r314, %r2, 229496;\nmbarrier.init.shared::cta.b64 [%r314], %r343;\nmbarrier.init.shared::cta.b64 [%r12], %r329;\nmbarrier.init.shared::cta.b64 [%r13], %r343;\n"
    "add.s32 %r320, %r2, 229512;\nmbarrier.init.shared::cta.b64 [%r320], %r329;\nadd.s32 %r322, %r2, 229544;\nmbarrier.init.shared::cta.b64 [%r322], %r343;\nadd.s32 %r324, %r2, 229520;\n"
    "mbarrier.init.shared::cta.b64 [%r324], %r329;\nadd.s32 %r326, %r2, 229552;\nmbarrier.init.shared::cta.b64 [%r326], %r343;\nadd.s32 %r328, %r2, 229528;\nmbarrier.init.shared::cta.b64 [%r328], %r329;\n"
    "add.s32 %r330, %r2, 229560;\nmbarrier.init.shared::cta.b64 [%r330], %r343;\nmbarrier.init.shared::cta.b64 [%r14], %r343;\nmbarrier.init.shared::cta.b64 [%r15], %r343;\nmov.b32 %r347, 256;\n"
    "mbarrier.init.shared::cta.b64 [%r16], %r347;\nmbarrier.init.shared::cta.b64 [%r17], %r347;\nmbarrier.init.shared::cta.b64 [%r18], %r343;\nmbarrier.init.shared::cta.b64 [%r19], %r343;\n"
    "mbarrier.init.shared::cta.b64 [%r20], %r347;\nmbarrier.init.shared::cta.b64 [%r21], %r347;\nfence.mbarrier_init.release.cluster;\n$L__BB1_2:\nbar.sync 0;\nsetp.ne.s32 %p10, %r25, 8;\n@%p10 bra $L__BB1_4;\n"
    "add.s32 %r348, %r2, 229888;\ntcgen05.alloc.cta_group::2.sync.aligned.shared::cta.b32 [%r348], 512;\ntcgen05.relinquish_alloc_permit.cta_group::2.sync.aligned;\ntcgen05.fence::before_thread_sync;\n$L__BB1_4:\n"
    "ld.param.u32 %r1361, [fa4_fwd_cg2_bf16_bshd_d128_param_11];\nld.param.u32 %r1357, [fa4_fwd_cg2_bf16_bshd_d128_param_10];\nbar.sync 0;\nbarrier.cluster.arrive.aligned;\nbarrier.cluster.wait.aligned;\n"
    "tcgen05.fence::after_thread_sync;\nadd.s32 %r350, %r282, %r22;\nld.shared.u32 %r26, [%r350+229888];\nadd.s32 %r351, %r278, 511;\nshr.s32 %r27, %r351, 9;\ndiv.s32 %r28, %r1357, %r1361;\nmul.lo.s32 %r29, %r1357, %r275;\n"
    "mul.lo.s32 %r30, %r27, %r29;\nmov.u32 %r31, %nctaid.x;\nshr.u32 %r32, %r31, 1;\nmov.u32 %r352, %ctaid.x;\nshr.u32 %r33, %r352, 1;\nadd.s32 %r353, %r32, %r30;\nadd.s32 %r354, %r353, -1;\ndiv.s32 %r34, %r354, %r32;\n"
    "and.b32 %r355, %r24, 896;\nsetp.ne.s32 %p11, %r355, 256;\n@%p11 bra $L__BB1_110;\nsetmaxnreg.dec.sync.aligned.u32 80;\nsetp.eq.s32 %p210, %r25, 8;\n@%p210 bra $L__BB1_59;\nsetp.ne.s32 %p211, %r25, 9;\n"
    "@%p211 bra $L__BB1_108;\n{\n.reg .pred p; .reg .u32 d; elect.sync d|p, 0xffffffff; selp.u32 %r1013, 1, 0, p;\n}\nsetp.eq.s32 %p264, %r1013, 0;\n@%p264 bra $L__BB1_108;\nmapa.shared::cluster.u32 %r1014, %r6, 0;\n"
    "mapa.shared::cluster.u32 %r1016, %r8, 0;\nsetp.lt.s32 %p265, %r34, 1;\n@%p265 bra $L__BB1_108;\nsetp.ne.s32 %p266, %r280, 0;\nsetp.gt.s32 %p267, %r29, %r32;\nsetp.lt.s32 %p268, %r27, 9;\nsetp.gt.u32 %p269, %r31, 15;\n"
    "shr.u32 %r1021, %r31, 2;\nadd.s32 %r1022, %r1021, -2;\nselp.b32 %r1023, %r1022, 0, %p269;\nselp.b32 %r1024, %r1023, 0, %p268;\nselp.b32 %r1025, %r1024, 0, %p267;\nselp.b32 %r37, %r1025, 0, %p266;\n"
    "shl.b32 %r38, %r281, 7;\nadd.s32 %r39, %r2, 16384;\nadd.s32 %r40, %r2, 49152;\nshl.b32 %r41, %r281, 6;\nmov.b32 %r1364, 0;\ncvta.param.u64 %rd174, %rd3;\ncvta.param.u64 %rd190, %rd2;\ncvta.param.u64 %rd191, %rd1;\n"
    "mov.u32 %r1400, %r1364;\nmov.u32 %r1399, %r1364;\nmov.u32 %r1398, %r1364;\nmov.u32 %r1397, %r1364;\nmov.u32 %r1396, %r1364;\nmov.u32 %r1395, %r1364;\nmov.u32 %r1394, %r1364;\n$L__BB1_10:\nsetp.lt.s32 %p270, %r37, 1;\n"
    "mov.u32 %r1372, %r33;\n@%p270 bra $L__BB1_12;\nshr.u32 %r1026, %r1364, 1;\nmad.lo.s32 %r1027, %r1026, %r37, %r33;\nrem.u32 %r1372, %r1027, %r32;\n$L__BB1_12:\nsetp.ne.s32 %p271, %r280, 0;\nand.b32 %r1028, %r1364, 1;\n"
    "setp.eq.b32 %p272, %r1028, 1;\nnot.b32 %r1029, %r1372;\nadd.s32 %r1030, %r32, %r1029;\nselp.b32 %r1031, %r1030, %r1372, %p272;\nselp.b32 %r1032, %r1031, %r1372, %p271;\nmad.lo.s32 %r52, %r1364, %r32, %r1032;\n"
    "setp.ge.s32 %p273, %r52, %r30;\n@%p273 bra $L__BB1_58;\nld.param.u32 %r1360, [fa4_fwd_cg2_bf16_bshd_d128_param_10];\nsetp.eq.s32 %p274, %r280, 0;\ndiv.s32 %r1033, %r52, %r29;\nmul.lo.s32 %r1034, %r1033, %r29;\n"
    "sub.s32 %r1035, %r52, %r1034;\nnot.b32 %r1036, %r1033;\nadd.s32 %r1037, %r27, %r1036;\nselp.b32 %r1038, %r1033, %r1037, %p274;\ndiv.s32 %r53, %r1035, %r1360;\nmul.lo.s32 %r1039, %r53, %r1360;\n"
    "sub.s32 %r54, %r1035, %r1039;\ndiv.s32 %r55, %r54, %r28;\nshl.b32 %r56, %r1038, 9;\nor.b32 %r57, %r56, 256;\nsetp.lt.s32 %p275, %r57, %r278;\nmin.s32 %r1040, %r57, %r278;\nadd.s32 %r1041, %r56, 512;\n"
    "min.s32 %r1042, %r1041, %r278;\nsetp.lt.s32 %p276, %r56, %r278;\nmin.s32 %r1043, %r1040, %r279;\nselp.b32 %r1044, %r279, %r1043, %p274;\nmin.s32 %r1045, %r1042, %r279;\nselp.b32 %r1046, %r279, %r1045, %p274;\n"
    "add.s32 %r1047, %r1044, 127;\nshr.s32 %r1048, %r1047, 7;\nselp.b32 %r58, %r1048, 0, %p276;\nadd.s32 %r1049, %r1046, 127;\nshr.s32 %r1050, %r1049, 7;\nselp.b32 %r59, %r1050, 0, %p275;\nmax.s32 %r60, %r59, %r58;\n"
    "setp.lt.s32 %p277, %r60, 1;\n@%p277 bra $L__BB1_58;\nsetp.lt.s32 %p278, %r58, 1;\n@%p278 bra $L__BB1_18;\nsetp.eq.s32 %p279, %r1394, 0;\n@%p279 bra $L__BB1_17;\nnot.b32 %r1053, %r1394;\nand.b32 %r1052, %r1053, 1;\n{\n"
    ".reg .pred p;\nL_W_29:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r7], %r1052, 10000000;\n@!p bra L_W_29;\n}\n$L__BB1_17:\nadd.s32 %r1065, %r56, %r38;\nmov.b32 %r1055, 32768;\n"
    "mbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1014], %r1055;\nmov.b32 %r1057, 0;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r2], [%rd174, {%r1057, %r54, %r1065, %r53}], [%r1014];\nmov.b32 %r1063, 64;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r39], [%rd174, {%r1063, %r54, %r1065, %r53}], [%r1014];\nadd.s32 %r1394, %r1394, 1;\n$L__BB1_18:\nsetp.lt.s32 %p280, %r59, 1;\n"
    "@%p280 bra $L__BB1_22;\nsetp.eq.s32 %p281, %r1395, 0;\n@%p281 bra $L__BB1_21;\nnot.b32 %r1070, %r1395;\nand.b32 %r1069, %r1070, 1;\n{\n.reg .pred p;\nL_W_30:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r9], %r1069, 10000000;\n@!p bra L_W_30;\n}\n$L__BB1_21:\nadd.s32 %r1082, %r57, %r38;\nmov.b32 %r1072, 32768;\n"
    "mbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1016], %r1072;\nmov.b32 %r1074, 0;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r3], [%rd174, {%r1074, %r54, %r1082, %r53}], [%r1016];\nmov.b32 %r1080, 64;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r40], [%rd174, {%r1080, %r54, %r1082, %r53}], [%r1016];\nadd.s32 %r1395, %r1395, 1;\n$L__BB1_22:\nand.b32 %r65, %r60, 3;\n"
    "setp.lt.u32 %p282, %r60, 4;\nmov.b32 %r1388, 0;\n@%p282 bra $L__BB1_42;\nand.b32 %r1088, %r60, 2147483644;\nneg.s32 %r1377, %r1088;\nmov.b32 %r1376, 256;\nmov.u32 %r1375, %r41;\n$L__BB1_24:\nmov.u32 %r74, %r1396;\n"
    "shl.b32 %r1091, %r1397, 3;\nadd.s32 %r1090, %r1091, %r10;\nmapa.shared::cluster.u32 %r1089, %r1090, 0;\nsetp.lt.u32 %p283, %r74, 6;\n@%p283 bra $L__BB1_26;\nadd.s32 %r1092, %r1090, 48;\nxor.b32 %r1093, %r1399, 1;\n{\n"
    ".reg .pred p;\nL_W_31:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r1092], %r1093, 10000000;\n@!p bra L_W_31;\n}\n$L__BB1_26:\nmov.b32 %r1095, 16384;\n"
    "mbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1089], %r1095;\nshl.b32 %r1110, %r1397, 14;\nadd.s32 %r1096, %r1110, %r4;\nmov.b32 %r1097, 0;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1096], [%rd190, {%r1097, %r55, %r1375, %r53}], [%r1089];\nadd.s32 %r1102, %r1096, 8192;\nmov.b32 %r1103, 64;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1102], [%rd190, {%r1103, %r55, %r1375, %r53}], [%r1089];\nshl.b32 %r1111, %r1398, 3;\nadd.s32 %r1109, %r1111, %r12;\n"
    "mapa.shared::cluster.u32 %r1108, %r1109, 0;\nsetp.lt.u32 %p284, %r74, 4;\n@%p284 bra $L__BB1_28;\nadd.s32 %r1112, %r1109, 32;\nxor.b32 %r1113, %r1400, 1;\n{\n.reg .pred p;\nL_W_32:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1112], %r1113, 10000000;\n@!p bra L_W_32;\n}\n$L__BB1_28:\nmov.b32 %r1115, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1108], %r1115;\n"
    "shl.b32 %r1124, %r1398, 14;\nadd.s32 %r1116, %r1124, %r5;\nadd.s32 %r1119, %r1376, -256;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1116], [%rd191, {%r41, %r55, %r1119, %r53}], [%r1108];\nadd.s32 %r1125, %r1397, 1;\nsetp.eq.s32 %p285, %r1125, 6;\n"
    "selp.b32 %r79, 0, %r1125, %p285;\nselp.u32 %r1126, 1, 0, %p285;\nxor.b32 %r80, %r1399, %r1126;\nadd.s32 %r1127, %r1398, 1;\nsetp.eq.s32 %p286, %r1127, 4;\nselp.b32 %r81, 0, %r1127, %p286;\nselp.u32 %r1128, 1, 0, %p286;\n"
    "xor.b32 %r82, %r1400, %r1128;\nadd.s32 %r83, %r74, 1;\nshl.b32 %r1129, %r79, 3;\nadd.s32 %r1123, %r1129, %r10;\nmapa.shared::cluster.u32 %r1122, %r1123, 0;\nsetp.lt.u32 %p287, %r83, 6;\n@%p287 bra $L__BB1_30;\n"
    "add.s32 %r1130, %r1123, 48;\nxor.b32 %r1131, %r80, 1;\n{\n.reg .pred p;\nL_W_33:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r1130], %r1131, 10000000;\n@!p bra L_W_33;\n}\n$L__BB1_30:\nmov.b32 %r1133, 16384;\n"
    "mbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1122], %r1133;\nshl.b32 %r1148, %r79, 14;\nadd.s32 %r1134, %r1148, %r4;\nadd.s32 %r1143, %r1375, 128;\nmov.b32 %r1135, 0;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1134], [%rd190, {%r1135, %r55, %r1143, %r53}], [%r1122];\nadd.s32 %r1140, %r1134, 8192;\nmov.b32 %r1141, 64;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1140], [%rd190, {%r1141, %r55, %r1143, %r53}], [%r1122];\nshl.b32 %r1149, %r81, 3;\nadd.s32 %r1147, %r1149, %r12;\n"
    "mapa.shared::cluster.u32 %r1146, %r1147, 0;\nsetp.lt.u32 %p288, %r83, 4;\n@%p288 bra $L__BB1_32;\nadd.s32 %r1150, %r1147, 32;\nxor.b32 %r1151, %r82, 1;\n{\n.reg .pred p;\nL_W_34:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1150], %r1151, 10000000;\n@!p bra L_W_34;\n}\n$L__BB1_32:\nmov.b32 %r1153, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1146], %r1153;\n"
    "shl.b32 %r1162, %r81, 14;\nadd.s32 %r1154, %r1162, %r5;\nadd.s32 %r1157, %r1376, -128;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1154], [%rd191, {%r41, %r55, %r1157, %r53}], [%r1146];\nadd.s32 %r1163, %r79, 1;\nsetp.eq.s32 %p289, %r1163, 6;\n"
    "selp.b32 %r88, 0, %r1163, %p289;\nselp.u32 %r1164, 1, 0, %p289;\nxor.b32 %r89, %r80, %r1164;\nadd.s32 %r1165, %r81, 1;\nsetp.eq.s32 %p290, %r1165, 4;\nselp.b32 %r90, 0, %r1165, %p290;\nselp.u32 %r1166, 1, 0, %p290;\n"
    "xor.b32 %r91, %r82, %r1166;\nshl.b32 %r1167, %r88, 3;\nadd.s32 %r1161, %r1167, %r10;\nmapa.shared::cluster.u32 %r1160, %r1161, 0;\nadd.s32 %r94, %r83, 1;\nsetp.lt.u32 %p291, %r94, 6;\n@%p291 bra $L__BB1_34;\n"
    "add.s32 %r1168, %r1161, 48;\nxor.b32 %r1169, %r89, 1;\n{\n.reg .pred p;\nL_W_35:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r1168], %r1169, 10000000;\n@!p bra L_W_35;\n}\n$L__BB1_34:\nmov.b32 %r1171, 16384;\n"
    "mbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1160], %r1171;\nshl.b32 %r1186, %r88, 14;\nadd.s32 %r1172, %r1186, %r4;\nadd.s32 %r1181, %r1375, 256;\nmov.b32 %r1173, 0;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1172], [%rd190, {%r1173, %r55, %r1181, %r53}], [%r1160];\nadd.s32 %r1178, %r1172, 8192;\nmov.b32 %r1179, 64;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1178], [%rd190, {%r1179, %r55, %r1181, %r53}], [%r1160];\nshl.b32 %r1187, %r90, 3;\nadd.s32 %r1185, %r1187, %r12;\n"
    "mapa.shared::cluster.u32 %r1184, %r1185, 0;\nsetp.lt.u32 %p292, %r94, 4;\n@%p292 bra $L__BB1_36;\nadd.s32 %r1188, %r1185, 32;\nxor.b32 %r1189, %r91, 1;\n{\n.reg .pred p;\nL_W_36:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1188], %r1189, 10000000;\n@!p bra L_W_36;\n}\n$L__BB1_36:\nmov.b32 %r1191, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1184], %r1191;\n"
    "shl.b32 %r1200, %r90, 14;\nadd.s32 %r1192, %r1200, %r5;\ncp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1192], [%rd191, {%r41, %r55, %r1376, %r53}], [%r1184];\n"
    "add.s32 %r1201, %r88, 1;\nsetp.eq.s32 %p293, %r1201, 6;\nselp.b32 %r97, 0, %r1201, %p293;\nselp.u32 %r1202, 1, 0, %p293;\nxor.b32 %r98, %r89, %r1202;\nadd.s32 %r1203, %r90, 1;\nsetp.eq.s32 %p294, %r1203, 4;\n"
    "selp.b32 %r99, 0, %r1203, %p294;\nselp.u32 %r1204, 1, 0, %p294;\nxor.b32 %r100, %r91, %r1204;\nshl.b32 %r1205, %r97, 3;\nadd.s32 %r1199, %r1205, %r10;\nmapa.shared::cluster.u32 %r1198, %r1199, 0;\n"
    "add.s32 %r103, %r94, 1;\nsetp.lt.u32 %p295, %r103, 6;\n@%p295 bra $L__BB1_38;\nadd.s32 %r1206, %r1199, 48;\nxor.b32 %r1207, %r98, 1;\n{\n.reg .pred p;\nL_W_37:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1206], %r1207, 10000000;\n@!p bra L_W_37;\n}\n$L__BB1_38:\nmov.b32 %r1209, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1198], %r1209;\n"
    "shl.b32 %r1224, %r97, 14;\nadd.s32 %r1210, %r1224, %r4;\nadd.s32 %r1219, %r1375, 384;\nmov.b32 %r1211, 0;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1210], [%rd190, {%r1211, %r55, %r1219, %r53}], [%r1198];\nadd.s32 %r1216, %r1210, 8192;\nmov.b32 %r1217, 64;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1216], [%rd190, {%r1217, %r55, %r1219, %r53}], [%r1198];\nshl.b32 %r1225, %r99, 3;\nadd.s32 %r1223, %r1225, %r12;\n"
    "mapa.shared::cluster.u32 %r1222, %r1223, 0;\nsetp.lt.u32 %p296, %r103, 4;\n@%p296 bra $L__BB1_40;\nadd.s32 %r1226, %r1223, 32;\nxor.b32 %r1227, %r100, 1;\n{\n.reg .pred p;\nL_W_38:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1226], %r1227, 10000000;\n@!p bra L_W_38;\n}\n$L__BB1_40:\nmov.b32 %r1229, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1222], %r1229;\n"
    "shl.b32 %r1236, %r99, 14;\nadd.s32 %r1230, %r1236, %r5;\nadd.s32 %r1233, %r1376, 128;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1230], [%rd191, {%r41, %r55, %r1233, %r53}], [%r1222];\nadd.s32 %r1237, %r97, 1;\nsetp.eq.s32 %p297, %r1237, 6;\n"
    "selp.b32 %r1397, 0, %r1237, %p297;\nselp.u32 %r1238, 1, 0, %p297;\nxor.b32 %r1399, %r98, %r1238;\nadd.s32 %r1239, %r99, 1;\nsetp.eq.s32 %p298, %r1239, 4;\nselp.b32 %r1398, 0, %r1239, %p298;\n"
    "selp.u32 %r1240, 1, 0, %p298;\nxor.b32 %r1400, %r100, %r1240;\nadd.s32 %r1377, %r1377, 4;\nadd.s32 %r1376, %r1376, 512;\nadd.s32 %r1375, %r1375, 512;\nsetp.ne.s32 %p299, %r1377, 0;\nadd.s32 %r1396, %r103, 1;\n"
    "@%p299 bra $L__BB1_24;\nadd.s32 %r1396, %r74, 4;\nshl.b32 %r1241, %r60, 7;\nand.b32 %r1388, %r1241, -512;\n$L__BB1_42:\nmov.u32 %r126, %r1396;\nsetp.eq.s32 %p300, %r65, 0;\n@%p300 bra $L__BB1_58;\n"
    "shl.b32 %r1244, %r1397, 3;\nadd.s32 %r1243, %r1244, %r10;\nmapa.shared::cluster.u32 %r1242, %r1243, 0;\nsetp.lt.u32 %p301, %r126, 6;\n@%p301 bra $L__BB1_45;\nadd.s32 %r1245, %r1243, 48;\nxor.b32 %r1246, %r1399, 1;\n{\n"
    ".reg .pred p;\nL_W_39:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r1245], %r1246, 10000000;\n@!p bra L_W_39;\n}\n$L__BB1_45:\nmov.b32 %r1248, 16384;\n"
    "mbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1242], %r1248;\nshl.b32 %r1263, %r1397, 14;\nadd.s32 %r1249, %r1263, %r4;\nadd.s32 %r1258, %r1388, %r41;\nmov.b32 %r1250, 0;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1249], [%rd190, {%r1250, %r55, %r1258, %r53}], [%r1242];\nadd.s32 %r1255, %r1249, 8192;\nmov.b32 %r1256, 64;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1255], [%rd190, {%r1256, %r55, %r1258, %r53}], [%r1242];\nshl.b32 %r1264, %r1398, 3;\nadd.s32 %r1262, %r1264, %r12;\n"
    "mapa.shared::cluster.u32 %r1261, %r1262, 0;\nsetp.lt.u32 %p302, %r126, 4;\n@%p302 bra $L__BB1_47;\nadd.s32 %r1265, %r1262, 32;\nxor.b32 %r1266, %r1400, 1;\n{\n.reg .pred p;\nL_W_40:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1265], %r1266, 10000000;\n@!p bra L_W_40;\n}\n$L__BB1_47:\nmov.b32 %r1268, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1261], %r1268;\n"
    "shl.b32 %r1275, %r1398, 14;\nadd.s32 %r1269, %r1275, %r5;\ncp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1269], [%rd191, {%r41, %r55, %r1388, %r53}], [%r1261];\n"
    "add.s32 %r1276, %r1397, 1;\nsetp.eq.s32 %p303, %r1276, 6;\nselp.b32 %r1397, 0, %r1276, %p303;\nselp.u32 %r1277, 1, 0, %p303;\nxor.b32 %r1399, %r1399, %r1277;\nadd.s32 %r1278, %r1398, 1;\nsetp.eq.s32 %p304, %r1278, 4;\n"
    "selp.b32 %r1398, 0, %r1278, %p304;\nselp.u32 %r1279, 1, 0, %p304;\nxor.b32 %r1400, %r1400, %r1279;\nadd.s32 %r1396, %r126, 1;\nsetp.eq.s32 %p305, %r65, 1;\n@%p305 bra $L__BB1_58;\nshl.b32 %r1282, %r1397, 3;\n"
    "add.s32 %r1281, %r1282, %r10;\nmapa.shared::cluster.u32 %r1280, %r1281, 0;\nsetp.lt.u32 %p306, %r1396, 6;\n@%p306 bra $L__BB1_50;\nadd.s32 %r1283, %r1281, 48;\nxor.b32 %r1284, %r1399, 1;\n{\n.reg .pred p;\nL_W_41:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1283], %r1284, 10000000;\n@!p bra L_W_41;\n}\n$L__BB1_50:\nmov.b32 %r1286, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1280], %r1286;\n"
    "shl.b32 %r1301, %r1397, 14;\nadd.s32 %r1287, %r1301, %r4;\nadd.s32 %r1296, %r1258, 128;\nmov.b32 %r1288, 0;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1287], [%rd190, {%r1288, %r55, %r1296, %r53}], [%r1280];\nadd.s32 %r1293, %r1287, 8192;\nmov.b32 %r1294, 64;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1293], [%rd190, {%r1294, %r55, %r1296, %r53}], [%r1280];\nshl.b32 %r1302, %r1398, 3;\nadd.s32 %r1300, %r1302, %r12;\n"
    "mapa.shared::cluster.u32 %r1299, %r1300, 0;\nsetp.lt.u32 %p307, %r1396, 4;\n@%p307 bra $L__BB1_52;\nadd.s32 %r1303, %r1300, 32;\nxor.b32 %r1304, %r1400, 1;\n{\n.reg .pred p;\nL_W_42:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1303], %r1304, 10000000;\n@!p bra L_W_42;\n}\n$L__BB1_52:\nmov.b32 %r1306, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1299], %r1306;\n"
    "shl.b32 %r1313, %r1398, 14;\nadd.s32 %r1307, %r1313, %r5;\nadd.s32 %r1310, %r1388, 128;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1307], [%rd191, {%r41, %r55, %r1310, %r53}], [%r1299];\nadd.s32 %r1314, %r1397, 1;\nsetp.eq.s32 %p308, %r1314, 6;\n"
    "selp.b32 %r1397, 0, %r1314, %p308;\nselp.u32 %r1315, 1, 0, %p308;\nxor.b32 %r1399, %r1399, %r1315;\nadd.s32 %r1316, %r1398, 1;\nsetp.eq.s32 %p309, %r1316, 4;\nselp.b32 %r1398, 0, %r1316, %p309;\n"
    "selp.u32 %r1317, 1, 0, %p309;\nxor.b32 %r1400, %r1400, %r1317;\nadd.s32 %r1396, %r126, 2;\nsetp.eq.s32 %p310, %r65, 2;\n@%p310 bra $L__BB1_58;\nshl.b32 %r1320, %r1397, 3;\nadd.s32 %r1319, %r1320, %r10;\n"
    "mapa.shared::cluster.u32 %r1318, %r1319, 0;\nsetp.lt.u32 %p311, %r1396, 6;\n@%p311 bra $L__BB1_55;\nadd.s32 %r1321, %r1319, 48;\nxor.b32 %r1322, %r1399, 1;\n{\n.reg .pred p;\nL_W_43:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1321], %r1322, 10000000;\n@!p bra L_W_43;\n}\n$L__BB1_55:\nmov.b32 %r1324, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1318], %r1324;\n"
    "shl.b32 %r1339, %r1397, 14;\nadd.s32 %r1325, %r1339, %r4;\nadd.s32 %r1334, %r1258, 256;\nmov.b32 %r1326, 0;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1325], [%rd190, {%r1326, %r55, %r1334, %r53}], [%r1318];\nadd.s32 %r1331, %r1325, 8192;\nmov.b32 %r1332, 64;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1331], [%rd190, {%r1332, %r55, %r1334, %r53}], [%r1318];\nshl.b32 %r1340, %r1398, 3;\nadd.s32 %r1338, %r1340, %r12;\n"
    "mapa.shared::cluster.u32 %r1337, %r1338, 0;\nsetp.lt.u32 %p312, %r1396, 4;\n@%p312 bra $L__BB1_57;\nadd.s32 %r1341, %r1338, 32;\nxor.b32 %r1342, %r1400, 1;\n{\n.reg .pred p;\nL_W_44:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1341], %r1342, 10000000;\n@!p bra L_W_44;\n}\n$L__BB1_57:\nmov.b32 %r1344, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1337], %r1344;\n"
    "shl.b32 %r1351, %r1398, 14;\nadd.s32 %r1345, %r1351, %r5;\nadd.s32 %r1348, %r1388, 256;\n"
    "cp.async.bulk.tensor.4d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1345], [%rd191, {%r41, %r55, %r1348, %r53}], [%r1337];\nadd.s32 %r1352, %r1397, 1;\nsetp.eq.s32 %p313, %r1352, 6;\n"
    "selp.b32 %r1397, 0, %r1352, %p313;\nselp.u32 %r1353, 1, 0, %p313;\nxor.b32 %r1399, %r1399, %r1353;\nadd.s32 %r1354, %r1398, 1;\nsetp.eq.s32 %p314, %r1354, 4;\nselp.b32 %r1398, 0, %r1354, %p314;\n"
    "selp.u32 %r1355, 1, 0, %p314;\nxor.b32 %r1400, %r1400, %r1355;\nadd.s32 %r1396, %r126, 3;\n$L__BB1_58:\nadd.s32 %r1364, %r1364, 1;\nsetp.eq.s32 %p315, %r1364, %r34;\n@%p315 bra $L__BB1_108;\nbra.uni $L__BB1_10;\n"
    "$L__BB1_59:\nsetp.ne.s32 %p212, %r281, 0;\n@%p212 bra $L__BB1_108;\n{\n.reg .pred p; .reg .u32 d; elect.sync d|p, 0xffffffff; selp.u32 %r781, 1, 0, p;\n}\nsetp.eq.s32 %p213, %r781, 0;\nsetp.lt.s32 %p214, %r34, 1;\n"
    "or.pred %p215, %p213, %p214;\n@%p215 bra $L__BB1_108;\nsetp.ne.s32 %p216, %r280, 0;\nsetp.gt.s32 %p217, %r29, %r32;\nsetp.lt.s32 %p218, %r27, 9;\nsetp.gt.u32 %p219, %r31, 15;\nshr.u32 %r785, %r31, 2;\n"
    "add.s32 %r786, %r785, -2;\nselp.b32 %r787, %r786, 0, %p219;\nselp.b32 %r788, %r787, 0, %p218;\nselp.b32 %r789, %r788, 0, %p217;\nselp.b32 %r163, %r789, 0, %p216;\nadd.s32 %r164, %r26, 256;\nshr.u32 %r790, %r1, 4;\n"
    "and.b32 %r791, %r790, 16320;\ncvt.u64.u32 %rd85, %r791;\nor.b64 %rd8, %rd85, 4611756662049538048;\nadd.s32 %r165, %r26, 384;\nshr.u32 %r792, %r3, 4;\nand.b32 %r793, %r792, 16320;\ncvt.u64.u32 %rd86, %r793;\n"
    "or.b64 %rd9, %rd86, 4611756662049538048;\nadd.s32 %r166, %r26, 128;\nor.b64 %rd10, %rd85, 4611756662049538050;\nor.b64 %rd11, %rd85, 4611756662049538052;\nor.b64 %rd12, %rd85, 4611756662049538054;\n"
    "add.s64 %rd13, %rd85, 4611756662049539072;\nadd.s64 %rd14, %rd85, 4611756662049539074;\nadd.s64 %rd15, %rd85, 4611756662049539076;\nadd.s64 %rd16, %rd85, 4611756662049539078;\nor.b64 %rd17, %rd86, 4611756662049538050;\n"
    "or.b64 %rd18, %rd86, 4611756662049538052;\nor.b64 %rd19, %rd86, 4611756662049538054;\nadd.s64 %rd20, %rd86, 4611756662049539072;\nadd.s64 %rd21, %rd86, 4611756662049539074;\nadd.s64 %rd22, %rd86, 4611756662049539076;\n"
    "add.s64 %rd23, %rd86, 4611756662049539078;\nadd.s32 %r167, %r26, 264;\nadd.s32 %r168, %r26, 272;\nadd.s32 %r169, %r26, 280;\nadd.s32 %r170, %r26, 288;\nadd.s32 %r171, %r26, 296;\nadd.s32 %r172, %r26, 304;\n"
    "add.s32 %r173, %r26, 312;\nadd.s32 %r174, %r26, 392;\nadd.s32 %r175, %r26, 400;\nadd.s32 %r176, %r26, 408;\nadd.s32 %r177, %r26, 416;\nadd.s32 %r178, %r26, 424;\nadd.s32 %r179, %r26, 432;\nadd.s32 %r180, %r26, 440;\n"
    "mov.b32 %r1401, 0;\nmov.u32 %r1402, %r1401;\nmov.u32 %r1403, %r1401;\nmov.u32 %r1404, %r1401;\nmov.u32 %r1405, %r1401;\nmov.u32 %r1419, %r1401;\nmov.u32 %r1418, %r1401;\nmov.u32 %r1408, %r1401;\nmov.u32 %r1409, %r1401;\n"
    "$L__BB1_62:\nsetp.lt.s32 %p220, %r163, 1;\nmov.u32 %r1410, %r33;\n@%p220 bra $L__BB1_64;\nshr.u32 %r794, %r1401, 1;\nmad.lo.s32 %r795, %r794, %r163, %r33;\nrem.u32 %r1410, %r795, %r32;\n$L__BB1_64:\n"
    "setp.ne.s32 %p221, %r280, 0;\nand.b32 %r796, %r1401, 1;\nsetp.eq.b32 %p222, %r796, 1;\nnot.b32 %r797, %r1410;\nadd.s32 %r798, %r32, %r797;\nselp.b32 %r799, %r798, %r1410, %p222;\nselp.b32 %r800, %r799, %r1410, %p221;\n"
    "mad.lo.s32 %r192, %r1401, %r32, %r800;\nsetp.ge.s32 %p223, %r192, %r30;\n@%p223 bra $L__BB1_107;\nsetp.eq.s32 %p224, %r280, 0;\ndiv.s32 %r801, %r192, %r29;\nnot.b32 %r802, %r801;\nadd.s32 %r803, %r27, %r802;\n"
    "selp.b32 %r804, %r801, %r803, %p224;\nshl.b32 %r805, %r804, 9;\nor.b32 %r806, %r805, 256;\nsetp.lt.s32 %p225, %r806, %r278;\nmin.s32 %r807, %r806, %r278;\nadd.s32 %r808, %r805, 512;\nmin.s32 %r809, %r808, %r278;\n"
    "setp.lt.s32 %p226, %r805, %r278;\nmin.s32 %r810, %r807, %r279;\nselp.b32 %r811, %r279, %r810, %p224;\nmin.s32 %r812, %r809, %r279;\nselp.b32 %r813, %r279, %r812, %p224;\nadd.s32 %r814, %r811, 127;\n"
    "shr.s32 %r815, %r814, 7;\nselp.b32 %r193, %r815, 0, %p226;\nadd.s32 %r816, %r813, 127;\nshr.s32 %r817, %r816, 7;\nselp.b32 %r194, %r817, 0, %p225;\nmax.s32 %r195, %r194, %r193;\nsetp.lt.s32 %p227, %r195, 1;\n"
    "@%p227 bra $L__BB1_107;\nsetp.lt.s32 %p228, %r193, 1;\n@%p228 bra $L__BB1_68;\nand.b32 %r819, %r1409, 1;\n{\n.reg .pred p;\nL_W_45:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r6], %r819, 10000000;\n@!p bra L_W_45;\n"
    "}\n$L__BB1_68:\nsetp.lt.s32 %p229, %r194, 1;\n@%p229 bra $L__BB1_70;\nand.b32 %r821, %r1408, 1;\n{\n.reg .pred p;\nL_W_46:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r8], %r821, 10000000;\n@!p bra L_W_46;\n}\n"
    "$L__BB1_70:\nsetp.lt.s32 %p230, %r193, 1;\nshl.b32 %r824, %r1405, 3;\nadd.s32 %r822, %r824, %r10;\n{\n.reg .pred p;\nL_W_47:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r822], %r1403, 10000000;\n@!p bra L_W_47;\n}\n"
    "@%p230 bra $L__BB1_73;\nshl.b32 %r842, %r1405, 14;\nadd.s32 %r843, %r842, %r4;\nshr.u32 %r844, %r843, 4;\nand.b32 %r845, %r844, 16320;\ncvt.u64.u32 %rd103, %r845;\nor.b64 %rd88, %rd103, 4611756662049538048;\n"
    "mov.b32 %r840, 270533776;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd8, %rd88, %r840, 0;\nor.b64 %rd90, %rd103, 4611756662049538050;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd10, %rd90, %r840, 1;\n"
    "or.b64 %rd92, %rd103, 4611756662049538052;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd11, %rd92, %r840, 1;\nor.b64 %rd94, %rd103, 4611756662049538054;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r164], %rd12, %rd94, %r840, 1;\nadd.s64 %rd96, %rd103, 4611756662049538560;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd13, %rd96, %r840, 1;\n"
    "add.s64 %rd98, %rd103, 4611756662049538562;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd14, %rd98, %r840, 1;\nadd.s64 %rd100, %rd103, 4611756662049538564;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r164], %rd15, %rd100, %r840, 1;\nadd.s64 %rd102, %rd103, 4611756662049538566;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd16, %rd102, %r840, 1;\nmov.b16 %rs1, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r14], %rs1;\nsetp.ne.s32 %p231, %r193, 1;\n@%p231 bra $L__BB1_73;\nmov.b16 %rs2, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r7], %rs2;\n$L__BB1_73:\nsetp.lt.s32 %p232, %r194, 1;\n@%p232 bra $L__BB1_76;\nshl.b32 %r864, %r1405, 14;\n"
    "add.s32 %r865, %r864, %r4;\nshr.u32 %r866, %r865, 4;\nand.b32 %r867, %r866, 16320;\ncvt.u64.u32 %rd120, %r867;\nor.b64 %rd105, %rd120, 4611756662049538048;\nmov.b32 %r862, 270533776;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r165], %rd9, %rd105, %r862, 0;\nor.b64 %rd107, %rd120, 4611756662049538050;\ntcgen05.mma.cta_group::2.kind::f16 [%r165], %rd17, %rd107, %r862, 1;\n"
    "or.b64 %rd109, %rd120, 4611756662049538052;\ntcgen05.mma.cta_group::2.kind::f16 [%r165], %rd18, %rd109, %r862, 1;\nor.b64 %rd111, %rd120, 4611756662049538054;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r165], %rd19, %rd111, %r862, 1;\nadd.s64 %rd113, %rd120, 4611756662049538560;\ntcgen05.mma.cta_group::2.kind::f16 [%r165], %rd20, %rd113, %r862, 1;\n"
    "add.s64 %rd115, %rd120, 4611756662049538562;\ntcgen05.mma.cta_group::2.kind::f16 [%r165], %rd21, %rd115, %r862, 1;\nadd.s64 %rd117, %rd120, 4611756662049538564;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r165], %rd22, %rd117, %r862, 1;\nadd.s64 %rd119, %rd120, 4611756662049538566;\ntcgen05.mma.cta_group::2.kind::f16 [%r165], %rd23, %rd119, %r862, 1;\nmov.b16 %rs3, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r15], %rs3;\nsetp.ne.s32 %p233, %r194, 1;\n@%p233 bra $L__BB1_76;\nmov.b16 %rs4, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r9], %rs4;\n$L__BB1_76:\nadd.s32 %r869, %r822, 48;\nmov.b16 %rs5, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r869], %rs5;\nadd.s32 %r871, %r1405, 1;\nsetp.eq.s32 %p234, %r871, 6;\nselp.b32 %r1405, 0, %r871, %p234;\n"
    "selp.u32 %r872, 1, 0, %p234;\nxor.b32 %r1403, %r1403, %r872;\nnot.b32 %r873, %r1409;\nand.b32 %r199, %r873, 1;\nadd.s32 %r200, %r193, -1;\nadd.s32 %r201, %r193, -2;\nnot.b32 %r874, %r1408;\nand.b32 %r202, %r874, 1;\n"
    "add.s32 %r203, %r194, -1;\nadd.s32 %r204, %r194, -2;\nmov.b32 %r1411, 0;\n$L__BB1_77:\nadd.s32 %r212, %r1411, 1;\nsetp.ge.s32 %p236, %r1411, %r193;\nmov.pred %p317, -1;\n@%p236 bra $L__BB1_88;\n"
    "setp.eq.s32 %p237, %r1409, 0;\nsetp.ne.s32 %p238, %r1411, 0;\nor.pred %p239, %p237, %p238;\n@%p239 bra $L__BB1_80;\n{\n.reg .pred p;\nL_W_48:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r20], %r199, 10000000;\n"
    "@!p bra L_W_48;\n}\ntcgen05.fence::after_thread_sync;\n$L__BB1_80:\nsetp.ne.s32 %p240, %r1411, 0;\nand.b32 %r878, %r1418, 1;\n{\n.reg .pred p;\nL_W_49:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r16], %r878, 10000000;\n@!p bra L_W_49;\n}\ntcgen05.fence::after_thread_sync;\nshl.b32 %r881, %r1404, 3;\nadd.s32 %r879, %r881, %r12;\n{\n.reg .pred p;\nL_W_50:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r879], %r1402, 10000000;\n@!p bra L_W_50;\n}\nshl.b32 %r882, %r1404, 14;\nadd.s32 %r883, %r882, %r5;\nshr.u32 %r884, %r883, 4;\nand.b32 %r885, %r884, 16320;\n"
    "cvt.u64.u32 %rd24, %r885;\nor.b64 %rd25, %rd24, 4611756662116581376;\n@%p240 bra $L__BB1_82;\nmov.b32 %r891, 270599312;\ntcgen05.mma.cta_group::2.kind::f16 [%r26], [%r164], %rd25, %r891, 0;\nbra.uni $L__BB1_83;\n"
    "$L__BB1_82:\nmov.b32 %r888, 270599312;\ntcgen05.mma.cta_group::2.kind::f16 [%r26], [%r164], %rd25, %r888, 1;\n$L__BB1_83:\nadd.s64 %rd123, %rd24, 4611756662116581504;\nmov.b32 %r912, 270599312;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r26], [%r167], %rd123, %r912, 1;\nadd.s64 %rd124, %rd24, 4611756662116581632;\ntcgen05.mma.cta_group::2.kind::f16 [%r26], [%r168], %rd124, %r912, 1;\n"
    "add.s64 %rd125, %rd24, 4611756662116581760;\ntcgen05.mma.cta_group::2.kind::f16 [%r26], [%r169], %rd125, %r912, 1;\nadd.s64 %rd126, %rd24, 4611756662116581888;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r26], [%r170], %rd126, %r912, 1;\nadd.s64 %rd127, %rd24, 4611756662116582016;\ntcgen05.mma.cta_group::2.kind::f16 [%r26], [%r171], %rd127, %r912, 1;\n"
    "add.s64 %rd128, %rd24, 4611756662116582144;\ntcgen05.mma.cta_group::2.kind::f16 [%r26], [%r172], %rd128, %r912, 1;\nadd.s64 %rd129, %rd24, 4611756662116582272;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r26], [%r173], %rd129, %r912, 1;\nsetp.ne.s32 %p241, %r1411, %r200;\n@%p241 bra $L__BB1_85;\nmov.b16 %rs6, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r18], %rs6;\n$L__BB1_85:\nadd.s32 %r1418, %r1418, 1;\nsetp.ge.s32 %p243, %r212, %r193;\n@%p243 bra $L__BB1_88;\n"
    "shl.b32 %r933, %r1405, 3;\nadd.s32 %r914, %r933, %r10;\n{\n.reg .pred p;\nL_W_51:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r914], %r1403, 10000000;\n@!p bra L_W_51;\n}\nshl.b32 %r934, %r1405, 14;\n"
    "add.s32 %r935, %r934, %r4;\nshr.u32 %r936, %r935, 4;\nand.b32 %r937, %r936, 16320;\ncvt.u64.u32 %rd146, %r937;\nor.b64 %rd131, %rd146, 4611756662049538048;\nmov.b32 %r931, 270533776;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r164], %rd8, %rd131, %r931, 0;\nor.b64 %rd133, %rd146, 4611756662049538050;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd10, %rd133, %r931, 1;\n"
    "or.b64 %rd135, %rd146, 4611756662049538052;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd11, %rd135, %r931, 1;\nor.b64 %rd137, %rd146, 4611756662049538054;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r164], %rd12, %rd137, %r931, 1;\nadd.s64 %rd139, %rd146, 4611756662049538560;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd13, %rd139, %r931, 1;\n"
    "add.s64 %rd141, %rd146, 4611756662049538562;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd14, %rd141, %r931, 1;\nadd.s64 %rd143, %rd146, 4611756662049538564;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r164], %rd15, %rd143, %r931, 1;\nadd.s64 %rd145, %rd146, 4611756662049538566;\ntcgen05.mma.cta_group::2.kind::f16 [%r164], %rd16, %rd145, %r931, 1;\nmov.b16 %rs7, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r14], %rs7;\nsetp.ne.s32 %p245, %r1411, %r201;\nmov.pred %p317, 0;\n@%p245 bra $L__BB1_88;\nmov.b16 %rs8, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r7], %rs8;\n$L__BB1_88:\nsetp.ge.s32 %p247, %r1411, %r194;\n@%p247 bra $L__BB1_103;\nsetp.eq.s32 %p248, %r1408, 0;\n"
    "setp.ne.s32 %p249, %r1411, 0;\nor.pred %p250, %p248, %p249;\n@%p250 bra $L__BB1_91;\n{\n.reg .pred p;\nL_W_52:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r21], %r202, 10000000;\n@!p bra L_W_52;\n}\n"
    "tcgen05.fence::after_thread_sync;\n$L__BB1_91:\nsetp.lt.s32 %p251, %r1411, %r193;\nand.b32 %r942, %r1419, 1;\n{\n.reg .pred p;\nL_W_53:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r17], %r942, 10000000;\n"
    "@!p bra L_W_53;\n}\ntcgen05.fence::after_thread_sync;\n@%p251 bra $L__BB1_93;\nshl.b32 %r945, %r1404, 3;\nadd.s32 %r943, %r945, %r12;\n{\n.reg .pred p;\nL_W_54:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r943], %r1402, 10000000;\n@!p bra L_W_54;\n}\n$L__BB1_93:\nsetp.ne.s32 %p252, %r1411, 0;\nshl.b32 %r946, %r1404, 14;\nadd.s32 %r947, %r946, %r5;\nshr.u32 %r948, %r947, 4;\n"
    "and.b32 %r949, %r948, 16320;\ncvt.u64.u32 %rd26, %r949;\nor.b64 %rd27, %rd26, 4611756662116581376;\n@%p252 bra $L__BB1_95;\nmov.b32 %r955, 270599312;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r166], [%r165], %rd27, %r955, 0;\nbra.uni $L__BB1_96;\n$L__BB1_95:\nmov.b32 %r952, 270599312;\ntcgen05.mma.cta_group::2.kind::f16 [%r166], [%r165], %rd27, %r952, 1;\n$L__BB1_96:\n"
    "add.s64 %rd149, %rd26, 4611756662116581504;\nmov.b32 %r976, 270599312;\ntcgen05.mma.cta_group::2.kind::f16 [%r166], [%r174], %rd149, %r976, 1;\nadd.s64 %rd150, %rd26, 4611756662116581632;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r166], [%r175], %rd150, %r976, 1;\nadd.s64 %rd151, %rd26, 4611756662116581760;\ntcgen05.mma.cta_group::2.kind::f16 [%r166], [%r176], %rd151, %r976, 1;\n"
    "add.s64 %rd152, %rd26, 4611756662116581888;\ntcgen05.mma.cta_group::2.kind::f16 [%r166], [%r177], %rd152, %r976, 1;\nadd.s64 %rd153, %rd26, 4611756662116582016;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r166], [%r178], %rd153, %r976, 1;\nadd.s64 %rd154, %rd26, 4611756662116582144;\ntcgen05.mma.cta_group::2.kind::f16 [%r166], [%r179], %rd154, %r976, 1;\n"
    "add.s64 %rd155, %rd26, 4611756662116582272;\ntcgen05.mma.cta_group::2.kind::f16 [%r166], [%r180], %rd155, %r976, 1;\nsetp.ne.s32 %p253, %r1411, %r203;\n@%p253 bra $L__BB1_98;\nmov.b16 %rs9, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r19], %rs9;\n$L__BB1_98:\nadd.s32 %r1419, %r1419, 1;\nsetp.ge.s32 %p254, %r212, %r194;\n@%p254 bra $L__BB1_103;\n"
    "not.pred %p255, %p317;\n@%p255 bra $L__BB1_101;\nshl.b32 %r980, %r1405, 3;\nadd.s32 %r978, %r980, %r10;\n{\n.reg .pred p;\nL_W_55:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r978], %r1403, 10000000;\n"
    "@!p bra L_W_55;\n}\n$L__BB1_101:\nshl.b32 %r998, %r1405, 14;\nadd.s32 %r999, %r998, %r4;\nshr.u32 %r1000, %r999, 4;\nand.b32 %r1001, %r1000, 16320;\ncvt.u64.u32 %rd172, %r1001;\n"
    "or.b64 %rd157, %rd172, 4611756662049538048;\nmov.b32 %r996, 270533776;\ntcgen05.mma.cta_group::2.kind::f16 [%r165], %rd9, %rd157, %r996, 0;\nor.b64 %rd159, %rd172, 4611756662049538050;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r165], %rd17, %rd159, %r996, 1;\nor.b64 %rd161, %rd172, 4611756662049538052;\ntcgen05.mma.cta_group::2.kind::f16 [%r165], %rd18, %rd161, %r996, 1;\n"
    "or.b64 %rd163, %rd172, 4611756662049538054;\ntcgen05.mma.cta_group::2.kind::f16 [%r165], %rd19, %rd163, %r996, 1;\nadd.s64 %rd165, %rd172, 4611756662049538560;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r165], %rd20, %rd165, %r996, 1;\nadd.s64 %rd167, %rd172, 4611756662049538562;\ntcgen05.mma.cta_group::2.kind::f16 [%r165], %rd21, %rd167, %r996, 1;\n"
    "add.s64 %rd169, %rd172, 4611756662049538564;\ntcgen05.mma.cta_group::2.kind::f16 [%r165], %rd22, %rd169, %r996, 1;\nadd.s64 %rd171, %rd172, 4611756662049538566;\n"
    "tcgen05.mma.cta_group::2.kind::f16 [%r165], %rd23, %rd171, %r996, 1;\nmov.b16 %rs10, 3;\ntcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r15], %rs10;\n"
    "setp.ne.s32 %p256, %r1411, %r204;\n@%p256 bra $L__BB1_103;\nmov.b16 %rs11, 3;\ntcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r9], %rs11;\n$L__BB1_103:\n"
    "setp.ge.s32 %p257, %r212, %r195;\nshl.b32 %r1004, %r1404, 3;\nadd.s32 %r1003, %r1004, %r13;\nmov.b16 %rs12, 3;\ntcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r1003], %rs12;\n"
    "add.s32 %r1005, %r1404, 1;\nsetp.eq.s32 %p258, %r1005, 4;\nselp.b32 %r1404, 0, %r1005, %p258;\nselp.u32 %r1006, 1, 0, %p258;\nxor.b32 %r1402, %r1402, %r1006;\n@%p257 bra $L__BB1_105;\nshl.b32 %r1008, %r1405, 3;\n"
    "add.s32 %r1007, %r1008, %r11;\nmov.b16 %rs13, 3;\ntcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r1007], %rs13;\nadd.s32 %r1009, %r1405, 1;\nsetp.eq.s32 %p259, %r1009, 6;\n"
    "selp.b32 %r1405, 0, %r1009, %p259;\nselp.u32 %r1010, 1, 0, %p259;\nxor.b32 %r1403, %r1403, %r1010;\n$L__BB1_105:\nsetp.lt.s32 %p260, %r212, %r195;\nmov.u32 %r1411, %r212;\n@%p260 bra $L__BB1_77;\n"
    "setp.gt.s32 %p261, %r194, 0;\nsetp.gt.s32 %p262, %r193, 0;\nselp.u32 %r1011, 1, 0, %p262;\nadd.s32 %r1409, %r1409, %r1011;\nselp.u32 %r1012, 1, 0, %p261;\nadd.s32 %r1408, %r1408, %r1012;\n$L__BB1_107:\n"
    "add.s32 %r1401, %r1401, 1;\nsetp.ne.s32 %p263, %r1401, %r34;\n@%p263 bra $L__BB1_62;\n$L__BB1_108:\nsetp.ne.s32 %p316, %r25, 8;\ntcgen05.fence::before_thread_sync;\nbarrier.cluster.arrive.aligned;\n"
    "barrier.cluster.wait.aligned;\n@%p316 bra $L__BB1_178;\ntcgen05.fence::after_thread_sync;\ntcgen05.dealloc.cta_group::2.sync.aligned.b32 %r26, 512;\nbra.uni $L__BB1_178;\n$L__BB1_110:\n"
    "ld.param.f32 %f4154, [fa4_fwd_cg2_bf16_bshd_d128_param_14];\nsetmaxnreg.inc.sync.aligned.u32 208;\nshl.b32 %r361, %r25, 21;\nand.b32 %r362, %r361, 6291456;\nsetp.lt.u32 %p12, %r24, 128;\nselp.b32 %r363, 0, 128, %p12;\n"
    "add.s32 %r364, %r26, %r363;\nor.b32 %r234, %r364, %r362;\nselp.b32 %r365, 256, 384, %p12;\nadd.s32 %r366, %r26, %r365;\nor.b32 %r235, %r366, %r362;\nselp.b32 %r236, %r14, %r15, %p12;\nselp.b32 %r357, %r16, %r17, %p12;\n"
    "mapa.shared::cluster.u32 %r356, %r357, 0;\nselp.b32 %r238, %r18, %r19, %p12;\nselp.b32 %r359, %r20, %r21, %p12;\nmapa.shared::cluster.u32 %r358, %r359, 0;\nmul.ftz.f32 %f1, %f4154, 0f3FB8AA3B;\n"
    "mov.b32 %r360, 2139095040;\nmov.b32 %f695, %r360;\nneg.ftz.f32 %f2, %f695;\nsetp.lt.s32 %p13, %r34, 1;\n@%p13 bra $L__BB1_177;\nsetp.lt.u32 %p14, %r24, 128;\nsetp.ne.s32 %p15, %r280, 0;\nsetp.gt.s32 %p16, %r29, %r32;\n"
    "setp.lt.s32 %p17, %r27, 9;\nsetp.gt.u32 %p18, %r31, 15;\nshr.u32 %r370, %r31, 2;\nadd.s32 %r371, %r370, -2;\nselp.b32 %r372, %r371, 0, %p18;\nselp.b32 %r373, %r372, 0, %p17;\nselp.b32 %r374, %r373, 0, %p16;\n"
    "selp.b32 %r240, %r374, 0, %p15;\nselp.b32 %r375, 0, 256, %p14;\nshl.b32 %r376, %r281, 7;\nadd.s32 %r241, %r376, %r375;\nmov.b32 %r1430, 0;\ncvt.s64.s32 %rd29, %r278;\nmov.u32 %r1431, %r1430;\nmov.u32 %r1432, %r1430;\n"
    "$L__BB1_112:\nsetp.lt.s32 %p19, %r240, 1;\nmov.u32 %r1433, %r33;\n@%p19 bra $L__BB1_114;\nshr.u32 %r377, %r1430, 1;\nmad.lo.s32 %r378, %r377, %r240, %r33;\nrem.u32 %r1433, %r378, %r32;\n$L__BB1_114:\n"
    "setp.ne.s32 %p20, %r280, 0;\nand.b32 %r379, %r1430, 1;\nsetp.eq.b32 %p21, %r379, 1;\nnot.b32 %r380, %r1433;\nadd.s32 %r381, %r32, %r380;\nselp.b32 %r382, %r381, %r1433, %p21;\nselp.b32 %r383, %r382, %r1433, %p20;\n"
    "mad.lo.s32 %r247, %r1430, %r32, %r383;\nsetp.ge.s32 %p22, %r247, %r30;\n@%p22 bra $L__BB1_176;\nld.param.u32 %r1358, [fa4_fwd_cg2_bf16_bshd_d128_param_10];\nsetp.eq.s32 %p23, %r280, 0;\nsetp.lt.u32 %p24, %r24, 128;\n"
    "div.s32 %r384, %r247, %r29;\nmul.lo.s32 %r385, %r384, %r29;\nsub.s32 %r386, %r247, %r385;\nnot.b32 %r387, %r384;\nadd.s32 %r388, %r27, %r387;\nselp.b32 %r389, %r384, %r388, %p23;\ndiv.s32 %r248, %r386, %r1358;\n"
    "mul.lo.s32 %r390, %r248, %r1358;\nsub.s32 %r249, %r386, %r390;\nshl.b32 %r391, %r389, 9;\nor.b32 %r392, %r391, 256;\nsetp.lt.s32 %p25, %r392, %r278;\nmin.s32 %r393, %r392, %r278;\nadd.s32 %r394, %r391, 512;\n"
    "min.s32 %r395, %r394, %r278;\nsetp.lt.s32 %p26, %r391, %r278;\nmin.s32 %r396, %r393, %r279;\nselp.b32 %r397, %r279, %r396, %p23;\nselp.b32 %r398, %r397, 0, %p26;\nmin.s32 %r399, %r395, %r279;\n"
    "selp.b32 %r400, %r279, %r399, %p23;\nselp.b32 %r401, %r400, 0, %p25;\nselp.b32 %r402, %r398, %r401, %p24;\nadd.s32 %r403, %r402, 127;\nshr.s32 %r250, %r403, 7;\nadd.s32 %r251, %r241, %r391;\nand.b32 %r404, %r24, 127;\n"
    "add.s32 %r252, %r251, %r404;\nsetp.lt.s32 %p27, %r250, 1;\nmov.f32 %f4294, 0f00000000;\nmov.u32 %r1437, %r1432;\nmov.f32 %f4291, %f2;\n@%p27 bra $L__BB1_136;\nsetp.eq.s32 %p28, %r280, 0;\n"
    "setp.ge.s32 %p29, %r252, %r278;\nor.pred %p2, %p28, %p29;\nadd.s32 %r406, %r252, 1;\nmin.s32 %r253, %r406, %r279;\nmov.f32 %f4294, 0f00000000;\nmov.b32 %r1434, 0;\nmov.f32 %f4291, %f2;\n$L__BB1_117:\n"
    "mov.f32 %f4, %f4291;\nadd.s32 %r413, %r251, 128;\nsetp.gt.s32 %p30, %r413, %r278;\nadd.s32 %r414, %r1434, %r1432;\nshl.b32 %r255, %r1434, 7;\nand.b32 %r408, %r414, 1;\n{\n.reg .pred p;\nL_W_56:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r236], %r408, 10000000;\n@!p bra L_W_56;\n}\ntcgen05.fence::after_thread_sync;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4255,%f4256,%f4257,%f4258,%f4259,%f4260,%f4261,%f4262,%f4263,%f4264,%f4265,%f4266,%f4267,%f4268,%f4269,%f4270,%f4271,%f4272,%f4273,%f4274,%f4275,%f4276,%f4277,%f4278,%f4279,%f4280,%f4281,%f4282,%f4283,%f4284,%f4285,%f4286}, [%r235];\n"
    "add.s32 %r410, %r235, 32;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4174,%f4173,%f4172,%f4171,%f4170,%f4169,%f4168,%f4167,%f4166,%f4165,%f4164,%f4163,%f4162,%f4161,%f4160,%f4159,%f4239,%f4240,%f4241,%f4242,%f4243,%f4244,%f4245,%f4246,%f4247,%f4248,%f4249,%f4250,%f4251,%f4252,%f4253,%f4254}, [%r410];\n"
    "add.s32 %r411, %r235, 64;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4206,%f4205,%f4204,%f4203,%f4202,%f4201,%f4200,%f4199,%f4198,%f4197,%f4196,%f4195,%f4194,%f4193,%f4192,%f4191,%f4190,%f4189,%f4188,%f4187,%f4186,%f4185,%f4184,%f4183,%f4182,%f4181,%f4180,%f4179,%f4178,%f4177,%f4176,%f4175}, [%r411];\n"
    "add.s32 %r412, %r235, 96;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4238,%f4237,%f4236,%f4235,%f4234,%f4233,%f4232,%f4231,%f4230,%f4229,%f4228,%f4227,%f4226,%f4225,%f4224,%f4223,%f4222,%f4221,%f4220,%f4219,%f4218,%f4217,%f4216,%f4215,%f4214,%f4213,%f4212,%f4211,%f4210,%f4209,%f4208,%f4207}, [%r412];\n"
    "tcgen05.wait::ld.sync.aligned;\nadd.s32 %r415, %r255, 128;\nsetp.gt.s32 %p31, %r415, %r279;\nor.pred %p32, %p31, %p30;\n@%p32 bra $L__BB1_123;\nsetp.eq.s32 %p35, %r280, 0;\n@%p35 bra $L__BB1_119;\nbra.uni $L__BB1_120;\n"
    "$L__BB1_119:\nsetp.lt.s32 %p39, %r252, %r278;\nmov.b32 %r1436, 0;\nmov.pred %p318, -1;\n@%p39 bra $L__BB1_125;\nbra.uni $L__BB1_124;\n$L__BB1_120:\nsetp.ge.s32 %p36, %r252, %r278;\nadd.s32 %r257, %r255, 127;\n"
    "setp.le.s32 %p318, %r257, %r251;\nmov.b32 %r1436, 0;\n@%p36 bra $L__BB1_124;\nsetp.le.s32 %p37, %r257, %r251;\nmov.u32 %r1435, %r253;\n@%p37 bra $L__BB1_125;\n$L__BB1_122:\nadd.s32 %r418, %r255, 32;\n"
    "add.s32 %r419, %r255, 64;\nadd.s32 %r420, %r255, 96;\nsetp.lt.s32 %p41, %r255, %r1435;\nselp.f32 %f4255, %f4255, %f2, %p41;\nsetp.lt.s32 %p42, %r418, %r1435;\nselp.f32 %f4174, %f4174, %f2, %p42;\n"
    "setp.lt.s32 %p43, %r419, %r1435;\nselp.f32 %f4206, %f4206, %f2, %p43;\nsetp.lt.s32 %p44, %r420, %r1435;\nselp.f32 %f4238, %f4238, %f2, %p44;\nmax.NaN.f32 %f826, %f4, %f4255;\nmax.NaN.f32 %f829, %f2, %f4174;\n"
    "max.NaN.f32 %f832, %f2, %f4206;\nmax.NaN.f32 %f835, %f2, %f4238;\nadd.s32 %r421, %r255, 1;\nsetp.lt.s32 %p45, %r421, %r1435;\nselp.f32 %f4256, %f4256, %f2, %p45;\nadd.s32 %r422, %r255, 33;\n"
    "setp.lt.s32 %p46, %r422, %r1435;\nselp.f32 %f4173, %f4173, %f2, %p46;\nadd.s32 %r423, %r255, 65;\nsetp.lt.s32 %p47, %r423, %r1435;\nselp.f32 %f4205, %f4205, %f2, %p47;\nadd.s32 %r424, %r255, 97;\n"
    "setp.lt.s32 %p48, %r424, %r1435;\nselp.f32 %f4237, %f4237, %f2, %p48;\nmax.NaN.f32 %f838, %f826, %f4256;\nmax.NaN.f32 %f841, %f829, %f4173;\nmax.NaN.f32 %f844, %f832, %f4205;\nmax.NaN.f32 %f847, %f835, %f4237;\n"
    "add.s32 %r425, %r255, 2;\nsetp.lt.s32 %p49, %r425, %r1435;\nselp.f32 %f4257, %f4257, %f2, %p49;\nadd.s32 %r426, %r255, 34;\nsetp.lt.s32 %p50, %r426, %r1435;\nselp.f32 %f4172, %f4172, %f2, %p50;\n"
    "add.s32 %r427, %r255, 66;\nsetp.lt.s32 %p51, %r427, %r1435;\nselp.f32 %f4204, %f4204, %f2, %p51;\nadd.s32 %r428, %r255, 98;\nsetp.lt.s32 %p52, %r428, %r1435;\nselp.f32 %f4236, %f4236, %f2, %p52;\n"
    "max.NaN.f32 %f850, %f838, %f4257;\nmax.NaN.f32 %f853, %f841, %f4172;\nmax.NaN.f32 %f856, %f844, %f4204;\nmax.NaN.f32 %f859, %f847, %f4236;\nadd.s32 %r429, %r255, 3;\nsetp.lt.s32 %p53, %r429, %r1435;\n"
    "selp.f32 %f4258, %f4258, %f2, %p53;\nadd.s32 %r430, %r255, 35;\nsetp.lt.s32 %p54, %r430, %r1435;\nselp.f32 %f4171, %f4171, %f2, %p54;\nadd.s32 %r431, %r255, 67;\nsetp.lt.s32 %p55, %r431, %r1435;\n"
    "selp.f32 %f4203, %f4203, %f2, %p55;\nadd.s32 %r432, %r255, 99;\nsetp.lt.s32 %p56, %r432, %r1435;\nselp.f32 %f4235, %f4235, %f2, %p56;\nmax.NaN.f32 %f862, %f850, %f4258;\nmax.NaN.f32 %f865, %f853, %f4171;\n"
    "max.NaN.f32 %f868, %f856, %f4203;\nmax.NaN.f32 %f871, %f859, %f4235;\nadd.s32 %r433, %r255, 4;\nsetp.lt.s32 %p57, %r433, %r1435;\nselp.f32 %f4259, %f4259, %f2, %p57;\nadd.s32 %r434, %r255, 36;\n"
    "setp.lt.s32 %p58, %r434, %r1435;\nselp.f32 %f4170, %f4170, %f2, %p58;\nadd.s32 %r435, %r255, 68;\nsetp.lt.s32 %p59, %r435, %r1435;\nselp.f32 %f4202, %f4202, %f2, %p59;\nadd.s32 %r436, %r255, 100;\n"
    "setp.lt.s32 %p60, %r436, %r1435;\nselp.f32 %f4234, %f4234, %f2, %p60;\nmax.NaN.f32 %f874, %f862, %f4259;\nmax.NaN.f32 %f877, %f865, %f4170;\nmax.NaN.f32 %f880, %f868, %f4202;\nmax.NaN.f32 %f883, %f871, %f4234;\n"
    "add.s32 %r437, %r255, 5;\nsetp.lt.s32 %p61, %r437, %r1435;\nselp.f32 %f4260, %f4260, %f2, %p61;\nadd.s32 %r438, %r255, 37;\nsetp.lt.s32 %p62, %r438, %r1435;\nselp.f32 %f4169, %f4169, %f2, %p62;\n"
    "add.s32 %r439, %r255, 69;\nsetp.lt.s32 %p63, %r439, %r1435;\nselp.f32 %f4201, %f4201, %f2, %p63;\nadd.s32 %r440, %r255, 101;\nsetp.lt.s32 %p64, %r440, %r1435;\nselp.f32 %f4233, %f4233, %f2, %p64;\n"
    "max.NaN.f32 %f886, %f874, %f4260;\nmax.NaN.f32 %f889, %f877, %f4169;\nmax.NaN.f32 %f892, %f880, %f4201;\nmax.NaN.f32 %f895, %f883, %f4233;\nadd.s32 %r441, %r255, 6;\nsetp.lt.s32 %p65, %r441, %r1435;\n"
    "selp.f32 %f4261, %f4261, %f2, %p65;\nadd.s32 %r442, %r255, 38;\nsetp.lt.s32 %p66, %r442, %r1435;\nselp.f32 %f4168, %f4168, %f2, %p66;\nadd.s32 %r443, %r255, 70;\nsetp.lt.s32 %p67, %r443, %r1435;\n"
    "selp.f32 %f4200, %f4200, %f2, %p67;\nadd.s32 %r444, %r255, 102;\nsetp.lt.s32 %p68, %r444, %r1435;\nselp.f32 %f4232, %f4232, %f2, %p68;\nmax.NaN.f32 %f898, %f886, %f4261;\nmax.NaN.f32 %f901, %f889, %f4168;\n"
    "max.NaN.f32 %f904, %f892, %f4200;\nmax.NaN.f32 %f907, %f895, %f4232;\nadd.s32 %r445, %r255, 7;\nsetp.lt.s32 %p69, %r445, %r1435;\nselp.f32 %f4262, %f4262, %f2, %p69;\nadd.s32 %r446, %r255, 39;\n"
    "setp.lt.s32 %p70, %r446, %r1435;\nselp.f32 %f4167, %f4167, %f2, %p70;\nadd.s32 %r447, %r255, 71;\nsetp.lt.s32 %p71, %r447, %r1435;\nselp.f32 %f4199, %f4199, %f2, %p71;\nadd.s32 %r448, %r255, 103;\n"
    "setp.lt.s32 %p72, %r448, %r1435;\nselp.f32 %f4231, %f4231, %f2, %p72;\nmax.NaN.f32 %f910, %f898, %f4262;\nmax.NaN.f32 %f913, %f901, %f4167;\nmax.NaN.f32 %f916, %f904, %f4199;\nmax.NaN.f32 %f919, %f907, %f4231;\n"
    "add.s32 %r449, %r255, 8;\nsetp.lt.s32 %p73, %r449, %r1435;\nselp.f32 %f4263, %f4263, %f2, %p73;\nadd.s32 %r450, %r255, 40;\nsetp.lt.s32 %p74, %r450, %r1435;\nselp.f32 %f4166, %f4166, %f2, %p74;\n"
    "add.s32 %r451, %r255, 72;\nsetp.lt.s32 %p75, %r451, %r1435;\nselp.f32 %f4198, %f4198, %f2, %p75;\nadd.s32 %r452, %r255, 104;\nsetp.lt.s32 %p76, %r452, %r1435;\nselp.f32 %f4230, %f4230, %f2, %p76;\n"
    "max.NaN.f32 %f922, %f910, %f4263;\nmax.NaN.f32 %f925, %f913, %f4166;\nmax.NaN.f32 %f928, %f916, %f4198;\nmax.NaN.f32 %f931, %f919, %f4230;\nadd.s32 %r453, %r255, 9;\nsetp.lt.s32 %p77, %r453, %r1435;\n"
    "selp.f32 %f4264, %f4264, %f2, %p77;\nadd.s32 %r454, %r255, 41;\nsetp.lt.s32 %p78, %r454, %r1435;\nselp.f32 %f4165, %f4165, %f2, %p78;\nadd.s32 %r455, %r255, 73;\nsetp.lt.s32 %p79, %r455, %r1435;\n"
    "selp.f32 %f4197, %f4197, %f2, %p79;\nadd.s32 %r456, %r255, 105;\nsetp.lt.s32 %p80, %r456, %r1435;\nselp.f32 %f4229, %f4229, %f2, %p80;\nmax.NaN.f32 %f934, %f922, %f4264;\nmax.NaN.f32 %f937, %f925, %f4165;\n"
    "max.NaN.f32 %f940, %f928, %f4197;\nmax.NaN.f32 %f943, %f931, %f4229;\nadd.s32 %r457, %r255, 10;\nsetp.lt.s32 %p81, %r457, %r1435;\nselp.f32 %f4265, %f4265, %f2, %p81;\nadd.s32 %r458, %r255, 42;\n"
    "setp.lt.s32 %p82, %r458, %r1435;\nselp.f32 %f4164, %f4164, %f2, %p82;\nadd.s32 %r459, %r255, 74;\nsetp.lt.s32 %p83, %r459, %r1435;\nselp.f32 %f4196, %f4196, %f2, %p83;\nadd.s32 %r460, %r255, 106;\n"
    "setp.lt.s32 %p84, %r460, %r1435;\nselp.f32 %f4228, %f4228, %f2, %p84;\nmax.NaN.f32 %f946, %f934, %f4265;\nmax.NaN.f32 %f949, %f937, %f4164;\nmax.NaN.f32 %f952, %f940, %f4196;\nmax.NaN.f32 %f955, %f943, %f4228;\n"
    "add.s32 %r461, %r255, 11;\nsetp.lt.s32 %p85, %r461, %r1435;\nselp.f32 %f4266, %f4266, %f2, %p85;\nadd.s32 %r462, %r255, 43;\nsetp.lt.s32 %p86, %r462, %r1435;\nselp.f32 %f4163, %f4163, %f2, %p86;\n"
    "add.s32 %r463, %r255, 75;\nsetp.lt.s32 %p87, %r463, %r1435;\nselp.f32 %f4195, %f4195, %f2, %p87;\nadd.s32 %r464, %r255, 107;\nsetp.lt.s32 %p88, %r464, %r1435;\nselp.f32 %f4227, %f4227, %f2, %p88;\n"
    "max.NaN.f32 %f958, %f946, %f4266;\nmax.NaN.f32 %f961, %f949, %f4163;\nmax.NaN.f32 %f964, %f952, %f4195;\nmax.NaN.f32 %f967, %f955, %f4227;\nadd.s32 %r465, %r255, 12;\nsetp.lt.s32 %p89, %r465, %r1435;\n"
    "selp.f32 %f4267, %f4267, %f2, %p89;\nadd.s32 %r466, %r255, 44;\nsetp.lt.s32 %p90, %r466, %r1435;\nselp.f32 %f4162, %f4162, %f2, %p90;\nadd.s32 %r467, %r255, 76;\nsetp.lt.s32 %p91, %r467, %r1435;\n"
    "selp.f32 %f4194, %f4194, %f2, %p91;\nadd.s32 %r468, %r255, 108;\nsetp.lt.s32 %p92, %r468, %r1435;\nselp.f32 %f4226, %f4226, %f2, %p92;\nmax.NaN.f32 %f970, %f958, %f4267;\nmax.NaN.f32 %f973, %f961, %f4162;\n"
    "max.NaN.f32 %f976, %f964, %f4194;\nmax.NaN.f32 %f979, %f967, %f4226;\nadd.s32 %r469, %r255, 13;\nsetp.lt.s32 %p93, %r469, %r1435;\nselp.f32 %f4268, %f4268, %f2, %p93;\nadd.s32 %r470, %r255, 45;\n"
    "setp.lt.s32 %p94, %r470, %r1435;\nselp.f32 %f4161, %f4161, %f2, %p94;\nadd.s32 %r471, %r255, 77;\nsetp.lt.s32 %p95, %r471, %r1435;\nselp.f32 %f4193, %f4193, %f2, %p95;\nadd.s32 %r472, %r255, 109;\n"
    "setp.lt.s32 %p96, %r472, %r1435;\nselp.f32 %f4225, %f4225, %f2, %p96;\nmax.NaN.f32 %f982, %f970, %f4268;\nmax.NaN.f32 %f985, %f973, %f4161;\nmax.NaN.f32 %f988, %f976, %f4193;\nmax.NaN.f32 %f991, %f979, %f4225;\n"
    "add.s32 %r473, %r255, 14;\nsetp.lt.s32 %p97, %r473, %r1435;\nselp.f32 %f4269, %f4269, %f2, %p97;\nadd.s32 %r474, %r255, 46;\nsetp.lt.s32 %p98, %r474, %r1435;\nselp.f32 %f4160, %f4160, %f2, %p98;\n"
    "add.s32 %r475, %r255, 78;\nsetp.lt.s32 %p99, %r475, %r1435;\nselp.f32 %f4192, %f4192, %f2, %p99;\nadd.s32 %r476, %r255, 110;\nsetp.lt.s32 %p100, %r476, %r1435;\nselp.f32 %f4224, %f4224, %f2, %p100;\n"
    "max.NaN.f32 %f994, %f982, %f4269;\nmax.NaN.f32 %f997, %f985, %f4160;\nmax.NaN.f32 %f1000, %f988, %f4192;\nmax.NaN.f32 %f1003, %f991, %f4224;\nadd.s32 %r477, %r255, 15;\nsetp.lt.s32 %p101, %r477, %r1435;\n"
    "selp.f32 %f4270, %f4270, %f2, %p101;\nadd.s32 %r478, %r255, 47;\nsetp.lt.s32 %p102, %r478, %r1435;\nselp.f32 %f4159, %f4159, %f2, %p102;\nadd.s32 %r479, %r255, 79;\nsetp.lt.s32 %p103, %r479, %r1435;\n"
    "selp.f32 %f4191, %f4191, %f2, %p103;\nadd.s32 %r480, %r255, 111;\nsetp.lt.s32 %p104, %r480, %r1435;\nselp.f32 %f4223, %f4223, %f2, %p104;\nmax.NaN.f32 %f1006, %f994, %f4270;\nmax.NaN.f32 %f1009, %f997, %f4159;\n"
    "max.NaN.f32 %f1012, %f1000, %f4191;\nmax.NaN.f32 %f1015, %f1003, %f4223;\nadd.s32 %r481, %r255, 16;\nsetp.lt.s32 %p105, %r481, %r1435;\nselp.f32 %f4271, %f4271, %f2, %p105;\nadd.s32 %r482, %r255, 48;\n"
    "setp.lt.s32 %p106, %r482, %r1435;\nselp.f32 %f4239, %f4239, %f2, %p106;\nadd.s32 %r483, %r255, 80;\nsetp.lt.s32 %p107, %r483, %r1435;\nselp.f32 %f4190, %f4190, %f2, %p107;\nadd.s32 %r484, %r255, 112;\n"
    "setp.lt.s32 %p108, %r484, %r1435;\nselp.f32 %f4222, %f4222, %f2, %p108;\nmax.NaN.f32 %f1018, %f1006, %f4271;\nmax.NaN.f32 %f1021, %f1009, %f4239;\nmax.NaN.f32 %f1024, %f1012, %f4190;\n"
    "max.NaN.f32 %f1027, %f1015, %f4222;\nadd.s32 %r485, %r255, 17;\nsetp.lt.s32 %p109, %r485, %r1435;\nselp.f32 %f4272, %f4272, %f2, %p109;\nadd.s32 %r486, %r255, 49;\nsetp.lt.s32 %p110, %r486, %r1435;\n"
    "selp.f32 %f4240, %f4240, %f2, %p110;\nadd.s32 %r487, %r255, 81;\nsetp.lt.s32 %p111, %r487, %r1435;\nselp.f32 %f4189, %f4189, %f2, %p111;\nadd.s32 %r488, %r255, 113;\nsetp.lt.s32 %p112, %r488, %r1435;\n"
    "selp.f32 %f4221, %f4221, %f2, %p112;\nmax.NaN.f32 %f1030, %f1018, %f4272;\nmax.NaN.f32 %f1033, %f1021, %f4240;\nmax.NaN.f32 %f1036, %f1024, %f4189;\nmax.NaN.f32 %f1039, %f1027, %f4221;\nadd.s32 %r489, %r255, 18;\n"
    "setp.lt.s32 %p113, %r489, %r1435;\nselp.f32 %f4273, %f4273, %f2, %p113;\nadd.s32 %r490, %r255, 50;\nsetp.lt.s32 %p114, %r490, %r1435;\nselp.f32 %f4241, %f4241, %f2, %p114;\nadd.s32 %r491, %r255, 82;\n"
    "setp.lt.s32 %p115, %r491, %r1435;\nselp.f32 %f4188, %f4188, %f2, %p115;\nadd.s32 %r492, %r255, 114;\nsetp.lt.s32 %p116, %r492, %r1435;\nselp.f32 %f4220, %f4220, %f2, %p116;\nmax.NaN.f32 %f1042, %f1030, %f4273;\n"
    "max.NaN.f32 %f1045, %f1033, %f4241;\nmax.NaN.f32 %f1048, %f1036, %f4188;\nmax.NaN.f32 %f1051, %f1039, %f4220;\nadd.s32 %r493, %r255, 19;\nsetp.lt.s32 %p117, %r493, %r1435;\nselp.f32 %f4274, %f4274, %f2, %p117;\n"
    "add.s32 %r494, %r255, 51;\nsetp.lt.s32 %p118, %r494, %r1435;\nselp.f32 %f4242, %f4242, %f2, %p118;\nadd.s32 %r495, %r255, 83;\nsetp.lt.s32 %p119, %r495, %r1435;\nselp.f32 %f4187, %f4187, %f2, %p119;\n"
    "add.s32 %r496, %r255, 115;\nsetp.lt.s32 %p120, %r496, %r1435;\nselp.f32 %f4219, %f4219, %f2, %p120;\nmax.NaN.f32 %f1054, %f1042, %f4274;\nmax.NaN.f32 %f1057, %f1045, %f4242;\nmax.NaN.f32 %f1060, %f1048, %f4187;\n"
    "max.NaN.f32 %f1063, %f1051, %f4219;\nadd.s32 %r497, %r255, 20;\nsetp.lt.s32 %p121, %r497, %r1435;\nselp.f32 %f4275, %f4275, %f2, %p121;\nadd.s32 %r498, %r255, 52;\nsetp.lt.s32 %p122, %r498, %r1435;\n"
    "selp.f32 %f4243, %f4243, %f2, %p122;\nadd.s32 %r499, %r255, 84;\nsetp.lt.s32 %p123, %r499, %r1435;\nselp.f32 %f4186, %f4186, %f2, %p123;\nadd.s32 %r500, %r255, 116;\nsetp.lt.s32 %p124, %r500, %r1435;\n"
    "selp.f32 %f4218, %f4218, %f2, %p124;\nmax.NaN.f32 %f1066, %f1054, %f4275;\nmax.NaN.f32 %f1069, %f1057, %f4243;\nmax.NaN.f32 %f1072, %f1060, %f4186;\nmax.NaN.f32 %f1075, %f1063, %f4218;\nadd.s32 %r501, %r255, 21;\n"
    "setp.lt.s32 %p125, %r501, %r1435;\nselp.f32 %f4276, %f4276, %f2, %p125;\nadd.s32 %r502, %r255, 53;\nsetp.lt.s32 %p126, %r502, %r1435;\nselp.f32 %f4244, %f4244, %f2, %p126;\nadd.s32 %r503, %r255, 85;\n"
    "setp.lt.s32 %p127, %r503, %r1435;\nselp.f32 %f4185, %f4185, %f2, %p127;\nadd.s32 %r504, %r255, 117;\nsetp.lt.s32 %p128, %r504, %r1435;\nselp.f32 %f4217, %f4217, %f2, %p128;\nmax.NaN.f32 %f1078, %f1066, %f4276;\n"
    "max.NaN.f32 %f1081, %f1069, %f4244;\nmax.NaN.f32 %f1084, %f1072, %f4185;\nmax.NaN.f32 %f1087, %f1075, %f4217;\nadd.s32 %r505, %r255, 22;\nsetp.lt.s32 %p129, %r505, %r1435;\nselp.f32 %f4277, %f4277, %f2, %p129;\n"
    "add.s32 %r506, %r255, 54;\nsetp.lt.s32 %p130, %r506, %r1435;\nselp.f32 %f4245, %f4245, %f2, %p130;\nadd.s32 %r507, %r255, 86;\nsetp.lt.s32 %p131, %r507, %r1435;\nselp.f32 %f4184, %f4184, %f2, %p131;\n"
    "add.s32 %r508, %r255, 118;\nsetp.lt.s32 %p132, %r508, %r1435;\nselp.f32 %f4216, %f4216, %f2, %p132;\nmax.NaN.f32 %f1090, %f1078, %f4277;\nmax.NaN.f32 %f1093, %f1081, %f4245;\nmax.NaN.f32 %f1096, %f1084, %f4184;\n"
    "max.NaN.f32 %f1099, %f1087, %f4216;\nadd.s32 %r509, %r255, 23;\nsetp.lt.s32 %p133, %r509, %r1435;\nselp.f32 %f4278, %f4278, %f2, %p133;\nadd.s32 %r510, %r255, 55;\nsetp.lt.s32 %p134, %r510, %r1435;\n"
    "selp.f32 %f4246, %f4246, %f2, %p134;\nadd.s32 %r511, %r255, 87;\nsetp.lt.s32 %p135, %r511, %r1435;\nselp.f32 %f4183, %f4183, %f2, %p135;\nadd.s32 %r512, %r255, 119;\nsetp.lt.s32 %p136, %r512, %r1435;\n"
    "selp.f32 %f4215, %f4215, %f2, %p136;\nmax.NaN.f32 %f1102, %f1090, %f4278;\nmax.NaN.f32 %f1105, %f1093, %f4246;\nmax.NaN.f32 %f1108, %f1096, %f4183;\nmax.NaN.f32 %f1111, %f1099, %f4215;\nadd.s32 %r513, %r255, 24;\n"
    "setp.lt.s32 %p137, %r513, %r1435;\nselp.f32 %f4279, %f4279, %f2, %p137;\nadd.s32 %r514, %r255, 56;\nsetp.lt.s32 %p138, %r514, %r1435;\nselp.f32 %f4247, %f4247, %f2, %p138;\nadd.s32 %r515, %r255, 88;\n"
    "setp.lt.s32 %p139, %r515, %r1435;\nselp.f32 %f4182, %f4182, %f2, %p139;\nadd.s32 %r516, %r255, 120;\nsetp.lt.s32 %p140, %r516, %r1435;\nselp.f32 %f4214, %f4214, %f2, %p140;\nmax.NaN.f32 %f1114, %f1102, %f4279;\n"
    "max.NaN.f32 %f1117, %f1105, %f4247;\nmax.NaN.f32 %f1120, %f1108, %f4182;\nmax.NaN.f32 %f1123, %f1111, %f4214;\nadd.s32 %r517, %r255, 25;\nsetp.lt.s32 %p141, %r517, %r1435;\nselp.f32 %f4280, %f4280, %f2, %p141;\n"
    "add.s32 %r518, %r255, 57;\nsetp.lt.s32 %p142, %r518, %r1435;\nselp.f32 %f4248, %f4248, %f2, %p142;\nadd.s32 %r519, %r255, 89;\nsetp.lt.s32 %p143, %r519, %r1435;\nselp.f32 %f4181, %f4181, %f2, %p143;\n"
    "add.s32 %r520, %r255, 121;\nsetp.lt.s32 %p144, %r520, %r1435;\nselp.f32 %f4213, %f4213, %f2, %p144;\nmax.NaN.f32 %f1126, %f1114, %f4280;\nmax.NaN.f32 %f1129, %f1117, %f4248;\nmax.NaN.f32 %f1132, %f1120, %f4181;\n"
    "max.NaN.f32 %f1135, %f1123, %f4213;\nadd.s32 %r521, %r255, 26;\nsetp.lt.s32 %p145, %r521, %r1435;\nselp.f32 %f4281, %f4281, %f2, %p145;\nadd.s32 %r522, %r255, 58;\nsetp.lt.s32 %p146, %r522, %r1435;\n"
    "selp.f32 %f4249, %f4249, %f2, %p146;\nadd.s32 %r523, %r255, 90;\nsetp.lt.s32 %p147, %r523, %r1435;\nselp.f32 %f4180, %f4180, %f2, %p147;\nadd.s32 %r524, %r255, 122;\nsetp.lt.s32 %p148, %r524, %r1435;\n"
    "selp.f32 %f4212, %f4212, %f2, %p148;\nmax.NaN.f32 %f1138, %f1126, %f4281;\nmax.NaN.f32 %f1141, %f1129, %f4249;\nmax.NaN.f32 %f1144, %f1132, %f4180;\nmax.NaN.f32 %f1147, %f1135, %f4212;\nadd.s32 %r525, %r255, 27;\n"
    "setp.lt.s32 %p149, %r525, %r1435;\nselp.f32 %f4282, %f4282, %f2, %p149;\nadd.s32 %r526, %r255, 59;\nsetp.lt.s32 %p150, %r526, %r1435;\nselp.f32 %f4250, %f4250, %f2, %p150;\nadd.s32 %r527, %r255, 91;\n"
    "setp.lt.s32 %p151, %r527, %r1435;\nselp.f32 %f4179, %f4179, %f2, %p151;\nadd.s32 %r528, %r255, 123;\nsetp.lt.s32 %p152, %r528, %r1435;\nselp.f32 %f4211, %f4211, %f2, %p152;\nmax.NaN.f32 %f1150, %f1138, %f4282;\n"
    "max.NaN.f32 %f1153, %f1141, %f4250;\nmax.NaN.f32 %f1156, %f1144, %f4179;\nmax.NaN.f32 %f1159, %f1147, %f4211;\nadd.s32 %r529, %r255, 28;\nsetp.lt.s32 %p153, %r529, %r1435;\nselp.f32 %f4283, %f4283, %f2, %p153;\n"
    "add.s32 %r530, %r255, 60;\nsetp.lt.s32 %p154, %r530, %r1435;\nselp.f32 %f4251, %f4251, %f2, %p154;\nadd.s32 %r531, %r255, 92;\nsetp.lt.s32 %p155, %r531, %r1435;\nselp.f32 %f4178, %f4178, %f2, %p155;\n"
    "add.s32 %r532, %r255, 124;\nsetp.lt.s32 %p156, %r532, %r1435;\nselp.f32 %f4210, %f4210, %f2, %p156;\nmax.NaN.f32 %f1162, %f1150, %f4283;\nmax.NaN.f32 %f1165, %f1153, %f4251;\nmax.NaN.f32 %f1168, %f1156, %f4178;\n"
    "max.NaN.f32 %f1171, %f1159, %f4210;\nadd.s32 %r533, %r255, 29;\nsetp.lt.s32 %p157, %r533, %r1435;\nselp.f32 %f4284, %f4284, %f2, %p157;\nadd.s32 %r534, %r255, 61;\nsetp.lt.s32 %p158, %r534, %r1435;\n"
    "selp.f32 %f4252, %f4252, %f2, %p158;\nadd.s32 %r535, %r255, 93;\nsetp.lt.s32 %p159, %r535, %r1435;\nselp.f32 %f4177, %f4177, %f2, %p159;\nadd.s32 %r536, %r255, 125;\nsetp.lt.s32 %p160, %r536, %r1435;\n"
    "selp.f32 %f4209, %f4209, %f2, %p160;\nmax.NaN.f32 %f1174, %f1162, %f4284;\nmax.NaN.f32 %f1177, %f1165, %f4252;\nmax.NaN.f32 %f1180, %f1168, %f4177;\nmax.NaN.f32 %f1183, %f1171, %f4209;\nadd.s32 %r537, %r255, 30;\n"
    "setp.lt.s32 %p161, %r537, %r1435;\nselp.f32 %f4285, %f4285, %f2, %p161;\nadd.s32 %r538, %r255, 62;\nsetp.lt.s32 %p162, %r538, %r1435;\nselp.f32 %f4253, %f4253, %f2, %p162;\nadd.s32 %r539, %r255, 94;\n"
    "setp.lt.s32 %p163, %r539, %r1435;\nselp.f32 %f4176, %f4176, %f2, %p163;\nadd.s32 %r540, %r255, 126;\nsetp.lt.s32 %p164, %r540, %r1435;\nselp.f32 %f4208, %f4208, %f2, %p164;\nmax.NaN.f32 %f1186, %f1174, %f4285;\n"
    "max.NaN.f32 %f1189, %f1177, %f4253;\nmax.NaN.f32 %f1192, %f1180, %f4176;\nmax.NaN.f32 %f1195, %f1183, %f4208;\nadd.s32 %r541, %r255, 31;\nsetp.lt.s32 %p165, %r541, %r1435;\nselp.f32 %f4286, %f4286, %f2, %p165;\n"
    "add.s32 %r542, %r255, 63;\nsetp.lt.s32 %p166, %r542, %r1435;\nselp.f32 %f4254, %f4254, %f2, %p166;\nadd.s32 %r543, %r255, 95;\nsetp.lt.s32 %p167, %r543, %r1435;\nselp.f32 %f4175, %f4175, %f2, %p167;\n"
    "add.s32 %r544, %r255, 127;\nsetp.lt.s32 %p168, %r544, %r1435;\nselp.f32 %f4207, %f4207, %f2, %p168;\nmax.NaN.f32 %f4287, %f1186, %f4286;\nmax.NaN.f32 %f4288, %f1189, %f4254;\nmax.NaN.f32 %f4289, %f1192, %f4175;\n"
    "max.NaN.f32 %f4290, %f1195, %f4207;\nbra.uni $L__BB1_126;\n$L__BB1_123:\nsetp.ge.s32 %p34, %r252, %r278;\nselp.b32 %r1436, 0, %r279, %p34;\nmov.pred %p318, 0;\nmov.u32 %r1435, %r253;\n@%p2 bra $L__BB1_124;\n"
    "bra.uni $L__BB1_122;\n$L__BB1_124:\nnot.pred %p40, %p318;\nmov.u32 %r1435, %r1436;\n@%p40 bra $L__BB1_122;\n$L__BB1_125:\nmax.NaN.f32 %f1210, %f4, %f4255;\nmax.NaN.f32 %f1213, %f2, %f4174;\n"
    "max.NaN.f32 %f1216, %f2, %f4206;\nmax.NaN.f32 %f1219, %f2, %f4238;\nmax.NaN.f32 %f1222, %f1210, %f4256;\nmax.NaN.f32 %f1225, %f1213, %f4173;\nmax.NaN.f32 %f1228, %f1216, %f4205;\nmax.NaN.f32 %f1231, %f1219, %f4237;\n"
    "max.NaN.f32 %f1234, %f1222, %f4257;\nmax.NaN.f32 %f1237, %f1225, %f4172;\nmax.NaN.f32 %f1240, %f1228, %f4204;\nmax.NaN.f32 %f1243, %f1231, %f4236;\nmax.NaN.f32 %f1246, %f1234, %f4258;\n"
    "max.NaN.f32 %f1249, %f1237, %f4171;\nmax.NaN.f32 %f1252, %f1240, %f4203;\nmax.NaN.f32 %f1255, %f1243, %f4235;\nmax.NaN.f32 %f1258, %f1246, %f4259;\nmax.NaN.f32 %f1261, %f1249, %f4170;\n"
    "max.NaN.f32 %f1264, %f1252, %f4202;\nmax.NaN.f32 %f1267, %f1255, %f4234;\nmax.NaN.f32 %f1270, %f1258, %f4260;\nmax.NaN.f32 %f1273, %f1261, %f4169;\nmax.NaN.f32 %f1276, %f1264, %f4201;\n"
    "max.NaN.f32 %f1279, %f1267, %f4233;\nmax.NaN.f32 %f1282, %f1270, %f4261;\nmax.NaN.f32 %f1285, %f1273, %f4168;\nmax.NaN.f32 %f1288, %f1276, %f4200;\nmax.NaN.f32 %f1291, %f1279, %f4232;\n"
    "max.NaN.f32 %f1294, %f1282, %f4262;\nmax.NaN.f32 %f1297, %f1285, %f4167;\nmax.NaN.f32 %f1300, %f1288, %f4199;\nmax.NaN.f32 %f1303, %f1291, %f4231;\nmax.NaN.f32 %f1306, %f1294, %f4263;\n"
    "max.NaN.f32 %f1309, %f1297, %f4166;\nmax.NaN.f32 %f1312, %f1300, %f4198;\nmax.NaN.f32 %f1315, %f1303, %f4230;\nmax.NaN.f32 %f1318, %f1306, %f4264;\nmax.NaN.f32 %f1321, %f1309, %f4165;\n"
    "max.NaN.f32 %f1324, %f1312, %f4197;\nmax.NaN.f32 %f1327, %f1315, %f4229;\nmax.NaN.f32 %f1330, %f1318, %f4265;\nmax.NaN.f32 %f1333, %f1321, %f4164;\nmax.NaN.f32 %f1336, %f1324, %f4196;\n"
    "max.NaN.f32 %f1339, %f1327, %f4228;\nmax.NaN.f32 %f1342, %f1330, %f4266;\nmax.NaN.f32 %f1345, %f1333, %f4163;\nmax.NaN.f32 %f1348, %f1336, %f4195;\nmax.NaN.f32 %f1351, %f1339, %f4227;\n"
    "max.NaN.f32 %f1354, %f1342, %f4267;\nmax.NaN.f32 %f1357, %f1345, %f4162;\nmax.NaN.f32 %f1360, %f1348, %f4194;\nmax.NaN.f32 %f1363, %f1351, %f4226;\nmax.NaN.f32 %f1366, %f1354, %f4268;\n"
    "max.NaN.f32 %f1369, %f1357, %f4161;\nmax.NaN.f32 %f1372, %f1360, %f4193;\nmax.NaN.f32 %f1375, %f1363, %f4225;\nmax.NaN.f32 %f1378, %f1366, %f4269;\nmax.NaN.f32 %f1381, %f1369, %f4160;\n"
    "max.NaN.f32 %f1384, %f1372, %f4192;\nmax.NaN.f32 %f1387, %f1375, %f4224;\nmax.NaN.f32 %f1390, %f1378, %f4270;\nmax.NaN.f32 %f1393, %f1381, %f4159;\nmax.NaN.f32 %f1396, %f1384, %f4191;\n"
    "max.NaN.f32 %f1399, %f1387, %f4223;\nmax.NaN.f32 %f1402, %f1390, %f4271;\nmax.NaN.f32 %f1405, %f1393, %f4239;\nmax.NaN.f32 %f1408, %f1396, %f4190;\nmax.NaN.f32 %f1411, %f1399, %f4222;\n"
    "max.NaN.f32 %f1414, %f1402, %f4272;\nmax.NaN.f32 %f1417, %f1405, %f4240;\nmax.NaN.f32 %f1420, %f1408, %f4189;\nmax.NaN.f32 %f1423, %f1411, %f4221;\nmax.NaN.f32 %f1426, %f1414, %f4273;\n"
    "max.NaN.f32 %f1429, %f1417, %f4241;\nmax.NaN.f32 %f1432, %f1420, %f4188;\nmax.NaN.f32 %f1435, %f1423, %f4220;\nmax.NaN.f32 %f1438, %f1426, %f4274;\nmax.NaN.f32 %f1441, %f1429, %f4242;\n"
    "max.NaN.f32 %f1444, %f1432, %f4187;\nmax.NaN.f32 %f1447, %f1435, %f4219;\nmax.NaN.f32 %f1450, %f1438, %f4275;\nmax.NaN.f32 %f1453, %f1441, %f4243;\nmax.NaN.f32 %f1456, %f1444, %f4186;\n"
    "max.NaN.f32 %f1459, %f1447, %f4218;\nmax.NaN.f32 %f1462, %f1450, %f4276;\nmax.NaN.f32 %f1465, %f1453, %f4244;\nmax.NaN.f32 %f1468, %f1456, %f4185;\nmax.NaN.f32 %f1471, %f1459, %f4217;\n"
    "max.NaN.f32 %f1474, %f1462, %f4277;\nmax.NaN.f32 %f1477, %f1465, %f4245;\nmax.NaN.f32 %f1480, %f1468, %f4184;\nmax.NaN.f32 %f1483, %f1471, %f4216;\nmax.NaN.f32 %f1486, %f1474, %f4278;\n"
    "max.NaN.f32 %f1489, %f1477, %f4246;\nmax.NaN.f32 %f1492, %f1480, %f4183;\nmax.NaN.f32 %f1495, %f1483, %f4215;\nmax.NaN.f32 %f1498, %f1486, %f4279;\nmax.NaN.f32 %f1501, %f1489, %f4247;\n"
    "max.NaN.f32 %f1504, %f1492, %f4182;\nmax.NaN.f32 %f1507, %f1495, %f4214;\nmax.NaN.f32 %f1510, %f1498, %f4280;\nmax.NaN.f32 %f1513, %f1501, %f4248;\nmax.NaN.f32 %f1516, %f1504, %f4181;\n"
    "max.NaN.f32 %f1519, %f1507, %f4213;\nmax.NaN.f32 %f1522, %f1510, %f4281;\nmax.NaN.f32 %f1525, %f1513, %f4249;\nmax.NaN.f32 %f1528, %f1516, %f4180;\nmax.NaN.f32 %f1531, %f1519, %f4212;\n"
    "max.NaN.f32 %f1534, %f1522, %f4282;\nmax.NaN.f32 %f1537, %f1525, %f4250;\nmax.NaN.f32 %f1540, %f1528, %f4179;\nmax.NaN.f32 %f1543, %f1531, %f4211;\nmax.NaN.f32 %f1546, %f1534, %f4283;\n"
    "max.NaN.f32 %f1549, %f1537, %f4251;\nmax.NaN.f32 %f1552, %f1540, %f4178;\nmax.NaN.f32 %f1555, %f1543, %f4210;\nmax.NaN.f32 %f1558, %f1546, %f4284;\nmax.NaN.f32 %f1561, %f1549, %f4252;\n"
    "max.NaN.f32 %f1564, %f1552, %f4177;\nmax.NaN.f32 %f1567, %f1555, %f4209;\nmax.NaN.f32 %f1570, %f1558, %f4285;\nmax.NaN.f32 %f1573, %f1561, %f4253;\nmax.NaN.f32 %f1576, %f1564, %f4176;\n"
    "max.NaN.f32 %f1579, %f1567, %f4208;\nmax.NaN.f32 %f4287, %f1570, %f4286;\nmax.NaN.f32 %f4288, %f1573, %f4254;\nmax.NaN.f32 %f4289, %f1576, %f4175;\nmax.NaN.f32 %f4290, %f1579, %f4207;\n$L__BB1_126:\n"
    "max.NaN.f32 %f1594, %f4287, %f4288;\nmax.NaN.f32 %f1597, %f4289, %f4290;\nmax.NaN.f32 %f1600, %f1594, %f1597;\nsetp.eq.ftz.f32 %p169, %f4, %f2;\nmov.f32 %f4292, 0f3F800000;\nmov.f32 %f4291, %f1600;\n"
    "@%p169 bra $L__BB1_132;\nsetp.eq.ftz.f32 %p170, %f1600, %f4;\nmov.f32 %f4291, %f4;\n@%p170 bra $L__BB1_132;\n{\n.reg .pred p;\ntestp.finite.f32 p, %f1600;\nselp.s32 %r545, 1, 0, p;\n}\nsetp.eq.s32 %p172, %r545, 0;\n"
    "mov.pred %p319, -1;\n@%p172 bra $L__BB1_130;\n{\n.reg .pred p;\ntestp.finite.f32 p, %f4;\nselp.s32 %r546, 1, 0, p;\n}\nsetp.eq.s32 %p319, %r546, 0;\n$L__BB1_130:\nsub.ftz.f32 %f1608, %f1600, %f4;\n"
    "mul.ftz.f32 %f1609, %f1, %f1608;\nsetp.le.ftz.f32 %p173, %f1609, 0f41400000;\nnot.pred %p174, %p319;\nand.pred %p175, %p174, %p173;\nmov.f32 %f4291, %f4;\n@%p175 bra $L__BB1_132;\nmul.ftz.f32 %f1613, %f1, %f4;\n"
    "mul.ftz.f32 %f1614, %f1, %f1600;\nsub.ftz.f32 %f1612, %f1613, %f1614;\nex2.approx.ftz.f32 %f4292, %f1612;\nmov.f32 %f4291, %f1600;\n$L__BB1_132:\nsetp.eq.ftz.f32 %p176, %f4291, %f2;\nneg.ftz.f32 %f2895, %f4291;\n"
    "mul.ftz.f32 %f2896, %f1, %f2895;\nselp.f32 %f2870, 0f00000000, %f2896, %p176;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4255, %f4256}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1615, %f1616}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4257, %f4258}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f1623, %f1624}, vd;\n}\nex2.approx.ftz.f32 %f1631, %f1615;\nex2.approx.ftz.f32 %f1633, %f1616;\nex2.approx.ftz.f32 %f1635, %f1623;\nex2.approx.ftz.f32 %f1637, %f1624;\nmov.f32 %f1642, 0f00000000;\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f1642, %f1642}; mov.b64 vb, {%f1631, %f1633};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1639, %f1640}, vd;\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f1639, %f1640}; mov.b64 vb, {%f1635, %f1637};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1645, %f1646}, vd;\n}\ncvt.rn.bf16x2.f32 %r547, %f1633, %f1631;\ncvt.rn.bf16x2.f32 %r548, %f1637, %f1635;\n{\n"
    ".reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4259, %f4260}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1655, %f1656}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4261, %f4262}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1663, %f1664}, vd;\n}\nex2.approx.ftz.f32 %f1671, %f1655;\n"
    "ex2.approx.ftz.f32 %f1673, %f1656;\nex2.approx.ftz.f32 %f1675, %f1663;\nex2.approx.ftz.f32 %f1677, %f1664;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1645, %f1646}; mov.b64 vb, {%f1671, %f1673};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1679, %f1680}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1679, %f1680}; mov.b64 vb, {%f1675, %f1677};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1685, %f1686}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r549, %f1673, %f1671;\ncvt.rn.bf16x2.f32 %r550, %f1677, %f1675;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4263, %f4264}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1695, %f1696}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4265, %f4266}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f1703, %f1704}, vd;\n}\nex2.approx.ftz.f32 %f1711, %f1695;\nex2.approx.ftz.f32 %f1713, %f1696;\nex2.approx.ftz.f32 %f1715, %f1703;\nex2.approx.ftz.f32 %f1717, %f1704;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f1685, %f1686}; mov.b64 vb, {%f1711, %f1713};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1719, %f1720}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1719, %f1720}; mov.b64 vb, {%f1715, %f1717};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1725, %f1726}, vd;\n}\ncvt.rn.bf16x2.f32 %r551, %f1713, %f1711;\ncvt.rn.bf16x2.f32 %r552, %f1717, %f1715;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4267, %f4268}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1735, %f1736}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4269, %f4270}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1743, %f1744}, vd;\n}\nex2.approx.ftz.f32 %f1751, %f1735;\n"
    "ex2.approx.ftz.f32 %f1753, %f1736;\nex2.approx.ftz.f32 %f1755, %f1743;\nex2.approx.ftz.f32 %f1757, %f1744;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1725, %f1726}; mov.b64 vb, {%f1751, %f1753};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1759, %f1760}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1759, %f1760}; mov.b64 vb, {%f1755, %f1757};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1765, %f1766}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r553, %f1753, %f1751;\ncvt.rn.bf16x2.f32 %r554, %f1757, %f1755;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4271, %f4272}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1775, %f1776}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4273, %f4274}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f1783, %f1784}, vd;\n}\nex2.approx.ftz.f32 %f1791, %f1775;\nex2.approx.ftz.f32 %f1793, %f1776;\nex2.approx.ftz.f32 %f1795, %f1783;\nex2.approx.ftz.f32 %f1797, %f1784;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f1765, %f1766}; mov.b64 vb, {%f1791, %f1793};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1799, %f1800}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1799, %f1800}; mov.b64 vb, {%f1795, %f1797};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1805, %f1806}, vd;\n}\ncvt.rn.bf16x2.f32 %r555, %f1793, %f1791;\ncvt.rn.bf16x2.f32 %r556, %f1797, %f1795;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4275, %f4276}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1815, %f1816}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4277, %f4278}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1823, %f1824}, vd;\n}\nex2.approx.ftz.f32 %f1831, %f1815;\n"
    "ex2.approx.ftz.f32 %f1833, %f1816;\nex2.approx.ftz.f32 %f1835, %f1823;\nex2.approx.ftz.f32 %f1837, %f1824;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1805, %f1806}; mov.b64 vb, {%f1831, %f1833};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1839, %f1840}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1839, %f1840}; mov.b64 vb, {%f1835, %f1837};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1845, %f1846}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r557, %f1833, %f1831;\ncvt.rn.bf16x2.f32 %r558, %f1837, %f1835;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4279, %f4280}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1855, %f1856}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4281, %f4282}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f1863, %f1864}, vd;\n}\nex2.approx.ftz.f32 %f1871, %f1855;\nex2.approx.ftz.f32 %f1873, %f1856;\nex2.approx.ftz.f32 %f1875, %f1863;\nex2.approx.ftz.f32 %f1877, %f1864;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f1845, %f1846}; mov.b64 vb, {%f1871, %f1873};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1879, %f1880}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1879, %f1880}; mov.b64 vb, {%f1875, %f1877};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1885, %f1886}, vd;\n}\ncvt.rn.bf16x2.f32 %r559, %f1873, %f1871;\ncvt.rn.bf16x2.f32 %r560, %f1877, %f1875;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4283, %f4284}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1895, %f1896}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4285, %f4286}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1903, %f1904}, vd;\n}\nex2.approx.ftz.f32 %f1911, %f1895;\n"
    "ex2.approx.ftz.f32 %f1913, %f1896;\nex2.approx.ftz.f32 %f1915, %f1903;\nex2.approx.ftz.f32 %f1917, %f1904;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1885, %f1886}; mov.b64 vb, {%f1911, %f1913};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1919, %f1920}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1919, %f1920}; mov.b64 vb, {%f1915, %f1917};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1925, %f1926}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r561, %f1913, %f1911;\ncvt.rn.bf16x2.f32 %r562, %f1917, %f1915;\n"
    "tcgen05.st.sync.aligned.32x32b.x16.b32 [%r235], {%r547,%r548,%r549,%r550,%r551,%r552,%r553,%r554,%r555,%r556,%r557,%r558,%r559,%r560,%r561,%r562};\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4174, %f4173}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1935, %f1936}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4172, %f4171}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1943, %f1944}, vd;\n}\nex2.approx.ftz.f32 %f1951, %f1935;\n"
    "ex2.approx.ftz.f32 %f1953, %f1936;\nex2.approx.ftz.f32 %f1955, %f1943;\nex2.approx.ftz.f32 %f1957, %f1944;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1925, %f1926}; mov.b64 vb, {%f1951, %f1953};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1959, %f1960}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1959, %f1960}; mov.b64 vb, {%f1955, %f1957};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1965, %f1966}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r580, %f1953, %f1951;\ncvt.rn.bf16x2.f32 %r581, %f1957, %f1955;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4170, %f4169}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1975, %f1976}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4168, %f4167}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f1983, %f1984}, vd;\n}\nex2.approx.ftz.f32 %f1991, %f1975;\nex2.approx.ftz.f32 %f1993, %f1976;\nex2.approx.ftz.f32 %f1995, %f1983;\nex2.approx.ftz.f32 %f1997, %f1984;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f1965, %f1966}; mov.b64 vb, {%f1991, %f1993};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1999, %f2000}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1999, %f2000}; mov.b64 vb, {%f1995, %f1997};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2005, %f2006}, vd;\n}\ncvt.rn.bf16x2.f32 %r582, %f1993, %f1991;\ncvt.rn.bf16x2.f32 %r583, %f1997, %f1995;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4166, %f4165}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2015, %f2016}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4164, %f4163}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2023, %f2024}, vd;\n}\nex2.approx.ftz.f32 %f2031, %f2015;\n"
    "ex2.approx.ftz.f32 %f2033, %f2016;\nex2.approx.ftz.f32 %f2035, %f2023;\nex2.approx.ftz.f32 %f2037, %f2024;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2005, %f2006}; mov.b64 vb, {%f2031, %f2033};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2039, %f2040}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2039, %f2040}; mov.b64 vb, {%f2035, %f2037};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2045, %f2046}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r584, %f2033, %f2031;\ncvt.rn.bf16x2.f32 %r585, %f2037, %f2035;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4162, %f4161}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2055, %f2056}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4160, %f4159}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2063, %f2064}, vd;\n}\nex2.approx.ftz.f32 %f2071, %f2055;\nex2.approx.ftz.f32 %f2073, %f2056;\nex2.approx.ftz.f32 %f2075, %f2063;\nex2.approx.ftz.f32 %f2077, %f2064;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2045, %f2046}; mov.b64 vb, {%f2071, %f2073};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2079, %f2080}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2079, %f2080}; mov.b64 vb, {%f2075, %f2077};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2085, %f2086}, vd;\n}\ncvt.rn.bf16x2.f32 %r586, %f2073, %f2071;\ncvt.rn.bf16x2.f32 %r587, %f2077, %f2075;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4239, %f4240}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2095, %f2096}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4241, %f4242}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2103, %f2104}, vd;\n}\nex2.approx.ftz.f32 %f2111, %f2095;\n"
    "ex2.approx.ftz.f32 %f2113, %f2096;\nex2.approx.ftz.f32 %f2115, %f2103;\nex2.approx.ftz.f32 %f2117, %f2104;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2085, %f2086}; mov.b64 vb, {%f2111, %f2113};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2119, %f2120}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2119, %f2120}; mov.b64 vb, {%f2115, %f2117};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2125, %f2126}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r588, %f2113, %f2111;\ncvt.rn.bf16x2.f32 %r589, %f2117, %f2115;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4243, %f4244}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2135, %f2136}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4245, %f4246}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2143, %f2144}, vd;\n}\nex2.approx.ftz.f32 %f2151, %f2135;\nex2.approx.ftz.f32 %f2153, %f2136;\nex2.approx.ftz.f32 %f2155, %f2143;\nex2.approx.ftz.f32 %f2157, %f2144;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2125, %f2126}; mov.b64 vb, {%f2151, %f2153};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2159, %f2160}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2159, %f2160}; mov.b64 vb, {%f2155, %f2157};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2165, %f2166}, vd;\n}\ncvt.rn.bf16x2.f32 %r590, %f2153, %f2151;\ncvt.rn.bf16x2.f32 %r591, %f2157, %f2155;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4247, %f4248}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2175, %f2176}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4249, %f4250}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2183, %f2184}, vd;\n}\nex2.approx.ftz.f32 %f2191, %f2175;\n"
    "ex2.approx.ftz.f32 %f2193, %f2176;\nex2.approx.ftz.f32 %f2195, %f2183;\nex2.approx.ftz.f32 %f2197, %f2184;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2165, %f2166}; mov.b64 vb, {%f2191, %f2193};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2199, %f2200}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2199, %f2200}; mov.b64 vb, {%f2195, %f2197};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2205, %f2206}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r592, %f2193, %f2191;\ncvt.rn.bf16x2.f32 %r593, %f2197, %f2195;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4251, %f4252}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2215, %f2216}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4253, %f4254}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2223, %f2224}, vd;\n}\nex2.approx.ftz.f32 %f2231, %f2215;\nex2.approx.ftz.f32 %f2233, %f2216;\nex2.approx.ftz.f32 %f2235, %f2223;\nex2.approx.ftz.f32 %f2237, %f2224;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2205, %f2206}; mov.b64 vb, {%f2231, %f2233};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2239, %f2240}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2239, %f2240}; mov.b64 vb, {%f2235, %f2237};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2245, %f2246}, vd;\n}\ncvt.rn.bf16x2.f32 %r594, %f2233, %f2231;\ncvt.rn.bf16x2.f32 %r595, %f2237, %f2235;\nadd.s32 %r596, %r235, 16;\n"
    "tcgen05.st.sync.aligned.32x32b.x16.b32 [%r596], {%r580,%r581,%r582,%r583,%r584,%r585,%r586,%r587,%r588,%r589,%r590,%r591,%r592,%r593,%r594,%r595};\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4206, %f4205}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2255, %f2256}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4204, %f4203}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2263, %f2264}, vd;\n}\nex2.approx.ftz.f32 %f2271, %f2255;\n"
    "ex2.approx.ftz.f32 %f2273, %f2256;\nex2.approx.ftz.f32 %f2275, %f2263;\nex2.approx.ftz.f32 %f2277, %f2264;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2245, %f2246}; mov.b64 vb, {%f2271, %f2273};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2279, %f2280}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2279, %f2280}; mov.b64 vb, {%f2275, %f2277};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2285, %f2286}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r613, %f2273, %f2271;\ncvt.rn.bf16x2.f32 %r614, %f2277, %f2275;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4202, %f4201}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2295, %f2296}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4200, %f4199}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2303, %f2304}, vd;\n}\nex2.approx.ftz.f32 %f2311, %f2295;\nex2.approx.ftz.f32 %f2313, %f2296;\nex2.approx.ftz.f32 %f2315, %f2303;\nex2.approx.ftz.f32 %f2317, %f2304;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2285, %f2286}; mov.b64 vb, {%f2311, %f2313};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2319, %f2320}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2319, %f2320}; mov.b64 vb, {%f2315, %f2317};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2325, %f2326}, vd;\n}\ncvt.rn.bf16x2.f32 %r615, %f2313, %f2311;\ncvt.rn.bf16x2.f32 %r616, %f2317, %f2315;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4198, %f4197}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2335, %f2336}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4196, %f4195}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2343, %f2344}, vd;\n}\nex2.approx.ftz.f32 %f2351, %f2335;\n"
    "ex2.approx.ftz.f32 %f2353, %f2336;\nex2.approx.ftz.f32 %f2355, %f2343;\nex2.approx.ftz.f32 %f2357, %f2344;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2325, %f2326}; mov.b64 vb, {%f2351, %f2353};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2359, %f2360}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2359, %f2360}; mov.b64 vb, {%f2355, %f2357};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2365, %f2366}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r617, %f2353, %f2351;\ncvt.rn.bf16x2.f32 %r618, %f2357, %f2355;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4194, %f4193}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2375, %f2376}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4192, %f4191}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2383, %f2384}, vd;\n}\nex2.approx.ftz.f32 %f2391, %f2375;\nex2.approx.ftz.f32 %f2393, %f2376;\nex2.approx.ftz.f32 %f2395, %f2383;\nex2.approx.ftz.f32 %f2397, %f2384;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2365, %f2366}; mov.b64 vb, {%f2391, %f2393};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2399, %f2400}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2399, %f2400}; mov.b64 vb, {%f2395, %f2397};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2405, %f2406}, vd;\n}\ncvt.rn.bf16x2.f32 %r619, %f2393, %f2391;\ncvt.rn.bf16x2.f32 %r620, %f2397, %f2395;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4190, %f4189}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2415, %f2416}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4188, %f4187}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2423, %f2424}, vd;\n}\nex2.approx.ftz.f32 %f2431, %f2415;\n"
    "ex2.approx.ftz.f32 %f2433, %f2416;\nex2.approx.ftz.f32 %f2435, %f2423;\nex2.approx.ftz.f32 %f2437, %f2424;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2405, %f2406}; mov.b64 vb, {%f2431, %f2433};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2439, %f2440}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2439, %f2440}; mov.b64 vb, {%f2435, %f2437};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2445, %f2446}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r621, %f2433, %f2431;\ncvt.rn.bf16x2.f32 %r622, %f2437, %f2435;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4186, %f4185}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2455, %f2456}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4184, %f4183}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2463, %f2464}, vd;\n}\nex2.approx.ftz.f32 %f2471, %f2455;\nex2.approx.ftz.f32 %f2473, %f2456;\nex2.approx.ftz.f32 %f2475, %f2463;\nex2.approx.ftz.f32 %f2477, %f2464;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2445, %f2446}; mov.b64 vb, {%f2471, %f2473};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2479, %f2480}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2479, %f2480}; mov.b64 vb, {%f2475, %f2477};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2485, %f2486}, vd;\n}\ncvt.rn.bf16x2.f32 %r623, %f2473, %f2471;\ncvt.rn.bf16x2.f32 %r624, %f2477, %f2475;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4182, %f4181}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2495, %f2496}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4180, %f4179}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2503, %f2504}, vd;\n}\nex2.approx.ftz.f32 %f2511, %f2495;\n"
    "ex2.approx.ftz.f32 %f2513, %f2496;\nex2.approx.ftz.f32 %f2515, %f2503;\nex2.approx.ftz.f32 %f2517, %f2504;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2485, %f2486}; mov.b64 vb, {%f2511, %f2513};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2519, %f2520}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2519, %f2520}; mov.b64 vb, {%f2515, %f2517};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2525, %f2526}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r625, %f2513, %f2511;\ncvt.rn.bf16x2.f32 %r626, %f2517, %f2515;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4178, %f4177}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2535, %f2536}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4176, %f4175}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2543, %f2544}, vd;\n}\nex2.approx.ftz.f32 %f2551, %f2535;\nex2.approx.ftz.f32 %f2553, %f2536;\nex2.approx.ftz.f32 %f2555, %f2543;\nex2.approx.ftz.f32 %f2557, %f2544;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2525, %f2526}; mov.b64 vb, {%f2551, %f2553};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2559, %f2560}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2559, %f2560}; mov.b64 vb, {%f2555, %f2557};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2565, %f2566}, vd;\n}\ncvt.rn.bf16x2.f32 %r627, %f2553, %f2551;\ncvt.rn.bf16x2.f32 %r628, %f2557, %f2555;\nadd.s32 %r629, %r235, 32;\n"
    "tcgen05.st.sync.aligned.32x32b.x16.b32 [%r629], {%r613,%r614,%r615,%r616,%r617,%r618,%r619,%r620,%r621,%r622,%r623,%r624,%r625,%r626,%r627,%r628};\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4238, %f4237}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2575, %f2576}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4236, %f4235}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2583, %f2584}, vd;\n}\nex2.approx.ftz.f32 %f2591, %f2575;\n"
    "ex2.approx.ftz.f32 %f2593, %f2576;\nex2.approx.ftz.f32 %f2595, %f2583;\nex2.approx.ftz.f32 %f2597, %f2584;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2565, %f2566}; mov.b64 vb, {%f2591, %f2593};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2599, %f2600}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2599, %f2600}; mov.b64 vb, {%f2595, %f2597};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2605, %f2606}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r646, %f2593, %f2591;\ncvt.rn.bf16x2.f32 %r647, %f2597, %f2595;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4234, %f4233}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2615, %f2616}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4232, %f4231}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2623, %f2624}, vd;\n}\nex2.approx.ftz.f32 %f2631, %f2615;\nex2.approx.ftz.f32 %f2633, %f2616;\nex2.approx.ftz.f32 %f2635, %f2623;\nex2.approx.ftz.f32 %f2637, %f2624;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2605, %f2606}; mov.b64 vb, {%f2631, %f2633};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2639, %f2640}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2639, %f2640}; mov.b64 vb, {%f2635, %f2637};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2645, %f2646}, vd;\n}\ncvt.rn.bf16x2.f32 %r648, %f2633, %f2631;\ncvt.rn.bf16x2.f32 %r649, %f2637, %f2635;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4230, %f4229}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2655, %f2656}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4228, %f4227}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2663, %f2664}, vd;\n}\nex2.approx.ftz.f32 %f2671, %f2655;\n"
    "ex2.approx.ftz.f32 %f2673, %f2656;\nex2.approx.ftz.f32 %f2675, %f2663;\nex2.approx.ftz.f32 %f2677, %f2664;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2645, %f2646}; mov.b64 vb, {%f2671, %f2673};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2679, %f2680}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2679, %f2680}; mov.b64 vb, {%f2675, %f2677};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2685, %f2686}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r650, %f2673, %f2671;\ncvt.rn.bf16x2.f32 %r651, %f2677, %f2675;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4226, %f4225}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2695, %f2696}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4224, %f4223}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2703, %f2704}, vd;\n}\nex2.approx.ftz.f32 %f2711, %f2695;\nex2.approx.ftz.f32 %f2713, %f2696;\nex2.approx.ftz.f32 %f2715, %f2703;\nex2.approx.ftz.f32 %f2717, %f2704;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2685, %f2686}; mov.b64 vb, {%f2711, %f2713};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2719, %f2720}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2719, %f2720}; mov.b64 vb, {%f2715, %f2717};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2725, %f2726}, vd;\n}\ncvt.rn.bf16x2.f32 %r652, %f2713, %f2711;\ncvt.rn.bf16x2.f32 %r653, %f2717, %f2715;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4222, %f4221}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2735, %f2736}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4220, %f4219}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2743, %f2744}, vd;\n}\nex2.approx.ftz.f32 %f2751, %f2735;\n"
    "ex2.approx.ftz.f32 %f2753, %f2736;\nex2.approx.ftz.f32 %f2755, %f2743;\nex2.approx.ftz.f32 %f2757, %f2744;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2725, %f2726}; mov.b64 vb, {%f2751, %f2753};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2759, %f2760}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2759, %f2760}; mov.b64 vb, {%f2755, %f2757};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2765, %f2766}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r654, %f2753, %f2751;\ncvt.rn.bf16x2.f32 %r655, %f2757, %f2755;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4218, %f4217}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2775, %f2776}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4216, %f4215}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2783, %f2784}, vd;\n}\nex2.approx.ftz.f32 %f2791, %f2775;\nex2.approx.ftz.f32 %f2793, %f2776;\nex2.approx.ftz.f32 %f2795, %f2783;\nex2.approx.ftz.f32 %f2797, %f2784;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2765, %f2766}; mov.b64 vb, {%f2791, %f2793};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2799, %f2800}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2799, %f2800}; mov.b64 vb, {%f2795, %f2797};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2805, %f2806}, vd;\n}\ncvt.rn.bf16x2.f32 %r656, %f2793, %f2791;\ncvt.rn.bf16x2.f32 %r657, %f2797, %f2795;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4214, %f4213}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2815, %f2816}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f4212, %f4211}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2823, %f2824}, vd;\n}\nex2.approx.ftz.f32 %f2831, %f2815;\n"
    "ex2.approx.ftz.f32 %f2833, %f2816;\nex2.approx.ftz.f32 %f2835, %f2823;\nex2.approx.ftz.f32 %f2837, %f2824;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2805, %f2806}; mov.b64 vb, {%f2831, %f2833};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2839, %f2840}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2839, %f2840}; mov.b64 vb, {%f2835, %f2837};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2845, %f2846}, vd;\n}\n"
    "cvt.rn.bf16x2.f32 %r658, %f2833, %f2831;\ncvt.rn.bf16x2.f32 %r659, %f2837, %f2835;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4210, %f4209}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\n"
    "fma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2855, %f2856}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f4208, %f4207}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f2870, %f2870};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2863, %f2864}, vd;\n}\nex2.approx.ftz.f32 %f2871, %f2855;\nex2.approx.ftz.f32 %f2873, %f2856;\nex2.approx.ftz.f32 %f2875, %f2863;\nex2.approx.ftz.f32 %f2877, %f2864;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2845, %f2846}; mov.b64 vb, {%f2871, %f2873};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2879, %f2880}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2879, %f2880}; mov.b64 vb, {%f2875, %f2877};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2885, %f2886}, vd;\n}\ncvt.rn.bf16x2.f32 %r660, %f2873, %f2871;\ncvt.rn.bf16x2.f32 %r661, %f2877, %f2875;\nadd.s32 %r662, %r235, 48;\n"
    "tcgen05.st.sync.aligned.32x32b.x16.b32 [%r662], {%r646,%r647,%r648,%r649,%r650,%r651,%r652,%r653,%r654,%r655,%r656,%r657,%r658,%r659,%r660,%r661};\ntcgen05.wait::st.sync.aligned;\nadd.ftz.f32 %f2897, %f2886, %f2885;\n"
    "fma.rn.ftz.f32 %f4294, %f4294, %f4292, %f2897;\nsetp.eq.s32 %p177, %r1434, 0;\n@%p177 bra $L__BB1_135;\nsetp.neu.ftz.f32 %p178, %f4292, 0f3F800000;\nselp.u32 %r681, 1, 0, %p178;\nmov.b32 %r680, -1;\n{\n.reg .pred p, q;\n"
    "setp.ne.s32 p, %r681, 0;\nvote.sync.any.pred q, p, %r680;\nselp.s32 %r679, 1, 0, q;\n}\nsetp.eq.s32 %p179, %r679, 0;\n@%p179 bra $L__BB1_135;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f2898,%f2899,%f2900,%f2901,%f2902,%f2903,%f2904,%f2905,%f2906,%f2907,%f2908,%f2909,%f2910,%f2911,%f2912,%f2913,%f2914,%f2915,%f2916,%f2917,%f2918,%f2919,%f2920,%f2921,%f2922,%f2923,%f2924,%f2925,%f2926,%f2927,%f2928,%f2929}, [%r234];\n"
    "tcgen05.wait::ld.sync.aligned;\nmov.f32 %f3633, 0f00000000;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2898, %f2899}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2930, %f2931}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2900, %f2901}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2938, %f2939}, vd;\n}\n"
    "{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2902, %f2903}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2946, %f2947}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2904, %f2905}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2954, %f2955}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2906, %f2907}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2962, %f2963}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2908, %f2909}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2970, %f2971}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2910, %f2911}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2978, %f2979}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2912, %f2913}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2986, %f2987}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2914, %f2915}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2994, %f2995}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2916, %f2917}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3002, %f3003}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2918, %f2919}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3010, %f3011}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2920, %f2921}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3018, %f3019}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2922, %f2923}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3026, %f3027}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2924, %f2925}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3034, %f3035}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2926, %f2927}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3042, %f3043}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2928, %f2929}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3050, %f3051}, vd;\n}\n"
    "tcgen05.st.sync.aligned.32x32b.x32.b32 [%r234], {%f2930,%f2931,%f2938,%f2939,%f2946,%f2947,%f2954,%f2955,%f2962,%f2963,%f2970,%f2971,%f2978,%f2979,%f2986,%f2987,%f2994,%f2995,%f3002,%f3003,%f3010,%f3011,%f3018,%f3019,%f3026,%f3027,%f3034,%f3035,%f3042,%f3043,%f3050,%f3051};\n"
    "tcgen05.wait::st.sync.aligned;\nadd.s32 %r685, %r234, 32;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f3090,%f3091,%f3092,%f3093,%f3094,%f3095,%f3096,%f3097,%f3098,%f3099,%f3100,%f3101,%f3102,%f3103,%f3104,%f3105,%f3106,%f3107,%f3108,%f3109,%f3110,%f3111,%f3112,%f3113,%f3114,%f3115,%f3116,%f3117,%f3118,%f3119,%f3120,%f3121}, [%r685];\n"
    "tcgen05.wait::ld.sync.aligned;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3090, %f3091}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3122, %f3123}, vd;\n}\n{\n"
    ".reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3092, %f3093}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3130, %f3131}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3094, %f3095}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3138, %f3139}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3096, %f3097}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3146, %f3147}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3098, %f3099}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3154, %f3155}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3100, %f3101}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3162, %f3163}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3102, %f3103}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3170, %f3171}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3104, %f3105}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3178, %f3179}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3106, %f3107}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3186, %f3187}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3108, %f3109}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3194, %f3195}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3110, %f3111}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3202, %f3203}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3112, %f3113}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3210, %f3211}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3114, %f3115}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3218, %f3219}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3116, %f3117}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3226, %f3227}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3118, %f3119}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3234, %f3235}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3120, %f3121}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3242, %f3243}, vd;\n}\n"
    "tcgen05.st.sync.aligned.32x32b.x32.b32 [%r685], {%f3122,%f3123,%f3130,%f3131,%f3138,%f3139,%f3146,%f3147,%f3154,%f3155,%f3162,%f3163,%f3170,%f3171,%f3178,%f3179,%f3186,%f3187,%f3194,%f3195,%f3202,%f3203,%f3210,%f3211,%f3218,%f3219,%f3226,%f3227,%f3234,%f3235,%f3242,%f3243};\n"
    "tcgen05.wait::st.sync.aligned;\nadd.s32 %r687, %r234, 64;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f3282,%f3283,%f3284,%f3285,%f3286,%f3287,%f3288,%f3289,%f3290,%f3291,%f3292,%f3293,%f3294,%f3295,%f3296,%f3297,%f3298,%f3299,%f3300,%f3301,%f3302,%f3303,%f3304,%f3305,%f3306,%f3307,%f3308,%f3309,%f3310,%f3311,%f3312,%f3313}, [%r687];\n"
    "tcgen05.wait::ld.sync.aligned;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3282, %f3283}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3314, %f3315}, vd;\n}\n{\n"
    ".reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3284, %f3285}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3322, %f3323}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3286, %f3287}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3330, %f3331}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3288, %f3289}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3338, %f3339}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3290, %f3291}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3346, %f3347}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3292, %f3293}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3354, %f3355}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3294, %f3295}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3362, %f3363}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3296, %f3297}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3370, %f3371}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3298, %f3299}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3378, %f3379}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3300, %f3301}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3386, %f3387}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3302, %f3303}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3394, %f3395}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3304, %f3305}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3402, %f3403}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3306, %f3307}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3410, %f3411}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3308, %f3309}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3418, %f3419}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3310, %f3311}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3426, %f3427}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3312, %f3313}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3434, %f3435}, vd;\n}\n"
    "tcgen05.st.sync.aligned.32x32b.x32.b32 [%r687], {%f3314,%f3315,%f3322,%f3323,%f3330,%f3331,%f3338,%f3339,%f3346,%f3347,%f3354,%f3355,%f3362,%f3363,%f3370,%f3371,%f3378,%f3379,%f3386,%f3387,%f3394,%f3395,%f3402,%f3403,%f3410,%f3411,%f3418,%f3419,%f3426,%f3427,%f3434,%f3435};\n"
    "tcgen05.wait::st.sync.aligned;\nadd.s32 %r689, %r234, 96;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f3474,%f3475,%f3476,%f3477,%f3478,%f3479,%f3480,%f3481,%f3482,%f3483,%f3484,%f3485,%f3486,%f3487,%f3488,%f3489,%f3490,%f3491,%f3492,%f3493,%f3494,%f3495,%f3496,%f3497,%f3498,%f3499,%f3500,%f3501,%f3502,%f3503,%f3504,%f3505}, [%r689];\n"
    "tcgen05.wait::ld.sync.aligned;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3474, %f3475}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3506, %f3507}, vd;\n}\n{\n"
    ".reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3476, %f3477}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3514, %f3515}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3478, %f3479}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3522, %f3523}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3480, %f3481}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3530, %f3531}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3482, %f3483}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3538, %f3539}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3484, %f3485}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3546, %f3547}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3486, %f3487}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3554, %f3555}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3488, %f3489}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3562, %f3563}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3490, %f3491}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3570, %f3571}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3492, %f3493}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3578, %f3579}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3494, %f3495}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3586, %f3587}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3496, %f3497}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3594, %f3595}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3498, %f3499}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3602, %f3603}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3500, %f3501}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3610, %f3611}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3502, %f3503}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3618, %f3619}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3504, %f3505}; mov.b64 vb, {%f4292, %f4292}; mov.b64 vc, {%f3633, %f3633};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3626, %f3627}, vd;\n}\n"
    "tcgen05.st.sync.aligned.32x32b.x32.b32 [%r689], {%f3506,%f3507,%f3514,%f3515,%f3522,%f3523,%f3530,%f3531,%f3538,%f3539,%f3546,%f3547,%f3554,%f3555,%f3562,%f3563,%f3570,%f3571,%f3578,%f3579,%f3586,%f3587,%f3594,%f3595,%f3602,%f3603,%f3610,%f3611,%f3618,%f3619,%f3626,%f3627};\n"
    "tcgen05.wait::st.sync.aligned;\n$L__BB1_135:\ntcgen05.fence::before_thread_sync;\nmbarrier.arrive.shared::cluster.b64 _, [%r356];\nadd.s32 %r1434, %r1434, 1;\nadd.s32 %r1437, %r1434, %r1432;\n"
    "setp.ne.s32 %p180, %r1434, %r250;\n@%p180 bra $L__BB1_117;\n$L__BB1_136:\nmov.u32 %r1432, %r1437;\nsetp.lt.s32 %p181, %r250, 1;\n@%p181 bra $L__BB1_138;\nand.b32 %r692, %r1431, 1;\n{\n.reg .pred p;\nL_W_57:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r238], %r692, 10000000;\n@!p bra L_W_57;\n}\ntcgen05.fence::after_thread_sync;\nadd.s32 %r1431, %r1431, 1;\n$L__BB1_138:\nsetp.eq.ftz.f32 %p182, %f4294, 0f00000000;\n"
    "mov.f32 %f4295, 0f00000000;\n@%p182 bra $L__BB1_140;\nrcp.rn.f32 %f4295, %f4294;\n$L__BB1_140:\nld.param.u32 %r1359, [fa4_fwd_cg2_bf16_bshd_d128_param_10];\nsetp.lt.s32 %p183, %r250, 1;\ncvt.s64.s32 %rd28, %r248;\n"
    "mul.wide.s32 %rd51, %r248, %r278;\ncvt.s64.s32 %rd30, %r252;\nadd.s64 %rd52, %rd51, %rd30;\ncvt.s64.s32 %rd31, %r1359;\ncvt.s64.s32 %rd32, %r249;\nmad.lo.s64 %rd53, %rd52, %rd31, %rd32;\nshl.b64 %rd33, %rd53, 7;\n"
    "mov.f32 %f4296, 0f00000000;\nmov.f32 %f4297, %f4296;\nmov.f32 %f4298, %f4296;\nmov.f32 %f4299, %f4296;\nmov.f32 %f4300, %f4296;\nmov.f32 %f4301, %f4296;\nmov.f32 %f4302, %f4296;\nmov.f32 %f4303, %f4296;\n"
    "mov.f32 %f4304, %f4296;\nmov.f32 %f4305, %f4296;\nmov.f32 %f4306, %f4296;\nmov.f32 %f4307, %f4296;\nmov.f32 %f4308, %f4296;\nmov.f32 %f4309, %f4296;\nmov.f32 %f4310, %f4296;\nmov.f32 %f4311, %f4296;\n"
    "mov.f32 %f4312, %f4296;\nmov.f32 %f4313, %f4296;\nmov.f32 %f4314, %f4296;\nmov.f32 %f4315, %f4296;\nmov.f32 %f4316, %f4296;\nmov.f32 %f4317, %f4296;\nmov.f32 %f4318, %f4296;\nmov.f32 %f4319, %f4296;\n"
    "mov.f32 %f4320, %f4296;\nmov.f32 %f4321, %f4296;\nmov.f32 %f4322, %f4296;\nmov.f32 %f4323, %f4296;\nmov.f32 %f4324, %f4296;\nmov.f32 %f4325, %f4296;\nmov.f32 %f4326, %f4296;\nmov.f32 %f4327, %f4296;\n"
    "@%p183 bra $L__BB1_142;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4327,%f4326,%f4325,%f4324,%f4323,%f4322,%f4321,%f4320,%f4319,%f4318,%f4317,%f4316,%f4315,%f4314,%f4313,%f4312,%f4311,%f4310,%f4309,%f4308,%f4307,%f4306,%f4305,%f4304,%f4303,%f4302,%f4301,%f4300,%f4299,%f4298,%f4297,%f4296}, [%r234];\n"
    "tcgen05.wait::ld.sync.aligned;\n$L__BB1_142:\nld.param.u64 %rd201, [fa4_fwd_cg2_bf16_bshd_d128_param_6];\ncvta.to.global.u64 %rd54, %rd201;\nshl.b64 %rd55, %rd33, 1;\nadd.s64 %rd34, %rd54, %rd55;\n"
    "setp.ge.s32 %p184, %r252, %r278;\nmov.f32 %f4362, 0f00000000;\nmov.f32 %f4363, %f4362;\n@%p184 bra $L__BB1_144;\nmul.ftz.f32 %f3715, %f4295, %f4327;\nmul.ftz.f32 %f3716, %f4295, %f4326;\n"
    "mul.ftz.f32 %f3717, %f4295, %f4325;\nmul.ftz.f32 %f3718, %f4295, %f4324;\nmul.ftz.f32 %f3719, %f4295, %f4323;\nmul.ftz.f32 %f3720, %f4295, %f4322;\nmul.ftz.f32 %f3721, %f4295, %f4321;\n"
    "mul.ftz.f32 %f3722, %f4295, %f4320;\nadd.ftz.f32 %f3707, %f3715, %f3717;\nadd.ftz.f32 %f3708, %f3716, %f3718;\nmov.f32 %f3706, 0f00000000;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f3706, %f3706}; mov.b64 vb, {%f3707, %f3708};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3703, %f3704}, vd;\n}\nadd.ftz.f32 %f3713, %f3719, %f3721;\nadd.ftz.f32 %f3714, %f3720, %f3722;\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f3703, %f3704}; mov.b64 vb, {%f3713, %f3714};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3709, %f3710}, vd;\n}\ncvt.rn.bf16x2.f32 %r694, %f3716, %f3715;\n"
    "cvt.rn.bf16x2.f32 %r695, %f3718, %f3717;\ncvt.rn.bf16x2.f32 %r696, %f3720, %f3719;\ncvt.rn.bf16x2.f32 %r697, %f3722, %f3721;\nst.global.v4.u32 [%rd34], {%r694, %r695, %r696, %r697};\nmul.ftz.f32 %f3735, %f4295, %f4319;\n"
    "mul.ftz.f32 %f3736, %f4295, %f4318;\nmul.ftz.f32 %f3737, %f4295, %f4317;\nmul.ftz.f32 %f3738, %f4295, %f4316;\nmul.ftz.f32 %f3739, %f4295, %f4315;\nmul.ftz.f32 %f3740, %f4295, %f4314;\n"
    "mul.ftz.f32 %f3741, %f4295, %f4313;\nmul.ftz.f32 %f3742, %f4295, %f4312;\nadd.ftz.f32 %f3727, %f3735, %f3737;\nadd.ftz.f32 %f3728, %f3736, %f3738;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f3709, %f3710}; mov.b64 vb, {%f3727, %f3728};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3723, %f3724}, vd;\n}\nadd.ftz.f32 %f3733, %f3739, %f3741;\nadd.ftz.f32 %f3734, %f3740, %f3742;\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f3723, %f3724}; mov.b64 vb, {%f3733, %f3734};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3729, %f3730}, vd;\n}\ncvt.rn.bf16x2.f32 %r698, %f3736, %f3735;\n"
    "cvt.rn.bf16x2.f32 %r699, %f3738, %f3737;\ncvt.rn.bf16x2.f32 %r700, %f3740, %f3739;\ncvt.rn.bf16x2.f32 %r701, %f3742, %f3741;\nst.global.v4.u32 [%rd34+16], {%r698, %r699, %r700, %r701};\n"
    "mul.ftz.f32 %f3755, %f4295, %f4311;\nmul.ftz.f32 %f3756, %f4295, %f4310;\nmul.ftz.f32 %f3757, %f4295, %f4309;\nmul.ftz.f32 %f3758, %f4295, %f4308;\nmul.ftz.f32 %f3759, %f4295, %f4307;\n"
    "mul.ftz.f32 %f3760, %f4295, %f4306;\nmul.ftz.f32 %f3761, %f4295, %f4305;\nmul.ftz.f32 %f3762, %f4295, %f4304;\nadd.ftz.f32 %f3747, %f3755, %f3757;\nadd.ftz.f32 %f3748, %f3756, %f3758;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f3729, %f3730}; mov.b64 vb, {%f3747, %f3748};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3743, %f3744}, vd;\n}\nadd.ftz.f32 %f3753, %f3759, %f3761;\nadd.ftz.f32 %f3754, %f3760, %f3762;\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f3743, %f3744}; mov.b64 vb, {%f3753, %f3754};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3749, %f3750}, vd;\n}\ncvt.rn.bf16x2.f32 %r702, %f3756, %f3755;\n"
    "cvt.rn.bf16x2.f32 %r703, %f3758, %f3757;\ncvt.rn.bf16x2.f32 %r704, %f3760, %f3759;\ncvt.rn.bf16x2.f32 %r705, %f3762, %f3761;\nst.global.v4.u32 [%rd34+32], {%r702, %r703, %r704, %r705};\n"
    "mul.ftz.f32 %f3775, %f4295, %f4303;\nmul.ftz.f32 %f3776, %f4295, %f4302;\nmul.ftz.f32 %f3777, %f4295, %f4301;\nmul.ftz.f32 %f3778, %f4295, %f4300;\nmul.ftz.f32 %f3779, %f4295, %f4299;\n"
    "mul.ftz.f32 %f3780, %f4295, %f4298;\nmul.ftz.f32 %f3781, %f4295, %f4297;\nmul.ftz.f32 %f3782, %f4295, %f4296;\nadd.ftz.f32 %f3767, %f3775, %f3777;\nadd.ftz.f32 %f3768, %f3776, %f3778;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f3749, %f3750}; mov.b64 vb, {%f3767, %f3768};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3763, %f3764}, vd;\n}\nadd.ftz.f32 %f3773, %f3779, %f3781;\nadd.ftz.f32 %f3774, %f3780, %f3782;\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f3763, %f3764}; mov.b64 vb, {%f3773, %f3774};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4363, %f4362}, vd;\n}\ncvt.rn.bf16x2.f32 %r706, %f3776, %f3775;\n"
    "cvt.rn.bf16x2.f32 %r707, %f3778, %f3777;\ncvt.rn.bf16x2.f32 %r708, %f3780, %f3779;\ncvt.rn.bf16x2.f32 %r709, %f3782, %f3781;\nst.global.v4.u32 [%rd34+48], {%r706, %r707, %r708, %r709};\n$L__BB1_144:\n"
    "setp.lt.s32 %p185, %r250, 1;\nmov.f32 %f4330, 0f00000000;\nmov.f32 %f4331, %f4330;\nmov.f32 %f4332, %f4330;\nmov.f32 %f4333, %f4330;\nmov.f32 %f4334, %f4330;\nmov.f32 %f4335, %f4330;\nmov.f32 %f4336, %f4330;\n"
    "mov.f32 %f4337, %f4330;\nmov.f32 %f4338, %f4330;\nmov.f32 %f4339, %f4330;\nmov.f32 %f4340, %f4330;\nmov.f32 %f4341, %f4330;\nmov.f32 %f4342, %f4330;\nmov.f32 %f4343, %f4330;\nmov.f32 %f4344, %f4330;\n"
    "mov.f32 %f4345, %f4330;\nmov.f32 %f4346, %f4330;\nmov.f32 %f4347, %f4330;\nmov.f32 %f4348, %f4330;\nmov.f32 %f4349, %f4330;\nmov.f32 %f4350, %f4330;\nmov.f32 %f4351, %f4330;\nmov.f32 %f4352, %f4330;\n"
    "mov.f32 %f4353, %f4330;\nmov.f32 %f4354, %f4330;\nmov.f32 %f4355, %f4330;\nmov.f32 %f4356, %f4330;\nmov.f32 %f4357, %f4330;\nmov.f32 %f4358, %f4330;\nmov.f32 %f4359, %f4330;\nmov.f32 %f4360, %f4330;\n"
    "mov.f32 %f4361, %f4330;\n@%p185 bra $L__BB1_146;\nadd.s32 %r710, %r234, 32;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4361,%f4360,%f4359,%f4358,%f4357,%f4356,%f4355,%f4354,%f4353,%f4352,%f4351,%f4350,%f4349,%f4348,%f4347,%f4346,%f4345,%f4344,%f4343,%f4342,%f4341,%f4340,%f4339,%f4338,%f4337,%f4336,%f4335,%f4334,%f4333,%f4332,%f4331,%f4330}, [%r710];\n"
    "tcgen05.wait::ld.sync.aligned;\n$L__BB1_146:\nsetp.ge.s32 %p186, %r252, %r278;\n@%p186 bra $L__BB1_148;\nmul.ftz.f32 %f3828, %f4295, %f4361;\nmul.ftz.f32 %f3829, %f4295, %f4360;\nmul.ftz.f32 %f3830, %f4295, %f4359;\n"
    "mul.ftz.f32 %f3831, %f4295, %f4358;\nmul.ftz.f32 %f3832, %f4295, %f4357;\nmul.ftz.f32 %f3833, %f4295, %f4356;\nmul.ftz.f32 %f3834, %f4295, %f4355;\nmul.ftz.f32 %f3835, %f4295, %f4354;\n"
    "add.ftz.f32 %f3820, %f3828, %f3830;\nadd.ftz.f32 %f3821, %f3829, %f3831;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4363, %f4362}; mov.b64 vb, {%f3820, %f3821};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3816, %f3817}, vd;\n"
    "}\nadd.ftz.f32 %f3826, %f3832, %f3834;\nadd.ftz.f32 %f3827, %f3833, %f3835;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3816, %f3817}; mov.b64 vb, {%f3826, %f3827};\nadd.rn.f32x2 vd, va, vb;\n"
    "mov.b64 {%f3822, %f3823}, vd;\n}\ncvt.rn.bf16x2.f32 %r711, %f3829, %f3828;\ncvt.rn.bf16x2.f32 %r712, %f3831, %f3830;\ncvt.rn.bf16x2.f32 %r713, %f3833, %f3832;\ncvt.rn.bf16x2.f32 %r714, %f3835, %f3834;\n"
    "st.global.v4.u32 [%rd34+64], {%r711, %r712, %r713, %r714};\nmul.ftz.f32 %f3848, %f4295, %f4353;\nmul.ftz.f32 %f3849, %f4295, %f4352;\nmul.ftz.f32 %f3850, %f4295, %f4351;\nmul.ftz.f32 %f3851, %f4295, %f4350;\n"
    "mul.ftz.f32 %f3852, %f4295, %f4349;\nmul.ftz.f32 %f3853, %f4295, %f4348;\nmul.ftz.f32 %f3854, %f4295, %f4347;\nmul.ftz.f32 %f3855, %f4295, %f4346;\nadd.ftz.f32 %f3840, %f3848, %f3850;\n"
    "add.ftz.f32 %f3841, %f3849, %f3851;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3822, %f3823}; mov.b64 vb, {%f3840, %f3841};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3836, %f3837}, vd;\n}\n"
    "add.ftz.f32 %f3846, %f3852, %f3854;\nadd.ftz.f32 %f3847, %f3853, %f3855;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3836, %f3837}; mov.b64 vb, {%f3846, %f3847};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3842, %f3843}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r715, %f3849, %f3848;\ncvt.rn.bf16x2.f32 %r716, %f3851, %f3850;\ncvt.rn.bf16x2.f32 %r717, %f3853, %f3852;\ncvt.rn.bf16x2.f32 %r718, %f3855, %f3854;\n"
    "st.global.v4.u32 [%rd34+80], {%r715, %r716, %r717, %r718};\nmul.ftz.f32 %f3868, %f4295, %f4345;\nmul.ftz.f32 %f3869, %f4295, %f4344;\nmul.ftz.f32 %f3870, %f4295, %f4343;\nmul.ftz.f32 %f3871, %f4295, %f4342;\n"
    "mul.ftz.f32 %f3872, %f4295, %f4341;\nmul.ftz.f32 %f3873, %f4295, %f4340;\nmul.ftz.f32 %f3874, %f4295, %f4339;\nmul.ftz.f32 %f3875, %f4295, %f4338;\nadd.ftz.f32 %f3860, %f3868, %f3870;\n"
    "add.ftz.f32 %f3861, %f3869, %f3871;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3842, %f3843}; mov.b64 vb, {%f3860, %f3861};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3856, %f3857}, vd;\n}\n"
    "add.ftz.f32 %f3866, %f3872, %f3874;\nadd.ftz.f32 %f3867, %f3873, %f3875;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3856, %f3857}; mov.b64 vb, {%f3866, %f3867};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3862, %f3863}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r719, %f3869, %f3868;\ncvt.rn.bf16x2.f32 %r720, %f3871, %f3870;\ncvt.rn.bf16x2.f32 %r721, %f3873, %f3872;\ncvt.rn.bf16x2.f32 %r722, %f3875, %f3874;\n"
    "st.global.v4.u32 [%rd34+96], {%r719, %r720, %r721, %r722};\nmul.ftz.f32 %f3888, %f4295, %f4337;\nmul.ftz.f32 %f3889, %f4295, %f4336;\nmul.ftz.f32 %f3890, %f4295, %f4335;\nmul.ftz.f32 %f3891, %f4295, %f4334;\n"
    "mul.ftz.f32 %f3892, %f4295, %f4333;\nmul.ftz.f32 %f3893, %f4295, %f4332;\nmul.ftz.f32 %f3894, %f4295, %f4331;\nmul.ftz.f32 %f3895, %f4295, %f4330;\nadd.ftz.f32 %f3880, %f3888, %f3890;\n"
    "add.ftz.f32 %f3881, %f3889, %f3891;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3862, %f3863}; mov.b64 vb, {%f3880, %f3881};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3876, %f3877}, vd;\n}\n"
    "add.ftz.f32 %f3886, %f3892, %f3894;\nadd.ftz.f32 %f3887, %f3893, %f3895;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3876, %f3877}; mov.b64 vb, {%f3886, %f3887};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4363, %f4362}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r723, %f3889, %f3888;\ncvt.rn.bf16x2.f32 %r724, %f3891, %f3890;\ncvt.rn.bf16x2.f32 %r725, %f3893, %f3892;\ncvt.rn.bf16x2.f32 %r726, %f3895, %f3894;\n"
    "st.global.v4.u32 [%rd34+112], {%r723, %r724, %r725, %r726};\n$L__BB1_148:\nsetp.lt.s32 %p187, %r250, 1;\nmov.f32 %f4364, 0f00000000;\nmov.f32 %f4365, %f4364;\nmov.f32 %f4366, %f4364;\nmov.f32 %f4367, %f4364;\n"
    "mov.f32 %f4368, %f4364;\nmov.f32 %f4369, %f4364;\nmov.f32 %f4370, %f4364;\nmov.f32 %f4371, %f4364;\nmov.f32 %f4372, %f4364;\nmov.f32 %f4373, %f4364;\nmov.f32 %f4374, %f4364;\nmov.f32 %f4375, %f4364;\n"
    "mov.f32 %f4376, %f4364;\nmov.f32 %f4377, %f4364;\nmov.f32 %f4378, %f4364;\nmov.f32 %f4379, %f4364;\nmov.f32 %f4380, %f4364;\nmov.f32 %f4381, %f4364;\nmov.f32 %f4382, %f4364;\nmov.f32 %f4383, %f4364;\n"
    "mov.f32 %f4384, %f4364;\nmov.f32 %f4385, %f4364;\nmov.f32 %f4386, %f4364;\nmov.f32 %f4387, %f4364;\nmov.f32 %f4388, %f4364;\nmov.f32 %f4389, %f4364;\nmov.f32 %f4390, %f4364;\nmov.f32 %f4391, %f4364;\n"
    "mov.f32 %f4392, %f4364;\nmov.f32 %f4393, %f4364;\nmov.f32 %f4394, %f4364;\nmov.f32 %f4395, %f4364;\n@%p187 bra $L__BB1_150;\nadd.s32 %r727, %r234, 64;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4395,%f4394,%f4393,%f4392,%f4391,%f4390,%f4389,%f4388,%f4387,%f4386,%f4385,%f4384,%f4383,%f4382,%f4381,%f4380,%f4379,%f4378,%f4377,%f4376,%f4375,%f4374,%f4373,%f4372,%f4371,%f4370,%f4369,%f4368,%f4367,%f4366,%f4365,%f4364}, [%r727];\n"
    "tcgen05.wait::ld.sync.aligned;\n$L__BB1_150:\nsetp.ge.s32 %p188, %r252, %r278;\n@%p188 bra $L__BB1_152;\nmul.ftz.f32 %f3941, %f4295, %f4395;\nmul.ftz.f32 %f3942, %f4295, %f4394;\nmul.ftz.f32 %f3943, %f4295, %f4393;\n"
    "mul.ftz.f32 %f3944, %f4295, %f4392;\nmul.ftz.f32 %f3945, %f4295, %f4391;\nmul.ftz.f32 %f3946, %f4295, %f4390;\nmul.ftz.f32 %f3947, %f4295, %f4389;\nmul.ftz.f32 %f3948, %f4295, %f4388;\n"
    "add.ftz.f32 %f3933, %f3941, %f3943;\nadd.ftz.f32 %f3934, %f3942, %f3944;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4363, %f4362}; mov.b64 vb, {%f3933, %f3934};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3929, %f3930}, vd;\n"
    "}\nadd.ftz.f32 %f3939, %f3945, %f3947;\nadd.ftz.f32 %f3940, %f3946, %f3948;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3929, %f3930}; mov.b64 vb, {%f3939, %f3940};\nadd.rn.f32x2 vd, va, vb;\n"
    "mov.b64 {%f3935, %f3936}, vd;\n}\ncvt.rn.bf16x2.f32 %r728, %f3942, %f3941;\ncvt.rn.bf16x2.f32 %r729, %f3944, %f3943;\ncvt.rn.bf16x2.f32 %r730, %f3946, %f3945;\ncvt.rn.bf16x2.f32 %r731, %f3948, %f3947;\n"
    "st.global.v4.u32 [%rd34+128], {%r728, %r729, %r730, %r731};\nmul.ftz.f32 %f3961, %f4295, %f4387;\nmul.ftz.f32 %f3962, %f4295, %f4386;\nmul.ftz.f32 %f3963, %f4295, %f4385;\nmul.ftz.f32 %f3964, %f4295, %f4384;\n"
    "mul.ftz.f32 %f3965, %f4295, %f4383;\nmul.ftz.f32 %f3966, %f4295, %f4382;\nmul.ftz.f32 %f3967, %f4295, %f4381;\nmul.ftz.f32 %f3968, %f4295, %f4380;\nadd.ftz.f32 %f3953, %f3961, %f3963;\n"
    "add.ftz.f32 %f3954, %f3962, %f3964;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3935, %f3936}; mov.b64 vb, {%f3953, %f3954};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3949, %f3950}, vd;\n}\n"
    "add.ftz.f32 %f3959, %f3965, %f3967;\nadd.ftz.f32 %f3960, %f3966, %f3968;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3949, %f3950}; mov.b64 vb, {%f3959, %f3960};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3955, %f3956}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r732, %f3962, %f3961;\ncvt.rn.bf16x2.f32 %r733, %f3964, %f3963;\ncvt.rn.bf16x2.f32 %r734, %f3966, %f3965;\ncvt.rn.bf16x2.f32 %r735, %f3968, %f3967;\n"
    "st.global.v4.u32 [%rd34+144], {%r732, %r733, %r734, %r735};\nmul.ftz.f32 %f3981, %f4295, %f4379;\nmul.ftz.f32 %f3982, %f4295, %f4378;\nmul.ftz.f32 %f3983, %f4295, %f4377;\nmul.ftz.f32 %f3984, %f4295, %f4376;\n"
    "mul.ftz.f32 %f3985, %f4295, %f4375;\nmul.ftz.f32 %f3986, %f4295, %f4374;\nmul.ftz.f32 %f3987, %f4295, %f4373;\nmul.ftz.f32 %f3988, %f4295, %f4372;\nadd.ftz.f32 %f3973, %f3981, %f3983;\n"
    "add.ftz.f32 %f3974, %f3982, %f3984;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3955, %f3956}; mov.b64 vb, {%f3973, %f3974};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3969, %f3970}, vd;\n}\n"
    "add.ftz.f32 %f3979, %f3985, %f3987;\nadd.ftz.f32 %f3980, %f3986, %f3988;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3969, %f3970}; mov.b64 vb, {%f3979, %f3980};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3975, %f3976}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r736, %f3982, %f3981;\ncvt.rn.bf16x2.f32 %r737, %f3984, %f3983;\ncvt.rn.bf16x2.f32 %r738, %f3986, %f3985;\ncvt.rn.bf16x2.f32 %r739, %f3988, %f3987;\n"
    "st.global.v4.u32 [%rd34+160], {%r736, %r737, %r738, %r739};\nmul.ftz.f32 %f4001, %f4295, %f4371;\nmul.ftz.f32 %f4002, %f4295, %f4370;\nmul.ftz.f32 %f4003, %f4295, %f4369;\nmul.ftz.f32 %f4004, %f4295, %f4368;\n"
    "mul.ftz.f32 %f4005, %f4295, %f4367;\nmul.ftz.f32 %f4006, %f4295, %f4366;\nmul.ftz.f32 %f4007, %f4295, %f4365;\nmul.ftz.f32 %f4008, %f4295, %f4364;\nadd.ftz.f32 %f3993, %f4001, %f4003;\n"
    "add.ftz.f32 %f3994, %f4002, %f4004;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3975, %f3976}; mov.b64 vb, {%f3993, %f3994};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3989, %f3990}, vd;\n}\n"
    "add.ftz.f32 %f3999, %f4005, %f4007;\nadd.ftz.f32 %f4000, %f4006, %f4008;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3989, %f3990}; mov.b64 vb, {%f3999, %f4000};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4363, %f4362}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r740, %f4002, %f4001;\ncvt.rn.bf16x2.f32 %r741, %f4004, %f4003;\ncvt.rn.bf16x2.f32 %r742, %f4006, %f4005;\ncvt.rn.bf16x2.f32 %r743, %f4008, %f4007;\n"
    "st.global.v4.u32 [%rd34+176], {%r740, %r741, %r742, %r743};\n$L__BB1_152:\nsetp.lt.s32 %p189, %r250, 1;\nmov.f32 %f4398, 0f00000000;\nmov.f32 %f4399, %f4398;\nmov.f32 %f4400, %f4398;\nmov.f32 %f4401, %f4398;\n"
    "mov.f32 %f4402, %f4398;\nmov.f32 %f4403, %f4398;\nmov.f32 %f4404, %f4398;\nmov.f32 %f4405, %f4398;\nmov.f32 %f4406, %f4398;\nmov.f32 %f4407, %f4398;\nmov.f32 %f4408, %f4398;\nmov.f32 %f4409, %f4398;\n"
    "mov.f32 %f4410, %f4398;\nmov.f32 %f4411, %f4398;\nmov.f32 %f4412, %f4398;\nmov.f32 %f4413, %f4398;\nmov.f32 %f4414, %f4398;\nmov.f32 %f4415, %f4398;\nmov.f32 %f4416, %f4398;\nmov.f32 %f4417, %f4398;\n"
    "mov.f32 %f4418, %f4398;\nmov.f32 %f4419, %f4398;\nmov.f32 %f4420, %f4398;\nmov.f32 %f4421, %f4398;\nmov.f32 %f4422, %f4398;\nmov.f32 %f4423, %f4398;\nmov.f32 %f4424, %f4398;\nmov.f32 %f4425, %f4398;\n"
    "mov.f32 %f4426, %f4398;\nmov.f32 %f4427, %f4398;\nmov.f32 %f4428, %f4398;\nmov.f32 %f4429, %f4398;\n@%p189 bra $L__BB1_154;\nadd.s32 %r744, %r234, 96;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4429,%f4428,%f4427,%f4426,%f4425,%f4424,%f4423,%f4422,%f4421,%f4420,%f4419,%f4418,%f4417,%f4416,%f4415,%f4414,%f4413,%f4412,%f4411,%f4410,%f4409,%f4408,%f4407,%f4406,%f4405,%f4404,%f4403,%f4402,%f4401,%f4400,%f4399,%f4398}, [%r744];\n"
    "tcgen05.wait::ld.sync.aligned;\n$L__BB1_154:\nsetp.ge.s32 %p190, %r252, %r278;\n@%p190 bra $L__BB1_156;\nmul.ftz.f32 %f4054, %f4295, %f4429;\nmul.ftz.f32 %f4055, %f4295, %f4428;\nmul.ftz.f32 %f4056, %f4295, %f4427;\n"
    "mul.ftz.f32 %f4057, %f4295, %f4426;\nmul.ftz.f32 %f4058, %f4295, %f4425;\nmul.ftz.f32 %f4059, %f4295, %f4424;\nmul.ftz.f32 %f4060, %f4295, %f4423;\nmul.ftz.f32 %f4061, %f4295, %f4422;\n"
    "add.ftz.f32 %f4046, %f4054, %f4056;\nadd.ftz.f32 %f4047, %f4055, %f4057;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4363, %f4362}; mov.b64 vb, {%f4046, %f4047};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4042, %f4043}, vd;\n"
    "}\nadd.ftz.f32 %f4052, %f4058, %f4060;\nadd.ftz.f32 %f4053, %f4059, %f4061;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4042, %f4043}; mov.b64 vb, {%f4052, %f4053};\nadd.rn.f32x2 vd, va, vb;\n"
    "mov.b64 {%f4048, %f4049}, vd;\n}\ncvt.rn.bf16x2.f32 %r745, %f4055, %f4054;\ncvt.rn.bf16x2.f32 %r746, %f4057, %f4056;\ncvt.rn.bf16x2.f32 %r747, %f4059, %f4058;\ncvt.rn.bf16x2.f32 %r748, %f4061, %f4060;\n"
    "st.global.v4.u32 [%rd34+192], {%r745, %r746, %r747, %r748};\nmul.ftz.f32 %f4074, %f4295, %f4421;\nmul.ftz.f32 %f4075, %f4295, %f4420;\nmul.ftz.f32 %f4076, %f4295, %f4419;\nmul.ftz.f32 %f4077, %f4295, %f4418;\n"
    "mul.ftz.f32 %f4078, %f4295, %f4417;\nmul.ftz.f32 %f4079, %f4295, %f4416;\nmul.ftz.f32 %f4080, %f4295, %f4415;\nmul.ftz.f32 %f4081, %f4295, %f4414;\nadd.ftz.f32 %f4066, %f4074, %f4076;\n"
    "add.ftz.f32 %f4067, %f4075, %f4077;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4048, %f4049}; mov.b64 vb, {%f4066, %f4067};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4062, %f4063}, vd;\n}\n"
    "add.ftz.f32 %f4072, %f4078, %f4080;\nadd.ftz.f32 %f4073, %f4079, %f4081;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4062, %f4063}; mov.b64 vb, {%f4072, %f4073};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4068, %f4069}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r749, %f4075, %f4074;\ncvt.rn.bf16x2.f32 %r750, %f4077, %f4076;\ncvt.rn.bf16x2.f32 %r751, %f4079, %f4078;\ncvt.rn.bf16x2.f32 %r752, %f4081, %f4080;\n"
    "st.global.v4.u32 [%rd34+208], {%r749, %r750, %r751, %r752};\nmul.ftz.f32 %f4094, %f4295, %f4413;\nmul.ftz.f32 %f4095, %f4295, %f4412;\nmul.ftz.f32 %f4096, %f4295, %f4411;\nmul.ftz.f32 %f4097, %f4295, %f4410;\n"
    "mul.ftz.f32 %f4098, %f4295, %f4409;\nmul.ftz.f32 %f4099, %f4295, %f4408;\nmul.ftz.f32 %f4100, %f4295, %f4407;\nmul.ftz.f32 %f4101, %f4295, %f4406;\nadd.ftz.f32 %f4086, %f4094, %f4096;\n"
    "add.ftz.f32 %f4087, %f4095, %f4097;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4068, %f4069}; mov.b64 vb, {%f4086, %f4087};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4082, %f4083}, vd;\n}\n"
    "add.ftz.f32 %f4092, %f4098, %f4100;\nadd.ftz.f32 %f4093, %f4099, %f4101;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4082, %f4083}; mov.b64 vb, {%f4092, %f4093};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4088, %f4089}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r753, %f4095, %f4094;\ncvt.rn.bf16x2.f32 %r754, %f4097, %f4096;\ncvt.rn.bf16x2.f32 %r755, %f4099, %f4098;\ncvt.rn.bf16x2.f32 %r756, %f4101, %f4100;\n"
    "st.global.v4.u32 [%rd34+224], {%r753, %r754, %r755, %r756};\nmul.ftz.f32 %f4114, %f4295, %f4405;\nmul.ftz.f32 %f4115, %f4295, %f4404;\nmul.ftz.f32 %f4116, %f4295, %f4403;\nmul.ftz.f32 %f4117, %f4295, %f4402;\n"
    "mul.ftz.f32 %f4118, %f4295, %f4401;\nmul.ftz.f32 %f4119, %f4295, %f4400;\nmul.ftz.f32 %f4120, %f4295, %f4399;\nmul.ftz.f32 %f4121, %f4295, %f4398;\nadd.ftz.f32 %f4106, %f4114, %f4116;\n"
    "add.ftz.f32 %f4107, %f4115, %f4117;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4088, %f4089}; mov.b64 vb, {%f4106, %f4107};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4102, %f4103}, vd;\n}\n"
    "add.ftz.f32 %f4112, %f4118, %f4120;\nadd.ftz.f32 %f4113, %f4119, %f4121;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4102, %f4103}; mov.b64 vb, {%f4112, %f4113};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4363, %f4362}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r757, %f4115, %f4114;\ncvt.rn.bf16x2.f32 %r758, %f4117, %f4116;\ncvt.rn.bf16x2.f32 %r759, %f4119, %f4118;\ncvt.rn.bf16x2.f32 %r760, %f4121, %f4120;\n"
    "st.global.v4.u32 [%rd34+240], {%r757, %r758, %r759, %r760};\n$L__BB1_156:\nsetp.ge.s32 %p191, %r252, %r278;\n@%p191 bra $L__BB1_174;\nadd.ftz.f32 %f4122, %f4362, %f4363;\n{\n.reg .pred p;\ntestp.finite.f32 p, %f4122;\n"
    "selp.s32 %r761, 1, 0, p;\n}\nsetp.ne.s32 %p193, %r761, 0;\nmov.pred %p320, 0;\n@%p193 bra $L__BB1_160;\n{\n.reg .pred p;\ntestp.finite.f32 p, %f4291;\nselp.s32 %r762, 1, 0, p;\n}\nsetp.eq.s32 %p195, %r762, 0;\n"
    "@%p195 bra $L__BB1_160;\n{\n.reg .pred p;\ntestp.finite.f32 p, %f4294;\nselp.s32 %r763, 1, 0, p;\n}\nsetp.ne.s32 %p320, %r763, 0;\n$L__BB1_160:\nsetp.leu.ftz.f32 %p196, %f4294, 0f00000000;\nnot.pred %p197, %p320;\n"
    "or.pred %p198, %p197, %p196;\n@%p198 bra $L__BB1_168;\nld.param.u32 %r1362, [fa4_fwd_cg2_bf16_bshd_d128_param_11];\nsetp.eq.s32 %p199, %r280, 0;\nadd.s32 %r765, %r252, 1;\nmin.s32 %r766, %r765, %r279;\n"
    "selp.b32 %r265, %r279, %r766, %p199;\nneg.ftz.f32 %f4125, %f4291;\nmul.ftz.f32 %f682, %f1, %f4125;\nmul.wide.s32 %rd56, %r279, %r1362;\ndiv.s32 %r767, %r249, %r28;\ncvt.s64.s32 %rd57, %r767;\n"
    "mad.lo.s64 %rd58, %rd56, %rd28, %rd57;\nshl.b64 %rd35, %rd58, 7;\nmov.b32 %r1439, 0;\n$L__BB1_162:\n.pragma \"nounroll\";\nsetp.lt.s32 %p200, %r265, 1;\nmov.f32 %f4435, 0f00000000;\nmov.f32 %f4436, %f4435;\n"
    "@%p200 bra $L__BB1_167;\ncvt.u64.u32 %rd36, %r1439;\nmov.f32 %f4436, 0f00000000;\nmov.b32 %r1440, 0;\nmov.f32 %f4435, %f4436;\n$L__BB1_164:\n.pragma \"nounroll\";\n"
    "ld.param.u32 %r1363, [fa4_fwd_cg2_bf16_bshd_d128_param_11];\ncvt.u64.u32 %rd59, %r1440;\ncvt.s64.s32 %rd60, %r1363;\nmul.lo.s64 %rd61, %rd60, %rd59;\nshl.b64 %rd62, %rd61, 7;\nadd.s64 %rd37, %rd62, %rd35;\n"
    "mov.f32 %f4434, 0f00000000;\nmov.b32 %r1441, 0;\n$L__BB1_165:\n.pragma \"nounroll\";\nld.param.u64 %rd199, [fa4_fwd_cg2_bf16_bshd_d128_param_4];\nld.param.u64 %rd198, [fa4_fwd_cg2_bf16_bshd_d128_param_3];\n"
    "cvt.u64.u32 %rd63, %r1441;\nadd.s64 %rd64, %rd33, %rd63;\ncvta.to.global.u64 %rd65, %rd198;\nshl.b64 %rd66, %rd64, 1;\nadd.s64 %rd67, %rd65, %rd66;\nld.global.u16 %r772, [%rd67];\nshl.b32 %r770, %r772, 16;\n"
    "mov.b32 %f4129, %r770;\nadd.s64 %rd68, %rd37, %rd63;\ncvta.to.global.u64 %rd69, %rd199;\nshl.b64 %rd70, %rd68, 1;\nadd.s64 %rd71, %rd69, %rd70;\nld.global.u16 %r773, [%rd71];\nshl.b32 %r771, %r773, 16;\n"
    "mov.b32 %f4130, %r771;\nfma.rn.f32 %f4434, %f4129, %f4130, %f4434;\nadd.s32 %r1441, %r1441, 1;\nsetp.ne.s32 %p201, %r1441, 128;\n@%p201 bra $L__BB1_165;\nld.param.u64 %rd200, [fa4_fwd_cg2_bf16_bshd_d128_param_5];\n"
    "fma.rn.f32 %f4135, %f4434, %f1, %f682;\nex2.approx.ftz.f32 %f4139, %f4135;\nadd.s64 %rd72, %rd37, %rd36;\ncvta.to.global.u64 %rd73, %rd200;\nshl.b64 %rd74, %rd72, 1;\nadd.s64 %rd75, %rd73, %rd74;\n"
    "ld.global.u16 %r776, [%rd75];\nshl.b32 %r774, %r776, 16;\nmov.b32 %f4141, %r774;\n{\n.reg .pred nz;\n.reg .f32 prod;\nsetp.neu.f32 nz, %f4139, 0f00000000;\nmul.f32 prod, %f4139, %f4141;\n"
    "selp.f32 %f4142, prod, 0f00000000, nz;\n}\nadd.ftz.f32 %f4435, %f4435, %f4142;\nld.global.u16 %r777, [%rd75+2];\nshl.b32 %r775, %r777, 16;\nmov.b32 %f4145, %r775;\n{\n.reg .pred nz;\n.reg .f32 prod;\n"
    "setp.neu.f32 nz, %f4139, 0f00000000;\nmul.f32 prod, %f4139, %f4145;\nselp.f32 %f4146, prod, 0f00000000, nz;\n}\nadd.ftz.f32 %f4436, %f4436, %f4146;\nadd.s32 %r1440, %r1440, 1;\nsetp.ne.s32 %p202, %r1440, %r265;\n"
    "@%p202 bra $L__BB1_164;\n$L__BB1_167:\nmul.ftz.f32 %f4149, %f4295, %f4435;\nmul.ftz.f32 %f4150, %f4295, %f4436;\ncvt.rn.bf16x2.f32 %r778, %f4150, %f4149;\nshr.u32 %r779, %r1439, 1;\nmul.wide.u32 %rd76, %r779, 4;\n"
    "add.s64 %rd77, %rd34, %rd76;\nst.global.u32 [%rd77], %r778;\nadd.s32 %r271, %r1439, 2;\nsetp.lt.u32 %p203, %r1439, 126;\nmov.u32 %r1439, %r271;\n@%p203 bra $L__BB1_162;\n$L__BB1_168:\n"
    "ld.param.f32 %f4155, [fa4_fwd_cg2_bf16_bshd_d128_param_14];\nld.param.u64 %rd202, [fa4_fwd_cg2_bf16_bshd_d128_param_7];\nsetp.eq.s64 %p204, %rd202, 0;\nsetp.eq.ftz.f32 %p205, %f4291, %f2;\n"
    "mul.ftz.f32 %f4151, %f4155, %f4291;\nselp.f32 %f691, %f2, %f4151, %p205;\nmad.lo.s64 %rd78, %rd28, %rd31, %rd32;\nmad.lo.s64 %rd38, %rd78, %rd29, %rd30;\n@%p204 bra $L__BB1_172;\n"
    "setp.eq.ftz.f32 %p206, %f4294, 0f00000000;\nmov.f32 %f4437, %f2;\n@%p206 bra $L__BB1_171;\nlg2.approx.ftz.f32 %f4152, %f4294;\nfma.rn.ftz.f32 %f4437, %f4152, 0f3F317218, %f691;\n$L__BB1_171:\n"
    "ld.param.u64 %rd203, [fa4_fwd_cg2_bf16_bshd_d128_param_7];\ncvta.to.global.u64 %rd79, %rd203;\nshl.b64 %rd80, %rd38, 2;\nadd.s64 %rd81, %rd79, %rd80;\nst.global.f32 [%rd81], %f4437;\n$L__BB1_172:\n"
    "ld.param.u64 %rd204, [fa4_fwd_cg2_bf16_bshd_d128_param_8];\nsetp.eq.s64 %p207, %rd204, 0;\n@%p207 bra $L__BB1_174;\nld.param.u64 %rd205, [fa4_fwd_cg2_bf16_bshd_d128_param_8];\nshl.b64 %rd82, %rd38, 3;\n"
    "cvta.to.global.u64 %rd83, %rd205;\nadd.s64 %rd84, %rd83, %rd82;\nst.global.f32 [%rd84], %f691;\nst.global.f32 [%rd84+4], %f4295;\n$L__BB1_174:\nsetp.lt.s32 %p208, %r250, 1;\n@%p208 bra $L__BB1_176;\n"
    "tcgen05.fence::before_thread_sync;\nmbarrier.arrive.shared::cluster.b64 _, [%r358];\n$L__BB1_176:\nadd.s32 %r1430, %r1430, 1;\nsetp.ne.s32 %p209, %r1430, %r34;\n@%p209 bra $L__BB1_112;\n$L__BB1_177:\n"
    "tcgen05.fence::before_thread_sync;\nbarrier.cluster.arrive.aligned;\nbarrier.cluster.wait.aligned;\n$L__BB1_178:\nret;\n}\n.visible .entry fa4_fwd_cg2_fp8_bhsd_d128(\n"
    ".param .align 64 .b8 fa4_fwd_cg2_fp8_bhsd_d128_param_0[128],\n.param .align 64 .b8 fa4_fwd_cg2_fp8_bhsd_d128_param_1[128],\n.param .align 64 .b8 fa4_fwd_cg2_fp8_bhsd_d128_param_2[128],\n"
    ".param .u64 .ptr .align 1 fa4_fwd_cg2_fp8_bhsd_d128_param_3,\n.param .u64 .ptr .align 1 fa4_fwd_cg2_fp8_bhsd_d128_param_4,\n.param .u64 .ptr .align 1 fa4_fwd_cg2_fp8_bhsd_d128_param_5,\n"
    ".param .u64 .ptr .align 1 fa4_fwd_cg2_fp8_bhsd_d128_param_6,\n.param .u64 .ptr .align 1 fa4_fwd_cg2_fp8_bhsd_d128_param_7,\n.param .u32 fa4_fwd_cg2_fp8_bhsd_d128_param_8,\n.param .u32 fa4_fwd_cg2_fp8_bhsd_d128_param_9,\n"
    ".param .u32 fa4_fwd_cg2_fp8_bhsd_d128_param_10,\n.param .u32 fa4_fwd_cg2_fp8_bhsd_d128_param_11,\n.param .u32 fa4_fwd_cg2_fp8_bhsd_d128_param_12,\n.param .f32 fa4_fwd_cg2_fp8_bhsd_d128_param_13,\n"
    ".param .f32 fa4_fwd_cg2_fp8_bhsd_d128_param_14,\n.param .u32 fa4_fwd_cg2_fp8_bhsd_d128_param_15\n)\n.maxntid 384\n.minnctapersm 1\n{\n.reg .pred %p<293>;\n.reg .b16 %rs<26>;\n.reg .b32 %r<1162>;\n.reg .b32 %f<4821>;\n"
    ".reg .b64 %rd<129>;\nmov.b64 %rd34, fa4_fwd_cg2_fp8_bhsd_d128_param_0;\nmov.b64 %rd35, fa4_fwd_cg2_fp8_bhsd_d128_param_1;\nmov.b64 %rd36, fa4_fwd_cg2_fp8_bhsd_d128_param_2;\n"
    "ld.param.u64 %rd27, [fa4_fwd_cg2_fp8_bhsd_d128_param_3];\nld.param.u64 %rd31, [fa4_fwd_cg2_fp8_bhsd_d128_param_7];\nld.param.u32 %r220, [fa4_fwd_cg2_fp8_bhsd_d128_param_8];\n"
    "ld.param.u32 %r221, [fa4_fwd_cg2_fp8_bhsd_d128_param_9];\nld.param.u32 %r222, [fa4_fwd_cg2_fp8_bhsd_d128_param_10];\nld.param.u32 %r223, [fa4_fwd_cg2_fp8_bhsd_d128_param_11];\n"
    "ld.param.u32 %r224, [fa4_fwd_cg2_fp8_bhsd_d128_param_12];\nld.param.f32 %f692, [fa4_fwd_cg2_fp8_bhsd_d128_param_13];\nld.param.u32 %r225, [fa4_fwd_cg2_fp8_bhsd_d128_param_15];\nmov.u64 %rd1, %rd36;\n"
    "mov.u64 %rd2, %rd35;\nmov.u64 %rd3, %rd34;\nmov.u32 %r227, fa4_dyn_smem;\ncvt.u64.u32 %rd37, %r227;\ncvta.shared.u64 %rd33, %rd37;\ncvta.to.shared.u64 %rd32, %rd33;\ncvt.u32.u64 %r228, %rd32;\nadd.s32 %r1, %r228, 1023;\n"
    "and.b32 %r2, %r1, -1024;\nadd.s32 %r3, %r2, 16384;\nadd.s32 %r4, %r2, 32768;\nadd.s32 %r5, %r2, 98304;\nadd.s32 %r6, %r2, 163840;\nadd.s32 %r7, %r2, 163848;\nadd.s32 %r8, %r2, 163856;\nadd.s32 %r9, %r2, 163864;\n"
    "add.s32 %r10, %r2, 163872;\nadd.s32 %r11, %r2, 163936;\nadd.s32 %r12, %r2, 164000;\nadd.s32 %r13, %r2, 164064;\nadd.s32 %r14, %r2, 164128;\nadd.s32 %r15, %r2, 164136;\nadd.s32 %r16, %r2, 164144;\n"
    "add.s32 %r17, %r2, 164152;\nadd.s32 %r18, %r2, 164160;\nadd.s32 %r19, %r2, 164168;\nadd.s32 %r20, %r2, 164176;\nadd.s32 %r21, %r2, 164184;\nsub.s32 %r229, %r2, %r228;\nadd.s32 %r22, %r227, %r229;\n"
    "mov.u32 %r226, %cluster_ctarank;\nmov.u32 %r24, %tid.x;\nshr.u32 %r25, %r24, 5;\nsetp.ne.s32 %p7, %r24, 0;\n@%p7 bra $L__BB2_2;\nmov.b32 %r299, 2;\nmbarrier.init.shared::cta.b64 [%r6], %r299;\nmov.b32 %r313, 1;\n"
    "mbarrier.init.shared::cta.b64 [%r7], %r313;\nmbarrier.init.shared::cta.b64 [%r8], %r299;\nmbarrier.init.shared::cta.b64 [%r9], %r313;\nmbarrier.init.shared::cta.b64 [%r10], %r299;\n"
    "mbarrier.init.shared::cta.b64 [%r11], %r313;\nmbarrier.init.shared::cta.b64 [%r12], %r299;\nmbarrier.init.shared::cta.b64 [%r13], %r313;\nadd.s32 %r246, %r2, 163880;\nmbarrier.init.shared::cta.b64 [%r246], %r299;\n"
    "add.s32 %r248, %r2, 163944;\nmbarrier.init.shared::cta.b64 [%r248], %r313;\nadd.s32 %r250, %r2, 164008;\nmbarrier.init.shared::cta.b64 [%r250], %r299;\nadd.s32 %r252, %r2, 164072;\n"
    "mbarrier.init.shared::cta.b64 [%r252], %r313;\nadd.s32 %r254, %r2, 163888;\nmbarrier.init.shared::cta.b64 [%r254], %r299;\nadd.s32 %r256, %r2, 163952;\nmbarrier.init.shared::cta.b64 [%r256], %r313;\n"
    "add.s32 %r258, %r2, 164016;\nmbarrier.init.shared::cta.b64 [%r258], %r299;\nadd.s32 %r260, %r2, 164080;\nmbarrier.init.shared::cta.b64 [%r260], %r313;\nadd.s32 %r262, %r2, 163896;\n"
    "mbarrier.init.shared::cta.b64 [%r262], %r299;\nadd.s32 %r264, %r2, 163960;\nmbarrier.init.shared::cta.b64 [%r264], %r313;\nadd.s32 %r266, %r2, 164024;\nmbarrier.init.shared::cta.b64 [%r266], %r299;\n"
    "add.s32 %r268, %r2, 164088;\nmbarrier.init.shared::cta.b64 [%r268], %r313;\nadd.s32 %r270, %r2, 163904;\nmbarrier.init.shared::cta.b64 [%r270], %r299;\nadd.s32 %r272, %r2, 163968;\n"
    "mbarrier.init.shared::cta.b64 [%r272], %r313;\nadd.s32 %r274, %r2, 164032;\nmbarrier.init.shared::cta.b64 [%r274], %r299;\nadd.s32 %r276, %r2, 164096;\nmbarrier.init.shared::cta.b64 [%r276], %r313;\n"
    "add.s32 %r278, %r2, 163912;\nmbarrier.init.shared::cta.b64 [%r278], %r299;\nadd.s32 %r280, %r2, 163976;\nmbarrier.init.shared::cta.b64 [%r280], %r313;\nadd.s32 %r282, %r2, 164040;\n"
    "mbarrier.init.shared::cta.b64 [%r282], %r299;\nadd.s32 %r284, %r2, 164104;\nmbarrier.init.shared::cta.b64 [%r284], %r313;\nadd.s32 %r286, %r2, 163920;\nmbarrier.init.shared::cta.b64 [%r286], %r299;\n"
    "add.s32 %r288, %r2, 163984;\nmbarrier.init.shared::cta.b64 [%r288], %r313;\nadd.s32 %r290, %r2, 164048;\nmbarrier.init.shared::cta.b64 [%r290], %r299;\nadd.s32 %r292, %r2, 164112;\n"
    "mbarrier.init.shared::cta.b64 [%r292], %r313;\nadd.s32 %r294, %r2, 163928;\nmbarrier.init.shared::cta.b64 [%r294], %r299;\nadd.s32 %r296, %r2, 163992;\nmbarrier.init.shared::cta.b64 [%r296], %r313;\n"
    "add.s32 %r298, %r2, 164056;\nmbarrier.init.shared::cta.b64 [%r298], %r299;\nadd.s32 %r300, %r2, 164120;\nmbarrier.init.shared::cta.b64 [%r300], %r313;\nmbarrier.init.shared::cta.b64 [%r14], %r313;\n"
    "mbarrier.init.shared::cta.b64 [%r15], %r313;\nmov.b32 %r317, 256;\nmbarrier.init.shared::cta.b64 [%r16], %r317;\nmbarrier.init.shared::cta.b64 [%r17], %r317;\nmbarrier.init.shared::cta.b64 [%r18], %r313;\n"
    "mbarrier.init.shared::cta.b64 [%r19], %r313;\nmbarrier.init.shared::cta.b64 [%r20], %r317;\nmbarrier.init.shared::cta.b64 [%r21], %r317;\nfence.mbarrier_init.release.cluster;\nadd.s32 %r318, %r223, 511;\n"
    "shr.s32 %r319, %r318, 9;\nmul.lo.s32 %r320, %r221, %r220;\nmul.lo.s32 %r321, %r320, %r319;\nmov.u32 %r322, %nctaid.x;\nshr.u32 %r323, %r322, 1;\nst.shared.u32 [%r22+164356], %r319;\nst.shared.u32 [%r22+164360], %r321;\n"
    "add.s32 %r324, %r323, %r321;\nadd.s32 %r325, %r324, -1;\ndiv.s32 %r326, %r325, %r323;\nst.shared.u32 [%r22+164364], %r326;\ndiv.s32 %r327, %r221, %r222;\nst.shared.u32 [%r22+164368], %r327;\n$L__BB2_2:\nbar.sync 0;\n"
    "setp.ne.s32 %p8, %r25, 8;\n@%p8 bra $L__BB2_4;\nadd.s32 %r328, %r2, 164352;\ntcgen05.alloc.cta_group::2.sync.aligned.shared::cta.b32 [%r328], 512;\ntcgen05.relinquish_alloc_permit.cta_group::2.sync.aligned;\n"
    "tcgen05.fence::before_thread_sync;\n$L__BB2_4:\nbar.sync 0;\nbarrier.cluster.arrive.aligned;\nbarrier.cluster.wait.aligned;\ntcgen05.fence::after_thread_sync;\nld.shared.u32 %r26, [%r22+164352];\n"
    "mov.u32 %r27, %nctaid.x;\nshr.u32 %r28, %r27, 1;\nmov.u32 %r329, %ctaid.x;\nshr.u32 %r29, %r329, 1;\nand.b32 %r330, %r24, 384;\nsetp.ne.s32 %p9, %r330, 256;\n@%p9 bra $L__BB2_110;\nsetmaxnreg.dec.sync.aligned.u32 80;\n"
    "ld.shared.u32 %r30, [%r22+164356];\nld.shared.u32 %r31, [%r22+164360];\nld.shared.u32 %r32, [%r22+164364];\nsetp.eq.s32 %p200, %r25, 8;\n@%p200 bra $L__BB2_59;\nsetp.ne.s32 %p201, %r25, 9;\n@%p201 bra $L__BB2_108;\n{\n"
    ".reg .pred p; .reg .u32 d; elect.sync d|p, 0xffffffff; selp.u32 %r862, 1, 0, p;\n}\nsetp.eq.s32 %p251, %r862, 0;\n@%p251 bra $L__BB2_108;\nmapa.shared::cluster.u32 %r863, %r6, 0;\n"
    "mapa.shared::cluster.u32 %r865, %r8, 0;\nsetp.lt.s32 %p252, %r32, 1;\n@%p252 bra $L__BB2_108;\nsetp.ne.s32 %p253, %r225, 0;\nmul.lo.s32 %r35, %r221, %r220;\nsetp.gt.s32 %p254, %r35, %r28;\nsetp.lt.s32 %p255, %r30, 9;\n"
    "setp.gt.u32 %p256, %r27, 15;\nshr.u32 %r869, %r27, 2;\nadd.s32 %r870, %r869, -2;\nselp.b32 %r871, %r870, 0, %p256;\nselp.b32 %r872, %r871, 0, %p255;\nselp.b32 %r873, %r872, 0, %p254;\nselp.b32 %r36, %r873, 0, %p253;\n"
    "shl.b32 %r37, %r226, 7;\nshl.b32 %r38, %r226, 6;\nmov.b32 %r1112, 0;\ncvta.param.u64 %rd110, %rd3;\ncvta.param.u64 %rd120, %rd2;\ncvta.param.u64 %rd121, %rd1;\nmov.u32 %r1128, %r1112;\nmov.u32 %r1127, %r1112;\n"
    "mov.u32 %r1126, %r1112;\n$L__BB2_10:\nsetp.lt.s32 %p257, %r36, 1;\nmov.u32 %r1116, %r29;\n@%p257 bra $L__BB2_12;\nshr.u32 %r874, %r1112, 1;\nmad.lo.s32 %r875, %r874, %r36, %r29;\nrem.u32 %r1116, %r875, %r28;\n"
    "$L__BB2_12:\nsetp.ne.s32 %p258, %r225, 0;\nand.b32 %r876, %r1112, 1;\nsetp.eq.b32 %p259, %r876, 1;\nnot.b32 %r877, %r1116;\nadd.s32 %r878, %r28, %r877;\nselp.b32 %r879, %r878, %r1116, %p259;\n"
    "selp.b32 %r880, %r879, %r1116, %p258;\nmad.lo.s32 %r45, %r1112, %r28, %r880;\nsetp.ge.s32 %p260, %r45, %r31;\n@%p260 bra $L__BB2_58;\nsetp.eq.s32 %p261, %r225, 0;\nld.shared.u32 %r881, [%r22+164356];\n"
    "div.s32 %r882, %r45, %r35;\nmul.lo.s32 %r883, %r882, %r35;\nsub.s32 %r46, %r45, %r883;\nnot.b32 %r884, %r882;\nadd.s32 %r885, %r881, %r884;\nselp.b32 %r886, %r882, %r885, %p261;\nshl.b32 %r47, %r886, 9;\n"
    "or.b32 %r48, %r47, 256;\nsetp.lt.s32 %p262, %r48, %r223;\nmin.s32 %r887, %r48, %r223;\nadd.s32 %r888, %r47, 512;\nmin.s32 %r889, %r888, %r223;\nsetp.lt.s32 %p263, %r47, %r223;\nmin.s32 %r890, %r887, %r224;\n"
    "selp.b32 %r891, %r224, %r890, %p261;\nmin.s32 %r892, %r889, %r224;\nselp.b32 %r893, %r224, %r892, %p261;\nadd.s32 %r894, %r891, 127;\nshr.s32 %r895, %r894, 7;\nselp.b32 %r49, %r895, 0, %p263;\n"
    "add.s32 %r896, %r893, 127;\nshr.s32 %r897, %r896, 7;\nselp.b32 %r50, %r897, 0, %p262;\nmax.s32 %r51, %r50, %r49;\nsetp.lt.s32 %p264, %r51, 1;\n@%p264 bra $L__BB2_58;\nld.shared.u32 %r898, [%r22+164368];\n"
    "div.s32 %r899, %r46, %r221;\nmul.lo.s32 %r900, %r899, %r221;\nsub.s32 %r901, %r46, %r900;\ndiv.s32 %r902, %r901, %r898;\nmad.lo.s32 %r52, %r899, %r222, %r902;\nsetp.lt.s32 %p265, %r49, 1;\n@%p265 bra $L__BB2_18;\n"
    "setp.eq.s32 %p266, %r1126, 0;\n@%p266 bra $L__BB2_17;\nnot.b32 %r905, %r1126;\nand.b32 %r904, %r905, 1;\n{\n.reg .pred p;\nL_W_58:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r7], %r904, 10000000;\n@!p bra L_W_58;\n"
    "}\n$L__BB2_17:\nmov.b32 %r907, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r863], %r907;\nadd.s32 %r910, %r47, %r37;\nmov.b32 %r909, 0;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r2], [%rd110, {%r909, %r910, %r46}], [%r863];\nadd.s32 %r1126, %r1126, 1;\n$L__BB2_18:\nsetp.lt.s32 %p267, %r50, 1;\n"
    "@%p267 bra $L__BB2_22;\nsetp.eq.s32 %p268, %r1127, 0;\n@%p268 bra $L__BB2_21;\nnot.b32 %r915, %r1127;\nand.b32 %r914, %r915, 1;\n{\n.reg .pred p;\nL_W_59:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r9], %r914, 10000000;\n@!p bra L_W_59;\n}\n$L__BB2_21:\nmov.b32 %r917, 16384;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r865], %r917;\nadd.s32 %r920, %r48, %r37;\n"
    "mov.b32 %r919, 0;\ncp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r3], [%rd110, {%r919, %r920, %r46}], [%r865];\nadd.s32 %r1127, %r1127, 1;\n$L__BB2_22:\n"
    "and.b32 %r57, %r51, 3;\nsetp.lt.u32 %p269, %r51, 4;\nmov.b32 %r1124, 0;\n@%p269 bra $L__BB2_42;\nand.b32 %r926, %r51, 2147483644;\nneg.s32 %r1122, %r926;\nadd.s32 %r1119, %r1128, 1;\nmov.b32 %r1121, 256;\n"
    "mov.u32 %r1120, %r38;\n$L__BB2_24:\nadd.s32 %r64, %r1119, -1;\nand.b32 %r65, %r64, 7;\nshr.u32 %r929, %r64, 3;\nand.b32 %r66, %r929, 1;\nshl.b32 %r930, %r64, 3;\nand.b32 %r931, %r930, 56;\nadd.s32 %r928, %r931, %r10;\n"
    "mapa.shared::cluster.u32 %r927, %r928, 0;\nsetp.lt.u32 %p270, %r64, 8;\n@%p270 bra $L__BB2_26;\nadd.s32 %r932, %r928, 64;\nxor.b32 %r933, %r66, 1;\n{\n.reg .pred p;\nL_W_60:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r932], %r933, 10000000;\n@!p bra L_W_60;\n}\n$L__BB2_26:\nsetp.lt.u32 %p271, %r64, 8;\nmov.b32 %r935, 8192;\n"
    "mbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r927], %r935;\nshl.b32 %r943, %r65, 13;\nadd.s32 %r936, %r943, %r4;\nmov.b32 %r937, 0;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r936], [%rd120, {%r937, %r1120, %r52}], [%r927];\nadd.s32 %r942, %r928, 128;\nmapa.shared::cluster.u32 %r941, %r942, 0;\n"
    "@%p271 bra $L__BB2_28;\nadd.s32 %r944, %r928, 192;\nxor.b32 %r945, %r66, 1;\n{\n.reg .pred p;\nL_W_61:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r944], %r945, 10000000;\n@!p bra L_W_61;\n}\n$L__BB2_28:\n"
    "mov.b32 %r947, 8192;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r941], %r947;\nadd.s32 %r948, %r936, 65536;\nadd.s32 %r950, %r1121, -256;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r948], [%rd121, {%r38, %r950, %r52}], [%r941];\nand.b32 %r71, %r1119, 7;\nshr.u32 %r955, %r1119, 3;\nand.b32 %r72, %r955, 1;\n"
    "shl.b32 %r956, %r1119, 3;\nand.b32 %r957, %r956, 56;\nadd.s32 %r954, %r957, %r10;\nmapa.shared::cluster.u32 %r953, %r954, 0;\nsetp.lt.u32 %p272, %r1119, 8;\n@%p272 bra $L__BB2_30;\nadd.s32 %r958, %r954, 64;\n"
    "xor.b32 %r959, %r72, 1;\n{\n.reg .pred p;\nL_W_62:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r958], %r959, 10000000;\n@!p bra L_W_62;\n}\n$L__BB2_30:\nsetp.lt.u32 %p273, %r1119, 8;\nmov.b32 %r961, 8192;\n"
    "mbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r953], %r961;\nshl.b32 %r969, %r71, 13;\nadd.s32 %r962, %r969, %r4;\nadd.s32 %r964, %r1120, 128;\nmov.b32 %r963, 0;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r962], [%rd120, {%r963, %r964, %r52}], [%r953];\nadd.s32 %r968, %r954, 128;\nmapa.shared::cluster.u32 %r967, %r968, 0;\n"
    "@%p273 bra $L__BB2_32;\nadd.s32 %r970, %r954, 192;\nxor.b32 %r971, %r72, 1;\n{\n.reg .pred p;\nL_W_63:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r970], %r971, 10000000;\n@!p bra L_W_63;\n}\n$L__BB2_32:\n"
    "mov.b32 %r973, 8192;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r967], %r973;\nadd.s32 %r974, %r962, 65536;\nadd.s32 %r976, %r1121, -128;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r974], [%rd121, {%r38, %r976, %r52}], [%r967];\nadd.s32 %r77, %r1119, 1;\nand.b32 %r78, %r77, 7;\nshr.u32 %r981, %r77, 3;\n"
    "and.b32 %r79, %r981, 1;\nshl.b32 %r982, %r77, 3;\nand.b32 %r983, %r982, 56;\nadd.s32 %r980, %r983, %r10;\nmapa.shared::cluster.u32 %r979, %r980, 0;\nsetp.lt.u32 %p274, %r77, 8;\n@%p274 bra $L__BB2_34;\n"
    "add.s32 %r984, %r980, 64;\nxor.b32 %r985, %r79, 1;\n{\n.reg .pred p;\nL_W_64:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r984], %r985, 10000000;\n@!p bra L_W_64;\n}\n$L__BB2_34:\nsetp.lt.u32 %p275, %r77, 8;\n"
    "mov.b32 %r987, 8192;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r979], %r987;\nshl.b32 %r995, %r78, 13;\nadd.s32 %r988, %r995, %r4;\nadd.s32 %r990, %r1120, 256;\nmov.b32 %r989, 0;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r988], [%rd120, {%r989, %r990, %r52}], [%r979];\nadd.s32 %r994, %r980, 128;\nmapa.shared::cluster.u32 %r993, %r994, 0;\n"
    "@%p275 bra $L__BB2_36;\nadd.s32 %r996, %r980, 192;\nxor.b32 %r997, %r79, 1;\n{\n.reg .pred p;\nL_W_65:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r996], %r997, 10000000;\n@!p bra L_W_65;\n}\n$L__BB2_36:\n"
    "add.s32 %r1007, %r1119, 2;\nmov.b32 %r999, 8192;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r993], %r999;\nadd.s32 %r1000, %r988, 65536;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1000], [%rd121, {%r38, %r1121, %r52}], [%r993];\nand.b32 %r84, %r1007, 7;\nshr.u32 %r1008, %r1007, 3;\n"
    "and.b32 %r85, %r1008, 1;\nshl.b32 %r1009, %r1007, 3;\nand.b32 %r1010, %r1009, 56;\nadd.s32 %r1006, %r1010, %r10;\nmapa.shared::cluster.u32 %r1005, %r1006, 0;\nadd.s32 %r88, %r77, 1;\nsetp.lt.u32 %p276, %r88, 8;\n"
    "@%p276 bra $L__BB2_38;\nadd.s32 %r1011, %r1006, 64;\nxor.b32 %r1012, %r85, 1;\n{\n.reg .pred p;\nL_W_66:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r1011], %r1012, 10000000;\n@!p bra L_W_66;\n}\n$L__BB2_38:\n"
    "setp.lt.u32 %p277, %r88, 8;\nmov.b32 %r1014, 8192;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1005], %r1014;\nshl.b32 %r1022, %r84, 13;\nadd.s32 %r1015, %r1022, %r4;\nadd.s32 %r1017, %r1120, 384;\n"
    "mov.b32 %r1016, 0;\ncp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1015], [%rd120, {%r1016, %r1017, %r52}], [%r1005];\nadd.s32 %r1021, %r1006, 128;\n"
    "mapa.shared::cluster.u32 %r1020, %r1021, 0;\n@%p277 bra $L__BB2_40;\nadd.s32 %r1023, %r1006, 192;\nxor.b32 %r1024, %r85, 1;\n{\n.reg .pred p;\nL_W_67:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1023], %r1024, 10000000;\n@!p bra L_W_67;\n}\n$L__BB2_40:\nmov.b32 %r1026, 8192;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1020], %r1026;\n"
    "add.s32 %r1027, %r1015, 65536;\nadd.s32 %r1029, %r1121, 128;\ncp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1027], [%rd121, {%r38, %r1029, %r52}], [%r1020];\n"
    "add.s32 %r1122, %r1122, 4;\nadd.s32 %r1121, %r1121, 512;\nadd.s32 %r1120, %r1120, 512;\nadd.s32 %r1119, %r1119, 4;\nsetp.ne.s32 %p278, %r1122, 0;\n@%p278 bra $L__BB2_24;\nshl.b32 %r1032, %r51, 7;\n"
    "and.b32 %r1124, %r1032, -512;\nadd.s32 %r1128, %r1119, -1;\n$L__BB2_42:\nmov.u32 %r99, %r1128;\nsetp.eq.s32 %p279, %r57, 0;\n@%p279 bra $L__BB2_58;\nand.b32 %r100, %r99, 7;\nshr.u32 %r1035, %r99, 3;\n"
    "and.b32 %r101, %r1035, 1;\nshl.b32 %r1036, %r99, 3;\nand.b32 %r1037, %r1036, 56;\nadd.s32 %r1034, %r1037, %r10;\nmapa.shared::cluster.u32 %r1033, %r1034, 0;\nsetp.lt.u32 %p280, %r99, 8;\n@%p280 bra $L__BB2_45;\n"
    "add.s32 %r1038, %r1034, 64;\nxor.b32 %r1039, %r101, 1;\n{\n.reg .pred p;\nL_W_68:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r1038], %r1039, 10000000;\n@!p bra L_W_68;\n}\n$L__BB2_45:\nsetp.lt.u32 %p281, %r99, 8;\n"
    "mov.b32 %r1041, 8192;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1033], %r1041;\nshl.b32 %r1049, %r100, 13;\nadd.s32 %r1042, %r1049, %r4;\nadd.s32 %r1044, %r1124, %r38;\nmov.b32 %r1043, 0;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1042], [%rd120, {%r1043, %r1044, %r52}], [%r1033];\nadd.s32 %r1048, %r1034, 128;\nmapa.shared::cluster.u32 %r1047, %r1048, 0;\n"
    "@%p281 bra $L__BB2_47;\nadd.s32 %r1050, %r1034, 192;\nxor.b32 %r1051, %r101, 1;\n{\n.reg .pred p;\nL_W_69:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r1050], %r1051, 10000000;\n@!p bra L_W_69;\n}\n$L__BB2_47:\n"
    "mov.b32 %r1053, 8192;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1047], %r1053;\nadd.s32 %r1054, %r1042, 65536;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1054], [%rd121, {%r38, %r1124, %r52}], [%r1047];\nadd.s32 %r1128, %r99, 1;\nsetp.eq.s32 %p282, %r57, 1;\n"
    "@%p282 bra $L__BB2_58;\nand.b32 %r108, %r1128, 7;\nshr.u32 %r1061, %r1128, 3;\nand.b32 %r109, %r1061, 1;\nshl.b32 %r1062, %r1128, 3;\nand.b32 %r1063, %r1062, 56;\nadd.s32 %r1060, %r1063, %r10;\n"
    "mapa.shared::cluster.u32 %r1059, %r1060, 0;\nsetp.lt.u32 %p283, %r1128, 8;\n@%p283 bra $L__BB2_50;\nadd.s32 %r1064, %r1060, 64;\nxor.b32 %r1065, %r109, 1;\n{\n.reg .pred p;\nL_W_70:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1064], %r1065, 10000000;\n@!p bra L_W_70;\n}\n$L__BB2_50:\nsetp.lt.u32 %p284, %r1128, 8;\nmov.b32 %r1067, 8192;\n"
    "mbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1059], %r1067;\nshl.b32 %r1075, %r108, 13;\nadd.s32 %r1068, %r1075, %r4;\nadd.s32 %r1070, %r1044, 128;\nmov.b32 %r1069, 0;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1068], [%rd120, {%r1069, %r1070, %r52}], [%r1059];\nadd.s32 %r1074, %r1060, 128;\nmapa.shared::cluster.u32 %r1073, %r1074, 0;\n"
    "@%p284 bra $L__BB2_52;\nadd.s32 %r1076, %r1060, 192;\nxor.b32 %r1077, %r109, 1;\n{\n.reg .pred p;\nL_W_71:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r1076], %r1077, 10000000;\n@!p bra L_W_71;\n}\n$L__BB2_52:\n"
    "mov.b32 %r1079, 8192;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1073], %r1079;\nadd.s32 %r1080, %r1068, 65536;\nadd.s32 %r1082, %r1124, 128;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1080], [%rd121, {%r38, %r1082, %r52}], [%r1073];\nadd.s32 %r1128, %r99, 2;\nsetp.eq.s32 %p285, %r57, 2;\n"
    "@%p285 bra $L__BB2_58;\nand.b32 %r115, %r1128, 7;\nshr.u32 %r1087, %r1128, 3;\nand.b32 %r116, %r1087, 1;\nshl.b32 %r1088, %r1128, 3;\nand.b32 %r1089, %r1088, 56;\nadd.s32 %r1086, %r1089, %r10;\n"
    "mapa.shared::cluster.u32 %r1085, %r1086, 0;\nsetp.lt.u32 %p286, %r1128, 8;\n@%p286 bra $L__BB2_55;\nadd.s32 %r1090, %r1086, 64;\nxor.b32 %r1091, %r116, 1;\n{\n.reg .pred p;\nL_W_72:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r1090], %r1091, 10000000;\n@!p bra L_W_72;\n}\n$L__BB2_55:\nsetp.lt.u32 %p287, %r1128, 8;\nmov.b32 %r1093, 8192;\n"
    "mbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1085], %r1093;\nshl.b32 %r1101, %r115, 13;\nadd.s32 %r1094, %r1101, %r4;\nadd.s32 %r1096, %r1044, 256;\nmov.b32 %r1095, 0;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1094], [%rd120, {%r1095, %r1096, %r52}], [%r1085];\nadd.s32 %r1100, %r1086, 128;\nmapa.shared::cluster.u32 %r1099, %r1100, 0;\n"
    "@%p287 bra $L__BB2_57;\nadd.s32 %r1102, %r1086, 192;\nxor.b32 %r1103, %r116, 1;\n{\n.reg .pred p;\nL_W_73:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r1102], %r1103, 10000000;\n@!p bra L_W_73;\n}\n$L__BB2_57:\n"
    "mov.b32 %r1105, 8192;\nmbarrier.arrive.expect_tx.shared::cluster.b64 _, [%r1099], %r1105;\nadd.s32 %r1106, %r1094, 65536;\nadd.s32 %r1108, %r1124, 256;\n"
    "cp.async.bulk.tensor.3d.cta_group::2.shared::cta.global.tile.mbarrier::complete_tx::bytes [%r1106], [%rd121, {%r38, %r1108, %r52}], [%r1099];\nadd.s32 %r1128, %r99, 3;\n$L__BB2_58:\nadd.s32 %r1112, %r1112, 1;\n"
    "setp.eq.s32 %p288, %r1112, %r32;\n@%p288 bra $L__BB2_108;\nbra.uni $L__BB2_10;\n$L__BB2_59:\nsetp.ne.s32 %p202, %r226, 0;\n@%p202 bra $L__BB2_108;\n{\n"
    ".reg .pred p; .reg .u32 d; elect.sync d|p, 0xffffffff; selp.u32 %r687, 1, 0, p;\n}\nsetp.eq.s32 %p203, %r687, 0;\nsetp.lt.s32 %p204, %r32, 1;\nor.pred %p205, %p203, %p204;\n@%p205 bra $L__BB2_108;\n"
    "setp.ne.s32 %p206, %r225, 0;\nmul.lo.s32 %r126, %r221, %r220;\nsetp.gt.s32 %p207, %r126, %r28;\nsetp.lt.s32 %p208, %r30, 9;\nsetp.gt.u32 %p209, %r27, 15;\nshr.u32 %r690, %r27, 2;\nadd.s32 %r691, %r690, -2;\n"
    "selp.b32 %r692, %r691, 0, %p209;\nselp.b32 %r693, %r692, 0, %p208;\nselp.b32 %r694, %r693, 0, %p207;\nselp.b32 %r127, %r694, 0, %p206;\nadd.s32 %r128, %r26, 256;\nshr.u32 %r695, %r1, 4;\nand.b32 %r696, %r695, 16320;\n"
    "cvt.u64.u32 %rd62, %r696;\nor.b64 %rd8, %rd62, 4611756662049538048;\nadd.s32 %r129, %r26, 384;\nshr.u32 %r697, %r3, 4;\nand.b32 %r698, %r697, 16320;\ncvt.u64.u32 %rd63, %r698;\nor.b64 %rd9, %rd63, 4611756662049538048;\n"
    "add.s32 %r130, %r26, 128;\nor.b64 %rd10, %rd62, 4611756662049538050;\nor.b64 %rd11, %rd62, 4611756662049538052;\nor.b64 %rd12, %rd62, 4611756662049538054;\nor.b64 %rd13, %rd63, 4611756662049538050;\n"
    "or.b64 %rd14, %rd63, 4611756662049538052;\nor.b64 %rd15, %rd63, 4611756662049538054;\nadd.s32 %r131, %r26, 264;\nadd.s32 %r132, %r26, 272;\nadd.s32 %r133, %r26, 280;\nadd.s32 %r134, %r26, 392;\n"
    "add.s32 %r135, %r26, 400;\nadd.s32 %r136, %r26, 408;\nmov.b32 %r1129, 0;\nmov.u32 %r1130, %r1129;\nmov.u32 %r1131, %r1129;\nmov.u32 %r1142, %r1129;\nmov.u32 %r1141, %r1129;\nmov.u32 %r1134, %r1129;\n"
    "mov.u32 %r1135, %r1129;\n$L__BB2_62:\nsetp.lt.s32 %p210, %r127, 1;\nmov.u32 %r1136, %r29;\n@%p210 bra $L__BB2_64;\nshr.u32 %r699, %r1129, 1;\nmad.lo.s32 %r700, %r699, %r127, %r29;\nrem.u32 %r1136, %r700, %r28;\n"
    "$L__BB2_64:\nsetp.ne.s32 %p211, %r225, 0;\nand.b32 %r701, %r1129, 1;\nsetp.eq.b32 %p212, %r701, 1;\nnot.b32 %r702, %r1136;\nadd.s32 %r703, %r28, %r702;\nselp.b32 %r704, %r703, %r1136, %p212;\n"
    "selp.b32 %r705, %r704, %r1136, %p211;\nmad.lo.s32 %r146, %r1129, %r28, %r705;\nsetp.ge.s32 %p213, %r146, %r31;\n@%p213 bra $L__BB2_107;\nsetp.eq.s32 %p214, %r225, 0;\nld.shared.u32 %r706, [%r22+164356];\n"
    "div.s32 %r707, %r146, %r126;\nnot.b32 %r708, %r707;\nadd.s32 %r709, %r706, %r708;\nselp.b32 %r710, %r707, %r709, %p214;\nshl.b32 %r711, %r710, 9;\nor.b32 %r712, %r711, 256;\nsetp.lt.s32 %p215, %r712, %r223;\n"
    "min.s32 %r713, %r712, %r223;\nadd.s32 %r714, %r711, 512;\nmin.s32 %r715, %r714, %r223;\nsetp.lt.s32 %p216, %r711, %r223;\nmin.s32 %r716, %r713, %r224;\nselp.b32 %r717, %r224, %r716, %p214;\nmin.s32 %r718, %r715, %r224;\n"
    "selp.b32 %r719, %r224, %r718, %p214;\nadd.s32 %r720, %r717, 127;\nshr.s32 %r721, %r720, 7;\nselp.b32 %r147, %r721, 0, %p216;\nadd.s32 %r722, %r719, 127;\nshr.s32 %r723, %r722, 7;\nselp.b32 %r148, %r723, 0, %p215;\n"
    "max.s32 %r149, %r148, %r147;\nsetp.lt.s32 %p217, %r149, 1;\n@%p217 bra $L__BB2_107;\nsetp.lt.s32 %p218, %r147, 1;\n@%p218 bra $L__BB2_68;\nand.b32 %r725, %r1135, 1;\n{\n.reg .pred p;\nL_W_74:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r6], %r725, 10000000;\n@!p bra L_W_74;\n}\n$L__BB2_68:\nsetp.lt.s32 %p219, %r148, 1;\n@%p219 bra $L__BB2_70;\nand.b32 %r727, %r1134, 1;\n{\n.reg .pred p;\nL_W_75:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r8], %r727, 10000000;\n@!p bra L_W_75;\n}\n$L__BB2_70:\nsetp.lt.s32 %p220, %r147, 1;\nand.b32 %r150, %r1131, 7;\nshr.u32 %r730, %r1131, 3;\nand.b32 %r729, %r730, 1;\n"
    "shl.b32 %r731, %r1131, 3;\nand.b32 %r732, %r731, 56;\nadd.s32 %r728, %r732, %r10;\n{\n.reg .pred p;\nL_W_76:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r728], %r729, 10000000;\n@!p bra L_W_76;\n}\n"
    "@%p220 bra $L__BB2_73;\nshl.b32 %r742, %r150, 13;\nadd.s32 %r743, %r742, %r4;\nshr.u32 %r744, %r743, 4;\nand.b32 %r745, %r744, 16320;\ncvt.u64.u32 %rd72, %r745;\nor.b64 %rd65, %rd72, 4611756662049538048;\n"
    "mov.b32 %r740, 270532624;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r128], %rd8, %rd65, %r740, 0;\nor.b64 %rd67, %rd72, 4611756662049538050;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r128], %rd10, %rd67, %r740, 1;\n"
    "or.b64 %rd69, %rd72, 4611756662049538052;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r128], %rd11, %rd69, %r740, 1;\nor.b64 %rd71, %rd72, 4611756662049538054;\n"
    "tcgen05.mma.cta_group::2.kind::f8f6f4 [%r128], %rd12, %rd71, %r740, 1;\nmov.b16 %rs13, 3;\ntcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r14], %rs13;\n"
    "setp.ne.s32 %p221, %r147, 1;\n@%p221 bra $L__BB2_73;\nmov.b16 %rs14, 3;\ntcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r7], %rs14;\n$L__BB2_73:\nsetp.lt.s32 %p222, %r148, 1;\n"
    "@%p222 bra $L__BB2_76;\nshl.b32 %r756, %r150, 13;\nadd.s32 %r757, %r756, %r4;\nshr.u32 %r758, %r757, 4;\nand.b32 %r759, %r758, 16320;\ncvt.u64.u32 %rd81, %r759;\nor.b64 %rd74, %rd81, 4611756662049538048;\n"
    "mov.b32 %r754, 270532624;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r129], %rd9, %rd74, %r754, 0;\nor.b64 %rd76, %rd81, 4611756662049538050;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r129], %rd13, %rd76, %r754, 1;\n"
    "or.b64 %rd78, %rd81, 4611756662049538052;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r129], %rd14, %rd78, %r754, 1;\nor.b64 %rd80, %rd81, 4611756662049538054;\n"
    "tcgen05.mma.cta_group::2.kind::f8f6f4 [%r129], %rd15, %rd80, %r754, 1;\nmov.b16 %rs15, 3;\ntcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r15], %rs15;\n"
    "setp.ne.s32 %p223, %r148, 1;\n@%p223 bra $L__BB2_76;\nmov.b16 %rs16, 3;\ntcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r9], %rs16;\n$L__BB2_76:\nadd.s32 %r761, %r728, 64;\n"
    "mov.b16 %rs17, 3;\ntcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r761], %rs17;\nadd.s32 %r1131, %r1131, 1;\nnot.b32 %r763, %r1135;\nand.b32 %r153, %r763, 1;\n"
    "add.s32 %r154, %r147, -1;\nadd.s32 %r155, %r147, -2;\nnot.b32 %r764, %r1134;\nand.b32 %r156, %r764, 1;\nadd.s32 %r157, %r148, -1;\nadd.s32 %r158, %r148, -2;\nmov.b32 %r1137, 0;\n$L__BB2_77:\n"
    "add.s32 %r765, %r1137, %r1130;\nadd.s32 %r163, %r1137, 1;\nand.b32 %r164, %r765, 7;\nshr.u32 %r766, %r765, 3;\nand.b32 %r165, %r766, 1;\nand.b32 %r166, %r1131, 7;\nshr.u32 %r767, %r1131, 3;\nand.b32 %r167, %r767, 1;\n"
    "setp.ge.s32 %p225, %r1137, %r147;\nmov.pred %p290, -1;\n@%p225 bra $L__BB2_88;\nsetp.eq.s32 %p226, %r1135, 0;\nsetp.ne.s32 %p227, %r1137, 0;\nor.pred %p228, %p226, %p227;\n@%p228 bra $L__BB2_80;\n{\n.reg .pred p;\n"
    "L_W_77:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r20], %r153, 10000000;\n@!p bra L_W_77;\n}\ntcgen05.fence::after_thread_sync;\n$L__BB2_80:\nsetp.ne.s32 %p229, %r1137, 0;\nand.b32 %r771, %r1141, 1;\n{\n"
    ".reg .pred p;\nL_W_78:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r16], %r771, 10000000;\n@!p bra L_W_78;\n}\ntcgen05.fence::after_thread_sync;\nshl.b32 %r774, %r164, 3;\nadd.s32 %r772, %r774, %r12;\n{\n"
    ".reg .pred p;\nL_W_79:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r772], %r165, 10000000;\n@!p bra L_W_79;\n}\nshl.b32 %r775, %r164, 13;\nadd.s32 %r776, %r775, %r5;\nshr.u32 %r777, %r776, 4;\n"
    "and.b32 %r778, %r777, 16320;\ncvt.u64.u32 %rd16, %r778;\nor.b64 %rd17, %rd16, -9223301530671579136;\n@%p229 bra $L__BB2_82;\nmov.b32 %r784, 270598160;\n"
    "tcgen05.mma.cta_group::2.kind::f8f6f4 [%r26], [%r128], %rd17, %r784, 0;\nbra.uni $L__BB2_83;\n$L__BB2_82:\nmov.b32 %r781, 270598160;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r26], [%r128], %rd17, %r781, 1;\n$L__BB2_83:\n"
    "add.s64 %rd84, %rd16, -9223301530671579008;\nmov.b32 %r793, 270598160;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r26], [%r131], %rd84, %r793, 1;\nadd.s64 %rd85, %rd16, -9223301530671578880;\n"
    "tcgen05.mma.cta_group::2.kind::f8f6f4 [%r26], [%r132], %rd85, %r793, 1;\nadd.s64 %rd86, %rd16, -9223301530671578752;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r26], [%r133], %rd86, %r793, 1;\n"
    "setp.ne.s32 %p230, %r1137, %r154;\n@%p230 bra $L__BB2_85;\nmov.b16 %rs18, 3;\ntcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r18], %rs18;\n$L__BB2_85:\n"
    "add.s32 %r1141, %r1141, 1;\nsetp.ge.s32 %p232, %r163, %r147;\n@%p232 bra $L__BB2_88;\nshl.b32 %r806, %r166, 3;\nadd.s32 %r795, %r806, %r10;\n{\n.reg .pred p;\nL_W_80:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r795], %r167, 10000000;\n@!p bra L_W_80;\n}\nshl.b32 %r807, %r166, 13;\nadd.s32 %r808, %r807, %r4;\nshr.u32 %r809, %r808, 4;\nand.b32 %r810, %r809, 16320;\n"
    "cvt.u64.u32 %rd95, %r810;\nor.b64 %rd88, %rd95, 4611756662049538048;\nmov.b32 %r804, 270532624;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r128], %rd8, %rd88, %r804, 0;\nor.b64 %rd90, %rd95, 4611756662049538050;\n"
    "tcgen05.mma.cta_group::2.kind::f8f6f4 [%r128], %rd10, %rd90, %r804, 1;\nor.b64 %rd92, %rd95, 4611756662049538052;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r128], %rd11, %rd92, %r804, 1;\n"
    "or.b64 %rd94, %rd95, 4611756662049538054;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r128], %rd12, %rd94, %r804, 1;\nmov.b16 %rs19, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r14], %rs19;\nsetp.ne.s32 %p234, %r1137, %r155;\nmov.pred %p290, 0;\n@%p234 bra $L__BB2_88;\nmov.b16 %rs20, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r7], %rs20;\n$L__BB2_88:\nsetp.ge.s32 %p236, %r1137, %r148;\n@%p236 bra $L__BB2_103;\nsetp.eq.s32 %p237, %r1134, 0;\n"
    "setp.ne.s32 %p238, %r1137, 0;\nor.pred %p239, %p237, %p238;\n@%p239 bra $L__BB2_91;\n{\n.reg .pred p;\nL_W_81:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r21], %r156, 10000000;\n@!p bra L_W_81;\n}\n"
    "tcgen05.fence::after_thread_sync;\n$L__BB2_91:\nsetp.lt.s32 %p240, %r1137, %r147;\nand.b32 %r815, %r1142, 1;\n{\n.reg .pred p;\nL_W_82:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r17], %r815, 10000000;\n"
    "@!p bra L_W_82;\n}\ntcgen05.fence::after_thread_sync;\n@%p240 bra $L__BB2_93;\nshl.b32 %r818, %r164, 3;\nadd.s32 %r816, %r818, %r12;\n{\n.reg .pred p;\nL_W_83:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r816], %r165, 10000000;\n@!p bra L_W_83;\n}\n$L__BB2_93:\nsetp.ne.s32 %p241, %r1137, 0;\nshl.b32 %r819, %r164, 13;\nadd.s32 %r820, %r819, %r5;\nshr.u32 %r821, %r820, 4;\n"
    "and.b32 %r822, %r821, 16320;\ncvt.u64.u32 %rd18, %r822;\nor.b64 %rd19, %rd18, -9223301530671579136;\n@%p241 bra $L__BB2_95;\nmov.b32 %r828, 270598160;\n"
    "tcgen05.mma.cta_group::2.kind::f8f6f4 [%r130], [%r129], %rd19, %r828, 0;\nbra.uni $L__BB2_96;\n$L__BB2_95:\nmov.b32 %r825, 270598160;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r130], [%r129], %rd19, %r825, 1;\n"
    "$L__BB2_96:\nadd.s64 %rd98, %rd18, -9223301530671579008;\nmov.b32 %r837, 270598160;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r130], [%r134], %rd98, %r837, 1;\nadd.s64 %rd99, %rd18, -9223301530671578880;\n"
    "tcgen05.mma.cta_group::2.kind::f8f6f4 [%r130], [%r135], %rd99, %r837, 1;\nadd.s64 %rd100, %rd18, -9223301530671578752;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r130], [%r136], %rd100, %r837, 1;\n"
    "setp.ne.s32 %p242, %r1137, %r157;\n@%p242 bra $L__BB2_98;\nmov.b16 %rs21, 3;\ntcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r19], %rs21;\n$L__BB2_98:\n"
    "add.s32 %r1142, %r1142, 1;\nsetp.ge.s32 %p243, %r163, %r148;\n@%p243 bra $L__BB2_103;\nnot.pred %p244, %p290;\n@%p244 bra $L__BB2_101;\nshl.b32 %r841, %r166, 3;\nadd.s32 %r839, %r841, %r10;\n{\n.reg .pred p;\nL_W_84:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r839], %r167, 10000000;\n@!p bra L_W_84;\n}\n$L__BB2_101:\nshl.b32 %r851, %r166, 13;\nadd.s32 %r852, %r851, %r4;\nshr.u32 %r853, %r852, 4;\nand.b32 %r854, %r853, 16320;\n"
    "cvt.u64.u32 %rd109, %r854;\nor.b64 %rd102, %rd109, 4611756662049538048;\nmov.b32 %r849, 270532624;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r129], %rd9, %rd102, %r849, 0;\nor.b64 %rd104, %rd109, 4611756662049538050;\n"
    "tcgen05.mma.cta_group::2.kind::f8f6f4 [%r129], %rd13, %rd104, %r849, 1;\nor.b64 %rd106, %rd109, 4611756662049538052;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r129], %rd14, %rd106, %r849, 1;\n"
    "or.b64 %rd108, %rd109, 4611756662049538054;\ntcgen05.mma.cta_group::2.kind::f8f6f4 [%r129], %rd15, %rd108, %r849, 1;\nmov.b16 %rs22, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r15], %rs22;\nsetp.ne.s32 %p245, %r1137, %r158;\n@%p245 bra $L__BB2_103;\nmov.b16 %rs23, 3;\n"
    "tcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r9], %rs23;\n$L__BB2_103:\nsetp.ge.s32 %p246, %r163, %r149;\nshl.b32 %r857, %r164, 3;\nadd.s32 %r856, %r857, %r13;\n"
    "mov.b16 %rs24, 3;\ntcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r856], %rs24;\n@%p246 bra $L__BB2_105;\nshl.b32 %r859, %r166, 3;\nadd.s32 %r858, %r859, %r11;\n"
    "mov.b16 %rs25, 3;\ntcgen05.commit.cta_group::2.mbarrier::arrive::one.shared::cluster.multicast::cluster.b64 [%r858], %rs25;\nadd.s32 %r1131, %r1131, 1;\n$L__BB2_105:\nsetp.lt.s32 %p247, %r163, %r149;\n"
    "mov.u32 %r1137, %r163;\n@%p247 bra $L__BB2_77;\nsetp.gt.s32 %p248, %r148, 0;\nsetp.gt.s32 %p249, %r147, 0;\nselp.u32 %r860, 1, 0, %p249;\nadd.s32 %r1135, %r1135, %r860;\nselp.u32 %r861, 1, 0, %p248;\n"
    "add.s32 %r1134, %r1134, %r861;\nadd.s32 %r1130, %r163, %r1130;\n$L__BB2_107:\nadd.s32 %r1129, %r1129, 1;\nsetp.ne.s32 %p250, %r1129, %r32;\n@%p250 bra $L__BB2_62;\n$L__BB2_108:\nsetp.ne.s32 %p289, %r25, 8;\n"
    "tcgen05.fence::before_thread_sync;\nbarrier.cluster.arrive.aligned;\nbarrier.cluster.wait.aligned;\n@%p289 bra $L__BB2_171;\ntcgen05.fence::after_thread_sync;\ntcgen05.dealloc.cta_group::2.sync.aligned.b32 %r26, 512;\n"
    "bra.uni $L__BB2_171;\n$L__BB2_110:\nsetmaxnreg.inc.sync.aligned.u32 208;\nshl.b32 %r332, %r25, 21;\nand.b32 %r333, %r332, 6291456;\nsetp.lt.u32 %p10, %r24, 128;\nselp.b32 %r334, 0, 128, %p10;\n"
    "add.s32 %r335, %r26, %r334;\nor.b32 %r184, %r335, %r333;\nselp.b32 %r336, 256, 384, %p10;\nadd.s32 %r337, %r26, %r336;\nor.b32 %r185, %r337, %r333;\nselp.b32 %r186, %r14, %r15, %p10;\n"
    "mul.ftz.f32 %f1, %f692, 0f3FB8AA3B;\nmov.b32 %r331, 2139095040;\nmov.b32 %f694, %r331;\nneg.ftz.f32 %f2, %f694;\nld.shared.u32 %r338, [%r22+164364];\nsetp.lt.s32 %p11, %r338, 1;\n@%p11 bra $L__BB2_170;\n"
    "setp.ne.s32 %p12, %r225, 0;\nmul.lo.s32 %r187, %r221, %r220;\nsetp.gt.s32 %p13, %r187, %r28;\nand.pred %p2, %p12, %p13;\nshl.b32 %r188, %r226, 7;\ncvta.to.global.u64 %rd20, %rd27;\nmov.b32 %r1150, 0;\n"
    "cvt.s64.s32 %rd45, %r224;\nmov.u32 %r1151, %r1150;\nmov.u32 %r1152, %r1150;\n$L__BB2_112:\nsetp.gt.u32 %p14, %r27, 15;\nld.shared.u32 %r341, [%r22+164356];\nsetp.lt.s32 %p15, %r341, 9;\nshr.u32 %r342, %r27, 2;\n"
    "add.s32 %r343, %r342, -2;\nselp.b32 %r344, %r343, 0, %p14;\nselp.b32 %r345, %r344, 0, %p15;\nselp.b32 %r193, %r345, 0, %p2;\nsetp.lt.s32 %p16, %r193, 1;\nmov.u32 %r1153, %r29;\n@%p16 bra $L__BB2_114;\n"
    "shr.u32 %r346, %r1150, 1;\nmad.lo.s32 %r347, %r193, %r346, %r29;\nrem.u32 %r1153, %r347, %r28;\n$L__BB2_114:\nsetp.ne.s32 %p17, %r225, 0;\nand.b32 %r348, %r1150, 1;\nsetp.eq.b32 %p18, %r348, 1;\nnot.b32 %r349, %r1153;\n"
    "add.s32 %r350, %r28, %r349;\nselp.b32 %r351, %r350, %r1153, %p18;\nselp.b32 %r352, %r351, %r1153, %p17;\nmad.lo.s32 %r353, %r1150, %r28, %r352;\nld.shared.u32 %r354, [%r22+164360];\nsetp.ge.s32 %p19, %r353, %r354;\n"
    "@%p19 bra $L__BB2_169;\nsetp.eq.s32 %p20, %r225, 0;\ndiv.s32 %r355, %r353, %r187;\nnot.b32 %r356, %r355;\nadd.s32 %r357, %r341, %r356;\nselp.b32 %r358, %r355, %r357, %p20;\nshl.b32 %r359, %r358, 9;\n"
    "setp.lt.u32 %p21, %r24, 128;\nselp.b32 %r361, 0, 256, %p21;\nor.b32 %r362, %r359, %r361;\nadd.s32 %r363, %r362, 256;\nmin.s32 %r364, %r363, %r223;\nsetp.lt.s32 %p22, %r362, %r223;\nmin.s32 %r365, %r364, %r224;\n"
    "selp.b32 %r366, %r224, %r365, %p20;\nadd.s32 %r367, %r366, 127;\nshr.s32 %r368, %r367, 7;\nselp.b32 %r197, %r368, 0, %p22;\nadd.s32 %r198, %r362, %r188;\nand.b32 %r369, %r24, 127;\nadd.s32 %r199, %r198, %r369;\n"
    "setp.lt.s32 %p23, %r197, 1;\nmov.f32 %f4677, 0f00000000;\nmov.u32 %r1155, %r1152;\nmov.f32 %f4674, %f2;\n@%p23 bra $L__BB2_131;\nsetp.eq.s32 %p24, %r225, 0;\nsetp.lt.s32 %p25, %r199, %r223;\nadd.s32 %r371, %r199, 1;\n"
    "min.s32 %r372, %r371, %r224;\nselp.b32 %r373, %r224, %r372, %p24;\nselp.b32 %r200, %r373, 0, %p25;\nmov.f32 %f4677, 0f00000000;\nmov.b32 %r1154, 0;\nmov.f32 %f4674, %f2;\n$L__BB2_117:\nmov.f32 %f4, %f4674;\n"
    "add.s32 %r380, %r198, 128;\nsetp.gt.s32 %p26, %r380, %r223;\nadd.s32 %r381, %r1154, %r1152;\nshl.b32 %r202, %r1154, 7;\nand.b32 %r375, %r381, 1;\n{\n.reg .pred p;\nL_W_85:\n"
    "mbarrier.try_wait.parity.shared::cta.b64 p, [%r186], %r375, 10000000;\n@!p bra L_W_85;\n}\ntcgen05.fence::after_thread_sync;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4638,%f4639,%f4640,%f4641,%f4642,%f4643,%f4644,%f4645,%f4646,%f4647,%f4648,%f4649,%f4650,%f4651,%f4652,%f4653,%f4654,%f4655,%f4656,%f4657,%f4658,%f4659,%f4660,%f4661,%f4662,%f4663,%f4664,%f4665,%f4666,%f4667,%f4668,%f4669}, [%r185];\n"
    "add.s32 %r377, %r185, 32;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4606,%f4607,%f4608,%f4609,%f4610,%f4611,%f4612,%f4613,%f4614,%f4615,%f4616,%f4617,%f4618,%f4619,%f4620,%f4621,%f4622,%f4623,%f4624,%f4625,%f4626,%f4627,%f4628,%f4629,%f4630,%f4631,%f4632,%f4633,%f4634,%f4635,%f4636,%f4637}, [%r377];\n"
    "add.s32 %r378, %r185, 64;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4573,%f4572,%f4571,%f4570,%f4569,%f4568,%f4567,%f4566,%f4565,%f4564,%f4563,%f4562,%f4561,%f4560,%f4559,%f4558,%f4557,%f4556,%f4555,%f4554,%f4553,%f4552,%f4551,%f4550,%f4549,%f4548,%f4547,%f4546,%f4545,%f4544,%f4543,%f4542}, [%r378];\n"
    "add.s32 %r379, %r185, 96;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4605,%f4604,%f4603,%f4602,%f4601,%f4600,%f4599,%f4598,%f4597,%f4596,%f4595,%f4594,%f4593,%f4592,%f4591,%f4590,%f4589,%f4588,%f4587,%f4586,%f4585,%f4584,%f4583,%f4582,%f4581,%f4580,%f4579,%f4578,%f4577,%f4576,%f4575,%f4574}, [%r379];\n"
    "tcgen05.wait::ld.sync.aligned;\nadd.s32 %r382, %r202, 128;\nsetp.gt.s32 %p27, %r382, %r224;\nor.pred %p28, %p27, %p26;\n@%p28 bra $L__BB2_120;\nsetp.ne.s32 %p29, %r225, 0;\nadd.s32 %r383, %r202, 127;\n"
    "setp.gt.s32 %p30, %r383, %r198;\nand.pred %p31, %p29, %p30;\n@%p31 bra $L__BB2_120;\nmax.NaN.f32 %f1209, %f4, %f4638;\nmax.NaN.f32 %f1212, %f2, %f4606;\nmax.NaN.f32 %f1215, %f2, %f4573;\n"
    "max.NaN.f32 %f1218, %f2, %f4605;\nmax.NaN.f32 %f1221, %f1209, %f4639;\nmax.NaN.f32 %f1224, %f1212, %f4607;\nmax.NaN.f32 %f1227, %f1215, %f4572;\nmax.NaN.f32 %f1230, %f1218, %f4604;\nmax.NaN.f32 %f1233, %f1221, %f4640;\n"
    "max.NaN.f32 %f1236, %f1224, %f4608;\nmax.NaN.f32 %f1239, %f1227, %f4571;\nmax.NaN.f32 %f1242, %f1230, %f4603;\nmax.NaN.f32 %f1245, %f1233, %f4641;\nmax.NaN.f32 %f1248, %f1236, %f4609;\n"
    "max.NaN.f32 %f1251, %f1239, %f4570;\nmax.NaN.f32 %f1254, %f1242, %f4602;\nmax.NaN.f32 %f1257, %f1245, %f4642;\nmax.NaN.f32 %f1260, %f1248, %f4610;\nmax.NaN.f32 %f1263, %f1251, %f4569;\n"
    "max.NaN.f32 %f1266, %f1254, %f4601;\nmax.NaN.f32 %f1269, %f1257, %f4643;\nmax.NaN.f32 %f1272, %f1260, %f4611;\nmax.NaN.f32 %f1275, %f1263, %f4568;\nmax.NaN.f32 %f1278, %f1266, %f4600;\n"
    "max.NaN.f32 %f1281, %f1269, %f4644;\nmax.NaN.f32 %f1284, %f1272, %f4612;\nmax.NaN.f32 %f1287, %f1275, %f4567;\nmax.NaN.f32 %f1290, %f1278, %f4599;\nmax.NaN.f32 %f1293, %f1281, %f4645;\n"
    "max.NaN.f32 %f1296, %f1284, %f4613;\nmax.NaN.f32 %f1299, %f1287, %f4566;\nmax.NaN.f32 %f1302, %f1290, %f4598;\nmax.NaN.f32 %f1305, %f1293, %f4646;\nmax.NaN.f32 %f1308, %f1296, %f4614;\n"
    "max.NaN.f32 %f1311, %f1299, %f4565;\nmax.NaN.f32 %f1314, %f1302, %f4597;\nmax.NaN.f32 %f1317, %f1305, %f4647;\nmax.NaN.f32 %f1320, %f1308, %f4615;\nmax.NaN.f32 %f1323, %f1311, %f4564;\n"
    "max.NaN.f32 %f1326, %f1314, %f4596;\nmax.NaN.f32 %f1329, %f1317, %f4648;\nmax.NaN.f32 %f1332, %f1320, %f4616;\nmax.NaN.f32 %f1335, %f1323, %f4563;\nmax.NaN.f32 %f1338, %f1326, %f4595;\n"
    "max.NaN.f32 %f1341, %f1329, %f4649;\nmax.NaN.f32 %f1344, %f1332, %f4617;\nmax.NaN.f32 %f1347, %f1335, %f4562;\nmax.NaN.f32 %f1350, %f1338, %f4594;\nmax.NaN.f32 %f1353, %f1341, %f4650;\n"
    "max.NaN.f32 %f1356, %f1344, %f4618;\nmax.NaN.f32 %f1359, %f1347, %f4561;\nmax.NaN.f32 %f1362, %f1350, %f4593;\nmax.NaN.f32 %f1365, %f1353, %f4651;\nmax.NaN.f32 %f1368, %f1356, %f4619;\n"
    "max.NaN.f32 %f1371, %f1359, %f4560;\nmax.NaN.f32 %f1374, %f1362, %f4592;\nmax.NaN.f32 %f1377, %f1365, %f4652;\nmax.NaN.f32 %f1380, %f1368, %f4620;\nmax.NaN.f32 %f1383, %f1371, %f4559;\n"
    "max.NaN.f32 %f1386, %f1374, %f4591;\nmax.NaN.f32 %f1389, %f1377, %f4653;\nmax.NaN.f32 %f1392, %f1380, %f4621;\nmax.NaN.f32 %f1395, %f1383, %f4558;\nmax.NaN.f32 %f1398, %f1386, %f4590;\n"
    "max.NaN.f32 %f1401, %f1389, %f4654;\nmax.NaN.f32 %f1404, %f1392, %f4622;\nmax.NaN.f32 %f1407, %f1395, %f4557;\nmax.NaN.f32 %f1410, %f1398, %f4589;\nmax.NaN.f32 %f1413, %f1401, %f4655;\n"
    "max.NaN.f32 %f1416, %f1404, %f4623;\nmax.NaN.f32 %f1419, %f1407, %f4556;\nmax.NaN.f32 %f1422, %f1410, %f4588;\nmax.NaN.f32 %f1425, %f1413, %f4656;\nmax.NaN.f32 %f1428, %f1416, %f4624;\n"
    "max.NaN.f32 %f1431, %f1419, %f4555;\nmax.NaN.f32 %f1434, %f1422, %f4587;\nmax.NaN.f32 %f1437, %f1425, %f4657;\nmax.NaN.f32 %f1440, %f1428, %f4625;\nmax.NaN.f32 %f1443, %f1431, %f4554;\n"
    "max.NaN.f32 %f1446, %f1434, %f4586;\nmax.NaN.f32 %f1449, %f1437, %f4658;\nmax.NaN.f32 %f1452, %f1440, %f4626;\nmax.NaN.f32 %f1455, %f1443, %f4553;\nmax.NaN.f32 %f1458, %f1446, %f4585;\n"
    "max.NaN.f32 %f1461, %f1449, %f4659;\nmax.NaN.f32 %f1464, %f1452, %f4627;\nmax.NaN.f32 %f1467, %f1455, %f4552;\nmax.NaN.f32 %f1470, %f1458, %f4584;\nmax.NaN.f32 %f1473, %f1461, %f4660;\n"
    "max.NaN.f32 %f1476, %f1464, %f4628;\nmax.NaN.f32 %f1479, %f1467, %f4551;\nmax.NaN.f32 %f1482, %f1470, %f4583;\nmax.NaN.f32 %f1485, %f1473, %f4661;\nmax.NaN.f32 %f1488, %f1476, %f4629;\n"
    "max.NaN.f32 %f1491, %f1479, %f4550;\nmax.NaN.f32 %f1494, %f1482, %f4582;\nmax.NaN.f32 %f1497, %f1485, %f4662;\nmax.NaN.f32 %f1500, %f1488, %f4630;\nmax.NaN.f32 %f1503, %f1491, %f4549;\n"
    "max.NaN.f32 %f1506, %f1494, %f4581;\nmax.NaN.f32 %f1509, %f1497, %f4663;\nmax.NaN.f32 %f1512, %f1500, %f4631;\nmax.NaN.f32 %f1515, %f1503, %f4548;\nmax.NaN.f32 %f1518, %f1506, %f4580;\n"
    "max.NaN.f32 %f1521, %f1509, %f4664;\nmax.NaN.f32 %f1524, %f1512, %f4632;\nmax.NaN.f32 %f1527, %f1515, %f4547;\nmax.NaN.f32 %f1530, %f1518, %f4579;\nmax.NaN.f32 %f1533, %f1521, %f4665;\n"
    "max.NaN.f32 %f1536, %f1524, %f4633;\nmax.NaN.f32 %f1539, %f1527, %f4546;\nmax.NaN.f32 %f1542, %f1530, %f4578;\nmax.NaN.f32 %f1545, %f1533, %f4666;\nmax.NaN.f32 %f1548, %f1536, %f4634;\n"
    "max.NaN.f32 %f1551, %f1539, %f4545;\nmax.NaN.f32 %f1554, %f1542, %f4577;\nmax.NaN.f32 %f1557, %f1545, %f4667;\nmax.NaN.f32 %f1560, %f1548, %f4635;\nmax.NaN.f32 %f1563, %f1551, %f4544;\n"
    "max.NaN.f32 %f1566, %f1554, %f4576;\nmax.NaN.f32 %f1569, %f1557, %f4668;\nmax.NaN.f32 %f1572, %f1560, %f4636;\nmax.NaN.f32 %f1575, %f1563, %f4543;\nmax.NaN.f32 %f1578, %f1566, %f4575;\n"
    "max.NaN.f32 %f4670, %f1569, %f4669;\nmax.NaN.f32 %f4671, %f1572, %f4637;\nmax.NaN.f32 %f4672, %f1575, %f4542;\nmax.NaN.f32 %f4673, %f1578, %f4574;\nbra.uni $L__BB2_121;\n$L__BB2_120:\nadd.s32 %r384, %r202, 32;\n"
    "add.s32 %r385, %r202, 64;\nadd.s32 %r386, %r202, 96;\nsetp.lt.s32 %p32, %r202, %r200;\nselp.f32 %f4638, %f4638, %f2, %p32;\nsetp.lt.s32 %p33, %r384, %r200;\nselp.f32 %f4606, %f4606, %f2, %p33;\n"
    "setp.lt.s32 %p34, %r385, %r200;\nselp.f32 %f4573, %f4573, %f2, %p34;\nsetp.lt.s32 %p35, %r386, %r200;\nselp.f32 %f4605, %f4605, %f2, %p35;\nmax.NaN.f32 %f825, %f4, %f4638;\nmax.NaN.f32 %f828, %f2, %f4606;\n"
    "max.NaN.f32 %f831, %f2, %f4573;\nmax.NaN.f32 %f834, %f2, %f4605;\nadd.s32 %r387, %r202, 1;\nsetp.lt.s32 %p36, %r387, %r200;\nselp.f32 %f4639, %f4639, %f2, %p36;\nadd.s32 %r388, %r202, 33;\n"
    "setp.lt.s32 %p37, %r388, %r200;\nselp.f32 %f4607, %f4607, %f2, %p37;\nadd.s32 %r389, %r202, 65;\nsetp.lt.s32 %p38, %r389, %r200;\nselp.f32 %f4572, %f4572, %f2, %p38;\nadd.s32 %r390, %r202, 97;\n"
    "setp.lt.s32 %p39, %r390, %r200;\nselp.f32 %f4604, %f4604, %f2, %p39;\nmax.NaN.f32 %f837, %f825, %f4639;\nmax.NaN.f32 %f840, %f828, %f4607;\nmax.NaN.f32 %f843, %f831, %f4572;\nmax.NaN.f32 %f846, %f834, %f4604;\n"
    "add.s32 %r391, %r202, 2;\nsetp.lt.s32 %p40, %r391, %r200;\nselp.f32 %f4640, %f4640, %f2, %p40;\nadd.s32 %r392, %r202, 34;\nsetp.lt.s32 %p41, %r392, %r200;\nselp.f32 %f4608, %f4608, %f2, %p41;\nadd.s32 %r393, %r202, 66;\n"
    "setp.lt.s32 %p42, %r393, %r200;\nselp.f32 %f4571, %f4571, %f2, %p42;\nadd.s32 %r394, %r202, 98;\nsetp.lt.s32 %p43, %r394, %r200;\nselp.f32 %f4603, %f4603, %f2, %p43;\nmax.NaN.f32 %f849, %f837, %f4640;\n"
    "max.NaN.f32 %f852, %f840, %f4608;\nmax.NaN.f32 %f855, %f843, %f4571;\nmax.NaN.f32 %f858, %f846, %f4603;\nadd.s32 %r395, %r202, 3;\nsetp.lt.s32 %p44, %r395, %r200;\nselp.f32 %f4641, %f4641, %f2, %p44;\n"
    "add.s32 %r396, %r202, 35;\nsetp.lt.s32 %p45, %r396, %r200;\nselp.f32 %f4609, %f4609, %f2, %p45;\nadd.s32 %r397, %r202, 67;\nsetp.lt.s32 %p46, %r397, %r200;\nselp.f32 %f4570, %f4570, %f2, %p46;\n"
    "add.s32 %r398, %r202, 99;\nsetp.lt.s32 %p47, %r398, %r200;\nselp.f32 %f4602, %f4602, %f2, %p47;\nmax.NaN.f32 %f861, %f849, %f4641;\nmax.NaN.f32 %f864, %f852, %f4609;\nmax.NaN.f32 %f867, %f855, %f4570;\n"
    "max.NaN.f32 %f870, %f858, %f4602;\nadd.s32 %r399, %r202, 4;\nsetp.lt.s32 %p48, %r399, %r200;\nselp.f32 %f4642, %f4642, %f2, %p48;\nadd.s32 %r400, %r202, 36;\nsetp.lt.s32 %p49, %r400, %r200;\n"
    "selp.f32 %f4610, %f4610, %f2, %p49;\nadd.s32 %r401, %r202, 68;\nsetp.lt.s32 %p50, %r401, %r200;\nselp.f32 %f4569, %f4569, %f2, %p50;\nadd.s32 %r402, %r202, 100;\nsetp.lt.s32 %p51, %r402, %r200;\n"
    "selp.f32 %f4601, %f4601, %f2, %p51;\nmax.NaN.f32 %f873, %f861, %f4642;\nmax.NaN.f32 %f876, %f864, %f4610;\nmax.NaN.f32 %f879, %f867, %f4569;\nmax.NaN.f32 %f882, %f870, %f4601;\nadd.s32 %r403, %r202, 5;\n"
    "setp.lt.s32 %p52, %r403, %r200;\nselp.f32 %f4643, %f4643, %f2, %p52;\nadd.s32 %r404, %r202, 37;\nsetp.lt.s32 %p53, %r404, %r200;\nselp.f32 %f4611, %f4611, %f2, %p53;\nadd.s32 %r405, %r202, 69;\n"
    "setp.lt.s32 %p54, %r405, %r200;\nselp.f32 %f4568, %f4568, %f2, %p54;\nadd.s32 %r406, %r202, 101;\nsetp.lt.s32 %p55, %r406, %r200;\nselp.f32 %f4600, %f4600, %f2, %p55;\nmax.NaN.f32 %f885, %f873, %f4643;\n"
    "max.NaN.f32 %f888, %f876, %f4611;\nmax.NaN.f32 %f891, %f879, %f4568;\nmax.NaN.f32 %f894, %f882, %f4600;\nadd.s32 %r407, %r202, 6;\nsetp.lt.s32 %p56, %r407, %r200;\nselp.f32 %f4644, %f4644, %f2, %p56;\n"
    "add.s32 %r408, %r202, 38;\nsetp.lt.s32 %p57, %r408, %r200;\nselp.f32 %f4612, %f4612, %f2, %p57;\nadd.s32 %r409, %r202, 70;\nsetp.lt.s32 %p58, %r409, %r200;\nselp.f32 %f4567, %f4567, %f2, %p58;\n"
    "add.s32 %r410, %r202, 102;\nsetp.lt.s32 %p59, %r410, %r200;\nselp.f32 %f4599, %f4599, %f2, %p59;\nmax.NaN.f32 %f897, %f885, %f4644;\nmax.NaN.f32 %f900, %f888, %f4612;\nmax.NaN.f32 %f903, %f891, %f4567;\n"
    "max.NaN.f32 %f906, %f894, %f4599;\nadd.s32 %r411, %r202, 7;\nsetp.lt.s32 %p60, %r411, %r200;\nselp.f32 %f4645, %f4645, %f2, %p60;\nadd.s32 %r412, %r202, 39;\nsetp.lt.s32 %p61, %r412, %r200;\n"
    "selp.f32 %f4613, %f4613, %f2, %p61;\nadd.s32 %r413, %r202, 71;\nsetp.lt.s32 %p62, %r413, %r200;\nselp.f32 %f4566, %f4566, %f2, %p62;\nadd.s32 %r414, %r202, 103;\nsetp.lt.s32 %p63, %r414, %r200;\n"
    "selp.f32 %f4598, %f4598, %f2, %p63;\nmax.NaN.f32 %f909, %f897, %f4645;\nmax.NaN.f32 %f912, %f900, %f4613;\nmax.NaN.f32 %f915, %f903, %f4566;\nmax.NaN.f32 %f918, %f906, %f4598;\nadd.s32 %r415, %r202, 8;\n"
    "setp.lt.s32 %p64, %r415, %r200;\nselp.f32 %f4646, %f4646, %f2, %p64;\nadd.s32 %r416, %r202, 40;\nsetp.lt.s32 %p65, %r416, %r200;\nselp.f32 %f4614, %f4614, %f2, %p65;\nadd.s32 %r417, %r202, 72;\n"
    "setp.lt.s32 %p66, %r417, %r200;\nselp.f32 %f4565, %f4565, %f2, %p66;\nadd.s32 %r418, %r202, 104;\nsetp.lt.s32 %p67, %r418, %r200;\nselp.f32 %f4597, %f4597, %f2, %p67;\nmax.NaN.f32 %f921, %f909, %f4646;\n"
    "max.NaN.f32 %f924, %f912, %f4614;\nmax.NaN.f32 %f927, %f915, %f4565;\nmax.NaN.f32 %f930, %f918, %f4597;\nadd.s32 %r419, %r202, 9;\nsetp.lt.s32 %p68, %r419, %r200;\nselp.f32 %f4647, %f4647, %f2, %p68;\n"
    "add.s32 %r420, %r202, 41;\nsetp.lt.s32 %p69, %r420, %r200;\nselp.f32 %f4615, %f4615, %f2, %p69;\nadd.s32 %r421, %r202, 73;\nsetp.lt.s32 %p70, %r421, %r200;\nselp.f32 %f4564, %f4564, %f2, %p70;\n"
    "add.s32 %r422, %r202, 105;\nsetp.lt.s32 %p71, %r422, %r200;\nselp.f32 %f4596, %f4596, %f2, %p71;\nmax.NaN.f32 %f933, %f921, %f4647;\nmax.NaN.f32 %f936, %f924, %f4615;\nmax.NaN.f32 %f939, %f927, %f4564;\n"
    "max.NaN.f32 %f942, %f930, %f4596;\nadd.s32 %r423, %r202, 10;\nsetp.lt.s32 %p72, %r423, %r200;\nselp.f32 %f4648, %f4648, %f2, %p72;\nadd.s32 %r424, %r202, 42;\nsetp.lt.s32 %p73, %r424, %r200;\n"
    "selp.f32 %f4616, %f4616, %f2, %p73;\nadd.s32 %r425, %r202, 74;\nsetp.lt.s32 %p74, %r425, %r200;\nselp.f32 %f4563, %f4563, %f2, %p74;\nadd.s32 %r426, %r202, 106;\nsetp.lt.s32 %p75, %r426, %r200;\n"
    "selp.f32 %f4595, %f4595, %f2, %p75;\nmax.NaN.f32 %f945, %f933, %f4648;\nmax.NaN.f32 %f948, %f936, %f4616;\nmax.NaN.f32 %f951, %f939, %f4563;\nmax.NaN.f32 %f954, %f942, %f4595;\nadd.s32 %r427, %r202, 11;\n"
    "setp.lt.s32 %p76, %r427, %r200;\nselp.f32 %f4649, %f4649, %f2, %p76;\nadd.s32 %r428, %r202, 43;\nsetp.lt.s32 %p77, %r428, %r200;\nselp.f32 %f4617, %f4617, %f2, %p77;\nadd.s32 %r429, %r202, 75;\n"
    "setp.lt.s32 %p78, %r429, %r200;\nselp.f32 %f4562, %f4562, %f2, %p78;\nadd.s32 %r430, %r202, 107;\nsetp.lt.s32 %p79, %r430, %r200;\nselp.f32 %f4594, %f4594, %f2, %p79;\nmax.NaN.f32 %f957, %f945, %f4649;\n"
    "max.NaN.f32 %f960, %f948, %f4617;\nmax.NaN.f32 %f963, %f951, %f4562;\nmax.NaN.f32 %f966, %f954, %f4594;\nadd.s32 %r431, %r202, 12;\nsetp.lt.s32 %p80, %r431, %r200;\nselp.f32 %f4650, %f4650, %f2, %p80;\n"
    "add.s32 %r432, %r202, 44;\nsetp.lt.s32 %p81, %r432, %r200;\nselp.f32 %f4618, %f4618, %f2, %p81;\nadd.s32 %r433, %r202, 76;\nsetp.lt.s32 %p82, %r433, %r200;\nselp.f32 %f4561, %f4561, %f2, %p82;\n"
    "add.s32 %r434, %r202, 108;\nsetp.lt.s32 %p83, %r434, %r200;\nselp.f32 %f4593, %f4593, %f2, %p83;\nmax.NaN.f32 %f969, %f957, %f4650;\nmax.NaN.f32 %f972, %f960, %f4618;\nmax.NaN.f32 %f975, %f963, %f4561;\n"
    "max.NaN.f32 %f978, %f966, %f4593;\nadd.s32 %r435, %r202, 13;\nsetp.lt.s32 %p84, %r435, %r200;\nselp.f32 %f4651, %f4651, %f2, %p84;\nadd.s32 %r436, %r202, 45;\nsetp.lt.s32 %p85, %r436, %r200;\n"
    "selp.f32 %f4619, %f4619, %f2, %p85;\nadd.s32 %r437, %r202, 77;\nsetp.lt.s32 %p86, %r437, %r200;\nselp.f32 %f4560, %f4560, %f2, %p86;\nadd.s32 %r438, %r202, 109;\nsetp.lt.s32 %p87, %r438, %r200;\n"
    "selp.f32 %f4592, %f4592, %f2, %p87;\nmax.NaN.f32 %f981, %f969, %f4651;\nmax.NaN.f32 %f984, %f972, %f4619;\nmax.NaN.f32 %f987, %f975, %f4560;\nmax.NaN.f32 %f990, %f978, %f4592;\nadd.s32 %r439, %r202, 14;\n"
    "setp.lt.s32 %p88, %r439, %r200;\nselp.f32 %f4652, %f4652, %f2, %p88;\nadd.s32 %r440, %r202, 46;\nsetp.lt.s32 %p89, %r440, %r200;\nselp.f32 %f4620, %f4620, %f2, %p89;\nadd.s32 %r441, %r202, 78;\n"
    "setp.lt.s32 %p90, %r441, %r200;\nselp.f32 %f4559, %f4559, %f2, %p90;\nadd.s32 %r442, %r202, 110;\nsetp.lt.s32 %p91, %r442, %r200;\nselp.f32 %f4591, %f4591, %f2, %p91;\nmax.NaN.f32 %f993, %f981, %f4652;\n"
    "max.NaN.f32 %f996, %f984, %f4620;\nmax.NaN.f32 %f999, %f987, %f4559;\nmax.NaN.f32 %f1002, %f990, %f4591;\nadd.s32 %r443, %r202, 15;\nsetp.lt.s32 %p92, %r443, %r200;\nselp.f32 %f4653, %f4653, %f2, %p92;\n"
    "add.s32 %r444, %r202, 47;\nsetp.lt.s32 %p93, %r444, %r200;\nselp.f32 %f4621, %f4621, %f2, %p93;\nadd.s32 %r445, %r202, 79;\nsetp.lt.s32 %p94, %r445, %r200;\nselp.f32 %f4558, %f4558, %f2, %p94;\n"
    "add.s32 %r446, %r202, 111;\nsetp.lt.s32 %p95, %r446, %r200;\nselp.f32 %f4590, %f4590, %f2, %p95;\nmax.NaN.f32 %f1005, %f993, %f4653;\nmax.NaN.f32 %f1008, %f996, %f4621;\nmax.NaN.f32 %f1011, %f999, %f4558;\n"
    "max.NaN.f32 %f1014, %f1002, %f4590;\nadd.s32 %r447, %r202, 16;\nsetp.lt.s32 %p96, %r447, %r200;\nselp.f32 %f4654, %f4654, %f2, %p96;\nadd.s32 %r448, %r202, 48;\nsetp.lt.s32 %p97, %r448, %r200;\n"
    "selp.f32 %f4622, %f4622, %f2, %p97;\nadd.s32 %r449, %r202, 80;\nsetp.lt.s32 %p98, %r449, %r200;\nselp.f32 %f4557, %f4557, %f2, %p98;\nadd.s32 %r450, %r202, 112;\nsetp.lt.s32 %p99, %r450, %r200;\n"
    "selp.f32 %f4589, %f4589, %f2, %p99;\nmax.NaN.f32 %f1017, %f1005, %f4654;\nmax.NaN.f32 %f1020, %f1008, %f4622;\nmax.NaN.f32 %f1023, %f1011, %f4557;\nmax.NaN.f32 %f1026, %f1014, %f4589;\nadd.s32 %r451, %r202, 17;\n"
    "setp.lt.s32 %p100, %r451, %r200;\nselp.f32 %f4655, %f4655, %f2, %p100;\nadd.s32 %r452, %r202, 49;\nsetp.lt.s32 %p101, %r452, %r200;\nselp.f32 %f4623, %f4623, %f2, %p101;\nadd.s32 %r453, %r202, 81;\n"
    "setp.lt.s32 %p102, %r453, %r200;\nselp.f32 %f4556, %f4556, %f2, %p102;\nadd.s32 %r454, %r202, 113;\nsetp.lt.s32 %p103, %r454, %r200;\nselp.f32 %f4588, %f4588, %f2, %p103;\nmax.NaN.f32 %f1029, %f1017, %f4655;\n"
    "max.NaN.f32 %f1032, %f1020, %f4623;\nmax.NaN.f32 %f1035, %f1023, %f4556;\nmax.NaN.f32 %f1038, %f1026, %f4588;\nadd.s32 %r455, %r202, 18;\nsetp.lt.s32 %p104, %r455, %r200;\nselp.f32 %f4656, %f4656, %f2, %p104;\n"
    "add.s32 %r456, %r202, 50;\nsetp.lt.s32 %p105, %r456, %r200;\nselp.f32 %f4624, %f4624, %f2, %p105;\nadd.s32 %r457, %r202, 82;\nsetp.lt.s32 %p106, %r457, %r200;\nselp.f32 %f4555, %f4555, %f2, %p106;\n"
    "add.s32 %r458, %r202, 114;\nsetp.lt.s32 %p107, %r458, %r200;\nselp.f32 %f4587, %f4587, %f2, %p107;\nmax.NaN.f32 %f1041, %f1029, %f4656;\nmax.NaN.f32 %f1044, %f1032, %f4624;\nmax.NaN.f32 %f1047, %f1035, %f4555;\n"
    "max.NaN.f32 %f1050, %f1038, %f4587;\nadd.s32 %r459, %r202, 19;\nsetp.lt.s32 %p108, %r459, %r200;\nselp.f32 %f4657, %f4657, %f2, %p108;\nadd.s32 %r460, %r202, 51;\nsetp.lt.s32 %p109, %r460, %r200;\n"
    "selp.f32 %f4625, %f4625, %f2, %p109;\nadd.s32 %r461, %r202, 83;\nsetp.lt.s32 %p110, %r461, %r200;\nselp.f32 %f4554, %f4554, %f2, %p110;\nadd.s32 %r462, %r202, 115;\nsetp.lt.s32 %p111, %r462, %r200;\n"
    "selp.f32 %f4586, %f4586, %f2, %p111;\nmax.NaN.f32 %f1053, %f1041, %f4657;\nmax.NaN.f32 %f1056, %f1044, %f4625;\nmax.NaN.f32 %f1059, %f1047, %f4554;\nmax.NaN.f32 %f1062, %f1050, %f4586;\nadd.s32 %r463, %r202, 20;\n"
    "setp.lt.s32 %p112, %r463, %r200;\nselp.f32 %f4658, %f4658, %f2, %p112;\nadd.s32 %r464, %r202, 52;\nsetp.lt.s32 %p113, %r464, %r200;\nselp.f32 %f4626, %f4626, %f2, %p113;\nadd.s32 %r465, %r202, 84;\n"
    "setp.lt.s32 %p114, %r465, %r200;\nselp.f32 %f4553, %f4553, %f2, %p114;\nadd.s32 %r466, %r202, 116;\nsetp.lt.s32 %p115, %r466, %r200;\nselp.f32 %f4585, %f4585, %f2, %p115;\nmax.NaN.f32 %f1065, %f1053, %f4658;\n"
    "max.NaN.f32 %f1068, %f1056, %f4626;\nmax.NaN.f32 %f1071, %f1059, %f4553;\nmax.NaN.f32 %f1074, %f1062, %f4585;\nadd.s32 %r467, %r202, 21;\nsetp.lt.s32 %p116, %r467, %r200;\nselp.f32 %f4659, %f4659, %f2, %p116;\n"
    "add.s32 %r468, %r202, 53;\nsetp.lt.s32 %p117, %r468, %r200;\nselp.f32 %f4627, %f4627, %f2, %p117;\nadd.s32 %r469, %r202, 85;\nsetp.lt.s32 %p118, %r469, %r200;\nselp.f32 %f4552, %f4552, %f2, %p118;\n"
    "add.s32 %r470, %r202, 117;\nsetp.lt.s32 %p119, %r470, %r200;\nselp.f32 %f4584, %f4584, %f2, %p119;\nmax.NaN.f32 %f1077, %f1065, %f4659;\nmax.NaN.f32 %f1080, %f1068, %f4627;\nmax.NaN.f32 %f1083, %f1071, %f4552;\n"
    "max.NaN.f32 %f1086, %f1074, %f4584;\nadd.s32 %r471, %r202, 22;\nsetp.lt.s32 %p120, %r471, %r200;\nselp.f32 %f4660, %f4660, %f2, %p120;\nadd.s32 %r472, %r202, 54;\nsetp.lt.s32 %p121, %r472, %r200;\n"
    "selp.f32 %f4628, %f4628, %f2, %p121;\nadd.s32 %r473, %r202, 86;\nsetp.lt.s32 %p122, %r473, %r200;\nselp.f32 %f4551, %f4551, %f2, %p122;\nadd.s32 %r474, %r202, 118;\nsetp.lt.s32 %p123, %r474, %r200;\n"
    "selp.f32 %f4583, %f4583, %f2, %p123;\nmax.NaN.f32 %f1089, %f1077, %f4660;\nmax.NaN.f32 %f1092, %f1080, %f4628;\nmax.NaN.f32 %f1095, %f1083, %f4551;\nmax.NaN.f32 %f1098, %f1086, %f4583;\nadd.s32 %r475, %r202, 23;\n"
    "setp.lt.s32 %p124, %r475, %r200;\nselp.f32 %f4661, %f4661, %f2, %p124;\nadd.s32 %r476, %r202, 55;\nsetp.lt.s32 %p125, %r476, %r200;\nselp.f32 %f4629, %f4629, %f2, %p125;\nadd.s32 %r477, %r202, 87;\n"
    "setp.lt.s32 %p126, %r477, %r200;\nselp.f32 %f4550, %f4550, %f2, %p126;\nadd.s32 %r478, %r202, 119;\nsetp.lt.s32 %p127, %r478, %r200;\nselp.f32 %f4582, %f4582, %f2, %p127;\nmax.NaN.f32 %f1101, %f1089, %f4661;\n"
    "max.NaN.f32 %f1104, %f1092, %f4629;\nmax.NaN.f32 %f1107, %f1095, %f4550;\nmax.NaN.f32 %f1110, %f1098, %f4582;\nadd.s32 %r479, %r202, 24;\nsetp.lt.s32 %p128, %r479, %r200;\nselp.f32 %f4662, %f4662, %f2, %p128;\n"
    "add.s32 %r480, %r202, 56;\nsetp.lt.s32 %p129, %r480, %r200;\nselp.f32 %f4630, %f4630, %f2, %p129;\nadd.s32 %r481, %r202, 88;\nsetp.lt.s32 %p130, %r481, %r200;\nselp.f32 %f4549, %f4549, %f2, %p130;\n"
    "add.s32 %r482, %r202, 120;\nsetp.lt.s32 %p131, %r482, %r200;\nselp.f32 %f4581, %f4581, %f2, %p131;\nmax.NaN.f32 %f1113, %f1101, %f4662;\nmax.NaN.f32 %f1116, %f1104, %f4630;\nmax.NaN.f32 %f1119, %f1107, %f4549;\n"
    "max.NaN.f32 %f1122, %f1110, %f4581;\nadd.s32 %r483, %r202, 25;\nsetp.lt.s32 %p132, %r483, %r200;\nselp.f32 %f4663, %f4663, %f2, %p132;\nadd.s32 %r484, %r202, 57;\nsetp.lt.s32 %p133, %r484, %r200;\n"
    "selp.f32 %f4631, %f4631, %f2, %p133;\nadd.s32 %r485, %r202, 89;\nsetp.lt.s32 %p134, %r485, %r200;\nselp.f32 %f4548, %f4548, %f2, %p134;\nadd.s32 %r486, %r202, 121;\nsetp.lt.s32 %p135, %r486, %r200;\n"
    "selp.f32 %f4580, %f4580, %f2, %p135;\nmax.NaN.f32 %f1125, %f1113, %f4663;\nmax.NaN.f32 %f1128, %f1116, %f4631;\nmax.NaN.f32 %f1131, %f1119, %f4548;\nmax.NaN.f32 %f1134, %f1122, %f4580;\nadd.s32 %r487, %r202, 26;\n"
    "setp.lt.s32 %p136, %r487, %r200;\nselp.f32 %f4664, %f4664, %f2, %p136;\nadd.s32 %r488, %r202, 58;\nsetp.lt.s32 %p137, %r488, %r200;\nselp.f32 %f4632, %f4632, %f2, %p137;\nadd.s32 %r489, %r202, 90;\n"
    "setp.lt.s32 %p138, %r489, %r200;\nselp.f32 %f4547, %f4547, %f2, %p138;\nadd.s32 %r490, %r202, 122;\nsetp.lt.s32 %p139, %r490, %r200;\nselp.f32 %f4579, %f4579, %f2, %p139;\nmax.NaN.f32 %f1137, %f1125, %f4664;\n"
    "max.NaN.f32 %f1140, %f1128, %f4632;\nmax.NaN.f32 %f1143, %f1131, %f4547;\nmax.NaN.f32 %f1146, %f1134, %f4579;\nadd.s32 %r491, %r202, 27;\nsetp.lt.s32 %p140, %r491, %r200;\nselp.f32 %f4665, %f4665, %f2, %p140;\n"
    "add.s32 %r492, %r202, 59;\nsetp.lt.s32 %p141, %r492, %r200;\nselp.f32 %f4633, %f4633, %f2, %p141;\nadd.s32 %r493, %r202, 91;\nsetp.lt.s32 %p142, %r493, %r200;\nselp.f32 %f4546, %f4546, %f2, %p142;\n"
    "add.s32 %r494, %r202, 123;\nsetp.lt.s32 %p143, %r494, %r200;\nselp.f32 %f4578, %f4578, %f2, %p143;\nmax.NaN.f32 %f1149, %f1137, %f4665;\nmax.NaN.f32 %f1152, %f1140, %f4633;\nmax.NaN.f32 %f1155, %f1143, %f4546;\n"
    "max.NaN.f32 %f1158, %f1146, %f4578;\nadd.s32 %r495, %r202, 28;\nsetp.lt.s32 %p144, %r495, %r200;\nselp.f32 %f4666, %f4666, %f2, %p144;\nadd.s32 %r496, %r202, 60;\nsetp.lt.s32 %p145, %r496, %r200;\n"
    "selp.f32 %f4634, %f4634, %f2, %p145;\nadd.s32 %r497, %r202, 92;\nsetp.lt.s32 %p146, %r497, %r200;\nselp.f32 %f4545, %f4545, %f2, %p146;\nadd.s32 %r498, %r202, 124;\nsetp.lt.s32 %p147, %r498, %r200;\n"
    "selp.f32 %f4577, %f4577, %f2, %p147;\nmax.NaN.f32 %f1161, %f1149, %f4666;\nmax.NaN.f32 %f1164, %f1152, %f4634;\nmax.NaN.f32 %f1167, %f1155, %f4545;\nmax.NaN.f32 %f1170, %f1158, %f4577;\nadd.s32 %r499, %r202, 29;\n"
    "setp.lt.s32 %p148, %r499, %r200;\nselp.f32 %f4667, %f4667, %f2, %p148;\nadd.s32 %r500, %r202, 61;\nsetp.lt.s32 %p149, %r500, %r200;\nselp.f32 %f4635, %f4635, %f2, %p149;\nadd.s32 %r501, %r202, 93;\n"
    "setp.lt.s32 %p150, %r501, %r200;\nselp.f32 %f4544, %f4544, %f2, %p150;\nadd.s32 %r502, %r202, 125;\nsetp.lt.s32 %p151, %r502, %r200;\nselp.f32 %f4576, %f4576, %f2, %p151;\nmax.NaN.f32 %f1173, %f1161, %f4667;\n"
    "max.NaN.f32 %f1176, %f1164, %f4635;\nmax.NaN.f32 %f1179, %f1167, %f4544;\nmax.NaN.f32 %f1182, %f1170, %f4576;\nadd.s32 %r503, %r202, 30;\nsetp.lt.s32 %p152, %r503, %r200;\nselp.f32 %f4668, %f4668, %f2, %p152;\n"
    "add.s32 %r504, %r202, 62;\nsetp.lt.s32 %p153, %r504, %r200;\nselp.f32 %f4636, %f4636, %f2, %p153;\nadd.s32 %r505, %r202, 94;\nsetp.lt.s32 %p154, %r505, %r200;\nselp.f32 %f4543, %f4543, %f2, %p154;\n"
    "add.s32 %r506, %r202, 126;\nsetp.lt.s32 %p155, %r506, %r200;\nselp.f32 %f4575, %f4575, %f2, %p155;\nmax.NaN.f32 %f1185, %f1173, %f4668;\nmax.NaN.f32 %f1188, %f1176, %f4636;\nmax.NaN.f32 %f1191, %f1179, %f4543;\n"
    "max.NaN.f32 %f1194, %f1182, %f4575;\nadd.s32 %r507, %r202, 31;\nsetp.lt.s32 %p156, %r507, %r200;\nselp.f32 %f4669, %f4669, %f2, %p156;\nadd.s32 %r508, %r202, 63;\nsetp.lt.s32 %p157, %r508, %r200;\n"
    "selp.f32 %f4637, %f4637, %f2, %p157;\nadd.s32 %r509, %r202, 95;\nsetp.lt.s32 %p158, %r509, %r200;\nselp.f32 %f4542, %f4542, %f2, %p158;\nadd.s32 %r510, %r202, 127;\nsetp.lt.s32 %p159, %r510, %r200;\n"
    "selp.f32 %f4574, %f4574, %f2, %p159;\nmax.NaN.f32 %f4670, %f1185, %f4669;\nmax.NaN.f32 %f4671, %f1188, %f4637;\nmax.NaN.f32 %f4672, %f1191, %f4542;\nmax.NaN.f32 %f4673, %f1194, %f4574;\n$L__BB2_121:\n"
    "max.NaN.f32 %f1593, %f4670, %f4671;\nmax.NaN.f32 %f1596, %f4672, %f4673;\nmax.NaN.f32 %f1599, %f1593, %f1596;\nsetp.eq.ftz.f32 %p160, %f4, %f2;\nmov.f32 %f4675, 0f3F800000;\nmov.f32 %f4674, %f1599;\n"
    "@%p160 bra $L__BB2_127;\nsetp.eq.ftz.f32 %p161, %f1599, %f4;\nmov.f32 %f4674, %f4;\n@%p161 bra $L__BB2_127;\n{\n.reg .pred p;\ntestp.finite.f32 p, %f1599;\nselp.s32 %r511, 1, 0, p;\n}\nsetp.eq.s32 %p163, %r511, 0;\n"
    "mov.pred %p291, -1;\n@%p163 bra $L__BB2_125;\n{\n.reg .pred p;\ntestp.finite.f32 p, %f4;\nselp.s32 %r512, 1, 0, p;\n}\nsetp.eq.s32 %p291, %r512, 0;\n$L__BB2_125:\nsub.ftz.f32 %f1607, %f1599, %f4;\n"
    "mul.ftz.f32 %f1608, %f1, %f1607;\nsetp.le.ftz.f32 %p164, %f1608, 0f3FE00000;\nnot.pred %p165, %p291;\nand.pred %p166, %p165, %p164;\nmov.f32 %f4674, %f4;\n@%p166 bra $L__BB2_127;\nsub.ftz.f32 %f1612, %f4, %f1599;\n"
    "mul.ftz.f32 %f1611, %f1, %f1612;\nex2.approx.ftz.f32 %f4675, %f1611;\nmov.f32 %f4674, %f1599;\n$L__BB2_127:\nsetp.eq.ftz.f32 %p167, %f4674, %f2;\nneg.ftz.f32 %f3277, %f4674;\nselp.f32 %f3236, 0f00000000, %f3277, %p167;\n"
    "{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4638, %f4639}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1613, %f1614}, vd;\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4640, %f4641}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1619, %f1620}, vd;\n}\nmov.f32 %f3252, 0f40E00000;\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f1613, %f1614}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1625, %f1626}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f1619, %f1620}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1633, %f1634}, vd;\n}\nex2.approx.ftz.f32 %f1641, %f1625;\n"
    "ex2.approx.ftz.f32 %f1643, %f1626;\nex2.approx.ftz.f32 %f1645, %f1633;\nex2.approx.ftz.f32 %f1647, %f1634;\nmov.f32 %f1658, 0f00000000;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f1658, %f1658}; mov.b64 vb, {%f1641, %f1643};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1649, %f1650}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1658, %f1658}; mov.b64 vb, {%f1645, %f1647};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1655, %f1656}, vd;\n}\n{\n.reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f1643, %f1641;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f1647, %f1645;\nmov.b32 %r513, {lo, hi};\n}\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f4642, %f4643}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1665, %f1666}, vd;\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4644, %f4645}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1671, %f1672}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f1665, %f1666}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1677, %f1678}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f1671, %f1672}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1685, %f1686}, vd;\n}\nex2.approx.ftz.f32 %f1693, %f1677;\n"
    "ex2.approx.ftz.f32 %f1695, %f1678;\nex2.approx.ftz.f32 %f1697, %f1685;\nex2.approx.ftz.f32 %f1699, %f1686;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1649, %f1650}; mov.b64 vb, {%f1693, %f1695};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1701, %f1702}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1655, %f1656}; mov.b64 vb, {%f1697, %f1699};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1707, %f1708}, vd;\n}\n{\n"
    ".reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f1695, %f1693;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f1699, %f1697;\nmov.b32 %r514, {lo, hi};\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4646, %f4647}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1717, %f1718}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4648, %f4649}; mov.b64 vb, {%f3236, %f3236};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1723, %f1724}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f1717, %f1718}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f1729, %f1730}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f1723, %f1724}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1737, %f1738}, vd;\n}\n"
    "ex2.approx.ftz.f32 %f1745, %f1729;\nex2.approx.ftz.f32 %f1747, %f1730;\nex2.approx.ftz.f32 %f1749, %f1737;\nex2.approx.ftz.f32 %f1751, %f1738;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f1701, %f1702}; mov.b64 vb, {%f1745, %f1747};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1753, %f1754}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1707, %f1708}; mov.b64 vb, {%f1749, %f1751};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1759, %f1760}, vd;\n}\n{\n.reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f1747, %f1745;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f1751, %f1749;\nmov.b32 %r515, {lo, hi};\n}\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f4650, %f4651}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1769, %f1770}, vd;\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4652, %f4653}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1775, %f1776}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f1769, %f1770}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1781, %f1782}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f1775, %f1776}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1789, %f1790}, vd;\n}\nex2.approx.ftz.f32 %f1797, %f1781;\n"
    "ex2.approx.ftz.f32 %f1799, %f1782;\nex2.approx.ftz.f32 %f1801, %f1789;\nex2.approx.ftz.f32 %f1803, %f1790;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1753, %f1754}; mov.b64 vb, {%f1797, %f1799};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1805, %f1806}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1759, %f1760}; mov.b64 vb, {%f1801, %f1803};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1811, %f1812}, vd;\n}\n{\n"
    ".reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f1799, %f1797;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f1803, %f1801;\nmov.b32 %r516, {lo, hi};\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4654, %f4655}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1821, %f1822}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4656, %f4657}; mov.b64 vb, {%f3236, %f3236};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1827, %f1828}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f1821, %f1822}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f1833, %f1834}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f1827, %f1828}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1841, %f1842}, vd;\n}\n"
    "ex2.approx.ftz.f32 %f1849, %f1833;\nex2.approx.ftz.f32 %f1851, %f1834;\nex2.approx.ftz.f32 %f1853, %f1841;\nex2.approx.ftz.f32 %f1855, %f1842;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f1805, %f1806}; mov.b64 vb, {%f1849, %f1851};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1857, %f1858}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1811, %f1812}; mov.b64 vb, {%f1853, %f1855};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1863, %f1864}, vd;\n}\n{\n.reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f1851, %f1849;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f1855, %f1853;\nmov.b32 %r517, {lo, hi};\n}\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f4658, %f4659}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1873, %f1874}, vd;\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4660, %f4661}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1879, %f1880}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f1873, %f1874}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1885, %f1886}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f1879, %f1880}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1893, %f1894}, vd;\n}\nex2.approx.ftz.f32 %f1901, %f1885;\n"
    "ex2.approx.ftz.f32 %f1903, %f1886;\nex2.approx.ftz.f32 %f1905, %f1893;\nex2.approx.ftz.f32 %f1907, %f1894;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1857, %f1858}; mov.b64 vb, {%f1901, %f1903};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1909, %f1910}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1863, %f1864}; mov.b64 vb, {%f1905, %f1907};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1915, %f1916}, vd;\n}\n{\n"
    ".reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f1903, %f1901;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f1907, %f1905;\nmov.b32 %r518, {lo, hi};\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4662, %f4663}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1925, %f1926}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4664, %f4665}; mov.b64 vb, {%f3236, %f3236};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1931, %f1932}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f1925, %f1926}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f1937, %f1938}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f1931, %f1932}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1945, %f1946}, vd;\n}\n"
    "ex2.approx.ftz.f32 %f1953, %f1937;\nex2.approx.ftz.f32 %f1955, %f1938;\nex2.approx.ftz.f32 %f1957, %f1945;\nex2.approx.ftz.f32 %f1959, %f1946;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f1909, %f1910}; mov.b64 vb, {%f1953, %f1955};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1961, %f1962}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1915, %f1916}; mov.b64 vb, {%f1957, %f1959};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f1967, %f1968}, vd;\n}\n{\n.reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f1955, %f1953;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f1959, %f1957;\nmov.b32 %r519, {lo, hi};\n}\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f4666, %f4667}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1977, %f1978}, vd;\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4668, %f4669}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f1983, %f1984}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f1977, %f1978}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1989, %f1990}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f1983, %f1984}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f1997, %f1998}, vd;\n}\nex2.approx.ftz.f32 %f2005, %f1989;\n"
    "ex2.approx.ftz.f32 %f2007, %f1990;\nex2.approx.ftz.f32 %f2009, %f1997;\nex2.approx.ftz.f32 %f2011, %f1998;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1961, %f1962}; mov.b64 vb, {%f2005, %f2007};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2013, %f2014}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f1967, %f1968}; mov.b64 vb, {%f2009, %f2011};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2019, %f2020}, vd;\n}\n{\n"
    ".reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2007, %f2005;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2011, %f2009;\nmov.b32 %r520, {lo, hi};\n}\n"
    "tcgen05.st.sync.aligned.32x32b.x8.b32 [%r185], {%r513,%r514,%r515,%r516,%r517,%r518,%r519,%r520};\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4606, %f4607}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\n"
    "mov.b64 {%f2029, %f2030}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4608, %f4609}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2035, %f2036}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2029, %f2030}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2041, %f2042}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2035, %f2036}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2049, %f2050}, vd;\n}\nex2.approx.ftz.f32 %f2057, %f2041;\n"
    "ex2.approx.ftz.f32 %f2059, %f2042;\nex2.approx.ftz.f32 %f2061, %f2049;\nex2.approx.ftz.f32 %f2063, %f2050;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2013, %f2014}; mov.b64 vb, {%f2057, %f2059};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2065, %f2066}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2019, %f2020}; mov.b64 vb, {%f2061, %f2063};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2071, %f2072}, vd;\n}\n{\n"
    ".reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2059, %f2057;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2063, %f2061;\nmov.b32 %r530, {lo, hi};\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4610, %f4611}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2081, %f2082}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4612, %f4613}; mov.b64 vb, {%f3236, %f3236};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2087, %f2088}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2081, %f2082}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2093, %f2094}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2087, %f2088}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2101, %f2102}, vd;\n}\n"
    "ex2.approx.ftz.f32 %f2109, %f2093;\nex2.approx.ftz.f32 %f2111, %f2094;\nex2.approx.ftz.f32 %f2113, %f2101;\nex2.approx.ftz.f32 %f2115, %f2102;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2065, %f2066}; mov.b64 vb, {%f2109, %f2111};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2117, %f2118}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2071, %f2072}; mov.b64 vb, {%f2113, %f2115};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2123, %f2124}, vd;\n}\n{\n.reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2111, %f2109;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2115, %f2113;\nmov.b32 %r531, {lo, hi};\n}\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f4614, %f4615}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2133, %f2134}, vd;\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4616, %f4617}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2139, %f2140}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2133, %f2134}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2145, %f2146}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2139, %f2140}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2153, %f2154}, vd;\n}\nex2.approx.ftz.f32 %f2161, %f2145;\n"
    "ex2.approx.ftz.f32 %f2163, %f2146;\nex2.approx.ftz.f32 %f2165, %f2153;\nex2.approx.ftz.f32 %f2167, %f2154;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2117, %f2118}; mov.b64 vb, {%f2161, %f2163};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2169, %f2170}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2123, %f2124}; mov.b64 vb, {%f2165, %f2167};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2175, %f2176}, vd;\n}\n{\n"
    ".reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2163, %f2161;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2167, %f2165;\nmov.b32 %r532, {lo, hi};\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4618, %f4619}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2185, %f2186}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4620, %f4621}; mov.b64 vb, {%f3236, %f3236};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2191, %f2192}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2185, %f2186}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2197, %f2198}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2191, %f2192}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2205, %f2206}, vd;\n}\n"
    "ex2.approx.ftz.f32 %f2213, %f2197;\nex2.approx.ftz.f32 %f2215, %f2198;\nex2.approx.ftz.f32 %f2217, %f2205;\nex2.approx.ftz.f32 %f2219, %f2206;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2169, %f2170}; mov.b64 vb, {%f2213, %f2215};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2221, %f2222}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2175, %f2176}; mov.b64 vb, {%f2217, %f2219};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2227, %f2228}, vd;\n}\n{\n.reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2215, %f2213;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2219, %f2217;\nmov.b32 %r533, {lo, hi};\n}\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f4622, %f4623}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2237, %f2238}, vd;\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4624, %f4625}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2243, %f2244}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2237, %f2238}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2249, %f2250}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2243, %f2244}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2257, %f2258}, vd;\n}\nex2.approx.ftz.f32 %f2265, %f2249;\n"
    "ex2.approx.ftz.f32 %f2267, %f2250;\nex2.approx.ftz.f32 %f2269, %f2257;\nex2.approx.ftz.f32 %f2271, %f2258;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2221, %f2222}; mov.b64 vb, {%f2265, %f2267};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2273, %f2274}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2227, %f2228}; mov.b64 vb, {%f2269, %f2271};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2279, %f2280}, vd;\n}\n{\n"
    ".reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2267, %f2265;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2271, %f2269;\nmov.b32 %r534, {lo, hi};\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4626, %f4627}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2289, %f2290}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4628, %f4629}; mov.b64 vb, {%f3236, %f3236};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2295, %f2296}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2289, %f2290}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2301, %f2302}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2295, %f2296}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2309, %f2310}, vd;\n}\n"
    "ex2.approx.ftz.f32 %f2317, %f2301;\nex2.approx.ftz.f32 %f2319, %f2302;\nex2.approx.ftz.f32 %f2321, %f2309;\nex2.approx.ftz.f32 %f2323, %f2310;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2273, %f2274}; mov.b64 vb, {%f2317, %f2319};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2325, %f2326}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2279, %f2280}; mov.b64 vb, {%f2321, %f2323};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2331, %f2332}, vd;\n}\n{\n.reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2319, %f2317;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2323, %f2321;\nmov.b32 %r535, {lo, hi};\n}\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f4630, %f4631}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2341, %f2342}, vd;\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4632, %f4633}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2347, %f2348}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2341, %f2342}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2353, %f2354}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2347, %f2348}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2361, %f2362}, vd;\n}\nex2.approx.ftz.f32 %f2369, %f2353;\n"
    "ex2.approx.ftz.f32 %f2371, %f2354;\nex2.approx.ftz.f32 %f2373, %f2361;\nex2.approx.ftz.f32 %f2375, %f2362;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2325, %f2326}; mov.b64 vb, {%f2369, %f2371};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2377, %f2378}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2331, %f2332}; mov.b64 vb, {%f2373, %f2375};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2383, %f2384}, vd;\n}\n{\n"
    ".reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2371, %f2369;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2375, %f2373;\nmov.b32 %r536, {lo, hi};\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4634, %f4635}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2393, %f2394}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4636, %f4637}; mov.b64 vb, {%f3236, %f3236};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2399, %f2400}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2393, %f2394}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2405, %f2406}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2399, %f2400}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2413, %f2414}, vd;\n}\n"
    "ex2.approx.ftz.f32 %f2421, %f2405;\nex2.approx.ftz.f32 %f2423, %f2406;\nex2.approx.ftz.f32 %f2425, %f2413;\nex2.approx.ftz.f32 %f2427, %f2414;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2377, %f2378}; mov.b64 vb, {%f2421, %f2423};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2429, %f2430}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2383, %f2384}; mov.b64 vb, {%f2425, %f2427};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2435, %f2436}, vd;\n}\n{\n.reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2423, %f2421;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2427, %f2425;\nmov.b32 %r537, {lo, hi};\n}\n"
    "add.s32 %r538, %r185, 8;\ntcgen05.st.sync.aligned.32x32b.x8.b32 [%r538], {%r530,%r531,%r532,%r533,%r534,%r535,%r536,%r537};\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4573, %f4572}; mov.b64 vb, {%f3236, %f3236};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2445, %f2446}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4571, %f4570}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2451, %f2452}, vd;\n}\n{\n"
    ".reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2445, %f2446}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2457, %f2458}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2451, %f2452}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2465, %f2466}, vd;\n}\nex2.approx.ftz.f32 %f2473, %f2457;\n"
    "ex2.approx.ftz.f32 %f2475, %f2458;\nex2.approx.ftz.f32 %f2477, %f2465;\nex2.approx.ftz.f32 %f2479, %f2466;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2429, %f2430}; mov.b64 vb, {%f2473, %f2475};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2481, %f2482}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2435, %f2436}; mov.b64 vb, {%f2477, %f2479};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2487, %f2488}, vd;\n}\n{\n"
    ".reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2475, %f2473;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2479, %f2477;\nmov.b32 %r547, {lo, hi};\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4569, %f4568}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2497, %f2498}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4567, %f4566}; mov.b64 vb, {%f3236, %f3236};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2503, %f2504}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2497, %f2498}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2509, %f2510}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2503, %f2504}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2517, %f2518}, vd;\n}\n"
    "ex2.approx.ftz.f32 %f2525, %f2509;\nex2.approx.ftz.f32 %f2527, %f2510;\nex2.approx.ftz.f32 %f2529, %f2517;\nex2.approx.ftz.f32 %f2531, %f2518;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2481, %f2482}; mov.b64 vb, {%f2525, %f2527};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2533, %f2534}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2487, %f2488}; mov.b64 vb, {%f2529, %f2531};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2539, %f2540}, vd;\n}\n{\n.reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2527, %f2525;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2531, %f2529;\nmov.b32 %r548, {lo, hi};\n}\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f4565, %f4564}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2549, %f2550}, vd;\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4563, %f4562}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2555, %f2556}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2549, %f2550}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2561, %f2562}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2555, %f2556}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2569, %f2570}, vd;\n}\nex2.approx.ftz.f32 %f2577, %f2561;\n"
    "ex2.approx.ftz.f32 %f2579, %f2562;\nex2.approx.ftz.f32 %f2581, %f2569;\nex2.approx.ftz.f32 %f2583, %f2570;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2533, %f2534}; mov.b64 vb, {%f2577, %f2579};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2585, %f2586}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2539, %f2540}; mov.b64 vb, {%f2581, %f2583};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2591, %f2592}, vd;\n}\n{\n"
    ".reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2579, %f2577;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2583, %f2581;\nmov.b32 %r549, {lo, hi};\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4561, %f4560}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2601, %f2602}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4559, %f4558}; mov.b64 vb, {%f3236, %f3236};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2607, %f2608}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2601, %f2602}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2613, %f2614}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2607, %f2608}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2621, %f2622}, vd;\n}\n"
    "ex2.approx.ftz.f32 %f2629, %f2613;\nex2.approx.ftz.f32 %f2631, %f2614;\nex2.approx.ftz.f32 %f2633, %f2621;\nex2.approx.ftz.f32 %f2635, %f2622;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2585, %f2586}; mov.b64 vb, {%f2629, %f2631};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2637, %f2638}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2591, %f2592}; mov.b64 vb, {%f2633, %f2635};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2643, %f2644}, vd;\n}\n{\n.reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2631, %f2629;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2635, %f2633;\nmov.b32 %r550, {lo, hi};\n}\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f4557, %f4556}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2653, %f2654}, vd;\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4555, %f4554}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2659, %f2660}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2653, %f2654}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2665, %f2666}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2659, %f2660}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2673, %f2674}, vd;\n}\nex2.approx.ftz.f32 %f2681, %f2665;\n"
    "ex2.approx.ftz.f32 %f2683, %f2666;\nex2.approx.ftz.f32 %f2685, %f2673;\nex2.approx.ftz.f32 %f2687, %f2674;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2637, %f2638}; mov.b64 vb, {%f2681, %f2683};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2689, %f2690}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2643, %f2644}; mov.b64 vb, {%f2685, %f2687};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2695, %f2696}, vd;\n}\n{\n"
    ".reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2683, %f2681;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2687, %f2685;\nmov.b32 %r551, {lo, hi};\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4553, %f4552}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2705, %f2706}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4551, %f4550}; mov.b64 vb, {%f3236, %f3236};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2711, %f2712}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2705, %f2706}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2717, %f2718}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2711, %f2712}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2725, %f2726}, vd;\n}\n"
    "ex2.approx.ftz.f32 %f2733, %f2717;\nex2.approx.ftz.f32 %f2735, %f2718;\nex2.approx.ftz.f32 %f2737, %f2725;\nex2.approx.ftz.f32 %f2739, %f2726;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2689, %f2690}; mov.b64 vb, {%f2733, %f2735};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2741, %f2742}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2695, %f2696}; mov.b64 vb, {%f2737, %f2739};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2747, %f2748}, vd;\n}\n{\n.reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2735, %f2733;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2739, %f2737;\nmov.b32 %r552, {lo, hi};\n}\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f4549, %f4548}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2757, %f2758}, vd;\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4547, %f4546}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2763, %f2764}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2757, %f2758}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2769, %f2770}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2763, %f2764}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2777, %f2778}, vd;\n}\nex2.approx.ftz.f32 %f2785, %f2769;\n"
    "ex2.approx.ftz.f32 %f2787, %f2770;\nex2.approx.ftz.f32 %f2789, %f2777;\nex2.approx.ftz.f32 %f2791, %f2778;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2741, %f2742}; mov.b64 vb, {%f2785, %f2787};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2793, %f2794}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2747, %f2748}; mov.b64 vb, {%f2789, %f2791};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2799, %f2800}, vd;\n}\n{\n"
    ".reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2787, %f2785;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2791, %f2789;\nmov.b32 %r553, {lo, hi};\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4545, %f4544}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2809, %f2810}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4543, %f4542}; mov.b64 vb, {%f3236, %f3236};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2815, %f2816}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2809, %f2810}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2821, %f2822}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2815, %f2816}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2829, %f2830}, vd;\n}\n"
    "ex2.approx.ftz.f32 %f2837, %f2821;\nex2.approx.ftz.f32 %f2839, %f2822;\nex2.approx.ftz.f32 %f2841, %f2829;\nex2.approx.ftz.f32 %f2843, %f2830;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2793, %f2794}; mov.b64 vb, {%f2837, %f2839};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2845, %f2846}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2799, %f2800}; mov.b64 vb, {%f2841, %f2843};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2851, %f2852}, vd;\n}\n{\n.reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2839, %f2837;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2843, %f2841;\nmov.b32 %r554, {lo, hi};\n}\n"
    "add.s32 %r555, %r185, 16;\ntcgen05.st.sync.aligned.32x32b.x8.b32 [%r555], {%r547,%r548,%r549,%r550,%r551,%r552,%r553,%r554};\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4605, %f4604}; mov.b64 vb, {%f3236, %f3236};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2861, %f2862}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4603, %f4602}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2867, %f2868}, vd;\n}\n{\n"
    ".reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2861, %f2862}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2873, %f2874}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2867, %f2868}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2881, %f2882}, vd;\n}\nex2.approx.ftz.f32 %f2889, %f2873;\n"
    "ex2.approx.ftz.f32 %f2891, %f2874;\nex2.approx.ftz.f32 %f2893, %f2881;\nex2.approx.ftz.f32 %f2895, %f2882;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2845, %f2846}; mov.b64 vb, {%f2889, %f2891};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2897, %f2898}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2851, %f2852}; mov.b64 vb, {%f2893, %f2895};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2903, %f2904}, vd;\n}\n{\n"
    ".reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2891, %f2889;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2895, %f2893;\nmov.b32 %r564, {lo, hi};\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4601, %f4600}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2913, %f2914}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4599, %f4598}; mov.b64 vb, {%f3236, %f3236};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2919, %f2920}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2913, %f2914}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f2925, %f2926}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f2919, %f2920}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2933, %f2934}, vd;\n}\n"
    "ex2.approx.ftz.f32 %f2941, %f2925;\nex2.approx.ftz.f32 %f2943, %f2926;\nex2.approx.ftz.f32 %f2945, %f2933;\nex2.approx.ftz.f32 %f2947, %f2934;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f2897, %f2898}; mov.b64 vb, {%f2941, %f2943};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2949, %f2950}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2903, %f2904}; mov.b64 vb, {%f2945, %f2947};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f2955, %f2956}, vd;\n}\n{\n.reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2943, %f2941;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2947, %f2945;\nmov.b32 %r565, {lo, hi};\n}\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f4597, %f4596}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2965, %f2966}, vd;\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4595, %f4594}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f2971, %f2972}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2965, %f2966}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2977, %f2978}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f2971, %f2972}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f2985, %f2986}, vd;\n}\nex2.approx.ftz.f32 %f2993, %f2977;\n"
    "ex2.approx.ftz.f32 %f2995, %f2978;\nex2.approx.ftz.f32 %f2997, %f2985;\nex2.approx.ftz.f32 %f2999, %f2986;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2949, %f2950}; mov.b64 vb, {%f2993, %f2995};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f3001, %f3002}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f2955, %f2956}; mov.b64 vb, {%f2997, %f2999};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3007, %f3008}, vd;\n}\n{\n"
    ".reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f2995, %f2993;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f2999, %f2997;\nmov.b32 %r566, {lo, hi};\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4593, %f4592}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3017, %f3018}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4591, %f4590}; mov.b64 vb, {%f3236, %f3236};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f3023, %f3024}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3017, %f3018}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f3029, %f3030}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3023, %f3024}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3037, %f3038}, vd;\n}\n"
    "ex2.approx.ftz.f32 %f3045, %f3029;\nex2.approx.ftz.f32 %f3047, %f3030;\nex2.approx.ftz.f32 %f3049, %f3037;\nex2.approx.ftz.f32 %f3051, %f3038;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f3001, %f3002}; mov.b64 vb, {%f3045, %f3047};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3053, %f3054}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3007, %f3008}; mov.b64 vb, {%f3049, %f3051};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f3059, %f3060}, vd;\n}\n{\n.reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f3047, %f3045;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f3051, %f3049;\nmov.b32 %r567, {lo, hi};\n}\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f4589, %f4588}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3069, %f3070}, vd;\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4587, %f4586}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3075, %f3076}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3069, %f3070}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3081, %f3082}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3075, %f3076}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3089, %f3090}, vd;\n}\nex2.approx.ftz.f32 %f3097, %f3081;\n"
    "ex2.approx.ftz.f32 %f3099, %f3082;\nex2.approx.ftz.f32 %f3101, %f3089;\nex2.approx.ftz.f32 %f3103, %f3090;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3053, %f3054}; mov.b64 vb, {%f3097, %f3099};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f3105, %f3106}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3059, %f3060}; mov.b64 vb, {%f3101, %f3103};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3111, %f3112}, vd;\n}\n{\n"
    ".reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f3099, %f3097;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f3103, %f3101;\nmov.b32 %r568, {lo, hi};\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4585, %f4584}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3121, %f3122}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4583, %f4582}; mov.b64 vb, {%f3236, %f3236};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f3127, %f3128}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3121, %f3122}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f3133, %f3134}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3127, %f3128}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3141, %f3142}, vd;\n}\n"
    "ex2.approx.ftz.f32 %f3149, %f3133;\nex2.approx.ftz.f32 %f3151, %f3134;\nex2.approx.ftz.f32 %f3153, %f3141;\nex2.approx.ftz.f32 %f3155, %f3142;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f3105, %f3106}; mov.b64 vb, {%f3149, %f3151};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3157, %f3158}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3111, %f3112}; mov.b64 vb, {%f3153, %f3155};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f3163, %f3164}, vd;\n}\n{\n.reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f3151, %f3149;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f3155, %f3153;\nmov.b32 %r569, {lo, hi};\n}\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f4581, %f4580}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3173, %f3174}, vd;\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4579, %f4578}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3179, %f3180}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3173, %f3174}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3185, %f3186}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3179, %f3180}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3193, %f3194}, vd;\n}\nex2.approx.ftz.f32 %f3201, %f3185;\n"
    "ex2.approx.ftz.f32 %f3203, %f3186;\nex2.approx.ftz.f32 %f3205, %f3193;\nex2.approx.ftz.f32 %f3207, %f3194;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3157, %f3158}; mov.b64 vb, {%f3201, %f3203};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f3209, %f3210}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3163, %f3164}; mov.b64 vb, {%f3205, %f3207};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3215, %f3216}, vd;\n}\n{\n"
    ".reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f3203, %f3201;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f3207, %f3205;\nmov.b32 %r570, {lo, hi};\n}\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4577, %f4576}; mov.b64 vb, {%f3236, %f3236};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3225, %f3226}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4575, %f4574}; mov.b64 vb, {%f3236, %f3236};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f3231, %f3232}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3225, %f3226}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f3237, %f3238}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3231, %f3232}; mov.b64 vb, {%f1, %f1}; mov.b64 vc, {%f3252, %f3252};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3245, %f3246}, vd;\n}\n"
    "ex2.approx.ftz.f32 %f3253, %f3237;\nex2.approx.ftz.f32 %f3255, %f3238;\nex2.approx.ftz.f32 %f3257, %f3245;\nex2.approx.ftz.f32 %f3259, %f3246;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f3209, %f3210}; mov.b64 vb, {%f3253, %f3255};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f3261, %f3262}, vd;\n}\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f3215, %f3216}; mov.b64 vb, {%f3257, %f3259};\n"
    "add.rn.f32x2 vd, va, vb;\nmov.b64 {%f3267, %f3268}, vd;\n}\n{\n.reg .b16 lo, hi;\ncvt.rn.satfinite.e4m3x2.f32 lo, %f3255, %f3253;\ncvt.rn.satfinite.e4m3x2.f32 hi, %f3259, %f3257;\nmov.b32 %r571, {lo, hi};\n}\n"
    "add.s32 %r572, %r185, 24;\ntcgen05.st.sync.aligned.32x32b.x8.b32 [%r572], {%r564,%r565,%r566,%r567,%r568,%r569,%r570,%r571};\ntcgen05.wait::st.sync.aligned;\nadd.ftz.f32 %f3278, %f3262, %f3261;\n"
    "add.ftz.f32 %f3279, %f3268, %f3267;\nadd.ftz.f32 %f3280, %f3279, %f3278;\nfma.rn.ftz.f32 %f4677, %f4677, %f4675, %f3280;\nsetp.eq.s32 %p168, %r1154, 0;\n@%p168 bra $L__BB2_130;\n"
    "setp.neu.ftz.f32 %p169, %f4675, 0f3F800000;\nselp.u32 %r583, 1, 0, %p169;\nmov.b32 %r582, -1;\n{\n.reg .pred p, q;\nsetp.ne.s32 p, %r583, 0;\nvote.sync.any.pred q, p, %r582;\nselp.s32 %r581, 1, 0, q;\n}\n"
    "setp.eq.s32 %p170, %r581, 0;\n@%p170 bra $L__BB2_130;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f3281,%f3282,%f3283,%f3284,%f3285,%f3286,%f3287,%f3288,%f3289,%f3290,%f3291,%f3292,%f3293,%f3294,%f3295,%f3296,%f3297,%f3298,%f3299,%f3300,%f3301,%f3302,%f3303,%f3304,%f3305,%f3306,%f3307,%f3308,%f3309,%f3310,%f3311,%f3312}, [%r184];\n"
    "tcgen05.wait::ld.sync.aligned;\nmov.f32 %f4016, 0f00000000;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3281, %f3282}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\n"
    "mov.b64 {%f3313, %f3314}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3283, %f3284}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3321, %f3322}, vd;\n}\n"
    "{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3285, %f3286}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3329, %f3330}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3287, %f3288}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3337, %f3338}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3289, %f3290}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3345, %f3346}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3291, %f3292}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3353, %f3354}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3293, %f3294}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3361, %f3362}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3295, %f3296}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3369, %f3370}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3297, %f3298}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3377, %f3378}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3299, %f3300}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3385, %f3386}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3301, %f3302}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3393, %f3394}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3303, %f3304}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3401, %f3402}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3305, %f3306}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3409, %f3410}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3307, %f3308}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3417, %f3418}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3309, %f3310}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3425, %f3426}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3311, %f3312}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3433, %f3434}, vd;\n}\n"
    "tcgen05.st.sync.aligned.32x32b.x32.b32 [%r184], {%f3313,%f3314,%f3321,%f3322,%f3329,%f3330,%f3337,%f3338,%f3345,%f3346,%f3353,%f3354,%f3361,%f3362,%f3369,%f3370,%f3377,%f3378,%f3385,%f3386,%f3393,%f3394,%f3401,%f3402,%f3409,%f3410,%f3417,%f3418,%f3425,%f3426,%f3433,%f3434};\n"
    "tcgen05.wait::st.sync.aligned;\nadd.s32 %r587, %r184, 32;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f3473,%f3474,%f3475,%f3476,%f3477,%f3478,%f3479,%f3480,%f3481,%f3482,%f3483,%f3484,%f3485,%f3486,%f3487,%f3488,%f3489,%f3490,%f3491,%f3492,%f3493,%f3494,%f3495,%f3496,%f3497,%f3498,%f3499,%f3500,%f3501,%f3502,%f3503,%f3504}, [%r587];\n"
    "tcgen05.wait::ld.sync.aligned;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3473, %f3474}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3505, %f3506}, vd;\n}\n{\n"
    ".reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3475, %f3476}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3513, %f3514}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3477, %f3478}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3521, %f3522}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3479, %f3480}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3529, %f3530}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3481, %f3482}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3537, %f3538}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3483, %f3484}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3545, %f3546}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3485, %f3486}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3553, %f3554}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3487, %f3488}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3561, %f3562}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3489, %f3490}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3569, %f3570}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3491, %f3492}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3577, %f3578}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3493, %f3494}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3585, %f3586}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3495, %f3496}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3593, %f3594}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3497, %f3498}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3601, %f3602}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3499, %f3500}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3609, %f3610}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3501, %f3502}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3617, %f3618}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3503, %f3504}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3625, %f3626}, vd;\n}\n"
    "tcgen05.st.sync.aligned.32x32b.x32.b32 [%r587], {%f3505,%f3506,%f3513,%f3514,%f3521,%f3522,%f3529,%f3530,%f3537,%f3538,%f3545,%f3546,%f3553,%f3554,%f3561,%f3562,%f3569,%f3570,%f3577,%f3578,%f3585,%f3586,%f3593,%f3594,%f3601,%f3602,%f3609,%f3610,%f3617,%f3618,%f3625,%f3626};\n"
    "tcgen05.wait::st.sync.aligned;\nadd.s32 %r589, %r184, 64;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f3665,%f3666,%f3667,%f3668,%f3669,%f3670,%f3671,%f3672,%f3673,%f3674,%f3675,%f3676,%f3677,%f3678,%f3679,%f3680,%f3681,%f3682,%f3683,%f3684,%f3685,%f3686,%f3687,%f3688,%f3689,%f3690,%f3691,%f3692,%f3693,%f3694,%f3695,%f3696}, [%r589];\n"
    "tcgen05.wait::ld.sync.aligned;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3665, %f3666}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3697, %f3698}, vd;\n}\n{\n"
    ".reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3667, %f3668}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3705, %f3706}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3669, %f3670}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3713, %f3714}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3671, %f3672}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3721, %f3722}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3673, %f3674}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3729, %f3730}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3675, %f3676}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3737, %f3738}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3677, %f3678}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3745, %f3746}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3679, %f3680}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3753, %f3754}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3681, %f3682}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3761, %f3762}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3683, %f3684}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3769, %f3770}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3685, %f3686}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3777, %f3778}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3687, %f3688}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3785, %f3786}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3689, %f3690}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3793, %f3794}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3691, %f3692}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3801, %f3802}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3693, %f3694}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3809, %f3810}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3695, %f3696}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3817, %f3818}, vd;\n}\n"
    "tcgen05.st.sync.aligned.32x32b.x32.b32 [%r589], {%f3697,%f3698,%f3705,%f3706,%f3713,%f3714,%f3721,%f3722,%f3729,%f3730,%f3737,%f3738,%f3745,%f3746,%f3753,%f3754,%f3761,%f3762,%f3769,%f3770,%f3777,%f3778,%f3785,%f3786,%f3793,%f3794,%f3801,%f3802,%f3809,%f3810,%f3817,%f3818};\n"
    "tcgen05.wait::st.sync.aligned;\nadd.s32 %r591, %r184, 96;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f3857,%f3858,%f3859,%f3860,%f3861,%f3862,%f3863,%f3864,%f3865,%f3866,%f3867,%f3868,%f3869,%f3870,%f3871,%f3872,%f3873,%f3874,%f3875,%f3876,%f3877,%f3878,%f3879,%f3880,%f3881,%f3882,%f3883,%f3884,%f3885,%f3886,%f3887,%f3888}, [%r591];\n"
    "tcgen05.wait::ld.sync.aligned;\n{\n.reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3857, %f3858}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3889, %f3890}, vd;\n}\n{\n"
    ".reg .b64 va, vb, vc, vd;\nmov.b64 va, {%f3859, %f3860}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3897, %f3898}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3861, %f3862}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3905, %f3906}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3863, %f3864}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3913, %f3914}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3865, %f3866}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3921, %f3922}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3867, %f3868}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3929, %f3930}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3869, %f3870}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3937, %f3938}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3871, %f3872}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3945, %f3946}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3873, %f3874}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3953, %f3954}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3875, %f3876}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3961, %f3962}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3877, %f3878}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3969, %f3970}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3879, %f3880}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3977, %f3978}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3881, %f3882}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3985, %f3986}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3883, %f3884}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f3993, %f3994}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3885, %f3886}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f4001, %f4002}, vd;\n}\n{\n.reg .b64 va, vb, vc, vd;\n"
    "mov.b64 va, {%f3887, %f3888}; mov.b64 vb, {%f4675, %f4675}; mov.b64 vc, {%f4016, %f4016};\nfma.rn.f32x2 vd, va, vb, vc;\nmov.b64 {%f4009, %f4010}, vd;\n}\n"
    "tcgen05.st.sync.aligned.32x32b.x32.b32 [%r591], {%f3889,%f3890,%f3897,%f3898,%f3905,%f3906,%f3913,%f3914,%f3921,%f3922,%f3929,%f3930,%f3937,%f3938,%f3945,%f3946,%f3953,%f3954,%f3961,%f3962,%f3969,%f3970,%f3977,%f3978,%f3985,%f3986,%f3993,%f3994,%f4001,%f4002,%f4009,%f4010};\n"
    "tcgen05.wait::st.sync.aligned;\n$L__BB2_130:\ntcgen05.fence::before_thread_sync;\nadd.s32 %r593, %r186, 16;\nmapa.shared::cluster.u32 %r592, %r593, 0;\nmbarrier.arrive.shared::cluster.b64 _, [%r592];\n"
    "add.s32 %r1154, %r1154, 1;\nadd.s32 %r1155, %r1154, %r1152;\nsetp.ne.s32 %p171, %r1154, %r197;\n@%p171 bra $L__BB2_117;\n$L__BB2_131:\nmov.u32 %r1152, %r1155;\nsetp.lt.s32 %p172, %r197, 1;\n@%p172 bra $L__BB2_133;\n"
    "and.b32 %r596, %r1151, 1;\nadd.s32 %r595, %r186, 32;\n{\n.reg .pred p;\nL_W_86:\nmbarrier.try_wait.parity.shared::cta.b64 p, [%r595], %r596, 10000000;\n@!p bra L_W_86;\n}\ntcgen05.fence::after_thread_sync;\n"
    "add.s32 %r1151, %r1151, 1;\n$L__BB2_133:\nrem.s32 %r208, %r353, %r187;\nld.shared.u32 %r209, [%r22+164368];\nsetp.eq.ftz.f32 %p173, %f4677, 0f00000000;\nmov.f32 %f4678, 0f00000000;\n@%p173 bra $L__BB2_135;\n"
    "ld.param.f32 %f4538, [fa4_fwd_cg2_fp8_bhsd_d128_param_14];\nrcp.rn.f32 %f4050, %f4677;\nmul.ftz.f32 %f4678, %f4538, %f4050;\n$L__BB2_135:\nsetp.lt.s32 %p174, %r197, 1;\nmul.wide.s32 %rd38, %r208, %r223;\n"
    "cvt.s64.s32 %rd39, %r199;\nadd.s64 %rd21, %rd38, %rd39;\nshl.b64 %rd22, %rd21, 7;\nmov.f32 %f4679, 0f00000000;\nmov.f32 %f4680, %f4679;\nmov.f32 %f4681, %f4679;\nmov.f32 %f4682, %f4679;\nmov.f32 %f4683, %f4679;\n"
    "mov.f32 %f4684, %f4679;\nmov.f32 %f4685, %f4679;\nmov.f32 %f4686, %f4679;\nmov.f32 %f4687, %f4679;\nmov.f32 %f4688, %f4679;\nmov.f32 %f4689, %f4679;\nmov.f32 %f4690, %f4679;\nmov.f32 %f4691, %f4679;\n"
    "mov.f32 %f4692, %f4679;\nmov.f32 %f4693, %f4679;\nmov.f32 %f4694, %f4679;\nmov.f32 %f4695, %f4679;\nmov.f32 %f4696, %f4679;\nmov.f32 %f4697, %f4679;\nmov.f32 %f4698, %f4679;\nmov.f32 %f4699, %f4679;\n"
    "mov.f32 %f4700, %f4679;\nmov.f32 %f4701, %f4679;\nmov.f32 %f4702, %f4679;\nmov.f32 %f4703, %f4679;\nmov.f32 %f4704, %f4679;\nmov.f32 %f4705, %f4679;\nmov.f32 %f4706, %f4679;\nmov.f32 %f4707, %f4679;\n"
    "mov.f32 %f4708, %f4679;\nmov.f32 %f4709, %f4679;\nmov.f32 %f4710, %f4679;\n@%p174 bra $L__BB2_137;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4710,%f4709,%f4708,%f4707,%f4706,%f4705,%f4704,%f4703,%f4702,%f4701,%f4700,%f4699,%f4698,%f4697,%f4696,%f4695,%f4694,%f4693,%f4692,%f4691,%f4690,%f4689,%f4688,%f4687,%f4686,%f4685,%f4684,%f4683,%f4682,%f4681,%f4680,%f4679}, [%r184];\n"
    "tcgen05.wait::ld.sync.aligned;\n$L__BB2_137:\nld.param.u64 %rd128, [fa4_fwd_cg2_fp8_bhsd_d128_param_6];\ncvta.to.global.u64 %rd40, %rd128;\nshl.b64 %rd41, %rd22, 1;\nadd.s64 %rd23, %rd40, %rd41;\n"
    "setp.ge.s32 %p175, %r199, %r223;\nmov.f32 %f4745, 0f00000000;\nmov.f32 %f4746, %f4745;\n@%p175 bra $L__BB2_139;\nmul.ftz.f32 %f4098, %f4678, %f4710;\nmul.ftz.f32 %f4099, %f4678, %f4709;\n"
    "mul.ftz.f32 %f4100, %f4678, %f4708;\nmul.ftz.f32 %f4101, %f4678, %f4707;\nmul.ftz.f32 %f4102, %f4678, %f4706;\nmul.ftz.f32 %f4103, %f4678, %f4705;\nmul.ftz.f32 %f4104, %f4678, %f4704;\n"
    "mul.ftz.f32 %f4105, %f4678, %f4703;\nadd.ftz.f32 %f4090, %f4098, %f4100;\nadd.ftz.f32 %f4091, %f4099, %f4101;\nmov.f32 %f4089, 0f00000000;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4089, %f4089}; mov.b64 vb, {%f4090, %f4091};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4086, %f4087}, vd;\n}\nadd.ftz.f32 %f4096, %f4102, %f4104;\nadd.ftz.f32 %f4097, %f4103, %f4105;\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f4086, %f4087}; mov.b64 vb, {%f4096, %f4097};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4092, %f4093}, vd;\n}\ncvt.rn.bf16x2.f32 %r598, %f4099, %f4098;\n"
    "cvt.rn.bf16x2.f32 %r599, %f4101, %f4100;\ncvt.rn.bf16x2.f32 %r600, %f4103, %f4102;\ncvt.rn.bf16x2.f32 %r601, %f4105, %f4104;\nst.global.v4.u32 [%rd23], {%r598, %r599, %r600, %r601};\nmul.ftz.f32 %f4118, %f4678, %f4702;\n"
    "mul.ftz.f32 %f4119, %f4678, %f4701;\nmul.ftz.f32 %f4120, %f4678, %f4700;\nmul.ftz.f32 %f4121, %f4678, %f4699;\nmul.ftz.f32 %f4122, %f4678, %f4698;\nmul.ftz.f32 %f4123, %f4678, %f4697;\n"
    "mul.ftz.f32 %f4124, %f4678, %f4696;\nmul.ftz.f32 %f4125, %f4678, %f4695;\nadd.ftz.f32 %f4110, %f4118, %f4120;\nadd.ftz.f32 %f4111, %f4119, %f4121;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4092, %f4093}; mov.b64 vb, {%f4110, %f4111};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4106, %f4107}, vd;\n}\nadd.ftz.f32 %f4116, %f4122, %f4124;\nadd.ftz.f32 %f4117, %f4123, %f4125;\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f4106, %f4107}; mov.b64 vb, {%f4116, %f4117};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4112, %f4113}, vd;\n}\ncvt.rn.bf16x2.f32 %r602, %f4119, %f4118;\n"
    "cvt.rn.bf16x2.f32 %r603, %f4121, %f4120;\ncvt.rn.bf16x2.f32 %r604, %f4123, %f4122;\ncvt.rn.bf16x2.f32 %r605, %f4125, %f4124;\nst.global.v4.u32 [%rd23+16], {%r602, %r603, %r604, %r605};\n"
    "mul.ftz.f32 %f4138, %f4678, %f4694;\nmul.ftz.f32 %f4139, %f4678, %f4693;\nmul.ftz.f32 %f4140, %f4678, %f4692;\nmul.ftz.f32 %f4141, %f4678, %f4691;\nmul.ftz.f32 %f4142, %f4678, %f4690;\n"
    "mul.ftz.f32 %f4143, %f4678, %f4689;\nmul.ftz.f32 %f4144, %f4678, %f4688;\nmul.ftz.f32 %f4145, %f4678, %f4687;\nadd.ftz.f32 %f4130, %f4138, %f4140;\nadd.ftz.f32 %f4131, %f4139, %f4141;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4112, %f4113}; mov.b64 vb, {%f4130, %f4131};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4126, %f4127}, vd;\n}\nadd.ftz.f32 %f4136, %f4142, %f4144;\nadd.ftz.f32 %f4137, %f4143, %f4145;\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f4126, %f4127}; mov.b64 vb, {%f4136, %f4137};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4132, %f4133}, vd;\n}\ncvt.rn.bf16x2.f32 %r606, %f4139, %f4138;\n"
    "cvt.rn.bf16x2.f32 %r607, %f4141, %f4140;\ncvt.rn.bf16x2.f32 %r608, %f4143, %f4142;\ncvt.rn.bf16x2.f32 %r609, %f4145, %f4144;\nst.global.v4.u32 [%rd23+32], {%r606, %r607, %r608, %r609};\n"
    "mul.ftz.f32 %f4158, %f4678, %f4686;\nmul.ftz.f32 %f4159, %f4678, %f4685;\nmul.ftz.f32 %f4160, %f4678, %f4684;\nmul.ftz.f32 %f4161, %f4678, %f4683;\nmul.ftz.f32 %f4162, %f4678, %f4682;\n"
    "mul.ftz.f32 %f4163, %f4678, %f4681;\nmul.ftz.f32 %f4164, %f4678, %f4680;\nmul.ftz.f32 %f4165, %f4678, %f4679;\nadd.ftz.f32 %f4150, %f4158, %f4160;\nadd.ftz.f32 %f4151, %f4159, %f4161;\n{\n.reg .b64 va, vb, vd;\n"
    "mov.b64 va, {%f4132, %f4133}; mov.b64 vb, {%f4150, %f4151};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4146, %f4147}, vd;\n}\nadd.ftz.f32 %f4156, %f4162, %f4164;\nadd.ftz.f32 %f4157, %f4163, %f4165;\n{\n"
    ".reg .b64 va, vb, vd;\nmov.b64 va, {%f4146, %f4147}; mov.b64 vb, {%f4156, %f4157};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4746, %f4745}, vd;\n}\ncvt.rn.bf16x2.f32 %r610, %f4159, %f4158;\n"
    "cvt.rn.bf16x2.f32 %r611, %f4161, %f4160;\ncvt.rn.bf16x2.f32 %r612, %f4163, %f4162;\ncvt.rn.bf16x2.f32 %r613, %f4165, %f4164;\nst.global.v4.u32 [%rd23+48], {%r610, %r611, %r612, %r613};\n$L__BB2_139:\n"
    "setp.lt.s32 %p176, %r197, 1;\nmov.f32 %f4713, 0f00000000;\nmov.f32 %f4714, %f4713;\nmov.f32 %f4715, %f4713;\nmov.f32 %f4716, %f4713;\nmov.f32 %f4717, %f4713;\nmov.f32 %f4718, %f4713;\nmov.f32 %f4719, %f4713;\n"
    "mov.f32 %f4720, %f4713;\nmov.f32 %f4721, %f4713;\nmov.f32 %f4722, %f4713;\nmov.f32 %f4723, %f4713;\nmov.f32 %f4724, %f4713;\nmov.f32 %f4725, %f4713;\nmov.f32 %f4726, %f4713;\nmov.f32 %f4727, %f4713;\n"
    "mov.f32 %f4728, %f4713;\nmov.f32 %f4729, %f4713;\nmov.f32 %f4730, %f4713;\nmov.f32 %f4731, %f4713;\nmov.f32 %f4732, %f4713;\nmov.f32 %f4733, %f4713;\nmov.f32 %f4734, %f4713;\nmov.f32 %f4735, %f4713;\n"
    "mov.f32 %f4736, %f4713;\nmov.f32 %f4737, %f4713;\nmov.f32 %f4738, %f4713;\nmov.f32 %f4739, %f4713;\nmov.f32 %f4740, %f4713;\nmov.f32 %f4741, %f4713;\nmov.f32 %f4742, %f4713;\nmov.f32 %f4743, %f4713;\n"
    "mov.f32 %f4744, %f4713;\n@%p176 bra $L__BB2_141;\nadd.s32 %r614, %r184, 32;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4744,%f4743,%f4742,%f4741,%f4740,%f4739,%f4738,%f4737,%f4736,%f4735,%f4734,%f4733,%f4732,%f4731,%f4730,%f4729,%f4728,%f4727,%f4726,%f4725,%f4724,%f4723,%f4722,%f4721,%f4720,%f4719,%f4718,%f4717,%f4716,%f4715,%f4714,%f4713}, [%r614];\n"
    "tcgen05.wait::ld.sync.aligned;\n$L__BB2_141:\nsetp.ge.s32 %p177, %r199, %r223;\n@%p177 bra $L__BB2_143;\nmul.ftz.f32 %f4211, %f4678, %f4744;\nmul.ftz.f32 %f4212, %f4678, %f4743;\nmul.ftz.f32 %f4213, %f4678, %f4742;\n"
    "mul.ftz.f32 %f4214, %f4678, %f4741;\nmul.ftz.f32 %f4215, %f4678, %f4740;\nmul.ftz.f32 %f4216, %f4678, %f4739;\nmul.ftz.f32 %f4217, %f4678, %f4738;\nmul.ftz.f32 %f4218, %f4678, %f4737;\n"
    "add.ftz.f32 %f4203, %f4211, %f4213;\nadd.ftz.f32 %f4204, %f4212, %f4214;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4746, %f4745}; mov.b64 vb, {%f4203, %f4204};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4199, %f4200}, vd;\n"
    "}\nadd.ftz.f32 %f4209, %f4215, %f4217;\nadd.ftz.f32 %f4210, %f4216, %f4218;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4199, %f4200}; mov.b64 vb, {%f4209, %f4210};\nadd.rn.f32x2 vd, va, vb;\n"
    "mov.b64 {%f4205, %f4206}, vd;\n}\ncvt.rn.bf16x2.f32 %r615, %f4212, %f4211;\ncvt.rn.bf16x2.f32 %r616, %f4214, %f4213;\ncvt.rn.bf16x2.f32 %r617, %f4216, %f4215;\ncvt.rn.bf16x2.f32 %r618, %f4218, %f4217;\n"
    "st.global.v4.u32 [%rd23+64], {%r615, %r616, %r617, %r618};\nmul.ftz.f32 %f4231, %f4678, %f4736;\nmul.ftz.f32 %f4232, %f4678, %f4735;\nmul.ftz.f32 %f4233, %f4678, %f4734;\nmul.ftz.f32 %f4234, %f4678, %f4733;\n"
    "mul.ftz.f32 %f4235, %f4678, %f4732;\nmul.ftz.f32 %f4236, %f4678, %f4731;\nmul.ftz.f32 %f4237, %f4678, %f4730;\nmul.ftz.f32 %f4238, %f4678, %f4729;\nadd.ftz.f32 %f4223, %f4231, %f4233;\n"
    "add.ftz.f32 %f4224, %f4232, %f4234;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4205, %f4206}; mov.b64 vb, {%f4223, %f4224};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4219, %f4220}, vd;\n}\n"
    "add.ftz.f32 %f4229, %f4235, %f4237;\nadd.ftz.f32 %f4230, %f4236, %f4238;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4219, %f4220}; mov.b64 vb, {%f4229, %f4230};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4225, %f4226}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r619, %f4232, %f4231;\ncvt.rn.bf16x2.f32 %r620, %f4234, %f4233;\ncvt.rn.bf16x2.f32 %r621, %f4236, %f4235;\ncvt.rn.bf16x2.f32 %r622, %f4238, %f4237;\n"
    "st.global.v4.u32 [%rd23+80], {%r619, %r620, %r621, %r622};\nmul.ftz.f32 %f4251, %f4678, %f4728;\nmul.ftz.f32 %f4252, %f4678, %f4727;\nmul.ftz.f32 %f4253, %f4678, %f4726;\nmul.ftz.f32 %f4254, %f4678, %f4725;\n"
    "mul.ftz.f32 %f4255, %f4678, %f4724;\nmul.ftz.f32 %f4256, %f4678, %f4723;\nmul.ftz.f32 %f4257, %f4678, %f4722;\nmul.ftz.f32 %f4258, %f4678, %f4721;\nadd.ftz.f32 %f4243, %f4251, %f4253;\n"
    "add.ftz.f32 %f4244, %f4252, %f4254;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4225, %f4226}; mov.b64 vb, {%f4243, %f4244};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4239, %f4240}, vd;\n}\n"
    "add.ftz.f32 %f4249, %f4255, %f4257;\nadd.ftz.f32 %f4250, %f4256, %f4258;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4239, %f4240}; mov.b64 vb, {%f4249, %f4250};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4245, %f4246}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r623, %f4252, %f4251;\ncvt.rn.bf16x2.f32 %r624, %f4254, %f4253;\ncvt.rn.bf16x2.f32 %r625, %f4256, %f4255;\ncvt.rn.bf16x2.f32 %r626, %f4258, %f4257;\n"
    "st.global.v4.u32 [%rd23+96], {%r623, %r624, %r625, %r626};\nmul.ftz.f32 %f4271, %f4678, %f4720;\nmul.ftz.f32 %f4272, %f4678, %f4719;\nmul.ftz.f32 %f4273, %f4678, %f4718;\nmul.ftz.f32 %f4274, %f4678, %f4717;\n"
    "mul.ftz.f32 %f4275, %f4678, %f4716;\nmul.ftz.f32 %f4276, %f4678, %f4715;\nmul.ftz.f32 %f4277, %f4678, %f4714;\nmul.ftz.f32 %f4278, %f4678, %f4713;\nadd.ftz.f32 %f4263, %f4271, %f4273;\n"
    "add.ftz.f32 %f4264, %f4272, %f4274;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4245, %f4246}; mov.b64 vb, {%f4263, %f4264};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4259, %f4260}, vd;\n}\n"
    "add.ftz.f32 %f4269, %f4275, %f4277;\nadd.ftz.f32 %f4270, %f4276, %f4278;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4259, %f4260}; mov.b64 vb, {%f4269, %f4270};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4746, %f4745}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r627, %f4272, %f4271;\ncvt.rn.bf16x2.f32 %r628, %f4274, %f4273;\ncvt.rn.bf16x2.f32 %r629, %f4276, %f4275;\ncvt.rn.bf16x2.f32 %r630, %f4278, %f4277;\n"
    "st.global.v4.u32 [%rd23+112], {%r627, %r628, %r629, %r630};\n$L__BB2_143:\nsetp.lt.s32 %p178, %r197, 1;\nmov.f32 %f4747, 0f00000000;\nmov.f32 %f4748, %f4747;\nmov.f32 %f4749, %f4747;\nmov.f32 %f4750, %f4747;\n"
    "mov.f32 %f4751, %f4747;\nmov.f32 %f4752, %f4747;\nmov.f32 %f4753, %f4747;\nmov.f32 %f4754, %f4747;\nmov.f32 %f4755, %f4747;\nmov.f32 %f4756, %f4747;\nmov.f32 %f4757, %f4747;\nmov.f32 %f4758, %f4747;\n"
    "mov.f32 %f4759, %f4747;\nmov.f32 %f4760, %f4747;\nmov.f32 %f4761, %f4747;\nmov.f32 %f4762, %f4747;\nmov.f32 %f4763, %f4747;\nmov.f32 %f4764, %f4747;\nmov.f32 %f4765, %f4747;\nmov.f32 %f4766, %f4747;\n"
    "mov.f32 %f4767, %f4747;\nmov.f32 %f4768, %f4747;\nmov.f32 %f4769, %f4747;\nmov.f32 %f4770, %f4747;\nmov.f32 %f4771, %f4747;\nmov.f32 %f4772, %f4747;\nmov.f32 %f4773, %f4747;\nmov.f32 %f4774, %f4747;\n"
    "mov.f32 %f4775, %f4747;\nmov.f32 %f4776, %f4747;\nmov.f32 %f4777, %f4747;\nmov.f32 %f4778, %f4747;\n@%p178 bra $L__BB2_145;\nadd.s32 %r631, %r184, 64;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4778,%f4777,%f4776,%f4775,%f4774,%f4773,%f4772,%f4771,%f4770,%f4769,%f4768,%f4767,%f4766,%f4765,%f4764,%f4763,%f4762,%f4761,%f4760,%f4759,%f4758,%f4757,%f4756,%f4755,%f4754,%f4753,%f4752,%f4751,%f4750,%f4749,%f4748,%f4747}, [%r631];\n"
    "tcgen05.wait::ld.sync.aligned;\n$L__BB2_145:\nsetp.ge.s32 %p179, %r199, %r223;\n@%p179 bra $L__BB2_147;\nmul.ftz.f32 %f4324, %f4678, %f4778;\nmul.ftz.f32 %f4325, %f4678, %f4777;\nmul.ftz.f32 %f4326, %f4678, %f4776;\n"
    "mul.ftz.f32 %f4327, %f4678, %f4775;\nmul.ftz.f32 %f4328, %f4678, %f4774;\nmul.ftz.f32 %f4329, %f4678, %f4773;\nmul.ftz.f32 %f4330, %f4678, %f4772;\nmul.ftz.f32 %f4331, %f4678, %f4771;\n"
    "add.ftz.f32 %f4316, %f4324, %f4326;\nadd.ftz.f32 %f4317, %f4325, %f4327;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4746, %f4745}; mov.b64 vb, {%f4316, %f4317};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4312, %f4313}, vd;\n"
    "}\nadd.ftz.f32 %f4322, %f4328, %f4330;\nadd.ftz.f32 %f4323, %f4329, %f4331;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4312, %f4313}; mov.b64 vb, {%f4322, %f4323};\nadd.rn.f32x2 vd, va, vb;\n"
    "mov.b64 {%f4318, %f4319}, vd;\n}\ncvt.rn.bf16x2.f32 %r632, %f4325, %f4324;\ncvt.rn.bf16x2.f32 %r633, %f4327, %f4326;\ncvt.rn.bf16x2.f32 %r634, %f4329, %f4328;\ncvt.rn.bf16x2.f32 %r635, %f4331, %f4330;\n"
    "st.global.v4.u32 [%rd23+128], {%r632, %r633, %r634, %r635};\nmul.ftz.f32 %f4344, %f4678, %f4770;\nmul.ftz.f32 %f4345, %f4678, %f4769;\nmul.ftz.f32 %f4346, %f4678, %f4768;\nmul.ftz.f32 %f4347, %f4678, %f4767;\n"
    "mul.ftz.f32 %f4348, %f4678, %f4766;\nmul.ftz.f32 %f4349, %f4678, %f4765;\nmul.ftz.f32 %f4350, %f4678, %f4764;\nmul.ftz.f32 %f4351, %f4678, %f4763;\nadd.ftz.f32 %f4336, %f4344, %f4346;\n"
    "add.ftz.f32 %f4337, %f4345, %f4347;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4318, %f4319}; mov.b64 vb, {%f4336, %f4337};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4332, %f4333}, vd;\n}\n"
    "add.ftz.f32 %f4342, %f4348, %f4350;\nadd.ftz.f32 %f4343, %f4349, %f4351;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4332, %f4333}; mov.b64 vb, {%f4342, %f4343};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4338, %f4339}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r636, %f4345, %f4344;\ncvt.rn.bf16x2.f32 %r637, %f4347, %f4346;\ncvt.rn.bf16x2.f32 %r638, %f4349, %f4348;\ncvt.rn.bf16x2.f32 %r639, %f4351, %f4350;\n"
    "st.global.v4.u32 [%rd23+144], {%r636, %r637, %r638, %r639};\nmul.ftz.f32 %f4364, %f4678, %f4762;\nmul.ftz.f32 %f4365, %f4678, %f4761;\nmul.ftz.f32 %f4366, %f4678, %f4760;\nmul.ftz.f32 %f4367, %f4678, %f4759;\n"
    "mul.ftz.f32 %f4368, %f4678, %f4758;\nmul.ftz.f32 %f4369, %f4678, %f4757;\nmul.ftz.f32 %f4370, %f4678, %f4756;\nmul.ftz.f32 %f4371, %f4678, %f4755;\nadd.ftz.f32 %f4356, %f4364, %f4366;\n"
    "add.ftz.f32 %f4357, %f4365, %f4367;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4338, %f4339}; mov.b64 vb, {%f4356, %f4357};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4352, %f4353}, vd;\n}\n"
    "add.ftz.f32 %f4362, %f4368, %f4370;\nadd.ftz.f32 %f4363, %f4369, %f4371;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4352, %f4353}; mov.b64 vb, {%f4362, %f4363};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4358, %f4359}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r640, %f4365, %f4364;\ncvt.rn.bf16x2.f32 %r641, %f4367, %f4366;\ncvt.rn.bf16x2.f32 %r642, %f4369, %f4368;\ncvt.rn.bf16x2.f32 %r643, %f4371, %f4370;\n"
    "st.global.v4.u32 [%rd23+160], {%r640, %r641, %r642, %r643};\nmul.ftz.f32 %f4384, %f4678, %f4754;\nmul.ftz.f32 %f4385, %f4678, %f4753;\nmul.ftz.f32 %f4386, %f4678, %f4752;\nmul.ftz.f32 %f4387, %f4678, %f4751;\n"
    "mul.ftz.f32 %f4388, %f4678, %f4750;\nmul.ftz.f32 %f4389, %f4678, %f4749;\nmul.ftz.f32 %f4390, %f4678, %f4748;\nmul.ftz.f32 %f4391, %f4678, %f4747;\nadd.ftz.f32 %f4376, %f4384, %f4386;\n"
    "add.ftz.f32 %f4377, %f4385, %f4387;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4358, %f4359}; mov.b64 vb, {%f4376, %f4377};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4372, %f4373}, vd;\n}\n"
    "add.ftz.f32 %f4382, %f4388, %f4390;\nadd.ftz.f32 %f4383, %f4389, %f4391;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4372, %f4373}; mov.b64 vb, {%f4382, %f4383};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4746, %f4745}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r644, %f4385, %f4384;\ncvt.rn.bf16x2.f32 %r645, %f4387, %f4386;\ncvt.rn.bf16x2.f32 %r646, %f4389, %f4388;\ncvt.rn.bf16x2.f32 %r647, %f4391, %f4390;\n"
    "st.global.v4.u32 [%rd23+176], {%r644, %r645, %r646, %r647};\n$L__BB2_147:\nsetp.lt.s32 %p180, %r197, 1;\nmov.f32 %f4781, 0f00000000;\nmov.f32 %f4782, %f4781;\nmov.f32 %f4783, %f4781;\nmov.f32 %f4784, %f4781;\n"
    "mov.f32 %f4785, %f4781;\nmov.f32 %f4786, %f4781;\nmov.f32 %f4787, %f4781;\nmov.f32 %f4788, %f4781;\nmov.f32 %f4789, %f4781;\nmov.f32 %f4790, %f4781;\nmov.f32 %f4791, %f4781;\nmov.f32 %f4792, %f4781;\n"
    "mov.f32 %f4793, %f4781;\nmov.f32 %f4794, %f4781;\nmov.f32 %f4795, %f4781;\nmov.f32 %f4796, %f4781;\nmov.f32 %f4797, %f4781;\nmov.f32 %f4798, %f4781;\nmov.f32 %f4799, %f4781;\nmov.f32 %f4800, %f4781;\n"
    "mov.f32 %f4801, %f4781;\nmov.f32 %f4802, %f4781;\nmov.f32 %f4803, %f4781;\nmov.f32 %f4804, %f4781;\nmov.f32 %f4805, %f4781;\nmov.f32 %f4806, %f4781;\nmov.f32 %f4807, %f4781;\nmov.f32 %f4808, %f4781;\n"
    "mov.f32 %f4809, %f4781;\nmov.f32 %f4810, %f4781;\nmov.f32 %f4811, %f4781;\nmov.f32 %f4812, %f4781;\n@%p180 bra $L__BB2_149;\nadd.s32 %r648, %r184, 96;\n"
    "tcgen05.ld.sync.aligned.32x32b.x32.b32 {%f4812,%f4811,%f4810,%f4809,%f4808,%f4807,%f4806,%f4805,%f4804,%f4803,%f4802,%f4801,%f4800,%f4799,%f4798,%f4797,%f4796,%f4795,%f4794,%f4793,%f4792,%f4791,%f4790,%f4789,%f4788,%f4787,%f4786,%f4785,%f4784,%f4783,%f4782,%f4781}, [%r648];\n"
    "tcgen05.wait::ld.sync.aligned;\n$L__BB2_149:\nsetp.ge.s32 %p181, %r199, %r223;\n@%p181 bra $L__BB2_151;\nmul.ftz.f32 %f4437, %f4678, %f4812;\nmul.ftz.f32 %f4438, %f4678, %f4811;\nmul.ftz.f32 %f4439, %f4678, %f4810;\n"
    "mul.ftz.f32 %f4440, %f4678, %f4809;\nmul.ftz.f32 %f4441, %f4678, %f4808;\nmul.ftz.f32 %f4442, %f4678, %f4807;\nmul.ftz.f32 %f4443, %f4678, %f4806;\nmul.ftz.f32 %f4444, %f4678, %f4805;\n"
    "add.ftz.f32 %f4429, %f4437, %f4439;\nadd.ftz.f32 %f4430, %f4438, %f4440;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4746, %f4745}; mov.b64 vb, {%f4429, %f4430};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4425, %f4426}, vd;\n"
    "}\nadd.ftz.f32 %f4435, %f4441, %f4443;\nadd.ftz.f32 %f4436, %f4442, %f4444;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4425, %f4426}; mov.b64 vb, {%f4435, %f4436};\nadd.rn.f32x2 vd, va, vb;\n"
    "mov.b64 {%f4431, %f4432}, vd;\n}\ncvt.rn.bf16x2.f32 %r649, %f4438, %f4437;\ncvt.rn.bf16x2.f32 %r650, %f4440, %f4439;\ncvt.rn.bf16x2.f32 %r651, %f4442, %f4441;\ncvt.rn.bf16x2.f32 %r652, %f4444, %f4443;\n"
    "st.global.v4.u32 [%rd23+192], {%r649, %r650, %r651, %r652};\nmul.ftz.f32 %f4457, %f4678, %f4804;\nmul.ftz.f32 %f4458, %f4678, %f4803;\nmul.ftz.f32 %f4459, %f4678, %f4802;\nmul.ftz.f32 %f4460, %f4678, %f4801;\n"
    "mul.ftz.f32 %f4461, %f4678, %f4800;\nmul.ftz.f32 %f4462, %f4678, %f4799;\nmul.ftz.f32 %f4463, %f4678, %f4798;\nmul.ftz.f32 %f4464, %f4678, %f4797;\nadd.ftz.f32 %f4449, %f4457, %f4459;\n"
    "add.ftz.f32 %f4450, %f4458, %f4460;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4431, %f4432}; mov.b64 vb, {%f4449, %f4450};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4445, %f4446}, vd;\n}\n"
    "add.ftz.f32 %f4455, %f4461, %f4463;\nadd.ftz.f32 %f4456, %f4462, %f4464;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4445, %f4446}; mov.b64 vb, {%f4455, %f4456};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4451, %f4452}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r653, %f4458, %f4457;\ncvt.rn.bf16x2.f32 %r654, %f4460, %f4459;\ncvt.rn.bf16x2.f32 %r655, %f4462, %f4461;\ncvt.rn.bf16x2.f32 %r656, %f4464, %f4463;\n"
    "st.global.v4.u32 [%rd23+208], {%r653, %r654, %r655, %r656};\nmul.ftz.f32 %f4477, %f4678, %f4796;\nmul.ftz.f32 %f4478, %f4678, %f4795;\nmul.ftz.f32 %f4479, %f4678, %f4794;\nmul.ftz.f32 %f4480, %f4678, %f4793;\n"
    "mul.ftz.f32 %f4481, %f4678, %f4792;\nmul.ftz.f32 %f4482, %f4678, %f4791;\nmul.ftz.f32 %f4483, %f4678, %f4790;\nmul.ftz.f32 %f4484, %f4678, %f4789;\nadd.ftz.f32 %f4469, %f4477, %f4479;\n"
    "add.ftz.f32 %f4470, %f4478, %f4480;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4451, %f4452}; mov.b64 vb, {%f4469, %f4470};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4465, %f4466}, vd;\n}\n"
    "add.ftz.f32 %f4475, %f4481, %f4483;\nadd.ftz.f32 %f4476, %f4482, %f4484;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4465, %f4466}; mov.b64 vb, {%f4475, %f4476};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4471, %f4472}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r657, %f4478, %f4477;\ncvt.rn.bf16x2.f32 %r658, %f4480, %f4479;\ncvt.rn.bf16x2.f32 %r659, %f4482, %f4481;\ncvt.rn.bf16x2.f32 %r660, %f4484, %f4483;\n"
    "st.global.v4.u32 [%rd23+224], {%r657, %r658, %r659, %r660};\nmul.ftz.f32 %f4497, %f4678, %f4788;\nmul.ftz.f32 %f4498, %f4678, %f4787;\nmul.ftz.f32 %f4499, %f4678, %f4786;\nmul.ftz.f32 %f4500, %f4678, %f4785;\n"
    "mul.ftz.f32 %f4501, %f4678, %f4784;\nmul.ftz.f32 %f4502, %f4678, %f4783;\nmul.ftz.f32 %f4503, %f4678, %f4782;\nmul.ftz.f32 %f4504, %f4678, %f4781;\nadd.ftz.f32 %f4489, %f4497, %f4499;\n"
    "add.ftz.f32 %f4490, %f4498, %f4500;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4471, %f4472}; mov.b64 vb, {%f4489, %f4490};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4485, %f4486}, vd;\n}\n"
    "add.ftz.f32 %f4495, %f4501, %f4503;\nadd.ftz.f32 %f4496, %f4502, %f4504;\n{\n.reg .b64 va, vb, vd;\nmov.b64 va, {%f4485, %f4486}; mov.b64 vb, {%f4495, %f4496};\nadd.rn.f32x2 vd, va, vb;\nmov.b64 {%f4746, %f4745}, vd;\n"
    "}\ncvt.rn.bf16x2.f32 %r661, %f4498, %f4497;\ncvt.rn.bf16x2.f32 %r662, %f4500, %f4499;\ncvt.rn.bf16x2.f32 %r663, %f4502, %f4501;\ncvt.rn.bf16x2.f32 %r664, %f4504, %f4503;\n"
    "st.global.v4.u32 [%rd23+240], {%r661, %r662, %r663, %r664};\n$L__BB2_151:\nsetp.ge.s32 %p182, %r199, %r223;\n@%p182 bra $L__BB2_167;\nadd.ftz.f32 %f4505, %f4745, %f4746;\n{\n.reg .pred p;\ntestp.finite.f32 p, %f4505;\n"
    "selp.s32 %r665, 1, 0, p;\n}\nsetp.ne.s32 %p184, %r665, 0;\nmov.pred %p292, 0;\n@%p184 bra $L__BB2_155;\n{\n.reg .pred p;\ntestp.finite.f32 p, %f4674;\nselp.s32 %r666, 1, 0, p;\n}\nsetp.eq.s32 %p186, %r666, 0;\n"
    "@%p186 bra $L__BB2_155;\n{\n.reg .pred p;\ntestp.finite.f32 p, %f4677;\nselp.s32 %r667, 1, 0, p;\n}\nsetp.ne.s32 %p292, %r667, 0;\n$L__BB2_155:\nsetp.leu.ftz.f32 %p187, %f4677, 0f00000000;\nnot.pred %p188, %p292;\n"
    "or.pred %p189, %p188, %p187;\n@%p189 bra $L__BB2_163;\ndiv.s32 %r669, %r208, %r221;\nsetp.eq.s32 %p190, %r225, 0;\nadd.s32 %r670, %r199, 1;\nmin.s32 %r671, %r670, %r224;\nselp.b32 %r210, %r224, %r671, %p190;\n"
    "mul.wide.s32 %rd42, %r669, %r222;\nmul.lo.s32 %r672, %r669, %r221;\nsub.s32 %r673, %r208, %r672;\ndiv.s32 %r674, %r673, %r209;\ncvt.s64.s32 %rd43, %r674;\nadd.s64 %rd44, %rd42, %rd43;\nmul.lo.s64 %rd46, %rd45, %rd44;\n"
    "shl.b64 %rd24, %rd46, 7;\nmov.b32 %r1157, 0;\n$L__BB2_157:\n.pragma \"nounroll\";\nsetp.lt.s32 %p191, %r210, 1;\nmov.f32 %f4818, 0f00000000;\nmov.f32 %f4819, %f4818;\n@%p191 bra $L__BB2_162;\ncvt.u64.u32 %rd25, %r1157;\n"
    "mov.f32 %f4819, 0f00000000;\nmov.b32 %r1158, 0;\nmov.f32 %f4818, %f4819;\n$L__BB2_159:\n.pragma \"nounroll\";\nmul.wide.u32 %rd47, %r1158, 128;\nadd.s64 %rd26, %rd47, %rd24;\nmov.f32 %f4817, 0f00000000;\n"
    "mov.b32 %r1159, 0;\n$L__BB2_160:\n.pragma \"nounroll\";\nld.param.u64 %rd126, [fa4_fwd_cg2_fp8_bhsd_d128_param_4];\ncvt.u64.u32 %rd48, %r1159;\nadd.s64 %rd49, %rd22, %rd48;\nadd.s64 %rd50, %rd20, %rd49;\n"
    "ld.global.nc.u8 %rs5, [%rd50];\ncvt.u16.u8 %rs1, %rs5;\ncvt.rn.f16x2.e4m3x2 %r677, %rs1;\ncvt.u16.u32 %rs2, %r677;\ncvt.f32.f16 %f4511, %rs2;\nadd.s64 %rd51, %rd26, %rd48;\ncvta.to.global.u64 %rd52, %rd126;\n"
    "add.s64 %rd53, %rd52, %rd51;\nld.global.nc.u8 %rs6, [%rd53];\ncvt.u16.u8 %rs3, %rs6;\ncvt.rn.f16x2.e4m3x2 %r678, %rs3;\ncvt.u16.u32 %rs4, %r678;\ncvt.f32.f16 %f4512, %rs4;\nfma.rn.f32 %f4817, %f4511, %f4512, %f4817;\n"
    "add.s32 %r1159, %r1159, 1;\nsetp.ne.s32 %p192, %r1159, 128;\n@%p192 bra $L__BB2_160;\nld.param.u64 %rd127, [fa4_fwd_cg2_fp8_bhsd_d128_param_5];\nsub.ftz.f32 %f4518, %f4817, %f4674;\nmov.f32 %f4520, 0f40E00000;\n"
    "fma.rn.f32 %f4517, %f4518, %f1, %f4520;\nex2.approx.ftz.f32 %f4521, %f4517;\nadd.s64 %rd54, %rd26, %rd25;\ncvta.to.global.u64 %rd55, %rd127;\nadd.s64 %rd56, %rd55, %rd54;\nld.global.nc.u8 %rs11, [%rd56];\n"
    "cvt.u16.u8 %rs7, %rs11;\ncvt.rn.f16x2.e4m3x2 %r679, %rs7;\ncvt.u16.u32 %rs8, %r679;\ncvt.f32.f16 %f4523, %rs8;\n{\n.reg .pred nz;\n.reg .f32 prod;\nsetp.neu.f32 nz, %f4521, 0f00000000;\nmul.f32 prod, %f4521, %f4523;\n"
    "selp.f32 %f4524, prod, 0f00000000, nz;\n}\nadd.ftz.f32 %f4818, %f4818, %f4524;\nld.global.nc.u8 %rs12, [%rd56+1];\ncvt.u16.u8 %rs9, %rs12;\ncvt.rn.f16x2.e4m3x2 %r680, %rs9;\ncvt.u16.u32 %rs10, %r680;\n"
    "cvt.f32.f16 %f4527, %rs10;\n{\n.reg .pred nz;\n.reg .f32 prod;\nsetp.neu.f32 nz, %f4521, 0f00000000;\nmul.f32 prod, %f4521, %f4527;\nselp.f32 %f4528, prod, 0f00000000, nz;\n}\nadd.ftz.f32 %f4819, %f4819, %f4528;\n"
    "add.s32 %r1158, %r1158, 1;\nsetp.ne.s32 %p193, %r1158, %r210;\n@%p193 bra $L__BB2_159;\n$L__BB2_162:\nmul.ftz.f32 %f4531, %f4678, %f4818;\nmul.ftz.f32 %f4532, %f4678, %f4819;\ncvt.rn.bf16x2.f32 %r681, %f4532, %f4531;\n"
    "shr.u32 %r682, %r1157, 1;\nmul.wide.u32 %rd57, %r682, 4;\nadd.s64 %rd58, %rd23, %rd57;\nst.global.u32 [%rd58], %r681;\nadd.s32 %r216, %r1157, 2;\nsetp.lt.u32 %p194, %r1157, 126;\nmov.u32 %r1157, %r216;\n"
    "@%p194 bra $L__BB2_157;\n$L__BB2_163:\nsetp.eq.s64 %p195, %rd31, 0;\n@%p195 bra $L__BB2_167;\nsetp.eq.ftz.f32 %p196, %f4677, 0f00000000;\nmov.f32 %f4820, %f2;\n@%p196 bra $L__BB2_166;\n"
    "lg2.approx.ftz.f32 %f4533, %f4677;\nmul.ftz.f32 %f4535, %f692, %f4674;\nsetp.eq.ftz.f32 %p197, %f4674, %f2;\nselp.f32 %f4536, %f2, %f4535, %p197;\nfma.rn.ftz.f32 %f4537, %f4533, 0f3F317218, %f4536;\n"
    "add.ftz.f32 %f4820, %f4537, 0fC09B43D5;\n$L__BB2_166:\ncvta.to.global.u64 %rd59, %rd31;\nshl.b64 %rd60, %rd21, 2;\nadd.s64 %rd61, %rd59, %rd60;\nst.global.f32 [%rd61], %f4820;\n$L__BB2_167:\n"
    "setp.lt.s32 %p198, %r197, 1;\n@%p198 bra $L__BB2_169;\ntcgen05.fence::before_thread_sync;\nadd.s32 %r684, %r186, 48;\nmapa.shared::cluster.u32 %r683, %r684, 0;\nmbarrier.arrive.shared::cluster.b64 _, [%r683];\n"
    "$L__BB2_169:\nadd.s32 %r1150, %r1150, 1;\nld.shared.u32 %r686, [%r22+164364];\nsetp.lt.s32 %p199, %r1150, %r686;\n@%p199 bra $L__BB2_112;\n$L__BB2_170:\ntcgen05.fence::before_thread_sync;\n"
    "barrier.cluster.arrive.aligned;\nbarrier.cluster.wait.aligned;\n$L__BB2_171:\nret;\n}\n";

static inline bool rt_fa4_cg2_enabled(int sq, int64_t nwork_clusters) {
    const char *env = getenv("ALIEN_ML_FA4_CG2");
    if (env && strcmp(env, "0") == 0) return false;
    if (sq < 256 || nwork_clusters <= 0) return false;
    if (env && strcmp(env, "1") == 0) return true;
    return sq >= 512 && nwork_clusters >= 8;
}

static inline bool rt_fa4_cg2_encode_half_tmap(
    RtFa4TensorMapEncodeTiledFn fn_enc, RtFa4TensorMap *out, CUdeviceptr ptr,
    int b, int h, int seq, int bshd, uint32_t box_s, int l2_promo
) {
    if (!fn_enc || !out || !ptr || b <= 0 || h <= 0 || seq <= 0 || box_s == 0u) return false;
    if (((uint64_t)ptr & 15ULL) != 0ULL) return false;
    if (!bshd) {
        uint64_t bh = (uint64_t)b * (uint64_t)h;
        if (bh > (uint64_t)INT32_MAX) return false;
        uint64_t s_stride = (uint64_t)seq * 256ULL;
        if (s_stride >= (1ULL << 40)) return false;
        uint64_t gdim[3] = { 128ULL, (uint64_t)seq, bh };
        uint64_t gstr[2] = { 256ULL, s_stride };
        uint32_t box[3]  = { 64u, box_s, 1u };
        uint32_t estr[3] = { 1u, 1u, 1u };
        return fn_enc(out, RT_FA4_TMAP_DT_BFLOAT16, 3u, (void *)(uintptr_t)ptr,
                      gdim, gstr, box, estr, RT_FA4_TMAP_INTERLEAVE_NONE,
                      RT_FA4_TMAP_SWIZZLE_128B, l2_promo,
                      RT_FA4_TMAP_OOB_NONE) == CUDA_SUCCESS;
    } else {
        uint64_t h_stride = (uint64_t)h * 256ULL;
        uint64_t b_stride = 0;
        if (__builtin_mul_overflow((uint64_t)seq, h_stride, &b_stride) || b_stride >= (1ULL << 40))
            return false;
        uint64_t gdim[4] = { 128ULL, (uint64_t)h, (uint64_t)seq, (uint64_t)b };
        uint64_t gstr[3] = { 256ULL, h_stride, b_stride };
        uint32_t box[4]  = { 64u, 1u, box_s, 1u };
        uint32_t estr[4] = { 1u, 1u, 1u, 1u };
        return fn_enc(out, RT_FA4_TMAP_DT_BFLOAT16, 4u, (void *)(uintptr_t)ptr,
                      gdim, gstr, box, estr, RT_FA4_TMAP_INTERLEAVE_NONE,
                      RT_FA4_TMAP_SWIZZLE_128B, l2_promo,
                      RT_FA4_TMAP_OOB_NONE) == CUDA_SUCCESS;
    }
}


static inline bool rt_fa4_cg2_encode_fp8_tmap(
    RtFa4TensorMapEncodeTiledFn fn_enc, RtFa4TensorMap *out, CUdeviceptr ptr,
    int b, int h, int seq, uint32_t box_d, uint32_t box_s, int swizzle, int l2_promo
) {
    if (!fn_enc || !out || !ptr || b <= 0 || h <= 0 || seq <= 0 || box_d == 0u || box_s == 0u) return false;
    if (((uint64_t)ptr & 15ULL) != 0ULL) return false;
    uint64_t bh = (uint64_t)b * (uint64_t)h;
    if (bh > (uint64_t)INT32_MAX) return false;
    uint64_t s_stride = (uint64_t)seq * 128ULL;
    if (s_stride >= (1ULL << 40)) return false;
    uint64_t gdim[3] = { 128ULL, (uint64_t)seq, bh };
    uint64_t gstr[2] = { 128ULL, s_stride };
    uint32_t box[3]  = { box_d, box_s, 1u };
    uint32_t estr[3] = { 1u, 1u, 1u };
    return fn_enc(out, RT_FA4_TMAP_DT_UINT8, 3u, (void *)(uintptr_t)ptr,
                  gdim, gstr, box, estr, RT_FA4_TMAP_INTERLEAVE_NONE,
                  swizzle, l2_promo, RT_FA4_TMAP_OOB_NONE) == CUDA_SUCCESS;
}

#endif /* ALIEN_ML_RT_CUDA_FLASH_FA4_CG2_SM100_H */
