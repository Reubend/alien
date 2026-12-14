/*
 * tests/touch/test_native_codegen_oracle.c -- Multi-engine C11 oracle for
 * AlienTouch native Swift 6 + Kotlin codegen semantic parity (ATOB v2),
 * compiled-C header constant drift checks (--print-constants), and
 * classified am_app_step differential self-checks.
 *
 * Build modes:
 *   -DAM_ORACLE_MODE_AMBC : links core C11 files, loads --ambc <path>, engine_id=1
 *   -DAM_ORACLE_MODE_AOT  : links core C11 files + generated C11/ARM64 app_vtable,
 *                           engine_id=2 (C11) or --engine-id 3 (ARM64)
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "am_runtime.h"

#ifdef AM_ORACLE_MODE_AOT
extern const AmAotVTable app_vtable;
#endif

typedef struct {
    uint8_t *data;
    size_t   len;
    size_t   cap;
} Buf;

static void buf_grow(Buf *b, size_t need) {
    if (b->len + need <= b->cap) return;
    size_t nc = b->cap ? b->cap * 2U : 4096U;
    while (nc < b->len + need) nc *= 2U;
    uint8_t *p = (uint8_t *)realloc(b->data, nc);
    if (!p) { fprintf(stderr, "oracle: OOM\n"); exit(2); }
    b->data = p;
    b->cap = nc;
}

static void buf_put(Buf *b, const void *src, size_t n) {
    if (n == 0) return;
    buf_grow(b, n);
    memcpy(b->data + b->len, src, n);
    b->len += n;
}
static void buf_u8(Buf *b, uint8_t v) { buf_put(b, &v, 1); }
static void buf_u16(Buf *b, uint16_t v) {
    uint8_t t[2]; am_wr_u16(t, v); buf_put(b, t, 2);
}
static void buf_u32(Buf *b, uint32_t v) {
    uint8_t t[4]; am_wr_u32(t, v); buf_put(b, t, 4);
}
static void buf_i32(Buf *b, int32_t v) { buf_u32(b, (uint32_t)v); }
static void buf_u64(Buf *b, uint64_t v) {
    uint8_t t[8]; am_wr_u64(t, v); buf_put(b, t, 8);
}
static void buf_i64(Buf *b, int64_t v) {
    uint8_t t[8]; am_wr_i64(t, v); buf_put(b, t, 8);
}

static uint8_t *slurp_file(const char *path, size_t *out_len) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return NULL; }
    long sz = ftell(f);
    if (sz < 0 || fseek(f, 0, SEEK_SET) != 0) { fclose(f); return NULL; }
    uint8_t *buf = (uint8_t *)malloc(sz > 0 ? (size_t)sz : 1U);
    if (!buf) { fclose(f); return NULL; }
    if (sz > 0 && fread(buf, 1, (size_t)sz, f) != (size_t)sz) {
        free(buf); fclose(f); return NULL;
    }
    fclose(f);
    *out_len = (size_t)sz;
    return buf;
}

static int write_file_all(const char *path, const uint8_t *buf, size_t len) {
    FILE *f = fopen(path, "wb");
    if (!f) return -1;
    if (len > 0 && fwrite(buf, 1, len, f) != len) { fclose(f); return -1; }
    return fclose(f) == 0 ? 0 : -1;
}

static void print_constants(void) {
    printf("AM_EFFECT_BUF_BYTES=%u\n", (unsigned)AM_EFFECT_BUF_BYTES);
    printf("AM_TREE_SNAPSHOT_BYTES=%u\n", (unsigned)AM_TREE_SNAPSHOT_BYTES);
    printf("AM_PATCH_BUF_BYTES=%u\n", (unsigned)AM_PATCH_BUF_BYTES);
    printf("AM_STR_MAX_BYTES=%u\n", (unsigned)AM_STR_MAX_BYTES);
    printf("AM_MAX_FUEL_INSTR=%lld\n", (long long)AM_MAX_FUEL_INSTR);
    printf("AM_MAX_WORK_UNITS=%lld\n", (long long)AM_MAX_WORK_UNITS);
    printf("AM_AMST_MAX_DEPTH=%u\n", (unsigned)AM_AMST_MAX_DEPTH);
    printf("AM_AMST_MAX_NODES=%u\n", (unsigned)AM_AMST_MAX_NODES);
    printf("AM_AMST_MAX_BYTES=%u\n", (unsigned)AM_AMST_MAX_BYTES);
    printf("AM_PENDING_ASYNC_MAX=%u\n", (unsigned)AM_PENDING_ASYNC_MAX);
    printf("AM_EVENT_TYPE_ID=%u\n", (unsigned)AM_EVENT_TYPE_ID);
    printf("AM_EVENT_FIELD_COUNT=%u\n", (unsigned)AM_EVENT_FIELD_COUNT);
    printf("AM_EFFECT_TYPE_ID=%u\n", (unsigned)AM_EFFECT_TYPE_ID);
    printf("AM_USER_TYPE_ID_MAX=%u\n", (unsigned)AM_USER_TYPE_ID_MAX);
    printf("AM_AMST_TYPE_ID=%u\n", (unsigned)AM_AMST_TYPE_ID);
    printf("AM_BC_MAX_CONSTS=%u\n", (unsigned)AM_BC_MAX_CONSTS);
    printf("AM_BC_MAX_STRS=%u\n", (unsigned)AM_BC_MAX_STRS);
    printf("AM_BC_MAX_STR_POOL=%u\n", (unsigned)AM_BC_MAX_STR_POOL);
    printf("AM_BC_MAX_FNS=%u\n", (unsigned)AM_BC_MAX_FNS);
    printf("AM_BC_MAX_CODE_WORDS=%u\n", (unsigned)AM_BC_MAX_CODE_WORDS);
    printf("AM_BC_MAX_LOCALS=%u\n", (unsigned)AM_BC_MAX_LOCALS);
    printf("AM_BC_MAX_ARITY=%u\n", (unsigned)AM_BC_MAX_ARITY);
    printf("AM_ROLLOVER_LIMIT=%u\n", (unsigned)AM_ROLLOVER_LIMIT);
    printf("AM_MAX_PATCH_OPS=%u\n", (unsigned)AM_MAX_PATCH_OPS);
}

/* Deterministic mock measurer so am_app_step completes AM_STATUS_MEASURE_PENDING turns. */
static int answer_measures(AmApp *app, AmMeasureEnvelope *m, AmPatchEnvelope *p) {
    uint8_t ammr[65536];
    int rc = AM_STATUS_MEASURE_PENDING;
    while (rc == AM_STATUS_MEASURE_PENDING) {
        if (!m->ammq_bytes || m->ammq_len < AM_AMMQ_HDR_SIZE) return AM_ERR_INVALID;
        uint16_t round = am_rd_u16(m->ammq_bytes + 6);
        uint64_t token = am_rd_u64(m->ammq_bytes + 8);
        uint32_t env_gen = am_rd_u32(m->ammq_bytes + 16);
        uint32_t req_cnt = am_rd_u32(m->ammq_bytes + 20);
        int hdr_len = am_ammr_write_header(ammr, sizeof(ammr), round, token, env_gen, req_cnt);
        if (hdr_len < 0) return hdr_len;
        size_t rpos = AM_AMMQ_HDR_SIZE;
        size_t wpos = (size_t)hdr_len;
        for (uint32_t i = 0; i < req_cnt; ++i) {
            if (rpos + 20U > m->ammq_len) return AM_ERR_INVALID;
            uint32_t req_id = am_rd_u32(m->ammq_bytes + rpos);
            int32_t font_sz = am_rd_i32(m->ammq_bytes + rpos + 8);
            int32_t max_w = am_rd_i32(m->ammq_bytes + rpos + 12);
            uint16_t tlen = am_rd_u16(m->ammq_bytes + rpos + 18);
            rpos += 20U + (size_t)tlen;
            int32_t w_q4 = (int32_t)((int64_t)tlen * (int64_t)font_sz * 6 / 10);
            if (w_q4 < 16) w_q4 = 16;
            if (max_w > 0 && w_q4 > max_w) w_q4 = max_w;
            int32_t h_q4 = font_sz > 0 ? (font_sz * 12 / 10) : 224;
            if (wpos + 12U > sizeof(ammr)) return AM_ERR_OOM;
            am_wr_u32(ammr + wpos, req_id);
            am_wr_i32(ammr + wpos + 4, w_q4);
            am_wr_i32(ammr + wpos + 8, h_q4);
            wpos += 12U;
        }
        memset(p, 0, sizeof(*p));
        memset(m, 0, sizeof(*m));
        rc = am_app_provide_measures(app, token, ammr, wpos, p, m);
    }
    return rc;
}

/* Serialize one AmVNodeObj recursively, zipping persistent wire_id from AmTNode when available. */
static void emit_vnode(Buf *out, const AmExecCtx *ctx, const AmVNodeObj *vn,
                       uint8_t *tbuf, uint32_t tnode_idx1) {
    uint32_t wire_id = 0;
    const AmTNode *tn = NULL;
    if (tbuf != NULL && tnode_idx1 > 0U) {
        AmTreeHdr *th = am_tree_hdr(tbuf);
        if (tnode_idx1 <= th->node_count) {
            tn = &am_tree_nodes(tbuf)[tnode_idx1 - 1U];
            wire_id = tn->node_id;
        }
    }
    buf_u32(out, wire_id);
    buf_u8(out, vn->kind);
    buf_i64(out, vn->key);
    /* style_60B in exact AmLayoutStyle C field order */
    buf_i32(out, vn->style.w_q4);
    buf_i32(out, vn->style.h_q4);
    buf_i32(out, vn->style.min_w_q4);
    buf_i32(out, vn->style.max_w_q4);
    buf_i32(out, vn->style.min_h_q4);
    buf_i32(out, vn->style.max_h_q4);
    buf_i32(out, vn->style.pad_top_q4);
    buf_i32(out, vn->style.pad_right_q4);
    buf_i32(out, vn->style.pad_bot_q4);
    buf_i32(out, vn->style.pad_left_q4);
    buf_i32(out, vn->style.gap_q4);
    buf_i32(out, vn->style.flex_grow);
    buf_i32(out, vn->style.flex_shrink);
    buf_i32(out, vn->style.flex_basis_q4);
    buf_u8(out, vn->style.align_items);
    buf_u8(out, vn->style.justify);
    buf_u8(out, vn->style.align_self);
    buf_u8(out, vn->style.layout_flags);

    buf_u32(out, vn->field_id);
    buf_u32(out, vn->list_id);
    buf_u32(out, vn->lazy_total_items);
    buf_i32(out, vn->lazy_item_h_q4);
    buf_u16(out, vn->lazy_base_overscan);
    buf_u16(out, vn->lazy_max_overscan);
    buf_u8(out, (vn->flags & AM_VN_FLAG_HAS_JUMP) ? 1U : 0U);
    buf_i64(out, vn->scroll_target_y_q4);
    buf_u32(out, vn->scroll_jump_seq);
    int64_t comm_sy = (tn != NULL && (vn->kind == AM_VIEW_SCROLL_VIEW || vn->kind == AM_VIEW_LAZY_LIST)) ? tn->eff_scroll : 0;
    int64_t comm_smax = (tn != NULL && (vn->kind == AM_VIEW_SCROLL_VIEW || vn->kind == AM_VIEW_LAZY_LIST)) ? tn->max_scroll : 0;
    uint32_t comm_jseq = (tn != NULL && (vn->kind == AM_VIEW_SCROLL_VIEW || vn->kind == AM_VIEW_LAZY_LIST)) ? tn->jump_seq : 0U;
    buf_i64(out, comm_sy);
    buf_i64(out, comm_smax);
    buf_u32(out, comm_jseq);

    buf_u32(out, vn->prop_count);
    for (uint32_t i = 0; i < vn->prop_count; ++i) {
        const AmPropEntry *pe = &vn->props[i];
        buf_u16(out, pe->prop_id);
        buf_u8(out, pe->is_str);
        if (!pe->is_str) {
            buf_i32(out, pe->i32_val);
        } else {
            const uint8_t *sb = NULL;
            uint32_t sl = 0;
            if (am_val_get_str(ctx, pe->str_val, &sb, &sl)) {
                buf_u32(out, sl);
                buf_put(out, sb, sl);
            } else {
                buf_u32(out, 0);
            }
        }
    }
    buf_u32(out, vn->bind_count);
    for (uint32_t i = 0; i < vn->bind_count; ++i) {
        buf_u8(out, vn->binds[i].ev_kind);
        buf_u32(out, vn->binds[i].handler_id);
    }
    /* Non-row children only (Common Committed Projection filters AM_TN_ROW). */
    buf_u32(out, vn->child_count);
    uint32_t t_child_cursor = 0;
    uint32_t t_first = tn ? tn->first_child : 0;
    uint32_t t_cnt = tn ? tn->child_count : 0;
    for (uint32_t i = 0; i < vn->child_count; ++i) {
        const AmVNodeObj *cv = (const AmVNodeObj *)am_val_obj(ctx, vn->children[i], AM_TAG_VNODE);
        uint32_t c_idx1 = 0;
        if (tbuf != NULL && tn != NULL) {
            AmTNode *nodes = am_tree_nodes(tbuf);
            while (t_child_cursor < t_cnt &&
                   (nodes[t_first + t_child_cursor].flags & AM_TN_ROW) != 0U) {
                t_child_cursor++;
            }
            if (t_child_cursor < t_cnt) {
                c_idx1 = t_first + t_child_cursor + 1U;
                t_child_cursor++;
            }
        }
        emit_vnode(out, ctx, cv, tbuf, c_idx1);
    }
}

/* Serialize one ATOB v2 turn record after an am_app_step or migration. */
static void record_turn(Buf *payload, AmApp *app, uint32_t turn_idx, int32_t status,
                        const uint8_t *amef, uint32_t amef_len,
                        const uint8_t *sample_buf, size_t sample_len) {
    buf_u32(payload, turn_idx);
    buf_i32(payload, status);
    buf_u32(payload, app->committed_view_epoch);
    buf_u32(payload, app->committed_code_epoch);

    /* Export AMST v1 of committed state when mounted and status == 0. */
    AmCodeSlot *slot = &app->code[app->code_active];
    if (status == AM_OK && app->has_tree) {
        static uint8_t amst_tmp[AM_AMST_MAX_BYTES];
        uint32_t amst_len = 0;
        am_arena_reset(&app->frame);
        am_ctx_setup(app, &app->ctx, slot);
        int erc = am_amst_encode(&app->ctx, app->committed_state,
                                 slot->desc, slot->desc_len,
                                 amst_tmp, sizeof(amst_tmp), &amst_len);
        if (erc == AM_OK) {
            buf_u32(payload, amst_len);
            buf_put(payload, amst_tmp, amst_len);
        } else {
            buf_u32(payload, 0);
        }
    } else {
        buf_u32(payload, 0);
    }

    /* Effects from committed AMEF v1 buffer. */
    if (status == AM_OK && amef != NULL && amef_len >= AM_AMEF_HDR_SIZE) {
        uint32_t ce = 0, ecnt = 0;
        if (am_amef_parse_header(amef, amef_len, &ce, &ecnt) == AM_OK) {
            buf_u32(payload, ecnt);
            size_t pos = AM_AMEF_HDR_SIZE;
            for (uint32_t i = 0; i < ecnt && pos + 8U <= amef_len; ++i) {
                uint32_t eid = am_rd_u32(amef + pos);
                uint8_t ek = amef[pos + 4];
                uint16_t plen = am_rd_u16(amef + pos + 6);
                pos += 8U;
                if (pos + plen > amef_len) break;
                buf_u32(payload, eid);
                buf_u8(payload, ek);
                buf_u32(payload, plen);
                buf_put(payload, amef + pos, plen);
                pos += plen;
            }
        } else {
            buf_u32(payload, 0);
        }
    } else {
        buf_u32(payload, 0);
    }

    /* View tree: evaluate view(committed_state) and zip wire_ids from tree_buf. */
    if (status == AM_OK && app->has_tree) {
        am_arena_reset(&app->frame);
        am_ctx_setup(app, &app->ctx, slot);
        AmVal vroot = AM_NIL;
        int vrc = am_engine_view(app, slot, app->committed_state, &vroot);
        uint8_t *tbuf = app->tree_buf[app->tree_active];
        AmTreeHdr *th = am_tree_hdr(tbuf);
        const AmVNodeObj *main_vn = NULL;
        AmVal *screens_arr = NULL;
        uint32_t screen_cnt = 0;
        if (vrc == AM_OK) {
            if (am_val_tag(vroot) == AM_TAG_VNODE) {
                main_vn = (const AmVNodeObj *)am_val_obj(&app->ctx, vroot, AM_TAG_VNODE);
            } else {
                AmVal *el = NULL;
                uint32_t n = 0;
                if (am_val_get_vec(&app->ctx, vroot, &el, &n) && n >= 1U) {
                    if (el[0] != AM_NIL) {
                        main_vn = (const AmVNodeObj *)am_val_obj(&app->ctx, el[0], AM_TAG_VNODE);
                    }
                    if (n > 1U) {
                        screens_arr = el + 1;
                        screen_cnt = n - 1U;
                    }
                }
            }
        }
        if (main_vn != NULL) {
            buf_u8(payload, 1);
            emit_vnode(payload, &app->ctx, main_vn, tbuf, th->main_root);
        } else {
            buf_u8(payload, 0);
        }
        buf_u32(payload, screen_cnt);
        AmTPresent *tpres = (th->present_count > 0)
            ? (AmTPresent *)(void *)(tbuf + th->present_off) : NULL;
        for (uint32_t i = 0; i < screen_cnt; ++i) {
            AmVal *se = NULL;
            uint32_t sn = 0;
            if (!am_val_get_vec(&app->ctx, screens_arr[i], &se, &sn) || sn != 4U) continue;
            int64_t sid64 = 0, pk64 = 0;
            const uint8_t *tb = NULL;
            uint32_t tl = 0;
            am_val_get_i64(se[0], &sid64);
            am_val_get_i64(se[1], &pk64);
            am_val_get_str(&app->ctx, se[2], &tb, &tl);
            const AmVNodeObj *rv = (const AmVNodeObj *)am_val_obj(&app->ctx, se[3], AM_TAG_VNODE);
            uint32_t p_root = (tpres && i < th->present_count) ? tpres[i].root : 0;
            buf_u32(payload, (uint32_t)sid64);
            buf_u8(payload, (uint8_t)pk64);
            buf_u32(payload, tl);
            buf_put(payload, tb, tl);
            emit_vnode(payload, &app->ctx, rv, tbuf, p_root);
        }
    } else {
        buf_u8(payload, 0);
        buf_u32(payload, 0);
    }

    /* Sampled LazyList rows from ATSC sample_lists. */
    size_t sp = 0;
    if (status == AM_OK && app->has_tree && sample_buf != NULL && sample_len >= 4U) {
        uint32_t lcnt = am_rd_u32(sample_buf);
        sp = 4U;
        if (lcnt > 16U) lcnt = 16U;
        buf_u32(payload, lcnt);
        for (uint32_t li = 0; li < lcnt && sp + 8U <= sample_len; ++li) {
            uint32_t list_id = am_rd_u32(sample_buf + sp);
            uint32_t raw_rcnt = am_rd_u32(sample_buf + sp + 4);
            sp += 8U;
            uint32_t rcnt = raw_rcnt > 64U ? 64U : raw_rcnt;
            buf_u32(payload, list_id);
            buf_u32(payload, rcnt);
            for (uint32_t ri = 0; ri < rcnt && sp + 4U <= sample_len; ++ri) {
                uint32_t ridx = am_rd_u32(sample_buf + sp);
                sp += 4U;
                buf_u32(payload, ridx);
                if (!am_engine_has_render_row(slot)) {
                    buf_i32(payload, AM_ERR_NO_ROW_RENDERER);
                    buf_u8(payload, 0);
                } else {
                    am_arena_reset(&app->frame);
                    am_ctx_setup(app, &app->ctx, slot);
                    AmVal rv = AM_NIL;
                    int rrc = am_engine_render_row(app, slot, app->committed_state,
                                                   list_id, ridx, &rv);
                    const AmVNodeObj *rvn = (rrc == AM_OK)
                        ? (const AmVNodeObj *)am_val_obj(&app->ctx, rv, AM_TAG_VNODE) : NULL;
                    if (rrc == AM_OK && rvn != NULL) {
                        buf_i32(payload, AM_OK);
                        buf_u8(payload, 1);
                        emit_vnode(payload, &app->ctx, rvn, NULL, 0);
                    } else {
                        buf_i32(payload, rrc != AM_OK ? rrc : AM_ERR_INVALID);
                        buf_u8(payload, 0);
                    }
                }
            }
            if (raw_rcnt > rcnt) {
                uint32_t skip_rows = raw_rcnt - rcnt;
                size_t rem_bytes = sample_len - sp;
                if ((size_t)skip_rows > rem_bytes / 4U) sp = sample_len;
                else sp += (size_t)skip_rows * 4U;
            }
        }
    } else {
        buf_u32(payload, 0);
    }
}

/* Skip sample_lists slice in ATSC input and return its byte length. */
static int scan_sample_lists(const uint8_t *buf, size_t len, size_t pos, size_t *out_bytes) {
    size_t start = pos;
    if (len - pos < 4U) return -1;
    uint32_t lcnt = am_rd_u32(buf + pos);
    pos += 4U;
    for (uint32_t i = 0; i < lcnt; ++i) {
        if (len - pos < 8U) return -1;
        uint32_t rcnt = am_rd_u32(buf + pos + 4);
        pos += 8U;
        if (rcnt > (len - pos) / 4U) return -1;
        pos += (size_t)rcnt * 4U;
    }
    *out_bytes = pos - start;
    return 0;
}

/* Format 64-bit schema hash as 16 lowercase hex ASCII bytes MSB-first (matches am_reload.c:126). */
static AmVal make_schema_hex_val(AmExecCtx *ctx, uint64_t h, int *err) {
    static const char hex[] = "0123456789abcdef";
    uint8_t out[16];
    for (uint32_t i = 0; i < 16U; ++i) {
        out[i] = (uint8_t)hex[(h >> (60U - 4U * i)) & 0xFU];
    }
    return am_rt_mk_str(ctx, out, 16U, err);
}

/* Execute atomic MIGRATE_AMST turn against active code slot (mirrors am_reload.c). */
static int run_migrate_amst(AmApp *app, const uint8_t *amst, uint32_t amst_len) {
    if (app->committed_code_epoch >= AM_ROLLOVER_LIMIT ||
        app->next_view_epoch >= AM_ROLLOVER_LIMIT) {
        return AM_ERR_EPOCH_EXHAUSTED;
    }
    if (!app->has_tree) return AM_ERR_INVALID;
    AmCodeSlot *slot = &app->code[app->code_active];
    uint64_t old_hash = 0;
    const uint8_t *old_desc = NULL;
    uint32_t old_desc_len = 0, voff = 0;
    int rc = am_amst_header(amst, amst_len, &old_hash, &old_desc, &old_desc_len, &voff);
    if (rc != AM_OK) return rc;

    rc = am_turn_begin(app, AM_TK_RELOAD);
    if (rc != AM_OK) return rc;
    AmTurn *t = &app->turn;
    t->staged_code_slot = app->code_active;
    t->staged_code_epoch = app->committed_code_epoch + 1U;
    t->want_full_reset = true;
    t->is_reload = true;
    t->pending_async_count = 0;
    t->staged_next_effect_id = 1;
    am_ctx_setup(app, &app->ctx, slot);

    bool same_schema = (old_desc_len == slot->desc_len &&
                        memcmp(old_desc, slot->desc, old_desc_len) == 0);
    bool has_migrate = (slot->is_aot && slot->aot->fn_migrate != NULL) ||
                       (!slot->is_aot && slot->hdr.entry_migrate != AM_BC_ENTRY_ABSENT);
    AmVal st = AM_NIL;
    if (same_schema) {
        rc = am_amst_decode_direct(&app->ctx, amst, amst_len, slot->desc, slot->desc_len, &st);
    } else if (has_migrate) {
        AmVal amst_val = AM_NIL;
        rc = am_amst_decode_amstval(&app->ctx, amst, amst_len, &amst_val);
        if (rc == AM_OK) {
            int err = 0;
            AmVal hex_val = make_schema_hex_val(&app->ctx, old_hash, &err);
            rc = err;
            if (rc == AM_OK) rc = am_engine_migrate(app, slot, amst_val, hex_val, &st);
        }
    } else {
        rc = AM_ERR_SCHEMA_MISMATCH;
    }
    if (rc == AM_OK) rc = am_state_conforms(&app->ctx, st, slot->desc, slot->desc_len);
    if (rc != AM_OK) {
        am_turn_rollback(app);
        app->ctx.trap = 0;
        am_ctx_setup(app, &app->ctx, slot);
        return rc;
    }
    AmPatchEnvelope pe;
    AmMeasureEnvelope me;
    memset(&pe, 0, sizeof(pe));
    memset(&me, 0, sizeof(me));
    rc = am_turn_view_and_pipeline(app, st, true, &pe, &me);
    if (rc == AM_STATUS_MEASURE_PENDING) rc = answer_measures(app, &me, &pe);
    if (rc == AM_STATUS_PATCH_PENDING) rc = am_app_commit(app, pe.pending_token);
    if (rc < 0) {
        app->ctx.trap = 0;
        am_ctx_setup(app, &app->ctx, slot);
    }
    return rc;
}

int main(int argc, char **argv) {
    uint32_t profile = AM_PROFILE_UI_V1;
    uint32_t policy_mask = 0x3FU;
    uint8_t engine_id =
#ifdef AM_ORACLE_MODE_AOT
        2;
#else
        1;
#endif
    const char *ambc_path = NULL;
    const char *in_path = NULL;
    const char *out_path = NULL;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--print-constants") == 0) {
            print_constants();
            return 0;
        } else if (strcmp(argv[i], "--profile") == 0 && i + 1 < argc) {
            profile = (uint32_t)strtoul(argv[++i], NULL, 10);
        } else if (strcmp(argv[i], "--policy-mask") == 0 && i + 1 < argc) {
            policy_mask = (uint32_t)strtoul(argv[++i], NULL, 10);
        } else if (strcmp(argv[i], "--engine-id") == 0 && i + 1 < argc) {
            engine_id = (uint8_t)strtoul(argv[++i], NULL, 10);
        } else if (strcmp(argv[i], "--ambc") == 0 && i + 1 < argc) {
            ambc_path = argv[++i];
        } else if (strcmp(argv[i], "--in") == 0 && i + 1 < argc) {
            in_path = argv[++i];
        } else if (strcmp(argv[i], "--out") == 0 && i + 1 < argc) {
            out_path = argv[++i];
        }
    }

    if (!in_path || !out_path) {
        fprintf(stderr, "usage: oracle [--print-constants] | --in SCRIPT.atsc --out TRACE.atob [--ambc FILE] [--profile N] [--policy-mask N]\n");
        return 2;
    }

    size_t sc_len = 0;
    uint8_t *sc = slurp_file(in_path, &sc_len);
    if (!sc || sc_len < 8U || memcmp(sc, "ATSC", 4) != 0) {
        fprintf(stderr, "oracle: invalid ATSC input %s\n", in_path);
        free(sc);
        return 1;
    }

    AmApp *app = am_app_create_with_config_profile(profile, policy_mask, &AM_SLAB_MAX);
    if (!app) {
        fprintf(stderr, "oracle: am_app_create failed\n");
        free(sc);
        return 1;
    }

    int load_rc = AM_OK;
#ifdef AM_ORACLE_MODE_AOT
    (void)ambc_path;
    load_rc = am_app_register_aot(app, &app_vtable);
#else
    if (!ambc_path) {
        fprintf(stderr, "oracle: --ambc required in AMBC mode\n");
        am_app_destroy(app);
        free(sc);
        return 2;
    }
    size_t bc_len = 0;
    uint8_t *bc = slurp_file(ambc_path, &bc_len);
    if (!bc) {
        fprintf(stderr, "oracle: cannot read %s\n", ambc_path);
        am_app_destroy(app);
        free(sc);
        return 1;
    }
    load_rc = am_app_load_bytecode(app, bc, bc_len);
    free(bc);
#endif
    if (load_rc != AM_OK) {
        fprintf(stderr, "oracle: load failed rc=%d\n", load_rc);
        am_app_destroy(app);
        free(sc);
        return 1;
    }

    uint32_t cmd_count = am_rd_u32(sc + 4);
    size_t pos = 8U;
    Buf payload = { NULL, 0, 0 };

    for (uint32_t t = 0; t < cmd_count; ++t) {
        if (pos + 5U > sc_len) {
            fprintf(stderr, "oracle: truncated ATSC command %u\n", t);
            free(payload.data); am_app_destroy(app); free(sc);
            return 1;
        }
        uint8_t op = sc[pos];
        uint32_t blen = am_rd_u32(sc + pos + 1);
        pos += 5U;
        if (blen > sc_len - pos) {
            fprintf(stderr, "oracle: truncated ATSC body %u\n", t);
            free(payload.data); am_app_destroy(app); free(sc);
            return 1;
        }
        const uint8_t *body = sc + pos;
        pos += blen;
        size_t slen = 0;
        if (scan_sample_lists(sc, sc_len, pos, &slen) != 0) {
            fprintf(stderr, "oracle: bad sample_lists at turn %u\n", t);
            free(payload.data); am_app_destroy(app); free(sc);
            return 1;
        }
        const uint8_t *sbuf = sc + pos;
        pos += slen;

        if (op == 1U) {
            AmPatchEnvelope pe;
            AmMeasureEnvelope me;
            memset(&pe, 0, sizeof(pe));
            memset(&me, 0, sizeof(me));
            int rc = am_app_step(app, body, blen, &pe, &me);
            if (rc == AM_STATUS_MEASURE_PENDING) {
                rc = answer_measures(app, &me, &pe);
            }
            if (rc == AM_STATUS_PATCH_PENDING) {
                rc = am_app_commit(app, pe.pending_token);
            }
            const uint8_t *ef_buf = NULL;
            uint32_t ef_len = 0;
            uint8_t ef_copy[AM_EFFECT_BUF_BYTES];
            if (rc == AM_OK && am_app_read_effects(app, &ef_buf, &ef_len) == AM_OK && ef_len > 0) {
                if (ef_len <= sizeof(ef_copy)) memcpy(ef_copy, ef_buf, ef_len);
                (void)am_app_ack_effects(app);
                record_turn(&payload, app, t, rc, ef_copy, ef_len, sbuf, slen);
            } else {
                record_turn(&payload, app, t, rc, NULL, 0, sbuf, slen);
            }
        } else if (op == 2U) {
            int rc = run_migrate_amst(app, body, blen);
            record_turn(&payload, app, t, rc, NULL, 0, sbuf, slen);
        } else {
            record_turn(&payload, app, t, AM_ERR_INVALID, NULL, 0, sbuf, slen);
        }
    }

    Buf final_out = { NULL, 0, 0 };
    buf_put(&final_out, "ATOB", 4);
    buf_u16(&final_out, 2);
    buf_u8(&final_out, engine_id);
    buf_u32(&final_out, cmd_count);
    buf_u64(&final_out, (uint64_t)payload.len);
    buf_put(&final_out, payload.data, payload.len);

    int wrc = write_file_all(out_path, final_out.data, final_out.len);
    free(final_out.data);
    free(payload.data);
    am_app_destroy(app);
    free(sc);
    return wrc == 0 ? 0 : 1;
}
