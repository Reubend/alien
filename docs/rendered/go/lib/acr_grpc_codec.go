// [Alien pure view (go) | 82 fns, 3 structs | 0 effectful]
package acr_grpc_codec

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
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
func alSub(s any, i, j int64) any {
	switch x := s.(type) {
	case string:
		return x[i:j]
	case []any:
		return x[i:j]
	default:
		return nil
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
func alMapGetOr(m any, k any, d any) any {
	mp, ok := m.(map[any]any)
	if !ok {
		panic("map-get-or: expected map")
	}
	if v, found := mp[k]; found {
		return v
	}
	return d
}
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

// module acr_grpc_codec

// export: imin, ms-until, u32-be, u16-be, rd-u16, rd-u32, starts-with, ends-with, grpc-pct-encode, grpc-pct-decode, grpc-base64-encode, grpc-base64-decode, grpc-binary-metadata-values, grpc-parse-timeout, grpc-format-timeout, grpc-http-status-to-code, parse-digits, md-to-wire, md-decode, pairs-to-map, grpc-content-type-p, gsreqhdrs, make-gsreqhdrs, gsreqhdrs-err, gsreqhdrs-pseudo, gsreqhdrs-headers, gsflood, gs-flood-new, gs-flood-ctl, gs-flood-open, gs-flood-reset, gs-parse-hdrs, gs-req-hdrs, gs-hdr-clen, gs-hpack-decode, strip-headers, strip-data, chunks-len, header-frames, status-pairs, resp-pairs, call-headers, parse-status, grpc-path-ok, grpcsettings, grpcsettings-err, grpcsettings-has-ht, grpcsettings-ht, grpcsettings-min-ht, grpcsettings-iw, grpcsettings-mf, grpcsettings-ms, grpc-settings-has-iws-p, grpc-parse-settings

// import acr_h2 as h2

// import http1_lex as h1x

// Smaller of two integers.
func imin(a int64, b int64) int64 {
	if (a < b) {
		return a
	} else {
		return b
	}
}

// Convert a monotonic deadline to a receive timeout without expiring early or wrapping 61-bit fixnums.
func msUntil(deadline int64, now int64) int64 {
	if (deadline <= now) {
		return 0
	} else if ((deadline >= 0) && (now < 0)) {
		d1 := alWrap(alDiv(deadline, 1000000))
		r1 := alMod(deadline, 1000000)
		a2 := alWrap((-1 - now))
		q2 := alWrap(alDiv(a2, 1000000))
		r2 := alWrap((alMod(a2, 1000000) + 1))
		rs := alWrap((r1 + r2))
		return alWrap((alWrap((d1 + q2)) + func() any {
			if (rs == 0) {
				return 0
			} else if (rs <= 1000000) {
				return 1
			} else {
				return 2
			}
		}()))
	} else {
		diff := alWrap((deadline - now))
		q := alWrap(alDiv(diff, 1000000))
		if (alMod(diff, 1000000) == 0) {
			return q
		} else {
			return alWrap((q + 1))
		}
	}
}

// Encode v as 4 big-endian bytes.
func u32Be(v int64) string {
	return alCat(bytesByte((alShr(v, 24) & 255)), bytesByte((alShr(v, 16) & 255)), bytesByte((alShr(v, 8) & 255)), bytesByte((v & 255)))
}

// Encode v as 2 big-endian bytes.
func u16Be(v int64) string {
	return alCat(bytesByte((alShr(v, 8) & 255)), bytesByte((v & 255)))
}

// Read a big-endian 16-bit integer at off.
func rdU16(s string, off int64) int64 {
	return (alWrap(alShl(alAt(s, off), 8)) | alAt(s, alWrap((off + 1))))
}

// Read a big-endian 32-bit integer at off.
func rdU32(s string, off int64) int64 {
	return (alWrap(alShl(alAt(s, off), 24)) | (alWrap(alShl(alAt(s, alWrap((off + 1))), 16)) | (alWrap(alShl(alAt(s, alWrap((off + 2))), 8)) | alAt(s, alWrap((off + 3))))))
}

// True when s begins with prefix.
func startsWith(s string, prefix string) bool {
	return ((alLen(s) >= alLen(prefix)) && alEqual(alSub(s, 0, alLen(prefix)), prefix))
}

// True when s ends with suffix.
func endsWith(s string, suffix string) bool {
	n := alLen(s)
	k := alLen(suffix)
	return ((n >= k) && alEqual(alSub(s, alWrap((n - k)), n), suffix))
}

// Upper-case hexadecimal digit for a nibble.
// local
func hexChar(n int64) string {
	return alSub("0123456789ABCDEF", n, alWrap((n + 1)))
}

// Value of an ASCII hexadecimal digit, or -1.
// local
func hexVal(c int64) int64 {
	if ((c >= 48) && (c <= 57)) {
		return alWrap((c - 48))
	} else if ((c >= 65) && (c <= 70)) {
		return alWrap((c - 55))
	} else if ((c >= 97) && (c <= 102)) {
		return alWrap((c - 87))
	} else {
		return -1
	}
}

// Percent-encode bytes outside printable ASCII and '%' (gRPC grpc-message encoding), plus a leading
// or trailing space, which RFC 9113 Section 8.2.1 forbids at the edges of a field value.
// local
func pctEncLoop(s string, i int64, n int64, acc []string) string {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		c := alAt(s, i)
		return pctEncLoop(
			s,
			alWrap((i + 1)),
			n,
			alCons(func() any { if ((c < 32) || (c > 126) || (c == 37) || ((c == 32) && ((i == 0) || (i == alWrap((n - 1)))))) { return alCat("%", hexChar(alShr(c, 4)), hexChar((c & 15))) }; return alSub(s, i, alWrap((i + 1))) }(), acc),
		)
	}
}

// Percent-encode a status message for the grpc-message header.
func grpcPctEncode(s string) string {
	return pctEncLoop(s, 0, alLen(s), nil)
}

// Decode %XX escapes; malformed escapes are kept verbatim as the gRPC spec requires.
// local
func pctDecLoop(s string, i int64, n int64, acc []string) string {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		c := alAt(s, i)
		if ((c == 37) &&
			(alWrap((i + 2)) < n) &&
			(hexVal(alAt(s, alWrap((i + 1)))) >= 0) &&
			(hexVal(alAt(s, alWrap((i + 2)))) >= 0)) {
			return pctDecLoop(
				s,
				alWrap((i + 3)),
				n,
				alCons(bytesByte((alWrap(alShl(hexVal(alAt(s, alWrap((i + 1)))), 4)) | hexVal(alAt(s, alWrap((i + 2)))))), acc),
			)
		} else {
			return pctDecLoop(s, alWrap((i + 1)), n, alCons(alSub(s, i, alWrap((i + 1))), acc))
		}
	}
}

// Decode a percent-encoded grpc-message value.
func grpcPctDecode(s string) string {
	return pctDecLoop(s, 0, alLen(s), nil)
}

// The standard Base64 alphabet.
// local
func b64Alpha() string {
	return "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"
}

// One Base64 output character for a 6-bit value.
// local
func b64Char(v int64) string {
	return alSub(b64Alpha(), v, alWrap((v + 1)))
}

// Padded Base64 encoding, three input bytes per step.
// local
func b64EncLoop(s string, i int64, n int64, acc []string) string {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		r := alWrap((n - i))
		b0 := alAt(s, i)
		b1 := func() any { if (r > 1) { return alAt(s, alWrap((i + 1))) }; return 0 }()
		b2 := func() any { if (r > 2) { return alAt(s, alWrap((i + 2))) }; return 0 }()
		chunk := alCat(b64Char(alShr(b0, 2)), b64Char((alWrap(alShl((b0 & 3), 4)) | alShr(b1, 4))), func() any { if (r > 1) { return b64Char((alWrap(alShl((b1 & 15), 2)) | alShr(b2, 6))) }; return "=" }(), func() any { if (r > 2) { return b64Char((b2 & 63)) }; return "=" }())
		return b64EncLoop(s, alWrap((i + 3)), n, alCons(chunk, acc))
	}
}

// Base64-encode binary metadata ("-bin" header values).
func grpcBase64Encode(s string) string {
	return b64EncLoop(s, 0, alLen(s), nil)
}

// Value of a standard RFC 4648 Base64 character, or -1.
// local
func b64Val(c int64) int64 {
	if ((c >= 65) && (c <= 90)) {
		return alWrap((c - 65))
	} else if ((c >= 97) && (c <= 122)) {
		return alWrap((c - 71))
	} else if ((c >= 48) && (c <= 57)) {
		return alWrap((c + 4))
	} else if (c == 43) {
		return 62
	} else if (c == 47) {
		return 63
	} else {
		return -1
	}
}

// Decode Base64 sextets from i, accumulating bits; nil on any invalid character.
// local
func b64DecLoop(s string, i int64, n int64, bits int64, nbits int64, acc []string) *string {
	if (i >= n) {
		if ((nbits >= 6) || (!((bits & alWrap((alWrap(alShl(1, nbits)) - 1))) == 0))) {
			return nil
		} else {
			return bytesConcat(reverse(acc))
		}
	} else {
		v := b64Val(alAt(s, i))
		if (v < 0) {
			return nil
		} else {
			b := ((alWrap(alShl(bits, 6)) | v) & 4095)
			nb := alWrap((nbits + 6))
			if (nb >= 8) {
				return b64DecLoop(
					s,
					alWrap((i + 1)),
					n,
					b,
					alWrap((nb - 8)),
					alCons(bytesByte((alShr(b, alWrap((nb - 8))) & 255)), acc),
				)
			} else {
				return b64DecLoop(s, alWrap((i + 1)), n, b, nb, acc)
			}
		}
	}
}

// Strip trailing '=' padding (at most two) before decoding.
// local
func b64UnpaddedLen(s string, n int64, k int64) int64 {
	if ((n > 0) && (k < 2) && (alAt(s, alWrap((n - 1))) == 61)) {
		return b64UnpaddedLen(s, alWrap((n - 1)), alWrap((k + 1)))
	} else {
		return n
	}
}

// Decode padded or unpadded Base64 (gRPC binary metadata); nil when malformed.
func grpcBase64Decode(s string) *string {
	n := b64UnpaddedLen(s, alLen(s), 0)
	r := alMod(n, 4)
	pad := alWrap((alLen(s) - n))
	if ((r == 1) || ((pad > 0) && ((r < 2) || (!(pad == alWrap((4 - r))))))) {
		return nil
	} else {
		return b64DecLoop(s, 0, n, 0, 0, nil)
	}
}

// Parse decimal digits s[i..n) into a 61-bit fixnum; -1 on any non-digit or overflow.
func parseDigits(s string, i int64, n int64, acc int64) int64 {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			d := alWrap((c - 48))
			if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
				return -1
			} else {
				return parseDigits(s, alWrap((i + 1)), n, alWrap((alWrap((acc * 10)) + d)))
			}
		} else {
			return -1
		}
	}
}

// Ceiling division for non-negative operands.
// local
func ceilDiv(a int64, b int64) int64 {
	return alWrap(alDiv(alWrap((a + alWrap((b - 1)))), b))
}

// Parse a grpc-timeout value (1..8 ASCII digits plus unit H, M, S, m, u or n) into milliseconds,
// rounding sub-millisecond units up; -1 when malformed.
func grpcParseTimeout(s string) int64 {
	n := alLen(s)
	if ((n < 2) || (n > 9)) {
		return -1
	} else {
		v := parseDigits(s, 0, alWrap((n - 1)), 0)
		unit := alAt(s, alWrap((n - 1)))
		if (v < 0) {
			return -1
		} else if (unit == 72) {
			return alWrap((v * 3600000))
		} else if (unit == 77) {
			return alWrap((v * 60000))
		} else if (unit == 83) {
			return alWrap((v * 1000))
		} else if (unit == 109) {
			return v
		} else if (unit == 117) {
			return ceilDiv(v, 1000)
		} else if (unit == 110) {
			return ceilDiv(v, 1000000)
		} else {
			return -1
		}
	}
}

// Format a millisecond deadline as grpc-timeout ("250m", or whole seconds when too large); a non-positive
// one is "0m" and seconds round up without overflowing, so the value is always 1..8 digits plus a unit.
func grpcFormatTimeout(ms int64) string {
	if (ms <= 0) {
		return "0m"
	} else if (ms <= 99999999) {
		return alCat(alStr(ms), "m")
	} else {
		return alCat(alStr(imin(
			alWrap((alWrap(alDiv(ms, 1000)) + func() any { if (alMod(ms, 1000) == 0) { return 0 }; return 1 }())),
			99999999,
		)), "S")
	}
}

// Map a non-200 HTTP status to a gRPC code (gRPC HTTP-to-gRPC status mapping).
func grpcHttpStatusToCode(status int64) int64 {
	if (status == 400) {
		return 13
	} else if (status == 401) {
		return 16
	} else if (status == 403) {
		return 7
	} else if (status == 404) {
		return 12
	} else if ((status == 429) || (status == 502) || (status == 503) || (status == 504)) {
		return 14
	} else {
		return 2
	}
}

// True for a valid lowercase metadata name byte: a-z, 0-9, '-', '_', '.'.
// local
func mdNameByteOk(c int64) bool {
	return (((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57)) || (c == 45) || (c == 95) || (c == 46))
}

// Check every byte of a metadata name from i.
// local
func mdNameLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if alTruthy(mdNameByteOk(alAt(s, i))) {
		return mdNameLoop(s, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// True for a non-empty, lowercase gRPC metadata name.
// local
func mdNameOk(s string) bool {
	return ((alLen(s) > 0) && alTruthy(mdNameLoop(s, 0, alLen(s))))
}

// Check every byte of an ASCII metadata value from i (printable ASCII and space only).
// local
func mdValueLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if ((alAt(s, i) >= 32) && (alAt(s, i) <= 126)) {
		return mdValueLoop(s, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// True for a printable-ASCII metadata value.
// local
func mdValueOk(s string) bool {
	return mdValueLoop(s, 0, alLen(s))
}

// Names an application may never set as custom metadata (transport and gRPC-reserved headers).
// local
func mdReserved(k string) bool {
	return (alTruthy(startsWith(k, "grpc-")) ||
		alEqual(k, "content-type") ||
		alEqual(k, "te") ||
		alEqual(k, "user-agent") ||
		alEqual(k, "host") ||
		alEqual(k, "connection") ||
		alEqual(k, "keep-alive") ||
		alEqual(k, "proxy-connection") ||
		alEqual(k, "transfer-encoding") ||
		alEqual(k, "upgrade") ||
		alEqual(k, "content-length"))
}

// Encode custom metadata into wire header pairs: names are lowercased, reserved or invalid names
// are dropped, "-bin" values are Base64-encoded, and other values have surrounding SP/HTAB trimmed
// (RFC 9113 Section 8.2.1 forbids them on the wire) and must be printable ASCII.
func mdToWire(md map[string]string, keys []string, acc []struct{ Head string; Tail string }) []struct{ Head string; Tail string } {
	if (keys == nil) {
		return reverse(acc)
	} else {
		k0 := alHead(keys)
		k := stringDowncase(k0)
		v0 := md[k0]
		start := mdLeft(v0, 0, alLen(v0))
		v := func() any { if alTruthy(endsWith(k, "-bin")) { return v0 }; return alSub(v0, start, mdRight(v0, start, alLen(v0))) }()
		if ((!alTruthy(mdNameOk(k))) || alTruthy(mdReserved(k))) {
			return mdToWire(md, alTail(keys), acc)
		} else if alTruthy(endsWith(k, "-bin")) {
			return mdToWire(md, alTail(keys), alCons(alCons(k, grpcBase64Encode(v)), acc))
		} else if alTruthy(mdValueOk(v)) {
			return mdToWire(md, alTail(keys), alCons(alCons(k, v), acc))
		} else {
			return mdToWire(md, alTail(keys), acc)
		}
	}
}

// Trim HTTP optional whitespace from the left of one metadata value.
// local
func mdLeft(s string, i int64, end int64) int64 {
	if ((i < end) && ((alAt(s, i) == 32) || (alAt(s, i) == 9))) {
		return mdLeft(s, alWrap((i + 1)), end)
	} else {
		return i
	}
}

// Trim HTTP optional whitespace from the right of one metadata value.
// local
func mdRight(s string, start int64, end int64) int64 {
	if ((start < end) && ((alAt(s, alWrap((end - 1))) == 32) || (alAt(s, alWrap((end - 1))) == 9))) {
		return mdRight(s, start, alWrap((end - 1)))
	} else {
		return end
	}
}

// Decode each comma-separated binary metadata occurrence; nil if any occurrence is malformed.
// local
func mdBinDecode(s string, i int64, acc []string) []string {
	comma := bytesFindByte(s, i, 44)
	end := func() any { if (comma < 0) { return alLen(s) }; return comma }()
	start := mdLeft(s, i, end)
	v := grpcBase64Decode(alSub(s, start, mdRight(s, start, end)))
	if (v == nil) {
		return nil
	} else if (comma < 0) {
		return reverse(alCons(v, acc))
	} else {
		return mdBinDecode(s, alWrap((comma + 1)), alCons(v, acc))
	}
}

// Use a key that cannot occur on the wire to retain repeated binary values alongside the first.
// local
func mdBinKey(k string) string {
	return alCat(":grpc-bin:", k)
}

// Read all decoded occurrences of a binary metadata key, in wire order.
// The ordinary metadata lookup still returns the first occurrence for compatibility.
func grpcBinaryMetadataValues(md map[string]string, k string) []string {
	multi := mdBinKey(k)
	if alHas(md, multi) {
		return mdBinDecode(md[multi], 0, nil)
	} else if (alTruthy(endsWith(k, "-bin")) && alHas(md, k)) {
		return []any{md[k]}
	} else {
		return nil
	}
}

// Decode binary metadata, retaining repeated occurrences and dropping malformed values.
// local
func mdFromWire(hdrs map[string]string, keys []string, acc map[string]string) map[string]string {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		v := hdrs[k]
		if alTruthy(endsWith(k, "-bin")) {
			ds := mdBinDecode(v, 0, nil)
			return mdFromWire(
				hdrs,
				alTail(keys),
				func() any {
					if (ds == nil) {
						return acc
					} else if (alTail(ds) == nil) {
						return alPut(acc, k, alHead(ds))
					} else {
						return alPut(alPut(acc, k, alHead(ds)), mdBinKey(k), v)
					}
				}(),
			)
		} else {
			return mdFromWire(hdrs, alTail(keys), alPut(acc, k, v))
		}
	}
}

// Decode all "-bin" values of a header map.
func mdDecode(hdrs map[string]string) map[string]string {
	return mdFromWire(hdrs, mapKeys(hdrs), map[any]any{})
}

// Convert a list of header pairs into a map (later duplicates overwrite earlier ones).
func pairsToMap(ps []struct{ Head string; Tail string }, acc map[string]string) map[string]string {
	if (ps == nil) {
		return acc
	} else {
		return pairsToMap(alTail(ps), alPut(acc, alHead(alHead(ps)), alTail(alHead(ps))))
	}
}

// True when a content-type names the gRPC protocol ("application/grpc", "+proto", ";params").
func grpcContentTypeP(ct string) bool {
	c := stringDowncase(ct)
	return (alEqual(c, "application/grpc") ||
		alTruthy(startsWith(c, "application/grpc+")) ||
		alTruthy(startsWith(c, "application/grpc;")))
}

// Validated request header block: err is "" when well-formed.
type GsReqHdrs struct {
	Err string
	Pseudo map[string]string
	Headers map[string]string
}

func makeGsreqhdrs(err string, pseudo map[string]string, headers map[string]string) GsReqHdrs {
	return GsReqHdrs{Err: err, Pseudo: pseudo, Headers: headers}
}

// Per-connection HTTP/2 control-frame and rapid-reset flood counters (CVE-2019-9512/9515, CVE-2023-44487).
type GsFlood struct {
	CtlFrames int64
	Opened int64
	Resets int64
}

func makeGsflood(ctlFrames int64, opened int64, resets int64) GsFlood {
	return GsFlood{CtlFrames: ctlFrames, Opened: opened, Resets: resets}
}

// Construct zeroed flood counters for a fresh gRPC HTTP/2 connection.
func gsFloodNew() GsFlood {
	return makeGsflood(0, 0, 0)
}

// Count one non-ACK PING or SETTINGS control frame; returns nil once the 1024-frame flood cap is exceeded.
func gsFloodCtl(fl GsFlood) *GsFlood {
	n := alWrap((gsfloodCtlFrames(fl) + 1))
	if (n > 1024) {
		return nil
	} else {
		return gsfloodWithCtlFrames(fl, n)
	}
}

// Count one newly opened peer stream for rapid-reset ratio accounting.
func gsFloodOpen(fl GsFlood) GsFlood {
	return gsfloodWithOpened(fl, alWrap((gsfloodOpened(fl) + 1)))
}

// Count one peer RST_STREAM; returns nil once resets exceed opened/2 + 100 (CVE-2023-44487 rapid-reset cap).
func gsFloodReset(fl GsFlood) *GsFlood {
	nr := alWrap((gsfloodResets(fl) + 1))
	if (nr > alWrap((alShr(gsfloodOpened(fl), 1) + 100))) {
		return nil
	} else {
		return gsfloodWithResets(fl, nr)
	}
}

// Connection-specific header names forbidden in HTTP/2 (RFC 9113 Section 8.2.2).
// local
func connSpecificP(k string) bool {
	return (alEqual(k, "connection") ||
		alEqual(k, "keep-alive") ||
		alEqual(k, "proxy-connection") ||
		alEqual(k, "transfer-encoding") ||
		alEqual(k, "upgrade"))
}

// True when a header value holds only RFC 9110 field-content bytes (HTAB, SP, VCHAR, obs-text; no CTL/DEL).
// local
func hvOkLoop(v string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if alTruthy(func() any {
		c := alAt(v, i)
		return (((c < 32) && (!(c == 9))) || (c == 127))
	}()) {
		return nil
	} else {
		return hvOkLoop(v, alWrap((i + 1)), n)
	}
}

// True for ASCII SP or HTAB.
// local
func wsByteP(c int64) bool {
	return ((c == 32) || (c == 9))
}

// RFC 9113 Section 8.2.1 field value check: valid field-content bytes only and no leading or trailing SP/HTAB.
// local
func hvOk(v string) bool {
	n := alLen(v)
	return (alTruthy(hvOkLoop(v, 0, n)) &&
		((n == 0) || (!(alTruthy(wsByteP(alAt(v, 0))) || alTruthy(wsByteP(alAt(v, alWrap((n - 1)))))))))
}

// True for a lowercase RFC 9110 tchar byte (RFC 9113 Section 8.2.1 regular field-name alphabet).
// local
func hnTcharLowerP(c int64) bool {
	return (((c >= 97) && (c <= 122)) ||
		((c >= 48) && (c <= 57)) ||
		(c == 45) ||
		(c == 95) ||
		(c == 46) ||
		(c == 33) ||
		(c == 35) ||
		(c == 36) ||
		(c == 37) ||
		(c == 38) ||
		(c == 39) ||
		(c == 42) ||
		(c == 43) ||
		(c == 94) ||
		(c == 96) ||
		(c == 124) ||
		(c == 126))
}

// True when a header name consists strictly of lowercase RFC 9110 tchar bytes.
// local
func hnOkLoop(k string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if alTruthy(hnTcharLowerP(alAt(k, i))) {
		return hnOkLoop(k, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// True for a non-empty RFC 9110 token (tchar including A-Z, for :method).
// local
func pseudoTokenLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return (n > 0)
	} else if alTruthy(func() any {
		c := alAt(s, i)
		return alOr(((c >= 65) && (c <= 90)), func() any { return hnTcharLowerP(c) })
	}()) {
		return pseudoTokenLoop(s, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// True for an ASCII letter (A-Z or a-z).
// local
func asciiAlphaP(c int64) bool {
	return (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)))
}

// True for an RFC 3986 Section 3.1 scheme tail: *(ALPHA / DIGIT / "+" / "-" / ".").
// local
func pseudoSchemeLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if alTruthy(func() any {
		c := alAt(s, i)
		return alOr(
			asciiAlphaP(c),
			func() any {
				return (((c >= 48) && (c <= 57)) || (c == 43) || (c == 45) || (c == 46))
			},
		)
	}()) {
		return pseudoSchemeLoop(s, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// True for a valid RFC 3986 :scheme pseudo-header.
// local
func pseudoSchemeOk(s string) bool {
	return ((alLen(s) > 0) &&
		alTruthy(asciiAlphaP(alAt(s, 0))) &&
		alTruthy(pseudoSchemeLoop(s, 1, alLen(s))))
}

// True for a valid RFC 9113 Section 8.3.1 :authority or host value (non-empty host[:port]).
// local
func pseudoAuthorityOk(a string) bool {
	return ((alLen(a) > 0) && alTruthy(h1x.validHostValueP(a)))
}

// True for message-framing/routing headers forbidden in trailers (RFC 9110 Section 6.5.1).
// local
func gsForbiddenTrailerP(k string) bool {
	return (alEqual(k, "content-length") || alEqual(k, "host") || alEqual(k, "te"))
}

// Parse a non-empty decimal content-length value, or -1 if malformed or overflowing.
// local
func gsParseClen(v string) int64 {
	if (alLen(v) == 0) {
		return -1
	} else {
		return parseDigits(v, 0, alLen(v), 0)
	}
}

// Declared request content-length from validated headers, or -1 when absent.
func gsHdrClen(hs map[string]string) int64 {
	if alHas(hs, "content-length") {
		return gsParseClen(hs["content-length"])
	} else {
		return -1
	}
}

// True for a valid RFC 9113 Section 8.3.1 :path (visible non-space ASCII; starts with '/' or '*' for OPTIONS).
// local
func pseudoPathOk(method string, scheme string, path string) bool {
	n := alLen(path)
	sl := stringDowncase(scheme)
	return ((n > 0) &&
		alTruthy(pathOkLoop(path, 0, n)) &&
		((!(alEqual(sl, "http") || alEqual(sl, "https"))) ||
			(alAt(path, 0) == 47) ||
			(alEqual(method, "OPTIONS") && alEqual(path, "*"))))
}

// A failed header validation result carrying detail d.
func makeGsreqhdrsErr(ps map[string]string, hs map[string]string, d string) GsReqHdrs {
	return makeGsreqhdrs(d, ps, hs)
}

// Join each field once, in wire order, keeping cookies' distinct HTTP/2 separator.
// local
func gsJoinHdrs(frags map[string][]string, ks []string, out map[string]string) map[string]string {
	if (ks == nil) {
		return out
	} else {
		k := alHead(ks)
		parts := frags[k]
		return gsJoinHdrs(frags, alTail(ks), alPut(out, k, bytesConcat(reverse(parts))))
	}
}

// Validate decoded fields in wire order; hold duplicates as fragments until the entire list is valid.
func gsParseHdrs(pairs []struct{ Head string; Tail string }, trailersP bool, seenReg bool, r GsReqHdrs, frags map[string][]string) GsReqHdrs {
	if (pairs == nil) {
		return gsreqhdrsWithHeaders(
			r,
			func() any { if alTruthy(trailersP) { return map[any]any{} }; return gsJoinHdrs(frags, mapKeys(frags), map[any]any{}) }(),
		)
	} else {
		k := alHead(alHead(pairs))
		v := alTail(alHead(pairs))
		ps := gsreqhdrsPseudo(r)
		hs := gsreqhdrsHeaders(r)
		if (alLen(k) == 0) {
			return makeGsreqhdrsErr(ps, hs, "empty header name")
		} else if (!alTruthy(hvOk(v))) {
			return makeGsreqhdrsErr(ps, hs, "invalid header value")
		} else if (alAt(k, 0) == 58) {
			if alTruthy(trailersP) {
				return makeGsreqhdrsErr(ps, hs, "pseudo-header in trailers")
			} else if alTruthy(seenReg) {
				return makeGsreqhdrsErr(ps, hs, "pseudo-header after regular header")
			} else if (!(alEqual(k, ":method") ||
				alEqual(k, ":scheme") ||
				alEqual(k, ":path") ||
				alEqual(k, ":authority"))) {
				return makeGsreqhdrsErr(ps, hs, alCat("unknown pseudo-header ", k))
			} else if alHas(ps, k) {
				return makeGsreqhdrsErr(ps, hs, alCat("duplicate pseudo-header ", k))
			} else {
				return gsParseHdrs(alTail(pairs), trailersP, nil, gsreqhdrsWithPseudo(r, alPut(ps, k, v)), frags)
			}
		} else if (!(alTruthy(hnOkLoop(k, 0, alLen(k))))) {
			return makeGsreqhdrsErr(ps, hs, "invalid header name")
		} else if alTruthy(connSpecificP(k)) {
			return makeGsreqhdrsErr(ps, hs, alCat("connection-specific header ", k))
		} else if (alTruthy(trailersP) && alTruthy(gsForbiddenTrailerP(k))) {
			return makeGsreqhdrsErr(ps, hs, alCat("forbidden trailer header ", k))
		} else if alEqual(k, "te") {
			if ((!(alEqual(v, "trailers"))) || alHas(frags, "te")) {
				return makeGsreqhdrsErr(ps, hs, "te other than single trailers")
			} else {
				return gsParseHdrs(alTail(pairs), trailersP, true, r, alPut(frags, k, []any{v}))
			}
		} else if ((!alTruthy(trailersP)) && alEqual(k, "host")) {
			if (alHas(frags, "host") || (!alTruthy(pseudoAuthorityOk(v)))) {
				return makeGsreqhdrsErr(ps, hs, "duplicate or invalid host header")
			} else {
				return gsParseHdrs(alTail(pairs), trailersP, true, r, alPut(frags, k, []any{v}))
			}
		} else if ((!alTruthy(trailersP)) && alEqual(k, "content-length")) {
			n := gsParseClen(v)
			prev := alMapGetOr(frags, "content-length", nil)
			if (n < 0) {
				return makeGsreqhdrsErr(ps, hs, "invalid content-length")
			} else if ((!(prev == nil)) && (!(gsParseClen(alHead(prev)) == n))) {
				return makeGsreqhdrsErr(ps, hs, "conflicting content-length")
			} else {
				return gsParseHdrs(
					alTail(pairs),
					trailersP,
					true,
					r,
					func() any { if (prev == nil) { return alPut(frags, k, []any{v}) }; return frags }(),
				)
			}
		} else {
			prev := alMapGetOr(frags, k, nil)
			parts := func() any { if (prev == nil) { return []any{v} }; return alCons(v, alCons(func() any { if alEqual(k, "cookie") { return "; " }; return ", " }(), prev)) }()
			return gsParseHdrs(
				alTail(pairs),
				trailersP,
				true,
				r,
				func() any { if alTruthy(trailersP) { return frags }; return alPut(frags, k, parts) }(),
			)
		}
	}
}

// Check required request pseudo-headers and their syntax after parsing (RFC 9113 Section 8.3.1).
func gsReqHdrs(pairs []struct{ Head string; Tail string }) GsReqHdrs {
	r := gsParseHdrs(pairs, nil, nil, makeGsreqhdrs("", map[any]any{}, map[any]any{}), map[any]any{})
	ps := gsreqhdrsPseudo(r)
	hs := gsreqhdrsHeaders(r)
	if (!(alEqual(gsreqhdrsErr(r), ""))) {
		return r
	} else if (!(alHas(ps, ":method") && alHas(ps, ":scheme") && alHas(ps, ":path"))) {
		return gsreqhdrsWithErr(r, "missing required pseudo-header")
	} else {
		m := alGet(ps, ":method")
		sc := alGet(ps, ":scheme")
		p := alGet(ps, ":path")
		if (!(alTruthy(pseudoTokenLoop(m, 0, alLen(m))))) {
			return gsreqhdrsWithErr(r, "invalid :method pseudo-header")
		} else if (!alTruthy(pseudoSchemeOk(sc))) {
			return gsreqhdrsWithErr(r, "invalid :scheme pseudo-header")
		} else if (!(alTruthy(pseudoPathOk(m, sc, p)))) {
			return gsreqhdrsWithErr(r, "invalid :path pseudo-header")
		} else if (alHas(ps, ":authority") && (!(alTruthy(pseudoAuthorityOk(alGet(ps, ":authority")))))) {
			return gsreqhdrsWithErr(r, "invalid :authority pseudo-header")
		} else if (alHas(ps, ":authority") &&
			alHas(hs, "host") &&
			(!(alEqual(stringDowncase(alGet(ps, ":authority")), stringDowncase(alGet(hs, "host")))))) {
			return gsreqhdrsWithErr(r, "conflicting :authority and host")
		} else {
			return r
		}
	}
}

// Skip a length-prefixed HPACK literal without decoding its string bytes.
// local
func gsHpackSkipStr(block string, pos int64) int64 {
	_ = h2.acrH2HpackIntDecode(block, pos, 7)
	if false {
		return -1
	}
	if false {
		if (size > alWrap((alLen(block) - start))) {
			return -1
		} else {
			return alWrap((start + size))
		}
	}
	panic("non-exhaustive")
}

// Locate the end of a literal field; indexed fields and size updates end at the prefix integer.
// local
func gsHpackFieldEnd(block string, pos int64, prefix int64) int64 {
	_ = h2.acrH2HpackIntDecode(block, pos, prefix)
	if false {
		return -1
	}
	if false {
		if ((prefix == 7) || (prefix == 5)) {
			return next
		} else {
			val := func() any { if (idx == 0) { return gsHpackSkipStr(block, next) }; return next }()
			if (val < 0) {
				return -1
			} else {
				return gsHpackSkipStr(block, val)
			}
		}
	}
	panic("non-exhaustive")
}

// Decode one representation at a time, charging RFC 7541 field sizes and bounding leading dynamic
// table size updates before retaining any pair. On overflow close the connection.
func gsHpackDecode(ctx h2.Hpackctx, block string, pos int64, size int64, count int64, upds int64, acc []struct{ Head string; Tail string }) h2.Hpackdecoderes {
	if (pos == alLen(block)) {
		return h2.hpackok(reverse(acc), ctx)
	} else {
		b := alAt(block, pos)
		prefix := func() any {
			if (b >= 128) {
				return 7
			} else if (b >= 64) {
				return 6
			} else if (b >= 32) {
				return 5
			} else {
				return 4
			}
		}()
		next := gsHpackFieldEnd(block, pos, prefix)
		if (next < 0) {
			return h2.hpackerr("truncated HPACK representation")
		} else if ((prefix == 5) && (count > 0)) {
			return h2.hpackerr("HPACK size update after header field")
		} else if ((prefix == 5) && (upds >= 32)) {
			return h2.hpackerr("too many HPACK dynamic table size updates")
		} else if ((!(prefix == 5)) && (count >= 128)) {
			return h2.hpackerr("too many decoded header fields")
		} else {
			_ = h2.acrH2HpackDecode(ctx, alSub(block, pos, next))
			if false {
				return h2.hpackerr(detail)
			}
			if false {
				if (fields == nil) {
					return gsHpackDecode(ctx1, block, next, size, count, alWrap((upds + 1)), acc)
				} else {
					p := alHead(fields)
					total := alWrap((size + alWrap((32 + alWrap((alLen(alHead(p)) + alLen(alTail(p))))))))
					if (total > 65536) {
						return h2.hpackerr("decoded header list exceeds 64 KiB")
					} else {
						return gsHpackDecode(ctx1, block, next, total, alWrap((count + 1)), upds, alCons(p, acc))
					}
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Strip PADDED and PRIORITY fields from a HEADERS payload, failing closed to "" if truncated or over-padded.
func stripHeaders(flags int64, payload string) string {
	n := alLen(payload)
	padded := (!((flags & 8) == 0))
	prio := (!((flags & 32) == 0))
	start := alWrap((func() any { if alTruthy(padded) { return 1 }; return 0 }() + func() any { if alTruthy(prio) { return 5 }; return 0 }()))
	if (start > n) {
		return ""
	} else {
		pad := func() any { if alTruthy(padded) { return alAt(payload, 0) }; return 0 }()
		end := alWrap((n - pad))
		if (end <= start) {
			return ""
		} else {
			return alSub(payload, start, end)
		}
	}
}

// Strip PADDED bytes from a DATA payload, failing closed to "" if empty or over-padded.
func stripData(flags int64, payload string) string {
	if ((flags & 8) == 0) {
		return payload
	} else {
		n := alLen(payload)
		if (n <= 0) {
			return ""
		} else {
			end := alWrap((n - alAt(payload, 0)))
			if (end <= 1) {
				return ""
			} else {
				return alSub(payload, 1, end)
			}
		}
	}
}

// Sum of fragment lengths.
func chunksLen(xs []string, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else {
		return chunksLen(alTail(xs), alWrap((acc + alLen(alHead(xs)))))
	}
}

// Split an HPACK block into HEADERS + CONTINUATION frames no larger than max-frame (clamped >= 1 to guarantee progress).
func headerFrames(sid int64, block string, off int64, maxFrame int64, es bool, first bool, acc []string) string {
	n := alLen(block)
	pos := func() any {
		if (off < 0) {
			return 0
		} else if (off > n) {
			return n
		} else {
			return off
		}
	}()
	mf := func() any { if (maxFrame < 1) { return 16384 }; return maxFrame }()
	take := imin(alWrap((n - pos)), mf)
	last := (alWrap((pos + take)) >= n)
	flags := (func() any { if (alTruthy(first) && alTruthy(es)) { return 1 }; return 0 }() | func() any { if alTruthy(last) { return 4 }; return 0 }())
	frame := h2.acrH2EncodeFrame(
		func() any { if alTruthy(first) { return 1 }; return 9 }(),
		flags,
		sid,
		alSub(block, pos, alWrap((pos + take))),
	)
	acc1 := alCons(frame, acc)
	if alTruthy(last) {
		return bytesConcat(reverse(acc1))
	} else {
		return headerFrames(sid, block, alWrap((pos + take)), mf, es, nil, acc1)
	}
}

// Trailer pairs carrying grpc-status, an optional percent-encoded grpc-message, and validated custom
// metadata (the same rules as client metadata).
func statusPairs(status int64, message string, md map[string]string) []struct{ Head string; Tail string } {
	base := func() any { if (alLen(message) == 0) { return []any{alCons("grpc-status", alStr(status))} }; return []any{alCons("grpc-status", alStr(status)), alCons("grpc-message", grpcPctEncode(message))} }()
	return append(base, mdToWire(md, mapKeys(md), nil))
}

// Initial response header pairs for a gRPC response.
func respPairs() []struct{ Head string; Tail string } {
	return []any{
		alCons(":status", "200"),
		alCons("content-type", "application/grpc"),
		alCons("grpc-accept-encoding", "identity"),
	}
}

// Request headers for a call: gRPC content-type, te: trailers, optional grpc-timeout, user agent,
// and validated custom metadata.
func callHeaders(md map[string]string, timeoutMs int64) map[string]string {
	base := map[any]any{
		"content-type": "application/grpc",
		"te": "trailers",
		"user-agent": "alien-grpc/1.0",
	}
	b1 := func() any { if (timeoutMs > 0) { return alPut(base, "grpc-timeout", grpcFormatTimeout(timeoutMs)) }; return base }()
	return pairsToMap(mdToWire(md, mapKeys(md), nil), b1)
}

// Parse a grpc-status value: a decimal code, or -1 when malformed.
func parseStatus(s string) int64 {
	if ((alLen(s) == 0) || (alLen(s) > 2)) {
		return -1
	} else {
		v := parseDigits(s, 0, alLen(s), 0)
		if (v > 16) {
			return -1
		} else {
			return v
		}
	}
}

// Check every byte of a request :path from i (visible non-space ASCII only, preventing header injection).
// local
func pathOkLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if alTruthy(func() any {
		c := alAt(s, i)
		return ((c >= 33) && (c <= 126))
	}()) {
		return pathOkLoop(s, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// True for a non-empty HTTP/2 :path beginning with '/' and holding only visible ASCII bytes.
func grpcPathOk(path string) bool {
	return ((alLen(path) > 0) && (alAt(path, 0) == 47) && alTruthy(pathOkLoop(path, 0, alLen(path))))
}

// Summary of one validated RFC 9113 SETTINGS frame applied in O(K + M) instead of O(K * M).
type GrpcSettings struct {
	Err int64
	HasHt bool
	Ht int64
	MinHt int64
	Iw int64
	Mf int64
	Ms int64
}

func makeGrpcsettings(err int64, hasHt bool, ht int64, minHt int64, iw int64, mf int64, ms int64) GrpcSettings {
	return GrpcSettings{Err: err, HasHt: hasHt, Ht: ht, MinHt: minHt, Iw: iw, Mf: mf, Ms: ms}
}

// Return t iff SETTINGS payload p[off..n) contains any SETTINGS_INITIAL_WINDOW_SIZE (id 4) entry.
func grpcSettingsHasIwsP(p string, off int64, n int64) bool {
	if (off >= n) {
		return nil
	} else if (rdU16(p, off) == 4) {
		return true
	} else {
		return grpcSettingsHasIwsP(p, alWrap((off + 6)), n)
	}
}

// Single-pass RFC 9113 Section 6.5.2/6.5.3 SETTINGS validator checking in-order window overflow
// against max-win and tracking min HEADER_TABLE_SIZE so callers adjust streams and HPACK once.
// local
func parseSettingsGo(p string, off int64, n int64, oldIw int64, maxWin int64, fromServer bool, hasHt bool, ht int64, minHt int64, iw int64, mf int64, ms int64) GrpcSettings {
	if (off >= n) {
		return makeGrpcsettings(0, hasHt, ht, minHt, iw, mf, ms)
	} else {
		id := rdU16(p, off)
		v := rdU32(p, alWrap((off + 2)))
		next := alWrap((off + 6))
		if (id == 1) {
			return parseSettingsGo(
				p,
				next,
				n,
				oldIw,
				maxWin,
				fromServer,
				true,
				v,
				func() any { if alTruthy(hasHt) { return imin(minHt, v) }; return v }(),
				iw,
				mf,
				ms,
			)
		} else if (id == 2) {
			if alTruthy(func() any { if alTruthy(fromServer) { return (!(v == 0)) }; return (v > 1) }()) {
				return makeGrpcsettings(1, nil, 0, 0, iw, mf, ms)
			} else {
				return parseSettingsGo(p, next, n, oldIw, maxWin, fromServer, hasHt, ht, minHt, iw, mf, ms)
			}
		} else if (id == 3) {
			return parseSettingsGo(p, next, n, oldIw, maxWin, fromServer, hasHt, ht, minHt, iw, mf, v)
		} else if (id == 4) {
			if ((v > 2147483647) || (alWrap((maxWin + alWrap((v - oldIw)))) > 2147483647)) {
				return makeGrpcsettings(3, nil, 0, 0, iw, mf, ms)
			} else {
				return parseSettingsGo(p, next, n, oldIw, maxWin, fromServer, hasHt, ht, minHt, v, mf, ms)
			}
		} else if (id == 5) {
			if ((v < 16384) || (v > 16777215)) {
				return makeGrpcsettings(1, nil, 0, 0, iw, mf, ms)
			} else {
				return parseSettingsGo(p, next, n, oldIw, maxWin, fromServer, hasHt, ht, minHt, iw, v, ms)
			}
		} else {
			return parseSettingsGo(p, next, n, oldIw, maxWin, fromServer, hasHt, ht, minHt, iw, mf, ms)
		}
	}
}

// Validate SETTINGS payload p in O(K), checking intermediate INITIAL_WINDOW_SIZE overflow against max-win.
func grpcParseSettings(p string, oldIw int64, maxWin int64, oldMf int64, oldMs int64, fromServer bool) GrpcSettings {
	return parseSettingsGo(p, 0, alLen(p), oldIw, maxWin, fromServer, nil, 0, 0, oldIw, oldMf, oldMs)
}

