#ifndef ALIEN_ML_RT_FEATPREP_OPS_H
#define ALIEN_ML_RT_FEATPREP_OPS_H

#if defined(__AVX512F__) || defined(__AVX2__)
#include <immintrin.h>
#endif

/* CPU feature preprocessing. All results use ordinary generation-tagged tensor
 * handles, including the vocabulary table, so FREE and epoch cleanup apply.
 * Hash bytes are interpreted in little-endian order on every host. */

#define FP_P1 UINT64_C(11400714785074694791)
#define FP_P2 UINT64_C(14029467366897019727)
#define FP_P3 UINT64_C(1609587929392839161)
#define FP_P4 UINT64_C(9650029242287828579)
#define FP_P5 UINT64_C(2870177450012600261)
#define FP_M1 UINT64_C(0x87c37b91114253d5)
#define FP_M2 UINT64_C(0x4cf5ad432745937f)
#define FP_F1 UINT64_C(0xff51afd7ed558ccd)
#define FP_F2 UINT64_C(0xc4ceb9fe1a85ec53)

typedef enum { FP_MUR32, FP_MUR128, FP_XXH64 } FpHash;

static inline uint32_t fp_rot32(uint32_t x, unsigned n) { return (x << n) | (x >> (32 - n)); }
static inline uint64_t fp_rot64(uint64_t x, unsigned n) { return (x << n) | (x >> (64 - n)); }

static inline uint64_t fp_le(const uint8_t *p, size_t n) {
    uint64_t x = 0;
    for (size_t i = 0; i < n; ++i) x |= (uint64_t)p[i] << (8 * i);
    return x;
}

static inline uint32_t fp_le32(const uint8_t *p) {
#if defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    uint32_t x;
    memcpy(&x, p, sizeof(x));
    return x;
#else
    return (uint32_t)fp_le(p, 4);
#endif
}

static inline uint64_t fp_le64(const uint8_t *p) {
#if defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    uint64_t x;
    memcpy(&x, p, sizeof(x));
    return x;
#else
    return fp_le(p, 8);
#endif
}

static uint32_t fp_m32_key(uint32_t x) {
    return fp_rot32(x * UINT32_C(0xcc9e2d51), 15) * UINT32_C(0x1b873593);
}

static uint32_t fp_m32_block(uint32_t h, uint32_t x) {
    return fp_rot32(h ^ fp_m32_key(x), 13) * 5 + UINT32_C(0xe6546b64);
}

static uint32_t fp_m32_final(uint32_t h) {
    h = (h ^ (h >> 16)) * UINT32_C(0x85ebca6b);
    h = (h ^ (h >> 13)) * UINT32_C(0xc2b2ae35);
    return h ^ (h >> 16);
}

static uint64_t fp_mix64(uint64_t h) {
    h = (h ^ (h >> 33)) * FP_F1;
    h = (h ^ (h >> 33)) * FP_F2;
    return h ^ (h >> 33);
}

static uint64_t fp_m128_final(uint64_t a, uint64_t b, size_t n) {
    a = (a ^ n) + (b ^ n);
    b = (b ^ n) + a;
    return fp_mix64(a) + fp_mix64(b);
}

static uint64_t fp_xround(uint64_t h, uint64_t key) { return fp_rot64(h + key * FP_P2, 31) * FP_P1; }
static uint64_t fp_xword(uint64_t h, uint64_t key) { return fp_rot64(h ^ fp_xround(0, key), 27) * FP_P1 + FP_P4; }
static uint64_t fp_xfinal(uint64_t h) {
    h = (h ^ (h >> 33)) * FP_P2;
    h = (h ^ (h >> 29)) * FP_P3;
    return h ^ (h >> 32);
}

static uint64_t fp_hash_id(FpHash alg, uint64_t x, uint64_t seed) {
    if (alg == FP_MUR32) return fp_m32_final(fp_m32_block(fp_m32_block((uint32_t)seed, (uint32_t)x), (uint32_t)(x >> 32)) ^ 8);
    if (alg == FP_MUR128) return fp_m128_final(seed ^ (fp_rot64(x * FP_M1, 31) * FP_M2), seed, 8);
    return fp_xfinal(fp_xword(seed + FP_P5 + 8, x));
}

static uint64_t fp_hash_bytes(FpHash alg, const uint8_t *p, size_t n, uint64_t seed) {
    size_t i = 0;
    if (alg == FP_MUR32) {
        uint32_t h = (uint32_t)seed;
        for (; n - i >= 4; i += 4) h = fp_m32_block(h, fp_le32(p + i));
        uint32_t tail = (i < n) ? (uint32_t)fp_le(p + i, n - i) : 0u;
        return fp_m32_final(h ^ fp_m32_key(tail) ^ (uint32_t)n);
    }
    if (alg == FP_MUR128) {
        uint64_t a = seed, b = seed;
        for (; n - i >= 16; i += 16) {
            a ^= fp_rot64(fp_le64(p + i) * FP_M1, 31) * FP_M2;
            a = (fp_rot64(a, 27) + b) * 5 + UINT32_C(0x52dce729);
            b ^= fp_rot64(fp_le64(p + i + 8) * FP_M2, 33) * FP_M1;
            b = (fp_rot64(b, 31) + a) * 5 + UINT32_C(0x38495ab5);
        }
        size_t tail = n - i;
        if (tail) {
            a ^= fp_rot64(fp_le(p + i, tail < 8 ? tail : 8) * FP_M1, 31) * FP_M2;
            if (tail > 8) b ^= fp_rot64(fp_le(p + i + 8, tail - 8) * FP_M2, 33) * FP_M1;
        }
        return fp_m128_final(a, b, n);
    }
    uint64_t h = seed + FP_P5;
    if (n >= 32) {
        uint64_t v[4] = {seed + FP_P1 + FP_P2, seed + FP_P2, seed, seed - FP_P1};
        for (; n - i >= 32; i += 32)
            for (size_t j = 0; j < 4; ++j) v[j] = fp_xround(v[j], fp_le64(p + i + 8 * j));
        h = fp_rot64(v[0], 1) + fp_rot64(v[1], 7) + fp_rot64(v[2], 12) + fp_rot64(v[3], 18);
        for (size_t j = 0; j < 4; ++j) h = (h ^ fp_xround(0, v[j])) * FP_P1 + FP_P4;
    }
    h += n;
    for (; n - i >= 8; i += 8) h = fp_xword(h, fp_le64(p + i));
    if (n - i >= 4) {
        h = fp_rot64(h ^ ((uint64_t)fp_le32(p + i) * FP_P1), 23) * FP_P2 + FP_P3;
        i += 4;
    }
    for (; i < n; ++i) h = fp_rot64(h ^ ((uint64_t)p[i] * FP_P5), 11) * FP_P1;
    return fp_xfinal(h);
}

#if defined(__AVX512F__)
/* One qword per ID for the 64-bit hashes. */
static inline __m512i fp_v64(uint64_t x) {
    int64_t bits;
    memcpy(&bits, &x, sizeof(bits));
    return _mm512_set1_epi64(bits);
}

static inline __m512i fp_vmul64(__m512i x, uint64_t k) {
    __m512i y = fp_v64(k);
#if defined(__AVX512DQ__)
    return _mm512_mullo_epi64(x, y);
#else
    __m512i cross = _mm512_add_epi64(_mm512_mul_epu32(_mm512_srli_epi64(x, 32), y),
                                   _mm512_mul_epu32(x, _mm512_srli_epi64(y, 32)));
    return _mm512_add_epi64(_mm512_mul_epu32(x, y), _mm512_slli_epi64(cross, 32));
#endif
}

static inline __m512i fp_vmix64(__m512i h) {
    h = fp_vmul64(_mm512_xor_si512(h, _mm512_srli_epi64(h, 33)), FP_F1);
    h = fp_vmul64(_mm512_xor_si512(h, _mm512_srli_epi64(h, 33)), FP_F2);
    return _mm512_xor_si512(h, _mm512_srli_epi64(h, 33));
}

static inline __m512i fp_v32(uint32_t x) {
    int32_t bits;
    memcpy(&bits, &x, sizeof(bits));
    return _mm512_set1_epi32(bits);
}

static inline __m512i fp_vm32block(__m512i h, __m512i x) {
    x = _mm512_mullo_epi32(x, fp_v32(UINT32_C(0xcc9e2d51)));
    x = _mm512_mullo_epi32(_mm512_rol_epi32(x, 15), fp_v32(UINT32_C(0x1b873593)));
    h = _mm512_rol_epi32(_mm512_xor_si512(h, x), 13);
    return _mm512_add_epi32(_mm512_add_epi32(h, _mm512_slli_epi32(h, 2)), fp_v32(UINT32_C(0xe6546b64)));
}

/* Deinterleave the low/high halves of 16 IDs, then run one hash per dword. */
static inline __m512i fp_hash_m32x16(const uint64_t *in, uint32_t seed) {
    __m512i a = _mm512_loadu_si512(in), b = _mm512_loadu_si512(in + 8);
    __m512i even = _mm512_setr_epi32(0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30);
    __m512i odd = _mm512_add_epi32(even, fp_v32(1));
    __m512i lo = _mm512_permutex2var_epi32(a, even, b);
    __m512i hi = _mm512_permutex2var_epi32(a, odd, b);
    __m512i h = fp_vm32block(fp_vm32block(fp_v32(seed), lo), hi);
    h = _mm512_xor_si512(h, fp_v32(8));
    h = _mm512_mullo_epi32(_mm512_xor_si512(h, _mm512_srli_epi32(h, 16)), fp_v32(UINT32_C(0x85ebca6b)));
    h = _mm512_mullo_epi32(_mm512_xor_si512(h, _mm512_srli_epi32(h, 13)), fp_v32(UINT32_C(0xc2b2ae35)));
    return _mm512_xor_si512(h, _mm512_srli_epi32(h, 16));
}

/* For fixed d, floor(h * floor(2^32/d) / 2^32) is at most one below
 * floor(h/d) for every u32 hash. One unsigned correction gives exact h % d. */
static inline __m512i fp_m32_rem(__m512i h, __m512i d, __m512i reciprocal) {
    __m512i even = _mm512_srli_epi64(_mm512_mul_epu32(h, reciprocal), 32);
    __m512i odd = _mm512_mul_epu32(_mm512_srli_epi64(h, 32), reciprocal);
    __m512i q = _mm512_mask_blend_epi32(0xaaaa, even, odd);
    __m512i r = _mm512_sub_epi32(h, _mm512_mullo_epi32(q, d));
    return _mm512_mask_sub_epi32(r, _mm512_cmp_epu32_mask(r, d, _MM_CMPINT_GE), r, d);
}

static __m512i fp_hash8(FpHash alg, const uint64_t *in, uint64_t seed) {
    __m512i x = _mm512_loadu_si512(in), h;
    if (alg == FP_MUR128) {
        __m512i k = fp_vmul64(_mm512_rol_epi64(fp_vmul64(x, FP_M1), 31), FP_M2);
        __m512i b = fp_v64(seed ^ 8);
        __m512i a = _mm512_add_epi64(_mm512_xor_si512(k, b), b);
        return _mm512_add_epi64(fp_vmix64(a), fp_vmix64(_mm512_add_epi64(b, a)));
    }
    x = fp_vmul64(_mm512_rol_epi64(fp_vmul64(x, FP_P2), 31), FP_P1);
    h = _mm512_xor_si512(fp_v64(seed + FP_P5 + 8), x);
    h = _mm512_add_epi64(fp_vmul64(_mm512_rol_epi64(h, 27), FP_P1), fp_v64(FP_P4));
    h = fp_vmul64(_mm512_xor_si512(h, _mm512_srli_epi64(h, 33)), FP_P2);
    h = fp_vmul64(_mm512_xor_si512(h, _mm512_srli_epi64(h, 29)), FP_P3);
    return _mm512_xor_si512(h, _mm512_srli_epi64(h, 32));
}

static inline __m512i fp_vxword(__m512i h, __m512i key) {
    __m512i k = fp_vmul64(_mm512_rol_epi64(fp_vmul64(key, FP_P2), 31), FP_P1);
    return _mm512_add_epi64(fp_vmul64(_mm512_rol_epi64(_mm512_xor_si512(h, k), 27), FP_P1), fp_v64(FP_P4));
}

static inline __m512i fp_vxfinal(__m512i h) {
    h = fp_vmul64(_mm512_xor_si512(h, _mm512_srli_epi64(h, 33)), FP_P2);
    h = fp_vmul64(_mm512_xor_si512(h, _mm512_srli_epi64(h, 29)), FP_P3);
    return _mm512_xor_si512(h, _mm512_srli_epi64(h, 32));
}

/* Vectorized AVX-512 f64 log1p(x) for finite x >= 0 (max_rel ~1.1e-15, low ZMM pressure).
 * Bit-identical to fp_log1p_f64 across all finite x >= 0 (non-contracted IEEE-754 f64). */
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC push_options
#pragma GCC optimize ("fp-contract=off")
#endif
static inline __m512d fp_vlog1p_pd(__m512d x) {
#if defined(__clang__)
#pragma STDC FP_CONTRACT OFF
#endif
    const __m512d one = _mm512_set1_pd(1.0);
    __m512d u = _mm512_add_pd(one, x);
    __mmask8 small = _mm512_cmp_pd_mask(x, one, _CMP_LT_OQ);
    __m512d c = _mm512_mask_mov_pd(_mm512_sub_pd(one, _mm512_sub_pd(u, x)),
                                   small, _mm512_sub_pd(x, _mm512_sub_pd(u, one)));

    /* Range reduction: u = 2^k * m with m in [sqrt(0.5), sqrt(2)], |t| <= 0.171573. */
    __m512i ui = _mm512_castpd_si512(u);
    __m512i adj = _mm512_add_epi64(ui, _mm512_set1_epi64(INT64_C(0x00095f619980c433)));
    __m512i k64 = _mm512_sub_epi64(_mm512_srli_epi64(adj, 52), _mm512_set1_epi64(1023));
    __m512d m = _mm512_castsi512_pd(_mm512_sub_epi64(ui, _mm512_slli_epi64(k64, 52)));
    __m512d kd = _mm512_cvtepi32_pd(_mm512_cvtepi64_epi32(k64));

    __m512d t = _mm512_div_pd(_mm512_sub_pd(m, one), _mm512_add_pd(m, one));
    __m512d s = _mm512_mul_pd(t, t);
    __m512d p = _mm512_set1_pd(1.0 / 17.0);
    p = _mm512_add_pd(_mm512_mul_pd(p, s), _mm512_set1_pd(1.0 / 15.0));
    p = _mm512_add_pd(_mm512_mul_pd(p, s), _mm512_set1_pd(1.0 / 13.0));
    p = _mm512_add_pd(_mm512_mul_pd(p, s), _mm512_set1_pd(1.0 / 11.0));
    p = _mm512_add_pd(_mm512_mul_pd(p, s), _mm512_set1_pd(1.0 / 9.0));
    p = _mm512_add_pd(_mm512_mul_pd(p, s), _mm512_set1_pd(1.0 / 7.0));
    p = _mm512_add_pd(_mm512_mul_pd(p, s), _mm512_set1_pd(1.0 / 5.0));
    p = _mm512_add_pd(_mm512_mul_pd(p, s), _mm512_set1_pd(1.0 / 3.0));
    p = _mm512_add_pd(_mm512_mul_pd(p, s), one);
    __m512d logm = _mm512_mul_pd(_mm512_add_pd(t, t), p);

    __m512d corr = _mm512_div_pd(c, u);
    const __m512d ln2_hi = _mm512_set1_pd(0x1.62e42fefa3800p-1);
    const __m512d ln2_lo = _mm512_set1_pd(0x1.ef35793c76730p-45);
    __m512d lo = _mm512_add_pd(_mm512_add_pd(_mm512_mul_pd(kd, ln2_lo), logm), corr);
    __m512d res = _mm512_add_pd(_mm512_mul_pd(kd, ln2_hi), lo);
    __mmask8 tiny = _mm512_cmp_pd_mask(u, one, _CMP_EQ_OQ);
    return _mm512_mask_mov_pd(res, tiny, x);
}
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC pop_options
#endif

/* Vectorized AVX-512 exact 64-bit unsigned modulo (8 lanes at once) for non-pow2 d <= INT64_MAX. */
static inline __m512i fp_vfastdiv_rem8(__m512i h, __m512i vd, __m512i vm, __m512i vm_hi, unsigned shift) {
    __m512i lo_mask = _mm512_set1_epi64(INT64_C(0xffffffff));
    __m512i vh_hi = _mm512_srli_epi64(h, 32);
    __m512i p0 = _mm512_mul_epu32(h, vm);
    __m512i p1 = _mm512_mul_epu32(vh_hi, vm);
    __m512i p2 = _mm512_mul_epu32(h, vm_hi);
    __m512i p3 = _mm512_mul_epu32(vh_hi, vm_hi);
    __m512i mid = _mm512_add_epi64(_mm512_srli_epi64(p0, 32),
                  _mm512_add_epi64(_mm512_and_si512(p1, lo_mask), _mm512_and_si512(p2, lo_mask)));
    __m512i hi64 = _mm512_add_epi64(p3,
                   _mm512_add_epi64(_mm512_srli_epi64(p1, 32),
                   _mm512_add_epi64(_mm512_srli_epi64(p2, 32), _mm512_srli_epi64(mid, 32))));
    __m512i q = _mm512_srli_epi64(hi64, shift);
#if defined(__AVX512DQ__)
    __m512i qd = _mm512_mullo_epi64(q, vd);
#else
    __m512i cr = _mm512_add_epi64(_mm512_mul_epu32(_mm512_srli_epi64(q, 32), vd),
                                  _mm512_mul_epu32(q, _mm512_srli_epi64(vd, 32)));
    __m512i qd = _mm512_add_epi64(_mm512_mul_epu32(q, vd), _mm512_slli_epi64(cr, 32));
#endif
    __m512i r = _mm512_sub_epi64(h, qd);
    return _mm512_mask_sub_epi64(r, _mm512_cmp_epu64_mask(r, vd, _MM_CMPINT_GE), r, vd);
}
#elif defined(__AVX2__)
static inline __m256i fp_v32(uint32_t x) {
    int32_t bits;
    memcpy(&bits, &x, sizeof(bits));
    return _mm256_set1_epi32(bits);
}

static inline __m256i fp_vm32block(__m256i h, __m256i x) {
    x = _mm256_mullo_epi32(x, fp_v32(UINT32_C(0xcc9e2d51)));
    x = _mm256_or_si256(_mm256_slli_epi32(x, 15), _mm256_srli_epi32(x, 17));
    x = _mm256_mullo_epi32(x, fp_v32(UINT32_C(0x1b873593)));
    h = _mm256_xor_si256(h, x);
    h = _mm256_or_si256(_mm256_slli_epi32(h, 13), _mm256_srli_epi32(h, 19));
    return _mm256_add_epi32(_mm256_add_epi32(h, _mm256_slli_epi32(h, 2)), fp_v32(UINT32_C(0xe6546b64)));
}

static inline __m256i fp_hash_m32x8(const uint64_t *in, uint32_t seed) {
    __m256 a = _mm256_castsi256_ps(_mm256_loadu_si256((const __m256i *)(const void *)in));
    __m256 b = _mm256_castsi256_ps(_mm256_loadu_si256((const __m256i *)(const void *)(in + 4)));
    /* Shuffle within 128-bit halves, then restore the original ID order. */
    __m256i lo = _mm256_permute4x64_epi64(_mm256_castps_si256(_mm256_shuffle_ps(a, b, 0x88)), 0xd8);
    __m256i hi = _mm256_permute4x64_epi64(_mm256_castps_si256(_mm256_shuffle_ps(a, b, 0xdd)), 0xd8);
    __m256i h = fp_vm32block(fp_vm32block(fp_v32(seed), lo), hi);
    h = _mm256_xor_si256(h, fp_v32(8));
    h = _mm256_mullo_epi32(_mm256_xor_si256(h, _mm256_srli_epi32(h, 16)), fp_v32(UINT32_C(0x85ebca6b)));
    h = _mm256_mullo_epi32(_mm256_xor_si256(h, _mm256_srli_epi32(h, 13)), fp_v32(UINT32_C(0xc2b2ae35)));
    return _mm256_xor_si256(h, _mm256_srli_epi32(h, 16));
}

static inline __m256i fp_m32_rem(__m256i h, __m256i d, __m256i reciprocal) {
    __m256i even = _mm256_srli_epi64(_mm256_mul_epu32(h, reciprocal), 32);
    __m256i odd = _mm256_mul_epu32(_mm256_srli_epi64(h, 32), reciprocal);
    __m256i q = _mm256_blend_epi32(even, odd, 0xaa);
    __m256i r = _mm256_sub_epi32(h, _mm256_mullo_epi32(q, d));
    __m256i sign = fp_v32(UINT32_C(0x80000000));
    __m256i dm1 = _mm256_sub_epi32(d, fp_v32(1));
    __m256i ge = _mm256_cmpgt_epi32(_mm256_xor_si256(r, sign), _mm256_xor_si256(dm1, sign));
    return _mm256_sub_epi32(r, _mm256_and_si256(ge, d));
}
#endif

/* Portable scalar f64 log1p(x) for finite x >= 0, bit-identical to fp_vlog1p_pd
 * across every finite input, thread count (1T/8T/16T), and AVX-512 vs scalar build. */
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC push_options
#pragma GCC optimize ("fp-contract=off")
#endif
static inline double fp_log1p_f64(double x) {
#if defined(__clang__)
#pragma STDC FP_CONTRACT OFF
#endif
    const double one = 1.0;
    double u = one + x;
    double c = (x < one) ? (x - (u - one)) : (one - (u - x));

    /* Range reduction: u = 2^k * m with m in [sqrt(0.5), sqrt(2)], |t| <= 0.171573. */
    uint64_t ui;
    memcpy(&ui, &u, sizeof(ui));
    uint64_t adj = ui + UINT64_C(0x00095f619980c433);
    int64_t k64 = (int64_t)(adj >> 52) - INT64_C(1023);
    uint64_t mi = ui - ((uint64_t)k64 << 52);
    double m;
    memcpy(&m, &mi, sizeof(m));
    double kd = (double)(int32_t)k64;

    double t = (m - one) / (m + one);
    double s = t * t;
    double p = 1.0 / 17.0;
    p = p * s + (1.0 / 15.0);
    p = p * s + (1.0 / 13.0);
    p = p * s + (1.0 / 11.0);
    p = p * s + (1.0 / 9.0);
    p = p * s + (1.0 / 7.0);
    p = p * s + (1.0 / 5.0);
    p = p * s + (1.0 / 3.0);
    p = p * s + one;
    double logm = (t + t) * p;

    double corr = c / u;
    const double ln2_hi = 0x1.62e42fefa3800p-1;
    const double ln2_lo = 0x1.ef35793c76730p-45;
    double lo = (kd * ln2_lo + logm) + corr;
    double res = kd * ln2_hi + lo;
    return (u == one) ? x : res;
}
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC pop_options
#endif

static inline bool fp_pow2(uint64_t n) { return n != 0 && (n & (n - 1)) == 0; }
static inline uint64_t fp_bucket(uint64_t h, uint64_t n) {
    return !n ? h : fp_pow2(n) ? h & (n - 1) : h % n;
}

/* Exact invariant unsigned 64-bit modulo via 128-bit Barrett reciprocal for d in [1, INT64_MAX].
 * For non-pow2 d: 2^p < d < 2^(p+1) (p <= 62), m = floor(2^(64+p)/d) < 2^64.
 * Error h/d - h*m/2^(64+p) < 1/2^p <= 1/2, so q = floor(h*m/2^(64+p)) is at most 1 below floor(h/d). */
typedef struct {
    uint64_t d;
    uint64_t m;
    unsigned shift;
    bool pow2;
} FpFastDiv;

static inline FpFastDiv fp_fastdiv_init(uint64_t d) {
    FpFastDiv fd = {d, 0, 0, d == 0 || fp_pow2(d)};
#if defined(__SIZEOF_INT128__)
    if (!fd.pow2) {
        unsigned p = (unsigned)(63 - __builtin_clzll(d));
        fd.shift = p;
        fd.m = (uint64_t)((((unsigned __int128)1) << (64u + p)) / d);
    }
#endif
    return fd;
}

static inline uint64_t fp_fastdiv_rem(uint64_t h, FpFastDiv fd) {
    if (!fd.d) return h;
    if (fd.pow2) return h & (fd.d - 1);
#if defined(__SIZEOF_INT128__)
    uint64_t q = (uint64_t)(((unsigned __int128)h * fd.m) >> 64) >> fd.shift;
    uint64_t r = h - q * fd.d;
    if (r >= fd.d) r -= fd.d;
    return r;
#else
    return h % fd.d;
#endif
}

/* Divide work without a potentially overflowing n * tid. */
static inline size_t fp_split(size_t n, int tid, int nt) {
    size_t t = (size_t)tid, d = (size_t)nt;
    return (n / d) * t + ((n % d) * t) / d;
}

static inline void fp_run(RtState *st, size_t units, size_t grain, RtPoolTaskFn fn, void *ctx) {
    if (units <= grain) {
        fn(ctx, 0, 1);
        return;
    }
    size_t nt = units / grain + (units % grain != 0);
    if (nt > RT_POOL_MAX_THREADS) nt = RT_POOL_MAX_THREADS;
    rt_pool_run(&st->pool, (int)nt, fn, ctx);
}

static bool fp_offsets_ok(const RtSlot *offsets, int64_t len) {
    if (offsets->dtype != DT_I64 || offsets->numel == 0) return false;
    const int64_t *p = offsets->host_ptr;
    if (p[0] != 0 || p[offsets->numel - 1] != len) return false;
    for (int64_t i = 1; i < offsets->numel; ++i)
        if (p[i] < p[i - 1] || p[i] > len) return false;
    return true;
}

typedef struct {
    const uint64_t *ids[3];
    const int64_t *off;
    const uint8_t *bytes;
    uint64_t *out;
    size_t n;
    uint64_t seed, buckets;
    FpHash alg;
    int arity;
} FpHashTask;

static void fp_hash_worker(void *ctx, int tid, int nt) {
    const FpHashTask *t = ctx;
    size_t i = fp_split(t->n, tid, nt), end = fp_split(t->n, tid + 1, nt);
    FpFastDiv fd = fp_fastdiv_init(t->buckets);
    if (t->off) {
        for (; i < end; ++i) {
            size_t start = (size_t)t->off[i], len = (size_t)t->off[i + 1] - start;
            const uint8_t *ptr = (len && t->bytes) ? (t->bytes + start) : NULL;
            t->out[i] = fp_fastdiv_rem(fp_hash_bytes(t->alg, ptr, len, t->seed), fd);
        }
    } else if (t->arity > 1) {
#if defined(__AVX512F__)
        __m512i vinit = fp_v64(t->seed + FP_P5 + (uint64_t)t->arity * 8);
        if (fd.pow2) {
            __m512i mask = fp_v64(t->buckets - 1);
            for (; end - i >= 8; i += 8) {
                __m512i h = fp_vxword(vinit, _mm512_loadu_si512(t->ids[0] + i));
                h = fp_vxword(h, _mm512_loadu_si512(t->ids[1] + i));
                if (t->arity == 3) h = fp_vxword(h, _mm512_loadu_si512(t->ids[2] + i));
                _mm512_storeu_si512(t->out + i, _mm512_and_si512(fp_vxfinal(h), mask));
            }
        } else {
            __m512i vd = fp_v64(fd.d), vm = fp_v64(fd.m), vm_hi = _mm512_srli_epi64(vm, 32);
            for (; end - i >= 8; i += 8) {
                __m512i h = fp_vxword(vinit, _mm512_loadu_si512(t->ids[0] + i));
                h = fp_vxword(h, _mm512_loadu_si512(t->ids[1] + i));
                if (t->arity == 3) h = fp_vxword(h, _mm512_loadu_si512(t->ids[2] + i));
                _mm512_storeu_si512(t->out + i, fp_vfastdiv_rem8(fp_vxfinal(h), vd, vm, vm_hi, fd.shift));
            }
        }
#endif
        for (; i < end; ++i) {
            uint64_t h = t->seed + FP_P5 + (uint64_t)t->arity * 8;
            for (int j = 0; j < t->arity; ++j) h = fp_xword(h, t->ids[j][i]);
            t->out[i] = fp_fastdiv_rem(fp_xfinal(h), fd);
        }
    } else {
#if defined(__AVX512F__) || defined(__AVX2__)
        if (t->alg == FP_MUR32) {
            /* The hash is at most UINT32_MAX; buckets larger than that are
             * a no-op. Widen after masking to keep two sets of dword lanes. */
            uint32_t seed = (uint32_t)t->seed, mask = (uint32_t)(t->buckets - 1);
            bool use_mask = t->buckets > UINT32_MAX || !t->buckets || fp_pow2(t->buckets);
            uint32_t d = (uint32_t)t->buckets;
            uint32_t reciprocal = use_mask ? 0 : (uint32_t)((UINT64_C(1) << 32) / d);
#if defined(__AVX512F__)
            const size_t lanes = 16;
            __m512i vm = fp_v32(t->buckets > UINT32_MAX ? UINT32_MAX : mask);
            __m512i vd = fp_v32(d), vr = fp_v32(reciprocal);
            for (; end - i >= lanes; i += lanes) {
                __m512i h = fp_hash_m32x16(t->ids[0] + i, seed);
                h = use_mask ? _mm512_and_si512(h, vm) : fp_m32_rem(h, vd, vr);
                _mm512_storeu_si512(t->out + i, _mm512_cvtepu32_epi64(_mm512_castsi512_si256(h)));
                _mm512_storeu_si512(t->out + i + 8, _mm512_cvtepu32_epi64(_mm512_extracti64x4_epi64(h, 1)));
            }
#else
            const size_t lanes = 8;
            __m256i vm = fp_v32(t->buckets > UINT32_MAX ? UINT32_MAX : mask);
            __m256i vd = fp_v32(d), vr = fp_v32(reciprocal);
            for (; end - i >= lanes; i += lanes) {
                __m256i h = fp_hash_m32x8(t->ids[0] + i, seed);
                h = use_mask ? _mm256_and_si256(h, vm) : fp_m32_rem(h, vd, vr);
                _mm256_storeu_si256((__m256i *)(void *)(t->out + i), _mm256_cvtepu32_epi64(_mm256_castsi256_si128(h)));
                _mm256_storeu_si256((__m256i *)(void *)(t->out + i + 4), _mm256_cvtepu32_epi64(_mm256_extracti128_si256(h, 1)));
            }
#endif
        }
#endif
#if defined(__AVX512F__)
        else if (fd.pow2) {
            __m512i mask = fp_v64(t->buckets - 1);
            for (; end - i >= 8; i += 8) {
                __m512i h = fp_hash8(t->alg, t->ids[0] + i, t->seed);
                _mm512_storeu_si512(t->out + i, _mm512_and_si512(h, mask));
            }
        } else {
            __m512i vd = fp_v64(fd.d), vm = fp_v64(fd.m), vm_hi = _mm512_srli_epi64(vm, 32);
            for (; end - i >= 8; i += 8) {
                __m512i h = fp_hash8(t->alg, t->ids[0] + i, t->seed);
                _mm512_storeu_si512(t->out + i, fp_vfastdiv_rem8(h, vd, vm, vm_hi, fd.shift));
            }
        }
#endif
        for (; i < end; ++i) t->out[i] = fp_fastdiv_rem(fp_hash_id(t->alg, t->ids[0][i], t->seed), fd);
    }
}

/* The table is stored in a u64 tensor: magic, dense count, then (key, index+1)
 * entries. Zero denotes an empty entry; keys use all 64 bits. A per-slot flag
 * (RtSlot.is_vocab) distinguishes built tables from ordinary u64 tensors,
 * keeping independent in-process FFI sessions isolated without shared globals. */
#define FP_VOCAB_MAGIC UINT64_C(0x4650564f43414231)

static bool fp_table_capacity(size_t n, size_t entry_size, size_t *cap) {
    size_t need, bytes;
    if (__builtin_mul_overflow(n, (size_t)2, &need)) return false;
    size_t c = 1;
    while (c < need) {
        if (__builtin_mul_overflow(c, (size_t)2, &c)) return false;
    }
    if (__builtin_mul_overflow(c, entry_size, &bytes) || bytes > RT_MAX_SLOT_BYTES - 16) return false;
    *cap = c;
    return true;
}

static bool fp_vocab_build(RtState *st, const RtSlot *ids, const RtSlot *counts, int64_t min_count,
                           uint64_t *out, char *code, char *err, size_t errsz) {
    size_t cap, eligible = min_count <= 1 ? (size_t)ids->numel : 0;
    const int64_t *freq = counts ? counts->host_ptr : NULL;
    if (freq) {
        eligible = 0;
        for (int64_t i = 0; i < ids->numel; ++i) {
            if (freq[i] < 0) return rt_op_err(code, err, errsz, "ERR_INVALID_ARG", "negative vocab count");
            if (freq[i] >= min_count) ++eligible;
        }
    }
    if (!fp_table_capacity(eligible, 16, &cap))
        return rt_op_err(code, err, errsz, "ERR_INVALID_ARG", "vocab table exceeds slot limit");
    int slot = rt_alloc_slot(st, DT_U64, (int64_t)(2 + 2 * cap), out, err, errsz);
    if (slot < 0) return rt_op_err(code, NULL, 0, "ERR_ALLOC", "");
    uint64_t *base = st->slots[slot].host_ptr, *table = base + 2;
    const uint64_t *keys = ids->host_ptr;
    uint64_t count = 0;
    for (int64_t i = 0; i < ids->numel; ++i) {
        if ((freq ? freq[i] : 1) < min_count) continue;
        uint64_t x = keys[i];
        size_t p = (size_t)fp_mix64(x) & (cap - 1);
        while (table[2 * p + 1] && table[2 * p] != x) p = (p + 1) & (cap - 1);
        if (!table[2 * p + 1]) { table[2 * p] = x; table[2 * p + 1] = ++count; }
    }
    base[0] = FP_VOCAB_MAGIC;
    base[1] = count;
    st->slots[slot].is_vocab = true;
    return true;
}

typedef struct {
    const uint64_t *ids, *table;
    uint64_t *out;
    size_t n, cap;
    uint64_t count, seed, oov;
    atomic_bool invalid;
} FpVocabTask;

static void fp_vocab_worker(void *ctx, int tid, int nt) {
    FpVocabTask *t = ctx;
    size_t i = fp_split(t->n, tid, nt), end = fp_split(t->n, tid + 1, nt);
    const size_t mask = t->cap - 1;
    FpFastDiv fd = fp_fastdiv_init(t->oov);
#if defined(__AVX512F__)
    const __m512i vmask = fp_v64((uint64_t)mask);
    if (end - i >= 16) {
        uint64_t cur_pos[8], nxt_pos[8];
        _mm512_storeu_si512(cur_pos, _mm512_and_si512(fp_vmix64(_mm512_loadu_si512(t->ids + i)), vmask));
        for (int k = 0; k < 8; ++k) _mm_prefetch((const char *)(t->table + 2 * (size_t)cur_pos[k]), _MM_HINT_T0);
        for (; i + 16 <= end; i += 8) {
            _mm512_storeu_si512(nxt_pos, _mm512_and_si512(fp_vmix64(_mm512_loadu_si512(t->ids + i + 8)), vmask));
            for (int k = 0; k < 8; ++k) _mm_prefetch((const char *)(t->table + 2 * (size_t)nxt_pos[k]), _MM_HINT_T0);
            for (int k = 0; k < 8; ++k) {
                uint64_t x = t->ids[i + (size_t)k], y = 0;
                size_t p = (size_t)cur_pos[k], probes = 0;
                do {
                    y = t->table[2 * p + 1];
                    if (y > t->count) break;
                    if (!y || t->table[2 * p] == x) break;
                    p = (p + 1) & mask;
                } while (++probes < t->cap);
                if (y > t->count || probes == t->cap) {
                    atomic_store_explicit(&t->invalid, true, memory_order_relaxed);
                    return;
                }
                t->out[i + (size_t)k] = y ? y - 1 : t->count + fp_fastdiv_rem(fp_hash_id(FP_XXH64, x, t->seed), fd);
            }
            memcpy(cur_pos, nxt_pos, sizeof(cur_pos));
        }
        for (int k = 0; k < 8; ++k) {
            uint64_t x = t->ids[i + (size_t)k], y = 0;
            size_t p = (size_t)cur_pos[k], probes = 0;
            do {
                y = t->table[2 * p + 1];
                if (y > t->count) break;
                if (!y || t->table[2 * p] == x) break;
                p = (p + 1) & mask;
            } while (++probes < t->cap);
            if (y > t->count || probes == t->cap) {
                atomic_store_explicit(&t->invalid, true, memory_order_relaxed);
                return;
            }
            t->out[i + (size_t)k] = y ? y - 1 : t->count + fp_fastdiv_rem(fp_hash_id(FP_XXH64, x, t->seed), fd);
        }
        i += 8;
    }
#endif
    for (; i < end; ++i) {
        uint64_t x = t->ids[i], y = 0;
        size_t p = (size_t)fp_mix64(x) & mask, probes = 0;
        do {
            y = t->table[2 * p + 1];
            if (y > t->count) break;
            if (!y || t->table[2 * p] == x) break;
            p = (p + 1) & mask;
        } while (++probes < t->cap);
        if (y > t->count || probes == t->cap) {
            atomic_store_explicit(&t->invalid, true, memory_order_relaxed);
            return;
        }
        t->out[i] = y ? y - 1 : t->count + fp_fastdiv_rem(fp_hash_id(FP_XXH64, x, t->seed), fd);
    }
}

/* Fixed 4096-row Welford chunks plus an ascending Chan merge make stats
 * independent of pool size, even outside deterministic mode. Nonfinite values
 * are excluded. Empty stats have count/mean/M2 0 and min/max NaN. */
#define FP_STATS_CHUNK 4096

typedef struct { uint64_t count; double mean, m2, min, max; } FpStats;
typedef struct { const float *in; FpStats *chunks; size_t n, nchunks; } FpStatsTask;

#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC push_options
#pragma GCC optimize ("fp-contract=off")
#endif
static void fp_stats_worker(void *ctx, int tid, int nt) {
#if defined(__clang__)
#pragma STDC FP_CONTRACT OFF
#endif
    const FpStatsTask *t = ctx;
    for (size_t c = (size_t)tid; c < t->nchunks; c += (size_t)nt) {
        FpStats s = {0, 0, 0, INFINITY, -INFINITY};
        size_t begin = c * FP_STATS_CHUNK, end = t->n - begin;
        if (end > FP_STATS_CHUNK) end = FP_STATS_CHUNK;
        for (size_t i = 0; i < end; ++i) {
            double x = t->in[begin + i];
            if (!isfinite(x)) continue;
            double delta = x - s.mean;
            s.mean += delta / (double)++s.count;
            s.m2 += delta * (x - s.mean);
            if (x < s.min) s.min = x;
            if (x > s.max) s.max = x;
        }
        t->chunks[c] = s;
    }
}

static bool fp_stats(RtState *st, const RtSlot *in, uint64_t *out, char *code, char *err, size_t errsz) {
#if defined(__clang__)
#pragma STDC FP_CONTRACT OFF
#endif
    size_t n = (size_t)in->numel, nc = (n + FP_STATS_CHUNK - 1) / FP_STATS_CHUNK;
    FpStats *chunks = nc ? calloc(nc, sizeof(*chunks)) : NULL;
    if (nc && !chunks) return rt_op_err(code, err, errsz, "ERR_ALLOC", "stats scratch allocation failed");
    FpStatsTask task = {in->host_ptr, chunks, n, nc};
    fp_run(st, nc, 1, fp_stats_worker, &task);
    FpStats s = {0, 0, 0, NAN, NAN};
    for (size_t i = 0; i < nc; ++i) {
        FpStats b = chunks[i];
        if (!b.count) continue;
        if (!s.count) { s = b; continue; }
        uint64_t count = s.count + b.count;
        double d = b.mean - s.mean, w = (double)b.count / (double)count;
        s.mean += d * w;
        s.m2 += b.m2 + d * d * (double)s.count * w;
        s.count = count;
        if (b.min < s.min) s.min = b.min;
        if (b.max > s.max) s.max = b.max;
    }
    free(chunks);
    int slot = rt_alloc_slot_ex(st, DT_F64, 5, false, out, err, errsz);
    if (slot < 0) return rt_op_err(code, NULL, 0, "ERR_ALLOC", "");
    double vals[5] = {(double)s.count, s.mean, s.m2, s.min, s.max};
    memcpy(st->slots[slot].host_ptr, vals, sizeof(vals));
    return true;
}
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC pop_options
#endif

/* Per-column config: fill, lo, hi, log flag, norm mode, a, b, epsilon.
 * Mode 1: a=mean, b=std. Mode 2: a=min, b=max. Clip then log1p(max(x,0)). */
#define FP_DENSE_MAX_COLS 60

typedef struct { double fill, lo, hi, center, denom; bool log, norm; } FpDenseCol;
typedef struct {
    const float *in[FP_DENSE_MAX_COLS];
    FpDenseCol cfg[FP_DENSE_MAX_COLS];
    float *out;
    size_t n, cols;
    atomic_bool invalid;
} FpDenseTask;

#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC push_options
#pragma GCC optimize ("fp-contract=off")
#endif
static void fp_dense_worker(void *ctx, int tid, int nt) {
#if defined(__clang__)
#pragma STDC FP_CONTRACT OFF
#endif
    FpDenseTask *t = ctx;
    size_t begin = fp_split(t->n, tid, nt), end = fp_split(t->n, tid + 1, nt);
    const size_t cols = t->cols;
#if defined(__AVX512F__)
    enum { DBLK = 64 };
    _Alignas(64) float colbuf[FP_DENSE_MAX_COLS][DBLK];
    const __m512d vzero = _mm512_setzero_pd();
    const __m512d vflt_max = _mm512_set1_pd((double)FLT_MAX);
    const __m512d vflt_neg = _mm512_set1_pd(-(double)FLT_MAX);
    const __m512i vabs_mask = _mm512_set1_epi64(INT64_C(0x7fffffffffffffff));
    const __m512i vinf_bits = _mm512_set1_epi64(INT64_C(0x7ff0000000000000));
    for (size_t i0 = begin; i0 < end; i0 += DBLK) {
        size_t cnt = end - i0;
        if (cnt > DBLK) cnt = DBLK;
        size_t full8 = cnt & ~(size_t)7;
        for (size_t j = 0; j < cols; ++j) {
            const FpDenseCol c = t->cfg[j];
            const float *src = t->in[j] + i0;
            float *dst = colbuf[j];
            const __m512d vfill = _mm512_set1_pd(c.fill);
            const __m512d vlo = _mm512_set1_pd(c.lo);
            const __m512d vhi = _mm512_set1_pd(c.hi);
            const __m512d vcen = _mm512_set1_pd(c.center);
            const __m512d vden = _mm512_set1_pd(c.denom);
            for (size_t r = 0; r < full8; r += 8) {
                __m512d x = _mm512_cvtps_pd(_mm256_loadu_ps(src + r));
                /* Bitmask exponent test: avoids (+/-Inf - +/-Inf) FE_INVALID trap. */
                __mmask8 fin = _mm512_cmplt_epu64_mask(
                    _mm512_and_si512(_mm512_castpd_si512(x), vabs_mask), vinf_bits);
                x = _mm512_mask_mov_pd(vfill, fin, x);
                x = _mm512_mask_mov_pd(x, _mm512_cmp_pd_mask(x, vlo, _CMP_LT_OQ), vlo);
                x = _mm512_mask_mov_pd(x, _mm512_cmp_pd_mask(x, vhi, _CMP_GT_OQ), vhi);
                if (c.log) {
                    __m512d xpos = _mm512_mask_mov_pd(vzero, _mm512_cmp_pd_mask(x, vzero, _CMP_GT_OQ), x);
                    x = fp_vlog1p_pd(xpos);
                }
                if (c.norm) {
                    x = _mm512_div_pd(_mm512_sub_pd(x, vcen), vden);
                }
                __mmask8 ok = (__mmask8)(_mm512_cmp_pd_mask(x, vflt_neg, _CMP_GE_OQ) &
                                         _mm512_cmp_pd_mask(x, vflt_max, _CMP_LE_OQ));
                if (__builtin_expect(ok != 0xFFu, 0)) {
                    atomic_store_explicit(&t->invalid, true, memory_order_relaxed);
                    return;
                }
                _mm256_store_ps(dst + r, _mm512_cvtpd_ps(x));
            }
            for (size_t r = full8; r < cnt; ++r) {
                double x = src[r];
                if (!isfinite(x)) x = c.fill;
                if (x < c.lo) x = c.lo;
                if (x > c.hi) x = c.hi;
                if (c.log) x = fp_log1p_f64(x > 0.0 ? x : 0.0);
                if (c.norm) x = (x - c.center) / c.denom;
                if (!isfinite(x) || x > FLT_MAX || x < -FLT_MAX) {
                    atomic_store_explicit(&t->invalid, true, memory_order_relaxed);
                    return;
                }
                dst[r] = (float)x;
            }
        }
        /* Transpose colbuf[cols][cnt] -> t->out[(i0+r)*cols + j]. */
        float *out_base = t->out + i0 * cols;
        if (cols == 1) {
            memcpy(out_base, colbuf[0], cnt * sizeof(float));
        } else {
            size_t r = 0;
            for (; r + 4 <= cnt; r += 4) {
                float *o0 = out_base + r * cols;
                float *o1 = o0 + cols, *o2 = o1 + cols, *o3 = o2 + cols;
                size_t j = 0;
                for (; j + 4 <= cols; j += 4) {
                    __m128 a = _mm_load_ps(colbuf[j + 0] + r);
                    __m128 b = _mm_load_ps(colbuf[j + 1] + r);
                    __m128 c = _mm_load_ps(colbuf[j + 2] + r);
                    __m128 d = _mm_load_ps(colbuf[j + 3] + r);
                    _MM_TRANSPOSE4_PS(a, b, c, d);
                    _mm_storeu_ps(o0 + j, a);
                    _mm_storeu_ps(o1 + j, b);
                    _mm_storeu_ps(o2 + j, c);
                    _mm_storeu_ps(o3 + j, d);
                }
                for (; j < cols; ++j) {
                    o0[j] = colbuf[j][r + 0];
                    o1[j] = colbuf[j][r + 1];
                    o2[j] = colbuf[j][r + 2];
                    o3[j] = colbuf[j][r + 3];
                }
            }
            for (; r < cnt; ++r) {
                float *orow = out_base + r * cols;
                for (size_t j = 0; j < cols; ++j) orow[j] = colbuf[j][r];
            }
        }
    }
#else
    for (size_t i = begin; i < end; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            FpDenseCol c = t->cfg[j];
            double x = t->in[j][i];
            if (!isfinite(x)) x = c.fill;
            if (x < c.lo) x = c.lo;
            if (x > c.hi) x = c.hi;
            if (c.log) x = fp_log1p_f64(x > 0.0 ? x : 0.0);
            if (c.norm) x = (x - c.center) / c.denom;
            if (!isfinite(x) || x > FLT_MAX || x < -FLT_MAX) {
                atomic_store_explicit(&t->invalid, true, memory_order_relaxed);
                return;
            }
            t->out[i * cols + j] = (float)x;
        }
    }
#endif
}
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC pop_options
#endif

static int fp_cmp_float(const void *a, const void *b) {
    float x = *(const float *)a, y = *(const float *)b;
    return (x > y) - (x < y);
}

/* Interior edges at sorted[floor(i*n/k)] for i=1..k-1, skipping repeated
 * edges. Sample selection is left to the caller. Nonfinite samples are ignored. */
static bool fp_quantiles(RtState *st, const RtSlot *in, uint64_t k, uint64_t *out,
                         char *code, char *err, size_t errsz) {
    const float *p = in->host_ptr;
    float *tmp = in->numel ? malloc(in->nbytes) : NULL;
    if (in->numel && !tmp) return rt_op_err(code, err, errsz, "ERR_ALLOC", "quantile scratch allocation failed");
    size_t n = 0, m = 0;
    for (int64_t i = 0; i < in->numel; ++i) if (isfinite(p[i])) tmp[n++] = p[i] == 0 ? 0.0f : p[i];
    if (n) {
        qsort(tmp, n, sizeof(*tmp), fp_cmp_float);
        /* Quotient/remainder decomposition avoids widening i*n. k <= INT32_MAX. */
        if (k > n) {
            /* All sample ranks are represented when k exceeds n. */
            for (size_t i = 0; i < n; ++i)
                if (m == 0 || tmp[i] != tmp[m - 1]) tmp[m++] = tmp[i];
        } else {
            for (uint64_t i = 1; i < k; ++i) {
                size_t rank = (size_t)(i * (n / k) + (i * (n % k)) / k);
                if (m == 0 || tmp[rank] != tmp[m - 1]) tmp[m++] = tmp[rank];
            }
        }
    }
    int slot = rt_alloc_slot_ex(st, DT_F32, (int64_t)m, false, out, err, errsz);
    if (slot >= 0 && m) memcpy(st->slots[slot].host_ptr, tmp, m * sizeof(*tmp));
    free(tmp);
    return slot >= 0 || rt_op_err(code, NULL, 0, "ERR_ALLOC", "");
}

/* Slice first, then optionally deduplicate the retained IDs in encounter order.
 * LIST_SLICE returns one packed i64 tensor, [offsets (B+1), values]. */
typedef struct { uint64_t key; size_t stamp; } FpSeen;

static inline size_t fp_slice_dedup_small(const uint64_t *src, size_t len, uint64_t *dst) {
    size_t u = 0;
    for (size_t j = 0; j < len; ++j) {
        uint64_t x = src[j];
        bool dup = false;
        for (size_t k = 0; k < u; ++k) {
            if (dst[k] == x) { dup = true; break; }
        }
        if (!dup) dst[u++] = x;
    }
    return u;
}

typedef struct {
    const int64_t *o;
    const uint64_t *v;
    uint64_t *packed;
    size_t rows, limit;
    bool last;
} FpSliceCopyTask;

static void fp_slice_copy_worker(void *ctx, int tid, int nt) {
    const FpSliceCopyTask *t = ctx;
    size_t begin = fp_split(t->rows, tid, nt), end = fp_split(t->rows, tid + 1, nt);
    uint64_t *dst = t->packed + t->rows + 1;
    for (size_t i = begin; i < end; ++i) {
        size_t s = (size_t)t->o[i], e = (size_t)t->o[i + 1], len = e - s;
        if (len > t->limit) { len = t->limit; if (t->last) s = e - len; }
        if (len) memcpy(dst + t->packed[i], t->v + s, len * sizeof(uint64_t));
    }
}

typedef struct {
    const int64_t *o;
    const uint64_t *v;
    uint8_t *small_lens;
    uint64_t *out_packed;
    size_t rows, limit;
    size_t chunk_used[RT_POOL_MAX_THREADS];
    size_t chunk_dst[RT_POOL_MAX_THREADS];
    bool last;
} FpSliceSmallTask;

static void fp_slice_small_count_worker(void *ctx, int tid, int nt) {
    FpSliceSmallTask *t = ctx;
    size_t begin = fp_split(t->rows, tid, nt), end = fp_split(t->rows, tid + 1, nt);
    uint64_t tmp[16];
    size_t used = 0;
    for (size_t i = begin; i < end; ++i) {
        size_t s = (size_t)t->o[i], e = (size_t)t->o[i + 1], len = e - s;
        if (len > t->limit) { len = t->limit; if (t->last) s = e - len; }
        size_t u = (len <= 1) ? len : fp_slice_dedup_small(t->v + s, len, tmp);
        t->small_lens[i] = (uint8_t)u;
        used += u;
    }
    t->chunk_used[tid] = used;
}

static void fp_slice_small_write_worker(void *ctx, int tid, int nt) {
    const FpSliceSmallTask *t = ctx;
    size_t begin = fp_split(t->rows, tid, nt), end = fp_split(t->rows, tid + 1, nt);
    size_t off = t->chunk_dst[tid];
    uint64_t *out_off = t->out_packed;
    uint64_t *out_vals = t->out_packed + t->rows + 1;
    for (size_t i = begin; i < end; ++i) {
        size_t s = (size_t)t->o[i], e = (size_t)t->o[i + 1], len = e - s;
        if (len > t->limit) { len = t->limit; if (t->last) s = e - len; }
        size_t u = t->small_lens[i];
        if (u == len) {
            for (size_t j = 0; j < len; ++j) out_vals[off + j] = t->v[s + j];
        } else {
            fp_slice_dedup_small(t->v + s, len, out_vals + off);
        }
        off += u;
        out_off[i + 1] = off;
    }
}

typedef struct {
    const int64_t *o;
    const uint64_t *v;
    uint64_t *scratch_vals;
    uint64_t *row_lens;
    uint64_t *out_packed;
    size_t rows, limit, cap, maxspan;
    size_t up_off[RT_POOL_MAX_THREADS + 1];
    size_t chunk_used[RT_POOL_MAX_THREADS];
    size_t chunk_dst[RT_POOL_MAX_THREADS];
    bool last;
    atomic_bool oom;
} FpSliceDedupTask;

static void fp_slice_dedup_worker(void *ctx, int tid, int nt) {
    FpSliceDedupTask *t = ctx;
    size_t begin = fp_split(t->rows, tid, nt), end = fp_split(t->rows, tid + 1, nt);
    FpSeen *seen = NULL;
    if (t->maxspan > 16) {
        seen = calloc(t->cap, sizeof(*seen));
        if (!seen) {
            atomic_store_explicit(&t->oom, true, memory_order_relaxed);
            return;
        }
    }
    uint64_t *dst = t->scratch_vals + t->up_off[tid];
    size_t used = 0;
    const size_t mask = t->cap ? (t->cap - 1) : 0;
    for (size_t i = begin; i < end; ++i) {
        size_t s = (size_t)t->o[i], e = (size_t)t->o[i + 1], len = e - s;
        if (len > t->limit) { len = t->limit; if (t->last) s = e - len; }
        size_t u = 0;
        if (len <= 1) {
            if (len) dst[used] = t->v[s];
            u = len;
        } else if (len <= 16) {
            u = fp_slice_dedup_small(t->v + s, len, dst + used);
        } else {
            size_t stamp = (i - begin) + 1;
            for (size_t j = 0; j < len; ++j) {
                uint64_t x = t->v[s + j];
                size_t p = (size_t)fp_mix64(x) & mask;
                while (seen[p].stamp == stamp && seen[p].key != x) p = (p + 1) & mask;
                if (seen[p].stamp == stamp) continue;
                seen[p] = (FpSeen){x, stamp};
                dst[used + u++] = x;
            }
        }
        used += u;
        t->row_lens[i] = u;
    }
    t->chunk_used[tid] = used;
    free(seen);
}

static void fp_slice_pack_worker(void *ctx, int tid, int nt) {
    const FpSliceDedupTask *t = ctx;
    size_t begin = fp_split(t->rows, tid, nt), end = fp_split(t->rows, tid + 1, nt);
    size_t off = t->chunk_dst[tid];
    uint64_t *out_off = t->out_packed;
    for (size_t i = begin; i < end; ++i) {
        off += (size_t)t->row_lens[i];
        out_off[i + 1] = off;
    }
    size_t nvals = t->chunk_used[tid];
    if (nvals) {
        memcpy(t->out_packed + t->rows + 1 + t->chunk_dst[tid],
               t->scratch_vals + t->up_off[tid],
               nvals * sizeof(uint64_t));
    }
}

static bool fp_list_slice(RtState *st, const RtSlot *vals, const RtSlot *off, size_t limit,
                           bool last, bool unique, uint64_t *out, char *code, char *err, size_t errsz) {
    const int64_t *o = off->host_ptr;
    const uint64_t *v = vals->host_ptr;
    size_t rows = (size_t)off->numel - 1, total = 0, maxspan = 0, cap = 0;
    for (size_t i = 0; i < rows; ++i) {
        size_t len = (size_t)(o[i + 1] - o[i]);
        if (len > limit) len = limit;
        total += len; /* bounded by validated final CSR offset */
        if (len > maxspan) maxspan = len;
    }
    size_t cells = rows + 1 + total, bytes;
    if (__builtin_mul_overflow(cells, sizeof(uint64_t), &bytes) || bytes > RT_MAX_SLOT_BYTES ||
        (unique && maxspan > 16 && !fp_table_capacity(maxspan, sizeof(FpSeen), &cap)))
        return rt_op_err(code, err, errsz, "ERR_INVALID_ARG", "slice exceeds slot limit");

    bool need_dedup = unique && maxspan > 1;
    if (!need_dedup) {
        int slot = rt_alloc_slot_ex(st, DT_I64, (int64_t)cells, false, out, err, errsz);
        if (slot < 0) return rt_op_err(code, NULL, 0, "ERR_ALLOC", "");
        uint64_t *packed = st->slots[slot].host_ptr;
        packed[0] = 0;
        size_t acc = 0;
        for (size_t i = 0; i < rows; ++i) {
            size_t len = (size_t)(o[i + 1] - o[i]);
            if (len > limit) len = limit;
            acc += len;
            packed[i + 1] = acc;
        }
        if (total > 0) {
            FpSliceCopyTask task = {o, v, packed, rows, limit, last};
            if (rows >= 4096) fp_run(st, rows, 4096, fp_slice_copy_worker, &task);
            else fp_slice_copy_worker(&task, 0, 1);
        }
        return true;
    }

    /* Fast zero-scratch-values two-pass path when maxspan <= 16: avoids allocating
     * and faulting a huge value scratch buffer (only 1 byte/row for row lengths). */
    if (maxspan <= 16 && rows >= 1024) {
        uint8_t *small_lens = malloc(rows);
        if (!small_lens) return rt_op_err(code, err, errsz, "ERR_ALLOC", "slice scratch allocation failed");
        int snt = 1;
        if (rows >= 4096) {
            if (!st->pool.initialized) rt_pool_init(&st->pool);
            size_t want = rows / 4096 + (rows % 4096 != 0);
            if (want > (size_t)st->pool.nthreads) want = (size_t)st->pool.nthreads;
            if (want > RT_POOL_MAX_THREADS) want = RT_POOL_MAX_THREADS;
            snt = (int)want;
        }
        FpSliceSmallTask stask = {0};
        stask.o = o; stask.v = v; stask.small_lens = small_lens;
        stask.rows = rows; stask.limit = limit; stask.last = last;
        if (snt > 1) rt_pool_run(&st->pool, snt, fp_slice_small_count_worker, &stask);
        else fp_slice_small_count_worker(&stask, 0, 1);
        size_t total_used = 0;
        for (int t = 0; t < snt; ++t) {
            stask.chunk_dst[t] = total_used;
            total_used += stask.chunk_used[t];
        }
        int slot = rt_alloc_slot_ex(st, DT_I64, (int64_t)(rows + 1 + total_used), false, out, err, errsz);
        if (slot >= 0) {
            stask.out_packed = st->slots[slot].host_ptr;
            stask.out_packed[0] = 0;
            if (snt > 1) rt_pool_run(&st->pool, snt, fp_slice_small_write_worker, &stask);
            else fp_slice_small_write_worker(&stask, 0, 1);
        }
        free(small_lens);
        return slot >= 0 || rt_op_err(code, NULL, 0, "ERR_ALLOC", "");
    }

    /* Determine thread count for parallel dedup (cap memory if large hash tables needed). */
    int nt = 1;
    if (rows >= 4096) {
        if (!st->pool.initialized) rt_pool_init(&st->pool);
        size_t want = rows / 4096 + (rows % 4096 != 0);
        if (want > (size_t)st->pool.nthreads) want = (size_t)st->pool.nthreads;
        if (want > RT_POOL_MAX_THREADS) want = RT_POOL_MAX_THREADS;
        if (maxspan > 16 && want * cap * sizeof(FpSeen) > 16u * 1024u * 1024u) want = 1;
        nt = (int)want;
    }

    if (nt > 1) {
        uint64_t *scratch_vals = total ? malloc(total * sizeof(uint64_t)) : NULL;
        uint64_t *row_lens = malloc(rows * sizeof(uint64_t));
        if ((total && !scratch_vals) || !row_lens) {
            free(scratch_vals);
            free(row_lens);
            return rt_op_err(code, err, errsz, "ERR_ALLOC", "slice scratch allocation failed");
        }
        FpSliceDedupTask task = {0};
        task.o = o; task.v = v;
        task.scratch_vals = scratch_vals;
        task.row_lens = row_lens;
        task.rows = rows; task.limit = limit; task.cap = cap; task.maxspan = maxspan;
        task.last = last;
        atomic_init(&task.oom, false);
        size_t acc = 0;
        for (int t = 0; t < nt; ++t) {
            task.up_off[t] = acc;
            size_t r0 = fp_split(rows, t, nt), r1 = fp_split(rows, t + 1, nt);
            for (size_t i = r0; i < r1; ++i) {
                size_t len = (size_t)(o[i + 1] - o[i]);
                if (len > limit) len = limit;
                acc += len;
            }
        }
        task.up_off[nt] = acc;
        rt_pool_run(&st->pool, nt, fp_slice_dedup_worker, &task);
        if (atomic_load_explicit(&task.oom, memory_order_relaxed)) {
            free(scratch_vals);
            free(row_lens);
            return rt_op_err(code, err, errsz, "ERR_ALLOC", "slice set allocation failed");
        }
        size_t total_used = 0;
        for (int t = 0; t < nt; ++t) {
            task.chunk_dst[t] = total_used;
            total_used += task.chunk_used[t];
        }
        int slot = rt_alloc_slot_ex(st, DT_I64, (int64_t)(rows + 1 + total_used), false, out, err, errsz);
        if (slot >= 0) {
            task.out_packed = st->slots[slot].host_ptr;
            task.out_packed[0] = 0;
            rt_pool_run(&st->pool, nt, fp_slice_pack_worker, &task);
        }
        free(scratch_vals);
        free(row_lens);
        return slot >= 0 || rt_op_err(code, NULL, 0, "ERR_ALLOC", "");
    }

    FpSeen *seen = maxspan > 16 ? calloc(cap, sizeof(*seen)) : NULL;
    if (maxspan > 16 && !seen) return rt_op_err(code, err, errsz, "ERR_ALLOC", "slice set allocation failed");
    uint64_t *packed = malloc(bytes);
    if (!packed) {
        snprintf(err, errsz, "slice scratch allocation failed");
        free(seen);
        return rt_op_err(code, NULL, 0, "ERR_ALLOC", "");
    }
    size_t used = 0;
    packed[0] = 0;
    uint64_t *dst = packed + rows + 1;
    for (size_t i = 0; i < rows; ++i) {
        size_t begin = (size_t)o[i], end = (size_t)o[i + 1];
        size_t len = end - begin;
        if (len > limit) { len = limit; if (last) begin = end - len; }
        if (len <= 1) {
            if (len) dst[used++] = v[begin];
        } else if (len <= 16) {
            used += fp_slice_dedup_small(v + begin, len, dst + used);
        } else {
            for (size_t j = 0; j < len; ++j) {
                uint64_t x = v[begin + j];
                size_t p = (size_t)fp_mix64(x) & (cap - 1);
                while (seen[p].stamp == i + 1 && seen[p].key != x) p = (p + 1) & (cap - 1);
                if (seen[p].stamp == i + 1) continue;
                seen[p] = (FpSeen){x, i + 1};
                dst[used++] = x;
            }
        }
        packed[i + 1] = used;
    }
    cells = rows + 1 + used;
    int slot = rt_alloc_slot_ex(st, DT_I64, (int64_t)cells, false, out, err, errsz);
    if (slot >= 0) memcpy(st->slots[slot].host_ptr, packed, cells * sizeof(*packed));
    free(packed);
    free(seen);
    return slot >= 0 || rt_op_err(code, NULL, 0, "ERR_ALLOC", "");
}

static bool fp_verb(const char *v) {
    return strcmp(v, "HASH_IDS") == 0 || strcmp(v, "HASH_BYTES") == 0 ||
           strcmp(v, "HASH_BUCKET") == 0 || strcmp(v, "HASHED_CROSS") == 0 ||
           strcmp(v, "VOCAB_BUILD") == 0 || strcmp(v, "VOCAB_REMAP") == 0 ||
           strcmp(v, "DENSE_TRANSFORM") == 0 || strcmp(v, "DENSE_STATS") == 0 ||
           strcmp(v, "QUANTILE_BOUNDARIES") == 0 || strcmp(v, "LIST_SLICE") == 0 ||
           strcmp(v, "LOAD_FEATURE") == 0;
}

typedef struct {
    RtState *st;
    bool batch;
    const uint64_t *regs;
    int cur;
    uint64_t *out;
    char *code, *err;
    size_t errsz;
} FpRpc;

static RtSlot *fp_ref(const FpRpc *r, const char *tok) {
    uint64_t h;
    if (!resolve_ref(r->st, tok, r->batch, r->regs, r->cur, &h, r->code, r->err, r->errsz)) return NULL;
    RtSlot *s = rt_lookup_handle(r->st, h);
    if (!s) rt_op_err(r->code, r->err, r->errsz, "ERR_STALE_HANDLE", "stale feature buffer");
    return s;
}

static int fp_alloc(const FpRpc *r, RtDtype dt, int64_t n) {
    int slot = rt_alloc_slot_ex(r->st, dt, n, false, r->out, r->err, r->errsz);
    if (slot < 0) strcpy(r->code, "ERR_ALLOC");
    return slot;
}

static inline int rt_hex_nibble(char c);

/* Small host operands are ordinary batch registers, so last-use recycling and
 * rollback cover them exactly like intermediate compute results. */
static bool fp_load_feature(const FpRpc *r, char **s, int nt) {
    RtDtype dt;
    int64_t n;
    if (!r->batch || nt < 3 || nt > 4 || !rt_parse_dtype(s[1], &dt) ||
        (dt != DT_F32 && dt != DT_F64 && dt != DT_I64 && dt != DT_U8) ||
        !rt_parse_i64(s[2], &n) || n < 0 || n > 4096 / (int64_t)rt_dtype_size(dt))
        return rt_op_err(r->code, r->err, r->errsz, "ERR_PARSE", "invalid batch feature payload header");
    size_t bytes = (size_t)n * rt_dtype_size(dt);
    if ((bytes == 0 && nt != 3) || (bytes != 0 && (nt != 4 || strlen(s[3]) != 2 * bytes)))
        return rt_op_err(r->code, r->err, r->errsz, "ERR_PARSE", "invalid batch feature payload length");
    int slot = fp_alloc(r, dt, n);
    if (slot < 0) return false;
    uint8_t *dst = r->st->slots[slot].host_ptr;
    for (size_t i = 0; i < bytes; ++i) {
        int hi = rt_hex_nibble(s[3][2 * i]), lo = rt_hex_nibble(s[3][2 * i + 1]);
        if (hi < 0 || lo < 0) {
            rt_free_slot_idx(r->st, slot);
            *r->out = 0;
            return rt_op_err(r->code, r->err, r->errsz, "ERR_PARSE", "invalid batch feature payload byte");
        }
        dst[i] = (uint8_t)((hi << 4) | lo);
    }
    return true;
}

static bool fp_hash_parse(const char *s, const char *seed, FpHash *alg, uint64_t *out_seed) {
    if (strcmp(s, "murmur32") == 0) *alg = FP_MUR32;
    else if (strcmp(s, "murmur128") == 0) *alg = FP_MUR128;
    else if (strcmp(s, "xxh64") == 0) *alg = FP_XXH64;
    else return false;
    return rt_parse_u64(seed, out_seed) && (*alg == FP_XXH64 || *out_seed <= UINT32_MAX);
}

/* HASH_IDS alg seed ids; HASH_BYTES alg seed offsets bytes;
 * HASH_BUCKET alg seed buckets ids|offsets bytes; HASHED_CROSS seed buckets a b [c]. */
static bool fp_exec_hash(const FpRpc *r, char **s, int nt) {
    FpHashTask t = {0};
    bool bucket = strcmp(s[0], "HASH_BUCKET") == 0;
    bool cross = strcmp(s[0], "HASHED_CROSS") == 0;
    if (cross) {
        if ((nt != 5 && nt != 6) || !rt_parse_u64(s[1], &t.seed) || !rt_parse_u64(s[2], &t.buckets)) goto parse;
        if (!t.buckets || t.buckets > INT64_MAX) goto invalid;
        t.arity = nt - 3;
        for (int i = 0; i < t.arity; ++i) {
            RtSlot *col = fp_ref(r, s[3 + i]);
            if (!col) return false;
            if (col->dtype != DT_I64 || (i && t.n != (size_t)col->numel)) goto invalid;
            t.n = (size_t)col->numel;
            t.ids[i] = col->host_ptr;
        }
    } else {
        int first = bucket ? 4 : 3;
        bool strings = bucket ? nt == 6 : strcmp(s[0], "HASH_BYTES") == 0;
        if (nt != first + 1 + strings || !fp_hash_parse(s[1], s[2], &t.alg, &t.seed) ||
            (bucket && !rt_parse_u64(s[3], &t.buckets))) goto parse;
        if (bucket && (!t.buckets || t.buckets > INT64_MAX)) goto invalid;
        RtSlot *a = fp_ref(r, s[first]);
        if (!a) return false;
        if (strings) {
            RtSlot *b = fp_ref(r, s[first + 1]);
            if (!b) return false;
            if (b->dtype != DT_U8 || !fp_offsets_ok(a, b->numel)) goto invalid;
            t.n = (size_t)a->numel - 1;
            t.off = a->host_ptr;
            t.bytes = b->host_ptr;
        } else {
            if (a->dtype != DT_I64) goto invalid;
            t.n = (size_t)a->numel;
            t.ids[0] = a->host_ptr;
        }
    }
    int slot = fp_alloc(r, t.buckets ? DT_I64 : DT_U64, (int64_t)t.n);
    if (slot < 0) return false;
    t.out = r->st->slots[slot].host_ptr;
    fp_run(r->st, t.n, 4096, fp_hash_worker, &t);
    return true;
parse:
    return rt_op_err(r->code, r->err, r->errsz, "ERR_PARSE", "invalid hash arguments or seed");
invalid:
    return rt_op_err(r->code, r->err, r->errsz, "ERR_INVALID_ARG", "invalid hash dtype, offsets, shape or buckets");
}

static bool fp_exec(const FpRpc *r, char **s, int nt) {
    RtState *st = r->st;
    if (st->is_cuda) return rt_op_err(r->code, r->err, r->errsz, "ERR_INVALID_ARG", "feature preprocessing requires CPU backend");
    if (strncmp(s[0], "HASH", 4) == 0) return fp_exec_hash(r, s, nt);
    if (strcmp(s[0], "LOAD_FEATURE") == 0) return fp_load_feature(r, s, nt);
    if (strcmp(s[0], "DENSE_TRANSFORM") == 0) {
        if (nt < 3 || nt - 2 > FP_DENSE_MAX_COLS) goto parse;
        RtSlot *cfg = fp_ref(r, s[1]);
        if (!cfg) return false;
        if (cfg->dtype != DT_F64 || cfg->numel != (nt - 2) * 8) goto invalid;
        const double *d = cfg->host_ptr;
        FpDenseTask t = {.cols = (size_t)(nt - 2), .invalid = ATOMIC_VAR_INIT(false)};
        for (size_t i = 0; i < t.cols; ++i, d += 8) {
            RtSlot *a = fp_ref(r, s[i + 2]);
            if (!a) return false;
            if (a->dtype != DT_F32 || (i && t.n != (size_t)a->numel)) goto invalid;
            t.n = (size_t)a->numel;
            t.in[i] = a->host_ptr;
            for (size_t j = 0; j < 8; ++j) if (!isfinite(d[j])) goto invalid;
            if (d[1] > d[2] || (d[3] != 0 && d[3] != 1) || (d[4] != 0 && d[4] != 1 && d[4] != 2) ||
                d[7] <= 0 || (d[4] == 1 && d[6] < 0) || (d[4] == 2 && d[6] < d[5])) goto invalid;
            double scale = d[4] == 2 ? d[6] - d[5] : d[6];
            if (!isfinite(scale)) goto invalid;
            t.cfg[i] = (FpDenseCol){d[0], d[1], d[2], d[5], scale < d[7] ? d[7] : scale, d[3] != 0, d[4] != 0};
        }
        int64_t cells;
        if (__builtin_mul_overflow((int64_t)t.n, (int64_t)t.cols, &cells) || (uint64_t)cells > RT_MAX_SLOT_BYTES / sizeof(float)) goto invalid;
        int slot = fp_alloc(r, DT_F32, cells);
        if (slot < 0) return false;
        t.out = st->slots[slot].host_ptr;
        fp_run(st, t.n, 1024, fp_dense_worker, &t);
        if (atomic_load_explicit(&t.invalid, memory_order_relaxed)) {
            rt_free_slot_idx(st, slot);
            *r->out = 0;
            return rt_op_err(r->code, r->err, r->errsz, "ERR_INVALID_ARG", "dense output exceeds finite f32 range");
        }
        return true;
    }
    if (strcmp(s[0], "DENSE_STATS") == 0 || strcmp(s[0], "QUANTILE_BOUNDARIES") == 0) {
        bool quant = strcmp(s[0], "QUANTILE_BOUNDARIES") == 0;
        uint64_t k = 0;
        if (nt != (quant ? 3 : 2) || (quant && !rt_parse_u64(s[2], &k))) goto parse;
        if (quant && (!k || k > INT32_MAX)) goto invalid;
        RtSlot *a = fp_ref(r, s[1]);
        if (!a) return false;
        if (a->dtype != DT_F32) goto invalid;
        if (quant) return fp_quantiles(st, a, k, r->out, r->code, r->err, r->errsz);
        return fp_stats(st, a, r->out, r->code, r->err, r->errsz);
    }
    if (strcmp(s[0], "VOCAB_BUILD") == 0) {
        int64_t min_count;
        if (nt != 4 || !rt_parse_i64(s[3], &min_count)) goto parse;
        RtSlot *v = fp_ref(r, s[1]), *c = NULL;
        if (!v) return false;
        if (strcmp(s[2], "none") != 0 && !(c = fp_ref(r, s[2]))) return false;
        if (v->dtype != DT_I64 || min_count < 0 || (c && (c->dtype != DT_I64 || c->numel != v->numel))) goto invalid;
        return fp_vocab_build(st, v, c, min_count, r->out, r->code, r->err, r->errsz);
    }
    if (strcmp(s[0], "VOCAB_REMAP") == 0) {
        uint64_t oov, seed;
        if (nt != 5 || !rt_parse_u64(s[3], &oov) || !rt_parse_u64(s[4], &seed)) goto parse;
        RtSlot *a = fp_ref(r, s[1]);
        if (!a) return false;
        RtSlot *v = fp_ref(r, s[2]);
        if (!v) return false;
        if (a->dtype != DT_I64 || v->dtype != DT_U64 || !v->is_vocab ||
            v->numel < 4 || (v->numel & 1)) goto invalid;
        size_t cap = (size_t)(v->numel - 2) / 2;
        const uint64_t *p = v->host_ptr;
        if (p[0] != FP_VOCAB_MAGIC || !fp_pow2(cap) || p[1] > cap / 2 || !oov || oov > INT64_MAX - p[1]) goto invalid;
        int slot = fp_alloc(r, DT_I64, a->numel);
        if (slot < 0) return false;
        FpVocabTask t = {a->host_ptr, p + 2, st->slots[slot].host_ptr, (size_t)a->numel, cap,
                         p[1], seed, oov, ATOMIC_VAR_INIT(false)};
        fp_run(st, t.n, 4096, fp_vocab_worker, &t);
        if (atomic_load_explicit(&t.invalid, memory_order_relaxed)) {
            rt_free_slot_idx(st, slot);
            *r->out = 0;
            goto invalid;
        }
        return true;
    }
    if (strcmp(s[0], "LIST_SLICE") == 0) {
        uint64_t limit, last, unique;
        if (nt != 6 || !rt_parse_u64(s[3], &limit) || !rt_parse_u64(s[4], &last) || !rt_parse_u64(s[5], &unique)) goto parse;
        RtSlot *v = fp_ref(r, s[1]);
        if (!v) return false;
        RtSlot *o = fp_ref(r, s[2]);
        if (!o) return false;
        if (v->dtype != DT_I64 || !fp_offsets_ok(o, v->numel) || last > 1 || unique > 1 || limit > SIZE_MAX) goto invalid;
        return fp_list_slice(st, v, o, (size_t)limit, last, unique, r->out, r->code, r->err, r->errsz);
    }
parse:
    return rt_op_err(r->code, r->err, r->errsz, "ERR_PARSE", "invalid feature preprocessing arguments");
invalid:
    return rt_op_err(r->code, r->err, r->errsz, "ERR_INVALID_ARG", "invalid feature dtype, size, or parameter");
}

#endif
