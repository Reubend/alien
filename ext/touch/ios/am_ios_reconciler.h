/*
 * Full AMBP v1 iOS host adapter. The C layer validates a candidate shadow
 * tree before dispatching any mutation to UIKit or the Linux mock runtime.
 */
#ifndef ALIEN_TOUCH_IOS_RECONCILER_H
#define ALIEN_TOUCH_IOS_RECONCILER_H

#include "../core/am_runtime.h"
#include "../core/am_layout_v2.h"
#include "../core/am_primitives.h"

#ifdef __cplusplus
extern "C" {
#endif

#define AM_IOS_ERR_UNSUPPORTED (-100)
#define AM_IOS_ERR_HOST_APPLY  (-101)
#define AM_IOS_ERR_STALE_EVENT (-102)
#define AM_IOS_MAX_PRESENT_DEPTH 8U
/* Public iOS spellings retained independently of the core enum names. */
#define AM_ERR_THREAD AM_ERR_WRONG_THREAD
#define AM_ERR_STALE AM_ERR_MEASURE_ENV

typedef struct {
    uint32_t screen_id;
    uint32_t root_node_id;
    uint8_t pres_kind;
    const uint8_t *title_utf8;
    uint16_t title_len;
} AmIosPresentation;

typedef struct {
    uint32_t list_id;
    uint32_t total_items;
    uint32_t first_idx;
    uint32_t end_idx;
    int32_t item_h_q4;
    int64_t content_h_q4;
    int64_t logical_base_y_q4;
    int64_t window_origin_y_q4;
    int64_t restore_scroll_y_q4;
    uint32_t scroll_gen;
    uint32_t jump_seq;
    uint64_t bind_incarnation;
} AmIosListWindow;

typedef struct {
    int (*reset_all)(void *ctx);
    int (*create_view)(void *ctx, uint32_t node_id, AmViewKind kind);
    int (*destroy_view)(void *ctx, uint32_t node_id);
    int (*set_root)(void *ctx, uint32_t node_id);
    int (*insert_child)(void *ctx, uint32_t parent_id, uint32_t child_id, uint32_t index);
    int (*remove_child)(void *ctx, uint32_t parent_id, uint32_t child_id);
    int (*move_child)(void *ctx, uint32_t parent_id, uint32_t child_id, uint32_t target_index);
    int (*set_frame)(void *ctx, uint32_t node_id,
                     int32_t x_q4, int32_t y_q4, int32_t w_q4, int32_t h_q4);
    int (*set_prop_i32)(void *ctx, uint32_t node_id, uint16_t prop_id, int32_t val);
    int (*set_prop_str)(void *ctx, uint32_t node_id, uint16_t prop_id,
                        const uint8_t *utf8, uint16_t len);
    int (*unset_prop)(void *ctx, uint32_t node_id, uint16_t prop_id);

    /* Kept in its original position for source and ABI-compatible counter hosts. */
    int (*bind_tap)(void *ctx, uint32_t node_id, uint32_t handler_id, uint32_t view_epoch);
    int (*measure_text)(void *ctx, uint16_t font_id, uint16_t font_weight,
                        int32_t font_size_q4, int32_t max_w_q4, uint16_t max_lines,
                        const uint8_t *utf8, uint16_t len,
                        int32_t *out_w_q4, int32_t *out_h_q4);

    /* Full adapter callbacks. They are optional when the corresponding AMBP
     * feature is unused. Tap falls back to bind_tap when bind_event is NULL. */
    int (*bind_event)(void *ctx, uint32_t node_id, uint8_t ev_kind,
                      uint32_t handler_id, uint32_t view_epoch,
                      uint64_t bind_incarnation, uint32_t scroll_gen,
                      uint32_t jump_seq);
    /* Entries and their UTF-8 titles are borrowed for this call only. */
    int (*present_stack)(void *ctx, const AmIosPresentation *entries, uint8_t depth,
                         uint32_t view_epoch);
    int (*list_window)(void *ctx, uint32_t node_id, const AmIosListWindow *window);
    /* target_y_q4 is a logical offset clamped to the final scroll range. */
    int (*scroll_to)(void *ctx, uint32_t node_id, int64_t target_y_q4,
                     uint32_t jump_seq, uint64_t bind_incarnation,
                     bool restore);
} AMUIKitOps;

typedef struct AmIosHost AmIosHost;

AmIosHost *am_ios_host_create(uint32_t host_policy_mask, const AMUIKitOps *ops, void *ops_ctx);
/* feat-compact-slab: create a host with an explicit slab tier (WIDGET /
 * COMPACT / FEED / MAX) instead of the historical ~114 MiB worst-case default.
 * Returns NULL when ops is incomplete or cfg fails am_slab_config_valid(). */
AmIosHost *am_ios_host_create_with_config(uint32_t host_policy_mask, const AMUIKitOps *ops,
                                           void *ops_ctx, const AmSlabConfig *cfg);
AmIosHost *am_ios_host_create_with_config_profile(uint32_t profile, uint32_t host_policy_mask,
                                                   const AMUIKitOps *ops, void *ops_ctx,
                                                   const AmSlabConfig *cfg);
uint32_t am_ios_host_profile(const AmIosHost *host);
void am_ios_host_destroy(AmIosHost *host);
#ifndef ALIEN_TOUCH_AOT_ONLY
int am_ios_host_load_bytecode(AmIosHost *host, const uint8_t *ambc, size_t len);
#endif
int am_ios_host_register_aot(AmIosHost *host, const AmAotVTable *vtable);
bool am_ios_host_is_bulk_update(const AmIosHost *host);
bool am_ios_host_is_full_reset(const AmIosHost *host);

#if !defined(ALIEN_TOUCH_RELEASE) && !defined(ALIEN_TOUCH_AOT_ONLY)
int am_ios_host_hot_reload(AmIosHost *host, const uint8_t *ambc, size_t len,
                           const uint8_t *opt_viewport_amev, size_t opt_vp_len);
int am_ios_host_hot_reload_diff(AmIosHost *host, const uint8_t *ambc, size_t len,
                                const uint8_t *opt_viewport_amev, size_t opt_vp_len);
int am_ios_host_hot_reload_authenticated(AmIosHost *host, AmReloadAuth *auth,
                                         const uint8_t *req, size_t req_len,
                                         const uint8_t *opt_viewport_amev, size_t opt_vp_len,
                                         uint8_t out_host_mac[32]);
/* Wave 10 Track B: flagged dev-only live reload (AM_RELOAD_FLAG_DIFF /
 * AM_RELOAD_FLAG_AUTO_MIGRATE / AM_RELOAD_FLAG_FORCE_RESET). out_report is
 * optional. */
int am_ios_host_hot_reload_live(AmIosHost *host, const uint8_t *ambc, size_t len,
                                uint32_t flags, AmLiveReloadReport *out_report);
/* Wave 11 dev-only AmDevTape gesture replay. tape_start checkpoints the
 * committed State and records every committed raw AMEV turn (step_raw and
 * every am_ios_host_send_*) until tape_stop or the 64-turn tape is full.
 * tape_replay_reload loads `ambc`, replays the checkpoint + recorded turns
 * through the NEW update() (pass AM_RELOAD_FLAG_DIFF |
 * AM_RELOAD_FLAG_AUTO_MIGRATE to survive State schema edits) and applies the
 * final patch as one bulk turn. Any trap rolls the host back to its exact
 * prior committed state; out_report (optional) names the failed turn. */
int am_ios_host_tape_start(AmIosHost *host);
int am_ios_host_tape_stop(AmIosHost *host);
uint32_t am_ios_host_tape_count(const AmIosHost *host);
bool am_ios_host_tape_recording(const AmIosHost *host);
int am_ios_host_tape_replay_reload(AmIosHost *host, const uint8_t *ambc, size_t len,
                                   uint32_t flags, AmTapeReplayReport *out_report);
#endif

int am_ios_host_send_viewport(AmIosHost *host, int32_t w_q4, int32_t h_q4,
                              int32_t safe_top_q4, int32_t safe_bot_q4,
                              int32_t display_scale_q4);
int am_ios_host_send_viewport_reset(AmIosHost *host, int32_t w_q4,
                                    int32_t h_q4, int32_t safe_top_q4,
                                    int32_t safe_bot_q4,
                                    int32_t display_scale_q4);
int am_ios_host_invalidate_measure_env(AmIosHost *host);
int am_ios_host_send_tap(AmIosHost *host, uint32_t node_id, uint32_t handler_id,
                         uint32_t origin_view_epoch, uint32_t timestamp_ms);
int am_ios_host_send_scroll(AmIosHost *host, uint32_t node_id, uint32_t handler_id,
                            uint32_t origin_view_epoch, uint32_t origin_scroll_gen,
                            uint32_t sample_seq, int64_t scroll_y_q4,
                            int32_t viewport_h_q4, int32_t velocity_q4,
                            uint32_t timestamp_ms);
int am_ios_host_send_scroll_provenance(
    AmIosHost *host, uint32_t node_id, uint32_t handler_id,
    uint32_t origin_view_epoch, uint64_t origin_bind_incarnation,
    uint32_t origin_scroll_gen, uint32_t origin_jump_seq, uint32_t sample_seq,
    int64_t scroll_y_q4, int32_t viewport_h_q4, int32_t velocity_q4,
    uint32_t timestamp_ms);
int am_ios_host_get_scroll_state(const AmIosHost *host, uint32_t node_id,
                                 uint64_t *out_bind_incarnation,
                                 uint32_t *out_scroll_gen,
                                 uint32_t *out_jump_seq,
                                 int64_t *out_pending_logical_scroll,
                                 bool *out_has_pending_scroll);
int am_ios_host_send_text_change(AmIosHost *host, uint32_t node_id, uint32_t handler_id,
                                 uint32_t origin_view_epoch, uint32_t host_text_rev,
                                 const uint8_t *utf8, uint16_t len, uint32_t timestamp_ms);
/* AMEV v1 has one text event. Submit uses the same revisioned text record. */
int am_ios_host_send_text_submit(AmIosHost *host, uint32_t node_id, uint32_t handler_id,
                                 uint32_t origin_view_epoch, uint32_t host_text_rev,
                                 const uint8_t *utf8, uint16_t len, uint32_t timestamp_ms);
int am_ios_host_send_toggle(AmIosHost *host, uint32_t node_id, uint32_t handler_id,
                            uint32_t origin_view_epoch, bool on, uint32_t timestamp_ms);
/* AMEV v1 names modal dismissal EV_NAV_POP. */
int am_ios_host_send_dismiss_modal(AmIosHost *host, uint32_t origin_view_epoch,
                                   uint32_t resulting_depth, uint32_t timestamp_ms);
/* AM_PROFILE_UI_V1 gestures, native events, and effect completions. */
int am_ios_host_send_pinch(AmIosHost *host, uint32_t node_id, uint32_t handler_id,
                           uint32_t origin_view_epoch, int32_t scale_q8,
                           int32_t focal_x_q4, int32_t focal_y_q4,
                           uint32_t phase, uint32_t timestamp_ms);
int am_ios_host_send_pan(AmIosHost *host, uint32_t node_id, uint32_t handler_id,
                         uint32_t origin_view_epoch, int32_t dx_q4, int32_t dy_q4,
                         int16_t vx_pt_s, int16_t vy_pt_s,
                         uint32_t phase, uint32_t timestamp_ms);
int am_ios_host_send_double_tap(AmIosHost *host, uint32_t node_id, uint32_t handler_id,
                                uint32_t origin_view_epoch, int32_t x_q4, int32_t y_q4,
                                uint32_t timestamp_ms);
int am_ios_host_send_native_event(AmIosHost *host, uint32_t node_id, uint32_t handler_id,
                                  uint32_t origin_view_epoch, int32_t event_code,
                                  uint32_t arg1_u, int32_t arg2,
                                  const uint8_t *utf8, uint16_t len, uint32_t timestamp_ms);
int am_ios_host_send_effect_result(AmIosHost *host, uint32_t effect_id, int32_t status,
                                   uint32_t origin_code_epoch,
                                   const uint8_t *detail_utf8, uint16_t detail_len,
                                   uint32_t timestamp_ms);

/* Wave 3 (§A.5.1, §A.5.2, §A.5.3, §A.5.4) event senders & validators. */
int am_ios_host_send_viewport_insets(AmIosHost *host, int32_t w_q4, int32_t h_q4,
                                     int32_t safe_top_q4, int32_t safe_bottom_q4,
                                     int32_t safe_left_q4, int32_t safe_right_q4,
                                     int32_t keyboard_bottom_q4, int32_t scale_q4,
                                     bool request_reset, uint32_t timestamp_ms);
int am_ios_host_send_long_press(AmIosHost *host, uint32_t node_id, uint32_t handler_id,
                                uint32_t origin_view_epoch, uint32_t timestamp_ms);
int am_ios_host_send_swipe(AmIosHost *host, uint32_t node_id, uint32_t handler_id,
                           uint32_t origin_view_epoch, int32_t dx_q4, uint32_t direction,
                           int32_t dy_q4, uint32_t elapsed_ms, uint32_t timestamp_ms);
int am_ios_host_send_refresh(AmIosHost *host, uint32_t node_id, uint32_t handler_id,
                             uint32_t origin_view_epoch, int64_t pull_q4,
                             uint32_t timestamp_ms);
int am_ios_host_send_deep_link(AmIosHost *host, const uint8_t *route_utf8,
                               uint16_t route_len, uint32_t timestamp_ms);
int am_ios_host_send_lifecycle(AmIosHost *host, uint32_t lifecycle_kind,
                               uint32_t timestamp_ms);
/* Bounded 16-entry drop-newest deep-link FIFO (§A.5.4). */
int am_ios_host_enqueue_deep_link(AmIosHost *host, const uint8_t *route_utf8,
                                  uint16_t route_len);
int am_ios_host_drain_deep_link(AmIosHost *host, uint32_t timestamp_ms);
uint32_t am_ios_host_pending_deep_links(const AmIosHost *host);
bool am_ios_valid_image_uri(const uint8_t *uri, size_t len);
bool am_ios_valid_deep_link_route(const uint8_t *route, size_t len);

int am_ios_host_step_raw(AmIosHost *host, const uint8_t *amev, size_t amev_len);
int am_ios_host_apply_patch(AmIosHost *host, const AmPatchEnvelope *env,
                            bool *out_need_host_reset);
/* Wave 13B: universal monotonic AMBS v2 chunk + gated direct AMBP transport. */
int am_ios_host_apply_patch_gated(AmIosHost *host, const AmPatchEnvelope *env,
                                  bool *out_need_host_reset);
int am_ios_host_apply_ambs_chunk(AmIosHost *host, const uint8_t *chunk, size_t len,
                                 bool *out_need_host_reset);
/* Wave 14C: lazy zero-slab-growth variable-height LazyList & sticky-header host wiring. */
int am_ios_host_varlist_init(AmIosHost *host, uint32_t count, int32_t default_h_q4);
int am_ios_host_varlist_set_height_anchored(AmIosHost *host, uint32_t idx, int32_t new_h_q4,
                                            uint32_t anchor_idx, int64_t old_scroll_q4,
                                            int64_t viewport_h_q4, int64_t *out_delta,
                                            int64_t *out_new_scroll);
int am_ios_host_varlist_window(const AmIosHost *host, int64_t scroll_y_q4, int64_t viewport_h_q4,
                               uint32_t overscan, AmVarListWindow *out);
int am_ios_host_sticky_header(const AmPrimSection *sections, size_t count, int64_t scroll_y_q4,
                              AmPrimPinned *out);
int am_ios_host_read_effects(AmIosHost *host, const uint8_t **out_buf, uint32_t *out_len);
int am_ios_host_ack_effects(AmIosHost *host);

AmApp *am_ios_host_app(AmIosHost *host);
uint32_t am_ios_host_view_epoch(const AmIosHost *host);
uint32_t am_ios_host_frame_seq(const AmIosHost *host);
uint32_t am_ios_host_measure_env_gen(const AmIosHost *host);
uint32_t am_ios_host_root_id(const AmIosHost *host);
uint32_t am_ios_host_live_count(const AmIosHost *host);

#ifdef __cplusplus
}
#endif
#endif
