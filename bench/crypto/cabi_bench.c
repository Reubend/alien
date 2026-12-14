/*
 * bench/crypto/cabi_bench.c -- Paired zero-copy C-ABI benchmark:
 * Alien `--lib` (`lib/crypto_cabi.aln` + `lib/crypto_cabi.h`) vs OpenSSL 3.5.9 EVP one-shot.
 *
 * Covers all 8 entry points across 6 payload sizes (16 B to 16 KiB) = 48 workloads:
 * - AES-128-GCM seal & open (16 B AAD)
 * - AES-256-GCM seal & open (16 B AAD)
 * - ChaCha20-Poly1305 seal & open (16 B AAD)
 * - SHA-256
 * - HMAC-SHA256 (32 B key)
 *
 * Usage: cabi_bench <rounds>
 * Verifies 100% bit-exact parity vs OpenSSL 3.5.9 on every workload before timing,
 * runs <rounds> interleaved rounds (alternating arm order per round), and emits
 * machine-readable lines: ROW <name> <bytes> <iters> <alien_ns> <openssl_ns>
 */

#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/params.h>

#include "crypto_cabi.h"

static uint64_t now_ns(void) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

static int cmp_double(const void *a, const void *b) {
  double x = *(const double *)a;
  double y = *(const double *)b;
  return (x < y) ? -1 : (x > y) ? 1 : 0;
}

static double median_of(double *xs, int n) {
  qsort(xs, (size_t)n, sizeof(double), cmp_double);
  if ((n & 1) == 1) return xs[n / 2];
  return 0.5 * (xs[n / 2 - 1] + xs[n / 2]);
}

static void fill_pattern(uint8_t *buf, size_t n, uint8_t seed) {
  for (size_t i = 0; i < n; i++) {
    buf[i] = (uint8_t)((i * 37U + seed * 13U + 7U) & 0xffU);
  }
}

typedef int64_t (*alien_seal_fn)(const uint8_t *, int64_t, const uint8_t *, int64_t,
                                 const uint8_t *, int64_t, const uint8_t *, int64_t,
                                 uint8_t *, int64_t, uint8_t *, int64_t);
typedef int64_t (*alien_open_fn)(const uint8_t *, int64_t, const uint8_t *, int64_t,
                                 const uint8_t *, int64_t, const uint8_t *, int64_t,
                                 const uint8_t *, int64_t, uint8_t *, int64_t);

typedef enum {
  WK_AEAD_SEAL = 0,
  WK_AEAD_OPEN = 1,
  WK_SHA256 = 2,
  WK_HMAC_SHA256 = 3
} WorkKind;

typedef struct {
  const char *prefix;
  WorkKind kind;
  int key_len;
  const char *evp_name;
  alien_seal_fn seal_fn;
  alien_open_fn open_fn;
} AlgSpec;

static const size_t SIZES[6] = {16, 64, 256, 1024, 8192, 16384};

static int iters_for_size(WorkKind kind, size_t sz) {
  if (kind == WK_SHA256 || kind == WK_HMAC_SHA256) {
    if (sz <= 64) return 40000;
    if (sz <= 256) return 25000;
    if (sz <= 1024) return 10000;
    if (sz <= 8192) return 2500;
    return 1500;
  }
  if (sz <= 64) return 25000;
  if (sz <= 256) return 20000;
  if (sz <= 1024) return 12000;
  if (sz <= 8192) return 4000;
  return 2500;
}

static int ossl_aead_seal_1s(EVP_CIPHER_CTX *ctx, const EVP_CIPHER *ciph,
                             const uint8_t *key, const uint8_t *iv,
                             const uint8_t *aad, int aad_len,
                             const uint8_t *pt, int pt_len,
                             uint8_t *ct, uint8_t *tag) {
  int outl = 0, finl = 0;
  if (!EVP_EncryptInit_ex2(ctx, ciph, key, iv, NULL)) return 0;
  if (aad_len > 0 && !EVP_EncryptUpdate(ctx, NULL, &outl, aad, aad_len)) return 0;
  if (pt_len > 0 && !EVP_EncryptUpdate(ctx, ct, &outl, pt, pt_len)) return 0;
  if (!EVP_EncryptFinal_ex(ctx, ct + outl, &finl)) return 0;
  if (!EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_GET_TAG, 16, tag)) return 0;
  return 1;
}

static int ossl_aead_open_1s(EVP_CIPHER_CTX *ctx, const EVP_CIPHER *ciph,
                             const uint8_t *key, const uint8_t *iv,
                             const uint8_t *aad, int aad_len,
                             const uint8_t *ct, int ct_len,
                             const uint8_t *tag, uint8_t *pt) {
  int outl = 0, finl = 0;
  if (!EVP_DecryptInit_ex2(ctx, ciph, key, iv, NULL)) return 0;
  if (aad_len > 0 && !EVP_DecryptUpdate(ctx, NULL, &outl, aad, aad_len)) return 0;
  if (ct_len > 0 && !EVP_DecryptUpdate(ctx, pt, &outl, ct, ct_len)) return 0;
  if (!EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_SET_TAG, 16, (void *)tag)) return 0;
  if (EVP_DecryptFinal_ex(ctx, pt + outl, &finl) != 1) return 0;
  return 1;
}

static int ossl_sha256_1s(EVP_MD_CTX *ctx, const EVP_MD *md,
                          const uint8_t *msg, size_t len, uint8_t *out) {
  unsigned int outl = 0;
  if (!EVP_DigestInit_ex2(ctx, md, NULL)) return 0;
  if (!EVP_DigestUpdate(ctx, msg, len)) return 0;
  if (!EVP_DigestFinal_ex(ctx, out, &outl) || outl != 32) return 0;
  return 1;
}

static int ossl_hmac_1s(EVP_MAC_CTX *ctx, const uint8_t *key, size_t klen,
                        const uint8_t *msg, size_t mlen, uint8_t *out) {
  size_t outl = 0;
  if (!EVP_MAC_init(ctx, key, klen, NULL)) return 0;
  if (!EVP_MAC_update(ctx, msg, mlen)) return 0;
  if (!EVP_MAC_final(ctx, out, &outl, 32) || outl != 32) return 0;
  return 1;
}

static volatile uint64_t g_sink = 0;

static double bench_alien(const AlgSpec *alg, size_t sz, int iters,
                          const uint8_t *key, const uint8_t *iv, const uint8_t *aad,
                          const uint8_t *in_buf, const uint8_t *in_tag,
                          uint8_t *out_buf, uint8_t *out_tag) {
  uint64_t t0 = now_ns();
  uint64_t acc = 0;
  for (int i = 0; i < iters; i++) {
    int64_t rc = 0;
    if (alg->kind == WK_AEAD_SEAL) {
      rc = alg->seal_fn(key, alg->key_len, iv, 12, aad, 16, in_buf, (int64_t)sz,
                        out_buf, (int64_t)sz, out_tag, 16);
      acc ^= (uint64_t)rc ^ out_tag[0];
    } else if (alg->kind == WK_AEAD_OPEN) {
      rc = alg->open_fn(key, alg->key_len, iv, 12, aad, 16, in_buf, (int64_t)sz,
                        in_tag, 16, out_buf, (int64_t)sz);
      acc ^= (uint64_t)rc ^ out_buf[0];
    } else if (alg->kind == WK_SHA256) {
      rc = alien_sha256(in_buf, (int64_t)sz, out_buf, 32);
      acc ^= (uint64_t)rc ^ out_buf[0];
    } else {
      rc = alien_hmac_sha256(key, 32, in_buf, (int64_t)sz, out_buf, 32);
      acc ^= (uint64_t)rc ^ out_buf[0];
    }
    if (rc < 0) {
      fprintf(stderr, "bench_alien failed: %s sz=%zu rc=%lld\n", alg->prefix, sz, (long long)rc);
      exit(2);
    }
  }
  uint64_t t1 = now_ns();
  g_sink ^= acc;
  return (double)(t1 - t0) / (double)iters;
}

static double bench_openssl(const AlgSpec *alg, size_t sz, int iters,
                            EVP_CIPHER_CTX *cctx, const EVP_CIPHER *ciph,
                            EVP_MD_CTX *mctx, const EVP_MD *md,
                            EVP_MAC_CTX *hctx,
                            const uint8_t *key, const uint8_t *iv, const uint8_t *aad,
                            const uint8_t *in_buf, const uint8_t *in_tag,
                            uint8_t *out_buf, uint8_t *out_tag) {
  uint64_t t0 = now_ns();
  uint64_t acc = 0;
  for (int i = 0; i < iters; i++) {
    int ok = 0;
    if (alg->kind == WK_AEAD_SEAL) {
      ok = ossl_aead_seal_1s(cctx, ciph, key, iv, aad, 16, in_buf, (int)sz, out_buf, out_tag);
      acc ^= out_tag[0];
    } else if (alg->kind == WK_AEAD_OPEN) {
      ok = ossl_aead_open_1s(cctx, ciph, key, iv, aad, 16, in_buf, (int)sz, in_tag, out_buf);
      acc ^= out_buf[0];
    } else if (alg->kind == WK_SHA256) {
      ok = ossl_sha256_1s(mctx, md, in_buf, sz, out_buf);
      acc ^= out_buf[0];
    } else {
      ok = ossl_hmac_1s(hctx, key, 32, in_buf, sz, out_buf);
      acc ^= out_buf[0];
    }
    if (!ok) {
      fprintf(stderr, "bench_openssl failed: %s sz=%zu\n", alg->prefix, sz);
      exit(3);
    }
  }
  uint64_t t1 = now_ns();
  g_sink ^= acc;
  return (double)(t1 - t0) / (double)iters;
}

int main(int argc, char **argv) {
  int rounds = 11;
  if (argc > 1) {
    rounds = atoi(argv[1]);
    if (rounds < 1 || rounds > 63) {
      fprintf(stderr, "invalid rounds: %d\n", rounds);
      return 1;
    }
  }
  if (alien_lib_init() != 0) {
    fprintf(stderr, "alien_lib_init failed: %s\n", alien_last_error() ? alien_last_error() : "unknown");
    return 1;
  }
  printf("OSSL_VERSION %s\n", OpenSSL_version(OPENSSL_VERSION));
  fflush(stdout);

  static const AlgSpec ALGS[8] = {
      {"aes128_gcm_seal", WK_AEAD_SEAL, 16, "AES-128-GCM", alien_aes128_gcm_seal, NULL},
      {"aes128_gcm_open", WK_AEAD_OPEN, 16, "AES-128-GCM", NULL, alien_aes128_gcm_open},
      {"aes256_gcm_seal", WK_AEAD_SEAL, 32, "AES-256-GCM", alien_aes256_gcm_seal, NULL},
      {"aes256_gcm_open", WK_AEAD_OPEN, 32, "AES-256-GCM", NULL, alien_aes256_gcm_open},
      {"chacha20_poly1305_seal", WK_AEAD_SEAL, 32, "ChaCha20-Poly1305", alien_chacha20_poly1305_seal, NULL},
      {"chacha20_poly1305_open", WK_AEAD_OPEN, 32, "ChaCha20-Poly1305", NULL, alien_chacha20_poly1305_open},
      {"sha256", WK_SHA256, 0, "SHA256", NULL, NULL},
      {"hmac_sha256", WK_HMAC_SHA256, 32, "HMAC", NULL, NULL},
  };

  uint8_t key[32], iv[12], aad[16];
  static uint8_t pt[16384], ct[16384], out_a[16384], out_o[16384];
  uint8_t tag_a[16], tag_o[16], ref_tag[16];
  fill_pattern(key, sizeof(key), 1);
  fill_pattern(iv, sizeof(iv), 2);
  fill_pattern(aad, sizeof(aad), 3);
  fill_pattern(pt, sizeof(pt), 4);

  EVP_CIPHER_CTX *cctx = EVP_CIPHER_CTX_new();
  EVP_MD_CTX *mctx = EVP_MD_CTX_new();
  EVP_MD *sha256_md = EVP_MD_fetch(NULL, "SHA256", NULL);
  EVP_MAC *hmac_mac = EVP_MAC_fetch(NULL, "HMAC", NULL);
  EVP_MAC_CTX *hctx = EVP_MAC_CTX_new(hmac_mac);
  OSSL_PARAM hparams[2];
  char digest_name[] = "SHA256";
  hparams[0] = OSSL_PARAM_construct_utf8_string("digest", digest_name, 0);
  hparams[1] = OSSL_PARAM_construct_end();
  if (!cctx || !mctx || !sha256_md || !hmac_mac || !hctx || !EVP_MAC_CTX_set_params(hctx, hparams)) {
    fprintf(stderr, "OpenSSL init failed\n");
    return 1;
  }

  EVP_CIPHER *ciphers[6];
  for (int a = 0; a < 6; a++) {
    ciphers[a] = EVP_CIPHER_fetch(NULL, ALGS[a].evp_name, NULL);
    if (!ciphers[a]) {
      fprintf(stderr, "EVP_CIPHER_fetch(%s) failed\n", ALGS[a].evp_name);
      return 1;
    }
  }

  double a_samples[64], o_samples[64];
  for (int ai = 0; ai < 8; ai++) {
    const AlgSpec *alg = &ALGS[ai];
    const EVP_CIPHER *ciph = (ai < 6) ? ciphers[ai] : NULL;
    for (int si = 0; si < 6; si++) {
      size_t sz = SIZES[si];
      int iters = iters_for_size(alg->kind, sz);
      const uint8_t *in_buf = pt;

      /* Verify bit-exact parity vs OpenSSL before timing. */
      if (alg->kind == WK_AEAD_SEAL) {
        if (!ossl_aead_seal_1s(cctx, ciph, key, iv, aad, 16, pt, (int)sz, out_o, tag_o)) return 10;
        if (alg->seal_fn(key, alg->key_len, iv, 12, aad, 16, pt, (int64_t)sz,
                         out_a, (int64_t)sz, tag_a, 16) != (int64_t)sz) return 11;
        if (memcmp(out_a, out_o, sz) != 0 || memcmp(tag_a, tag_o, 16) != 0) {
          fprintf(stderr, "PARITY FAIL seal %s %zu\n", alg->prefix, sz);
          return 12;
        }
      } else if (alg->kind == WK_AEAD_OPEN) {
        if (!ossl_aead_seal_1s(cctx, ciph, key, iv, aad, 16, pt, (int)sz, ct, ref_tag)) return 13;
        in_buf = ct;
        if (!ossl_aead_open_1s(cctx, ciph, key, iv, aad, 16, ct, (int)sz, ref_tag, out_o)) return 14;
        if (alg->open_fn(key, alg->key_len, iv, 12, aad, 16, ct, (int64_t)sz,
                         ref_tag, 16, out_a, (int64_t)sz) != (int64_t)sz) return 15;
        if (memcmp(out_a, out_o, sz) != 0 || memcmp(out_a, pt, sz) != 0) {
          fprintf(stderr, "PARITY FAIL open %s %zu\n", alg->prefix, sz);
          return 16;
        }
      } else if (alg->kind == WK_SHA256) {
        if (!ossl_sha256_1s(mctx, sha256_md, pt, sz, out_o)) return 17;
        if (alien_sha256(pt, (int64_t)sz, out_a, 32) != 32) return 18;
        if (memcmp(out_a, out_o, 32) != 0) {
          fprintf(stderr, "PARITY FAIL sha256 %zu\n", sz);
          return 19;
        }
      } else {
        if (!ossl_hmac_1s(hctx, key, 32, pt, sz, out_o)) return 20;
        if (alien_hmac_sha256(key, 32, pt, (int64_t)sz, out_a, 32) != 32) return 21;
        if (memcmp(out_a, out_o, 32) != 0) {
          fprintf(stderr, "PARITY FAIL hmac_sha256 %zu\n", sz);
          return 22;
        }
      }

      /* Warmup both arms. */
      int warm = (iters / 10 > 200) ? (iters / 10) : 200;
      (void)bench_alien(alg, sz, warm, key, iv, aad, in_buf, ref_tag, out_a, tag_a);
      (void)bench_openssl(alg, sz, warm, cctx, ciph, mctx, sha256_md, hctx,
                          key, iv, aad, in_buf, ref_tag, out_o, tag_o);

      /* Interleaved rounds, flipping arm order every round. */
      for (int r = 0; r < rounds; r++) {
        if ((r & 1) == 0) {
          a_samples[r] = bench_alien(alg, sz, iters, key, iv, aad, in_buf, ref_tag, out_a, tag_a);
          o_samples[r] = bench_openssl(alg, sz, iters, cctx, ciph, mctx, sha256_md, hctx,
                                       key, iv, aad, in_buf, ref_tag, out_o, tag_o);
        } else {
          o_samples[r] = bench_openssl(alg, sz, iters, cctx, ciph, mctx, sha256_md, hctx,
                                       key, iv, aad, in_buf, ref_tag, out_o, tag_o);
          a_samples[r] = bench_alien(alg, sz, iters, key, iv, aad, in_buf, ref_tag, out_a, tag_a);
        }
      }

      double a_med = median_of(a_samples, rounds);
      double o_med = median_of(o_samples, rounds);
      printf("ROW %s_%zu %zu %d %.2f %.2f\n", alg->prefix, sz, sz, iters, a_med, o_med);
      fflush(stdout);
    }
  }

  for (int a = 0; a < 6; a++) EVP_CIPHER_free(ciphers[a]);
  EVP_MAC_CTX_free(hctx);
  EVP_MAC_free(hmac_mac);
  EVP_MD_free(sha256_md);
  EVP_MD_CTX_free(mctx);
  EVP_CIPHER_CTX_free(cctx);
  alien_lib_shutdown();
  return 0;
}
