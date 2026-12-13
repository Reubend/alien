// [Alien pure view (rust) | 185 fns, 0 structs | 0 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Builtin table partition for the word builtins, consulted by xa-builtin-info-b, -fx and -st after their own
/// entries: `(arity direct-rt-label closure-rt-label)`, or nil for any other name.
pub fn xa_word_builtin_info(name: Val) -> Val {
    if (name == "bytes-u16-at") {
        vec![2, "rt_b_bytes_u16_at", "rt_clo_bytes_u16_at"]
    } else if (name == "bytes-u56-at") {
        vec![2, "rt_b_bytes_u56_at", "rt_clo_bytes_u56_at"]
    } else if (name == "bytes-u16be-at") {
        vec![2, "rt_b_bytes_u16be_at", "rt_clo_bytes_u16be_at"]
    } else if (name == "bytes-u32be-at") {
        vec![2, "rt_b_bytes_u32be_at", "rt_clo_bytes_u32be_at"]
    } else if (name == "fxmulhi") {
        vec![2, "rt_b_fxmulhi", "rt_clo_fxmulhi"]
    } else if (name == "strbuf-push-u16!") {
        vec![2, "rt_b_strbuf_push_u16", "rt_clo_strbuf_push_u16"]
    } else if (name == "strbuf-push-u32!") {
        vec![2, "rt_b_strbuf_push_u32", "rt_clo_strbuf_push_u32"]
    } else if (name == "strbuf-push-u56!") {
        vec![2, "rt_b_strbuf_push_u56", "rt_clo_strbuf_push_u56"]
    } else if (name == "strbuf-push-u64!") {
        vec![2, "rt_b_strbuf_push_u64", "rt_clo_strbuf_push_u64"]
    } else if (name == "bytes-f64-at") {
        vec![2, "rt_b_bytes_f64_at", "rt_clo_bytes_f64_at"]
    } else if (name == "bytes-f32-at") {
        vec![2, "rt_b_bytes_f32_at", "rt_clo_bytes_f32_at"]
    } else if (name == "bytes-f64be-at") {
        vec![2, "rt_b_bytes_f64be_at", "rt_clo_bytes_f64be_at"]
    } else if (name == "f64-vec-make") {
        vec![2, "rt_b_f64_vec_make", "rt_clo_f64_vec_make"]
    } else if (name == "vec-make") {
        vec![2, "rt_b_vec_make", "rt_clo_vec_make"]
    } else if (name == "bytes-ascii-upcase") {
        vec![1, "rt_b_bytes_ascii_upcase", "rt_clo_bytes_ascii_upcase"]
    } else if (name == "bytes-ascii-downcase") {
        vec![1, "rt_b_bytes_ascii_downcase", "rt_clo_bytes_ascii_downcase"]
    } else if (name == "bytes-xxh32") {
        vec![4, "rt_b_bytes_xxh32", "rt_clo_bytes_xxh32"]
    } else if (name == "bytes-xxh64") {
        vec![4, "rt_b_bytes_xxh64", "rt_clo_bytes_xxh64"]
    } else if (name == "bytes-xxh64-low") {
        vec![4, "rt_b_bytes_xxh64_low", "rt_clo_bytes_xxh64_low"]
    } else if (name == "strbuf-push-f64!") {
        vec![2, "rt_b_strbuf_push_f64", "rt_clo_strbuf_push_f64"]
    } else if (name == "strbuf-push-f32!") {
        vec![2, "rt_b_strbuf_push_f32", "rt_clo_strbuf_push_f32"]
    } else if (name == "bytes-aes128-ecb-block") {
        vec![2, "rt_b_bytes_aes128_ecb_block", "rt_clo_bytes_aes128_ecb_block"]
    } else if (name == "bytes-aes256-ecb-block") {
        vec![2, "rt_b_bytes_aes256_ecb_block", "rt_clo_bytes_aes256_ecb_block"]
    } else if (name == "bytes-aes128-ecb-decrypt-block") {
        vec![2, "rt_b_bytes_aes128_ecb_decrypt_block", "rt_clo_bytes_aes128_ecb_decrypt_block"]
    } else if (name == "bytes-aes256-ecb-decrypt-block") {
        vec![2, "rt_b_bytes_aes256_ecb_decrypt_block", "rt_clo_bytes_aes256_ecb_decrypt_block"]
    } else if (name == "bytes-aes128-cbc-mac") {
        vec![3, "rt_b_bytes_aes128_cbc_mac", "rt_clo_bytes_aes128_cbc_mac"]
    } else if (name == "bytes-aes128-ctr32be") {
        vec![3, "rt_b_bytes_aes128_ctr32be", "rt_clo_bytes_aes128_ctr32be"]
    } else if (name == "bytes-aes128-gcm-seal") {
        vec![4, "rt_b_bytes_aes128_gcm_seal", "rt_clo_bytes_aes128_gcm_seal"]
    } else if (name == "bytes-aes128-gcm-open") {
        vec![4, "rt_b_bytes_aes128_gcm_open", "rt_clo_bytes_aes128_gcm_open"]
    } else if (name == "bytes-aes256-gcm-seal") {
        vec![4, "rt_b_bytes_aes256_gcm_seal", "rt_clo_bytes_aes256_gcm_seal"]
    } else if (name == "bytes-aes256-gcm-open") {
        vec![4, "rt_b_bytes_aes256_gcm_open", "rt_clo_bytes_aes256_gcm_open"]
    } else if (name == "bytes-aes128-gcm-seal-iv") {
        vec![4, "rt_b_bytes_aes128_gcm_seal_iv", "rt_clo_bytes_aes128_gcm_seal_iv"]
    } else if (name == "bytes-aes128-gcm-open-iv") {
        vec![4, "rt_b_bytes_aes128_gcm_open_iv", "rt_clo_bytes_aes128_gcm_open_iv"]
    } else if (name == "bytes-aes256-gcm-seal-iv") {
        vec![4, "rt_b_bytes_aes256_gcm_seal_iv", "rt_clo_bytes_aes256_gcm_seal_iv"]
    } else if (name == "bytes-aes256-gcm-open-iv") {
        vec![4, "rt_b_bytes_aes256_gcm_open_iv", "rt_clo_bytes_aes256_gcm_open_iv"]
    } else if (name == "bytes-chacha20-poly1305-seal") {
        vec![4, "rt_b_bytes_chacha20_poly1305_seal", "rt_clo_bytes_chacha20_poly1305_seal"]
    } else if (name == "bytes-chacha20-poly1305-open") {
        vec![4, "rt_b_bytes_chacha20_poly1305_open", "rt_clo_bytes_chacha20_poly1305_open"]
    } else if (name == "bytes-aes256-gcm-siv-seal") {
        vec![4, "rt_b_bytes_aes256_gcm_siv_seal", "rt_clo_bytes_aes256_gcm_siv_seal"]
    } else if (name == "bytes-aes256-gcm-siv-open") {
        vec![4, "rt_b_bytes_aes256_gcm_siv_open", "rt_clo_bytes_aes256_gcm_siv_open"]
    } else if (name == "secret-slot-from-bytes") {
        vec![1, "rt_b_secret_slot_from_bytes", "rt_clo_secret_slot_from_bytes"]
    } else if (name == "secret-slot-from-ffi") {
        vec![2, "rt_b_secret_slot_from_ffi", "rt_clo_secret_slot_from_ffi"]
    } else if (name == "secret-slot-random") {
        vec![1, "rt_b_secret_slot_random", "rt_clo_secret_slot_random"]
    } else if (name == "secret-slot-len") {
        vec![1, "rt_b_secret_slot_len", "rt_clo_secret_slot_len"]
    } else if (name == "secret-slot-live-p") {
        vec![1, "rt_b_secret_slot_live_p", "rt_clo_secret_slot_live_p"]
    } else if (name == "secret-slot-slice") {
        vec![3, "rt_b_secret_slot_slice", "rt_clo_secret_slot_slice"]
    } else if (name == "secret-slot-concat") {
        vec![2, "rt_b_secret_slot_concat", "rt_clo_secret_slot_concat"]
    } else if (name == "secret-slot-wipe!") {
        vec![1, "rt_b_secret_slot_wipe", "rt_clo_secret_slot_wipe"]
    } else if (name == "secret-slot-aead-seal") {
        vec![5, "rt_b_secret_slot_aead_seal", "rt_clo_secret_slot_aead_seal"]
    } else if (name == "secret-slot-aead-open") {
        vec![5, "rt_b_secret_slot_aead_open", "rt_clo_secret_slot_aead_open"]
    } else if (name == "secret-slot-aead-seal-into") {
        vec![7, "rt_b_secret_slot_aead_seal_into", "rt_clo_secret_slot_aead_seal_into"]
    } else if (name == "secret-slot-aead-open-into") {
        vec![7, "rt_b_secret_slot_aead_open_into", "rt_clo_secret_slot_aead_open_into"]
    } else if (name == "secret-slot-tls13-seal") {
        vec![5, "rt_b_secret_slot_tls13_seal", "rt_clo_secret_slot_tls13_seal"]
    } else if (name == "secret-slot-tls13-open") {
        vec![4, "rt_b_secret_slot_tls13_open", "rt_clo_secret_slot_tls13_open"]
    } else if (name == "secret-slot-hmac-into") {
        vec![3, "rt_b_secret_slot_hmac_into", "rt_clo_secret_slot_hmac_into"]
    } else if (name == "secret-slot-hkdf-expand") {
        vec![4, "rt_b_secret_slot_hkdf_expand", "rt_clo_secret_slot_hkdf_expand"]
    } else if (name == "secret-slot-hkdf-iv12") {
        vec![3, "rt_b_secret_slot_hkdf_iv12", "rt_clo_secret_slot_hkdf_iv12"]
    } else if (name == "secret-slot-aes128-ecb") {
        vec![2, "rt_b_secret_slot_aes128_ecb", "rt_clo_secret_slot_aes128_ecb"]
    } else if (name == "secret-slot-ct-eq") {
        vec![2, "rt_b_secret_slot_ct_eq", "rt_clo_secret_slot_ct_eq"]
    } else if (name == "bytes-keccak-f1600") {
        vec![1, "rt_b_bytes_keccak_f1600", "rt_clo_bytes_keccak_f1600"]
    } else if (name == "bytes-sha512") {
        vec![1, "rt_b_bytes_sha512", "rt_clo_bytes_sha512"]
    } else if (name == "bytes-sha384") {
        vec![1, "rt_b_bytes_sha384", "rt_clo_bytes_sha384"]
    } else if (name == "bytes-sha1") {
        vec![1, "rt_b_bytes_sha1", "rt_clo_bytes_sha1"]
    } else if (name == "bytes-hmac-sha1") {
        vec![2, "rt_b_bytes_hmac_sha1", "rt_clo_bytes_hmac_sha1"]
    } else if (name == "bytes-hmac-sha256-init") {
        vec![1, "rt_b_bytes_hmac_sha256_init", "rt_clo_bytes_hmac_sha256_init"]
    } else if (name == "bytes-hmac-sha256-mac") {
        vec![2, "rt_b_bytes_hmac_sha256_mac", "rt_clo_bytes_hmac_sha256_mac"]
    } else if (name == "bytes-sha256-midstate") {
        vec![1, "rt_b_bytes_sha256_midstate", "rt_clo_bytes_sha256_midstate"]
    } else if (name == "bytes-sha256-from-midstate") {
        vec![5, "rt_b_bytes_sha256_from_midstate", "rt_clo_bytes_sha256_from_midstate"]
    } else if (name == "bytes-sha256-slice") {
        vec![4, "rt_b_bytes_sha256_slice", "rt_clo_bytes_sha256_slice"]
    } else if (name == "bytes-blake2b") {
        vec![3, "rt_b_bytes_blake2b", "rt_clo_bytes_blake2b"]
    } else if (name == "bytes-blake2b-param") {
        vec![5, "rt_b_bytes_blake2b_param", "rt_clo_bytes_blake2b_param"]
    } else if (name == "bytes-modexp-ct") {
        vec![3, "rt_b_bytes_modexp_ct", "rt_clo_bytes_modexp_ct"]
    } else if (name == "bytes-keccak-absorb") {
        vec![3, "rt_b_bytes_keccak_absorb", "rt_clo_bytes_keccak_absorb"]
    } else if (name == "bytes-keccak-sponge") {
        vec![4, "rt_b_bytes_keccak_sponge", "rt_clo_bytes_keccak_sponge"]
    } else if (name == "bytes-keccak-f1600-4x") {
        vec![1, "rt_b_bytes_keccak_f1600_4x", "rt_clo_bytes_keccak_f1600_4x"]
    } else if (name == "bytes-keccak-xof4x") {
        vec![4, "rt_b_bytes_keccak_xof4x", "rt_clo_bytes_keccak_xof4x"]
    } else if (name == "f64->bits") {
        vec![1, "rt_b_f64_to_bits", "rt_clo_f64_to_bits"]
    } else if (name == "bits->f64") {
        vec![1, "rt_b_bits_to_f64", "rt_clo_bits_to_f64"]
    } else if (name == "f16-bits->f32") {
        vec![1, "rt_b_f16_bits_to_f32", "rt_clo_f16_bits_to_f32"]
    } else if (name == "f32->f16-bits") {
        vec![1, "rt_b_f32_to_f16_bits", "rt_clo_f32_to_f16_bits"]
    } else if (name == "i64-popcnt") {
        vec![1, "rt_b_i64_popcnt", "rt_clo_i64_popcnt"]
    } else if (name == "i64-ctz") {
        vec![1, "rt_b_i64_ctz", "rt_clo_i64_ctz"]
    } else if (name == "i64-clz") {
        vec![1, "rt_b_i64_clz", "rt_clo_i64_clz"]
    } else if (name == "crc32-ieee-str") {
        vec![4, "rt_b_crc32_ieee_str", "rt_clo_crc32_ieee_str"]
    } else if (name == "crc32-ieee-u8-vec") {
        vec![4, "rt_b_crc32_ieee_u8_vec", "rt_clo_crc32_ieee_u8_vec"]
    } else if (name == "adler32-update") {
        vec![4, "rt_b_adler32_update", "rt_clo_adler32_update"]
    } else if (name == "adler32-combine") {
        vec![3, "rt_b_adler32_combine", "rt_clo_adler32_combine"]
    } else if (name == "u64") {
        vec![1, "rt_b_u64", "rt_clo_u64"]
    } else if (name == "u64->i64") {
        vec![1, "rt_b_u64_to_i64", "rt_clo_u64_to_i64"]
    } else if (name == "u64-not") {
        vec![1, "rt_b_u64_not", "rt_clo_u64_not"]
    } else if (name == "u64-bswap") {
        vec![1, "rt_b_u64_bswap", "rt_clo_u64_bswap"]
    } else if (name == "u64+") {
        vec![2, "rt_b_u64_add", "rt_clo_u64_add"]
    } else if (name == "u64-") {
        vec![2, "rt_b_u64_sub", "rt_clo_u64_sub"]
    } else if (name == "u64*") {
        vec![2, "rt_b_u64_mul", "rt_clo_u64_mul"]
    } else if (name == "u64-mulhi") {
        vec![2, "rt_b_u64_mulhi", "rt_clo_u64_mulhi"]
    } else if (name == "u64-div") {
        vec![2, "rt_b_u64_div", "rt_clo_u64_div"]
    } else if (name == "u64-rem") {
        vec![2, "rt_b_u64_rem", "rt_clo_u64_rem"]
    } else if (name == "u64-add-carry") {
        vec![2, "rt_b_u64_add_carry", "rt_clo_u64_add_carry"]
    } else if (name == "u64-sub-borrow") {
        vec![2, "rt_b_u64_sub_borrow", "rt_clo_u64_sub_borrow"]
    } else if (name == "u64-and") {
        vec![2, "rt_b_u64_and", "rt_clo_u64_and"]
    } else if (name == "u64-or") {
        vec![2, "rt_b_u64_or", "rt_clo_u64_or"]
    } else if (name == "u64-xor") {
        vec![2, "rt_b_u64_xor", "rt_clo_u64_xor"]
    } else if (name == "u64-shl") {
        vec![2, "rt_b_u64_shl", "rt_clo_u64_shl"]
    } else if (name == "u64-shr") {
        vec![2, "rt_b_u64_shr", "rt_clo_u64_shr"]
    } else if (name == "u64-sar") {
        vec![2, "rt_b_u64_sar", "rt_clo_u64_sar"]
    } else if (name == "u64-rotl") {
        vec![2, "rt_b_u64_rotl", "rt_clo_u64_rotl"]
    } else if (name == "u64-rotr") {
        vec![2, "rt_b_u64_rotr", "rt_clo_u64_rotr"]
    } else if (name == "u64=") {
        vec![2, "rt_b_u64_eq", "rt_clo_u64_eq"]
    } else if (name == "u64<") {
        vec![2, "rt_b_u64_lt", "rt_clo_u64_lt"]
    } else if (name == "u64<=") {
        vec![2, "rt_b_u64_le", "rt_clo_u64_le"]
    } else if (name == "u64>") {
        vec![2, "rt_b_u64_gt", "rt_clo_u64_gt"]
    } else if (name == "u64>=") {
        vec![2, "rt_b_u64_ge", "rt_clo_u64_ge"]
    } else {
        None
    }
}

/// The strbuf integer appends: two arguments, builder first, returning the builder (an affine update for FBIP).
pub fn xa_word_push_p(hn: Val) -> Val {
    xa_str_in(hn, "strbuf-push-u16!", "strbuf-push-u32!", "strbuf-push-u56!", "strbuf-push-u64!")
}

/// The strbuf float appends, shaped like the integer ones: the 8 IEEE-754 bytes of a number as f64, or the 4 of its
/// single rounding.
pub fn xa_word_pushf_p(hn: Val) -> Val {
    xa_str_in(hn, "strbuf-push-f64!", "strbuf-push-f32!")
}

/// Pure two-argument word builtins (the existing `bytes-u32-at` included) that never allocate and always return a
/// fixnum (static type `i64`).
pub fn xa_word_pure2_p(hn: Val) -> Val {
    xa_str_in(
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
}

/// The float string loads: little-endian f64, little-endian f32 widened to f64 and big-endian f64.
pub fn xa_word_f64load_p(hn: Val) -> Val {
    xa_str_in(hn, "bytes-f64-at", "bytes-f32-at", "bytes-f64be-at")
}

/// The ASCII case maps, each returning its argument itself when no byte changes.
pub fn xa_word_case_p(hn: Val) -> Val {
    xa_str_in(hn, "bytes-ascii-upcase", "bytes-ascii-downcase")
}

/// The range hashes `(s start end seed)`: XXH32, the exact XXH64 and the low 32 bits of the XXH64.
pub fn xa_word_xxh_p(hn: Val) -> Val {
    xa_str_in(hn, "bytes-xxh32", "bytes-xxh64", "bytes-xxh64-low")
}

/// The 4-argument AEAD seal/open builtins `(key nonce aad data)`.
pub fn xa_word_aead4_p(hn: Val) -> Val {
    xa_str_in(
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
}

/// The Keccak builtins `(bytes-keccak-f1600 st)`, `(bytes-keccak-absorb msg rate ds)`,
/// `(bytes-keccak-sponge msg rate ds outlen)` and the 4-way `(bytes-keccak-f1600-4x st4)` and
/// `(bytes-keccak-xof4x msgs rate ds outlen)`, keyed by their exact arity.
pub fn xa_word_keccak_p(hn: Val, argc: Val) -> Val {
    if (hn == "bytes-keccak-f1600") {
        (argc == 1)
    } else if (hn == "bytes-keccak-absorb") {
        (argc == 3)
    } else if (hn == "bytes-keccak-sponge") {
        (argc == 4)
    } else if (hn == "bytes-keccak-f1600-4x") {
        (argc == 1)
    } else if (hn == "bytes-keccak-xof4x") {
        (argc == 4)
    } else {
        None
    }
}

/// The one-argument SHA-2 builtins `(bytes-sha512 s)` and `(bytes-sha384 s)`.
pub fn xa_word_sha512_p(hn: Val) -> Val {
    xa_str_in(hn, "bytes-sha512", "bytes-sha384")
}

/// The RFC 7693 BLAKE2b builtins `(bytes-blake2b data out-len key)` and `(bytes-blake2b-param data out-len key salt personal)`.
pub fn xa_word_blake2b_p(hn: Val, argc: Val) -> Val {
    if (hn == "bytes-blake2b") {
        (argc == 3)
    } else if (hn == "bytes-blake2b-param") {
        (argc == 5)
    } else {
        None
    }
}

/// The FIPS 180-4 SHA-1 and RFC 2104 HMAC-SHA1 builtins `(bytes-sha1 data)` and `(bytes-hmac-sha1 key msg)`.
pub fn xa_word_sha1_p(hn: Val, argc: Val) -> Val {
    if (hn == "bytes-sha1") {
        (argc == 1)
    } else if (hn == "bytes-hmac-sha1") {
        (argc == 2)
    } else {
        None
    }
}

/// The keyed HMAC-SHA256 and SHA-256 midstate/slice builtins `(bytes-hmac-sha256-init key)`, `(bytes-hmac-sha256-mac state64 msg)`,
/// `(bytes-sha256-midstate blk)`, `(bytes-sha256-from-midstate st32 hdr msg prefix-bytes out-len)`, and `(bytes-sha256-slice hdr data off len)`.
pub fn xa_word_hmac_keyed_p(hn: Val, argc: Val) -> Val {
    if (hn == "bytes-hmac-sha256-init") {
        (argc == 1)
    } else if (hn == "bytes-hmac-sha256-mac") {
        (argc == 2)
    } else if (hn == "bytes-sha256-midstate") {
        (argc == 1)
    } else if (hn == "bytes-sha256-from-midstate") {
        (argc == 5)
    } else if (hn == "bytes-sha256-slice") {
        (argc == 4)
    } else {
        None
    }
}

/// The constant-time Montgomery modular exponentiation builtin `(bytes-modexp-ct base exp mod)`.
pub fn xa_word_modexp_p(hn: Val, argc: Val) -> Val {
    ((hn == "bytes-modexp-ct") && (argc == 3))
}

/// Static return type of a wave-2 or wave-3 builtin call (0 when unknown): f64 for the float loads, an f64-vec for
/// f64-vec-make, a vec for vec-make, a string for the ASCII case maps and AEAD seals/ECB, a fixnum for XXH32 and the
/// XXH64 low word, an int for XXH64, and for the IEEE-754 bit casts an int (`f64->bits`, a BigInt from 2^60 up) or an
/// f64 (`bits->f64`).
pub fn xa_word_ret_type(hn: Val, argc: Val) -> Val {
    if ((argc == 2) && al_truthy(&(xa_word_f64load_p(hn)))) {
        "f64"
    } else if ((argc == 2) && (hn == "f64-vec-make")) {
        "f64-vec"
    } else if ((argc == 2) && (hn == "vec-make")) {
        "vec"
    } else if ((argc == 2) &&
        al_truthy(&(xa_str_in(
            hn,
            "bytes-aes128-ecb-block",
            "bytes-aes256-ecb-block",
            "bytes-aes128-ecb-decrypt-block",
            "bytes-aes256-ecb-decrypt-block"
        )))) {
        "str"
    } else if ((argc == 3) && al_truthy(&(xa_str_in(hn, "bytes-aes128-cbc-mac", "bytes-aes128-ctr32be")))) {
        "str"
    } else if ((argc == 1) && al_truthy(&(xa_word_case_p(hn)))) {
        "str"
    } else if ((argc == 4) && al_truthy(&(xa_word_xxh_p(hn)))) {
        if (hn == "bytes-xxh64") {
            "int"
        } else {
            1
        }
    } else if ((argc == 4) &&
        al_truthy(&(xa_str_in(
            hn,
            "bytes-aes128-gcm-seal",
            "bytes-aes256-gcm-seal",
            "bytes-aes128-gcm-seal-iv",
            "bytes-aes256-gcm-seal-iv",
            "bytes-chacha20-poly1305-seal",
            "bytes-aes256-gcm-siv-seal"
        )))) {
        "str"
    } else if ((argc == 1) &&
        al_truthy(&(xa_str_in(hn, "secret-slot-from-bytes", "secret-slot-random", "secret-slot-len")))) {
        1
    } else if ((argc == 2) && al_truthy(&(xa_str_in(hn, "secret-slot-concat", "secret-slot-from-ffi")))) {
        1
    } else if ((argc == 3) && (hn == "secret-slot-slice")) {
        1
    } else if ((argc == 5) && al_truthy(&(xa_str_in(hn, "secret-slot-aead-seal", "secret-slot-tls13-seal")))) {
        "str"
    } else if ((argc == 7) && (hn == "secret-slot-aead-seal-into")) {
        "u8-vec"
    } else if ((argc == 7) && (hn == "secret-slot-aead-open-into")) {
        "opt:u8-vec"
    } else if ((argc == 7) && (hn == "i32-vec-argon2-fill-block")) {
        "i32-vec"
    } else if ((argc == 6) && (hn == "i32-vec-vp8l-xform")) {
        "i32-vec"
    } else if ((argc == 5) && (hn == "i32-vec-jpeg-idct8x8")) {
        "i32-vec"
    } else if ((argc == 7) && (hn == "i64-vec-jpeg-fdct8x8")) {
        "i64-vec"
    } else if ((argc == 3) && (hn == "secret-slot-hmac-into")) {
        1
    } else if ((argc == 4) && (hn == "secret-slot-hkdf-expand")) {
        1
    } else if ((argc == 3) && (hn == "secret-slot-hkdf-iv12")) {
        "str"
    } else if ((argc == 2) && (hn == "secret-slot-aes128-ecb")) {
        "str"
    } else if ((argc == 1) && (hn == "f64->bits")) {
        "int"
    } else if ((argc == 1) && al_truthy(&(xa_str_in(hn, "bits->f64", "f16-bits->f32")))) {
        "f64"
    } else if ((argc == 1) && (hn == "f32->f16-bits")) {
        1
    } else if ((argc == 3) && al_truthy(&(xa_str_in(hn, "f64-fma", "f32-fma")))) {
        "f64"
    } else if al_truthy(&(xa_word_keccak_p(hn, argc))) {
        "str"
    } else if ((argc == 1) && al_truthy(&(xa_word_sha512_p(hn)))) {
        "str"
    } else if al_truthy(&(xa_word_blake2b_p(hn, argc))) {
        "str"
    } else if al_truthy(&(xa_word_sha1_p(hn, argc))) {
        "str"
    } else if al_truthy(&(xa_word_hmac_keyed_p(hn, argc))) {
        "str"
    } else if al_truthy(&(xa_word_modexp_p(hn, argc))) {
        "str"
    } else if ((argc == 4) && al_truthy(&(xa_str_in(hn, "i64-vec-ntt", "i64-vec-pqmul", "i64-vec-ecc")))) {
        "i64-vec"
    } else if (((argc == 4) &&
            al_truthy(&(xa_str_in(hn, "crc32-ieee-str", "crc32-ieee-u8-vec", "adler32-update")))) ||
        ((argc == 3) && (hn == "adler32-combine"))) {
        1
    } else if ((argc == 1) && al_truthy(&(xa_str_in(hn, "u64", "u64->i64", "u64-not", "u64-bswap")))) {
        "int"
    } else if ((argc == 2) &&
        al_truthy(&(xa_str_in(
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
        )))) {
        "int"
    } else if ((argc == 2) && al_truthy(&(xa_str_in(hn, "u64-add-carry", "u64-sub-borrow")))) {
        1
    } else if ((argc == 2) && al_truthy(&(xa_str_in(hn, "u64=", "u64<", "u64<=", "u64>", "u64>=")))) {
        "bool"
    } else {
        0
    }
}

/// Static argument type of a wave-2 or wave-3 builtin call (0 = any): the loads take a string and an integer
/// offset, f64-vec-make an integer count and any number, vec-make an integer count and any fill, the ASCII case maps
/// and AEAD builtins take strings, the range hashes a string, two fixnum bounds and an exact integer seed, and
/// `bits->f64` an exact integer (`f64->bits` is typed with the other unary f64 builtins in xa_comp_types.aln).
pub fn xa_word_arg_type(hn: Val, argc: Val, idx: Val) -> Val {
    if ((argc == 2) && al_truthy(&(xa_word_f64load_p(hn)))) {
        if (idx == 0) {
            "str"
        } else {
            1
        }
    } else if ((argc == 2) && al_truthy(&(xa_str_in(hn, "f64-vec-make", "vec-make")))) {
        if (idx == 0) {
            1
        } else {
            0
        }
    } else if ((argc == 2) &&
        al_truthy(&(xa_str_in(
            hn,
            "bytes-aes128-ecb-block",
            "bytes-aes256-ecb-block",
            "bytes-aes128-ecb-decrypt-block",
            "bytes-aes256-ecb-decrypt-block"
        )))) {
        "str"
    } else if ((argc == 3) && al_truthy(&(xa_str_in(hn, "bytes-aes128-cbc-mac", "bytes-aes128-ctr32be")))) {
        "str"
    } else if ((argc == 1) && al_truthy(&(xa_word_case_p(hn)))) {
        "str"
    } else if ((argc == 4) && al_truthy(&(xa_word_xxh_p(hn)))) {
        if (idx == 0) {
            "str"
        } else if (idx == 3) {
            "int"
        } else {
            1
        }
    } else if ((argc == 4) && al_truthy(&(xa_word_aead4_p(hn)))) {
        "str"
    } else if ((argc == 1) && (hn == "secret-slot-from-bytes")) {
        "str"
    } else if ((argc == 2) && (hn == "secret-slot-from-ffi")) {
        "int"
    } else if ((argc == 1) &&
        al_truthy(&(xa_str_in(hn, "secret-slot-random", "secret-slot-len", "secret-slot-live-p", "secret-slot-wipe!")))) {
        1
    } else if ((argc == 2) && (hn == "secret-slot-concat")) {
        1
    } else if ((argc == 3) && (hn == "secret-slot-slice")) {
        1
    } else if ((argc == 5) && al_truthy(&(xa_str_in(hn, "secret-slot-aead-seal", "secret-slot-aead-open")))) {
        if (idx < 2) {
            1
        } else {
            "str"
        }
    } else if ((argc == 5) && (hn == "secret-slot-tls13-seal")) {
        if (idx < 4) {
            1
        } else {
            "str"
        }
    } else if ((argc == 4) && (hn == "secret-slot-tls13-open")) {
        if (idx < 3) {
            1
        } else {
            "str"
        }
    } else if ((argc == 7) &&
        al_truthy(&(xa_str_in(hn, "secret-slot-aead-seal-into", "secret-slot-aead-open-into")))) {
        if ((idx == 0) || (idx == 5)) {
            "u8-vec"
        } else if ((idx == 3) || (idx == 4)) {
            "str"
        } else {
            1
        }
    } else if ((argc == 7) && (hn == "i32-vec-argon2-fill-block")) {
        if (idx == 0) {
            "i32-vec"
        } else if ((idx == 2) || (idx == 4)) {
            0
        } else {
            1
        }
    } else if ((argc == 6) && (hn == "i32-vec-vp8l-xform")) {
        if ((idx == 1) || (idx == 3)) {
            "i32-vec"
        } else {
            1
        }
    } else if ((argc == 5) && (hn == "i32-vec-jpeg-idct8x8")) {
        if (idx == 0) {
            "i32-vec"
        } else if (idx == 3) {
            "i64-vec"
        } else {
            1
        }
    } else if ((argc == 7) && (hn == "i64-vec-jpeg-fdct8x8")) {
        if ((idx == 0) || (idx == 5)) {
            "i64-vec"
        } else if (idx == 2) {
            "u8-vec"
        } else {
            1
        }
    } else if ((argc == 3) && al_truthy(&(xa_str_in(hn, "secret-slot-hmac-into", "secret-slot-hkdf-iv12")))) {
        if (idx < 2) {
            1
        } else {
            "str"
        }
    } else if ((argc == 4) && (hn == "secret-slot-hkdf-expand")) {
        if (idx == 2) {
            "str"
        } else {
            1
        }
    } else if ((argc == 2) && (hn == "secret-slot-aes128-ecb")) {
        if (idx == 0) {
            1
        } else {
            "str"
        }
    } else if ((argc == 2) && (hn == "secret-slot-ct-eq")) {
        1
    } else if ((argc == 1) && al_truthy(&(xa_str_in(hn, "bits->f64", "f16-bits->f32")))) {
        "int"
    } else if al_truthy(&(xa_word_keccak_p(hn, argc))) {
        if (idx == 0) {
            "str"
        } else {
            1
        }
    } else if ((argc == 1) && al_truthy(&(xa_word_sha512_p(hn)))) {
        "str"
    } else if al_truthy(&(xa_word_blake2b_p(hn, argc))) {
        if (idx == 1) {
            1
        } else {
            "str"
        }
    } else if al_truthy(&(xa_word_sha1_p(hn, argc))) {
        "str"
    } else if al_truthy(&(xa_word_hmac_keyed_p(hn, argc))) {
        if (((hn == "bytes-sha256-from-midstate") && (idx >= 3)) ||
            ((hn == "bytes-sha256-slice") && (idx >= 2))) {
            1
        } else {
            "str"
        }
    } else if al_truthy(&(xa_word_modexp_p(hn, argc))) {
        "str"
    } else if ((argc == 4) && (hn == "i64-vec-ntt")) {
        if (idx == 0) {
            "i64-vec"
        } else {
            1
        }
    } else if ((argc == 4) && (hn == "i64-vec-pqmul")) {
        if (idx < 3) {
            "i64-vec"
        } else {
            1
        }
    } else if ((argc == 4) && (hn == "i64-vec-ecc")) {
        if (idx == 0) {
            "i64-vec"
        } else if (idx == 1) {
            "str"
        } else {
            1
        }
    } else if ((argc == 4) && (hn == "crc32-ieee-str")) {
        if (idx == 1) {
            "str"
        } else {
            1
        }
    } else if ((argc == 4) && (hn == "crc32-ieee-u8-vec")) {
        if (idx == 1) {
            "u8-vec"
        } else {
            1
        }
    } else if ((argc == 4) && (hn == "adler32-update")) {
        if (idx == 1) {
            0
        } else {
            1
        }
    } else if ((argc == 3) && (hn == "adler32-combine")) {
        1
    } else if ((argc == 1) && al_truthy(&(xa_str_in(hn, "u64", "u64->i64", "u64-not", "u64-bswap")))) {
        "int"
    } else if ((argc == 2) &&
        al_truthy(&(xa_str_in(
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
        )))) {
        "int"
    } else {
        0
    }
}

/// Runtime labels of the float string loads: each returns a boxed f64 that the inline lowering keeps unboxed.
pub fn xa_word_rt_f64_p(rtn: Val) -> Val {
    xa_str_in(rtn, "rt_b_bytes_f64_at", "rt_b_bytes_f32_at", "rt_b_bytes_f64be_at")
}

/// Runtime labels of the 64-bit bit-manipulation builtins (`i64-popcnt`, `i64-ctz`, `i64-clz`).
pub fn xa_word_rt_bitop_p(rtn: Val) -> Val {
    xa_str_in(rtn, "rt_b_i64_popcnt", "rt_b_i64_ctz", "rt_b_i64_clz")
}

/// AIR-L opcode for a 64-bit bit-manipulation runtime label, or nil.
pub fn xa_word_bitop_lop(rtn: Val) -> Val {
    if (rtn == "rt_b_i64_popcnt") {
        "l.popcnt"
    } else if (rtn == "rt_b_i64_ctz") {
        "l.ctz"
    } else if (rtn == "rt_b_i64_clz") {
        "l.clz"
    } else {
        None
    }
}

/// Runtime labels of the IEEE-754 bit casts: `rt_b_f64_to_bits` (an exact integer) and `rt_b_bits_to_f64` (an f64).
pub fn xa_word_rt_bits_p(rtn: Val) -> Val {
    xa_str_in(rtn, "rt_b_f64_to_bits", "rt_b_bits_to_f64")
}

/// Proven result kind of a wave-2 or wave-3 runtime label for the AIR-H facts and the H-to-L kind map, or nil
/// (XXH32 and the XXH64 low word always return a fixnum or raise; `rt_b_bits_to_f64` an f64 or raises; a builder
/// routine returns a builder or raises).
pub fn xa_word_rt_kind(rtn: Val) -> Val {
    if (al_truthy(&(xa_word_rt_f64_p(rtn))) || (rtn == "rt_b_bits_to_f64")) {
        "f64"
    } else if (rtn == "rt_b_f64_vec_make") {
        "f64-vec"
    } else if ((rtn == "rt_b_vec_make") || (rtn == "rt_b_list_to_vec")) {
        "vec"
    } else if al_truthy(&(xa_str_in(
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
    ))) {
        "string"
    } else if (al_truthy(&(xa_word_rt_bitop_p(rtn))) ||
        al_truthy(&(xa_str_in(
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
        )))) {
        "fix"
    } else if al_truthy(&(xa_str_in(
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
    ))) {
        "u8-vec"
    } else if (stringp(rtn) &&
        (al_truthy(&(string_eq_at(rtn, 0, "rt_b_r5_"))) ||
            al_truthy(&(string_eq_at(rtn, 0, "rt_fbip_r5_"))))) {
        "u8-vec"
    } else if al_truthy(&(xa_str_in(
        rtn,
        "rt_b_u8_vec_resample_h",
        "rt_fbip_u8_vec_resample_h",
        "rt_b_i32_vec_argon2_fill_block",
        "rt_fbip_i32_vec_argon2_fill_block",
        "rt_b_i32_vec_vp8l_xform",
        "rt_fbip_i32_vec_vp8l_xform",
        "rt_b_i32_vec_jpeg_idct8x8",
        "rt_fbip_i32_vec_jpeg_idct8x8"
    ))) {
        "i32-vec"
    } else if al_truthy(&(xa_str_in(rtn, "rt_b_i64_vec_jpeg_fdct8x8", "rt_fbip_i64_vec_jpeg_fdct8x8"))) {
        "i64-vec"
    } else if al_truthy(&(xa_word_strbuf_rt_p(rtn))) {
        "strbuf"
    } else {
        None
    }
}

/// Runtime labels whose every normal return is a string builder: `strbuf-new` and the shared and affine appends and
/// clears, each of which validates its builder (or allocates a fresh one) before returning it and raises otherwise.
pub fn xa_word_strbuf_rt_p(rtn: Val) -> Val {
    if stringp(rtn) {
        al_or(
            string_eq_at(rtn, 0, "rt_b_strbuf_push_"),
            || al_or(
                string_eq_at(rtn, 0, "rt_fbip_strbuf_push_"),
                || xa_str_in(rtn, "rt_b_strbuf_new", "rt_b_strbuf_clear", "rt_fbip_strbuf_clear")
            )
        )
    } else {
        None
    }
}

/// AIR-H proven `kind` fact of a heap result that xa-air-opt-h-rt-proven-fact does not list itself (vec-make's
/// fresh boxed vector, a string builder, or a u8-vec word/copy/fill update), else nil.
pub fn xa_word_rt_kind_fact(rtn: Val) -> Val {
    let k = xa_word_rt_kind(rtn);
    if ((k == "vec") || (k == "strbuf") || (k == "u8-vec") || (k == "i32-vec") || (k == "i64-vec")) {
        vec!["kind", k]
    } else {
        None
    }
}

/// Runtime labels of the pure word builtins: they return a fixnum, never allocate and never reach a safepoint.
pub fn xa_word_rt_fix_p(rtn: Val) -> Val {
    xa_str_in(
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
}

/// Runtime labels whose result is always a fixnum (the AIR-H `fix` fact): the pure word builtins, plus the wave-3
/// labels of proven kind `fix` (XXH32 and the XXH64 low word, which raise rather than return anything else).
pub fn xa_word_rt_fixres_p(rtn: Val) -> Val {
    al_or(xa_word_rt_fix_p(rtn), || (xa_word_rt_kind(rtn) == "fix"))
}

/// Runtime calls the word lowering emits that never allocate or reach a safepoint: the pure word builtins, the
/// 64-bit bitops, the in-place writability probe of the inline appends, and the hand-assembled AEAD hardware leaves.
pub fn xa_word_rt_nogc_p(rtn: Val) -> Val {
    al_or(
        xa_word_rt_fix_p(rtn),
        || al_or(
            xa_word_rt_bitop_p(rtn),
            || if (rtn == "rt_b_i64_bit_raw") {
                true
            } else {
                xa_str_in(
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
            }
        )
    )
}

/// Runtime labels of the word builtins, their integer and float appends, the float loads, f64-vec-make, vec-make and
/// AES-ECB, all of fixed arity two (backend ABI descriptors).
pub fn xa_word_rt_arity2_p(rtn: Val) -> Val {
    al_or(
        xa_word_rt_fix_p(rtn),
        || if (xa_word_push_rt_width(rtn) > 0) {
            true
        } else {
            if (xa_word_pushf_rt_width(rtn) > 0) {
                true
            } else {
                al_or(
                    xa_word_rt_f64_p(rtn),
                    || al_or(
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
                        || if (rtn == "rt_keccak4x_hw") {
                            true
                        } else {
                            if (rtn == "rt_keccak1x_hw") {
                                true
                            } else {
                                (if (rtn == "rt_keccak1x_avx512") { true } else { xa_word_u64_rt2_p(rtn) })
                            }
                        }
                    )
                )
            }
        }
    )
}

/// Runtime labels taking exactly one argument for the backend ABI descriptors: the ASCII case maps, the IEEE-754 bit
/// casts, the 64-bit bitops, the inline FBIP ownership probes (AArch64 calls them; x86-64 expands `rt_w1d_in_nursery`
/// and `rt_w1d_vec_writable` inline), the AEAD hardware leaf entrypoints, the SHA-2 builtins and the SHA-512 HW probe.
pub fn xa_word_rt_arity1_p(rtn: Val) -> Val {
    al_or(
        xa_word_rt_bits_p(rtn),
        || al_or(
            xa_word_rt_bitop_p(rtn),
            || if (rtn == "rt_b_i64_bit_raw") {
                true
            } else {
                al_or(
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
                    || xa_word_u64_rt1_p(rtn)
                )
            }
        )
    )
}

/// The `i64-vec-ntt`, `i64-vec-pqmul` and `i64-vec-ecc` runtime labels: the copying `rt_b_` forms and the in-place `rt_fbip_`
/// forms, each returning an i64-vec or raising.
pub fn xa_word_ntt_rt_p(rtn: Val) -> Val {
    xa_str_in(
        rtn,
        "rt_b_i64_vec_ntt",
        "rt_fbip_i64_vec_ntt",
        "rt_b_i64_vec_pqmul",
        "rt_fbip_i64_vec_pqmul",
        "rt_b_i64_vec_ecc",
        "rt_fbip_i64_vec_ecc"
    )
}

/// Runtime labels taking exactly three arguments for the backend ABI descriptors: Keccak absorb, BLAKE2b, modexp,
/// SecretSlot HMAC/IV12, Adler-32 combine, and u8-vec LE word stores.
pub fn xa_word_rt_arity3_p(rtn: Val) -> Val {
    xa_str_in(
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
}

/// Runtime labels taking exactly five arguments for the backend ABI descriptors: parameterized BLAKE2b, SecretSlot AEAD,
/// u8-vec-copy, and R4 5-arg hardware leaves.
pub fn xa_word_rt_arity5_p(rtn: Val) -> Val {
    xa_str_in(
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
}

/// Runtime labels taking exactly six arguments for the backend ABI descriptors: R4/R5 6-arg builtins and HW leaves.
pub fn xa_word_rt_arity6_p(rtn: Val) -> Val {
    xa_str_in(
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
}

/// Runtime labels taking exactly seven arguments for the backend ABI descriptors: R4/R5 7-arg builtins.
pub fn xa_word_rt_arity7_p(rtn: Val) -> Val {
    xa_str_in(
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
}

/// Runtime labels taking exactly eight arguments for the backend ABI descriptors: R4 8-arg builtins.
pub fn xa_word_rt_arity8_p(rtn: Val) -> Val {
    xa_str_in(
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
}

/// Runtime labels taking exactly four arguments for the backend ABI descriptors: the range hashes, AEAD seal/open, the
/// Keccak sponge, the NTT, the SHA-512 hardware compressor, IEEE CRC-32 / Adler-32 checksums, and u8-vec-fill.
pub fn xa_word_rt_arity4_p(rtn: Val) -> Val {
    xa_str_in(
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
}

/// Runtime labels taking exactly nine arguments: R5 per-codec entrypoints and `mut-bytes` 9-arg pixel kernels.
pub fn xa_word_rt_arity9_p(rtn: Val) -> Val {
    if stringp(rtn) {
        al_or(
            string_eq_at(rtn, 0, "rt_b_r5_"),
            || al_or(
                string_eq_at(rtn, 0, "rt_fbip_r5_"),
                || (
                    (rtn == "rt_mut_bytes_color_conv") ||
                    ((rtn == "rt_mut_bytes_png_unfilter") || (rtn == "rt_mut_bytes_yuv420_to_rgba"))
                )
            )
        )
    } else {
        None
    }
}

/// True when both backend kits give runtime label `rtn` the fixed arity `n`.
pub fn xa_word_abi_arity_ok_p(rtn: Val, n: Val) -> Val {
    ((xa_be_x64_rt_fixed_arity_1(rtn) == n) && (xa_be_a64_rt_fixed_arity_1(rtn) == n))
}

/// Backend ABI regression check run by xa-be-x64-selftest: both kits give the range hashes arity 4, the float
/// appends arity 2 and the IEEE-754 bit casts arity 1; raises on any mismatch.
pub fn xa_word_abi_selftest() -> Val {
    if (al_truthy(&(xa_word_abi_arity_ok_p("rt_b_bytes_xxh32", 4))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_bytes_xxh64", 4))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_bytes_xxh64_low", 4))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_strbuf_push_f64", 2))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_fbip_strbuf_push_f32", 2))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_f64_to_bits", 1))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_bits_to_f64", 1))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_i64_popcnt", 1))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_i64_ctz", 1))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_i64_clz", 1))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_i64_bit_raw", 1))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_bytes_blake2b", 3))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_bytes_blake2b_param", 5))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_bytes_sha1", 1))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_bytes_hmac_sha1", 2))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_bytes_hmac_sha256_init", 1))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_bytes_hmac_sha256_mac", 2))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_bytes_sha256_midstate", 1))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_bytes_sha256_from_midstate", 5))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_bytes_sha256_slice", 4))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_bytes_modexp_ct", 3))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_crc32_ieee_str", 4))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_crc32_ieee_u8_vec", 4))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_adler32_update", 4))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_adler32_combine", 3))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_u8_vec_u16_at", 2))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_u8_vec_u32_at", 2))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_u8_vec_u56_at", 2))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_u8_vec_set_u16", 3))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_fbip_u8_vec_set_u16", 3))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_u8_vec_set_u32", 3))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_fbip_u8_vec_set_u32", 3))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_u8_vec_set_u56", 3))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_fbip_u8_vec_set_u56", 3))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_u8_vec_copy", 5))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_fbip_u8_vec_copy", 5))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_u8_vec_fill", 4))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_fbip_u8_vec_fill", 4))) &&
        al_truthy(&(xa_word_abi_arity_ok_p("rt_b_u8_vec_eq_range", 5)))) {
        true
    } else {
        panic!("{}", "x64 selftest: word builtin runtime arity regression (range hashes 4, float appends 2, bit casts 1)");
    }
}

/// Byte width of an append routine (`rt_b_` or `rt_fbip_strbuf_push_uN`), or 0 for any other label.
pub fn xa_word_push_rt_width(rtn: Val) -> Val {
    if al_truthy(&(xa_str_in(rtn, "rt_b_strbuf_push_u16", "rt_fbip_strbuf_push_u16"))) {
        2
    } else if al_truthy(&(xa_str_in(rtn, "rt_b_strbuf_push_u32", "rt_fbip_strbuf_push_u32"))) {
        4
    } else if al_truthy(&(xa_str_in(rtn, "rt_b_strbuf_push_u56", "rt_fbip_strbuf_push_u56"))) {
        7
    } else if al_truthy(&(xa_str_in(rtn, "rt_b_strbuf_push_u64", "rt_fbip_strbuf_push_u64"))) {
        8
    } else {
        0
    }
}

/// Byte width of a float append routine (`rt_b_` or `rt_fbip_strbuf_push_f64` / `_f32`), or 0 for any other label.
pub fn xa_word_pushf_rt_width(rtn: Val) -> Val {
    if al_truthy(&(xa_str_in(rtn, "rt_b_strbuf_push_f64", "rt_fbip_strbuf_push_f64"))) {
        8
    } else if al_truthy(&(xa_str_in(rtn, "rt_b_strbuf_push_f32", "rt_fbip_strbuf_push_f32"))) {
        4
    } else {
        0
    }
}

/// Byte width of an inline u8-vec little-endian word load (`rt_b_u8_vec_u{16,32,56}_at`), or 0.
pub fn xa_word_u8load_width(rtn: Val) -> Val {
    if (rtn == "rt_b_u8_vec_u16_at") {
        2
    } else if (rtn == "rt_b_u8_vec_u32_at") {
        4
    } else if (rtn == "rt_b_u8_vec_u56_at") {
        7
    } else {
        0
    }
}

/// Byte width of an affine inline u8-vec little-endian word store (`rt_fbip_u8_vec_set_u{16,32,56}`), or 0.
pub fn xa_word_u8set_width(rtn: Val) -> Val {
    if (rtn == "rt_fbip_u8_vec_set_u16") {
        2
    } else if (rtn == "rt_fbip_u8_vec_set_u32") {
        4
    } else if (rtn == "rt_fbip_u8_vec_set_u56") {
        7
    } else {
        0
    }
}

/// Load kind of a string word read routine for xa-air-h2l-emit-str-word, or nil for any other label. The 64-bit
/// loads (`i64s` signed, `u64` unsigned) return a BigInt for a word outside the fixnum range.
pub fn xa_word_load_rt_kind(rtn: Val) -> Val {
    if (rtn == "rt_b_bytes_u32_at") {
        "i32"
    } else if (rtn == "rt_b_bytes_u16_at") {
        "i16"
    } else if (rtn == "rt_b_bytes_u56_at") {
        "u56"
    } else if (rtn == "rt_b_bytes_u16be_at") {
        "be16"
    } else if (rtn == "rt_b_bytes_u32be_at") {
        "be32"
    } else if (rtn == "rt_b_bytes_i64_at") {
        "i64s"
    } else if (rtn == "rt_b_bytes_u64_at") {
        "u64"
    } else {
        None
    }
}

/// Selects the word builtin `call.rt` sites lowered inline by xa-air-h2l-word-emit: a word load on a proven string,
/// a u8-vec LE word load, an affine integer or float append (`rt_fbip_strbuf_push_uN`, `_f64`, `_f32`) and `fxmulhi`,
/// each with two tagged `val` arguments.
pub fn xa_air_h2l_word_p(cname: Val, args: Val, orig_args: Val, ak1: Val, kmap: Val, valtbl: Val, dst: Val) -> Val {
    if (xa_list_len(args) == 3) {
        if (xa_air_v_op_type(nth(1, args), valtbl) == "val") {
            if (xa_air_v_op_type(nth(2, args), valtbl) == "val") {
                (if (!xa_word_load_rt_kind(cname).is_none()) { xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "string") } else { (if (xa_word_u8load_width(cname) > 0) { ((!dst.is_none()) && al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) } else { (if (cname == "rt_b_fxmulhi") { (!dst.is_none()) } else { (if (xa_word_push_rt_width(cname) > 0) { if al_truthy(&(string_eq_at(cname, 0, "rt_fbip_"))) {
                    ((!dst.is_none()) && al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")))
                } else {
                    None
                } } else { (if (xa_word_pushf_rt_width(cname) > 0) { xa_air_h2l_word_pushf_p(cname, args, valtbl, dst) } else { None }) }) }) }) })
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Selects the affine float appends lowered inline (`rt_fbip_strbuf_push_f64` / `_f32` on a named builder, with two
/// tagged arguments and a destination). The H-to-L box-elision scan applies the same test, since such a site reads
/// its value from `f64-unbox-map` when the producer's box was elided.
pub fn xa_air_h2l_word_pushf_p(cname: Val, args: Val, valtbl: Val, dst: Val) -> Val {
    if al_truthy(&(string_eq_at(cname, 0, "rt_fbip_"))) {
        (
            (xa_word_pushf_rt_width(cname) > 0) &&
            (
                (xa_list_len(args) == 3) &&
                (
                    (!dst.is_none()) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
                        (
                            (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
                            (xa_air_v_op_type(nth(2, args), valtbl) == "val")
                        )
                    )
                )
            )
        )
    } else {
        None
    }
}

/// Lowers a call accepted by xa-air-h2l-word-p. A constant or proven-fixnum operand drops its tag check.
pub fn xa_air_h2l_word_emit(cname: Val, args: Val, orig_args: Val, ak1: Val, ak2: Val, kmap: Val, valtbl: Val, blocks: Val, dst: Val, st: Val) -> Val {
    let a1 = nth(1, args);
    let a2 = nth(2, args);
    let c2 = xa_air_h2l_const_fixnum(a2, valtbl, blocks);
    let kf2 = if (ak2 == "fix") {
        true
    } else {
        al_or(
            xa_air_h2l_op_is_kind_p(a2, kmap, "fix"),
            || xa_air_h2l_op_known_fix_p(a2, valtbl, blocks)
        )
    };
    let lk = xa_word_load_rt_kind(cname);
    let u8w = xa_word_u8load_width(cname);
    if (!lk.is_none()) {
        let ck = xa_air_h2l_const_nonneg_idx(a2, None, c2, 268435450);
        xa_air_h2l_emit_str_word(a1, a2, None, true, kf2, ck, lk, cname, dst, st)
    } else if (u8w > 0) {
        let ck = xa_air_h2l_const_nonneg_idx(a2, None, c2, 268435450);
        let kv = xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "u8-vec");
        xa_air_h2l_word_emit_u8load(a1, a2, kv, kf2, ck, u8w, cname, dst, st)
    } else if (cname == "rt_b_fxmulhi") {
        let c1 = xa_air_h2l_const_fixnum(a1, valtbl, blocks);
        xa_air_h2l_word_emit_mulhi(a1, a2, if (!c1.is_none()) {
            true
        } else {
            xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks)
        }, (if (!c2.is_none()) { true } else { kf2 }), c1, c2, dst, st)
    } else if (xa_word_pushf_rt_width(cname) > 0) {
        xa_air_h2l_word_emit_push(args, xa_word_pushf_rt_width(cname), xa_air_h2l_arg_kind_p(2, ak2, orig_args, args, kmap, "f64"), true, xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "strbuf"), dst, st)
    } else {
        xa_air_h2l_word_emit_push(args, xa_word_push_rt_width(cname), kf2, None, xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "strbuf"), dst, st)
    }
}

/// `fxmulhi`: the signed high word of the tagged product is floor(a * b / 2^58); doubling it and clearing the low
/// three bits gives the tagged floor(a * b / 2^60), wrapping only for a = b = -2^60. The final `and -8` (not the
/// equal `(H & -4) << 1`) lets alien-ir-verify prove a tagged fixnum live across safepoints. Non-fixnums trap.
pub fn xa_air_h2l_word_emit_mulhi(a_op: Val, b_op: Val, a_fix: Val, b_fix: Val, a_const: Val, b_const: Val, dst: Val, st: Val) -> Val {
    let gr = xa_air_h2l_guard_fx2(a_op, b_op, a_fix, b_fix, a_const, b_const, st);
    let hr = xa_air_h2l_emit_fresh("i64", "l.mulh", vec![nth(0, gr), nth(1, gr)], nth(2, gr));
    let sr = xa_air_h2l_emit_fresh(
        "i64",
        "l.shl",
        vec![vec![sym("var"), head(hr)], vec![sym("imm-i"), 1]],
        tail(hr)
    );
    let mr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(sr)], vec![sym("imm-i"), -8]],
        tail(sr)
    );
    xa_air_h2l_emit_dst(
        dst,
        "val",
        "l.fix.word",
        vec![vec![sym("var"), head(mr)]],
        vec![vec!["tag0", true]],
        tail(mr)
    )
}

/// Continue in a fresh block when the `b1` comparison `cmp` holds, else branch to `fail`.
pub fn xa_air_h2l_word_guard(cmp: Val, args: Val, fail: Val, src: Val, st: Val) -> Val {
    let test = xa_air_h2l_emit_fresh("b1", cmp, args, st);
    let next = xa_air_h2l_fresh_blk(tail(test));
    let __th_1 = tail(next);
    let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(test), head(next), None, fail, None, src), __th_1);
    xa_air_h2l_open_blk(head(next), None, None, __th_2)
}

/// In-place ownership guard of the inline FBIP fast paths for a tagged heap object `v-op` (a string builder; the
/// packed-vector setters emit the same probe): `rt_w1d_vec_writable` on its base address, the nursery or current
/// arena, or old space outside arenas and the sandbox, exactly the test the runtime FBIP routines and
/// `rt_w1d_strbuf_writable` apply, so large builders stay inline (x86-64 expands the probe without a call). Returns
/// the state in the block where `v-op` may be updated in place; a frozen, arena-foreign or sandboxed object
/// branches to `fail`.
pub fn xa_air_h2l_word_owner_guard(v_op: Val, fail: Val, src: Val, st: Val) -> Val {
    let vw = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![v_op], st);
    let obj = xa_air_h2l_emit_fresh(
        "i64",
        "l.sub",
        vec![vec![sym("var"), head(vw)], vec![sym("imm-i"), 5]],
        tail(vw)
    );
    let own = xa_air_h2l_emit_fresh(
        "i64",
        "call.rt",
        vec![vec![sym("imm-sym"), "rt_w1d_vec_writable"], vec![sym("var"), head(obj)]],
        tail(obj)
    );
    xa_air_h2l_word_guard("l.ne", vec![vec![sym("var"), head(own)], vec![sym("imm-i"), 0]], fail, src, tail(own))
}

/// Store the low `k` bytes of raw word `raw` at the builder's length `n`: one exact-width store for 2, 4 or 8 bytes,
/// one 8-byte store for 7 (the guard reserved 8 bytes; the extra byte lies past the new length and is never read).
pub fn xa_air_h2l_word_push_store(sb_op: Val, n_op: Val, raw_op: Val, k: Val, st: Val) -> Val {
    let sty = (if (k == 2) { "i16" } else { (if (k == 4) { "i32" } else { "i64" }) });
    let vr = if (sty == "i64") {
        cons(raw_op, st)
    } else {
        {
            let tr = xa_air_h2l_emit_fresh(sty, "l.trunc", vec![vec![sym("imm-type"), sty], raw_op], st);
            cons(vec![sym("var"), head(tr)], tail(tr))
        }
    };
    xa_air_h2l_emit_facts(
        None,
        "l.storex",
        vec![
            vec![sym("imm-type"), sty],
            sb_op,
            n_op,
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), 19],
            head(vr)
        ],
        None,
        None,
        tail(vr)
    )
}

/// Inline an affine strbuf integer or float append into a writable builder with room for the store
/// (xa-air-h2l-word-owner-guard: the nursery or current arena, or old space outside arenas, so large builders stay
/// inline): length and capacity loads, the store and a length bump. Sandbox mode 2, a non-builder, a frozen or short
/// builder and a value outside the inline case (a non-fixnum for the integer appends, BigInts included; anything but
/// an f64 for the float appends, integers included) branch to the cold `rt_fbip_strbuf_push_*` routine, which owns
/// those cases. `kf` proves the value a fixnum (integer) or an f64 (`float`), and `ksb` the builder (its tag and
/// subtag guards are skipped). The value check comes first, so the sandbox check heads the checks the writable-flag
/// pass (xa-air-opt-pwf-fn) elides.
pub fn xa_air_h2l_word_emit_push(args: Val, k: Val, kf: Val, float_2: Val, ksb: Val, dst: Val, st: Val) -> Val {
    let sb_op = nth(1, args);
    let x_op = nth(2, args);
    let uv = (if al_truthy(&(float_2)) { xa_air_h2l_lookup_unboxed_f64(x_op, st) } else { None });
    let u64v = (if ((!al_truthy(&(float_2))) && (k == 8)) { xa_word_u64_lookup(x_op, st) } else { None });
    let src = xa_air_h2l_st_src(st);
    let slow = xa_air_h2l_fresh_blk(st);
    let fail = head(slow);
    let join = xa_air_h2l_fresh_blk(tail(slow));
    let xr = if (!u64v.is_none()) {
        cons(u64v, tail(join))
    } else {
        xa_air_h2l_word_push_val(x_op, float_2, kf, fail, src, tail(join))
    };
    let sbm = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]],
        tail(xr)
    );
    let s0 = xa_air_h2l_word_guard("l.ne", vec![vec![sym("var"), head(sbm)], vec![sym("imm-i"), 2]], fail, src, tail(sbm));
    let s1 = (if al_truthy(&(ksb)) { s0 } else { xa_air_h2l_emit_subtag_guard(sb_op, 208, fail, src, s0) });
    let s3 = xa_air_h2l_word_owner_guard(sb_op, fail, src, s1);
    let nr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], sb_op, vec![sym("imm-i"), 3]],
        s3
    );
    let capr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], sb_op, vec![sym("imm-i"), 11]],
        tail(nr)
    );
    let endr = xa_air_h2l_emit_fresh(
        "i64",
        "l.add",
        vec![vec![sym("var"), head(nr)], vec![sym("imm-i"), (if (k == 7) { 8 } else { k })]],
        tail(capr)
    );
    let s4 = xa_air_h2l_word_guard("l.ule", vec![vec![sym("var"), head(endr)], vec![sym("var"), head(capr)]], fail, src, tail(endr));
    let rw = if (!u64v.is_none()) {
        cons(vec![sym("var"), u64v], s4)
    } else {
        xa_air_h2l_word_push_raw(x_op, (if al_truthy(&(float_2)) { k } else { 0 }), head(xr), s4)
    };
    let s5 = xa_air_h2l_word_push_store(sb_op, vec![sym("var"), head(nr)], head(rw), k, tail(rw));
    let n1 = xa_air_h2l_emit_fresh("i64", "l.add", vec![vec![sym("var"), head(nr)], vec![sym("imm-i"), k]], s5);
    let s6 = xa_air_h2l_emit_facts(
        None,
        "l.store",
        vec![vec![sym("imm-type"), "i64"], sb_op, vec![sym("imm-i"), 3], vec![sym("var"), head(n1)]],
        None,
        None,
        tail(n1)
    );
    let s7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), vec![xa_air_v_op_arg1(sb_op)], src), s6);
    let s8 = xa_air_h2l_open_blk(fail, None, vec!["cold"], s7);
    let ret = xa_air_h2l_word_push_cold(args, uv, u64v, s8);
    let s9 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), vec![head(ret)], src), tail(ret));
    xa_air_h2l_open_blk(head(join), vec![vec![dst, "val", None]], None, s9)
}

/// Value check of an inline append, as `(f64-var . state)`: the fixnum tag guard of an integer append (skipped when
/// `kf` proves it; no f64), or the unboxed f64 of a float append (the elided box's value, a proven f64's payload or a
/// checked f64 box; anything else, an integer included, branches to `fail`).
pub fn xa_air_h2l_word_push_val(x_op: Val, float_2: Val, kf: Val, fail: Val, src: Val, st: Val) -> Val {
    if al_truthy(&(float_2)) {
        xa_air_h2l_unbox_f64_chk(x_op, kf, fail, src, st)
    } else if al_truthy(&(kf)) {
        cons(None, st)
    } else {
        cons(None, xa_air_h2l_emit_fix_guard(x_op, fail, src, st))
    }
}

/// Raw little-endian word an inline append stores, as `(operand . state)`: the untagged fixnum `x-op` (`fk` 0), the
/// bits of the f64 `fv` (`fk` 8), or the zero-extended bits of its single rounding (`fk` 4, like f32-vec-set).
pub fn xa_air_h2l_word_push_raw(x_op: Val, fk: Val, fv: Val, st: Val) -> Val {
    if (fk == 8) {
        let b = xa_air_h2l_emit_fresh(
            "i64",
            "l.bitcast",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), fv]],
            st
        );
        cons(vec![sym("var"), head(b)], tail(b))
    } else if (fk == 4) {
        let c = xa_air_h2l_emit_fresh("f32", "l.cvt.f32.f64", vec![vec![sym("var"), fv]], st);
        let b = xa_air_h2l_emit_fresh(
            "i32",
            "l.bitcast",
            vec![vec![sym("imm-type"), "i32"], vec![sym("var"), head(c)]],
            tail(c)
        );
        let z = xa_air_h2l_emit_fresh(
            "i64",
            "l.zext",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(b)]],
            tail(b)
        );
        cons(vec![sym("var"), head(z)], tail(z))
    } else {
        let xw = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x_op], st);
        let raw = xa_air_h2l_emit_fresh(
            "i64",
            "l.sar",
            vec![vec![sym("var"), head(xw)], vec![sym("imm-i"), 3]],
            tail(xw)
        );
        cons(vec![sym("var"), head(raw)], tail(raw))
    }
}

/// Cold call of an inline append: the original runtime call, re-boxing an elided f64 or u64 operand when needed.
pub fn xa_air_h2l_word_push_cold(args: Val, uv: Val, u64v: Val, st: Val) -> Val {
    if (!uv.is_none()) {
        let bx = xa_air_h2l_box_f64_to(uv, None, None, None, st);
        xa_air_h2l_emit_fresh(
            "val",
            "call.rt",
            vec![nth(0, args), nth(1, args), vec![sym("var"), head(bx)]],
            tail(bx)
        )
    } else if (!u64v.is_none()) {
        let bx = xa_air_h2l_emit_fresh(
            "val",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_w1d_u64_to_val"], vec![sym("var"), u64v]],
            st
        );
        xa_air_h2l_emit_fresh(
            "val",
            "call.rt",
            vec![nth(0, args), nth(1, args), vec![sym("var"), head(bx)]],
            tail(bx)
        )
    } else {
        xa_air_h2l_emit_fresh("val", "call.rt", args, st)
    }
}

/// Bytes spanned by a string word load kind (see xa-air-h2l-emit-str-word).
pub fn xa_air_h2l_word_span(ty: Val) -> Val {
    if (ty == "i8") {
        1
    } else if al_truthy(&(xa_str_in(ty, "i16", "be16"))) {
        2
    } else if (ty == "u56") {
        7
    } else if al_truthy(&(xa_str_in(ty, "i64s", "u64"))) {
        8
    } else {
        4
    }
}

/// `(memory-type . payload-displacement)` of a string word load kind. The payload starts at +14 from the tagged
/// pointer; `be16` reads the 32-bit word ending at offset + 2 and `u56` the 64-bit word ending at offset + 7, so
/// neither touches a byte past the string (both stay inside the length word at offset 0).
pub fn xa_air_h2l_word_mem(ty: Val) -> Val {
    if (ty == "u56") {
        cons("i64", 13)
    } else if (ty == "be16") {
        cons("i32", 12)
    } else if (ty == "be32") {
        cons("i32", 14)
    } else if al_truthy(&(xa_str_in(ty, "i64s", "u64"))) {
        cons("i64", 14)
    } else {
        cons(ty, 14)
    }
}

/// Turn the loaded `mty` word `wv` into the zero-extended unsigned value of load kind `ty` (the 64-bit kinds keep
/// the whole word): `(var . state)`.
pub fn xa_air_h2l_word_value(ty: Val, mty: Val, wv: Val, st: Val) -> Val {
    if al_truthy(&(xa_str_in(ty, "i64s", "u64"))) {
        cons(wv, st)
    } else if (ty == "u56") {
        xa_air_h2l_emit_fresh("i64", "l.shr", vec![vec![sym("var"), wv], vec![sym("imm-i"), 8]], st)
    } else if al_truthy(&(xa_str_in(ty, "be16", "be32"))) {
        let sw = xa_air_h2l_emit_fresh(mty, "l.bswap", vec![vec![sym("var"), wv]], st);
        let zr = xa_air_h2l_emit_fresh(
            "i64",
            "l.zext",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(sw)]],
            tail(sw)
        );
        if (ty == "be32") {
            zr
        } else {
            xa_air_h2l_emit_fresh(
                "i64",
                "l.and",
                vec![vec![sym("var"), head(zr)], vec![sym("imm-i"), 65535]],
                tail(zr)
            )
        }
    } else {
        xa_air_h2l_emit_fresh("i64", "l.zext", vec![vec![sym("imm-type"), "i64"], vec![sym("var"), wv]], st)
    }
}

/// Emit the string tag and fixnum index checks of a word load (each skipped when proven) and return the state
/// positioned in the block where both passed; a failed check branches to `sblk`.
pub fn xa_air_h2l_word_str_guards(s_op: Val, idx_op: Val, known_str: Val, idx_known: Val, sblk: Val, src: Val, st1: Val) -> Val {
    if (al_truthy(&(known_str)) && al_truthy(&(idx_known))) {
        st1
    } else if al_truthy(&(known_str)) {
        let brl = xa_air_h2l_fresh_blk(st1);
        let lblk = head(brl);
        let wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![idx_op], tail(brl));
        let itr = xa_air_h2l_emit_fresh(
            "i64",
            "l.and",
            vec![vec![sym("var"), head(wir)], vec![sym("imm-i"), 7]],
            tail(wir)
        );
        let ifr = xa_air_h2l_emit_fresh(
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(itr)], vec![sym("imm-i"), 0]],
            tail(itr)
        );
        let s0 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), lblk, None, sblk, None, src), tail(ifr));
        xa_air_h2l_open_blk(lblk, None, None, s0)
    } else {
        let brl = xa_air_h2l_fresh_blk(st1);
        let lblk = head(brl);
        let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![s_op], tail(brl));
        let tgr = xa_air_h2l_emit_fresh(
            "i64",
            "l.and",
            vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
            tail(wr)
        );
        let i2r = xa_air_h2l_emit_fresh(
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(tgr)], vec![sym("imm-i"), 2]],
            tail(tgr)
        );
        let s0 = if al_truthy(&(idx_known)) {
            xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i2r), lblk, None, sblk, None, src), tail(i2r))
        } else {
            {
                let brix = xa_air_h2l_fresh_blk(tail(i2r));
                let ixblk = head(brix);
                let s0a = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i2r), ixblk, None, sblk, None, src), tail(brix));
                let s0b = xa_air_h2l_open_blk(ixblk, None, None, s0a);
                let wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![idx_op], s0b);
                let itr = xa_air_h2l_emit_fresh(
                    "i64",
                    "l.and",
                    vec![vec![sym("var"), head(wir)], vec![sym("imm-i"), 7]],
                    tail(wir)
                );
                let ifr = xa_air_h2l_emit_fresh(
                    "b1",
                    "l.eq",
                    vec![vec![sym("var"), head(itr)], vec![sym("imm-i"), 0]],
                    tail(itr)
                );
                xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), lblk, None, sblk, None, src), tail(ifr))
            }
        };
        xa_air_h2l_open_blk(lblk, None, None, s0)
    }
}

/// The 64-bit loads keep only fixnum-range words inline, `raw` being the loaded word and `sh` its tagged shift:
/// `i64s` when shifting the tag back out restores the signed word, `u64` when the top four bits are clear. Any other
/// word branches to `sblk`, whose runtime call boxes the exact BigInt. Every narrower kind fits and passes `st` on.
pub fn xa_air_h2l_word_fix_check(ty: Val, raw: Val, sh: Val, sblk: Val, src: Val, st: Val) -> Val {
    if (ty == "i64s") {
        let back = xa_air_h2l_emit_fresh("i64", "l.sar", vec![vec![sym("var"), sh], vec![sym("imm-i"), 3]], st);
        xa_air_h2l_word_guard("l.eq", vec![vec![sym("var"), head(back)], vec![sym("var"), raw]], sblk, src, tail(back))
    } else if (ty == "u64") {
        let top = xa_air_h2l_emit_fresh("i64", "l.shr", vec![vec![sym("var"), raw], vec![sym("imm-i"), 60]], st);
        xa_air_h2l_word_guard("l.eq", vec![vec![sym("var"), head(top)], vec![sym("imm-i"), 0]], sblk, src, tail(top))
    } else {
        st
    }
}

/// Checked inline string read (`ty` "i8" for `byte`/`char-code-at`, else a word load) into a fixnum `dst`: a bad index
/// reaches the shared `bounds` trap and a failed guard re-runs `rtn`, so the hot path keeps no call and no join (a
/// 64-bit word outside the fixnum range joins from a cold `rtn` call that returns the exact BigInt).
pub fn xa_air_h2l_emit_str_word(s_op: Val, idx_op: Val, is_i64_idx: Val, known_str: Val, known_fix_idx: Val, const_k: Val, ty: Val, rtn: Val, dst: Val, st: Val) -> Val {
    let has_const_k = (!const_k.is_none());
    let span = xa_air_h2l_word_span(ty);
    let mem = xa_air_h2l_word_mem(ty);
    let idx_known = if al_truthy(&(is_i64_idx)) {
        is_i64_idx
    } else {
        (if al_truthy(&(known_fix_idx)) { known_fix_idx } else { has_const_k })
    };
    if ((span == 1) &&
        al_truthy(&(known_str)) &&
        al_truthy(&(idx_known)) &&
        (!al_truthy(&(is_i64_idx))) &&
        al_truthy(&(xa_air_h2l_vs_inb_p(dst, st)))) {
        let uir = xa_air_h2l_word_raw_idx(idx_op, None, const_k, st);
        let b8r = if al_truthy(&(has_const_k)) {
            xa_air_h2l_emit_fresh(
                head(mem),
                "l.load",
                vec![vec![sym("imm-type"), head(mem)], s_op, vec![sym("imm-i"), (tail(mem) + const_k)]],
                tail(uir)
            )
        } else {
            xa_air_h2l_emit_fresh(
                head(mem),
                "l.loadx",
                vec![
                    vec![sym("imm-type"), head(mem)],
                    s_op,
                    head(uir),
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), tail(mem)]
                ],
                tail(uir)
            )
        };
        let zr = xa_air_h2l_word_value(ty, head(mem), head(b8r), tail(b8r));
        let shr = xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(zr)], vec![sym("imm-i"), 3]],
            tail(zr)
        );
        xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(shr)]],
            vec![vec!["tag0", true]],
            tail(shr)
        )
    } else {
        let src = xa_air_h2l_st_src(st);
        let brg = xa_air_h2l_fresh_blk(st);
        let brt = xa_air_h2l_ensure_type_trap_blk("bounds", src, tail(brg));
        let st4 = xa_air_h2l_word_str_guards(s_op, idx_op, known_str, idx_known, head(brg), src, tail(brt));
        let uir = xa_air_h2l_word_raw_idx(idx_op, is_i64_idx, const_k, st4);
        let lr = xa_air_h2l_emit_fresh(
            "i64",
            "l.load",
            vec![vec![sym("imm-type"), "i64"], s_op, vec![sym("imm-i"), 6]],
            tail(uir)
        );
        let cr = xa_air_h2l_word_bounds_tr(head(uir), head(lr), span, ((span == 1) && (!al_truthy(&(has_const_k)))), head(brt), src, tail(lr));
        let st5 = {
            let __th_1 = tail(tail(cr));
            let __th_2 = xa_air_h2l_finish_local_trap_blk("bounds", head(brt), src, __th_1);
            xa_air_h2l_word_guard_trap((if al_truthy(&(known_str)) { idx_known } else { None }), head(brg), s_op, idx_op, is_i64_idx, rtn, src, __th_2)
        };
        let st6 = xa_air_h2l_open_blk(
            head(cr),
            (if (nth(1, cr)).is_none() { None } else { vec![vec![nth(1, cr), "i64", None]] }),
            None,
            st5
        );
        let ui_op = (if (nth(1, cr)).is_none() { head(uir) } else { vec![sym("var"), nth(1, cr)] });
        let b8r = if al_truthy(&(has_const_k)) {
            xa_air_h2l_emit_fresh(
                head(mem),
                "l.load",
                vec![vec![sym("imm-type"), head(mem)], s_op, vec![sym("imm-i"), (tail(mem) + const_k)]],
                st6
            )
        } else {
            xa_air_h2l_emit_fresh(
                head(mem),
                "l.loadx",
                vec![
                    vec![sym("imm-type"), head(mem)],
                    s_op,
                    ui_op,
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), tail(mem)]
                ],
                st6
            )
        };
        let zr = xa_air_h2l_word_value(ty, head(mem), head(b8r), tail(b8r));
        if (al_truthy(&(xa_str_in(ty, "i64s", "u64"))) &&
            al_truthy(&(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(tail(zr)))))) {
            xa_word_u64_put_map(dst, head(zr), (ty == "i64s"), tail(zr))
        } else {
            let shr = xa_air_h2l_emit_fresh(
                "i64",
                "l.shl",
                vec![vec![sym("var"), head(zr)], vec![sym("imm-i"), 3]],
                tail(zr)
            );
            if al_truthy(&(xa_str_in(ty, "i64s", "u64"))) {
                xa_air_h2l_word_emit_wide(ty, head(zr), head(shr), s_op, idx_op, is_i64_idx, rtn, dst, src, tail(shr))
            } else {
                xa_air_h2l_emit_dst(
                    dst,
                    "val",
                    "l.fix.word",
                    vec![vec![sym("var"), head(shr)]],
                    vec![vec!["tag0", true]],
                    tail(shr)
                )
            }
        }
    }
}

/// Tags the 64-bit word `raw` (tagged shift `sh`) into `dst` when it fits a fixnum (xa-air-h2l-word-fix-check); any
/// other word joins from a cold `rtn` call on the original operands, which returns the exact BigInt.
pub fn xa_air_h2l_word_emit_wide(ty: Val, raw: Val, sh: Val, s_op: Val, idx_op: Val, is_i64_idx: Val, rtn: Val, dst: Val, src: Val, st: Val) -> Val {
    let brs = xa_air_h2l_fresh_blk(st);
    let sblk = head(brs);
    let brj = xa_air_h2l_fresh_blk(tail(brs));
    let jblk = head(brj);
    let stf = xa_air_h2l_word_fix_check(ty, raw, sh, sblk, src, tail(brj));
    let fwr = xa_air_h2l_emit_fresh_attrs(
        "val",
        "l.fix.word",
        vec![vec![sym("var"), sh]],
        vec![vec!["tag0", true]],
        stf
    );
    let st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fwr)], src), tail(fwr));
    let st8 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st7);
    let boxr = (if al_truthy(&(is_i64_idx)) { xa_air_h2l_box_i64_idx(idx_op, st8) } else { cons(idx_op, st8) });
    let svr = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        vec![vec![sym("imm-sym"), rtn], s_op, head(boxr)],
        tail(boxr)
    );
    let st9 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(svr)], src), tail(svr));
    xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st9)
}

/// Check untagged `ui-op` (first byte, then a word's last) against length `n` into a fresh load block, else `tblk`;
/// `rebase` re-enters a negative index plus `n` from a cold block. Returns `(load-blk index-param-or-nil . st)`.
pub fn xa_air_h2l_word_bounds_tr(ui_op: Val, n: Val, span: Val, rebase: Val, tblk: Val, src: Val, st: Val) -> Val {
    let brl = xa_air_h2l_fresh_blk(st);
    let pr = (if al_truthy(&(rebase)) { xa_air_h2l_fresh_val(tail(brl)) } else { cons(None, tail(brl)) });
    let st1 = (if (al_truthy(&(rebase)) && (!(al_eq(xa_air_v_op_tag(ui_op), sym("var"))))) { {
        let ar = xa_air_h2l_emit_fresh("i64", "l.add", vec![vec![sym("var"), n], ui_op], tail(pr));
        let c2 = xa_air_h2l_emit_fresh(
            "b1",
            "l.ult",
            vec![vec![sym("var"), head(ar)], vec![sym("var"), n]],
            tail(ar)
        );
        xa_air_h2l_close_blk(
            xa_air_h2l_br_term(head(c2), head(brl), vec![head(ar)], tblk, None, src),
            tail(c2)
        )
    } } else { (if al_truthy(&(rebase)) { {
        let c1 = xa_air_h2l_emit_fresh("b1", "l.ult", vec![ui_op, vec![sym("var"), n]], tail(pr));
        let brn = xa_air_h2l_fresh_blk(tail(c1));
        let s0 = {
            let __th_1 = tail(brn);
            let __th_2 = xa_air_h2l_close_blk(
                xa_air_h2l_br_term(head(c1), head(brl), vec![xa_air_v_op_arg1(ui_op)], head(brn), None, src),
                __th_1
            );
            xa_air_h2l_open_blk(head(brn), None, vec!["cold"], __th_2)
        };
        let ar = xa_air_h2l_emit_fresh("i64", "l.add", vec![ui_op, vec![sym("var"), n]], s0);
        let c2 = xa_air_h2l_emit_fresh(
            "b1",
            "l.ult",
            vec![vec![sym("var"), head(ar)], vec![sym("var"), n]],
            tail(ar)
        );
        xa_air_h2l_close_blk(
            xa_air_h2l_br_term(head(c2), head(brl), vec![head(ar)], tblk, None, src),
            tail(c2)
        )
    } } else { {
        let c1 = xa_air_h2l_emit_fresh("b1", "l.ult", vec![ui_op, vec![sym("var"), n]], tail(pr));
        let more = xa_air_h2l_fresh_blk(tail(c1));
        let c2 = if (span == 1) {
            cons(head(c1), tail(more))
        } else {
            {
                let s0 = {
                    let __th_1 = tail(more);
                    let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c1), head(more), None, tblk, None, src), __th_1);
                    xa_air_h2l_open_blk(head(more), None, None, __th_2)
                };
                let last = xa_air_h2l_emit_fresh("i64", "l.add", vec![ui_op, vec![sym("imm-i"), al_wrap((span - 1))]], s0);
                xa_air_h2l_emit_fresh(
                    "b1",
                    "l.ult",
                    vec![vec![sym("var"), head(last)], vec![sym("var"), n]],
                    tail(last)
                )
            }
        };
        xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c2), head(brl), None, tblk, None, src), tail(c2))
    } }) });
    cons(head(brl), cons(head(pr), st1))
}

/// Unless `skip`, emit the cold block `gblk` of a failed string or index guard: `rtn` on the original operands (a raw
/// i64 index boxed, saturating) raises the exact error.
pub fn xa_air_h2l_word_guard_trap(skip: Val, gblk: Val, s_op: Val, idx_op: Val, is_i64_idx: Val, rtn: Val, src: Val, st: Val) -> Val {
    if al_truthy(&(skip)) {
        st
    } else {
        let st1 = xa_air_h2l_open_blk(gblk, None, vec!["cold"], st);
        let boxr = (if al_truthy(&(is_i64_idx)) { xa_air_h2l_box_i64_idx(idx_op, st1) } else { cons(idx_op, st1) });
        xa_air_h2l_close_trap_call(rtn, s_op, head(boxr), src, tail(boxr))
    }
}

/// Raw string index operand of a checked read: the constant offset, the raw i64 index, or the untagged fixnum
/// index, as `(operand . state)`.
pub fn xa_air_h2l_word_raw_idx(idx_op: Val, is_i64_idx: Val, const_k: Val, st: Val) -> Val {
    if (!const_k.is_none()) {
        cons(vec![sym("imm-i"), const_k], st)
    } else if al_truthy(&(is_i64_idx)) {
        cons(idx_op, st)
    } else {
        let wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![idx_op], st);
        let sr = xa_air_h2l_emit_fresh(
            "i64",
            "l.sar",
            vec![vec![sym("var"), head(wir)], vec![sym("imm-i"), 3]],
            tail(wir)
        );
        cons(vec![sym("var"), head(sr)], tail(sr))
    }
}

/// Unsigned bounds check of a span-byte string read at raw index ui-op against the length at +6: the first byte,
/// then (span > 1) the last one, since adding span - 1 to an index below the length cannot wrap. Returns the state
/// opened in `fblk`, where both held; a failure branches to `sblk`.
pub fn xa_air_h2l_word_bounds(s_op: Val, ui_op: Val, span: Val, fblk: Val, sblk: Val, src: Val, st: Val) -> Val {
    let lr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], s_op, vec![sym("imm-i"), 6]],
        st
    );
    let bndr = if (span == 1) {
        xa_air_h2l_emit_fresh("b1", "l.ult", vec![ui_op, vec![sym("var"), head(lr)]], tail(lr))
    } else {
        {
            let first = xa_air_h2l_emit_fresh("b1", "l.ult", vec![ui_op, vec![sym("var"), head(lr)]], tail(lr));
            let more = xa_air_h2l_fresh_blk(tail(first));
            let sb = {
                let __th_1 = tail(more);
                let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(first), head(more), None, sblk, None, src), __th_1);
                xa_air_h2l_open_blk(head(more), None, None, __th_2)
            };
            let last = xa_air_h2l_emit_fresh("i64", "l.add", vec![ui_op, vec![sym("imm-i"), al_wrap((span - 1))]], sb);
            xa_air_h2l_emit_fresh(
                "b1",
                "l.ult",
                vec![vec![sym("var"), head(last)], vec![sym("var"), head(lr)]],
                tail(last)
            )
        }
    };
    let __th_1 = tail(bndr);
    let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(bndr), fblk, None, sblk, None, src), __th_1);
    xa_air_h2l_open_blk(fblk, None, None, __th_2)
}

/// Selects the float string load `call.rt` sites lowered inline by xa-air-h2l-word-emit-f64 (two tagged arguments);
/// the H-to-L box-elision scan uses the same test, since every such site joins an unboxed f64.
pub fn xa_air_h2l_word_f64_p(cname: Val, args: Val, valtbl: Val) -> Val {
    if al_truthy(&(xa_word_rt_f64_p(cname))) {
        (
            (xa_list_len(args) == 3) &&
            (
                (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
                (xa_air_v_op_type(nth(2, args), valtbl) == "val")
            )
        )
    } else {
        None
    }
}

/// Load the float at raw index ui-op (constant offset ck when known) as `(f64-var . state)`: one unaligned f64 load,
/// an f32 load widened by `l.cvt.f64.f32` (exact), or a byte-swapped i64 bitcast to f64 for the big-endian load.
pub fn xa_air_h2l_word_f64_load(cname: Val, s_op: Val, ui_op: Val, ck: Val, st: Val) -> Val {
    let mty = (if (cname == "rt_b_bytes_f64_at") { "f64" } else { (if (cname == "rt_b_bytes_f32_at") { "f32" } else { "i64" }) });
    let lr = if ck.is_none() {
        xa_air_h2l_emit_fresh(
            mty,
            "l.loadx",
            vec![vec![sym("imm-type"), mty], s_op, ui_op, vec![sym("imm-i"), 1], vec![sym("imm-i"), 14]],
            st
        )
    } else {
        xa_air_h2l_emit_fresh(
            mty,
            "l.load",
            vec![vec![sym("imm-type"), mty], s_op, vec![sym("imm-i"), (14 + ck)]],
            st
        )
    };
    if (mty == "f64") {
        lr
    } else if (mty == "f32") {
        xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", vec![vec![sym("var"), head(lr)]], tail(lr))
    } else {
        let sw = xa_air_h2l_emit_fresh("i64", "l.bswap", vec![vec![sym("var"), head(lr)]], tail(lr));
        xa_air_h2l_emit_fresh(
            "f64",
            "l.bitcast",
            vec![vec![sym("imm-type"), "f64"], vec![sym("var"), head(sw)]],
            tail(sw)
        )
    }
}

/// Lowers a float string load inline: string tag and fixnum index guards (each skipped when proven), the unsigned
/// bounds check, one load converted to an unboxed f64 and its box, which an f64 consumer elides. A failed check
/// calls the runtime routine (cold) for the error, whose boxed result the join unboxes.
pub fn xa_air_h2l_word_emit_f64(cname: Val, args: Val, orig_args: Val, ak1: Val, ak2: Val, kmap: Val, valtbl: Val, blocks: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    let s_op = nth(1, args);
    let idx_op = nth(2, args);
    let ck = xa_air_h2l_const_nonneg_idx(
        idx_op,
        None,
        xa_air_h2l_const_fixnum(idx_op, valtbl, blocks),
        268435450
    );
    let kf = if (!ck.is_none()) {
        true
    } else {
        if (ak2 == "fix") {
            true
        } else {
            al_or(
                xa_air_h2l_op_is_kind_p(idx_op, kmap, "fix"),
                || xa_air_h2l_op_known_fix_p(idx_op, valtbl, blocks)
            )
        }
    };
    let src = xa_air_h2l_st_src(st);
    let brf = xa_air_h2l_fresh_blk(st);
    let brs = xa_air_h2l_fresh_blk(tail(brf));
    let sblk = head(brs);
    let brj = xa_air_h2l_fresh_blk(tail(brs));
    let jblk = head(brj);
    let st4 = xa_air_h2l_word_str_guards(s_op, idx_op, xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "string"), kf, sblk, src, tail(brj));
    let uir = xa_air_h2l_word_raw_idx(idx_op, None, ck, st4);
    let st6 = xa_air_h2l_word_bounds(s_op, head(uir), (if (cname == "rt_b_bytes_f32_at") { 4 } else { 8 }), head(brf), sblk, src, tail(uir));
    let fr = xa_air_h2l_word_f64_load(cname, s_op, head(uir), ck, st6);
    let st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fr)], src), tail(fr));
    let st8 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st7);
    let svr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), cname], s_op, idx_op], st8);
    let uvr = xa_air_h2l_emit_fresh(
        "f64",
        "call.rt",
        vec![vec![sym("imm-sym"), "rt_f64_unbox"], vec![sym("var"), head(svr)]],
        tail(svr)
    );
    let st9 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(uvr)], src), tail(uvr));
    let fvr = xa_air_h2l_fresh_val(st9);
    let st10 = xa_air_h2l_open_blk(jblk, vec![vec![head(fvr), "f64", None]], None, tail(fvr));
    tail(xa_air_h2l_box_f64_to(head(fvr), dst, facts, attrs, st10))
}

/// Selects the `rt_b_f64_to_bits` sites lowered inline (one tagged argument and a destination). The H-to-L
/// box-elision scan applies the same test, since such a site reads its operand from `f64-unbox-map` when the
/// producer's box was elided.
pub fn xa_air_h2l_word_f2b_p(cname: Val, args: Val, valtbl: Val, dst: Val) -> Val {
    (
        (cname == "rt_b_f64_to_bits") &&
        (
            (xa_list_len(args) == 2) &&
            ((!dst.is_none()) && (xa_air_v_op_type(nth(1, args), valtbl) == "val"))
        )
    )
}

/// Lowers `(f64->bits x)` inline: the unboxed f64 (an elided box's value, a proven f64's payload or a checked box),
/// its raw bits by `l.bitcast`, tagged in place when the top four bits are clear. Anything but an f64 (the runtime
/// raises) and a pattern from 2^60 up (the runtime returns the exact BigInt) join from a cold `rt_b_f64_to_bits`
/// call, which re-boxes an elided operand.
pub fn xa_air_h2l_word_emit_f2b(x_op: Val, kf: Val, dst: Val, st: Val) -> Val {
    if (al_truthy(&(kf)) && al_truthy(&(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st))))) {
        let fr = xa_air_h2l_unbox_f64_chk(x_op, true, None, xa_air_h2l_st_src(st), st);
        let br = xa_air_h2l_emit_fresh(
            "i64",
            "l.bitcast",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(fr)]],
            tail(fr)
        );
        xa_word_u64_put_map(dst, head(br), None, tail(br))
    } else {
        let uv = xa_air_h2l_lookup_unboxed_f64(x_op, st);
        let src = xa_air_h2l_st_src(st);
        let brs = xa_air_h2l_fresh_blk(st);
        let sblk = head(brs);
        let brj = xa_air_h2l_fresh_blk(tail(brs));
        let jblk = head(brj);
        let fr = xa_air_h2l_unbox_f64_chk(x_op, kf, sblk, src, tail(brj));
        let br = xa_air_h2l_emit_fresh(
            "i64",
            "l.bitcast",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(fr)]],
            tail(fr)
        );
        let st1 = xa_air_h2l_word_fix_check("u64", head(br), None, sblk, src, tail(br));
        let shr = xa_air_h2l_emit_fresh("i64", "l.shl", vec![vec![sym("var"), head(br)], vec![sym("imm-i"), 3]], st1);
        let fwr = xa_air_h2l_emit_fresh_attrs(
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(shr)]],
            vec![vec!["tag0", true]],
            tail(shr)
        );
        let st2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fwr)], src), tail(fwr));
        let st3 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st2);
        let ar = if uv.is_none() {
            cons(x_op, st3)
        } else {
            {
                let bx = xa_air_h2l_box_f64_to(uv, None, None, None, st3);
                cons(vec![sym("var"), head(bx)], tail(bx))
            }
        };
        let cr = xa_air_h2l_emit_fresh(
            "val",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_b_f64_to_bits"], head(ar)],
            tail(ar)
        );
        let st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(cr)], src), tail(cr));
        xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st4)
    }
}

/// Selects the `rt_b_bits_to_f64` sites lowered inline (one tagged argument). The H-to-L box-elision scan uses the
/// same test, since every such site joins an unboxed f64 under its (elidable) box.
pub fn xa_air_h2l_word_b2f_p(cname: Val, args: Val, valtbl: Val) -> Val {
    (
        (cname == "rt_b_bits_to_f64") &&
        ((xa_list_len(args) == 2) && (xa_air_v_op_type(nth(1, args), valtbl) == "val"))
    )
}

/// The BigInt half of the inline `bits->f64`, from its own block: a two-limb BigInt with a non-negative sign (the
/// canonical form of every pattern from 2^60 up) is the pattern itself, one 64-bit load of its limbs; any other value
/// branches to `sblk`. Returns `(f64-var . state)`.
pub fn xa_air_h2l_word_b2f_big(x_op: Val, w: Val, sblk: Val, src: Val, st: Val) -> Val {
    let tg = xa_air_h2l_emit_fresh("i64", "l.and", vec![vec![sym("var"), w], vec![sym("imm-i"), 7]], st);
    let st1 = xa_air_h2l_word_guard("l.eq", vec![vec![sym("var"), head(tg)], vec![sym("imm-i"), 6]], sblk, src, tail(tg));
    let nl = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], x_op, vec![sym("imm-i"), 10]],
        st1
    );
    let st2 = xa_air_h2l_word_guard("l.eq", vec![vec![sym("var"), head(nl)], vec![sym("imm-i"), 2]], sblk, src, tail(nl));
    let sg = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], x_op, vec![sym("imm-i"), 2]],
        st2
    );
    let sh = xa_air_h2l_emit_fresh(
        "i64",
        "l.shr",
        vec![vec![sym("var"), head(sg)], vec![sym("imm-i"), 63]],
        tail(sg)
    );
    let st3 = xa_air_h2l_word_guard("l.eq", vec![vec![sym("var"), head(sh)], vec![sym("imm-i"), 0]], sblk, src, tail(sh));
    let lr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], x_op, vec![sym("imm-i"), 18]],
        st3
    );
    xa_air_h2l_emit_fresh(
        "f64",
        "l.bitcast",
        vec![vec![sym("imm-type"), "f64"], vec![sym("var"), head(lr)]],
        tail(lr)
    )
}

/// Lowers `(bits->f64 u)` inline: a non-negative fixnum (one test of its tag and sign bits; the sign alone when `kf`
/// proves a fixnum) untags to the pattern, a canonical BigInt (xa-air-h2l-word-b2f-big) loads it, and either bitcasts
/// to the unboxed f64 its box wraps (elided for an f64 consumer). A negative, oversized or non-integer value joins from
/// the cold `rt_b_bits_to_f64` call, which owns the exact range check and the errors.
pub fn xa_air_h2l_word_emit_b2f(x_op: Val, kf: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    let u64v = xa_word_u64_lookup_canon(x_op, st);
    if (!u64v.is_none()) {
        let fr = xa_air_h2l_emit_fresh(
            "f64",
            "l.bitcast",
            vec![vec![sym("imm-type"), "f64"], vec![sym("var"), u64v]],
            st
        );
        tail(xa_air_h2l_box_f64_to(head(fr), dst, facts, attrs, tail(fr)))
    } else {
        let src = xa_air_h2l_st_src(st);
        let brs = xa_air_h2l_fresh_blk(st);
        let sblk = head(brs);
        let brb = (if al_truthy(&(kf)) { cons(sblk, tail(brs)) } else { xa_air_h2l_fresh_blk(tail(brs)) });
        let bblk = head(brb);
        let brj = xa_air_h2l_fresh_blk(tail(brb));
        let jblk = head(brj);
        let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x_op], tail(brj));
        let sg = xa_air_h2l_emit_fresh(
            "i64",
            "l.shr",
            vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 63]],
            tail(wr)
        );
        let tr = if al_truthy(&(kf)) {
            cons(head(sg), tail(sg))
        } else {
            {
                let tg = xa_air_h2l_emit_fresh(
                    "i64",
                    "l.and",
                    vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
                    tail(sg)
                );
                xa_air_h2l_emit_fresh(
                    "i64",
                    "l.or",
                    vec![vec![sym("var"), head(tg)], vec![sym("var"), head(sg)]],
                    tail(tg)
                )
            }
        };
        let st1 = xa_air_h2l_word_guard("l.eq", vec![vec![sym("var"), head(tr)], vec![sym("imm-i"), 0]], bblk, src, tail(tr));
        let rr = xa_air_h2l_emit_fresh("i64", "l.sar", vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 3]], st1);
        let fr = xa_air_h2l_emit_fresh(
            "f64",
            "l.bitcast",
            vec![vec![sym("imm-type"), "f64"], vec![sym("var"), head(rr)]],
            tail(rr)
        );
        let st2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fr)], src), tail(fr));
        let st3 = if al_truthy(&(kf)) {
            st2
        } else {
            {
                let gr = xa_air_h2l_word_b2f_big(x_op, head(wr), sblk, src, xa_air_h2l_open_blk(bblk, None, None, st2));
                xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(gr)], src), tail(gr))
            }
        };
        let st4 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st3);
        let svr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), "rt_b_bits_to_f64"], x_op], st4);
        let uvr = xa_air_h2l_emit_fresh(
            "f64",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_f64_unbox"], vec![sym("var"), head(svr)]],
            tail(svr)
        );
        let st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(uvr)], src), tail(uvr));
        let fvr = xa_air_h2l_fresh_val(st5);
        let st6 = xa_air_h2l_open_blk(jblk, vec![vec![head(fvr), "f64", None]], None, tail(fvr));
        tail(xa_air_h2l_box_f64_to(head(fvr), dst, facts, attrs, st6))
    }
}

/// Selects the `rt_b_i64_{popcnt,ctz,clz}` sites lowered inline (one tagged argument and a destination).
pub fn xa_air_h2l_word_bitop_p(cname: Val, args: Val, valtbl: Val, dst: Val) -> Val {
    if al_truthy(&(xa_word_rt_bitop_p(cname))) {
        (
            (xa_list_len(args) == 2) &&
            ((!dst.is_none()) && (xa_air_v_op_type(nth(1, args), valtbl) == "val"))
        )
    } else {
        None
    }
}

/// Lowers `(i64-popcnt x)` / `(i64-ctz x)` / `(i64-clz x)` inline to native `l.popcnt`/`l.ctz`/`l.clz`.
/// Proven fixnums emit zero branches and zero calls; unproven values guard tag 0 and delegate BigInt/errors cold.
pub fn xa_air_h2l_word_emit_bitop(cname: Val, x_op: Val, kf: Val, dst: Val, st: Val) -> Val {
    let lop = xa_word_bitop_lop(cname);
    let u64v = xa_word_u64_lookup(x_op, st);
    if (!u64v.is_none()) {
        let br = xa_air_h2l_emit_fresh("i64", lop, vec![vec![sym("var"), u64v]], st);
        let sr = xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(br)], vec![sym("imm-i"), 3]],
            tail(br)
        );
        xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(sr)]],
            vec![vec!["tag0", true]],
            tail(sr)
        )
    } else if al_truthy(&(kf)) {
        let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x_op], st);
        let ur = xa_air_h2l_emit_fresh(
            "i64",
            "l.sar",
            vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 3]],
            tail(wr)
        );
        let br = xa_air_h2l_emit_fresh("i64", lop, vec![vec![sym("var"), head(ur)]], tail(ur));
        let sr = xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(br)], vec![sym("imm-i"), 3]],
            tail(br)
        );
        xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(sr)]],
            vec![vec!["tag0", true]],
            tail(sr)
        )
    } else {
        let src = xa_air_h2l_st_src(st);
        let brs = xa_air_h2l_fresh_blk(st);
        let sblk = head(brs);
        let brj = xa_air_h2l_fresh_blk(tail(brs));
        let jblk = head(brj);
        let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x_op], tail(brj));
        let tg = xa_air_h2l_emit_fresh(
            "i64",
            "l.and",
            vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
            tail(wr)
        );
        let st1 = xa_air_h2l_word_guard("l.eq", vec![vec![sym("var"), head(tg)], vec![sym("imm-i"), 0]], sblk, src, tail(tg));
        let ur = xa_air_h2l_emit_fresh("i64", "l.sar", vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 3]], st1);
        let br = xa_air_h2l_emit_fresh("i64", lop, vec![vec![sym("var"), head(ur)]], tail(ur));
        let sr = xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(br)], vec![sym("imm-i"), 3]],
            tail(br)
        );
        let fwr = xa_air_h2l_emit_fresh_attrs(
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(sr)]],
            vec![vec!["tag0", true]],
            tail(sr)
        );
        let st2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fwr)], src), tail(fwr));
        let st3 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st2);
        let cr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), cname], x_op], st3);
        let st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(cr)], src), tail(cr));
        xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st4)
    }
}

/// Emit exact little-endian load of `width` (2, 4, or 7) bytes from u8-vec `v-op` at raw index `ui-op` or constant
/// `const-k`; width 7 composes i32 + i16 + i8 so byte `off + 7` is never read. Returns `(i64-var . state)`.
pub fn xa_air_h2l_word_u8load_raw(v_op: Val, ui_op: Val, const_k: Val, width: Val, st: Val) -> Val {
    let has_ck = (!const_k.is_none());
    if (width == 2) {
        let lr = if al_truthy(&(has_ck)) {
            xa_air_h2l_emit_fresh(
                "i16",
                "l.load",
                vec![vec![sym("imm-type"), "i16"], v_op, vec![sym("imm-i"), (11 + const_k)]],
                st
            )
        } else {
            xa_air_h2l_emit_fresh(
                "i16",
                "l.loadx",
                vec![vec![sym("imm-type"), "i16"], v_op, ui_op, vec![sym("imm-i"), 1], vec![sym("imm-i"), 11]],
                st
            )
        };
        xa_air_h2l_emit_fresh(
            "i64",
            "l.zext",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(lr)]],
            tail(lr)
        )
    } else if (width == 4) {
        let lr = if al_truthy(&(has_ck)) {
            xa_air_h2l_emit_fresh(
                "i32",
                "l.load",
                vec![vec![sym("imm-type"), "i32"], v_op, vec![sym("imm-i"), (11 + const_k)]],
                st
            )
        } else {
            xa_air_h2l_emit_fresh(
                "i32",
                "l.loadx",
                vec![vec![sym("imm-type"), "i32"], v_op, ui_op, vec![sym("imm-i"), 1], vec![sym("imm-i"), 11]],
                st
            )
        };
        xa_air_h2l_emit_fresh(
            "i64",
            "l.zext",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(lr)]],
            tail(lr)
        )
    } else {
        let l0 = if al_truthy(&(has_ck)) {
            xa_air_h2l_emit_fresh(
                "i32",
                "l.load",
                vec![vec![sym("imm-type"), "i32"], v_op, vec![sym("imm-i"), (11 + const_k)]],
                st
            )
        } else {
            xa_air_h2l_emit_fresh(
                "i32",
                "l.loadx",
                vec![vec![sym("imm-type"), "i32"], v_op, ui_op, vec![sym("imm-i"), 1], vec![sym("imm-i"), 11]],
                st
            )
        };
        let z0 = xa_air_h2l_emit_fresh(
            "i64",
            "l.zext",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(l0)]],
            tail(l0)
        );
        let l1 = if al_truthy(&(has_ck)) {
            xa_air_h2l_emit_fresh(
                "i16",
                "l.load",
                vec![vec![sym("imm-type"), "i16"], v_op, vec![sym("imm-i"), (15 + const_k)]],
                tail(z0)
            )
        } else {
            xa_air_h2l_emit_fresh(
                "i16",
                "l.loadx",
                vec![vec![sym("imm-type"), "i16"], v_op, ui_op, vec![sym("imm-i"), 1], vec![sym("imm-i"), 15]],
                tail(z0)
            )
        };
        let z1 = xa_air_h2l_emit_fresh(
            "i64",
            "l.zext",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(l1)]],
            tail(l1)
        );
        let s1 = xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(z1)], vec![sym("imm-i"), 32]],
            tail(z1)
        );
        let o1 = xa_air_h2l_emit_fresh(
            "i64",
            "l.or",
            vec![vec![sym("var"), head(z0)], vec![sym("var"), head(s1)]],
            tail(s1)
        );
        let l2 = if al_truthy(&(has_ck)) {
            xa_air_h2l_emit_fresh(
                "i8",
                "l.load",
                vec![vec![sym("imm-type"), "i8"], v_op, vec![sym("imm-i"), (17 + const_k)]],
                tail(o1)
            )
        } else {
            xa_air_h2l_emit_fresh(
                "i8",
                "l.loadx",
                vec![vec![sym("imm-type"), "i8"], v_op, ui_op, vec![sym("imm-i"), 1], vec![sym("imm-i"), 17]],
                tail(o1)
            )
        };
        let z2 = xa_air_h2l_emit_fresh(
            "i64",
            "l.zext",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(l2)]],
            tail(l2)
        );
        let s2 = xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(z2)], vec![sym("imm-i"), 48]],
            tail(z2)
        );
        xa_air_h2l_emit_fresh(
            "i64",
            "l.or",
            vec![vec![sym("var"), head(o1)], vec![sym("var"), head(s2)]],
            tail(s2)
        )
    }
}

/// Checked inline u8-vec little-endian word read (`u8-vec-u{16,32,56}-at`) into fixnum `dst`: bad offsets hit the
/// shared `bounds` trap and wrong receivers delegate cold to `rtn`, keeping zero calls and zero joins on the hot path.
pub fn xa_air_h2l_word_emit_u8load(v_op: Val, idx_op: Val, known_v: Val, known_fix: Val, const_k: Val, width: Val, rtn: Val, dst: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let has_ck = (!const_k.is_none());
    let brg = (if al_truthy(&(known_v)) { cons(None, st) } else { xa_air_h2l_fresh_blk(st) });
    let brt = xa_air_h2l_ensure_type_trap_blk("bounds", src, tail(brg));
    let tblk = head(brt);
    let st1 = if al_truthy(&(known_v)) {
        tail(brt)
    } else {
        xa_air_h2l_emit_subtag_guard(v_op, 248, head(brg), src, tail(brt))
    };
    let st2 = if (al_truthy(&(has_ck)) || al_truthy(&(known_fix))) {
        st1
    } else {
        xa_air_h2l_emit_fix_guard(idx_op, tblk, src, st1)
    };
    let uir = xa_air_h2l_word_raw_idx(idx_op, None, const_k, st2);
    let lr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], v_op, vec![sym("imm-i"), 3]],
        tail(uir)
    );
    let cr = if al_truthy(&(has_ck)) {
        {
            let c1 = xa_air_h2l_emit_fresh(
                "b1",
                "l.ult",
                vec![vec![sym("imm-i"), (const_k + (width - 1))], vec![sym("var"), head(lr)]],
                tail(lr)
            );
            let brl = xa_air_h2l_fresh_blk(tail(c1));
            cons(
                head(brl),
                cons(
                    None,
                    xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c1), head(brl), None, tblk, None, src), tail(brl))
                )
            )
        }
    } else {
        xa_air_h2l_word_bounds_tr(head(uir), head(lr), width, None, tblk, src, tail(lr))
    };
    let st5 = xa_air_h2l_finish_local_trap_blk("bounds", tblk, src, tail(tail(cr)));
    let st6 = if al_truthy(&(known_v)) {
        st5
    } else {
        xa_air_h2l_close_trap_call(
            rtn,
            v_op,
            idx_op,
            src,
            xa_air_h2l_open_blk(head(brg), None, vec!["cold"], st5)
        )
    };
    let st7 = xa_air_h2l_open_blk(head(cr), None, None, st6);
    let zr = xa_air_h2l_word_u8load_raw(v_op, head(uir), const_k, width, st7);
    let shr = xa_air_h2l_emit_fresh(
        "i64",
        "l.shl",
        vec![vec![sym("var"), head(zr)], vec![sym("imm-i"), 3]],
        tail(zr)
    );
    xa_air_h2l_emit_dst(
        dst,
        "val",
        "l.fix.word",
        vec![vec![sym("var"), head(shr)]],
        vec![vec!["tag0", true]],
        tail(shr)
    )
}

/// Emit exact little-endian store of the low `width` (2, 4, or 7) bytes of `raw-op` into u8-vec `v-op` at raw index
/// `ui-op` or constant `const-k`; width 7 uses exact 4+2+1 stores so byte `off + 7` is never touched.
pub fn xa_air_h2l_word_u8set_store(v_op: Val, ui_op: Val, const_k: Val, raw_op: Val, width: Val, st: Val) -> Val {
    let has_ck = (!const_k.is_none());
    if (width == 2) {
        let t16 = xa_air_h2l_emit_fresh("i16", "l.trunc", vec![vec![sym("imm-type"), "i16"], raw_op], st);
        if al_truthy(&(has_ck)) {
            xa_air_h2l_emit_facts(
                None,
                "l.store",
                vec![
                    vec![sym("imm-type"), "i16"],
                    v_op,
                    vec![sym("imm-i"), (11 + const_k)],
                    vec![sym("var"), head(t16)]
                ],
                None,
                None,
                tail(t16)
            )
        } else {
            xa_air_h2l_emit_facts(
                None,
                "l.storex",
                vec![
                    vec![sym("imm-type"), "i16"],
                    v_op,
                    ui_op,
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), 11],
                    vec![sym("var"), head(t16)]
                ],
                None,
                None,
                tail(t16)
            )
        }
    } else if (width == 4) {
        let t32 = xa_air_h2l_emit_fresh("i32", "l.trunc", vec![vec![sym("imm-type"), "i32"], raw_op], st);
        if al_truthy(&(has_ck)) {
            xa_air_h2l_emit_facts(
                None,
                "l.store",
                vec![
                    vec![sym("imm-type"), "i32"],
                    v_op,
                    vec![sym("imm-i"), (11 + const_k)],
                    vec![sym("var"), head(t32)]
                ],
                None,
                None,
                tail(t32)
            )
        } else {
            xa_air_h2l_emit_facts(
                None,
                "l.storex",
                vec![
                    vec![sym("imm-type"), "i32"],
                    v_op,
                    ui_op,
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), 11],
                    vec![sym("var"), head(t32)]
                ],
                None,
                None,
                tail(t32)
            )
        }
    } else {
        let t32 = xa_air_h2l_emit_fresh("i32", "l.trunc", vec![vec![sym("imm-type"), "i32"], raw_op], st);
        let s1 = if al_truthy(&(has_ck)) {
            xa_air_h2l_emit_facts(
                None,
                "l.store",
                vec![
                    vec![sym("imm-type"), "i32"],
                    v_op,
                    vec![sym("imm-i"), (11 + const_k)],
                    vec![sym("var"), head(t32)]
                ],
                None,
                None,
                tail(t32)
            )
        } else {
            xa_air_h2l_emit_facts(
                None,
                "l.storex",
                vec![
                    vec![sym("imm-type"), "i32"],
                    v_op,
                    ui_op,
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), 11],
                    vec![sym("var"), head(t32)]
                ],
                None,
                None,
                tail(t32)
            )
        };
        let r32 = xa_air_h2l_emit_fresh("i64", "l.shr", vec![raw_op, vec![sym("imm-i"), 32]], s1);
        let t16 = xa_air_h2l_emit_fresh(
            "i16",
            "l.trunc",
            vec![vec![sym("imm-type"), "i16"], vec![sym("var"), head(r32)]],
            tail(r32)
        );
        let s2 = if al_truthy(&(has_ck)) {
            xa_air_h2l_emit_facts(
                None,
                "l.store",
                vec![
                    vec![sym("imm-type"), "i16"],
                    v_op,
                    vec![sym("imm-i"), (15 + const_k)],
                    vec![sym("var"), head(t16)]
                ],
                None,
                None,
                tail(t16)
            )
        } else {
            xa_air_h2l_emit_facts(
                None,
                "l.storex",
                vec![
                    vec![sym("imm-type"), "i16"],
                    v_op,
                    ui_op,
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), 15],
                    vec![sym("var"), head(t16)]
                ],
                None,
                None,
                tail(t16)
            )
        };
        let r48 = xa_air_h2l_emit_fresh("i64", "l.shr", vec![raw_op, vec![sym("imm-i"), 48]], s2);
        let t8 = xa_air_h2l_emit_fresh(
            "i8",
            "l.trunc",
            vec![vec![sym("imm-type"), "i8"], vec![sym("var"), head(r48)]],
            tail(r48)
        );
        if al_truthy(&(has_ck)) {
            xa_air_h2l_emit_facts(
                None,
                "l.store",
                vec![
                    vec![sym("imm-type"), "i8"],
                    v_op,
                    vec![sym("imm-i"), (17 + const_k)],
                    vec![sym("var"), head(t8)]
                ],
                None,
                None,
                tail(t8)
            )
        } else {
            xa_air_h2l_emit_facts(
                None,
                "l.storex",
                vec![
                    vec![sym("imm-type"), "i8"],
                    v_op,
                    ui_op,
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), 17],
                    vec![sym("var"), head(t8)]
                ],
                None,
                None,
                tail(t8)
            )
        }
    }
}

/// Inline affine FBIP u8-vec word store (`rt_fbip_u8_vec_set_u{16,32,56}`), structured for `xa-air-opt-pwf` writable-flag
/// threading: checks sandbox != 2, subtag 248 (when unproven), `rt_w1d_vec_writable`, overflow-safe bounds, and fixnum
/// value BEFORE any byte store; non-writable, sandboxed, or invalid calls delegate cold to the runtime entry.
pub fn xa_air_h2l_word_emit_u8set(width: Val, args: Val, known_v: Val, known_i: Val, known_x: Val, const_k: Val, dst: Val, st: Val) -> Val {
    let v = nth(1, args);
    let idx = nth(2, args);
    let x = nth(3, args);
    let has_ck = (!const_k.is_none());
    let src = xa_air_h2l_st_src(st);
    let slow = xa_air_h2l_fresh_blk(st);
    let fail = head(slow);
    let join = xa_air_h2l_fresh_blk(tail(slow));
    let sbm = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]],
        tail(join)
    );
    let s0 = xa_air_h2l_word_guard("l.ne", vec![vec![sym("var"), head(sbm)], vec![sym("imm-i"), 2]], fail, src, tail(sbm));
    let s1 = (if al_truthy(&(known_v)) { s0 } else { xa_air_h2l_emit_subtag_guard(v, 248, fail, src, s0) });
    let s3 = xa_air_h2l_word_owner_guard(v, fail, src, s1);
    let s4 = if (al_truthy(&(has_ck)) || al_truthy(&(known_i))) {
        s3
    } else {
        xa_air_h2l_emit_fix_guard(idx, fail, src, s3)
    };
    let lenr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], v, vec![sym("imm-i"), 3]],
        s4
    );
    let br = if al_truthy(&(has_ck)) {
        cons(
            None,
            xa_air_h2l_word_guard("l.ult", vec![vec![sym("imm-i"), (const_k + (width - 1))], vec![sym("var"), head(lenr)]], fail, src, tail(lenr))
        )
    } else {
        {
            let iw = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![idx], tail(lenr));
            let ui = xa_air_h2l_emit_fresh(
                "i64",
                "l.sar",
                vec![vec![sym("var"), head(iw)], vec![sym("imm-i"), 3]],
                tail(iw)
            );
            let sb1 = xa_air_h2l_word_guard("l.ule", vec![vec![sym("imm-i"), (width - 1)], vec![sym("var"), head(lenr)]], fail, src, tail(ui));
            let lim = xa_air_h2l_emit_fresh(
                "i64",
                "l.sub",
                vec![vec![sym("var"), head(lenr)], vec![sym("imm-i"), (width - 1)]],
                sb1
            );
            cons(
                vec![sym("var"), head(ui)],
                xa_air_h2l_word_guard("l.ult", vec![vec![sym("var"), head(ui)], vec![sym("var"), head(lim)]], fail, src, tail(lim))
            )
        }
    };
    let s6 = if al_truthy(&(known_x)) {
        tail(br)
    } else {
        xa_air_h2l_emit_fix_guard(x, fail, src, tail(br))
    };
    let xw = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x], s6);
    let raw = xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        vec![vec![sym("var"), head(xw)], vec![sym("imm-i"), 3]],
        tail(xw)
    );
    let s7 = xa_air_h2l_word_u8set_store(v, head(br), const_k, vec![sym("var"), head(raw)], width, tail(raw));
    let s8 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), vec![xa_air_v_op_arg1(v)], src), s7);
    let s9 = xa_air_h2l_open_blk(fail, None, vec!["cold"], s8);
    let ret = xa_air_h2l_emit_fresh("val", "call.rt", args, s9);
    let s10 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), vec![head(ret)], src), tail(ret));
    xa_air_h2l_open_blk(head(join), vec![vec![dst, "val", None]], None, s10)
}

/// Closed-world result kind of runtime label `rtn`: AIR-H proven fact, else `"int"` for exact-int u64/word ops.
pub fn xa_word_u64_cw_rt_kind(rtn: Val) -> Val {
    let fk = xa_air_l_cw_fact_kind(xa_air_opt_h_rt_proven_fact(rtn));
    if (!(al_eq(fk, sym("none")))) {
        fk
    } else if (al_truthy(&(xa_word_u64_canon_rt_p(rtn))) ||
        al_truthy(&(xa_str_in(
            rtn,
            "rt_b_u64_to_i64",
            "rt_b_bytes_u64_at",
            "rt_b_bytes_i64_at",
            "rt_b_f64_to_bits",
            "rt_b_bytes_xxh64",
            "rt_b_i64_vec_ref"
        )))) {
        "int"
    } else {
        sym("none")
    }
}

/// Closure descriptor specs for all 25 u64 builtins (`xa-air-rt-bclo-table-b`).
pub fn xa_word_u64_bclo_specs() -> Val {
    vec![
        vec!["u64", 1],
        vec!["u64_to_i64", 1],
        vec!["u64_not", 1],
        vec!["u64_bswap", 1],
        vec!["u64_add", 2],
        vec!["u64_sub", 2],
        vec!["u64_mul", 2],
        vec!["u64_mulhi", 2],
        vec!["u64_div", 2],
        vec!["u64_rem", 2],
        vec!["u64_add_carry", 2],
        vec!["u64_sub_borrow", 2],
        vec!["u64_and", 2],
        vec!["u64_or", 2],
        vec!["u64_xor", 2],
        vec!["u64_shl", 2],
        vec!["u64_shr", 2],
        vec!["u64_sar", 2],
        vec!["u64_rotl", 2],
        vec!["u64_rotr", 2],
        vec!["u64_eq", 2],
        vec!["u64_lt", 2],
        vec!["u64_le", 2],
        vec!["u64_gt", 2],
        vec!["u64_ge", 2]
    ]
}

/// Unary u64 runtime labels (`u64`, `u64->i64`, `u64-not`, `u64-bswap`).
pub fn xa_word_u64_rt1_p(rtn: Val) -> Val {
    xa_str_in(rtn, "rt_b_u64", "rt_b_u64_to_i64", "rt_b_u64_not", "rt_b_u64_bswap")
}

/// Binary u64 runtime labels (arithmetic, mulhi, div/rem, carry/borrow, bitwise, shifts, rotates, compares).
pub fn xa_word_u64_rt2_p(rtn: Val) -> Val {
    xa_str_in(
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
}

/// True for any u64 runtime builtin label (unary or binary).
pub fn xa_word_u64_rt_p(rtn: Val) -> Val {
    al_or(xa_word_u64_rt1_p(rtn), || xa_word_u64_rt2_p(rtn))
}

/// True for u64 runtime labels that produce a canonical unsigned 64-bit exact integer in `[0, 2^64 - 1]`.
pub fn xa_word_u64_canon_rt_p(rtn: Val) -> Val {
    xa_str_in(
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
}

/// AIR-L binary ALU opcode for a u64 runtime label, or nil.
pub fn xa_word_u64_bin_lop(rtn: Val) -> Val {
    if (rtn == "rt_b_u64_add") {
        "l.add"
    } else if (rtn == "rt_b_u64_sub") {
        "l.sub"
    } else if (rtn == "rt_b_u64_mul") {
        "l.mul"
    } else if (rtn == "rt_b_u64_mulhi") {
        "l.umulh"
    } else if (rtn == "rt_b_u64_and") {
        "l.and"
    } else if (rtn == "rt_b_u64_or") {
        "l.or"
    } else if (rtn == "rt_b_u64_xor") {
        "l.xor"
    } else if (rtn == "rt_b_u64_shl") {
        "l.shl"
    } else if (rtn == "rt_b_u64_shr") {
        "l.shr"
    } else if (rtn == "rt_b_u64_sar") {
        "l.sar"
    } else {
        None
    }
}

/// AIR-L unsigned comparison opcode for a u64 compare runtime label, or nil.
pub fn xa_word_u64_cmp_lop(rtn: Val) -> Val {
    if (rtn == "rt_b_u64_eq") {
        "l.eq"
    } else if (rtn == "rt_b_u64_lt") {
        "l.ult"
    } else if (rtn == "rt_b_u64_le") {
        "l.ule"
    } else if (rtn == "rt_b_u64_gt") {
        "l.ugt"
    } else if (rtn == "rt_b_u64_ge") {
        "l.uge"
    } else {
        None
    }
}

/// Wrap any exact integer `n` into signed two's-complement 64-bit `[-2^63, 2^63 - 1]` for AIR-L `imm-i`.
pub fn xa_word_u64_norm_i64(n: Val) -> Val {
    let u = al_mod(n, 18446744073709551616i128);
    if (u >= 9223372036854775808i128) {
        (u - 18446744073709551616i128)
    } else {
        u
    }
}

/// Extract a compile-time 64-bit signed integer `(t . i64)` from an AIR-H operand (`imm-i`, or `h.const` of
/// `imm-i` / interned `bigint` datum in `dkmap`), or nil.
pub fn xa_word_u64_const_i64(opnd: Val, valtbl: Val, blocks: Val, dkmap: Val) -> Val {
    let tg = xa_air_v_op_tag(opnd);
    if al_eq(tg, sym("imm-i")) {
        let n = xa_air_v_op_arg1(opnd);
        if (numberp(n) && f64p(n).is_none()) {
            cons(true, xa_word_u64_norm_i64(n))
        } else {
            None
        }
    } else if al_eq(tg, sym("var")) {
        let ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl);
        if (ve.is_none() ||
            (!((nth(5, ve)).to_string() == "h.const")) ||
            (!(numberp(nth(3, ve)))) ||
            (!(numberp(nth(4, ve)))) ||
            (nth(3, ve) < 0) ||
            (nth(4, ve) < 0)) {
            None
        } else {
            let dins = xa_air_v_inst_at(xa_air_blk_insts(xa_air_v_blk_at(blocks, nth(3, ve))), nth(4, ve));
            let iargs = xa_air_inst_args(dins);
            let a0 = (if pairp(iargs) { head(iargs) } else { None });
            let atg = xa_air_v_op_tag(a0);
            if al_eq(atg, sym("imm-i")) {
                let n = xa_air_v_op_arg1(a0);
                if (numberp(n) && f64p(n).is_none()) {
                    cons(true, xa_word_u64_norm_i64(n))
                } else {
                    None
                }
            } else if al_eq(atg, sym("imm-data")) {
                let v = xa_sb_get_val(concat("$i:", xa_air_v_op_arg1(a0).to_string()), dkmap);
                if (numberp(v) && f64p(v).is_none()) {
                    cons(true, v)
                } else {
                    None
                }
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Classify a compile-time constant operand in canonical unsigned `[0, 2^64 - 1]`: `'fix` (`< 2^60`), `'big`
/// (`2^60 <= v < 2^64`), or nil for negative/wider/non-constant operands.
pub fn xa_word_u64_const_canon(opnd: Val, valtbl: Val, blocks: Val, dkmap: Val) -> Val {
    let tg = xa_air_v_op_tag(opnd);
    if al_eq(tg, sym("imm-i")) {
        let n = xa_air_v_op_arg1(opnd);
        if (numberp(n) && f64p(n).is_none() && (n >= 0) && (n < 1152921504606846976)) {
            sym("fix")
        } else {
            None
        }
    } else if al_eq(tg, sym("var")) {
        let ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl);
        if (ve.is_none() ||
            (!((nth(5, ve)).to_string() == "h.const")) ||
            (!(numberp(nth(3, ve)))) ||
            (!(numberp(nth(4, ve)))) ||
            (nth(3, ve) < 0) ||
            (nth(4, ve) < 0)) {
            None
        } else {
            let dins = xa_air_v_inst_at(xa_air_blk_insts(xa_air_v_blk_at(blocks, nth(3, ve))), nth(4, ve));
            let iargs = xa_air_inst_args(dins);
            let a0 = (if pairp(iargs) { head(iargs) } else { None });
            let atg = xa_air_v_op_tag(a0);
            if al_eq(atg, sym("imm-i")) {
                let n = xa_air_v_op_arg1(a0);
                if (numberp(n) && f64p(n).is_none() && (n >= 0) && (n < 1152921504606846976)) {
                    sym("fix")
                } else {
                    None
                }
            } else if al_eq(atg, sym("imm-data")) {
                if al_truthy(&(xa_sb_has_p(concat("$u:", xa_air_v_op_arg1(a0).to_string()), dkmap))) {
                    sym("big")
                } else {
                    None
                }
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Record raw `i64` SSA vreg `rvar` in `u64-unbox-map` under `dst`: bare string for canonical `[0, 2^64 - 1]`
/// producers (`signed-p` = nil), or `(rvar . 'signed)` for signed `[-2^63, 2^63 - 1]` producers (`u64->i64`,
/// `bytes-i64-at`, `i64-vec-ref`). An unboxed consumer may skip only the domain checks guaranteed by its kind.
pub fn xa_word_u64_put_map(dst: Val, rvar: Val, signed_p: Val, st: Val) -> Val {
    xa_air_h2l_st_set_u64map(
        st,
        xa_sb_put(
            dst,
            (if al_truthy(&(signed_p)) { cons(rvar, sym("signed")) } else { rvar }),
            xa_air_h2l_st_u64map(st)
        )
    )
}

/// Look up an already-live raw `i64` SSA vreg for `val` operand `x-op` in `u64-unbox-map` (any domain kind), else nil.
pub fn xa_word_u64_lookup(x_op: Val, st: Val) -> Val {
    if al_eq(xa_air_v_op_tag(x_op), sym("var")) {
        let e = xa_sb_get_val(xa_air_v_op_arg1(x_op), xa_air_h2l_st_u64map(st));
        if stringp(e) {
            e
        } else if pairp(e) {
            head(e)
        } else {
            None
        }
    } else {
        None
    }
}

/// Look up a canonical `[0, 2^64 - 1]` raw `i64` vreg for `x-op` (for range-checked unsigned consumers like `bits->f64`).
pub fn xa_word_u64_lookup_canon(x_op: Val, st: Val) -> Val {
    if al_eq(xa_air_v_op_tag(x_op), sym("var")) {
        let e = xa_sb_get_val(xa_air_v_op_arg1(x_op), xa_air_h2l_st_u64map(st));
        if stringp(e) {
            e
        } else {
            None
        }
    } else {
        None
    }
}

/// Look up a signed `[-2^63, 2^63 - 1]` raw `i64` vreg for `x-op` (for range-checked signed consumers like `i64-vec-set`).
pub fn xa_word_u64_lookup_signed(x_op: Val, st: Val) -> Val {
    if al_eq(xa_air_v_op_tag(x_op), sym("var")) {
        let e = xa_sb_get_val(xa_air_v_op_arg1(x_op), xa_air_h2l_st_u64map(st));
        if pairp(e) {
            head(e)
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `blocks[b..nb-1]` contains at least one `call.rt` to a `u64` runtime builtin.
pub fn xa_word_u64_has_call_blks(blocks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&(xa_word_u64_has_call_insts(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, (xa_air_blk_insts(al_vec_ref(blocks, b))).len()))) {
        true
    } else {
        xa_word_u64_has_call_blks(blocks, al_wrap((b + 1)), nb)
    }
}

/// True when `insts[i..n-1]` contains a `call.rt` to a `u64` runtime builtin.
pub fn xa_word_u64_has_call_insts(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        if ((op == "call.rt") &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
            al_truthy(&(xa_word_u64_rt_p(xa_air_v_op_arg1(head(args)).to_string())))) {
            true
        } else {
            xa_word_u64_has_call_insts(insts, al_wrap((i + 1)), n)
        }
    }
}

/// True when `fn`'s blocks are free of handlers, regions, `h.case` and `wproof` attributes so peeling is sound.
pub fn xa_word_u64_peel_clean_blks(blocks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        if (al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) ||
            (!(al_truthy(&(xa_word_u64_peel_clean_insts(insts, 0, insts.len())))))) {
            None
        } else {
            xa_word_u64_peel_clean_blks(blocks, al_wrap((b + 1)), nb)
        }
    }
}

/// True when `insts[i..n-1]` contains no catch/arena/case ops or instruction-level `blk-ref`s.
pub fn xa_word_u64_peel_clean_insts(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        if ((op == "h.arena.enter") ||
            (op == "h.arena.exit") ||
            (op == "h.catch.enter") ||
            (op == "h.catch.exit") ||
            (op == "h.case") ||
            (!((xa_air_v_get_attr(xa_air_inst_attrs(ins), "wproof")).is_none())) ||
            ((xa_air_h2l_mark_inst_blkrefs(args, HashMap::new())).len() > 0)) {
            None
        } else {
            xa_word_u64_peel_clean_insts(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Collect all incoming edge argument lists to `target` from terminators of `blocks[b..nb-1]`.
pub fn xa_word_u64_peel_edges(blocks: Val, b: Val, nb: Val, target: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let term = xa_air_blk_term(al_vec_ref(blocks, b));
        xa_word_u64_peel_edges(blocks, al_wrap((b + 1)), nb, target, if term.is_none() {
            acc
        } else {
            xa_word_u64_peel_term_edges(xa_air_term_args(term), target, acc)
        })
    }
}

/// Collect `blk-ref` argument lists targeting `target` inside a terminator operand list.
pub fn xa_word_u64_peel_term_edges(ops: Val, target: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let o = head(ops);
        if (pairp(o) && al_eq(head(o), sym("blk-ref")) && (nth(1, o) == target)) {
            xa_word_u64_peel_term_edges(tail(ops), target, cons(nth(2, o), acc))
        } else if (pairp(o) && al_eq(head(o), sym("sw-arm"))) {
            xa_word_u64_peel_term_edges(cons(nth(2, o), tail(ops)), target, acc)
        } else {
            xa_word_u64_peel_term_edges(tail(ops), target, acc)
        }
    }
}

/// True when `vname` is defined by a canonical `u64` producer call in `blocks`.
pub fn xa_word_u64_peel_prod_p(vname: Val, valtbl: Val, blocks: Val) -> Val {
    let ve = xa_air_v_val_entry(vname, valtbl);
    if (ve.is_none() ||
        (!(numberp(nth(3, ve)))) ||
        (!(numberp(nth(4, ve)))) ||
        (nth(3, ve) < 0) ||
        (nth(4, ve) < 0)) {
        None
    } else {
        let ins = xa_air_v_inst_at(xa_air_blk_insts(xa_air_v_blk_at(blocks, nth(3, ve))), nth(4, ve));
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        if (op == "call.rt") {
            if pairp(args) {
                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) {
                    al_or(
                        xa_word_u64_canon_rt_p(xa_air_v_op_arg1(head(args)).to_string()),
                        || (xa_air_v_op_arg1(head(args)).to_string() == "rt_b_bytes_u64_at")
                    )
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when parameter `j` (`pnm`) receives only canonical u64 producers/constants/self across all back-edges `edges`,
/// with at least one real `u64` producer edge.
pub fn xa_word_u64_peel_param_ok(edges: Val, j: Val, pnm: Val, valtbl: Val, blocks: Val, dkmap: Val, saw_prod: Val) -> Val {
    if edges.is_none() {
        saw_prod
    } else {
        let args = head(edges);
        let a = (if (j < xa_list_len(args)) { nth(j, args) } else { None });
        let tg = xa_air_v_op_tag(a);
        if a.is_none() {
            None
        } else if (!((xa_word_u64_const_canon(a, valtbl, blocks, dkmap)).is_none())) {
            xa_word_u64_peel_param_ok(tail(edges), j, pnm, valtbl, blocks, dkmap, saw_prod)
        } else if (al_eq(tg, sym("var")) && (xa_air_v_op_arg1(a) == pnm)) {
            xa_word_u64_peel_param_ok(tail(edges), j, pnm, valtbl, blocks, dkmap, saw_prod)
        } else if (al_eq(tg, sym("var")) &&
            al_truthy(&(xa_word_u64_peel_prod_p(xa_air_v_op_arg1(a), valtbl, blocks)))) {
            xa_word_u64_peel_param_ok(tail(edges), j, pnm, valtbl, blocks, dkmap, true)
        } else {
            None
        }
    }
}

/// True when parameter `j` (`pnm`) of `b1` needs entry-iteration peeling because `entry-args[j]` from a preheader
/// block 0 is neither a canonical `u64` constant nor a canonical `u64` producer (otherwise Pass B already unboxes it).
// local
fn xa_word_u64_peel_entry_needs_p(entry_args: Val, j: Val, valtbl: Val, blocks: Val, dkmap: Val) -> Val {
    if entry_args.is_none() {
        true
    } else {
        let a = (if (j < xa_list_len(entry_args)) { nth(j, entry_args) } else { None });
        let tg = xa_air_v_op_tag(a);
        (
            (!a.is_none()) &&
            (
                (xa_word_u64_const_canon(a, valtbl, blocks, dkmap)).is_none() &&
                (!(al_eq(tg, sym("var")) &&
                    al_truthy(&(xa_word_u64_peel_prod_p(xa_air_v_op_arg1(a), valtbl, blocks)))))
            )
        )
    }
}

/// True when at least one `val` parameter of the loop header satisfies `xa-word-u64-peel-param-ok` and needs peeling.
pub fn xa_word_u64_peel_any_param(ps: Val, j: Val, edges: Val, entry_args: Val, valtbl: Val, blocks: Val, dkmap: Val) -> Val {
    if ps.is_none() {
        None
    } else {
        let p = head(ps);
        if (((nth(1, p)).to_string() == "val") &&
            al_truthy(&(xa_word_u64_peel_param_ok(edges, j, nth(0, p), valtbl, blocks, dkmap, None))) &&
            al_truthy(&(xa_word_u64_peel_entry_needs_p(entry_args, j, valtbl, blocks, dkmap)))) {
            true
        } else {
            xa_word_u64_peel_any_param(tail(ps), al_wrap((j + 1)), edges, entry_args, valtbl, blocks, dkmap)
        }
    }
}

/// Pick a collision-free clone suffix `_u<k>` disjoint from all names in `valtbl` and `blkidx`.
pub fn xa_word_u64_peel_sfx(k: Val, valtbl: Val, blkidx: Val) -> Val {
    let s = concat("_u", number_to_string(k));
    if (al_truthy(&(xa_word_u64_peel_sfx_free_p(map_keys(valtbl), s))) &&
        al_truthy(&(xa_word_u64_peel_sfx_free_p(map_keys(blkidx), s)))) {
        s
    } else {
        xa_word_u64_peel_sfx(al_wrap((k + 1)), valtbl, blkidx)
    }
}

/// True when no string in `ks` ends with suffix `s`.
pub fn xa_word_u64_peel_sfx_free_p(ks: Val, s: Val) -> Val {
    if ks.is_none() {
        true
    } else if al_truthy(&({
        let k = head(ks);
        let ls = s.len();
        if stringp(k) {
            (if (k.len() >= ls) { string_eq_at(k, al_wrap((k.len() - ls)), s) } else { None })
        } else {
            None
        }
    })) {
        None
    } else {
        xa_word_u64_peel_sfx_free_p(tail(ks), s)
    }
}

/// Build `(bmap . vmap)` renaming every block name, block parameter and instruction destination in `blocks[b..nb-1]`.
pub fn xa_word_u64_peel_maps(blocks: Val, b: Val, nb: Val, sfx: Val, bmap: Val, vmap: Val) -> Val {
    if (b >= nb) {
        cons(bmap, vmap)
    } else {
        let blk = al_vec_ref(blocks, b);
        let bn = xa_air_blk_name(blk);
        let bm1 = xa_sb_put(bn, concat(bn, sfx), bmap);
        let vm1 = xa_word_u64_peel_add_ps(xa_air_blk_params(blk), sfx, vmap);
        let insts = xa_air_blk_insts(blk);
        let vm2 = xa_word_u64_peel_add_is(insts, 0, insts.len(), sfx, vm1);
        xa_word_u64_peel_maps(blocks, al_wrap((b + 1)), nb, sfx, bm1, vm2)
    }
}

/// Add renamed block parameters to `vmap`.
pub fn xa_word_u64_peel_add_ps(ps: Val, sfx: Val, vmap: Val) -> Val {
    if ps.is_none() {
        vmap
    } else {
        xa_word_u64_peel_add_ps(tail(ps), sfx, xa_sb_put(nth(0, head(ps)), concat(nth(0, head(ps)), sfx), vmap))
    }
}

/// Add renamed instruction destinations in `insts[i..n-1]` to `vmap`.
pub fn xa_word_u64_peel_add_is(insts: Val, i: Val, n: Val, sfx: Val, vmap: Val) -> Val {
    if (i >= n) {
        vmap
    } else {
        xa_word_u64_peel_add_is(insts, al_wrap((i + 1)), n, sfx, xa_word_u64_peel_add_ds(xa_air_inst_dsts(al_vec_ref(insts, i)), sfx, vmap))
    }
}

/// Add renamed destinations `ds` to `vmap`.
pub fn xa_word_u64_peel_add_ds(ds: Val, sfx: Val, vmap: Val) -> Val {
    if ds.is_none() {
        vmap
    } else {
        xa_word_u64_peel_add_ds(tail(ds), sfx, xa_sb_put(nth(0, head(ds)), concat(nth(0, head(ds)), sfx), vmap))
    }
}

/// Rename peer references inside fact list `fs` through `vmap` (dropping any peer fact whose peer is absent).
pub fn xa_word_u64_peel_facts(fs: Val, vmap: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        let f = head(fs);
        if (!al_truthy(&(xa_air_fact_peer_p(f)))) {
            xa_word_u64_peel_facts(tail(fs), vmap, cons(f, acc))
        } else if (head(f) == "len-of") {
            let nv = xa_sb_get_val(nth(1, f), vmap);
            xa_word_u64_peel_facts(tail(fs), vmap, (if nv.is_none() { acc } else { cons(vec!["len-of", nv], acc) }))
        } else {
            xa_word_u64_peel_facts(tail(fs), vmap, acc)
        }
    }
}

/// Rename a flat operand list (no nested `blk-ref`/`sw-arm`, e.g., `blk-ref` argument list) through `vmap`.
pub fn xa_word_u64_peel_vops(ops: Val, vmap: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let o = head(ops);
        xa_word_u64_peel_vops(tail(ops), vmap, cons(
            if (pairp(o) && al_eq(head(o), sym("var"))) {
                {
                    let nv = xa_sb_get_val(nth(1, o), vmap);
                    if nv.is_none() {
                        o
                    } else {
                        vec![sym("var"), nv]
                    }
                }
            } else {
                o
            },
            acc
        ))
    }
}

/// Rename one `blk-ref` operand through `bmap`/`vmap` (`full-p` = clone; nil = redirect `e-name` only).
pub fn xa_word_u64_peel_bref(o: Val, bmap: Val, vmap: Val, e_name: Val, full_p: Val) -> Val {
    let tn = nth(1, o);
    let nt = (if (al_truthy(&(full_p)) || (tn == e_name)) { xa_sb_get_val(tn, bmap) } else { tn });
    let na = (if al_truthy(&(full_p)) { xa_word_u64_peel_vops(nth(2, o), vmap, None) } else { nth(2, o) });
    vec![sym("blk-ref"), (if nt.is_none() { tn } else { nt }), na]
}

/// Rename operand list `ops` through `bmap` and `vmap` (`full-p` = clone; nil = redirect `e-name` only).
pub fn xa_word_u64_peel_ops(ops: Val, bmap: Val, vmap: Val, e_name: Val, full_p: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let o = head(ops);
        if (al_truthy(&(full_p)) && pairp(o) && al_eq(head(o), sym("var"))) {
            let nv = xa_sb_get_val(nth(1, o), vmap);
            xa_word_u64_peel_ops(tail(ops), bmap, vmap, e_name, full_p, cons((if nv.is_none() { o } else { vec![sym("var"), nv] }), acc))
        } else if (pairp(o) && al_eq(head(o), sym("blk-ref"))) {
            xa_word_u64_peel_ops(tail(ops), bmap, vmap, e_name, full_p, cons(xa_word_u64_peel_bref(o, bmap, vmap, e_name, full_p), acc))
        } else if (pairp(o) && al_eq(head(o), sym("sw-arm"))) {
            xa_word_u64_peel_ops(tail(ops), bmap, vmap, e_name, full_p, cons(
                vec![sym("sw-arm"), nth(1, o), xa_word_u64_peel_bref(nth(2, o), bmap, vmap, e_name, full_p)],
                acc
            ))
        } else {
            xa_word_u64_peel_ops(tail(ops), bmap, vmap, e_name, full_p, cons(o, acc))
        }
    }
}

/// Clone block parameter list `ps` through `vmap`.
pub fn xa_word_u64_peel_ps(ps: Val, vmap: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let nv = xa_sb_get_val(nth(0, p), vmap);
        xa_word_u64_peel_ps(tail(ps), vmap, cons(
            vec![
                (if nv.is_none() { nth(0, p) } else { nv }),
                nth(1, p),
                xa_word_u64_peel_facts(nth(2, p), vmap, None)
            ],
            acc
        ))
    }
}

/// Convert an instruction vector `v[i..n-1]` into a plain list for `xa-air-l-build-blks-loop`.
pub fn xa_word_u64_vec_to_list(v: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_word_u64_vec_to_list(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))
    }
}

/// Clone instruction vector `insts[i..n-1]` through `bmap` and `vmap`, returning an instruction list.
pub fn xa_word_u64_peel_is(insts: Val, i: Val, n: Val, bmap: Val, vmap: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = al_vec_ref(insts, i);
        let nds = xa_word_u64_peel_ds(xa_air_inst_dsts(ins), vmap, None);
        let nargs = xa_word_u64_peel_ops(xa_air_inst_args(ins), bmap, vmap, "", true, None);
        let nfs = xa_word_u64_peel_facts(xa_air_inst_facts(ins), vmap, None);
        xa_word_u64_peel_is(insts, al_wrap((i + 1)), n, bmap, vmap, cons(
            xa_air_mk_inst(nds, xa_air_inst_op(ins), nargs, nfs, xa_air_inst_src(ins), xa_air_inst_attrs(ins)),
            acc
        ))
    }
}

/// Clone instruction destination list `ds` through `vmap`.
pub fn xa_word_u64_peel_ds(ds: Val, vmap: Val, acc: Val) -> Val {
    if ds.is_none() {
        reverse(acc)
    } else {
        let d = head(ds);
        let nv = xa_sb_get_val(nth(0, d), vmap);
        xa_word_u64_peel_ds(tail(ds), vmap, cons(vec![(if nv.is_none() { nth(0, d) } else { nv }), nth(1, d)], acc))
    }
}

/// Drop `"loop-header"` from an attribute list when peeling block 0 into an entry preheader.
pub fn xa_word_u64_drop_lh(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else if (head(attrs).to_string() == "loop-header") {
        xa_word_u64_drop_lh(tail(attrs), acc)
    } else {
        xa_word_u64_drop_lh(tail(attrs), cons(head(attrs), acc))
    }
}

/// Rewrite blocks `b..nb-1` for iteration 0 (redirecting `e-name` edges to cloned loop header), returning raw block list.
pub fn xa_word_u64_peel_orig(blocks: Val, b: Val, nb: Val, bmap: Val, e_name: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let ntm = if tm.is_none() {
            None
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_word_u64_peel_ops(xa_air_term_args(tm), bmap, HashMap::new(), e_name, None, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        };
        let ats = if (xa_air_blk_name(blk) == e_name) {
            xa_word_u64_drop_lh(xa_air_blk_attrs(blk), None)
        } else {
            xa_air_blk_attrs(blk)
        };
        xa_word_u64_peel_orig(blocks, al_wrap((b + 1)), nb, bmap, e_name, cons(
            vec![
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_word_u64_vec_to_list(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), None),
                ntm,
                ats
            ],
            acc
        ))
    }
}

/// Clone blocks `b..nb-1` into the raw-u64 hot loop body.
pub fn xa_word_u64_peel_clone(blocks: Val, b: Val, nb: Val, bmap: Val, vmap: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, b);
        let bn = xa_sb_get_val(xa_air_blk_name(blk), bmap);
        let ps = xa_word_u64_peel_ps(xa_air_blk_params(blk), vmap, None);
        let is = xa_word_u64_peel_is(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), bmap, vmap, None);
        let tm = xa_air_blk_term(blk);
        let ntm = if tm.is_none() {
            None
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_word_u64_peel_ops(xa_air_term_args(tm), bmap, vmap, "", true, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        };
        xa_word_u64_peel_clone(blocks, al_wrap((b + 1)), nb, bmap, vmap, cons(vec![bn, ps, is, ntm, xa_air_blk_attrs(blk)], acc))
    }
}

/// Extract `(b1-name . entry-args)` when block 0 is a straight-line preheader unconditionally jumping to block 1.
// local
fn xa_word_u64_peel_pre0_args(blocks: Val, nb: Val) -> Val {
    if (nb < 2) {
        None
    } else {
        let b0 = blocks[0];
        let tm0 = xa_air_blk_term(b0);
        let ta = if ((!tm0.is_none()) &&
                (xa_air_term_op(tm0).to_string() == "jump") &&
                xa_air_term_attrs(tm0).is_none()) {
            xa_air_term_args(tm0)
        } else {
            None
        };
        if (pairp(ta) &&
            tail(ta).is_none() &&
            al_eq(xa_air_v_op_tag(head(ta)), sym("blk-ref")) &&
            (xa_air_v_op_arg1(head(ta)) == xa_air_blk_name(blocks[1])) &&
            pairp(xa_air_v_op_arg2(head(ta))) &&
            (xa_list_len(xa_air_v_op_arg2(head(ta))) == xa_list_len(xa_air_blk_params(blocks[1])))) {
            xa_air_v_op_arg2(head(ta))
        } else {
            None
        }
    }
}

/// Peel 1 entry iteration of a small (`<= 16` loop blocks) self-tail-recursive loop at block 0 (or at block 1 behind a
/// straight-line entry preheader such as `ptwc_pre0`) carrying at least one canonical `u64` accumulator, turning the
/// first iteration into a 1-time validation preheader and the cloned header into a non-entry `loop-header` whose `u64`
/// parameters unbox completely into raw `i64` GPRs.
pub fn xa_word_u64_peel_entry(fn_: Val, dkmap: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    if ((nb < 1) ||
        (nb > 17) ||
        (!(al_truthy(&(xa_word_u64_has_call_blks(blocks, 0, nb))))) ||
        (!(al_truthy(&(xa_word_u64_peel_clean_blks(blocks, 0, nb)))))) {
        fn_
    } else {
        let b0 = blocks[0];
        let e0_edges = xa_word_u64_peel_edges(blocks, 0, nb, xa_air_blk_name(b0), None);
        let entry_args = (if e0_edges.is_none() { xa_word_u64_peel_pre0_args(blocks, nb) } else { None });
        let use_b1 = (!entry_args.is_none());
        let hbid = (if al_truthy(&(use_b1)) { 1 } else { 0 });
        if (al_wrap((nb - hbid)) > 16) {
            fn_
        } else {
            let hb = al_vec_ref(blocks, hbid);
            let e_name = xa_air_blk_name(hb);
            let ps0 = xa_air_blk_params(hb);
            let edges = if al_truthy(&(use_b1)) {
                xa_word_u64_peel_edges(blocks, 1, nb, e_name, None)
            } else {
                e0_edges
            };
            if (ps0.is_none() ||
                edges.is_none() ||
                (!(al_truthy(&(xa_word_u64_peel_any_param(ps0, 0, edges, entry_args, xa_air_fn_valtbl(fn_), blocks, dkmap)))))) {
                fn_
            } else {
                let sfx = xa_word_u64_peel_sfx(0, xa_air_fn_valtbl(fn_), xa_air_fn_blkidx(fn_));
                let maps = xa_word_u64_peel_maps(blocks, hbid, nb, sfx, HashMap::new(), HashMap::new());
                let orig0 = xa_word_u64_peel_orig(blocks, hbid, nb, head(maps), e_name, None);
                let orig = if al_truthy(&(use_b1)) {
                    cons(
                        vec![
                            xa_air_blk_name(b0),
                            xa_air_blk_params(b0),
                            xa_word_u64_vec_to_list(xa_air_blk_insts(b0), 0, xa_air_blk_insts(b0).len(), None),
                            xa_air_blk_term(b0),
                            xa_air_blk_attrs(b0)
                        ],
                        orig0
                    )
                } else {
                    orig0
                };
                let raw = xa_append_fast(orig, xa_word_u64_peel_clone(blocks, hbid, nb, head(maps), tail(maps), None));
                let bi = xa_air_l_build_blks_loop(raw, 0, None, None, None, HashMap::new(), None, 0, HashMap::new());
                xa_air_mk_fn(
                    xa_air_fn_name(fn_),
                    xa_air_fn_params(fn_),
                    xa_air_fn_rets(fn_),
                    xa_air_fn_effects(fn_),
                    xa_air_fn_caps(fn_),
                    xa_air_list_to_vec(nth(0, bi)),
                    nth(1, bi),
                    nth(2, bi),
                    nth(3, bi),
                    xa_air_fn_attrs(fn_)
                )
            }
        }
    }
}

/// Classify an AIR-H instruction as a `u64` box-elision producer: `'canon` (always in `[0, 2^64 - 1]`),
/// `'signed` (raw 64-bit two's complement, elidable only when every use is a `u64` consumer), `'to-i64`
/// (`rt_b_u64_to_i64`, also feeds `rt_fbip_i64_vec_set`), or nil.
pub fn xa_word_u64_prod_kind(ins: Val, subst: Val, kmap: Val, valtbl: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let dsts = xa_air_inst_dsts(ins);
    if (!((op == "call.rt") &&
        pairp(dsts) &&
        tail(dsts).is_none() &&
        al_truthy(&({
            let ty = xa_air_v_dst_type(head(dsts));
            (ty.is_none() || (ty == "val"))
        })) &&
        (xa_air_v_get_attr(xa_air_inst_attrs(ins), "cap")).is_none())) {
        None
    } else {
        let orig_args = xa_air_inst_args(ins);
        let args = xa_air_h2l_subst_ops(orig_args, subst);
        let cname = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            xa_air_v_op_arg1(head(args)).to_string()
        } else {
            ""
        };
        let n = xa_list_len(args);
        if (al_truthy(&(xa_word_u64_canon_rt_p(cname))) &&
            ((al_truthy(&(xa_word_u64_rt1_p(cname))) &&
                    (n == 2) &&
                    (xa_air_v_op_type(nth(1, args), valtbl) == "val")) ||
                (al_truthy(&(xa_word_u64_rt2_p(cname))) &&
                    (n == 3) &&
                    (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
                    (xa_air_v_op_type(nth(2, args), valtbl) == "val")))) {
            sym("canon")
        } else if ((cname == "rt_b_u64_to_i64") && (n == 2) && (xa_air_v_op_type(nth(1, args), valtbl) == "val")) {
            sym("to-i64")
        } else if ((cname == "rt_b_bytes_u64_at") &&
            (n == 3) &&
            (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
            (xa_air_v_op_type(nth(2, args), valtbl) == "val") &&
            al_truthy(&(xa_air_h2l_arg_kind_p(1, None, orig_args, args, kmap, "string")))) {
            sym("canon")
        } else if ((cname == "rt_b_bytes_i64_at") &&
            (n == 3) &&
            (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
            (xa_air_v_op_type(nth(2, args), valtbl) == "val") &&
            al_truthy(&(xa_air_h2l_arg_kind_p(1, None, orig_args, args, kmap, "string")))) {
            sym("signed")
        } else if ((cname == "rt_b_f64_to_bits") &&
            (n == 2) &&
            (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
            al_truthy(&(xa_air_h2l_arg_kind_p(1, None, orig_args, args, kmap, "f64")))) {
            sym("canon")
        } else if (al_eq(xa_air_h2l_tvec_ref_kind(cname, args, orig_args, dsts, xa_air_inst_attrs(ins), kmap, valtbl), sym("i64")) &&
            ((!(cname == "rt_b_at")) ||
                al_truthy(&(xa_air_h2l_arg_kind_p(1, None, orig_args, args, kmap, "i64-vec"))))) {
            sym("signed")
        } else {
            None
        }
    }
}

/// Collect `(def-blk canon-set cands signed-set)` over all instructions in `blocks[b..nb-1]`.
pub fn xa_word_u64_scan_prods(blocks: Val, b: Val, nb: Val, subst: Val, kmap: Val, valtbl: Val, def_blk: Val, canon_set: Val, cands: Val, signed_set: Val) -> Val {
    if (b >= nb) {
        vec![def_blk, canon_set, cands, signed_set]
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let r = xa_word_u64_scan_prods_is(insts, 0, insts.len(), b, subst, kmap, valtbl, def_blk, canon_set, cands, signed_set);
        xa_word_u64_scan_prods(blocks, al_wrap((b + 1)), nb, subst, kmap, valtbl, nth(0, r), nth(1, r), nth(2, r), nth(3, r))
    }
}

/// Collect `u64` producer candidates within block `b`'s instruction vector.
pub fn xa_word_u64_scan_prods_is(insts: Val, i: Val, n: Val, b: Val, subst: Val, kmap: Val, valtbl: Val, def_blk: Val, canon_set: Val, cands: Val, signed_set: Val) -> Val {
    if (i >= n) {
        vec![def_blk, canon_set, cands, signed_set]
    } else {
        let ins = al_vec_ref(insts, i);
        let pk = xa_word_u64_prod_kind(ins, subst, kmap, valtbl);
        if pk.is_none() {
            xa_word_u64_scan_prods_is(insts, al_wrap((i + 1)), n, b, subst, kmap, valtbl, def_blk, canon_set, cands, signed_set)
        } else {
            let d = head(head(xa_air_inst_dsts(ins)));
            xa_word_u64_scan_prods_is(insts, al_wrap((i + 1)), n, b, subst, kmap, valtbl, xa_sb_put(d, b, def_blk), (if al_eq(pk, sym("canon")) { xa_sb_put(d, true, canon_set) } else { canon_set }), cons(d, cands), if (al_eq(pk, sym("signed")) || al_eq(pk, sym("to-i64"))) {
                xa_sb_put(d, true, signed_set)
            } else {
                signed_set
            })
        }
    }
}

/// Classify an AIR-H instruction as an inline `u64` consumer: `'u1` (arg 1, mod-2^64 or [-2^63, 2^64-1]), `'u2`
/// (args 1 & 2, mod-2^64), `'b2f` (arg 1 of `rt_b_bits_to_f64`, requires canonical [0, 2^64-1]), `'push` (arg 2 of
/// `rt_fbip_strbuf_push_u64`), `'iset` (arg 3 of `rt_fbip_i64_vec_set`, requires signed [-2^63, 2^63-1]), or nil.
pub fn xa_word_u64_cons_kind(op: Val, args: Val, dsts: Val, attrs: Val, valtbl: Val) -> Val {
    if (!((op == "call.rt") &&
        pairp(args) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
        (xa_air_v_get_attr(attrs, "cap")).is_none())) {
        None
    } else {
        let cn = xa_air_v_op_arg1(head(args)).to_string();
        let n = xa_list_len(args);
        let has_d = (pairp(dsts) && (tail(dsts).is_none() && (!((nth(0, head(dsts))).is_none()))));
        if (al_truthy(&(has_d)) &&
            al_truthy(&(xa_word_u64_rt1_p(cn))) &&
            (n == 2) &&
            (xa_air_v_op_type(nth(1, args), valtbl) == "val")) {
            sym("u1")
        } else if (al_truthy(&(has_d)) &&
            al_truthy(&(xa_word_u64_rt2_p(cn))) &&
            (n == 3) &&
            (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
            (xa_air_v_op_type(nth(2, args), valtbl) == "val")) {
            sym("u2")
        } else if (al_truthy(&(has_d)) &&
            (cn == "rt_fbip_strbuf_push_u64") &&
            (n == 3) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
            (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
            (xa_air_v_op_type(nth(2, args), valtbl) == "val")) {
            sym("push")
        } else if (al_truthy(&(has_d)) &&
            (cn == "rt_b_bits_to_f64") &&
            (n == 2) &&
            (xa_air_v_op_type(nth(1, args), valtbl) == "val")) {
            sym("b2f")
        } else if (al_truthy(&(has_d)) &&
            al_truthy(&(xa_word_rt_bitop_p(cn))) &&
            (n == 2) &&
            (xa_air_v_op_type(nth(1, args), valtbl) == "val")) {
            sym("u1")
        } else if (al_truthy(&(has_d)) &&
            (cn == "rt_fbip_i64_vec_set") &&
            (n == 4) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
            (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
            (xa_air_v_op_type(nth(2, args), valtbl) == "val") &&
            (xa_air_v_op_type(nth(3, args), valtbl) == "val")) {
            sym("iset")
        } else {
            None
        }
    }
}

/// Candidate non-entry block params (`b >= 1`, non-handler, not in `irefs`, `type == "val"`, not in `fp-conv`),
/// returning `(cands . bparams-map)` where `cands` maps `pnm -> b`.
pub fn xa_word_u64_param_cands(blocks: Val, b: Val, nb: Val, emap: Val, irefs: Val, fp_conv: Val, cands: Val) -> Val {
    if (b >= nb) {
        cands
    } else {
        let blk = al_vec_ref(blocks, b);
        let bn = xa_air_blk_name(blk);
        let ps = xa_air_blk_params(blk);
        let edges = xa_sb_get_val(bn, emap);
        let ok = if pairp(ps) {
            if pairp(edges) {
                if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) {
                    if (xa_sb_get_val(bn, irefs)).is_none() {
                        xa_air_h2l_mp_edges_arity_p(edges, xa_list_len(ps))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        xa_word_u64_param_cands(blocks, al_wrap((b + 1)), nb, emap, irefs, fp_conv, (if al_truthy(&(ok)) { xa_word_u64_add_bcands(ps, b, fp_conv, cands) } else { cands }))
    }
}

/// Add `"val"` parameters of block `b` not in `fp-conv` into candidate map `cands`.
pub fn xa_word_u64_add_bcands(ps: Val, b: Val, fp_conv: Val, cands: Val) -> Val {
    if ps.is_none() {
        cands
    } else {
        let p = head(ps);
        xa_word_u64_add_bcands(tail(ps), b, fp_conv, if (((nth(1, p)).to_string() == "val") && (!(al_truthy(&(xa_sb_has_p(nth(0, p), fp_conv)))))) {
            xa_sb_put(nth(0, p), b, cands)
        } else {
            cands
        })
    }
}

/// True when edge argument `a` from source block `sb` is provably canonical `u64` under current `ucands`.
pub fn xa_word_u64_edge_ok_p(a: Val, sb: Val, subst: Val, def_blk: Val, canon_set: Val, ucands: Val, valtbl: Val, blocks: Val, dkmap: Val) -> Val {
    let cc = xa_word_u64_const_canon(a, valtbl, blocks, dkmap);
    if al_eq(cc, sym("fix")) {
        true
    } else if al_eq(cc, sym("big")) {
        true
    } else if (!(al_eq(xa_air_v_op_tag(a), sym("var")))) {
        None
    } else {
        let rv = xa_air_h2l_resolve_var(xa_air_v_op_arg1(a), subst, 0);
        if al_truthy(&(xa_sb_has_p(rv, ucands))) {
            true
        } else if al_truthy(&(xa_sb_has_p(rv, canon_set))) {
            let db = xa_sb_get_val(rv, def_blk);
            ((!db.is_none()) && (db <= sb))
        } else {
            None
        }
    }
}

/// One greatest-fixpoint pass pruning any candidate parameter in `ucands` whose incoming edges do not all pass
/// canonical `u64` values. Returns `(ucands . changed)`.
pub fn xa_word_u64_edge_prune(blocks: Val, b: Val, nb: Val, emap: Val, subst: Val, def_blk: Val, canon_set: Val, ucands: Val, valtbl: Val, dkmap: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(ucands, chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let ps = xa_air_blk_params(blk);
        let edges = xa_sb_get_val(xa_air_blk_name(blk), emap);
        let r = if (pairp(ps) && pairp(edges)) {
            xa_word_u64_edge_prune_ps(ps, 0, edges, subst, def_blk, canon_set, ucands, valtbl, blocks, dkmap, chg)
        } else {
            cons(ucands, chg)
        };
        xa_word_u64_edge_prune(blocks, al_wrap((b + 1)), nb, emap, subst, def_blk, canon_set, head(r), valtbl, dkmap, tail(r))
    }
}

/// Prune parameters of one block against its incoming edge list `edges`.
pub fn xa_word_u64_edge_prune_ps(ps: Val, j: Val, edges: Val, subst: Val, def_blk: Val, canon_set: Val, ucands: Val, valtbl: Val, blocks: Val, dkmap: Val, chg: Val) -> Val {
    if ps.is_none() {
        cons(ucands, chg)
    } else {
        let pnm = nth(0, head(ps));
        if (!(al_truthy(&(xa_sb_has_p(pnm, ucands))))) {
            xa_word_u64_edge_prune_ps(tail(ps), al_wrap((j + 1)), edges, subst, def_blk, canon_set, ucands, valtbl, blocks, dkmap, chg)
        } else if al_truthy(&(xa_word_u64_edges_all_ok(edges, j, subst, def_blk, canon_set, ucands, valtbl, blocks, dkmap))) {
            xa_word_u64_edge_prune_ps(tail(ps), al_wrap((j + 1)), edges, subst, def_blk, canon_set, ucands, valtbl, blocks, dkmap, chg)
        } else {
            xa_word_u64_edge_prune_ps(tail(ps), al_wrap((j + 1)), edges, subst, def_blk, canon_set, map_del(ucands, pnm), valtbl, blocks, dkmap, true)
        }
    }
}

/// True when every `(src-blk . arg-list)` in `edges` passes a canonical `u64` at parameter index `j`.
pub fn xa_word_u64_edges_all_ok(edges: Val, j: Val, subst: Val, def_blk: Val, canon_set: Val, ucands: Val, valtbl: Val, blocks: Val, dkmap: Val) -> Val {
    if edges.is_none() {
        true
    } else if al_truthy(&(xa_word_u64_edge_ok_p(nth(j, tail(head(edges))), head(head(edges)), subst, def_blk, canon_set, ucands, valtbl, blocks, dkmap))) {
        xa_word_u64_edges_all_ok(tail(edges), j, subst, def_blk, canon_set, ucands, valtbl, blocks, dkmap)
    } else {
        None
    }
}

/// Iterate `xa-word-u64-edge-prune` to fixpoint.
pub fn xa_word_u64_edge_fix(blocks: Val, nb: Val, emap: Val, subst: Val, def_blk: Val, canon_set: Val, ucands: Val, valtbl: Val, dkmap: Val) -> Val {
    let r = xa_word_u64_edge_prune(blocks, 1, nb, emap, subst, def_blk, canon_set, ucands, valtbl, dkmap, None);
    if al_truthy(&(tail(r))) {
        xa_word_u64_edge_fix(blocks, nb, emap, subst, def_blk, canon_set, head(r), valtbl, dkmap)
    } else {
        head(r)
    }
}

/// Collect every candidate param in `ucands` used boxed in `stk` into `acc` (either `bad` outside `er` or per-block `bm`).
pub fn xa_word_u64_mark_box(stk: Val, subst: Val, ucands: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let o = head(stk);
        let rem = tail(stk);
        if (!pairp(o)) {
            xa_word_u64_mark_box(rem, subst, ucands, acc)
        } else if al_eq(head(o), sym("var")) {
            let rv = xa_air_h2l_resolve_var(nth(1, o), subst, 0);
            xa_word_u64_mark_box(rem, subst, ucands, (if al_truthy(&(xa_sb_has_p(rv, ucands))) { xa_sb_put(rv, true, acc) } else { acc }))
        } else if al_eq(head(o), sym("blk-ref")) {
            xa_word_u64_mark_box(xa_append_fast(nth(2, o), rem), subst, ucands, acc)
        } else if al_eq(head(o), sym("sw-arm")) {
            xa_word_u64_mark_box(cons(nth(2, o), rem), subst, ucands, acc)
        } else {
            xa_word_u64_mark_box(rem, subst, ucands, acc)
        }
    }
}

/// Scan all blocks for uses of `ucands`, mirroring `xa-air-h2l-fp-scan-blks`: returns `(bad deps rets mat r1)`,
/// where `mat` maps each exit-region block name (`er[bn]`) to the candidates it uses boxed and `r1` maps each
/// single-value `(ret p)` block name to `p`, ready for `xa-air-h2l-fp-ev-bad`.
pub fn xa_word_u64_scan_puses(blocks: Val, b: Val, nb: Val, subst: Val, valtbl: Val, ucands: Val, kmap: Val, bpm: Val, er: Val, bad: Val, deps: Val, rets: Val, mat: Val, r1: Val) -> Val {
    if (b >= nb) {
        vec![bad, deps, rets, mat, r1]
    } else {
        let blk = al_vec_ref(blocks, b);
        let bn = xa_air_blk_name(blk);
        let is = xa_air_blk_insts(blk);
        let exit_p = xa_sb_has_p(bn, er);
        let bad1 = xa_word_u64_scan_puses_is(is, 0, is.len(), subst, valtbl, ucands, kmap, (if al_truthy(&(exit_p)) { HashMap::new() } else { bad }));
        let tm = xa_air_blk_term(blk);
        let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let ret1 = (
            (top == "ret") &&
            (pairp(targs) && (tail(targs).is_none() && al_eq(xa_air_v_op_tag(head(targs)), sym("var"))))
        );
        let rv = if al_truthy(&(ret1)) {
            xa_air_h2l_resolve_var(xa_air_v_op_arg1(head(targs)), subst, 0)
        } else {
            None
        };
        let r = (if tm.is_none() { cons(bad1, deps) } else { (if (al_truthy(&(ret1)) && al_truthy(&(xa_sb_has_p(rv, ucands)))) { cons(bad1, deps) } else { (if ((top == "jump") || (top == "br") || (top == "switch")) { xa_word_u64_scan_tm_ops(targs, subst, ucands, bpm, bad1, deps) } else { cons(xa_word_u64_mark_box(targs, subst, ucands, bad1), deps) }) }) });
        let bm = (if al_truthy(&(exit_p)) { head(r) } else { None });
        xa_word_u64_scan_puses(blocks, al_wrap((b + 1)), nb, subst, valtbl, ucands, kmap, bpm, er, (if al_truthy(&(exit_p)) { bad } else { head(r) }), tail(r), if (al_truthy(&(ret1)) && al_truthy(&(xa_sb_has_p(rv, ucands)))) {
            xa_sb_put(rv, true, rets)
        } else {
            rets
        }, (if (bm.is_none() || (bm.len() == 0)) { mat } else { xa_sb_put(bn, map_keys(bm), mat) }), if (al_truthy(&(ret1)) && al_truthy(&(xa_sb_has_p(rv, ucands)))) {
            xa_sb_put(bn, rv, r1)
        } else {
            r1
        })
    }
}

/// Scan instructions `insts[i..n-1]` for boxed uses of `ucands` (selected params are canonical `[0, 2^64-1]`, so
/// `'u1`, `'u2`, `'b2f`, and `'push` arg 2 consume them unboxed, while `'iset` requires signed and counts as boxed).
pub fn xa_word_u64_scan_puses_is(insts: Val, i: Val, n: Val, subst: Val, valtbl: Val, ucands: Val, kmap: Val, bad: Val) -> Val {
    if (i >= n) {
        bad
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let dsts = xa_air_inst_dsts(ins);
        let oargs = xa_air_inst_args(ins);
        let args = xa_air_h2l_subst_ops(oargs, subst);
        let ck = (if ((op == "h.check") &&
            al_truthy(&(xa_air_h2l_check_known_p(xa_air_v_op_arg1(nth(0, args)), nth(1, args), kmap)))) { sym("skip") } else { xa_word_u64_cons_kind(op, args, dsts, xa_air_inst_attrs(ins), valtbl) });
        let box_ops = (if (al_eq(ck, sym("skip")) ||
            al_eq(ck, sym("u1")) ||
            al_eq(ck, sym("u2")) ||
            al_eq(ck, sym("b2f"))) { None } else { (if al_eq(ck, sym("push")) { vec![nth(1, oargs)] } else { oargs }) });
        let nbad = (if box_ops.is_none() { bad } else { xa_word_u64_mark_box(box_ops, subst, ucands, bad) });
        xa_word_u64_scan_puses_is(insts, al_wrap((i + 1)), n, subst, valtbl, ucands, kmap, nbad)
    }
}

/// Walk terminator operands of `jump`/`br`/`switch` tracking `ucands` edge dependencies and boxed uses.
pub fn xa_word_u64_scan_tm_ops(ops: Val, subst: Val, ucands: Val, bpm: Val, bad: Val, deps: Val) -> Val {
    if ops.is_none() {
        cons(bad, deps)
    } else {
        let o = head(ops);
        if (pairp(o) && al_eq(head(o), sym("blk-ref"))) {
            let r = xa_word_u64_scan_edge_deps(nth(2, o), xa_sb_get_val(nth(1, o), bpm), subst, ucands, bad, deps);
            xa_word_u64_scan_tm_ops(tail(ops), subst, ucands, bpm, head(r), tail(r))
        } else if (pairp(o) && al_eq(head(o), sym("sw-arm"))) {
            xa_word_u64_scan_tm_ops(cons(nth(2, o), tail(ops)), subst, ucands, bpm, bad, deps)
        } else {
            xa_word_u64_scan_tm_ops(tail(ops), subst, ucands, bpm, xa_word_u64_mark_box(vec![o], subst, ucands, bad), deps)
        }
    }
}

/// Walk one `blk-ref` edge's arguments against target params `qs`, adding `p -> q` deps for `ucands`.
pub fn xa_word_u64_scan_edge_deps(args: Val, qs: Val, subst: Val, ucands: Val, bad: Val, deps: Val) -> Val {
    if args.is_none() {
        cons(bad, deps)
    } else {
        let a = head(args);
        let q = (if pairp(qs) { head(qs) } else { None });
        let qnm = (if pairp(q) { nth(0, q) } else { None });
        if ((!qnm.is_none()) && al_truthy(&(xa_sb_has_p(qnm, ucands)))) {
            let rv = if al_eq(xa_air_v_op_tag(a), sym("var")) {
                xa_air_h2l_resolve_var(xa_air_v_op_arg1(a), subst, 0)
            } else {
                None
            };
            let nd = if ((!rv.is_none()) && al_truthy(&(xa_sb_has_p(rv, ucands)))) {
                xa_sb_put(rv, cons(qnm, xa_sb_get_val(rv, deps)), deps)
            } else {
                deps
            };
            xa_word_u64_scan_edge_deps(tail(args), tail(qs), subst, ucands, bad, nd)
        } else {
            xa_word_u64_scan_edge_deps(tail(args), (if pairp(qs) { tail(qs) } else { None }), subst, ucands, xa_word_u64_mark_box(vec![a], subst, ucands, bad), deps)
        }
    }
}

/// Filter exit-block `mat` lists (`bname -> list of params`) to only kept parameters in `kset`.
pub fn xa_word_u64_filter_umat(ks: Val, mat: Val, kset: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let bn = head(ks);
        let ps = xa_word_u64_filter_names(xa_sb_get_val(bn, mat), kset, None);
        xa_word_u64_filter_umat(tail(ks), mat, kset, (if ps.is_none() { acc } else { xa_sb_put(bn, ps, acc) }))
    }
}

/// Keep elements of `ps` present in `kset`.
pub fn xa_word_u64_filter_names(ps: Val, kset: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_word_u64_filter_names(tail(ps), kset, (if al_truthy(&(xa_sb_has_p(head(ps), kset))) { cons(head(ps), acc) } else { acc }))
    }
}

/// True when edge argument `a` entering a box-reaching parameter (`need`) preserves `eq` identity without a memo:
/// fixnum constant (`< 2^60`, immediate), another kept param, or an elided canonical producer (not in `mb`).
/// Rejects `>= 2^60` static BigInt constants and non-elided producers whose pre-existing heap box could be `eq`-compared.
pub fn xa_word_u64_eq_edge_ok_p(a: Val, subst: Val, canon_set: Val, kset: Val, mb: Val, valtbl: Val, blocks: Val, dkmap: Val) -> Val {
    let cc = xa_word_u64_const_canon(a, valtbl, blocks, dkmap);
    if al_eq(cc, sym("fix")) {
        true
    } else if al_eq(cc, sym("big")) {
        None
    } else if (!(al_eq(xa_air_v_op_tag(a), sym("var")))) {
        None
    } else {
        let rv = xa_air_h2l_resolve_var(xa_air_v_op_arg1(a), subst, 0);
        al_or(
            xa_sb_has_p(rv, kset),
            || if al_truthy(&(xa_sb_has_p(rv, canon_set))) {
                (!(al_truthy(&(xa_sb_has_p(rv, mb)))))
            } else {
                None
            }
        )
    }
}

/// True when every incoming edge at param index `j` passes an `eq`-safe argument.
pub fn xa_word_u64_eq_edges_ok(edges: Val, j: Val, subst: Val, canon_set: Val, kset: Val, mb: Val, valtbl: Val, blocks: Val, dkmap: Val) -> Val {
    if edges.is_none() {
        true
    } else if al_truthy(&(xa_word_u64_eq_edge_ok_p(nth(j, tail(head(edges))), subst, canon_set, kset, mb, valtbl, blocks, dkmap))) {
        xa_word_u64_eq_edges_ok(tail(edges), j, subst, canon_set, kset, mb, valtbl, blocks, dkmap)
    } else {
        None
    }
}

/// Prune any parameter in `need` (kept params reaching a box event) that receives an edge violating `eq`-identity.
pub fn xa_word_u64_eq_prune_blks(blocks: Val, b: Val, nb: Val, emap: Val, subst: Val, canon_set: Val, need: Val, kset: Val, mb: Val, valtbl: Val, dkmap: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(kset, chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let ps = xa_air_blk_params(blk);
        let edges = xa_sb_get_val(xa_air_blk_name(blk), emap);
        let r = if (pairp(ps) && pairp(edges)) {
            xa_word_u64_eq_prune_ps(ps, 0, edges, subst, canon_set, need, kset, mb, valtbl, blocks, dkmap, chg)
        } else {
            cons(kset, chg)
        };
        xa_word_u64_eq_prune_blks(blocks, al_wrap((b + 1)), nb, emap, subst, canon_set, need, head(r), mb, valtbl, dkmap, tail(r))
    }
}

/// Check parameters of one block against `need` and `eq`-safety.
pub fn xa_word_u64_eq_prune_ps(ps: Val, j: Val, edges: Val, subst: Val, canon_set: Val, need: Val, kset: Val, mb: Val, valtbl: Val, blocks: Val, dkmap: Val, chg: Val) -> Val {
    if ps.is_none() {
        cons(kset, chg)
    } else {
        let pnm = nth(0, head(ps));
        if ((!(al_truthy(&(xa_sb_has_p(pnm, need))))) ||
            (!(al_truthy(&(xa_sb_has_p(pnm, kset))))) ||
            al_truthy(&(xa_word_u64_eq_edges_ok(edges, j, subst, canon_set, kset, mb, valtbl, blocks, dkmap)))) {
            xa_word_u64_eq_prune_ps(tail(ps), al_wrap((j + 1)), edges, subst, canon_set, need, kset, mb, valtbl, blocks, dkmap, chg)
        } else {
            xa_word_u64_eq_prune_ps(tail(ps), al_wrap((j + 1)), edges, subst, canon_set, need, map_del(kset, pnm), mb, valtbl, blocks, dkmap, true)
        }
    }
}

/// Iterate `must-box` + `eq`-identity pruning to fixpoint; returns `(kset . mb)`.
pub fn xa_word_u64_eq_fix(blocks: Val, nb: Val, emap: Val, subst: Val, def_blk: Val, canon_set: Val, signed_set: Val, kmap: Val, bpm: Val, valtbl: Val, dkmap: Val, deps: Val, rets: Val, mat: Val, mbox: Val, kset: Val) -> Val {
    let mb = xa_word_u64_scan_elide(blocks, 0, nb, valtbl, subst, def_blk, canon_set, signed_set, kmap, kset, bpm, mbox);
    let need0 = xa_air_h2l_fp_mat_cands(map_keys(mat), mat, rets);
    let need = if (kset.len() == 0) {
        HashMap::new()
    } else {
        xa_air_h2l_fp_memo_fix(
            map_keys(kset),
            deps,
            kset,
            xa_air_h2l_fp_only_kept(map_keys(need0), kset, HashMap::new())
        )
    };
    let pr = if (need.len() == 0) {
        cons(kset, None)
    } else {
        xa_word_u64_eq_prune_blks(blocks, 1, nb, emap, subst, canon_set, need, kset, mb, valtbl, dkmap, None)
    };
    if al_truthy(&(tail(pr))) {
        xa_word_u64_eq_fix(blocks, nb, emap, subst, def_blk, canon_set, signed_set, kmap, bpm, valtbl, dkmap, deps, rets, mat, mbox, xa_air_h2l_fp_prune_fix(deps, head(pr)))
    } else {
        cons(kset, mb)
    }
}

/// Assign fresh raw `i64` parameter names for every selected `u64` parameter in `names`; returns `(uconv . st)`.
pub fn xa_word_u64_param_names(names: Val, uconv: Val, st: Val) -> Val {
    if names.is_none() {
        cons(uconv, st)
    } else {
        let rr = xa_air_h2l_fresh_val(st);
        xa_word_u64_param_names(tail(names), xa_sb_put(head(names), head(rr), uconv), tail(rr))
    }
}

/// Mark a `u64` consumer operand as `must-box` if it crosses back across blocks (`db > b`), aliases differently,
/// or lacks the required domain set (`req-set`: `canon-set` for `bits->f64`, `signed-set` for `i64-vec-set`, else nil).
pub fn xa_word_u64_mark_arg(opnd: Val, orig_op: Val, b: Val, def_blk: Val, req_set: Val, must_box: Val) -> Val {
    let mb0 = if (al_eq(xa_air_v_op_tag(orig_op), sym("var")) &&
            ((!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) ||
                (!(xa_air_v_op_arg1(orig_op) == xa_air_v_op_arg1(opnd))))) {
        xa_sb_put(xa_air_v_op_arg1(orig_op), true, must_box)
    } else {
        must_box
    };
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        mb0
    } else {
        let vn = xa_air_v_op_arg1(opnd);
        let db = xa_sb_get_val(vn, def_blk);
        if (db.is_none() ||
            (db > b) ||
            ((!req_set.is_none()) && (!(al_truthy(&(xa_sb_has_p(vn, req_set))))))) {
            xa_sb_put(vn, true, mb0)
        } else {
            mb0
        }
    }
}

/// Scan all instructions & terminators of `blocks[b..nb-1]` to compute `must-box` for `u64` box elision.
pub fn xa_word_u64_scan_elide(blocks: Val, b: Val, nb: Val, valtbl: Val, subst: Val, def_blk: Val, canon_set: Val, signed_set: Val, kmap: Val, uconv: Val, bpm: Val, must_box: Val) -> Val {
    if (b >= nb) {
        must_box
    } else {
        let blk = al_vec_ref(blocks, b);
        let is = xa_air_blk_insts(blk);
        let mb1 = xa_word_u64_scan_elide_is(is, 0, is.len(), b, valtbl, subst, def_blk, canon_set, signed_set, kmap, must_box);
        let tm = xa_air_blk_term(blk);
        let mb2 = (if tm.is_none() { mb1 } else { (if (uconv.len() == 0) { xa_air_h2l_mark_vars_stk(xa_air_term_args(tm), subst, mb1) } else { xa_air_h2l_fp_mark_term(xa_air_term_args(tm), b, subst, def_blk, uconv, bpm, mb1) }) });
        xa_word_u64_scan_elide(blocks, al_wrap((b + 1)), nb, valtbl, subst, def_blk, canon_set, signed_set, kmap, uconv, bpm, mb2)
    }
}

/// Scan one block's instructions `insts[i..n-1]` for non-`u64` or domain-mismatched uses of box-elidable producers.
pub fn xa_word_u64_scan_elide_is(insts: Val, i: Val, n: Val, b: Val, valtbl: Val, subst: Val, def_blk: Val, canon_set: Val, signed_set: Val, kmap: Val, must_box: Val) -> Val {
    if (i >= n) {
        must_box
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let dsts = xa_air_inst_dsts(ins);
        let oargs = xa_air_inst_args(ins);
        let args = xa_air_h2l_subst_ops(oargs, subst);
        let ck = (if ((op == "h.check") &&
            al_truthy(&(xa_air_h2l_check_known_p(xa_air_v_op_arg1(nth(0, args)), nth(1, args), kmap)))) { sym("skip") } else { xa_word_u64_cons_kind(op, args, dsts, xa_air_inst_attrs(ins), valtbl) });
        let nmb = (if al_eq(ck, sym("skip")) { must_box } else { (if al_eq(ck, sym("u1")) { xa_word_u64_mark_arg(nth(1, args), nth(1, oargs), b, def_blk, None, must_box) } else { (if al_eq(ck, sym("b2f")) { xa_word_u64_mark_arg(nth(1, args), nth(1, oargs), b, def_blk, canon_set, must_box) } else { (if al_eq(ck, sym("u2")) { xa_word_u64_mark_arg(nth(2, args), nth(2, oargs), b, def_blk, None, xa_word_u64_mark_arg(nth(1, args), nth(1, oargs), b, def_blk, None, must_box)) } else { (if al_eq(ck, sym("push")) { xa_word_u64_mark_arg(nth(2, args), nth(2, oargs), b, def_blk, None, xa_air_h2l_mark_vars_stk(vec![nth(1, oargs)], subst, must_box)) } else { (if al_eq(ck, sym("iset")) { xa_word_u64_mark_arg(nth(3, args), nth(3, oargs), b, def_blk, signed_set, xa_air_h2l_mark_vars_stk(vec![nth(1, oargs), nth(2, oargs)], subst, must_box)) } else { xa_air_h2l_mark_vars_stk(oargs, subst, must_box) }) }) }) }) }) });
        xa_word_u64_scan_elide_is(insts, al_wrap((i + 1)), n, b, valtbl, subst, def_blk, canon_set, signed_set, kmap, nmb)
    }
}

/// Resolve exit-region box events without memo parameters: unlike f64, u64 params carry no memo box, so every
/// `p -> q` edge in `er` propagates unboxed ancestry (empty `mat` to `fp-rdeps`) and any clashing final-region
/// candidate also stays boxed (empty `ercs` to `fp-mat-bad`).
pub fn xa_word_u64_ev_bad(us: Val, mat: Val, r1: Val, blocks: Val, nb: Val, blkidx: Val, bpm: Val, er: Val, subst: Val, cands: Val, pdef: Val, bad: Val) -> Val {
    let es = xa_air_h2l_fp_edges(blocks, 0, nb, subst, None);
    let ncap = xa_air_h2l_fp_set_add(map_keys(pdef), xa_air_h2l_fp_set_add(map_keys(cands), HashMap::new()));
    let cb = xa_air_h2l_fp_cand_blks(
        blocks,
        0,
        nb,
        cands,
        er,
        xa_air_h2l_merge_maps(map_keys(pdef), pdef, HashMap::new()),
        HashMap::new()
    );
    let anc = xa_air_h2l_fp_anc_map(
        xa_air_h2l_fp_evs_of(us, mat, r1, None),
        xa_air_h2l_fp_rdeps(es, bpm, er, cands, ncap, HashMap::new(), HashMap::new()),
        HashMap::new()
    );
    let al = xa_air_h2l_fp_al_fix(
        es,
        bpm,
        er,
        cands,
        ncap,
        head(cb),
        blkidx,
        nth(2, xa_air_opt_blks_pri(blocks, blkidx)),
        HashMap::new()
    );
    xa_air_h2l_fp_mat_bad(
        us,
        mat,
        r1,
        anc,
        al,
        cands,
        HashMap::new(),
        blocks,
        blkidx,
        er,
        cons(bad, HashMap::new())
    )
}

/// Analyze one AIR-H function for `u64` block-parameter unboxing and producer box elision; installs `elide-u64`
/// and `u64map` seed on `st` and returns `(up . st1)` where `up` is `(uconv bpm umat)` or nil.
pub fn xa_word_u64_init(blocks: Val, nb: Val, blkidx: Val, escan: Val, kmap: Val, subst: Val, valtbl: Val, dkmap: Val, has_reg: Val, fp_conv: Val, st: Val) -> Val {
    if (!(al_truthy(&(xa_word_u64_has_call_blks(blocks, 0, nb))))) {
        cons(None, st)
    } else {
        let pi = xa_word_u64_scan_prods(blocks, 0, nb, subst, kmap, valtbl, HashMap::new(), HashMap::new(), None, HashMap::new());
        let def_blk = nth(0, pi);
        let canon_set = nth(1, pi);
        let cands = nth(2, pi);
        let signed_set = nth(3, pi);
        let bpm = xa_air_h2l_fp_bparams(blocks, 0, nb, HashMap::new());
        let uc0 = if al_truthy(&(has_reg)) {
            HashMap::new()
        } else {
            xa_word_u64_param_cands(blocks, 1, nb, head(escan), tail(escan), fp_conv, HashMap::new())
        };
        let uc1 = if (uc0.len() == 0) {
            uc0
        } else {
            xa_word_u64_edge_fix(blocks, nb, head(escan), subst, def_blk, canon_set, uc0, valtbl, dkmap)
        };
        let sr = if (uc1.len() == 0) {
            vec![HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new()]
        } else {
            {
                let er = xa_air_h2l_fp_er(blocks, nb, tail(escan), HashMap::new());
                let ur = xa_word_u64_scan_puses(blocks, 0, nb, subst, valtbl, uc1, kmap, bpm, er, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
                let mat = nth(3, ur);
                let r1 = nth(4, ur);
                let us = map_keys(xa_air_h2l_fp_set_add(map_keys(r1), xa_air_h2l_fp_set_add(map_keys(mat), HashMap::new())));
                let bm = if us.is_none() {
                    cons(nth(0, ur), HashMap::new())
                } else {
                    xa_word_u64_ev_bad(us, mat, r1, blocks, nb, blkidx, bpm, er, subst, uc1, def_blk, nth(0, ur))
                };
                let k0 = xa_air_h2l_fp_prune_fix(
                    nth(1, ur),
                    xa_air_h2l_fp_keep(map_keys(uc1), head(bm), nth(1, ur), HashMap::new())
                );
                vec![k0, nth(1, ur), nth(2, ur), mat, tail(bm)]
            }
        };
        let eqr = xa_word_u64_eq_fix(blocks, nb, head(escan), subst, def_blk, canon_set, signed_set, kmap, bpm, valtbl, dkmap, nth(1, sr), nth(2, sr), nth(3, sr), nth(4, sr), nth(0, sr));
        let kset = head(eqr);
        let mb = tail(eqr);
        let umat = if (kset.len() == 0) {
            HashMap::new()
        } else {
            xa_word_u64_filter_umat(map_keys(nth(3, sr)), nth(3, sr), kset, HashMap::new())
        };
        let elide = xa_air_h2l_build_elide_set(cands, mb, HashMap::new());
        let st1 = xa_air_h2l_st_set_elideu64(st, elide);
        if (kset.len() == 0) {
            cons(None, st1)
        } else {
            let nr = xa_word_u64_param_names(map_keys(kset), HashMap::new(), st1);
            let uconv = head(nr);
            let st2 = xa_air_h2l_st_set_u64map(tail(nr), uconv);
            cons(vec![uconv, bpm, umat], st2)
        }
    }
}

/// Replace selected `u64` block parameters in `ps` with their raw `i64` parameter names.
pub fn xa_word_u64_block_params(ps: Val, uconv: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let raw = xa_sb_get_val(nth(0, p), uconv);
        xa_word_u64_block_params(tail(ps), uconv, cons((if raw.is_none() { p } else { vec![raw, "i64", None] }), acc))
    }
}

/// Helper for `xa-air-h2l-blks-loop`: apply both `fp` and `up` block parameter rewrites, open block `bname`,
/// and run exit-block materializations. Returns `(list st1 bvt)`.
pub fn xa_word_u64_blk_setup(bname: Val, bparams0: Val, battrs: Val, b: Val, fp: Val, up: Val, seed: Val, valtbl: Val, st: Val) -> Val {
    let bp1 = if fp.is_none() {
        bparams0
    } else {
        xa_air_h2l_fp_block_params(bparams0, nth(0, fp), None, None)
    };
    let bp2 = (if up.is_none() { bp1 } else { xa_word_u64_block_params(bp1, nth(0, up), None) });
    let st0 = xa_air_h2l_open_blk(bname, bp2, battrs, xa_air_h2l_vs_enter(b, st));
    let st1a = (if (b == 0) { xa_air_h2l_st_set_f64map(st0, seed) } else { st0 });
    let fmats = (if fp.is_none() { None } else { xa_sb_get_val(bname, nth(3, fp)) });
    let st1b = (if fmats.is_none() { st1a } else { xa_air_h2l_fp_mat_blk(fmats, nth(0, fp), st1a) });
    let umats = (if up.is_none() { None } else { xa_sb_get_val(bname, nth(2, up)) });
    let st1 = (if umats.is_none() { st1b } else { xa_word_u64_mat_blk(umats, nth(0, up), st1b) });
    let bvt1 = if fmats.is_none() {
        valtbl
    } else {
        xa_air_h2l_fp_mat_vt(fmats, xa_air_h2l_st_subst(st1), valtbl)
    };
    let bvt = if umats.is_none() {
        bvt1
    } else {
        xa_air_h2l_fp_mat_vt(umats, xa_air_h2l_st_subst(st1), bvt1)
    };
    vec![st1, bvt]
}

/// Materialize each `u64` parameter in `ps` once at the top of an exit block via `rt_w1d_u64_to_val`.
pub fn xa_word_u64_mat_blk(ps: Val, uconv: Val, st: Val) -> Val {
    if ps.is_none() {
        st
    } else {
        let p = head(ps);
        let raw = xa_sb_get_val(p, uconv);
        if raw.is_none() {
            xa_word_u64_mat_blk(tail(ps), uconv, st)
        } else {
            let br = xa_air_h2l_emit_fresh(
                "val",
                "call.rt",
                vec![vec![sym("imm-sym"), "rt_w1d_u64_to_val"], vec![sym("var"), raw]],
                st
            );
            let st1 = xa_air_h2l_st_set_subst(tail(br), xa_sb_put(p, head(br), xa_air_h2l_st_subst(tail(br))));
            let st2 = xa_air_h2l_st_set_u64map(st1, xa_sb_put(head(br), raw, xa_air_h2l_st_u64map(st1)));
            xa_word_u64_mat_blk(tail(ps), uconv, st2)
        }
    }
}

/// Produce a raw `i64` SSA variable for edge argument `a` entering an unboxed `u64` block parameter.
pub fn xa_word_u64_edge_arg(a: Val, uconv: Val, valtbl: Val, blocks: Val, st: Val) -> Val {
    let uv = if al_eq(xa_air_v_op_tag(a), sym("var")) {
        {
            let c = xa_sb_get_val(xa_air_v_op_arg1(a), uconv);
            if (!c.is_none()) {
                c
            } else {
                xa_word_u64_lookup(a, st)
            }
        }
    } else {
        None
    };
    if (!uv.is_none()) {
        cons(vec![sym("var"), uv], st)
    } else {
        let ci = xa_word_u64_const_i64(a, valtbl, blocks, xa_air_h2l_st_dkmap(st));
        if pairp(ci) {
            let vr = xa_air_h2l_emit_fresh("i64", "l.add", vec![vec![sym("imm-i"), tail(ci)], vec![sym("imm-i"), 0]], st);
            cons(vec![sym("var"), head(vr)], tail(vr))
        } else {
            let ur = xa_word_u64_unbox_op(a, a, xa_air_h2l_st_kmap(st), valtbl, blocks, st);
            if al_eq(xa_air_v_op_tag(head(ur)), sym("var")) {
                ur
            } else {
                let vr = xa_air_h2l_emit_fresh("i64", "l.add", vec![head(ur), vec![sym("imm-i"), 0]], tail(ur));
                cons(vec![sym("var"), head(vr)], tail(vr))
            }
        }
    }
}

/// Rewrite edge arguments `args` against original block parameters `qs` for selected `u64` params.
pub fn xa_word_u64_edge_args(args: Val, qs: Val, uconv: Val, valtbl: Val, blocks: Val, acc: Val, st: Val) -> Val {
    if args.is_none() {
        cons(reverse(acc), st)
    } else {
        let a = head(args);
        let q = (if pairp(qs) { head(qs) } else { None });
        if (pairp(q) && al_truthy(&(xa_sb_has_p(nth(0, q), uconv)))) {
            let r = xa_word_u64_edge_arg(a, uconv, valtbl, blocks, st);
            xa_word_u64_edge_args(tail(args), tail(qs), uconv, valtbl, blocks, cons(head(r), acc), tail(r))
        } else {
            xa_word_u64_edge_args(tail(args), (if pairp(qs) { tail(qs) } else { None }), uconv, valtbl, blocks, cons(a, acc), st)
        }
    }
}

/// Rewrite terminator operands `ops` targeting blocks with unboxed `u64` parameters.
pub fn xa_word_u64_term_ops(ops: Val, uconv: Val, bpm: Val, valtbl: Val, blocks: Val, acc: Val, st: Val) -> Val {
    if ops.is_none() {
        cons(reverse(acc), st)
    } else {
        let o = head(ops);
        if (pairp(o) && al_eq(head(o), sym("blk-ref"))) {
            let r = xa_word_u64_edge_args(nth(2, o), xa_sb_get_val(nth(1, o), bpm), uconv, valtbl, blocks, None, st);
            xa_word_u64_term_ops(tail(ops), uconv, bpm, valtbl, blocks, cons(vec![sym("blk-ref"), nth(1, o), head(r)], acc), tail(r))
        } else if (pairp(o) &&
            al_eq(head(o), sym("sw-arm")) &&
            pairp(nth(2, o)) &&
            al_eq(head(nth(2, o)), sym("blk-ref"))) {
            let b = nth(2, o);
            let r = xa_word_u64_edge_args(nth(2, b), xa_sb_get_val(nth(1, b), bpm), uconv, valtbl, blocks, None, st);
            xa_word_u64_term_ops(tail(ops), uconv, bpm, valtbl, blocks, cons(vec![sym("sw-arm"), nth(1, o), vec![sym("blk-ref"), nth(1, b), head(r)]], acc), tail(r))
        } else {
            xa_word_u64_term_ops(tail(ops), uconv, bpm, valtbl, blocks, cons(o, acc), st)
        }
    }
}

/// Close block with terminator `term` honoring both `fp` (unboxed f64 params) and `up` (unboxed u64 params).
pub fn xa_word_u64_close_both(term: Val, fp: Val, up: Val, valtbl: Val, blocks: Val, st: Val) -> Val {
    if term.is_none() {
        xa_air_h2l_close_blk(term, st)
    } else if up.is_none() {
        if fp.is_none() {
            xa_air_h2l_close_blk(term, st)
        } else {
            xa_air_h2l_fp_close(term, nth(0, fp), nth(2, fp), st)
        }
    } else {
        let uconv = nth(0, up);
        let ubpm = nth(1, up);
        let top = xa_air_term_op(term).to_string();
        let targs = xa_air_term_args(term);
        let src = xa_air_term_src(term);
        let tattrs = xa_air_term_attrs(term);
        let uraw = if ((top == "ret") &&
                pairp(targs) &&
                tail(targs).is_none() &&
                al_eq(xa_air_v_op_tag(head(targs)), sym("var"))) {
            xa_sb_get_val(xa_air_v_op_arg1(head(targs)), uconv)
        } else {
            None
        };
        if (!uraw.is_none()) {
            let br = xa_air_h2l_emit_fresh(
                "val",
                "call.rt",
                vec![vec![sym("imm-sym"), "rt_w1d_u64_to_val"], vec![sym("var"), uraw]],
                st
            );
            xa_air_h2l_close_blk(xa_air_mk_term("ret", vec![vec![sym("var"), head(br)]], src, tattrs), tail(br))
        } else if ((top == "jump") || (top == "br") || (top == "switch")) {
            let r = xa_word_u64_term_ops(targs, uconv, ubpm, valtbl, blocks, None, st);
            let t1 = xa_air_mk_term(xa_air_term_op(term), head(r), src, tattrs);
            if fp.is_none() {
                xa_air_h2l_close_blk(t1, tail(r))
            } else {
                xa_air_h2l_fp_close(t1, nth(0, fp), nth(2, fp), tail(r))
            }
        } else {
            if fp.is_none() {
                xa_air_h2l_close_blk(term, st)
            } else {
                xa_air_h2l_fp_close(term, nth(0, fp), nth(2, fp), st)
            }
        }
    }
}

/// Obtain a raw `i64` operand (`(var r)` or `(imm-i c)`) for `u64` argument `x-op`: reuses `u64map` (0 insns),
/// compile-time integer constant (0 insns), proven fixnum (`sar 3`, 1 insn), or tag-0 fast path + cold
/// `rt_w1d_val_to_low_u64`. Returns `(operand . st)`.
pub fn xa_word_u64_unbox_op(x_op: Val, orig_op: Val, kmap: Val, valtbl: Val, blocks: Val, st: Val) -> Val {
    let uv = xa_word_u64_lookup(x_op, st);
    if (!uv.is_none()) {
        cons(vec![sym("var"), uv], st)
    } else {
        let ci = xa_word_u64_const_i64(x_op, valtbl, blocks, xa_air_h2l_st_dkmap(st));
        if pairp(ci) {
            cons(vec![sym("imm-i"), tail(ci)], st)
        } else if (al_truthy(&(xa_air_h2l_op_is_kind_p(orig_op, kmap, "fix"))) ||
            al_truthy(&(xa_air_h2l_op_is_kind_p(x_op, kmap, "fix"))) ||
            al_truthy(&(xa_air_h2l_op_known_fix_p(x_op, valtbl, blocks)))) {
            let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x_op], st);
            let sr = xa_air_h2l_emit_fresh(
                "i64",
                "l.sar",
                vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 3]],
                tail(wr)
            );
            cons(vec![sym("var"), head(sr)], tail(sr))
        } else {
            let src = xa_air_h2l_st_src(st);
            let brf = xa_air_h2l_fresh_blk(st);
            let brs = xa_air_h2l_fresh_blk(tail(brf));
            let brj = xa_air_h2l_fresh_blk(tail(brs));
            let jv = xa_air_h2l_fresh_val(tail(brj));
            let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x_op], tail(jv));
            let tg = xa_air_h2l_emit_fresh(
                "i64",
                "l.and",
                vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
                tail(wr)
            );
            let is0 = xa_air_h2l_emit_fresh(
                "b1",
                "l.eq",
                vec![vec![sym("var"), head(tg)], vec![sym("imm-i"), 0]],
                tail(tg)
            );
            let s1 = xa_air_h2l_close_blk(
                xa_air_h2l_br_term(head(is0), head(brf), None, head(brs), None, src),
                tail(is0)
            );
            let sr = xa_air_h2l_emit_fresh(
                "i64",
                "l.sar",
                vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 3]],
                xa_air_h2l_open_blk(head(brf), None, None, s1)
            );
            let s2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(brj), vec![head(sr)], src), tail(sr));
            let cr = xa_air_h2l_emit_fresh(
                "i64",
                "call.rt",
                vec![vec![sym("imm-sym"), "rt_w1d_val_to_low_u64"], x_op],
                xa_air_h2l_open_blk(head(brs), None, vec!["cold"], s2)
            );
            let s3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(brj), vec![head(cr)], src), tail(cr));
            cons(
                vec![sym("var"), head(jv)],
                xa_air_h2l_open_blk(head(brj), vec![vec![head(jv), "i64", None]], None, s3)
            )
        }
    }
}

/// Ensure `opnd` is an `i64` variable (materializing an immediate once if needed for ops requiring a `var`).
pub fn xa_word_u64_as_var(opnd: Val, st: Val) -> Val {
    if al_eq(xa_air_v_op_tag(opnd), sym("var")) {
        cons(xa_air_v_op_arg1(opnd), st)
    } else {
        xa_air_h2l_emit_fresh("i64", "l.add", vec![opnd, vec![sym("imm-i"), 0]], st)
    }
}

/// Record raw `i64` `rvar` in `u64map` under `dst` and skip boxing when `dst` is in `elide-u64`; else box to
/// fixnum (when `fix-safe-p` guarantees `< 2^60`), signed `rt_w1d_i64_to_val`, or unsigned `rt_w1d_u64_to_val`.
pub fn xa_word_u64_box_to(rvar: Val, dst: Val, fix_safe_p: Val, signed_p: Val, st: Val) -> Val {
    let st1 = xa_word_u64_put_map(dst, rvar, signed_p, st);
    if al_truthy(&(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st1)))) {
        st1
    } else if al_truthy(&(fix_safe_p)) {
        let sh = xa_air_h2l_emit_fresh("i64", "l.shl", vec![vec![sym("var"), rvar], vec![sym("imm-i"), 3]], st1);
        xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(sh)]],
            vec![vec!["tag0", true]],
            tail(sh)
        )
    } else {
        let rt = (if al_truthy(&(signed_p)) { "rt_w1d_i64_to_val" } else { "rt_w1d_u64_to_val" });
        xa_air_h2l_emit_dst(
            dst,
            "val",
            "call.rt",
            vec![vec![sym("imm-sym"), rt], vec![sym("var"), rvar]],
            None,
            st1
        )
    }
}

/// True when `rt_b_u64_*` binary op `lop` on raw operands `oa`, `ob` provably yields a result in `[0, 2^60 - 1]`.
pub fn xa_word_u64_bin_fixsafe_p(lop: Val, oa: Val, ob: Val) -> Val {
    if ((lop == "l.and") && al_eq(xa_air_v_op_tag(ob), sym("imm-i"))) {
        let m = xa_air_v_op_arg1(ob);
        ((m >= 0) && (m < 1152921504606846976))
    } else if ((lop == "l.shr") && al_eq(xa_air_v_op_tag(ob), sym("imm-i"))) {
        let k = al_mod(xa_air_v_op_arg1(ob), 64);
        (k >= 4)
    } else {
        None
    }
}

/// Emit inline 64-bit rotate (`rotl-p` = left, else right): constant count `1..63` emits the exact 3-instruction
/// `l.shl`/`l.shr`/`l.or` idiom matched to 1-insn `ror`/`EXTR`/`i64.rotl` on x86-64, AArch64 and Wasm32.
pub fn xa_word_u64_emit_rot(oa: Val, ob: Val, rotl_p: Val, dst: Val, st: Val) -> Val {
    if al_eq(xa_air_v_op_tag(ob), sym("imm-i")) {
        let k0 = al_mod(xa_air_v_op_arg1(ob), 64);
        let k = (if al_truthy(&(rotl_p)) { k0 } else { al_mod((64 - k0), 64) });
        if (k == 0) {
            let vr = xa_word_u64_as_var(oa, st);
            xa_word_u64_box_to(head(vr), dst, None, None, tail(vr))
        } else {
            let vr = xa_word_u64_as_var(oa, st);
            let xv = vec![sym("var"), head(vr)];
            let s1 = xa_air_h2l_emit_fresh("i64", "l.shl", vec![xv, vec![sym("imm-i"), k]], tail(vr));
            let s2 = xa_air_h2l_emit_fresh("i64", "l.shr", vec![xv, vec![sym("imm-i"), al_wrap((64 - k))]], tail(s1));
            let or1 = xa_air_h2l_emit_fresh(
                "i64",
                "l.or",
                vec![vec![sym("var"), head(s1)], vec![sym("var"), head(s2)]],
                tail(s2)
            );
            xa_word_u64_box_to(head(or1), dst, None, None, tail(or1))
        }
    } else {
        let vr = xa_word_u64_as_var(oa, st);
        let xv = vec![sym("var"), head(vr)];
        let k1 = xa_air_h2l_emit_fresh("i64", "l.and", vec![ob, vec![sym("imm-i"), 63]], tail(vr));
        let nk = xa_air_h2l_emit_fresh(
            "i64",
            "l.sub",
            vec![vec![sym("imm-i"), 0], vec![sym("var"), head(k1)]],
            tail(k1)
        );
        let s1 = xa_air_h2l_emit_fresh(
            "i64",
            (if al_truthy(&(rotl_p)) { "l.shl" } else { "l.shr" }),
            vec![xv, vec![sym("var"), head(k1)]],
            tail(nk)
        );
        let s2 = xa_air_h2l_emit_fresh(
            "i64",
            (if al_truthy(&(rotl_p)) { "l.shr" } else { "l.shl" }),
            vec![xv, vec![sym("var"), head(nk)]],
            tail(s1)
        );
        let or1 = xa_air_h2l_emit_fresh(
            "i64",
            "l.or",
            vec![vec![sym("var"), head(s1)], vec![sym("var"), head(s2)]],
            tail(s2)
        );
        xa_word_u64_box_to(head(or1), dst, None, None, tail(or1))
    }
}

/// Emit inline unsigned 64-bit div/rem (`l.udiv` / `l.urem`) with explicit `div0` trap unless divisor is a nonzero const.
pub fn xa_word_u64_emit_udiv(lop: Val, oa: Val, ob: Val, dst: Val, st: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(ob), sym("imm-i")) && (!(xa_air_v_op_arg1(ob) == 0))) {
        let rr = xa_air_h2l_emit_fresh("i64", lop, vec![oa, ob], st);
        xa_word_u64_box_to(head(rr), dst, None, None, tail(rr))
    } else {
        let src = xa_air_h2l_st_src(st);
        let nz = xa_air_h2l_emit_fresh("b1", "l.ne", vec![ob, vec![sym("imm-i"), 0]], st);
        let bro = xa_air_h2l_fresh_blk(tail(nz));
        let brt = xa_air_h2l_ensure_type_trap_blk("div0", src, tail(bro));
        let st1 = {
            let __th_1 = tail(brt);
            let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(nz), head(bro), None, head(brt), None, src), __th_1);
            let __th_3 = xa_air_h2l_finish_local_trap_blk("div0", head(brt), src, __th_2);
            xa_air_h2l_open_blk(head(bro), None, None, __th_3)
        };
        let rr = xa_air_h2l_emit_fresh("i64", lop, vec![oa, ob], st1);
        xa_word_u64_box_to(head(rr), dst, None, None, tail(rr))
    }
}

/// True when `call.rt` site `cname` is a `u64` builtin lowered inline by `xa-word-u64-emit`.
pub fn xa_word_u64_call_p(cname: Val, args: Val, dst: Val, valtbl: Val) -> Val {
    if (!dst.is_none()) {
        al_or(
            if al_truthy(&(xa_word_u64_rt1_p(cname))) {
                ((xa_list_len(args) == 2) && (xa_air_v_op_type(nth(1, args), valtbl) == "val"))
            } else {
                None
            },
            || if al_truthy(&(xa_word_u64_rt2_p(cname))) {
                (
                    (xa_list_len(args) == 3) &&
                    (
                        (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
                        (xa_air_v_op_type(nth(2, args), valtbl) == "val")
                    )
                )
            } else {
                None
            }
        )
    } else {
        None
    }
}

/// Lower any inline `u64` builtin (`u64`, `u64->i64`, `u64+`..`u64>=`) directly to native AIR-L `i64` ops.
pub fn xa_word_u64_emit(cname: Val, args: Val, orig_args: Val, kmap: Val, valtbl: Val, blocks: Val, dst: Val, st: Val) -> Val {
    if al_truthy(&(xa_word_u64_rt1_p(cname))) {
        let ra = xa_word_u64_unbox_op(nth(1, args), nth(1, orig_args), kmap, valtbl, blocks, st);
        let oa = head(ra);
        let st1 = tail(ra);
        if (cname == "rt_b_u64") {
            if (al_eq(xa_air_v_op_tag(oa), sym("imm-i")) &&
                (xa_air_v_op_arg1(oa) >= 0) &&
                (xa_air_v_op_arg1(oa) <= 1152921504606846975) &&
                (!(al_truthy(&(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st1))))))) {
                xa_air_h2l_emit_dst(dst, "val", "h.const", vec![oa], None, st1)
            } else {
                let vr = xa_word_u64_as_var(oa, st1);
                xa_word_u64_box_to(head(vr), dst, None, None, tail(vr))
            }
        } else if (cname == "rt_b_u64_to_i64") {
            if (al_eq(xa_air_v_op_tag(oa), sym("imm-i")) &&
                al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(oa)))) &&
                (!(al_truthy(&(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st1))))))) {
                xa_air_h2l_emit_dst(dst, "val", "h.const", vec![oa], None, st1)
            } else {
                let vr = xa_word_u64_as_var(oa, st1);
                xa_word_u64_box_to(head(vr), dst, None, true, tail(vr))
            }
        } else if (cname == "rt_b_u64_not") {
            let rr = xa_air_h2l_emit_fresh("i64", "l.not", vec![oa], st1);
            xa_word_u64_box_to(head(rr), dst, None, None, tail(rr))
        } else {
            let rr = xa_air_h2l_emit_fresh("i64", "l.bswap", vec![oa], st1);
            xa_word_u64_box_to(head(rr), dst, None, None, tail(rr))
        }
    } else {
        let ra = xa_word_u64_unbox_op(nth(1, args), nth(1, orig_args), kmap, valtbl, blocks, st);
        let rb = xa_word_u64_unbox_op(nth(2, args), nth(2, orig_args), kmap, valtbl, blocks, tail(ra));
        let oa0 = head(ra);
        let ob0 = head(rb);
        let st2 = tail(rb);
        let blop = xa_word_u64_bin_lop(cname);
        let clop = xa_word_u64_cmp_lop(cname);
        if (!blop.is_none()) {
            let comm = xa_str_in(blop, "l.add", "l.mul", "l.umulh", "l.and", "l.or", "l.xor");
            let sw = if al_truthy(&(comm)) {
                (al_eq(xa_air_v_op_tag(oa0), sym("imm-i")) && (!(al_eq(xa_air_v_op_tag(ob0), sym("imm-i")))))
            } else {
                None
            };
            let oa = (if al_truthy(&(sw)) { ob0 } else { oa0 });
            let ob = (if al_truthy(&(sw)) { oa0 } else { ob0 });
            let rr = xa_air_h2l_emit_fresh("i64", blop, vec![oa, ob], st2);
            xa_word_u64_box_to(head(rr), dst, xa_word_u64_bin_fixsafe_p(blop, oa, ob), None, tail(rr))
        } else if (!clop.is_none()) {
            let cr = xa_air_h2l_emit_fresh("b1", clop, vec![oa0, ob0], st2);
            let tv = xa_air_h2l_emit_fresh("val", "h.const", vec![vec![sym("imm-t")]], tail(cr));
            let nv = xa_air_h2l_emit_fresh("val", "h.const", vec![vec![sym("imm-nil")]], tail(tv));
            xa_air_h2l_emit_dst(
                dst,
                "val",
                "l.select",
                vec![vec![sym("var"), head(cr)], vec![sym("var"), head(tv)], vec![sym("var"), head(nv)]],
                None,
                tail(nv)
            )
        } else if ((cname == "rt_b_u64_rotl") || (cname == "rt_b_u64_rotr")) {
            xa_word_u64_emit_rot(oa0, ob0, (cname == "rt_b_u64_rotl"), dst, st2)
        } else if ((cname == "rt_b_u64_div") || (cname == "rt_b_u64_rem")) {
            xa_word_u64_emit_udiv((if (cname == "rt_b_u64_div") { "l.udiv" } else { "l.urem" }), oa0, ob0, dst, st2)
        } else {
            let cop = (if (cname == "rt_b_u64_add_carry") { "l.add.c" } else { "l.sub.c" });
            let sv = xa_air_h2l_fresh_val(st2);
            let cv = xa_air_h2l_fresh_val(tail(sv));
            let s3 = xa_air_h2l_emit(
                vec![vec![head(sv), "i64"], vec![head(cv), "b1"]],
                cop,
                vec![oa0, ob0],
                None,
                tail(cv)
            );
            let zr = xa_air_h2l_emit_fresh(
                "i64",
                "l.zext",
                vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(cv)]],
                s3
            );
            xa_word_u64_box_to(head(zr), dst, true, None, tail(zr))
        }
    }
}

/// Format an AIR-L i64 operand (`var` or `imm-i`) into a canonical key string for intra-block carry CSE, or nil.
// local
fn xa_word_l_op_key(op: Val) -> Val {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("var")) {
        concat("v:", xa_air_v_op_arg1(op).to_string())
    } else if al_eq(tg, sym("imm-i")) {
        concat("i:", number_to_string(xa_air_v_op_arg1(op)))
    } else {
        None
    }
}

/// Lexicographic string `<` helper (Stage-0 compliant) for commutative operand-key ordering.
// local
fn xa_word_l_str_lt(a: Val, b: Val, i: i64, na: i64, nb: i64) -> Val {
    if (i >= na) {
        (na < nb)
    } else if (i >= nb) {
        None
    } else {
        let ca = al_at(a, i);
        let cb = al_at(b, i);
        if (ca < cb) {
            true
        } else if (ca > cb) {
            None
        } else {
            xa_word_l_str_lt(a, b, al_wrap((i + 1)), na, nb)
        }
    }
}

/// Canonical key for `(l.add|l.add.c a b)` (commutative) or `(l.sub|l.sub.c a b)` (ordered), or nil.
// local
fn xa_word_l_addc_key(add_p: Val, a0: Val, a1: Val) -> Val {
    let k0 = xa_word_l_op_key(a0);
    let k1 = xa_word_l_op_key(a1);
    if (k0.is_none() || k1.is_none()) {
        None
    } else if (al_truthy(&(add_p)) && al_truthy(&(xa_word_l_str_lt(k1, k0, 0, k1.len(), k0.len())))) {
        concat("a|", concat(k1, concat("|", k0)))
    } else {
        concat((if al_truthy(&(add_p)) { "a|" } else { "s|" }), concat(k0, concat("|", k1)))
    }
}

/// True when `vn` is referenced by any instruction operand in `insts[i..hi)`.
// local
fn xa_word_l_var_used_in_p(insts: Vec<Val>, i: i64, hi: i64, vn: Val) -> Val {
    if (i >= hi) {
        None
    } else if al_truthy(&(xa_word_l_ops_has_var_p(xa_air_inst_args(al_vec_ref(insts, i)), vn))) {
        true
    } else {
        xa_word_l_var_used_in_p(insts, al_wrap((i + 1)), hi, vn)
    }
}

/// True when operand list `ops` contains `(var vn)`.
pub fn xa_word_l_ops_has_var_p(ops: Val, vn: Val) -> Val {
    if ops.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) && (xa_air_v_op_arg1(head(ops)) == vn)) {
        true
    } else {
        xa_word_l_ops_has_var_p(tail(ops), vn)
    }
}

/// Zero-alloc scan: true when block vector contains any `l.add.c` or `l.sub.c` instruction.
// local
fn xa_word_l_has_addc_insts_p(insts: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let op = (xa_air_inst_op(al_vec_ref(insts, i))).to_string();
        if ((op == "l.add.c") || (op == "l.sub.c")) {
            true
        } else {
            xa_word_l_has_addc_insts_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Zero-alloc scan across blocks `b..nb-1` for any `l.add.c` or `l.sub.c` instruction.
// local
fn xa_word_l_has_addc_blks_p(blocks: Vec<Val>, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&({
        let is = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_word_l_has_addc_insts_p(is, 0, is.len())
    })) {
        true
    } else {
        xa_word_l_has_addc_blks_p(blocks, al_wrap((b + 1)), nb)
    }
}

/// Scan one block `insts[i..n)` for redundant `l.add`/`l.add.c` and `l.sub`/`l.sub.c` pairs sharing operands.
/// Returns `(drop-m repl-m subst chg)` where `drop-m` maps deleted indices and `repl-m` maps moved `l.add.c` indices.
// local
fn xa_word_l_cse_addc_scan(insts: Vec<Val>, i: i64, n: i64, add_m: Val, avail_m: Val, drop_m: Val, repl_m: Val, subst: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![drop_m, repl_m, subst, chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        if (((op == "l.add") || (op == "l.sub")) &&
            pairp(dsts) &&
            tail(dsts).is_none() &&
            (xa_air_v_dst_type(head(dsts)).to_string() == "i64") &&
            xa_air_inst_facts(ins).is_none() &&
            (xa_list_len(args) == 2)) {
            let dn = xa_air_v_dst_name(head(dsts));
            let k = xa_word_l_addc_key((op == "l.add"), nth(0, args), nth(1, args));
            let av = (if k.is_none() { None } else { avail_m.get(k) });
            if (!av.is_none()) {
                xa_word_l_cse_addc_scan(insts, al_wrap((i + 1)), n, add_m, avail_m, map_put(drop_m, i, true), repl_m, map_put(subst, dn, vec![sym("var"), av]), true)
            } else if (!k.is_none()) {
                xa_word_l_cse_addc_scan(insts, al_wrap((i + 1)), n, map_put(add_m, k, cons(i, dn)), avail_m, drop_m, repl_m, subst, chg)
            } else {
                xa_word_l_cse_addc_scan(insts, al_wrap((i + 1)), n, add_m, avail_m, drop_m, repl_m, subst, chg)
            }
        } else if (((op == "l.add.c") || (op == "l.sub.c")) &&
            pairp(dsts) &&
            pairp(tail(dsts)) &&
            tail(tail(dsts)).is_none() &&
            ((xa_air_v_dst_type(nth(0, dsts))).to_string() == "i64") &&
            (xa_list_len(args) == 2)) {
            let s2 = xa_air_v_dst_name(nth(0, dsts));
            let k = xa_word_l_addc_key((op == "l.add.c"), nth(0, args), nth(1, args));
            let prev = (if k.is_none() { None } else { add_m.get(k) });
            if prev.is_none() {
                xa_word_l_cse_addc_scan(insts, al_wrap((i + 1)), n, add_m, (if k.is_none() { avail_m } else { map_put(avail_m, k, s2) }), drop_m, repl_m, subst, chg)
            } else {
                let j = head(prev);
                let s1 = tail(prev);
                let add1 = map_del(add_m, k);
                if (!(al_truthy(&(xa_word_l_var_used_in_p(insts, al_wrap((j + 1)), i, s1))))) {
                    xa_word_l_cse_addc_scan(insts, al_wrap((i + 1)), n, add1, map_put(avail_m, k, s2), map_put(drop_m, j, true), repl_m, map_put(subst, s1, vec![sym("var"), s2]), true)
                } else {
                    let moved = xa_air_mk_inst(
                        vec![vec![s1, "i64"], nth(1, dsts)],
                        op,
                        args,
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    );
                    xa_word_l_cse_addc_scan(insts, al_wrap((i + 1)), n, add1, map_put(avail_m, k, s1), map_put(drop_m, i, true), map_put(repl_m, j, moved), map_put(subst, s2, vec![sym("var"), s1]), true)
                }
            }
        } else {
            xa_word_l_cse_addc_scan(insts, al_wrap((i + 1)), n, add_m, avail_m, drop_m, repl_m, subst, chg)
        }
    }
}

/// Rebuild one block's instructions after `xa-word-l-cse-addc-scan`.
// local
fn xa_word_l_cse_addc_rebuild(insts: Vec<Val>, i: i64, n: i64, drop_m: Val, repl_m: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else if drop_m.contains_key(i) {
        xa_word_l_cse_addc_rebuild(insts, al_wrap((i + 1)), n, drop_m, repl_m, acc)
    } else if repl_m.contains_key(i) {
        xa_word_l_cse_addc_rebuild(insts, al_wrap((i + 1)), n, drop_m, repl_m, cons(repl_m.get(i), acc))
    } else {
        xa_word_l_cse_addc_rebuild(insts, al_wrap((i + 1)), n, drop_m, repl_m, cons(al_vec_ref(insts, i), acc))
    }
}

/// Walk blocks `b..nb-1`, fusing redundant `l.add`+`l.add.c` and `l.sub`+`l.sub.c` pairs in place.
// local
fn xa_word_l_cse_addc_blks(blocks: Vec<Val>, b: i64, nb: i64, subst: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blocks }), subst, chg]
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ni = insts.len();
        let sr = if al_truthy(&(xa_word_l_has_addc_insts_p(insts, 0, ni))) {
            xa_word_l_cse_addc_scan(insts, 0, ni, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), subst, None)
        } else {
            vec![HashMap::new(), HashMap::new(), subst, None]
        };
        if al_truthy(&(nth(3, sr))) {
            let nblk = xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_word_l_cse_addc_rebuild(insts, 0, ni, nth(0, sr), nth(1, sr), None),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            );
            xa_word_l_cse_addc_blks(blocks, al_wrap((b + 1)), nb, nth(2, sr), cons(nblk, acc), true)
        } else {
            xa_word_l_cse_addc_blks(blocks, al_wrap((b + 1)), nb, subst, cons(blk, acc), chg)
        }
    }
}

/// Function-level CSE pass eliminating duplicate `l.add`/`l.sub` paired with `l.add.c`/`l.sub.c` on the same operands.
pub fn xa_word_l_cse_addc_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    if (!(al_truthy(&(xa_word_l_has_addc_blks_p(blocks, 0, nb))))) {
        fn_
    } else {
        let r = xa_word_l_cse_addc_blks(blocks, 0, nb, HashMap::new(), None, None);
        if (!(al_truthy(&(nth(2, r))))) {
            fn_
        } else {
            let bs0 = nth(0, r);
            let sub = nth(1, r);
            let bs1 = (if (sub.len() == 0) { bs0 } else { xa_air_opt_apply_subst_blks(bs0, 0, bs0.len(), sub, None) });
            xa_air_opt_rebuild_fn(fn_, bs1)
        }
    }
}

/// Strength-reduce `l.umulh` on constant operands: exact constant fold, 0/1 -> 0, or 2^k (1..63) -> `l.shr x (64 - k)`.
/// Returns `(list 'const rv)`, `(list 'shr x-op shift)`, or nil.
pub fn xa_word_l_sr_umulh(a0: Val, a1: Val, ca: Val, cb: Val) -> Val {
    if ((!ca.is_none()) &&
        (!cb.is_none()) &&
        al_truthy(&(xa_air_opt_kb_word_p(tail(ca)))) &&
        al_truthy(&(xa_air_opt_kb_word_p(tail(cb))))) {
        let ua = xa_air_opt_u64_wrap(tail(ca));
        let ub = xa_air_opt_u64_wrap(tail(cb));
        vec![sym("const"), xa_air_opt_i64_wrap(al_div((ua * ub), 18446744073709551616i128))]
    } else if (((!cb.is_none()) && al_truthy(&(xa_air_opt_kb_word_p(tail(cb))))) ||
        ((!ca.is_none()) && al_truthy(&(xa_air_opt_kb_word_p(tail(ca)))))) {
        let right_p = (if (!cb.is_none()) { xa_air_opt_kb_word_p(tail(cb)) } else { None });
        let x_op = (if al_truthy(&(right_p)) { a0 } else { a1 });
        let uc = xa_air_opt_u64_wrap((if al_truthy(&(right_p)) { tail(cb) } else { tail(ca) }));
        if ((uc == 0) || (uc == 1)) {
            vec![sym("const"), 0]
        } else {
            let k = xa_air_opt_u64_pow2_exp(uc);
            if ((k >= 1) && (k <= 63)) {
                vec![sym("shr"), x_op, al_wrap((64 - k))]
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Fold `(l.loadx (type T) base (l.add idx (i k)) (i sc) [(i d)])` to `(l.loadx (type T) base idx (i sc) (i k*sc+d))`
/// whenever `def-m` proves `idx + k` and `0 <= k*sc + d <= 2^31 - 1` (valid on x86-64, AArch64 and Wasm32).
pub fn xa_word_l_fold_loadx_add(dsts: Val, args: Val, facts: Val, isrc: Val, attrs: Val, def_m: Val) -> Val {
    let n = xa_list_len(args);
    if ((n < 4) ||
        (n > 5) ||
        (!(al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(3, args)), sym("imm-i"))))) {
        None
    } else {
        let di = def_m.get(xa_air_v_op_arg1(nth(2, args)));
        if (di.is_none() ||
            (!(al_eq(head(di), sym("add-imm")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(1, di)), sym("var"))))) {
            None
        } else {
            let k = nth(2, di);
            let sc = xa_air_v_op_arg1(nth(3, args));
            let d = if (n == 5) {
                if al_eq(xa_air_v_op_tag(nth(4, args)), sym("imm-i")) {
                    xa_air_v_op_arg1(nth(4, args))
                } else {
                    None
                }
            } else {
                0
            };
            if (d.is_none() ||
                (!numberp(k)) ||
                f64p(k) ||
                (!numberp(sc)) ||
                (sc < 1) ||
                (sc > 8) ||
                (k < -268435456) ||
                (k > 268435456)) {
                None
            } else {
                let comb = ((k * sc) + d);
                if ((comb >= 0) && (comb <= 2147483647)) {
                    xa_air_mk_inst(
                        dsts,
                        "l.loadx",
                        vec![nth(0, args), nth(1, args), nth(1, di), nth(3, args), vec![sym("imm-i"), comb]],
                        facts,
                        isrc,
                        attrs
                    )
                } else {
                    None
                }
            }
        }
    }
}

/// Check whether every incoming edge slot `j` passes either `(var pname)` or one agreeing `(imm-i K)` constant.
/// Returns `(list 'imm-i K)` when all non-self incoming values match, or nil.
pub fn xa_word_l_sc_check_imm(edges: Val, j: Val, pname: Val, rep: Val) -> Val {
    if edges.is_none() {
        rep
    } else {
        let arg = nth(j, head(edges));
        let tg = xa_air_v_op_tag(arg);
        if (al_eq(tg, sym("var")) && (xa_air_v_op_arg1(arg) == pname)) {
            xa_word_l_sc_check_imm(tail(edges), j, pname, rep)
        } else if al_eq(tg, sym("imm-i")) {
            if rep.is_none() {
                xa_word_l_sc_check_imm(tail(edges), j, pname, arg)
            } else if (rep == arg) {
                xa_word_l_sc_check_imm(tail(edges), j, pname, rep)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Strength-reduction step for `l.umulh` inside `xa-air-opt-l-sr-insts`: folds constant pairs, 0/1 -> 0, or 2^k -> `l.shr`.
pub fn xa_word_l_sr_umulh_step(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext1: Val, tmp_id: Val, acc: Val, chg: Val, acc_keep: Val, nchg_keep: Val, d0: Val, dsts: Val, a0: Val, a1: Val, ca: Val, cb: Val, facts: Val, isrc: Val, attrs: Val, fit61_m: Val, alloc_m: Val, fstore1: Val) -> Val {
    let ur = xa_word_l_sr_umulh(a0, a1, ca, cb);
    if ur.is_none() {
        xa_air_opt_l_sr_insts(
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
    } else if al_eq(head(ur), sym("const")) {
        let rv = nth(1, ur);
        let nins = xa_air_mk_inst(
            dsts,
            "l.add",
            vec![vec![sym("imm-i"), rv], vec![sym("imm-i"), 0]],
            facts,
            isrc,
            attrs
        );
        let nsubst = map_put(subst, d0, vec![sym("imm-i"), rv]);
        let nci64 = map_put(ci64_m, d0, rv);
        let ntag0 = (if (al_mod(rv, 8) == 0) { map_put(tag0_m, d0, true) } else { tag0_m });
        let nfit = (if al_truthy(&(xa_air_l_fixnum_fits(rv))) { map_put(fit61_m, d0, true) } else { fit61_m });
        xa_air_opt_l_sr_insts(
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
            vec![nfit, alloc_m, fstore1],
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
            true
        )
    } else {
        let nins = xa_air_mk_inst(dsts, "l.shr", vec![nth(1, ur), vec![sym("imm-i"), nth(2, ur)]], facts, isrc, attrs);
        xa_air_opt_l_sr_insts(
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
            xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
            true
        )
    }
}

/// Reject replacing a block parameter carrying a `(kind K)` or `(tag T)` fact with an AIR-H `h.check` or
/// `h.refine` dst whose SSA name H2L may substitute back to its unrefined operand (erasing the fact before AIR-L).
// local
fn xa_word_l_sc_hcheck_loss_p(pfacts: Val, vfacts: Val, ve: Val) -> Val {
    if (xa_list_len(ve) >= 6) {
        if al_truthy(&({
                let op = (nth(5, ve)).to_string();
                ((op == "h.check") || (op == "h.refine"))
            })) {
            al_or(
                xa_air_opt_tags_has_p(pfacts, "kind"),
                || al_or(
                    xa_air_opt_tags_has_p(pfacts, "tag"),
                    || al_or(xa_air_opt_tags_has_p(vfacts, "kind"), || xa_air_opt_tags_has_p(vfacts, "tag"))
                )
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Resolve one block parameter `p` to an invariant dominating `'var` or an agreeing `'imm-i` constant (for raw `i64`
/// params without facts), or nil if non-trivial.
pub fn xa_word_l_sc_resolve_param(pname: Val, pty: Val, pfacts: Val, vfacts: Val, edges: Val, j: Val, bp_set: Val, b_rpo: Val, rpo_num: Val, valtbl: Val, orig_blocks: Val, mut_m: Val, subst: Val) -> Val {
    if (al_truthy(&(xa_air_opt_l_sc_protected_fact_p(pfacts))) ||
        al_truthy(&(xa_air_opt_l_sc_protected_fact_p(vfacts)))) {
        None
    } else {
        let rep = xa_air_opt_l_sc_check_param(edges, j, pname, None);
        if ((!rep.is_none()) && (!bp_set.contains_key(rep))) {
            let root_op = xa_air_opt_subst_resolve(vec![sym("var"), rep], subst, 0);
            let root_nm = (if (pairp(root_op) && al_eq(head(root_op), sym("var"))) { head(tail(root_op)) } else { None });
            let ve = if ((!root_nm.is_none()) && (!bp_set.contains_key(root_nm))) {
                valtbl.get(root_nm)
            } else {
                None
            };
            let def_rpo = (if ve.is_none() { None } else { xa_air_opt_rn_get(rpo_num, nth(3, ve)) });
            if ((!ve.is_none()) &&
                (!def_rpo.is_none()) &&
                (def_rpo < b_rpo) &&
                al_truthy(&(xa_air_type_eq_p(pty, nth(1, ve)))) &&
                al_truthy(&(xa_air_opt_l_sc_facts_compat_p(pfacts, nth(2, ve)))) &&
                al_truthy(&(xa_air_opt_l_sc_facts_compat_p(vfacts, nth(2, ve)))) &&
                (!(al_truthy(&(xa_air_opt_tags_has_p(nth(2, ve), "unique"))))) &&
                (!(al_truthy(&(xa_air_opt_tags_has_p(nth(2, ve), "young"))))) &&
                (!(al_truthy(&(xa_word_l_sc_hcheck_loss_p(pfacts, vfacts, ve))))) &&
                al_truthy(&(xa_air_opt_l_sc_imm_ok_p(pname, root_nm, ve, valtbl, orig_blocks, mut_m)))) {
                root_op
            } else if (pairp(root_op) &&
                al_eq(head(root_op), sym("imm-i")) &&
                (pty.to_string() == "i64") &&
                pfacts.is_none() &&
                vfacts.is_none()) {
                root_op
            } else {
                None
            }
        } else if ((pty.to_string() == "i64") && pfacts.is_none() && vfacts.is_none()) {
            xa_word_l_sc_check_imm(edges, j, pname, None)
        } else {
            None
        }
    }
}

/// Track constant fixnum pass-through for `call.rt rt_b_u64` (`[0, 2^60 - 1]`) and `rt_b_u64_to_i64` in AIR-H caller
/// constant propagation (`xa-air-opt-kd-caller-consts`).
pub fn xa_word_kd_caller_u64_const(dn: Val, args: Val, cm: Val) -> Val {
    if (!(pairp(args) &&
        pairp(tail(args)) &&
        tail(tail(args)).is_none() &&
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
        al_eq(xa_air_v_op_tag(head(tail(args))), sym("var")))) {
        cm
    } else {
        let nm = xa_air_v_op_arg1(head(args)).to_string();
        let r = cm.get(xa_air_v_op_arg1(head(tail(args))));
        if (pairp(r) &&
            (head(r) == tail(r)) &&
            (al_mod(head(r), 8) == 0) &&
            ((nm == "rt_b_u64_to_i64") ||
                ((nm == "rt_b_u64") && (head(r) >= 0) && (head(r) <= 9223372036854775800)))) {
            map_put(cm, dn, r)
        } else {
            cm
        }
    }
}

