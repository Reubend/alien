/* bench/alien_os/aliennet_wl_crypto_c_ref.c -- Fully hoisted OpenSSL 3 C11 -O3 baseline for C-WL1..C-WL6.
 *
 * Every OpenSSL 3 provider lookup, cipher/MAC/digest fetch, parameter bind, key schedule,
 * EC_GROUP/BN_MONT_CTX/BN_CTX, and EVP_PKEY_CTX is hoisted OUTSIDE every timed loop:
 *   - CMAC & HMAC-SHA-384: EVP_MAC_fetch + EVP_MAC_CTX_set_params + key pre-bound once; timed loop calls EVP_MAC_init(ctx, NULL, 0, NULL).
 *   - AES-128-CCM*: explicit EVP_CIPHER_fetch("AES-128-CCM") + ivlen/taglen/key bound once; timed loop sets nonce only (NULL cipher & key).
 *   - AES-256-KW: explicit EVP_CIPHER_fetch("AES-256-WRAP") + key bound once; timed loop re-inits IV only (NULL cipher & key).
 *   - P-256 & P-384 ECDH: pre-parsed EVP_PKEYs + hoisted EVP_PKEY_CTX (derive_init + set_peer once); timed loop calls EVP_PKEY_derive only.
 *   - SAE-H2E G19/G20 PT: hoisted EC_GROUP, BN_MONT_CTX, BN_CTX, EC_POINTs, and hoisted EVP_MAC_CTX HMAC (zero one-shot HMAC() calls).
 */
#include <openssl/bn.h>
#include <openssl/core_names.h>
#include <openssl/ec.h>
#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/obj_mac.h>
#include <openssl/param_build.h>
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

static void mk_pat(uint8_t *out, size_t n, int seed) {
  for (size_t i = 0; i < n; i++) out[i] = (uint8_t)((i * 37 + (size_t)seed) & 0xff);
}

static int hex_nib(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
  if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
  return 0;
}

static void unhex(const char *h, uint8_t *out, size_t n) {
  for (size_t i = 0; i < n; i++) out[i] = (uint8_t)((hex_nib(h[2*i]) << 4) | hex_nib(h[2*i+1]));
}

static int64_t bytes_chk(const uint8_t *b, size_t n) {
  int64_t acc = 0;
  for (size_t i = 0; i < n; i++) acc += (int64_t)(i + 1) * (int64_t)b[i];
  return acc;
}

static void sha256_hex(const uint8_t *b, size_t n, char out_hex[65]) {
  uint8_t dig[32];
  SHA256(b, n, dig);
  static const char hx[] = "0123456789abcdef";
  for (int i = 0; i < 32; i++) {
    out_hex[2 * i] = hx[dig[i] >> 4];
    out_hex[2 * i + 1] = hx[dig[i] & 15];
  }
  out_hex[64] = '\0';
}

static int cmp_dbl(const void *a, const void *b) {
  double x = *(const double *)a, y = *(const double *)b;
  return (x > y) - (x < y);
}

static double median(double *xs, int n) {
  qsort(xs, (size_t)n, sizeof(double), cmp_dbl);
  return xs[n / 2];
}

/* Fully hoisted CMAC: cipher & key pre-bound once outside loop. */
static int64_t do_cmac(EVP_MAC_CTX *ctx, const uint8_t *m64, char *hex_out) {
  uint8_t out[16];
  size_t outl = 0;
  if (!EVP_MAC_init(ctx, NULL, 0, NULL)) abort();
  if (!EVP_MAC_update(ctx, m64, 64)) abort();
  if (!EVP_MAC_final(ctx, out, &outl, sizeof(out)) || outl != 16) abort();
  if (hex_out) sha256_hex(out, 16, hex_out);
  return bytes_chk(out, 16);
}

/* Fully hoisted AES-128-CCM*: cipher fetched & key/ivlen/taglen bound once outside loop. */
typedef struct {
  EVP_CIPHER *cipher;
  EVP_CIPHER_CTX *ec;
  EVP_CIPHER_CTX *dc;
} CcmHoisted;

static void ccm_hoisted_init(CcmHoisted *h, const uint8_t *k16) {
  h->cipher = EVP_CIPHER_fetch(NULL, "AES-128-CCM", NULL);
  h->ec = EVP_CIPHER_CTX_new();
  h->dc = EVP_CIPHER_CTX_new();
  if (!h->cipher || !h->ec || !h->dc) abort();
  if (EVP_EncryptInit_ex2(h->ec, h->cipher, NULL, NULL, NULL) <= 0 ||
      EVP_CIPHER_CTX_ctrl(h->ec, EVP_CTRL_CCM_SET_IVLEN, 13, NULL) <= 0 ||
      EVP_CIPHER_CTX_ctrl(h->ec, EVP_CTRL_CCM_SET_TAG, 8, NULL) <= 0 ||
      EVP_EncryptInit_ex2(h->ec, NULL, k16, NULL, NULL) <= 0) abort();
  if (EVP_DecryptInit_ex2(h->dc, h->cipher, NULL, NULL, NULL) <= 0 ||
      EVP_CIPHER_CTX_ctrl(h->dc, EVP_CTRL_CCM_SET_IVLEN, 13, NULL) <= 0 ||
      EVP_CIPHER_CTX_ctrl(h->dc, EVP_CTRL_CCM_SET_TAG, 8, NULL) <= 0 ||
      EVP_DecryptInit_ex2(h->dc, NULL, k16, NULL, NULL) <= 0) abort();
}

static void ccm_hoisted_free(CcmHoisted *h) {
  EVP_CIPHER_CTX_free(h->dc);
  EVP_CIPHER_CTX_free(h->ec);
  EVP_CIPHER_free(h->cipher);
}

static int64_t do_ccm(CcmHoisted *h, const uint8_t *nc13, const uint8_t *aad16, const uint8_t *pt128, char *hex_out) {
  uint8_t ct[136], dec[128];
  int len = 0, flen = 0;
  if (EVP_CIPHER_CTX_ctrl(h->ec, EVP_CTRL_CCM_SET_TAG, 8, NULL) <= 0 ||
      EVP_EncryptInit_ex2(h->ec, NULL, NULL, nc13, NULL) <= 0 ||
      EVP_EncryptUpdate(h->ec, NULL, &len, NULL, 128) <= 0 ||
      EVP_EncryptUpdate(h->ec, NULL, &len, aad16, 16) <= 0 ||
      EVP_EncryptUpdate(h->ec, ct, &len, pt128, 128) <= 0 ||
      EVP_EncryptFinal_ex(h->ec, ct + len, &flen) <= 0 ||
      EVP_CIPHER_CTX_ctrl(h->ec, EVP_CTRL_CCM_GET_TAG, 8, ct + 128) <= 0) abort();

  OSSL_PARAM dp[] = {
    OSSL_PARAM_construct_octet_string(OSSL_CIPHER_PARAM_AEAD_TAG, ct + 128, 8),
    OSSL_PARAM_construct_end()
  };
  if (EVP_DecryptInit_ex2(h->dc, NULL, NULL, nc13, dp) <= 0 ||
      EVP_DecryptUpdate(h->dc, NULL, &len, NULL, 128) <= 0 ||
      EVP_DecryptUpdate(h->dc, NULL, &len, aad16, 16) <= 0 ||
      EVP_DecryptUpdate(h->dc, dec, &len, ct, 128) <= 0) abort();
  if (hex_out) {
    uint8_t comb[136 + 128];
    memcpy(comb, ct, 136); memcpy(comb + 136, dec, 128);
    sha256_hex(comb, sizeof(comb), hex_out);
  }
  return bytes_chk(ct, 136) + bytes_chk(dec, 128);
}

/* Fully hoisted AES-256-KW: cipher fetched & key bound once outside loop. */
typedef struct {
  EVP_CIPHER *cipher;
  EVP_CIPHER_CTX *ec;
  EVP_CIPHER_CTX *dc;
} KwHoisted;

static void kw_hoisted_init(KwHoisted *h, const uint8_t *k32) {
  h->cipher = EVP_CIPHER_fetch(NULL, "AES-256-WRAP", NULL);
  h->ec = EVP_CIPHER_CTX_new();
  h->dc = EVP_CIPHER_CTX_new();
  if (!h->cipher || !h->ec || !h->dc) abort();
  EVP_CIPHER_CTX_set_flags(h->ec, EVP_CIPHER_CTX_FLAG_WRAP_ALLOW);
  EVP_CIPHER_CTX_set_flags(h->dc, EVP_CIPHER_CTX_FLAG_WRAP_ALLOW);
  if (EVP_EncryptInit_ex2(h->ec, h->cipher, k32, NULL, NULL) <= 0 ||
      EVP_DecryptInit_ex2(h->dc, h->cipher, k32, NULL, NULL) <= 0) abort();
}

static void kw_hoisted_free(KwHoisted *h) {
  EVP_CIPHER_CTX_free(h->dc);
  EVP_CIPHER_CTX_free(h->ec);
  EVP_CIPHER_free(h->cipher);
}

static int64_t do_kw(KwHoisted *h, const uint8_t *pl32, char *hex_out) {
  uint8_t w[40], u[32];
  int l1 = 0, l2 = 0;
  if (EVP_EncryptInit_ex2(h->ec, NULL, NULL, NULL, NULL) <= 0 ||
      EVP_EncryptUpdate(h->ec, w, &l1, pl32, 32) <= 0 ||
      EVP_EncryptFinal_ex(h->ec, w + l1, &l2) <= 0) abort();
  if (EVP_DecryptInit_ex2(h->dc, NULL, NULL, NULL, NULL) <= 0 ||
      EVP_DecryptUpdate(h->dc, u, &l1, w, 40) <= 0 ||
      EVP_DecryptFinal_ex(h->dc, u + l1, &l2) <= 0) abort();
  if (hex_out) {
    uint8_t comb[72];
    memcpy(comb, w, 40); memcpy(comb + 40, u, 32);
    sha256_hex(comb, sizeof(comb), hex_out);
  }
  return bytes_chk(w, 40) + bytes_chk(u, 32);
}

/* Fully hoisted HMAC-SHA-384: digest & key pre-bound once outside loop. */
static int64_t do_hmac384(EVP_MAC_CTX *ctx, const uint8_t *m64, char *hex_out) {
  uint8_t out[48];
  size_t outl = 0;
  if (!EVP_MAC_init(ctx, NULL, 0, NULL)) abort();
  if (!EVP_MAC_update(ctx, m64, 64)) abort();
  if (!EVP_MAC_final(ctx, out, &outl, sizeof(out)) || outl != 48) abort();
  if (hex_out) sha256_hex(out, 48, hex_out);
  return bytes_chk(out, 48);
}

static EVP_PKEY *mk_ec_key(const char *grp, const uint8_t *priv, size_t priv_len,
                           const uint8_t *pub, size_t pub_len) {
  OSSL_PARAM_BLD *bld = OSSL_PARAM_BLD_new();
  OSSL_PARAM_BLD_push_utf8_string(bld, OSSL_PKEY_PARAM_GROUP_NAME, grp, 0);
  BIGNUM *bn = NULL;
  if (priv) {
    bn = BN_bin2bn(priv, (int)priv_len, NULL);
    OSSL_PARAM_BLD_push_BN(bld, OSSL_PKEY_PARAM_PRIV_KEY, bn);
  }
  if (pub) OSSL_PARAM_BLD_push_octet_string(bld, OSSL_PKEY_PARAM_PUB_KEY, pub, pub_len);
  OSSL_PARAM *params = OSSL_PARAM_BLD_to_param(bld);
  EVP_PKEY_CTX *kctx = EVP_PKEY_CTX_new_from_name(NULL, "EC", NULL);
  EVP_PKEY *pk = NULL;
  if (EVP_PKEY_fromdata_init(kctx) <= 0 ||
      EVP_PKEY_fromdata(kctx, &pk, priv ? EVP_PKEY_KEYPAIR : EVP_PKEY_PUBLIC_KEY, params) <= 0) abort();
  EVP_PKEY_CTX_free(kctx);
  OSSL_PARAM_free(params);
  OSSL_PARAM_BLD_free(bld);
  if (bn) BN_free(bn);
  return pk;
}

typedef struct {
  EVP_PKEY *priv;
  EVP_PKEY *peer;
  EVP_PKEY_CTX *dctx;
} EcdhHoisted;

static void ecdh_hoisted_init(EcdhHoisted *h, const char *grp, const uint8_t *sk, size_t skl,
                              const uint8_t *pk, size_t pkl) {
  h->priv = mk_ec_key(grp, sk, skl, NULL, 0);
  h->peer = mk_ec_key(grp, NULL, 0, pk, pkl);
  h->dctx = EVP_PKEY_CTX_new(h->priv, NULL);
  if (!h->priv || !h->peer || !h->dctx) abort();
  if (EVP_PKEY_derive_init(h->dctx) <= 0 || EVP_PKEY_derive_set_peer(h->dctx, h->peer) <= 0) abort();
}

static void ecdh_hoisted_free(EcdhHoisted *h) {
  EVP_PKEY_CTX_free(h->dctx);
  EVP_PKEY_free(h->peer);
  EVP_PKEY_free(h->priv);
}

static int64_t do_ecdh(EcdhHoisted *h, char *hex_out) {
  uint8_t ss[64];
  size_t ssl = sizeof(ss);
  if (EVP_PKEY_derive(h->dctx, ss, &ssl) <= 0) abort();
  if (hex_out) sha256_hex(ss, ssl, hex_out);
  return bytes_chk(ss, ssl);
}

/* --- IEEE 802.11-2020 SAE-H2E Group 19 (P-256) & Group 20 (P-384) PT derivation (fully hoisted) --- */
typedef struct {
  int nid;
  size_t coord_len;
  size_t expand_len;
  size_t md_len;
  EVP_MAC_CTX *hmac_ctx;
  EC_GROUP *group;
  BIGNUM *p, *a, *b, *z, *sqrt_exp, *inv_exp, *neg_b_div_a;
  BN_MONT_CTX *mont;
  BN_CTX *ctx;
  EC_POINT *p1, *p2, *pt;
} SaeCurveCtx;

static void sae_ctx_init(SaeCurveCtx *c, EVP_MAC *hmac_alg, const char *md_name,
                         int nid, int z_neg, size_t coord_len, size_t expand_len, size_t md_len) {
  c->nid = nid;
  c->coord_len = coord_len;
  c->expand_len = expand_len;
  c->md_len = md_len;
  c->hmac_ctx = EVP_MAC_CTX_new(hmac_alg);
  OSSL_PARAM hp[] = {
    OSSL_PARAM_construct_utf8_string(OSSL_MAC_PARAM_DIGEST, (char *)md_name, 0),
    OSSL_PARAM_construct_end()
  };
  if (!c->hmac_ctx || !EVP_MAC_CTX_set_params(c->hmac_ctx, hp)) abort();
  c->group = EC_GROUP_new_by_curve_name(nid);
  c->ctx = BN_CTX_new();
  c->p = BN_new(); c->a = BN_new(); c->b = BN_new();
  if (!EC_GROUP_get_curve(c->group, c->p, c->a, c->b, c->ctx)) abort();
  c->z = BN_dup(c->p);
  BN_sub_word(c->z, (BN_ULONG)z_neg);
  c->sqrt_exp = BN_dup(c->p);
  BN_add_word(c->sqrt_exp, 1);
  BN_rshift(c->sqrt_exp, c->sqrt_exp, 2);
  c->inv_exp = BN_dup(c->p);
  BN_sub_word(c->inv_exp, 2);
  c->mont = BN_MONT_CTX_new();
  if (!BN_MONT_CTX_set(c->mont, c->p, c->ctx)) abort();
  BIGNUM *neg_b = BN_new(), *a_inv = BN_new();
  BN_sub(neg_b, c->p, c->b);
  BN_mod_inverse(a_inv, c->a, c->p, c->ctx);
  c->neg_b_div_a = BN_new();
  BN_mod_mul(c->neg_b_div_a, neg_b, a_inv, c->p, c->ctx);
  BN_free(neg_b); BN_free(a_inv);
  c->p1 = EC_POINT_new(c->group);
  c->p2 = EC_POINT_new(c->group);
  c->pt = EC_POINT_new(c->group);
}

static void sae_ctx_free(SaeCurveCtx *c) {
  EC_POINT_free(c->p1); EC_POINT_free(c->p2); EC_POINT_free(c->pt);
  BN_MONT_CTX_free(c->mont);
  BN_free(c->p); BN_free(c->a); BN_free(c->b); BN_free(c->z);
  BN_free(c->sqrt_exp); BN_free(c->inv_exp); BN_free(c->neg_b_div_a);
  BN_CTX_free(c->ctx);
  EC_GROUP_free(c->group);
  EVP_MAC_CTX_free(c->hmac_ctx);
}

static void hoisted_hmac(EVP_MAC_CTX *ctx, const uint8_t *key, size_t klen,
                         const uint8_t *msg, size_t mlen, uint8_t *out, size_t want_len) {
  size_t ol = 0;
  if (!EVP_MAC_init(ctx, key, klen, NULL) ||
      !EVP_MAC_update(ctx, msg, mlen) ||
      !EVP_MAC_final(ctx, out, &ol, 64) || ol != want_len) abort();
}

static void hkdf_expand_hoisted(EVP_MAC_CTX *ctx, size_t md_len, const uint8_t *prk,
                                const char *info, size_t info_len, uint8_t *out, size_t out_len) {
  uint8_t buf[128], prev[64];
  size_t prev_len = 0, pos = 0;
  uint8_t ctr = 1;
  while (pos < out_len) {
    memcpy(buf, prev, prev_len);
    memcpy(buf + prev_len, info, info_len);
    buf[prev_len + info_len] = ctr++;
    hoisted_hmac(ctx, prk, md_len, buf, prev_len + info_len + 1, prev, md_len);
    size_t take = (out_len - pos < md_len) ? (out_len - pos) : md_len;
    memcpy(out + pos, prev, take);
    pos += take;
    prev_len = md_len;
  }
}

/* RFC 9380 Section 6.6.2 Simplified SWU map_to_curve_simple_swu (A != 0, B != 0) */
static void sswu_map_point(SaeCurveCtx *c, const uint8_t *v_bytes, EC_POINT *out_pt) {
  BN_CTX_start(c->ctx);
  BIGNUM *u = BN_CTX_get(c->ctx), *u2 = BN_CTX_get(c->ctx), *zu2 = BN_CTX_get(c->ctx);
  BIGNUM *zu4 = BN_CTX_get(c->ctx), *t = BN_CTX_get(c->ctx), *x1 = BN_CTX_get(c->ctx);
  BIGNUM *x2 = BN_CTX_get(c->ctx), *gx1 = BN_CTX_get(c->ctx), *gx2 = BN_CTX_get(c->ctx);
  BIGNUM *tmp = BN_CTX_get(c->ctx), *y = BN_CTX_get(c->ctx), *y2 = BN_CTX_get(c->ctx);
  BN_bin2bn(v_bytes, (int)c->expand_len, tmp);
  BN_mod(u, tmp, c->p, c->ctx);
  BN_mod_sqr(u2, u, c->p, c->ctx);
  BN_mod_mul(zu2, c->z, u2, c->p, c->ctx);
  BN_mod_sqr(zu4, zu2, c->p, c->ctx);
  BN_mod_add(t, zu4, zu2, c->p, c->ctx);
  if (BN_is_zero(t)) {
    BN_mod_mul(x1, c->b, c->z, c->p, c->ctx);
    BN_mod_mul(tmp, c->a, c->z, c->p, c->ctx);
    BN_mod_exp_mont(tmp, tmp, c->inv_exp, c->p, c->ctx, c->mont);
    BN_mod_mul(x1, c->b, tmp, c->p, c->ctx);
  } else {
    BN_mod_exp_mont(tmp, t, c->inv_exp, c->p, c->ctx, c->mont);
    BN_add_word(tmp, 1);
    if (BN_cmp(tmp, c->p) >= 0) BN_sub(tmp, tmp, c->p);
    BN_mod_mul(x1, c->neg_b_div_a, tmp, c->p, c->ctx);
  }
  BN_mod_sqr(tmp, x1, c->p, c->ctx);
  BN_mod_add(tmp, tmp, c->a, c->p, c->ctx);
  BN_mod_mul(gx1, tmp, x1, c->p, c->ctx);
  BN_mod_add(gx1, gx1, c->b, c->p, c->ctx);
  BN_mod_mul(x2, zu2, x1, c->p, c->ctx);
  BN_mod_sqr(tmp, x2, c->p, c->ctx);
  BN_mod_add(tmp, tmp, c->a, c->p, c->ctx);
  BN_mod_mul(gx2, tmp, x2, c->p, c->ctx);
  BN_mod_add(gx2, gx2, c->b, c->p, c->ctx);
  BN_mod_exp_mont(y, gx1, c->sqrt_exp, c->p, c->ctx, c->mont);
  BN_mod_sqr(y2, y, c->p, c->ctx);
  const BIGNUM *xf = x1;
  if (BN_cmp(y2, gx1) != 0) {
    BN_mod_exp_mont(y, gx2, c->sqrt_exp, c->p, c->ctx, c->mont);
    xf = x2;
  }
  if (BN_is_odd(u) != BN_is_odd(y)) BN_sub(y, c->p, y);
  if (!EC_POINT_set_affine_coordinates(c->group, out_pt, xf, y, c->ctx)) abort();
  BN_CTX_end(c->ctx);
}

static int64_t do_sae_h2e_pt(SaeCurveCtx *c, const char *pw, const char *ssid, char *hex_out) {
  uint8_t prk[64], v1[72], v2[72], out[97];
  hoisted_hmac(c->hmac_ctx, (const uint8_t *)ssid, strlen(ssid), (const uint8_t *)pw, strlen(pw), prk, c->md_len);
  static const char info1[] = "SAE Hash to Element u1 P1";
  static const char info2[] = "SAE Hash to Element u2 P2";
  hkdf_expand_hoisted(c->hmac_ctx, c->md_len, prk, info1, sizeof(info1) - 1, v1, c->expand_len);
  hkdf_expand_hoisted(c->hmac_ctx, c->md_len, prk, info2, sizeof(info2) - 1, v2, c->expand_len);
  sswu_map_point(c, v1, c->p1);
  sswu_map_point(c, v2, c->p2);
  if (!EC_POINT_add(c->group, c->pt, c->p1, c->p2, c->ctx)) abort();
  size_t olen = EC_POINT_point2oct(c->group, c->pt, POINT_CONVERSION_UNCOMPRESSED,
                                   out, 1 + 2 * c->coord_len, c->ctx);
  if (olen != 1 + 2 * c->coord_len) abort();
  if (hex_out) sha256_hex(out, olen, hex_out);
  return bytes_chk(out, olen);
}

int main(void) {
  uint8_t k16[16], k32[32], k64[64], m64[64], nc13[13], aad16[16], pt128[128], pl32[32];
  uint8_t p256_sk[32], p256_pk[65], p384_sk[48], p384_pk[97];
  mk_pat(k16, 16, 17); mk_pat(k32, 32, 29); mk_pat(k64, 64, 41); mk_pat(m64, 64, 53);
  mk_pat(nc13, 13, 67); mk_pat(aad16, 16, 79); mk_pat(pt128, 128, 89); mk_pat(pl32, 32, 101);
  unhex("c88f01f510d9ac3f70a292daa2316de544e9aab8afe84049c62a9c57862d1433", p256_sk, 32);
  unhex("04d12dfb5289c8d4f81208b70270398c342296970a0bccb74c736fc7554494bf6356fbf3ca366cc23e8157854c13c58d6aac23f046ada30f8353e74f33039872ab", p256_pk, 65);
  unhex("099f3c7034d4a2c699884d73a375a67f7624ef7c6b3c0f160647b67414dce655e35b538041e649ee3faef896783ab194", p384_sk, 48);
  unhex("04e558dbef53eecde3d3fccfc1aea08a89a987475d12fd950d83cfa41732bc509d0d1ac43a0336def96fda41d0774a3571dcfbec7aacf3196472169e838430367f66eebe3c6e70c416dd5f0c68759dd1fff83fa40142209dff5eaad96db9e6386c", p384_pk, 97);

  /* Uniformly hoist ALL OpenSSL 3 provider fetches, parameter binds, and key schedules once. */
  EVP_MAC *cmac_alg = EVP_MAC_fetch(NULL, "CMAC", NULL);
  EVP_MAC_CTX *cmac_ctx = EVP_MAC_CTX_new(cmac_alg);
  OSSL_PARAM cmac_params[] = {
    OSSL_PARAM_construct_utf8_string(OSSL_MAC_PARAM_CIPHER, "AES-128-CBC", 0),
    OSSL_PARAM_construct_end()
  };
  if (!cmac_ctx || !EVP_MAC_init(cmac_ctx, k16, 16, cmac_params)) abort();

  EVP_MAC *hmac_alg = EVP_MAC_fetch(NULL, "HMAC", NULL);
  EVP_MAC_CTX *hmac_ctx = EVP_MAC_CTX_new(hmac_alg);
  OSSL_PARAM hmac_params[] = {
    OSSL_PARAM_construct_utf8_string(OSSL_MAC_PARAM_DIGEST, "SHA384", 0),
    OSSL_PARAM_construct_end()
  };
  if (!hmac_ctx || !EVP_MAC_init(hmac_ctx, k64, 64, hmac_params)) abort();

  CcmHoisted ccm_h; ccm_hoisted_init(&ccm_h, k16);
  KwHoisted kw_h; kw_hoisted_init(&kw_h, k32);
  EcdhHoisted p256_h, p384_h;
  ecdh_hoisted_init(&p256_h, "prime256v1", p256_sk, 32, p256_pk, 65);
  ecdh_hoisted_init(&p384_h, "secp384r1", p384_sk, 48, p384_pk, 97);
  SaeCurveCtx g19_ctx, g20_ctx;
  sae_ctx_init(&g19_ctx, hmac_alg, "SHA256", NID_X9_62_prime256v1, 10, 32, 48, 32);
  sae_ctx_init(&g20_ctx, hmac_alg, "SHA384", NID_secp384r1, 12, 48, 72, 48);

  char h_cmac[65], h_ccm[65], h_kw[65], h_hmac[65], h_p256[65], h_p384[65], h_g19[65], h_g20[65];
  int64_t chk_cmac = do_cmac(cmac_ctx, m64, h_cmac);
  int64_t chk_ccm = do_ccm(&ccm_h, nc13, aad16, pt128, h_ccm);
  int64_t chk_kw = do_kw(&kw_h, pl32, h_kw);
  int64_t chk_hmac = do_hmac384(hmac_ctx, m64, h_hmac);
  int64_t chk_p256 = do_ecdh(&p256_h, h_p256);
  int64_t chk_p384 = do_ecdh(&p384_h, h_p384);
  int64_t chk_g19 = do_sae_h2e_pt(&g19_ctx, "thisisreallysecret", "byteme", h_g19);
  int64_t chk_g20 = do_sae_h2e_pt(&g20_ctx, "thisisreallysecret", "byteme", h_g20);

  double s[11];
  volatile int64_t sink = 0;
  /* Verify EVERY timed batch accumulator == iters * expected_chk fail-closed (catches hoisted-CTX drift!). */
  #define RUN_B(name, warm, iters, want_chk, expr) do { \
    { int64_t wacc = 0; for (int i = 0; i < (warm); i++) wacc += (expr); \
      if (wacc != (int64_t)(warm) * (want_chk)) { fprintf(stderr, "warmup chk drift\n"); abort(); } \
      sink += wacc; } \
    for (int b = 0; b < 11; b++) { \
      uint64_t t0 = now_ns(); int64_t acc = 0; \
      for (int i = 0; i < (iters); i++) acc += (expr); \
      uint64_t dt = now_ns() - t0; \
      if (acc != (int64_t)(iters) * (want_chk)) { fprintf(stderr, "timed batch chk drift\n"); abort(); } \
      sink += acc; \
      s[b] = (double)dt / (1000.0 * (double)(iters)); \
    } \
    name = median(s, 11); \
  } while (0)

  /* Exact identical warmup and batch sizes matching bench/alien_os/aliennet_wl_crypto_bench.aln */
  double us_cmac, us_ccm, us_kw, us_hmac, us_p256, us_p384, us_g19, us_g20;
  RUN_B(us_cmac, 100, 500, chk_cmac, do_cmac(cmac_ctx, m64, NULL));
  RUN_B(us_ccm, 50, 200, chk_ccm, do_ccm(&ccm_h, nc13, aad16, pt128, NULL));
  RUN_B(us_kw, 50, 100, chk_kw, do_kw(&kw_h, pl32, NULL));
  RUN_B(us_hmac, 100, 500, chk_hmac, do_hmac384(hmac_ctx, m64, NULL));
  RUN_B(us_p256, 10, 20, chk_p256, do_ecdh(&p256_h, NULL));
  RUN_B(us_p384, 5, 10, chk_p384, do_ecdh(&p384_h, NULL));
  RUN_B(us_g19, 10, 20, chk_g19, do_sae_h2e_pt(&g19_ctx, "thisisreallysecret", "byteme", NULL));
  RUN_B(us_g20, 5, 10, chk_g20, do_sae_h2e_pt(&g20_ctx, "thisisreallysecret", "byteme", NULL));
  (void)sink;
  ccm_hoisted_free(&ccm_h);
  kw_hoisted_free(&kw_h);
  ecdh_hoisted_free(&p256_h);
  ecdh_hoisted_free(&p384_h);
  sae_ctx_free(&g19_ctx);
  sae_ctx_free(&g20_ctx);
  EVP_MAC_CTX_free(hmac_ctx);
  EVP_MAC_free(hmac_alg);
  EVP_MAC_CTX_free(cmac_ctx);
  EVP_MAC_free(cmac_alg);

  printf("{\"openssl_runtime_version\":\"%s\","
         "\"aes128_cmac_64b_us\":%.2f,\"aes128_cmac_chk\":%lld,\"aes128_cmac_sha256\":\"%s\","
         "\"aes128_ccm_star_128b_us\":%.2f,\"aes128_ccm_star_chk\":%lld,\"aes128_ccm_star_sha256\":\"%s\","
         "\"aes256_kw_32b_us\":%.2f,\"aes256_kw_chk\":%lld,\"aes256_kw_sha256\":\"%s\","
         "\"hmac_sha384_64b_us\":%.2f,\"hmac_sha384_chk\":%lld,\"hmac_sha384_sha256\":\"%s\","
         "\"p256_ecdh_us\":%.2f,\"p256_ecdh_chk\":%lld,\"p256_ecdh_sha256\":\"%s\","
         "\"p384_ecdh_us\":%.2f,\"p384_ecdh_chk\":%lld,\"p384_ecdh_sha256\":\"%s\","
         "\"sae_h2e_pt_g19_us\":%.2f,\"sae_h2e_pt_g19_chk\":%lld,\"sae_h2e_pt_g19_sha256\":\"%s\","
         "\"sae_h2e_pt_g20_us\":%.2f,\"sae_h2e_pt_g20_chk\":%lld,\"sae_h2e_pt_g20_sha256\":\"%s\"}\n",
         OpenSSL_version(OPENSSL_VERSION_STRING),
         us_cmac, (long long)chk_cmac, h_cmac, us_ccm, (long long)chk_ccm, h_ccm,
         us_kw, (long long)chk_kw, h_kw, us_hmac, (long long)chk_hmac, h_hmac,
         us_p256, (long long)chk_p256, h_p256, us_p384, (long long)chk_p384, h_p384,
         us_g19, (long long)chk_g19, h_g19, us_g20, (long long)chk_g20, h_g20);
  return 0;
}
