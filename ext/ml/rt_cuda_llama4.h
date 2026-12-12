#ifndef ALIEN_ML_RT_CUDA_LLAMA4_H
#define ALIEN_ML_RT_CUDA_LLAMA4_H

/* -------------------------------------------------------------------------
 * Llama-4 (Scout / Maverick) serving kernels (Wave 6): iRoPE attention and the sigmoid top-1 MoE router
 * (lib/ml/llama4_maverick_tp8.aln drives them).
 *
 * iRoPE: Llama-4 interleaves chunked-local RoPE layers with global NoPE layers (config no_rope_layers[l] == 1: RoPE).
 *   RoPE layers  rotate q / k as complex pairs (2i, 2i + 1) (transformers' apply_rotary_emb, view_as_complex), apply
 *                the optional weightless L2 QK-norm (use_qk_norm; Scout only) and attend inside their chunk:
 *                key j is visible to query i iff j <= i and j / chunk == i / chunk (attention_chunk_size 8192).
 *   NoPE layers  skip RoPE, attend to every earlier position and, with attn_temperature_tuning, scale the query by
 *                log1p(floor((pos + 1) / floor_scale)) * attn_scale + 1 (pos >= floor_scale - 1 only).
 * Every bf16 rounding of transformers' Llama4TextAttention is reproduced (after RoPE, after the L2 norm, after the
 * temperature). K / V live in the paged pools [blocks, H_kv, 16, 128] of PAGED_ATTN_DECODE; decode attention of the
 * chunked layers runs PAGED_ATTN_DECODE on block-table suffixes (L4_CHUNK_TABLE), prefill attention runs L4_ATTN.
 * MoE: Llama4TextMoe routes every token to its top-1 expert and scales the expert INPUT by bf16(sigmoid(logit))
 *   (routed_in = x * score, rounded to bf16) before the SwiGLU expert, plus an always-on shared expert.
 * Checkpoint: compressed-tensors pack-quantized INT4 (group 128, symmetric) MLPs are repacked on the GPU into W4T
 *   (L4_LOAD_W4), for routed experts, the shared expert and the dense FFN layers alike.
 *
 * RPC verbs (rt_cuda_llama4_try_dispatch). Launch verbs are stream-ordered and CUDA-Graph capturable once L4_PREPARE
 * has run; ROPE_TABLE and the loader are synchronous and rejected during capture. Every slot is bounds-, dtype- and
 * (where vectorized) 16-byte-alignment-checked with overflow-checked products, and outputs may not alias inputs.
 *   L4_PREPARE
 *   L4_ROPE_TABLE cos sin P half theta          f32 [P, half] angle tables (transformers' f32 inv_freq / angles)
 *   L4_QKV_PREP qkv cos sin pos slots q_out kc vc T hq hkv P flags floor_scale attn_scale eps
 *       per row of the fused projection [q (hq x 128) | k (hkv x 128) | v (hkv x 128)]: flags 1 = RoPE at pos[t],
 *       2 = L2 QK-norm, 4 = NoPE temperature on q; q_out [T, hq * 128]; K / V written at slots[t] (< 0: none)
 *   L4_CHUNK_TABLE bt alen bt_out len_out B mbps chunk
 *       decode window of the chunked layers: bt_out = bt shifted by ((alen - 1) / chunk * chunk) / 16 blocks,
 *       len_out = alen - that start (chunk % 16 == 0)
 *   L4_ATTN q kc vc bt rowseq pos out T hq hkv mbps nseq chunk scale
 *       row t of sequence rowseq[t] at position pos[t] attends keys [ws, pos[t]] through block table bt [nseq, mbps]
 *       (ws = pos / chunk * chunk when chunk > 0, else 0); mma.sync tiles of 16 rows x 32 keys, P split into bf16
 *       hi + lo, f32 online softmax; out [T, hq * 128]
 *   L4_ROUTE logits x xs ids wts T E D K         top-1 (K = 1) of the bf16-rounded f32 logits, xs = bf16(x * score)
 *   L4_LOAD_W4 fid prefix E e0 I i0 I_full D gu_p gu_s dn_p dn_s   (see rt_l4_load_w4)
 * The host side reuses the DeepSeek header's slot / loader helpers (rt_ds_*; rt_cuda_deepseek_mla.h is included
 * first by alien_ml_rt.c).
 *
 * RT_L4_PTX is generated from the CUDA C reference source kept in the `#if 0` block below
 * (nvcc 12.8 -std=c++17 -arch=sm_80 -ptx -O3, ".version" pinned to 7.0; tools/scripts/verify-ptx-repro.aln reproduces
 * it; ptxas -arch=sm_80/sm_90 -v: 0 bytes stack frame, 0 spill stores, 0 spill loads for every entry).
 * ------------------------------------------------------------------------- */

#include "rt_common.h"

#if 0
---- l4_kernels.cu (CUDA C reference source of RT_L4_PTX) ----
// Alien-ML Llama-4 (Scout / Maverick) iRoPE attention and sigmoid top-1 MoE kernels (CUDA C reference source for
// RT_L4_PTX). Device-only build: nvcc -std=c++17 -arch=sm_80 -ptx -O3 l4_kernels.cu, ".version" pinned to 7.0.
// Head dimension 128; K / V caches use the paged layout [blocks, H_kv, 16, 128] (bf16).

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned long long u64;
typedef int i32;

#define L4_HD 128u
#define L4_HALF 64u
#define L4_BR 16u
#define L4_BC 32u
#define L4_KS 136u

struct __align__(8) l4_u2 { u32 x, y; };
struct __align__(16) l4_u4 { u32 x, y, z, w; };

extern "C" __device__ float __nv_log1pf(float);
extern "C" __device__ float __nv_expf(float);

static __device__ __forceinline__ u32 l4_tid() { u32 r; asm("mov.u32 %0, %%tid.x;" : "=r"(r)); return r; }
static __device__ __forceinline__ u32 l4_ntid() { u32 r; asm("mov.u32 %0, %%ntid.x;" : "=r"(r)); return r; }
static __device__ __forceinline__ u32 l4_bx() { u32 r; asm("mov.u32 %0, %%ctaid.x;" : "=r"(r)); return r; }
static __device__ __forceinline__ u32 l4_by() { u32 r; asm("mov.u32 %0, %%ctaid.y;" : "=r"(r)); return r; }
static __device__ __forceinline__ void l4_bar() { asm volatile("bar.sync 0;" ::: "memory"); }
static __device__ __forceinline__ float l4_bits_f(u32 x) { float r; asm("mov.b32 %0, %1;" : "=f"(r) : "r"(x)); return r; }
static __device__ __forceinline__ u32 l4_f_bits(float x) { u32 r; asm("mov.b32 %0, %1;" : "=r"(r) : "f"(x)); return r; }
static __device__ __forceinline__ float l4_ninf() { return l4_bits_f(0xff800000u); }
static __device__ __forceinline__ u16 l4_f2bf(float x) { u16 r; asm("cvt.rn.bf16.f32 %0, %1;" : "=h"(r) : "f"(x)); return r; }
static __device__ __forceinline__ float l4_bf2f(u16 h) { return l4_bits_f(((u32)h) << 16); }
static __device__ __forceinline__ float l4_round_bf(float x) { return l4_bf2f(l4_f2bf(x)); }
static __device__ __forceinline__ float l4_lo(u32 w) { return l4_bits_f(w << 16); }
static __device__ __forceinline__ float l4_hi(u32 w) { return l4_bits_f(w & 0xffff0000u); }
// bf16 pair: lo in bits 0..15, hi in bits 16..31.
static __device__ __forceinline__ u32 l4_pack(float lo, float hi) {
    u32 r; asm("cvt.rn.bf16x2.f32 %0, %1, %2;" : "=r"(r) : "f"(hi), "f"(lo)); return r;
}
static __device__ __forceinline__ float l4_mul(float a, float b) { float r; asm("mul.rn.f32 %0, %1, %2;" : "=f"(r) : "f"(a), "f"(b)); return r; }
static __device__ __forceinline__ float l4_add(float a, float b) { float r; asm("add.rn.f32 %0, %1, %2;" : "=f"(r) : "f"(a), "f"(b)); return r; }
static __device__ __forceinline__ float l4_sub(float a, float b) { float r; asm("sub.rn.f32 %0, %1, %2;" : "=f"(r) : "f"(a), "f"(b)); return r; }
static __device__ __forceinline__ float l4_div(float a, float b) { float r; asm("div.rn.f32 %0, %1, %2;" : "=f"(r) : "f"(a), "f"(b)); return r; }
static __device__ __forceinline__ float l4_sqrt(float a) { float r; asm("sqrt.rn.f32 %0, %1;" : "=f"(r) : "f"(a)); return r; }
static __device__ __forceinline__ float l4_floor(float a) { float r; asm("cvt.rmi.f32.f32 %0, %1;" : "=f"(r) : "f"(a)); return r; }
static __device__ __forceinline__ float l4_ex2(float a) { float r; asm("ex2.approx.ftz.f32 %0, %1;" : "=f"(r) : "f"(a)); return r; }
static __device__ __forceinline__ float l4_max(float a, float b) { float r; asm("max.f32 %0, %1, %2;" : "=f"(r) : "f"(a), "f"(b)); return r; }
static __device__ __forceinline__ float l4_shfl(float v, int m) {
    u32 r;
    asm volatile("shfl.sync.bfly.b32 %0, %1, %2, 31, -1;" : "=r"(r) : "r"(l4_f_bits(v)), "r"(m));
    return l4_bits_f(r);
}
static __device__ __forceinline__ u32 l4_shfl_u(u32 v, int m) {
    u32 r;
    asm volatile("shfl.sync.bfly.b32 %0, %1, %2, 31, -1;" : "=r"(r) : "r"(v), "r"(m));
    return r;
}
static __device__ __forceinline__ float l4_warp_sum(float x) {
    for (int m = 16; m >= 1; m >>= 1) x += l4_shfl(x, m);
    return x;
}
// c += a (16x16 bf16, row) * b (16x8 bf16, col), f32 accumulate.
static __device__ __forceinline__ void l4_mma(float (&c)[4], const u32 (&a)[4], u32 b0, u32 b1) {
    asm volatile("mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%0,%1,%2,%3}, {%4,%5,%6,%7}, {%8,%9}, "
                 "{%0,%1,%2,%3};"
                 : "+f"(c[0]), "+f"(c[1]), "+f"(c[2]), "+f"(c[3])
                 : "r"(a[0]), "r"(a[1]), "r"(a[2]), "r"(a[3]), "r"(b0), "r"(b1));
}

// HF Llama-4 query / key post-processing of one 128-wide head held as 4 values per lane (dims 4 lane .. 4 lane + 3,
// i.e. complex pairs 2 lane and 2 lane + 1). flags: 1 = interleaved complex RoPE at the angle row cs / sn (rounded to
// bf16 like apply_rotary_emb's type_as), 2 = Llama4TextL2Norm (x * rsqrt(mean(x^2) + eps), no weight, rounded),
// 4 = scale by tscale (NoPE temperature tuning, rounded). Every step rounds to bf16 exactly where the reference does.
static __device__ __forceinline__ void l4_head_post(float (&x)[4], u32 flags, const float *cs, const float *sn,
                                                    u32 lane, float tscale, float eps) {
    if (flags & 1u) {
#pragma unroll
        for (u32 j = 0; j < 2u; ++j) {
            const float c = cs[2u * lane + j], s = sn[2u * lane + j];
            const float a = x[2u * j], b = x[2u * j + 1u];
            x[2u * j] = l4_round_bf(l4_sub(l4_mul(a, c), l4_mul(b, s)));
            x[2u * j + 1u] = l4_round_bf(l4_add(l4_mul(a, s), l4_mul(b, c)));
        }
    }
    if (flags & 2u) {
        float ss = 0.0f;
#pragma unroll
        for (u32 j = 0; j < 4u; ++j) ss += x[j] * x[j];
        ss = l4_warp_sum(ss);
        const float inv = l4_div(1.0f, l4_sqrt(l4_div(ss, (float)L4_HD) + eps));
#pragma unroll
        for (u32 j = 0; j < 4u; ++j) x[j] = l4_round_bf(l4_mul(x[j], inv));
    }
    if (flags & 4u) {
#pragma unroll
        for (u32 j = 0; j < 4u; ++j) x[j] = l4_round_bf(l4_mul(x[j], tscale));
    }
}

// One token row per block (4 warps): the fused projection row [q (hq heads) | k (hkv) | v (hkv)] (bf16, head dim 128)
// becomes q_out [T, hq * 128] and the row's K / V cache entries at slots[t] (paged [blocks, hkv, 16, 128]; a negative
// or out-of-range slot writes nothing). RoPE layers (flags & 1) rotate q and k with the f32 angle tables cos_t / sin_t
// [P, 64] at pos[t]; L2 QK-norm (flags & 2) follows RoPE; NoPE layers with temperature tuning (flags & 4) scale q by
// log1p(floor((pos + 1) / floor_scale)) * attn_scale + 1 (f32, as transformers' Llama4TextAttention).
extern "C" __global__ void __launch_bounds__(128)
l4_qkv_prep(const u16 *__restrict__ qkv, const float *__restrict__ cos_t, const float *__restrict__ sin_t,
            const i32 *__restrict__ pos, const i32 *__restrict__ slots, u16 *__restrict__ q_out,
            u16 *__restrict__ kc, u16 *__restrict__ vc, u32 hq, u32 hkv, u32 P, u32 nslots, u32 flags,
            float floor_scale, float attn_scale, float eps) {
    const u32 t = l4_bx(), tid = l4_tid(), lane = tid & 31u, warp = tid >> 5;
    const u32 width = (hq + 2u * hkv) * L4_HD;
    const u16 *row = qkv + (u64)t * width;
    const i32 p = pos[t];
    const bool pvalid = p >= 0 && (u32)p < P;
    const i32 slot = slots[t];
    const bool wkv = slot >= 0 && (u32)slot < nslots;
    const u64 blk = wkv ? (u64)((u32)slot >> 4) : 0ull, off = wkv ? (u64)((u32)slot & 15u) : 0ull;
    float tscale = 1.0f;
    if ((flags & 4u) && p >= 0)
        tscale = l4_add(l4_mul(__nv_log1pf(l4_floor(l4_div(l4_add((float)p, 1.0f), floor_scale))), attn_scale), 1.0f);
    const u32 rope = pvalid ? (flags & 1u) : 0u;
    const float *cs = cos_t + (pvalid ? (u64)(u32)p * L4_HALF : 0ull);
    const float *sn = sin_t + (pvalid ? (u64)(u32)p * L4_HALF : 0ull);
    for (u32 h = warp; h < hq + hkv; h += 4u) {
        const bool is_q = h < hq;
        if (!is_q && !wkv) continue;
        const l4_u2 w = *(const l4_u2 *)(row + (u64)h * L4_HD + 4u * lane);
        float x[4] = {l4_lo(w.x), l4_hi(w.x), l4_lo(w.y), l4_hi(w.y)};
        l4_head_post(x, rope | (flags & 2u) | (is_q ? (flags & 4u) : 0u), cs, sn, lane, tscale, eps);
        l4_u2 o;
        o.x = l4_pack(x[0], x[1]);
        o.y = l4_pack(x[2], x[3]);
        if (is_q) {
            *(l4_u2 *)(q_out + ((u64)t * hq + h) * L4_HD + 4u * lane) = o;
        } else {
            *(l4_u2 *)(kc + ((blk * hkv + (h - hq)) * 16ull + off) * L4_HD + 4u * lane) = o;
        }
    }
    if (!wkv) return;
    for (u32 h = warp; h < hkv; h += 4u) {
        const l4_u2 w = *(const l4_u2 *)(row + (u64)(hq + hkv + h) * L4_HD + 4u * lane);
        *(l4_u2 *)(vc + ((blk * hkv + h) * 16ull + off) * L4_HD + 4u * lane) = w;
    }
}

// Decode chunk tables for the chunked-local (RoPE) layers: row b attends its last alen[b] positions in full layers and
// the positions of its current chunk, [c0, alen - 1] with c0 = (alen - 1) / chunk * chunk, in chunked ones. Since
// chunk is a multiple of the 16-token block, that window is a block-table suffix: bt_out[b] = bt[b] shifted by
// c0 / 16 blocks (-1 past the end), len_out[b] = alen[b] - c0 (0 for idle rows).
extern "C" __global__ void __launch_bounds__(128)
l4_chunk_table(const i32 *__restrict__ bt, const i32 *__restrict__ alen, i32 *__restrict__ bt_out,
               i32 *__restrict__ len_out, u32 mbps, u32 chunk) {
    const u32 b = l4_bx(), tid = l4_tid();
    const i32 len = alen[b];
    const u32 c0 = len > 0 ? ((u32)(len - 1) / chunk) * chunk : 0u;
    const u32 shift = c0 >> 4;
    const u64 base = (u64)b * mbps;
    for (u32 i = tid; i < mbps; i += 128u) bt_out[base + i] = (u64)i + shift < (u64)mbps ? bt[base + i + shift] : -1;
    if (tid == 0u) len_out[b] = len > 0 ? len - (i32)c0 : 0;
}

// Row metadata of one query row for the attention tile: sequence, first and last attended key (last < first: none).
struct l4_rowinfo { i32 seq, k0, k1; };

static __device__ __forceinline__ l4_rowinfo l4_row(const i32 *rowseq, const i32 *pos, u32 r, u32 T, u32 nseq,
                                                    u32 chunk, u32 cap) {
    l4_rowinfo ri;
    ri.seq = -1; ri.k0 = 0; ri.k1 = -1;
    if (r >= T) return ri;
    const i32 s = rowseq[r], p = pos[r];
    if (s < 0 || (u32)s >= nseq || p < 0 || (u32)p >= cap) return ri;
    ri.seq = s;
    ri.k1 = p;
    ri.k0 = chunk ? (i32)(((u32)p / chunk) * chunk) : 0;
    return ri;
}

// Stages keys [kb, kb + 32) of sequence seq (K and V of KV head kvh) into shared memory; missing keys are zeros.
static __device__ __forceinline__ void l4_stage_kv(u16 *ks, u16 *vs, const u16 *kc, const u16 *vc, const i32 *btrow,
                                                   i32 kb, i32 kend, u32 hkv, u32 kvh, u32 nblocks, u32 tid, u32 nt) {
    for (u32 idx = tid; idx < 2u * L4_BC * 16u; idx += nt) {
        const u32 which = idx >> 9, rem = idx & 511u, j = rem >> 4, c = rem & 15u;
        const i32 key = kb + (i32)j;
        l4_u4 v; v.x = 0u; v.y = 0u; v.z = 0u; v.w = 0u;
        if (key < kend) {
            const i32 blk = btrow[(u32)key >> 4];
            if (blk >= 0 && (u32)blk < nblocks) {
                const u16 *src = (which ? vc : kc) + (((u64)(u32)blk * hkv + kvh) * 16ull + ((u32)key & 15u)) * L4_HD;
                v = *(const l4_u4 *)(src + c * 8u);
            }
        }
        *(l4_u4 *)((which ? vs : ks) + j * L4_KS + c * 8u) = v;
    }
}

// S = Q K^T for one 32-key tile (4 n8 tiles), masked and scaled to base 2; returns the tile's row maxima.
static __device__ __forceinline__ void l4_scores(float (&s)[4][4], const u32 (&qa)[8][4], const u16 *ks, u32 g,
                                                 u32 tq, i32 kb, const l4_rowinfo (&ri)[2], i32 seg, float c2) {
#pragma unroll
    for (u32 nt = 0; nt < 4u; ++nt) {
        s[nt][0] = 0.0f; s[nt][1] = 0.0f; s[nt][2] = 0.0f; s[nt][3] = 0.0f;
        const u16 *kr = ks + (nt * 8u + g) * L4_KS + 2u * tq;
#pragma unroll
        for (u32 kk = 0; kk < 8u; ++kk) {
            const u32 b0 = *(const u32 *)(kr + kk * 16u), b1 = *(const u32 *)(kr + kk * 16u + 8u);
            l4_mma(s[nt], qa[kk], b0, b1);
        }
#pragma unroll
        for (u32 e = 0; e < 4u; ++e) {
            const l4_rowinfo r = ri[e >> 1];
            const i32 key = kb + (i32)(nt * 8u + 2u * tq + (e & 1u));
            const bool ok = r.seq == seg && key >= r.k0 && key <= r.k1;
            s[nt][e] = ok ? s[nt][e] * c2 : l4_ninf();
        }
    }
}

// O += P V for one 32-key tile with P split into bf16 hi + lo parts (f32-level precision).
static __device__ __forceinline__ void l4_pv(float (&o)[16][4], const float (&s)[4][4], const u16 *vs, u32 g, u32 tq) {
#pragma unroll
    for (u32 j = 0; j < 2u; ++j) {
        u32 ah[4], al[4];
#pragma unroll
        for (u32 h = 0; h < 2u; ++h) {
            const float *pp = s[2u * j + h];
            const u32 h0 = l4_pack(pp[0], pp[1]), h1 = l4_pack(pp[2], pp[3]);
            ah[2u * h] = h0;
            ah[2u * h + 1u] = h1;
            al[2u * h] = l4_pack(pp[0] - l4_lo(h0), pp[1] - l4_hi(h0));
            al[2u * h + 1u] = l4_pack(pp[2] - l4_lo(h1), pp[3] - l4_hi(h1));
        }
        const u32 a[4] = {ah[0], ah[1], ah[2], ah[3]}, b[4] = {al[0], al[1], al[2], al[3]};
        const u16 *v0 = vs + (16u * j + 2u * tq) * L4_KS + g;
#pragma unroll
        for (u32 n = 0; n < 16u; ++n) {
            const u16 *vp = v0 + n * 8u;
            const u32 b0 = (u32)vp[0] | ((u32)vp[L4_KS] << 16);
            const u32 b1 = (u32)vp[8u * L4_KS] | ((u32)vp[9u * L4_KS] << 16);
            l4_mma(o[n], a, b0, b1);
            l4_mma(o[n], b, b0, b1);
        }
    }
}

// Online-softmax update of one tile: rescales o / l by the new running maxima m and turns s into probabilities.
static __device__ __forceinline__ void l4_softmax_step(float (&s)[4][4], float (&o)[16][4], float (&m)[2],
                                                       float (&l)[2]) {
#pragma unroll
    for (u32 h = 0; h < 2u; ++h) {
        float mx = l4_ninf();
#pragma unroll
        for (u32 nt = 0; nt < 4u; ++nt) mx = l4_max(mx, l4_max(s[nt][2u * h], s[nt][2u * h + 1u]));
        mx = l4_max(mx, l4_shfl(mx, 1));
        mx = l4_max(mx, l4_shfl(mx, 2));
        const float mn = l4_max(m[h], mx);
        const float base = mn == l4_ninf() ? 0.0f : mn;
        const float alpha = l4_ex2(m[h] - base);
        m[h] = mn;
        float sum = 0.0f;
#pragma unroll
        for (u32 nt = 0; nt < 4u; ++nt) {
            s[nt][2u * h] = l4_ex2(s[nt][2u * h] - base);
            s[nt][2u * h + 1u] = l4_ex2(s[nt][2u * h + 1u] - base);
            sum += s[nt][2u * h] + s[nt][2u * h + 1u];
        }
        l[h] = l[h] * alpha + sum;
#pragma unroll
        for (u32 n = 0; n < 16u; ++n) { o[n][2u * h] *= alpha; o[n][2u * h + 1u] *= alpha; }
    }
}

// Loads the A fragments of a warp's 16 query rows (head qh) and writes its normalized output rows of segment seg.
static __device__ __forceinline__ void l4_load_q(u32 (&qa)[8][4], const u16 *q, u32 t0, u32 T, u32 hq, u32 qh, u32 g,
                                                 u32 tq) {
#pragma unroll
    for (u32 h = 0; h < 2u; ++h) {
        const u32 r = t0 + g + 8u * h;
        const u16 *qr = q + ((u64)(r < T ? r : 0u) * hq + qh) * L4_HD + 2u * tq;
#pragma unroll
        for (u32 kk = 0; kk < 8u; ++kk) {
            qa[kk][h] = r < T ? *(const u32 *)(qr + kk * 16u) : 0u;
            qa[kk][h + 2u] = r < T ? *(const u32 *)(qr + kk * 16u + 8u) : 0u;
        }
    }
}

static __device__ __forceinline__ void l4_store_o(u16 *out, const float (&o)[16][4], float (&l)[2], u32 t0, u32 T,
                                                  u32 hq, u32 qh, u32 g, u32 tq, const l4_rowinfo (&ri)[2], i32 seg,
                                                  bool first) {
#pragma unroll
    for (u32 h = 0; h < 2u; ++h) {
        float lt = l[h];
        lt += l4_shfl(lt, 1);
        lt += l4_shfl(lt, 2);
        const float inv = lt > 0.0f ? l4_div(1.0f, lt) : 0.0f;
        const u32 r = t0 + g + 8u * h;
        if (r >= T || !(ri[h].seq == seg || (ri[h].seq < 0 && first))) continue;
        u16 *orow = out + ((u64)r * hq + qh) * L4_HD + 2u * tq;
#pragma unroll
        for (u32 n = 0; n < 16u; ++n) *(u32 *)(orow + n * 8u) = l4_pack(o[n][2u * h] * inv, o[n][2u * h + 1u] * inv);
    }
}

// Prefill / general attention over the paged cache (mma.sync m16n8k16, f32 accumulate). Block (16-row query tile,
// KV head kvh) with the G = hq / hkv heads of the GQA group spread over the block's warps (warp w runs heads w,
// w + nwarps, ...). Row t (sequence rowseq[t], position pos[t]) attends keys [ws, pos[t]] of its sequence, ws =
// pos / chunk * chunk on chunked-local layers (chunk > 0) and 0 on global ones. A tile's rows can span sequences:
// each sequence present is one segment with its own key range. K / V tiles of 32 keys are staged once per tile for all
// warps; P is split into bf16 hi + lo for the PV product; online base-2 softmax in f32 (c2 = scale * log2 e). Rows
// with an invalid sequence or position write zeros.
extern "C" __global__ void __launch_bounds__(256)
l4_attn(const u16 *__restrict__ q, const u16 *__restrict__ kc, const u16 *__restrict__ vc, const i32 *__restrict__ bt,
        const i32 *__restrict__ rowseq, const i32 *__restrict__ pos, u16 *__restrict__ out, u32 T, u32 hq, u32 hkv,
        u32 mbps, u32 nseq, u32 nblocks, u32 chunk, float c2) {
    __shared__ __align__(16) u16 ks[L4_BC * L4_KS];
    __shared__ __align__(16) u16 vs[L4_BC * L4_KS];
    __shared__ i32 segs[L4_BR + 1u][3];
    const u32 tid = l4_tid(), nt = l4_ntid(), lane = tid & 31u, warp = tid >> 5, nw = nt >> 5;
    const u32 t0 = l4_bx() * L4_BR, kvh = l4_by(), G = hq / hkv, g = lane >> 2, tq = lane & 3u;
    const u32 cap = mbps * 16u;
    if (tid == 0u) {
        u32 n = 0;
        for (u32 r = 0; r < L4_BR; ++r) {
            const l4_rowinfo ri = l4_row(rowseq, pos, t0 + r, T, nseq, chunk, cap);
            if (ri.seq < 0) continue;
            u32 k = 0;
            while (k < n && segs[k][0] != ri.seq) ++k;
            if (k == n) { segs[n][0] = ri.seq; segs[n][1] = ri.k0; segs[n][2] = ri.k1 + 1; ++n; }
            else {
                if (ri.k0 < segs[k][1]) segs[k][1] = ri.k0;
                if (ri.k1 + 1 > segs[k][2]) segs[k][2] = ri.k1 + 1;
            }
        }
        segs[L4_BR][0] = (i32)n;
    }
    l4_bar();
    const u32 nseg = (u32)segs[L4_BR][0];
    l4_rowinfo ri[2];
    ri[0] = l4_row(rowseq, pos, t0 + g, T, nseq, chunk, cap);
    ri[1] = l4_row(rowseq, pos, t0 + g + 8u, T, nseq, chunk, cap);
    const u32 rounds = (G + nw - 1u) / nw;
    for (u32 si = 0; si < (nseg ? nseg : 1u); ++si) {
        const i32 seg = nseg ? segs[si][0] : -1, kstart = nseg ? segs[si][1] : 0, kend = nseg ? segs[si][2] : 0;
        const i32 *btrow = bt + (u64)(u32)(seg < 0 ? 0 : seg) * mbps;
        for (u32 rd = 0; rd < rounds; ++rd) {
            const u32 hh = warp + rd * nw;
            const bool active = hh < G;
            const u32 qh = kvh * G + (active ? hh : 0u);
            u32 qa[8][4];
            l4_load_q(qa, q, t0, T, hq, qh, g, tq);
            float o[16][4];
#pragma unroll
            for (u32 n = 0; n < 16u; ++n) { o[n][0] = 0.0f; o[n][1] = 0.0f; o[n][2] = 0.0f; o[n][3] = 0.0f; }
            float m[2] = {l4_ninf(), l4_ninf()}, l[2] = {0.0f, 0.0f};
            for (i32 kb = kstart & ~15; kb < kend; kb += (i32)L4_BC) {
                l4_bar();
                l4_stage_kv(ks, vs, kc, vc, btrow, kb, kend, hkv, kvh, nblocks, tid, nt);
                l4_bar();
                if (!active) continue;
                float s[4][4];
                l4_scores(s, qa, ks, g, tq, kb, ri, seg, c2);
                l4_softmax_step(s, o, m, l);
                l4_pv(o, s, vs, g, tq);
            }
            if (active) l4_store_o(out, o, l, t0, T, hq, qh, g, tq, ri, seg, si == 0u);
        }
    }
}

// Llama-4 router: one token row per block. The f32 router logits are rounded to bf16 (the reference router is a bf16
// Linear), the top-1 expert is the largest bf16 logit (ties: lowest index), its score bf16(sigmoid(logit)) scales the
// expert INPUT (Llama4TextMoe: routed_in = x * score, rounded to bf16) into xs; ids[t] = expert, wts[t] = 1.
extern "C" __global__ void __launch_bounds__(256)
l4_route(const float *__restrict__ logits, const u16 *__restrict__ x, u16 *__restrict__ xs, i32 *__restrict__ ids,
         float *__restrict__ wts, u32 E, u32 D) {
    __shared__ float bv[8];
    __shared__ u32 bi[8];
    const u32 t = l4_bx(), tid = l4_tid(), lane = tid & 31u, warp = tid >> 5;
    const float *row = logits + (u64)t * E;
    float best = l4_ninf();
    u32 idx = 0xffffffffu;
    for (u32 i = tid; i < E; i += 256u) {
        const float v = l4_round_bf(row[i]);
        if (v > best || (idx == 0xffffffffu && !(v != v))) { best = v; idx = i; }
    }
    for (int msk = 16; msk >= 1; msk >>= 1) {
        const float ov = l4_shfl(best, msk);
        const u32 oi = l4_shfl_u(idx, msk);
        if (oi != 0xffffffffu && (idx == 0xffffffffu || ov > best || (ov == best && oi < idx))) { best = ov; idx = oi; }
    }
    if (lane == 0u) { bv[warp] = best; bi[warp] = idx; }
    l4_bar();
    if (tid == 0u) {
        for (u32 w = 1; w < 8u; ++w) {
            if (bi[w] != 0xffffffffu && (idx == 0xffffffffu || bv[w] > best || (bv[w] == best && bi[w] < idx))) {
                best = bv[w];
                idx = bi[w];
            }
        }
        bv[0] = best;
        bi[0] = idx;
    }
    l4_bar();
    best = bv[0];
    idx = bi[0];
    const bool ok = idx < E;
    const float score = ok ? l4_round_bf(l4_div(1.0f, l4_add(1.0f, __nv_expf(-best)))) : 0.0f;
    if (tid == 0u) { ids[t] = ok ? (i32)idx : -1; wts[t] = 1.0f; }
    const u32 *xr = (const u32 *)(x + (u64)t * D);
    u32 *xo = (u32 *)(xs + (u64)t * D);
    for (u32 i = tid; i < (D >> 1); i += 256u) {
        const u32 w = xr[i];
        xo[i] = l4_pack(l4_mul(l4_lo(w), score), l4_mul(l4_hi(w), score));
    }
}
#endif

/* BEGIN GENERATED RT_L4_PTX (from the l4_kernels.cu source above) */
static const char RT_L4_PTX[] =
    ".version 7.0\n"
    ".target sm_80\n"
    ".address_size 64\n"
    ".visible .entry l4_qkv_prep(\n"
    "  .param .u64 l4_qkv_prep_param_0,\n"
    "  .param .u64 l4_qkv_prep_param_1,\n"
    "  .param .u64 l4_qkv_prep_param_2,\n"
    "  .param .u64 l4_qkv_prep_param_3,\n"
    "  .param .u64 l4_qkv_prep_param_4,\n"
    "  .param .u64 l4_qkv_prep_param_5,\n"
    "  .param .u64 l4_qkv_prep_param_6,\n"
    "  .param .u64 l4_qkv_prep_param_7,\n"
    "  .param .u32 l4_qkv_prep_param_8,\n"
    "  .param .u32 l4_qkv_prep_param_9,\n"
    "  .param .u32 l4_qkv_prep_param_10,\n"
    "  .param .u32 l4_qkv_prep_param_11,\n"
    "  .param .u32 l4_qkv_prep_param_12,\n"
    "  .param .f32 l4_qkv_prep_param_13,\n"
    "  .param .f32 l4_qkv_prep_param_14,\n"
    "  .param .f32 l4_qkv_prep_param_15\n"
    ")\n"
    ".maxntid 128, 1, 1\n"
    "{\n"
    "  .reg .pred   %p<31>;\n"
    "  .reg .b16   %rs<13>;\n"
    "  .reg .f32   %f<213>;\n"
    "  .reg .b32   %r<110>;\n"
    "  .reg .b64   %rd<76>;\n"
    "  ld.param.u64   %rd21, [l4_qkv_prep_param_0];\n"
    "  ld.param.u64   %rd16, [l4_qkv_prep_param_1];\n"
    "  ld.param.u64   %rd17, [l4_qkv_prep_param_2];\n"
    "  ld.param.u64   %rd22, [l4_qkv_prep_param_3];\n"
    "  ld.param.u64   %rd23, [l4_qkv_prep_param_4];\n"
    "  ld.param.u64   %rd18, [l4_qkv_prep_param_5];\n"
    "  ld.param.u64   %rd19, [l4_qkv_prep_param_6];\n"
    "  ld.param.u64   %rd20, [l4_qkv_prep_param_7];\n"
    "  ld.param.u32   %r12, [l4_qkv_prep_param_8];\n"
    "  ld.param.u32   %r13, [l4_qkv_prep_param_9];\n"
    "  ld.param.u32   %r17, [l4_qkv_prep_param_10];\n"
    "  ld.param.u32   %r18, [l4_qkv_prep_param_11];\n"
    "  ld.param.u32   %r14, [l4_qkv_prep_param_12];\n"
    "  ld.param.f32   %f37, [l4_qkv_prep_param_13];\n"
    "  ld.param.f32   %f38, [l4_qkv_prep_param_14];\n"
    "  ld.param.f32   %f39, [l4_qkv_prep_param_15];\n"
    "  cvta.to.global.u64   %rd1, %rd21;\n"
    "  mov.u32 %r15, %ctaid.x;\n"
    "  mov.u32 %r16, %tid.x;\n"
    "  and.b32    %r2, %r16, 31;\n"
    "  shr.u32   %r109, %r16, 5;\n"
    "  cvt.u64.u32   %rd2, %r15;\n"
    "  cvta.to.global.u64   %rd24, %rd22;\n"
    "  mul.wide.u32   %rd25, %r15, 4;\n"
    "  add.s64   %rd26, %rd24, %rd25;\n"
    "  ld.global.nc.u32   %r19, [%rd26];\n"
    "  cvt.u64.u32   %rd3, %r19;\n"
    "  setp.lt.s32   %p4, %r19, 0;\n"
    "  setp.gt.s32   %p5, %r19, -1;\n"
    "  setp.lt.u32   %p6, %r19, %r17;\n"
    "  and.pred    %p1, %p5, %p6;\n"
    "  cvta.to.global.u64   %rd27, %rd23;\n"
    "  add.s64   %rd28, %rd27, %rd25;\n"
    "  ld.global.nc.u32   %r20, [%rd28];\n"
    "  setp.gt.s32   %p7, %r20, -1;\n"
    "  setp.lt.u32   %p8, %r20, %r18;\n"
    "  and.pred    %p2, %p7, %p8;\n"
    "  shr.u32   %r21, %r20, 4;\n"
    "  cvt.u64.u32   %rd29, %r21;\n"
    "  selp.b64   %rd4, %rd29, 0, %p2;\n"
    "  and.b32    %r22, %r20, 15;\n"
    "  cvt.u64.u32   %rd30, %r22;\n"
    "  selp.b64   %rd5, %rd30, 0, %p2;\n"
    "  and.b32    %r23, %r14, 4;\n"
    "  setp.eq.s32   %p9, %r23, 0;\n"
    "  mov.f32   %f200, 0f3F800000;\n"
    "  or.pred    %p10, %p9, %p4;\n"
    "  @%p10 bra   $L__BB0_6;\n"
    "  cvt.u32.u64   %r24, %rd3;\n"
    "  cvt.rn.f32.s32   %f42, %r24;\n"
    "  mov.f32   %f43, 0f3F800000;\n"
    "  add.rn.f32 %f41, %f42, %f43;\n"
    "  div.rn.f32 %f44, %f41, %f37;\n"
    "  cvt.rmi.f32.f32 %f47, %f44;\n"
    "  add.rz.f32   %f49, %f47, %f43;\n"
    "  mov.b32   %r25, %f49;\n"
    "  add.s32   %r26, %r25, -1061158912;\n"
    "  and.b32    %r27, %r26, -8388608;\n"
    "  mov.b32   %r4, %f47;\n"
    "  sub.s32   %r28, %r4, %r27;\n"
    "  mov.b32   %f50, %r28;\n"
    "  mov.u32   %r29, 1082130432;\n"
    "  sub.s32   %r30, %r29, %r27;\n"
    "  mov.b32   %f51, %r30;\n"
    "  mov.f32   %f52, 0fBF800000;\n"
    "  mov.f32   %f53, 0f3E800000;\n"
    "  fma.rn.f32   %f54, %f53, %f51, %f52;\n"
    "  add.f32   %f55, %f54, %f50;\n"
    "  cvt.rn.f32.s32   %f56, %r27;\n"
    "  mul.f32   %f57, %f56, 0f34000000;\n"
    "  mov.f32   %f58, 0f3DD80012;\n"
    "  mov.f32   %f59, 0fBD39BF78;\n"
    "  fma.rn.f32   %f60, %f59, %f55, %f58;\n"
    "  mov.f32   %f61, 0fBE0778E0;\n"
    "  fma.rn.f32   %f62, %f60, %f55, %f61;\n"
    "  mov.f32   %f63, 0f3E146475;\n"
    "  fma.rn.f32   %f64, %f62, %f55, %f63;\n"
    "  mov.f32   %f65, 0fBE2A68DD;\n"
    "  fma.rn.f32   %f66, %f64, %f55, %f65;\n"
    "  mov.f32   %f67, 0f3E4CAF9E;\n"
    "  fma.rn.f32   %f68, %f66, %f55, %f67;\n"
    "  mov.f32   %f69, 0fBE800042;\n"
    "  fma.rn.f32   %f70, %f68, %f55, %f69;\n"
    "  mov.f32   %f71, 0f3EAAAAE6;\n"
    "  fma.rn.f32   %f72, %f70, %f55, %f71;\n"
    "  mov.f32   %f73, 0fBF000000;\n"
    "  fma.rn.f32   %f74, %f72, %f55, %f73;\n"
    "  mul.f32   %f75, %f55, %f74;\n"
    "  fma.rn.f32   %f76, %f75, %f55, %f55;\n"
    "  mov.f32   %f77, 0f3F317218;\n"
    "  fma.rn.f32   %f198, %f57, %f77, %f76;\n"
    "  setp.lt.u32   %p11, %r4, 2139095040;\n"
    "  @%p11 bra   $L__BB0_5;\n"
    "  setp.lt.s32   %p12, %r4, -1082130431;\n"
    "  @%p12 bra   $L__BB0_4;\n"
    "  mov.f32   %f78, 0f7F800000;\n"
    "  fma.rn.f32   %f198, %f47, %f78, %f78;\n"
    "$L__BB0_4:\n"
    "  setp.eq.f32   %p13, %f47, 0f00000000;\n"
    "  selp.f32   %f198, 0f80000000, %f198, %p13;\n"
    "$L__BB0_5:\n"
    "  mul.rn.f32 %f79, %f198, %f38;\n"
    "  add.rn.f32 %f200, %f79, %f43;\n"
    "$L__BB0_6:\n"
    "  add.s32   %r5, %r13, %r12;\n"
    "  setp.ge.u32   %p14, %r109, %r5;\n"
    "  @%p14 bra   $L__BB0_19;\n"
    "  shl.b32   %r31, %r2, 2;\n"
    "  cvt.u64.u32   %rd6, %r31;\n"
    "  shl.b32   %r32, %r13, 1;\n"
    "  add.s32   %r33, %r32, %r12;\n"
    "  shl.b32   %r34, %r33, 7;\n"
    "  cvt.u64.u32   %rd31, %r34;\n"
    "  mul.lo.s64   %rd32, %rd2, %rd31;\n"
    "  or.b64    %rd7, %rd32, %rd6;\n"
    "  and.b32    %r35, %r14, 1;\n"
    "  setp.eq.b32   %p15, %r35, 1;\n"
    "  not.pred   %p16, %p15;\n"
    "  not.pred   %p17, %p1;\n"
    "  or.pred    %p3, %p16, %p17;\n"
    "  cvt.u64.u32   %rd33, %r12;\n"
    "  mul.lo.s64   %rd8, %rd2, %rd33;\n"
    "  cvt.u64.u32   %rd34, %r13;\n"
    "  mul.lo.s64   %rd9, %rd4, %rd34;\n"
    "  shl.b32   %r36, %r2, 1;\n"
    "  cvt.u64.u32   %rd35, %r36;\n"
    "  shl.b64   %rd36, %rd3, 6;\n"
    "  selp.b64   %rd37, %rd36, 0, %p1;\n"
    "  or.b64    %rd38, %rd37, %rd35;\n"
    "  cvta.to.global.u64   %rd39, %rd16;\n"
    "  shl.b64   %rd40, %rd38, 2;\n"
    "  add.s64   %rd10, %rd39, %rd40;\n"
    "  cvta.to.global.u64   %rd41, %rd17;\n"
    "  add.s64   %rd11, %rd41, %rd40;\n"
    "  not.pred   %p19, %p2;\n"
    "  cvta.to.global.u64   %rd52, %rd19;\n"
    "  cvta.to.global.u64   %rd59, %rd18;\n"
    "  mov.u32   %r108, %r109;\n"
    "$L__BB0_8:\n"
    "  setp.ge.u32   %p18, %r108, %r12;\n"
    "  and.pred    %p20, %p19, %p18;\n"
    "  @%p20 bra   $L__BB0_18;\n"
    "  mul.wide.u32   %rd42, %r108, 128;\n"
    "  add.s64   %rd43, %rd7, %rd42;\n"
    "  shl.b64   %rd44, %rd43, 1;\n"
    "  add.s64   %rd45, %rd1, %rd44;\n"
    "  ld.global.nc.v2.u32   {%r41, %r42}, [%rd45];\n"
    "  shl.b32   %r37, %r41, 16;\n"
    "  mov.b32 %f208, %r37;\n"
    "  and.b32    %r38, %r41, -65536;\n"
    "  mov.b32 %f207, %r38;\n"
    "  shl.b32   %r39, %r42, 16;\n"
    "  mov.b32 %f206, %r39;\n"
    "  and.b32    %r40, %r42, -65536;\n"
    "  mov.b32 %f205, %r40;\n"
    "  @%p3 bra   $L__BB0_11;\n"
    "  ld.global.nc.f32   %f91, [%rd10];\n"
    "  ld.global.nc.f32   %f94, [%rd11];\n"
    "  mul.rn.f32 %f89, %f208, %f91;\n"
    "  mul.rn.f32 %f92, %f207, %f94;\n"
    "  sub.rn.f32 %f95, %f89, %f92;\n"
    "  cvt.rn.bf16.f32 %rs1, %f95;\n"
    "  cvt.u32.u16   %r49, %rs1;\n"
    "  shl.b32   %r45, %r49, 16;\n"
    "  mov.b32 %f99, %r45;\n"
    "  mul.rn.f32 %f100, %f208, %f94;\n"
    "  mul.rn.f32 %f103, %f207, %f91;\n"
    "  add.rn.f32 %f106, %f100, %f103;\n"
    "  cvt.rn.bf16.f32 %rs2, %f106;\n"
    "  cvt.u32.u16   %r50, %rs2;\n"
    "  shl.b32   %r46, %r50, 16;\n"
    "  mov.b32 %f207, %r46;\n"
    "  ld.global.nc.f32   %f113, [%rd10+4];\n"
    "  ld.global.nc.f32   %f116, [%rd11+4];\n"
    "  mul.rn.f32 %f111, %f206, %f113;\n"
    "  mul.rn.f32 %f114, %f205, %f116;\n"
    "  sub.rn.f32 %f117, %f111, %f114;\n"
    "  cvt.rn.bf16.f32 %rs3, %f117;\n"
    "  cvt.u32.u16   %r51, %rs3;\n"
    "  shl.b32   %r47, %r51, 16;\n"
    "  mov.b32 %f121, %r47;\n"
    "  mul.rn.f32 %f122, %f206, %f116;\n"
    "  mul.rn.f32 %f125, %f205, %f113;\n"
    "  add.rn.f32 %f128, %f122, %f125;\n"
    "  cvt.rn.bf16.f32 %rs4, %f128;\n"
    "  cvt.u32.u16   %r52, %rs4;\n"
    "  shl.b32   %r48, %r52, 16;\n"
    "  mov.b32 %f205, %r48;\n"
    "  mov.f32   %f206, %f121;\n"
    "  mov.f32   %f208, %f99;\n"
    "$L__BB0_11:\n"
    "  and.b32    %r53, %r14, 2;\n"
    "  setp.eq.s32   %p21, %r53, 0;\n"
    "  @%p21 bra   $L__BB0_13;\n"
    "  fma.rn.f32   %f171, %f208, %f208, 0f00000000;\n"
    "  fma.rn.f32   %f172, %f207, %f207, %f171;\n"
    "  fma.rn.f32   %f173, %f206, %f206, %f172;\n"
    "  fma.rn.f32   %f133, %f205, %f205, %f173;\n"
    "  mov.b32 %r54, %f133;\n"
    "  mov.u32   %r57, 16;\n"
    "  shfl.sync.bfly.b32 %r55, %r54, %r57, 31, -1;\n"
    "  mov.b32 %f134, %r55;\n"
    "  add.f32   %f135, %f133, %f134;\n"
    "  mov.b32 %r59, %f135;\n"
    "  mov.u32   %r62, 8;\n"
    "  shfl.sync.bfly.b32 %r60, %r59, %r62, 31, -1;\n"
    "  mov.b32 %f136, %r60;\n"
    "  add.f32   %f137, %f135, %f136;\n"
    "  mov.b32 %r64, %f137;\n"
    "  mov.u32   %r67, 4;\n"
    "  shfl.sync.bfly.b32 %r65, %r64, %r67, 31, -1;\n"
    "  mov.b32 %f138, %r65;\n"
    "  add.f32   %f139, %f137, %f138;\n"
    "  mov.b32 %r69, %f139;\n"
    "  mov.u32   %r72, 2;\n"
    "  shfl.sync.bfly.b32 %r70, %r69, %r72, 31, -1;\n"
    "  mov.b32 %f140, %r70;\n"
    "  add.f32   %f141, %f139, %f140;\n"
    "  mov.b32 %r74, %f141;\n"
    "  mov.u32   %r77, 1;\n"
    "  shfl.sync.bfly.b32 %r75, %r74, %r77, 31, -1;\n"
    "  mov.b32 %f142, %r75;\n"
    "  add.f32   %f144, %f141, %f142;\n"
    "  mov.f32   %f145, 0f43000000;\n"
    "  div.rn.f32 %f143, %f144, %f145;\n"
    "  add.f32   %f147, %f143, %f39;\n"
    "  sqrt.rn.f32 %f146, %f147;\n"
    "  mov.f32   %f149, 0f3F800000;\n"
    "  div.rn.f32 %f148, %f149, %f146;\n"
    "  mul.rn.f32 %f151, %f208, %f148;\n"
    "  cvt.rn.bf16.f32 %rs5, %f151;\n"
    "  cvt.u32.u16   %r83, %rs5;\n"
    "  shl.b32   %r79, %r83, 16;\n"
    "  mov.b32 %f208, %r79;\n"
    "  mul.rn.f32 %f156, %f207, %f148;\n"
    "  cvt.rn.bf16.f32 %rs6, %f156;\n"
    "  cvt.u32.u16   %r84, %rs6;\n"
    "  shl.b32   %r80, %r84, 16;\n"
    "  mov.b32 %f207, %r80;\n"
    "  mul.rn.f32 %f161, %f206, %f148;\n"
    "  cvt.rn.bf16.f32 %rs7, %f161;\n"
    "  cvt.u32.u16   %r85, %rs7;\n"
    "  shl.b32   %r81, %r85, 16;\n"
    "  mov.b32 %f206, %r81;\n"
    "  mul.rn.f32 %f166, %f205, %f148;\n"
    "  cvt.rn.bf16.f32 %rs8, %f166;\n"
    "  cvt.u32.u16   %r86, %rs8;\n"
    "  shl.b32   %r82, %r86, 16;\n"
    "  mov.b32 %f205, %r82;\n"
    "$L__BB0_13:\n"
    "  or.pred    %p24, %p9, %p18;\n"
    "  @%p24 bra   $L__BB0_15;\n"
    "  mul.rn.f32 %f174, %f208, %f200;\n"
    "  cvt.rn.bf16.f32 %rs9, %f174;\n"
    "  cvt.u32.u16   %r92, %rs9;\n"
    "  shl.b32   %r88, %r92, 16;\n"
    "  mov.b32 %f208, %r88;\n"
    "  mul.rn.f32 %f179, %f207, %f200;\n"
    "  cvt.rn.bf16.f32 %rs10, %f179;\n"
    "  cvt.u32.u16   %r93, %rs10;\n"
    "  shl.b32   %r89, %r93, 16;\n"
    "  mov.b32 %f207, %r89;\n"
    "  mul.rn.f32 %f184, %f206, %f200;\n"
    "  cvt.rn.bf16.f32 %rs11, %f184;\n"
    "  cvt.u32.u16   %r94, %rs11;\n"
    "  shl.b32   %r90, %r94, 16;\n"
    "  mov.b32 %f206, %r90;\n"
    "  mul.rn.f32 %f189, %f205, %f200;\n"
    "  cvt.rn.bf16.f32 %rs12, %f189;\n"
    "  cvt.u32.u16   %r95, %rs12;\n"
    "  shl.b32   %r91, %r95, 16;\n"
    "  mov.b32 %f205, %r91;\n"
    "$L__BB0_15:\n"
    "  cvt.rn.bf16x2.f32 %r96, %f207, %f208;\n"
    "  cvt.rn.bf16x2.f32 %r97, %f205, %f206;\n"
    "  setp.lt.u32   %p25, %r108, %r12;\n"
    "  @%p25 bra   $L__BB0_17;\n"
    "  bra.uni   $L__BB0_16;\n"
    "$L__BB0_17:\n"
    "  cvt.u64.u32   %rd55, %r108;\n"
    "  add.s64   %rd56, %rd8, %rd55;\n"
    "  shl.b64   %rd57, %rd56, 7;\n"
    "  or.b64    %rd58, %rd57, %rd6;\n"
    "  shl.b64   %rd60, %rd58, 1;\n"
    "  add.s64   %rd61, %rd59, %rd60;\n"
    "  st.global.v2.u32   [%rd61], {%r96, %r97};\n"
    "  bra.uni   $L__BB0_18;\n"
    "$L__BB0_16:\n"
    "  sub.s32   %r98, %r108, %r12;\n"
    "  cvt.u64.u32   %rd46, %r98;\n"
    "  add.s64   %rd47, %rd9, %rd46;\n"
    "  shl.b64   %rd48, %rd47, 4;\n"
    "  or.b64    %rd49, %rd48, %rd5;\n"
    "  shl.b64   %rd50, %rd49, 7;\n"
    "  or.b64    %rd51, %rd50, %rd6;\n"
    "  shl.b64   %rd53, %rd51, 1;\n"
    "  add.s64   %rd54, %rd52, %rd53;\n"
    "  st.global.u32   [%rd54], %r96;\n"
    "  st.global.u32   [%rd54+4], %r97;\n"
    "$L__BB0_18:\n"
    "  add.s32   %r108, %r108, 4;\n"
    "  setp.lt.u32   %p26, %r108, %r5;\n"
    "  @%p26 bra   $L__BB0_8;\n"
    "$L__BB0_19:\n"
    "  setp.ge.u32   %p27, %r109, %r13;\n"
    "  not.pred   %p28, %p2;\n"
    "  or.pred    %p29, %p28, %p27;\n"
    "  @%p29 bra   $L__BB0_22;\n"
    "  shl.b32   %r99, %r2, 2;\n"
    "  cvt.u64.u32   %rd12, %r99;\n"
    "  shl.b32   %r100, %r13, 1;\n"
    "  add.s32   %r101, %r100, %r12;\n"
    "  shl.b32   %r102, %r101, 7;\n"
    "  mul.wide.u32   %rd62, %r15, %r102;\n"
    "  or.b64    %rd13, %rd62, %rd12;\n"
    "  cvt.u64.u32   %rd63, %r13;\n"
    "  mul.lo.s64   %rd14, %rd4, %rd63;\n"
    "  cvta.to.global.u64   %rd15, %rd20;\n"
    "$L__BB0_21:\n"
    "  add.s32   %r103, %r109, %r5;\n"
    "  mul.wide.u32   %rd64, %r103, 128;\n"
    "  add.s64   %rd65, %rd13, %rd64;\n"
    "  shl.b64   %rd66, %rd65, 1;\n"
    "  add.s64   %rd67, %rd1, %rd66;\n"
    "  cvt.u64.u32   %rd68, %r109;\n"
    "  add.s64   %rd69, %rd14, %rd68;\n"
    "  shl.b64   %rd70, %rd69, 4;\n"
    "  or.b64    %rd71, %rd70, %rd5;\n"
    "  shl.b64   %rd72, %rd71, 7;\n"
    "  or.b64    %rd73, %rd72, %rd12;\n"
    "  shl.b64   %rd74, %rd73, 1;\n"
    "  add.s64   %rd75, %rd15, %rd74;\n"
    "  ld.global.nc.v2.u32   {%r104, %r105}, [%rd67];\n"
    "  st.global.v2.u32   [%rd75], {%r104, %r105};\n"
    "  add.s32   %r109, %r109, 4;\n"
    "  setp.lt.u32   %p30, %r109, %r13;\n"
    "  @%p30 bra   $L__BB0_21;\n"
    "$L__BB0_22:\n"
    "  ret;\n"
    "}\n"
    ".visible .entry l4_chunk_table(\n"
    "  .param .u64 l4_chunk_table_param_0,\n"
    "  .param .u64 l4_chunk_table_param_1,\n"
    "  .param .u64 l4_chunk_table_param_2,\n"
    "  .param .u64 l4_chunk_table_param_3,\n"
    "  .param .u32 l4_chunk_table_param_4,\n"
    "  .param .u32 l4_chunk_table_param_5\n"
    ")\n"
    ".maxntid 128, 1, 1\n"
    "{\n"
    "  .reg .pred   %p<7>;\n"
    "  .reg .b32   %r<25>;\n"
    "  .reg .b64   %rd<25>;\n"
    "  ld.param.u64   %rd8, [l4_chunk_table_param_0];\n"
    "  ld.param.u64   %rd11, [l4_chunk_table_param_1];\n"
    "  ld.param.u64   %rd9, [l4_chunk_table_param_2];\n"
    "  ld.param.u64   %rd10, [l4_chunk_table_param_3];\n"
    "  ld.param.u32   %r10, [l4_chunk_table_param_4];\n"
    "  ld.param.u32   %r11, [l4_chunk_table_param_5];\n"
    "  mov.u32 %r12, %ctaid.x;\n"
    "  mov.u32 %r13, %tid.x;\n"
    "  cvt.u64.u32   %rd1, %r12;\n"
    "  cvta.to.global.u64   %rd12, %rd11;\n"
    "  mul.wide.u32   %rd13, %r12, 4;\n"
    "  add.s64   %rd14, %rd12, %rd13;\n"
    "  ld.global.nc.u32   %r3, [%rd14];\n"
    "  setp.lt.s32   %p1, %r3, 1;\n"
    "  mov.u32   %r22, 0;\n"
    "  @%p1 bra   $L__BB1_2;\n"
    "  add.s32   %r15, %r3, -1;\n"
    "  rem.u32   %r16, %r15, %r11;\n"
    "  sub.s32   %r22, %r15, %r16;\n"
    "$L__BB1_2:\n"
    "  cvt.u64.u32   %rd2, %r10;\n"
    "  mul.lo.s64   %rd3, %rd1, %rd2;\n"
    "  setp.ge.u32   %p2, %r13, %r10;\n"
    "  @%p2 bra   $L__BB1_7;\n"
    "  shr.u32   %r17, %r22, 4;\n"
    "  cvt.u64.u32   %rd4, %r17;\n"
    "  cvta.to.global.u64   %rd5, %rd9;\n"
    "  cvta.to.global.u64   %rd16, %rd8;\n"
    "  mov.u32   %r23, %r13;\n"
    "$L__BB1_4:\n"
    "  cvt.u64.u32   %rd6, %r23;\n"
    "  add.s64   %rd7, %rd6, %rd4;\n"
    "  setp.ge.u64   %p3, %rd7, %rd2;\n"
    "  mov.u32   %r24, -1;\n"
    "  @%p3 bra   $L__BB1_6;\n"
    "  add.s64   %rd15, %rd7, %rd3;\n"
    "  shl.b64   %rd17, %rd15, 2;\n"
    "  add.s64   %rd18, %rd16, %rd17;\n"
    "  ld.global.nc.u32   %r24, [%rd18];\n"
    "$L__BB1_6:\n"
    "  add.s64   %rd19, %rd3, %rd6;\n"
    "  shl.b64   %rd20, %rd19, 2;\n"
    "  add.s64   %rd21, %rd5, %rd20;\n"
    "  st.global.u32   [%rd21], %r24;\n"
    "  cvt.u32.u64   %r19, %rd6;\n"
    "  add.s32   %r23, %r19, 128;\n"
    "  setp.lt.u32   %p4, %r23, %r10;\n"
    "  @%p4 bra   $L__BB1_4;\n"
    "$L__BB1_7:\n"
    "  setp.ne.s32   %p5, %r13, 0;\n"
    "  @%p5 bra   $L__BB1_9;\n"
    "  setp.gt.s32   %p6, %r3, 0;\n"
    "  sub.s32   %r20, %r3, %r22;\n"
    "  selp.b32   %r21, %r20, 0, %p6;\n"
    "  cvta.to.global.u64   %rd22, %rd10;\n"
    "  add.s64   %rd24, %rd22, %rd13;\n"
    "  st.global.u32   [%rd24], %r21;\n"
    "$L__BB1_9:\n"
    "  ret;\n"
    "}\n"
    ".visible .entry l4_attn(\n"
    "  .param .u64 l4_attn_param_0,\n"
    "  .param .u64 l4_attn_param_1,\n"
    "  .param .u64 l4_attn_param_2,\n"
    "  .param .u64 l4_attn_param_3,\n"
    "  .param .u64 l4_attn_param_4,\n"
    "  .param .u64 l4_attn_param_5,\n"
    "  .param .u64 l4_attn_param_6,\n"
    "  .param .u32 l4_attn_param_7,\n"
    "  .param .u32 l4_attn_param_8,\n"
    "  .param .u32 l4_attn_param_9,\n"
    "  .param .u32 l4_attn_param_10,\n"
    "  .param .u32 l4_attn_param_11,\n"
    "  .param .u32 l4_attn_param_12,\n"
    "  .param .u32 l4_attn_param_13,\n"
    "  .param .f32 l4_attn_param_14\n"
    ")\n"
    ".maxntid 256, 1, 1\n"
    "{\n"
    "  .reg .pred   %p<167>;\n"
    "  .reg .b16   %rs<129>;\n"
    "  .reg .f32   %f<1742>;\n"
    "  .reg .b32   %r<1163>;\n"
    "  .reg .b64   %rd<79>;\n"
    "  .shared .align 16 .b8 _ZZ7l4_attnE2ks[8704];\n"
    "  .shared .align 16 .b8 _ZZ7l4_attnE2vs[8704];\n"
    "  .shared .align 4 .b8 _ZZ7l4_attnE4segs[204];\n"
    "  ld.param.u64   %rd8, [l4_attn_param_0];\n"
    "  ld.param.u64   %rd11, [l4_attn_param_3];\n"
    "  ld.param.u64   %rd13, [l4_attn_param_4];\n"
    "  ld.param.u64   %rd14, [l4_attn_param_5];\n"
    "  ld.param.u64   %rd12, [l4_attn_param_6];\n"
    "  ld.param.u32   %r186, [l4_attn_param_7];\n"
    "  ld.param.u32   %r187, [l4_attn_param_8];\n"
    "  ld.param.u32   %r188, [l4_attn_param_9];\n"
    "  ld.param.u32   %r189, [l4_attn_param_10];\n"
    "  ld.param.u32   %r190, [l4_attn_param_11];\n"
    "  ld.param.u32   %r192, [l4_attn_param_13];\n"
    "  ld.param.f32   %f343, [l4_attn_param_14];\n"
    "  cvta.to.global.u64   %rd1, %rd14;\n"
    "  cvta.to.global.u64   %rd2, %rd13;\n"
    "  mov.u32 %r193, %tid.x;\n"
    "  mov.u32 %r194, %ntid.x;\n"
    "  and.b32    %r197, %r193, 31;\n"
    "  mov.u32 %r195, %ctaid.x;\n"
    "  shl.b32   %r3, %r195, 4;\n"
    "  mov.u32 %r196, %ctaid.y;\n"
    "  div.u32   %r5, %r187, %r188;\n"
    "  shr.u32   %r6, %r197, 2;\n"
    "  shl.b32   %r7, %r189, 4;\n"
    "  setp.ne.s32   %p1, %r193, 0;\n"
    "  @%p1 bra   $L__BB2_35;\n"
    "  setp.eq.s32   %p2, %r192, 0;\n"
    "  @%p2 bra   $L__BB2_18;\n"
    "  mov.u32   %r199, 0;\n"
    "  mov.u32   %r1096, %r199;\n"
    "  mov.u32   %r1103, %r199;\n"
    "$L__BB2_3:\n"
    "  add.s32   %r10, %r1096, %r3;\n"
    "  setp.ge.u32   %p3, %r10, %r186;\n"
    "  mov.u32   %r1098, -1;\n"
    "  mov.u32   %r1099, %r199;\n"
    "  mov.u32   %r1100, %r1098;\n"
    "  @%p3 bra   $L__BB2_6;\n"
    "  mul.wide.u32   %rd15, %r10, 4;\n"
    "  add.s64   %rd16, %rd2, %rd15;\n"
    "  add.s64   %rd17, %rd1, %rd15;\n"
    "  ld.global.nc.u32   %r11, [%rd16];\n"
    "  setp.ge.u32   %p4, %r11, %r190;\n"
    "  ld.global.nc.u32   %r12, [%rd17];\n"
    "  or.b32    %r206, %r12, %r11;\n"
    "  setp.lt.s32   %p5, %r206, 0;\n"
    "  or.pred    %p6, %p4, %p5;\n"
    "  setp.ge.u32   %p7, %r12, %r7;\n"
    "  or.pred    %p8, %p7, %p6;\n"
    "  mov.u32   %r1099, %r199;\n"
    "  @%p8 bra   $L__BB2_6;\n"
    "  rem.u32   %r207, %r12, %r192;\n"
    "  sub.s32   %r1099, %r12, %r207;\n"
    "  mov.u32   %r1098, %r11;\n"
    "  mov.u32   %r1100, %r12;\n"
    "$L__BB2_6:\n"
    "  setp.lt.s32   %p9, %r1098, 0;\n"
    "  @%p9 bra   $L__BB2_17;\n"
    "  setp.eq.s32   %p10, %r1103, 0;\n"
    "  mov.u32   %r1102, 0;\n"
    "  @%p10 bra   $L__BB2_11;\n"
    "  mov.u32   %r1102, 0;\n"
    "$L__BB2_9:\n"
    "  mov.u32   %r210, _ZZ7l4_attnE4segs;\n"
    "  mad.lo.s32   %r211, %r1102, 12, %r210;\n"
    "  ld.shared.u32   %r212, [%r211];\n"
    "  setp.eq.s32   %p11, %r212, %r1098;\n"
    "  @%p11 bra   $L__BB2_11;\n"
    "  add.s32   %r1102, %r1102, 1;\n"
    "  setp.lt.u32   %p12, %r1102, %r1103;\n"
    "  @%p12 bra   $L__BB2_9;\n"
    "$L__BB2_11:\n"
    "  setp.eq.s32   %p13, %r1102, %r1103;\n"
    "  @%p13 bra   $L__BB2_16;\n"
    "  bra.uni   $L__BB2_12;\n"
    "$L__BB2_16:\n"
    "  mov.u32   %r218, _ZZ7l4_attnE4segs;\n"
    "  mad.lo.s32   %r219, %r1103, 12, %r218;\n"
    "  st.shared.u32   [%r219], %r1098;\n"
    "  st.shared.u32   [%r219+4], %r1099;\n"
    "  add.s32   %r220, %r1100, 1;\n"
    "  st.shared.u32   [%r219+8], %r220;\n"
    "  add.s32   %r1103, %r1103, 1;\n"
    "  bra.uni   $L__BB2_17;\n"
    "$L__BB2_12:\n"
    "  mov.u32   %r213, _ZZ7l4_attnE4segs;\n"
    "  mad.lo.s32   %r214, %r1102, 12, %r213;\n"
    "  ld.shared.u32   %r215, [%r214+4];\n"
    "  setp.ge.s32   %p14, %r1099, %r215;\n"
    "  @%p14 bra   $L__BB2_14;\n"
    "  add.s32   %r1066, %r214, 4;\n"
    "  st.shared.u32   [%r1066], %r1099;\n"
    "$L__BB2_14:\n"
    "  add.s32   %r1067, %r214, 4;\n"
    "  ld.shared.u32   %r216, [%r1067+4];\n"
    "  setp.lt.s32   %p15, %r1100, %r216;\n"
    "  @%p15 bra   $L__BB2_17;\n"
    "  add.s32   %r217, %r1100, 1;\n"
    "  add.s32   %r1068, %r214, 4;\n"
    "  st.shared.u32   [%r1068+4], %r217;\n"
    "$L__BB2_17:\n"
    "  add.s32   %r1096, %r1096, 1;\n"
    "  setp.lt.u32   %p16, %r1096, 16;\n"
    "  @%p16 bra   $L__BB2_3;\n"
    "  bra.uni   $L__BB2_34;\n"
    "$L__BB2_18:\n"
    "  mov.u32   %r1104, 0;\n"
    "  mov.u32   %r1103, %r1104;\n"
    "$L__BB2_19:\n"
    "  add.s32   %r31, %r1104, %r3;\n"
    "  setp.ge.u32   %p17, %r31, %r186;\n"
    "  mov.u32   %r1106, -1;\n"
    "  mov.u32   %r1107, %r1106;\n"
    "  @%p17 bra   $L__BB2_22;\n"
    "  mul.wide.u32   %rd18, %r31, 4;\n"
    "  add.s64   %rd19, %rd2, %rd18;\n"
    "  add.s64   %rd20, %rd1, %rd18;\n"
    "  ld.global.nc.u32   %r32, [%rd19];\n"
    "  setp.ge.u32   %p18, %r32, %r190;\n"
    "  ld.global.nc.u32   %r33, [%rd20];\n"
    "  or.b32    %r229, %r33, %r32;\n"
    "  setp.lt.s32   %p19, %r229, 0;\n"
    "  or.pred    %p20, %p18, %p19;\n"
    "  setp.ge.u32   %p21, %r33, %r7;\n"
    "  or.pred    %p22, %p21, %p20;\n"
    "  @%p22 bra   $L__BB2_22;\n"
    "  mov.u32   %r1106, %r32;\n"
    "  mov.u32   %r1107, %r33;\n"
    "$L__BB2_22:\n"
    "  mov.u32   %r1065, 0;\n"
    "  setp.lt.s32   %p23, %r1106, 0;\n"
    "  @%p23 bra   $L__BB2_33;\n"
    "  setp.eq.s32   %p24, %r1103, 0;\n"
    "  mov.u32   %r1109, %r1065;\n"
    "  @%p24 bra   $L__BB2_27;\n"
    "  mov.u32   %r1109, 0;\n"
    "$L__BB2_25:\n"
    "  mov.u32   %r232, _ZZ7l4_attnE4segs;\n"
    "  mad.lo.s32   %r233, %r1109, 12, %r232;\n"
    "  ld.shared.u32   %r234, [%r233];\n"
    "  setp.eq.s32   %p25, %r234, %r1106;\n"
    "  @%p25 bra   $L__BB2_27;\n"
    "  add.s32   %r1109, %r1109, 1;\n"
    "  setp.lt.u32   %p26, %r1109, %r1103;\n"
    "  @%p26 bra   $L__BB2_25;\n"
    "$L__BB2_27:\n"
    "  setp.eq.s32   %p27, %r1109, %r1103;\n"
    "  @%p27 bra   $L__BB2_32;\n"
    "  bra.uni   $L__BB2_28;\n"
    "$L__BB2_32:\n"
    "  mov.u32   %r240, _ZZ7l4_attnE4segs;\n"
    "  mad.lo.s32   %r241, %r1103, 12, %r240;\n"
    "  st.shared.u32   [%r241], %r1106;\n"
    "  st.shared.u32   [%r241+4], %r1065;\n"
    "  add.s32   %r242, %r1107, 1;\n"
    "  st.shared.u32   [%r241+8], %r242;\n"
    "  add.s32   %r1103, %r1103, 1;\n"
    "  bra.uni   $L__BB2_33;\n"
    "$L__BB2_28:\n"
    "  mov.u32   %r235, _ZZ7l4_attnE4segs;\n"
    "  mad.lo.s32   %r236, %r1109, 12, %r235;\n"
    "  ld.shared.u32   %r237, [%r236+4];\n"
    "  setp.ge.s32   %p28, %r1065, %r237;\n"
    "  @%p28 bra   $L__BB2_30;\n"
    "  add.s32   %r1069, %r236, 4;\n"
    "  st.shared.u32   [%r1069], %r1065;\n"
    "$L__BB2_30:\n"
    "  add.s32   %r1070, %r236, 4;\n"
    "  ld.shared.u32   %r238, [%r1070+4];\n"
    "  setp.lt.s32   %p29, %r1107, %r238;\n"
    "  @%p29 bra   $L__BB2_33;\n"
    "  add.s32   %r239, %r1107, 1;\n"
    "  add.s32   %r1071, %r236, 4;\n"
    "  st.shared.u32   [%r1071+4], %r239;\n"
    "$L__BB2_33:\n"
    "  add.s32   %r1104, %r1104, 1;\n"
    "  setp.lt.u32   %p30, %r1104, 16;\n"
    "  @%p30 bra   $L__BB2_19;\n"
    "$L__BB2_34:\n"
    "  st.shared.u32   [_ZZ7l4_attnE4segs+192], %r1103;\n"
    "$L__BB2_35:\n"
    "  bar.sync 0;\n"
    "  ld.shared.u32   %r51, [_ZZ7l4_attnE4segs+192];\n"
    "  add.s32   %r52, %r3, %r6;\n"
    "  setp.ge.u32   %p31, %r52, %r186;\n"
    "  mov.u32   %r1113, -1;\n"
    "  mov.u32   %r1114, 0;\n"
    "  mov.u32   %r1115, %r1113;\n"
    "  @%p31 bra   $L__BB2_40;\n"
    "  mul.wide.u32   %rd21, %r52, 4;\n"
    "  add.s64   %rd22, %rd2, %rd21;\n"
    "  add.s64   %rd23, %rd1, %rd21;\n"
    "  ld.global.nc.u32   %r53, [%rd22];\n"
    "  setp.ge.u32   %p32, %r53, %r190;\n"
    "  ld.global.nc.u32   %r54, [%rd23];\n"
    "  or.b32    %r249, %r54, %r53;\n"
    "  setp.lt.s32   %p33, %r249, 0;\n"
    "  or.pred    %p34, %p32, %p33;\n"
    "  setp.ge.u32   %p35, %r54, %r7;\n"
    "  or.pred    %p36, %p35, %p34;\n"
    "  @%p36 bra   $L__BB2_40;\n"
    "  setp.eq.s32   %p37, %r192, 0;\n"
    "  mov.u32   %r1114, 0;\n"
    "  @%p37 bra   $L__BB2_39;\n"
    "  rem.u32   %r251, %r54, %r192;\n"
    "  sub.s32   %r1114, %r54, %r251;\n"
    "$L__BB2_39:\n"
    "  mov.u32   %r1113, %r53;\n"
    "  mov.u32   %r1115, %r54;\n"
    "$L__BB2_40:\n"
    "  add.s32   %r63, %r52, 8;\n"
    "  setp.lt.u32   %p38, %r63, %r186;\n"
    "  @%p38 bra   $L__BB2_42;\n"
    "  bra.uni   $L__BB2_41;\n"
    "$L__BB2_42:\n"
    "  mul.wide.u32   %rd24, %r63, 4;\n"
    "  add.s64   %rd25, %rd2, %rd24;\n"
    "  add.s64   %rd26, %rd1, %rd24;\n"
    "  ld.global.nc.u32   %r64, [%rd25];\n"
    "  setp.ge.u32   %p39, %r64, %r190;\n"
    "  ld.global.nc.u32   %r65, [%rd26];\n"
    "  or.b32    %r258, %r65, %r64;\n"
    "  setp.lt.s32   %p40, %r258, 0;\n"
    "  or.pred    %p41, %p39, %p40;\n"
    "  setp.ge.u32   %p42, %r65, %r7;\n"
    "  or.pred    %p43, %p42, %p41;\n"
    "  mov.u32   %r1117, -1;\n"
    "  mov.u32   %r1118, 0;\n"
    "  mov.u32   %r1119, %r1117;\n"
    "  @%p43 bra   $L__BB2_46;\n"
    "  setp.eq.s32   %p44, %r192, 0;\n"
    "  mov.u32   %r1118, 0;\n"
    "  @%p44 bra   $L__BB2_45;\n"
    "  rem.u32   %r260, %r65, %r192;\n"
    "  sub.s32   %r1118, %r65, %r260;\n"
    "$L__BB2_45:\n"
    "  mov.u32   %r1117, %r64;\n"
    "  mov.u32   %r1119, %r65;\n"
    "  bra.uni   $L__BB2_46;\n"
    "$L__BB2_41:\n"
    "  mov.u32   %r1117, -1;\n"
    "  mov.u32   %r1118, 0;\n"
    "  mov.u32   %r1119, %r1117;\n"
    "$L__BB2_46:\n"
    "  shr.u32   %r262, %r194, 5;\n"
    "  add.s32   %r263, %r262, %r5;\n"
    "  add.s32   %r264, %r263, -1;\n"
    "  div.u32   %r80, %r264, %r262;\n"
    "  mul.lo.s32   %r81, %r5, %r196;\n"
    "  cvt.u64.u32   %rd3, %r188;\n"
    "  cvt.u64.u32   %rd4, %r196;\n"
    "  mul.lo.s32   %r265, %r6, 136;\n"
    "  shl.b32   %r266, %r193, 1;\n"
    "  and.b32    %r267, %r266, 6;\n"
    "  or.b32    %r268, %r265, %r267;\n"
    "  shl.b32   %r269, %r268, 1;\n"
    "  mov.u32   %r270, _ZZ7l4_attnE2ks;\n"
    "  add.s32   %r82, %r270, %r269;\n"
    "  cvta.to.global.u64   %rd5, %rd11;\n"
    "  mov.u32   %r261, 0;\n"
    "  mov.u32   %r1120, %r261;\n"
    "$L__BB2_47:\n"
    "  setp.eq.s32   %p45, %r51, 0;\n"
    "  mov.u32   %r1122, -1;\n"
    "  mov.u32   %r1121, %r261;\n"
    "  mov.u32   %r1123, %r261;\n"
    "  @%p45 bra   $L__BB2_49;\n"
    "  mov.u32   %r274, _ZZ7l4_attnE4segs;\n"
    "  mad.lo.s32   %r275, %r1120, 12, %r274;\n"
    "  ld.shared.u32   %r1122, [%r275];\n"
    "  ld.shared.u32   %r1121, [%r275+4];\n"
    "  ld.shared.u32   %r1123, [%r275+8];\n"
    "$L__BB2_49:\n"
    "  setp.gt.u32   %p46, %r262, %r264;\n"
    "  @%p46 bra   $L__BB2_124;\n"
    "  ld.param.u32   %r1077, [l4_attn_param_10];\n"
    "  and.b32    %r90, %r1121, -16;\n"
    "  mov.u32   %r1124, 0;\n"
    "$L__BB2_51:\n"
    "  mov.u32   %r1125, 0;\n"
    "  shr.u32   %r298, %r193, 5;\n"
    "  mad.lo.s32   %r92, %r1124, %r262, %r298;\n"
    "  setp.lt.u32   %p47, %r92, %r5;\n"
    "  selp.b32   %r299, %r92, 0, %p47;\n"
    "  add.s32   %r300, %r299, %r81;\n"
    "  cvt.u64.u32   %rd7, %r300;\n"
    "  mov.u32   %r1126, %r1125;\n"
    "  mov.u32   %r1127, %r1125;\n"
    "  mov.u32   %r1128, %r1125;\n"
    "  mov.u32   %r1129, %r1125;\n"
    "  mov.u32   %r1130, %r1125;\n"
    "  mov.u32   %r1131, %r1125;\n"
    "  mov.u32   %r1132, %r1125;\n"
    "  mov.u32   %r1133, %r1125;\n"
    "  mov.u32   %r1134, %r1125;\n"
    "  mov.u32   %r1135, %r1125;\n"
    "  mov.u32   %r1136, %r1125;\n"
    "  mov.u32   %r1137, %r1125;\n"
    "  mov.u32   %r1138, %r1125;\n"
    "  mov.u32   %r1139, %r1125;\n"
    "  mov.u32   %r1140, %r1125;\n"
    "  @%p31 bra   $L__BB2_53;\n"
    "  cvta.to.global.u64   %rd27, %rd8;\n"
    "  cvt.u64.u32   %rd28, %r267;\n"
    "  setp.lt.u32   %p49, %r52, %r186;\n"
    "  selp.b32   %r303, %r52, 0, %p49;\n"
    "  mul.wide.u32   %rd29, %r303, %r187;\n"
    "  add.s64   %rd30, %rd29, %rd7;\n"
    "  shl.b64   %rd31, %rd30, 7;\n"
    "  or.b64    %rd32, %rd31, %rd28;\n"
    "  shl.b64   %rd33, %rd32, 1;\n"
    "  add.s64   %rd34, %rd27, %rd33;\n"
    "  ld.global.nc.u32   %r1140, [%rd34];\n"
    "  ld.global.nc.u32   %r1139, [%rd34+16];\n"
    "  ld.global.nc.u32   %r1138, [%rd34+32];\n"
    "  ld.global.nc.u32   %r1137, [%rd34+48];\n"
    "  ld.global.nc.u32   %r1136, [%rd34+64];\n"
    "  ld.global.nc.u32   %r1135, [%rd34+80];\n"
    "  ld.global.nc.u32   %r1134, [%rd34+96];\n"
    "  ld.global.nc.u32   %r1133, [%rd34+112];\n"
    "  ld.global.nc.u32   %r1132, [%rd34+128];\n"
    "  ld.global.nc.u32   %r1131, [%rd34+144];\n"
    "  ld.global.nc.u32   %r1130, [%rd34+160];\n"
    "  ld.global.nc.u32   %r1129, [%rd34+176];\n"
    "  ld.global.nc.u32   %r1128, [%rd34+192];\n"
    "  ld.global.nc.u32   %r1127, [%rd34+208];\n"
    "  ld.global.nc.u32   %r1126, [%rd34+224];\n"
    "  ld.global.nc.u32   %r1125, [%rd34+240];\n"
    "$L__BB2_53:\n"
    "  setp.ge.u32   %p50, %r63, %r186;\n"
    "  mov.u32   %r1141, 0;\n"
    "  mov.u32   %r1142, %r1141;\n"
    "  mov.u32   %r1143, %r1141;\n"
    "  mov.u32   %r1144, %r1141;\n"
    "  mov.u32   %r1145, %r1141;\n"
    "  mov.u32   %r1146, %r1141;\n"
    "  mov.u32   %r1147, %r1141;\n"
    "  mov.u32   %r1148, %r1141;\n"
    "  mov.u32   %r1149, %r1141;\n"
    "  mov.u32   %r1150, %r1141;\n"
    "  mov.u32   %r1151, %r1141;\n"
    "  mov.u32   %r1152, %r1141;\n"
    "  mov.u32   %r1153, %r1141;\n"
    "  mov.u32   %r1154, %r1141;\n"
    "  mov.u32   %r1155, %r1141;\n"
    "  mov.u32   %r1156, %r1141;\n"
    "  @%p50 bra   $L__BB2_55;\n"
    "  cvta.to.global.u64   %rd35, %rd8;\n"
    "  cvt.u64.u32   %rd36, %r267;\n"
    "  selp.b32   %r322, %r63, 0, %p38;\n"
    "  mul.wide.u32   %rd37, %r322, %r187;\n"
    "  add.s64   %rd38, %rd37, %rd7;\n"
    "  shl.b64   %rd39, %rd38, 7;\n"
    "  or.b64    %rd40, %rd39, %rd36;\n"
    "  shl.b64   %rd41, %rd40, 1;\n"
    "  add.s64   %rd42, %rd35, %rd41;\n"
    "  ld.global.nc.u32   %r1156, [%rd42];\n"
    "  ld.global.nc.u32   %r1155, [%rd42+16];\n"
    "  ld.global.nc.u32   %r1154, [%rd42+32];\n"
    "  ld.global.nc.u32   %r1153, [%rd42+48];\n"
    "  ld.global.nc.u32   %r1152, [%rd42+64];\n"
    "  ld.global.nc.u32   %r1151, [%rd42+80];\n"
    "  ld.global.nc.u32   %r1150, [%rd42+96];\n"
    "  ld.global.nc.u32   %r1149, [%rd42+112];\n"
    "  ld.global.nc.u32   %r1148, [%rd42+128];\n"
    "  ld.global.nc.u32   %r1147, [%rd42+144];\n"
    "  ld.global.nc.u32   %r1146, [%rd42+160];\n"
    "  ld.global.nc.u32   %r1145, [%rd42+176];\n"
    "  ld.global.nc.u32   %r1144, [%rd42+192];\n"
    "  ld.global.nc.u32   %r1143, [%rd42+208];\n"
    "  ld.global.nc.u32   %r1142, [%rd42+224];\n"
    "  ld.global.nc.u32   %r1141, [%rd42+240];\n"
    "$L__BB2_55:\n"
    "  mov.u32   %r324, -8388608;\n"
    "  mov.b32 %f1671, %r324;\n"
    "  mov.b32 %f1670, %r324;\n"
    "  setp.ge.s32   %p52, %r90, %r1123;\n"
    "  mov.f32   %f1606, 0f00000000;\n"
    "  mov.f32   %f1607, %f1606;\n"
    "  mov.f32   %f1608, %f1606;\n"
    "  mov.f32   %f1609, %f1606;\n"
    "  mov.f32   %f1610, %f1606;\n"
    "  mov.f32   %f1611, %f1606;\n"
    "  mov.f32   %f1612, %f1606;\n"
    "  mov.f32   %f1613, %f1606;\n"
    "  mov.f32   %f1614, %f1606;\n"
    "  mov.f32   %f1615, %f1606;\n"
    "  mov.f32   %f1616, %f1606;\n"
    "  mov.f32   %f1617, %f1606;\n"
    "  mov.f32   %f1618, %f1606;\n"
    "  mov.f32   %f1619, %f1606;\n"
    "  mov.f32   %f1620, %f1606;\n"
    "  mov.f32   %f1621, %f1606;\n"
    "  mov.f32   %f1622, %f1606;\n"
    "  mov.f32   %f1623, %f1606;\n"
    "  mov.f32   %f1624, %f1606;\n"
    "  mov.f32   %f1625, %f1606;\n"
    "  mov.f32   %f1626, %f1606;\n"
    "  mov.f32   %f1627, %f1606;\n"
    "  mov.f32   %f1628, %f1606;\n"
    "  mov.f32   %f1629, %f1606;\n"
    "  mov.f32   %f1630, %f1606;\n"
    "  mov.f32   %f1631, %f1606;\n"
    "  mov.f32   %f1632, %f1606;\n"
    "  mov.f32   %f1633, %f1606;\n"
    "  mov.f32   %f1634, %f1606;\n"
    "  mov.f32   %f1635, %f1606;\n"
    "  mov.f32   %f1636, %f1606;\n"
    "  mov.f32   %f1637, %f1606;\n"
    "  mov.f32   %f1638, %f1606;\n"
    "  mov.f32   %f1639, %f1606;\n"
    "  mov.f32   %f1640, %f1606;\n"
    "  mov.f32   %f1641, %f1606;\n"
    "  mov.f32   %f1642, %f1606;\n"
    "  mov.f32   %f1643, %f1606;\n"
    "  mov.f32   %f1644, %f1606;\n"
    "  mov.f32   %f1645, %f1606;\n"
    "  mov.f32   %f1646, %f1606;\n"
    "  mov.f32   %f1647, %f1606;\n"
    "  mov.f32   %f1648, %f1606;\n"
    "  mov.f32   %f1649, %f1606;\n"
    "  mov.f32   %f1650, %f1606;\n"
    "  mov.f32   %f1651, %f1606;\n"
    "  mov.f32   %f1652, %f1606;\n"
    "  mov.f32   %f1653, %f1606;\n"
    "  mov.f32   %f1654, %f1606;\n"
    "  mov.f32   %f1655, %f1606;\n"
    "  mov.f32   %f1656, %f1606;\n"
    "  mov.f32   %f1657, %f1606;\n"
    "  mov.f32   %f1658, %f1606;\n"
    "  mov.f32   %f1659, %f1606;\n"
    "  mov.f32   %f1660, %f1606;\n"
    "  mov.f32   %f1661, %f1606;\n"
    "  mov.f32   %f1662, %f1606;\n"
    "  mov.f32   %f1663, %f1606;\n"
    "  mov.f32   %f1664, %f1606;\n"
    "  mov.f32   %f1665, %f1606;\n"
    "  mov.f32   %f1666, %f1606;\n"
    "  mov.f32   %f1667, %f1606;\n"
    "  mov.f32   %f1668, %f1606;\n"
    "  mov.f32   %f1669, %f1606;\n"
    "  mov.f32   %f1672, %f1606;\n"
    "  mov.f32   %f1673, %f1606;\n"
    "  @%p52 bra   $L__BB2_114;\n"
    "  mov.f32   %f1606, 0f00000000;\n"
    "  mov.u32   %r1157, %r90;\n"
    "$L__BB2_57:\n"
    "  bar.sync 0;\n"
    "  setp.gt.u32   %p53, %r193, 1023;\n"
    "  @%p53 bra   $L__BB2_63;\n"
    "  mov.u32   %r1158, %r193;\n"
    "$L__BB2_59:\n"
    "  shr.u32   %r160, %r1158, 9;\n"
    "  shr.u32   %r329, %r1158, 4;\n"
    "  and.b32    %r161, %r329, 31;\n"
    "  and.b32    %r162, %r1158, 15;\n"
    "  add.s32   %r163, %r161, %r1157;\n"
    "  setp.ge.s32   %p54, %r163, %r1123;\n"
    "  mov.u32   %r1159, 0;\n"
    "  mov.u32   %r1160, %r1159;\n"
    "  mov.u32   %r1161, %r1159;\n"
    "  mov.u32   %r1162, %r1159;\n"
    "  @%p54 bra   $L__BB2_62;\n"
    "  ld.param.u32   %r1091, [l4_attn_param_12];\n"
    "  ld.param.u32   %r1090, [l4_attn_param_10];\n"
    "  max.s32   %r1089, %r1122, 0;\n"
    "  mul.wide.u32   %rd76, %r1089, %r1077;\n"
    "  shr.u32   %r334, %r163, 4;\n"
    "  cvt.u64.u32   %rd43, %r334;\n"
    "  add.s64   %rd44, %rd76, %rd43;\n"
    "  shl.b64   %rd45, %rd44, 2;\n"
    "  add.s64   %rd46, %rd5, %rd45;\n"
    "  ld.global.nc.u32   %r164, [%rd46];\n"
    "  setp.lt.s32   %p55, %r164, 0;\n"
    "  setp.ge.u32   %p56, %r164, %r1091;\n"
    "  or.pred    %p57, %p55, %p56;\n"
    "  @%p57 bra   $L__BB2_62;\n"
    "  ld.param.u64   %rd78, [l4_attn_param_2];\n"
    "  ld.param.u64   %rd77, [l4_attn_param_1];\n"
    "  setp.eq.s32   %p58, %r160, 0;\n"
    "  selp.b64   %rd47, %rd77, %rd78, %p58;\n"
    "  cvta.to.global.u64   %rd48, %rd47;\n"
    "  cvt.u64.u32   %rd49, %r164;\n"
    "  mul.lo.s64   %rd50, %rd49, %rd3;\n"
    "  add.s64   %rd51, %rd50, %rd4;\n"
    "  shl.b64   %rd52, %rd51, 4;\n"
    "  and.b32    %r335, %r163, 15;\n"
    "  cvt.u64.u32   %rd53, %r335;\n"
    "  or.b64    %rd54, %rd52, %rd53;\n"
    "  shl.b64   %rd55, %rd54, 7;\n"
    "  shl.b32   %r336, %r162, 3;\n"
    "  cvt.u64.u32   %rd56, %r336;\n"
    "  or.b64    %rd57, %rd55, %rd56;\n"
    "  shl.b64   %rd58, %rd57, 1;\n"
    "  add.s64   %rd59, %rd48, %rd58;\n"
    "  ld.global.nc.v4.u32   {%r1159, %r1160, %r1161, %r1162}, [%rd59];\n"
    "$L__BB2_62:\n"
    "  setp.eq.s32   %p59, %r160, 0;\n"
    "  mov.u32   %r341, _ZZ7l4_attnE2vs;\n"
    "  selp.b32   %r343, %r270, %r341, %p59;\n"
    "  shl.b32   %r344, %r162, 3;\n"
    "  mad.lo.s32   %r345, %r161, 136, %r344;\n"
    "  shl.b32   %r346, %r345, 1;\n"
    "  add.s32   %r347, %r343, %r346;\n"
    "  st.shared.v4.u32   [%r347], {%r1159, %r1160, %r1161, %r1162};\n"
    "  add.s32   %r1158, %r1158, %r194;\n"
    "  setp.lt.u32   %p60, %r1158, 1024;\n"
    "  @%p60 bra   $L__BB2_59;\n"
    "$L__BB2_63:\n"
    "  shr.u32   %r1080, %r193, 5;\n"
    "  mad.lo.s32   %r1079, %r1124, %r262, %r1080;\n"
    "  setp.ge.u32   %p61, %r1079, %r5;\n"
    "  bar.sync 0;\n"
    "  @%p61 bra   $L__BB2_113;\n"
    "  setp.eq.s32   %p62, %r1113, %r1122;\n"
    "  add.s32   %r174, %r1157, %r267;\n"
    "  ld.shared.u32   %r352, [%r82];\n"
    "  ld.shared.u32   %r353, [%r82+16];\n"
    "  mov.f32   %f486, 0f00000000;\n"
    "  mov.f32   %f487, %f486;\n"
    "  mov.f32   %f488, %f486;\n"
    "  mov.f32   %f489, %f486;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f486,%f487,%f488,%f489}, {%r1140,%r1156,%r1139,%r1155}, {%r352,%r353}, {%f486,%f487,%f488,%f489};\n"
    "  ld.shared.u32   %r358, [%r82+32];\n"
    "  ld.shared.u32   %r359, [%r82+48];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f486,%f487,%f488,%f489}, {%r1138,%r1154,%r1137,%r1153}, {%r358,%r359}, {%f486,%f487,%f488,%f489};\n"
    "  ld.shared.u32   %r364, [%r82+64];\n"
    "  ld.shared.u32   %r365, [%r82+80];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f486,%f487,%f488,%f489}, {%r1136,%r1152,%r1135,%r1151}, {%r364,%r365}, {%f486,%f487,%f488,%f489};\n"
    "  ld.shared.u32   %r370, [%r82+96];\n"
    "  ld.shared.u32   %r371, [%r82+112];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f486,%f487,%f488,%f489}, {%r1134,%r1150,%r1133,%r1149}, {%r370,%r371}, {%f486,%f487,%f488,%f489};\n"
    "  ld.shared.u32   %r376, [%r82+128];\n"
    "  ld.shared.u32   %r377, [%r82+144];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f486,%f487,%f488,%f489}, {%r1132,%r1148,%r1131,%r1147}, {%r376,%r377}, {%f486,%f487,%f488,%f489};\n"
    "  ld.shared.u32   %r382, [%r82+160];\n"
    "  ld.shared.u32   %r383, [%r82+176];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f486,%f487,%f488,%f489}, {%r1130,%r1146,%r1129,%r1145}, {%r382,%r383}, {%f486,%f487,%f488,%f489};\n"
    "  ld.shared.u32   %r388, [%r82+192];\n"
    "  ld.shared.u32   %r389, [%r82+208];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f486,%f487,%f488,%f489}, {%r1128,%r1144,%r1127,%r1143}, {%r388,%r389}, {%f486,%f487,%f488,%f489};\n"
    "  ld.shared.u32   %r394, [%r82+224];\n"
    "  ld.shared.u32   %r395, [%r82+240];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f486,%f487,%f488,%f489}, {%r1126,%r1142,%r1125,%r1141}, {%r394,%r395}, {%f486,%f487,%f488,%f489};\n"
    "  setp.ge.s32   %p63, %r174, %r1114;\n"
    "  and.pred    %p64, %p62, %p63;\n"
    "  setp.le.s32   %p65, %r174, %r1115;\n"
    "  and.pred    %p66, %p64, %p65;\n"
    "  @%p66 bra   $L__BB2_66;\n"
    "  bra.uni   $L__BB2_65;\n"
    "$L__BB2_66:\n"
    "  mul.f32   %f1590, %f486, %f343;\n"
    "  bra.uni   $L__BB2_67;\n"
    "$L__BB2_65:\n"
    "  mov.u32   %r398, -8388608;\n"
    "  mov.b32 %f1590, %r398;\n"
    "$L__BB2_67:\n"
    "  add.s32   %r1081, %r1157, %r267;\n"
    "  add.s32   %r176, %r1081, 1;\n"
    "  setp.ge.s32   %p67, %r176, %r1114;\n"
    "  and.pred    %p69, %p62, %p67;\n"
    "  setp.lt.s32   %p70, %r1081, %r1115;\n"
    "  and.pred    %p71, %p69, %p70;\n"
    "  @%p71 bra   $L__BB2_69;\n"
    "  bra.uni   $L__BB2_68;\n"
    "$L__BB2_69:\n"
    "  mul.f32   %f1591, %f487, %f343;\n"
    "  bra.uni   $L__BB2_70;\n"
    "$L__BB2_68:\n"
    "  mov.u32   %r399, -8388608;\n"
    "  mov.b32 %f1591, %r399;\n"
    "$L__BB2_70:\n"
    "  add.s32   %r1082, %r1157, %r267;\n"
    "  setp.ge.s32   %p72, %r1082, %r1118;\n"
    "  setp.eq.s32   %p73, %r1117, %r1122;\n"
    "  and.pred    %p74, %p73, %p72;\n"
    "  setp.le.s32   %p75, %r1082, %r1119;\n"
    "  and.pred    %p76, %p74, %p75;\n"
    "  @%p76 bra   $L__BB2_72;\n"
    "  bra.uni   $L__BB2_71;\n"
    "$L__BB2_72:\n"
    "  mul.f32   %f1592, %f488, %f343;\n"
    "  bra.uni   $L__BB2_73;\n"
    "$L__BB2_71:\n"
    "  mov.u32   %r400, -8388608;\n"
    "  mov.b32 %f1592, %r400;\n"
    "$L__BB2_73:\n"
    "  add.s32   %r1083, %r1157, %r267;\n"
    "  setp.ge.s32   %p77, %r176, %r1118;\n"
    "  and.pred    %p79, %p73, %p77;\n"
    "  setp.lt.s32   %p80, %r1083, %r1119;\n"
    "  and.pred    %p81, %p79, %p80;\n"
    "  @%p81 bra   $L__BB2_75;\n"
    "  bra.uni   $L__BB2_74;\n"
    "$L__BB2_75:\n"
    "  mul.f32   %f1593, %f489, %f343;\n"
    "  bra.uni   $L__BB2_76;\n"
    "$L__BB2_74:\n"
    "  mov.u32   %r401, -8388608;\n"
    "  mov.b32 %f1593, %r401;\n"
    "$L__BB2_76:\n"
    "  add.s32   %r1084, %r1157, %r267;\n"
    "  ld.shared.u32   %r406, [%r82+2176];\n"
    "  ld.shared.u32   %r407, [%r82+2192];\n"
    "  mov.f32   %f554, 0f00000000;\n"
    "  mov.f32   %f555, %f554;\n"
    "  mov.f32   %f556, %f554;\n"
    "  mov.f32   %f557, %f554;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f554,%f555,%f556,%f557}, {%r1140,%r1156,%r1139,%r1155}, {%r406,%r407}, {%f554,%f555,%f556,%f557};\n"
    "  ld.shared.u32   %r412, [%r82+2208];\n"
    "  ld.shared.u32   %r413, [%r82+2224];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f554,%f555,%f556,%f557}, {%r1138,%r1154,%r1137,%r1153}, {%r412,%r413}, {%f554,%f555,%f556,%f557};\n"
    "  ld.shared.u32   %r418, [%r82+2240];\n"
    "  ld.shared.u32   %r419, [%r82+2256];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f554,%f555,%f556,%f557}, {%r1136,%r1152,%r1135,%r1151}, {%r418,%r419}, {%f554,%f555,%f556,%f557};\n"
    "  ld.shared.u32   %r424, [%r82+2272];\n"
    "  ld.shared.u32   %r425, [%r82+2288];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f554,%f555,%f556,%f557}, {%r1134,%r1150,%r1133,%r1149}, {%r424,%r425}, {%f554,%f555,%f556,%f557};\n"
    "  ld.shared.u32   %r430, [%r82+2304];\n"
    "  ld.shared.u32   %r431, [%r82+2320];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f554,%f555,%f556,%f557}, {%r1132,%r1148,%r1131,%r1147}, {%r430,%r431}, {%f554,%f555,%f556,%f557};\n"
    "  ld.shared.u32   %r436, [%r82+2336];\n"
    "  ld.shared.u32   %r437, [%r82+2352];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f554,%f555,%f556,%f557}, {%r1130,%r1146,%r1129,%r1145}, {%r436,%r437}, {%f554,%f555,%f556,%f557};\n"
    "  ld.shared.u32   %r442, [%r82+2368];\n"
    "  ld.shared.u32   %r443, [%r82+2384];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f554,%f555,%f556,%f557}, {%r1128,%r1144,%r1127,%r1143}, {%r442,%r443}, {%f554,%f555,%f556,%f557};\n"
    "  ld.shared.u32   %r448, [%r82+2400];\n"
    "  ld.shared.u32   %r449, [%r82+2416];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f554,%f555,%f556,%f557}, {%r1126,%r1142,%r1125,%r1141}, {%r448,%r449}, {%f554,%f555,%f556,%f557};\n"
    "  add.s32   %r177, %r1084, 8;\n"
    "  setp.ge.s32   %p82, %r177, %r1114;\n"
    "  and.pred    %p84, %p62, %p82;\n"
    "  setp.le.s32   %p85, %r177, %r1115;\n"
    "  and.pred    %p86, %p84, %p85;\n"
    "  @%p86 bra   $L__BB2_78;\n"
    "  bra.uni   $L__BB2_77;\n"
    "$L__BB2_78:\n"
    "  mul.f32   %f1594, %f554, %f343;\n"
    "  bra.uni   $L__BB2_79;\n"
    "$L__BB2_77:\n"
    "  mov.u32   %r450, -8388608;\n"
    "  mov.b32 %f1594, %r450;\n"
    "$L__BB2_79:\n"
    "  add.s32   %r1085, %r1157, %r267;\n"
    "  add.s32   %r178, %r1085, 9;\n"
    "  setp.ge.s32   %p87, %r178, %r1114;\n"
    "  and.pred    %p89, %p62, %p87;\n"
    "  setp.le.s32   %p90, %r178, %r1115;\n"
    "  and.pred    %p91, %p89, %p90;\n"
    "  @%p91 bra   $L__BB2_81;\n"
    "  bra.uni   $L__BB2_80;\n"
    "$L__BB2_81:\n"
    "  mul.f32   %f1595, %f555, %f343;\n"
    "  bra.uni   $L__BB2_82;\n"
    "$L__BB2_80:\n"
    "  mov.u32   %r451, -8388608;\n"
    "  mov.b32 %f1595, %r451;\n"
    "$L__BB2_82:\n"
    "  add.s32   %r1093, %r1157, %r267;\n"
    "  add.s32   %r1092, %r1093, 8;\n"
    "  setp.ge.s32   %p92, %r1092, %r1118;\n"
    "  and.pred    %p94, %p73, %p92;\n"
    "  setp.le.s32   %p95, %r1092, %r1119;\n"
    "  and.pred    %p96, %p94, %p95;\n"
    "  @%p96 bra   $L__BB2_84;\n"
    "  bra.uni   $L__BB2_83;\n"
    "$L__BB2_84:\n"
    "  mul.f32   %f1596, %f556, %f343;\n"
    "  bra.uni   $L__BB2_85;\n"
    "$L__BB2_83:\n"
    "  mov.u32   %r452, -8388608;\n"
    "  mov.b32 %f1596, %r452;\n"
    "$L__BB2_85:\n"
    "  setp.ge.s32   %p97, %r178, %r1118;\n"
    "  and.pred    %p99, %p73, %p97;\n"
    "  setp.le.s32   %p100, %r178, %r1119;\n"
    "  and.pred    %p101, %p99, %p100;\n"
    "  @%p101 bra   $L__BB2_87;\n"
    "  bra.uni   $L__BB2_86;\n"
    "$L__BB2_87:\n"
    "  mul.f32   %f1597, %f557, %f343;\n"
    "  bra.uni   $L__BB2_88;\n"
    "$L__BB2_86:\n"
    "  mov.u32   %r453, -8388608;\n"
    "  mov.b32 %f1597, %r453;\n"
    "$L__BB2_88:\n"
    "  add.s32   %r1086, %r1157, %r267;\n"
    "  ld.shared.u32   %r458, [%r82+4352];\n"
    "  ld.shared.u32   %r459, [%r82+4368];\n"
    "  mov.f32   %f622, 0f00000000;\n"
    "  mov.f32   %f623, %f622;\n"
    "  mov.f32   %f624, %f622;\n"
    "  mov.f32   %f625, %f622;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f622,%f623,%f624,%f625}, {%r1140,%r1156,%r1139,%r1155}, {%r458,%r459}, {%f622,%f623,%f624,%f625};\n"
    "  ld.shared.u32   %r464, [%r82+4384];\n"
    "  ld.shared.u32   %r465, [%r82+4400];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f622,%f623,%f624,%f625}, {%r1138,%r1154,%r1137,%r1153}, {%r464,%r465}, {%f622,%f623,%f624,%f625};\n"
    "  ld.shared.u32   %r470, [%r82+4416];\n"
    "  ld.shared.u32   %r471, [%r82+4432];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f622,%f623,%f624,%f625}, {%r1136,%r1152,%r1135,%r1151}, {%r470,%r471}, {%f622,%f623,%f624,%f625};\n"
    "  ld.shared.u32   %r476, [%r82+4448];\n"
    "  ld.shared.u32   %r477, [%r82+4464];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f622,%f623,%f624,%f625}, {%r1134,%r1150,%r1133,%r1149}, {%r476,%r477}, {%f622,%f623,%f624,%f625};\n"
    "  ld.shared.u32   %r482, [%r82+4480];\n"
    "  ld.shared.u32   %r483, [%r82+4496];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f622,%f623,%f624,%f625}, {%r1132,%r1148,%r1131,%r1147}, {%r482,%r483}, {%f622,%f623,%f624,%f625};\n"
    "  ld.shared.u32   %r488, [%r82+4512];\n"
    "  ld.shared.u32   %r489, [%r82+4528];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f622,%f623,%f624,%f625}, {%r1130,%r1146,%r1129,%r1145}, {%r488,%r489}, {%f622,%f623,%f624,%f625};\n"
    "  ld.shared.u32   %r494, [%r82+4544];\n"
    "  ld.shared.u32   %r495, [%r82+4560];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f622,%f623,%f624,%f625}, {%r1128,%r1144,%r1127,%r1143}, {%r494,%r495}, {%f622,%f623,%f624,%f625};\n"
    "  ld.shared.u32   %r500, [%r82+4576];\n"
    "  ld.shared.u32   %r501, [%r82+4592];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f622,%f623,%f624,%f625}, {%r1126,%r1142,%r1125,%r1141}, {%r500,%r501}, {%f622,%f623,%f624,%f625};\n"
    "  add.s32   %r179, %r1086, 16;\n"
    "  setp.ge.s32   %p102, %r179, %r1114;\n"
    "  and.pred    %p104, %p62, %p102;\n"
    "  setp.le.s32   %p105, %r179, %r1115;\n"
    "  and.pred    %p106, %p104, %p105;\n"
    "  @%p106 bra   $L__BB2_90;\n"
    "  bra.uni   $L__BB2_89;\n"
    "$L__BB2_90:\n"
    "  mul.f32   %f1598, %f622, %f343;\n"
    "  bra.uni   $L__BB2_91;\n"
    "$L__BB2_89:\n"
    "  mov.u32   %r502, -8388608;\n"
    "  mov.b32 %f1598, %r502;\n"
    "$L__BB2_91:\n"
    "  add.s32   %r1087, %r1157, %r267;\n"
    "  add.s32   %r180, %r1087, 17;\n"
    "  setp.ge.s32   %p107, %r180, %r1114;\n"
    "  and.pred    %p109, %p62, %p107;\n"
    "  setp.le.s32   %p110, %r180, %r1115;\n"
    "  and.pred    %p111, %p109, %p110;\n"
    "  @%p111 bra   $L__BB2_93;\n"
    "  bra.uni   $L__BB2_92;\n"
    "$L__BB2_93:\n"
    "  mul.f32   %f1599, %f623, %f343;\n"
    "  bra.uni   $L__BB2_94;\n"
    "$L__BB2_92:\n"
    "  mov.u32   %r503, -8388608;\n"
    "  mov.b32 %f1599, %r503;\n"
    "$L__BB2_94:\n"
    "  add.s32   %r1095, %r1157, %r267;\n"
    "  add.s32   %r1094, %r1095, 16;\n"
    "  setp.ge.s32   %p112, %r1094, %r1118;\n"
    "  and.pred    %p114, %p73, %p112;\n"
    "  setp.le.s32   %p115, %r1094, %r1119;\n"
    "  and.pred    %p116, %p114, %p115;\n"
    "  @%p116 bra   $L__BB2_96;\n"
    "  bra.uni   $L__BB2_95;\n"
    "$L__BB2_96:\n"
    "  mul.f32   %f1600, %f624, %f343;\n"
    "  bra.uni   $L__BB2_97;\n"
    "$L__BB2_95:\n"
    "  mov.u32   %r504, -8388608;\n"
    "  mov.b32 %f1600, %r504;\n"
    "$L__BB2_97:\n"
    "  setp.ge.s32   %p117, %r180, %r1118;\n"
    "  and.pred    %p119, %p73, %p117;\n"
    "  setp.le.s32   %p120, %r180, %r1119;\n"
    "  and.pred    %p121, %p119, %p120;\n"
    "  @%p121 bra   $L__BB2_99;\n"
    "  bra.uni   $L__BB2_98;\n"
    "$L__BB2_99:\n"
    "  mul.f32   %f1601, %f625, %f343;\n"
    "  bra.uni   $L__BB2_100;\n"
    "$L__BB2_98:\n"
    "  mov.u32   %r505, -8388608;\n"
    "  mov.b32 %f1601, %r505;\n"
    "$L__BB2_100:\n"
    "  add.s32   %r1088, %r1157, %r267;\n"
    "  ld.shared.u32   %r510, [%r82+6528];\n"
    "  ld.shared.u32   %r511, [%r82+6544];\n"
    "  mov.f32   %f690, 0f00000000;\n"
    "  mov.f32   %f691, %f690;\n"
    "  mov.f32   %f692, %f690;\n"
    "  mov.f32   %f693, %f690;\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f690,%f691,%f692,%f693}, {%r1140,%r1156,%r1139,%r1155}, {%r510,%r511}, {%f690,%f691,%f692,%f693};\n"
    "  ld.shared.u32   %r516, [%r82+6560];\n"
    "  ld.shared.u32   %r517, [%r82+6576];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f690,%f691,%f692,%f693}, {%r1138,%r1154,%r1137,%r1153}, {%r516,%r517}, {%f690,%f691,%f692,%f693};\n"
    "  ld.shared.u32   %r522, [%r82+6592];\n"
    "  ld.shared.u32   %r523, [%r82+6608];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f690,%f691,%f692,%f693}, {%r1136,%r1152,%r1135,%r1151}, {%r522,%r523}, {%f690,%f691,%f692,%f693};\n"
    "  ld.shared.u32   %r528, [%r82+6624];\n"
    "  ld.shared.u32   %r529, [%r82+6640];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f690,%f691,%f692,%f693}, {%r1134,%r1150,%r1133,%r1149}, {%r528,%r529}, {%f690,%f691,%f692,%f693};\n"
    "  ld.shared.u32   %r534, [%r82+6656];\n"
    "  ld.shared.u32   %r535, [%r82+6672];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f690,%f691,%f692,%f693}, {%r1132,%r1148,%r1131,%r1147}, {%r534,%r535}, {%f690,%f691,%f692,%f693};\n"
    "  ld.shared.u32   %r540, [%r82+6688];\n"
    "  ld.shared.u32   %r541, [%r82+6704];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f690,%f691,%f692,%f693}, {%r1130,%r1146,%r1129,%r1145}, {%r540,%r541}, {%f690,%f691,%f692,%f693};\n"
    "  ld.shared.u32   %r546, [%r82+6720];\n"
    "  ld.shared.u32   %r547, [%r82+6736];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f690,%f691,%f692,%f693}, {%r1128,%r1144,%r1127,%r1143}, {%r546,%r547}, {%f690,%f691,%f692,%f693};\n"
    "  ld.shared.u32   %r552, [%r82+6752];\n"
    "  ld.shared.u32   %r553, [%r82+6768];\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f690,%f691,%f692,%f693}, {%r1126,%r1142,%r1125,%r1141}, {%r552,%r553}, {%f690,%f691,%f692,%f693};\n"
    "  add.s32   %r181, %r1088, 24;\n"
    "  setp.ge.s32   %p122, %r181, %r1114;\n"
    "  and.pred    %p124, %p62, %p122;\n"
    "  setp.le.s32   %p125, %r181, %r1115;\n"
    "  and.pred    %p126, %p124, %p125;\n"
    "  @%p126 bra   $L__BB2_102;\n"
    "  bra.uni   $L__BB2_101;\n"
    "$L__BB2_102:\n"
    "  mul.f32   %f1602, %f690, %f343;\n"
    "  bra.uni   $L__BB2_103;\n"
    "$L__BB2_101:\n"
    "  mov.u32   %r554, -8388608;\n"
    "  mov.b32 %f1602, %r554;\n"
    "$L__BB2_103:\n"
    "  add.s32   %r1072, %r1157, %r267;\n"
    "  add.s32   %r182, %r1072, 25;\n"
    "  setp.ge.s32   %p127, %r182, %r1114;\n"
    "  and.pred    %p129, %p62, %p127;\n"
    "  setp.le.s32   %p130, %r182, %r1115;\n"
    "  and.pred    %p131, %p129, %p130;\n"
    "  @%p131 bra   $L__BB2_105;\n"
    "  bra.uni   $L__BB2_104;\n"
    "$L__BB2_105:\n"
    "  mul.f32   %f1603, %f691, %f343;\n"
    "  bra.uni   $L__BB2_106;\n"
    "$L__BB2_104:\n"
    "  mov.u32   %r555, -8388608;\n"
    "  mov.b32 %f1603, %r555;\n"
    "$L__BB2_106:\n"
    "  add.s32   %r1074, %r1157, %r267;\n"
    "  add.s32   %r1073, %r1074, 24;\n"
    "  setp.ge.s32   %p132, %r1073, %r1118;\n"
    "  and.pred    %p134, %p73, %p132;\n"
    "  setp.le.s32   %p135, %r1073, %r1119;\n"
    "  and.pred    %p136, %p134, %p135;\n"
    "  @%p136 bra   $L__BB2_108;\n"
    "  bra.uni   $L__BB2_107;\n"
    "$L__BB2_108:\n"
    "  mul.f32   %f1604, %f692, %f343;\n"
    "  bra.uni   $L__BB2_109;\n"
    "$L__BB2_107:\n"
    "  mov.u32   %r556, -8388608;\n"
    "  mov.b32 %f1604, %r556;\n"
    "$L__BB2_109:\n"
    "  setp.ge.s32   %p137, %r182, %r1118;\n"
    "  and.pred    %p139, %p73, %p137;\n"
    "  setp.le.s32   %p140, %r182, %r1119;\n"
    "  and.pred    %p141, %p139, %p140;\n"
    "  @%p141 bra   $L__BB2_111;\n"
    "  bra.uni   $L__BB2_110;\n"
    "$L__BB2_111:\n"
    "  mul.f32   %f1605, %f693, %f343;\n"
    "  bra.uni   $L__BB2_112;\n"
    "$L__BB2_110:\n"
    "  mov.u32   %r557, -8388608;\n"
    "  mov.b32 %f1605, %r557;\n"
    "$L__BB2_112:\n"
    "  mov.u32   %r581, -8388608;\n"
    "  mov.b32 %f750, %r581;\n"
    "  max.f32 %f751, %f1590, %f1591;\n"
    "  max.f32 %f754, %f750, %f751;\n"
    "  max.f32 %f757, %f1594, %f1595;\n"
    "  max.f32 %f760, %f754, %f757;\n"
    "  max.f32 %f763, %f1598, %f1599;\n"
    "  max.f32 %f766, %f760, %f763;\n"
    "  max.f32 %f769, %f1602, %f1603;\n"
    "  max.f32 %f772, %f766, %f769;\n"
    "  mov.b32 %r559, %f772;\n"
    "  mov.u32   %r574, 1;\n"
    "  shfl.sync.bfly.b32 %r560, %r559, %r574, 31, -1;\n"
    "  mov.b32 %f776, %r560;\n"
    "  max.f32 %f777, %f772, %f776;\n"
    "  mov.b32 %r564, %f777;\n"
    "  mov.u32   %r579, 2;\n"
    "  shfl.sync.bfly.b32 %r565, %r564, %r579, 31, -1;\n"
    "  mov.b32 %f781, %r565;\n"
    "  max.f32 %f782, %f777, %f781;\n"
    "  max.f32 %f785, %f1671, %f782;\n"
    "  mov.b32 %f788, %r581;\n"
    "  setp.eq.f32   %p142, %f785, %f788;\n"
    "  selp.f32   %f1424, 0f00000000, %f785, %p142;\n"
    "  sub.f32   %f790, %f1671, %f1424;\n"
    "  ex2.approx.ftz.f32 %f789, %f790;\n"
    "  sub.f32   %f792, %f1590, %f1424;\n"
    "  ex2.approx.ftz.f32 %f791, %f792;\n"
    "  sub.f32   %f794, %f1591, %f1424;\n"
    "  ex2.approx.ftz.f32 %f793, %f794;\n"
    "  add.f32   %f1425, %f793, %f791;\n"
    "  add.f32   %f1426, %f1425, 0f00000000;\n"
    "  sub.f32   %f796, %f1594, %f1424;\n"
    "  ex2.approx.ftz.f32 %f795, %f796;\n"
    "  sub.f32   %f798, %f1595, %f1424;\n"
    "  ex2.approx.ftz.f32 %f797, %f798;\n"
    "  add.f32   %f1427, %f797, %f795;\n"
    "  add.f32   %f1428, %f1426, %f1427;\n"
    "  sub.f32   %f800, %f1598, %f1424;\n"
    "  ex2.approx.ftz.f32 %f799, %f800;\n"
    "  sub.f32   %f802, %f1599, %f1424;\n"
    "  ex2.approx.ftz.f32 %f801, %f802;\n"
    "  add.f32   %f1429, %f801, %f799;\n"
    "  add.f32   %f1430, %f1428, %f1429;\n"
    "  sub.f32   %f804, %f1602, %f1424;\n"
    "  ex2.approx.ftz.f32 %f803, %f804;\n"
    "  sub.f32   %f806, %f1603, %f1424;\n"
    "  ex2.approx.ftz.f32 %f805, %f806;\n"
    "  add.f32   %f1431, %f805, %f803;\n"
    "  add.f32   %f1432, %f1430, %f1431;\n"
    "  fma.rn.f32   %f1673, %f789, %f1673, %f1432;\n"
    "  mul.f32   %f1669, %f789, %f1669;\n"
    "  mul.f32   %f1668, %f789, %f1668;\n"
    "  mul.f32   %f1665, %f789, %f1665;\n"
    "  mul.f32   %f1664, %f789, %f1664;\n"
    "  mul.f32   %f1661, %f789, %f1661;\n"
    "  mul.f32   %f1660, %f789, %f1660;\n"
    "  mul.f32   %f1657, %f789, %f1657;\n"
    "  mul.f32   %f1656, %f789, %f1656;\n"
    "  mul.f32   %f1653, %f789, %f1653;\n"
    "  mul.f32   %f1652, %f789, %f1652;\n"
    "  mul.f32   %f1649, %f789, %f1649;\n"
    "  mul.f32   %f1648, %f789, %f1648;\n"
    "  mul.f32   %f1645, %f789, %f1645;\n"
    "  mul.f32   %f1644, %f789, %f1644;\n"
    "  mul.f32   %f1641, %f789, %f1641;\n"
    "  mul.f32   %f1640, %f789, %f1640;\n"
    "  mul.f32   %f1637, %f789, %f1637;\n"
    "  mul.f32   %f1636, %f789, %f1636;\n"
    "  mul.f32   %f1633, %f789, %f1633;\n"
    "  mul.f32   %f1632, %f789, %f1632;\n"
    "  mul.f32   %f1629, %f789, %f1629;\n"
    "  mul.f32   %f1628, %f789, %f1628;\n"
    "  mul.f32   %f1625, %f789, %f1625;\n"
    "  mul.f32   %f1624, %f789, %f1624;\n"
    "  mul.f32   %f1621, %f789, %f1621;\n"
    "  mul.f32   %f1620, %f789, %f1620;\n"
    "  mul.f32   %f1617, %f789, %f1617;\n"
    "  mul.f32   %f1616, %f789, %f1616;\n"
    "  mul.f32   %f1613, %f789, %f1613;\n"
    "  mul.f32   %f1612, %f789, %f1612;\n"
    "  mul.f32   %f1609, %f789, %f1609;\n"
    "  mul.f32   %f1608, %f789, %f1608;\n"
    "  mov.b32 %f807, %r581;\n"
    "  max.f32 %f808, %f1592, %f1593;\n"
    "  max.f32 %f811, %f807, %f808;\n"
    "  max.f32 %f814, %f1596, %f1597;\n"
    "  max.f32 %f817, %f811, %f814;\n"
    "  max.f32 %f820, %f1600, %f1601;\n"
    "  max.f32 %f823, %f817, %f820;\n"
    "  max.f32 %f826, %f1604, %f1605;\n"
    "  max.f32 %f829, %f823, %f826;\n"
    "  mov.b32 %r571, %f829;\n"
    "  shfl.sync.bfly.b32 %r572, %r571, %r574, 31, -1;\n"
    "  mov.b32 %f833, %r572;\n"
    "  max.f32 %f834, %f829, %f833;\n"
    "  mov.b32 %r576, %f834;\n"
    "  shfl.sync.bfly.b32 %r577, %r576, %r579, 31, -1;\n"
    "  mov.b32 %f838, %r577;\n"
    "  max.f32 %f839, %f834, %f838;\n"
    "  max.f32 %f842, %f1670, %f839;\n"
    "  mov.b32 %f845, %r581;\n"
    "  setp.eq.f32   %p143, %f842, %f845;\n"
    "  selp.f32   %f1433, 0f00000000, %f842, %p143;\n"
    "  sub.f32   %f847, %f1670, %f1433;\n"
    "  ex2.approx.ftz.f32 %f846, %f847;\n"
    "  sub.f32   %f849, %f1592, %f1433;\n"
    "  ex2.approx.ftz.f32 %f848, %f849;\n"
    "  sub.f32   %f851, %f1593, %f1433;\n"
    "  ex2.approx.ftz.f32 %f850, %f851;\n"
    "  add.f32   %f1434, %f850, %f848;\n"
    "  add.f32   %f1435, %f1434, 0f00000000;\n"
    "  sub.f32   %f853, %f1596, %f1433;\n"
    "  ex2.approx.ftz.f32 %f852, %f853;\n"
    "  sub.f32   %f855, %f1597, %f1433;\n"
    "  ex2.approx.ftz.f32 %f854, %f855;\n"
    "  add.f32   %f1436, %f854, %f852;\n"
    "  add.f32   %f1437, %f1435, %f1436;\n"
    "  sub.f32   %f857, %f1600, %f1433;\n"
    "  ex2.approx.ftz.f32 %f856, %f857;\n"
    "  sub.f32   %f859, %f1601, %f1433;\n"
    "  ex2.approx.ftz.f32 %f858, %f859;\n"
    "  add.f32   %f1438, %f858, %f856;\n"
    "  add.f32   %f1439, %f1437, %f1438;\n"
    "  sub.f32   %f861, %f1604, %f1433;\n"
    "  ex2.approx.ftz.f32 %f860, %f861;\n"
    "  sub.f32   %f863, %f1605, %f1433;\n"
    "  ex2.approx.ftz.f32 %f862, %f863;\n"
    "  add.f32   %f1440, %f862, %f860;\n"
    "  add.f32   %f1441, %f1439, %f1440;\n"
    "  fma.rn.f32   %f1672, %f846, %f1672, %f1441;\n"
    "  mul.f32   %f1667, %f846, %f1667;\n"
    "  mul.f32   %f1666, %f846, %f1666;\n"
    "  mul.f32   %f1663, %f846, %f1663;\n"
    "  mul.f32   %f1662, %f846, %f1662;\n"
    "  mul.f32   %f1659, %f846, %f1659;\n"
    "  mul.f32   %f1658, %f846, %f1658;\n"
    "  mul.f32   %f1655, %f846, %f1655;\n"
    "  mul.f32   %f1654, %f846, %f1654;\n"
    "  mul.f32   %f1651, %f846, %f1651;\n"
    "  mul.f32   %f1650, %f846, %f1650;\n"
    "  mul.f32   %f1647, %f846, %f1647;\n"
    "  mul.f32   %f1646, %f846, %f1646;\n"
    "  mul.f32   %f1643, %f846, %f1643;\n"
    "  mul.f32   %f1642, %f846, %f1642;\n"
    "  mul.f32   %f1639, %f846, %f1639;\n"
    "  mul.f32   %f1638, %f846, %f1638;\n"
    "  mul.f32   %f1635, %f846, %f1635;\n"
    "  mul.f32   %f1634, %f846, %f1634;\n"
    "  mul.f32   %f1631, %f846, %f1631;\n"
    "  mul.f32   %f1630, %f846, %f1630;\n"
    "  mul.f32   %f1627, %f846, %f1627;\n"
    "  mul.f32   %f1626, %f846, %f1626;\n"
    "  mul.f32   %f1623, %f846, %f1623;\n"
    "  mul.f32   %f1622, %f846, %f1622;\n"
    "  mul.f32   %f1619, %f846, %f1619;\n"
    "  mul.f32   %f1618, %f846, %f1618;\n"
    "  mul.f32   %f1615, %f846, %f1615;\n"
    "  mul.f32   %f1614, %f846, %f1614;\n"
    "  mul.f32   %f1611, %f846, %f1611;\n"
    "  mul.f32   %f1610, %f846, %f1610;\n"
    "  mul.f32   %f1607, %f846, %f1607;\n"
    "  mul.f32   %f1606, %f846, %f1606;\n"
    "  cvt.rn.bf16x2.f32 %r582, %f793, %f791;\n"
    "  cvt.rn.bf16x2.f32 %r583, %f850, %f848;\n"
    "  shl.b32   %r584, %r582, 16;\n"
    "  mov.b32 %f868, %r584;\n"
    "  sub.f32   %f871, %f791, %f868;\n"
    "  and.b32    %r585, %r582, -65536;\n"
    "  mov.b32 %f869, %r585;\n"
    "  sub.f32   %f870, %f793, %f869;\n"
    "  cvt.rn.bf16x2.f32 %r586, %f870, %f871;\n"
    "  shl.b32   %r587, %r583, 16;\n"
    "  mov.b32 %f872, %r587;\n"
    "  sub.f32   %f875, %f848, %f872;\n"
    "  and.b32    %r588, %r583, -65536;\n"
    "  mov.b32 %f873, %r588;\n"
    "  sub.f32   %f874, %f850, %f873;\n"
    "  cvt.rn.bf16x2.f32 %r589, %f874, %f875;\n"
    "  cvt.rn.bf16x2.f32 %r590, %f797, %f795;\n"
    "  cvt.rn.bf16x2.f32 %r591, %f854, %f852;\n"
    "  shl.b32   %r592, %r590, 16;\n"
    "  mov.b32 %f880, %r592;\n"
    "  sub.f32   %f883, %f795, %f880;\n"
    "  and.b32    %r593, %r590, -65536;\n"
    "  mov.b32 %f881, %r593;\n"
    "  sub.f32   %f882, %f797, %f881;\n"
    "  cvt.rn.bf16x2.f32 %r594, %f882, %f883;\n"
    "  shl.b32   %r595, %r591, 16;\n"
    "  mov.b32 %f884, %r595;\n"
    "  sub.f32   %f887, %f852, %f884;\n"
    "  and.b32    %r596, %r591, -65536;\n"
    "  mov.b32 %f885, %r596;\n"
    "  sub.f32   %f886, %f854, %f885;\n"
    "  cvt.rn.bf16x2.f32 %r597, %f886, %f887;\n"
    "  and.b32    %r998, %r193, 3;\n"
    "  mul.lo.s32   %r999, %r998, 272;\n"
    "  or.b32    %r1002, %r999, %r6;\n"
    "  shl.b32   %r1003, %r1002, 1;\n"
    "  mov.u32   %r1004, _ZZ7l4_attnE2vs;\n"
    "  add.s32   %r1005, %r1004, %r1003;\n"
    "  ld.shared.u16   %rs1, [%r1005];\n"
    "  ld.shared.u16   %rs2, [%r1005+272];\n"
    "  mov.b32   %r602, {%rs1, %rs2};\n"
    "  ld.shared.u16   %rs3, [%r1005+2176];\n"
    "  ld.shared.u16   %rs4, [%r1005+2448];\n"
    "  mov.b32   %r603, {%rs3, %rs4};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1669,%f1668,%f1667,%f1666}, {%r582,%r583,%r590,%r591}, {%r602,%r603}, {%f1669,%f1668,%f1667,%f1666};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1669,%f1668,%f1667,%f1666}, {%r586,%r589,%r594,%r597}, {%r602,%r603}, {%f1669,%f1668,%f1667,%f1666};\n"
    "  ld.shared.u16   %rs5, [%r1005+16];\n"
    "  ld.shared.u16   %rs6, [%r1005+288];\n"
    "  mov.b32   %r614, {%rs5, %rs6};\n"
    "  ld.shared.u16   %rs7, [%r1005+2192];\n"
    "  ld.shared.u16   %rs8, [%r1005+2464];\n"
    "  mov.b32   %r615, {%rs7, %rs8};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1665,%f1664,%f1663,%f1662}, {%r582,%r583,%r590,%r591}, {%r614,%r615}, {%f1665,%f1664,%f1663,%f1662};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1665,%f1664,%f1663,%f1662}, {%r586,%r589,%r594,%r597}, {%r614,%r615}, {%f1665,%f1664,%f1663,%f1662};\n"
    "  ld.shared.u16   %rs9, [%r1005+32];\n"
    "  ld.shared.u16   %rs10, [%r1005+304];\n"
    "  mov.b32   %r626, {%rs9, %rs10};\n"
    "  ld.shared.u16   %rs11, [%r1005+2208];\n"
    "  ld.shared.u16   %rs12, [%r1005+2480];\n"
    "  mov.b32   %r627, {%rs11, %rs12};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1661,%f1660,%f1659,%f1658}, {%r582,%r583,%r590,%r591}, {%r626,%r627}, {%f1661,%f1660,%f1659,%f1658};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1661,%f1660,%f1659,%f1658}, {%r586,%r589,%r594,%r597}, {%r626,%r627}, {%f1661,%f1660,%f1659,%f1658};\n"
    "  ld.shared.u16   %rs13, [%r1005+48];\n"
    "  ld.shared.u16   %rs14, [%r1005+320];\n"
    "  mov.b32   %r638, {%rs13, %rs14};\n"
    "  ld.shared.u16   %rs15, [%r1005+2224];\n"
    "  ld.shared.u16   %rs16, [%r1005+2496];\n"
    "  mov.b32   %r639, {%rs15, %rs16};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1657,%f1656,%f1655,%f1654}, {%r582,%r583,%r590,%r591}, {%r638,%r639}, {%f1657,%f1656,%f1655,%f1654};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1657,%f1656,%f1655,%f1654}, {%r586,%r589,%r594,%r597}, {%r638,%r639}, {%f1657,%f1656,%f1655,%f1654};\n"
    "  ld.shared.u16   %rs17, [%r1005+64];\n"
    "  ld.shared.u16   %rs18, [%r1005+336];\n"
    "  mov.b32   %r650, {%rs17, %rs18};\n"
    "  ld.shared.u16   %rs19, [%r1005+2240];\n"
    "  ld.shared.u16   %rs20, [%r1005+2512];\n"
    "  mov.b32   %r651, {%rs19, %rs20};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1653,%f1652,%f1651,%f1650}, {%r582,%r583,%r590,%r591}, {%r650,%r651}, {%f1653,%f1652,%f1651,%f1650};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1653,%f1652,%f1651,%f1650}, {%r586,%r589,%r594,%r597}, {%r650,%r651}, {%f1653,%f1652,%f1651,%f1650};\n"
    "  ld.shared.u16   %rs21, [%r1005+80];\n"
    "  ld.shared.u16   %rs22, [%r1005+352];\n"
    "  mov.b32   %r662, {%rs21, %rs22};\n"
    "  ld.shared.u16   %rs23, [%r1005+2256];\n"
    "  ld.shared.u16   %rs24, [%r1005+2528];\n"
    "  mov.b32   %r663, {%rs23, %rs24};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1649,%f1648,%f1647,%f1646}, {%r582,%r583,%r590,%r591}, {%r662,%r663}, {%f1649,%f1648,%f1647,%f1646};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1649,%f1648,%f1647,%f1646}, {%r586,%r589,%r594,%r597}, {%r662,%r663}, {%f1649,%f1648,%f1647,%f1646};\n"
    "  ld.shared.u16   %rs25, [%r1005+96];\n"
    "  ld.shared.u16   %rs26, [%r1005+368];\n"
    "  mov.b32   %r674, {%rs25, %rs26};\n"
    "  ld.shared.u16   %rs27, [%r1005+2272];\n"
    "  ld.shared.u16   %rs28, [%r1005+2544];\n"
    "  mov.b32   %r675, {%rs27, %rs28};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1645,%f1644,%f1643,%f1642}, {%r582,%r583,%r590,%r591}, {%r674,%r675}, {%f1645,%f1644,%f1643,%f1642};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1645,%f1644,%f1643,%f1642}, {%r586,%r589,%r594,%r597}, {%r674,%r675}, {%f1645,%f1644,%f1643,%f1642};\n"
    "  ld.shared.u16   %rs29, [%r1005+112];\n"
    "  ld.shared.u16   %rs30, [%r1005+384];\n"
    "  mov.b32   %r686, {%rs29, %rs30};\n"
    "  ld.shared.u16   %rs31, [%r1005+2288];\n"
    "  ld.shared.u16   %rs32, [%r1005+2560];\n"
    "  mov.b32   %r687, {%rs31, %rs32};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1641,%f1640,%f1639,%f1638}, {%r582,%r583,%r590,%r591}, {%r686,%r687}, {%f1641,%f1640,%f1639,%f1638};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1641,%f1640,%f1639,%f1638}, {%r586,%r589,%r594,%r597}, {%r686,%r687}, {%f1641,%f1640,%f1639,%f1638};\n"
    "  ld.shared.u16   %rs33, [%r1005+128];\n"
    "  ld.shared.u16   %rs34, [%r1005+400];\n"
    "  mov.b32   %r698, {%rs33, %rs34};\n"
    "  ld.shared.u16   %rs35, [%r1005+2304];\n"
    "  ld.shared.u16   %rs36, [%r1005+2576];\n"
    "  mov.b32   %r699, {%rs35, %rs36};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1637,%f1636,%f1635,%f1634}, {%r582,%r583,%r590,%r591}, {%r698,%r699}, {%f1637,%f1636,%f1635,%f1634};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1637,%f1636,%f1635,%f1634}, {%r586,%r589,%r594,%r597}, {%r698,%r699}, {%f1637,%f1636,%f1635,%f1634};\n"
    "  ld.shared.u16   %rs37, [%r1005+144];\n"
    "  ld.shared.u16   %rs38, [%r1005+416];\n"
    "  mov.b32   %r710, {%rs37, %rs38};\n"
    "  ld.shared.u16   %rs39, [%r1005+2320];\n"
    "  ld.shared.u16   %rs40, [%r1005+2592];\n"
    "  mov.b32   %r711, {%rs39, %rs40};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1633,%f1632,%f1631,%f1630}, {%r582,%r583,%r590,%r591}, {%r710,%r711}, {%f1633,%f1632,%f1631,%f1630};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1633,%f1632,%f1631,%f1630}, {%r586,%r589,%r594,%r597}, {%r710,%r711}, {%f1633,%f1632,%f1631,%f1630};\n"
    "  ld.shared.u16   %rs41, [%r1005+160];\n"
    "  ld.shared.u16   %rs42, [%r1005+432];\n"
    "  mov.b32   %r722, {%rs41, %rs42};\n"
    "  ld.shared.u16   %rs43, [%r1005+2336];\n"
    "  ld.shared.u16   %rs44, [%r1005+2608];\n"
    "  mov.b32   %r723, {%rs43, %rs44};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1629,%f1628,%f1627,%f1626}, {%r582,%r583,%r590,%r591}, {%r722,%r723}, {%f1629,%f1628,%f1627,%f1626};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1629,%f1628,%f1627,%f1626}, {%r586,%r589,%r594,%r597}, {%r722,%r723}, {%f1629,%f1628,%f1627,%f1626};\n"
    "  ld.shared.u16   %rs45, [%r1005+176];\n"
    "  ld.shared.u16   %rs46, [%r1005+448];\n"
    "  mov.b32   %r734, {%rs45, %rs46};\n"
    "  ld.shared.u16   %rs47, [%r1005+2352];\n"
    "  ld.shared.u16   %rs48, [%r1005+2624];\n"
    "  mov.b32   %r735, {%rs47, %rs48};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1625,%f1624,%f1623,%f1622}, {%r582,%r583,%r590,%r591}, {%r734,%r735}, {%f1625,%f1624,%f1623,%f1622};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1625,%f1624,%f1623,%f1622}, {%r586,%r589,%r594,%r597}, {%r734,%r735}, {%f1625,%f1624,%f1623,%f1622};\n"
    "  ld.shared.u16   %rs49, [%r1005+192];\n"
    "  ld.shared.u16   %rs50, [%r1005+464];\n"
    "  mov.b32   %r746, {%rs49, %rs50};\n"
    "  ld.shared.u16   %rs51, [%r1005+2368];\n"
    "  ld.shared.u16   %rs52, [%r1005+2640];\n"
    "  mov.b32   %r747, {%rs51, %rs52};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1621,%f1620,%f1619,%f1618}, {%r582,%r583,%r590,%r591}, {%r746,%r747}, {%f1621,%f1620,%f1619,%f1618};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1621,%f1620,%f1619,%f1618}, {%r586,%r589,%r594,%r597}, {%r746,%r747}, {%f1621,%f1620,%f1619,%f1618};\n"
    "  ld.shared.u16   %rs53, [%r1005+208];\n"
    "  ld.shared.u16   %rs54, [%r1005+480];\n"
    "  mov.b32   %r758, {%rs53, %rs54};\n"
    "  ld.shared.u16   %rs55, [%r1005+2384];\n"
    "  ld.shared.u16   %rs56, [%r1005+2656];\n"
    "  mov.b32   %r759, {%rs55, %rs56};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1617,%f1616,%f1615,%f1614}, {%r582,%r583,%r590,%r591}, {%r758,%r759}, {%f1617,%f1616,%f1615,%f1614};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1617,%f1616,%f1615,%f1614}, {%r586,%r589,%r594,%r597}, {%r758,%r759}, {%f1617,%f1616,%f1615,%f1614};\n"
    "  ld.shared.u16   %rs57, [%r1005+224];\n"
    "  ld.shared.u16   %rs58, [%r1005+496];\n"
    "  mov.b32   %r770, {%rs57, %rs58};\n"
    "  ld.shared.u16   %rs59, [%r1005+2400];\n"
    "  ld.shared.u16   %rs60, [%r1005+2672];\n"
    "  mov.b32   %r771, {%rs59, %rs60};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1613,%f1612,%f1611,%f1610}, {%r582,%r583,%r590,%r591}, {%r770,%r771}, {%f1613,%f1612,%f1611,%f1610};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1613,%f1612,%f1611,%f1610}, {%r586,%r589,%r594,%r597}, {%r770,%r771}, {%f1613,%f1612,%f1611,%f1610};\n"
    "  ld.shared.u16   %rs61, [%r1005+240];\n"
    "  ld.shared.u16   %rs62, [%r1005+512];\n"
    "  mov.b32   %r782, {%rs61, %rs62};\n"
    "  ld.shared.u16   %rs63, [%r1005+2416];\n"
    "  ld.shared.u16   %rs64, [%r1005+2688];\n"
    "  mov.b32   %r783, {%rs63, %rs64};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1609,%f1608,%f1607,%f1606}, {%r582,%r583,%r590,%r591}, {%r782,%r783}, {%f1609,%f1608,%f1607,%f1606};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1609,%f1608,%f1607,%f1606}, {%r586,%r589,%r594,%r597}, {%r782,%r783}, {%f1609,%f1608,%f1607,%f1606};\n"
    "  cvt.rn.bf16x2.f32 %r790, %f801, %f799;\n"
    "  cvt.rn.bf16x2.f32 %r791, %f858, %f856;\n"
    "  shl.b32   %r792, %r790, 16;\n"
    "  mov.b32 %f1148, %r792;\n"
    "  sub.f32   %f1151, %f799, %f1148;\n"
    "  and.b32    %r793, %r790, -65536;\n"
    "  mov.b32 %f1149, %r793;\n"
    "  sub.f32   %f1150, %f801, %f1149;\n"
    "  cvt.rn.bf16x2.f32 %r794, %f1150, %f1151;\n"
    "  shl.b32   %r795, %r791, 16;\n"
    "  mov.b32 %f1152, %r795;\n"
    "  sub.f32   %f1155, %f856, %f1152;\n"
    "  and.b32    %r796, %r791, -65536;\n"
    "  mov.b32 %f1153, %r796;\n"
    "  sub.f32   %f1154, %f858, %f1153;\n"
    "  cvt.rn.bf16x2.f32 %r797, %f1154, %f1155;\n"
    "  cvt.rn.bf16x2.f32 %r798, %f805, %f803;\n"
    "  cvt.rn.bf16x2.f32 %r799, %f862, %f860;\n"
    "  shl.b32   %r800, %r798, 16;\n"
    "  mov.b32 %f1160, %r800;\n"
    "  sub.f32   %f1163, %f803, %f1160;\n"
    "  and.b32    %r801, %r798, -65536;\n"
    "  mov.b32 %f1161, %r801;\n"
    "  sub.f32   %f1162, %f805, %f1161;\n"
    "  cvt.rn.bf16x2.f32 %r802, %f1162, %f1163;\n"
    "  shl.b32   %r803, %r799, 16;\n"
    "  mov.b32 %f1164, %r803;\n"
    "  sub.f32   %f1167, %f860, %f1164;\n"
    "  and.b32    %r804, %r799, -65536;\n"
    "  mov.b32 %f1165, %r804;\n"
    "  sub.f32   %f1166, %f862, %f1165;\n"
    "  cvt.rn.bf16x2.f32 %r805, %f1166, %f1167;\n"
    "  ld.shared.u16   %rs65, [%r1005+4352];\n"
    "  ld.shared.u16   %rs66, [%r1005+4624];\n"
    "  mov.b32   %r810, {%rs65, %rs66};\n"
    "  ld.shared.u16   %rs67, [%r1005+6528];\n"
    "  ld.shared.u16   %rs68, [%r1005+6800];\n"
    "  mov.b32   %r811, {%rs67, %rs68};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1669,%f1668,%f1667,%f1666}, {%r790,%r791,%r798,%r799}, {%r810,%r811}, {%f1669,%f1668,%f1667,%f1666};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1669,%f1668,%f1667,%f1666}, {%r794,%r797,%r802,%r805}, {%r810,%r811}, {%f1669,%f1668,%f1667,%f1666};\n"
    "  ld.shared.u16   %rs69, [%r1005+4368];\n"
    "  ld.shared.u16   %rs70, [%r1005+4640];\n"
    "  mov.b32   %r822, {%rs69, %rs70};\n"
    "  ld.shared.u16   %rs71, [%r1005+6544];\n"
    "  ld.shared.u16   %rs72, [%r1005+6816];\n"
    "  mov.b32   %r823, {%rs71, %rs72};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1665,%f1664,%f1663,%f1662}, {%r790,%r791,%r798,%r799}, {%r822,%r823}, {%f1665,%f1664,%f1663,%f1662};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1665,%f1664,%f1663,%f1662}, {%r794,%r797,%r802,%r805}, {%r822,%r823}, {%f1665,%f1664,%f1663,%f1662};\n"
    "  ld.shared.u16   %rs73, [%r1005+4384];\n"
    "  ld.shared.u16   %rs74, [%r1005+4656];\n"
    "  mov.b32   %r834, {%rs73, %rs74};\n"
    "  ld.shared.u16   %rs75, [%r1005+6560];\n"
    "  ld.shared.u16   %rs76, [%r1005+6832];\n"
    "  mov.b32   %r835, {%rs75, %rs76};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1661,%f1660,%f1659,%f1658}, {%r790,%r791,%r798,%r799}, {%r834,%r835}, {%f1661,%f1660,%f1659,%f1658};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1661,%f1660,%f1659,%f1658}, {%r794,%r797,%r802,%r805}, {%r834,%r835}, {%f1661,%f1660,%f1659,%f1658};\n"
    "  ld.shared.u16   %rs77, [%r1005+4400];\n"
    "  ld.shared.u16   %rs78, [%r1005+4672];\n"
    "  mov.b32   %r846, {%rs77, %rs78};\n"
    "  ld.shared.u16   %rs79, [%r1005+6576];\n"
    "  ld.shared.u16   %rs80, [%r1005+6848];\n"
    "  mov.b32   %r847, {%rs79, %rs80};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1657,%f1656,%f1655,%f1654}, {%r790,%r791,%r798,%r799}, {%r846,%r847}, {%f1657,%f1656,%f1655,%f1654};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1657,%f1656,%f1655,%f1654}, {%r794,%r797,%r802,%r805}, {%r846,%r847}, {%f1657,%f1656,%f1655,%f1654};\n"
    "  ld.shared.u16   %rs81, [%r1005+4416];\n"
    "  ld.shared.u16   %rs82, [%r1005+4688];\n"
    "  mov.b32   %r858, {%rs81, %rs82};\n"
    "  ld.shared.u16   %rs83, [%r1005+6592];\n"
    "  ld.shared.u16   %rs84, [%r1005+6864];\n"
    "  mov.b32   %r859, {%rs83, %rs84};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1653,%f1652,%f1651,%f1650}, {%r790,%r791,%r798,%r799}, {%r858,%r859}, {%f1653,%f1652,%f1651,%f1650};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1653,%f1652,%f1651,%f1650}, {%r794,%r797,%r802,%r805}, {%r858,%r859}, {%f1653,%f1652,%f1651,%f1650};\n"
    "  ld.shared.u16   %rs85, [%r1005+4432];\n"
    "  ld.shared.u16   %rs86, [%r1005+4704];\n"
    "  mov.b32   %r870, {%rs85, %rs86};\n"
    "  ld.shared.u16   %rs87, [%r1005+6608];\n"
    "  ld.shared.u16   %rs88, [%r1005+6880];\n"
    "  mov.b32   %r871, {%rs87, %rs88};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1649,%f1648,%f1647,%f1646}, {%r790,%r791,%r798,%r799}, {%r870,%r871}, {%f1649,%f1648,%f1647,%f1646};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1649,%f1648,%f1647,%f1646}, {%r794,%r797,%r802,%r805}, {%r870,%r871}, {%f1649,%f1648,%f1647,%f1646};\n"
    "  ld.shared.u16   %rs89, [%r1005+4448];\n"
    "  ld.shared.u16   %rs90, [%r1005+4720];\n"
    "  mov.b32   %r882, {%rs89, %rs90};\n"
    "  ld.shared.u16   %rs91, [%r1005+6624];\n"
    "  ld.shared.u16   %rs92, [%r1005+6896];\n"
    "  mov.b32   %r883, {%rs91, %rs92};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1645,%f1644,%f1643,%f1642}, {%r790,%r791,%r798,%r799}, {%r882,%r883}, {%f1645,%f1644,%f1643,%f1642};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1645,%f1644,%f1643,%f1642}, {%r794,%r797,%r802,%r805}, {%r882,%r883}, {%f1645,%f1644,%f1643,%f1642};\n"
    "  ld.shared.u16   %rs93, [%r1005+4464];\n"
    "  ld.shared.u16   %rs94, [%r1005+4736];\n"
    "  mov.b32   %r894, {%rs93, %rs94};\n"
    "  ld.shared.u16   %rs95, [%r1005+6640];\n"
    "  ld.shared.u16   %rs96, [%r1005+6912];\n"
    "  mov.b32   %r895, {%rs95, %rs96};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1641,%f1640,%f1639,%f1638}, {%r790,%r791,%r798,%r799}, {%r894,%r895}, {%f1641,%f1640,%f1639,%f1638};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1641,%f1640,%f1639,%f1638}, {%r794,%r797,%r802,%r805}, {%r894,%r895}, {%f1641,%f1640,%f1639,%f1638};\n"
    "  ld.shared.u16   %rs97, [%r1005+4480];\n"
    "  ld.shared.u16   %rs98, [%r1005+4752];\n"
    "  mov.b32   %r906, {%rs97, %rs98};\n"
    "  ld.shared.u16   %rs99, [%r1005+6656];\n"
    "  ld.shared.u16   %rs100, [%r1005+6928];\n"
    "  mov.b32   %r907, {%rs99, %rs100};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1637,%f1636,%f1635,%f1634}, {%r790,%r791,%r798,%r799}, {%r906,%r907}, {%f1637,%f1636,%f1635,%f1634};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1637,%f1636,%f1635,%f1634}, {%r794,%r797,%r802,%r805}, {%r906,%r907}, {%f1637,%f1636,%f1635,%f1634};\n"
    "  ld.shared.u16   %rs101, [%r1005+4496];\n"
    "  ld.shared.u16   %rs102, [%r1005+4768];\n"
    "  mov.b32   %r918, {%rs101, %rs102};\n"
    "  ld.shared.u16   %rs103, [%r1005+6672];\n"
    "  ld.shared.u16   %rs104, [%r1005+6944];\n"
    "  mov.b32   %r919, {%rs103, %rs104};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1633,%f1632,%f1631,%f1630}, {%r790,%r791,%r798,%r799}, {%r918,%r919}, {%f1633,%f1632,%f1631,%f1630};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1633,%f1632,%f1631,%f1630}, {%r794,%r797,%r802,%r805}, {%r918,%r919}, {%f1633,%f1632,%f1631,%f1630};\n"
    "  ld.shared.u16   %rs105, [%r1005+4512];\n"
    "  ld.shared.u16   %rs106, [%r1005+4784];\n"
    "  mov.b32   %r930, {%rs105, %rs106};\n"
    "  ld.shared.u16   %rs107, [%r1005+6688];\n"
    "  ld.shared.u16   %rs108, [%r1005+6960];\n"
    "  mov.b32   %r931, {%rs107, %rs108};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1629,%f1628,%f1627,%f1626}, {%r790,%r791,%r798,%r799}, {%r930,%r931}, {%f1629,%f1628,%f1627,%f1626};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1629,%f1628,%f1627,%f1626}, {%r794,%r797,%r802,%r805}, {%r930,%r931}, {%f1629,%f1628,%f1627,%f1626};\n"
    "  ld.shared.u16   %rs109, [%r1005+4528];\n"
    "  ld.shared.u16   %rs110, [%r1005+4800];\n"
    "  mov.b32   %r942, {%rs109, %rs110};\n"
    "  ld.shared.u16   %rs111, [%r1005+6704];\n"
    "  ld.shared.u16   %rs112, [%r1005+6976];\n"
    "  mov.b32   %r943, {%rs111, %rs112};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1625,%f1624,%f1623,%f1622}, {%r790,%r791,%r798,%r799}, {%r942,%r943}, {%f1625,%f1624,%f1623,%f1622};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1625,%f1624,%f1623,%f1622}, {%r794,%r797,%r802,%r805}, {%r942,%r943}, {%f1625,%f1624,%f1623,%f1622};\n"
    "  ld.shared.u16   %rs113, [%r1005+4544];\n"
    "  ld.shared.u16   %rs114, [%r1005+4816];\n"
    "  mov.b32   %r954, {%rs113, %rs114};\n"
    "  ld.shared.u16   %rs115, [%r1005+6720];\n"
    "  ld.shared.u16   %rs116, [%r1005+6992];\n"
    "  mov.b32   %r955, {%rs115, %rs116};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1621,%f1620,%f1619,%f1618}, {%r790,%r791,%r798,%r799}, {%r954,%r955}, {%f1621,%f1620,%f1619,%f1618};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1621,%f1620,%f1619,%f1618}, {%r794,%r797,%r802,%r805}, {%r954,%r955}, {%f1621,%f1620,%f1619,%f1618};\n"
    "  ld.shared.u16   %rs117, [%r1005+4560];\n"
    "  ld.shared.u16   %rs118, [%r1005+4832];\n"
    "  mov.b32   %r966, {%rs117, %rs118};\n"
    "  ld.shared.u16   %rs119, [%r1005+6736];\n"
    "  ld.shared.u16   %rs120, [%r1005+7008];\n"
    "  mov.b32   %r967, {%rs119, %rs120};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1617,%f1616,%f1615,%f1614}, {%r790,%r791,%r798,%r799}, {%r966,%r967}, {%f1617,%f1616,%f1615,%f1614};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1617,%f1616,%f1615,%f1614}, {%r794,%r797,%r802,%r805}, {%r966,%r967}, {%f1617,%f1616,%f1615,%f1614};\n"
    "  ld.shared.u16   %rs121, [%r1005+4576];\n"
    "  ld.shared.u16   %rs122, [%r1005+4848];\n"
    "  mov.b32   %r978, {%rs121, %rs122};\n"
    "  ld.shared.u16   %rs123, [%r1005+6752];\n"
    "  ld.shared.u16   %rs124, [%r1005+7024];\n"
    "  mov.b32   %r979, {%rs123, %rs124};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1613,%f1612,%f1611,%f1610}, {%r790,%r791,%r798,%r799}, {%r978,%r979}, {%f1613,%f1612,%f1611,%f1610};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1613,%f1612,%f1611,%f1610}, {%r794,%r797,%r802,%r805}, {%r978,%r979}, {%f1613,%f1612,%f1611,%f1610};\n"
    "  ld.shared.u16   %rs125, [%r1005+4592];\n"
    "  ld.shared.u16   %rs126, [%r1005+4864];\n"
    "  mov.b32   %r990, {%rs125, %rs126};\n"
    "  ld.shared.u16   %rs127, [%r1005+6768];\n"
    "  ld.shared.u16   %rs128, [%r1005+7040];\n"
    "  mov.b32   %r991, {%rs127, %rs128};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1609,%f1608,%f1607,%f1606}, {%r790,%r791,%r798,%r799}, {%r990,%r991}, {%f1609,%f1608,%f1607,%f1606};\n"
    "  mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32 {%f1609,%f1608,%f1607,%f1606}, {%r794,%r797,%r802,%r805}, {%r990,%r991}, {%f1609,%f1608,%f1607,%f1606};\n"
    "  mov.f32   %f1670, %f842;\n"
    "  mov.f32   %f1671, %f785;\n"
    "$L__BB2_113:\n"
    "  add.s32   %r1157, %r1157, 32;\n"
    "  setp.lt.s32   %p144, %r1157, %r1123;\n"
    "  @%p144 bra   $L__BB2_57;\n"
    "$L__BB2_114:\n"
    "  shr.u32   %r1076, %r193, 5;\n"
    "  mad.lo.s32   %r1075, %r1124, %r262, %r1076;\n"
    "  setp.ge.u32   %p145, %r1075, %r5;\n"
    "  @%p145 bra   $L__BB2_123;\n"
    "  mov.b32 %r1006, %f1673;\n"
    "  mov.u32   %r1009, 1;\n"
    "  shfl.sync.bfly.b32 %r1007, %r1006, %r1009, 31, -1;\n"
    "  mov.b32 %f1443, %r1007;\n"
    "  add.f32   %f1444, %f1673, %f1443;\n"
    "  mov.b32 %r1011, %f1444;\n"
    "  mov.u32   %r1014, 2;\n"
    "  shfl.sync.bfly.b32 %r1012, %r1011, %r1014, 31, -1;\n"
    "  mov.b32 %f1445, %r1012;\n"
    "  add.f32   %f337, %f1444, %f1445;\n"
    "  setp.leu.f32   %p146, %f337, 0f00000000;\n"
    "  mov.f32   %f1740, 0f00000000;\n"
    "  @%p146 bra   $L__BB2_117;\n"
    "  mov.f32   %f1448, 0f3F800000;\n"
    "  div.rn.f32 %f1740, %f1448, %f337;\n"
    "$L__BB2_117:\n"
    "  setp.gt.s32   %p147, %r1113, -1;\n"
    "  setp.ne.s32   %p148, %r1120, 0;\n"
    "  or.pred    %p149, %p148, %p147;\n"
    "  setp.ne.s32   %p150, %r1113, %r1122;\n"
    "  and.pred    %p151, %p150, %p149;\n"
    "  or.pred    %p153, %p31, %p151;\n"
    "  @%p153 bra   $L__BB2_119;\n"
    "  mul.wide.u32   %rd60, %r52, %r187;\n"
    "  add.s64   %rd61, %rd60, %rd7;\n"
    "  shl.b64   %rd62, %rd61, 7;\n"
    "  cvt.u64.u32   %rd63, %r267;\n"
    "  or.b64    %rd64, %rd62, %rd63;\n"
    "  mul.f32   %f1450, %f1740, %f1668;\n"
    "  mul.f32   %f1451, %f1740, %f1669;\n"
    "  cvt.rn.bf16x2.f32 %r1016, %f1450, %f1451;\n"
    "  cvta.to.global.u64   %rd65, %rd12;\n"
    "  shl.b64   %rd66, %rd64, 1;\n"
    "  add.s64   %rd67, %rd65, %rd66;\n"
    "  st.global.u32   [%rd67], %r1016;\n"
    "  mul.f32   %f1452, %f1740, %f1664;\n"
    "  mul.f32   %f1453, %f1740, %f1665;\n"
    "  cvt.rn.bf16x2.f32 %r1017, %f1452, %f1453;\n"
    "  st.global.u32   [%rd67+16], %r1017;\n"
    "  mul.f32   %f1454, %f1740, %f1660;\n"
    "  mul.f32   %f1455, %f1740, %f1661;\n"
    "  cvt.rn.bf16x2.f32 %r1018, %f1454, %f1455;\n"
    "  st.global.u32   [%rd67+32], %r1018;\n"
    "  mul.f32   %f1456, %f1740, %f1656;\n"
    "  mul.f32   %f1457, %f1740, %f1657;\n"
    "  cvt.rn.bf16x2.f32 %r1019, %f1456, %f1457;\n"
    "  st.global.u32   [%rd67+48], %r1019;\n"
    "  mul.f32   %f1458, %f1740, %f1652;\n"
    "  mul.f32   %f1459, %f1740, %f1653;\n"
    "  cvt.rn.bf16x2.f32 %r1020, %f1458, %f1459;\n"
    "  st.global.u32   [%rd67+64], %r1020;\n"
    "  mul.f32   %f1460, %f1740, %f1648;\n"
    "  mul.f32   %f1461, %f1740, %f1649;\n"
    "  cvt.rn.bf16x2.f32 %r1021, %f1460, %f1461;\n"
    "  st.global.u32   [%rd67+80], %r1021;\n"
    "  mul.f32   %f1462, %f1740, %f1644;\n"
    "  mul.f32   %f1463, %f1740, %f1645;\n"
    "  cvt.rn.bf16x2.f32 %r1022, %f1462, %f1463;\n"
    "  st.global.u32   [%rd67+96], %r1022;\n"
    "  mul.f32   %f1464, %f1740, %f1640;\n"
    "  mul.f32   %f1465, %f1740, %f1641;\n"
    "  cvt.rn.bf16x2.f32 %r1023, %f1464, %f1465;\n"
    "  st.global.u32   [%rd67+112], %r1023;\n"
    "  mul.f32   %f1466, %f1740, %f1636;\n"
    "  mul.f32   %f1467, %f1740, %f1637;\n"
    "  cvt.rn.bf16x2.f32 %r1024, %f1466, %f1467;\n"
    "  st.global.u32   [%rd67+128], %r1024;\n"
    "  mul.f32   %f1468, %f1740, %f1632;\n"
    "  mul.f32   %f1469, %f1740, %f1633;\n"
    "  cvt.rn.bf16x2.f32 %r1025, %f1468, %f1469;\n"
    "  st.global.u32   [%rd67+144], %r1025;\n"
    "  mul.f32   %f1470, %f1740, %f1628;\n"
    "  mul.f32   %f1471, %f1740, %f1629;\n"
    "  cvt.rn.bf16x2.f32 %r1026, %f1470, %f1471;\n"
    "  st.global.u32   [%rd67+160], %r1026;\n"
    "  mul.f32   %f1472, %f1740, %f1624;\n"
    "  mul.f32   %f1473, %f1740, %f1625;\n"
    "  cvt.rn.bf16x2.f32 %r1027, %f1472, %f1473;\n"
    "  st.global.u32   [%rd67+176], %r1027;\n"
    "  mul.f32   %f1474, %f1740, %f1620;\n"
    "  mul.f32   %f1475, %f1740, %f1621;\n"
    "  cvt.rn.bf16x2.f32 %r1028, %f1474, %f1475;\n"
    "  st.global.u32   [%rd67+192], %r1028;\n"
    "  mul.f32   %f1476, %f1740, %f1616;\n"
    "  mul.f32   %f1477, %f1740, %f1617;\n"
    "  cvt.rn.bf16x2.f32 %r1029, %f1476, %f1477;\n"
    "  st.global.u32   [%rd67+208], %r1029;\n"
    "  mul.f32   %f1478, %f1740, %f1612;\n"
    "  mul.f32   %f1479, %f1740, %f1613;\n"
    "  cvt.rn.bf16x2.f32 %r1030, %f1478, %f1479;\n"
    "  st.global.u32   [%rd67+224], %r1030;\n"
    "  mul.f32   %f1480, %f1740, %f1608;\n"
    "  mul.f32   %f1481, %f1740, %f1609;\n"
    "  cvt.rn.bf16x2.f32 %r1031, %f1480, %f1481;\n"
    "  st.global.u32   [%rd67+240], %r1031;\n"
    "$L__BB2_119:\n"
    "  mov.b32 %r1034, %f1672;\n"
    "  mov.u32   %r1037, 1;\n"
    "  shfl.sync.bfly.b32 %r1035, %r1034, %r1037, 31, -1;\n"
    "  mov.b32 %f1483, %r1035;\n"
    "  add.f32   %f1484, %f1672, %f1483;\n"
    "  mov.b32 %r1039, %f1484;\n"
    "  mov.u32   %r1042, 2;\n"
    "  shfl.sync.bfly.b32 %r1040, %r1039, %r1042, 31, -1;\n"
    "  mov.b32 %f1485, %r1040;\n"
    "  add.f32   %f340, %f1484, %f1485;\n"
    "  setp.leu.f32   %p154, %f340, 0f00000000;\n"
    "  mov.f32   %f1741, 0f00000000;\n"
    "  @%p154 bra   $L__BB2_121;\n"
    "  mov.f32   %f1488, 0f3F800000;\n"
    "  div.rn.f32 %f1741, %f1488, %f340;\n"
    "$L__BB2_121:\n"
    "  setp.ge.u32   %p166, %r63, %r186;\n"
    "  setp.gt.s32   %p156, %r1117, -1;\n"
    "  or.pred    %p158, %p148, %p156;\n"
    "  setp.ne.s32   %p159, %r1117, %r1122;\n"
    "  and.pred    %p160, %p159, %p158;\n"
    "  or.pred    %p161, %p166, %p160;\n"
    "  @%p161 bra   $L__BB2_123;\n"
    "  mul.wide.u32   %rd68, %r63, %r187;\n"
    "  add.s64   %rd69, %rd68, %rd7;\n"
    "  shl.b64   %rd70, %rd69, 7;\n"
    "  cvt.u64.u32   %rd71, %r267;\n"
    "  or.b64    %rd72, %rd70, %rd71;\n"
    "  mul.f32   %f1490, %f1741, %f1666;\n"
    "  mul.f32   %f1491, %f1741, %f1667;\n"
    "  cvt.rn.bf16x2.f32 %r1045, %f1490, %f1491;\n"
    "  cvta.to.global.u64   %rd73, %rd12;\n"
    "  shl.b64   %rd74, %rd72, 1;\n"
    "  add.s64   %rd75, %rd73, %rd74;\n"
    "  st.global.u32   [%rd75], %r1045;\n"
    "  mul.f32   %f1492, %f1741, %f1662;\n"
    "  mul.f32   %f1493, %f1741, %f1663;\n"
    "  cvt.rn.bf16x2.f32 %r1046, %f1492, %f1493;\n"
    "  st.global.u32   [%rd75+16], %r1046;\n"
    "  mul.f32   %f1494, %f1741, %f1658;\n"
    "  mul.f32   %f1495, %f1741, %f1659;\n"
    "  cvt.rn.bf16x2.f32 %r1047, %f1494, %f1495;\n"
    "  st.global.u32   [%rd75+32], %r1047;\n"
    "  mul.f32   %f1496, %f1741, %f1654;\n"
    "  mul.f32   %f1497, %f1741, %f1655;\n"
    "  cvt.rn.bf16x2.f32 %r1048, %f1496, %f1497;\n"
    "  st.global.u32   [%rd75+48], %r1048;\n"
    "  mul.f32   %f1498, %f1741, %f1650;\n"
    "  mul.f32   %f1499, %f1741, %f1651;\n"
    "  cvt.rn.bf16x2.f32 %r1049, %f1498, %f1499;\n"
    "  st.global.u32   [%rd75+64], %r1049;\n"
    "  mul.f32   %f1500, %f1741, %f1646;\n"
    "  mul.f32   %f1501, %f1741, %f1647;\n"
    "  cvt.rn.bf16x2.f32 %r1050, %f1500, %f1501;\n"
    "  st.global.u32   [%rd75+80], %r1050;\n"
    "  mul.f32   %f1502, %f1741, %f1642;\n"
    "  mul.f32   %f1503, %f1741, %f1643;\n"
    "  cvt.rn.bf16x2.f32 %r1051, %f1502, %f1503;\n"
    "  st.global.u32   [%rd75+96], %r1051;\n"
    "  mul.f32   %f1504, %f1741, %f1638;\n"
    "  mul.f32   %f1505, %f1741, %f1639;\n"
    "  cvt.rn.bf16x2.f32 %r1052, %f1504, %f1505;\n"
    "  st.global.u32   [%rd75+112], %r1052;\n"
    "  mul.f32   %f1506, %f1741, %f1634;\n"
    "  mul.f32   %f1507, %f1741, %f1635;\n"
    "  cvt.rn.bf16x2.f32 %r1053, %f1506, %f1507;\n"
    "  st.global.u32   [%rd75+128], %r1053;\n"
    "  mul.f32   %f1508, %f1741, %f1630;\n"
    "  mul.f32   %f1509, %f1741, %f1631;\n"
    "  cvt.rn.bf16x2.f32 %r1054, %f1508, %f1509;\n"
    "  st.global.u32   [%rd75+144], %r1054;\n"
    "  mul.f32   %f1510, %f1741, %f1626;\n"
    "  mul.f32   %f1511, %f1741, %f1627;\n"
    "  cvt.rn.bf16x2.f32 %r1055, %f1510, %f1511;\n"
    "  st.global.u32   [%rd75+160], %r1055;\n"
    "  mul.f32   %f1512, %f1741, %f1622;\n"
    "  mul.f32   %f1513, %f1741, %f1623;\n"
    "  cvt.rn.bf16x2.f32 %r1056, %f1512, %f1513;\n"
    "  st.global.u32   [%rd75+176], %r1056;\n"
    "  mul.f32   %f1514, %f1741, %f1618;\n"
    "  mul.f32   %f1515, %f1741, %f1619;\n"
    "  cvt.rn.bf16x2.f32 %r1057, %f1514, %f1515;\n"
    "  st.global.u32   [%rd75+192], %r1057;\n"
    "  mul.f32   %f1516, %f1741, %f1614;\n"
    "  mul.f32   %f1517, %f1741, %f1615;\n"
    "  cvt.rn.bf16x2.f32 %r1058, %f1516, %f1517;\n"
    "  st.global.u32   [%rd75+208], %r1058;\n"
    "  mul.f32   %f1518, %f1741, %f1610;\n"
    "  mul.f32   %f1519, %f1741, %f1611;\n"
    "  cvt.rn.bf16x2.f32 %r1059, %f1518, %f1519;\n"
    "  st.global.u32   [%rd75+224], %r1059;\n"
    "  mul.f32   %f1520, %f1741, %f1606;\n"
    "  mul.f32   %f1521, %f1741, %f1607;\n"
    "  cvt.rn.bf16x2.f32 %r1060, %f1520, %f1521;\n"
    "  st.global.u32   [%rd75+240], %r1060;\n"
    "$L__BB2_123:\n"
    "  add.s32   %r1124, %r1124, 1;\n"
    "  setp.lt.u32   %p162, %r1124, %r80;\n"
    "  @%p162 bra   $L__BB2_51;\n"
    "$L__BB2_124:\n"
    "  setp.eq.s32   %p165, %r51, 0;\n"
    "  add.s32   %r1120, %r1120, 1;\n"
    "  selp.b32   %r1064, 1, %r51, %p165;\n"
    "  setp.lt.u32   %p164, %r1120, %r1064;\n"
    "  @%p164 bra   $L__BB2_47;\n"
    "  ret;\n"
    "}\n"
    ".visible .entry l4_route(\n"
    "  .param .u64 l4_route_param_0,\n"
    "  .param .u64 l4_route_param_1,\n"
    "  .param .u64 l4_route_param_2,\n"
    "  .param .u64 l4_route_param_3,\n"
    "  .param .u64 l4_route_param_4,\n"
    "  .param .u32 l4_route_param_5,\n"
    "  .param .u32 l4_route_param_6\n"
    ")\n"
    ".maxntid 256, 1, 1\n"
    "{\n"
    "  .reg .pred   %p<122>;\n"
    "  .reg .b16   %rs<3>;\n"
    "  .reg .f32   %f<130>;\n"
    "  .reg .b32   %r<145>;\n"
    "  .reg .b64   %rd<38>;\n"
    "  .shared .align 4 .b8 _ZZ8l4_routeE2bv[32];\n"
    "  .shared .align 4 .b8 _ZZ8l4_routeE2bi[32];\n"
    "  ld.param.u64   %rd5, [l4_route_param_0];\n"
    "  ld.param.u64   %rd6, [l4_route_param_1];\n"
    "  ld.param.u64   %rd7, [l4_route_param_2];\n"
    "  ld.param.u64   %rd8, [l4_route_param_3];\n"
    "  ld.param.u64   %rd9, [l4_route_param_4];\n"
    "  ld.param.u32   %r43, [l4_route_param_5];\n"
    "  ld.param.u32   %r44, [l4_route_param_6];\n"
    "  mov.u32 %r45, %ctaid.x;\n"
    "  mov.u32 %r143, %tid.x;\n"
    "  mov.u32   %r47, -8388608;\n"
    "  mov.b32 %f121, %r47;\n"
    "  setp.ge.u32   %p11, %r143, %r43;\n"
    "  mov.u32   %r133, -1;\n"
    "  @%p11 bra   $L__BB3_3;\n"
    "  cvta.to.global.u64   %rd1, %rd5;\n"
    "  mul.wide.u32   %rd2, %r45, %r43;\n"
    "  mov.u32   %r133, -1;\n"
    "  mov.u32   %r131, %r143;\n"
    "$L__BB3_2:\n"
    "  cvt.u64.u32   %rd10, %r131;\n"
    "  add.s64   %rd11, %rd2, %rd10;\n"
    "  shl.b64   %rd12, %rd11, 2;\n"
    "  add.s64   %rd13, %rd1, %rd12;\n"
    "  ld.global.nc.f32   %f32, [%rd13];\n"
    "  cvt.rn.bf16.f32 %rs1, %f32;\n"
    "  cvt.u32.u16   %r51, %rs1;\n"
    "  shl.b32   %r50, %r51, 16;\n"
    "  mov.b32 %f33, %r50;\n"
    "  setp.gt.f32   %p12, %f33, %f121;\n"
    "  setp.num.f32   %p13, %f33, %f33;\n"
    "  setp.eq.s32   %p14, %r133, -1;\n"
    "  and.pred    %p15, %p14, %p13;\n"
    "  or.pred    %p16, %p12, %p15;\n"
    "  selp.f32   %f121, %f33, %f121, %p16;\n"
    "  selp.b32   %r133, %r131, %r133, %p16;\n"
    "  add.s32   %r131, %r131, 256;\n"
    "  setp.lt.u32   %p17, %r131, %r43;\n"
    "  @%p17 bra   $L__BB3_2;\n"
    "$L__BB3_3:\n"
    "  mov.b32 %r52, %f121;\n"
    "  mov.u32   %r59, 16;\n"
    "  shfl.sync.bfly.b32 %r53, %r52, %r59, 31, -1;\n"
    "  mov.b32 %f35, %r53;\n"
    "  shfl.sync.bfly.b32 %r57, %r133, %r59, 31, -1;\n"
    "  setp.eq.s32   %p19, %r57, -1;\n"
    "  mov.pred   %p118, 0;\n"
    "  mov.pred   %p117, %p118;\n"
    "  @%p19 bra   $L__BB3_6;\n"
    "  setp.eq.s32   %p21, %r133, -1;\n"
    "  setp.gt.f32   %p22, %f35, %f121;\n"
    "  or.pred    %p23, %p21, %p22;\n"
    "  mov.pred   %p117, -1;\n"
    "  @%p23 bra   $L__BB3_6;\n"
    "  setp.eq.f32   %p24, %f35, %f121;\n"
    "  setp.lt.u32   %p25, %r57, %r133;\n"
    "  and.pred    %p117, %p24, %p25;\n"
    "$L__BB3_6:\n"
    "  selp.f32   %f36, %f35, %f121, %p117;\n"
    "  mov.b32 %r60, %f36;\n"
    "  mov.u32   %r67, 8;\n"
    "  shfl.sync.bfly.b32 %r61, %r60, %r67, 31, -1;\n"
    "  mov.b32 %f37, %r61;\n"
    "  selp.b32   %r66, %r57, %r133, %p117;\n"
    "  shfl.sync.bfly.b32 %r65, %r66, %r67, 31, -1;\n"
    "  setp.eq.s32   %p27, %r65, -1;\n"
    "  @%p27 bra   $L__BB3_9;\n"
    "  setp.eq.s32   %p29, %r66, -1;\n"
    "  setp.gt.f32   %p30, %f37, %f36;\n"
    "  or.pred    %p31, %p29, %p30;\n"
    "  mov.pred   %p118, -1;\n"
    "  @%p31 bra   $L__BB3_9;\n"
    "  setp.eq.f32   %p32, %f37, %f36;\n"
    "  setp.lt.u32   %p33, %r65, %r66;\n"
    "  and.pred    %p118, %p32, %p33;\n"
    "$L__BB3_9:\n"
    "  selp.f32   %f38, %f37, %f36, %p118;\n"
    "  mov.b32 %r68, %f38;\n"
    "  mov.u32   %r75, 4;\n"
    "  shfl.sync.bfly.b32 %r69, %r68, %r75, 31, -1;\n"
    "  mov.b32 %f39, %r69;\n"
    "  selp.b32   %r74, %r65, %r66, %p118;\n"
    "  shfl.sync.bfly.b32 %r73, %r74, %r75, 31, -1;\n"
    "  setp.eq.s32   %p35, %r73, -1;\n"
    "  mov.pred   %p120, 0;\n"
    "  mov.pred   %p119, %p120;\n"
    "  @%p35 bra   $L__BB3_12;\n"
    "  setp.eq.s32   %p37, %r74, -1;\n"
    "  setp.gt.f32   %p38, %f39, %f38;\n"
    "  or.pred    %p39, %p37, %p38;\n"
    "  mov.pred   %p119, -1;\n"
    "  @%p39 bra   $L__BB3_12;\n"
    "  setp.eq.f32   %p40, %f39, %f38;\n"
    "  setp.lt.u32   %p41, %r73, %r74;\n"
    "  and.pred    %p119, %p40, %p41;\n"
    "$L__BB3_12:\n"
    "  selp.f32   %f40, %f39, %f38, %p119;\n"
    "  mov.b32 %r76, %f40;\n"
    "  mov.u32   %r83, 2;\n"
    "  shfl.sync.bfly.b32 %r77, %r76, %r83, 31, -1;\n"
    "  mov.b32 %f41, %r77;\n"
    "  selp.b32   %r82, %r73, %r74, %p119;\n"
    "  shfl.sync.bfly.b32 %r81, %r82, %r83, 31, -1;\n"
    "  setp.eq.s32   %p43, %r81, -1;\n"
    "  @%p43 bra   $L__BB3_15;\n"
    "  setp.eq.s32   %p45, %r82, -1;\n"
    "  setp.gt.f32   %p46, %f41, %f40;\n"
    "  or.pred    %p47, %p45, %p46;\n"
    "  mov.pred   %p120, -1;\n"
    "  @%p47 bra   $L__BB3_15;\n"
    "  setp.eq.f32   %p48, %f41, %f40;\n"
    "  setp.lt.u32   %p49, %r81, %r82;\n"
    "  and.pred    %p120, %p48, %p49;\n"
    "$L__BB3_15:\n"
    "  selp.f32   %f42, %f41, %f40, %p120;\n"
    "  mov.b32 %r84, %f42;\n"
    "  mov.u32   %r91, 1;\n"
    "  shfl.sync.bfly.b32 %r85, %r84, %r91, 31, -1;\n"
    "  mov.b32 %f43, %r85;\n"
    "  selp.b32   %r90, %r81, %r82, %p120;\n"
    "  shfl.sync.bfly.b32 %r89, %r90, %r91, 31, -1;\n"
    "  setp.eq.s32   %p51, %r89, -1;\n"
    "  mov.pred   %p121, 0;\n"
    "  @%p51 bra   $L__BB3_18;\n"
    "  setp.eq.s32   %p53, %r90, -1;\n"
    "  setp.gt.f32   %p54, %f43, %f42;\n"
    "  or.pred    %p55, %p53, %p54;\n"
    "  mov.pred   %p121, -1;\n"
    "  @%p55 bra   $L__BB3_18;\n"
    "  setp.eq.f32   %p56, %f43, %f42;\n"
    "  setp.lt.u32   %p57, %r89, %r90;\n"
    "  and.pred    %p121, %p56, %p57;\n"
    "$L__BB3_18:\n"
    "  selp.f32   %f123, %f43, %f42, %p121;\n"
    "  selp.b32   %r135, %r89, %r90, %p121;\n"
    "  and.b32    %r92, %r143, 31;\n"
    "  setp.ne.s32   %p58, %r92, 0;\n"
    "  @%p58 bra   $L__BB3_20;\n"
    "  shr.u32   %r93, %r143, 3;\n"
    "  and.b32    %r94, %r93, 536870908;\n"
    "  mov.u32   %r95, _ZZ8l4_routeE2bv;\n"
    "  add.s32   %r96, %r95, %r94;\n"
    "  st.shared.f32   [%r96], %f123;\n"
    "  mov.u32   %r97, _ZZ8l4_routeE2bi;\n"
    "  add.s32   %r98, %r97, %r94;\n"
    "  st.shared.u32   [%r98], %r135;\n"
    "$L__BB3_20:\n"
    "  bar.sync 0;\n"
    "  setp.ne.s32   %p59, %r143, 0;\n"
    "  @%p59 bra   $L__BB3_50;\n"
    "  ld.shared.u32   %r18, [_ZZ8l4_routeE2bi+4];\n"
    "  setp.eq.s32   %p60, %r18, -1;\n"
    "  @%p60 bra   $L__BB3_25;\n"
    "  setp.eq.s32   %p61, %r135, -1;\n"
    "  ld.shared.f32   %f15, [_ZZ8l4_routeE2bv+4];\n"
    "  setp.gt.f32   %p62, %f15, %f123;\n"
    "  or.pred    %p63, %p61, %p62;\n"
    "  @%p63 bra   $L__BB3_24;\n"
    "  setp.neu.f32   %p64, %f15, %f123;\n"
    "  setp.ge.u32   %p65, %r18, %r135;\n"
    "  or.pred    %p66, %p64, %p65;\n"
    "  @%p66 bra   $L__BB3_25;\n"
    "$L__BB3_24:\n"
    "  mov.f32   %f123, %f15;\n"
    "  mov.u32   %r135, %r18;\n"
    "$L__BB3_25:\n"
    "  ld.shared.u32   %r20, [_ZZ8l4_routeE2bi+8];\n"
    "  setp.eq.s32   %p67, %r20, -1;\n"
    "  @%p67 bra   $L__BB3_29;\n"
    "  setp.eq.s32   %p68, %r135, -1;\n"
    "  ld.shared.f32   %f17, [_ZZ8l4_routeE2bv+8];\n"
    "  setp.gt.f32   %p69, %f17, %f123;\n"
    "  or.pred    %p70, %p68, %p69;\n"
    "  @%p70 bra   $L__BB3_28;\n"
    "  setp.neu.f32   %p71, %f17, %f123;\n"
    "  setp.ge.u32   %p72, %r20, %r135;\n"
    "  or.pred    %p73, %p71, %p72;\n"
    "  @%p73 bra   $L__BB3_29;\n"
    "$L__BB3_28:\n"
    "  mov.f32   %f123, %f17;\n"
    "  mov.u32   %r135, %r20;\n"
    "$L__BB3_29:\n"
    "  ld.shared.u32   %r22, [_ZZ8l4_routeE2bi+12];\n"
    "  setp.eq.s32   %p74, %r22, -1;\n"
    "  @%p74 bra   $L__BB3_33;\n"
    "  setp.eq.s32   %p75, %r135, -1;\n"
    "  ld.shared.f32   %f19, [_ZZ8l4_routeE2bv+12];\n"
    "  setp.gt.f32   %p76, %f19, %f123;\n"
    "  or.pred    %p77, %p75, %p76;\n"
    "  @%p77 bra   $L__BB3_32;\n"
    "  setp.neu.f32   %p78, %f19, %f123;\n"
    "  setp.ge.u32   %p79, %r22, %r135;\n"
    "  or.pred    %p80, %p78, %p79;\n"
    "  @%p80 bra   $L__BB3_33;\n"
    "$L__BB3_32:\n"
    "  mov.f32   %f123, %f19;\n"
    "  mov.u32   %r135, %r22;\n"
    "$L__BB3_33:\n"
    "  ld.shared.u32   %r24, [_ZZ8l4_routeE2bi+16];\n"
    "  setp.eq.s32   %p81, %r24, -1;\n"
    "  @%p81 bra   $L__BB3_37;\n"
    "  setp.eq.s32   %p82, %r135, -1;\n"
    "  ld.shared.f32   %f21, [_ZZ8l4_routeE2bv+16];\n"
    "  setp.gt.f32   %p83, %f21, %f123;\n"
    "  or.pred    %p84, %p82, %p83;\n"
    "  @%p84 bra   $L__BB3_36;\n"
    "  setp.neu.f32   %p85, %f21, %f123;\n"
    "  setp.ge.u32   %p86, %r24, %r135;\n"
    "  or.pred    %p87, %p85, %p86;\n"
    "  @%p87 bra   $L__BB3_37;\n"
    "$L__BB3_36:\n"
    "  mov.f32   %f123, %f21;\n"
    "  mov.u32   %r135, %r24;\n"
    "$L__BB3_37:\n"
    "  ld.shared.u32   %r26, [_ZZ8l4_routeE2bi+20];\n"
    "  setp.eq.s32   %p88, %r26, -1;\n"
    "  @%p88 bra   $L__BB3_41;\n"
    "  setp.eq.s32   %p89, %r135, -1;\n"
    "  ld.shared.f32   %f23, [_ZZ8l4_routeE2bv+20];\n"
    "  setp.gt.f32   %p90, %f23, %f123;\n"
    "  or.pred    %p91, %p89, %p90;\n"
    "  @%p91 bra   $L__BB3_40;\n"
    "  setp.neu.f32   %p92, %f23, %f123;\n"
    "  setp.ge.u32   %p93, %r26, %r135;\n"
    "  or.pred    %p94, %p92, %p93;\n"
    "  @%p94 bra   $L__BB3_41;\n"
    "$L__BB3_40:\n"
    "  mov.f32   %f123, %f23;\n"
    "  mov.u32   %r135, %r26;\n"
    "$L__BB3_41:\n"
    "  ld.shared.u32   %r28, [_ZZ8l4_routeE2bi+24];\n"
    "  setp.eq.s32   %p95, %r28, -1;\n"
    "  @%p95 bra   $L__BB3_45;\n"
    "  setp.eq.s32   %p96, %r135, -1;\n"
    "  ld.shared.f32   %f25, [_ZZ8l4_routeE2bv+24];\n"
    "  setp.gt.f32   %p97, %f25, %f123;\n"
    "  or.pred    %p98, %p96, %p97;\n"
    "  @%p98 bra   $L__BB3_44;\n"
    "  setp.neu.f32   %p99, %f25, %f123;\n"
    "  setp.ge.u32   %p100, %r28, %r135;\n"
    "  or.pred    %p101, %p99, %p100;\n"
    "  @%p101 bra   $L__BB3_45;\n"
    "$L__BB3_44:\n"
    "  mov.f32   %f123, %f25;\n"
    "  mov.u32   %r135, %r28;\n"
    "$L__BB3_45:\n"
    "  ld.shared.u32   %r30, [_ZZ8l4_routeE2bi+28];\n"
    "  setp.eq.s32   %p102, %r30, -1;\n"
    "  @%p102 bra   $L__BB3_49;\n"
    "  setp.eq.s32   %p103, %r135, -1;\n"
    "  ld.shared.f32   %f27, [_ZZ8l4_routeE2bv+28];\n"
    "  setp.gt.f32   %p104, %f27, %f123;\n"
    "  or.pred    %p105, %p103, %p104;\n"
    "  @%p105 bra   $L__BB3_48;\n"
    "  setp.neu.f32   %p106, %f27, %f123;\n"
    "  setp.ge.u32   %p107, %r30, %r135;\n"
    "  or.pred    %p108, %p106, %p107;\n"
    "  @%p108 bra   $L__BB3_49;\n"
    "$L__BB3_48:\n"
    "  mov.f32   %f123, %f27;\n"
    "  mov.u32   %r135, %r30;\n"
    "$L__BB3_49:\n"
    "  st.shared.f32   [_ZZ8l4_routeE2bv], %f123;\n"
    "  st.shared.u32   [_ZZ8l4_routeE2bi], %r135;\n"
    "$L__BB3_50:\n"
    "  bar.sync 0;\n"
    "  ld.shared.u32   %r32, [_ZZ8l4_routeE2bi];\n"
    "  setp.ge.u32   %p109, %r32, %r43;\n"
    "  mov.f32   %f129, 0f00000000;\n"
    "  @%p109 bra   $L__BB3_52;\n"
    "  ld.shared.f32   %f53, [_ZZ8l4_routeE2bv];\n"
    "  neg.f32   %f54, %f53;\n"
    "  mov.f32   %f55, 0f3F000000;\n"
    "  mov.f32   %f56, 0f3BBB989D;\n"
    "  fma.rn.f32   %f57, %f54, %f56, %f55;\n"
    "  cvt.sat.f32.f32   %f58, %f57;\n"
    "  mov.f32   %f59, 0f4B400001;\n"
    "  mov.f32   %f60, 0f437C0000;\n"
    "  fma.rm.f32   %f61, %f58, %f60, %f59;\n"
    "  add.f32   %f62, %f61, 0fCB40007F;\n"
    "  neg.f32   %f63, %f62;\n"
    "  mov.f32   %f64, 0f3FB8AA3B;\n"
    "  fma.rn.f32   %f65, %f54, %f64, %f63;\n"
    "  mov.f32   %f66, 0f32A57060;\n"
    "  fma.rn.f32   %f67, %f54, %f66, %f65;\n"
    "  mov.b32   %r100, %f61;\n"
    "  shl.b32   %r101, %r100, 23;\n"
    "  mov.b32   %f68, %r101;\n"
    "  ex2.approx.ftz.f32   %f69, %f67;\n"
    "  mul.f32   %f47, %f69, %f68;\n"
    "  mov.f32   %f49, 0f3F800000;\n"
    "  add.rn.f32 %f45, %f49, %f47;\n"
    "  div.rn.f32 %f48, %f49, %f45;\n"
    "  cvt.rn.bf16.f32 %rs2, %f48;\n"
    "  cvt.u32.u16   %r102, %rs2;\n"
    "  shl.b32   %r99, %r102, 16;\n"
    "  mov.b32 %f129, %r99;\n"
    "$L__BB3_52:\n"
    "  @%p59 bra   $L__BB3_54;\n"
    "  setp.lt.u32   %p111, %r32, %r43;\n"
    "  selp.b32   %r103, %r32, -1, %p111;\n"
    "  cvta.to.global.u64   %rd14, %rd8;\n"
    "  mul.wide.u32   %rd15, %r45, 4;\n"
    "  add.s64   %rd16, %rd14, %rd15;\n"
    "  st.global.u32   [%rd16], %r103;\n"
    "  cvta.to.global.u64   %rd17, %rd9;\n"
    "  add.s64   %rd18, %rd17, %rd15;\n"
    "  mov.u32   %r104, 1065353216;\n"
    "  st.global.u32   [%rd18], %r104;\n"
    "$L__BB3_54:\n"
    "  shr.u32   %r33, %r44, 1;\n"
    "  setp.ge.u32   %p112, %r143, %r33;\n"
    "  @%p112 bra   $L__BB3_59;\n"
    "  mul.wide.u32   %rd19, %r45, %r44;\n"
    "  cvta.to.global.u64   %rd20, %rd6;\n"
    "  shl.b64   %rd21, %rd19, 1;\n"
    "  add.s64   %rd3, %rd20, %rd21;\n"
    "  cvta.to.global.u64   %rd22, %rd7;\n"
    "  add.s64   %rd4, %rd22, %rd21;\n"
    "  not.b32   %r105, %r143;\n"
    "  add.s32   %r34, %r33, %r105;\n"
    "  shr.u32   %r106, %r34, 8;\n"
    "  add.s32   %r107, %r106, 1;\n"
    "  and.b32    %r142, %r107, 3;\n"
    "  setp.eq.s32   %p113, %r142, 0;\n"
    "  @%p113 bra   $L__BB3_57;\n"
    "$L__BB3_56:\n"
    "  .pragma \"nounroll\";\n"
    "  mul.wide.u32   %rd23, %r143, 4;\n"
    "  add.s64   %rd24, %rd3, %rd23;\n"
    "  ld.global.nc.u32   %r111, [%rd24];\n"
    "  shl.b32   %r108, %r111, 16;\n"
    "  mov.b32 %f70, %r108;\n"
    "  mul.rn.f32 %f71, %f70, %f129;\n"
    "  and.b32    %r109, %r111, -65536;\n"
    "  mov.b32 %f74, %r109;\n"
    "  mul.rn.f32 %f75, %f74, %f129;\n"
    "  cvt.rn.bf16x2.f32 %r110, %f75, %f71;\n"
    "  add.s64   %rd25, %rd4, %rd23;\n"
    "  st.global.u32   [%rd25], %r110;\n"
    "  add.s32   %r143, %r143, 256;\n"
    "  add.s32   %r142, %r142, -1;\n"
    "  setp.ne.s32   %p114, %r142, 0;\n"
    "  @%p114 bra   $L__BB3_56;\n"
    "$L__BB3_57:\n"
    "  setp.lt.u32   %p115, %r34, 768;\n"
    "  @%p115 bra   $L__BB3_59;\n"
    "$L__BB3_58:\n"
    "  mul.wide.u32   %rd26, %r143, 4;\n"
    "  add.s64   %rd27, %rd3, %rd26;\n"
    "  ld.global.nc.u32   %r124, [%rd27];\n"
    "  shl.b32   %r112, %r124, 16;\n"
    "  mov.b32 %f80, %r112;\n"
    "  mul.rn.f32 %f81, %f80, %f129;\n"
    "  and.b32    %r113, %r124, -65536;\n"
    "  mov.b32 %f84, %r113;\n"
    "  mul.rn.f32 %f85, %f84, %f129;\n"
    "  cvt.rn.bf16x2.f32 %r114, %f85, %f81;\n"
    "  add.s64   %rd28, %rd4, %rd26;\n"
    "  st.global.u32   [%rd28], %r114;\n"
    "  add.s32   %r125, %r143, 256;\n"
    "  mul.wide.u32   %rd29, %r125, 4;\n"
    "  add.s64   %rd30, %rd3, %rd29;\n"
    "  ld.global.nc.u32   %r126, [%rd30];\n"
    "  shl.b32   %r115, %r126, 16;\n"
    "  mov.b32 %f90, %r115;\n"
    "  mul.rn.f32 %f91, %f90, %f129;\n"
    "  and.b32    %r116, %r126, -65536;\n"
    "  mov.b32 %f94, %r116;\n"
    "  mul.rn.f32 %f95, %f94, %f129;\n"
    "  cvt.rn.bf16x2.f32 %r117, %f95, %f91;\n"
    "  add.s64   %rd31, %rd4, %rd29;\n"
    "  st.global.u32   [%rd31], %r117;\n"
    "  add.s32   %r127, %r143, 512;\n"
    "  mul.wide.u32   %rd32, %r127, 4;\n"
    "  add.s64   %rd33, %rd3, %rd32;\n"
    "  ld.global.nc.u32   %r128, [%rd33];\n"
    "  shl.b32   %r118, %r128, 16;\n"
    "  mov.b32 %f100, %r118;\n"
    "  mul.rn.f32 %f101, %f100, %f129;\n"
    "  and.b32    %r119, %r128, -65536;\n"
    "  mov.b32 %f104, %r119;\n"
    "  mul.rn.f32 %f105, %f104, %f129;\n"
    "  cvt.rn.bf16x2.f32 %r120, %f105, %f101;\n"
    "  add.s64   %rd34, %rd4, %rd32;\n"
    "  st.global.u32   [%rd34], %r120;\n"
    "  add.s32   %r129, %r143, 768;\n"
    "  mul.wide.u32   %rd35, %r129, 4;\n"
    "  add.s64   %rd36, %rd3, %rd35;\n"
    "  ld.global.nc.u32   %r130, [%rd36];\n"
    "  shl.b32   %r121, %r130, 16;\n"
    "  mov.b32 %f110, %r121;\n"
    "  mul.rn.f32 %f111, %f110, %f129;\n"
    "  and.b32    %r122, %r130, -65536;\n"
    "  mov.b32 %f114, %r122;\n"
    "  mul.rn.f32 %f115, %f114, %f129;\n"
    "  cvt.rn.bf16x2.f32 %r123, %f115, %f111;\n"
    "  add.s64   %rd37, %rd4, %rd35;\n"
    "  st.global.u32   [%rd37], %r123;\n"
    "  add.s32   %r143, %r143, 1024;\n"
    "  setp.lt.u32   %p116, %r143, %r33;\n"
    "  @%p116 bra   $L__BB3_58;\n"
    "$L__BB3_59:\n"
    "  ret;\n"
    "}\n";
/* END GENERATED RT_L4_PTX */

enum {
    RT_L4_FN_QKV_PREP,
    RT_L4_FN_CHUNK_TABLE,
    RT_L4_FN_ATTN,
    RT_L4_FN_ROUTE,
    RT_L4_FN_COUNT
};

typedef struct {
    CUmodule mod;
    CUfunction fn[RT_L4_FN_COUNT];
} RtL4State;

static RtL4State g_l4;

#define RT_L4_ERR(code, ...) do { strcpy(errcode, code); snprintf(errbuf, errsz, __VA_ARGS__); } while (0)
#define RT_L4_HD 128u
#define RT_L4_HALF 64u

/* Loads the module once (never during a capture). */
static bool rt_l4_ensure_module(RtState *st, char *errcode, char *errbuf, size_t errsz) {
    if (g_l4.mod) return true;
    if (st->cu.is_capturing) {
        RT_L4_ERR("ERR_CAPTURE", "run L4_PREPARE before CUDA Graph capture");
        return false;
    }
    static const char *const names[RT_L4_FN_COUNT] = {"l4_qkv_prep", "l4_chunk_table", "l4_attn", "l4_route"};
    CUmodule mod = NULL;
    bool ok = st->cu.cuModuleLoadDataEx(&mod, RT_L4_PTX, 0, NULL, NULL) == CUDA_SUCCESS && mod;
    for (int i = 0; ok && i < RT_L4_FN_COUNT; ++i)
        ok = st->cu.cuModuleGetFunction(&g_l4.fn[i], mod, names[i]) == CUDA_SUCCESS;
    if (!ok) {
        if (mod && st->cu.cuModuleUnload) (void)st->cu.cuModuleUnload(mod);
        memset(&g_l4, 0, sizeof(g_l4));
        RT_L4_ERR("ERR_CUDA", "Llama-4 module load failed");
        return false;
    }
    g_l4.mod = mod;
    return true;
}

static int rt_l4_launch(RtState *st, int fn, unsigned gx, unsigned gy, unsigned bx, void **params, char *errcode,
                        char *errbuf, size_t errsz) {
    CUresult r = st->cu.cuLaunchKernel(g_l4.fn[fn], gx, gy, 1u, bx, 1u, 1u, 0u, st->cu.stream, params, NULL);
    if (r != CUDA_SUCCESS) {
        RT_L4_ERR("ERR_CUDA", "Llama-4 kernel %d launch failed: %d", fn, (int)r);
        return -1;
    }
    st->cuda_launches++;
    return 1;
}

/* True when operand w of the n operands in s overlaps any other operand (the same handle passed twice included;
 * NULL entries skipped). */
static bool rt_l4_overlaps_any(RtSlot *const *s, int n, int w) {
    for (int i = 0; i < n; ++i) {
        if (i != w && s[i] && s[w] && rt_l3_overlap(s[w], s[i])) return true;
    }
    return false;
}

/* Prepares the launch: module loaded and the n handles recorded for a capture. */
static bool rt_l4_ready(RtState *st, char **a, int n, char *errcode, char *errbuf, size_t errsz) {
    return rt_l4_ensure_module(st, errcode, errbuf, errsz) && rt_ds_capture(st, a, n, errcode, errbuf, errsz);
}

/* L4_ROPE_TABLE cos sin P half theta: transformers' default Llama-4 rotary angles, reproduced step by step in f32
 * (inv_freq = 1 / theta^(2i / dim) with an f32 exponent and f32 reciprocal, angle = f32(p) * inv_freq rounded to
 * f32), then cos / sin of that f32 angle in f64 rounded once to f32. Synchronous; not capturable. */
static int rt_l4_rope_table(RtState *st, char **a, char *errcode, char *errbuf, size_t errsz) {
    RtSlot *s[2];
    int d[2];
    static const int lo[2] = {1, 1}, hi[2] = {1 << 22, 256};
    double theta = 0;
    if (!rt_ds_slots(st, a, 2, s, NULL) || !rt_ds_ints(a + 2, 2, d, lo, hi) || !rt_ds_parse_f64(a[4], &theta) ||
        !(theta > 1.0) || theta > 1e12 || s[0] == s[1]) {
        RT_L4_ERR("ERR_INVALID_ARG", "L4_ROPE_TABLE expects cos sin P(1..2^22) half(1..256) theta>1");
        return -1;
    }
    uint64_t n = (uint64_t)d[0] * (uint64_t)d[1];
    if (!rt_ds_fits(s[0], DT_F32, n) || !rt_ds_fits(s[1], DT_F32, n) || rt_l3_overlap(s[0], s[1])) {
        RT_L4_ERR("ERR_INVALID_ARG", "L4_ROPE_TABLE: distinct f32 cos / sin [P * half] slots required");
        return -1;
    }
    if (st->cu.is_capturing) {
        RT_L4_ERR("ERR_CAPTURE", "L4_ROPE_TABLE uploads synchronously; build tables before capture");
        return -1;
    }
    float *hc = (float *)malloc((size_t)n * sizeof(float)), *hs = (float *)malloc((size_t)n * sizeof(float));
    float inv[256];
    if (!hc || !hs) {
        free(hc); free(hs);
        RT_L4_ERR("ERR_OOM", "L4_ROPE_TABLE host buffers");
        return -1;
    }
    const float base = (float)theta, dim = (float)(2 * d[1]);
    for (int j = 0; j < d[1]; ++j) {
        volatile float e = (float)(2 * j) / dim;
        volatile float pw = (float)pow((double)base, (double)e);
        inv[j] = 1.0f / pw;
    }
    for (int p = 0; p < d[0]; ++p) {
        for (int j = 0; j < d[1]; ++j) {
            volatile float ang = (float)p * inv[j];
            hc[(size_t)p * (size_t)d[1] + (size_t)j] = (float)cos((double)ang);
            hs[(size_t)p * (size_t)d[1] + (size_t)j] = (float)sin((double)ang);
        }
    }
    bool c1 = st->cu.cuMemcpyHtoDAsync_v2 &&
              st->cu.cuMemcpyHtoDAsync_v2(s[0]->dev_ptr, hc, (size_t)n * 4u, st->cu.stream) == CUDA_SUCCESS;
    bool ok = c1 && st->cu.cuMemcpyHtoDAsync_v2(s[1]->dev_ptr, hs, (size_t)n * 4u, st->cu.stream) == CUDA_SUCCESS;
    CUresult sr = c1 ? rt_cuda_sync(st) : CUDA_SUCCESS;
    free(hc); free(hs);
    if (!ok || sr != CUDA_SUCCESS) {
        st->poisoned = st->poisoned || (ok && sr != RT_CUDA_ERROR_DIST_TIMEOUT);
        RT_L4_ERR(ok ? rt_cuda_sync_errcode(st, sr) : "ERR_CUDA", "L4_ROPE_TABLE: upload failed");
        return -1;
    }
    return 1;
}

/* Number of 16-token cache slots of a paged pool slot [blocks, hkv, 16, 128] (0 when the shape does not divide). */
static uint64_t rt_l4_pool_slots(const RtSlot *s, uint64_t hkv) {
    uint64_t per = hkv * RT_L4_HD * 16u;
    if (!s || s->dtype != DT_BF16 || per == 0 || (uint64_t)s->numel % per != 0) return 0;
    return (uint64_t)s->numel / per * 16u;
}

/* L4_QKV_PREP qkv cos sin pos slots q_out kc vc T hq hkv P flags floor_scale attn_scale eps */
static int rt_l4_qkv_prep(RtState *st, char **a, char *errcode, char *errbuf, size_t errsz) {
    RtSlot *s[8];
    int d[5];
    static const int lo[5] = {1, 1, 1, 1, 0}, hi[5] = {1 << 20, 128, 128, 1 << 22, 7};
    double fs = 0, as = 0, eps = 0;
    if (!rt_ds_slots(st, a, 8, s, NULL) || !rt_ds_ints(a + 8, 5, d, lo, hi) || d[1] % d[2] != 0 ||
        !rt_ds_parse_f64(a[13], &fs) || !rt_ds_parse_f64(a[14], &as) || !rt_ds_parse_f64(a[15], &eps) ||
        !(fs >= 1.0) || fs > 1e9 || fabs(as) > 1e3 || !(eps > 0.0) || !(eps < 1.0)) {
        RT_L4_ERR("ERR_INVALID_ARG", "L4_QKV_PREP expects qkv cos sin pos slots q_out kc vc T hq hkv(|hq) P flags(0..7) "
                                     "floor_scale>=1 attn_scale eps(0..1)");
        return -1;
    }
    uint64_t T = (uint64_t)d[0], hq = (uint64_t)d[1], hkv = (uint64_t)d[2], P = (uint64_t)d[3];
    uint64_t nslots = rt_l4_pool_slots(s[6], hkv);
    if (!rt_ds_fits(s[0], DT_BF16, T * (hq + 2u * hkv) * RT_L4_HD) || !rt_ds_fits(s[1], DT_F32, P * RT_L4_HALF) ||
        !rt_ds_fits(s[2], DT_F32, P * RT_L4_HALF) || !rt_ds_fits(s[3], DT_I32, T) || !rt_ds_fits(s[4], DT_I32, T) ||
        !rt_ds_fits(s[5], DT_BF16, T * hq * RT_L4_HD) || nslots == 0 || nslots > 0x7fffffffu ||
        rt_l4_pool_slots(s[7], hkv) != nslots || (s[6]->dev_ptr & 15u) || (s[7]->dev_ptr & 15u)) {
        RT_L4_ERR("ERR_INVALID_ARG", "L4_QKV_PREP: slot dtype / size / 16-byte alignment mismatch");
        return -1;
    }
    for (int i = 5; i < 8; ++i) {
        if (rt_l4_overlaps_any(s, 8, i)) {
            RT_L4_ERR("ERR_INVALID_ARG", "L4_QKV_PREP: q_out / kc / vc must be distinct from every operand");
            return -1;
        }
    }
    if (!rt_l4_ready(st, a, 8, errcode, errbuf, errsz)) return -1;
    CUdeviceptr p[8];
    for (int i = 0; i < 8; ++i) p[i] = s[i]->dev_ptr;
    uint32_t uhq = (uint32_t)hq, uhkv = (uint32_t)hkv, up = (uint32_t)P, uns = (uint32_t)nslots, ufl = (uint32_t)d[4];
    float ffs = (float)fs, fas = (float)as, feps = (float)eps;
    void *params[] = {&p[0], &p[1], &p[2], &p[3], &p[4], &p[5], &p[6], &p[7], &uhq, &uhkv, &up, &uns, &ufl,
                      &ffs, &fas, &feps};
    return rt_l4_launch(st, RT_L4_FN_QKV_PREP, (unsigned)T, 1u, 128u, params, errcode, errbuf, errsz);
}

/* L4_CHUNK_TABLE bt alen bt_out len_out B mbps chunk */
static int rt_l4_chunk_table(RtState *st, char **a, char *errcode, char *errbuf, size_t errsz) {
    RtSlot *s[4];
    int d[3];
    static const int lo[3] = {1, 1, 16}, hi[3] = {1024, 1 << 24, 1 << 26};
    if (!rt_ds_slots(st, a, 4, s, NULL) || !rt_ds_ints(a + 4, 3, d, lo, hi) || (d[2] & 15)) {
        RT_L4_ERR("ERR_INVALID_ARG", "L4_CHUNK_TABLE expects bt alen bt_out len_out B(<=1024) mbps chunk(%%16)");
        return -1;
    }
    uint64_t B = (uint64_t)d[0], nb = B * (uint64_t)d[1];
    if (!rt_ds_fits(s[0], DT_I32, nb) || !rt_ds_fits(s[1], DT_I32, B) || !rt_ds_fits(s[2], DT_I32, nb) ||
        !rt_ds_fits(s[3], DT_I32, B) || rt_l4_overlaps_any(s, 4, 2) || rt_l4_overlaps_any(s, 4, 3)) {
        RT_L4_ERR("ERR_INVALID_ARG", "L4_CHUNK_TABLE: i32 bt / bt_out [B * mbps], alen / len_out [B], distinct outputs");
        return -1;
    }
    if (!rt_l4_ready(st, a, 4, errcode, errbuf, errsz)) return -1;
    CUdeviceptr p0 = s[0]->dev_ptr, p1 = s[1]->dev_ptr, p2 = s[2]->dev_ptr, p3 = s[3]->dev_ptr;
    uint32_t um = (uint32_t)d[1], uc = (uint32_t)d[2];
    void *params[] = {&p0, &p1, &p2, &p3, &um, &uc};
    return rt_l4_launch(st, RT_L4_FN_CHUNK_TABLE, (unsigned)B, 1u, 128u, params, errcode, errbuf, errsz);
}

/* L4_ATTN q kc vc bt rowseq pos out T hq hkv mbps nseq chunk scale */
static int rt_l4_attn(RtState *st, char **a, char *errcode, char *errbuf, size_t errsz) {
    RtSlot *s[7];
    int d[6];
    static const int lo[6] = {1, 1, 1, 1, 1, 0}, hi[6] = {1 << 22, 128, 128, 1 << 24, 4096, 1 << 26};
    double scale = 0;
    if (!rt_ds_slots(st, a, 7, s, NULL) || !rt_ds_ints(a + 7, 6, d, lo, hi) || d[1] % d[2] != 0 ||
        !rt_ds_parse_f64(a[13], &scale) || !(scale > 0.0) || scale > 1e3) {
        RT_L4_ERR("ERR_INVALID_ARG", "L4_ATTN expects q kc vc bt rowseq pos out T hq hkv(|hq) mbps nseq chunk scale>0");
        return -1;
    }
    uint64_t T = (uint64_t)d[0], hq = (uint64_t)d[1], hkv = (uint64_t)d[2], nbt = 0, cap = 0;
    uint64_t nslots = rt_l4_pool_slots(s[1], hkv);
    if (!rt_ds_mul3((uint64_t)d[4], (uint64_t)d[3], 1, &nbt) || !rt_ds_mul3((uint64_t)d[3], 16u, 1, &cap) ||
        cap > 0x7fffffffu || !rt_ds_fits(s[0], DT_BF16, T * hq * RT_L4_HD) || nslots == 0 ||
        nslots / 16u > 0x7fffffffu || rt_l4_pool_slots(s[2], hkv) != nslots || (s[1]->dev_ptr & 15u) ||
        (s[2]->dev_ptr & 15u) || !rt_ds_fits(s[3], DT_I32, nbt) || !rt_ds_fits(s[4], DT_I32, T) ||
        !rt_ds_fits(s[5], DT_I32, T) || !rt_ds_fits(s[6], DT_BF16, T * hq * RT_L4_HD) ||
        rt_l4_overlaps_any(s, 7, 6)) {
        RT_L4_ERR("ERR_INVALID_ARG", "L4_ATTN: slot dtype / size / alignment mismatch or out aliases an input");
        return -1;
    }
    if (!rt_l4_ready(st, a, 7, errcode, errbuf, errsz)) return -1;
    CUdeviceptr p[7];
    for (int i = 0; i < 7; ++i) p[i] = s[i]->dev_ptr;
    uint32_t uT = (uint32_t)T, uhq = (uint32_t)hq, uhkv = (uint32_t)hkv, um = (uint32_t)d[3], uns = (uint32_t)d[4];
    uint32_t unb = (uint32_t)(nslots / 16u), uc = (uint32_t)d[5];
    uint32_t G = (uint32_t)(hq / hkv), nw = G < 8u ? G : 8u;
    float c2 = (float)(scale * 1.4426950408889634);
    void *params[] = {&p[0], &p[1], &p[2], &p[3], &p[4], &p[5], &p[6], &uT, &uhq, &uhkv, &um, &uns, &unb, &uc, &c2};
    return rt_l4_launch(st, RT_L4_FN_ATTN, (unsigned)((T + 15u) / 16u), (unsigned)hkv, nw * 32u, params, errcode,
                        errbuf, errsz);
}

/* L4_ROUTE logits x xs ids wts T E D K (K = 1: Llama-4 routes every token to one expert) */
static int rt_l4_route(RtState *st, char **a, char *errcode, char *errbuf, size_t errsz) {
    RtSlot *s[5];
    int d[4];
    static const int lo[4] = {1, 1, 2, 1}, hi[4] = {1 << 24, 256, 65536, 1};
    if (!rt_ds_slots(st, a, 5, s, NULL) || !rt_ds_ints(a + 5, 4, d, lo, hi) || (d[2] & 7)) {
        RT_L4_ERR("ERR_INVALID_ARG", "L4_ROUTE expects logits x xs ids wts T E(<=256) D(%%8) K(=1)");
        return -1;
    }
    uint64_t T = (uint64_t)d[0], E = (uint64_t)d[1], D = (uint64_t)d[2];
    if (!rt_ds_fits(s[0], DT_F32, T * E) || !rt_ds_fits(s[1], DT_BF16, T * D) || !rt_ds_fits(s[2], DT_BF16, T * D) ||
        !rt_ds_fits(s[3], DT_I32, T) || !rt_ds_fits(s[4], DT_F32, T) || rt_l4_overlaps_any(s, 5, 2) ||
        rt_l4_overlaps_any(s, 5, 3) || rt_l4_overlaps_any(s, 5, 4)) {
        RT_L4_ERR("ERR_INVALID_ARG", "L4_ROUTE: f32 logits[T*E], bf16 x / xs [T*D], i32 ids / f32 wts [T], distinct outputs");
        return -1;
    }
    if (!rt_l4_ready(st, a, 5, errcode, errbuf, errsz)) return -1;
    CUdeviceptr p[5];
    for (int i = 0; i < 5; ++i) p[i] = s[i]->dev_ptr;
    uint32_t uE = (uint32_t)E, uD = (uint32_t)D;
    void *params[] = {&p[0], &p[1], &p[2], &p[3], &p[4], &uE, &uD};
    return rt_l4_launch(st, RT_L4_FN_ROUTE, (unsigned)T, 1u, 256u, params, errcode, errbuf, errsz);
}

/* A checkpoint tensor-name prefix: 1..120 characters of [A-Za-z0-9_.-]. */
static bool rt_l4_prefix_ok(const char *p) {
    size_t n = strlen(p);
    if (n < 1 || n > 120) return false;
    for (size_t i = 0; i < n; ++i) {
        char c = p[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '.' ||
              c == '-'))
            return false;
    }
    return true;
}

/* Gate and up rows [i0, i0 + I) of the pack-quantized MLP `base` (base.gate_proj / base.up_proj): int32 code rows
 * straight into cbuf (gate rows, then up rows), W4T pack into dpgu, scales widened to f32 in dsgu (same row order). */
static bool rt_l4_load_gate_up(RtState *st, RtStState *s, const RtStFile *f, const char *base, const RtDsMoeGeom *g,
                               CUdeviceptr dpgu, CUdeviceptr dsgu, char *errcode, char *errbuf, size_t errsz) {
    static const char *const proj[2] = {"gate_proj", "up_proj"};
    uint64_t wrow = (uint64_t)g->D / 8u * 4u, srow_n = g->D / 128u;
    for (int k = 0; k < 2; ++k) {
        char name[176];
        int ip = -1, is = -1;
        int nlen = snprintf(name, sizeof(name), "%s.%s", base, proj[k]);
        if (nlen < 0 || (size_t)nlen >= sizeof(name)) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "llama4 gate/up tensor prefix too long");
            return false;
        }
        if (!rt_ds_ct_tensor(st, s, f, name, g->If, g->D, &ip, &is, errcode, errbuf, errsz)) return false;
        const RtStTensor *tp = &f->tensors[ip], *ts = &f->tensors[is];
        const RtStShard *shp = &f->shards[tp->shard], *shs = &f->shards[ts->shard];
        uint64_t es = rt_st_dtypes[ts->dtype].size;
        if (!rt_st_upload(st, s, shp, shp->data_off + tp->begin + (uint64_t)g->i0 * wrow, (uint64_t)g->I * wrow,
                          g->cbuf + (uint64_t)k * g->I * wrow, NULL, errcode, errbuf, errsz) ||
            !rt_st_upload(st, s, shs, shs->data_off + ts->begin + (uint64_t)g->i0 * srow_n * es,
                          (uint64_t)g->I * srow_n * es, g->raw, NULL, errcode, errbuf, errsz) ||
            !rt_ds_scales_f32(st, s, ts, g->raw, dsgu + (uint64_t)k * g->I * srow_n * 4u, (uint64_t)g->I * srow_n,
                              errcode, errbuf, errsz))
            return false;
    }
    uint32_t n2 = 2u * g->I, k = g->D;
    CUdeviceptr cb = g->cbuf;
    void *pp[] = {&cb, &dpgu, &n2, &k, &k};
    return rt_st_launch(st, st->cu.fn_w4t_pack, rt_w4t_packed_words(n2, k), pp, errcode, errbuf, errsz) > 0;
}

/* Down columns [i0, i0 + I) of base.down_proj (strided code words and scale groups of every row) into dpdn / dsdn. */
static bool rt_l4_load_down(RtState *st, RtStState *s, const RtStFile *f, const char *base, const RtDsMoeGeom *g,
                            CUdeviceptr dpdn, CUdeviceptr dsdn, char *errcode, char *errbuf, size_t errsz) {
    char name[176];
    int ip = -1, is = -1;
    int nlen = snprintf(name, sizeof(name), "%s.down_proj", base);
    if (nlen < 0 || (size_t)nlen >= sizeof(name)) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "llama4 down tensor prefix too long");
        return false;
    }
    if (!rt_ds_ct_tensor(st, s, f, name, g->D, g->If, &ip, &is, errcode, errbuf, errsz)) return false;
    const RtStTensor *tp = &f->tensors[ip], *ts = &f->tensors[is];
    const RtStShard *shp = &f->shards[tp->shard], *shs = &f->shards[ts->shard];
    uint64_t es = rt_st_dtypes[ts->dtype].size;
    uint64_t wrow = (uint64_t)g->If / 8u * 4u, wcol = (uint64_t)g->i0 / 8u * 4u, wlen = (uint64_t)g->I / 8u * 4u;
    uint64_t srow = (uint64_t)g->If / 128u * es, scol = (uint64_t)g->i0 / 128u * es, slen = (uint64_t)g->I / 128u * es;
    if (!rt_ds_upload_strided(st, s, shp, shp->data_off + tp->begin, g->D, wrow, wcol, wlen, g->cbuf, errcode, errbuf,
                              errsz) ||
        !rt_ds_upload_strided(st, s, shs, shs->data_off + ts->begin, g->D, srow, scol, slen, g->raw, errcode, errbuf,
                              errsz) ||
        !rt_ds_scales_f32(st, s, ts, g->raw, dsdn, (uint64_t)g->D * (g->I / 128u), errcode, errbuf, errsz))
        return false;
    uint32_t n = g->D, k = g->I;
    CUdeviceptr cb = g->cbuf;
    void *pp[] = {&cb, &dpdn, &n, &k, &k};
    return rt_st_launch(st, st->cu.fn_w4t_pack, rt_w4t_packed_words(n, k), pp, errcode, errbuf, errsz) > 0;
}

/* Loads `count` MLPs (prefix.<e> for e = e0.., or the single MLP `prefix` when E == 0) into consecutive W4T slots. */
static bool rt_l4_load_mlps(RtState *st, RtStState *s, const RtStFile *f, const char *prefix, int E, int e0,
                            RtDsMoeGeom *g, RtSlot **sl, char *errcode, char *errbuf, size_t errsz) {
    uint64_t guw = rt_w4t_packed_words(2u * g->I, g->D), dnw = rt_w4t_packed_words(g->D, g->I);
    uint64_t gus = 2ull * g->I * (g->D / 128u), dns = (uint64_t)g->D * (g->I / 128u);
    uint64_t count = E == 0 ? 1u : (uint64_t)E;
    bool ok = true;
    for (uint64_t e = 0; ok && e < count; ++e) {
        char base[160];
        if (E == 0) snprintf(base, sizeof(base), "%s", prefix);
        else snprintf(base, sizeof(base), "%s.%d", prefix, e0 + (int)e);
        ok = rt_l4_load_gate_up(st, s, f, base, g, sl[0]->dev_ptr + e * guw * 4u, sl[1]->dev_ptr + e * gus * 4u,
                                errcode, errbuf, errsz) &&
             rt_l4_load_down(st, s, f, base, g, sl[2]->dev_ptr + e * dnw * 4u, sl[3]->dev_ptr + e * dns * 4u, errcode,
                             errbuf, errsz);
    }
    return ok;
}

/* L4_LOAD_W4 fid prefix E e0 I i0 I_full D gu_p gu_s dn_p dn_s
 * Repacks compressed-tensors pack-quantized (symmetric INT4, group 128) SwiGLU MLPs on the GPU into the W4T layout
 * consumed by L3_W4_GEMM / L3_W4_DEQUANT (one MLP) and Q3_MOE_W4_* / DS_MOE_GU_W4 (E experts): E >= 1 loads the
 * experts prefix.e0 .. prefix.(e0 + E - 1) into local slots 0 .. E - 1, E == 0 the single MLP `prefix` (a shared
 * expert or a dense FFN). Intermediate slice [i0, i0 + I) of I_full: gate / up rows (packed as one [2 I, D] matrix,
 * gate first) and down columns ([D, I]); bf16 scales widened to f32 exactly. No dequantization. */
static int rt_l4_load_w4(RtState *st, char **a, char *errcode, char *errbuf, size_t errsz) {
    RtStState *s = NULL;
    RtStFile *f = rt_ds_loader_file(st, a[0], "L4_LOAD_W4", &s, errcode, errbuf, errsz);
    if (!f) return -1;
    RtSlot *sl[4];
    int d[6];
    static const int lo[6] = {0, 0, 128, 0, 128, 128}, hi[6] = {256, 4096, 65536, 65536, 65536, 65536};
    if (!rt_l4_prefix_ok(a[1]) || !rt_ds_ints(a + 2, 6, d, lo, hi) || !rt_ds_slots(st, a + 8, 4, sl, NULL) ||
        (d[2] & 127) || (d[3] & 127) || (d[4] & 127) || (d[5] & 127) || d[3] + d[2] > d[4] || d[5] > 16384) {
        RT_L4_ERR("ERR_INVALID_ARG", "L4_LOAD_W4 expects fid prefix([A-Za-z0-9_.-]) E(0..256) e0 I(%%128) i0(%%128) "
                                     "I_full(%%128) D(%%128, <=16384) gu_p gu_s dn_p dn_s with i0 + I <= I_full");
        return -1;
    }
    RtDsMoeGeom g = {0, (uint32_t)d[2], (uint32_t)d[3], (uint32_t)d[4], (uint32_t)d[5], 0, 0};
    uint64_t n = d[0] == 0 ? 1u : (uint64_t)d[0], guw = rt_w4t_packed_words(2u * g.I, g.D);
    uint64_t dnw = rt_w4t_packed_words(g.D, g.I), gus = 2ull * g.I * (g.D / 128u), dns = (uint64_t)g.D * (g.I / 128u);
    bool distinct = !rt_l3_overlap(sl[0], sl[1]) && !rt_l3_overlap(sl[0], sl[2]) && !rt_l3_overlap(sl[0], sl[3]) &&
                    !rt_l3_overlap(sl[1], sl[2]) && !rt_l3_overlap(sl[1], sl[3]) && !rt_l3_overlap(sl[2], sl[3]);
    if (!distinct || !rt_ds_fits(sl[0], DT_U32, n * guw) || !rt_ds_fits(sl[1], DT_F32, n * gus) ||
        !rt_ds_fits(sl[2], DT_U32, n * dnw) || !rt_ds_fits(sl[3], DT_F32, n * dns)) {
        RT_L4_ERR("ERR_INVALID_ARG", "L4_LOAD_W4: destination buffers must be distinct and sized for the MLPs");
        return -1;
    }
    uint64_t code_bytes = (guw > dnw ? guw : dnw) * 4u, raw_bytes = (gus > dns ? gus : dns) * 4u;
    size_t ca = 0, ra = 0;
    bool ok = rt_cuda_alloc_dev(st, (size_t)code_bytes, &g.cbuf, &ca) && rt_cuda_alloc_dev(st, (size_t)raw_bytes, &g.raw, &ra);
    if (!ok) RT_L4_ERR("ERR_OOM", "L4_LOAD_W4: temporary device buffer allocation failed");
    if (ok) ok = rt_l4_load_mlps(st, s, f, a[1], d[0], d[1], &g, sl, errcode, errbuf, errsz);
    if (ok) {
        CUresult sr = rt_cuda_sync(st);
        if (sr != CUDA_SUCCESS) {
            st->poisoned = st->poisoned || sr != RT_CUDA_ERROR_DIST_TIMEOUT;
            RT_L4_ERR(rt_cuda_sync_errcode(st, sr), "L4_LOAD_W4: stream sync failed");
            ok = false;
        }
    } else if (!st->poisoned && (g.cbuf || g.raw)) {
        (void)rt_cuda_sync(st);
    }
    if (g.cbuf) rt_cuda_free_dev(st, g.cbuf, ca);
    if (g.raw) rt_cuda_free_dev(st, g.raw, ra);
    if (ok) s->tensors_loaded += n * 9u;
    return ok ? 1 : -1;
}

/* Returns 1 handled OK, -1 handled error, 0 not an L4_ verb. */
static int rt_cuda_llama4_try_dispatch(RtState *st, const char *verb, char **toks, int ntoks, char *payload, size_t psz,
                                       char *errcode, char *errbuf, size_t errsz) {
    (void)psz;
    if (strncmp(verb, "L4_", 3) != 0) return 0;
    payload[0] = '\0';
    static const struct { const char *name; int nargs; } verbs[] = {
        {"L4_PREPARE", 0}, {"L4_ROPE_TABLE", 5}, {"L4_QKV_PREP", 16}, {"L4_CHUNK_TABLE", 7}, {"L4_ATTN", 14},
        {"L4_ROUTE", 9}, {"L4_LOAD_W4", 12},
    };
    int vi = -1;
    for (int i = 0; i < (int)(sizeof(verbs) / sizeof(verbs[0])); ++i) {
        if (strcmp(verb, verbs[i].name) == 0) vi = i;
    }
    if (vi < 0) {
        RT_L4_ERR("ERR_PARSE", "unknown L4 verb");
        return -1;
    }
    if (ntoks != 3 + verbs[vi].nargs) {
        RT_L4_ERR("ERR_PARSE", "%s expects %d arguments", verb, verbs[vi].nargs);
        return -1;
    }
    if (!rt_l3_supported(st)) {
        RT_L4_ERR("ERR_UNSUPPORTED", "L4 verbs require an sm_80+ NVIDIA CUDA device");
        return -1;
    }
    char **a = toks + 3;
    switch (vi) {
        case 0: return rt_l4_ensure_module(st, errcode, errbuf, errsz) ? 1 : -1;
        case 1: return rt_l4_rope_table(st, a, errcode, errbuf, errsz);
        case 2: return rt_l4_qkv_prep(st, a, errcode, errbuf, errsz);
        case 3: return rt_l4_chunk_table(st, a, errcode, errbuf, errsz);
        case 4: return rt_l4_attn(st, a, errcode, errbuf, errsz);
        case 5: return rt_l4_route(st, a, errcode, errbuf, errsz);
        default: return rt_l4_load_w4(st, a, errcode, errbuf, errsz);
    }
}

/* Session teardown: unloads the module. */
static void rt_l4_cleanup(RtState *st) {
    if (g_l4.mod && st && st->cu.cuModuleUnload && !st->poisoned) (void)st->cu.cuModuleUnload(g_l4.mod);
    memset(&g_l4, 0, sizeof(g_l4));
}

#endif /* ALIEN_ML_RT_CUDA_LLAMA4_H */
