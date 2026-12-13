// [Alien pure view (ts) | 185 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a: any, b: any) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a: any, b: any): any => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a: any, b: any): any { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s: any): any { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out: number[] = [];
  for (const ch of s) {
    const c = ch.codePointAt(0)!;
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i: any): number { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v: any, i: any): any { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Builtin table partition for the word builtins, consulted by xa-builtin-info-b, -fx and -st after their own
 * entries: `(arity direct-rt-label closure-rt-label)`, or nil for any other name.
 */
export function xaWordBuiltinInfo(name: unknown): unknown {
  if (al_equal(name, "bytes-u16-at")) {
    return [2n, "rt_b_bytes_u16_at", "rt_clo_bytes_u16_at"];
  } else if (al_equal(name, "bytes-u56-at")) {
    return [2n, "rt_b_bytes_u56_at", "rt_clo_bytes_u56_at"];
  } else if (al_equal(name, "bytes-u16be-at")) {
    return [2n, "rt_b_bytes_u16be_at", "rt_clo_bytes_u16be_at"];
  } else if (al_equal(name, "bytes-u32be-at")) {
    return [2n, "rt_b_bytes_u32be_at", "rt_clo_bytes_u32be_at"];
  } else if (al_equal(name, "fxmulhi")) {
    return [2n, "rt_b_fxmulhi", "rt_clo_fxmulhi"];
  } else if (al_equal(name, "strbuf-push-u16!")) {
    return [2n, "rt_b_strbuf_push_u16", "rt_clo_strbuf_push_u16"];
  } else if (al_equal(name, "strbuf-push-u32!")) {
    return [2n, "rt_b_strbuf_push_u32", "rt_clo_strbuf_push_u32"];
  } else if (al_equal(name, "strbuf-push-u56!")) {
    return [2n, "rt_b_strbuf_push_u56", "rt_clo_strbuf_push_u56"];
  } else if (al_equal(name, "strbuf-push-u64!")) {
    return [2n, "rt_b_strbuf_push_u64", "rt_clo_strbuf_push_u64"];
  } else if (al_equal(name, "bytes-f64-at")) {
    return [2n, "rt_b_bytes_f64_at", "rt_clo_bytes_f64_at"];
  } else if (al_equal(name, "bytes-f32-at")) {
    return [2n, "rt_b_bytes_f32_at", "rt_clo_bytes_f32_at"];
  } else if (al_equal(name, "bytes-f64be-at")) {
    return [2n, "rt_b_bytes_f64be_at", "rt_clo_bytes_f64be_at"];
  } else if (al_equal(name, "f64-vec-make")) {
    return [2n, "rt_b_f64_vec_make", "rt_clo_f64_vec_make"];
  } else if (al_equal(name, "vec-make")) {
    return [2n, "rt_b_vec_make", "rt_clo_vec_make"];
  } else if (al_equal(name, "bytes-ascii-upcase")) {
    return [1n, "rt_b_bytes_ascii_upcase", "rt_clo_bytes_ascii_upcase"];
  } else if (al_equal(name, "bytes-ascii-downcase")) {
    return [1n, "rt_b_bytes_ascii_downcase", "rt_clo_bytes_ascii_downcase"];
  } else if (al_equal(name, "bytes-xxh32")) {
    return [4n, "rt_b_bytes_xxh32", "rt_clo_bytes_xxh32"];
  } else if (al_equal(name, "bytes-xxh64")) {
    return [4n, "rt_b_bytes_xxh64", "rt_clo_bytes_xxh64"];
  } else if (al_equal(name, "bytes-xxh64-low")) {
    return [4n, "rt_b_bytes_xxh64_low", "rt_clo_bytes_xxh64_low"];
  } else if (al_equal(name, "strbuf-push-f64!")) {
    return [2n, "rt_b_strbuf_push_f64", "rt_clo_strbuf_push_f64"];
  } else if (al_equal(name, "strbuf-push-f32!")) {
    return [2n, "rt_b_strbuf_push_f32", "rt_clo_strbuf_push_f32"];
  } else if (al_equal(name, "bytes-aes128-ecb-block")) {
    return [2n, "rt_b_bytes_aes128_ecb_block", "rt_clo_bytes_aes128_ecb_block"];
  } else if (al_equal(name, "bytes-aes256-ecb-block")) {
    return [2n, "rt_b_bytes_aes256_ecb_block", "rt_clo_bytes_aes256_ecb_block"];
  } else if (al_equal(name, "bytes-aes128-ecb-decrypt-block")) {
    return [2n, "rt_b_bytes_aes128_ecb_decrypt_block", "rt_clo_bytes_aes128_ecb_decrypt_block"];
  } else if (al_equal(name, "bytes-aes256-ecb-decrypt-block")) {
    return [2n, "rt_b_bytes_aes256_ecb_decrypt_block", "rt_clo_bytes_aes256_ecb_decrypt_block"];
  } else if (al_equal(name, "bytes-aes128-cbc-mac")) {
    return [3n, "rt_b_bytes_aes128_cbc_mac", "rt_clo_bytes_aes128_cbc_mac"];
  } else if (al_equal(name, "bytes-aes128-ctr32be")) {
    return [3n, "rt_b_bytes_aes128_ctr32be", "rt_clo_bytes_aes128_ctr32be"];
  } else if (al_equal(name, "bytes-aes128-gcm-seal")) {
    return [4n, "rt_b_bytes_aes128_gcm_seal", "rt_clo_bytes_aes128_gcm_seal"];
  } else if (al_equal(name, "bytes-aes128-gcm-open")) {
    return [4n, "rt_b_bytes_aes128_gcm_open", "rt_clo_bytes_aes128_gcm_open"];
  } else if (al_equal(name, "bytes-aes256-gcm-seal")) {
    return [4n, "rt_b_bytes_aes256_gcm_seal", "rt_clo_bytes_aes256_gcm_seal"];
  } else if (al_equal(name, "bytes-aes256-gcm-open")) {
    return [4n, "rt_b_bytes_aes256_gcm_open", "rt_clo_bytes_aes256_gcm_open"];
  } else if (al_equal(name, "bytes-aes128-gcm-seal-iv")) {
    return [4n, "rt_b_bytes_aes128_gcm_seal_iv", "rt_clo_bytes_aes128_gcm_seal_iv"];
  } else if (al_equal(name, "bytes-aes128-gcm-open-iv")) {
    return [4n, "rt_b_bytes_aes128_gcm_open_iv", "rt_clo_bytes_aes128_gcm_open_iv"];
  } else if (al_equal(name, "bytes-aes256-gcm-seal-iv")) {
    return [4n, "rt_b_bytes_aes256_gcm_seal_iv", "rt_clo_bytes_aes256_gcm_seal_iv"];
  } else if (al_equal(name, "bytes-aes256-gcm-open-iv")) {
    return [4n, "rt_b_bytes_aes256_gcm_open_iv", "rt_clo_bytes_aes256_gcm_open_iv"];
  } else if (al_equal(name, "bytes-chacha20-poly1305-seal")) {
    return [4n, "rt_b_bytes_chacha20_poly1305_seal", "rt_clo_bytes_chacha20_poly1305_seal"];
  } else if (al_equal(name, "bytes-chacha20-poly1305-open")) {
    return [4n, "rt_b_bytes_chacha20_poly1305_open", "rt_clo_bytes_chacha20_poly1305_open"];
  } else if (al_equal(name, "bytes-aes256-gcm-siv-seal")) {
    return [4n, "rt_b_bytes_aes256_gcm_siv_seal", "rt_clo_bytes_aes256_gcm_siv_seal"];
  } else if (al_equal(name, "bytes-aes256-gcm-siv-open")) {
    return [4n, "rt_b_bytes_aes256_gcm_siv_open", "rt_clo_bytes_aes256_gcm_siv_open"];
  } else if (al_equal(name, "secret-slot-from-bytes")) {
    return [1n, "rt_b_secret_slot_from_bytes", "rt_clo_secret_slot_from_bytes"];
  } else if (al_equal(name, "secret-slot-from-ffi")) {
    return [2n, "rt_b_secret_slot_from_ffi", "rt_clo_secret_slot_from_ffi"];
  } else if (al_equal(name, "secret-slot-random")) {
    return [1n, "rt_b_secret_slot_random", "rt_clo_secret_slot_random"];
  } else if (al_equal(name, "secret-slot-len")) {
    return [1n, "rt_b_secret_slot_len", "rt_clo_secret_slot_len"];
  } else if (al_equal(name, "secret-slot-live-p")) {
    return [1n, "rt_b_secret_slot_live_p", "rt_clo_secret_slot_live_p"];
  } else if (al_equal(name, "secret-slot-slice")) {
    return [3n, "rt_b_secret_slot_slice", "rt_clo_secret_slot_slice"];
  } else if (al_equal(name, "secret-slot-concat")) {
    return [2n, "rt_b_secret_slot_concat", "rt_clo_secret_slot_concat"];
  } else if (al_equal(name, "secret-slot-wipe!")) {
    return [1n, "rt_b_secret_slot_wipe", "rt_clo_secret_slot_wipe"];
  } else if (al_equal(name, "secret-slot-aead-seal")) {
    return [5n, "rt_b_secret_slot_aead_seal", "rt_clo_secret_slot_aead_seal"];
  } else if (al_equal(name, "secret-slot-aead-open")) {
    return [5n, "rt_b_secret_slot_aead_open", "rt_clo_secret_slot_aead_open"];
  } else if (al_equal(name, "secret-slot-aead-seal-into")) {
    return [7n, "rt_b_secret_slot_aead_seal_into", "rt_clo_secret_slot_aead_seal_into"];
  } else if (al_equal(name, "secret-slot-aead-open-into")) {
    return [7n, "rt_b_secret_slot_aead_open_into", "rt_clo_secret_slot_aead_open_into"];
  } else if (al_equal(name, "secret-slot-tls13-seal")) {
    return [5n, "rt_b_secret_slot_tls13_seal", "rt_clo_secret_slot_tls13_seal"];
  } else if (al_equal(name, "secret-slot-tls13-open")) {
    return [4n, "rt_b_secret_slot_tls13_open", "rt_clo_secret_slot_tls13_open"];
  } else if (al_equal(name, "secret-slot-hmac-into")) {
    return [3n, "rt_b_secret_slot_hmac_into", "rt_clo_secret_slot_hmac_into"];
  } else if (al_equal(name, "secret-slot-hkdf-expand")) {
    return [4n, "rt_b_secret_slot_hkdf_expand", "rt_clo_secret_slot_hkdf_expand"];
  } else if (al_equal(name, "secret-slot-hkdf-iv12")) {
    return [3n, "rt_b_secret_slot_hkdf_iv12", "rt_clo_secret_slot_hkdf_iv12"];
  } else if (al_equal(name, "secret-slot-aes128-ecb")) {
    return [2n, "rt_b_secret_slot_aes128_ecb", "rt_clo_secret_slot_aes128_ecb"];
  } else if (al_equal(name, "secret-slot-ct-eq")) {
    return [2n, "rt_b_secret_slot_ct_eq", "rt_clo_secret_slot_ct_eq"];
  } else if (al_equal(name, "bytes-keccak-f1600")) {
    return [1n, "rt_b_bytes_keccak_f1600", "rt_clo_bytes_keccak_f1600"];
  } else if (al_equal(name, "bytes-sha512")) {
    return [1n, "rt_b_bytes_sha512", "rt_clo_bytes_sha512"];
  } else if (al_equal(name, "bytes-sha384")) {
    return [1n, "rt_b_bytes_sha384", "rt_clo_bytes_sha384"];
  } else if (al_equal(name, "bytes-sha1")) {
    return [1n, "rt_b_bytes_sha1", "rt_clo_bytes_sha1"];
  } else if (al_equal(name, "bytes-hmac-sha1")) {
    return [2n, "rt_b_bytes_hmac_sha1", "rt_clo_bytes_hmac_sha1"];
  } else if (al_equal(name, "bytes-hmac-sha256-init")) {
    return [1n, "rt_b_bytes_hmac_sha256_init", "rt_clo_bytes_hmac_sha256_init"];
  } else if (al_equal(name, "bytes-hmac-sha256-mac")) {
    return [2n, "rt_b_bytes_hmac_sha256_mac", "rt_clo_bytes_hmac_sha256_mac"];
  } else if (al_equal(name, "bytes-sha256-midstate")) {
    return [1n, "rt_b_bytes_sha256_midstate", "rt_clo_bytes_sha256_midstate"];
  } else if (al_equal(name, "bytes-sha256-from-midstate")) {
    return [5n, "rt_b_bytes_sha256_from_midstate", "rt_clo_bytes_sha256_from_midstate"];
  } else if (al_equal(name, "bytes-sha256-slice")) {
    return [4n, "rt_b_bytes_sha256_slice", "rt_clo_bytes_sha256_slice"];
  } else if (al_equal(name, "bytes-blake2b")) {
    return [3n, "rt_b_bytes_blake2b", "rt_clo_bytes_blake2b"];
  } else if (al_equal(name, "bytes-blake2b-param")) {
    return [5n, "rt_b_bytes_blake2b_param", "rt_clo_bytes_blake2b_param"];
  } else if (al_equal(name, "bytes-modexp-ct")) {
    return [3n, "rt_b_bytes_modexp_ct", "rt_clo_bytes_modexp_ct"];
  } else if (al_equal(name, "bytes-keccak-absorb")) {
    return [3n, "rt_b_bytes_keccak_absorb", "rt_clo_bytes_keccak_absorb"];
  } else if (al_equal(name, "bytes-keccak-sponge")) {
    return [4n, "rt_b_bytes_keccak_sponge", "rt_clo_bytes_keccak_sponge"];
  } else if (al_equal(name, "bytes-keccak-f1600-4x")) {
    return [1n, "rt_b_bytes_keccak_f1600_4x", "rt_clo_bytes_keccak_f1600_4x"];
  } else if (al_equal(name, "bytes-keccak-xof4x")) {
    return [4n, "rt_b_bytes_keccak_xof4x", "rt_clo_bytes_keccak_xof4x"];
  } else if (al_equal(name, "f64->bits")) {
    return [1n, "rt_b_f64_to_bits", "rt_clo_f64_to_bits"];
  } else if (al_equal(name, "bits->f64")) {
    return [1n, "rt_b_bits_to_f64", "rt_clo_bits_to_f64"];
  } else if (al_equal(name, "f16-bits->f32")) {
    return [1n, "rt_b_f16_bits_to_f32", "rt_clo_f16_bits_to_f32"];
  } else if (al_equal(name, "f32->f16-bits")) {
    return [1n, "rt_b_f32_to_f16_bits", "rt_clo_f32_to_f16_bits"];
  } else if (al_equal(name, "i64-popcnt")) {
    return [1n, "rt_b_i64_popcnt", "rt_clo_i64_popcnt"];
  } else if (al_equal(name, "i64-ctz")) {
    return [1n, "rt_b_i64_ctz", "rt_clo_i64_ctz"];
  } else if (al_equal(name, "i64-clz")) {
    return [1n, "rt_b_i64_clz", "rt_clo_i64_clz"];
  } else if (al_equal(name, "crc32-ieee-str")) {
    return [4n, "rt_b_crc32_ieee_str", "rt_clo_crc32_ieee_str"];
  } else if (al_equal(name, "crc32-ieee-u8-vec")) {
    return [4n, "rt_b_crc32_ieee_u8_vec", "rt_clo_crc32_ieee_u8_vec"];
  } else if (al_equal(name, "adler32-update")) {
    return [4n, "rt_b_adler32_update", "rt_clo_adler32_update"];
  } else if (al_equal(name, "adler32-combine")) {
    return [3n, "rt_b_adler32_combine", "rt_clo_adler32_combine"];
  } else if (al_equal(name, "u64")) {
    return [1n, "rt_b_u64", "rt_clo_u64"];
  } else if (al_equal(name, "u64->i64")) {
    return [1n, "rt_b_u64_to_i64", "rt_clo_u64_to_i64"];
  } else if (al_equal(name, "u64-not")) {
    return [1n, "rt_b_u64_not", "rt_clo_u64_not"];
  } else if (al_equal(name, "u64-bswap")) {
    return [1n, "rt_b_u64_bswap", "rt_clo_u64_bswap"];
  } else if (al_equal(name, "u64+")) {
    return [2n, "rt_b_u64_add", "rt_clo_u64_add"];
  } else if (al_equal(name, "u64-")) {
    return [2n, "rt_b_u64_sub", "rt_clo_u64_sub"];
  } else if (al_equal(name, "u64*")) {
    return [2n, "rt_b_u64_mul", "rt_clo_u64_mul"];
  } else if (al_equal(name, "u64-mulhi")) {
    return [2n, "rt_b_u64_mulhi", "rt_clo_u64_mulhi"];
  } else if (al_equal(name, "u64-div")) {
    return [2n, "rt_b_u64_div", "rt_clo_u64_div"];
  } else if (al_equal(name, "u64-rem")) {
    return [2n, "rt_b_u64_rem", "rt_clo_u64_rem"];
  } else if (al_equal(name, "u64-add-carry")) {
    return [2n, "rt_b_u64_add_carry", "rt_clo_u64_add_carry"];
  } else if (al_equal(name, "u64-sub-borrow")) {
    return [2n, "rt_b_u64_sub_borrow", "rt_clo_u64_sub_borrow"];
  } else if (al_equal(name, "u64-and")) {
    return [2n, "rt_b_u64_and", "rt_clo_u64_and"];
  } else if (al_equal(name, "u64-or")) {
    return [2n, "rt_b_u64_or", "rt_clo_u64_or"];
  } else if (al_equal(name, "u64-xor")) {
    return [2n, "rt_b_u64_xor", "rt_clo_u64_xor"];
  } else if (al_equal(name, "u64-shl")) {
    return [2n, "rt_b_u64_shl", "rt_clo_u64_shl"];
  } else if (al_equal(name, "u64-shr")) {
    return [2n, "rt_b_u64_shr", "rt_clo_u64_shr"];
  } else if (al_equal(name, "u64-sar")) {
    return [2n, "rt_b_u64_sar", "rt_clo_u64_sar"];
  } else if (al_equal(name, "u64-rotl")) {
    return [2n, "rt_b_u64_rotl", "rt_clo_u64_rotl"];
  } else if (al_equal(name, "u64-rotr")) {
    return [2n, "rt_b_u64_rotr", "rt_clo_u64_rotr"];
  } else if (al_equal(name, "u64=")) {
    return [2n, "rt_b_u64_eq", "rt_clo_u64_eq"];
  } else if (al_equal(name, "u64<")) {
    return [2n, "rt_b_u64_lt", "rt_clo_u64_lt"];
  } else if (al_equal(name, "u64<=")) {
    return [2n, "rt_b_u64_le", "rt_clo_u64_le"];
  } else if (al_equal(name, "u64>")) {
    return [2n, "rt_b_u64_gt", "rt_clo_u64_gt"];
  } else if (al_equal(name, "u64>=")) {
    return [2n, "rt_b_u64_ge", "rt_clo_u64_ge"];
  } else {
    return null;
  }
}

/** The strbuf integer appends: two arguments, builder first, returning the builder (an affine update for FBIP). */
export function xaWordPushP(hn: unknown): unknown {
  return xaStrIn(hn, "strbuf-push-u16!", "strbuf-push-u32!", "strbuf-push-u56!", "strbuf-push-u64!");
}

/**
 * The strbuf float appends, shaped like the integer ones: the 8 IEEE-754 bytes of a number as f64, or the 4 of its
 * single rounding.
 */
export function xaWordPushfP(hn: unknown): unknown {
  return xaStrIn(hn, "strbuf-push-f64!", "strbuf-push-f32!");
}

/**
 * Pure two-argument word builtins (the existing `bytes-u32-at` included) that never allocate and always return a
 * fixnum (static type `i64`).
 */
export function xaWordPure2P(hn: unknown): unknown {
  return xaStrIn(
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
  );
}

/** The float string loads: little-endian f64, little-endian f32 widened to f64 and big-endian f64. */
export function xaWordF64loadP(hn: unknown): unknown {
  return xaStrIn(hn, "bytes-f64-at", "bytes-f32-at", "bytes-f64be-at");
}

/** The ASCII case maps, each returning its argument itself when no byte changes. */
export function xaWordCaseP(hn: unknown): unknown {
  return xaStrIn(hn, "bytes-ascii-upcase", "bytes-ascii-downcase");
}

/** The range hashes `(s start end seed)`: XXH32, the exact XXH64 and the low 32 bits of the XXH64. */
export function xaWordXxhP(hn: unknown): unknown {
  return xaStrIn(hn, "bytes-xxh32", "bytes-xxh64", "bytes-xxh64-low");
}

/** The 4-argument AEAD seal/open builtins `(key nonce aad data)`. */
export function xaWordAead4P(hn: unknown): unknown {
  return xaStrIn(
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
  );
}

/**
 * The Keccak builtins `(bytes-keccak-f1600 st)`, `(bytes-keccak-absorb msg rate ds)`,
 * `(bytes-keccak-sponge msg rate ds outlen)` and the 4-way `(bytes-keccak-f1600-4x st4)` and
 * `(bytes-keccak-xof4x msgs rate ds outlen)`, keyed by their exact arity.
 */
export function xaWordKeccakP(hn: unknown, argc: unknown): unknown {
  if (al_equal(hn, "bytes-keccak-f1600")) {
    return al_equal(argc, 1n);
  } else if (al_equal(hn, "bytes-keccak-absorb")) {
    return al_equal(argc, 3n);
  } else if (al_equal(hn, "bytes-keccak-sponge")) {
    return al_equal(argc, 4n);
  } else if (al_equal(hn, "bytes-keccak-f1600-4x")) {
    return al_equal(argc, 1n);
  } else if (al_equal(hn, "bytes-keccak-xof4x")) {
    return al_equal(argc, 4n);
  } else {
    return null;
  }
}

/** The one-argument SHA-2 builtins `(bytes-sha512 s)` and `(bytes-sha384 s)`. */
export function xaWordSha512P(hn: unknown): unknown {
  return xaStrIn(hn, "bytes-sha512", "bytes-sha384");
}

/** The RFC 7693 BLAKE2b builtins `(bytes-blake2b data out-len key)` and `(bytes-blake2b-param data out-len key salt personal)`. */
export function xaWordBlake2bP(hn: unknown, argc: unknown): unknown {
  if (al_equal(hn, "bytes-blake2b")) {
    return al_equal(argc, 3n);
  } else if (al_equal(hn, "bytes-blake2b-param")) {
    return al_equal(argc, 5n);
  } else {
    return null;
  }
}

/** The FIPS 180-4 SHA-1 and RFC 2104 HMAC-SHA1 builtins `(bytes-sha1 data)` and `(bytes-hmac-sha1 key msg)`. */
export function xaWordSha1P(hn: unknown, argc: unknown): unknown {
  if (al_equal(hn, "bytes-sha1")) {
    return al_equal(argc, 1n);
  } else if (al_equal(hn, "bytes-hmac-sha1")) {
    return al_equal(argc, 2n);
  } else {
    return null;
  }
}

/**
 * The keyed HMAC-SHA256 and SHA-256 midstate/slice builtins `(bytes-hmac-sha256-init key)`, `(bytes-hmac-sha256-mac state64 msg)`,
 * `(bytes-sha256-midstate blk)`, `(bytes-sha256-from-midstate st32 hdr msg prefix-bytes out-len)`, and `(bytes-sha256-slice hdr data off len)`.
 */
export function xaWordHmacKeyedP(hn: unknown, argc: unknown): unknown {
  if (al_equal(hn, "bytes-hmac-sha256-init")) {
    return al_equal(argc, 1n);
  } else if (al_equal(hn, "bytes-hmac-sha256-mac")) {
    return al_equal(argc, 2n);
  } else if (al_equal(hn, "bytes-sha256-midstate")) {
    return al_equal(argc, 1n);
  } else if (al_equal(hn, "bytes-sha256-from-midstate")) {
    return al_equal(argc, 5n);
  } else if (al_equal(hn, "bytes-sha256-slice")) {
    return al_equal(argc, 4n);
  } else {
    return null;
  }
}

/** The constant-time Montgomery modular exponentiation builtin `(bytes-modexp-ct base exp mod)`. */
export function xaWordModexpP(hn: unknown, argc: unknown): unknown {
  return (al_equal(hn, "bytes-modexp-ct") && al_equal(argc, 3n));
}

/**
 * Static return type of a wave-2 or wave-3 builtin call (0 when unknown): f64 for the float loads, an f64-vec for
 * f64-vec-make, a vec for vec-make, a string for the ASCII case maps and AEAD seals/ECB, a fixnum for XXH32 and the
 * XXH64 low word, an int for XXH64, and for the IEEE-754 bit casts an int (`f64->bits`, a BigInt from 2^60 up) or an
 * f64 (`bits->f64`).
 */
export function xaWordRetType(hn: unknown, argc: unknown): unknown {
  if ((al_equal(argc, 2n) && al_truthy(xaWordF64loadP(hn)))) {
    return "f64";
  } else if ((al_equal(argc, 2n) && al_equal(hn, "f64-vec-make"))) {
    return "f64-vec";
  } else if ((al_equal(argc, 2n) && al_equal(hn, "vec-make"))) {
    return "vec";
  } else if ((al_equal(argc, 2n) &&
    al_truthy(xaStrIn(
      hn,
      "bytes-aes128-ecb-block",
      "bytes-aes256-ecb-block",
      "bytes-aes128-ecb-decrypt-block",
      "bytes-aes256-ecb-decrypt-block"
    )))) {
    return "str";
  } else if ((al_equal(argc, 3n) && al_truthy(xaStrIn(hn, "bytes-aes128-cbc-mac", "bytes-aes128-ctr32be")))) {
    return "str";
  } else if ((al_equal(argc, 1n) && al_truthy(xaWordCaseP(hn)))) {
    return "str";
  } else if ((al_equal(argc, 4n) && al_truthy(xaWordXxhP(hn)))) {
    if (al_equal(hn, "bytes-xxh64")) {
      return "int";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 4n) &&
    al_truthy(xaStrIn(
      hn,
      "bytes-aes128-gcm-seal",
      "bytes-aes256-gcm-seal",
      "bytes-aes128-gcm-seal-iv",
      "bytes-aes256-gcm-seal-iv",
      "bytes-chacha20-poly1305-seal",
      "bytes-aes256-gcm-siv-seal"
    )))) {
    return "str";
  } else if ((al_equal(argc, 1n) &&
    al_truthy(xaStrIn(hn, "secret-slot-from-bytes", "secret-slot-random", "secret-slot-len")))) {
    return 1n;
  } else if ((al_equal(argc, 2n) && al_truthy(xaStrIn(hn, "secret-slot-concat", "secret-slot-from-ffi")))) {
    return 1n;
  } else if ((al_equal(argc, 3n) && al_equal(hn, "secret-slot-slice"))) {
    return 1n;
  } else if ((al_equal(argc, 5n) &&
    al_truthy(xaStrIn(hn, "secret-slot-aead-seal", "secret-slot-tls13-seal")))) {
    return "str";
  } else if ((al_equal(argc, 7n) && al_equal(hn, "secret-slot-aead-seal-into"))) {
    return "u8-vec";
  } else if ((al_equal(argc, 7n) && al_equal(hn, "secret-slot-aead-open-into"))) {
    return "opt:u8-vec";
  } else if ((al_equal(argc, 7n) && al_equal(hn, "i32-vec-argon2-fill-block"))) {
    return "i32-vec";
  } else if ((al_equal(argc, 6n) && al_equal(hn, "i32-vec-vp8l-xform"))) {
    return "i32-vec";
  } else if ((al_equal(argc, 5n) && al_equal(hn, "i32-vec-jpeg-idct8x8"))) {
    return "i32-vec";
  } else if ((al_equal(argc, 7n) && al_equal(hn, "i64-vec-jpeg-fdct8x8"))) {
    return "i64-vec";
  } else if ((al_equal(argc, 3n) && al_equal(hn, "secret-slot-hmac-into"))) {
    return 1n;
  } else if ((al_equal(argc, 4n) && al_equal(hn, "secret-slot-hkdf-expand"))) {
    return 1n;
  } else if ((al_equal(argc, 3n) && al_equal(hn, "secret-slot-hkdf-iv12"))) {
    return "str";
  } else if ((al_equal(argc, 2n) && al_equal(hn, "secret-slot-aes128-ecb"))) {
    return "str";
  } else if ((al_equal(argc, 1n) && al_equal(hn, "f64->bits"))) {
    return "int";
  } else if ((al_equal(argc, 1n) && al_truthy(xaStrIn(hn, "bits->f64", "f16-bits->f32")))) {
    return "f64";
  } else if ((al_equal(argc, 1n) && al_equal(hn, "f32->f16-bits"))) {
    return 1n;
  } else if ((al_equal(argc, 3n) && al_truthy(xaStrIn(hn, "f64-fma", "f32-fma")))) {
    return "f64";
  } else if (al_truthy(xaWordKeccakP(hn, argc))) {
    return "str";
  } else if ((al_equal(argc, 1n) && al_truthy(xaWordSha512P(hn)))) {
    return "str";
  } else if (al_truthy(xaWordBlake2bP(hn, argc))) {
    return "str";
  } else if (al_truthy(xaWordSha1P(hn, argc))) {
    return "str";
  } else if (al_truthy(xaWordHmacKeyedP(hn, argc))) {
    return "str";
  } else if (al_truthy(xaWordModexpP(hn, argc))) {
    return "str";
  } else if ((al_equal(argc, 4n) && al_truthy(xaStrIn(hn, "i64-vec-ntt", "i64-vec-pqmul", "i64-vec-ecc")))) {
    return "i64-vec";
  } else if (((al_equal(argc, 4n) &&
      al_truthy(xaStrIn(hn, "crc32-ieee-str", "crc32-ieee-u8-vec", "adler32-update"))) ||
    (al_equal(argc, 3n) && al_equal(hn, "adler32-combine")))) {
    return 1n;
  } else if ((al_equal(argc, 1n) && al_truthy(xaStrIn(hn, "u64", "u64->i64", "u64-not", "u64-bswap")))) {
    return "int";
  } else if ((al_equal(argc, 2n) &&
    al_truthy(xaStrIn(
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
    return "int";
  } else if ((al_equal(argc, 2n) && al_truthy(xaStrIn(hn, "u64-add-carry", "u64-sub-borrow")))) {
    return 1n;
  } else if ((al_equal(argc, 2n) && al_truthy(xaStrIn(hn, "u64=", "u64<", "u64<=", "u64>", "u64>=")))) {
    return "bool";
  } else {
    return 0n;
  }
}

/**
 * Static argument type of a wave-2 or wave-3 builtin call (0 = any): the loads take a string and an integer
 * offset, f64-vec-make an integer count and any number, vec-make an integer count and any fill, the ASCII case maps
 * and AEAD builtins take strings, the range hashes a string, two fixnum bounds and an exact integer seed, and
 * `bits->f64` an exact integer (`f64->bits` is typed with the other unary f64 builtins in xa_comp_types.aln).
 */
export function xaWordArgType(hn: unknown, argc: unknown, idx: unknown): unknown {
  if ((al_equal(argc, 2n) && al_truthy(xaWordF64loadP(hn)))) {
    if (al_equal(idx, 0n)) {
      return "str";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 2n) && al_truthy(xaStrIn(hn, "f64-vec-make", "vec-make")))) {
    if (al_equal(idx, 0n)) {
      return 1n;
    } else {
      return 0n;
    }
  } else if ((al_equal(argc, 2n) &&
    al_truthy(xaStrIn(
      hn,
      "bytes-aes128-ecb-block",
      "bytes-aes256-ecb-block",
      "bytes-aes128-ecb-decrypt-block",
      "bytes-aes256-ecb-decrypt-block"
    )))) {
    return "str";
  } else if ((al_equal(argc, 3n) && al_truthy(xaStrIn(hn, "bytes-aes128-cbc-mac", "bytes-aes128-ctr32be")))) {
    return "str";
  } else if ((al_equal(argc, 1n) && al_truthy(xaWordCaseP(hn)))) {
    return "str";
  } else if ((al_equal(argc, 4n) && al_truthy(xaWordXxhP(hn)))) {
    if (al_equal(idx, 0n)) {
      return "str";
    } else if (al_equal(idx, 3n)) {
      return "int";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 4n) && al_truthy(xaWordAead4P(hn)))) {
    return "str";
  } else if ((al_equal(argc, 1n) && al_equal(hn, "secret-slot-from-bytes"))) {
    return "str";
  } else if ((al_equal(argc, 2n) && al_equal(hn, "secret-slot-from-ffi"))) {
    return "int";
  } else if ((al_equal(argc, 1n) &&
    al_truthy(xaStrIn(hn, "secret-slot-random", "secret-slot-len", "secret-slot-live-p", "secret-slot-wipe!")))) {
    return 1n;
  } else if ((al_equal(argc, 2n) && al_equal(hn, "secret-slot-concat"))) {
    return 1n;
  } else if ((al_equal(argc, 3n) && al_equal(hn, "secret-slot-slice"))) {
    return 1n;
  } else if ((al_equal(argc, 5n) && al_truthy(xaStrIn(hn, "secret-slot-aead-seal", "secret-slot-aead-open")))) {
    if ((idx < 2n)) {
      return 1n;
    } else {
      return "str";
    }
  } else if ((al_equal(argc, 5n) && al_equal(hn, "secret-slot-tls13-seal"))) {
    if ((idx < 4n)) {
      return 1n;
    } else {
      return "str";
    }
  } else if ((al_equal(argc, 4n) && al_equal(hn, "secret-slot-tls13-open"))) {
    if ((idx < 3n)) {
      return 1n;
    } else {
      return "str";
    }
  } else if ((al_equal(argc, 7n) &&
    al_truthy(xaStrIn(hn, "secret-slot-aead-seal-into", "secret-slot-aead-open-into")))) {
    if ((al_equal(idx, 0n) || al_equal(idx, 5n))) {
      return "u8-vec";
    } else if ((al_equal(idx, 3n) || al_equal(idx, 4n))) {
      return "str";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 7n) && al_equal(hn, "i32-vec-argon2-fill-block"))) {
    if (al_equal(idx, 0n)) {
      return "i32-vec";
    } else if ((al_equal(idx, 2n) || al_equal(idx, 4n))) {
      return 0n;
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 6n) && al_equal(hn, "i32-vec-vp8l-xform"))) {
    if ((al_equal(idx, 1n) || al_equal(idx, 3n))) {
      return "i32-vec";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 5n) && al_equal(hn, "i32-vec-jpeg-idct8x8"))) {
    if (al_equal(idx, 0n)) {
      return "i32-vec";
    } else if (al_equal(idx, 3n)) {
      return "i64-vec";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 7n) && al_equal(hn, "i64-vec-jpeg-fdct8x8"))) {
    if ((al_equal(idx, 0n) || al_equal(idx, 5n))) {
      return "i64-vec";
    } else if (al_equal(idx, 2n)) {
      return "u8-vec";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 3n) && al_truthy(xaStrIn(hn, "secret-slot-hmac-into", "secret-slot-hkdf-iv12")))) {
    if ((idx < 2n)) {
      return 1n;
    } else {
      return "str";
    }
  } else if ((al_equal(argc, 4n) && al_equal(hn, "secret-slot-hkdf-expand"))) {
    if (al_equal(idx, 2n)) {
      return "str";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 2n) && al_equal(hn, "secret-slot-aes128-ecb"))) {
    if (al_equal(idx, 0n)) {
      return 1n;
    } else {
      return "str";
    }
  } else if ((al_equal(argc, 2n) && al_equal(hn, "secret-slot-ct-eq"))) {
    return 1n;
  } else if ((al_equal(argc, 1n) && al_truthy(xaStrIn(hn, "bits->f64", "f16-bits->f32")))) {
    return "int";
  } else if (al_truthy(xaWordKeccakP(hn, argc))) {
    if (al_equal(idx, 0n)) {
      return "str";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 1n) && al_truthy(xaWordSha512P(hn)))) {
    return "str";
  } else if (al_truthy(xaWordBlake2bP(hn, argc))) {
    if (al_equal(idx, 1n)) {
      return 1n;
    } else {
      return "str";
    }
  } else if (al_truthy(xaWordSha1P(hn, argc))) {
    return "str";
  } else if (al_truthy(xaWordHmacKeyedP(hn, argc))) {
    if (((al_equal(hn, "bytes-sha256-from-midstate") && (idx >= 3n)) ||
      (al_equal(hn, "bytes-sha256-slice") && (idx >= 2n)))) {
      return 1n;
    } else {
      return "str";
    }
  } else if (al_truthy(xaWordModexpP(hn, argc))) {
    return "str";
  } else if ((al_equal(argc, 4n) && al_equal(hn, "i64-vec-ntt"))) {
    if (al_equal(idx, 0n)) {
      return "i64-vec";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 4n) && al_equal(hn, "i64-vec-pqmul"))) {
    if ((idx < 3n)) {
      return "i64-vec";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 4n) && al_equal(hn, "i64-vec-ecc"))) {
    if (al_equal(idx, 0n)) {
      return "i64-vec";
    } else if (al_equal(idx, 1n)) {
      return "str";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 4n) && al_equal(hn, "crc32-ieee-str"))) {
    if (al_equal(idx, 1n)) {
      return "str";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 4n) && al_equal(hn, "crc32-ieee-u8-vec"))) {
    if (al_equal(idx, 1n)) {
      return "u8-vec";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 4n) && al_equal(hn, "adler32-update"))) {
    if (al_equal(idx, 1n)) {
      return 0n;
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 3n) && al_equal(hn, "adler32-combine"))) {
    return 1n;
  } else if ((al_equal(argc, 1n) && al_truthy(xaStrIn(hn, "u64", "u64->i64", "u64-not", "u64-bswap")))) {
    return "int";
  } else if ((al_equal(argc, 2n) &&
    al_truthy(xaStrIn(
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
    return "int";
  } else {
    return 0n;
  }
}

/** Runtime labels of the float string loads: each returns a boxed f64 that the inline lowering keeps unboxed. */
export function xaWordRtF64P(rtn: unknown): unknown {
  return xaStrIn(rtn, "rt_b_bytes_f64_at", "rt_b_bytes_f32_at", "rt_b_bytes_f64be_at");
}

/** Runtime labels of the 64-bit bit-manipulation builtins (`i64-popcnt`, `i64-ctz`, `i64-clz`). */
export function xaWordRtBitopP(rtn: unknown): unknown {
  return xaStrIn(rtn, "rt_b_i64_popcnt", "rt_b_i64_ctz", "rt_b_i64_clz");
}

/** AIR-L opcode for a 64-bit bit-manipulation runtime label, or nil. */
export function xaWordBitopLop(rtn: unknown): unknown {
  if (al_equal(rtn, "rt_b_i64_popcnt")) {
    return "l.popcnt";
  } else if (al_equal(rtn, "rt_b_i64_ctz")) {
    return "l.ctz";
  } else if (al_equal(rtn, "rt_b_i64_clz")) {
    return "l.clz";
  } else {
    return null;
  }
}

/** Runtime labels of the IEEE-754 bit casts: `rt_b_f64_to_bits` (an exact integer) and `rt_b_bits_to_f64` (an f64). */
export function xaWordRtBitsP(rtn: unknown): unknown {
  return xaStrIn(rtn, "rt_b_f64_to_bits", "rt_b_bits_to_f64");
}

/**
 * Proven result kind of a wave-2 or wave-3 runtime label for the AIR-H facts and the H-to-L kind map, or nil
 * (XXH32 and the XXH64 low word always return a fixnum or raise; `rt_b_bits_to_f64` an f64 or raises; a builder
 * routine returns a builder or raises).
 */
export function xaWordRtKind(rtn: unknown): unknown {
  if ((al_truthy(xaWordRtF64P(rtn)) || al_equal(rtn, "rt_b_bits_to_f64"))) {
    return "f64";
  } else if (al_equal(rtn, "rt_b_f64_vec_make")) {
    return "f64-vec";
  } else if ((al_equal(rtn, "rt_b_vec_make") || al_equal(rtn, "rt_b_list_to_vec"))) {
    return "vec";
  } else if (al_truthy(xaStrIn(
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
    return "string";
  } else if ((al_truthy(xaWordRtBitopP(rtn)) ||
    al_truthy(xaStrIn(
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
    return "fix";
  } else if (al_truthy(xaStrIn(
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
    return "u8-vec";
  } else if ((stringp(rtn) &&
    (al_truthy(stringEqAt(rtn, 0n, "rt_b_r5_")) || al_truthy(stringEqAt(rtn, 0n, "rt_fbip_r5_"))))) {
    return "u8-vec";
  } else if (al_truthy(xaStrIn(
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
    return "i32-vec";
  } else if (al_truthy(xaStrIn(rtn, "rt_b_i64_vec_jpeg_fdct8x8", "rt_fbip_i64_vec_jpeg_fdct8x8"))) {
    return "i64-vec";
  } else if (al_truthy(xaWordStrbufRtP(rtn))) {
    return "strbuf";
  } else {
    return null;
  }
}

/**
 * Runtime labels whose every normal return is a string builder: `strbuf-new` and the shared and affine appends and
 * clears, each of which validates its builder (or allocates a fresh one) before returning it and raises otherwise.
 */
export function xaWordStrbufRtP(rtn: unknown): unknown {
  return (
    stringp(rtn)
      ? al_or(
        stringEqAt(rtn, 0n, "rt_b_strbuf_push_"),
        () => al_or(
          stringEqAt(rtn, 0n, "rt_fbip_strbuf_push_"),
          () => xaStrIn(rtn, "rt_b_strbuf_new", "rt_b_strbuf_clear", "rt_fbip_strbuf_clear")
        )
      )
      : null
  );
}

/**
 * AIR-H proven `kind` fact of a heap result that xa-air-opt-h-rt-proven-fact does not list itself (vec-make's
 * fresh boxed vector, a string builder, or a u8-vec word/copy/fill update), else nil.
 */
export function xaWordRtKindFact(rtn: unknown): unknown {
  const k = xaWordRtKind(rtn);
  if ((al_equal(k, "vec") ||
    al_equal(k, "strbuf") ||
    al_equal(k, "u8-vec") ||
    al_equal(k, "i32-vec") ||
    al_equal(k, "i64-vec"))) {
    return ["kind", k];
  } else {
    return null;
  }
}

/** Runtime labels of the pure word builtins: they return a fixnum, never allocate and never reach a safepoint. */
export function xaWordRtFixP(rtn: unknown): unknown {
  return xaStrIn(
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
  );
}

/**
 * Runtime labels whose result is always a fixnum (the AIR-H `fix` fact): the pure word builtins, plus the wave-3
 * labels of proven kind `fix` (XXH32 and the XXH64 low word, which raise rather than return anything else).
 */
export function xaWordRtFixresP(rtn: unknown): unknown {
  return al_or(xaWordRtFixP(rtn), () => al_equal(xaWordRtKind(rtn), "fix"));
}

/**
 * Runtime calls the word lowering emits that never allocate or reach a safepoint: the pure word builtins, the
 * 64-bit bitops, the in-place writability probe of the inline appends, and the hand-assembled AEAD hardware leaves.
 */
export function xaWordRtNogcP(rtn: unknown): unknown {
  return al_or(
    xaWordRtFixP(rtn),
    () => al_or(
      xaWordRtBitopP(rtn),
      () => (
        al_equal(rtn, "rt_b_i64_bit_raw")
          ? true
          : xaStrIn(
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
  );
}

/**
 * Runtime labels of the word builtins, their integer and float appends, the float loads, f64-vec-make, vec-make and
 * AES-ECB, all of fixed arity two (backend ABI descriptors).
 */
export function xaWordRtArity2P(rtn: unknown): unknown {
  return al_or(
    xaWordRtFixP(rtn),
    () => (
      (xaWordPushRtWidth(rtn) > 0n)
        ? true
        : (
          (xaWordPushfRtWidth(rtn) > 0n)
            ? true
            : al_or(
              xaWordRtF64P(rtn),
              () => al_or(
                xaStrIn(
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
                () => (
                  al_equal(rtn, "rt_keccak4x_hw")
                    ? true
                    : (
                      al_equal(rtn, "rt_keccak1x_hw")
                        ? true
                        : (al_equal(rtn, "rt_keccak1x_avx512") ? true : xaWordU64Rt2P(rtn))
                    )
                )
              )
            )
        )
    )
  );
}

/**
 * Runtime labels taking exactly one argument for the backend ABI descriptors: the ASCII case maps, the IEEE-754 bit
 * casts, the 64-bit bitops, the inline FBIP ownership probes (AArch64 calls them; x86-64 expands `rt_w1d_in_nursery`
 * and `rt_w1d_vec_writable` inline), the AEAD hardware leaf entrypoints, the SHA-2 builtins and the SHA-512 HW probe.
 */
export function xaWordRtArity1P(rtn: unknown): unknown {
  return al_or(
    xaWordRtBitsP(rtn),
    () => al_or(
      xaWordRtBitopP(rtn),
      () => (
        al_equal(rtn, "rt_b_i64_bit_raw")
          ? true
          : al_or(
            xaStrIn(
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
            () => xaWordU64Rt1P(rtn)
          )
      )
    )
  );
}

/**
 * The `i64-vec-ntt`, `i64-vec-pqmul` and `i64-vec-ecc` runtime labels: the copying `rt_b_` forms and the in-place `rt_fbip_`
 * forms, each returning an i64-vec or raising.
 */
export function xaWordNttRtP(rtn: unknown): unknown {
  return xaStrIn(
    rtn,
    "rt_b_i64_vec_ntt",
    "rt_fbip_i64_vec_ntt",
    "rt_b_i64_vec_pqmul",
    "rt_fbip_i64_vec_pqmul",
    "rt_b_i64_vec_ecc",
    "rt_fbip_i64_vec_ecc"
  );
}

/**
 * Runtime labels taking exactly three arguments for the backend ABI descriptors: Keccak absorb, BLAKE2b, modexp,
 * SecretSlot HMAC/IV12, Adler-32 combine, and u8-vec LE word stores.
 */
export function xaWordRtArity3P(rtn: unknown): unknown {
  return xaStrIn(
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
  );
}

/**
 * Runtime labels taking exactly five arguments for the backend ABI descriptors: parameterized BLAKE2b, SecretSlot AEAD,
 * u8-vec-copy, and R4 5-arg hardware leaves.
 */
export function xaWordRtArity5P(rtn: unknown): unknown {
  return xaStrIn(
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
  );
}

/** Runtime labels taking exactly six arguments for the backend ABI descriptors: R4/R5 6-arg builtins and HW leaves. */
export function xaWordRtArity6P(rtn: unknown): unknown {
  return xaStrIn(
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
  );
}

/** Runtime labels taking exactly seven arguments for the backend ABI descriptors: R4/R5 7-arg builtins. */
export function xaWordRtArity7P(rtn: unknown): unknown {
  return xaStrIn(
    rtn,
    "rt_b_u8_vec_deinterleave",
    "rt_fbip_u8_vec_deinterleave",
    "rt_b_u8_vec_interleave",
    "rt_fbip_u8_vec_interleave",
    "rt_b_i32_vec_argon2_fill_block",
    "rt_fbip_i32_vec_argon2_fill_block",
    "rt_b_i64_vec_jpeg_fdct8x8",
    "rt_fbip_i64_vec_jpeg_fdct8x8"
  );
}

/** Runtime labels taking exactly eight arguments for the backend ABI descriptors: R4 8-arg builtins. */
export function xaWordRtArity8P(rtn: unknown): unknown {
  return xaStrIn(
    rtn,
    "rt_b_u8_vec_byte_op",
    "rt_fbip_u8_vec_byte_op",
    "rt_b_u8_vec_macc_u8",
    "rt_fbip_u8_vec_macc_u8",
    "rt_b_u8_vec_resample_h",
    "rt_fbip_u8_vec_resample_h",
    "rt_b_u8_vec_resample_v16",
    "rt_fbip_u8_vec_resample_v16"
  );
}

/**
 * Runtime labels taking exactly four arguments for the backend ABI descriptors: the range hashes, AEAD seal/open, the
 * Keccak sponge, the NTT, the SHA-512 hardware compressor, IEEE CRC-32 / Adler-32 checksums, and u8-vec-fill.
 */
export function xaWordRtArity4P(rtn: unknown): unknown {
  return xaStrIn(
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
  );
}

/** Runtime labels taking exactly nine arguments: R5 per-codec entrypoints and `mut-bytes` 9-arg pixel kernels. */
export function xaWordRtArity9P(rtn: unknown): unknown {
  return (
    stringp(rtn)
      ? al_or(
        stringEqAt(rtn, 0n, "rt_b_r5_"),
        () => al_or(
          stringEqAt(rtn, 0n, "rt_fbip_r5_"),
          () => (
            al_equal(rtn, "rt_mut_bytes_color_conv") ||
            (al_equal(rtn, "rt_mut_bytes_png_unfilter") || al_equal(rtn, "rt_mut_bytes_yuv420_to_rgba"))
          )
        )
      )
      : null
  );
}

/** True when both backend kits give runtime label `rtn` the fixed arity `n`. */
export function xaWordAbiArityOkP(rtn: unknown, n: unknown): unknown {
  return (al_bool((xaBeX64RtFixedArity1(rtn) === n)) && al_bool((xaBeA64RtFixedArity1(rtn) === n)));
}

/**
 * Backend ABI regression check run by xa-be-x64-selftest: both kits give the range hashes arity 4, the float
 * appends arity 2 and the IEEE-754 bit casts arity 1; raises on any mismatch.
 */
export function xaWordAbiSelftest(): unknown {
  if ((al_truthy(xaWordAbiArityOkP("rt_b_bytes_xxh32", 4n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_bytes_xxh64", 4n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_bytes_xxh64_low", 4n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_strbuf_push_f64", 2n)) &&
    al_truthy(xaWordAbiArityOkP("rt_fbip_strbuf_push_f32", 2n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_f64_to_bits", 1n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_bits_to_f64", 1n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_i64_popcnt", 1n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_i64_ctz", 1n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_i64_clz", 1n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_i64_bit_raw", 1n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_bytes_blake2b", 3n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_bytes_blake2b_param", 5n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_bytes_sha1", 1n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_bytes_hmac_sha1", 2n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_bytes_hmac_sha256_init", 1n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_bytes_hmac_sha256_mac", 2n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_bytes_sha256_midstate", 1n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_bytes_sha256_from_midstate", 5n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_bytes_sha256_slice", 4n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_bytes_modexp_ct", 3n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_crc32_ieee_str", 4n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_crc32_ieee_u8_vec", 4n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_adler32_update", 4n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_adler32_combine", 3n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_u8_vec_u16_at", 2n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_u8_vec_u32_at", 2n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_u8_vec_u56_at", 2n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_u8_vec_set_u16", 3n)) &&
    al_truthy(xaWordAbiArityOkP("rt_fbip_u8_vec_set_u16", 3n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_u8_vec_set_u32", 3n)) &&
    al_truthy(xaWordAbiArityOkP("rt_fbip_u8_vec_set_u32", 3n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_u8_vec_set_u56", 3n)) &&
    al_truthy(xaWordAbiArityOkP("rt_fbip_u8_vec_set_u56", 3n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_u8_vec_copy", 5n)) &&
    al_truthy(xaWordAbiArityOkP("rt_fbip_u8_vec_copy", 5n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_u8_vec_fill", 4n)) &&
    al_truthy(xaWordAbiArityOkP("rt_fbip_u8_vec_fill", 4n)) &&
    al_truthy(xaWordAbiArityOkP("rt_b_u8_vec_eq_range", 5n)))) {
    return true;
  } else {
    throw new Error("x64 selftest: word builtin runtime arity regression (range hashes 4, float appends 2, bit casts 1)");
  }
}

/** Byte width of an append routine (`rt_b_` or `rt_fbip_strbuf_push_uN`), or 0 for any other label. */
export function xaWordPushRtWidth(rtn: unknown): unknown {
  if (al_truthy(xaStrIn(rtn, "rt_b_strbuf_push_u16", "rt_fbip_strbuf_push_u16"))) {
    return 2n;
  } else if (al_truthy(xaStrIn(rtn, "rt_b_strbuf_push_u32", "rt_fbip_strbuf_push_u32"))) {
    return 4n;
  } else if (al_truthy(xaStrIn(rtn, "rt_b_strbuf_push_u56", "rt_fbip_strbuf_push_u56"))) {
    return 7n;
  } else if (al_truthy(xaStrIn(rtn, "rt_b_strbuf_push_u64", "rt_fbip_strbuf_push_u64"))) {
    return 8n;
  } else {
    return 0n;
  }
}

/** Byte width of a float append routine (`rt_b_` or `rt_fbip_strbuf_push_f64` / `_f32`), or 0 for any other label. */
export function xaWordPushfRtWidth(rtn: unknown): unknown {
  if (al_truthy(xaStrIn(rtn, "rt_b_strbuf_push_f64", "rt_fbip_strbuf_push_f64"))) {
    return 8n;
  } else if (al_truthy(xaStrIn(rtn, "rt_b_strbuf_push_f32", "rt_fbip_strbuf_push_f32"))) {
    return 4n;
  } else {
    return 0n;
  }
}

/** Byte width of an inline u8-vec little-endian word load (`rt_b_u8_vec_u{16,32,56}_at`), or 0. */
export function xaWordU8loadWidth(rtn: unknown): unknown {
  if (al_equal(rtn, "rt_b_u8_vec_u16_at")) {
    return 2n;
  } else if (al_equal(rtn, "rt_b_u8_vec_u32_at")) {
    return 4n;
  } else if (al_equal(rtn, "rt_b_u8_vec_u56_at")) {
    return 7n;
  } else {
    return 0n;
  }
}

/** Byte width of an affine inline u8-vec little-endian word store (`rt_fbip_u8_vec_set_u{16,32,56}`), or 0. */
export function xaWordU8setWidth(rtn: unknown): unknown {
  if (al_equal(rtn, "rt_fbip_u8_vec_set_u16")) {
    return 2n;
  } else if (al_equal(rtn, "rt_fbip_u8_vec_set_u32")) {
    return 4n;
  } else if (al_equal(rtn, "rt_fbip_u8_vec_set_u56")) {
    return 7n;
  } else {
    return 0n;
  }
}

/**
 * Load kind of a string word read routine for xa-air-h2l-emit-str-word, or nil for any other label. The 64-bit
 * loads (`i64s` signed, `u64` unsigned) return a BigInt for a word outside the fixnum range.
 */
export function xaWordLoadRtKind(rtn: unknown): unknown {
  if (al_equal(rtn, "rt_b_bytes_u32_at")) {
    return "i32";
  } else if (al_equal(rtn, "rt_b_bytes_u16_at")) {
    return "i16";
  } else if (al_equal(rtn, "rt_b_bytes_u56_at")) {
    return "u56";
  } else if (al_equal(rtn, "rt_b_bytes_u16be_at")) {
    return "be16";
  } else if (al_equal(rtn, "rt_b_bytes_u32be_at")) {
    return "be32";
  } else if (al_equal(rtn, "rt_b_bytes_i64_at")) {
    return "i64s";
  } else if (al_equal(rtn, "rt_b_bytes_u64_at")) {
    return "u64";
  } else {
    return null;
  }
}

/**
 * Selects the word builtin `call.rt` sites lowered inline by xa-air-h2l-word-emit: a word load on a proven string,
 * a u8-vec LE word load, an affine integer or float append (`rt_fbip_strbuf_push_uN`, `_f64`, `_f32`) and `fxmulhi`,
 * each with two tagged `val` arguments.
 */
export function xaAirH2lWordP(cname: unknown, args: unknown, origArgs: unknown, ak1: unknown, kmap: unknown, valtbl: unknown, dst: unknown): unknown {
  return (
    (xaListLen(args) === 3n)
      ? (
        al_equal(xaAirVOpType(nth(1n, args), valtbl), "val")
          ? (
            al_equal(xaAirVOpType(nth(2n, args), valtbl), "val")
              ? ((!(xaWordLoadRtKind(cname) === null)) ? xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, "string") : ((xaWordU8loadWidth(cname) > 0n) ? (al_bool((!(dst === null))) && al_eq(xaAirVOpTag(nth(1n, args)), sym("var"))) : (al_equal(cname, "rt_b_fxmulhi") ? al_bool((!(dst === null))) : ((xaWordPushRtWidth(cname) > 0n) ? (
                al_truthy(stringEqAt(cname, 0n, "rt_fbip_"))
                  ? (al_bool((!(dst === null))) && al_eq(xaAirVOpTag(nth(1n, args)), sym("var")))
                  : null
              ) : ((xaWordPushfRtWidth(cname) > 0n) ? xaAirH2lWordPushfP(cname, args, valtbl, dst) : null)))))
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Selects the affine float appends lowered inline (`rt_fbip_strbuf_push_f64` / `_f32` on a named builder, with two
 * tagged arguments and a destination). The H-to-L box-elision scan applies the same test, since such a site reads
 * its value from `f64-unbox-map` when the producer's box was elided.
 */
export function xaAirH2lWordPushfP(cname: unknown, args: unknown, valtbl: unknown, dst: unknown): unknown {
  return (
    al_truthy(stringEqAt(cname, 0n, "rt_fbip_"))
      ? (
        al_bool((xaWordPushfRtWidth(cname) > 0n)) &&
        (
          al_bool((xaListLen(args) === 3n)) &&
          (
            al_bool((!(dst === null))) &&
            (
              al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
              (
                al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
                al_equal(xaAirVOpType(nth(2n, args), valtbl), "val")
              )
            )
          )
        )
      )
      : null
  );
}

/** Lowers a call accepted by xa-air-h2l-word-p. A constant or proven-fixnum operand drops its tag check. */
export function xaAirH2lWordEmit(cname: unknown, args: unknown, origArgs: unknown, ak1: unknown, ak2: unknown, kmap: unknown, valtbl: unknown, blocks: unknown, dst: unknown, st: unknown): unknown {
  const a1 = nth(1n, args);
  const a2 = nth(2n, args);
  const c2 = xaAirH2lConstFixnum(a2, valtbl, blocks);
  const kf2 = (
    al_equal(ak2, "fix")
      ? true
      : al_or(xaAirH2lOpIsKindP(a2, kmap, "fix"), () => xaAirH2lOpKnownFixP(a2, valtbl, blocks))
  );
  const lk = xaWordLoadRtKind(cname);
  const u8w = xaWordU8loadWidth(cname);
  if ((!(lk === null))) {
    const ck = xaAirH2lConstNonnegIdx(a2, null, c2, 268435450n);
    return xaAirH2lEmitStrWord(a1, a2, null, true, kf2, ck, lk, cname, dst, st);
  } else if ((u8w > 0n)) {
    const ck = xaAirH2lConstNonnegIdx(a2, null, c2, 268435450n);
    const kv = xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, "u8-vec");
    return xaAirH2lWordEmitU8load(a1, a2, kv, kf2, ck, u8w, cname, dst, st);
  } else if (al_equal(cname, "rt_b_fxmulhi")) {
    const c1 = xaAirH2lConstFixnum(a1, valtbl, blocks);
    return xaAirH2lWordEmitMulhi(a1, a2, ((!(c1 === null)) ? true : xaAirH2lArgFixP(1n, ak1, origArgs, args, kmap, valtbl, blocks)), ((!(c2 === null)) ? true : kf2), c1, c2, dst, st);
  } else if ((xaWordPushfRtWidth(cname) > 0n)) {
    return xaAirH2lWordEmitPush(args, xaWordPushfRtWidth(cname), xaAirH2lArgKindP(2n, ak2, origArgs, args, kmap, "f64"), true, xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, "strbuf"), dst, st);
  } else {
    return xaAirH2lWordEmitPush(args, xaWordPushRtWidth(cname), kf2, null, xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, "strbuf"), dst, st);
  }
}

/**
 * `fxmulhi`: the signed high word of the tagged product is floor(a * b / 2^58); doubling it and clearing the low
 * three bits gives the tagged floor(a * b / 2^60), wrapping only for a = b = -2^60. The final `and -8` (not the
 * equal `(H & -4) << 1`) lets alien-ir-verify prove a tagged fixnum live across safepoints. Non-fixnums trap.
 */
export function xaAirH2lWordEmitMulhi(aOp: unknown, bOp: unknown, aFix: unknown, bFix: unknown, aConst: unknown, bConst: unknown, dst: unknown, st: unknown): unknown {
  const gr = xaAirH2lGuardFx2(aOp, bOp, aFix, bFix, aConst, bConst, st);
  const hr = xaAirH2lEmitFresh("i64", "l.mulh", [nth(0n, gr), nth(1n, gr)], nth(2n, gr));
  const sr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(hr)], [sym("imm-i"), 1n]], tail(hr));
  const mr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(sr)], [sym("imm-i"), -8n]], tail(sr));
  return xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(mr)]], [["tag0", true]], tail(mr));
}

/** Continue in a fresh block when the `b1` comparison `cmp` holds, else branch to `fail`. */
export function xaAirH2lWordGuard(cmp: unknown, args: unknown, fail: unknown, src: unknown, st: unknown): unknown {
  const test = xaAirH2lEmitFresh("b1", cmp, args, st);
  const next = xaAirH2lFreshBlk(tail(test));
  const __th_1 = tail(next);
  const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(test), head(next), null, fail, null, src), __th_1);
  return xaAirH2lOpenBlk(head(next), null, null, __th_2);
}

/**
 * In-place ownership guard of the inline FBIP fast paths for a tagged heap object `v-op` (a string builder; the
 * packed-vector setters emit the same probe): `rt_w1d_vec_writable` on its base address, the nursery or current
 * arena, or old space outside arenas and the sandbox, exactly the test the runtime FBIP routines and
 * `rt_w1d_strbuf_writable` apply, so large builders stay inline (x86-64 expands the probe without a call). Returns
 * the state in the block where `v-op` may be updated in place; a frozen, arena-foreign or sandboxed object
 * branches to `fail`.
 */
export function xaAirH2lWordOwnerGuard(vOp: unknown, fail: unknown, src: unknown, st: unknown): unknown {
  const vw = xaAirH2lEmitFresh("i64", "l.val.bits", [vOp], st);
  const obj = xaAirH2lEmitFresh("i64", "l.sub", [[sym("var"), head(vw)], [sym("imm-i"), 5n]], tail(vw));
  const own = xaAirH2lEmitFresh(
    "i64",
    "call.rt",
    [[sym("imm-sym"), "rt_w1d_vec_writable"], [sym("var"), head(obj)]],
    tail(obj)
  );
  return xaAirH2lWordGuard("l.ne", [[sym("var"), head(own)], [sym("imm-i"), 0n]], fail, src, tail(own));
}

/**
 * Store the low `k` bytes of raw word `raw` at the builder's length `n`: one exact-width store for 2, 4 or 8 bytes,
 * one 8-byte store for 7 (the guard reserved 8 bytes; the extra byte lies past the new length and is never read).
 */
export function xaAirH2lWordPushStore(sbOp: unknown, nOp: unknown, rawOp: unknown, k: unknown, st: unknown): unknown {
  const sty = ((k === 2n) ? "i16" : ((k === 4n) ? "i32" : "i64"));
  const vr = (
    al_equal(sty, "i64")
      ? cons(rawOp, st)
      : (() => {
        const tr = xaAirH2lEmitFresh(sty, "l.trunc", [[sym("imm-type"), sty], rawOp], st);
        return cons([sym("var"), head(tr)], tail(tr));
      })()
  );
  return xaAirH2lEmitFacts(
    null,
    "l.storex",
    [[sym("imm-type"), sty], sbOp, nOp, [sym("imm-i"), 1n], [sym("imm-i"), 19n], head(vr)],
    null,
    null,
    tail(vr)
  );
}

/**
 * Inline an affine strbuf integer or float append into a writable builder with room for the store
 * (xa-air-h2l-word-owner-guard: the nursery or current arena, or old space outside arenas, so large builders stay
 * inline): length and capacity loads, the store and a length bump. Sandbox mode 2, a non-builder, a frozen or short
 * builder and a value outside the inline case (a non-fixnum for the integer appends, BigInts included; anything but
 * an f64 for the float appends, integers included) branch to the cold `rt_fbip_strbuf_push_*` routine, which owns
 * those cases. `kf` proves the value a fixnum (integer) or an f64 (`float`), and `ksb` the builder (its tag and
 * subtag guards are skipped). The value check comes first, so the sandbox check heads the checks the writable-flag
 * pass (xa-air-opt-pwf-fn) elides.
 */
export function xaAirH2lWordEmitPush(args: unknown, k: unknown, kf: unknown, float_2: unknown, ksb: unknown, dst: unknown, st: unknown): unknown {
  const sbOp = nth(1n, args);
  const xOp = nth(2n, args);
  const uv = (al_truthy(float_2) ? xaAirH2lLookupUnboxedF64(xOp, st) : null);
  const u64v = (((!al_truthy(float_2)) && (k === 8n)) ? xaWordU64Lookup(xOp, st) : null);
  const src = xaAirH2lStSrc(st);
  const slow = xaAirH2lFreshBlk(st);
  const fail = head(slow);
  const join = xaAirH2lFreshBlk(tail(slow));
  const xr = (
    (!(u64v === null))
      ? cons(u64v, tail(join))
      : xaAirH2lWordPushVal(xOp, float_2, kf, fail, src, tail(join))
  );
  const sbm = xaAirH2lEmitFresh(
    "i64",
    "l.tc.load",
    [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
    tail(xr)
  );
  const s0 = xaAirH2lWordGuard("l.ne", [[sym("var"), head(sbm)], [sym("imm-i"), 2n]], fail, src, tail(sbm));
  const s1 = (al_truthy(ksb) ? s0 : xaAirH2lEmitSubtagGuard(sbOp, 208n, fail, src, s0));
  const s3 = xaAirH2lWordOwnerGuard(sbOp, fail, src, s1);
  const nr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], sbOp, [sym("imm-i"), 3n]], s3);
  const capr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], sbOp, [sym("imm-i"), 11n]], tail(nr));
  const endr = xaAirH2lEmitFresh(
    "i64",
    "l.add",
    [[sym("var"), head(nr)], [sym("imm-i"), ((k === 7n) ? 8n : k)]],
    tail(capr)
  );
  const s4 = xaAirH2lWordGuard("l.ule", [[sym("var"), head(endr)], [sym("var"), head(capr)]], fail, src, tail(endr));
  const rw = (
    (!(u64v === null))
      ? cons([sym("var"), u64v], s4)
      : xaAirH2lWordPushRaw(xOp, (al_truthy(float_2) ? k : 0n), head(xr), s4)
  );
  const s5 = xaAirH2lWordPushStore(sbOp, [sym("var"), head(nr)], head(rw), k, tail(rw));
  const n1 = xaAirH2lEmitFresh("i64", "l.add", [[sym("var"), head(nr)], [sym("imm-i"), k]], s5);
  const s6 = xaAirH2lEmitFacts(
    null,
    "l.store",
    [[sym("imm-type"), "i64"], sbOp, [sym("imm-i"), 3n], [sym("var"), head(n1)]],
    null,
    null,
    tail(n1)
  );
  const s7 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(join), [xaAirVOpArg1(sbOp)], src), s6);
  const s8 = xaAirH2lOpenBlk(fail, null, ["cold"], s7);
  const ret = xaAirH2lWordPushCold(args, uv, u64v, s8);
  const s9 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(join), [head(ret)], src), tail(ret));
  return xaAirH2lOpenBlk(head(join), [[dst, "val", null]], null, s9);
}

/**
 * Value check of an inline append, as `(f64-var . state)`: the fixnum tag guard of an integer append (skipped when
 * `kf` proves it; no f64), or the unboxed f64 of a float append (the elided box's value, a proven f64's payload or a
 * checked f64 box; anything else, an integer included, branches to `fail`).
 */
export function xaAirH2lWordPushVal(xOp: unknown, float_2: unknown, kf: unknown, fail: unknown, src: unknown, st: unknown): unknown {
  if (al_truthy(float_2)) {
    return xaAirH2lUnboxF64Chk(xOp, kf, fail, src, st);
  } else if (al_truthy(kf)) {
    return cons(null, st);
  } else {
    return cons(null, xaAirH2lEmitFixGuard(xOp, fail, src, st));
  }
}

/**
 * Raw little-endian word an inline append stores, as `(operand . state)`: the untagged fixnum `x-op` (`fk` 0), the
 * bits of the f64 `fv` (`fk` 8), or the zero-extended bits of its single rounding (`fk` 4, like f32-vec-set).
 */
export function xaAirH2lWordPushRaw(xOp: unknown, fk: unknown, fv: unknown, st: unknown): unknown {
  if ((fk === 8n)) {
    const b = xaAirH2lEmitFresh("i64", "l.bitcast", [[sym("imm-type"), "i64"], [sym("var"), fv]], st);
    return cons([sym("var"), head(b)], tail(b));
  } else if ((fk === 4n)) {
    const c = xaAirH2lEmitFresh("f32", "l.cvt.f32.f64", [[sym("var"), fv]], st);
    const b = xaAirH2lEmitFresh("i32", "l.bitcast", [[sym("imm-type"), "i32"], [sym("var"), head(c)]], tail(c));
    const z = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(b)]], tail(b));
    return cons([sym("var"), head(z)], tail(z));
  } else {
    const xw = xaAirH2lEmitFresh("i64", "l.val.bits", [xOp], st);
    const raw = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(xw)], [sym("imm-i"), 3n]], tail(xw));
    return cons([sym("var"), head(raw)], tail(raw));
  }
}

/** Cold call of an inline append: the original runtime call, re-boxing an elided f64 or u64 operand when needed. */
export function xaAirH2lWordPushCold(args: unknown, uv: unknown, u64v: unknown, st: unknown): unknown {
  if ((!(uv === null))) {
    const bx = xaAirH2lBoxF64To(uv, null, null, null, st);
    return xaAirH2lEmitFresh(
      "val",
      "call.rt",
      [nth(0n, args), nth(1n, args), [sym("var"), head(bx)]],
      tail(bx)
    );
  } else if ((!(u64v === null))) {
    const bx = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), "rt_w1d_u64_to_val"], [sym("var"), u64v]], st);
    return xaAirH2lEmitFresh(
      "val",
      "call.rt",
      [nth(0n, args), nth(1n, args), [sym("var"), head(bx)]],
      tail(bx)
    );
  } else {
    return xaAirH2lEmitFresh("val", "call.rt", args, st);
  }
}

/** Bytes spanned by a string word load kind (see xa-air-h2l-emit-str-word). */
export function xaAirH2lWordSpan(ty: unknown): unknown {
  if (al_equal(ty, "i8")) {
    return 1n;
  } else if (al_truthy(xaStrIn(ty, "i16", "be16"))) {
    return 2n;
  } else if (al_equal(ty, "u56")) {
    return 7n;
  } else if (al_truthy(xaStrIn(ty, "i64s", "u64"))) {
    return 8n;
  } else {
    return 4n;
  }
}

/**
 * `(memory-type . payload-displacement)` of a string word load kind. The payload starts at +14 from the tagged
 * pointer; `be16` reads the 32-bit word ending at offset + 2 and `u56` the 64-bit word ending at offset + 7, so
 * neither touches a byte past the string (both stay inside the length word at offset 0).
 */
export function xaAirH2lWordMem(ty: unknown): unknown {
  if (al_equal(ty, "u56")) {
    return cons("i64", 13n);
  } else if (al_equal(ty, "be16")) {
    return cons("i32", 12n);
  } else if (al_equal(ty, "be32")) {
    return cons("i32", 14n);
  } else if (al_truthy(xaStrIn(ty, "i64s", "u64"))) {
    return cons("i64", 14n);
  } else {
    return cons(ty, 14n);
  }
}

/**
 * Turn the loaded `mty` word `wv` into the zero-extended unsigned value of load kind `ty` (the 64-bit kinds keep
 * the whole word): `(var . state)`.
 */
export function xaAirH2lWordValue(ty: unknown, mty: unknown, wv: unknown, st: unknown): unknown {
  if (al_truthy(xaStrIn(ty, "i64s", "u64"))) {
    return cons(wv, st);
  } else if (al_equal(ty, "u56")) {
    return xaAirH2lEmitFresh("i64", "l.shr", [[sym("var"), wv], [sym("imm-i"), 8n]], st);
  } else if (al_truthy(xaStrIn(ty, "be16", "be32"))) {
    const sw = xaAirH2lEmitFresh(mty, "l.bswap", [[sym("var"), wv]], st);
    const zr = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(sw)]], tail(sw));
    if (al_equal(ty, "be32")) {
      return zr;
    } else {
      return xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(zr)], [sym("imm-i"), 65535n]], tail(zr));
    }
  } else {
    return xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), wv]], st);
  }
}

/**
 * Emit the string tag and fixnum index checks of a word load (each skipped when proven) and return the state
 * positioned in the block where both passed; a failed check branches to `sblk`.
 */
export function xaAirH2lWordStrGuards(sOp: unknown, idxOp: unknown, knownStr: unknown, idxKnown: unknown, sblk: unknown, src: unknown, st1: unknown): unknown {
  if ((al_truthy(knownStr) && al_truthy(idxKnown))) {
    return st1;
  } else if (al_truthy(knownStr)) {
    const brl = xaAirH2lFreshBlk(st1);
    const lblk = head(brl);
    const wir = xaAirH2lEmitFresh("i64", "l.val.bits", [idxOp], tail(brl));
    const itr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wir)], [sym("imm-i"), 7n]], tail(wir));
    const ifr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(itr)], [sym("imm-i"), 0n]], tail(itr));
    const s0 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ifr), lblk, null, sblk, null, src), tail(ifr));
    return xaAirH2lOpenBlk(lblk, null, null, s0);
  } else {
    const brl = xaAirH2lFreshBlk(st1);
    const lblk = head(brl);
    const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [sOp], tail(brl));
    const tgr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
    const i2r = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 2n]], tail(tgr));
    const s0 = (
      al_truthy(idxKnown)
        ? xaAirH2lCloseBlk(xaAirH2lBrTerm(head(i2r), lblk, null, sblk, null, src), tail(i2r))
        : (() => {
          const brix = xaAirH2lFreshBlk(tail(i2r));
          const ixblk = head(brix);
          const s0a = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(i2r), ixblk, null, sblk, null, src), tail(brix));
          const s0b = xaAirH2lOpenBlk(ixblk, null, null, s0a);
          const wir = xaAirH2lEmitFresh("i64", "l.val.bits", [idxOp], s0b);
          const itr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wir)], [sym("imm-i"), 7n]], tail(wir));
          const ifr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(itr)], [sym("imm-i"), 0n]], tail(itr));
          return xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ifr), lblk, null, sblk, null, src), tail(ifr));
        })()
    );
    return xaAirH2lOpenBlk(lblk, null, null, s0);
  }
}

/**
 * The 64-bit loads keep only fixnum-range words inline, `raw` being the loaded word and `sh` its tagged shift:
 * `i64s` when shifting the tag back out restores the signed word, `u64` when the top four bits are clear. Any other
 * word branches to `sblk`, whose runtime call boxes the exact BigInt. Every narrower kind fits and passes `st` on.
 */
export function xaAirH2lWordFixCheck(ty: unknown, raw: unknown, sh: unknown, sblk: unknown, src: unknown, st: unknown): unknown {
  if (al_equal(ty, "i64s")) {
    const back = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), sh], [sym("imm-i"), 3n]], st);
    return xaAirH2lWordGuard("l.eq", [[sym("var"), head(back)], [sym("var"), raw]], sblk, src, tail(back));
  } else if (al_equal(ty, "u64")) {
    const top = xaAirH2lEmitFresh("i64", "l.shr", [[sym("var"), raw], [sym("imm-i"), 60n]], st);
    return xaAirH2lWordGuard("l.eq", [[sym("var"), head(top)], [sym("imm-i"), 0n]], sblk, src, tail(top));
  } else {
    return st;
  }
}

/**
 * Checked inline string read (`ty` "i8" for `byte`/`char-code-at`, else a word load) into a fixnum `dst`: a bad index
 * reaches the shared `bounds` trap and a failed guard re-runs `rtn`, so the hot path keeps no call and no join (a
 * 64-bit word outside the fixnum range joins from a cold `rtn` call that returns the exact BigInt).
 */
export function xaAirH2lEmitStrWord(sOp: unknown, idxOp: unknown, isI64Idx: unknown, knownStr: unknown, knownFixIdx: unknown, constK: unknown, ty: unknown, rtn: unknown, dst: unknown, st: unknown): unknown {
  const hasConstK = al_bool((!(constK === null)));
  const span = xaAirH2lWordSpan(ty);
  const mem = xaAirH2lWordMem(ty);
  const idxKnown = (al_truthy(isI64Idx) ? isI64Idx : (al_truthy(knownFixIdx) ? knownFixIdx : hasConstK));
  if (((span === 1n) &&
    al_truthy(knownStr) &&
    al_truthy(idxKnown) &&
    (!al_truthy(isI64Idx)) &&
    al_truthy(xaAirH2lVsInbP(dst, st)))) {
    const uir = xaAirH2lWordRawIdx(idxOp, null, constK, st);
    const b8r = (
      al_truthy(hasConstK)
        ? xaAirH2lEmitFresh(
          head(mem),
          "l.load",
          [[sym("imm-type"), head(mem)], sOp, [sym("imm-i"), (tail(mem) + constK)]],
          tail(uir)
        )
        : xaAirH2lEmitFresh(
          head(mem),
          "l.loadx",
          [[sym("imm-type"), head(mem)], sOp, head(uir), [sym("imm-i"), 1n], [sym("imm-i"), tail(mem)]],
          tail(uir)
        )
    );
    const zr = xaAirH2lWordValue(ty, head(mem), head(b8r), tail(b8r));
    const shr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(zr)], [sym("imm-i"), 3n]], tail(zr));
    return xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(shr)]], [["tag0", true]], tail(shr));
  } else {
    const src = xaAirH2lStSrc(st);
    const brg = xaAirH2lFreshBlk(st);
    const brt = xaAirH2lEnsureTypeTrapBlk("bounds", src, tail(brg));
    const st4 = xaAirH2lWordStrGuards(sOp, idxOp, knownStr, idxKnown, head(brg), src, tail(brt));
    const uir = xaAirH2lWordRawIdx(idxOp, isI64Idx, constK, st4);
    const lr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], sOp, [sym("imm-i"), 6n]], tail(uir));
    const cr = xaAirH2lWordBoundsTr(head(uir), head(lr), span, (al_bool((span === 1n)) && al_bool((!al_truthy(hasConstK)))), head(brt), src, tail(lr));
    const st5 = (() => {
      const __th_1 = tail(tail(cr));
      const __th_2 = xaAirH2lFinishLocalTrapBlk("bounds", head(brt), src, __th_1);
      return xaAirH2lWordGuardTrap((al_truthy(knownStr) ? idxKnown : null), head(brg), sOp, idxOp, isI64Idx, rtn, src, __th_2);
    })();
    const st6 = xaAirH2lOpenBlk(head(cr), ((nth(1n, cr) === null) ? null : [[nth(1n, cr), "i64", null]]), null, st5);
    const uiOp = ((nth(1n, cr) === null) ? head(uir) : [sym("var"), nth(1n, cr)]);
    const b8r = (
      al_truthy(hasConstK)
        ? xaAirH2lEmitFresh(
          head(mem),
          "l.load",
          [[sym("imm-type"), head(mem)], sOp, [sym("imm-i"), (tail(mem) + constK)]],
          st6
        )
        : xaAirH2lEmitFresh(
          head(mem),
          "l.loadx",
          [[sym("imm-type"), head(mem)], sOp, uiOp, [sym("imm-i"), 1n], [sym("imm-i"), tail(mem)]],
          st6
        )
    );
    const zr = xaAirH2lWordValue(ty, head(mem), head(b8r), tail(b8r));
    if ((al_truthy(xaStrIn(ty, "i64s", "u64")) &&
      al_truthy(xaSbHasP(dst, xaAirH2lStElideu64(tail(zr)))))) {
      return xaWordU64PutMap(dst, head(zr), al_equal(ty, "i64s"), tail(zr));
    } else {
      const shr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(zr)], [sym("imm-i"), 3n]], tail(zr));
      if (al_truthy(xaStrIn(ty, "i64s", "u64"))) {
        return xaAirH2lWordEmitWide(ty, head(zr), head(shr), sOp, idxOp, isI64Idx, rtn, dst, src, tail(shr));
      } else {
        return xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(shr)]], [["tag0", true]], tail(shr));
      }
    }
  }
}

/**
 * Tags the 64-bit word `raw` (tagged shift `sh`) into `dst` when it fits a fixnum (xa-air-h2l-word-fix-check); any
 * other word joins from a cold `rtn` call on the original operands, which returns the exact BigInt.
 */
export function xaAirH2lWordEmitWide(ty: unknown, raw: unknown, sh: unknown, sOp: unknown, idxOp: unknown, isI64Idx: unknown, rtn: unknown, dst: unknown, src: unknown, st: unknown): unknown {
  const brs = xaAirH2lFreshBlk(st);
  const sblk = head(brs);
  const brj = xaAirH2lFreshBlk(tail(brs));
  const jblk = head(brj);
  const stf = xaAirH2lWordFixCheck(ty, raw, sh, sblk, src, tail(brj));
  const fwr = xaAirH2lEmitFreshAttrs("val", "l.fix.word", [[sym("var"), sh]], [["tag0", true]], stf);
  const st7 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fwr)], src), tail(fwr));
  const st8 = xaAirH2lOpenBlk(sblk, null, ["cold"], st7);
  const boxr = (al_truthy(isI64Idx) ? xaAirH2lBoxI64Idx(idxOp, st8) : cons(idxOp, st8));
  const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), rtn], sOp, head(boxr)], tail(boxr));
  const st9 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(svr)], src), tail(svr));
  return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st9);
}

/**
 * Check untagged `ui-op` (first byte, then a word's last) against length `n` into a fresh load block, else `tblk`;
 * `rebase` re-enters a negative index plus `n` from a cold block. Returns `(load-blk index-param-or-nil . st)`.
 */
export function xaAirH2lWordBoundsTr(uiOp: unknown, n: unknown, span: unknown, rebase: unknown, tblk: unknown, src: unknown, st: unknown): unknown {
  const brl = xaAirH2lFreshBlk(st);
  const pr = (al_truthy(rebase) ? xaAirH2lFreshVal(tail(brl)) : cons(null, tail(brl)));
  const st1 = ((al_truthy(rebase) && (!(al_eq(xaAirVOpTag(uiOp), sym("var"))))) ? (() => {
    const ar = xaAirH2lEmitFresh("i64", "l.add", [[sym("var"), n], uiOp], tail(pr));
    const c2 = xaAirH2lEmitFresh("b1", "l.ult", [[sym("var"), head(ar)], [sym("var"), n]], tail(ar));
    return xaAirH2lCloseBlk(xaAirH2lBrTerm(head(c2), head(brl), [head(ar)], tblk, null, src), tail(c2));
  })() : (al_truthy(rebase) ? (() => {
    const c1 = xaAirH2lEmitFresh("b1", "l.ult", [uiOp, [sym("var"), n]], tail(pr));
    const brn = xaAirH2lFreshBlk(tail(c1));
    const s0 = (() => {
      const __th_1 = tail(brn);
      const __th_2 = xaAirH2lCloseBlk(
        xaAirH2lBrTerm(head(c1), head(brl), [xaAirVOpArg1(uiOp)], head(brn), null, src),
        __th_1
      );
      return xaAirH2lOpenBlk(head(brn), null, ["cold"], __th_2);
    })();
    const ar = xaAirH2lEmitFresh("i64", "l.add", [uiOp, [sym("var"), n]], s0);
    const c2 = xaAirH2lEmitFresh("b1", "l.ult", [[sym("var"), head(ar)], [sym("var"), n]], tail(ar));
    return xaAirH2lCloseBlk(xaAirH2lBrTerm(head(c2), head(brl), [head(ar)], tblk, null, src), tail(c2));
  })() : (() => {
    const c1 = xaAirH2lEmitFresh("b1", "l.ult", [uiOp, [sym("var"), n]], tail(pr));
    const more = xaAirH2lFreshBlk(tail(c1));
    const c2 = (
      (span === 1n)
        ? cons(head(c1), tail(more))
        : (() => {
          const s0 = (() => {
            const __th_1 = tail(more);
            const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(c1), head(more), null, tblk, null, src), __th_1);
            return xaAirH2lOpenBlk(head(more), null, null, __th_2);
          })();
          const last = xaAirH2lEmitFresh("i64", "l.add", [uiOp, [sym("imm-i"), al_wrap((span - 1n))]], s0);
          return xaAirH2lEmitFresh("b1", "l.ult", [[sym("var"), head(last)], [sym("var"), n]], tail(last));
        })()
    );
    return xaAirH2lCloseBlk(xaAirH2lBrTerm(head(c2), head(brl), null, tblk, null, src), tail(c2));
  })()));
  return cons(head(brl), cons(head(pr), st1));
}

/**
 * Unless `skip`, emit the cold block `gblk` of a failed string or index guard: `rtn` on the original operands (a raw
 * i64 index boxed, saturating) raises the exact error.
 */
export function xaAirH2lWordGuardTrap(skip: unknown, gblk: unknown, sOp: unknown, idxOp: unknown, isI64Idx: unknown, rtn: unknown, src: unknown, st: unknown): unknown {
  if (al_truthy(skip)) {
    return st;
  } else {
    const st1 = xaAirH2lOpenBlk(gblk, null, ["cold"], st);
    const boxr = (al_truthy(isI64Idx) ? xaAirH2lBoxI64Idx(idxOp, st1) : cons(idxOp, st1));
    return xaAirH2lCloseTrapCall(rtn, sOp, head(boxr), src, tail(boxr));
  }
}

/**
 * Raw string index operand of a checked read: the constant offset, the raw i64 index, or the untagged fixnum
 * index, as `(operand . state)`.
 */
export function xaAirH2lWordRawIdx(idxOp: unknown, isI64Idx: unknown, constK: unknown, st: unknown): unknown {
  if ((!(constK === null))) {
    return cons([sym("imm-i"), constK], st);
  } else if (al_truthy(isI64Idx)) {
    return cons(idxOp, st);
  } else {
    const wir = xaAirH2lEmitFresh("i64", "l.val.bits", [idxOp], st);
    const sr = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(wir)], [sym("imm-i"), 3n]], tail(wir));
    return cons([sym("var"), head(sr)], tail(sr));
  }
}

/**
 * Unsigned bounds check of a span-byte string read at raw index ui-op against the length at +6: the first byte,
 * then (span > 1) the last one, since adding span - 1 to an index below the length cannot wrap. Returns the state
 * opened in `fblk`, where both held; a failure branches to `sblk`.
 */
export function xaAirH2lWordBounds(sOp: unknown, uiOp: unknown, span: unknown, fblk: unknown, sblk: unknown, src: unknown, st: unknown): unknown {
  const lr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], sOp, [sym("imm-i"), 6n]], st);
  const bndr = (
    (span === 1n)
      ? xaAirH2lEmitFresh("b1", "l.ult", [uiOp, [sym("var"), head(lr)]], tail(lr))
      : (() => {
        const first = xaAirH2lEmitFresh("b1", "l.ult", [uiOp, [sym("var"), head(lr)]], tail(lr));
        const more = xaAirH2lFreshBlk(tail(first));
        const sb = (() => {
          const __th_1 = tail(more);
          const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(first), head(more), null, sblk, null, src), __th_1);
          return xaAirH2lOpenBlk(head(more), null, null, __th_2);
        })();
        const last = xaAirH2lEmitFresh("i64", "l.add", [uiOp, [sym("imm-i"), al_wrap((span - 1n))]], sb);
        return xaAirH2lEmitFresh("b1", "l.ult", [[sym("var"), head(last)], [sym("var"), head(lr)]], tail(last));
      })()
  );
  const __th_1 = tail(bndr);
  const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(bndr), fblk, null, sblk, null, src), __th_1);
  return xaAirH2lOpenBlk(fblk, null, null, __th_2);
}

/**
 * Selects the float string load `call.rt` sites lowered inline by xa-air-h2l-word-emit-f64 (two tagged arguments);
 * the H-to-L box-elision scan uses the same test, since every such site joins an unboxed f64.
 */
export function xaAirH2lWordF64P(cname: unknown, args: unknown, valtbl: unknown): unknown {
  return (
    al_truthy(xaWordRtF64P(cname))
      ? (
        al_bool((xaListLen(args) === 3n)) &&
        (
          al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
          al_equal(xaAirVOpType(nth(2n, args), valtbl), "val")
        )
      )
      : null
  );
}

/**
 * Load the float at raw index ui-op (constant offset ck when known) as `(f64-var . state)`: one unaligned f64 load,
 * an f32 load widened by `l.cvt.f64.f32` (exact), or a byte-swapped i64 bitcast to f64 for the big-endian load.
 */
export function xaAirH2lWordF64Load(cname: unknown, sOp: unknown, uiOp: unknown, ck: unknown, st: unknown): unknown {
  const mty = (al_equal(cname, "rt_b_bytes_f64_at") ? "f64" : (al_equal(cname, "rt_b_bytes_f32_at") ? "f32" : "i64"));
  const lr = (
    (ck === null)
      ? xaAirH2lEmitFresh(
        mty,
        "l.loadx",
        [[sym("imm-type"), mty], sOp, uiOp, [sym("imm-i"), 1n], [sym("imm-i"), 14n]],
        st
      )
      : xaAirH2lEmitFresh(mty, "l.load", [[sym("imm-type"), mty], sOp, [sym("imm-i"), (14n + ck)]], st)
  );
  if (al_equal(mty, "f64")) {
    return lr;
  } else if (al_equal(mty, "f32")) {
    return xaAirH2lEmitFresh("f64", "l.cvt.f64.f32", [[sym("var"), head(lr)]], tail(lr));
  } else {
    const sw = xaAirH2lEmitFresh("i64", "l.bswap", [[sym("var"), head(lr)]], tail(lr));
    return xaAirH2lEmitFresh("f64", "l.bitcast", [[sym("imm-type"), "f64"], [sym("var"), head(sw)]], tail(sw));
  }
}

/**
 * Lowers a float string load inline: string tag and fixnum index guards (each skipped when proven), the unsigned
 * bounds check, one load converted to an unboxed f64 and its box, which an f64 consumer elides. A failed check
 * calls the runtime routine (cold) for the error, whose boxed result the join unboxes.
 */
export function xaAirH2lWordEmitF64(cname: unknown, args: unknown, origArgs: unknown, ak1: unknown, ak2: unknown, kmap: unknown, valtbl: unknown, blocks: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  const sOp = nth(1n, args);
  const idxOp = nth(2n, args);
  const ck = xaAirH2lConstNonnegIdx(idxOp, null, xaAirH2lConstFixnum(idxOp, valtbl, blocks), 268435450n);
  const kf = (
    (!(ck === null))
      ? true
      : (
        al_equal(ak2, "fix")
          ? true
          : al_or(xaAirH2lOpIsKindP(idxOp, kmap, "fix"), () => xaAirH2lOpKnownFixP(idxOp, valtbl, blocks))
      )
  );
  const src = xaAirH2lStSrc(st);
  const brf = xaAirH2lFreshBlk(st);
  const brs = xaAirH2lFreshBlk(tail(brf));
  const sblk = head(brs);
  const brj = xaAirH2lFreshBlk(tail(brs));
  const jblk = head(brj);
  const st4 = xaAirH2lWordStrGuards(sOp, idxOp, xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, "string"), kf, sblk, src, tail(brj));
  const uir = xaAirH2lWordRawIdx(idxOp, null, ck, st4);
  const st6 = xaAirH2lWordBounds(sOp, head(uir), (al_equal(cname, "rt_b_bytes_f32_at") ? 4n : 8n), head(brf), sblk, src, tail(uir));
  const fr = xaAirH2lWordF64Load(cname, sOp, head(uir), ck, st6);
  const st7 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fr)], src), tail(fr));
  const st8 = xaAirH2lOpenBlk(sblk, null, ["cold"], st7);
  const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), cname], sOp, idxOp], st8);
  const uvr = xaAirH2lEmitFresh(
    "f64",
    "call.rt",
    [[sym("imm-sym"), "rt_f64_unbox"], [sym("var"), head(svr)]],
    tail(svr)
  );
  const st9 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(uvr)], src), tail(uvr));
  const fvr = xaAirH2lFreshVal(st9);
  const st10 = xaAirH2lOpenBlk(jblk, [[head(fvr), "f64", null]], null, tail(fvr));
  return tail(xaAirH2lBoxF64To(head(fvr), dst, facts, attrs, st10));
}

/**
 * Selects the `rt_b_f64_to_bits` sites lowered inline (one tagged argument and a destination). The H-to-L
 * box-elision scan applies the same test, since such a site reads its operand from `f64-unbox-map` when the
 * producer's box was elided.
 */
export function xaAirH2lWordF2bP(cname: unknown, args: unknown, valtbl: unknown, dst: unknown): unknown {
  return (
    al_equal(cname, "rt_b_f64_to_bits") &&
    (
      al_bool((xaListLen(args) === 2n)) &&
      (al_bool((!(dst === null))) && al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))
    )
  );
}

/**
 * Lowers `(f64->bits x)` inline: the unboxed f64 (an elided box's value, a proven f64's payload or a checked box),
 * its raw bits by `l.bitcast`, tagged in place when the top four bits are clear. Anything but an f64 (the runtime
 * raises) and a pattern from 2^60 up (the runtime returns the exact BigInt) join from a cold `rt_b_f64_to_bits`
 * call, which re-boxes an elided operand.
 */
export function xaAirH2lWordEmitF2b(xOp: unknown, kf: unknown, dst: unknown, st: unknown): unknown {
  if ((al_truthy(kf) && al_truthy(xaSbHasP(dst, xaAirH2lStElideu64(st))))) {
    const fr = xaAirH2lUnboxF64Chk(xOp, true, null, xaAirH2lStSrc(st), st);
    const br = xaAirH2lEmitFresh("i64", "l.bitcast", [[sym("imm-type"), "i64"], [sym("var"), head(fr)]], tail(fr));
    return xaWordU64PutMap(dst, head(br), null, tail(br));
  } else {
    const uv = xaAirH2lLookupUnboxedF64(xOp, st);
    const src = xaAirH2lStSrc(st);
    const brs = xaAirH2lFreshBlk(st);
    const sblk = head(brs);
    const brj = xaAirH2lFreshBlk(tail(brs));
    const jblk = head(brj);
    const fr = xaAirH2lUnboxF64Chk(xOp, kf, sblk, src, tail(brj));
    const br = xaAirH2lEmitFresh("i64", "l.bitcast", [[sym("imm-type"), "i64"], [sym("var"), head(fr)]], tail(fr));
    const st1 = xaAirH2lWordFixCheck("u64", head(br), null, sblk, src, tail(br));
    const shr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(br)], [sym("imm-i"), 3n]], st1);
    const fwr = xaAirH2lEmitFreshAttrs("val", "l.fix.word", [[sym("var"), head(shr)]], [["tag0", true]], tail(shr));
    const st2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fwr)], src), tail(fwr));
    const st3 = xaAirH2lOpenBlk(sblk, null, ["cold"], st2);
    const ar = (
      (uv === null)
        ? cons(xOp, st3)
        : (() => {
          const bx = xaAirH2lBoxF64To(uv, null, null, null, st3);
          return cons([sym("var"), head(bx)], tail(bx));
        })()
    );
    const cr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), "rt_b_f64_to_bits"], head(ar)], tail(ar));
    const st4 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(cr)], src), tail(cr));
    return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st4);
  }
}

/**
 * Selects the `rt_b_bits_to_f64` sites lowered inline (one tagged argument). The H-to-L box-elision scan uses the
 * same test, since every such site joins an unboxed f64 under its (elidable) box.
 */
export function xaAirH2lWordB2fP(cname: unknown, args: unknown, valtbl: unknown): unknown {
  return (
    al_equal(cname, "rt_b_bits_to_f64") &&
    (al_bool((xaListLen(args) === 2n)) && al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))
  );
}

/**
 * The BigInt half of the inline `bits->f64`, from its own block: a two-limb BigInt with a non-negative sign (the
 * canonical form of every pattern from 2^60 up) is the pattern itself, one 64-bit load of its limbs; any other value
 * branches to `sblk`. Returns `(f64-var . state)`.
 */
export function xaAirH2lWordB2fBig(xOp: unknown, w: unknown, sblk: unknown, src: unknown, st: unknown): unknown {
  const tg = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), w], [sym("imm-i"), 7n]], st);
  const st1 = xaAirH2lWordGuard("l.eq", [[sym("var"), head(tg)], [sym("imm-i"), 6n]], sblk, src, tail(tg));
  const nl = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], xOp, [sym("imm-i"), 10n]], st1);
  const st2 = xaAirH2lWordGuard("l.eq", [[sym("var"), head(nl)], [sym("imm-i"), 2n]], sblk, src, tail(nl));
  const sg = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], xOp, [sym("imm-i"), 2n]], st2);
  const sh = xaAirH2lEmitFresh("i64", "l.shr", [[sym("var"), head(sg)], [sym("imm-i"), 63n]], tail(sg));
  const st3 = xaAirH2lWordGuard("l.eq", [[sym("var"), head(sh)], [sym("imm-i"), 0n]], sblk, src, tail(sh));
  const lr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], xOp, [sym("imm-i"), 18n]], st3);
  return xaAirH2lEmitFresh("f64", "l.bitcast", [[sym("imm-type"), "f64"], [sym("var"), head(lr)]], tail(lr));
}

/**
 * Lowers `(bits->f64 u)` inline: a non-negative fixnum (one test of its tag and sign bits; the sign alone when `kf`
 * proves a fixnum) untags to the pattern, a canonical BigInt (xa-air-h2l-word-b2f-big) loads it, and either bitcasts
 * to the unboxed f64 its box wraps (elided for an f64 consumer). A negative, oversized or non-integer value joins from
 * the cold `rt_b_bits_to_f64` call, which owns the exact range check and the errors.
 */
export function xaAirH2lWordEmitB2f(xOp: unknown, kf: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  const u64v = xaWordU64LookupCanon(xOp, st);
  if ((!(u64v === null))) {
    const fr = xaAirH2lEmitFresh("f64", "l.bitcast", [[sym("imm-type"), "f64"], [sym("var"), u64v]], st);
    return tail(xaAirH2lBoxF64To(head(fr), dst, facts, attrs, tail(fr)));
  } else {
    const src = xaAirH2lStSrc(st);
    const brs = xaAirH2lFreshBlk(st);
    const sblk = head(brs);
    const brb = (al_truthy(kf) ? cons(sblk, tail(brs)) : xaAirH2lFreshBlk(tail(brs)));
    const bblk = head(brb);
    const brj = xaAirH2lFreshBlk(tail(brb));
    const jblk = head(brj);
    const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [xOp], tail(brj));
    const sg = xaAirH2lEmitFresh("i64", "l.shr", [[sym("var"), head(wr)], [sym("imm-i"), 63n]], tail(wr));
    const tr = (
      al_truthy(kf)
        ? cons(head(sg), tail(sg))
        : (() => {
          const tg = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(sg));
          return xaAirH2lEmitFresh("i64", "l.or", [[sym("var"), head(tg)], [sym("var"), head(sg)]], tail(tg));
        })()
    );
    const st1 = xaAirH2lWordGuard("l.eq", [[sym("var"), head(tr)], [sym("imm-i"), 0n]], bblk, src, tail(tr));
    const rr = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(wr)], [sym("imm-i"), 3n]], st1);
    const fr = xaAirH2lEmitFresh("f64", "l.bitcast", [[sym("imm-type"), "f64"], [sym("var"), head(rr)]], tail(rr));
    const st2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fr)], src), tail(fr));
    const st3 = (
      al_truthy(kf)
        ? st2
        : (() => {
          const gr = xaAirH2lWordB2fBig(xOp, head(wr), sblk, src, xaAirH2lOpenBlk(bblk, null, null, st2));
          return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(gr)], src), tail(gr));
        })()
    );
    const st4 = xaAirH2lOpenBlk(sblk, null, ["cold"], st3);
    const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), "rt_b_bits_to_f64"], xOp], st4);
    const uvr = xaAirH2lEmitFresh(
      "f64",
      "call.rt",
      [[sym("imm-sym"), "rt_f64_unbox"], [sym("var"), head(svr)]],
      tail(svr)
    );
    const st5 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(uvr)], src), tail(uvr));
    const fvr = xaAirH2lFreshVal(st5);
    const st6 = xaAirH2lOpenBlk(jblk, [[head(fvr), "f64", null]], null, tail(fvr));
    return tail(xaAirH2lBoxF64To(head(fvr), dst, facts, attrs, st6));
  }
}

/** Selects the `rt_b_i64_{popcnt,ctz,clz}` sites lowered inline (one tagged argument and a destination). */
export function xaAirH2lWordBitopP(cname: unknown, args: unknown, valtbl: unknown, dst: unknown): unknown {
  return (
    al_truthy(xaWordRtBitopP(cname))
      ? (
        al_bool((xaListLen(args) === 2n)) &&
        (al_bool((!(dst === null))) && al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))
      )
      : null
  );
}

/**
 * Lowers `(i64-popcnt x)` / `(i64-ctz x)` / `(i64-clz x)` inline to native `l.popcnt`/`l.ctz`/`l.clz`.
 * Proven fixnums emit zero branches and zero calls; unproven values guard tag 0 and delegate BigInt/errors cold.
 */
export function xaAirH2lWordEmitBitop(cname: unknown, xOp: unknown, kf: unknown, dst: unknown, st: unknown): unknown {
  const lop = xaWordBitopLop(cname);
  const u64v = xaWordU64Lookup(xOp, st);
  if ((!(u64v === null))) {
    const br = xaAirH2lEmitFresh("i64", lop, [[sym("var"), u64v]], st);
    const sr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(br)], [sym("imm-i"), 3n]], tail(br));
    return xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(sr)]], [["tag0", true]], tail(sr));
  } else if (al_truthy(kf)) {
    const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [xOp], st);
    const ur = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(wr)], [sym("imm-i"), 3n]], tail(wr));
    const br = xaAirH2lEmitFresh("i64", lop, [[sym("var"), head(ur)]], tail(ur));
    const sr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(br)], [sym("imm-i"), 3n]], tail(br));
    return xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(sr)]], [["tag0", true]], tail(sr));
  } else {
    const src = xaAirH2lStSrc(st);
    const brs = xaAirH2lFreshBlk(st);
    const sblk = head(brs);
    const brj = xaAirH2lFreshBlk(tail(brs));
    const jblk = head(brj);
    const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [xOp], tail(brj));
    const tg = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
    const st1 = xaAirH2lWordGuard("l.eq", [[sym("var"), head(tg)], [sym("imm-i"), 0n]], sblk, src, tail(tg));
    const ur = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(wr)], [sym("imm-i"), 3n]], st1);
    const br = xaAirH2lEmitFresh("i64", lop, [[sym("var"), head(ur)]], tail(ur));
    const sr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(br)], [sym("imm-i"), 3n]], tail(br));
    const fwr = xaAirH2lEmitFreshAttrs("val", "l.fix.word", [[sym("var"), head(sr)]], [["tag0", true]], tail(sr));
    const st2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fwr)], src), tail(fwr));
    const st3 = xaAirH2lOpenBlk(sblk, null, ["cold"], st2);
    const cr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), cname], xOp], st3);
    const st4 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(cr)], src), tail(cr));
    return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st4);
  }
}

/**
 * Emit exact little-endian load of `width` (2, 4, or 7) bytes from u8-vec `v-op` at raw index `ui-op` or constant
 * `const-k`; width 7 composes i32 + i16 + i8 so byte `off + 7` is never read. Returns `(i64-var . state)`.
 */
export function xaAirH2lWordU8loadRaw(vOp: unknown, uiOp: unknown, constK: unknown, width: unknown, st: unknown): unknown {
  const hasCk = al_bool((!(constK === null)));
  if ((width === 2n)) {
    const lr = (
      al_truthy(hasCk)
        ? xaAirH2lEmitFresh(
          "i16",
          "l.load",
          [[sym("imm-type"), "i16"], vOp, [sym("imm-i"), (11n + constK)]],
          st
        )
        : xaAirH2lEmitFresh(
          "i16",
          "l.loadx",
          [[sym("imm-type"), "i16"], vOp, uiOp, [sym("imm-i"), 1n], [sym("imm-i"), 11n]],
          st
        )
    );
    return xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(lr)]], tail(lr));
  } else if ((width === 4n)) {
    const lr = (
      al_truthy(hasCk)
        ? xaAirH2lEmitFresh(
          "i32",
          "l.load",
          [[sym("imm-type"), "i32"], vOp, [sym("imm-i"), (11n + constK)]],
          st
        )
        : xaAirH2lEmitFresh(
          "i32",
          "l.loadx",
          [[sym("imm-type"), "i32"], vOp, uiOp, [sym("imm-i"), 1n], [sym("imm-i"), 11n]],
          st
        )
    );
    return xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(lr)]], tail(lr));
  } else {
    const l0 = (
      al_truthy(hasCk)
        ? xaAirH2lEmitFresh(
          "i32",
          "l.load",
          [[sym("imm-type"), "i32"], vOp, [sym("imm-i"), (11n + constK)]],
          st
        )
        : xaAirH2lEmitFresh(
          "i32",
          "l.loadx",
          [[sym("imm-type"), "i32"], vOp, uiOp, [sym("imm-i"), 1n], [sym("imm-i"), 11n]],
          st
        )
    );
    const z0 = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(l0)]], tail(l0));
    const l1 = (
      al_truthy(hasCk)
        ? xaAirH2lEmitFresh(
          "i16",
          "l.load",
          [[sym("imm-type"), "i16"], vOp, [sym("imm-i"), (15n + constK)]],
          tail(z0)
        )
        : xaAirH2lEmitFresh(
          "i16",
          "l.loadx",
          [[sym("imm-type"), "i16"], vOp, uiOp, [sym("imm-i"), 1n], [sym("imm-i"), 15n]],
          tail(z0)
        )
    );
    const z1 = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(l1)]], tail(l1));
    const s1 = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(z1)], [sym("imm-i"), 32n]], tail(z1));
    const o1 = xaAirH2lEmitFresh("i64", "l.or", [[sym("var"), head(z0)], [sym("var"), head(s1)]], tail(s1));
    const l2 = (
      al_truthy(hasCk)
        ? xaAirH2lEmitFresh(
          "i8",
          "l.load",
          [[sym("imm-type"), "i8"], vOp, [sym("imm-i"), (17n + constK)]],
          tail(o1)
        )
        : xaAirH2lEmitFresh(
          "i8",
          "l.loadx",
          [[sym("imm-type"), "i8"], vOp, uiOp, [sym("imm-i"), 1n], [sym("imm-i"), 17n]],
          tail(o1)
        )
    );
    const z2 = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(l2)]], tail(l2));
    const s2 = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(z2)], [sym("imm-i"), 48n]], tail(z2));
    return xaAirH2lEmitFresh("i64", "l.or", [[sym("var"), head(o1)], [sym("var"), head(s2)]], tail(s2));
  }
}

/**
 * Checked inline u8-vec little-endian word read (`u8-vec-u{16,32,56}-at`) into fixnum `dst`: bad offsets hit the
 * shared `bounds` trap and wrong receivers delegate cold to `rtn`, keeping zero calls and zero joins on the hot path.
 */
export function xaAirH2lWordEmitU8load(vOp: unknown, idxOp: unknown, knownV: unknown, knownFix: unknown, constK: unknown, width: unknown, rtn: unknown, dst: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const hasCk = al_bool((!(constK === null)));
  const brg = (al_truthy(knownV) ? cons(null, st) : xaAirH2lFreshBlk(st));
  const brt = xaAirH2lEnsureTypeTrapBlk("bounds", src, tail(brg));
  const tblk = head(brt);
  const st1 = (al_truthy(knownV) ? tail(brt) : xaAirH2lEmitSubtagGuard(vOp, 248n, head(brg), src, tail(brt)));
  const st2 = ((al_truthy(hasCk) || al_truthy(knownFix)) ? st1 : xaAirH2lEmitFixGuard(idxOp, tblk, src, st1));
  const uir = xaAirH2lWordRawIdx(idxOp, null, constK, st2);
  const lr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], vOp, [sym("imm-i"), 3n]], tail(uir));
  const cr = (
    al_truthy(hasCk)
      ? (() => {
        const c1 = xaAirH2lEmitFresh(
          "b1",
          "l.ult",
          [[sym("imm-i"), (constK + (width - 1n))], [sym("var"), head(lr)]],
          tail(lr)
        );
        const brl = xaAirH2lFreshBlk(tail(c1));
        return cons(
          head(brl),
          cons(null, xaAirH2lCloseBlk(xaAirH2lBrTerm(head(c1), head(brl), null, tblk, null, src), tail(brl)))
        );
      })()
      : xaAirH2lWordBoundsTr(head(uir), head(lr), width, null, tblk, src, tail(lr))
  );
  const st5 = xaAirH2lFinishLocalTrapBlk("bounds", tblk, src, tail(tail(cr)));
  const st6 = (
    al_truthy(knownV)
      ? st5
      : xaAirH2lCloseTrapCall(rtn, vOp, idxOp, src, xaAirH2lOpenBlk(head(brg), null, ["cold"], st5))
  );
  const st7 = xaAirH2lOpenBlk(head(cr), null, null, st6);
  const zr = xaAirH2lWordU8loadRaw(vOp, head(uir), constK, width, st7);
  const shr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(zr)], [sym("imm-i"), 3n]], tail(zr));
  return xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(shr)]], [["tag0", true]], tail(shr));
}

/**
 * Emit exact little-endian store of the low `width` (2, 4, or 7) bytes of `raw-op` into u8-vec `v-op` at raw index
 * `ui-op` or constant `const-k`; width 7 uses exact 4+2+1 stores so byte `off + 7` is never touched.
 */
export function xaAirH2lWordU8setStore(vOp: unknown, uiOp: unknown, constK: unknown, rawOp: unknown, width: unknown, st: unknown): unknown {
  const hasCk = al_bool((!(constK === null)));
  if ((width === 2n)) {
    const t16 = xaAirH2lEmitFresh("i16", "l.trunc", [[sym("imm-type"), "i16"], rawOp], st);
    if (al_truthy(hasCk)) {
      return xaAirH2lEmitFacts(
        null,
        "l.store",
        [[sym("imm-type"), "i16"], vOp, [sym("imm-i"), (11n + constK)], [sym("var"), head(t16)]],
        null,
        null,
        tail(t16)
      );
    } else {
      return xaAirH2lEmitFacts(
        null,
        "l.storex",
        [
          [sym("imm-type"), "i16"],
          vOp,
          uiOp,
          [sym("imm-i"), 1n],
          [sym("imm-i"), 11n],
          [sym("var"), head(t16)]
        ],
        null,
        null,
        tail(t16)
      );
    }
  } else if ((width === 4n)) {
    const t32 = xaAirH2lEmitFresh("i32", "l.trunc", [[sym("imm-type"), "i32"], rawOp], st);
    if (al_truthy(hasCk)) {
      return xaAirH2lEmitFacts(
        null,
        "l.store",
        [[sym("imm-type"), "i32"], vOp, [sym("imm-i"), (11n + constK)], [sym("var"), head(t32)]],
        null,
        null,
        tail(t32)
      );
    } else {
      return xaAirH2lEmitFacts(
        null,
        "l.storex",
        [
          [sym("imm-type"), "i32"],
          vOp,
          uiOp,
          [sym("imm-i"), 1n],
          [sym("imm-i"), 11n],
          [sym("var"), head(t32)]
        ],
        null,
        null,
        tail(t32)
      );
    }
  } else {
    const t32 = xaAirH2lEmitFresh("i32", "l.trunc", [[sym("imm-type"), "i32"], rawOp], st);
    const s1 = (
      al_truthy(hasCk)
        ? xaAirH2lEmitFacts(
          null,
          "l.store",
          [[sym("imm-type"), "i32"], vOp, [sym("imm-i"), (11n + constK)], [sym("var"), head(t32)]],
          null,
          null,
          tail(t32)
        )
        : xaAirH2lEmitFacts(
          null,
          "l.storex",
          [
            [sym("imm-type"), "i32"],
            vOp,
            uiOp,
            [sym("imm-i"), 1n],
            [sym("imm-i"), 11n],
            [sym("var"), head(t32)]
          ],
          null,
          null,
          tail(t32)
        )
    );
    const r32 = xaAirH2lEmitFresh("i64", "l.shr", [rawOp, [sym("imm-i"), 32n]], s1);
    const t16 = xaAirH2lEmitFresh("i16", "l.trunc", [[sym("imm-type"), "i16"], [sym("var"), head(r32)]], tail(r32));
    const s2 = (
      al_truthy(hasCk)
        ? xaAirH2lEmitFacts(
          null,
          "l.store",
          [[sym("imm-type"), "i16"], vOp, [sym("imm-i"), (15n + constK)], [sym("var"), head(t16)]],
          null,
          null,
          tail(t16)
        )
        : xaAirH2lEmitFacts(
          null,
          "l.storex",
          [
            [sym("imm-type"), "i16"],
            vOp,
            uiOp,
            [sym("imm-i"), 1n],
            [sym("imm-i"), 15n],
            [sym("var"), head(t16)]
          ],
          null,
          null,
          tail(t16)
        )
    );
    const r48 = xaAirH2lEmitFresh("i64", "l.shr", [rawOp, [sym("imm-i"), 48n]], s2);
    const t8 = xaAirH2lEmitFresh("i8", "l.trunc", [[sym("imm-type"), "i8"], [sym("var"), head(r48)]], tail(r48));
    if (al_truthy(hasCk)) {
      return xaAirH2lEmitFacts(
        null,
        "l.store",
        [[sym("imm-type"), "i8"], vOp, [sym("imm-i"), (17n + constK)], [sym("var"), head(t8)]],
        null,
        null,
        tail(t8)
      );
    } else {
      return xaAirH2lEmitFacts(
        null,
        "l.storex",
        [
          [sym("imm-type"), "i8"],
          vOp,
          uiOp,
          [sym("imm-i"), 1n],
          [sym("imm-i"), 17n],
          [sym("var"), head(t8)]
        ],
        null,
        null,
        tail(t8)
      );
    }
  }
}

/**
 * Inline affine FBIP u8-vec word store (`rt_fbip_u8_vec_set_u{16,32,56}`), structured for `xa-air-opt-pwf` writable-flag
 * threading: checks sandbox != 2, subtag 248 (when unproven), `rt_w1d_vec_writable`, overflow-safe bounds, and fixnum
 * value BEFORE any byte store; non-writable, sandboxed, or invalid calls delegate cold to the runtime entry.
 */
export function xaAirH2lWordEmitU8set(width: unknown, args: unknown, knownV: unknown, knownI: unknown, knownX: unknown, constK: unknown, dst: unknown, st: unknown): unknown {
  const v = nth(1n, args);
  const idx = nth(2n, args);
  const x = nth(3n, args);
  const hasCk = al_bool((!(constK === null)));
  const src = xaAirH2lStSrc(st);
  const slow = xaAirH2lFreshBlk(st);
  const fail = head(slow);
  const join = xaAirH2lFreshBlk(tail(slow));
  const sbm = xaAirH2lEmitFresh(
    "i64",
    "l.tc.load",
    [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
    tail(join)
  );
  const s0 = xaAirH2lWordGuard("l.ne", [[sym("var"), head(sbm)], [sym("imm-i"), 2n]], fail, src, tail(sbm));
  const s1 = (al_truthy(knownV) ? s0 : xaAirH2lEmitSubtagGuard(v, 248n, fail, src, s0));
  const s3 = xaAirH2lWordOwnerGuard(v, fail, src, s1);
  const s4 = ((al_truthy(hasCk) || al_truthy(knownI)) ? s3 : xaAirH2lEmitFixGuard(idx, fail, src, s3));
  const lenr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], v, [sym("imm-i"), 3n]], s4);
  const br = (
    al_truthy(hasCk)
      ? cons(
        null,
        xaAirH2lWordGuard("l.ult", [[sym("imm-i"), (constK + (width - 1n))], [sym("var"), head(lenr)]], fail, src, tail(lenr))
      )
      : (() => {
        const iw = xaAirH2lEmitFresh("i64", "l.val.bits", [idx], tail(lenr));
        const ui = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(iw)], [sym("imm-i"), 3n]], tail(iw));
        const sb1 = xaAirH2lWordGuard("l.ule", [[sym("imm-i"), (width - 1n)], [sym("var"), head(lenr)]], fail, src, tail(ui));
        const lim = xaAirH2lEmitFresh("i64", "l.sub", [[sym("var"), head(lenr)], [sym("imm-i"), (width - 1n)]], sb1);
        return cons(
          [sym("var"), head(ui)],
          xaAirH2lWordGuard("l.ult", [[sym("var"), head(ui)], [sym("var"), head(lim)]], fail, src, tail(lim))
        );
      })()
  );
  const s6 = (al_truthy(knownX) ? tail(br) : xaAirH2lEmitFixGuard(x, fail, src, tail(br)));
  const xw = xaAirH2lEmitFresh("i64", "l.val.bits", [x], s6);
  const raw = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(xw)], [sym("imm-i"), 3n]], tail(xw));
  const s7 = xaAirH2lWordU8setStore(v, head(br), constK, [sym("var"), head(raw)], width, tail(raw));
  const s8 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(join), [xaAirVOpArg1(v)], src), s7);
  const s9 = xaAirH2lOpenBlk(fail, null, ["cold"], s8);
  const ret = xaAirH2lEmitFresh("val", "call.rt", args, s9);
  const s10 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(join), [head(ret)], src), tail(ret));
  return xaAirH2lOpenBlk(head(join), [[dst, "val", null]], null, s10);
}

/** Closed-world result kind of runtime label `rtn`: AIR-H proven fact, else `"int"` for exact-int u64/word ops. */
export function xaWordU64CwRtKind(rtn: unknown): unknown {
  const fk = xaAirLCwFactKind(xaAirOptHRtProvenFact(rtn));
  if ((!(al_eq(fk, sym("none"))))) {
    return fk;
  } else if ((al_truthy(xaWordU64CanonRtP(rtn)) ||
    al_truthy(xaStrIn(
      rtn,
      "rt_b_u64_to_i64",
      "rt_b_bytes_u64_at",
      "rt_b_bytes_i64_at",
      "rt_b_f64_to_bits",
      "rt_b_bytes_xxh64",
      "rt_b_i64_vec_ref"
    )))) {
    return "int";
  } else {
    return sym("none");
  }
}

/** Closure descriptor specs for all 25 u64 builtins (`xa-air-rt-bclo-table-b`). */
export function xaWordU64BcloSpecs(): unknown {
  return [
    ["u64", 1n],
    ["u64_to_i64", 1n],
    ["u64_not", 1n],
    ["u64_bswap", 1n],
    ["u64_add", 2n],
    ["u64_sub", 2n],
    ["u64_mul", 2n],
    ["u64_mulhi", 2n],
    ["u64_div", 2n],
    ["u64_rem", 2n],
    ["u64_add_carry", 2n],
    ["u64_sub_borrow", 2n],
    ["u64_and", 2n],
    ["u64_or", 2n],
    ["u64_xor", 2n],
    ["u64_shl", 2n],
    ["u64_shr", 2n],
    ["u64_sar", 2n],
    ["u64_rotl", 2n],
    ["u64_rotr", 2n],
    ["u64_eq", 2n],
    ["u64_lt", 2n],
    ["u64_le", 2n],
    ["u64_gt", 2n],
    ["u64_ge", 2n]
  ];
}

/** Unary u64 runtime labels (`u64`, `u64->i64`, `u64-not`, `u64-bswap`). */
export function xaWordU64Rt1P(rtn: unknown): unknown {
  return xaStrIn(rtn, "rt_b_u64", "rt_b_u64_to_i64", "rt_b_u64_not", "rt_b_u64_bswap");
}

/** Binary u64 runtime labels (arithmetic, mulhi, div/rem, carry/borrow, bitwise, shifts, rotates, compares). */
export function xaWordU64Rt2P(rtn: unknown): unknown {
  return xaStrIn(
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
  );
}

/** True for any u64 runtime builtin label (unary or binary). */
export function xaWordU64RtP(rtn: unknown): unknown {
  return al_or(xaWordU64Rt1P(rtn), () => xaWordU64Rt2P(rtn));
}

/** True for u64 runtime labels that produce a canonical unsigned 64-bit exact integer in `[0, 2^64 - 1]`. */
export function xaWordU64CanonRtP(rtn: unknown): unknown {
  return xaStrIn(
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
  );
}

/** AIR-L binary ALU opcode for a u64 runtime label, or nil. */
export function xaWordU64BinLop(rtn: unknown): unknown {
  if (al_equal(rtn, "rt_b_u64_add")) {
    return "l.add";
  } else if (al_equal(rtn, "rt_b_u64_sub")) {
    return "l.sub";
  } else if (al_equal(rtn, "rt_b_u64_mul")) {
    return "l.mul";
  } else if (al_equal(rtn, "rt_b_u64_mulhi")) {
    return "l.umulh";
  } else if (al_equal(rtn, "rt_b_u64_and")) {
    return "l.and";
  } else if (al_equal(rtn, "rt_b_u64_or")) {
    return "l.or";
  } else if (al_equal(rtn, "rt_b_u64_xor")) {
    return "l.xor";
  } else if (al_equal(rtn, "rt_b_u64_shl")) {
    return "l.shl";
  } else if (al_equal(rtn, "rt_b_u64_shr")) {
    return "l.shr";
  } else if (al_equal(rtn, "rt_b_u64_sar")) {
    return "l.sar";
  } else {
    return null;
  }
}

/** AIR-L unsigned comparison opcode for a u64 compare runtime label, or nil. */
export function xaWordU64CmpLop(rtn: unknown): unknown {
  if (al_equal(rtn, "rt_b_u64_eq")) {
    return "l.eq";
  } else if (al_equal(rtn, "rt_b_u64_lt")) {
    return "l.ult";
  } else if (al_equal(rtn, "rt_b_u64_le")) {
    return "l.ule";
  } else if (al_equal(rtn, "rt_b_u64_gt")) {
    return "l.ugt";
  } else if (al_equal(rtn, "rt_b_u64_ge")) {
    return "l.uge";
  } else {
    return null;
  }
}

/** Wrap any exact integer `n` into signed two's-complement 64-bit `[-2^63, 2^63 - 1]` for AIR-L `imm-i`. */
export function xaWordU64NormI64(n: unknown): unknown {
  const u = al_mod(n, 18446744073709551616n);
  if ((u >= 9223372036854775808n)) {
    return (u - 18446744073709551616n);
  } else {
    return u;
  }
}

/**
 * Extract a compile-time 64-bit signed integer `(t . i64)` from an AIR-H operand (`imm-i`, or `h.const` of
 * `imm-i` / interned `bigint` datum in `dkmap`), or nil.
 */
export function xaWordU64ConstI64(opnd: unknown, valtbl: unknown, blocks: unknown, dkmap: unknown): unknown {
  const tg = xaAirVOpTag(opnd);
  if (al_eq(tg, sym("imm-i"))) {
    const n = xaAirVOpArg1(opnd);
    if ((numberp(n) && (f64p(n) === null))) {
      return cons(true, xaWordU64NormI64(n));
    } else {
      return null;
    }
  } else if (al_eq(tg, sym("var"))) {
    const ve = xaAirVValEntry(xaAirVOpArg1(opnd), valtbl);
    if (((ve === null) ||
      (!(al_equal(al_str(nth(5n, ve)), "h.const"))) ||
      (!(numberp(nth(3n, ve)))) ||
      (!(numberp(nth(4n, ve)))) ||
      (nth(3n, ve) < 0n) ||
      (nth(4n, ve) < 0n))) {
      return null;
    } else {
      const dins = xaAirVInstAt(xaAirBlkInsts(xaAirVBlkAt(blocks, nth(3n, ve))), nth(4n, ve));
      const iargs = xaAirInstArgs(dins);
      const a0 = (pairp(iargs) ? head(iargs) : null);
      const atg = xaAirVOpTag(a0);
      if (al_eq(atg, sym("imm-i"))) {
        const n = xaAirVOpArg1(a0);
        if ((numberp(n) && (f64p(n) === null))) {
          return cons(true, xaWordU64NormI64(n));
        } else {
          return null;
        }
      } else if (al_eq(atg, sym("imm-data"))) {
        const v = xaSbGetVal(("$i:" + al_str(xaAirVOpArg1(a0))), dkmap);
        if ((numberp(v) && (f64p(v) === null))) {
          return cons(true, v);
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/**
 * Classify a compile-time constant operand in canonical unsigned `[0, 2^64 - 1]`: `'fix` (`< 2^60`), `'big`
 * (`2^60 <= v < 2^64`), or nil for negative/wider/non-constant operands.
 */
export function xaWordU64ConstCanon(opnd: unknown, valtbl: unknown, blocks: unknown, dkmap: unknown): unknown {
  const tg = xaAirVOpTag(opnd);
  if (al_eq(tg, sym("imm-i"))) {
    const n = xaAirVOpArg1(opnd);
    if ((numberp(n) && (f64p(n) === null) && (n >= 0n) && (n < 1152921504606846976n))) {
      return sym("fix");
    } else {
      return null;
    }
  } else if (al_eq(tg, sym("var"))) {
    const ve = xaAirVValEntry(xaAirVOpArg1(opnd), valtbl);
    if (((ve === null) ||
      (!(al_equal(al_str(nth(5n, ve)), "h.const"))) ||
      (!(numberp(nth(3n, ve)))) ||
      (!(numberp(nth(4n, ve)))) ||
      (nth(3n, ve) < 0n) ||
      (nth(4n, ve) < 0n))) {
      return null;
    } else {
      const dins = xaAirVInstAt(xaAirBlkInsts(xaAirVBlkAt(blocks, nth(3n, ve))), nth(4n, ve));
      const iargs = xaAirInstArgs(dins);
      const a0 = (pairp(iargs) ? head(iargs) : null);
      const atg = xaAirVOpTag(a0);
      if (al_eq(atg, sym("imm-i"))) {
        const n = xaAirVOpArg1(a0);
        if ((numberp(n) && (f64p(n) === null) && (n >= 0n) && (n < 1152921504606846976n))) {
          return sym("fix");
        } else {
          return null;
        }
      } else if (al_eq(atg, sym("imm-data"))) {
        if (al_truthy(xaSbHasP(("$u:" + al_str(xaAirVOpArg1(a0))), dkmap))) {
          return sym("big");
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/**
 * Record raw `i64` SSA vreg `rvar` in `u64-unbox-map` under `dst`: bare string for canonical `[0, 2^64 - 1]`
 * producers (`signed-p` = nil), or `(rvar . 'signed)` for signed `[-2^63, 2^63 - 1]` producers (`u64->i64`,
 * `bytes-i64-at`, `i64-vec-ref`). An unboxed consumer may skip only the domain checks guaranteed by its kind.
 */
export function xaWordU64PutMap(dst: unknown, rvar: unknown, signedP: unknown, st: unknown): unknown {
  return xaAirH2lStSetU64map(
    st,
    xaSbPut(dst, (al_truthy(signedP) ? cons(rvar, sym("signed")) : rvar), xaAirH2lStU64map(st))
  );
}

/** Look up an already-live raw `i64` SSA vreg for `val` operand `x-op` in `u64-unbox-map` (any domain kind), else nil. */
export function xaWordU64Lookup(xOp: unknown, st: unknown): unknown {
  if (al_eq(xaAirVOpTag(xOp), sym("var"))) {
    const e = xaSbGetVal(xaAirVOpArg1(xOp), xaAirH2lStU64map(st));
    if (stringp(e)) {
      return e;
    } else if (pairp(e)) {
      return head(e);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Look up a canonical `[0, 2^64 - 1]` raw `i64` vreg for `x-op` (for range-checked unsigned consumers like `bits->f64`). */
export function xaWordU64LookupCanon(xOp: unknown, st: unknown): unknown {
  if (al_eq(xaAirVOpTag(xOp), sym("var"))) {
    const e = xaSbGetVal(xaAirVOpArg1(xOp), xaAirH2lStU64map(st));
    if (stringp(e)) {
      return e;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Look up a signed `[-2^63, 2^63 - 1]` raw `i64` vreg for `x-op` (for range-checked signed consumers like `i64-vec-set`). */
export function xaWordU64LookupSigned(xOp: unknown, st: unknown): unknown {
  if (al_eq(xaAirVOpTag(xOp), sym("var"))) {
    const e = xaSbGetVal(xaAirVOpArg1(xOp), xaAirH2lStU64map(st));
    if (pairp(e)) {
      return head(e);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when `blocks[b..nb-1]` contains at least one `call.rt` to a `u64` runtime builtin. */
export function xaWordU64HasCallBlks(blocks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy(xaWordU64HasCallInsts(xaAirBlkInsts(al_vec_ref(blocks, b)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blocks, b)))))) {
    return true;
  } else {
    return xaWordU64HasCallBlks(blocks, al_wrap((b + 1n)), nb);
  }
}

/** True when `insts[i..n-1]` contains a `call.rt` to a `u64` runtime builtin. */
export function xaWordU64HasCallInsts(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    if ((al_equal(op, "call.rt") &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
      al_truthy(xaWordU64RtP(al_str(xaAirVOpArg1(head(args))))))) {
      return true;
    } else {
      return xaWordU64HasCallInsts(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** True when `fn`'s blocks are free of handlers, regions, `h.case` and `wproof` attributes so peeling is sound. */
export function xaWordU64PeelCleanBlks(blocks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    if ((al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
      (!(al_truthy(xaWordU64PeelCleanInsts(insts, 0n, al_len(insts))))))) {
      return null;
    } else {
      return xaWordU64PeelCleanBlks(blocks, al_wrap((b + 1n)), nb);
    }
  }
}

/** True when `insts[i..n-1]` contains no catch/arena/case ops or instruction-level `blk-ref`s. */
export function xaWordU64PeelCleanInsts(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    if ((al_equal(op, "h.arena.enter") ||
      al_equal(op, "h.arena.exit") ||
      al_equal(op, "h.catch.enter") ||
      al_equal(op, "h.catch.exit") ||
      al_equal(op, "h.case") ||
      (!(xaAirVGetAttr(xaAirInstAttrs(ins), "wproof") === null)) ||
      (al_len(xaAirH2lMarkInstBlkrefs(args, new Map())) > 0n))) {
      return null;
    } else {
      return xaWordU64PeelCleanInsts(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Collect all incoming edge argument lists to `target` from terminators of `blocks[b..nb-1]`. */
export function xaWordU64PeelEdges(blocks: unknown, b: unknown, nb: unknown, target: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const term = xaAirBlkTerm(al_vec_ref(blocks, b));
    return xaWordU64PeelEdges(blocks, al_wrap((b + 1n)), nb, target, ((term === null) ? acc : xaWordU64PeelTermEdges(xaAirTermArgs(term), target, acc)));
  }
}

/** Collect `blk-ref` argument lists targeting `target` inside a terminator operand list. */
export function xaWordU64PeelTermEdges(ops: unknown, target: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const o = head(ops);
    if ((pairp(o) && al_eq(head(o), sym("blk-ref")) && al_equal(nth(1n, o), target))) {
      return xaWordU64PeelTermEdges(tail(ops), target, cons(nth(2n, o), acc));
    } else if ((pairp(o) && al_eq(head(o), sym("sw-arm")))) {
      return xaWordU64PeelTermEdges(cons(nth(2n, o), tail(ops)), target, acc);
    } else {
      return xaWordU64PeelTermEdges(tail(ops), target, acc);
    }
  }
}

/** True when `vname` is defined by a canonical `u64` producer call in `blocks`. */
export function xaWordU64PeelProdP(vname: unknown, valtbl: unknown, blocks: unknown): unknown {
  const ve = xaAirVValEntry(vname, valtbl);
  if (((ve === null) ||
    (!(numberp(nth(3n, ve)))) ||
    (!(numberp(nth(4n, ve)))) ||
    (nth(3n, ve) < 0n) ||
    (nth(4n, ve) < 0n))) {
    return null;
  } else {
    const ins = xaAirVInstAt(xaAirBlkInsts(xaAirVBlkAt(blocks, nth(3n, ve))), nth(4n, ve));
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    return (
      al_equal(op, "call.rt")
        ? (
          pairp(args)
            ? (
              al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))
                ? al_or(
                  xaWordU64CanonRtP(al_str(xaAirVOpArg1(head(args)))),
                  () => al_equal(al_str(xaAirVOpArg1(head(args))), "rt_b_bytes_u64_at")
                )
                : null
            )
            : null
        )
        : null
    );
  }
}

/**
 * True when parameter `j` (`pnm`) receives only canonical u64 producers/constants/self across all back-edges `edges`,
 * with at least one real `u64` producer edge.
 */
export function xaWordU64PeelParamOk(edges: unknown, j: unknown, pnm: unknown, valtbl: unknown, blocks: unknown, dkmap: unknown, sawProd: unknown): unknown {
  if ((edges === null)) {
    return sawProd;
  } else {
    const args = head(edges);
    const a = ((j < xaListLen(args)) ? nth(j, args) : null);
    const tg = xaAirVOpTag(a);
    if ((a === null)) {
      return null;
    } else if ((!(xaWordU64ConstCanon(a, valtbl, blocks, dkmap) === null))) {
      return xaWordU64PeelParamOk(tail(edges), j, pnm, valtbl, blocks, dkmap, sawProd);
    } else if ((al_eq(tg, sym("var")) && al_equal(xaAirVOpArg1(a), pnm))) {
      return xaWordU64PeelParamOk(tail(edges), j, pnm, valtbl, blocks, dkmap, sawProd);
    } else if ((al_eq(tg, sym("var")) && al_truthy(xaWordU64PeelProdP(xaAirVOpArg1(a), valtbl, blocks)))) {
      return xaWordU64PeelParamOk(tail(edges), j, pnm, valtbl, blocks, dkmap, true);
    } else {
      return null;
    }
  }
}

/**
 * True when parameter `j` (`pnm`) of `b1` needs entry-iteration peeling because `entry-args[j]` from a preheader
 * block 0 is neither a canonical `u64` constant nor a canonical `u64` producer (otherwise Pass B already unboxes it).
 */
// local
function xaWordU64PeelEntryNeedsP(entryArgs: unknown, j: unknown, valtbl: unknown, blocks: unknown, dkmap: unknown): unknown {
  if ((entryArgs === null)) {
    return true;
  } else {
    const a = ((j < xaListLen(entryArgs)) ? nth(j, entryArgs) : null);
    const tg = xaAirVOpTag(a);
    return (
      al_bool((!(a === null))) &&
      (
        al_bool((xaWordU64ConstCanon(a, valtbl, blocks, dkmap) === null)) &&
        al_bool((!(al_eq(tg, sym("var")) && al_truthy(xaWordU64PeelProdP(xaAirVOpArg1(a), valtbl, blocks)))))
      )
    );
  }
}

/** True when at least one `val` parameter of the loop header satisfies `xa-word-u64-peel-param-ok` and needs peeling. */
export function xaWordU64PeelAnyParam(ps: unknown, j: unknown, edges: unknown, entryArgs: unknown, valtbl: unknown, blocks: unknown, dkmap: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else {
    const p = head(ps);
    if ((al_equal(al_str(nth(1n, p)), "val") &&
      al_truthy(xaWordU64PeelParamOk(edges, j, nth(0n, p), valtbl, blocks, dkmap, null)) &&
      al_truthy(xaWordU64PeelEntryNeedsP(entryArgs, j, valtbl, blocks, dkmap)))) {
      return true;
    } else {
      return xaWordU64PeelAnyParam(tail(ps), al_wrap((j + 1n)), edges, entryArgs, valtbl, blocks, dkmap);
    }
  }
}

/** Pick a collision-free clone suffix `_u<k>` disjoint from all names in `valtbl` and `blkidx`. */
export function xaWordU64PeelSfx(k: unknown, valtbl: unknown, blkidx: unknown): unknown {
  const s = ("_u" + numberToString(k));
  if ((al_truthy(xaWordU64PeelSfxFreeP(mapKeys(valtbl), s)) &&
    al_truthy(xaWordU64PeelSfxFreeP(mapKeys(blkidx), s)))) {
    return s;
  } else {
    return xaWordU64PeelSfx(al_wrap((k + 1n)), valtbl, blkidx);
  }
}

/** True when no string in `ks` ends with suffix `s`. */
export function xaWordU64PeelSfxFreeP(ks: unknown, s: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (al_truthy((() => {
    const k = head(ks);
    const ls = al_len(s);
    return (stringp(k) ? ((al_len(k) >= ls) ? stringEqAt(k, al_wrap((al_len(k) - ls)), s) : null) : null);
  })())) {
    return null;
  } else {
    return xaWordU64PeelSfxFreeP(tail(ks), s);
  }
}

/** Build `(bmap . vmap)` renaming every block name, block parameter and instruction destination in `blocks[b..nb-1]`. */
export function xaWordU64PeelMaps(blocks: unknown, b: unknown, nb: unknown, sfx: unknown, bmap: unknown, vmap: unknown): unknown {
  if ((b >= nb)) {
    return cons(bmap, vmap);
  } else {
    const blk = al_vec_ref(blocks, b);
    const bn = xaAirBlkName(blk);
    const bm1 = xaSbPut(bn, (bn + sfx), bmap);
    const vm1 = xaWordU64PeelAddPs(xaAirBlkParams(blk), sfx, vmap);
    const insts = xaAirBlkInsts(blk);
    const vm2 = xaWordU64PeelAddIs(insts, 0n, al_len(insts), sfx, vm1);
    return xaWordU64PeelMaps(blocks, al_wrap((b + 1n)), nb, sfx, bm1, vm2);
  }
}

/** Add renamed block parameters to `vmap`. */
export function xaWordU64PeelAddPs(ps: unknown, sfx: unknown, vmap: unknown): unknown {
  if ((ps === null)) {
    return vmap;
  } else {
    return xaWordU64PeelAddPs(tail(ps), sfx, xaSbPut(nth(0n, head(ps)), (nth(0n, head(ps)) + sfx), vmap));
  }
}

/** Add renamed instruction destinations in `insts[i..n-1]` to `vmap`. */
export function xaWordU64PeelAddIs(insts: unknown, i: unknown, n: unknown, sfx: unknown, vmap: unknown): unknown {
  if ((i >= n)) {
    return vmap;
  } else {
    return xaWordU64PeelAddIs(insts, al_wrap((i + 1n)), n, sfx, xaWordU64PeelAddDs(xaAirInstDsts(al_vec_ref(insts, i)), sfx, vmap));
  }
}

/** Add renamed destinations `ds` to `vmap`. */
export function xaWordU64PeelAddDs(ds: unknown, sfx: unknown, vmap: unknown): unknown {
  if ((ds === null)) {
    return vmap;
  } else {
    return xaWordU64PeelAddDs(tail(ds), sfx, xaSbPut(nth(0n, head(ds)), (nth(0n, head(ds)) + sfx), vmap));
  }
}

/** Rename peer references inside fact list `fs` through `vmap` (dropping any peer fact whose peer is absent). */
export function xaWordU64PeelFacts(fs: unknown, vmap: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    const f = head(fs);
    if ((!al_truthy(xaAirFactPeerP(f)))) {
      return xaWordU64PeelFacts(tail(fs), vmap, cons(f, acc));
    } else if (al_equal(head(f), "len-of")) {
      const nv = xaSbGetVal(nth(1n, f), vmap);
      return xaWordU64PeelFacts(tail(fs), vmap, ((nv === null) ? acc : cons(["len-of", nv], acc)));
    } else {
      return xaWordU64PeelFacts(tail(fs), vmap, acc);
    }
  }
}

/** Rename a flat operand list (no nested `blk-ref`/`sw-arm`, e.g., `blk-ref` argument list) through `vmap`. */
export function xaWordU64PeelVops(ops: unknown, vmap: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const o = head(ops);
    return xaWordU64PeelVops(tail(ops), vmap, cons(
      (
        (pairp(o) && al_eq(head(o), sym("var")))
          ? (() => {
            const nv = xaSbGetVal(nth(1n, o), vmap);
            if ((nv === null)) {
              return o;
            } else {
              return [sym("var"), nv];
            }
          })()
          : o
      ),
      acc
    ));
  }
}

/** Rename one `blk-ref` operand through `bmap`/`vmap` (`full-p` = clone; nil = redirect `e-name` only). */
export function xaWordU64PeelBref(o: unknown, bmap: unknown, vmap: unknown, eName: unknown, fullP: unknown): unknown {
  const tn = nth(1n, o);
  const nt = ((al_truthy(fullP) || al_equal(tn, eName)) ? xaSbGetVal(tn, bmap) : tn);
  const na = (al_truthy(fullP) ? xaWordU64PeelVops(nth(2n, o), vmap, null) : nth(2n, o));
  return [sym("blk-ref"), ((nt === null) ? tn : nt), na];
}

/** Rename operand list `ops` through `bmap` and `vmap` (`full-p` = clone; nil = redirect `e-name` only). */
export function xaWordU64PeelOps(ops: unknown, bmap: unknown, vmap: unknown, eName: unknown, fullP: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const o = head(ops);
    if ((al_truthy(fullP) && pairp(o) && al_eq(head(o), sym("var")))) {
      const nv = xaSbGetVal(nth(1n, o), vmap);
      return xaWordU64PeelOps(tail(ops), bmap, vmap, eName, fullP, cons(((nv === null) ? o : [sym("var"), nv]), acc));
    } else if ((pairp(o) && al_eq(head(o), sym("blk-ref")))) {
      return xaWordU64PeelOps(tail(ops), bmap, vmap, eName, fullP, cons(xaWordU64PeelBref(o, bmap, vmap, eName, fullP), acc));
    } else if ((pairp(o) && al_eq(head(o), sym("sw-arm")))) {
      return xaWordU64PeelOps(tail(ops), bmap, vmap, eName, fullP, cons([sym("sw-arm"), nth(1n, o), xaWordU64PeelBref(nth(2n, o), bmap, vmap, eName, fullP)], acc));
    } else {
      return xaWordU64PeelOps(tail(ops), bmap, vmap, eName, fullP, cons(o, acc));
    }
  }
}

/** Clone block parameter list `ps` through `vmap`. */
export function xaWordU64PeelPs(ps: unknown, vmap: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const nv = xaSbGetVal(nth(0n, p), vmap);
    return xaWordU64PeelPs(tail(ps), vmap, cons(
      [((nv === null) ? nth(0n, p) : nv), nth(1n, p), xaWordU64PeelFacts(nth(2n, p), vmap, null)],
      acc
    ));
  }
}

/** Convert an instruction vector `v[i..n-1]` into a plain list for `xa-air-l-build-blks-loop`. */
export function xaWordU64VecToList(v: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaWordU64VecToList(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), acc));
  }
}

/** Clone instruction vector `insts[i..n-1]` through `bmap` and `vmap`, returning an instruction list. */
export function xaWordU64PeelIs(insts: unknown, i: unknown, n: unknown, bmap: unknown, vmap: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = al_vec_ref(insts, i);
    const nds = xaWordU64PeelDs(xaAirInstDsts(ins), vmap, null);
    const nargs = xaWordU64PeelOps(xaAirInstArgs(ins), bmap, vmap, "", true, null);
    const nfs = xaWordU64PeelFacts(xaAirInstFacts(ins), vmap, null);
    return xaWordU64PeelIs(insts, al_wrap((i + 1n)), n, bmap, vmap, cons(xaAirMkInst(nds, xaAirInstOp(ins), nargs, nfs, xaAirInstSrc(ins), xaAirInstAttrs(ins)), acc));
  }
}

/** Clone instruction destination list `ds` through `vmap`. */
export function xaWordU64PeelDs(ds: unknown, vmap: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return reverse(acc);
  } else {
    const d = head(ds);
    const nv = xaSbGetVal(nth(0n, d), vmap);
    return xaWordU64PeelDs(tail(ds), vmap, cons([((nv === null) ? nth(0n, d) : nv), nth(1n, d)], acc));
  }
}

/** Drop `"loop-header"` from an attribute list when peeling block 0 into an entry preheader. */
export function xaWordU64DropLh(attrs: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    return reverse(acc);
  } else if (al_equal(al_str(head(attrs)), "loop-header")) {
    return xaWordU64DropLh(tail(attrs), acc);
  } else {
    return xaWordU64DropLh(tail(attrs), cons(head(attrs), acc));
  }
}

/** Rewrite blocks `b..nb-1` for iteration 0 (redirecting `e-name` edges to cloned loop header), returning raw block list. */
export function xaWordU64PeelOrig(blocks: unknown, b: unknown, nb: unknown, bmap: unknown, eName: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const ntm = (
      (tm === null)
        ? null
        : xaAirMkTerm(
          xaAirTermOp(tm),
          xaWordU64PeelOps(xaAirTermArgs(tm), bmap, new Map(), eName, null, null),
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        )
    );
    const ats = (
      al_equal(xaAirBlkName(blk), eName)
        ? xaWordU64DropLh(xaAirBlkAttrs(blk), null)
        : xaAirBlkAttrs(blk)
    );
    return xaWordU64PeelOrig(blocks, al_wrap((b + 1n)), nb, bmap, eName, cons(
      [
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        xaWordU64VecToList(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), null),
        ntm,
        ats
      ],
      acc
    ));
  }
}

/** Clone blocks `b..nb-1` into the raw-u64 hot loop body. */
export function xaWordU64PeelClone(blocks: unknown, b: unknown, nb: unknown, bmap: unknown, vmap: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blocks, b);
    const bn = xaSbGetVal(xaAirBlkName(blk), bmap);
    const ps = xaWordU64PeelPs(xaAirBlkParams(blk), vmap, null);
    const is = xaWordU64PeelIs(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), bmap, vmap, null);
    const tm = xaAirBlkTerm(blk);
    const ntm = (
      (tm === null)
        ? null
        : xaAirMkTerm(
          xaAirTermOp(tm),
          xaWordU64PeelOps(xaAirTermArgs(tm), bmap, vmap, "", true, null),
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        )
    );
    return xaWordU64PeelClone(blocks, al_wrap((b + 1n)), nb, bmap, vmap, cons([bn, ps, is, ntm, xaAirBlkAttrs(blk)], acc));
  }
}

/** Extract `(b1-name . entry-args)` when block 0 is a straight-line preheader unconditionally jumping to block 1. */
// local
function xaWordU64PeelPre0Args(blocks: unknown, nb: unknown): unknown {
  if ((nb < 2n)) {
    return null;
  } else {
    const b0 = al_vec_ref(blocks, 0n);
    const tm0 = xaAirBlkTerm(b0);
    const ta = (
      ((!(tm0 === null)) &&
        al_equal(al_str(xaAirTermOp(tm0)), "jump") &&
        (xaAirTermAttrs(tm0) === null))
        ? xaAirTermArgs(tm0)
        : null
    );
    if ((pairp(ta) &&
      (tail(ta) === null) &&
      al_eq(xaAirVOpTag(head(ta)), sym("blk-ref")) &&
      al_equal(xaAirVOpArg1(head(ta)), xaAirBlkName(al_vec_ref(blocks, 1n))) &&
      pairp(xaAirVOpArg2(head(ta))) &&
      (xaListLen(xaAirVOpArg2(head(ta))) === xaListLen(xaAirBlkParams(al_vec_ref(blocks, 1n)))))) {
      return xaAirVOpArg2(head(ta));
    } else {
      return null;
    }
  }
}

/**
 * Peel 1 entry iteration of a small (`<= 16` loop blocks) self-tail-recursive loop at block 0 (or at block 1 behind a
 * straight-line entry preheader such as `ptwc_pre0`) carrying at least one canonical `u64` accumulator, turning the
 * first iteration into a 1-time validation preheader and the cloned header into a non-entry `loop-header` whose `u64`
 * parameters unbox completely into raw `i64` GPRs.
 */
export function xaWordU64PeelEntry(fn: unknown, dkmap: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  if (((nb < 1n) ||
    (nb > 17n) ||
    (!(al_truthy(xaWordU64HasCallBlks(blocks, 0n, nb)))) ||
    (!(al_truthy(xaWordU64PeelCleanBlks(blocks, 0n, nb)))))) {
    return fn;
  } else {
    const b0 = al_vec_ref(blocks, 0n);
    const e0Edges = xaWordU64PeelEdges(blocks, 0n, nb, xaAirBlkName(b0), null);
    const entryArgs = ((e0Edges === null) ? xaWordU64PeelPre0Args(blocks, nb) : null);
    const useB1 = al_bool((!(entryArgs === null)));
    const hbid = (al_truthy(useB1) ? 1n : 0n);
    if ((al_wrap((nb - hbid)) > 16n)) {
      return fn;
    } else {
      const hb = al_vec_ref(blocks, hbid);
      const eName = xaAirBlkName(hb);
      const ps0 = xaAirBlkParams(hb);
      const edges = (al_truthy(useB1) ? xaWordU64PeelEdges(blocks, 1n, nb, eName, null) : e0Edges);
      if (((ps0 === null) ||
        (edges === null) ||
        (!(al_truthy(xaWordU64PeelAnyParam(ps0, 0n, edges, entryArgs, xaAirFnValtbl(fn), blocks, dkmap)))))) {
        return fn;
      } else {
        const sfx = xaWordU64PeelSfx(0n, xaAirFnValtbl(fn), xaAirFnBlkidx(fn));
        const maps = xaWordU64PeelMaps(blocks, hbid, nb, sfx, new Map(), new Map());
        const orig0 = xaWordU64PeelOrig(blocks, hbid, nb, head(maps), eName, null);
        const orig = (
          al_truthy(useB1)
            ? cons(
              [
                xaAirBlkName(b0),
                xaAirBlkParams(b0),
                xaWordU64VecToList(xaAirBlkInsts(b0), 0n, al_len(xaAirBlkInsts(b0)), null),
                xaAirBlkTerm(b0),
                xaAirBlkAttrs(b0)
              ],
              orig0
            )
            : orig0
        );
        const raw = xaAppendFast(orig, xaWordU64PeelClone(blocks, hbid, nb, head(maps), tail(maps), null));
        const bi = xaAirLBuildBlksLoop(raw, 0n, null, null, null, new Map(), null, 0n, new Map());
        return xaAirMkFn(
          xaAirFnName(fn),
          xaAirFnParams(fn),
          xaAirFnRets(fn),
          xaAirFnEffects(fn),
          xaAirFnCaps(fn),
          xaAirListToVec(nth(0n, bi)),
          nth(1n, bi),
          nth(2n, bi),
          nth(3n, bi),
          xaAirFnAttrs(fn)
        );
      }
    }
  }
}

/**
 * Classify an AIR-H instruction as a `u64` box-elision producer: `'canon` (always in `[0, 2^64 - 1]`),
 * `'signed` (raw 64-bit two's complement, elidable only when every use is a `u64` consumer), `'to-i64`
 * (`rt_b_u64_to_i64`, also feeds `rt_fbip_i64_vec_set`), or nil.
 */
export function xaWordU64ProdKind(ins: unknown, subst: unknown, kmap: unknown, valtbl: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const dsts = xaAirInstDsts(ins);
  if ((!(al_equal(op, "call.rt") &&
    pairp(dsts) &&
    (tail(dsts) === null) &&
    al_truthy((() => {
      const ty = xaAirVDstType(head(dsts));
      return (al_bool((ty === null)) || al_equal(ty, "val"));
    })()) &&
    (xaAirVGetAttr(xaAirInstAttrs(ins), "cap") === null)))) {
    return null;
  } else {
    const origArgs = xaAirInstArgs(ins);
    const args = xaAirH2lSubstOps(origArgs, subst);
    const cname = (
      (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(head(args)))
        : ""
    );
    const n = xaListLen(args);
    if ((al_truthy(xaWordU64CanonRtP(cname)) &&
      ((al_truthy(xaWordU64Rt1P(cname)) &&
          (n === 2n) &&
          al_equal(xaAirVOpType(nth(1n, args), valtbl), "val")) ||
        (al_truthy(xaWordU64Rt2P(cname)) &&
          (n === 3n) &&
          al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
          al_equal(xaAirVOpType(nth(2n, args), valtbl), "val"))))) {
      return sym("canon");
    } else if ((al_equal(cname, "rt_b_u64_to_i64") &&
      (n === 2n) &&
      al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))) {
      return sym("to-i64");
    } else if ((al_equal(cname, "rt_b_bytes_u64_at") &&
      (n === 3n) &&
      al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
      al_equal(xaAirVOpType(nth(2n, args), valtbl), "val") &&
      al_truthy(xaAirH2lArgKindP(1n, null, origArgs, args, kmap, "string")))) {
      return sym("canon");
    } else if ((al_equal(cname, "rt_b_bytes_i64_at") &&
      (n === 3n) &&
      al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
      al_equal(xaAirVOpType(nth(2n, args), valtbl), "val") &&
      al_truthy(xaAirH2lArgKindP(1n, null, origArgs, args, kmap, "string")))) {
      return sym("signed");
    } else if ((al_equal(cname, "rt_b_f64_to_bits") &&
      (n === 2n) &&
      al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
      al_truthy(xaAirH2lArgKindP(1n, null, origArgs, args, kmap, "f64")))) {
      return sym("canon");
    } else if ((al_eq(xaAirH2lTvecRefKind(cname, args, origArgs, dsts, xaAirInstAttrs(ins), kmap, valtbl), sym("i64")) &&
      ((!(al_equal(cname, "rt_b_at"))) ||
        al_truthy(xaAirH2lArgKindP(1n, null, origArgs, args, kmap, "i64-vec"))))) {
      return sym("signed");
    } else {
      return null;
    }
  }
}

/** Collect `(def-blk canon-set cands signed-set)` over all instructions in `blocks[b..nb-1]`. */
export function xaWordU64ScanProds(blocks: unknown, b: unknown, nb: unknown, subst: unknown, kmap: unknown, valtbl: unknown, defBlk: unknown, canonSet: unknown, cands: unknown, signedSet: unknown): unknown {
  if ((b >= nb)) {
    return [defBlk, canonSet, cands, signedSet];
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    const r = xaWordU64ScanProdsIs(insts, 0n, al_len(insts), b, subst, kmap, valtbl, defBlk, canonSet, cands, signedSet);
    return xaWordU64ScanProds(blocks, al_wrap((b + 1n)), nb, subst, kmap, valtbl, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r));
  }
}

/** Collect `u64` producer candidates within block `b`'s instruction vector. */
export function xaWordU64ScanProdsIs(insts: unknown, i: unknown, n: unknown, b: unknown, subst: unknown, kmap: unknown, valtbl: unknown, defBlk: unknown, canonSet: unknown, cands: unknown, signedSet: unknown): unknown {
  if ((i >= n)) {
    return [defBlk, canonSet, cands, signedSet];
  } else {
    const ins = al_vec_ref(insts, i);
    const pk = xaWordU64ProdKind(ins, subst, kmap, valtbl);
    if ((pk === null)) {
      return xaWordU64ScanProdsIs(insts, al_wrap((i + 1n)), n, b, subst, kmap, valtbl, defBlk, canonSet, cands, signedSet);
    } else {
      const d = head(head(xaAirInstDsts(ins)));
      return xaWordU64ScanProdsIs(insts, al_wrap((i + 1n)), n, b, subst, kmap, valtbl, xaSbPut(d, b, defBlk), (al_eq(pk, sym("canon")) ? xaSbPut(d, true, canonSet) : canonSet), cons(d, cands), (
        (al_eq(pk, sym("signed")) || al_eq(pk, sym("to-i64")))
          ? xaSbPut(d, true, signedSet)
          : signedSet
      ));
    }
  }
}

/**
 * Classify an AIR-H instruction as an inline `u64` consumer: `'u1` (arg 1, mod-2^64 or [-2^63, 2^64-1]), `'u2`
 * (args 1 & 2, mod-2^64), `'b2f` (arg 1 of `rt_b_bits_to_f64`, requires canonical [0, 2^64-1]), `'push` (arg 2 of
 * `rt_fbip_strbuf_push_u64`), `'iset` (arg 3 of `rt_fbip_i64_vec_set`, requires signed [-2^63, 2^63-1]), or nil.
 */
export function xaWordU64ConsKind(op: unknown, args: unknown, dsts: unknown, attrs: unknown, valtbl: unknown): unknown {
  if ((!(al_equal(op, "call.rt") &&
    pairp(args) &&
    al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
    (xaAirVGetAttr(attrs, "cap") === null)))) {
    return null;
  } else {
    const cn = al_str(xaAirVOpArg1(head(args)));
    const n = xaListLen(args);
    const hasD = (pairp(dsts) && (al_bool((tail(dsts) === null)) && al_bool((!(nth(0n, head(dsts)) === null)))));
    if ((al_truthy(hasD) &&
      al_truthy(xaWordU64Rt1P(cn)) &&
      (n === 2n) &&
      al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))) {
      return sym("u1");
    } else if ((al_truthy(hasD) &&
      al_truthy(xaWordU64Rt2P(cn)) &&
      (n === 3n) &&
      al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
      al_equal(xaAirVOpType(nth(2n, args), valtbl), "val"))) {
      return sym("u2");
    } else if ((al_truthy(hasD) &&
      al_equal(cn, "rt_fbip_strbuf_push_u64") &&
      (n === 3n) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
      al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
      al_equal(xaAirVOpType(nth(2n, args), valtbl), "val"))) {
      return sym("push");
    } else if ((al_truthy(hasD) &&
      al_equal(cn, "rt_b_bits_to_f64") &&
      (n === 2n) &&
      al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))) {
      return sym("b2f");
    } else if ((al_truthy(hasD) &&
      al_truthy(xaWordRtBitopP(cn)) &&
      (n === 2n) &&
      al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))) {
      return sym("u1");
    } else if ((al_truthy(hasD) &&
      al_equal(cn, "rt_fbip_i64_vec_set") &&
      (n === 4n) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
      al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
      al_equal(xaAirVOpType(nth(2n, args), valtbl), "val") &&
      al_equal(xaAirVOpType(nth(3n, args), valtbl), "val"))) {
      return sym("iset");
    } else {
      return null;
    }
  }
}

/**
 * Candidate non-entry block params (`b >= 1`, non-handler, not in `irefs`, `type == "val"`, not in `fp-conv`),
 * returning `(cands . bparams-map)` where `cands` maps `pnm -> b`.
 */
export function xaWordU64ParamCands(blocks: unknown, b: unknown, nb: unknown, emap: unknown, irefs: unknown, fpConv: unknown, cands: unknown): unknown {
  if ((b >= nb)) {
    return cands;
  } else {
    const blk = al_vec_ref(blocks, b);
    const bn = xaAirBlkName(blk);
    const ps = xaAirBlkParams(blk);
    const edges = xaSbGetVal(bn, emap);
    const ok = (
      pairp(ps)
        ? (
          pairp(edges)
            ? (
              (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))
                ? ((xaSbGetVal(bn, irefs) === null) ? xaAirH2lMpEdgesArityP(edges, xaListLen(ps)) : null)
                : null
            )
            : null
        )
        : null
    );
    return xaWordU64ParamCands(blocks, al_wrap((b + 1n)), nb, emap, irefs, fpConv, (al_truthy(ok) ? xaWordU64AddBcands(ps, b, fpConv, cands) : cands));
  }
}

/** Add `"val"` parameters of block `b` not in `fp-conv` into candidate map `cands`. */
export function xaWordU64AddBcands(ps: unknown, b: unknown, fpConv: unknown, cands: unknown): unknown {
  if ((ps === null)) {
    return cands;
  } else {
    const p = head(ps);
    return xaWordU64AddBcands(tail(ps), b, fpConv, (
      (al_equal(al_str(nth(1n, p)), "val") && (!(al_truthy(xaSbHasP(nth(0n, p), fpConv)))))
        ? xaSbPut(nth(0n, p), b, cands)
        : cands
    ));
  }
}

/** True when edge argument `a` from source block `sb` is provably canonical `u64` under current `ucands`. */
export function xaWordU64EdgeOkP(a: unknown, sb: unknown, subst: unknown, defBlk: unknown, canonSet: unknown, ucands: unknown, valtbl: unknown, blocks: unknown, dkmap: unknown): unknown {
  const cc = xaWordU64ConstCanon(a, valtbl, blocks, dkmap);
  if (al_eq(cc, sym("fix"))) {
    return true;
  } else if (al_eq(cc, sym("big"))) {
    return true;
  } else if ((!(al_eq(xaAirVOpTag(a), sym("var"))))) {
    return null;
  } else {
    const rv = xaAirH2lResolveVar(xaAirVOpArg1(a), subst, 0n);
    if (al_truthy(xaSbHasP(rv, ucands))) {
      return true;
    } else if (al_truthy(xaSbHasP(rv, canonSet))) {
      const db = xaSbGetVal(rv, defBlk);
      return (al_bool((!(db === null))) && al_bool((db <= sb)));
    } else {
      return null;
    }
  }
}

/**
 * One greatest-fixpoint pass pruning any candidate parameter in `ucands` whose incoming edges do not all pass
 * canonical `u64` values. Returns `(ucands . changed)`.
 */
export function xaWordU64EdgePrune(blocks: unknown, b: unknown, nb: unknown, emap: unknown, subst: unknown, defBlk: unknown, canonSet: unknown, ucands: unknown, valtbl: unknown, dkmap: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(ucands, chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const ps = xaAirBlkParams(blk);
    const edges = xaSbGetVal(xaAirBlkName(blk), emap);
    const r = (
      (pairp(ps) && pairp(edges))
        ? xaWordU64EdgePrunePs(ps, 0n, edges, subst, defBlk, canonSet, ucands, valtbl, blocks, dkmap, chg)
        : cons(ucands, chg)
    );
    return xaWordU64EdgePrune(blocks, al_wrap((b + 1n)), nb, emap, subst, defBlk, canonSet, head(r), valtbl, dkmap, tail(r));
  }
}

/** Prune parameters of one block against its incoming edge list `edges`. */
export function xaWordU64EdgePrunePs(ps: unknown, j: unknown, edges: unknown, subst: unknown, defBlk: unknown, canonSet: unknown, ucands: unknown, valtbl: unknown, blocks: unknown, dkmap: unknown, chg: unknown): unknown {
  if ((ps === null)) {
    return cons(ucands, chg);
  } else {
    const pnm = nth(0n, head(ps));
    if ((!(al_truthy(xaSbHasP(pnm, ucands))))) {
      return xaWordU64EdgePrunePs(tail(ps), al_wrap((j + 1n)), edges, subst, defBlk, canonSet, ucands, valtbl, blocks, dkmap, chg);
    } else if (al_truthy(xaWordU64EdgesAllOk(edges, j, subst, defBlk, canonSet, ucands, valtbl, blocks, dkmap))) {
      return xaWordU64EdgePrunePs(tail(ps), al_wrap((j + 1n)), edges, subst, defBlk, canonSet, ucands, valtbl, blocks, dkmap, chg);
    } else {
      return xaWordU64EdgePrunePs(tail(ps), al_wrap((j + 1n)), edges, subst, defBlk, canonSet, mapDel(ucands, pnm), valtbl, blocks, dkmap, true);
    }
  }
}

/** True when every `(src-blk . arg-list)` in `edges` passes a canonical `u64` at parameter index `j`. */
export function xaWordU64EdgesAllOk(edges: unknown, j: unknown, subst: unknown, defBlk: unknown, canonSet: unknown, ucands: unknown, valtbl: unknown, blocks: unknown, dkmap: unknown): unknown {
  if ((edges === null)) {
    return true;
  } else if (al_truthy(xaWordU64EdgeOkP(nth(j, tail(head(edges))), head(head(edges)), subst, defBlk, canonSet, ucands, valtbl, blocks, dkmap))) {
    return xaWordU64EdgesAllOk(tail(edges), j, subst, defBlk, canonSet, ucands, valtbl, blocks, dkmap);
  } else {
    return null;
  }
}

/** Iterate `xa-word-u64-edge-prune` to fixpoint. */
export function xaWordU64EdgeFix(blocks: unknown, nb: unknown, emap: unknown, subst: unknown, defBlk: unknown, canonSet: unknown, ucands: unknown, valtbl: unknown, dkmap: unknown): unknown {
  const r = xaWordU64EdgePrune(blocks, 1n, nb, emap, subst, defBlk, canonSet, ucands, valtbl, dkmap, null);
  if (al_truthy(tail(r))) {
    return xaWordU64EdgeFix(blocks, nb, emap, subst, defBlk, canonSet, head(r), valtbl, dkmap);
  } else {
    return head(r);
  }
}

/** Collect every candidate param in `ucands` used boxed in `stk` into `acc` (either `bad` outside `er` or per-block `bm`). */
export function xaWordU64MarkBox(stk: unknown, subst: unknown, ucands: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const o = head(stk);
    const rem = tail(stk);
    if ((!pairp(o))) {
      return xaWordU64MarkBox(rem, subst, ucands, acc);
    } else if (al_eq(head(o), sym("var"))) {
      const rv = xaAirH2lResolveVar(nth(1n, o), subst, 0n);
      return xaWordU64MarkBox(rem, subst, ucands, (al_truthy(xaSbHasP(rv, ucands)) ? xaSbPut(rv, true, acc) : acc));
    } else if (al_eq(head(o), sym("blk-ref"))) {
      return xaWordU64MarkBox(xaAppendFast(nth(2n, o), rem), subst, ucands, acc);
    } else if (al_eq(head(o), sym("sw-arm"))) {
      return xaWordU64MarkBox(cons(nth(2n, o), rem), subst, ucands, acc);
    } else {
      return xaWordU64MarkBox(rem, subst, ucands, acc);
    }
  }
}

/**
 * Scan all blocks for uses of `ucands`, mirroring `xa-air-h2l-fp-scan-blks`: returns `(bad deps rets mat r1)`,
 * where `mat` maps each exit-region block name (`er[bn]`) to the candidates it uses boxed and `r1` maps each
 * single-value `(ret p)` block name to `p`, ready for `xa-air-h2l-fp-ev-bad`.
 */
export function xaWordU64ScanPuses(blocks: unknown, b: unknown, nb: unknown, subst: unknown, valtbl: unknown, ucands: unknown, kmap: unknown, bpm: unknown, er: unknown, bad: unknown, deps: unknown, rets: unknown, mat: unknown, r1: unknown): unknown {
  if ((b >= nb)) {
    return [bad, deps, rets, mat, r1];
  } else {
    const blk = al_vec_ref(blocks, b);
    const bn = xaAirBlkName(blk);
    const is = xaAirBlkInsts(blk);
    const exitP = xaSbHasP(bn, er);
    const bad1 = xaWordU64ScanPusesIs(is, 0n, al_len(is), subst, valtbl, ucands, kmap, (al_truthy(exitP) ? new Map() : bad));
    const tm = xaAirBlkTerm(blk);
    const targs = ((tm === null) ? null : xaAirTermArgs(tm));
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const ret1 = (
      al_equal(top, "ret") &&
      (
        pairp(targs) &&
        (al_bool((tail(targs) === null)) && al_eq(xaAirVOpTag(head(targs)), sym("var")))
      )
    );
    const rv = (al_truthy(ret1) ? xaAirH2lResolveVar(xaAirVOpArg1(head(targs)), subst, 0n) : null);
    const r = ((tm === null) ? cons(bad1, deps) : ((al_truthy(ret1) && al_truthy(xaSbHasP(rv, ucands))) ? cons(bad1, deps) : ((al_equal(top, "jump") || al_equal(top, "br") || al_equal(top, "switch")) ? xaWordU64ScanTmOps(targs, subst, ucands, bpm, bad1, deps) : cons(xaWordU64MarkBox(targs, subst, ucands, bad1), deps))));
    const bm = (al_truthy(exitP) ? head(r) : null);
    return xaWordU64ScanPuses(blocks, al_wrap((b + 1n)), nb, subst, valtbl, ucands, kmap, bpm, er, (al_truthy(exitP) ? bad : head(r)), tail(r), ((al_truthy(ret1) && al_truthy(xaSbHasP(rv, ucands))) ? xaSbPut(rv, true, rets) : rets), (((bm === null) || (al_len(bm) === 0n)) ? mat : xaSbPut(bn, mapKeys(bm), mat)), ((al_truthy(ret1) && al_truthy(xaSbHasP(rv, ucands))) ? xaSbPut(bn, rv, r1) : r1));
  }
}

/**
 * Scan instructions `insts[i..n-1]` for boxed uses of `ucands` (selected params are canonical `[0, 2^64-1]`, so
 * `'u1`, `'u2`, `'b2f`, and `'push` arg 2 consume them unboxed, while `'iset` requires signed and counts as boxed).
 */
export function xaWordU64ScanPusesIs(insts: unknown, i: unknown, n: unknown, subst: unknown, valtbl: unknown, ucands: unknown, kmap: unknown, bad: unknown): unknown {
  if ((i >= n)) {
    return bad;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const dsts = xaAirInstDsts(ins);
    const oargs = xaAirInstArgs(ins);
    const args = xaAirH2lSubstOps(oargs, subst);
    const ck = ((al_equal(op, "h.check") &&
      al_truthy(xaAirH2lCheckKnownP(xaAirVOpArg1(nth(0n, args)), nth(1n, args), kmap))) ? sym("skip") : xaWordU64ConsKind(op, args, dsts, xaAirInstAttrs(ins), valtbl));
    const boxOps = ((al_eq(ck, sym("skip")) ||
      al_eq(ck, sym("u1")) ||
      al_eq(ck, sym("u2")) ||
      al_eq(ck, sym("b2f"))) ? null : (al_eq(ck, sym("push")) ? [nth(1n, oargs)] : oargs));
    const nbad = ((boxOps === null) ? bad : xaWordU64MarkBox(boxOps, subst, ucands, bad));
    return xaWordU64ScanPusesIs(insts, al_wrap((i + 1n)), n, subst, valtbl, ucands, kmap, nbad);
  }
}

/** Walk terminator operands of `jump`/`br`/`switch` tracking `ucands` edge dependencies and boxed uses. */
export function xaWordU64ScanTmOps(ops: unknown, subst: unknown, ucands: unknown, bpm: unknown, bad: unknown, deps: unknown): unknown {
  if ((ops === null)) {
    return cons(bad, deps);
  } else {
    const o = head(ops);
    if ((pairp(o) && al_eq(head(o), sym("blk-ref")))) {
      const r = xaWordU64ScanEdgeDeps(nth(2n, o), xaSbGetVal(nth(1n, o), bpm), subst, ucands, bad, deps);
      return xaWordU64ScanTmOps(tail(ops), subst, ucands, bpm, head(r), tail(r));
    } else if ((pairp(o) && al_eq(head(o), sym("sw-arm")))) {
      return xaWordU64ScanTmOps(cons(nth(2n, o), tail(ops)), subst, ucands, bpm, bad, deps);
    } else {
      return xaWordU64ScanTmOps(tail(ops), subst, ucands, bpm, xaWordU64MarkBox([o], subst, ucands, bad), deps);
    }
  }
}

/** Walk one `blk-ref` edge's arguments against target params `qs`, adding `p -> q` deps for `ucands`. */
export function xaWordU64ScanEdgeDeps(args: unknown, qs: unknown, subst: unknown, ucands: unknown, bad: unknown, deps: unknown): unknown {
  if ((args === null)) {
    return cons(bad, deps);
  } else {
    const a = head(args);
    const q = (pairp(qs) ? head(qs) : null);
    const qnm = (pairp(q) ? nth(0n, q) : null);
    if (((!(qnm === null)) && al_truthy(xaSbHasP(qnm, ucands)))) {
      const rv = (al_eq(xaAirVOpTag(a), sym("var")) ? xaAirH2lResolveVar(xaAirVOpArg1(a), subst, 0n) : null);
      const nd = (
        ((!(rv === null)) && al_truthy(xaSbHasP(rv, ucands)))
          ? xaSbPut(rv, cons(qnm, xaSbGetVal(rv, deps)), deps)
          : deps
      );
      return xaWordU64ScanEdgeDeps(tail(args), tail(qs), subst, ucands, bad, nd);
    } else {
      return xaWordU64ScanEdgeDeps(tail(args), (pairp(qs) ? tail(qs) : null), subst, ucands, xaWordU64MarkBox([a], subst, ucands, bad), deps);
    }
  }
}

/** Filter exit-block `mat` lists (`bname -> list of params`) to only kept parameters in `kset`. */
export function xaWordU64FilterUmat(ks: unknown, mat: unknown, kset: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const bn = head(ks);
    const ps = xaWordU64FilterNames(xaSbGetVal(bn, mat), kset, null);
    return xaWordU64FilterUmat(tail(ks), mat, kset, ((ps === null) ? acc : xaSbPut(bn, ps, acc)));
  }
}

/** Keep elements of `ps` present in `kset`. */
export function xaWordU64FilterNames(ps: unknown, kset: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaWordU64FilterNames(tail(ps), kset, (al_truthy(xaSbHasP(head(ps), kset)) ? cons(head(ps), acc) : acc));
  }
}

/**
 * True when edge argument `a` entering a box-reaching parameter (`need`) preserves `eq` identity without a memo:
 * fixnum constant (`< 2^60`, immediate), another kept param, or an elided canonical producer (not in `mb`).
 * Rejects `>= 2^60` static BigInt constants and non-elided producers whose pre-existing heap box could be `eq`-compared.
 */
export function xaWordU64EqEdgeOkP(a: unknown, subst: unknown, canonSet: unknown, kset: unknown, mb: unknown, valtbl: unknown, blocks: unknown, dkmap: unknown): unknown {
  const cc = xaWordU64ConstCanon(a, valtbl, blocks, dkmap);
  if (al_eq(cc, sym("fix"))) {
    return true;
  } else if (al_eq(cc, sym("big"))) {
    return null;
  } else if ((!(al_eq(xaAirVOpTag(a), sym("var"))))) {
    return null;
  } else {
    const rv = xaAirH2lResolveVar(xaAirVOpArg1(a), subst, 0n);
    return al_or(
      xaSbHasP(rv, kset),
      () => (al_truthy(xaSbHasP(rv, canonSet)) ? al_bool((!(al_truthy(xaSbHasP(rv, mb))))) : null)
    );
  }
}

/** True when every incoming edge at param index `j` passes an `eq`-safe argument. */
export function xaWordU64EqEdgesOk(edges: unknown, j: unknown, subst: unknown, canonSet: unknown, kset: unknown, mb: unknown, valtbl: unknown, blocks: unknown, dkmap: unknown): unknown {
  if ((edges === null)) {
    return true;
  } else if (al_truthy(xaWordU64EqEdgeOkP(nth(j, tail(head(edges))), subst, canonSet, kset, mb, valtbl, blocks, dkmap))) {
    return xaWordU64EqEdgesOk(tail(edges), j, subst, canonSet, kset, mb, valtbl, blocks, dkmap);
  } else {
    return null;
  }
}

/** Prune any parameter in `need` (kept params reaching a box event) that receives an edge violating `eq`-identity. */
export function xaWordU64EqPruneBlks(blocks: unknown, b: unknown, nb: unknown, emap: unknown, subst: unknown, canonSet: unknown, need: unknown, kset: unknown, mb: unknown, valtbl: unknown, dkmap: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(kset, chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const ps = xaAirBlkParams(blk);
    const edges = xaSbGetVal(xaAirBlkName(blk), emap);
    const r = (
      (pairp(ps) && pairp(edges))
        ? xaWordU64EqPrunePs(ps, 0n, edges, subst, canonSet, need, kset, mb, valtbl, blocks, dkmap, chg)
        : cons(kset, chg)
    );
    return xaWordU64EqPruneBlks(blocks, al_wrap((b + 1n)), nb, emap, subst, canonSet, need, head(r), mb, valtbl, dkmap, tail(r));
  }
}

/** Check parameters of one block against `need` and `eq`-safety. */
export function xaWordU64EqPrunePs(ps: unknown, j: unknown, edges: unknown, subst: unknown, canonSet: unknown, need: unknown, kset: unknown, mb: unknown, valtbl: unknown, blocks: unknown, dkmap: unknown, chg: unknown): unknown {
  if ((ps === null)) {
    return cons(kset, chg);
  } else {
    const pnm = nth(0n, head(ps));
    if (((!(al_truthy(xaSbHasP(pnm, need)))) ||
      (!(al_truthy(xaSbHasP(pnm, kset)))) ||
      al_truthy(xaWordU64EqEdgesOk(edges, j, subst, canonSet, kset, mb, valtbl, blocks, dkmap)))) {
      return xaWordU64EqPrunePs(tail(ps), al_wrap((j + 1n)), edges, subst, canonSet, need, kset, mb, valtbl, blocks, dkmap, chg);
    } else {
      return xaWordU64EqPrunePs(tail(ps), al_wrap((j + 1n)), edges, subst, canonSet, need, mapDel(kset, pnm), mb, valtbl, blocks, dkmap, true);
    }
  }
}

/** Iterate `must-box` + `eq`-identity pruning to fixpoint; returns `(kset . mb)`. */
export function xaWordU64EqFix(blocks: unknown, nb: unknown, emap: unknown, subst: unknown, defBlk: unknown, canonSet: unknown, signedSet: unknown, kmap: unknown, bpm: unknown, valtbl: unknown, dkmap: unknown, deps: unknown, rets: unknown, mat: unknown, mbox: unknown, kset: unknown): unknown {
  const mb = xaWordU64ScanElide(blocks, 0n, nb, valtbl, subst, defBlk, canonSet, signedSet, kmap, kset, bpm, mbox);
  const need0 = xaAirH2lFpMatCands(mapKeys(mat), mat, rets);
  const need = (
    (al_len(kset) === 0n)
      ? new Map()
      : xaAirH2lFpMemoFix(mapKeys(kset), deps, kset, xaAirH2lFpOnlyKept(mapKeys(need0), kset, new Map()))
  );
  const pr = (
    (al_len(need) === 0n)
      ? cons(kset, null)
      : xaWordU64EqPruneBlks(blocks, 1n, nb, emap, subst, canonSet, need, kset, mb, valtbl, dkmap, null)
  );
  if (al_truthy(tail(pr))) {
    return xaWordU64EqFix(blocks, nb, emap, subst, defBlk, canonSet, signedSet, kmap, bpm, valtbl, dkmap, deps, rets, mat, mbox, xaAirH2lFpPruneFix(deps, head(pr)));
  } else {
    return cons(kset, mb);
  }
}

/** Assign fresh raw `i64` parameter names for every selected `u64` parameter in `names`; returns `(uconv . st)`. */
export function xaWordU64ParamNames(names: unknown, uconv: unknown, st: unknown): unknown {
  if ((names === null)) {
    return cons(uconv, st);
  } else {
    const rr = xaAirH2lFreshVal(st);
    return xaWordU64ParamNames(tail(names), xaSbPut(head(names), head(rr), uconv), tail(rr));
  }
}

/**
 * Mark a `u64` consumer operand as `must-box` if it crosses back across blocks (`db > b`), aliases differently,
 * or lacks the required domain set (`req-set`: `canon-set` for `bits->f64`, `signed-set` for `i64-vec-set`, else nil).
 */
export function xaWordU64MarkArg(opnd: unknown, origOp: unknown, b: unknown, defBlk: unknown, reqSet: unknown, mustBox: unknown): unknown {
  const mb0 = (
    (al_eq(xaAirVOpTag(origOp), sym("var")) &&
      ((!(al_eq(xaAirVOpTag(opnd), sym("var")))) ||
        (!(al_equal(xaAirVOpArg1(origOp), xaAirVOpArg1(opnd))))))
      ? xaSbPut(xaAirVOpArg1(origOp), true, mustBox)
      : mustBox
  );
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return mb0;
  } else {
    const vn = xaAirVOpArg1(opnd);
    const db = xaSbGetVal(vn, defBlk);
    if (((db === null) || (db > b) || ((!(reqSet === null)) && (!(al_truthy(xaSbHasP(vn, reqSet))))))) {
      return xaSbPut(vn, true, mb0);
    } else {
      return mb0;
    }
  }
}

/** Scan all instructions & terminators of `blocks[b..nb-1]` to compute `must-box` for `u64` box elision. */
export function xaWordU64ScanElide(blocks: unknown, b: unknown, nb: unknown, valtbl: unknown, subst: unknown, defBlk: unknown, canonSet: unknown, signedSet: unknown, kmap: unknown, uconv: unknown, bpm: unknown, mustBox: unknown): unknown {
  if ((b >= nb)) {
    return mustBox;
  } else {
    const blk = al_vec_ref(blocks, b);
    const is = xaAirBlkInsts(blk);
    const mb1 = xaWordU64ScanElideIs(is, 0n, al_len(is), b, valtbl, subst, defBlk, canonSet, signedSet, kmap, mustBox);
    const tm = xaAirBlkTerm(blk);
    const mb2 = ((tm === null) ? mb1 : ((al_len(uconv) === 0n) ? xaAirH2lMarkVarsStk(xaAirTermArgs(tm), subst, mb1) : xaAirH2lFpMarkTerm(xaAirTermArgs(tm), b, subst, defBlk, uconv, bpm, mb1)));
    return xaWordU64ScanElide(blocks, al_wrap((b + 1n)), nb, valtbl, subst, defBlk, canonSet, signedSet, kmap, uconv, bpm, mb2);
  }
}

/** Scan one block's instructions `insts[i..n-1]` for non-`u64` or domain-mismatched uses of box-elidable producers. */
export function xaWordU64ScanElideIs(insts: unknown, i: unknown, n: unknown, b: unknown, valtbl: unknown, subst: unknown, defBlk: unknown, canonSet: unknown, signedSet: unknown, kmap: unknown, mustBox: unknown): unknown {
  if ((i >= n)) {
    return mustBox;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const dsts = xaAirInstDsts(ins);
    const oargs = xaAirInstArgs(ins);
    const args = xaAirH2lSubstOps(oargs, subst);
    const ck = ((al_equal(op, "h.check") &&
      al_truthy(xaAirH2lCheckKnownP(xaAirVOpArg1(nth(0n, args)), nth(1n, args), kmap))) ? sym("skip") : xaWordU64ConsKind(op, args, dsts, xaAirInstAttrs(ins), valtbl));
    const nmb = (al_eq(ck, sym("skip")) ? mustBox : (al_eq(ck, sym("u1")) ? xaWordU64MarkArg(nth(1n, args), nth(1n, oargs), b, defBlk, null, mustBox) : (al_eq(ck, sym("b2f")) ? xaWordU64MarkArg(nth(1n, args), nth(1n, oargs), b, defBlk, canonSet, mustBox) : (al_eq(ck, sym("u2")) ? xaWordU64MarkArg(nth(2n, args), nth(2n, oargs), b, defBlk, null, xaWordU64MarkArg(nth(1n, args), nth(1n, oargs), b, defBlk, null, mustBox)) : (al_eq(ck, sym("push")) ? xaWordU64MarkArg(nth(2n, args), nth(2n, oargs), b, defBlk, null, xaAirH2lMarkVarsStk([nth(1n, oargs)], subst, mustBox)) : (al_eq(ck, sym("iset")) ? xaWordU64MarkArg(nth(3n, args), nth(3n, oargs), b, defBlk, signedSet, xaAirH2lMarkVarsStk([nth(1n, oargs), nth(2n, oargs)], subst, mustBox)) : xaAirH2lMarkVarsStk(oargs, subst, mustBox)))))));
    return xaWordU64ScanElideIs(insts, al_wrap((i + 1n)), n, b, valtbl, subst, defBlk, canonSet, signedSet, kmap, nmb);
  }
}

/**
 * Resolve exit-region box events without memo parameters: unlike f64, u64 params carry no memo box, so every
 * `p -> q` edge in `er` propagates unboxed ancestry (empty `mat` to `fp-rdeps`) and any clashing final-region
 * candidate also stays boxed (empty `ercs` to `fp-mat-bad`).
 */
export function xaWordU64EvBad(us: unknown, mat: unknown, r1: unknown, blocks: unknown, nb: unknown, blkidx: unknown, bpm: unknown, er: unknown, subst: unknown, cands: unknown, pdef: unknown, bad: unknown): unknown {
  const es = xaAirH2lFpEdges(blocks, 0n, nb, subst, null);
  const ncap = xaAirH2lFpSetAdd(mapKeys(pdef), xaAirH2lFpSetAdd(mapKeys(cands), new Map()));
  const cb = xaAirH2lFpCandBlks(
    blocks,
    0n,
    nb,
    cands,
    er,
    xaAirH2lMergeMaps(mapKeys(pdef), pdef, new Map()),
    new Map()
  );
  const anc = xaAirH2lFpAncMap(
    xaAirH2lFpEvsOf(us, mat, r1, null),
    xaAirH2lFpRdeps(es, bpm, er, cands, ncap, new Map(), new Map()),
    new Map()
  );
  const al = xaAirH2lFpAlFix(
    es,
    bpm,
    er,
    cands,
    ncap,
    head(cb),
    blkidx,
    nth(2n, xaAirOptBlksPri(blocks, blkidx)),
    new Map()
  );
  return xaAirH2lFpMatBad(us, mat, r1, anc, al, cands, new Map(), blocks, blkidx, er, cons(bad, new Map()));
}

/**
 * Analyze one AIR-H function for `u64` block-parameter unboxing and producer box elision; installs `elide-u64`
 * and `u64map` seed on `st` and returns `(up . st1)` where `up` is `(uconv bpm umat)` or nil.
 */
export function xaWordU64Init(blocks: unknown, nb: unknown, blkidx: unknown, escan: unknown, kmap: unknown, subst: unknown, valtbl: unknown, dkmap: unknown, hasReg: unknown, fpConv: unknown, st: unknown): unknown {
  if ((!(al_truthy(xaWordU64HasCallBlks(blocks, 0n, nb))))) {
    return cons(null, st);
  } else {
    const pi = xaWordU64ScanProds(blocks, 0n, nb, subst, kmap, valtbl, new Map(), new Map(), null, new Map());
    const defBlk = nth(0n, pi);
    const canonSet = nth(1n, pi);
    const cands = nth(2n, pi);
    const signedSet = nth(3n, pi);
    const bpm = xaAirH2lFpBparams(blocks, 0n, nb, new Map());
    const uc0 = (
      al_truthy(hasReg)
        ? new Map()
        : xaWordU64ParamCands(blocks, 1n, nb, head(escan), tail(escan), fpConv, new Map())
    );
    const uc1 = (
      (al_len(uc0) === 0n)
        ? uc0
        : xaWordU64EdgeFix(blocks, nb, head(escan), subst, defBlk, canonSet, uc0, valtbl, dkmap)
    );
    const sr = (
      (al_len(uc1) === 0n)
        ? [new Map(), new Map(), new Map(), new Map(), new Map()]
        : (() => {
          const er = xaAirH2lFpEr(blocks, nb, tail(escan), new Map());
          const ur = xaWordU64ScanPuses(blocks, 0n, nb, subst, valtbl, uc1, kmap, bpm, er, new Map(), new Map(), new Map(), new Map(), new Map());
          const mat = nth(3n, ur);
          const r1 = nth(4n, ur);
          const us = mapKeys(xaAirH2lFpSetAdd(mapKeys(r1), xaAirH2lFpSetAdd(mapKeys(mat), new Map())));
          const bm = (
            (us === null)
              ? cons(nth(0n, ur), new Map())
              : xaWordU64EvBad(us, mat, r1, blocks, nb, blkidx, bpm, er, subst, uc1, defBlk, nth(0n, ur))
          );
          const k0 = xaAirH2lFpPruneFix(nth(1n, ur), xaAirH2lFpKeep(mapKeys(uc1), head(bm), nth(1n, ur), new Map()));
          return [k0, nth(1n, ur), nth(2n, ur), mat, tail(bm)];
        })()
    );
    const eqr = xaWordU64EqFix(blocks, nb, head(escan), subst, defBlk, canonSet, signedSet, kmap, bpm, valtbl, dkmap, nth(1n, sr), nth(2n, sr), nth(3n, sr), nth(4n, sr), nth(0n, sr));
    const kset = head(eqr);
    const mb = tail(eqr);
    const umat = (
      (al_len(kset) === 0n)
        ? new Map()
        : xaWordU64FilterUmat(mapKeys(nth(3n, sr)), nth(3n, sr), kset, new Map())
    );
    const elide = xaAirH2lBuildElideSet(cands, mb, new Map());
    const st1 = xaAirH2lStSetElideu64(st, elide);
    if ((al_len(kset) === 0n)) {
      return cons(null, st1);
    } else {
      const nr = xaWordU64ParamNames(mapKeys(kset), new Map(), st1);
      const uconv = head(nr);
      const st2 = xaAirH2lStSetU64map(tail(nr), uconv);
      return cons([uconv, bpm, umat], st2);
    }
  }
}

/** Replace selected `u64` block parameters in `ps` with their raw `i64` parameter names. */
export function xaWordU64BlockParams(ps: unknown, uconv: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const raw = xaSbGetVal(nth(0n, p), uconv);
    return xaWordU64BlockParams(tail(ps), uconv, cons(((raw === null) ? p : [raw, "i64", null]), acc));
  }
}

/**
 * Helper for `xa-air-h2l-blks-loop`: apply both `fp` and `up` block parameter rewrites, open block `bname`,
 * and run exit-block materializations. Returns `(list st1 bvt)`.
 */
export function xaWordU64BlkSetup(bname: unknown, bparams0: unknown, battrs: unknown, b: unknown, fp: unknown, up: unknown, seed: unknown, valtbl: unknown, st: unknown): unknown {
  const bp1 = ((fp === null) ? bparams0 : xaAirH2lFpBlockParams(bparams0, nth(0n, fp), null, null));
  const bp2 = ((up === null) ? bp1 : xaWordU64BlockParams(bp1, nth(0n, up), null));
  const st0 = xaAirH2lOpenBlk(bname, bp2, battrs, xaAirH2lVsEnter(b, st));
  const st1a = ((b === 0n) ? xaAirH2lStSetF64map(st0, seed) : st0);
  const fmats = ((fp === null) ? null : xaSbGetVal(bname, nth(3n, fp)));
  const st1b = ((fmats === null) ? st1a : xaAirH2lFpMatBlk(fmats, nth(0n, fp), st1a));
  const umats = ((up === null) ? null : xaSbGetVal(bname, nth(2n, up)));
  const st1 = ((umats === null) ? st1b : xaWordU64MatBlk(umats, nth(0n, up), st1b));
  const bvt1 = ((fmats === null) ? valtbl : xaAirH2lFpMatVt(fmats, xaAirH2lStSubst(st1), valtbl));
  const bvt = ((umats === null) ? bvt1 : xaAirH2lFpMatVt(umats, xaAirH2lStSubst(st1), bvt1));
  return [st1, bvt];
}

/** Materialize each `u64` parameter in `ps` once at the top of an exit block via `rt_w1d_u64_to_val`. */
export function xaWordU64MatBlk(ps: unknown, uconv: unknown, st: unknown): unknown {
  if ((ps === null)) {
    return st;
  } else {
    const p = head(ps);
    const raw = xaSbGetVal(p, uconv);
    if ((raw === null)) {
      return xaWordU64MatBlk(tail(ps), uconv, st);
    } else {
      const br = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), "rt_w1d_u64_to_val"], [sym("var"), raw]], st);
      const st1 = xaAirH2lStSetSubst(tail(br), xaSbPut(p, head(br), xaAirH2lStSubst(tail(br))));
      const st2 = xaAirH2lStSetU64map(st1, xaSbPut(head(br), raw, xaAirH2lStU64map(st1)));
      return xaWordU64MatBlk(tail(ps), uconv, st2);
    }
  }
}

/** Produce a raw `i64` SSA variable for edge argument `a` entering an unboxed `u64` block parameter. */
export function xaWordU64EdgeArg(a: unknown, uconv: unknown, valtbl: unknown, blocks: unknown, st: unknown): unknown {
  const uv = (
    al_eq(xaAirVOpTag(a), sym("var"))
      ? (() => {
        const c = xaSbGetVal(xaAirVOpArg1(a), uconv);
        if ((!(c === null))) {
          return c;
        } else {
          return xaWordU64Lookup(a, st);
        }
      })()
      : null
  );
  if ((!(uv === null))) {
    return cons([sym("var"), uv], st);
  } else {
    const ci = xaWordU64ConstI64(a, valtbl, blocks, xaAirH2lStDkmap(st));
    if (pairp(ci)) {
      const vr = xaAirH2lEmitFresh("i64", "l.add", [[sym("imm-i"), tail(ci)], [sym("imm-i"), 0n]], st);
      return cons([sym("var"), head(vr)], tail(vr));
    } else {
      const ur = xaWordU64UnboxOp(a, a, xaAirH2lStKmap(st), valtbl, blocks, st);
      if (al_eq(xaAirVOpTag(head(ur)), sym("var"))) {
        return ur;
      } else {
        const vr = xaAirH2lEmitFresh("i64", "l.add", [head(ur), [sym("imm-i"), 0n]], tail(ur));
        return cons([sym("var"), head(vr)], tail(vr));
      }
    }
  }
}

/** Rewrite edge arguments `args` against original block parameters `qs` for selected `u64` params. */
export function xaWordU64EdgeArgs(args: unknown, qs: unknown, uconv: unknown, valtbl: unknown, blocks: unknown, acc: unknown, st: unknown): unknown {
  if ((args === null)) {
    return cons(reverse(acc), st);
  } else {
    const a = head(args);
    const q = (pairp(qs) ? head(qs) : null);
    if ((pairp(q) && al_truthy(xaSbHasP(nth(0n, q), uconv)))) {
      const r = xaWordU64EdgeArg(a, uconv, valtbl, blocks, st);
      return xaWordU64EdgeArgs(tail(args), tail(qs), uconv, valtbl, blocks, cons(head(r), acc), tail(r));
    } else {
      return xaWordU64EdgeArgs(tail(args), (pairp(qs) ? tail(qs) : null), uconv, valtbl, blocks, cons(a, acc), st);
    }
  }
}

/** Rewrite terminator operands `ops` targeting blocks with unboxed `u64` parameters. */
export function xaWordU64TermOps(ops: unknown, uconv: unknown, bpm: unknown, valtbl: unknown, blocks: unknown, acc: unknown, st: unknown): unknown {
  if ((ops === null)) {
    return cons(reverse(acc), st);
  } else {
    const o = head(ops);
    if ((pairp(o) && al_eq(head(o), sym("blk-ref")))) {
      const r = xaWordU64EdgeArgs(nth(2n, o), xaSbGetVal(nth(1n, o), bpm), uconv, valtbl, blocks, null, st);
      return xaWordU64TermOps(tail(ops), uconv, bpm, valtbl, blocks, cons([sym("blk-ref"), nth(1n, o), head(r)], acc), tail(r));
    } else if ((pairp(o) &&
      al_eq(head(o), sym("sw-arm")) &&
      pairp(nth(2n, o)) &&
      al_eq(head(nth(2n, o)), sym("blk-ref")))) {
      const b = nth(2n, o);
      const r = xaWordU64EdgeArgs(nth(2n, b), xaSbGetVal(nth(1n, b), bpm), uconv, valtbl, blocks, null, st);
      return xaWordU64TermOps(tail(ops), uconv, bpm, valtbl, blocks, cons([sym("sw-arm"), nth(1n, o), [sym("blk-ref"), nth(1n, b), head(r)]], acc), tail(r));
    } else {
      return xaWordU64TermOps(tail(ops), uconv, bpm, valtbl, blocks, cons(o, acc), st);
    }
  }
}

/** Close block with terminator `term` honoring both `fp` (unboxed f64 params) and `up` (unboxed u64 params). */
export function xaWordU64CloseBoth(term: unknown, fp: unknown, up: unknown, valtbl: unknown, blocks: unknown, st: unknown): unknown {
  if ((term === null)) {
    return xaAirH2lCloseBlk(term, st);
  } else if ((up === null)) {
    if ((fp === null)) {
      return xaAirH2lCloseBlk(term, st);
    } else {
      return xaAirH2lFpClose(term, nth(0n, fp), nth(2n, fp), st);
    }
  } else {
    const uconv = nth(0n, up);
    const ubpm = nth(1n, up);
    const top = al_str(xaAirTermOp(term));
    const targs = xaAirTermArgs(term);
    const src = xaAirTermSrc(term);
    const tattrs = xaAirTermAttrs(term);
    const uraw = (
      (al_equal(top, "ret") &&
        pairp(targs) &&
        (tail(targs) === null) &&
        al_eq(xaAirVOpTag(head(targs)), sym("var")))
        ? xaSbGetVal(xaAirVOpArg1(head(targs)), uconv)
        : null
    );
    if ((!(uraw === null))) {
      const br = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), "rt_w1d_u64_to_val"], [sym("var"), uraw]], st);
      return xaAirH2lCloseBlk(xaAirMkTerm("ret", [[sym("var"), head(br)]], src, tattrs), tail(br));
    } else if ((al_equal(top, "jump") || al_equal(top, "br") || al_equal(top, "switch"))) {
      const r = xaWordU64TermOps(targs, uconv, ubpm, valtbl, blocks, null, st);
      const t1 = xaAirMkTerm(xaAirTermOp(term), head(r), src, tattrs);
      if ((fp === null)) {
        return xaAirH2lCloseBlk(t1, tail(r));
      } else {
        return xaAirH2lFpClose(t1, nth(0n, fp), nth(2n, fp), tail(r));
      }
    } else {
      if ((fp === null)) {
        return xaAirH2lCloseBlk(term, st);
      } else {
        return xaAirH2lFpClose(term, nth(0n, fp), nth(2n, fp), st);
      }
    }
  }
}

/**
 * Obtain a raw `i64` operand (`(var r)` or `(imm-i c)`) for `u64` argument `x-op`: reuses `u64map` (0 insns),
 * compile-time integer constant (0 insns), proven fixnum (`sar 3`, 1 insn), or tag-0 fast path + cold
 * `rt_w1d_val_to_low_u64`. Returns `(operand . st)`.
 */
export function xaWordU64UnboxOp(xOp: unknown, origOp: unknown, kmap: unknown, valtbl: unknown, blocks: unknown, st: unknown): unknown {
  const uv = xaWordU64Lookup(xOp, st);
  if ((!(uv === null))) {
    return cons([sym("var"), uv], st);
  } else {
    const ci = xaWordU64ConstI64(xOp, valtbl, blocks, xaAirH2lStDkmap(st));
    if (pairp(ci)) {
      return cons([sym("imm-i"), tail(ci)], st);
    } else if ((al_truthy(xaAirH2lOpIsKindP(origOp, kmap, "fix")) ||
      al_truthy(xaAirH2lOpIsKindP(xOp, kmap, "fix")) ||
      al_truthy(xaAirH2lOpKnownFixP(xOp, valtbl, blocks)))) {
      const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [xOp], st);
      const sr = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(wr)], [sym("imm-i"), 3n]], tail(wr));
      return cons([sym("var"), head(sr)], tail(sr));
    } else {
      const src = xaAirH2lStSrc(st);
      const brf = xaAirH2lFreshBlk(st);
      const brs = xaAirH2lFreshBlk(tail(brf));
      const brj = xaAirH2lFreshBlk(tail(brs));
      const jv = xaAirH2lFreshVal(tail(brj));
      const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [xOp], tail(jv));
      const tg = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
      const is0 = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tg)], [sym("imm-i"), 0n]], tail(tg));
      const s1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(is0), head(brf), null, head(brs), null, src), tail(is0));
      const sr = xaAirH2lEmitFresh(
        "i64",
        "l.sar",
        [[sym("var"), head(wr)], [sym("imm-i"), 3n]],
        xaAirH2lOpenBlk(head(brf), null, null, s1)
      );
      const s2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(brj), [head(sr)], src), tail(sr));
      const cr = xaAirH2lEmitFresh(
        "i64",
        "call.rt",
        [[sym("imm-sym"), "rt_w1d_val_to_low_u64"], xOp],
        xaAirH2lOpenBlk(head(brs), null, ["cold"], s2)
      );
      const s3 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(brj), [head(cr)], src), tail(cr));
      return cons([sym("var"), head(jv)], xaAirH2lOpenBlk(head(brj), [[head(jv), "i64", null]], null, s3));
    }
  }
}

/** Ensure `opnd` is an `i64` variable (materializing an immediate once if needed for ops requiring a `var`). */
export function xaWordU64AsVar(opnd: unknown, st: unknown): unknown {
  if (al_eq(xaAirVOpTag(opnd), sym("var"))) {
    return cons(xaAirVOpArg1(opnd), st);
  } else {
    return xaAirH2lEmitFresh("i64", "l.add", [opnd, [sym("imm-i"), 0n]], st);
  }
}

/**
 * Record raw `i64` `rvar` in `u64map` under `dst` and skip boxing when `dst` is in `elide-u64`; else box to
 * fixnum (when `fix-safe-p` guarantees `< 2^60`), signed `rt_w1d_i64_to_val`, or unsigned `rt_w1d_u64_to_val`.
 */
export function xaWordU64BoxTo(rvar: unknown, dst: unknown, fixSafeP: unknown, signedP: unknown, st: unknown): unknown {
  const st1 = xaWordU64PutMap(dst, rvar, signedP, st);
  if (al_truthy(xaSbHasP(dst, xaAirH2lStElideu64(st1)))) {
    return st1;
  } else if (al_truthy(fixSafeP)) {
    const sh = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), rvar], [sym("imm-i"), 3n]], st1);
    return xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(sh)]], [["tag0", true]], tail(sh));
  } else {
    const rt = (al_truthy(signedP) ? "rt_w1d_i64_to_val" : "rt_w1d_u64_to_val");
    return xaAirH2lEmitDst(dst, "val", "call.rt", [[sym("imm-sym"), rt], [sym("var"), rvar]], null, st1);
  }
}

/** True when `rt_b_u64_*` binary op `lop` on raw operands `oa`, `ob` provably yields a result in `[0, 2^60 - 1]`. */
export function xaWordU64BinFixsafeP(lop: unknown, oa: unknown, ob: unknown): unknown {
  if ((al_equal(lop, "l.and") && al_eq(xaAirVOpTag(ob), sym("imm-i")))) {
    const m = xaAirVOpArg1(ob);
    return (al_bool((m >= 0n)) && al_bool((m < 1152921504606846976n)));
  } else if ((al_equal(lop, "l.shr") && al_eq(xaAirVOpTag(ob), sym("imm-i")))) {
    const k = al_mod(xaAirVOpArg1(ob), 64n);
    return al_bool((k >= 4n));
  } else {
    return null;
  }
}

/**
 * Emit inline 64-bit rotate (`rotl-p` = left, else right): constant count `1..63` emits the exact 3-instruction
 * `l.shl`/`l.shr`/`l.or` idiom matched to 1-insn `ror`/`EXTR`/`i64.rotl` on x86-64, AArch64 and Wasm32.
 */
export function xaWordU64EmitRot(oa: unknown, ob: unknown, rotlP: unknown, dst: unknown, st: unknown): unknown {
  if (al_eq(xaAirVOpTag(ob), sym("imm-i"))) {
    const k0 = al_mod(xaAirVOpArg1(ob), 64n);
    const k = (al_truthy(rotlP) ? k0 : al_mod((64n - k0), 64n));
    if ((k === 0n)) {
      const vr = xaWordU64AsVar(oa, st);
      return xaWordU64BoxTo(head(vr), dst, null, null, tail(vr));
    } else {
      const vr = xaWordU64AsVar(oa, st);
      const xv = [sym("var"), head(vr)];
      const s1 = xaAirH2lEmitFresh("i64", "l.shl", [xv, [sym("imm-i"), k]], tail(vr));
      const s2 = xaAirH2lEmitFresh("i64", "l.shr", [xv, [sym("imm-i"), al_wrap((64n - k))]], tail(s1));
      const or1 = xaAirH2lEmitFresh("i64", "l.or", [[sym("var"), head(s1)], [sym("var"), head(s2)]], tail(s2));
      return xaWordU64BoxTo(head(or1), dst, null, null, tail(or1));
    }
  } else {
    const vr = xaWordU64AsVar(oa, st);
    const xv = [sym("var"), head(vr)];
    const k1 = xaAirH2lEmitFresh("i64", "l.and", [ob, [sym("imm-i"), 63n]], tail(vr));
    const nk = xaAirH2lEmitFresh("i64", "l.sub", [[sym("imm-i"), 0n], [sym("var"), head(k1)]], tail(k1));
    const s1 = xaAirH2lEmitFresh(
      "i64",
      (al_truthy(rotlP) ? "l.shl" : "l.shr"),
      [xv, [sym("var"), head(k1)]],
      tail(nk)
    );
    const s2 = xaAirH2lEmitFresh(
      "i64",
      (al_truthy(rotlP) ? "l.shr" : "l.shl"),
      [xv, [sym("var"), head(nk)]],
      tail(s1)
    );
    const or1 = xaAirH2lEmitFresh("i64", "l.or", [[sym("var"), head(s1)], [sym("var"), head(s2)]], tail(s2));
    return xaWordU64BoxTo(head(or1), dst, null, null, tail(or1));
  }
}

/** Emit inline unsigned 64-bit div/rem (`l.udiv` / `l.urem`) with explicit `div0` trap unless divisor is a nonzero const. */
export function xaWordU64EmitUdiv(lop: unknown, oa: unknown, ob: unknown, dst: unknown, st: unknown): unknown {
  if ((al_eq(xaAirVOpTag(ob), sym("imm-i")) && (!(xaAirVOpArg1(ob) === 0n)))) {
    const rr = xaAirH2lEmitFresh("i64", lop, [oa, ob], st);
    return xaWordU64BoxTo(head(rr), dst, null, null, tail(rr));
  } else {
    const src = xaAirH2lStSrc(st);
    const nz = xaAirH2lEmitFresh("b1", "l.ne", [ob, [sym("imm-i"), 0n]], st);
    const bro = xaAirH2lFreshBlk(tail(nz));
    const brt = xaAirH2lEnsureTypeTrapBlk("div0", src, tail(bro));
    const st1 = (() => {
      const __th_1 = tail(brt);
      const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(nz), head(bro), null, head(brt), null, src), __th_1);
      const __th_3 = xaAirH2lFinishLocalTrapBlk("div0", head(brt), src, __th_2);
      return xaAirH2lOpenBlk(head(bro), null, null, __th_3);
    })();
    const rr = xaAirH2lEmitFresh("i64", lop, [oa, ob], st1);
    return xaWordU64BoxTo(head(rr), dst, null, null, tail(rr));
  }
}

/** True when `call.rt` site `cname` is a `u64` builtin lowered inline by `xa-word-u64-emit`. */
export function xaWordU64CallP(cname: unknown, args: unknown, dst: unknown, valtbl: unknown): unknown {
  return (
    (!(dst === null))
      ? al_or(
        (
          al_truthy(xaWordU64Rt1P(cname))
            ? (al_bool((xaListLen(args) === 2n)) && al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))
            : null
        ),
        () => (
          al_truthy(xaWordU64Rt2P(cname))
            ? (
              al_bool((xaListLen(args) === 3n)) &&
              (
                al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
                al_equal(xaAirVOpType(nth(2n, args), valtbl), "val")
              )
            )
            : null
        )
      )
      : null
  );
}

/** Lower any inline `u64` builtin (`u64`, `u64->i64`, `u64+`..`u64>=`) directly to native AIR-L `i64` ops. */
export function xaWordU64Emit(cname: unknown, args: unknown, origArgs: unknown, kmap: unknown, valtbl: unknown, blocks: unknown, dst: unknown, st: unknown): unknown {
  if (al_truthy(xaWordU64Rt1P(cname))) {
    const ra = xaWordU64UnboxOp(nth(1n, args), nth(1n, origArgs), kmap, valtbl, blocks, st);
    const oa = head(ra);
    const st1 = tail(ra);
    if (al_equal(cname, "rt_b_u64")) {
      if ((al_eq(xaAirVOpTag(oa), sym("imm-i")) &&
        (xaAirVOpArg1(oa) >= 0n) &&
        (xaAirVOpArg1(oa) <= 1152921504606846975n) &&
        (!(al_truthy(xaSbHasP(dst, xaAirH2lStElideu64(st1))))))) {
        return xaAirH2lEmitDst(dst, "val", "h.const", [oa], null, st1);
      } else {
        const vr = xaWordU64AsVar(oa, st1);
        return xaWordU64BoxTo(head(vr), dst, null, null, tail(vr));
      }
    } else if (al_equal(cname, "rt_b_u64_to_i64")) {
      if ((al_eq(xaAirVOpTag(oa), sym("imm-i")) &&
        al_truthy(xaAirLFixnumFits(xaAirVOpArg1(oa))) &&
        (!(al_truthy(xaSbHasP(dst, xaAirH2lStElideu64(st1))))))) {
        return xaAirH2lEmitDst(dst, "val", "h.const", [oa], null, st1);
      } else {
        const vr = xaWordU64AsVar(oa, st1);
        return xaWordU64BoxTo(head(vr), dst, null, true, tail(vr));
      }
    } else if (al_equal(cname, "rt_b_u64_not")) {
      const rr = xaAirH2lEmitFresh("i64", "l.not", [oa], st1);
      return xaWordU64BoxTo(head(rr), dst, null, null, tail(rr));
    } else {
      const rr = xaAirH2lEmitFresh("i64", "l.bswap", [oa], st1);
      return xaWordU64BoxTo(head(rr), dst, null, null, tail(rr));
    }
  } else {
    const ra = xaWordU64UnboxOp(nth(1n, args), nth(1n, origArgs), kmap, valtbl, blocks, st);
    const rb = xaWordU64UnboxOp(nth(2n, args), nth(2n, origArgs), kmap, valtbl, blocks, tail(ra));
    const oa0 = head(ra);
    const ob0 = head(rb);
    const st2 = tail(rb);
    const blop = xaWordU64BinLop(cname);
    const clop = xaWordU64CmpLop(cname);
    if ((!(blop === null))) {
      const comm = xaStrIn(blop, "l.add", "l.mul", "l.umulh", "l.and", "l.or", "l.xor");
      const sw = (
        al_truthy(comm)
          ? (al_eq(xaAirVOpTag(oa0), sym("imm-i")) && al_bool((!(al_eq(xaAirVOpTag(ob0), sym("imm-i"))))))
          : null
      );
      const oa = (al_truthy(sw) ? ob0 : oa0);
      const ob = (al_truthy(sw) ? oa0 : ob0);
      const rr = xaAirH2lEmitFresh("i64", blop, [oa, ob], st2);
      return xaWordU64BoxTo(head(rr), dst, xaWordU64BinFixsafeP(blop, oa, ob), null, tail(rr));
    } else if ((!(clop === null))) {
      const cr = xaAirH2lEmitFresh("b1", clop, [oa0, ob0], st2);
      const tv = xaAirH2lEmitFresh("val", "h.const", [[sym("imm-t")]], tail(cr));
      const nv = xaAirH2lEmitFresh("val", "h.const", [[sym("imm-nil")]], tail(tv));
      return xaAirH2lEmitDst(
        dst,
        "val",
        "l.select",
        [[sym("var"), head(cr)], [sym("var"), head(tv)], [sym("var"), head(nv)]],
        null,
        tail(nv)
      );
    } else if ((al_equal(cname, "rt_b_u64_rotl") || al_equal(cname, "rt_b_u64_rotr"))) {
      return xaWordU64EmitRot(oa0, ob0, al_equal(cname, "rt_b_u64_rotl"), dst, st2);
    } else if ((al_equal(cname, "rt_b_u64_div") || al_equal(cname, "rt_b_u64_rem"))) {
      return xaWordU64EmitUdiv((al_equal(cname, "rt_b_u64_div") ? "l.udiv" : "l.urem"), oa0, ob0, dst, st2);
    } else {
      const cop = (al_equal(cname, "rt_b_u64_add_carry") ? "l.add.c" : "l.sub.c");
      const sv = xaAirH2lFreshVal(st2);
      const cv = xaAirH2lFreshVal(tail(sv));
      const s3 = xaAirH2lEmit([[head(sv), "i64"], [head(cv), "b1"]], cop, [oa0, ob0], null, tail(cv));
      const zr = xaAirH2lEmitFresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(cv)]], s3);
      return xaWordU64BoxTo(head(zr), dst, true, null, tail(zr));
    }
  }
}

/** Format an AIR-L i64 operand (`var` or `imm-i`) into a canonical key string for intra-block carry CSE, or nil. */
// local
function xaWordLOpKey(op: unknown): unknown {
  const tg = xaAirVOpTag(op);
  if (al_eq(tg, sym("var"))) {
    return ("v:" + al_str(xaAirVOpArg1(op)));
  } else if (al_eq(tg, sym("imm-i"))) {
    return ("i:" + numberToString(xaAirVOpArg1(op)));
  } else {
    return null;
  }
}

/** Lexicographic string `<` helper (Stage-0 compliant) for commutative operand-key ordering. */
// local
function xaWordLStrLt(a: unknown, b: unknown, i: bigint, na: bigint, nb: bigint): unknown {
  if ((i >= na)) {
    return al_bool((na < nb));
  } else if ((i >= nb)) {
    return null;
  } else {
    const ca = al_at(a, i);
    const cb = al_at(b, i);
    if ((ca < cb)) {
      return true;
    } else if ((ca > cb)) {
      return null;
    } else {
      return xaWordLStrLt(a, b, al_wrap((i + 1n)), na, nb);
    }
  }
}

/** Canonical key for `(l.add|l.add.c a b)` (commutative) or `(l.sub|l.sub.c a b)` (ordered), or nil. */
// local
function xaWordLAddcKey(addP: unknown, a0: unknown, a1: unknown): unknown {
  const k0 = xaWordLOpKey(a0);
  const k1 = xaWordLOpKey(a1);
  if (((k0 === null) || (k1 === null))) {
    return null;
  } else if ((al_truthy(addP) && al_truthy(xaWordLStrLt(k1, k0, 0n, al_len(k1), al_len(k0))))) {
    return ("a|" + (k1 + ("|" + k0)));
  } else {
    return ((al_truthy(addP) ? "a|" : "s|") + (k0 + ("|" + k1)));
  }
}

/** True when `vn` is referenced by any instruction operand in `insts[i..hi)`. */
// local
function xaWordLVarUsedInP(insts: readonly unknown[], i: bigint, hi: bigint, vn: unknown): unknown {
  if ((i >= hi)) {
    return null;
  } else if (al_truthy(xaWordLOpsHasVarP(xaAirInstArgs(al_vec_ref(insts, i)), vn))) {
    return true;
  } else {
    return xaWordLVarUsedInP(insts, al_wrap((i + 1n)), hi, vn);
  }
}

/** True when operand list `ops` contains `(var vn)`. */
export function xaWordLOpsHasVarP(ops: unknown, vn: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("var")) && al_equal(xaAirVOpArg1(head(ops)), vn))) {
    return true;
  } else {
    return xaWordLOpsHasVarP(tail(ops), vn);
  }
}

/** Zero-alloc scan: true when block vector contains any `l.add.c` or `l.sub.c` instruction. */
// local
function xaWordLHasAddcInstsP(insts: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const op = al_str(xaAirInstOp(al_vec_ref(insts, i)));
    if ((al_equal(op, "l.add.c") || al_equal(op, "l.sub.c"))) {
      return true;
    } else {
      return xaWordLHasAddcInstsP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Zero-alloc scan across blocks `b..nb-1` for any `l.add.c` or `l.sub.c` instruction. */
// local
function xaWordLHasAddcBlksP(blocks: readonly unknown[], b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy((() => {
    const is = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaWordLHasAddcInstsP(is, 0n, al_len(is));
  })())) {
    return true;
  } else {
    return xaWordLHasAddcBlksP(blocks, al_wrap((b + 1n)), nb);
  }
}

/**
 * Scan one block `insts[i..n)` for redundant `l.add`/`l.add.c` and `l.sub`/`l.sub.c` pairs sharing operands.
 * Returns `(drop-m repl-m subst chg)` where `drop-m` maps deleted indices and `repl-m` maps moved `l.add.c` indices.
 */
// local
function xaWordLCseAddcScan(insts: readonly unknown[], i: bigint, n: bigint, addM: unknown, availM: unknown, dropM: unknown, replM: unknown, subst: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [dropM, replM, subst, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    if (((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      pairp(dsts) &&
      (tail(dsts) === null) &&
      al_equal(al_str(xaAirVDstType(head(dsts))), "i64") &&
      (xaAirInstFacts(ins) === null) &&
      (xaListLen(args) === 2n))) {
      const dn = xaAirVDstName(head(dsts));
      const k = xaWordLAddcKey(al_equal(op, "l.add"), nth(0n, args), nth(1n, args));
      const av = ((k === null) ? null : (availM.get(k) ?? null));
      if ((!(av === null))) {
        return xaWordLCseAddcScan(insts, al_wrap((i + 1n)), n, addM, availM, mapPut(dropM, i, true), replM, mapPut(subst, dn, [sym("var"), av]), true);
      } else if ((!(k === null))) {
        return xaWordLCseAddcScan(insts, al_wrap((i + 1n)), n, mapPut(addM, k, cons(i, dn)), availM, dropM, replM, subst, chg);
      } else {
        return xaWordLCseAddcScan(insts, al_wrap((i + 1n)), n, addM, availM, dropM, replM, subst, chg);
      }
    } else if (((al_equal(op, "l.add.c") || al_equal(op, "l.sub.c")) &&
      pairp(dsts) &&
      pairp(tail(dsts)) &&
      (tail(tail(dsts)) === null) &&
      al_equal(al_str(xaAirVDstType(nth(0n, dsts))), "i64") &&
      (xaListLen(args) === 2n))) {
      const s2 = xaAirVDstName(nth(0n, dsts));
      const k = xaWordLAddcKey(al_equal(op, "l.add.c"), nth(0n, args), nth(1n, args));
      const prev = ((k === null) ? null : (addM.get(k) ?? null));
      if ((prev === null)) {
        return xaWordLCseAddcScan(insts, al_wrap((i + 1n)), n, addM, ((k === null) ? availM : mapPut(availM, k, s2)), dropM, replM, subst, chg);
      } else {
        const j = head(prev);
        const s1 = tail(prev);
        const add1 = mapDel(addM, k);
        if ((!(al_truthy(xaWordLVarUsedInP(insts, al_wrap((j + 1n)), i, s1))))) {
          return xaWordLCseAddcScan(insts, al_wrap((i + 1n)), n, add1, mapPut(availM, k, s2), mapPut(dropM, j, true), replM, mapPut(subst, s1, [sym("var"), s2]), true);
        } else {
          const moved = xaAirMkInst(
            [[s1, "i64"], nth(1n, dsts)],
            op,
            args,
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            xaAirInstAttrs(ins)
          );
          return xaWordLCseAddcScan(insts, al_wrap((i + 1n)), n, add1, mapPut(availM, k, s1), mapPut(dropM, i, true), mapPut(replM, j, moved), mapPut(subst, s2, [sym("var"), s1]), true);
        }
      }
    } else {
      return xaWordLCseAddcScan(insts, al_wrap((i + 1n)), n, addM, availM, dropM, replM, subst, chg);
    }
  }
}

/** Rebuild one block's instructions after `xa-word-l-cse-addc-scan`. */
// local
function xaWordLCseAddcRebuild(insts: readonly unknown[], i: bigint, n: bigint, dropM: unknown, replM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else if (dropM.has(i)) {
    return xaWordLCseAddcRebuild(insts, al_wrap((i + 1n)), n, dropM, replM, acc);
  } else if (replM.has(i)) {
    return xaWordLCseAddcRebuild(insts, al_wrap((i + 1n)), n, dropM, replM, cons((replM.get(i) ?? null), acc));
  } else {
    return xaWordLCseAddcRebuild(insts, al_wrap((i + 1n)), n, dropM, replM, cons(al_vec_ref(insts, i), acc));
  }
}

/** Walk blocks `b..nb-1`, fusing redundant `l.add`+`l.add.c` and `l.sub`+`l.sub.c` pairs in place. */
// local
function xaWordLCseAddcBlks(blocks: readonly unknown[], b: bigint, nb: bigint, subst: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blocks), subst, chg];
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ni = al_len(insts);
    const sr = (
      al_truthy(xaWordLHasAddcInstsP(insts, 0n, ni))
        ? xaWordLCseAddcScan(insts, 0n, ni, new Map(), new Map(), new Map(), new Map(), subst, null)
        : [new Map(), new Map(), subst, null]
    );
    if (al_truthy(nth(3n, sr))) {
      const nblk = xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        xaWordLCseAddcRebuild(insts, 0n, ni, nth(0n, sr), nth(1n, sr), null),
        xaAirBlkTerm(blk),
        xaAirBlkAttrs(blk)
      );
      return xaWordLCseAddcBlks(blocks, al_wrap((b + 1n)), nb, nth(2n, sr), cons(nblk, acc), true);
    } else {
      return xaWordLCseAddcBlks(blocks, al_wrap((b + 1n)), nb, subst, cons(blk, acc), chg);
    }
  }
}

/** Function-level CSE pass eliminating duplicate `l.add`/`l.sub` paired with `l.add.c`/`l.sub.c` on the same operands. */
export function xaWordLCseAddcFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  if ((!(al_truthy(xaWordLHasAddcBlksP(blocks, 0n, nb))))) {
    return fn;
  } else {
    const r = xaWordLCseAddcBlks(blocks, 0n, nb, new Map(), null, null);
    if ((!(al_truthy(nth(2n, r))))) {
      return fn;
    } else {
      const bs0 = nth(0n, r);
      const sub = nth(1n, r);
      const bs1 = ((al_len(sub) === 0n) ? bs0 : xaAirOptApplySubstBlks(bs0, 0n, al_len(bs0), sub, null));
      return xaAirOptRebuildFn(fn, bs1);
    }
  }
}

/**
 * Strength-reduce `l.umulh` on constant operands: exact constant fold, 0/1 -> 0, or 2^k (1..63) -> `l.shr x (64 - k)`.
 * Returns `(list 'const rv)`, `(list 'shr x-op shift)`, or nil.
 */
export function xaWordLSrUmulh(a0: unknown, a1: unknown, ca: unknown, cb: unknown): unknown {
  if (((!(ca === null)) &&
    (!(cb === null)) &&
    al_truthy(xaAirOptKbWordP(tail(ca))) &&
    al_truthy(xaAirOptKbWordP(tail(cb))))) {
    const ua = xaAirOptU64Wrap(tail(ca));
    const ub = xaAirOptU64Wrap(tail(cb));
    return [sym("const"), xaAirOptI64Wrap(al_div((ua * ub), 18446744073709551616n))];
  } else if ((((!(cb === null)) && al_truthy(xaAirOptKbWordP(tail(cb)))) ||
    ((!(ca === null)) && al_truthy(xaAirOptKbWordP(tail(ca)))))) {
    const rightP = ((!(cb === null)) ? xaAirOptKbWordP(tail(cb)) : null);
    const xOp = (al_truthy(rightP) ? a0 : a1);
    const uc = xaAirOptU64Wrap((al_truthy(rightP) ? tail(cb) : tail(ca)));
    if (((uc === 0n) || (uc === 1n))) {
      return [sym("const"), 0n];
    } else {
      const k = xaAirOptU64Pow2Exp(uc);
      if (((k >= 1n) && (k <= 63n))) {
        return [sym("shr"), xOp, al_wrap((64n - k))];
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/**
 * Fold `(l.loadx (type T) base (l.add idx (i k)) (i sc) [(i d)])` to `(l.loadx (type T) base idx (i sc) (i k*sc+d))`
 * whenever `def-m` proves `idx + k` and `0 <= k*sc + d <= 2^31 - 1` (valid on x86-64, AArch64 and Wasm32).
 */
export function xaWordLFoldLoadxAdd(dsts: unknown, args: unknown, facts: unknown, isrc: unknown, attrs: unknown, defM: unknown): unknown {
  const n = xaListLen(args);
  if (((n < 4n) ||
    (n > 5n) ||
    (!(al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-type")))) ||
    (!(al_eq(xaAirVOpTag(nth(2n, args)), sym("var")))) ||
    (!(al_eq(xaAirVOpTag(nth(3n, args)), sym("imm-i")))))) {
    return null;
  } else {
    const di = (defM.get(xaAirVOpArg1(nth(2n, args))) ?? null);
    if (((di === null) ||
      (!(al_eq(head(di), sym("add-imm")))) ||
      (!(al_eq(xaAirVOpTag(nth(1n, di)), sym("var")))))) {
      return null;
    } else {
      const k = nth(2n, di);
      const sc = xaAirVOpArg1(nth(3n, args));
      const d = (
        (n === 5n)
          ? (al_eq(xaAirVOpTag(nth(4n, args)), sym("imm-i")) ? xaAirVOpArg1(nth(4n, args)) : null)
          : 0n
      );
      if (((d === null) ||
        (!numberp(k)) ||
        f64p(k) ||
        (!numberp(sc)) ||
        (sc < 1n) ||
        (sc > 8n) ||
        (k < -268435456n) ||
        (k > 268435456n))) {
        return null;
      } else {
        const comb = ((k * sc) + d);
        if (((comb >= 0n) && (comb <= 2147483647n))) {
          return xaAirMkInst(
            dsts,
            "l.loadx",
            [nth(0n, args), nth(1n, args), nth(1n, di), nth(3n, args), [sym("imm-i"), comb]],
            facts,
            isrc,
            attrs
          );
        } else {
          return null;
        }
      }
    }
  }
}

/**
 * Check whether every incoming edge slot `j` passes either `(var pname)` or one agreeing `(imm-i K)` constant.
 * Returns `(list 'imm-i K)` when all non-self incoming values match, or nil.
 */
export function xaWordLScCheckImm(edges: unknown, j: unknown, pname: unknown, rep: unknown): unknown {
  if ((edges === null)) {
    return rep;
  } else {
    const arg = nth(j, head(edges));
    const tg = xaAirVOpTag(arg);
    if ((al_eq(tg, sym("var")) && al_equal(xaAirVOpArg1(arg), pname))) {
      return xaWordLScCheckImm(tail(edges), j, pname, rep);
    } else if (al_eq(tg, sym("imm-i"))) {
      if ((rep === null)) {
        return xaWordLScCheckImm(tail(edges), j, pname, arg);
      } else if (al_equal(rep, arg)) {
        return xaWordLScCheckImm(tail(edges), j, pname, rep);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Strength-reduction step for `l.umulh` inside `xa-air-opt-l-sr-insts`: folds constant pairs, 0/1 -> 0, or 2^k -> `l.shr`. */
export function xaWordLSrUmulhStep(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext1: unknown, tmpId: unknown, acc: unknown, chg: unknown, accKeep: unknown, nchgKeep: unknown, d0: unknown, dsts: unknown, a0: unknown, a1: unknown, ca: unknown, cb: unknown, facts: unknown, isrc: unknown, attrs: unknown, fit61M: unknown, allocM: unknown, fstore1: unknown): unknown {
  const ur = xaWordLSrUmulh(a0, a1, ca, cb);
  if ((ur === null)) {
    return xaAirOptLSrInsts(
      insts,
      al_wrap((i + 1n)),
      n,
      valtbl,
      blocks,
      tag0M,
      ci64M,
      cb1M,
      notB1M,
      defM,
      subst,
      ext1,
      tmpId,
      accKeep,
      nchgKeep
    );
  } else if (al_eq(head(ur), sym("const"))) {
    const rv = nth(1n, ur);
    const nins = xaAirMkInst(dsts, "l.add", [[sym("imm-i"), rv], [sym("imm-i"), 0n]], facts, isrc, attrs);
    const nsubst = mapPut(subst, d0, [sym("imm-i"), rv]);
    const nci64 = mapPut(ci64M, d0, rv);
    const ntag0 = ((al_mod(rv, 8n) === 0n) ? mapPut(tag0M, d0, true) : tag0M);
    const nfit = (al_truthy(xaAirLFixnumFits(rv)) ? mapPut(fit61M, d0, true) : fit61M);
    return xaAirOptLSrInsts(
      insts,
      al_wrap((i + 1n)),
      n,
      valtbl,
      blocks,
      ntag0,
      nci64,
      cb1M,
      notB1M,
      defM,
      nsubst,
      [nfit, allocM, fstore1],
      tmpId,
      xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
      true
    );
  } else {
    const nins = xaAirMkInst(dsts, "l.shr", [nth(1n, ur), [sym("imm-i"), nth(2n, ur)]], facts, isrc, attrs);
    return xaAirOptLSrInsts(
      insts,
      al_wrap((i + 1n)),
      n,
      valtbl,
      blocks,
      tag0M,
      ci64M,
      cb1M,
      notB1M,
      defM,
      subst,
      ext1,
      tmpId,
      xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
      true
    );
  }
}

/**
 * Reject replacing a block parameter carrying a `(kind K)` or `(tag T)` fact with an AIR-H `h.check` or
 * `h.refine` dst whose SSA name H2L may substitute back to its unrefined operand (erasing the fact before AIR-L).
 */
// local
function xaWordLScHcheckLossP(pfacts: unknown, vfacts: unknown, ve: unknown): unknown {
  return (
    (xaListLen(ve) >= 6n)
      ? (
        al_truthy((() => {
          const op = al_str(nth(5n, ve));
          return (al_equal(op, "h.check") || al_equal(op, "h.refine"));
        })())
          ? al_or(
            xaAirOptTagsHasP(pfacts, "kind"),
            () => al_or(
              xaAirOptTagsHasP(pfacts, "tag"),
              () => al_or(xaAirOptTagsHasP(vfacts, "kind"), () => xaAirOptTagsHasP(vfacts, "tag"))
            )
          )
          : null
      )
      : null
  );
}

/**
 * Resolve one block parameter `p` to an invariant dominating `'var` or an agreeing `'imm-i` constant (for raw `i64`
 * params without facts), or nil if non-trivial.
 */
export function xaWordLScResolveParam(pname: unknown, pty: unknown, pfacts: unknown, vfacts: unknown, edges: unknown, j: unknown, bpSet: unknown, bRpo: unknown, rpoNum: unknown, valtbl: unknown, origBlocks: unknown, mutM: unknown, subst: unknown): unknown {
  if ((al_truthy(xaAirOptLScProtectedFactP(pfacts)) || al_truthy(xaAirOptLScProtectedFactP(vfacts)))) {
    return null;
  } else {
    const rep = xaAirOptLScCheckParam(edges, j, pname, null);
    if (((!(rep === null)) && (!bpSet.has(rep)))) {
      const rootOp = xaAirOptSubstResolve([sym("var"), rep], subst, 0n);
      const rootNm = ((pairp(rootOp) && al_eq(head(rootOp), sym("var"))) ? head(tail(rootOp)) : null);
      const ve = (((!(rootNm === null)) && (!bpSet.has(rootNm))) ? (valtbl.get(rootNm) ?? null) : null);
      const defRpo = ((ve === null) ? null : xaAirOptRnGet(rpoNum, nth(3n, ve)));
      if (((!(ve === null)) &&
        (!(defRpo === null)) &&
        (defRpo < bRpo) &&
        al_truthy(xaAirTypeEqP(pty, nth(1n, ve))) &&
        al_truthy(xaAirOptLScFactsCompatP(pfacts, nth(2n, ve))) &&
        al_truthy(xaAirOptLScFactsCompatP(vfacts, nth(2n, ve))) &&
        (!(al_truthy(xaAirOptTagsHasP(nth(2n, ve), "unique")))) &&
        (!(al_truthy(xaAirOptTagsHasP(nth(2n, ve), "young")))) &&
        (!(al_truthy(xaWordLScHcheckLossP(pfacts, vfacts, ve)))) &&
        al_truthy(xaAirOptLScImmOkP(pname, rootNm, ve, valtbl, origBlocks, mutM)))) {
        return rootOp;
      } else if ((pairp(rootOp) &&
        al_eq(head(rootOp), sym("imm-i")) &&
        al_equal(al_str(pty), "i64") &&
        (pfacts === null) &&
        (vfacts === null))) {
        return rootOp;
      } else {
        return null;
      }
    } else if ((al_equal(al_str(pty), "i64") && (pfacts === null) && (vfacts === null))) {
      return xaWordLScCheckImm(edges, j, pname, null);
    } else {
      return null;
    }
  }
}

/**
 * Track constant fixnum pass-through for `call.rt rt_b_u64` (`[0, 2^60 - 1]`) and `rt_b_u64_to_i64` in AIR-H caller
 * constant propagation (`xa-air-opt-kd-caller-consts`).
 */
export function xaWordKdCallerU64Const(dn: unknown, args: unknown, cm: unknown): unknown {
  if ((!(pairp(args) &&
    pairp(tail(args)) &&
    (tail(tail(args)) === null) &&
    al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
    al_eq(xaAirVOpTag(head(tail(args))), sym("var"))))) {
    return cm;
  } else {
    const nm = al_str(xaAirVOpArg1(head(args)));
    const r = (cm.get(xaAirVOpArg1(head(tail(args)))) ?? null);
    if ((pairp(r) &&
      (head(r) === tail(r)) &&
      (al_mod(head(r), 8n) === 0n) &&
      (al_equal(nm, "rt_b_u64_to_i64") ||
        (al_equal(nm, "rt_b_u64") && (head(r) >= 0n) && (head(r) <= 9223372036854775800n))))) {
      return mapPut(cm, dn, r);
    } else {
      return cm;
    }
  }
}

