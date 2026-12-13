# [Alien pure view (python) | 185 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Builtin table partition for the word builtins, consulted by xa-builtin-info-b, -fx and -st after their own
# entries: `(arity direct-rt-label closure-rt-label)`, or nil for any other name.
def xa_word_builtin_info(name):
    if al_equal(name, "bytes-u16-at"):
        return [2, "rt_b_bytes_u16_at", "rt_clo_bytes_u16_at"]
    elif al_equal(name, "bytes-u56-at"):
        return [2, "rt_b_bytes_u56_at", "rt_clo_bytes_u56_at"]
    elif al_equal(name, "bytes-u16be-at"):
        return [2, "rt_b_bytes_u16be_at", "rt_clo_bytes_u16be_at"]
    elif al_equal(name, "bytes-u32be-at"):
        return [2, "rt_b_bytes_u32be_at", "rt_clo_bytes_u32be_at"]
    elif al_equal(name, "fxmulhi"):
        return [2, "rt_b_fxmulhi", "rt_clo_fxmulhi"]
    elif al_equal(name, "strbuf-push-u16!"):
        return [2, "rt_b_strbuf_push_u16", "rt_clo_strbuf_push_u16"]
    elif al_equal(name, "strbuf-push-u32!"):
        return [2, "rt_b_strbuf_push_u32", "rt_clo_strbuf_push_u32"]
    elif al_equal(name, "strbuf-push-u56!"):
        return [2, "rt_b_strbuf_push_u56", "rt_clo_strbuf_push_u56"]
    elif al_equal(name, "strbuf-push-u64!"):
        return [2, "rt_b_strbuf_push_u64", "rt_clo_strbuf_push_u64"]
    elif al_equal(name, "bytes-f64-at"):
        return [2, "rt_b_bytes_f64_at", "rt_clo_bytes_f64_at"]
    elif al_equal(name, "bytes-f32-at"):
        return [2, "rt_b_bytes_f32_at", "rt_clo_bytes_f32_at"]
    elif al_equal(name, "bytes-f64be-at"):
        return [2, "rt_b_bytes_f64be_at", "rt_clo_bytes_f64be_at"]
    elif al_equal(name, "f64-vec-make"):
        return [2, "rt_b_f64_vec_make", "rt_clo_f64_vec_make"]
    elif al_equal(name, "vec-make"):
        return [2, "rt_b_vec_make", "rt_clo_vec_make"]
    elif al_equal(name, "bytes-ascii-upcase"):
        return [1, "rt_b_bytes_ascii_upcase", "rt_clo_bytes_ascii_upcase"]
    elif al_equal(name, "bytes-ascii-downcase"):
        return [1, "rt_b_bytes_ascii_downcase", "rt_clo_bytes_ascii_downcase"]
    elif al_equal(name, "bytes-xxh32"):
        return [4, "rt_b_bytes_xxh32", "rt_clo_bytes_xxh32"]
    elif al_equal(name, "bytes-xxh64"):
        return [4, "rt_b_bytes_xxh64", "rt_clo_bytes_xxh64"]
    elif al_equal(name, "bytes-xxh64-low"):
        return [4, "rt_b_bytes_xxh64_low", "rt_clo_bytes_xxh64_low"]
    elif al_equal(name, "strbuf-push-f64!"):
        return [2, "rt_b_strbuf_push_f64", "rt_clo_strbuf_push_f64"]
    elif al_equal(name, "strbuf-push-f32!"):
        return [2, "rt_b_strbuf_push_f32", "rt_clo_strbuf_push_f32"]
    elif al_equal(name, "bytes-aes128-ecb-block"):
        return [2, "rt_b_bytes_aes128_ecb_block", "rt_clo_bytes_aes128_ecb_block"]
    elif al_equal(name, "bytes-aes256-ecb-block"):
        return [2, "rt_b_bytes_aes256_ecb_block", "rt_clo_bytes_aes256_ecb_block"]
    elif al_equal(name, "bytes-aes128-ecb-decrypt-block"):
        return [2, "rt_b_bytes_aes128_ecb_decrypt_block", "rt_clo_bytes_aes128_ecb_decrypt_block"]
    elif al_equal(name, "bytes-aes256-ecb-decrypt-block"):
        return [2, "rt_b_bytes_aes256_ecb_decrypt_block", "rt_clo_bytes_aes256_ecb_decrypt_block"]
    elif al_equal(name, "bytes-aes128-cbc-mac"):
        return [3, "rt_b_bytes_aes128_cbc_mac", "rt_clo_bytes_aes128_cbc_mac"]
    elif al_equal(name, "bytes-aes128-ctr32be"):
        return [3, "rt_b_bytes_aes128_ctr32be", "rt_clo_bytes_aes128_ctr32be"]
    elif al_equal(name, "bytes-aes128-gcm-seal"):
        return [4, "rt_b_bytes_aes128_gcm_seal", "rt_clo_bytes_aes128_gcm_seal"]
    elif al_equal(name, "bytes-aes128-gcm-open"):
        return [4, "rt_b_bytes_aes128_gcm_open", "rt_clo_bytes_aes128_gcm_open"]
    elif al_equal(name, "bytes-aes256-gcm-seal"):
        return [4, "rt_b_bytes_aes256_gcm_seal", "rt_clo_bytes_aes256_gcm_seal"]
    elif al_equal(name, "bytes-aes256-gcm-open"):
        return [4, "rt_b_bytes_aes256_gcm_open", "rt_clo_bytes_aes256_gcm_open"]
    elif al_equal(name, "bytes-aes128-gcm-seal-iv"):
        return [4, "rt_b_bytes_aes128_gcm_seal_iv", "rt_clo_bytes_aes128_gcm_seal_iv"]
    elif al_equal(name, "bytes-aes128-gcm-open-iv"):
        return [4, "rt_b_bytes_aes128_gcm_open_iv", "rt_clo_bytes_aes128_gcm_open_iv"]
    elif al_equal(name, "bytes-aes256-gcm-seal-iv"):
        return [4, "rt_b_bytes_aes256_gcm_seal_iv", "rt_clo_bytes_aes256_gcm_seal_iv"]
    elif al_equal(name, "bytes-aes256-gcm-open-iv"):
        return [4, "rt_b_bytes_aes256_gcm_open_iv", "rt_clo_bytes_aes256_gcm_open_iv"]
    elif al_equal(name, "bytes-chacha20-poly1305-seal"):
        return [4, "rt_b_bytes_chacha20_poly1305_seal", "rt_clo_bytes_chacha20_poly1305_seal"]
    elif al_equal(name, "bytes-chacha20-poly1305-open"):
        return [4, "rt_b_bytes_chacha20_poly1305_open", "rt_clo_bytes_chacha20_poly1305_open"]
    elif al_equal(name, "bytes-aes256-gcm-siv-seal"):
        return [4, "rt_b_bytes_aes256_gcm_siv_seal", "rt_clo_bytes_aes256_gcm_siv_seal"]
    elif al_equal(name, "bytes-aes256-gcm-siv-open"):
        return [4, "rt_b_bytes_aes256_gcm_siv_open", "rt_clo_bytes_aes256_gcm_siv_open"]
    elif al_equal(name, "secret-slot-from-bytes"):
        return [1, "rt_b_secret_slot_from_bytes", "rt_clo_secret_slot_from_bytes"]
    elif al_equal(name, "secret-slot-from-ffi"):
        return [2, "rt_b_secret_slot_from_ffi", "rt_clo_secret_slot_from_ffi"]
    elif al_equal(name, "secret-slot-random"):
        return [1, "rt_b_secret_slot_random", "rt_clo_secret_slot_random"]
    elif al_equal(name, "secret-slot-len"):
        return [1, "rt_b_secret_slot_len", "rt_clo_secret_slot_len"]
    elif al_equal(name, "secret-slot-live-p"):
        return [1, "rt_b_secret_slot_live_p", "rt_clo_secret_slot_live_p"]
    elif al_equal(name, "secret-slot-slice"):
        return [3, "rt_b_secret_slot_slice", "rt_clo_secret_slot_slice"]
    elif al_equal(name, "secret-slot-concat"):
        return [2, "rt_b_secret_slot_concat", "rt_clo_secret_slot_concat"]
    elif al_equal(name, "secret-slot-wipe!"):
        return [1, "rt_b_secret_slot_wipe", "rt_clo_secret_slot_wipe"]
    elif al_equal(name, "secret-slot-aead-seal"):
        return [5, "rt_b_secret_slot_aead_seal", "rt_clo_secret_slot_aead_seal"]
    elif al_equal(name, "secret-slot-aead-open"):
        return [5, "rt_b_secret_slot_aead_open", "rt_clo_secret_slot_aead_open"]
    elif al_equal(name, "secret-slot-aead-seal-into"):
        return [7, "rt_b_secret_slot_aead_seal_into", "rt_clo_secret_slot_aead_seal_into"]
    elif al_equal(name, "secret-slot-aead-open-into"):
        return [7, "rt_b_secret_slot_aead_open_into", "rt_clo_secret_slot_aead_open_into"]
    elif al_equal(name, "secret-slot-tls13-seal"):
        return [5, "rt_b_secret_slot_tls13_seal", "rt_clo_secret_slot_tls13_seal"]
    elif al_equal(name, "secret-slot-tls13-open"):
        return [4, "rt_b_secret_slot_tls13_open", "rt_clo_secret_slot_tls13_open"]
    elif al_equal(name, "secret-slot-hmac-into"):
        return [3, "rt_b_secret_slot_hmac_into", "rt_clo_secret_slot_hmac_into"]
    elif al_equal(name, "secret-slot-hkdf-expand"):
        return [4, "rt_b_secret_slot_hkdf_expand", "rt_clo_secret_slot_hkdf_expand"]
    elif al_equal(name, "secret-slot-hkdf-iv12"):
        return [3, "rt_b_secret_slot_hkdf_iv12", "rt_clo_secret_slot_hkdf_iv12"]
    elif al_equal(name, "secret-slot-aes128-ecb"):
        return [2, "rt_b_secret_slot_aes128_ecb", "rt_clo_secret_slot_aes128_ecb"]
    elif al_equal(name, "secret-slot-ct-eq"):
        return [2, "rt_b_secret_slot_ct_eq", "rt_clo_secret_slot_ct_eq"]
    elif al_equal(name, "bytes-keccak-f1600"):
        return [1, "rt_b_bytes_keccak_f1600", "rt_clo_bytes_keccak_f1600"]
    elif al_equal(name, "bytes-sha512"):
        return [1, "rt_b_bytes_sha512", "rt_clo_bytes_sha512"]
    elif al_equal(name, "bytes-sha384"):
        return [1, "rt_b_bytes_sha384", "rt_clo_bytes_sha384"]
    elif al_equal(name, "bytes-sha1"):
        return [1, "rt_b_bytes_sha1", "rt_clo_bytes_sha1"]
    elif al_equal(name, "bytes-hmac-sha1"):
        return [2, "rt_b_bytes_hmac_sha1", "rt_clo_bytes_hmac_sha1"]
    elif al_equal(name, "bytes-hmac-sha256-init"):
        return [1, "rt_b_bytes_hmac_sha256_init", "rt_clo_bytes_hmac_sha256_init"]
    elif al_equal(name, "bytes-hmac-sha256-mac"):
        return [2, "rt_b_bytes_hmac_sha256_mac", "rt_clo_bytes_hmac_sha256_mac"]
    elif al_equal(name, "bytes-sha256-midstate"):
        return [1, "rt_b_bytes_sha256_midstate", "rt_clo_bytes_sha256_midstate"]
    elif al_equal(name, "bytes-sha256-from-midstate"):
        return [5, "rt_b_bytes_sha256_from_midstate", "rt_clo_bytes_sha256_from_midstate"]
    elif al_equal(name, "bytes-sha256-slice"):
        return [4, "rt_b_bytes_sha256_slice", "rt_clo_bytes_sha256_slice"]
    elif al_equal(name, "bytes-blake2b"):
        return [3, "rt_b_bytes_blake2b", "rt_clo_bytes_blake2b"]
    elif al_equal(name, "bytes-blake2b-param"):
        return [5, "rt_b_bytes_blake2b_param", "rt_clo_bytes_blake2b_param"]
    elif al_equal(name, "bytes-modexp-ct"):
        return [3, "rt_b_bytes_modexp_ct", "rt_clo_bytes_modexp_ct"]
    elif al_equal(name, "bytes-keccak-absorb"):
        return [3, "rt_b_bytes_keccak_absorb", "rt_clo_bytes_keccak_absorb"]
    elif al_equal(name, "bytes-keccak-sponge"):
        return [4, "rt_b_bytes_keccak_sponge", "rt_clo_bytes_keccak_sponge"]
    elif al_equal(name, "bytes-keccak-f1600-4x"):
        return [1, "rt_b_bytes_keccak_f1600_4x", "rt_clo_bytes_keccak_f1600_4x"]
    elif al_equal(name, "bytes-keccak-xof4x"):
        return [4, "rt_b_bytes_keccak_xof4x", "rt_clo_bytes_keccak_xof4x"]
    elif al_equal(name, "f64->bits"):
        return [1, "rt_b_f64_to_bits", "rt_clo_f64_to_bits"]
    elif al_equal(name, "bits->f64"):
        return [1, "rt_b_bits_to_f64", "rt_clo_bits_to_f64"]
    elif al_equal(name, "f16-bits->f32"):
        return [1, "rt_b_f16_bits_to_f32", "rt_clo_f16_bits_to_f32"]
    elif al_equal(name, "f32->f16-bits"):
        return [1, "rt_b_f32_to_f16_bits", "rt_clo_f32_to_f16_bits"]
    elif al_equal(name, "i64-popcnt"):
        return [1, "rt_b_i64_popcnt", "rt_clo_i64_popcnt"]
    elif al_equal(name, "i64-ctz"):
        return [1, "rt_b_i64_ctz", "rt_clo_i64_ctz"]
    elif al_equal(name, "i64-clz"):
        return [1, "rt_b_i64_clz", "rt_clo_i64_clz"]
    elif al_equal(name, "crc32-ieee-str"):
        return [4, "rt_b_crc32_ieee_str", "rt_clo_crc32_ieee_str"]
    elif al_equal(name, "crc32-ieee-u8-vec"):
        return [4, "rt_b_crc32_ieee_u8_vec", "rt_clo_crc32_ieee_u8_vec"]
    elif al_equal(name, "adler32-update"):
        return [4, "rt_b_adler32_update", "rt_clo_adler32_update"]
    elif al_equal(name, "adler32-combine"):
        return [3, "rt_b_adler32_combine", "rt_clo_adler32_combine"]
    elif al_equal(name, "u64"):
        return [1, "rt_b_u64", "rt_clo_u64"]
    elif al_equal(name, "u64->i64"):
        return [1, "rt_b_u64_to_i64", "rt_clo_u64_to_i64"]
    elif al_equal(name, "u64-not"):
        return [1, "rt_b_u64_not", "rt_clo_u64_not"]
    elif al_equal(name, "u64-bswap"):
        return [1, "rt_b_u64_bswap", "rt_clo_u64_bswap"]
    elif al_equal(name, "u64+"):
        return [2, "rt_b_u64_add", "rt_clo_u64_add"]
    elif al_equal(name, "u64-"):
        return [2, "rt_b_u64_sub", "rt_clo_u64_sub"]
    elif al_equal(name, "u64*"):
        return [2, "rt_b_u64_mul", "rt_clo_u64_mul"]
    elif al_equal(name, "u64-mulhi"):
        return [2, "rt_b_u64_mulhi", "rt_clo_u64_mulhi"]
    elif al_equal(name, "u64-div"):
        return [2, "rt_b_u64_div", "rt_clo_u64_div"]
    elif al_equal(name, "u64-rem"):
        return [2, "rt_b_u64_rem", "rt_clo_u64_rem"]
    elif al_equal(name, "u64-add-carry"):
        return [2, "rt_b_u64_add_carry", "rt_clo_u64_add_carry"]
    elif al_equal(name, "u64-sub-borrow"):
        return [2, "rt_b_u64_sub_borrow", "rt_clo_u64_sub_borrow"]
    elif al_equal(name, "u64-and"):
        return [2, "rt_b_u64_and", "rt_clo_u64_and"]
    elif al_equal(name, "u64-or"):
        return [2, "rt_b_u64_or", "rt_clo_u64_or"]
    elif al_equal(name, "u64-xor"):
        return [2, "rt_b_u64_xor", "rt_clo_u64_xor"]
    elif al_equal(name, "u64-shl"):
        return [2, "rt_b_u64_shl", "rt_clo_u64_shl"]
    elif al_equal(name, "u64-shr"):
        return [2, "rt_b_u64_shr", "rt_clo_u64_shr"]
    elif al_equal(name, "u64-sar"):
        return [2, "rt_b_u64_sar", "rt_clo_u64_sar"]
    elif al_equal(name, "u64-rotl"):
        return [2, "rt_b_u64_rotl", "rt_clo_u64_rotl"]
    elif al_equal(name, "u64-rotr"):
        return [2, "rt_b_u64_rotr", "rt_clo_u64_rotr"]
    elif al_equal(name, "u64="):
        return [2, "rt_b_u64_eq", "rt_clo_u64_eq"]
    elif al_equal(name, "u64<"):
        return [2, "rt_b_u64_lt", "rt_clo_u64_lt"]
    elif al_equal(name, "u64<="):
        return [2, "rt_b_u64_le", "rt_clo_u64_le"]
    elif al_equal(name, "u64>"):
        return [2, "rt_b_u64_gt", "rt_clo_u64_gt"]
    elif al_equal(name, "u64>="):
        return [2, "rt_b_u64_ge", "rt_clo_u64_ge"]
    else:
        return None

# The strbuf integer appends: two arguments, builder first, returning the builder (an affine update for FBIP).
def xa_word_push_p(hn):
    return xa_str_in(hn, "strbuf-push-u16!", "strbuf-push-u32!", "strbuf-push-u56!", "strbuf-push-u64!")

# The strbuf float appends, shaped like the integer ones: the 8 IEEE-754 bytes of a number as f64, or the 4 of its
# single rounding.
def xa_word_pushf_p(hn):
    return xa_str_in(hn, "strbuf-push-f64!", "strbuf-push-f32!")

# Pure two-argument word builtins (the existing `bytes-u32-at` included) that never allocate and always return a
# fixnum (static type `i64`).
def xa_word_pure2_p(hn):
    return xa_str_in(
        hn,
        "bytes-u16-at",
        "bytes-u32-at",
        "bytes-u56-at",
        "bytes-u16be-at",
        "bytes-u32be-at",
        "fxmulhi",
        "u8-vec-u16-at",
        "u8-vec-u32-at",
        "u8-vec-u56-at"
    )

# The float string loads: little-endian f64, little-endian f32 widened to f64 and big-endian f64.
def xa_word_f64load_p(hn):
    return xa_str_in(hn, "bytes-f64-at", "bytes-f32-at", "bytes-f64be-at")

# The ASCII case maps, each returning its argument itself when no byte changes.
def xa_word_case_p(hn):
    return xa_str_in(hn, "bytes-ascii-upcase", "bytes-ascii-downcase")

# The range hashes `(s start end seed)`: XXH32, the exact XXH64 and the low 32 bits of the XXH64.
def xa_word_xxh_p(hn):
    return xa_str_in(hn, "bytes-xxh32", "bytes-xxh64", "bytes-xxh64-low")

# The 4-argument AEAD seal/open builtins `(key nonce aad data)`.
def xa_word_aead4_p(hn):
    return xa_str_in(
        hn,
        "bytes-aes128-gcm-seal",
        "bytes-aes128-gcm-open",
        "bytes-aes256-gcm-seal",
        "bytes-aes256-gcm-open",
        "bytes-aes128-gcm-seal-iv",
        "bytes-aes128-gcm-open-iv",
        "bytes-aes256-gcm-seal-iv",
        "bytes-aes256-gcm-open-iv",
        "bytes-chacha20-poly1305-seal",
        "bytes-chacha20-poly1305-open",
        "bytes-aes256-gcm-siv-seal",
        "bytes-aes256-gcm-siv-open"
    )

# The Keccak builtins `(bytes-keccak-f1600 st)`, `(bytes-keccak-absorb msg rate ds)`,
# `(bytes-keccak-sponge msg rate ds outlen)` and the 4-way `(bytes-keccak-f1600-4x st4)` and
# `(bytes-keccak-xof4x msgs rate ds outlen)`, keyed by their exact arity.
def xa_word_keccak_p(hn, argc):
    if al_equal(hn, "bytes-keccak-f1600"):
        return al_equal(argc, 1)
    elif al_equal(hn, "bytes-keccak-absorb"):
        return al_equal(argc, 3)
    elif al_equal(hn, "bytes-keccak-sponge"):
        return al_equal(argc, 4)
    elif al_equal(hn, "bytes-keccak-f1600-4x"):
        return al_equal(argc, 1)
    elif al_equal(hn, "bytes-keccak-xof4x"):
        return al_equal(argc, 4)
    else:
        return None

# The one-argument SHA-2 builtins `(bytes-sha512 s)` and `(bytes-sha384 s)`.
def xa_word_sha512_p(hn):
    return xa_str_in(hn, "bytes-sha512", "bytes-sha384")

# The RFC 7693 BLAKE2b builtins `(bytes-blake2b data out-len key)` and `(bytes-blake2b-param data out-len key salt personal)`.
def xa_word_blake2b_p(hn, argc):
    if al_equal(hn, "bytes-blake2b"):
        return al_equal(argc, 3)
    elif al_equal(hn, "bytes-blake2b-param"):
        return al_equal(argc, 5)
    else:
        return None

# The FIPS 180-4 SHA-1 and RFC 2104 HMAC-SHA1 builtins `(bytes-sha1 data)` and `(bytes-hmac-sha1 key msg)`.
def xa_word_sha1_p(hn, argc):
    if al_equal(hn, "bytes-sha1"):
        return al_equal(argc, 1)
    elif al_equal(hn, "bytes-hmac-sha1"):
        return al_equal(argc, 2)
    else:
        return None

# The keyed HMAC-SHA256 and SHA-256 midstate/slice builtins `(bytes-hmac-sha256-init key)`, `(bytes-hmac-sha256-mac state64 msg)`,
# `(bytes-sha256-midstate blk)`, `(bytes-sha256-from-midstate st32 hdr msg prefix-bytes out-len)`, and `(bytes-sha256-slice hdr data off len)`.
def xa_word_hmac_keyed_p(hn, argc):
    if al_equal(hn, "bytes-hmac-sha256-init"):
        return al_equal(argc, 1)
    elif al_equal(hn, "bytes-hmac-sha256-mac"):
        return al_equal(argc, 2)
    elif al_equal(hn, "bytes-sha256-midstate"):
        return al_equal(argc, 1)
    elif al_equal(hn, "bytes-sha256-from-midstate"):
        return al_equal(argc, 5)
    elif al_equal(hn, "bytes-sha256-slice"):
        return al_equal(argc, 4)
    else:
        return None

# The constant-time Montgomery modular exponentiation builtin `(bytes-modexp-ct base exp mod)`.
def xa_word_modexp_p(hn, argc):
    return (al_equal(hn, "bytes-modexp-ct") and al_equal(argc, 3))

# Static return type of a wave-2 or wave-3 builtin call (0 when unknown): f64 for the float loads, an f64-vec for
# f64-vec-make, a vec for vec-make, a string for the ASCII case maps and AEAD seals/ECB, a fixnum for XXH32 and the
# XXH64 low word, an int for XXH64, and for the IEEE-754 bit casts an int (`f64->bits`, a BigInt from 2^60 up) or an
# f64 (`bits->f64`).
def xa_word_ret_type(hn, argc):
    if (al_equal(argc, 2) and al_truthy(xa_word_f64load_p(hn))):
        return "f64"
    elif (al_equal(argc, 2) and al_equal(hn, "f64-vec-make")):
        return "f64-vec"
    elif (al_equal(argc, 2) and al_equal(hn, "vec-make")):
        return "vec"
    elif (al_equal(argc, 2) and
        al_truthy(xa_str_in(
            hn,
            "bytes-aes128-ecb-block",
            "bytes-aes256-ecb-block",
            "bytes-aes128-ecb-decrypt-block",
            "bytes-aes256-ecb-decrypt-block"
        ))):
        return "str"
    elif (al_equal(argc, 3) and al_truthy(xa_str_in(hn, "bytes-aes128-cbc-mac", "bytes-aes128-ctr32be"))):
        return "str"
    elif (al_equal(argc, 1) and al_truthy(xa_word_case_p(hn))):
        return "str"
    elif (al_equal(argc, 4) and al_truthy(xa_word_xxh_p(hn))):
        if al_equal(hn, "bytes-xxh64"):
            return "int"
        else:
            return 1
    elif (al_equal(argc, 4) and
        al_truthy(xa_str_in(
            hn,
            "bytes-aes128-gcm-seal",
            "bytes-aes256-gcm-seal",
            "bytes-aes128-gcm-seal-iv",
            "bytes-aes256-gcm-seal-iv",
            "bytes-chacha20-poly1305-seal",
            "bytes-aes256-gcm-siv-seal"
        ))):
        return "str"
    elif (al_equal(argc, 1) and
        al_truthy(xa_str_in(hn, "secret-slot-from-bytes", "secret-slot-random", "secret-slot-len"))):
        return 1
    elif (al_equal(argc, 2) and al_truthy(xa_str_in(hn, "secret-slot-concat", "secret-slot-from-ffi"))):
        return 1
    elif (al_equal(argc, 3) and al_equal(hn, "secret-slot-slice")):
        return 1
    elif (al_equal(argc, 5) and
        al_truthy(xa_str_in(hn, "secret-slot-aead-seal", "secret-slot-tls13-seal"))):
        return "str"
    elif (al_equal(argc, 7) and al_equal(hn, "secret-slot-aead-seal-into")):
        return "u8-vec"
    elif (al_equal(argc, 7) and al_equal(hn, "secret-slot-aead-open-into")):
        return "opt:u8-vec"
    elif (al_equal(argc, 7) and al_equal(hn, "i32-vec-argon2-fill-block")):
        return "i32-vec"
    elif (al_equal(argc, 6) and al_equal(hn, "i32-vec-vp8l-xform")):
        return "i32-vec"
    elif (al_equal(argc, 5) and al_equal(hn, "i32-vec-jpeg-idct8x8")):
        return "i32-vec"
    elif (al_equal(argc, 7) and al_equal(hn, "i64-vec-jpeg-fdct8x8")):
        return "i64-vec"
    elif (al_equal(argc, 3) and al_equal(hn, "secret-slot-hmac-into")):
        return 1
    elif (al_equal(argc, 4) and al_equal(hn, "secret-slot-hkdf-expand")):
        return 1
    elif (al_equal(argc, 3) and al_equal(hn, "secret-slot-hkdf-iv12")):
        return "str"
    elif (al_equal(argc, 2) and al_equal(hn, "secret-slot-aes128-ecb")):
        return "str"
    elif (al_equal(argc, 1) and al_equal(hn, "f64->bits")):
        return "int"
    elif (al_equal(argc, 1) and al_truthy(xa_str_in(hn, "bits->f64", "f16-bits->f32"))):
        return "f64"
    elif (al_equal(argc, 1) and al_equal(hn, "f32->f16-bits")):
        return 1
    elif (al_equal(argc, 3) and al_truthy(xa_str_in(hn, "f64-fma", "f32-fma"))):
        return "f64"
    elif al_truthy(xa_word_keccak_p(hn, argc)):
        return "str"
    elif (al_equal(argc, 1) and al_truthy(xa_word_sha512_p(hn))):
        return "str"
    elif al_truthy(xa_word_blake2b_p(hn, argc)):
        return "str"
    elif al_truthy(xa_word_sha1_p(hn, argc)):
        return "str"
    elif al_truthy(xa_word_hmac_keyed_p(hn, argc)):
        return "str"
    elif al_truthy(xa_word_modexp_p(hn, argc)):
        return "str"
    elif (al_equal(argc, 4) and al_truthy(xa_str_in(hn, "i64-vec-ntt", "i64-vec-pqmul", "i64-vec-ecc"))):
        return "i64-vec"
    elif ((al_equal(argc, 4) and
            al_truthy(xa_str_in(hn, "crc32-ieee-str", "crc32-ieee-u8-vec", "adler32-update"))) or
        (al_equal(argc, 3) and al_equal(hn, "adler32-combine"))):
        return 1
    elif (al_equal(argc, 1) and al_truthy(xa_str_in(hn, "u64", "u64->i64", "u64-not", "u64-bswap"))):
        return "int"
    elif (al_equal(argc, 2) and
        al_truthy(xa_str_in(
            hn,
            "u64+",
            "u64-",
            "u64*",
            "u64-mulhi",
            "u64-div",
            "u64-rem",
            "u64-and",
            "u64-or",
            "u64-xor",
            "u64-shl",
            "u64-shr",
            "u64-sar",
            "u64-rotl",
            "u64-rotr"
        ))):
        return "int"
    elif (al_equal(argc, 2) and al_truthy(xa_str_in(hn, "u64-add-carry", "u64-sub-borrow"))):
        return 1
    elif (al_equal(argc, 2) and al_truthy(xa_str_in(hn, "u64=", "u64<", "u64<=", "u64>", "u64>="))):
        return "bool"
    else:
        return 0

# Static argument type of a wave-2 or wave-3 builtin call (0 = any): the loads take a string and an integer
# offset, f64-vec-make an integer count and any number, vec-make an integer count and any fill, the ASCII case maps
# and AEAD builtins take strings, the range hashes a string, two fixnum bounds and an exact integer seed, and
# `bits->f64` an exact integer (`f64->bits` is typed with the other unary f64 builtins in xa_comp_types.aln).
def xa_word_arg_type(hn, argc, idx):
    if (al_equal(argc, 2) and al_truthy(xa_word_f64load_p(hn))):
        if al_equal(idx, 0):
            return "str"
        else:
            return 1
    elif (al_equal(argc, 2) and al_truthy(xa_str_in(hn, "f64-vec-make", "vec-make"))):
        if al_equal(idx, 0):
            return 1
        else:
            return 0
    elif (al_equal(argc, 2) and
        al_truthy(xa_str_in(
            hn,
            "bytes-aes128-ecb-block",
            "bytes-aes256-ecb-block",
            "bytes-aes128-ecb-decrypt-block",
            "bytes-aes256-ecb-decrypt-block"
        ))):
        return "str"
    elif (al_equal(argc, 3) and al_truthy(xa_str_in(hn, "bytes-aes128-cbc-mac", "bytes-aes128-ctr32be"))):
        return "str"
    elif (al_equal(argc, 1) and al_truthy(xa_word_case_p(hn))):
        return "str"
    elif (al_equal(argc, 4) and al_truthy(xa_word_xxh_p(hn))):
        if al_equal(idx, 0):
            return "str"
        elif al_equal(idx, 3):
            return "int"
        else:
            return 1
    elif (al_equal(argc, 4) and al_truthy(xa_word_aead4_p(hn))):
        return "str"
    elif (al_equal(argc, 1) and al_equal(hn, "secret-slot-from-bytes")):
        return "str"
    elif (al_equal(argc, 2) and al_equal(hn, "secret-slot-from-ffi")):
        return "int"
    elif (al_equal(argc, 1) and
        al_truthy(xa_str_in(hn, "secret-slot-random", "secret-slot-len", "secret-slot-live-p", "secret-slot-wipe!"))):
        return 1
    elif (al_equal(argc, 2) and al_equal(hn, "secret-slot-concat")):
        return 1
    elif (al_equal(argc, 3) and al_equal(hn, "secret-slot-slice")):
        return 1
    elif (al_equal(argc, 5) and
        al_truthy(xa_str_in(hn, "secret-slot-aead-seal", "secret-slot-aead-open"))):
        if (idx < 2):
            return 1
        else:
            return "str"
    elif (al_equal(argc, 5) and al_equal(hn, "secret-slot-tls13-seal")):
        if (idx < 4):
            return 1
        else:
            return "str"
    elif (al_equal(argc, 4) and al_equal(hn, "secret-slot-tls13-open")):
        if (idx < 3):
            return 1
        else:
            return "str"
    elif (al_equal(argc, 7) and
        al_truthy(xa_str_in(hn, "secret-slot-aead-seal-into", "secret-slot-aead-open-into"))):
        if (al_equal(idx, 0) or al_equal(idx, 5)):
            return "u8-vec"
        elif (al_equal(idx, 3) or al_equal(idx, 4)):
            return "str"
        else:
            return 1
    elif (al_equal(argc, 7) and al_equal(hn, "i32-vec-argon2-fill-block")):
        if al_equal(idx, 0):
            return "i32-vec"
        elif (al_equal(idx, 2) or al_equal(idx, 4)):
            return 0
        else:
            return 1
    elif (al_equal(argc, 6) and al_equal(hn, "i32-vec-vp8l-xform")):
        if (al_equal(idx, 1) or al_equal(idx, 3)):
            return "i32-vec"
        else:
            return 1
    elif (al_equal(argc, 5) and al_equal(hn, "i32-vec-jpeg-idct8x8")):
        if al_equal(idx, 0):
            return "i32-vec"
        elif al_equal(idx, 3):
            return "i64-vec"
        else:
            return 1
    elif (al_equal(argc, 7) and al_equal(hn, "i64-vec-jpeg-fdct8x8")):
        if (al_equal(idx, 0) or al_equal(idx, 5)):
            return "i64-vec"
        elif al_equal(idx, 2):
            return "u8-vec"
        else:
            return 1
    elif (al_equal(argc, 3) and
        al_truthy(xa_str_in(hn, "secret-slot-hmac-into", "secret-slot-hkdf-iv12"))):
        if (idx < 2):
            return 1
        else:
            return "str"
    elif (al_equal(argc, 4) and al_equal(hn, "secret-slot-hkdf-expand")):
        if al_equal(idx, 2):
            return "str"
        else:
            return 1
    elif (al_equal(argc, 2) and al_equal(hn, "secret-slot-aes128-ecb")):
        if al_equal(idx, 0):
            return 1
        else:
            return "str"
    elif (al_equal(argc, 2) and al_equal(hn, "secret-slot-ct-eq")):
        return 1
    elif (al_equal(argc, 1) and al_truthy(xa_str_in(hn, "bits->f64", "f16-bits->f32"))):
        return "int"
    elif al_truthy(xa_word_keccak_p(hn, argc)):
        if al_equal(idx, 0):
            return "str"
        else:
            return 1
    elif (al_equal(argc, 1) and al_truthy(xa_word_sha512_p(hn))):
        return "str"
    elif al_truthy(xa_word_blake2b_p(hn, argc)):
        if al_equal(idx, 1):
            return 1
        else:
            return "str"
    elif al_truthy(xa_word_sha1_p(hn, argc)):
        return "str"
    elif al_truthy(xa_word_hmac_keyed_p(hn, argc)):
        if ((al_equal(hn, "bytes-sha256-from-midstate") and (idx >= 3)) or
            (al_equal(hn, "bytes-sha256-slice") and (idx >= 2))):
            return 1
        else:
            return "str"
    elif al_truthy(xa_word_modexp_p(hn, argc)):
        return "str"
    elif (al_equal(argc, 4) and al_equal(hn, "i64-vec-ntt")):
        if al_equal(idx, 0):
            return "i64-vec"
        else:
            return 1
    elif (al_equal(argc, 4) and al_equal(hn, "i64-vec-pqmul")):
        if (idx < 3):
            return "i64-vec"
        else:
            return 1
    elif (al_equal(argc, 4) and al_equal(hn, "i64-vec-ecc")):
        if al_equal(idx, 0):
            return "i64-vec"
        elif al_equal(idx, 1):
            return "str"
        else:
            return 1
    elif (al_equal(argc, 4) and al_equal(hn, "crc32-ieee-str")):
        if al_equal(idx, 1):
            return "str"
        else:
            return 1
    elif (al_equal(argc, 4) and al_equal(hn, "crc32-ieee-u8-vec")):
        if al_equal(idx, 1):
            return "u8-vec"
        else:
            return 1
    elif (al_equal(argc, 4) and al_equal(hn, "adler32-update")):
        if al_equal(idx, 1):
            return 0
        else:
            return 1
    elif (al_equal(argc, 3) and al_equal(hn, "adler32-combine")):
        return 1
    elif (al_equal(argc, 1) and al_truthy(xa_str_in(hn, "u64", "u64->i64", "u64-not", "u64-bswap"))):
        return "int"
    elif (al_equal(argc, 2) and
        al_truthy(xa_str_in(
            hn,
            "u64+",
            "u64-",
            "u64*",
            "u64-mulhi",
            "u64-div",
            "u64-rem",
            "u64-add-carry",
            "u64-sub-borrow",
            "u64-and",
            "u64-or",
            "u64-xor",
            "u64-shl",
            "u64-shr",
            "u64-sar",
            "u64-rotl",
            "u64-rotr",
            "u64=",
            "u64<",
            "u64<=",
            "u64>",
            "u64>="
        ))):
        return "int"
    else:
        return 0

# Runtime labels of the float string loads: each returns a boxed f64 that the inline lowering keeps unboxed.
def xa_word_rt_f64_p(rtn):
    return xa_str_in(rtn, "rt_b_bytes_f64_at", "rt_b_bytes_f32_at", "rt_b_bytes_f64be_at")

# Runtime labels of the 64-bit bit-manipulation builtins (`i64-popcnt`, `i64-ctz`, `i64-clz`).
def xa_word_rt_bitop_p(rtn):
    return xa_str_in(rtn, "rt_b_i64_popcnt", "rt_b_i64_ctz", "rt_b_i64_clz")

# AIR-L opcode for a 64-bit bit-manipulation runtime label, or nil.
def xa_word_bitop_lop(rtn):
    if al_equal(rtn, "rt_b_i64_popcnt"):
        return "l.popcnt"
    elif al_equal(rtn, "rt_b_i64_ctz"):
        return "l.ctz"
    elif al_equal(rtn, "rt_b_i64_clz"):
        return "l.clz"
    else:
        return None

# Runtime labels of the IEEE-754 bit casts: `rt_b_f64_to_bits` (an exact integer) and `rt_b_bits_to_f64` (an f64).
def xa_word_rt_bits_p(rtn):
    return xa_str_in(rtn, "rt_b_f64_to_bits", "rt_b_bits_to_f64")

# Proven result kind of a wave-2 or wave-3 runtime label for the AIR-H facts and the H-to-L kind map, or nil
# (XXH32 and the XXH64 low word always return a fixnum or raise; `rt_b_bits_to_f64` an f64 or raises; a builder
# routine returns a builder or raises).
def xa_word_rt_kind(rtn):
    if (al_truthy(xa_word_rt_f64_p(rtn)) or al_equal(rtn, "rt_b_bits_to_f64")):
        return "f64"
    elif al_equal(rtn, "rt_b_f64_vec_make"):
        return "f64-vec"
    elif (al_equal(rtn, "rt_b_vec_make") or al_equal(rtn, "rt_b_list_to_vec")):
        return "vec"
    elif al_truthy(xa_str_in(
        rtn,
        "rt_b_bytes_ascii_upcase",
        "rt_b_bytes_ascii_downcase",
        "rt_b_bytes_aes128_ecb_block",
        "rt_b_bytes_aes256_ecb_block",
        "rt_b_bytes_aes128_ecb_decrypt_block",
        "rt_b_bytes_aes256_ecb_decrypt_block",
        "rt_b_bytes_aes128_cbc_mac",
        "rt_b_bytes_aes128_ctr32be",
        "rt_b_bytes_aes128_gcm_seal",
        "rt_b_bytes_aes256_gcm_seal",
        "rt_b_bytes_aes128_gcm_seal_iv",
        "rt_b_bytes_aes256_gcm_seal_iv",
        "rt_b_bytes_chacha20_poly1305_seal",
        "rt_b_bytes_aes256_gcm_siv_seal",
        "rt_b_secret_slot_aead_seal",
        "rt_b_secret_slot_tls13_seal",
        "rt_b_secret_slot_aes128_ecb",
        "rt_b_secret_slot_hkdf_iv12",
        "rt_b_strbuf_to_str",
        "rt_fbip_strbuf_to_str",
        "rt_b_bytes_keccak_f1600",
        "rt_b_bytes_keccak_absorb",
        "rt_b_bytes_keccak_sponge",
        "rt_b_bytes_sha512",
        "rt_b_bytes_sha384",
        "rt_b_bytes_sha1",
        "rt_b_bytes_hmac_sha1",
        "rt_b_bytes_hmac_sha256_init",
        "rt_b_bytes_hmac_sha256_mac",
        "rt_b_bytes_sha256_midstate",
        "rt_b_bytes_sha256_from_midstate",
        "rt_b_bytes_sha256_slice",
        "rt_b_bytes_blake2b",
        "rt_b_bytes_blake2b_param",
        "rt_b_bytes_modexp_ct",
        "rt_b_bytes_keccak_f1600_4x",
        "rt_b_bytes_keccak_xof4x"
    )):
        return "string"
    elif (al_truthy(xa_word_rt_bitop_p(rtn)) or
        al_truthy(xa_str_in(
            rtn,
            "rt_b_bytes_xxh32",
            "rt_b_bytes_xxh64_low",
            "rt_b_crc32_ieee_str",
            "rt_b_crc32_ieee_u8_vec",
            "rt_b_adler32_update",
            "rt_b_adler32_combine",
            "rt_b_secret_slot_from_bytes",
            "rt_b_secret_slot_from_ffi",
            "rt_b_secret_slot_random",
            "rt_b_secret_slot_len",
            "rt_b_secret_slot_slice",
            "rt_b_secret_slot_concat",
            "rt_b_secret_slot_hmac_into",
            "rt_b_secret_slot_hkdf_expand",
            "rt_b_u64_add_carry",
            "rt_b_u64_sub_borrow"
        ))):
        return "fix"
    elif al_truthy(xa_str_in(
        rtn,
        "rt_b_u8_vec_set_u16",
        "rt_fbip_u8_vec_set_u16",
        "rt_b_u8_vec_set_u32",
        "rt_fbip_u8_vec_set_u32",
        "rt_b_u8_vec_set_u56",
        "rt_fbip_u8_vec_set_u56",
        "rt_b_u8_vec_copy",
        "rt_fbip_u8_vec_copy",
        "rt_b_u8_vec_fill",
        "rt_fbip_u8_vec_fill",
        "rt_b_secret_slot_aead_seal_into",
        "rt_fbip_secret_slot_aead_seal_into",
        "rt_b_u8_vec_byte_op",
        "rt_fbip_u8_vec_byte_op",
        "rt_b_u8_vec_lut256",
        "rt_fbip_u8_vec_lut256",
        "rt_b_u8_vec_swizzle4",
        "rt_fbip_u8_vec_swizzle4",
        "rt_b_u8_vec_deinterleave",
        "rt_fbip_u8_vec_deinterleave",
        "rt_b_u8_vec_interleave",
        "rt_fbip_u8_vec_interleave",
        "rt_b_u8_vec_macc_u8",
        "rt_fbip_u8_vec_macc_u8",
        "rt_b_u8_vec_resample_v16",
        "rt_fbip_u8_vec_resample_v16",
        "rt_b_u8_vec_png_unfilter_row",
        "rt_fbip_u8_vec_png_unfilter_row",
        "rt_b_u8_vec_vp8_lpf",
        "rt_fbip_u8_vec_vp8_lpf"
    )):
        return "u8-vec"
    elif (stringp(rtn) and
        (al_truthy(string_eq_at(rtn, 0, "rt_b_r5_")) or al_truthy(string_eq_at(rtn, 0, "rt_fbip_r5_")))):
        return "u8-vec"
    elif al_truthy(xa_str_in(
        rtn,
        "rt_b_u8_vec_resample_h",
        "rt_fbip_u8_vec_resample_h",
        "rt_b_i32_vec_argon2_fill_block",
        "rt_fbip_i32_vec_argon2_fill_block",
        "rt_b_i32_vec_vp8l_xform",
        "rt_fbip_i32_vec_vp8l_xform",
        "rt_b_i32_vec_jpeg_idct8x8",
        "rt_fbip_i32_vec_jpeg_idct8x8"
    )):
        return "i32-vec"
    elif al_truthy(xa_str_in(rtn, "rt_b_i64_vec_jpeg_fdct8x8", "rt_fbip_i64_vec_jpeg_fdct8x8")):
        return "i64-vec"
    elif al_truthy(xa_word_strbuf_rt_p(rtn)):
        return "strbuf"
    else:
        return None

# Runtime labels whose every normal return is a string builder: `strbuf-new` and the shared and affine appends and
# clears, each of which validates its builder (or allocates a fresh one) before returning it and raises otherwise.
def xa_word_strbuf_rt_p(rtn):
    return (
        al_or(
            string_eq_at(rtn, 0, "rt_b_strbuf_push_"),
            lambda: al_or(
                string_eq_at(rtn, 0, "rt_fbip_strbuf_push_"),
                lambda: xa_str_in(rtn, "rt_b_strbuf_new", "rt_b_strbuf_clear", "rt_fbip_strbuf_clear")
            )
        )
        if stringp(rtn)
        else None
    )

# AIR-H proven `kind` fact of a heap result that xa-air-opt-h-rt-proven-fact does not list itself (vec-make's
# fresh boxed vector, a string builder, or a u8-vec word/copy/fill update), else nil.
def xa_word_rt_kind_fact(rtn):
    k = xa_word_rt_kind(rtn)
    if (al_equal(k, "vec") or
        al_equal(k, "strbuf") or
        al_equal(k, "u8-vec") or
        al_equal(k, "i32-vec") or
        al_equal(k, "i64-vec")):
        return ["kind", k]
    else:
        return None

# Runtime labels of the pure word builtins: they return a fixnum, never allocate and never reach a safepoint.
def xa_word_rt_fix_p(rtn):
    return xa_str_in(
        rtn,
        "rt_b_bytes_u16_at",
        "rt_b_bytes_u32_at",
        "rt_b_bytes_u56_at",
        "rt_b_bytes_u16be_at",
        "rt_b_bytes_u32be_at",
        "rt_b_fxmulhi",
        "rt_b_u8_vec_u16_at",
        "rt_b_u8_vec_u32_at",
        "rt_b_u8_vec_u56_at"
    )

# Runtime labels whose result is always a fixnum (the AIR-H `fix` fact): the pure word builtins, plus the wave-3
# labels of proven kind `fix` (XXH32 and the XXH64 low word, which raise rather than return anything else).
def xa_word_rt_fixres_p(rtn):
    return al_or(xa_word_rt_fix_p(rtn), lambda: al_equal(xa_word_rt_kind(rtn), "fix"))

# Runtime calls the word lowering emits that never allocate or reach a safepoint: the pure word builtins, the
# 64-bit bitops, the in-place writability probe of the inline appends, and the hand-assembled AEAD hardware leaves.
def xa_word_rt_nogc_p(rtn):
    return al_or(
        xa_word_rt_fix_p(rtn),
        lambda: al_or(
            xa_word_rt_bitop_p(rtn),
            lambda: (
                True
                if al_equal(rtn, "rt_b_i64_bit_raw")
                else xa_str_in(
                    rtn,
                    "rt_w1d_strbuf_writable",
                    "rt_aead_hw_probe",
                    "rt_aead_aes128_ecb_hw",
                    "rt_aead_aes_ecb_hw",
                    "rt_aead_aes128_cbcmac_hw",
                    "rt_aead_aes128_ctr_hw",
                    "rt_aead_aes128_gcm_hw",
                    "rt_aead_aes256_gcm_hw",
                    "rt_aead_chacha20_avx2",
                    "rt_aead_chacha20_avx512",
                    "rt_aead_aes256_gcm_siv_hw",
                    "rt_argon2_fill_block_avx512",
                    "rt_argon2_fill_block_avx2",
                    "rt_media_hw_probe",
                    "rt_crc32_ieee_hw",
                    "rt_adler32_hw",
                    "rt_r4_byte_op_hw",
                    "rt_r4_swizzle4_hw",
                    "rt_r4_deinterleave_hw",
                    "rt_r4_interleave_hw",
                    "rt_r4_macc_u8_hw",
                    "rt_r4_resample_h_hw",
                    "rt_r4_resample_v16_hw",
                    "rt_r5_png_unfilter_hw",
                    "rt_r5_media_ext_hw",
                    "rt_r5_inflate_hw",
                    "rt_r5_color_hw",
                    "rt_r5_jdec_hw",
                    "rt_r5_jenc_hw",
                    "rt_r5_vp8l_xform_hw",
                    "rt_r5_idct8x8_hw",
                    "rt_r5_fdct8x8_hw",
                    "rt_r5_vp8_lpf_hw",
                    "rt_b_crc32_ieee_str",
                    "rt_b_crc32_ieee_u8_vec",
                    "rt_b_adler32_update",
                    "rt_b_adler32_combine",
                    "rt_ext_bytes_len",
                    "rt_ext_bytes_u8_at",
                    "rt_ext_bytes_u16_at",
                    "rt_ext_bytes_u32_at",
                    "rt_ext_bytes_eq",
                    "rt_ext_bytes_eq_str_at",
                    "rt_ext_bytes_cmp_str_range",
                    "rt_ext_bytes_crc32c",
                    "rt_ext_bytes_f32_dot_at_u",
                    "rt_ext_bytes_f32_l2_at_u",
                    "rt_mut_bytes_len",
                    "rt_mut_bytes_u8_at",
                    "rt_mut_bytes_u16_at",
                    "rt_mut_bytes_u32_at",
                    "rt_mut_bytes_set_u8",
                    "rt_mut_bytes_set_u16",
                    "rt_mut_bytes_set_u32",
                    "rt_mut_bytes_set_i64",
                    "rt_mut_bytes_fill",
                    "rt_mut_bytes_copy_from",
                    "rt_mut_bytes_swizzle4",
                    "rt_mut_bytes_color_conv",
                    "rt_mut_bytes_png_unfilter",
                    "rt_mut_bytes_yuv420_to_rgba",
                    "rt_w1d_val_to_low_u64",
                    "rt_b_u64_add_carry",
                    "rt_b_u64_sub_borrow",
                    "rt_b_u64_eq",
                    "rt_b_u64_lt",
                    "rt_b_u64_le",
                    "rt_b_u64_gt",
                    "rt_b_u64_ge"
                )
            )
        )
    )

# Runtime labels of the word builtins, their integer and float appends, the float loads, f64-vec-make, vec-make and
# AES-ECB, all of fixed arity two (backend ABI descriptors).
def xa_word_rt_arity2_p(rtn):
    return al_or(
        xa_word_rt_fix_p(rtn),
        lambda: (
            True
            if (xa_word_push_rt_width(rtn) > 0)
            else (
                True
                if (xa_word_pushf_rt_width(rtn) > 0)
                else al_or(
                    xa_word_rt_f64_p(rtn),
                    lambda: al_or(
                        xa_str_in(
                            rtn,
                            "rt_b_f64_vec_make",
                            "rt_b_vec_make",
                            "rt_b_bytes_aes128_ecb_block",
                            "rt_b_bytes_aes256_ecb_block",
                            "rt_b_bytes_aes128_ecb_decrypt_block",
                            "rt_b_bytes_aes256_ecb_decrypt_block",
                            "rt_b_bytes_hmac_sha1",
                            "rt_b_bytes_hmac_sha256_mac",
                            "rt_b_secret_slot_aes128_ecb",
                            "rt_b_secret_slot_ct_eq",
                            "rt_b_secret_slot_concat",
                            "rt_b_secret_slot_from_ffi",
                            "rt_ext_bytes_u8_at",
                            "rt_ext_bytes_u16_at",
                            "rt_ext_bytes_u32_at",
                            "rt_ext_bytes_i64_at",
                            "rt_ext_bytes_u64_at",
                            "rt_ext_bytes_eq",
                            "rt_mut_bytes_u8_at",
                            "rt_mut_bytes_u16_at",
                            "rt_mut_bytes_u32_at",
                            "rt_mut_bytes_i64_at"
                        ),
                        lambda: (
                            True
                            if al_equal(rtn, "rt_keccak4x_hw")
                            else (
                                True
                                if al_equal(rtn, "rt_keccak1x_hw")
                                else (True if al_equal(rtn, "rt_keccak1x_avx512") else xa_word_u64_rt2_p(rtn))
                            )
                        )
                    )
                )
            )
        )
    )

# Runtime labels taking exactly one argument for the backend ABI descriptors: the ASCII case maps, the IEEE-754 bit
# casts, the 64-bit bitops, the inline FBIP ownership probes (AArch64 calls them; x86-64 expands `rt_w1d_in_nursery`
# and `rt_w1d_vec_writable` inline), the AEAD hardware leaf entrypoints, the SHA-2 builtins and the SHA-512 HW probe.
def xa_word_rt_arity1_p(rtn):
    return al_or(
        xa_word_rt_bits_p(rtn),
        lambda: al_or(
            xa_word_rt_bitop_p(rtn),
            lambda: (
                True
                if al_equal(rtn, "rt_b_i64_bit_raw")
                else al_or(
                    xa_str_in(
                        rtn,
                        "rt_b_bytes_ascii_upcase",
                        "rt_b_bytes_ascii_downcase",
                        "rt_b_list_to_vec",
                        "rt_w1d_strbuf_writable",
                        "rt_w1d_vec_writable",
                        "rt_w1d_in_nursery",
                        "rt_aead_hw_probe",
                        "rt_aead_aes128_ecb_hw",
                        "rt_aead_aes_ecb_hw",
                        "rt_aead_aes128_cbcmac_hw",
                        "rt_aead_aes128_ctr_hw",
                        "rt_aead_aes128_gcm_hw",
                        "rt_aead_aes256_gcm_hw",
                        "rt_aead_chacha20_avx2",
                        "rt_aead_chacha20_avx512",
                        "rt_aead_aes256_gcm_siv_hw",
                        "rt_b_bytes_keccak_f1600",
                        "rt_b_bytes_sha512",
                        "rt_b_bytes_sha384",
                        "rt_b_bytes_sha1",
                        "rt_b_bytes_hmac_sha256_init",
                        "rt_b_bytes_sha256_midstate",
                        "rt_sha512_hw_probe",
                        "rt_b_bytes_keccak_f1600_4x",
                        "rt_pqc_hw_probe",
                        "rt_media_hw_probe",
                        "rt_ext_bytes_from_str",
                        "rt_ext_bytes_len",
                        "rt_ffi_ext_bytes_wrap",
                        "rt_mut_bytes_p",
                        "rt_mut_bytes_len",
                        "rt_b_secret_slot_from_bytes",
                        "rt_b_secret_slot_random",
                        "rt_b_secret_slot_len",
                        "rt_b_secret_slot_live_p",
                        "rt_b_secret_slot_wipe",
                        "rt_w1d_val_to_low_u64",
                        "rt_w1d_u64_to_val",
                        "rt_w1d_i64_to_val"
                    ),
                    lambda: xa_word_u64_rt1_p(rtn)
                )
            )
        )
    )

# The `i64-vec-ntt`, `i64-vec-pqmul` and `i64-vec-ecc` runtime labels: the copying `rt_b_` forms and the in-place `rt_fbip_`
# forms, each returning an i64-vec or raising.
def xa_word_ntt_rt_p(rtn):
    return xa_str_in(
        rtn,
        "rt_b_i64_vec_ntt",
        "rt_fbip_i64_vec_ntt",
        "rt_b_i64_vec_pqmul",
        "rt_fbip_i64_vec_pqmul",
        "rt_b_i64_vec_ecc",
        "rt_fbip_i64_vec_ecc"
    )

# Runtime labels taking exactly three arguments for the backend ABI descriptors: Keccak absorb, BLAKE2b, modexp,
# SecretSlot HMAC/IV12, Adler-32 combine, and u8-vec LE word stores.
def xa_word_rt_arity3_p(rtn):
    return xa_str_in(
        rtn,
        "rt_b_bytes_keccak_absorb",
        "rt_b_bytes_blake2b",
        "rt_b_bytes_modexp_ct",
        "rt_b_adler32_combine",
        "rt_b_bytes_aes128_cbc_mac",
        "rt_b_bytes_aes128_ctr32be",
        "rt_b_secret_slot_hmac_into",
        "rt_b_secret_slot_hkdf_iv12",
        "rt_b_secret_slot_slice",
        "rt_b_u8_vec_set_u16",
        "rt_fbip_u8_vec_set_u16",
        "rt_b_u8_vec_set_u32",
        "rt_fbip_u8_vec_set_u32",
        "rt_b_u8_vec_set_u56",
        "rt_fbip_u8_vec_set_u56",
        "rt_ext_bytes_slice",
        "rt_ext_bytes_to_str",
        "rt_ext_bytes_eq_str_at",
        "rt_mut_bytes_set_u8",
        "rt_mut_bytes_set_u16",
        "rt_mut_bytes_set_u32",
        "rt_mut_bytes_set_i64"
    )

# Runtime labels taking exactly five arguments for the backend ABI descriptors: parameterized BLAKE2b, SecretSlot AEAD,
# u8-vec-copy, and R4 5-arg hardware leaves.
def xa_word_rt_arity5_p(rtn):
    return xa_str_in(
        rtn,
        "rt_b_bytes_blake2b_param",
        "rt_b_bytes_sha256_from_midstate",
        "rt_b_secret_slot_aead_seal",
        "rt_b_secret_slot_aead_open",
        "rt_b_secret_slot_tls13_seal",
        "rt_b_u8_vec_copy",
        "rt_fbip_u8_vec_copy",
        "rt_b_u8_vec_eq_range",
        "rt_keccak1x_absorb_avx512",
        "rt_r4_swizzle4_hw",
        "rt_r4_macc_u8_hw",
        "rt_r5_png_unfilter_hw",
        "rt_r5_media_ext_hw",
        "rt_r5_inflate_hw",
        "rt_r5_color_hw",
        "rt_r5_jdec_hw",
        "rt_r5_jenc_hw",
        "rt_b_i32_vec_jpeg_idct8x8",
        "rt_fbip_i32_vec_jpeg_idct8x8",
        "rt_mut_bytes_copy_from"
    )

# Runtime labels taking exactly six arguments for the backend ABI descriptors: R4/R5 6-arg builtins and HW leaves.
def xa_word_rt_arity6_p(rtn):
    return xa_str_in(
        rtn,
        "rt_b_u8_vec_lut256",
        "rt_fbip_u8_vec_lut256",
        "rt_b_u8_vec_swizzle4",
        "rt_fbip_u8_vec_swizzle4",
        "rt_r4_byte_op_hw",
        "rt_r4_deinterleave_hw",
        "rt_r4_interleave_hw",
        "rt_r4_resample_h_hw",
        "rt_r4_resample_v16_hw",
        "rt_r5_fdct8x8_hw",
        "rt_b_i32_vec_vp8l_xform",
        "rt_fbip_i32_vec_vp8l_xform",
        "rt_b_u8_vec_vp8_lpf",
        "rt_fbip_u8_vec_vp8_lpf",
        "rt_mut_bytes_swizzle4"
    )

# Runtime labels taking exactly seven arguments for the backend ABI descriptors: R4/R5 7-arg builtins.
def xa_word_rt_arity7_p(rtn):
    return xa_str_in(
        rtn,
        "rt_b_u8_vec_deinterleave",
        "rt_fbip_u8_vec_deinterleave",
        "rt_b_u8_vec_interleave",
        "rt_fbip_u8_vec_interleave",
        "rt_b_i32_vec_argon2_fill_block",
        "rt_fbip_i32_vec_argon2_fill_block",
        "rt_b_i64_vec_jpeg_fdct8x8",
        "rt_fbip_i64_vec_jpeg_fdct8x8"
    )

# Runtime labels taking exactly eight arguments for the backend ABI descriptors: R4 8-arg builtins.
def xa_word_rt_arity8_p(rtn):
    return xa_str_in(
        rtn,
        "rt_b_u8_vec_byte_op",
        "rt_fbip_u8_vec_byte_op",
        "rt_b_u8_vec_macc_u8",
        "rt_fbip_u8_vec_macc_u8",
        "rt_b_u8_vec_resample_h",
        "rt_fbip_u8_vec_resample_h",
        "rt_b_u8_vec_resample_v16",
        "rt_fbip_u8_vec_resample_v16"
    )

# Runtime labels taking exactly four arguments for the backend ABI descriptors: the range hashes, AEAD seal/open, the
# Keccak sponge, the NTT, the SHA-512 hardware compressor, IEEE CRC-32 / Adler-32 checksums, and u8-vec-fill.
def xa_word_rt_arity4_p(rtn):
    return xa_str_in(
        rtn,
        "rt_b_bytes_xxh32",
        "rt_b_bytes_xxh64",
        "rt_b_bytes_xxh64_low",
        "rt_b_bytes_aes128_gcm_seal",
        "rt_b_bytes_aes128_gcm_open",
        "rt_b_bytes_aes256_gcm_seal",
        "rt_b_bytes_aes256_gcm_open",
        "rt_b_bytes_aes128_gcm_seal_iv",
        "rt_b_bytes_aes128_gcm_open_iv",
        "rt_b_bytes_aes256_gcm_seal_iv",
        "rt_b_bytes_aes256_gcm_open_iv",
        "rt_b_bytes_chacha20_poly1305_seal",
        "rt_b_bytes_chacha20_poly1305_open",
        "rt_b_bytes_aes256_gcm_siv_seal",
        "rt_b_bytes_aes256_gcm_siv_open",
        "rt_ext_bytes_crc32c",
        "rt_ext_bytes_cmp_str_range",
        "rt_ext_bytes_f32_dot_at",
        "rt_ext_bytes_f32_l2_at",
        "rt_ext_bytes_f32_dot_at_u",
        "rt_ext_bytes_f32_l2_at_u",
        "rt_b_secret_slot_hkdf_expand",
        "rt_b_secret_slot_tls13_open",
        "rt_b_bytes_keccak_sponge",
        "rt_b_i64_vec_ntt",
        "rt_fbip_i64_vec_ntt",
        "rt_sha512_blocks_hw",
        "rt_sha512_blocks_avx512",
        "rt_argon2_fill_block_avx512",
        "rt_argon2_fill_block_avx2",
        "rt_b_bytes_keccak_xof4x",
        "rt_b_bytes_sha256_slice",
        "rt_ntt_avx2",
        "rt_b_i64_vec_pqmul",
        "rt_fbip_i64_vec_pqmul",
        "rt_b_i64_vec_ecc",
        "rt_fbip_i64_vec_ecc",
        "rt_b_crc32_ieee_str",
        "rt_b_crc32_ieee_u8_vec",
        "rt_crc32_ieee_hw",
        "rt_b_adler32_update",
        "rt_adler32_hw",
        "rt_b_u8_vec_fill",
        "rt_fbip_u8_vec_fill",
        "rt_mut_bytes_fill",
        "rt_r5_vp8l_xform_hw",
        "rt_r5_idct8x8_hw",
        "rt_r5_vp8_lpf_hw"
    )

# Runtime labels taking exactly nine arguments: R5 per-codec entrypoints and `mut-bytes` 9-arg pixel kernels.
def xa_word_rt_arity9_p(rtn):
    return (
        al_or(
            string_eq_at(rtn, 0, "rt_b_r5_"),
            lambda: al_or(
                string_eq_at(rtn, 0, "rt_fbip_r5_"),
                lambda: (
                    al_equal(rtn, "rt_mut_bytes_color_conv") or
                    (al_equal(rtn, "rt_mut_bytes_png_unfilter") or al_equal(rtn, "rt_mut_bytes_yuv420_to_rgba"))
                )
            )
        )
        if stringp(rtn)
        else None
    )

# True when both backend kits give runtime label `rtn` the fixed arity `n`.
def xa_word_abi_arity_ok_p(rtn, n):
    return (
        al_bool(al_num_eq(xa_be_x64_rt_fixed_arity_1(rtn), n)) and
        al_bool(al_num_eq(xa_be_a64_rt_fixed_arity_1(rtn), n))
    )

# Backend ABI regression check run by xa-be-x64-selftest: both kits give the range hashes arity 4, the float
# appends arity 2 and the IEEE-754 bit casts arity 1; raises on any mismatch.
def xa_word_abi_selftest():
    if (al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_xxh32", 4)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_xxh64", 4)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_xxh64_low", 4)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_strbuf_push_f64", 2)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_fbip_strbuf_push_f32", 2)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_f64_to_bits", 1)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_bits_to_f64", 1)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_i64_popcnt", 1)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_i64_ctz", 1)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_i64_clz", 1)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_i64_bit_raw", 1)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_blake2b", 3)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_blake2b_param", 5)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_sha1", 1)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_hmac_sha1", 2)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_hmac_sha256_init", 1)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_hmac_sha256_mac", 2)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_sha256_midstate", 1)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_sha256_from_midstate", 5)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_sha256_slice", 4)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_bytes_modexp_ct", 3)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_crc32_ieee_str", 4)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_crc32_ieee_u8_vec", 4)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_adler32_update", 4)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_adler32_combine", 3)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_u16_at", 2)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_u32_at", 2)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_u56_at", 2)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_set_u16", 3)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_fbip_u8_vec_set_u16", 3)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_set_u32", 3)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_fbip_u8_vec_set_u32", 3)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_set_u56", 3)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_fbip_u8_vec_set_u56", 3)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_copy", 5)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_fbip_u8_vec_copy", 5)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_fill", 4)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_fbip_u8_vec_fill", 4)) and
        al_truthy(xa_word_abi_arity_ok_p("rt_b_u8_vec_eq_range", 5))):
        return True
    else:
        raise RuntimeError("x64 selftest: word builtin runtime arity regression (range hashes 4, float appends 2, bit casts 1)")

# Byte width of an append routine (`rt_b_` or `rt_fbip_strbuf_push_uN`), or 0 for any other label.
def xa_word_push_rt_width(rtn):
    if al_truthy(xa_str_in(rtn, "rt_b_strbuf_push_u16", "rt_fbip_strbuf_push_u16")):
        return 2
    elif al_truthy(xa_str_in(rtn, "rt_b_strbuf_push_u32", "rt_fbip_strbuf_push_u32")):
        return 4
    elif al_truthy(xa_str_in(rtn, "rt_b_strbuf_push_u56", "rt_fbip_strbuf_push_u56")):
        return 7
    elif al_truthy(xa_str_in(rtn, "rt_b_strbuf_push_u64", "rt_fbip_strbuf_push_u64")):
        return 8
    else:
        return 0

# Byte width of a float append routine (`rt_b_` or `rt_fbip_strbuf_push_f64` / `_f32`), or 0 for any other label.
def xa_word_pushf_rt_width(rtn):
    if al_truthy(xa_str_in(rtn, "rt_b_strbuf_push_f64", "rt_fbip_strbuf_push_f64")):
        return 8
    elif al_truthy(xa_str_in(rtn, "rt_b_strbuf_push_f32", "rt_fbip_strbuf_push_f32")):
        return 4
    else:
        return 0

# Byte width of an inline u8-vec little-endian word load (`rt_b_u8_vec_u{16,32,56}_at`), or 0.
def xa_word_u8load_width(rtn):
    if al_equal(rtn, "rt_b_u8_vec_u16_at"):
        return 2
    elif al_equal(rtn, "rt_b_u8_vec_u32_at"):
        return 4
    elif al_equal(rtn, "rt_b_u8_vec_u56_at"):
        return 7
    else:
        return 0

# Byte width of an affine inline u8-vec little-endian word store (`rt_fbip_u8_vec_set_u{16,32,56}`), or 0.
def xa_word_u8set_width(rtn):
    if al_equal(rtn, "rt_fbip_u8_vec_set_u16"):
        return 2
    elif al_equal(rtn, "rt_fbip_u8_vec_set_u32"):
        return 4
    elif al_equal(rtn, "rt_fbip_u8_vec_set_u56"):
        return 7
    else:
        return 0

# Load kind of a string word read routine for xa-air-h2l-emit-str-word, or nil for any other label. The 64-bit
# loads (`i64s` signed, `u64` unsigned) return a BigInt for a word outside the fixnum range.
def xa_word_load_rt_kind(rtn):
    if al_equal(rtn, "rt_b_bytes_u32_at"):
        return "i32"
    elif al_equal(rtn, "rt_b_bytes_u16_at"):
        return "i16"
    elif al_equal(rtn, "rt_b_bytes_u56_at"):
        return "u56"
    elif al_equal(rtn, "rt_b_bytes_u16be_at"):
        return "be16"
    elif al_equal(rtn, "rt_b_bytes_u32be_at"):
        return "be32"
    elif al_equal(rtn, "rt_b_bytes_i64_at"):
        return "i64s"
    elif al_equal(rtn, "rt_b_bytes_u64_at"):
        return "u64"
    else:
        return None

# Selects the word builtin `call.rt` sites lowered inline by xa-air-h2l-word-emit: a word load on a proven string,
# a u8-vec LE word load, an affine integer or float append (`rt_fbip_strbuf_push_uN`, `_f64`, `_f32`) and `fxmulhi`,
# each with two tagged `val` arguments.
def xa_air_h2l_word_p(cname, args, orig_args, ak1, kmap, valtbl, dst):
    return (
        (
            (
                (xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "string") if (not (xa_word_load_rt_kind(cname) is None)) else ((al_bool((not (dst is None))) and al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) if (xa_word_u8load_width(cname) > 0) else (al_bool((not (dst is None))) if al_equal(cname, "rt_b_fxmulhi") else ((
                    (al_bool((not (dst is None))) and al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")))
                    if al_truthy(string_eq_at(cname, 0, "rt_fbip_"))
                    else None
                ) if (xa_word_push_rt_width(cname) > 0) else (xa_air_h2l_word_pushf_p(cname, args, valtbl, dst) if (xa_word_pushf_rt_width(cname) > 0) else None)))))
                if al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val")
                else None
            )
            if al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val")
            else None
        )
        if al_num_eq(xa_list_len(args), 3)
        else None
    )

# Selects the affine float appends lowered inline (`rt_fbip_strbuf_push_f64` / `_f32` on a named builder, with two
# tagged arguments and a destination). The H-to-L box-elision scan applies the same test, since such a site reads
# its value from `f64-unbox-map` when the producer's box was elided.
def xa_air_h2l_word_pushf_p(cname, args, valtbl, dst):
    return (
        (
            al_bool((xa_word_pushf_rt_width(cname) > 0)) and
            (
                al_bool(al_num_eq(xa_list_len(args), 3)) and
                (
                    al_bool((not (dst is None))) and
                    (
                        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
                        (
                            al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
                            al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val")
                        )
                    )
                )
            )
        )
        if al_truthy(string_eq_at(cname, 0, "rt_fbip_"))
        else None
    )

# Lowers a call accepted by xa-air-h2l-word-p. A constant or proven-fixnum operand drops its tag check.
def xa_air_h2l_word_emit(cname, args, orig_args, ak1, ak2, kmap, valtbl, blocks, dst, st):
    a1 = nth(1, args)
    a2 = nth(2, args)
    c2 = xa_air_h2l_const_fixnum(a2, valtbl, blocks)
    kf2 = (
        True
        if al_equal(ak2, "fix")
        else al_or(
            xa_air_h2l_op_is_kind_p(a2, kmap, "fix"),
            lambda: xa_air_h2l_op_known_fix_p(a2, valtbl, blocks)
        )
    )
    lk = xa_word_load_rt_kind(cname)
    u8w = xa_word_u8load_width(cname)
    if (not (lk is None)):
        ck = xa_air_h2l_const_nonneg_idx(a2, None, c2, 268435450)
        return xa_air_h2l_emit_str_word(a1, a2, None, True, kf2, ck, lk, cname, dst, st)
    elif (u8w > 0):
        ck = xa_air_h2l_const_nonneg_idx(a2, None, c2, 268435450)
        kv = xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "u8-vec")
        return xa_air_h2l_word_emit_u8load(a1, a2, kv, kf2, ck, u8w, cname, dst, st)
    elif al_equal(cname, "rt_b_fxmulhi"):
        c1 = xa_air_h2l_const_fixnum(a1, valtbl, blocks)
        return xa_air_h2l_word_emit_mulhi(a1, a2, (
            True
            if (not (c1 is None))
            else xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks)
        ), (True if (not (c2 is None)) else kf2), c1, c2, dst, st)
    elif (xa_word_pushf_rt_width(cname) > 0):
        return xa_air_h2l_word_emit_push(args, xa_word_pushf_rt_width(cname), xa_air_h2l_arg_kind_p(2, ak2, orig_args, args, kmap, "f64"), True, xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "strbuf"), dst, st)
    else:
        return xa_air_h2l_word_emit_push(args, xa_word_push_rt_width(cname), kf2, None, xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "strbuf"), dst, st)

# `fxmulhi`: the signed high word of the tagged product is floor(a * b / 2^58); doubling it and clearing the low
# three bits gives the tagged floor(a * b / 2^60), wrapping only for a = b = -2^60. The final `and -8` (not the
# equal `(H & -4) << 1`) lets alien-ir-verify prove a tagged fixnum live across safepoints. Non-fixnums trap.
def xa_air_h2l_word_emit_mulhi(a_op, b_op, a_fix, b_fix, a_const, b_const, dst, st):
    gr = xa_air_h2l_guard_fx2(a_op, b_op, a_fix, b_fix, a_const, b_const, st)
    hr = xa_air_h2l_emit_fresh("i64", "l.mulh", [nth(0, gr), nth(1, gr)], nth(2, gr))
    sr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(hr)], [sym("imm-i"), 1]], tail(hr))
    mr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(sr)], [sym("imm-i"), -8]], tail(sr))
    return xa_air_h2l_emit_dst(dst, "val", "l.fix.word", [[sym("var"), head(mr)]], [["tag0", True]], tail(mr))

# Continue in a fresh block when the `b1` comparison `cmp` holds, else branch to `fail`.
def xa_air_h2l_word_guard(cmp, args, fail, src, st):
    test = xa_air_h2l_emit_fresh("b1", cmp, args, st)
    next = xa_air_h2l_fresh_blk(tail(test))
    __th_1 = tail(next)
    __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(test), head(next), None, fail, None, src), __th_1)
    return xa_air_h2l_open_blk(head(next), None, None, __th_2)

# In-place ownership guard of the inline FBIP fast paths for a tagged heap object `v-op` (a string builder; the
# packed-vector setters emit the same probe): `rt_w1d_vec_writable` on its base address, the nursery or current
# arena, or old space outside arenas and the sandbox, exactly the test the runtime FBIP routines and
# `rt_w1d_strbuf_writable` apply, so large builders stay inline (x86-64 expands the probe without a call). Returns
# the state in the block where `v-op` may be updated in place; a frozen, arena-foreign or sandboxed object
# branches to `fail`.
def xa_air_h2l_word_owner_guard(v_op, fail, src, st):
    vw = xa_air_h2l_emit_fresh("i64", "l.val.bits", [v_op], st)
    obj = xa_air_h2l_emit_fresh("i64", "l.sub", [[sym("var"), head(vw)], [sym("imm-i"), 5]], tail(vw))
    own = xa_air_h2l_emit_fresh(
        "i64",
        "call.rt",
        [[sym("imm-sym"), "rt_w1d_vec_writable"], [sym("var"), head(obj)]],
        tail(obj)
    )
    return xa_air_h2l_word_guard("l.ne", [[sym("var"), head(own)], [sym("imm-i"), 0]], fail, src, tail(own))

# Store the low `k` bytes of raw word `raw` at the builder's length `n`: one exact-width store for 2, 4 or 8 bytes,
# one 8-byte store for 7 (the guard reserved 8 bytes; the extra byte lies past the new length and is never read).
def xa_air_h2l_word_push_store(sb_op, n_op, raw_op, k, st):
    sty = ("i16" if al_num_eq(k, 2) else ("i32" if al_num_eq(k, 4) else "i64"))
    vr = (
        cons(raw_op, st)
        if al_equal(sty, "i64")
        else (
            lambda tr:
                cons([sym("var"), head(tr)], tail(tr))
        )(xa_air_h2l_emit_fresh(sty, "l.trunc", [[sym("imm-type"), sty], raw_op], st))
    )
    return xa_air_h2l_emit_facts(
        None,
        "l.storex",
        [[sym("imm-type"), sty], sb_op, n_op, [sym("imm-i"), 1], [sym("imm-i"), 19], head(vr)],
        None,
        None,
        tail(vr)
    )

# Inline an affine strbuf integer or float append into a writable builder with room for the store
# (xa-air-h2l-word-owner-guard: the nursery or current arena, or old space outside arenas, so large builders stay
# inline): length and capacity loads, the store and a length bump. Sandbox mode 2, a non-builder, a frozen or short
# builder and a value outside the inline case (a non-fixnum for the integer appends, BigInts included; anything but
# an f64 for the float appends, integers included) branch to the cold `rt_fbip_strbuf_push_*` routine, which owns
# those cases. `kf` proves the value a fixnum (integer) or an f64 (`float`), and `ksb` the builder (its tag and
# subtag guards are skipped). The value check comes first, so the sandbox check heads the checks the writable-flag
# pass (xa-air-opt-pwf-fn) elides.
def xa_air_h2l_word_emit_push(args, k, kf, float_2, ksb, dst, st):
    sb_op = nth(1, args)
    x_op = nth(2, args)
    uv = (xa_air_h2l_lookup_unboxed_f64(x_op, st) if al_truthy(float_2) else None)
    u64v = (xa_word_u64_lookup(x_op, st) if ((not al_truthy(float_2)) and al_num_eq(k, 8)) else None)
    src = xa_air_h2l_st_src(st)
    slow = xa_air_h2l_fresh_blk(st)
    fail = head(slow)
    join = xa_air_h2l_fresh_blk(tail(slow))
    xr = (
        cons(u64v, tail(join))
        if (not (u64v is None))
        else xa_air_h2l_word_push_val(x_op, float_2, kf, fail, src, tail(join))
    )
    sbm = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
        tail(xr)
    )
    s0 = xa_air_h2l_word_guard("l.ne", [[sym("var"), head(sbm)], [sym("imm-i"), 2]], fail, src, tail(sbm))
    s1 = (s0 if al_truthy(ksb) else xa_air_h2l_emit_subtag_guard(sb_op, 208, fail, src, s0))
    s3 = xa_air_h2l_word_owner_guard(sb_op, fail, src, s1)
    nr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], sb_op, [sym("imm-i"), 3]], s3)
    capr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], sb_op, [sym("imm-i"), 11]],
        tail(nr)
    )
    endr = xa_air_h2l_emit_fresh(
        "i64",
        "l.add",
        [[sym("var"), head(nr)], [sym("imm-i"), (8 if al_num_eq(k, 7) else k)]],
        tail(capr)
    )
    s4 = xa_air_h2l_word_guard("l.ule", [[sym("var"), head(endr)], [sym("var"), head(capr)]], fail, src, tail(endr))
    rw = (
        cons([sym("var"), u64v], s4)
        if (not (u64v is None))
        else xa_air_h2l_word_push_raw(x_op, (k if al_truthy(float_2) else 0), head(xr), s4)
    )
    s5 = xa_air_h2l_word_push_store(sb_op, [sym("var"), head(nr)], head(rw), k, tail(rw))
    n1 = xa_air_h2l_emit_fresh("i64", "l.add", [[sym("var"), head(nr)], [sym("imm-i"), k]], s5)
    s6 = xa_air_h2l_emit_facts(
        None,
        "l.store",
        [[sym("imm-type"), "i64"], sb_op, [sym("imm-i"), 3], [sym("var"), head(n1)]],
        None,
        None,
        tail(n1)
    )
    s7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), [xa_air_v_op_arg1(sb_op)], src), s6)
    s8 = xa_air_h2l_open_blk(fail, None, ["cold"], s7)
    ret = xa_air_h2l_word_push_cold(args, uv, u64v, s8)
    s9 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), [head(ret)], src), tail(ret))
    return xa_air_h2l_open_blk(head(join), [[dst, "val", None]], None, s9)

# Value check of an inline append, as `(f64-var . state)`: the fixnum tag guard of an integer append (skipped when
# `kf` proves it; no f64), or the unboxed f64 of a float append (the elided box's value, a proven f64's payload or a
# checked f64 box; anything else, an integer included, branches to `fail`).
def xa_air_h2l_word_push_val(x_op, float_2, kf, fail, src, st):
    if al_truthy(float_2):
        return xa_air_h2l_unbox_f64_chk(x_op, kf, fail, src, st)
    elif al_truthy(kf):
        return cons(None, st)
    else:
        return cons(None, xa_air_h2l_emit_fix_guard(x_op, fail, src, st))

# Raw little-endian word an inline append stores, as `(operand . state)`: the untagged fixnum `x-op` (`fk` 0), the
# bits of the f64 `fv` (`fk` 8), or the zero-extended bits of its single rounding (`fk` 4, like f32-vec-set).
def xa_air_h2l_word_push_raw(x_op, fk, fv, st):
    if al_num_eq(fk, 8):
        b = xa_air_h2l_emit_fresh("i64", "l.bitcast", [[sym("imm-type"), "i64"], [sym("var"), fv]], st)
        return cons([sym("var"), head(b)], tail(b))
    elif al_num_eq(fk, 4):
        c = xa_air_h2l_emit_fresh("f32", "l.cvt.f32.f64", [[sym("var"), fv]], st)
        b = xa_air_h2l_emit_fresh(
            "i32",
            "l.bitcast",
            [[sym("imm-type"), "i32"], [sym("var"), head(c)]],
            tail(c)
        )
        z = xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(b)]], tail(b))
        return cons([sym("var"), head(z)], tail(z))
    else:
        xw = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x_op], st)
        raw = xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(xw)], [sym("imm-i"), 3]], tail(xw))
        return cons([sym("var"), head(raw)], tail(raw))

# Cold call of an inline append: the original runtime call, re-boxing an elided f64 or u64 operand when needed.
def xa_air_h2l_word_push_cold(args, uv, u64v, st):
    if (not (uv is None)):
        bx = xa_air_h2l_box_f64_to(uv, None, None, None, st)
        return xa_air_h2l_emit_fresh(
            "val",
            "call.rt",
            [nth(0, args), nth(1, args), [sym("var"), head(bx)]],
            tail(bx)
        )
    elif (not (u64v is None)):
        bx = xa_air_h2l_emit_fresh(
            "val",
            "call.rt",
            [[sym("imm-sym"), "rt_w1d_u64_to_val"], [sym("var"), u64v]],
            st
        )
        return xa_air_h2l_emit_fresh(
            "val",
            "call.rt",
            [nth(0, args), nth(1, args), [sym("var"), head(bx)]],
            tail(bx)
        )
    else:
        return xa_air_h2l_emit_fresh("val", "call.rt", args, st)

# Bytes spanned by a string word load kind (see xa-air-h2l-emit-str-word).
def xa_air_h2l_word_span(ty):
    if al_equal(ty, "i8"):
        return 1
    elif al_truthy(xa_str_in(ty, "i16", "be16")):
        return 2
    elif al_equal(ty, "u56"):
        return 7
    elif al_truthy(xa_str_in(ty, "i64s", "u64")):
        return 8
    else:
        return 4

# `(memory-type . payload-displacement)` of a string word load kind. The payload starts at +14 from the tagged
# pointer; `be16` reads the 32-bit word ending at offset + 2 and `u56` the 64-bit word ending at offset + 7, so
# neither touches a byte past the string (both stay inside the length word at offset 0).
def xa_air_h2l_word_mem(ty):
    if al_equal(ty, "u56"):
        return cons("i64", 13)
    elif al_equal(ty, "be16"):
        return cons("i32", 12)
    elif al_equal(ty, "be32"):
        return cons("i32", 14)
    elif al_truthy(xa_str_in(ty, "i64s", "u64")):
        return cons("i64", 14)
    else:
        return cons(ty, 14)

# Turn the loaded `mty` word `wv` into the zero-extended unsigned value of load kind `ty` (the 64-bit kinds keep
# the whole word): `(var . state)`.
def xa_air_h2l_word_value(ty, mty, wv, st):
    if al_truthy(xa_str_in(ty, "i64s", "u64")):
        return cons(wv, st)
    elif al_equal(ty, "u56"):
        return xa_air_h2l_emit_fresh("i64", "l.shr", [[sym("var"), wv], [sym("imm-i"), 8]], st)
    elif al_truthy(xa_str_in(ty, "be16", "be32")):
        sw = xa_air_h2l_emit_fresh(mty, "l.bswap", [[sym("var"), wv]], st)
        zr = xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(sw)]], tail(sw))
        if al_equal(ty, "be32"):
            return zr
        else:
            return xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(zr)], [sym("imm-i"), 65535]], tail(zr))
    else:
        return xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), wv]], st)

# Emit the string tag and fixnum index checks of a word load (each skipped when proven) and return the state
# positioned in the block where both passed; a failed check branches to `sblk`.
def xa_air_h2l_word_str_guards(s_op, idx_op, known_str, idx_known, sblk, src, st1):
    if (al_truthy(known_str) and al_truthy(idx_known)):
        return st1
    elif al_truthy(known_str):
        brl = xa_air_h2l_fresh_blk(st1)
        lblk = head(brl)
        wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", [idx_op], tail(brl))
        itr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wir)], [sym("imm-i"), 7]], tail(wir))
        ifr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(itr)], [sym("imm-i"), 0]], tail(itr))
        s0 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), lblk, None, sblk, None, src), tail(ifr))
        return xa_air_h2l_open_blk(lblk, None, None, s0)
    else:
        brl = xa_air_h2l_fresh_blk(st1)
        lblk = head(brl)
        wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [s_op], tail(brl))
        tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr))
        i2r = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 2]], tail(tgr))
        s0 = (
            xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i2r), lblk, None, sblk, None, src), tail(i2r))
            if al_truthy(idx_known)
            else (
                lambda brix:
                    (
                        lambda ixblk:
                            (
                                lambda s0a:
                                    (
                                        lambda s0b:
                                            (
                                                lambda wir:
                                                    (
                                                        lambda itr:
                                                            (
                                                                lambda ifr:
                                                                    xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), lblk, None, sblk, None, src), tail(ifr))
                                                            )(xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(itr)], [sym("imm-i"), 0]], tail(itr)))
                                                    )(xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wir)], [sym("imm-i"), 7]], tail(wir)))
                                            )(xa_air_h2l_emit_fresh("i64", "l.val.bits", [idx_op], s0b))
                                    )(xa_air_h2l_open_blk(ixblk, None, None, s0a))
                            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i2r), ixblk, None, sblk, None, src), tail(brix)))
                    )(head(brix))
            )(xa_air_h2l_fresh_blk(tail(i2r)))
        )
        return xa_air_h2l_open_blk(lblk, None, None, s0)

# The 64-bit loads keep only fixnum-range words inline, `raw` being the loaded word and `sh` its tagged shift:
# `i64s` when shifting the tag back out restores the signed word, `u64` when the top four bits are clear. Any other
# word branches to `sblk`, whose runtime call boxes the exact BigInt. Every narrower kind fits and passes `st` on.
def xa_air_h2l_word_fix_check(ty, raw, sh, sblk, src, st):
    if al_equal(ty, "i64s"):
        back = xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), sh], [sym("imm-i"), 3]], st)
        return xa_air_h2l_word_guard("l.eq", [[sym("var"), head(back)], [sym("var"), raw]], sblk, src, tail(back))
    elif al_equal(ty, "u64"):
        top = xa_air_h2l_emit_fresh("i64", "l.shr", [[sym("var"), raw], [sym("imm-i"), 60]], st)
        return xa_air_h2l_word_guard("l.eq", [[sym("var"), head(top)], [sym("imm-i"), 0]], sblk, src, tail(top))
    else:
        return st

# Checked inline string read (`ty` "i8" for `byte`/`char-code-at`, else a word load) into a fixnum `dst`: a bad index
# reaches the shared `bounds` trap and a failed guard re-runs `rtn`, so the hot path keeps no call and no join (a
# 64-bit word outside the fixnum range joins from a cold `rtn` call that returns the exact BigInt).
def xa_air_h2l_emit_str_word(s_op, idx_op, is_i64_idx, known_str, known_fix_idx, const_k, ty, rtn, dst, st):
    has_const_k = al_bool((not (const_k is None)))
    span = xa_air_h2l_word_span(ty)
    mem = xa_air_h2l_word_mem(ty)
    idx_known = (
        is_i64_idx
        if al_truthy(is_i64_idx)
        else (known_fix_idx if al_truthy(known_fix_idx) else has_const_k)
    )
    if (al_num_eq(span, 1) and
        al_truthy(known_str) and
        al_truthy(idx_known) and
        (not al_truthy(is_i64_idx)) and
        al_truthy(xa_air_h2l_vs_inb_p(dst, st))):
        uir = xa_air_h2l_word_raw_idx(idx_op, None, const_k, st)
        b8r = (
            xa_air_h2l_emit_fresh(
                head(mem),
                "l.load",
                [[sym("imm-type"), head(mem)], s_op, [sym("imm-i"), (tail(mem) + const_k)]],
                tail(uir)
            )
            if al_truthy(has_const_k)
            else xa_air_h2l_emit_fresh(
                head(mem),
                "l.loadx",
                [[sym("imm-type"), head(mem)], s_op, head(uir), [sym("imm-i"), 1], [sym("imm-i"), tail(mem)]],
                tail(uir)
            )
        )
        zr = xa_air_h2l_word_value(ty, head(mem), head(b8r), tail(b8r))
        shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(zr)], [sym("imm-i"), 3]], tail(zr))
        return xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.fix.word",
            [[sym("var"), head(shr)]],
            [["tag0", True]],
            tail(shr)
        )
    else:
        src = xa_air_h2l_st_src(st)
        brg = xa_air_h2l_fresh_blk(st)
        brt = xa_air_h2l_ensure_type_trap_blk("bounds", src, tail(brg))
        st4 = xa_air_h2l_word_str_guards(s_op, idx_op, known_str, idx_known, head(brg), src, tail(brt))
        uir = xa_air_h2l_word_raw_idx(idx_op, is_i64_idx, const_k, st4)
        lr = xa_air_h2l_emit_fresh(
            "i64",
            "l.load",
            [[sym("imm-type"), "i64"], s_op, [sym("imm-i"), 6]],
            tail(uir)
        )
        cr = xa_air_h2l_word_bounds_tr(head(uir), head(lr), span, (al_bool(al_num_eq(span, 1)) and al_bool((not al_truthy(has_const_k)))), head(brt), src, tail(lr))
        st5 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_air_h2l_word_guard_trap((idx_known if al_truthy(known_str) else None), head(brg), s_op, idx_op, is_i64_idx, rtn, src, __th_2)
                )(xa_air_h2l_finish_local_trap_blk("bounds", head(brt), src, __th_1))
        )(tail(tail(cr)))
        st6 = xa_air_h2l_open_blk(
            head(cr),
            (None if (nth(1, cr) is None) else [[nth(1, cr), "i64", None]]),
            None,
            st5
        )
        ui_op = (head(uir) if (nth(1, cr) is None) else [sym("var"), nth(1, cr)])
        b8r = (
            xa_air_h2l_emit_fresh(
                head(mem),
                "l.load",
                [[sym("imm-type"), head(mem)], s_op, [sym("imm-i"), (tail(mem) + const_k)]],
                st6
            )
            if al_truthy(has_const_k)
            else xa_air_h2l_emit_fresh(
                head(mem),
                "l.loadx",
                [[sym("imm-type"), head(mem)], s_op, ui_op, [sym("imm-i"), 1], [sym("imm-i"), tail(mem)]],
                st6
            )
        )
        zr = xa_air_h2l_word_value(ty, head(mem), head(b8r), tail(b8r))
        if (al_truthy(xa_str_in(ty, "i64s", "u64")) and
            al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(tail(zr))))):
            return xa_word_u64_put_map(dst, head(zr), al_equal(ty, "i64s"), tail(zr))
        else:
            shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(zr)], [sym("imm-i"), 3]], tail(zr))
            if al_truthy(xa_str_in(ty, "i64s", "u64")):
                return xa_air_h2l_word_emit_wide(ty, head(zr), head(shr), s_op, idx_op, is_i64_idx, rtn, dst, src, tail(shr))
            else:
                return xa_air_h2l_emit_dst(
                    dst,
                    "val",
                    "l.fix.word",
                    [[sym("var"), head(shr)]],
                    [["tag0", True]],
                    tail(shr)
                )

# Tags the 64-bit word `raw` (tagged shift `sh`) into `dst` when it fits a fixnum (xa-air-h2l-word-fix-check); any
# other word joins from a cold `rtn` call on the original operands, which returns the exact BigInt.
def xa_air_h2l_word_emit_wide(ty, raw, sh, s_op, idx_op, is_i64_idx, rtn, dst, src, st):
    brs = xa_air_h2l_fresh_blk(st)
    sblk = head(brs)
    brj = xa_air_h2l_fresh_blk(tail(brs))
    jblk = head(brj)
    stf = xa_air_h2l_word_fix_check(ty, raw, sh, sblk, src, tail(brj))
    fwr = xa_air_h2l_emit_fresh_attrs("val", "l.fix.word", [[sym("var"), sh]], [["tag0", True]], stf)
    st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fwr)], src), tail(fwr))
    st8 = xa_air_h2l_open_blk(sblk, None, ["cold"], st7)
    boxr = (xa_air_h2l_box_i64_idx(idx_op, st8) if al_truthy(is_i64_idx) else cons(idx_op, st8))
    svr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), rtn], s_op, head(boxr)], tail(boxr))
    st9 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(svr)], src), tail(svr))
    return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st9)

# Check untagged `ui-op` (first byte, then a word's last) against length `n` into a fresh load block, else `tblk`;
# `rebase` re-enters a negative index plus `n` from a cold block. Returns `(load-blk index-param-or-nil . st)`.
def xa_air_h2l_word_bounds_tr(ui_op, n, span, rebase, tblk, src, st):
    brl = xa_air_h2l_fresh_blk(st)
    pr = (xa_air_h2l_fresh_val(tail(brl)) if al_truthy(rebase) else cons(None, tail(brl)))
    st1 = ((
        lambda ar:
            (
                lambda c2:
                    xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c2), head(brl), [head(ar)], tblk, None, src), tail(c2))
            )(xa_air_h2l_emit_fresh("b1", "l.ult", [[sym("var"), head(ar)], [sym("var"), n]], tail(ar)))
    )(xa_air_h2l_emit_fresh("i64", "l.add", [[sym("var"), n], ui_op], tail(pr))) if (al_truthy(rebase) and (not al_eq(xa_air_v_op_tag(ui_op), sym("var")))) else ((
        lambda c1:
            (
                lambda brn:
                    (
                        lambda s0:
                            (
                                lambda ar:
                                    (
                                        lambda c2:
                                            xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c2), head(brl), [head(ar)], tblk, None, src), tail(c2))
                                    )(xa_air_h2l_emit_fresh("b1", "l.ult", [[sym("var"), head(ar)], [sym("var"), n]], tail(ar)))
                            )(xa_air_h2l_emit_fresh("i64", "l.add", [ui_op, [sym("var"), n]], s0))
                    )((
                            lambda __th_1:
                                (
                                    lambda __th_2:
                                        xa_air_h2l_open_blk(head(brn), None, ["cold"], __th_2)
                                )(xa_air_h2l_close_blk(
                                        xa_air_h2l_br_term(head(c1), head(brl), [xa_air_v_op_arg1(ui_op)], head(brn), None, src),
                                        __th_1
                                    ))
                        )(tail(brn)))
            )(xa_air_h2l_fresh_blk(tail(c1)))
    )(xa_air_h2l_emit_fresh("b1", "l.ult", [ui_op, [sym("var"), n]], tail(pr))) if al_truthy(rebase) else (
        lambda c1:
            (
                lambda more:
                    (
                        lambda c2:
                            xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c2), head(brl), None, tblk, None, src), tail(c2))
                    )((
                            cons(head(c1), tail(more))
                            if al_num_eq(span, 1)
                            else (
                                lambda s0:
                                    (
                                        lambda last:
                                            xa_air_h2l_emit_fresh("b1", "l.ult", [[sym("var"), head(last)], [sym("var"), n]], tail(last))
                                    )(xa_air_h2l_emit_fresh("i64", "l.add", [ui_op, [sym("imm-i"), al_wrap((span - 1))]], s0))
                            )((
                                    lambda __th_1:
                                        (
                                            lambda __th_2:
                                                xa_air_h2l_open_blk(head(more), None, None, __th_2)
                                        )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c1), head(more), None, tblk, None, src), __th_1))
                                )(tail(more)))
                        ))
            )(xa_air_h2l_fresh_blk(tail(c1)))
    )(xa_air_h2l_emit_fresh("b1", "l.ult", [ui_op, [sym("var"), n]], tail(pr)))))
    return cons(head(brl), cons(head(pr), st1))

# Unless `skip`, emit the cold block `gblk` of a failed string or index guard: `rtn` on the original operands (a raw
# i64 index boxed, saturating) raises the exact error.
def xa_air_h2l_word_guard_trap(skip, gblk, s_op, idx_op, is_i64_idx, rtn, src, st):
    if al_truthy(skip):
        return st
    else:
        st1 = xa_air_h2l_open_blk(gblk, None, ["cold"], st)
        boxr = (xa_air_h2l_box_i64_idx(idx_op, st1) if al_truthy(is_i64_idx) else cons(idx_op, st1))
        return xa_air_h2l_close_trap_call(rtn, s_op, head(boxr), src, tail(boxr))

# Raw string index operand of a checked read: the constant offset, the raw i64 index, or the untagged fixnum
# index, as `(operand . state)`.
def xa_air_h2l_word_raw_idx(idx_op, is_i64_idx, const_k, st):
    if (not (const_k is None)):
        return cons([sym("imm-i"), const_k], st)
    elif al_truthy(is_i64_idx):
        return cons(idx_op, st)
    else:
        wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", [idx_op], st)
        sr = xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(wir)], [sym("imm-i"), 3]], tail(wir))
        return cons([sym("var"), head(sr)], tail(sr))

# Unsigned bounds check of a span-byte string read at raw index ui-op against the length at +6: the first byte,
# then (span > 1) the last one, since adding span - 1 to an index below the length cannot wrap. Returns the state
# opened in `fblk`, where both held; a failure branches to `sblk`.
def xa_air_h2l_word_bounds(s_op, ui_op, span, fblk, sblk, src, st):
    lr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], s_op, [sym("imm-i"), 6]], st)
    bndr = (
        xa_air_h2l_emit_fresh("b1", "l.ult", [ui_op, [sym("var"), head(lr)]], tail(lr))
        if al_num_eq(span, 1)
        else (
            lambda first:
                (
                    lambda more:
                        (
                            lambda sb:
                                (
                                    lambda last:
                                        xa_air_h2l_emit_fresh("b1", "l.ult", [[sym("var"), head(last)], [sym("var"), head(lr)]], tail(last))
                                )(xa_air_h2l_emit_fresh("i64", "l.add", [ui_op, [sym("imm-i"), al_wrap((span - 1))]], sb))
                        )((
                                lambda __th_1:
                                    (
                                        lambda __th_2:
                                            xa_air_h2l_open_blk(head(more), None, None, __th_2)
                                    )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(first), head(more), None, sblk, None, src), __th_1))
                            )(tail(more)))
                )(xa_air_h2l_fresh_blk(tail(first)))
        )(xa_air_h2l_emit_fresh("b1", "l.ult", [ui_op, [sym("var"), head(lr)]], tail(lr)))
    )
    __th_1 = tail(bndr)
    __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(bndr), fblk, None, sblk, None, src), __th_1)
    return xa_air_h2l_open_blk(fblk, None, None, __th_2)

# Selects the float string load `call.rt` sites lowered inline by xa-air-h2l-word-emit-f64 (two tagged arguments);
# the H-to-L box-elision scan uses the same test, since every such site joins an unboxed f64.
def xa_air_h2l_word_f64_p(cname, args, valtbl):
    return (
        (
            al_bool(al_num_eq(xa_list_len(args), 3)) and
            (
                al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
                al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val")
            )
        )
        if al_truthy(xa_word_rt_f64_p(cname))
        else None
    )

# Load the float at raw index ui-op (constant offset ck when known) as `(f64-var . state)`: one unaligned f64 load,
# an f32 load widened by `l.cvt.f64.f32` (exact), or a byte-swapped i64 bitcast to f64 for the big-endian load.
def xa_air_h2l_word_f64_load(cname, s_op, ui_op, ck, st):
    mty = ("f64" if al_equal(cname, "rt_b_bytes_f64_at") else ("f32" if al_equal(cname, "rt_b_bytes_f32_at") else "i64"))
    lr = (
        xa_air_h2l_emit_fresh(
            mty,
            "l.loadx",
            [[sym("imm-type"), mty], s_op, ui_op, [sym("imm-i"), 1], [sym("imm-i"), 14]],
            st
        )
        if (ck is None)
        else xa_air_h2l_emit_fresh(mty, "l.load", [[sym("imm-type"), mty], s_op, [sym("imm-i"), (14 + ck)]], st)
    )
    if al_equal(mty, "f64"):
        return lr
    elif al_equal(mty, "f32"):
        return xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", [[sym("var"), head(lr)]], tail(lr))
    else:
        sw = xa_air_h2l_emit_fresh("i64", "l.bswap", [[sym("var"), head(lr)]], tail(lr))
        return xa_air_h2l_emit_fresh(
            "f64",
            "l.bitcast",
            [[sym("imm-type"), "f64"], [sym("var"), head(sw)]],
            tail(sw)
        )

# Lowers a float string load inline: string tag and fixnum index guards (each skipped when proven), the unsigned
# bounds check, one load converted to an unboxed f64 and its box, which an f64 consumer elides. A failed check
# calls the runtime routine (cold) for the error, whose boxed result the join unboxes.
def xa_air_h2l_word_emit_f64(cname, args, orig_args, ak1, ak2, kmap, valtbl, blocks, dst, facts, attrs, st):
    s_op = nth(1, args)
    idx_op = nth(2, args)
    ck = xa_air_h2l_const_nonneg_idx(
        idx_op,
        None,
        xa_air_h2l_const_fixnum(idx_op, valtbl, blocks),
        268435450
    )
    kf = (
        True
        if (not (ck is None))
        else (
            True
            if al_equal(ak2, "fix")
            else al_or(
                xa_air_h2l_op_is_kind_p(idx_op, kmap, "fix"),
                lambda: xa_air_h2l_op_known_fix_p(idx_op, valtbl, blocks)
            )
        )
    )
    src = xa_air_h2l_st_src(st)
    brf = xa_air_h2l_fresh_blk(st)
    brs = xa_air_h2l_fresh_blk(tail(brf))
    sblk = head(brs)
    brj = xa_air_h2l_fresh_blk(tail(brs))
    jblk = head(brj)
    st4 = xa_air_h2l_word_str_guards(s_op, idx_op, xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "string"), kf, sblk, src, tail(brj))
    uir = xa_air_h2l_word_raw_idx(idx_op, None, ck, st4)
    st6 = xa_air_h2l_word_bounds(s_op, head(uir), (4 if al_equal(cname, "rt_b_bytes_f32_at") else 8), head(brf), sblk, src, tail(uir))
    fr = xa_air_h2l_word_f64_load(cname, s_op, head(uir), ck, st6)
    st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fr)], src), tail(fr))
    st8 = xa_air_h2l_open_blk(sblk, None, ["cold"], st7)
    svr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), cname], s_op, idx_op], st8)
    uvr = xa_air_h2l_emit_fresh(
        "f64",
        "call.rt",
        [[sym("imm-sym"), "rt_f64_unbox"], [sym("var"), head(svr)]],
        tail(svr)
    )
    st9 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(uvr)], src), tail(uvr))
    fvr = xa_air_h2l_fresh_val(st9)
    st10 = xa_air_h2l_open_blk(jblk, [[head(fvr), "f64", None]], None, tail(fvr))
    return tail(xa_air_h2l_box_f64_to(head(fvr), dst, facts, attrs, st10))

# Selects the `rt_b_f64_to_bits` sites lowered inline (one tagged argument and a destination). The H-to-L
# box-elision scan applies the same test, since such a site reads its operand from `f64-unbox-map` when the
# producer's box was elided.
def xa_air_h2l_word_f2b_p(cname, args, valtbl, dst):
    return (
        al_equal(cname, "rt_b_f64_to_bits") and
        (
            al_bool(al_num_eq(xa_list_len(args), 2)) and
            (al_bool((not (dst is None))) and al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val"))
        )
    )

# Lowers `(f64->bits x)` inline: the unboxed f64 (an elided box's value, a proven f64's payload or a checked box),
# its raw bits by `l.bitcast`, tagged in place when the top four bits are clear. Anything but an f64 (the runtime
# raises) and a pattern from 2^60 up (the runtime returns the exact BigInt) join from a cold `rt_b_f64_to_bits`
# call, which re-boxes an elided operand.
def xa_air_h2l_word_emit_f2b(x_op, kf, dst, st):
    if (al_truthy(kf) and al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st)))):
        fr = xa_air_h2l_unbox_f64_chk(x_op, True, None, xa_air_h2l_st_src(st), st)
        br = xa_air_h2l_emit_fresh(
            "i64",
            "l.bitcast",
            [[sym("imm-type"), "i64"], [sym("var"), head(fr)]],
            tail(fr)
        )
        return xa_word_u64_put_map(dst, head(br), None, tail(br))
    else:
        uv = xa_air_h2l_lookup_unboxed_f64(x_op, st)
        src = xa_air_h2l_st_src(st)
        brs = xa_air_h2l_fresh_blk(st)
        sblk = head(brs)
        brj = xa_air_h2l_fresh_blk(tail(brs))
        jblk = head(brj)
        fr = xa_air_h2l_unbox_f64_chk(x_op, kf, sblk, src, tail(brj))
        br = xa_air_h2l_emit_fresh(
            "i64",
            "l.bitcast",
            [[sym("imm-type"), "i64"], [sym("var"), head(fr)]],
            tail(fr)
        )
        st1 = xa_air_h2l_word_fix_check("u64", head(br), None, sblk, src, tail(br))
        shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(br)], [sym("imm-i"), 3]], st1)
        fwr = xa_air_h2l_emit_fresh_attrs(
            "val",
            "l.fix.word",
            [[sym("var"), head(shr)]],
            [["tag0", True]],
            tail(shr)
        )
        st2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fwr)], src), tail(fwr))
        st3 = xa_air_h2l_open_blk(sblk, None, ["cold"], st2)
        ar = (
            cons(x_op, st3)
            if (uv is None)
            else (
                lambda bx:
                    cons([sym("var"), head(bx)], tail(bx))
            )(xa_air_h2l_box_f64_to(uv, None, None, None, st3))
        )
        cr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), "rt_b_f64_to_bits"], head(ar)], tail(ar))
        st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(cr)], src), tail(cr))
        return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st4)

# Selects the `rt_b_bits_to_f64` sites lowered inline (one tagged argument). The H-to-L box-elision scan uses the
# same test, since every such site joins an unboxed f64 under its (elidable) box.
def xa_air_h2l_word_b2f_p(cname, args, valtbl):
    return (
        al_equal(cname, "rt_b_bits_to_f64") and
        (
            al_bool(al_num_eq(xa_list_len(args), 2)) and
            al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val")
        )
    )

# The BigInt half of the inline `bits->f64`, from its own block: a two-limb BigInt with a non-negative sign (the
# canonical form of every pattern from 2^60 up) is the pattern itself, one 64-bit load of its limbs; any other value
# branches to `sblk`. Returns `(f64-var . state)`.
def xa_air_h2l_word_b2f_big(x_op, w, sblk, src, st):
    tg = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), w], [sym("imm-i"), 7]], st)
    st1 = xa_air_h2l_word_guard("l.eq", [[sym("var"), head(tg)], [sym("imm-i"), 6]], sblk, src, tail(tg))
    nl = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], x_op, [sym("imm-i"), 10]], st1)
    st2 = xa_air_h2l_word_guard("l.eq", [[sym("var"), head(nl)], [sym("imm-i"), 2]], sblk, src, tail(nl))
    sg = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], x_op, [sym("imm-i"), 2]], st2)
    sh = xa_air_h2l_emit_fresh("i64", "l.shr", [[sym("var"), head(sg)], [sym("imm-i"), 63]], tail(sg))
    st3 = xa_air_h2l_word_guard("l.eq", [[sym("var"), head(sh)], [sym("imm-i"), 0]], sblk, src, tail(sh))
    lr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], x_op, [sym("imm-i"), 18]], st3)
    return xa_air_h2l_emit_fresh(
        "f64",
        "l.bitcast",
        [[sym("imm-type"), "f64"], [sym("var"), head(lr)]],
        tail(lr)
    )

# Lowers `(bits->f64 u)` inline: a non-negative fixnum (one test of its tag and sign bits; the sign alone when `kf`
# proves a fixnum) untags to the pattern, a canonical BigInt (xa-air-h2l-word-b2f-big) loads it, and either bitcasts
# to the unboxed f64 its box wraps (elided for an f64 consumer). A negative, oversized or non-integer value joins from
# the cold `rt_b_bits_to_f64` call, which owns the exact range check and the errors.
def xa_air_h2l_word_emit_b2f(x_op, kf, dst, facts, attrs, st):
    u64v = xa_word_u64_lookup_canon(x_op, st)
    if (not (u64v is None)):
        fr = xa_air_h2l_emit_fresh("f64", "l.bitcast", [[sym("imm-type"), "f64"], [sym("var"), u64v]], st)
        return tail(xa_air_h2l_box_f64_to(head(fr), dst, facts, attrs, tail(fr)))
    else:
        src = xa_air_h2l_st_src(st)
        brs = xa_air_h2l_fresh_blk(st)
        sblk = head(brs)
        brb = (cons(sblk, tail(brs)) if al_truthy(kf) else xa_air_h2l_fresh_blk(tail(brs)))
        bblk = head(brb)
        brj = xa_air_h2l_fresh_blk(tail(brb))
        jblk = head(brj)
        wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x_op], tail(brj))
        sg = xa_air_h2l_emit_fresh("i64", "l.shr", [[sym("var"), head(wr)], [sym("imm-i"), 63]], tail(wr))
        tr = (
            cons(head(sg), tail(sg))
            if al_truthy(kf)
            else (
                lambda tg:
                    xa_air_h2l_emit_fresh("i64", "l.or", [[sym("var"), head(tg)], [sym("var"), head(sg)]], tail(tg))
            )(xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(sg)))
        )
        st1 = xa_air_h2l_word_guard("l.eq", [[sym("var"), head(tr)], [sym("imm-i"), 0]], bblk, src, tail(tr))
        rr = xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(wr)], [sym("imm-i"), 3]], st1)
        fr = xa_air_h2l_emit_fresh(
            "f64",
            "l.bitcast",
            [[sym("imm-type"), "f64"], [sym("var"), head(rr)]],
            tail(rr)
        )
        st2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fr)], src), tail(fr))
        st3 = (
            st2
            if al_truthy(kf)
            else (
                lambda gr:
                    xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(gr)], src), tail(gr))
            )(xa_air_h2l_word_b2f_big(x_op, head(wr), sblk, src, xa_air_h2l_open_blk(bblk, None, None, st2)))
        )
        st4 = xa_air_h2l_open_blk(sblk, None, ["cold"], st3)
        svr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), "rt_b_bits_to_f64"], x_op], st4)
        uvr = xa_air_h2l_emit_fresh(
            "f64",
            "call.rt",
            [[sym("imm-sym"), "rt_f64_unbox"], [sym("var"), head(svr)]],
            tail(svr)
        )
        st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(uvr)], src), tail(uvr))
        fvr = xa_air_h2l_fresh_val(st5)
        st6 = xa_air_h2l_open_blk(jblk, [[head(fvr), "f64", None]], None, tail(fvr))
        return tail(xa_air_h2l_box_f64_to(head(fvr), dst, facts, attrs, st6))

# Selects the `rt_b_i64_{popcnt,ctz,clz}` sites lowered inline (one tagged argument and a destination).
def xa_air_h2l_word_bitop_p(cname, args, valtbl, dst):
    return (
        (
            al_bool(al_num_eq(xa_list_len(args), 2)) and
            (al_bool((not (dst is None))) and al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val"))
        )
        if al_truthy(xa_word_rt_bitop_p(cname))
        else None
    )

# Lowers `(i64-popcnt x)` / `(i64-ctz x)` / `(i64-clz x)` inline to native `l.popcnt`/`l.ctz`/`l.clz`.
# Proven fixnums emit zero branches and zero calls; unproven values guard tag 0 and delegate BigInt/errors cold.
def xa_air_h2l_word_emit_bitop(cname, x_op, kf, dst, st):
    lop = xa_word_bitop_lop(cname)
    u64v = xa_word_u64_lookup(x_op, st)
    if (not (u64v is None)):
        br = xa_air_h2l_emit_fresh("i64", lop, [[sym("var"), u64v]], st)
        sr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(br)], [sym("imm-i"), 3]], tail(br))
        return xa_air_h2l_emit_dst(dst, "val", "l.fix.word", [[sym("var"), head(sr)]], [["tag0", True]], tail(sr))
    elif al_truthy(kf):
        wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x_op], st)
        ur = xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(wr)], [sym("imm-i"), 3]], tail(wr))
        br = xa_air_h2l_emit_fresh("i64", lop, [[sym("var"), head(ur)]], tail(ur))
        sr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(br)], [sym("imm-i"), 3]], tail(br))
        return xa_air_h2l_emit_dst(dst, "val", "l.fix.word", [[sym("var"), head(sr)]], [["tag0", True]], tail(sr))
    else:
        src = xa_air_h2l_st_src(st)
        brs = xa_air_h2l_fresh_blk(st)
        sblk = head(brs)
        brj = xa_air_h2l_fresh_blk(tail(brs))
        jblk = head(brj)
        wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x_op], tail(brj))
        tg = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr))
        st1 = xa_air_h2l_word_guard("l.eq", [[sym("var"), head(tg)], [sym("imm-i"), 0]], sblk, src, tail(tg))
        ur = xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(wr)], [sym("imm-i"), 3]], st1)
        br = xa_air_h2l_emit_fresh("i64", lop, [[sym("var"), head(ur)]], tail(ur))
        sr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(br)], [sym("imm-i"), 3]], tail(br))
        fwr = xa_air_h2l_emit_fresh_attrs(
            "val",
            "l.fix.word",
            [[sym("var"), head(sr)]],
            [["tag0", True]],
            tail(sr)
        )
        st2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fwr)], src), tail(fwr))
        st3 = xa_air_h2l_open_blk(sblk, None, ["cold"], st2)
        cr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), cname], x_op], st3)
        st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(cr)], src), tail(cr))
        return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st4)

# Emit exact little-endian load of `width` (2, 4, or 7) bytes from u8-vec `v-op` at raw index `ui-op` or constant
# `const-k`; width 7 composes i32 + i16 + i8 so byte `off + 7` is never read. Returns `(i64-var . state)`.
def xa_air_h2l_word_u8load_raw(v_op, ui_op, const_k, width, st):
    has_ck = al_bool((not (const_k is None)))
    if al_num_eq(width, 2):
        lr = (
            xa_air_h2l_emit_fresh(
                "i16",
                "l.load",
                [[sym("imm-type"), "i16"], v_op, [sym("imm-i"), (11 + const_k)]],
                st
            )
            if al_truthy(has_ck)
            else xa_air_h2l_emit_fresh(
                "i16",
                "l.loadx",
                [[sym("imm-type"), "i16"], v_op, ui_op, [sym("imm-i"), 1], [sym("imm-i"), 11]],
                st
            )
        )
        return xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(lr)]], tail(lr))
    elif al_num_eq(width, 4):
        lr = (
            xa_air_h2l_emit_fresh(
                "i32",
                "l.load",
                [[sym("imm-type"), "i32"], v_op, [sym("imm-i"), (11 + const_k)]],
                st
            )
            if al_truthy(has_ck)
            else xa_air_h2l_emit_fresh(
                "i32",
                "l.loadx",
                [[sym("imm-type"), "i32"], v_op, ui_op, [sym("imm-i"), 1], [sym("imm-i"), 11]],
                st
            )
        )
        return xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(lr)]], tail(lr))
    else:
        l0 = (
            xa_air_h2l_emit_fresh(
                "i32",
                "l.load",
                [[sym("imm-type"), "i32"], v_op, [sym("imm-i"), (11 + const_k)]],
                st
            )
            if al_truthy(has_ck)
            else xa_air_h2l_emit_fresh(
                "i32",
                "l.loadx",
                [[sym("imm-type"), "i32"], v_op, ui_op, [sym("imm-i"), 1], [sym("imm-i"), 11]],
                st
            )
        )
        z0 = xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(l0)]], tail(l0))
        l1 = (
            xa_air_h2l_emit_fresh(
                "i16",
                "l.load",
                [[sym("imm-type"), "i16"], v_op, [sym("imm-i"), (15 + const_k)]],
                tail(z0)
            )
            if al_truthy(has_ck)
            else xa_air_h2l_emit_fresh(
                "i16",
                "l.loadx",
                [[sym("imm-type"), "i16"], v_op, ui_op, [sym("imm-i"), 1], [sym("imm-i"), 15]],
                tail(z0)
            )
        )
        z1 = xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(l1)]], tail(l1))
        s1 = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(z1)], [sym("imm-i"), 32]], tail(z1))
        o1 = xa_air_h2l_emit_fresh("i64", "l.or", [[sym("var"), head(z0)], [sym("var"), head(s1)]], tail(s1))
        l2 = (
            xa_air_h2l_emit_fresh(
                "i8",
                "l.load",
                [[sym("imm-type"), "i8"], v_op, [sym("imm-i"), (17 + const_k)]],
                tail(o1)
            )
            if al_truthy(has_ck)
            else xa_air_h2l_emit_fresh(
                "i8",
                "l.loadx",
                [[sym("imm-type"), "i8"], v_op, ui_op, [sym("imm-i"), 1], [sym("imm-i"), 17]],
                tail(o1)
            )
        )
        z2 = xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(l2)]], tail(l2))
        s2 = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(z2)], [sym("imm-i"), 48]], tail(z2))
        return xa_air_h2l_emit_fresh("i64", "l.or", [[sym("var"), head(o1)], [sym("var"), head(s2)]], tail(s2))

# Checked inline u8-vec little-endian word read (`u8-vec-u{16,32,56}-at`) into fixnum `dst`: bad offsets hit the
# shared `bounds` trap and wrong receivers delegate cold to `rtn`, keeping zero calls and zero joins on the hot path.
def xa_air_h2l_word_emit_u8load(v_op, idx_op, known_v, known_fix, const_k, width, rtn, dst, st):
    src = xa_air_h2l_st_src(st)
    has_ck = al_bool((not (const_k is None)))
    brg = (cons(None, st) if al_truthy(known_v) else xa_air_h2l_fresh_blk(st))
    brt = xa_air_h2l_ensure_type_trap_blk("bounds", src, tail(brg))
    tblk = head(brt)
    st1 = (
        tail(brt)
        if al_truthy(known_v)
        else xa_air_h2l_emit_subtag_guard(v_op, 248, head(brg), src, tail(brt))
    )
    st2 = (
        st1
        if (al_truthy(has_ck) or al_truthy(known_fix))
        else xa_air_h2l_emit_fix_guard(idx_op, tblk, src, st1)
    )
    uir = xa_air_h2l_word_raw_idx(idx_op, None, const_k, st2)
    lr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], v_op, [sym("imm-i"), 3]],
        tail(uir)
    )
    cr = (
        (
            lambda c1:
                (
                    lambda brl:
                        cons(
                            head(brl),
                            cons(
                                None,
                                xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c1), head(brl), None, tblk, None, src), tail(brl))
                            )
                        )
                )(xa_air_h2l_fresh_blk(tail(c1)))
        )(xa_air_h2l_emit_fresh(
                "b1",
                "l.ult",
                [[sym("imm-i"), (const_k + (width - 1))], [sym("var"), head(lr)]],
                tail(lr)
            ))
        if al_truthy(has_ck)
        else xa_air_h2l_word_bounds_tr(head(uir), head(lr), width, None, tblk, src, tail(lr))
    )
    st5 = xa_air_h2l_finish_local_trap_blk("bounds", tblk, src, tail(tail(cr)))
    st6 = (
        st5
        if al_truthy(known_v)
        else xa_air_h2l_close_trap_call(
            rtn,
            v_op,
            idx_op,
            src,
            xa_air_h2l_open_blk(head(brg), None, ["cold"], st5)
        )
    )
    st7 = xa_air_h2l_open_blk(head(cr), None, None, st6)
    zr = xa_air_h2l_word_u8load_raw(v_op, head(uir), const_k, width, st7)
    shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(zr)], [sym("imm-i"), 3]], tail(zr))
    return xa_air_h2l_emit_dst(
        dst,
        "val",
        "l.fix.word",
        [[sym("var"), head(shr)]],
        [["tag0", True]],
        tail(shr)
    )

# Emit exact little-endian store of the low `width` (2, 4, or 7) bytes of `raw-op` into u8-vec `v-op` at raw index
# `ui-op` or constant `const-k`; width 7 uses exact 4+2+1 stores so byte `off + 7` is never touched.
def xa_air_h2l_word_u8set_store(v_op, ui_op, const_k, raw_op, width, st):
    has_ck = al_bool((not (const_k is None)))
    if al_num_eq(width, 2):
        t16 = xa_air_h2l_emit_fresh("i16", "l.trunc", [[sym("imm-type"), "i16"], raw_op], st)
        if al_truthy(has_ck):
            return xa_air_h2l_emit_facts(
                None,
                "l.store",
                [[sym("imm-type"), "i16"], v_op, [sym("imm-i"), (11 + const_k)], [sym("var"), head(t16)]],
                None,
                None,
                tail(t16)
            )
        else:
            return xa_air_h2l_emit_facts(
                None,
                "l.storex",
                [
                    [sym("imm-type"), "i16"],
                    v_op,
                    ui_op,
                    [sym("imm-i"), 1],
                    [sym("imm-i"), 11],
                    [sym("var"), head(t16)]
                ],
                None,
                None,
                tail(t16)
            )
    elif al_num_eq(width, 4):
        t32 = xa_air_h2l_emit_fresh("i32", "l.trunc", [[sym("imm-type"), "i32"], raw_op], st)
        if al_truthy(has_ck):
            return xa_air_h2l_emit_facts(
                None,
                "l.store",
                [[sym("imm-type"), "i32"], v_op, [sym("imm-i"), (11 + const_k)], [sym("var"), head(t32)]],
                None,
                None,
                tail(t32)
            )
        else:
            return xa_air_h2l_emit_facts(
                None,
                "l.storex",
                [
                    [sym("imm-type"), "i32"],
                    v_op,
                    ui_op,
                    [sym("imm-i"), 1],
                    [sym("imm-i"), 11],
                    [sym("var"), head(t32)]
                ],
                None,
                None,
                tail(t32)
            )
    else:
        t32 = xa_air_h2l_emit_fresh("i32", "l.trunc", [[sym("imm-type"), "i32"], raw_op], st)
        s1 = (
            xa_air_h2l_emit_facts(
                None,
                "l.store",
                [[sym("imm-type"), "i32"], v_op, [sym("imm-i"), (11 + const_k)], [sym("var"), head(t32)]],
                None,
                None,
                tail(t32)
            )
            if al_truthy(has_ck)
            else xa_air_h2l_emit_facts(
                None,
                "l.storex",
                [
                    [sym("imm-type"), "i32"],
                    v_op,
                    ui_op,
                    [sym("imm-i"), 1],
                    [sym("imm-i"), 11],
                    [sym("var"), head(t32)]
                ],
                None,
                None,
                tail(t32)
            )
        )
        r32 = xa_air_h2l_emit_fresh("i64", "l.shr", [raw_op, [sym("imm-i"), 32]], s1)
        t16 = xa_air_h2l_emit_fresh(
            "i16",
            "l.trunc",
            [[sym("imm-type"), "i16"], [sym("var"), head(r32)]],
            tail(r32)
        )
        s2 = (
            xa_air_h2l_emit_facts(
                None,
                "l.store",
                [[sym("imm-type"), "i16"], v_op, [sym("imm-i"), (15 + const_k)], [sym("var"), head(t16)]],
                None,
                None,
                tail(t16)
            )
            if al_truthy(has_ck)
            else xa_air_h2l_emit_facts(
                None,
                "l.storex",
                [
                    [sym("imm-type"), "i16"],
                    v_op,
                    ui_op,
                    [sym("imm-i"), 1],
                    [sym("imm-i"), 15],
                    [sym("var"), head(t16)]
                ],
                None,
                None,
                tail(t16)
            )
        )
        r48 = xa_air_h2l_emit_fresh("i64", "l.shr", [raw_op, [sym("imm-i"), 48]], s2)
        t8 = xa_air_h2l_emit_fresh(
            "i8",
            "l.trunc",
            [[sym("imm-type"), "i8"], [sym("var"), head(r48)]],
            tail(r48)
        )
        if al_truthy(has_ck):
            return xa_air_h2l_emit_facts(
                None,
                "l.store",
                [[sym("imm-type"), "i8"], v_op, [sym("imm-i"), (17 + const_k)], [sym("var"), head(t8)]],
                None,
                None,
                tail(t8)
            )
        else:
            return xa_air_h2l_emit_facts(
                None,
                "l.storex",
                [
                    [sym("imm-type"), "i8"],
                    v_op,
                    ui_op,
                    [sym("imm-i"), 1],
                    [sym("imm-i"), 17],
                    [sym("var"), head(t8)]
                ],
                None,
                None,
                tail(t8)
            )

# Inline affine FBIP u8-vec word store (`rt_fbip_u8_vec_set_u{16,32,56}`), structured for `xa-air-opt-pwf` writable-flag
# threading: checks sandbox != 2, subtag 248 (when unproven), `rt_w1d_vec_writable`, overflow-safe bounds, and fixnum
# value BEFORE any byte store; non-writable, sandboxed, or invalid calls delegate cold to the runtime entry.
def xa_air_h2l_word_emit_u8set(width, args, known_v, known_i, known_x, const_k, dst, st):
    v = nth(1, args)
    idx = nth(2, args)
    x = nth(3, args)
    has_ck = al_bool((not (const_k is None)))
    src = xa_air_h2l_st_src(st)
    slow = xa_air_h2l_fresh_blk(st)
    fail = head(slow)
    join = xa_air_h2l_fresh_blk(tail(slow))
    sbm = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
        tail(join)
    )
    s0 = xa_air_h2l_word_guard("l.ne", [[sym("var"), head(sbm)], [sym("imm-i"), 2]], fail, src, tail(sbm))
    s1 = (s0 if al_truthy(known_v) else xa_air_h2l_emit_subtag_guard(v, 248, fail, src, s0))
    s3 = xa_air_h2l_word_owner_guard(v, fail, src, s1)
    s4 = (
        s3
        if (al_truthy(has_ck) or al_truthy(known_i))
        else xa_air_h2l_emit_fix_guard(idx, fail, src, s3)
    )
    lenr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], v, [sym("imm-i"), 3]], s4)
    br = (
        cons(
            None,
            xa_air_h2l_word_guard("l.ult", [[sym("imm-i"), (const_k + (width - 1))], [sym("var"), head(lenr)]], fail, src, tail(lenr))
        )
        if al_truthy(has_ck)
        else (
            lambda iw:
                (
                    lambda ui:
                        (
                            lambda sb1:
                                (
                                    lambda lim:
                                        cons(
                                            [sym("var"), head(ui)],
                                            xa_air_h2l_word_guard("l.ult", [[sym("var"), head(ui)], [sym("var"), head(lim)]], fail, src, tail(lim))
                                        )
                                )(xa_air_h2l_emit_fresh("i64", "l.sub", [[sym("var"), head(lenr)], [sym("imm-i"), (width - 1)]], sb1))
                        )(xa_air_h2l_word_guard("l.ule", [[sym("imm-i"), (width - 1)], [sym("var"), head(lenr)]], fail, src, tail(ui)))
                )(xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(iw)], [sym("imm-i"), 3]], tail(iw)))
        )(xa_air_h2l_emit_fresh("i64", "l.val.bits", [idx], tail(lenr)))
    )
    s6 = (tail(br) if al_truthy(known_x) else xa_air_h2l_emit_fix_guard(x, fail, src, tail(br)))
    xw = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x], s6)
    raw = xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(xw)], [sym("imm-i"), 3]], tail(xw))
    s7 = xa_air_h2l_word_u8set_store(v, head(br), const_k, [sym("var"), head(raw)], width, tail(raw))
    s8 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), [xa_air_v_op_arg1(v)], src), s7)
    s9 = xa_air_h2l_open_blk(fail, None, ["cold"], s8)
    ret = xa_air_h2l_emit_fresh("val", "call.rt", args, s9)
    s10 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), [head(ret)], src), tail(ret))
    return xa_air_h2l_open_blk(head(join), [[dst, "val", None]], None, s10)

# Closed-world result kind of runtime label `rtn`: AIR-H proven fact, else `"int"` for exact-int u64/word ops.
def xa_word_u64_cw_rt_kind(rtn):
    fk = xa_air_l_cw_fact_kind(xa_air_opt_h_rt_proven_fact(rtn))
    if (not al_eq(fk, sym("none"))):
        return fk
    elif (al_truthy(xa_word_u64_canon_rt_p(rtn)) or
        al_truthy(xa_str_in(
            rtn,
            "rt_b_u64_to_i64",
            "rt_b_bytes_u64_at",
            "rt_b_bytes_i64_at",
            "rt_b_f64_to_bits",
            "rt_b_bytes_xxh64",
            "rt_b_i64_vec_ref"
        ))):
        return "int"
    else:
        return sym("none")

# Closure descriptor specs for all 25 u64 builtins (`xa-air-rt-bclo-table-b`).
def xa_word_u64_bclo_specs():
    return [
        ["u64", 1],
        ["u64_to_i64", 1],
        ["u64_not", 1],
        ["u64_bswap", 1],
        ["u64_add", 2],
        ["u64_sub", 2],
        ["u64_mul", 2],
        ["u64_mulhi", 2],
        ["u64_div", 2],
        ["u64_rem", 2],
        ["u64_add_carry", 2],
        ["u64_sub_borrow", 2],
        ["u64_and", 2],
        ["u64_or", 2],
        ["u64_xor", 2],
        ["u64_shl", 2],
        ["u64_shr", 2],
        ["u64_sar", 2],
        ["u64_rotl", 2],
        ["u64_rotr", 2],
        ["u64_eq", 2],
        ["u64_lt", 2],
        ["u64_le", 2],
        ["u64_gt", 2],
        ["u64_ge", 2]
    ]

# Unary u64 runtime labels (`u64`, `u64->i64`, `u64-not`, `u64-bswap`).
def xa_word_u64_rt1_p(rtn):
    return xa_str_in(rtn, "rt_b_u64", "rt_b_u64_to_i64", "rt_b_u64_not", "rt_b_u64_bswap")

# Binary u64 runtime labels (arithmetic, mulhi, div/rem, carry/borrow, bitwise, shifts, rotates, compares).
def xa_word_u64_rt2_p(rtn):
    return xa_str_in(
        rtn,
        "rt_b_u64_add",
        "rt_b_u64_sub",
        "rt_b_u64_mul",
        "rt_b_u64_mulhi",
        "rt_b_u64_div",
        "rt_b_u64_rem",
        "rt_b_u64_add_carry",
        "rt_b_u64_sub_borrow",
        "rt_b_u64_and",
        "rt_b_u64_or",
        "rt_b_u64_xor",
        "rt_b_u64_shl",
        "rt_b_u64_shr",
        "rt_b_u64_sar",
        "rt_b_u64_rotl",
        "rt_b_u64_rotr",
        "rt_b_u64_eq",
        "rt_b_u64_lt",
        "rt_b_u64_le",
        "rt_b_u64_gt",
        "rt_b_u64_ge"
    )

# True for any u64 runtime builtin label (unary or binary).
def xa_word_u64_rt_p(rtn):
    return al_or(xa_word_u64_rt1_p(rtn), lambda: xa_word_u64_rt2_p(rtn))

# True for u64 runtime labels that produce a canonical unsigned 64-bit exact integer in `[0, 2^64 - 1]`.
def xa_word_u64_canon_rt_p(rtn):
    return xa_str_in(
        rtn,
        "rt_b_u64",
        "rt_b_u64_not",
        "rt_b_u64_bswap",
        "rt_b_u64_add",
        "rt_b_u64_sub",
        "rt_b_u64_mul",
        "rt_b_u64_mulhi",
        "rt_b_u64_div",
        "rt_b_u64_rem",
        "rt_b_u64_add_carry",
        "rt_b_u64_sub_borrow",
        "rt_b_u64_and",
        "rt_b_u64_or",
        "rt_b_u64_xor",
        "rt_b_u64_shl",
        "rt_b_u64_shr",
        "rt_b_u64_sar",
        "rt_b_u64_rotl",
        "rt_b_u64_rotr"
    )

# AIR-L binary ALU opcode for a u64 runtime label, or nil.
def xa_word_u64_bin_lop(rtn):
    if al_equal(rtn, "rt_b_u64_add"):
        return "l.add"
    elif al_equal(rtn, "rt_b_u64_sub"):
        return "l.sub"
    elif al_equal(rtn, "rt_b_u64_mul"):
        return "l.mul"
    elif al_equal(rtn, "rt_b_u64_mulhi"):
        return "l.umulh"
    elif al_equal(rtn, "rt_b_u64_and"):
        return "l.and"
    elif al_equal(rtn, "rt_b_u64_or"):
        return "l.or"
    elif al_equal(rtn, "rt_b_u64_xor"):
        return "l.xor"
    elif al_equal(rtn, "rt_b_u64_shl"):
        return "l.shl"
    elif al_equal(rtn, "rt_b_u64_shr"):
        return "l.shr"
    elif al_equal(rtn, "rt_b_u64_sar"):
        return "l.sar"
    else:
        return None

# AIR-L unsigned comparison opcode for a u64 compare runtime label, or nil.
def xa_word_u64_cmp_lop(rtn):
    if al_equal(rtn, "rt_b_u64_eq"):
        return "l.eq"
    elif al_equal(rtn, "rt_b_u64_lt"):
        return "l.ult"
    elif al_equal(rtn, "rt_b_u64_le"):
        return "l.ule"
    elif al_equal(rtn, "rt_b_u64_gt"):
        return "l.ugt"
    elif al_equal(rtn, "rt_b_u64_ge"):
        return "l.uge"
    else:
        return None

# Wrap any exact integer `n` into signed two's-complement 64-bit `[-2^63, 2^63 - 1]` for AIR-L `imm-i`.
def xa_word_u64_norm_i64(n):
    u = (n % 18446744073709551616)
    if (u >= 9223372036854775808):
        return (u - 18446744073709551616)
    else:
        return u

# Extract a compile-time 64-bit signed integer `(t . i64)` from an AIR-H operand (`imm-i`, or `h.const` of
# `imm-i` / interned `bigint` datum in `dkmap`), or nil.
def xa_word_u64_const_i64(opnd, valtbl, blocks, dkmap):
    tg = xa_air_v_op_tag(opnd)
    if al_eq(tg, sym("imm-i")):
        n = xa_air_v_op_arg1(opnd)
        if (numberp(n) and (f64p(n) is None)):
            return cons(True, xa_word_u64_norm_i64(n))
        else:
            return None
    elif al_eq(tg, sym("var")):
        ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl)
        if ((ve is None) or
            (not al_equal(str(nth(5, ve)), "h.const")) or
            (not numberp(nth(3, ve))) or
            (not numberp(nth(4, ve))) or
            (nth(3, ve) < 0) or
            (nth(4, ve) < 0)):
            return None
        else:
            dins = xa_air_v_inst_at(xa_air_blk_insts(xa_air_v_blk_at(blocks, nth(3, ve))), nth(4, ve))
            iargs = xa_air_inst_args(dins)
            a0 = (head(iargs) if pairp(iargs) else None)
            atg = xa_air_v_op_tag(a0)
            if al_eq(atg, sym("imm-i")):
                n = xa_air_v_op_arg1(a0)
                if (numberp(n) and (f64p(n) is None)):
                    return cons(True, xa_word_u64_norm_i64(n))
                else:
                    return None
            elif al_eq(atg, sym("imm-data")):
                v = xa_sb_get_val(("$i:" + str(xa_air_v_op_arg1(a0))), dkmap)
                if (numberp(v) and (f64p(v) is None)):
                    return cons(True, v)
                else:
                    return None
            else:
                return None
    else:
        return None

# Classify a compile-time constant operand in canonical unsigned `[0, 2^64 - 1]`: `'fix` (`< 2^60`), `'big`
# (`2^60 <= v < 2^64`), or nil for negative/wider/non-constant operands.
def xa_word_u64_const_canon(opnd, valtbl, blocks, dkmap):
    tg = xa_air_v_op_tag(opnd)
    if al_eq(tg, sym("imm-i")):
        n = xa_air_v_op_arg1(opnd)
        if (numberp(n) and (f64p(n) is None) and (n >= 0) and (n < 1152921504606846976)):
            return sym("fix")
        else:
            return None
    elif al_eq(tg, sym("var")):
        ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl)
        if ((ve is None) or
            (not al_equal(str(nth(5, ve)), "h.const")) or
            (not numberp(nth(3, ve))) or
            (not numberp(nth(4, ve))) or
            (nth(3, ve) < 0) or
            (nth(4, ve) < 0)):
            return None
        else:
            dins = xa_air_v_inst_at(xa_air_blk_insts(xa_air_v_blk_at(blocks, nth(3, ve))), nth(4, ve))
            iargs = xa_air_inst_args(dins)
            a0 = (head(iargs) if pairp(iargs) else None)
            atg = xa_air_v_op_tag(a0)
            if al_eq(atg, sym("imm-i")):
                n = xa_air_v_op_arg1(a0)
                if (numberp(n) and (f64p(n) is None) and (n >= 0) and (n < 1152921504606846976)):
                    return sym("fix")
                else:
                    return None
            elif al_eq(atg, sym("imm-data")):
                if al_truthy(xa_sb_has_p(("$u:" + str(xa_air_v_op_arg1(a0))), dkmap)):
                    return sym("big")
                else:
                    return None
            else:
                return None
    else:
        return None

# Record raw `i64` SSA vreg `rvar` in `u64-unbox-map` under `dst`: bare string for canonical `[0, 2^64 - 1]`
# producers (`signed-p` = nil), or `(rvar . 'signed)` for signed `[-2^63, 2^63 - 1]` producers (`u64->i64`,
# `bytes-i64-at`, `i64-vec-ref`). An unboxed consumer may skip only the domain checks guaranteed by its kind.
def xa_word_u64_put_map(dst, rvar, signed_p, st):
    return xa_air_h2l_st_set_u64map(
        st,
        xa_sb_put(
            dst,
            (cons(rvar, sym("signed")) if al_truthy(signed_p) else rvar),
            xa_air_h2l_st_u64map(st)
        )
    )

# Look up an already-live raw `i64` SSA vreg for `val` operand `x-op` in `u64-unbox-map` (any domain kind), else nil.
def xa_word_u64_lookup(x_op, st):
    if al_eq(xa_air_v_op_tag(x_op), sym("var")):
        e = xa_sb_get_val(xa_air_v_op_arg1(x_op), xa_air_h2l_st_u64map(st))
        if stringp(e):
            return e
        elif pairp(e):
            return head(e)
        else:
            return None
    else:
        return None

# Look up a canonical `[0, 2^64 - 1]` raw `i64` vreg for `x-op` (for range-checked unsigned consumers like `bits->f64`).
def xa_word_u64_lookup_canon(x_op, st):
    if al_eq(xa_air_v_op_tag(x_op), sym("var")):
        e = xa_sb_get_val(xa_air_v_op_arg1(x_op), xa_air_h2l_st_u64map(st))
        if stringp(e):
            return e
        else:
            return None
    else:
        return None

# Look up a signed `[-2^63, 2^63 - 1]` raw `i64` vreg for `x-op` (for range-checked signed consumers like `i64-vec-set`).
def xa_word_u64_lookup_signed(x_op, st):
    if al_eq(xa_air_v_op_tag(x_op), sym("var")):
        e = xa_sb_get_val(xa_air_v_op_arg1(x_op), xa_air_h2l_st_u64map(st))
        if pairp(e):
            return head(e)
        else:
            return None
    else:
        return None

# True when `blocks[b..nb-1]` contains at least one `call.rt` to a `u64` runtime builtin.
def xa_word_u64_has_call_blks(blocks, b, nb):
    if (b >= nb):
        return None
    elif al_truthy(xa_word_u64_has_call_insts(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, al_len(xa_air_blk_insts(al_vec_ref(blocks, b))))):
        return True
    else:
        return xa_word_u64_has_call_blks(blocks, al_wrap((b + 1)), nb)

# True when `insts[i..n-1]` contains a `call.rt` to a `u64` runtime builtin.
def xa_word_u64_has_call_insts(insts, i, n):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        if (al_equal(op, "call.rt") and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
            al_truthy(xa_word_u64_rt_p(str(xa_air_v_op_arg1(head(args)))))):
            return True
        else:
            return xa_word_u64_has_call_insts(insts, al_wrap((i + 1)), n)

# True when `fn`'s blocks are free of handlers, regions, `h.case` and `wproof` attributes so peeling is sound.
def xa_word_u64_peel_clean_blks(blocks, b, nb):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
            (not al_truthy(xa_word_u64_peel_clean_insts(insts, 0, al_len(insts))))):
            return None
        else:
            return xa_word_u64_peel_clean_blks(blocks, al_wrap((b + 1)), nb)

# True when `insts[i..n-1]` contains no catch/arena/case ops or instruction-level `blk-ref`s.
def xa_word_u64_peel_clean_insts(insts, i, n):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        if (al_equal(op, "h.arena.enter") or
            al_equal(op, "h.arena.exit") or
            al_equal(op, "h.catch.enter") or
            al_equal(op, "h.catch.exit") or
            al_equal(op, "h.case") or
            (not (xa_air_v_get_attr(xa_air_inst_attrs(ins), "wproof") is None)) or
            (al_len(xa_air_h2l_mark_inst_blkrefs(args, {})) > 0)):
            return None
        else:
            return xa_word_u64_peel_clean_insts(insts, al_wrap((i + 1)), n)

# Collect all incoming edge argument lists to `target` from terminators of `blocks[b..nb-1]`.
def xa_word_u64_peel_edges(blocks, b, nb, target, acc):
    if (b >= nb):
        return acc
    else:
        term = xa_air_blk_term(al_vec_ref(blocks, b))
        return xa_word_u64_peel_edges(blocks, al_wrap((b + 1)), nb, target, (acc if (term is None) else xa_word_u64_peel_term_edges(xa_air_term_args(term), target, acc)))

# Collect `blk-ref` argument lists targeting `target` inside a terminator operand list.
def xa_word_u64_peel_term_edges(ops, target, acc):
    if (ops is None):
        return acc
    else:
        o = head(ops)
        if (pairp(o) and al_eq(head(o), sym("blk-ref")) and al_equal(nth(1, o), target)):
            return xa_word_u64_peel_term_edges(tail(ops), target, cons(nth(2, o), acc))
        elif (pairp(o) and al_eq(head(o), sym("sw-arm"))):
            return xa_word_u64_peel_term_edges(cons(nth(2, o), tail(ops)), target, acc)
        else:
            return xa_word_u64_peel_term_edges(tail(ops), target, acc)

# True when `vname` is defined by a canonical `u64` producer call in `blocks`.
def xa_word_u64_peel_prod_p(vname, valtbl, blocks):
    ve = xa_air_v_val_entry(vname, valtbl)
    if ((ve is None) or
        (not numberp(nth(3, ve))) or
        (not numberp(nth(4, ve))) or
        (nth(3, ve) < 0) or
        (nth(4, ve) < 0)):
        return None
    else:
        ins = xa_air_v_inst_at(xa_air_blk_insts(xa_air_v_blk_at(blocks, nth(3, ve))), nth(4, ve))
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        return (
            (
                (
                    al_or(
                        xa_word_u64_canon_rt_p(str(xa_air_v_op_arg1(head(args)))),
                        lambda: al_equal(str(xa_air_v_op_arg1(head(args))), "rt_b_bytes_u64_at")
                    )
                    if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
                    else None
                )
                if pairp(args)
                else None
            )
            if al_equal(op, "call.rt")
            else None
        )

# True when parameter `j` (`pnm`) receives only canonical u64 producers/constants/self across all back-edges `edges`,
# with at least one real `u64` producer edge.
def xa_word_u64_peel_param_ok(edges, j, pnm, valtbl, blocks, dkmap, saw_prod):
    if (edges is None):
        return saw_prod
    else:
        args = head(edges)
        a = (nth(j, args) if (j < xa_list_len(args)) else None)
        tg = xa_air_v_op_tag(a)
        if (a is None):
            return None
        elif (not (xa_word_u64_const_canon(a, valtbl, blocks, dkmap) is None)):
            return xa_word_u64_peel_param_ok(tail(edges), j, pnm, valtbl, blocks, dkmap, saw_prod)
        elif (al_eq(tg, sym("var")) and al_equal(xa_air_v_op_arg1(a), pnm)):
            return xa_word_u64_peel_param_ok(tail(edges), j, pnm, valtbl, blocks, dkmap, saw_prod)
        elif (al_eq(tg, sym("var")) and
            al_truthy(xa_word_u64_peel_prod_p(xa_air_v_op_arg1(a), valtbl, blocks))):
            return xa_word_u64_peel_param_ok(tail(edges), j, pnm, valtbl, blocks, dkmap, True)
        else:
            return None

# True when parameter `j` (`pnm`) of `b1` needs entry-iteration peeling because `entry-args[j]` from a preheader
# block 0 is neither a canonical `u64` constant nor a canonical `u64` producer (otherwise Pass B already unboxes it).
# local
def xa_word_u64_peel_entry_needs_p(entry_args, j, valtbl, blocks, dkmap):
    if (entry_args is None):
        return True
    else:
        a = (nth(j, entry_args) if (j < xa_list_len(entry_args)) else None)
        tg = xa_air_v_op_tag(a)
        return (
            al_bool((not (a is None))) and
            (
                al_bool((xa_word_u64_const_canon(a, valtbl, blocks, dkmap) is None)) and
                al_bool((not (al_eq(tg, sym("var")) and
                    al_truthy(xa_word_u64_peel_prod_p(xa_air_v_op_arg1(a), valtbl, blocks)))))
            )
        )

# True when at least one `val` parameter of the loop header satisfies `xa-word-u64-peel-param-ok` and needs peeling.
def xa_word_u64_peel_any_param(ps, j, edges, entry_args, valtbl, blocks, dkmap):
    if (ps is None):
        return None
    else:
        p = head(ps)
        if (al_equal(str(nth(1, p)), "val") and
            al_truthy(xa_word_u64_peel_param_ok(edges, j, nth(0, p), valtbl, blocks, dkmap, None)) and
            al_truthy(xa_word_u64_peel_entry_needs_p(entry_args, j, valtbl, blocks, dkmap))):
            return True
        else:
            return xa_word_u64_peel_any_param(tail(ps), al_wrap((j + 1)), edges, entry_args, valtbl, blocks, dkmap)

# Pick a collision-free clone suffix `_u<k>` disjoint from all names in `valtbl` and `blkidx`.
def xa_word_u64_peel_sfx(k, valtbl, blkidx):
    s = ("_u" + number_to_string(k))
    if (al_truthy(xa_word_u64_peel_sfx_free_p(map_keys(valtbl), s)) and
        al_truthy(xa_word_u64_peel_sfx_free_p(map_keys(blkidx), s))):
        return s
    else:
        return xa_word_u64_peel_sfx(al_wrap((k + 1)), valtbl, blkidx)

# True when no string in `ks` ends with suffix `s`.
def xa_word_u64_peel_sfx_free_p(ks, s):
    if (ks is None):
        return True
    elif al_truthy((
        lambda k, ls:
            (
                (string_eq_at(k, al_wrap((al_len(k) - ls)), s) if (al_len(k) >= ls) else None)
                if stringp(k)
                else None
            )
    )(head(ks), al_len(s))):
        return None
    else:
        return xa_word_u64_peel_sfx_free_p(tail(ks), s)

# Build `(bmap . vmap)` renaming every block name, block parameter and instruction destination in `blocks[b..nb-1]`.
def xa_word_u64_peel_maps(blocks, b, nb, sfx, bmap, vmap):
    if (b >= nb):
        return cons(bmap, vmap)
    else:
        blk = al_vec_ref(blocks, b)
        bn = xa_air_blk_name(blk)
        bm1 = xa_sb_put(bn, (bn + sfx), bmap)
        vm1 = xa_word_u64_peel_add_ps(xa_air_blk_params(blk), sfx, vmap)
        insts = xa_air_blk_insts(blk)
        vm2 = xa_word_u64_peel_add_is(insts, 0, al_len(insts), sfx, vm1)
        return xa_word_u64_peel_maps(blocks, al_wrap((b + 1)), nb, sfx, bm1, vm2)

# Add renamed block parameters to `vmap`.
def xa_word_u64_peel_add_ps(ps, sfx, vmap):
    if (ps is None):
        return vmap
    else:
        return xa_word_u64_peel_add_ps(tail(ps), sfx, xa_sb_put(nth(0, head(ps)), (nth(0, head(ps)) + sfx), vmap))

# Add renamed instruction destinations in `insts[i..n-1]` to `vmap`.
def xa_word_u64_peel_add_is(insts, i, n, sfx, vmap):
    if (i >= n):
        return vmap
    else:
        return xa_word_u64_peel_add_is(insts, al_wrap((i + 1)), n, sfx, xa_word_u64_peel_add_ds(xa_air_inst_dsts(al_vec_ref(insts, i)), sfx, vmap))

# Add renamed destinations `ds` to `vmap`.
def xa_word_u64_peel_add_ds(ds, sfx, vmap):
    if (ds is None):
        return vmap
    else:
        return xa_word_u64_peel_add_ds(tail(ds), sfx, xa_sb_put(nth(0, head(ds)), (nth(0, head(ds)) + sfx), vmap))

# Rename peer references inside fact list `fs` through `vmap` (dropping any peer fact whose peer is absent).
def xa_word_u64_peel_facts(fs, vmap, acc):
    if (fs is None):
        return reverse(acc)
    else:
        f = head(fs)
        if (not al_truthy(xa_air_fact_peer_p(f))):
            return xa_word_u64_peel_facts(tail(fs), vmap, cons(f, acc))
        elif al_equal(head(f), "len-of"):
            nv = xa_sb_get_val(nth(1, f), vmap)
            return xa_word_u64_peel_facts(tail(fs), vmap, (acc if (nv is None) else cons(["len-of", nv], acc)))
        else:
            return xa_word_u64_peel_facts(tail(fs), vmap, acc)

# Rename a flat operand list (no nested `blk-ref`/`sw-arm`, e.g., `blk-ref` argument list) through `vmap`.
def xa_word_u64_peel_vops(ops, vmap, acc):
    if (ops is None):
        return reverse(acc)
    else:
        o = head(ops)
        return xa_word_u64_peel_vops(tail(ops), vmap, cons(
            (
                (lambda nv: (o if (nv is None) else [sym("var"), nv]))(xa_sb_get_val(nth(1, o), vmap))
                if (pairp(o) and al_eq(head(o), sym("var")))
                else o
            ),
            acc
        ))

# Rename one `blk-ref` operand through `bmap`/`vmap` (`full-p` = clone; nil = redirect `e-name` only).
def xa_word_u64_peel_bref(o, bmap, vmap, e_name, full_p):
    tn = nth(1, o)
    nt = (xa_sb_get_val(tn, bmap) if (al_truthy(full_p) or al_equal(tn, e_name)) else tn)
    na = (xa_word_u64_peel_vops(nth(2, o), vmap, None) if al_truthy(full_p) else nth(2, o))
    return [sym("blk-ref"), (tn if (nt is None) else nt), na]

# Rename operand list `ops` through `bmap` and `vmap` (`full-p` = clone; nil = redirect `e-name` only).
def xa_word_u64_peel_ops(ops, bmap, vmap, e_name, full_p, acc):
    if (ops is None):
        return reverse(acc)
    else:
        o = head(ops)
        if (al_truthy(full_p) and pairp(o) and al_eq(head(o), sym("var"))):
            nv = xa_sb_get_val(nth(1, o), vmap)
            return xa_word_u64_peel_ops(tail(ops), bmap, vmap, e_name, full_p, cons((o if (nv is None) else [sym("var"), nv]), acc))
        elif (pairp(o) and al_eq(head(o), sym("blk-ref"))):
            return xa_word_u64_peel_ops(tail(ops), bmap, vmap, e_name, full_p, cons(xa_word_u64_peel_bref(o, bmap, vmap, e_name, full_p), acc))
        elif (pairp(o) and al_eq(head(o), sym("sw-arm"))):
            return xa_word_u64_peel_ops(tail(ops), bmap, vmap, e_name, full_p, cons([sym("sw-arm"), nth(1, o), xa_word_u64_peel_bref(nth(2, o), bmap, vmap, e_name, full_p)], acc))
        else:
            return xa_word_u64_peel_ops(tail(ops), bmap, vmap, e_name, full_p, cons(o, acc))

# Clone block parameter list `ps` through `vmap`.
def xa_word_u64_peel_ps(ps, vmap, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        nv = xa_sb_get_val(nth(0, p), vmap)
        return xa_word_u64_peel_ps(tail(ps), vmap, cons(
            [(nth(0, p) if (nv is None) else nv), nth(1, p), xa_word_u64_peel_facts(nth(2, p), vmap, None)],
            acc
        ))

# Convert an instruction vector `v[i..n-1]` into a plain list for `xa-air-l-build-blks-loop`.
def xa_word_u64_vec_to_list(v, i, n, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_word_u64_vec_to_list(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))

# Clone instruction vector `insts[i..n-1]` through `bmap` and `vmap`, returning an instruction list.
def xa_word_u64_peel_is(insts, i, n, bmap, vmap, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = al_vec_ref(insts, i)
        nds = xa_word_u64_peel_ds(xa_air_inst_dsts(ins), vmap, None)
        nargs = xa_word_u64_peel_ops(xa_air_inst_args(ins), bmap, vmap, "", True, None)
        nfs = xa_word_u64_peel_facts(xa_air_inst_facts(ins), vmap, None)
        return xa_word_u64_peel_is(insts, al_wrap((i + 1)), n, bmap, vmap, cons(
            xa_air_mk_inst(nds, xa_air_inst_op(ins), nargs, nfs, xa_air_inst_src(ins), xa_air_inst_attrs(ins)),
            acc
        ))

# Clone instruction destination list `ds` through `vmap`.
def xa_word_u64_peel_ds(ds, vmap, acc):
    if (ds is None):
        return reverse(acc)
    else:
        d = head(ds)
        nv = xa_sb_get_val(nth(0, d), vmap)
        return xa_word_u64_peel_ds(tail(ds), vmap, cons([(nth(0, d) if (nv is None) else nv), nth(1, d)], acc))

# Drop `"loop-header"` from an attribute list when peeling block 0 into an entry preheader.
def xa_word_u64_drop_lh(attrs, acc):
    if (attrs is None):
        return reverse(acc)
    elif al_equal(str(head(attrs)), "loop-header"):
        return xa_word_u64_drop_lh(tail(attrs), acc)
    else:
        return xa_word_u64_drop_lh(tail(attrs), cons(head(attrs), acc))

# Rewrite blocks `b..nb-1` for iteration 0 (redirecting `e-name` edges to cloned loop header), returning raw block list.
def xa_word_u64_peel_orig(blocks, b, nb, bmap, e_name, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        ntm = (
            None
            if (tm is None)
            else xa_air_mk_term(
                xa_air_term_op(tm),
                xa_word_u64_peel_ops(xa_air_term_args(tm), bmap, {}, e_name, None, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        )
        ats = (
            xa_word_u64_drop_lh(xa_air_blk_attrs(blk), None)
            if al_equal(xa_air_blk_name(blk), e_name)
            else xa_air_blk_attrs(blk)
        )
        return xa_word_u64_peel_orig(blocks, al_wrap((b + 1)), nb, bmap, e_name, cons(
            [
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_word_u64_vec_to_list(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), None),
                ntm,
                ats
            ],
            acc
        ))

# Clone blocks `b..nb-1` into the raw-u64 hot loop body.
def xa_word_u64_peel_clone(blocks, b, nb, bmap, vmap, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, b)
        bn = xa_sb_get_val(xa_air_blk_name(blk), bmap)
        ps = xa_word_u64_peel_ps(xa_air_blk_params(blk), vmap, None)
        is_ = xa_word_u64_peel_is(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), bmap, vmap, None)
        tm = xa_air_blk_term(blk)
        ntm = (
            None
            if (tm is None)
            else xa_air_mk_term(
                xa_air_term_op(tm),
                xa_word_u64_peel_ops(xa_air_term_args(tm), bmap, vmap, "", True, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        )
        return xa_word_u64_peel_clone(blocks, al_wrap((b + 1)), nb, bmap, vmap, cons([bn, ps, is_, ntm, xa_air_blk_attrs(blk)], acc))

# Extract `(b1-name . entry-args)` when block 0 is a straight-line preheader unconditionally jumping to block 1.
# local
def xa_word_u64_peel_pre0_args(blocks, nb):
    if (nb < 2):
        return None
    else:
        b0 = blocks[0]
        tm0 = xa_air_blk_term(b0)
        ta = (
            xa_air_term_args(tm0)
            if ((not (tm0 is None)) and
                al_equal(str(xa_air_term_op(tm0)), "jump") and
                (xa_air_term_attrs(tm0) is None))
            else None
        )
        if (pairp(ta) and
            (tail(ta) is None) and
            al_eq(xa_air_v_op_tag(head(ta)), sym("blk-ref")) and
            al_equal(xa_air_v_op_arg1(head(ta)), xa_air_blk_name(blocks[1])) and
            pairp(xa_air_v_op_arg2(head(ta))) and
            al_num_eq(xa_list_len(xa_air_v_op_arg2(head(ta))), xa_list_len(xa_air_blk_params(blocks[1])))):
            return xa_air_v_op_arg2(head(ta))
        else:
            return None

# Peel 1 entry iteration of a small (`<= 16` loop blocks) self-tail-recursive loop at block 0 (or at block 1 behind a
# straight-line entry preheader such as `ptwc_pre0`) carrying at least one canonical `u64` accumulator, turning the
# first iteration into a 1-time validation preheader and the cloned header into a non-entry `loop-header` whose `u64`
# parameters unbox completely into raw `i64` GPRs.
def xa_word_u64_peel_entry(fn, dkmap):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    if ((nb < 1) or
        (nb > 17) or
        (not al_truthy(xa_word_u64_has_call_blks(blocks, 0, nb))) or
        (not al_truthy(xa_word_u64_peel_clean_blks(blocks, 0, nb)))):
        return fn
    else:
        b0 = blocks[0]
        e0_edges = xa_word_u64_peel_edges(blocks, 0, nb, xa_air_blk_name(b0), None)
        entry_args = (xa_word_u64_peel_pre0_args(blocks, nb) if (e0_edges is None) else None)
        use_b1 = al_bool((not (entry_args is None)))
        hbid = (1 if al_truthy(use_b1) else 0)
        if (al_wrap((nb - hbid)) > 16):
            return fn
        else:
            hb = al_vec_ref(blocks, hbid)
            e_name = xa_air_blk_name(hb)
            ps0 = xa_air_blk_params(hb)
            edges = (xa_word_u64_peel_edges(blocks, 1, nb, e_name, None) if al_truthy(use_b1) else e0_edges)
            if ((ps0 is None) or
                (edges is None) or
                (not al_truthy(xa_word_u64_peel_any_param(ps0, 0, edges, entry_args, xa_air_fn_valtbl(fn), blocks, dkmap)))):
                return fn
            else:
                sfx = xa_word_u64_peel_sfx(0, xa_air_fn_valtbl(fn), xa_air_fn_blkidx(fn))
                maps = xa_word_u64_peel_maps(blocks, hbid, nb, sfx, {}, {})
                orig0 = xa_word_u64_peel_orig(blocks, hbid, nb, head(maps), e_name, None)
                orig = (
                    cons(
                        [
                            xa_air_blk_name(b0),
                            xa_air_blk_params(b0),
                            xa_word_u64_vec_to_list(xa_air_blk_insts(b0), 0, al_len(xa_air_blk_insts(b0)), None),
                            xa_air_blk_term(b0),
                            xa_air_blk_attrs(b0)
                        ],
                        orig0
                    )
                    if al_truthy(use_b1)
                    else orig0
                )
                raw = xa_append_fast(orig, xa_word_u64_peel_clone(blocks, hbid, nb, head(maps), tail(maps), None))
                bi = xa_air_l_build_blks_loop(raw, 0, None, None, None, {}, None, 0, {})
                return xa_air_mk_fn(
                    xa_air_fn_name(fn),
                    xa_air_fn_params(fn),
                    xa_air_fn_rets(fn),
                    xa_air_fn_effects(fn),
                    xa_air_fn_caps(fn),
                    xa_air_list_to_vec(nth(0, bi)),
                    nth(1, bi),
                    nth(2, bi),
                    nth(3, bi),
                    xa_air_fn_attrs(fn)
                )

# Classify an AIR-H instruction as a `u64` box-elision producer: `'canon` (always in `[0, 2^64 - 1]`),
# `'signed` (raw 64-bit two's complement, elidable only when every use is a `u64` consumer), `'to-i64`
# (`rt_b_u64_to_i64`, also feeds `rt_fbip_i64_vec_set`), or nil.
def xa_word_u64_prod_kind(ins, subst, kmap, valtbl):
    op = str(xa_air_inst_op(ins))
    dsts = xa_air_inst_dsts(ins)
    if (not (al_equal(op, "call.rt") and
        pairp(dsts) and
        (tail(dsts) is None) and
        al_truthy((lambda ty: (al_bool((ty is None)) or al_equal(ty, "val")))(xa_air_v_dst_type(head(dsts)))) and
        (xa_air_v_get_attr(xa_air_inst_attrs(ins), "cap") is None))):
        return None
    else:
        orig_args = xa_air_inst_args(ins)
        args = xa_air_h2l_subst_ops(orig_args, subst)
        cname = (
            str(xa_air_v_op_arg1(head(args)))
            if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
            else ""
        )
        n = xa_list_len(args)
        if (al_truthy(xa_word_u64_canon_rt_p(cname)) and
            ((al_truthy(xa_word_u64_rt1_p(cname)) and
                    al_num_eq(n, 2) and
                    al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val")) or
                (al_truthy(xa_word_u64_rt2_p(cname)) and
                    al_num_eq(n, 3) and
                    al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
                    al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val")))):
            return sym("canon")
        elif (al_equal(cname, "rt_b_u64_to_i64") and
            al_num_eq(n, 2) and
            al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val")):
            return sym("to-i64")
        elif (al_equal(cname, "rt_b_bytes_u64_at") and
            al_num_eq(n, 3) and
            al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
            al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val") and
            al_truthy(xa_air_h2l_arg_kind_p(1, None, orig_args, args, kmap, "string"))):
            return sym("canon")
        elif (al_equal(cname, "rt_b_bytes_i64_at") and
            al_num_eq(n, 3) and
            al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
            al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val") and
            al_truthy(xa_air_h2l_arg_kind_p(1, None, orig_args, args, kmap, "string"))):
            return sym("signed")
        elif (al_equal(cname, "rt_b_f64_to_bits") and
            al_num_eq(n, 2) and
            al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
            al_truthy(xa_air_h2l_arg_kind_p(1, None, orig_args, args, kmap, "f64"))):
            return sym("canon")
        elif (al_eq(xa_air_h2l_tvec_ref_kind(cname, args, orig_args, dsts, xa_air_inst_attrs(ins), kmap, valtbl), sym("i64")) and
            ((not al_equal(cname, "rt_b_at")) or
                al_truthy(xa_air_h2l_arg_kind_p(1, None, orig_args, args, kmap, "i64-vec")))):
            return sym("signed")
        else:
            return None

# Collect `(def-blk canon-set cands signed-set)` over all instructions in `blocks[b..nb-1]`.
def xa_word_u64_scan_prods(blocks, b, nb, subst, kmap, valtbl, def_blk, canon_set, cands, signed_set):
    if (b >= nb):
        return [def_blk, canon_set, cands, signed_set]
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        r = xa_word_u64_scan_prods_is(insts, 0, al_len(insts), b, subst, kmap, valtbl, def_blk, canon_set, cands, signed_set)
        return xa_word_u64_scan_prods(blocks, al_wrap((b + 1)), nb, subst, kmap, valtbl, nth(0, r), nth(1, r), nth(2, r), nth(3, r))

# Collect `u64` producer candidates within block `b`'s instruction vector.
def xa_word_u64_scan_prods_is(insts, i, n, b, subst, kmap, valtbl, def_blk, canon_set, cands, signed_set):
    if (i >= n):
        return [def_blk, canon_set, cands, signed_set]
    else:
        ins = al_vec_ref(insts, i)
        pk = xa_word_u64_prod_kind(ins, subst, kmap, valtbl)
        if (pk is None):
            return xa_word_u64_scan_prods_is(insts, al_wrap((i + 1)), n, b, subst, kmap, valtbl, def_blk, canon_set, cands, signed_set)
        else:
            d = head(head(xa_air_inst_dsts(ins)))
            return xa_word_u64_scan_prods_is(insts, al_wrap((i + 1)), n, b, subst, kmap, valtbl, xa_sb_put(d, b, def_blk), (xa_sb_put(d, True, canon_set) if al_eq(pk, sym("canon")) else canon_set), cons(d, cands), (
                xa_sb_put(d, True, signed_set)
                if (al_eq(pk, sym("signed")) or al_eq(pk, sym("to-i64")))
                else signed_set
            ))

# Classify an AIR-H instruction as an inline `u64` consumer: `'u1` (arg 1, mod-2^64 or [-2^63, 2^64-1]), `'u2`
# (args 1 & 2, mod-2^64), `'b2f` (arg 1 of `rt_b_bits_to_f64`, requires canonical [0, 2^64-1]), `'push` (arg 2 of
# `rt_fbip_strbuf_push_u64`), `'iset` (arg 3 of `rt_fbip_i64_vec_set`, requires signed [-2^63, 2^63-1]), or nil.
def xa_word_u64_cons_kind(op, args, dsts, attrs, valtbl):
    if (not (al_equal(op, "call.rt") and
        pairp(args) and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
        (xa_air_v_get_attr(attrs, "cap") is None))):
        return None
    else:
        cn = str(xa_air_v_op_arg1(head(args)))
        n = xa_list_len(args)
        has_d = (
            pairp(dsts) and
            (al_bool((tail(dsts) is None)) and al_bool((not (nth(0, head(dsts)) is None))))
        )
        if (al_truthy(has_d) and
            al_truthy(xa_word_u64_rt1_p(cn)) and
            al_num_eq(n, 2) and
            al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val")):
            return sym("u1")
        elif (al_truthy(has_d) and
            al_truthy(xa_word_u64_rt2_p(cn)) and
            al_num_eq(n, 3) and
            al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
            al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val")):
            return sym("u2")
        elif (al_truthy(has_d) and
            al_equal(cn, "rt_fbip_strbuf_push_u64") and
            al_num_eq(n, 3) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
            al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
            al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val")):
            return sym("push")
        elif (al_truthy(has_d) and
            al_equal(cn, "rt_b_bits_to_f64") and
            al_num_eq(n, 2) and
            al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val")):
            return sym("b2f")
        elif (al_truthy(has_d) and
            al_truthy(xa_word_rt_bitop_p(cn)) and
            al_num_eq(n, 2) and
            al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val")):
            return sym("u1")
        elif (al_truthy(has_d) and
            al_equal(cn, "rt_fbip_i64_vec_set") and
            al_num_eq(n, 4) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
            al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
            al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val") and
            al_equal(xa_air_v_op_type(nth(3, args), valtbl), "val")):
            return sym("iset")
        else:
            return None

# Candidate non-entry block params (`b >= 1`, non-handler, not in `irefs`, `type == "val"`, not in `fp-conv`),
# returning `(cands . bparams-map)` where `cands` maps `pnm -> b`.
def xa_word_u64_param_cands(blocks, b, nb, emap, irefs, fp_conv, cands):
    if (b >= nb):
        return cands
    else:
        blk = al_vec_ref(blocks, b)
        bn = xa_air_blk_name(blk)
        ps = xa_air_blk_params(blk)
        edges = xa_sb_get_val(bn, emap)
        ok = (
            (
                (
                    (
                        xa_air_h2l_mp_edges_arity_p(edges, xa_list_len(ps))
                        if (xa_sb_get_val(bn, irefs) is None)
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))
                    else None
                )
                if pairp(edges)
                else None
            )
            if pairp(ps)
            else None
        )
        return xa_word_u64_param_cands(blocks, al_wrap((b + 1)), nb, emap, irefs, fp_conv, (xa_word_u64_add_bcands(ps, b, fp_conv, cands) if al_truthy(ok) else cands))

# Add `"val"` parameters of block `b` not in `fp-conv` into candidate map `cands`.
def xa_word_u64_add_bcands(ps, b, fp_conv, cands):
    if (ps is None):
        return cands
    else:
        p = head(ps)
        return xa_word_u64_add_bcands(tail(ps), b, fp_conv, (
            xa_sb_put(nth(0, p), b, cands)
            if (al_equal(str(nth(1, p)), "val") and (not al_truthy(xa_sb_has_p(nth(0, p), fp_conv))))
            else cands
        ))

# True when edge argument `a` from source block `sb` is provably canonical `u64` under current `ucands`.
def xa_word_u64_edge_ok_p(a, sb, subst, def_blk, canon_set, ucands, valtbl, blocks, dkmap):
    cc = xa_word_u64_const_canon(a, valtbl, blocks, dkmap)
    if al_eq(cc, sym("fix")):
        return True
    elif al_eq(cc, sym("big")):
        return True
    elif (not al_eq(xa_air_v_op_tag(a), sym("var"))):
        return None
    else:
        rv = xa_air_h2l_resolve_var(xa_air_v_op_arg1(a), subst, 0)
        if al_truthy(xa_sb_has_p(rv, ucands)):
            return True
        elif al_truthy(xa_sb_has_p(rv, canon_set)):
            db = xa_sb_get_val(rv, def_blk)
            return (al_bool((not (db is None))) and al_bool((db <= sb)))
        else:
            return None

# One greatest-fixpoint pass pruning any candidate parameter in `ucands` whose incoming edges do not all pass
# canonical `u64` values. Returns `(ucands . changed)`.
def xa_word_u64_edge_prune(blocks, b, nb, emap, subst, def_blk, canon_set, ucands, valtbl, dkmap, chg):
    if (b >= nb):
        return cons(ucands, chg)
    else:
        blk = al_vec_ref(blocks, b)
        ps = xa_air_blk_params(blk)
        edges = xa_sb_get_val(xa_air_blk_name(blk), emap)
        r = (
            xa_word_u64_edge_prune_ps(ps, 0, edges, subst, def_blk, canon_set, ucands, valtbl, blocks, dkmap, chg)
            if (pairp(ps) and pairp(edges))
            else cons(ucands, chg)
        )
        return xa_word_u64_edge_prune(blocks, al_wrap((b + 1)), nb, emap, subst, def_blk, canon_set, head(r), valtbl, dkmap, tail(r))

# Prune parameters of one block against its incoming edge list `edges`.
def xa_word_u64_edge_prune_ps(ps, j, edges, subst, def_blk, canon_set, ucands, valtbl, blocks, dkmap, chg):
    if (ps is None):
        return cons(ucands, chg)
    else:
        pnm = nth(0, head(ps))
        if (not al_truthy(xa_sb_has_p(pnm, ucands))):
            return xa_word_u64_edge_prune_ps(tail(ps), al_wrap((j + 1)), edges, subst, def_blk, canon_set, ucands, valtbl, blocks, dkmap, chg)
        elif al_truthy(xa_word_u64_edges_all_ok(edges, j, subst, def_blk, canon_set, ucands, valtbl, blocks, dkmap)):
            return xa_word_u64_edge_prune_ps(tail(ps), al_wrap((j + 1)), edges, subst, def_blk, canon_set, ucands, valtbl, blocks, dkmap, chg)
        else:
            return xa_word_u64_edge_prune_ps(tail(ps), al_wrap((j + 1)), edges, subst, def_blk, canon_set, map_del(ucands, pnm), valtbl, blocks, dkmap, True)

# True when every `(src-blk . arg-list)` in `edges` passes a canonical `u64` at parameter index `j`.
def xa_word_u64_edges_all_ok(edges, j, subst, def_blk, canon_set, ucands, valtbl, blocks, dkmap):
    if (edges is None):
        return True
    elif al_truthy(xa_word_u64_edge_ok_p(nth(j, tail(head(edges))), head(head(edges)), subst, def_blk, canon_set, ucands, valtbl, blocks, dkmap)):
        return xa_word_u64_edges_all_ok(tail(edges), j, subst, def_blk, canon_set, ucands, valtbl, blocks, dkmap)
    else:
        return None

# Iterate `xa-word-u64-edge-prune` to fixpoint.
def xa_word_u64_edge_fix(blocks, nb, emap, subst, def_blk, canon_set, ucands, valtbl, dkmap):
    r = xa_word_u64_edge_prune(blocks, 1, nb, emap, subst, def_blk, canon_set, ucands, valtbl, dkmap, None)
    if al_truthy(tail(r)):
        return xa_word_u64_edge_fix(blocks, nb, emap, subst, def_blk, canon_set, head(r), valtbl, dkmap)
    else:
        return head(r)

# Collect every candidate param in `ucands` used boxed in `stk` into `acc` (either `bad` outside `er` or per-block `bm`).
def xa_word_u64_mark_box(stk, subst, ucands, acc):
    if (stk is None):
        return acc
    else:
        o = head(stk)
        rem = tail(stk)
        if (not pairp(o)):
            return xa_word_u64_mark_box(rem, subst, ucands, acc)
        elif al_eq(head(o), sym("var")):
            rv = xa_air_h2l_resolve_var(nth(1, o), subst, 0)
            return xa_word_u64_mark_box(rem, subst, ucands, (xa_sb_put(rv, True, acc) if al_truthy(xa_sb_has_p(rv, ucands)) else acc))
        elif al_eq(head(o), sym("blk-ref")):
            return xa_word_u64_mark_box(xa_append_fast(nth(2, o), rem), subst, ucands, acc)
        elif al_eq(head(o), sym("sw-arm")):
            return xa_word_u64_mark_box(cons(nth(2, o), rem), subst, ucands, acc)
        else:
            return xa_word_u64_mark_box(rem, subst, ucands, acc)

# Scan all blocks for uses of `ucands`, mirroring `xa-air-h2l-fp-scan-blks`: returns `(bad deps rets mat r1)`,
# where `mat` maps each exit-region block name (`er[bn]`) to the candidates it uses boxed and `r1` maps each
# single-value `(ret p)` block name to `p`, ready for `xa-air-h2l-fp-ev-bad`.
def xa_word_u64_scan_puses(blocks, b, nb, subst, valtbl, ucands, kmap, bpm, er, bad, deps, rets, mat, r1):
    if (b >= nb):
        return [bad, deps, rets, mat, r1]
    else:
        blk = al_vec_ref(blocks, b)
        bn = xa_air_blk_name(blk)
        is_ = xa_air_blk_insts(blk)
        exit_p = xa_sb_has_p(bn, er)
        bad1 = xa_word_u64_scan_puses_is(is_, 0, al_len(is_), subst, valtbl, ucands, kmap, ({} if al_truthy(exit_p) else bad))
        tm = xa_air_blk_term(blk)
        targs = (None if (tm is None) else xa_air_term_args(tm))
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        ret1 = (
            al_equal(top, "ret") and
            (
                pairp(targs) and
                (al_bool((tail(targs) is None)) and al_eq(xa_air_v_op_tag(head(targs)), sym("var")))
            )
        )
        rv = (xa_air_h2l_resolve_var(xa_air_v_op_arg1(head(targs)), subst, 0) if al_truthy(ret1) else None)
        r = (cons(bad1, deps) if (tm is None) else (cons(bad1, deps) if (al_truthy(ret1) and al_truthy(xa_sb_has_p(rv, ucands))) else (xa_word_u64_scan_tm_ops(targs, subst, ucands, bpm, bad1, deps) if (al_equal(top, "jump") or al_equal(top, "br") or al_equal(top, "switch")) else cons(xa_word_u64_mark_box(targs, subst, ucands, bad1), deps))))
        bm = (head(r) if al_truthy(exit_p) else None)
        return xa_word_u64_scan_puses(blocks, al_wrap((b + 1)), nb, subst, valtbl, ucands, kmap, bpm, er, (bad if al_truthy(exit_p) else head(r)), tail(r), (
            xa_sb_put(rv, True, rets)
            if (al_truthy(ret1) and al_truthy(xa_sb_has_p(rv, ucands)))
            else rets
        ), (mat if ((bm is None) or al_num_eq(al_len(bm), 0)) else xa_sb_put(bn, map_keys(bm), mat)), (xa_sb_put(bn, rv, r1) if (al_truthy(ret1) and al_truthy(xa_sb_has_p(rv, ucands))) else r1))

# Scan instructions `insts[i..n-1]` for boxed uses of `ucands` (selected params are canonical `[0, 2^64-1]`, so
# `'u1`, `'u2`, `'b2f`, and `'push` arg 2 consume them unboxed, while `'iset` requires signed and counts as boxed).
def xa_word_u64_scan_puses_is(insts, i, n, subst, valtbl, ucands, kmap, bad):
    if (i >= n):
        return bad
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        dsts = xa_air_inst_dsts(ins)
        oargs = xa_air_inst_args(ins)
        args = xa_air_h2l_subst_ops(oargs, subst)
        ck = (sym("skip") if (al_equal(op, "h.check") and
            al_truthy(xa_air_h2l_check_known_p(xa_air_v_op_arg1(nth(0, args)), nth(1, args), kmap))) else xa_word_u64_cons_kind(op, args, dsts, xa_air_inst_attrs(ins), valtbl))
        box_ops = (None if (al_eq(ck, sym("skip")) or
            al_eq(ck, sym("u1")) or
            al_eq(ck, sym("u2")) or
            al_eq(ck, sym("b2f"))) else ([nth(1, oargs)] if al_eq(ck, sym("push")) else oargs))
        nbad = (bad if (box_ops is None) else xa_word_u64_mark_box(box_ops, subst, ucands, bad))
        return xa_word_u64_scan_puses_is(insts, al_wrap((i + 1)), n, subst, valtbl, ucands, kmap, nbad)

# Walk terminator operands of `jump`/`br`/`switch` tracking `ucands` edge dependencies and boxed uses.
def xa_word_u64_scan_tm_ops(ops, subst, ucands, bpm, bad, deps):
    if (ops is None):
        return cons(bad, deps)
    else:
        o = head(ops)
        if (pairp(o) and al_eq(head(o), sym("blk-ref"))):
            r = xa_word_u64_scan_edge_deps(nth(2, o), xa_sb_get_val(nth(1, o), bpm), subst, ucands, bad, deps)
            return xa_word_u64_scan_tm_ops(tail(ops), subst, ucands, bpm, head(r), tail(r))
        elif (pairp(o) and al_eq(head(o), sym("sw-arm"))):
            return xa_word_u64_scan_tm_ops(cons(nth(2, o), tail(ops)), subst, ucands, bpm, bad, deps)
        else:
            return xa_word_u64_scan_tm_ops(tail(ops), subst, ucands, bpm, xa_word_u64_mark_box([o], subst, ucands, bad), deps)

# Walk one `blk-ref` edge's arguments against target params `qs`, adding `p -> q` deps for `ucands`.
def xa_word_u64_scan_edge_deps(args, qs, subst, ucands, bad, deps):
    if (args is None):
        return cons(bad, deps)
    else:
        a = head(args)
        q = (head(qs) if pairp(qs) else None)
        qnm = (nth(0, q) if pairp(q) else None)
        if ((not (qnm is None)) and al_truthy(xa_sb_has_p(qnm, ucands))):
            rv = (
                xa_air_h2l_resolve_var(xa_air_v_op_arg1(a), subst, 0)
                if al_eq(xa_air_v_op_tag(a), sym("var"))
                else None
            )
            nd = (
                xa_sb_put(rv, cons(qnm, xa_sb_get_val(rv, deps)), deps)
                if ((not (rv is None)) and al_truthy(xa_sb_has_p(rv, ucands)))
                else deps
            )
            return xa_word_u64_scan_edge_deps(tail(args), tail(qs), subst, ucands, bad, nd)
        else:
            return xa_word_u64_scan_edge_deps(tail(args), (tail(qs) if pairp(qs) else None), subst, ucands, xa_word_u64_mark_box([a], subst, ucands, bad), deps)

# Filter exit-block `mat` lists (`bname -> list of params`) to only kept parameters in `kset`.
def xa_word_u64_filter_umat(ks, mat, kset, acc):
    if (ks is None):
        return acc
    else:
        bn = head(ks)
        ps = xa_word_u64_filter_names(xa_sb_get_val(bn, mat), kset, None)
        return xa_word_u64_filter_umat(tail(ks), mat, kset, (acc if (ps is None) else xa_sb_put(bn, ps, acc)))

# Keep elements of `ps` present in `kset`.
def xa_word_u64_filter_names(ps, kset, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_word_u64_filter_names(tail(ps), kset, (cons(head(ps), acc) if al_truthy(xa_sb_has_p(head(ps), kset)) else acc))

# True when edge argument `a` entering a box-reaching parameter (`need`) preserves `eq` identity without a memo:
# fixnum constant (`< 2^60`, immediate), another kept param, or an elided canonical producer (not in `mb`).
# Rejects `>= 2^60` static BigInt constants and non-elided producers whose pre-existing heap box could be `eq`-compared.
def xa_word_u64_eq_edge_ok_p(a, subst, canon_set, kset, mb, valtbl, blocks, dkmap):
    cc = xa_word_u64_const_canon(a, valtbl, blocks, dkmap)
    if al_eq(cc, sym("fix")):
        return True
    elif al_eq(cc, sym("big")):
        return None
    elif (not al_eq(xa_air_v_op_tag(a), sym("var"))):
        return None
    else:
        rv = xa_air_h2l_resolve_var(xa_air_v_op_arg1(a), subst, 0)
        return al_or(
            xa_sb_has_p(rv, kset),
            lambda: (
                al_bool((not al_truthy(xa_sb_has_p(rv, mb))))
                if al_truthy(xa_sb_has_p(rv, canon_set))
                else None
            )
        )

# True when every incoming edge at param index `j` passes an `eq`-safe argument.
def xa_word_u64_eq_edges_ok(edges, j, subst, canon_set, kset, mb, valtbl, blocks, dkmap):
    if (edges is None):
        return True
    elif al_truthy(xa_word_u64_eq_edge_ok_p(nth(j, tail(head(edges))), subst, canon_set, kset, mb, valtbl, blocks, dkmap)):
        return xa_word_u64_eq_edges_ok(tail(edges), j, subst, canon_set, kset, mb, valtbl, blocks, dkmap)
    else:
        return None

# Prune any parameter in `need` (kept params reaching a box event) that receives an edge violating `eq`-identity.
def xa_word_u64_eq_prune_blks(blocks, b, nb, emap, subst, canon_set, need, kset, mb, valtbl, dkmap, chg):
    if (b >= nb):
        return cons(kset, chg)
    else:
        blk = al_vec_ref(blocks, b)
        ps = xa_air_blk_params(blk)
        edges = xa_sb_get_val(xa_air_blk_name(blk), emap)
        r = (
            xa_word_u64_eq_prune_ps(ps, 0, edges, subst, canon_set, need, kset, mb, valtbl, blocks, dkmap, chg)
            if (pairp(ps) and pairp(edges))
            else cons(kset, chg)
        )
        return xa_word_u64_eq_prune_blks(blocks, al_wrap((b + 1)), nb, emap, subst, canon_set, need, head(r), mb, valtbl, dkmap, tail(r))

# Check parameters of one block against `need` and `eq`-safety.
def xa_word_u64_eq_prune_ps(ps, j, edges, subst, canon_set, need, kset, mb, valtbl, blocks, dkmap, chg):
    if (ps is None):
        return cons(kset, chg)
    else:
        pnm = nth(0, head(ps))
        if ((not al_truthy(xa_sb_has_p(pnm, need))) or
            (not al_truthy(xa_sb_has_p(pnm, kset))) or
            al_truthy(xa_word_u64_eq_edges_ok(edges, j, subst, canon_set, kset, mb, valtbl, blocks, dkmap))):
            return xa_word_u64_eq_prune_ps(tail(ps), al_wrap((j + 1)), edges, subst, canon_set, need, kset, mb, valtbl, blocks, dkmap, chg)
        else:
            return xa_word_u64_eq_prune_ps(tail(ps), al_wrap((j + 1)), edges, subst, canon_set, need, map_del(kset, pnm), mb, valtbl, blocks, dkmap, True)

# Iterate `must-box` + `eq`-identity pruning to fixpoint; returns `(kset . mb)`.
def xa_word_u64_eq_fix(blocks, nb, emap, subst, def_blk, canon_set, signed_set, kmap, bpm, valtbl, dkmap, deps, rets, mat, mbox, kset):
    mb = xa_word_u64_scan_elide(blocks, 0, nb, valtbl, subst, def_blk, canon_set, signed_set, kmap, kset, bpm, mbox)
    need0 = xa_air_h2l_fp_mat_cands(map_keys(mat), mat, rets)
    need = (
        {}
        if al_num_eq(al_len(kset), 0)
        else xa_air_h2l_fp_memo_fix(
            map_keys(kset),
            deps,
            kset,
            xa_air_h2l_fp_only_kept(map_keys(need0), kset, {})
        )
    )
    pr = (
        cons(kset, None)
        if al_num_eq(al_len(need), 0)
        else xa_word_u64_eq_prune_blks(blocks, 1, nb, emap, subst, canon_set, need, kset, mb, valtbl, dkmap, None)
    )
    if al_truthy(tail(pr)):
        return xa_word_u64_eq_fix(blocks, nb, emap, subst, def_blk, canon_set, signed_set, kmap, bpm, valtbl, dkmap, deps, rets, mat, mbox, xa_air_h2l_fp_prune_fix(deps, head(pr)))
    else:
        return cons(kset, mb)

# Assign fresh raw `i64` parameter names for every selected `u64` parameter in `names`; returns `(uconv . st)`.
def xa_word_u64_param_names(names, uconv, st):
    if (names is None):
        return cons(uconv, st)
    else:
        rr = xa_air_h2l_fresh_val(st)
        return xa_word_u64_param_names(tail(names), xa_sb_put(head(names), head(rr), uconv), tail(rr))

# Mark a `u64` consumer operand as `must-box` if it crosses back across blocks (`db > b`), aliases differently,
# or lacks the required domain set (`req-set`: `canon-set` for `bits->f64`, `signed-set` for `i64-vec-set`, else nil).
def xa_word_u64_mark_arg(opnd, orig_op, b, def_blk, req_set, must_box):
    mb0 = (
        xa_sb_put(xa_air_v_op_arg1(orig_op), True, must_box)
        if (al_eq(xa_air_v_op_tag(orig_op), sym("var")) and
            ((not al_eq(xa_air_v_op_tag(opnd), sym("var"))) or
                (not al_equal(xa_air_v_op_arg1(orig_op), xa_air_v_op_arg1(opnd)))))
        else must_box
    )
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return mb0
    else:
        vn = xa_air_v_op_arg1(opnd)
        db = xa_sb_get_val(vn, def_blk)
        if ((db is None) or
            (db > b) or
            ((not (req_set is None)) and (not al_truthy(xa_sb_has_p(vn, req_set))))):
            return xa_sb_put(vn, True, mb0)
        else:
            return mb0

# Scan all instructions & terminators of `blocks[b..nb-1]` to compute `must-box` for `u64` box elision.
def xa_word_u64_scan_elide(blocks, b, nb, valtbl, subst, def_blk, canon_set, signed_set, kmap, uconv, bpm, must_box):
    if (b >= nb):
        return must_box
    else:
        blk = al_vec_ref(blocks, b)
        is_ = xa_air_blk_insts(blk)
        mb1 = xa_word_u64_scan_elide_is(is_, 0, al_len(is_), b, valtbl, subst, def_blk, canon_set, signed_set, kmap, must_box)
        tm = xa_air_blk_term(blk)
        mb2 = (mb1 if (tm is None) else (xa_air_h2l_mark_vars_stk(xa_air_term_args(tm), subst, mb1) if al_num_eq(al_len(uconv), 0) else xa_air_h2l_fp_mark_term(xa_air_term_args(tm), b, subst, def_blk, uconv, bpm, mb1)))
        return xa_word_u64_scan_elide(blocks, al_wrap((b + 1)), nb, valtbl, subst, def_blk, canon_set, signed_set, kmap, uconv, bpm, mb2)

# Scan one block's instructions `insts[i..n-1]` for non-`u64` or domain-mismatched uses of box-elidable producers.
def xa_word_u64_scan_elide_is(insts, i, n, b, valtbl, subst, def_blk, canon_set, signed_set, kmap, must_box):
    if (i >= n):
        return must_box
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        dsts = xa_air_inst_dsts(ins)
        oargs = xa_air_inst_args(ins)
        args = xa_air_h2l_subst_ops(oargs, subst)
        ck = (sym("skip") if (al_equal(op, "h.check") and
            al_truthy(xa_air_h2l_check_known_p(xa_air_v_op_arg1(nth(0, args)), nth(1, args), kmap))) else xa_word_u64_cons_kind(op, args, dsts, xa_air_inst_attrs(ins), valtbl))
        nmb = (must_box if al_eq(ck, sym("skip")) else (xa_word_u64_mark_arg(nth(1, args), nth(1, oargs), b, def_blk, None, must_box) if al_eq(ck, sym("u1")) else (xa_word_u64_mark_arg(nth(1, args), nth(1, oargs), b, def_blk, canon_set, must_box) if al_eq(ck, sym("b2f")) else (xa_word_u64_mark_arg(nth(2, args), nth(2, oargs), b, def_blk, None, xa_word_u64_mark_arg(nth(1, args), nth(1, oargs), b, def_blk, None, must_box)) if al_eq(ck, sym("u2")) else (xa_word_u64_mark_arg(nth(2, args), nth(2, oargs), b, def_blk, None, xa_air_h2l_mark_vars_stk([nth(1, oargs)], subst, must_box)) if al_eq(ck, sym("push")) else (xa_word_u64_mark_arg(nth(3, args), nth(3, oargs), b, def_blk, signed_set, xa_air_h2l_mark_vars_stk([nth(1, oargs), nth(2, oargs)], subst, must_box)) if al_eq(ck, sym("iset")) else xa_air_h2l_mark_vars_stk(oargs, subst, must_box)))))))
        return xa_word_u64_scan_elide_is(insts, al_wrap((i + 1)), n, b, valtbl, subst, def_blk, canon_set, signed_set, kmap, nmb)

# Resolve exit-region box events without memo parameters: unlike f64, u64 params carry no memo box, so every
# `p -> q` edge in `er` propagates unboxed ancestry (empty `mat` to `fp-rdeps`) and any clashing final-region
# candidate also stays boxed (empty `ercs` to `fp-mat-bad`).
def xa_word_u64_ev_bad(us, mat, r1, blocks, nb, blkidx, bpm, er, subst, cands, pdef, bad):
    es = xa_air_h2l_fp_edges(blocks, 0, nb, subst, None)
    ncap = xa_air_h2l_fp_set_add(map_keys(pdef), xa_air_h2l_fp_set_add(map_keys(cands), {}))
    cb = xa_air_h2l_fp_cand_blks(
        blocks,
        0,
        nb,
        cands,
        er,
        xa_air_h2l_merge_maps(map_keys(pdef), pdef, {}),
        {}
    )
    anc = xa_air_h2l_fp_anc_map(
        xa_air_h2l_fp_evs_of(us, mat, r1, None),
        xa_air_h2l_fp_rdeps(es, bpm, er, cands, ncap, {}, {}),
        {}
    )
    al = xa_air_h2l_fp_al_fix(
        es,
        bpm,
        er,
        cands,
        ncap,
        head(cb),
        blkidx,
        nth(2, xa_air_opt_blks_pri(blocks, blkidx)),
        {}
    )
    return xa_air_h2l_fp_mat_bad(us, mat, r1, anc, al, cands, {}, blocks, blkidx, er, cons(bad, {}))

# Analyze one AIR-H function for `u64` block-parameter unboxing and producer box elision; installs `elide-u64`
# and `u64map` seed on `st` and returns `(up . st1)` where `up` is `(uconv bpm umat)` or nil.
def xa_word_u64_init(blocks, nb, blkidx, escan, kmap, subst, valtbl, dkmap, has_reg, fp_conv, st):
    if (not al_truthy(xa_word_u64_has_call_blks(blocks, 0, nb))):
        return cons(None, st)
    else:
        pi = xa_word_u64_scan_prods(blocks, 0, nb, subst, kmap, valtbl, {}, {}, None, {})
        def_blk = nth(0, pi)
        canon_set = nth(1, pi)
        cands = nth(2, pi)
        signed_set = nth(3, pi)
        bpm = xa_air_h2l_fp_bparams(blocks, 0, nb, {})
        uc0 = (
            {}
            if al_truthy(has_reg)
            else xa_word_u64_param_cands(blocks, 1, nb, head(escan), tail(escan), fp_conv, {})
        )
        uc1 = (
            uc0
            if al_num_eq(al_len(uc0), 0)
            else xa_word_u64_edge_fix(blocks, nb, head(escan), subst, def_blk, canon_set, uc0, valtbl, dkmap)
        )
        sr = (
            [{}, {}, {}, {}, {}]
            if al_num_eq(al_len(uc1), 0)
            else (
                lambda er:
                    (
                        lambda ur:
                            (
                                lambda mat:
                                    (
                                        lambda r1:
                                            (
                                                lambda us:
                                                    (
                                                        lambda bm:
                                                            (
                                                                lambda k0:
                                                                    [k0, nth(1, ur), nth(2, ur), mat, tail(bm)]
                                                            )(xa_air_h2l_fp_prune_fix(nth(1, ur), xa_air_h2l_fp_keep(map_keys(uc1), head(bm), nth(1, ur), {})))
                                                    )((
                                                            cons(nth(0, ur), {})
                                                            if (us is None)
                                                            else xa_word_u64_ev_bad(us, mat, r1, blocks, nb, blkidx, bpm, er, subst, uc1, def_blk, nth(0, ur))
                                                        ))
                                            )(map_keys(xa_air_h2l_fp_set_add(map_keys(r1), xa_air_h2l_fp_set_add(map_keys(mat), {}))))
                                    )(nth(4, ur))
                            )(nth(3, ur))
                    )(xa_word_u64_scan_puses(blocks, 0, nb, subst, valtbl, uc1, kmap, bpm, er, {}, {}, {}, {}, {}))
            )(xa_air_h2l_fp_er(blocks, nb, tail(escan), {}))
        )
        eqr = xa_word_u64_eq_fix(blocks, nb, head(escan), subst, def_blk, canon_set, signed_set, kmap, bpm, valtbl, dkmap, nth(1, sr), nth(2, sr), nth(3, sr), nth(4, sr), nth(0, sr))
        kset = head(eqr)
        mb = tail(eqr)
        umat = (
            {}
            if al_num_eq(al_len(kset), 0)
            else xa_word_u64_filter_umat(map_keys(nth(3, sr)), nth(3, sr), kset, {})
        )
        elide = xa_air_h2l_build_elide_set(cands, mb, {})
        st1 = xa_air_h2l_st_set_elideu64(st, elide)
        if al_num_eq(al_len(kset), 0):
            return cons(None, st1)
        else:
            nr = xa_word_u64_param_names(map_keys(kset), {}, st1)
            uconv = head(nr)
            st2 = xa_air_h2l_st_set_u64map(tail(nr), uconv)
            return cons([uconv, bpm, umat], st2)

# Replace selected `u64` block parameters in `ps` with their raw `i64` parameter names.
def xa_word_u64_block_params(ps, uconv, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        raw = xa_sb_get_val(nth(0, p), uconv)
        return xa_word_u64_block_params(tail(ps), uconv, cons((p if (raw is None) else [raw, "i64", None]), acc))

# Helper for `xa-air-h2l-blks-loop`: apply both `fp` and `up` block parameter rewrites, open block `bname`,
# and run exit-block materializations. Returns `(list st1 bvt)`.
def xa_word_u64_blk_setup(bname, bparams0, battrs, b, fp, up, seed, valtbl, st):
    bp1 = (bparams0 if (fp is None) else xa_air_h2l_fp_block_params(bparams0, nth(0, fp), None, None))
    bp2 = (bp1 if (up is None) else xa_word_u64_block_params(bp1, nth(0, up), None))
    st0 = xa_air_h2l_open_blk(bname, bp2, battrs, xa_air_h2l_vs_enter(b, st))
    st1a = (xa_air_h2l_st_set_f64map(st0, seed) if al_num_eq(b, 0) else st0)
    fmats = (None if (fp is None) else xa_sb_get_val(bname, nth(3, fp)))
    st1b = (st1a if (fmats is None) else xa_air_h2l_fp_mat_blk(fmats, nth(0, fp), st1a))
    umats = (None if (up is None) else xa_sb_get_val(bname, nth(2, up)))
    st1 = (st1b if (umats is None) else xa_word_u64_mat_blk(umats, nth(0, up), st1b))
    bvt1 = (valtbl if (fmats is None) else xa_air_h2l_fp_mat_vt(fmats, xa_air_h2l_st_subst(st1), valtbl))
    bvt = (bvt1 if (umats is None) else xa_air_h2l_fp_mat_vt(umats, xa_air_h2l_st_subst(st1), bvt1))
    return [st1, bvt]

# Materialize each `u64` parameter in `ps` once at the top of an exit block via `rt_w1d_u64_to_val`.
def xa_word_u64_mat_blk(ps, uconv, st):
    if (ps is None):
        return st
    else:
        p = head(ps)
        raw = xa_sb_get_val(p, uconv)
        if (raw is None):
            return xa_word_u64_mat_blk(tail(ps), uconv, st)
        else:
            br = xa_air_h2l_emit_fresh(
                "val",
                "call.rt",
                [[sym("imm-sym"), "rt_w1d_u64_to_val"], [sym("var"), raw]],
                st
            )
            st1 = xa_air_h2l_st_set_subst(tail(br), xa_sb_put(p, head(br), xa_air_h2l_st_subst(tail(br))))
            st2 = xa_air_h2l_st_set_u64map(st1, xa_sb_put(head(br), raw, xa_air_h2l_st_u64map(st1)))
            return xa_word_u64_mat_blk(tail(ps), uconv, st2)

# Produce a raw `i64` SSA variable for edge argument `a` entering an unboxed `u64` block parameter.
def xa_word_u64_edge_arg(a, uconv, valtbl, blocks, st):
    uv = (
        (
            lambda c:
                (c if (not (c is None)) else xa_word_u64_lookup(a, st))
        )(xa_sb_get_val(xa_air_v_op_arg1(a), uconv))
        if al_eq(xa_air_v_op_tag(a), sym("var"))
        else None
    )
    if (not (uv is None)):
        return cons([sym("var"), uv], st)
    else:
        ci = xa_word_u64_const_i64(a, valtbl, blocks, xa_air_h2l_st_dkmap(st))
        if pairp(ci):
            vr = xa_air_h2l_emit_fresh("i64", "l.add", [[sym("imm-i"), tail(ci)], [sym("imm-i"), 0]], st)
            return cons([sym("var"), head(vr)], tail(vr))
        else:
            ur = xa_word_u64_unbox_op(a, a, xa_air_h2l_st_kmap(st), valtbl, blocks, st)
            if al_eq(xa_air_v_op_tag(head(ur)), sym("var")):
                return ur
            else:
                vr = xa_air_h2l_emit_fresh("i64", "l.add", [head(ur), [sym("imm-i"), 0]], tail(ur))
                return cons([sym("var"), head(vr)], tail(vr))

# Rewrite edge arguments `args` against original block parameters `qs` for selected `u64` params.
def xa_word_u64_edge_args(args, qs, uconv, valtbl, blocks, acc, st):
    if (args is None):
        return cons(reverse(acc), st)
    else:
        a = head(args)
        q = (head(qs) if pairp(qs) else None)
        if (pairp(q) and al_truthy(xa_sb_has_p(nth(0, q), uconv))):
            r = xa_word_u64_edge_arg(a, uconv, valtbl, blocks, st)
            return xa_word_u64_edge_args(tail(args), tail(qs), uconv, valtbl, blocks, cons(head(r), acc), tail(r))
        else:
            return xa_word_u64_edge_args(tail(args), (tail(qs) if pairp(qs) else None), uconv, valtbl, blocks, cons(a, acc), st)

# Rewrite terminator operands `ops` targeting blocks with unboxed `u64` parameters.
def xa_word_u64_term_ops(ops, uconv, bpm, valtbl, blocks, acc, st):
    if (ops is None):
        return cons(reverse(acc), st)
    else:
        o = head(ops)
        if (pairp(o) and al_eq(head(o), sym("blk-ref"))):
            r = xa_word_u64_edge_args(nth(2, o), xa_sb_get_val(nth(1, o), bpm), uconv, valtbl, blocks, None, st)
            return xa_word_u64_term_ops(tail(ops), uconv, bpm, valtbl, blocks, cons([sym("blk-ref"), nth(1, o), head(r)], acc), tail(r))
        elif (pairp(o) and
            al_eq(head(o), sym("sw-arm")) and
            pairp(nth(2, o)) and
            al_eq(head(nth(2, o)), sym("blk-ref"))):
            b = nth(2, o)
            r = xa_word_u64_edge_args(nth(2, b), xa_sb_get_val(nth(1, b), bpm), uconv, valtbl, blocks, None, st)
            return xa_word_u64_term_ops(tail(ops), uconv, bpm, valtbl, blocks, cons([sym("sw-arm"), nth(1, o), [sym("blk-ref"), nth(1, b), head(r)]], acc), tail(r))
        else:
            return xa_word_u64_term_ops(tail(ops), uconv, bpm, valtbl, blocks, cons(o, acc), st)

# Close block with terminator `term` honoring both `fp` (unboxed f64 params) and `up` (unboxed u64 params).
def xa_word_u64_close_both(term, fp, up, valtbl, blocks, st):
    if (term is None):
        return xa_air_h2l_close_blk(term, st)
    elif (up is None):
        if (fp is None):
            return xa_air_h2l_close_blk(term, st)
        else:
            return xa_air_h2l_fp_close(term, nth(0, fp), nth(2, fp), st)
    else:
        uconv = nth(0, up)
        ubpm = nth(1, up)
        top = str(xa_air_term_op(term))
        targs = xa_air_term_args(term)
        src = xa_air_term_src(term)
        tattrs = xa_air_term_attrs(term)
        uraw = (
            xa_sb_get_val(xa_air_v_op_arg1(head(targs)), uconv)
            if (al_equal(top, "ret") and
                pairp(targs) and
                (tail(targs) is None) and
                al_eq(xa_air_v_op_tag(head(targs)), sym("var")))
            else None
        )
        if (not (uraw is None)):
            br = xa_air_h2l_emit_fresh(
                "val",
                "call.rt",
                [[sym("imm-sym"), "rt_w1d_u64_to_val"], [sym("var"), uraw]],
                st
            )
            return xa_air_h2l_close_blk(xa_air_mk_term("ret", [[sym("var"), head(br)]], src, tattrs), tail(br))
        elif (al_equal(top, "jump") or al_equal(top, "br") or al_equal(top, "switch")):
            r = xa_word_u64_term_ops(targs, uconv, ubpm, valtbl, blocks, None, st)
            t1 = xa_air_mk_term(xa_air_term_op(term), head(r), src, tattrs)
            if (fp is None):
                return xa_air_h2l_close_blk(t1, tail(r))
            else:
                return xa_air_h2l_fp_close(t1, nth(0, fp), nth(2, fp), tail(r))
        else:
            if (fp is None):
                return xa_air_h2l_close_blk(term, st)
            else:
                return xa_air_h2l_fp_close(term, nth(0, fp), nth(2, fp), st)

# Obtain a raw `i64` operand (`(var r)` or `(imm-i c)`) for `u64` argument `x-op`: reuses `u64map` (0 insns),
# compile-time integer constant (0 insns), proven fixnum (`sar 3`, 1 insn), or tag-0 fast path + cold
# `rt_w1d_val_to_low_u64`. Returns `(operand . st)`.
def xa_word_u64_unbox_op(x_op, orig_op, kmap, valtbl, blocks, st):
    uv = xa_word_u64_lookup(x_op, st)
    if (not (uv is None)):
        return cons([sym("var"), uv], st)
    else:
        ci = xa_word_u64_const_i64(x_op, valtbl, blocks, xa_air_h2l_st_dkmap(st))
        if pairp(ci):
            return cons([sym("imm-i"), tail(ci)], st)
        elif (al_truthy(xa_air_h2l_op_is_kind_p(orig_op, kmap, "fix")) or
            al_truthy(xa_air_h2l_op_is_kind_p(x_op, kmap, "fix")) or
            al_truthy(xa_air_h2l_op_known_fix_p(x_op, valtbl, blocks))):
            wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x_op], st)
            sr = xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(wr)], [sym("imm-i"), 3]], tail(wr))
            return cons([sym("var"), head(sr)], tail(sr))
        else:
            src = xa_air_h2l_st_src(st)
            brf = xa_air_h2l_fresh_blk(st)
            brs = xa_air_h2l_fresh_blk(tail(brf))
            brj = xa_air_h2l_fresh_blk(tail(brs))
            jv = xa_air_h2l_fresh_val(tail(brj))
            wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x_op], tail(jv))
            tg = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr))
            is0 = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tg)], [sym("imm-i"), 0]], tail(tg))
            s1 = xa_air_h2l_close_blk(
                xa_air_h2l_br_term(head(is0), head(brf), None, head(brs), None, src),
                tail(is0)
            )
            sr = xa_air_h2l_emit_fresh(
                "i64",
                "l.sar",
                [[sym("var"), head(wr)], [sym("imm-i"), 3]],
                xa_air_h2l_open_blk(head(brf), None, None, s1)
            )
            s2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(brj), [head(sr)], src), tail(sr))
            cr = xa_air_h2l_emit_fresh(
                "i64",
                "call.rt",
                [[sym("imm-sym"), "rt_w1d_val_to_low_u64"], x_op],
                xa_air_h2l_open_blk(head(brs), None, ["cold"], s2)
            )
            s3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(brj), [head(cr)], src), tail(cr))
            return cons([sym("var"), head(jv)], xa_air_h2l_open_blk(head(brj), [[head(jv), "i64", None]], None, s3))

# Ensure `opnd` is an `i64` variable (materializing an immediate once if needed for ops requiring a `var`).
def xa_word_u64_as_var(opnd, st):
    if al_eq(xa_air_v_op_tag(opnd), sym("var")):
        return cons(xa_air_v_op_arg1(opnd), st)
    else:
        return xa_air_h2l_emit_fresh("i64", "l.add", [opnd, [sym("imm-i"), 0]], st)

# Record raw `i64` `rvar` in `u64map` under `dst` and skip boxing when `dst` is in `elide-u64`; else box to
# fixnum (when `fix-safe-p` guarantees `< 2^60`), signed `rt_w1d_i64_to_val`, or unsigned `rt_w1d_u64_to_val`.
def xa_word_u64_box_to(rvar, dst, fix_safe_p, signed_p, st):
    st1 = xa_word_u64_put_map(dst, rvar, signed_p, st)
    if al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st1))):
        return st1
    elif al_truthy(fix_safe_p):
        sh = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), rvar], [sym("imm-i"), 3]], st1)
        return xa_air_h2l_emit_dst(dst, "val", "l.fix.word", [[sym("var"), head(sh)]], [["tag0", True]], tail(sh))
    else:
        rt = ("rt_w1d_i64_to_val" if al_truthy(signed_p) else "rt_w1d_u64_to_val")
        return xa_air_h2l_emit_dst(dst, "val", "call.rt", [[sym("imm-sym"), rt], [sym("var"), rvar]], None, st1)

# True when `rt_b_u64_*` binary op `lop` on raw operands `oa`, `ob` provably yields a result in `[0, 2^60 - 1]`.
def xa_word_u64_bin_fixsafe_p(lop, oa, ob):
    if (al_equal(lop, "l.and") and al_eq(xa_air_v_op_tag(ob), sym("imm-i"))):
        m = xa_air_v_op_arg1(ob)
        return (al_bool((m >= 0)) and al_bool((m < 1152921504606846976)))
    elif (al_equal(lop, "l.shr") and al_eq(xa_air_v_op_tag(ob), sym("imm-i"))):
        k = (xa_air_v_op_arg1(ob) % 64)
        return al_bool((k >= 4))
    else:
        return None

# Emit inline 64-bit rotate (`rotl-p` = left, else right): constant count `1..63` emits the exact 3-instruction
# `l.shl`/`l.shr`/`l.or` idiom matched to 1-insn `ror`/`EXTR`/`i64.rotl` on x86-64, AArch64 and Wasm32.
def xa_word_u64_emit_rot(oa, ob, rotl_p, dst, st):
    if al_eq(xa_air_v_op_tag(ob), sym("imm-i")):
        k0 = (xa_air_v_op_arg1(ob) % 64)
        k = (k0 if al_truthy(rotl_p) else ((64 - k0) % 64))
        if al_num_eq(k, 0):
            vr = xa_word_u64_as_var(oa, st)
            return xa_word_u64_box_to(head(vr), dst, None, None, tail(vr))
        else:
            vr = xa_word_u64_as_var(oa, st)
            xv = [sym("var"), head(vr)]
            s1 = xa_air_h2l_emit_fresh("i64", "l.shl", [xv, [sym("imm-i"), k]], tail(vr))
            s2 = xa_air_h2l_emit_fresh("i64", "l.shr", [xv, [sym("imm-i"), al_wrap((64 - k))]], tail(s1))
            or1 = xa_air_h2l_emit_fresh("i64", "l.or", [[sym("var"), head(s1)], [sym("var"), head(s2)]], tail(s2))
            return xa_word_u64_box_to(head(or1), dst, None, None, tail(or1))
    else:
        vr = xa_word_u64_as_var(oa, st)
        xv = [sym("var"), head(vr)]
        k1 = xa_air_h2l_emit_fresh("i64", "l.and", [ob, [sym("imm-i"), 63]], tail(vr))
        nk = xa_air_h2l_emit_fresh("i64", "l.sub", [[sym("imm-i"), 0], [sym("var"), head(k1)]], tail(k1))
        s1 = xa_air_h2l_emit_fresh(
            "i64",
            ("l.shl" if al_truthy(rotl_p) else "l.shr"),
            [xv, [sym("var"), head(k1)]],
            tail(nk)
        )
        s2 = xa_air_h2l_emit_fresh(
            "i64",
            ("l.shr" if al_truthy(rotl_p) else "l.shl"),
            [xv, [sym("var"), head(nk)]],
            tail(s1)
        )
        or1 = xa_air_h2l_emit_fresh("i64", "l.or", [[sym("var"), head(s1)], [sym("var"), head(s2)]], tail(s2))
        return xa_word_u64_box_to(head(or1), dst, None, None, tail(or1))

# Emit inline unsigned 64-bit div/rem (`l.udiv` / `l.urem`) with explicit `div0` trap unless divisor is a nonzero const.
def xa_word_u64_emit_udiv(lop, oa, ob, dst, st):
    if (al_eq(xa_air_v_op_tag(ob), sym("imm-i")) and (not al_num_eq(xa_air_v_op_arg1(ob), 0))):
        rr = xa_air_h2l_emit_fresh("i64", lop, [oa, ob], st)
        return xa_word_u64_box_to(head(rr), dst, None, None, tail(rr))
    else:
        src = xa_air_h2l_st_src(st)
        nz = xa_air_h2l_emit_fresh("b1", "l.ne", [ob, [sym("imm-i"), 0]], st)
        bro = xa_air_h2l_fresh_blk(tail(nz))
        brt = xa_air_h2l_ensure_type_trap_blk("div0", src, tail(bro))
        st1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_air_h2l_open_blk(head(bro), None, None, __th_3)
                        )(xa_air_h2l_finish_local_trap_blk("div0", head(brt), src, __th_2))
                )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(nz), head(bro), None, head(brt), None, src), __th_1))
        )(tail(brt))
        rr = xa_air_h2l_emit_fresh("i64", lop, [oa, ob], st1)
        return xa_word_u64_box_to(head(rr), dst, None, None, tail(rr))

# True when `call.rt` site `cname` is a `u64` builtin lowered inline by `xa-word-u64-emit`.
def xa_word_u64_call_p(cname, args, dst, valtbl):
    return (
        al_or(
            (
                (
                    al_bool(al_num_eq(xa_list_len(args), 2)) and
                    al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val")
                )
                if al_truthy(xa_word_u64_rt1_p(cname))
                else None
            ),
            lambda: (
                (
                    al_bool(al_num_eq(xa_list_len(args), 3)) and
                    (
                        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
                        al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val")
                    )
                )
                if al_truthy(xa_word_u64_rt2_p(cname))
                else None
            )
        )
        if (not (dst is None))
        else None
    )

# Lower any inline `u64` builtin (`u64`, `u64->i64`, `u64+`..`u64>=`) directly to native AIR-L `i64` ops.
def xa_word_u64_emit(cname, args, orig_args, kmap, valtbl, blocks, dst, st):
    if al_truthy(xa_word_u64_rt1_p(cname)):
        ra = xa_word_u64_unbox_op(nth(1, args), nth(1, orig_args), kmap, valtbl, blocks, st)
        oa = head(ra)
        st1 = tail(ra)
        if al_equal(cname, "rt_b_u64"):
            if (al_eq(xa_air_v_op_tag(oa), sym("imm-i")) and
                (xa_air_v_op_arg1(oa) >= 0) and
                (xa_air_v_op_arg1(oa) <= 1152921504606846975) and
                (not al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st1))))):
                return xa_air_h2l_emit_dst(dst, "val", "h.const", [oa], None, st1)
            else:
                vr = xa_word_u64_as_var(oa, st1)
                return xa_word_u64_box_to(head(vr), dst, None, None, tail(vr))
        elif al_equal(cname, "rt_b_u64_to_i64"):
            if (al_eq(xa_air_v_op_tag(oa), sym("imm-i")) and
                al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(oa))) and
                (not al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st1))))):
                return xa_air_h2l_emit_dst(dst, "val", "h.const", [oa], None, st1)
            else:
                vr = xa_word_u64_as_var(oa, st1)
                return xa_word_u64_box_to(head(vr), dst, None, True, tail(vr))
        elif al_equal(cname, "rt_b_u64_not"):
            rr = xa_air_h2l_emit_fresh("i64", "l.not", [oa], st1)
            return xa_word_u64_box_to(head(rr), dst, None, None, tail(rr))
        else:
            rr = xa_air_h2l_emit_fresh("i64", "l.bswap", [oa], st1)
            return xa_word_u64_box_to(head(rr), dst, None, None, tail(rr))
    else:
        ra = xa_word_u64_unbox_op(nth(1, args), nth(1, orig_args), kmap, valtbl, blocks, st)
        rb = xa_word_u64_unbox_op(nth(2, args), nth(2, orig_args), kmap, valtbl, blocks, tail(ra))
        oa0 = head(ra)
        ob0 = head(rb)
        st2 = tail(rb)
        blop = xa_word_u64_bin_lop(cname)
        clop = xa_word_u64_cmp_lop(cname)
        if (not (blop is None)):
            comm = xa_str_in(blop, "l.add", "l.mul", "l.umulh", "l.and", "l.or", "l.xor")
            sw = (
                (
                    al_eq(xa_air_v_op_tag(oa0), sym("imm-i")) and
                    al_bool((not al_eq(xa_air_v_op_tag(ob0), sym("imm-i"))))
                )
                if al_truthy(comm)
                else None
            )
            oa = (ob0 if al_truthy(sw) else oa0)
            ob = (oa0 if al_truthy(sw) else ob0)
            rr = xa_air_h2l_emit_fresh("i64", blop, [oa, ob], st2)
            return xa_word_u64_box_to(head(rr), dst, xa_word_u64_bin_fixsafe_p(blop, oa, ob), None, tail(rr))
        elif (not (clop is None)):
            cr = xa_air_h2l_emit_fresh("b1", clop, [oa0, ob0], st2)
            tv = xa_air_h2l_emit_fresh("val", "h.const", [[sym("imm-t")]], tail(cr))
            nv = xa_air_h2l_emit_fresh("val", "h.const", [[sym("imm-nil")]], tail(tv))
            return xa_air_h2l_emit_dst(
                dst,
                "val",
                "l.select",
                [[sym("var"), head(cr)], [sym("var"), head(tv)], [sym("var"), head(nv)]],
                None,
                tail(nv)
            )
        elif (al_equal(cname, "rt_b_u64_rotl") or al_equal(cname, "rt_b_u64_rotr")):
            return xa_word_u64_emit_rot(oa0, ob0, al_equal(cname, "rt_b_u64_rotl"), dst, st2)
        elif (al_equal(cname, "rt_b_u64_div") or al_equal(cname, "rt_b_u64_rem")):
            return xa_word_u64_emit_udiv(("l.udiv" if al_equal(cname, "rt_b_u64_div") else "l.urem"), oa0, ob0, dst, st2)
        else:
            cop = ("l.add.c" if al_equal(cname, "rt_b_u64_add_carry") else "l.sub.c")
            sv = xa_air_h2l_fresh_val(st2)
            cv = xa_air_h2l_fresh_val(tail(sv))
            s3 = xa_air_h2l_emit([[head(sv), "i64"], [head(cv), "b1"]], cop, [oa0, ob0], None, tail(cv))
            zr = xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(cv)]], s3)
            return xa_word_u64_box_to(head(zr), dst, True, None, tail(zr))

# Format an AIR-L i64 operand (`var` or `imm-i`) into a canonical key string for intra-block carry CSE, or nil.
# local
def xa_word_l_op_key(op):
    tg = xa_air_v_op_tag(op)
    if al_eq(tg, sym("var")):
        return ("v:" + str(xa_air_v_op_arg1(op)))
    elif al_eq(tg, sym("imm-i")):
        return ("i:" + number_to_string(xa_air_v_op_arg1(op)))
    else:
        return None

# Lexicographic string `<` helper (Stage-0 compliant) for commutative operand-key ordering.
# local
def xa_word_l_str_lt(a, b, i: int, na: int, nb: int):
    if (i >= na):
        return al_bool((na < nb))
    elif (i >= nb):
        return None
    else:
        ca = al_at(a, i)
        cb = al_at(b, i)
        if (ca < cb):
            return True
        elif (ca > cb):
            return None
        else:
            return xa_word_l_str_lt(a, b, al_wrap((i + 1)), na, nb)

# Canonical key for `(l.add|l.add.c a b)` (commutative) or `(l.sub|l.sub.c a b)` (ordered), or nil.
# local
def xa_word_l_addc_key(add_p, a0, a1):
    k0 = xa_word_l_op_key(a0)
    k1 = xa_word_l_op_key(a1)
    if ((k0 is None) or (k1 is None)):
        return None
    elif (al_truthy(add_p) and al_truthy(xa_word_l_str_lt(k1, k0, 0, al_len(k1), al_len(k0)))):
        return ("a|" + (k1 + ("|" + k0)))
    else:
        return (("a|" if al_truthy(add_p) else "s|") + (k0 + ("|" + k1)))

# True when `vn` is referenced by any instruction operand in `insts[i..hi)`.
# local
def xa_word_l_var_used_in_p(insts: list[Any], i: int, hi: int, vn):
    if (i >= hi):
        return None
    elif al_truthy(xa_word_l_ops_has_var_p(xa_air_inst_args(al_vec_ref(insts, i)), vn)):
        return True
    else:
        return xa_word_l_var_used_in_p(insts, al_wrap((i + 1)), hi, vn)

# True when operand list `ops` contains `(var vn)`.
def xa_word_l_ops_has_var_p(ops, vn):
    if (ops is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) and al_equal(xa_air_v_op_arg1(head(ops)), vn)):
        return True
    else:
        return xa_word_l_ops_has_var_p(tail(ops), vn)

# Zero-alloc scan: true when block vector contains any `l.add.c` or `l.sub.c` instruction.
# local
def xa_word_l_has_addc_insts_p(insts: list[Any], i: int, n: int):
    if (i >= n):
        return None
    else:
        op = str(xa_air_inst_op(al_vec_ref(insts, i)))
        if (al_equal(op, "l.add.c") or al_equal(op, "l.sub.c")):
            return True
        else:
            return xa_word_l_has_addc_insts_p(insts, al_wrap((i + 1)), n)

# Zero-alloc scan across blocks `b..nb-1` for any `l.add.c` or `l.sub.c` instruction.
# local
def xa_word_l_has_addc_blks_p(blocks: list[Any], b: int, nb: int):
    if (b >= nb):
        return None
    elif al_truthy((
        lambda is_:
            xa_word_l_has_addc_insts_p(is_, 0, al_len(is_))
    )(xa_air_blk_insts(al_vec_ref(blocks, b)))):
        return True
    else:
        return xa_word_l_has_addc_blks_p(blocks, al_wrap((b + 1)), nb)

# Scan one block `insts[i..n)` for redundant `l.add`/`l.add.c` and `l.sub`/`l.sub.c` pairs sharing operands.
# Returns `(drop-m repl-m subst chg)` where `drop-m` maps deleted indices and `repl-m` maps moved `l.add.c` indices.
# local
def xa_word_l_cse_addc_scan(insts: list[Any], i: int, n: int, add_m, avail_m, drop_m, repl_m, subst, chg):
    if (i >= n):
        return [drop_m, repl_m, subst, chg]
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        if ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and
            pairp(dsts) and
            (tail(dsts) is None) and
            al_equal(str(xa_air_v_dst_type(head(dsts))), "i64") and
            (xa_air_inst_facts(ins) is None) and
            al_num_eq(xa_list_len(args), 2)):
            dn = xa_air_v_dst_name(head(dsts))
            k = xa_word_l_addc_key(al_equal(op, "l.add"), nth(0, args), nth(1, args))
            av = (None if (k is None) else avail_m.get(k))
            if (not (av is None)):
                return xa_word_l_cse_addc_scan(insts, al_wrap((i + 1)), n, add_m, avail_m, map_put(drop_m, i, True), repl_m, map_put(subst, dn, [sym("var"), av]), True)
            elif (not (k is None)):
                return xa_word_l_cse_addc_scan(insts, al_wrap((i + 1)), n, map_put(add_m, k, cons(i, dn)), avail_m, drop_m, repl_m, subst, chg)
            else:
                return xa_word_l_cse_addc_scan(insts, al_wrap((i + 1)), n, add_m, avail_m, drop_m, repl_m, subst, chg)
        elif ((al_equal(op, "l.add.c") or al_equal(op, "l.sub.c")) and
            pairp(dsts) and
            pairp(tail(dsts)) and
            (tail(tail(dsts)) is None) and
            al_equal(str(xa_air_v_dst_type(nth(0, dsts))), "i64") and
            al_num_eq(xa_list_len(args), 2)):
            s2 = xa_air_v_dst_name(nth(0, dsts))
            k = xa_word_l_addc_key(al_equal(op, "l.add.c"), nth(0, args), nth(1, args))
            prev = (None if (k is None) else add_m.get(k))
            if (prev is None):
                return xa_word_l_cse_addc_scan(insts, al_wrap((i + 1)), n, add_m, (avail_m if (k is None) else map_put(avail_m, k, s2)), drop_m, repl_m, subst, chg)
            else:
                j = head(prev)
                s1 = tail(prev)
                add1 = map_del(add_m, k)
                if (not al_truthy(xa_word_l_var_used_in_p(insts, al_wrap((j + 1)), i, s1))):
                    return xa_word_l_cse_addc_scan(insts, al_wrap((i + 1)), n, add1, map_put(avail_m, k, s2), map_put(drop_m, j, True), repl_m, map_put(subst, s1, [sym("var"), s2]), True)
                else:
                    moved = xa_air_mk_inst(
                        [[s1, "i64"], nth(1, dsts)],
                        op,
                        args,
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    )
                    return xa_word_l_cse_addc_scan(insts, al_wrap((i + 1)), n, add1, map_put(avail_m, k, s1), map_put(drop_m, i, True), map_put(repl_m, j, moved), map_put(subst, s2, [sym("var"), s1]), True)
        else:
            return xa_word_l_cse_addc_scan(insts, al_wrap((i + 1)), n, add_m, avail_m, drop_m, repl_m, subst, chg)

# Rebuild one block's instructions after `xa-word-l-cse-addc-scan`.
# local
def xa_word_l_cse_addc_rebuild(insts: list[Any], i: int, n: int, drop_m, repl_m, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    elif (i in drop_m):
        return xa_word_l_cse_addc_rebuild(insts, al_wrap((i + 1)), n, drop_m, repl_m, acc)
    elif (i in repl_m):
        return xa_word_l_cse_addc_rebuild(insts, al_wrap((i + 1)), n, drop_m, repl_m, cons(repl_m.get(i), acc))
    else:
        return xa_word_l_cse_addc_rebuild(insts, al_wrap((i + 1)), n, drop_m, repl_m, cons(al_vec_ref(insts, i), acc))

# Walk blocks `b..nb-1`, fusing redundant `l.add`+`l.add.c` and `l.sub`+`l.sub.c` pairs in place.
# local
def xa_word_l_cse_addc_blks(blocks: list[Any], b: int, nb: int, subst, acc, chg):
    if (b >= nb):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blocks), subst, chg]
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ni = al_len(insts)
        sr = (
            xa_word_l_cse_addc_scan(insts, 0, ni, {}, {}, {}, {}, subst, None)
            if al_truthy(xa_word_l_has_addc_insts_p(insts, 0, ni))
            else [{}, {}, subst, None]
        )
        if al_truthy(nth(3, sr)):
            nblk = xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_word_l_cse_addc_rebuild(insts, 0, ni, nth(0, sr), nth(1, sr), None),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
            return xa_word_l_cse_addc_blks(blocks, al_wrap((b + 1)), nb, nth(2, sr), cons(nblk, acc), True)
        else:
            return xa_word_l_cse_addc_blks(blocks, al_wrap((b + 1)), nb, subst, cons(blk, acc), chg)

# Function-level CSE pass eliminating duplicate `l.add`/`l.sub` paired with `l.add.c`/`l.sub.c` on the same operands.
def xa_word_l_cse_addc_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    if (not al_truthy(xa_word_l_has_addc_blks_p(blocks, 0, nb))):
        return fn
    else:
        r = xa_word_l_cse_addc_blks(blocks, 0, nb, {}, None, None)
        if (not al_truthy(nth(2, r))):
            return fn
        else:
            bs0 = nth(0, r)
            sub = nth(1, r)
            bs1 = (
                bs0
                if al_num_eq(al_len(sub), 0)
                else xa_air_opt_apply_subst_blks(bs0, 0, al_len(bs0), sub, None)
            )
            return xa_air_opt_rebuild_fn(fn, bs1)

# Strength-reduce `l.umulh` on constant operands: exact constant fold, 0/1 -> 0, or 2^k (1..63) -> `l.shr x (64 - k)`.
# Returns `(list 'const rv)`, `(list 'shr x-op shift)`, or nil.
def xa_word_l_sr_umulh(a0, a1, ca, cb):
    if ((not (ca is None)) and
        (not (cb is None)) and
        al_truthy(xa_air_opt_kb_word_p(tail(ca))) and
        al_truthy(xa_air_opt_kb_word_p(tail(cb)))):
        ua = xa_air_opt_u64_wrap(tail(ca))
        ub = xa_air_opt_u64_wrap(tail(cb))
        return [sym("const"), xa_air_opt_i64_wrap(al_div((ua * ub), 18446744073709551616))]
    elif (((not (cb is None)) and al_truthy(xa_air_opt_kb_word_p(tail(cb)))) or
        ((not (ca is None)) and al_truthy(xa_air_opt_kb_word_p(tail(ca))))):
        right_p = (xa_air_opt_kb_word_p(tail(cb)) if (not (cb is None)) else None)
        x_op = (a0 if al_truthy(right_p) else a1)
        uc = xa_air_opt_u64_wrap((tail(cb) if al_truthy(right_p) else tail(ca)))
        if (al_num_eq(uc, 0) or al_num_eq(uc, 1)):
            return [sym("const"), 0]
        else:
            k = xa_air_opt_u64_pow2_exp(uc)
            if ((k >= 1) and (k <= 63)):
                return [sym("shr"), x_op, al_wrap((64 - k))]
            else:
                return None
    else:
        return None

# Fold `(l.loadx (type T) base (l.add idx (i k)) (i sc) [(i d)])` to `(l.loadx (type T) base idx (i sc) (i k*sc+d))`
# whenever `def-m` proves `idx + k` and `0 <= k*sc + d <= 2^31 - 1` (valid on x86-64, AArch64 and Wasm32).
def xa_word_l_fold_loadx_add(dsts, args, facts, isrc, attrs, def_m):
    n = xa_list_len(args)
    if ((n < 4) or
        (n > 5) or
        (not al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type"))) or
        (not al_eq(xa_air_v_op_tag(nth(2, args)), sym("var"))) or
        (not al_eq(xa_air_v_op_tag(nth(3, args)), sym("imm-i")))):
        return None
    else:
        di = def_m.get(xa_air_v_op_arg1(nth(2, args)))
        if ((di is None) or
            (not al_eq(head(di), sym("add-imm"))) or
            (not al_eq(xa_air_v_op_tag(nth(1, di)), sym("var")))):
            return None
        else:
            k = nth(2, di)
            sc = xa_air_v_op_arg1(nth(3, args))
            d = (
                (xa_air_v_op_arg1(nth(4, args)) if al_eq(xa_air_v_op_tag(nth(4, args)), sym("imm-i")) else None)
                if al_num_eq(n, 5)
                else 0
            )
            if ((d is None) or
                (not numberp(k)) or
                f64p(k) or
                (not numberp(sc)) or
                (sc < 1) or
                (sc > 8) or
                (k < -268435456) or
                (k > 268435456)):
                return None
            else:
                comb = ((k * sc) + d)
                if ((comb >= 0) and (comb <= 2147483647)):
                    return xa_air_mk_inst(
                        dsts,
                        "l.loadx",
                        [nth(0, args), nth(1, args), nth(1, di), nth(3, args), [sym("imm-i"), comb]],
                        facts,
                        isrc,
                        attrs
                    )
                else:
                    return None

# Check whether every incoming edge slot `j` passes either `(var pname)` or one agreeing `(imm-i K)` constant.
# Returns `(list 'imm-i K)` when all non-self incoming values match, or nil.
def xa_word_l_sc_check_imm(edges, j, pname, rep):
    if (edges is None):
        return rep
    else:
        arg = nth(j, head(edges))
        tg = xa_air_v_op_tag(arg)
        if (al_eq(tg, sym("var")) and al_equal(xa_air_v_op_arg1(arg), pname)):
            return xa_word_l_sc_check_imm(tail(edges), j, pname, rep)
        elif al_eq(tg, sym("imm-i")):
            if (rep is None):
                return xa_word_l_sc_check_imm(tail(edges), j, pname, arg)
            elif al_equal(rep, arg):
                return xa_word_l_sc_check_imm(tail(edges), j, pname, rep)
            else:
                return None
        else:
            return None

# Strength-reduction step for `l.umulh` inside `xa-air-opt-l-sr-insts`: folds constant pairs, 0/1 -> 0, or 2^k -> `l.shr`.
def xa_word_l_sr_umulh_step(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, a0, a1, ca, cb, facts, isrc, attrs, fit61_m, alloc_m, fstore1):
    ur = xa_word_l_sr_umulh(a0, a1, ca, cb)
    if (ur is None):
        return xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            tag0_m,
            ci64_m,
            cb1_m,
            not_b1_m,
            def_m,
            subst,
            ext1,
            tmp_id,
            acc_keep,
            nchg_keep
        )
    elif al_eq(head(ur), sym("const")):
        rv = nth(1, ur)
        nins = xa_air_mk_inst(dsts, "l.add", [[sym("imm-i"), rv], [sym("imm-i"), 0]], facts, isrc, attrs)
        nsubst = map_put(subst, d0, [sym("imm-i"), rv])
        nci64 = map_put(ci64_m, d0, rv)
        ntag0 = (map_put(tag0_m, d0, True) if al_num_eq((rv % 8), 0) else tag0_m)
        nfit = (map_put(fit61_m, d0, True) if al_truthy(xa_air_l_fixnum_fits(rv)) else fit61_m)
        return xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            ntag0,
            nci64,
            cb1_m,
            not_b1_m,
            def_m,
            nsubst,
            [nfit, alloc_m, fstore1],
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True),
            True
        )
    else:
        nins = xa_air_mk_inst(dsts, "l.shr", [nth(1, ur), [sym("imm-i"), nth(2, ur)]], facts, isrc, attrs)
        return xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            tag0_m,
            ci64_m,
            cb1_m,
            not_b1_m,
            def_m,
            subst,
            ext1,
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True),
            True
        )

# Reject replacing a block parameter carrying a `(kind K)` or `(tag T)` fact with an AIR-H `h.check` or
# `h.refine` dst whose SSA name H2L may substitute back to its unrefined operand (erasing the fact before AIR-L).
# local
def xa_word_l_sc_hcheck_loss_p(pfacts, vfacts, ve):
    return (
        (
            al_or(
                xa_air_opt_tags_has_p(pfacts, "kind"),
                lambda: al_or(
                    xa_air_opt_tags_has_p(pfacts, "tag"),
                    lambda: al_or(xa_air_opt_tags_has_p(vfacts, "kind"), lambda: xa_air_opt_tags_has_p(vfacts, "tag"))
                )
            )
            if al_truthy((lambda op: (al_equal(op, "h.check") or al_equal(op, "h.refine")))(str(nth(5, ve))))
            else None
        )
        if (xa_list_len(ve) >= 6)
        else None
    )

# Resolve one block parameter `p` to an invariant dominating `'var` or an agreeing `'imm-i` constant (for raw `i64`
# params without facts), or nil if non-trivial.
def xa_word_l_sc_resolve_param(pname, pty, pfacts, vfacts, edges, j, bp_set, b_rpo, rpo_num, valtbl, orig_blocks, mut_m, subst):
    if (al_truthy(xa_air_opt_l_sc_protected_fact_p(pfacts)) or
        al_truthy(xa_air_opt_l_sc_protected_fact_p(vfacts))):
        return None
    else:
        rep = xa_air_opt_l_sc_check_param(edges, j, pname, None)
        if ((not (rep is None)) and (not (rep in bp_set))):
            root_op = xa_air_opt_subst_resolve([sym("var"), rep], subst, 0)
            root_nm = (head(tail(root_op)) if (pairp(root_op) and al_eq(head(root_op), sym("var"))) else None)
            ve = (valtbl.get(root_nm) if ((not (root_nm is None)) and (not (root_nm in bp_set))) else None)
            def_rpo = (None if (ve is None) else xa_air_opt_rn_get(rpo_num, nth(3, ve)))
            if ((not (ve is None)) and
                (not (def_rpo is None)) and
                (def_rpo < b_rpo) and
                al_truthy(xa_air_type_eq_p(pty, nth(1, ve))) and
                al_truthy(xa_air_opt_l_sc_facts_compat_p(pfacts, nth(2, ve))) and
                al_truthy(xa_air_opt_l_sc_facts_compat_p(vfacts, nth(2, ve))) and
                (not al_truthy(xa_air_opt_tags_has_p(nth(2, ve), "unique"))) and
                (not al_truthy(xa_air_opt_tags_has_p(nth(2, ve), "young"))) and
                (not al_truthy(xa_word_l_sc_hcheck_loss_p(pfacts, vfacts, ve))) and
                al_truthy(xa_air_opt_l_sc_imm_ok_p(pname, root_nm, ve, valtbl, orig_blocks, mut_m))):
                return root_op
            elif (pairp(root_op) and
                al_eq(head(root_op), sym("imm-i")) and
                al_equal(str(pty), "i64") and
                (pfacts is None) and
                (vfacts is None)):
                return root_op
            else:
                return None
        elif (al_equal(str(pty), "i64") and (pfacts is None) and (vfacts is None)):
            return xa_word_l_sc_check_imm(edges, j, pname, None)
        else:
            return None

# Track constant fixnum pass-through for `call.rt rt_b_u64` (`[0, 2^60 - 1]`) and `rt_b_u64_to_i64` in AIR-H caller
# constant propagation (`xa-air-opt-kd-caller-consts`).
def xa_word_kd_caller_u64_const(dn, args, cm):
    if (not (pairp(args) and
        pairp(tail(args)) and
        (tail(tail(args)) is None) and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
        al_eq(xa_air_v_op_tag(head(tail(args))), sym("var")))):
        return cm
    else:
        nm = str(xa_air_v_op_arg1(head(args)))
        r = cm.get(xa_air_v_op_arg1(head(tail(args))))
        if (pairp(r) and
            al_num_eq(head(r), tail(r)) and
            al_num_eq((head(r) % 8), 0) and
            (al_equal(nm, "rt_b_u64_to_i64") or
                (al_equal(nm, "rt_b_u64") and (head(r) >= 0) and (head(r) <= 9223372036854775800)))):
            return map_put(cm, dn, r)
        else:
            return cm

