/*
 * ext/touch/core/am_layout.c -- Integer Flexbox (TOUCH 4.1), SCROLL_VIEW
 * content height, window-relative LazyList windowing (4.2), and the
 * measure_env_gen-bound text measurement cache with chunked AMMQ suspension.
 *
 * am_layout_run() builds the staged view tree directly into the inactive flat
 * tree_snapshot buffer, lays it out, renders LazyList rows through the
 * checked render_row entrypoint, and returns AM_OK, AM_STATUS_MEASURE_PENDING
 * (with a <= 512-entry AMMQ batch staged in app->mmq_buf) or an error. Every
 * run restarts from the post-view() frame-arena / fuel marks, so measurement
 * batching never changes semantics or metering.
 *
 * Layout model (q4 integer units, frames relative to the parent):
 *  1. Round 1: intrinsic single-line text sizes (max_w = 2^29 - 1).
 *  2. Intrinsic widths bottom-up, widths top-down (HSTACK main-axis flex,
 *     cross-axis stretch / fit-content elsewhere).
 *  3. Round 2: wrapped text heights where content width < round-1 width.
 *  4. Intrinsic heights bottom-up, heights + positions top-down (VSTACK flex,
 *     SCROLL_VIEW column with PROP_SCROLL_CONTENT_H, ZSTACK/BOX overlay).
 *  5. LazyList windows, then rows laid out at (list_w, item_h) with steps 1-4.
 */
#include "am_runtime.h"

/* ========================================================================= */
/* Flexbox kernel (exported for kernel differential tests)                   */
/* ========================================================================= */

#define FX_FROZEN 0x01U
#define FX_E      0x02U

static int64_t fx_clamp(const AmFlexItem *it, int64_t v) {
    int64_t mx = it->max < it->min ? it->min : it->max;
    return am_clamp_i64(v, it->min, mx);
}

static int fx_charge(int64_t *work, int64_t units) {
    if (work == NULL) return AM_OK;
    if (*work < units) {
        *work = 0;
        return AM_ERR_FUEL;
    }
    *work -= units;
    return AM_OK;
}

static int64_t fx_add_u64_sat(int64_t a, uint64_t d) {
    uint64_t room = (uint64_t)INT64_MAX - (uint64_t)a;
    return (d >= room) ? INT64_MAX : (int64_t)((uint64_t)a + d);
}

static int64_t fx_sub_u64_sat(int64_t a, uint64_t d) {
    uint64_t room = (uint64_t)a - (uint64_t)INT64_MIN;
    return (d >= room) ? INT64_MIN : (int64_t)((uint64_t)a - d);
}

static uint64_t fx_weight(const AmFlexItem *it, bool positive) {
    if (positive) {
        return (it->grow > 0) ? (uint64_t)it->grow : 0ULL;
    }
    if (it->shrink <= 0 || it->base <= 0) {
        return 0ULL;
    }
    /* Portable 32-bit limb saturating multiply (avoids LLVM umul.with.overflow.i64 -> __multi3 on freestanding wasm32). */
    uint64_t sh = (uint64_t)(uint32_t)it->shrink;
    uint64_t base = (uint64_t)it->base;
    uint64_t hi = (base >> 32) * sh;
    if (hi > 0xFFFFFFFFULL) {
        return UINT64_MAX;
    }
    uint64_t lo = (base & 0xFFFFFFFFULL) * sh;
    uint64_t hi_shifted = hi << 32;
    return (lo > UINT64_MAX - hi_shifted) ? UINT64_MAX : (hi_shifted + lo);
}

static int64_t fx_mul_u32_sat(int64_t a, uint32_t b) {
    if (a == 0 || b == 0U) return 0;
    uint64_t mag = am_abs_u64(a);
    uint64_t ub = (uint64_t)b;
    if (a > 0) {
        if (mag > (uint64_t)INT64_MAX / ub) return INT64_MAX;
        return (int64_t)(mag * ub);
    }
    uint64_t neg_lim = (uint64_t)INT64_MAX + 1ULL;
    if (mag > neg_lim / ub) return INT64_MIN;
    uint64_t prod = mag * ub;
    return (prod >= neg_lim) ? INT64_MIN : -(int64_t)prod;
}

int am_flex_resolve(const AmFlexItem *items, uint32_t n, int64_t inner, int64_t total_gaps,
                    int64_t *sizes, uint8_t *fl, uint32_t *unfrozen, int64_t *work) {
    if (n == 0U) return AM_OK;
    if (items == NULL || sizes == NULL || fl == NULL || unfrozen == NULL) return AM_ERR_INVALID;
    if (fx_charge(work, (int64_t)n) != AM_OK) return AM_ERR_FUEL;
    int64_t hyp = 0;
    for (uint32_t i = 0; i < n; ++i) {
        fl[i] = 0;
        sizes[i] = fx_clamp(&items[i], items[i].base);
        hyp = am_sat_add_i64(hyp, sizes[i]);
    }
    int64_t free0 = am_sat_sub_i64(am_sat_sub_i64(inner, hyp), total_gaps);
    uint32_t un = 0;
    for (uint32_t i = 0; i < n; ++i) {
        const AmFlexItem *it = &items[i];
        int64_t mx = it->max < it->min ? it->min : it->max;
        if (free0 == 0 || (free0 > 0 && it->grow <= 0) || (free0 < 0 && it->shrink <= 0) ||
            it->min == mx) {
            fl[i] = FX_FROZEN;
        } else {
            unfrozen[un++] = i;
        }
    }
    bool have_e = false;
    for (uint32_t iter = 0; iter < n && un > 0U; ++iter) {
        if (fx_charge(work, (int64_t)un) != AM_OK) return AM_ERR_FUEL;
        int64_t rem = am_sat_sub_i64(inner, total_gaps);
        for (uint32_t i = 0; i < n; ++i) {
            if ((fl[i] & FX_FROZEN) != 0U) rem = am_sat_sub_i64(rem, sizes[i]);
        }
        for (uint32_t k = 0; k < un; ++k) rem = am_sat_sub_i64(rem, items[unfrozen[k]].base);
        bool positive = rem > 0;
        uint64_t sum_w = 0;
        if (rem != 0) {
            for (uint32_t k = 0; k < un; ++k) {
                uint64_t wi = fx_weight(&items[unfrozen[k]], positive);
                sum_w = (wi > UINT64_MAX - sum_w) ? UINT64_MAX : (sum_w + wi);
            }
        }
        if (rem == 0 || sum_w == 0ULL) {
            for (uint32_t k = 0; k < un; ++k) {
                uint32_t i = unfrozen[k];
                sizes[i] = fx_clamp(&items[i], items[i].base);
                fl[i] = FX_FROZEN;
            }
            un = 0;
            break;
        }
        uint64_t mag = am_abs_u64(rem);
        int64_t viol = 0;
        for (uint32_t k = 0; k < un; ++k) {
            uint32_t i = unfrozen[k];
            const AmFlexItem *it = &items[i];
            uint64_t wi = fx_weight(it, positive);
            uint64_t delta = am_muldiv_floor_u64(mag, wi, sum_w);
            int64_t target = positive ? fx_add_u64_sat(it->base, delta) : fx_sub_u64_sat(it->base, delta);
            int64_t cl = fx_clamp(it, target);
            sizes[i] = cl;
            viol = am_sat_add_i64(viol, am_sat_sub_i64(cl, target));
            /* stash target in-sign via flags-free recompute below */
        }
        if (viol == 0) {
            for (uint32_t k = 0; k < un; ++k) {
                uint32_t i = unfrozen[k];
                const AmFlexItem *it = &items[i];
                int64_t mx = it->max < it->min ? it->min : it->max;
                bool slack = positive ? (sizes[i] < mx) : (sizes[i] > it->min);
                fl[i] = (uint8_t)(FX_FROZEN | (slack ? FX_E : 0U));
                if (slack) have_e = true;
            }
            un = 0;
            break;
        }
        uint32_t keep = 0;
        for (uint32_t k = 0; k < un; ++k) {
            uint32_t i = unfrozen[k];
            const AmFlexItem *it = &items[i];
            uint64_t wi = fx_weight(it, positive);
            uint64_t delta = am_muldiv_floor_u64(mag, wi, sum_w);
            int64_t target = positive ? fx_add_u64_sat(it->base, delta) : fx_sub_u64_sat(it->base, delta);
            bool freeze = (viol > 0) ? (sizes[i] > target) : (sizes[i] < target);
            if (freeze) {
                fl[i] = FX_FROZEN;
            } else {
                unfrozen[keep++] = i;
            }
        }
        un = keep;
    }
    for (uint32_t k = 0; k < un; ++k) {
        uint32_t i = unfrozen[k];
        sizes[i] = fx_clamp(&items[i], items[i].base);
        fl[i] = FX_FROZEN;
    }
    if (have_e) {
        int64_t rem = am_sat_sub_i64(inner, total_gaps);
        for (uint32_t i = 0; i < n; ++i) rem = am_sat_sub_i64(rem, sizes[i]);
        while (rem != 0) {
            if (fx_charge(work, (int64_t)n) != AM_OK) return AM_ERR_FUEL;
            bool progress = false;
            for (uint32_t i = 0; i < n && rem != 0; ++i) {
                if ((fl[i] & FX_E) == 0U) continue;
                const AmFlexItem *it = &items[i];
                int64_t mx = it->max < it->min ? it->min : it->max;
                if (rem > 0 && sizes[i] < mx) {
                    sizes[i] = am_sat_add_i64(sizes[i], 1);
                    rem -= 1;
                    progress = true;
                } else if (rem < 0 && sizes[i] > it->min) {
                    sizes[i] = am_sat_sub_i64(sizes[i], 1);
                    rem += 1;
                    progress = true;
                }
            }
            if (!progress) break;
        }
    }
    return AM_OK;
}

int am_flex_positions(const int64_t *sizes, uint32_t n, int64_t inner, int64_t gap,
                      uint8_t justify, int64_t *out) {
    if (n == 0U) return AM_OK;
    if (sizes == NULL || out == NULL) return AM_ERR_INVALID;
    int64_t used = fx_mul_u32_sat(gap, n - 1U);
    for (uint32_t i = 0; i < n; ++i) used = am_sat_add_i64(used, sizes[i]);
    int64_t left = am_sat_sub_i64(inner, used);
    if (left < 0) left = 0;
    int64_t pos = 0;
    switch (justify) {
        case AM_JUSTIFY_CENTER: pos = left / 2; break;
        case AM_JUSTIFY_END: pos = left; break;
        default: break;
    }
    if (justify == AM_JUSTIFY_BETWEEN && n >= 2U && left > 0) {
        int64_t slot = left / (int64_t)(n - 1U), r = left % (int64_t)(n - 1U);
        for (uint32_t i = 0; i < n; ++i) {
            out[i] = pos;
            pos = am_sat_add_i64(pos, am_sat_add_i64(sizes[i],
                  am_sat_add_i64(gap, am_sat_add_i64(slot, ((int64_t)i < r ? 1 : 0)))));
        }
        return AM_OK;
    }
    if (justify == AM_JUSTIFY_AROUND && left > 0) {
        int64_t slot = left / (int64_t)n, r = left % (int64_t)n;
        int64_t s0 = slot + (0 < r ? 1 : 0);
        pos = s0 / 2;
        for (uint32_t i = 0; i < n; ++i) {
            int64_t si = slot + ((int64_t)i < r ? 1 : 0);
            out[i] = pos;
            if (i + 1U < n) {
                int64_t sn = slot + ((int64_t)(i + 1U) < r ? 1 : 0);
                pos = am_sat_add_i64(pos, am_sat_add_i64(sizes[i],
                      am_sat_add_i64(gap, am_sat_add_i64(si - si / 2, sn / 2))));
            }
        }
        return AM_OK;
    }
    if (justify == AM_JUSTIFY_EVENLY && left > 0) {
        int64_t k = (int64_t)n + 1, slot = left / k, r = left % k;
        pos = slot + (0 < r ? 1 : 0);
        for (uint32_t i = 0; i < n; ++i) {
            out[i] = pos;
            pos = am_sat_add_i64(pos, am_sat_add_i64(sizes[i],
                  am_sat_add_i64(gap, am_sat_add_i64(slot, ((int64_t)(i + 1U) < r ? 1 : 0)))));
        }
        return AM_OK;
    }
    for (uint32_t i = 0; i < n; ++i) {
        out[i] = pos;
        pos = am_sat_add_i64(pos, am_sat_add_i64(sizes[i], gap));
    }
    return AM_OK;
}

/* ========================================================================= */
/* LazyList window kernel (TOUCH 4.2 steps 1-4)                         */
/* ========================================================================= */

static int lazy_compute_window_inner(const AmLazyIn *in, AmLazyOut *o) {
    am_memset(o, 0, sizeof(*o));
    int64_t content = (int64_t)in->total * (int64_t)in->item_h;
    int64_t vh = in->viewport_h < 0 ? 0 : (int64_t)in->viewport_h;
    int64_t max_scroll = content - vh;
    if (max_scroll < 0) max_scroll = 0;
    int64_t eff;
    if (in->req_jump_seq > in->committed_jump_seq) {
        eff = am_clamp_i64(in->req_jump_target, 0, max_scroll);
        o->staged_jump_seq = in->req_jump_seq;
        o->gen_bumped = true;
        o->new_jump = true;
    } else {
        eff = in->committed_eff;
        o->staged_jump_seq = in->committed_jump_seq;
    }
    int64_t clamped = am_clamp_i64(eff, 0, max_scroll);
    if (!o->gen_bumped && (clamped < eff || max_scroll < in->committed_max_scroll)) {
        o->gen_bumped = true;
    }
    o->max_scroll = max_scroll;
    o->clamped_scroll = clamped;
    o->content_h = content;
    if (in->total == 0U || vh == 0) {
        return AM_OK;
    }
    int64_t ih = in->item_h;
    int64_t vis_first = clamped / ih;
    int64_t vis_end = (clamped + vh + ih - 1) / ih;
    if (vis_end > (int64_t)in->total) vis_end = (int64_t)in->total;
    uint32_t max_rows = am_lazy_max_rows(in->display_scale, in->item_h);
    uint32_t worst = am_lazy_worst_vis_rows(in->total, (int32_t)vh, in->item_h);
    if (worst > max_rows) return AM_ERR_VIEWPORT_ROWS;
    int64_t vis_count = vis_end - vis_first;
    int64_t rem = (int64_t)max_rows - vis_count;
    if (rem < 0) return AM_ERR_VIEWPORT_ROWS;
    int64_t vel = in->velocity < 0 ? -(int64_t)in->velocity : (int64_t)in->velocity;
    int64_t ov = (int64_t)in->base_ov + am_clamp_i64(vel / 256, 0, (int64_t)in->max_ov);
    int64_t ov_top = ov;
    if (vis_first < ov_top) ov_top = vis_first;
    if (rem / 2 < ov_top) ov_top = rem / 2;
    int64_t ov_bot = ov;
    if ((int64_t)in->total - vis_end < ov_bot) ov_bot = (int64_t)in->total - vis_end;
    if (rem - ov_top < ov_bot) ov_bot = rem - ov_top;
    o->vis_first = (uint32_t)vis_first;
    o->vis_end = (uint32_t)vis_end;
    o->first_idx = (uint32_t)(vis_first - ov_top);
    o->end_idx = (uint32_t)(vis_end + ov_bot);
    o->window_origin = (int64_t)o->first_idx * ih;
    return AM_OK;
}

int am_lazy_compute_window(const AmLazyIn *in, AmLazyOut *o) {
    if (in == NULL || o == NULL) return AM_ERR_INVALID;
    am_memset(o, 0, sizeof(*o));
    if (in->total > AM_MAX_LAZY_TOTAL ||
        (uint32_t)in->item_h - (uint32_t)AM_LAZY_ITEM_H_MIN >
            (uint32_t)(AM_LAZY_ITEM_H_MAX - AM_LAZY_ITEM_H_MIN) ||
        (uint32_t)in->display_scale - (uint32_t)AM_SCALE_Q4_MIN >
            (uint32_t)(AM_SCALE_Q4_MAX - AM_SCALE_Q4_MIN)) {
        return AM_ERR_INVALID;
    }
    return lazy_compute_window_inner(in, o);
}

/* ========================================================================= */
/* Measurement cache                                                         */
/* ========================================================================= */

/* 64-bit word-at-a-time measurement key hash: folds header words w0/w1 directly
 * and hashes k->text in 8-byte chunks via splitmix64 mixing. Strictly a transient
 * in-RAM cache key (AmMEntry.hash / AmMReq.hash) that never reaches the AMBP wire. */
static inline uint64_t mk_mix64(uint64_t x) {
    x ^= x >> 30;
    x *= UINT64_C(0xBF58476D1CE4E5B9);
    x ^= x >> 27;
    x *= UINT64_C(0x94D049BB133111EB);
    return x ^ (x >> 31);
}

static uint64_t mk_hash(const AmMKey *k) {
    uint64_t w0 = ((uint64_t)k->font_id) |
                  ((uint64_t)k->font_weight << 16) |
                  ((uint64_t)k->max_lines << 32) |
                  ((uint64_t)k->text_len << 48);
    uint64_t w1 = ((uint64_t)(uint32_t)k->font_size_q4) |
                  ((uint64_t)(uint32_t)k->max_w_q4 << 32);
    uint64_t h = (w0 ^ UINT64_C(0x9E3779B97F4A7C15)) * UINT64_C(0xBF58476D1CE4E5B9);
    h = (h ^ (h >> 32) ^ w1) * UINT64_C(0x94D049BB133111EB);
    const uint8_t *p = k->text;
    uint32_t n = k->text_len;
    while (n >= 8U) {
        uint64_t chunk = (uint64_t)am_rd_u32(p) |
                         ((uint64_t)am_rd_u32(p + 4U) << 32);
        h = (h ^ chunk) * UINT64_C(0x9E3779B97F4A7C15);
        h ^= h >> 32;
        p += 8U;
        n -= 8U;
    }
    if (n != 0U) {
        uint64_t tail = 0;
        uint32_t shift = 0;
        if ((n & 4U) != 0U) {
            tail = (uint64_t)am_rd_u32(p);
            p += 4U;
            shift = 32U;
        }
        if ((n & 2U) != 0U) {
            tail |= (uint64_t)am_rd_u16(p) << shift;
            p += 2U;
            shift += 16U;
        }
        if ((n & 1U) != 0U) {
            tail |= (uint64_t)p[0] << shift;
        }
        h = (h ^ tail) * UINT64_C(0x9E3779B97F4A7C15);
    }
    return mk_mix64(h);
}

static bool mk_entry_eq(const AmApp *app, const AmMEntry *e, const AmMKey *k, uint64_t h) {
    return e->hash == h && e->str_len == k->text_len && e->font_id == k->font_id &&
           e->font_weight == k->font_weight && e->max_lines == k->max_lines &&
           e->font_size_q4 == k->font_size_q4 && e->max_w_q4 == k->max_w_q4 &&
           am_memcmp(app->mcache_pool + e->str_off, k->text, k->text_len) == 0;
}

/* Internal lookup that takes a precomputed hash. Lets lay_measure compute
 * mk_hash() once and reuse it for both the cache probe and the pending-queue
 * dedup, halving the per-text FNV1a work on every measurement cache miss. */
static uint32_t mcache_lookup_h(AmApp *app, const AmMKey *k, uint64_t hs,
                                int32_t *w, int32_t *h) {
    if (app->mcache_count == 0U) return 0;
    uint32_t mask = app->mcache_mask;
    uint32_t slots = app->cfg.mcache_slots;
    uint32_t s = (uint32_t)(hs & mask);
    for (uint32_t probe = 0; probe < slots; ++probe) {
        AmMEntry *e = &app->mcache[(s + probe) & mask];
        if (!e->used) return 0;
        if (mk_entry_eq(app, e, k, hs)) {
            *w = e->w_q4;
            *h = e->h_q4;
            return 1;
        }
    }
    return 0;
}

void am_mcache_flush(AmApp *app, uint32_t env_gen) {
    if (app->mcache_count != 0U) {
        uint32_t slots = app->cfg.mcache_slots;
        for (uint32_t i = 0; i < slots; ++i) app->mcache[i].used = 0;
    }
    app->mcache_count = 0;
    app->mcache_pool_used = 0;
    app->mcache_env_gen = env_gen;
}

uint32_t am_mcache_lookup(AmApp *app, const AmMKey *k, int32_t *w, int32_t *h) {
    if (app->mcache_count == 0U) return 0;
    return mcache_lookup_h(app, k, mk_hash(k), w, h);
}

int am_mcache_insert(AmApp *app, const AmMKey *k, int32_t w, int32_t h) {
    if ((uint32_t)k->text_len > app->cfg.mcache_pool_bytes) return AM_ERR_OOM;
    uint64_t hs = mk_hash(k);
    int32_t ow, oh;
    if (mcache_lookup_h(app, k, hs, &ow, &oh)) return AM_OK;
    if (app->mcache_count >= app->cfg.mcache_max_entries ||
        (uint32_t)k->text_len > app->cfg.mcache_pool_bytes - app->mcache_pool_used) {
        /* Every layout round restarts from scratch and needs all of the turn's measurements at
         * once. After one capacity flush the cache holds only this turn's entries, so a second
         * one proves the working set exceeds the slab tier's cache: each further round would
         * evict its own results and re-request them until AM_ERR_MEASURE_LIMIT. Fail closed. */
        if (app->turn.mcache_evicted) return AM_ERR_OOM;
        app->turn.mcache_evicted = true;
        am_mcache_flush(app, app->mcache_env_gen);
    }
    uint32_t mask = app->mcache_mask;
    uint32_t slots = app->cfg.mcache_slots;
    uint32_t s = (uint32_t)(hs & mask);
    for (uint32_t probe = 0; probe < slots; ++probe) {
        AmMEntry *e = &app->mcache[(s + probe) & mask];
        if (e->used) continue;
        e->used = 1;
        e->hash = hs;
        e->str_off = app->mcache_pool_used;
        e->str_len = k->text_len;
        e->font_id = k->font_id;
        e->font_weight = k->font_weight;
        e->max_lines = k->max_lines;
        e->font_size_q4 = k->font_size_q4;
        e->max_w_q4 = k->max_w_q4;
        e->w_q4 = w;
        e->h_q4 = h;
        if (k->text_len != 0U) am_memcpy(app->mcache_pool + app->mcache_pool_used, k->text, k->text_len);
        app->mcache_pool_used += k->text_len;
        app->mcache_count += 1U;
        return AM_OK;
    }
    return AM_ERR_OOM;
}

/* ========================================================================= */
/* Layout run state                                                          */
/* ========================================================================= */

typedef struct {
    const AmVNodeObj *vn;
    int32_t bw, iw;       /* base (unclamped) and clamped intrinsic outer width */
    int32_t bh, ih;
    int32_t tw1, th1, tw2, th2;
    uint8_t m1, m2;
    uint16_t wrap_line;   /* Pass-1 persisted wrap line index (fits in existing tail padding!) */
} LAux;

#if !defined(__wasm__) && defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#define AM_LAY_NATIVE_LE_FAST 1
static inline uint64_t lay_hdr_word(const void *p) {
    uint64_t w;
    am_memcpy(&w, p, 8U);
    return w;
}
#else
#define AM_LAY_NATIVE_LE_FAST 0
#endif

typedef struct {
    AmApp     *app;
    AmExecCtx *ctx;
    uint8_t   *tb;
    AmTreeHdr *th;
    AmTNode   *nodes;
    uint32_t   max_nodes;
    LAux      *aux;
    uint8_t   *ob;          /* old tree buffer or NULL */
    uint32_t  *old_list_ht; /* list_id -> old index + 1 */
    uint32_t   old_list_cap;
    uint32_t   misses;      /* misses this phase */
    bool       batch_full;
    uint32_t   mmq_pos;
    uint16_t   round;
    uint32_t   agg_native_config_bytes;
    /* Non-recursive scratch for lay_fill prop pass (0 bytes added to lay_fill stack frame). */
    const uint8_t *prop_sp[64];
    uint32_t       prop_sl[64];
#if AM_LAY_NATIVE_LE_FAST
    /* Scalar-hoisted spaces[0] (frame nursery) and spaces[3] (code-arena const strings)
     * refreshed on entry and after every render_row() to avoid ~220 4-space scans/frame. */
    uintptr_t  s0_base;
    size_t     s0_used;
    uint16_t   s0_vn_hdr16;
    uint16_t   s0_str_hdr16;
    uintptr_t  s3_base;
    size_t     s3_used;
    uint16_t   s3_str_hdr16;
#endif
} Lay;

#if AM_LAY_NATIVE_LE_FAST
/* Soundness invariant: spaces[0] (frame) and spaces[3] (slot->str_arena) are
 * bump-only arenas that never shrink or rebase during am_layout_run (only grow
 * when render_row() allocates/interns, after which lay_refresh_spaces() updates
 * s0_used/s3_used). Both fast helpers enforce the exact am_val_obj header/bounds
 * checks (plus payload_len >= sizeof(AmVNodeObj)-8 for VNodes) and fall back to
 * am_val_obj / am_val_get_str on any miss. */
static inline void lay_refresh_spaces(Lay *L) {
    const AmExecCtx *ctx = L->ctx;
    L->s0_base = 0U; L->s0_used = 0U; L->s0_vn_hdr16 = 0U; L->s0_str_hdr16 = 0U;
    L->s3_base = 0U; L->s3_used = 0U; L->s3_str_hdr16 = 0U;
    if (ctx->nspaces > 0U && ctx->spaces[0] != NULL && ctx->spaces[0]->base != NULL) {
        L->s0_base = (uintptr_t)ctx->spaces[0]->base;
        L->s0_used = ctx->spaces[0]->used;
        uint16_t aid = (uint16_t)ctx->spaces[0]->arena_id << 8;
        L->s0_vn_hdr16  = (uint16_t)AM_TAG_VNODE | aid;
        L->s0_str_hdr16 = (uint16_t)AM_TAG_STR   | aid;
    }
    if (ctx->nspaces > 3U && ctx->spaces[3] != NULL && ctx->spaces[3]->base != NULL) {
        L->s3_base = (uintptr_t)ctx->spaces[3]->base;
        L->s3_used = ctx->spaces[3]->used;
        L->s3_str_hdr16 = (uint16_t)AM_TAG_STR | ((uint16_t)ctx->spaces[3]->arena_id << 8);
    }
}

static inline AmVNodeObj *lay_get_vnode_fast(const Lay *L, AmVal v) {
    if (am_val_tag(v) != AM_TAG_VNODE) return NULL;
    uintptr_t p = (uintptr_t)am_val_raw_ptr(v);
    if (L->s0_used >= sizeof(AmVNodeObj) && p >= L->s0_base &&
        (size_t)(p - L->s0_base) <= (L->s0_used - sizeof(AmVNodeObj))) {
        uint64_t hw = lay_hdr_word((const void *)p);
        uint32_t plen = (uint32_t)(hw >> 32);
        if ((uint16_t)hw == L->s0_vn_hdr16 &&
            plen >= sizeof(AmVNodeObj) - 8U &&
            (size_t)plen <= (L->s0_used - (size_t)(p - L->s0_base)) - 8U) {
            return (AmVNodeObj *)(void *)p;
        }
    }
    return (AmVNodeObj *)am_val_obj(L->ctx, v, AM_TAG_VNODE);
}

static inline bool lay_get_str_fast(const Lay *L, AmVal v,
                                    const uint8_t **out_ptr, uint32_t *out_len) {
    if (am_val_tag(v) != AM_TAG_STR) return false;
    uintptr_t p = (uintptr_t)am_val_raw_ptr(v);
    if (L->s3_used >= 8U && p >= L->s3_base && (size_t)(p - L->s3_base) <= (L->s3_used - 8U)) {
        uint64_t hw = lay_hdr_word((const void *)p);
        uint32_t plen = (uint32_t)(hw >> 32);
        if ((uint16_t)hw == L->s3_str_hdr16 &&
            (size_t)plen <= (L->s3_used - (size_t)(p - L->s3_base)) - 8U) {
            *out_ptr = (const uint8_t *)p + 8U;
            *out_len = plen;
            return true;
        }
    }
    if (L->s0_used >= 8U && p >= L->s0_base && (size_t)(p - L->s0_base) <= (L->s0_used - 8U)) {
        uint64_t hw = lay_hdr_word((const void *)p);
        uint32_t plen = (uint32_t)(hw >> 32);
        if ((uint16_t)hw == L->s0_str_hdr16 &&
            (size_t)plen <= (L->s0_used - (size_t)(p - L->s0_base)) - 8U) {
            *out_ptr = (const uint8_t *)p + 8U;
            *out_len = plen;
            return true;
        }
    }
    return am_val_get_str(L->ctx, v, out_ptr, out_len);
}
#else
#define lay_refresh_spaces(L)       ((void)(L))
#define lay_get_vnode_fast(L, v)    ((AmVNodeObj *)am_val_obj((L)->ctx, (v), AM_TAG_VNODE))
#define lay_get_str_fast(L, v, p, l) am_val_get_str((L)->ctx, (v), (p), (l))
#endif

static int lay_charge(Lay *L, int64_t units) {
    return am_ctx_charge_work(L->ctx, units);
}

static int lay_alloc_nodes(Lay *L, uint32_t n, uint32_t *first) {
    uint64_t front = 64ULL + ((uint64_t)L->th->node_count + n) * sizeof(AmTNode);
    if (front + L->th->back_bytes > L->th->cap || (uint64_t)L->th->node_count + n > L->max_nodes) {
        return AM_ERR_FRAME_LIMIT;
    }
    *first = L->th->node_count;
    am_memset(&L->nodes[*first], 0, (size_t)n * sizeof(AmTNode));
    am_memset(&L->aux[*first], 0, (size_t)n * sizeof(LAux));
    L->th->node_count += n;
    return AM_OK;
}

static int lay_alloc_back(Lay *L, uint32_t bytes, uint32_t *off) {
    uint64_t need = am_align8(bytes);
    uint64_t front = 64ULL + (uint64_t)L->th->node_count * sizeof(AmTNode);
    if (front + L->th->back_bytes + need > L->th->cap) return AM_ERR_FRAME_LIMIT;
    L->th->back_bytes += (uint32_t)need;
    *off = L->th->cap - L->th->back_bytes;
    return AM_OK;
}

static bool lay_is_text(uint8_t k) {
    return k == AM_VIEW_TEXT || k == AM_VIEW_BUTTON || k == AM_VIEW_TEXT_FIELD;
}

static int lay_fill(Lay *L, uint32_t idx, const AmVNodeObj *vn, uint32_t parent,
                    uint32_t depth, bool in_row);

static int lay_fill_children(Lay *L, uint32_t idx, const AmVNodeObj *vn, uint32_t depth,
                             bool in_row) {
    if (vn->child_count == 0U) return AM_OK;
    uint32_t first;
    int rc = lay_alloc_nodes(L, vn->child_count, &first);
    if (rc != AM_OK) return rc;
    L->nodes[idx].first_child = first;
    L->nodes[idx].child_count = vn->child_count;
    for (uint32_t i = 0; i < vn->child_count; ++i) {
        AmVNodeObj *c = lay_get_vnode_fast(L, vn->children[i]);
        if (c == NULL) return AM_ERR_INVALID;
        rc = lay_fill(L, first + i, c, idx + 1U, depth + 1U, in_row);
        if (rc != AM_OK) return rc;
    }
    return AM_OK;
}

static int lay_fill(Lay *L, uint32_t idx, const AmVNodeObj *vn, uint32_t parent,
                    uint32_t depth, bool in_row) {
    if (depth > AM_MAX_TREE_DEPTH) return AM_ERR_INVALID;
    int rc = lay_charge(L, 1);
    if (rc != AM_OK) return rc;
    if (in_row && (vn->kind == AM_VIEW_LAZY_LIST || vn->kind == AM_VIEW_NATIVE)) {
        return AM_ERR_INVALID;
    }
    if (vn->kind == AM_VIEW_NATIVE && vn->child_count != 0U) {
        return AM_ERR_INVALID;
    }
    AmTNode *n = &L->nodes[idx];
    L->aux[idx].vn = vn;
    n->kind = vn->kind;
    n->key = vn->key;
    n->parent = parent;
    n->depth = (uint16_t)depth;
    n->field_id = vn->field_id;
    if (vn->kind == AM_VIEW_LAZY_LIST) {
        n->list_id = vn->list_id;
        n->total_items = vn->lazy_total_items;
        n->item_h = vn->lazy_item_h_q4;
        n->base_ov = vn->lazy_base_overscan;
        n->max_ov = vn->lazy_max_overscan;
    }
    n->req_jump_target = vn->scroll_target_y_q4;
    n->req_jump_seq = vn->scroll_jump_seq;

    /* props: single-pass filter + cached string provenance (0 stack array in recursive lay_fill) */
    if (vn->prop_count > 64U) return AM_ERR_INVALID;
    bool is_tf = vn->kind == AM_VIEW_TEXT_FIELD;
    bool is_native = vn->kind == AM_VIEW_NATIVE;
    uint32_t kept = 0;
    uint64_t keep_mask = 0;
    bool has_text = false;
    bool has_native_kind = false;
    for (uint32_t i = 0; i < vn->prop_count; ++i) {
        const AmPropEntry *e = &vn->props[i];
        if (!e->is_str) {
            if (e->i32_val == am_prop_i32_default(e->prop_id) &&
                (!is_tf || e->prop_id != AM_PROP_FIELD_ID) &&
                e->prop_id != AM_PROP_NAV_TRANSITION) {
                continue;
            }
            keep_mask |= (UINT64_C(1) << i);
            kept += 1U;
            continue;
        }
        if (e->prop_id == AM_PROP_NATIVE_KIND || e->prop_id == AM_PROP_NATIVE_CONFIG) {
            if (!is_native) return AM_ERR_INVALID;
        }
        const uint8_t *s = NULL;
        uint32_t l = 0;
        bool ok = lay_get_str_fast(L, e->str_val, &s, &l);
        L->prop_sp[i] = s;
        L->prop_sl[i] = l;
        if (!((is_tf && e->prop_id == AM_PROP_TEXT) || (ok && l != 0U))) continue;
        keep_mask |= (UINT64_C(1) << i);
        kept += 1U;
        if (e->prop_id == AM_PROP_TEXT) has_text = true;
        if (e->prop_id == AM_PROP_NATIVE_KIND) {
            if (!am_ascii_id_valid(s, l, AM_NATIVE_KIND_MAX_BYTES)) return AM_ERR_INVALID;
            has_native_kind = true;
        } else if (e->prop_id == AM_PROP_NATIVE_CONFIG) {
            uint32_t cap = (L->app->slab_bytes < 1024U * 1024U)
                ? AM_NATIVE_CONFIG_AGG_WIDGET
                : AM_NATIVE_CONFIG_AGG_LARGE;
            if (l > cap || L->agg_native_config_bytes > cap - l) return AM_ERR_OOM;
            L->agg_native_config_bytes += l;
        }
    }
    if (is_native && !has_native_kind) return AM_ERR_INVALID;
    bool inj_rev = is_tf;
    bool inj_text = is_tf && !has_text;
    bool inj_sch = vn->kind == AM_VIEW_SCROLL_VIEW;
    uint32_t pc = kept + (inj_rev ? 1U : 0U) + (inj_text ? 1U : 0U) + (inj_sch ? 1U : 0U);
    uint32_t block = 16U * pc + 8U * vn->bind_count;
    uint32_t off = 0;
    rc = lay_alloc_back(L, block, &off);
    if (rc != AM_OK) return rc;
    n = &L->nodes[idx];
    n->extra_off = off;
    n->prop_count = (uint16_t)pc;
    n->bind_count = vn->bind_count;
    AmTProp *tp = am_tree_props(L->tb, n);
    uint32_t w = 0;
    if (!inj_rev && !inj_sch && !inj_text) {
        /* Hot path (>98% of VNodes): copy only kept props directly via bitmask scan. */
        uint64_t km = keep_mask;
        while (km != 0U) {
#if defined(__clang__) || defined(__GNUC__)
            uint32_t i = (uint32_t)__builtin_ctzll(km);
#else
            uint32_t i = 0;
            while (((km >> i) & 1U) == 0U) i += 1U;
#endif
            km &= km - 1U;
            const AmPropEntry *e = &vn->props[i];
            tp[w].prop_id = e->prop_id;
            tp[w]._pad = 0;
            if (e->is_str) {
                const uint8_t *s = L->prop_sp[i];
                uint32_t l = L->prop_sl[i];
                tp[w].is_str = 1;
                tp[w].i32 = 0;
                tp[w].str_len = l;
                if (l != 0U) {
                    uint32_t soff;
                    rc = lay_alloc_back(L, l, &soff);
                    if (rc != AM_OK) return rc;
                    am_memcpy(L->tb + soff, s, l);
                    tp[w].str_off = soff;
                } else {
                    tp[w].str_off = 0;
                }
            } else {
                tp[w].is_str = 0;
                tp[w].i32 = e->i32_val;
                tp[w].str_off = 0;
                tp[w].str_len = 0;
            }
            w += 1U;
        }
    } else {
        bool rev_done = !inj_rev, sch_done = !inj_sch, text_done = !inj_text;
        for (uint32_t i = 0; i <= vn->prop_count; ++i) {
            uint16_t next_id = (i < vn->prop_count) ? vn->props[i].prop_id : 0xFFFFU;
            if (!rev_done && AM_PROP_TEXT_REV < next_id) {
                tp[w].prop_id = AM_PROP_TEXT_REV;
                tp[w].is_str = 0; tp[w]._pad = 0;
                tp[w].i32 = 1; tp[w].str_off = 0; tp[w].str_len = 0;
                w += 1U;
                rev_done = true;
            }
            if (!sch_done && AM_PROP_SCROLL_CONTENT_H < next_id) {
                tp[w].prop_id = AM_PROP_SCROLL_CONTENT_H;
                tp[w].is_str = 0; tp[w]._pad = 0;
                tp[w].i32 = 0; tp[w].str_off = 0; tp[w].str_len = 0;
                w += 1U;
                sch_done = true;
            }
            if (!text_done && AM_PROP_TEXT < next_id) {
                tp[w].prop_id = AM_PROP_TEXT;
                tp[w].is_str = 1; tp[w]._pad = 0;
                tp[w].i32 = 0; tp[w].str_off = 0; tp[w].str_len = 0;
                w += 1U;
                text_done = true;
            }
            if (i == vn->prop_count) break;
            if ((keep_mask & (UINT64_C(1) << i)) == 0U) continue;
            const AmPropEntry *e = &vn->props[i];
            tp[w].prop_id = e->prop_id;
            tp[w]._pad = 0;
            if (e->is_str) {
                const uint8_t *s = L->prop_sp[i];
                uint32_t l = L->prop_sl[i];
                tp[w].is_str = 1;
                tp[w].i32 = 0;
                tp[w].str_len = l;
                if (l != 0U) {
                    uint32_t soff;
                    rc = lay_alloc_back(L, l, &soff);
                    if (rc != AM_OK) return rc;
                    am_memcpy(L->tb + soff, s, l);
                    tp[w].str_off = soff;
                } else {
                    tp[w].str_off = 0;
                }
            } else {
                tp[w].is_str = 0;
                tp[w].i32 = e->i32_val;
                tp[w].str_off = 0;
                tp[w].str_len = 0;
            }
            w += 1U;
        }
    }
    if (vn->bind_count != 0U) {
        _Static_assert(sizeof(AmTBind) == sizeof(AmBindEntry) &&
                       offsetof(AmTBind, ev_kind) == offsetof(AmBindEntry, ev_kind) &&
                       offsetof(AmTBind, handler_id) == offsetof(AmBindEntry, handler_id),
                       "AmTBind and AmBindEntry layout must match");
        am_memcpy(am_tree_binds(L->tb, n), vn->binds, (size_t)vn->bind_count * sizeof(AmTBind));
    }
    if (vn->child_count == 0U) return AM_OK;
    return lay_fill_children(L, idx, vn, depth, in_row);
}

/* ========================================================================= */
/* Measurement requests                                                      */
/* ========================================================================= */

static void lay_text_key(Lay *L, const AmTNode *n, int32_t max_w, AmMKey *k) {
    /* Explicit scalar initializers avoid the store-to-load forwarding stall
     * triggered when am_memset(k, 0, 24) was immediately followed by partial
     * 16-bit writes to k->font_weight / k->max_lines / ...; the compiler now
     * stores every field once, in order, with no overlap. */
    k->font_id = 0;
    k->font_weight = 400;
    k->max_lines = 0;
    k->font_size_q4 = 224;
    k->max_w_q4 = max_w;
    k->text = NULL;
    k->text_len = 0;
    AmTProp *p = am_tree_props(L->tb, n);
    const AmTProp *text = NULL, *ph = NULL;
    for (uint32_t i = 0; i < n->prop_count; ++i) {
        uint16_t pid = p[i].prop_id;
        if (pid > AM_PROP_PLACEHOLDER) break;
        switch (pid) {
            case AM_PROP_FONT_WEIGHT: k->font_weight = (uint16_t)p[i].i32; break;
            case AM_PROP_FONT_SIZE_Q4: k->font_size_q4 = p[i].i32; break;
            case AM_PROP_MAX_LINES: k->max_lines = (uint16_t)p[i].i32; break;
            case AM_PROP_TEXT: text = &p[i]; break;
            case AM_PROP_PLACEHOLDER: ph = &p[i]; break;
            default: break;
        }
    }
    if ((text == NULL || text->str_len == 0U) && n->kind == AM_VIEW_TEXT_FIELD && ph != NULL) {
        text = ph;
    }
    if (text != NULL && text->str_len != 0U) {
        k->text = L->tb + text->str_off;
        k->text_len = (uint16_t)text->str_len;
    } else {
        k->text = L->tb;
        k->text_len = 0;
    }
}

/* Looks up a measurement; on miss enqueues a deduplicated AMMQ request.
 * Computes mk_hash() at most once per call and reuses the value for the LRU
 * cache probe, the pending-queue dedup and the enqueue write (used to hash
 * up to three times per text node). The hash is skipped entirely when both
 * the cache and the pending queue are empty (first-frame or post-flush), so
 * the cache-cold path is strictly cheaper than before. */
static bool lay_measure(Lay *L, const AmMKey *k, int32_t *w, int32_t *h) {
    AmApp *app = L->app;
    bool have_hash = false;
    uint64_t hs = 0;
    if (app->mcache_count != 0U) {
        hs = mk_hash(k);
        have_hash = true;
        if (mcache_lookup_h(app, k, hs, w, h)) {
            app->stats.measure_cache_hits += 1U;
            return true;
        }
    }
    L->misses += 1U;
    if (app->mreq_count != 0U && !have_hash) {
        hs = mk_hash(k);
        have_hash = true;
    }
    for (uint32_t i = 0; i < app->mreq_count; ++i) {
        AmMReq *r = &app->mreqs[i];
        if (r->hash == hs && r->text_len == k->text_len && r->font_id == k->font_id &&
            r->font_weight == k->font_weight && r->max_lines == k->max_lines &&
            r->font_size_q4 == k->font_size_q4 && r->max_w_q4 == k->max_w_q4 &&
            am_memcmp(app->mmq_buf + r->text_off, k->text, k->text_len) == 0) {
            return false;
        }
    }
    uint32_t need = 20U + k->text_len;
    if (app->mreq_count >= AM_MAX_MEASURE_BATCH || need > app->cfg.mmq_buf_bytes - L->mmq_pos) {
        L->batch_full = true;
        return false;
    }
    if (!have_hash) hs = mk_hash(k);
    AmMReq *r = &app->mreqs[app->mreq_count++];
    r->req_id = app->turn.next_req_id++;
    r->font_id = k->font_id;
    r->font_weight = k->font_weight;
    r->font_size_q4 = k->font_size_q4;
    r->max_w_q4 = k->max_w_q4;
    r->max_lines = k->max_lines;
    r->text_len = k->text_len;
    r->hash = hs;
    r->answered = 0;
    uint8_t *p = app->mmq_buf + L->mmq_pos;
    am_wr_u32(p, r->req_id);
    am_wr_u16(p + 4, r->font_id);
    am_wr_u16(p + 6, r->font_weight);
    am_wr_i32(p + 8, r->font_size_q4);
    am_wr_i32(p + 12, r->max_w_q4);
    am_wr_u16(p + 16, r->max_lines);
    am_wr_u16(p + 18, r->text_len);
    if (k->text_len != 0U) am_memcpy(p + 20, k->text, k->text_len);
    r->text_off = L->mmq_pos + 20U;
    L->mmq_pos += need;
    app->stats.measure_cache_misses += 1U;
    return false;
}

/* ========================================================================= */
/* Subtree layout passes                                                     */
/* ========================================================================= */

static int lay_check_q4(int64_t v) {
    return (v < 0 || v > AM_Q4_COORD_MAX) ? AM_ERR_OVERFLOW : AM_OK;
}

/* Fused Pass 1: collects Round-1 unconstrained text measurements in pre-order
 * and computes bottom-up intrinsic outer widths in the same traversal when
 * L->misses == 0 (eliminates a full redundant tree walk on warm frames while
 * preserving exact AMMQ request order and work-unit charges). */
static int lay_round1_iw(Lay *L, uint32_t idx) {
    AmTNode *n = &L->nodes[idx];
    LAux *x = &L->aux[idx];
    int rc = lay_charge(L, 1);
    if (rc != AM_OK) return rc;
    if (lay_is_text(n->kind)) {
        AmMKey k;
        lay_text_key(L, n, AM_Q4_COORD_MAX, &k);
        int32_t w = 0, h = 0;
        if (lay_measure(L, &k, &w, &h)) {
            x->tw1 = w;
            x->th1 = h;
            x->m1 = 1;
        }
    }
    const AmLayoutStyle *s = &x->vn->style;
    int64_t content = 0;
    for (uint32_t i = 0; i < n->child_count; ++i) {
        uint32_t c = n->first_child + i;
        if ((L->nodes[c].flags & AM_TN_ROW) != 0U) continue;
        if ((rc = lay_round1_iw(L, c)) != AM_OK) return rc;
        if (L->misses == 0U) {
            int64_t cw = L->aux[c].iw;
            if (n->kind == AM_VIEW_HSTACK) {
                content += cw + (i > 0U ? s->gap_q4 : 0);
            } else if (cw > content) {
                content = cw;
            }
            if ((rc = lay_check_q4(content)) != AM_OK) return rc;
        }
    }
    if (L->misses == 0U) {
        if (lay_is_text(n->kind)) content = x->tw1;
        if (n->kind == AM_VIEW_TOGGLE) content = AM_TOGGLE_W_Q4;
        int64_t b = (s->w_q4 >= 0) ? s->w_q4 : content + s->pad_left_q4 + s->pad_right_q4;
        if ((rc = lay_check_q4(b)) != AM_OK) return rc;
        x->bw = (int32_t)b;
        int32_t mx = s->max_w_q4 < s->min_w_q4 ? s->min_w_q4 : s->max_w_q4;
        x->iw = am_clamp_i32(x->bw, s->min_w_q4, mx);
    }
    return AM_OK;
}

static uint8_t lay_align(const AmLayoutStyle *parent, const AmLayoutStyle *child) {
    return child->align_self != 255U ? child->align_self : parent->align_items;
}

static int32_t lay_cross_size(const AmLayoutStyle *ps, const AmLayoutStyle *cs, int32_t fixed,
                              int32_t intrinsic, int32_t inner, int32_t mn, int32_t mx) {
    if (mx < mn) mx = mn;
    if (fixed >= 0) return am_clamp_i32(fixed, mn, mx);
    if (lay_align(ps, cs) == AM_ALIGN_STRETCH) return am_clamp_i32(inner, mn, mx);
    int32_t v = intrinsic < inner ? intrinsic : inner;
    return am_clamp_i32(v, mn, mx);
}

static int64_t lay_cross_pos(const AmLayoutStyle *ps, const AmLayoutStyle *cs, int64_t inner,
                             int64_t size) {
    switch (lay_align(ps, cs)) {
        case AM_ALIGN_CENTER: return am_floor_div(inner - size, 2);
        case AM_ALIGN_END: return inner - size;
        default: return 0;
    }
}

typedef struct {
    AmFlexItem *items;
    int64_t    *sizes;
    int64_t    *pos;
    uint8_t    *fl;
    uint32_t   *un;
} FlexTmp;

static int lay_flex_tmp(Lay *L, uint32_t n, FlexTmp *t) {
    AmArena *s = &L->app->scratch;
    size_t sz_items = am_align8(sizeof(AmFlexItem) * (size_t)n);
    size_t sz_sizes = 8U * (size_t)n;
    size_t sz_pos   = 8U * (size_t)n;
    size_t sz_un    = am_align8(4U * (size_t)n);
    size_t sz_fl    = am_align8((size_t)n);
    uint8_t *p = (uint8_t *)am_arena_alloc_raw(s, sz_items + sz_sizes + sz_pos + sz_un + sz_fl);
    if (p == NULL) return AM_ERR_OOM;
    t->items = (AmFlexItem *)(void *)p; p += sz_items;
    t->sizes = (int64_t *)(void *)p;    p += sz_sizes;
    t->pos   = (int64_t *)(void *)p;    p += sz_pos;
    t->un    = (uint32_t *)(void *)p;   p += sz_un;
    t->fl    = p;
    return AM_OK;
}

/* Cross-axis line placement (align-content + WRAP_REVERSE) shared by wrapped HSTACK/VSTACK.
 * Zero division-by-zero: nlines == 0 returns immediately; SPACE_BETWEEN with nlines <= 1
 * yields offset 0, gap 0. */
static void lay_place_lines(uint8_t ac, uint8_t wrap, int64_t cross_avail, int64_t gap,
                            const int64_t *line_sizes, uint32_t nlines,
                            int64_t *out_pos, int64_t *out_sz) {
    if (nlines == 0U) return;
    int64_t sum = 0;
    for (uint32_t l = 0U; l < nlines; ++l) {
        out_sz[l] = line_sizes[l];
        sum += line_sizes[l];
    }
    int64_t used = sum + gap * (int64_t)(nlines - 1U);
    int64_t extra = cross_avail - used;
    if (ac == 5U /* STRETCH */ && extra > 0) {
        int64_t q = extra / (int64_t)nlines;
        int64_t r = extra % (int64_t)nlines;
        for (uint32_t l = 0U; l < nlines; ++l) {
            out_sz[l] += q + ((int64_t)l < r ? 1 : 0);
        }
        extra = 0;
    }
    int64_t start = 0;
    int64_t step_gap = gap;
    int64_t rem = 0;
    if (extra > 0) {
        if (ac == 1U /* CENTER */) {
            start = extra / 2;
        } else if (ac == 2U /* END */) {
            start = extra;
        } else if (ac == 3U /* SPACE_BETWEEN */ && nlines > 1U) {
            step_gap = gap + extra / (int64_t)(nlines - 1U);
            rem = extra % (int64_t)(nlines - 1U);
        } else if (ac == 4U /* SPACE_AROUND */) {
            int64_t slot = extra / (int64_t)nlines;
            start = slot / 2;
            step_gap = gap + slot;
            rem = extra % (int64_t)nlines;
        }
    }
    int64_t cur = start;
    for (uint32_t ord = 0U; ord < nlines; ++ord) {
        uint32_t l = (wrap == 2U /* WRAP_REVERSE */) ? (nlines - 1U - ord) : ord;
        out_pos[l] = cur;
        cur += out_sz[l] + step_gap + ((int64_t)ord < rem ? 1 : 0);
    }
}

static void lay_mirror_rtl_children(Lay *L, uint32_t idx) {
    AmTNode *n = &L->nodes[idx];
    uint32_t cn = n->child_count;
    for (uint32_t i = 0U; i < cn; ++i) {
        AmTNode *c = &L->nodes[n->first_child + i];
        int64_t rx = (int64_t)n->w - (int64_t)c->x - (int64_t)c->w;
        if (rx < 0) rx = 0;
        if (rx > AM_Q4_COORD_MAX) rx = AM_Q4_COORD_MAX;
        c->x = (int32_t)rx;
    }
}

static int lay_assign_w(Lay *L, uint32_t idx, int32_t W) {
    AmTNode *n = &L->nodes[idx];
    const AmLayoutStyle *s = &L->aux[idx].vn->style;
    n->w = W;
    int32_t inner = W - s->pad_left_q4 - s->pad_right_q4;
    if (inner < 0) inner = 0;
    uint32_t cn = n->child_count;
    if (cn == 0U || n->kind == AM_VIEW_LAZY_LIST) return AM_OK;
    int rc;
    if (n->kind == AM_VIEW_HSTACK) {
        uint8_t wrap = am_layout_flags_wrap(s->layout_flags);
        size_t mark = L->app->scratch.used;
        FlexTmp t;
        if ((rc = lay_flex_tmp(L, cn, &t)) != AM_OK) return rc;
        for (uint32_t i = 0; i < cn; ++i) {
            uint32_t c = n->first_child + i;
            const AmLayoutStyle *cs = &L->aux[c].vn->style;
            t.items[i].base = cs->flex_basis_q4 >= 0 ? cs->flex_basis_q4 : L->aux[c].bw;
            t.items[i].min = cs->min_w_q4;
            t.items[i].max = cs->max_w_q4;
            t.items[i].grow = cs->flex_grow;
            t.items[i].shrink = cs->flex_shrink;
        }
        if (wrap == 0U) {
            int64_t gaps = (int64_t)s->gap_q4 * (int64_t)(cn - 1U);
            rc = am_flex_resolve(t.items, cn, inner, gaps, t.sizes, t.fl, t.un, &L->ctx->work);
            if (rc != AM_OK) return am_ctx_fail(L->ctx, rc);
            for (uint32_t i = 0; i < cn; ++i) {
                if ((rc = lay_check_q4(t.sizes[i])) != AM_OK) return rc;
                uint32_t c = n->first_child + i;
                if (L->nodes[c].child_count == 0U) {
                    L->nodes[c].w = (int32_t)t.sizes[i];
                } else if ((rc = lay_assign_w(L, c, (int32_t)t.sizes[i])) != AM_OK) {
                    return rc;
                }
            }
        } else {
            /* Pass 1 greedy line partition against inner width; persist line index in LAux
             * and finalize per-line widths BEFORE Pass 2 height measurement. */
            uint32_t line_idx = 0U;
            uint32_t line_start = 0U;
            int64_t cur_w = 0;
            for (uint32_t i = 0; i < cn; ++i) {
                int64_t mx = t.items[i].max < t.items[i].min ? t.items[i].min : t.items[i].max;
                int64_t bw = t.items[i].base;
                if (bw < t.items[i].min) bw = t.items[i].min;
                if (bw > mx) bw = mx;
                if (i > line_start && cur_w + (int64_t)s->gap_q4 + bw > (int64_t)inner) {
                    uint32_t ln = i - line_start;
                    int64_t lgaps = (int64_t)s->gap_q4 * (int64_t)(ln - 1U);
                    rc = am_flex_resolve(&t.items[line_start], ln, inner, lgaps,
                                         &t.sizes[line_start], t.fl, t.un, &L->ctx->work);
                    if (rc != AM_OK) return am_ctx_fail(L->ctx, rc);
                    line_idx++;
                    if (line_idx > 65535U) return AM_ERR_FRAME_LIMIT;
                    line_start = i;
                    cur_w = bw;
                } else {
                    cur_w += (i > line_start ? (int64_t)s->gap_q4 : 0) + bw;
                }
                L->aux[n->first_child + i].wrap_line = (uint16_t)line_idx;
            }
            {
                uint32_t ln = cn - line_start;
                int64_t lgaps = (int64_t)s->gap_q4 * (int64_t)(ln - 1U);
                rc = am_flex_resolve(&t.items[line_start], ln, inner, lgaps,
                                     &t.sizes[line_start], t.fl, t.un, &L->ctx->work);
                if (rc != AM_OK) return am_ctx_fail(L->ctx, rc);
            }
            for (uint32_t i = 0; i < cn; ++i) {
                if ((rc = lay_check_q4(t.sizes[i])) != AM_OK) return rc;
                if ((rc = lay_assign_w(L, n->first_child + i, (int32_t)t.sizes[i])) != AM_OK) return rc;
            }
        }
        L->app->scratch.used = mark;
        return AM_OK;
    }
    for (uint32_t i = 0; i < cn; ++i) {
        uint32_t c = n->first_child + i;
        const AmLayoutStyle *cs = &L->aux[c].vn->style;
        int32_t cw = lay_cross_size(s, cs, cs->w_q4, L->aux[c].iw, inner, cs->min_w_q4, cs->max_w_q4);
        if (L->nodes[c].child_count == 0U) {
            L->nodes[c].w = cw;
        } else if ((rc = lay_assign_w(L, c, cw)) != AM_OK) {
            return rc;
        }
    }
    return AM_OK;
}

/* Fused Pass 2: collects Round-2 width-constrained text measurements in pre-order
 * and computes bottom-up intrinsic outer heights in the same traversal when
 * L->misses == 0. */
static int lay_round2_ih(Lay *L, uint32_t idx) {
    AmTNode *n = &L->nodes[idx];
    LAux *x = &L->aux[idx];
    int rc = lay_charge(L, 1);
    if (rc != AM_OK) return rc;
    const AmLayoutStyle *s = &x->vn->style;
    if (lay_is_text(n->kind)) {
        int32_t cw = n->w - s->pad_left_q4 - s->pad_right_q4;
        if (cw < 0) cw = 0;
        if (x->tw1 > cw) {
            AmMKey k;
            lay_text_key(L, n, cw, &k);
            int32_t w = 0, h = 0;
            if (lay_measure(L, &k, &w, &h)) {
                x->tw2 = w;
                x->th2 = h;
                x->m2 = 1;
            }
        } else {
            x->tw2 = x->tw1;
            x->th2 = x->th1;
            x->m2 = 1;
        }
    }
    int64_t content = 0;
    bool column = n->kind == AM_VIEW_VSTACK || n->kind == AM_VIEW_SCROLL_VIEW;
    bool wrapped_hstack = (n->kind == AM_VIEW_HSTACK && am_layout_flags_wrap(s->layout_flags) != 0U && n->child_count > 0U);
    int64_t cur_line_h = 0;
    uint32_t prev_line = 0U;
    for (uint32_t i = 0; i < n->child_count; ++i) {
        uint32_t c = n->first_child + i;
        if ((L->nodes[c].flags & AM_TN_ROW) != 0U) continue;
        if ((rc = lay_round2_ih(L, c)) != AM_OK) return rc;
        if (L->misses == 0U) {
            int64_t ch = L->aux[c].ih;
            if (wrapped_hstack) {
                uint32_t ln = L->aux[c].wrap_line;
                if (i == 0U) {
                    prev_line = ln;
                    cur_line_h = ch;
                } else if (ln != prev_line) {
                    content += cur_line_h + (prev_line > 0U ? s->gap_q4 : 0);
                    prev_line = ln;
                    cur_line_h = ch;
                } else if (ch > cur_line_h) {
                    cur_line_h = ch;
                }
            } else if (column) {
                content += ch + (i > 0U ? s->gap_q4 : 0);
            } else if (ch > content) {
                content = ch;
            }
            if ((rc = lay_check_q4(content)) != AM_OK) return rc;
        }
    }
    if (L->misses == 0U) {
        if (wrapped_hstack && n->child_count > 0U) {
            content += cur_line_h + (prev_line > 0U ? s->gap_q4 : 0);
            if ((rc = lay_check_q4(content)) != AM_OK) return rc;
        }
        if (lay_is_text(n->kind)) content = x->th2;
        if (n->kind == AM_VIEW_TOGGLE) content = AM_TOGGLE_H_Q4;
        int64_t b = (s->h_q4 >= 0) ? s->h_q4 : content + s->pad_top_q4 + s->pad_bot_q4;
        if ((rc = lay_check_q4(b)) != AM_OK) return rc;
        x->bh = (int32_t)b;
        int32_t mx = s->max_h_q4 < s->min_h_q4 ? s->min_h_q4 : s->max_h_q4;
        x->ih = am_clamp_i32(x->bh, s->min_h_q4, mx);
    }
    return AM_OK;
}

static int lay_set_xy(AmTNode *c, int64_t x, int64_t y) {
    if (x < AM_Q4_COORD_MIN || x > AM_Q4_COORD_MAX || y < AM_Q4_COORD_MIN || y > AM_Q4_COORD_MAX) {
        return AM_ERR_OVERFLOW;
    }
    c->x = (int32_t)x;
    c->y = (int32_t)y;
    return AM_OK;
}

static int lay_assign_h(Lay *L, uint32_t idx, int32_t H) {
    AmTNode *n = &L->nodes[idx];
    const AmLayoutStyle *s = &L->aux[idx].vn->style;
    n->h = H;
    int32_t iw = n->w - s->pad_left_q4 - s->pad_right_q4;
    int32_t ih = H - s->pad_top_q4 - s->pad_bot_q4;
    if (iw < 0) iw = 0;
    if (ih < 0) ih = 0;
    uint32_t cn = n->child_count;
    int rc;
    if (n->kind == AM_VIEW_LAZY_LIST) return AM_OK;
    if (n->kind == AM_VIEW_SCROLL_VIEW) {
        int64_t y = s->pad_top_q4, max_bottom = 0;
        for (uint32_t i = 0; i < cn; ++i) {
            uint32_t c = n->first_child + i;
            const AmLayoutStyle *cs = &L->aux[c].vn->style;
            int32_t ch = L->aux[c].ih;
            if ((rc = lay_assign_h(L, c, ch)) != AM_OK) return rc;
            int64_t x = s->pad_left_q4 + lay_cross_pos(s, cs, iw, L->nodes[c].w);
            if ((rc = lay_set_xy(&L->nodes[c], x, y)) != AM_OK) return rc;
            if (y + ch > max_bottom) max_bottom = y + ch;
            if (i + 1U < cn) {
                y += ch + s->gap_q4;
                if (y > AM_Q4_COORD_MAX) return AM_ERR_OVERFLOW;
            }
        }
        int64_t pads = (int64_t)s->pad_top_q4 + s->pad_bot_q4;
        int64_t content = (cn == 0U) ? pads : (max_bottom + s->pad_bot_q4 > pads ? max_bottom + s->pad_bot_q4 : pads);
        if ((rc = lay_check_q4(content)) != AM_OK) return rc;
        if (content * (int64_t)L->app->turn.vp.scale > AM_PHYS_SCROLL_MAX_PX * 256) return AM_ERR_OVERFLOW;
        n = &L->nodes[idx];
        n->content_h = content;
        AmTProp *pp = am_tree_find_prop(L->tb, n, AM_PROP_SCROLL_CONTENT_H);
        if (pp != NULL) pp->i32 = (int32_t)content;
        if (am_layout_flags_rtl(s->layout_flags) != 0U) lay_mirror_rtl_children(L, idx);
        return AM_OK;
    }
    if (cn == 0U) return AM_OK;
    if (n->kind == AM_VIEW_VSTACK || n->kind == AM_VIEW_HSTACK) {
        bool vertical = n->kind == AM_VIEW_VSTACK;
        uint8_t wrap = am_layout_flags_wrap(s->layout_flags);
        uint8_t ac = am_layout_flags_align_content(s->layout_flags);
        bool do_wrap = (wrap != 0U) && (!vertical || s->h_q4 >= 0);
        size_t mark = L->app->scratch.used;
        FlexTmp t;
        if ((rc = lay_flex_tmp(L, cn, &t)) != AM_OK) return rc;
        if (!do_wrap) {
            for (uint32_t i = 0; i < cn; ++i) {
                uint32_t c = n->first_child + i;
                const AmLayoutStyle *cs = &L->aux[c].vn->style;
                if (vertical) {
                    t.items[i].base = cs->flex_basis_q4 >= 0 ? cs->flex_basis_q4 : L->aux[c].bh;
                    t.items[i].min = cs->min_h_q4;
                    t.items[i].max = cs->max_h_q4;
                    t.items[i].grow = cs->flex_grow;
                    t.items[i].shrink = cs->flex_shrink;
                } else {
                    t.sizes[i] = L->nodes[c].w;
                }
            }
            int64_t gaps = (int64_t)s->gap_q4 * (int64_t)(cn - 1U);
            if (vertical) {
                rc = am_flex_resolve(t.items, cn, ih, gaps, t.sizes, t.fl, t.un, &L->ctx->work);
                if (rc != AM_OK) return am_ctx_fail(L->ctx, rc);
            }
            am_flex_positions(t.sizes, cn, vertical ? ih : iw, s->gap_q4, s->justify, t.pos);
            for (uint32_t i = 0; i < cn; ++i) {
                uint32_t c = n->first_child + i;
                const AmLayoutStyle *cs = &L->aux[c].vn->style;
                int32_t chh;
                int64_t x, y;
                if (vertical) {
                    if ((rc = lay_check_q4(t.sizes[i])) != AM_OK) return rc;
                    chh = (int32_t)t.sizes[i];
                    x = s->pad_left_q4 + lay_cross_pos(s, cs, iw, L->nodes[c].w);
                    y = s->pad_top_q4 + t.pos[i];
                } else {
                    chh = lay_cross_size(s, cs, cs->h_q4, L->aux[c].ih, ih, cs->min_h_q4, cs->max_h_q4);
                    x = s->pad_left_q4 + t.pos[i];
                    y = s->pad_top_q4 + lay_cross_pos(s, cs, ih, chh);
                }
                if (L->nodes[c].child_count == 0U && L->nodes[c].kind != AM_VIEW_SCROLL_VIEW) {
                    L->nodes[c].h = chh;
                } else if ((rc = lay_assign_h(L, c, chh)) != AM_OK) {
                    return rc;
                }
                if ((rc = lay_set_xy(&L->nodes[c], x, y)) != AM_OK) return rc;
            }
        } else if (!vertical) {
            /* Wrapped HSTACK: strictly reuse persisted Pass-1 wrap_line boundaries! */
            uint32_t nlines = (uint32_t)L->aux[n->first_child + cn - 1U].wrap_line + 1U;
            if ((rc = lay_charge(L, (int64_t)nlines)) != AM_OK) return rc;
            int64_t *lh = (int64_t *)am_arena_alloc_raw(&L->app->scratch, (size_t)nlines * sizeof(int64_t));
            int64_t *ly = (int64_t *)am_arena_alloc_raw(&L->app->scratch, (size_t)nlines * sizeof(int64_t));
            int64_t *lsz = (int64_t *)am_arena_alloc_raw(&L->app->scratch, (size_t)nlines * sizeof(int64_t));
            if (lh == NULL || ly == NULL || lsz == NULL) return AM_ERR_OOM;
            for (uint32_t l = 0U; l < nlines; ++l) lh[l] = 0;
            for (uint32_t i = 0U; i < cn; ++i) {
                uint32_t c = n->first_child + i;
                uint32_t ln = L->aux[c].wrap_line;
                if (ln < nlines && L->aux[c].ih > lh[ln]) lh[ln] = L->aux[c].ih;
                t.sizes[i] = L->nodes[c].w;
            }
            lay_place_lines(ac, wrap, ih, s->gap_q4, lh, nlines, ly, lsz);
            uint32_t i = 0U;
            while (i < cn) {
                uint32_t ln = L->aux[n->first_child + i].wrap_line;
                uint32_t j = i + 1U;
                while (j < cn && L->aux[n->first_child + j].wrap_line == ln) j++;
                am_flex_positions(&t.sizes[i], j - i, iw, s->gap_q4, s->justify, &t.pos[i]);
                int64_t line_cross = lsz[ln] > AM_Q4_COORD_MAX ? AM_Q4_COORD_MAX : lsz[ln];
                for (uint32_t k = i; k < j; ++k) {
                    uint32_t c = n->first_child + k;
                    const AmLayoutStyle *cs = &L->aux[c].vn->style;
                    int32_t chh = lay_cross_size(s, cs, cs->h_q4, L->aux[c].ih,
                                                 (int32_t)line_cross, cs->min_h_q4, cs->max_h_q4);
                    int64_t x = (int64_t)s->pad_left_q4 + t.pos[k];
                    int64_t y = (int64_t)s->pad_top_q4 + ly[ln] + lay_cross_pos(s, cs, line_cross, chh);
                    if ((rc = lay_assign_h(L, c, chh)) != AM_OK) return rc;
                    if ((rc = lay_set_xy(&L->nodes[c], x, y)) != AM_OK) return rc;
                }
                i = j;
            }
        } else {
            /* Wrapped explicit-height VSTACK: partition vertical columns against ih without mutating child widths! */
            uint32_t *c_col = (uint32_t *)am_arena_alloc_raw(&L->app->scratch, (size_t)cn * sizeof(uint32_t));
            if (c_col == NULL) return AM_ERR_OOM;
            uint32_t ncols = 0U;
            uint32_t col_start = 0U;
            int64_t cur_h = 0;
            for (uint32_t i = 0U; i < cn; ++i) {
                uint32_t c = n->first_child + i;
                const AmLayoutStyle *cs = &L->aux[c].vn->style;
                t.items[i].base = cs->flex_basis_q4 >= 0 ? cs->flex_basis_q4 : L->aux[c].bh;
                t.items[i].min = cs->min_h_q4;
                t.items[i].max = cs->max_h_q4;
                t.items[i].grow = cs->flex_grow;
                t.items[i].shrink = cs->flex_shrink;
                int64_t mx = t.items[i].max < t.items[i].min ? t.items[i].min : t.items[i].max;
                int64_t bh = t.items[i].base;
                if (bh < t.items[i].min) bh = t.items[i].min;
                if (bh > mx) bh = mx;
                if (i > col_start && cur_h + (int64_t)s->gap_q4 + bh > (int64_t)ih) {
                    uint32_t ln = i - col_start;
                    int64_t lgaps = (int64_t)s->gap_q4 * (int64_t)(ln - 1U);
                    rc = am_flex_resolve(&t.items[col_start], ln, ih, lgaps,
                                         &t.sizes[col_start], t.fl, t.un, &L->ctx->work);
                    if (rc != AM_OK) return am_ctx_fail(L->ctx, rc);
                    am_flex_positions(&t.sizes[col_start], ln, ih, s->gap_q4, s->justify, &t.pos[col_start]);
                    ncols++;
                    col_start = i;
                    cur_h = bh;
                } else {
                    cur_h += (i > col_start ? (int64_t)s->gap_q4 : 0) + bh;
                }
                c_col[i] = ncols;
            }
            {
                uint32_t ln = cn - col_start;
                int64_t lgaps = (int64_t)s->gap_q4 * (int64_t)(ln - 1U);
                rc = am_flex_resolve(&t.items[col_start], ln, ih, lgaps,
                                     &t.sizes[col_start], t.fl, t.un, &L->ctx->work);
                if (rc != AM_OK) return am_ctx_fail(L->ctx, rc);
                am_flex_positions(&t.sizes[col_start], ln, ih, s->gap_q4, s->justify, &t.pos[col_start]);
            }
            ncols++;
            if ((rc = lay_charge(L, (int64_t)ncols)) != AM_OK) return rc;
            int64_t *cw = (int64_t *)am_arena_alloc_raw(&L->app->scratch, (size_t)ncols * sizeof(int64_t));
            int64_t *cx = (int64_t *)am_arena_alloc_raw(&L->app->scratch, (size_t)ncols * sizeof(int64_t));
            int64_t *csz = (int64_t *)am_arena_alloc_raw(&L->app->scratch, (size_t)ncols * sizeof(int64_t));
            if (cw == NULL || cx == NULL || csz == NULL) return AM_ERR_OOM;
            for (uint32_t l = 0U; l < ncols; ++l) cw[l] = 0;
            for (uint32_t i = 0U; i < cn; ++i) {
                uint32_t c = n->first_child + i;
                if (L->nodes[c].w > cw[c_col[i]]) cw[c_col[i]] = L->nodes[c].w;
            }
            lay_place_lines(ac, wrap, iw, s->gap_q4, cw, ncols, cx, csz);
            for (uint32_t i = 0U; i < cn; ++i) {
                uint32_t c = n->first_child + i;
                const AmLayoutStyle *cs = &L->aux[c].vn->style;
                if ((rc = lay_check_q4(t.sizes[i])) != AM_OK) return rc;
                int32_t chh = (int32_t)t.sizes[i];
                uint32_t l = c_col[i];
                int64_t x = (int64_t)s->pad_left_q4 + cx[l] + lay_cross_pos(s, cs, csz[l], L->nodes[c].w);
                int64_t y = (int64_t)s->pad_top_q4 + t.pos[i];
                if ((rc = lay_assign_h(L, c, chh)) != AM_OK) return rc;
                if ((rc = lay_set_xy(&L->nodes[c], x, y)) != AM_OK) return rc;
            }
        }
        L->app->scratch.used = mark;
        if (am_layout_flags_rtl(s->layout_flags) != 0U) lay_mirror_rtl_children(L, idx);
        return AM_OK;
    }
    /* ZSTACK / BOX overlay */
    for (uint32_t i = 0; i < cn; ++i) {
        uint32_t c = n->first_child + i;
        const AmLayoutStyle *cs = &L->aux[c].vn->style;
        int32_t chh = lay_cross_size(s, cs, cs->h_q4, L->aux[c].ih, ih, cs->min_h_q4, cs->max_h_q4);
        if (L->nodes[c].child_count == 0U && L->nodes[c].kind != AM_VIEW_SCROLL_VIEW) {
            L->nodes[c].h = chh;
        } else if ((rc = lay_assign_h(L, c, chh)) != AM_OK) {
            return rc;
        }
        int64_t x = s->pad_left_q4 + lay_cross_pos(s, cs, iw, L->nodes[c].w);
        int64_t y = s->pad_top_q4 + lay_cross_pos(s, cs, ih, chh);
        if ((rc = lay_set_xy(&L->nodes[c], x, y)) != AM_OK) return rc;
    }
    if (am_layout_flags_rtl(s->layout_flags) != 0U) lay_mirror_rtl_children(L, idx);
    return AM_OK;
}

typedef struct {
    uint32_t idx;
    int32_t  x, y, w, h;
} LRoot;

/* Runs fused measurement rounds + layout passes over a set of independent roots. */
static int lay_subtrees(Lay *L, const LRoot *roots, uint32_t nr) {
    int rc;
    L->misses = 0;
    for (uint32_t i = 0; i < nr; ++i) {
        if ((rc = lay_round1_iw(L, roots[i].idx)) != AM_OK) return rc;
    }
    if (L->misses != 0U) {
        L->round = 1;
        return AM_STATUS_MEASURE_PENDING;
    }
    for (uint32_t i = 0; i < nr; ++i) {
        if ((rc = lay_assign_w(L, roots[i].idx, roots[i].w)) != AM_OK) return rc;
    }
    for (uint32_t i = 0; i < nr; ++i) {
        if ((rc = lay_round2_ih(L, roots[i].idx)) != AM_OK) return rc;
    }
    if (L->misses != 0U) {
        L->round = 2;
        return AM_STATUS_MEASURE_PENDING;
    }
    for (uint32_t i = 0; i < nr; ++i) {
        if ((rc = lay_assign_h(L, roots[i].idx, roots[i].h)) != AM_OK) return rc;
        if ((rc = lay_set_xy(&L->nodes[roots[i].idx], roots[i].x, roots[i].y)) != AM_OK) return rc;
    }
    return AM_OK;
}

/* ========================================================================= */
/* View result -> tree                                                       */
/* ========================================================================= */

static int lay_build_roots(Lay *L, AmVal view) {
    AmExecCtx *ctx = L->ctx;
    AmVal main = AM_NIL;
    AmVal *el = NULL;
    uint32_t n = 0;
    if (am_val_tag(view) == AM_TAG_VNODE) {
        main = view;
    } else if (am_val_get_vec(ctx, view, &el, &n)) {
        if (n == 0U || n > 1U + AM_MAX_PRESENT_DEPTH) return AM_ERR_INVALID;
        main = el[0];
    } else if (view != AM_NIL) {
        return AM_ERR_INVALID;
    }
    int rc;
    if (main != AM_NIL) {
        AmVNodeObj *vn = (AmVNodeObj *)am_val_obj(ctx, main, AM_TAG_VNODE);
        if (vn == NULL) return AM_ERR_INVALID;
        uint32_t idx;
        if ((rc = lay_alloc_nodes(L, 1, &idx)) != AM_OK) return rc;
        if ((rc = lay_fill(L, idx, vn, 0, 1, false)) != AM_OK) return rc;
        L->th->main_root = idx + 1U;
    }
    uint32_t screens = n > 0U ? n - 1U : 0U;
    if (screens == 0U) return AM_OK;
    uint32_t poff;
    if ((rc = lay_alloc_back(L, 16U * screens, &poff)) != AM_OK) return rc;
    L->th->present_off = poff;
    L->th->present_count = screens;
    for (uint32_t i = 0; i < screens; ++i) {
        AmVal *se;
        uint32_t sn;
        int64_t sid, pk;
        const uint8_t *title;
        uint32_t tl;
        if (!am_val_get_vec(ctx, el[i + 1U], &se, &sn) || sn != 4U) return AM_ERR_INVALID;
        if (!am_val_get_i64(se[0], &sid) || sid < 0 || sid > INT64_C(0xFFFFFFFF)) return AM_ERR_INVALID;
        if (!am_val_get_i64(se[1], &pk) || pk < AM_PRES_NAV || pk > AM_PRES_ALERT) return AM_ERR_INVALID;
        if (!am_val_get_str(ctx, se[2], &title, &tl) || tl > AM_STR_MAX_BYTES) return AM_ERR_INVALID;
        AmVNodeObj *vn = (AmVNodeObj *)am_val_obj(ctx, se[3], AM_TAG_VNODE);
        if (vn == NULL) return AM_ERR_INVALID;
        for (uint32_t j = 0; j < i; ++j) {
            AmTPresent *pj = (AmTPresent *)(void *)(L->tb + poff + 16U * j);
            if (pj->screen_id == (uint32_t)sid) return AM_ERR_DUP_KEY;
        }
        uint32_t toff = 0;
        if (tl != 0U) {
            if ((rc = lay_alloc_back(L, tl, &toff)) != AM_OK) return rc;
            am_memcpy(L->tb + toff, title, tl);
        }
        uint32_t idx;
        if ((rc = lay_alloc_nodes(L, 1, &idx)) != AM_OK) return rc;
        if ((rc = lay_fill(L, idx, vn, 0, 1, false)) != AM_OK) return rc;
        AmTPresent *p = (AmTPresent *)(void *)(L->tb + poff + 16U * i);
        am_memset(p, 0, sizeof(*p));
        p->screen_id = (uint32_t)sid;
        p->root = idx + 1U;
        p->pres_kind = (uint8_t)pk;
        p->title_len = (uint16_t)tl;
        p->title_off = toff;
    }
    return AM_OK;
}

static uint32_t lay_old_list(const Lay *L, uint32_t list_id) {
    if (L->old_list_cap == 0U) return 0;
    uint32_t mask = L->old_list_cap - 1U;
    uint32_t s = (list_id * 2654435761U) & mask;
    for (uint32_t p = 0; p < L->old_list_cap; ++p) {
        uint32_t v = L->old_list_ht[(s + p) & mask];
        if (v == 0U) return 0;
        const AmTNode *on = &am_tree_nodes(L->ob)[v - 1U];
        if (on->list_id == list_id) return v;
    }
    return 0;
}

static int lay_index_old_lists(Lay *L) {
    L->old_list_cap = 0;
    L->old_list_ht = NULL;
    if (L->ob == NULL) return AM_OK;
    AmTreeHdr *oh = am_tree_hdr(L->ob);
    AmTNode *on = am_tree_nodes(L->ob);
    uint32_t lists = 0;
    for (uint32_t i = 0; i < oh->node_count; ++i) {
        if (on[i].kind == AM_VIEW_LAZY_LIST) lists += 1U;
    }
    if (lists == 0U) return AM_OK;
    uint32_t cap = 16;
    while (cap < lists * 2U) cap <<= 1;
    L->old_list_ht = (uint32_t *)am_arena_alloc_raw(&L->app->scratch, 4U * (size_t)cap);
    if (L->old_list_ht == NULL) return AM_ERR_OOM;
    am_memset(L->old_list_ht, 0, 4U * (size_t)cap);
    L->old_list_cap = cap;
    uint32_t mask = cap - 1U;
    for (uint32_t i = 0; i < oh->node_count; ++i) {
        if (on[i].kind != AM_VIEW_LAZY_LIST) continue;
        uint32_t s = (on[i].list_id * 2654435761U) & mask;
        while (L->old_list_ht[s] != 0U) s = (s + 1U) & mask;
        L->old_list_ht[s] = i + 1U;
    }
    return AM_OK;
}

static const AmStagedScroll *lay_staged_scroll(const AmApp *app, uint32_t list_id) {
    for (uint32_t i = 0; i < app->turn.staged_scroll_count; ++i) {
        if (app->staged_scroll[i].list_id == list_id) return &app->staged_scroll[i];
    }
    return NULL;
}

static int lay_lists(Lay *L, uint32_t main_count) {
    AmApp *app = L->app;
    int rc;
    AmCodeSlot *slot = &app->code[app->turn.staged_code_slot];
    for (uint32_t i = 0; i < main_count; ++i) {
        AmTNode *n = &L->nodes[i];
        if (n->kind != AM_VIEW_LAZY_LIST) continue;
        AmLazyIn in;
        am_memset(&in, 0, sizeof(in));
        in.total = n->total_items;
        in.item_h = n->item_h;
        in.viewport_h = n->h;
        in.display_scale = app->turn.vp.scale;
        in.base_ov = n->base_ov;
        in.max_ov = n->max_ov;
        in.req_jump_seq = n->req_jump_seq;
        in.req_jump_target = n->req_jump_target;
        uint32_t ov = lay_old_list(L, n->list_id);
        uint32_t sample = 0;
        if (ov != 0U) {
            const AmTNode *o = &am_tree_nodes(L->ob)[ov - 1U];
            in.committed_eff = o->eff_scroll;
            in.committed_max_scroll = o->max_scroll;
            in.committed_jump_seq = o->jump_seq;
            in.velocity = 0;
            sample = o->last_sample_seq;
        }
        const AmStagedScroll *ss = lay_staged_scroll(app, n->list_id);
        if (ss != NULL) {
            in.committed_eff = ss->scroll_y;
            in.velocity = ss->velocity;
            sample = ss->sample_seq;
        }
        AmLazyOut out;
        rc = lazy_compute_window_inner(&in, &out);
        if (rc != AM_OK) return rc;
        n->first_idx = out.first_idx;
        n->end_idx = out.end_idx;
        n->content_h = out.content_h;
        n->max_scroll = out.max_scroll;
        n->eff_scroll = out.clamped_scroll;
        n->jump_seq = out.staged_jump_seq;
        n->velocity = in.velocity;
        n->last_sample_seq = sample;
        n->flags = (uint8_t)(n->flags & ~(AM_TN_GEN_BUMP | AM_TN_NEW_JUMP | AM_TN_HAS_STAGED));
        if (out.gen_bumped) n->flags |= AM_TN_GEN_BUMP;
        if (out.new_jump) n->flags |= AM_TN_NEW_JUMP;
        if (ss != NULL) n->flags |= AM_TN_HAS_STAGED;
        if (sample >= AM_ROLLOVER_LIMIT) n->flags |= AM_TN_GEN_BUMP;
        uint32_t rows = out.end_idx - out.first_idx;
        if (n->total_items > 0U && !am_engine_has_render_row(slot)) return AM_ERR_NO_ROW_RENDERER;
        if (rows == 0U) continue;
        uint32_t first;
        if ((rc = lay_alloc_nodes(L, rows, &first)) != AM_OK) return rc;
        n = &L->nodes[i];
        n->first_child = first;
        n->child_count = rows;
        uint32_t list_id = n->list_id;
        uint32_t fidx = n->first_idx;
        uint32_t depth = n->depth;
        for (uint32_t r = 0; r < rows; ++r) {
            AmVal row;
            rc = am_engine_render_row(app, slot, app->turn.staged_state, list_id, fidx + r, &row);
            if (rc != AM_OK) return rc;
            lay_refresh_spaces(L);
            AmVNodeObj *vn = lay_get_vnode_fast(L, row);
            if (vn == NULL) return AM_ERR_INVALID;
            if ((rc = lay_fill(L, first + r, vn, i + 1U, depth + 1U, true)) != AM_OK) return rc;
            L->nodes[first + r].key = (int64_t)(fidx + r);
            L->nodes[first + r].flags |= AM_TN_ROW;
        }
    }
    return AM_OK;
}

static int lay_rows(Lay *L, uint32_t main_count) {
    uint32_t total = 0;
    for (uint32_t i = 0; i < main_count; ++i) {
        if (L->nodes[i].kind == AM_VIEW_LAZY_LIST) total += L->nodes[i].child_count;
    }
    if (total == 0U) return AM_OK;
    size_t mark = L->app->scratch.used;
    LRoot *roots = (LRoot *)am_arena_alloc_raw(&L->app->scratch, sizeof(LRoot) * total);
    if (roots == NULL) return AM_ERR_OOM;
    uint32_t k = 0;
    for (uint32_t i = 0; i < main_count; ++i) {
        AmTNode *n = &L->nodes[i];
        if (n->kind != AM_VIEW_LAZY_LIST) continue;
        for (uint32_t r = 0; r < n->child_count; ++r) {
            int64_t ry = (int64_t)r * n->item_h;
            int rrc = lay_check_q4(ry);
            if (rrc != AM_OK) {
                L->app->scratch.used = mark;
                return rrc;
            }
            roots[k].idx = n->first_child + r;
            roots[k].x = 0;
            roots[k].y = (int32_t)ry;
            roots[k].w = n->w;
            roots[k].h = n->item_h;
            k += 1U;
        }
    }
    /* rows are flagged AM_TN_ROW; passes started at a row root must descend */
    for (uint32_t i = 0; i < k; ++i) L->nodes[roots[i].idx].flags &= (uint8_t)~AM_TN_ROW;
    int rc = lay_subtrees(L, roots, k);
    for (uint32_t i = 0; i < k; ++i) L->nodes[roots[i].idx].flags |= AM_TN_ROW;
    L->app->scratch.used = mark;
    return rc;
}

/* ========================================================================= */
/* Entry point                                                               */
/* ========================================================================= */

int am_layout_run(AmApp *app) {
    AmTurn *t = &app->turn;
    /* Viewport dimensions are validated at admission (am_amev_decode and
     * am_viewport_admit). Fail closed if any other path left one outside the
     * q4 size envelope, so no root origin or size can leave AMBP frame range
     * and the safe-area arithmetic below stays exact (R15 H-1). */
    if (t->vp.scale < AM_SCALE_Q4_MIN || t->vp.scale > AM_SCALE_Q4_MAX ||
        t->vp.w < 0 || t->vp.w > AM_Q4_COORD_MAX || t->vp.h < 0 || t->vp.h > AM_Q4_COORD_MAX ||
        t->vp.safe_top < 0 || t->vp.safe_top > AM_Q4_COORD_MAX ||
        t->vp.safe_bot < 0 || t->vp.safe_bot > AM_Q4_COORD_MAX ||
        t->vp.safe_left < 0 || t->vp.safe_left > AM_Q4_COORD_MAX ||
        t->vp.safe_right < 0 || t->vp.safe_right > AM_Q4_COORD_MAX ||
        t->vp.keyboard_bot < 0 || t->vp.keyboard_bot > AM_Q4_COORD_MAX) {
        return AM_ERR_INVALID;
    }
    Lay L;
    am_memset(&L, 0, sizeof(L));
    L.app = app;
    L.ctx = &app->ctx;
    /* restart from post-view() marks so measurement batching is semantics-free */
    app->frame.used = t->frame_mark;
    app->ctx.fuel = t->fuel_mark;
    app->ctx.work = t->work_mark;
    am_arena_reset(&app->scratch);
    app->mreq_count = 0;
    L.mmq_pos = AM_AMMQ_HDR_SIZE;
    if (app->mcache_env_gen != t->measure_env_gen) am_mcache_flush(app, t->measure_env_gen);

    L.tb = app->tree_buf[1U - app->tree_active];
    L.th = am_tree_hdr(L.tb);
    am_memset(L.th, 0, sizeof(*L.th));
    uint32_t tree_cap = app->cfg.tree_snapshot_bytes & ~7U;
    L.th->magic = AM_TREE_MAGIC;
    L.th->cap = tree_cap;
    L.th->measure_env_gen = t->measure_env_gen;
    L.th->vp_w = t->vp.w;
    L.th->vp_h = t->vp.h;
    L.th->vp_safe_top = t->vp.safe_top;
    L.th->vp_safe_bot = t->vp.safe_bot;
    L.th->display_scale = t->vp.scale;
    L.nodes = am_tree_nodes(L.tb);
    L.max_nodes = (tree_cap - 64U) / (uint32_t)sizeof(AmTNode);
    L.aux = (LAux *)am_arena_alloc_raw(&app->scratch, sizeof(LAux) * (size_t)L.max_nodes);
    if (L.aux == NULL) return AM_ERR_OOM;
    /* §A.5.3: persist Wave 3 horizontal/IME insets in snapshot back storage
     * (16 bytes, counted against tree_snapshot_bytes; 0 extra bytes in legacy). */
    bool store_w3_env = (app->profile == AM_PROFILE_WAVE3_V1) ||
                        (app->profile == AM_PROFILE_UI_V1 &&
                         (t->vp.safe_left != 0 || t->vp.safe_right != 0 || t->vp.keyboard_bot != 0));
    if (store_w3_env) {
        uint32_t eoff = 0;
        int erc = lay_alloc_back(&L, (uint32_t)sizeof(AmWave3EnvBlock), &eoff);
        if (erc != AM_OK) return erc;
        AmWave3EnvBlock *eb = (AmWave3EnvBlock *)(void *)(L.tb + eoff);
        eb->safe_left = t->vp.safe_left;
        eb->safe_right = t->vp.safe_right;
        eb->keyboard_bot = t->vp.keyboard_bot;
        eb->reserved = 0U;
        L.th->env_off = eoff;
    }
    L.ob = (t->has_old_tree) ? app->tree_buf[app->tree_active] : NULL;
    lay_refresh_spaces(&L);
    int rc = lay_index_old_lists(&L);
    if (rc != AM_OK) return rc;

    rc = lay_build_roots(&L, t->view_root);
    if (rc != AM_OK) return rc;
    uint32_t main_count = L.th->node_count;

    LRoot roots[1U + AM_MAX_PRESENT_DEPTH];
    uint32_t nr = 0;
    /* Exact in int64 (each term is an int32), then clamped into the q4 size
     * envelope. Wave 3 / UI_V1 with insets apply §A.5.3 offered root rect:
     *   x = min(w, safe_left), y = min(h, safe_top),
     *   W = max(0, w - x - safe_right), H = max(0, h - y - max(safe_bot, keyboard_bot)).
     * Legacy keeps exact pre-Wave-3 root rect. */
    int32_t root_x = 0, root_y = t->vp.safe_top, root_w = t->vp.w;
    int64_t content_h64;
    if (store_w3_env) {
        int64_t x64 = (int64_t)t->vp.w < (int64_t)t->vp.safe_left
                          ? (int64_t)t->vp.w : (int64_t)t->vp.safe_left;
        int64_t y64 = (int64_t)t->vp.h < (int64_t)t->vp.safe_top
                          ? (int64_t)t->vp.h : (int64_t)t->vp.safe_top;
        int64_t bot64 = (int64_t)t->vp.safe_bot > (int64_t)t->vp.keyboard_bot
                            ? (int64_t)t->vp.safe_bot : (int64_t)t->vp.keyboard_bot;
        root_x = (int32_t)x64;
        root_y = (int32_t)y64;
        root_w = (int32_t)am_clamp_i64((int64_t)t->vp.w - x64 - (int64_t)t->vp.safe_right,
                                       0, AM_Q4_COORD_MAX);
        content_h64 = (int64_t)t->vp.h - y64 - bot64;
    } else {
        content_h64 = (int64_t)t->vp.h - (int64_t)t->vp.safe_top - (int64_t)t->vp.safe_bot;
    }
    int32_t content_h = (int32_t)am_clamp_i64(content_h64, 0, AM_Q4_COORD_MAX);
    if (L.th->main_root != 0U) {
        roots[nr].idx = L.th->main_root - 1U;
        roots[nr].x = root_x;
        roots[nr].y = root_y;
        roots[nr].w = root_w;
        roots[nr].h = content_h;
        nr += 1U;
    }
    for (uint32_t i = 0; i < L.th->present_count; ++i) {
        AmTPresent *p = (AmTPresent *)(void *)(L.tb + L.th->present_off + 16U * i);
        roots[nr].idx = p->root - 1U;
        roots[nr].x = root_x;
        roots[nr].y = root_y;
        roots[nr].w = root_w;
        if (app->profile == AM_PROFILE_UI_V1 && p->pres_kind == AM_PRES_SHEET) {
            int64_t sheet_h64 = (int64_t)t->vp.h - (int64_t)root_y -
                                (int64_t)AM_SHEET_TOP_MARGIN_Q4;
            roots[nr].h = (int32_t)am_clamp_i64(sheet_h64, 0, AM_Q4_COORD_MAX);
        } else {
            roots[nr].h = content_h;
        }
        nr += 1U;
    }
    rc = lay_subtrees(&L, roots, nr);
    if (rc == AM_OK) {
        rc = lay_lists(&L, main_count);
        if (rc == AM_OK) rc = lay_rows(&L, main_count);
    }
    if (rc == AM_STATUS_MEASURE_PENDING) {
        uint32_t count = app->mreq_count;
        if (count == 0U) return AM_ERR_OOM;
        if (t->measure_misses + count > AM_MAX_MEASURE_FRAME) return AM_ERR_MEASURE_LIMIT;
        t->measure_misses += count;
        t->measure_round = L.round;
        am_ammq_write_header(app->mmq_buf, L.round, t->token, t->measure_env_gen, count);
        app->mmq_len = L.mmq_pos;
        return AM_STATUS_MEASURE_PENDING;
    }
    if (rc != AM_OK) return rc;
    uint32_t frame_peak = (uint32_t)app->frame.used;
    if (frame_peak > app->stats.frame_arena_peak) app->stats.frame_arena_peak = frame_peak;
    app->stats.tree_bytes_copied = am_tree_bytes(L.th);
    return AM_OK;
}
