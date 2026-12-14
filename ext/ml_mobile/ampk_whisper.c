/* AMPK Whisper META tail validation (keys 5..16), prompt grammar automaton, and greedy LOGIT_RULES
 * (docs/ALIEN-ML-MOBILE-DESIGN.md, Sections 6.1, 7.2, 9.2 and Appendix A.7; ext/ml_mobile/ampk_speech_abi.h).
 * Freestanding C11: zero OS headers, zero libm, zero heap allocations. Cold (-Os). */
#include "ampk_math.h"
#include "ampk_rt_internal.h"

#if defined(__clang__)
#pragma clang attribute push (__attribute__((minsize)), apply_to = function)
#endif

static int whisper_id_in_arr(uint32_t id, const uint32_t *arr, uint32_t cnt) {
    for (uint32_t i = 0u; i < cnt; i++) {
        if (arr[i] == id) return 1;
    }
    return 0;
}

static int whisper_check_ctrl_range(uint32_t id, uint32_t eot, uint32_t first_ts) {
    return id >= eot && id < first_ts;
}

static int whisper_check_distinct(const ampk_whisper_meta *wm) {
    uint32_t ids[10u + AMPK_WHISPER_MAX_LANGS + AMPK_WHISPER_MAX_SUPPRESS];
    uint32_t n = 0u;
    ids[n++] = wm->eot;
    ids[n++] = wm->sot;
    ids[n++] = wm->prev;
    ids[n++] = wm->nots;
    ids[n++] = wm->blank;
    ids[n++] = wm->first_ts;
    if (wm->multilingual) {
        ids[n++] = wm->transcribe;
        ids[n++] = wm->translate;
        for (uint32_t i = 0u; i < wm->lang_count; i++) ids[n++] = wm->langs[i];
    }
    for (uint32_t i = 0u; i < wm->suppress_count; i++) ids[n++] = wm->suppress[i];
    if (wm->has_solm) ids[n++] = wm->solm;
    for (uint32_t i = 0u; i < n; i++) {
        for (uint32_t j = i + 1u; j < n; j++) {
            if (ids[i] == ids[j]) return 0;
        }
    }
    return 1;
}

static int parse_whisper_key(ampk_whisper_meta *wm, uint32_t key, const uint8_t *p, uint32_t len, ampk_err *e) {
    if ((len & 3u) != 0u) return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper META key misaligned");
    uint32_t cnt = len >> 2;
    switch (key) {
        case AMPK_META_K_WHISPER_EOT:
            if (cnt != 1u) return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper EOT key must have 1 id");
            wm->eot = ampk_le32(p);
            return AMPK_OK;
        case AMPK_META_K_WHISPER_SOT:
            if (cnt != 1u) return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper SOT key must have 1 id");
            wm->sot = ampk_le32(p);
            return AMPK_OK;
        case AMPK_META_K_WHISPER_PREV:
            if (cnt != 1u) return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper PREV key must have 1 id");
            wm->prev = ampk_le32(p);
            return AMPK_OK;
        case AMPK_META_K_WHISPER_NOTS:
            if (cnt != 1u) return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper NOTS key must have 1 id");
            wm->nots = ampk_le32(p);
            return AMPK_OK;
        case AMPK_META_K_WHISPER_BLANK:
            if (cnt != 1u) return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper BLANK key must have 1 id");
            wm->blank = ampk_le32(p);
            return AMPK_OK;
        case AMPK_META_K_WHISPER_FIRST_TS:
            if (cnt != 1u) return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper FIRST_TS key must have 1 id");
            wm->first_ts = ampk_le32(p);
            return AMPK_OK;
        case AMPK_META_K_WHISPER_SUPPRESS:
            if (cnt > AMPK_WHISPER_MAX_SUPPRESS) return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper SUPPRESS exceeds cap");
            wm->suppress_count = cnt;
            for (uint32_t i = 0u; i < cnt; i++) wm->suppress[i] = ampk_le32(p + 4u * i);
            return AMPK_OK;
        case AMPK_META_K_WHISPER_TRANSCRIBE:
            if (cnt != 1u) return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper TRANSCRIBE key must have 1 id");
            wm->transcribe = ampk_le32(p);
            return AMPK_OK;
        case AMPK_META_K_WHISPER_TRANSLATE:
            if (cnt != 1u) return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper TRANSLATE key must have 1 id");
            wm->translate = ampk_le32(p);
            return AMPK_OK;
        case AMPK_META_K_WHISPER_LANGUAGES:
            if (cnt < 1u || cnt > AMPK_WHISPER_MAX_LANGS) {
                return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper LANGUAGES count invalid");
            }
            wm->lang_count = cnt;
            for (uint32_t i = 0u; i < cnt; i++) wm->langs[i] = ampk_le32(p + 4u * i);
            return AMPK_OK;
        case AMPK_META_K_WHISPER_SOLM:
            if (cnt != 1u) return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper SOLM key must have 1 id");
            wm->has_solm = 1u;
            wm->solm = ampk_le32(p);
            return AMPK_OK;
        case AMPK_META_K_WHISPER_PARAMS:
            if (cnt != 3u) return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper PARAMS key must have 3 values");
            wm->suppress_blank = ampk_le32(p);
            wm->suppress_nst = ampk_le32(p + 4u);
            wm->max_init_ts_ticks = ampk_le32(p + 8u);
            return AMPK_OK;
        default:
            return AMPK_OK;
    }
}

/* Parse and strictly validate Whisper META tail keys 5..16 (Section 9.2). Called during open step 6
 * after TOKENIZER validation so blank's exact single-space byte (" ") is verified against TOKENIZER. */
int ampk_whisper_parse_meta(ampk_model *m, const uint8_t *tail, uint64_t tail_len, ampk_err *e) {
    if (!m) return ampk_set_err(e, AMPK_ERR_ARG, "null model");
    AMPK_MEMSET(&m->wm, 0, sizeof(m->wm));
    if (ampk_meta32(&m->pi, AMPK_M_MODEL_KIND) != AMPK_KIND_WHISPER) return AMPK_OK;
    if (!m->has_tok || m->tok.family != 4u) {
        return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper model requires family-4 TOKENIZER");
    }
    if (!tail || tail_len < 4u) {
        return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper model missing META tail keys");
    }
    uint32_t nrec = ampk_le32(tail);
    if (nrec > 64u || 4ull + 12ull * nrec > tail_len) {
        return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper META tail malformed");
    }
    uint64_t blob_start = 4ull + 12ull * nrec;
    uint32_t seen = 0u;
    ampk_whisper_meta wm;
    AMPK_MEMSET(&wm, 0, sizeof(wm));

    for (uint32_t i = 0u; i < nrec; i++) {
        const uint8_t *rec = tail + 4ull + 12ull * i;
        uint32_t key = ampk_le32(rec);
        uint32_t off = ampk_le32(rec + 4u);
        uint32_t len = ampk_le32(rec + 8u);
        if ((uint64_t)off < blob_start || (uint64_t)off > tail_len || (uint64_t)len > tail_len - (uint64_t)off) {
            return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper META tail out of bounds");
        }
        if (key < AMPK_META_K_WHISPER_EOT || key > AMPK_META_K_WHISPER_PARAMS) continue;
        if ((seen & (1u << key)) != 0u) return ampk_set_err(e, AMPK_ERR_FORMAT, "duplicate Whisper META key");
        seen |= (1u << key);
        int rc = parse_whisper_key(&wm, key, tail + off, len, e);
        if (rc != AMPK_OK) return rc;
    }

    uint32_t req_mask = (1u << AMPK_META_K_WHISPER_EOT) | (1u << AMPK_META_K_WHISPER_SOT) |
                        (1u << AMPK_META_K_WHISPER_PREV) | (1u << AMPK_META_K_WHISPER_NOTS) |
                        (1u << AMPK_META_K_WHISPER_BLANK) | (1u << AMPK_META_K_WHISPER_FIRST_TS) |
                        (1u << AMPK_META_K_WHISPER_PARAMS);
    if ((seen & req_mask) != req_mask) {
        return ampk_set_err(e, AMPK_ERR_FORMAT, "missing required Whisper META key");
    }
    uint32_t multi_mask = (1u << AMPK_META_K_WHISPER_TRANSCRIBE) | (1u << AMPK_META_K_WHISPER_TRANSLATE) |
                          (1u << AMPK_META_K_WHISPER_LANGUAGES);
    if ((seen & multi_mask) == multi_mask) {
        wm.multilingual = 1u;
    } else if ((seen & multi_mask) != 0u) {
        return ampk_set_err(e, AMPK_ERR_FORMAT, "partial multilingual Whisper META keys");
    }

    uint32_t vocab = ampk_meta32(&m->pi, AMPK_M_VOCAB);
    wm.vocab = vocab;
    if (!(wm.eot < wm.first_ts && wm.first_ts < vocab)) {
        return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper eot/first_ts ordering invalid");
    }
    if (wm.blank >= wm.eot) {
        return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper blank token must be a text token");
    }
    const uint8_t *blank_b = NULL;
    size_t blank_len = 0u;
    if (ampk_token_bytes(m, (int32_t)wm.blank, &blank_b, &blank_len) != AMPK_OK ||
        blank_len != 1u || !blank_b || blank_b[0] != 0x20u) {
        return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper blank token bytes must be single space");
    }
    if (!whisper_check_ctrl_range(wm.sot, wm.eot, wm.first_ts) ||
        !whisper_check_ctrl_range(wm.prev, wm.eot, wm.first_ts) ||
        !whisper_check_ctrl_range(wm.nots, wm.eot, wm.first_ts) ||
        (wm.has_solm && !whisper_check_ctrl_range(wm.solm, wm.eot, wm.first_ts))) {
        return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper control id outside [eot, first_ts)");
    }
    if (wm.multilingual) {
        if (!whisper_check_ctrl_range(wm.transcribe, wm.eot, wm.first_ts) ||
            !whisper_check_ctrl_range(wm.translate, wm.eot, wm.first_ts)) {
            return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper task id outside [eot, first_ts)");
        }
        for (uint32_t i = 0u; i < wm.lang_count; i++) {
            if (!whisper_check_ctrl_range(wm.langs[i], wm.eot, wm.first_ts)) {
                return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper language id outside [eot, first_ts)");
            }
        }
    }
    for (uint32_t i = 0u; i < wm.suppress_count; i++) {
        if (!whisper_check_ctrl_range(wm.suppress[i], wm.eot, wm.first_ts)) {
            return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper suppress id outside [eot, first_ts)");
        }
    }
    if (wm.suppress_blank > 1u || (uint64_t)wm.first_ts + (uint64_t)wm.max_init_ts_ticks >= (uint64_t)vocab) {
        return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper logit-rule params out of range");
    }
    if (wm.suppress_nst != 0u) {
        return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper non-speech suppression unsupported in v1");
    }
    if (!whisper_check_distinct(&wm)) {
        return ampk_set_err(e, AMPK_ERR_FORMAT, "Whisper named token ids collide");
    }
    wm.valid = 1u;
    m->wm = wm;
    return AMPK_OK;
}

/* Single transition of the Section 7.2 Whisper prompt grammar automaton.
 * Returns next state in AMPK_WPG_START..AMPK_WPG_AFTER_EOT, or UINT32_MAX if tok is rejected. */
uint32_t ampk_whisper_grammar_step(const ampk_whisper_meta *wm, uint32_t st, int32_t tok,
                                   uint32_t idx, uint32_t *io_hdr_len, int *io_has_nots) {
    if (!wm || !wm->valid || tok < 0) return UINT32_MAX;
    uint32_t t = (uint32_t)tok;
    if (wm->vocab > 0u && t >= wm->vocab) return UINT32_MAX;
    int is_text_or_ts = (t < wm->eot) || (t >= wm->first_ts);
    switch (st) {
        case AMPK_WPG_START:
            if (t == wm->prev) return AMPK_WPG_IN_PREV;
            if (t == wm->sot) {
                if (wm->multilingual) return AMPK_WPG_AFTER_SOT;
                if (io_hdr_len) *io_hdr_len = idx + 1u;
                return AMPK_WPG_HDR_DONE;
            }
            return UINT32_MAX;
        case AMPK_WPG_IN_PREV:
            if (t == wm->sot) {
                if (wm->multilingual) return AMPK_WPG_AFTER_SOT;
                if (io_hdr_len) *io_hdr_len = idx + 1u;
                return AMPK_WPG_HDR_DONE;
            }
            return is_text_or_ts ? AMPK_WPG_IN_PREV : UINT32_MAX;
        case AMPK_WPG_AFTER_SOT:
            if (wm->multilingual && whisper_id_in_arr(t, wm->langs, wm->lang_count)) {
                return AMPK_WPG_AFTER_LANG;
            }
            return UINT32_MAX;
        case AMPK_WPG_AFTER_LANG:
            if (wm->multilingual && (t == wm->transcribe || t == wm->translate)) {
                if (io_hdr_len) *io_hdr_len = idx + 1u;
                return AMPK_WPG_HDR_DONE;
            }
            return UINT32_MAX;
        case AMPK_WPG_HDR_DONE:
            if (t == wm->nots) {
                if (io_hdr_len) *io_hdr_len = idx + 1u;
                if (io_has_nots) *io_has_nots = 1;
                return AMPK_WPG_SAMPLED;
            }
            if (t == wm->eot) return AMPK_WPG_AFTER_EOT;
            return is_text_or_ts ? AMPK_WPG_SAMPLED : UINT32_MAX;
        case AMPK_WPG_SAMPLED:
            if (t == wm->eot) return AMPK_WPG_AFTER_EOT;
            return is_text_or_ts ? AMPK_WPG_SAMPLED : UINT32_MAX;
        case AMPK_WPG_AFTER_EOT:
        default:
            return UINT32_MAX;
    }
}

/* Recompute Whisper prompt grammar state purely from hist[0..len-1] (Section 7.2). */
uint32_t ampk_whisper_grammar_state(const ampk_whisper_meta *wm, const int32_t *hist, uint32_t len,
                                    uint32_t *out_hdr_len, int *out_has_nots) {
    uint32_t hdr_len = 0u;
    int has_nots = 0;
    if (!wm || !wm->valid || (len > 0u && !hist)) {
        if (out_hdr_len) *out_hdr_len = 0u;
        if (out_has_nots) *out_has_nots = 0;
        return UINT32_MAX;
    }
    uint32_t st = AMPK_WPG_START;
    for (uint32_t i = 0u; i < len; i++) {
        st = ampk_whisper_grammar_step(wm, st, hist[i], i, &hdr_len, &has_nots);
        if (st == UINT32_MAX) break;
    }
    if (out_hdr_len) *out_hdr_len = hdr_len;
    if (out_has_nots) *out_has_nots = has_nots;
    return st;
}

/* Return 1 iff appending add[0..n_add-1] after hist[0..cur_len-1] satisfies the prompt grammar. */
int ampk_whisper_grammar_accept(const ampk_whisper_meta *wm, const int32_t *hist, uint32_t cur_len,
                                const int32_t *add, uint32_t n_add) {
    if (!wm || !wm->valid || (n_add > 0u && !add)) return 0;
    uint32_t hdr_len = 0u;
    int has_nots = 0;
    uint32_t st = ampk_whisper_grammar_state(wm, hist, cur_len, &hdr_len, &has_nots);
    if (st == UINT32_MAX) return 0;
    for (uint32_t i = 0u; i < n_add; i++) {
        st = ampk_whisper_grammar_step(wm, st, add[i], cur_len + i, &hdr_len, &has_nots);
        if (st == UINT32_MAX) return 0;
    }
    return 1;
}

static inline void mask_clr(uint8_t *mask, uint32_t id) { mask[id >> 3] &= (uint8_t)~(1u << (id & 7u)); }
static inline int mask_get(const uint8_t *mask, uint32_t id) { return (int)((mask[id >> 3] >> (id & 7u)) & 1u); }

/* Set (val != 0) or clear (val == 0) bit range [lo, hi) in mask via byte-level memset. */
static void mask_fill_range(uint8_t *mask, uint32_t lo, uint32_t hi, int val) {
    if (lo >= hi) return;
    uint32_t b0 = lo >> 3, b1 = hi >> 3;
    uint8_t fill = val ? 0xFFu : 0x00u;
    uint8_t m0 = (uint8_t)(0xFFu << (lo & 7u));
    uint8_t m1 = (uint8_t)((1u << (hi & 7u)) - 1u);
    if (b0 == b1) { m0 &= m1; m1 = 0u; }
    mask[b0] = (uint8_t)((mask[b0] & (uint8_t)~m0) | (fill & m0));
    if (b0 + 1u < b1) AMPK_MEMSET(mask + b0 + 1u, (int)fill, (size_t)(b1 - b0 - 1u));
    if (m1 != 0u) mask[b1] = (uint8_t)((mask[b1] & (uint8_t)~m1) | (fill & m1));
}

/* Vectorized 0-ULP check that every logit in [0, vocab) is finite. */
static int logits_all_finite(const float *logits, uint32_t vocab) {
    uint32_t id = 0u;
#if defined(__aarch64__)
    uint32x4_t exp_m = vdupq_n_u32(0x7F800000u), bad = vdupq_n_u32(0u);
    for (; id + 4u <= vocab; id += 4u) {
        uint32x4_t u = vreinterpretq_u32_f32(vld1q_f32(logits + id));
        bad = vorrq_u32(bad, vceqq_u32(vandq_u32(u, exp_m), exp_m));
    }
    if (__builtin_expect(vmaxvq_u32(bad) != 0u, 0)) return 0;
#elif defined(__wasm_simd128__)
    v128_t exp_m = wasm_i32x4_splat(0x7F800000), bad = wasm_i32x4_splat(0);
    for (; id + 4u <= vocab; id += 4u) {
        v128_t u = wasm_v128_load(logits + id);
        bad = wasm_v128_or(bad, wasm_i32x4_eq(wasm_v128_and(u, exp_m), exp_m));
    }
    if (__builtin_expect(wasm_v128_any_true(bad), 0)) return 0;
#elif defined(AMPK_X64_SIMD)
    ampk_vu32x4 exp_m = ampk_x64_splat_u32(0x7F800000u), bad = ampk_x64_splat_u32(0u);
    for (; id + 4u <= vocab; id += 4u) {
        ampk_vu32x4 u = ampk_x64_f2u(ampk_x64_ld4(logits + id));
        bad |= (ampk_vu32x4)((u & exp_m) == exp_m);
    }
    if (__builtin_expect(ampk_x64_any_u4(bad) != 0u, 0)) return 0;
#endif
    for (; id < vocab; id++) {
        if (!ampk_is_finite(logits[id])) return 0;
    }
    return 1;
}

#if defined(__aarch64__)
static inline float32x4_t wr_fmax4_neon(float32x4_t a, float32x4_t b, uint32x4_t sgn) {
    uint32x4_t zmask = vceqq_u32(vorrq_u32(vreinterpretq_u32_f32(a), vreinterpretq_u32_f32(b)), sgn);
    return vreinterpretq_f32_u32(vbicq_u32(vreinterpretq_u32_f32(vmaxq_f32(a, b)), zmask));
}
#elif defined(__wasm_simd128__)
static inline v128_t wr_fmax4_wasm(v128_t a, v128_t b, v128_t sgn) {
    v128_t zmask = wasm_i32x4_eq(wasm_v128_or(a, b), sgn);
    return wasm_v128_andnot(wasm_f32x4_max(a, b), zmask);
}
#elif defined(AMPK_X64_SIMD)
static inline ampk_vf32x4 wr_fmax4_x64(ampk_vf32x4 a, ampk_vf32x4 b, ampk_vu32x4 sgn) {
    ampk_vu32x4 zmask = (ampk_vu32x4)((ampk_x64_f2u(a) | ampk_x64_f2u(b)) == sgn);
    ampk_vf32x4 m = ampk_x64_bsl((ampk_vu32x4)(a > b), a, b);
    return ampk_x64_u2f(ampk_x64_f2u(m) & ~zmask);
}
#endif

static float wr_fmax_acc(float mv, int *has, float v) {
    if (!*has) {
        *has = 1;
        return v;
    }
    return ampk_fmax(mv, v);
}

/* Bit-exact max of finite logits[id] over eligible ids in [lo, hi). Returns 1 iff any eligible. */
static int max_elig_range(const float *logits, const uint8_t *mask, uint32_t lo, uint32_t hi, float *out_max) {
    uint32_t id = lo;
    float mv = 0.0f;
    int has = 0;
#if defined(__aarch64__)
    float32x4_t vm0 = vdupq_n_f32(-FLT_MAX), vm1 = vm0;
    uint32x4_t sgn = vdupq_n_u32(0x80000000u);
    int has_v = 0;
#elif defined(__wasm_simd128__)
    v128_t vm = wasm_f32x4_splat(-FLT_MAX);
    v128_t sgn = wasm_i32x4_splat((int32_t)0x80000000u);
    int has_v = 0;
#elif defined(AMPK_X64_SIMD)
    ampk_vf32x4 vm0 = ampk_x64_splat(-FLT_MAX), vm1 = vm0;
    ampk_vu32x4 sgn = ampk_x64_splat_u32(0x80000000u);
    int has_v = 0;
#endif
    while (id < hi) {
        if ((id & 7u) == 0u && id + 8u <= hi) {
            uint8_t mb = mask[id >> 3];
            if (mb == 0x00u) { id += 8u; continue; }
#if defined(__aarch64__) || defined(__wasm_simd128__) || defined(AMPK_X64_SIMD)
            if (mb == 0xFFu) {
#if defined(__aarch64__)
                vm0 = wr_fmax4_neon(vm0, vld1q_f32(logits + id), sgn);
                vm1 = wr_fmax4_neon(vm1, vld1q_f32(logits + id + 4u), sgn);
#elif defined(__wasm_simd128__)
                for (uint32_t o = 0u; o < 8u; o += 4u) {
                    vm = wr_fmax4_wasm(vm, wasm_v128_load(logits + id + o), sgn);
                }
#else
                vm0 = wr_fmax4_x64(vm0, ampk_x64_ld4(logits + id), sgn);
                vm1 = wr_fmax4_x64(vm1, ampk_x64_ld4(logits + id + 4u), sgn);
#endif
                has_v = 1;
                id += 8u;
                continue;
            }
#endif
        }
        if (mask_get(mask, id)) mv = wr_fmax_acc(mv, &has, logits[id]);
        id++;
    }
#if defined(__aarch64__) || defined(__wasm_simd128__) || defined(AMPK_X64_SIMD)
    if (has_v) {
        float lanes[4];
#if defined(__aarch64__)
        vst1q_f32(lanes, wr_fmax4_neon(vm0, vm1, sgn));
#elif defined(__wasm_simd128__)
        wasm_v128_store(lanes, vm);
#else
        ampk_x64_st4(lanes, wr_fmax4_x64(vm0, vm1, sgn));
#endif
        for (uint32_t j = 0u; j < 4u; j++) mv = wr_fmax_acc(mv, &has, lanes[j]);
    }
#endif
    *out_max = mv;
    return has;
}

/* Exact 8-partial sum of expdiff(logits[id], max_ts) over contiguous eligible [ts_lo, ts_hi). */
static float sum_ts_expdiff(const float *logits, uint32_t ts_lo, uint32_t ts_hi, float max_ts) {
    float tmp[64];
#if defined(__aarch64__)
    float p[8];
    float32x4_t p0 = vdupq_n_f32(0.0f), p1 = p0;
#elif defined(__wasm_simd128__)
    float p[8];
    v128_t p0 = wasm_f32x4_splat(0.0f), p1 = p0;
#elif defined(AMPK_X64_SIMD)
    float p[8];
    ampk_vf32x4 p0 = ampk_x64_splat(0.0f), p1 = p0;
#else
    float p[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
#endif
    uint32_t pos = ts_lo;
    while (pos < ts_hi) {
        uint32_t cnt = ts_hi - pos;
        if (cnt > 64u) cnt = 64u;
        AMPK_MEMCPY(tmp, logits + pos, (size_t)cnt * sizeof(float));
        ampk_expdiff_row_f32(tmp, max_ts, cnt);
        pos += cnt;
#if defined(__aarch64__) || defined(__wasm_simd128__) || defined(AMPK_X64_SIMD)
        while ((cnt & 7u) != 0u) tmp[cnt++] = 0.0f;
        for (uint32_t k = 0u; k < cnt; k += 8u) {
#if defined(__aarch64__)
            p0 = vaddq_f32(p0, vld1q_f32(tmp + k));
            p1 = vaddq_f32(p1, vld1q_f32(tmp + k + 4u));
#elif defined(__wasm_simd128__)
            p0 = wasm_f32x4_add(p0, wasm_v128_load(tmp + k));
            p1 = wasm_f32x4_add(p1, wasm_v128_load(tmp + k + 4u));
#else
            p0 = p0 + ampk_x64_ld4(tmp + k);
            p1 = p1 + ampk_x64_ld4(tmp + k + 4u);
#endif
        }
#else
        for (uint32_t k = 0u; k < cnt; k++) p[k & 7u] += tmp[k];
#endif
    }
#if defined(__aarch64__)
    vst1q_f32(p, p0);
    vst1q_f32(p + 4, p1);
#elif defined(__wasm_simd128__)
    wasm_v128_store(p, p0);
    wasm_v128_store(p + 4, p1);
#elif defined(AMPK_X64_SIMD)
    ampk_x64_st4(p, p0);
    ampk_x64_st4(p + 4, p1);
#endif
    return ((p[0] + p[1]) + (p[2] + p[3])) + ((p[4] + p[5]) + (p[6] + p[7]));
}

/* Apply whisper.cpp's greedy timestamp rules (whisper_process_logits) when timestamps are enabled
 * (has_nots == 0): timestamp pairing, the max_initial_ts cap at the first sampled position (ticks 0 turns it
 * off; text stays eligible there), monotonicity masking only ids below the last sampled timestamp > first_ts
 * (so the same timestamp may repeat), then the binary32 timestamp logsumexp versus best-text comparison. */
static void apply_timestamp_rules(const ampk_whisper_meta *wm, const float *logits, uint32_t vocab,
                                  const int32_t *sampled, uint32_t s_len, uint8_t *mask) {
    int last_was_ts = (s_len >= 1u && (uint32_t)sampled[s_len - 1u] >= wm->first_ts);
    int penult_was_ts = (s_len < 2u || (uint32_t)sampled[s_len - 2u] >= wm->first_ts);
    uint32_t ts_lo = wm->first_ts, ts_hi = vocab, text_lo = 0u;
    if (last_was_ts) {
        if (penult_was_ts) {
            mask_fill_range(mask, wm->first_ts, vocab, 0);
            ts_lo = ts_hi;
        } else {
            mask_fill_range(mask, 0u, wm->eot, 0);
            text_lo = wm->eot;
        }
    }
    if (s_len == 0u && wm->max_init_ts_ticks > 0u) {
        uint32_t cap = wm->first_ts + wm->max_init_ts_ticks + 1u;
        mask_fill_range(mask, cap, vocab, 0);
        if (cap < ts_hi) ts_hi = cap;
    }
    for (uint32_t i = s_len; i > 0u; i--) {
        uint32_t t = (uint32_t)sampled[i - 1u];
        if (t > wm->first_ts) {
            uint32_t hi_clr = t < vocab ? t : vocab;
            mask_fill_range(mask, wm->first_ts, hi_clr, 0);
            if (hi_clr > ts_lo) ts_lo = hi_clr;
            break;
        }
    }
    if (ts_lo >= ts_hi) return;
    float max_text = 0.0f, max_ts = 0.0f;
    if (!max_elig_range(logits, mask, text_lo, wm->eot + 1u, &max_text)) return;
    if (!max_elig_range(logits, mask, ts_lo, ts_hi, &max_ts)) return;
    float sum_ts = sum_ts_expdiff(logits, ts_lo, ts_hi, max_ts);
    float ts_lse = max_ts + ampk_log_f32(sum_ts);
    if (ts_lse > max_text) {
        mask_fill_range(mask, 0u, wm->first_ts, 0);
    }
}

/* Op 22: LOGIT_RULES. Computes whisper.cpp greedy eligibility bitset in LOGIT_MASK over
 * LOGITS_OUT and TOKEN_HISTORY[0..total_len-1]. Writes all-zeros when header is incomplete. */
int ampk_exec_logit_rules(ampk_model *m, uint32_t total_len) {
    if (!m || !m->wm.valid) return AMPK_ERR_UNSUPPORTED;
    if (m->wm.suppress_nst != 0u) return AMPK_ERR_FORMAT; /* rejected at open; non-speech suppression is not v1 */
    uint32_t vocab = ampk_meta32(&m->pi, AMPK_M_VOCAB);
    const float *logits = (const float *)(const void *)m->role_ptr[AMPK_ROLE_LOGITS_OUT];
    const int32_t *hist = (const int32_t *)(const void *)m->role_ptr[AMPK_ROLE_TOKEN_HISTORY];
    uint8_t *mask = m->role_ptr[AMPK_ROLE_LOGIT_MASK];
    if (!logits || !hist || !mask) return AMPK_ERR_BACKEND;
    uint32_t mask_bytes = (vocab + 7u) / 8u;

    if (!logits_all_finite(logits, vocab)) return AMPK_ERR_NONFINITE;

    uint32_t hdr_len = 0u;
    int has_nots = 0;
    uint32_t st = ampk_whisper_grammar_state(&m->wm, hist, total_len, &hdr_len, &has_nots);
    if (st != AMPK_WPG_HDR_DONE && st != AMPK_WPG_SAMPLED) {
        AMPK_MEMSET(mask, 0, mask_bytes);
        return AMPK_OK;
    }

    /* Eligible set starts as [0, eot] (suppressing control tokens in (eot, first_ts)) plus [first_ts, vocab). */
    AMPK_MEMSET(mask, 0, mask_bytes);
    mask_fill_range(mask, 0u, m->wm.eot + 1u, 1);

    uint32_t s_len = total_len - hdr_len;
    if (m->wm.suppress_blank && s_len == 0u) {
        mask_clr(mask, m->wm.blank);
        mask_clr(mask, m->wm.eot);
    }
    if (has_nots) return AMPK_OK;
    mask_fill_range(mask, m->wm.first_ts, vocab, 1);
    apply_timestamp_rules(&m->wm, logits, vocab, hist + hdr_len, s_len, mask);
    return AMPK_OK;
}

#if defined(__clang__)
#pragma clang attribute pop
#endif
