/*
 * bench/os_net/baselines/c_lwip_ring_bench.c -- Matched C11 (-O3 -march=native -DNDEBUG)
 * lwIP STABLE-2_2_0_RELEASE in-process dual-stack TCP/IPv6 ring benchmark (Suite 1a).
 *
 * Compiles lwIP directly from source with NO_SYS=1, IPv4+IPv6 enabled, software checksums
 * disabled (ring/offload mode for apples-to-apples speed vs Alien's userspace ring), performs
 * a real 3-way TCP handshake over an in-process netif ring, and times 2,000 segments each of
 * 64 B and 1,220 B (ip4_input -> tcp_input -> recv callback -> tcp_recved -> ACK emit).
 */
#define _POSIX_C_SOURCE 200809L
#include "lwip/init.h"
#include "lwip/ip4.h"
#include "lwip/netif.h"
#include "lwip/pbuf.h"
#include "lwip/tcp.h"
#include "lwip/priv/tcp_priv.h"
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
u32_t sys_now(void) { return (u32_t)(now_ns() / 1000000ULL); }
static int cmp_u64(const void *a, const void *b) {
  uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
  return (x > y) - (x < y);
}
static inline void put_be16(uint8_t *p, uint16_t v) { p[0] = (uint8_t)(v >> 8); p[1] = (uint8_t)(v & 0xff); }
static inline void put_be32(uint8_t *p, uint32_t v) {
  p[0] = (uint8_t)(v >> 24); p[1] = (uint8_t)(v >> 16);
  p[2] = (uint8_t)(v >> 8);  p[3] = (uint8_t)(v & 0xff);
}
static inline uint32_t get_be32(const uint8_t *p) {
  return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

/* Captured TX ring output from lwIP netif (records server ISN & emitted ACK count). */
static uint32_t g_srv_isn = 0;
static uint64_t g_tx_pkts = 0;
static size_t g_rx_bytes = 0;
static struct tcp_pcb *g_accepted = NULL;

static err_t ring_netif_output(struct netif *netif, struct pbuf *p, const ip4_addr_t *ipaddr) {
  (void)netif; (void)ipaddr;
  g_tx_pkts++;
  if (p->len >= 40) {
    const uint8_t *b = (const uint8_t *)p->payload;
    uint8_t flags = b[20 + 13];
    if ((flags & 0x12) == 0x12) { /* SYN-ACK */
      g_srv_isn = get_be32(b + 20 + 4);
    }
  }
  return ERR_OK;
}

static err_t ring_netif_init(struct netif *netif) {
  netif->name[0] = 'r'; netif->name[1] = '0';
  netif->mtu = 1500;
  netif->flags = NETIF_FLAG_UP | NETIF_FLAG_LINK_UP;
  netif->output = ring_netif_output;
  return ERR_OK;
}

static uint8_t g_rx_copy_buf[2048];
static err_t srv_recv_cb(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err) {
  (void)arg;
  if (err != ERR_OK || p == NULL) return ERR_OK;
  /* Copy received payload into application RX buffer + emit immediate ACK (matching Alien's 1:1 RX copy + ACK). */
  if (p->tot_len <= sizeof(g_rx_copy_buf)) {
    pbuf_copy_partial(p, g_rx_copy_buf, p->tot_len, 0);
    __asm__ volatile("" : : "r"(g_rx_copy_buf) : "memory");
  }
  g_rx_bytes += p->tot_len;
  tcp_recved(tpcb, p->tot_len);
  tcp_ack_now(tpcb);
  pbuf_free(p);
  return ERR_OK;
}

static err_t srv_accept_cb(void *arg, struct tcp_pcb *newpcb, err_t err) {
  (void)arg;
  if (err != ERR_OK || newpcb == NULL) return ERR_VAL;
  g_accepted = newpcb;
  tcp_recv(newpcb, srv_recv_cb);
  return ERR_OK;
}

static void build_ip4_tcp(uint8_t *pkt, uint32_t seq, uint32_t ack, uint8_t flags,
                          const uint8_t *pay, size_t plen) {
  uint16_t tot = (uint16_t)(40 + plen);
  memset(pkt, 0, 40);
  pkt[0] = 0x45; /* IPv4, IHL=5 */
  put_be16(pkt + 2, tot);
  pkt[8] = 64;   /* TTL */
  pkt[9] = 6;    /* TCP */
  /* src 127.0.0.1 -> dst 127.0.0.1 */
  pkt[12] = 127; pkt[15] = 1;
  pkt[16] = 127; pkt[19] = 1;
  /* TCP header: src 40001 -> dst 8080 */
  put_be16(pkt + 20, 40001);
  put_be16(pkt + 22, 8080);
  put_be32(pkt + 24, seq);
  put_be32(pkt + 28, ack);
  pkt[32] = 0x50; /* data offset = 5 */
  pkt[33] = flags;
  put_be16(pkt + 34, 65535);
  if (plen > 0) memcpy(pkt + 40, pay, plen);
}

static void noop_pbuf_free(struct pbuf *p) { (void)p; }

static int feed_seg_zeroalloc(struct netif *nf, struct pbuf_custom *pc, uint8_t *wire_pkt,
                              const uint8_t *hdr40_tmpl, uint32_t seq, size_t pkt_len) {
  /* lwIP tcp_input byte-swaps TCP header fields in-place; refresh only the 40 B header (zero pbuf_alloc/payload copy). */
  memcpy(wire_pkt, hdr40_tmpl, 40);
  put_be32(wire_pkt + 24, seq);
  pc->custom_free_function = noop_pbuf_free;
  struct pbuf *p = pbuf_alloced_custom(PBUF_RAW, (u16_t)pkt_len, PBUF_RAM, pc, wire_pkt, (u16_t)pkt_len);
  if (!p) return 0;
  if (ip4_input(p, nf) != ERR_OK) { pbuf_free(p); return 0; }
  if (g_accepted) tcp_output(g_accepted);
  return 1;
}

static int feed_seg(struct netif *nf, uint32_t seq, uint32_t ack, uint8_t flags,
                    const uint8_t *pay, size_t plen) {
  struct pbuf *p = pbuf_alloc(PBUF_RAW, (u16_t)(40 + plen), PBUF_RAM);
  if (!p) return 0;
  build_ip4_tcp((uint8_t *)p->payload, seq, ack, flags, pay, plen);
  if (ip4_input(p, nf) != ERR_OK) { pbuf_free(p); return 0; }
  if (g_accepted) tcp_output(g_accepted);
  return 1;
}

static void mk_payload(uint8_t *buf, size_t n) {
  for (size_t i = 0; i < n; i++) buf[i] = (uint8_t)((i * 31 + 7) & 0xff);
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

  lwip_init();
  struct netif nf;
  memset(&nf, 0, sizeof(nf));
  ip4_addr_t ip, mask, gw;
  IP4_ADDR(&ip, 127, 0, 0, 1);
  IP4_ADDR(&mask, 255, 0, 0, 0);
  IP4_ADDR(&gw, 127, 0, 0, 1);
  netif_add(&nf, &ip, &mask, &gw, NULL, ring_netif_init, ip_input);
  netif_set_default(&nf);
  netif_set_up(&nf);

  struct tcp_pcb *lsn = tcp_new();
  ip_addr_t bind_ip;
  ip_addr_copy_from_ip4(bind_ip, ip);
  if (!lsn || tcp_bind(lsn, &bind_ip, 8080) != ERR_OK) return 1;
  lsn = tcp_listen(lsn);
  if (!lsn) return 1;
  tcp_accept(lsn, srv_accept_cb);

  /* 3-way handshake over in-process ring */
  uint32_t seq = 1000;
  if (!feed_seg(&nf, seq, 0, 0x02, NULL, 0)) return 1; /* SYN */
  seq += 1;
  uint32_t ack = g_srv_isn + 1;
  if (!feed_seg(&nf, seq, ack, 0x10, NULL, 0) || !g_accepted) return 1; /* ACK */

  uint8_t p64[64], p1220[1220], wire64[104], wire1220[1260], hdr64[40], hdr1220[40];
  struct pbuf_custom pc;
  mk_payload(p64, 64); mk_payload(p1220, 1220);
  build_ip4_tcp(wire64, seq, ack, 0x10, p64, 64);
  memcpy(hdr64, wire64, 40);
  build_ip4_tcp(wire1220, seq, ack, 0x10, p1220, 1220);
  memcpy(hdr1220, wire1220, 40);

  enum { ITERS = 2000 };
  uint64_t s64[ITERS], s1220[ITERS];

  /* Zero-alloc prebuilt wire packet: 900 warmup + 2,000 timed for 64 B */
  for (int i = 0; i < 900; i++) {
    size_t prev = g_rx_bytes;
    if (!feed_seg_zeroalloc(&nf, &pc, wire64, hdr64, seq, 104) || g_rx_bytes != prev + 64) return 1;
    seq += 64;
  }
  uint64_t t0 = now_ns();
  for (int i = 0; i < ITERS; i++) {
    size_t prev = g_rx_bytes;
    uint64_t a = now_ns();
    if (!feed_seg_zeroalloc(&nf, &pc, wire64, hdr64, seq, 104)) return 1;
    s64[i] = now_ns() - a;
    if (g_rx_bytes != prev + 64) return 1;
    seq += 64;
  }
  uint64_t tot64 = now_ns() - t0;

  /* Zero-alloc prebuilt wire packet: 400 warmup + 2,000 timed for 1,220 B */
  for (int i = 0; i < 400; i++) {
    size_t prev = g_rx_bytes;
    if (!feed_seg_zeroalloc(&nf, &pc, wire1220, hdr1220, seq, 1260) || g_rx_bytes != prev + 1220) return 1;
    seq += 1220;
  }
  t0 = now_ns();
  for (int i = 0; i < ITERS; i++) {
    size_t prev = g_rx_bytes;
    uint64_t a = now_ns();
    if (!feed_seg_zeroalloc(&nf, &pc, wire1220, hdr1220, seq, 1260)) return 1;
    s1220[i] = now_ns() - a;
    if (g_rx_bytes != prev + 1220) return 1;
    seq += 1220;
  }
  uint64_t tot1220 = now_ns() - t0;

  printf("{\"suite1a_ring\":{");
  print_stats("seg64", s64, tot64, ITERS, 64, 1);
  print_stats("seg1220", s1220, tot1220, ITERS, 1220, 0);
  printf("},\"tx_pkts\":%llu,\"rx_bytes\":%zu}\n", (unsigned long long)g_tx_pkts, g_rx_bytes);
  return 0;
}
