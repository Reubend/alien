#ifndef ALIEN_ML_RT_CUDA_AWQ_GPTQ_H
#define ALIEN_ML_RT_CUDA_AWQ_GPTQ_H

/* -------------------------------------------------------------------------
 * Native Industry-Standard AWQ & GPTQ W4A16 Engine (Wave 5 Stream 11):
 *   - Direct on-GPU AWQ GEMM (qweight [K, N/8], qzeros [K/g, N/8], scales [K/g, N],
 *     4-bit interleave [0,2,4,6,1,3,5,7]) and GPTQ (qweight [K/8, N], qzeros [K/g, N/8]
 *     with configurable +1 bias, scales [K/g, N], optional g_idx permutation) repacking
 *     into coalesced W4T L3 tensor-core layout + coalesced [G, N] f32 scales & u8 zeros
 *     with zero CPU dequantization.
 *   - High-bandwidth fused Asymmetric W4A16 Tensor-Core GEMV (M=1, mma.sync.m16n8k16,
 *     precomputed x_gsum, 0 SMEM/bar.sync in K-loop, 2-deep prefetch) and Batched
 *     Tensor-Core GEMM (M=2..64 + M>64 grid.z tiling, st-outer/mt-inner 1x W4 decode +
 *     2x ldmatrix reuse across N_CTA=128 rows/CTA, deterministic split-K) via exact
 *     algebraic decomposition:
 *       (q - z) * s = (q - 8) * s + (8 - z) * s
 *     keeping 0 spills on sm_80 & sm_90 and exact FP32 accumulation precision.
 *   - Fused Qwen3 QK-Norm + RoPE + OCP FP8-E4M3FN Paged KV-Write for 2x-context decode.
 *   - Cross-tensor pipelined double-buffered safetensors AWQ/GPTQ loader.
 *
 * RPC verbs (rt_cuda_awq_try_dispatch):
 *   AWQ_PREPARE
 *   AWQ_PLAN M N K -> "splits ws_elems sem_elems xgsum_elems"
 *   AWQ_REPACK_AWQ qweight qzeros scales packed scales_out zeros_out N K group_size row_off
 *   AWQ_REPACK_GPTQ qweight qzeros scales g_idx|0 packed scales_out zeros_out perm_out|0 N K group_size zero_bias row_off
 *   AWQ_LOAD_SAFETENSORS_AWQ fid packed scales_out zeros_out group_size prefix1 [prefix2 ...]
 *   AWQ_LOAD_SAFETENSORS_GPTQ fid packed scales_out zeros_out perm_out|0 group_size zero_bias prefix1 [prefix2 ...]
 *   AWQ_W4_GEMM x packed scales zeros perm|0 residual|0 out ws|0 sem|0 xgsum M N K splits
 *   AWQ_W4_DEQUANT packed scales zeros perm|0 out N K
 *   AWQ_QKNORM_ROPE_KV_WRITE_FP8 qkv qnw knw cos sin slots q_out kc vc ks vs B Hq Hkv D bs eps
 *   AWQ_TRIM_SCRATCH
 *
 * RT_AWQ_PTX is generated from the CUDA C reference source kept in the `#if 0` block below
 * (nvcc 12.8 -std=c++17 -arch=sm_80 -ptx -O3, ".version" pinned to 7.0; ptxas -arch=sm_80/sm_90 -v:
 * 0 bytes stack frame, 0 spill stores, 0 spill loads for every entry).
 * ------------------------------------------------------------------------- */

#include "rt_common.h"

#if 0
---- awq_gptq_kernels.cu (CUDA C reference source of RT_AWQ_PTX) ----
// Alien-ML Native AWQ & GPTQ Asymmetric W4A16 Kernels (CUDA C reference source for RT_AWQ_PTX).
// Device-only build: nvcc -std=c++17 -arch=sm_80 -ptx -O3 awq_gptq_kernels.cu, ".version" pinned to 7.0.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int i32;
struct __align__(16) u32x4 { u32 x, y, z, w; };
struct __align__(8) u32x2 { u32 x, y; };

static __device__ __forceinline__ u32 awq_tid_x() { u32 r; asm("mov.u32 %0, %%tid.x;" : "=r"(r)); return r; }
static __device__ __forceinline__ u32 awq_ctaid_x() { u32 r; asm("mov.u32 %0, %%ctaid.x;" : "=r"(r)); return r; }
static __device__ __forceinline__ u32 awq_ctaid_y() { u32 r; asm("mov.u32 %0, %%ctaid.y;" : "=r"(r)); return r; }
static __device__ __forceinline__ u32 awq_ctaid_z() { u32 r; asm("mov.u32 %0, %%ctaid.z;" : "=r"(r)); return r; }
static __device__ __forceinline__ u32 awq_nctaid_x() { u32 r; asm("mov.u32 %0, %%nctaid.x;" : "=r"(r)); return r; }
static __device__ __forceinline__ void awq_bar_sync() { asm volatile("bar.sync 0;" ::: "memory"); }
static __device__ __forceinline__ void awq_sync_warp() { asm volatile("bar.warp.sync -1;" ::: "memory"); }
static __device__ __forceinline__ void awq_fence_gpu() { asm volatile("fence.acq_rel.gpu;" ::: "memory"); }
static __device__ __forceinline__ float awq_bits_f(u32 x) { float r; asm("mov.b32 %0, %1;" : "=f"(r) : "r"(x)); return r; }
static __device__ __forceinline__ u32 awq_f_bits(float x) { u32 r; asm("mov.b32 %0, %1;" : "=r"(r) : "f"(x)); return r; }
static __device__ __forceinline__ float awq_h2f(u16 h) { float r; asm("cvt.f32.f16 %0, %1;" : "=f"(r) : "h"(h)); return r; }
static __device__ __forceinline__ u16 awq_f2h(float x) { u16 r; asm("cvt.rn.f16.f32 %0, %1;" : "=h"(r) : "f"(x)); return r; }
static __device__ __forceinline__ u16 awq_f2bf(float x) { u16 r; asm("cvt.rn.bf16.f32 %0, %1;" : "=h"(r) : "f"(x)); return r; }
static __device__ __forceinline__ float awq_bf2f(u16 h) { return awq_bits_f(((u32)h) << 16); }
static __device__ __forceinline__ u32 awq_pack_bf2(float lo, float hi) {
    u32 r;
    asm("cvt.rn.bf16x2.f32 %0, %1, %2;" : "=r"(r) : "f"(hi), "f"(lo));
    return r;
}
static __device__ __forceinline__ float awq_fma(float a, float b, float c) {
    float r;
    asm("fma.rn.f32 %0, %1, %2, %3;" : "=f"(r) : "f"(a), "f"(b), "f"(c));
    return r;
}
static __device__ __forceinline__ float awq_rsqrt(float x) {
    float r;
    asm("rsqrt.approx.f32 %0, %1;" : "=f"(r) : "f"(x));
    return r;
}
static __device__ __forceinline__ float awq_div_rn(float a, float b) {
    float r;
    asm("div.rn.f32 %0, %1, %2;" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static __device__ __forceinline__ float awq_fabs(float x) {
    float r;
    asm("abs.f32 %0, %1;" : "=f"(r) : "f"(x));
    return r;
}
static __device__ __forceinline__ float awq_fmax_nan(float a, float b) {
    float r;
    asm("max.NaN.f32 %0, %1, %2;" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static __device__ __forceinline__ u32 awq_shfl_xor_u32(u32 v, int m) {
    u32 r;
    asm volatile("shfl.sync.bfly.b32 %0, %1, %2, 31, -1;" : "=r"(r) : "r"(v), "r"(m));
    return r;
}
static __device__ __forceinline__ float awq_shfl_xor_f32(float v, int m) {
    return awq_bits_f(awq_shfl_xor_u32(awq_f_bits(v), m));
}
static __device__ __forceinline__ float awq_warp_sum(float x) {
    x += awq_shfl_xor_f32(x, 16);
    x += awq_shfl_xor_f32(x, 8);
    x += awq_shfl_xor_f32(x, 4);
    x += awq_shfl_xor_f32(x, 2);
    x += awq_shfl_xor_f32(x, 1);
    return x;
}
static __device__ __forceinline__ float awq_warp_max_nan(float x) {
    x = awq_fmax_nan(x, awq_shfl_xor_f32(x, 16));
    x = awq_fmax_nan(x, awq_shfl_xor_f32(x, 8));
    x = awq_fmax_nan(x, awq_shfl_xor_f32(x, 4));
    x = awq_fmax_nan(x, awq_shfl_xor_f32(x, 2));
    x = awq_fmax_nan(x, awq_shfl_xor_f32(x, 1));
    return x;
}
static __device__ __forceinline__ u32 awq_smem_addr(const void *p) {
    u32 r;
    asm("{ .reg .u64 t; cvta.to.shared.u64 t, %1; cvt.u32.u64 %0, t; }" : "=r"(r) : "l"(p));
    return r;
}
static __device__ __forceinline__ u32x4 awq_ld_stream(const u32x4 *p) {
    u32x4 v;
    asm volatile("ld.global.cs.v4.u32 {%0, %1, %2, %3}, [%4];"
                 : "=r"(v.x), "=r"(v.y), "=r"(v.z), "=r"(v.w) : "l"(p));
    return v;
}
static __device__ __forceinline__ void awq_st_stream(u32x4 *p, u32x4 v) {
    asm volatile("st.global.cs.v4.u32 [%0], {%1, %2, %3, %4};"
                 :: "l"(p), "r"(v.x), "r"(v.y), "r"(v.z), "r"(v.w) : "memory");
}
static __device__ __forceinline__ float awq_ld_cg_f(const float *p) {
    float v;
    asm volatile("ld.global.cg.f32 %0, [%1];" : "=f"(v) : "l"(p));
    return v;
}
static __device__ __forceinline__ u32 awq_atom_add(u32 *p, u32 v) {
    u32 o;
    asm volatile("atom.global.add.u32 %0, [%1], %2;" : "=r"(o) : "l"(p), "r"(v) : "memory");
    return o;
}
static __device__ __forceinline__ void awq_cp_async16(u32 dst, const void *src) {
    asm volatile("cp.async.ca.shared.global [%0], [%1], 16;" :: "r"(dst), "l"(src) : "memory");
}
static __device__ __forceinline__ void awq_cp_commit() { asm volatile("cp.async.commit_group;" ::: "memory"); }
static __device__ __forceinline__ void awq_cp_wait1() { asm volatile("cp.async.wait_group 1;" ::: "memory"); }
static __device__ __forceinline__ void awq_cp_wait0() { asm volatile("cp.async.wait_group 0;" ::: "memory"); }

static __device__ __forceinline__ float awq_ld_f(const void *p, u64 idx, u32 dt) {
    if (dt == 0u) return ((const float *)p)[idx];
    u16 h = ((const u16 *)p)[idx];
    return dt == 1u ? awq_bf2f(h) : awq_h2f(h);
}

static __device__ __forceinline__ void awq_w4t_decode(u32 word, u32 &b0, u32 &b1) {
    u32 t0, t1, s = word >> 4;
    asm("lop3.b32 %0, %1, 0x000f000f, 0x43004300, 0xea;" : "=r"(t0) : "r"(word));
    asm("lop3.b32 %0, %1, 0x000f000f, 0x43004300, 0xea;" : "=r"(t1) : "r"(s));
    asm("fma.rn.bf16x2 %0, %1, %2, %3;" : "=r"(b0) : "r"(t0), "r"(0x3f803f80u), "r"(0xc308c308u));
    asm("fma.rn.bf16x2 %0, %1, %2, %3;" : "=r"(b1) : "r"(t1), "r"(0x3f803f80u), "r"(0xc308c308u));
}

static __device__ __forceinline__ void awq_mma_bf16(float *d, u32 a0, u32 a1, u32 a2, u32 a3, u32 b0, u32 b1) {
    asm volatile("mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%0, %1, %2, %3}, {%4, %5, %6, %7}, {%8, %9}, "
                 "{%0, %1, %2, %3};"
                 : "+f"(d[0]), "+f"(d[1]), "+f"(d[2]), "+f"(d[3])
                 : "r"(a0), "r"(a1), "r"(a2), "r"(a3), "r"(b0), "r"(b1));
}

static __device__ __forceinline__ void awq_ldsm_x4(u32 addr, u32 &r0, u32 &r1, u32 &r2, u32 &r3) {
    asm volatile("ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%0, %1, %2, %3}, [%4];"
                 : "=r"(r0), "=r"(r1), "=r"(r2), "=r"(r3) : "r"(addr));
}

// -------------------------------------------------------------------------
// 1. Direct On-GPU AWQ GEMM qweight [K, N/8] -> W4T L3 packed [N/8, G, 32, 4]
// -------------------------------------------------------------------------
extern "C" __global__ void __launch_bounds__(256)
awq_repack_qweight(const u32 *__restrict__ qw, u32x4 *__restrict__ packed,
                   u32 N, u32 K, u32 row_off) {
    __shared__ u32 sm[128][8];
    const u32 tid = awq_tid_x(), warp = tid >> 5, lane = tid & 31u;
    const u32 G = K >> 7;
    const u32 ntiles = N >> 3;
    const u32 tile_off = row_off >> 3;
    const u32 tile_base = awq_ctaid_x() * 8u;
    const u32 g = awq_ctaid_y();
    const u32 tloc = tid & 7u, rbase = tid >> 3;
    const u32 tile_ld = tile_base + tloc;
    if (tile_ld < ntiles) {
#pragma unroll
        for (u32 step = 0u; step < 4u; ++step) {
            u32 kr = rbase + step * 32u;
            sm[kr][tloc] = qw[((u64)g * 128u + kr) * (u64)ntiles + (u64)tile_ld];
        }
    }
    awq_bar_sync();
    const u32 tile = tile_base + warp;
    if (tile >= ntiles) return;
    const u32 rloc = lane >> 2, c = lane & 3u;
    const u32 sh = ((rloc & 1u) << 4) | ((rloc >> 1) << 2);
    u32 w4[4];
#pragma unroll
    for (u32 j = 0u; j < 4u; ++j) {
        u32 word = 0u;
#pragma unroll
        for (u32 p = 0u; p < 4u; ++p) {
            u32 k0 = 32u * j + 8u * p + 2u * c;
            u32 q0 = (sm[k0][warp] >> sh) & 15u;
            u32 q1 = (sm[k0 + 1u][warp] >> sh) & 15u;
            word |= (q0 << (4u * p)) | (q1 << (16u + 4u * p));
        }
        w4[j] = word;
    }
    u32x4 outv = {w4[0], w4[1], w4[2], w4[3]};
    awq_st_stream(packed + ((u64)(tile_off + tile) * (u64)G + (u64)g) * 32u + (u64)lane, outv);
}

// -------------------------------------------------------------------------
// 2. AWQ scales [G, N] + qzeros [G, N/8] -> coalesced [G, N_tot] f32 scales & u8 zeros
// -------------------------------------------------------------------------
extern "C" __global__ void __launch_bounds__(256)
awq_repack_scales_zeros(const u32 *__restrict__ qz, const void *__restrict__ sc, u32 sdt,
                        float *__restrict__ sc_out, u8 *__restrict__ z_out,
                        u32 N, u32 G, u32 N_tot, u32 row_off) {
    const u64 idx = (u64)awq_ctaid_x() * 256u + (u64)awq_tid_x();
    const u64 total = (u64)N * (u64)G;
    if (idx >= total) return;
    const u32 g = (u32)(idx / (u64)N);
    const u32 n = (u32)(idx - (u64)g * (u64)N);
    const u32 rloc = n & 7u;
    const u32 sh = ((rloc & 1u) << 4) | ((rloc >> 1) << 2);
    const u32 z = (qz[(u64)g * (u64)(N >> 3) + (u64)(n >> 3)] >> sh) & 15u;
    const float s = awq_ld_f(sc, idx, sdt);
    const u64 dst = (u64)g * (u64)N_tot + (u64)(row_off + n);
    sc_out[dst] = s;
    z_out[dst] = (u8)z;
}

// -------------------------------------------------------------------------
// 3. Direct On-GPU GPTQ qweight [K/8, N] (+ optional perm [K]) -> W4T L3 packed [N/8, G, 32, 4]
// -------------------------------------------------------------------------
extern "C" __global__ void __launch_bounds__(256)
gptq_repack_qweight(const u32 *__restrict__ qw, const i32 *__restrict__ perm,
                    u32x4 *__restrict__ packed, u32 N, u32 K, u32 row_off) {
    const u32 tid = awq_tid_x(), warp = tid >> 5, lane = tid & 31u;
    const u32 G = K >> 7;
    const u32 ntiles = N >> 3;
    const u32 tile_off = row_off >> 3;
    const u64 tg = (u64)awq_ctaid_x() * 8u + (u64)warp;
    if (tg >= (u64)ntiles * (u64)G) return;
    const u32 tile = (u32)(tg / (u64)G);
    const u32 g = (u32)(tg - (u64)tile * (u64)G);
    const u32 rloc = lane >> 2, c = lane & 3u;
    const u32 n = tile * 8u + rloc;
    u32 w4[4];
    if (!perm) {
#pragma unroll
        for (u32 j = 0u; j < 4u; ++j) {
            u32 word = 0u;
#pragma unroll
            for (u32 p = 0u; p < 4u; ++p) {
                u32 kw = g * 16u + j * 4u + p;
                u32 qval = qw[(u64)kw * (u64)N + (u64)n];
                u32 pair = (qval >> (8u * c)) & 0xffu;
                word |= ((pair & 15u) << (4u * p)) | ((pair >> 4) << (16u + 4u * p));
            }
            w4[j] = word;
        }
    } else {
#pragma unroll
        for (u32 j = 0u; j < 4u; ++j) {
            u32 word = 0u;
#pragma unroll
            for (u32 p = 0u; p < 4u; ++p) {
                u32 kt = g * 128u + 32u * j + 8u * p + 2u * c;
                u32 k0 = (u32)perm[kt];
                u32 k1 = (u32)perm[kt + 1u];
                u32 q0 = (k0 < K) ? ((qw[(u64)(k0 >> 3) * (u64)N + (u64)n] >> ((k0 & 7u) * 4u)) & 15u) : 0u;
                u32 q1 = (k1 < K) ? ((qw[(u64)(k1 >> 3) * (u64)N + (u64)n] >> ((k1 & 7u) * 4u)) & 15u) : 0u;
                word |= (q0 << (4u * p)) | (q1 << (16u + 4u * p));
            }
            w4[j] = word;
        }
    }
    u32x4 outv = {w4[0], w4[1], w4[2], w4[3]};
    awq_st_stream(packed + ((u64)(tile_off + tile) * (u64)G + (u64)g) * 32u + (u64)lane, outv);
}

// -------------------------------------------------------------------------
// 4. GPTQ scales [G, N] + qzeros [G, N/8] (+ zero_bias) -> coalesced [G, N_tot] f32 & u8
// -------------------------------------------------------------------------
extern "C" __global__ void __launch_bounds__(256)
gptq_repack_scales_zeros(const u32 *__restrict__ qz, const void *__restrict__ sc, u32 sdt,
                         float *__restrict__ sc_out, u8 *__restrict__ z_out,
                         u32 N, u32 G, u32 zero_bias, u32 N_tot, u32 row_off) {
    const u64 idx = (u64)awq_ctaid_x() * 256u + (u64)awq_tid_x();
    const u64 total = (u64)N * (u64)G;
    if (idx >= total) return;
    const u32 g = (u32)(idx / (u64)N);
    const u32 n = (u32)(idx - (u64)g * (u64)N);
    const u32 sh = (n & 7u) * 4u;
    const u32 z = ((qz[(u64)g * (u64)(N >> 3) + (u64)(n >> 3)] >> sh) & 15u) + zero_bias;
    const float s = awq_ld_f(sc, idx, sdt);
    const u64 dst = (u64)g * (u64)N_tot + (u64)(row_off + n);
    sc_out[dst] = s;
    z_out[dst] = (u8)z;
}

// -------------------------------------------------------------------------
// 5. Activation column permutation for GPTQ g_idx models: dst[m, k] = src[m, perm[k]]
// -------------------------------------------------------------------------
extern "C" __global__ void __launch_bounds__(256)
awq_permute_x(const void *__restrict__ src, void *__restrict__ dst,
              const i32 *__restrict__ perm, u32 M, u32 K, u32 is_f32) {
    const u64 idx = (u64)awq_ctaid_x() * 256u + (u64)awq_tid_x();
    const u64 total = (u64)M * (u64)K;
    if (idx >= total) return;
    const u32 m = (u32)(idx / (u64)K);
    const u32 kt = (u32)(idx - (u64)m * (u64)K);
    const u32 ks = (u32)perm[kt];
    if (ks >= K) {
        if (is_f32) ((float *)dst)[idx] = 0.0f;
        else ((u16 *)dst)[idx] = 0u;
        return;
    }
    const u64 si = (u64)m * (u64)K + (u64)ks;
    if (is_f32) ((float *)dst)[idx] = ((const float *)src)[si];
    else ((u16 *)dst)[idx] = ((const u16 *)src)[si];
}

// -------------------------------------------------------------------------
// 6. Asymmetric W4T Dequantize: out[N, K] (bf16 or f32) = (q - z) * scale (scales/zeros [G, N])
// -------------------------------------------------------------------------
extern "C" __global__ void __launch_bounds__(256)
awq_w4_dequant(const u32x4 *__restrict__ packed, const float *__restrict__ scales,
               const u8 *__restrict__ zeros, const i32 *__restrict__ perm,
               void *__restrict__ out, u32 N, u32 K, u32 out_f32) {
    __shared__ __align__(16) u16 sm[8][8][136];
    const u32 tid = awq_tid_x(), warp = tid >> 5, lane = tid & 31u;
    const u32 G = K >> 7;
    const u64 total_warps = (u64)(N >> 3) * (u64)G;
    const u64 tg = (u64)awq_ctaid_x() * 8u + (u64)warp;
    if (tg >= total_warps) return;
    const u32 tile = (u32)(tg / (u64)G);
    const u32 g = (u32)(tg - (u64)tile * (u64)G);
    const u32 rloc = lane >> 2, c = lane & 3u;
    const u32 row = tile * 8u + rloc;
    const u64 sz_idx = (u64)g * (u64)N + (u64)row;
    const float s = scales[sz_idx];
    const float z = (float)zeros[sz_idx];
    const u32x4 qv = awq_ld_stream(packed + tg * 32u + (u64)lane);
    const u32 w4[4] = {qv.x, qv.y, qv.z, qv.w};
    if (!out_f32 && !perm) {
        u16 *srow = &sm[warp][rloc][2u * c];
#pragma unroll
        for (u32 j = 0u; j < 4u; ++j) {
#pragma unroll
            for (u32 p = 0u; p < 4u; ++p) {
                float v0 = ((float)((w4[j] >> (4u * p)) & 15u) - z) * s;
                float v1 = ((float)((w4[j] >> (16u + 4u * p)) & 15u) - z) * s;
                *(u32 *)(srow + 32u * j + 8u * p) = awq_pack_bf2(v0, v1);
            }
        }
        awq_sync_warp();
        const u32 sr = lane >> 3, sc = (lane & 7u) * 8u;
        u16 *obase0 = (u16 *)out + (u64)(tile * 8u + sr) * (u64)K + (u64)g * 128u + (u64)sc;
        u16 *obase1 = (u16 *)out + (u64)(tile * 8u + sr + 4u) * (u64)K + (u64)g * 128u + (u64)sc;
        awq_st_stream((u32x4 *)obase0, *(const u32x4 *)&sm[warp][sr][sc]);
        awq_st_stream((u32x4 *)(obase0 + 64u), *(const u32x4 *)&sm[warp][sr][sc + 64u]);
        awq_st_stream((u32x4 *)obase1, *(const u32x4 *)&sm[warp][sr + 4u][sc]);
        awq_st_stream((u32x4 *)(obase1 + 64u), *(const u32x4 *)&sm[warp][sr + 4u][sc + 64u]);
        return;
    }
    const u64 rbase = (u64)row * (u64)K;
#pragma unroll
    for (u32 j = 0u; j < 4u; ++j) {
#pragma unroll
        for (u32 p = 0u; p < 4u; ++p) {
            u32 kt0 = g * 128u + 32u * j + 8u * p + 2u * c;
            u32 k0 = perm ? (u32)perm[kt0] : kt0;
            u32 k1 = perm ? (u32)perm[kt0 + 1u] : (kt0 + 1u);
            float v0 = ((float)((w4[j] >> (4u * p)) & 15u) - z) * s;
            float v1 = ((float)((w4[j] >> (16u + 4u * p)) & 15u) - z) * s;
            if (out_f32) {
                if (k0 < K) ((float *)out)[rbase + (u64)k0] = v0;
                if (k1 < K) ((float *)out)[rbase + (u64)k1] = v1;
            } else {
                if (k0 < K) ((u16 *)out)[rbase + (u64)k0] = awq_f2bf(v0);
                if (k1 < K) ((u16 *)out)[rbase + (u64)k1] = awq_f2bf(v1);
            }
        }
    }
}

// -------------------------------------------------------------------------
// 7. Coalesced per-group activation sum x_gsum[G, M] = sum_{i=0..127} x[m, g*128 + i]
// -------------------------------------------------------------------------
extern "C" __global__ void __launch_bounds__(256)
awq_x_gsum_bf16(const u16 *__restrict__ x, float *__restrict__ x_gsum, u32 M, u32 K) {
    const u32 tid = awq_tid_x(), warp = tid >> 5, lane = tid & 31u;
    const u32 G = K >> 7;
    const u64 wg = (u64)awq_ctaid_x() * 8u + (u64)warp;
    if (wg >= (u64)M * (u64)G) return;
    const u32 m = (u32)(wg / (u64)G);
    const u32 g = (u32)(wg - (u64)m * (u64)G);
    const u16 *xp = x + (u64)m * (u64)K + (u64)g * 128u + (u64)lane * 4u;
    const u32x2 v = *(const u32x2 *)xp;
    float s = awq_bits_f(v.x << 16) + awq_bits_f(v.x & 0xffff0000u) +
              awq_bits_f(v.y << 16) + awq_bits_f(v.y & 0xffff0000u);
    s = awq_warp_sum(s);
    if (lane == 0u) x_gsum[(u64)g * (u64)M + (u64)m] = s;
}

// -------------------------------------------------------------------------
// 8. High-Bandwidth M=1 Asymmetric W4A16 Tensor-Core GEMV (mma.sync.m16n8k16,
//    4 warps/CTA (128 threads), contiguous [g0, g1) per warp for linear HBM2e
//    row-buffer streaming, 2-deep weight prefetch, inline warp xsum,
//    ZERO extra kernel launches, ZERO bar.sync in K-loop, 0 spills sm_80 & sm_90)
// -------------------------------------------------------------------------
extern "C" __global__ void __launch_bounds__(128)
awq_w4_gemv_m1(const u16 *__restrict__ x, const u32x4 *__restrict__ packed,
               const float *__restrict__ scales, const u8 *__restrict__ zeros,
               const u16 *__restrict__ residual, void *__restrict__ out,
               u32 N, u32 K, u32 out_f32) {
    __shared__ float sm[4][8];
    const u32 tid = awq_tid_x(), warp = tid >> 5, lane = tid & 31u;
    const u32 tile = awq_ctaid_x();
    const u32 G = K >> 7;
    const u32 g0 = (warp * G) >> 2;
    const u32 g1 = ((warp + 1u) * G) >> 2;
    const u32x4 *wp = packed + (u64)tile * (u64)G * 32u + (u64)lane;
    const u32 row0 = tile * 8u + 2u * (lane & 3u);
    const bool active_a = (lane < 4u);
    const u32 aoff = 2u * lane;

    float acc0 = 0.0f, acc1 = 0.0f;
    u32x4 q = {0u, 0u, 0u, 0u};
    if (g0 < g1) q = awq_ld_stream(wp + (u64)g0 * 32u);

    for (u32 g = g0; g < g1; ++g) {
        u32x4 qn = {0u, 0u, 0u, 0u};
        if (g + 1u < g1) qn = awq_ld_stream(wp + (u64)(g + 1u) * 32u);
        const u16 *xg = x + (u64)g * 128u;
        const u32x2 xv = *(const u32x2 *)(xg + lane * 4u);
        float xsum = awq_bits_f(xv.x << 16) + awq_bits_f(xv.x & 0xffff0000u) +
                     awq_bits_f(xv.y << 16) + awq_bits_f(xv.y & 0xffff0000u);
        xsum = awq_warp_sum(xsum);
        float d[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        const u32 w4[4] = {q.x, q.y, q.z, q.w};
#pragma unroll
        for (u32 j = 0u; j < 4u; ++j) {
            u32 b0, b1, a0 = 0u, a2 = 0u;
            if (active_a) {
                a0 = *(const u32 *)(xg + 32u * j + aoff);
                a2 = *(const u32 *)(xg + 32u * j + 8u + aoff);
            }
            awq_w4t_decode(w4[j], b0, b1);
            awq_mma_bf16(d, a0, 0u, a2, 0u, b0, b1);
            if (active_a) {
                a0 = *(const u32 *)(xg + 32u * j + 16u + aoff);
                a2 = *(const u32 *)(xg + 32u * j + 24u + aoff);
            }
            awq_w4t_decode(w4[j] >> 8, b0, b1);
            awq_mma_bf16(d, a0, 0u, a2, 0u, b0, b1);
        }
        if (active_a) {
            const u64 sz = (u64)g * (u64)N + (u64)row0;
            const float s0 = scales[sz];
            const float s1 = scales[sz + 1u];
            const float zb0 = (8.0f - (float)zeros[sz]) * s0;
            const float zb1 = (8.0f - (float)zeros[sz + 1u]) * s1;
            acc0 = awq_fma(d[0], s0, awq_fma(xsum, zb0, acc0));
            acc1 = awq_fma(d[1], s1, awq_fma(xsum, zb1, acc1));
        }
        q = qn;
    }

    if (active_a) {
        sm[warp][2u * lane] = acc0;
        sm[warp][2u * lane + 1u] = acc1;
    }
    awq_bar_sync();
    if (tid < 8u) {
        float v = (sm[0][tid] + sm[1][tid]) + (sm[2][tid] + sm[3][tid]);
        u32 r = tile * 8u + tid;
        if (r < N) {
            if (residual) v += awq_bf2f(residual[r]);
            if (out_f32) ((float *)out)[r] = v;
            else ((u16 *)out)[r] = awq_f2bf(v);
        }
    }
}

// -------------------------------------------------------------------------
// 9. High-Occupancy Batched Asymmetric Tensor-Core W4A16 GEMM
//    - st-outer / mt-inner loop: EXACTLY 1x W4 decode AND 2x ldmatrix reuse across
//      both N-tiles per warp (N_CTA = 128 for MT=1,2; N_CTA = 64 for MT=4 to hold
//      <= 80 regs = 3 CTAs/SM!), zero branches in inner MMA loop!
//    - Coalesced [G, N] scales & zeros, coalesced [G, M] x_gsum, deterministic split-K,
//      grid.z tiling for M > 64, 0 spills sm_80 & sm_90!
// -------------------------------------------------------------------------
#define AWQ_XLD 136

template <u32 MT>
static __device__ __forceinline__ void awq_w4_gemm_nt2_body(
    u16 (*xs)[MT * 16u * AWQ_XLD], u32 &s_last,
    const u16 *__restrict__ x, const u32x4 *__restrict__ packed,
    const float *__restrict__ scales, const u8 *__restrict__ zeros,
    const float *__restrict__ x_gsum, const u16 *__restrict__ residual,
    void *__restrict__ out, float *__restrict__ ws, u32 *__restrict__ sem,
    u32 M, u32 N, u32 K, u32 out_f32, u32 splits) {
    constexpr u32 MP = MT * 16u;
    constexpr u32 N_CTA = 128u;
    const u32 tid = awq_tid_x(), lane = tid & 31u, warp = tid >> 5;
    const u32 G = K >> 7;
    const u32 m_base = awq_ctaid_z() * MP;
    const u32 m_rem = (m_base < M) ? (M - m_base) : 0u;
    const u32 m_tile = (m_rem < MP) ? m_rem : MP;
    const u32 split = awq_ctaid_y();
    const u32 g0 = (u32)((u64)G * split / splits);
    const u32 g1 = (u32)((u64)G * (split + 1u) / splits);

    const u32 pad_rows = MP - m_tile;
    if (pad_rows > 0u) {
        const u32 total_z = 2u * pad_rows * 16u;
        for (u32 i = tid; i < total_z; i += 256u) {
            u32 b = i / (pad_rows * 16u), rem = i - b * (pad_rows * 16u);
            u32 r = m_tile + (rem >> 4), ch = rem & 15u;
            u32x4 z = {0u, 0u, 0u, 0u};
            *(u32x4 *)&xs[b][r * AWQ_XLD + ch * 8u] = z;
        }
    }

    const u32 t0 = awq_ctaid_x() * 16u + warp * 2u;
    const u32 t1 = t0 + 1u;
    const u32 ntiles = N >> 3;
    const bool ok0 = (t0 < ntiles);
    const bool ok1 = (t1 < ntiles);

    float acc0[MT][4], acc1[MT][4];
#pragma unroll
    for (u32 mt = 0u; mt < MT; ++mt) {
        acc0[mt][0] = 0.0f; acc0[mt][1] = 0.0f; acc0[mt][2] = 0.0f; acc0[mt][3] = 0.0f;
        acc1[mt][0] = 0.0f; acc1[mt][1] = 0.0f; acc1[mt][2] = 0.0f; acc1[mt][3] = 0.0f;
    }

    auto stage_x = [&](u32 g, u32 stage) {
        const u32 chunks = m_tile * 16u;
        for (u32 c = tid; c < chunks; c += 256u) {
            u32 r = c >> 4, ch = c & 15u;
            awq_cp_async16(awq_smem_addr(&xs[stage][r * AWQ_XLD + ch * 8u]),
                           x + (u64)(m_base + r) * (u64)K + (u64)g * 128u + (u64)(ch * 8u));
        }
        awq_cp_commit();
    };

    u32x4 q0 = {0u, 0u, 0u, 0u}, q1 = {0u, 0u, 0u, 0u};
    if (g0 < g1) {
        stage_x(g0, 0u);
        if (ok0) q0 = awq_ld_stream(packed + ((u64)t0 * (u64)G + (u64)g0) * 32u + (u64)lane);
        if (ok1) q1 = awq_ld_stream(packed + ((u64)t1 * (u64)G + (u64)g0) * 32u + (u64)lane);
    }

    const u32 mrow = lane >> 2;
    const u32 c2 = 2u * (lane & 3u);
    const u32 row0 = t0 * 8u + c2;
    const u32 row1 = t1 * 8u + c2;
    for (u32 g = g0; g < g1; ++g) {
        const u32 stage = (g - g0) & 1u;
        u32x4 qn0 = {0u, 0u, 0u, 0u}, qn1 = {0u, 0u, 0u, 0u};
        if (g + 1u < g1) {
            stage_x(g + 1u, stage ^ 1u);
            if (ok0) qn0 = awq_ld_stream(packed + ((u64)t0 * (u64)G + (u64)(g + 1u)) * 32u + (u64)lane);
            if (ok1) qn1 = awq_ld_stream(packed + ((u64)t1 * (u64)G + (u64)(g + 1u)) * 32u + (u64)lane);
            awq_cp_wait1();
        } else {
            awq_cp_wait0();
        }
        awq_bar_sync();

        if (ok0) {
            const u32 w0[4] = {q0.x, q0.y, q0.z, q0.w};
            const u32 w1[4] = {q1.x, q1.y, q1.z, q1.w};
            const u32 abase = awq_smem_addr(&xs[stage][(lane & 15u) * AWQ_XLD + (lane >> 4) * 8u]);
            const u64 sbase0 = (u64)g * (u64)N + (u64)row0;
            const float s00 = scales[sbase0], s01 = scales[sbase0 + 1u];
            const float zb00 = (8.0f - (float)zeros[sbase0]) * s00;
            const float zb01 = (8.0f - (float)zeros[sbase0 + 1u]) * s01;
            const float *xg_row = x_gsum + (u64)g * (u64)M + (u64)m_base;
            float s10 = 0.0f, s11 = 0.0f, zb10 = 0.0f, zb11 = 0.0f;
            if (ok1) {
                const u64 sbase1 = (u64)g * (u64)N + (u64)row1;
                s10 = scales[sbase1]; s11 = scales[sbase1 + 1u];
                zb10 = (8.0f - (float)zeros[sbase1]) * s10;
                zb11 = (8.0f - (float)zeros[sbase1 + 1u]) * s11;
            }
            // Process MT in chunks of <= 2 so d0/d1 hold at most 16 floats -> 0 spills on sm_80 & sm_90!
            constexpr u32 MB = (MT <= 2u) ? MT : 2u;
#pragma unroll
            for (u32 mb = 0u; mb < MT; mb += MB) {
                float d0[MB][4], d1[MB][4];
#pragma unroll
                for (u32 i = 0u; i < MB; ++i) {
                    d0[i][0] = 0.0f; d0[i][1] = 0.0f; d0[i][2] = 0.0f; d0[i][3] = 0.0f;
                    d1[i][0] = 0.0f; d1[i][1] = 0.0f; d1[i][2] = 0.0f; d1[i][3] = 0.0f;
                }
#pragma unroll
                for (u32 j = 0u; j < 4u; ++j) {
                    u32 b00, b01, b10, b11;
                    awq_w4t_decode(w0[j], b00, b01);
                    awq_w4t_decode(w1[j], b10, b11);
#pragma unroll
                    for (u32 i = 0u; i < MB; ++i) {
                        u32 a0, a1, a2, a3;
                        awq_ldsm_x4(abase + ((mb + i) * 16u * AWQ_XLD + (2u * j) * 16u) * 2u, a0, a1, a2, a3);
                        awq_mma_bf16(d0[i], a0, a1, a2, a3, b00, b01);
                        awq_mma_bf16(d1[i], a0, a1, a2, a3, b10, b11);
                    }
                    awq_w4t_decode(w0[j] >> 8, b00, b01);
                    awq_w4t_decode(w1[j] >> 8, b10, b11);
#pragma unroll
                    for (u32 i = 0u; i < MB; ++i) {
                        u32 a0, a1, a2, a3;
                        awq_ldsm_x4(abase + ((mb + i) * 16u * AWQ_XLD + (2u * j + 1u) * 16u) * 2u, a0, a1, a2, a3);
                        awq_mma_bf16(d0[i], a0, a1, a2, a3, b00, b01);
                        awq_mma_bf16(d1[i], a0, a1, a2, a3, b10, b11);
                    }
                }
#pragma unroll
                for (u32 i = 0u; i < MB; ++i) {
                    const u32 mt = mb + i;
                    const u32 m0 = mt * 16u + mrow, m1 = m0 + 8u;
                    const float xs0 = (m0 < m_tile) ? xg_row[m0] : 0.0f;
                    const float xs1 = (m1 < m_tile) ? xg_row[m1] : 0.0f;
                    acc0[mt][0] = awq_fma(d0[i][0], s00, awq_fma(xs0, zb00, acc0[mt][0]));
                    acc0[mt][1] = awq_fma(d0[i][1], s01, awq_fma(xs0, zb01, acc0[mt][1]));
                    acc0[mt][2] = awq_fma(d0[i][2], s00, awq_fma(xs1, zb00, acc0[mt][2]));
                    acc0[mt][3] = awq_fma(d0[i][3], s01, awq_fma(xs1, zb01, acc0[mt][3]));
                    if (ok1) {
                        acc1[mt][0] = awq_fma(d1[i][0], s10, awq_fma(xs0, zb10, acc1[mt][0]));
                        acc1[mt][1] = awq_fma(d1[i][1], s11, awq_fma(xs0, zb11, acc1[mt][1]));
                        acc1[mt][2] = awq_fma(d1[i][2], s10, awq_fma(xs1, zb10, acc1[mt][2]));
                        acc1[mt][3] = awq_fma(d1[i][3], s11, awq_fma(xs1, zb11, acc1[mt][3]));
                    }
                }
            }
        }
        awq_bar_sync();
        q0 = qn0;
        q1 = qn1;
    }

    auto store_tile = [&](bool ok, u32 rbase, float (*ac)[4]) {
        if (!ok) return;
#pragma unroll
        for (u32 mt = 0u; mt < MT; ++mt) {
#pragma unroll
            for (u32 h = 0u; h < 2u; ++h) {
                u32 ml = mt * 16u + mrow + 8u * h;
                if (ml < m_tile) {
                    if (splits == 1u) {
                        u64 o = (u64)(m_base + ml) * (u64)N + (u64)rbase;
                        float v0 = ac[mt][2u * h], v1 = ac[mt][2u * h + 1u];
                        if (residual) {
                            u32 rr = *(const u32 *)(residual + o);
                            v0 += awq_bf2f((u16)(rr & 0xffffu));
                            v1 += awq_bf2f((u16)(rr >> 16));
                        }
                        if (out_f32) {
                            float *po = (float *)out + o;
                            po[0] = v0; po[1] = v1;
                        } else {
                            *(u32 *)((u16 *)out + o) = awq_pack_bf2(v0, v1);
                        }
                    } else {
                        float *pw = ws + ((u64)split * (u64)M + (u64)(m_base + ml)) * (u64)N + (u64)rbase;
                        pw[0] = ac[mt][2u * h];
                        pw[1] = ac[mt][2u * h + 1u];
                    }
                }
            }
        }
    };
    store_tile(ok0, row0, acc0);
    store_tile(ok1, row1, acc1);
    if (splits == 1u) return;

    const u32 sem_idx = awq_ctaid_z() * awq_nctaid_x() + awq_ctaid_x();
    awq_bar_sync();
    if (tid == 0u) {
        awq_fence_gpu();
        u32 last = (awq_atom_add(&sem[sem_idx], 1u) == splits - 1u) ? 1u : 0u;
        if (last) awq_fence_gpu();
        s_last = last;
    }
    awq_bar_sync();
    if (!s_last) return;

    const u32 nbase = awq_ctaid_x() * N_CTA;
    for (u32 i = tid; i < m_tile * N_CTA; i += 256u) {
        u32 ml = i / N_CTA, n = nbase + (i - ml * N_CTA);
        if (n >= N) continue;
        float v = 0.0f;
        for (u32 s = 0u; s < splits; ++s) {
            v += awq_ld_cg_f(ws + ((u64)s * (u64)M + (u64)(m_base + ml)) * (u64)N + (u64)n);
        }
        u64 o = (u64)(m_base + ml) * (u64)N + (u64)n;
        if (residual) v += awq_bf2f(residual[o]);
        if (out_f32) ((float *)out)[o] = v;
        else ((u16 *)out)[o] = awq_f2bf(v);
    }
    if (tid == 0u) sem[sem_idx] = 0u;
}

extern "C" __global__ void __launch_bounds__(256)
awq_w4_gemm_m16(const u16 *x, const u32x4 *packed, const float *scales, const u8 *zeros,
                const float *x_gsum, const u16 *residual, void *out, float *ws, u32 *sem,
                u32 M, u32 N, u32 K, u32 out_f32, u32 splits) {
    __shared__ __align__(16) u16 xs[2][16u * AWQ_XLD];
    __shared__ u32 s_last;
    awq_w4_gemm_nt2_body<1u>(xs, s_last, x, packed, scales, zeros, x_gsum, residual, out, ws, sem, M, N, K, out_f32, splits);
}

extern "C" __global__ void __launch_bounds__(256)
awq_w4_gemm_m32(const u16 *x, const u32x4 *packed, const float *scales, const u8 *zeros,
                const float *x_gsum, const u16 *residual, void *out, float *ws, u32 *sem,
                u32 M, u32 N, u32 K, u32 out_f32, u32 splits) {
    __shared__ __align__(16) u16 xs[2][32u * AWQ_XLD];
    __shared__ u32 s_last;
    awq_w4_gemm_nt2_body<2u>(xs, s_last, x, packed, scales, zeros, x_gsum, residual, out, ws, sem, M, N, K, out_f32, splits);
}

extern "C" __global__ void __launch_bounds__(256)
awq_w4_gemm_m64(const u16 *x, const u32x4 *packed, const float *scales, const u8 *zeros,
                const float *x_gsum, const u16 *residual, void *out, float *ws, u32 *sem,
                u32 M, u32 N, u32 K, u32 out_f32, u32 splits) {
    __shared__ __align__(16) u16 xs[2][64u * AWQ_XLD];
    __shared__ u32 s_last;
    awq_w4_gemm_nt2_body<4u>(xs, s_last, x, packed, scales, zeros, x_gsum, residual, out, ws, sem, M, N, K, out_f32, splits);
}

// Pure FP32 activation path for any M >= 1 (exact FP32 parity, coalesced [G, N] scales & zeros)
extern "C" __global__ void __launch_bounds__(128)
awq_w4_gemm_f32(const float *__restrict__ x, const u32x4 *__restrict__ packed,
                const float *__restrict__ scales, const u8 *__restrict__ zeros,
                const u16 *__restrict__ residual, void *__restrict__ out,
                u32 M, u32 N, u32 K, u32 out_f32) {
    __shared__ float sm[4][8];
    const u32 tid = awq_tid_x(), warp = tid >> 5, lane = tid & 31u;
    const u32 tile = awq_ctaid_x();
    const u32 m = awq_ctaid_y();
    if (m >= M) return;
    const u32 G = K >> 7;
    const u32 rloc = lane >> 2, c = lane & 3u;
    const u32 row = tile * 8u + rloc;
    const u32x4 *wp = packed + (u64)tile * (u64)G * 32u + (u64)lane;
    const float *xm = x + (u64)m * (u64)K;
    float acc = 0.0f;
    for (u32 g = warp; g < G; g += 4u) {
        const u32x4 q = awq_ld_stream(wp + (u64)g * 32u);
        const u32 w4[4] = {q.x, q.y, q.z, q.w};
        const u64 sz = (u64)g * (u64)N + (u64)row;
        const float s = scales[sz];
        const float zb = 8.0f - (float)zeros[sz];
        const float *xg = xm + (u64)g * 128u + (u64)(2u * c);
        float dot = 0.0f, xsum = 0.0f;
#pragma unroll
        for (u32 j = 0u; j < 4u; ++j) {
            const float *xp = xg + 32u * j;
#pragma unroll
            for (u32 p = 0u; p < 4u; ++p) {
                float f0 = xp[8u * p + 0u];
                float f1 = xp[8u * p + 1u];
                float q0 = (float)((int)((w4[j] >> (4u * p)) & 15u) - 8);
                float q1 = (float)((int)((w4[j] >> (16u + 4u * p)) & 15u) - 8);
                xsum += f0 + f1;
                dot = awq_fma(q0, f0, dot);
                dot = awq_fma(q1, f1, dot);
            }
        }
        acc = awq_fma(s, awq_fma(zb, xsum, dot), acc);
    }
    acc += awq_shfl_xor_f32(acc, 2);
    acc += awq_shfl_xor_f32(acc, 1);
    if (c == 0u) sm[warp][rloc] = acc;
    awq_bar_sync();
    if (tid < 8u) {
        float v = sm[0][tid] + sm[1][tid] + sm[2][tid] + sm[3][tid];
        u32 r = tile * 8u + tid;
        if (r < N) {
            u64 o = (u64)m * (u64)N + (u64)r;
            if (residual) v += awq_bf2f(residual[o]);
            if (out_f32) ((float *)out)[o] = v;
            else ((u16 *)out)[o] = awq_f2bf(v);
        }
    }
}

// -------------------------------------------------------------------------
// 10. Fused Qwen3 QK-Norm + RoPE + OCP FP8-E4M3FN Paged KV-Write (D=64 or 128)
// -------------------------------------------------------------------------
static __device__ __forceinline__ u32 awq_pack_fp8_e4m3fn(float x, float sc) {
    if (!(x == x)) return 127u;
    float vf = (sc > 0.0f) ? awq_div_rn(x, sc) : 0.0f;
    if (!(vf == vf)) vf = 0.0f;
    if (vf < -448.0f) vf = -448.0f;
    if (vf > 448.0f) vf = 448.0f;
    u32 u0 = awq_f_bits(vf);
    u32 sg = (u0 >> 24) & 128u;
    u32 au = u0 & 0x7fffffffu;
    u32 subm;
    float sf = awq_bits_f(au) * 512.0f;
    asm("cvt.rni.u32.f32 %0, %1;" : "=r"(subm) : "f"(sf));
    u32 lsb = (au >> 20) & 1u;
    u32 rn = au + lsb + 0x0007ffffu;
    u32 nrm = (rn - 0x3c000000u) >> 20;
    u32 mag = (au < 0x3c800000u) ? subm : nrm;
    return sg | mag;
}

extern "C" __global__ void __launch_bounds__(128)
awq_qknorm_rope_kv_write_fp8(
    const u16 *__restrict__ qkv, const u16 *__restrict__ q_norm_w, const u16 *__restrict__ k_norm_w,
    const float *__restrict__ cos_rows, const float *__restrict__ sin_rows,
    const i32 *__restrict__ slots, u16 *__restrict__ q_out,
    u8 *__restrict__ k_cache, u8 *__restrict__ v_cache,
    void *__restrict__ k_scales, void *__restrict__ v_scales,
    u32 B, u32 Hq, u32 Hkv, u32 D, u32 bs, u32 nslots, u32 sc_f16, float eps) {
    const u32 tid = awq_tid_x(), lane = tid & 31u;
    const u64 warp = (u64)awq_ctaid_x() * 4u + (u64)(tid >> 5);
    const u32 nheads = Hq + 2u * Hkv;
    if (warp >= (u64)B * (u64)nheads) return;
    const u32 b = (u32)(warp / (u64)nheads);
    const u32 h = (u32)(warp - (u64)b * (u64)nheads);
    const u32 half = D >> 1;
    const u16 *src = qkv + ((u64)b * (u64)nheads + (u64)h) * (u64)D;

    if (h < Hq) {
        u16 *dst = q_out + ((u64)b * (u64)Hq + (u64)h) * (u64)D;
        const float *cr = cos_rows + (u64)b * (u64)half;
        const float *sr = sin_rows + (u64)b * (u64)half;
        if (D == 128u) {
            u32 i0 = lane, i1 = lane + 32u;
            float a0 = awq_bf2f(src[i0]), b0 = awq_bf2f(src[i0 + 64u]);
            float a1 = awq_bf2f(src[i1]), b1 = awq_bf2f(src[i1 + 64u]);
            float ss = awq_warp_sum(a0 * a0 + b0 * b0 + a1 * a1 + b1 * b1);
            float inv = awq_rsqrt(ss * (1.0f / 128.0f) + eps);
            float na0 = a0 * inv * awq_bf2f(q_norm_w[i0]);
            float nb0 = b0 * inv * awq_bf2f(q_norm_w[i0 + 64u]);
            float na1 = a1 * inv * awq_bf2f(q_norm_w[i1]);
            float nb1 = b1 * inv * awq_bf2f(q_norm_w[i1 + 64u]);
            float c0 = cr[i0], s0 = sr[i0], c1 = cr[i1], s1 = sr[i1];
            dst[i0] = awq_f2bf(na0 * c0 - nb0 * s0);
            dst[i0 + 64u] = awq_f2bf(nb0 * c0 + na0 * s0);
            dst[i1] = awq_f2bf(na1 * c1 - nb1 * s1);
            dst[i1 + 64u] = awq_f2bf(nb1 * c1 + na1 * s1);
        } else {
            float a0 = awq_bf2f(src[lane]), b0 = awq_bf2f(src[lane + 32u]);
            float ss = awq_warp_sum(a0 * a0 + b0 * b0);
            float inv = awq_rsqrt(ss * (1.0f / 64.0f) + eps);
            float na0 = a0 * inv * awq_bf2f(q_norm_w[lane]);
            float nb0 = b0 * inv * awq_bf2f(q_norm_w[lane + 32u]);
            float c0 = cr[lane], s0 = sr[lane];
            dst[lane] = awq_f2bf(na0 * c0 - nb0 * s0);
            dst[lane + 32u] = awq_f2bf(nb0 * c0 + na0 * s0);
        }
        return;
    }

    const i32 sl = slots[b];
    if (sl < 0 || (u32)sl >= nslots) return;
    const u32 blk = (u32)sl / bs;
    const u32 off = (u32)sl - blk * bs;
    const bool is_v = (h >= Hq + Hkv);
    const u32 hk = is_v ? (h - Hq - Hkv) : (h - Hq);
    const u64 sc_idx = ((u64)blk * (u64)Hkv + (u64)hk) * (u64)bs + (u64)off;
    u8 *cdst = (is_v ? v_cache : k_cache) + sc_idx * (u64)D;
    void *sdst = is_v ? v_scales : k_scales;

    if (D == 128u) {
        float x0, x1, x2, x3;
        if (is_v) {
            u32 i0 = lane * 4u;
            x0 = awq_bf2f(src[i0]); x1 = awq_bf2f(src[i0 + 1u]);
            x2 = awq_bf2f(src[i0 + 2u]); x3 = awq_bf2f(src[i0 + 3u]);
        } else {
            const float *cr = cos_rows + (u64)b * 64u;
            const float *sr = sin_rows + (u64)b * 64u;
            u32 base = lane * 4u;
            float a0 = awq_bf2f(src[base + 0u]), a1 = awq_bf2f(src[base + 1u]);
            float a2 = awq_bf2f(src[base + 2u]), a3 = awq_bf2f(src[base + 3u]);
            float ss = awq_warp_sum(a0 * a0 + a1 * a1 + a2 * a2 + a3 * a3);
            float inv = awq_rsqrt(ss * (1.0f / 128.0f) + eps);
            u32 partner = (lane < 16u) ? (base + 64u) : (base - 64u);
            float n0 = a0 * inv * awq_bf2f(k_norm_w[base + 0u]);
            float n1 = a1 * inv * awq_bf2f(k_norm_w[base + 1u]);
            float n2 = a2 * inv * awq_bf2f(k_norm_w[base + 2u]);
            float n3 = a3 * inv * awq_bf2f(k_norm_w[base + 3u]);
            float p0 = awq_bf2f(src[partner + 0u]) * inv * awq_bf2f(k_norm_w[partner + 0u]);
            float p1 = awq_bf2f(src[partner + 1u]) * inv * awq_bf2f(k_norm_w[partner + 1u]);
            float p2 = awq_bf2f(src[partner + 2u]) * inv * awq_bf2f(k_norm_w[partner + 2u]);
            float p3 = awq_bf2f(src[partner + 3u]) * inv * awq_bf2f(k_norm_w[partner + 3u]);
            u32 cbase = (lane & 15u) * 4u;
            float sgn = (lane < 16u) ? -1.0f : 1.0f;
            x0 = n0 * cr[cbase + 0u] + sgn * p0 * sr[cbase + 0u];
            x1 = n1 * cr[cbase + 1u] + sgn * p1 * sr[cbase + 1u];
            x2 = n2 * cr[cbase + 2u] + sgn * p2 * sr[cbase + 2u];
            x3 = n3 * cr[cbase + 3u] + sgn * p3 * sr[cbase + 3u];
        }
        float am = awq_fmax_nan(awq_fmax_nan(awq_fabs(x0), awq_fabs(x1)),
                                awq_fmax_nan(awq_fabs(x2), awq_fabs(x3)));
        am = awq_warp_max_nan(am);
        float sc = awq_div_rn(am, 448.0f);
        if (sc_f16) {
            if (sc == sc && sc > 65504.0f && sc < 3.4e38f) sc = 65504.0f;
            u16 hsc = awq_f2h(sc);
            sc = awq_h2f(hsc);
            if (lane == 0u) ((u16 *)sdst)[sc_idx] = hsc;
        } else {
            if (lane == 0u) ((float *)sdst)[sc_idx] = sc;
        }
        u32 q0 = awq_pack_fp8_e4m3fn(x0, sc);
        u32 q1 = awq_pack_fp8_e4m3fn(x1, sc);
        u32 q2 = awq_pack_fp8_e4m3fn(x2, sc);
        u32 q3 = awq_pack_fp8_e4m3fn(x3, sc);
        ((u32 *)cdst)[lane] = q0 | (q1 << 8) | (q2 << 16) | (q3 << 24);
    } else {
        float x0, x1;
        if (is_v) {
            u32 i0 = lane * 2u;
            x0 = awq_bf2f(src[i0]); x1 = awq_bf2f(src[i0 + 1u]);
        } else {
            const float *cr = cos_rows + (u64)b * 32u;
            const float *sr = sin_rows + (u64)b * 32u;
            u32 base = lane * 2u;
            float a0 = awq_bf2f(src[base + 0u]), a1 = awq_bf2f(src[base + 1u]);
            float ss = awq_warp_sum(a0 * a0 + a1 * a1);
            float inv = awq_rsqrt(ss * (1.0f / 64.0f) + eps);
            u32 partner = (lane < 16u) ? (base + 32u) : (base - 32u);
            float n0 = a0 * inv * awq_bf2f(k_norm_w[base + 0u]);
            float n1 = a1 * inv * awq_bf2f(k_norm_w[base + 1u]);
            float p0 = awq_bf2f(src[partner + 0u]) * inv * awq_bf2f(k_norm_w[partner + 0u]);
            float p1 = awq_bf2f(src[partner + 1u]) * inv * awq_bf2f(k_norm_w[partner + 1u]);
            u32 cbase = (lane & 15u) * 2u;
            float sgn = (lane < 16u) ? -1.0f : 1.0f;
            x0 = n0 * cr[cbase + 0u] + sgn * p0 * sr[cbase + 0u];
            x1 = n1 * cr[cbase + 1u] + sgn * p1 * sr[cbase + 1u];
        }
        float am = awq_warp_max_nan(awq_fmax_nan(awq_fabs(x0), awq_fabs(x1)));
        float sc = awq_div_rn(am, 448.0f);
        if (sc_f16) {
            if (sc == sc && sc > 65504.0f && sc < 3.4e38f) sc = 65504.0f;
            u16 hsc = awq_f2h(sc);
            sc = awq_h2f(hsc);
            if (lane == 0u) ((u16 *)sdst)[sc_idx] = hsc;
        } else {
            if (lane == 0u) ((float *)sdst)[sc_idx] = sc;
        }
        u32 q0 = awq_pack_fp8_e4m3fn(x0, sc);
        u32 q1 = awq_pack_fp8_e4m3fn(x1, sc);
        ((u16 *)cdst)[lane] = (u16)(q0 | (q1 << 8));
    }
}
#endif

/* BEGIN GENERATED RT_AWQ_PTX (from the awq_gptq_kernels.cu source above) */
static const char RT_AWQ_PTX[] =
    ".version 7.0\n"
    ".target sm_80\n"
    ".address_size 64\n"
    ".visible .entry awq_repack_qweight(\n"
    "  .param .u64 awq_repack_qweight_param_0,\n"
    "  .param .u64 awq_repack_qweight_param_1,\n"
    "  .param .u32 awq_repack_qweight_param_2,\n"
    "  .param .u32 awq_repack_qweight_param_3,\n"
    "  .param .u32 awq_repack_qweight_param_4\n"
    ")\n"
    ".maxntid 256, 1, 1\n"
    "{\n"
    "  .reg .pred   %p<3>;\n"
    "  .reg .b32   %r<187>;\n"
    "  .reg .b64   %rd<39>;\n"
    "  .shared .align 4 .b8 _ZZ18awq_repack_qweightE2sm[4096];\n"
    "  ld.param.u64   %rd1, [awq_repack_qweight_param_0];\n"
    "  ld.param.u64   %rd2, [awq_repack_qweight_param_1];\n"
    "  ld.param.u32   %r14, [awq_repack_qweight_param_2];\n"
    "  ld.param.u32   %r9, [awq_repack_qweight_param_3];\n"
    "  ld.param.u32   %r10, [awq_repack_qweight_param_4];\n"
    "  mov.u32 %r11, %tid.x;\n"
    "  shr.u32   %r2, %r11, 5;\n"
    "  mov.u32 %r12, %ctaid.x;\n"
    "  shl.b32   %r3, %r12, 3;\n"
    "  mov.u32 %r13, %ctaid.y;\n"
    "  and.b32    %r5, %r11, 7;\n"
    "  bfi.b32   %r6, %r12, %r5, 3, 29;\n"
    "  shr.u32   %r7, %r14, 3;\n"
    "  setp.ge.u32   %p1, %r6, %r7;\n"
    "  @%p1 bra   $L__BB0_2;\n"
    "  cvta.to.global.u64   %rd3, %rd1;\n"
    "  shr.u32   %r15, %r11, 3;\n"
    "  mul.wide.u32   %rd4, %r13, 128;\n"
    "  cvt.u64.u32   %rd5, %r15;\n"
    "  add.s64   %rd6, %rd4, %rd5;\n"
    "  cvt.u64.u32   %rd7, %r7;\n"
    "  mul.lo.s64   %rd8, %rd6, %rd7;\n"
    "  cvt.u64.u32   %rd9, %r6;\n"
    "  add.s64   %rd10, %rd8, %rd9;\n"
    "  shl.b64   %rd11, %rd10, 2;\n"
    "  add.s64   %rd12, %rd3, %rd11;\n"
    "  ld.global.nc.u32   %r16, [%rd12];\n"
    "  shl.b32   %r17, %r15, 5;\n"
    "  mov.u32   %r18, _ZZ18awq_repack_qweightE2sm;\n"
    "  add.s32   %r19, %r18, %r17;\n"
    "  shl.b32   %r20, %r5, 2;\n"
    "  add.s32   %r21, %r19, %r20;\n"
    "  st.shared.u32   [%r21], %r16;\n"
    "  add.s32   %r22, %r15, 32;\n"
    "  cvt.u64.u32   %rd13, %r22;\n"
    "  add.s64   %rd14, %rd4, %rd13;\n"
    "  mul.lo.s64   %rd15, %rd14, %rd7;\n"
    "  add.s64   %rd16, %rd15, %rd9;\n"
    "  shl.b64   %rd17, %rd16, 2;\n"
    "  add.s64   %rd18, %rd3, %rd17;\n"
    "  ld.global.nc.u32   %r23, [%rd18];\n"
    "  st.shared.u32   [%r21+1024], %r23;\n"
    "  add.s32   %r24, %r15, 64;\n"
    "  cvt.u64.u32   %rd19, %r24;\n"
    "  add.s64   %rd20, %rd4, %rd19;\n"
    "  mul.lo.s64   %rd21, %rd20, %rd7;\n"
    "  add.s64   %rd22, %rd21, %rd9;\n"
    "  shl.b64   %rd23, %rd22, 2;\n"
    "  add.s64   %rd24, %rd3, %rd23;\n"
    "  ld.global.nc.u32   %r25, [%rd24];\n"
    "  st.shared.u32   [%r21+2048], %r25;\n"
    "  add.s32   %r26, %r15, 96;\n"
    "  cvt.u64.u32   %rd25, %r26;\n"
    "  add.s64   %rd26, %rd4, %rd25;\n"
    "  mul.lo.s64   %rd27, %rd26, %rd7;\n"
    "  add.s64   %rd28, %rd27, %rd9;\n"
    "  shl.b64   %rd29, %rd28, 2;\n"
    "  add.s64   %rd30, %rd3, %rd29;\n"
    "  ld.global.nc.u32   %r27, [%rd30];\n"
    "  st.shared.u32   [%r21+3072], %r27;\n"
    "$L__BB0_2:\n"
    "  bar.sync 0;\n"
    "  add.s32   %r8, %r3, %r2;\n"
    "  setp.ge.u32   %p2, %r8, %r7;\n"
    "  @%p2 bra   $L__BB0_4;\n"
    "  and.b32    %r32, %r11, 31;\n"
    "  shl.b32   %r33, %r11, 2;\n"
    "  and.b32    %r34, %r33, 16;\n"
    "  shr.u32   %r35, %r32, 1;\n"
    "  or.b32    %r36, %r34, %r35;\n"
    "  and.b32    %r37, %r36, 28;\n"
    "  shl.b32   %r38, %r11, 6;\n"
    "  and.b32    %r39, %r38, 192;\n"
    "  mov.u32   %r40, _ZZ18awq_repack_qweightE2sm;\n"
    "  add.s32   %r41, %r40, %r39;\n"
    "  shl.b32   %r42, %r2, 2;\n"
    "  add.s32   %r43, %r41, %r42;\n"
    "  ld.shared.u32   %r44, [%r43];\n"
    "  shr.u32   %r45, %r44, %r37;\n"
    "  and.b32    %r46, %r45, 15;\n"
    "  ld.shared.u32   %r47, [%r43+32];\n"
    "  shr.u32   %r48, %r47, %r37;\n"
    "  and.b32    %r49, %r48, 15;\n"
    "  bfi.b32   %r50, %r49, %r46, 16, 4;\n"
    "  ld.shared.u32   %r51, [%r43+256];\n"
    "  shr.u32   %r52, %r51, %r37;\n"
    "  ld.shared.u32   %r53, [%r43+288];\n"
    "  shr.u32   %r54, %r53, %r37;\n"
    "  shl.b32   %r55, %r52, 4;\n"
    "  and.b32    %r56, %r55, 240;\n"
    "  shl.b32   %r57, %r54, 20;\n"
    "  and.b32    %r58, %r57, 15728640;\n"
    "  or.b32    %r59, %r56, %r50;\n"
    "  or.b32    %r60, %r59, %r58;\n"
    "  ld.shared.u32   %r61, [%r43+512];\n"
    "  shr.u32   %r62, %r61, %r37;\n"
    "  ld.shared.u32   %r63, [%r43+544];\n"
    "  shr.u32   %r64, %r63, %r37;\n"
    "  shl.b32   %r65, %r62, 8;\n"
    "  and.b32    %r66, %r65, 3840;\n"
    "  shl.b32   %r67, %r64, 24;\n"
    "  and.b32    %r68, %r67, 251658240;\n"
    "  or.b32    %r69, %r66, %r60;\n"
    "  or.b32    %r70, %r69, %r68;\n"
    "  ld.shared.u32   %r71, [%r43+768];\n"
    "  shr.u32   %r72, %r71, %r37;\n"
    "  ld.shared.u32   %r73, [%r43+800];\n"
    "  shr.u32   %r74, %r73, %r37;\n"
    "  shl.b32   %r75, %r72, 12;\n"
    "  and.b32    %r76, %r75, 61440;\n"
    "  shl.b32   %r77, %r74, 28;\n"
    "  or.b32    %r78, %r76, %r70;\n"
    "  or.b32    %r28, %r78, %r77;\n"
    "  ld.shared.u32   %r79, [%r43+1024];\n"
    "  shr.u32   %r80, %r79, %r37;\n"
    "  and.b32    %r81, %r80, 15;\n"
    "  ld.shared.u32   %r82, [%r43+1056];\n"
    "  shr.u32   %r83, %r82, %r37;\n"
    "  and.b32    %r84, %r83, 15;\n"
    "  bfi.b32   %r85, %r84, %r81, 16, 4;\n"
    "  ld.shared.u32   %r86, [%r43+1280];\n"
    "  shr.u32   %r87, %r86, %r37;\n"
    "  ld.shared.u32   %r88, [%r43+1312];\n"
    "  shr.u32   %r89, %r88, %r37;\n"
    "  shl.b32   %r90, %r87, 4;\n"
    "  and.b32    %r91, %r90, 240;\n"
    "  shl.b32   %r92, %r89, 20;\n"
    "  and.b32    %r93, %r92, 15728640;\n"
    "  or.b32    %r94, %r91, %r85;\n"
    "  or.b32    %r95, %r94, %r93;\n"
    "  ld.shared.u32   %r96, [%r43+1536];\n"
    "  shr.u32   %r97, %r96, %r37;\n"
    "  ld.shared.u32   %r98, [%r43+1568];\n"
    "  shr.u32   %r99, %r98, %r37;\n"
    "  shl.b32   %r100, %r97, 8;\n"
    "  and.b32    %r101, %r100, 3840;\n"
    "  shl.b32   %r102, %r99, 24;\n"
    "  and.b32    %r103, %r102, 251658240;\n"
    "  or.b32    %r104, %r101, %r95;\n"
    "  or.b32    %r105, %r104, %r103;\n"
    "  ld.shared.u32   %r106, [%r43+1792];\n"
    "  shr.u32   %r107, %r106, %r37;\n"
    "  ld.shared.u32   %r108, [%r43+1824];\n"
    "  shr.u32   %r109, %r108, %r37;\n"
    "  shl.b32   %r110, %r107, 12;\n"
    "  and.b32    %r111, %r110, 61440;\n"
    "  shl.b32   %r112, %r109, 28;\n"
    "  or.b32    %r113, %r111, %r105;\n"
    "  or.b32    %r29, %r113, %r112;\n"
    "  ld.shared.u32   %r114, [%r43+2048];\n"
    "  shr.u32   %r115, %r114, %r37;\n"
    "  and.b32    %r116, %r115, 15;\n"
    "  ld.shared.u32   %r117, [%r43+2080];\n"
    "  shr.u32   %r118, %r117, %r37;\n"
    "  and.b32    %r119, %r118, 15;\n"
    "  bfi.b32   %r120, %r119, %r116, 16, 4;\n"
    "  ld.shared.u32   %r121, [%r43+2304];\n"
    "  shr.u32   %r122, %r121, %r37;\n"
    "  ld.shared.u32   %r123, [%r43+2336];\n"
    "  shr.u32   %r124, %r123, %r37;\n"
    "  shl.b32   %r125, %r122, 4;\n"
    "  and.b32    %r126, %r125, 240;\n"
    "  shl.b32   %r127, %r124, 20;\n"
    "  and.b32    %r128, %r127, 15728640;\n"
    "  or.b32    %r129, %r126, %r120;\n"
    "  or.b32    %r130, %r129, %r128;\n"
    "  ld.shared.u32   %r131, [%r43+2560];\n"
    "  shr.u32   %r132, %r131, %r37;\n"
    "  ld.shared.u32   %r133, [%r43+2592];\n"
    "  shr.u32   %r134, %r133, %r37;\n"
    "  shl.b32   %r135, %r132, 8;\n"
    "  and.b32    %r136, %r135, 3840;\n"
    "  shl.b32   %r137, %r134, 24;\n"
    "  and.b32    %r138, %r137, 251658240;\n"
    "  or.b32    %r139, %r136, %r130;\n"
    "  or.b32    %r140, %r139, %r138;\n"
    "  ld.shared.u32   %r141, [%r43+2816];\n"
    "  shr.u32   %r142, %r141, %r37;\n"
    "  ld.shared.u32   %r143, [%r43+2848];\n"
    "  shr.u32   %r144, %r143, %r37;\n"
    "  shl.b32   %r145, %r142, 12;\n"
    "  and.b32    %r146, %r145, 61440;\n"
    "  shl.b32   %r147, %r144, 28;\n"
    "  or.b32    %r148, %r146, %r140;\n"
    "  or.b32    %r30, %r148, %r147;\n"
    "  ld.shared.u32   %r149, [%r43+3072];\n"
    "  shr.u32   %r150, %r149, %r37;\n"
    "  and.b32    %r151, %r150, 15;\n"
    "  ld.shared.u32   %r152, [%r43+3104];\n"
    "  shr.u32   %r153, %r152, %r37;\n"
    "  and.b32    %r154, %r153, 15;\n"
    "  bfi.b32   %r155, %r154, %r151, 16, 4;\n"
    "  ld.shared.u32   %r156, [%r43+3328];\n"
    "  shr.u32   %r157, %r156, %r37;\n"
    "  ld.shared.u32   %r158, [%r43+3360];\n"
    "  shr.u32   %r159, %r158, %r37;\n"
    "  shl.b32   %r160, %r157, 4;\n"
    "  and.b32    %r161, %r160, 240;\n"
    "  shl.b32   %r162, %r159, 20;\n"
    "  and.b32    %r163, %r162, 15728640;\n"
    "  or.b32    %r164, %r161, %r155;\n"
    "  or.b32    %r165, %r164, %r163;\n"
    "  ld.shared.u32   %r166, [%r43+3584];\n"
    "  shr.u32   %r167, %r166, %r37;\n"
    "  ld.shared.u32   %r168, [%r43+3616];\n"
    "  shr.u32   %r169, %r168, %r37;\n"
    "  shl.b32   %r170, %r167, 8;\n"
    "  and.b32    %r171, %r170, 3840;\n"
    "  shl.b32   %r172, %r169, 24;\n"
    "  and.b32    %r173, %r172, 251658240;\n"
    "  or.b32    %r174, %r171, %r165;\n"
    "  or.b32    %r175, %r174, %r173;\n"
    "  ld.shared.u32   %r176, [%r43+3840];\n"
    "  shr.u32   %r177, %r176, %r37;\n"
    "  ld.shared.u32   %r178, [%r43+3872];\n"
    "  shr.u32   %r179, %r178, %r37;\n"
    "  shl.b32   %r180, %r177, 12;\n"
    "  and.b32    %r181, %r180, 61440;\n"
    "  shl.b32   %r182, %r179, 28;\n"
    "  or.b32    %r183, %r181, %r175;\n"
    "  or.b32    %r31, %r183, %r182;\n"
    "  shr.u32   %r184, %r10, 3;\n"
    "  add.s32   %r185, %r8, %r184;\n"
    "  shr.u32   %r186, %r9, 7;\n"
    "  mul.wide.u32   %rd32, %r185, %r186;\n"
    "  cvt.u64.u32   %rd33, %r13;\n"
    "  add.s64   %rd34, %rd32, %rd33;\n"
    "  shl.b64   %rd35, %rd34, 5;\n"
    "  cvt.u64.u32   %rd36, %r32;\n"
    "  or.b64    %rd37, %rd35, %rd36;\n"
    "  shl.b64   %rd38, %rd37, 4;\n"
    "  add.s64   %rd31, %rd2, %rd38;\n"
    "  st.global.cs.v4.u32 [%rd31], {%r28, %r29, %r30, %r31};\n"
    "$L__BB0_4:\n"
    "  ret;\n"
    "}\n"
    ".visible .entry awq_repack_scales_zeros(\n"
    "  .param .u64 awq_repack_scales_zeros_param_0,\n"
    "  .param .u64 awq_repack_scales_zeros_param_1,\n"
    "  .param .u32 awq_repack_scales_zeros_param_2,\n"
    "  .param .u64 awq_repack_scales_zeros_param_3,\n"
    "  .param .u64 awq_repack_scales_zeros_param_4,\n"
    "  .param .u32 awq_repack_scales_zeros_param_5,\n"
    "  .param .u32 awq_repack_scales_zeros_param_6,\n"
    "  .param .u32 awq_repack_scales_zeros_param_7,\n"
    "  .param .u32 awq_repack_scales_zeros_param_8\n"
    ")\n"
    ".maxntid 256, 1, 1\n"
    "{\n"
    "  .reg .pred   %p<5>;\n"
    "  .reg .b16   %rs<5>;\n"
    "  .reg .f32   %f<8>;\n"
    "  .reg .b32   %r<23>;\n"
    "  .reg .b64   %rd<40>;\n"
    "  ld.param.u64   %rd9, [awq_repack_scales_zeros_param_0];\n"
    "  ld.param.u64   %rd12, [awq_repack_scales_zeros_param_1];\n"
    "  ld.param.u32   %r2, [awq_repack_scales_zeros_param_2];\n"
    "  ld.param.u64   %rd10, [awq_repack_scales_zeros_param_3];\n"
    "  ld.param.u64   %rd11, [awq_repack_scales_zeros_param_4];\n"
    "  ld.param.u32   %r3, [awq_repack_scales_zeros_param_5];\n"
    "  ld.param.u32   %r8, [awq_repack_scales_zeros_param_6];\n"
    "  ld.param.u32   %r4, [awq_repack_scales_zeros_param_7];\n"
    "  ld.param.u32   %r5, [awq_repack_scales_zeros_param_8];\n"
    "  cvta.to.global.u64   %rd1, %rd12;\n"
    "  mov.u32 %r6, %ctaid.x;\n"
    "  mul.wide.u32   %rd13, %r6, 256;\n"
    "  mov.u32 %r7, %tid.x;\n"
    "  cvt.u64.u32   %rd14, %r7;\n"
    "  add.s64   %rd2, %rd13, %rd14;\n"
    "  cvt.u64.u32   %rd3, %r3;\n"
    "  mul.wide.u32   %rd15, %r8, %r3;\n"
    "  setp.ge.u64   %p1, %rd2, %rd15;\n"
    "  @%p1 bra   $L__BB1_10;\n"
    "  and.b64    %rd16, %rd2, -4294967296;\n"
    "  setp.eq.s64   %p2, %rd16, 0;\n"
    "  @%p2 bra   $L__BB1_3;\n"
    "  div.u64   %rd39, %rd2, %rd3;\n"
    "  bra.uni   $L__BB1_4;\n"
    "$L__BB1_3:\n"
    "  cvt.u32.u64   %r9, %rd3;\n"
    "  cvt.u32.u64   %r10, %rd2;\n"
    "  div.u32   %r11, %r10, %r9;\n"
    "  cvt.u64.u32   %rd39, %r11;\n"
    "$L__BB1_4:\n"
    "  and.b64    %rd7, %rd39, 4294967295;\n"
    "  mul.lo.s64   %rd17, %rd7, %rd3;\n"
    "  sub.s64   %rd8, %rd2, %rd17;\n"
    "  shr.u32   %r12, %r3, 3;\n"
    "  cvt.u64.u32   %rd18, %r12;\n"
    "  mul.lo.s64   %rd19, %rd7, %rd18;\n"
    "  shr.u64   %rd20, %rd8, 3;\n"
    "  and.b64    %rd21, %rd20, 536870911;\n"
    "  add.s64   %rd22, %rd21, %rd19;\n"
    "  cvta.to.global.u64   %rd23, %rd9;\n"
    "  shl.b64   %rd24, %rd22, 2;\n"
    "  add.s64   %rd25, %rd23, %rd24;\n"
    "  ld.global.nc.u32   %r1, [%rd25];\n"
    "  setp.eq.s32   %p3, %r2, 0;\n"
    "  @%p3 bra   $L__BB1_8;\n"
    "  shl.b64   %rd26, %rd2, 1;\n"
    "  add.s64   %rd27, %rd1, %rd26;\n"
    "  ld.global.nc.u16   %rs1, [%rd27];\n"
    "  setp.eq.s32   %p4, %r2, 1;\n"
    "  @%p4 bra   $L__BB1_7;\n"
    "  bra.uni   $L__BB1_6;\n"
    "$L__BB1_7:\n"
    "  cvt.u32.u16   %r14, %rs1;\n"
    "  shl.b32   %r13, %r14, 16;\n"
    "  mov.b32 %f7, %r13;\n"
    "  bra.uni   $L__BB1_9;\n"
    "$L__BB1_8:\n"
    "  shl.b64   %rd28, %rd2, 2;\n"
    "  add.s64   %rd29, %rd1, %rd28;\n"
    "  ld.global.nc.f32   %f7, [%rd29];\n"
    "  bra.uni   $L__BB1_9;\n"
    "$L__BB1_6:\n"
    "  cvt.f32.f16 %f7, %rs1;\n"
    "$L__BB1_9:\n"
    "  cvt.u32.u64   %r15, %rd8;\n"
    "  cvt.u64.u32   %rd30, %r4;\n"
    "  mul.lo.s64   %rd31, %rd7, %rd30;\n"
    "  add.s32   %r16, %r15, %r5;\n"
    "  cvt.u64.u32   %rd32, %r16;\n"
    "  add.s64   %rd33, %rd31, %rd32;\n"
    "  cvta.to.global.u64   %rd34, %rd10;\n"
    "  shl.b64   %rd35, %rd33, 2;\n"
    "  add.s64   %rd36, %rd34, %rd35;\n"
    "  st.global.f32   [%rd36], %f7;\n"
    "  shl.b32   %r17, %r15, 1;\n"
    "  and.b32    %r18, %r17, 12;\n"
    "  shl.b32   %r19, %r15, 4;\n"
    "  and.b32    %r20, %r19, 16;\n"
    "  or.b32    %r21, %r20, %r18;\n"
    "  shr.u32   %r22, %r1, %r21;\n"
    "  cvt.u16.u32   %rs3, %r22;\n"
    "  and.b16    %rs4, %rs3, 15;\n"
    "  cvta.to.global.u64   %rd37, %rd11;\n"
    "  add.s64   %rd38, %rd37, %rd33;\n"
    "  st.global.u8   [%rd38], %rs4;\n"
    "$L__BB1_10:\n"
    "  ret;\n"
    "}\n"
    ".visible .entry gptq_repack_qweight(\n"
    "  .param .u64 gptq_repack_qweight_param_0,\n"
    "  .param .u64 gptq_repack_qweight_param_1,\n"
    "  .param .u64 gptq_repack_qweight_param_2,\n"
    "  .param .u32 gptq_repack_qweight_param_3,\n"
    "  .param .u32 gptq_repack_qweight_param_4,\n"
    "  .param .u32 gptq_repack_qweight_param_5\n"
    ")\n"
    ".maxntid 256, 1, 1\n"
    "{\n"
    "  .reg .pred   %p<36>;\n"
    "  .reg .b32   %r<560>;\n"
    "  .reg .b64   %rd<310>;\n"
    "  ld.param.u64   %rd11, [gptq_repack_qweight_param_0];\n"
    "  ld.param.u64   %rd12, [gptq_repack_qweight_param_1];\n"
    "  ld.param.u64   %rd13, [gptq_repack_qweight_param_2];\n"
    "  ld.param.u32   %r128, [gptq_repack_qweight_param_3];\n"
    "  ld.param.u32   %r129, [gptq_repack_qweight_param_4];\n"
    "  ld.param.u32   %r130, [gptq_repack_qweight_param_5];\n"
    "  cvta.to.global.u64   %rd1, %rd11;\n"
    "  cvta.to.global.u64   %rd2, %rd12;\n"
    "  mov.u32 %r131, %tid.x;\n"
    "  shr.u32   %r133, %r131, 5;\n"
    "  and.b32    %r2, %r131, 31;\n"
    "  mov.u32 %r132, %ctaid.x;\n"
    "  mul.wide.u32   %rd14, %r132, 8;\n"
    "  cvt.u64.u32   %rd15, %r133;\n"
    "  add.s64   %rd3, %rd14, %rd15;\n"
    "  shr.u32   %r134, %r128, 3;\n"
    "  shr.u32   %r135, %r129, 7;\n"
    "  cvt.u64.u32   %rd4, %r135;\n"
    "  mul.wide.u32   %rd16, %r135, %r134;\n"
    "  setp.ge.u64   %p1, %rd3, %rd16;\n"
    "  @%p1 bra   $L__BB2_72;\n"
    "  and.b64    %rd17, %rd3, -4294967296;\n"
    "  setp.eq.s64   %p2, %rd17, 0;\n"
    "  @%p2 bra   $L__BB2_3;\n"
    "  div.u64   %rd309, %rd3, %rd4;\n"
    "  bra.uni   $L__BB2_4;\n"
    "$L__BB2_3:\n"
    "  cvt.u32.u64   %r136, %rd4;\n"
    "  cvt.u32.u64   %r137, %rd3;\n"
    "  div.u32   %r138, %r137, %r136;\n"
    "  cvt.u64.u32   %rd309, %r138;\n"
    "$L__BB2_4:\n"
    "  and.b64    %rd18, %rd309, 4294967295;\n"
    "  mul.lo.s64   %rd19, %rd18, %rd4;\n"
    "  sub.s64   %rd8, %rd3, %rd19;\n"
    "  cvt.u32.u64   %r3, %rd8;\n"
    "  and.b32    %r4, %r131, 3;\n"
    "  cvt.u32.u64   %r5, %rd309;\n"
    "  shl.b32   %r139, %r5, 3;\n"
    "  shr.u32   %r140, %r2, 2;\n"
    "  or.b32    %r6, %r139, %r140;\n"
    "  setp.eq.s64   %p3, %rd12, 0;\n"
    "  @%p3 bra   $L__BB2_70;\n"
    "  shl.b32   %r142, %r3, 7;\n"
    "  shl.b32   %r143, %r4, 1;\n"
    "  or.b32    %r7, %r142, %r143;\n"
    "  cvt.u64.u32   %rd9, %r128;\n"
    "  cvt.u64.u32   %rd10, %r6;\n"
    "  mul.wide.u32   %rd20, %r7, 4;\n"
    "  add.s64   %rd21, %rd2, %rd20;\n"
    "  ld.global.nc.u32   %r8, [%rd21+4];\n"
    "  ld.global.nc.u32   %r9, [%rd21];\n"
    "  setp.ge.u32   %p4, %r9, %r129;\n"
    "  mov.u32   %r525, 0;\n"
    "  mov.u32   %r524, %r525;\n"
    "  @%p4 bra   $L__BB2_7;\n"
    "  shr.u32   %r144, %r9, 3;\n"
    "  cvt.u64.u32   %rd22, %r144;\n"
    "  mul.lo.s64   %rd23, %rd22, %rd9;\n"
    "  add.s64   %rd24, %rd23, %rd10;\n"
    "  shl.b64   %rd25, %rd24, 2;\n"
    "  add.s64   %rd26, %rd1, %rd25;\n"
    "  shl.b32   %r145, %r9, 2;\n"
    "  and.b32    %r146, %r145, 28;\n"
    "  ld.global.nc.u32   %r147, [%rd26];\n"
    "  shr.u32   %r148, %r147, %r146;\n"
    "  and.b32    %r524, %r148, 15;\n"
    "$L__BB2_7:\n"
    "  setp.ge.u32   %p5, %r8, %r129;\n"
    "  @%p5 bra   $L__BB2_9;\n"
    "  shr.u32   %r150, %r8, 3;\n"
    "  cvt.u64.u32   %rd27, %r150;\n"
    "  mul.lo.s64   %rd28, %rd27, %rd9;\n"
    "  add.s64   %rd29, %rd28, %rd10;\n"
    "  shl.b64   %rd30, %rd29, 2;\n"
    "  add.s64   %rd31, %rd1, %rd30;\n"
    "  shl.b32   %r151, %r8, 2;\n"
    "  and.b32    %r152, %r151, 28;\n"
    "  ld.global.nc.u32   %r153, [%rd31];\n"
    "  shr.u32   %r154, %r153, %r152;\n"
    "  and.b32    %r525, %r154, 15;\n"
    "$L__BB2_9:\n"
    "  shl.b32   %r156, %r525, 16;\n"
    "  or.b32    %r14, %r524, %r156;\n"
    "  add.s32   %r157, %r7, 8;\n"
    "  mul.wide.u32   %rd32, %r157, 4;\n"
    "  add.s64   %rd33, %rd2, %rd32;\n"
    "  ld.global.nc.u32   %r15, [%rd33+4];\n"
    "  ld.global.nc.u32   %r16, [%rd33];\n"
    "  setp.ge.u32   %p6, %r16, %r129;\n"
    "  mov.u32   %r527, 0;\n"
    "  mov.u32   %r526, %r527;\n"
    "  @%p6 bra   $L__BB2_11;\n"
    "  shr.u32   %r158, %r16, 3;\n"
    "  cvt.u64.u32   %rd34, %r158;\n"
    "  mul.lo.s64   %rd35, %rd34, %rd9;\n"
    "  add.s64   %rd36, %rd35, %rd10;\n"
    "  shl.b64   %rd37, %rd36, 2;\n"
    "  add.s64   %rd38, %rd1, %rd37;\n"
    "  shl.b32   %r159, %r16, 2;\n"
    "  and.b32    %r160, %r159, 28;\n"
    "  ld.global.nc.u32   %r161, [%rd38];\n"
    "  shr.u32   %r162, %r161, %r160;\n"
    "  and.b32    %r526, %r162, 15;\n"
    "$L__BB2_11:\n"
    "  setp.ge.u32   %p7, %r15, %r129;\n"
    "  @%p7 bra   $L__BB2_13;\n"
    "  shr.u32   %r164, %r15, 3;\n"
    "  cvt.u64.u32   %rd39, %r164;\n"
    "  mul.lo.s64   %rd40, %rd39, %rd9;\n"
    "  add.s64   %rd41, %rd40, %rd10;\n"
    "  shl.b64   %rd42, %rd41, 2;\n"
    "  add.s64   %rd43, %rd1, %rd42;\n"
    "  shl.b32   %r165, %r15, 2;\n"
    "  and.b32    %r166, %r165, 28;\n"
    "  ld.global.nc.u32   %r167, [%rd43];\n"
    "  shr.u32   %r168, %r167, %r166;\n"
    "  and.b32    %r527, %r168, 15;\n"
    "$L__BB2_13:\n"
    "  shl.b32   %r170, %r526, 4;\n"
    "  or.b32    %r171, %r170, %r14;\n"
    "  shl.b32   %r172, %r527, 20;\n"
    "  or.b32    %r21, %r171, %r172;\n"
    "  add.s32   %r173, %r7, 16;\n"
    "  mul.wide.u32   %rd44, %r173, 4;\n"
    "  add.s64   %rd45, %rd2, %rd44;\n"
    "  ld.global.nc.u32   %r22, [%rd45+4];\n"
    "  ld.global.nc.u32   %r23, [%rd45];\n"
    "  setp.ge.u32   %p8, %r23, %r129;\n"
    "  mov.u32   %r529, 0;\n"
    "  mov.u32   %r528, %r529;\n"
    "  @%p8 bra   $L__BB2_15;\n"
    "  shr.u32   %r174, %r23, 3;\n"
    "  cvt.u64.u32   %rd46, %r174;\n"
    "  mul.lo.s64   %rd47, %rd46, %rd9;\n"
    "  add.s64   %rd48, %rd47, %rd10;\n"
    "  shl.b64   %rd49, %rd48, 2;\n"
    "  add.s64   %rd50, %rd1, %rd49;\n"
    "  shl.b32   %r175, %r23, 2;\n"
    "  and.b32    %r176, %r175, 28;\n"
    "  ld.global.nc.u32   %r177, [%rd50];\n"
    "  shr.u32   %r178, %r177, %r176;\n"
    "  and.b32    %r528, %r178, 15;\n"
    "$L__BB2_15:\n"
    "  setp.ge.u32   %p9, %r22, %r129;\n"
    "  @%p9 bra   $L__BB2_17;\n"
    "  shr.u32   %r180, %r22, 3;\n"
    "  cvt.u64.u32   %rd51, %r180;\n"
    "  mul.lo.s64   %rd52, %rd51, %rd9;\n"
    "  add.s64   %rd53, %rd52, %rd10;\n"
    "  shl.b64   %rd54, %rd53, 2;\n"
    "  add.s64   %rd55, %rd1, %rd54;\n"
    "  shl.b32   %r181, %r22, 2;\n"
    "  and.b32    %r182, %r181, 28;\n"
    "  ld.global.nc.u32   %r183, [%rd55];\n"
    "  shr.u32   %r184, %r183, %r182;\n"
    "  and.b32    %r529, %r184, 15;\n"
    "$L__BB2_17:\n"
    "  shl.b32   %r186, %r528, 8;\n"
    "  or.b32    %r187, %r186, %r21;\n"
    "  shl.b32   %r188, %r529, 24;\n"
    "  or.b32    %r28, %r187, %r188;\n"
    "  add.s32   %r189, %r7, 24;\n"
    "  mul.wide.u32   %rd56, %r189, 4;\n"
    "  add.s64   %rd57, %rd2, %rd56;\n"
    "  ld.global.nc.u32   %r29, [%rd57+4];\n"
    "  ld.global.nc.u32   %r30, [%rd57];\n"
    "  setp.ge.u32   %p10, %r30, %r129;\n"
    "  mov.u32   %r531, 0;\n"
    "  mov.u32   %r530, %r531;\n"
    "  @%p10 bra   $L__BB2_19;\n"
    "  shr.u32   %r190, %r30, 3;\n"
    "  cvt.u64.u32   %rd58, %r190;\n"
    "  mul.lo.s64   %rd59, %rd58, %rd9;\n"
    "  add.s64   %rd60, %rd59, %rd10;\n"
    "  shl.b64   %rd61, %rd60, 2;\n"
    "  add.s64   %rd62, %rd1, %rd61;\n"
    "  shl.b32   %r191, %r30, 2;\n"
    "  and.b32    %r192, %r191, 28;\n"
    "  ld.global.nc.u32   %r193, [%rd62];\n"
    "  shr.u32   %r194, %r193, %r192;\n"
    "  and.b32    %r530, %r194, 15;\n"
    "$L__BB2_19:\n"
    "  setp.ge.u32   %p11, %r29, %r129;\n"
    "  @%p11 bra   $L__BB2_21;\n"
    "  shr.u32   %r196, %r29, 3;\n"
    "  cvt.u64.u32   %rd63, %r196;\n"
    "  mul.lo.s64   %rd64, %rd63, %rd9;\n"
    "  add.s64   %rd65, %rd64, %rd10;\n"
    "  shl.b64   %rd66, %rd65, 2;\n"
    "  add.s64   %rd67, %rd1, %rd66;\n"
    "  shl.b32   %r197, %r29, 2;\n"
    "  and.b32    %r198, %r197, 28;\n"
    "  ld.global.nc.u32   %r199, [%rd67];\n"
    "  shr.u32   %r200, %r199, %r198;\n"
    "  and.b32    %r531, %r200, 15;\n"
    "$L__BB2_21:\n"
    "  shl.b32   %r202, %r530, 12;\n"
    "  or.b32    %r203, %r202, %r28;\n"
    "  shl.b32   %r204, %r531, 28;\n"
    "  or.b32    %r559, %r203, %r204;\n"
    "  add.s32   %r205, %r7, 32;\n"
    "  mul.wide.u32   %rd68, %r205, 4;\n"
    "  add.s64   %rd69, %rd2, %rd68;\n"
    "  ld.global.nc.u32   %r36, [%rd69+4];\n"
    "  ld.global.nc.u32   %r37, [%rd69];\n"
    "  setp.ge.u32   %p12, %r37, %r129;\n"
    "  mov.u32   %r533, 0;\n"
    "  mov.u32   %r532, %r533;\n"
    "  @%p12 bra   $L__BB2_23;\n"
    "  shr.u32   %r206, %r37, 3;\n"
    "  cvt.u64.u32   %rd70, %r206;\n"
    "  mul.lo.s64   %rd71, %rd70, %rd9;\n"
    "  add.s64   %rd72, %rd71, %rd10;\n"
    "  shl.b64   %rd73, %rd72, 2;\n"
    "  add.s64   %rd74, %rd1, %rd73;\n"
    "  shl.b32   %r207, %r37, 2;\n"
    "  and.b32    %r208, %r207, 28;\n"
    "  ld.global.nc.u32   %r209, [%rd74];\n"
    "  shr.u32   %r210, %r209, %r208;\n"
    "  and.b32    %r532, %r210, 15;\n"
    "$L__BB2_23:\n"
    "  setp.ge.u32   %p13, %r36, %r129;\n"
    "  @%p13 bra   $L__BB2_25;\n"
    "  shr.u32   %r212, %r36, 3;\n"
    "  cvt.u64.u32   %rd75, %r212;\n"
    "  mul.lo.s64   %rd76, %rd75, %rd9;\n"
    "  add.s64   %rd77, %rd76, %rd10;\n"
    "  shl.b64   %rd78, %rd77, 2;\n"
    "  add.s64   %rd79, %rd1, %rd78;\n"
    "  shl.b32   %r213, %r36, 2;\n"
    "  and.b32    %r214, %r213, 28;\n"
    "  ld.global.nc.u32   %r215, [%rd79];\n"
    "  shr.u32   %r216, %r215, %r214;\n"
    "  and.b32    %r533, %r216, 15;\n"
    "$L__BB2_25:\n"
    "  shl.b32   %r218, %r533, 16;\n"
    "  or.b32    %r42, %r532, %r218;\n"
    "  add.s32   %r219, %r7, 40;\n"
    "  mul.wide.u32   %rd80, %r219, 4;\n"
    "  add.s64   %rd81, %rd2, %rd80;\n"
    "  ld.global.nc.u32   %r43, [%rd81+4];\n"
    "  ld.global.nc.u32   %r44, [%rd81];\n"
    "  setp.ge.u32   %p14, %r44, %r129;\n"
    "  mov.u32   %r535, 0;\n"
    "  mov.u32   %r534, %r535;\n"
    "  @%p14 bra   $L__BB2_27;\n"
    "  shr.u32   %r220, %r44, 3;\n"
    "  cvt.u64.u32   %rd82, %r220;\n"
    "  mul.lo.s64   %rd83, %rd82, %rd9;\n"
    "  add.s64   %rd84, %rd83, %rd10;\n"
    "  shl.b64   %rd85, %rd84, 2;\n"
    "  add.s64   %rd86, %rd1, %rd85;\n"
    "  shl.b32   %r221, %r44, 2;\n"
    "  and.b32    %r222, %r221, 28;\n"
    "  ld.global.nc.u32   %r223, [%rd86];\n"
    "  shr.u32   %r224, %r223, %r222;\n"
    "  and.b32    %r534, %r224, 15;\n"
    "$L__BB2_27:\n"
    "  setp.ge.u32   %p15, %r43, %r129;\n"
    "  @%p15 bra   $L__BB2_29;\n"
    "  shr.u32   %r226, %r43, 3;\n"
    "  cvt.u64.u32   %rd87, %r226;\n"
    "  mul.lo.s64   %rd88, %rd87, %rd9;\n"
    "  add.s64   %rd89, %rd88, %rd10;\n"
    "  shl.b64   %rd90, %rd89, 2;\n"
    "  add.s64   %rd91, %rd1, %rd90;\n"
    "  shl.b32   %r227, %r43, 2;\n"
    "  and.b32    %r228, %r227, 28;\n"
    "  ld.global.nc.u32   %r229, [%rd91];\n"
    "  shr.u32   %r230, %r229, %r228;\n"
    "  and.b32    %r535, %r230, 15;\n"
    "$L__BB2_29:\n"
    "  shl.b32   %r232, %r534, 4;\n"
    "  or.b32    %r233, %r232, %r42;\n"
    "  shl.b32   %r234, %r535, 20;\n"
    "  or.b32    %r49, %r233, %r234;\n"
    "  add.s32   %r235, %r7, 48;\n"
    "  mul.wide.u32   %rd93, %r235, 4;\n"
    "  add.s64   %rd94, %rd2, %rd93;\n"
    "  ld.global.nc.u32   %r50, [%rd94+4];\n"
    "  ld.global.nc.u32   %r51, [%rd94];\n"
    "  setp.ge.u32   %p16, %r51, %r129;\n"
    "  mov.u32   %r537, 0;\n"
    "  mov.u32   %r536, %r537;\n"
    "  @%p16 bra   $L__BB2_31;\n"
    "  shr.u32   %r236, %r51, 3;\n"
    "  cvt.u64.u32   %rd95, %r236;\n"
    "  mul.lo.s64   %rd96, %rd95, %rd9;\n"
    "  add.s64   %rd97, %rd96, %rd10;\n"
    "  shl.b64   %rd98, %rd97, 2;\n"
    "  add.s64   %rd99, %rd1, %rd98;\n"
    "  shl.b32   %r237, %r51, 2;\n"
    "  and.b32    %r238, %r237, 28;\n"
    "  ld.global.nc.u32   %r239, [%rd99];\n"
    "  shr.u32   %r240, %r239, %r238;\n"
    "  and.b32    %r536, %r240, 15;\n"
    "$L__BB2_31:\n"
    "  setp.ge.u32   %p17, %r50, %r129;\n"
    "  @%p17 bra   $L__BB2_33;\n"
    "  shr.u32   %r242, %r50, 3;\n"
    "  cvt.u64.u32   %rd100, %r242;\n"
    "  mul.lo.s64   %rd101, %rd100, %rd9;\n"
    "  add.s64   %rd102, %rd101, %rd10;\n"
    "  shl.b64   %rd103, %rd102, 2;\n"
    "  add.s64   %rd104, %rd1, %rd103;\n"
    "  shl.b32   %r243, %r50, 2;\n"
    "  and.b32    %r244, %r243, 28;\n"
    "  ld.global.nc.u32   %r245, [%rd104];\n"
    "  shr.u32   %r246, %r245, %r244;\n"
    "  and.b32    %r537, %r246, 15;\n"
    "$L__BB2_33:\n"
    "  shl.b32   %r248, %r536, 8;\n"
    "  or.b32    %r249, %r248, %r49;\n"
    "  shl.b32   %r250, %r537, 24;\n"
    "  or.b32    %r56, %r249, %r250;\n"
    "  add.s32   %r251, %r7, 56;\n"
    "  mul.wide.u32   %rd106, %r251, 4;\n"
    "  add.s64   %rd107, %rd2, %rd106;\n"
    "  ld.global.nc.u32   %r57, [%rd107+4];\n"
    "  ld.global.nc.u32   %r58, [%rd107];\n"
    "  setp.ge.u32   %p18, %r58, %r129;\n"
    "  mov.u32   %r539, 0;\n"
    "  mov.u32   %r538, %r539;\n"
    "  @%p18 bra   $L__BB2_35;\n"
    "  shr.u32   %r252, %r58, 3;\n"
    "  cvt.u64.u32   %rd108, %r252;\n"
    "  mul.lo.s64   %rd109, %rd108, %rd9;\n"
    "  add.s64   %rd110, %rd109, %rd10;\n"
    "  shl.b64   %rd111, %rd110, 2;\n"
    "  add.s64   %rd112, %rd1, %rd111;\n"
    "  shl.b32   %r253, %r58, 2;\n"
    "  and.b32    %r254, %r253, 28;\n"
    "  ld.global.nc.u32   %r255, [%rd112];\n"
    "  shr.u32   %r256, %r255, %r254;\n"
    "  and.b32    %r538, %r256, 15;\n"
    "$L__BB2_35:\n"
    "  setp.ge.u32   %p19, %r57, %r129;\n"
    "  @%p19 bra   $L__BB2_37;\n"
    "  shr.u32   %r258, %r57, 3;\n"
    "  cvt.u64.u32   %rd113, %r258;\n"
    "  mul.lo.s64   %rd114, %rd113, %rd9;\n"
    "  add.s64   %rd115, %rd114, %rd10;\n"
    "  shl.b64   %rd116, %rd115, 2;\n"
    "  add.s64   %rd117, %rd1, %rd116;\n"
    "  shl.b32   %r259, %r57, 2;\n"
    "  and.b32    %r260, %r259, 28;\n"
    "  ld.global.nc.u32   %r261, [%rd117];\n"
    "  shr.u32   %r262, %r261, %r260;\n"
    "  and.b32    %r539, %r262, 15;\n"
    "$L__BB2_37:\n"
    "  shl.b32   %r264, %r538, 12;\n"
    "  or.b32    %r265, %r264, %r56;\n"
    "  shl.b32   %r266, %r539, 28;\n"
    "  or.b32    %r558, %r265, %r266;\n"
    "  add.s32   %r267, %r7, 64;\n"
    "  mul.wide.u32   %rd119, %r267, 4;\n"
    "  add.s64   %rd120, %rd2, %rd119;\n"
    "  ld.global.nc.u32   %r64, [%rd120+4];\n"
    "  ld.global.nc.u32   %r65, [%rd120];\n"
    "  setp.ge.u32   %p20, %r65, %r129;\n"
    "  mov.u32   %r541, 0;\n"
    "  mov.u32   %r540, %r541;\n"
    "  @%p20 bra   $L__BB2_39;\n"
    "  shr.u32   %r268, %r65, 3;\n"
    "  cvt.u64.u32   %rd121, %r268;\n"
    "  mul.lo.s64   %rd122, %rd121, %rd9;\n"
    "  add.s64   %rd123, %rd122, %rd10;\n"
    "  shl.b64   %rd124, %rd123, 2;\n"
    "  add.s64   %rd125, %rd1, %rd124;\n"
    "  shl.b32   %r269, %r65, 2;\n"
    "  and.b32    %r270, %r269, 28;\n"
    "  ld.global.nc.u32   %r271, [%rd125];\n"
    "  shr.u32   %r272, %r271, %r270;\n"
    "  and.b32    %r540, %r272, 15;\n"
    "$L__BB2_39:\n"
    "  setp.ge.u32   %p21, %r64, %r129;\n"
    "  @%p21 bra   $L__BB2_41;\n"
    "  shr.u32   %r274, %r64, 3;\n"
    "  cvt.u64.u32   %rd126, %r274;\n"
    "  mul.lo.s64   %rd127, %rd126, %rd9;\n"
    "  add.s64   %rd128, %rd127, %rd10;\n"
    "  shl.b64   %rd129, %rd128, 2;\n"
    "  add.s64   %rd130, %rd1, %rd129;\n"
    "  shl.b32   %r275, %r64, 2;\n"
    "  and.b32    %r276, %r275, 28;\n"
    "  ld.global.nc.u32   %r277, [%rd130];\n"
    "  shr.u32   %r278, %r277, %r276;\n"
    "  shl.b32   %r279, %r278, 16;\n"
    "  and.b32    %r541, %r279, 983040;\n"
    "$L__BB2_41:\n"
    "  or.b32    %r70, %r540, %r541;\n"
    "  add.s32   %r281, %r7, 72;\n"
    "  mul.wide.u32   %rd132, %r281, 4;\n"
    "  add.s64   %rd133, %rd2, %rd132;\n"
    "  ld.global.nc.u32   %r71, [%rd133+4];\n"
    "  ld.global.nc.u32   %r72, [%rd133];\n"
    "  setp.ge.u32   %p22, %r72, %r129;\n"
    "  mov.u32   %r543, 0;\n"
    "  mov.u32   %r542, %r543;\n"
    "  @%p22 bra   $L__BB2_43;\n"
    "  shr.u32   %r282, %r72, 3;\n"
    "  cvt.u64.u32   %rd134, %r282;\n"
    "  mul.lo.s64   %rd135, %rd134, %rd9;\n"
    "  add.s64   %rd136, %rd135, %rd10;\n"
    "  shl.b64   %rd138, %rd136, 2;\n"
    "  add.s64   %rd139, %rd1, %rd138;\n"
    "  shl.b32   %r283, %r72, 2;\n"
    "  and.b32    %r284, %r283, 28;\n"
    "  ld.global.nc.u32   %r285, [%rd139];\n"
    "  shr.u32   %r286, %r285, %r284;\n"
    "  shl.b32   %r287, %r286, 4;\n"
    "  and.b32    %r542, %r287, 240;\n"
    "$L__BB2_43:\n"
    "  setp.ge.u32   %p23, %r71, %r129;\n"
    "  @%p23 bra   $L__BB2_45;\n"
    "  shr.u32   %r289, %r71, 3;\n"
    "  cvt.u64.u32   %rd140, %r289;\n"
    "  mul.lo.s64   %rd141, %rd140, %rd9;\n"
    "  add.s64   %rd142, %rd141, %rd10;\n"
    "  shl.b64   %rd144, %rd142, 2;\n"
    "  add.s64   %rd145, %rd1, %rd144;\n"
    "  shl.b32   %r290, %r71, 2;\n"
    "  and.b32    %r291, %r290, 28;\n"
    "  ld.global.nc.u32   %r292, [%rd145];\n"
    "  shr.u32   %r293, %r292, %r291;\n"
    "  shl.b32   %r294, %r293, 20;\n"
    "  and.b32    %r543, %r294, 15728640;\n"
    "$L__BB2_45:\n"
    "  or.b32    %r296, %r542, %r70;\n"
    "  or.b32    %r77, %r296, %r543;\n"
    "  add.s32   %r297, %r7, 80;\n"
    "  mul.wide.u32   %rd147, %r297, 4;\n"
    "  add.s64   %rd148, %rd2, %rd147;\n"
    "  ld.global.nc.u32   %r78, [%rd148+4];\n"
    "  ld.global.nc.u32   %r79, [%rd148];\n"
    "  setp.ge.u32   %p24, %r79, %r129;\n"
    "  mov.u32   %r545, 0;\n"
    "  mov.u32   %r544, %r545;\n"
    "  @%p24 bra   $L__BB2_47;\n"
    "  shr.u32   %r298, %r79, 3;\n"
    "  cvt.u64.u32   %rd149, %r298;\n"
    "  mul.lo.s64   %rd150, %rd149, %rd9;\n"
    "  add.s64   %rd151, %rd150, %rd10;\n"
    "  shl.b64   %rd153, %rd151, 2;\n"
    "  add.s64   %rd154, %rd1, %rd153;\n"
    "  shl.b32   %r299, %r79, 2;\n"
    "  and.b32    %r300, %r299, 28;\n"
    "  ld.global.nc.u32   %r301, [%rd154];\n"
    "  shr.u32   %r302, %r301, %r300;\n"
    "  shl.b32   %r303, %r302, 8;\n"
    "  and.b32    %r544, %r303, 3840;\n"
    "$L__BB2_47:\n"
    "  setp.ge.u32   %p25, %r78, %r129;\n"
    "  @%p25 bra   $L__BB2_49;\n"
    "  shr.u32   %r305, %r78, 3;\n"
    "  cvt.u64.u32   %rd155, %r305;\n"
    "  mul.lo.s64   %rd156, %rd155, %rd9;\n"
    "  add.s64   %rd157, %rd156, %rd10;\n"
    "  shl.b64   %rd159, %rd157, 2;\n"
    "  add.s64   %rd160, %rd1, %rd159;\n"
    "  shl.b32   %r306, %r78, 2;\n"
    "  and.b32    %r307, %r306, 28;\n"
    "  ld.global.nc.u32   %r308, [%rd160];\n"
    "  shr.u32   %r309, %r308, %r307;\n"
    "  shl.b32   %r310, %r309, 24;\n"
    "  and.b32    %r545, %r310, 251658240;\n"
    "$L__BB2_49:\n"
    "  or.b32    %r312, %r544, %r77;\n"
    "  or.b32    %r84, %r312, %r545;\n"
    "  add.s32   %r313, %r7, 88;\n"
    "  mul.wide.u32   %rd162, %r313, 4;\n"
    "  add.s64   %rd163, %rd2, %rd162;\n"
    "  ld.global.nc.u32   %r85, [%rd163+4];\n"
    "  ld.global.nc.u32   %r86, [%rd163];\n"
    "  setp.ge.u32   %p26, %r86, %r129;\n"
    "  mov.u32   %r547, 0;\n"
    "  mov.u32   %r546, %r547;\n"
    "  @%p26 bra   $L__BB2_51;\n"
    "  shr.u32   %r314, %r86, 3;\n"
    "  cvt.u64.u32   %rd164, %r314;\n"
    "  mul.lo.s64   %rd165, %rd164, %rd9;\n"
    "  add.s64   %rd166, %rd165, %rd10;\n"
    "  shl.b64   %rd168, %rd166, 2;\n"
    "  add.s64   %rd169, %rd1, %rd168;\n"
    "  shl.b32   %r315, %r86, 2;\n"
    "  and.b32    %r316, %r315, 28;\n"
    "  ld.global.nc.u32   %r317, [%rd169];\n"
    "  shr.u32   %r318, %r317, %r316;\n"
    "  shl.b32   %r319, %r318, 12;\n"
    "  and.b32    %r546, %r319, 61440;\n"
    "$L__BB2_51:\n"
    "  setp.ge.u32   %p27, %r85, %r129;\n"
    "  @%p27 bra   $L__BB2_53;\n"
    "  shr.u32   %r321, %r85, 3;\n"
    "  cvt.u64.u32   %rd170, %r321;\n"
    "  mul.lo.s64   %rd171, %rd170, %rd9;\n"
    "  add.s64   %rd172, %rd171, %rd10;\n"
    "  shl.b64   %rd174, %rd172, 2;\n"
    "  add.s64   %rd175, %rd1, %rd174;\n"
    "  shl.b32   %r322, %r85, 2;\n"
    "  and.b32    %r323, %r322, 28;\n"
    "  ld.global.nc.u32   %r324, [%rd175];\n"
    "  shr.u32   %r325, %r324, %r323;\n"
    "  shl.b32   %r547, %r325, 28;\n"
    "$L__BB2_53:\n"
    "  or.b32    %r327, %r546, %r84;\n"
    "  or.b32    %r557, %r327, %r547;\n"
    "  add.s32   %r328, %r7, 96;\n"
    "  mul.wide.u32   %rd177, %r328, 4;\n"
    "  add.s64   %rd178, %rd2, %rd177;\n"
    "  ld.global.nc.u32   %r92, [%rd178+4];\n"
    "  ld.global.nc.u32   %r93, [%rd178];\n"
    "  setp.ge.u32   %p28, %r93, %r129;\n"
    "  mov.u32   %r549, 0;\n"
    "  mov.u32   %r548, %r549;\n"
    "  @%p28 bra   $L__BB2_55;\n"
    "  shr.u32   %r329, %r93, 3;\n"
    "  cvt.u64.u32   %rd179, %r329;\n"
    "  mul.lo.s64   %rd180, %rd179, %rd9;\n"
    "  add.s64   %rd181, %rd180, %rd10;\n"
    "  shl.b64   %rd183, %rd181, 2;\n"
    "  add.s64   %rd184, %rd1, %rd183;\n"
    "  shl.b32   %r330, %r93, 2;\n"
    "  and.b32    %r331, %r330, 28;\n"
    "  ld.global.nc.u32   %r332, [%rd184];\n"
    "  shr.u32   %r333, %r332, %r331;\n"
    "  and.b32    %r548, %r333, 15;\n"
    "$L__BB2_55:\n"
    "  setp.ge.u32   %p29, %r92, %r129;\n"
    "  @%p29 bra   $L__BB2_57;\n"
    "  shr.u32   %r335, %r92, 3;\n"
    "  cvt.u64.u32   %rd185, %r335;\n"
    "  mul.lo.s64   %rd186, %rd185, %rd9;\n"
    "  add.s64   %rd187, %rd186, %rd10;\n"
    "  shl.b64   %rd189, %rd187, 2;\n"
    "  add.s64   %rd190, %rd1, %rd189;\n"
    "  shl.b32   %r336, %r92, 2;\n"
    "  and.b32    %r337, %r336, 28;\n"
    "  ld.global.nc.u32   %r338, [%rd190];\n"
    "  shr.u32   %r339, %r338, %r337;\n"
    "  shl.b32   %r340, %r339, 16;\n"
    "  and.b32    %r549, %r340, 983040;\n"
    "$L__BB2_57:\n"
    "  or.b32    %r98, %r548, %r549;\n"
    "  add.s32   %r342, %r7, 104;\n"
    "  mul.wide.u32   %rd192, %r342, 4;\n"
    "  add.s64   %rd193, %rd2, %rd192;\n"
    "  ld.global.nc.u32   %r99, [%rd193+4];\n"
    "  ld.global.nc.u32   %r100, [%rd193];\n"
    "  setp.ge.u32   %p30, %r100, %r129;\n"
    "  mov.u32   %r551, 0;\n"
    "  mov.u32   %r550, %r551;\n"
    "  @%p30 bra   $L__BB2_59;\n"
    "  shr.u32   %r343, %r100, 3;\n"
    "  cvt.u64.u32   %rd194, %r343;\n"
    "  mul.lo.s64   %rd195, %rd194, %rd9;\n"
    "  add.s64   %rd196, %rd195, %rd10;\n"
    "  shl.b64   %rd198, %rd196, 2;\n"
    "  add.s64   %rd199, %rd1, %rd198;\n"
    "  shl.b32   %r344, %r100, 2;\n"
    "  and.b32    %r345, %r344, 28;\n"
    "  ld.global.nc.u32   %r346, [%rd199];\n"
    "  shr.u32   %r347, %r346, %r345;\n"
    "  shl.b32   %r348, %r347, 4;\n"
    "  and.b32    %r550, %r348, 240;\n"
    "$L__BB2_59:\n"
    "  setp.ge.u32   %p31, %r99, %r129;\n"
    "  @%p31 bra   $L__BB2_61;\n"
    "  shr.u32   %r350, %r99, 3;\n"
    "  cvt.u64.u32   %rd200, %r350;\n"
    "  mul.lo.s64   %rd201, %rd200, %rd9;\n"
    "  add.s64   %rd202, %rd201, %rd10;\n"
    "  shl.b64   %rd204, %rd202, 2;\n"
    "  add.s64   %rd205, %rd1, %rd204;\n"
    "  shl.b32   %r351, %r99, 2;\n"
    "  and.b32    %r352, %r351, 28;\n"
    "  ld.global.nc.u32   %r353, [%rd205];\n"
    "  shr.u32   %r354, %r353, %r352;\n"
    "  shl.b32   %r355, %r354, 20;\n"
    "  and.b32    %r551, %r355, 15728640;\n"
    "$L__BB2_61:\n"
    "  or.b32    %r357, %r550, %r98;\n"
    "  or.b32    %r105, %r357, %r551;\n"
    "  add.s32   %r358, %r7, 112;\n"
    "  mul.wide.u32   %rd207, %r358, 4;\n"
    "  add.s64   %rd208, %rd2, %rd207;\n"
    "  ld.global.nc.u32   %r106, [%rd208+4];\n"
    "  ld.global.nc.u32   %r107, [%rd208];\n"
    "  setp.ge.u32   %p32, %r107, %r129;\n"
    "  mov.u32   %r553, 0;\n"
    "  mov.u32   %r552, %r553;\n"
    "  @%p32 bra   $L__BB2_63;\n"
    "  shr.u32   %r359, %r107, 3;\n"
    "  cvt.u64.u32   %rd209, %r359;\n"
    "  mul.lo.s64   %rd210, %rd209, %rd9;\n"
    "  add.s64   %rd211, %rd210, %rd10;\n"
    "  shl.b64   %rd213, %rd211, 2;\n"
    "  add.s64   %rd214, %rd1, %rd213;\n"
    "  shl.b32   %r360, %r107, 2;\n"
    "  and.b32    %r361, %r360, 28;\n"
    "  ld.global.nc.u32   %r362, [%rd214];\n"
    "  shr.u32   %r363, %r362, %r361;\n"
    "  shl.b32   %r364, %r363, 8;\n"
    "  and.b32    %r552, %r364, 3840;\n"
    "$L__BB2_63:\n"
    "  setp.ge.u32   %p33, %r106, %r129;\n"
    "  @%p33 bra   $L__BB2_65;\n"
    "  shr.u32   %r366, %r106, 3;\n"
    "  cvt.u64.u32   %rd215, %r366;\n"
    "  mul.lo.s64   %rd216, %rd215, %rd9;\n"
    "  add.s64   %rd217, %rd216, %rd10;\n"
    "  shl.b64   %rd219, %rd217, 2;\n"
    "  add.s64   %rd220, %rd1, %rd219;\n"
    "  shl.b32   %r367, %r106, 2;\n"
    "  and.b32    %r368, %r367, 28;\n"
    "  ld.global.nc.u32   %r369, [%rd220];\n"
    "  shr.u32   %r370, %r369, %r368;\n"
    "  shl.b32   %r371, %r370, 24;\n"
    "  and.b32    %r553, %r371, 251658240;\n"
    "$L__BB2_65:\n"
    "  or.b32    %r373, %r552, %r105;\n"
    "  or.b32    %r112, %r373, %r553;\n"
    "  add.s32   %r374, %r7, 120;\n"
    "  mul.wide.u32   %rd222, %r374, 4;\n"
    "  add.s64   %rd223, %rd2, %rd222;\n"
    "  ld.global.nc.u32   %r113, [%rd223+4];\n"
    "  ld.global.nc.u32   %r114, [%rd223];\n"
    "  setp.ge.u32   %p34, %r114, %r129;\n"
    "  mov.u32   %r555, 0;\n"
    "  mov.u32   %r554, %r555;\n"
    "  @%p34 bra   $L__BB2_67;\n"
    "  shr.u32   %r375, %r114, 3;\n"
    "  cvt.u64.u32   %rd224, %r375;\n"
    "  mul.lo.s64   %rd225, %rd224, %rd9;\n"
    "  add.s64   %rd226, %rd225, %rd10;\n"
    "  shl.b64   %rd228, %rd226, 2;\n"
    "  add.s64   %rd229, %rd1, %rd228;\n"
    "  shl.b32   %r376, %r114, 2;\n"
    "  and.b32    %r377, %r376, 28;\n"
    "  ld.global.nc.u32   %r378, [%rd229];\n"
    "  shr.u32   %r379, %r378, %r377;\n"
    "  shl.b32   %r380, %r379, 12;\n"
    "  and.b32    %r554, %r380, 61440;\n"
    "$L__BB2_67:\n"
    "  setp.ge.u32   %p35, %r113, %r129;\n"
    "  @%p35 bra   $L__BB2_69;\n"
    "  shr.u32   %r382, %r113, 3;\n"
    "  cvt.u64.u32   %rd230, %r382;\n"
    "  mul.lo.s64   %rd231, %rd230, %rd9;\n"
    "  add.s64   %rd232, %rd231, %rd10;\n"
    "  shl.b64   %rd234, %rd232, 2;\n"
    "  add.s64   %rd235, %rd1, %rd234;\n"
    "  shl.b32   %r383, %r113, 2;\n"
    "  and.b32    %r384, %r383, 28;\n"
    "  ld.global.nc.u32   %r385, [%rd235];\n"
    "  shr.u32   %r386, %r385, %r384;\n"
    "  shl.b32   %r555, %r386, 28;\n"
    "$L__BB2_69:\n"
    "  or.b32    %r387, %r554, %r112;\n"
    "  or.b32    %r556, %r387, %r555;\n"
    "  bra.uni   $L__BB2_71;\n"
    "$L__BB2_70:\n"
    "  shl.b32   %r388, %r3, 4;\n"
    "  mul.wide.u32   %rd236, %r388, %r128;\n"
    "  cvt.u64.u32   %rd237, %r6;\n"
    "  add.s64   %rd238, %rd236, %rd237;\n"
    "  shl.b64   %rd239, %rd238, 2;\n"
    "  add.s64   %rd240, %rd1, %rd239;\n"
    "  ld.global.nc.u32   %r389, [%rd240];\n"
    "  shl.b32   %r390, %r4, 3;\n"
    "  shr.u32   %r391, %r389, %r390;\n"
    "  and.b32    %r392, %r391, 240;\n"
    "  and.b32    %r393, %r391, 15;\n"
    "  bfi.b32   %r394, %r392, %r393, 12, 20;\n"
    "  or.b32    %r395, %r388, 1;\n"
    "  mul.wide.u32   %rd241, %r395, %r128;\n"
    "  add.s64   %rd242, %rd241, %rd237;\n"
    "  shl.b64   %rd243, %rd242, 2;\n"
    "  add.s64   %rd244, %rd1, %rd243;\n"
    "  ld.global.nc.u32   %r396, [%rd244];\n"
    "  shr.u32   %r397, %r396, %r390;\n"
    "  shl.b32   %r398, %r397, 4;\n"
    "  and.b32    %r399, %r398, 240;\n"
    "  shl.b32   %r400, %r397, 16;\n"
    "  and.b32    %r401, %r400, 15728640;\n"
    "  or.b32    %r402, %r399, %r394;\n"
    "  or.b32    %r403, %r402, %r401;\n"
    "  or.b32    %r404, %r388, 2;\n"
    "  mul.wide.u32   %rd245, %r404, %r128;\n"
    "  add.s64   %rd246, %rd245, %rd237;\n"
    "  shl.b64   %rd247, %rd246, 2;\n"
    "  add.s64   %rd248, %rd1, %rd247;\n"
    "  ld.global.nc.u32   %r405, [%rd248];\n"
    "  shr.u32   %r406, %r405, %r390;\n"
    "  shl.b32   %r407, %r406, 8;\n"
    "  and.b32    %r408, %r407, 3840;\n"
    "  shl.b32   %r409, %r406, 20;\n"
    "  and.b32    %r410, %r409, 251658240;\n"
    "  or.b32    %r411, %r408, %r403;\n"
    "  or.b32    %r412, %r411, %r410;\n"
    "  or.b32    %r413, %r388, 3;\n"
    "  mul.wide.u32   %rd249, %r413, %r128;\n"
    "  add.s64   %rd250, %rd249, %rd237;\n"
    "  shl.b64   %rd251, %rd250, 2;\n"
    "  add.s64   %rd252, %rd1, %rd251;\n"
    "  ld.global.nc.u32   %r414, [%rd252];\n"
    "  shr.u32   %r415, %r414, %r390;\n"
    "  shl.b32   %r416, %r415, 12;\n"
    "  and.b32    %r417, %r416, 61440;\n"
    "  shl.b32   %r418, %r415, 24;\n"
    "  and.b32    %r419, %r418, -268435456;\n"
    "  or.b32    %r420, %r417, %r412;\n"
    "  or.b32    %r559, %r420, %r419;\n"
    "  or.b32    %r421, %r388, 4;\n"
    "  mul.wide.u32   %rd253, %r421, %r128;\n"
    "  add.s64   %rd254, %rd253, %rd237;\n"
    "  shl.b64   %rd255, %rd254, 2;\n"
    "  add.s64   %rd256, %rd1, %rd255;\n"
    "  ld.global.nc.u32   %r422, [%rd256];\n"
    "  shr.u32   %r423, %r422, %r390;\n"
    "  and.b32    %r424, %r423, 240;\n"
    "  and.b32    %r425, %r423, 15;\n"
    "  bfi.b32   %r426, %r424, %r425, 12, 20;\n"
    "  or.b32    %r427, %r388, 5;\n"
    "  mul.wide.u32   %rd257, %r427, %r128;\n"
    "  add.s64   %rd258, %rd257, %rd237;\n"
    "  shl.b64   %rd259, %rd258, 2;\n"
    "  add.s64   %rd260, %rd1, %rd259;\n"
    "  ld.global.nc.u32   %r428, [%rd260];\n"
    "  shr.u32   %r429, %r428, %r390;\n"
    "  shl.b32   %r430, %r429, 4;\n"
    "  and.b32    %r431, %r430, 240;\n"
    "  shl.b32   %r432, %r429, 16;\n"
    "  and.b32    %r433, %r432, 15728640;\n"
    "  or.b32    %r434, %r431, %r426;\n"
    "  or.b32    %r435, %r434, %r433;\n"
    "  or.b32    %r436, %r388, 6;\n"
    "  mul.wide.u32   %rd261, %r436, %r128;\n"
    "  add.s64   %rd262, %rd261, %rd237;\n"
    "  shl.b64   %rd263, %rd262, 2;\n"
    "  add.s64   %rd264, %rd1, %rd263;\n"
    "  ld.global.nc.u32   %r437, [%rd264];\n"
    "  shr.u32   %r438, %r437, %r390;\n"
    "  shl.b32   %r439, %r438, 8;\n"
    "  and.b32    %r440, %r439, 3840;\n"
    "  shl.b32   %r441, %r438, 20;\n"
    "  and.b32    %r442, %r441, 251658240;\n"
    "  or.b32    %r443, %r440, %r435;\n"
    "  or.b32    %r444, %r443, %r442;\n"
    "  or.b32    %r445, %r388, 7;\n"
    "  mul.wide.u32   %rd265, %r445, %r128;\n"
    "  add.s64   %rd266, %rd265, %rd237;\n"
    "  shl.b64   %rd267, %rd266, 2;\n"
    "  add.s64   %rd268, %rd1, %rd267;\n"
    "  ld.global.nc.u32   %r446, [%rd268];\n"
    "  shr.u32   %r447, %r446, %r390;\n"
    "  shl.b32   %r448, %r447, 12;\n"
    "  and.b32    %r449, %r448, 61440;\n"
    "  shl.b32   %r450, %r447, 24;\n"
    "  and.b32    %r451, %r450, -268435456;\n"
    "  or.b32    %r452, %r449, %r444;\n"
    "  or.b32    %r558, %r452, %r451;\n"
    "  or.b32    %r453, %r388, 8;\n"
    "  mul.wide.u32   %rd269, %r453, %r128;\n"
    "  add.s64   %rd270, %rd269, %rd237;\n"
    "  shl.b64   %rd271, %rd270, 2;\n"
    "  add.s64   %rd272, %rd1, %rd271;\n"
    "  ld.global.nc.u32   %r454, [%rd272];\n"
    "  shr.u32   %r455, %r454, %r390;\n"
    "  and.b32    %r456, %r455, 240;\n"
    "  and.b32    %r457, %r455, 15;\n"
    "  bfi.b32   %r458, %r456, %r457, 12, 20;\n"
    "  or.b32    %r459, %r388, 9;\n"
    "  mul.wide.u32   %rd273, %r459, %r128;\n"
    "  add.s64   %rd274, %rd273, %rd237;\n"
    "  shl.b64   %rd275, %rd274, 2;\n"
    "  add.s64   %rd276, %rd1, %rd275;\n"
    "  ld.global.nc.u32   %r460, [%rd276];\n"
    "  shr.u32   %r461, %r460, %r390;\n"
    "  shl.b32   %r462, %r461, 4;\n"
    "  and.b32    %r463, %r462, 240;\n"
    "  shl.b32   %r464, %r461, 16;\n"
    "  and.b32    %r465, %r464, 15728640;\n"
    "  or.b32    %r466, %r463, %r458;\n"
    "  or.b32    %r467, %r466, %r465;\n"
    "  or.b32    %r468, %r388, 10;\n"
    "  mul.wide.u32   %rd277, %r468, %r128;\n"
    "  add.s64   %rd278, %rd277, %rd237;\n"
    "  shl.b64   %rd279, %rd278, 2;\n"
    "  add.s64   %rd280, %rd1, %rd279;\n"
    "  ld.global.nc.u32   %r469, [%rd280];\n"
    "  shr.u32   %r470, %r469, %r390;\n"
    "  shl.b32   %r471, %r470, 8;\n"
    "  and.b32    %r472, %r471, 3840;\n"
    "  shl.b32   %r473, %r470, 20;\n"
    "  and.b32    %r474, %r473, 251658240;\n"
    "  or.b32    %r475, %r472, %r467;\n"
    "  or.b32    %r476, %r475, %r474;\n"
    "  or.b32    %r477, %r388, 11;\n"
    "  mul.wide.u32   %rd281, %r477, %r128;\n"
    "  add.s64   %rd282, %rd281, %rd237;\n"
    "  shl.b64   %rd283, %rd282, 2;\n"
    "  add.s64   %rd284, %rd1, %rd283;\n"
    "  ld.global.nc.u32   %r478, [%rd284];\n"
    "  shr.u32   %r479, %r478, %r390;\n"
    "  shl.b32   %r480, %r479, 12;\n"
    "  and.b32    %r481, %r480, 61440;\n"
    "  shl.b32   %r482, %r479, 24;\n"
    "  and.b32    %r483, %r482, -268435456;\n"
    "  or.b32    %r484, %r481, %r476;\n"
    "  or.b32    %r557, %r484, %r483;\n"
    "  or.b32    %r485, %r388, 12;\n"
    "  mul.wide.u32   %rd285, %r485, %r128;\n"
    "  add.s64   %rd286, %rd285, %rd237;\n"
    "  shl.b64   %rd287, %rd286, 2;\n"
    "  add.s64   %rd288, %rd1, %rd287;\n"
    "  ld.global.nc.u32   %r486, [%rd288];\n"
    "  shr.u32   %r487, %r486, %r390;\n"
    "  and.b32    %r488, %r487, 240;\n"
    "  and.b32    %r489, %r487, 15;\n"
    "  bfi.b32   %r490, %r488, %r489, 12, 20;\n"
    "  or.b32    %r491, %r388, 13;\n"
    "  mul.wide.u32   %rd289, %r491, %r128;\n"
    "  add.s64   %rd290, %rd289, %rd237;\n"
    "  shl.b64   %rd291, %rd290, 2;\n"
    "  add.s64   %rd292, %rd1, %rd291;\n"
    "  ld.global.nc.u32   %r492, [%rd292];\n"
    "  shr.u32   %r493, %r492, %r390;\n"
    "  shl.b32   %r494, %r493, 4;\n"
    "  and.b32    %r495, %r494, 240;\n"
    "  shl.b32   %r496, %r493, 16;\n"
    "  and.b32    %r497, %r496, 15728640;\n"
    "  or.b32    %r498, %r495, %r490;\n"
    "  or.b32    %r499, %r498, %r497;\n"
    "  or.b32    %r500, %r388, 14;\n"
    "  mul.wide.u32   %rd293, %r500, %r128;\n"
    "  add.s64   %rd294, %rd293, %rd237;\n"
    "  shl.b64   %rd295, %rd294, 2;\n"
    "  add.s64   %rd296, %rd1, %rd295;\n"
    "  ld.global.nc.u32   %r501, [%rd296];\n"
    "  shr.u32   %r502, %r501, %r390;\n"
    "  shl.b32   %r503, %r502, 8;\n"
    "  and.b32    %r504, %r503, 3840;\n"
    "  shl.b32   %r505, %r502, 20;\n"
    "  and.b32    %r506, %r505, 251658240;\n"
    "  or.b32    %r507, %r504, %r499;\n"
    "  or.b32    %r508, %r507, %r506;\n"
    "  or.b32    %r509, %r388, 15;\n"
    "  mul.wide.u32   %rd297, %r509, %r128;\n"
    "  add.s64   %rd298, %rd297, %rd237;\n"
    "  shl.b64   %rd299, %rd298, 2;\n"
    "  add.s64   %rd300, %rd1, %rd299;\n"
    "  ld.global.nc.u32   %r510, [%rd300];\n"
    "  shr.u32   %r511, %r510, %r390;\n"
    "  shl.b32   %r512, %r511, 12;\n"
    "  and.b32    %r513, %r512, 61440;\n"
    "  shl.b32   %r514, %r511, 24;\n"
    "  and.b32    %r515, %r514, -268435456;\n"
    "  or.b32    %r516, %r513, %r508;\n"
    "  or.b32    %r556, %r516, %r515;\n"
    "$L__BB2_71:\n"
    "  shr.u32   %r521, %r130, 3;\n"
    "  add.s32   %r522, %r521, %r5;\n"
    "  mul.wide.u32   %rd302, %r522, %r135;\n"
    "  and.b64    %rd303, %rd8, 4294967295;\n"
    "  add.s64   %rd304, %rd302, %rd303;\n"
    "  shl.b64   %rd305, %rd304, 5;\n"
    "  cvt.u64.u32   %rd306, %r2;\n"
    "  or.b64    %rd307, %rd305, %rd306;\n"
    "  shl.b64   %rd308, %rd307, 4;\n"
    "  add.s64   %rd301, %rd13, %rd308;\n"
    "  st.global.cs.v4.u32 [%rd301], {%r559, %r558, %r557, %r556};\n"
    "$L__BB2_72:\n"
    "  ret;\n"
    "}\n"
    ".visible .entry gptq_repack_scales_zeros(\n"
    "  .param .u64 gptq_repack_scales_zeros_param_0,\n"
    "  .param .u64 gptq_repack_scales_zeros_param_1,\n"
    "  .param .u32 gptq_repack_scales_zeros_param_2,\n"
    "  .param .u64 gptq_repack_scales_zeros_param_3,\n"
    "  .param .u64 gptq_repack_scales_zeros_param_4,\n"
    "  .param .u32 gptq_repack_scales_zeros_param_5,\n"
    "  .param .u32 gptq_repack_scales_zeros_param_6,\n"
    "  .param .u32 gptq_repack_scales_zeros_param_7,\n"
    "  .param .u32 gptq_repack_scales_zeros_param_8,\n"
    "  .param .u32 gptq_repack_scales_zeros_param_9\n"
    ")\n"
    ".maxntid 256, 1, 1\n"
    "{\n"
    "  .reg .pred   %p<5>;\n"
    "  .reg .b16   %rs<3>;\n"
    "  .reg .f32   %f<8>;\n"
    "  .reg .b32   %r<23>;\n"
    "  .reg .b64   %rd<40>;\n"
    "  ld.param.u64   %rd9, [gptq_repack_scales_zeros_param_0];\n"
    "  ld.param.u64   %rd12, [gptq_repack_scales_zeros_param_1];\n"
    "  ld.param.u32   %r2, [gptq_repack_scales_zeros_param_2];\n"
    "  ld.param.u64   %rd10, [gptq_repack_scales_zeros_param_3];\n"
    "  ld.param.u64   %rd11, [gptq_repack_scales_zeros_param_4];\n"
    "  ld.param.u32   %r3, [gptq_repack_scales_zeros_param_5];\n"
    "  ld.param.u32   %r9, [gptq_repack_scales_zeros_param_6];\n"
    "  ld.param.u32   %r4, [gptq_repack_scales_zeros_param_7];\n"
    "  ld.param.u32   %r5, [gptq_repack_scales_zeros_param_8];\n"
    "  ld.param.u32   %r6, [gptq_repack_scales_zeros_param_9];\n"
    "  cvta.to.global.u64   %rd1, %rd12;\n"
    "  mov.u32 %r7, %ctaid.x;\n"
    "  mul.wide.u32   %rd13, %r7, 256;\n"
    "  mov.u32 %r8, %tid.x;\n"
    "  cvt.u64.u32   %rd14, %r8;\n"
    "  add.s64   %rd2, %rd13, %rd14;\n"
    "  cvt.u64.u32   %rd3, %r3;\n"
    "  mul.wide.u32   %rd15, %r9, %r3;\n"
    "  setp.ge.u64   %p1, %rd2, %rd15;\n"
    "  @%p1 bra   $L__BB3_10;\n"
    "  and.b64    %rd16, %rd2, -4294967296;\n"
    "  setp.eq.s64   %p2, %rd16, 0;\n"
    "  @%p2 bra   $L__BB3_3;\n"
    "  div.u64   %rd39, %rd2, %rd3;\n"
    "  bra.uni   $L__BB3_4;\n"
    "$L__BB3_3:\n"
    "  cvt.u32.u64   %r10, %rd3;\n"
    "  cvt.u32.u64   %r11, %rd2;\n"
    "  div.u32   %r12, %r11, %r10;\n"
    "  cvt.u64.u32   %rd39, %r12;\n"
    "$L__BB3_4:\n"
    "  and.b64    %rd7, %rd39, 4294967295;\n"
    "  mul.lo.s64   %rd17, %rd7, %rd3;\n"
    "  sub.s64   %rd8, %rd2, %rd17;\n"
    "  shr.u32   %r13, %r3, 3;\n"
    "  cvt.u64.u32   %rd18, %r13;\n"
    "  mul.lo.s64   %rd19, %rd7, %rd18;\n"
    "  shr.u64   %rd20, %rd8, 3;\n"
    "  and.b64    %rd21, %rd20, 536870911;\n"
    "  add.s64   %rd22, %rd21, %rd19;\n"
    "  cvta.to.global.u64   %rd23, %rd9;\n"
    "  shl.b64   %rd24, %rd22, 2;\n"
    "  add.s64   %rd25, %rd23, %rd24;\n"
    "  ld.global.nc.u32   %r1, [%rd25];\n"
    "  setp.eq.s32   %p3, %r2, 0;\n"
    "  @%p3 bra   $L__BB3_8;\n"
    "  shl.b64   %rd26, %rd2, 1;\n"
    "  add.s64   %rd27, %rd1, %rd26;\n"
    "  ld.global.nc.u16   %rs1, [%rd27];\n"
    "  setp.eq.s32   %p4, %r2, 1;\n"
    "  @%p4 bra   $L__BB3_7;\n"
    "  bra.uni   $L__BB3_6;\n"
    "$L__BB3_7:\n"
    "  cvt.u32.u16   %r15, %rs1;\n"
    "  shl.b32   %r14, %r15, 16;\n"
    "  mov.b32 %f7, %r14;\n"
    "  bra.uni   $L__BB3_9;\n"
    "$L__BB3_8:\n"
    "  shl.b64   %rd28, %rd2, 2;\n"
    "  add.s64   %rd29, %rd1, %rd28;\n"
    "  ld.global.nc.f32   %f7, [%rd29];\n"
    "  bra.uni   $L__BB3_9;\n"
    "$L__BB3_6:\n"
    "  cvt.f32.f16 %f7, %rs1;\n"
    "$L__BB3_9:\n"
    "  cvt.u32.u64   %r16, %rd8;\n"
    "  cvt.u64.u32   %rd30, %r5;\n"
    "  mul.lo.s64   %rd31, %rd7, %rd30;\n"
    "  add.s32   %r17, %r16, %r6;\n"
    "  cvt.u64.u32   %rd32, %r17;\n"
    "  add.s64   %rd33, %rd31, %rd32;\n"
    "  cvta.to.global.u64   %rd34, %rd10;\n"
    "  shl.b64   %rd35, %rd33, 2;\n"
    "  add.s64   %rd36, %rd34, %rd35;\n"
    "  st.global.f32   [%rd36], %f7;\n"
    "  cvta.to.global.u64   %rd37, %rd11;\n"
    "  add.s64   %rd38, %rd37, %rd33;\n"
    "  shl.b32   %r18, %r16, 2;\n"
    "  and.b32    %r19, %r18, 28;\n"
    "  shr.u32   %r20, %r1, %r19;\n"
    "  and.b32    %r21, %r20, 15;\n"
    "  add.s32   %r22, %r21, %r4;\n"
    "  st.global.u8   [%rd38], %r22;\n"
    "$L__BB3_10:\n"
    "  ret;\n"
    "}\n"
    ".visible .entry awq_permute_x(\n"
    "  .param .u64 awq_permute_x_param_0,\n"
    "  .param .u64 awq_permute_x_param_1,\n"
    "  .param .u64 awq_permute_x_param_2,\n"
    "  .param .u32 awq_permute_x_param_3,\n"
    "  .param .u32 awq_permute_x_param_4,\n"
    "  .param .u32 awq_permute_x_param_5\n"
    ")\n"
    ".maxntid 256, 1, 1\n"
    "{\n"
    "  .reg .pred   %p<6>;\n"
    "  .reg .b16   %rs<3>;\n"
    "  .reg .f32   %f<2>;\n"
    "  .reg .b32   %r<11>;\n"
    "  .reg .b64   %rd<33>;\n"
    "  ld.param.u64   %rd13, [awq_permute_x_param_0];\n"
    "  ld.param.u64   %rd11, [awq_permute_x_param_1];\n"
    "  ld.param.u64   %rd12, [awq_permute_x_param_2];\n"
    "  ld.param.u32   %r6, [awq_permute_x_param_3];\n"
    "  ld.param.u32   %r2, [awq_permute_x_param_4];\n"
    "  ld.param.u32   %r3, [awq_permute_x_param_5];\n"
    "  cvta.to.global.u64   %rd1, %rd13;\n"
    "  mov.u32 %r4, %ctaid.x;\n"
    "  mul.wide.u32   %rd14, %r4, 256;\n"
    "  mov.u32 %r5, %tid.x;\n"
    "  cvt.u64.u32   %rd15, %r5;\n"
    "  add.s64   %rd2, %rd14, %rd15;\n"
    "  cvt.u64.u32   %rd3, %r2;\n"
    "  mul.wide.u32   %rd16, %r2, %r6;\n"
    "  setp.ge.u64   %p1, %rd2, %rd16;\n"
    "  @%p1 bra   $L__BB4_11;\n"
    "  and.b64    %rd17, %rd2, -4294967296;\n"
    "  setp.eq.s64   %p2, %rd17, 0;\n"
    "  @%p2 bra   $L__BB4_3;\n"
    "  div.u64   %rd32, %rd2, %rd3;\n"
    "  bra.uni   $L__BB4_4;\n"
    "$L__BB4_3:\n"
    "  cvt.u32.u64   %r7, %rd3;\n"
    "  cvt.u32.u64   %r8, %rd2;\n"
    "  div.u32   %r9, %r8, %r7;\n"
    "  cvt.u64.u32   %rd32, %r9;\n"
    "$L__BB4_4:\n"
    "  cvta.to.global.u64   %rd18, %rd11;\n"
    "  and.b64    %rd19, %rd32, 4294967295;\n"
    "  mul.lo.s64   %rd7, %rd19, %rd3;\n"
    "  sub.s64   %rd20, %rd2, %rd7;\n"
    "  cvta.to.global.u64   %rd21, %rd12;\n"
    "  shl.b64   %rd22, %rd20, 2;\n"
    "  and.b64    %rd23, %rd22, 17179869180;\n"
    "  add.s64   %rd24, %rd21, %rd23;\n"
    "  ld.global.nc.u32   %r1, [%rd24];\n"
    "  setp.lt.u32   %p3, %r1, %r2;\n"
    "  shl.b64   %rd25, %rd2, 2;\n"
    "  add.s64   %rd8, %rd18, %rd25;\n"
    "  shl.b64   %rd26, %rd2, 1;\n"
    "  add.s64   %rd9, %rd18, %rd26;\n"
    "  @%p3 bra   $L__BB4_8;\n"
    "  bra.uni   $L__BB4_5;\n"
    "$L__BB4_8:\n"
    "  cvt.u64.u32   %rd27, %r1;\n"
    "  add.s64   %rd10, %rd7, %rd27;\n"
    "  setp.eq.s32   %p5, %r3, 0;\n"
    "  @%p5 bra   $L__BB4_10;\n"
    "  shl.b64   %rd28, %rd10, 2;\n"
    "  add.s64   %rd29, %rd1, %rd28;\n"
    "  ld.global.nc.f32   %f1, [%rd29];\n"
    "  st.global.f32   [%rd8], %f1;\n"
    "  bra.uni   $L__BB4_11;\n"
    "$L__BB4_5:\n"
    "  setp.eq.s32   %p4, %r3, 0;\n"
    "  @%p4 bra   $L__BB4_7;\n"
    "  mov.u32   %r10, 0;\n"
    "  st.global.u32   [%rd8], %r10;\n"
    "  bra.uni   $L__BB4_11;\n"
    "$L__BB4_10:\n"
    "  shl.b64   %rd30, %rd10, 1;\n"
    "  add.s64   %rd31, %rd1, %rd30;\n"
    "  ld.global.nc.u16   %rs2, [%rd31];\n"
    "  st.global.u16   [%rd9], %rs2;\n"
    "  bra.uni   $L__BB4_11;\n"
    "$L__BB4_7:\n"
    "  mov.u16   %rs1, 0;\n"
    "  st.global.u16   [%rd9], %rs1;\n"
    "$L__BB4_11:\n"
    "  ret;\n"
    "}\n"
    ".visible .entry awq_w4_dequant(\n"
    "  .param .u64 awq_w4_dequant_param_0,\n"
    "  .param .u64 awq_w4_dequant_param_1,\n"
    "  .param .u64 awq_w4_dequant_param_2,\n"
    "  .param .u64 awq_w4_dequant_param_3,\n"
    "  .param .u64 awq_w4_dequant_param_4,\n"
    "  .param .u32 awq_w4_dequant_param_5,\n"
    "  .param .u32 awq_w4_dequant_param_6,\n"
    "  .param .u32 awq_w4_dequant_param_7\n"
    ")\n"
    ".maxntid 256, 1, 1\n"
    "{\n"
    "  .reg .pred   %p<155>;\n"
    "  .reg .b16   %rs<67>;\n"
    "  .reg .f32   %f<405>;\n"
    "  .reg .b32   %r<471>;\n"
    "  .reg .b64   %rd<481>;\n"
    "  .shared .align 16 .b8 _ZZ14awq_w4_dequantE2sm[17408];\n"
    "  ld.param.u64   %rd106, [awq_w4_dequant_param_0];\n"
    "  ld.param.u64   %rd107, [awq_w4_dequant_param_1];\n"
    "  ld.param.u64   %rd108, [awq_w4_dequant_param_2];\n"
    "  ld.param.u64   %rd109, [awq_w4_dequant_param_3];\n"
    "  ld.param.u64   %rd110, [awq_w4_dequant_param_4];\n"
    "  ld.param.u32   %r19, [awq_w4_dequant_param_5];\n"
    "  ld.param.u32   %r20, [awq_w4_dequant_param_6];\n"
    "  ld.param.u32   %r21, [awq_w4_dequant_param_7];\n"
    "  cvta.to.global.u64   %rd1, %rd110;\n"
    "  mov.u32 %r22, %tid.x;\n"
    "  shr.u32   %r2, %r22, 5;\n"
    "  and.b32    %r3, %r22, 31;\n"
    "  shr.u32   %r24, %r19, 3;\n"
    "  shr.u32   %r25, %r20, 7;\n"
    "  cvt.u64.u32   %rd2, %r25;\n"
    "  mul.wide.u32   %rd111, %r25, %r24;\n"
    "  mov.u32 %r23, %ctaid.x;\n"
    "  mul.wide.u32   %rd112, %r23, 8;\n"
    "  cvt.u64.u32   %rd113, %r2;\n"
    "  add.s64   %rd3, %rd112, %rd113;\n"
    "  setp.ge.u64   %p1, %rd3, %rd111;\n"
    "  @%p1 bra   $L__BB5_283;\n"
    "  and.b64    %rd114, %rd3, -4294967296;\n"
    "  setp.eq.s64   %p2, %rd114, 0;\n"
    "  @%p2 bra   $L__BB5_3;\n"
    "  div.u64   %rd480, %rd3, %rd2;\n"
    "  bra.uni   $L__BB5_4;\n"
    "$L__BB5_3:\n"
    "  cvt.u32.u64   %r26, %rd2;\n"
    "  cvt.u32.u64   %r27, %rd3;\n"
    "  div.u32   %r28, %r27, %r26;\n"
    "  cvt.u64.u32   %rd480, %r28;\n"
    "$L__BB5_4:\n"
    "  and.b64    %rd116, %rd480, 4294967295;\n"
    "  mul.lo.s64   %rd117, %rd116, %rd2;\n"
    "  sub.s64   %rd7, %rd3, %rd117;\n"
    "  and.b32    %r4, %r22, 3;\n"
    "  cvt.u32.u64   %r33, %rd480;\n"
    "  shl.b32   %r5, %r33, 3;\n"
    "  shr.u32   %r6, %r3, 2;\n"
    "  or.b32    %r34, %r5, %r6;\n"
    "  and.b64    %rd8, %rd7, 4294967295;\n"
    "  cvt.u64.u32   %rd118, %r19;\n"
    "  mul.lo.s64   %rd119, %rd8, %rd118;\n"
    "  cvt.u64.u32   %rd9, %r34;\n"
    "  add.s64   %rd120, %rd119, %rd9;\n"
    "  cvta.to.global.u64   %rd121, %rd107;\n"
    "  shl.b64   %rd122, %rd120, 2;\n"
    "  add.s64   %rd123, %rd121, %rd122;\n"
    "  ld.global.nc.f32   %f1, [%rd123];\n"
    "  cvta.to.global.u64   %rd124, %rd108;\n"
    "  add.s64   %rd125, %rd124, %rd120;\n"
    "  ld.global.nc.u8   %rs1, [%rd125];\n"
    "  cvt.rn.f32.u16   %f2, %rs1;\n"
    "  cvt.u64.u32   %rd126, %r3;\n"
    "  shl.b64   %rd127, %rd3, 5;\n"
    "  or.b64    %rd128, %rd127, %rd126;\n"
    "  shl.b64   %rd129, %rd128, 4;\n"
    "  add.s64   %rd115, %rd106, %rd129;\n"
    "  ld.global.cs.v4.u32 {%r29, %r30, %r31, %r32}, [%rd115];\n"
    "  setp.eq.s64   %p3, %rd109, 0;\n"
    "  setp.eq.s32   %p4, %r21, 0;\n"
    "  and.pred    %p5, %p3, %p4;\n"
    "  @%p5 bra   $L__BB5_282;\n"
    "  bra.uni   $L__BB5_5;\n"
    "$L__BB5_282:\n"
    "  and.b32    %r385, %r29, 15;\n"
    "  cvt.rn.f32.u32   %f341, %r385;\n"
    "  sub.f32   %f342, %f341, %f2;\n"
    "  mul.f32   %f310, %f1, %f342;\n"
    "  shr.u32   %r386, %r29, 16;\n"
    "  and.b32    %r387, %r386, 15;\n"
    "  cvt.rn.f32.u32   %f343, %r387;\n"
    "  sub.f32   %f344, %f343, %f2;\n"
    "  mul.f32   %f309, %f1, %f344;\n"
    "  cvt.rn.bf16x2.f32 %r353, %f309, %f310;\n"
    "  mov.u32   %r388, _ZZ14awq_w4_dequantE2sm;\n"
    "  mad.lo.s32   %r389, %r2, 2176, %r388;\n"
    "  mad.lo.s32   %r390, %r6, 272, %r389;\n"
    "  shl.b32   %r391, %r4, 2;\n"
    "  add.s32   %r392, %r390, %r391;\n"
    "  st.shared.u32   [%r392], %r353;\n"
    "  shr.u32   %r393, %r29, 4;\n"
    "  and.b32    %r394, %r393, 15;\n"
    "  cvt.rn.f32.u32   %f345, %r394;\n"
    "  sub.f32   %f346, %f345, %f2;\n"
    "  mul.f32   %f312, %f1, %f346;\n"
    "  shr.u32   %r395, %r29, 20;\n"
    "  and.b32    %r396, %r395, 15;\n"
    "  cvt.rn.f32.u32   %f347, %r396;\n"
    "  sub.f32   %f348, %f347, %f2;\n"
    "  mul.f32   %f311, %f1, %f348;\n"
    "  cvt.rn.bf16x2.f32 %r354, %f311, %f312;\n"
    "  st.shared.u32   [%r392+16], %r354;\n"
    "  shr.u32   %r397, %r29, 8;\n"
    "  and.b32    %r398, %r397, 15;\n"
    "  cvt.rn.f32.u32   %f349, %r398;\n"
    "  sub.f32   %f350, %f349, %f2;\n"
    "  mul.f32   %f314, %f1, %f350;\n"
    "  shr.u32   %r399, %r29, 24;\n"
    "  and.b32    %r400, %r399, 15;\n"
    "  cvt.rn.f32.u32   %f351, %r400;\n"
    "  sub.f32   %f352, %f351, %f2;\n"
    "  mul.f32   %f313, %f1, %f352;\n"
    "  cvt.rn.bf16x2.f32 %r355, %f313, %f314;\n"
    "  st.shared.u32   [%r392+32], %r355;\n"
    "  shr.u32   %r401, %r29, 12;\n"
    "  and.b32    %r402, %r401, 15;\n"
    "  cvt.rn.f32.u32   %f353, %r402;\n"
    "  sub.f32   %f354, %f353, %f2;\n"
    "  mul.f32   %f316, %f1, %f354;\n"
    "  shr.u32   %r403, %r29, 28;\n"
    "  cvt.rn.f32.u32   %f355, %r403;\n"
    "  sub.f32   %f356, %f355, %f2;\n"
    "  mul.f32   %f315, %f1, %f356;\n"
    "  cvt.rn.bf16x2.f32 %r356, %f315, %f316;\n"
    "  st.shared.u32   [%r392+48], %r356;\n"
    "  and.b32    %r404, %r30, 15;\n"
    "  cvt.rn.f32.u32   %f357, %r404;\n"
    "  sub.f32   %f358, %f357, %f2;\n"
    "  mul.f32   %f318, %f1, %f358;\n"
    "  shr.u32   %r405, %r30, 16;\n"
    "  and.b32    %r406, %r405, 15;\n"
    "  cvt.rn.f32.u32   %f359, %r406;\n"
    "  sub.f32   %f360, %f359, %f2;\n"
    "  mul.f32   %f317, %f1, %f360;\n"
    "  cvt.rn.bf16x2.f32 %r357, %f317, %f318;\n"
    "  st.shared.u32   [%r392+64], %r357;\n"
    "  shr.u32   %r407, %r30, 4;\n"
    "  and.b32    %r408, %r407, 15;\n"
    "  cvt.rn.f32.u32   %f361, %r408;\n"
    "  sub.f32   %f362, %f361, %f2;\n"
    "  mul.f32   %f320, %f1, %f362;\n"
    "  shr.u32   %r409, %r30, 20;\n"
    "  and.b32    %r410, %r409, 15;\n"
    "  cvt.rn.f32.u32   %f363, %r410;\n"
    "  sub.f32   %f364, %f363, %f2;\n"
    "  mul.f32   %f319, %f1, %f364;\n"
    "  cvt.rn.bf16x2.f32 %r358, %f319, %f320;\n"
    "  st.shared.u32   [%r392+80], %r358;\n"
    "  shr.u32   %r411, %r30, 8;\n"
    "  and.b32    %r412, %r411, 15;\n"
    "  cvt.rn.f32.u32   %f365, %r412;\n"
    "  sub.f32   %f366, %f365, %f2;\n"
    "  mul.f32   %f322, %f1, %f366;\n"
    "  shr.u32   %r413, %r30, 24;\n"
    "  and.b32    %r414, %r413, 15;\n"
    "  cvt.rn.f32.u32   %f367, %r414;\n"
    "  sub.f32   %f368, %f367, %f2;\n"
    "  mul.f32   %f321, %f1, %f368;\n"
    "  cvt.rn.bf16x2.f32 %r359, %f321, %f322;\n"
    "  st.shared.u32   [%r392+96], %r359;\n"
    "  shr.u32   %r415, %r30, 12;\n"
    "  and.b32    %r416, %r415, 15;\n"
    "  cvt.rn.f32.u32   %f369, %r416;\n"
    "  sub.f32   %f370, %f369, %f2;\n"
    "  mul.f32   %f324, %f1, %f370;\n"
    "  shr.u32   %r417, %r30, 28;\n"
    "  cvt.rn.f32.u32   %f371, %r417;\n"
    "  sub.f32   %f372, %f371, %f2;\n"
    "  mul.f32   %f323, %f1, %f372;\n"
    "  cvt.rn.bf16x2.f32 %r360, %f323, %f324;\n"
    "  st.shared.u32   [%r392+112], %r360;\n"
    "  and.b32    %r418, %r31, 15;\n"
    "  cvt.rn.f32.u32   %f373, %r418;\n"
    "  sub.f32   %f374, %f373, %f2;\n"
    "  mul.f32   %f326, %f1, %f374;\n"
    "  shr.u32   %r419, %r31, 16;\n"
    "  and.b32    %r420, %r419, 15;\n"
    "  cvt.rn.f32.u32   %f375, %r420;\n"
    "  sub.f32   %f376, %f375, %f2;\n"
    "  mul.f32   %f325, %f1, %f376;\n"
    "  cvt.rn.bf16x2.f32 %r361, %f325, %f326;\n"
    "  st.shared.u32   [%r392+128], %r361;\n"
    "  shr.u32   %r421, %r31, 4;\n"
    "  and.b32    %r422, %r421, 15;\n"
    "  cvt.rn.f32.u32   %f377, %r422;\n"
    "  sub.f32   %f378, %f377, %f2;\n"
    "  mul.f32   %f328, %f1, %f378;\n"
    "  shr.u32   %r423, %r31, 20;\n"
    "  and.b32    %r424, %r423, 15;\n"
    "  cvt.rn.f32.u32   %f379, %r424;\n"
    "  sub.f32   %f380, %f379, %f2;\n"
    "  mul.f32   %f327, %f1, %f380;\n"
    "  cvt.rn.bf16x2.f32 %r362, %f327, %f328;\n"
    "  st.shared.u32   [%r392+144], %r362;\n"
    "  shr.u32   %r425, %r31, 8;\n"
    "  and.b32    %r426, %r425, 15;\n"
    "  cvt.rn.f32.u32   %f381, %r426;\n"
    "  sub.f32   %f382, %f381, %f2;\n"
    "  mul.f32   %f330, %f1, %f382;\n"
    "  shr.u32   %r427, %r31, 24;\n"
    "  and.b32    %r428, %r427, 15;\n"
    "  cvt.rn.f32.u32   %f383, %r428;\n"
    "  sub.f32   %f384, %f383, %f2;\n"
    "  mul.f32   %f329, %f1, %f384;\n"
    "  cvt.rn.bf16x2.f32 %r363, %f329, %f330;\n"
    "  st.shared.u32   [%r392+160], %r363;\n"
    "  shr.u32   %r429, %r31, 12;\n"
    "  and.b32    %r430, %r429, 15;\n"
    "  cvt.rn.f32.u32   %f385, %r430;\n"
    "  sub.f32   %f386, %f385, %f2;\n"
    "  mul.f32   %f332, %f1, %f386;\n"
    "  shr.u32   %r431, %r31, 28;\n"
    "  cvt.rn.f32.u32   %f387, %r431;\n"
    "  sub.f32   %f388, %f387, %f2;\n"
    "  mul.f32   %f331, %f1, %f388;\n"
    "  cvt.rn.bf16x2.f32 %r364, %f331, %f332;\n"
    "  st.shared.u32   [%r392+176], %r364;\n"
    "  and.b32    %r432, %r32, 15;\n"
    "  cvt.rn.f32.u32   %f389, %r432;\n"
    "  sub.f32   %f390, %f389, %f2;\n"
    "  mul.f32   %f334, %f1, %f390;\n"
    "  shr.u32   %r433, %r32, 16;\n"
    "  and.b32    %r434, %r433, 15;\n"
    "  cvt.rn.f32.u32   %f391, %r434;\n"
    "  sub.f32   %f392, %f391, %f2;\n"
    "  mul.f32   %f333, %f1, %f392;\n"
    "  cvt.rn.bf16x2.f32 %r365, %f333, %f334;\n"
    "  st.shared.u32   [%r392+192], %r365;\n"
    "  shr.u32   %r435, %r32, 4;\n"
    "  and.b32    %r436, %r435, 15;\n"
    "  cvt.rn.f32.u32   %f393, %r436;\n"
    "  sub.f32   %f394, %f393, %f2;\n"
    "  mul.f32   %f336, %f1, %f394;\n"
    "  shr.u32   %r437, %r32, 20;\n"
    "  and.b32    %r438, %r437, 15;\n"
    "  cvt.rn.f32.u32   %f395, %r438;\n"
    "  sub.f32   %f396, %f395, %f2;\n"
    "  mul.f32   %f335, %f1, %f396;\n"
    "  cvt.rn.bf16x2.f32 %r366, %f335, %f336;\n"
    "  st.shared.u32   [%r392+208], %r366;\n"
    "  shr.u32   %r439, %r32, 8;\n"
    "  and.b32    %r440, %r439, 15;\n"
    "  cvt.rn.f32.u32   %f397, %r440;\n"
    "  sub.f32   %f398, %f397, %f2;\n"
    "  mul.f32   %f338, %f1, %f398;\n"
    "  shr.u32   %r441, %r32, 24;\n"
    "  and.b32    %r442, %r441, 15;\n"
    "  cvt.rn.f32.u32   %f399, %r442;\n"
    "  sub.f32   %f400, %f399, %f2;\n"
    "  mul.f32   %f337, %f1, %f400;\n"
    "  cvt.rn.bf16x2.f32 %r367, %f337, %f338;\n"
    "  st.shared.u32   [%r392+224], %r367;\n"
    "  shr.u32   %r443, %r32, 12;\n"
    "  and.b32    %r444, %r443, 15;\n"
    "  cvt.rn.f32.u32   %f401, %r444;\n"
    "  sub.f32   %f402, %f401, %f2;\n"
    "  mul.f32   %f340, %f1, %f402;\n"
    "  shr.u32   %r445, %r32, 28;\n"
    "  cvt.rn.f32.u32   %f403, %r445;\n"
    "  sub.f32   %f404, %f403, %f2;\n"
    "  mul.f32   %f339, %f1, %f404;\n"
    "  cvt.rn.bf16x2.f32 %r368, %f339, %f340;\n"
    "  st.shared.u32   [%r392+240], %r368;\n"
    "  bar.warp.sync -1;\n"
    "  shl.b32   %r446, %r22, 3;\n"
    "  and.b32    %r447, %r446, 56;\n"
    "  shr.u32   %r448, %r3, 3;\n"
    "  add.s32   %r449, %r5, %r448;\n"
    "  mul.wide.u32   %rd471, %r449, %r20;\n"
    "  cvt.u64.u32   %rd472, %r447;\n"
    "  shl.b64   %rd473, %rd8, 7;\n"
    "  or.b64    %rd474, %rd473, %rd472;\n"
    "  add.s64   %rd475, %rd474, %rd471;\n"
    "  shl.b64   %rd476, %rd475, 1;\n"
    "  add.s64   %rd467, %rd110, %rd476;\n"
    "  add.s32   %r450, %r449, 4;\n"
    "  mul.wide.u32   %rd477, %r450, %r20;\n"
    "  add.s64   %rd478, %rd474, %rd477;\n"
    "  shl.b64   %rd479, %rd478, 1;\n"
    "  add.s64   %rd469, %rd110, %rd479;\n"
    "  mad.lo.s32   %r451, %r448, 272, %r389;\n"
    "  shl.b32   %r452, %r22, 4;\n"
    "  and.b32    %r453, %r452, 112;\n"
    "  add.s32   %r454, %r451, %r453;\n"
    "  ld.shared.v4.u32   {%r455, %r456, %r457, %r458}, [%r454];\n"
    "  st.global.cs.v4.u32 [%rd467], {%r455, %r456, %r457, %r458};\n"
    "  add.s64   %rd468, %rd467, 128;\n"
    "  ld.shared.v4.u32   {%r459, %r460, %r461, %r462}, [%r454+128];\n"
    "  st.global.cs.v4.u32 [%rd468], {%r459, %r460, %r461, %r462};\n"
    "  ld.shared.v4.u32   {%r463, %r464, %r465, %r466}, [%r454+1088];\n"
    "  st.global.cs.v4.u32 [%rd469], {%r463, %r464, %r465, %r466};\n"
    "  add.s64   %rd470, %rd469, 128;\n"
    "  ld.shared.v4.u32   {%r467, %r468, %r469, %r470}, [%r454+1216];\n"
    "  st.global.cs.v4.u32 [%rd470], {%r467, %r468, %r469, %r470};\n"
    "$L__BB5_283:\n"
    "  ret;\n"
    "$L__BB5_5:\n"
    "  cvt.u64.u32   %rd130, %r20;\n"
    "  mul.lo.s64   %rd10, %rd9, %rd130;\n"
    "  cvt.u32.u64   %r35, %rd7;\n"
    "  shl.b32   %r36, %r35, 7;\n"
    "  shl.b32   %r37, %r4, 1;\n"
    "  or.b32    %r11, %r36, %r37;\n"
    "  @%p3 bra   $L__BB5_150;\n"
    "  cvta.to.global.u64   %rd131, %rd109;\n"
    "  mul.wide.u32   %rd132, %r11, 4;\n"
    "  add.s64   %rd133, %rd131, %rd132;\n"
    "  ld.global.nc.u32   %r38, [%rd133];\n"
    "  cvt.u64.u32   %rd12, %r38;\n"
    "  ld.global.nc.u32   %r39, [%rd133+4];\n"
    "  cvt.u64.u32   %rd13, %r39;\n"
    "  and.b32    %r40, %r29, 15;\n"
    "  cvt.rn.f32.u32   %f47, %r40;\n"
    "  sub.f32   %f48, %f47, %f2;\n"
    "  mul.f32   %f3, %f1, %f48;\n"
    "  shr.u32   %r41, %r29, 16;\n"
    "  and.b32    %r42, %r41, 15;\n"
    "  cvt.rn.f32.u32   %f49, %r42;\n"
    "  sub.f32   %f50, %f49, %f2;\n"
    "  mul.f32   %f4, %f1, %f50;\n"
    "  @%p4 bra   $L__BB5_11;\n"
    "  cvt.u32.u64   %r43, %rd12;\n"
    "  setp.ge.u32   %p8, %r43, %r20;\n"
    "  @%p8 bra   $L__BB5_9;\n"
    "  add.s64   %rd134, %rd10, %rd12;\n"
    "  shl.b64   %rd135, %rd134, 2;\n"
    "  add.s64   %rd136, %rd1, %rd135;\n"
    "  st.global.f32   [%rd136], %f3;\n"
    "$L__BB5_9:\n"
    "  cvt.u32.u64   %r44, %rd13;\n"
    "  setp.ge.u32   %p9, %r44, %r20;\n"
    "  @%p9 bra   $L__BB5_15;\n"
    "  add.s64   %rd137, %rd10, %rd13;\n"
    "  shl.b64   %rd138, %rd137, 2;\n"
    "  add.s64   %rd139, %rd1, %rd138;\n"
    "  st.global.f32   [%rd139], %f4;\n"
    "  bra.uni   $L__BB5_15;\n"
    "$L__BB5_150:\n"
    "  add.s32   %r12, %r11, 1;\n"
    "  and.b32    %r205, %r29, 15;\n"
    "  cvt.rn.f32.u32   %f143, %r205;\n"
    "  sub.f32   %f144, %f143, %f2;\n"
    "  mul.f32   %f35, %f1, %f144;\n"
    "  shr.u32   %r206, %r29, 16;\n"
    "  and.b32    %r207, %r206, 15;\n"
    "  cvt.rn.f32.u32   %f145, %r207;\n"
    "  sub.f32   %f146, %f145, %f2;\n"
    "  mul.f32   %f36, %f1, %f146;\n"
    "  @%p4 bra   $L__BB5_167;\n"
    "  setp.ge.u32   %p88, %r11, %r20;\n"
    "  cvt.u64.u32   %rd371, %r11;\n"
    "  add.s64   %rd372, %rd10, %rd371;\n"
    "  shl.b64   %rd373, %rd372, 2;\n"
    "  add.s64   %rd74, %rd1, %rd373;\n"
    "  @%p88 bra   $L__BB5_153;\n"
    "  st.global.f32   [%rd74], %f35;\n"
    "$L__BB5_153:\n"
    "  setp.ge.u32   %p89, %r12, %r20;\n"
    "  @%p89 bra   $L__BB5_155;\n"
    "  st.global.f32   [%rd74+4], %f36;\n"
    "$L__BB5_155:\n"
    "  add.s32   %r208, %r11, 8;\n"
    "  setp.ge.u32   %p90, %r208, %r20;\n"
    "  cvt.u64.u32   %rd374, %r208;\n"
    "  add.s64   %rd375, %rd10, %rd374;\n"
    "  shl.b64   %rd376, %rd375, 2;\n"
    "  add.s64   %rd75, %rd1, %rd376;\n"
    "  @%p90 bra   $L__BB5_157;\n"
    "  shr.u32   %r209, %r29, 4;\n"
    "  and.b32    %r210, %r209, 15;\n"
    "  cvt.rn.f32.u32   %f147, %r210;\n"
    "  sub.f32   %f148, %f147, %f2;\n"
    "  mul.f32   %f149, %f1, %f148;\n"
    "  st.global.f32   [%rd75], %f149;\n"
    "$L__BB5_157:\n"
    "  add.s32   %r211, %r11, 9;\n"
    "  setp.ge.u32   %p91, %r211, %r20;\n"
    "  @%p91 bra   $L__BB5_159;\n"
    "  shr.u32   %r212, %r29, 20;\n"
    "  and.b32    %r213, %r212, 15;\n"
    "  cvt.rn.f32.u32   %f150, %r213;\n"
    "  sub.f32   %f151, %f150, %f2;\n"
    "  mul.f32   %f152, %f1, %f151;\n"
    "  st.global.f32   [%rd75+4], %f152;\n"
    "$L__BB5_159:\n"
    "  add.s32   %r214, %r11, 16;\n"
    "  setp.ge.u32   %p92, %r214, %r20;\n"
    "  cvt.u64.u32   %rd377, %r214;\n"
    "  add.s64   %rd378, %rd10, %rd377;\n"
    "  shl.b64   %rd379, %rd378, 2;\n"
    "  add.s64   %rd76, %rd1, %rd379;\n"
    "  @%p92 bra   $L__BB5_161;\n"
    "  shr.u32   %r215, %r29, 8;\n"
    "  and.b32    %r216, %r215, 15;\n"
    "  cvt.rn.f32.u32   %f153, %r216;\n"
    "  sub.f32   %f154, %f153, %f2;\n"
    "  mul.f32   %f155, %f1, %f154;\n"
    "  st.global.f32   [%rd76], %f155;\n"
    "$L__BB5_161:\n"
    "  add.s32   %r217, %r11, 17;\n"
    "  setp.ge.u32   %p93, %r217, %r20;\n"
    "  @%p93 bra   $L__BB5_163;\n"
    "  shr.u32   %r218, %r29, 24;\n"
    "  and.b32    %r219, %r218, 15;\n"
    "  cvt.rn.f32.u32   %f156, %r219;\n"
    "  sub.f32   %f157, %f156, %f2;\n"
    "  mul.f32   %f158, %f1, %f157;\n"
    "  st.global.f32   [%rd76+4], %f158;\n"
    "$L__BB5_163:\n"
    "  add.s32   %r220, %r11, 24;\n"
    "  setp.ge.u32   %p94, %r220, %r20;\n"
    "  cvt.u64.u32   %rd380, %r220;\n"
    "  add.s64   %rd381, %rd10, %rd380;\n"
    "  shl.b64   %rd382, %rd381, 2;\n"
    "  add.s64   %rd77, %rd1, %rd382;\n"
    "  @%p94 bra   $L__BB5_165;\n"
    "  shr.u32   %r221, %r29, 12;\n"
    "  and.b32    %r222, %r221, 15;\n"
    "  cvt.rn.f32.u32   %f159, %r222;\n"
    "  sub.f32   %f160, %f159, %f2;\n"
    "  mul.f32   %f161, %f1, %f160;\n"
    "  st.global.f32   [%rd77], %f161;\n"
    "$L__BB5_165:\n"
    "  add.s32   %r223, %r11, 25;\n"
    "  setp.ge.u32   %p95, %r223, %r20;\n"
    "  @%p95 bra   $L__BB5_183;\n"
    "  shr.u32   %r224, %r29, 28;\n"
    "  cvt.rn.f32.u32   %f162, %r224;\n"
    "  sub.f32   %f163, %f162, %f2;\n"
    "  mul.f32   %f164, %f1, %f163;\n"
    "  st.global.f32   [%rd77+4], %f164;\n"
    "  bra.uni   $L__BB5_183;\n"
    "$L__BB5_11:\n"
    "  cvt.u32.u64   %r45, %rd12;\n"
    "  setp.ge.u32   %p10, %r45, %r20;\n"
    "  @%p10 bra   $L__BB5_13;\n"
    "  cvt.rn.bf16.f32 %rs3, %f3;\n"
    "  add.s64   %rd140, %rd10, %rd12;\n"
    "  shl.b64   %rd141, %rd140, 1;\n"
    "  add.s64   %rd142, %rd1, %rd141;\n"
    "  st.global.u16   [%rd142], %rs3;\n"
    "$L__BB5_13:\n"
    "  cvt.u32.u64   %r46, %rd13;\n"
    "  setp.ge.u32   %p11, %r46, %r20;\n"
    "  @%p11 bra   $L__BB5_15;\n"
    "  cvt.rn.bf16.f32 %rs4, %f4;\n"
    "  add.s64   %rd143, %rd10, %rd13;\n"
    "  shl.b64   %rd144, %rd143, 1;\n"
    "  add.s64   %rd145, %rd1, %rd144;\n"
    "  st.global.u16   [%rd145], %rs4;\n"
    "$L__BB5_15:\n"
    "  add.s32   %r47, %r11, 8;\n"
    "  mul.wide.u32   %rd147, %r47, 4;\n"
    "  add.s64   %rd148, %rd131, %rd147;\n"
    "  ld.global.nc.u32   %r48, [%rd148];\n"
    "  cvt.u64.u32   %rd15, %r48;\n"
    "  ld.global.nc.u32   %r49, [%rd148+4];\n"
    "  cvt.u64.u32   %rd17, %r49;\n"
    "  shr.u32   %r50, %r29, 4;\n"
    "  and.b32    %r51, %r50, 15;\n"
    "  cvt.rn.f32.u32   %f53, %r51;\n"
    "  sub.f32   %f54, %f53, %f2;\n"
    "  mul.f32   %f5, %f1, %f54;\n"
    "  shr.u32   %r52, %r29, 20;\n"
    "  and.b32    %r53, %r52, 15;\n"
    "  cvt.rn.f32.u32   %f55, %r53;\n"
    "  sub.f32   %f56, %f55, %f2;\n"
    "  mul.f32   %f6, %f1, %f56;\n"
    "  @%p4 bra   $L__BB5_20;\n"
    "  cvt.u32.u64   %r54, %rd15;\n"
    "  setp.ge.u32   %p13, %r54, %r20;\n"
    "  @%p13 bra   $L__BB5_18;\n"
    "  add.s64   %rd149, %rd10, %rd15;\n"
    "  shl.b64   %rd150, %rd149, 2;\n"
    "  add.s64   %rd151, %rd1, %rd150;\n"
    "  st.global.f32   [%rd151], %f5;\n"
    "$L__BB5_18:\n"
    "  cvt.u32.u64   %r55, %rd17;\n"
    "  setp.ge.u32   %p14, %r55, %r20;\n"
    "  @%p14 bra   $L__BB5_24;\n"
    "  add.s64   %rd152, %rd10, %rd17;\n"
    "  shl.b64   %rd153, %rd152, 2;\n"
    "  add.s64   %rd154, %rd1, %rd153;\n"
    "  st.global.f32   [%rd154], %f6;\n"
    "  bra.uni   $L__BB5_24;\n"
    "$L__BB5_20:\n"
    "  cvt.u32.u64   %r56, %rd15;\n"
    "  setp.ge.u32   %p15, %r56, %r20;\n"
    "  @%p15 bra   $L__BB5_22;\n"
    "  cvt.rn.bf16.f32 %rs5, %f5;\n"
    "  add.s64   %rd155, %rd10, %rd15;\n"
    "  shl.b64   %rd156, %rd155, 1;\n"
    "  add.s64   %rd157, %rd1, %rd156;\n"
    "  st.global.u16   [%rd157], %rs5;\n"
    "$L__BB5_22:\n"
    "  cvt.u32.u64   %r57, %rd17;\n"
    "  setp.ge.u32   %p16, %r57, %r20;\n"
    "  @%p16 bra   $L__BB5_24;\n"
    "  cvt.rn.bf16.f32 %rs6, %f6;\n"
    "  add.s64   %rd158, %rd10, %rd17;\n"
    "  shl.b64   %rd159, %rd158, 1;\n"
    "  add.s64   %rd160, %rd1, %rd159;\n"
    "  st.global.u16   [%rd160], %rs6;\n"
    "$L__BB5_24:\n"
    "  add.s32   %r58, %r11, 16;\n"
    "  mul.wide.u32   %rd162, %r58, 4;\n"
    "  add.s64   %rd163, %rd131, %rd162;\n"
    "  ld.global.nc.u32   %r59, [%rd163];\n"
    "  cvt.u64.u32   %rd19, %r59;\n"
    "  ld.global.nc.u32   %r60, [%rd163+4];\n"
    "  cvt.u64.u32   %rd21, %r60;\n"
    "  shr.u32   %r61, %r29, 8;\n"
    "  and.b32    %r62, %r61, 15;\n"
    "  cvt.rn.f32.u32   %f59, %r62;\n"
    "  sub.f32   %f60, %f59, %f2;\n"
    "  mul.f32   %f7, %f1, %f60;\n"
    "  shr.u32   %r63, %r29, 24;\n"
    "  and.b32    %r64, %r63, 15;\n"
    "  cvt.rn.f32.u32   %f61, %r64;\n"
    "  sub.f32   %f62, %f61, %f2;\n"
    "  mul.f32   %f8, %f1, %f62;\n"
    "  @%p4 bra   $L__BB5_29;\n"
    "  cvt.u32.u64   %r65, %rd19;\n"
    "  setp.ge.u32   %p18, %r65, %r20;\n"
    "  @%p18 bra   $L__BB5_27;\n"
    "  add.s64   %rd164, %rd10, %rd19;\n"
    "  shl.b64   %rd165, %rd164, 2;\n"
    "  add.s64   %rd166, %rd1, %rd165;\n"
    "  st.global.f32   [%rd166], %f7;\n"
    "$L__BB5_27:\n"
    "  cvt.u32.u64   %r66, %rd21;\n"
    "  setp.ge.u32   %p19, %r66, %r20;\n"
    "  @%p19 bra   $L__BB5_33;\n"
    "  add.s64   %rd167, %rd10, %rd21;\n"
    "  shl.b64   %rd168, %rd167, 2;\n"
    "  add.s64   %rd169, %rd1, %rd168;\n"
    "  st.global.f32   [%rd169], %f8;\n"
    "  bra.uni   $L__BB5_33;\n"
    "$L__BB5_29:\n"
    "  cvt.u32.u64   %r67, %rd19;\n"
    "  setp.ge.u32   %p20, %r67, %r20;\n"
    "  @%p20 bra   $L__BB5_31;\n"
    "  cvt.rn.bf16.f32 %rs7, %f7;\n"
    "  add.s64   %rd170, %rd10, %rd19;\n"
    "  shl.b64   %rd171, %rd170, 1;\n"
    "  add.s64   %rd172, %rd1, %rd171;\n"
    "  st.global.u16   [%rd172], %rs7;\n"
    "$L__BB5_31:\n"
    "  cvt.u32.u64   %r68, %rd21;\n"
    "  setp.ge.u32   %p21, %r68, %r20;\n"
    "  @%p21 bra   $L__BB5_33;\n"
    "  cvt.rn.bf16.f32 %rs8, %f8;\n"
    "  add.s64   %rd173, %rd10, %rd21;\n"
    "  shl.b64   %rd174, %rd173, 1;\n"
    "  add.s64   %rd175, %rd1, %rd174;\n"
    "  st.global.u16   [%rd175], %rs8;\n"
    "$L__BB5_33:\n"
    "  add.s32   %r69, %r11, 24;\n"
    "  mul.wide.u32   %rd177, %r69, 4;\n"
    "  add.s64   %rd178, %rd131, %rd177;\n"
    "  ld.global.nc.u32   %r70, [%rd178];\n"
    "  cvt.u64.u32   %rd23, %r70;\n"
    "  ld.global.nc.u32   %r71, [%rd178+4];\n"
    "  cvt.u64.u32   %rd25, %r71;\n"
    "  shr.u32   %r72, %r29, 12;\n"
    "  and.b32    %r73, %r72, 15;\n"
    "  cvt.rn.f32.u32   %f65, %r73;\n"
    "  sub.f32   %f66, %f65, %f2;\n"
    "  mul.f32   %f9, %f1, %f66;\n"
    "  shr.u32   %r74, %r29, 28;\n"
    "  cvt.rn.f32.u32   %f67, %r74;\n"
    "  sub.f32   %f68, %f67, %f2;\n"
    "  mul.f32   %f10, %f1, %f68;\n"
    "  @%p4 bra   $L__BB5_38;\n"
    "  cvt.u32.u64   %r75, %rd23;\n"
    "  setp.ge.u32   %p23, %r75, %r20;\n"
    "  @%p23 bra   $L__BB5_36;\n"
    "  add.s64   %rd179, %rd10, %rd23;\n"
    "  shl.b64   %rd180, %rd179, 2;\n"
    "  add.s64   %rd181, %rd1, %rd180;\n"
    "  st.global.f32   [%rd181], %f9;\n"
    "$L__BB5_36:\n"
    "  cvt.u32.u64   %r76, %rd25;\n"
    "  setp.ge.u32   %p24, %r76, %r20;\n"
    "  @%p24 bra   $L__BB5_42;\n"
    "  add.s64   %rd182, %rd10, %rd25;\n"
    "  shl.b64   %rd183, %rd182, 2;\n"
    "  add.s64   %rd184, %rd1, %rd183;\n"
    "  st.global.f32   [%rd184], %f10;\n"
    "  bra.uni   $L__BB5_42;\n"
    "$L__BB5_38:\n"
    "  cvt.u32.u64   %r77, %rd23;\n"
    "  setp.ge.u32   %p25, %r77, %r20;\n"
    "  @%p25 bra   $L__BB5_40;\n"
    "  cvt.rn.bf16.f32 %rs9, %f9;\n"
    "  add.s64   %rd185, %rd10, %rd23;\n"
    "  shl.b64   %rd186, %rd185, 1;\n"
    "  add.s64   %rd187, %rd1, %rd186;\n"
    "  st.global.u16   [%rd187], %rs9;\n"
    "$L__BB5_40:\n"
    "  cvt.u32.u64   %r78, %rd25;\n"
    "  setp.ge.u32   %p26, %r78, %r20;\n"
    "  @%p26 bra   $L__BB5_42;\n"
    "  cvt.rn.bf16.f32 %rs10, %f10;\n"
    "  add.s64   %rd188, %rd10, %rd25;\n"
    "  shl.b64   %rd189, %rd188, 1;\n"
    "  add.s64   %rd190, %rd1, %rd189;\n"
    "  st.global.u16   [%rd190], %rs10;\n"
    "$L__BB5_42:\n"
    "  add.s32   %r79, %r11, 32;\n"
    "  mul.wide.u32   %rd192, %r79, 4;\n"
    "  add.s64   %rd193, %rd131, %rd192;\n"
    "  ld.global.nc.u32   %r80, [%rd193];\n"
    "  cvt.u64.u32   %rd27, %r80;\n"
    "  ld.global.nc.u32   %r81, [%rd193+4];\n"
    "  cvt.u64.u32   %rd29, %r81;\n"
    "  and.b32    %r82, %r30, 15;\n"
    "  cvt.rn.f32.u32   %f71, %r82;\n"
    "  sub.f32   %f72, %f71, %f2;\n"
    "  mul.f32   %f11, %f1, %f72;\n"
    "  shr.u32   %r83, %r30, 16;\n"
    "  and.b32    %r84, %r83, 15;\n"
    "  cvt.rn.f32.u32   %f73, %r84;\n"
    "  sub.f32   %f74, %f73, %f2;\n"
    "  mul.f32   %f12, %f1, %f74;\n"
    "  @%p4 bra   $L__BB5_47;\n"
    "  cvt.u32.u64   %r85, %rd27;\n"
    "  setp.ge.u32   %p28, %r85, %r20;\n"
    "  @%p28 bra   $L__BB5_45;\n"
    "  add.s64   %rd194, %rd10, %rd27;\n"
    "  shl.b64   %rd195, %rd194, 2;\n"
    "  add.s64   %rd196, %rd1, %rd195;\n"
    "  st.global.f32   [%rd196], %f11;\n"
    "$L__BB5_45:\n"
    "  cvt.u32.u64   %r86, %rd29;\n"
    "  setp.ge.u32   %p29, %r86, %r20;\n"
    "  @%p29 bra   $L__BB5_51;\n"
    "  add.s64   %rd197, %rd10, %rd29;\n"
    "  shl.b64   %rd198, %rd197, 2;\n"
    "  add.s64   %rd199, %rd1, %rd198;\n"
    "  st.global.f32   [%rd199], %f12;\n"
    "  bra.uni   $L__BB5_51;\n"
    "$L__BB5_47:\n"
    "  cvt.u32.u64   %r87, %rd27;\n"
    "  setp.ge.u32   %p30, %r87, %r20;\n"
    "  @%p30 bra   $L__BB5_49;\n"
    "  cvt.rn.bf16.f32 %rs11, %f11;\n"
    "  add.s64   %rd200, %rd10, %rd27;\n"
    "  shl.b64   %rd201, %rd200, 1;\n"
    "  add.s64   %rd202, %rd1, %rd201;\n"
    "  st.global.u16   [%rd202], %rs11;\n"
    "$L__BB5_49:\n"
    "  cvt.u32.u64   %r88, %rd29;\n"
    "  setp.ge.u32   %p31, %r88, %r20;\n"
    "  @%p31 bra   $L__BB5_51;\n"
    "  cvt.rn.bf16.f32 %rs12, %f12;\n"
    "  add.s64   %rd203, %rd10, %rd29;\n"
    "  shl.b64   %rd204, %rd203, 1;\n"
    "  add.s64   %rd205, %rd1, %rd204;\n"
    "  st.global.u16   [%rd205], %rs12;\n"
    "$L__BB5_51:\n"
    "  add.s32   %r89, %r11, 40;\n"
    "  mul.wide.u32   %rd207, %r89, 4;\n"
    "  add.s64   %rd208, %rd131, %rd207;\n"
    "  ld.global.nc.u32   %r90, [%rd208];\n"
    "  cvt.u64.u32   %rd31, %r90;\n"
    "  ld.global.nc.u32   %r91, [%rd208+4];\n"
    "  cvt.u64.u32   %rd33, %r91;\n"
    "  shr.u32   %r92, %r30, 4;\n"
    "  and.b32    %r93, %r92, 15;\n"
    "  cvt.rn.f32.u32   %f77, %r93;\n"
    "  sub.f32   %f78, %f77, %f2;\n"
    "  mul.f32   %f13, %f1, %f78;\n"
    "  shr.u32   %r94, %r30, 20;\n"
    "  and.b32    %r95, %r94, 15;\n"
    "  cvt.rn.f32.u32   %f79, %r95;\n"
    "  sub.f32   %f80, %f79, %f2;\n"
    "  mul.f32   %f14, %f1, %f80;\n"
    "  @%p4 bra   $L__BB5_56;\n"
    "  cvt.u32.u64   %r96, %rd31;\n"
    "  setp.ge.u32   %p33, %r96, %r20;\n"
    "  @%p33 bra   $L__BB5_54;\n"
    "  add.s64   %rd209, %rd10, %rd31;\n"
    "  shl.b64   %rd210, %rd209, 2;\n"
    "  add.s64   %rd211, %rd1, %rd210;\n"
    "  st.global.f32   [%rd211], %f13;\n"
    "$L__BB5_54:\n"
    "  cvt.u32.u64   %r97, %rd33;\n"
    "  setp.ge.u32   %p34, %r97, %r20;\n"
    "  @%p34 bra   $L__BB5_60;\n"
    "  add.s64   %rd212, %rd10, %rd33;\n"
    "  shl.b64   %rd213, %rd212, 2;\n"
    "  add.s64   %rd214, %rd1, %rd213;\n"
    "  st.global.f32   [%rd214], %f14;\n"
    "  bra.uni   $L__BB5_60;\n"
    "$L__BB5_56:\n"
    "  cvt.u32.u64   %r98, %rd31;\n"
    "  setp.ge.u32   %p35, %r98, %r20;\n"
    "  @%p35 bra   $L__BB5_58;\n"
    "  cvt.rn.bf16.f32 %rs13, %f13;\n"
    "  add.s64   %rd215, %rd10, %rd31;\n"
    "  shl.b64   %rd216, %rd215, 1;\n"
    "  add.s64   %rd217, %rd1, %rd216;\n"
    "  st.global.u16   [%rd217], %rs13;\n"
    "$L__BB5_58:\n"
    "  cvt.u32.u64   %r99, %rd33;\n"
    "  setp.ge.u32   %p36, %r99, %r20;\n"
    "  @%p36 bra   $L__BB5_60;\n"
    "  cvt.rn.bf16.f32 %rs14, %f14;\n"
    "  add.s64   %rd218, %rd10, %rd33;\n"
    "  shl.b64   %rd219, %rd218, 1;\n"
    "  add.s64   %rd220, %rd1, %rd219;\n"
    "  st.global.u16   [%rd220], %rs14;\n"
    "$L__BB5_60:\n"
    "  add.s32   %r100, %r11, 48;\n"
    "  mul.wide.u32   %rd222, %r100, 4;\n"
    "  add.s64   %rd223, %rd131, %rd222;\n"
    "  ld.global.nc.u32   %r101, [%rd223];\n"
    "  cvt.u64.u32   %rd35, %r101;\n"
    "  ld.global.nc.u32   %r102, [%rd223+4];\n"
    "  cvt.u64.u32   %rd37, %r102;\n"
    "  shr.u32   %r103, %r30, 8;\n"
    "  and.b32    %r104, %r103, 15;\n"
    "  cvt.rn.f32.u32   %f83, %r104;\n"
    "  sub.f32   %f84, %f83, %f2;\n"
    "  mul.f32   %f15, %f1, %f84;\n"
    "  shr.u32   %r105, %r30, 24;\n"
    "  and.b32    %r106, %r105, 15;\n"
    "  cvt.rn.f32.u32   %f85, %r106;\n"
    "  sub.f32   %f86, %f85, %f2;\n"
    "  mul.f32   %f16, %f1, %f86;\n"
    "  @%p4 bra   $L__BB5_65;\n"
    "  cvt.u32.u64   %r107, %rd35;\n"
    "  setp.ge.u32   %p38, %r107, %r20;\n"
    "  @%p38 bra   $L__BB5_63;\n"
    "  add.s64   %rd224, %rd10, %rd35;\n"
    "  shl.b64   %rd225, %rd224, 2;\n"
    "  add.s64   %rd226, %rd1, %rd225;\n"
    "  st.global.f32   [%rd226], %f15;\n"
    "$L__BB5_63:\n"
    "  cvt.u32.u64   %r108, %rd37;\n"
    "  setp.ge.u32   %p39, %r108, %r20;\n"
    "  @%p39 bra   $L__BB5_69;\n"
    "  add.s64   %rd227, %rd10, %rd37;\n"
    "  shl.b64   %rd228, %rd227, 2;\n"
    "  add.s64   %rd229, %rd1, %rd228;\n"
    "  st.global.f32   [%rd229], %f16;\n"
    "  bra.uni   $L__BB5_69;\n"
    "$L__BB5_65:\n"
    "  cvt.u32.u64   %r109, %rd35;\n"
    "  setp.ge.u32   %p40, %r109, %r20;\n"
    "  @%p40 bra   $L__BB5_67;\n"
    "  cvt.rn.bf16.f32 %rs15, %f15;\n"
    "  add.s64   %rd230, %rd10, %rd35;\n"
    "  shl.b64   %rd231, %rd230, 1;\n"
    "  add.s64   %rd232, %rd1, %rd231;\n"
    "  st.global.u16   [%rd232], %rs15;\n"
    "$L__BB5_67:\n"
    "  cvt.u32.u64   %r110, %rd37;\n"
    "  setp.ge.u32   %p41, %r110, %r20;\n"
    "  @%p41 bra   $L__BB5_69;\n"
    "  cvt.rn.bf16.f32 %rs16, %f16;\n"
    "  add.s64   %rd233, %rd10, %rd37;\n"
    "  shl.b64   %rd234, %rd233, 1;\n"
    "  add.s64   %rd235, %rd1, %rd234;\n"
    "  st.global.u16   [%rd235], %rs16;\n"
    "$L__BB5_69:\n"
    "  add.s32   %r111, %r11, 56;\n"
    "  mul.wide.u32   %rd237, %r111, 4;\n"
    "  add.s64   %rd238, %rd131, %rd237;\n"
    "  ld.global.nc.u32   %r112, [%rd238];\n"
    "  cvt.u64.u32   %rd39, %r112;\n"
    "  ld.global.nc.u32   %r113, [%rd238+4];\n"
    "  cvt.u64.u32   %rd41, %r113;\n"
    "  shr.u32   %r114, %r30, 12;\n"
    "  and.b32    %r115, %r114, 15;\n"
    "  cvt.rn.f32.u32   %f89, %r115;\n"
    "  sub.f32   %f90, %f89, %f2;\n"
    "  mul.f32   %f17, %f1, %f90;\n"
    "  shr.u32   %r116, %r30, 28;\n"
    "  cvt.rn.f32.u32   %f91, %r116;\n"
    "  sub.f32   %f92, %f91, %f2;\n"
    "  mul.f32   %f18, %f1, %f92;\n"
    "  @%p4 bra   $L__BB5_74;\n"
    "  cvt.u32.u64   %r117, %rd39;\n"
    "  setp.ge.u32   %p43, %r117, %r20;\n"
    "  @%p43 bra   $L__BB5_72;\n"
    "  add.s64   %rd239, %rd10, %rd39;\n"
    "  shl.b64   %rd240, %rd239, 2;\n"
    "  add.s64   %rd241, %rd1, %rd240;\n"
    "  st.global.f32   [%rd241], %f17;\n"
    "$L__BB5_72:\n"
    "  cvt.u32.u64   %r118, %rd41;\n"
    "  setp.ge.u32   %p44, %r118, %r20;\n"
    "  @%p44 bra   $L__BB5_78;\n"
    "  add.s64   %rd242, %rd10, %rd41;\n"
    "  shl.b64   %rd243, %rd242, 2;\n"
    "  add.s64   %rd244, %rd1, %rd243;\n"
    "  st.global.f32   [%rd244], %f18;\n"
    "  bra.uni   $L__BB5_78;\n"
    "$L__BB5_74:\n"
    "  cvt.u32.u64   %r119, %rd39;\n"
    "  setp.ge.u32   %p45, %r119, %r20;\n"
    "  @%p45 bra   $L__BB5_76;\n"
    "  cvt.rn.bf16.f32 %rs17, %f17;\n"
    "  add.s64   %rd245, %rd10, %rd39;\n"
    "  shl.b64   %rd246, %rd245, 1;\n"
    "  add.s64   %rd247, %rd1, %rd246;\n"
    "  st.global.u16   [%rd247], %rs17;\n"
    "$L__BB5_76:\n"
    "  cvt.u32.u64   %r120, %rd41;\n"
    "  setp.ge.u32   %p46, %r120, %r20;\n"
    "  @%p46 bra   $L__BB5_78;\n"
    "  cvt.rn.bf16.f32 %rs18, %f18;\n"
    "  add.s64   %rd248, %rd10, %rd41;\n"
    "  shl.b64   %rd249, %rd248, 1;\n"
    "  add.s64   %rd250, %rd1, %rd249;\n"
    "  st.global.u16   [%rd250], %rs18;\n"
    "$L__BB5_78:\n"
    "  add.s32   %r121, %r11, 64;\n"
    "  mul.wide.u32   %rd252, %r121, 4;\n"
    "  add.s64   %rd253, %rd131, %rd252;\n"
    "  ld.global.nc.u32   %r122, [%rd253];\n"
    "  cvt.u64.u32   %rd43, %r122;\n"
    "  ld.global.nc.u32   %r123, [%rd253+4];\n"
    "  cvt.u64.u32   %rd45, %r123;\n"
    "  and.b32    %r124, %r31, 15;\n"
    "  cvt.rn.f32.u32   %f95, %r124;\n"
    "  sub.f32   %f96, %f95, %f2;\n"
    "  mul.f32   %f19, %f1, %f96;\n"
    "  shr.u32   %r125, %r31, 16;\n"
    "  and.b32    %r126, %r125, 15;\n"
    "  cvt.rn.f32.u32   %f97, %r126;\n"
    "  sub.f32   %f98, %f97, %f2;\n"
    "  mul.f32   %f20, %f1, %f98;\n"
    "  @%p4 bra   $L__BB5_83;\n"
    "  cvt.u32.u64   %r127, %rd43;\n"
    "  setp.ge.u32   %p48, %r127, %r20;\n"
    "  @%p48 bra   $L__BB5_81;\n"
    "  add.s64   %rd254, %rd10, %rd43;\n"
    "  shl.b64   %rd255, %rd254, 2;\n"
    "  add.s64   %rd256, %rd1, %rd255;\n"
    "  st.global.f32   [%rd256], %f19;\n"
    "$L__BB5_81:\n"
    "  cvt.u32.u64   %r128, %rd45;\n"
    "  setp.ge.u32   %p49, %r128, %r20;\n"
    "  @%p49 bra   $L__BB5_87;\n"
    "  add.s64   %rd257, %rd10, %rd45;\n"
    "  shl.b64   %rd258, %rd257, 2;\n"
    "  add.s64   %rd259, %rd1, %rd258;\n"
    "  st.global.f32   [%rd259], %f20;\n"
    "  bra.uni   $L__BB5_87;\n"
    "$L__BB5_83:\n"
    "  cvt.u32.u64   %r129, %rd43;\n"
    "  setp.ge.u32   %p50, %r129, %r20;\n"
    "  @%p50 bra   $L__BB5_85;\n"
    "  cvt.rn.bf16.f32 %rs19, %f19;\n"
    "  add.s64   %rd260, %rd10, %rd43;\n"
    "  shl.b64   %rd261, %rd260, 1;\n"
    "  add.s64   %rd262, %rd1, %rd261;\n"
    "  st.global.u16   [%rd262], %rs19;\n"
    "$L__BB5_85:\n"
    "  cvt.u32.u64   %r130, %rd45;\n"
    "  setp.ge.u32   %p51, %r130, %r20;\n"
    "  @%p51 bra   $L__BB5_87;\n"
    "  cvt.rn.bf16.f32 %rs20, %f20;\n"
    "  add.s64   %rd263, %rd10, %rd45;\n"
    "  shl.b64   %rd264, %rd263, 1;\n"
    "  add.s64   %rd265, %rd1, %rd264;\n"
    "  st.global.u16   [%rd265], %rs20;\n"
    "$L__BB5_87:\n"
    "  add.s32   %r131, %r11, 72;\n"
    "  mul.wide.u32   %rd267, %r131, 4;\n"
    "  add.s64   %rd268, %rd131, %rd267;\n"
    "  ld.global.nc.u32   %r132, [%rd268];\n"
    "  cvt.u64.u32   %rd47, %r132;\n"
    "  ld.global.nc.u32   %r133, [%rd268+4];\n"
    "  cvt.u64.u32   %rd49, %r133;\n"
    "  shr.u32   %r134, %r31, 4;\n"
    "  and.b32    %r135, %r134, 15;\n"
    "  cvt.rn.f32.u32   %f101, %r135;\n"
    "  sub.f32   %f102, %f101, %f2;\n"
    "  mul.f32   %f21, %f1, %f102;\n"
    "  shr.u32   %r136, %r31, 20;\n"
    "  and.b32    %r137, %r136, 15;\n"
    "  cvt.rn.f32.u32   %f103, %r137;\n"
    "  sub.f32   %f104, %f103, %f2;\n"
    "  mul.f32   %f22, %f1, %f104;\n"
    "  @%p4 bra   $L__BB5_92;\n"
    "  cvt.u32.u64   %r138, %rd47;\n"
    "  setp.ge.u32   %p53, %r138, %r20;\n"
    "  @%p53 bra   $L__BB5_90;\n"
    "  add.s64   %rd269, %rd10, %rd47;\n"
    "  shl.b64   %rd270, %rd269, 2;\n"
    "  add.s64   %rd271, %rd1, %rd270;\n"
    "  st.global.f32   [%rd271], %f21;\n"
    "$L__BB5_90:\n"
    "  cvt.u32.u64   %r139, %rd49;\n"
    "  setp.ge.u32   %p54, %r139, %r20;\n"
    "  @%p54 bra   $L__BB5_96;\n"
    "  add.s64   %rd272, %rd10, %rd49;\n"
    "  shl.b64   %rd273, %rd272, 2;\n"
    "  add.s64   %rd274, %rd1, %rd273;\n"
    "  st.global.f32   [%rd274], %f22;\n"
    "  bra.uni   $L__BB5_96;\n"
    "$L__BB5_92:\n"
    "  cvt.u32.u64   %r140, %rd47;\n"
    "  setp.ge.u32   %p55, %r140, %r20;\n"
    "  @%p55 bra   $L__BB5_94;\n"
    "  cvt.rn.bf16.f32 %rs21, %f21;\n"
    "  add.s64   %rd275, %rd10, %rd47;\n"
    "  shl.b64   %rd276, %rd275, 1;\n"
    "  add.s64   %rd277, %rd1, %rd276;\n"
    "  st.global.u16   [%rd277], %rs21;\n"
    "$L__BB5_94:\n"
    "  cvt.u32.u64   %r141, %rd49;\n"
    "  setp.ge.u32   %p56, %r141, %r20;\n"
    "  @%p56 bra   $L__BB5_96;\n"
    "  cvt.rn.bf16.f32 %rs22, %f22;\n"
    "  add.s64   %rd278, %rd10, %rd49;\n"
    "  shl.b64   %rd279, %rd278, 1;\n"
    "  add.s64   %rd280, %rd1, %rd279;\n"
    "  st.global.u16   [%rd280], %rs22;\n"
    "$L__BB5_96:\n"
    "  add.s32   %r142, %r11, 80;\n"
    "  mul.wide.u32   %rd282, %r142, 4;\n"
    "  add.s64   %rd283, %rd131, %rd282;\n"
    "  ld.global.nc.u32   %r143, [%rd283];\n"
    "  cvt.u64.u32   %rd51, %r143;\n"
    "  ld.global.nc.u32   %r144, [%rd283+4];\n"
    "  cvt.u64.u32   %rd53, %r144;\n"
    "  shr.u32   %r145, %r31, 8;\n"
    "  and.b32    %r146, %r145, 15;\n"
    "  cvt.rn.f32.u32   %f107, %r146;\n"
    "  sub.f32   %f108, %f107, %f2;\n"
    "  mul.f32   %f23, %f1, %f108;\n"
    "  shr.u32   %r147, %r31, 24;\n"
    "  and.b32    %r148, %r147, 15;\n"
    "  cvt.rn.f32.u32   %f109, %r148;\n"
    "  sub.f32   %f110, %f109, %f2;\n"
    "  mul.f32   %f24, %f1, %f110;\n"
    "  @%p4 bra   $L__BB5_101;\n"
    "  cvt.u32.u64   %r149, %rd51;\n"
    "  setp.ge.u32   %p58, %r149, %r20;\n"
    "  @%p58 bra   $L__BB5_99;\n"
    "  add.s64   %rd284, %rd10, %rd51;\n"
    "  shl.b64   %rd285, %rd284, 2;\n"
    "  add.s64   %rd286, %rd1, %rd285;\n"
    "  st.global.f32   [%rd286], %f23;\n"
    "$L__BB5_99:\n"
    "  cvt.u32.u64   %r150, %rd53;\n"
    "  setp.ge.u32   %p59, %r150, %r20;\n"
    "  @%p59 bra   $L__BB5_105;\n"
    "  add.s64   %rd287, %rd10, %rd53;\n"
    "  shl.b64   %rd288, %rd287, 2;\n"
    "  add.s64   %rd289, %rd1, %rd288;\n"
    "  st.global.f32   [%rd289], %f24;\n"
    "  bra.uni   $L__BB5_105;\n"
    "$L__BB5_101:\n"
    "  cvt.u32.u64   %r151, %rd51;\n"
    "  setp.ge.u32   %p60, %r151, %r20;\n"
    "  @%p60 bra   $L__BB5_103;\n"
    "  cvt.rn.bf16.f32 %rs23, %f23;\n"
    "  add.s64   %rd290, %rd10, %rd51;\n"
    "  shl.b64   %rd291, %rd290, 1;\n"
    "  add.s64   %rd292, %rd1, %rd291;\n"
    "  st.global.u16   [%rd292], %rs23;\n"
    "$L__BB5_103:\n"
    "  cvt.u32.u64   %r152, %rd53;\n"
    "  setp.ge.u32   %p61, %r152, %r20;\n"
    "  @%p61 bra   $L__BB5_105;\n"
    "  cvt.rn.bf16.f32 %rs24, %f24;\n"
    "  add.s64   %rd293, %rd10, %rd53;\n"
    "  shl.b64   %rd294, %rd293, 1;\n"
    "  add.s64   %rd295, %rd1, %rd294;\n"
    "  st.global.u16   [%rd295], %rs24;\n"
    "$L__BB5_105:\n"
    "  add.s32   %r153, %r11, 88;\n"
    "  mul.wide.u32   %rd297, %r153, 4;\n"
    "  add.s64   %rd298, %rd131, %rd297;\n"
    "  ld.global.nc.u32   %r154, [%rd298];\n"
    "  cvt.u64.u32   %rd55, %r154;\n"
    "  ld.global.nc.u32   %r155, [%rd298+4];\n"
    "  cvt.u64.u32   %rd57, %r155;\n"
    "  shr.u32   %r156, %r31, 12;\n"
    "  and.b32    %r157, %r156, 15;\n"
    "  cvt.rn.f32.u32   %f113, %r157;\n"
    "  sub.f32   %f114, %f113, %f2;\n"
    "  mul.f32   %f25, %f1, %f114;\n"
    "  shr.u32   %r158, %r31, 28;\n"
    "  cvt.rn.f32.u32   %f115, %r158;\n"
    "  sub.f32   %f116, %f115, %f2;\n"
    "  mul.f32   %f26, %f1, %f116;\n"
    "  @%p4 bra   $L__BB5_110;\n"
    "  cvt.u32.u64   %r159, %rd55;\n"
    "  setp.ge.u32   %p63, %r159, %r20;\n"
    "  @%p63 bra   $L__BB5_108;\n"
    "  add.s64   %rd299, %rd10, %rd55;\n"
    "  shl.b64   %rd300, %rd299, 2;\n"
    "  add.s64   %rd301, %rd1, %rd300;\n"
    "  st.global.f32   [%rd301], %f25;\n"
    "$L__BB5_108:\n"
    "  cvt.u32.u64   %r160, %rd57;\n"
    "  setp.ge.u32   %p64, %r160, %r20;\n"
    "  @%p64 bra   $L__BB5_114;\n"
    "  add.s64   %rd302, %rd10, %rd57;\n"
    "  shl.b64   %rd303, %rd302, 2;\n"
    "  add.s64   %rd304, %rd1, %rd303;\n"
    "  st.global.f32   [%rd304], %f26;\n"
    "  bra.uni   $L__BB5_114;\n"
    "$L__BB5_110:\n"
    "  cvt.u32.u64   %r161, %rd55;\n"
    "  setp.ge.u32   %p65, %r161, %r20;\n"
    "  @%p65 bra   $L__BB5_112;\n"
    "  cvt.rn.bf16.f32 %rs25, %f25;\n"
    "  add.s64   %rd305, %rd10, %rd55;\n"
    "  shl.b64   %rd306, %rd305, 1;\n"
    "  add.s64   %rd307, %rd1, %rd306;\n"
    "  st.global.u16   [%rd307], %rs25;\n"
    "$L__BB5_112:\n"
    "  cvt.u32.u64   %r162, %rd57;\n"
    "  setp.ge.u32   %p66, %r162, %r20;\n"
    "  @%p66 bra   $L__BB5_114;\n"
    "  cvt.rn.bf16.f32 %rs26, %f26;\n"
    "  add.s64   %rd308, %rd10, %rd57;\n"
    "  shl.b64   %rd309, %rd308, 1;\n"
    "  add.s64   %rd310, %rd1, %rd309;\n"
    "  st.global.u16   [%rd310], %rs26;\n"
    "$L__BB5_114:\n"
    "  add.s32   %r163, %r11, 96;\n"
    "  mul.wide.u32   %rd312, %r163, 4;\n"
    "  add.s64   %rd313, %rd131, %rd312;\n"
    "  ld.global.nc.u32   %r164, [%rd313];\n"
    "  cvt.u64.u32   %rd59, %r164;\n"
    "  ld.global.nc.u32   %r165, [%rd313+4];\n"
    "  cvt.u64.u32   %rd61, %r165;\n"
    "  and.b32    %r166, %r32, 15;\n"
    "  cvt.rn.f32.u32   %f119, %r166;\n"
    "  sub.f32   %f120, %f119, %f2;\n"
    "  mul.f32   %f27, %f1, %f120;\n"
    "  shr.u32   %r167, %r32, 16;\n"
    "  and.b32    %r168, %r167, 15;\n"
    "  cvt.rn.f32.u32   %f121, %r168;\n"
    "  sub.f32   %f122, %f121, %f2;\n"
    "  mul.f32   %f28, %f1, %f122;\n"
    "  @%p4 bra   $L__BB5_119;\n"
    "  cvt.u32.u64   %r169, %rd59;\n"
    "  setp.ge.u32   %p68, %r169, %r20;\n"
    "  @%p68 bra   $L__BB5_117;\n"
    "  add.s64   %rd314, %rd10, %rd59;\n"
    "  shl.b64   %rd315, %rd314, 2;\n"
    "  add.s64   %rd316, %rd1, %rd315;\n"
    "  st.global.f32   [%rd316], %f27;\n"
    "$L__BB5_117:\n"
    "  cvt.u32.u64   %r170, %rd61;\n"
    "  setp.ge.u32   %p69, %r170, %r20;\n"
    "  @%p69 bra   $L__BB5_123;\n"
    "  add.s64   %rd317, %rd10, %rd61;\n"
    "  shl.b64   %rd318, %rd317, 2;\n"
    "  add.s64   %rd319, %rd1, %rd318;\n"
    "  st.global.f32   [%rd319], %f28;\n"
    "  bra.uni   $L__BB5_123;\n"
    "$L__BB5_119:\n"
    "  cvt.u32.u64   %r171, %rd59;\n"
    "  setp.ge.u32   %p70, %r171, %r20;\n"
    "  @%p70 bra   $L__BB5_121;\n"
    "  cvt.rn.bf16.f32 %rs27, %f27;\n"
    "  add.s64   %rd320, %rd10, %rd59;\n"
    "  shl.b64   %rd321, %rd320, 1;\n"
    "  add.s64   %rd322, %rd1, %rd321;\n"
    "  st.global.u16   [%rd322], %rs27;\n"
    "$L__BB5_121:\n"
    "  cvt.u32.u64   %r172, %rd61;\n"
    "  setp.ge.u32   %p71, %r172, %r20;\n"
    "  @%p71 bra   $L__BB5_123;\n"
    "  cvt.rn.bf16.f32 %rs28, %f28;\n"
    "  add.s64   %rd323, %rd10, %rd61;\n"
    "  shl.b64   %rd324, %rd323, 1;\n"
    "  add.s64   %rd325, %rd1, %rd324;\n"
    "  st.global.u16   [%rd325], %rs28;\n"
    "$L__BB5_123:\n"
    "  add.s32   %r173, %r11, 104;\n"
    "  mul.wide.u32   %rd327, %r173, 4;\n"
    "  add.s64   %rd328, %rd131, %rd327;\n"
    "  ld.global.nc.u32   %r174, [%rd328];\n"
    "  cvt.u64.u32   %rd63, %r174;\n"
    "  ld.global.nc.u32   %r175, [%rd328+4];\n"
    "  cvt.u64.u32   %rd65, %r175;\n"
    "  shr.u32   %r176, %r32, 4;\n"
    "  and.b32    %r177, %r176, 15;\n"
    "  cvt.rn.f32.u32   %f125, %r177;\n"
    "  sub.f32   %f126, %f125, %f2;\n"
    "  mul.f32   %f29, %f1, %f126;\n"
    "  shr.u32   %r178, %r32, 20;\n"
    "  and.b32    %r179, %r178, 15;\n"
    "  cvt.rn.f32.u32   %f127, %r179;\n"
    "  sub.f32   %f128, %f127, %f2;\n"
    "  mul.f32   %f30, %f1, %f128;\n"
    "  @%p4 bra   $L__BB5_128;\n"
    "  cvt.u32.u64   %r180, %rd63;\n"
    "  setp.ge.u32   %p73, %r180, %r20;\n"
    "  @%p73 bra   $L__BB5_126;\n"
    "  add.s64   %rd329, %rd10, %rd63;\n"
    "  shl.b64   %rd330, %rd329, 2;\n"
    "  add.s64   %rd331, %rd1, %rd330;\n"
    "  st.global.f32   [%rd331], %f29;\n"
    "$L__BB5_126:\n"
    "  cvt.u32.u64   %r181, %rd65;\n"
    "  setp.ge.u32   %p74, %r181, %r20;\n"
    "  @%p74 bra   $L__BB5_132;\n"
    "  add.s64   %rd332, %rd10, %rd65;\n"
    "  shl.b64   %rd333, %rd332, 2;\n"
    "  add.s64   %rd334, %rd1, %rd333;\n"
    "  st.global.f32   [%rd334], %f30;\n"
    "  bra.uni   $L__BB5_132;\n"
    "$L__BB5_128:\n"
    "  cvt.u32.u64   %r182, %rd63;\n"
    "  setp.ge.u32   %p75, %r182, %r20;\n"
    "  @%p75 bra   $L__BB5_130;\n"
    "  cvt.rn.bf16.f32 %rs29, %f29;\n"
    "  add.s64   %rd335, %rd10, %rd63;\n"
    "  shl.b64   %rd336, %rd335, 1;\n"
    "  add.s64   %rd337, %rd1, %rd336;\n"
    "  st.global.u16   [%rd337], %rs29;\n"
    "$L__BB5_130:\n"
    "  cvt.u32.u64   %r183, %rd65;\n"
    "  setp.ge.u32   %p76, %r183, %r20;\n"
    "  @%p76 bra   $L__BB5_132;\n"
    "  cvt.rn.bf16.f32 %rs30, %f30;\n"
    "  add.s64   %rd338, %rd10, %rd65;\n"
    "  shl.b64   %rd339, %rd338, 1;\n"
    "  add.s64   %rd340, %rd1, %rd339;\n"
    "  st.global.u16   [%rd340], %rs30;\n"
    "$L__BB5_132:\n"
    "  add.s32   %r184, %r11, 112;\n"
    "  mul.wide.u32   %rd342, %r184, 4;\n"
    "  add.s64   %rd343, %rd131, %rd342;\n"
    "  ld.global.nc.u32   %r185, [%rd343];\n"
    "  cvt.u64.u32   %rd67, %r185;\n"
    "  ld.global.nc.u32   %r186, [%rd343+4];\n"
    "  cvt.u64.u32   %rd69, %r186;\n"
    "  shr.u32   %r187, %r32, 8;\n"
    "  and.b32    %r188, %r187, 15;\n"
    "  cvt.rn.f32.u32   %f131, %r188;\n"
    "  sub.f32   %f132, %f131, %f2;\n"
    "  mul.f32   %f31, %f1, %f132;\n"
    "  shr.u32   %r189, %r32, 24;\n"
    "  and.b32    %r190, %r189, 15;\n"
    "  cvt.rn.f32.u32   %f133, %r190;\n"
    "  sub.f32   %f134, %f133, %f2;\n"
    "  mul.f32   %f32, %f1, %f134;\n"
    "  @%p4 bra   $L__BB5_137;\n"
    "  cvt.u32.u64   %r191, %rd67;\n"
    "  setp.ge.u32   %p78, %r191, %r20;\n"
    "  @%p78 bra   $L__BB5_135;\n"
    "  add.s64   %rd344, %rd10, %rd67;\n"
    "  shl.b64   %rd345, %rd344, 2;\n"
    "  add.s64   %rd346, %rd1, %rd345;\n"
    "  st.global.f32   [%rd346], %f31;\n"
    "$L__BB5_135:\n"
    "  cvt.u32.u64   %r192, %rd69;\n"
    "  setp.ge.u32   %p79, %r192, %r20;\n"
    "  @%p79 bra   $L__BB5_141;\n"
    "  add.s64   %rd347, %rd10, %rd69;\n"
    "  shl.b64   %rd348, %rd347, 2;\n"
    "  add.s64   %rd349, %rd1, %rd348;\n"
    "  st.global.f32   [%rd349], %f32;\n"
    "  bra.uni   $L__BB5_141;\n"
    "$L__BB5_137:\n"
    "  cvt.u32.u64   %r193, %rd67;\n"
    "  setp.ge.u32   %p80, %r193, %r20;\n"
    "  @%p80 bra   $L__BB5_139;\n"
    "  cvt.rn.bf16.f32 %rs31, %f31;\n"
    "  add.s64   %rd350, %rd10, %rd67;\n"
    "  shl.b64   %rd351, %rd350, 1;\n"
    "  add.s64   %rd352, %rd1, %rd351;\n"
    "  st.global.u16   [%rd352], %rs31;\n"
    "$L__BB5_139:\n"
    "  cvt.u32.u64   %r194, %rd69;\n"
    "  setp.ge.u32   %p81, %r194, %r20;\n"
    "  @%p81 bra   $L__BB5_141;\n"
    "  cvt.rn.bf16.f32 %rs32, %f32;\n"
    "  add.s64   %rd353, %rd10, %rd69;\n"
    "  shl.b64   %rd354, %rd353, 1;\n"
    "  add.s64   %rd355, %rd1, %rd354;\n"
    "  st.global.u16   [%rd355], %rs32;\n"
    "$L__BB5_141:\n"
    "  add.s32   %r195, %r11, 120;\n"
    "  mul.wide.u32   %rd357, %r195, 4;\n"
    "  add.s64   %rd358, %rd131, %rd357;\n"
    "  ld.global.nc.u32   %r196, [%rd358];\n"
    "  cvt.u64.u32   %rd71, %r196;\n"
    "  ld.global.nc.u32   %r197, [%rd358+4];\n"
    "  cvt.u64.u32   %rd73, %r197;\n"
    "  shr.u32   %r198, %r32, 12;\n"
    "  and.b32    %r199, %r198, 15;\n"
    "  cvt.rn.f32.u32   %f137, %r199;\n"
    "  sub.f32   %f138, %f137, %f2;\n"
    "  mul.f32   %f33, %f1, %f138;\n"
    "  shr.u32   %r200, %r32, 28;\n"
    "  cvt.rn.f32.u32   %f139, %r200;\n"
    "  sub.f32   %f140, %f139, %f2;\n"
    "  mul.f32   %f34, %f1, %f140;\n"
    "  @%p4 bra   $L__BB5_146;\n"
    "  cvt.u32.u64   %r201, %rd71;\n"
    "  setp.ge.u32   %p83, %r201, %r20;\n"
    "  @%p83 bra   $L__BB5_144;\n"
    "  add.s64   %rd359, %rd10, %rd71;\n"
    "  shl.b64   %rd360, %rd359, 2;\n"
    "  add.s64   %rd361, %rd1, %rd360;\n"
    "  st.global.f32   [%rd361], %f33;\n"
    "$L__BB5_144:\n"
    "  cvt.u32.u64   %r202, %rd73;\n"
    "  setp.ge.u32   %p84, %r202, %r20;\n"
    "  @%p84 bra   $L__BB5_283;\n"
    "  add.s64   %rd362, %rd10, %rd73;\n"
    "  shl.b64   %rd363, %rd362, 2;\n"
    "  add.s64   %rd364, %rd1, %rd363;\n"
    "  st.global.f32   [%rd364], %f34;\n"
    "  bra.uni   $L__BB5_283;\n"
    "$L__BB5_146:\n"
    "  cvt.u32.u64   %r203, %rd71;\n"
    "  setp.ge.u32   %p85, %r203, %r20;\n"
    "  @%p85 bra   $L__BB5_148;\n"
    "  cvt.rn.bf16.f32 %rs33, %f33;\n"
    "  add.s64   %rd365, %rd10, %rd71;\n"
    "  shl.b64   %rd366, %rd365, 1;\n"
    "  add.s64   %rd367, %rd1, %rd366;\n"
    "  st.global.u16   [%rd367], %rs33;\n"
    "$L__BB5_148:\n"
    "  cvt.u32.u64   %r204, %rd73;\n"
    "  setp.ge.u32   %p86, %r204, %r20;\n"
    "  @%p86 bra   $L__BB5_283;\n"
    "  cvt.rn.bf16.f32 %rs34, %f34;\n"
    "  add.s64   %rd368, %rd10, %rd73;\n"
    "  shl.b64   %rd369, %rd368, 1;\n"
    "  add.s64   %rd370, %rd1, %rd369;\n"
    "  st.global.u16   [%rd370], %rs34;\n"
    "  bra.uni   $L__BB5_283;\n"
    "$L__BB5_167:\n"
    "  setp.ge.u32   %p96, %r11, %r20;\n"
    "  cvt.u64.u32   %rd383, %r11;\n"
    "  add.s64   %rd384, %rd10, %rd383;\n"
    "  shl.b64   %rd385, %rd384, 1;\n"
    "  add.s64   %rd78, %rd1, %rd385;\n"
    "  @%p96 bra   $L__BB5_169;\n"
    "  cvt.rn.bf16.f32 %rs35, %f35;\n"
    "  st.global.u16   [%rd78], %rs35;\n"
    "$L__BB5_169:\n"
    "  setp.ge.u32   %p97, %r12, %r20;\n"
    "  @%p97 bra   $L__BB5_171;\n"
    "  cvt.rn.bf16.f32 %rs36, %f36;\n"
    "  st.global.u16   [%rd78+2], %rs36;\n"
    "$L__BB5_171:\n"
    "  add.s32   %r225, %r11, 8;\n"
    "  setp.ge.u32   %p98, %r225, %r20;\n"
    "  cvt.u64.u32   %rd386, %r225;\n"
    "  add.s64   %rd387, %rd10, %rd386;\n"
    "  shl.b64   %rd388, %rd387, 1;\n"
    "  add.s64   %rd79, %rd1, %rd388;\n"
    "  @%p98 bra   $L__BB5_173;\n"
    "  shr.u32   %r226, %r29, 4;\n"
    "  and.b32    %r227, %r226, 15;\n"
    "  cvt.rn.f32.u32   %f168, %r227;\n"
    "  sub.f32   %f169, %f168, %f2;\n"
    "  mul.f32   %f167, %f1, %f169;\n"
    "  cvt.rn.bf16.f32 %rs37, %f167;\n"
    "  st.global.u16   [%rd79], %rs37;\n"
    "$L__BB5_173:\n"
    "  add.s32   %r228, %r11, 9;\n"
    "  setp.ge.u32   %p99, %r228, %r20;\n"
    "  @%p99 bra   $L__BB5_175;\n"
    "  shr.u32   %r229, %r29, 20;\n"
    "  and.b32    %r230, %r229, 15;\n"
    "  cvt.rn.f32.u32   %f171, %r230;\n"
    "  sub.f32   %f172, %f171, %f2;\n"
    "  mul.f32   %f170, %f1, %f172;\n"
    "  cvt.rn.bf16.f32 %rs38, %f170;\n"
    "  st.global.u16   [%rd79+2], %rs38;\n"
    "$L__BB5_175:\n"
    "  add.s32   %r231, %r11, 16;\n"
    "  setp.ge.u32   %p100, %r231, %r20;\n"
    "  cvt.u64.u32   %rd389, %r231;\n"
    "  add.s64   %rd390, %rd10, %rd389;\n"
    "  shl.b64   %rd391, %rd390, 1;\n"
    "  add.s64   %rd80, %rd1, %rd391;\n"
    "  @%p100 bra   $L__BB5_177;\n"
    "  shr.u32   %r232, %r29, 8;\n"
    "  and.b32    %r233, %r232, 15;\n"
    "  cvt.rn.f32.u32   %f174, %r233;\n"
    "  sub.f32   %f175, %f174, %f2;\n"
    "  mul.f32   %f173, %f1, %f175;\n"
    "  cvt.rn.bf16.f32 %rs39, %f173;\n"
    "  st.global.u16   [%rd80], %rs39;\n"
    "$L__BB5_177:\n"
    "  add.s32   %r234, %r11, 17;\n"
    "  setp.ge.u32   %p101, %r234, %r20;\n"
    "  @%p101 bra   $L__BB5_179;\n"
    "  shr.u32   %r235, %r29, 24;\n"
    "  and.b32    %r236, %r235, 15;\n"
    "  cvt.rn.f32.u32   %f177, %r236;\n"
    "  sub.f32   %f178, %f177, %f2;\n"
    "  mul.f32   %f176, %f1, %f178;\n"
    "  cvt.rn.bf16.f32 %rs40, %f176;\n"
    "  st.global.u16   [%rd80+2], %rs40;\n"
    "$L__BB5_179:\n"
    "  add.s32   %r237, %r11, 24;\n"
    "  setp.ge.u32   %p102, %r237, %r20;\n"
    "  cvt.u64.u32   %rd392, %r237;\n"
    "  add.s64   %rd393, %rd10, %rd392;\n"
    "  shl.b64   %rd394, %rd393, 1;\n"
    "  add.s64   %rd81, %rd1, %rd394;\n"
    "  @%p102 bra   $L__BB5_181;\n"
    "  shr.u32   %r238, %r29, 12;\n"
    "  and.b32    %r239, %r238, 15;\n"
    "  cvt.rn.f32.u32   %f180, %r239;\n"
    "  sub.f32   %f181, %f180, %f2;\n"
    "  mul.f32   %f179, %f1, %f181;\n"
    "  cvt.rn.bf16.f32 %rs41, %f179;\n"
    "  st.global.u16   [%rd81], %rs41;\n"
    "$L__BB5_181:\n"
    "  add.s32   %r240, %r11, 25;\n"
    "  setp.ge.u32   %p103, %r240, %r20;\n"
    "  @%p103 bra   $L__BB5_183;\n"
    "  shr.u32   %r241, %r29, 28;\n"
    "  cvt.rn.f32.u32   %f183, %r241;\n"
    "  sub.f32   %f184, %f183, %f2;\n"
    "  mul.f32   %f182, %f1, %f184;\n"
    "  cvt.rn.bf16.f32 %rs42, %f182;\n"
    "  st.global.u16   [%rd81+2], %rs42;\n"
    "$L__BB5_183:\n"
    "  add.s32   %r13, %r11, 32;\n"
    "  add.s32   %r14, %r11, 33;\n"
    "  and.b32    %r242, %r30, 15;\n"
    "  cvt.rn.f32.u32   %f185, %r242;\n"
    "  sub.f32   %f186, %f185, %f2;\n"
    "  mul.f32   %f37, %f1, %f186;\n"
    "  shr.u32   %r243, %r30, 16;\n"
    "  and.b32    %r244, %r243, 15;\n"
    "  cvt.rn.f32.u32   %f187, %r244;\n"
    "  sub.f32   %f188, %f187, %f2;\n"
    "  mul.f32   %f38, %f1, %f188;\n"
    "  @%p4 bra   $L__BB5_200;\n"
    "  setp.ge.u32   %p105, %r13, %r20;\n"
    "  cvt.u64.u32   %rd395, %r13;\n"
    "  add.s64   %rd396, %rd10, %rd395;\n"
    "  shl.b64   %rd397, %rd396, 2;\n"
    "  add.s64   %rd82, %rd1, %rd397;\n"
    "  @%p105 bra   $L__BB5_186;\n"
    "  st.global.f32   [%rd82], %f37;\n"
    "$L__BB5_186:\n"
    "  setp.ge.u32   %p106, %r14, %r20;\n"
    "  @%p106 bra   $L__BB5_188;\n"
    "  st.global.f32   [%rd82+4], %f38;\n"
    "$L__BB5_188:\n"
    "  add.s32   %r245, %r11, 40;\n"
    "  setp.ge.u32   %p107, %r245, %r20;\n"
    "  cvt.u64.u32   %rd398, %r245;\n"
    "  add.s64   %rd399, %rd10, %rd398;\n"
    "  shl.b64   %rd400, %rd399, 2;\n"
    "  add.s64   %rd83, %rd1, %rd400;\n"
    "  @%p107 bra   $L__BB5_190;\n"
    "  shr.u32   %r246, %r30, 4;\n"
    "  and.b32    %r247, %r246, 15;\n"
    "  cvt.rn.f32.u32   %f189, %r247;\n"
    "  sub.f32   %f190, %f189, %f2;\n"
    "  mul.f32   %f191, %f1, %f190;\n"
    "  st.global.f32   [%rd83], %f191;\n"
    "$L__BB5_190:\n"
    "  add.s32   %r248, %r11, 41;\n"
    "  setp.ge.u32   %p108, %r248, %r20;\n"
    "  @%p108 bra   $L__BB5_192;\n"
    "  shr.u32   %r249, %r30, 20;\n"
    "  and.b32    %r250, %r249, 15;\n"
    "  cvt.rn.f32.u32   %f192, %r250;\n"
    "  sub.f32   %f193, %f192, %f2;\n"
    "  mul.f32   %f194, %f1, %f193;\n"
    "  st.global.f32   [%rd83+4], %f194;\n"
    "$L__BB5_192:\n"
    "  add.s32   %r251, %r11, 48;\n"
    "  setp.ge.u32   %p109, %r251, %r20;\n"
    "  cvt.u64.u32   %rd401, %r251;\n"
    "  add.s64   %rd402, %rd10, %rd401;\n"
    "  shl.b64   %rd403, %rd402, 2;\n"
    "  add.s64   %rd84, %rd1, %rd403;\n"
    "  @%p109 bra   $L__BB5_194;\n"
    "  shr.u32   %r252, %r30, 8;\n"
    "  and.b32    %r253, %r252, 15;\n"
    "  cvt.rn.f32.u32   %f195, %r253;\n"
    "  sub.f32   %f196, %f195, %f2;\n"
    "  mul.f32   %f197, %f1, %f196;\n"
    "  st.global.f32   [%rd84], %f197;\n"
    "$L__BB5_194:\n"
    "  add.s32   %r254, %r11, 49;\n"
    "  setp.ge.u32   %p110, %r254, %r20;\n"
    "  @%p110 bra   $L__BB5_196;\n"
    "  shr.u32   %r255, %r30, 24;\n"
    "  and.b32    %r256, %r255, 15;\n"
    "  cvt.rn.f32.u32   %f198, %r256;\n"
    "  sub.f32   %f199, %f198, %f2;\n"
    "  mul.f32   %f200, %f1, %f199;\n"
    "  st.global.f32   [%rd84+4], %f200;\n"
    "$L__BB5_196:\n"
    "  add.s32   %r257, %r11, 56;\n"
    "  setp.ge.u32   %p111, %r257, %r20;\n"
    "  cvt.u64.u32   %rd404, %r257;\n"
    "  add.s64   %rd405, %rd10, %rd404;\n"
    "  shl.b64   %rd406, %rd405, 2;\n"
    "  add.s64   %rd85, %rd1, %rd406;\n"
    "  @%p111 bra   $L__BB5_198;\n"
    "  shr.u32   %r258, %r30, 12;\n"
    "  and.b32    %r259, %r258, 15;\n"
    "  cvt.rn.f32.u32   %f201, %r259;\n"
    "  sub.f32   %f202, %f201, %f2;\n"
    "  mul.f32   %f203, %f1, %f202;\n"
    "  st.global.f32   [%rd85], %f203;\n"
    "$L__BB5_198:\n"
    "  add.s32   %r260, %r11, 57;\n"
    "  setp.ge.u32   %p112, %r260, %r20;\n"
    "  @%p112 bra   $L__BB5_216;\n"
    "  shr.u32   %r261, %r30, 28;\n"
    "  cvt.rn.f32.u32   %f204, %r261;\n"
    "  sub.f32   %f205, %f204, %f2;\n"
    "  mul.f32   %f206, %f1, %f205;\n"
    "  st.global.f32   [%rd85+4], %f206;\n"
    "  bra.uni   $L__BB5_216;\n"
    "$L__BB5_200:\n"
    "  setp.ge.u32   %p113, %r13, %r20;\n"
    "  cvt.u64.u32   %rd407, %r13;\n"
    "  add.s64   %rd408, %rd10, %rd407;\n"
    "  shl.b64   %rd409, %rd408, 1;\n"
    "  add.s64   %rd86, %rd1, %rd409;\n"
    "  @%p113 bra   $L__BB5_202;\n"
    "  cvt.rn.bf16.f32 %rs43, %f37;\n"
    "  st.global.u16   [%rd86], %rs43;\n"
    "$L__BB5_202:\n"
    "  setp.ge.u32   %p114, %r14, %r20;\n"
    "  @%p114 bra   $L__BB5_204;\n"
    "  cvt.rn.bf16.f32 %rs44, %f38;\n"
    "  st.global.u16   [%rd86+2], %rs44;\n"
    "$L__BB5_204:\n"
    "  add.s32   %r262, %r11, 40;\n"
    "  setp.ge.u32   %p115, %r262, %r20;\n"
    "  cvt.u64.u32   %rd410, %r262;\n"
    "  add.s64   %rd411, %rd10, %rd410;\n"
    "  shl.b64   %rd412, %rd411, 1;\n"
    "  add.s64   %rd87, %rd1, %rd412;\n"
    "  @%p115 bra   $L__BB5_206;\n"
    "  shr.u32   %r263, %r30, 4;\n"
    "  and.b32    %r264, %r263, 15;\n"
    "  cvt.rn.f32.u32   %f210, %r264;\n"
    "  sub.f32   %f211, %f210, %f2;\n"
    "  mul.f32   %f209, %f1, %f211;\n"
    "  cvt.rn.bf16.f32 %rs45, %f209;\n"
    "  st.global.u16   [%rd87], %rs45;\n"
    "$L__BB5_206:\n"
    "  add.s32   %r265, %r11, 41;\n"
    "  setp.ge.u32   %p116, %r265, %r20;\n"
    "  @%p116 bra   $L__BB5_208;\n"
    "  shr.u32   %r266, %r30, 20;\n"
    "  and.b32    %r267, %r266, 15;\n"
    "  cvt.rn.f32.u32   %f213, %r267;\n"
    "  sub.f32   %f214, %f213, %f2;\n"
    "  mul.f32   %f212, %f1, %f214;\n"
    "  cvt.rn.bf16.f32 %rs46, %f212;\n"
    "  st.global.u16   [%rd87+2], %rs46;\n"
    "$L__BB5_208:\n"
    "  add.s32   %r268, %r11, 48;\n"
    "  setp.ge.u32   %p117, %r268, %r20;\n"
    "  cvt.u64.u32   %rd413, %r268;\n"
    "  add.s64   %rd414, %rd10, %rd413;\n"
    "  shl.b64   %rd415, %rd414, 1;\n"
    "  add.s64   %rd88, %rd1, %rd415;\n"
    "  @%p117 bra   $L__BB5_210;\n"
    "  shr.u32   %r269, %r30, 8;\n"
    "  and.b32    %r270, %r269, 15;\n"
    "  cvt.rn.f32.u32   %f216, %r270;\n"
    "  sub.f32   %f217, %f216, %f2;\n"
    "  mul.f32   %f215, %f1, %f217;\n"
    "  cvt.rn.bf16.f32 %rs47, %f215;\n"
    "  st.global.u16   [%rd88], %rs47;\n"
    "$L__BB5_210:\n"
    "  add.s32   %r271, %r11, 49;\n"
    "  setp.ge.u32   %p118, %r271, %r20;\n"
    "  @%p118 bra   $L__BB5_212;\n"
    "  shr.u32   %r272, %r30, 24;\n"
    "  and.b32    %r273, %r272, 15;\n"
    "  cvt.rn.f32.u32   %f219, %r273;\n"
    "  sub.f32   %f220, %f219, %f2;\n"
    "  mul.f32   %f218, %f1, %f220;\n"
    "  cvt.rn.bf16.f32 %rs48, %f218;\n"
    "  st.global.u16   [%rd88+2], %rs48;\n"
    "$L__BB5_212:\n"
    "  add.s32   %r274, %r11, 56;\n"
    "  setp.ge.u32   %p119, %r274, %r20;\n"
    "  cvt.u64.u32   %rd416, %r274;\n"
    "  add.s64   %rd417, %rd10, %rd416;\n"
    "  shl.b64   %rd418, %rd417, 1;\n"
    "  add.s64   %rd89, %rd1, %rd418;\n"
    "  @%p119 bra   $L__BB5_214;\n"
    "  shr.u32   %r275, %r30, 12;\n"
    "  and.b32    %r276, %r275, 15;\n"
    "  cvt.rn.f32.u32   %f222, %r276;\n"
    "  sub.f32   %f223, %f222, %f2;\n"
    "  mul.f32   %f221, %f1, %f223;\n"
    "  cvt.rn.bf16.f32 %rs49, %f221;\n"
    "  st.global.u16   [%rd89], %rs49;\n"
    "$L__BB5_214:\n"
    "  add.s32   %r277, %r11, 57;\n"
    "  setp.ge.u32   %p120, %r277, %r20;\n"
    "  @%p120 bra   $L__BB5_216;\n"
    "  shr.u32   %r278, %r30, 28;\n"
    "  cvt.rn.f32.u32   %f225, %r278;\n"
    "  sub.f32   %f226, %f225, %f2;\n"
    "  mul.f32   %f224, %f1, %f226;\n"
    "  cvt.rn.bf16.f32 %rs50, %f224;\n"
    "  st.global.u16   [%rd89+2], %rs50;\n"
    "$L__BB5_216:\n"
    "  add.s32   %r15, %r11, 64;\n"
    "  add.s32   %r16, %r11, 65;\n"
    "  and.b32    %r279, %r31, 15;\n"
    "  cvt.rn.f32.u32   %f227, %r279;\n"
    "  sub.f32   %f228, %f227, %f2;\n"
    "  mul.f32   %f39, %f1, %f228;\n"
    "  shr.u32   %r280, %r31, 16;\n"
    "  and.b32    %r281, %r280, 15;\n"
    "  cvt.rn.f32.u32   %f229, %r281;\n"
    "  sub.f32   %f230, %f229, %f2;\n"
    "  mul.f32   %f40, %f1, %f230;\n"
    "  @%p4 bra   $L__BB5_233;\n"
    "  setp.ge.u32   %p122, %r15, %r20;\n"
    "  cvt.u64.u32   %rd419, %r15;\n"
    "  add.s64   %rd420, %rd10, %rd419;\n"
    "  shl.b64   %rd421, %rd420, 2;\n"
    "  add.s64   %rd90, %rd1, %rd421;\n"
    "  @%p122 bra   $L__BB5_219;\n"
    "  st.global.f32   [%rd90], %f39;\n"
    "$L__BB5_219:\n"
    "  setp.ge.u32   %p123, %r16, %r20;\n"
    "  @%p123 bra   $L__BB5_221;\n"
    "  st.global.f32   [%rd90+4], %f40;\n"
    "$L__BB5_221:\n"
    "  add.s32   %r282, %r11, 72;\n"
    "  setp.ge.u32   %p124, %r282, %r20;\n"
    "  cvt.u64.u32   %rd422, %r282;\n"
    "  add.s64   %rd423, %rd10, %rd422;\n"
    "  shl.b64   %rd424, %rd423, 2;\n"
    "  add.s64   %rd91, %rd1, %rd424;\n"
    "  @%p124 bra   $L__BB5_223;\n"
    "  shr.u32   %r283, %r31, 4;\n"
    "  and.b32    %r284, %r283, 15;\n"
    "  cvt.rn.f32.u32   %f231, %r284;\n"
    "  sub.f32   %f232, %f231, %f2;\n"
    "  mul.f32   %f233, %f1, %f232;\n"
    "  st.global.f32   [%rd91], %f233;\n"
    "$L__BB5_223:\n"
    "  add.s32   %r285, %r11, 73;\n"
    "  setp.ge.u32   %p125, %r285, %r20;\n"
    "  @%p125 bra   $L__BB5_225;\n"
    "  shr.u32   %r286, %r31, 20;\n"
    "  and.b32    %r287, %r286, 15;\n"
    "  cvt.rn.f32.u32   %f234, %r287;\n"
    "  sub.f32   %f235, %f234, %f2;\n"
    "  mul.f32   %f236, %f1, %f235;\n"
    "  st.global.f32   [%rd91+4], %f236;\n"
    "$L__BB5_225:\n"
    "  add.s32   %r288, %r11, 80;\n"
    "  setp.ge.u32   %p126, %r288, %r20;\n"
    "  cvt.u64.u32   %rd425, %r288;\n"
    "  add.s64   %rd426, %rd10, %rd425;\n"
    "  shl.b64   %rd427, %rd426, 2;\n"
    "  add.s64   %rd92, %rd1, %rd427;\n"
    "  @%p126 bra   $L__BB5_227;\n"
    "  shr.u32   %r289, %r31, 8;\n"
    "  and.b32    %r290, %r289, 15;\n"
    "  cvt.rn.f32.u32   %f237, %r290;\n"
    "  sub.f32   %f238, %f237, %f2;\n"
    "  mul.f32   %f239, %f1, %f238;\n"
    "  st.global.f32   [%rd92], %f239;\n"
    "$L__BB5_227:\n"
    "  add.s32   %r291, %r11, 81;\n"
    "  setp.ge.u32   %p127, %r291, %r20;\n"
    "  @%p127 bra   $L__BB5_229;\n"
    "  shr.u32   %r292, %r31, 24;\n"
    "  and.b32    %r293, %r292, 15;\n"
    "  cvt.rn.f32.u32   %f240, %r293;\n"
    "  sub.f32   %f241, %f240, %f2;\n"
    "  mul.f32   %f242, %f1, %f241;\n"
    "  st.global.f32   [%rd92+4], %f242;\n"
    "$L__BB5_229:\n"
    "  add.s32   %r294, %r11, 88;\n"
    "  setp.ge.u32   %p128, %r294, %r20;\n"
    "  cvt.u64.u32   %rd428, %r294;\n"
    "  add.s64   %rd429, %rd10, %rd428;\n"
    "  shl.b64   %rd430, %rd429, 2;\n"
    "  add.s64   %rd93, %rd1, %rd430;\n"
    "  @%p128 bra   $L__BB5_231;\n"
    "  shr.u32   %r295, %r31, 12;\n"
    "  and.b32    %r296, %r295, 15;\n"
    "  cvt.rn.f32.u32   %f243, %r296;\n"
    "  sub.f32   %f244, %f243, %f2;\n"
    "  mul.f32   %f245, %f1, %f244;\n"
    "  st.global.f32   [%rd93], %f245;\n"
    "$L__BB5_231:\n"
    "  add.s32   %r297, %r11, 89;\n"
    "  setp.ge.u32   %p129, %r297, %r20;\n"
    "  @%p129 bra   $L__BB5_249;\n"
    "  shr.u32   %r298, %r31, 28;\n"
    "  cvt.rn.f32.u32   %f246, %r298;\n"
    "  sub.f32   %f247, %f246, %f2;\n"
    "  mul.f32   %f248, %f1, %f247;\n"
    "  st.global.f32   [%rd93+4], %f248;\n"
    "  bra.uni   $L__BB5_249;\n"
    "$L__BB5_233:\n"
    "  setp.ge.u32   %p130, %r15, %r20;\n"
    "  cvt.u64.u32   %rd431, %r15;\n"
    "  add.s64   %rd432, %rd10, %rd431;\n"
    "  shl.b64   %rd433, %rd432, 1;\n"
    "  add.s64   %rd94, %rd1, %rd433;\n"
    "  @%p130 bra   $L__BB5_235;\n"
    "  cvt.rn.bf16.f32 %rs51, %f39;\n"
    "  st.global.u16   [%rd94], %rs51;\n"
    "$L__BB5_235:\n"
    "  setp.ge.u32   %p131, %r16, %r20;\n"
    "  @%p131 bra   $L__BB5_237;\n"
    "  cvt.rn.bf16.f32 %rs52, %f40;\n"
    "  st.global.u16   [%rd94+2], %rs52;\n"
    "$L__BB5_237:\n"
    "  add.s32   %r299, %r11, 72;\n"
    "  setp.ge.u32   %p132, %r299, %r20;\n"
    "  cvt.u64.u32   %rd434, %r299;\n"
    "  add.s64   %rd435, %rd10, %rd434;\n"
    "  shl.b64   %rd436, %rd435, 1;\n"
    "  add.s64   %rd95, %rd1, %rd436;\n"
    "  @%p132 bra   $L__BB5_239;\n"
    "  shr.u32   %r300, %r31, 4;\n"
    "  and.b32    %r301, %r300, 15;\n"
    "  cvt.rn.f32.u32   %f252, %r301;\n"
    "  sub.f32   %f253, %f252, %f2;\n"
    "  mul.f32   %f251, %f1, %f253;\n"
    "  cvt.rn.bf16.f32 %rs53, %f251;\n"
    "  st.global.u16   [%rd95], %rs53;\n"
    "$L__BB5_239:\n"
    "  add.s32   %r302, %r11, 73;\n"
    "  setp.ge.u32   %p133, %r302, %r20;\n"
    "  @%p133 bra   $L__BB5_241;\n"
    "  shr.u32   %r303, %r31, 20;\n"
    "  and.b32    %r304, %r303, 15;\n"
    "  cvt.rn.f32.u32   %f255, %r304;\n"
    "  sub.f32   %f256, %f255, %f2;\n"
    "  mul.f32   %f254, %f1, %f256;\n"
    "  cvt.rn.bf16.f32 %rs54, %f254;\n"
    "  st.global.u16   [%rd95+2], %rs54;\n"
    "$L__BB5_241:\n"
    "  add.s32   %r305, %r11, 80;\n"
    "  setp.ge.u32   %p134, %r305, %r20;\n"
    "  cvt.u64.u32   %rd437, %r305;\n"
    "  add.s64   %rd438, %rd10, %rd437;\n"
    "  shl.b64   %rd439, %rd438, 1;\n"
    "  add.s64   %rd96, %rd1, %rd439;\n"
    "  @%p134 bra   $L__BB5_243;\n"
    "  shr.u32   %r306, %r31, 8;\n"
    "  and.b32    %r307, %r306, 15;\n"
    "  cvt.rn.f32.u32   %f258, %r307;\n"
    "  sub.f32   %f259, %f258, %f2;\n"
    "  mul.f32   %f257, %f1, %f259;\n"
    "  cvt.rn.bf16.f32 %rs55, %f257;\n"
    "  st.global.u16   [%rd96], %rs55;\n"
    "$L__BB5_243:\n"
    "  add.s32   %r308, %r11, 81;\n"
    "  setp.ge.u32   %p135, %r308, %r20;\n"
    "  @%p135 bra   $L__BB5_245;\n"
    "  shr.u32   %r309, %r31, 24;\n"
    "  and.b32    %r310, %r309, 15;\n"
    "  cvt.rn.f32.u32   %f261, %r310;\n"
    "  sub.f32   %f262, %f261, %f2;\n"
    "  mul.f32   %f260, %f1, %f262;\n"
    "  cvt.rn.bf16.f32 %rs56, %f260;\n"
    "  st.global.u16   [%rd96+2], %rs56;\n"
    "$L__BB5_245:\n"
    "  add.s32   %r311, %r11, 88;\n"
    "  setp.ge.u32   %p136, %r311, %r20;\n"
    "  cvt.u64.u32   %rd440, %r311;\n"
    "  add.s64   %rd441, %rd10, %rd440;\n"
    "  shl.b64   %rd442, %rd441, 1;\n"
    "  add.s64   %rd97, %rd1, %rd442;\n"
    "  @%p136 bra   $L__BB5_247;\n"
    "  shr.u32   %r312, %r31, 12;\n"
    "  and.b32    %r313, %r312, 15;\n"
    "  cvt.rn.f32.u32   %f264, %r313;\n"
    "  sub.f32   %f265, %f264, %f2;\n"
    "  mul.f32   %f263, %f1, %f265;\n"
    "  cvt.rn.bf16.f32 %rs57, %f263;\n"
    "  st.global.u16   [%rd97], %rs57;\n"
    "$L__BB5_247:\n"
    "  add.s32   %r314, %r11, 89;\n"
    "  setp.ge.u32   %p137, %r314, %r20;\n"
    "  @%p137 bra   $L__BB5_249;\n"
    "  shr.u32   %r315, %r31, 28;\n"
    "  cvt.rn.f32.u32   %f267, %r315;\n"
    "  sub.f32   %f268, %f267, %f2;\n"
    "  mul.f32   %f266, %f1, %f268;\n"
    "  cvt.rn.bf16.f32 %rs58, %f266;\n"
    "  st.global.u16   [%rd97+2], %rs58;\n"
    "$L__BB5_249:\n"
    "  add.s32   %r17, %r11, 96;\n"
    "  add.s32   %r18, %r11, 97;\n"
    "  and.b32    %r316, %r32, 15;\n"
    "  cvt.rn.f32.u32   %f269, %r316;\n"
    "  sub.f32   %f270, %f269, %f2;\n"
    "  mul.f32   %f41, %f1, %f270;\n"
    "  shr.u32   %r317, %r32, 16;\n"
    "  and.b32    %r318, %r317, 15;\n"
    "  cvt.rn.f32.u32   %f271, %r318;\n"
    "  sub.f32   %f272, %f271, %f2;\n"
    "  mul.f32   %f42, %f1, %f272;\n"
    "  @%p4 bra   $L__BB5_266;\n"
    "  setp.ge.u32   %p139, %r17, %r20;\n"
    "  cvt.u64.u32   %rd443, %r17;\n"
    "  add.s64   %rd444, %rd10, %rd443;\n"
    "  shl.b64   %rd445, %rd444, 2;\n"
    "  add.s64   %rd98, %rd1, %rd445;\n"
    "  @%p139 bra   $L__BB5_252;\n"
    "  st.global.f32   [%rd98], %f41;\n"
    "$L__BB5_252:\n"
    "  setp.ge.u32   %p140, %r18, %r20;\n"
    "  @%p140 bra   $L__BB5_254;\n"
    "  st.global.f32   [%rd98+4], %f42;\n"
    "$L__BB5_254:\n"
    "  add.s32   %r319, %r11, 104;\n"
    "  setp.ge.u32   %p141, %r319, %r20;\n"
    "  cvt.u64.u32   %rd446, %r319;\n"
    "  add.s64   %rd447, %rd10, %rd446;\n"
    "  shl.b64   %rd448, %rd447, 2;\n"
    "  add.s64   %rd99, %rd1, %rd448;\n"
    "  @%p141 bra   $L__BB5_256;\n"
    "  shr.u32   %r320, %r32, 4;\n"
    "  and.b32    %r321, %r320, 15;\n"
    "  cvt.rn.f32.u32   %f273, %r321;\n"
    "  sub.f32   %f274, %f273, %f2;\n"
    "  mul.f32   %f275, %f1, %f274;\n"
    "  st.global.f32   [%rd99], %f275;\n"
    "$L__BB5_256:\n"
    "  add.s32   %r322, %r11, 105;\n"
    "  setp.ge.u32   %p142, %r322, %r20;\n"
    "  @%p142 bra   $L__BB5_258;\n"
    "  shr.u32   %r323, %r32, 20;\n"
    "  and.b32    %r324, %r323, 15;\n"
    "  cvt.rn.f32.u32   %f276, %r324;\n"
    "  sub.f32   %f277, %f276, %f2;\n"
    "  mul.f32   %f278, %f1, %f277;\n"
    "  st.global.f32   [%rd99+4], %f278;\n"
    "$L__BB5_258:\n"
    "  add.s32   %r325, %r11, 112;\n"
    "  setp.ge.u32   %p143, %r325, %r20;\n"
    "  cvt.u64.u32   %rd449, %r325;\n"
    "  add.s64   %rd450, %rd10, %rd449;\n"
    "  shl.b64   %rd451, %rd450, 2;\n"
    "  add.s64   %rd100, %rd1, %rd451;\n"
    "  @%p143 bra   $L__BB5_260;\n"
    "  shr.u32   %r326, %r32, 8;\n"
    "  and.b32    %r327, %r326, 15;\n"
    "  cvt.rn.f32.u32   %f279, %r327;\n"
    "  sub.f32   %f280, %f279, %f2;\n"
    "  mul.f32   %f281, %f1, %f280;\n"
    "  st.global.f32   [%rd100], %f281;\n"
    "$L__BB5_260:\n"
    "  add.s32   %r328, %r11, 113;\n"
    "  setp.ge.u32   %p144, %r328, %r20;\n"
    "  @%p144 bra   $L__BB5_262;\n"
    "  shr.u32   %r329, %r32, 24;\n"
    "  and.b32    %r330, %r329, 15;\n"
    "  cvt.rn.f32.u32   %f282, %r330;\n"
    "  sub.f32   %f283, %f282, %f2;\n"
    "  mul.f32   %f284, %f1, %f283;\n"
    "  st.global.f32   [%rd100+4], %f284;\n"
    "$L__BB5_262:\n"
    "  add.s32   %r331, %r11, 120;\n"
    "  shr.u32   %r332, %r32, 12;\n"
    "  and.b32    %r333, %r332, 15;\n"
    "  cvt.rn.f32.u32   %f285, %r333;\n"
    "  sub.f32   %f286, %f285, %f2;\n"
    "  mul.f32   %f43, %f1, %f286;\n"
    "  shr.u32   %r334, %r32, 28;\n"
    "  cvt.rn.f32.u32   %f287, %r334;\n"
    "  sub.f32   %f288, %f287, %f2;\n"
    "  mul.f32   %f44, %f1, %f288;\n"
    "  setp.ge.u32   %p145, %r331, %r20;\n"
    "  cvt.u64.u32   %rd452, %r331;\n"
    "  add.s64   %rd453, %rd10, %rd452;\n"
    "  shl.b64   %rd454, %rd453, 2;\n"
    "  add.s64   %rd101, %rd1, %rd454;\n"
    "  @%p145 bra   $L__BB5_264;\n"
    "  st.global.f32   [%rd101], %f43;\n"
    "$L__BB5_264:\n"
    "  add.s32   %r335, %r11, 121;\n"
    "  setp.ge.u32   %p146, %r335, %r20;\n"
    "  @%p146 bra   $L__BB5_283;\n"
    "  st.global.f32   [%rd101+4], %f44;\n"
    "  bra.uni   $L__BB5_283;\n"
    "$L__BB5_266:\n"
    "  setp.ge.u32   %p147, %r17, %r20;\n"
    "  cvt.u64.u32   %rd455, %r17;\n"
    "  add.s64   %rd456, %rd10, %rd455;\n"
    "  shl.b64   %rd457, %rd456, 1;\n"
    "  add.s64   %rd102, %rd1, %rd457;\n"
    "  @%p147 bra   $L__BB5_268;\n"
    "  cvt.rn.bf16.f32 %rs59, %f41;\n"
    "  st.global.u16   [%rd102], %rs59;\n"
    "$L__BB5_268:\n"
    "  setp.ge.u32   %p148, %r18, %r20;\n"
    "  @%p148 bra   $L__BB5_270;\n"
    "  cvt.rn.bf16.f32 %rs60, %f42;\n"
    "  st.global.u16   [%rd102+2], %rs60;\n"
    "$L__BB5_270:\n"
    "  add.s32   %r336, %r11, 104;\n"
    "  setp.ge.u32   %p149, %r336, %r20;\n"
    "  cvt.u64.u32   %rd458, %r336;\n"
    "  add.s64   %rd459, %rd10, %rd458;\n"
    "  shl.b64   %rd460, %rd459, 1;\n"
    "  add.s64   %rd103, %rd1, %rd460;\n"
    "  @%p149 bra   $L__BB5_272;\n"
    "  shr.u32   %r337, %r32, 4;\n"
    "  and.b32    %r338, %r337, 15;\n"
    "  cvt.rn.f32.u32   %f292, %r338;\n"
    "  sub.f32   %f293, %f292, %f2;\n"
    "  mul.f32   %f291, %f1, %f293;\n"
    "  cvt.rn.bf16.f32 %rs61, %f291;\n"
    "  st.global.u16   [%rd103], %rs61;\n"
    "$L__BB5_272:\n"
    "  add.s32   %r339, %r11, 105;\n"
    "  setp.ge.u32   %p150, %r339, %r20;\n"
    "  @%p150 bra   $L__BB5_274;\n"
    "  shr.u32   %r340, %r32, 20;\n"
    "  and.b32    %r341, %r340, 15;\n"
    "  cvt.rn.f32.u32   %f295, %r341;\n"
    "  sub.f32   %f296, %f295, %f2;\n"
    "  mul.f32   %f294, %f1, %f296;\n"
    "  cvt.rn.bf16.f32 %rs62, %f294;\n"
    "  st.global.u16   [%rd103+2], %rs62;\n"
    "$L__BB5_274:\n"
    "  add.s32   %r342, %r11, 112;\n"
    "  setp.ge.u32   %p151, %r342, %r20;\n"
    "  cvt.u64.u32   %rd461, %r342;\n"
    "  add.s64   %rd462, %rd10, %rd461;\n"
    "  shl.b64   %rd463, %rd462, 1;\n"
    "  add.s64   %rd104, %rd1, %rd463;\n"
    "  @%p151 bra   $L__BB5_276;\n"
    "  shr.u32   %r343, %r32, 8;\n"
    "  and.b32    %r344, %r343, 15;\n"
    "  cvt.rn.f32.u32   %f298, %r344;\n"
    "  sub.f32   %f299, %f298, %f2;\n"
    "  mul.f32   %f297, %f1, %f299;\n"
    "  cvt.rn.bf16.f32 %rs63, %f297;\n"
    "  st.global.u16   [%rd104], %rs63;\n"
    "$L__BB5_276:\n"
    "  add.s32   %r345, %r11, 113;\n"
    "  setp.ge.u32   %p152, %r345, %r20;\n"
    "  @%p152 bra   $L__BB5_278;\n"
    "  shr.u32   %r346, %r32, 24;\n"
    "  and.b32    %r347, %r346, 15;\n"
    "  cvt.rn.f32.u32   %f301, %r347;\n"
    "  sub.f32   %f302, %f301, %f2;\n"
    "  mul.f32   %f300, %f1, %f302;\n"
    "  cvt.rn.bf16.f32 %rs64, %f300;\n"
    "  st.global.u16   [%rd104+2], %rs64;\n"
    "$L__BB5_278:\n"
    "  add.s32   %r348, %r11, 120;\n"
    "  shr.u32   %r349, %r32, 12;\n"
    "  and.b32    %r350, %r349, 15;\n"
    "  cvt.rn.f32.u32   %f303, %r350;\n"
    "  sub.f32   %f304, %f303, %f2;\n"
    "  mul.f32   %f45, %f1, %f304;\n"
    "  shr.u32   %r351, %r32, 28;\n"
    "  cvt.rn.f32.u32   %f305, %r351;\n"
    "  sub.f32   %f306, %f305, %f2;\n"
    "  mul.f32   %f46, %f1, %f306;\n"
    "  setp.ge.u32   %p153, %r348, %r20;\n"
    "  cvt.u64.u32   %rd464, %r348;\n"
    "  add.s64   %rd465, %rd10, %rd464;\n"
    "  shl.b64   %rd466, %rd465, 1;\n"
    "  add.s64   %rd105, %rd1, %rd466;\n"
    "  @%p153 bra   $L__BB5_280;\n"
    "  cvt.rn.bf16.f32 %rs65, %f45;\n"
    "  st.global.u16   [%rd105], %rs65;\n"
    "$L__BB5_280:\n"
    "  add.s32   %r352, %r11, 121;\n"
    "  setp.ge.u32   %p154, %r352, %r20;\n"
    "  @%p154 bra   $L__BB5_283;\n"
    "  cvt.rn.bf16.f32 %rs66, %f46;\n"
    "  st.global.u16   [%rd105+2], %rs66;\n"
    "  bra.uni   $L__BB5_283;\n"
    "}\n"
    ".visible .entry awq_x_gsum_bf16(\n"
    "  .param .u64 awq_x_gsum_bf16_param_0,\n"
    "  .param .u64 awq_x_gsum_bf16_param_1,\n"
    "  .param .u32 awq_x_gsum_bf16_param_2,\n"
    "  .param .u32 awq_x_gsum_bf16_param_3\n"
    ")\n"
    ".maxntid 256, 1, 1\n"
    "{\n"
    "  .reg .pred   %p<4>;\n"
    "  .reg .f32   %f<18>;\n"
    "  .reg .b32   %r<47>;\n"
    "  .reg .b64   %rd<33>;\n"
    "  ld.param.u64   %rd9, [awq_x_gsum_bf16_param_0];\n"
    "  ld.param.u64   %rd10, [awq_x_gsum_bf16_param_1];\n"
    "  ld.param.u32   %r5, [awq_x_gsum_bf16_param_2];\n"
    "  ld.param.u32   %r2, [awq_x_gsum_bf16_param_3];\n"
    "  mov.u32 %r3, %tid.x;\n"
    "  shr.u32   %r6, %r3, 5;\n"
    "  mov.u32 %r4, %ctaid.x;\n"
    "  mul.wide.u32   %rd11, %r4, 8;\n"
    "  cvt.u64.u32   %rd12, %r6;\n"
    "  add.s64   %rd1, %rd11, %rd12;\n"
    "  shr.u32   %r7, %r2, 7;\n"
    "  cvt.u64.u32   %rd2, %r7;\n"
    "  cvt.u64.u32   %rd3, %r5;\n"
    "  mul.wide.u32   %rd13, %r7, %r5;\n"
    "  setp.ge.u64   %p1, %rd1, %rd13;\n"
    "  @%p1 bra   $L__BB6_6;\n"
    "  and.b64    %rd14, %rd1, -4294967296;\n"
    "  setp.eq.s64   %p2, %rd14, 0;\n"
    "  @%p2 bra   $L__BB6_3;\n"
    "  div.u64   %rd32, %rd1, %rd2;\n"
    "  bra.uni   $L__BB6_4;\n"
    "$L__BB6_3:\n"
    "  cvt.u32.u64   %r8, %rd2;\n"
    "  cvt.u32.u64   %r9, %rd1;\n"
    "  div.u32   %r10, %r9, %r8;\n"
    "  cvt.u64.u32   %rd32, %r10;\n"
    "$L__BB6_4:\n"
    "  and.b32    %r40, %r3, 31;\n"
    "  and.b64    %rd7, %rd32, 4294967295;\n"
    "  mul.lo.s64   %rd15, %rd7, %rd2;\n"
    "  sub.s64   %rd16, %rd1, %rd15;\n"
    "  cvt.u64.u32   %rd17, %r2;\n"
    "  mul.lo.s64   %rd18, %rd7, %rd17;\n"
    "  and.b64    %rd8, %rd16, 4294967295;\n"
    "  shl.b64   %rd19, %rd16, 7;\n"
    "  and.b64    %rd20, %rd19, 549755813760;\n"
    "  shl.b32   %r41, %r3, 2;\n"
    "  and.b32    %r42, %r41, 124;\n"
    "  mov.u32   %r33, 2;\n"
    "  cvt.u64.u32   %rd21, %r42;\n"
    "  add.s64   %rd22, %rd18, %rd21;\n"
    "  add.s64   %rd23, %rd22, %rd20;\n"
    "  cvta.to.global.u64   %rd24, %rd9;\n"
    "  shl.b64   %rd25, %rd23, 1;\n"
    "  add.s64   %rd26, %rd24, %rd25;\n"
    "  ld.global.nc.v2.u32   {%r43, %r44}, [%rd26];\n"
    "  mov.u32   %r23, 8;\n"
    "  mov.u32   %r38, 1;\n"
    "  shl.b32   %r11, %r43, 16;\n"
    "  mov.u32   %r18, 16;\n"
    "  mov.b32 %f2, %r11;\n"
    "  and.b32    %r12, %r43, -65536;\n"
    "  mov.b32 %f3, %r12;\n"
    "  add.f32   %f16, %f2, %f3;\n"
    "  shl.b32   %r13, %r44, 16;\n"
    "  mov.b32 %f4, %r13;\n"
    "  add.f32   %f17, %f16, %f4;\n"
    "  and.b32    %r14, %r44, -65536;\n"
    "  mov.b32 %f5, %r14;\n"
    "  add.f32   %f6, %f17, %f5;\n"
    "  mov.b32 %r15, %f6;\n"
    "  shfl.sync.bfly.b32 %r16, %r15, %r18, 31, -1;\n"
    "  mov.b32 %f7, %r16;\n"
    "  add.f32   %f8, %f6, %f7;\n"
    "  mov.b32 %r20, %f8;\n"
    "  shfl.sync.bfly.b32 %r21, %r20, %r23, 31, -1;\n"
    "  mov.b32 %f9, %r21;\n"
    "  add.f32   %f10, %f8, %f9;\n"
    "  mov.b32 %r25, %f10;\n"
    "  mov.u32   %r28, 4;\n"
    "  shfl.sync.bfly.b32 %r26, %r25, %r28, 31, -1;\n"
    "  mov.b32 %f11, %r26;\n"
    "  add.f32   %f12, %f10, %f11;\n"
    "  mov.b32 %r30, %f12;\n"
    "  shfl.sync.bfly.b32 %r31, %r30, %r33, 31, -1;\n"
    "  mov.b32 %f13, %r31;\n"
    "  add.f32   %f14, %f12, %f13;\n"
    "  mov.b32 %r35, %f14;\n"
    "  shfl.sync.bfly.b32 %r36, %r35, %r38, 31, -1;\n"
    "  mov.b32 %f15, %r36;\n"
    "  add.f32   %f1, %f14, %f15;\n"
    "  setp.ne.s32   %p3, %r40, 0;\n"
    "  @%p3 bra   $L__BB6_6;\n"
    "  mul.lo.s64   %rd27, %rd8, %rd3;\n"
    "  add.s64   %rd28, %rd27, %rd7;\n"
    "  cvta.to.global.u64   %rd29, %rd10;\n"
    "  shl.b64   %rd30, %rd28, 2;\n"
    "  add.s64   %rd31, %rd29, %rd30;\n"
    "  st.global.f32   [%rd31], %f1;\n"
    "$L__BB6_6:\n"
    "  ret;\n"
    "}\n"
    ".visible .entry awq_w4_gemv_m1(\n"
    "  .param .u64 awq_w4_gemv_m1_param_0,\n"
    "  .param .u64 awq_w4_gemv_m1_param_1,\n"
    "  .param .u64 awq_w4_gemv_m1_param_2,\n"
    "  .param .u64 awq_w4_gemv_m1_param_3,\n"
    "  .param .u64 awq_w4_gemv_m1_param_4,\n"
    "  .param .u64 awq_w4_gemv_m1_param_5,\n"
    "  .param .u32 awq_w4_gemv_m1_param_6,\n"
    "  .param .u32 awq_w4_gemv_m1_param_7,\n"
    "  .param .u32 awq_w4_gemv_m1_param_8\n"
    ")\n"
    ".maxntid 128, 1, 1\n"
    "{\n"
    "  .reg .pred   %p<19>;\n"
    "  .reg .b16   %rs<7>;\n"
    "  .reg .f32   %f<167>;\n"
    "  .reg .b32   %r<341>;\n"
    "  .reg .b64   %rd<77>;\n"
    "  .shared .align 4 .b8 _ZZ14awq_w4_gemv_m1E2sm[128];\n"
    "  ld.param.u64   %rd19, [awq_w4_gemv_m1_param_0];\n"
    "  ld.param.u64   %rd20, [awq_w4_gemv_m1_param_1];\n"
    "  ld.param.u64   %rd21, [awq_w4_gemv_m1_param_2];\n"
    "  ld.param.u64   %rd22, [awq_w4_gemv_m1_param_3];\n"
    "  ld.param.u64   %rd23, [awq_w4_gemv_m1_param_4];\n"
    "  ld.param.u64   %rd24, [awq_w4_gemv_m1_param_5];\n"
    "  ld.param.u32   %r68, [awq_w4_gemv_m1_param_6];\n"
    "  ld.param.u32   %r69, [awq_w4_gemv_m1_param_7];\n"
    "  ld.param.u32   %r70, [awq_w4_gemv_m1_param_8];\n"
    "  mov.u32 %r71, %tid.x;\n"
    "  shr.u32   %r77, %r71, 5;\n"
    "  and.b32    %r2, %r71, 31;\n"
    "  mov.u32 %r72, %ctaid.x;\n"
    "  shr.u32   %r3, %r69, 7;\n"
    "  mul.lo.s32   %r4, %r77, %r3;\n"
    "  shr.u32   %r5, %r4, 2;\n"
    "  add.s32   %r78, %r4, %r3;\n"
    "  shr.u32   %r6, %r78, 2;\n"
    "  cvt.u64.u32   %rd1, %r72;\n"
    "  cvt.u64.u32   %rd2, %r2;\n"
    "  shl.b32   %r7, %r72, 3;\n"
    "  setp.ge.u32   %p1, %r5, %r6;\n"
    "  mov.u32   %r320, 0;\n"
    "  mov.u32   %r319, %r320;\n"
    "  mov.u32   %r318, %r320;\n"
    "  mov.u32   %r317, %r320;\n"
    "  @%p1 bra   $L__BB7_2;\n"
    "  mul.wide.u32   %rd26, %r5, 32;\n"
    "  shl.b32   %r83, %r3, 5;\n"
    "  cvt.u64.u32   %rd27, %r83;\n"
    "  mul.lo.s64   %rd28, %rd27, %rd1;\n"
    "  or.b64    %rd29, %rd28, %rd2;\n"
    "  add.s64   %rd30, %rd26, %rd29;\n"
    "  shl.b64   %rd31, %rd30, 4;\n"
    "  add.s64   %rd25, %rd20, %rd31;\n"
    "  ld.global.cs.v4.u32 {%r319, %r320, %r318, %r317}, [%rd25];\n"
    "$L__BB7_2:\n"
    "  mov.f32   %f162, 0f00000000;\n"
    "  mov.f32   %f163, %f162;\n"
    "  @%p1 bra   $L__BB7_25;\n"
    "  cvta.to.global.u64   %rd32, %rd19;\n"
    "  cvt.u32.u64   %r84, %rd2;\n"
    "  shl.b32   %r85, %r84, 2;\n"
    "  cvt.u64.u32   %rd33, %r85;\n"
    "  cvt.u64.u32   %rd34, %r4;\n"
    "  shr.u64   %rd35, %rd34, 2;\n"
    "  cvt.u64.u32   %rd36, %r69;\n"
    "  shr.u64   %rd37, %rd36, 7;\n"
    "  mul.lo.s64   %rd38, %rd37, %rd1;\n"
    "  add.s64   %rd39, %rd35, %rd38;\n"
    "  shl.b64   %rd40, %rd39, 5;\n"
    "  or.b64    %rd41, %rd2, %rd40;\n"
    "  shl.b64   %rd42, %rd41, 4;\n"
    "  add.s64   %rd43, %rd20, %rd42;\n"
    "  add.s64   %rd76, %rd43, 512;\n"
    "  add.s32   %r316, %r5, 1;\n"
    "  cvt.u64.u32   %rd44, %r68;\n"
    "  mul.lo.s64   %rd45, %rd35, %rd44;\n"
    "  shl.b32   %r86, %r71, 1;\n"
    "  and.b32    %r87, %r86, 6;\n"
    "  add.s32   %r88, %r7, %r87;\n"
    "  cvt.u64.u32   %rd46, %r88;\n"
    "  cvta.to.global.u64   %rd47, %rd22;\n"
    "  add.s64   %rd48, %rd45, %rd46;\n"
    "  add.s64   %rd49, %rd47, %rd48;\n"
    "  add.s64   %rd75, %rd49, 1;\n"
    "  shl.b64   %rd50, %rd35, 7;\n"
    "  or.b64    %rd51, %rd50, %rd33;\n"
    "  shl.b64   %rd52, %rd51, 1;\n"
    "  add.s64   %rd74, %rd32, %rd52;\n"
    "  cvta.to.global.u64   %rd53, %rd21;\n"
    "  shl.b64   %rd54, %rd48, 2;\n"
    "  add.s64   %rd55, %rd53, %rd54;\n"
    "  add.s64   %rd73, %rd55, 4;\n"
    "  shl.b32   %r89, %r2, 1;\n"
    "  cvt.u64.u32   %rd56, %r89;\n"
    "  or.b64    %rd57, %rd56, %rd50;\n"
    "  shl.b64   %rd58, %rd57, 1;\n"
    "  add.s64   %rd59, %rd32, %rd58;\n"
    "  add.s64   %rd72, %rd59, 128;\n"
    "  mov.f32   %f163, 0f00000000;\n"
    "  mov.f32   %f162, %f163;\n"
    "$L__BB7_4:\n"
    "  mad.lo.s32   %r96, %r77, %r3, %r3;\n"
    "  shr.u32   %r97, %r96, 2;\n"
    "  setp.ge.u32   %p3, %r316, %r97;\n"
    "  mov.u32   %r327, 0;\n"
    "  mov.u32   %r321, %r327;\n"
    "  mov.u32   %r322, %r327;\n"
    "  mov.u32   %r323, %r327;\n"
    "  mov.u32   %r324, %r327;\n"
    "  @%p3 bra   $L__BB7_6;\n"
    "  ld.global.cs.v4.u32 {%r321, %r322, %r323, %r324}, [%rd76];\n"
    "$L__BB7_6:\n"
    "  setp.gt.u32   %p4, %r2, 3;\n"
    "  mov.u32   %r119, 4;\n"
    "  ld.global.nc.v2.u32   {%r134, %r135}, [%rd74];\n"
    "  mov.u32   %r114, 8;\n"
    "  mov.u32   %r129, 1;\n"
    "  shl.b32   %r102, %r134, 16;\n"
    "  mov.u32   %r109, 16;\n"
    "  mov.b32 %f51, %r102;\n"
    "  and.b32    %r103, %r134, -65536;\n"
    "  mov.b32 %f52, %r103;\n"
    "  add.f32   %f65, %f51, %f52;\n"
    "  shl.b32   %r104, %r135, 16;\n"
    "  mov.b32 %f53, %r104;\n"
    "  add.f32   %f66, %f65, %f53;\n"
    "  and.b32    %r105, %r135, -65536;\n"
    "  mov.b32 %f54, %r105;\n"
    "  add.f32   %f55, %f66, %f54;\n"
    "  mov.b32 %r106, %f55;\n"
    "  shfl.sync.bfly.b32 %r107, %r106, %r109, 31, -1;\n"
    "  mov.b32 %f56, %r107;\n"
    "  add.f32   %f57, %f55, %f56;\n"
    "  mov.b32 %r111, %f57;\n"
    "  shfl.sync.bfly.b32 %r112, %r111, %r114, 31, -1;\n"
    "  mov.b32 %f58, %r112;\n"
    "  add.f32   %f59, %f57, %f58;\n"
    "  mov.b32 %r116, %f59;\n"
    "  shfl.sync.bfly.b32 %r117, %r116, %r119, 31, -1;\n"
    "  mov.b32 %f60, %r117;\n"
    "  add.f32   %f61, %f59, %f60;\n"
    "  mov.b32 %r121, %f61;\n"
    "  mov.u32   %r124, 2;\n"
    "  shfl.sync.bfly.b32 %r122, %r121, %r124, 31, -1;\n"
    "  mov.b32 %f62, %r122;\n"
    "  add.f32   %f63, %f61, %f62;\n"
    "  mov.b32 %r126, %f63;\n"
    "  shfl.sync.bfly.b32 %r127, %r126, %r129, 31, -1;\n"
    "  mov.b32 %f64, %r127;\n"
    "  mov.u32   %r328, %r327;\n"
    "  @%p4 bra   $L__BB7_8;\n"
    "  ld.global.nc.u32   %r327, [%rd72+-128];\n"
    "  ld.global.nc.u32   %r328, [%rd72+-112];\n"
    "$L__BB7_8:\n"
    "  lop3.b32 %r138, %r319, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r141, %r319, 4;\n"
    "  lop3.b32 %r140, %r141, 0x000f000f, 0x43004300, 0xea;\n"
    "  mov.u32   %r148, 1065369472;\n"
    "  mov.u32   %r149, -1022835960;\n"
    "  fma.rn.bf16x2 %r142, %r138, %r148, %r149;\n"
    "  fma.rn.bf16x2 %r146, %r140, %r148, %r149;\n"
    "  mov.u32   %r331, 0;\n"
    "  mov.f32   %f75, 0f00000000;\n"
    "  mov.f32   %f76, %f75;\n"
    "  mov.f32   %f77, %f75;\n"
    "  mov.f32   %f78, %f75;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f75, %f76, %f77, %f78}, {%r327, %r331, %r328, %r331}, {%r142, %r146}, {%f75, %f76, %f77, %f78};\n"
    "  @%p4 bra   $L__BB7_10;\n"
    "  ld.global.nc.u32   %r327, [%rd72+-96];\n"
    "  ld.global.nc.u32   %r328, [%rd72+-80];\n"
    "$L__BB7_10:\n"
    "  shr.u32   %r158, %r319, 8;\n"
    "  lop3.b32 %r157, %r158, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r160, %r319, 12;\n"
    "  lop3.b32 %r159, %r160, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r161, %r157, %r148, %r149;\n"
    "  fma.rn.bf16x2 %r165, %r159, %r148, %r149;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f75, %f76, %f77, %f78}, {%r327, %r331, %r328, %r331}, {%r161, %r165}, {%f75, %f76, %f77, %f78};\n"
    "  mov.u32   %r332, %r331;\n"
    "  @%p4 bra   $L__BB7_12;\n"
    "  ld.global.nc.u32   %r331, [%rd72+-64];\n"
    "  ld.global.nc.u32   %r332, [%rd72+-48];\n"
    "$L__BB7_12:\n"
    "  setp.gt.u32   %p7, %r84, 3;\n"
    "  lop3.b32 %r178, %r320, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r181, %r320, 4;\n"
    "  lop3.b32 %r180, %r181, 0x000f000f, 0x43004300, 0xea;\n"
    "  mov.u32   %r188, 1065369472;\n"
    "  mov.u32   %r189, -1022835960;\n"
    "  fma.rn.bf16x2 %r182, %r178, %r188, %r189;\n"
    "  fma.rn.bf16x2 %r186, %r180, %r188, %r189;\n"
    "  mov.u32   %r335, 0;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f75, %f76, %f77, %f78}, {%r331, %r335, %r332, %r335}, {%r182, %r186}, {%f75, %f76, %f77, %f78};\n"
    "  @%p7 bra   $L__BB7_14;\n"
    "  ld.global.nc.u32   %r331, [%rd72+-32];\n"
    "  ld.global.nc.u32   %r332, [%rd72+-16];\n"
    "$L__BB7_14:\n"
    "  shr.u32   %r198, %r320, 8;\n"
    "  lop3.b32 %r197, %r198, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r200, %r320, 12;\n"
    "  lop3.b32 %r199, %r200, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r201, %r197, %r188, %r189;\n"
    "  fma.rn.bf16x2 %r205, %r199, %r188, %r189;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f75, %f76, %f77, %f78}, {%r331, %r335, %r332, %r335}, {%r201, %r205}, {%f75, %f76, %f77, %f78};\n"
    "  mov.u32   %r336, %r335;\n"
    "  @%p7 bra   $L__BB7_16;\n"
    "  ld.global.nc.u32   %r335, [%rd72];\n"
    "  ld.global.nc.u32   %r336, [%rd72+16];\n"
    "$L__BB7_16:\n"
    "  lop3.b32 %r218, %r318, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r221, %r318, 4;\n"
    "  lop3.b32 %r220, %r221, 0x000f000f, 0x43004300, 0xea;\n"
    "  mov.u32   %r228, 1065369472;\n"
    "  mov.u32   %r229, -1022835960;\n"
    "  fma.rn.bf16x2 %r222, %r218, %r228, %r229;\n"
    "  fma.rn.bf16x2 %r226, %r220, %r228, %r229;\n"
    "  mov.u32   %r339, 0;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f75, %f76, %f77, %f78}, {%r335, %r339, %r336, %r339}, {%r222, %r226}, {%f75, %f76, %f77, %f78};\n"
    "  @%p7 bra   $L__BB7_18;\n"
    "  ld.global.nc.u32   %r335, [%rd72+32];\n"
    "  ld.global.nc.u32   %r336, [%rd72+48];\n"
    "$L__BB7_18:\n"
    "  shr.u32   %r238, %r318, 8;\n"
    "  lop3.b32 %r237, %r238, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r240, %r318, 12;\n"
    "  lop3.b32 %r239, %r240, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r241, %r237, %r228, %r229;\n"
    "  fma.rn.bf16x2 %r245, %r239, %r228, %r229;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f75, %f76, %f77, %f78}, {%r335, %r339, %r336, %r339}, {%r241, %r245}, {%f75, %f76, %f77, %f78};\n"
    "  mov.u32   %r340, %r339;\n"
    "  @%p7 bra   $L__BB7_20;\n"
    "  ld.global.nc.u32   %r339, [%rd72+64];\n"
    "  ld.global.nc.u32   %r340, [%rd72+80];\n"
    "$L__BB7_20:\n"
    "  lop3.b32 %r258, %r317, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r261, %r317, 4;\n"
    "  lop3.b32 %r260, %r261, 0x000f000f, 0x43004300, 0xea;\n"
    "  mov.u32   %r268, 1065369472;\n"
    "  mov.u32   %r269, -1022835960;\n"
    "  fma.rn.bf16x2 %r262, %r258, %r268, %r269;\n"
    "  fma.rn.bf16x2 %r266, %r260, %r268, %r269;\n"
    "  mov.u32   %r273, 0;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f75, %f76, %f77, %f78}, {%r339, %r273, %r340, %r273}, {%r262, %r266}, {%f75, %f76, %f77, %f78};\n"
    "  @%p7 bra   $L__BB7_22;\n"
    "  ld.global.nc.u32   %r339, [%rd72+96];\n"
    "  ld.global.nc.u32   %r340, [%rd72+112];\n"
    "$L__BB7_22:\n"
    "  shr.u32   %r278, %r317, 8;\n"
    "  lop3.b32 %r277, %r278, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r280, %r317, 12;\n"
    "  lop3.b32 %r279, %r280, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r281, %r277, %r268, %r269;\n"
    "  fma.rn.bf16x2 %r285, %r279, %r268, %r269;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f75, %f76, %f77, %f78}, {%r339, %r273, %r340, %r273}, {%r281, %r285}, {%f75, %f76, %f77, %f78};\n"
    "  add.f32   %f37, %f63, %f64;\n"
    "  @%p7 bra   $L__BB7_24;\n"
    "  ld.global.nc.u8   %rs1, [%rd75+-1];\n"
    "  cvt.rn.f32.u16   %f147, %rs1;\n"
    "  mov.f32   %f148, 0f41000000;\n"
    "  sub.f32   %f149, %f148, %f147;\n"
    "  ld.global.nc.f32   %f137, [%rd73+-4];\n"
    "  mul.f32   %f133, %f137, %f149;\n"
    "  ld.global.nc.u8   %rs3, [%rd75];\n"
    "  cvt.rn.f32.u16   %f150, %rs3;\n"
    "  sub.f32   %f151, %f148, %f150;\n"
    "  ld.global.nc.f32   %f145, [%rd73];\n"
    "  mul.f32   %f141, %f145, %f151;\n"
    "  fma.rn.f32 %f131, %f37, %f133, %f162;\n"
    "  fma.rn.f32 %f162, %f75, %f137, %f131;\n"
    "  fma.rn.f32 %f139, %f37, %f141, %f163;\n"
    "  fma.rn.f32 %f163, %f76, %f145, %f139;\n"
    "$L__BB7_24:\n"
    "  setp.lt.u32   %p13, %r316, %r97;\n"
    "  add.s64   %rd76, %rd76, 512;\n"
    "  add.s32   %r316, %r316, 1;\n"
    "  add.s64   %rd75, %rd75, %rd44;\n"
    "  add.s64   %rd74, %rd74, 256;\n"
    "  mul.wide.u32   %rd62, %r68, 4;\n"
    "  add.s64   %rd73, %rd73, %rd62;\n"
    "  add.s64   %rd72, %rd72, 256;\n"
    "  mov.u32   %r317, %r324;\n"
    "  mov.u32   %r318, %r323;\n"
    "  mov.u32   %r319, %r321;\n"
    "  mov.u32   %r320, %r322;\n"
    "  @%p13 bra   $L__BB7_4;\n"
    "$L__BB7_25:\n"
    "  setp.gt.u32   %p14, %r2, 3;\n"
    "  @%p14 bra   $L__BB7_27;\n"
    "  and.b32    %r301, %r71, -32;\n"
    "  mov.u32   %r302, _ZZ14awq_w4_gemv_m1E2sm;\n"
    "  add.s32   %r303, %r302, %r301;\n"
    "  shl.b32   %r304, %r71, 3;\n"
    "  and.b32    %r305, %r304, 248;\n"
    "  add.s32   %r306, %r303, %r305;\n"
    "  st.shared.f32   [%r306], %f162;\n"
    "  st.shared.f32   [%r306+4], %f163;\n"
    "$L__BB7_27:\n"
    "  bar.sync 0;\n"
    "  setp.gt.u32   %p15, %r71, 7;\n"
    "  @%p15 bra   $L__BB7_34;\n"
    "  shl.b32   %r307, %r71, 2;\n"
    "  mov.u32   %r308, _ZZ14awq_w4_gemv_m1E2sm;\n"
    "  add.s32   %r309, %r308, %r307;\n"
    "  ld.shared.f32   %f152, [%r309+32];\n"
    "  ld.shared.f32   %f153, [%r309];\n"
    "  add.f32   %f154, %f153, %f152;\n"
    "  ld.shared.f32   %f155, [%r309+96];\n"
    "  ld.shared.f32   %f156, [%r309+64];\n"
    "  add.f32   %f157, %f156, %f155;\n"
    "  add.f32   %f166, %f154, %f157;\n"
    "  add.s32   %r67, %r7, %r71;\n"
    "  setp.ge.u32   %p16, %r67, %r68;\n"
    "  @%p16 bra   $L__BB7_34;\n"
    "  setp.eq.s64   %p17, %rd23, 0;\n"
    "  @%p17 bra   $L__BB7_31;\n"
    "  cvta.to.global.u64   %rd63, %rd23;\n"
    "  mul.wide.u32   %rd64, %r67, 2;\n"
    "  add.s64   %rd65, %rd63, %rd64;\n"
    "  ld.global.nc.u16   %rs5, [%rd65];\n"
    "  cvt.u32.u16   %r311, %rs5;\n"
    "  shl.b32   %r310, %r311, 16;\n"
    "  mov.b32 %f158, %r310;\n"
    "  add.f32   %f166, %f166, %f158;\n"
    "$L__BB7_31:\n"
    "  setp.eq.s32   %p18, %r70, 0;\n"
    "  @%p18 bra   $L__BB7_33;\n"
    "  cvta.to.global.u64   %rd66, %rd24;\n"
    "  mul.wide.u32   %rd67, %r67, 4;\n"
    "  add.s64   %rd68, %rd66, %rd67;\n"
    "  st.global.f32   [%rd68], %f166;\n"
    "  bra.uni   $L__BB7_34;\n"
    "$L__BB7_33:\n"
    "  cvt.rn.bf16.f32 %rs6, %f166;\n"
    "  cvta.to.global.u64   %rd69, %rd24;\n"
    "  mul.wide.u32   %rd70, %r67, 2;\n"
    "  add.s64   %rd71, %rd69, %rd70;\n"
    "  st.global.u16   [%rd71], %rs6;\n"
    "$L__BB7_34:\n"
    "  ret;\n"
    "}\n"
    ".visible .entry awq_w4_gemm_m16(\n"
    "  .param .u64 awq_w4_gemm_m16_param_0,\n"
    "  .param .u64 awq_w4_gemm_m16_param_1,\n"
    "  .param .u64 awq_w4_gemm_m16_param_2,\n"
    "  .param .u64 awq_w4_gemm_m16_param_3,\n"
    "  .param .u64 awq_w4_gemm_m16_param_4,\n"
    "  .param .u64 awq_w4_gemm_m16_param_5,\n"
    "  .param .u64 awq_w4_gemm_m16_param_6,\n"
    "  .param .u64 awq_w4_gemm_m16_param_7,\n"
    "  .param .u64 awq_w4_gemm_m16_param_8,\n"
    "  .param .u32 awq_w4_gemm_m16_param_9,\n"
    "  .param .u32 awq_w4_gemm_m16_param_10,\n"
    "  .param .u32 awq_w4_gemm_m16_param_11,\n"
    "  .param .u32 awq_w4_gemm_m16_param_12,\n"
    "  .param .u32 awq_w4_gemm_m16_param_13\n"
    ")\n"
    ".maxntid 256, 1, 1\n"
    "{\n"
    "  .reg .pred   %p<66>;\n"
    "  .reg .b16   %rs<8>;\n"
    "  .reg .f32   %f<380>;\n"
    "  .reg .b32   %r<818>;\n"
    "  .reg .b64   %rd<331>;\n"
    "  .shared .align 16 .b8 _ZZ15awq_w4_gemm_m16E2xs[8704];\n"
    "  .shared .align 4 .u32 _ZZ15awq_w4_gemm_m16E6s_last;\n"
    "  ld.param.u64   %rd35, [awq_w4_gemm_m16_param_0];\n"
    "  ld.param.u64   %rd36, [awq_w4_gemm_m16_param_1];\n"
    "  ld.param.u64   %rd37, [awq_w4_gemm_m16_param_2];\n"
    "  ld.param.u64   %rd38, [awq_w4_gemm_m16_param_3];\n"
    "  ld.param.u64   %rd39, [awq_w4_gemm_m16_param_4];\n"
    "  ld.param.u64   %rd40, [awq_w4_gemm_m16_param_5];\n"
    "  ld.param.u64   %rd41, [awq_w4_gemm_m16_param_6];\n"
    "  ld.param.u64   %rd42, [awq_w4_gemm_m16_param_7];\n"
    "  ld.param.u32   %r111, [awq_w4_gemm_m16_param_9];\n"
    "  ld.param.u32   %r112, [awq_w4_gemm_m16_param_10];\n"
    "  ld.param.u32   %r113, [awq_w4_gemm_m16_param_11];\n"
    "  ld.param.u32   %r114, [awq_w4_gemm_m16_param_12];\n"
    "  ld.param.u32   %r115, [awq_w4_gemm_m16_param_13];\n"
    "  mov.u32 %r814, %tid.x;\n"
    "  and.b32    %r2, %r814, 31;\n"
    "  mov.u32 %r117, %ctaid.z;\n"
    "  shl.b32   %r3, %r117, 4;\n"
    "  max.u32   %r119, %r3, %r111;\n"
    "  sub.s32   %r120, %r119, %r3;\n"
    "  min.u32   %r4, %r120, 16;\n"
    "  mov.u32 %r118, %ctaid.y;\n"
    "  shr.u32   %r121, %r113, 7;\n"
    "  cvt.u64.u32   %rd1, %r121;\n"
    "  cvt.u64.u32   %rd2, %r118;\n"
    "  mul.wide.u32   %rd3, %r118, %r121;\n"
    "  cvt.u64.u32   %rd4, %r115;\n"
    "  and.b64    %rd44, %rd3, 144115183780888576;\n"
    "  setp.eq.s64   %p2, %rd44, 0;\n"
    "  @%p2 bra   $L__BB8_2;\n"
    "  div.u64   %rd329, %rd3, %rd4;\n"
    "  bra.uni   $L__BB8_3;\n"
    "$L__BB8_2:\n"
    "  cvt.u32.u64   %r122, %rd4;\n"
    "  cvt.u32.u64   %r123, %rd3;\n"
    "  div.u32   %r124, %r123, %r122;\n"
    "  cvt.u64.u32   %rd329, %r124;\n"
    "$L__BB8_3:\n"
    "  cvt.u32.u64   %r5, %rd329;\n"
    "  cvt.u32.u64   %r125, %rd2;\n"
    "  add.s32   %r126, %r125, 1;\n"
    "  cvt.u64.u32   %rd45, %r126;\n"
    "  mul.lo.s64   %rd8, %rd45, %rd1;\n"
    "  and.b64    %rd46, %rd8, 144115183780888576;\n"
    "  setp.eq.s64   %p3, %rd46, 0;\n"
    "  @%p3 bra   $L__BB8_5;\n"
    "  div.u64   %rd330, %rd8, %rd4;\n"
    "  bra.uni   $L__BB8_6;\n"
    "$L__BB8_5:\n"
    "  cvt.u32.u64   %r127, %rd4;\n"
    "  cvt.u32.u64   %r128, %rd8;\n"
    "  div.u32   %r129, %r128, %r127;\n"
    "  cvt.u64.u32   %rd330, %r129;\n"
    "$L__BB8_6:\n"
    "  cvt.u32.u64   %r6, %rd330;\n"
    "  mov.u32   %r130, 16;\n"
    "  sub.s32   %r7, %r130, %r4;\n"
    "  setp.eq.s32   %p4, %r7, 0;\n"
    "  @%p4 bra   $L__BB8_10;\n"
    "  shl.b32   %r8, %r7, 5;\n"
    "  setp.ge.u32   %p5, %r814, %r8;\n"
    "  @%p5 bra   $L__BB8_10;\n"
    "  shl.b32   %r9, %r7, 4;\n"
    "  mov.u32   %r773, %r814;\n"
    "$L__BB8_9:\n"
    "  div.u32   %r131, %r773, %r9;\n"
    "  mul.lo.s32   %r132, %r131, %r9;\n"
    "  sub.s32   %r133, %r773, %r132;\n"
    "  shr.u32   %r134, %r133, 4;\n"
    "  add.s32   %r135, %r134, %r4;\n"
    "  shl.b32   %r136, %r133, 3;\n"
    "  and.b32    %r137, %r136, 120;\n"
    "  mad.lo.s32   %r138, %r135, 136, %r137;\n"
    "  shl.b32   %r139, %r138, 1;\n"
    "  mov.u32   %r140, _ZZ15awq_w4_gemm_m16E2xs;\n"
    "  mad.lo.s32   %r141, %r131, 4352, %r140;\n"
    "  add.s32   %r142, %r141, %r139;\n"
    "  mov.u32   %r143, 0;\n"
    "  st.shared.v4.u32   [%r142], {%r143, %r143, %r143, %r143};\n"
    "  add.s32   %r773, %r773, 256;\n"
    "  setp.lt.u32   %p6, %r773, %r8;\n"
    "  @%p6 bra   $L__BB8_9;\n"
    "$L__BB8_10:\n"
    "  mov.u32 %r144, %ctaid.x;\n"
    "  shl.b32   %r153, %r144, 4;\n"
    "  shr.u32   %r154, %r814, 4;\n"
    "  and.b32    %r155, %r154, 268435454;\n"
    "  add.s32   %r12, %r153, %r155;\n"
    "  or.b32    %r13, %r12, 1;\n"
    "  shr.u32   %r14, %r112, 3;\n"
    "  setp.ge.u32   %p7, %r5, %r6;\n"
    "  mov.u32   %r795, 0;\n"
    "  mov.u32   %r794, %r795;\n"
    "  mov.u32   %r793, %r795;\n"
    "  mov.u32   %r792, %r795;\n"
    "  mov.u32   %r791, %r795;\n"
    "  mov.u32   %r790, %r795;\n"
    "  mov.u32   %r789, %r795;\n"
    "  mov.u32   %r788, %r795;\n"
    "  @%p7 bra   $L__BB8_18;\n"
    "  shl.b32   %r15, %r4, 4;\n"
    "  setp.ge.u32   %p8, %r814, %r15;\n"
    "  @%p8 bra   $L__BB8_14;\n"
    "  cvt.u64.u32   %rd12, %r113;\n"
    "  shl.b64   %rd47, %rd329, 7;\n"
    "  and.b64    %rd13, %rd47, 549755813760;\n"
    "  mov.u32   %r774, %r814;\n"
    "$L__BB8_13:\n"
    "  shr.u32   %r158, %r774, 4;\n"
    "  shl.b32   %r159, %r774, 3;\n"
    "  and.b32    %r160, %r159, 120;\n"
    "  mad.lo.s32   %r161, %r158, 136, %r160;\n"
    "  mul.wide.u32   %rd50, %r161, 2;\n"
    "  mov.u32   %r162, _ZZ15awq_w4_gemm_m16E2xs;\n"
    "  { .reg .b64 %tmp;\n"
    "    cvt.u64.u32   %tmp, %r162;\n"
    "    cvta.shared.u64   %rd51, %tmp; }\n"
    "  add.s64   %rd48, %rd51, %rd50;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd48; cvt.u32.u64 %r156, t; }\n"
    "  add.s32   %r163, %r158, %r3;\n"
    "  cvt.u64.u32   %rd52, %r163;\n"
    "  mul.lo.s64   %rd53, %rd52, %rd12;\n"
    "  cvt.u64.u32   %rd54, %r160;\n"
    "  add.s64   %rd55, %rd13, %rd54;\n"
    "  add.s64   %rd56, %rd55, %rd53;\n"
    "  shl.b64   %rd57, %rd56, 1;\n"
    "  add.s64   %rd49, %rd35, %rd57;\n"
    "  cp.async.ca.shared.global [%r156], [%rd49], 16;\n"
    "  add.s32   %r774, %r774, 256;\n"
    "  setp.lt.u32   %p9, %r774, %r15;\n"
    "  @%p9 bra   $L__BB8_13;\n"
    "$L__BB8_14:\n"
    "  setp.ge.u32   %p10, %r12, %r14;\n"
    "  cp.async.commit_group;\n"
    "  mov.u32   %r795, 0;\n"
    "  mov.u32   %r791, %r795;\n"
    "  mov.u32   %r790, %r795;\n"
    "  mov.u32   %r789, %r795;\n"
    "  mov.u32   %r788, %r795;\n"
    "  @%p10 bra   $L__BB8_16;\n"
    "  cvt.u64.u32   %rd59, %r12;\n"
    "  mul.lo.s64   %rd60, %rd59, %rd1;\n"
    "  and.b64    %rd61, %rd329, 4294967295;\n"
    "  add.s64   %rd62, %rd60, %rd61;\n"
    "  shl.b64   %rd63, %rd62, 5;\n"
    "  cvt.u64.u32   %rd64, %r2;\n"
    "  or.b64    %rd65, %rd63, %rd64;\n"
    "  shl.b64   %rd66, %rd65, 4;\n"
    "  add.s64   %rd58, %rd36, %rd66;\n"
    "  ld.global.cs.v4.u32 {%r791, %r790, %r789, %r788}, [%rd58];\n"
    "$L__BB8_16:\n"
    "  setp.ge.u32   %p11, %r13, %r14;\n"
    "  mov.u32   %r794, %r795;\n"
    "  mov.u32   %r793, %r795;\n"
    "  mov.u32   %r792, %r795;\n"
    "  @%p11 bra   $L__BB8_18;\n"
    "  cvt.u64.u32   %rd68, %r13;\n"
    "  mul.lo.s64   %rd69, %rd68, %rd1;\n"
    "  and.b64    %rd70, %rd329, 4294967295;\n"
    "  add.s64   %rd71, %rd69, %rd70;\n"
    "  shl.b64   %rd72, %rd71, 5;\n"
    "  cvt.u64.u32   %rd73, %r2;\n"
    "  or.b64    %rd74, %rd72, %rd73;\n"
    "  shl.b64   %rd75, %rd74, 4;\n"
    "  add.s64   %rd67, %rd36, %rd75;\n"
    "  ld.global.cs.v4.u32 {%r795, %r794, %r793, %r792}, [%rd67];\n"
    "$L__BB8_18:\n"
    "  shl.b32   %r180, %r814, 1;\n"
    "  and.b32    %r181, %r180, 6;\n"
    "  shl.b32   %r182, %r12, 3;\n"
    "  or.b32    %r38, %r182, %r181;\n"
    "  mov.f32   %f354, 0f00000000;\n"
    "  mov.f32   %f353, %f354;\n"
    "  mov.f32   %f352, %f354;\n"
    "  mov.f32   %f351, %f354;\n"
    "  mov.f32   %f358, %f354;\n"
    "  mov.f32   %f357, %f354;\n"
    "  mov.f32   %f356, %f354;\n"
    "  mov.f32   %f355, %f354;\n"
    "  @%p7 bra   $L__BB8_45;\n"
    "  mov.f32   %f351, 0f00000000;\n"
    "  mov.f32   %f352, %f351;\n"
    "  mov.f32   %f353, %f351;\n"
    "  mov.f32   %f354, %f351;\n"
    "  mov.f32   %f355, %f351;\n"
    "  mov.f32   %f356, %f351;\n"
    "  mov.f32   %f357, %f351;\n"
    "  mov.f32   %f358, %f351;\n"
    "  mov.u32   %r787, %r5;\n"
    "$L__BB8_20:\n"
    "  mov.u32   %r47, %r795;\n"
    "  mov.u32   %r46, %r794;\n"
    "  mov.u32   %r45, %r793;\n"
    "  mov.u32   %r44, %r792;\n"
    "  mov.u32   %r43, %r791;\n"
    "  mov.u32   %r42, %r790;\n"
    "  mov.u32   %r41, %r789;\n"
    "  mov.u32   %r40, %r788;\n"
    "  sub.s32   %r183, %r787, %r5;\n"
    "  and.b32    %r48, %r183, 1;\n"
    "  add.s32   %r184, %r787, 1;\n"
    "  setp.lt.u32   %p13, %r184, %r6;\n"
    "  @%p13 bra   $L__BB8_22;\n"
    "  bra.uni   $L__BB8_21;\n"
    "$L__BB8_22:\n"
    "  shl.b32   %r49, %r4, 4;\n"
    "  setp.ge.u32   %p14, %r814, %r49;\n"
    "  @%p14 bra   $L__BB8_30;\n"
    "  mov.u32   %r196, -17;\n"
    "  sub.s32   %r197, %r196, %r814;\n"
    "  not.b32   %r199, %r119;\n"
    "  add.s32   %r200, %r3, %r199;\n"
    "  max.u32   %r201, %r200, -17;\n"
    "  shl.b32   %r202, %r201, 4;\n"
    "  sub.s32   %r203, %r197, %r202;\n"
    "  shr.u32   %r204, %r203, 8;\n"
    "  add.s32   %r205, %r204, 1;\n"
    "  and.b32    %r206, %r205, 3;\n"
    "  setp.eq.s32   %p15, %r206, 0;\n"
    "  xor.b32    %r207, %r48, 1;\n"
    "  cvt.u64.u32   %rd14, %r207;\n"
    "  add.s32   %r208, %r787, 1;\n"
    "  mul.wide.u32   %rd15, %r208, 128;\n"
    "  mov.u32   %r796, %r814;\n"
    "  @%p15 bra   $L__BB8_27;\n"
    "  setp.eq.s32   %p16, %r206, 1;\n"
    "  shl.b32   %r223, %r814, 3;\n"
    "  and.b32    %r224, %r223, 120;\n"
    "  mad.lo.s32   %r225, %r154, 136, %r224;\n"
    "  mul.lo.s64   %rd78, %rd14, 4352;\n"
    "  mov.u32   %r226, _ZZ15awq_w4_gemm_m16E2xs;\n"
    "  { .reg .b64 %tmp;\n"
    "    cvt.u64.u32   %tmp, %r226;\n"
    "    cvta.shared.u64   %rd79, %tmp; }\n"
    "  add.s64   %rd80, %rd79, %rd78;\n"
    "  mul.wide.u32   %rd81, %r225, 2;\n"
    "  add.s64   %rd76, %rd80, %rd81;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd76; cvt.u32.u64 %r209, t; }\n"
    "  cvt.u64.u32   %rd82, %r224;\n"
    "  add.s64   %rd16, %rd15, %rd82;\n"
    "  add.s32   %r227, %r154, %r3;\n"
    "  mul.wide.u32   %rd83, %r227, %r113;\n"
    "  add.s64   %rd84, %rd16, %rd83;\n"
    "  shl.b64   %rd85, %rd84, 1;\n"
    "  add.s64   %rd77, %rd35, %rd85;\n"
    "  cp.async.ca.shared.global [%r209], [%rd77], 16;\n"
    "  add.s32   %r796, %r814, 256;\n"
    "  @%p16 bra   $L__BB8_27;\n"
    "  mov.u32   %r230, -17;\n"
    "  sub.s32   %r231, %r230, %r814;\n"
    "  sub.s32   %r237, %r231, %r202;\n"
    "  shr.u32   %r238, %r237, 8;\n"
    "  add.s32   %r239, %r238, 1;\n"
    "  and.b32    %r240, %r239, 3;\n"
    "  setp.eq.s32   %p17, %r240, 2;\n"
    "  add.s32   %r241, %r814, 256;\n"
    "  shr.u32   %r242, %r241, 4;\n"
    "  shl.b32   %r243, %r241, 3;\n"
    "  and.b32    %r244, %r243, 120;\n"
    "  mad.lo.s32   %r245, %r242, 136, %r244;\n"
    "  mul.wide.u32   %rd91, %r245, 2;\n"
    "  add.s64   %rd86, %rd80, %rd91;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd86; cvt.u32.u64 %r228, t; }\n"
    "  add.s32   %r247, %r242, %r3;\n"
    "  mul.wide.u32   %rd92, %r247, %r113;\n"
    "  add.s64   %rd93, %rd16, %rd92;\n"
    "  shl.b64   %rd94, %rd93, 1;\n"
    "  add.s64   %rd87, %rd35, %rd94;\n"
    "  cp.async.ca.shared.global [%r228], [%rd87], 16;\n"
    "  add.s32   %r796, %r814, 512;\n"
    "  @%p17 bra   $L__BB8_27;\n"
    "  add.s32   %r250, %r814, 512;\n"
    "  shr.u32   %r251, %r250, 4;\n"
    "  shl.b32   %r252, %r250, 3;\n"
    "  and.b32    %r253, %r252, 120;\n"
    "  mad.lo.s32   %r254, %r251, 136, %r253;\n"
    "  mul.wide.u32   %rd100, %r254, 2;\n"
    "  add.s64   %rd95, %rd80, %rd100;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd95; cvt.u32.u64 %r248, t; }\n"
    "  add.s32   %r256, %r251, %r3;\n"
    "  mul.wide.u32   %rd101, %r256, %r113;\n"
    "  add.s64   %rd102, %rd16, %rd101;\n"
    "  shl.b64   %rd103, %rd102, 1;\n"
    "  add.s64   %rd96, %rd35, %rd103;\n"
    "  cp.async.ca.shared.global [%r248], [%rd96], 16;\n"
    "  add.s32   %r796, %r814, 768;\n"
    "$L__BB8_27:\n"
    "  setp.lt.u32   %p18, %r203, 768;\n"
    "  @%p18 bra   $L__BB8_30;\n"
    "  shl.b32   %r265, %r796, 3;\n"
    "  and.b32    %r54, %r265, 120;\n"
    "  cvt.u64.u32   %rd104, %r54;\n"
    "  add.s64   %rd17, %rd15, %rd104;\n"
    "  cvt.u64.u32   %rd18, %r113;\n"
    "$L__BB8_29:\n"
    "  shr.u32   %r274, %r796, 4;\n"
    "  mad.lo.s32   %r275, %r274, 136, %r54;\n"
    "  mul.lo.s64   %rd113, %rd14, 4352;\n"
    "  mov.u32   %r276, _ZZ15awq_w4_gemm_m16E2xs;\n"
    "  { .reg .b64 %tmp;\n"
    "    cvt.u64.u32   %tmp, %r276;\n"
    "    cvta.shared.u64   %rd114, %tmp; }\n"
    "  add.s64   %rd115, %rd114, %rd113;\n"
    "  mul.wide.u32   %rd116, %r275, 2;\n"
    "  add.s64   %rd105, %rd115, %rd116;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd105; cvt.u32.u64 %r266, t; }\n"
    "  add.s32   %r277, %r274, %r3;\n"
    "  cvt.u64.u32   %rd117, %r277;\n"
    "  mul.lo.s64   %rd118, %rd117, %rd18;\n"
    "  add.s64   %rd119, %rd17, %rd118;\n"
    "  shl.b64   %rd120, %rd119, 1;\n"
    "  add.s64   %rd106, %rd35, %rd120;\n"
    "  cp.async.ca.shared.global [%r266], [%rd106], 16;\n"
    "  add.s32   %r278, %r796, 256;\n"
    "  shr.u32   %r279, %r278, 4;\n"
    "  mad.lo.s32   %r280, %r279, 136, %r54;\n"
    "  mul.wide.u32   %rd121, %r280, 2;\n"
    "  add.s64   %rd107, %rd115, %rd121;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd107; cvt.u32.u64 %r268, t; }\n"
    "  add.s32   %r281, %r279, %r3;\n"
    "  cvt.u64.u32   %rd122, %r281;\n"
    "  mul.lo.s64   %rd123, %rd122, %rd18;\n"
    "  add.s64   %rd124, %rd17, %rd123;\n"
    "  shl.b64   %rd125, %rd124, 1;\n"
    "  add.s64   %rd108, %rd35, %rd125;\n"
    "  cp.async.ca.shared.global [%r268], [%rd108], 16;\n"
    "  add.s32   %r282, %r796, 512;\n"
    "  shr.u32   %r283, %r282, 4;\n"
    "  mad.lo.s32   %r284, %r283, 136, %r54;\n"
    "  mul.wide.u32   %rd126, %r284, 2;\n"
    "  add.s64   %rd109, %rd115, %rd126;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd109; cvt.u32.u64 %r270, t; }\n"
    "  add.s32   %r285, %r283, %r3;\n"
    "  cvt.u64.u32   %rd127, %r285;\n"
    "  mul.lo.s64   %rd128, %rd127, %rd18;\n"
    "  add.s64   %rd129, %rd17, %rd128;\n"
    "  shl.b64   %rd130, %rd129, 1;\n"
    "  add.s64   %rd110, %rd35, %rd130;\n"
    "  cp.async.ca.shared.global [%r270], [%rd110], 16;\n"
    "  add.s32   %r286, %r796, 768;\n"
    "  shr.u32   %r287, %r286, 4;\n"
    "  mad.lo.s32   %r288, %r287, 136, %r54;\n"
    "  mul.wide.u32   %rd131, %r288, 2;\n"
    "  add.s64   %rd111, %rd115, %rd131;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd111; cvt.u32.u64 %r272, t; }\n"
    "  add.s32   %r289, %r287, %r3;\n"
    "  cvt.u64.u32   %rd132, %r289;\n"
    "  mul.lo.s64   %rd133, %rd132, %rd18;\n"
    "  add.s64   %rd134, %rd17, %rd133;\n"
    "  shl.b64   %rd135, %rd134, 1;\n"
    "  add.s64   %rd112, %rd35, %rd135;\n"
    "  cp.async.ca.shared.global [%r272], [%rd112], 16;\n"
    "  add.s32   %r796, %r796, 1024;\n"
    "  setp.lt.u32   %p19, %r796, %r49;\n"
    "  @%p19 bra   $L__BB8_29;\n"
    "$L__BB8_30:\n"
    "  setp.ge.u32   %p20, %r12, %r14;\n"
    "  cp.async.commit_group;\n"
    "  mov.u32   %r795, 0;\n"
    "  mov.u32   %r791, %r795;\n"
    "  mov.u32   %r790, %r795;\n"
    "  mov.u32   %r789, %r795;\n"
    "  mov.u32   %r788, %r795;\n"
    "  @%p20 bra   $L__BB8_32;\n"
    "  add.s32   %r299, %r787, 1;\n"
    "  cvt.u64.u32   %rd137, %r299;\n"
    "  mul.wide.u32   %rd138, %r12, %r121;\n"
    "  add.s64   %rd139, %rd138, %rd137;\n"
    "  shl.b64   %rd140, %rd139, 5;\n"
    "  cvt.u64.u32   %rd141, %r2;\n"
    "  or.b64    %rd142, %rd140, %rd141;\n"
    "  shl.b64   %rd143, %rd142, 4;\n"
    "  add.s64   %rd136, %rd36, %rd143;\n"
    "  ld.global.cs.v4.u32 {%r791, %r790, %r789, %r788}, [%rd136];\n"
    "$L__BB8_32:\n"
    "  setp.ge.u32   %p21, %r13, %r14;\n"
    "  mov.u32   %r794, %r795;\n"
    "  mov.u32   %r793, %r795;\n"
    "  mov.u32   %r792, %r795;\n"
    "  @%p21 bra   $L__BB8_34;\n"
    "  add.s32   %r311, %r787, 1;\n"
    "  cvt.u64.u32   %rd145, %r311;\n"
    "  mul.wide.u32   %rd146, %r13, %r121;\n"
    "  add.s64   %rd147, %rd146, %rd145;\n"
    "  shl.b64   %rd148, %rd147, 5;\n"
    "  cvt.u64.u32   %rd149, %r2;\n"
    "  or.b64    %rd150, %rd148, %rd149;\n"
    "  shl.b64   %rd151, %rd150, 4;\n"
    "  add.s64   %rd144, %rd36, %rd151;\n"
    "  ld.global.cs.v4.u32 {%r795, %r794, %r793, %r792}, [%rd144];\n"
    "$L__BB8_34:\n"
    "  cp.async.wait_group 1;\n"
    "  bra.uni   $L__BB8_35;\n"
    "$L__BB8_21:\n"
    "  cp.async.wait_group 0;\n"
    "  mov.u32   %r791, 0;\n"
    "  mov.u32   %r790, %r791;\n"
    "  mov.u32   %r789, %r791;\n"
    "  mov.u32   %r788, %r791;\n"
    "  mov.u32   %r795, %r791;\n"
    "  mov.u32   %r794, %r791;\n"
    "  mov.u32   %r793, %r791;\n"
    "  mov.u32   %r792, %r791;\n"
    "$L__BB8_35:\n"
    "  setp.ge.u32   %p22, %r12, %r14;\n"
    "  bar.sync 0;\n"
    "  @%p22 bra   $L__BB8_44;\n"
    "  setp.ge.u32   %p23, %r13, %r14;\n"
    "  shr.u32   %r318, %r2, 1;\n"
    "  and.b32    %r319, %r318, 8;\n"
    "  and.b32    %r320, %r814, 15;\n"
    "  mad.lo.s32   %r321, %r320, 136, %r319;\n"
    "  mul.wide.u32   %rd153, %r48, 4352;\n"
    "  mov.u32   %r322, _ZZ15awq_w4_gemm_m16E2xs;\n"
    "  { .reg .b64 %tmp;\n"
    "    cvt.u64.u32   %tmp, %r322;\n"
    "    cvta.shared.u64   %rd154, %tmp; }\n"
    "  add.s64   %rd155, %rd154, %rd153;\n"
    "  mul.wide.u32   %rd156, %r321, 2;\n"
    "  add.s64   %rd152, %rd155, %rd156;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd152; cvt.u32.u64 %r315, t; }\n"
    "  mul.wide.u32   %rd19, %r787, %r112;\n"
    "  cvt.u64.u32   %rd157, %r38;\n"
    "  add.s64   %rd158, %rd19, %rd157;\n"
    "  cvta.to.global.u64   %rd159, %rd37;\n"
    "  shl.b64   %rd160, %rd158, 2;\n"
    "  add.s64   %rd161, %rd159, %rd160;\n"
    "  cvta.to.global.u64   %rd162, %rd38;\n"
    "  add.s64   %rd163, %rd162, %rd158;\n"
    "  ld.global.u8   %rs1, [%rd163];\n"
    "  ld.global.f32   %f9, [%rd161];\n"
    "  ld.global.u8   %rs2, [%rd163+1];\n"
    "  ld.global.f32   %f10, [%rd161+4];\n"
    "  mov.f32   %f349, 0f00000000;\n"
    "  mov.f32   %f345, %f349;\n"
    "  mov.f32   %f346, %f349;\n"
    "  mov.f32   %f347, %f349;\n"
    "  mov.f32   %f348, %f349;\n"
    "  @%p23 bra   $L__BB8_38;\n"
    "  add.s32   %r323, %r38, 8;\n"
    "  cvt.u64.u32   %rd164, %r323;\n"
    "  add.s64   %rd165, %rd19, %rd164;\n"
    "  shl.b64   %rd167, %rd165, 2;\n"
    "  add.s64   %rd168, %rd159, %rd167;\n"
    "  add.s64   %rd170, %rd162, %rd165;\n"
    "  ld.global.u8   %rs3, [%rd170];\n"
    "  cvt.rn.f32.u16   %f101, %rs3;\n"
    "  mov.f32   %f102, 0f41000000;\n"
    "  sub.f32   %f103, %f102, %f101;\n"
    "  ld.global.f32   %f345, [%rd168];\n"
    "  mul.f32   %f347, %f345, %f103;\n"
    "  ld.global.u8   %rs4, [%rd170+1];\n"
    "  cvt.rn.f32.u16   %f104, %rs4;\n"
    "  sub.f32   %f105, %f102, %f104;\n"
    "  ld.global.f32   %f346, [%rd168+4];\n"
    "  mul.f32   %f348, %f346, %f105;\n"
    "$L__BB8_38:\n"
    "  shr.u32   %r656, %r2, 2;\n"
    "  setp.ge.u32   %p24, %r656, %r4;\n"
    "  lop3.b32 %r324, %r43, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r327, %r43, 4;\n"
    "  lop3.b32 %r326, %r327, 0x000f000f, 0x43004300, 0xea;\n"
    "  mov.u32   %r633, 1065369472;\n"
    "  mov.u32   %r634, -1022835960;\n"
    "  fma.rn.bf16x2 %r328, %r324, %r633, %r634;\n"
    "  fma.rn.bf16x2 %r332, %r326, %r633, %r634;\n"
    "  lop3.b32 %r336, %r47, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r339, %r47, 4;\n"
    "  lop3.b32 %r338, %r339, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r340, %r336, %r633, %r634;\n"
    "  fma.rn.bf16x2 %r344, %r338, %r633, %r634;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r348, %r349, %r350, %r351}, [%r315];\n"
    "  mov.f32   %f122, %f349;\n"
    "  mov.f32   %f123, %f349;\n"
    "  mov.f32   %f124, %f349;\n"
    "  mov.f32   %f125, %f349;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f122, %f123, %f124, %f125}, {%r348, %r349, %r350, %r351}, {%r328, %r332}, {%f122, %f123, %f124, %f125};\n"
    "  mov.f32   %f130, %f349;\n"
    "  mov.f32   %f131, %f349;\n"
    "  mov.f32   %f132, %f349;\n"
    "  mov.f32   %f133, %f349;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f130, %f131, %f132, %f133}, {%r348, %r349, %r350, %r351}, {%r340, %r344}, {%f130, %f131, %f132, %f133};\n"
    "  shr.u32   %r366, %r43, 8;\n"
    "  lop3.b32 %r365, %r366, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r368, %r43, 12;\n"
    "  lop3.b32 %r367, %r368, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r369, %r365, %r633, %r634;\n"
    "  fma.rn.bf16x2 %r373, %r367, %r633, %r634;\n"
    "  shr.u32   %r378, %r47, 8;\n"
    "  lop3.b32 %r377, %r378, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r380, %r47, 12;\n"
    "  lop3.b32 %r379, %r380, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r381, %r377, %r633, %r634;\n"
    "  fma.rn.bf16x2 %r385, %r379, %r633, %r634;\n"
    "  add.s32   %r393, %r315, 32;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r389, %r390, %r391, %r392}, [%r393];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f122, %f123, %f124, %f125}, {%r389, %r390, %r391, %r392}, {%r369, %r373}, {%f122, %f123, %f124, %f125};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f130, %f131, %f132, %f133}, {%r389, %r390, %r391, %r392}, {%r381, %r385}, {%f130, %f131, %f132, %f133};\n"
    "  lop3.b32 %r406, %r42, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r409, %r42, 4;\n"
    "  lop3.b32 %r408, %r409, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r410, %r406, %r633, %r634;\n"
    "  fma.rn.bf16x2 %r414, %r408, %r633, %r634;\n"
    "  lop3.b32 %r418, %r46, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r421, %r46, 4;\n"
    "  lop3.b32 %r420, %r421, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r422, %r418, %r633, %r634;\n"
    "  fma.rn.bf16x2 %r426, %r420, %r633, %r634;\n"
    "  add.s32   %r434, %r315, 64;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r430, %r431, %r432, %r433}, [%r434];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f122, %f123, %f124, %f125}, {%r430, %r431, %r432, %r433}, {%r410, %r414}, {%f122, %f123, %f124, %f125};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f130, %f131, %f132, %f133}, {%r430, %r431, %r432, %r433}, {%r422, %r426}, {%f130, %f131, %f132, %f133};\n"
    "  shr.u32   %r448, %r42, 8;\n"
    "  lop3.b32 %r447, %r448, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r450, %r42, 12;\n"
    "  lop3.b32 %r449, %r450, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r451, %r447, %r633, %r634;\n"
    "  fma.rn.bf16x2 %r455, %r449, %r633, %r634;\n"
    "  shr.u32   %r460, %r46, 8;\n"
    "  lop3.b32 %r459, %r460, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r462, %r46, 12;\n"
    "  lop3.b32 %r461, %r462, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r463, %r459, %r633, %r634;\n"
    "  fma.rn.bf16x2 %r467, %r461, %r633, %r634;\n"
    "  add.s32   %r475, %r315, 96;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r471, %r472, %r473, %r474}, [%r475];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f122, %f123, %f124, %f125}, {%r471, %r472, %r473, %r474}, {%r451, %r455}, {%f122, %f123, %f124, %f125};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f130, %f131, %f132, %f133}, {%r471, %r472, %r473, %r474}, {%r463, %r467}, {%f130, %f131, %f132, %f133};\n"
    "  lop3.b32 %r488, %r41, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r491, %r41, 4;\n"
    "  lop3.b32 %r490, %r491, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r492, %r488, %r633, %r634;\n"
    "  fma.rn.bf16x2 %r496, %r490, %r633, %r634;\n"
    "  lop3.b32 %r500, %r45, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r503, %r45, 4;\n"
    "  lop3.b32 %r502, %r503, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r504, %r500, %r633, %r634;\n"
    "  fma.rn.bf16x2 %r508, %r502, %r633, %r634;\n"
    "  add.s32   %r516, %r315, 128;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r512, %r513, %r514, %r515}, [%r516];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f122, %f123, %f124, %f125}, {%r512, %r513, %r514, %r515}, {%r492, %r496}, {%f122, %f123, %f124, %f125};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f130, %f131, %f132, %f133}, {%r512, %r513, %r514, %r515}, {%r504, %r508}, {%f130, %f131, %f132, %f133};\n"
    "  shr.u32   %r530, %r41, 8;\n"
    "  lop3.b32 %r529, %r530, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r532, %r41, 12;\n"
    "  lop3.b32 %r531, %r532, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r533, %r529, %r633, %r634;\n"
    "  fma.rn.bf16x2 %r537, %r531, %r633, %r634;\n"
    "  shr.u32   %r542, %r45, 8;\n"
    "  lop3.b32 %r541, %r542, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r544, %r45, 12;\n"
    "  lop3.b32 %r543, %r544, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r545, %r541, %r633, %r634;\n"
    "  fma.rn.bf16x2 %r549, %r543, %r633, %r634;\n"
    "  add.s32   %r557, %r315, 160;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r553, %r554, %r555, %r556}, [%r557];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f122, %f123, %f124, %f125}, {%r553, %r554, %r555, %r556}, {%r533, %r537}, {%f122, %f123, %f124, %f125};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f130, %f131, %f132, %f133}, {%r553, %r554, %r555, %r556}, {%r545, %r549}, {%f130, %f131, %f132, %f133};\n"
    "  lop3.b32 %r570, %r40, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r573, %r40, 4;\n"
    "  lop3.b32 %r572, %r573, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r574, %r570, %r633, %r634;\n"
    "  fma.rn.bf16x2 %r578, %r572, %r633, %r634;\n"
    "  lop3.b32 %r582, %r44, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r585, %r44, 4;\n"
    "  lop3.b32 %r584, %r585, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r586, %r582, %r633, %r634;\n"
    "  fma.rn.bf16x2 %r590, %r584, %r633, %r634;\n"
    "  add.s32   %r598, %r315, 192;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r594, %r595, %r596, %r597}, [%r598];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f122, %f123, %f124, %f125}, {%r594, %r595, %r596, %r597}, {%r574, %r578}, {%f122, %f123, %f124, %f125};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f130, %f131, %f132, %f133}, {%r594, %r595, %r596, %r597}, {%r586, %r590}, {%f130, %f131, %f132, %f133};\n"
    "  shr.u32   %r612, %r40, 8;\n"
    "  lop3.b32 %r611, %r612, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r614, %r40, 12;\n"
    "  lop3.b32 %r613, %r614, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r615, %r611, %r633, %r634;\n"
    "  fma.rn.bf16x2 %r619, %r613, %r633, %r634;\n"
    "  shr.u32   %r624, %r44, 8;\n"
    "  lop3.b32 %r623, %r624, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r626, %r44, 12;\n"
    "  lop3.b32 %r625, %r626, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r627, %r623, %r633, %r634;\n"
    "  fma.rn.bf16x2 %r631, %r625, %r633, %r634;\n"
    "  add.s32   %r639, %r315, 224;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r635, %r636, %r637, %r638}, [%r639];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f122, %f123, %f124, %f125}, {%r635, %r636, %r637, %r638}, {%r615, %r619}, {%f122, %f123, %f124, %f125};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f130, %f131, %f132, %f133}, {%r635, %r636, %r637, %r638}, {%r627, %r631}, {%f130, %f131, %f132, %f133};\n"
    "  @%p24 bra   $L__BB8_40;\n"
    "  shr.u32   %r771, %r2, 2;\n"
    "  cvta.to.global.u64   %rd171, %rd39;\n"
    "  mul.wide.u32   %rd172, %r787, %r111;\n"
    "  cvt.u64.u32   %rd173, %r3;\n"
    "  add.s64   %rd174, %rd172, %rd173;\n"
    "  cvt.u64.u32   %rd175, %r771;\n"
    "  add.s64   %rd176, %rd174, %rd175;\n"
    "  shl.b64   %rd177, %rd176, 2;\n"
    "  add.s64   %rd178, %rd171, %rd177;\n"
    "  ld.global.f32   %f349, [%rd178];\n"
    "$L__BB8_40:\n"
    "  shr.u32   %r768, %r2, 2;\n"
    "  or.b32    %r661, %r768, 8;\n"
    "  setp.ge.u32   %p25, %r661, %r4;\n"
    "  mov.f32   %f350, 0f00000000;\n"
    "  @%p25 bra   $L__BB8_42;\n"
    "  shr.u32   %r770, %r2, 2;\n"
    "  cvta.to.global.u64   %rd179, %rd39;\n"
    "  mul.wide.u32   %rd180, %r787, %r111;\n"
    "  cvt.u64.u32   %rd181, %r3;\n"
    "  add.s64   %rd182, %rd180, %rd181;\n"
    "  cvt.u64.u32   %rd183, %r770;\n"
    "  add.s64   %rd184, %rd182, %rd183;\n"
    "  shl.b64   %rd185, %rd184, 2;\n"
    "  add.s64   %rd186, %rd179, %rd185;\n"
    "  ld.global.f32   %f350, [%rd186+32];\n"
    "$L__BB8_42:\n"
    "  setp.ge.u32   %p64, %r13, %r14;\n"
    "  cvt.rn.f32.u16   %f268, %rs1;\n"
    "  mov.f32   %f269, 0f41000000;\n"
    "  sub.f32   %f270, %f269, %f268;\n"
    "  mul.f32   %f254, %f9, %f270;\n"
    "  cvt.rn.f32.u16   %f271, %rs2;\n"
    "  sub.f32   %f272, %f269, %f271;\n"
    "  mul.f32   %f262, %f10, %f272;\n"
    "  fma.rn.f32 %f236, %f349, %f254, %f358;\n"
    "  fma.rn.f32 %f358, %f122, %f9, %f236;\n"
    "  fma.rn.f32 %f244, %f349, %f262, %f357;\n"
    "  fma.rn.f32 %f357, %f123, %f10, %f244;\n"
    "  fma.rn.f32 %f252, %f350, %f254, %f356;\n"
    "  fma.rn.f32 %f356, %f124, %f9, %f252;\n"
    "  fma.rn.f32 %f260, %f350, %f262, %f355;\n"
    "  fma.rn.f32 %f355, %f125, %f10, %f260;\n"
    "  @%p64 bra   $L__BB8_44;\n"
    "  fma.rn.f32 %f273, %f349, %f347, %f354;\n"
    "  fma.rn.f32 %f354, %f130, %f345, %f273;\n"
    "  fma.rn.f32 %f281, %f349, %f348, %f353;\n"
    "  fma.rn.f32 %f353, %f131, %f346, %f281;\n"
    "  fma.rn.f32 %f289, %f350, %f347, %f352;\n"
    "  fma.rn.f32 %f352, %f132, %f345, %f289;\n"
    "  fma.rn.f32 %f297, %f350, %f348, %f351;\n"
    "  fma.rn.f32 %f351, %f133, %f346, %f297;\n"
    "$L__BB8_44:\n"
    "  add.s32   %r772, %r787, 1;\n"
    "  setp.lt.u32   %p65, %r772, %r6;\n"
    "  add.s32   %r787, %r787, 1;\n"
    "  bar.sync 0;\n"
    "  @%p65 bra   $L__BB8_20;\n"
    "$L__BB8_45:\n"
    "  setp.ge.u32   %p28, %r12, %r14;\n"
    "  @%p28 bra   $L__BB8_63;\n"
    "  setp.eq.s32   %p29, %r115, 1;\n"
    "  cvt.u64.u32   %rd20, %r112;\n"
    "  cvt.u64.u32   %rd21, %r38;\n"
    "  cvt.u64.u32   %rd187, %r111;\n"
    "  mul.lo.s64   %rd22, %rd2, %rd187;\n"
    "  @%p29 bra   $L__BB8_51;\n"
    "  bra.uni   $L__BB8_47;\n"
    "$L__BB8_51:\n"
    "  shr.u32   %r684, %r2, 2;\n"
    "  setp.ge.u32   %p32, %r684, %r4;\n"
    "  @%p32 bra   $L__BB8_57;\n"
    "  setp.eq.s64   %p33, %rd40, 0;\n"
    "  add.s32   %r690, %r684, %r3;\n"
    "  cvt.u64.u32   %rd202, %r690;\n"
    "  mul.lo.s64   %rd203, %rd202, %rd20;\n"
    "  add.s64   %rd23, %rd203, %rd21;\n"
    "  @%p33 bra   $L__BB8_54;\n"
    "  cvta.to.global.u64   %rd204, %rd40;\n"
    "  shl.b64   %rd205, %rd23, 1;\n"
    "  add.s64   %rd206, %rd204, %rd205;\n"
    "  ld.global.u32   %r693, [%rd206];\n"
    "  shl.b32   %r691, %r693, 16;\n"
    "  mov.b32 %f305, %r691;\n"
    "  add.f32   %f358, %f358, %f305;\n"
    "  and.b32    %r692, %r693, -65536;\n"
    "  mov.b32 %f306, %r692;\n"
    "  add.f32   %f357, %f357, %f306;\n"
    "$L__BB8_54:\n"
    "  setp.eq.s32   %p34, %r114, 0;\n"
    "  @%p34 bra   $L__BB8_56;\n"
    "  cvta.to.global.u64   %rd207, %rd41;\n"
    "  shl.b64   %rd208, %rd23, 2;\n"
    "  add.s64   %rd209, %rd207, %rd208;\n"
    "  st.global.f32   [%rd209], %f358;\n"
    "  st.global.f32   [%rd209+4], %f357;\n"
    "  bra.uni   $L__BB8_57;\n"
    "$L__BB8_47:\n"
    "  shr.u32   %r670, %r2, 2;\n"
    "  setp.ge.u32   %p30, %r670, %r4;\n"
    "  @%p30 bra   $L__BB8_49;\n"
    "  add.s32   %r676, %r670, %r3;\n"
    "  cvt.u64.u32   %rd188, %r676;\n"
    "  add.s64   %rd189, %rd22, %rd188;\n"
    "  mul.lo.s64   %rd190, %rd189, %rd20;\n"
    "  add.s64   %rd191, %rd190, %rd21;\n"
    "  cvta.to.global.u64   %rd192, %rd42;\n"
    "  shl.b64   %rd193, %rd191, 2;\n"
    "  add.s64   %rd194, %rd192, %rd193;\n"
    "  st.global.f32   [%rd194], %f358;\n"
    "  st.global.f32   [%rd194+4], %f357;\n"
    "$L__BB8_49:\n"
    "  or.b32    %r91, %r670, 8;\n"
    "  setp.ge.u32   %p31, %r91, %r4;\n"
    "  @%p31 bra   $L__BB8_63;\n"
    "  add.s32   %r682, %r91, %r3;\n"
    "  cvt.u64.u32   %rd195, %r682;\n"
    "  add.s64   %rd196, %rd22, %rd195;\n"
    "  mul.lo.s64   %rd197, %rd196, %rd20;\n"
    "  add.s64   %rd198, %rd197, %rd21;\n"
    "  cvta.to.global.u64   %rd199, %rd42;\n"
    "  shl.b64   %rd200, %rd198, 2;\n"
    "  add.s64   %rd201, %rd199, %rd200;\n"
    "  st.global.f32   [%rd201], %f356;\n"
    "  st.global.f32   [%rd201+4], %f355;\n"
    "  bra.uni   $L__BB8_63;\n"
    "$L__BB8_56:\n"
    "  cvta.to.global.u64   %rd210, %rd41;\n"
    "  cvt.rn.bf16x2.f32 %r694, %f357, %f358;\n"
    "  shl.b64   %rd211, %rd23, 1;\n"
    "  add.s64   %rd212, %rd210, %rd211;\n"
    "  st.global.u32   [%rd212], %r694;\n"
    "$L__BB8_57:\n"
    "  or.b32    %r92, %r684, 8;\n"
    "  setp.ge.u32   %p35, %r92, %r4;\n"
    "  @%p35 bra   $L__BB8_63;\n"
    "  setp.eq.s64   %p36, %rd40, 0;\n"
    "  add.s32   %r700, %r92, %r3;\n"
    "  cvt.u64.u32   %rd213, %r700;\n"
    "  mul.lo.s64   %rd214, %rd213, %rd20;\n"
    "  add.s64   %rd24, %rd214, %rd21;\n"
    "  @%p36 bra   $L__BB8_60;\n"
    "  cvta.to.global.u64   %rd215, %rd40;\n"
    "  shl.b64   %rd216, %rd24, 1;\n"
    "  add.s64   %rd217, %rd215, %rd216;\n"
    "  ld.global.u32   %r703, [%rd217];\n"
    "  shl.b32   %r701, %r703, 16;\n"
    "  mov.b32 %f309, %r701;\n"
    "  add.f32   %f356, %f356, %f309;\n"
    "  and.b32    %r702, %r703, -65536;\n"
    "  mov.b32 %f310, %r702;\n"
    "  add.f32   %f355, %f355, %f310;\n"
    "$L__BB8_60:\n"
    "  setp.eq.s32   %p37, %r114, 0;\n"
    "  @%p37 bra   $L__BB8_62;\n"
    "  cvta.to.global.u64   %rd218, %rd41;\n"
    "  shl.b64   %rd219, %rd24, 2;\n"
    "  add.s64   %rd220, %rd218, %rd219;\n"
    "  st.global.f32   [%rd220], %f356;\n"
    "  st.global.f32   [%rd220+4], %f355;\n"
    "  bra.uni   $L__BB8_63;\n"
    "$L__BB8_62:\n"
    "  cvta.to.global.u64   %rd221, %rd41;\n"
    "  cvt.rn.bf16x2.f32 %r704, %f355, %f356;\n"
    "  shl.b64   %rd222, %rd24, 1;\n"
    "  add.s64   %rd223, %rd221, %rd222;\n"
    "  st.global.u32   [%rd223], %r704;\n"
    "$L__BB8_63:\n"
    "  setp.ge.u32   %p38, %r13, %r14;\n"
    "  @%p38 bra   $L__BB8_81;\n"
    "  setp.eq.s32   %p39, %r115, 1;\n"
    "  cvt.u64.u32   %rd25, %r112;\n"
    "  add.s32   %r706, %r38, 8;\n"
    "  cvt.u64.u32   %rd26, %r706;\n"
    "  cvt.u64.u32   %rd224, %r111;\n"
    "  mul.lo.s64   %rd27, %rd2, %rd224;\n"
    "  @%p39 bra   $L__BB8_69;\n"
    "  bra.uni   $L__BB8_65;\n"
    "$L__BB8_69:\n"
    "  shr.u32   %r722, %r2, 2;\n"
    "  setp.ge.u32   %p42, %r722, %r4;\n"
    "  @%p42 bra   $L__BB8_75;\n"
    "  setp.eq.s64   %p43, %rd40, 0;\n"
    "  add.s32   %r728, %r722, %r3;\n"
    "  cvt.u64.u32   %rd239, %r728;\n"
    "  mul.lo.s64   %rd240, %rd239, %rd25;\n"
    "  add.s64   %rd28, %rd240, %rd26;\n"
    "  @%p43 bra   $L__BB8_72;\n"
    "  cvta.to.global.u64   %rd241, %rd40;\n"
    "  shl.b64   %rd242, %rd28, 1;\n"
    "  add.s64   %rd243, %rd241, %rd242;\n"
    "  ld.global.u32   %r731, [%rd243];\n"
    "  shl.b32   %r729, %r731, 16;\n"
    "  mov.b32 %f313, %r729;\n"
    "  add.f32   %f354, %f354, %f313;\n"
    "  and.b32    %r730, %r731, -65536;\n"
    "  mov.b32 %f314, %r730;\n"
    "  add.f32   %f353, %f353, %f314;\n"
    "$L__BB8_72:\n"
    "  setp.eq.s32   %p44, %r114, 0;\n"
    "  @%p44 bra   $L__BB8_74;\n"
    "  cvta.to.global.u64   %rd244, %rd41;\n"
    "  shl.b64   %rd245, %rd28, 2;\n"
    "  add.s64   %rd246, %rd244, %rd245;\n"
    "  st.global.f32   [%rd246], %f354;\n"
    "  st.global.f32   [%rd246+4], %f353;\n"
    "  bra.uni   $L__BB8_75;\n"
    "$L__BB8_65:\n"
    "  shr.u32   %r708, %r2, 2;\n"
    "  setp.ge.u32   %p40, %r708, %r4;\n"
    "  @%p40 bra   $L__BB8_67;\n"
    "  add.s32   %r714, %r708, %r3;\n"
    "  cvt.u64.u32   %rd225, %r714;\n"
    "  add.s64   %rd226, %rd27, %rd225;\n"
    "  mul.lo.s64   %rd227, %rd226, %rd25;\n"
    "  add.s64   %rd228, %rd227, %rd26;\n"
    "  cvta.to.global.u64   %rd229, %rd42;\n"
    "  shl.b64   %rd230, %rd228, 2;\n"
    "  add.s64   %rd231, %rd229, %rd230;\n"
    "  st.global.f32   [%rd231], %f354;\n"
    "  st.global.f32   [%rd231+4], %f353;\n"
    "$L__BB8_67:\n"
    "  or.b32    %r93, %r708, 8;\n"
    "  setp.ge.u32   %p41, %r93, %r4;\n"
    "  @%p41 bra   $L__BB8_81;\n"
    "  add.s32   %r720, %r93, %r3;\n"
    "  cvt.u64.u32   %rd232, %r720;\n"
    "  add.s64   %rd233, %rd27, %rd232;\n"
    "  mul.lo.s64   %rd234, %rd233, %rd25;\n"
    "  add.s64   %rd235, %rd234, %rd26;\n"
    "  cvta.to.global.u64   %rd236, %rd42;\n"
    "  shl.b64   %rd237, %rd235, 2;\n"
    "  add.s64   %rd238, %rd236, %rd237;\n"
    "  st.global.f32   [%rd238], %f352;\n"
    "  st.global.f32   [%rd238+4], %f351;\n"
    "  bra.uni   $L__BB8_81;\n"
    "$L__BB8_74:\n"
    "  cvta.to.global.u64   %rd247, %rd41;\n"
    "  cvt.rn.bf16x2.f32 %r732, %f353, %f354;\n"
    "  shl.b64   %rd248, %rd28, 1;\n"
    "  add.s64   %rd249, %rd247, %rd248;\n"
    "  st.global.u32   [%rd249], %r732;\n"
    "$L__BB8_75:\n"
    "  or.b32    %r94, %r722, 8;\n"
    "  setp.ge.u32   %p45, %r94, %r4;\n"
    "  @%p45 bra   $L__BB8_81;\n"
    "  setp.eq.s64   %p46, %rd40, 0;\n"
    "  add.s32   %r738, %r94, %r3;\n"
    "  cvt.u64.u32   %rd250, %r738;\n"
    "  mul.lo.s64   %rd251, %rd250, %rd25;\n"
    "  add.s64   %rd29, %rd251, %rd26;\n"
    "  @%p46 bra   $L__BB8_78;\n"
    "  cvta.to.global.u64   %rd252, %rd40;\n"
    "  shl.b64   %rd253, %rd29, 1;\n"
    "  add.s64   %rd254, %rd252, %rd253;\n"
    "  ld.global.u32   %r741, [%rd254];\n"
    "  shl.b32   %r739, %r741, 16;\n"
    "  mov.b32 %f317, %r739;\n"
    "  add.f32   %f352, %f352, %f317;\n"
    "  and.b32    %r740, %r741, -65536;\n"
    "  mov.b32 %f318, %r740;\n"
    "  add.f32   %f351, %f351, %f318;\n"
    "$L__BB8_78:\n"
    "  setp.eq.s32   %p47, %r114, 0;\n"
    "  @%p47 bra   $L__BB8_80;\n"
    "  cvta.to.global.u64   %rd255, %rd41;\n"
    "  shl.b64   %rd256, %rd29, 2;\n"
    "  add.s64   %rd257, %rd255, %rd256;\n"
    "  st.global.f32   [%rd257], %f352;\n"
    "  st.global.f32   [%rd257+4], %f351;\n"
    "  bra.uni   $L__BB8_81;\n"
    "$L__BB8_80:\n"
    "  cvta.to.global.u64   %rd258, %rd41;\n"
    "  cvt.rn.bf16x2.f32 %r742, %f351, %f352;\n"
    "  shl.b64   %rd259, %rd29, 1;\n"
    "  add.s64   %rd260, %rd258, %rd259;\n"
    "  st.global.u32   [%rd260], %r742;\n"
    "$L__BB8_81:\n"
    "  setp.eq.s32   %p48, %r115, 1;\n"
    "  @%p48 bra   $L__BB8_107;\n"
    "  mov.u32 %r743, %ctaid.z;\n"
    "  mov.u32 %r744, %nctaid.x;\n"
    "  mov.u32 %r745, %ctaid.x;\n"
    "  mad.lo.s32   %r95, %r744, %r743, %r745;\n"
    "  bar.sync 0;\n"
    "  setp.ne.s32   %p49, %r814, 0;\n"
    "  @%p49 bra   $L__BB8_86;\n"
    "  ld.param.u64   %rd328, [awq_w4_gemm_m16_param_8];\n"
    "  fence.acq_rel.gpu;\n"
    "  mul.wide.u32   %rd262, %r95, 4;\n"
    "  add.s64   %rd261, %rd328, %rd262;\n"
    "  mov.u32   %r747, 1;\n"
    "  atom.global.add.u32 %r746, [%rd261], %r747;\n"
    "  add.s32   %r748, %r115, -1;\n"
    "  setp.eq.s32   %p1, %r746, %r748;\n"
    "  setp.ne.s32   %p50, %r746, %r748;\n"
    "  @%p50 bra   $L__BB8_85;\n"
    "  fence.acq_rel.gpu;\n"
    "$L__BB8_85:\n"
    "  selp.u32   %r749, 1, 0, %p1;\n"
    "  st.shared.u32   [_ZZ15awq_w4_gemm_m16E6s_last], %r749;\n"
    "$L__BB8_86:\n"
    "  bar.sync 0;\n"
    "  ld.shared.u32   %r750, [_ZZ15awq_w4_gemm_m16E6s_last];\n"
    "  setp.eq.s32   %p51, %r750, 0;\n"
    "  @%p51 bra   $L__BB8_107;\n"
    "  mov.u32 %r751, %ctaid.x;\n"
    "  shl.b32   %r97, %r4, 7;\n"
    "  setp.ge.u32   %p52, %r814, %r97;\n"
    "  @%p52 bra   $L__BB8_105;\n"
    "  cvt.u64.u32   %rd30, %r112;\n"
    "  cvt.u64.u32   %rd31, %r111;\n"
    "  add.s32   %r98, %r115, -1;\n"
    "  and.b32    %r99, %r115, 3;\n"
    "  sub.s32   %r100, %r115, %r99;\n"
    "  shl.b32   %r101, %r751, 7;\n"
    "$L__BB8_89:\n"
    "  shr.u32   %r103, %r814, 7;\n"
    "  and.b32    %r755, %r814, 127;\n"
    "  add.s32   %r104, %r755, %r101;\n"
    "  setp.ge.u32   %p53, %r104, %r112;\n"
    "  @%p53 bra   $L__BB8_104;\n"
    "  setp.eq.s32   %p54, %r115, 0;\n"
    "  @%p54 bra   $L__BB8_98;\n"
    "  setp.lt.u32   %p55, %r98, 3;\n"
    "  add.s32   %r757, %r103, %r3;\n"
    "  cvt.u64.u32   %rd32, %r757;\n"
    "  cvt.u64.u32   %rd33, %r104;\n"
    "  mov.f32   %f378, 0f00000000;\n"
    "  mov.u32   %r817, 0;\n"
    "  @%p55 bra   $L__BB8_94;\n"
    "  mov.f32   %f378, 0f00000000;\n"
    "  mov.u32   %r817, 0;\n"
    "  mov.u32   %r816, %r100;\n"
    "$L__BB8_93:\n"
    "  cvt.u64.u32   %rd267, %r817;\n"
    "  mul.lo.s64   %rd268, %rd267, %rd31;\n"
    "  add.s64   %rd269, %rd268, %rd32;\n"
    "  mul.lo.s64   %rd270, %rd269, %rd30;\n"
    "  add.s64   %rd271, %rd270, %rd33;\n"
    "  shl.b64   %rd272, %rd271, 2;\n"
    "  add.s64   %rd263, %rd42, %rd272;\n"
    "  ld.global.cg.f32 %f324, [%rd263];\n"
    "  add.f32   %f328, %f378, %f324;\n"
    "  add.s32   %r759, %r817, 1;\n"
    "  cvt.u64.u32   %rd273, %r759;\n"
    "  mul.lo.s64   %rd274, %rd273, %rd31;\n"
    "  add.s64   %rd275, %rd274, %rd32;\n"
    "  mul.lo.s64   %rd276, %rd275, %rd30;\n"
    "  add.s64   %rd277, %rd276, %rd33;\n"
    "  shl.b64   %rd278, %rd277, 2;\n"
    "  add.s64   %rd264, %rd42, %rd278;\n"
    "  ld.global.cg.f32 %f325, [%rd264];\n"
    "  add.f32   %f329, %f328, %f325;\n"
    "  add.s32   %r760, %r817, 2;\n"
    "  cvt.u64.u32   %rd279, %r760;\n"
    "  mul.lo.s64   %rd280, %rd279, %rd31;\n"
    "  add.s64   %rd281, %rd280, %rd32;\n"
    "  mul.lo.s64   %rd282, %rd281, %rd30;\n"
    "  add.s64   %rd283, %rd282, %rd33;\n"
    "  shl.b64   %rd284, %rd283, 2;\n"
    "  add.s64   %rd265, %rd42, %rd284;\n"
    "  ld.global.cg.f32 %f326, [%rd265];\n"
    "  add.f32   %f330, %f329, %f326;\n"
    "  add.s32   %r761, %r817, 3;\n"
    "  cvt.u64.u32   %rd285, %r761;\n"
    "  mul.lo.s64   %rd286, %rd285, %rd31;\n"
    "  add.s64   %rd287, %rd286, %rd32;\n"
    "  mul.lo.s64   %rd288, %rd287, %rd30;\n"
    "  add.s64   %rd289, %rd288, %rd33;\n"
    "  shl.b64   %rd290, %rd289, 2;\n"
    "  add.s64   %rd266, %rd42, %rd290;\n"
    "  ld.global.cg.f32 %f327, [%rd266];\n"
    "  add.f32   %f378, %f330, %f327;\n"
    "  add.s32   %r817, %r817, 4;\n"
    "  add.s32   %r816, %r816, -4;\n"
    "  setp.ne.s32   %p56, %r816, 0;\n"
    "  @%p56 bra   $L__BB8_93;\n"
    "$L__BB8_94:\n"
    "  setp.eq.s32   %p57, %r99, 0;\n"
    "  @%p57 bra   $L__BB8_99;\n"
    "  setp.eq.s32   %p58, %r99, 1;\n"
    "  cvt.u64.u32   %rd292, %r817;\n"
    "  mul.lo.s64   %rd293, %rd292, %rd31;\n"
    "  add.s64   %rd294, %rd293, %rd32;\n"
    "  mul.lo.s64   %rd295, %rd294, %rd30;\n"
    "  add.s64   %rd296, %rd295, %rd33;\n"
    "  shl.b64   %rd297, %rd296, 2;\n"
    "  add.s64   %rd291, %rd42, %rd297;\n"
    "  ld.global.cg.f32 %f331, [%rd291];\n"
    "  add.f32   %f378, %f378, %f331;\n"
    "  @%p58 bra   $L__BB8_99;\n"
    "  setp.eq.s32   %p59, %r99, 2;\n"
    "  add.s32   %r762, %r817, 1;\n"
    "  cvt.u64.u32   %rd299, %r762;\n"
    "  mul.lo.s64   %rd300, %rd299, %rd31;\n"
    "  add.s64   %rd301, %rd300, %rd32;\n"
    "  mul.lo.s64   %rd302, %rd301, %rd30;\n"
    "  add.s64   %rd303, %rd302, %rd33;\n"
    "  shl.b64   %rd304, %rd303, 2;\n"
    "  add.s64   %rd298, %rd42, %rd304;\n"
    "  ld.global.cg.f32 %f332, [%rd298];\n"
    "  add.f32   %f378, %f378, %f332;\n"
    "  @%p59 bra   $L__BB8_99;\n"
    "  add.s32   %r763, %r817, 2;\n"
    "  cvt.u64.u32   %rd306, %r763;\n"
    "  mul.lo.s64   %rd307, %rd306, %rd31;\n"
    "  add.s64   %rd308, %rd307, %rd32;\n"
    "  mul.lo.s64   %rd309, %rd308, %rd30;\n"
    "  add.s64   %rd310, %rd309, %rd33;\n"
    "  shl.b64   %rd311, %rd310, 2;\n"
    "  add.s64   %rd305, %rd42, %rd311;\n"
    "  ld.global.cg.f32 %f333, [%rd305];\n"
    "  add.f32   %f378, %f378, %f333;\n"
    "  bra.uni   $L__BB8_99;\n"
    "$L__BB8_98:\n"
    "  mov.f32   %f378, 0f00000000;\n"
    "$L__BB8_99:\n"
    "  add.s32   %r764, %r103, %r3;\n"
    "  cvt.u64.u32   %rd312, %r764;\n"
    "  mul.lo.s64   %rd313, %rd312, %rd30;\n"
    "  cvt.u64.u32   %rd314, %r104;\n"
    "  add.s64   %rd34, %rd313, %rd314;\n"
    "  setp.eq.s64   %p60, %rd40, 0;\n"
    "  @%p60 bra   $L__BB8_101;\n"
    "  cvta.to.global.u64   %rd315, %rd40;\n"
    "  shl.b64   %rd316, %rd34, 1;\n"
    "  add.s64   %rd317, %rd315, %rd316;\n"
    "  ld.global.u16   %r766, [%rd317];\n"
    "  shl.b32   %r765, %r766, 16;\n"
    "  mov.b32 %f335, %r765;\n"
    "  add.f32   %f378, %f378, %f335;\n"
    "$L__BB8_101:\n"
    "  setp.eq.s32   %p61, %r114, 0;\n"
    "  @%p61 bra   $L__BB8_103;\n"
    "  cvta.to.global.u64   %rd318, %rd41;\n"
    "  shl.b64   %rd319, %rd34, 2;\n"
    "  add.s64   %rd320, %rd318, %rd319;\n"
    "  st.global.f32   [%rd320], %f378;\n"
    "  bra.uni   $L__BB8_104;\n"
    "$L__BB8_103:\n"
    "  cvta.to.global.u64   %rd321, %rd41;\n"
    "  cvt.rn.bf16.f32 %rs7, %f378;\n"
    "  shl.b64   %rd322, %rd34, 1;\n"
    "  add.s64   %rd323, %rd321, %rd322;\n"
    "  st.global.u16   [%rd323], %rs7;\n"
    "$L__BB8_104:\n"
    "  add.s32   %r814, %r814, 256;\n"
    "  setp.lt.u32   %p62, %r814, %r97;\n"
    "  @%p62 bra   $L__BB8_89;\n"
    "$L__BB8_105:\n"
    "  @%p49 bra   $L__BB8_107;\n"
    "  ld.param.u64   %rd327, [awq_w4_gemm_m16_param_8];\n"
    "  cvta.to.global.u64   %rd324, %rd327;\n"
    "  mul.wide.u32   %rd325, %r95, 4;\n"
    "  add.s64   %rd326, %rd324, %rd325;\n"
    "  mov.u32   %r767, 0;\n"
    "  st.global.u32   [%rd326], %r767;\n"
    "$L__BB8_107:\n"
    "  ret;\n"
    "}\n"
    ".visible .entry awq_w4_gemm_m32(\n"
    "  .param .u64 awq_w4_gemm_m32_param_0,\n"
    "  .param .u64 awq_w4_gemm_m32_param_1,\n"
    "  .param .u64 awq_w4_gemm_m32_param_2,\n"
    "  .param .u64 awq_w4_gemm_m32_param_3,\n"
    "  .param .u64 awq_w4_gemm_m32_param_4,\n"
    "  .param .u64 awq_w4_gemm_m32_param_5,\n"
    "  .param .u64 awq_w4_gemm_m32_param_6,\n"
    "  .param .u64 awq_w4_gemm_m32_param_7,\n"
    "  .param .u64 awq_w4_gemm_m32_param_8,\n"
    "  .param .u32 awq_w4_gemm_m32_param_9,\n"
    "  .param .u32 awq_w4_gemm_m32_param_10,\n"
    "  .param .u32 awq_w4_gemm_m32_param_11,\n"
    "  .param .u32 awq_w4_gemm_m32_param_12,\n"
    "  .param .u32 awq_w4_gemm_m32_param_13\n"
    ")\n"
    ".maxntid 256, 1, 1\n"
    "{\n"
    "  .reg .pred   %p<98>;\n"
    "  .reg .b16   %rs<6>;\n"
    "  .reg .f32   %f<774>;\n"
    "  .reg .b32   %r<916>;\n"
    "  .reg .b64   %rd<413>;\n"
    "  .shared .align 16 .b8 _ZZ15awq_w4_gemm_m32E2xs[17408];\n"
    "  .shared .align 4 .u32 _ZZ15awq_w4_gemm_m32E6s_last;\n"
    "  ld.param.u64   %rd49, [awq_w4_gemm_m32_param_0];\n"
    "  ld.param.u64   %rd50, [awq_w4_gemm_m32_param_1];\n"
    "  ld.param.u64   %rd51, [awq_w4_gemm_m32_param_2];\n"
    "  ld.param.u64   %rd52, [awq_w4_gemm_m32_param_3];\n"
    "  ld.param.u64   %rd53, [awq_w4_gemm_m32_param_4];\n"
    "  ld.param.u64   %rd54, [awq_w4_gemm_m32_param_5];\n"
    "  ld.param.u64   %rd55, [awq_w4_gemm_m32_param_6];\n"
    "  ld.param.u64   %rd56, [awq_w4_gemm_m32_param_7];\n"
    "  ld.param.u32   %r124, [awq_w4_gemm_m32_param_9];\n"
    "  ld.param.u32   %r125, [awq_w4_gemm_m32_param_10];\n"
    "  ld.param.u32   %r126, [awq_w4_gemm_m32_param_11];\n"
    "  ld.param.u32   %r127, [awq_w4_gemm_m32_param_12];\n"
    "  ld.param.u32   %r128, [awq_w4_gemm_m32_param_13];\n"
    "  mov.u32 %r912, %tid.x;\n"
    "  and.b32    %r2, %r912, 31;\n"
    "  mov.u32 %r130, %ctaid.z;\n"
    "  shl.b32   %r3, %r130, 5;\n"
    "  max.u32   %r4, %r3, %r124;\n"
    "  sub.s32   %r132, %r4, %r3;\n"
    "  min.u32   %r5, %r132, 32;\n"
    "  mov.u32 %r131, %ctaid.y;\n"
    "  shr.u32   %r133, %r126, 7;\n"
    "  cvt.u64.u32   %rd1, %r133;\n"
    "  cvt.u64.u32   %rd2, %r131;\n"
    "  mul.wide.u32   %rd3, %r131, %r133;\n"
    "  cvt.u64.u32   %rd4, %r128;\n"
    "  and.b64    %rd58, %rd3, 144115183780888576;\n"
    "  setp.eq.s64   %p2, %rd58, 0;\n"
    "  @%p2 bra   $L__BB9_2;\n"
    "  div.u64   %rd411, %rd3, %rd4;\n"
    "  bra.uni   $L__BB9_3;\n"
    "$L__BB9_2:\n"
    "  cvt.u32.u64   %r134, %rd4;\n"
    "  cvt.u32.u64   %r135, %rd3;\n"
    "  div.u32   %r136, %r135, %r134;\n"
    "  cvt.u64.u32   %rd411, %r136;\n"
    "$L__BB9_3:\n"
    "  cvt.u32.u64   %r6, %rd411;\n"
    "  cvt.u32.u64   %r137, %rd2;\n"
    "  add.s32   %r138, %r137, 1;\n"
    "  cvt.u64.u32   %rd59, %r138;\n"
    "  mul.lo.s64   %rd8, %rd59, %rd1;\n"
    "  and.b64    %rd60, %rd8, 144115183780888576;\n"
    "  setp.eq.s64   %p3, %rd60, 0;\n"
    "  @%p3 bra   $L__BB9_5;\n"
    "  div.u64   %rd412, %rd8, %rd4;\n"
    "  bra.uni   $L__BB9_6;\n"
    "$L__BB9_5:\n"
    "  cvt.u32.u64   %r139, %rd4;\n"
    "  cvt.u32.u64   %r140, %rd8;\n"
    "  div.u32   %r141, %r140, %r139;\n"
    "  cvt.u64.u32   %rd412, %r141;\n"
    "$L__BB9_6:\n"
    "  cvt.u32.u64   %r7, %rd412;\n"
    "  mov.u32   %r142, 32;\n"
    "  sub.s32   %r8, %r142, %r5;\n"
    "  setp.eq.s32   %p4, %r8, 0;\n"
    "  @%p4 bra   $L__BB9_10;\n"
    "  shl.b32   %r9, %r8, 5;\n"
    "  setp.ge.u32   %p5, %r912, %r9;\n"
    "  @%p5 bra   $L__BB9_10;\n"
    "  shl.b32   %r10, %r8, 4;\n"
    "  mov.u32   %r871, %r912;\n"
    "$L__BB9_9:\n"
    "  div.u32   %r143, %r871, %r10;\n"
    "  mul.lo.s32   %r144, %r143, %r10;\n"
    "  sub.s32   %r145, %r871, %r144;\n"
    "  shr.u32   %r146, %r145, 4;\n"
    "  add.s32   %r147, %r146, %r5;\n"
    "  shl.b32   %r148, %r145, 3;\n"
    "  and.b32    %r149, %r148, 120;\n"
    "  mad.lo.s32   %r150, %r147, 136, %r149;\n"
    "  shl.b32   %r151, %r150, 1;\n"
    "  mov.u32   %r152, _ZZ15awq_w4_gemm_m32E2xs;\n"
    "  mad.lo.s32   %r153, %r143, 8704, %r152;\n"
    "  add.s32   %r154, %r153, %r151;\n"
    "  mov.u32   %r155, 0;\n"
    "  st.shared.v4.u32   [%r154], {%r155, %r155, %r155, %r155};\n"
    "  add.s32   %r871, %r871, 256;\n"
    "  setp.lt.u32   %p6, %r871, %r9;\n"
    "  @%p6 bra   $L__BB9_9;\n"
    "$L__BB9_10:\n"
    "  mov.u32 %r156, %ctaid.x;\n"
    "  shl.b32   %r165, %r156, 4;\n"
    "  shr.u32   %r166, %r912, 4;\n"
    "  and.b32    %r167, %r166, 268435454;\n"
    "  add.s32   %r13, %r165, %r167;\n"
    "  or.b32    %r14, %r13, 1;\n"
    "  shr.u32   %r15, %r125, 3;\n"
    "  setp.ge.u32   %p7, %r6, %r7;\n"
    "  mov.u32   %r893, 0;\n"
    "  mov.u32   %r892, %r893;\n"
    "  mov.u32   %r891, %r893;\n"
    "  mov.u32   %r890, %r893;\n"
    "  mov.u32   %r889, %r893;\n"
    "  mov.u32   %r888, %r893;\n"
    "  mov.u32   %r887, %r893;\n"
    "  mov.u32   %r886, %r893;\n"
    "  @%p7 bra   $L__BB9_18;\n"
    "  shl.b32   %r16, %r5, 4;\n"
    "  setp.ge.u32   %p8, %r912, %r16;\n"
    "  @%p8 bra   $L__BB9_14;\n"
    "  cvt.u64.u32   %rd12, %r126;\n"
    "  shl.b64   %rd61, %rd411, 7;\n"
    "  and.b64    %rd13, %rd61, 549755813760;\n"
    "  mov.u32   %r872, %r912;\n"
    "$L__BB9_13:\n"
    "  shr.u32   %r170, %r872, 4;\n"
    "  shl.b32   %r171, %r872, 3;\n"
    "  and.b32    %r172, %r171, 120;\n"
    "  mad.lo.s32   %r173, %r170, 136, %r172;\n"
    "  mul.wide.u32   %rd64, %r173, 2;\n"
    "  mov.u32   %r174, _ZZ15awq_w4_gemm_m32E2xs;\n"
    "  { .reg .b64 %tmp;\n"
    "    cvt.u64.u32   %tmp, %r174;\n"
    "    cvta.shared.u64   %rd65, %tmp; }\n"
    "  add.s64   %rd62, %rd65, %rd64;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd62; cvt.u32.u64 %r168, t; }\n"
    "  add.s32   %r175, %r170, %r3;\n"
    "  cvt.u64.u32   %rd66, %r175;\n"
    "  mul.lo.s64   %rd67, %rd66, %rd12;\n"
    "  cvt.u64.u32   %rd68, %r172;\n"
    "  add.s64   %rd69, %rd13, %rd68;\n"
    "  add.s64   %rd70, %rd69, %rd67;\n"
    "  shl.b64   %rd71, %rd70, 1;\n"
    "  add.s64   %rd63, %rd49, %rd71;\n"
    "  cp.async.ca.shared.global [%r168], [%rd63], 16;\n"
    "  add.s32   %r872, %r872, 256;\n"
    "  setp.lt.u32   %p9, %r872, %r16;\n"
    "  @%p9 bra   $L__BB9_13;\n"
    "$L__BB9_14:\n"
    "  setp.ge.u32   %p10, %r13, %r15;\n"
    "  cp.async.commit_group;\n"
    "  mov.u32   %r893, 0;\n"
    "  mov.u32   %r889, %r893;\n"
    "  mov.u32   %r888, %r893;\n"
    "  mov.u32   %r887, %r893;\n"
    "  mov.u32   %r886, %r893;\n"
    "  @%p10 bra   $L__BB9_16;\n"
    "  cvt.u64.u32   %rd73, %r13;\n"
    "  mul.lo.s64   %rd74, %rd73, %rd1;\n"
    "  and.b64    %rd75, %rd411, 4294967295;\n"
    "  add.s64   %rd76, %rd74, %rd75;\n"
    "  shl.b64   %rd77, %rd76, 5;\n"
    "  cvt.u64.u32   %rd78, %r2;\n"
    "  or.b64    %rd79, %rd77, %rd78;\n"
    "  shl.b64   %rd80, %rd79, 4;\n"
    "  add.s64   %rd72, %rd50, %rd80;\n"
    "  ld.global.cs.v4.u32 {%r889, %r888, %r887, %r886}, [%rd72];\n"
    "$L__BB9_16:\n"
    "  setp.ge.u32   %p11, %r14, %r15;\n"
    "  mov.u32   %r892, %r893;\n"
    "  mov.u32   %r891, %r893;\n"
    "  mov.u32   %r890, %r893;\n"
    "  @%p11 bra   $L__BB9_18;\n"
    "  cvt.u64.u32   %rd82, %r14;\n"
    "  mul.lo.s64   %rd83, %rd82, %rd1;\n"
    "  and.b64    %rd84, %rd411, 4294967295;\n"
    "  add.s64   %rd85, %rd83, %rd84;\n"
    "  shl.b64   %rd86, %rd85, 5;\n"
    "  cvt.u64.u32   %rd87, %r2;\n"
    "  or.b64    %rd88, %rd86, %rd87;\n"
    "  shl.b64   %rd89, %rd88, 4;\n"
    "  add.s64   %rd81, %rd50, %rd89;\n"
    "  ld.global.cs.v4.u32 {%r893, %r892, %r891, %r890}, [%rd81];\n"
    "$L__BB9_18:\n"
    "  shr.u32   %r39, %r2, 2;\n"
    "  shl.b32   %r192, %r912, 1;\n"
    "  and.b32    %r193, %r192, 6;\n"
    "  shl.b32   %r194, %r13, 3;\n"
    "  or.b32    %r40, %r194, %r193;\n"
    "  mov.f32   %f737, 0f00000000;\n"
    "  mov.f32   %f738, %f737;\n"
    "  mov.f32   %f739, %f737;\n"
    "  mov.f32   %f740, %f737;\n"
    "  mov.f32   %f741, %f737;\n"
    "  mov.f32   %f742, %f737;\n"
    "  mov.f32   %f743, %f737;\n"
    "  mov.f32   %f744, %f737;\n"
    "  mov.f32   %f745, %f737;\n"
    "  mov.f32   %f746, %f737;\n"
    "  mov.f32   %f747, %f737;\n"
    "  mov.f32   %f748, %f737;\n"
    "  mov.f32   %f749, %f737;\n"
    "  mov.f32   %f750, %f737;\n"
    "  mov.f32   %f751, %f737;\n"
    "  mov.f32   %f752, %f737;\n"
    "  @%p7 bra   $L__BB9_58;\n"
    "  shl.b32   %r41, %r5, 4;\n"
    "  not.b32   %r195, %r4;\n"
    "  add.s32   %r196, %r3, %r195;\n"
    "  max.u32   %r197, %r196, -33;\n"
    "  shl.b32   %r198, %r197, 4;\n"
    "  mov.u32   %r199, -17;\n"
    "  sub.s32   %r200, %r199, %r912;\n"
    "  sub.s32   %r201, %r200, %r198;\n"
    "  shr.u32   %r202, %r201, 8;\n"
    "  add.s32   %r203, %r202, 1;\n"
    "  and.b32    %r42, %r203, 3;\n"
    "  mov.f32   %f737, 0f00000000;\n"
    "  cvta.to.global.u64   %rd191, %rd53;\n"
    "  mov.u32   %r885, %r6;\n"
    "$L__BB9_20:\n"
    "  mov.u32   %r51, %r893;\n"
    "  mov.u32   %r50, %r892;\n"
    "  mov.u32   %r49, %r891;\n"
    "  mov.u32   %r48, %r890;\n"
    "  mov.u32   %r47, %r889;\n"
    "  mov.u32   %r46, %r888;\n"
    "  mov.u32   %r45, %r887;\n"
    "  mov.u32   %r44, %r886;\n"
    "  mov.u32   %r43, %r885;\n"
    "  sub.s32   %r204, %r43, %r6;\n"
    "  and.b32    %r52, %r204, 1;\n"
    "  add.s32   %r885, %r43, 1;\n"
    "  setp.lt.u32   %p13, %r885, %r7;\n"
    "  @%p13 bra   $L__BB9_22;\n"
    "  bra.uni   $L__BB9_21;\n"
    "$L__BB9_22:\n"
    "  setp.ge.u32   %p14, %r912, %r41;\n"
    "  @%p14 bra   $L__BB9_30;\n"
    "  setp.eq.s32   %p15, %r42, 0;\n"
    "  xor.b32    %r214, %r52, 1;\n"
    "  cvt.u64.u32   %rd14, %r214;\n"
    "  add.s32   %r215, %r43, 1;\n"
    "  mul.wide.u32   %rd15, %r215, 128;\n"
    "  mov.u32   %r894, %r912;\n"
    "  @%p15 bra   $L__BB9_27;\n"
    "  setp.eq.s32   %p16, %r42, 1;\n"
    "  shl.b32   %r219, %r912, 3;\n"
    "  and.b32    %r220, %r219, 120;\n"
    "  mad.lo.s32   %r221, %r166, 136, %r220;\n"
    "  mul.lo.s64   %rd92, %rd14, 8704;\n"
    "  mov.u32   %r222, _ZZ15awq_w4_gemm_m32E2xs;\n"
    "  { .reg .b64 %tmp;\n"
    "    cvt.u64.u32   %tmp, %r222;\n"
    "    cvta.shared.u64   %rd93, %tmp; }\n"
    "  add.s64   %rd94, %rd93, %rd92;\n"
    "  mul.wide.u32   %rd95, %r221, 2;\n"
    "  add.s64   %rd90, %rd94, %rd95;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd90; cvt.u32.u64 %r216, t; }\n"
    "  cvt.u64.u32   %rd96, %r220;\n"
    "  add.s64   %rd16, %rd15, %rd96;\n"
    "  add.s32   %r223, %r166, %r3;\n"
    "  mul.wide.u32   %rd97, %r223, %r126;\n"
    "  add.s64   %rd98, %rd16, %rd97;\n"
    "  shl.b64   %rd99, %rd98, 1;\n"
    "  add.s64   %rd91, %rd49, %rd99;\n"
    "  cp.async.ca.shared.global [%r216], [%rd91], 16;\n"
    "  add.s32   %r894, %r912, 256;\n"
    "  @%p16 bra   $L__BB9_27;\n"
    "  setp.eq.s32   %p17, %r42, 2;\n"
    "  add.s32   %r226, %r912, 256;\n"
    "  shr.u32   %r227, %r226, 4;\n"
    "  shl.b32   %r228, %r226, 3;\n"
    "  and.b32    %r229, %r228, 120;\n"
    "  mad.lo.s32   %r230, %r227, 136, %r229;\n"
    "  mul.wide.u32   %rd105, %r230, 2;\n"
    "  add.s64   %rd100, %rd94, %rd105;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd100; cvt.u32.u64 %r224, t; }\n"
    "  add.s32   %r232, %r227, %r3;\n"
    "  mul.wide.u32   %rd106, %r232, %r126;\n"
    "  add.s64   %rd107, %rd16, %rd106;\n"
    "  shl.b64   %rd108, %rd107, 1;\n"
    "  add.s64   %rd101, %rd49, %rd108;\n"
    "  cp.async.ca.shared.global [%r224], [%rd101], 16;\n"
    "  add.s32   %r894, %r912, 512;\n"
    "  @%p17 bra   $L__BB9_27;\n"
    "  add.s32   %r235, %r912, 512;\n"
    "  shr.u32   %r236, %r235, 4;\n"
    "  shl.b32   %r237, %r235, 3;\n"
    "  and.b32    %r238, %r237, 120;\n"
    "  mad.lo.s32   %r239, %r236, 136, %r238;\n"
    "  mul.wide.u32   %rd114, %r239, 2;\n"
    "  add.s64   %rd109, %rd94, %rd114;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd109; cvt.u32.u64 %r233, t; }\n"
    "  add.s32   %r241, %r236, %r3;\n"
    "  mul.wide.u32   %rd115, %r241, %r126;\n"
    "  add.s64   %rd116, %rd16, %rd115;\n"
    "  shl.b64   %rd117, %rd116, 1;\n"
    "  add.s64   %rd110, %rd49, %rd117;\n"
    "  cp.async.ca.shared.global [%r233], [%rd110], 16;\n"
    "  add.s32   %r894, %r912, 768;\n"
    "$L__BB9_27:\n"
    "  mov.u32   %r247, -17;\n"
    "  sub.s32   %r248, %r247, %r912;\n"
    "  sub.s32   %r249, %r248, %r198;\n"
    "  setp.lt.u32   %p18, %r249, 768;\n"
    "  @%p18 bra   $L__BB9_30;\n"
    "  shl.b32   %r250, %r894, 3;\n"
    "  and.b32    %r57, %r250, 120;\n"
    "  cvt.u64.u32   %rd118, %r57;\n"
    "  add.s64   %rd17, %rd15, %rd118;\n"
    "  cvt.u64.u32   %rd18, %r126;\n"
    "$L__BB9_29:\n"
    "  shr.u32   %r259, %r894, 4;\n"
    "  mad.lo.s32   %r260, %r259, 136, %r57;\n"
    "  mul.lo.s64   %rd127, %rd14, 8704;\n"
    "  mov.u32   %r261, _ZZ15awq_w4_gemm_m32E2xs;\n"
    "  { .reg .b64 %tmp;\n"
    "    cvt.u64.u32   %tmp, %r261;\n"
    "    cvta.shared.u64   %rd128, %tmp; }\n"
    "  add.s64   %rd129, %rd128, %rd127;\n"
    "  mul.wide.u32   %rd130, %r260, 2;\n"
    "  add.s64   %rd119, %rd129, %rd130;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd119; cvt.u32.u64 %r251, t; }\n"
    "  add.s32   %r262, %r259, %r3;\n"
    "  cvt.u64.u32   %rd131, %r262;\n"
    "  mul.lo.s64   %rd132, %rd131, %rd18;\n"
    "  add.s64   %rd133, %rd17, %rd132;\n"
    "  shl.b64   %rd134, %rd133, 1;\n"
    "  add.s64   %rd120, %rd49, %rd134;\n"
    "  cp.async.ca.shared.global [%r251], [%rd120], 16;\n"
    "  add.s32   %r263, %r894, 256;\n"
    "  shr.u32   %r264, %r263, 4;\n"
    "  mad.lo.s32   %r265, %r264, 136, %r57;\n"
    "  mul.wide.u32   %rd135, %r265, 2;\n"
    "  add.s64   %rd121, %rd129, %rd135;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd121; cvt.u32.u64 %r253, t; }\n"
    "  add.s32   %r266, %r264, %r3;\n"
    "  cvt.u64.u32   %rd136, %r266;\n"
    "  mul.lo.s64   %rd137, %rd136, %rd18;\n"
    "  add.s64   %rd138, %rd17, %rd137;\n"
    "  shl.b64   %rd139, %rd138, 1;\n"
    "  add.s64   %rd122, %rd49, %rd139;\n"
    "  cp.async.ca.shared.global [%r253], [%rd122], 16;\n"
    "  add.s32   %r267, %r894, 512;\n"
    "  shr.u32   %r268, %r267, 4;\n"
    "  mad.lo.s32   %r269, %r268, 136, %r57;\n"
    "  mul.wide.u32   %rd140, %r269, 2;\n"
    "  add.s64   %rd123, %rd129, %rd140;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd123; cvt.u32.u64 %r255, t; }\n"
    "  add.s32   %r270, %r268, %r3;\n"
    "  cvt.u64.u32   %rd141, %r270;\n"
    "  mul.lo.s64   %rd142, %rd141, %rd18;\n"
    "  add.s64   %rd143, %rd17, %rd142;\n"
    "  shl.b64   %rd144, %rd143, 1;\n"
    "  add.s64   %rd124, %rd49, %rd144;\n"
    "  cp.async.ca.shared.global [%r255], [%rd124], 16;\n"
    "  add.s32   %r271, %r894, 768;\n"
    "  shr.u32   %r272, %r271, 4;\n"
    "  mad.lo.s32   %r273, %r272, 136, %r57;\n"
    "  mul.wide.u32   %rd145, %r273, 2;\n"
    "  add.s64   %rd125, %rd129, %rd145;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd125; cvt.u32.u64 %r257, t; }\n"
    "  add.s32   %r274, %r272, %r3;\n"
    "  cvt.u64.u32   %rd146, %r274;\n"
    "  mul.lo.s64   %rd147, %rd146, %rd18;\n"
    "  add.s64   %rd148, %rd17, %rd147;\n"
    "  shl.b64   %rd149, %rd148, 1;\n"
    "  add.s64   %rd126, %rd49, %rd149;\n"
    "  cp.async.ca.shared.global [%r257], [%rd126], 16;\n"
    "  add.s32   %r894, %r894, 1024;\n"
    "  setp.lt.u32   %p19, %r894, %r41;\n"
    "  @%p19 bra   $L__BB9_29;\n"
    "$L__BB9_30:\n"
    "  setp.ge.u32   %p20, %r13, %r15;\n"
    "  cp.async.commit_group;\n"
    "  mov.u32   %r893, 0;\n"
    "  mov.u32   %r889, %r893;\n"
    "  mov.u32   %r888, %r893;\n"
    "  mov.u32   %r887, %r893;\n"
    "  mov.u32   %r886, %r893;\n"
    "  @%p20 bra   $L__BB9_32;\n"
    "  add.s32   %r284, %r43, 1;\n"
    "  cvt.u64.u32   %rd151, %r284;\n"
    "  mul.wide.u32   %rd152, %r13, %r133;\n"
    "  add.s64   %rd153, %rd152, %rd151;\n"
    "  shl.b64   %rd154, %rd153, 5;\n"
    "  cvt.u64.u32   %rd155, %r2;\n"
    "  or.b64    %rd156, %rd154, %rd155;\n"
    "  shl.b64   %rd157, %rd156, 4;\n"
    "  add.s64   %rd150, %rd50, %rd157;\n"
    "  ld.global.cs.v4.u32 {%r889, %r888, %r887, %r886}, [%rd150];\n"
    "$L__BB9_32:\n"
    "  setp.ge.u32   %p21, %r14, %r15;\n"
    "  mov.u32   %r892, %r893;\n"
    "  mov.u32   %r891, %r893;\n"
    "  mov.u32   %r890, %r893;\n"
    "  @%p21 bra   $L__BB9_34;\n"
    "  add.s32   %r296, %r43, 1;\n"
    "  cvt.u64.u32   %rd159, %r296;\n"
    "  mul.wide.u32   %rd160, %r14, %r133;\n"
    "  add.s64   %rd161, %rd160, %rd159;\n"
    "  shl.b64   %rd162, %rd161, 5;\n"
    "  cvt.u64.u32   %rd163, %r2;\n"
    "  or.b64    %rd164, %rd162, %rd163;\n"
    "  shl.b64   %rd165, %rd164, 4;\n"
    "  add.s64   %rd158, %rd50, %rd165;\n"
    "  ld.global.cs.v4.u32 {%r893, %r892, %r891, %r890}, [%rd158];\n"
    "$L__BB9_34:\n"
    "  cp.async.wait_group 1;\n"
    "  bra.uni   $L__BB9_35;\n"
    "$L__BB9_21:\n"
    "  cp.async.wait_group 0;\n"
    "  mov.u32   %r889, 0;\n"
    "  mov.u32   %r888, %r889;\n"
    "  mov.u32   %r887, %r889;\n"
    "  mov.u32   %r886, %r889;\n"
    "  mov.u32   %r893, %r889;\n"
    "  mov.u32   %r892, %r889;\n"
    "  mov.u32   %r891, %r889;\n"
    "  mov.u32   %r890, %r889;\n"
    "$L__BB9_35:\n"
    "  setp.ge.u32   %p22, %r13, %r15;\n"
    "  bar.sync 0;\n"
    "  @%p22 bra   $L__BB9_57;\n"
    "  setp.ge.u32   %p23, %r14, %r15;\n"
    "  shr.u32   %r303, %r2, 1;\n"
    "  and.b32    %r304, %r303, 8;\n"
    "  and.b32    %r305, %r912, 15;\n"
    "  mad.lo.s32   %r306, %r305, 136, %r304;\n"
    "  mul.wide.u32   %rd167, %r52, 8704;\n"
    "  mov.u32   %r307, _ZZ15awq_w4_gemm_m32E2xs;\n"
    "  { .reg .b64 %tmp;\n"
    "    cvt.u64.u32   %tmp, %r307;\n"
    "    cvta.shared.u64   %rd168, %tmp; }\n"
    "  add.s64   %rd169, %rd168, %rd167;\n"
    "  mul.wide.u32   %rd170, %r306, 2;\n"
    "  add.s64   %rd166, %rd169, %rd170;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd166; cvt.u32.u64 %r300, t; }\n"
    "  cvt.u64.u32   %rd19, %r43;\n"
    "  mul.wide.u32   %rd20, %r43, %r125;\n"
    "  cvt.u64.u32   %rd171, %r40;\n"
    "  add.s64   %rd172, %rd20, %rd171;\n"
    "  cvta.to.global.u64   %rd173, %rd51;\n"
    "  shl.b64   %rd174, %rd172, 2;\n"
    "  add.s64   %rd175, %rd173, %rd174;\n"
    "  cvta.to.global.u64   %rd176, %rd52;\n"
    "  add.s64   %rd177, %rd176, %rd172;\n"
    "  ld.global.u8   %rs1, [%rd177];\n"
    "  cvt.rn.f32.u16   %f179, %rs1;\n"
    "  mov.f32   %f180, 0f41000000;\n"
    "  sub.f32   %f181, %f180, %f179;\n"
    "  ld.global.f32   %f17, [%rd175];\n"
    "  mul.f32   %f18, %f17, %f181;\n"
    "  ld.global.u8   %rs2, [%rd177+1];\n"
    "  cvt.rn.f32.u16   %f182, %rs2;\n"
    "  sub.f32   %f183, %f180, %f182;\n"
    "  ld.global.f32   %f19, [%rd175+4];\n"
    "  mul.f32   %f20, %f19, %f183;\n"
    "  mov.f32   %f245, 0f00000000;\n"
    "  mov.f32   %f725, %f245;\n"
    "  mov.f32   %f726, %f245;\n"
    "  mov.f32   %f727, %f245;\n"
    "  mov.f32   %f728, %f245;\n"
    "  @%p23 bra   $L__BB9_38;\n"
    "  add.s32   %r308, %r40, 8;\n"
    "  cvt.u64.u32   %rd178, %r308;\n"
    "  add.s64   %rd179, %rd20, %rd178;\n"
    "  shl.b64   %rd181, %rd179, 2;\n"
    "  add.s64   %rd182, %rd173, %rd181;\n"
    "  add.s64   %rd184, %rd176, %rd179;\n"
    "  ld.global.u8   %rs3, [%rd184];\n"
    "  cvt.rn.f32.u16   %f184, %rs3;\n"
    "  sub.f32   %f186, %f180, %f184;\n"
    "  ld.global.f32   %f725, [%rd182];\n"
    "  mul.f32   %f727, %f725, %f186;\n"
    "  ld.global.u8   %rs4, [%rd184+1];\n"
    "  cvt.rn.f32.u16   %f187, %rs4;\n"
    "  sub.f32   %f188, %f180, %f187;\n"
    "  ld.global.f32   %f726, [%rd182+4];\n"
    "  mul.f32   %f728, %f726, %f188;\n"
    "$L__BB9_38:\n"
    "  setp.lt.u32   %p24, %r14, %r15;\n"
    "  lop3.b32 %r309, %r47, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r312, %r47, 4;\n"
    "  lop3.b32 %r311, %r312, 0x000f000f, 0x43004300, 0xea;\n"
    "  mov.u32   %r737, 1065369472;\n"
    "  mov.u32   %r738, -1022835960;\n"
    "  fma.rn.bf16x2 %r313, %r309, %r737, %r738;\n"
    "  fma.rn.bf16x2 %r317, %r311, %r737, %r738;\n"
    "  lop3.b32 %r321, %r51, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r324, %r51, 4;\n"
    "  lop3.b32 %r323, %r324, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r325, %r321, %r737, %r738;\n"
    "  fma.rn.bf16x2 %r329, %r323, %r737, %r738;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r333, %r334, %r335, %r336}, [%r300];\n"
    "  mov.f32   %f221, %f245;\n"
    "  mov.f32   %f222, %f245;\n"
    "  mov.f32   %f223, %f245;\n"
    "  mov.f32   %f224, %f245;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f221, %f222, %f223, %f224}, {%r333, %r334, %r335, %r336}, {%r313, %r317}, {%f221, %f222, %f223, %f224};\n"
    "  mov.f32   %f229, %f245;\n"
    "  mov.f32   %f230, %f245;\n"
    "  mov.f32   %f231, %f245;\n"
    "  mov.f32   %f232, %f245;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f229, %f230, %f231, %f232}, {%r333, %r334, %r335, %r336}, {%r325, %r329}, {%f229, %f230, %f231, %f232};\n"
    "  add.s32   %r354, %r300, 4352;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r350, %r351, %r352, %r353}, [%r354];\n"
    "  mov.f32   %f237, %f245;\n"
    "  mov.f32   %f238, %f245;\n"
    "  mov.f32   %f239, %f245;\n"
    "  mov.f32   %f240, %f245;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f237, %f238, %f239, %f240}, {%r350, %r351, %r352, %r353}, {%r313, %r317}, {%f237, %f238, %f239, %f240};\n"
    "  mov.f32   %f246, %f245;\n"
    "  mov.f32   %f247, %f245;\n"
    "  mov.f32   %f248, %f245;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f245, %f246, %f247, %f248}, {%r350, %r351, %r352, %r353}, {%r325, %r329}, {%f245, %f246, %f247, %f248};\n"
    "  shr.u32   %r368, %r47, 8;\n"
    "  lop3.b32 %r367, %r368, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r370, %r47, 12;\n"
    "  lop3.b32 %r369, %r370, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r371, %r367, %r737, %r738;\n"
    "  fma.rn.bf16x2 %r375, %r369, %r737, %r738;\n"
    "  shr.u32   %r380, %r51, 8;\n"
    "  lop3.b32 %r379, %r380, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r382, %r51, 12;\n"
    "  lop3.b32 %r381, %r382, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r383, %r379, %r737, %r738;\n"
    "  fma.rn.bf16x2 %r387, %r381, %r737, %r738;\n"
    "  add.s32   %r395, %r300, 32;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r391, %r392, %r393, %r394}, [%r395];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f221, %f222, %f223, %f224}, {%r391, %r392, %r393, %r394}, {%r371, %r375}, {%f221, %f222, %f223, %f224};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f229, %f230, %f231, %f232}, {%r391, %r392, %r393, %r394}, {%r383, %r387}, {%f229, %f230, %f231, %f232};\n"
    "  add.s32   %r412, %r300, 4384;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r408, %r409, %r410, %r411}, [%r412];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f237, %f238, %f239, %f240}, {%r408, %r409, %r410, %r411}, {%r371, %r375}, {%f237, %f238, %f239, %f240};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f245, %f246, %f247, %f248}, {%r408, %r409, %r410, %r411}, {%r383, %r387}, {%f245, %f246, %f247, %f248};\n"
    "  lop3.b32 %r425, %r46, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r428, %r46, 4;\n"
    "  lop3.b32 %r427, %r428, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r429, %r425, %r737, %r738;\n"
    "  fma.rn.bf16x2 %r433, %r427, %r737, %r738;\n"
    "  lop3.b32 %r437, %r50, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r440, %r50, 4;\n"
    "  lop3.b32 %r439, %r440, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r441, %r437, %r737, %r738;\n"
    "  fma.rn.bf16x2 %r445, %r439, %r737, %r738;\n"
    "  add.s32   %r453, %r300, 64;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r449, %r450, %r451, %r452}, [%r453];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f221, %f222, %f223, %f224}, {%r449, %r450, %r451, %r452}, {%r429, %r433}, {%f221, %f222, %f223, %f224};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f229, %f230, %f231, %f232}, {%r449, %r450, %r451, %r452}, {%r441, %r445}, {%f229, %f230, %f231, %f232};\n"
    "  add.s32   %r470, %r300, 4416;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r466, %r467, %r468, %r469}, [%r470];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f237, %f238, %f239, %f240}, {%r466, %r467, %r468, %r469}, {%r429, %r433}, {%f237, %f238, %f239, %f240};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f245, %f246, %f247, %f248}, {%r466, %r467, %r468, %r469}, {%r441, %r445}, {%f245, %f246, %f247, %f248};\n"
    "  shr.u32   %r484, %r46, 8;\n"
    "  lop3.b32 %r483, %r484, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r486, %r46, 12;\n"
    "  lop3.b32 %r485, %r486, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r487, %r483, %r737, %r738;\n"
    "  fma.rn.bf16x2 %r491, %r485, %r737, %r738;\n"
    "  shr.u32   %r496, %r50, 8;\n"
    "  lop3.b32 %r495, %r496, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r498, %r50, 12;\n"
    "  lop3.b32 %r497, %r498, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r499, %r495, %r737, %r738;\n"
    "  fma.rn.bf16x2 %r503, %r497, %r737, %r738;\n"
    "  add.s32   %r511, %r300, 96;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r507, %r508, %r509, %r510}, [%r511];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f221, %f222, %f223, %f224}, {%r507, %r508, %r509, %r510}, {%r487, %r491}, {%f221, %f222, %f223, %f224};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f229, %f230, %f231, %f232}, {%r507, %r508, %r509, %r510}, {%r499, %r503}, {%f229, %f230, %f231, %f232};\n"
    "  add.s32   %r528, %r300, 4448;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r524, %r525, %r526, %r527}, [%r528];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f237, %f238, %f239, %f240}, {%r524, %r525, %r526, %r527}, {%r487, %r491}, {%f237, %f238, %f239, %f240};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f245, %f246, %f247, %f248}, {%r524, %r525, %r526, %r527}, {%r499, %r503}, {%f245, %f246, %f247, %f248};\n"
    "  lop3.b32 %r541, %r45, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r544, %r45, 4;\n"
    "  lop3.b32 %r543, %r544, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r545, %r541, %r737, %r738;\n"
    "  fma.rn.bf16x2 %r549, %r543, %r737, %r738;\n"
    "  lop3.b32 %r553, %r49, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r556, %r49, 4;\n"
    "  lop3.b32 %r555, %r556, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r557, %r553, %r737, %r738;\n"
    "  fma.rn.bf16x2 %r561, %r555, %r737, %r738;\n"
    "  add.s32   %r569, %r300, 128;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r565, %r566, %r567, %r568}, [%r569];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f221, %f222, %f223, %f224}, {%r565, %r566, %r567, %r568}, {%r545, %r549}, {%f221, %f222, %f223, %f224};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f229, %f230, %f231, %f232}, {%r565, %r566, %r567, %r568}, {%r557, %r561}, {%f229, %f230, %f231, %f232};\n"
    "  add.s32   %r586, %r300, 4480;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r582, %r583, %r584, %r585}, [%r586];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f237, %f238, %f239, %f240}, {%r582, %r583, %r584, %r585}, {%r545, %r549}, {%f237, %f238, %f239, %f240};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f245, %f246, %f247, %f248}, {%r582, %r583, %r584, %r585}, {%r557, %r561}, {%f245, %f246, %f247, %f248};\n"
    "  shr.u32   %r600, %r45, 8;\n"
    "  lop3.b32 %r599, %r600, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r602, %r45, 12;\n"
    "  lop3.b32 %r601, %r602, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r603, %r599, %r737, %r738;\n"
    "  fma.rn.bf16x2 %r607, %r601, %r737, %r738;\n"
    "  shr.u32   %r612, %r49, 8;\n"
    "  lop3.b32 %r611, %r612, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r614, %r49, 12;\n"
    "  lop3.b32 %r613, %r614, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r615, %r611, %r737, %r738;\n"
    "  fma.rn.bf16x2 %r619, %r613, %r737, %r738;\n"
    "  add.s32   %r627, %r300, 160;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r623, %r624, %r625, %r626}, [%r627];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f221, %f222, %f223, %f224}, {%r623, %r624, %r625, %r626}, {%r603, %r607}, {%f221, %f222, %f223, %f224};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f229, %f230, %f231, %f232}, {%r623, %r624, %r625, %r626}, {%r615, %r619}, {%f229, %f230, %f231, %f232};\n"
    "  add.s32   %r644, %r300, 4512;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r640, %r641, %r642, %r643}, [%r644];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f237, %f238, %f239, %f240}, {%r640, %r641, %r642, %r643}, {%r603, %r607}, {%f237, %f238, %f239, %f240};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f245, %f246, %f247, %f248}, {%r640, %r641, %r642, %r643}, {%r615, %r619}, {%f245, %f246, %f247, %f248};\n"
    "  lop3.b32 %r657, %r44, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r660, %r44, 4;\n"
    "  lop3.b32 %r659, %r660, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r661, %r657, %r737, %r738;\n"
    "  fma.rn.bf16x2 %r665, %r659, %r737, %r738;\n"
    "  lop3.b32 %r669, %r48, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r672, %r48, 4;\n"
    "  lop3.b32 %r671, %r672, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r673, %r669, %r737, %r738;\n"
    "  fma.rn.bf16x2 %r677, %r671, %r737, %r738;\n"
    "  add.s32   %r685, %r300, 192;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r681, %r682, %r683, %r684}, [%r685];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f221, %f222, %f223, %f224}, {%r681, %r682, %r683, %r684}, {%r661, %r665}, {%f221, %f222, %f223, %f224};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f229, %f230, %f231, %f232}, {%r681, %r682, %r683, %r684}, {%r673, %r677}, {%f229, %f230, %f231, %f232};\n"
    "  add.s32   %r702, %r300, 4544;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r698, %r699, %r700, %r701}, [%r702];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f237, %f238, %f239, %f240}, {%r698, %r699, %r700, %r701}, {%r661, %r665}, {%f237, %f238, %f239, %f240};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f245, %f246, %f247, %f248}, {%r698, %r699, %r700, %r701}, {%r673, %r677}, {%f245, %f246, %f247, %f248};\n"
    "  shr.u32   %r716, %r44, 8;\n"
    "  lop3.b32 %r715, %r716, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r718, %r44, 12;\n"
    "  lop3.b32 %r717, %r718, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r719, %r715, %r737, %r738;\n"
    "  fma.rn.bf16x2 %r723, %r717, %r737, %r738;\n"
    "  shr.u32   %r728, %r48, 8;\n"
    "  lop3.b32 %r727, %r728, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r730, %r48, 12;\n"
    "  lop3.b32 %r729, %r730, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r731, %r727, %r737, %r738;\n"
    "  fma.rn.bf16x2 %r735, %r729, %r737, %r738;\n"
    "  add.s32   %r743, %r300, 224;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r739, %r740, %r741, %r742}, [%r743];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f221, %f222, %f223, %f224}, {%r739, %r740, %r741, %r742}, {%r719, %r723}, {%f221, %f222, %f223, %f224};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f229, %f230, %f231, %f232}, {%r739, %r740, %r741, %r742}, {%r731, %r735}, {%f229, %f230, %f231, %f232};\n"
    "  add.s32   %r760, %r300, 4576;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r756, %r757, %r758, %r759}, [%r760];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f237, %f238, %f239, %f240}, {%r756, %r757, %r758, %r759}, {%r719, %r723}, {%f237, %f238, %f239, %f240};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f245, %f246, %f247, %f248}, {%r756, %r757, %r758, %r759}, {%r731, %r735}, {%f245, %f246, %f247, %f248};\n"
    "  cvt.u64.u32   %rd185, %r39;\n"
    "  cvt.u64.u32   %rd186, %r3;\n"
    "  cvt.u64.u32   %rd187, %r124;\n"
    "  mul.lo.s64   %rd188, %rd19, %rd187;\n"
    "  add.s64   %rd189, %rd188, %rd186;\n"
    "  add.s64   %rd190, %rd189, %rd185;\n"
    "  shl.b64   %rd192, %rd190, 2;\n"
    "  add.s64   %rd21, %rd191, %rd192;\n"
    "  @%p24 bra   $L__BB9_48;\n"
    "  bra.uni   $L__BB9_39;\n"
    "$L__BB9_48:\n"
    "  setp.ge.u32   %p29, %r39, %r5;\n"
    "  mov.f32   %f734, 0f00000000;\n"
    "  mov.f32   %f733, %f734;\n"
    "  @%p29 bra   $L__BB9_50;\n"
    "  ld.global.f32   %f733, [%rd21];\n"
    "$L__BB9_50:\n"
    "  or.b32    %r777, %r39, 8;\n"
    "  setp.ge.u32   %p30, %r777, %r5;\n"
    "  @%p30 bra   $L__BB9_52;\n"
    "  ld.global.f32   %f734, [%rd21+32];\n"
    "$L__BB9_52:\n"
    "  or.b32    %r778, %r39, 16;\n"
    "  setp.ge.u32   %p31, %r778, %r5;\n"
    "  fma.rn.f32 %f515, %f733, %f18, %f745;\n"
    "  fma.rn.f32 %f745, %f221, %f17, %f515;\n"
    "  fma.rn.f32 %f523, %f733, %f20, %f746;\n"
    "  fma.rn.f32 %f746, %f222, %f19, %f523;\n"
    "  fma.rn.f32 %f531, %f734, %f18, %f747;\n"
    "  fma.rn.f32 %f747, %f223, %f17, %f531;\n"
    "  fma.rn.f32 %f539, %f734, %f20, %f748;\n"
    "  fma.rn.f32 %f748, %f224, %f19, %f539;\n"
    "  fma.rn.f32 %f547, %f733, %f727, %f744;\n"
    "  fma.rn.f32 %f744, %f229, %f725, %f547;\n"
    "  fma.rn.f32 %f555, %f733, %f728, %f743;\n"
    "  fma.rn.f32 %f743, %f230, %f726, %f555;\n"
    "  fma.rn.f32 %f563, %f734, %f727, %f742;\n"
    "  fma.rn.f32 %f742, %f231, %f725, %f563;\n"
    "  fma.rn.f32 %f571, %f734, %f728, %f741;\n"
    "  fma.rn.f32 %f741, %f232, %f726, %f571;\n"
    "  mov.f32   %f736, 0f00000000;\n"
    "  mov.f32   %f735, %f736;\n"
    "  @%p31 bra   $L__BB9_54;\n"
    "  ld.global.f32   %f735, [%rd21+64];\n"
    "$L__BB9_54:\n"
    "  or.b32    %r779, %r39, 24;\n"
    "  setp.ge.u32   %p32, %r779, %r5;\n"
    "  @%p32 bra   $L__BB9_56;\n"
    "  ld.global.f32   %f736, [%rd21+96];\n"
    "$L__BB9_56:\n"
    "  fma.rn.f32 %f581, %f735, %f18, %f749;\n"
    "  fma.rn.f32 %f749, %f237, %f17, %f581;\n"
    "  fma.rn.f32 %f589, %f735, %f20, %f750;\n"
    "  fma.rn.f32 %f750, %f238, %f19, %f589;\n"
    "  fma.rn.f32 %f597, %f736, %f18, %f751;\n"
    "  fma.rn.f32 %f751, %f239, %f17, %f597;\n"
    "  fma.rn.f32 %f605, %f736, %f20, %f752;\n"
    "  fma.rn.f32 %f752, %f240, %f19, %f605;\n"
    "  fma.rn.f32 %f613, %f735, %f727, %f740;\n"
    "  fma.rn.f32 %f740, %f245, %f725, %f613;\n"
    "  fma.rn.f32 %f621, %f735, %f728, %f739;\n"
    "  fma.rn.f32 %f739, %f246, %f726, %f621;\n"
    "  fma.rn.f32 %f629, %f736, %f727, %f738;\n"
    "  fma.rn.f32 %f738, %f247, %f725, %f629;\n"
    "  fma.rn.f32 %f637, %f736, %f728, %f737;\n"
    "  fma.rn.f32 %f737, %f248, %f726, %f637;\n"
    "  bra.uni   $L__BB9_57;\n"
    "$L__BB9_39:\n"
    "  setp.ge.u32   %p25, %r39, %r5;\n"
    "  mov.f32   %f730, 0f00000000;\n"
    "  mov.f32   %f729, %f730;\n"
    "  @%p25 bra   $L__BB9_41;\n"
    "  ld.global.f32   %f729, [%rd21];\n"
    "$L__BB9_41:\n"
    "  or.b32    %r774, %r39, 8;\n"
    "  setp.ge.u32   %p26, %r774, %r5;\n"
    "  @%p26 bra   $L__BB9_43;\n"
    "  ld.global.f32   %f730, [%rd21+32];\n"
    "$L__BB9_43:\n"
    "  or.b32    %r775, %r39, 16;\n"
    "  setp.ge.u32   %p27, %r775, %r5;\n"
    "  fma.rn.f32 %f447, %f729, %f18, %f745;\n"
    "  fma.rn.f32 %f745, %f221, %f17, %f447;\n"
    "  fma.rn.f32 %f455, %f729, %f20, %f746;\n"
    "  fma.rn.f32 %f746, %f222, %f19, %f455;\n"
    "  fma.rn.f32 %f463, %f730, %f18, %f747;\n"
    "  fma.rn.f32 %f747, %f223, %f17, %f463;\n"
    "  fma.rn.f32 %f471, %f730, %f20, %f748;\n"
    "  fma.rn.f32 %f748, %f224, %f19, %f471;\n"
    "  mov.f32   %f732, 0f00000000;\n"
    "  mov.f32   %f731, %f732;\n"
    "  @%p27 bra   $L__BB9_45;\n"
    "  ld.global.f32   %f731, [%rd21+64];\n"
    "$L__BB9_45:\n"
    "  or.b32    %r776, %r39, 24;\n"
    "  setp.ge.u32   %p28, %r776, %r5;\n"
    "  @%p28 bra   $L__BB9_47;\n"
    "  ld.global.f32   %f732, [%rd21+96];\n"
    "$L__BB9_47:\n"
    "  fma.rn.f32 %f481, %f731, %f18, %f749;\n"
    "  fma.rn.f32 %f749, %f237, %f17, %f481;\n"
    "  fma.rn.f32 %f489, %f731, %f20, %f750;\n"
    "  fma.rn.f32 %f750, %f238, %f19, %f489;\n"
    "  fma.rn.f32 %f497, %f732, %f18, %f751;\n"
    "  fma.rn.f32 %f751, %f239, %f17, %f497;\n"
    "  fma.rn.f32 %f505, %f732, %f20, %f752;\n"
    "  fma.rn.f32 %f752, %f240, %f19, %f505;\n"
    "$L__BB9_57:\n"
    "  bar.sync 0;\n"
    "  @%p13 bra   $L__BB9_20;\n"
    "$L__BB9_58:\n"
    "  setp.ge.u32   %p34, %r13, %r15;\n"
    "  @%p34 bra   $L__BB9_102;\n"
    "  setp.eq.s32   %p35, %r128, 1;\n"
    "  cvt.u64.u32   %rd22, %r125;\n"
    "  cvt.u64.u32   %rd23, %r40;\n"
    "  cvt.u64.u32   %rd193, %r124;\n"
    "  mul.lo.s64   %rd24, %rd2, %rd193;\n"
    "  @%p35 bra   $L__BB9_68;\n"
    "  bra.uni   $L__BB9_60;\n"
    "$L__BB9_68:\n"
    "  setp.eq.s64   %p40, %rd54, 0;\n"
    "  add.s32   %r785, %r39, %r3;\n"
    "  cvt.u64.u32   %rd222, %r785;\n"
    "  mul.lo.s64   %rd223, %rd222, %rd22;\n"
    "  add.s64   %rd224, %rd223, %rd23;\n"
    "  cvta.to.global.u64   %rd225, %rd55;\n"
    "  shl.b64   %rd226, %rd224, 2;\n"
    "  add.s64   %rd25, %rd225, %rd226;\n"
    "  shl.b64   %rd227, %rd224, 1;\n"
    "  add.s64   %rd26, %rd225, %rd227;\n"
    "  or.b32    %r97, %r39, 8;\n"
    "  add.s32   %r786, %r97, %r3;\n"
    "  cvt.u64.u32   %rd228, %r786;\n"
    "  mul.lo.s64   %rd229, %rd228, %rd22;\n"
    "  add.s64   %rd230, %rd229, %rd23;\n"
    "  shl.b64   %rd231, %rd230, 2;\n"
    "  add.s64   %rd27, %rd225, %rd231;\n"
    "  shl.b64   %rd232, %rd230, 1;\n"
    "  add.s64   %rd28, %rd225, %rd232;\n"
    "  @%p40 bra   $L__BB9_77;\n"
    "  setp.ge.u32   %p41, %r39, %r5;\n"
    "  @%p41 bra   $L__BB9_73;\n"
    "  setp.eq.s32   %p42, %r127, 0;\n"
    "  cvta.to.global.u64   %rd236, %rd54;\n"
    "  add.s64   %rd238, %rd236, %rd227;\n"
    "  ld.global.u32   %r790, [%rd238];\n"
    "  shl.b32   %r787, %r790, 16;\n"
    "  mov.b32 %f645, %r787;\n"
    "  add.f32   %f117, %f745, %f645;\n"
    "  and.b32    %r788, %r790, -65536;\n"
    "  mov.b32 %f646, %r788;\n"
    "  add.f32   %f118, %f746, %f646;\n"
    "  @%p42 bra   $L__BB9_72;\n"
    "  st.global.f32   [%rd25], %f117;\n"
    "  st.global.f32   [%rd25+4], %f118;\n"
    "  bra.uni   $L__BB9_73;\n"
    "$L__BB9_60:\n"
    "  setp.ge.u32   %p36, %r39, %r5;\n"
    "  @%p36 bra   $L__BB9_62;\n"
    "  add.s32   %r781, %r39, %r3;\n"
    "  cvt.u64.u32   %rd194, %r781;\n"
    "  add.s64   %rd195, %rd24, %rd194;\n"
    "  mul.lo.s64   %rd196, %rd195, %rd22;\n"
    "  add.s64   %rd197, %rd196, %rd23;\n"
    "  cvta.to.global.u64   %rd198, %rd56;\n"
    "  shl.b64   %rd199, %rd197, 2;\n"
    "  add.s64   %rd200, %rd198, %rd199;\n"
    "  st.global.f32   [%rd200], %f745;\n"
    "  st.global.f32   [%rd200+4], %f746;\n"
    "$L__BB9_62:\n"
    "  or.b32    %r94, %r39, 8;\n"
    "  setp.ge.u32   %p37, %r94, %r5;\n"
    "  @%p37 bra   $L__BB9_64;\n"
    "  add.s32   %r782, %r94, %r3;\n"
    "  cvt.u64.u32   %rd201, %r782;\n"
    "  add.s64   %rd202, %rd24, %rd201;\n"
    "  mul.lo.s64   %rd203, %rd202, %rd22;\n"
    "  add.s64   %rd204, %rd203, %rd23;\n"
    "  cvta.to.global.u64   %rd205, %rd56;\n"
    "  shl.b64   %rd206, %rd204, 2;\n"
    "  add.s64   %rd207, %rd205, %rd206;\n"
    "  st.global.f32   [%rd207], %f747;\n"
    "  st.global.f32   [%rd207+4], %f748;\n"
    "$L__BB9_64:\n"
    "  or.b32    %r95, %r39, 16;\n"
    "  setp.ge.u32   %p38, %r95, %r5;\n"
    "  @%p38 bra   $L__BB9_66;\n"
    "  add.s32   %r783, %r95, %r3;\n"
    "  cvt.u64.u32   %rd208, %r783;\n"
    "  add.s64   %rd209, %rd24, %rd208;\n"
    "  mul.lo.s64   %rd210, %rd209, %rd22;\n"
    "  add.s64   %rd211, %rd210, %rd23;\n"
    "  cvta.to.global.u64   %rd212, %rd56;\n"
    "  shl.b64   %rd213, %rd211, 2;\n"
    "  add.s64   %rd214, %rd212, %rd213;\n"
    "  st.global.f32   [%rd214], %f749;\n"
    "  st.global.f32   [%rd214+4], %f750;\n"
    "$L__BB9_66:\n"
    "  or.b32    %r96, %r39, 24;\n"
    "  setp.ge.u32   %p39, %r96, %r5;\n"
    "  @%p39 bra   $L__BB9_102;\n"
    "  add.s32   %r784, %r96, %r3;\n"
    "  cvt.u64.u32   %rd215, %r784;\n"
    "  add.s64   %rd216, %rd24, %rd215;\n"
    "  mul.lo.s64   %rd217, %rd216, %rd22;\n"
    "  add.s64   %rd218, %rd217, %rd23;\n"
    "  cvta.to.global.u64   %rd219, %rd56;\n"
    "  shl.b64   %rd220, %rd218, 2;\n"
    "  add.s64   %rd221, %rd219, %rd220;\n"
    "  st.global.f32   [%rd221], %f751;\n"
    "  st.global.f32   [%rd221+4], %f752;\n"
    "  bra.uni   $L__BB9_102;\n"
    "$L__BB9_77:\n"
    "  setp.ge.u32   %p45, %r39, %r5;\n"
    "  @%p45 bra   $L__BB9_81;\n"
    "  setp.eq.s32   %p46, %r127, 0;\n"
    "  @%p46 bra   $L__BB9_80;\n"
    "  st.global.f32   [%rd25], %f745;\n"
    "  st.global.f32   [%rd25+4], %f746;\n"
    "  bra.uni   $L__BB9_81;\n"
    "$L__BB9_72:\n"
    "  cvt.rn.bf16x2.f32 %r791, %f118, %f117;\n"
    "  st.global.u32   [%rd26], %r791;\n"
    "$L__BB9_73:\n"
    "  setp.ge.u32   %p43, %r97, %r5;\n"
    "  @%p43 bra   $L__BB9_85;\n"
    "  setp.eq.s32   %p44, %r127, 0;\n"
    "  cvta.to.global.u64   %rd242, %rd54;\n"
    "  add.s64   %rd244, %rd242, %rd232;\n"
    "  ld.global.u32   %r795, [%rd244];\n"
    "  shl.b32   %r792, %r795, 16;\n"
    "  mov.b32 %f649, %r792;\n"
    "  add.f32   %f119, %f747, %f649;\n"
    "  and.b32    %r793, %r795, -65536;\n"
    "  mov.b32 %f650, %r793;\n"
    "  add.f32   %f120, %f748, %f650;\n"
    "  @%p44 bra   $L__BB9_76;\n"
    "  st.global.f32   [%rd27], %f119;\n"
    "  st.global.f32   [%rd27+4], %f120;\n"
    "  bra.uni   $L__BB9_85;\n"
    "$L__BB9_76:\n"
    "  cvt.rn.bf16x2.f32 %r796, %f120, %f119;\n"
    "  st.global.u32   [%rd28], %r796;\n"
    "  bra.uni   $L__BB9_85;\n"
    "$L__BB9_80:\n"
    "  cvt.rn.bf16x2.f32 %r797, %f746, %f745;\n"
    "  st.global.u32   [%rd26], %r797;\n"
    "$L__BB9_81:\n"
    "  setp.ge.u32   %p47, %r97, %r5;\n"
    "  @%p47 bra   $L__BB9_85;\n"
    "  setp.eq.s32   %p48, %r127, 0;\n"
    "  @%p48 bra   $L__BB9_84;\n"
    "  st.global.f32   [%rd27], %f747;\n"
    "  st.global.f32   [%rd27+4], %f748;\n"
    "  bra.uni   $L__BB9_85;\n"
    "$L__BB9_84:\n"
    "  cvt.rn.bf16x2.f32 %r798, %f748, %f747;\n"
    "  st.global.u32   [%rd28], %r798;\n"
    "$L__BB9_85:\n"
    "  or.b32    %r99, %r39, 16;\n"
    "  add.s32   %r799, %r99, %r3;\n"
    "  cvt.u64.u32   %rd245, %r799;\n"
    "  mul.lo.s64   %rd246, %rd245, %rd22;\n"
    "  add.s64   %rd247, %rd246, %rd23;\n"
    "  shl.b64   %rd249, %rd247, 2;\n"
    "  add.s64   %rd29, %rd225, %rd249;\n"
    "  shl.b64   %rd250, %rd247, 1;\n"
    "  add.s64   %rd30, %rd225, %rd250;\n"
    "  add.s32   %r800, %r799, 8;\n"
    "  cvt.u64.u32   %rd251, %r800;\n"
    "  mul.lo.s64   %rd252, %rd251, %rd22;\n"
    "  add.s64   %rd253, %rd252, %rd23;\n"
    "  shl.b64   %rd254, %rd253, 2;\n"
    "  add.s64   %rd31, %rd225, %rd254;\n"
    "  shl.b64   %rd255, %rd253, 1;\n"
    "  add.s64   %rd32, %rd225, %rd255;\n"
    "  @%p40 bra   $L__BB9_94;\n"
    "  setp.ge.u32   %p50, %r99, %r5;\n"
    "  @%p50 bra   $L__BB9_90;\n"
    "  setp.eq.s32   %p51, %r127, 0;\n"
    "  cvta.to.global.u64   %rd259, %rd54;\n"
    "  add.s64   %rd261, %rd259, %rd250;\n"
    "  ld.global.u32   %r804, [%rd261];\n"
    "  shl.b32   %r801, %r804, 16;\n"
    "  mov.b32 %f657, %r801;\n"
    "  add.f32   %f121, %f749, %f657;\n"
    "  and.b32    %r802, %r804, -65536;\n"
    "  mov.b32 %f658, %r802;\n"
    "  add.f32   %f122, %f750, %f658;\n"
    "  @%p51 bra   $L__BB9_89;\n"
    "  st.global.f32   [%rd29], %f121;\n"
    "  st.global.f32   [%rd29+4], %f122;\n"
    "  bra.uni   $L__BB9_90;\n"
    "$L__BB9_94:\n"
    "  setp.ge.u32   %p54, %r99, %r5;\n"
    "  @%p54 bra   $L__BB9_98;\n"
    "  setp.eq.s32   %p55, %r127, 0;\n"
    "  @%p55 bra   $L__BB9_97;\n"
    "  st.global.f32   [%rd29], %f749;\n"
    "  st.global.f32   [%rd29+4], %f750;\n"
    "  bra.uni   $L__BB9_98;\n"
    "$L__BB9_89:\n"
    "  cvt.rn.bf16x2.f32 %r805, %f122, %f121;\n"
    "  st.global.u32   [%rd30], %r805;\n"
    "$L__BB9_90:\n"
    "  or.b32    %r100, %r39, 24;\n"
    "  setp.ge.u32   %p52, %r100, %r5;\n"
    "  @%p52 bra   $L__BB9_102;\n"
    "  setp.eq.s32   %p53, %r127, 0;\n"
    "  add.s32   %r808, %r100, %r3;\n"
    "  cvt.u64.u32   %rd262, %r808;\n"
    "  mul.lo.s64   %rd263, %rd262, %rd22;\n"
    "  add.s64   %rd264, %rd263, %rd23;\n"
    "  cvta.to.global.u64   %rd265, %rd54;\n"
    "  shl.b64   %rd266, %rd264, 1;\n"
    "  add.s64   %rd267, %rd265, %rd266;\n"
    "  ld.global.u32   %r809, [%rd267];\n"
    "  shl.b32   %r806, %r809, 16;\n"
    "  mov.b32 %f661, %r806;\n"
    "  add.f32   %f123, %f751, %f661;\n"
    "  and.b32    %r807, %r809, -65536;\n"
    "  mov.b32 %f662, %r807;\n"
    "  add.f32   %f124, %f752, %f662;\n"
    "  @%p53 bra   $L__BB9_93;\n"
    "  st.global.f32   [%rd31], %f123;\n"
    "  st.global.f32   [%rd31+4], %f124;\n"
    "  bra.uni   $L__BB9_102;\n"
    "$L__BB9_93:\n"
    "  cvt.rn.bf16x2.f32 %r810, %f124, %f123;\n"
    "  st.global.u32   [%rd32], %r810;\n"
    "  bra.uni   $L__BB9_102;\n"
    "$L__BB9_97:\n"
    "  cvt.rn.bf16x2.f32 %r811, %f750, %f749;\n"
    "  st.global.u32   [%rd30], %r811;\n"
    "$L__BB9_98:\n"
    "  add.s32   %r812, %r99, 8;\n"
    "  setp.ge.u32   %p56, %r812, %r5;\n"
    "  @%p56 bra   $L__BB9_102;\n"
    "  setp.eq.s32   %p57, %r127, 0;\n"
    "  @%p57 bra   $L__BB9_101;\n"
    "  st.global.f32   [%rd31], %f751;\n"
    "  st.global.f32   [%rd31+4], %f752;\n"
    "  bra.uni   $L__BB9_102;\n"
    "$L__BB9_101:\n"
    "  cvt.rn.bf16x2.f32 %r813, %f752, %f751;\n"
    "  st.global.u32   [%rd32], %r813;\n"
    "$L__BB9_102:\n"
    "  setp.ge.u32   %p58, %r14, %r15;\n"
    "  @%p58 bra   $L__BB9_146;\n"
    "  setp.eq.s32   %p59, %r128, 1;\n"
    "  cvt.u64.u32   %rd33, %r125;\n"
    "  add.s32   %r815, %r40, 8;\n"
    "  cvt.u64.u32   %rd34, %r815;\n"
    "  cvt.u64.u32   %rd268, %r124;\n"
    "  mul.lo.s64   %rd35, %rd2, %rd268;\n"
    "  @%p59 bra   $L__BB9_112;\n"
    "  bra.uni   $L__BB9_104;\n"
    "$L__BB9_112:\n"
    "  setp.eq.s64   %p64, %rd54, 0;\n"
    "  add.s32   %r820, %r39, %r3;\n"
    "  cvt.u64.u32   %rd297, %r820;\n"
    "  mul.lo.s64   %rd298, %rd297, %rd33;\n"
    "  add.s64   %rd299, %rd298, %rd34;\n"
    "  cvta.to.global.u64   %rd300, %rd55;\n"
    "  shl.b64   %rd301, %rd299, 2;\n"
    "  add.s64   %rd36, %rd300, %rd301;\n"
    "  shl.b64   %rd302, %rd299, 1;\n"
    "  add.s64   %rd37, %rd300, %rd302;\n"
    "  or.b32    %r104, %r39, 8;\n"
    "  add.s32   %r821, %r104, %r3;\n"
    "  cvt.u64.u32   %rd303, %r821;\n"
    "  mul.lo.s64   %rd304, %rd303, %rd33;\n"
    "  add.s64   %rd305, %rd304, %rd34;\n"
    "  shl.b64   %rd306, %rd305, 2;\n"
    "  add.s64   %rd38, %rd300, %rd306;\n"
    "  shl.b64   %rd307, %rd305, 1;\n"
    "  add.s64   %rd39, %rd300, %rd307;\n"
    "  @%p64 bra   $L__BB9_121;\n"
    "  setp.ge.u32   %p65, %r39, %r5;\n"
    "  @%p65 bra   $L__BB9_117;\n"
    "  setp.eq.s32   %p66, %r127, 0;\n"
    "  cvta.to.global.u64   %rd311, %rd54;\n"
    "  add.s64   %rd313, %rd311, %rd302;\n"
    "  ld.global.u32   %r825, [%rd313];\n"
    "  shl.b32   %r822, %r825, 16;\n"
    "  mov.b32 %f669, %r822;\n"
    "  add.f32   %f125, %f744, %f669;\n"
    "  and.b32    %r823, %r825, -65536;\n"
    "  mov.b32 %f670, %r823;\n"
    "  add.f32   %f126, %f743, %f670;\n"
    "  @%p66 bra   $L__BB9_116;\n"
    "  st.global.f32   [%rd36], %f125;\n"
    "  st.global.f32   [%rd36+4], %f126;\n"
    "  bra.uni   $L__BB9_117;\n"
    "$L__BB9_104:\n"
    "  setp.ge.u32   %p60, %r39, %r5;\n"
    "  @%p60 bra   $L__BB9_106;\n"
    "  add.s32   %r816, %r39, %r3;\n"
    "  cvt.u64.u32   %rd269, %r816;\n"
    "  add.s64   %rd270, %rd35, %rd269;\n"
    "  mul.lo.s64   %rd271, %rd270, %rd33;\n"
    "  add.s64   %rd272, %rd271, %rd34;\n"
    "  cvta.to.global.u64   %rd273, %rd56;\n"
    "  shl.b64   %rd274, %rd272, 2;\n"
    "  add.s64   %rd275, %rd273, %rd274;\n"
    "  st.global.f32   [%rd275], %f744;\n"
    "  st.global.f32   [%rd275+4], %f743;\n"
    "$L__BB9_106:\n"
    "  or.b32    %r101, %r39, 8;\n"
    "  setp.ge.u32   %p61, %r101, %r5;\n"
    "  @%p61 bra   $L__BB9_108;\n"
    "  add.s32   %r817, %r101, %r3;\n"
    "  cvt.u64.u32   %rd276, %r817;\n"
    "  add.s64   %rd277, %rd35, %rd276;\n"
    "  mul.lo.s64   %rd278, %rd277, %rd33;\n"
    "  add.s64   %rd279, %rd278, %rd34;\n"
    "  cvta.to.global.u64   %rd280, %rd56;\n"
    "  shl.b64   %rd281, %rd279, 2;\n"
    "  add.s64   %rd282, %rd280, %rd281;\n"
    "  st.global.f32   [%rd282], %f742;\n"
    "  st.global.f32   [%rd282+4], %f741;\n"
    "$L__BB9_108:\n"
    "  or.b32    %r102, %r39, 16;\n"
    "  setp.ge.u32   %p62, %r102, %r5;\n"
    "  @%p62 bra   $L__BB9_110;\n"
    "  add.s32   %r818, %r102, %r3;\n"
    "  cvt.u64.u32   %rd283, %r818;\n"
    "  add.s64   %rd284, %rd35, %rd283;\n"
    "  mul.lo.s64   %rd285, %rd284, %rd33;\n"
    "  add.s64   %rd286, %rd285, %rd34;\n"
    "  cvta.to.global.u64   %rd287, %rd56;\n"
    "  shl.b64   %rd288, %rd286, 2;\n"
    "  add.s64   %rd289, %rd287, %rd288;\n"
    "  st.global.f32   [%rd289], %f740;\n"
    "  st.global.f32   [%rd289+4], %f739;\n"
    "$L__BB9_110:\n"
    "  or.b32    %r103, %r39, 24;\n"
    "  setp.ge.u32   %p63, %r103, %r5;\n"
    "  @%p63 bra   $L__BB9_146;\n"
    "  add.s32   %r819, %r103, %r3;\n"
    "  cvt.u64.u32   %rd290, %r819;\n"
    "  add.s64   %rd291, %rd35, %rd290;\n"
    "  mul.lo.s64   %rd292, %rd291, %rd33;\n"
    "  add.s64   %rd293, %rd292, %rd34;\n"
    "  cvta.to.global.u64   %rd294, %rd56;\n"
    "  shl.b64   %rd295, %rd293, 2;\n"
    "  add.s64   %rd296, %rd294, %rd295;\n"
    "  st.global.f32   [%rd296], %f738;\n"
    "  st.global.f32   [%rd296+4], %f737;\n"
    "  bra.uni   $L__BB9_146;\n"
    "$L__BB9_121:\n"
    "  setp.ge.u32   %p69, %r39, %r5;\n"
    "  @%p69 bra   $L__BB9_125;\n"
    "  setp.eq.s32   %p70, %r127, 0;\n"
    "  @%p70 bra   $L__BB9_124;\n"
    "  st.global.f32   [%rd36], %f744;\n"
    "  st.global.f32   [%rd36+4], %f743;\n"
    "  bra.uni   $L__BB9_125;\n"
    "$L__BB9_116:\n"
    "  cvt.rn.bf16x2.f32 %r826, %f126, %f125;\n"
    "  st.global.u32   [%rd37], %r826;\n"
    "$L__BB9_117:\n"
    "  setp.ge.u32   %p67, %r104, %r5;\n"
    "  @%p67 bra   $L__BB9_129;\n"
    "  setp.eq.s32   %p68, %r127, 0;\n"
    "  cvta.to.global.u64   %rd317, %rd54;\n"
    "  add.s64   %rd319, %rd317, %rd307;\n"
    "  ld.global.u32   %r830, [%rd319];\n"
    "  shl.b32   %r827, %r830, 16;\n"
    "  mov.b32 %f673, %r827;\n"
    "  add.f32   %f127, %f742, %f673;\n"
    "  and.b32    %r828, %r830, -65536;\n"
    "  mov.b32 %f674, %r828;\n"
    "  add.f32   %f128, %f741, %f674;\n"
    "  @%p68 bra   $L__BB9_120;\n"
    "  st.global.f32   [%rd38], %f127;\n"
    "  st.global.f32   [%rd38+4], %f128;\n"
    "  bra.uni   $L__BB9_129;\n"
    "$L__BB9_120:\n"
    "  cvt.rn.bf16x2.f32 %r831, %f128, %f127;\n"
    "  st.global.u32   [%rd39], %r831;\n"
    "  bra.uni   $L__BB9_129;\n"
    "$L__BB9_124:\n"
    "  cvt.rn.bf16x2.f32 %r832, %f743, %f744;\n"
    "  st.global.u32   [%rd37], %r832;\n"
    "$L__BB9_125:\n"
    "  setp.ge.u32   %p71, %r104, %r5;\n"
    "  @%p71 bra   $L__BB9_129;\n"
    "  setp.eq.s32   %p72, %r127, 0;\n"
    "  @%p72 bra   $L__BB9_128;\n"
    "  st.global.f32   [%rd38], %f742;\n"
    "  st.global.f32   [%rd38+4], %f741;\n"
    "  bra.uni   $L__BB9_129;\n"
    "$L__BB9_128:\n"
    "  cvt.rn.bf16x2.f32 %r833, %f741, %f742;\n"
    "  st.global.u32   [%rd39], %r833;\n"
    "$L__BB9_129:\n"
    "  or.b32    %r106, %r39, 16;\n"
    "  add.s32   %r834, %r106, %r3;\n"
    "  cvt.u64.u32   %rd320, %r834;\n"
    "  mul.lo.s64   %rd321, %rd320, %rd33;\n"
    "  add.s64   %rd322, %rd321, %rd34;\n"
    "  shl.b64   %rd324, %rd322, 2;\n"
    "  add.s64   %rd40, %rd300, %rd324;\n"
    "  shl.b64   %rd325, %rd322, 1;\n"
    "  add.s64   %rd41, %rd300, %rd325;\n"
    "  add.s32   %r835, %r834, 8;\n"
    "  cvt.u64.u32   %rd326, %r835;\n"
    "  mul.lo.s64   %rd327, %rd326, %rd33;\n"
    "  add.s64   %rd328, %rd327, %rd34;\n"
    "  shl.b64   %rd329, %rd328, 2;\n"
    "  add.s64   %rd42, %rd300, %rd329;\n"
    "  shl.b64   %rd330, %rd328, 1;\n"
    "  add.s64   %rd43, %rd300, %rd330;\n"
    "  @%p64 bra   $L__BB9_138;\n"
    "  setp.ge.u32   %p74, %r106, %r5;\n"
    "  @%p74 bra   $L__BB9_134;\n"
    "  setp.eq.s32   %p75, %r127, 0;\n"
    "  cvta.to.global.u64   %rd334, %rd54;\n"
    "  add.s64   %rd336, %rd334, %rd325;\n"
    "  ld.global.u32   %r839, [%rd336];\n"
    "  shl.b32   %r836, %r839, 16;\n"
    "  mov.b32 %f681, %r836;\n"
    "  add.f32   %f129, %f740, %f681;\n"
    "  and.b32    %r837, %r839, -65536;\n"
    "  mov.b32 %f682, %r837;\n"
    "  add.f32   %f130, %f739, %f682;\n"
    "  @%p75 bra   $L__BB9_133;\n"
    "  st.global.f32   [%rd40], %f129;\n"
    "  st.global.f32   [%rd40+4], %f130;\n"
    "  bra.uni   $L__BB9_134;\n"
    "$L__BB9_138:\n"
    "  setp.ge.u32   %p78, %r106, %r5;\n"
    "  @%p78 bra   $L__BB9_142;\n"
    "  setp.eq.s32   %p79, %r127, 0;\n"
    "  @%p79 bra   $L__BB9_141;\n"
    "  st.global.f32   [%rd40], %f740;\n"
    "  st.global.f32   [%rd40+4], %f739;\n"
    "  bra.uni   $L__BB9_142;\n"
    "$L__BB9_133:\n"
    "  cvt.rn.bf16x2.f32 %r840, %f130, %f129;\n"
    "  st.global.u32   [%rd41], %r840;\n"
    "$L__BB9_134:\n"
    "  or.b32    %r107, %r39, 24;\n"
    "  setp.ge.u32   %p76, %r107, %r5;\n"
    "  @%p76 bra   $L__BB9_146;\n"
    "  setp.eq.s32   %p77, %r127, 0;\n"
    "  add.s32   %r843, %r107, %r3;\n"
    "  cvt.u64.u32   %rd337, %r843;\n"
    "  mul.lo.s64   %rd338, %rd337, %rd33;\n"
    "  add.s64   %rd339, %rd338, %rd34;\n"
    "  cvta.to.global.u64   %rd340, %rd54;\n"
    "  shl.b64   %rd341, %rd339, 1;\n"
    "  add.s64   %rd342, %rd340, %rd341;\n"
    "  ld.global.u32   %r844, [%rd342];\n"
    "  shl.b32   %r841, %r844, 16;\n"
    "  mov.b32 %f685, %r841;\n"
    "  add.f32   %f131, %f738, %f685;\n"
    "  and.b32    %r842, %r844, -65536;\n"
    "  mov.b32 %f686, %r842;\n"
    "  add.f32   %f132, %f737, %f686;\n"
    "  @%p77 bra   $L__BB9_137;\n"
    "  st.global.f32   [%rd42], %f131;\n"
    "  st.global.f32   [%rd42+4], %f132;\n"
    "  bra.uni   $L__BB9_146;\n"
    "$L__BB9_137:\n"
    "  cvt.rn.bf16x2.f32 %r845, %f132, %f131;\n"
    "  st.global.u32   [%rd43], %r845;\n"
    "  bra.uni   $L__BB9_146;\n"
    "$L__BB9_141:\n"
    "  cvt.rn.bf16x2.f32 %r846, %f739, %f740;\n"
    "  st.global.u32   [%rd41], %r846;\n"
    "$L__BB9_142:\n"
    "  add.s32   %r847, %r106, 8;\n"
    "  setp.ge.u32   %p80, %r847, %r5;\n"
    "  @%p80 bra   $L__BB9_146;\n"
    "  setp.eq.s32   %p81, %r127, 0;\n"
    "  @%p81 bra   $L__BB9_145;\n"
    "  st.global.f32   [%rd42], %f738;\n"
    "  st.global.f32   [%rd42+4], %f737;\n"
    "  bra.uni   $L__BB9_146;\n"
    "$L__BB9_145:\n"
    "  cvt.rn.bf16x2.f32 %r848, %f737, %f738;\n"
    "  st.global.u32   [%rd43], %r848;\n"
    "$L__BB9_146:\n"
    "  setp.eq.s32   %p82, %r128, 1;\n"
    "  @%p82 bra   $L__BB9_172;\n"
    "  mov.u32 %r849, %ctaid.z;\n"
    "  mov.u32 %r850, %nctaid.x;\n"
    "  mov.u32 %r851, %ctaid.x;\n"
    "  mad.lo.s32   %r108, %r850, %r849, %r851;\n"
    "  bar.sync 0;\n"
    "  setp.ne.s32   %p83, %r912, 0;\n"
    "  @%p83 bra   $L__BB9_151;\n"
    "  ld.param.u64   %rd410, [awq_w4_gemm_m32_param_8];\n"
    "  fence.acq_rel.gpu;\n"
    "  mul.wide.u32   %rd344, %r108, 4;\n"
    "  add.s64   %rd343, %rd410, %rd344;\n"
    "  mov.u32   %r853, 1;\n"
    "  atom.global.add.u32 %r852, [%rd343], %r853;\n"
    "  add.s32   %r854, %r128, -1;\n"
    "  setp.eq.s32   %p1, %r852, %r854;\n"
    "  setp.ne.s32   %p84, %r852, %r854;\n"
    "  @%p84 bra   $L__BB9_150;\n"
    "  fence.acq_rel.gpu;\n"
    "$L__BB9_150:\n"
    "  selp.u32   %r855, 1, 0, %p1;\n"
    "  st.shared.u32   [_ZZ15awq_w4_gemm_m32E6s_last], %r855;\n"
    "$L__BB9_151:\n"
    "  bar.sync 0;\n"
    "  ld.shared.u32   %r856, [_ZZ15awq_w4_gemm_m32E6s_last];\n"
    "  setp.eq.s32   %p85, %r856, 0;\n"
    "  @%p85 bra   $L__BB9_172;\n"
    "  mov.u32 %r857, %ctaid.x;\n"
    "  shl.b32   %r110, %r5, 7;\n"
    "  setp.ge.u32   %p86, %r912, %r110;\n"
    "  @%p86 bra   $L__BB9_170;\n"
    "  cvt.u64.u32   %rd44, %r125;\n"
    "  cvt.u64.u32   %rd45, %r124;\n"
    "  add.s32   %r111, %r128, -1;\n"
    "  and.b32    %r112, %r128, 3;\n"
    "  sub.s32   %r113, %r128, %r112;\n"
    "  shl.b32   %r114, %r857, 7;\n"
    "$L__BB9_154:\n"
    "  shr.u32   %r116, %r912, 7;\n"
    "  and.b32    %r858, %r912, 127;\n"
    "  add.s32   %r117, %r858, %r114;\n"
    "  setp.ge.u32   %p87, %r117, %r125;\n"
    "  @%p87 bra   $L__BB9_169;\n"
    "  setp.eq.s32   %p88, %r128, 0;\n"
    "  @%p88 bra   $L__BB9_163;\n"
    "  setp.lt.u32   %p89, %r111, 3;\n"
    "  add.s32   %r860, %r116, %r3;\n"
    "  cvt.u64.u32   %rd46, %r860;\n"
    "  cvt.u64.u32   %rd47, %r117;\n"
    "  mov.f32   %f772, 0f00000000;\n"
    "  mov.u32   %r915, 0;\n"
    "  @%p89 bra   $L__BB9_159;\n"
    "  mov.f32   %f772, 0f00000000;\n"
    "  mov.u32   %r915, 0;\n"
    "  mov.u32   %r914, %r113;\n"
    "$L__BB9_158:\n"
    "  cvt.u64.u32   %rd349, %r915;\n"
    "  mul.lo.s64   %rd350, %rd349, %rd45;\n"
    "  add.s64   %rd351, %rd350, %rd46;\n"
    "  mul.lo.s64   %rd352, %rd351, %rd44;\n"
    "  add.s64   %rd353, %rd352, %rd47;\n"
    "  shl.b64   %rd354, %rd353, 2;\n"
    "  add.s64   %rd345, %rd56, %rd354;\n"
    "  ld.global.cg.f32 %f696, [%rd345];\n"
    "  add.f32   %f700, %f772, %f696;\n"
    "  add.s32   %r862, %r915, 1;\n"
    "  cvt.u64.u32   %rd355, %r862;\n"
    "  mul.lo.s64   %rd356, %rd355, %rd45;\n"
    "  add.s64   %rd357, %rd356, %rd46;\n"
    "  mul.lo.s64   %rd358, %rd357, %rd44;\n"
    "  add.s64   %rd359, %rd358, %rd47;\n"
    "  shl.b64   %rd360, %rd359, 2;\n"
    "  add.s64   %rd346, %rd56, %rd360;\n"
    "  ld.global.cg.f32 %f697, [%rd346];\n"
    "  add.f32   %f701, %f700, %f697;\n"
    "  add.s32   %r863, %r915, 2;\n"
    "  cvt.u64.u32   %rd361, %r863;\n"
    "  mul.lo.s64   %rd362, %rd361, %rd45;\n"
    "  add.s64   %rd363, %rd362, %rd46;\n"
    "  mul.lo.s64   %rd364, %rd363, %rd44;\n"
    "  add.s64   %rd365, %rd364, %rd47;\n"
    "  shl.b64   %rd366, %rd365, 2;\n"
    "  add.s64   %rd347, %rd56, %rd366;\n"
    "  ld.global.cg.f32 %f698, [%rd347];\n"
    "  add.f32   %f702, %f701, %f698;\n"
    "  add.s32   %r864, %r915, 3;\n"
    "  cvt.u64.u32   %rd367, %r864;\n"
    "  mul.lo.s64   %rd368, %rd367, %rd45;\n"
    "  add.s64   %rd369, %rd368, %rd46;\n"
    "  mul.lo.s64   %rd370, %rd369, %rd44;\n"
    "  add.s64   %rd371, %rd370, %rd47;\n"
    "  shl.b64   %rd372, %rd371, 2;\n"
    "  add.s64   %rd348, %rd56, %rd372;\n"
    "  ld.global.cg.f32 %f699, [%rd348];\n"
    "  add.f32   %f772, %f702, %f699;\n"
    "  add.s32   %r915, %r915, 4;\n"
    "  add.s32   %r914, %r914, -4;\n"
    "  setp.ne.s32   %p90, %r914, 0;\n"
    "  @%p90 bra   $L__BB9_158;\n"
    "$L__BB9_159:\n"
    "  setp.eq.s32   %p91, %r112, 0;\n"
    "  @%p91 bra   $L__BB9_164;\n"
    "  setp.eq.s32   %p92, %r112, 1;\n"
    "  cvt.u64.u32   %rd374, %r915;\n"
    "  mul.lo.s64   %rd375, %rd374, %rd45;\n"
    "  add.s64   %rd376, %rd375, %rd46;\n"
    "  mul.lo.s64   %rd377, %rd376, %rd44;\n"
    "  add.s64   %rd378, %rd377, %rd47;\n"
    "  shl.b64   %rd379, %rd378, 2;\n"
    "  add.s64   %rd373, %rd56, %rd379;\n"
    "  ld.global.cg.f32 %f703, [%rd373];\n"
    "  add.f32   %f772, %f772, %f703;\n"
    "  @%p92 bra   $L__BB9_164;\n"
    "  setp.eq.s32   %p93, %r112, 2;\n"
    "  add.s32   %r865, %r915, 1;\n"
    "  cvt.u64.u32   %rd381, %r865;\n"
    "  mul.lo.s64   %rd382, %rd381, %rd45;\n"
    "  add.s64   %rd383, %rd382, %rd46;\n"
    "  mul.lo.s64   %rd384, %rd383, %rd44;\n"
    "  add.s64   %rd385, %rd384, %rd47;\n"
    "  shl.b64   %rd386, %rd385, 2;\n"
    "  add.s64   %rd380, %rd56, %rd386;\n"
    "  ld.global.cg.f32 %f704, [%rd380];\n"
    "  add.f32   %f772, %f772, %f704;\n"
    "  @%p93 bra   $L__BB9_164;\n"
    "  add.s32   %r866, %r915, 2;\n"
    "  cvt.u64.u32   %rd388, %r866;\n"
    "  mul.lo.s64   %rd389, %rd388, %rd45;\n"
    "  add.s64   %rd390, %rd389, %rd46;\n"
    "  mul.lo.s64   %rd391, %rd390, %rd44;\n"
    "  add.s64   %rd392, %rd391, %rd47;\n"
    "  shl.b64   %rd393, %rd392, 2;\n"
    "  add.s64   %rd387, %rd56, %rd393;\n"
    "  ld.global.cg.f32 %f705, [%rd387];\n"
    "  add.f32   %f772, %f772, %f705;\n"
    "  bra.uni   $L__BB9_164;\n"
    "$L__BB9_163:\n"
    "  mov.f32   %f772, 0f00000000;\n"
    "$L__BB9_164:\n"
    "  add.s32   %r867, %r116, %r3;\n"
    "  cvt.u64.u32   %rd394, %r867;\n"
    "  mul.lo.s64   %rd395, %rd394, %rd44;\n"
    "  cvt.u64.u32   %rd396, %r117;\n"
    "  add.s64   %rd48, %rd395, %rd396;\n"
    "  setp.eq.s64   %p94, %rd54, 0;\n"
    "  @%p94 bra   $L__BB9_166;\n"
    "  cvta.to.global.u64   %rd397, %rd54;\n"
    "  shl.b64   %rd398, %rd48, 1;\n"
    "  add.s64   %rd399, %rd397, %rd398;\n"
    "  ld.global.u16   %r869, [%rd399];\n"
    "  shl.b32   %r868, %r869, 16;\n"
    "  mov.b32 %f707, %r868;\n"
    "  add.f32   %f772, %f772, %f707;\n"
    "$L__BB9_166:\n"
    "  setp.eq.s32   %p95, %r127, 0;\n"
    "  @%p95 bra   $L__BB9_168;\n"
    "  cvta.to.global.u64   %rd400, %rd55;\n"
    "  shl.b64   %rd401, %rd48, 2;\n"
    "  add.s64   %rd402, %rd400, %rd401;\n"
    "  st.global.f32   [%rd402], %f772;\n"
    "  bra.uni   $L__BB9_169;\n"
    "$L__BB9_168:\n"
    "  cvta.to.global.u64   %rd403, %rd55;\n"
    "  cvt.rn.bf16.f32 %rs5, %f772;\n"
    "  shl.b64   %rd404, %rd48, 1;\n"
    "  add.s64   %rd405, %rd403, %rd404;\n"
    "  st.global.u16   [%rd405], %rs5;\n"
    "$L__BB9_169:\n"
    "  add.s32   %r912, %r912, 256;\n"
    "  setp.lt.u32   %p96, %r912, %r110;\n"
    "  @%p96 bra   $L__BB9_154;\n"
    "$L__BB9_170:\n"
    "  @%p83 bra   $L__BB9_172;\n"
    "  ld.param.u64   %rd409, [awq_w4_gemm_m32_param_8];\n"
    "  cvta.to.global.u64   %rd406, %rd409;\n"
    "  mul.wide.u32   %rd407, %r108, 4;\n"
    "  add.s64   %rd408, %rd406, %rd407;\n"
    "  mov.u32   %r870, 0;\n"
    "  st.global.u32   [%rd408], %r870;\n"
    "$L__BB9_172:\n"
    "  ret;\n"
    "}\n"
    ".visible .entry awq_w4_gemm_m64(\n"
    "  .param .u64 awq_w4_gemm_m64_param_0,\n"
    "  .param .u64 awq_w4_gemm_m64_param_1,\n"
    "  .param .u64 awq_w4_gemm_m64_param_2,\n"
    "  .param .u64 awq_w4_gemm_m64_param_3,\n"
    "  .param .u64 awq_w4_gemm_m64_param_4,\n"
    "  .param .u64 awq_w4_gemm_m64_param_5,\n"
    "  .param .u64 awq_w4_gemm_m64_param_6,\n"
    "  .param .u64 awq_w4_gemm_m64_param_7,\n"
    "  .param .u64 awq_w4_gemm_m64_param_8,\n"
    "  .param .u32 awq_w4_gemm_m64_param_9,\n"
    "  .param .u32 awq_w4_gemm_m64_param_10,\n"
    "  .param .u32 awq_w4_gemm_m64_param_11,\n"
    "  .param .u32 awq_w4_gemm_m64_param_12,\n"
    "  .param .u32 awq_w4_gemm_m64_param_13\n"
    ")\n"
    ".maxntid 256, 1, 1\n"
    "{\n"
    "  .reg .pred   %p<152>;\n"
    "  .reg .b16   %rs<8>;\n"
    "  .reg .f32   %f<1518>;\n"
    "  .reg .b32   %r<1527>;\n"
    "  .reg .b64   %rd<577>;\n"
    "  .shared .align 16 .b8 _ZZ15awq_w4_gemm_m64E2xs[34816];\n"
    "  .shared .align 4 .u32 _ZZ15awq_w4_gemm_m64E6s_last;\n"
    "  ld.param.u64   %rd65, [awq_w4_gemm_m64_param_0];\n"
    "  ld.param.u64   %rd66, [awq_w4_gemm_m64_param_1];\n"
    "  ld.param.u64   %rd67, [awq_w4_gemm_m64_param_2];\n"
    "  ld.param.u64   %rd68, [awq_w4_gemm_m64_param_3];\n"
    "  ld.param.u64   %rd69, [awq_w4_gemm_m64_param_4];\n"
    "  ld.param.u64   %rd70, [awq_w4_gemm_m64_param_5];\n"
    "  ld.param.u64   %rd71, [awq_w4_gemm_m64_param_6];\n"
    "  ld.param.u64   %rd72, [awq_w4_gemm_m64_param_7];\n"
    "  ld.param.u32   %r144, [awq_w4_gemm_m64_param_9];\n"
    "  ld.param.u32   %r145, [awq_w4_gemm_m64_param_10];\n"
    "  ld.param.u32   %r146, [awq_w4_gemm_m64_param_11];\n"
    "  ld.param.u32   %r147, [awq_w4_gemm_m64_param_12];\n"
    "  ld.param.u32   %r148, [awq_w4_gemm_m64_param_13];\n"
    "  mov.u32 %r1523, %tid.x;\n"
    "  and.b32    %r2, %r1523, 31;\n"
    "  mov.u32 %r150, %ctaid.z;\n"
    "  shl.b32   %r3, %r150, 6;\n"
    "  max.u32   %r152, %r3, %r144;\n"
    "  sub.s32   %r153, %r152, %r3;\n"
    "  min.u32   %r4, %r153, 64;\n"
    "  mov.u32 %r151, %ctaid.y;\n"
    "  shr.u32   %r154, %r146, 7;\n"
    "  cvt.u64.u32   %rd1, %r154;\n"
    "  cvt.u64.u32   %rd2, %r151;\n"
    "  mul.wide.u32   %rd3, %r151, %r154;\n"
    "  cvt.u64.u32   %rd4, %r148;\n"
    "  and.b64    %rd74, %rd3, 144115183780888576;\n"
    "  setp.eq.s64   %p2, %rd74, 0;\n"
    "  @%p2 bra   $L__BB10_2;\n"
    "  div.u64   %rd575, %rd3, %rd4;\n"
    "  bra.uni   $L__BB10_3;\n"
    "$L__BB10_2:\n"
    "  cvt.u32.u64   %r155, %rd4;\n"
    "  cvt.u32.u64   %r156, %rd3;\n"
    "  div.u32   %r157, %r156, %r155;\n"
    "  cvt.u64.u32   %rd575, %r157;\n"
    "$L__BB10_3:\n"
    "  cvt.u32.u64   %r5, %rd575;\n"
    "  cvt.u32.u64   %r158, %rd2;\n"
    "  add.s32   %r159, %r158, 1;\n"
    "  cvt.u64.u32   %rd75, %r159;\n"
    "  mul.lo.s64   %rd8, %rd75, %rd1;\n"
    "  and.b64    %rd76, %rd8, 144115183780888576;\n"
    "  setp.eq.s64   %p3, %rd76, 0;\n"
    "  @%p3 bra   $L__BB10_5;\n"
    "  div.u64   %rd576, %rd8, %rd4;\n"
    "  bra.uni   $L__BB10_6;\n"
    "$L__BB10_5:\n"
    "  cvt.u32.u64   %r160, %rd4;\n"
    "  cvt.u32.u64   %r161, %rd8;\n"
    "  div.u32   %r162, %r161, %r160;\n"
    "  cvt.u64.u32   %rd576, %r162;\n"
    "$L__BB10_6:\n"
    "  cvt.u32.u64   %r6, %rd576;\n"
    "  mov.u32   %r163, 64;\n"
    "  sub.s32   %r7, %r163, %r4;\n"
    "  setp.eq.s32   %p4, %r7, 0;\n"
    "  @%p4 bra   $L__BB10_10;\n"
    "  shl.b32   %r8, %r7, 5;\n"
    "  setp.ge.u32   %p5, %r1523, %r8;\n"
    "  @%p5 bra   $L__BB10_10;\n"
    "  shl.b32   %r9, %r7, 4;\n"
    "  mov.u32   %r1480, %r1523;\n"
    "$L__BB10_9:\n"
    "  div.u32   %r164, %r1480, %r9;\n"
    "  mul.lo.s32   %r165, %r164, %r9;\n"
    "  sub.s32   %r166, %r1480, %r165;\n"
    "  shr.u32   %r167, %r166, 4;\n"
    "  add.s32   %r168, %r167, %r4;\n"
    "  shl.b32   %r169, %r166, 3;\n"
    "  and.b32    %r170, %r169, 120;\n"
    "  mad.lo.s32   %r171, %r168, 136, %r170;\n"
    "  shl.b32   %r172, %r171, 1;\n"
    "  mov.u32   %r173, _ZZ15awq_w4_gemm_m64E2xs;\n"
    "  mad.lo.s32   %r174, %r164, 17408, %r173;\n"
    "  add.s32   %r175, %r174, %r172;\n"
    "  mov.u32   %r176, 0;\n"
    "  st.shared.v4.u32   [%r175], {%r176, %r176, %r176, %r176};\n"
    "  add.s32   %r1480, %r1480, 256;\n"
    "  setp.lt.u32   %p6, %r1480, %r8;\n"
    "  @%p6 bra   $L__BB10_9;\n"
    "$L__BB10_10:\n"
    "  mov.u32 %r177, %ctaid.x;\n"
    "  shl.b32   %r186, %r177, 4;\n"
    "  shr.u32   %r187, %r1523, 4;\n"
    "  and.b32    %r188, %r187, 268435454;\n"
    "  add.s32   %r12, %r186, %r188;\n"
    "  or.b32    %r13, %r12, 1;\n"
    "  shr.u32   %r14, %r145, 3;\n"
    "  setp.ge.u32   %p7, %r5, %r6;\n"
    "  mov.u32   %r1504, 0;\n"
    "  mov.u32   %r1503, %r1504;\n"
    "  mov.u32   %r1502, %r1504;\n"
    "  mov.u32   %r1501, %r1504;\n"
    "  mov.u32   %r1500, %r1504;\n"
    "  mov.u32   %r1499, %r1504;\n"
    "  mov.u32   %r1498, %r1504;\n"
    "  mov.u32   %r1497, %r1504;\n"
    "  @%p7 bra   $L__BB10_18;\n"
    "  shl.b32   %r15, %r4, 4;\n"
    "  setp.ge.u32   %p8, %r1523, %r15;\n"
    "  @%p8 bra   $L__BB10_14;\n"
    "  cvt.u64.u32   %rd12, %r146;\n"
    "  shl.b64   %rd77, %rd575, 7;\n"
    "  and.b64    %rd13, %rd77, 549755813760;\n"
    "  add.s32   %r1482, %r187, %r3;\n"
    "  cvt.u16.u32   %rs1, %r1523;\n"
    "  and.b16    %rs2, %rs1, 15;\n"
    "  mul.wide.u16   %r190, %rs2, 8;\n"
    "  mad.lo.s32   %r1481, %r187, 136, %r190;\n"
    "  mov.u32   %r1483, %r1523;\n"
    "$L__BB10_13:\n"
    "  shl.b32   %r193, %r1483, 3;\n"
    "  and.b32    %r194, %r193, 120;\n"
    "  mul.wide.u32   %rd80, %r1481, 2;\n"
    "  mov.u32   %r195, _ZZ15awq_w4_gemm_m64E2xs;\n"
    "  { .reg .b64 %tmp;\n"
    "    cvt.u64.u32   %tmp, %r195;\n"
    "    cvta.shared.u64   %rd81, %tmp; }\n"
    "  add.s64   %rd78, %rd81, %rd80;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd78; cvt.u32.u64 %r191, t; }\n"
    "  cvt.u64.u32   %rd82, %r1482;\n"
    "  mul.lo.s64   %rd83, %rd82, %rd12;\n"
    "  cvt.u64.u32   %rd84, %r194;\n"
    "  add.s64   %rd85, %rd13, %rd84;\n"
    "  add.s64   %rd86, %rd85, %rd83;\n"
    "  shl.b64   %rd87, %rd86, 1;\n"
    "  add.s64   %rd79, %rd65, %rd87;\n"
    "  cp.async.ca.shared.global [%r191], [%rd79], 16;\n"
    "  add.s32   %r1482, %r1482, 16;\n"
    "  add.s32   %r1481, %r1481, 2176;\n"
    "  add.s32   %r1483, %r1483, 256;\n"
    "  setp.lt.u32   %p9, %r1483, %r15;\n"
    "  @%p9 bra   $L__BB10_13;\n"
    "$L__BB10_14:\n"
    "  setp.ge.u32   %p10, %r12, %r14;\n"
    "  cp.async.commit_group;\n"
    "  mov.u32   %r1504, 0;\n"
    "  mov.u32   %r1500, %r1504;\n"
    "  mov.u32   %r1499, %r1504;\n"
    "  mov.u32   %r1498, %r1504;\n"
    "  mov.u32   %r1497, %r1504;\n"
    "  @%p10 bra   $L__BB10_16;\n"
    "  cvt.u64.u32   %rd89, %r12;\n"
    "  mul.lo.s64   %rd90, %rd89, %rd1;\n"
    "  and.b64    %rd91, %rd575, 4294967295;\n"
    "  add.s64   %rd92, %rd90, %rd91;\n"
    "  shl.b64   %rd93, %rd92, 5;\n"
    "  cvt.u64.u32   %rd94, %r2;\n"
    "  or.b64    %rd95, %rd93, %rd94;\n"
    "  shl.b64   %rd96, %rd95, 4;\n"
    "  add.s64   %rd88, %rd66, %rd96;\n"
    "  ld.global.cs.v4.u32 {%r1500, %r1499, %r1498, %r1497}, [%rd88];\n"
    "$L__BB10_16:\n"
    "  setp.ge.u32   %p11, %r13, %r14;\n"
    "  mov.u32   %r1503, %r1504;\n"
    "  mov.u32   %r1502, %r1504;\n"
    "  mov.u32   %r1501, %r1504;\n"
    "  @%p11 bra   $L__BB10_18;\n"
    "  cvt.u64.u32   %rd98, %r13;\n"
    "  mul.lo.s64   %rd99, %rd98, %rd1;\n"
    "  and.b64    %rd100, %rd575, 4294967295;\n"
    "  add.s64   %rd101, %rd99, %rd100;\n"
    "  shl.b64   %rd102, %rd101, 5;\n"
    "  cvt.u64.u32   %rd103, %r2;\n"
    "  or.b64    %rd104, %rd102, %rd103;\n"
    "  shl.b64   %rd105, %rd104, 4;\n"
    "  add.s64   %rd97, %rd66, %rd105;\n"
    "  ld.global.cs.v4.u32 {%r1504, %r1503, %r1502, %r1501}, [%rd97];\n"
    "$L__BB10_18:\n"
    "  shr.u32   %r44, %r2, 2;\n"
    "  shl.b32   %r212, %r1523, 1;\n"
    "  and.b32    %r213, %r212, 6;\n"
    "  shl.b32   %r214, %r12, 3;\n"
    "  or.b32    %r45, %r214, %r213;\n"
    "  mov.f32   %f1449, 0f00000000;\n"
    "  mov.f32   %f1450, %f1449;\n"
    "  mov.f32   %f1451, %f1449;\n"
    "  mov.f32   %f1452, %f1449;\n"
    "  mov.f32   %f1453, %f1449;\n"
    "  mov.f32   %f1454, %f1449;\n"
    "  mov.f32   %f1455, %f1449;\n"
    "  mov.f32   %f1456, %f1449;\n"
    "  mov.f32   %f1457, %f1449;\n"
    "  mov.f32   %f1458, %f1449;\n"
    "  mov.f32   %f1459, %f1449;\n"
    "  mov.f32   %f1460, %f1449;\n"
    "  mov.f32   %f1461, %f1449;\n"
    "  mov.f32   %f1462, %f1449;\n"
    "  mov.f32   %f1463, %f1449;\n"
    "  mov.f32   %f1464, %f1449;\n"
    "  mov.f32   %f1465, %f1449;\n"
    "  mov.f32   %f1466, %f1449;\n"
    "  mov.f32   %f1467, %f1449;\n"
    "  mov.f32   %f1468, %f1449;\n"
    "  mov.f32   %f1469, %f1449;\n"
    "  mov.f32   %f1470, %f1449;\n"
    "  mov.f32   %f1471, %f1449;\n"
    "  mov.f32   %f1472, %f1449;\n"
    "  mov.f32   %f1473, %f1449;\n"
    "  mov.f32   %f1474, %f1449;\n"
    "  mov.f32   %f1475, %f1449;\n"
    "  mov.f32   %f1476, %f1449;\n"
    "  mov.f32   %f1477, %f1449;\n"
    "  mov.f32   %f1478, %f1449;\n"
    "  mov.f32   %f1479, %f1449;\n"
    "  mov.f32   %f1480, %f1449;\n"
    "  @%p7 bra   $L__BB10_77;\n"
    "  shl.b32   %r46, %r4, 4;\n"
    "  mov.f32   %f1449, 0f00000000;\n"
    "  cvta.to.global.u64   %rd207, %rd69;\n"
    "  mov.u32   %r1496, %r5;\n"
    "$L__BB10_20:\n"
    "  mov.u32   %r55, %r1504;\n"
    "  mov.u32   %r54, %r1503;\n"
    "  mov.u32   %r53, %r1502;\n"
    "  mov.u32   %r52, %r1501;\n"
    "  mov.u32   %r51, %r1500;\n"
    "  mov.u32   %r50, %r1499;\n"
    "  mov.u32   %r49, %r1498;\n"
    "  mov.u32   %r48, %r1497;\n"
    "  mov.u32   %r47, %r1496;\n"
    "  sub.s32   %r215, %r47, %r5;\n"
    "  and.b32    %r56, %r215, 1;\n"
    "  add.s32   %r1496, %r47, 1;\n"
    "  setp.lt.u32   %p13, %r1496, %r6;\n"
    "  @%p13 bra   $L__BB10_22;\n"
    "  bra.uni   $L__BB10_21;\n"
    "$L__BB10_22:\n"
    "  setp.ge.u32   %p14, %r1523, %r46;\n"
    "  @%p14 bra   $L__BB10_30;\n"
    "  mov.u32   %r225, -17;\n"
    "  sub.s32   %r226, %r225, %r1523;\n"
    "  not.b32   %r228, %r152;\n"
    "  add.s32   %r229, %r3, %r228;\n"
    "  max.u32   %r230, %r229, -65;\n"
    "  shl.b32   %r231, %r230, 4;\n"
    "  sub.s32   %r232, %r226, %r231;\n"
    "  shr.u32   %r233, %r232, 8;\n"
    "  add.s32   %r234, %r233, 1;\n"
    "  and.b32    %r235, %r234, 3;\n"
    "  setp.eq.s32   %p15, %r235, 0;\n"
    "  xor.b32    %r236, %r56, 1;\n"
    "  cvt.u64.u32   %rd14, %r236;\n"
    "  add.s32   %r237, %r47, 1;\n"
    "  mul.wide.u32   %rd15, %r237, 128;\n"
    "  mov.u32   %r1505, %r1523;\n"
    "  @%p15 bra   $L__BB10_27;\n"
    "  setp.eq.s32   %p16, %r235, 1;\n"
    "  shl.b32   %r252, %r1523, 3;\n"
    "  and.b32    %r253, %r252, 120;\n"
    "  mad.lo.s32   %r254, %r187, 136, %r253;\n"
    "  mul.lo.s64   %rd108, %rd14, 17408;\n"
    "  mov.u32   %r255, _ZZ15awq_w4_gemm_m64E2xs;\n"
    "  { .reg .b64 %tmp;\n"
    "    cvt.u64.u32   %tmp, %r255;\n"
    "    cvta.shared.u64   %rd109, %tmp; }\n"
    "  add.s64   %rd110, %rd109, %rd108;\n"
    "  mul.wide.u32   %rd111, %r254, 2;\n"
    "  add.s64   %rd106, %rd110, %rd111;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd106; cvt.u32.u64 %r238, t; }\n"
    "  cvt.u64.u32   %rd112, %r253;\n"
    "  add.s64   %rd16, %rd15, %rd112;\n"
    "  add.s32   %r256, %r187, %r3;\n"
    "  mul.wide.u32   %rd113, %r256, %r146;\n"
    "  add.s64   %rd114, %rd16, %rd113;\n"
    "  shl.b64   %rd115, %rd114, 1;\n"
    "  add.s64   %rd107, %rd65, %rd115;\n"
    "  cp.async.ca.shared.global [%r238], [%rd107], 16;\n"
    "  add.s32   %r1505, %r1523, 256;\n"
    "  @%p16 bra   $L__BB10_27;\n"
    "  mov.u32   %r259, -17;\n"
    "  sub.s32   %r260, %r259, %r1523;\n"
    "  sub.s32   %r266, %r260, %r231;\n"
    "  shr.u32   %r267, %r266, 8;\n"
    "  add.s32   %r268, %r267, 1;\n"
    "  and.b32    %r269, %r268, 3;\n"
    "  setp.eq.s32   %p17, %r269, 2;\n"
    "  add.s32   %r270, %r1523, 256;\n"
    "  shr.u32   %r271, %r270, 4;\n"
    "  shl.b32   %r272, %r270, 3;\n"
    "  and.b32    %r273, %r272, 120;\n"
    "  mad.lo.s32   %r274, %r271, 136, %r273;\n"
    "  mul.wide.u32   %rd121, %r274, 2;\n"
    "  add.s64   %rd116, %rd110, %rd121;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd116; cvt.u32.u64 %r257, t; }\n"
    "  add.s32   %r276, %r271, %r3;\n"
    "  mul.wide.u32   %rd122, %r276, %r146;\n"
    "  add.s64   %rd123, %rd16, %rd122;\n"
    "  shl.b64   %rd124, %rd123, 1;\n"
    "  add.s64   %rd117, %rd65, %rd124;\n"
    "  cp.async.ca.shared.global [%r257], [%rd117], 16;\n"
    "  add.s32   %r1505, %r1523, 512;\n"
    "  @%p17 bra   $L__BB10_27;\n"
    "  add.s32   %r279, %r1523, 512;\n"
    "  shr.u32   %r280, %r279, 4;\n"
    "  shl.b32   %r281, %r279, 3;\n"
    "  and.b32    %r282, %r281, 120;\n"
    "  mad.lo.s32   %r283, %r280, 136, %r282;\n"
    "  mul.wide.u32   %rd130, %r283, 2;\n"
    "  add.s64   %rd125, %rd110, %rd130;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd125; cvt.u32.u64 %r277, t; }\n"
    "  add.s32   %r285, %r280, %r3;\n"
    "  mul.wide.u32   %rd131, %r285, %r146;\n"
    "  add.s64   %rd132, %rd16, %rd131;\n"
    "  shl.b64   %rd133, %rd132, 1;\n"
    "  add.s64   %rd126, %rd65, %rd133;\n"
    "  cp.async.ca.shared.global [%r277], [%rd126], 16;\n"
    "  add.s32   %r1505, %r1523, 768;\n"
    "$L__BB10_27:\n"
    "  setp.lt.u32   %p18, %r232, 768;\n"
    "  @%p18 bra   $L__BB10_30;\n"
    "  shl.b32   %r294, %r1505, 3;\n"
    "  and.b32    %r61, %r294, 120;\n"
    "  cvt.u64.u32   %rd134, %r61;\n"
    "  add.s64   %rd17, %rd15, %rd134;\n"
    "  cvt.u64.u32   %rd18, %r146;\n"
    "$L__BB10_29:\n"
    "  shr.u32   %r303, %r1505, 4;\n"
    "  mad.lo.s32   %r304, %r303, 136, %r61;\n"
    "  mul.lo.s64   %rd143, %rd14, 17408;\n"
    "  mov.u32   %r305, _ZZ15awq_w4_gemm_m64E2xs;\n"
    "  { .reg .b64 %tmp;\n"
    "    cvt.u64.u32   %tmp, %r305;\n"
    "    cvta.shared.u64   %rd144, %tmp; }\n"
    "  add.s64   %rd145, %rd144, %rd143;\n"
    "  mul.wide.u32   %rd146, %r304, 2;\n"
    "  add.s64   %rd135, %rd145, %rd146;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd135; cvt.u32.u64 %r295, t; }\n"
    "  add.s32   %r306, %r303, %r3;\n"
    "  cvt.u64.u32   %rd147, %r306;\n"
    "  mul.lo.s64   %rd148, %rd147, %rd18;\n"
    "  add.s64   %rd149, %rd17, %rd148;\n"
    "  shl.b64   %rd150, %rd149, 1;\n"
    "  add.s64   %rd136, %rd65, %rd150;\n"
    "  cp.async.ca.shared.global [%r295], [%rd136], 16;\n"
    "  add.s32   %r307, %r1505, 256;\n"
    "  shr.u32   %r308, %r307, 4;\n"
    "  mad.lo.s32   %r309, %r308, 136, %r61;\n"
    "  mul.wide.u32   %rd151, %r309, 2;\n"
    "  add.s64   %rd137, %rd145, %rd151;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd137; cvt.u32.u64 %r297, t; }\n"
    "  add.s32   %r310, %r308, %r3;\n"
    "  cvt.u64.u32   %rd152, %r310;\n"
    "  mul.lo.s64   %rd153, %rd152, %rd18;\n"
    "  add.s64   %rd154, %rd17, %rd153;\n"
    "  shl.b64   %rd155, %rd154, 1;\n"
    "  add.s64   %rd138, %rd65, %rd155;\n"
    "  cp.async.ca.shared.global [%r297], [%rd138], 16;\n"
    "  add.s32   %r311, %r1505, 512;\n"
    "  shr.u32   %r312, %r311, 4;\n"
    "  mad.lo.s32   %r313, %r312, 136, %r61;\n"
    "  mul.wide.u32   %rd156, %r313, 2;\n"
    "  add.s64   %rd139, %rd145, %rd156;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd139; cvt.u32.u64 %r299, t; }\n"
    "  add.s32   %r314, %r312, %r3;\n"
    "  cvt.u64.u32   %rd157, %r314;\n"
    "  mul.lo.s64   %rd158, %rd157, %rd18;\n"
    "  add.s64   %rd159, %rd17, %rd158;\n"
    "  shl.b64   %rd160, %rd159, 1;\n"
    "  add.s64   %rd140, %rd65, %rd160;\n"
    "  cp.async.ca.shared.global [%r299], [%rd140], 16;\n"
    "  add.s32   %r315, %r1505, 768;\n"
    "  shr.u32   %r316, %r315, 4;\n"
    "  mad.lo.s32   %r317, %r316, 136, %r61;\n"
    "  mul.wide.u32   %rd161, %r317, 2;\n"
    "  add.s64   %rd141, %rd145, %rd161;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd141; cvt.u32.u64 %r301, t; }\n"
    "  add.s32   %r318, %r316, %r3;\n"
    "  cvt.u64.u32   %rd162, %r318;\n"
    "  mul.lo.s64   %rd163, %rd162, %rd18;\n"
    "  add.s64   %rd164, %rd17, %rd163;\n"
    "  shl.b64   %rd165, %rd164, 1;\n"
    "  add.s64   %rd142, %rd65, %rd165;\n"
    "  cp.async.ca.shared.global [%r301], [%rd142], 16;\n"
    "  add.s32   %r1505, %r1505, 1024;\n"
    "  setp.lt.u32   %p19, %r1505, %r46;\n"
    "  @%p19 bra   $L__BB10_29;\n"
    "$L__BB10_30:\n"
    "  setp.ge.u32   %p20, %r12, %r14;\n"
    "  cp.async.commit_group;\n"
    "  mov.u32   %r1504, 0;\n"
    "  mov.u32   %r1500, %r1504;\n"
    "  mov.u32   %r1499, %r1504;\n"
    "  mov.u32   %r1498, %r1504;\n"
    "  mov.u32   %r1497, %r1504;\n"
    "  @%p20 bra   $L__BB10_32;\n"
    "  add.s32   %r328, %r47, 1;\n"
    "  cvt.u64.u32   %rd167, %r328;\n"
    "  mul.wide.u32   %rd168, %r12, %r154;\n"
    "  add.s64   %rd169, %rd168, %rd167;\n"
    "  shl.b64   %rd170, %rd169, 5;\n"
    "  cvt.u64.u32   %rd171, %r2;\n"
    "  or.b64    %rd172, %rd170, %rd171;\n"
    "  shl.b64   %rd173, %rd172, 4;\n"
    "  add.s64   %rd166, %rd66, %rd173;\n"
    "  ld.global.cs.v4.u32 {%r1500, %r1499, %r1498, %r1497}, [%rd166];\n"
    "$L__BB10_32:\n"
    "  setp.ge.u32   %p21, %r13, %r14;\n"
    "  mov.u32   %r1503, %r1504;\n"
    "  mov.u32   %r1502, %r1504;\n"
    "  mov.u32   %r1501, %r1504;\n"
    "  @%p21 bra   $L__BB10_34;\n"
    "  add.s32   %r340, %r47, 1;\n"
    "  cvt.u64.u32   %rd175, %r340;\n"
    "  mul.wide.u32   %rd176, %r13, %r154;\n"
    "  add.s64   %rd177, %rd176, %rd175;\n"
    "  shl.b64   %rd178, %rd177, 5;\n"
    "  cvt.u64.u32   %rd179, %r2;\n"
    "  or.b64    %rd180, %rd178, %rd179;\n"
    "  shl.b64   %rd181, %rd180, 4;\n"
    "  add.s64   %rd174, %rd66, %rd181;\n"
    "  ld.global.cs.v4.u32 {%r1504, %r1503, %r1502, %r1501}, [%rd174];\n"
    "$L__BB10_34:\n"
    "  cp.async.wait_group 1;\n"
    "  bra.uni   $L__BB10_35;\n"
    "$L__BB10_21:\n"
    "  cp.async.wait_group 0;\n"
    "  mov.u32   %r1500, 0;\n"
    "  mov.u32   %r1499, %r1500;\n"
    "  mov.u32   %r1498, %r1500;\n"
    "  mov.u32   %r1497, %r1500;\n"
    "  mov.u32   %r1504, %r1500;\n"
    "  mov.u32   %r1503, %r1500;\n"
    "  mov.u32   %r1502, %r1500;\n"
    "  mov.u32   %r1501, %r1500;\n"
    "$L__BB10_35:\n"
    "  setp.ge.u32   %p22, %r12, %r14;\n"
    "  bar.sync 0;\n"
    "  @%p22 bra   $L__BB10_76;\n"
    "  setp.ge.u32   %p23, %r13, %r14;\n"
    "  shr.u32   %r347, %r2, 1;\n"
    "  and.b32    %r348, %r347, 8;\n"
    "  and.b32    %r349, %r1523, 15;\n"
    "  mad.lo.s32   %r350, %r349, 136, %r348;\n"
    "  mul.wide.u32   %rd183, %r56, 17408;\n"
    "  mov.u32   %r351, _ZZ15awq_w4_gemm_m64E2xs;\n"
    "  { .reg .b64 %tmp;\n"
    "    cvt.u64.u32   %tmp, %r351;\n"
    "    cvta.shared.u64   %rd184, %tmp; }\n"
    "  add.s64   %rd185, %rd184, %rd183;\n"
    "  mul.wide.u32   %rd186, %r350, 2;\n"
    "  add.s64   %rd182, %rd185, %rd186;\n"
    "  { .reg .u64 t; cvta.to.shared.u64 t, %rd182; cvt.u32.u64 %r344, t; }\n"
    "  cvt.u64.u32   %rd19, %r47;\n"
    "  mul.wide.u32   %rd20, %r47, %r145;\n"
    "  cvt.u64.u32   %rd187, %r45;\n"
    "  add.s64   %rd188, %rd20, %rd187;\n"
    "  cvta.to.global.u64   %rd189, %rd67;\n"
    "  shl.b64   %rd190, %rd188, 2;\n"
    "  add.s64   %rd191, %rd189, %rd190;\n"
    "  cvta.to.global.u64   %rd192, %rd68;\n"
    "  add.s64   %rd193, %rd192, %rd188;\n"
    "  ld.global.u8   %rs3, [%rd193];\n"
    "  cvt.rn.f32.u16   %f347, %rs3;\n"
    "  mov.f32   %f348, 0f41000000;\n"
    "  sub.f32   %f349, %f348, %f347;\n"
    "  ld.global.f32   %f33, [%rd191];\n"
    "  mul.f32   %f34, %f33, %f349;\n"
    "  ld.global.u8   %rs4, [%rd193+1];\n"
    "  cvt.rn.f32.u16   %f350, %rs4;\n"
    "  sub.f32   %f351, %f348, %f350;\n"
    "  ld.global.f32   %f35, [%rd191+4];\n"
    "  mul.f32   %f36, %f35, %f351;\n"
    "  mov.f32   %f413, 0f00000000;\n"
    "  mov.f32   %f1413, %f413;\n"
    "  mov.f32   %f1414, %f413;\n"
    "  mov.f32   %f1415, %f413;\n"
    "  mov.f32   %f1416, %f413;\n"
    "  @%p23 bra   $L__BB10_38;\n"
    "  add.s32   %r352, %r45, 8;\n"
    "  cvt.u64.u32   %rd194, %r352;\n"
    "  add.s64   %rd195, %rd20, %rd194;\n"
    "  shl.b64   %rd197, %rd195, 2;\n"
    "  add.s64   %rd198, %rd189, %rd197;\n"
    "  add.s64   %rd200, %rd192, %rd195;\n"
    "  ld.global.u8   %rs5, [%rd200];\n"
    "  cvt.rn.f32.u16   %f352, %rs5;\n"
    "  sub.f32   %f354, %f348, %f352;\n"
    "  ld.global.f32   %f1413, [%rd198];\n"
    "  mul.f32   %f1415, %f1413, %f354;\n"
    "  ld.global.u8   %rs6, [%rd200+1];\n"
    "  cvt.rn.f32.u16   %f355, %rs6;\n"
    "  sub.f32   %f356, %f348, %f355;\n"
    "  ld.global.f32   %f1414, [%rd198+4];\n"
    "  mul.f32   %f1416, %f1414, %f356;\n"
    "$L__BB10_38:\n"
    "  setp.lt.u32   %p24, %r13, %r14;\n"
    "  lop3.b32 %r353, %r51, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r356, %r51, 4;\n"
    "  lop3.b32 %r355, %r356, 0x000f000f, 0x43004300, 0xea;\n"
    "  mov.u32   %r781, 1065369472;\n"
    "  mov.u32   %r782, -1022835960;\n"
    "  fma.rn.bf16x2 %r357, %r353, %r781, %r782;\n"
    "  fma.rn.bf16x2 %r361, %r355, %r781, %r782;\n"
    "  lop3.b32 %r365, %r55, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r368, %r55, 4;\n"
    "  lop3.b32 %r367, %r368, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r369, %r365, %r781, %r782;\n"
    "  fma.rn.bf16x2 %r373, %r367, %r781, %r782;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r377, %r378, %r379, %r380}, [%r344];\n"
    "  mov.f32   %f389, %f413;\n"
    "  mov.f32   %f390, %f413;\n"
    "  mov.f32   %f391, %f413;\n"
    "  mov.f32   %f392, %f413;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f389, %f390, %f391, %f392}, {%r377, %r378, %r379, %r380}, {%r357, %r361}, {%f389, %f390, %f391, %f392};\n"
    "  mov.f32   %f397, %f413;\n"
    "  mov.f32   %f398, %f413;\n"
    "  mov.f32   %f399, %f413;\n"
    "  mov.f32   %f400, %f413;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f397, %f398, %f399, %f400}, {%r377, %r378, %r379, %r380}, {%r369, %r373}, {%f397, %f398, %f399, %f400};\n"
    "  add.s32   %r398, %r344, 4352;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r394, %r395, %r396, %r397}, [%r398];\n"
    "  mov.f32   %f405, %f413;\n"
    "  mov.f32   %f406, %f413;\n"
    "  mov.f32   %f407, %f413;\n"
    "  mov.f32   %f408, %f413;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f405, %f406, %f407, %f408}, {%r394, %r395, %r396, %r397}, {%r357, %r361}, {%f405, %f406, %f407, %f408};\n"
    "  mov.f32   %f414, %f413;\n"
    "  mov.f32   %f415, %f413;\n"
    "  mov.f32   %f416, %f413;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f413, %f414, %f415, %f416}, {%r394, %r395, %r396, %r397}, {%r369, %r373}, {%f413, %f414, %f415, %f416};\n"
    "  shr.u32   %r412, %r51, 8;\n"
    "  lop3.b32 %r411, %r412, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r414, %r51, 12;\n"
    "  lop3.b32 %r413, %r414, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r415, %r411, %r781, %r782;\n"
    "  fma.rn.bf16x2 %r419, %r413, %r781, %r782;\n"
    "  shr.u32   %r424, %r55, 8;\n"
    "  lop3.b32 %r423, %r424, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r426, %r55, 12;\n"
    "  lop3.b32 %r425, %r426, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r427, %r423, %r781, %r782;\n"
    "  fma.rn.bf16x2 %r431, %r425, %r781, %r782;\n"
    "  add.s32   %r439, %r344, 32;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r435, %r436, %r437, %r438}, [%r439];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f389, %f390, %f391, %f392}, {%r435, %r436, %r437, %r438}, {%r415, %r419}, {%f389, %f390, %f391, %f392};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f397, %f398, %f399, %f400}, {%r435, %r436, %r437, %r438}, {%r427, %r431}, {%f397, %f398, %f399, %f400};\n"
    "  add.s32   %r456, %r344, 4384;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r452, %r453, %r454, %r455}, [%r456];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f405, %f406, %f407, %f408}, {%r452, %r453, %r454, %r455}, {%r415, %r419}, {%f405, %f406, %f407, %f408};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f413, %f414, %f415, %f416}, {%r452, %r453, %r454, %r455}, {%r427, %r431}, {%f413, %f414, %f415, %f416};\n"
    "  lop3.b32 %r469, %r50, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r472, %r50, 4;\n"
    "  lop3.b32 %r471, %r472, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r473, %r469, %r781, %r782;\n"
    "  fma.rn.bf16x2 %r477, %r471, %r781, %r782;\n"
    "  lop3.b32 %r481, %r54, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r484, %r54, 4;\n"
    "  lop3.b32 %r483, %r484, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r485, %r481, %r781, %r782;\n"
    "  fma.rn.bf16x2 %r489, %r483, %r781, %r782;\n"
    "  add.s32   %r497, %r344, 64;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r493, %r494, %r495, %r496}, [%r497];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f389, %f390, %f391, %f392}, {%r493, %r494, %r495, %r496}, {%r473, %r477}, {%f389, %f390, %f391, %f392};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f397, %f398, %f399, %f400}, {%r493, %r494, %r495, %r496}, {%r485, %r489}, {%f397, %f398, %f399, %f400};\n"
    "  add.s32   %r514, %r344, 4416;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r510, %r511, %r512, %r513}, [%r514];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f405, %f406, %f407, %f408}, {%r510, %r511, %r512, %r513}, {%r473, %r477}, {%f405, %f406, %f407, %f408};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f413, %f414, %f415, %f416}, {%r510, %r511, %r512, %r513}, {%r485, %r489}, {%f413, %f414, %f415, %f416};\n"
    "  shr.u32   %r528, %r50, 8;\n"
    "  lop3.b32 %r527, %r528, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r530, %r50, 12;\n"
    "  lop3.b32 %r529, %r530, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r531, %r527, %r781, %r782;\n"
    "  fma.rn.bf16x2 %r535, %r529, %r781, %r782;\n"
    "  shr.u32   %r540, %r54, 8;\n"
    "  lop3.b32 %r539, %r540, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r542, %r54, 12;\n"
    "  lop3.b32 %r541, %r542, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r543, %r539, %r781, %r782;\n"
    "  fma.rn.bf16x2 %r547, %r541, %r781, %r782;\n"
    "  add.s32   %r555, %r344, 96;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r551, %r552, %r553, %r554}, [%r555];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f389, %f390, %f391, %f392}, {%r551, %r552, %r553, %r554}, {%r531, %r535}, {%f389, %f390, %f391, %f392};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f397, %f398, %f399, %f400}, {%r551, %r552, %r553, %r554}, {%r543, %r547}, {%f397, %f398, %f399, %f400};\n"
    "  add.s32   %r572, %r344, 4448;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r568, %r569, %r570, %r571}, [%r572];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f405, %f406, %f407, %f408}, {%r568, %r569, %r570, %r571}, {%r531, %r535}, {%f405, %f406, %f407, %f408};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f413, %f414, %f415, %f416}, {%r568, %r569, %r570, %r571}, {%r543, %r547}, {%f413, %f414, %f415, %f416};\n"
    "  lop3.b32 %r585, %r49, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r588, %r49, 4;\n"
    "  lop3.b32 %r587, %r588, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r589, %r585, %r781, %r782;\n"
    "  fma.rn.bf16x2 %r593, %r587, %r781, %r782;\n"
    "  lop3.b32 %r597, %r53, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r600, %r53, 4;\n"
    "  lop3.b32 %r599, %r600, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r601, %r597, %r781, %r782;\n"
    "  fma.rn.bf16x2 %r605, %r599, %r781, %r782;\n"
    "  add.s32   %r613, %r344, 128;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r609, %r610, %r611, %r612}, [%r613];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f389, %f390, %f391, %f392}, {%r609, %r610, %r611, %r612}, {%r589, %r593}, {%f389, %f390, %f391, %f392};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f397, %f398, %f399, %f400}, {%r609, %r610, %r611, %r612}, {%r601, %r605}, {%f397, %f398, %f399, %f400};\n"
    "  add.s32   %r630, %r344, 4480;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r626, %r627, %r628, %r629}, [%r630];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f405, %f406, %f407, %f408}, {%r626, %r627, %r628, %r629}, {%r589, %r593}, {%f405, %f406, %f407, %f408};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f413, %f414, %f415, %f416}, {%r626, %r627, %r628, %r629}, {%r601, %r605}, {%f413, %f414, %f415, %f416};\n"
    "  shr.u32   %r644, %r49, 8;\n"
    "  lop3.b32 %r643, %r644, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r646, %r49, 12;\n"
    "  lop3.b32 %r645, %r646, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r647, %r643, %r781, %r782;\n"
    "  fma.rn.bf16x2 %r651, %r645, %r781, %r782;\n"
    "  shr.u32   %r656, %r53, 8;\n"
    "  lop3.b32 %r655, %r656, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r658, %r53, 12;\n"
    "  lop3.b32 %r657, %r658, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r659, %r655, %r781, %r782;\n"
    "  fma.rn.bf16x2 %r663, %r657, %r781, %r782;\n"
    "  add.s32   %r671, %r344, 160;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r667, %r668, %r669, %r670}, [%r671];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f389, %f390, %f391, %f392}, {%r667, %r668, %r669, %r670}, {%r647, %r651}, {%f389, %f390, %f391, %f392};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f397, %f398, %f399, %f400}, {%r667, %r668, %r669, %r670}, {%r659, %r663}, {%f397, %f398, %f399, %f400};\n"
    "  add.s32   %r688, %r344, 4512;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r684, %r685, %r686, %r687}, [%r688];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f405, %f406, %f407, %f408}, {%r684, %r685, %r686, %r687}, {%r647, %r651}, {%f405, %f406, %f407, %f408};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f413, %f414, %f415, %f416}, {%r684, %r685, %r686, %r687}, {%r659, %r663}, {%f413, %f414, %f415, %f416};\n"
    "  lop3.b32 %r701, %r48, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r704, %r48, 4;\n"
    "  lop3.b32 %r703, %r704, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r705, %r701, %r781, %r782;\n"
    "  fma.rn.bf16x2 %r709, %r703, %r781, %r782;\n"
    "  lop3.b32 %r713, %r52, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r716, %r52, 4;\n"
    "  lop3.b32 %r715, %r716, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r717, %r713, %r781, %r782;\n"
    "  fma.rn.bf16x2 %r721, %r715, %r781, %r782;\n"
    "  add.s32   %r729, %r344, 192;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r725, %r726, %r727, %r728}, [%r729];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f389, %f390, %f391, %f392}, {%r725, %r726, %r727, %r728}, {%r705, %r709}, {%f389, %f390, %f391, %f392};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f397, %f398, %f399, %f400}, {%r725, %r726, %r727, %r728}, {%r717, %r721}, {%f397, %f398, %f399, %f400};\n"
    "  add.s32   %r746, %r344, 4544;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r742, %r743, %r744, %r745}, [%r746];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f405, %f406, %f407, %f408}, {%r742, %r743, %r744, %r745}, {%r705, %r709}, {%f405, %f406, %f407, %f408};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f413, %f414, %f415, %f416}, {%r742, %r743, %r744, %r745}, {%r717, %r721}, {%f413, %f414, %f415, %f416};\n"
    "  shr.u32   %r760, %r48, 8;\n"
    "  lop3.b32 %r759, %r760, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r762, %r48, 12;\n"
    "  lop3.b32 %r761, %r762, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r763, %r759, %r781, %r782;\n"
    "  fma.rn.bf16x2 %r767, %r761, %r781, %r782;\n"
    "  shr.u32   %r772, %r52, 8;\n"
    "  lop3.b32 %r771, %r772, 0x000f000f, 0x43004300, 0xea;\n"
    "  shr.u32   %r774, %r52, 12;\n"
    "  lop3.b32 %r773, %r774, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r775, %r771, %r781, %r782;\n"
    "  fma.rn.bf16x2 %r779, %r773, %r781, %r782;\n"
    "  add.s32   %r787, %r344, 224;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r783, %r784, %r785, %r786}, [%r787];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f389, %f390, %f391, %f392}, {%r783, %r784, %r785, %r786}, {%r763, %r767}, {%f389, %f390, %f391, %f392};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f397, %f398, %f399, %f400}, {%r783, %r784, %r785, %r786}, {%r775, %r779}, {%f397, %f398, %f399, %f400};\n"
    "  add.s32   %r804, %r344, 4576;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r800, %r801, %r802, %r803}, [%r804];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f405, %f406, %f407, %f408}, {%r800, %r801, %r802, %r803}, {%r763, %r767}, {%f405, %f406, %f407, %f408};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f413, %f414, %f415, %f416}, {%r800, %r801, %r802, %r803}, {%r775, %r779}, {%f413, %f414, %f415, %f416};\n"
    "  cvt.u64.u32   %rd201, %r44;\n"
    "  cvt.u64.u32   %rd202, %r3;\n"
    "  cvt.u64.u32   %rd203, %r144;\n"
    "  mul.lo.s64   %rd204, %rd19, %rd203;\n"
    "  add.s64   %rd205, %rd204, %rd202;\n"
    "  add.s64   %rd206, %rd205, %rd201;\n"
    "  shl.b64   %rd208, %rd206, 2;\n"
    "  add.s64   %rd21, %rd207, %rd208;\n"
    "  @%p24 bra   $L__BB10_48;\n"
    "  bra.uni   $L__BB10_39;\n"
    "$L__BB10_48:\n"
    "  setp.ge.u32   %p29, %r44, %r4;\n"
    "  mov.f32   %f1422, 0f00000000;\n"
    "  mov.f32   %f1421, %f1422;\n"
    "  @%p29 bra   $L__BB10_50;\n"
    "  ld.global.f32   %f1421, [%rd21];\n"
    "$L__BB10_50:\n"
    "  or.b32    %r821, %r44, 8;\n"
    "  setp.ge.u32   %p30, %r821, %r4;\n"
    "  @%p30 bra   $L__BB10_52;\n"
    "  ld.global.f32   %f1422, [%rd21+32];\n"
    "$L__BB10_52:\n"
    "  or.b32    %r822, %r44, 16;\n"
    "  setp.ge.u32   %p31, %r822, %r4;\n"
    "  fma.rn.f32 %f683, %f1421, %f34, %f1456;\n"
    "  fma.rn.f32 %f1456, %f389, %f33, %f683;\n"
    "  fma.rn.f32 %f691, %f1421, %f36, %f1455;\n"
    "  fma.rn.f32 %f1455, %f390, %f35, %f691;\n"
    "  fma.rn.f32 %f699, %f1422, %f34, %f1454;\n"
    "  fma.rn.f32 %f1454, %f391, %f33, %f699;\n"
    "  fma.rn.f32 %f707, %f1422, %f36, %f1453;\n"
    "  fma.rn.f32 %f1453, %f392, %f35, %f707;\n"
    "  fma.rn.f32 %f715, %f1421, %f1415, %f1472;\n"
    "  fma.rn.f32 %f1472, %f397, %f1413, %f715;\n"
    "  fma.rn.f32 %f723, %f1421, %f1416, %f1471;\n"
    "  fma.rn.f32 %f1471, %f398, %f1414, %f723;\n"
    "  fma.rn.f32 %f731, %f1422, %f1415, %f1470;\n"
    "  fma.rn.f32 %f1470, %f399, %f1413, %f731;\n"
    "  fma.rn.f32 %f739, %f1422, %f1416, %f1469;\n"
    "  fma.rn.f32 %f1469, %f400, %f1414, %f739;\n"
    "  mov.f32   %f1424, 0f00000000;\n"
    "  mov.f32   %f1423, %f1424;\n"
    "  @%p31 bra   $L__BB10_54;\n"
    "  ld.global.f32   %f1423, [%rd21+64];\n"
    "$L__BB10_54:\n"
    "  or.b32    %r823, %r44, 24;\n"
    "  setp.ge.u32   %p32, %r823, %r4;\n"
    "  @%p32 bra   $L__BB10_56;\n"
    "  ld.global.f32   %f1424, [%rd21+96];\n"
    "$L__BB10_56:\n"
    "  fma.rn.f32 %f749, %f1423, %f34, %f1452;\n"
    "  fma.rn.f32 %f1452, %f405, %f33, %f749;\n"
    "  fma.rn.f32 %f757, %f1423, %f36, %f1451;\n"
    "  fma.rn.f32 %f1451, %f406, %f35, %f757;\n"
    "  fma.rn.f32 %f765, %f1424, %f34, %f1450;\n"
    "  fma.rn.f32 %f1450, %f407, %f33, %f765;\n"
    "  fma.rn.f32 %f773, %f1424, %f36, %f1449;\n"
    "  fma.rn.f32 %f1449, %f408, %f35, %f773;\n"
    "  fma.rn.f32 %f781, %f1423, %f1415, %f1468;\n"
    "  fma.rn.f32 %f1468, %f413, %f1413, %f781;\n"
    "  fma.rn.f32 %f789, %f1423, %f1416, %f1467;\n"
    "  fma.rn.f32 %f1467, %f414, %f1414, %f789;\n"
    "  fma.rn.f32 %f797, %f1424, %f1415, %f1466;\n"
    "  fma.rn.f32 %f1466, %f415, %f1413, %f797;\n"
    "  fma.rn.f32 %f805, %f1424, %f1416, %f1465;\n"
    "  fma.rn.f32 %f1465, %f416, %f1414, %f805;\n"
    "  bra.uni   $L__BB10_57;\n"
    "$L__BB10_39:\n"
    "  setp.ge.u32   %p25, %r44, %r4;\n"
    "  mov.f32   %f1418, 0f00000000;\n"
    "  mov.f32   %f1417, %f1418;\n"
    "  @%p25 bra   $L__BB10_41;\n"
    "  ld.global.f32   %f1417, [%rd21];\n"
    "$L__BB10_41:\n"
    "  or.b32    %r818, %r44, 8;\n"
    "  setp.ge.u32   %p26, %r818, %r4;\n"
    "  @%p26 bra   $L__BB10_43;\n"
    "  ld.global.f32   %f1418, [%rd21+32];\n"
    "$L__BB10_43:\n"
    "  or.b32    %r819, %r44, 16;\n"
    "  setp.ge.u32   %p27, %r819, %r4;\n"
    "  fma.rn.f32 %f615, %f1417, %f34, %f1456;\n"
    "  fma.rn.f32 %f1456, %f389, %f33, %f615;\n"
    "  fma.rn.f32 %f623, %f1417, %f36, %f1455;\n"
    "  fma.rn.f32 %f1455, %f390, %f35, %f623;\n"
    "  fma.rn.f32 %f631, %f1418, %f34, %f1454;\n"
    "  fma.rn.f32 %f1454, %f391, %f33, %f631;\n"
    "  fma.rn.f32 %f639, %f1418, %f36, %f1453;\n"
    "  fma.rn.f32 %f1453, %f392, %f35, %f639;\n"
    "  mov.f32   %f1420, 0f00000000;\n"
    "  mov.f32   %f1419, %f1420;\n"
    "  @%p27 bra   $L__BB10_45;\n"
    "  ld.global.f32   %f1419, [%rd21+64];\n"
    "$L__BB10_45:\n"
    "  or.b32    %r820, %r44, 24;\n"
    "  setp.ge.u32   %p28, %r820, %r4;\n"
    "  @%p28 bra   $L__BB10_47;\n"
    "  ld.global.f32   %f1420, [%rd21+96];\n"
    "$L__BB10_47:\n"
    "  fma.rn.f32 %f649, %f1419, %f34, %f1452;\n"
    "  fma.rn.f32 %f1452, %f405, %f33, %f649;\n"
    "  fma.rn.f32 %f657, %f1419, %f36, %f1451;\n"
    "  fma.rn.f32 %f1451, %f406, %f35, %f657;\n"
    "  fma.rn.f32 %f665, %f1420, %f34, %f1450;\n"
    "  fma.rn.f32 %f1450, %f407, %f33, %f665;\n"
    "  fma.rn.f32 %f673, %f1420, %f36, %f1449;\n"
    "  fma.rn.f32 %f1449, %f408, %f35, %f673;\n"
    "$L__BB10_57:\n"
    "  setp.lt.u32   %p151, %r13, %r14;\n"
    "  shr.u32   %r1479, %r52, 12;\n"
    "  shr.u32   %r1478, %r52, 8;\n"
    "  shr.u32   %r1477, %r48, 12;\n"
    "  shr.u32   %r1476, %r48, 8;\n"
    "  shr.u32   %r1475, %r52, 4;\n"
    "  shr.u32   %r1474, %r48, 4;\n"
    "  shr.u32   %r1473, %r53, 12;\n"
    "  shr.u32   %r1472, %r53, 8;\n"
    "  shr.u32   %r1471, %r49, 12;\n"
    "  shr.u32   %r1470, %r49, 8;\n"
    "  shr.u32   %r1469, %r53, 4;\n"
    "  shr.u32   %r1468, %r49, 4;\n"
    "  shr.u32   %r1467, %r54, 12;\n"
    "  shr.u32   %r1466, %r54, 8;\n"
    "  shr.u32   %r1465, %r50, 12;\n"
    "  shr.u32   %r1464, %r50, 8;\n"
    "  shr.u32   %r1463, %r54, 4;\n"
    "  shr.u32   %r1462, %r50, 4;\n"
    "  shr.u32   %r1461, %r55, 12;\n"
    "  shr.u32   %r1460, %r55, 8;\n"
    "  shr.u32   %r1459, %r51, 12;\n"
    "  shr.u32   %r1458, %r51, 8;\n"
    "  shr.u32   %r1457, %r55, 4;\n"
    "  shr.u32   %r1456, %r51, 4;\n"
    "  lop3.b32 %r824, %r51, 0x000f000f, 0x43004300, 0xea;\n"
    "  lop3.b32 %r826, %r1456, 0x000f000f, 0x43004300, 0xea;\n"
    "  mov.u32   %r1252, 1065369472;\n"
    "  mov.u32   %r1253, -1022835960;\n"
    "  fma.rn.bf16x2 %r828, %r824, %r1252, %r1253;\n"
    "  fma.rn.bf16x2 %r832, %r826, %r1252, %r1253;\n"
    "  lop3.b32 %r836, %r55, 0x000f000f, 0x43004300, 0xea;\n"
    "  lop3.b32 %r838, %r1457, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r840, %r836, %r1252, %r1253;\n"
    "  fma.rn.bf16x2 %r844, %r838, %r1252, %r1253;\n"
    "  add.s32   %r852, %r344, 8704;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r848, %r849, %r850, %r851}, [%r852];\n"
    "  mov.f32   %f1445, 0f00000000;\n"
    "  mov.f32   %f845, %f1445;\n"
    "  mov.f32   %f846, %f1445;\n"
    "  mov.f32   %f847, %f1445;\n"
    "  mov.f32   %f848, %f1445;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f845, %f846, %f847, %f848}, {%r848, %r849, %r850, %r851}, {%r828, %r832}, {%f845, %f846, %f847, %f848};\n"
    "  mov.f32   %f853, %f1445;\n"
    "  mov.f32   %f854, %f1445;\n"
    "  mov.f32   %f855, %f1445;\n"
    "  mov.f32   %f856, %f1445;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f853, %f854, %f855, %f856}, {%r848, %r849, %r850, %r851}, {%r840, %r844}, {%f853, %f854, %f855, %f856};\n"
    "  add.s32   %r869, %r344, 13056;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r865, %r866, %r867, %r868}, [%r869];\n"
    "  mov.f32   %f861, %f1445;\n"
    "  mov.f32   %f862, %f1445;\n"
    "  mov.f32   %f863, %f1445;\n"
    "  mov.f32   %f864, %f1445;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f861, %f862, %f863, %f864}, {%r865, %r866, %r867, %r868}, {%r828, %r832}, {%f861, %f862, %f863, %f864};\n"
    "  mov.f32   %f869, %f1445;\n"
    "  mov.f32   %f870, %f1445;\n"
    "  mov.f32   %f871, %f1445;\n"
    "  mov.f32   %f872, %f1445;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f869, %f870, %f871, %f872}, {%r865, %r866, %r867, %r868}, {%r840, %r844}, {%f869, %f870, %f871, %f872};\n"
    "  lop3.b32 %r882, %r1458, 0x000f000f, 0x43004300, 0xea;\n"
    "  lop3.b32 %r884, %r1459, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r886, %r882, %r1252, %r1253;\n"
    "  fma.rn.bf16x2 %r890, %r884, %r1252, %r1253;\n"
    "  lop3.b32 %r894, %r1460, 0x000f000f, 0x43004300, 0xea;\n"
    "  lop3.b32 %r896, %r1461, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r898, %r894, %r1252, %r1253;\n"
    "  fma.rn.bf16x2 %r902, %r896, %r1252, %r1253;\n"
    "  add.s32   %r910, %r344, 8736;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r906, %r907, %r908, %r909}, [%r910];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f845, %f846, %f847, %f848}, {%r906, %r907, %r908, %r909}, {%r886, %r890}, {%f845, %f846, %f847, %f848};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f853, %f854, %f855, %f856}, {%r906, %r907, %r908, %r909}, {%r898, %r902}, {%f853, %f854, %f855, %f856};\n"
    "  add.s32   %r927, %r344, 13088;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r923, %r924, %r925, %r926}, [%r927];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f861, %f862, %f863, %f864}, {%r923, %r924, %r925, %r926}, {%r886, %r890}, {%f861, %f862, %f863, %f864};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f869, %f870, %f871, %f872}, {%r923, %r924, %r925, %r926}, {%r898, %r902}, {%f869, %f870, %f871, %f872};\n"
    "  lop3.b32 %r940, %r50, 0x000f000f, 0x43004300, 0xea;\n"
    "  lop3.b32 %r942, %r1462, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r944, %r940, %r1252, %r1253;\n"
    "  fma.rn.bf16x2 %r948, %r942, %r1252, %r1253;\n"
    "  lop3.b32 %r952, %r54, 0x000f000f, 0x43004300, 0xea;\n"
    "  lop3.b32 %r954, %r1463, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r956, %r952, %r1252, %r1253;\n"
    "  fma.rn.bf16x2 %r960, %r954, %r1252, %r1253;\n"
    "  add.s32   %r968, %r344, 8768;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r964, %r965, %r966, %r967}, [%r968];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f845, %f846, %f847, %f848}, {%r964, %r965, %r966, %r967}, {%r944, %r948}, {%f845, %f846, %f847, %f848};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f853, %f854, %f855, %f856}, {%r964, %r965, %r966, %r967}, {%r956, %r960}, {%f853, %f854, %f855, %f856};\n"
    "  add.s32   %r985, %r344, 13120;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r981, %r982, %r983, %r984}, [%r985];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f861, %f862, %f863, %f864}, {%r981, %r982, %r983, %r984}, {%r944, %r948}, {%f861, %f862, %f863, %f864};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f869, %f870, %f871, %f872}, {%r981, %r982, %r983, %r984}, {%r956, %r960}, {%f869, %f870, %f871, %f872};\n"
    "  lop3.b32 %r998, %r1464, 0x000f000f, 0x43004300, 0xea;\n"
    "  lop3.b32 %r1000, %r1465, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r1002, %r998, %r1252, %r1253;\n"
    "  fma.rn.bf16x2 %r1006, %r1000, %r1252, %r1253;\n"
    "  lop3.b32 %r1010, %r1466, 0x000f000f, 0x43004300, 0xea;\n"
    "  lop3.b32 %r1012, %r1467, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r1014, %r1010, %r1252, %r1253;\n"
    "  fma.rn.bf16x2 %r1018, %r1012, %r1252, %r1253;\n"
    "  add.s32   %r1026, %r344, 8800;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r1022, %r1023, %r1024, %r1025}, [%r1026];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f845, %f846, %f847, %f848}, {%r1022, %r1023, %r1024, %r1025}, {%r1002, %r1006}, {%f845, %f846, %f847, %f848};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f853, %f854, %f855, %f856}, {%r1022, %r1023, %r1024, %r1025}, {%r1014, %r1018}, {%f853, %f854, %f855, %f856};\n"
    "  add.s32   %r1043, %r344, 13152;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r1039, %r1040, %r1041, %r1042}, [%r1043];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f861, %f862, %f863, %f864}, {%r1039, %r1040, %r1041, %r1042}, {%r1002, %r1006}, {%f861, %f862, %f863, %f864};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f869, %f870, %f871, %f872}, {%r1039, %r1040, %r1041, %r1042}, {%r1014, %r1018}, {%f869, %f870, %f871, %f872};\n"
    "  lop3.b32 %r1056, %r49, 0x000f000f, 0x43004300, 0xea;\n"
    "  lop3.b32 %r1058, %r1468, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r1060, %r1056, %r1252, %r1253;\n"
    "  fma.rn.bf16x2 %r1064, %r1058, %r1252, %r1253;\n"
    "  lop3.b32 %r1068, %r53, 0x000f000f, 0x43004300, 0xea;\n"
    "  lop3.b32 %r1070, %r1469, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r1072, %r1068, %r1252, %r1253;\n"
    "  fma.rn.bf16x2 %r1076, %r1070, %r1252, %r1253;\n"
    "  add.s32   %r1084, %r344, 8832;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r1080, %r1081, %r1082, %r1083}, [%r1084];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f845, %f846, %f847, %f848}, {%r1080, %r1081, %r1082, %r1083}, {%r1060, %r1064}, {%f845, %f846, %f847, %f848};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f853, %f854, %f855, %f856}, {%r1080, %r1081, %r1082, %r1083}, {%r1072, %r1076}, {%f853, %f854, %f855, %f856};\n"
    "  add.s32   %r1101, %r344, 13184;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r1097, %r1098, %r1099, %r1100}, [%r1101];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f861, %f862, %f863, %f864}, {%r1097, %r1098, %r1099, %r1100}, {%r1060, %r1064}, {%f861, %f862, %f863, %f864};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f869, %f870, %f871, %f872}, {%r1097, %r1098, %r1099, %r1100}, {%r1072, %r1076}, {%f869, %f870, %f871, %f872};\n"
    "  lop3.b32 %r1114, %r1470, 0x000f000f, 0x43004300, 0xea;\n"
    "  lop3.b32 %r1116, %r1471, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r1118, %r1114, %r1252, %r1253;\n"
    "  fma.rn.bf16x2 %r1122, %r1116, %r1252, %r1253;\n"
    "  lop3.b32 %r1126, %r1472, 0x000f000f, 0x43004300, 0xea;\n"
    "  lop3.b32 %r1128, %r1473, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r1130, %r1126, %r1252, %r1253;\n"
    "  fma.rn.bf16x2 %r1134, %r1128, %r1252, %r1253;\n"
    "  add.s32   %r1142, %r344, 8864;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r1138, %r1139, %r1140, %r1141}, [%r1142];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f845, %f846, %f847, %f848}, {%r1138, %r1139, %r1140, %r1141}, {%r1118, %r1122}, {%f845, %f846, %f847, %f848};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f853, %f854, %f855, %f856}, {%r1138, %r1139, %r1140, %r1141}, {%r1130, %r1134}, {%f853, %f854, %f855, %f856};\n"
    "  add.s32   %r1159, %r344, 13216;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r1155, %r1156, %r1157, %r1158}, [%r1159];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f861, %f862, %f863, %f864}, {%r1155, %r1156, %r1157, %r1158}, {%r1118, %r1122}, {%f861, %f862, %f863, %f864};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f869, %f870, %f871, %f872}, {%r1155, %r1156, %r1157, %r1158}, {%r1130, %r1134}, {%f869, %f870, %f871, %f872};\n"
    "  lop3.b32 %r1172, %r48, 0x000f000f, 0x43004300, 0xea;\n"
    "  lop3.b32 %r1174, %r1474, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r1176, %r1172, %r1252, %r1253;\n"
    "  fma.rn.bf16x2 %r1180, %r1174, %r1252, %r1253;\n"
    "  lop3.b32 %r1184, %r52, 0x000f000f, 0x43004300, 0xea;\n"
    "  lop3.b32 %r1186, %r1475, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r1188, %r1184, %r1252, %r1253;\n"
    "  fma.rn.bf16x2 %r1192, %r1186, %r1252, %r1253;\n"
    "  add.s32   %r1200, %r344, 8896;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r1196, %r1197, %r1198, %r1199}, [%r1200];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f845, %f846, %f847, %f848}, {%r1196, %r1197, %r1198, %r1199}, {%r1176, %r1180}, {%f845, %f846, %f847, %f848};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f853, %f854, %f855, %f856}, {%r1196, %r1197, %r1198, %r1199}, {%r1188, %r1192}, {%f853, %f854, %f855, %f856};\n"
    "  add.s32   %r1217, %r344, 13248;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r1213, %r1214, %r1215, %r1216}, [%r1217];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f861, %f862, %f863, %f864}, {%r1213, %r1214, %r1215, %r1216}, {%r1176, %r1180}, {%f861, %f862, %f863, %f864};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f869, %f870, %f871, %f872}, {%r1213, %r1214, %r1215, %r1216}, {%r1188, %r1192}, {%f869, %f870, %f871, %f872};\n"
    "  lop3.b32 %r1230, %r1476, 0x000f000f, 0x43004300, 0xea;\n"
    "  lop3.b32 %r1232, %r1477, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r1234, %r1230, %r1252, %r1253;\n"
    "  fma.rn.bf16x2 %r1238, %r1232, %r1252, %r1253;\n"
    "  lop3.b32 %r1242, %r1478, 0x000f000f, 0x43004300, 0xea;\n"
    "  lop3.b32 %r1244, %r1479, 0x000f000f, 0x43004300, 0xea;\n"
    "  fma.rn.bf16x2 %r1246, %r1242, %r1252, %r1253;\n"
    "  fma.rn.bf16x2 %r1250, %r1244, %r1252, %r1253;\n"
    "  add.s32   %r1258, %r344, 8928;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r1254, %r1255, %r1256, %r1257}, [%r1258];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f845, %f846, %f847, %f848}, {%r1254, %r1255, %r1256, %r1257}, {%r1234, %r1238}, {%f845, %f846, %f847, %f848};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f853, %f854, %f855, %f856}, {%r1254, %r1255, %r1256, %r1257}, {%r1246, %r1250}, {%f853, %f854, %f855, %f856};\n"
    "  add.s32   %r1275, %r344, 13280;\n"
    "  ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%r1271, %r1272, %r1273, %r1274}, [%r1275];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f861, %f862, %f863, %f864}, {%r1271, %r1272, %r1273, %r1274}, {%r1234, %r1238}, {%f861, %f862, %f863, %f864};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f869, %f870, %f871, %f872}, {%r1271, %r1272, %r1273, %r1274}, {%r1246, %r1250}, {%f869, %f870, %f871, %f872};\n"
    "  @%p151 bra   $L__BB10_67;\n"
    "  bra.uni   $L__BB10_58;\n"
    "$L__BB10_67:\n"
    "  or.b32    %r1293, %r44, 32;\n"
    "  setp.ge.u32   %p38, %r1293, %r4;\n"
    "  @%p38 bra   $L__BB10_69;\n"
    "  ld.global.f32   %f1445, [%rd21+128];\n"
    "$L__BB10_69:\n"
    "  or.b32    %r1294, %r44, 40;\n"
    "  setp.ge.u32   %p39, %r1294, %r4;\n"
    "  mov.f32   %f1447, 0f00000000;\n"
    "  mov.f32   %f1446, %f1447;\n"
    "  @%p39 bra   $L__BB10_71;\n"
    "  ld.global.f32   %f1446, [%rd21+160];\n"
    "$L__BB10_71:\n"
    "  or.b32    %r1295, %r44, 48;\n"
    "  setp.ge.u32   %p40, %r1295, %r4;\n"
    "  fma.rn.f32 %f1139, %f1445, %f34, %f1473;\n"
    "  fma.rn.f32 %f1473, %f845, %f33, %f1139;\n"
    "  fma.rn.f32 %f1147, %f1445, %f36, %f1474;\n"
    "  fma.rn.f32 %f1474, %f846, %f35, %f1147;\n"
    "  fma.rn.f32 %f1155, %f1446, %f34, %f1475;\n"
    "  fma.rn.f32 %f1475, %f847, %f33, %f1155;\n"
    "  fma.rn.f32 %f1163, %f1446, %f36, %f1476;\n"
    "  fma.rn.f32 %f1476, %f848, %f35, %f1163;\n"
    "  fma.rn.f32 %f1171, %f1445, %f1415, %f1464;\n"
    "  fma.rn.f32 %f1464, %f853, %f1413, %f1171;\n"
    "  fma.rn.f32 %f1179, %f1445, %f1416, %f1463;\n"
    "  fma.rn.f32 %f1463, %f854, %f1414, %f1179;\n"
    "  fma.rn.f32 %f1187, %f1446, %f1415, %f1462;\n"
    "  fma.rn.f32 %f1462, %f855, %f1413, %f1187;\n"
    "  fma.rn.f32 %f1195, %f1446, %f1416, %f1461;\n"
    "  fma.rn.f32 %f1461, %f856, %f1414, %f1195;\n"
    "  @%p40 bra   $L__BB10_73;\n"
    "  ld.global.f32   %f1447, [%rd21+192];\n"
    "$L__BB10_73:\n"
    "  or.b32    %r1296, %r44, 56;\n"
    "  setp.ge.u32   %p41, %r1296, %r4;\n"
    "  mov.f32   %f1448, 0f00000000;\n"
    "  @%p41 bra   $L__BB10_75;\n"
    "  ld.global.f32   %f1448, [%rd21+224];\n"
    "$L__BB10_75:\n"
    "  fma.rn.f32 %f1205, %f1447, %f34, %f1477;\n"
    "  fma.rn.f32 %f1477, %f861, %f33, %f1205;\n"
    "  fma.rn.f32 %f1213, %f1447, %f36, %f1478;\n"
    "  fma.rn.f32 %f1478, %f862, %f35, %f1213;\n"
    "  fma.rn.f32 %f1221, %f1448, %f34, %f1479;\n"
    "  fma.rn.f32 %f1479, %f863, %f33, %f1221;\n"
    "  fma.rn.f32 %f1229, %f1448, %f36, %f1480;\n"
    "  fma.rn.f32 %f1480, %f864, %f35, %f1229;\n"
    "  fma.rn.f32 %f1237, %f1447, %f1415, %f1460;\n"
    "  fma.rn.f32 %f1460, %f869, %f1413, %f1237;\n"
    "  fma.rn.f32 %f1245, %f1447, %f1416, %f1459;\n"
    "  fma.rn.f32 %f1459, %f870, %f1414, %f1245;\n"
    "  fma.rn.f32 %f1253, %f1448, %f1415, %f1458;\n"
    "  fma.rn.f32 %f1458, %f871, %f1413, %f1253;\n"
    "  fma.rn.f32 %f1261, %f1448, %f1416, %f1457;\n"
    "  fma.rn.f32 %f1457, %f872, %f1414, %f1261;\n"
    "  bra.uni   $L__BB10_76;\n"
    "$L__BB10_58:\n"
    "  or.b32    %r1289, %r44, 32;\n"
    "  setp.ge.u32   %p34, %r1289, %r4;\n"
    "  mov.f32   %f1442, 0f00000000;\n"
    "  mov.f32   %f1441, %f1442;\n"
    "  @%p34 bra   $L__BB10_60;\n"
    "  ld.global.f32   %f1441, [%rd21+128];\n"
    "$L__BB10_60:\n"
    "  or.b32    %r1290, %r44, 40;\n"
    "  setp.ge.u32   %p35, %r1290, %r4;\n"
    "  @%p35 bra   $L__BB10_62;\n"
    "  ld.global.f32   %f1442, [%rd21+160];\n"
    "$L__BB10_62:\n"
    "  or.b32    %r1291, %r44, 48;\n"
    "  setp.ge.u32   %p36, %r1291, %r4;\n"
    "  fma.rn.f32 %f1071, %f1441, %f34, %f1473;\n"
    "  fma.rn.f32 %f1473, %f845, %f33, %f1071;\n"
    "  fma.rn.f32 %f1079, %f1441, %f36, %f1474;\n"
    "  fma.rn.f32 %f1474, %f846, %f35, %f1079;\n"
    "  fma.rn.f32 %f1087, %f1442, %f34, %f1475;\n"
    "  fma.rn.f32 %f1475, %f847, %f33, %f1087;\n"
    "  fma.rn.f32 %f1095, %f1442, %f36, %f1476;\n"
    "  fma.rn.f32 %f1476, %f848, %f35, %f1095;\n"
    "  mov.f32   %f1444, 0f00000000;\n"
    "  mov.f32   %f1443, %f1444;\n"
    "  @%p36 bra   $L__BB10_64;\n"
    "  ld.global.f32   %f1443, [%rd21+192];\n"
    "$L__BB10_64:\n"
    "  or.b32    %r1292, %r44, 56;\n"
    "  setp.ge.u32   %p37, %r1292, %r4;\n"
    "  @%p37 bra   $L__BB10_66;\n"
    "  ld.global.f32   %f1444, [%rd21+224];\n"
    "$L__BB10_66:\n"
    "  fma.rn.f32 %f1105, %f1443, %f34, %f1477;\n"
    "  fma.rn.f32 %f1477, %f861, %f33, %f1105;\n"
    "  fma.rn.f32 %f1113, %f1443, %f36, %f1478;\n"
    "  fma.rn.f32 %f1478, %f862, %f35, %f1113;\n"
    "  fma.rn.f32 %f1121, %f1444, %f34, %f1479;\n"
    "  fma.rn.f32 %f1479, %f863, %f33, %f1121;\n"
    "  fma.rn.f32 %f1129, %f1444, %f36, %f1480;\n"
    "  fma.rn.f32 %f1480, %f864, %f35, %f1129;\n"
    "$L__BB10_76:\n"
    "  bar.sync 0;\n"
    "  @%p13 bra   $L__BB10_20;\n"
    "$L__BB10_77:\n"
    "  setp.ge.u32   %p43, %r12, %r14;\n"
    "  @%p43 bra   $L__BB10_163;\n"
    "  setp.eq.s32   %p44, %r148, 1;\n"
    "  cvt.u64.u32   %rd22, %r145;\n"
    "  cvt.u64.u32   %rd23, %r45;\n"
    "  cvt.u64.u32   %rd209, %r144;\n"
    "  mul.lo.s64   %rd24, %rd2, %rd209;\n"
    "  @%p44 bra   $L__BB10_95;\n"
    "  bra.uni   $L__BB10_79;\n"
    "$L__BB10_95:\n"
    "  setp.eq.s64   %p53, %rd70, 0;\n"
    "  add.s32   %r1306, %r44, %r3;\n"
    "  cvt.u64.u32   %rd266, %r1306;\n"
    "  mul.lo.s64   %rd267, %rd266, %rd22;\n"
    "  add.s64   %rd268, %rd267, %rd23;\n"
    "  cvta.to.global.u64   %rd269, %rd71;\n"
    "  shl.b64   %rd270, %rd268, 2;\n"
    "  add.s64   %rd25, %rd269, %rd270;\n"
    "  shl.b64   %rd271, %rd268, 1;\n"
    "  add.s64   %rd26, %rd269, %rd271;\n"
    "  or.b32    %r105, %r44, 8;\n"
    "  add.s32   %r1307, %r105, %r3;\n"
    "  cvt.u64.u32   %rd272, %r1307;\n"
    "  mul.lo.s64   %rd273, %rd272, %rd22;\n"
    "  add.s64   %rd274, %rd273, %rd23;\n"
    "  shl.b64   %rd275, %rd274, 2;\n"
    "  add.s64   %rd27, %rd269, %rd275;\n"
    "  shl.b64   %rd276, %rd274, 1;\n"
    "  add.s64   %rd28, %rd269, %rd276;\n"
    "  @%p53 bra   $L__BB10_104;\n"
    "  setp.ge.u32   %p54, %r44, %r4;\n"
    "  @%p54 bra   $L__BB10_100;\n"
    "  setp.eq.s32   %p55, %r147, 0;\n"
    "  cvta.to.global.u64   %rd280, %rd70;\n"
    "  add.s64   %rd282, %rd280, %rd271;\n"
    "  ld.global.u32   %r1311, [%rd282];\n"
    "  shl.b32   %r1308, %r1311, 16;\n"
    "  mov.b32 %f1269, %r1308;\n"
    "  add.f32   %f237, %f1456, %f1269;\n"
    "  and.b32    %r1309, %r1311, -65536;\n"
    "  mov.b32 %f1270, %r1309;\n"
    "  add.f32   %f238, %f1455, %f1270;\n"
    "  @%p55 bra   $L__BB10_99;\n"
    "  st.global.f32   [%rd25], %f237;\n"
    "  st.global.f32   [%rd25+4], %f238;\n"
    "  bra.uni   $L__BB10_100;\n"
    "$L__BB10_79:\n"
    "  setp.ge.u32   %p45, %r44, %r4;\n"
    "  @%p45 bra   $L__BB10_81;\n"
    "  add.s32   %r1298, %r44, %r3;\n"
    "  cvt.u64.u32   %rd210, %r1298;\n"
    "  add.s64   %rd211, %rd24, %rd210;\n"
    "  mul.lo.s64   %rd212, %rd211, %rd22;\n"
    "  add.s64   %rd213, %rd212, %rd23;\n"
    "  cvta.to.global.u64   %rd214, %rd72;\n"
    "  shl.b64   %rd215, %rd213, 2;\n"
    "  add.s64   %rd216, %rd214, %rd215;\n"
    "  st.global.f32   [%rd216], %f1456;\n"
    "  st.global.f32   [%rd216+4], %f1455;\n"
    "$L__BB10_81:\n"
    "  or.b32    %r98, %r44, 8;\n"
    "  setp.ge.u32   %p46, %r98, %r4;\n"
    "  @%p46 bra   $L__BB10_83;\n"
    "  add.s32   %r1299, %r98, %r3;\n"
    "  cvt.u64.u32   %rd217, %r1299;\n"
    "  add.s64   %rd218, %rd24, %rd217;\n"
    "  mul.lo.s64   %rd219, %rd218, %rd22;\n"
    "  add.s64   %rd220, %rd219, %rd23;\n"
    "  cvta.to.global.u64   %rd221, %rd72;\n"
    "  shl.b64   %rd222, %rd220, 2;\n"
    "  add.s64   %rd223, %rd221, %rd222;\n"
    "  st.global.f32   [%rd223], %f1454;\n"
    "  st.global.f32   [%rd223+4], %f1453;\n"
    "$L__BB10_83:\n"
    "  or.b32    %r99, %r44, 16;\n"
    "  setp.ge.u32   %p47, %r99, %r4;\n"
    "  @%p47 bra   $L__BB10_85;\n"
    "  add.s32   %r1300, %r99, %r3;\n"
    "  cvt.u64.u32   %rd224, %r1300;\n"
    "  add.s64   %rd225, %rd24, %rd224;\n"
    "  mul.lo.s64   %rd226, %rd225, %rd22;\n"
    "  add.s64   %rd227, %rd226, %rd23;\n"
    "  cvta.to.global.u64   %rd228, %rd72;\n"
    "  shl.b64   %rd229, %rd227, 2;\n"
    "  add.s64   %rd230, %rd228, %rd229;\n"
    "  st.global.f32   [%rd230], %f1452;\n"
    "  st.global.f32   [%rd230+4], %f1451;\n"
    "$L__BB10_85:\n"
    "  or.b32    %r100, %r44, 24;\n"
    "  setp.ge.u32   %p48, %r100, %r4;\n"
    "  @%p48 bra   $L__BB10_87;\n"
    "  add.s32   %r1301, %r100, %r3;\n"
    "  cvt.u64.u32   %rd231, %r1301;\n"
    "  add.s64   %rd232, %rd24, %rd231;\n"
    "  mul.lo.s64   %rd233, %rd232, %rd22;\n"
    "  add.s64   %rd234, %rd233, %rd23;\n"
    "  cvta.to.global.u64   %rd235, %rd72;\n"
    "  shl.b64   %rd236, %rd234, 2;\n"
    "  add.s64   %rd237, %rd235, %rd236;\n"
    "  st.global.f32   [%rd237], %f1450;\n"
    "  st.global.f32   [%rd237+4], %f1449;\n"
    "$L__BB10_87:\n"
    "  or.b32    %r101, %r44, 32;\n"
    "  setp.ge.u32   %p49, %r101, %r4;\n"
    "  @%p49 bra   $L__BB10_89;\n"
    "  add.s32   %r1302, %r101, %r3;\n"
    "  cvt.u64.u32   %rd238, %r1302;\n"
    "  add.s64   %rd239, %rd24, %rd238;\n"
    "  mul.lo.s64   %rd240, %rd239, %rd22;\n"
    "  add.s64   %rd241, %rd240, %rd23;\n"
    "  cvta.to.global.u64   %rd242, %rd72;\n"
    "  shl.b64   %rd243, %rd241, 2;\n"
    "  add.s64   %rd244, %rd242, %rd243;\n"
    "  st.global.f32   [%rd244], %f1473;\n"
    "  st.global.f32   [%rd244+4], %f1474;\n"
    "$L__BB10_89:\n"
    "  or.b32    %r102, %r44, 40;\n"
    "  setp.ge.u32   %p50, %r102, %r4;\n"
    "  @%p50 bra   $L__BB10_91;\n"
    "  add.s32   %r1303, %r102, %r3;\n"
    "  cvt.u64.u32   %rd245, %r1303;\n"
    "  add.s64   %rd246, %rd24, %rd245;\n"
    "  mul.lo.s64   %rd247, %rd246, %rd22;\n"
    "  add.s64   %rd248, %rd247, %rd23;\n"
    "  cvta.to.global.u64   %rd249, %rd72;\n"
    "  shl.b64   %rd250, %rd248, 2;\n"
    "  add.s64   %rd251, %rd249, %rd250;\n"
    "  st.global.f32   [%rd251], %f1475;\n"
    "  st.global.f32   [%rd251+4], %f1476;\n"
    "$L__BB10_91:\n"
    "  or.b32    %r103, %r44, 48;\n"
    "  setp.ge.u32   %p51, %r103, %r4;\n"
    "  @%p51 bra   $L__BB10_93;\n"
    "  add.s32   %r1304, %r103, %r3;\n"
    "  cvt.u64.u32   %rd252, %r1304;\n"
    "  add.s64   %rd253, %rd24, %rd252;\n"
    "  mul.lo.s64   %rd254, %rd253, %rd22;\n"
    "  add.s64   %rd255, %rd254, %rd23;\n"
    "  cvta.to.global.u64   %rd256, %rd72;\n"
    "  shl.b64   %rd257, %rd255, 2;\n"
    "  add.s64   %rd258, %rd256, %rd257;\n"
    "  st.global.f32   [%rd258], %f1477;\n"
    "  st.global.f32   [%rd258+4], %f1478;\n"
    "$L__BB10_93:\n"
    "  or.b32    %r104, %r44, 56;\n"
    "  setp.ge.u32   %p52, %r104, %r4;\n"
    "  @%p52 bra   $L__BB10_163;\n"
    "  add.s32   %r1305, %r104, %r3;\n"
    "  cvt.u64.u32   %rd259, %r1305;\n"
    "  add.s64   %rd260, %rd24, %rd259;\n"
    "  mul.lo.s64   %rd261, %rd260, %rd22;\n"
    "  add.s64   %rd262, %rd261, %rd23;\n"
    "  cvta.to.global.u64   %rd263, %rd72;\n"
    "  shl.b64   %rd264, %rd262, 2;\n"
    "  add.s64   %rd265, %rd263, %rd264;\n"
    "  st.global.f32   [%rd265], %f1479;\n"
    "  st.global.f32   [%rd265+4], %f1480;\n"
    "  bra.uni   $L__BB10_163;\n"
    "$L__BB10_104:\n"
    "  setp.ge.u32   %p58, %r44, %r4;\n"
    "  @%p58 bra   $L__BB10_108;\n"
    "  setp.eq.s32   %p59, %r147, 0;\n"
    "  @%p59 bra   $L__BB10_107;\n"
    "  st.global.f32   [%rd25], %f1456;\n"
    "  st.global.f32   [%rd25+4], %f1455;\n"
    "  bra.uni   $L__BB10_108;\n"
    "$L__BB10_99:\n"
    "  cvt.rn.bf16x2.f32 %r1312, %f238, %f237;\n"
    "  st.global.u32   [%rd26], %r1312;\n"
    "$L__BB10_100:\n"
    "  setp.ge.u32   %p56, %r105, %r4;\n"
    "  @%p56 bra   $L__BB10_112;\n"
    "  setp.eq.s32   %p57, %r147, 0;\n"
    "  cvta.to.global.u64   %rd286, %rd70;\n"
    "  add.s64   %rd288, %rd286, %rd276;\n"
    "  ld.global.u32   %r1316, [%rd288];\n"
    "  shl.b32   %r1313, %r1316, 16;\n"
    "  mov.b32 %f1273, %r1313;\n"
    "  add.f32   %f239, %f1454, %f1273;\n"
    "  and.b32    %r1314, %r1316, -65536;\n"
    "  mov.b32 %f1274, %r1314;\n"
    "  add.f32   %f240, %f1453, %f1274;\n"
    "  @%p57 bra   $L__BB10_103;\n"
    "  st.global.f32   [%rd27], %f239;\n"
    "  st.global.f32   [%rd27+4], %f240;\n"
    "  bra.uni   $L__BB10_112;\n"
    "$L__BB10_103:\n"
    "  cvt.rn.bf16x2.f32 %r1317, %f240, %f239;\n"
    "  st.global.u32   [%rd28], %r1317;\n"
    "  bra.uni   $L__BB10_112;\n"
    "$L__BB10_107:\n"
    "  cvt.rn.bf16x2.f32 %r1318, %f1455, %f1456;\n"
    "  st.global.u32   [%rd26], %r1318;\n"
    "$L__BB10_108:\n"
    "  setp.ge.u32   %p60, %r105, %r4;\n"
    "  @%p60 bra   $L__BB10_112;\n"
    "  setp.eq.s32   %p61, %r147, 0;\n"
    "  @%p61 bra   $L__BB10_111;\n"
    "  st.global.f32   [%rd27], %f1454;\n"
    "  st.global.f32   [%rd27+4], %f1453;\n"
    "  bra.uni   $L__BB10_112;\n"
    "$L__BB10_111:\n"
    "  cvt.rn.bf16x2.f32 %r1319, %f1453, %f1454;\n"
    "  st.global.u32   [%rd28], %r1319;\n"
    "$L__BB10_112:\n"
    "  or.b32    %r107, %r44, 16;\n"
    "  add.s32   %r1320, %r107, %r3;\n"
    "  cvt.u64.u32   %rd289, %r1320;\n"
    "  mul.lo.s64   %rd290, %rd289, %rd22;\n"
    "  add.s64   %rd291, %rd290, %rd23;\n"
    "  shl.b64   %rd293, %rd291, 2;\n"
    "  add.s64   %rd29, %rd269, %rd293;\n"
    "  shl.b64   %rd294, %rd291, 1;\n"
    "  add.s64   %rd30, %rd269, %rd294;\n"
    "  add.s32   %r1321, %r1320, 8;\n"
    "  cvt.u64.u32   %rd295, %r1321;\n"
    "  mul.lo.s64   %rd296, %rd295, %rd22;\n"
    "  add.s64   %rd297, %rd296, %rd23;\n"
    "  shl.b64   %rd298, %rd297, 2;\n"
    "  add.s64   %rd31, %rd269, %rd298;\n"
    "  shl.b64   %rd299, %rd297, 1;\n"
    "  add.s64   %rd32, %rd269, %rd299;\n"
    "  @%p53 bra   $L__BB10_121;\n"
    "  setp.ge.u32   %p63, %r107, %r4;\n"
    "  @%p63 bra   $L__BB10_117;\n"
    "  setp.eq.s32   %p64, %r147, 0;\n"
    "  cvta.to.global.u64   %rd303, %rd70;\n"
    "  add.s64   %rd305, %rd303, %rd294;\n"
    "  ld.global.u32   %r1325, [%rd305];\n"
    "  shl.b32   %r1322, %r1325, 16;\n"
    "  mov.b32 %f1281, %r1322;\n"
    "  add.f32   %f241, %f1452, %f1281;\n"
    "  and.b32    %r1323, %r1325, -65536;\n"
    "  mov.b32 %f1282, %r1323;\n"
    "  add.f32   %f242, %f1451, %f1282;\n"
    "  @%p64 bra   $L__BB10_116;\n"
    "  st.global.f32   [%rd29], %f241;\n"
    "  st.global.f32   [%rd29+4], %f242;\n"
    "  bra.uni   $L__BB10_117;\n"
    "$L__BB10_121:\n"
    "  setp.ge.u32   %p67, %r107, %r4;\n"
    "  @%p67 bra   $L__BB10_125;\n"
    "  setp.eq.s32   %p68, %r147, 0;\n"
    "  @%p68 bra   $L__BB10_124;\n"
    "  st.global.f32   [%rd29], %f1452;\n"
    "  st.global.f32   [%rd29+4], %f1451;\n"
    "  bra.uni   $L__BB10_125;\n"
    "$L__BB10_116:\n"
    "  cvt.rn.bf16x2.f32 %r1326, %f242, %f241;\n"
    "  st.global.u32   [%rd30], %r1326;\n"
    "$L__BB10_117:\n"
    "  or.b32    %r108, %r44, 24;\n"
    "  setp.ge.u32   %p65, %r108, %r4;\n"
    "  @%p65 bra   $L__BB10_129;\n"
    "  setp.eq.s32   %p66, %r147, 0;\n"
    "  add.s32   %r1329, %r108, %r3;\n"
    "  cvt.u64.u32   %rd306, %r1329;\n"
    "  mul.lo.s64   %rd307, %rd306, %rd22;\n"
    "  add.s64   %rd308, %rd307, %rd23;\n"
    "  cvta.to.global.u64   %rd309, %rd70;\n"
    "  shl.b64   %rd310, %rd308, 1;\n"
    "  add.s64   %rd311, %rd309, %rd310;\n"
    "  ld.global.u32   %r1330, [%rd311];\n"
    "  shl.b32   %r1327, %r1330, 16;\n"
    "  mov.b32 %f1285, %r1327;\n"
    "  add.f32   %f243, %f1450, %f1285;\n"
    "  and.b32    %r1328, %r1330, -65536;\n"
    "  mov.b32 %f1286, %r1328;\n"
    "  add.f32   %f244, %f1449, %f1286;\n"
    "  @%p66 bra   $L__BB10_120;\n"
    "  st.global.f32   [%rd31], %f243;\n"
    "  st.global.f32   [%rd31+4], %f244;\n"
    "  bra.uni   $L__BB10_129;\n"
    "$L__BB10_120:\n"
    "  cvt.rn.bf16x2.f32 %r1331, %f244, %f243;\n"
    "  st.global.u32   [%rd32], %r1331;\n"
    "  bra.uni   $L__BB10_129;\n"
    "$L__BB10_124:\n"
    "  cvt.rn.bf16x2.f32 %r1332, %f1451, %f1452;\n"
    "  st.global.u32   [%rd30], %r1332;\n"
    "$L__BB10_125:\n"
    "  add.s32   %r1333, %r107, 8;\n"
    "  setp.ge.u32   %p69, %r1333, %r4;\n"
    "  @%p69 bra   $L__BB10_129;\n"
    "  setp.eq.s32   %p70, %r147, 0;\n"
    "  @%p70 bra   $L__BB10_128;\n"
    "  st.global.f32   [%rd31], %f1450;\n"
    "  st.global.f32   [%rd31+4], %f1449;\n"
    "  bra.uni   $L__BB10_129;\n"
    "$L__BB10_128:\n"
    "  cvt.rn.bf16x2.f32 %r1334, %f1449, %f1450;\n"
    "  st.global.u32   [%rd32], %r1334;\n"
    "$L__BB10_129:\n"
    "  or.b32    %r109, %r44, 32;\n"
    "  add.s32   %r1335, %r109, %r3;\n"
    "  cvt.u64.u32   %rd312, %r1335;\n"
    "  mul.lo.s64   %rd313, %rd312, %rd22;\n"
    "  add.s64   %rd314, %rd313, %rd23;\n"
    "  shl.b64   %rd316, %rd314, 2;\n"
    "  add.s64   %rd33, %rd269, %rd316;\n"
    "  shl.b64   %rd317, %rd314, 1;\n"
    "  add.s64   %rd34, %rd269, %rd317;\n"
    "  add.s32   %r1336, %r1335, 8;\n"
    "  cvt.u64.u32   %rd318, %r1336;\n"
    "  mul.lo.s64   %rd319, %rd318, %rd22;\n"
    "  add.s64   %rd320, %rd319, %rd23;\n"
    "  shl.b64   %rd321, %rd320, 2;\n"
    "  add.s64   %rd35, %rd269, %rd321;\n"
    "  shl.b64   %rd322, %rd320, 1;\n"
    "  add.s64   %rd36, %rd269, %rd322;\n"
    "  @%p53 bra   $L__BB10_138;\n"
    "  setp.ge.u32   %p72, %r109, %r4;\n"
    "  @%p72 bra   $L__BB10_134;\n"
    "  setp.eq.s32   %p73, %r147, 0;\n"
    "  cvta.to.global.u64   %rd326, %rd70;\n"
    "  add.s64   %rd328, %rd326, %rd317;\n"
    "  ld.global.u32   %r1340, [%rd328];\n"
    "  shl.b32   %r1337, %r1340, 16;\n"
    "  mov.b32 %f1293, %r1337;\n"
    "  add.f32   %f245, %f1473, %f1293;\n"
    "  and.b32    %r1338, %r1340, -65536;\n"
    "  mov.b32 %f1294, %r1338;\n"
    "  add.f32   %f246, %f1474, %f1294;\n"
    "  @%p73 bra   $L__BB10_133;\n"
    "  st.global.f32   [%rd33], %f245;\n"
    "  st.global.f32   [%rd33+4], %f246;\n"
    "  bra.uni   $L__BB10_134;\n"
    "$L__BB10_138:\n"
    "  setp.ge.u32   %p76, %r109, %r4;\n"
    "  @%p76 bra   $L__BB10_142;\n"
    "  setp.eq.s32   %p77, %r147, 0;\n"
    "  @%p77 bra   $L__BB10_141;\n"
    "  st.global.f32   [%rd33], %f1473;\n"
    "  st.global.f32   [%rd33+4], %f1474;\n"
    "  bra.uni   $L__BB10_142;\n"
    "$L__BB10_133:\n"
    "  cvt.rn.bf16x2.f32 %r1341, %f246, %f245;\n"
    "  st.global.u32   [%rd34], %r1341;\n"
    "$L__BB10_134:\n"
    "  or.b32    %r110, %r44, 40;\n"
    "  setp.ge.u32   %p74, %r110, %r4;\n"
    "  @%p74 bra   $L__BB10_146;\n"
    "  setp.eq.s32   %p75, %r147, 0;\n"
    "  add.s32   %r1344, %r110, %r3;\n"
    "  cvt.u64.u32   %rd329, %r1344;\n"
    "  mul.lo.s64   %rd330, %rd329, %rd22;\n"
    "  add.s64   %rd331, %rd330, %rd23;\n"
    "  cvta.to.global.u64   %rd332, %rd70;\n"
    "  shl.b64   %rd333, %rd331, 1;\n"
    "  add.s64   %rd334, %rd332, %rd333;\n"
    "  ld.global.u32   %r1345, [%rd334];\n"
    "  shl.b32   %r1342, %r1345, 16;\n"
    "  mov.b32 %f1297, %r1342;\n"
    "  add.f32   %f247, %f1475, %f1297;\n"
    "  and.b32    %r1343, %r1345, -65536;\n"
    "  mov.b32 %f1298, %r1343;\n"
    "  add.f32   %f248, %f1476, %f1298;\n"
    "  @%p75 bra   $L__BB10_137;\n"
    "  st.global.f32   [%rd35], %f247;\n"
    "  st.global.f32   [%rd35+4], %f248;\n"
    "  bra.uni   $L__BB10_146;\n"
    "$L__BB10_137:\n"
    "  cvt.rn.bf16x2.f32 %r1346, %f248, %f247;\n"
    "  st.global.u32   [%rd36], %r1346;\n"
    "  bra.uni   $L__BB10_146;\n"
    "$L__BB10_141:\n"
    "  cvt.rn.bf16x2.f32 %r1347, %f1474, %f1473;\n"
    "  st.global.u32   [%rd34], %r1347;\n"
    "$L__BB10_142:\n"
    "  add.s32   %r1348, %r109, 8;\n"
    "  setp.ge.u32   %p78, %r1348, %r4;\n"
    "  @%p78 bra   $L__BB10_146;\n"
    "  setp.eq.s32   %p79, %r147, 0;\n"
    "  @%p79 bra   $L__BB10_145;\n"
    "  st.global.f32   [%rd35], %f1475;\n"
    "  st.global.f32   [%rd35+4], %f1476;\n"
    "  bra.uni   $L__BB10_146;\n"
    "$L__BB10_145:\n"
    "  cvt.rn.bf16x2.f32 %r1349, %f1476, %f1475;\n"
    "  st.global.u32   [%rd36], %r1349;\n"
    "$L__BB10_146:\n"
    "  or.b32    %r111, %r44, 48;\n"
    "  add.s32   %r1350, %r111, %r3;\n"
    "  cvt.u64.u32   %rd335, %r1350;\n"
    "  mul.lo.s64   %rd336, %rd335, %rd22;\n"
    "  add.s64   %rd337, %rd336, %rd23;\n"
    "  shl.b64   %rd339, %rd337, 2;\n"
    "  add.s64   %rd37, %rd269, %rd339;\n"
    "  shl.b64   %rd340, %rd337, 1;\n"
    "  add.s64   %rd38, %rd269, %rd340;\n"
    "  add.s32   %r1351, %r1350, 8;\n"
    "  cvt.u64.u32   %rd341, %r1351;\n"
    "  mul.lo.s64   %rd342, %rd341, %rd22;\n"
    "  add.s64   %rd343, %rd342, %rd23;\n"
    "  shl.b64   %rd344, %rd343, 2;\n"
    "  add.s64   %rd39, %rd269, %rd344;\n"
    "  shl.b64   %rd345, %rd343, 1;\n"
    "  add.s64   %rd40, %rd269, %rd345;\n"
    "  @%p53 bra   $L__BB10_155;\n"
    "  setp.ge.u32   %p81, %r111, %r4;\n"
    "  @%p81 bra   $L__BB10_151;\n"
    "  setp.eq.s32   %p82, %r147, 0;\n"
    "  cvta.to.global.u64   %rd349, %rd70;\n"
    "  add.s64   %rd351, %rd349, %rd340;\n"
    "  ld.global.u32   %r1355, [%rd351];\n"
    "  shl.b32   %r1352, %r1355, 16;\n"
    "  mov.b32 %f1305, %r1352;\n"
    "  add.f32   %f249, %f1477, %f1305;\n"
    "  and.b32    %r1353, %r1355, -65536;\n"
    "  mov.b32 %f1306, %r1353;\n"
    "  add.f32   %f250, %f1478, %f1306;\n"
    "  @%p82 bra   $L__BB10_150;\n"
    "  st.global.f32   [%rd37], %f249;\n"
    "  st.global.f32   [%rd37+4], %f250;\n"
    "  bra.uni   $L__BB10_151;\n"
    "$L__BB10_155:\n"
    "  setp.ge.u32   %p85, %r111, %r4;\n"
    "  @%p85 bra   $L__BB10_159;\n"
    "  setp.eq.s32   %p86, %r147, 0;\n"
    "  @%p86 bra   $L__BB10_158;\n"
    "  st.global.f32   [%rd37], %f1477;\n"
    "  st.global.f32   [%rd37+4], %f1478;\n"
    "  bra.uni   $L__BB10_159;\n"
    "$L__BB10_150:\n"
    "  cvt.rn.bf16x2.f32 %r1356, %f250, %f249;\n"
    "  st.global.u32   [%rd38], %r1356;\n"
    "$L__BB10_151:\n"
    "  or.b32    %r112, %r44, 56;\n"
    "  setp.ge.u32   %p83, %r112, %r4;\n"
    "  @%p83 bra   $L__BB10_163;\n"
    "  setp.eq.s32   %p84, %r147, 0;\n"
    "  add.s32   %r1359, %r112, %r3;\n"
    "  cvt.u64.u32   %rd352, %r1359;\n"
    "  mul.lo.s64   %rd353, %rd352, %rd22;\n"
    "  add.s64   %rd354, %rd353, %rd23;\n"
    "  cvta.to.global.u64   %rd355, %rd70;\n"
    "  shl.b64   %rd356, %rd354, 1;\n"
    "  add.s64   %rd357, %rd355, %rd356;\n"
    "  ld.global.u32   %r1360, [%rd357];\n"
    "  shl.b32   %r1357, %r1360, 16;\n"
    "  mov.b32 %f1309, %r1357;\n"
    "  add.f32   %f251, %f1479, %f1309;\n"
    "  and.b32    %r1358, %r1360, -65536;\n"
    "  mov.b32 %f1310, %r1358;\n"
    "  add.f32   %f252, %f1480, %f1310;\n"
    "  @%p84 bra   $L__BB10_154;\n"
    "  st.global.f32   [%rd39], %f251;\n"
    "  st.global.f32   [%rd39+4], %f252;\n"
    "  bra.uni   $L__BB10_163;\n"
    "$L__BB10_154:\n"
    "  cvt.rn.bf16x2.f32 %r1361, %f252, %f251;\n"
    "  st.global.u32   [%rd40], %r1361;\n"
    "  bra.uni   $L__BB10_163;\n"
    "$L__BB10_158:\n"
    "  cvt.rn.bf16x2.f32 %r1362, %f1478, %f1477;\n"
    "  st.global.u32   [%rd38], %r1362;\n"
    "$L__BB10_159:\n"
    "  add.s32   %r1363, %r111, 8;\n"
    "  setp.ge.u32   %p87, %r1363, %r4;\n"
    "  @%p87 bra   $L__BB10_163;\n"
    "  setp.eq.s32   %p88, %r147, 0;\n"
    "  @%p88 bra   $L__BB10_162;\n"
    "  st.global.f32   [%rd39], %f1479;\n"
    "  st.global.f32   [%rd39+4], %f1480;\n"
    "  bra.uni   $L__BB10_163;\n"
    "$L__BB10_162:\n"
    "  cvt.rn.bf16x2.f32 %r1364, %f1480, %f1479;\n"
    "  st.global.u32   [%rd40], %r1364;\n"
    "$L__BB10_163:\n"
    "  setp.ge.u32   %p89, %r13, %r14;\n"
    "  @%p89 bra   $L__BB10_249;\n"
    "  setp.eq.s32   %p90, %r148, 1;\n"
    "  cvt.u64.u32   %rd41, %r145;\n"
    "  add.s32   %r1366, %r45, 8;\n"
    "  cvt.u64.u32   %rd42, %r1366;\n"
    "  cvt.u64.u32   %rd358, %r144;\n"
    "  mul.lo.s64   %rd43, %rd2, %rd358;\n"
    "  @%p90 bra   $L__BB10_181;\n"
    "  bra.uni   $L__BB10_165;\n"
    "$L__BB10_181:\n"
    "  setp.eq.s64   %p99, %rd70, 0;\n"
    "  add.s32   %r1375, %r44, %r3;\n"
    "  cvt.u64.u32   %rd415, %r1375;\n"
    "  mul.lo.s64   %rd416, %rd415, %rd41;\n"
    "  add.s64   %rd417, %rd416, %rd42;\n"
    "  cvta.to.global.u64   %rd418, %rd71;\n"
    "  shl.b64   %rd419, %rd417, 2;\n"
    "  add.s64   %rd44, %rd418, %rd419;\n"
    "  shl.b64   %rd420, %rd417, 1;\n"
    "  add.s64   %rd45, %rd418, %rd420;\n"
    "  or.b32    %r120, %r44, 8;\n"
    "  add.s32   %r1376, %r120, %r3;\n"
    "  cvt.u64.u32   %rd421, %r1376;\n"
    "  mul.lo.s64   %rd422, %rd421, %rd41;\n"
    "  add.s64   %rd423, %rd422, %rd42;\n"
    "  shl.b64   %rd424, %rd423, 2;\n"
    "  add.s64   %rd46, %rd418, %rd424;\n"
    "  shl.b64   %rd425, %rd423, 1;\n"
    "  add.s64   %rd47, %rd418, %rd425;\n"
    "  @%p99 bra   $L__BB10_190;\n"
    "  setp.ge.u32   %p100, %r44, %r4;\n"
    "  @%p100 bra   $L__BB10_186;\n"
    "  setp.eq.s32   %p101, %r147, 0;\n"
    "  cvta.to.global.u64   %rd429, %rd70;\n"
    "  add.s64   %rd431, %rd429, %rd420;\n"
    "  ld.global.u32   %r1380, [%rd431];\n"
    "  shl.b32   %r1377, %r1380, 16;\n"
    "  mov.b32 %f1317, %r1377;\n"
    "  add.f32   %f253, %f1472, %f1317;\n"
    "  and.b32    %r1378, %r1380, -65536;\n"
    "  mov.b32 %f1318, %r1378;\n"
    "  add.f32   %f254, %f1471, %f1318;\n"
    "  @%p101 bra   $L__BB10_185;\n"
    "  st.global.f32   [%rd44], %f253;\n"
    "  st.global.f32   [%rd44+4], %f254;\n"
    "  bra.uni   $L__BB10_186;\n"
    "$L__BB10_165:\n"
    "  setp.ge.u32   %p91, %r44, %r4;\n"
    "  @%p91 bra   $L__BB10_167;\n"
    "  add.s32   %r1367, %r44, %r3;\n"
    "  cvt.u64.u32   %rd359, %r1367;\n"
    "  add.s64   %rd360, %rd43, %rd359;\n"
    "  mul.lo.s64   %rd361, %rd360, %rd41;\n"
    "  add.s64   %rd362, %rd361, %rd42;\n"
    "  cvta.to.global.u64   %rd363, %rd72;\n"
    "  shl.b64   %rd364, %rd362, 2;\n"
    "  add.s64   %rd365, %rd363, %rd364;\n"
    "  st.global.f32   [%rd365], %f1472;\n"
    "  st.global.f32   [%rd365+4], %f1471;\n"
    "$L__BB10_167:\n"
    "  or.b32    %r113, %r44, 8;\n"
    "  setp.ge.u32   %p92, %r113, %r4;\n"
    "  @%p92 bra   $L__BB10_169;\n"
    "  add.s32   %r1368, %r113, %r3;\n"
    "  cvt.u64.u32   %rd366, %r1368;\n"
    "  add.s64   %rd367, %rd43, %rd366;\n"
    "  mul.lo.s64   %rd368, %rd367, %rd41;\n"
    "  add.s64   %rd369, %rd368, %rd42;\n"
    "  cvta.to.global.u64   %rd370, %rd72;\n"
    "  shl.b64   %rd371, %rd369, 2;\n"
    "  add.s64   %rd372, %rd370, %rd371;\n"
    "  st.global.f32   [%rd372], %f1470;\n"
    "  st.global.f32   [%rd372+4], %f1469;\n"
    "$L__BB10_169:\n"
    "  or.b32    %r114, %r44, 16;\n"
    "  setp.ge.u32   %p93, %r114, %r4;\n"
    "  @%p93 bra   $L__BB10_171;\n"
    "  add.s32   %r1369, %r114, %r3;\n"
    "  cvt.u64.u32   %rd373, %r1369;\n"
    "  add.s64   %rd374, %rd43, %rd373;\n"
    "  mul.lo.s64   %rd375, %rd374, %rd41;\n"
    "  add.s64   %rd376, %rd375, %rd42;\n"
    "  cvta.to.global.u64   %rd377, %rd72;\n"
    "  shl.b64   %rd378, %rd376, 2;\n"
    "  add.s64   %rd379, %rd377, %rd378;\n"
    "  st.global.f32   [%rd379], %f1468;\n"
    "  st.global.f32   [%rd379+4], %f1467;\n"
    "$L__BB10_171:\n"
    "  or.b32    %r115, %r44, 24;\n"
    "  setp.ge.u32   %p94, %r115, %r4;\n"
    "  @%p94 bra   $L__BB10_173;\n"
    "  add.s32   %r1370, %r115, %r3;\n"
    "  cvt.u64.u32   %rd380, %r1370;\n"
    "  add.s64   %rd381, %rd43, %rd380;\n"
    "  mul.lo.s64   %rd382, %rd381, %rd41;\n"
    "  add.s64   %rd383, %rd382, %rd42;\n"
    "  cvta.to.global.u64   %rd384, %rd72;\n"
    "  shl.b64   %rd385, %rd383, 2;\n"
    "  add.s64   %rd386, %rd384, %rd385;\n"
    "  st.global.f32   [%rd386], %f1466;\n"
    "  st.global.f32   [%rd386+4], %f1465;\n"
    "$L__BB10_173:\n"
    "  or.b32    %r116, %r44, 32;\n"
    "  setp.ge.u32   %p95, %r116, %r4;\n"
    "  @%p95 bra   $L__BB10_175;\n"
    "  add.s32   %r1371, %r116, %r3;\n"
    "  cvt.u64.u32   %rd387, %r1371;\n"
    "  add.s64   %rd388, %rd43, %rd387;\n"
    "  mul.lo.s64   %rd389, %rd388, %rd41;\n"
    "  add.s64   %rd390, %rd389, %rd42;\n"
    "  cvta.to.global.u64   %rd391, %rd72;\n"
    "  shl.b64   %rd392, %rd390, 2;\n"
    "  add.s64   %rd393, %rd391, %rd392;\n"
    "  st.global.f32   [%rd393], %f1464;\n"
    "  st.global.f32   [%rd393+4], %f1463;\n"
    "$L__BB10_175:\n"
    "  or.b32    %r117, %r44, 40;\n"
    "  setp.ge.u32   %p96, %r117, %r4;\n"
    "  @%p96 bra   $L__BB10_177;\n"
    "  add.s32   %r1372, %r117, %r3;\n"
    "  cvt.u64.u32   %rd394, %r1372;\n"
    "  add.s64   %rd395, %rd43, %rd394;\n"
    "  mul.lo.s64   %rd396, %rd395, %rd41;\n"
    "  add.s64   %rd397, %rd396, %rd42;\n"
    "  cvta.to.global.u64   %rd398, %rd72;\n"
    "  shl.b64   %rd399, %rd397, 2;\n"
    "  add.s64   %rd400, %rd398, %rd399;\n"
    "  st.global.f32   [%rd400], %f1462;\n"
    "  st.global.f32   [%rd400+4], %f1461;\n"
    "$L__BB10_177:\n"
    "  or.b32    %r118, %r44, 48;\n"
    "  setp.ge.u32   %p97, %r118, %r4;\n"
    "  @%p97 bra   $L__BB10_179;\n"
    "  add.s32   %r1373, %r118, %r3;\n"
    "  cvt.u64.u32   %rd401, %r1373;\n"
    "  add.s64   %rd402, %rd43, %rd401;\n"
    "  mul.lo.s64   %rd403, %rd402, %rd41;\n"
    "  add.s64   %rd404, %rd403, %rd42;\n"
    "  cvta.to.global.u64   %rd405, %rd72;\n"
    "  shl.b64   %rd406, %rd404, 2;\n"
    "  add.s64   %rd407, %rd405, %rd406;\n"
    "  st.global.f32   [%rd407], %f1460;\n"
    "  st.global.f32   [%rd407+4], %f1459;\n"
    "$L__BB10_179:\n"
    "  or.b32    %r119, %r44, 56;\n"
    "  setp.ge.u32   %p98, %r119, %r4;\n"
    "  @%p98 bra   $L__BB10_249;\n"
    "  add.s32   %r1374, %r119, %r3;\n"
    "  cvt.u64.u32   %rd408, %r1374;\n"
    "  add.s64   %rd409, %rd43, %rd408;\n"
    "  mul.lo.s64   %rd410, %rd409, %rd41;\n"
    "  add.s64   %rd411, %rd410, %rd42;\n"
    "  cvta.to.global.u64   %rd412, %rd72;\n"
    "  shl.b64   %rd413, %rd411, 2;\n"
    "  add.s64   %rd414, %rd412, %rd413;\n"
    "  st.global.f32   [%rd414], %f1458;\n"
    "  st.global.f32   [%rd414+4], %f1457;\n"
    "  bra.uni   $L__BB10_249;\n"
    "$L__BB10_190:\n"
    "  setp.ge.u32   %p104, %r44, %r4;\n"
    "  @%p104 bra   $L__BB10_194;\n"
    "  setp.eq.s32   %p105, %r147, 0;\n"
    "  @%p105 bra   $L__BB10_193;\n"
    "  st.global.f32   [%rd44], %f1472;\n"
    "  st.global.f32   [%rd44+4], %f1471;\n"
    "  bra.uni   $L__BB10_194;\n"
    "$L__BB10_185:\n"
    "  cvt.rn.bf16x2.f32 %r1381, %f254, %f253;\n"
    "  st.global.u32   [%rd45], %r1381;\n"
    "$L__BB10_186:\n"
    "  setp.ge.u32   %p102, %r120, %r4;\n"
    "  @%p102 bra   $L__BB10_198;\n"
    "  setp.eq.s32   %p103, %r147, 0;\n"
    "  cvta.to.global.u64   %rd435, %rd70;\n"
    "  add.s64   %rd437, %rd435, %rd425;\n"
    "  ld.global.u32   %r1385, [%rd437];\n"
    "  shl.b32   %r1382, %r1385, 16;\n"
    "  mov.b32 %f1321, %r1382;\n"
    "  add.f32   %f255, %f1470, %f1321;\n"
    "  and.b32    %r1383, %r1385, -65536;\n"
    "  mov.b32 %f1322, %r1383;\n"
    "  add.f32   %f256, %f1469, %f1322;\n"
    "  @%p103 bra   $L__BB10_189;\n"
    "  st.global.f32   [%rd46], %f255;\n"
    "  st.global.f32   [%rd46+4], %f256;\n"
    "  bra.uni   $L__BB10_198;\n"
    "$L__BB10_189:\n"
    "  cvt.rn.bf16x2.f32 %r1386, %f256, %f255;\n"
    "  st.global.u32   [%rd47], %r1386;\n"
    "  bra.uni   $L__BB10_198;\n"
    "$L__BB10_193:\n"
    "  cvt.rn.bf16x2.f32 %r1387, %f1471, %f1472;\n"
    "  st.global.u32   [%rd45], %r1387;\n"
    "$L__BB10_194:\n"
    "  setp.ge.u32   %p106, %r120, %r4;\n"
    "  @%p106 bra   $L__BB10_198;\n"
    "  setp.eq.s32   %p107, %r147, 0;\n"
    "  @%p107 bra   $L__BB10_197;\n"
    "  st.global.f32   [%rd46], %f1470;\n"
    "  st.global.f32   [%rd46+4], %f1469;\n"
    "  bra.uni   $L__BB10_198;\n"
    "$L__BB10_197:\n"
    "  cvt.rn.bf16x2.f32 %r1388, %f1469, %f1470;\n"
    "  st.global.u32   [%rd47], %r1388;\n"
    "$L__BB10_198:\n"
    "  or.b32    %r122, %r44, 16;\n"
    "  add.s32   %r1389, %r122, %r3;\n"
    "  cvt.u64.u32   %rd438, %r1389;\n"
    "  mul.lo.s64   %rd439, %rd438, %rd41;\n"
    "  add.s64   %rd440, %rd439, %rd42;\n"
    "  shl.b64   %rd442, %rd440, 2;\n"
    "  add.s64   %rd48, %rd418, %rd442;\n"
    "  shl.b64   %rd443, %rd440, 1;\n"
    "  add.s64   %rd49, %rd418, %rd443;\n"
    "  add.s32   %r1390, %r1389, 8;\n"
    "  cvt.u64.u32   %rd444, %r1390;\n"
    "  mul.lo.s64   %rd445, %rd444, %rd41;\n"
    "  add.s64   %rd446, %rd445, %rd42;\n"
    "  shl.b64   %rd447, %rd446, 2;\n"
    "  add.s64   %rd50, %rd418, %rd447;\n"
    "  shl.b64   %rd448, %rd446, 1;\n"
    "  add.s64   %rd51, %rd418, %rd448;\n"
    "  @%p99 bra   $L__BB10_207;\n"
    "  setp.ge.u32   %p109, %r122, %r4;\n"
    "  @%p109 bra   $L__BB10_203;\n"
    "  setp.eq.s32   %p110, %r147, 0;\n"
    "  cvta.to.global.u64   %rd452, %rd70;\n"
    "  add.s64   %rd454, %rd452, %rd443;\n"
    "  ld.global.u32   %r1394, [%rd454];\n"
    "  shl.b32   %r1391, %r1394, 16;\n"
    "  mov.b32 %f1329, %r1391;\n"
    "  add.f32   %f257, %f1468, %f1329;\n"
    "  and.b32    %r1392, %r1394, -65536;\n"
    "  mov.b32 %f1330, %r1392;\n"
    "  add.f32   %f258, %f1467, %f1330;\n"
    "  @%p110 bra   $L__BB10_202;\n"
    "  st.global.f32   [%rd48], %f257;\n"
    "  st.global.f32   [%rd48+4], %f258;\n"
    "  bra.uni   $L__BB10_203;\n"
    "$L__BB10_207:\n"
    "  setp.ge.u32   %p113, %r122, %r4;\n"
    "  @%p113 bra   $L__BB10_211;\n"
    "  setp.eq.s32   %p114, %r147, 0;\n"
    "  @%p114 bra   $L__BB10_210;\n"
    "  st.global.f32   [%rd48], %f1468;\n"
    "  st.global.f32   [%rd48+4], %f1467;\n"
    "  bra.uni   $L__BB10_211;\n"
    "$L__BB10_202:\n"
    "  cvt.rn.bf16x2.f32 %r1395, %f258, %f257;\n"
    "  st.global.u32   [%rd49], %r1395;\n"
    "$L__BB10_203:\n"
    "  or.b32    %r123, %r44, 24;\n"
    "  setp.ge.u32   %p111, %r123, %r4;\n"
    "  @%p111 bra   $L__BB10_215;\n"
    "  setp.eq.s32   %p112, %r147, 0;\n"
    "  add.s32   %r1398, %r123, %r3;\n"
    "  cvt.u64.u32   %rd455, %r1398;\n"
    "  mul.lo.s64   %rd456, %rd455, %rd41;\n"
    "  add.s64   %rd457, %rd456, %rd42;\n"
    "  cvta.to.global.u64   %rd458, %rd70;\n"
    "  shl.b64   %rd459, %rd457, 1;\n"
    "  add.s64   %rd460, %rd458, %rd459;\n"
    "  ld.global.u32   %r1399, [%rd460];\n"
    "  shl.b32   %r1396, %r1399, 16;\n"
    "  mov.b32 %f1333, %r1396;\n"
    "  add.f32   %f259, %f1466, %f1333;\n"
    "  and.b32    %r1397, %r1399, -65536;\n"
    "  mov.b32 %f1334, %r1397;\n"
    "  add.f32   %f260, %f1465, %f1334;\n"
    "  @%p112 bra   $L__BB10_206;\n"
    "  st.global.f32   [%rd50], %f259;\n"
    "  st.global.f32   [%rd50+4], %f260;\n"
    "  bra.uni   $L__BB10_215;\n"
    "$L__BB10_206:\n"
    "  cvt.rn.bf16x2.f32 %r1400, %f260, %f259;\n"
    "  st.global.u32   [%rd51], %r1400;\n"
    "  bra.uni   $L__BB10_215;\n"
    "$L__BB10_210:\n"
    "  cvt.rn.bf16x2.f32 %r1401, %f1467, %f1468;\n"
    "  st.global.u32   [%rd49], %r1401;\n"
    "$L__BB10_211:\n"
    "  add.s32   %r1402, %r122, 8;\n"
    "  setp.ge.u32   %p115, %r1402, %r4;\n"
    "  @%p115 bra   $L__BB10_215;\n"
    "  setp.eq.s32   %p116, %r147, 0;\n"
    "  @%p116 bra   $L__BB10_214;\n"
    "  st.global.f32   [%rd50], %f1466;\n"
    "  st.global.f32   [%rd50+4], %f1465;\n"
    "  bra.uni   $L__BB10_215;\n"
    "$L__BB10_214:\n"
    "  cvt.rn.bf16x2.f32 %r1403, %f1465, %f1466;\n"
    "  st.global.u32   [%rd51], %r1403;\n"
    "$L__BB10_215:\n"
    "  or.b32    %r124, %r44, 32;\n"
    "  add.s32   %r1404, %r124, %r3;\n"
    "  cvt.u64.u32   %rd461, %r1404;\n"
    "  mul.lo.s64   %rd462, %rd461, %rd41;\n"
    "  add.s64   %rd463, %rd462, %rd42;\n"
    "  shl.b64   %rd465, %rd463, 2;\n"
    "  add.s64   %rd52, %rd418, %rd465;\n"
    "  shl.b64   %rd466, %rd463, 1;\n"
    "  add.s64   %rd53, %rd418, %rd466;\n"
    "  add.s32   %r1405, %r1404, 8;\n"
    "  cvt.u64.u32   %rd467, %r1405;\n"
    "  mul.lo.s64   %rd468, %rd467, %rd41;\n"
    "  add.s64   %rd469, %rd468, %rd42;\n"
    "  shl.b64   %rd470, %rd469, 2;\n"
    "  add.s64   %rd54, %rd418, %rd470;\n"
    "  shl.b64   %rd471, %rd469, 1;\n"
    "  add.s64   %rd55, %rd418, %rd471;\n"
    "  @%p99 bra   $L__BB10_224;\n"
    "  setp.ge.u32   %p118, %r124, %r4;\n"
    "  @%p118 bra   $L__BB10_220;\n"
    "  setp.eq.s32   %p119, %r147, 0;\n"
    "  cvta.to.global.u64   %rd475, %rd70;\n"
    "  add.s64   %rd477, %rd475, %rd466;\n"
    "  ld.global.u32   %r1409, [%rd477];\n"
    "  shl.b32   %r1406, %r1409, 16;\n"
    "  mov.b32 %f1341, %r1406;\n"
    "  add.f32   %f261, %f1464, %f1341;\n"
    "  and.b32    %r1407, %r1409, -65536;\n"
    "  mov.b32 %f1342, %r1407;\n"
    "  add.f32   %f262, %f1463, %f1342;\n"
    "  @%p119 bra   $L__BB10_219;\n"
    "  st.global.f32   [%rd52], %f261;\n"
    "  st.global.f32   [%rd52+4], %f262;\n"
    "  bra.uni   $L__BB10_220;\n"
    "$L__BB10_224:\n"
    "  setp.ge.u32   %p122, %r124, %r4;\n"
    "  @%p122 bra   $L__BB10_228;\n"
    "  setp.eq.s32   %p123, %r147, 0;\n"
    "  @%p123 bra   $L__BB10_227;\n"
    "  st.global.f32   [%rd52], %f1464;\n"
    "  st.global.f32   [%rd52+4], %f1463;\n"
    "  bra.uni   $L__BB10_228;\n"
    "$L__BB10_219:\n"
    "  cvt.rn.bf16x2.f32 %r1410, %f262, %f261;\n"
    "  st.global.u32   [%rd53], %r1410;\n"
    "$L__BB10_220:\n"
    "  or.b32    %r125, %r44, 40;\n"
    "  setp.ge.u32   %p120, %r125, %r4;\n"
    "  @%p120 bra   $L__BB10_232;\n"
    "  setp.eq.s32   %p121, %r147, 0;\n"
    "  add.s32   %r1413, %r125, %r3;\n"
    "  cvt.u64.u32   %rd478, %r1413;\n"
    "  mul.lo.s64   %rd479, %rd478, %rd41;\n"
    "  add.s64   %rd480, %rd479, %rd42;\n"
    "  cvta.to.global.u64   %rd481, %rd70;\n"
    "  shl.b64   %rd482, %rd480, 1;\n"
    "  add.s64   %rd483, %rd481, %rd482;\n"
    "  ld.global.u32   %r1414, [%rd483];\n"
    "  shl.b32   %r1411, %r1414, 16;\n"
    "  mov.b32 %f1345, %r1411;\n"
    "  add.f32   %f263, %f1462, %f1345;\n"
    "  and.b32    %r1412, %r1414, -65536;\n"
    "  mov.b32 %f1346, %r1412;\n"
    "  add.f32   %f264, %f1461, %f1346;\n"
    "  @%p121 bra   $L__BB10_223;\n"
    "  st.global.f32   [%rd54], %f263;\n"
    "  st.global.f32   [%rd54+4], %f264;\n"
    "  bra.uni   $L__BB10_232;\n"
    "$L__BB10_223:\n"
    "  cvt.rn.bf16x2.f32 %r1415, %f264, %f263;\n"
    "  st.global.u32   [%rd55], %r1415;\n"
    "  bra.uni   $L__BB10_232;\n"
    "$L__BB10_227:\n"
    "  cvt.rn.bf16x2.f32 %r1416, %f1463, %f1464;\n"
    "  st.global.u32   [%rd53], %r1416;\n"
    "$L__BB10_228:\n"
    "  add.s32   %r1417, %r124, 8;\n"
    "  setp.ge.u32   %p124, %r1417, %r4;\n"
    "  @%p124 bra   $L__BB10_232;\n"
    "  setp.eq.s32   %p125, %r147, 0;\n"
    "  @%p125 bra   $L__BB10_231;\n"
    "  st.global.f32   [%rd54], %f1462;\n"
    "  st.global.f32   [%rd54+4], %f1461;\n"
    "  bra.uni   $L__BB10_232;\n"
    "$L__BB10_231:\n"
    "  cvt.rn.bf16x2.f32 %r1418, %f1461, %f1462;\n"
    "  st.global.u32   [%rd55], %r1418;\n"
    "$L__BB10_232:\n"
    "  or.b32    %r126, %r44, 48;\n"
    "  add.s32   %r1419, %r126, %r3;\n"
    "  cvt.u64.u32   %rd484, %r1419;\n"
    "  mul.lo.s64   %rd485, %rd484, %rd41;\n"
    "  add.s64   %rd486, %rd485, %rd42;\n"
    "  shl.b64   %rd488, %rd486, 2;\n"
    "  add.s64   %rd56, %rd418, %rd488;\n"
    "  shl.b64   %rd489, %rd486, 1;\n"
    "  add.s64   %rd57, %rd418, %rd489;\n"
    "  add.s32   %r1420, %r1419, 8;\n"
    "  cvt.u64.u32   %rd490, %r1420;\n"
    "  mul.lo.s64   %rd491, %rd490, %rd41;\n"
    "  add.s64   %rd492, %rd491, %rd42;\n"
    "  shl.b64   %rd493, %rd492, 2;\n"
    "  add.s64   %rd58, %rd418, %rd493;\n"
    "  shl.b64   %rd494, %rd492, 1;\n"
    "  add.s64   %rd59, %rd418, %rd494;\n"
    "  @%p99 bra   $L__BB10_241;\n"
    "  setp.ge.u32   %p127, %r126, %r4;\n"
    "  @%p127 bra   $L__BB10_237;\n"
    "  setp.eq.s32   %p128, %r147, 0;\n"
    "  cvta.to.global.u64   %rd498, %rd70;\n"
    "  add.s64   %rd500, %rd498, %rd489;\n"
    "  ld.global.u32   %r1424, [%rd500];\n"
    "  shl.b32   %r1421, %r1424, 16;\n"
    "  mov.b32 %f1353, %r1421;\n"
    "  add.f32   %f265, %f1460, %f1353;\n"
    "  and.b32    %r1422, %r1424, -65536;\n"
    "  mov.b32 %f1354, %r1422;\n"
    "  add.f32   %f266, %f1459, %f1354;\n"
    "  @%p128 bra   $L__BB10_236;\n"
    "  st.global.f32   [%rd56], %f265;\n"
    "  st.global.f32   [%rd56+4], %f266;\n"
    "  bra.uni   $L__BB10_237;\n"
    "$L__BB10_241:\n"
    "  setp.ge.u32   %p131, %r126, %r4;\n"
    "  @%p131 bra   $L__BB10_245;\n"
    "  setp.eq.s32   %p132, %r147, 0;\n"
    "  @%p132 bra   $L__BB10_244;\n"
    "  st.global.f32   [%rd56], %f1460;\n"
    "  st.global.f32   [%rd56+4], %f1459;\n"
    "  bra.uni   $L__BB10_245;\n"
    "$L__BB10_236:\n"
    "  cvt.rn.bf16x2.f32 %r1425, %f266, %f265;\n"
    "  st.global.u32   [%rd57], %r1425;\n"
    "$L__BB10_237:\n"
    "  or.b32    %r127, %r44, 56;\n"
    "  setp.ge.u32   %p129, %r127, %r4;\n"
    "  @%p129 bra   $L__BB10_249;\n"
    "  setp.eq.s32   %p130, %r147, 0;\n"
    "  add.s32   %r1428, %r127, %r3;\n"
    "  cvt.u64.u32   %rd501, %r1428;\n"
    "  mul.lo.s64   %rd502, %rd501, %rd41;\n"
    "  add.s64   %rd503, %rd502, %rd42;\n"
    "  cvta.to.global.u64   %rd504, %rd70;\n"
    "  shl.b64   %rd505, %rd503, 1;\n"
    "  add.s64   %rd506, %rd504, %rd505;\n"
    "  ld.global.u32   %r1429, [%rd506];\n"
    "  shl.b32   %r1426, %r1429, 16;\n"
    "  mov.b32 %f1357, %r1426;\n"
    "  add.f32   %f267, %f1458, %f1357;\n"
    "  and.b32    %r1427, %r1429, -65536;\n"
    "  mov.b32 %f1358, %r1427;\n"
    "  add.f32   %f268, %f1457, %f1358;\n"
    "  @%p130 bra   $L__BB10_240;\n"
    "  st.global.f32   [%rd58], %f267;\n"
    "  st.global.f32   [%rd58+4], %f268;\n"
    "  bra.uni   $L__BB10_249;\n"
    "$L__BB10_240:\n"
    "  cvt.rn.bf16x2.f32 %r1430, %f268, %f267;\n"
    "  st.global.u32   [%rd59], %r1430;\n"
    "  bra.uni   $L__BB10_249;\n"
    "$L__BB10_244:\n"
    "  cvt.rn.bf16x2.f32 %r1431, %f1459, %f1460;\n"
    "  st.global.u32   [%rd57], %r1431;\n"
    "$L__BB10_245:\n"
    "  add.s32   %r1432, %r126, 8;\n"
    "  setp.ge.u32   %p133, %r1432, %r4;\n"
    "  @%p133 bra   $L__BB10_249;\n"
    "  setp.eq.s32   %p134, %r147, 0;\n"
    "  @%p134 bra   $L__BB10_248;\n"
    "  st.global.f32   [%rd58], %f1458;\n"
    "  st.global.f32   [%rd58+4], %f1457;\n"
    "  bra.uni   $L__BB10_249;\n"
    "$L__BB10_248:\n"
    "  cvt.rn.bf16x2.f32 %r1433, %f1457, %f1458;\n"
    "  st.global.u32   [%rd59], %r1433;\n"
    "$L__BB10_249:\n"
    "  setp.eq.s32   %p135, %r148, 1;\n"
    "  @%p135 bra   $L__BB10_275;\n"
    "  mov.u32 %r1434, %ctaid.z;\n"
    "  mov.u32 %r1435, %nctaid.x;\n"
    "  mov.u32 %r1436, %ctaid.x;\n"
    "  mad.lo.s32   %r128, %r1435, %r1434, %r1436;\n"
    "  bar.sync 0;\n"
    "  setp.ne.s32   %p136, %r1523, 0;\n"
    "  @%p136 bra   $L__BB10_254;\n"
    "  ld.param.u64   %rd574, [awq_w4_gemm_m64_param_8];\n"
    "  fence.acq_rel.gpu;\n"
    "  mul.wide.u32   %rd508, %r128, 4;\n"
    "  add.s64   %rd507, %rd574, %rd508;\n"
    "  mov.u32   %r1438, 1;\n"
    "  atom.global.add.u32 %r1437, [%rd507], %r1438;\n"
    "  add.s32   %r1439, %r148, -1;\n"
    "  setp.eq.s32   %p1, %r1437, %r1439;\n"
    "  setp.ne.s32   %p137, %r1437, %r1439;\n"
    "  @%p137 bra   $L__BB10_253;\n"
    "  fence.acq_rel.gpu;\n"
    "$L__BB10_253:\n"
    "  selp.u32   %r1440, 1, 0, %p1;\n"
    "  st.shared.u32   [_ZZ15awq_w4_gemm_m64E6s_last], %r1440;\n"
    "$L__BB10_254:\n"
    "  bar.sync 0;\n"
    "  ld.shared.u32   %r1441, [_ZZ15awq_w4_gemm_m64E6s_last];\n"
    "  setp.eq.s32   %p138, %r1441, 0;\n"
    "  @%p138 bra   $L__BB10_275;\n"
    "  mov.u32 %r1442, %ctaid.x;\n"
    "  shl.b32   %r130, %r4, 7;\n"
    "  setp.ge.u32   %p139, %r1523, %r130;\n"
    "  @%p139 bra   $L__BB10_273;\n"
    "  cvt.u64.u32   %rd60, %r145;\n"
    "  cvt.u64.u32   %rd61, %r144;\n"
    "  add.s32   %r131, %r148, -1;\n"
    "  and.b32    %r132, %r148, 3;\n"
    "  sub.s32   %r133, %r148, %r132;\n"
    "  shl.b32   %r134, %r1442, 7;\n"
    "$L__BB10_257:\n"
    "  shr.u32   %r136, %r1523, 7;\n"
    "  and.b32    %r1443, %r1523, 127;\n"
    "  add.s32   %r137, %r1443, %r134;\n"
    "  setp.ge.u32   %p140, %r137, %r145;\n"
    "  @%p140 bra   $L__BB10_272;\n"
    "  setp.eq.s32   %p141, %r148, 0;\n"
    "  @%p141 bra   $L__BB10_266;\n"
    "  setp.lt.u32   %p142, %r131, 3;\n"
    "  add.s32   %r1445, %r136, %r3;\n"
    "  cvt.u64.u32   %rd62, %r1445;\n"
    "  cvt.u64.u32   %rd63, %r137;\n"
    "  mov.f32   %f1516, 0f00000000;\n"
    "  mov.u32   %r1526, 0;\n"
    "  @%p142 bra   $L__BB10_262;\n"
    "  mov.f32   %f1516, 0f00000000;\n"
    "  mov.u32   %r1526, 0;\n"
    "  mov.u32   %r1525, %r133;\n"
    "$L__BB10_261:\n"
    "  cvt.u64.u32   %rd513, %r1526;\n"
    "  mul.lo.s64   %rd514, %rd513, %rd61;\n"
    "  add.s64   %rd515, %rd514, %rd62;\n"
    "  mul.lo.s64   %rd516, %rd515, %rd60;\n"
    "  add.s64   %rd517, %rd516, %rd63;\n"
    "  shl.b64   %rd518, %rd517, 2;\n"
    "  add.s64   %rd509, %rd72, %rd518;\n"
    "  ld.global.cg.f32 %f1368, [%rd509];\n"
    "  add.f32   %f1372, %f1516, %f1368;\n"
    "  add.s32   %r1447, %r1526, 1;\n"
    "  cvt.u64.u32   %rd519, %r1447;\n"
    "  mul.lo.s64   %rd520, %rd519, %rd61;\n"
    "  add.s64   %rd521, %rd520, %rd62;\n"
    "  mul.lo.s64   %rd522, %rd521, %rd60;\n"
    "  add.s64   %rd523, %rd522, %rd63;\n"
    "  shl.b64   %rd524, %rd523, 2;\n"
    "  add.s64   %rd510, %rd72, %rd524;\n"
    "  ld.global.cg.f32 %f1369, [%rd510];\n"
    "  add.f32   %f1373, %f1372, %f1369;\n"
    "  add.s32   %r1448, %r1526, 2;\n"
    "  cvt.u64.u32   %rd525, %r1448;\n"
    "  mul.lo.s64   %rd526, %rd525, %rd61;\n"
    "  add.s64   %rd527, %rd526, %rd62;\n"
    "  mul.lo.s64   %rd528, %rd527, %rd60;\n"
    "  add.s64   %rd529, %rd528, %rd63;\n"
    "  shl.b64   %rd530, %rd529, 2;\n"
    "  add.s64   %rd511, %rd72, %rd530;\n"
    "  ld.global.cg.f32 %f1370, [%rd511];\n"
    "  add.f32   %f1374, %f1373, %f1370;\n"
    "  add.s32   %r1449, %r1526, 3;\n"
    "  cvt.u64.u32   %rd531, %r1449;\n"
    "  mul.lo.s64   %rd532, %rd531, %rd61;\n"
    "  add.s64   %rd533, %rd532, %rd62;\n"
    "  mul.lo.s64   %rd534, %rd533, %rd60;\n"
    "  add.s64   %rd535, %rd534, %rd63;\n"
    "  shl.b64   %rd536, %rd535, 2;\n"
    "  add.s64   %rd512, %rd72, %rd536;\n"
    "  ld.global.cg.f32 %f1371, [%rd512];\n"
    "  add.f32   %f1516, %f1374, %f1371;\n"
    "  add.s32   %r1526, %r1526, 4;\n"
    "  add.s32   %r1525, %r1525, -4;\n"
    "  setp.ne.s32   %p143, %r1525, 0;\n"
    "  @%p143 bra   $L__BB10_261;\n"
    "$L__BB10_262:\n"
    "  setp.eq.s32   %p144, %r132, 0;\n"
    "  @%p144 bra   $L__BB10_267;\n"
    "  setp.eq.s32   %p145, %r132, 1;\n"
    "  cvt.u64.u32   %rd538, %r1526;\n"
    "  mul.lo.s64   %rd539, %rd538, %rd61;\n"
    "  add.s64   %rd540, %rd539, %rd62;\n"
    "  mul.lo.s64   %rd541, %rd540, %rd60;\n"
    "  add.s64   %rd542, %rd541, %rd63;\n"
    "  shl.b64   %rd543, %rd542, 2;\n"
    "  add.s64   %rd537, %rd72, %rd543;\n"
    "  ld.global.cg.f32 %f1375, [%rd537];\n"
    "  add.f32   %f1516, %f1516, %f1375;\n"
    "  @%p145 bra   $L__BB10_267;\n"
    "  setp.eq.s32   %p146, %r132, 2;\n"
    "  add.s32   %r1450, %r1526, 1;\n"
    "  cvt.u64.u32   %rd545, %r1450;\n"
    "  mul.lo.s64   %rd546, %rd545, %rd61;\n"
    "  add.s64   %rd547, %rd546, %rd62;\n"
    "  mul.lo.s64   %rd548, %rd547, %rd60;\n"
    "  add.s64   %rd549, %rd548, %rd63;\n"
    "  shl.b64   %rd550, %rd549, 2;\n"
    "  add.s64   %rd544, %rd72, %rd550;\n"
    "  ld.global.cg.f32 %f1376, [%rd544];\n"
    "  add.f32   %f1516, %f1516, %f1376;\n"
    "  @%p146 bra   $L__BB10_267;\n"
    "  add.s32   %r1451, %r1526, 2;\n"
    "  cvt.u64.u32   %rd552, %r1451;\n"
    "  mul.lo.s64   %rd553, %rd552, %rd61;\n"
    "  add.s64   %rd554, %rd553, %rd62;\n"
    "  mul.lo.s64   %rd555, %rd554, %rd60;\n"
    "  add.s64   %rd556, %rd555, %rd63;\n"
    "  shl.b64   %rd557, %rd556, 2;\n"
    "  add.s64   %rd551, %rd72, %rd557;\n"
    "  ld.global.cg.f32 %f1377, [%rd551];\n"
    "  add.f32   %f1516, %f1516, %f1377;\n"
    "  bra.uni   $L__BB10_267;\n"
    "$L__BB10_266:\n"
    "  mov.f32   %f1516, 0f00000000;\n"
    "$L__BB10_267:\n"
    "  add.s32   %r1452, %r136, %r3;\n"
    "  cvt.u64.u32   %rd558, %r1452;\n"
    "  mul.lo.s64   %rd559, %rd558, %rd60;\n"
    "  cvt.u64.u32   %rd560, %r137;\n"
    "  add.s64   %rd64, %rd559, %rd560;\n"
    "  setp.eq.s64   %p147, %rd70, 0;\n"
    "  @%p147 bra   $L__BB10_269;\n"
    "  cvta.to.global.u64   %rd561, %rd70;\n"
    "  shl.b64   %rd562, %rd64, 1;\n"
    "  add.s64   %rd563, %rd561, %rd562;\n"
    "  ld.global.u16   %r1454, [%rd563];\n"
    "  shl.b32   %r1453, %r1454, 16;\n"
    "  mov.b32 %f1379, %r1453;\n"
    "  add.f32   %f1516, %f1516, %f1379;\n"
    "$L__BB10_269:\n"
    "  setp.eq.s32   %p148, %r147, 0;\n"
    "  @%p148 bra   $L__BB10_271;\n"
    "  cvta.to.global.u64   %rd564, %rd71;\n"
    "  shl.b64   %rd565, %rd64, 2;\n"
    "  add.s64   %rd566, %rd564, %rd565;\n"
    "  st.global.f32   [%rd566], %f1516;\n"
    "  bra.uni   $L__BB10_272;\n"
    "$L__BB10_271:\n"
    "  cvta.to.global.u64   %rd567, %rd71;\n"
    "  cvt.rn.bf16.f32 %rs7, %f1516;\n"
    "  shl.b64   %rd568, %rd64, 1;\n"
    "  add.s64   %rd569, %rd567, %rd568;\n"
    "  st.global.u16   [%rd569], %rs7;\n"
    "$L__BB10_272:\n"
    "  add.s32   %r1523, %r1523, 256;\n"
    "  setp.lt.u32   %p149, %r1523, %r130;\n"
    "  @%p149 bra   $L__BB10_257;\n"
    "$L__BB10_273:\n"
    "  @%p136 bra   $L__BB10_275;\n"
    "  ld.param.u64   %rd573, [awq_w4_gemm_m64_param_8];\n"
    "  cvta.to.global.u64   %rd570, %rd573;\n"
    "  mul.wide.u32   %rd571, %r128, 4;\n"
    "  add.s64   %rd572, %rd570, %rd571;\n"
    "  mov.u32   %r1455, 0;\n"
    "  st.global.u32   [%rd572], %r1455;\n"
    "$L__BB10_275:\n"
    "  ret;\n"
    "}\n"
    ".visible .entry awq_w4_gemm_f32(\n"
    "  .param .u64 awq_w4_gemm_f32_param_0,\n"
    "  .param .u64 awq_w4_gemm_f32_param_1,\n"
    "  .param .u64 awq_w4_gemm_f32_param_2,\n"
    "  .param .u64 awq_w4_gemm_f32_param_3,\n"
    "  .param .u64 awq_w4_gemm_f32_param_4,\n"
    "  .param .u64 awq_w4_gemm_f32_param_5,\n"
    "  .param .u32 awq_w4_gemm_f32_param_6,\n"
    "  .param .u32 awq_w4_gemm_f32_param_7,\n"
    "  .param .u32 awq_w4_gemm_f32_param_8,\n"
    "  .param .u32 awq_w4_gemm_f32_param_9\n"
    ")\n"
    ".maxntid 128, 1, 1\n"
    "{\n"
    "  .reg .pred   %p<9>;\n"
    "  .reg .b16   %rs<5>;\n"
    "  .reg .f32   %f<194>;\n"
    "  .reg .b32   %r<138>;\n"
    "  .reg .b64   %rd<66>;\n"
    "  .shared .align 4 .b8 _ZZ15awq_w4_gemm_f32E2sm[128];\n"
    "  ld.param.u64   %rd18, [awq_w4_gemm_f32_param_0];\n"
    "  ld.param.u64   %rd19, [awq_w4_gemm_f32_param_1];\n"
    "  ld.param.u64   %rd20, [awq_w4_gemm_f32_param_2];\n"
    "  ld.param.u64   %rd21, [awq_w4_gemm_f32_param_3];\n"
    "  ld.param.u64   %rd22, [awq_w4_gemm_f32_param_4];\n"
    "  ld.param.u64   %rd23, [awq_w4_gemm_f32_param_5];\n"
    "  ld.param.u32   %r15, [awq_w4_gemm_f32_param_6];\n"
    "  ld.param.u32   %r9, [awq_w4_gemm_f32_param_7];\n"
    "  ld.param.u32   %r10, [awq_w4_gemm_f32_param_8];\n"
    "  ld.param.u32   %r11, [awq_w4_gemm_f32_param_9];\n"
    "  mov.u32 %r12, %tid.x;\n"
    "  mov.u32 %r13, %ctaid.x;\n"
    "  mov.u32 %r14, %ctaid.y;\n"
    "  setp.ge.u32   %p1, %r14, %r15;\n"
    "  @%p1 bra   $L__BB11_13;\n"
    "  shr.u32   %r16, %r10, 7;\n"
    "  shl.b32   %r4, %r13, 3;\n"
    "  cvt.u64.u32   %rd1, %r16;\n"
    "  cvt.u64.u32   %rd2, %r14;\n"
    "  shr.u32   %r137, %r12, 5;\n"
    "  setp.ge.u32   %p2, %r137, %r16;\n"
    "  mov.f32   %f192, 0f00000000;\n"
    "  @%p2 bra   $L__BB11_4;\n"
    "  and.b32    %r18, %r12, 31;\n"
    "  cvt.u64.u32   %rd24, %r9;\n"
    "  shl.b32   %r19, %r12, 1;\n"
    "  and.b32    %r20, %r19, 6;\n"
    "  cvt.u64.u32   %rd25, %r20;\n"
    "  cvt.u64.u32   %rd26, %r12;\n"
    "  shr.u64   %rd27, %rd26, 5;\n"
    "  mul.lo.s64   %rd28, %rd27, %rd24;\n"
    "  shr.u32   %r21, %r18, 2;\n"
    "  add.s32   %r22, %r4, %r21;\n"
    "  cvt.u64.u32   %rd29, %r22;\n"
    "  add.s64   %rd30, %rd28, %rd29;\n"
    "  cvta.to.global.u64   %rd31, %rd20;\n"
    "  shl.b64   %rd32, %rd30, 2;\n"
    "  add.s64   %rd65, %rd31, %rd32;\n"
    "  mul.wide.u32   %rd4, %r9, 16;\n"
    "  cvta.to.global.u64   %rd33, %rd21;\n"
    "  add.s64   %rd64, %rd33, %rd30;\n"
    "  mul.wide.u32   %rd6, %r9, 4;\n"
    "  cvt.u64.u32   %rd34, %r13;\n"
    "  mul.lo.s64   %rd35, %rd1, %rd34;\n"
    "  add.s64   %rd36, %rd27, %rd35;\n"
    "  shl.b64   %rd37, %rd36, 5;\n"
    "  cvt.u64.u32   %rd38, %r18;\n"
    "  or.b64    %rd39, %rd37, %rd38;\n"
    "  shl.b64   %rd40, %rd39, 4;\n"
    "  add.s64   %rd63, %rd19, %rd40;\n"
    "  shl.b64   %rd41, %rd27, 7;\n"
    "  cvt.u64.u32   %rd42, %r10;\n"
    "  mul.lo.s64   %rd43, %rd2, %rd42;\n"
    "  cvta.to.global.u64   %rd44, %rd18;\n"
    "  add.s64   %rd45, %rd43, %rd25;\n"
    "  add.s64   %rd46, %rd45, %rd41;\n"
    "  shl.b64   %rd47, %rd46, 2;\n"
    "  add.s64   %rd48, %rd44, %rd47;\n"
    "  add.s64   %rd62, %rd48, 256;\n"
    "  mov.f32   %f9, 0f00000000;\n"
    "  mov.f32   %f192, %f9;\n"
    "$L__BB11_3:\n"
    "  ld.global.cs.v4.u32 {%r23, %r24, %r25, %r26}, [%rd63];\n"
    "  ld.global.nc.f32   %f143, [%rd65];\n"
    "  ld.global.nc.u8   %rs1, [%rd64];\n"
    "  cvt.rn.f32.u16   %f146, %rs1;\n"
    "  and.b32    %r27, %r23, 15;\n"
    "  add.s32   %r28, %r27, -8;\n"
    "  cvt.rn.f32.s32   %f11, %r28;\n"
    "  shr.u32   %r29, %r23, 16;\n"
    "  and.b32    %r30, %r29, 15;\n"
    "  add.s32   %r31, %r30, -8;\n"
    "  cvt.rn.f32.s32   %f15, %r31;\n"
    "  ld.global.nc.f32   %f16, [%rd62+-252];\n"
    "  ld.global.nc.f32   %f12, [%rd62+-256];\n"
    "  add.f32   %f147, %f12, %f16;\n"
    "  add.f32   %f148, %f147, 0f00000000;\n"
    "  fma.rn.f32 %f10, %f11, %f12, %f9;\n"
    "  fma.rn.f32 %f14, %f15, %f16, %f10;\n"
    "  shr.u32   %r32, %r23, 4;\n"
    "  and.b32    %r33, %r32, 15;\n"
    "  add.s32   %r34, %r33, -8;\n"
    "  cvt.rn.f32.s32   %f19, %r34;\n"
    "  shr.u32   %r35, %r23, 20;\n"
    "  and.b32    %r36, %r35, 15;\n"
    "  add.s32   %r37, %r36, -8;\n"
    "  cvt.rn.f32.s32   %f23, %r37;\n"
    "  ld.global.nc.f32   %f24, [%rd62+-220];\n"
    "  ld.global.nc.f32   %f20, [%rd62+-224];\n"
    "  add.f32   %f149, %f20, %f24;\n"
    "  add.f32   %f150, %f148, %f149;\n"
    "  fma.rn.f32 %f18, %f19, %f20, %f14;\n"
    "  fma.rn.f32 %f22, %f23, %f24, %f18;\n"
    "  shr.u32   %r38, %r23, 8;\n"
    "  and.b32    %r39, %r38, 15;\n"
    "  add.s32   %r40, %r39, -8;\n"
    "  cvt.rn.f32.s32   %f27, %r40;\n"
    "  shr.u32   %r41, %r23, 24;\n"
    "  and.b32    %r42, %r41, 15;\n"
    "  add.s32   %r43, %r42, -8;\n"
    "  cvt.rn.f32.s32   %f31, %r43;\n"
    "  ld.global.nc.f32   %f32, [%rd62+-188];\n"
    "  ld.global.nc.f32   %f28, [%rd62+-192];\n"
    "  add.f32   %f151, %f28, %f32;\n"
    "  add.f32   %f152, %f150, %f151;\n"
    "  fma.rn.f32 %f26, %f27, %f28, %f22;\n"
    "  fma.rn.f32 %f30, %f31, %f32, %f26;\n"
    "  shr.u32   %r44, %r23, 12;\n"
    "  and.b32    %r45, %r44, 15;\n"
    "  add.s32   %r46, %r45, -8;\n"
    "  cvt.rn.f32.s32   %f35, %r46;\n"
    "  shr.u32   %r47, %r23, 28;\n"
    "  add.s32   %r48, %r47, -8;\n"
    "  cvt.rn.f32.s32   %f39, %r48;\n"
    "  ld.global.nc.f32   %f40, [%rd62+-156];\n"
    "  ld.global.nc.f32   %f36, [%rd62+-160];\n"
    "  add.f32   %f153, %f36, %f40;\n"
    "  add.f32   %f154, %f152, %f153;\n"
    "  fma.rn.f32 %f34, %f35, %f36, %f30;\n"
    "  fma.rn.f32 %f38, %f39, %f40, %f34;\n"
    "  and.b32    %r49, %r24, 15;\n"
    "  add.s32   %r50, %r49, -8;\n"
    "  cvt.rn.f32.s32   %f43, %r50;\n"
    "  shr.u32   %r51, %r24, 16;\n"
    "  and.b32    %r52, %r51, 15;\n"
    "  add.s32   %r53, %r52, -8;\n"
    "  cvt.rn.f32.s32   %f47, %r53;\n"
    "  ld.global.nc.f32   %f48, [%rd62+-124];\n"
    "  ld.global.nc.f32   %f44, [%rd62+-128];\n"
    "  add.f32   %f155, %f44, %f48;\n"
    "  add.f32   %f156, %f154, %f155;\n"
    "  fma.rn.f32 %f42, %f43, %f44, %f38;\n"
    "  fma.rn.f32 %f46, %f47, %f48, %f42;\n"
    "  shr.u32   %r54, %r24, 4;\n"
    "  and.b32    %r55, %r54, 15;\n"
    "  add.s32   %r56, %r55, -8;\n"
    "  cvt.rn.f32.s32   %f51, %r56;\n"
    "  shr.u32   %r57, %r24, 20;\n"
    "  and.b32    %r58, %r57, 15;\n"
    "  add.s32   %r59, %r58, -8;\n"
    "  cvt.rn.f32.s32   %f55, %r59;\n"
    "  ld.global.nc.f32   %f56, [%rd62+-92];\n"
    "  ld.global.nc.f32   %f52, [%rd62+-96];\n"
    "  add.f32   %f157, %f52, %f56;\n"
    "  add.f32   %f158, %f156, %f157;\n"
    "  fma.rn.f32 %f50, %f51, %f52, %f46;\n"
    "  fma.rn.f32 %f54, %f55, %f56, %f50;\n"
    "  shr.u32   %r60, %r24, 8;\n"
    "  and.b32    %r61, %r60, 15;\n"
    "  add.s32   %r62, %r61, -8;\n"
    "  cvt.rn.f32.s32   %f59, %r62;\n"
    "  shr.u32   %r63, %r24, 24;\n"
    "  and.b32    %r64, %r63, 15;\n"
    "  add.s32   %r65, %r64, -8;\n"
    "  cvt.rn.f32.s32   %f63, %r65;\n"
    "  ld.global.nc.f32   %f64, [%rd62+-60];\n"
    "  ld.global.nc.f32   %f60, [%rd62+-64];\n"
    "  add.f32   %f159, %f60, %f64;\n"
    "  add.f32   %f160, %f158, %f159;\n"
    "  fma.rn.f32 %f58, %f59, %f60, %f54;\n"
    "  fma.rn.f32 %f62, %f63, %f64, %f58;\n"
    "  shr.u32   %r66, %r24, 12;\n"
    "  and.b32    %r67, %r66, 15;\n"
    "  add.s32   %r68, %r67, -8;\n"
    "  cvt.rn.f32.s32   %f67, %r68;\n"
    "  shr.u32   %r69, %r24, 28;\n"
    "  add.s32   %r70, %r69, -8;\n"
    "  cvt.rn.f32.s32   %f71, %r70;\n"
    "  ld.global.nc.f32   %f72, [%rd62+-28];\n"
    "  ld.global.nc.f32   %f68, [%rd62+-32];\n"
    "  add.f32   %f161, %f68, %f72;\n"
    "  add.f32   %f162, %f160, %f161;\n"
    "  fma.rn.f32 %f66, %f67, %f68, %f62;\n"
    "  fma.rn.f32 %f70, %f71, %f72, %f66;\n"
    "  and.b32    %r71, %r25, 15;\n"
    "  add.s32   %r72, %r71, -8;\n"
    "  cvt.rn.f32.s32   %f75, %r72;\n"
    "  shr.u32   %r73, %r25, 16;\n"
    "  and.b32    %r74, %r73, 15;\n"
    "  add.s32   %r75, %r74, -8;\n"
    "  cvt.rn.f32.s32   %f79, %r75;\n"
    "  ld.global.nc.f32   %f80, [%rd62+4];\n"
    "  ld.global.nc.f32   %f76, [%rd62];\n"
    "  add.f32   %f163, %f76, %f80;\n"
    "  add.f32   %f164, %f162, %f163;\n"
    "  fma.rn.f32 %f74, %f75, %f76, %f70;\n"
    "  fma.rn.f32 %f78, %f79, %f80, %f74;\n"
    "  shr.u32   %r76, %r25, 4;\n"
    "  and.b32    %r77, %r76, 15;\n"
    "  add.s32   %r78, %r77, -8;\n"
    "  cvt.rn.f32.s32   %f83, %r78;\n"
    "  shr.u32   %r79, %r25, 20;\n"
    "  and.b32    %r80, %r79, 15;\n"
    "  add.s32   %r81, %r80, -8;\n"
    "  cvt.rn.f32.s32   %f87, %r81;\n"
    "  ld.global.nc.f32   %f88, [%rd62+36];\n"
    "  ld.global.nc.f32   %f84, [%rd62+32];\n"
    "  add.f32   %f165, %f84, %f88;\n"
    "  add.f32   %f166, %f164, %f165;\n"
    "  fma.rn.f32 %f82, %f83, %f84, %f78;\n"
    "  fma.rn.f32 %f86, %f87, %f88, %f82;\n"
    "  shr.u32   %r82, %r25, 8;\n"
    "  and.b32    %r83, %r82, 15;\n"
    "  add.s32   %r84, %r83, -8;\n"
    "  cvt.rn.f32.s32   %f91, %r84;\n"
    "  shr.u32   %r85, %r25, 24;\n"
    "  and.b32    %r86, %r85, 15;\n"
    "  add.s32   %r87, %r86, -8;\n"
    "  cvt.rn.f32.s32   %f95, %r87;\n"
    "  ld.global.nc.f32   %f96, [%rd62+68];\n"
    "  ld.global.nc.f32   %f92, [%rd62+64];\n"
    "  add.f32   %f167, %f92, %f96;\n"
    "  add.f32   %f168, %f166, %f167;\n"
    "  fma.rn.f32 %f90, %f91, %f92, %f86;\n"
    "  fma.rn.f32 %f94, %f95, %f96, %f90;\n"
    "  shr.u32   %r88, %r25, 12;\n"
    "  and.b32    %r89, %r88, 15;\n"
    "  add.s32   %r90, %r89, -8;\n"
    "  cvt.rn.f32.s32   %f99, %r90;\n"
    "  shr.u32   %r91, %r25, 28;\n"
    "  add.s32   %r92, %r91, -8;\n"
    "  cvt.rn.f32.s32   %f103, %r92;\n"
    "  ld.global.nc.f32   %f104, [%rd62+100];\n"
    "  ld.global.nc.f32   %f100, [%rd62+96];\n"
    "  add.f32   %f169, %f100, %f104;\n"
    "  add.f32   %f170, %f168, %f169;\n"
    "  fma.rn.f32 %f98, %f99, %f100, %f94;\n"
    "  fma.rn.f32 %f102, %f103, %f104, %f98;\n"
    "  and.b32    %r93, %r26, 15;\n"
    "  add.s32   %r94, %r93, -8;\n"
    "  cvt.rn.f32.s32   %f107, %r94;\n"
    "  shr.u32   %r95, %r26, 16;\n"
    "  and.b32    %r96, %r95, 15;\n"
    "  add.s32   %r97, %r96, -8;\n"
    "  cvt.rn.f32.s32   %f111, %r97;\n"
    "  ld.global.nc.f32   %f112, [%rd62+132];\n"
    "  ld.global.nc.f32   %f108, [%rd62+128];\n"
    "  add.f32   %f171, %f108, %f112;\n"
    "  add.f32   %f172, %f170, %f171;\n"
    "  fma.rn.f32 %f106, %f107, %f108, %f102;\n"
    "  fma.rn.f32 %f110, %f111, %f112, %f106;\n"
    "  shr.u32   %r98, %r26, 4;\n"
    "  and.b32    %r99, %r98, 15;\n"
    "  add.s32   %r100, %r99, -8;\n"
    "  cvt.rn.f32.s32   %f115, %r100;\n"
    "  shr.u32   %r101, %r26, 20;\n"
    "  and.b32    %r102, %r101, 15;\n"
    "  add.s32   %r103, %r102, -8;\n"
    "  cvt.rn.f32.s32   %f119, %r103;\n"
    "  ld.global.nc.f32   %f120, [%rd62+164];\n"
    "  ld.global.nc.f32   %f116, [%rd62+160];\n"
    "  add.f32   %f173, %f116, %f120;\n"
    "  add.f32   %f174, %f172, %f173;\n"
    "  fma.rn.f32 %f114, %f115, %f116, %f110;\n"
    "  fma.rn.f32 %f118, %f119, %f120, %f114;\n"
    "  shr.u32   %r104, %r26, 8;\n"
    "  and.b32    %r105, %r104, 15;\n"
    "  add.s32   %r106, %r105, -8;\n"
    "  cvt.rn.f32.s32   %f123, %r106;\n"
    "  shr.u32   %r107, %r26, 24;\n"
    "  and.b32    %r108, %r107, 15;\n"
    "  add.s32   %r109, %r108, -8;\n"
    "  cvt.rn.f32.s32   %f127, %r109;\n"
    "  ld.global.nc.f32   %f128, [%rd62+196];\n"
    "  ld.global.nc.f32   %f124, [%rd62+192];\n"
    "  add.f32   %f175, %f124, %f128;\n"
    "  add.f32   %f176, %f174, %f175;\n"
    "  fma.rn.f32 %f122, %f123, %f124, %f118;\n"
    "  fma.rn.f32 %f126, %f127, %f128, %f122;\n"
    "  shr.u32   %r110, %r26, 12;\n"
    "  and.b32    %r111, %r110, 15;\n"
    "  add.s32   %r112, %r111, -8;\n"
    "  cvt.rn.f32.s32   %f131, %r112;\n"
    "  shr.u32   %r113, %r26, 28;\n"
    "  add.s32   %r114, %r113, -8;\n"
    "  cvt.rn.f32.s32   %f135, %r114;\n"
    "  ld.global.nc.f32   %f136, [%rd62+228];\n"
    "  ld.global.nc.f32   %f132, [%rd62+224];\n"
    "  add.f32   %f177, %f132, %f136;\n"
    "  add.f32   %f140, %f176, %f177;\n"
    "  fma.rn.f32 %f130, %f131, %f132, %f126;\n"
    "  fma.rn.f32 %f134, %f135, %f136, %f130;\n"
    "  mov.f32   %f178, 0f41000000;\n"
    "  sub.f32   %f139, %f178, %f146;\n"
    "  fma.rn.f32 %f138, %f139, %f140, %f134;\n"
    "  fma.rn.f32 %f192, %f143, %f138, %f192;\n"
    "  add.s64   %rd65, %rd65, %rd4;\n"
    "  add.s64   %rd64, %rd64, %rd6;\n"
    "  add.s64   %rd63, %rd63, 2048;\n"
    "  add.s64   %rd62, %rd62, 2048;\n"
    "  add.s32   %r137, %r137, 4;\n"
    "  cvt.u32.u64   %r115, %rd1;\n"
    "  setp.lt.u32   %p3, %r137, %r115;\n"
    "  @%p3 bra   $L__BB11_3;\n"
    "$L__BB11_4:\n"
    "  mov.b32 %r116, %f192;\n"
    "  mov.u32   %r119, 2;\n"
    "  shfl.sync.bfly.b32 %r117, %r116, %r119, 31, -1;\n"
    "  mov.b32 %f180, %r117;\n"
    "  add.f32   %f181, %f192, %f180;\n"
    "  mov.b32 %r121, %f181;\n"
    "  mov.u32   %r124, 1;\n"
    "  shfl.sync.bfly.b32 %r122, %r121, %r124, 31, -1;\n"
    "  mov.b32 %f182, %r122;\n"
    "  add.f32   %f4, %f181, %f182;\n"
    "  and.b32    %r126, %r12, 3;\n"
    "  setp.ne.s32   %p4, %r126, 0;\n"
    "  @%p4 bra   $L__BB11_6;\n"
    "  and.b32    %r127, %r12, -32;\n"
    "  mov.u32   %r128, _ZZ15awq_w4_gemm_f32E2sm;\n"
    "  add.s32   %r129, %r128, %r127;\n"
    "  and.b32    %r130, %r12, 28;\n"
    "  add.s32   %r131, %r129, %r130;\n"
    "  st.shared.f32   [%r131], %f4;\n"
    "$L__BB11_6:\n"
    "  bar.sync 0;\n"
    "  setp.gt.u32   %p5, %r12, 7;\n"
    "  @%p5 bra   $L__BB11_13;\n"
    "  shl.b32   %r132, %r12, 2;\n"
    "  mov.u32   %r133, _ZZ15awq_w4_gemm_f32E2sm;\n"
    "  add.s32   %r134, %r133, %r132;\n"
    "  ld.shared.f32   %f183, [%r134+32];\n"
    "  ld.shared.f32   %f184, [%r134];\n"
    "  add.f32   %f185, %f184, %f183;\n"
    "  ld.shared.f32   %f186, [%r134+64];\n"
    "  add.f32   %f187, %f185, %f186;\n"
    "  ld.shared.f32   %f188, [%r134+96];\n"
    "  add.f32   %f193, %f187, %f188;\n"
    "  add.s32   %r8, %r4, %r12;\n"
    "  setp.ge.u32   %p6, %r8, %r9;\n"
    "  @%p6 bra   $L__BB11_13;\n"
    "  cvt.u64.u32   %rd50, %r9;\n"
    "  mul.lo.s64   %rd51, %rd2, %rd50;\n"
    "  cvt.u64.u32   %rd52, %r8;\n"
    "  add.s64   %rd17, %rd51, %rd52;\n"
    "  setp.eq.s64   %p7, %rd22, 0;\n"
    "  @%p7 bra   $L__BB11_10;\n"
    "  cvta.to.global.u64   %rd53, %rd22;\n"
    "  shl.b64   %rd54, %rd17, 1;\n"
    "  add.s64   %rd55, %rd53, %rd54;\n"
    "  ld.global.nc.u16   %rs3, [%rd55];\n"
    "  cvt.u32.u16   %r136, %rs3;\n"
    "  shl.b32   %r135, %r136, 16;\n"
    "  mov.b32 %f189, %r135;\n"
    "  add.f32   %f193, %f193, %f189;\n"
    "$L__BB11_10:\n"
    "  setp.eq.s32   %p8, %r11, 0;\n"
    "  @%p8 bra   $L__BB11_12;\n"
    "  cvta.to.global.u64   %rd56, %rd23;\n"
    "  shl.b64   %rd57, %rd17, 2;\n"
    "  add.s64   %rd58, %rd56, %rd57;\n"
    "  st.global.f32   [%rd58], %f193;\n"
    "  bra.uni   $L__BB11_13;\n"
    "$L__BB11_12:\n"
    "  cvt.rn.bf16.f32 %rs4, %f193;\n"
    "  cvta.to.global.u64   %rd59, %rd23;\n"
    "  shl.b64   %rd60, %rd17, 1;\n"
    "  add.s64   %rd61, %rd59, %rd60;\n"
    "  st.global.u16   [%rd61], %rs4;\n"
    "$L__BB11_13:\n"
    "  ret;\n"
    "}\n"
    ".visible .entry awq_qknorm_rope_kv_write_fp8(\n"
    "  .param .u64 awq_qknorm_rope_kv_write_fp8_param_0,\n"
    "  .param .u64 awq_qknorm_rope_kv_write_fp8_param_1,\n"
    "  .param .u64 awq_qknorm_rope_kv_write_fp8_param_2,\n"
    "  .param .u64 awq_qknorm_rope_kv_write_fp8_param_3,\n"
    "  .param .u64 awq_qknorm_rope_kv_write_fp8_param_4,\n"
    "  .param .u64 awq_qknorm_rope_kv_write_fp8_param_5,\n"
    "  .param .u64 awq_qknorm_rope_kv_write_fp8_param_6,\n"
    "  .param .u64 awq_qknorm_rope_kv_write_fp8_param_7,\n"
    "  .param .u64 awq_qknorm_rope_kv_write_fp8_param_8,\n"
    "  .param .u64 awq_qknorm_rope_kv_write_fp8_param_9,\n"
    "  .param .u64 awq_qknorm_rope_kv_write_fp8_param_10,\n"
    "  .param .u32 awq_qknorm_rope_kv_write_fp8_param_11,\n"
    "  .param .u32 awq_qknorm_rope_kv_write_fp8_param_12,\n"
    "  .param .u32 awq_qknorm_rope_kv_write_fp8_param_13,\n"
    "  .param .u32 awq_qknorm_rope_kv_write_fp8_param_14,\n"
    "  .param .u32 awq_qknorm_rope_kv_write_fp8_param_15,\n"
    "  .param .u32 awq_qknorm_rope_kv_write_fp8_param_16,\n"
    "  .param .u32 awq_qknorm_rope_kv_write_fp8_param_17,\n"
    "  .param .f32 awq_qknorm_rope_kv_write_fp8_param_18\n"
    ")\n"
    ".maxntid 128, 1, 1\n"
    "{\n"
    "  .reg .pred   %p<66>;\n"
    "  .reg .b16   %rs<55>;\n"
    "  .reg .f32   %f<375>;\n"
    "  .reg .b32   %r<374>;\n"
    "  .reg .b64   %rd<139>;\n"
    "  ld.param.u64   %rd19, [awq_qknorm_rope_kv_write_fp8_param_0];\n"
    "  ld.param.u64   %rd28, [awq_qknorm_rope_kv_write_fp8_param_1];\n"
    "  ld.param.u64   %rd20, [awq_qknorm_rope_kv_write_fp8_param_2];\n"
    "  ld.param.u64   %rd21, [awq_qknorm_rope_kv_write_fp8_param_3];\n"
    "  ld.param.u64   %rd22, [awq_qknorm_rope_kv_write_fp8_param_4];\n"
    "  ld.param.u64   %rd23, [awq_qknorm_rope_kv_write_fp8_param_5];\n"
    "  ld.param.u64   %rd29, [awq_qknorm_rope_kv_write_fp8_param_6];\n"
    "  ld.param.u64   %rd24, [awq_qknorm_rope_kv_write_fp8_param_7];\n"
    "  ld.param.u64   %rd25, [awq_qknorm_rope_kv_write_fp8_param_8];\n"
    "  ld.param.u64   %rd26, [awq_qknorm_rope_kv_write_fp8_param_9];\n"
    "  ld.param.u64   %rd27, [awq_qknorm_rope_kv_write_fp8_param_10];\n"
    "  ld.param.u32   %r25, [awq_qknorm_rope_kv_write_fp8_param_11];\n"
    "  ld.param.u32   %r17, [awq_qknorm_rope_kv_write_fp8_param_12];\n"
    "  ld.param.u32   %r18, [awq_qknorm_rope_kv_write_fp8_param_13];\n"
    "  ld.param.u32   %r19, [awq_qknorm_rope_kv_write_fp8_param_14];\n"
    "  ld.param.u32   %r20, [awq_qknorm_rope_kv_write_fp8_param_15];\n"
    "  ld.param.u32   %r21, [awq_qknorm_rope_kv_write_fp8_param_16];\n"
    "  ld.param.u32   %r22, [awq_qknorm_rope_kv_write_fp8_param_17];\n"
    "  ld.param.f32   %f37, [awq_qknorm_rope_kv_write_fp8_param_18];\n"
    "  cvta.to.global.u64   %rd1, %rd29;\n"
    "  cvta.to.global.u64   %rd2, %rd28;\n"
    "  mov.u32 %r23, %tid.x;\n"
    "  and.b32    %r2, %r23, 31;\n"
    "  mov.u32 %r24, %ctaid.x;\n"
    "  mul.wide.u32   %rd30, %r24, 4;\n"
    "  shr.u32   %r26, %r23, 5;\n"
    "  cvt.u64.u32   %rd31, %r26;\n"
    "  add.s64   %rd3, %rd30, %rd31;\n"
    "  shl.b32   %r27, %r18, 1;\n"
    "  add.s32   %r28, %r27, %r17;\n"
    "  cvt.u64.u32   %rd4, %r28;\n"
    "  mul.wide.u32   %rd32, %r28, %r25;\n"
    "  setp.ge.u64   %p1, %rd3, %rd32;\n"
    "  @%p1 bra   $L__BB12_52;\n"
    "  and.b64    %rd33, %rd3, -4294967296;\n"
    "  setp.eq.s64   %p2, %rd33, 0;\n"
    "  @%p2 bra   $L__BB12_3;\n"
    "  div.u64   %rd138, %rd3, %rd4;\n"
    "  bra.uni   $L__BB12_4;\n"
    "$L__BB12_3:\n"
    "  cvt.u32.u64   %r29, %rd4;\n"
    "  cvt.u32.u64   %r30, %rd3;\n"
    "  div.u32   %r31, %r30, %r29;\n"
    "  cvt.u64.u32   %rd138, %r31;\n"
    "$L__BB12_4:\n"
    "  and.b64    %rd8, %rd138, 4294967295;\n"
    "  mul.lo.s64   %rd34, %rd8, %rd4;\n"
    "  sub.s64   %rd35, %rd3, %rd34;\n"
    "  cvt.u32.u64   %r3, %rd35;\n"
    "  and.b64    %rd9, %rd35, 4294967295;\n"
    "  add.s64   %rd36, %rd9, %rd34;\n"
    "  cvt.u64.u32   %rd10, %r19;\n"
    "  mul.lo.s64   %rd11, %rd36, %rd10;\n"
    "  setp.lt.u32   %p3, %r3, %r17;\n"
    "  @%p3 bra   $L__BB12_49;\n"
    "  bra.uni   $L__BB12_5;\n"
    "$L__BB12_49:\n"
    "  shr.u32   %r293, %r19, 1;\n"
    "  cvt.u64.u32   %rd102, %r17;\n"
    "  mul.lo.s64   %rd103, %rd8, %rd102;\n"
    "  add.s64   %rd104, %rd9, %rd103;\n"
    "  mul.lo.s64   %rd17, %rd104, %rd10;\n"
    "  cvt.u64.u32   %rd105, %r293;\n"
    "  mul.lo.s64   %rd18, %rd8, %rd105;\n"
    "  setp.eq.s32   %p65, %r19, 128;\n"
    "  @%p65 bra   $L__BB12_51;\n"
    "  bra.uni   $L__BB12_50;\n"
    "$L__BB12_51:\n"
    "  cvt.u64.u32   %rd122, %r2;\n"
    "  add.s64   %rd123, %rd11, %rd122;\n"
    "  cvta.to.global.u64   %rd124, %rd19;\n"
    "  shl.b64   %rd125, %rd123, 1;\n"
    "  add.s64   %rd126, %rd124, %rd125;\n"
    "  ld.global.nc.u16   %rs47, [%rd126];\n"
    "  mov.u32   %r349, 2;\n"
    "  cvt.u32.u16   %r360, %rs47;\n"
    "  shl.b32   %r327, %r360, 16;\n"
    "  mov.u32   %r334, 16;\n"
    "  mov.b32 %f315, %r327;\n"
    "  ld.global.nc.u16   %rs48, [%rd126+128];\n"
    "  cvt.u32.u16   %r361, %rs48;\n"
    "  shl.b32   %r328, %r361, 16;\n"
    "  mov.b32 %f316, %r328;\n"
    "  ld.global.nc.u16   %rs49, [%rd126+64];\n"
    "  cvt.u32.u16   %r362, %rs49;\n"
    "  shl.b32   %r329, %r362, 16;\n"
    "  mov.b32 %f317, %r329;\n"
    "  ld.global.nc.u16   %rs50, [%rd126+192];\n"
    "  cvt.u32.u16   %r363, %rs50;\n"
    "  shl.b32   %r330, %r363, 16;\n"
    "  mov.b32 %f318, %r330;\n"
    "  mul.f32   %f339, %f316, %f316;\n"
    "  fma.rn.f32   %f340, %f315, %f315, %f339;\n"
    "  fma.rn.f32   %f341, %f317, %f317, %f340;\n"
    "  fma.rn.f32   %f319, %f318, %f318, %f341;\n"
    "  mov.b32 %r331, %f319;\n"
    "  shfl.sync.bfly.b32 %r332, %r331, %r334, 31, -1;\n"
    "  mov.b32 %f320, %r332;\n"
    "  add.f32   %f321, %f319, %f320;\n"
    "  mov.b32 %r336, %f321;\n"
    "  mov.u32   %r339, 8;\n"
    "  shfl.sync.bfly.b32 %r337, %r336, %r339, 31, -1;\n"
    "  mov.b32 %f322, %r337;\n"
    "  add.f32   %f323, %f321, %f322;\n"
    "  mov.b32 %r341, %f323;\n"
    "  mov.u32   %r344, 4;\n"
    "  shfl.sync.bfly.b32 %r342, %r341, %r344, 31, -1;\n"
    "  mov.b32 %f324, %r342;\n"
    "  add.f32   %f325, %f323, %f324;\n"
    "  mov.b32 %r346, %f325;\n"
    "  shfl.sync.bfly.b32 %r347, %r346, %r349, 31, -1;\n"
    "  mov.b32 %f326, %r347;\n"
    "  add.f32   %f327, %f325, %f326;\n"
    "  mov.b32 %r351, %f327;\n"
    "  mov.u32   %r354, 1;\n"
    "  shfl.sync.bfly.b32 %r352, %r351, %r354, 31, -1;\n"
    "  mov.b32 %f328, %r352;\n"
    "  add.f32   %f342, %f327, %f328;\n"
    "  fma.rn.f32   %f330, %f342, 0f3C000000, %f37;\n"
    "  rsqrt.approx.f32 %f329, %f330;\n"
    "  mul.f32   %f343, %f315, %f329;\n"
    "  mul.wide.u32   %rd127, %r2, 2;\n"
    "  add.s64   %rd128, %rd2, %rd127;\n"
    "  ld.global.nc.u16   %rs51, [%rd128];\n"
    "  cvt.u32.u16   %r364, %rs51;\n"
    "  shl.b32   %r356, %r364, 16;\n"
    "  mov.b32 %f331, %r356;\n"
    "  mul.f32   %f344, %f343, %f331;\n"
    "  mul.f32   %f345, %f316, %f329;\n"
    "  ld.global.nc.u16   %rs52, [%rd128+128];\n"
    "  cvt.u32.u16   %r365, %rs52;\n"
    "  shl.b32   %r357, %r365, 16;\n"
    "  mov.b32 %f332, %r357;\n"
    "  mul.f32   %f346, %f345, %f332;\n"
    "  mul.f32   %f347, %f317, %f329;\n"
    "  ld.global.nc.u16   %rs53, [%rd128+64];\n"
    "  cvt.u32.u16   %r366, %rs53;\n"
    "  shl.b32   %r358, %r366, 16;\n"
    "  mov.b32 %f333, %r358;\n"
    "  mul.f32   %f348, %f347, %f333;\n"
    "  mul.f32   %f349, %f318, %f329;\n"
    "  ld.global.nc.u16   %rs54, [%rd128+192];\n"
    "  cvt.u32.u16   %r367, %rs54;\n"
    "  shl.b32   %r359, %r367, 16;\n"
    "  mov.b32 %f334, %r359;\n"
    "  mul.f32   %f350, %f349, %f334;\n"
    "  add.s64   %rd129, %rd18, %rd122;\n"
    "  cvta.to.global.u64   %rd130, %rd21;\n"
    "  shl.b64   %rd131, %rd129, 2;\n"
    "  add.s64   %rd132, %rd130, %rd131;\n"
    "  cvta.to.global.u64   %rd133, %rd22;\n"
    "  add.s64   %rd134, %rd133, %rd131;\n"
    "  ld.global.nc.f32   %f351, [%rd132+128];\n"
    "  ld.global.nc.f32   %f352, [%rd134+128];\n"
    "  ld.global.nc.f32   %f353, [%rd132];\n"
    "  mul.f32   %f354, %f344, %f353;\n"
    "  ld.global.nc.f32   %f355, [%rd134];\n"
    "  mul.f32   %f356, %f346, %f355;\n"
    "  sub.f32   %f335, %f354, %f356;\n"
    "  cvt.rn.bf16.f32 %rs43, %f335;\n"
    "  add.s64   %rd135, %rd17, %rd122;\n"
    "  shl.b64   %rd136, %rd135, 1;\n"
    "  add.s64   %rd137, %rd1, %rd136;\n"
    "  st.global.u16   [%rd137], %rs43;\n"
    "  mul.f32   %f357, %f344, %f355;\n"
    "  fma.rn.f32   %f336, %f346, %f353, %f357;\n"
    "  cvt.rn.bf16.f32 %rs44, %f336;\n"
    "  st.global.u16   [%rd137+128], %rs44;\n"
    "  mul.f32   %f358, %f348, %f351;\n"
    "  mul.f32   %f359, %f350, %f352;\n"
    "  sub.f32   %f337, %f358, %f359;\n"
    "  cvt.rn.bf16.f32 %rs45, %f337;\n"
    "  st.global.u16   [%rd137+64], %rs45;\n"
    "  mul.f32   %f360, %f348, %f352;\n"
    "  fma.rn.f32   %f338, %f350, %f351, %f360;\n"
    "  cvt.rn.bf16.f32 %rs46, %f338;\n"
    "  st.global.u16   [%rd137+192], %rs46;\n"
    "  bra.uni   $L__BB12_52;\n"
    "$L__BB12_5:\n"
    "  cvta.to.global.u64   %rd37, %rd23;\n"
    "  shl.b64   %rd38, %rd8, 2;\n"
    "  add.s64   %rd39, %rd37, %rd38;\n"
    "  ld.global.nc.u32   %r4, [%rd39];\n"
    "  setp.lt.s32   %p4, %r4, 0;\n"
    "  setp.ge.u32   %p5, %r4, %r21;\n"
    "  or.pred    %p6, %p4, %p5;\n"
    "  @%p6 bra   $L__BB12_52;\n"
    "  div.u32   %r32, %r4, %r20;\n"
    "  mul.lo.s32   %r33, %r32, %r20;\n"
    "  sub.s32   %r34, %r4, %r33;\n"
    "  add.s32   %r35, %r18, %r17;\n"
    "  setp.le.u32   %p7, %r35, %r3;\n"
    "  neg.s32   %r36, %r18;\n"
    "  selp.b32   %r37, %r36, 0, %p7;\n"
    "  sub.s32   %r38, %r3, %r17;\n"
    "  add.s32   %r39, %r38, %r37;\n"
    "  mul.wide.u32   %rd40, %r32, %r18;\n"
    "  cvt.u64.u32   %rd41, %r39;\n"
    "  add.s64   %rd42, %rd40, %rd41;\n"
    "  cvt.u64.u32   %rd43, %r20;\n"
    "  mul.lo.s64   %rd44, %rd42, %rd43;\n"
    "  cvt.u64.u32   %rd45, %r34;\n"
    "  add.s64   %rd46, %rd44, %rd45;\n"
    "  selp.b64   %rd47, %rd25, %rd24, %p7;\n"
    "  cvta.to.global.u64   %rd48, %rd47;\n"
    "  mul.lo.s64   %rd49, %rd46, %rd10;\n"
    "  add.s64   %rd12, %rd48, %rd49;\n"
    "  selp.b64   %rd50, %rd27, %rd26, %p7;\n"
    "  cvta.to.global.u64   %rd51, %rd50;\n"
    "  shl.b64   %rd52, %rd46, 1;\n"
    "  add.s64   %rd13, %rd51, %rd52;\n"
    "  shl.b64   %rd53, %rd46, 2;\n"
    "  add.s64   %rd14, %rd51, %rd53;\n"
    "  setp.eq.s32   %p8, %r19, 128;\n"
    "  @%p8 bra   $L__BB12_24;\n"
    "  bra.uni   $L__BB12_7;\n"
    "$L__BB12_24:\n"
    "  shl.b32   %r144, %r2, 2;\n"
    "  cvt.u64.u32   %rd78, %r144;\n"
    "  add.s64   %rd79, %rd11, %rd78;\n"
    "  cvta.to.global.u64   %rd80, %rd19;\n"
    "  shl.b64   %rd81, %rd79, 1;\n"
    "  add.s64   %rd16, %rd80, %rd81;\n"
    "  @%p7 bra   $L__BB12_26;\n"
    "  bra.uni   $L__BB12_25;\n"
    "$L__BB12_26:\n"
    "  ld.global.nc.u16   %rs31, [%rd16];\n"
    "  cvt.u32.u16   %r211, %rs31;\n"
    "  shl.b32   %r207, %r211, 16;\n"
    "  mov.b32 %f366, %r207;\n"
    "  ld.global.nc.u16   %rs32, [%rd16+2];\n"
    "  cvt.u32.u16   %r212, %rs32;\n"
    "  shl.b32   %r208, %r212, 16;\n"
    "  mov.b32 %f367, %r208;\n"
    "  ld.global.nc.u16   %rs33, [%rd16+4];\n"
    "  cvt.u32.u16   %r213, %rs33;\n"
    "  shl.b32   %r209, %r213, 16;\n"
    "  mov.b32 %f368, %r209;\n"
    "  ld.global.nc.u16   %rs34, [%rd16+6];\n"
    "  cvt.u32.u16   %r214, %rs34;\n"
    "  shl.b32   %r210, %r214, 16;\n"
    "  mov.b32 %f369, %r210;\n"
    "  bra.uni   $L__BB12_27;\n"
    "$L__BB12_50:\n"
    "  cvt.u64.u32   %rd106, %r2;\n"
    "  add.s64   %rd107, %rd11, %rd106;\n"
    "  cvta.to.global.u64   %rd108, %rd19;\n"
    "  shl.b64   %rd109, %rd107, 1;\n"
    "  add.s64   %rd110, %rd108, %rd109;\n"
    "  ld.global.nc.u16   %rs39, [%rd110];\n"
    "  mov.u32   %r314, 2;\n"
    "  cvt.u32.u16   %r323, %rs39;\n"
    "  shl.b32   %r294, %r323, 16;\n"
    "  mov.u32   %r299, 16;\n"
    "  mov.b32 %f286, %r294;\n"
    "  ld.global.nc.u16   %rs40, [%rd110+64];\n"
    "  cvt.u32.u16   %r324, %rs40;\n"
    "  shl.b32   %r295, %r324, 16;\n"
    "  mov.b32 %f287, %r295;\n"
    "  mul.f32   %f304, %f287, %f287;\n"
    "  fma.rn.f32   %f288, %f286, %f286, %f304;\n"
    "  mov.b32 %r296, %f288;\n"
    "  shfl.sync.bfly.b32 %r297, %r296, %r299, 31, -1;\n"
    "  mov.b32 %f289, %r297;\n"
    "  add.f32   %f290, %f288, %f289;\n"
    "  mov.b32 %r301, %f290;\n"
    "  mov.u32   %r304, 8;\n"
    "  shfl.sync.bfly.b32 %r302, %r301, %r304, 31, -1;\n"
    "  mov.b32 %f291, %r302;\n"
    "  add.f32   %f292, %f290, %f291;\n"
    "  mov.b32 %r306, %f292;\n"
    "  mov.u32   %r309, 4;\n"
    "  shfl.sync.bfly.b32 %r307, %r306, %r309, 31, -1;\n"
    "  mov.b32 %f293, %r307;\n"
    "  add.f32   %f294, %f292, %f293;\n"
    "  mov.b32 %r311, %f294;\n"
    "  shfl.sync.bfly.b32 %r312, %r311, %r314, 31, -1;\n"
    "  mov.b32 %f295, %r312;\n"
    "  add.f32   %f296, %f294, %f295;\n"
    "  mov.b32 %r316, %f296;\n"
    "  mov.u32   %r319, 1;\n"
    "  shfl.sync.bfly.b32 %r317, %r316, %r319, 31, -1;\n"
    "  mov.b32 %f297, %r317;\n"
    "  add.f32   %f305, %f296, %f297;\n"
    "  fma.rn.f32   %f299, %f305, 0f3C800000, %f37;\n"
    "  rsqrt.approx.f32 %f298, %f299;\n"
    "  mul.f32   %f306, %f286, %f298;\n"
    "  mul.wide.u32   %rd111, %r2, 2;\n"
    "  add.s64   %rd112, %rd2, %rd111;\n"
    "  ld.global.nc.u16   %rs41, [%rd112];\n"
    "  cvt.u32.u16   %r325, %rs41;\n"
    "  shl.b32   %r321, %r325, 16;\n"
    "  mov.b32 %f300, %r321;\n"
    "  mul.f32   %f307, %f306, %f300;\n"
    "  mul.f32   %f308, %f287, %f298;\n"
    "  ld.global.nc.u16   %rs42, [%rd112+64];\n"
    "  cvt.u32.u16   %r326, %rs42;\n"
    "  shl.b32   %r322, %r326, 16;\n"
    "  mov.b32 %f301, %r322;\n"
    "  mul.f32   %f309, %f308, %f301;\n"
    "  add.s64   %rd113, %rd18, %rd106;\n"
    "  cvta.to.global.u64   %rd114, %rd21;\n"
    "  shl.b64   %rd115, %rd113, 2;\n"
    "  add.s64   %rd116, %rd114, %rd115;\n"
    "  cvta.to.global.u64   %rd117, %rd22;\n"
    "  add.s64   %rd118, %rd117, %rd115;\n"
    "  ld.global.nc.f32   %f310, [%rd116];\n"
    "  mul.f32   %f311, %f307, %f310;\n"
    "  ld.global.nc.f32   %f312, [%rd118];\n"
    "  mul.f32   %f313, %f309, %f312;\n"
    "  sub.f32   %f302, %f311, %f313;\n"
    "  cvt.rn.bf16.f32 %rs37, %f302;\n"
    "  add.s64   %rd119, %rd17, %rd106;\n"
    "  shl.b64   %rd120, %rd119, 1;\n"
    "  add.s64   %rd121, %rd1, %rd120;\n"
    "  st.global.u16   [%rd121], %rs37;\n"
    "  mul.f32   %f314, %f307, %f312;\n"
    "  fma.rn.f32   %f303, %f309, %f310, %f314;\n"
    "  cvt.rn.bf16.f32 %rs38, %f303;\n"
    "  st.global.u16   [%rd121+64], %rs38;\n"
    "  bra.uni   $L__BB12_52;\n"
    "$L__BB12_7:\n"
    "  shl.b32   %r41, %r2, 1;\n"
    "  cvt.u64.u32   %rd54, %r41;\n"
    "  add.s64   %rd55, %rd11, %rd54;\n"
    "  cvta.to.global.u64   %rd56, %rd19;\n"
    "  shl.b64   %rd57, %rd55, 1;\n"
    "  add.s64   %rd15, %rd56, %rd57;\n"
    "  @%p7 bra   $L__BB12_9;\n"
    "  bra.uni   $L__BB12_8;\n"
    "$L__BB12_9:\n"
    "  ld.global.nc.u16   %rs11, [%rd15];\n"
    "  cvt.u32.u16   %r90, %rs11;\n"
    "  shl.b32   %r88, %r90, 16;\n"
    "  mov.b32 %f361, %r88;\n"
    "  ld.global.nc.u16   %rs12, [%rd15+2];\n"
    "  cvt.u32.u16   %r91, %rs12;\n"
    "  shl.b32   %r89, %r91, 16;\n"
    "  mov.b32 %f362, %r89;\n"
    "  bra.uni   $L__BB12_10;\n"
    "$L__BB12_25:\n"
    "  shl.b64   %rd82, %rd8, 6;\n"
    "  mov.u32   %r167, 2;\n"
    "  ld.global.nc.u16   %rs15, [%rd16];\n"
    "  cvt.u32.u16   %r187, %rs15;\n"
    "  shl.b32   %r145, %r187, 16;\n"
    "  mov.u32   %r152, 16;\n"
    "  mov.b32 %f134, %r145;\n"
    "  ld.global.nc.u16   %rs16, [%rd16+2];\n"
    "  cvt.u32.u16   %r188, %rs16;\n"
    "  shl.b32   %r146, %r188, 16;\n"
    "  mov.b32 %f135, %r146;\n"
    "  ld.global.nc.u16   %rs17, [%rd16+4];\n"
    "  cvt.u32.u16   %r189, %rs17;\n"
    "  shl.b32   %r147, %r189, 16;\n"
    "  mov.b32 %f136, %r147;\n"
    "  ld.global.nc.u16   %rs18, [%rd16+6];\n"
    "  cvt.u32.u16   %r190, %rs18;\n"
    "  shl.b32   %r148, %r190, 16;\n"
    "  mov.b32 %f137, %r148;\n"
    "  mul.f32   %f162, %f135, %f135;\n"
    "  fma.rn.f32   %f163, %f134, %f134, %f162;\n"
    "  fma.rn.f32   %f164, %f136, %f136, %f163;\n"
    "  fma.rn.f32   %f138, %f137, %f137, %f164;\n"
    "  mov.b32 %r149, %f138;\n"
    "  shfl.sync.bfly.b32 %r150, %r149, %r152, 31, -1;\n"
    "  mov.b32 %f139, %r150;\n"
    "  add.f32   %f140, %f138, %f139;\n"
    "  mov.b32 %r154, %f140;\n"
    "  mov.u32   %r157, 8;\n"
    "  shfl.sync.bfly.b32 %r155, %r154, %r157, 31, -1;\n"
    "  mov.b32 %f141, %r155;\n"
    "  add.f32   %f142, %f140, %f141;\n"
    "  mov.b32 %r159, %f142;\n"
    "  mov.u32   %r162, 4;\n"
    "  shfl.sync.bfly.b32 %r160, %r159, %r162, 31, -1;\n"
    "  mov.b32 %f143, %r160;\n"
    "  add.f32   %f144, %f142, %f143;\n"
    "  mov.b32 %r164, %f144;\n"
    "  shfl.sync.bfly.b32 %r165, %r164, %r167, 31, -1;\n"
    "  mov.b32 %f145, %r165;\n"
    "  add.f32   %f146, %f144, %f145;\n"
    "  mov.b32 %r169, %f146;\n"
    "  mov.u32   %r172, 1;\n"
    "  shfl.sync.bfly.b32 %r170, %r169, %r172, 31, -1;\n"
    "  mov.b32 %f147, %r170;\n"
    "  add.f32   %f165, %f146, %f147;\n"
    "  fma.rn.f32   %f149, %f165, 0f3C000000, %f37;\n"
    "  rsqrt.approx.f32 %f148, %f149;\n"
    "  setp.lt.u32   %p32, %r2, 16;\n"
    "  selp.b32   %r191, 64, -64, %p32;\n"
    "  add.s32   %r192, %r191, %r144;\n"
    "  mul.f32   %f166, %f134, %f148;\n"
    "  cvta.to.global.u64   %rd83, %rd20;\n"
    "  mul.wide.u32   %rd84, %r144, 2;\n"
    "  add.s64   %rd85, %rd83, %rd84;\n"
    "  ld.global.nc.u16   %rs19, [%rd85];\n"
    "  cvt.u32.u16   %r193, %rs19;\n"
    "  shl.b32   %r174, %r193, 16;\n"
    "  mov.b32 %f150, %r174;\n"
    "  mul.f32   %f167, %f166, %f150;\n"
    "  mul.f32   %f168, %f135, %f148;\n"
    "  ld.global.nc.u16   %rs20, [%rd85+2];\n"
    "  cvt.u32.u16   %r194, %rs20;\n"
    "  shl.b32   %r175, %r194, 16;\n"
    "  mov.b32 %f151, %r175;\n"
    "  mul.f32   %f169, %f168, %f151;\n"
    "  mul.f32   %f170, %f136, %f148;\n"
    "  ld.global.nc.u16   %rs21, [%rd85+4];\n"
    "  cvt.u32.u16   %r195, %rs21;\n"
    "  shl.b32   %r176, %r195, 16;\n"
    "  mov.b32 %f152, %r176;\n"
    "  mul.f32   %f171, %f170, %f152;\n"
    "  mul.f32   %f172, %f137, %f148;\n"
    "  ld.global.nc.u16   %rs22, [%rd85+6];\n"
    "  cvt.u32.u16   %r196, %rs22;\n"
    "  shl.b32   %r177, %r196, 16;\n"
    "  mov.b32 %f153, %r177;\n"
    "  mul.f32   %f173, %f172, %f153;\n"
    "  cvt.u64.u32   %rd86, %r192;\n"
    "  add.s64   %rd87, %rd11, %rd86;\n"
    "  shl.b64   %rd89, %rd87, 1;\n"
    "  add.s64   %rd90, %rd80, %rd89;\n"
    "  ld.global.nc.u16   %rs23, [%rd90];\n"
    "  cvt.u32.u16   %r197, %rs23;\n"
    "  shl.b32   %r178, %r197, 16;\n"
    "  mov.b32 %f154, %r178;\n"
    "  mul.f32   %f174, %f148, %f154;\n"
    "  mul.wide.u32   %rd91, %r192, 2;\n"
    "  add.s64   %rd92, %rd83, %rd91;\n"
    "  ld.global.nc.u16   %rs24, [%rd92];\n"
    "  cvt.u32.u16   %r198, %rs24;\n"
    "  shl.b32   %r179, %r198, 16;\n"
    "  mov.b32 %f155, %r179;\n"
    "  mul.f32   %f175, %f174, %f155;\n"
    "  ld.global.nc.u16   %rs25, [%rd90+2];\n"
    "  cvt.u32.u16   %r199, %rs25;\n"
    "  shl.b32   %r180, %r199, 16;\n"
    "  mov.b32 %f156, %r180;\n"
    "  mul.f32   %f176, %f148, %f156;\n"
    "  ld.global.nc.u16   %rs26, [%rd92+2];\n"
    "  cvt.u32.u16   %r200, %rs26;\n"
    "  shl.b32   %r181, %r200, 16;\n"
    "  mov.b32 %f157, %r181;\n"
    "  mul.f32   %f177, %f176, %f157;\n"
    "  ld.global.nc.u16   %rs27, [%rd90+4];\n"
    "  cvt.u32.u16   %r201, %rs27;\n"
    "  shl.b32   %r182, %r201, 16;\n"
    "  mov.b32 %f158, %r182;\n"
    "  mul.f32   %f178, %f148, %f158;\n"
    "  ld.global.nc.u16   %rs28, [%rd92+4];\n"
    "  cvt.u32.u16   %r202, %rs28;\n"
    "  shl.b32   %r183, %r202, 16;\n"
    "  mov.b32 %f159, %r183;\n"
    "  mul.f32   %f179, %f178, %f159;\n"
    "  ld.global.nc.u16   %rs29, [%rd90+6];\n"
    "  cvt.u32.u16   %r203, %rs29;\n"
    "  shl.b32   %r184, %r203, 16;\n"
    "  mov.b32 %f160, %r184;\n"
    "  mul.f32   %f180, %f148, %f160;\n"
    "  ld.global.nc.u16   %rs30, [%rd92+6];\n"
    "  cvt.u32.u16   %r204, %rs30;\n"
    "  shl.b32   %r185, %r204, 16;\n"
    "  mov.b32 %f161, %r185;\n"
    "  mul.f32   %f181, %f180, %f161;\n"
    "  shl.b32   %r205, %r23, 2;\n"
    "  and.b32    %r206, %r205, 60;\n"
    "  selp.f32   %f182, 0fBF800000, 0f3F800000, %p32;\n"
    "  cvt.u64.u32   %rd93, %r206;\n"
    "  or.b64    %rd94, %rd82, %rd93;\n"
    "  cvta.to.global.u64   %rd95, %rd21;\n"
    "  shl.b64   %rd96, %rd94, 2;\n"
    "  add.s64   %rd97, %rd95, %rd96;\n"
    "  ld.global.nc.f32   %f183, [%rd97];\n"
    "  mul.f32   %f184, %f182, %f175;\n"
    "  cvta.to.global.u64   %rd98, %rd22;\n"
    "  add.s64   %rd99, %rd98, %rd96;\n"
    "  ld.global.nc.f32   %f185, [%rd99];\n"
    "  mul.f32   %f186, %f184, %f185;\n"
    "  fma.rn.f32   %f366, %f167, %f183, %f186;\n"
    "  ld.global.nc.f32   %f187, [%rd97+4];\n"
    "  mul.f32   %f188, %f182, %f177;\n"
    "  ld.global.nc.f32   %f189, [%rd99+4];\n"
    "  mul.f32   %f190, %f188, %f189;\n"
    "  fma.rn.f32   %f367, %f169, %f187, %f190;\n"
    "  ld.global.nc.f32   %f191, [%rd97+8];\n"
    "  mul.f32   %f192, %f182, %f179;\n"
    "  ld.global.nc.f32   %f193, [%rd99+8];\n"
    "  mul.f32   %f194, %f192, %f193;\n"
    "  fma.rn.f32   %f368, %f171, %f191, %f194;\n"
    "  ld.global.nc.f32   %f195, [%rd97+12];\n"
    "  mul.f32   %f196, %f182, %f181;\n"
    "  ld.global.nc.f32   %f197, [%rd99+12];\n"
    "  mul.f32   %f198, %f196, %f197;\n"
    "  fma.rn.f32   %f369, %f173, %f195, %f198;\n"
    "$L__BB12_27:\n"
    "  abs.f32 %f203, %f366;\n"
    "  abs.f32 %f205, %f367;\n"
    "  max.NaN.f32 %f207, %f203, %f205;\n"
    "  abs.f32 %f210, %f368;\n"
    "  abs.f32 %f212, %f369;\n"
    "  max.NaN.f32 %f214, %f210, %f212;\n"
    "  max.NaN.f32 %f217, %f207, %f214;\n"
    "  mov.b32 %r215, %f217;\n"
    "  mov.u32   %r218, 16;\n"
    "  shfl.sync.bfly.b32 %r216, %r215, %r218, 31, -1;\n"
    "  mov.b32 %f221, %r216;\n"
    "  max.NaN.f32 %f222, %f217, %f221;\n"
    "  mov.b32 %r220, %f222;\n"
    "  mov.u32   %r223, 8;\n"
    "  shfl.sync.bfly.b32 %r221, %r220, %r223, 31, -1;\n"
    "  mov.b32 %f226, %r221;\n"
    "  max.NaN.f32 %f227, %f222, %f226;\n"
    "  mov.b32 %r225, %f227;\n"
    "  mov.u32   %r228, 4;\n"
    "  shfl.sync.bfly.b32 %r226, %r225, %r228, 31, -1;\n"
    "  mov.b32 %f231, %r226;\n"
    "  max.NaN.f32 %f232, %f227, %f231;\n"
    "  mov.b32 %r230, %f232;\n"
    "  mov.u32   %r233, 2;\n"
    "  shfl.sync.bfly.b32 %r231, %r230, %r233, 31, -1;\n"
    "  mov.b32 %f236, %r231;\n"
    "  max.NaN.f32 %f237, %f232, %f236;\n"
    "  mov.b32 %r235, %f237;\n"
    "  mov.u32   %r238, 1;\n"
    "  shfl.sync.bfly.b32 %r236, %r235, %r238, 31, -1;\n"
    "  mov.b32 %f241, %r236;\n"
    "  max.NaN.f32 %f242, %f237, %f241;\n"
    "  mov.f32   %f247, 0f43E00000;\n"
    "  div.rn.f32 %f370, %f242, %f247;\n"
    "  setp.eq.s32   %p33, %r22, 0;\n"
    "  @%p33 bra   $L__BB12_30;\n"
    "  setp.num.f32   %p34, %f370, %f370;\n"
    "  setp.gt.f32   %p35, %f370, 0f477FE000;\n"
    "  and.pred    %p36, %p34, %p35;\n"
    "  setp.lt.f32   %p37, %f370, 0f7F7FC99E;\n"
    "  and.pred    %p38, %p37, %p36;\n"
    "  selp.f32   %f248, 0f477FE000, %f370, %p38;\n"
    "  cvt.rn.f16.f32 %rs35, %f248;\n"
    "  cvt.f32.f16 %f370, %rs35;\n"
    "  setp.ne.s32   %p39, %r2, 0;\n"
    "  @%p39 bra   $L__BB12_32;\n"
    "  st.global.u16   [%rd13], %rs35;\n"
    "  bra.uni   $L__BB12_32;\n"
    "$L__BB12_8:\n"
    "  shl.b64   %rd58, %rd8, 5;\n"
    "  mov.u32   %r67, 1;\n"
    "  ld.global.nc.u16   %rs3, [%rd15];\n"
    "  mov.u32   %r62, 2;\n"
    "  cvt.u32.u16   %r76, %rs3;\n"
    "  shl.b32   %r42, %r76, 16;\n"
    "  mov.u32   %r47, 16;\n"
    "  mov.b32 %f38, %r42;\n"
    "  ld.global.nc.u16   %rs4, [%rd15+2];\n"
    "  cvt.u32.u16   %r77, %rs4;\n"
    "  shl.b32   %r43, %r77, 16;\n"
    "  mov.b32 %f39, %r43;\n"
    "  mul.f32   %f58, %f39, %f39;\n"
    "  fma.rn.f32   %f40, %f38, %f38, %f58;\n"
    "  mov.b32 %r44, %f40;\n"
    "  shfl.sync.bfly.b32 %r45, %r44, %r47, 31, -1;\n"
    "  mov.b32 %f41, %r45;\n"
    "  add.f32   %f42, %f40, %f41;\n"
    "  mov.b32 %r49, %f42;\n"
    "  mov.u32   %r52, 8;\n"
    "  shfl.sync.bfly.b32 %r50, %r49, %r52, 31, -1;\n"
    "  mov.b32 %f43, %r50;\n"
    "  add.f32   %f44, %f42, %f43;\n"
    "  mov.b32 %r54, %f44;\n"
    "  mov.u32   %r57, 4;\n"
    "  shfl.sync.bfly.b32 %r55, %r54, %r57, 31, -1;\n"
    "  mov.b32 %f45, %r55;\n"
    "  add.f32   %f46, %f44, %f45;\n"
    "  mov.b32 %r59, %f46;\n"
    "  shfl.sync.bfly.b32 %r60, %r59, %r62, 31, -1;\n"
    "  mov.b32 %f47, %r60;\n"
    "  add.f32   %f48, %f46, %f47;\n"
    "  mov.b32 %r64, %f48;\n"
    "  shfl.sync.bfly.b32 %r65, %r64, %r67, 31, -1;\n"
    "  mov.b32 %f49, %r65;\n"
    "  add.f32   %f59, %f48, %f49;\n"
    "  fma.rn.f32   %f51, %f59, 0f3C800000, %f37;\n"
    "  rsqrt.approx.f32 %f50, %f51;\n"
    "  setp.lt.u32   %p10, %r2, 16;\n"
    "  selp.b32   %r78, 32, -32, %p10;\n"
    "  add.s32   %r79, %r78, %r41;\n"
    "  mul.f32   %f60, %f38, %f50;\n"
    "  cvta.to.global.u64   %rd59, %rd20;\n"
    "  mul.wide.u32   %rd60, %r41, 2;\n"
    "  add.s64   %rd61, %rd59, %rd60;\n"
    "  ld.global.nc.u16   %rs5, [%rd61];\n"
    "  cvt.u32.u16   %r80, %rs5;\n"
    "  shl.b32   %r69, %r80, 16;\n"
    "  mov.b32 %f52, %r69;\n"
    "  mul.f32   %f61, %f60, %f52;\n"
    "  mul.f32   %f62, %f39, %f50;\n"
    "  ld.global.nc.u16   %rs6, [%rd61+2];\n"
    "  cvt.u32.u16   %r81, %rs6;\n"
    "  shl.b32   %r70, %r81, 16;\n"
    "  mov.b32 %f53, %r70;\n"
    "  mul.f32   %f63, %f62, %f53;\n"
    "  cvt.u64.u32   %rd62, %r79;\n"
    "  add.s64   %rd63, %rd11, %rd62;\n"
    "  shl.b64   %rd65, %rd63, 1;\n"
    "  add.s64   %rd66, %rd56, %rd65;\n"
    "  ld.global.nc.u16   %rs7, [%rd66];\n"
    "  cvt.u32.u16   %r82, %rs7;\n"
    "  shl.b32   %r71, %r82, 16;\n"
    "  mov.b32 %f54, %r71;\n"
    "  mul.f32   %f64, %f50, %f54;\n"
    "  mul.wide.u32   %rd67, %r79, 2;\n"
    "  add.s64   %rd68, %rd59, %rd67;\n"
    "  ld.global.nc.u16   %rs8, [%rd68];\n"
    "  cvt.u32.u16   %r83, %rs8;\n"
    "  shl.b32   %r72, %r83, 16;\n"
    "  mov.b32 %f55, %r72;\n"
    "  mul.f32   %f65, %f64, %f55;\n"
    "  ld.global.nc.u16   %rs9, [%rd66+2];\n"
    "  cvt.u32.u16   %r84, %rs9;\n"
    "  shl.b32   %r73, %r84, 16;\n"
    "  mov.b32 %f56, %r73;\n"
    "  mul.f32   %f66, %f50, %f56;\n"
    "  ld.global.nc.u16   %rs10, [%rd68+2];\n"
    "  cvt.u32.u16   %r85, %rs10;\n"
    "  shl.b32   %r74, %r85, 16;\n"
    "  mov.b32 %f57, %r74;\n"
    "  mul.f32   %f67, %f66, %f57;\n"
    "  shl.b32   %r86, %r23, 1;\n"
    "  and.b32    %r87, %r86, 30;\n"
    "  selp.f32   %f68, 0fBF800000, 0f3F800000, %p10;\n"
    "  cvt.u64.u32   %rd69, %r87;\n"
    "  or.b64    %rd70, %rd58, %rd69;\n"
    "  cvta.to.global.u64   %rd71, %rd21;\n"
    "  shl.b64   %rd72, %rd70, 2;\n"
    "  add.s64   %rd73, %rd71, %rd72;\n"
    "  ld.global.nc.f32   %f69, [%rd73];\n"
    "  mul.f32   %f70, %f68, %f65;\n"
    "  cvta.to.global.u64   %rd74, %rd22;\n"
    "  add.s64   %rd75, %rd74, %rd72;\n"
    "  ld.global.nc.f32   %f71, [%rd75];\n"
    "  mul.f32   %f72, %f70, %f71;\n"
    "  fma.rn.f32   %f361, %f61, %f69, %f72;\n"
    "  ld.global.nc.f32   %f73, [%rd73+4];\n"
    "  mul.f32   %f74, %f68, %f67;\n"
    "  ld.global.nc.f32   %f75, [%rd75+4];\n"
    "  mul.f32   %f76, %f74, %f75;\n"
    "  fma.rn.f32   %f362, %f63, %f73, %f76;\n"
    "$L__BB12_10:\n"
    "  abs.f32 %f79, %f361;\n"
    "  abs.f32 %f81, %f362;\n"
    "  max.NaN.f32 %f83, %f79, %f81;\n"
    "  mov.b32 %r92, %f83;\n"
    "  mov.u32   %r95, 16;\n"
    "  shfl.sync.bfly.b32 %r93, %r92, %r95, 31, -1;\n"
    "  mov.b32 %f87, %r93;\n"
    "  max.NaN.f32 %f88, %f83, %f87;\n"
    "  mov.b32 %r97, %f88;\n"
    "  mov.u32   %r100, 8;\n"
    "  shfl.sync.bfly.b32 %r98, %r97, %r100, 31, -1;\n"
    "  mov.b32 %f92, %r98;\n"
    "  max.NaN.f32 %f93, %f88, %f92;\n"
    "  mov.b32 %r102, %f93;\n"
    "  mov.u32   %r105, 4;\n"
    "  shfl.sync.bfly.b32 %r103, %r102, %r105, 31, -1;\n"
    "  mov.b32 %f97, %r103;\n"
    "  max.NaN.f32 %f98, %f93, %f97;\n"
    "  mov.b32 %r107, %f98;\n"
    "  mov.u32   %r110, 2;\n"
    "  shfl.sync.bfly.b32 %r108, %r107, %r110, 31, -1;\n"
    "  mov.b32 %f102, %r108;\n"
    "  max.NaN.f32 %f103, %f98, %f102;\n"
    "  mov.b32 %r112, %f103;\n"
    "  mov.u32   %r115, 1;\n"
    "  shfl.sync.bfly.b32 %r113, %r112, %r115, 31, -1;\n"
    "  mov.b32 %f107, %r113;\n"
    "  max.NaN.f32 %f108, %f103, %f107;\n"
    "  mov.f32   %f113, 0f43E00000;\n"
    "  div.rn.f32 %f363, %f108, %f113;\n"
    "  setp.eq.s32   %p11, %r22, 0;\n"
    "  @%p11 bra   $L__BB12_13;\n"
    "  setp.num.f32   %p12, %f363, %f363;\n"
    "  setp.gt.f32   %p13, %f363, 0f477FE000;\n"
    "  and.pred    %p14, %p12, %p13;\n"
    "  setp.lt.f32   %p15, %f363, 0f7F7FC99E;\n"
    "  and.pred    %p16, %p15, %p14;\n"
    "  selp.f32   %f114, 0f477FE000, %f363, %p16;\n"
    "  cvt.rn.f16.f32 %rs13, %f114;\n"
    "  cvt.f32.f16 %f363, %rs13;\n"
    "  setp.ne.s32   %p17, %r2, 0;\n"
    "  @%p17 bra   $L__BB12_15;\n"
    "  st.global.u16   [%rd13], %rs13;\n"
    "  bra.uni   $L__BB12_15;\n"
    "$L__BB12_30:\n"
    "  setp.ne.s32   %p40, %r2, 0;\n"
    "  @%p40 bra   $L__BB12_32;\n"
    "  st.global.f32   [%rd14], %f370;\n"
    "$L__BB12_32:\n"
    "  setp.nan.f32   %p41, %f366, %f366;\n"
    "  mov.u32   %r370, 127;\n"
    "  @%p41 bra   $L__BB12_36;\n"
    "  setp.leu.f32   %p42, %f370, 0f00000000;\n"
    "  mov.f32   %f371, 0f00000000;\n"
    "  @%p42 bra   $L__BB12_35;\n"
    "  div.rn.f32 %f371, %f366, %f370;\n"
    "$L__BB12_35:\n"
    "  setp.num.f32   %p43, %f371, %f371;\n"
    "  selp.f32   %f257, %f371, 0f00000000, %p43;\n"
    "  setp.lt.f32   %p44, %f257, 0fC3E00000;\n"
    "  selp.f32   %f258, 0fC3E00000, %f257, %p44;\n"
    "  setp.gt.f32   %p45, %f258, 0f43E00000;\n"
    "  selp.f32   %f254, 0f43E00000, %f258, %p45;\n"
    "  mov.b32 %r241, %f254;\n"
    "  shr.u32   %r244, %r241, 24;\n"
    "  and.b32    %r245, %r244, 128;\n"
    "  and.b32    %r242, %r241, 2147483647;\n"
    "  mov.b32 %f255, %r242;\n"
    "  mul.f32   %f256, %f255, 0f44000000;\n"
    "  cvt.rni.u32.f32 %r243, %f256;\n"
    "  shr.u32   %r246, %r241, 20;\n"
    "  and.b32    %r247, %r246, 1;\n"
    "  add.s32   %r248, %r242, %r247;\n"
    "  add.s32   %r249, %r248, -1006108673;\n"
    "  shr.u32   %r250, %r249, 20;\n"
    "  setp.lt.u32   %p46, %r242, 1015021568;\n"
    "  selp.b32   %r251, %r243, %r250, %p46;\n"
    "  or.b32    %r370, %r251, %r245;\n"
    "$L__BB12_36:\n"
    "  setp.nan.f32   %p47, %f367, %f367;\n"
    "  mov.u32   %r371, 32512;\n"
    "  @%p47 bra   $L__BB12_40;\n"
    "  setp.leu.f32   %p48, %f370, 0f00000000;\n"
    "  mov.f32   %f372, 0f00000000;\n"
    "  @%p48 bra   $L__BB12_39;\n"
    "  div.rn.f32 %f372, %f367, %f370;\n"
    "$L__BB12_39:\n"
    "  setp.num.f32   %p49, %f372, %f372;\n"
    "  selp.f32   %f266, %f372, 0f00000000, %p49;\n"
    "  setp.lt.f32   %p50, %f266, 0fC3E00000;\n"
    "  selp.f32   %f267, 0fC3E00000, %f266, %p50;\n"
    "  setp.gt.f32   %p51, %f267, 0f43E00000;\n"
    "  selp.f32   %f263, 0f43E00000, %f267, %p51;\n"
    "  mov.b32 %r253, %f263;\n"
    "  shr.u32   %r256, %r253, 24;\n"
    "  and.b32    %r257, %r256, 128;\n"
    "  and.b32    %r254, %r253, 2147483647;\n"
    "  mov.b32 %f264, %r254;\n"
    "  mul.f32   %f265, %f264, 0f44000000;\n"
    "  cvt.rni.u32.f32 %r255, %f265;\n"
    "  shr.u32   %r258, %r253, 20;\n"
    "  and.b32    %r259, %r258, 1;\n"
    "  add.s32   %r260, %r254, %r259;\n"
    "  add.s32   %r261, %r260, -1006108673;\n"
    "  shr.u32   %r262, %r261, 20;\n"
    "  setp.lt.u32   %p52, %r254, 1015021568;\n"
    "  selp.b32   %r263, %r255, %r262, %p52;\n"
    "  or.b32    %r264, %r263, %r257;\n"
    "  shl.b32   %r371, %r264, 8;\n"
    "$L__BB12_40:\n"
    "  setp.nan.f32   %p53, %f368, %f368;\n"
    "  mov.u32   %r372, 8323072;\n"
    "  @%p53 bra   $L__BB12_44;\n"
    "  setp.leu.f32   %p54, %f370, 0f00000000;\n"
    "  mov.f32   %f373, 0f00000000;\n"
    "  @%p54 bra   $L__BB12_43;\n"
    "  div.rn.f32 %f373, %f368, %f370;\n"
    "$L__BB12_43:\n"
    "  setp.num.f32   %p55, %f373, %f373;\n"
    "  selp.f32   %f275, %f373, 0f00000000, %p55;\n"
    "  setp.lt.f32   %p56, %f275, 0fC3E00000;\n"
    "  selp.f32   %f276, 0fC3E00000, %f275, %p56;\n"
    "  setp.gt.f32   %p57, %f276, 0f43E00000;\n"
    "  selp.f32   %f272, 0f43E00000, %f276, %p57;\n"
    "  mov.b32 %r266, %f272;\n"
    "  shr.u32   %r269, %r266, 24;\n"
    "  and.b32    %r270, %r269, 128;\n"
    "  and.b32    %r267, %r266, 2147483647;\n"
    "  mov.b32 %f273, %r267;\n"
    "  mul.f32   %f274, %f273, 0f44000000;\n"
    "  cvt.rni.u32.f32 %r268, %f274;\n"
    "  shr.u32   %r271, %r266, 20;\n"
    "  and.b32    %r272, %r271, 1;\n"
    "  add.s32   %r273, %r267, %r272;\n"
    "  add.s32   %r274, %r273, -1006108673;\n"
    "  shr.u32   %r275, %r274, 20;\n"
    "  setp.lt.u32   %p58, %r267, 1015021568;\n"
    "  selp.b32   %r276, %r268, %r275, %p58;\n"
    "  or.b32    %r277, %r276, %r270;\n"
    "  shl.b32   %r372, %r277, 16;\n"
    "$L__BB12_44:\n"
    "  setp.nan.f32   %p59, %f369, %f369;\n"
    "  mov.u32   %r373, 2130706432;\n"
    "  @%p59 bra   $L__BB12_48;\n"
    "  setp.leu.f32   %p60, %f370, 0f00000000;\n"
    "  mov.f32   %f374, 0f00000000;\n"
    "  @%p60 bra   $L__BB12_47;\n"
    "  div.rn.f32 %f374, %f369, %f370;\n"
    "$L__BB12_47:\n"
    "  setp.num.f32   %p61, %f374, %f374;\n"
    "  selp.f32   %f284, %f374, 0f00000000, %p61;\n"
    "  setp.lt.f32   %p62, %f284, 0fC3E00000;\n"
    "  selp.f32   %f285, 0fC3E00000, %f284, %p62;\n"
    "  setp.gt.f32   %p63, %f285, 0f43E00000;\n"
    "  selp.f32   %f281, 0f43E00000, %f285, %p63;\n"
    "  mov.b32 %r279, %f281;\n"
    "  and.b32    %r280, %r279, 2147483647;\n"
    "  mov.b32 %f282, %r280;\n"
    "  mul.f32   %f283, %f282, 0f44000000;\n"
    "  cvt.rni.u32.f32 %r281, %f283;\n"
    "  shr.u32   %r282, %r279, 20;\n"
    "  and.b32    %r283, %r282, 1;\n"
    "  add.s32   %r284, %r279, %r283;\n"
    "  add.s32   %r285, %r284, 67633151;\n"
    "  shr.u32   %r286, %r285, 20;\n"
    "  setp.lt.u32   %p64, %r280, 1015021568;\n"
    "  selp.b32   %r287, %r281, %r286, %p64;\n"
    "  shl.b32   %r288, %r287, 24;\n"
    "  and.b32    %r289, %r279, -2147483648;\n"
    "  or.b32    %r373, %r288, %r289;\n"
    "$L__BB12_48:\n"
    "  or.b32    %r290, %r371, %r370;\n"
    "  or.b32    %r291, %r290, %r372;\n"
    "  or.b32    %r292, %r291, %r373;\n"
    "  mul.wide.u32   %rd100, %r2, 4;\n"
    "  add.s64   %rd101, %rd12, %rd100;\n"
    "  st.global.u32   [%rd101], %r292;\n"
    "  bra.uni   $L__BB12_52;\n"
    "$L__BB12_13:\n"
    "  setp.ne.s32   %p18, %r2, 0;\n"
    "  @%p18 bra   $L__BB12_15;\n"
    "  st.global.f32   [%rd14], %f363;\n"
    "$L__BB12_15:\n"
    "  setp.nan.f32   %p19, %f361, %f361;\n"
    "  mov.u32   %r368, 127;\n"
    "  @%p19 bra   $L__BB12_19;\n"
    "  setp.leu.f32   %p20, %f363, 0f00000000;\n"
    "  mov.f32   %f364, 0f00000000;\n"
    "  @%p20 bra   $L__BB12_18;\n"
    "  div.rn.f32 %f364, %f361, %f363;\n"
    "$L__BB12_18:\n"
    "  setp.num.f32   %p21, %f364, %f364;\n"
    "  selp.f32   %f123, %f364, 0f00000000, %p21;\n"
    "  setp.lt.f32   %p22, %f123, 0fC3E00000;\n"
    "  selp.f32   %f124, 0fC3E00000, %f123, %p22;\n"
    "  setp.gt.f32   %p23, %f124, 0f43E00000;\n"
    "  selp.f32   %f120, 0f43E00000, %f124, %p23;\n"
    "  mov.b32 %r118, %f120;\n"
    "  shr.u32   %r121, %r118, 24;\n"
    "  and.b32    %r122, %r121, 128;\n"
    "  and.b32    %r119, %r118, 2147483647;\n"
    "  mov.b32 %f121, %r119;\n"
    "  mul.f32   %f122, %f121, 0f44000000;\n"
    "  cvt.rni.u32.f32 %r120, %f122;\n"
    "  shr.u32   %r123, %r118, 20;\n"
    "  and.b32    %r124, %r123, 1;\n"
    "  add.s32   %r125, %r119, %r124;\n"
    "  add.s32   %r126, %r125, -1006108673;\n"
    "  shr.u32   %r127, %r126, 20;\n"
    "  setp.lt.u32   %p24, %r119, 1015021568;\n"
    "  selp.b32   %r128, %r120, %r127, %p24;\n"
    "  or.b32    %r368, %r128, %r122;\n"
    "$L__BB12_19:\n"
    "  setp.nan.f32   %p25, %f362, %f362;\n"
    "  mov.u32   %r369, 32512;\n"
    "  @%p25 bra   $L__BB12_23;\n"
    "  setp.leu.f32   %p26, %f363, 0f00000000;\n"
    "  mov.f32   %f365, 0f00000000;\n"
    "  @%p26 bra   $L__BB12_22;\n"
    "  div.rn.f32 %f365, %f362, %f363;\n"
    "$L__BB12_22:\n"
    "  setp.num.f32   %p27, %f365, %f365;\n"
    "  selp.f32   %f132, %f365, 0f00000000, %p27;\n"
    "  setp.lt.f32   %p28, %f132, 0fC3E00000;\n"
    "  selp.f32   %f133, 0fC3E00000, %f132, %p28;\n"
    "  setp.gt.f32   %p29, %f133, 0f43E00000;\n"
    "  selp.f32   %f129, 0f43E00000, %f133, %p29;\n"
    "  mov.b32 %r130, %f129;\n"
    "  shr.u32   %r133, %r130, 24;\n"
    "  and.b32    %r134, %r133, 128;\n"
    "  and.b32    %r131, %r130, 2147483647;\n"
    "  mov.b32 %f130, %r131;\n"
    "  mul.f32   %f131, %f130, 0f44000000;\n"
    "  cvt.rni.u32.f32 %r132, %f131;\n"
    "  shr.u32   %r135, %r130, 20;\n"
    "  and.b32    %r136, %r135, 1;\n"
    "  add.s32   %r137, %r131, %r136;\n"
    "  add.s32   %r138, %r137, -1006108673;\n"
    "  shr.u32   %r139, %r138, 20;\n"
    "  setp.lt.u32   %p30, %r131, 1015021568;\n"
    "  selp.b32   %r140, %r132, %r139, %p30;\n"
    "  or.b32    %r141, %r140, %r134;\n"
    "  shl.b32   %r369, %r141, 8;\n"
    "$L__BB12_23:\n"
    "  or.b32    %r142, %r369, %r368;\n"
    "  mul.wide.u32   %rd76, %r2, 2;\n"
    "  add.s64   %rd77, %rd12, %rd76;\n"
    "  st.global.u16   [%rd77], %r142;\n"
    "$L__BB12_52:\n"
    "  ret;\n"
    "}\n";
/* END GENERATED RT_AWQ_PTX */

enum {
    RT_AWQ_FN_REPACK_AWQ_QW = 0,
    RT_AWQ_FN_REPACK_AWQ_SZ = 1,
    RT_AWQ_FN_REPACK_GPTQ_QW = 2,
    RT_AWQ_FN_REPACK_GPTQ_SZ = 3,
    RT_AWQ_FN_PERMUTE_X = 4,
    RT_AWQ_FN_DEQUANT = 5,
    RT_AWQ_FN_X_GSUM = 6,
    RT_AWQ_FN_GEMV_M1 = 7,
    RT_AWQ_FN_GEMM_M16 = 8,
    RT_AWQ_FN_GEMM_M32 = 9,
    RT_AWQ_FN_GEMM_M64 = 10,
    RT_AWQ_FN_GEMM_F32 = 11,
    RT_AWQ_FN_QKNORM_ROPE_FP8 = 12,
    RT_AWQ_NFNS = 13
};

static const char *const RT_AWQ_NAMES[RT_AWQ_NFNS] = {
    "awq_repack_qweight",
    "awq_repack_scales_zeros",
    "gptq_repack_qweight",
    "gptq_repack_scales_zeros",
    "awq_permute_x",
    "awq_w4_dequant",
    "awq_x_gsum_bf16",
    "awq_w4_gemv_m1",
    "awq_w4_gemm_m16",
    "awq_w4_gemm_m32",
    "awq_w4_gemm_m64",
    "awq_w4_gemm_f32",
    "awq_qknorm_rope_kv_write_fp8",
};

#define RT_AWQ_ERR(code, ...) do { strcpy(errcode, (code)); snprintf(errbuf, errsz, __VA_ARGS__); } while (0)

typedef struct {
    CUdeviceptr qw_buf;
    size_t qw_alloc;
    CUdeviceptr qz_buf;
    size_t qz_alloc;
    CUdeviceptr sc_buf;
    size_t sc_alloc;
    CUdeviceptr xperm_buf;
    size_t xperm_alloc;
    int pbuf;
} RtAwqScratch;

static RtAwqScratch g_awq_scratch;

static void rt_awq_trim_scratch(RtState *st) {
    if (!st || !st->is_cuda || !st->cu.loaded) return;
    if ((g_awq_scratch.qw_buf || g_awq_scratch.qz_buf || g_awq_scratch.sc_buf || g_awq_scratch.xperm_buf) && !st->poisoned) {
        (void)rt_cuda_sync(st);
    }
    if (g_awq_scratch.qw_buf) { rt_cuda_free_dev(st, g_awq_scratch.qw_buf, g_awq_scratch.qw_alloc); g_awq_scratch.qw_buf = 0; g_awq_scratch.qw_alloc = 0; }
    if (g_awq_scratch.qz_buf) { rt_cuda_free_dev(st, g_awq_scratch.qz_buf, g_awq_scratch.qz_alloc); g_awq_scratch.qz_buf = 0; g_awq_scratch.qz_alloc = 0; }
    if (g_awq_scratch.sc_buf) { rt_cuda_free_dev(st, g_awq_scratch.sc_buf, g_awq_scratch.sc_alloc); g_awq_scratch.sc_buf = 0; g_awq_scratch.sc_alloc = 0; }
    if (g_awq_scratch.xperm_buf) { rt_cuda_free_dev(st, g_awq_scratch.xperm_buf, g_awq_scratch.xperm_alloc); g_awq_scratch.xperm_buf = 0; g_awq_scratch.xperm_alloc = 0; }
}

static bool rt_awq_ensure_buf(RtState *st, CUdeviceptr *ptr, size_t *alloc, size_t need) {
    if (*ptr && *alloc >= need) return true;
    if (*ptr) {
        if (!st->poisoned) (void)rt_cuda_sync(st);
        rt_cuda_free_dev(st, *ptr, *alloc);
        *ptr = 0;
        *alloc = 0;
    }
    return rt_cuda_alloc_dev(st, need, ptr, alloc);
}

typedef struct {
    int fd;
    uint8_t *dst;
    uint64_t off;
    size_t len;
    bool ok;
} RtAwqPreadJob;

static void *rt_awq_pread_worker(void *arg) {
    RtAwqPreadJob *j = (RtAwqPreadJob *)arg;
    size_t got = 0;
    while (got < j->len) {
        ssize_t n = pread(j->fd, j->dst + got, j->len - got, (off_t)(j->off + got));
        if (n < 0) {
            if (errno == EINTR) continue;
            j->ok = false;
            return NULL;
        }
        if (n == 0) {
            j->ok = false;
            return NULL;
        }
        got += (size_t)n;
    }
    j->ok = true;
    return NULL;
}

static bool rt_awq_pread_parallel(int fd, uint8_t *dst, uint64_t off, size_t len) {
    if (len < (size_t)4 * 1024 * 1024) {
        RtAwqPreadJob j = {fd, dst, off, len, false};
        rt_awq_pread_worker(&j);
        return j.ok;
    }
    const int NT = 4;
    pthread_t th[4];
    bool started[4] = {false, false, false, false};
    RtAwqPreadJob jobs[4];
    size_t slice = (len + (size_t)NT - 1u) / (size_t)NT;
    int njobs = 0;
    for (int i = 0; i < NT; ++i) {
        size_t s0 = (size_t)i * slice;
        if (s0 >= len) break;
        size_t sl = (len - s0 < slice) ? (len - s0) : slice;
        jobs[i].fd = fd;
        jobs[i].dst = dst + s0;
        jobs[i].off = off + s0;
        jobs[i].len = sl;
        jobs[i].ok = false;
        njobs = i + 1;
        if (i > 0) {
            if (pthread_create(&th[i], NULL, rt_awq_pread_worker, &jobs[i]) == 0) started[i] = true;
            else rt_awq_pread_worker(&jobs[i]);
        }
    }
    rt_awq_pread_worker(&jobs[0]);
    bool ok = jobs[0].ok;
    for (int i = 1; i < njobs; ++i) {
        if (started[i]) pthread_join(th[i], NULL);
        ok = ok && jobs[i].ok;
    }
    return ok;
}

static bool rt_awq_pipe_upload(RtState *st, RtStState *s, const RtStShard *sh, uint64_t off, uint64_t nbytes,
                               CUdeviceptr dst, char *errcode, char *errbuf, size_t errsz) {
    if (!rt_st_check_size(sh, errcode, errbuf, errsz)) return false;
    if (off > sh->map_len || nbytes > sh->map_len - off) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "tensor range outside safetensors mapping");
        return false;
    }
    rt_st_pinned_init(st, s);
    if (!s->pinned[0]) return rt_st_upload(st, s, sh, off, nbytes, dst, NULL, errcode, errbuf, errsz);
    uint64_t done = 0;
    while (done < nbytes) {
        int b = g_awq_scratch.pbuf;
        size_t len = (size_t)((nbytes - done) < RT_ST_CHUNK ? (nbytes - done) : RT_ST_CHUNK);
        if (!rt_st_wait_buf(st, s, b)) {
            RT_AWQ_ERR("ERR_SESSION_POISONED", "staged upload event sync failed");
            return false;
        }
        bool copied = (sh->fd >= 0) ? rt_awq_pread_parallel(sh->fd, (uint8_t *)s->pinned[b], off + done, len)
                                    : rt_st_guarded_copy(s->pinned[b], sh->map + off + done, len);
        if (!copied) {
            RT_AWQ_ERR("ERR_IO", "safetensors file read failed during load");
            return false;
        }
        CUresult r = st->cu.cuMemcpyHtoDAsync_v2(dst + done, s->pinned[b], len, st->cu.stream);
        if (r == CUDA_SUCCESS) r = st->cu.cuEventRecord(s->ev[b], st->cu.stream);
        if (r != CUDA_SUCCESS) {
            st->poisoned = true;
            RT_AWQ_ERR("ERR_CUDA", "pipelined upload failed: %d", (int)r);
            return false;
        }
        s->ev_pending[b] = true;
        g_awq_scratch.pbuf = b ^ 1;
        done += len;
    }
    s->bytes_loaded += nbytes;
    return true;
}

static bool rt_awq_ensure_module(RtState *st, char *errcode, char *errbuf, size_t errsz) {
    if (st->cu.awq_mod) return true;
    if (st->cu.is_capturing) {
        RT_AWQ_ERR("ERR_CAPTURE", "AWQ kernels must be loaded before CUDA Graph capture (call AWQ_PREPARE)");
        return false;
    }
    CUmodule mod = NULL;
    CUresult r = st->cu.cuModuleLoadDataEx(&mod, RT_AWQ_PTX, 0, NULL, NULL);
    if (r != CUDA_SUCCESS) {
        RT_AWQ_ERR("ERR_CUDA", "AWQ module load failed (cuModuleLoadDataEx=%d)", (int)r);
        return false;
    }
    for (int i = 0; i < RT_AWQ_NFNS; ++i) {
        r = st->cu.cuModuleGetFunction(&st->cu.awq_fn[i], mod, RT_AWQ_NAMES[i]);
        if (r != CUDA_SUCCESS) {
            st->cu.cuModuleUnload(mod);
            memset(st->cu.awq_fn, 0, sizeof(st->cu.awq_fn));
            RT_AWQ_ERR("ERR_CUDA", "AWQ kernel %s lookup failed (%d)", RT_AWQ_NAMES[i], (int)r);
            return false;
        }
    }
    st->cu.awq_mod = mod;
    return true;
}

static int rt_awq_launch3(RtState *st, int fn, unsigned gx, unsigned gy, unsigned gz, unsigned bx,
                          void **params, char *errcode, char *errbuf, size_t errsz) {
    CUresult r = st->cu.cuLaunchKernel(st->cu.awq_fn[fn], gx, gy, gz, bx, 1, 1, 0, st->cu.stream, params, NULL);
    if (r != CUDA_SUCCESS) {
        RT_AWQ_ERR("ERR_CUDA", "%s launch failed (CUresult=%d)", RT_AWQ_NAMES[fn], (int)r);
        return -1;
    }
    st->cuda_launches++;
    return 1;
}

static uint32_t rt_awq_default_splits(RtState *st, uint32_t m, uint32_t n, uint32_t k) {
    if (m == 1u || m > 64u) return 1u;
    return rt_l3_default_splits(st, m, n, k);
}

static int rt_awq_scale_dt_code(RtDtype dt) {
    if (dt == DT_F32) return 0;
    if (dt == DT_BF16) return 1;
    if (dt == DT_F16) return 2;
    return -1;
}

static bool rt_awq_build_perm(const int32_t *g_idx, uint32_t K, uint32_t G,
                              int32_t *perm_out, bool *is_identity,
                              char *errcode, char *errbuf, size_t errsz) {
    uint32_t *counts = (uint32_t *)calloc((size_t)G, sizeof(uint32_t));
    if (!counts) {
        RT_AWQ_ERR("ERR_OOM", "GPTQ g_idx histogram allocation failed");
        return false;
    }
    bool ident = true;
    for (uint32_t k = 0; k < K; ++k) {
        int32_t g = g_idx[k];
        if (g < 0 || (uint32_t)g >= G) {
            free(counts);
            RT_AWQ_ERR("ERR_INVALID_ARG", "GPTQ g_idx[%u]=%d out of range [0, %u)", k, g, G);
            return false;
        }
        if ((uint32_t)g != (k >> 7)) ident = false;
        uint32_t pos = counts[(uint32_t)g]++;
        if (pos >= 128u) {
            free(counts);
            RT_AWQ_ERR("ERR_INVALID_ARG", "GPTQ g_idx group %d exceeds group_size=128", g);
            return false;
        }
        perm_out[(uint32_t)g * 128u + pos] = (int32_t)k;
    }
    for (uint32_t g = 0; g < G; ++g) {
        if (counts[g] != 128u) {
            uint32_t got = counts[g];
            free(counts);
            RT_AWQ_ERR("ERR_INVALID_ARG", "GPTQ g_idx group %u has %u elements (expected 128)", g, got);
            return false;
        }
    }
    free(counts);
    *is_identity = ident;
    return true;
}

/* AWQ_PLAN M N K -> "splits ws_elems sem_elems xgsum_elems" */
static int rt_awq_plan(RtState *st, char **a, char *payload, size_t psz,
                       char *errcode, char *errbuf, size_t errsz) {
    int M = 0, N = 0, K = 0;
    if (!rt_parse_int(a[0], &M) || !rt_parse_int(a[1], &N) || !rt_parse_int(a[2], &K) ||
        M < 1 || M > (1 << 20) || N < 8 || (N & 7) || K < 128 || (K & 127)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_PLAN expects M>=1 N(%%8) K(%%128)");
        return -1;
    }
    uint32_t m = (uint32_t)M, n = (uint32_t)N, k = (uint32_t)K;
    uint32_t sp = rt_awq_default_splits(st, m, n, k);
    uint64_t ctas = ((uint64_t)n + 127u) / 128u;
    uint64_t ztiles = (m > 64u) ? (((uint64_t)m + 63u) / 64u) : 1u;
    uint64_t ws_elems = 1u, sem_elems = ctas > 0u ? ctas : 1u;
    if (sp > 1u) {
        if (__builtin_mul_overflow((uint64_t)sp, (uint64_t)m, &ws_elems) ||
            __builtin_mul_overflow(ws_elems, (uint64_t)n, &ws_elems) ||
            __builtin_mul_overflow(ctas, ztiles, &sem_elems)) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_PLAN workspace overflow");
            return -1;
        }
    }
    uint64_t xgsum = 0u;
    if (__builtin_mul_overflow((uint64_t)m, (uint64_t)(k >> 7), &xgsum)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_PLAN xgsum overflow");
        return -1;
    }
    snprintf(payload, psz, "%u %" PRIu64 " %" PRIu64 " %" PRIu64, sp, ws_elems, sem_elems, xgsum);
    return 1;
}

/* AWQ_REPACK_AWQ qweight qzeros scales packed scales_out zeros_out N K group_size row_off */
static int rt_awq_repack_awq(RtState *st, char **a, char *errcode, char *errbuf, size_t errsz) {
    if (st->cu.is_capturing) {
        RT_AWQ_ERR("ERR_CAPTURE", "AWQ_REPACK_AWQ is not allowed during CUDA Graph capture");
        return -1;
    }
    RtSlot *qw, *qz, *sc, *pk, *so, *zo;
    int N = 0, K = 0, gsz = 0, roff = 0;
    if (!rt_parse_int(a[6], &N) || !rt_parse_int(a[7], &K) ||
        !rt_parse_int(a[8], &gsz) || !rt_parse_int(a[9], &roff) ||
        N < 8 || (N & 7) || K < 128 || (K & 127) || gsz != 128 || roff < 0 || (roff & 7) ||
        !rt_l3_slot(st, a[0], false, &qw) || !rt_l3_slot(st, a[1], false, &qz) || !rt_l3_slot(st, a[2], false, &sc) ||
        !rt_l3_slot(st, a[3], false, &pk) || !rt_l3_slot(st, a[4], false, &so) || !rt_l3_slot(st, a[5], false, &zo)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_REPACK_AWQ expects qw qz sc packed sc_out z_out N(%%8) K(%%128) g(128) row_off(%%8)");
        return -1;
    }
    int sdt = rt_awq_scale_dt_code(sc->dtype);
    uint32_t uN = (uint32_t)N, uK = (uint32_t)K, uG = uK >> 7, uRoff = (uint32_t)roff;
    uint64_t tot_n64 = (uint64_t)uRoff + (uint64_t)uN;
    uint64_t qw_need = 0, qz_need = 0, sc_need = 0, out_sc_need = 0;
    if (sdt < 0 || uG > 65535u || tot_n64 > (uint64_t)UINT32_MAX ||
        __builtin_mul_overflow((uint64_t)uK, (uint64_t)(uN >> 3), &qw_need) ||
        __builtin_mul_overflow((uint64_t)uG, (uint64_t)(uN >> 3), &qz_need) ||
        __builtin_mul_overflow((uint64_t)uG, (uint64_t)uN, &sc_need) ||
        __builtin_mul_overflow(tot_n64, (uint64_t)uG, &out_sc_need)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_REPACK_AWQ: invalid scale dtype or shape overflow");
        return -1;
    }
    uint64_t pk_need = rt_w4t_packed_words((uint32_t)tot_n64, uK);
    if (!((qw->dtype == DT_I32 || qw->dtype == DT_U32) && (uint64_t)qw->numel >= qw_need) ||
        !((qz->dtype == DT_I32 || qz->dtype == DT_U32) && (uint64_t)qz->numel >= qz_need) ||
        (uint64_t)sc->numel < sc_need ||
        !rt_l3_fits(pk, DT_U32, pk_need) || !rt_l3_fits(so, DT_F32, out_sc_need) || !rt_l3_fits(zo, DT_U8, out_sc_need) ||
        ((uint64_t)so->numel % uG) != 0 || (((uint64_t)pk->dev_ptr & 15ULL) != 0ULL)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_REPACK_AWQ: buffer dtype/size/alignment mismatch");
        return -1;
    }
    uint64_t ntot64 = (uint64_t)so->numel / (uint64_t)uG;
    if (ntot64 > (uint64_t)UINT32_MAX || (uint64_t)uRoff + (uint64_t)uN > ntot64) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_REPACK_AWQ: row_off+N exceeds destination N_tot");
        return -1;
    }
    uint32_t uNtot = (uint32_t)ntot64;
    const RtSlot *outs[] = {pk, so, zo};
    const RtSlot *ins[] = {qw, qz, sc};
    for (int i = 0; i < 3; ++i) {
        for (int j = i + 1; j < 3; ++j)
            if (rt_l3_overlap(outs[i], outs[j])) { RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_REPACK_AWQ: overlapping outputs"); return -1; }
        for (int j = 0; j < 3; ++j)
            if (rt_l3_overlap(outs[i], ins[j])) { RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_REPACK_AWQ: output overlaps input"); return -1; }
    }
    if (!rt_awq_ensure_module(st, errcode, errbuf, errsz)) return -1;
    CUdeviceptr pqw = qw->dev_ptr, pqz = qz->dev_ptr, psc = sc->dev_ptr;
    CUdeviceptr ppk = pk->dev_ptr, pso = so->dev_ptr, pzo = zo->dev_ptr;
    uint32_t usdt = (uint32_t)sdt;
    void *p1[] = {&pqw, &ppk, &uN, &uK, &uRoff};
    unsigned gx1 = (unsigned)(((uN >> 3) + 7u) >> 3);
    if (rt_awq_launch3(st, RT_AWQ_FN_REPACK_AWQ_QW, gx1, uG, 1u, 256u, p1, errcode, errbuf, errsz) < 0) return -1;
    void *p2[] = {&pqz, &psc, &usdt, &pso, &pzo, &uN, &uG, &uNtot, &uRoff};
    unsigned gx2 = (unsigned)((sc_need + 255u) / 256u);
    return rt_awq_launch3(st, RT_AWQ_FN_REPACK_AWQ_SZ, gx2, 1u, 1u, 256u, p2, errcode, errbuf, errsz);
}

/* AWQ_REPACK_GPTQ qweight qzeros scales g_idx|0 packed scales_out zeros_out perm_out|0 N K group_size zero_bias row_off */
static int rt_awq_repack_gptq(RtState *st, char **a, char *errcode, char *errbuf, size_t errsz) {
    if (st->cu.is_capturing) {
        RT_AWQ_ERR("ERR_CAPTURE", "AWQ_REPACK_GPTQ is not allowed during CUDA Graph capture");
        return -1;
    }
    RtSlot *qw, *qz, *sc, *gidx, *pk, *so, *zo, *pout;
    int N = 0, K = 0, gsz = 0, zbias = 0, roff = 0;
    if (!rt_parse_int(a[8], &N) || !rt_parse_int(a[9], &K) ||
        !rt_parse_int(a[10], &gsz) || !rt_parse_int(a[11], &zbias) || !rt_parse_int(a[12], &roff) ||
        N < 8 || (N & 7) || K < 128 || (K & 127) || gsz != 128 || (zbias != 0 && zbias != 1) || roff < 0 || (roff & 7) ||
        !rt_l3_slot(st, a[0], false, &qw) || !rt_l3_slot(st, a[1], false, &qz) || !rt_l3_slot(st, a[2], false, &sc) ||
        !rt_l3_slot(st, a[3], true, &gidx) || !rt_l3_slot(st, a[4], false, &pk) || !rt_l3_slot(st, a[5], false, &so) ||
        !rt_l3_slot(st, a[6], false, &zo) || !rt_l3_slot(st, a[7], true, &pout)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_REPACK_GPTQ expects qw qz sc g_idx|0 packed sc_out z_out perm_out|0 N(%%8) K(%%128) g(128) zbias(0|1) row_off(%%8)");
        return -1;
    }
    int sdt = rt_awq_scale_dt_code(sc->dtype);
    uint32_t uN = (uint32_t)N, uK = (uint32_t)K, uG = uK >> 7, uRoff = (uint32_t)roff, uZb = (uint32_t)zbias;
    uint64_t tot_n64 = (uint64_t)uRoff + (uint64_t)uN;
    uint64_t qw_need = 0, qz_need = 0, sc_need = 0, out_sc_need = 0;
    if (sdt < 0 || tot_n64 > (uint64_t)UINT32_MAX ||
        __builtin_mul_overflow((uint64_t)(uK >> 3), (uint64_t)uN, &qw_need) ||
        __builtin_mul_overflow((uint64_t)uG, (uint64_t)(uN >> 3), &qz_need) ||
        __builtin_mul_overflow((uint64_t)uG, (uint64_t)uN, &sc_need) ||
        __builtin_mul_overflow(tot_n64, (uint64_t)uG, &out_sc_need)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_REPACK_GPTQ: invalid scale dtype or shape overflow");
        return -1;
    }
    uint64_t pk_need = rt_w4t_packed_words((uint32_t)tot_n64, uK);
    if (!((qw->dtype == DT_I32 || qw->dtype == DT_U32) && (uint64_t)qw->numel >= qw_need) ||
        !((qz->dtype == DT_I32 || qz->dtype == DT_U32) && (uint64_t)qz->numel >= qz_need) ||
        (uint64_t)sc->numel < sc_need ||
        (gidx && !rt_l3_fits(gidx, DT_I32, uK)) ||
        (pout && !rt_l3_fits(pout, DT_I32, uK)) ||
        !rt_l3_fits(pk, DT_U32, pk_need) || !rt_l3_fits(so, DT_F32, out_sc_need) || !rt_l3_fits(zo, DT_U8, out_sc_need) ||
        ((uint64_t)so->numel % uG) != 0 || (((uint64_t)pk->dev_ptr & 15ULL) != 0ULL)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_REPACK_GPTQ: buffer dtype/size/alignment mismatch");
        return -1;
    }
    uint64_t ntot64 = (uint64_t)so->numel / (uint64_t)uG;
    if (ntot64 > (uint64_t)UINT32_MAX || (uint64_t)uRoff + (uint64_t)uN > ntot64) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_REPACK_GPTQ: row_off+N exceeds destination N_tot");
        return -1;
    }
    uint32_t uNtot = (uint32_t)ntot64;
    const RtSlot *outs[] = {pk, so, zo, pout};
    const RtSlot *ins[] = {qw, qz, sc, gidx};
    for (int i = 0; i < 4; ++i) {
        if (!outs[i]) continue;
        for (int j = i + 1; j < 4; ++j)
            if (outs[j] && rt_l3_overlap(outs[i], outs[j])) { RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_REPACK_GPTQ: overlapping outputs"); return -1; }
        for (int j = 0; j < 4; ++j)
            if (ins[j] && rt_l3_overlap(outs[i], ins[j])) { RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_REPACK_GPTQ: output overlaps input"); return -1; }
    }
    if (!rt_awq_ensure_module(st, errcode, errbuf, errsz)) return -1;

    CUdeviceptr perm_dev = 0, tmp_perm = 0;
    size_t tmp_perm_alloc = 0;
    if (gidx) {
        int32_t *h_gidx = (int32_t *)malloc((size_t)uK * sizeof(int32_t));
        int32_t *h_perm = (int32_t *)malloc((size_t)uK * sizeof(int32_t));
        if (!h_gidx || !h_perm) { free(h_gidx); free(h_perm); RT_AWQ_ERR("ERR_OOM", "GPTQ perm alloc"); return -1; }
        CUresult cr = st->cu.cuMemcpyDtoHAsync_v2(h_gidx, gidx->dev_ptr, (size_t)uK * 4u, st->cu.stream);
        if (cr == CUDA_SUCCESS) cr = rt_cuda_sync(st);
        if (cr != CUDA_SUCCESS) { free(h_gidx); free(h_perm); RT_AWQ_ERR("ERR_CUDA", "GPTQ g_idx readback failed"); return -1; }
        bool is_ident = false;
        bool ok = rt_awq_build_perm(h_gidx, uK, uG, h_perm, &is_ident, errcode, errbuf, errsz);
        free(h_gidx);
        if (!ok) { free(h_perm); return -1; }
        if (pout) {
            cr = st->cu.cuMemcpyHtoDAsync_v2(pout->dev_ptr, h_perm, (size_t)uK * 4u, st->cu.stream);
            if (cr == CUDA_SUCCESS) cr = rt_cuda_sync(st);
            if (cr != CUDA_SUCCESS) { free(h_perm); RT_AWQ_ERR("ERR_CUDA", "GPTQ perm upload failed"); return -1; }
            perm_dev = is_ident ? 0 : pout->dev_ptr;
        } else if (!is_ident) {
            if (!rt_cuda_alloc_dev(st, (size_t)uK * 4u, &tmp_perm, &tmp_perm_alloc)) {
                free(h_perm); RT_AWQ_ERR("ERR_OOM", "GPTQ temp perm alloc failed"); return -1;
            }
            cr = st->cu.cuMemcpyHtoDAsync_v2(tmp_perm, h_perm, (size_t)uK * 4u, st->cu.stream);
            if (cr == CUDA_SUCCESS) cr = rt_cuda_sync(st);
            if (cr != CUDA_SUCCESS) {
                rt_cuda_free_dev(st, tmp_perm, tmp_perm_alloc); free(h_perm);
                RT_AWQ_ERR("ERR_CUDA", "GPTQ temp perm upload failed"); return -1;
            }
            perm_dev = tmp_perm;
        }
        free(h_perm);
    } else if (pout) {
        int32_t *h_perm = (int32_t *)malloc((size_t)uK * sizeof(int32_t));
        if (!h_perm) { RT_AWQ_ERR("ERR_OOM", "GPTQ ident perm alloc"); return -1; }
        for (uint32_t k = 0; k < uK; ++k) h_perm[k] = (int32_t)k;
        CUresult cr = st->cu.cuMemcpyHtoDAsync_v2(pout->dev_ptr, h_perm, (size_t)uK * 4u, st->cu.stream);
        if (cr == CUDA_SUCCESS) cr = rt_cuda_sync(st);
        free(h_perm);
        if (cr != CUDA_SUCCESS) { RT_AWQ_ERR("ERR_CUDA", "GPTQ ident perm upload failed"); return -1; }
    }

    CUdeviceptr pqw = qw->dev_ptr, pqz = qz->dev_ptr, psc = sc->dev_ptr;
    CUdeviceptr ppk = pk->dev_ptr, pso = so->dev_ptr, pzo = zo->dev_ptr;
    uint32_t usdt = (uint32_t)sdt;
    void *p1[] = {&pqw, &perm_dev, &ppk, &uN, &uK, &uRoff};
    unsigned gx1 = (unsigned)(((uint64_t)(uN >> 3) * (uint64_t)uG + 7u) / 8u);
    int rc = rt_awq_launch3(st, RT_AWQ_FN_REPACK_GPTQ_QW, gx1, 1u, 1u, 256u, p1, errcode, errbuf, errsz);
    if (rc > 0) {
        void *p2[] = {&pqz, &psc, &usdt, &pso, &pzo, &uN, &uG, &uZb, &uNtot, &uRoff};
        unsigned gx2 = (unsigned)((sc_need + 255u) / 256u);
        rc = rt_awq_launch3(st, RT_AWQ_FN_REPACK_GPTQ_SZ, gx2, 1u, 1u, 256u, p2, errcode, errbuf, errsz);
    }
    if (tmp_perm) {
        (void)rt_cuda_sync(st);
        rt_cuda_free_dev(st, tmp_perm, tmp_perm_alloc);
    }
    return rc;
}

/* Streaming multi-projection AWQ/GPTQ loader from open safetensors fid (zero CPU dequant!). */
static int rt_awq_load_safetensors(RtState *st, bool is_gptq, char **a, int nargs,
                                   char *errcode, char *errbuf, size_t errsz) {
    if (st->cu.is_capturing) {
        RT_AWQ_ERR("ERR_CAPTURE", "AWQ_LOAD_SAFETENSORS is not allowed during CUDA Graph capture");
        return -1;
    }
    if (!rt_st_cuda_ok(st) || !rt_w4t_supported(st)) {
        RT_AWQ_ERR("ERR_UNSUPPORTED", "AWQ_LOAD_SAFETENSORS requires an sm_80+ CUDA device");
        return -1;
    }
    RtStState *s = rt_st_state(st);
    RtStFile *f = s ? rt_st_file(s, a[0]) : NULL;
    RtSlot *pk = NULL, *so = NULL, *zo = NULL, *pout = NULL;
    int gsz = 0, zbias = 0;
    int pfx_start = is_gptq ? 7 : 5;
    if (!f || nargs <= pfx_start || nargs - pfx_start > 8 ||
        !rt_l3_slot(st, a[1], false, &pk) || !rt_l3_slot(st, a[2], false, &so) || !rt_l3_slot(st, a[3], false, &zo)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS: invalid fid/destinations/prefix count");
        return -1;
    }
    if (is_gptq) {
        if (!rt_l3_slot(st, a[4], true, &pout) || !rt_parse_int(a[5], &gsz) || !rt_parse_int(a[6], &zbias) ||
            gsz != 128 || (zbias != 0 && zbias != 1)) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS_GPTQ expects fid pk so zo perm|0 128 zbias(0|1) prefix...");
            return -1;
        }
    } else {
        if (!rt_parse_int(a[4], &gsz) || gsz != 128) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS_AWQ expects fid pk so zo 128 prefix...");
            return -1;
        }
    }
    if (rt_l3_overlap(pk, so) || rt_l3_overlap(pk, zo) || rt_l3_overlap(so, zo) ||
        (pout && (rt_l3_overlap(pout, pk) || rt_l3_overlap(pout, so) || rt_l3_overlap(pout, zo))) ||
        (((uint64_t)pk->dev_ptr & 15ULL) != 0ULL)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS: overlapping or misaligned destination slots");
        return -1;
    }
    if (!rt_awq_ensure_module(st, errcode, errbuf, errsz)) return -1;

    int np = nargs - pfx_start;
    int iw[8], iz[8], isc[8], igi[8];
    uint32_t ns[8];
    uint32_t K = 0, G = 0;
    uint64_t tot_n64 = 0;
    size_t max_qw_b = 0, max_qz_b = 0, max_sc_b = 0;
    char tname[512];
    for (int i = 0; i < np; ++i) {
        const char *pfx = a[pfx_start + i];
        int n1 = snprintf(tname, sizeof(tname), "%s.qweight", pfx);
        if (n1 < 0 || (size_t)n1 >= sizeof(tname)) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS: tensor prefix too long");
            return -1;
        }
        iw[i] = rt_st_lookup(f, tname);
        (void)snprintf(tname, sizeof(tname), "%s.qzeros", pfx);
        iz[i] = rt_st_lookup(f, tname);
        (void)snprintf(tname, sizeof(tname), "%s.scales", pfx);
        isc[i] = rt_st_lookup(f, tname);
        igi[i] = -1;
        if (is_gptq) {
            (void)snprintf(tname, sizeof(tname), "%s.g_idx", pfx);
            igi[i] = rt_st_lookup(f, tname);
        }
        if (iw[i] < 0 || iz[i] < 0 || isc[i] < 0) {
            RT_AWQ_ERR("ERR_NOT_FOUND", "AWQ_LOAD_SAFETENSORS: missing qweight/qzeros/scales for %s", pfx);
            return -1;
        }
        const RtStTensor *tw = &f->tensors[iw[i]];
        const RtStTensor *tz = &f->tensors[iz[i]];
        const RtStTensor *ts = &f->tensors[isc[i]];
        int rtw = rt_st_dtypes[tw->dtype].rt, rtz = rt_st_dtypes[tz->dtype].rt, rts = rt_st_dtypes[ts->dtype].rt;
        if (tw->rank != 2 || tz->rank != 2 || ts->rank != 2 ||
            (rtw != DT_I32 && rtw != DT_U32) || (rtz != DT_I32 && rtz != DT_U32) ||
            rts < 0 || rt_awq_scale_dt_code((RtDtype)rts) < 0) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS: bad rank/dtype for %s", pfx);
            return -1;
        }
        uint64_t ki = is_gptq ? (tw->shape[0] * 8u) : tw->shape[0];
        uint64_t ni = is_gptq ? tw->shape[1] : (tw->shape[1] * 8u);
        if (ki < 128u || (ki & 127u) || ni < 8u || (ni & 7u) || ki > (uint64_t)UINT32_MAX || ni > (uint64_t)UINT32_MAX) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS: bad shape for %s", pfx);
            return -1;
        }
        uint64_t gi = ki >> 7;
        if (tz->shape[0] != gi || tz->shape[1] != (ni >> 3) || ts->shape[0] != gi || ts->shape[1] != ni) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS: qzeros/scales shape mismatch for %s", pfx);
            return -1;
        }
        if (i == 0) { K = (uint32_t)ki; G = (uint32_t)gi; }
        else if ((uint32_t)ki != K) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS: mismatched K across fused projections");
            return -1;
        }
        ns[i] = (uint32_t)ni;
        tot_n64 += ni;
        size_t w_b = (size_t)(tw->end - tw->begin);
        size_t z_b = (size_t)(tz->end - tz->begin);
        size_t s_b = (size_t)(ts->end - ts->begin);
        if (w_b > max_qw_b) max_qw_b = w_b;
        if (z_b > max_qz_b) max_qz_b = z_b;
        if (s_b > max_sc_b) max_sc_b = s_b;
    }
    uint64_t out_sc_need = 0;
    if (tot_n64 > (uint64_t)UINT32_MAX || __builtin_mul_overflow(tot_n64, (uint64_t)G, &out_sc_need)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS: total shape overflow");
        return -1;
    }
    uint32_t uNtot = (uint32_t)tot_n64;
    uint64_t pk_need = rt_w4t_packed_words(uNtot, K);
    if (!rt_l3_fits(pk, DT_U32, pk_need) || !rt_l3_fits(so, DT_F32, out_sc_need) || !rt_l3_fits(zo, DT_U8, out_sc_need) ||
        (pout && !rt_l3_fits(pout, DT_I32, K))) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS: destination buffer too small or wrong dtype");
        return -1;
    }
    if (!rt_awq_ensure_buf(st, &g_awq_scratch.qw_buf, &g_awq_scratch.qw_alloc, max_qw_b) ||
        !rt_awq_ensure_buf(st, &g_awq_scratch.qz_buf, &g_awq_scratch.qz_alloc, max_qz_b) ||
        !rt_awq_ensure_buf(st, &g_awq_scratch.sc_buf, &g_awq_scratch.sc_alloc, max_sc_b)) {
        RT_AWQ_ERR("ERR_OOM", "AWQ_LOAD_SAFETENSORS: scratch device buffer allocation failed");
        return -1;
    }

    uint32_t row_off = 0;
    CUdeviceptr ppk = pk->dev_ptr, pso = so->dev_ptr, pzo = zo->dev_ptr;
    for (int i = 0; i < np; ++i) {
        const RtStTensor *tw = &f->tensors[iw[i]];
        const RtStTensor *tz = &f->tensors[iz[i]];
        const RtStTensor *ts = &f->tensors[isc[i]];
        const RtStShard *shw = &f->shards[tw->shard];
        const RtStShard *shz = &f->shards[tz->shard];
        const RtStShard *shs = &f->shards[ts->shard];
        if (!rt_awq_pipe_upload(st, s, shw, shw->data_off + tw->begin, tw->end - tw->begin, g_awq_scratch.qw_buf, errcode, errbuf, errsz) ||
            !rt_awq_pipe_upload(st, s, shz, shz->data_off + tz->begin, tz->end - tz->begin, g_awq_scratch.qz_buf, errcode, errbuf, errsz) ||
            !rt_awq_pipe_upload(st, s, shs, shs->data_off + ts->begin, ts->end - ts->begin, g_awq_scratch.sc_buf, errcode, errbuf, errsz)) {
            return -1;
        }
        uint32_t uN = ns[i];
        uint32_t usdt = (uint32_t)rt_awq_scale_dt_code((RtDtype)rt_st_dtypes[ts->dtype].rt);
        if (!is_gptq) {
            void *p1[] = {&g_awq_scratch.qw_buf, &ppk, &uN, &K, &row_off};
            unsigned gx1 = (unsigned)(((uN >> 3) + 7u) >> 3);
            if (rt_awq_launch3(st, RT_AWQ_FN_REPACK_AWQ_QW, gx1, G, 1u, 256u, p1, errcode, errbuf, errsz) < 0) return -1;
            void *p2[] = {&g_awq_scratch.qz_buf, &g_awq_scratch.sc_buf, &usdt, &pso, &pzo, &uN, &G, &uNtot, &row_off};
            unsigned gx2 = (unsigned)(((uint64_t)uN * (uint64_t)G + 255u) / 256u);
            if (rt_awq_launch3(st, RT_AWQ_FN_REPACK_AWQ_SZ, gx2, 1u, 1u, 256u, p2, errcode, errbuf, errsz) < 0) return -1;
        } else {
            CUdeviceptr perm_dev = 0;
            if (igi[i] >= 0) {
                const RtStTensor *tg = &f->tensors[igi[i]];
                if (tg->rank != 1 || tg->shape[0] != K || rt_st_dtypes[tg->dtype].rt != DT_I32) {
                    RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS_GPTQ: bad g_idx shape/dtype");
                    return -1;
                }
                const RtStShard *shg = &f->shards[tg->shard];
                int32_t *h_gidx = (int32_t *)malloc((size_t)K * 4u);
                int32_t *h_perm = (int32_t *)malloc((size_t)K * 4u);
                if (!h_gidx || !h_perm) { free(h_gidx); free(h_perm); RT_AWQ_ERR("ERR_OOM", "GPTQ g_idx host alloc"); return -1; }
                bool ok_rd = rt_st_upload(st, s, shg, shg->data_off + tg->begin, tg->end - tg->begin, 0, h_gidx, errcode, errbuf, errsz);
                bool is_ident = false;
                if (ok_rd) ok_rd = rt_awq_build_perm(h_gidx, K, G, h_perm, &is_ident, errcode, errbuf, errsz);
                free(h_gidx);
                if (!ok_rd) { free(h_perm); return -1; }
                if (!is_ident) {
                    if (!pout) {
                        free(h_perm);
                        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS_GPTQ: non-identity g_idx requires perm_out slot");
                        return -1;
                    }
                    CUresult cr = st->cu.cuMemcpyHtoDAsync_v2(pout->dev_ptr, h_perm, (size_t)K * 4u, st->cu.stream);
                    if (cr == CUDA_SUCCESS) cr = rt_cuda_sync(st);
                    if (cr != CUDA_SUCCESS) { free(h_perm); RT_AWQ_ERR("ERR_CUDA", "GPTQ perm upload failed"); return -1; }
                    perm_dev = pout->dev_ptr;
                } else if (pout) {
                    CUresult cr = st->cu.cuMemcpyHtoDAsync_v2(pout->dev_ptr, h_perm, (size_t)K * 4u, st->cu.stream);
                    if (cr == CUDA_SUCCESS) cr = rt_cuda_sync(st);
                    if (cr != CUDA_SUCCESS) { free(h_perm); RT_AWQ_ERR("ERR_CUDA", "GPTQ ident perm upload failed"); return -1; }
                }
                free(h_perm);
            }
            uint32_t uZb = (uint32_t)zbias;
            void *p1[] = {&g_awq_scratch.qw_buf, &perm_dev, &ppk, &uN, &K, &row_off};
            unsigned gx1 = (unsigned)(((uint64_t)(uN >> 3) * (uint64_t)G + 7u) / 8u);
            if (rt_awq_launch3(st, RT_AWQ_FN_REPACK_GPTQ_QW, gx1, 1u, 1u, 256u, p1, errcode, errbuf, errsz) < 0) return -1;
            void *p2[] = {&g_awq_scratch.qz_buf, &g_awq_scratch.sc_buf, &usdt, &pso, &pzo, &uN, &G, &uZb, &uNtot, &row_off};
            unsigned gx2 = (unsigned)(((uint64_t)uN * (uint64_t)G + 255u) / 256u);
            if (rt_awq_launch3(st, RT_AWQ_FN_REPACK_GPTQ_SZ, gx2, 1u, 1u, 256u, p2, errcode, errbuf, errsz) < 0) return -1;
        }
        row_off += uN;
        s->tensors_loaded += 3u;
    }
    return 1;
}

/* AWQ_W4_GEMM x packed scales zeros perm|0 residual|0 out ws|0 sem|0 xgsum M N K splits */
/* Parses "handle" or "handle+elem_off" for row-sliced AWQ_W4_GEMM calls (zero-copy micro-batching). */
static bool rt_awq_slot_off(RtState *st, const char *tok, bool optional, RtSlot **out, uint64_t *off_elems) {
    *out = NULL;
    *off_elems = 0;
    const char *plus = strchr(tok, '+');
    if (!plus) return rt_l3_slot(st, tok, optional, out);
    char hbuf[32];
    size_t hlen = (size_t)(plus - tok);
    if (hlen == 0 || hlen >= sizeof(hbuf)) return false;
    memcpy(hbuf, tok, hlen);
    hbuf[hlen] = '\0';
    uint64_t h = 0, off = 0;
    if (!rt_parse_u64(hbuf, &h) || h == 0 || !rt_parse_u64(plus + 1, &off)) return false;
    RtSlot *s = rt_lookup_handle(st, h);
    if (!s || !s->is_cuda || !s->dev_ptr || off > (uint64_t)s->numel) return false;
    *out = s;
    *off_elems = off;
    return true;
}

static bool rt_awq_range_overlap(CUdeviceptr a0, uint64_t an, CUdeviceptr b0, uint64_t bn) {
    if (an == 0u || bn == 0u) return false;
    if (a0 <= b0) return (uint64_t)(b0 - a0) < an;
    return (uint64_t)(a0 - b0) < bn;
}

static int rt_awq_w4_gemm(RtState *st, char **a, char *errcode, char *errbuf, size_t errsz) {
    RtSlot *x, *pk, *sc, *zr, *perm, *res, *out, *ws, *sem, *xgsum;
    uint64_t x_off = 0, res_off = 0, out_off = 0;
    int M = 0, N = 0, K = 0, sp = 0;
    if (!rt_parse_int(a[10], &M) || !rt_parse_int(a[11], &N) ||
        !rt_parse_int(a[12], &K) || !rt_parse_int(a[13], &sp) ||
        M < 1 || M > (1 << 20) || N < 8 || (N & 7) || K < 128 || (K & 127) || sp < 0 || sp > (K / 128) || sp > 65535) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_W4_GEMM expects x pk sc zr perm|0 res|0 out ws|0 sem|0 xgsum|0 M N(%%8) K(%%128) splits");
        return -1;
    }
    bool sem_dirty0 = g_rt_l3_sem_dirty;
    if (!rt_awq_slot_off(st, a[0], false, &x, &x_off) || !rt_l3_slot(st, a[1], false, &pk) ||
        !rt_l3_slot(st, a[2], false, &sc) || !rt_l3_slot(st, a[3], false, &zr) ||
        !rt_l3_slot(st, a[4], true, &perm) || !rt_awq_slot_off(st, a[5], true, &res, &res_off) ||
        !rt_awq_slot_off(st, a[6], false, &out, &out_off) || !rt_l3_slot(st, a[7], true, &ws) ||
        !rt_l3_slot(st, a[8], true, &sem) || !rt_l3_slot(st, a[9], true, &xgsum)) {
        RT_AWQ_ERR("ERR_STALE_HANDLE", "AWQ_W4_GEMM: invalid handle");
        return -1;
    }
    if (sem && sem == g_rt_l3_sem_slot && x != sem && pk != sem && sc != sem && zr != sem &&
        perm != sem && res != sem && out != sem && ws != sem && xgsum != sem) {
        g_rt_l3_sem_dirty = sem_dirty0;
    }
    uint32_t m = (uint32_t)M, n = (uint32_t)N, k = (uint32_t)K, g = k >> 7;
    bool in_f32 = (x->dtype == DT_F32);
    bool out_f32 = (out->dtype == DT_F32);
    uint64_t mk = 0, mn = 0, ng = 0, mg = 0;
    if ((!in_f32 && x->dtype != DT_BF16) || (!out_f32 && out->dtype != DT_BF16) ||
        __builtin_mul_overflow((uint64_t)m, (uint64_t)k, &mk) ||
        __builtin_mul_overflow((uint64_t)m, (uint64_t)n, &mn) ||
        __builtin_mul_overflow((uint64_t)n, (uint64_t)g, &ng) ||
        __builtin_mul_overflow((uint64_t)m, (uint64_t)g, &mg)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_W4_GEMM: bad dtype or dimension overflow");
        return -1;
    }
    uint64_t words = rt_w4t_packed_words(n, k);
    uint32_t splits = (in_f32 || m == 1u || m > 64u) ? 1u : (sp ? (uint32_t)sp : rt_awq_default_splits(st, m, n, k));
    uint64_t ctas = ((uint64_t)n + 127u) / 128u;
    uint64_t ztiles = (m > 64u) ? (((uint64_t)m + 63u) / 64u) : 1u;
    uint64_t ws_need = 0, sem_need = 0;
    if (splits > 1u && (__builtin_mul_overflow((uint64_t)splits, mn, &ws_need) ||
                        __builtin_mul_overflow(ctas, ztiles, &sem_need))) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_W4_GEMM: split-K workspace overflow");
        return -1;
    }
    if (splits > 1u && sp == 0 && (!ws || !sem || !rt_l3_fits(ws, DT_F32, ws_need) ||
                                   !(rt_l3_fits(sem, DT_U32, sem_need) || rt_l3_fits(sem, DT_I32, sem_need)))) {
        splits = 1u;
    }
    size_t x_es = in_f32 ? 4u : 2u, out_es = out_f32 ? 4u : 2u;
    uint64_t x_bytes = 0, out_bytes = 0, res_bytes = 0;
    if (__builtin_mul_overflow(mk, (uint64_t)x_es, &x_bytes) ||
        __builtin_mul_overflow(mn, (uint64_t)out_es, &out_bytes) ||
        __builtin_mul_overflow(mn, 2ULL, &res_bytes) ||
        x_off > UINT64_MAX / x_es || out_off > UINT64_MAX / out_es ||
        (res && res_off > UINT64_MAX / 2u)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_W4_GEMM: byte extent overflow");
        return -1;
    }
    CUdeviceptr px_raw = x->dev_ptr + (CUdeviceptr)(x_off * x_es);
    CUdeviceptr pr_raw = res ? (res->dev_ptr + (CUdeviceptr)(res_off * 2u)) : 0;
    CUdeviceptr po_raw = out->dev_ptr + (CUdeviceptr)(out_off * out_es);
    uint64_t x_align_mask = in_f32 ? 3ULL : (perm ? 1ULL : (m > 1u ? 15ULL : 7ULL));
    uint64_t out_align_mask = (out_f32 || (!in_f32 && m > 1u)) ? 3ULL : 1ULL;
    uint64_t res_align_mask = (!in_f32 && m > 1u) ? 3ULL : 1ULL;
    if ((uint64_t)x->numel - x_off < mk || pk->dtype != DT_U32 || (uint64_t)pk->numel != words ||
        sc->dtype != DT_F32 || (uint64_t)sc->numel != ng ||
        zr->dtype != DT_U8 || (uint64_t)zr->numel != ng ||
        (perm && (!rt_l3_fits(perm, DT_I32, k) || (((uint64_t)perm->dev_ptr & 3ULL) != 0ULL))) ||
        (res && (res->dtype != DT_BF16 || (uint64_t)res->numel - res_off < mn ||
                 (((uint64_t)pr_raw & res_align_mask) != 0ULL))) ||
        (uint64_t)out->numel - out_off < mn ||
        (((uint64_t)pk->dev_ptr & 15ULL) != 0ULL) ||
        (((uint64_t)sc->dev_ptr & 3ULL) != 0ULL) ||
        (((uint64_t)px_raw & x_align_mask) != 0ULL) ||
        (((uint64_t)po_raw & out_align_mask) != 0ULL) ||
        (!in_f32 && (!xgsum || !rt_l3_fits(xgsum, DT_F32, mg) || (((uint64_t)xgsum->dev_ptr & 3ULL) != 0ULL))) ||
        (splits > 1u && (!ws || !sem || !rt_l3_fits(ws, DT_F32, ws_need) ||
                         !(rt_l3_fits(sem, DT_U32, sem_need) || rt_l3_fits(sem, DT_I32, sem_need)) ||
                         (((uint64_t)ws->dev_ptr & 3ULL) != 0ULL) || (((uint64_t)sem->dev_ptr & 3ULL) != 0ULL)))) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_W4_GEMM: slot dtype/size/alignment mismatch");
        return -1;
    }
    if (rt_awq_range_overlap(po_raw, out_bytes, px_raw, x_bytes)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_W4_GEMM: out overlaps x");
        return -1;
    }
    const RtSlot *ro[] = {pk, sc, zr, perm, ws, sem, xgsum};
    for (size_t i = 0; i < sizeof(ro) / sizeof(ro[0]); ++i) {
        if (ro[i] && rt_awq_range_overlap(po_raw, out_bytes, ro[i]->dev_ptr, ro[i]->nbytes)) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_W4_GEMM: out overlaps an input or workspace");
            return -1;
        }
    }
    if (res && (out_f32 || pr_raw != po_raw) && rt_awq_range_overlap(po_raw, out_bytes, pr_raw, res_bytes)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_W4_GEMM: partial residual overlap");
        return -1;
    }
    if (xgsum && (rt_l3_overlap(xgsum, x) || rt_l3_overlap(xgsum, pk) || rt_l3_overlap(xgsum, sc) ||
                  rt_l3_overlap(xgsum, zr) || (perm && rt_l3_overlap(xgsum, perm)) ||
                  (res && rt_l3_overlap(xgsum, res)) ||
                  (ws && rt_l3_overlap(xgsum, ws)) || (sem && rt_l3_overlap(xgsum, sem)))) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_W4_GEMM: xgsum aliasing");
        return -1;
    }
    if (splits > 1u) {
        const RtSlot *in[] = {x, pk, sc, zr, perm, res};
        for (size_t i = 0; i < sizeof(in) / sizeof(in[0]); ++i) {
            if (in[i] && (rt_l3_overlap(ws, in[i]) || rt_l3_overlap(sem, in[i]))) {
                RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_W4_GEMM: workspace aliasing");
                return -1;
            }
        }
        if (rt_l3_overlap(ws, sem)) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_W4_GEMM: ws/sem overlap");
            return -1;
        }
    }
    if (!rt_awq_ensure_module(st, errcode, errbuf, errsz)) return -1;

    CUdeviceptr px = px_raw;
    if (perm) {
        size_t need_bytes = (size_t)mk * (in_f32 ? 4u : 2u);
        if (st->cu.is_capturing && (!g_awq_scratch.xperm_buf || g_awq_scratch.xperm_alloc < need_bytes)) {
            RT_AWQ_ERR("ERR_CAPTURE", "AWQ_W4_GEMM with perm requires warm-up before CUDA Graph capture");
            return -1;
        }
        if (!rt_awq_ensure_buf(st, &g_awq_scratch.xperm_buf, &g_awq_scratch.xperm_alloc, need_bytes)) {
            RT_AWQ_ERR("ERR_OOM", "AWQ_W4_GEMM: xperm scratch alloc failed");
            return -1;
        }
        CUdeviceptr psrc = px_raw, pdst = g_awq_scratch.xperm_buf, pprm = perm->dev_ptr;
        uint32_t uf32 = in_f32 ? 1u : 0u;
        void *pp[] = {&psrc, &pdst, &pprm, &m, &k, &uf32};
        if (rt_awq_launch3(st, RT_AWQ_FN_PERMUTE_X, (unsigned)((mk + 255u) / 256u), 1u, 1u, 256u, pp, errcode, errbuf, errsz) < 0)
            return -1;
        px = g_awq_scratch.xperm_buf;
    }

    CUdeviceptr pp = pk->dev_ptr, ps = sc->dev_ptr, pz = zr->dev_ptr;
    CUdeviceptr pr = res ? pr_raw : 0, po = po_raw;
    uint32_t uout = out_f32 ? 1u : 0u;

    if (in_f32) {
        if (m > 65535u) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_W4_GEMM f32 input supports M <= 65535");
            return -1;
        }
        void *params[] = {&px, &pp, &ps, &pz, &pr, &po, &m, &n, &k, &uout};
        return rt_awq_launch3(st, RT_AWQ_FN_GEMM_F32, (unsigned)(n >> 3), (unsigned)m, 1u, 128u, params, errcode, errbuf, errsz);
    }

    if (m == 1u) {
        void *params[] = {&px, &pp, &ps, &pz, &pr, &po, &n, &k, &uout};
        return rt_awq_launch3(st, RT_AWQ_FN_GEMV_M1, (unsigned)(n >> 3), 1u, 1u, 128u, params, errcode, errbuf, errsz);
    }

    /* Precompute coalesced x_gsum[G, M] on stream (~1.5 us) */
    CUdeviceptr pxg = xgsum->dev_ptr;
    void *gp[] = {&px, &pxg, &m, &k};
    if (rt_awq_launch3(st, RT_AWQ_FN_X_GSUM, (unsigned)((mg + 7u) / 8u), 1u, 1u, 256u, gp, errcode, errbuf, errsz) < 0)
        return -1;

    if (splits > 1u && !rt_l3_sem_zero(st, sem->dev_ptr, (size_t)sem_need)) {
        RT_AWQ_ERR("ERR_CUDA", "AWQ_W4_GEMM: zeroing split-K semaphore failed");
        return -1;
    }
    CUdeviceptr pw = splits > 1u ? ws->dev_ptr : 0, pm = splits > 1u ? sem->dev_ptr : 0;
    int fn = (m <= 16u) ? RT_AWQ_FN_GEMM_M16 : (m <= 32u ? RT_AWQ_FN_GEMM_M32 : RT_AWQ_FN_GEMM_M64);
    void *params[] = {&px, &pp, &ps, &pz, &pxg, &pr, &po, &pw, &pm, &m, &n, &k, &uout, &splits};
    return rt_awq_launch3(st, fn, (unsigned)ctas, (unsigned)splits, (unsigned)ztiles, 256u, params, errcode, errbuf, errsz);
}

/* AWQ_W4_DEQUANT packed scales zeros perm|0 out N K */
static int rt_awq_w4_dequant(RtState *st, char **a, char *errcode, char *errbuf, size_t errsz) {
    RtSlot *pk, *sc, *zr, *perm, *out;
    int N = 0, K = 0;
    if (!rt_parse_int(a[5], &N) || !rt_parse_int(a[6], &K) ||
        N < 8 || (N & 7) || K < 128 || (K & 127) ||
        !rt_l3_slot(st, a[0], false, &pk) || !rt_l3_slot(st, a[1], false, &sc) ||
        !rt_l3_slot(st, a[2], false, &zr) || !rt_l3_slot(st, a[3], true, &perm) ||
        !rt_l3_slot(st, a[4], false, &out)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_W4_DEQUANT expects pk sc zr perm|0 out N(%%8) K(%%128)");
        return -1;
    }
    uint32_t n = (uint32_t)N, k = (uint32_t)K, g = k >> 7;
    bool out_f32 = (out->dtype == DT_F32);
    uint64_t nk = 0, ng = 0;
    if ((!out_f32 && out->dtype != DT_BF16) ||
        __builtin_mul_overflow((uint64_t)n, (uint64_t)k, &nk) ||
        __builtin_mul_overflow((uint64_t)n, (uint64_t)g, &ng)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_W4_DEQUANT: bad output dtype or overflow");
        return -1;
    }
    if (pk->dtype != DT_U32 || (uint64_t)pk->numel != rt_w4t_packed_words(n, k) ||
        sc->dtype != DT_F32 || (uint64_t)sc->numel != ng ||
        zr->dtype != DT_U8 || (uint64_t)zr->numel != ng ||
        (perm && !rt_l3_fits(perm, DT_I32, k)) ||
        (uint64_t)out->numel < nk ||
        (((uint64_t)pk->dev_ptr & 15ULL) != 0ULL) || (((uint64_t)out->dev_ptr & 15ULL) != 0ULL) ||
        rt_l3_overlap(out, pk) || rt_l3_overlap(out, sc) || rt_l3_overlap(out, zr) ||
        (perm && rt_l3_overlap(out, perm))) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_W4_DEQUANT: buffer shape/dtype/alignment/aliasing error");
        return -1;
    }
    if (!rt_awq_ensure_module(st, errcode, errbuf, errsz)) return -1;
    CUdeviceptr pp = pk->dev_ptr, ps = sc->dev_ptr, pz = zr->dev_ptr;
    CUdeviceptr pprm = perm ? perm->dev_ptr : 0, po = out->dev_ptr;
    uint32_t uout = out_f32 ? 1u : 0u;
    uint64_t warps = (uint64_t)(n >> 3) * (uint64_t)g;
    void *params[] = {&pp, &ps, &pz, &pprm, &po, &n, &k, &uout};
    return rt_awq_launch3(st, RT_AWQ_FN_DEQUANT, (unsigned)((warps + 7u) / 8u), 1u, 1u, 256u, params, errcode, errbuf, errsz);
}

/* AWQ_QKNORM_ROPE_KV_WRITE_FP8 qkv qnw knw cos sin slots q_out kc vc ks vs B Hq Hkv D bs eps */
static int rt_awq_qknorm_rope_kv_fp8(RtState *st, char **a, char *errcode, char *errbuf, size_t errsz) {
    RtSlot *qkv, *qnw, *knw, *cr, *sr, *slots, *qo, *kc, *vc, *ks, *vs;
    int B = 0, Hq = 0, Hkv = 0, D = 0, bs = 0;
    char *end = NULL;
    double eps = strtod(a[16], &end);
    if (!rt_parse_int(a[11], &B) || !rt_parse_int(a[12], &Hq) || !rt_parse_int(a[13], &Hkv) ||
        !rt_parse_int(a[14], &D) || !rt_parse_int(a[15], &bs) ||
        !end || *end || !isfinite(eps) || eps < 0.0 ||
        B < 1 || B > (1 << 20) || Hq < 1 || Hq > 1024 || Hkv < 1 || Hkv > 1024 ||
        (D != 64 && D != 128) || bs < 1 || bs > 1024 ||
        !rt_l3_slot(st, a[0], false, &qkv) || !rt_l3_slot(st, a[1], false, &qnw) || !rt_l3_slot(st, a[2], false, &knw) ||
        !rt_l3_slot(st, a[3], false, &cr) || !rt_l3_slot(st, a[4], false, &sr) || !rt_l3_slot(st, a[5], false, &slots) ||
        !rt_l3_slot(st, a[6], false, &qo) || !rt_l3_slot(st, a[7], false, &kc) || !rt_l3_slot(st, a[8], false, &vc) ||
        !rt_l3_slot(st, a[9], false, &ks) || !rt_l3_slot(st, a[10], false, &vs)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_QKNORM_ROPE_KV_WRITE_FP8: bad args");
        return -1;
    }
    uint64_t nheads = (uint64_t)(uint32_t)Hq + 2u * (uint64_t)(uint32_t)Hkv;
    uint64_t blk_elems = (uint64_t)(uint32_t)Hkv * (uint64_t)(uint32_t)bs * (uint64_t)(uint32_t)D;
    if (!rt_l3_fits(qkv, DT_BF16, (uint64_t)(uint32_t)B * nheads * (uint64_t)(uint32_t)D) ||
        !rt_l3_fits(qnw, DT_BF16, (uint64_t)(uint32_t)D) || !rt_l3_fits(knw, DT_BF16, (uint64_t)(uint32_t)D) ||
        !rt_l3_fits(cr, DT_F32, (uint64_t)(uint32_t)B * (uint64_t)(uint32_t)(D / 2)) ||
        !rt_l3_fits(sr, DT_F32, (uint64_t)(uint32_t)B * (uint64_t)(uint32_t)(D / 2)) ||
        !rt_l3_fits(slots, DT_I32, (uint64_t)(uint32_t)B) ||
        !rt_l3_fits(qo, DT_BF16, (uint64_t)(uint32_t)B * (uint64_t)(uint32_t)Hq * (uint64_t)(uint32_t)D) ||
        kc->dtype != DT_U8 || vc->dtype != DT_U8 || kc->numel != vc->numel ||
        kc->numel == 0 || ((uint64_t)kc->numel % blk_elems) != 0 ||
        ks->dtype != vs->dtype || (ks->dtype != DT_F16 && ks->dtype != DT_F32)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_QKNORM_ROPE_KV_WRITE_FP8: dtype/shape mismatch");
        return -1;
    }
    uint64_t nblocks = (uint64_t)kc->numel / blk_elems;
    uint64_t sc_need = nblocks * (uint64_t)(uint32_t)Hkv * (uint64_t)(uint32_t)bs;
    uint64_t nslots64 = nblocks * (uint64_t)(uint32_t)bs;
    if ((uint64_t)ks->numel != sc_need || (uint64_t)vs->numel != sc_need || nslots64 > 0x7fffffffULL) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_QKNORM_ROPE_KV_WRITE_FP8: scale shape mismatch");
        return -1;
    }
    const RtSlot *outs[] = {qo, kc, vc, ks, vs};
    const RtSlot *ins[] = {qkv, qnw, knw, cr, sr, slots};
    for (int i = 0; i < 5; ++i) {
        for (int j = i + 1; j < 5; ++j)
            if (rt_l3_overlap(outs[i], outs[j])) { RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_QKNORM_ROPE_KV_WRITE_FP8: overlapping outputs"); return -1; }
        for (int j = 0; j < 6; ++j)
            if (rt_l3_overlap(outs[i], ins[j])) { RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_QKNORM_ROPE_KV_WRITE_FP8: output overlaps input"); return -1; }
    }
    if (!rt_awq_ensure_module(st, errcode, errbuf, errsz)) return -1;
    CUdeviceptr pqkv = qkv->dev_ptr, pqnw = qnw->dev_ptr, pknw = knw->dev_ptr;
    CUdeviceptr pcr = cr->dev_ptr, psr = sr->dev_ptr, psl = slots->dev_ptr;
    CUdeviceptr pqo = qo->dev_ptr, pkc = kc->dev_ptr, pvc = vc->dev_ptr, pks = ks->dev_ptr, pvs = vs->dev_ptr;
    uint32_t ub = (uint32_t)B, uhq = (uint32_t)Hq, uhkv = (uint32_t)Hkv, ud = (uint32_t)D;
    uint32_t ubs = (uint32_t)bs, unslots = (uint32_t)nslots64, sc_f16 = (ks->dtype == DT_F16) ? 1u : 0u;
    float feps = (float)eps;
    uint64_t warps = (uint64_t)ub * nheads;
    unsigned gx = (unsigned)((warps + 3u) / 4u);
    void *params[] = {&pqkv, &pqnw, &pknw, &pcr, &psr, &psl, &pqo, &pkc, &pvc, &pks, &pvs,
                      &ub, &uhq, &uhkv, &ud, &ubs, &unslots, &sc_f16, &feps};
    return rt_awq_launch3(st, RT_AWQ_FN_QKNORM_ROPE_FP8, gx, 1u, 1u, 128u, params, errcode, errbuf, errsz);
}

/* IEEE-754 half / bf16 -> f32 conversion for symmetric GPTQ scale transpose. */
static float rt_awq_f16_to_f32_host(uint16_t h) {
    uint32_t s = ((uint32_t)(h & 0x8000u)) << 16;
    uint32_t e = (h >> 10) & 0x1fu;
    uint32_t m = h & 0x03ffu;
    uint32_t bits = 0;
    if (e == 0u) {
        if (m == 0u) {
            bits = s;
        } else {
            e = 127u - 14u;
            while ((m & 0x0400u) == 0u) { m <<= 1; e--; }
            m &= 0x03ffu;
            bits = s | (e << 23) | (m << 13);
        }
    } else if (e == 31u) {
        bits = s | 0x7f800000u | (m << 13);
    } else {
        bits = s | ((e + 112u) << 23) | (m << 13);
    }
    float out = 0.0f;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static float rt_awq_bf16_to_f32_host(uint16_t b) {
    uint32_t bits = ((uint32_t)b) << 16;
    float out = 0.0f;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

/* Parses a symmetric GPTQ token "PREFIX" or "PREFIX@r0:nr:c0:nc" (percent-decoded prefix). */
static bool rt_awq_parse_sym_tok(const char *tok, char *pfx, size_t pfx_sz, bool *sliced,
                                 uint64_t *r0, uint64_t *nr, uint64_t *c0, uint64_t *nc) {
    *sliced = false;
    *r0 = *nr = *c0 = *nc = 0;
    const char *at = strrchr(tok, '@');
    size_t plen = at ? (size_t)(at - tok) : strlen(tok);
    if (plen == 0 || plen >= pfx_sz) return false;
    char raw[512];
    if (plen >= sizeof(raw)) return false;
    memcpy(raw, tok, plen);
    raw[plen] = '\0';
    size_t dlen = 0;
    if (!rt_st_pct_decode(raw, pfx, pfx_sz, &dlen)) return false;
    if (!at) return true;
    const char *p = at + 1;
    uint64_t vals[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; ++i) {
        if (*p < '0' || *p > '9') return false;
        uint64_t v = 0;
        while (*p >= '0' && *p <= '9') {
            if (v > (UINT64_MAX - 9u) / 10u) return false;
            v = v * 10u + (uint64_t)(*p - '0');
            ++p;
        }
        if ((i < 3 && *p != ':') || (i == 3 && *p != '\0')) return false;
        if (i < 3) ++p;
        vals[i] = v;
    }
    *sliced = true;
    *r0 = vals[0]; *nr = vals[1]; *c0 = vals[2]; *nc = vals[3];
    return true;
}

/* Checked u64 multiplication; returns false on overflow. */
static bool rt_awq_u64_mul(uint64_t a, uint64_t b, uint64_t *out) {
    if (a != 0u && b > UINT64_MAX / a) return false;
    *out = a * b;
    return true;
}

/* Checked u64 addition; returns false on overflow. */
static bool rt_awq_u64_add(uint64_t a, uint64_t b, uint64_t *out) {
    if (b > UINT64_MAX - a) return false;
    *out = a + b;
    return true;
}

/* Validates symmetric GPTQ qzeros == 0x77777777 (z = 7 + 1 = 8) and identity g_idx on [r0..r0+nr, c0..c0+nc). */
static bool rt_awq_symgptq_check_sym(const RtStFile *f, int iz, int igi,
                                     uint64_t r0, uint64_t nr, uint64_t c0, uint64_t nc,
                                     char *errcode, char *errbuf, size_t errsz) {
    const RtStTensor *tz = &f->tensors[iz];
    const RtStShard *shz = &f->shards[tz->shard];
    if (!rt_st_check_size(shz, errcode, errbuf, errsz)) return false;
    uint64_t g0 = c0 >> 7, ng = nc >> 7, zcol0 = r0 >> 3, nzcol = nr >> 3;
    uint64_t zrow_bytes = 0, nz_bytes = 0, zcol0_bytes = 0, zbase = 0;
    if (!rt_awq_u64_mul(tz->shape[1], 4u, &zrow_bytes) ||
        !rt_awq_u64_mul(nzcol, 4u, &nz_bytes) ||
        !rt_awq_u64_mul(zcol0, 4u, &zcol0_bytes) ||
        !rt_awq_u64_add(shz->data_off, tz->begin, &zbase) ||
        nz_bytes > (uint64_t)SIZE_MAX) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "SYMGPTQ: qzeros size overflow");
        return false;
    }
    uint32_t *zrow = (uint32_t *)malloc((size_t)nz_bytes);
    if (!zrow) { RT_AWQ_ERR("ERR_OOM", "SYMGPTQ: qzeros host scratch OOM"); return false; }
    bool ok = true;
    for (uint64_t g = 0; ok && g < ng; ++g) {
        uint64_t gg = 0, row_off = 0, off1 = 0, off = 0;
        if (!rt_awq_u64_add(g0, g, &gg) || !rt_awq_u64_mul(gg, zrow_bytes, &row_off) ||
            !rt_awq_u64_add(zbase, row_off, &off1) || !rt_awq_u64_add(off1, zcol0_bytes, &off) ||
            off > shz->map_len || nz_bytes > shz->map_len - off ||
            !rt_st_guarded_copy(zrow, shz->map + off, (size_t)nz_bytes)) {
            RT_AWQ_ERR("ERR_IO", "SYMGPTQ: qzeros read failed");
            ok = false;
            break;
        }
        for (uint64_t j = 0; j < nzcol; ++j) {
            if (zrow[j] != 0x77777777u) {
                RT_AWQ_ERR("ERR_INVALID_ARG", "SYMGPTQ: non-symmetric qzeros 0x%08x (expected 0x77777777)", zrow[j]);
                ok = false;
                break;
            }
        }
    }
    free(zrow);
    if (!ok || igi < 0) return ok;
    const RtStTensor *tg = &f->tensors[igi];
    const RtStShard *shg = &f->shards[tg->shard];
    if (!rt_st_check_size(shg, errcode, errbuf, errsz)) return false;
    uint64_t c_end = 0, nc_bytes = 0, c0_bytes = 0, gbase = 0, goff = 0;
    if (tg->rank != 1 || rt_st_dtypes[tg->dtype].rt != DT_I32 ||
        !rt_awq_u64_add(c0, nc, &c_end) || c_end > tg->shape[0] ||
        !rt_awq_u64_mul(nc, 4u, &nc_bytes) || !rt_awq_u64_mul(c0, 4u, &c0_bytes) ||
        !rt_awq_u64_add(shg->data_off, tg->begin, &gbase) || !rt_awq_u64_add(gbase, c0_bytes, &goff) ||
        nc_bytes > (uint64_t)SIZE_MAX) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "SYMGPTQ: invalid g_idx tensor");
        return false;
    }
    int32_t *gi = (int32_t *)malloc((size_t)nc_bytes);
    if (!gi) { RT_AWQ_ERR("ERR_OOM", "SYMGPTQ: g_idx host scratch OOM"); return false; }
    if (goff > shg->map_len || nc_bytes > shg->map_len - goff ||
        !rt_st_guarded_copy(gi, shg->map + goff, (size_t)nc_bytes)) {
        free(gi);
        RT_AWQ_ERR("ERR_IO", "SYMGPTQ: g_idx read failed");
        return false;
    }
    for (uint64_t k = 0; k < nc; ++k) {
        if (gi[k] != (int32_t)((c0 + k) >> 7)) {
            free(gi);
            RT_AWQ_ERR("ERR_INVALID_ARG", "SYMGPTQ: desc_act / non-identity g_idx not supported");
            return false;
        }
    }
    free(gi);
    return true;
}

/* Reads GPTQ scales [c0/128..+G, r0..+nr] and transposes to W4T [nr, G] f32 in dst_f32. */
static bool rt_awq_symgptq_scales_host(const RtStFile *f, int isc,
                                       uint64_t r0, uint64_t nr, uint64_t c0, uint64_t nc,
                                       float *dst_f32, char *errcode, char *errbuf, size_t errsz) {
    const RtStTensor *ts = &f->tensors[isc];
    const RtStShard *shs = &f->shards[ts->shard];
    if (!rt_st_check_size(shs, errcode, errbuf, errsz)) return false;
    int rts = rt_st_dtypes[ts->dtype].rt;
    uint64_t es = (uint64_t)rt_st_dtypes[ts->dtype].size;
    uint64_t g0 = c0 >> 7, ng = nc >> 7;
    uint64_t srow_bytes = 0, nr_bytes = 0, r0_bytes = 0, sbase = 0;
    if (!rt_awq_u64_mul(ts->shape[1], es, &srow_bytes) ||
        !rt_awq_u64_mul(nr, es, &nr_bytes) ||
        !rt_awq_u64_mul(r0, es, &r0_bytes) ||
        !rt_awq_u64_add(shs->data_off, ts->begin, &sbase) ||
        nr_bytes > (uint64_t)SIZE_MAX) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "SYMGPTQ: scales size overflow");
        return false;
    }
    uint8_t *rowbuf = (uint8_t *)malloc((size_t)nr_bytes);
    if (!rowbuf) { RT_AWQ_ERR("ERR_OOM", "SYMGPTQ: scale row OOM"); return false; }
    for (uint64_t g = 0; g < ng; ++g) {
        uint64_t gg = 0, row_off = 0, off1 = 0, off = 0;
        if (!rt_awq_u64_add(g0, g, &gg) || !rt_awq_u64_mul(gg, srow_bytes, &row_off) ||
            !rt_awq_u64_add(sbase, row_off, &off1) || !rt_awq_u64_add(off1, r0_bytes, &off) ||
            off > shs->map_len || nr_bytes > shs->map_len - off ||
            !rt_st_guarded_copy(rowbuf, shs->map + off, (size_t)nr_bytes)) {
            free(rowbuf);
            RT_AWQ_ERR("ERR_IO", "SYMGPTQ: scales read failed");
            return false;
        }
        for (uint64_t n = 0; n < nr; ++n) {
            float v = 0.0f;
            if (rts == DT_F16) {
                uint16_t h = 0; memcpy(&h, rowbuf + n * 2u, 2u);
                v = rt_awq_f16_to_f32_host(h);
            } else if (rts == DT_BF16) {
                uint16_t b = 0; memcpy(&b, rowbuf + n * 2u, 2u);
                v = rt_awq_bf16_to_f32_host(b);
            } else {
                memcpy(&v, rowbuf + n * 4u, 4u);
            }
            if (!isfinite(v)) {
                free(rowbuf);
                RT_AWQ_ERR("ERR_INVALID_ARG", "SYMGPTQ: non-finite scale");
                return false;
            }
            dst_f32[n * ng + g] = v;
        }
    }
    free(rowbuf);
    return true;
}

/* Uploads qweight slice [c0/8..+nc/8, r0..+nr] and repacks into W4T L3 packed at (dst_pk, row_off). */
static bool rt_awq_symgptq_repack_slice(RtState *st, RtStState *s, const RtStFile *f, int iw,
                                        uint64_t r0, uint64_t nr, uint64_t c0, uint64_t nc,
                                        CUdeviceptr dst_pk, uint32_t row_off,
                                        char *errcode, char *errbuf, size_t errsz) {
    const RtStTensor *tw = &f->tensors[iw];
    const RtStShard *shw = &f->shards[tw->shard];
    uint64_t rows = nc >> 3, src_row_b = 0, copy_b = 0, need_b = 0, r0_b = 0;
    uint64_t wbase = 0, c0_off = 0, off = 0;
    if (nr > (uint64_t)UINT32_MAX || nc > (uint64_t)UINT32_MAX ||
        !rt_awq_u64_mul(tw->shape[1], 4u, &src_row_b) ||
        !rt_awq_u64_mul(nr, 4u, &copy_b) ||
        !rt_awq_u64_mul(r0, 4u, &r0_b) ||
        !rt_awq_u64_mul(rows, copy_b, &need_b) ||
        !rt_awq_u64_add(shw->data_off, tw->begin, &wbase) ||
        !rt_awq_u64_mul(c0 >> 3, src_row_b, &c0_off) ||
        !rt_awq_u64_add(wbase, c0_off, &off) ||
        need_b > (uint64_t)SIZE_MAX) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "SYMGPTQ: qweight slice size overflow");
        return false;
    }
    if (!rt_awq_ensure_buf(st, &g_awq_scratch.qw_buf, &g_awq_scratch.qw_alloc, (size_t)need_b)) {
        RT_AWQ_ERR("ERR_OOM", "SYMGPTQ: scratch GPU buffer OOM");
        return false;
    }
    bool uok = (r0 == 0 && nr == tw->shape[1])
                   ? rt_st_upload(st, s, shw, off, need_b, g_awq_scratch.qw_buf, NULL, errcode, errbuf, errsz)
                   : rt_st_upload_strided_rows(st, s, shw, off, rows, src_row_b, r0_b, copy_b, copy_b,
                                               g_awq_scratch.qw_buf, errcode, errbuf, errsz);
    if (!uok) return false;
    CUdeviceptr perm_dev = 0;
    uint32_t uN = (uint32_t)nr, uK = (uint32_t)nc, uG = uK >> 7;
    void *p1[] = {&g_awq_scratch.qw_buf, &perm_dev, &dst_pk, &uN, &uK, &row_off};
    uint64_t warps = (uint64_t)(uN >> 3) * (uint64_t)uG;
    uint64_t gx64 = (warps + 7u) / 8u;
    if (gx64 == 0u || gx64 > (uint64_t)UINT32_MAX) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "SYMGPTQ: repack grid overflow");
        return false;
    }
    return rt_awq_launch3(st, RT_AWQ_FN_REPACK_GPTQ_QW, (unsigned)gx64, 1u, 1u, 256u, p1, errcode, errbuf, errsz) > 0;
}

/* Resolves & validates PREFIX.{qweight,qzeros,scales,g_idx?} for symmetric GPTQ W4. */
static bool rt_awq_symgptq_lookup(const RtStFile *f, const char *pfx, uint64_t exp_n, uint64_t exp_k,
                                  int *iw, int *iz, int *isc, int *igi,
                                  uint64_t *out_n, uint64_t *out_k, char *errcode, char *errbuf, size_t errsz) {
    char tname[560];
    int n1 = snprintf(tname, sizeof(tname), "%s.qweight", pfx);
    if (n1 < 0 || (size_t)n1 >= sizeof(tname)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "SYMGPTQ: tensor prefix too long");
        return false;
    }
    *iw = rt_st_lookup(f, tname);
    (void)snprintf(tname, sizeof(tname), "%s.qzeros", pfx);  *iz = rt_st_lookup(f, tname);
    (void)snprintf(tname, sizeof(tname), "%s.scales", pfx);  *isc = rt_st_lookup(f, tname);
    (void)snprintf(tname, sizeof(tname), "%s.g_idx", pfx);   *igi = rt_st_lookup(f, tname);
    if (*iw < 0 || *iz < 0 || *isc < 0) {
        RT_AWQ_ERR("ERR_NOT_FOUND", "SYMGPTQ: missing qweight/qzeros/scales for %.200s", pfx);
        return false;
    }
    const RtStTensor *tw = &f->tensors[*iw], *tz = &f->tensors[*iz], *ts = &f->tensors[*isc];
    int rtw = rt_st_dtypes[tw->dtype].rt, rtz = rt_st_dtypes[tz->dtype].rt, rts = rt_st_dtypes[ts->dtype].rt;
    if (tw->rank != 2 || tz->rank != 2 || ts->rank != 2 ||
        (rtw != DT_I32 && rtw != DT_U32) || (rtz != DT_I32 && rtz != DT_U32) ||
        rts < 0 || rt_awq_scale_dt_code((RtDtype)rts) < 0) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "SYMGPTQ: bad rank/dtype for %.200s", pfx);
        return false;
    }
    uint64_t kf = 0, nf = tw->shape[1];
    if (!rt_awq_u64_mul(tw->shape[0], 8u, &kf)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "SYMGPTQ: K dimension overflow for %.200s", pfx);
        return false;
    }
    uint64_t gf = kf >> 7;
    if (kf < 128u || (kf & 127u) || nf < 8u || (nf & 7u) ||
        tz->shape[0] != gf || tz->shape[1] != (nf >> 3) || ts->shape[0] != gf || ts->shape[1] != nf ||
        (exp_n && nf != exp_n) || (exp_k && kf != exp_k)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "SYMGPTQ: bad shape for %.200s", pfx);
        return false;
    }
    *out_n = nf;
    *out_k = kf;
    return true;
}

/* AWQ_LOAD_SYMGPTQ_W4 fid packed scales tok1 [tok2 ...]:
 * Repacks 1..8 sliced symmetric GPTQ projections ("PREFIX[@r0:nr:c0:nc]") into W4T L3 packed + [N_tot, K/128] f32. */
static int rt_awq_load_symgptq_w4(RtState *st, char **a, int nargs, char *errcode, char *errbuf, size_t errsz) {
    if (st->cu.is_capturing) { RT_AWQ_ERR("ERR_CAPTURE", "AWQ_LOAD_SYMGPTQ_W4 outside capture"); return -1; }
    if (!rt_st_cuda_ok(st) || !rt_w4t_supported(st)) {
        RT_AWQ_ERR("ERR_UNSUPPORTED", "AWQ_LOAD_SYMGPTQ_W4 requires sm_80+ CUDA");
        return -1;
    }
    RtStState *s = rt_st_state(st);
    RtStFile *f = s ? rt_st_file(s, a[0]) : NULL;
    RtSlot *pk = NULL, *sc = NULL;
    int np = nargs - 3;
    if (!f || np < 1 || np > 8 || !rt_l3_slot(st, a[1], false, &pk) || !rt_l3_slot(st, a[2], false, &sc) ||
        rt_l3_overlap(pk, sc)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SYMGPTQ_W4 expects fid packed scales tok1 [..tok8]");
        return -1;
    }
    if (!rt_awq_ensure_module(st, errcode, errbuf, errsz)) return -1;
    int iw[8], iz[8], isc[8], igi[8];
    uint64_t r0[8], nr[8], c0[8], nc[8], K = 0, tot_n = 0;
    for (int i = 0; i < np; ++i) {
        char pfx[512];
        bool sliced = false;
        uint64_t nf = 0, kf = 0;
        if (!rt_awq_parse_sym_tok(a[3 + i], pfx, sizeof(pfx), &sliced, &r0[i], &nr[i], &c0[i], &nc[i])) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SYMGPTQ_W4: invalid projection token");
            return -1;
        }
        if (!rt_awq_symgptq_lookup(f, pfx, 0, 0, &iw[i], &iz[i], &isc[i], &igi[i], &nf, &kf, errcode, errbuf, errsz))
            return -1;
        if (!sliced) { r0[i] = 0; nr[i] = nf; c0[i] = 0; nc[i] = kf; }
        if (nr[i] < 8u || (nr[i] & 7u) || (r0[i] & 7u) || nc[i] < 128u || (nc[i] & 127u) || (c0[i] & 127u) ||
            r0[i] > nf || nr[i] > nf - r0[i] || c0[i] > kf || nc[i] > kf - c0[i]) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SYMGPTQ_W4: invalid window for %.200s", pfx);
            return -1;
        }
        if (i == 0) K = nc[i];
        else if (nc[i] != K) { RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SYMGPTQ_W4: K mismatch"); return -1; }
        if (!rt_awq_u64_add(tot_n, nr[i], &tot_n)) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SYMGPTQ_W4: total N overflow");
            return -1;
        }
    }
    uint64_t G = K >> 7, sc_need = 0, sc_bytes = 0;
    if (K > (uint64_t)UINT32_MAX || tot_n > (uint64_t)UINT32_MAX || (tot_n & 15u) != 0u ||
        !rt_awq_u64_mul(tot_n, G, &sc_need) || !rt_awq_u64_mul(sc_need, 4u, &sc_bytes) ||
        sc_bytes > (uint64_t)SIZE_MAX) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SYMGPTQ_W4: shape/size overflow");
        return -1;
    }
    uint64_t pk_need = rt_w4t_packed_words((uint32_t)tot_n, (uint32_t)K);
    if (!rt_l3_fits(pk, DT_U32, pk_need) || !rt_l3_fits(sc, DT_F32, sc_need) ||
        (((uint64_t)pk->dev_ptr & 15ULL) != 0ULL)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SYMGPTQ_W4: destination buffer shape/alignment mismatch");
        return -1;
    }
    float *h_sc = (float *)malloc((size_t)sc_bytes);
    if (!h_sc) { RT_AWQ_ERR("ERR_OOM", "AWQ_LOAD_SYMGPTQ_W4: host scale buffer OOM"); return -1; }
    uint32_t row_off = 0;
    bool ok = true;
    for (int i = 0; ok && i < np; ++i) {
        ok = rt_awq_symgptq_check_sym(f, iz[i], igi[i], r0[i], nr[i], c0[i], nc[i], errcode, errbuf, errsz) &&
             rt_awq_symgptq_scales_host(f, isc[i], r0[i], nr[i], c0[i], nc[i], h_sc + (uint64_t)row_off * G,
                                        errcode, errbuf, errsz) &&
             rt_awq_symgptq_repack_slice(st, s, f, iw[i], r0[i], nr[i], c0[i], nc[i], pk->dev_ptr, row_off,
                                         errcode, errbuf, errsz);
        row_off += (uint32_t)nr[i];
    }
    if (ok && st->cu.cuMemcpyHtoDAsync_v2(sc->dev_ptr, h_sc, (size_t)sc_bytes, st->cu.stream) != CUDA_SUCCESS) {
        RT_AWQ_ERR("ERR_CUDA", "AWQ_LOAD_SYMGPTQ_W4: scale upload failed");
        ok = false;
    }
    CUresult sr = rt_cuda_sync(st);
    free(h_sc);
    if (ok && sr != CUDA_SUCCESS) {
        st->poisoned = true;
        RT_AWQ_ERR("ERR_CUDA", "AWQ_LOAD_SYMGPTQ_W4: sync failed");
        return -1;
    }
    if (ok) s->tensors_loaded += (uint64_t)np * 3u;
    return ok ? 1 : -1;
}

/* AWQ_LOAD_SYMGPTQ_MOE_W4 fid layer E e0 I i0 I_full D gu_p gu_s dn_p dn_s:
 * Repacks E symmetric GPTQ experts e0..e0+E-1 of one Qwen3-MoE layer into Q3 W4T layout. */
static int rt_awq_load_symgptq_moe_w4(RtState *st, char **a, char *errcode, char *errbuf, size_t errsz) {
    if (st->cu.is_capturing) { RT_AWQ_ERR("ERR_CAPTURE", "AWQ_LOAD_SYMGPTQ_MOE_W4 outside capture"); return -1; }
    if (!rt_st_cuda_ok(st) || !rt_w4t_supported(st)) {
        RT_AWQ_ERR("ERR_UNSUPPORTED", "AWQ_LOAD_SYMGPTQ_MOE_W4 requires sm_80+ CUDA");
        return -1;
    }
    RtStState *s = rt_st_state(st);
    RtStFile *f = s ? rt_st_file(s, a[0]) : NULL;
    int layer = 0, E = 0, e0 = 0, I = 0, i0 = 0, If = 0, D = 0;
    RtSlot *pgu = NULL, *sgu = NULL, *pdn = NULL, *sdn = NULL;
    if (!f || !rt_parse_int(a[1], &layer) || !rt_parse_int(a[2], &E) || !rt_parse_int(a[3], &e0) ||
        !rt_parse_int(a[4], &I) || !rt_parse_int(a[5], &i0) || !rt_parse_int(a[6], &If) || !rt_parse_int(a[7], &D) ||
        layer < 0 || E < 1 || E > 256 || e0 < 0 || e0 > 4096 ||
        I < 128 || (I & 127) || i0 < 0 || (i0 & 127) || If < 128 || (If & 127) ||
        (uint64_t)i0 + (uint64_t)I > (uint64_t)If ||
        D < 128 || (D & 127) ||
        !rt_l3_slot(st, a[8], false, &pgu) || !rt_l3_slot(st, a[9], false, &sgu) ||
        !rt_l3_slot(st, a[10], false, &pdn) || !rt_l3_slot(st, a[11], false, &sdn)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SYMGPTQ_MOE_W4 expects fid layer E e0 I i0 If D pgu sgu pdn sdn");
        return -1;
    }
    uint32_t uI = (uint32_t)I, uD = (uint32_t)D, uIf = (uint32_t)If, ui0 = (uint32_t)i0;
    uint64_t u2I = 0, guw = 0, dnw = 0, gus = 0, dns = 0;
    uint64_t uE = (uint64_t)(uint32_t)E;
    uint64_t tot_guw = 0, tot_dnw = 0, tot_gus = 0, tot_dns = 0, gus_b = 0, dns_b = 0;
    if (!rt_awq_u64_mul(2u, (uint64_t)uI, &u2I) || u2I > (uint64_t)UINT32_MAX ||
        !rt_awq_u64_mul(u2I, (uint64_t)(uD >> 7), &gus) ||
        !rt_awq_u64_mul((uint64_t)uD, (uint64_t)(uI >> 7), &dns)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SYMGPTQ_MOE_W4: geometry overflow");
        return -1;
    }
    guw = rt_w4t_packed_words((uint32_t)u2I, uD);
    dnw = rt_w4t_packed_words(uD, uI);
    if (!rt_awq_u64_mul(uE, guw, &tot_guw) || !rt_awq_u64_mul(uE, dnw, &tot_dnw) ||
        !rt_awq_u64_mul(uE, gus, &tot_gus) || !rt_awq_u64_mul(uE, dns, &tot_dns) ||
        !rt_awq_u64_mul(tot_gus, 4u, &gus_b) || !rt_awq_u64_mul(tot_dns, 4u, &dns_b) ||
        gus_b > (uint64_t)SIZE_MAX || dns_b > (uint64_t)SIZE_MAX) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SYMGPTQ_MOE_W4: total buffer size overflow");
        return -1;
    }
    if (!rt_l3_fits(pgu, DT_U32, tot_guw) || !rt_l3_fits(sgu, DT_F32, tot_gus) ||
        !rt_l3_fits(pdn, DT_U32, tot_dnw) || !rt_l3_fits(sdn, DT_F32, tot_dns) ||
        (((uint64_t)pgu->dev_ptr & 15ULL) != 0ULL) || (((uint64_t)pdn->dev_ptr & 15ULL) != 0ULL) ||
        rt_l3_overlap(pgu, sgu) || rt_l3_overlap(pgu, pdn) || rt_l3_overlap(pgu, sdn) ||
        rt_l3_overlap(sgu, pdn) || rt_l3_overlap(sgu, sdn) || rt_l3_overlap(pdn, sdn)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SYMGPTQ_MOE_W4: destination buffer shape/alignment mismatch");
        return -1;
    }
    if (!rt_awq_ensure_module(st, errcode, errbuf, errsz)) return -1;
    float *h_gus = (float *)malloc((size_t)gus_b);
    float *h_dns = (float *)malloc((size_t)dns_b);
    if (!h_gus || !h_dns) {
        free(h_gus); free(h_dns);
        RT_AWQ_ERR("ERR_OOM", "AWQ_LOAD_SYMGPTQ_MOE_W4: host scale buffer OOM");
        return -1;
    }
    bool ok = true;
    for (uint64_t e = 0; ok && e < uE; ++e) {
        char pfx[192];
        int iw, iz, isc, igi;
        uint64_t nf, kf;
        int ge = e0 + (int)e;
        CUdeviceptr d_pgu = pgu->dev_ptr + e * guw * 4u;
        CUdeviceptr d_pdn = pdn->dev_ptr + e * dnw * 4u;
        float *e_gus = h_gus + e * gus;
        float *e_dns = h_dns + e * dns;
        static const char *const gu_names[2] = {"gate_proj", "up_proj"};
        for (int k = 0; ok && k < 2; ++k) {
            snprintf(pfx, sizeof(pfx), "model.layers.%d.mlp.experts.%d.%s", layer, ge, gu_names[k]);
            ok = rt_awq_symgptq_lookup(f, pfx, uIf, uD, &iw, &iz, &isc, &igi, &nf, &kf, errcode, errbuf, errsz) &&
                 rt_awq_symgptq_check_sym(f, iz, igi, ui0, uI, 0, uD, errcode, errbuf, errsz) &&
                 rt_awq_symgptq_scales_host(f, isc, ui0, uI, 0, uD, e_gus + (uint64_t)k * uI * (uD >> 7),
                                            errcode, errbuf, errsz) &&
                 rt_awq_symgptq_repack_slice(st, s, f, iw, ui0, uI, 0, uD, d_pgu, (uint32_t)(k * (int)uI),
                                             errcode, errbuf, errsz);
        }
        if (ok) {
            snprintf(pfx, sizeof(pfx), "model.layers.%d.mlp.experts.%d.down_proj", layer, ge);
            ok = rt_awq_symgptq_lookup(f, pfx, uD, uIf, &iw, &iz, &isc, &igi, &nf, &kf, errcode, errbuf, errsz) &&
                 rt_awq_symgptq_check_sym(f, iz, igi, 0, uD, ui0, uI, errcode, errbuf, errsz) &&
                 rt_awq_symgptq_scales_host(f, isc, 0, uD, ui0, uI, e_dns, errcode, errbuf, errsz) &&
                 rt_awq_symgptq_repack_slice(st, s, f, iw, 0, uD, ui0, uI, d_pdn, 0u, errcode, errbuf, errsz);
        }
    }
    if (ok &&
        (st->cu.cuMemcpyHtoDAsync_v2(sgu->dev_ptr, h_gus, (size_t)gus_b, st->cu.stream) != CUDA_SUCCESS ||
         st->cu.cuMemcpyHtoDAsync_v2(sdn->dev_ptr, h_dns, (size_t)dns_b, st->cu.stream) != CUDA_SUCCESS)) {
        RT_AWQ_ERR("ERR_CUDA", "AWQ_LOAD_SYMGPTQ_MOE_W4: scale upload failed");
        ok = false;
    }
    CUresult sr = rt_cuda_sync(st);
    free(h_gus);
    free(h_dns);
    if (ok && sr != CUDA_SUCCESS) {
        st->poisoned = true;
        RT_AWQ_ERR("ERR_CUDA", "AWQ_LOAD_SYMGPTQ_MOE_W4: sync failed");
        return -1;
    }
    if (ok) s->tensors_loaded += uE * 9u;
    return ok ? 1 : -1;
}

/* AWQ_LOAD_SAFETENSORS_AWQ_SLICED fid pk so zo 128 tok1 [..tok8]:
 * TP-sliced streaming AutoAWQ loader ("PREFIX[@r0:nr:c0:nc]"), repacking directly on GPU into W4T L3 layout. */
static int rt_awq_load_safetensors_awq_sliced(RtState *st, char **a, int nargs,
                                              char *errcode, char *errbuf, size_t errsz) {
    if (st->cu.is_capturing) {
        RT_AWQ_ERR("ERR_CAPTURE", "AWQ_LOAD_SAFETENSORS_AWQ_SLICED outside capture");
        return -1;
    }
    if (!rt_st_cuda_ok(st) || !rt_w4t_supported(st)) {
        RT_AWQ_ERR("ERR_UNSUPPORTED", "AWQ_LOAD_SAFETENSORS_AWQ_SLICED requires sm_80+ CUDA");
        return -1;
    }
    RtStState *s = rt_st_state(st);
    RtStFile *f = s ? rt_st_file(s, a[0]) : NULL;
    RtSlot *pk = NULL, *so = NULL, *zo = NULL;
    int gsz = 0, np = nargs - 5;
    if (!f || np < 1 || np > 8 ||
        !rt_l3_slot(st, a[1], false, &pk) || !rt_l3_slot(st, a[2], false, &so) ||
        !rt_l3_slot(st, a[3], false, &zo) || !rt_parse_int(a[4], &gsz) || gsz != 128) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS_AWQ_SLICED expects fid pk so zo 128 tok1 [..tok8]");
        return -1;
    }
    if (rt_l3_overlap(pk, so) || rt_l3_overlap(pk, zo) || rt_l3_overlap(so, zo) ||
        (((uint64_t)pk->dev_ptr & 15ULL) != 0ULL) || (((uint64_t)so->dev_ptr & 3ULL) != 0ULL)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS_AWQ_SLICED: overlapping/misaligned outputs");
        return -1;
    }
    if (!rt_awq_ensure_module(st, errcode, errbuf, errsz)) return -1;

    int iw[8], iz[8], isc[8];
    uint64_t r0[8], nr[8], c0[8], nc[8], nf[8], kf[8];
    uint64_t K = 0, tot_n = 0;
    size_t max_qw_b = 0, max_qz_b = 0, max_sc_b = 0;
    char tname[560];
    for (int i = 0; i < np; ++i) {
        char pfx[512];
        bool sliced = false;
        if (!rt_awq_parse_sym_tok(a[5 + i], pfx, sizeof(pfx), &sliced, &r0[i], &nr[i], &c0[i], &nc[i])) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS_AWQ_SLICED: invalid token");
            return -1;
        }
        snprintf(tname, sizeof(tname), "%s.qweight", pfx); iw[i] = rt_st_lookup(f, tname);
        snprintf(tname, sizeof(tname), "%s.qzeros", pfx);  iz[i] = rt_st_lookup(f, tname);
        snprintf(tname, sizeof(tname), "%s.scales", pfx);  isc[i] = rt_st_lookup(f, tname);
        if (iw[i] < 0 || iz[i] < 0 || isc[i] < 0) {
            RT_AWQ_ERR("ERR_NOT_FOUND", "AWQ_LOAD_SAFETENSORS_AWQ_SLICED: missing tensors for %.200s", pfx);
            return -1;
        }
        const RtStTensor *tw = &f->tensors[iw[i]], *tz = &f->tensors[iz[i]], *ts = &f->tensors[isc[i]];
        int rtw = rt_st_dtypes[tw->dtype].rt, rtz = rt_st_dtypes[tz->dtype].rt, rts = rt_st_dtypes[ts->dtype].rt;
        if (tw->rank != 2 || tz->rank != 2 || ts->rank != 2 ||
            (rtw != DT_I32 && rtw != DT_U32) || (rtz != DT_I32 && rtz != DT_U32) ||
            rts < 0 || rt_awq_scale_dt_code((RtDtype)rts) < 0) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS_AWQ_SLICED: bad rank/dtype for %.200s", pfx);
            return -1;
        }
        kf[i] = tw->shape[0];
        if (!rt_awq_u64_mul(tw->shape[1], 8u, &nf[i]) ||
            kf[i] < 128u || (kf[i] & 127u) || nf[i] < 8u || (nf[i] & 7u) ||
            tz->shape[0] != (kf[i] >> 7) || tz->shape[1] != (nf[i] >> 3) ||
            ts->shape[0] != (kf[i] >> 7) || ts->shape[1] != nf[i]) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS_AWQ_SLICED: bad tensor shapes for %.200s", pfx);
            return -1;
        }
        if (!sliced) { r0[i] = 0; nr[i] = nf[i]; c0[i] = 0; nc[i] = kf[i]; }
        if (nr[i] < 8u || (nr[i] & 7u) || (r0[i] & 7u) || nc[i] < 128u || (nc[i] & 127u) || (c0[i] & 127u) ||
            r0[i] > nf[i] || nr[i] > nf[i] - r0[i] || c0[i] > kf[i] || nc[i] > kf[i] - c0[i]) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS_AWQ_SLICED: invalid slice for %.200s", pfx);
            return -1;
        }
        if (i == 0) K = nc[i];
        else if (nc[i] != K) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS_AWQ_SLICED: mismatched K");
            return -1;
        }
        if (!rt_awq_u64_add(tot_n, nr[i], &tot_n)) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS_AWQ_SLICED: total N overflow");
            return -1;
        }
        uint64_t wb = 0, zb = 0, sb = 0, es = (uint64_t)rt_st_dtypes[ts->dtype].size;
        if (!rt_awq_u64_mul(nc[i], (nr[i] >> 3) * 4u, &wb) ||
            !rt_awq_u64_mul(nc[i] >> 7, (nr[i] >> 3) * 4u, &zb) ||
            !rt_awq_u64_mul(nc[i] >> 7, nr[i] * es, &sb) ||
            wb > (uint64_t)SIZE_MAX || zb > (uint64_t)SIZE_MAX || sb > (uint64_t)SIZE_MAX) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS_AWQ_SLICED: slice byte overflow");
            return -1;
        }
        if ((size_t)wb > max_qw_b) max_qw_b = (size_t)wb;
        if ((size_t)zb > max_qz_b) max_qz_b = (size_t)zb;
        if ((size_t)sb > max_sc_b) max_sc_b = (size_t)sb;
    }
    uint64_t G = K >> 7, out_sc_need = 0;
    if (K > (uint64_t)UINT32_MAX || G > 65535u || tot_n > (uint64_t)UINT32_MAX - 15u ||
        !rt_awq_u64_mul(tot_n, G, &out_sc_need) ||
        out_sc_need > (uint64_t)INT32_MAX * 256ULL) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS_AWQ_SLICED: output geometry overflow");
        return -1;
    }
    uint32_t uNtot = (uint32_t)tot_n, uK = (uint32_t)K, uG = (uint32_t)G;
    uint64_t pk_need = rt_w4t_packed_words(uNtot, uK);
    if (!rt_l3_fits(pk, DT_U32, pk_need) || !rt_l3_fits(so, DT_F32, out_sc_need) || !rt_l3_fits(zo, DT_U8, out_sc_need)) {
        RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS_AWQ_SLICED: destination buffer too small");
        return -1;
    }
    if (!rt_awq_ensure_buf(st, &g_awq_scratch.qw_buf, &g_awq_scratch.qw_alloc, max_qw_b) ||
        !rt_awq_ensure_buf(st, &g_awq_scratch.qz_buf, &g_awq_scratch.qz_alloc, max_qz_b) ||
        !rt_awq_ensure_buf(st, &g_awq_scratch.sc_buf, &g_awq_scratch.sc_alloc, max_sc_b)) {
        RT_AWQ_ERR("ERR_OOM", "AWQ_LOAD_SAFETENSORS_AWQ_SLICED: scratch GPU alloc failed");
        return -1;
    }
    uint32_t row_off = 0;
    CUdeviceptr ppk = pk->dev_ptr, pso = so->dev_ptr, pzo = zo->dev_ptr;
    for (int i = 0; i < np; ++i) {
        const RtStTensor *tw = &f->tensors[iw[i]], *tz = &f->tensors[iz[i]], *ts = &f->tensors[isc[i]];
        const RtStShard *shw = &f->shards[tw->shard], *shz = &f->shards[tz->shard], *shs = &f->shards[ts->shard];
        uint64_t es = (uint64_t)rt_st_dtypes[ts->dtype].size;
        uint64_t qw_row_b = 0, qw_copy_b = 0, qw_col_b = 0;
        uint64_t qz_row_b = 0, qz_copy_b = 0, qz_col_b = 0;
        uint64_t sc_row_b = 0, sc_copy_b = 0, sc_col_b = 0;
        uint64_t qw_base = 0, qw_c0 = 0, qw_off = 0;
        uint64_t qz_base = 0, qz_c0 = 0, qz_off = 0;
        uint64_t sc_base = 0, sc_c0 = 0, sc_off = 0;
        if (!rt_awq_u64_mul(tw->shape[1], 4u, &qw_row_b) || !rt_awq_u64_mul(nr[i] >> 3, 4u, &qw_copy_b) ||
            !rt_awq_u64_mul(r0[i] >> 3, 4u, &qw_col_b) ||
            !rt_awq_u64_mul(tz->shape[1], 4u, &qz_row_b) || !rt_awq_u64_mul(nr[i] >> 3, 4u, &qz_copy_b) ||
            !rt_awq_u64_mul(r0[i] >> 3, 4u, &qz_col_b) ||
            !rt_awq_u64_mul(ts->shape[1], es, &sc_row_b) || !rt_awq_u64_mul(nr[i], es, &sc_copy_b) ||
            !rt_awq_u64_mul(r0[i], es, &sc_col_b) ||
            !rt_awq_u64_add(shw->data_off, tw->begin, &qw_base) || !rt_awq_u64_mul(c0[i], qw_row_b, &qw_c0) ||
            !rt_awq_u64_add(qw_base, qw_c0, &qw_off) ||
            !rt_awq_u64_add(shz->data_off, tz->begin, &qz_base) || !rt_awq_u64_mul(c0[i] >> 7, qz_row_b, &qz_c0) ||
            !rt_awq_u64_add(qz_base, qz_c0, &qz_off) ||
            !rt_awq_u64_add(shs->data_off, ts->begin, &sc_base) || !rt_awq_u64_mul(c0[i] >> 7, sc_row_b, &sc_c0) ||
            !rt_awq_u64_add(sc_base, sc_c0, &sc_off)) {
            RT_AWQ_ERR("ERR_INVALID_ARG", "AWQ_LOAD_SAFETENSORS_AWQ_SLICED: shard offset overflow");
            return -1;
        }
        if (!rt_st_upload_strided_rows(st, s, shw, qw_off, nc[i], qw_row_b, qw_col_b, qw_copy_b, qw_copy_b,
                                       g_awq_scratch.qw_buf, errcode, errbuf, errsz) ||
            !rt_st_upload_strided_rows(st, s, shz, qz_off, nc[i] >> 7, qz_row_b, qz_col_b, qz_copy_b, qz_copy_b,
                                       g_awq_scratch.qz_buf, errcode, errbuf, errsz) ||
            !rt_st_upload_strided_rows(st, s, shs, sc_off, nc[i] >> 7, sc_row_b, sc_col_b, sc_copy_b, sc_copy_b,
                                       g_awq_scratch.sc_buf, errcode, errbuf, errsz)) {
            return -1;
        }
        uint32_t uN = (uint32_t)nr[i];
        uint32_t usdt = (uint32_t)rt_awq_scale_dt_code((RtDtype)rt_st_dtypes[ts->dtype].rt);
        void *p1[] = {&g_awq_scratch.qw_buf, &ppk, &uN, &uK, &row_off};
        unsigned gx1 = (unsigned)(((uN >> 3) + 7u) >> 3);
        if (rt_awq_launch3(st, RT_AWQ_FN_REPACK_AWQ_QW, gx1, uG, 1u, 256u, p1, errcode, errbuf, errsz) < 0) return -1;
        void *p2[] = {&g_awq_scratch.qz_buf, &g_awq_scratch.sc_buf, &usdt, &pso, &pzo, &uN, &uG, &uNtot, &row_off};
        unsigned gx2 = (unsigned)(((uint64_t)uN * (uint64_t)uG + 255u) / 256u);
        if (rt_awq_launch3(st, RT_AWQ_FN_REPACK_AWQ_SZ, gx2, 1u, 1u, 256u, p2, errcode, errbuf, errsz) < 0) return -1;
        row_off += uN;
    }
    if (rt_cuda_sync(st) != CUDA_SUCCESS) {
        st->poisoned = true;
        RT_AWQ_ERR("ERR_CUDA", "AWQ_LOAD_SAFETENSORS_AWQ_SLICED: sync failed");
        return -1;
    }
    s->tensors_loaded += (uint64_t)np * 3u;
    return 1;
}

/* Returns 1 handled OK, -1 handled error, 0 not an AWQ_ verb. */
static int rt_cuda_awq_try_dispatch(RtState *st, const char *verb, char **toks, int ntoks,
                                    char *payload, size_t psz, char *errcode, char *errbuf, size_t errsz) {
    if (strncmp(verb, "AWQ_", 4) != 0) return 0;
    payload[0] = '\0';
    if (!rt_l3_supported(st)) {
        RT_AWQ_ERR("ERR_UNSUPPORTED", "AWQ/GPTQ kernels require an sm_80+ NVIDIA CUDA device");
        return -1;
    }
    int nargs = ntoks - 3;
    char **a = toks + 3;
    if (strcmp(verb, "AWQ_PREPARE") == 0) {
        if (nargs != 0) { RT_AWQ_ERR("ERR_PARSE", "AWQ_PREPARE expects 0 args"); return -1; }
        return rt_awq_ensure_module(st, errcode, errbuf, errsz) &&
               rt_l3_ensure_module(st, errcode, errbuf, errsz) &&
#ifdef ALIEN_ML_RT_CUDA_QWEN3_MOE_H
               rt_q3_ensure_module(st, errcode, errbuf, errsz) &&
#endif
               rt_w4t_ensure_module(st, errcode, errbuf, errsz) ? 1 : -1;
    }
    if (strcmp(verb, "AWQ_PLAN") == 0) {
        if (nargs != 3) { RT_AWQ_ERR("ERR_PARSE", "AWQ_PLAN expects 3 args"); return -1; }
        return rt_awq_plan(st, a, payload, psz, errcode, errbuf, errsz);
    }
    if (strcmp(verb, "AWQ_REPACK_AWQ") == 0) {
        if (nargs != 10) { RT_AWQ_ERR("ERR_PARSE", "AWQ_REPACK_AWQ expects 10 args"); return -1; }
        return rt_awq_repack_awq(st, a, errcode, errbuf, errsz);
    }
    if (strcmp(verb, "AWQ_REPACK_GPTQ") == 0) {
        if (nargs != 13) { RT_AWQ_ERR("ERR_PARSE", "AWQ_REPACK_GPTQ expects 13 args"); return -1; }
        return rt_awq_repack_gptq(st, a, errcode, errbuf, errsz);
    }
    if (strcmp(verb, "AWQ_LOAD_SAFETENSORS_AWQ") == 0) {
        return rt_awq_load_safetensors(st, false, a, nargs, errcode, errbuf, errsz);
    }
    if (strcmp(verb, "AWQ_LOAD_SAFETENSORS_AWQ_SLICED") == 0) {
        return rt_awq_load_safetensors_awq_sliced(st, a, nargs, errcode, errbuf, errsz);
    }
    if (strcmp(verb, "AWQ_LOAD_SAFETENSORS_GPTQ") == 0) {
        return rt_awq_load_safetensors(st, true, a, nargs, errcode, errbuf, errsz);
    }
    if (strcmp(verb, "AWQ_LOAD_SYMGPTQ_W4") == 0) {
        return rt_awq_load_symgptq_w4(st, a, nargs, errcode, errbuf, errsz);
    }
    if (strcmp(verb, "AWQ_LOAD_SYMGPTQ_MOE_W4") == 0) {
        if (nargs != 12) { RT_AWQ_ERR("ERR_PARSE", "AWQ_LOAD_SYMGPTQ_MOE_W4 expects 12 args"); return -1; }
        return rt_awq_load_symgptq_moe_w4(st, a, errcode, errbuf, errsz);
    }
    if (strcmp(verb, "AWQ_W4_GEMM") == 0) {
        if (nargs != 14) { RT_AWQ_ERR("ERR_PARSE", "AWQ_W4_GEMM expects 14 args"); return -1; }
        return rt_awq_w4_gemm(st, a, errcode, errbuf, errsz);
    }
    if (strcmp(verb, "AWQ_W4_DEQUANT") == 0) {
        if (nargs != 7) { RT_AWQ_ERR("ERR_PARSE", "AWQ_W4_DEQUANT expects 7 args"); return -1; }
        return rt_awq_w4_dequant(st, a, errcode, errbuf, errsz);
    }
    if (strcmp(verb, "AWQ_QKNORM_ROPE_KV_WRITE_FP8") == 0) {
        if (nargs != 17) { RT_AWQ_ERR("ERR_PARSE", "AWQ_QKNORM_ROPE_KV_WRITE_FP8 expects 17 args"); return -1; }
        return rt_awq_qknorm_rope_kv_fp8(st, a, errcode, errbuf, errsz);
    }
    if (strcmp(verb, "AWQ_TRIM_SCRATCH") == 0) {
        if (nargs != 0) { RT_AWQ_ERR("ERR_PARSE", "AWQ_TRIM_SCRATCH expects 0 args"); return -1; }
        if (st->cu.is_capturing) { RT_AWQ_ERR("ERR_CAPTURE", "AWQ_TRIM_SCRATCH not allowed during capture"); return -1; }
        rt_awq_trim_scratch(st);
        return 1;
    }
    RT_AWQ_ERR("ERR_PARSE", "unknown AWQ verb");
    return -1;
}

#endif /* ALIEN_ML_RT_CUDA_AWQ_GPTQ_H */
