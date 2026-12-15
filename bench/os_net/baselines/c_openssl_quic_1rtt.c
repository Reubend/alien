/*
 * bench/os_net/baselines/c_openssl_quic_1rtt.c -- Matched OpenSSL 3.5 EVP C11 (-O3 -march=native)
 * baseline for Suite 3 live QUIC v1 1-RTT 1,200 B packet protection (RFC 9001 Sec 5.3 & 5.4).
 *
 * Matches bench/os_net/baselines/alien_os_net_bench_bin.aln (bench-quic-1rtt-loop) 1-to-1:
 *   - Pre-expanded per-epoch AES-128-GCM (TX/RX) and AES-128-ECB (HP TX/RX) EVP_CIPHER_CTX
 *   - Advancing 4-byte big-endian PN encoded into 13-byte short header ("C" || 8B DCID || be32(pn))
 *   - RFC 9001 Sec 5.3 12-byte nonce = iv XOR be96(pn), AAD = 13 B unmasked short header
 *   - 1,200 B payload AES-128-GCM seal (1,216 B ct+tag)
 *   - RFC 9001 Sec 5.4.2 16-byte sample = ct[0..16), AES-128-ECB HP mask apply (TX) & remove (RX)
 *   - Server RX PN recovery + AES-128-GCM authenticated open + exact unmask & plaintext verify
 *   - Supports --verify-vec to dump deterministic hex/checksum for byte-exact cross-check vs Alien.
 */
#define _POSIX_C_SOURCE 200809L
#include <openssl/evp.h>
#include <openssl/hmac.h>
#include <openssl/sha.h>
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

static int cmp_u64(const void *a, const void *b) {
  uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
  return (x > y) - (x < y);
}

static inline void put_be32(uint8_t *p, uint32_t v) {
  p[0] = (uint8_t)(v >> 24);
  p[1] = (uint8_t)(v >> 16);
  p[2] = (uint8_t)(v >> 8);
  p[3] = (uint8_t)(v & 0xffU);
}

static inline uint32_t get_be32(const uint8_t *p) {
  return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
         ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static inline void make_nonce(uint8_t out[12], const uint8_t iv[12], uint64_t pn) {
  memcpy(out, iv, 12);
  out[4]  ^= (uint8_t)(pn >> 56);
  out[5]  ^= (uint8_t)(pn >> 48);
  out[6]  ^= (uint8_t)(pn >> 40);
  out[7]  ^= (uint8_t)(pn >> 32);
  out[8]  ^= (uint8_t)(pn >> 24);
  out[9]  ^= (uint8_t)(pn >> 16);
  out[10] ^= (uint8_t)(pn >> 8);
  out[11] ^= (uint8_t)(pn & 0xffU);
}

static inline void xor_short_hp(uint8_t dst[13], const uint8_t src[13], const uint8_t mask5[5]) {
  memcpy(dst, src, 13);
  dst[0]  ^= (uint8_t)(mask5[0] & 0x1fU);
  dst[9]  ^= mask5[1];
  dst[10] ^= mask5[2];
  dst[11] ^= mask5[3];
  dst[12] ^= mask5[4];
}

typedef struct {
  EVP_CIPHER_CTX *gcm_tx;
  EVP_CIPHER_CTX *gcm_rx;
  EVP_CIPHER_CTX *hp_tx;
  EVP_CIPHER_CTX *hp_rx;
  uint8_t iv[12];
} Quic1RttOssl;

static void quic_ossl_init(Quic1RttOssl *q, const uint8_t key[16],
                           const uint8_t iv[12], const uint8_t hp_key[16]) {
  memcpy(q->iv, iv, 12);
  q->gcm_tx = EVP_CIPHER_CTX_new();
  q->gcm_rx = EVP_CIPHER_CTX_new();
  q->hp_tx  = EVP_CIPHER_CTX_new();
  q->hp_rx  = EVP_CIPHER_CTX_new();
  if (!q->gcm_tx || !q->gcm_rx || !q->hp_tx || !q->hp_rx) abort();
  if (EVP_EncryptInit_ex(q->gcm_tx, EVP_aes_128_gcm(), NULL, NULL, NULL) != 1) abort();
  if (EVP_CIPHER_CTX_ctrl(q->gcm_tx, EVP_CTRL_GCM_SET_IVLEN, 12, NULL) != 1) abort();
  if (EVP_EncryptInit_ex(q->gcm_tx, NULL, NULL, key, NULL) != 1) abort();
  if (EVP_DecryptInit_ex(q->gcm_rx, EVP_aes_128_gcm(), NULL, NULL, NULL) != 1) abort();
  if (EVP_CIPHER_CTX_ctrl(q->gcm_rx, EVP_CTRL_GCM_SET_IVLEN, 12, NULL) != 1) abort();
  if (EVP_DecryptInit_ex(q->gcm_rx, NULL, NULL, key, NULL) != 1) abort();
  if (EVP_EncryptInit_ex(q->hp_tx, EVP_aes_128_ecb(), NULL, hp_key, NULL) != 1) abort();
  if (EVP_CIPHER_CTX_set_padding(q->hp_tx, 0) != 1) abort();
  if (EVP_EncryptInit_ex(q->hp_rx, EVP_aes_128_ecb(), NULL, hp_key, NULL) != 1) abort();
  if (EVP_CIPHER_CTX_set_padding(q->hp_rx, 0) != 1) abort();
}

static void quic_ossl_free(Quic1RttOssl *q) {
  EVP_CIPHER_CTX_free(q->gcm_tx);
  EVP_CIPHER_CTX_free(q->gcm_rx);
  EVP_CIPHER_CTX_free(q->hp_tx);
  EVP_CIPHER_CTX_free(q->hp_rx);
}

static inline int quic_1rtt_roundtrip(Quic1RttOssl *q, uint32_t pn,
                                      const uint8_t hdr_base[13],
                                      const uint8_t pt[1200],
                                      uint8_t ct[1216], uint8_t out[1200],
                                      uint8_t wire_hdr_out[13],
                                      uint8_t unmasked_hdr_out[13],
                                      uint32_t *rx_pn_out) {
  uint8_t hdr[13], nonce[12], mask_tx[16], mask_rx[16];
  int len = 0, flen = 0;

  memcpy(hdr, hdr_base, 13);
  put_be32(hdr + 9, pn);
  make_nonce(nonce, q->iv, (uint64_t)pn);

  /* Client TX: AES-128-GCM seal (13 B AAD, 1,200 B payload -> 1,216 B ct+tag) */
  if (EVP_EncryptInit_ex(q->gcm_tx, NULL, NULL, NULL, nonce) != 1) return 0;
  if (EVP_EncryptUpdate(q->gcm_tx, NULL, &len, hdr, 13) != 1) return 0;
  if (EVP_EncryptUpdate(q->gcm_tx, ct, &len, pt, 1200) != 1 || len != 1200) return 0;
  if (EVP_EncryptFinal_ex(q->gcm_tx, ct + len, &flen) != 1) return 0;
  if (EVP_CIPHER_CTX_ctrl(q->gcm_tx, EVP_CTRL_GCM_GET_TAG, 16, ct + 1200) != 1) return 0;

  /* Client TX: AES-128-ECB header protection mask apply (sample = ct[0..16)) */
  if (EVP_EncryptUpdate(q->hp_tx, mask_tx, &len, ct, 16) != 1 || len != 16) return 0;
  xor_short_hp(wire_hdr_out, hdr, mask_tx);

  /* Server RX: AES-128-ECB header protection mask remove + PN recovery */
  if (EVP_EncryptUpdate(q->hp_rx, mask_rx, &len, ct, 16) != 1 || len != 16) return 0;
  xor_short_hp(unmasked_hdr_out, wire_hdr_out, mask_rx);
  uint32_t rx_pn = get_be32(unmasked_hdr_out + 9);
  *rx_pn_out = rx_pn;

  /* Server RX: AES-128-GCM authenticated open */
  make_nonce(nonce, q->iv, (uint64_t)rx_pn);
  if (EVP_DecryptInit_ex(q->gcm_rx, NULL, NULL, NULL, nonce) != 1) return 0;
  if (EVP_DecryptUpdate(q->gcm_rx, NULL, &len, unmasked_hdr_out, 13) != 1) return 0;
  if (EVP_DecryptUpdate(q->gcm_rx, out, &len, ct, 1200) != 1 || len != 1200) return 0;
  if (EVP_CIPHER_CTX_ctrl(q->gcm_rx, EVP_CTRL_GCM_SET_TAG, 16, ct + 1200) != 1) return 0;
  if (EVP_DecryptFinal_ex(q->gcm_rx, out + len, &flen) != 1) return 0;
  return 1;
}

static uint64_t fnv1a64(const uint8_t *p, size_t n) {
  uint64_t h = 14695981039346656037ULL;
  for (size_t i = 0; i < n; i++) {
    h ^= (uint64_t)p[i];
    h *= 1099511628211ULL;
  }
  return h;
}

static void hkdf_expand_label_sha256(const uint8_t prk[32], const char *label,
                                     uint8_t *out, size_t out_len) {
  /* RFC 8446 / 9001 HKDF-Expand-Label (single T(1) block, out_len <= 32, empty context). */
  uint8_t info[64];
  size_t ll = strlen(label);
  size_t fl = 6 + ll;
  info[0] = (uint8_t)(out_len >> 8);
  info[1] = (uint8_t)(out_len & 0xff);
  info[2] = (uint8_t)fl;
  memcpy(info + 3, "tls13 ", 6);
  memcpy(info + 9, label, ll);
  info[9 + ll] = 0; /* empty context len */
  info[10 + ll] = 1; /* HKDF counter = 1 */
  uint8_t dig[32];
  unsigned int dl = 0;
  if (!HMAC(EVP_sha256(), prk, 32, info, 11 + ll, dig, &dl) || dl < out_len) abort();
  memcpy(out, dig, out_len);
}

int main(int argc, char **argv) {
  /* Derive deterministic RFC 9001 1-RTT key/IV/HP via HKDF-Expand-Label from the EXACT same
   * app_secret = SHA-256("alien-quic-1rtt-verify-v1") fed into Alien's qso-epoch-keys-open. */
  uint8_t app_sec[32], key[16], iv[12], hp_key[16];
  const char *seed = "alien-quic-1rtt-verify-v1";
  SHA256((const uint8_t *)seed, strlen(seed), app_sec);
  hkdf_expand_label_sha256(app_sec, "quic key", key, 16);
  hkdf_expand_label_sha256(app_sec, "quic iv", iv, 12);
  hkdf_expand_label_sha256(app_sec, "quic hp", hp_key, 16);
  static const uint8_t hdr_base[13] = {'C','S','R','V','3','S','C','I','D','0','0','0','1'};
  uint8_t pt[1200], ct[1216], out[1200], wire_hdr[13], unmasked_hdr[13];
  memset(pt, 65, sizeof(pt));

  /* P-state warmup (30 ms spin matching alien_os_net_bench_bin.aln) */
  uint64_t w_end = now_ns() + 30000000ULL;
  volatile uint64_t w_acc = 0;
  while (now_ns() < w_end) w_acc++;
  (void)w_acc;

  Quic1RttOssl q;
  quic_ossl_init(&q, key, iv, hp_key);

  if (argc > 1 && strcmp(argv[1], "--verify-vec") == 0) {
    uint32_t rx_pn = 0;
    if (!quic_1rtt_roundtrip(&q, 220, hdr_base, pt, ct, out, wire_hdr, unmasked_hdr, &rx_pn) ||
        rx_pn != 220 || memcmp(out, pt, 1200) != 0) {
      fprintf(stderr, "verify-vec failed\n");
      return 1;
    }
    uint8_t full_pkt[13 + 1216], dig[32];
    memcpy(full_pkt, wire_hdr, 13);
    memcpy(full_pkt + 13, ct, 1216);
    SHA256(full_pkt, sizeof(full_pkt), dig);
    printf("pkt_sha256=");
    for (int i = 0; i < 32; i++) printf("%02x", dig[i]);
    printf(" wire_hdr=");
    for (int i = 0; i < 13; i++) printf("%02x", wire_hdr[i]);
    printf(" tag=");
    for (int i = 1200; i < 1216; i++) printf("%02x", ct[i]);
    printf("\n");
    quic_ossl_free(&q);
    return 0;
  }

  /* 200 warmup iterations (matching alien_os_net_bench_bin.aln) */
  for (uint32_t i = 0; i < 200; i++) {
    uint32_t pn = 10 + i, rx_pn = 0;
    uint8_t exp_hdr[13];
    memcpy(exp_hdr, hdr_base, 13);
    put_be32(exp_hdr + 9, pn);
    if (!quic_1rtt_roundtrip(&q, pn, hdr_base, pt, ct, out, wire_hdr, unmasked_hdr, &rx_pn) ||
        rx_pn != pn || memcmp(unmasked_hdr, exp_hdr, 13) != 0 || memcmp(out, pt, 1200) != 0) {
      fprintf(stderr, "warmup verification failed at pn=%u\n", pn);
      return 1;
    }
  }

  /* 2,000 timed iterations (matching alien_os_net_bench_bin.aln) */
  enum { ITERS = 2000 };
  uint64_t samples[ITERS];
  uint64_t total_ns = 0;
  uint64_t chk = 0;
  for (uint32_t i = 0; i < ITERS; i++) {
    uint32_t pn = 220 + i, rx_pn = 0;
    uint8_t exp_hdr[13];
    memcpy(exp_hdr, hdr_base, 13);
    put_be32(exp_hdr + 9, pn);
    uint64_t t0 = now_ns();
    int ok = quic_1rtt_roundtrip(&q, pn, hdr_base, pt, ct, out, wire_hdr, unmasked_hdr, &rx_pn);
    uint64_t dt = now_ns() - t0;
    if (!ok || rx_pn != pn || memcmp(unmasked_hdr, exp_hdr, 13) != 0 || memcmp(out, pt, 1200) != 0) {
      fprintf(stderr, "timed verification failed at pn=%u\n", pn);
      return 1;
    }
    samples[i] = dt;
    total_ns += dt;
    chk ^= fnv1a64(ct, 1216) ^ (uint64_t)wire_hdr[0];
  }

  qsort(samples, ITERS, sizeof(uint64_t), cmp_u64);
  double p50_us = (double)samples[(ITERS * 50) / 100] / 1000.0;
  double p95_us = (double)samples[(ITERS * 95) / 100] / 1000.0;
  double p99_us = (double)samples[(ITERS * 99) / 100] / 1000.0;
  double tot_s = (double)total_ns / 1e9;
  if (tot_s < 1e-7) tot_s = 1e-7;
  double ops = (double)ITERS / tot_s;
  double mib = ((double)ITERS * 1200.0) / (1048576.0 * tot_s);

  printf("{\"quic_1rtt_1200b_seal_open\":{\"iters\":%d,\"ok_iters\":%d,"
         "\"p50_us\":%.3f,\"p95_us\":%.3f,\"p99_us\":%.3f,"
         "\"ops_per_sec\":%.3f,\"mib_per_sec\":%.3f,\"checksum_u64\":\"%llu\"}}\n",
         ITERS, ITERS, p50_us, p95_us, p99_us, ops, mib, (unsigned long long)chk);
  quic_ossl_free(&q);
  return 0;
}
