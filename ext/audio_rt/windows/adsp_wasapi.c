/* ext/audio_rt/windows/adsp_wasapi.c -- Windows WASAPI event-driven shared/exclusive shim implementation
 * over portable COM vtable structs (docs/ALIEN-AUDIO-DSP-PHASE3-DESIGN.md section 4.4). */
#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif

#include "adsp_wasapi.h"

#ifdef _WIN32
#include <malloc.h>
#endif
#include <stdlib.h>
#include <string.h>

static struct adsp_wasapi_active_ctx *wasapi_alloc_ctx(void) {
  size_t al = _Alignof(struct adsp_wasapi_active_ctx);
  if (al < sizeof(void *)) al = sizeof(void *);
  void *p = NULL;
#ifdef _WIN32
  p = _aligned_malloc(sizeof(struct adsp_wasapi_active_ctx), al);
  if (!p) return NULL;
#else
  if (posix_memalign(&p, al, sizeof(struct adsp_wasapi_active_ctx)) != 0 || !p) return NULL;
#endif
  memset(p, 0, sizeof(struct adsp_wasapi_active_ctx));
  return (struct adsp_wasapi_active_ctx *)p;
}

static void wasapi_free_ctx(struct adsp_wasapi_active_ctx *ctx) {
  if (!ctx) return;
#ifdef _WIN32
  _aligned_free(ctx);
#else
  free(ctx);
#endif
}

static uint32_t adsp_next_pow2_u32(uint32_t v) {
  if (v <= 2u) return 2u;
  v--;
  v |= v >> 1;
  v |= v >> 2;
  v |= v >> 4;
  v |= v >> 8;
  v |= v >> 16;
  return v + 1u;
}

int adsp_wasapi_init(struct adsp_wasapi_shim *sh,
                     const struct adsp_kernel_vtable *vt,
                     struct adsp_wasapi_audio_client *render_ctl,
                     struct adsp_wasapi_render_client *render_cli,
                     struct adsp_wasapi_audio_client *capture_ctl,
                     struct adsp_wasapi_capture_client *capture_cli,
                     uint32_t share_mode,
                     uint32_t has_validity_ch,
                     uint64_t quiesce_timeout_ns) {
  if (!sh || !vt || !render_ctl || !render_ctl->lpVtbl || !render_cli || !render_cli->lpVtbl) return 0;
  if (!render_ctl->lpVtbl->get_buffer_size || !render_cli->lpVtbl->get_buffer || !render_cli->lpVtbl->release_buffer) {
    return 0;
  }
  if (!adsp_validate_kernel_vtable(vt, ADSP_DEFAULT_H_MAX)) return 0;
  if (share_mode != ADSP_WASAPI_SHARE_SHARED && share_mode != ADSP_WASAPI_SHARE_EXCLUSIVE) return 0;
  if (share_mode == ADSP_WASAPI_SHARE_SHARED && !render_ctl->lpVtbl->get_current_padding) return 0;
  if (capture_ctl && !capture_ctl->lpVtbl) return 0;
  if (capture_cli && (!capture_cli->lpVtbl || !capture_ctl || !capture_ctl->lpVtbl ||
                      !capture_cli->lpVtbl->get_next_packet_size ||
                      !capture_cli->lpVtbl->get_buffer ||
                      !capture_cli->lpVtbl->release_buffer)) {
    return 0;
  }

  uint32_t ci = vt->channels_in();
  uint32_t co = vt->channels_out();
  if (ci > ADSP_WASAPI_MAX_CHANS || co > ADSP_WASAPI_MAX_CHANS || co == 0u) return 0;
  if (has_validity_ch && ci == 0u) return 0;

  memset(sh, 0, sizeof(*sh));
  sh->vt = *vt;
  sh->render_client_ctl = render_ctl;
  sh->render_client = render_cli;
  sh->capture_client_ctl = capture_ctl;
  sh->capture_client = capture_cli;
  sh->share_mode = share_mode;
  sh->has_validity_ch = has_validity_ch ? 1u : 0u;
  sh->quiesce_timeout_ns = (quiesce_timeout_ns > 0u) ? quiesce_timeout_ns : 500000000ull;
  adsp_shim_stats_init(&sh->stats);
  __atomic_store_n(&sh->active_ctx, NULL, __ATOMIC_RELAXED);
  return 1;
}

int adsp_wasapi_stop(struct adsp_wasapi_shim *sh) {
  if (!sh) return 0;
  struct adsp_wasapi_active_ctx *ctx = __atomic_exchange_n(&sh->active_ctx, NULL, __ATOMIC_ACQ_REL);
  if (!ctx) return 1;

  if (sh->capture_client_ctl && sh->capture_client_ctl->lpVtbl->stop) {
    (void)sh->capture_client_ctl->lpVtbl->stop(sh->capture_client_ctl);
  }
  if (sh->render_client_ctl && sh->render_client_ctl->lpVtbl->stop) {
    (void)sh->render_client_ctl->lpVtbl->stop(sh->render_client_ctl);
  }

  int q = adsp_gate_close_and_wait(&ctx->gate, sh->quiesce_timeout_ns);
  if (q == 1) {
    adsp_slab_free(ctx->slab, ctx->slab_bytes, ctx->slab_mlocked);
    ctx->slab = NULL;
    free(ctx->cap_fifo_mem);
    ctx->cap_fifo_mem = NULL;
    free(ctx->in_chunk_buf);
    ctx->in_chunk_buf = NULL;
    free(ctx->out_chunk_buf);
    ctx->out_chunk_buf = NULL;
    free(ctx->cap_pack_buf);
    ctx->cap_pack_buf = NULL;
  }
  ctx->retired_next = sh->retired_list;
  sh->retired_list = ctx;
  return q;
}

int adsp_wasapi_start(struct adsp_wasapi_shim *sh, uint32_t sample_rate) {
  if (!sh || sample_rate == 0u) return 0;
  if (!adsp_wasapi_stop(sh)) return 0;

  uint32_t buf_frames = 0u;
  if (sh->render_client_ctl->lpVtbl->get_buffer_size(sh->render_client_ctl, &buf_frames) != ADSP_WASAPI_S_OK ||
      buf_frames == 0u || buf_frames > 16384u) {
    return 0;
  }

  struct adsp_wasapi_active_ctx *ctx = wasapi_alloc_ctx();
  if (!ctx) return 0;
  adsp_gate_init(&ctx->gate);

  ctx->slab_bytes = sh->vt.slab_bytes();
  uint32_t slab_align = sh->vt.slab_align();
  ctx->max_frames = sh->vt.max_frames();
  ctx->channels_in = sh->vt.channels_in();
  ctx->channels_out = sh->vt.channels_out();
  ctx->has_validity_ch = sh->has_validity_ch;
  ctx->sample_rate = sample_rate;
  ctx->share_mode = sh->share_mode;
  ctx->buffer_frames = buf_frames;

  ctx->slab = adsp_slab_alloc(ctx->slab_bytes, slab_align, &ctx->slab_mlocked);
  if (!ctx->slab) {
    wasapi_free_ctx(ctx);
    return 0;
  }

  if (ctx->channels_in > 0u) {
    uint32_t fifo_cap = adsp_next_pow2_u32(buf_frames * 4u);
    if (fifo_cap < 256u) fifo_cap = 256u;
    ctx->cap_fifo_mem = (float *)calloc((size_t)fifo_cap * (size_t)ctx->channels_in, sizeof(float));
    ctx->in_chunk_buf = (float *)calloc((size_t)ctx->max_frames * (size_t)ctx->channels_in, sizeof(float));
    ctx->cap_pack_buf = (float *)calloc((size_t)ctx->max_frames * (size_t)ctx->channels_in, sizeof(float));
    if (!ctx->cap_fifo_mem || !ctx->in_chunk_buf || !ctx->cap_pack_buf ||
        adsp_fifo_init(&ctx->cap_fifo, ctx->cap_fifo_mem, fifo_cap, ctx->channels_in) != 0) {
      free(ctx->cap_fifo_mem);
      free(ctx->in_chunk_buf);
      free(ctx->cap_pack_buf);
      adsp_slab_free(ctx->slab, ctx->slab_bytes, ctx->slab_mlocked);
      wasapi_free_ctx(ctx);
      return 0;
    }
  }

  ctx->out_chunk_buf = (float *)calloc((size_t)ctx->max_frames * (size_t)ctx->channels_out, sizeof(float));
  if (!ctx->out_chunk_buf) {
    free(ctx->cap_fifo_mem);
    free(ctx->in_chunk_buf);
    free(ctx->cap_pack_buf);
    adsp_slab_free(ctx->slab, ctx->slab_bytes, ctx->slab_mlocked);
    wasapi_free_ctx(ctx);
    return 0;
  }

  if (sh->vt.init(ctx->slab, sample_rate) != ADSP_OK || sh->vt.prefault(ctx->slab) != ADSP_OK) {
    free(ctx->out_chunk_buf);
    free(ctx->cap_fifo_mem);
    free(ctx->in_chunk_buf);
    free(ctx->cap_pack_buf);
    adsp_slab_free(ctx->slab, ctx->slab_bytes, ctx->slab_mlocked);
    wasapi_free_ctx(ctx);
    return 0;
  }

  adsp_gate_publish_ready(&ctx->gate);
  (void)adsp_gate_open(&ctx->gate);
  __atomic_store_n(&sh->active_ctx, ctx, __ATOMIC_RELEASE);

  if (sh->capture_client_ctl && sh->capture_client_ctl->lpVtbl->start) {
    if (sh->capture_client_ctl->lpVtbl->start(sh->capture_client_ctl) != ADSP_WASAPI_S_OK) {
      (void)adsp_wasapi_stop(sh);
      return 0;
    }
  }
  if (sh->render_client_ctl->lpVtbl->start) {
    if (sh->render_client_ctl->lpVtbl->start(sh->render_client_ctl) != ADSP_WASAPI_S_OK) {
      (void)adsp_wasapi_stop(sh);
      return 0;
    }
  }
  return 1;
}

void adsp_wasapi_destroy(struct adsp_wasapi_shim *sh) {
  if (!sh) return;
  (void)adsp_wasapi_stop(sh);
  struct adsp_wasapi_active_ctx *r = sh->retired_list;
  while (r) {
    struct adsp_wasapi_active_ctx *next = r->retired_next;
    wasapi_free_ctx(r);
    r = next;
  }
  sh->retired_list = NULL;
}

/* Drain up to 16 pending WASAPI capture packets into `ctx->cap_fifo`, tagging every frame from a
 * `DATA_DISCONTINUITY`/`SILENT`/`TIMESTAMP_ERROR` packet with section 8.5 `capture_validity = 0.0f`. */
static void wasapi_drain_capture(struct adsp_wasapi_shim *sh, struct adsp_wasapi_active_ctx *ctx) {
  if (!sh->capture_client || ctx->channels_in == 0u) return;
  uint32_t ci = ctx->channels_in;
  uint32_t audio_ci = ctx->has_validity_ch ? (ci - 1u) : ci;

  for (uint32_t pkt = 0u; pkt < 16u; ++pkt) {
    uint32_t pkt_frames = 0u;
    if (sh->capture_client->lpVtbl->get_next_packet_size(sh->capture_client, &pkt_frames) != ADSP_WASAPI_S_OK ||
        pkt_frames == 0u) {
      break;
    }
    uint8_t *raw = NULL;
    uint32_t got_frames = 0u;
    uint32_t flags = 0u;
    uint64_t dev_pos = 0u, qpc_pos = 0u;
    if (sh->capture_client->lpVtbl->get_buffer(sh->capture_client, &raw, &got_frames, &flags,
                                               &dev_pos, &qpc_pos) != ADSP_WASAPI_S_OK) {
      break;
    }

    int is_silent = ((flags & ADSP_WASAPI_FLAG_SILENT) != 0u) || (raw == NULL);
    int is_discont = is_silent || ((flags & (ADSP_WASAPI_FLAG_DATA_DISCONTINUITY |
                                             ADSP_WASAPI_FLAG_TIMESTAMP_ERROR)) != 0u);
    float valid_mark = is_discont ? 0.0f : 1.0f;
    if (is_discont) {
      adsp_stat_inc(&sh->stats.ts_discontinuities);
      adsp_stat_add(&sh->stats.gap_frames_marked, got_frames);
      ctx->last_discontinuity_frames += got_frames;
    } else {
      ctx->last_clean_frames += got_frames;
    }

    uint32_t off = 0u;
    while (off < got_frames) {
      uint32_t chunk = got_frames - off;
      if (chunk > ctx->max_frames) chunk = ctx->max_frames;
      for (uint32_t f = 0u; f < chunk; ++f) {
        float *dst = ctx->cap_pack_buf + (size_t)f * (size_t)ci;
        for (uint32_t c = 0u; c < audio_ci; ++c) {
          float sample = 0.0f;
          if (!is_silent) {
            size_t byte_off = ((size_t)(off + f) * (size_t)audio_ci + (size_t)c) * sizeof(float);
            memcpy(&sample, raw + byte_off, sizeof(float));
          }
          dst[c] = sample;
        }
        if (ctx->has_validity_ch) {
          dst[ci - 1u] = valid_mark;
        }
      }
      uint32_t pushed = adsp_fifo_push(&ctx->cap_fifo, ctx->cap_pack_buf, chunk);
      if (pushed < chunk) {
        uint32_t lost = chunk - pushed;
        adsp_stat_inc(&sh->stats.ts_discontinuities);
        adsp_stat_add(&sh->stats.gap_frames_marked, lost);
        ctx->last_discontinuity_frames += lost;
        adsp_gate_mark_gap(&ctx->gate);
      }
      off += chunk;
    }
    (void)sh->capture_client->lpVtbl->release_buffer(sh->capture_client, got_frames);
  }
}

int32_t adsp_wasapi_pump_once(struct adsp_wasapi_shim *sh) {
  ADSP_RT_SCOPE_ENTER();
  if (!sh) {
    ADSP_RT_SCOPE_LEAVE();
    return ADSP_WASAPI_E_INVALIDARG;
  }

  struct adsp_wasapi_active_ctx *ctx = __atomic_load_n(&sh->active_ctx, __ATOMIC_ACQUIRE);
  if (!ctx || !adsp_gate_is_ready(&ctx->gate)) {
    adsp_stat_inc(&sh->stats.callbacks_rejected_unready);
    ADSP_RT_SCOPE_LEAVE();
    return ADSP_WASAPI_E_FAIL;
  }

  int gap = 0;
  enum adsp_gate_decision dec = adsp_gate_try_enter(&ctx->gate, &gap);
  if (dec != ADSP_GATE_ADMITTED) {
    if (dec == ADSP_GATE_CLOSED) adsp_stat_inc(&sh->stats.callbacks_rejected_closed);
    else adsp_stat_inc(&sh->stats.callbacks_rejected_held);
    ADSP_RT_SCOPE_LEAVE();
    return ADSP_WASAPI_E_FAIL;
  }

  adsp_stat_inc(&sh->stats.callbacks_admitted);
  ctx->last_discontinuity_frames = 0u;
  ctx->last_clean_frames = 0u;

  /* 1. Drain capture packets into SPSC FIFO with section 8.5 validity tagging. */
  wasapi_drain_capture(sh, ctx);

  /* 2. Compute frames to render: full buffer in exclusive mode, `buffer_frames - padding` in shared mode. */
  uint32_t avail = ctx->buffer_frames;
  if (ctx->share_mode == ADSP_WASAPI_SHARE_SHARED) {
    uint32_t pad = 0u;
    if (sh->render_client_ctl->lpVtbl->get_current_padding(sh->render_client_ctl, &pad) != ADSP_WASAPI_S_OK) {
      adsp_gate_mark_gap(&ctx->gate);
      adsp_gate_exit(&ctx->gate);
      ADSP_RT_SCOPE_LEAVE();
      return ADSP_WASAPI_E_FAIL;
    }
    avail = (pad < ctx->buffer_frames) ? (ctx->buffer_frames - pad) : 0u;
  }

  if (avail == 0u) {
    if (gap) adsp_gate_mark_gap(&ctx->gate);
    adsp_gate_exit(&ctx->gate);
    ADSP_RT_SCOPE_LEAVE();
    return ADSP_WASAPI_S_EMPTY;
  }

  uint8_t *render_raw = NULL;
  if (sh->render_client->lpVtbl->get_buffer(sh->render_client, avail, &render_raw) != ADSP_WASAPI_S_OK ||
      !render_raw) {
    adsp_stat_inc(&sh->stats.callbacks_bad_buffers);
    adsp_gate_mark_gap(&ctx->gate);
    adsp_gate_exit(&ctx->gate);
    ADSP_RT_SCOPE_LEAVE();
    return ADSP_WASAPI_E_FAIL;
  }

  adsp_shim_stats_record_frames(&sh->stats, avail);
  uint32_t ci = ctx->channels_in;
  uint32_t co = ctx->channels_out;
  uint32_t off = 0u;
  int32_t status = ADSP_WASAPI_S_OK;

  while (off < avail) {
    uint32_t chunk = avail - off;
    if (chunk > ctx->max_frames) chunk = ctx->max_frames;

    if (ci > 0u) {
      uint32_t popped = adsp_fifo_pop(&ctx->cap_fifo, ctx->in_chunk_buf, chunk);
      if (popped < chunk) {
        /* Underrun on capture FIFO -> zero-fill remaining frames AND mark capture_validity = 0.0f! */
        size_t rem_floats = (size_t)(chunk - popped) * (size_t)ci;
        memset(ctx->in_chunk_buf + (size_t)popped * (size_t)ci, 0, rem_floats * sizeof(float));
        if (ctx->has_validity_ch) {
          adsp_stat_add(&sh->stats.gap_frames_marked, chunk - popped);
        }
      }
      if (gap && off == 0u && ctx->has_validity_ch && popped > 0u) {
        /* Prior gate discontinuity: invalidate frame 0 capture_validity (Section 8.5). */
        ctx->in_chunk_buf[ci - 1u] = 0.0f;
        adsp_stat_inc(&sh->stats.gap_frames_marked);
      }
    }

    const float *in_arg = (ci > 0u) ? ctx->in_chunk_buf : NULL;
    if (sh->vt.process_interleaved(ctx->slab, in_arg, ctx->out_chunk_buf, chunk) != ADSP_OK) {
      adsp_stat_inc(&sh->stats.chunk_errors);
      adsp_gate_mark_gap(&ctx->gate);
      memset(render_raw + (size_t)off * (size_t)co * sizeof(float), 0,
             (size_t)(avail - off) * (size_t)co * sizeof(float));
      status = ADSP_WASAPI_E_FAIL;
      break;
    }
    memcpy(render_raw + (size_t)off * (size_t)co * sizeof(float), ctx->out_chunk_buf,
           (size_t)chunk * (size_t)co * sizeof(float));
    off += chunk;
  }

  int32_t rel_rc = sh->render_client->lpVtbl->release_buffer(sh->render_client, avail, 0u);
  if (rel_rc != ADSP_WASAPI_S_OK) {
    adsp_gate_mark_gap(&ctx->gate);
    status = ADSP_WASAPI_E_FAIL;
  }
  if (status == ADSP_WASAPI_S_OK) {
    adsp_stat_add(&sh->stats.frames_rendered, avail);
  }
  adsp_gate_exit(&ctx->gate);
  ADSP_RT_SCOPE_LEAVE();
  return status;
}
