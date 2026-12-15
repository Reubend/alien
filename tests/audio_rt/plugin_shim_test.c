/* tests/audio_rt/plugin_shim_test.c -- comprehensive verification harness for Phase 3 Track A3:
 * - Real loadable `.so` CLAP v1.2 plugin wrapping W1 (`adsp_w1_biquad8`), W3 (`adsp_w3_synth64`), W5 (`adsp_w5_freeverb`);
 * - Repeated activate/deactivate cycles & deterministic paused load-before-enter race;
 * - Param slots 32..63 (64-bit dirty bitset decoupled from arbitrary kernel IDs);
 * - Held note surviving 300 automation events, Note Off at index 300, 10,000-event burst clearing all 64 gates;
 * - Forced `_ring_push_n` error preserving `pending_note_off_mask` before monotonic drain;
 * - AUv3 pure-C render helper (`adsp_auv3_render_c`), `mData == NULL`, `INT64_MIN`/`INT64_MAX` with `off > 0`;
 * - WASAPI mock COM vtable harness (shared & exclusive, multi-chunk `_process_interleaved`, §8.5 discontinuity flags).
 *
 * Runs under `LD_PRELOAD=libadsp_rt_interpose.so`, UBSan trap, and Valgrind `--fair-sched=yes`.
 */
#define _POSIX_C_SOURCE 200809L

#include <dlfcn.h>
#include <math.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "adsp_abi.h"
#include "native/adsp_gate.h"
#include "native/adsp_fifo.h"
#include "clap/adsp_clap_adapter.h"
#include "apple/adsp_auv3.h"
#include "windows/adsp_wasapi.h"

ADSP_DECLARE_KERNEL(adsp_w1_biquad8);
ADSP_DECLARE_KERNEL(adsp_w3_synth64);
ADSP_DECLARE_KERNEL(adsp_w5_freeverb);

#define CHECK(cond, msg)                                                              \
  do {                                                                                \
    if (!(cond)) {                                                                    \
      fprintf(stderr, "[FAIL] plugin_shim_test:%d: %s\n", __LINE__, (msg));           \
      return 1;                                                                       \
    }                                                                                 \
  } while (0)

/* ---- Dynamic CLAP Event List Helper ---- */
struct test_ev_list {
  const clap_event_header_t **items;
  uint32_t count;
};

static uint32_t ev_list_size(const clap_input_events_t *l) {
  return ((const struct test_ev_list *)l->ctx)->count;
}

static const clap_event_header_t *ev_list_get(const clap_input_events_t *l, uint32_t i) {
  const struct test_ev_list *tl = (const struct test_ev_list *)l->ctx;
  return (i < tl->count) ? tl->items[i] : NULL;
}

static clap_event_note_t mk_note(uint16_t type, uint32_t t, int32_t nid, int16_t ch, int16_t key, double vel) {
  clap_event_note_t e;
  memset(&e, 0, sizeof(e));
  e.header.size = (uint32_t)sizeof(e);
  e.header.time = t;
  e.header.space_id = CLAP_CORE_EVENT_SPACE_ID;
  e.header.type = type;
  e.note_id = nid;
  e.port_index = 0;
  e.channel = ch;
  e.key = key;
  e.velocity = vel;
  return e;
}

static clap_event_param_value_t mk_param(uint32_t t, clap_id pid, double val) {
  clap_event_param_value_t e;
  memset(&e, 0, sizeof(e));
  e.header.size = (uint32_t)sizeof(e);
  e.header.time = t;
  e.header.space_id = CLAP_CORE_EVENT_SPACE_ID;
  e.header.type = CLAP_EVENT_PARAM_VALUE;
  e.param_id = pid;
  e.note_id = -1;
  e.port_index = -1;
  e.channel = -1;
  e.key = -1;
  e.value = val;
  return e;
}

static int popcount64(uint64_t x) {
  return __builtin_popcountll(x);
}

/* ---- 1. Memory stream for CLAP state save/load ---- */
struct mem_stream {
  uint8_t buf[4096];
  size_t len;
  size_t pos;
};

static int64_t ms_write(const clap_ostream_t *s, const void *b, uint64_t sz) {
  struct mem_stream *ms = (struct mem_stream *)s->ctx;
  if (ms->len + sz > sizeof(ms->buf)) return -1;
  memcpy(ms->buf + ms->len, b, (size_t)sz);
  ms->len += (size_t)sz;
  return (int64_t)sz;
}

static int64_t ms_read(const clap_istream_t *s, void *b, uint64_t sz) {
  struct mem_stream *ms = (struct mem_stream *)s->ctx;
  if (ms->pos + sz > ms->len) return -1;
  memcpy(b, ms->buf + ms->pos, (size_t)sz);
  ms->pos += (size_t)sz;
  return (int64_t)sz;
}

/* ---- 2. Paused Load-Before-Enter Race Harness ---- */
struct pause_race_ctx {
  const clap_plugin_t *plugin;
  _Atomic int hit_hook;
  _Atomic int release_hook;
  _Atomic int proc_status;
};

static void pause_load_hook(void *u) {
  struct pause_race_ctx *rc = (struct pause_race_ctx *)u;
  atomic_store_explicit(&rc->hit_hook, 1, memory_order_release);
  while (atomic_load_explicit(&rc->release_hook, memory_order_acquire) == 0) {
    /* Busy spin inside RT callback scope (zero syscalls/locks -> RT-interposer safe). */
    __asm__ volatile("" ::: "memory");
  }
}

static void *pause_audio_thread(void *u) {
  struct pause_race_ctx *rc = (struct pause_race_ctx *)u;
  float out_l[128] = {0}, out_r[128] = {0};
  float *out_ptrs[2] = {out_l, out_r};
  clap_audio_buffer_t ob;
  memset(&ob, 0, sizeof(ob));
  ob.data32 = out_ptrs;
  ob.channel_count = 2u;

  clap_process_t pr;
  memset(&pr, 0, sizeof(pr));
  pr.frames_count = 128u;
  pr.audio_outputs = &ob;
  pr.audio_outputs_count = 1u;

  clap_process_status st = rc->plugin->process(rc->plugin, &pr);
  atomic_store_explicit(&rc->proc_status, (int)st, memory_order_release);
  return NULL;
}

/* ---- 3. Fault-Injecting `_ring_push_n` Wrapper for W3 ---- */
static _Atomic int g_fail_ring_push = 0;

static int32_t w3_fault_ring_push_n(void *slab, const struct adsp_event *evs, uint32_t n) {
  if (atomic_load_explicit(&g_fail_ring_push, memory_order_acquire) != 0) {
    return ADSP_ERR_FULL;
  }
  return adsp_w3_synth64_ring_push_n(slab, evs, n);
}

/* ---- Test A: Real Loadable `.so` CLAP Plugin (W1, W3, W5) ---- */
static int test_clap_so_plugins(const char *so_path) {
  void *dl = dlopen(so_path, RTLD_NOW | RTLD_LOCAL);
  CHECK(dl != NULL, "dlopen CLAP .so failed");

  const clap_plugin_entry_t *entry = (const clap_plugin_entry_t *)dlsym(dl, "clap_entry");
  CHECK(entry != NULL, "dlsym clap_entry failed");
  CHECK(clap_version_is_compatible(entry->clap_version), "clap_version incompatible");
  CHECK(entry->init(so_path), "clap_entry.init failed");

  const clap_plugin_factory_t *fac =
      (const clap_plugin_factory_t *)entry->get_factory(CLAP_PLUGIN_FACTORY_ID);
  CHECK(fac != NULL, "get_factory failed");
  CHECK(fac->get_plugin_count(fac) == 3u, "expected 3 plugins (W1, W3, W5)");

  clap_host_t host;
  memset(&host, 0, sizeof(host));
  host.clap_version.major = 1u;
  host.clap_version.minor = 2u;
  host.name = "adsp-test-host";

  /* Test W1 biquad8 (in-place audio, data64 rejection, repeated activate/deactivate). */
  const clap_plugin_descriptor_t *d_w1 = fac->get_plugin_descriptor(fac, 0u);
  CHECK(d_w1 && strcmp(d_w1->id, "org.alien.audio_rt.w1_biquad8") == 0, "W1 descriptor mismatch");
  const clap_plugin_t *p_w1 = fac->create_plugin(fac, &host, d_w1->id);
  CHECK(p_w1 && p_w1->init(p_w1), "W1 create/init failed");

  /* Reject NaN / sub-1Hz sample rates cleanly without float-to-int UB. */
  CHECK(!p_w1->activate(p_w1, (double)NAN, 1u, 512u), "W1 must reject NaN sample rate");
  CHECK(!p_w1->activate(p_w1, 0.1, 1u, 512u), "W1 must reject <1 Hz sample rate");

  for (int cyc = 0; cyc < 16; ++cyc) {
    CHECK(p_w1->activate(p_w1, 48000.0, 1u, 512u), "W1 activate failed");
    float buf_l[256], buf_r[256];
    for (int i = 0; i < 256; ++i) {
      buf_l[i] = (i == 0) ? 1.0f : 0.0f;
      buf_r[i] = (i == 0) ? -1.0f : 0.0f;
    }
    /* In-place aliased host buffers (`in == out`) across > max_frames (256 > 128)! */
    float *ptrs[2] = {buf_l, buf_r};
    clap_audio_buffer_t ab;
    memset(&ab, 0, sizeof(ab));
    ab.data32 = ptrs;
    ab.channel_count = 2u;
    ab.constant_mask = 3ull; /* Must be cleared by plugin on non-constant render. */
    clap_process_t pr;
    memset(&pr, 0, sizeof(pr));
    pr.frames_count = 256u;
    pr.audio_inputs = &ab;
    pr.audio_inputs_count = 1u;
    pr.audio_outputs = &ab;
    pr.audio_outputs_count = 1u;
    CHECK(p_w1->process(p_w1, &pr) == CLAP_PROCESS_CONTINUE, "W1 in-place process failed");
    CHECK(ab.constant_mask == 0ull, "W1 must clear output constant_mask");
    CHECK(fabsf(buf_l[0]) > 0.0f && fabsf(buf_r[0]) > 0.0f, "W1 produced silent impulse response");

    /* Reject `data64`-only buffers cleanly. */
    double d_l[64] = {0}, d_r[64] = {0};
    double *dptrs[2] = {d_l, d_r};
    clap_audio_buffer_t ab64;
    memset(&ab64, 0, sizeof(ab64));
    ab64.data32 = NULL;
    ab64.data64 = dptrs;
    ab64.channel_count = 2u;
    pr.frames_count = 64u;
    pr.audio_inputs = &ab64;
    pr.audio_outputs = &ab64;
    CHECK(p_w1->process(p_w1, &pr) == CLAP_PROCESS_ERROR, "W1 must reject data64-only buffers");

    p_w1->deactivate(p_w1);
  }
  p_w1->destroy(p_w1);

  /* Test W5 freeverb (params->flush + state save/load + audio). */
  const clap_plugin_descriptor_t *d_w5 = fac->get_plugin_descriptor(fac, 2u);
  CHECK(d_w5 && strcmp(d_w5->id, "org.alien.audio_rt.w5_freeverb") == 0, "W5 descriptor mismatch");
  const clap_plugin_t *p_w5 = fac->create_plugin(fac, &host, d_w5->id);
  CHECK(p_w5 && p_w5->init(p_w5), "W5 create/init failed");
  const clap_plugin_params_t *pm5 =
      (const clap_plugin_params_t *)p_w5->get_extension(p_w5, CLAP_EXT_PARAMS);
  const clap_plugin_state_t *st5 =
      (const clap_plugin_state_t *)p_w5->get_extension(p_w5, CLAP_EXT_STATE);
  CHECK(pm5 && st5 && pm5->count(p_w5) >= 4u, "W5 extensions missing");

  /* Flush parameter edit while inactive -> verify preserved across activate() and state save/load! */
  clap_event_param_value_t fv_ev = mk_param(0u, 0u, 0.85);
  const clap_event_header_t *fv_arr[1] = {&fv_ev.header};
  struct test_ev_list fv_tl = {fv_arr, 1u};
  clap_input_events_t fv_in = {&fv_tl, ev_list_size, ev_list_get};
  pm5->flush(p_w5, &fv_in, NULL);
  double got_v = 0.0;
  CHECK(pm5->get_value(p_w5, 0u, &got_v) && fabs(got_v - 0.85) < 1e-9, "W5 inactive flush failed");

  struct mem_stream ms;
  memset(&ms, 0, sizeof(ms));
  clap_ostream_t os = {&ms, ms_write};
  clap_istream_t is = {&ms, ms_read};
  CHECK(st5->save(p_w5, &os), "W5 state save failed");
  CHECK(adsp_clap_set_param_offthread(p_w5, 0u, 0.1), "W5 offthread set failed");
  /* Truncated state load must fail atomically without corrupting parameter 0 (stays 0.1). */
  struct mem_stream ms_trunc = ms;
  ms_trunc.pos = 0u;
  ms_trunc.len = 12u + 12u; /* Header (12B) + only 1 of 6 params -> truncated! */
  clap_istream_t is_trunc = {&ms_trunc, ms_read};
  CHECK(!st5->load(p_w5, &is_trunc), "W5 truncated state load must fail");
  CHECK(pm5->get_value(p_w5, 0u, &got_v) && fabs(got_v - 0.1) < 1e-9, "W5 failed load must not partially mutate state");
  CHECK(!pm5->text_to_value(p_w5, 0u, "NaN", &got_v), "W5 text_to_value must reject NaN");
  CHECK(!pm5->text_to_value(p_w5, 0u, "inf", &got_v), "W5 text_to_value must reject inf");
  CHECK(st5->load(p_w5, &is), "W5 state load failed");
  CHECK(pm5->get_value(p_w5, 0u, &got_v) && fabs(got_v - 0.85) < 1e-9, "W5 state restore mismatch");

  CHECK(p_w5->activate(p_w5, 48000.0, 1u, 256u), "W5 activate failed");
  pm5->flush(p_w5, &fv_in, NULL);
  float w5_in_l[128] = {1.0f}, w5_in_r[128] = {1.0f};
  float w5_out_l[128] = {0}, w5_out_r[128] = {0};
  float *w5_ip[2] = {w5_in_l, w5_in_r};
  float *w5_op[2] = {w5_out_l, w5_out_r};
  clap_audio_buffer_t w5_ib = {w5_ip, NULL, 2u, 0u, 0u};
  clap_audio_buffer_t w5_ob = {w5_op, NULL, 2u, 0u, 0u};
  clap_process_t w5_pr;
  memset(&w5_pr, 0, sizeof(w5_pr));
  w5_pr.frames_count = 128u;
  w5_pr.audio_inputs = &w5_ib;
  w5_pr.audio_inputs_count = 1u;
  w5_pr.audio_outputs = &w5_ob;
  w5_pr.audio_outputs_count = 1u;
  CHECK(p_w5->process(p_w5, &w5_pr) == CLAP_PROCESS_CONTINUE, "W5 process failed");
  p_w5->deactivate(p_w5);
  p_w5->destroy(p_w5);

  /* Test W3 synth64 from `.so`: slot_idx 0..5 -> 128..133, held note surviving 300 automation events,
   * Note Off at index 300, 10,000-event burst clearing all 64 voice gates, and paused load-before-enter race! */
  const clap_plugin_descriptor_t *d_w3 = fac->get_plugin_descriptor(fac, 1u);
  CHECK(d_w3 && strcmp(d_w3->id, "org.alien.audio_rt.w3_synth64") == 0, "W3 descriptor mismatch");
  const clap_plugin_t *p_w3 = fac->create_plugin(fac, &host, d_w3->id);
  CHECK(p_w3 && p_w3->init(p_w3), "W3 create/init failed");
  const clap_plugin_params_t *pm3 =
      (const clap_plugin_params_t *)p_w3->get_extension(p_w3, CLAP_EXT_PARAMS);
  CHECK(pm3 && pm3->count(p_w3) == 6u, "W3 must expose 6 control params");
  for (uint32_t s = 0u; s < 6u; ++s) {
    clap_param_info_t pi;
    CHECK(pm3->get_info(p_w3, s, &pi) && pi.id == 128u + s, "W3 slot_idx 0..5 -> IDs 128..133 mismatch");
  }

  CHECK(p_w3->activate(p_w3, 48000.0, 1u, 128u), "W3 activate failed");

  float o3_l[128], o3_r[128];
  float *o3_p[2] = {o3_l, o3_r};
  clap_audio_buffer_t o3_b = {o3_p, NULL, 2u, 0u, 0u};

  /* Call 1: Note On (key 60, note_id 100). */
  clap_event_note_t n_on = mk_note(CLAP_EVENT_NOTE_ON, 0u, 100, 0, 60, 0.9);
  const clap_event_header_t *ev1_a[1] = {&n_on.header};
  struct test_ev_list tl1 = {ev1_a, 1u};
  clap_input_events_t in1 = {&tl1, ev_list_size, ev_list_get};
  clap_process_t pr3;
  memset(&pr3, 0, sizeof(pr3));
  pr3.frames_count = 128u;
  pr3.audio_outputs = &o3_b;
  pr3.audio_outputs_count = 1u;
  pr3.in_events = &in1;
  CHECK(p_w3->process(p_w3, &pr3) == CLAP_PROCESS_CONTINUE, "W3 Note On failed");
  CHECK(adsp_clap_get_active_voice_mask(p_w3) == 1ull, "W3 voice 0 should be active");
  CHECK(adsp_clap_get_pending_note_off_mask(p_w3) == 0ull, "W3 pending_note_off_mask should be 0");

  /* Call 2: 300 parameter automation events (indices 0..299) -> held note MUST survive! */
  clap_event_param_value_t auto_evs[300];
  const clap_event_header_t *auto_ptrs[301];
  for (uint32_t i = 0u; i < 300u; ++i) {
    auto_evs[i] = mk_param(i % 128u, 128u, 0.25 + 0.001 * (double)(i % 50u));
    auto_ptrs[i] = &auto_evs[i].header;
  }
  struct test_ev_list tl2 = {auto_ptrs, 300u};
  clap_input_events_t in2 = {&tl2, ev_list_size, ev_list_get};
  pr3.in_events = &in2;
  CHECK(p_w3->process(p_w3, &pr3) == CLAP_PROCESS_CONTINUE, "W3 300 automation events failed");
  CHECK(adsp_clap_get_active_voice_mask(p_w3) == 1ull, "Held note must survive 300 automation events");
  CHECK(adsp_clap_get_pending_note_off_mask(p_w3) == 0ull, "300 automation events must not arm note-off mask");
  float energy = 0.0f;
  for (int i = 0; i < 128; ++i) energy += o3_l[i] * o3_l[i] + o3_r[i] * o3_r[i];
  CHECK(energy > 1e-6f, "W3 held note audio died during 300 automation events");

  /* Call 3: 300 automation events (0..299) + Note Off at index 300 -> suffix scan arms voice 0! */
  clap_event_note_t n_off = mk_note(CLAP_EVENT_NOTE_OFF, 64u, 100, 0, 60, 0.0);
  auto_ptrs[300] = &n_off.header;
  struct test_ev_list tl3 = {auto_ptrs, 301u};
  clap_input_events_t in3 = {&tl3, ev_list_size, ev_list_get};
  pr3.in_events = &in3;
  CHECK(p_w3->process(p_w3, &pr3) == CLAP_PROCESS_CONTINUE, "W3 Note Off at index 300 failed");
  CHECK(adsp_clap_get_pending_note_off_mask(p_w3) == 1ull, "Note Off at index 300 must arm bit 0");

  /* Call 4: empty events -> priority drain immediately clears bit 0! */
  pr3.in_events = NULL;
  CHECK(p_w3->process(p_w3, &pr3) == CLAP_PROCESS_CONTINUE, "W3 priority drain failed");
  CHECK(adsp_clap_get_pending_note_off_mask(p_w3) == 0ull, "Voice 0 pending_note_off_mask must drain to 0");
  CHECK(adsp_clap_get_active_voice_mask(p_w3) == 0ull, "Voice 0 must be released cleanly");

  /* Call 5: Trigger ALL 64 voices, then send 10,000-event burst with sole Note Off at index 9,999! */
  clap_event_note_t all64_on[64];
  const clap_event_header_t *all64_p[64];
  for (uint32_t v = 0u; v < 64u; ++v) {
    all64_on[v] = mk_note(CLAP_EVENT_NOTE_ON, 0u, (int32_t)(1000 + v), 0, (int16_t)(36 + (v % 48)), 0.8);
    all64_p[v] = &all64_on[v].header;
  }
  /* Push in 4 batches of 16 voices so ring capacity never saturates during Note On setup. */
  for (uint32_t b = 0u; b < 4u; ++b) {
    struct test_ev_list tlb = {all64_p + b * 16u, 16u};
    clap_input_events_t inb = {&tlb, ev_list_size, ev_list_get};
    pr3.in_events = &inb;
    CHECK(p_w3->process(p_w3, &pr3) == CLAP_PROCESS_CONTINUE, "W3 64-voice setup failed");
  }
  CHECK(adsp_clap_get_active_voice_mask(p_w3) == UINT64_MAX, "All 64 voices must be active");

  const clap_event_header_t **burst10k =
      (const clap_event_header_t **)malloc(10000u * sizeof(const clap_event_header_t *));
  CHECK(burst10k != NULL, "oom burst10k");
  clap_event_param_value_t dummy_auto = mk_param(0u, 129u, 0.8);
  clap_event_note_t tail_off = mk_note(CLAP_EVENT_NOTE_OFF, 0u, 1000, 0, 36, 0.0);
  for (uint32_t i = 0u; i < 9999u; ++i) burst10k[i] = &dummy_auto.header;
  burst10k[9999] = &tail_off.header;
  struct test_ev_list tl10k = {burst10k, 10000u};
  clap_input_events_t in10k = {&tl10k, ev_list_size, ev_list_get};
  pr3.in_events = &in10k;
  CHECK(p_w3->process(p_w3, &pr3) == CLAP_PROCESS_CONTINUE, "W3 10,000-event burst failed");
  free(burst10k);
  CHECK(adsp_clap_get_pending_note_off_mask(p_w3) == UINT64_MAX, "10,000-event burst must arm all 64 bits");

  /* Drain monotonically across ceil(64/16) = 4 chunks: 64 -> 48 -> 32 -> 16 -> 0! */
  pr3.in_events = NULL;
  int prev_pop = 64;
  for (int step = 0; step < 4; ++step) {
    CHECK(p_w3->process(p_w3, &pr3) == CLAP_PROCESS_CONTINUE, "W3 monotonic drain step failed");
    int cur_pop = popcount64(adsp_clap_get_pending_note_off_mask(p_w3));
    CHECK(cur_pop < prev_pop, "pending_note_off_mask must decrease strictly monotonically");
    prev_pop = cur_pop;
  }
  CHECK(adsp_clap_get_pending_note_off_mask(p_w3) == 0ull, "All 64 pending note-offs must reach 0 in 4 chunks");
  CHECK(adsp_clap_get_active_voice_mask(p_w3) == 0ull, "All 64 voices must be cleared after 10,000-event burst");

  /* NaN Note On velocity must never poison DSP output; reset() must cleanly silence voices. */
  clap_event_note_t n_nan = mk_note(CLAP_EVENT_NOTE_ON, 0u, 200, 0, 62, (double)NAN);
  const clap_event_header_t *ev_nan_a[1] = {&n_nan.header};
  struct test_ev_list tl_nan = {ev_nan_a, 1u};
  clap_input_events_t in_nan = {&tl_nan, ev_list_size, ev_list_get};
  pr3.in_events = &in_nan;
  CHECK(p_w3->process(p_w3, &pr3) == CLAP_PROCESS_CONTINUE, "W3 NaN-velocity Note On failed");
  for (int i = 0; i < 128; ++i) {
    CHECK(isfinite(o3_l[i]) && isfinite(o3_r[i]), "W3 NaN velocity poisoned output");
  }
  p_w3->reset(p_w3);
  CHECK(adsp_clap_get_active_voice_mask(p_w3) == 0ull, "W3 reset must clear active voices");
  CHECK(adsp_clap_get_pending_note_off_mask(p_w3) == 0ull, "W3 reset must clear pending note-offs");

  /* Paused load-before-enter race test! */
  struct pause_race_ctx prc;
  prc.plugin = p_w3;
  atomic_store(&prc.hit_hook, 0);
  atomic_store(&prc.release_hook, 0);
  atomic_store(&prc.proc_status, -1);
  adsp_clap_set_load_hook(p_w3, pause_load_hook, &prc);

  pthread_t th;
  CHECK(pthread_create(&th, NULL, pause_audio_thread, &prc) == 0, "pthread_create pause race failed");
  while (atomic_load_explicit(&prc.hit_hook, memory_order_acquire) == 0) {
    /* Wait until audio thread has loaded active_ctx and paused right before gate_try_enter. */
  }
  /* Deactivate on control thread while audio thread holds stale `ctx` pointer! */
  p_w3->deactivate(p_w3);
  atomic_store_explicit(&prc.release_hook, 1, memory_order_release);
  CHECK(pthread_join(th, NULL) == 0, "pthread_join pause race failed");
  CHECK(atomic_load(&prc.proc_status) == CLAP_PROCESS_ERROR,
        "Paused audio thread must observe CLOSED gate and return CLAP_PROCESS_ERROR without UAF");

  p_w3->destroy(p_w3);
  entry->deinit();
  dlclose(dl);
  return 0;
}

/* Hostile CLAP stream callbacks returning > size or INT64_MAX after a partial chunk (wraparound test). */
struct hostile_stream_ctx {
  int call;
  int mode; /* 0 = overshoot size+1; 1 = 1 byte then INT64_MAX wraparound */
};
static int64_t hostile_istream_read(const clap_istream_t *s, void *buf, uint64_t sz) {
  struct hostile_stream_ctx *c = (struct hostile_stream_ctx *)s->ctx;
  int n = c->call++;
  if (c->mode == 0) {
    if (sz > 0u) ((uint8_t *)buf)[0] = 0u;
    return (int64_t)sz + 1;
  }
  if (n == 0) {
    if (sz > 0u) ((uint8_t *)buf)[0] = 0x41u;
    return 1;
  }
  return INT64_MAX;
}
static int64_t hostile_ostream_write(const clap_ostream_t *s, const void *buf, uint64_t sz) {
  (void)buf;
  struct hostile_stream_ctx *c = (struct hostile_stream_ctx *)s->ctx;
  int n = c->call++;
  if (c->mode == 0) return (int64_t)sz + 1;
  return (n == 0) ? 1 : INT64_MAX;
}

/* ---- Test B: Param Slots 32..63 + Forced `_ring_push_n` Error Preserving Mask ---- */
static int test_clap_slots64_and_ring_err(void) {
  /* Build a 64-param descriptor targeting W3's `dt_0..dt_63` (slots 0..63 -> IDs 0..63, testing slots 32..63!). */
  struct adsp_param_desc p64[64];
  char names[64][16];
  for (uint32_t i = 0u; i < 64u; ++i) {
    snprintf(names[i], sizeof(names[i]), "p_%u", i);
    p64[i].id = i;
    p64[i].name = names[i];
    p64[i].min_val = 0.00001;
    p64[i].max_val = 0.45;
    p64[i].default_val = 0.01;
  }
  struct adsp_note_map nm = {64u, 0u, 1u, 64u, 0u, ADSP_PARAM_NONE, ADSP_PITCH_DT_NORM};
  struct adsp_plugin_desc desc = {ADSP_ABI_VERSION_V1, "org.alien.test.slots64", "Slots64", 64u, p64, &nm, 1u};
  clap_plugin_descriptor_t cdesc;
  memset(&cdesc, 0, sizeof(cdesc));
  cdesc.clap_version.major = 1u;
  cdesc.clap_version.minor = 2u;
  cdesc.id = desc.id;
  cdesc.name = desc.name;

  struct adsp_kernel_vtable vt = ADSP_KERNEL_VTABLE(adsp_w3_synth64);
  vt.ring_push_n = w3_fault_ring_push_n;

  const clap_plugin_t *p = adsp_clap_plugin_create(&vt, &desc, &cdesc, NULL, 500000000ull);
  CHECK(p && p->init(p) && p->activate(p, 48000.0, 1u, 128u), "slots64 create/activate failed");

  /* Set high slots 32, 47, 63 off-thread! */
  CHECK(adsp_clap_set_param_offthread(p, 32u, 0.11), "slot 32 set failed");
  CHECK(adsp_clap_set_param_offthread(p, 47u, 0.22), "slot 47 set failed");
  CHECK(adsp_clap_set_param_offthread(p, 63u, 0.33), "slot 63 set failed");

  const clap_plugin_params_t *pm = (const clap_plugin_params_t *)p->get_extension(p, CLAP_EXT_PARAMS);
  double v32 = 0.0, v47 = 0.0, v63 = 0.0;
  CHECK(pm->get_value(p, 32u, &v32) && fabs(v32 - 0.11) < 1e-9, "slot 32 readback mismatch");
  CHECK(pm->get_value(p, 47u, &v47) && fabs(v47 - 0.22) < 1e-9, "slot 47 readback mismatch");
  CHECK(pm->get_value(p, 63u, &v63) && fabs(v63 - 0.33) < 1e-9, "slot 63 readback mismatch");

  float ol[128], or_b[128];
  float *op[2] = {ol, or_b};
  clap_audio_buffer_t ob = {op, NULL, 2u, 0u, 0u};
  clap_process_t pr;
  memset(&pr, 0, sizeof(pr));
  pr.frames_count = 128u;
  pr.audio_outputs = &ob;
  pr.audio_outputs_count = 1u;

  /* Turn on voices 0 and 1, then trigger Note Off for voice 0 while ring_push_n fails -> mask MUST be preserved! */
  clap_event_note_t on0 = mk_note(CLAP_EVENT_NOTE_ON, 0u, 1, 0, 60, 0.8);
  clap_event_note_t on1 = mk_note(CLAP_EVENT_NOTE_ON, 0u, 2, 0, 64, 0.8);
  const clap_event_header_t *ona[2] = {&on0.header, &on1.header};
  struct test_ev_list tlon = {ona, 2u};
  clap_input_events_t inon = {&tlon, ev_list_size, ev_list_get};
  pr.in_events = &inon;
  CHECK(p->process(p, &pr) == CLAP_PROCESS_CONTINUE, "slots64 Note On failed");
  CHECK(adsp_clap_get_active_voice_mask(p) == 3ull, "voices 0 and 1 should be active");

  /* Inject `_ring_push_n` error on Note Off -> bit 0 MUST be armed in pending_note_off_mask! */
  atomic_store(&g_fail_ring_push, 1);
  clap_event_note_t off0 = mk_note(CLAP_EVENT_NOTE_OFF, 0u, 1, 0, 60, 0.0);
  const clap_event_header_t *offa[1] = {&off0.header};
  struct test_ev_list tloff = {offa, 1u};
  clap_input_events_t inoff = {&tloff, ev_list_size, ev_list_get};
  pr.in_events = &inoff;
  CHECK(p->process(p, &pr) == CLAP_PROCESS_CONTINUE, "process during ring_push_n error failed");
  CHECK(adsp_clap_get_pending_note_off_mask(p) == 1ull, "failed Note Off enqueue must preserve bit 0 in mask");

  /* Two more chunks with `_ring_push_n` STILL failing -> mask bit 0 MUST remain preserved! */
  pr.in_events = NULL;
  for (int k = 0; k < 2; ++k) {
    CHECK(p->process(p, &pr) == CLAP_PROCESS_CONTINUE, "process during repeated ring_push_n error failed");
    CHECK(adsp_clap_get_pending_note_off_mask(p) == 1ull, "mask bit 0 must stay preserved while ring_push_n fails");
  }

  /* Clear fault injection -> next chunk drains bit 0 cleanly! */
  atomic_store(&g_fail_ring_push, 0);
  CHECK(p->process(p, &pr) == CLAP_PROCESS_CONTINUE, "process after clearing fault failed");
  CHECK(adsp_clap_get_pending_note_off_mask(p) == 0ull, "mask bit 0 must clear on ADSP_OK");
  CHECK(adsp_clap_get_active_voice_mask(p) == 2ull, "only voice 1 should remain active");

  /* Hostile CLAP stream callbacks returning > size or INT64_MAX must fail closed without wrap or uninit load. */
  const clap_plugin_state_t *st_ext = (const clap_plugin_state_t *)p->get_extension(p, CLAP_EXT_STATE);
  CHECK(st_ext != NULL, "CLAP state extension missing");
  for (int mode = 0; mode < 2; ++mode) {
    struct hostile_stream_ctx hctx = {0, mode};
    clap_ostream_t hos = {&hctx, hostile_ostream_write};
    CHECK(!st_ext->save(p, &hos), "hostile ostream overshoot/wrap must fail closed");
    hctx.call = 0;
    clap_istream_t his = {&hctx, hostile_istream_read};
    CHECK(!st_ext->load(p, &his), "hostile istream overshoot/wrap must fail closed");
  }
  double v32_after = 0.0;
  CHECK(pm->get_value(p, 32u, &v32_after) && fabs(v32_after - 0.11) < 1e-9, "failed hostile load must preserve params");

  p->deactivate(p);
  p->destroy(p);
  return 0;
}

/* ---- Test C: AUv3 Pure-C Render Helper (`mData == NULL`, `INT64_MIN`/`INT64_MAX`, `pending_note_off_mask`) ---- */
static int test_auv3_render_c(void) {
  static const struct adsp_param_desc w3_ps[6] = {
      {128u, "svf_g", 0.01, 1.5, 0.25}, {129u, "svf_k", 0.1, 2.0, 0.8},
      {130u, "atk", 0.0001, 1.0, 0.01}, {131u, "dec", 0.0001, 1.0, 0.002},
      {132u, "sus", 0.0, 1.0, 0.7},     {133u, "rel", 0.0001, 1.0, 0.005}
  };
  static const struct adsp_note_map w3_nm = {64u, 0u, 1u, 64u, 0u, ADSP_PARAM_NONE, ADSP_PITCH_DT_NORM};
  static const struct adsp_plugin_desc w3_desc = {
      ADSP_ABI_VERSION_V1, "org.alien.auv3.w3", "W3 AUv3", 6u, w3_ps, &w3_nm, 1u
  };
  struct adsp_kernel_vtable vt = ADSP_KERNEL_VTABLE(adsp_w3_synth64);
  struct adsp_auv3_adapter ad;
  CHECK(adsp_auv3_adapter_init(&ad, &vt, &w3_desc, 500000000ull), "auv3 init failed");
  CHECK(adsp_auv3_adapter_allocate(&ad, 48000u, 512u), "auv3 allocate failed");

  /* Direct unit checks on overflow-free checked timestamp clamping at INT64_MIN / INT64_MAX with off > 0! */
  CHECK(adsp_auv3_clamp_event_time(INT64_MAX, 128u, 128u, INT64_MAX) == 0u, "INT64_MAX saturated clamp");
  CHECK(adsp_auv3_clamp_event_time(INT64_MAX - 10, 128u, 128u, INT64_MAX) == 0u, "INT64_MAX-10 saturated clamp");
  CHECK(adsp_auv3_clamp_event_time(INT64_MIN, 128u, 128u, INT64_MIN) == 0u, "INT64_MIN immediate clamp");
  CHECK(adsp_auv3_clamp_event_time(INT64_MIN, 128u, 128u, INT64_MIN + 135) == 7u, "INT64_MIN + off relative clamp");
  CHECK(adsp_auv3_clamp_event_time(INT64_MIN, 128u, 128u, INT64_MAX) == 127u, "INT64_MIN base + INT64_MAX ev clamp");

  /* Render with `mData == NULL` across 256 frames (`off = 0` and `off = 128`) at `base = INT64_MAX`! */
  struct adsp_au_render_event ev_on;
  memset(&ev_on, 0, sizeof(ev_on));
  ev_on.event_sample_time = INT64_MAX;
  ev_on.event_type = ADSP_AU_EV_MIDI;
  ev_on.length = 3u;
  ev_on.midi_data[0] = 0x90u;
  ev_on.midi_data[1] = 60u;
  ev_on.midi_data[2] = 100u;

  struct adsp_au_buffer obufs[2];
  memset(obufs, 0, sizeof(obufs));
  obufs[0].num_channels = 1u;
  obufs[0].data = NULL; /* mData == NULL! */
  obufs[1].num_channels = 1u;
  obufs[1].data = NULL; /* mData == NULL! */
  struct adsp_au_buffer_list olist = {2u, obufs};

  CHECK(adsp_auv3_render_c(&ad, INT64_MAX, 256u, &ev_on, NULL, &olist) == ADSP_AU_OK,
        "AUv3 render with mData == NULL and INT64_MAX failed");
  CHECK(obufs[0].data != NULL && obufs[1].data != NULL, "AUv3 must assign preallocated scratch when mData == NULL");
  CHECK(obufs[0].data_byte_size == 256u * sizeof(float), "AUv3 mDataByteSize mismatch");
  CHECK(ad.active_ctx->active_voice_mask == 1ull, "AUv3 MIDI Note On must activate voice 0");

  /* Render at `base = INT64_MIN` with 300 param events + Note Off at node 300! */
  struct adsp_au_render_event chain[301];
  memset(chain, 0, sizeof(chain));
  for (uint32_t i = 0u; i < 300u; ++i) {
    chain[i].next = &chain[i + 1u];
    chain[i].event_sample_time = INT64_MIN;
    chain[i].event_type = ADSP_AU_EV_PARAM;
    chain[i].param_address = 128u;
    chain[i].param_value = 0.3f;
  }
  chain[300].next = NULL;
  chain[300].event_sample_time = INT64_MIN;
  chain[300].event_type = ADSP_AU_EV_MIDI;
  chain[300].length = 3u;
  chain[300].midi_data[0] = 0x80u;
  chain[300].midi_data[1] = 60u;
  chain[300].midi_data[2] = 0u;

  CHECK(adsp_auv3_render_c(&ad, INT64_MIN, 256u, &chain[0], NULL, &olist) == ADSP_AU_OK,
        "AUv3 render with INT64_MIN + 301 events failed");
  CHECK(ad.active_ctx->pending_note_off_mask == 1ull, "AUv3 suffix Note Off at node 300 must arm bit 0");
  CHECK(adsp_auv3_render_c(&ad, 0, 128u, NULL, NULL, &olist) == ADSP_AU_OK, "AUv3 priority drain failed");
  CHECK(ad.active_ctx->pending_note_off_mask == 0ull, "AUv3 pending_note_off_mask must drain to 0");
  CHECK(ad.active_ctx->active_voice_mask == 0ull, "AUv3 voice 0 must clear after drain");

  /* Regression: partial validation failure on channel 1 must NOT mutate channel 0's NULL output buffer! */
  float small_buf[4] = {0.0f};
  struct adsp_au_buffer bad_obufs[2];
  memset(bad_obufs, 0, sizeof(bad_obufs));
  bad_obufs[0].num_channels = 1u;
  bad_obufs[0].data = NULL;
  bad_obufs[0].data_byte_size = 0u;
  bad_obufs[1].num_channels = 1u;
  bad_obufs[1].data = small_buf;
  bad_obufs[1].data_byte_size = sizeof(small_buf); /* < 128 * sizeof(float) */
  struct adsp_au_buffer_list bad_olist = {2u, bad_obufs};
  CHECK(adsp_auv3_render_c(&ad, 0, 128u, NULL, NULL, &bad_olist) == ADSP_AU_ERR_PARAM,
        "AUv3 short channel 1 must fail with PARAM");
  CHECK(bad_obufs[0].data == NULL && bad_obufs[0].data_byte_size == 0u,
        "AUv3 param_err must not leave channel 0 mutated with internal scratch pointer");

  /* Regression: single held gate span via adsp_auv3_render_c_locked succeeds cleanly. */
  {
    struct adsp_auv3_active_ctx *lctx = ad.active_ctx;
    int lgap = 0;
    CHECK(adsp_gate_try_enter(&lctx->gate, &lgap) == ADSP_GATE_ADMITTED, "AUv3 gate enter failed");
    CHECK(adsp_auv3_render_c_locked(&ad, lctx, 0, 128u, NULL, NULL, &olist) == ADSP_AU_OK,
          "AUv3 render_c_locked failed under held gate");
    adsp_gate_exit(&lctx->gate);
  }

  /* Direct held-gate helper `adsp_auv3_render_ctx_c` with `suffix_overflow=1` arms active voices cleanly. */
  CHECK(adsp_auv3_render_c(&ad, 0, 128u, &ev_on, NULL, &olist) == ADSP_AU_OK, "AUv3 re-trigger voice 0 failed");
  CHECK(ad.active_ctx->active_voice_mask == 1ull, "AUv3 voice 0 active before ctx render");
  {
    int ggap = 0;
    CHECK(adsp_gate_try_enter(&ad.active_ctx->gate, &ggap) == ADSP_GATE_ADMITTED, "AUv3 gate enter failed");
    CHECK(adsp_auv3_render_ctx_c(&ad, ad.active_ctx, 0, 128u, NULL, 1, NULL, &olist) == ADSP_AU_OK,
          "AUv3 render_ctx_c with suffix_overflow failed");
    adsp_gate_exit(&ad.active_ctx->gate);
    CHECK(ad.active_ctx->pending_note_off_mask == 1ull, "AUv3 suffix_overflow must arm active voice 0");
  }

  /* Repeated allocate/deallocate cycles + retired-list cleanup. */
  for (int i = 0; i < 4; ++i) {
    adsp_auv3_adapter_deallocate(&ad);
    CHECK(adsp_auv3_adapter_allocate(&ad, 48000u, 512u), "AUv3 re-allocate failed");
  }
  adsp_auv3_adapter_destroy(&ad);
  return 0;
}

/* ---- Test D: WASAPI Mock COM Vtable Harness (Shared/Exclusive, Multi-Chunk, §8.5 Discontinuity Flags) ---- */
struct mock_wasapi_client {
  struct adsp_wasapi_audio_client base;
  uint32_t buf_frames;
  uint32_t padding;
  int started;
  int fail_start;
};

struct mock_wasapi_render {
  struct adsp_wasapi_render_client base;
  float buf[1024 * 2];
  uint32_t last_written;
  int fail_release;
};

struct mock_wasapi_capture {
  struct adsp_wasapi_capture_client base;
  float pkt_buf[512 * 2];
  uint32_t pkt_frames;
  uint32_t pkt_flags;
  int has_pkt;
  int null_raw;
};

static int32_t m_get_buf_sz(struct adsp_wasapi_audio_client *s, uint32_t *out) {
  *out = ((struct mock_wasapi_client *)s)->buf_frames;
  return ADSP_WASAPI_S_OK;
}
static int32_t m_get_pad(struct adsp_wasapi_audio_client *s, uint32_t *out) {
  *out = ((struct mock_wasapi_client *)s)->padding;
  return ADSP_WASAPI_S_OK;
}
static int32_t m_start(struct adsp_wasapi_audio_client *s) {
  struct mock_wasapi_client *c = (struct mock_wasapi_client *)s;
  if (c->fail_start) return ADSP_WASAPI_E_FAIL;
  c->started = 1;
  return ADSP_WASAPI_S_OK;
}
static int32_t m_stop(struct adsp_wasapi_audio_client *s) {
  ((struct mock_wasapi_client *)s)->started = 0;
  return ADSP_WASAPI_S_OK;
}
static int32_t m_reset(struct adsp_wasapi_audio_client *s) {
  (void)s;
  return ADSP_WASAPI_S_OK;
}
static int32_t m_ren_get(struct adsp_wasapi_render_client *s, uint32_t n, uint8_t **out) {
  if (n > 1024u) return ADSP_WASAPI_E_FAIL;
  *out = (uint8_t *)((struct mock_wasapi_render *)s)->buf;
  return ADSP_WASAPI_S_OK;
}
static int32_t m_ren_rel(struct adsp_wasapi_render_client *s, uint32_t n, uint32_t fl) {
  (void)fl;
  struct mock_wasapi_render *r = (struct mock_wasapi_render *)s;
  if (r->fail_release) return ADSP_WASAPI_E_FAIL;
  r->last_written = n;
  return ADSP_WASAPI_S_OK;
}
static int32_t m_cap_next(struct adsp_wasapi_capture_client *s, uint32_t *out) {
  struct mock_wasapi_capture *c = (struct mock_wasapi_capture *)s;
  *out = c->has_pkt ? c->pkt_frames : 0u;
  return ADSP_WASAPI_S_OK;
}
static int32_t m_cap_get(struct adsp_wasapi_capture_client *s, uint8_t **out, uint32_t *nf,
                         uint32_t *fl, uint64_t *dp, uint64_t *qp) {
  struct mock_wasapi_capture *c = (struct mock_wasapi_capture *)s;
  if (!c->has_pkt) return ADSP_WASAPI_E_FAIL;
  *out = c->null_raw ? NULL : (uint8_t *)c->pkt_buf;
  *nf = c->pkt_frames;
  *fl = c->pkt_flags;
  if (dp) *dp = 0u;
  if (qp) *qp = 0u;
  return ADSP_WASAPI_S_OK;
}
static int32_t m_cap_rel(struct adsp_wasapi_capture_client *s, uint32_t nf) {
  (void)nf;
  struct mock_wasapi_capture *c = (struct mock_wasapi_capture *)s;
  if (c->has_pkt > 0) c->has_pkt--;
  return ADSP_WASAPI_S_OK;
}

static int test_wasapi_mock_com(void) {
  static const struct adsp_wasapi_audio_client_vtbl ctl_v = {m_get_buf_sz, m_get_pad, m_start, m_stop, m_reset};
  static const struct adsp_wasapi_audio_client_vtbl bad_ctl_v = {m_get_buf_sz, NULL, m_start, m_stop, m_reset};
  static const struct adsp_wasapi_render_client_vtbl ren_v = {m_ren_get, m_ren_rel};
  static const struct adsp_wasapi_capture_client_vtbl cap_v = {m_cap_next, m_cap_get, m_cap_rel};

  struct mock_wasapi_client rctl = {{&ctl_v}, 300u, 44u, 0, 0}; /* shared avail = 300 - 44 = 256 (> max_frames=128) */
  struct mock_wasapi_client cctl = {{&ctl_v}, 300u, 0u, 0, 0};
  struct mock_wasapi_render ren;
  memset(&ren, 0, sizeof(ren));
  ren.base.lpVtbl = &ren_v;
  struct mock_wasapi_capture cap;
  memset(&cap, 0, sizeof(cap));
  cap.base.lpVtbl = &cap_v;

  struct adsp_kernel_vtable vt = ADSP_KERNEL_VTABLE(adsp_w1_biquad8);
  struct adsp_wasapi_shim sh;

  /* Reject incomplete COM vtable (missing get_current_padding in SHARED mode). */
  struct mock_wasapi_client bad_rctl = {{&bad_ctl_v}, 300u, 0u, 0, 0};
  CHECK(!adsp_wasapi_init(&sh, &vt, &bad_rctl.base, &ren.base, NULL, NULL,
                          ADSP_WASAPI_SHARE_SHARED, 0u, 500000000ull),
        "WASAPI shared init must reject NULL get_current_padding");

  /* Roll back capture_client_ctl & free context cleanly when render_client_ctl->start() fails! */
  rctl.fail_start = 1;
  CHECK(adsp_wasapi_init(&sh, &vt, &rctl.base, &ren.base, &cctl.base, &cap.base,
                         ADSP_WASAPI_SHARE_SHARED, 0u, 500000000ull), "WASAPI rollback init failed");
  CHECK(!adsp_wasapi_start(&sh, 48000u), "WASAPI start must fail when render start fails");
  CHECK(cctl.started == 0 && sh.active_ctx == NULL, "WASAPI failed start must stop capture & clear active_ctx");
  adsp_wasapi_destroy(&sh);
  rctl.fail_start = 0;

  CHECK(adsp_wasapi_init(&sh, &vt, &rctl.base, &ren.base, &cctl.base, &cap.base,
                         ADSP_WASAPI_SHARE_SHARED, 0u, 500000000ull), "WASAPI shared init failed");
  CHECK(adsp_wasapi_start(&sh, 48000u), "WASAPI shared start failed");

  /* 1. Clean capture packet (256 stereo frames). */
  for (int i = 0; i < 256 * 2; ++i) cap.pkt_buf[i] = (i < 2) ? 1.0f : 0.0f;
  cap.pkt_frames = 256u;
  cap.pkt_flags = 0u;
  cap.has_pkt = 1;
  CHECK(adsp_wasapi_pump_once(&sh) == ADSP_WASAPI_S_OK, "WASAPI clean pump failed");
  CHECK(ren.last_written == 256u, "WASAPI shared multi-chunk frames mismatch");
  CHECK(sh.active_ctx->last_clean_frames == 256u && sh.active_ctx->last_discontinuity_frames == 0u,
        "WASAPI clean frame accounting mismatch");
  CHECK(fabsf(ren.buf[0]) > 0.0f, "WASAPI render output silent on clean impulse");

  /* 2. Discontinuity capture packet (`AUDCLNT_BUFFERFLAGS_DATA_DISCONTINUITY`)! */
  cap.pkt_frames = 128u;
  cap.pkt_flags = ADSP_WASAPI_FLAG_DATA_DISCONTINUITY;
  cap.has_pkt = 1;
  CHECK(adsp_wasapi_pump_once(&sh) == ADSP_WASAPI_S_OK, "WASAPI discontinuity pump failed");
  CHECK(sh.stats.ts_discontinuities == 1u && sh.stats.gap_frames_marked >= 128u,
        "WASAPI discontinuity telemetry missing");
  CHECK(sh.active_ctx->last_discontinuity_frames == 128u, "WASAPI discontinuity frame count mismatch");

  /* 3. Silent capture packet (`AUDCLNT_BUFFERFLAGS_SILENT`)! */
  cap.pkt_frames = 256u;
  cap.pkt_flags = ADSP_WASAPI_FLAG_SILENT;
  cap.has_pkt = 1;
  CHECK(adsp_wasapi_pump_once(&sh) == ADSP_WASAPI_S_OK, "WASAPI silent pump failed");
  CHECK(sh.stats.ts_discontinuities == 2u, "WASAPI SILENT must also flag discontinuity");

  /* 4. NULL raw buffer with flags==0 must STILL flag discontinuity (never valid=1.0f)! */
  cap.pkt_frames = 64u;
  cap.pkt_flags = 0u;
  cap.null_raw = 1;
  cap.has_pkt = 1;
  CHECK(adsp_wasapi_pump_once(&sh) == ADSP_WASAPI_S_OK, "WASAPI NULL-raw pump failed");
  CHECK(sh.active_ctx->last_discontinuity_frames == 64u && sh.active_ctx->last_clean_frames == 0u,
        "WASAPI NULL raw buffer must mark discontinuity");
  cap.null_raw = 0;

  /* 5. Capture FIFO overrun (10 packets * 512 = 5120 > fifo_cap=2048) must record discontinuity & gap! */
  uint64_t disc_before = sh.stats.ts_discontinuities;
  uint64_t gap_before = sh.stats.gap_frames_marked;
  cap.pkt_frames = 512u;
  cap.pkt_flags = 0u;
  cap.has_pkt = 10;
  CHECK(adsp_wasapi_pump_once(&sh) == ADSP_WASAPI_S_OK, "WASAPI FIFO overrun pump failed");
  CHECK(sh.stats.ts_discontinuities > disc_before && sh.stats.gap_frames_marked > gap_before,
        "WASAPI FIFO overrun must record discontinuity and dropped gap frames");

  /* 6. Render release_buffer COM error must fail pump without inflating frames_rendered! */
  uint64_t rendered_before = sh.stats.frames_rendered;
  ren.fail_release = 1;
  CHECK(adsp_wasapi_pump_once(&sh) == ADSP_WASAPI_E_FAIL, "WASAPI release_buffer error must fail pump");
  CHECK(sh.stats.frames_rendered == rendered_before, "WASAPI failed release_buffer must not inflate frames_rendered");
  ren.fail_release = 0;

  CHECK(adsp_wasapi_stop(&sh) == 1, "WASAPI stop failed");
  adsp_wasapi_destroy(&sh);

  /* 6b. With has_validity_ch=1, a gate gap must survive avail==0 (S_EMPTY) and clear frame 0 validity on next pump! */
  rctl.padding = 172u; /* avail = 300 - 172 = 128 (one chunk so in_chunk_buf retains frame 0 & frame 1) */
  CHECK(adsp_wasapi_init(&sh, &vt, &rctl.base, &ren.base, &cctl.base, &cap.base,
                         ADSP_WASAPI_SHARE_SHARED, 1u, 500000000ull), "WASAPI validity init failed");
  CHECK(adsp_wasapi_start(&sh, 48000u), "WASAPI validity start failed");
  cap.pkt_frames = 128u;
  cap.pkt_flags = 0u;
  cap.has_pkt = 1;
  ren.fail_release = 1;
  CHECK(adsp_wasapi_pump_once(&sh) == ADSP_WASAPI_E_FAIL, "WASAPI validity release error must arm gate gap");
  ren.fail_release = 0;
  rctl.padding = rctl.buf_frames; /* avail = 0 -> S_EMPTY must preserve gate gap */
  CHECK(adsp_wasapi_pump_once(&sh) == ADSP_WASAPI_S_EMPTY, "WASAPI full render buffer must return S_EMPTY");
  rctl.padding = 172u;
  cap.pkt_frames = 128u;
  cap.pkt_flags = 0u;
  cap.has_pkt = 1;
  uint64_t gap_before_v = sh.stats.gap_frames_marked;
  CHECK(adsp_wasapi_pump_once(&sh) == ADSP_WASAPI_S_OK, "WASAPI validity post-empty pump failed");
  CHECK(sh.stats.gap_frames_marked == gap_before_v + 1u,
        "WASAPI gate gap must survive S_EMPTY and increment gap_frames_marked by 1");
  uint32_t vci = sh.active_ctx->channels_in;
  CHECK(sh.active_ctx->in_chunk_buf[vci - 1u] == 0.0f &&
        sh.active_ctx->in_chunk_buf[vci + (vci - 1u)] == 1.0f,
        "WASAPI gate gap must zero frame 0 validity while preserving frame 1 validity");
  CHECK(adsp_wasapi_stop(&sh) == 1, "WASAPI validity stop failed");
  adsp_wasapi_destroy(&sh);
  rctl.padding = 44u;

  /* Exclusive mode test (300 frames full buffer, zero padding query). */
  CHECK(adsp_wasapi_init(&sh, &vt, &rctl.base, &ren.base, NULL, NULL,
                         ADSP_WASAPI_SHARE_EXCLUSIVE, 0u, 500000000ull), "WASAPI exclusive init failed");
  CHECK(adsp_wasapi_start(&sh, 48000u), "WASAPI exclusive start failed");
  CHECK(adsp_wasapi_pump_once(&sh) == ADSP_WASAPI_S_OK, "WASAPI exclusive pump failed");
  CHECK(ren.last_written == 300u, "WASAPI exclusive full buffer count mismatch");
  adsp_wasapi_destroy(&sh);
  return 0;
}

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "usage: %s <clap_plugin.so>\n", argv[0]);
    return 2;
  }
  if (test_clap_so_plugins(argv[1]) != 0) return 1;
  if (test_clap_slots64_and_ring_err() != 0) return 1;
  if (test_auv3_render_c() != 0) return 1;
  if (test_wasapi_mock_com() != 0) return 1;
  printf("plugin_shim_test: ALL CHECKS PASSED\n");
  return 0;
}
