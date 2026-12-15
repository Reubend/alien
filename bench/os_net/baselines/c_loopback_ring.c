/*
 * bench/os_net/baselines/c_loopback_ring.c -- Matched C11 (-O3 -march=native) in-broker
 * provenance loopback ring baseline (Suite 1b: SINK_NET_LOOPBACK=8 + 8-scalar os_acc_hwm_recv
 * + NS7/NS8 checks + 64 B / 1,220 B payload delivery copy).
 */
#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static uint64_t now_ns(void) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}
static inline void bb_ptr(const void *p) { __asm__ volatile("" : : "r"(p) : "memory"); }
static int cmp_u64(const void *a, const void *b) {
  uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
  return (x > y) - (x < y);
}

static inline int valid_ts(int64_t x) { return x >= 0 && x <= 4503599627370495LL; }
static inline int lease_ok(int64_t now_ms, int64_t le) {
  return valid_ts(now_ms) && valid_ts(le) && (le == 0 || (now_ms >= 1 && now_ms <= le));
}
static inline int prov_ok(int64_t h, int64_t f, int64_t s, int64_t rs) {
  return h >= 0 && h <= 4 && f >= 0 && f <= 4 && s >= 0 && s <= 63 &&
         (rs == 8 || rs == 16) && h < 3 && f < 2 && !(h == 2 && rs == 16) && ((s & rs) == rs);
}
static inline int64_t os_acc_hwm_recv(int64_t dh, int64_t df, int64_t ds,
                                      int64_t sh, int64_t sf, int64_t ss,
                                      int64_t sdom, int64_t ddom) {
  if (dh < 0 || dh > 4 || df < 0 || df > 4 || ds < 0 || ds > 63) return -1;
  if (sh < 0 || sh > 4 || sf < 0 || sf > 4 || ss < 0 || ss > 63) return -1;
  if (sdom < 1 || ddom < 1) return -1;
  int64_t nh = dh >= sh ? dh : sh;
  int64_t nf = df >= sf ? df : sf;
  /* Exact Lean-proven os-acc-hwm-recv: cross-domain foreign HWM applies only at sh >= 2. */
  if (sdom != ddom && sh >= 2 && sh > nf) nf = sh;
  int64_t ns = ds & ss;
  return nh | (nf << 4) | (ns << 8);
}

typedef struct {
  int64_t quar, aborted, queued_bytes;
  int64_t sdom, ddom, srid, drid, sgen, dgen;
  int64_t sp_live, dp_live, sh, sf, ss, dh, df, ds;
  int64_t slease, dlease, delivered_bytes;
  int64_t p0, key56; /* Exact packed steady-state & 56-bit key matching Alien loopback-ring-step-fast! */
} LbRingSlot;

static inline int lb_event_class_ok(int64_t cls, size_t dlen, int has_fin, int dok, int tok) {
  if ((has_fin != 0 && has_fin != 1) || (dok != 0 && dok != 1) || (tok != 0 && tok != 1)) return 0;
  if (cls == 1 || cls == 2) return dlen == 0 && has_fin == 0;
  if (cls == 3) return dlen >= 1 && dlen <= 65536 && dok == 1 && (has_fin == 0 || tok == 1);
  if (cls == 4) return dlen == 0 && has_fin == 1 && tok == 1;
  return 0;
}
static inline int lb_join_ok(int64_t packed, int64_t sh, int64_t sf, int64_t ss,
                             int64_t sdom, int64_t ddom, int64_t anc, int64_t lok) {
  if (packed < 0 || packed > 16383) return 0;
  int64_t dh = packed & 15, df = (packed >> 4) & 15, ds = packed >> 8;
  int64_t cap = (sdom == ddom) ? 2 : 1;
  return sdom >= 1 && sdom <= 4503599627370495LL && ddom >= 1 && ddom <= 4503599627370495LL &&
         anc == 1 && lok == 1 && sh >= 0 && sh <= cap && sf >= 0 && sf <= 1 &&
         ss >= 0 && ss <= 63 && (ss & 8) == 8 && dh >= 0 && dh <= cap &&
         df >= 0 && df < 2 && ds >= 0 && ds <= 63 && (ds & 8) == 8;
}

__attribute__((noinline))
int64_t lb_ring_admit(const LbRingSlot *v, int64_t ev_cls, int64_t sdom, int64_t ddom,
                      int64_t srid, int64_t drid, int64_t sgen, int64_t dgen,
                      size_t plen, int64_t sample_ms) {
  if (v->quar != 0 || v->aborted != 0) return -1;
  if (ev_cls < 1 || ev_cls > 5 || v->queued_bytes + (int64_t)plen > 65536) return -2;
  if (sdom != v->sdom || ddom != v->ddom || srid != v->srid || drid != v->drid ||
      sgen != v->sgen || dgen != v->dgen) return -3;
  if (v->sp_live != 1 || v->dp_live != 1) return -4;
  if (!lease_ok(sample_ms, v->slease) || !lease_ok(sample_ms, v->dlease)) return -5;
  int64_t norm_cls = (ev_cls == 5) ? 3 : ev_cls;
  int has_fin = (ev_cls == 4 || ev_cls == 5) ? 1 : 0;
  if (!lb_event_class_ok(norm_cls, plen, has_fin, 1, 1)) return -6;
  int64_t packed = os_acc_hwm_recv(v->dh, v->df, v->ds, v->sh, v->sf, v->ss, sdom, ddom);
  if (packed < 0 || !prov_ok(v->sh, v->sf, v->ss, 8) || !prov_ok(v->dh, v->df, v->ds, 8) ||
      (sdom != ddom && (v->sh > 1 || v->dh > 1)) ||
      !lb_join_ok(packed, v->sh, v->sf, v->ss, sdom, ddom, 1, 1)) return -7;
  return packed;
}

/* Exact algorithmic equivalent of Alien's loopback-ring-step-fast! (packed steady-state + cold fallback). */
__attribute__((noinline))
int lb_ring_step_fast(LbRingSlot *v, int64_t key56, size_t plen, int64_t sample_ms) {
  int64_t p0 = v->p0;
  if ((p0 & 38353301247LL) != 34360262704LL ||
      (((p0 >> 8) ^ (p0 >> 24)) & 16131LL) != 0 ||
      ((p0 & 268435456LL) == 0 && (p0 & 4096LL) != 0)) {
    if ((p0 & 128LL) != 0 || ((uint64_t)key56 >> 56) != 0) return 0;
    int64_t sdom = key56 & 4095LL, ddom = (key56 >> 12) & 4095LL;
    int64_t srid = (key56 >> 24) & 255LL, drid = (key56 >> 32) & 255LL;
    int64_t sgen = (key56 >> 40) & 255LL, dgen = (key56 >> 48) & 255LL;
    int64_t pr = lb_ring_admit(v, 3, sdom, ddom, srid, drid, sgen, dgen, plen, sample_ms);
    if (pr < 0) return 0;
    v->dh = pr & 15; v->df = (pr >> 4) & 15; v->ds = pr >> 8;
    v->p0 = (v->p0 & 16777215LL) | (v->dh << 24) | (v->df << 28) | (v->ds << 32);
    v->delivered_bytes += (int64_t)plen;
    return 1;
  }
  if (plen < 1 || plen > 65536 || v->queued_bytes + (int64_t)plen > 65536 ||
      key56 != v->key56 || ((uint64_t)sample_ms >> 52) != 0) return 0;
  v->delivered_bytes += (int64_t)plen;
  return 1;
}

static void mk_payload(uint8_t *b, size_t n) {
  for (size_t i = 0; i < n; i++) b[i] = (uint8_t)((i * 31 + 7) & 0xff);
}

static void run_size(size_t plen, uint64_t *samples, uint64_t *tot_ns) {
  uint8_t src[1600], dst[1600];
  mk_payload(src, plen);
  int64_t key56 = 10LL | (9LL << 12) | (10LL << 24) | (11LL << 32) | (1LL << 40) | (1LL << 48);
  int64_t p0 = 48LL | (63LL << 16) | (63LL << 32);
  LbRingSlot v = {0, 0, 0, 10, 9, 10, 11, 1, 1, 1, 1, 0, 0, 63, 0, 0, 63, 0, 0, 0, p0, key56};
  int64_t req[2] = {key56, 10000};
  bb_ptr(&v); bb_ptr(src); bb_ptr(req);
  for (int i = 0; i < 1000; i++) {
    if (!lb_ring_step_fast(&v, req[0], plen, req[1])) abort();
    memcpy(dst, src, plen);
    bb_ptr(dst);
  }
  memset(dst, 0, sizeof(dst));
  enum { ITERS = 2000 };
  uint64_t t0 = now_ns();
  for (int i = 0; i < ITERS; i++) {
    bb_ptr(req);
    dst[0] = (uint8_t)(src[0] ^ 0xff);
    uint64_t a = now_ns();
    if (!lb_ring_step_fast(&v, req[0], plen, req[1])) abort();
    memcpy(dst, src, plen);
    bb_ptr(dst);
    samples[i] = now_ns() - a;
    if (dst[0] != src[0] || dst[plen - 1] != src[plen - 1]) abort();
    if (i == ITERS - 1 && memcmp(dst, src, plen) != 0) abort();
  }
  if (v.delivered_bytes != (int64_t)(3000 * plen)) abort();
  *tot_ns = now_ns() - t0;
}

static void print_stats(const char *key, uint64_t *samples, uint64_t tot_ns, int iters, size_t bpo, int comma) {
  qsort(samples, (size_t)iters, sizeof(uint64_t), cmp_u64);
  double p50 = (double)samples[(iters * 50) / 100] / 1000.0;
  double p95 = (double)samples[(iters * 95) / 100] / 1000.0;
  double p99 = (double)samples[(iters * 99) / 100] / 1000.0;
  double ts = (double)tot_ns / 1e9;
  if (ts < 1e-7) ts = 1e-7;
  double ops = (double)iters / ts;
  double mib = ((double)iters * (double)bpo) / (1048576.0 * ts);
  printf("\"%s\":{\"iters\":%d,\"ok_iters\":%d,\"p50_us\":%.3f,\"p95_us\":%.3f,\"p99_us\":%.3f,"
         "\"ops_per_sec\":%.3f,\"mib_per_sec\":%.3f}%s",
         key, iters, iters, p50, p95, p99, ops, mib, comma ? "," : "");
}

int main(void) {
  uint64_t we = now_ns() + 30000000ULL;
  volatile uint64_t wa = 0;
  while (now_ns() < we) wa++;
  (void)wa;
  enum { ITERS = 2000 };
  uint64_t s64[ITERS], s1220[ITERS], t64 = 0, t1220 = 0;
  size_t sizes[2] = {64, 1220};
  bb_ptr(sizes);
  run_size(sizes[0], s64, &t64);
  run_size(sizes[1], s1220, &t1220);
  printf("{\"suite1b_loopback\":{");
  print_stats("seg64", s64, t64, ITERS, 64, 1);
  print_stats("seg1220", s1220, t1220, ITERS, 1220, 0);
  printf("}}\n");
  return 0;
}
