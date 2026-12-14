/*
 * lib/crypto_cabi.h -- Zero-copy C99/C++ ABI for Alien `--lib` crypto static libraries
 *
 * Companion header for `lib/crypto_cabi.aln`.
 *
 * Build a static library:
 *   alien -O2 --lib --strict-types --strict-c-abi --file lib/crypto_cabi.aln \
 *         --out-obj alien_crypto.o
 *   ar rcs libalien_crypto.a alien_crypto.o
 *
 * Execution model:
 * - On x86-64 SysV (Linux/Android, both `--lib-tc=gs` and `--lib-tc=r15`) and AArch64
 *   (Linux, Android, Apple macOS/iOS), calls after `alien_lib_init()` execute a
 *   thread-context-free fast path with zero copying, zero heap allocation, and zero
 *   `%gs:` / `r15` / `x28` / `TPIDR_EL0` accesses.
 * - On Windows x64 (`x86-64-pc-windows-msvc`) and Wasm32 (`wasm32`), calls execute
 *   through the general export trampoline. Wasm32 additionally enforces live linear-memory
 *   bounds on every `(ptr, len)` / `(ptr, cap)` span, returning `-1` for any span that
 *   extends past `memory.size * 65536` (including non-zero pointers past linear memory
 *   when `len == 0` or `cap` exceeding remaining linear memory).
 * - Calling any entry point before `alien_lib_init()` (or while `alien_last_error()`
 *   is active) routes automatically through the slow path to perform lazy initialization
 *   or error clearing, then future calls run on the TC-free fast path.
 * - All 8 entry points are thread-safe once initialized (or concurrently during lazy
 *   initialization) provided callers supply disjoint per-thread output buffers.
 *
 * Return codes (signed int64_t):
 * - >= 0 : success; exact byte count written to `dst` / `out`
 *          (`src_len` for AEAD seal/open, `32` for SHA-256 and HMAC-SHA256).
 * - -1   : ALIEN_CRYPTO_ERR_ARG -- invalid argument: negative length, length > 1 GiB,
 *          NULL pointer for a required or non-empty buffer, invalid key/nonce/tag length,
 *          insufficient output capacity, 64-bit unsigned pointer wraparound, or forbidden
 *          buffer overlap. Zero bytes are written to `dst`, `tag_out`, or `out`.
 * - -2   : ALIEN_CRYPTO_ERR_AUTH -- constant-time authentication tag verification failed
 *          on `open`. `dst[0..src_len)` is wiped to zero via release stores + memory fence
 *          (dead-store-elimination immune) before returning.
 *
 * Note on Tier-1 sandboxes: invoking the underlying boxed Alien `!ffi` builtins inside a
 * Tier-1 sandbox raises a capability violation (`rt_sb_cap_err`), matching all other
 * `ffi-*` builtins.
 *
 * Validation and aliasing rules:
 * - Every length and capacity parameter is signed `int64_t` in `[0, ALIEN_CRYPTO_MAX_BUF]`.
 * - Required buffers (`key` for AEAD, `nonce`, `tag`/`tag_out`, `out` for SHA-256/HMAC)
 *   must be non-NULL.
 * - Possibly-empty buffers (`aad`, `src`, `dst`, `msg`, HMAC `key`) may be NULL only when
 *   their corresponding length or capacity is `0`.
 * - Exact in-place operation (`dst == src` for AEAD seal/open, `out == msg` for SHA-256
 *   and HMAC-SHA256) and contiguous `ct || tag` buffers (`dst = buf, dst_cap = N + 16,
 *   tag_out = buf + N`) are supported.
 * - Partial overlap between `dst[0..src_len)` and `src[0..src_len)`, any overlap between
 *   `dst[0..src_len)` and `key`/`nonce`/`aad`/`tag`/`tag_out`, any overlap between
 *   `tag_out[0..16)` and `src`/`key`/`nonce`/`aad`, partial overlap between `out[0..32)`
 *   and `msg[0..msg_len)`, and any overlap between HMAC `out[0..32)` and `key[0..key_len)`
 *   are rejected with `ALIEN_CRYPTO_ERR_ARG` (`-1`) before any write occurs.
 */

#ifndef ALIEN_CRYPTO_CABI_H
#define ALIEN_CRYPTO_CABI_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Status and error codes returned by all `alien_*` zero-copy crypto entry points. */
#define ALIEN_CRYPTO_ERR_ARG   ((int64_t)-1)
#define ALIEN_CRYPTO_ERR_AUTH  ((int64_t)-2)

/* Fixed algorithm lengths and maximum supported buffer length (1 GiB). */
#define ALIEN_CRYPTO_MAX_BUF         ((int64_t)1073741824LL)
#define ALIEN_CRYPTO_AES128_KEY_LEN  ((int64_t)16)
#define ALIEN_CRYPTO_AES256_KEY_LEN  ((int64_t)32)
#define ALIEN_CRYPTO_CHACHA_KEY_LEN  ((int64_t)32)
#define ALIEN_CRYPTO_NONCE_LEN       ((int64_t)12)
#define ALIEN_CRYPTO_TAG_LEN         ((int64_t)16)
#define ALIEN_CRYPTO_SHA256_LEN      ((int64_t)32)

/*
 * Standard Alien `--lib` lifecycle exports (unprefixed defaults).
 * When including a `--emit-header` generated header in the same translation unit:
 * - For an unprefixed `--emit-header` header (`ALIEN_FFI_EXPORTS_H`), this header
 *   automatically suppresses duplicate lifecycle and `void *`-typed export prototypes
 *   while still exposing all `ALIEN_CRYPTO_*` constants.
 * - For a `--lib-prefix <pfx>` generated header, define both
 *   `ALIEN_CRYPTO_NO_LIFECYCLE_DECLS` and `ALIEN_CRYPTO_NO_EXPORT_DECLS` before
 *   including this header alongside the generated header (or include this header alone
 *   with `ALIEN_CRYPTO_NO_LIFECYCLE_DECLS` for typed `uint8_t *` crypto prototypes).
 */
#if !defined(ALIEN_CRYPTO_NO_LIFECYCLE_DECLS) && !defined(ALIEN_FFI_EXPORTS_H)
uint32_t alien_abi_version(void);
int32_t alien_lib_init(void);
int32_t alien_lib_thread_detach(void);
int32_t alien_lib_shutdown(void);
const char *alien_last_error(void);
#endif

#if !defined(ALIEN_CRYPTO_NO_EXPORT_DECLS) && !defined(ALIEN_FFI_EXPORTS_H)

/*
 * AES-128-GCM authenticated encryption (NIST SP 800-38D).
 * Requires `key_len == 16`, `nonce_len == 12`, `tag_len == 16`, `dst_cap >= src_len`.
 * Writes `src_len` ciphertext bytes to `dst` and 16 tag bytes to `tag_out`.
 * Returns `src_len` on success, or `ALIEN_CRYPTO_ERR_ARG` (`-1`) on invalid input.
 */
int64_t alien_aes128_gcm_seal(
    const uint8_t *key, int64_t key_len,
    const uint8_t *nonce, int64_t nonce_len,
    const uint8_t *aad, int64_t aad_len,
    const uint8_t *src, int64_t src_len,
    uint8_t *dst, int64_t dst_cap,
    uint8_t *tag_out, int64_t tag_len);

/*
 * AES-128-GCM authenticated decryption (NIST SP 800-38D).
 * Requires `key_len == 16`, `nonce_len == 12`, `tag_len == 16`, `dst_cap >= src_len`.
 * On tag mismatch, zeroes `dst[0..src_len)` and returns `ALIEN_CRYPTO_ERR_AUTH` (`-2`).
 * Returns `src_len` on success, or `ALIEN_CRYPTO_ERR_ARG` (`-1`) on invalid input.
 */
int64_t alien_aes128_gcm_open(
    const uint8_t *key, int64_t key_len,
    const uint8_t *nonce, int64_t nonce_len,
    const uint8_t *aad, int64_t aad_len,
    const uint8_t *src, int64_t src_len,
    const uint8_t *tag, int64_t tag_len,
    uint8_t *dst, int64_t dst_cap);

/*
 * AES-256-GCM authenticated encryption (NIST SP 800-38D).
 * Requires `key_len == 32`, `nonce_len == 12`, `tag_len == 16`, `dst_cap >= src_len`.
 * Returns `src_len` on success, or `ALIEN_CRYPTO_ERR_ARG` (`-1`) on invalid input.
 */
int64_t alien_aes256_gcm_seal(
    const uint8_t *key, int64_t key_len,
    const uint8_t *nonce, int64_t nonce_len,
    const uint8_t *aad, int64_t aad_len,
    const uint8_t *src, int64_t src_len,
    uint8_t *dst, int64_t dst_cap,
    uint8_t *tag_out, int64_t tag_len);

/*
 * AES-256-GCM authenticated decryption (NIST SP 800-38D).
 * Requires `key_len == 32`, `nonce_len == 12`, `tag_len == 16`, `dst_cap >= src_len`.
 * On tag mismatch, zeroes `dst[0..src_len)` and returns `ALIEN_CRYPTO_ERR_AUTH` (`-2`).
 * Returns `src_len` on success, or `ALIEN_CRYPTO_ERR_ARG` (`-1`) on invalid input.
 */
int64_t alien_aes256_gcm_open(
    const uint8_t *key, int64_t key_len,
    const uint8_t *nonce, int64_t nonce_len,
    const uint8_t *aad, int64_t aad_len,
    const uint8_t *src, int64_t src_len,
    const uint8_t *tag, int64_t tag_len,
    uint8_t *dst, int64_t dst_cap);

/*
 * ChaCha20-Poly1305 authenticated encryption (RFC 8439).
 * Requires `key_len == 32`, `nonce_len == 12`, `tag_len == 16`, `dst_cap >= src_len`.
 * Returns `src_len` on success, or `ALIEN_CRYPTO_ERR_ARG` (`-1`) on invalid input.
 */
int64_t alien_chacha20_poly1305_seal(
    const uint8_t *key, int64_t key_len,
    const uint8_t *nonce, int64_t nonce_len,
    const uint8_t *aad, int64_t aad_len,
    const uint8_t *src, int64_t src_len,
    uint8_t *dst, int64_t dst_cap,
    uint8_t *tag_out, int64_t tag_len);

/*
 * ChaCha20-Poly1305 authenticated decryption (RFC 8439).
 * Requires `key_len == 32`, `nonce_len == 12`, `tag_len == 16`, `dst_cap >= src_len`.
 * On tag mismatch, zeroes `dst[0..src_len)` and returns `ALIEN_CRYPTO_ERR_AUTH` (`-2`).
 * Returns `src_len` on success, or `ALIEN_CRYPTO_ERR_ARG` (`-1`) on invalid input.
 */
int64_t alien_chacha20_poly1305_open(
    const uint8_t *key, int64_t key_len,
    const uint8_t *nonce, int64_t nonce_len,
    const uint8_t *aad, int64_t aad_len,
    const uint8_t *src, int64_t src_len,
    const uint8_t *tag, int64_t tag_len,
    uint8_t *dst, int64_t dst_cap);

/*
 * SHA-256 digest (FIPS 180-4).
 * Requires `out != NULL`, `out_cap >= 32`. Allows exact `out == msg`.
 * Writes 32 digest bytes to `out` and returns `32`, or `ALIEN_CRYPTO_ERR_ARG` (`-1`).
 */
int64_t alien_sha256(
    const uint8_t *msg, int64_t msg_len,
    uint8_t *out, int64_t out_cap);

/*
 * HMAC-SHA256 message authentication code (RFC 2104 / FIPS 198-1).
 * Requires `out != NULL`, `out_cap >= 32`. Allows exact `out == msg`; `out[0..32)` and `key` must be disjoint.
 * Writes 32 MAC bytes to `out` and returns `32`, or `ALIEN_CRYPTO_ERR_ARG` (`-1`).
 */
int64_t alien_hmac_sha256(
    const uint8_t *key, int64_t key_len,
    const uint8_t *msg, int64_t msg_len,
    uint8_t *out, int64_t out_cap);

#endif /* !ALIEN_CRYPTO_NO_EXPORT_DECLS && !ALIEN_FFI_EXPORTS_H */

#ifdef __cplusplus
}
#endif

#endif /* ALIEN_CRYPTO_CABI_H */
