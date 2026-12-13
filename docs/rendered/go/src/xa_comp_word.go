// [Alien pure view (go) | 185 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }
func alOr(a any, b func() any) any { if alTruthy(a) { return a }; return b() }
func alEq(a, b any) (eq bool) {
	switch a.(type) {
	case []any, map[any]any:
		return false
	}
	defer func() {
		if recover() != nil {
			eq = false
		}
	}()
	return a == b
}
func alEqual(a, b any) bool { // structural equality
	switch x := a.(type) {
	case []any:
		y, ok := b.([]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for i := range x {
			if !alEqual(x[i], y[i]) {
				return false
			}
		}
		return true
	case map[any]any:
		y, ok := b.(map[any]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for k, v := range x {
			yv, exists := y[k]
			if !exists || !alEqual(v, yv) {
				return false
			}
		}
		return true
	case AlPair:
		y, ok := b.(AlPair)
		return ok && alEqual(x.Head, y.Head) && alEqual(x.Tail, y.Tail)
	default:
		return alEq(a, b)
	}
}
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alAt(v any, i int64) any {
	switch x := v.(type) {
	case string:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []any:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []int64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float32:
		if i < 0 { i += int64(len(x)) }
		return float64(x[i])
	case []int32:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []uint8:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	default:
		return nil
	}
}
func alVecRef(v any, i int64) any { return alAt(v, i) }
func alLen(v any) int64 {
	switch x := v.(type) {
	case string:
		return int64(len(x))
	case []any:
		return int64(len(x))
	case []float64:
		return int64(len(x))
	case []int64:
		return int64(len(x))
	case []float32:
		return int64(len(x))
	case []int32:
		return int64(len(x))
	case []uint8:
		return int64(len(x))
	case map[any]any:
		return int64(len(x))
	case AlPair:
		var n int64
		cur := v
		for p, ok := cur.(AlPair); ok; p, ok = cur.(AlPair) {
			n++
			cur = p.Tail
		}
		if s, ok := cur.([]any); ok {
			n += int64(len(s))
		}
		return n
	default:
		return 0
	}
}
func alStr(x any) string {
	switch v := x.(type) {
	case string:
		return v
	case int64:
		if v == 0 { return "0" }
		neg := v < 0
		var u uint64
		if neg { u = uint64(-v) } else { u = uint64(v) }
		var buf [20]byte
		i := len(buf)
		for u > 0 { i--; buf[i] = byte('0' + u%10); u /= 10 }
		if neg { i--; buf[i] = '-' }
		return string(buf[i:])
	case int:
		return alStr(int64(v))
	case bool:
		if v { return "t" }
		return "nil"
	case nil:
		return "nil"
	default:
		return ""
	}
}
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic("get: expected map[any]any") }
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// Builtin table partition for the word builtins, consulted by xa-builtin-info-b, -fx and -st after their own
// entries: `(arity direct-rt-label closure-rt-label)`, or nil for any other name.
func xaWordBuiltinInfo(name any) any {
	if alEqual(name, "bytes-u16-at") {
		return []any{2, "rt_b_bytes_u16_at", "rt_clo_bytes_u16_at"}
	} else if alEqual(name, "bytes-u56-at") {
		return []any{2, "rt_b_bytes_u56_at", "rt_clo_bytes_u56_at"}
	} else if alEqual(name, "bytes-u16be-at") {
		return []any{2, "rt_b_bytes_u16be_at", "rt_clo_bytes_u16be_at"}
	} else if alEqual(name, "bytes-u32be-at") {
		return []any{2, "rt_b_bytes_u32be_at", "rt_clo_bytes_u32be_at"}
	} else if alEqual(name, "fxmulhi") {
		return []any{2, "rt_b_fxmulhi", "rt_clo_fxmulhi"}
	} else if alEqual(name, "strbuf-push-u16!") {
		return []any{2, "rt_b_strbuf_push_u16", "rt_clo_strbuf_push_u16"}
	} else if alEqual(name, "strbuf-push-u32!") {
		return []any{2, "rt_b_strbuf_push_u32", "rt_clo_strbuf_push_u32"}
	} else if alEqual(name, "strbuf-push-u56!") {
		return []any{2, "rt_b_strbuf_push_u56", "rt_clo_strbuf_push_u56"}
	} else if alEqual(name, "strbuf-push-u64!") {
		return []any{2, "rt_b_strbuf_push_u64", "rt_clo_strbuf_push_u64"}
	} else if alEqual(name, "bytes-f64-at") {
		return []any{2, "rt_b_bytes_f64_at", "rt_clo_bytes_f64_at"}
	} else if alEqual(name, "bytes-f32-at") {
		return []any{2, "rt_b_bytes_f32_at", "rt_clo_bytes_f32_at"}
	} else if alEqual(name, "bytes-f64be-at") {
		return []any{2, "rt_b_bytes_f64be_at", "rt_clo_bytes_f64be_at"}
	} else if alEqual(name, "f64-vec-make") {
		return []any{2, "rt_b_f64_vec_make", "rt_clo_f64_vec_make"}
	} else if alEqual(name, "vec-make") {
		return []any{2, "rt_b_vec_make", "rt_clo_vec_make"}
	} else if alEqual(name, "bytes-ascii-upcase") {
		return []any{1, "rt_b_bytes_ascii_upcase", "rt_clo_bytes_ascii_upcase"}
	} else if alEqual(name, "bytes-ascii-downcase") {
		return []any{1, "rt_b_bytes_ascii_downcase", "rt_clo_bytes_ascii_downcase"}
	} else if alEqual(name, "bytes-xxh32") {
		return []any{4, "rt_b_bytes_xxh32", "rt_clo_bytes_xxh32"}
	} else if alEqual(name, "bytes-xxh64") {
		return []any{4, "rt_b_bytes_xxh64", "rt_clo_bytes_xxh64"}
	} else if alEqual(name, "bytes-xxh64-low") {
		return []any{4, "rt_b_bytes_xxh64_low", "rt_clo_bytes_xxh64_low"}
	} else if alEqual(name, "strbuf-push-f64!") {
		return []any{2, "rt_b_strbuf_push_f64", "rt_clo_strbuf_push_f64"}
	} else if alEqual(name, "strbuf-push-f32!") {
		return []any{2, "rt_b_strbuf_push_f32", "rt_clo_strbuf_push_f32"}
	} else if alEqual(name, "bytes-aes128-ecb-block") {
		return []any{2, "rt_b_bytes_aes128_ecb_block", "rt_clo_bytes_aes128_ecb_block"}
	} else if alEqual(name, "bytes-aes256-ecb-block") {
		return []any{2, "rt_b_bytes_aes256_ecb_block", "rt_clo_bytes_aes256_ecb_block"}
	} else if alEqual(name, "bytes-aes128-ecb-decrypt-block") {
		return []any{2, "rt_b_bytes_aes128_ecb_decrypt_block", "rt_clo_bytes_aes128_ecb_decrypt_block"}
	} else if alEqual(name, "bytes-aes256-ecb-decrypt-block") {
		return []any{2, "rt_b_bytes_aes256_ecb_decrypt_block", "rt_clo_bytes_aes256_ecb_decrypt_block"}
	} else if alEqual(name, "bytes-aes128-cbc-mac") {
		return []any{3, "rt_b_bytes_aes128_cbc_mac", "rt_clo_bytes_aes128_cbc_mac"}
	} else if alEqual(name, "bytes-aes128-ctr32be") {
		return []any{3, "rt_b_bytes_aes128_ctr32be", "rt_clo_bytes_aes128_ctr32be"}
	} else if alEqual(name, "bytes-aes128-gcm-seal") {
		return []any{4, "rt_b_bytes_aes128_gcm_seal", "rt_clo_bytes_aes128_gcm_seal"}
	} else if alEqual(name, "bytes-aes128-gcm-open") {
		return []any{4, "rt_b_bytes_aes128_gcm_open", "rt_clo_bytes_aes128_gcm_open"}
	} else if alEqual(name, "bytes-aes256-gcm-seal") {
		return []any{4, "rt_b_bytes_aes256_gcm_seal", "rt_clo_bytes_aes256_gcm_seal"}
	} else if alEqual(name, "bytes-aes256-gcm-open") {
		return []any{4, "rt_b_bytes_aes256_gcm_open", "rt_clo_bytes_aes256_gcm_open"}
	} else if alEqual(name, "bytes-aes128-gcm-seal-iv") {
		return []any{4, "rt_b_bytes_aes128_gcm_seal_iv", "rt_clo_bytes_aes128_gcm_seal_iv"}
	} else if alEqual(name, "bytes-aes128-gcm-open-iv") {
		return []any{4, "rt_b_bytes_aes128_gcm_open_iv", "rt_clo_bytes_aes128_gcm_open_iv"}
	} else if alEqual(name, "bytes-aes256-gcm-seal-iv") {
		return []any{4, "rt_b_bytes_aes256_gcm_seal_iv", "rt_clo_bytes_aes256_gcm_seal_iv"}
	} else if alEqual(name, "bytes-aes256-gcm-open-iv") {
		return []any{4, "rt_b_bytes_aes256_gcm_open_iv", "rt_clo_bytes_aes256_gcm_open_iv"}
	} else if alEqual(name, "bytes-chacha20-poly1305-seal") {
		return []any{4, "rt_b_bytes_chacha20_poly1305_seal", "rt_clo_bytes_chacha20_poly1305_seal"}
	} else if alEqual(name, "bytes-chacha20-poly1305-open") {
		return []any{4, "rt_b_bytes_chacha20_poly1305_open", "rt_clo_bytes_chacha20_poly1305_open"}
	} else if alEqual(name, "bytes-aes256-gcm-siv-seal") {
		return []any{4, "rt_b_bytes_aes256_gcm_siv_seal", "rt_clo_bytes_aes256_gcm_siv_seal"}
	} else if alEqual(name, "bytes-aes256-gcm-siv-open") {
		return []any{4, "rt_b_bytes_aes256_gcm_siv_open", "rt_clo_bytes_aes256_gcm_siv_open"}
	} else if alEqual(name, "secret-slot-from-bytes") {
		return []any{1, "rt_b_secret_slot_from_bytes", "rt_clo_secret_slot_from_bytes"}
	} else if alEqual(name, "secret-slot-from-ffi") {
		return []any{2, "rt_b_secret_slot_from_ffi", "rt_clo_secret_slot_from_ffi"}
	} else if alEqual(name, "secret-slot-random") {
		return []any{1, "rt_b_secret_slot_random", "rt_clo_secret_slot_random"}
	} else if alEqual(name, "secret-slot-len") {
		return []any{1, "rt_b_secret_slot_len", "rt_clo_secret_slot_len"}
	} else if alEqual(name, "secret-slot-live-p") {
		return []any{1, "rt_b_secret_slot_live_p", "rt_clo_secret_slot_live_p"}
	} else if alEqual(name, "secret-slot-slice") {
		return []any{3, "rt_b_secret_slot_slice", "rt_clo_secret_slot_slice"}
	} else if alEqual(name, "secret-slot-concat") {
		return []any{2, "rt_b_secret_slot_concat", "rt_clo_secret_slot_concat"}
	} else if alEqual(name, "secret-slot-wipe!") {
		return []any{1, "rt_b_secret_slot_wipe", "rt_clo_secret_slot_wipe"}
	} else if alEqual(name, "secret-slot-aead-seal") {
		return []any{5, "rt_b_secret_slot_aead_seal", "rt_clo_secret_slot_aead_seal"}
	} else if alEqual(name, "secret-slot-aead-open") {
		return []any{5, "rt_b_secret_slot_aead_open", "rt_clo_secret_slot_aead_open"}
	} else if alEqual(name, "secret-slot-aead-seal-into") {
		return []any{7, "rt_b_secret_slot_aead_seal_into", "rt_clo_secret_slot_aead_seal_into"}
	} else if alEqual(name, "secret-slot-aead-open-into") {
		return []any{7, "rt_b_secret_slot_aead_open_into", "rt_clo_secret_slot_aead_open_into"}
	} else if alEqual(name, "secret-slot-tls13-seal") {
		return []any{5, "rt_b_secret_slot_tls13_seal", "rt_clo_secret_slot_tls13_seal"}
	} else if alEqual(name, "secret-slot-tls13-open") {
		return []any{4, "rt_b_secret_slot_tls13_open", "rt_clo_secret_slot_tls13_open"}
	} else if alEqual(name, "secret-slot-hmac-into") {
		return []any{3, "rt_b_secret_slot_hmac_into", "rt_clo_secret_slot_hmac_into"}
	} else if alEqual(name, "secret-slot-hkdf-expand") {
		return []any{4, "rt_b_secret_slot_hkdf_expand", "rt_clo_secret_slot_hkdf_expand"}
	} else if alEqual(name, "secret-slot-hkdf-iv12") {
		return []any{3, "rt_b_secret_slot_hkdf_iv12", "rt_clo_secret_slot_hkdf_iv12"}
	} else if alEqual(name, "secret-slot-aes128-ecb") {
		return []any{2, "rt_b_secret_slot_aes128_ecb", "rt_clo_secret_slot_aes128_ecb"}
	} else if alEqual(name, "secret-slot-ct-eq") {
		return []any{2, "rt_b_secret_slot_ct_eq", "rt_clo_secret_slot_ct_eq"}
	} else if alEqual(name, "bytes-keccak-f1600") {
		return []any{1, "rt_b_bytes_keccak_f1600", "rt_clo_bytes_keccak_f1600"}
	} else if alEqual(name, "bytes-sha512") {
		return []any{1, "rt_b_bytes_sha512", "rt_clo_bytes_sha512"}
	} else if alEqual(name, "bytes-sha384") {
		return []any{1, "rt_b_bytes_sha384", "rt_clo_bytes_sha384"}
	} else if alEqual(name, "bytes-sha1") {
		return []any{1, "rt_b_bytes_sha1", "rt_clo_bytes_sha1"}
	} else if alEqual(name, "bytes-hmac-sha1") {
		return []any{2, "rt_b_bytes_hmac_sha1", "rt_clo_bytes_hmac_sha1"}
	} else if alEqual(name, "bytes-hmac-sha256-init") {
		return []any{1, "rt_b_bytes_hmac_sha256_init", "rt_clo_bytes_hmac_sha256_init"}
	} else if alEqual(name, "bytes-hmac-sha256-mac") {
		return []any{2, "rt_b_bytes_hmac_sha256_mac", "rt_clo_bytes_hmac_sha256_mac"}
	} else if alEqual(name, "bytes-sha256-midstate") {
		return []any{1, "rt_b_bytes_sha256_midstate", "rt_clo_bytes_sha256_midstate"}
	} else if alEqual(name, "bytes-sha256-from-midstate") {
		return []any{5, "rt_b_bytes_sha256_from_midstate", "rt_clo_bytes_sha256_from_midstate"}
	} else if alEqual(name, "bytes-sha256-slice") {
		return []any{4, "rt_b_bytes_sha256_slice", "rt_clo_bytes_sha256_slice"}
	} else if alEqual(name, "bytes-blake2b") {
		return []any{3, "rt_b_bytes_blake2b", "rt_clo_bytes_blake2b"}
	} else if alEqual(name, "bytes-blake2b-param") {
		return []any{5, "rt_b_bytes_blake2b_param", "rt_clo_bytes_blake2b_param"}
	} else if alEqual(name, "bytes-modexp-ct") {
		return []any{3, "rt_b_bytes_modexp_ct", "rt_clo_bytes_modexp_ct"}
	} else if alEqual(name, "bytes-keccak-absorb") {
		return []any{3, "rt_b_bytes_keccak_absorb", "rt_clo_bytes_keccak_absorb"}
	} else if alEqual(name, "bytes-keccak-sponge") {
		return []any{4, "rt_b_bytes_keccak_sponge", "rt_clo_bytes_keccak_sponge"}
	} else if alEqual(name, "bytes-keccak-f1600-4x") {
		return []any{1, "rt_b_bytes_keccak_f1600_4x", "rt_clo_bytes_keccak_f1600_4x"}
	} else if alEqual(name, "bytes-keccak-xof4x") {
		return []any{4, "rt_b_bytes_keccak_xof4x", "rt_clo_bytes_keccak_xof4x"}
	} else if alEqual(name, "f64->bits") {
		return []any{1, "rt_b_f64_to_bits", "rt_clo_f64_to_bits"}
	} else if alEqual(name, "bits->f64") {
		return []any{1, "rt_b_bits_to_f64", "rt_clo_bits_to_f64"}
	} else if alEqual(name, "f16-bits->f32") {
		return []any{1, "rt_b_f16_bits_to_f32", "rt_clo_f16_bits_to_f32"}
	} else if alEqual(name, "f32->f16-bits") {
		return []any{1, "rt_b_f32_to_f16_bits", "rt_clo_f32_to_f16_bits"}
	} else if alEqual(name, "i64-popcnt") {
		return []any{1, "rt_b_i64_popcnt", "rt_clo_i64_popcnt"}
	} else if alEqual(name, "i64-ctz") {
		return []any{1, "rt_b_i64_ctz", "rt_clo_i64_ctz"}
	} else if alEqual(name, "i64-clz") {
		return []any{1, "rt_b_i64_clz", "rt_clo_i64_clz"}
	} else if alEqual(name, "crc32-ieee-str") {
		return []any{4, "rt_b_crc32_ieee_str", "rt_clo_crc32_ieee_str"}
	} else if alEqual(name, "crc32-ieee-u8-vec") {
		return []any{4, "rt_b_crc32_ieee_u8_vec", "rt_clo_crc32_ieee_u8_vec"}
	} else if alEqual(name, "adler32-update") {
		return []any{4, "rt_b_adler32_update", "rt_clo_adler32_update"}
	} else if alEqual(name, "adler32-combine") {
		return []any{3, "rt_b_adler32_combine", "rt_clo_adler32_combine"}
	} else if alEqual(name, "u64") {
		return []any{1, "rt_b_u64", "rt_clo_u64"}
	} else if alEqual(name, "u64->i64") {
		return []any{1, "rt_b_u64_to_i64", "rt_clo_u64_to_i64"}
	} else if alEqual(name, "u64-not") {
		return []any{1, "rt_b_u64_not", "rt_clo_u64_not"}
	} else if alEqual(name, "u64-bswap") {
		return []any{1, "rt_b_u64_bswap", "rt_clo_u64_bswap"}
	} else if alEqual(name, "u64+") {
		return []any{2, "rt_b_u64_add", "rt_clo_u64_add"}
	} else if alEqual(name, "u64-") {
		return []any{2, "rt_b_u64_sub", "rt_clo_u64_sub"}
	} else if alEqual(name, "u64*") {
		return []any{2, "rt_b_u64_mul", "rt_clo_u64_mul"}
	} else if alEqual(name, "u64-mulhi") {
		return []any{2, "rt_b_u64_mulhi", "rt_clo_u64_mulhi"}
	} else if alEqual(name, "u64-div") {
		return []any{2, "rt_b_u64_div", "rt_clo_u64_div"}
	} else if alEqual(name, "u64-rem") {
		return []any{2, "rt_b_u64_rem", "rt_clo_u64_rem"}
	} else if alEqual(name, "u64-add-carry") {
		return []any{2, "rt_b_u64_add_carry", "rt_clo_u64_add_carry"}
	} else if alEqual(name, "u64-sub-borrow") {
		return []any{2, "rt_b_u64_sub_borrow", "rt_clo_u64_sub_borrow"}
	} else if alEqual(name, "u64-and") {
		return []any{2, "rt_b_u64_and", "rt_clo_u64_and"}
	} else if alEqual(name, "u64-or") {
		return []any{2, "rt_b_u64_or", "rt_clo_u64_or"}
	} else if alEqual(name, "u64-xor") {
		return []any{2, "rt_b_u64_xor", "rt_clo_u64_xor"}
	} else if alEqual(name, "u64-shl") {
		return []any{2, "rt_b_u64_shl", "rt_clo_u64_shl"}
	} else if alEqual(name, "u64-shr") {
		return []any{2, "rt_b_u64_shr", "rt_clo_u64_shr"}
	} else if alEqual(name, "u64-sar") {
		return []any{2, "rt_b_u64_sar", "rt_clo_u64_sar"}
	} else if alEqual(name, "u64-rotl") {
		return []any{2, "rt_b_u64_rotl", "rt_clo_u64_rotl"}
	} else if alEqual(name, "u64-rotr") {
		return []any{2, "rt_b_u64_rotr", "rt_clo_u64_rotr"}
	} else if alEqual(name, "u64=") {
		return []any{2, "rt_b_u64_eq", "rt_clo_u64_eq"}
	} else if alEqual(name, "u64<") {
		return []any{2, "rt_b_u64_lt", "rt_clo_u64_lt"}
	} else if alEqual(name, "u64<=") {
		return []any{2, "rt_b_u64_le", "rt_clo_u64_le"}
	} else if alEqual(name, "u64>") {
		return []any{2, "rt_b_u64_gt", "rt_clo_u64_gt"}
	} else if alEqual(name, "u64>=") {
		return []any{2, "rt_b_u64_ge", "rt_clo_u64_ge"}
	} else {
		return nil
	}
}

// The strbuf integer appends: two arguments, builder first, returning the builder (an affine update for FBIP).
func xaWordPushP(hn any) any {
	return xaStrIn(hn, "strbuf-push-u16!", "strbuf-push-u32!", "strbuf-push-u56!", "strbuf-push-u64!")
}

// The strbuf float appends, shaped like the integer ones: the 8 IEEE-754 bytes of a number as f64, or the 4 of its
// single rounding.
func xaWordPushfP(hn any) any {
	return xaStrIn(hn, "strbuf-push-f64!", "strbuf-push-f32!")
}

// Pure two-argument word builtins (the existing `bytes-u32-at` included) that never allocate and always return a
// fixnum (static type `i64`).
func xaWordPure2P(hn any) any {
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
		"u8-vec-u56-at",
	)
}

// The float string loads: little-endian f64, little-endian f32 widened to f64 and big-endian f64.
func xaWordF64loadP(hn any) any {
	return xaStrIn(hn, "bytes-f64-at", "bytes-f32-at", "bytes-f64be-at")
}

// The ASCII case maps, each returning its argument itself when no byte changes.
func xaWordCaseP(hn any) any {
	return xaStrIn(hn, "bytes-ascii-upcase", "bytes-ascii-downcase")
}

// The range hashes `(s start end seed)`: XXH32, the exact XXH64 and the low 32 bits of the XXH64.
func xaWordXxhP(hn any) any {
	return xaStrIn(hn, "bytes-xxh32", "bytes-xxh64", "bytes-xxh64-low")
}

// The 4-argument AEAD seal/open builtins `(key nonce aad data)`.
func xaWordAead4P(hn any) any {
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
		"bytes-aes256-gcm-siv-open",
	)
}

// The Keccak builtins `(bytes-keccak-f1600 st)`, `(bytes-keccak-absorb msg rate ds)`,
// `(bytes-keccak-sponge msg rate ds outlen)` and the 4-way `(bytes-keccak-f1600-4x st4)` and
// `(bytes-keccak-xof4x msgs rate ds outlen)`, keyed by their exact arity.
func xaWordKeccakP(hn any, argc any) any {
	if alEqual(hn, "bytes-keccak-f1600") {
		return alEqual(argc, 1)
	} else if alEqual(hn, "bytes-keccak-absorb") {
		return alEqual(argc, 3)
	} else if alEqual(hn, "bytes-keccak-sponge") {
		return alEqual(argc, 4)
	} else if alEqual(hn, "bytes-keccak-f1600-4x") {
		return alEqual(argc, 1)
	} else if alEqual(hn, "bytes-keccak-xof4x") {
		return alEqual(argc, 4)
	} else {
		return nil
	}
}

// The one-argument SHA-2 builtins `(bytes-sha512 s)` and `(bytes-sha384 s)`.
func xaWordSha512P(hn any) any {
	return xaStrIn(hn, "bytes-sha512", "bytes-sha384")
}

// The RFC 7693 BLAKE2b builtins `(bytes-blake2b data out-len key)` and `(bytes-blake2b-param data out-len key salt personal)`.
func xaWordBlake2bP(hn any, argc any) any {
	if alEqual(hn, "bytes-blake2b") {
		return alEqual(argc, 3)
	} else if alEqual(hn, "bytes-blake2b-param") {
		return alEqual(argc, 5)
	} else {
		return nil
	}
}

// The FIPS 180-4 SHA-1 and RFC 2104 HMAC-SHA1 builtins `(bytes-sha1 data)` and `(bytes-hmac-sha1 key msg)`.
func xaWordSha1P(hn any, argc any) any {
	if alEqual(hn, "bytes-sha1") {
		return alEqual(argc, 1)
	} else if alEqual(hn, "bytes-hmac-sha1") {
		return alEqual(argc, 2)
	} else {
		return nil
	}
}

// The keyed HMAC-SHA256 and SHA-256 midstate/slice builtins `(bytes-hmac-sha256-init key)`, `(bytes-hmac-sha256-mac state64 msg)`,
// `(bytes-sha256-midstate blk)`, `(bytes-sha256-from-midstate st32 hdr msg prefix-bytes out-len)`, and `(bytes-sha256-slice hdr data off len)`.
func xaWordHmacKeyedP(hn any, argc any) any {
	if alEqual(hn, "bytes-hmac-sha256-init") {
		return alEqual(argc, 1)
	} else if alEqual(hn, "bytes-hmac-sha256-mac") {
		return alEqual(argc, 2)
	} else if alEqual(hn, "bytes-sha256-midstate") {
		return alEqual(argc, 1)
	} else if alEqual(hn, "bytes-sha256-from-midstate") {
		return alEqual(argc, 5)
	} else if alEqual(hn, "bytes-sha256-slice") {
		return alEqual(argc, 4)
	} else {
		return nil
	}
}

// The constant-time Montgomery modular exponentiation builtin `(bytes-modexp-ct base exp mod)`.
func xaWordModexpP(hn any, argc any) any {
	return (alEqual(hn, "bytes-modexp-ct") && alEqual(argc, 3))
}

// Static return type of a wave-2 or wave-3 builtin call (0 when unknown): f64 for the float loads, an f64-vec for
// f64-vec-make, a vec for vec-make, a string for the ASCII case maps and AEAD seals/ECB, a fixnum for XXH32 and the
// XXH64 low word, an int for XXH64, and for the IEEE-754 bit casts an int (`f64->bits`, a BigInt from 2^60 up) or an
// f64 (`bits->f64`).
func xaWordRetType(hn any, argc any) any {
	if (alEqual(argc, 2) && alTruthy(xaWordF64loadP(hn))) {
		return "f64"
	} else if (alEqual(argc, 2) && alEqual(hn, "f64-vec-make")) {
		return "f64-vec"
	} else if (alEqual(argc, 2) && alEqual(hn, "vec-make")) {
		return "vec"
	} else if (alEqual(argc, 2) &&
		alTruthy(xaStrIn(
			hn,
			"bytes-aes128-ecb-block",
			"bytes-aes256-ecb-block",
			"bytes-aes128-ecb-decrypt-block",
			"bytes-aes256-ecb-decrypt-block",
		))) {
		return "str"
	} else if (alEqual(argc, 3) && alTruthy(xaStrIn(hn, "bytes-aes128-cbc-mac", "bytes-aes128-ctr32be"))) {
		return "str"
	} else if (alEqual(argc, 1) && alTruthy(xaWordCaseP(hn))) {
		return "str"
	} else if (alEqual(argc, 4) && alTruthy(xaWordXxhP(hn))) {
		if alEqual(hn, "bytes-xxh64") {
			return "int"
		} else {
			return 1
		}
	} else if (alEqual(argc, 4) &&
		alTruthy(xaStrIn(
			hn,
			"bytes-aes128-gcm-seal",
			"bytes-aes256-gcm-seal",
			"bytes-aes128-gcm-seal-iv",
			"bytes-aes256-gcm-seal-iv",
			"bytes-chacha20-poly1305-seal",
			"bytes-aes256-gcm-siv-seal",
		))) {
		return "str"
	} else if (alEqual(argc, 1) &&
		alTruthy(xaStrIn(hn, "secret-slot-from-bytes", "secret-slot-random", "secret-slot-len"))) {
		return 1
	} else if (alEqual(argc, 2) && alTruthy(xaStrIn(hn, "secret-slot-concat", "secret-slot-from-ffi"))) {
		return 1
	} else if (alEqual(argc, 3) && alEqual(hn, "secret-slot-slice")) {
		return 1
	} else if (alEqual(argc, 5) && alTruthy(xaStrIn(hn, "secret-slot-aead-seal", "secret-slot-tls13-seal"))) {
		return "str"
	} else if (alEqual(argc, 7) && alEqual(hn, "secret-slot-aead-seal-into")) {
		return "u8-vec"
	} else if (alEqual(argc, 7) && alEqual(hn, "secret-slot-aead-open-into")) {
		return "opt:u8-vec"
	} else if (alEqual(argc, 7) && alEqual(hn, "i32-vec-argon2-fill-block")) {
		return "i32-vec"
	} else if (alEqual(argc, 6) && alEqual(hn, "i32-vec-vp8l-xform")) {
		return "i32-vec"
	} else if (alEqual(argc, 5) && alEqual(hn, "i32-vec-jpeg-idct8x8")) {
		return "i32-vec"
	} else if (alEqual(argc, 7) && alEqual(hn, "i64-vec-jpeg-fdct8x8")) {
		return "i64-vec"
	} else if (alEqual(argc, 3) && alEqual(hn, "secret-slot-hmac-into")) {
		return 1
	} else if (alEqual(argc, 4) && alEqual(hn, "secret-slot-hkdf-expand")) {
		return 1
	} else if (alEqual(argc, 3) && alEqual(hn, "secret-slot-hkdf-iv12")) {
		return "str"
	} else if (alEqual(argc, 2) && alEqual(hn, "secret-slot-aes128-ecb")) {
		return "str"
	} else if (alEqual(argc, 1) && alEqual(hn, "f64->bits")) {
		return "int"
	} else if (alEqual(argc, 1) && alTruthy(xaStrIn(hn, "bits->f64", "f16-bits->f32"))) {
		return "f64"
	} else if (alEqual(argc, 1) && alEqual(hn, "f32->f16-bits")) {
		return 1
	} else if (alEqual(argc, 3) && alTruthy(xaStrIn(hn, "f64-fma", "f32-fma"))) {
		return "f64"
	} else if alTruthy(xaWordKeccakP(hn, argc)) {
		return "str"
	} else if (alEqual(argc, 1) && alTruthy(xaWordSha512P(hn))) {
		return "str"
	} else if alTruthy(xaWordBlake2bP(hn, argc)) {
		return "str"
	} else if alTruthy(xaWordSha1P(hn, argc)) {
		return "str"
	} else if alTruthy(xaWordHmacKeyedP(hn, argc)) {
		return "str"
	} else if alTruthy(xaWordModexpP(hn, argc)) {
		return "str"
	} else if (alEqual(argc, 4) && alTruthy(xaStrIn(hn, "i64-vec-ntt", "i64-vec-pqmul", "i64-vec-ecc"))) {
		return "i64-vec"
	} else if ((alEqual(argc, 4) &&
			alTruthy(xaStrIn(hn, "crc32-ieee-str", "crc32-ieee-u8-vec", "adler32-update"))) ||
		(alEqual(argc, 3) && alEqual(hn, "adler32-combine"))) {
		return 1
	} else if (alEqual(argc, 1) && alTruthy(xaStrIn(hn, "u64", "u64->i64", "u64-not", "u64-bswap"))) {
		return "int"
	} else if (alEqual(argc, 2) &&
		alTruthy(xaStrIn(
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
			"u64-rotr",
		))) {
		return "int"
	} else if (alEqual(argc, 2) && alTruthy(xaStrIn(hn, "u64-add-carry", "u64-sub-borrow"))) {
		return 1
	} else if (alEqual(argc, 2) && alTruthy(xaStrIn(hn, "u64=", "u64<", "u64<=", "u64>", "u64>="))) {
		return "bool"
	} else {
		return 0
	}
}

// Static argument type of a wave-2 or wave-3 builtin call (0 = any): the loads take a string and an integer
// offset, f64-vec-make an integer count and any number, vec-make an integer count and any fill, the ASCII case maps
// and AEAD builtins take strings, the range hashes a string, two fixnum bounds and an exact integer seed, and
// `bits->f64` an exact integer (`f64->bits` is typed with the other unary f64 builtins in xa_comp_types.aln).
func xaWordArgType(hn any, argc any, idx any) any {
	if (alEqual(argc, 2) && alTruthy(xaWordF64loadP(hn))) {
		if alEqual(idx, 0) {
			return "str"
		} else {
			return 1
		}
	} else if (alEqual(argc, 2) && alTruthy(xaStrIn(hn, "f64-vec-make", "vec-make"))) {
		if alEqual(idx, 0) {
			return 1
		} else {
			return 0
		}
	} else if (alEqual(argc, 2) &&
		alTruthy(xaStrIn(
			hn,
			"bytes-aes128-ecb-block",
			"bytes-aes256-ecb-block",
			"bytes-aes128-ecb-decrypt-block",
			"bytes-aes256-ecb-decrypt-block",
		))) {
		return "str"
	} else if (alEqual(argc, 3) && alTruthy(xaStrIn(hn, "bytes-aes128-cbc-mac", "bytes-aes128-ctr32be"))) {
		return "str"
	} else if (alEqual(argc, 1) && alTruthy(xaWordCaseP(hn))) {
		return "str"
	} else if (alEqual(argc, 4) && alTruthy(xaWordXxhP(hn))) {
		if alEqual(idx, 0) {
			return "str"
		} else if alEqual(idx, 3) {
			return "int"
		} else {
			return 1
		}
	} else if (alEqual(argc, 4) && alTruthy(xaWordAead4P(hn))) {
		return "str"
	} else if (alEqual(argc, 1) && alEqual(hn, "secret-slot-from-bytes")) {
		return "str"
	} else if (alEqual(argc, 2) && alEqual(hn, "secret-slot-from-ffi")) {
		return "int"
	} else if (alEqual(argc, 1) &&
		alTruthy(xaStrIn(hn, "secret-slot-random", "secret-slot-len", "secret-slot-live-p", "secret-slot-wipe!"))) {
		return 1
	} else if (alEqual(argc, 2) && alEqual(hn, "secret-slot-concat")) {
		return 1
	} else if (alEqual(argc, 3) && alEqual(hn, "secret-slot-slice")) {
		return 1
	} else if (alEqual(argc, 5) && alTruthy(xaStrIn(hn, "secret-slot-aead-seal", "secret-slot-aead-open"))) {
		if (idx < 2) {
			return 1
		} else {
			return "str"
		}
	} else if (alEqual(argc, 5) && alEqual(hn, "secret-slot-tls13-seal")) {
		if (idx < 4) {
			return 1
		} else {
			return "str"
		}
	} else if (alEqual(argc, 4) && alEqual(hn, "secret-slot-tls13-open")) {
		if (idx < 3) {
			return 1
		} else {
			return "str"
		}
	} else if (alEqual(argc, 7) &&
		alTruthy(xaStrIn(hn, "secret-slot-aead-seal-into", "secret-slot-aead-open-into"))) {
		if (alEqual(idx, 0) || alEqual(idx, 5)) {
			return "u8-vec"
		} else if (alEqual(idx, 3) || alEqual(idx, 4)) {
			return "str"
		} else {
			return 1
		}
	} else if (alEqual(argc, 7) && alEqual(hn, "i32-vec-argon2-fill-block")) {
		if alEqual(idx, 0) {
			return "i32-vec"
		} else if (alEqual(idx, 2) || alEqual(idx, 4)) {
			return 0
		} else {
			return 1
		}
	} else if (alEqual(argc, 6) && alEqual(hn, "i32-vec-vp8l-xform")) {
		if (alEqual(idx, 1) || alEqual(idx, 3)) {
			return "i32-vec"
		} else {
			return 1
		}
	} else if (alEqual(argc, 5) && alEqual(hn, "i32-vec-jpeg-idct8x8")) {
		if alEqual(idx, 0) {
			return "i32-vec"
		} else if alEqual(idx, 3) {
			return "i64-vec"
		} else {
			return 1
		}
	} else if (alEqual(argc, 7) && alEqual(hn, "i64-vec-jpeg-fdct8x8")) {
		if (alEqual(idx, 0) || alEqual(idx, 5)) {
			return "i64-vec"
		} else if alEqual(idx, 2) {
			return "u8-vec"
		} else {
			return 1
		}
	} else if (alEqual(argc, 3) && alTruthy(xaStrIn(hn, "secret-slot-hmac-into", "secret-slot-hkdf-iv12"))) {
		if (idx < 2) {
			return 1
		} else {
			return "str"
		}
	} else if (alEqual(argc, 4) && alEqual(hn, "secret-slot-hkdf-expand")) {
		if alEqual(idx, 2) {
			return "str"
		} else {
			return 1
		}
	} else if (alEqual(argc, 2) && alEqual(hn, "secret-slot-aes128-ecb")) {
		if alEqual(idx, 0) {
			return 1
		} else {
			return "str"
		}
	} else if (alEqual(argc, 2) && alEqual(hn, "secret-slot-ct-eq")) {
		return 1
	} else if (alEqual(argc, 1) && alTruthy(xaStrIn(hn, "bits->f64", "f16-bits->f32"))) {
		return "int"
	} else if alTruthy(xaWordKeccakP(hn, argc)) {
		if alEqual(idx, 0) {
			return "str"
		} else {
			return 1
		}
	} else if (alEqual(argc, 1) && alTruthy(xaWordSha512P(hn))) {
		return "str"
	} else if alTruthy(xaWordBlake2bP(hn, argc)) {
		if alEqual(idx, 1) {
			return 1
		} else {
			return "str"
		}
	} else if alTruthy(xaWordSha1P(hn, argc)) {
		return "str"
	} else if alTruthy(xaWordHmacKeyedP(hn, argc)) {
		if ((alEqual(hn, "bytes-sha256-from-midstate") && (idx >= 3)) ||
			(alEqual(hn, "bytes-sha256-slice") && (idx >= 2))) {
			return 1
		} else {
			return "str"
		}
	} else if alTruthy(xaWordModexpP(hn, argc)) {
		return "str"
	} else if (alEqual(argc, 4) && alEqual(hn, "i64-vec-ntt")) {
		if alEqual(idx, 0) {
			return "i64-vec"
		} else {
			return 1
		}
	} else if (alEqual(argc, 4) && alEqual(hn, "i64-vec-pqmul")) {
		if (idx < 3) {
			return "i64-vec"
		} else {
			return 1
		}
	} else if (alEqual(argc, 4) && alEqual(hn, "i64-vec-ecc")) {
		if alEqual(idx, 0) {
			return "i64-vec"
		} else if alEqual(idx, 1) {
			return "str"
		} else {
			return 1
		}
	} else if (alEqual(argc, 4) && alEqual(hn, "crc32-ieee-str")) {
		if alEqual(idx, 1) {
			return "str"
		} else {
			return 1
		}
	} else if (alEqual(argc, 4) && alEqual(hn, "crc32-ieee-u8-vec")) {
		if alEqual(idx, 1) {
			return "u8-vec"
		} else {
			return 1
		}
	} else if (alEqual(argc, 4) && alEqual(hn, "adler32-update")) {
		if alEqual(idx, 1) {
			return 0
		} else {
			return 1
		}
	} else if (alEqual(argc, 3) && alEqual(hn, "adler32-combine")) {
		return 1
	} else if (alEqual(argc, 1) && alTruthy(xaStrIn(hn, "u64", "u64->i64", "u64-not", "u64-bswap"))) {
		return "int"
	} else if (alEqual(argc, 2) &&
		alTruthy(xaStrIn(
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
			"u64>=",
		))) {
		return "int"
	} else {
		return 0
	}
}

// Runtime labels of the float string loads: each returns a boxed f64 that the inline lowering keeps unboxed.
func xaWordRtF64P(rtn any) any {
	return xaStrIn(rtn, "rt_b_bytes_f64_at", "rt_b_bytes_f32_at", "rt_b_bytes_f64be_at")
}

// Runtime labels of the 64-bit bit-manipulation builtins (`i64-popcnt`, `i64-ctz`, `i64-clz`).
func xaWordRtBitopP(rtn any) any {
	return xaStrIn(rtn, "rt_b_i64_popcnt", "rt_b_i64_ctz", "rt_b_i64_clz")
}

// AIR-L opcode for a 64-bit bit-manipulation runtime label, or nil.
func xaWordBitopLop(rtn any) any {
	if alEqual(rtn, "rt_b_i64_popcnt") {
		return "l.popcnt"
	} else if alEqual(rtn, "rt_b_i64_ctz") {
		return "l.ctz"
	} else if alEqual(rtn, "rt_b_i64_clz") {
		return "l.clz"
	} else {
		return nil
	}
}

// Runtime labels of the IEEE-754 bit casts: `rt_b_f64_to_bits` (an exact integer) and `rt_b_bits_to_f64` (an f64).
func xaWordRtBitsP(rtn any) any {
	return xaStrIn(rtn, "rt_b_f64_to_bits", "rt_b_bits_to_f64")
}

// Proven result kind of a wave-2 or wave-3 runtime label for the AIR-H facts and the H-to-L kind map, or nil
// (XXH32 and the XXH64 low word always return a fixnum or raise; `rt_b_bits_to_f64` an f64 or raises; a builder
// routine returns a builder or raises).
func xaWordRtKind(rtn any) any {
	if (alTruthy(xaWordRtF64P(rtn)) || alEqual(rtn, "rt_b_bits_to_f64")) {
		return "f64"
	} else if alEqual(rtn, "rt_b_f64_vec_make") {
		return "f64-vec"
	} else if (alEqual(rtn, "rt_b_vec_make") || alEqual(rtn, "rt_b_list_to_vec")) {
		return "vec"
	} else if alTruthy(xaStrIn(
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
		"rt_b_bytes_keccak_xof4x",
	)) {
		return "string"
	} else if (alTruthy(xaWordRtBitopP(rtn)) ||
		alTruthy(xaStrIn(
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
			"rt_b_u64_sub_borrow",
		))) {
		return "fix"
	} else if alTruthy(xaStrIn(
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
		"rt_fbip_u8_vec_vp8_lpf",
	)) {
		return "u8-vec"
	} else if (stringp(rtn) &&
		(alTruthy(stringEqAt(rtn, 0, "rt_b_r5_")) || alTruthy(stringEqAt(rtn, 0, "rt_fbip_r5_")))) {
		return "u8-vec"
	} else if alTruthy(xaStrIn(
		rtn,
		"rt_b_u8_vec_resample_h",
		"rt_fbip_u8_vec_resample_h",
		"rt_b_i32_vec_argon2_fill_block",
		"rt_fbip_i32_vec_argon2_fill_block",
		"rt_b_i32_vec_vp8l_xform",
		"rt_fbip_i32_vec_vp8l_xform",
		"rt_b_i32_vec_jpeg_idct8x8",
		"rt_fbip_i32_vec_jpeg_idct8x8",
	)) {
		return "i32-vec"
	} else if alTruthy(xaStrIn(rtn, "rt_b_i64_vec_jpeg_fdct8x8", "rt_fbip_i64_vec_jpeg_fdct8x8")) {
		return "i64-vec"
	} else if alTruthy(xaWordStrbufRtP(rtn)) {
		return "strbuf"
	} else {
		return nil
	}
}

// Runtime labels whose every normal return is a string builder: `strbuf-new` and the shared and affine appends and
// clears, each of which validates its builder (or allocates a fresh one) before returning it and raises otherwise.
func xaWordStrbufRtP(rtn any) any {
	return alAnd(
		stringp(rtn),
		func() any {
			return alOr(
				stringEqAt(rtn, 0, "rt_b_strbuf_push_"),
				func() any {
					return alOr(
						stringEqAt(rtn, 0, "rt_fbip_strbuf_push_"),
						func() any {
							return xaStrIn(rtn, "rt_b_strbuf_new", "rt_b_strbuf_clear", "rt_fbip_strbuf_clear")
						},
					)
				},
			)
		},
	)
}

// AIR-H proven `kind` fact of a heap result that xa-air-opt-h-rt-proven-fact does not list itself (vec-make's
// fresh boxed vector, a string builder, or a u8-vec word/copy/fill update), else nil.
func xaWordRtKindFact(rtn any) any {
	k := xaWordRtKind(rtn)
	if (alEqual(k, "vec") ||
		alEqual(k, "strbuf") ||
		alEqual(k, "u8-vec") ||
		alEqual(k, "i32-vec") ||
		alEqual(k, "i64-vec")) {
		return []any{"kind", k}
	} else {
		return nil
	}
}

// Runtime labels of the pure word builtins: they return a fixnum, never allocate and never reach a safepoint.
func xaWordRtFixP(rtn any) any {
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
		"rt_b_u8_vec_u56_at",
	)
}

// Runtime labels whose result is always a fixnum (the AIR-H `fix` fact): the pure word builtins, plus the wave-3
// labels of proven kind `fix` (XXH32 and the XXH64 low word, which raise rather than return anything else).
func xaWordRtFixresP(rtn any) any {
	return alOr(xaWordRtFixP(rtn), func() any { return alEqual(xaWordRtKind(rtn), "fix") })
}

// Runtime calls the word lowering emits that never allocate or reach a safepoint: the pure word builtins, the
// 64-bit bitops, the in-place writability probe of the inline appends, and the hand-assembled AEAD hardware leaves.
func xaWordRtNogcP(rtn any) any {
	return alOr(
		xaWordRtFixP(rtn),
		func() any {
			return alOr(
				xaWordRtBitopP(rtn),
				func() any {
					return alOr(
						alEqual(rtn, "rt_b_i64_bit_raw"),
						func() any {
							return xaStrIn(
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
								"rt_b_u64_ge",
							)
						},
					)
				},
			)
		},
	)
}

// Runtime labels of the word builtins, their integer and float appends, the float loads, f64-vec-make, vec-make and
// AES-ECB, all of fixed arity two (backend ABI descriptors).
func xaWordRtArity2P(rtn any) any {
	return alOr(
		xaWordRtFixP(rtn),
		func() any {
			return alOr(
				(xaWordPushRtWidth(rtn) > 0),
				func() any {
					return alOr(
						(xaWordPushfRtWidth(rtn) > 0),
						func() any {
							return alOr(
								xaWordRtF64P(rtn),
								func() any {
									return alOr(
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
											"rt_mut_bytes_i64_at",
										),
										func() any {
											return alOr(
												alEqual(rtn, "rt_keccak4x_hw"),
												func() any {
													return alOr(
														alEqual(rtn, "rt_keccak1x_hw"),
														func() any {
															return alOr(alEqual(rtn, "rt_keccak1x_avx512"), func() any { return xaWordU64Rt2P(rtn) })
														},
													)
												},
											)
										},
									)
								},
							)
						},
					)
				},
			)
		},
	)
}

// Runtime labels taking exactly one argument for the backend ABI descriptors: the ASCII case maps, the IEEE-754 bit
// casts, the 64-bit bitops, the inline FBIP ownership probes (AArch64 calls them; x86-64 expands `rt_w1d_in_nursery`
// and `rt_w1d_vec_writable` inline), the AEAD hardware leaf entrypoints, the SHA-2 builtins and the SHA-512 HW probe.
func xaWordRtArity1P(rtn any) any {
	return alOr(
		xaWordRtBitsP(rtn),
		func() any {
			return alOr(
				xaWordRtBitopP(rtn),
				func() any {
					return alOr(
						alEqual(rtn, "rt_b_i64_bit_raw"),
						func() any {
							return alOr(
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
									"rt_w1d_i64_to_val",
								),
								func() any {
									return xaWordU64Rt1P(rtn)
								},
							)
						},
					)
				},
			)
		},
	)
}

// The `i64-vec-ntt`, `i64-vec-pqmul` and `i64-vec-ecc` runtime labels: the copying `rt_b_` forms and the in-place `rt_fbip_`
// forms, each returning an i64-vec or raising.
func xaWordNttRtP(rtn any) any {
	return xaStrIn(
		rtn,
		"rt_b_i64_vec_ntt",
		"rt_fbip_i64_vec_ntt",
		"rt_b_i64_vec_pqmul",
		"rt_fbip_i64_vec_pqmul",
		"rt_b_i64_vec_ecc",
		"rt_fbip_i64_vec_ecc",
	)
}

// Runtime labels taking exactly three arguments for the backend ABI descriptors: Keccak absorb, BLAKE2b, modexp,
// SecretSlot HMAC/IV12, Adler-32 combine, and u8-vec LE word stores.
func xaWordRtArity3P(rtn any) any {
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
		"rt_mut_bytes_set_i64",
	)
}

// Runtime labels taking exactly five arguments for the backend ABI descriptors: parameterized BLAKE2b, SecretSlot AEAD,
// u8-vec-copy, and R4 5-arg hardware leaves.
func xaWordRtArity5P(rtn any) any {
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
		"rt_mut_bytes_copy_from",
	)
}

// Runtime labels taking exactly six arguments for the backend ABI descriptors: R4/R5 6-arg builtins and HW leaves.
func xaWordRtArity6P(rtn any) any {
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
		"rt_mut_bytes_swizzle4",
	)
}

// Runtime labels taking exactly seven arguments for the backend ABI descriptors: R4/R5 7-arg builtins.
func xaWordRtArity7P(rtn any) any {
	return xaStrIn(
		rtn,
		"rt_b_u8_vec_deinterleave",
		"rt_fbip_u8_vec_deinterleave",
		"rt_b_u8_vec_interleave",
		"rt_fbip_u8_vec_interleave",
		"rt_b_i32_vec_argon2_fill_block",
		"rt_fbip_i32_vec_argon2_fill_block",
		"rt_b_i64_vec_jpeg_fdct8x8",
		"rt_fbip_i64_vec_jpeg_fdct8x8",
	)
}

// Runtime labels taking exactly eight arguments for the backend ABI descriptors: R4 8-arg builtins.
func xaWordRtArity8P(rtn any) any {
	return xaStrIn(
		rtn,
		"rt_b_u8_vec_byte_op",
		"rt_fbip_u8_vec_byte_op",
		"rt_b_u8_vec_macc_u8",
		"rt_fbip_u8_vec_macc_u8",
		"rt_b_u8_vec_resample_h",
		"rt_fbip_u8_vec_resample_h",
		"rt_b_u8_vec_resample_v16",
		"rt_fbip_u8_vec_resample_v16",
	)
}

// Runtime labels taking exactly four arguments for the backend ABI descriptors: the range hashes, AEAD seal/open, the
// Keccak sponge, the NTT, the SHA-512 hardware compressor, IEEE CRC-32 / Adler-32 checksums, and u8-vec-fill.
func xaWordRtArity4P(rtn any) any {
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
		"rt_r5_vp8_lpf_hw",
	)
}

// Runtime labels taking exactly nine arguments: R5 per-codec entrypoints and `mut-bytes` 9-arg pixel kernels.
func xaWordRtArity9P(rtn any) any {
	return alAnd(
		stringp(rtn),
		func() any {
			return alOr(
				stringEqAt(rtn, 0, "rt_b_r5_"),
				func() any {
					return alOr(
						stringEqAt(rtn, 0, "rt_fbip_r5_"),
						func() any {
							return (alEqual(rtn, "rt_mut_bytes_color_conv") ||
								alEqual(rtn, "rt_mut_bytes_png_unfilter") ||
								alEqual(rtn, "rt_mut_bytes_yuv420_to_rgba"))
						},
					)
				},
			)
		},
	)
}

// True when both backend kits give runtime label `rtn` the fixed arity `n`.
func xaWordAbiArityOkP(rtn any, n any) any {
	return ((xaBeX64RtFixedArity1(rtn) == n) && (xaBeA64RtFixedArity1(rtn) == n))
}

// Backend ABI regression check run by xa-be-x64-selftest: both kits give the range hashes arity 4, the float
// appends arity 2 and the IEEE-754 bit casts arity 1; raises on any mismatch.
func xaWordAbiSelftest() any {
	if (alTruthy(xaWordAbiArityOkP("rt_b_bytes_xxh32", 4)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_bytes_xxh64", 4)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_bytes_xxh64_low", 4)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_strbuf_push_f64", 2)) &&
		alTruthy(xaWordAbiArityOkP("rt_fbip_strbuf_push_f32", 2)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_f64_to_bits", 1)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_bits_to_f64", 1)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_i64_popcnt", 1)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_i64_ctz", 1)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_i64_clz", 1)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_i64_bit_raw", 1)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_bytes_blake2b", 3)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_bytes_blake2b_param", 5)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_bytes_sha1", 1)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_bytes_hmac_sha1", 2)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_bytes_hmac_sha256_init", 1)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_bytes_hmac_sha256_mac", 2)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_bytes_sha256_midstate", 1)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_bytes_sha256_from_midstate", 5)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_bytes_sha256_slice", 4)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_bytes_modexp_ct", 3)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_crc32_ieee_str", 4)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_crc32_ieee_u8_vec", 4)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_adler32_update", 4)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_adler32_combine", 3)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_u8_vec_u16_at", 2)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_u8_vec_u32_at", 2)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_u8_vec_u56_at", 2)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_u8_vec_set_u16", 3)) &&
		alTruthy(xaWordAbiArityOkP("rt_fbip_u8_vec_set_u16", 3)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_u8_vec_set_u32", 3)) &&
		alTruthy(xaWordAbiArityOkP("rt_fbip_u8_vec_set_u32", 3)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_u8_vec_set_u56", 3)) &&
		alTruthy(xaWordAbiArityOkP("rt_fbip_u8_vec_set_u56", 3)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_u8_vec_copy", 5)) &&
		alTruthy(xaWordAbiArityOkP("rt_fbip_u8_vec_copy", 5)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_u8_vec_fill", 4)) &&
		alTruthy(xaWordAbiArityOkP("rt_fbip_u8_vec_fill", 4)) &&
		alTruthy(xaWordAbiArityOkP("rt_b_u8_vec_eq_range", 5))) {
		return true
	} else {
		panic("x64 selftest: word builtin runtime arity regression (range hashes 4, float appends 2, bit casts 1)")
	}
}

// Byte width of an append routine (`rt_b_` or `rt_fbip_strbuf_push_uN`), or 0 for any other label.
func xaWordPushRtWidth(rtn any) any {
	if alTruthy(xaStrIn(rtn, "rt_b_strbuf_push_u16", "rt_fbip_strbuf_push_u16")) {
		return 2
	} else if alTruthy(xaStrIn(rtn, "rt_b_strbuf_push_u32", "rt_fbip_strbuf_push_u32")) {
		return 4
	} else if alTruthy(xaStrIn(rtn, "rt_b_strbuf_push_u56", "rt_fbip_strbuf_push_u56")) {
		return 7
	} else if alTruthy(xaStrIn(rtn, "rt_b_strbuf_push_u64", "rt_fbip_strbuf_push_u64")) {
		return 8
	} else {
		return 0
	}
}

// Byte width of a float append routine (`rt_b_` or `rt_fbip_strbuf_push_f64` / `_f32`), or 0 for any other label.
func xaWordPushfRtWidth(rtn any) any {
	if alTruthy(xaStrIn(rtn, "rt_b_strbuf_push_f64", "rt_fbip_strbuf_push_f64")) {
		return 8
	} else if alTruthy(xaStrIn(rtn, "rt_b_strbuf_push_f32", "rt_fbip_strbuf_push_f32")) {
		return 4
	} else {
		return 0
	}
}

// Byte width of an inline u8-vec little-endian word load (`rt_b_u8_vec_u{16,32,56}_at`), or 0.
func xaWordU8loadWidth(rtn any) any {
	if alEqual(rtn, "rt_b_u8_vec_u16_at") {
		return 2
	} else if alEqual(rtn, "rt_b_u8_vec_u32_at") {
		return 4
	} else if alEqual(rtn, "rt_b_u8_vec_u56_at") {
		return 7
	} else {
		return 0
	}
}

// Byte width of an affine inline u8-vec little-endian word store (`rt_fbip_u8_vec_set_u{16,32,56}`), or 0.
func xaWordU8setWidth(rtn any) any {
	if alEqual(rtn, "rt_fbip_u8_vec_set_u16") {
		return 2
	} else if alEqual(rtn, "rt_fbip_u8_vec_set_u32") {
		return 4
	} else if alEqual(rtn, "rt_fbip_u8_vec_set_u56") {
		return 7
	} else {
		return 0
	}
}

// Load kind of a string word read routine for xa-air-h2l-emit-str-word, or nil for any other label. The 64-bit
// loads (`i64s` signed, `u64` unsigned) return a BigInt for a word outside the fixnum range.
func xaWordLoadRtKind(rtn any) any {
	if alEqual(rtn, "rt_b_bytes_u32_at") {
		return "i32"
	} else if alEqual(rtn, "rt_b_bytes_u16_at") {
		return "i16"
	} else if alEqual(rtn, "rt_b_bytes_u56_at") {
		return "u56"
	} else if alEqual(rtn, "rt_b_bytes_u16be_at") {
		return "be16"
	} else if alEqual(rtn, "rt_b_bytes_u32be_at") {
		return "be32"
	} else if alEqual(rtn, "rt_b_bytes_i64_at") {
		return "i64s"
	} else if alEqual(rtn, "rt_b_bytes_u64_at") {
		return "u64"
	} else {
		return nil
	}
}

// Selects the word builtin `call.rt` sites lowered inline by xa-air-h2l-word-emit: a word load on a proven string,
// a u8-vec LE word load, an affine integer or float append (`rt_fbip_strbuf_push_uN`, `_f64`, `_f32`) and `fxmulhi`,
// each with two tagged `val` arguments.
func xaAirH2lWordP(cname any, args any, origArgs any, ak1 any, kmap any, valtbl any, dst any) any {
	return alAnd(
		(xaListLen(args) == 3),
		func() any {
			return alAnd(
				alEqual(xaAirVOpType(nth(1, args), valtbl), "val"),
				func() any {
					return alAnd(
						alEqual(xaAirVOpType(nth(2, args), valtbl), "val"),
						func() any {
							return func() any {
								if (!(xaWordLoadRtKind(cname) == nil)) {
									return xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, "string")
								} else if (xaWordU8loadWidth(cname) > 0) {
									return ((!(dst == nil)) && alEq(xaAirVOpTag(nth(1, args)), alSym("var")))
								} else if alEqual(cname, "rt_b_fxmulhi") {
									return (!(dst == nil))
								} else if (xaWordPushRtWidth(cname) > 0) {
									return alAnd(
										stringEqAt(cname, 0, "rt_fbip_"),
										func() any {
											return ((!(dst == nil)) && alEq(xaAirVOpTag(nth(1, args)), alSym("var")))
										},
									)
								} else if (xaWordPushfRtWidth(cname) > 0) {
									return xaAirH2lWordPushfP(cname, args, valtbl, dst)
								} else {
									return nil
								}
							}()
						},
					)
				},
			)
		},
	)
}

// Selects the affine float appends lowered inline (`rt_fbip_strbuf_push_f64` / `_f32` on a named builder, with two
// tagged arguments and a destination). The H-to-L box-elision scan applies the same test, since such a site reads
// its value from `f64-unbox-map` when the producer's box was elided.
func xaAirH2lWordPushfP(cname any, args any, valtbl any, dst any) any {
	return alAnd(
		stringEqAt(cname, 0, "rt_fbip_"),
		func() any {
			return ((xaWordPushfRtWidth(cname) > 0) &&
				(xaListLen(args) == 3) &&
				(!(dst == nil)) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
				alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
				alEqual(xaAirVOpType(nth(2, args), valtbl), "val"))
		},
	)
}

// Lowers a call accepted by xa-air-h2l-word-p. A constant or proven-fixnum operand drops its tag check.
func xaAirH2lWordEmit(cname any, args any, origArgs any, ak1 any, ak2 any, kmap any, valtbl any, blocks any, dst any, st any) any {
	a1 := nth(1, args)
	a2 := nth(2, args)
	c2 := xaAirH2lConstFixnum(a2, valtbl, blocks)
	kf2 := alOr(
		alEqual(ak2, "fix"),
		func() any {
			return alOr(
				xaAirH2lOpIsKindP(a2, kmap, "fix"),
				func() any {
					return xaAirH2lOpKnownFixP(a2, valtbl, blocks)
				},
			)
		},
	)
	lk := xaWordLoadRtKind(cname)
	u8w := xaWordU8loadWidth(cname)
	if (!(lk == nil)) {
		ck := xaAirH2lConstNonnegIdx(a2, nil, c2, 268435450)
		return xaAirH2lEmitStrWord(a1, a2, nil, true, kf2, ck, lk, cname, dst, st)
	} else if (u8w > 0) {
		ck := xaAirH2lConstNonnegIdx(a2, nil, c2, 268435450)
		kv := xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, "u8-vec")
		return xaAirH2lWordEmitU8load(a1, a2, kv, kf2, ck, u8w, cname, dst, st)
	} else if alEqual(cname, "rt_b_fxmulhi") {
		c1 := xaAirH2lConstFixnum(a1, valtbl, blocks)
		return xaAirH2lWordEmitMulhi(
			a1,
			a2,
			alOr(
				(!(c1 == nil)),
				func() any {
					return xaAirH2lArgFixP(1, ak1, origArgs, args, kmap, valtbl, blocks)
				},
			),
			alOr((!(c2 == nil)), func() any { return kf2 }),
			c1,
			c2,
			dst,
			st,
		)
	} else if (xaWordPushfRtWidth(cname) > 0) {
		return xaAirH2lWordEmitPush(
			args,
			xaWordPushfRtWidth(cname),
			xaAirH2lArgKindP(2, ak2, origArgs, args, kmap, "f64"),
			true,
			xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, "strbuf"),
			dst,
			st,
		)
	} else {
		return xaAirH2lWordEmitPush(
			args,
			xaWordPushRtWidth(cname),
			kf2,
			nil,
			xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, "strbuf"),
			dst,
			st,
		)
	}
}

// `fxmulhi`: the signed high word of the tagged product is floor(a * b / 2^58); doubling it and clearing the low
// three bits gives the tagged floor(a * b / 2^60), wrapping only for a = b = -2^60. The final `and -8` (not the
// equal `(H & -4) << 1`) lets alien-ir-verify prove a tagged fixnum live across safepoints. Non-fixnums trap.
func xaAirH2lWordEmitMulhi(aOp any, bOp any, aFix any, bFix any, aConst any, bConst any, dst any, st any) any {
	gr := xaAirH2lGuardFx2(aOp, bOp, aFix, bFix, aConst, bConst, st)
	hr := xaAirH2lEmitFresh("i64", "l.mulh", []any{nth(0, gr), nth(1, gr)}, nth(2, gr))
	sr := xaAirH2lEmitFresh(
		"i64",
		"l.shl",
		[]any{[]any{alSym("var"), alHead(hr)}, []any{alSym("imm-i"), 1}},
		alTail(hr),
	)
	mr := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(sr)}, []any{alSym("imm-i"), -8}},
		alTail(sr),
	)
	return xaAirH2lEmitDst(
		dst,
		"val",
		"l.fix.word",
		[]any{[]any{alSym("var"), alHead(mr)}},
		[]any{[]any{"tag0", true}},
		alTail(mr),
	)
}

// Continue in a fresh block when the `b1` comparison `cmp` holds, else branch to `fail`.
func xaAirH2lWordGuard(cmp any, args any, fail any, src any, st any) any {
	test := xaAirH2lEmitFresh("b1", cmp, args, st)
	next := xaAirH2lFreshBlk(alTail(test))
	__th_1 := alTail(next)
	__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(test), alHead(next), nil, fail, nil, src), __th_1)
	return xaAirH2lOpenBlk(alHead(next), nil, nil, __th_2)
}

// In-place ownership guard of the inline FBIP fast paths for a tagged heap object `v-op` (a string builder; the
// packed-vector setters emit the same probe): `rt_w1d_vec_writable` on its base address, the nursery or current
// arena, or old space outside arenas and the sandbox, exactly the test the runtime FBIP routines and
// `rt_w1d_strbuf_writable` apply, so large builders stay inline (x86-64 expands the probe without a call). Returns
// the state in the block where `v-op` may be updated in place; a frozen, arena-foreign or sandboxed object
// branches to `fail`.
func xaAirH2lWordOwnerGuard(vOp any, fail any, src any, st any) any {
	vw := xaAirH2lEmitFresh("i64", "l.val.bits", []any{vOp}, st)
	obj := xaAirH2lEmitFresh(
		"i64",
		"l.sub",
		[]any{[]any{alSym("var"), alHead(vw)}, []any{alSym("imm-i"), 5}},
		alTail(vw),
	)
	own := xaAirH2lEmitFresh(
		"i64",
		"call.rt",
		[]any{[]any{alSym("imm-sym"), "rt_w1d_vec_writable"}, []any{alSym("var"), alHead(obj)}},
		alTail(obj),
	)
	return xaAirH2lWordGuard(
		"l.ne",
		[]any{[]any{alSym("var"), alHead(own)}, []any{alSym("imm-i"), 0}},
		fail,
		src,
		alTail(own),
	)
}

// Store the low `k` bytes of raw word `raw` at the builder's length `n`: one exact-width store for 2, 4 or 8 bytes,
// one 8-byte store for 7 (the guard reserved 8 bytes; the extra byte lies past the new length and is never read).
func xaAirH2lWordPushStore(sbOp any, nOp any, rawOp any, k any, st any) any {
	sty := func() any {
		if (k == 2) {
			return "i16"
		} else if (k == 4) {
			return "i32"
		} else {
			return "i64"
		}
	}()
	vr := func() any {
		if alEqual(sty, "i64") {
			return alCons(rawOp, st)
		} else {
			tr := xaAirH2lEmitFresh(sty, "l.trunc", []any{[]any{alSym("imm-type"), sty}, rawOp}, st)
			return alCons([]any{alSym("var"), alHead(tr)}, alTail(tr))
		}
	}()
	return xaAirH2lEmitFacts(
		nil,
		"l.storex",
		[]any{
			[]any{alSym("imm-type"), sty},
			sbOp,
			nOp,
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), 19},
			alHead(vr),
		},
		nil,
		nil,
		alTail(vr),
	)
}

// Inline an affine strbuf integer or float append into a writable builder with room for the store
// (xa-air-h2l-word-owner-guard: the nursery or current arena, or old space outside arenas, so large builders stay
// inline): length and capacity loads, the store and a length bump. Sandbox mode 2, a non-builder, a frozen or short
// builder and a value outside the inline case (a non-fixnum for the integer appends, BigInts included; anything but
// an f64 for the float appends, integers included) branch to the cold `rt_fbip_strbuf_push_*` routine, which owns
// those cases. `kf` proves the value a fixnum (integer) or an f64 (`float`), and `ksb` the builder (its tag and
// subtag guards are skipped). The value check comes first, so the sandbox check heads the checks the writable-flag
// pass (xa-air-opt-pwf-fn) elides.
func xaAirH2lWordEmitPush(args any, k any, kf any, float any, ksb any, dst any, st any) any {
	sbOp := nth(1, args)
	xOp := nth(2, args)
	uv := func() any { if alTruthy(float) { return xaAirH2lLookupUnboxedF64(xOp, st) }; return nil }()
	u64v := func() any { if ((!alTruthy(float)) && (k == 8)) { return xaWordU64Lookup(xOp, st) }; return nil }()
	src := xaAirH2lStSrc(st)
	slow := xaAirH2lFreshBlk(st)
	fail := alHead(slow)
	join := xaAirH2lFreshBlk(alTail(slow))
	xr := func() any { if (!(u64v == nil)) { return alCons(u64v, alTail(join)) }; return xaAirH2lWordPushVal(xOp, float, kf, fail, src, alTail(join)) }()
	sbm := xaAirH2lEmitFresh(
		"i64",
		"l.tc.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "sandbox"}},
		alTail(xr),
	)
	s0 := xaAirH2lWordGuard(
		"l.ne",
		[]any{[]any{alSym("var"), alHead(sbm)}, []any{alSym("imm-i"), 2}},
		fail,
		src,
		alTail(sbm),
	)
	s1 := func() any { if alTruthy(ksb) { return s0 }; return xaAirH2lEmitSubtagGuard(sbOp, 208, fail, src, s0) }()
	s3 := xaAirH2lWordOwnerGuard(sbOp, fail, src, s1)
	nr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, sbOp, []any{alSym("imm-i"), 3}},
		s3,
	)
	capr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, sbOp, []any{alSym("imm-i"), 11}},
		alTail(nr),
	)
	endr := xaAirH2lEmitFresh(
		"i64",
		"l.add",
		[]any{
			[]any{alSym("var"), alHead(nr)},
			[]any{alSym("imm-i"), func() any { if (k == 7) { return 8 }; return k }()},
		},
		alTail(capr),
	)
	s4 := xaAirH2lWordGuard(
		"l.ule",
		[]any{[]any{alSym("var"), alHead(endr)}, []any{alSym("var"), alHead(capr)}},
		fail,
		src,
		alTail(endr),
	)
	rw := func() any {
		if (!(u64v == nil)) {
			return alCons([]any{alSym("var"), u64v}, s4)
		} else {
			return xaAirH2lWordPushRaw(
				xOp,
				func() any { if alTruthy(float) { return k }; return 0 }(),
				alHead(xr),
				s4,
			)
		}
	}()
	s5 := xaAirH2lWordPushStore(sbOp, []any{alSym("var"), alHead(nr)}, alHead(rw), k, alTail(rw))
	n1 := xaAirH2lEmitFresh(
		"i64",
		"l.add",
		[]any{[]any{alSym("var"), alHead(nr)}, []any{alSym("imm-i"), k}},
		s5,
	)
	s6 := xaAirH2lEmitFacts(
		nil,
		"l.store",
		[]any{
			[]any{alSym("imm-type"), "i64"},
			sbOp,
			[]any{alSym("imm-i"), 3},
			[]any{alSym("var"), alHead(n1)},
		},
		nil,
		nil,
		alTail(n1),
	)
	s7 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(join), []any{xaAirVOpArg1(sbOp)}, src), s6)
	s8 := xaAirH2lOpenBlk(fail, nil, []any{"cold"}, s7)
	ret := xaAirH2lWordPushCold(args, uv, u64v, s8)
	s9 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(join), []any{alHead(ret)}, src), alTail(ret))
	return xaAirH2lOpenBlk(alHead(join), []any{[]any{dst, "val", nil}}, nil, s9)
}

// Value check of an inline append, as `(f64-var . state)`: the fixnum tag guard of an integer append (skipped when
// `kf` proves it; no f64), or the unboxed f64 of a float append (the elided box's value, a proven f64's payload or a
// checked f64 box; anything else, an integer included, branches to `fail`).
func xaAirH2lWordPushVal(xOp any, float any, kf any, fail any, src any, st any) any {
	if alTruthy(float) {
		return xaAirH2lUnboxF64Chk(xOp, kf, fail, src, st)
	} else if alTruthy(kf) {
		return alCons(nil, st)
	} else {
		return alCons(nil, xaAirH2lEmitFixGuard(xOp, fail, src, st))
	}
}

// Raw little-endian word an inline append stores, as `(operand . state)`: the untagged fixnum `x-op` (`fk` 0), the
// bits of the f64 `fv` (`fk` 8), or the zero-extended bits of its single rounding (`fk` 4, like f32-vec-set).
func xaAirH2lWordPushRaw(xOp any, fk any, fv any, st any) any {
	if (fk == 8) {
		b := xaAirH2lEmitFresh(
			"i64",
			"l.bitcast",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), fv}},
			st,
		)
		return alCons([]any{alSym("var"), alHead(b)}, alTail(b))
	} else if (fk == 4) {
		c := xaAirH2lEmitFresh("f32", "l.cvt.f32.f64", []any{[]any{alSym("var"), fv}}, st)
		b := xaAirH2lEmitFresh(
			"i32",
			"l.bitcast",
			[]any{[]any{alSym("imm-type"), "i32"}, []any{alSym("var"), alHead(c)}},
			alTail(c),
		)
		z := xaAirH2lEmitFresh(
			"i64",
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(b)}},
			alTail(b),
		)
		return alCons([]any{alSym("var"), alHead(z)}, alTail(z))
	} else {
		xw := xaAirH2lEmitFresh("i64", "l.val.bits", []any{xOp}, st)
		raw := xaAirH2lEmitFresh(
			"i64",
			"l.sar",
			[]any{[]any{alSym("var"), alHead(xw)}, []any{alSym("imm-i"), 3}},
			alTail(xw),
		)
		return alCons([]any{alSym("var"), alHead(raw)}, alTail(raw))
	}
}

// Cold call of an inline append: the original runtime call, re-boxing an elided f64 or u64 operand when needed.
func xaAirH2lWordPushCold(args any, uv any, u64v any, st any) any {
	if (!(uv == nil)) {
		bx := xaAirH2lBoxF64To(uv, nil, nil, nil, st)
		return xaAirH2lEmitFresh(
			"val",
			"call.rt",
			[]any{nth(0, args), nth(1, args), []any{alSym("var"), alHead(bx)}},
			alTail(bx),
		)
	} else if (!(u64v == nil)) {
		bx := xaAirH2lEmitFresh(
			"val",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_w1d_u64_to_val"}, []any{alSym("var"), u64v}},
			st,
		)
		return xaAirH2lEmitFresh(
			"val",
			"call.rt",
			[]any{nth(0, args), nth(1, args), []any{alSym("var"), alHead(bx)}},
			alTail(bx),
		)
	} else {
		return xaAirH2lEmitFresh("val", "call.rt", args, st)
	}
}

// Bytes spanned by a string word load kind (see xa-air-h2l-emit-str-word).
func xaAirH2lWordSpan(ty any) any {
	if alEqual(ty, "i8") {
		return 1
	} else if alTruthy(xaStrIn(ty, "i16", "be16")) {
		return 2
	} else if alEqual(ty, "u56") {
		return 7
	} else if alTruthy(xaStrIn(ty, "i64s", "u64")) {
		return 8
	} else {
		return 4
	}
}

// `(memory-type . payload-displacement)` of a string word load kind. The payload starts at +14 from the tagged
// pointer; `be16` reads the 32-bit word ending at offset + 2 and `u56` the 64-bit word ending at offset + 7, so
// neither touches a byte past the string (both stay inside the length word at offset 0).
func xaAirH2lWordMem(ty any) any {
	if alEqual(ty, "u56") {
		return alCons("i64", 13)
	} else if alEqual(ty, "be16") {
		return alCons("i32", 12)
	} else if alEqual(ty, "be32") {
		return alCons("i32", 14)
	} else if alTruthy(xaStrIn(ty, "i64s", "u64")) {
		return alCons("i64", 14)
	} else {
		return alCons(ty, 14)
	}
}

// Turn the loaded `mty` word `wv` into the zero-extended unsigned value of load kind `ty` (the 64-bit kinds keep
// the whole word): `(var . state)`.
func xaAirH2lWordValue(ty any, mty any, wv any, st any) any {
	if alTruthy(xaStrIn(ty, "i64s", "u64")) {
		return alCons(wv, st)
	} else if alEqual(ty, "u56") {
		return xaAirH2lEmitFresh("i64", "l.shr", []any{[]any{alSym("var"), wv}, []any{alSym("imm-i"), 8}}, st)
	} else if alTruthy(xaStrIn(ty, "be16", "be32")) {
		sw := xaAirH2lEmitFresh(mty, "l.bswap", []any{[]any{alSym("var"), wv}}, st)
		zr := xaAirH2lEmitFresh(
			"i64",
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(sw)}},
			alTail(sw),
		)
		if alEqual(ty, "be32") {
			return zr
		} else {
			return xaAirH2lEmitFresh(
				"i64",
				"l.and",
				[]any{[]any{alSym("var"), alHead(zr)}, []any{alSym("imm-i"), 65535}},
				alTail(zr),
			)
		}
	} else {
		return xaAirH2lEmitFresh(
			"i64",
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), wv}},
			st,
		)
	}
}

// Emit the string tag and fixnum index checks of a word load (each skipped when proven) and return the state
// positioned in the block where both passed; a failed check branches to `sblk`.
func xaAirH2lWordStrGuards(sOp any, idxOp any, knownStr any, idxKnown any, sblk any, src any, st1 any) any {
	if (alTruthy(knownStr) && alTruthy(idxKnown)) {
		return st1
	} else if alTruthy(knownStr) {
		brl := xaAirH2lFreshBlk(st1)
		lblk := alHead(brl)
		wir := xaAirH2lEmitFresh("i64", "l.val.bits", []any{idxOp}, alTail(brl))
		itr := xaAirH2lEmitFresh(
			"i64",
			"l.and",
			[]any{[]any{alSym("var"), alHead(wir)}, []any{alSym("imm-i"), 7}},
			alTail(wir),
		)
		ifr := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(itr)}, []any{alSym("imm-i"), 0}},
			alTail(itr),
		)
		s0 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ifr), lblk, nil, sblk, nil, src), alTail(ifr))
		return xaAirH2lOpenBlk(lblk, nil, nil, s0)
	} else {
		brl := xaAirH2lFreshBlk(st1)
		lblk := alHead(brl)
		wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{sOp}, alTail(brl))
		tgr := xaAirH2lEmitFresh(
			"i64",
			"l.and",
			[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
			alTail(wr),
		)
		i2r := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(tgr)}, []any{alSym("imm-i"), 2}},
			alTail(tgr),
		)
		s0 := func() any {
			if alTruthy(idxKnown) {
				return xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(i2r), lblk, nil, sblk, nil, src), alTail(i2r))
			} else {
				brix := xaAirH2lFreshBlk(alTail(i2r))
				ixblk := alHead(brix)
				s0a := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(i2r), ixblk, nil, sblk, nil, src), alTail(brix))
				s0b := xaAirH2lOpenBlk(ixblk, nil, nil, s0a)
				wir := xaAirH2lEmitFresh("i64", "l.val.bits", []any{idxOp}, s0b)
				itr := xaAirH2lEmitFresh(
					"i64",
					"l.and",
					[]any{[]any{alSym("var"), alHead(wir)}, []any{alSym("imm-i"), 7}},
					alTail(wir),
				)
				ifr := xaAirH2lEmitFresh(
					"b1",
					"l.eq",
					[]any{[]any{alSym("var"), alHead(itr)}, []any{alSym("imm-i"), 0}},
					alTail(itr),
				)
				return xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(ifr), lblk, nil, sblk, nil, src), alTail(ifr))
			}
		}()
		return xaAirH2lOpenBlk(lblk, nil, nil, s0)
	}
}

// The 64-bit loads keep only fixnum-range words inline, `raw` being the loaded word and `sh` its tagged shift:
// `i64s` when shifting the tag back out restores the signed word, `u64` when the top four bits are clear. Any other
// word branches to `sblk`, whose runtime call boxes the exact BigInt. Every narrower kind fits and passes `st` on.
func xaAirH2lWordFixCheck(ty any, raw any, sh any, sblk any, src any, st any) any {
	if alEqual(ty, "i64s") {
		back := xaAirH2lEmitFresh("i64", "l.sar", []any{[]any{alSym("var"), sh}, []any{alSym("imm-i"), 3}}, st)
		return xaAirH2lWordGuard(
			"l.eq",
			[]any{[]any{alSym("var"), alHead(back)}, []any{alSym("var"), raw}},
			sblk,
			src,
			alTail(back),
		)
	} else if alEqual(ty, "u64") {
		top := xaAirH2lEmitFresh(
			"i64",
			"l.shr",
			[]any{[]any{alSym("var"), raw}, []any{alSym("imm-i"), 60}},
			st,
		)
		return xaAirH2lWordGuard(
			"l.eq",
			[]any{[]any{alSym("var"), alHead(top)}, []any{alSym("imm-i"), 0}},
			sblk,
			src,
			alTail(top),
		)
	} else {
		return st
	}
}

// Checked inline string read (`ty` "i8" for `byte`/`char-code-at`, else a word load) into a fixnum `dst`: a bad index
// reaches the shared `bounds` trap and a failed guard re-runs `rtn`, so the hot path keeps no call and no join (a
// 64-bit word outside the fixnum range joins from a cold `rtn` call that returns the exact BigInt).
func xaAirH2lEmitStrWord(sOp any, idxOp any, isI64Idx any, knownStr any, knownFixIdx any, constK any, ty any, rtn any, dst any, st any) any {
	hasConstK := (!(constK == nil))
	span := xaAirH2lWordSpan(ty)
	mem := xaAirH2lWordMem(ty)
	idxKnown := alOr(isI64Idx, func() any { return alOr(knownFixIdx, func() any { return hasConstK }) })
	if ((span == 1) &&
		alTruthy(knownStr) &&
		alTruthy(idxKnown) &&
		(!alTruthy(isI64Idx)) &&
		alTruthy(xaAirH2lVsInbP(dst, st))) {
		uir := xaAirH2lWordRawIdx(idxOp, nil, constK, st)
		b8r := func() any {
			if alTruthy(hasConstK) {
				return xaAirH2lEmitFresh(
					alHead(mem),
					"l.load",
					[]any{[]any{alSym("imm-type"), alHead(mem)}, sOp, []any{alSym("imm-i"), (alTail(mem) + constK)}},
					alTail(uir),
				)
			} else {
				return xaAirH2lEmitFresh(
					alHead(mem),
					"l.loadx",
					[]any{
						[]any{alSym("imm-type"), alHead(mem)},
						sOp,
						alHead(uir),
						[]any{alSym("imm-i"), 1},
						[]any{alSym("imm-i"), alTail(mem)},
					},
					alTail(uir),
				)
			}
		}()
		zr := xaAirH2lWordValue(ty, alHead(mem), alHead(b8r), alTail(b8r))
		shr := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(zr)}, []any{alSym("imm-i"), 3}},
			alTail(zr),
		)
		return xaAirH2lEmitDst(
			dst,
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(shr)}},
			[]any{[]any{"tag0", true}},
			alTail(shr),
		)
	} else {
		src := xaAirH2lStSrc(st)
		brg := xaAirH2lFreshBlk(st)
		brt := xaAirH2lEnsureTypeTrapBlk("bounds", src, alTail(brg))
		st4 := xaAirH2lWordStrGuards(sOp, idxOp, knownStr, idxKnown, alHead(brg), src, alTail(brt))
		uir := xaAirH2lWordRawIdx(idxOp, isI64Idx, constK, st4)
		lr := xaAirH2lEmitFresh(
			"i64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "i64"}, sOp, []any{alSym("imm-i"), 6}},
			alTail(uir),
		)
		cr := xaAirH2lWordBoundsTr(
			alHead(uir),
			alHead(lr),
			span,
			((span == 1) && (!alTruthy(hasConstK))),
			alHead(brt),
			src,
			alTail(lr),
		)
		st5 := func() any {
			__th_1 := alTail(alTail(cr))
			__th_2 := xaAirH2lFinishLocalTrapBlk("bounds", alHead(brt), src, __th_1)
			return xaAirH2lWordGuardTrap(
				alAnd(knownStr, func() any { return idxKnown }),
				alHead(brg),
				sOp,
				idxOp,
				isI64Idx,
				rtn,
				src,
				__th_2,
			)
		}()
		st6 := xaAirH2lOpenBlk(
			alHead(cr),
			func() any { if (nth(1, cr) == nil) { return nil }; return []any{[]any{nth(1, cr), "i64", nil}} }(),
			nil,
			st5,
		)
		uiOp := func() any { if (nth(1, cr) == nil) { return alHead(uir) }; return []any{alSym("var"), nth(1, cr)} }()
		b8r := func() any {
			if alTruthy(hasConstK) {
				return xaAirH2lEmitFresh(
					alHead(mem),
					"l.load",
					[]any{[]any{alSym("imm-type"), alHead(mem)}, sOp, []any{alSym("imm-i"), (alTail(mem) + constK)}},
					st6,
				)
			} else {
				return xaAirH2lEmitFresh(
					alHead(mem),
					"l.loadx",
					[]any{
						[]any{alSym("imm-type"), alHead(mem)},
						sOp,
						uiOp,
						[]any{alSym("imm-i"), 1},
						[]any{alSym("imm-i"), alTail(mem)},
					},
					st6,
				)
			}
		}()
		zr := xaAirH2lWordValue(ty, alHead(mem), alHead(b8r), alTail(b8r))
		if (alTruthy(xaStrIn(ty, "i64s", "u64")) &&
			alTruthy(xaSbHasP(dst, xaAirH2lStElideu64(alTail(zr))))) {
			return xaWordU64PutMap(dst, alHead(zr), alEqual(ty, "i64s"), alTail(zr))
		} else {
			shr := xaAirH2lEmitFresh(
				"i64",
				"l.shl",
				[]any{[]any{alSym("var"), alHead(zr)}, []any{alSym("imm-i"), 3}},
				alTail(zr),
			)
			if alTruthy(xaStrIn(ty, "i64s", "u64")) {
				return xaAirH2lWordEmitWide(
					ty,
					alHead(zr),
					alHead(shr),
					sOp,
					idxOp,
					isI64Idx,
					rtn,
					dst,
					src,
					alTail(shr),
				)
			} else {
				return xaAirH2lEmitDst(
					dst,
					"val",
					"l.fix.word",
					[]any{[]any{alSym("var"), alHead(shr)}},
					[]any{[]any{"tag0", true}},
					alTail(shr),
				)
			}
		}
	}
}

// Tags the 64-bit word `raw` (tagged shift `sh`) into `dst` when it fits a fixnum (xa-air-h2l-word-fix-check); any
// other word joins from a cold `rtn` call on the original operands, which returns the exact BigInt.
func xaAirH2lWordEmitWide(ty any, raw any, sh any, sOp any, idxOp any, isI64Idx any, rtn any, dst any, src any, st any) any {
	brs := xaAirH2lFreshBlk(st)
	sblk := alHead(brs)
	brj := xaAirH2lFreshBlk(alTail(brs))
	jblk := alHead(brj)
	stf := xaAirH2lWordFixCheck(ty, raw, sh, sblk, src, alTail(brj))
	fwr := xaAirH2lEmitFreshAttrs(
		"val",
		"l.fix.word",
		[]any{[]any{alSym("var"), sh}},
		[]any{[]any{"tag0", true}},
		stf,
	)
	st7 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fwr)}, src), alTail(fwr))
	st8 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st7)
	boxr := func() any { if alTruthy(isI64Idx) { return xaAirH2lBoxI64Idx(idxOp, st8) }; return alCons(idxOp, st8) }()
	svr := xaAirH2lEmitFresh(
		"val",
		"call.rt",
		[]any{[]any{alSym("imm-sym"), rtn}, sOp, alHead(boxr)},
		alTail(boxr),
	)
	st9 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(svr)}, src), alTail(svr))
	return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st9)
}

// Check untagged `ui-op` (first byte, then a word's last) against length `n` into a fresh load block, else `tblk`;
// `rebase` re-enters a negative index plus `n` from a cold block. Returns `(load-blk index-param-or-nil . st)`.
func xaAirH2lWordBoundsTr(uiOp any, n any, span any, rebase any, tblk any, src any, st any) any {
	brl := xaAirH2lFreshBlk(st)
	pr := func() any { if alTruthy(rebase) { return xaAirH2lFreshVal(alTail(brl)) }; return alCons(nil, alTail(brl)) }()
	st1 := func() any {
		if (alTruthy(rebase) && (!(alEq(xaAirVOpTag(uiOp), alSym("var"))))) {
			ar := xaAirH2lEmitFresh("i64", "l.add", []any{[]any{alSym("var"), n}, uiOp}, alTail(pr))
			c2 := xaAirH2lEmitFresh(
				"b1",
				"l.ult",
				[]any{[]any{alSym("var"), alHead(ar)}, []any{alSym("var"), n}},
				alTail(ar),
			)
			return xaAirH2lCloseBlk(
				xaAirH2lBrTerm(alHead(c2), alHead(brl), []any{alHead(ar)}, tblk, nil, src),
				alTail(c2),
			)
		} else if alTruthy(rebase) {
			c1 := xaAirH2lEmitFresh("b1", "l.ult", []any{uiOp, []any{alSym("var"), n}}, alTail(pr))
			brn := xaAirH2lFreshBlk(alTail(c1))
			s0 := func() any {
				__th_1 := alTail(brn)
				__th_2 := xaAirH2lCloseBlk(
					xaAirH2lBrTerm(alHead(c1), alHead(brl), []any{xaAirVOpArg1(uiOp)}, alHead(brn), nil, src),
					__th_1,
				)
				return xaAirH2lOpenBlk(alHead(brn), nil, []any{"cold"}, __th_2)
			}()
			ar := xaAirH2lEmitFresh("i64", "l.add", []any{uiOp, []any{alSym("var"), n}}, s0)
			c2 := xaAirH2lEmitFresh(
				"b1",
				"l.ult",
				[]any{[]any{alSym("var"), alHead(ar)}, []any{alSym("var"), n}},
				alTail(ar),
			)
			return xaAirH2lCloseBlk(
				xaAirH2lBrTerm(alHead(c2), alHead(brl), []any{alHead(ar)}, tblk, nil, src),
				alTail(c2),
			)
		} else {
			c1 := xaAirH2lEmitFresh("b1", "l.ult", []any{uiOp, []any{alSym("var"), n}}, alTail(pr))
			more := xaAirH2lFreshBlk(alTail(c1))
			c2 := func() any {
				if (span == 1) {
					return alCons(alHead(c1), alTail(more))
				} else {
					s0 := func() any {
						__th_1 := alTail(more)
						__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(c1), alHead(more), nil, tblk, nil, src), __th_1)
						return xaAirH2lOpenBlk(alHead(more), nil, nil, __th_2)
					}()
					last := xaAirH2lEmitFresh("i64", "l.add", []any{uiOp, []any{alSym("imm-i"), alWrap((span - 1))}}, s0)
					return xaAirH2lEmitFresh(
						"b1",
						"l.ult",
						[]any{[]any{alSym("var"), alHead(last)}, []any{alSym("var"), n}},
						alTail(last),
					)
				}
			}()
			return xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(c2), alHead(brl), nil, tblk, nil, src), alTail(c2))
		}
	}()
	return alCons(alHead(brl), alCons(alHead(pr), st1))
}

// Unless `skip`, emit the cold block `gblk` of a failed string or index guard: `rtn` on the original operands (a raw
// i64 index boxed, saturating) raises the exact error.
func xaAirH2lWordGuardTrap(skip any, gblk any, sOp any, idxOp any, isI64Idx any, rtn any, src any, st any) any {
	if alTruthy(skip) {
		return st
	} else {
		st1 := xaAirH2lOpenBlk(gblk, nil, []any{"cold"}, st)
		boxr := func() any { if alTruthy(isI64Idx) { return xaAirH2lBoxI64Idx(idxOp, st1) }; return alCons(idxOp, st1) }()
		return xaAirH2lCloseTrapCall(rtn, sOp, alHead(boxr), src, alTail(boxr))
	}
}

// Raw string index operand of a checked read: the constant offset, the raw i64 index, or the untagged fixnum
// index, as `(operand . state)`.
func xaAirH2lWordRawIdx(idxOp any, isI64Idx any, constK any, st any) any {
	if (!(constK == nil)) {
		return alCons([]any{alSym("imm-i"), constK}, st)
	} else if alTruthy(isI64Idx) {
		return alCons(idxOp, st)
	} else {
		wir := xaAirH2lEmitFresh("i64", "l.val.bits", []any{idxOp}, st)
		sr := xaAirH2lEmitFresh(
			"i64",
			"l.sar",
			[]any{[]any{alSym("var"), alHead(wir)}, []any{alSym("imm-i"), 3}},
			alTail(wir),
		)
		return alCons([]any{alSym("var"), alHead(sr)}, alTail(sr))
	}
}

// Unsigned bounds check of a span-byte string read at raw index ui-op against the length at +6: the first byte,
// then (span > 1) the last one, since adding span - 1 to an index below the length cannot wrap. Returns the state
// opened in `fblk`, where both held; a failure branches to `sblk`.
func xaAirH2lWordBounds(sOp any, uiOp any, span any, fblk any, sblk any, src any, st any) any {
	lr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, sOp, []any{alSym("imm-i"), 6}},
		st,
	)
	bndr := func() any {
		if (span == 1) {
			return xaAirH2lEmitFresh("b1", "l.ult", []any{uiOp, []any{alSym("var"), alHead(lr)}}, alTail(lr))
		} else {
			first := xaAirH2lEmitFresh("b1", "l.ult", []any{uiOp, []any{alSym("var"), alHead(lr)}}, alTail(lr))
			more := xaAirH2lFreshBlk(alTail(first))
			sb := func() any {
				__th_1 := alTail(more)
				__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(first), alHead(more), nil, sblk, nil, src), __th_1)
				return xaAirH2lOpenBlk(alHead(more), nil, nil, __th_2)
			}()
			last := xaAirH2lEmitFresh("i64", "l.add", []any{uiOp, []any{alSym("imm-i"), alWrap((span - 1))}}, sb)
			return xaAirH2lEmitFresh(
				"b1",
				"l.ult",
				[]any{[]any{alSym("var"), alHead(last)}, []any{alSym("var"), alHead(lr)}},
				alTail(last),
			)
		}
	}()
	__th_1 := alTail(bndr)
	__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(bndr), fblk, nil, sblk, nil, src), __th_1)
	return xaAirH2lOpenBlk(fblk, nil, nil, __th_2)
}

// Selects the float string load `call.rt` sites lowered inline by xa-air-h2l-word-emit-f64 (two tagged arguments);
// the H-to-L box-elision scan uses the same test, since every such site joins an unboxed f64.
func xaAirH2lWordF64P(cname any, args any, valtbl any) any {
	return alAnd(
		xaWordRtF64P(cname),
		func() any {
			return ((xaListLen(args) == 3) &&
				alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
				alEqual(xaAirVOpType(nth(2, args), valtbl), "val"))
		},
	)
}

// Load the float at raw index ui-op (constant offset ck when known) as `(f64-var . state)`: one unaligned f64 load,
// an f32 load widened by `l.cvt.f64.f32` (exact), or a byte-swapped i64 bitcast to f64 for the big-endian load.
func xaAirH2lWordF64Load(cname any, sOp any, uiOp any, ck any, st any) any {
	mty := func() any {
		if alEqual(cname, "rt_b_bytes_f64_at") {
			return "f64"
		} else if alEqual(cname, "rt_b_bytes_f32_at") {
			return "f32"
		} else {
			return "i64"
		}
	}()
	lr := func() any {
		if (ck == nil) {
			return xaAirH2lEmitFresh(
				mty,
				"l.loadx",
				[]any{
					[]any{alSym("imm-type"), mty},
					sOp,
					uiOp,
					[]any{alSym("imm-i"), 1},
					[]any{alSym("imm-i"), 14},
				},
				st,
			)
		} else {
			return xaAirH2lEmitFresh(
				mty,
				"l.load",
				[]any{[]any{alSym("imm-type"), mty}, sOp, []any{alSym("imm-i"), (14 + ck)}},
				st,
			)
		}
	}()
	if alEqual(mty, "f64") {
		return lr
	} else if alEqual(mty, "f32") {
		return xaAirH2lEmitFresh("f64", "l.cvt.f64.f32", []any{[]any{alSym("var"), alHead(lr)}}, alTail(lr))
	} else {
		sw := xaAirH2lEmitFresh("i64", "l.bswap", []any{[]any{alSym("var"), alHead(lr)}}, alTail(lr))
		return xaAirH2lEmitFresh(
			"f64",
			"l.bitcast",
			[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("var"), alHead(sw)}},
			alTail(sw),
		)
	}
}

// Lowers a float string load inline: string tag and fixnum index guards (each skipped when proven), the unsigned
// bounds check, one load converted to an unboxed f64 and its box, which an f64 consumer elides. A failed check
// calls the runtime routine (cold) for the error, whose boxed result the join unboxes.
func xaAirH2lWordEmitF64(cname any, args any, origArgs any, ak1 any, ak2 any, kmap any, valtbl any, blocks any, dst any, facts any, attrs any, st any) any {
	sOp := nth(1, args)
	idxOp := nth(2, args)
	ck := xaAirH2lConstNonnegIdx(idxOp, nil, xaAirH2lConstFixnum(idxOp, valtbl, blocks), 268435450)
	kf := alOr(
		(!(ck == nil)),
		func() any {
			return alOr(
				alEqual(ak2, "fix"),
				func() any {
					return alOr(
						xaAirH2lOpIsKindP(idxOp, kmap, "fix"),
						func() any {
							return xaAirH2lOpKnownFixP(idxOp, valtbl, blocks)
						},
					)
				},
			)
		},
	)
	src := xaAirH2lStSrc(st)
	brf := xaAirH2lFreshBlk(st)
	brs := xaAirH2lFreshBlk(alTail(brf))
	sblk := alHead(brs)
	brj := xaAirH2lFreshBlk(alTail(brs))
	jblk := alHead(brj)
	st4 := xaAirH2lWordStrGuards(
		sOp,
		idxOp,
		xaAirH2lArgKindP(1, ak1, origArgs, args, kmap, "string"),
		kf,
		sblk,
		src,
		alTail(brj),
	)
	uir := xaAirH2lWordRawIdx(idxOp, nil, ck, st4)
	st6 := xaAirH2lWordBounds(
		sOp,
		alHead(uir),
		func() any { if alEqual(cname, "rt_b_bytes_f32_at") { return 4 }; return 8 }(),
		alHead(brf),
		sblk,
		src,
		alTail(uir),
	)
	fr := xaAirH2lWordF64Load(cname, sOp, alHead(uir), ck, st6)
	st7 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fr)}, src), alTail(fr))
	st8 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st7)
	svr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), cname}, sOp, idxOp}, st8)
	uvr := xaAirH2lEmitFresh(
		"f64",
		"call.rt",
		[]any{[]any{alSym("imm-sym"), "rt_f64_unbox"}, []any{alSym("var"), alHead(svr)}},
		alTail(svr),
	)
	st9 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(uvr)}, src), alTail(uvr))
	fvr := xaAirH2lFreshVal(st9)
	st10 := xaAirH2lOpenBlk(jblk, []any{[]any{alHead(fvr), "f64", nil}}, nil, alTail(fvr))
	return alTail(xaAirH2lBoxF64To(alHead(fvr), dst, facts, attrs, st10))
}

// Selects the `rt_b_f64_to_bits` sites lowered inline (one tagged argument and a destination). The H-to-L
// box-elision scan applies the same test, since such a site reads its operand from `f64-unbox-map` when the
// producer's box was elided.
func xaAirH2lWordF2bP(cname any, args any, valtbl any, dst any) any {
	return (alEqual(cname, "rt_b_f64_to_bits") &&
		(xaListLen(args) == 2) &&
		(!(dst == nil)) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val"))
}

// Lowers `(f64->bits x)` inline: the unboxed f64 (an elided box's value, a proven f64's payload or a checked box),
// its raw bits by `l.bitcast`, tagged in place when the top four bits are clear. Anything but an f64 (the runtime
// raises) and a pattern from 2^60 up (the runtime returns the exact BigInt) join from a cold `rt_b_f64_to_bits`
// call, which re-boxes an elided operand.
func xaAirH2lWordEmitF2b(xOp any, kf any, dst any, st any) any {
	if (alTruthy(kf) && alTruthy(xaSbHasP(dst, xaAirH2lStElideu64(st)))) {
		fr := xaAirH2lUnboxF64Chk(xOp, true, nil, xaAirH2lStSrc(st), st)
		br := xaAirH2lEmitFresh(
			"i64",
			"l.bitcast",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(fr)}},
			alTail(fr),
		)
		return xaWordU64PutMap(dst, alHead(br), nil, alTail(br))
	} else {
		uv := xaAirH2lLookupUnboxedF64(xOp, st)
		src := xaAirH2lStSrc(st)
		brs := xaAirH2lFreshBlk(st)
		sblk := alHead(brs)
		brj := xaAirH2lFreshBlk(alTail(brs))
		jblk := alHead(brj)
		fr := xaAirH2lUnboxF64Chk(xOp, kf, sblk, src, alTail(brj))
		br := xaAirH2lEmitFresh(
			"i64",
			"l.bitcast",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(fr)}},
			alTail(fr),
		)
		st1 := xaAirH2lWordFixCheck("u64", alHead(br), nil, sblk, src, alTail(br))
		shr := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(br)}, []any{alSym("imm-i"), 3}},
			st1,
		)
		fwr := xaAirH2lEmitFreshAttrs(
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(shr)}},
			[]any{[]any{"tag0", true}},
			alTail(shr),
		)
		st2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fwr)}, src), alTail(fwr))
		st3 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st2)
		ar := func() any {
			if (uv == nil) {
				return alCons(xOp, st3)
			} else {
				bx := xaAirH2lBoxF64To(uv, nil, nil, nil, st3)
				return alCons([]any{alSym("var"), alHead(bx)}, alTail(bx))
			}
		}()
		cr := xaAirH2lEmitFresh(
			"val",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_b_f64_to_bits"}, alHead(ar)},
			alTail(ar),
		)
		st4 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(cr)}, src), alTail(cr))
		return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st4)
	}
}

// Selects the `rt_b_bits_to_f64` sites lowered inline (one tagged argument). The H-to-L box-elision scan uses the
// same test, since every such site joins an unboxed f64 under its (elidable) box.
func xaAirH2lWordB2fP(cname any, args any, valtbl any) any {
	return (alEqual(cname, "rt_b_bits_to_f64") &&
		(xaListLen(args) == 2) &&
		alEqual(xaAirVOpType(nth(1, args), valtbl), "val"))
}

// The BigInt half of the inline `bits->f64`, from its own block: a two-limb BigInt with a non-negative sign (the
// canonical form of every pattern from 2^60 up) is the pattern itself, one 64-bit load of its limbs; any other value
// branches to `sblk`. Returns `(f64-var . state)`.
func xaAirH2lWordB2fBig(xOp any, w any, sblk any, src any, st any) any {
	tg := xaAirH2lEmitFresh("i64", "l.and", []any{[]any{alSym("var"), w}, []any{alSym("imm-i"), 7}}, st)
	st1 := xaAirH2lWordGuard(
		"l.eq",
		[]any{[]any{alSym("var"), alHead(tg)}, []any{alSym("imm-i"), 6}},
		sblk,
		src,
		alTail(tg),
	)
	nl := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, xOp, []any{alSym("imm-i"), 10}},
		st1,
	)
	st2 := xaAirH2lWordGuard(
		"l.eq",
		[]any{[]any{alSym("var"), alHead(nl)}, []any{alSym("imm-i"), 2}},
		sblk,
		src,
		alTail(nl),
	)
	sg := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, xOp, []any{alSym("imm-i"), 2}},
		st2,
	)
	sh := xaAirH2lEmitFresh(
		"i64",
		"l.shr",
		[]any{[]any{alSym("var"), alHead(sg)}, []any{alSym("imm-i"), 63}},
		alTail(sg),
	)
	st3 := xaAirH2lWordGuard(
		"l.eq",
		[]any{[]any{alSym("var"), alHead(sh)}, []any{alSym("imm-i"), 0}},
		sblk,
		src,
		alTail(sh),
	)
	lr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, xOp, []any{alSym("imm-i"), 18}},
		st3,
	)
	return xaAirH2lEmitFresh(
		"f64",
		"l.bitcast",
		[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("var"), alHead(lr)}},
		alTail(lr),
	)
}

// Lowers `(bits->f64 u)` inline: a non-negative fixnum (one test of its tag and sign bits; the sign alone when `kf`
// proves a fixnum) untags to the pattern, a canonical BigInt (xa-air-h2l-word-b2f-big) loads it, and either bitcasts
// to the unboxed f64 its box wraps (elided for an f64 consumer). A negative, oversized or non-integer value joins from
// the cold `rt_b_bits_to_f64` call, which owns the exact range check and the errors.
func xaAirH2lWordEmitB2f(xOp any, kf any, dst any, facts any, attrs any, st any) any {
	u64v := xaWordU64LookupCanon(xOp, st)
	if (!(u64v == nil)) {
		fr := xaAirH2lEmitFresh(
			"f64",
			"l.bitcast",
			[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("var"), u64v}},
			st,
		)
		return alTail(xaAirH2lBoxF64To(alHead(fr), dst, facts, attrs, alTail(fr)))
	} else {
		src := xaAirH2lStSrc(st)
		brs := xaAirH2lFreshBlk(st)
		sblk := alHead(brs)
		brb := func() any { if alTruthy(kf) { return alCons(sblk, alTail(brs)) }; return xaAirH2lFreshBlk(alTail(brs)) }()
		bblk := alHead(brb)
		brj := xaAirH2lFreshBlk(alTail(brb))
		jblk := alHead(brj)
		wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{xOp}, alTail(brj))
		sg := xaAirH2lEmitFresh(
			"i64",
			"l.shr",
			[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 63}},
			alTail(wr),
		)
		tr := func() any {
			if alTruthy(kf) {
				return alCons(alHead(sg), alTail(sg))
			} else {
				tg := xaAirH2lEmitFresh(
					"i64",
					"l.and",
					[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
					alTail(sg),
				)
				return xaAirH2lEmitFresh(
					"i64",
					"l.or",
					[]any{[]any{alSym("var"), alHead(tg)}, []any{alSym("var"), alHead(sg)}},
					alTail(tg),
				)
			}
		}()
		st1 := xaAirH2lWordGuard(
			"l.eq",
			[]any{[]any{alSym("var"), alHead(tr)}, []any{alSym("imm-i"), 0}},
			bblk,
			src,
			alTail(tr),
		)
		rr := xaAirH2lEmitFresh(
			"i64",
			"l.sar",
			[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 3}},
			st1,
		)
		fr := xaAirH2lEmitFresh(
			"f64",
			"l.bitcast",
			[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("var"), alHead(rr)}},
			alTail(rr),
		)
		st2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fr)}, src), alTail(fr))
		st3 := func() any {
			if alTruthy(kf) {
				return st2
			} else {
				gr := xaAirH2lWordB2fBig(xOp, alHead(wr), sblk, src, xaAirH2lOpenBlk(bblk, nil, nil, st2))
				return xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(gr)}, src), alTail(gr))
			}
		}()
		st4 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st3)
		svr := xaAirH2lEmitFresh(
			"val",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_b_bits_to_f64"}, xOp},
			st4,
		)
		uvr := xaAirH2lEmitFresh(
			"f64",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_f64_unbox"}, []any{alSym("var"), alHead(svr)}},
			alTail(svr),
		)
		st5 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(uvr)}, src), alTail(uvr))
		fvr := xaAirH2lFreshVal(st5)
		st6 := xaAirH2lOpenBlk(jblk, []any{[]any{alHead(fvr), "f64", nil}}, nil, alTail(fvr))
		return alTail(xaAirH2lBoxF64To(alHead(fvr), dst, facts, attrs, st6))
	}
}

// Selects the `rt_b_i64_{popcnt,ctz,clz}` sites lowered inline (one tagged argument and a destination).
func xaAirH2lWordBitopP(cname any, args any, valtbl any, dst any) any {
	return alAnd(
		xaWordRtBitopP(cname),
		func() any {
			return ((xaListLen(args) == 2) &&
				(!(dst == nil)) &&
				alEqual(xaAirVOpType(nth(1, args), valtbl), "val"))
		},
	)
}

// Lowers `(i64-popcnt x)` / `(i64-ctz x)` / `(i64-clz x)` inline to native `l.popcnt`/`l.ctz`/`l.clz`.
// Proven fixnums emit zero branches and zero calls; unproven values guard tag 0 and delegate BigInt/errors cold.
func xaAirH2lWordEmitBitop(cname any, xOp any, kf any, dst any, st any) any {
	lop := xaWordBitopLop(cname)
	u64v := xaWordU64Lookup(xOp, st)
	if (!(u64v == nil)) {
		br := xaAirH2lEmitFresh("i64", lop, []any{[]any{alSym("var"), u64v}}, st)
		sr := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(br)}, []any{alSym("imm-i"), 3}},
			alTail(br),
		)
		return xaAirH2lEmitDst(
			dst,
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(sr)}},
			[]any{[]any{"tag0", true}},
			alTail(sr),
		)
	} else if alTruthy(kf) {
		wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{xOp}, st)
		ur := xaAirH2lEmitFresh(
			"i64",
			"l.sar",
			[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 3}},
			alTail(wr),
		)
		br := xaAirH2lEmitFresh("i64", lop, []any{[]any{alSym("var"), alHead(ur)}}, alTail(ur))
		sr := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(br)}, []any{alSym("imm-i"), 3}},
			alTail(br),
		)
		return xaAirH2lEmitDst(
			dst,
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(sr)}},
			[]any{[]any{"tag0", true}},
			alTail(sr),
		)
	} else {
		src := xaAirH2lStSrc(st)
		brs := xaAirH2lFreshBlk(st)
		sblk := alHead(brs)
		brj := xaAirH2lFreshBlk(alTail(brs))
		jblk := alHead(brj)
		wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{xOp}, alTail(brj))
		tg := xaAirH2lEmitFresh(
			"i64",
			"l.and",
			[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
			alTail(wr),
		)
		st1 := xaAirH2lWordGuard(
			"l.eq",
			[]any{[]any{alSym("var"), alHead(tg)}, []any{alSym("imm-i"), 0}},
			sblk,
			src,
			alTail(tg),
		)
		ur := xaAirH2lEmitFresh(
			"i64",
			"l.sar",
			[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 3}},
			st1,
		)
		br := xaAirH2lEmitFresh("i64", lop, []any{[]any{alSym("var"), alHead(ur)}}, alTail(ur))
		sr := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(br)}, []any{alSym("imm-i"), 3}},
			alTail(br),
		)
		fwr := xaAirH2lEmitFreshAttrs(
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(sr)}},
			[]any{[]any{"tag0", true}},
			alTail(sr),
		)
		st2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(fwr)}, src), alTail(fwr))
		st3 := xaAirH2lOpenBlk(sblk, nil, []any{"cold"}, st2)
		cr := xaAirH2lEmitFresh("val", "call.rt", []any{[]any{alSym("imm-sym"), cname}, xOp}, st3)
		st4 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, []any{alHead(cr)}, src), alTail(cr))
		return xaAirH2lOpenBlk(jblk, []any{[]any{dst, "val", nil}}, nil, st4)
	}
}

// Emit exact little-endian load of `width` (2, 4, or 7) bytes from u8-vec `v-op` at raw index `ui-op` or constant
// `const-k`; width 7 composes i32 + i16 + i8 so byte `off + 7` is never read. Returns `(i64-var . state)`.
func xaAirH2lWordU8loadRaw(vOp any, uiOp any, constK any, width any, st any) any {
	hasCk := (!(constK == nil))
	if (width == 2) {
		lr := func() any {
			if alTruthy(hasCk) {
				return xaAirH2lEmitFresh(
					"i16",
					"l.load",
					[]any{[]any{alSym("imm-type"), "i16"}, vOp, []any{alSym("imm-i"), (11 + constK)}},
					st,
				)
			} else {
				return xaAirH2lEmitFresh(
					"i16",
					"l.loadx",
					[]any{
						[]any{alSym("imm-type"), "i16"},
						vOp,
						uiOp,
						[]any{alSym("imm-i"), 1},
						[]any{alSym("imm-i"), 11},
					},
					st,
				)
			}
		}()
		return xaAirH2lEmitFresh(
			"i64",
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(lr)}},
			alTail(lr),
		)
	} else if (width == 4) {
		lr := func() any {
			if alTruthy(hasCk) {
				return xaAirH2lEmitFresh(
					"i32",
					"l.load",
					[]any{[]any{alSym("imm-type"), "i32"}, vOp, []any{alSym("imm-i"), (11 + constK)}},
					st,
				)
			} else {
				return xaAirH2lEmitFresh(
					"i32",
					"l.loadx",
					[]any{
						[]any{alSym("imm-type"), "i32"},
						vOp,
						uiOp,
						[]any{alSym("imm-i"), 1},
						[]any{alSym("imm-i"), 11},
					},
					st,
				)
			}
		}()
		return xaAirH2lEmitFresh(
			"i64",
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(lr)}},
			alTail(lr),
		)
	} else {
		l0 := func() any {
			if alTruthy(hasCk) {
				return xaAirH2lEmitFresh(
					"i32",
					"l.load",
					[]any{[]any{alSym("imm-type"), "i32"}, vOp, []any{alSym("imm-i"), (11 + constK)}},
					st,
				)
			} else {
				return xaAirH2lEmitFresh(
					"i32",
					"l.loadx",
					[]any{
						[]any{alSym("imm-type"), "i32"},
						vOp,
						uiOp,
						[]any{alSym("imm-i"), 1},
						[]any{alSym("imm-i"), 11},
					},
					st,
				)
			}
		}()
		z0 := xaAirH2lEmitFresh(
			"i64",
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(l0)}},
			alTail(l0),
		)
		l1 := func() any {
			if alTruthy(hasCk) {
				return xaAirH2lEmitFresh(
					"i16",
					"l.load",
					[]any{[]any{alSym("imm-type"), "i16"}, vOp, []any{alSym("imm-i"), (15 + constK)}},
					alTail(z0),
				)
			} else {
				return xaAirH2lEmitFresh(
					"i16",
					"l.loadx",
					[]any{
						[]any{alSym("imm-type"), "i16"},
						vOp,
						uiOp,
						[]any{alSym("imm-i"), 1},
						[]any{alSym("imm-i"), 15},
					},
					alTail(z0),
				)
			}
		}()
		z1 := xaAirH2lEmitFresh(
			"i64",
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(l1)}},
			alTail(l1),
		)
		s1 := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(z1)}, []any{alSym("imm-i"), 32}},
			alTail(z1),
		)
		o1 := xaAirH2lEmitFresh(
			"i64",
			"l.or",
			[]any{[]any{alSym("var"), alHead(z0)}, []any{alSym("var"), alHead(s1)}},
			alTail(s1),
		)
		l2 := func() any {
			if alTruthy(hasCk) {
				return xaAirH2lEmitFresh(
					"i8",
					"l.load",
					[]any{[]any{alSym("imm-type"), "i8"}, vOp, []any{alSym("imm-i"), (17 + constK)}},
					alTail(o1),
				)
			} else {
				return xaAirH2lEmitFresh(
					"i8",
					"l.loadx",
					[]any{
						[]any{alSym("imm-type"), "i8"},
						vOp,
						uiOp,
						[]any{alSym("imm-i"), 1},
						[]any{alSym("imm-i"), 17},
					},
					alTail(o1),
				)
			}
		}()
		z2 := xaAirH2lEmitFresh(
			"i64",
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(l2)}},
			alTail(l2),
		)
		s2 := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(z2)}, []any{alSym("imm-i"), 48}},
			alTail(z2),
		)
		return xaAirH2lEmitFresh(
			"i64",
			"l.or",
			[]any{[]any{alSym("var"), alHead(o1)}, []any{alSym("var"), alHead(s2)}},
			alTail(s2),
		)
	}
}

// Checked inline u8-vec little-endian word read (`u8-vec-u{16,32,56}-at`) into fixnum `dst`: bad offsets hit the
// shared `bounds` trap and wrong receivers delegate cold to `rtn`, keeping zero calls and zero joins on the hot path.
func xaAirH2lWordEmitU8load(vOp any, idxOp any, knownV any, knownFix any, constK any, width any, rtn any, dst any, st any) any {
	src := xaAirH2lStSrc(st)
	hasCk := (!(constK == nil))
	brg := func() any { if alTruthy(knownV) { return alCons(nil, st) }; return xaAirH2lFreshBlk(st) }()
	brt := xaAirH2lEnsureTypeTrapBlk("bounds", src, alTail(brg))
	tblk := alHead(brt)
	st1 := func() any { if alTruthy(knownV) { return alTail(brt) }; return xaAirH2lEmitSubtagGuard(vOp, 248, alHead(brg), src, alTail(brt)) }()
	st2 := func() any { if (alTruthy(hasCk) || alTruthy(knownFix)) { return st1 }; return xaAirH2lEmitFixGuard(idxOp, tblk, src, st1) }()
	uir := xaAirH2lWordRawIdx(idxOp, nil, constK, st2)
	lr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, vOp, []any{alSym("imm-i"), 3}},
		alTail(uir),
	)
	cr := func() any {
		if alTruthy(hasCk) {
			c1 := xaAirH2lEmitFresh(
				"b1",
				"l.ult",
				[]any{[]any{alSym("imm-i"), (constK + (width - 1))}, []any{alSym("var"), alHead(lr)}},
				alTail(lr),
			)
			brl := xaAirH2lFreshBlk(alTail(c1))
			return alCons(alHead(brl), alCons(nil, xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(c1), alHead(brl), nil, tblk, nil, src), alTail(brl))))
		} else {
			return xaAirH2lWordBoundsTr(alHead(uir), alHead(lr), width, nil, tblk, src, alTail(lr))
		}
	}()
	st5 := xaAirH2lFinishLocalTrapBlk("bounds", tblk, src, alTail(alTail(cr)))
	st6 := func() any {
		if alTruthy(knownV) {
			return st5
		} else {
			return xaAirH2lCloseTrapCall(
				rtn,
				vOp,
				idxOp,
				src,
				xaAirH2lOpenBlk(alHead(brg), nil, []any{"cold"}, st5),
			)
		}
	}()
	st7 := xaAirH2lOpenBlk(alHead(cr), nil, nil, st6)
	zr := xaAirH2lWordU8loadRaw(vOp, alHead(uir), constK, width, st7)
	shr := xaAirH2lEmitFresh(
		"i64",
		"l.shl",
		[]any{[]any{alSym("var"), alHead(zr)}, []any{alSym("imm-i"), 3}},
		alTail(zr),
	)
	return xaAirH2lEmitDst(
		dst,
		"val",
		"l.fix.word",
		[]any{[]any{alSym("var"), alHead(shr)}},
		[]any{[]any{"tag0", true}},
		alTail(shr),
	)
}

// Emit exact little-endian store of the low `width` (2, 4, or 7) bytes of `raw-op` into u8-vec `v-op` at raw index
// `ui-op` or constant `const-k`; width 7 uses exact 4+2+1 stores so byte `off + 7` is never touched.
func xaAirH2lWordU8setStore(vOp any, uiOp any, constK any, rawOp any, width any, st any) any {
	hasCk := (!(constK == nil))
	if (width == 2) {
		t16 := xaAirH2lEmitFresh("i16", "l.trunc", []any{[]any{alSym("imm-type"), "i16"}, rawOp}, st)
		if alTruthy(hasCk) {
			return xaAirH2lEmitFacts(
				nil,
				"l.store",
				[]any{
					[]any{alSym("imm-type"), "i16"},
					vOp,
					[]any{alSym("imm-i"), (11 + constK)},
					[]any{alSym("var"), alHead(t16)},
				},
				nil,
				nil,
				alTail(t16),
			)
		} else {
			return xaAirH2lEmitFacts(
				nil,
				"l.storex",
				[]any{
					[]any{alSym("imm-type"), "i16"},
					vOp,
					uiOp,
					[]any{alSym("imm-i"), 1},
					[]any{alSym("imm-i"), 11},
					[]any{alSym("var"), alHead(t16)},
				},
				nil,
				nil,
				alTail(t16),
			)
		}
	} else if (width == 4) {
		t32 := xaAirH2lEmitFresh("i32", "l.trunc", []any{[]any{alSym("imm-type"), "i32"}, rawOp}, st)
		if alTruthy(hasCk) {
			return xaAirH2lEmitFacts(
				nil,
				"l.store",
				[]any{
					[]any{alSym("imm-type"), "i32"},
					vOp,
					[]any{alSym("imm-i"), (11 + constK)},
					[]any{alSym("var"), alHead(t32)},
				},
				nil,
				nil,
				alTail(t32),
			)
		} else {
			return xaAirH2lEmitFacts(
				nil,
				"l.storex",
				[]any{
					[]any{alSym("imm-type"), "i32"},
					vOp,
					uiOp,
					[]any{alSym("imm-i"), 1},
					[]any{alSym("imm-i"), 11},
					[]any{alSym("var"), alHead(t32)},
				},
				nil,
				nil,
				alTail(t32),
			)
		}
	} else {
		t32 := xaAirH2lEmitFresh("i32", "l.trunc", []any{[]any{alSym("imm-type"), "i32"}, rawOp}, st)
		s1 := func() any {
			if alTruthy(hasCk) {
				return xaAirH2lEmitFacts(
					nil,
					"l.store",
					[]any{
						[]any{alSym("imm-type"), "i32"},
						vOp,
						[]any{alSym("imm-i"), (11 + constK)},
						[]any{alSym("var"), alHead(t32)},
					},
					nil,
					nil,
					alTail(t32),
				)
			} else {
				return xaAirH2lEmitFacts(
					nil,
					"l.storex",
					[]any{
						[]any{alSym("imm-type"), "i32"},
						vOp,
						uiOp,
						[]any{alSym("imm-i"), 1},
						[]any{alSym("imm-i"), 11},
						[]any{alSym("var"), alHead(t32)},
					},
					nil,
					nil,
					alTail(t32),
				)
			}
		}()
		r32 := xaAirH2lEmitFresh("i64", "l.shr", []any{rawOp, []any{alSym("imm-i"), 32}}, s1)
		t16 := xaAirH2lEmitFresh(
			"i16",
			"l.trunc",
			[]any{[]any{alSym("imm-type"), "i16"}, []any{alSym("var"), alHead(r32)}},
			alTail(r32),
		)
		s2 := func() any {
			if alTruthy(hasCk) {
				return xaAirH2lEmitFacts(
					nil,
					"l.store",
					[]any{
						[]any{alSym("imm-type"), "i16"},
						vOp,
						[]any{alSym("imm-i"), (15 + constK)},
						[]any{alSym("var"), alHead(t16)},
					},
					nil,
					nil,
					alTail(t16),
				)
			} else {
				return xaAirH2lEmitFacts(
					nil,
					"l.storex",
					[]any{
						[]any{alSym("imm-type"), "i16"},
						vOp,
						uiOp,
						[]any{alSym("imm-i"), 1},
						[]any{alSym("imm-i"), 15},
						[]any{alSym("var"), alHead(t16)},
					},
					nil,
					nil,
					alTail(t16),
				)
			}
		}()
		r48 := xaAirH2lEmitFresh("i64", "l.shr", []any{rawOp, []any{alSym("imm-i"), 48}}, s2)
		t8 := xaAirH2lEmitFresh(
			"i8",
			"l.trunc",
			[]any{[]any{alSym("imm-type"), "i8"}, []any{alSym("var"), alHead(r48)}},
			alTail(r48),
		)
		if alTruthy(hasCk) {
			return xaAirH2lEmitFacts(
				nil,
				"l.store",
				[]any{
					[]any{alSym("imm-type"), "i8"},
					vOp,
					[]any{alSym("imm-i"), (17 + constK)},
					[]any{alSym("var"), alHead(t8)},
				},
				nil,
				nil,
				alTail(t8),
			)
		} else {
			return xaAirH2lEmitFacts(
				nil,
				"l.storex",
				[]any{
					[]any{alSym("imm-type"), "i8"},
					vOp,
					uiOp,
					[]any{alSym("imm-i"), 1},
					[]any{alSym("imm-i"), 17},
					[]any{alSym("var"), alHead(t8)},
				},
				nil,
				nil,
				alTail(t8),
			)
		}
	}
}

// Inline affine FBIP u8-vec word store (`rt_fbip_u8_vec_set_u{16,32,56}`), structured for `xa-air-opt-pwf` writable-flag
// threading: checks sandbox != 2, subtag 248 (when unproven), `rt_w1d_vec_writable`, overflow-safe bounds, and fixnum
// value BEFORE any byte store; non-writable, sandboxed, or invalid calls delegate cold to the runtime entry.
func xaAirH2lWordEmitU8set(width any, args any, knownV any, knownI any, knownX any, constK any, dst any, st any) any {
	v := nth(1, args)
	idx := nth(2, args)
	x := nth(3, args)
	hasCk := (!(constK == nil))
	src := xaAirH2lStSrc(st)
	slow := xaAirH2lFreshBlk(st)
	fail := alHead(slow)
	join := xaAirH2lFreshBlk(alTail(slow))
	sbm := xaAirH2lEmitFresh(
		"i64",
		"l.tc.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "sandbox"}},
		alTail(join),
	)
	s0 := xaAirH2lWordGuard(
		"l.ne",
		[]any{[]any{alSym("var"), alHead(sbm)}, []any{alSym("imm-i"), 2}},
		fail,
		src,
		alTail(sbm),
	)
	s1 := func() any { if alTruthy(knownV) { return s0 }; return xaAirH2lEmitSubtagGuard(v, 248, fail, src, s0) }()
	s3 := xaAirH2lWordOwnerGuard(v, fail, src, s1)
	s4 := func() any { if (alTruthy(hasCk) || alTruthy(knownI)) { return s3 }; return xaAirH2lEmitFixGuard(idx, fail, src, s3) }()
	lenr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, v, []any{alSym("imm-i"), 3}},
		s4,
	)
	br := func() any {
		if alTruthy(hasCk) {
			return alCons(nil, xaAirH2lWordGuard(
				"l.ult",
				[]any{[]any{alSym("imm-i"), (constK + (width - 1))}, []any{alSym("var"), alHead(lenr)}},
				fail,
				src,
				alTail(lenr),
			))
		} else {
			iw := xaAirH2lEmitFresh("i64", "l.val.bits", []any{idx}, alTail(lenr))
			ui := xaAirH2lEmitFresh(
				"i64",
				"l.sar",
				[]any{[]any{alSym("var"), alHead(iw)}, []any{alSym("imm-i"), 3}},
				alTail(iw),
			)
			sb1 := xaAirH2lWordGuard(
				"l.ule",
				[]any{[]any{alSym("imm-i"), (width - 1)}, []any{alSym("var"), alHead(lenr)}},
				fail,
				src,
				alTail(ui),
			)
			lim := xaAirH2lEmitFresh(
				"i64",
				"l.sub",
				[]any{[]any{alSym("var"), alHead(lenr)}, []any{alSym("imm-i"), (width - 1)}},
				sb1,
			)
			return alCons([]any{alSym("var"), alHead(ui)}, xaAirH2lWordGuard(
				"l.ult",
				[]any{[]any{alSym("var"), alHead(ui)}, []any{alSym("var"), alHead(lim)}},
				fail,
				src,
				alTail(lim),
			))
		}
	}()
	s6 := func() any { if alTruthy(knownX) { return alTail(br) }; return xaAirH2lEmitFixGuard(x, fail, src, alTail(br)) }()
	xw := xaAirH2lEmitFresh("i64", "l.val.bits", []any{x}, s6)
	raw := xaAirH2lEmitFresh(
		"i64",
		"l.sar",
		[]any{[]any{alSym("var"), alHead(xw)}, []any{alSym("imm-i"), 3}},
		alTail(xw),
	)
	s7 := xaAirH2lWordU8setStore(
		v,
		alHead(br),
		constK,
		[]any{alSym("var"), alHead(raw)},
		width,
		alTail(raw),
	)
	s8 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(join), []any{xaAirVOpArg1(v)}, src), s7)
	s9 := xaAirH2lOpenBlk(fail, nil, []any{"cold"}, s8)
	ret := xaAirH2lEmitFresh("val", "call.rt", args, s9)
	s10 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(join), []any{alHead(ret)}, src), alTail(ret))
	return xaAirH2lOpenBlk(alHead(join), []any{[]any{dst, "val", nil}}, nil, s10)
}

// Closed-world result kind of runtime label `rtn`: AIR-H proven fact, else `"int"` for exact-int u64/word ops.
func xaWordU64CwRtKind(rtn any) any {
	fk := xaAirLCwFactKind(xaAirOptHRtProvenFact(rtn))
	if (!(alEq(fk, alSym("none")))) {
		return fk
	} else if (alTruthy(xaWordU64CanonRtP(rtn)) ||
		alTruthy(xaStrIn(
			rtn,
			"rt_b_u64_to_i64",
			"rt_b_bytes_u64_at",
			"rt_b_bytes_i64_at",
			"rt_b_f64_to_bits",
			"rt_b_bytes_xxh64",
			"rt_b_i64_vec_ref",
		))) {
		return "int"
	} else {
		return alSym("none")
	}
}

// Closure descriptor specs for all 25 u64 builtins (`xa-air-rt-bclo-table-b`).
func xaWordU64BcloSpecs() any {
	return []any{
		[]any{"u64", 1},
		[]any{"u64_to_i64", 1},
		[]any{"u64_not", 1},
		[]any{"u64_bswap", 1},
		[]any{"u64_add", 2},
		[]any{"u64_sub", 2},
		[]any{"u64_mul", 2},
		[]any{"u64_mulhi", 2},
		[]any{"u64_div", 2},
		[]any{"u64_rem", 2},
		[]any{"u64_add_carry", 2},
		[]any{"u64_sub_borrow", 2},
		[]any{"u64_and", 2},
		[]any{"u64_or", 2},
		[]any{"u64_xor", 2},
		[]any{"u64_shl", 2},
		[]any{"u64_shr", 2},
		[]any{"u64_sar", 2},
		[]any{"u64_rotl", 2},
		[]any{"u64_rotr", 2},
		[]any{"u64_eq", 2},
		[]any{"u64_lt", 2},
		[]any{"u64_le", 2},
		[]any{"u64_gt", 2},
		[]any{"u64_ge", 2},
	}
}

// Unary u64 runtime labels (`u64`, `u64->i64`, `u64-not`, `u64-bswap`).
func xaWordU64Rt1P(rtn any) any {
	return xaStrIn(rtn, "rt_b_u64", "rt_b_u64_to_i64", "rt_b_u64_not", "rt_b_u64_bswap")
}

// Binary u64 runtime labels (arithmetic, mulhi, div/rem, carry/borrow, bitwise, shifts, rotates, compares).
func xaWordU64Rt2P(rtn any) any {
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
		"rt_b_u64_ge",
	)
}

// True for any u64 runtime builtin label (unary or binary).
func xaWordU64RtP(rtn any) any {
	return alOr(xaWordU64Rt1P(rtn), func() any { return xaWordU64Rt2P(rtn) })
}

// True for u64 runtime labels that produce a canonical unsigned 64-bit exact integer in `[0, 2^64 - 1]`.
func xaWordU64CanonRtP(rtn any) any {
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
		"rt_b_u64_rotr",
	)
}

// AIR-L binary ALU opcode for a u64 runtime label, or nil.
func xaWordU64BinLop(rtn any) any {
	if alEqual(rtn, "rt_b_u64_add") {
		return "l.add"
	} else if alEqual(rtn, "rt_b_u64_sub") {
		return "l.sub"
	} else if alEqual(rtn, "rt_b_u64_mul") {
		return "l.mul"
	} else if alEqual(rtn, "rt_b_u64_mulhi") {
		return "l.umulh"
	} else if alEqual(rtn, "rt_b_u64_and") {
		return "l.and"
	} else if alEqual(rtn, "rt_b_u64_or") {
		return "l.or"
	} else if alEqual(rtn, "rt_b_u64_xor") {
		return "l.xor"
	} else if alEqual(rtn, "rt_b_u64_shl") {
		return "l.shl"
	} else if alEqual(rtn, "rt_b_u64_shr") {
		return "l.shr"
	} else if alEqual(rtn, "rt_b_u64_sar") {
		return "l.sar"
	} else {
		return nil
	}
}

// AIR-L unsigned comparison opcode for a u64 compare runtime label, or nil.
func xaWordU64CmpLop(rtn any) any {
	if alEqual(rtn, "rt_b_u64_eq") {
		return "l.eq"
	} else if alEqual(rtn, "rt_b_u64_lt") {
		return "l.ult"
	} else if alEqual(rtn, "rt_b_u64_le") {
		return "l.ule"
	} else if alEqual(rtn, "rt_b_u64_gt") {
		return "l.ugt"
	} else if alEqual(rtn, "rt_b_u64_ge") {
		return "l.uge"
	} else {
		return nil
	}
}

// Wrap any exact integer `n` into signed two's-complement 64-bit `[-2^63, 2^63 - 1]` for AIR-L `imm-i`.
func xaWordU64NormI64(n any) any {
	u := alMod(n, alBigInt("18446744073709551616"))
	if (u >= alBigInt("9223372036854775808")) {
		return (u - alBigInt("18446744073709551616"))
	} else {
		return u
	}
}

// Extract a compile-time 64-bit signed integer `(t . i64)` from an AIR-H operand (`imm-i`, or `h.const` of
// `imm-i` / interned `bigint` datum in `dkmap`), or nil.
func xaWordU64ConstI64(opnd any, valtbl any, blocks any, dkmap any) any {
	tg := xaAirVOpTag(opnd)
	if alEq(tg, alSym("imm-i")) {
		n := xaAirVOpArg1(opnd)
		if (numberp(n) && (f64p(n) == nil)) {
			return alCons(true, xaWordU64NormI64(n))
		} else {
			return nil
		}
	} else if alEq(tg, alSym("var")) {
		ve := xaAirVValEntry(xaAirVOpArg1(opnd), valtbl)
		if ((ve == nil) ||
			(!(alEqual(alStr(nth(5, ve)), "h.const"))) ||
			(!(numberp(nth(3, ve)))) ||
			(!(numberp(nth(4, ve)))) ||
			(nth(3, ve) < 0) ||
			(nth(4, ve) < 0)) {
			return nil
		} else {
			dins := xaAirVInstAt(xaAirBlkInsts(xaAirVBlkAt(blocks, nth(3, ve))), nth(4, ve))
			iargs := xaAirInstArgs(dins)
			a0 := func() any { if pairp(iargs) { return alHead(iargs) }; return nil }()
			atg := xaAirVOpTag(a0)
			if alEq(atg, alSym("imm-i")) {
				n := xaAirVOpArg1(a0)
				if (numberp(n) && (f64p(n) == nil)) {
					return alCons(true, xaWordU64NormI64(n))
				} else {
					return nil
				}
			} else if alEq(atg, alSym("imm-data")) {
				v := xaSbGetVal(alCat("$i:", alStr(xaAirVOpArg1(a0))), dkmap)
				if (numberp(v) && (f64p(v) == nil)) {
					return alCons(true, v)
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// Classify a compile-time constant operand in canonical unsigned `[0, 2^64 - 1]`: `'fix` (`< 2^60`), `'big`
// (`2^60 <= v < 2^64`), or nil for negative/wider/non-constant operands.
func xaWordU64ConstCanon(opnd any, valtbl any, blocks any, dkmap any) any {
	tg := xaAirVOpTag(opnd)
	if alEq(tg, alSym("imm-i")) {
		n := xaAirVOpArg1(opnd)
		if (numberp(n) && (f64p(n) == nil) && (n >= 0) && (n < 1152921504606846976)) {
			return alSym("fix")
		} else {
			return nil
		}
	} else if alEq(tg, alSym("var")) {
		ve := xaAirVValEntry(xaAirVOpArg1(opnd), valtbl)
		if ((ve == nil) ||
			(!(alEqual(alStr(nth(5, ve)), "h.const"))) ||
			(!(numberp(nth(3, ve)))) ||
			(!(numberp(nth(4, ve)))) ||
			(nth(3, ve) < 0) ||
			(nth(4, ve) < 0)) {
			return nil
		} else {
			dins := xaAirVInstAt(xaAirBlkInsts(xaAirVBlkAt(blocks, nth(3, ve))), nth(4, ve))
			iargs := xaAirInstArgs(dins)
			a0 := func() any { if pairp(iargs) { return alHead(iargs) }; return nil }()
			atg := xaAirVOpTag(a0)
			if alEq(atg, alSym("imm-i")) {
				n := xaAirVOpArg1(a0)
				if (numberp(n) && (f64p(n) == nil) && (n >= 0) && (n < 1152921504606846976)) {
					return alSym("fix")
				} else {
					return nil
				}
			} else if alEq(atg, alSym("imm-data")) {
				if alTruthy(xaSbHasP(alCat("$u:", alStr(xaAirVOpArg1(a0))), dkmap)) {
					return alSym("big")
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// Record raw `i64` SSA vreg `rvar` in `u64-unbox-map` under `dst`: bare string for canonical `[0, 2^64 - 1]`
// producers (`signed-p` = nil), or `(rvar . 'signed)` for signed `[-2^63, 2^63 - 1]` producers (`u64->i64`,
// `bytes-i64-at`, `i64-vec-ref`). An unboxed consumer may skip only the domain checks guaranteed by its kind.
func xaWordU64PutMap(dst any, rvar any, signedP any, st any) any {
	return xaAirH2lStSetU64map(
		st,
		xaSbPut(
			dst,
			func() any { if alTruthy(signedP) { return alCons(rvar, alSym("signed")) }; return rvar }(),
			xaAirH2lStU64map(st),
		),
	)
}

// Look up an already-live raw `i64` SSA vreg for `val` operand `x-op` in `u64-unbox-map` (any domain kind), else nil.
func xaWordU64Lookup(xOp any, st any) any {
	if alEq(xaAirVOpTag(xOp), alSym("var")) {
		e := xaSbGetVal(xaAirVOpArg1(xOp), xaAirH2lStU64map(st))
		if stringp(e) {
			return e
		} else if pairp(e) {
			return alHead(e)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Look up a canonical `[0, 2^64 - 1]` raw `i64` vreg for `x-op` (for range-checked unsigned consumers like `bits->f64`).
func xaWordU64LookupCanon(xOp any, st any) any {
	if alEq(xaAirVOpTag(xOp), alSym("var")) {
		e := xaSbGetVal(xaAirVOpArg1(xOp), xaAirH2lStU64map(st))
		if stringp(e) {
			return e
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Look up a signed `[-2^63, 2^63 - 1]` raw `i64` vreg for `x-op` (for range-checked signed consumers like `i64-vec-set`).
func xaWordU64LookupSigned(xOp any, st any) any {
	if alEq(xaAirVOpTag(xOp), alSym("var")) {
		e := xaSbGetVal(xaAirVOpArg1(xOp), xaAirH2lStU64map(st))
		if pairp(e) {
			return alHead(e)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when `blocks[b..nb-1]` contains at least one `call.rt` to a `u64` runtime builtin.
func xaWordU64HasCallBlks(blocks any, b any, nb any) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(xaWordU64HasCallInsts(
		xaAirBlkInsts(alVecRef(blocks, b)),
		0,
		alLen(xaAirBlkInsts(alVecRef(blocks, b))),
	)) {
		return true
	} else {
		return xaWordU64HasCallBlks(blocks, alWrap((b + 1)), nb)
	}
}

// True when `insts[i..n-1]` contains a `call.rt` to a `u64` runtime builtin.
func xaWordU64HasCallInsts(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		if (alEqual(op, "call.rt") &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
			alTruthy(xaWordU64RtP(alStr(xaAirVOpArg1(alHead(args)))))) {
			return true
		} else {
			return xaWordU64HasCallInsts(insts, alWrap((i + 1)), n)
		}
	}
}

// True when `fn`'s blocks are free of handlers, regions, `h.case` and `wproof` attributes so peeling is sound.
func xaWordU64PeelCleanBlks(blocks any, b any, nb any) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		if (alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
			(!(alTruthy(xaWordU64PeelCleanInsts(insts, 0, alLen(insts)))))) {
			return nil
		} else {
			return xaWordU64PeelCleanBlks(blocks, alWrap((b + 1)), nb)
		}
	}
}

// True when `insts[i..n-1]` contains no catch/arena/case ops or instruction-level `blk-ref`s.
func xaWordU64PeelCleanInsts(insts any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		if (alEqual(op, "h.arena.enter") ||
			alEqual(op, "h.arena.exit") ||
			alEqual(op, "h.catch.enter") ||
			alEqual(op, "h.catch.exit") ||
			alEqual(op, "h.case") ||
			(!(xaAirVGetAttr(xaAirInstAttrs(ins), "wproof") == nil)) ||
			(alLen(xaAirH2lMarkInstBlkrefs(args, map[any]any{})) > 0)) {
			return nil
		} else {
			return xaWordU64PeelCleanInsts(insts, alWrap((i + 1)), n)
		}
	}
}

// Collect all incoming edge argument lists to `target` from terminators of `blocks[b..nb-1]`.
func xaWordU64PeelEdges(blocks any, b any, nb any, target any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		term := xaAirBlkTerm(alVecRef(blocks, b))
		return xaWordU64PeelEdges(
			blocks,
			alWrap((b + 1)),
			nb,
			target,
			func() any { if (term == nil) { return acc }; return xaWordU64PeelTermEdges(xaAirTermArgs(term), target, acc) }(),
		)
	}
}

// Collect `blk-ref` argument lists targeting `target` inside a terminator operand list.
func xaWordU64PeelTermEdges(ops any, target any, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		o := alHead(ops)
		if (pairp(o) && alEq(alHead(o), alSym("blk-ref")) && alEqual(nth(1, o), target)) {
			return xaWordU64PeelTermEdges(alTail(ops), target, alCons(nth(2, o), acc))
		} else if (pairp(o) && alEq(alHead(o), alSym("sw-arm"))) {
			return xaWordU64PeelTermEdges(alCons(nth(2, o), alTail(ops)), target, acc)
		} else {
			return xaWordU64PeelTermEdges(alTail(ops), target, acc)
		}
	}
}

// True when `vname` is defined by a canonical `u64` producer call in `blocks`.
func xaWordU64PeelProdP(vname any, valtbl any, blocks any) any {
	ve := xaAirVValEntry(vname, valtbl)
	if ((ve == nil) ||
		(!(numberp(nth(3, ve)))) ||
		(!(numberp(nth(4, ve)))) ||
		(nth(3, ve) < 0) ||
		(nth(4, ve) < 0)) {
		return nil
	} else {
		ins := xaAirVInstAt(xaAirBlkInsts(xaAirVBlkAt(blocks, nth(3, ve))), nth(4, ve))
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		return alAnd(
			alEqual(op, "call.rt"),
			func() any {
				return alAnd(
					pairp(args),
					func() any {
						return alAnd(
							alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")),
							func() any {
								return alOr(
									xaWordU64CanonRtP(alStr(xaAirVOpArg1(alHead(args)))),
									func() any {
										return alEqual(alStr(xaAirVOpArg1(alHead(args))), "rt_b_bytes_u64_at")
									},
								)
							},
						)
					},
				)
			},
		)
	}
}

// True when parameter `j` (`pnm`) receives only canonical u64 producers/constants/self across all back-edges `edges`,
// with at least one real `u64` producer edge.
func xaWordU64PeelParamOk(edges any, j any, pnm any, valtbl any, blocks any, dkmap any, sawProd any) any {
	if (edges == nil) {
		return sawProd
	} else {
		args := alHead(edges)
		a := func() any { if (j < xaListLen(args)) { return nth(j, args) }; return nil }()
		tg := xaAirVOpTag(a)
		if (a == nil) {
			return nil
		} else if (!(xaWordU64ConstCanon(a, valtbl, blocks, dkmap) == nil)) {
			return xaWordU64PeelParamOk(alTail(edges), j, pnm, valtbl, blocks, dkmap, sawProd)
		} else if (alEq(tg, alSym("var")) && alEqual(xaAirVOpArg1(a), pnm)) {
			return xaWordU64PeelParamOk(alTail(edges), j, pnm, valtbl, blocks, dkmap, sawProd)
		} else if (alEq(tg, alSym("var")) && alTruthy(xaWordU64PeelProdP(xaAirVOpArg1(a), valtbl, blocks))) {
			return xaWordU64PeelParamOk(alTail(edges), j, pnm, valtbl, blocks, dkmap, true)
		} else {
			return nil
		}
	}
}

// True when parameter `j` (`pnm`) of `b1` needs entry-iteration peeling because `entry-args[j]` from a preheader
// block 0 is neither a canonical `u64` constant nor a canonical `u64` producer (otherwise Pass B already unboxes it).
// local
func xaWordU64PeelEntryNeedsP(entryArgs any, j any, valtbl any, blocks any, dkmap any) any {
	if (entryArgs == nil) {
		return true
	} else {
		a := func() any { if (j < xaListLen(entryArgs)) { return nth(j, entryArgs) }; return nil }()
		tg := xaAirVOpTag(a)
		return ((!(a == nil)) &&
			(xaWordU64ConstCanon(a, valtbl, blocks, dkmap) == nil) &&
			(!(alEq(tg, alSym("var")) && alTruthy(xaWordU64PeelProdP(xaAirVOpArg1(a), valtbl, blocks)))))
	}
}

// True when at least one `val` parameter of the loop header satisfies `xa-word-u64-peel-param-ok` and needs peeling.
func xaWordU64PeelAnyParam(ps any, j any, edges any, entryArgs any, valtbl any, blocks any, dkmap any) any {
	if (ps == nil) {
		return nil
	} else {
		p := alHead(ps)
		if (alEqual(alStr(nth(1, p)), "val") &&
			alTruthy(xaWordU64PeelParamOk(edges, j, nth(0, p), valtbl, blocks, dkmap, nil)) &&
			alTruthy(xaWordU64PeelEntryNeedsP(entryArgs, j, valtbl, blocks, dkmap))) {
			return true
		} else {
			return xaWordU64PeelAnyParam(alTail(ps), alWrap((j + 1)), edges, entryArgs, valtbl, blocks, dkmap)
		}
	}
}

// Pick a collision-free clone suffix `_u<k>` disjoint from all names in `valtbl` and `blkidx`.
func xaWordU64PeelSfx(k any, valtbl any, blkidx any) any {
	s := alCat("_u", alStr(k))
	if (alTruthy(xaWordU64PeelSfxFreeP(mapKeys(valtbl), s)) &&
		alTruthy(xaWordU64PeelSfxFreeP(mapKeys(blkidx), s))) {
		return s
	} else {
		return xaWordU64PeelSfx(alWrap((k + 1)), valtbl, blkidx)
	}
}

// True when no string in `ks` ends with suffix `s`.
func xaWordU64PeelSfxFreeP(ks any, s any) any {
	if (ks == nil) {
		return true
	} else if alTruthy(func() any {
		k := alHead(ks)
		ls := alLen(s)
		return alAnd(
			stringp(k),
			func() any {
				return alAnd((alLen(k) >= ls), func() any { return stringEqAt(k, alWrap((alLen(k) - ls)), s) })
			},
		)
	}()) {
		return nil
	} else {
		return xaWordU64PeelSfxFreeP(alTail(ks), s)
	}
}

// Build `(bmap . vmap)` renaming every block name, block parameter and instruction destination in `blocks[b..nb-1]`.
func xaWordU64PeelMaps(blocks any, b any, nb any, sfx any, bmap any, vmap any) any {
	if (b >= nb) {
		return alCons(bmap, vmap)
	} else {
		blk := alVecRef(blocks, b)
		bn := xaAirBlkName(blk)
		bm1 := xaSbPut(bn, alCat(bn, sfx), bmap)
		vm1 := xaWordU64PeelAddPs(xaAirBlkParams(blk), sfx, vmap)
		insts := xaAirBlkInsts(blk)
		vm2 := xaWordU64PeelAddIs(insts, 0, alLen(insts), sfx, vm1)
		return xaWordU64PeelMaps(blocks, alWrap((b + 1)), nb, sfx, bm1, vm2)
	}
}

// Add renamed block parameters to `vmap`.
func xaWordU64PeelAddPs(ps any, sfx any, vmap any) any {
	if (ps == nil) {
		return vmap
	} else {
		return xaWordU64PeelAddPs(
			alTail(ps),
			sfx,
			xaSbPut(nth(0, alHead(ps)), alCat(nth(0, alHead(ps)), sfx), vmap),
		)
	}
}

// Add renamed instruction destinations in `insts[i..n-1]` to `vmap`.
func xaWordU64PeelAddIs(insts any, i any, n any, sfx any, vmap any) any {
	if (i >= n) {
		return vmap
	} else {
		return xaWordU64PeelAddIs(
			insts,
			alWrap((i + 1)),
			n,
			sfx,
			xaWordU64PeelAddDs(xaAirInstDsts(alVecRef(insts, i)), sfx, vmap),
		)
	}
}

// Add renamed destinations `ds` to `vmap`.
func xaWordU64PeelAddDs(ds any, sfx any, vmap any) any {
	if (ds == nil) {
		return vmap
	} else {
		return xaWordU64PeelAddDs(
			alTail(ds),
			sfx,
			xaSbPut(nth(0, alHead(ds)), alCat(nth(0, alHead(ds)), sfx), vmap),
		)
	}
}

// Rename peer references inside fact list `fs` through `vmap` (dropping any peer fact whose peer is absent).
func xaWordU64PeelFacts(fs any, vmap any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		f := alHead(fs)
		if (!alTruthy(xaAirFactPeerP(f))) {
			return xaWordU64PeelFacts(alTail(fs), vmap, alCons(f, acc))
		} else if alEqual(alHead(f), "len-of") {
			nv := xaSbGetVal(nth(1, f), vmap)
			return xaWordU64PeelFacts(
				alTail(fs),
				vmap,
				func() any { if (nv == nil) { return acc }; return alCons([]any{"len-of", nv}, acc) }(),
			)
		} else {
			return xaWordU64PeelFacts(alTail(fs), vmap, acc)
		}
	}
}

// Rename a flat operand list (no nested `blk-ref`/`sw-arm`, e.g., `blk-ref` argument list) through `vmap`.
func xaWordU64PeelVops(ops any, vmap any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		o := alHead(ops)
		return xaWordU64PeelVops(
			alTail(ops),
			vmap,
			alCons(func() any {
				if (pairp(o) && alEq(alHead(o), alSym("var"))) {
					nv := xaSbGetVal(nth(1, o), vmap)
					if (nv == nil) {
						return o
					} else {
						return []any{alSym("var"), nv}
					}
				} else {
					return o
				}
			}(), acc),
		)
	}
}

// Rename one `blk-ref` operand through `bmap`/`vmap` (`full-p` = clone; nil = redirect `e-name` only).
func xaWordU64PeelBref(o any, bmap any, vmap any, eName any, fullP any) any {
	tn := nth(1, o)
	nt := func() any { if (alTruthy(fullP) || alEqual(tn, eName)) { return xaSbGetVal(tn, bmap) }; return tn }()
	na := func() any { if alTruthy(fullP) { return xaWordU64PeelVops(nth(2, o), vmap, nil) }; return nth(2, o) }()
	return []any{alSym("blk-ref"), func() any { if (nt == nil) { return tn }; return nt }(), na}
}

// Rename operand list `ops` through `bmap` and `vmap` (`full-p` = clone; nil = redirect `e-name` only).
func xaWordU64PeelOps(ops any, bmap any, vmap any, eName any, fullP any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		o := alHead(ops)
		if (alTruthy(fullP) && pairp(o) && alEq(alHead(o), alSym("var"))) {
			nv := xaSbGetVal(nth(1, o), vmap)
			return xaWordU64PeelOps(
				alTail(ops),
				bmap,
				vmap,
				eName,
				fullP,
				alCons(func() any { if (nv == nil) { return o }; return []any{alSym("var"), nv} }(), acc),
			)
		} else if (pairp(o) && alEq(alHead(o), alSym("blk-ref"))) {
			return xaWordU64PeelOps(
				alTail(ops),
				bmap,
				vmap,
				eName,
				fullP,
				alCons(xaWordU64PeelBref(o, bmap, vmap, eName, fullP), acc),
			)
		} else if (pairp(o) && alEq(alHead(o), alSym("sw-arm"))) {
			return xaWordU64PeelOps(
				alTail(ops),
				bmap,
				vmap,
				eName,
				fullP,
				alCons([]any{alSym("sw-arm"), nth(1, o), xaWordU64PeelBref(nth(2, o), bmap, vmap, eName, fullP)}, acc),
			)
		} else {
			return xaWordU64PeelOps(alTail(ops), bmap, vmap, eName, fullP, alCons(o, acc))
		}
	}
}

// Clone block parameter list `ps` through `vmap`.
func xaWordU64PeelPs(ps any, vmap any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		nv := xaSbGetVal(nth(0, p), vmap)
		return xaWordU64PeelPs(
			alTail(ps),
			vmap,
			alCons([]any{
				func() any { if (nv == nil) { return nth(0, p) }; return nv }(),
				nth(1, p),
				xaWordU64PeelFacts(nth(2, p), vmap, nil),
			}, acc),
		)
	}
}

// Convert an instruction vector `v[i..n-1]` into a plain list for `xa-air-l-build-blks-loop`.
func xaWordU64VecToList(v any, i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaWordU64VecToList(v, alWrap((i + 1)), n, alCons(alVecRef(v, i), acc))
	}
}

// Clone instruction vector `insts[i..n-1]` through `bmap` and `vmap`, returning an instruction list.
func xaWordU64PeelIs(insts any, i any, n any, bmap any, vmap any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := alVecRef(insts, i)
		nds := xaWordU64PeelDs(xaAirInstDsts(ins), vmap, nil)
		nargs := xaWordU64PeelOps(xaAirInstArgs(ins), bmap, vmap, "", true, nil)
		nfs := xaWordU64PeelFacts(xaAirInstFacts(ins), vmap, nil)
		return xaWordU64PeelIs(
			insts,
			alWrap((i + 1)),
			n,
			bmap,
			vmap,
			alCons(xaAirMkInst(nds, xaAirInstOp(ins), nargs, nfs, xaAirInstSrc(ins), xaAirInstAttrs(ins)), acc),
		)
	}
}

// Clone instruction destination list `ds` through `vmap`.
func xaWordU64PeelDs(ds any, vmap any, acc any) any {
	if (ds == nil) {
		return reverse(acc)
	} else {
		d := alHead(ds)
		nv := xaSbGetVal(nth(0, d), vmap)
		return xaWordU64PeelDs(
			alTail(ds),
			vmap,
			alCons([]any{func() any { if (nv == nil) { return nth(0, d) }; return nv }(), nth(1, d)}, acc),
		)
	}
}

// Drop `"loop-header"` from an attribute list when peeling block 0 into an entry preheader.
func xaWordU64DropLh(attrs any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else if alEqual(alStr(alHead(attrs)), "loop-header") {
		return xaWordU64DropLh(alTail(attrs), acc)
	} else {
		return xaWordU64DropLh(alTail(attrs), alCons(alHead(attrs), acc))
	}
}

// Rewrite blocks `b..nb-1` for iteration 0 (redirecting `e-name` edges to cloned loop header), returning raw block list.
func xaWordU64PeelOrig(blocks any, b any, nb any, bmap any, eName any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		ntm := func() any {
			if (tm == nil) {
				return nil
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm),
					xaWordU64PeelOps(xaAirTermArgs(tm), bmap, map[any]any{}, eName, nil, nil),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			}
		}()
		ats := func() any { if alEqual(xaAirBlkName(blk), eName) { return xaWordU64DropLh(xaAirBlkAttrs(blk), nil) }; return xaAirBlkAttrs(blk) }()
		return xaWordU64PeelOrig(
			blocks,
			alWrap((b + 1)),
			nb,
			bmap,
			eName,
			alCons([]any{
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaWordU64VecToList(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), nil),
				ntm,
				ats,
			}, acc),
		)
	}
}

// Clone blocks `b..nb-1` into the raw-u64 hot loop body.
func xaWordU64PeelClone(blocks any, b any, nb any, bmap any, vmap any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(blocks, b)
		bn := xaSbGetVal(xaAirBlkName(blk), bmap)
		ps := xaWordU64PeelPs(xaAirBlkParams(blk), vmap, nil)
		is := xaWordU64PeelIs(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), bmap, vmap, nil)
		tm := xaAirBlkTerm(blk)
		ntm := func() any {
			if (tm == nil) {
				return nil
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm),
					xaWordU64PeelOps(xaAirTermArgs(tm), bmap, vmap, "", true, nil),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			}
		}()
		return xaWordU64PeelClone(
			blocks,
			alWrap((b + 1)),
			nb,
			bmap,
			vmap,
			alCons([]any{bn, ps, is, ntm, xaAirBlkAttrs(blk)}, acc),
		)
	}
}

// Extract `(b1-name . entry-args)` when block 0 is a straight-line preheader unconditionally jumping to block 1.
// local
func xaWordU64PeelPre0Args(blocks any, nb any) any {
	if (nb < 2) {
		return nil
	} else {
		b0 := alVecRef(blocks, 0)
		tm0 := xaAirBlkTerm(b0)
		ta := func() any { if ((!(tm0 == nil)) && alEqual(alStr(xaAirTermOp(tm0)), "jump") && (xaAirTermAttrs(tm0) == nil)) { return xaAirTermArgs(tm0) }; return nil }()
		if (pairp(ta) &&
			(alTail(ta) == nil) &&
			alEq(xaAirVOpTag(alHead(ta)), alSym("blk-ref")) &&
			alEqual(xaAirVOpArg1(alHead(ta)), xaAirBlkName(alVecRef(blocks, 1))) &&
			pairp(xaAirVOpArg2(alHead(ta))) &&
			(xaListLen(xaAirVOpArg2(alHead(ta))) == xaListLen(xaAirBlkParams(alVecRef(blocks, 1))))) {
			return xaAirVOpArg2(alHead(ta))
		} else {
			return nil
		}
	}
}

// Peel 1 entry iteration of a small (`<= 16` loop blocks) self-tail-recursive loop at block 0 (or at block 1 behind a
// straight-line entry preheader such as `ptwc_pre0`) carrying at least one canonical `u64` accumulator, turning the
// first iteration into a 1-time validation preheader and the cloned header into a non-entry `loop-header` whose `u64`
// parameters unbox completely into raw `i64` GPRs.
func xaWordU64PeelEntry(fn any, dkmap any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	if ((nb < 1) ||
		(nb > 17) ||
		(!(alTruthy(xaWordU64HasCallBlks(blocks, 0, nb)))) ||
		(!(alTruthy(xaWordU64PeelCleanBlks(blocks, 0, nb))))) {
		return fn
	} else {
		b0 := alVecRef(blocks, 0)
		e0Edges := xaWordU64PeelEdges(blocks, 0, nb, xaAirBlkName(b0), nil)
		entryArgs := func() any { if (e0Edges == nil) { return xaWordU64PeelPre0Args(blocks, nb) }; return nil }()
		useB1 := (!(entryArgs == nil))
		hbid := func() any { if alTruthy(useB1) { return 1 }; return 0 }()
		if (alWrap((nb - hbid)) > 16) {
			return fn
		} else {
			hb := alVecRef(blocks, hbid)
			eName := xaAirBlkName(hb)
			ps0 := xaAirBlkParams(hb)
			edges := func() any { if alTruthy(useB1) { return xaWordU64PeelEdges(blocks, 1, nb, eName, nil) }; return e0Edges }()
			if ((ps0 == nil) ||
				(edges == nil) ||
				(!(alTruthy(xaWordU64PeelAnyParam(ps0, 0, edges, entryArgs, xaAirFnValtbl(fn), blocks, dkmap))))) {
				return fn
			} else {
				sfx := xaWordU64PeelSfx(0, xaAirFnValtbl(fn), xaAirFnBlkidx(fn))
				maps := xaWordU64PeelMaps(blocks, hbid, nb, sfx, map[any]any{}, map[any]any{})
				orig0 := xaWordU64PeelOrig(blocks, hbid, nb, alHead(maps), eName, nil)
				orig := func() any {
					if alTruthy(useB1) {
						return alCons([]any{
							xaAirBlkName(b0),
							xaAirBlkParams(b0),
							xaWordU64VecToList(xaAirBlkInsts(b0), 0, alLen(xaAirBlkInsts(b0)), nil),
							xaAirBlkTerm(b0),
							xaAirBlkAttrs(b0),
						}, orig0)
					} else {
						return orig0
					}
				}()
				raw := xaAppendFast(orig, xaWordU64PeelClone(blocks, hbid, nb, alHead(maps), alTail(maps), nil))
				bi := xaAirLBuildBlksLoop(raw, 0, nil, nil, nil, map[any]any{}, nil, 0, map[any]any{})
				return xaAirMkFn(
					xaAirFnName(fn),
					xaAirFnParams(fn),
					xaAirFnRets(fn),
					xaAirFnEffects(fn),
					xaAirFnCaps(fn),
					xaAirListToVec(nth(0, bi)),
					nth(1, bi),
					nth(2, bi),
					nth(3, bi),
					xaAirFnAttrs(fn),
				)
			}
		}
	}
}

// Classify an AIR-H instruction as a `u64` box-elision producer: `'canon` (always in `[0, 2^64 - 1]`),
// `'signed` (raw 64-bit two's complement, elidable only when every use is a `u64` consumer), `'to-i64`
// (`rt_b_u64_to_i64`, also feeds `rt_fbip_i64_vec_set`), or nil.
func xaWordU64ProdKind(ins any, subst any, kmap any, valtbl any) any {
	op := alStr(xaAirInstOp(ins))
	dsts := xaAirInstDsts(ins)
	if (!(alEqual(op, "call.rt") &&
		pairp(dsts) &&
		(alTail(dsts) == nil) &&
		alTruthy(func() any {
			ty := xaAirVDstType(alHead(dsts))
			return ((ty == nil) || alEqual(ty, "val"))
		}()) &&
		(xaAirVGetAttr(xaAirInstAttrs(ins), "cap") == nil))) {
		return nil
	} else {
		origArgs := xaAirInstArgs(ins)
		args := xaAirH2lSubstOps(origArgs, subst)
		cname := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(args))) }; return "" }()
		n := xaListLen(args)
		if (alTruthy(xaWordU64CanonRtP(cname)) &&
			((alTruthy(xaWordU64Rt1P(cname)) &&
					(n == 2) &&
					alEqual(xaAirVOpType(nth(1, args), valtbl), "val")) ||
				(alTruthy(xaWordU64Rt2P(cname)) &&
					(n == 3) &&
					alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
					alEqual(xaAirVOpType(nth(2, args), valtbl), "val")))) {
			return alSym("canon")
		} else if (alEqual(cname, "rt_b_u64_to_i64") &&
			(n == 2) &&
			alEqual(xaAirVOpType(nth(1, args), valtbl), "val")) {
			return alSym("to-i64")
		} else if (alEqual(cname, "rt_b_bytes_u64_at") &&
			(n == 3) &&
			alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
			alEqual(xaAirVOpType(nth(2, args), valtbl), "val") &&
			alTruthy(xaAirH2lArgKindP(1, nil, origArgs, args, kmap, "string"))) {
			return alSym("canon")
		} else if (alEqual(cname, "rt_b_bytes_i64_at") &&
			(n == 3) &&
			alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
			alEqual(xaAirVOpType(nth(2, args), valtbl), "val") &&
			alTruthy(xaAirH2lArgKindP(1, nil, origArgs, args, kmap, "string"))) {
			return alSym("signed")
		} else if (alEqual(cname, "rt_b_f64_to_bits") &&
			(n == 2) &&
			alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
			alTruthy(xaAirH2lArgKindP(1, nil, origArgs, args, kmap, "f64"))) {
			return alSym("canon")
		} else if (alEq(xaAirH2lTvecRefKind(cname, args, origArgs, dsts, xaAirInstAttrs(ins), kmap, valtbl), alSym("i64")) &&
			((!(alEqual(cname, "rt_b_at"))) ||
				alTruthy(xaAirH2lArgKindP(1, nil, origArgs, args, kmap, "i64-vec")))) {
			return alSym("signed")
		} else {
			return nil
		}
	}
}

// Collect `(def-blk canon-set cands signed-set)` over all instructions in `blocks[b..nb-1]`.
func xaWordU64ScanProds(blocks any, b any, nb any, subst any, kmap any, valtbl any, defBlk any, canonSet any, cands any, signedSet any) any {
	if (b >= nb) {
		return []any{defBlk, canonSet, cands, signedSet}
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		r := xaWordU64ScanProdsIs(
			insts,
			0,
			alLen(insts),
			b,
			subst,
			kmap,
			valtbl,
			defBlk,
			canonSet,
			cands,
			signedSet,
		)
		return xaWordU64ScanProds(
			blocks,
			alWrap((b + 1)),
			nb,
			subst,
			kmap,
			valtbl,
			nth(0, r),
			nth(1, r),
			nth(2, r),
			nth(3, r),
		)
	}
}

// Collect `u64` producer candidates within block `b`'s instruction vector.
func xaWordU64ScanProdsIs(insts any, i any, n any, b any, subst any, kmap any, valtbl any, defBlk any, canonSet any, cands any, signedSet any) any {
	if (i >= n) {
		return []any{defBlk, canonSet, cands, signedSet}
	} else {
		ins := alVecRef(insts, i)
		pk := xaWordU64ProdKind(ins, subst, kmap, valtbl)
		if (pk == nil) {
			return xaWordU64ScanProdsIs(
				insts,
				alWrap((i + 1)),
				n,
				b,
				subst,
				kmap,
				valtbl,
				defBlk,
				canonSet,
				cands,
				signedSet,
			)
		} else {
			d := alHead(alHead(xaAirInstDsts(ins)))
			return xaWordU64ScanProdsIs(
				insts,
				alWrap((i + 1)),
				n,
				b,
				subst,
				kmap,
				valtbl,
				xaSbPut(d, b, defBlk),
				func() any { if alEq(pk, alSym("canon")) { return xaSbPut(d, true, canonSet) }; return canonSet }(),
				alCons(d, cands),
				func() any { if (alEq(pk, alSym("signed")) || alEq(pk, alSym("to-i64"))) { return xaSbPut(d, true, signedSet) }; return signedSet }(),
			)
		}
	}
}

// Classify an AIR-H instruction as an inline `u64` consumer: `'u1` (arg 1, mod-2^64 or [-2^63, 2^64-1]), `'u2`
// (args 1 & 2, mod-2^64), `'b2f` (arg 1 of `rt_b_bits_to_f64`, requires canonical [0, 2^64-1]), `'push` (arg 2 of
// `rt_fbip_strbuf_push_u64`), `'iset` (arg 3 of `rt_fbip_i64_vec_set`, requires signed [-2^63, 2^63-1]), or nil.
func xaWordU64ConsKind(op any, args any, dsts any, attrs any, valtbl any) any {
	if (!(alEqual(op, "call.rt") &&
		pairp(args) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
		(xaAirVGetAttr(attrs, "cap") == nil))) {
		return nil
	} else {
		cn := alStr(xaAirVOpArg1(alHead(args)))
		n := xaListLen(args)
		hasD := (pairp(dsts) && (alTail(dsts) == nil) && (!(nth(0, alHead(dsts)) == nil)))
		if (alTruthy(hasD) &&
			alTruthy(xaWordU64Rt1P(cn)) &&
			(n == 2) &&
			alEqual(xaAirVOpType(nth(1, args), valtbl), "val")) {
			return alSym("u1")
		} else if (alTruthy(hasD) &&
			alTruthy(xaWordU64Rt2P(cn)) &&
			(n == 3) &&
			alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
			alEqual(xaAirVOpType(nth(2, args), valtbl), "val")) {
			return alSym("u2")
		} else if (alTruthy(hasD) &&
			alEqual(cn, "rt_fbip_strbuf_push_u64") &&
			(n == 3) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
			alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
			alEqual(xaAirVOpType(nth(2, args), valtbl), "val")) {
			return alSym("push")
		} else if (alTruthy(hasD) &&
			alEqual(cn, "rt_b_bits_to_f64") &&
			(n == 2) &&
			alEqual(xaAirVOpType(nth(1, args), valtbl), "val")) {
			return alSym("b2f")
		} else if (alTruthy(hasD) &&
			alTruthy(xaWordRtBitopP(cn)) &&
			(n == 2) &&
			alEqual(xaAirVOpType(nth(1, args), valtbl), "val")) {
			return alSym("u1")
		} else if (alTruthy(hasD) &&
			alEqual(cn, "rt_fbip_i64_vec_set") &&
			(n == 4) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
			alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
			alEqual(xaAirVOpType(nth(2, args), valtbl), "val") &&
			alEqual(xaAirVOpType(nth(3, args), valtbl), "val")) {
			return alSym("iset")
		} else {
			return nil
		}
	}
}

// Candidate non-entry block params (`b >= 1`, non-handler, not in `irefs`, `type == "val"`, not in `fp-conv`),
// returning `(cands . bparams-map)` where `cands` maps `pnm -> b`.
func xaWordU64ParamCands(blocks any, b any, nb any, emap any, irefs any, fpConv any, cands any) any {
	if (b >= nb) {
		return cands
	} else {
		blk := alVecRef(blocks, b)
		bn := xaAirBlkName(blk)
		ps := xaAirBlkParams(blk)
		edges := xaSbGetVal(bn, emap)
		ok := alAnd(
			pairp(ps),
			func() any {
				return alAnd(
					pairp(edges),
					func() any {
						return alAnd(
							(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))),
							func() any {
								return alAnd(
									(xaSbGetVal(bn, irefs) == nil),
									func() any {
										return xaAirH2lMpEdgesArityP(edges, xaListLen(ps))
									},
								)
							},
						)
					},
				)
			},
		)
		return xaWordU64ParamCands(
			blocks,
			alWrap((b + 1)),
			nb,
			emap,
			irefs,
			fpConv,
			func() any { if alTruthy(ok) { return xaWordU64AddBcands(ps, b, fpConv, cands) }; return cands }(),
		)
	}
}

// Add `"val"` parameters of block `b` not in `fp-conv` into candidate map `cands`.
func xaWordU64AddBcands(ps any, b any, fpConv any, cands any) any {
	if (ps == nil) {
		return cands
	} else {
		p := alHead(ps)
		return xaWordU64AddBcands(
			alTail(ps),
			b,
			fpConv,
			func() any { if (alEqual(alStr(nth(1, p)), "val") && (!(alTruthy(xaSbHasP(nth(0, p), fpConv))))) { return xaSbPut(nth(0, p), b, cands) }; return cands }(),
		)
	}
}

// True when edge argument `a` from source block `sb` is provably canonical `u64` under current `ucands`.
func xaWordU64EdgeOkP(a any, sb any, subst any, defBlk any, canonSet any, ucands any, valtbl any, blocks any, dkmap any) any {
	cc := xaWordU64ConstCanon(a, valtbl, blocks, dkmap)
	if alEq(cc, alSym("fix")) {
		return true
	} else if alEq(cc, alSym("big")) {
		return true
	} else if (!(alEq(xaAirVOpTag(a), alSym("var")))) {
		return nil
	} else {
		rv := xaAirH2lResolveVar(xaAirVOpArg1(a), subst, 0)
		if alTruthy(xaSbHasP(rv, ucands)) {
			return true
		} else if alTruthy(xaSbHasP(rv, canonSet)) {
			db := xaSbGetVal(rv, defBlk)
			return ((!(db == nil)) && (db <= sb))
		} else {
			return nil
		}
	}
}

// One greatest-fixpoint pass pruning any candidate parameter in `ucands` whose incoming edges do not all pass
// canonical `u64` values. Returns `(ucands . changed)`.
func xaWordU64EdgePrune(blocks any, b any, nb any, emap any, subst any, defBlk any, canonSet any, ucands any, valtbl any, dkmap any, chg any) any {
	if (b >= nb) {
		return alCons(ucands, chg)
	} else {
		blk := alVecRef(blocks, b)
		ps := xaAirBlkParams(blk)
		edges := xaSbGetVal(xaAirBlkName(blk), emap)
		r := func() any { if (pairp(ps) && pairp(edges)) { return xaWordU64EdgePrunePs(ps, 0, edges, subst, defBlk, canonSet, ucands, valtbl, blocks, dkmap, chg) }; return alCons(ucands, chg) }()
		return xaWordU64EdgePrune(
			blocks,
			alWrap((b + 1)),
			nb,
			emap,
			subst,
			defBlk,
			canonSet,
			alHead(r),
			valtbl,
			dkmap,
			alTail(r),
		)
	}
}

// Prune parameters of one block against its incoming edge list `edges`.
func xaWordU64EdgePrunePs(ps any, j any, edges any, subst any, defBlk any, canonSet any, ucands any, valtbl any, blocks any, dkmap any, chg any) any {
	if (ps == nil) {
		return alCons(ucands, chg)
	} else {
		pnm := nth(0, alHead(ps))
		if (!(alTruthy(xaSbHasP(pnm, ucands)))) {
			return xaWordU64EdgePrunePs(
				alTail(ps),
				alWrap((j + 1)),
				edges,
				subst,
				defBlk,
				canonSet,
				ucands,
				valtbl,
				blocks,
				dkmap,
				chg,
			)
		} else if alTruthy(xaWordU64EdgesAllOk(edges, j, subst, defBlk, canonSet, ucands, valtbl, blocks, dkmap)) {
			return xaWordU64EdgePrunePs(
				alTail(ps),
				alWrap((j + 1)),
				edges,
				subst,
				defBlk,
				canonSet,
				ucands,
				valtbl,
				blocks,
				dkmap,
				chg,
			)
		} else {
			return xaWordU64EdgePrunePs(
				alTail(ps),
				alWrap((j + 1)),
				edges,
				subst,
				defBlk,
				canonSet,
				alDel(ucands, pnm),
				valtbl,
				blocks,
				dkmap,
				true,
			)
		}
	}
}

// True when every `(src-blk . arg-list)` in `edges` passes a canonical `u64` at parameter index `j`.
func xaWordU64EdgesAllOk(edges any, j any, subst any, defBlk any, canonSet any, ucands any, valtbl any, blocks any, dkmap any) any {
	if (edges == nil) {
		return true
	} else if alTruthy(xaWordU64EdgeOkP(
		nth(j, alTail(alHead(edges))),
		alHead(alHead(edges)),
		subst,
		defBlk,
		canonSet,
		ucands,
		valtbl,
		blocks,
		dkmap,
	)) {
		return xaWordU64EdgesAllOk(alTail(edges), j, subst, defBlk, canonSet, ucands, valtbl, blocks, dkmap)
	} else {
		return nil
	}
}

// Iterate `xa-word-u64-edge-prune` to fixpoint.
func xaWordU64EdgeFix(blocks any, nb any, emap any, subst any, defBlk any, canonSet any, ucands any, valtbl any, dkmap any) any {
	r := xaWordU64EdgePrune(blocks, 1, nb, emap, subst, defBlk, canonSet, ucands, valtbl, dkmap, nil)
	if alTruthy(alTail(r)) {
		return xaWordU64EdgeFix(blocks, nb, emap, subst, defBlk, canonSet, alHead(r), valtbl, dkmap)
	} else {
		return alHead(r)
	}
}

// Collect every candidate param in `ucands` used boxed in `stk` into `acc` (either `bad` outside `er` or per-block `bm`).
func xaWordU64MarkBox(stk any, subst any, ucands any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		o := alHead(stk)
		rem := alTail(stk)
		if (!pairp(o)) {
			return xaWordU64MarkBox(rem, subst, ucands, acc)
		} else if alEq(alHead(o), alSym("var")) {
			rv := xaAirH2lResolveVar(nth(1, o), subst, 0)
			return xaWordU64MarkBox(
				rem,
				subst,
				ucands,
				func() any { if alTruthy(xaSbHasP(rv, ucands)) { return xaSbPut(rv, true, acc) }; return acc }(),
			)
		} else if alEq(alHead(o), alSym("blk-ref")) {
			return xaWordU64MarkBox(xaAppendFast(nth(2, o), rem), subst, ucands, acc)
		} else if alEq(alHead(o), alSym("sw-arm")) {
			return xaWordU64MarkBox(alCons(nth(2, o), rem), subst, ucands, acc)
		} else {
			return xaWordU64MarkBox(rem, subst, ucands, acc)
		}
	}
}

// Scan all blocks for uses of `ucands`, mirroring `xa-air-h2l-fp-scan-blks`: returns `(bad deps rets mat r1)`,
// where `mat` maps each exit-region block name (`er[bn]`) to the candidates it uses boxed and `r1` maps each
// single-value `(ret p)` block name to `p`, ready for `xa-air-h2l-fp-ev-bad`.
func xaWordU64ScanPuses(blocks any, b any, nb any, subst any, valtbl any, ucands any, kmap any, bpm any, er any, bad any, deps any, rets any, mat any, r1 any) any {
	if (b >= nb) {
		return []any{bad, deps, rets, mat, r1}
	} else {
		blk := alVecRef(blocks, b)
		bn := xaAirBlkName(blk)
		is := xaAirBlkInsts(blk)
		exitP := xaSbHasP(bn, er)
		bad1 := xaWordU64ScanPusesIs(
			is,
			0,
			alLen(is),
			subst,
			valtbl,
			ucands,
			kmap,
			func() any { if alTruthy(exitP) { return map[any]any{} }; return bad }(),
		)
		tm := xaAirBlkTerm(blk)
		targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		ret1 := (alEqual(top, "ret") &&
			pairp(targs) &&
			(alTail(targs) == nil) &&
			alEq(xaAirVOpTag(alHead(targs)), alSym("var")))
		rv := func() any { if alTruthy(ret1) { return xaAirH2lResolveVar(xaAirVOpArg1(alHead(targs)), subst, 0) }; return nil }()
		r := func() any {
			if (tm == nil) {
				return alCons(bad1, deps)
			} else if (alTruthy(ret1) && alTruthy(xaSbHasP(rv, ucands))) {
				return alCons(bad1, deps)
			} else if (alEqual(top, "jump") || alEqual(top, "br") || alEqual(top, "switch")) {
				return xaWordU64ScanTmOps(targs, subst, ucands, bpm, bad1, deps)
			} else {
				return alCons(xaWordU64MarkBox(targs, subst, ucands, bad1), deps)
			}
		}()
		bm := func() any { if alTruthy(exitP) { return alHead(r) }; return nil }()
		return xaWordU64ScanPuses(
			blocks,
			alWrap((b + 1)),
			nb,
			subst,
			valtbl,
			ucands,
			kmap,
			bpm,
			er,
			func() any { if alTruthy(exitP) { return bad }; return alHead(r) }(),
			alTail(r),
			func() any { if (alTruthy(ret1) && alTruthy(xaSbHasP(rv, ucands))) { return xaSbPut(rv, true, rets) }; return rets }(),
			func() any { if ((bm == nil) || (alLen(bm) == 0)) { return mat }; return xaSbPut(bn, mapKeys(bm), mat) }(),
			func() any { if (alTruthy(ret1) && alTruthy(xaSbHasP(rv, ucands))) { return xaSbPut(bn, rv, r1) }; return r1 }(),
		)
	}
}

// Scan instructions `insts[i..n-1]` for boxed uses of `ucands` (selected params are canonical `[0, 2^64-1]`, so
// `'u1`, `'u2`, `'b2f`, and `'push` arg 2 consume them unboxed, while `'iset` requires signed and counts as boxed).
func xaWordU64ScanPusesIs(insts any, i any, n any, subst any, valtbl any, ucands any, kmap any, bad any) any {
	if (i >= n) {
		return bad
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		dsts := xaAirInstDsts(ins)
		oargs := xaAirInstArgs(ins)
		args := xaAirH2lSubstOps(oargs, subst)
		ck := func() any {
			if (alEqual(op, "h.check") &&
				alTruthy(xaAirH2lCheckKnownP(xaAirVOpArg1(nth(0, args)), nth(1, args), kmap))) {
				return alSym("skip")
			} else {
				return xaWordU64ConsKind(op, args, dsts, xaAirInstAttrs(ins), valtbl)
			}
		}()
		boxOps := func() any {
			if (alEq(ck, alSym("skip")) ||
				alEq(ck, alSym("u1")) ||
				alEq(ck, alSym("u2")) ||
				alEq(ck, alSym("b2f"))) {
				return nil
			} else if alEq(ck, alSym("push")) {
				return []any{nth(1, oargs)}
			} else {
				return oargs
			}
		}()
		nbad := func() any { if (boxOps == nil) { return bad }; return xaWordU64MarkBox(boxOps, subst, ucands, bad) }()
		return xaWordU64ScanPusesIs(insts, alWrap((i + 1)), n, subst, valtbl, ucands, kmap, nbad)
	}
}

// Walk terminator operands of `jump`/`br`/`switch` tracking `ucands` edge dependencies and boxed uses.
func xaWordU64ScanTmOps(ops any, subst any, ucands any, bpm any, bad any, deps any) any {
	if (ops == nil) {
		return alCons(bad, deps)
	} else {
		o := alHead(ops)
		if (pairp(o) && alEq(alHead(o), alSym("blk-ref"))) {
			r := xaWordU64ScanEdgeDeps(nth(2, o), xaSbGetVal(nth(1, o), bpm), subst, ucands, bad, deps)
			return xaWordU64ScanTmOps(alTail(ops), subst, ucands, bpm, alHead(r), alTail(r))
		} else if (pairp(o) && alEq(alHead(o), alSym("sw-arm"))) {
			return xaWordU64ScanTmOps(alCons(nth(2, o), alTail(ops)), subst, ucands, bpm, bad, deps)
		} else {
			return xaWordU64ScanTmOps(
				alTail(ops),
				subst,
				ucands,
				bpm,
				xaWordU64MarkBox([]any{o}, subst, ucands, bad),
				deps,
			)
		}
	}
}

// Walk one `blk-ref` edge's arguments against target params `qs`, adding `p -> q` deps for `ucands`.
func xaWordU64ScanEdgeDeps(args any, qs any, subst any, ucands any, bad any, deps any) any {
	if (args == nil) {
		return alCons(bad, deps)
	} else {
		a := alHead(args)
		q := func() any { if pairp(qs) { return alHead(qs) }; return nil }()
		qnm := func() any { if pairp(q) { return nth(0, q) }; return nil }()
		if ((!(qnm == nil)) && alTruthy(xaSbHasP(qnm, ucands))) {
			rv := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaAirH2lResolveVar(xaAirVOpArg1(a), subst, 0) }; return nil }()
			nd := func() any { if ((!(rv == nil)) && alTruthy(xaSbHasP(rv, ucands))) { return xaSbPut(rv, alCons(qnm, xaSbGetVal(rv, deps)), deps) }; return deps }()
			return xaWordU64ScanEdgeDeps(alTail(args), alTail(qs), subst, ucands, bad, nd)
		} else {
			return xaWordU64ScanEdgeDeps(
				alTail(args),
				func() any { if pairp(qs) { return alTail(qs) }; return nil }(),
				subst,
				ucands,
				xaWordU64MarkBox([]any{a}, subst, ucands, bad),
				deps,
			)
		}
	}
}

// Filter exit-block `mat` lists (`bname -> list of params`) to only kept parameters in `kset`.
func xaWordU64FilterUmat(ks any, mat any, kset any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		bn := alHead(ks)
		ps := xaWordU64FilterNames(xaSbGetVal(bn, mat), kset, nil)
		return xaWordU64FilterUmat(
			alTail(ks),
			mat,
			kset,
			func() any { if (ps == nil) { return acc }; return xaSbPut(bn, ps, acc) }(),
		)
	}
}

// Keep elements of `ps` present in `kset`.
func xaWordU64FilterNames(ps any, kset any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaWordU64FilterNames(
			alTail(ps),
			kset,
			func() any { if alTruthy(xaSbHasP(alHead(ps), kset)) { return alCons(alHead(ps), acc) }; return acc }(),
		)
	}
}

// True when edge argument `a` entering a box-reaching parameter (`need`) preserves `eq` identity without a memo:
// fixnum constant (`< 2^60`, immediate), another kept param, or an elided canonical producer (not in `mb`).
// Rejects `>= 2^60` static BigInt constants and non-elided producers whose pre-existing heap box could be `eq`-compared.
func xaWordU64EqEdgeOkP(a any, subst any, canonSet any, kset any, mb any, valtbl any, blocks any, dkmap any) any {
	cc := xaWordU64ConstCanon(a, valtbl, blocks, dkmap)
	if alEq(cc, alSym("fix")) {
		return true
	} else if alEq(cc, alSym("big")) {
		return nil
	} else if (!(alEq(xaAirVOpTag(a), alSym("var")))) {
		return nil
	} else {
		rv := xaAirH2lResolveVar(xaAirVOpArg1(a), subst, 0)
		return alOr(
			xaSbHasP(rv, kset),
			func() any {
				return alAnd(xaSbHasP(rv, canonSet), func() any { return (!(alTruthy(xaSbHasP(rv, mb)))) })
			},
		)
	}
}

// True when every incoming edge at param index `j` passes an `eq`-safe argument.
func xaWordU64EqEdgesOk(edges any, j any, subst any, canonSet any, kset any, mb any, valtbl any, blocks any, dkmap any) any {
	if (edges == nil) {
		return true
	} else if alTruthy(xaWordU64EqEdgeOkP(
		nth(j, alTail(alHead(edges))),
		subst,
		canonSet,
		kset,
		mb,
		valtbl,
		blocks,
		dkmap,
	)) {
		return xaWordU64EqEdgesOk(alTail(edges), j, subst, canonSet, kset, mb, valtbl, blocks, dkmap)
	} else {
		return nil
	}
}

// Prune any parameter in `need` (kept params reaching a box event) that receives an edge violating `eq`-identity.
func xaWordU64EqPruneBlks(blocks any, b any, nb any, emap any, subst any, canonSet any, need any, kset any, mb any, valtbl any, dkmap any, chg any) any {
	if (b >= nb) {
		return alCons(kset, chg)
	} else {
		blk := alVecRef(blocks, b)
		ps := xaAirBlkParams(blk)
		edges := xaSbGetVal(xaAirBlkName(blk), emap)
		r := func() any { if (pairp(ps) && pairp(edges)) { return xaWordU64EqPrunePs(ps, 0, edges, subst, canonSet, need, kset, mb, valtbl, blocks, dkmap, chg) }; return alCons(kset, chg) }()
		return xaWordU64EqPruneBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			emap,
			subst,
			canonSet,
			need,
			alHead(r),
			mb,
			valtbl,
			dkmap,
			alTail(r),
		)
	}
}

// Check parameters of one block against `need` and `eq`-safety.
func xaWordU64EqPrunePs(ps any, j any, edges any, subst any, canonSet any, need any, kset any, mb any, valtbl any, blocks any, dkmap any, chg any) any {
	if (ps == nil) {
		return alCons(kset, chg)
	} else {
		pnm := nth(0, alHead(ps))
		if ((!(alTruthy(xaSbHasP(pnm, need)))) ||
			(!(alTruthy(xaSbHasP(pnm, kset)))) ||
			alTruthy(xaWordU64EqEdgesOk(edges, j, subst, canonSet, kset, mb, valtbl, blocks, dkmap))) {
			return xaWordU64EqPrunePs(
				alTail(ps),
				alWrap((j + 1)),
				edges,
				subst,
				canonSet,
				need,
				kset,
				mb,
				valtbl,
				blocks,
				dkmap,
				chg,
			)
		} else {
			return xaWordU64EqPrunePs(
				alTail(ps),
				alWrap((j + 1)),
				edges,
				subst,
				canonSet,
				need,
				alDel(kset, pnm),
				mb,
				valtbl,
				blocks,
				dkmap,
				true,
			)
		}
	}
}

// Iterate `must-box` + `eq`-identity pruning to fixpoint; returns `(kset . mb)`.
func xaWordU64EqFix(blocks any, nb any, emap any, subst any, defBlk any, canonSet any, signedSet any, kmap any, bpm any, valtbl any, dkmap any, deps any, rets any, mat any, mbox any, kset any) any {
	mb := xaWordU64ScanElide(
		blocks,
		0,
		nb,
		valtbl,
		subst,
		defBlk,
		canonSet,
		signedSet,
		kmap,
		kset,
		bpm,
		mbox,
	)
	need0 := xaAirH2lFpMatCands(mapKeys(mat), mat, rets)
	need := func() any {
		if (alLen(kset) == 0) {
			return map[any]any{}
		} else {
			return xaAirH2lFpMemoFix(
				mapKeys(kset),
				deps,
				kset,
				xaAirH2lFpOnlyKept(mapKeys(need0), kset, map[any]any{}),
			)
		}
	}()
	pr := func() any { if (alLen(need) == 0) { return alCons(kset, nil) }; return xaWordU64EqPruneBlks(blocks, 1, nb, emap, subst, canonSet, need, kset, mb, valtbl, dkmap, nil) }()
	if alTruthy(alTail(pr)) {
		return xaWordU64EqFix(
			blocks,
			nb,
			emap,
			subst,
			defBlk,
			canonSet,
			signedSet,
			kmap,
			bpm,
			valtbl,
			dkmap,
			deps,
			rets,
			mat,
			mbox,
			xaAirH2lFpPruneFix(deps, alHead(pr)),
		)
	} else {
		return alCons(kset, mb)
	}
}

// Assign fresh raw `i64` parameter names for every selected `u64` parameter in `names`; returns `(uconv . st)`.
func xaWordU64ParamNames(names any, uconv any, st any) any {
	if (names == nil) {
		return alCons(uconv, st)
	} else {
		rr := xaAirH2lFreshVal(st)
		return xaWordU64ParamNames(alTail(names), xaSbPut(alHead(names), alHead(rr), uconv), alTail(rr))
	}
}

// Mark a `u64` consumer operand as `must-box` if it crosses back across blocks (`db > b`), aliases differently,
// or lacks the required domain set (`req-set`: `canon-set` for `bits->f64`, `signed-set` for `i64-vec-set`, else nil).
func xaWordU64MarkArg(opnd any, origOp any, b any, defBlk any, reqSet any, mustBox any) any {
	mb0 := func() any {
		if (alEq(xaAirVOpTag(origOp), alSym("var")) &&
			((!(alEq(xaAirVOpTag(opnd), alSym("var")))) ||
				(!(alEqual(xaAirVOpArg1(origOp), xaAirVOpArg1(opnd)))))) {
			return xaSbPut(xaAirVOpArg1(origOp), true, mustBox)
		} else {
			return mustBox
		}
	}()
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return mb0
	} else {
		vn := xaAirVOpArg1(opnd)
		db := xaSbGetVal(vn, defBlk)
		if ((db == nil) || (db > b) || ((!(reqSet == nil)) && (!(alTruthy(xaSbHasP(vn, reqSet)))))) {
			return xaSbPut(vn, true, mb0)
		} else {
			return mb0
		}
	}
}

// Scan all instructions & terminators of `blocks[b..nb-1]` to compute `must-box` for `u64` box elision.
func xaWordU64ScanElide(blocks any, b any, nb any, valtbl any, subst any, defBlk any, canonSet any, signedSet any, kmap any, uconv any, bpm any, mustBox any) any {
	if (b >= nb) {
		return mustBox
	} else {
		blk := alVecRef(blocks, b)
		is := xaAirBlkInsts(blk)
		mb1 := xaWordU64ScanElideIs(
			is,
			0,
			alLen(is),
			b,
			valtbl,
			subst,
			defBlk,
			canonSet,
			signedSet,
			kmap,
			mustBox,
		)
		tm := xaAirBlkTerm(blk)
		mb2 := func() any {
			if (tm == nil) {
				return mb1
			} else if (alLen(uconv) == 0) {
				return xaAirH2lMarkVarsStk(xaAirTermArgs(tm), subst, mb1)
			} else {
				return xaAirH2lFpMarkTerm(xaAirTermArgs(tm), b, subst, defBlk, uconv, bpm, mb1)
			}
		}()
		return xaWordU64ScanElide(
			blocks,
			alWrap((b + 1)),
			nb,
			valtbl,
			subst,
			defBlk,
			canonSet,
			signedSet,
			kmap,
			uconv,
			bpm,
			mb2,
		)
	}
}

// Scan one block's instructions `insts[i..n-1]` for non-`u64` or domain-mismatched uses of box-elidable producers.
func xaWordU64ScanElideIs(insts any, i any, n any, b any, valtbl any, subst any, defBlk any, canonSet any, signedSet any, kmap any, mustBox any) any {
	if (i >= n) {
		return mustBox
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		dsts := xaAirInstDsts(ins)
		oargs := xaAirInstArgs(ins)
		args := xaAirH2lSubstOps(oargs, subst)
		ck := func() any {
			if (alEqual(op, "h.check") &&
				alTruthy(xaAirH2lCheckKnownP(xaAirVOpArg1(nth(0, args)), nth(1, args), kmap))) {
				return alSym("skip")
			} else {
				return xaWordU64ConsKind(op, args, dsts, xaAirInstAttrs(ins), valtbl)
			}
		}()
		nmb := func() any {
			if alEq(ck, alSym("skip")) {
				return mustBox
			} else if alEq(ck, alSym("u1")) {
				return xaWordU64MarkArg(nth(1, args), nth(1, oargs), b, defBlk, nil, mustBox)
			} else if alEq(ck, alSym("b2f")) {
				return xaWordU64MarkArg(nth(1, args), nth(1, oargs), b, defBlk, canonSet, mustBox)
			} else if alEq(ck, alSym("u2")) {
				return xaWordU64MarkArg(
					nth(2, args),
					nth(2, oargs),
					b,
					defBlk,
					nil,
					xaWordU64MarkArg(nth(1, args), nth(1, oargs), b, defBlk, nil, mustBox),
				)
			} else if alEq(ck, alSym("push")) {
				return xaWordU64MarkArg(
					nth(2, args),
					nth(2, oargs),
					b,
					defBlk,
					nil,
					xaAirH2lMarkVarsStk([]any{nth(1, oargs)}, subst, mustBox),
				)
			} else if alEq(ck, alSym("iset")) {
				return xaWordU64MarkArg(
					nth(3, args),
					nth(3, oargs),
					b,
					defBlk,
					signedSet,
					xaAirH2lMarkVarsStk([]any{nth(1, oargs), nth(2, oargs)}, subst, mustBox),
				)
			} else {
				return xaAirH2lMarkVarsStk(oargs, subst, mustBox)
			}
		}()
		return xaWordU64ScanElideIs(
			insts,
			alWrap((i + 1)),
			n,
			b,
			valtbl,
			subst,
			defBlk,
			canonSet,
			signedSet,
			kmap,
			nmb,
		)
	}
}

// Resolve exit-region box events without memo parameters: unlike f64, u64 params carry no memo box, so every
// `p -> q` edge in `er` propagates unboxed ancestry (empty `mat` to `fp-rdeps`) and any clashing final-region
// candidate also stays boxed (empty `ercs` to `fp-mat-bad`).
func xaWordU64EvBad(us any, mat any, r1 any, blocks any, nb any, blkidx any, bpm any, er any, subst any, cands any, pdef any, bad any) any {
	es := xaAirH2lFpEdges(blocks, 0, nb, subst, nil)
	ncap := xaAirH2lFpSetAdd(mapKeys(pdef), xaAirH2lFpSetAdd(mapKeys(cands), map[any]any{}))
	cb := xaAirH2lFpCandBlks(
		blocks,
		0,
		nb,
		cands,
		er,
		xaAirH2lMergeMaps(mapKeys(pdef), pdef, map[any]any{}),
		map[any]any{},
	)
	anc := xaAirH2lFpAncMap(
		xaAirH2lFpEvsOf(us, mat, r1, nil),
		xaAirH2lFpRdeps(es, bpm, er, cands, ncap, map[any]any{}, map[any]any{}),
		map[any]any{},
	)
	al := xaAirH2lFpAlFix(
		es,
		bpm,
		er,
		cands,
		ncap,
		alHead(cb),
		blkidx,
		nth(2, xaAirOptBlksPri(blocks, blkidx)),
		map[any]any{},
	)
	return xaAirH2lFpMatBad(
		us,
		mat,
		r1,
		anc,
		al,
		cands,
		map[any]any{},
		blocks,
		blkidx,
		er,
		alCons(bad, map[any]any{}),
	)
}

// Analyze one AIR-H function for `u64` block-parameter unboxing and producer box elision; installs `elide-u64`
// and `u64map` seed on `st` and returns `(up . st1)` where `up` is `(uconv bpm umat)` or nil.
func xaWordU64Init(blocks any, nb any, blkidx any, escan any, kmap any, subst any, valtbl any, dkmap any, hasReg any, fpConv any, st any) any {
	if (!(alTruthy(xaWordU64HasCallBlks(blocks, 0, nb)))) {
		return alCons(nil, st)
	} else {
		pi := xaWordU64ScanProds(
			blocks,
			0,
			nb,
			subst,
			kmap,
			valtbl,
			map[any]any{},
			map[any]any{},
			nil,
			map[any]any{},
		)
		defBlk := nth(0, pi)
		canonSet := nth(1, pi)
		cands := nth(2, pi)
		signedSet := nth(3, pi)
		bpm := xaAirH2lFpBparams(blocks, 0, nb, map[any]any{})
		uc0 := func() any { if alTruthy(hasReg) { return map[any]any{} }; return xaWordU64ParamCands(blocks, 1, nb, alHead(escan), alTail(escan), fpConv, map[any]any{}) }()
		uc1 := func() any { if (alLen(uc0) == 0) { return uc0 }; return xaWordU64EdgeFix(blocks, nb, alHead(escan), subst, defBlk, canonSet, uc0, valtbl, dkmap) }()
		sr := func() any {
			if (alLen(uc1) == 0) {
				return []any{map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}}
			} else {
				er := xaAirH2lFpEr(blocks, nb, alTail(escan), map[any]any{})
				ur := xaWordU64ScanPuses(
					blocks,
					0,
					nb,
					subst,
					valtbl,
					uc1,
					kmap,
					bpm,
					er,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
				)
				mat := nth(3, ur)
				r1 := nth(4, ur)
				us := mapKeys(xaAirH2lFpSetAdd(mapKeys(r1), xaAirH2lFpSetAdd(mapKeys(mat), map[any]any{})))
				bm := func() any { if (us == nil) { return alCons(nth(0, ur), map[any]any{}) }; return xaWordU64EvBad(us, mat, r1, blocks, nb, blkidx, bpm, er, subst, uc1, defBlk, nth(0, ur)) }()
				k0 := xaAirH2lFpPruneFix(
					nth(1, ur),
					xaAirH2lFpKeep(mapKeys(uc1), alHead(bm), nth(1, ur), map[any]any{}),
				)
				return []any{k0, nth(1, ur), nth(2, ur), mat, alTail(bm)}
			}
		}()
		eqr := xaWordU64EqFix(
			blocks,
			nb,
			alHead(escan),
			subst,
			defBlk,
			canonSet,
			signedSet,
			kmap,
			bpm,
			valtbl,
			dkmap,
			nth(1, sr),
			nth(2, sr),
			nth(3, sr),
			nth(4, sr),
			nth(0, sr),
		)
		kset := alHead(eqr)
		mb := alTail(eqr)
		umat := func() any { if (alLen(kset) == 0) { return map[any]any{} }; return xaWordU64FilterUmat(mapKeys(nth(3, sr)), nth(3, sr), kset, map[any]any{}) }()
		elide := xaAirH2lBuildElideSet(cands, mb, map[any]any{})
		st1 := xaAirH2lStSetElideu64(st, elide)
		if (alLen(kset) == 0) {
			return alCons(nil, st1)
		} else {
			nr := xaWordU64ParamNames(mapKeys(kset), map[any]any{}, st1)
			uconv := alHead(nr)
			st2 := xaAirH2lStSetU64map(alTail(nr), uconv)
			return alCons([]any{uconv, bpm, umat}, st2)
		}
	}
}

// Replace selected `u64` block parameters in `ps` with their raw `i64` parameter names.
func xaWordU64BlockParams(ps any, uconv any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		raw := xaSbGetVal(nth(0, p), uconv)
		return xaWordU64BlockParams(
			alTail(ps),
			uconv,
			alCons(func() any { if (raw == nil) { return p }; return []any{raw, "i64", nil} }(), acc),
		)
	}
}

// Helper for `xa-air-h2l-blks-loop`: apply both `fp` and `up` block parameter rewrites, open block `bname`,
// and run exit-block materializations. Returns `(list st1 bvt)`.
func xaWordU64BlkSetup(bname any, bparams0 any, battrs any, b any, fp any, up any, seed any, valtbl any, st any) any {
	bp1 := func() any { if (fp == nil) { return bparams0 }; return xaAirH2lFpBlockParams(bparams0, nth(0, fp), nil, nil) }()
	bp2 := func() any { if (up == nil) { return bp1 }; return xaWordU64BlockParams(bp1, nth(0, up), nil) }()
	st0 := xaAirH2lOpenBlk(bname, bp2, battrs, xaAirH2lVsEnter(b, st))
	st1a := func() any { if (b == 0) { return xaAirH2lStSetF64map(st0, seed) }; return st0 }()
	fmats := func() any { if (fp == nil) { return nil }; return xaSbGetVal(bname, nth(3, fp)) }()
	st1b := func() any { if (fmats == nil) { return st1a }; return xaAirH2lFpMatBlk(fmats, nth(0, fp), st1a) }()
	umats := func() any { if (up == nil) { return nil }; return xaSbGetVal(bname, nth(2, up)) }()
	st1 := func() any { if (umats == nil) { return st1b }; return xaWordU64MatBlk(umats, nth(0, up), st1b) }()
	bvt1 := func() any { if (fmats == nil) { return valtbl }; return xaAirH2lFpMatVt(fmats, xaAirH2lStSubst(st1), valtbl) }()
	bvt := func() any { if (umats == nil) { return bvt1 }; return xaAirH2lFpMatVt(umats, xaAirH2lStSubst(st1), bvt1) }()
	return []any{st1, bvt}
}

// Materialize each `u64` parameter in `ps` once at the top of an exit block via `rt_w1d_u64_to_val`.
func xaWordU64MatBlk(ps any, uconv any, st any) any {
	if (ps == nil) {
		return st
	} else {
		p := alHead(ps)
		raw := xaSbGetVal(p, uconv)
		if (raw == nil) {
			return xaWordU64MatBlk(alTail(ps), uconv, st)
		} else {
			br := xaAirH2lEmitFresh(
				"val",
				"call.rt",
				[]any{[]any{alSym("imm-sym"), "rt_w1d_u64_to_val"}, []any{alSym("var"), raw}},
				st,
			)
			st1 := xaAirH2lStSetSubst(alTail(br), xaSbPut(p, alHead(br), xaAirH2lStSubst(alTail(br))))
			st2 := xaAirH2lStSetU64map(st1, xaSbPut(alHead(br), raw, xaAirH2lStU64map(st1)))
			return xaWordU64MatBlk(alTail(ps), uconv, st2)
		}
	}
}

// Produce a raw `i64` SSA variable for edge argument `a` entering an unboxed `u64` block parameter.
func xaWordU64EdgeArg(a any, uconv any, valtbl any, blocks any, st any) any {
	uv := func() any {
		if alEq(xaAirVOpTag(a), alSym("var")) {
			c := xaSbGetVal(xaAirVOpArg1(a), uconv)
			if (!(c == nil)) {
				return c
			} else {
				return xaWordU64Lookup(a, st)
			}
		} else {
			return nil
		}
	}()
	if (!(uv == nil)) {
		return alCons([]any{alSym("var"), uv}, st)
	} else {
		ci := xaWordU64ConstI64(a, valtbl, blocks, xaAirH2lStDkmap(st))
		if pairp(ci) {
			vr := xaAirH2lEmitFresh(
				"i64",
				"l.add",
				[]any{[]any{alSym("imm-i"), alTail(ci)}, []any{alSym("imm-i"), 0}},
				st,
			)
			return alCons([]any{alSym("var"), alHead(vr)}, alTail(vr))
		} else {
			ur := xaWordU64UnboxOp(a, a, xaAirH2lStKmap(st), valtbl, blocks, st)
			if alEq(xaAirVOpTag(alHead(ur)), alSym("var")) {
				return ur
			} else {
				vr := xaAirH2lEmitFresh("i64", "l.add", []any{alHead(ur), []any{alSym("imm-i"), 0}}, alTail(ur))
				return alCons([]any{alSym("var"), alHead(vr)}, alTail(vr))
			}
		}
	}
}

// Rewrite edge arguments `args` against original block parameters `qs` for selected `u64` params.
func xaWordU64EdgeArgs(args any, qs any, uconv any, valtbl any, blocks any, acc any, st any) any {
	if (args == nil) {
		return alCons(reverse(acc), st)
	} else {
		a := alHead(args)
		q := func() any { if pairp(qs) { return alHead(qs) }; return nil }()
		if (pairp(q) && alTruthy(xaSbHasP(nth(0, q), uconv))) {
			r := xaWordU64EdgeArg(a, uconv, valtbl, blocks, st)
			return xaWordU64EdgeArgs(
				alTail(args),
				alTail(qs),
				uconv,
				valtbl,
				blocks,
				alCons(alHead(r), acc),
				alTail(r),
			)
		} else {
			return xaWordU64EdgeArgs(
				alTail(args),
				func() any { if pairp(qs) { return alTail(qs) }; return nil }(),
				uconv,
				valtbl,
				blocks,
				alCons(a, acc),
				st,
			)
		}
	}
}

// Rewrite terminator operands `ops` targeting blocks with unboxed `u64` parameters.
func xaWordU64TermOps(ops any, uconv any, bpm any, valtbl any, blocks any, acc any, st any) any {
	if (ops == nil) {
		return alCons(reverse(acc), st)
	} else {
		o := alHead(ops)
		if (pairp(o) && alEq(alHead(o), alSym("blk-ref"))) {
			r := xaWordU64EdgeArgs(nth(2, o), xaSbGetVal(nth(1, o), bpm), uconv, valtbl, blocks, nil, st)
			return xaWordU64TermOps(
				alTail(ops),
				uconv,
				bpm,
				valtbl,
				blocks,
				alCons([]any{alSym("blk-ref"), nth(1, o), alHead(r)}, acc),
				alTail(r),
			)
		} else if (pairp(o) &&
			alEq(alHead(o), alSym("sw-arm")) &&
			pairp(nth(2, o)) &&
			alEq(alHead(nth(2, o)), alSym("blk-ref"))) {
			b := nth(2, o)
			r := xaWordU64EdgeArgs(nth(2, b), xaSbGetVal(nth(1, b), bpm), uconv, valtbl, blocks, nil, st)
			return xaWordU64TermOps(
				alTail(ops),
				uconv,
				bpm,
				valtbl,
				blocks,
				alCons([]any{alSym("sw-arm"), nth(1, o), []any{alSym("blk-ref"), nth(1, b), alHead(r)}}, acc),
				alTail(r),
			)
		} else {
			return xaWordU64TermOps(alTail(ops), uconv, bpm, valtbl, blocks, alCons(o, acc), st)
		}
	}
}

// Close block with terminator `term` honoring both `fp` (unboxed f64 params) and `up` (unboxed u64 params).
func xaWordU64CloseBoth(term any, fp any, up any, valtbl any, blocks any, st any) any {
	if (term == nil) {
		return xaAirH2lCloseBlk(term, st)
	} else if (up == nil) {
		if (fp == nil) {
			return xaAirH2lCloseBlk(term, st)
		} else {
			return xaAirH2lFpClose(term, nth(0, fp), nth(2, fp), st)
		}
	} else {
		uconv := nth(0, up)
		ubpm := nth(1, up)
		top := alStr(xaAirTermOp(term))
		targs := xaAirTermArgs(term)
		src := xaAirTermSrc(term)
		tattrs := xaAirTermAttrs(term)
		uraw := func() any {
			if (alEqual(top, "ret") &&
				pairp(targs) &&
				(alTail(targs) == nil) &&
				alEq(xaAirVOpTag(alHead(targs)), alSym("var"))) {
				return xaSbGetVal(xaAirVOpArg1(alHead(targs)), uconv)
			} else {
				return nil
			}
		}()
		if (!(uraw == nil)) {
			br := xaAirH2lEmitFresh(
				"val",
				"call.rt",
				[]any{[]any{alSym("imm-sym"), "rt_w1d_u64_to_val"}, []any{alSym("var"), uraw}},
				st,
			)
			return xaAirH2lCloseBlk(
				xaAirMkTerm("ret", []any{[]any{alSym("var"), alHead(br)}}, src, tattrs),
				alTail(br),
			)
		} else if (alEqual(top, "jump") || alEqual(top, "br") || alEqual(top, "switch")) {
			r := xaWordU64TermOps(targs, uconv, ubpm, valtbl, blocks, nil, st)
			t1 := xaAirMkTerm(xaAirTermOp(term), alHead(r), src, tattrs)
			if (fp == nil) {
				return xaAirH2lCloseBlk(t1, alTail(r))
			} else {
				return xaAirH2lFpClose(t1, nth(0, fp), nth(2, fp), alTail(r))
			}
		} else {
			if (fp == nil) {
				return xaAirH2lCloseBlk(term, st)
			} else {
				return xaAirH2lFpClose(term, nth(0, fp), nth(2, fp), st)
			}
		}
	}
}

// Obtain a raw `i64` operand (`(var r)` or `(imm-i c)`) for `u64` argument `x-op`: reuses `u64map` (0 insns),
// compile-time integer constant (0 insns), proven fixnum (`sar 3`, 1 insn), or tag-0 fast path + cold
// `rt_w1d_val_to_low_u64`. Returns `(operand . st)`.
func xaWordU64UnboxOp(xOp any, origOp any, kmap any, valtbl any, blocks any, st any) any {
	uv := xaWordU64Lookup(xOp, st)
	if (!(uv == nil)) {
		return alCons([]any{alSym("var"), uv}, st)
	} else {
		ci := xaWordU64ConstI64(xOp, valtbl, blocks, xaAirH2lStDkmap(st))
		if pairp(ci) {
			return alCons([]any{alSym("imm-i"), alTail(ci)}, st)
		} else if (alTruthy(xaAirH2lOpIsKindP(origOp, kmap, "fix")) ||
			alTruthy(xaAirH2lOpIsKindP(xOp, kmap, "fix")) ||
			alTruthy(xaAirH2lOpKnownFixP(xOp, valtbl, blocks))) {
			wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{xOp}, st)
			sr := xaAirH2lEmitFresh(
				"i64",
				"l.sar",
				[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 3}},
				alTail(wr),
			)
			return alCons([]any{alSym("var"), alHead(sr)}, alTail(sr))
		} else {
			src := xaAirH2lStSrc(st)
			brf := xaAirH2lFreshBlk(st)
			brs := xaAirH2lFreshBlk(alTail(brf))
			brj := xaAirH2lFreshBlk(alTail(brs))
			jv := xaAirH2lFreshVal(alTail(brj))
			wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{xOp}, alTail(jv))
			tg := xaAirH2lEmitFresh(
				"i64",
				"l.and",
				[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
				alTail(wr),
			)
			is0 := xaAirH2lEmitFresh(
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), alHead(tg)}, []any{alSym("imm-i"), 0}},
				alTail(tg),
			)
			s1 := xaAirH2lCloseBlk(
				xaAirH2lBrTerm(alHead(is0), alHead(brf), nil, alHead(brs), nil, src),
				alTail(is0),
			)
			sr := xaAirH2lEmitFresh(
				"i64",
				"l.sar",
				[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 3}},
				xaAirH2lOpenBlk(alHead(brf), nil, nil, s1),
			)
			s2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(brj), []any{alHead(sr)}, src), alTail(sr))
			cr := xaAirH2lEmitFresh(
				"i64",
				"call.rt",
				[]any{[]any{alSym("imm-sym"), "rt_w1d_val_to_low_u64"}, xOp},
				xaAirH2lOpenBlk(alHead(brs), nil, []any{"cold"}, s2),
			)
			s3 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(brj), []any{alHead(cr)}, src), alTail(cr))
			return alCons([]any{alSym("var"), alHead(jv)}, xaAirH2lOpenBlk(alHead(brj), []any{[]any{alHead(jv), "i64", nil}}, nil, s3))
		}
	}
}

// Ensure `opnd` is an `i64` variable (materializing an immediate once if needed for ops requiring a `var`).
func xaWordU64AsVar(opnd any, st any) any {
	if alEq(xaAirVOpTag(opnd), alSym("var")) {
		return alCons(xaAirVOpArg1(opnd), st)
	} else {
		return xaAirH2lEmitFresh("i64", "l.add", []any{opnd, []any{alSym("imm-i"), 0}}, st)
	}
}

// Record raw `i64` `rvar` in `u64map` under `dst` and skip boxing when `dst` is in `elide-u64`; else box to
// fixnum (when `fix-safe-p` guarantees `< 2^60`), signed `rt_w1d_i64_to_val`, or unsigned `rt_w1d_u64_to_val`.
func xaWordU64BoxTo(rvar any, dst any, fixSafeP any, signedP any, st any) any {
	st1 := xaWordU64PutMap(dst, rvar, signedP, st)
	if alTruthy(xaSbHasP(dst, xaAirH2lStElideu64(st1))) {
		return st1
	} else if alTruthy(fixSafeP) {
		sh := xaAirH2lEmitFresh(
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), rvar}, []any{alSym("imm-i"), 3}},
			st1,
		)
		return xaAirH2lEmitDst(
			dst,
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(sh)}},
			[]any{[]any{"tag0", true}},
			alTail(sh),
		)
	} else {
		rt := func() any { if alTruthy(signedP) { return "rt_w1d_i64_to_val" }; return "rt_w1d_u64_to_val" }()
		return xaAirH2lEmitDst(
			dst,
			"val",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), rt}, []any{alSym("var"), rvar}},
			nil,
			st1,
		)
	}
}

// True when `rt_b_u64_*` binary op `lop` on raw operands `oa`, `ob` provably yields a result in `[0, 2^60 - 1]`.
func xaWordU64BinFixsafeP(lop any, oa any, ob any) any {
	if (alEqual(lop, "l.and") && alEq(xaAirVOpTag(ob), alSym("imm-i"))) {
		m := xaAirVOpArg1(ob)
		return ((m >= 0) && (m < 1152921504606846976))
	} else if (alEqual(lop, "l.shr") && alEq(xaAirVOpTag(ob), alSym("imm-i"))) {
		k := alMod(xaAirVOpArg1(ob), 64)
		return (k >= 4)
	} else {
		return nil
	}
}

// Emit inline 64-bit rotate (`rotl-p` = left, else right): constant count `1..63` emits the exact 3-instruction
// `l.shl`/`l.shr`/`l.or` idiom matched to 1-insn `ror`/`EXTR`/`i64.rotl` on x86-64, AArch64 and Wasm32.
func xaWordU64EmitRot(oa any, ob any, rotlP any, dst any, st any) any {
	if alEq(xaAirVOpTag(ob), alSym("imm-i")) {
		k0 := alMod(xaAirVOpArg1(ob), 64)
		k := func() any { if alTruthy(rotlP) { return k0 }; return alMod((64 - k0), 64) }()
		if (k == 0) {
			vr := xaWordU64AsVar(oa, st)
			return xaWordU64BoxTo(alHead(vr), dst, nil, nil, alTail(vr))
		} else {
			vr := xaWordU64AsVar(oa, st)
			xv := []any{alSym("var"), alHead(vr)}
			s1 := xaAirH2lEmitFresh("i64", "l.shl", []any{xv, []any{alSym("imm-i"), k}}, alTail(vr))
			s2 := xaAirH2lEmitFresh(
				"i64",
				"l.shr",
				[]any{xv, []any{alSym("imm-i"), alWrap((64 - k))}},
				alTail(s1),
			)
			or1 := xaAirH2lEmitFresh(
				"i64",
				"l.or",
				[]any{[]any{alSym("var"), alHead(s1)}, []any{alSym("var"), alHead(s2)}},
				alTail(s2),
			)
			return xaWordU64BoxTo(alHead(or1), dst, nil, nil, alTail(or1))
		}
	} else {
		vr := xaWordU64AsVar(oa, st)
		xv := []any{alSym("var"), alHead(vr)}
		k1 := xaAirH2lEmitFresh("i64", "l.and", []any{ob, []any{alSym("imm-i"), 63}}, alTail(vr))
		nk := xaAirH2lEmitFresh(
			"i64",
			"l.sub",
			[]any{[]any{alSym("imm-i"), 0}, []any{alSym("var"), alHead(k1)}},
			alTail(k1),
		)
		s1 := xaAirH2lEmitFresh(
			"i64",
			func() any { if alTruthy(rotlP) { return "l.shl" }; return "l.shr" }(),
			[]any{xv, []any{alSym("var"), alHead(k1)}},
			alTail(nk),
		)
		s2 := xaAirH2lEmitFresh(
			"i64",
			func() any { if alTruthy(rotlP) { return "l.shr" }; return "l.shl" }(),
			[]any{xv, []any{alSym("var"), alHead(nk)}},
			alTail(s1),
		)
		or1 := xaAirH2lEmitFresh(
			"i64",
			"l.or",
			[]any{[]any{alSym("var"), alHead(s1)}, []any{alSym("var"), alHead(s2)}},
			alTail(s2),
		)
		return xaWordU64BoxTo(alHead(or1), dst, nil, nil, alTail(or1))
	}
}

// Emit inline unsigned 64-bit div/rem (`l.udiv` / `l.urem`) with explicit `div0` trap unless divisor is a nonzero const.
func xaWordU64EmitUdiv(lop any, oa any, ob any, dst any, st any) any {
	if (alEq(xaAirVOpTag(ob), alSym("imm-i")) && (!(xaAirVOpArg1(ob) == 0))) {
		rr := xaAirH2lEmitFresh("i64", lop, []any{oa, ob}, st)
		return xaWordU64BoxTo(alHead(rr), dst, nil, nil, alTail(rr))
	} else {
		src := xaAirH2lStSrc(st)
		nz := xaAirH2lEmitFresh("b1", "l.ne", []any{ob, []any{alSym("imm-i"), 0}}, st)
		bro := xaAirH2lFreshBlk(alTail(nz))
		brt := xaAirH2lEnsureTypeTrapBlk("div0", src, alTail(bro))
		st1 := func() any {
			__th_1 := alTail(brt)
			__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(nz), alHead(bro), nil, alHead(brt), nil, src), __th_1)
			__th_3 := xaAirH2lFinishLocalTrapBlk("div0", alHead(brt), src, __th_2)
			return xaAirH2lOpenBlk(alHead(bro), nil, nil, __th_3)
		}()
		rr := xaAirH2lEmitFresh("i64", lop, []any{oa, ob}, st1)
		return xaWordU64BoxTo(alHead(rr), dst, nil, nil, alTail(rr))
	}
}

// True when `call.rt` site `cname` is a `u64` builtin lowered inline by `xa-word-u64-emit`.
func xaWordU64CallP(cname any, args any, dst any, valtbl any) any {
	return alAnd(
		(!(dst == nil)),
		func() any {
			return alOr(
				alAnd(
					xaWordU64Rt1P(cname),
					func() any {
						return ((xaListLen(args) == 2) && alEqual(xaAirVOpType(nth(1, args), valtbl), "val"))
					},
				),
				func() any {
					return alAnd(
						xaWordU64Rt2P(cname),
						func() any {
							return ((xaListLen(args) == 3) &&
								alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
								alEqual(xaAirVOpType(nth(2, args), valtbl), "val"))
						},
					)
				},
			)
		},
	)
}

// Lower any inline `u64` builtin (`u64`, `u64->i64`, `u64+`..`u64>=`) directly to native AIR-L `i64` ops.
func xaWordU64Emit(cname any, args any, origArgs any, kmap any, valtbl any, blocks any, dst any, st any) any {
	if alTruthy(xaWordU64Rt1P(cname)) {
		ra := xaWordU64UnboxOp(nth(1, args), nth(1, origArgs), kmap, valtbl, blocks, st)
		oa := alHead(ra)
		st1 := alTail(ra)
		if alEqual(cname, "rt_b_u64") {
			if (alEq(xaAirVOpTag(oa), alSym("imm-i")) &&
				(xaAirVOpArg1(oa) >= 0) &&
				(xaAirVOpArg1(oa) <= 1152921504606846975) &&
				(!(alTruthy(xaSbHasP(dst, xaAirH2lStElideu64(st1)))))) {
				return xaAirH2lEmitDst(dst, "val", "h.const", []any{oa}, nil, st1)
			} else {
				vr := xaWordU64AsVar(oa, st1)
				return xaWordU64BoxTo(alHead(vr), dst, nil, nil, alTail(vr))
			}
		} else if alEqual(cname, "rt_b_u64_to_i64") {
			if (alEq(xaAirVOpTag(oa), alSym("imm-i")) &&
				alTruthy(xaAirLFixnumFits(xaAirVOpArg1(oa))) &&
				(!(alTruthy(xaSbHasP(dst, xaAirH2lStElideu64(st1)))))) {
				return xaAirH2lEmitDst(dst, "val", "h.const", []any{oa}, nil, st1)
			} else {
				vr := xaWordU64AsVar(oa, st1)
				return xaWordU64BoxTo(alHead(vr), dst, nil, true, alTail(vr))
			}
		} else if alEqual(cname, "rt_b_u64_not") {
			rr := xaAirH2lEmitFresh("i64", "l.not", []any{oa}, st1)
			return xaWordU64BoxTo(alHead(rr), dst, nil, nil, alTail(rr))
		} else {
			rr := xaAirH2lEmitFresh("i64", "l.bswap", []any{oa}, st1)
			return xaWordU64BoxTo(alHead(rr), dst, nil, nil, alTail(rr))
		}
	} else {
		ra := xaWordU64UnboxOp(nth(1, args), nth(1, origArgs), kmap, valtbl, blocks, st)
		rb := xaWordU64UnboxOp(nth(2, args), nth(2, origArgs), kmap, valtbl, blocks, alTail(ra))
		oa0 := alHead(ra)
		ob0 := alHead(rb)
		st2 := alTail(rb)
		blop := xaWordU64BinLop(cname)
		clop := xaWordU64CmpLop(cname)
		if (!(blop == nil)) {
			comm := xaStrIn(blop, "l.add", "l.mul", "l.umulh", "l.and", "l.or", "l.xor")
			sw := alAnd(
				comm,
				func() any {
					return (alEq(xaAirVOpTag(oa0), alSym("imm-i")) && (!(alEq(xaAirVOpTag(ob0), alSym("imm-i")))))
				},
			)
			oa := func() any { if alTruthy(sw) { return ob0 }; return oa0 }()
			ob := func() any { if alTruthy(sw) { return oa0 }; return ob0 }()
			rr := xaAirH2lEmitFresh("i64", blop, []any{oa, ob}, st2)
			return xaWordU64BoxTo(alHead(rr), dst, xaWordU64BinFixsafeP(blop, oa, ob), nil, alTail(rr))
		} else if (!(clop == nil)) {
			cr := xaAirH2lEmitFresh("b1", clop, []any{oa0, ob0}, st2)
			tv := xaAirH2lEmitFresh("val", "h.const", []any{[]any{alSym("imm-t")}}, alTail(cr))
			nv := xaAirH2lEmitFresh("val", "h.const", []any{[]any{alSym("imm-nil")}}, alTail(tv))
			return xaAirH2lEmitDst(
				dst,
				"val",
				"l.select",
				[]any{
					[]any{alSym("var"), alHead(cr)},
					[]any{alSym("var"), alHead(tv)},
					[]any{alSym("var"), alHead(nv)},
				},
				nil,
				alTail(nv),
			)
		} else if (alEqual(cname, "rt_b_u64_rotl") || alEqual(cname, "rt_b_u64_rotr")) {
			return xaWordU64EmitRot(oa0, ob0, alEqual(cname, "rt_b_u64_rotl"), dst, st2)
		} else if (alEqual(cname, "rt_b_u64_div") || alEqual(cname, "rt_b_u64_rem")) {
			return xaWordU64EmitUdiv(
				func() any { if alEqual(cname, "rt_b_u64_div") { return "l.udiv" }; return "l.urem" }(),
				oa0,
				ob0,
				dst,
				st2,
			)
		} else {
			cop := func() any { if alEqual(cname, "rt_b_u64_add_carry") { return "l.add.c" }; return "l.sub.c" }()
			sv := xaAirH2lFreshVal(st2)
			cv := xaAirH2lFreshVal(alTail(sv))
			s3 := xaAirH2lEmit(
				[]any{[]any{alHead(sv), "i64"}, []any{alHead(cv), "b1"}},
				cop,
				[]any{oa0, ob0},
				nil,
				alTail(cv),
			)
			zr := xaAirH2lEmitFresh(
				"i64",
				"l.zext",
				[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(cv)}},
				s3,
			)
			return xaWordU64BoxTo(alHead(zr), dst, true, nil, alTail(zr))
		}
	}
}

// Format an AIR-L i64 operand (`var` or `imm-i`) into a canonical key string for intra-block carry CSE, or nil.
// local
func xaWordLOpKey(op any) any {
	tg := xaAirVOpTag(op)
	if alEq(tg, alSym("var")) {
		return alCat("v:", alStr(xaAirVOpArg1(op)))
	} else if alEq(tg, alSym("imm-i")) {
		return alCat("i:", alStr(xaAirVOpArg1(op)))
	} else {
		return nil
	}
}

// Lexicographic string `<` helper (Stage-0 compliant) for commutative operand-key ordering.
// local
func xaWordLStrLt(a any, b any, i int64, na int64, nb int64) any {
	if (i >= na) {
		return (na < nb)
	} else if (i >= nb) {
		return nil
	} else {
		ca := alAt(a, i)
		cb := alAt(b, i)
		if (ca < cb) {
			return true
		} else if (ca > cb) {
			return nil
		} else {
			return xaWordLStrLt(a, b, alWrap((i + 1)), na, nb)
		}
	}
}

// Canonical key for `(l.add|l.add.c a b)` (commutative) or `(l.sub|l.sub.c a b)` (ordered), or nil.
// local
func xaWordLAddcKey(addP any, a0 any, a1 any) any {
	k0 := xaWordLOpKey(a0)
	k1 := xaWordLOpKey(a1)
	if ((k0 == nil) || (k1 == nil)) {
		return nil
	} else if (alTruthy(addP) && alTruthy(xaWordLStrLt(k1, k0, 0, alLen(k1), alLen(k0)))) {
		return alCat("a|", alCat(k1, alCat("|", k0)))
	} else {
		return alCat(func() any { if alTruthy(addP) { return "a|" }; return "s|" }(), alCat(k0, alCat("|", k1)))
	}
}

// True when `vn` is referenced by any instruction operand in `insts[i..hi)`.
// local
func xaWordLVarUsedInP(insts []any, i int64, hi int64, vn any) any {
	if (i >= hi) {
		return nil
	} else if alTruthy(xaWordLOpsHasVarP(xaAirInstArgs(alVecRef(insts, i)), vn)) {
		return true
	} else {
		return xaWordLVarUsedInP(insts, alWrap((i + 1)), hi, vn)
	}
}

// True when operand list `ops` contains `(var vn)`.
func xaWordLOpsHasVarP(ops any, vn any) any {
	if (ops == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(ops)), vn)) {
		return true
	} else {
		return xaWordLOpsHasVarP(alTail(ops), vn)
	}
}

// Zero-alloc scan: true when block vector contains any `l.add.c` or `l.sub.c` instruction.
// local
func xaWordLHasAddcInstsP(insts []any, i int64, n int64) any {
	if (i >= n) {
		return nil
	} else {
		op := alStr(xaAirInstOp(alVecRef(insts, i)))
		if (alEqual(op, "l.add.c") || alEqual(op, "l.sub.c")) {
			return true
		} else {
			return xaWordLHasAddcInstsP(insts, alWrap((i + 1)), n)
		}
	}
}

// Zero-alloc scan across blocks `b..nb-1` for any `l.add.c` or `l.sub.c` instruction.
// local
func xaWordLHasAddcBlksP(blocks []any, b int64, nb int64) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(func() any {
		is := xaAirBlkInsts(alVecRef(blocks, b))
		return xaWordLHasAddcInstsP(is, 0, alLen(is))
	}()) {
		return true
	} else {
		return xaWordLHasAddcBlksP(blocks, alWrap((b + 1)), nb)
	}
}

// Scan one block `insts[i..n)` for redundant `l.add`/`l.add.c` and `l.sub`/`l.sub.c` pairs sharing operands.
// Returns `(drop-m repl-m subst chg)` where `drop-m` maps deleted indices and `repl-m` maps moved `l.add.c` indices.
// local
func xaWordLCseAddcScan(insts []any, i int64, n int64, addM any, availM any, dropM any, replM any, subst any, chg any) any {
	if (i >= n) {
		return []any{dropM, replM, subst, chg}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
			pairp(dsts) &&
			(alTail(dsts) == nil) &&
			alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64") &&
			(xaAirInstFacts(ins) == nil) &&
			(xaListLen(args) == 2)) {
			dn := xaAirVDstName(alHead(dsts))
			k := xaWordLAddcKey(alEqual(op, "l.add"), nth(0, args), nth(1, args))
			av := func() any { if (k == nil) { return nil }; return alGet(availM, k) }()
			if (!(av == nil)) {
				return xaWordLCseAddcScan(
					insts,
					alWrap((i + 1)),
					n,
					addM,
					availM,
					alPut(dropM, i, true),
					replM,
					alPut(subst, dn, []any{alSym("var"), av}),
					true,
				)
			} else if (!(k == nil)) {
				return xaWordLCseAddcScan(
					insts,
					alWrap((i + 1)),
					n,
					alPut(addM, k, alCons(i, dn)),
					availM,
					dropM,
					replM,
					subst,
					chg,
				)
			} else {
				return xaWordLCseAddcScan(insts, alWrap((i + 1)), n, addM, availM, dropM, replM, subst, chg)
			}
		} else if ((alEqual(op, "l.add.c") || alEqual(op, "l.sub.c")) &&
			pairp(dsts) &&
			pairp(alTail(dsts)) &&
			(alTail(alTail(dsts)) == nil) &&
			alEqual(alStr(xaAirVDstType(nth(0, dsts))), "i64") &&
			(xaListLen(args) == 2)) {
			s2 := xaAirVDstName(nth(0, dsts))
			k := xaWordLAddcKey(alEqual(op, "l.add.c"), nth(0, args), nth(1, args))
			prev := func() any { if (k == nil) { return nil }; return alGet(addM, k) }()
			if (prev == nil) {
				return xaWordLCseAddcScan(
					insts,
					alWrap((i + 1)),
					n,
					addM,
					func() any { if (k == nil) { return availM }; return alPut(availM, k, s2) }(),
					dropM,
					replM,
					subst,
					chg,
				)
			} else {
				j := alHead(prev)
				s1 := alTail(prev)
				add1 := alDel(addM, k)
				if (!(alTruthy(xaWordLVarUsedInP(insts, alWrap((j + 1)), i, s1)))) {
					return xaWordLCseAddcScan(
						insts,
						alWrap((i + 1)),
						n,
						add1,
						alPut(availM, k, s2),
						alPut(dropM, j, true),
						replM,
						alPut(subst, s1, []any{alSym("var"), s2}),
						true,
					)
				} else {
					moved := xaAirMkInst(
						[]any{[]any{s1, "i64"}, nth(1, dsts)},
						op,
						args,
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						xaAirInstAttrs(ins),
					)
					return xaWordLCseAddcScan(
						insts,
						alWrap((i + 1)),
						n,
						add1,
						alPut(availM, k, s1),
						alPut(dropM, i, true),
						alPut(replM, j, moved),
						alPut(subst, s2, []any{alSym("var"), s1}),
						true,
					)
				}
			}
		} else {
			return xaWordLCseAddcScan(insts, alWrap((i + 1)), n, addM, availM, dropM, replM, subst, chg)
		}
	}
}

// Rebuild one block's instructions after `xa-word-l-cse-addc-scan`.
// local
func xaWordLCseAddcRebuild(insts []any, i int64, n int64, dropM any, replM any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else if alHas(dropM, i) {
		return xaWordLCseAddcRebuild(insts, alWrap((i + 1)), n, dropM, replM, acc)
	} else if alHas(replM, i) {
		return xaWordLCseAddcRebuild(insts, alWrap((i + 1)), n, dropM, replM, alCons(alGet(replM, i), acc))
	} else {
		return xaWordLCseAddcRebuild(insts, alWrap((i + 1)), n, dropM, replM, alCons(alVecRef(insts, i), acc))
	}
}

// Walk blocks `b..nb-1`, fusing redundant `l.add`+`l.add.c` and `l.sub`+`l.sub.c` pairs in place.
// local
func xaWordLCseAddcBlks(blocks []any, b int64, nb int64, subst any, acc any, chg any) any {
	if (b >= nb) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blocks }(),
			subst,
			chg,
		}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ni := alLen(insts)
		sr := func() any {
			if alTruthy(xaWordLHasAddcInstsP(insts, 0, ni)) {
				return xaWordLCseAddcScan(
					insts,
					0,
					ni,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
					subst,
					nil,
				)
			} else {
				return []any{map[any]any{}, map[any]any{}, subst, nil}
			}
		}()
		if alTruthy(nth(3, sr)) {
			nblk := xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaWordLCseAddcRebuild(insts, 0, ni, nth(0, sr), nth(1, sr), nil),
				xaAirBlkTerm(blk),
				xaAirBlkAttrs(blk),
			)
			return xaWordLCseAddcBlks(blocks, alWrap((b + 1)), nb, nth(2, sr), alCons(nblk, acc), true)
		} else {
			return xaWordLCseAddcBlks(blocks, alWrap((b + 1)), nb, subst, alCons(blk, acc), chg)
		}
	}
}

// Function-level CSE pass eliminating duplicate `l.add`/`l.sub` paired with `l.add.c`/`l.sub.c` on the same operands.
func xaWordLCseAddcFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	if (!(alTruthy(xaWordLHasAddcBlksP(blocks, 0, nb)))) {
		return fn
	} else {
		r := xaWordLCseAddcBlks(blocks, 0, nb, map[any]any{}, nil, nil)
		if (!(alTruthy(nth(2, r)))) {
			return fn
		} else {
			bs0 := nth(0, r)
			sub := nth(1, r)
			bs1 := func() any { if (alLen(sub) == 0) { return bs0 }; return xaAirOptApplySubstBlks(bs0, 0, alLen(bs0), sub, nil) }()
			return xaAirOptRebuildFn(fn, bs1)
		}
	}
}

// Strength-reduce `l.umulh` on constant operands: exact constant fold, 0/1 -> 0, or 2^k (1..63) -> `l.shr x (64 - k)`.
// Returns `(list 'const rv)`, `(list 'shr x-op shift)`, or nil.
func xaWordLSrUmulh(a0 any, a1 any, ca any, cb any) any {
	if ((!(ca == nil)) &&
		(!(cb == nil)) &&
		alTruthy(xaAirOptKbWordP(alTail(ca))) &&
		alTruthy(xaAirOptKbWordP(alTail(cb)))) {
		ua := xaAirOptU64Wrap(alTail(ca))
		ub := xaAirOptU64Wrap(alTail(cb))
		return []any{alSym("const"), xaAirOptI64Wrap(alDiv((ua * ub), alBigInt("18446744073709551616")))}
	} else if (((!(cb == nil)) && alTruthy(xaAirOptKbWordP(alTail(cb)))) ||
		((!(ca == nil)) && alTruthy(xaAirOptKbWordP(alTail(ca))))) {
		rightP := alAnd((!(cb == nil)), func() any { return xaAirOptKbWordP(alTail(cb)) })
		xOp := func() any { if alTruthy(rightP) { return a0 }; return a1 }()
		uc := xaAirOptU64Wrap(func() any { if alTruthy(rightP) { return alTail(cb) }; return alTail(ca) }())
		if ((uc == 0) || (uc == 1)) {
			return []any{alSym("const"), 0}
		} else {
			k := xaAirOptU64Pow2Exp(uc)
			if ((k >= 1) && (k <= 63)) {
				return []any{alSym("shr"), xOp, alWrap((64 - k))}
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// Fold `(l.loadx (type T) base (l.add idx (i k)) (i sc) [(i d)])` to `(l.loadx (type T) base idx (i sc) (i k*sc+d))`
// whenever `def-m` proves `idx + k` and `0 <= k*sc + d <= 2^31 - 1` (valid on x86-64, AArch64 and Wasm32).
func xaWordLFoldLoadxAdd(dsts any, args any, facts any, isrc any, attrs any, defM any) any {
	n := xaListLen(args)
	if ((n < 4) ||
		(n > 5) ||
		(!(alEq(xaAirVOpTag(nth(0, args)), alSym("imm-type")))) ||
		(!(alEq(xaAirVOpTag(nth(2, args)), alSym("var")))) ||
		(!(alEq(xaAirVOpTag(nth(3, args)), alSym("imm-i"))))) {
		return nil
	} else {
		di := alGet(defM, xaAirVOpArg1(nth(2, args)))
		if ((di == nil) ||
			(!(alEq(alHead(di), alSym("add-imm")))) ||
			(!(alEq(xaAirVOpTag(nth(1, di)), alSym("var"))))) {
			return nil
		} else {
			k := nth(2, di)
			sc := xaAirVOpArg1(nth(3, args))
			d := func() any { if (n == 5) { return func() any { if alEq(xaAirVOpTag(nth(4, args)), alSym("imm-i")) { return xaAirVOpArg1(nth(4, args)) }; return nil }() }; return 0 }()
			if ((d == nil) ||
				(!numberp(k)) ||
				f64p(k) ||
				(!numberp(sc)) ||
				(sc < 1) ||
				(sc > 8) ||
				(k < -268435456) ||
				(k > 268435456)) {
				return nil
			} else {
				comb := ((k * sc) + d)
				if ((comb >= 0) && (comb <= 2147483647)) {
					return xaAirMkInst(
						dsts,
						"l.loadx",
						[]any{nth(0, args), nth(1, args), nth(1, di), nth(3, args), []any{alSym("imm-i"), comb}},
						facts,
						isrc,
						attrs,
					)
				} else {
					return nil
				}
			}
		}
	}
}

// Check whether every incoming edge slot `j` passes either `(var pname)` or one agreeing `(imm-i K)` constant.
// Returns `(list 'imm-i K)` when all non-self incoming values match, or nil.
func xaWordLScCheckImm(edges any, j any, pname any, rep any) any {
	if (edges == nil) {
		return rep
	} else {
		arg := nth(j, alHead(edges))
		tg := xaAirVOpTag(arg)
		if (alEq(tg, alSym("var")) && alEqual(xaAirVOpArg1(arg), pname)) {
			return xaWordLScCheckImm(alTail(edges), j, pname, rep)
		} else if alEq(tg, alSym("imm-i")) {
			if (rep == nil) {
				return xaWordLScCheckImm(alTail(edges), j, pname, arg)
			} else if alEqual(rep, arg) {
				return xaWordLScCheckImm(alTail(edges), j, pname, rep)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Strength-reduction step for `l.umulh` inside `xa-air-opt-l-sr-insts`: folds constant pairs, 0/1 -> 0, or 2^k -> `l.shr`.
func xaWordLSrUmulhStep(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext1 any, tmpId any, acc any, chg any, accKeep any, nchgKeep any, d0 any, dsts any, a0 any, a1 any, ca any, cb any, facts any, isrc any, attrs any, fit61M any, allocM any, fstore1 any) any {
	ur := xaWordLSrUmulh(a0, a1, ca, cb)
	if (ur == nil) {
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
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
			nchgKeep,
		)
	} else if alEq(alHead(ur), alSym("const")) {
		rv := nth(1, ur)
		nins := xaAirMkInst(
			dsts,
			"l.add",
			[]any{[]any{alSym("imm-i"), rv}, []any{alSym("imm-i"), 0}},
			facts,
			isrc,
			attrs,
		)
		nsubst := alPut(subst, d0, []any{alSym("imm-i"), rv})
		nci64 := alPut(ci64M, d0, rv)
		ntag0 := func() any { if (alMod(rv, 8) == 0) { return alPut(tag0M, d0, true) }; return tag0M }()
		nfit := func() any { if alTruthy(xaAirLFixnumFits(rv)) { return alPut(fit61M, d0, true) }; return fit61M }()
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			ntag0,
			nci64,
			cb1M,
			notB1M,
			defM,
			nsubst,
			[]any{nfit, allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	} else {
		nins := xaAirMkInst(
			dsts,
			"l.shr",
			[]any{nth(1, ur), []any{alSym("imm-i"), nth(2, ur)}},
			facts,
			isrc,
			attrs,
		)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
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
			true,
		)
	}
}

// Reject replacing a block parameter carrying a `(kind K)` or `(tag T)` fact with an AIR-H `h.check` or
// `h.refine` dst whose SSA name H2L may substitute back to its unrefined operand (erasing the fact before AIR-L).
// local
func xaWordLScHcheckLossP(pfacts any, vfacts any, ve any) any {
	return alAnd(
		(xaListLen(ve) >= 6),
		func() any {
			return alAnd(
				func() any {
					op := alStr(nth(5, ve))
					return (alEqual(op, "h.check") || alEqual(op, "h.refine"))
				}(),
				func() any {
					return alOr(
						xaAirOptTagsHasP(pfacts, "kind"),
						func() any {
							return alOr(
								xaAirOptTagsHasP(pfacts, "tag"),
								func() any {
									return alOr(xaAirOptTagsHasP(vfacts, "kind"), func() any { return xaAirOptTagsHasP(vfacts, "tag") })
								},
							)
						},
					)
				},
			)
		},
	)
}

// Resolve one block parameter `p` to an invariant dominating `'var` or an agreeing `'imm-i` constant (for raw `i64`
// params without facts), or nil if non-trivial.
func xaWordLScResolveParam(pname any, pty any, pfacts any, vfacts any, edges any, j any, bpSet any, bRpo any, rpoNum any, valtbl any, origBlocks any, mutM any, subst any) any {
	if (alTruthy(xaAirOptLScProtectedFactP(pfacts)) || alTruthy(xaAirOptLScProtectedFactP(vfacts))) {
		return nil
	} else {
		rep := xaAirOptLScCheckParam(edges, j, pname, nil)
		if ((!(rep == nil)) && (!(alHas(bpSet, rep)))) {
			rootOp := xaAirOptSubstResolve([]any{alSym("var"), rep}, subst, 0)
			rootNm := func() any { if (pairp(rootOp) && alEq(alHead(rootOp), alSym("var"))) { return alHead(alTail(rootOp)) }; return nil }()
			ve := func() any { if ((!(rootNm == nil)) && (!(alHas(bpSet, rootNm)))) { return alGet(valtbl, rootNm) }; return nil }()
			defRpo := func() any { if (ve == nil) { return nil }; return xaAirOptRnGet(rpoNum, nth(3, ve)) }()
			if ((!(ve == nil)) &&
				(!(defRpo == nil)) &&
				(defRpo < bRpo) &&
				alTruthy(xaAirTypeEqP(pty, nth(1, ve))) &&
				alTruthy(xaAirOptLScFactsCompatP(pfacts, nth(2, ve))) &&
				alTruthy(xaAirOptLScFactsCompatP(vfacts, nth(2, ve))) &&
				(!(alTruthy(xaAirOptTagsHasP(nth(2, ve), "unique")))) &&
				(!(alTruthy(xaAirOptTagsHasP(nth(2, ve), "young")))) &&
				(!(alTruthy(xaWordLScHcheckLossP(pfacts, vfacts, ve)))) &&
				alTruthy(xaAirOptLScImmOkP(pname, rootNm, ve, valtbl, origBlocks, mutM))) {
				return rootOp
			} else if (pairp(rootOp) &&
				alEq(alHead(rootOp), alSym("imm-i")) &&
				alEqual(alStr(pty), "i64") &&
				(pfacts == nil) &&
				(vfacts == nil)) {
				return rootOp
			} else {
				return nil
			}
		} else if (alEqual(alStr(pty), "i64") && (pfacts == nil) && (vfacts == nil)) {
			return xaWordLScCheckImm(edges, j, pname, nil)
		} else {
			return nil
		}
	}
}

// Track constant fixnum pass-through for `call.rt rt_b_u64` (`[0, 2^60 - 1]`) and `rt_b_u64_to_i64` in AIR-H caller
// constant propagation (`xa-air-opt-kd-caller-consts`).
func xaWordKdCallerU64Const(dn any, args any, cm any) any {
	if (!(pairp(args) &&
		pairp(alTail(args)) &&
		(alTail(alTail(args)) == nil) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
		alEq(xaAirVOpTag(alHead(alTail(args))), alSym("var")))) {
		return cm
	} else {
		nm := alStr(xaAirVOpArg1(alHead(args)))
		r := alGet(cm, xaAirVOpArg1(alHead(alTail(args))))
		if (pairp(r) &&
			(alHead(r) == alTail(r)) &&
			(alMod(alHead(r), 8) == 0) &&
			(alEqual(nm, "rt_b_u64_to_i64") ||
				(alEqual(nm, "rt_b_u64") && (alHead(r) >= 0) && (alHead(r) <= 9223372036854775800)))) {
			return alPut(cm, dn, r)
		} else {
			return cm
		}
	}
}

