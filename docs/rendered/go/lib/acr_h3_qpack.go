// [Alien pure view (go) | 79 fns, 6 structs | 0 effectful]
package acr_h3_qpack

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }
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
func alNarrow[T any](x any) T {
	var zero T
	if x == nil { return zero }
	if v, ok := x.(T); ok { return v }
	switch any(zero).(type) {
	case int64:
		if n, ok := x.(int); ok { return any(int64(n)).(T) }
		if p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }
	case *int64:
		switch n := x.(type) {
		case int64: return any(&n).(T)
		case int: v := int64(n); return any(&v).(T)
		}
	case *string:
		if s, ok := x.(string); ok { return any(&s).(T) }
	case *bool:
		if b, ok := x.(bool); ok { return any(&b).(T) }
	case *float64:
		if f, ok := x.(float64); ok { return any(&f).(T) }
	}
	return x.(T)
}

// module acr_h3_qpack

// export: qpackentry, make-qpackentry, qpackentry-abs-idx, qpackentry-name, qpackentry-value, qpackentry-size, qpacksecref, make-qpacksecref, qpacksecref-ric, qpacksecref-min-ref, qpacktable, make-qpacktable, qpacktable-max-cap, qpacktable-peer-max-cap, qpacktable-cap, qpacktable-size, qpacktable-insert-count, qpacktable-dropped-count, qpacktable-known-received, qpacktable-max-blocked, qpacktable-entries, qpacktable-unacked, qpacktable-unacked-count, qpacktable-huff, qpackstreamres, qpackstreamres-tbl, qpackstreamres-rest, qpackstreamres-err, qpackencres, qpackencres-tbl, qpackencres-enc-insts, qpackencres-block, qpackencres-ric, qpackdecres, qpackdecres-status, qpackdecres-fields, qpackdecres-ric, qpackdecres-err, qpack-static-count, qpack-static-name, qpack-static-val, qpack-static-entry, qpack-static-find, qpack-encode-int, qpack-decode-int, qpack-encode-str, qpack-decode-str, qpack-entry-size, qpack-table-new, qpack-table-new-encoder, qpack-table-set-cap, qpack-table-insert, qpack-table-get-abs, qpack-table-find, qpack-table-blocked-count, qpack-encode-ric, qpack-decode-ric, qpack-enc-set-cap, qpack-enc-insert-name-ref, qpack-enc-insert-literal, qpack-enc-duplicate, qpack-enc-section-ack, qpack-enc-stream-cancel, qpack-enc-ic-inc, qpack-enc-stream-need, qpack-apply-encoder-stream, qpack-apply-decoder-stream, qpack-encode-field-section-static, qpack-decode-field-section-static, qpack-encode-section-dyn, qpack-encode-section-stream, qpack-decode-section-dyn

// import acr_huff as huff

// import result as res

// Largest prefix integer accepted (2^53 - 1) so arithmetic never overflows 61-bit fixnums.
// local
func qintMax() int64 {
	return 9007199254740991
}

// Maximum uncompressed field section size (RFC 9114 Section 4.2.2) and field line count.
// local
func maxFieldSectionSize() int64 {
	return 65536
}

// local
func maxFieldLines() int64 {
	return 1024
}

// Hard ceiling on dynamic table capacity to prevent unbounded memory claims.
// local
func hardMaxTableCap() int64 {
	return 65536
}

// Maximum tracked unacknowledged dynamic field sections per connection (RFC 9204 DoS bound).
// local
func maxUnackedSections() int64 {
	return 256
}

// Emit the continuation bytes of a prefix integer, 7 bits at a time.
// local
func qintTail(v int64, acc []string) string {
	if (v < 128) {
		return bytesConcat(reverse(alCons(bytesByte(v), acc)))
	} else {
		return qintTail(alShr(v, 7), alCons(bytesByte((128 | (v & 127))), acc))
	}
}

// Encode v with an n-bit prefix (clamped to 1..8, v >= 0); flags supplies the bits above the prefix.
func qpackEncodeInt(flags int64, n int64, v int64) string {
	nb := func() any {
		if (n < 1) {
			return 1
		} else if (n > 8) {
			return 8
		} else {
			return n
		}
	}()
	val := func() any { if (v < 0) { return 0 }; return v }()
	maxp := alWrap((alWrap(alShl(1, nb)) - 1))
	fmask := (flags & (255 ^ maxp))
	if (val < maxp) {
		return bytesByte((fmask | val))
	} else {
		return alCat(bytesByte((fmask | maxp)), qintTail(alWrap((val - maxp)), nil))
	}
}

// Fold continuation bytes, rejecting shifts beyond 49 bits and values above qint-max.
// local
func qintLoop(s string, off int64, acc int64, shift int64) *struct{ Head int64; Tail int64 } {
	if ((off >= alLen(s)) || (shift > 49)) {
		return nil
	} else if (alAt(s, off) < 128) {
		v := alWrap((acc + alWrap(alShl(alAt(s, off), shift))))
		if ((v < 0) || (v > qintMax())) {
			return nil
		} else {
			return alCons(v, alWrap((off + 1)))
		}
	} else {
		return qintLoop(
			s,
			alWrap((off + 1)),
			alWrap((acc + alWrap(alShl((alAt(s, off) & 127), shift)))),
			alWrap((shift + 7)),
		)
	}
}

// Decode an n-bit prefix integer at off as (value . next-offset), or nil when truncated/oversized.
func qpackDecodeInt(s string, off int64, n int64) *struct{ Head int64; Tail int64 } {
	if ((off < 0) || (off >= alLen(s)) || (n < 1) || (n > 8)) {
		return nil
	} else {
		maxp := alWrap((alWrap(alShl(1, n)) - 1))
		v := (alAt(s, off) & maxp)
		if (v < maxp) {
			return alCons(v, alWrap((off + 1)))
		} else {
			return qintLoop(s, alWrap((off + 1)), maxp, 0)
		}
	}
}

// Encode a string literal with an n-bit length prefix under flags, optionally using Huffman coding
// when use-huff is set and the Huffman form is strictly shorter than raw bytes.
func qpackEncodeStr(flags int64, n int64, s string, useHuff bool, ht *huff.Hufftable) string {
	if (alTruthy(useHuff) && (!(ht == nil)) && (alLen(s) > 0)) {
		hs := huff.acrHuffEncodeWith(ht, s)
		if (alLen(hs) < alLen(s)) {
			return alCat(qpackEncodeInt((flags | alWrap(alShl(1, n))), n, alLen(hs)), hs)
		} else {
			return alCat(qpackEncodeInt(flags, n, alLen(s)), s)
		}
	} else {
		return alCat(qpackEncodeInt(flags, n, alLen(s)), s)
	}
}

// Decode a string literal whose H bit is bit n of the first byte, enforcing max-out decoded bytes.
// Rejects Huffman strings when allow-huff is nil, and rejects invalid RFC 7541 padding/EOS when t.
func qpackDecodeStr(s string, off int64, n int64, allowHuff bool, ht *huff.Hufftable, maxOut int64) *struct{ Head string; Tail int64 } {
	if ((off < 0) || (off >= alLen(s)) || (n < 1) || (n > 7)) {
		return nil
	} else {
		hbit := (!((alAt(s, off) & alWrap(alShl(1, n))) == 0))
		if (alTruthy(hbit) && (!alTruthy(allowHuff))) {
			return nil
		} else {
			r := qpackDecodeInt(s, off, n)
			if ((r == nil) || (alHead(r) < 0) || (alHead(r) > alWrap((alLen(s) - alTail(r))))) {
				return nil
			} else {
				start := alTail(r)
				end := alWrap((start + alHead(r)))
				if (!alTruthy(hbit)) {
					if (alHead(r) > maxOut) {
						return nil
					} else {
						return alCons(alSub(s, start, end), end)
					}
				} else {
					tbl := func() any { if (ht == nil) { return huff.acrHuffBuildTable() }; return ht }()
					_ = huff.acrHuffDecodeRangeWith(tbl, s, start, end, maxOut)
					if false {
						return alCons(v, end)
					}
					if false {
						return nil
					}
					panic("non-exhaustive")
				}
			}
		}
	}
}

// Number of RFC 9204 static table entries.
func qpackStaticCount() int64 {
	return 99
}

// Zero-allocation O(1) lookup of static table field name for indices 0..49.
// local
func stNameLo(i int64) string {
	__xar_case_k := i
	switch __xar_case_k {
	case 0:
		return ":authority"
	case 1:
		return ":path"
	case 2:
		return "age"
	case 3:
		return "content-disposition"
	case 4:
		return "content-length"
	case 5:
		return "cookie"
	case 6:
		return "date"
	case 7:
		return "etag"
	case 8:
		return "if-modified-since"
	case 9:
		return "if-none-match"
	case 10:
		return "last-modified"
	case 11:
		return "link"
	case 12:
		return "location"
	case 13:
		return "referer"
	case 14:
		return "set-cookie"
	case 15:
		return ":method"
	case 16:
		return ":method"
	case 17:
		return ":method"
	case 18:
		return ":method"
	case 19:
		return ":method"
	case 20:
		return ":method"
	case 21:
		return ":method"
	case 22:
		return ":scheme"
	case 23:
		return ":scheme"
	case 24:
		return ":status"
	case 25:
		return ":status"
	case 26:
		return ":status"
	case 27:
		return ":status"
	case 28:
		return ":status"
	case 29:
		return "accept"
	case 30:
		return "accept"
	case 31:
		return "accept-encoding"
	case 32:
		return "accept-ranges"
	case 33:
		return "access-control-allow-headers"
	case 34:
		return "access-control-allow-headers"
	case 35:
		return "access-control-allow-origin"
	case 36:
		return "cache-control"
	case 37:
		return "cache-control"
	case 38:
		return "cache-control"
	case 39:
		return "cache-control"
	case 40:
		return "cache-control"
	case 41:
		return "cache-control"
	case 42:
		return "content-encoding"
	case 43:
		return "content-encoding"
	case 44:
		return "content-type"
	case 45:
		return "content-type"
	case 46:
		return "content-type"
	case 47:
		return "content-type"
	case 48:
		return "content-type"
	case 49:
		return "content-type"
	default:
		return ""
	}
}

// Zero-allocation O(1) lookup of static table field name for indices 50..98.
// local
func stNameHi(i int64) string {
	__xar_case_k := i
	switch __xar_case_k {
	case 50:
		return "content-type"
	case 51:
		return "content-type"
	case 52:
		return "content-type"
	case 53:
		return "content-type"
	case 54:
		return "content-type"
	case 55:
		return "range"
	case 56:
		return "strict-transport-security"
	case 57:
		return "strict-transport-security"
	case 58:
		return "strict-transport-security"
	case 59:
		return "vary"
	case 60:
		return "vary"
	case 61:
		return "x-content-type-options"
	case 62:
		return "x-xss-protection"
	case 63:
		return ":status"
	case 64:
		return ":status"
	case 65:
		return ":status"
	case 66:
		return ":status"
	case 67:
		return ":status"
	case 68:
		return ":status"
	case 69:
		return ":status"
	case 70:
		return ":status"
	case 71:
		return ":status"
	case 72:
		return "accept-language"
	case 73:
		return "access-control-allow-credentials"
	case 74:
		return "access-control-allow-credentials"
	case 75:
		return "access-control-allow-headers"
	case 76:
		return "access-control-allow-methods"
	case 77:
		return "access-control-allow-methods"
	case 78:
		return "access-control-allow-methods"
	case 79:
		return "access-control-expose-headers"
	case 80:
		return "access-control-request-headers"
	case 81:
		return "access-control-request-method"
	case 82:
		return "access-control-request-method"
	case 83:
		return "alt-svc"
	case 84:
		return "authorization"
	case 85:
		return "content-security-policy"
	case 86:
		return "early-data"
	case 87:
		return "expect-ct"
	case 88:
		return "forwarded"
	case 89:
		return "if-range"
	case 90:
		return "origin"
	case 91:
		return "purpose"
	case 92:
		return "server"
	case 93:
		return "timing-allow-origin"
	case 94:
		return "upgrade-insecure-requests"
	case 95:
		return "user-agent"
	case 96:
		return "x-forwarded-for"
	case 97:
		return "x-frame-options"
	case 98:
		return "x-frame-options"
	default:
		return ""
	}
}

// Zero-allocation O(1) lookup of static table field value for indices 0..49.
// local
func stValLo(i int64) string {
	__xar_case_k := i
	switch __xar_case_k {
	case 1:
		return "/"
	case 2:
		return "0"
	case 4:
		return "0"
	case 15:
		return "CONNECT"
	case 16:
		return "DELETE"
	case 17:
		return "GET"
	case 18:
		return "HEAD"
	case 19:
		return "OPTIONS"
	case 20:
		return "POST"
	case 21:
		return "PUT"
	case 22:
		return "http"
	case 23:
		return "https"
	case 24:
		return "103"
	case 25:
		return "200"
	case 26:
		return "304"
	case 27:
		return "404"
	case 28:
		return "503"
	case 29:
		return "*/*"
	case 30:
		return "application/dns-message"
	case 31:
		return "gzip, deflate, br"
	case 32:
		return "bytes"
	case 33:
		return "cache-control"
	case 34:
		return "content-type"
	case 35:
		return "*"
	case 36:
		return "max-age=0"
	case 37:
		return "max-age=2592000"
	case 38:
		return "max-age=604800"
	case 39:
		return "no-cache"
	case 40:
		return "no-store"
	case 41:
		return "public, max-age=31536000"
	case 42:
		return "br"
	case 43:
		return "gzip"
	case 44:
		return "application/dns-message"
	case 45:
		return "application/javascript"
	case 46:
		return "application/json"
	case 47:
		return "application/x-www-form-urlencoded"
	case 48:
		return "image/gif"
	case 49:
		return "image/jpeg"
	default:
		return ""
	}
}

// Zero-allocation O(1) lookup of static table field value for indices 50..98.
// local
func stValHi(i int64) string {
	__xar_case_k := i
	switch __xar_case_k {
	case 50:
		return "image/png"
	case 51:
		return "text/css"
	case 52:
		return "text/html; charset=utf-8"
	case 53:
		return "text/plain"
	case 54:
		return "text/plain;charset=utf-8"
	case 55:
		return "bytes=0-"
	case 56:
		return "max-age=31536000"
	case 57:
		return "max-age=31536000; includesubdomains"
	case 58:
		return "max-age=31536000; includesubdomains; preload"
	case 59:
		return "accept-encoding"
	case 60:
		return "origin"
	case 61:
		return "nosniff"
	case 62:
		return "1; mode=block"
	case 63:
		return "100"
	case 64:
		return "204"
	case 65:
		return "206"
	case 66:
		return "302"
	case 67:
		return "400"
	case 68:
		return "403"
	case 69:
		return "421"
	case 70:
		return "425"
	case 71:
		return "500"
	case 73:
		return "FALSE"
	case 74:
		return "TRUE"
	case 75:
		return "*"
	case 76:
		return "get"
	case 77:
		return "get, post, options"
	case 78:
		return "options"
	case 79:
		return "content-length"
	case 80:
		return "content-type"
	case 81:
		return "get"
	case 82:
		return "post"
	case 83:
		return "clear"
	case 85:
		return "script-src 'none'; object-src 'none'; base-uri 'none'"
	case 86:
		return "1"
	case 91:
		return "prefetch"
	case 93:
		return "*"
	case 94:
		return "1"
	case 97:
		return "deny"
	case 98:
		return "sameorigin"
	default:
		return ""
	}
}

// Static table field name for index i (0..98).
func qpackStaticName(i int64) string {
	if (i < 50) {
		return stNameLo(i)
	} else {
		return stNameHi(i)
	}
}

// Static table field value for index i (0..98).
func qpackStaticVal(i int64) string {
	if (i < 50) {
		return stValLo(i)
	} else {
		return stValHi(i)
	}
}

// Static table entry i (0..98) as (name . value).
func qpackStaticEntry(i int64) struct{ Head string; Tail string } {
	return struct{ Head string; Tail string }{Head: qpackStaticName(i), Tail: qpackStaticVal(i)}
}

// Linear scan of static table entries from i..98; returns matching index or -1.
// local
func stFindLoop(name string, value string, wantValue bool, i int64) int64 {
	if (i >= 99) {
		return -1
	} else if (alEqual(qpackStaticName(i), name) &&
		((!alTruthy(wantValue)) || alEqual(qpackStaticVal(i), value))) {
		return i
	} else {
		return stFindLoop(name, value, wantValue, alWrap((i + 1)))
	}
}

// Find first static table entry matching name (and value when want-value), or -1.
func qpackStaticFind(name string, value string, wantValue bool) int64 {
	return stFindLoop(name, value, wantValue, 0)
}

// One entry stored in the QPACK dynamic table with its RFC 9204 Section 3.2.1 byte size.
type QpackEntry struct {
	AbsIdx int64
	Name string
	Value string
	Size int64
}

func makeQpackentry(absIdx int64, name string, value string, size int64) QpackEntry {
	return QpackEntry{AbsIdx: absIdx, Name: name, Value: value, Size: size}
}

// One unacknowledged field section sent on a stream: its Required Insert Count (> 0) and lowest
// referenced absolute dynamic entry index (>= 0, < ric).
type QpackSecRef struct {
	Ric int64
	MinRef int64
}

func makeQpacksecref(ric int64, minRef int64) QpackSecRef {
	return QpackSecRef{Ric: ric, MinRef: minRef}
}

// QPACK dynamic table state: FIFO ring indexed by absolute insert count, peer's advertised
// SETTINGS_QPACK_MAX_TABLE_CAPACITY (for MaxEntries), per-stream unacknowledged refs with a running
// section count, and Huffman table.
type QpackTable struct {
	MaxCap int64
	PeerMaxCap int64
	Cap int64
	Size int64
	InsertCount int64
	DroppedCount int64
	KnownReceived int64
	MaxBlocked int64
	Entries map[int64]QpackEntry
	Unacked map[int64][]QpackSecRef
	UnackedCount int64
	Huff huff.Hufftable
}

func makeQpacktable(maxCap int64, peerMaxCap int64, cap int64, size int64, insertCount int64, droppedCount int64, knownReceived int64, maxBlocked int64, entries map[int64]QpackEntry, unacked map[int64][]QpackSecRef, unackedCount int64, huff huff.Hufftable) QpackTable {
	return QpackTable{MaxCap: maxCap, PeerMaxCap: peerMaxCap, Cap: cap, Size: size, InsertCount: insertCount, DroppedCount: droppedCount, KnownReceived: knownReceived, MaxBlocked: maxBlocked, Entries: entries, Unacked: unacked, UnackedCount: unackedCount, Huff: huff}
}

// Result of applying an encoder or decoder unidirectional stream buffer.
type QpackStreamRes struct {
	Tbl QpackTable
	Rest string
	Err int64
}

func makeQpackstreamres(tbl QpackTable, rest string, err int64) QpackStreamRes {
	return QpackStreamRes{Tbl: tbl, Rest: rest, Err: err}
}

// Result of dynamic QPACK field section encoding: updated table, encoder stream bytes, block, and RIC.
type QpackEncRes struct {
	Tbl QpackTable
	EncInsts string
	Block string
	Ric int64
}

func makeQpackencres(tbl QpackTable, encInsts string, block string, ric int64) QpackEncRes {
	return QpackEncRes{Tbl: tbl, EncInsts: encInsts, Block: block, Ric: ric}
}

// Result of dynamic QPACK field section decoding: status 0 ok, 1 blocked (needs ric), 2 error (512).
type QpackDecRes struct {
	Status int64
	Fields []struct{ Head string; Tail string }
	Ric int64
	Err int64
}

func makeQpackdecres(status int64, fields []struct{ Head string; Tail string }, ric int64, err int64) QpackDecRes {
	return QpackDecRes{Status: status, Fields: fields, Ric: ric, Err: err}
}

// RFC 9204 Section 3.2.1 entry size: len(name) + len(value) + 32.
func qpackEntrySize(name string, value string) int64 {
	return alWrap((32 + alWrap((alLen(name) + alLen(value)))))
}

// Construct an empty QPACK dynamic table bounded by max-cap and max-blocked streams.
func qpackTableNew(maxCap int64, maxBlocked int64) QpackTable {
	mc := func() any {
		if (maxCap < 0) {
			return 0
		} else if (maxCap > hardMaxTableCap()) {
			return hardMaxTableCap()
		} else {
			return maxCap
		}
	}()
	mb := func() any {
		if (maxBlocked < 0) {
			return 0
		} else if (maxBlocked > 1024) {
			return 1024
		} else {
			return maxBlocked
		}
	}()
	return makeQpacktable(
		mc,
		mc,
		0,
		0,
		0,
		0,
		0,
		mb,
		map[any]any{},
		map[any]any{},
		0,
		huff.acrHuffBuildTable(),
	)
}

// Construct an encoder QPACK dynamic table storing peer's advertised SETTINGS_QPACK_MAX_TABLE_CAPACITY
// separately from the active capacity eff-cap (RFC 9204 Section 3.2.3 & Section 4.5.1.1).
func qpackTableNewEncoder(peerMaxCap int64, effCap int64, maxBlocked int64) *QpackTable {
	if ((peerMaxCap < 0) || (effCap < 0)) {
		return nil
	} else {
		pmc := func() any { if (peerMaxCap > qintMax()) { return qintMax() }; return peerMaxCap }()
		lim := func() any { if (pmc < hardMaxTableCap()) { return pmc }; return hardMaxTableCap() }()
		ec := func() any { if (effCap > lim) { return lim }; return effCap }()
		mb := func() any {
			if (maxBlocked < 0) {
				return 0
			} else if (maxBlocked > 1024) {
				return 1024
			} else {
				return maxBlocked
			}
		}()
		return makeQpacktable(
			ec,
			pmc,
			ec,
			0,
			0,
			0,
			0,
			mb,
			map[any]any{},
			map[any]any{},
			0,
			huff.acrHuffBuildTable(),
		)
	}
}

// True when a QpackTable's counters, caps, and entry map length are structurally consistent.
// local
func tableConsistentP(t QpackTable) bool {
	mc := qpacktableMaxCap(t)
	cap_2 := qpacktableCap(t)
	sz := qpacktableSize(t)
	ic := qpacktableInsertCount(t)
	dr := qpacktableDroppedCount(t)
	return ((mc >= 0) &&
		(mc <= hardMaxTableCap()) &&
		(cap_2 >= 0) &&
		(cap_2 <= mc) &&
		(sz >= 0) &&
		(dr >= 0) &&
		(ic >= dr) &&
		(alLen(qpacktableEntries(t)) == alWrap((ic - dr))))
}

// Evict oldest entries (lowest absolute indices) until current size <= target-size.
// local
func evictLoop(entries map[int64]QpackEntry, size int64, dropped int64, ic int64, target int64) struct{ Head map[int64]QpackEntry; Tail struct{ Head int64; Tail int64 } } {
	if ((size <= target) || (dropped >= ic)) {
		return struct{ Head map[int64]QpackEntry; Tail struct{ Head int64; Tail int64 } }{Head: entries, Tail: alCons(func() any { if (size < 0) { return 0 }; return size }(), dropped)}
	} else if (!(alHas(entries, dropped))) {
		return struct{ Head map[int64]QpackEntry; Tail struct{ Head int64; Tail int64 } }{Head: entries, Tail: alCons(0, ic)}
	} else {
		e := entries[dropped]
		ns := alWrap((size - qpackentrySize(e)))
		return evictLoop(
			alDel(entries, dropped),
			func() any { if (ns < 0) { return 0 }; return ns }(),
			alWrap((dropped + 1)),
			ic,
			target,
		)
	}
}

// Set active dynamic table capacity (0 <= new-cap <= max-cap), evicting oldest entries as needed.
func qpackTableSetCap(t QpackTable, newCap int64) *QpackTable {
	if ((!alTruthy(tableConsistentP(t))) || (newCap < 0) || (newCap > qpacktableMaxCap(t))) {
		return nil
	} else {
		ev := evictLoop(
			qpacktableEntries(t),
			qpacktableSize(t),
			qpacktableDroppedCount(t),
			qpacktableInsertCount(t),
			newCap,
		)
		return makeQpacktable(
			qpacktableMaxCap(t),
			qpacktablePeerMaxCap(t),
			newCap,
			alHead(alTail(ev)),
			qpacktableInsertCount(t),
			alTail(alTail(ev)),
			qpacktableKnownReceived(t),
			qpacktableMaxBlocked(t),
			alHead(ev),
			qpacktableUnacked(t),
			qpacktableUnackedCount(t),
			qpacktableHuff(t),
		)
	}
}

// Insert (name, value) into the dynamic table; returns nil if entry size exceeds active capacity.
func qpackTableInsert(t QpackTable, name string, value string) *QpackTable {
	if (!alTruthy(tableConsistentP(t))) {
		return nil
	} else {
		esz := qpackEntrySize(name, value)
		cap_2 := qpacktableCap(t)
		if (esz > cap_2) {
			return nil
		} else {
			ic := qpacktableInsertCount(t)
			ev := evictLoop(
				qpacktableEntries(t),
				qpacktableSize(t),
				qpacktableDroppedCount(t),
				ic,
				alWrap((cap_2 - esz)),
			)
			ent := makeQpackentry(ic, name, value, esz)
			return makeQpacktable(
				qpacktableMaxCap(t),
				qpacktablePeerMaxCap(t),
				cap_2,
				alWrap((alHead(alTail(ev)) + esz)),
				alWrap((ic + 1)),
				alTail(alTail(ev)),
				qpacktableKnownReceived(t),
				qpacktableMaxBlocked(t),
				alPut(alHead(ev), ic, ent),
				qpacktableUnacked(t),
				qpacktableUnackedCount(t),
				qpacktableHuff(t),
			)
		}
	}
}

// Look up a live dynamic table entry by absolute index, or nil if evicted or out of range.
func qpackTableGetAbs(t QpackTable, abs int64) *QpackEntry {
	if ((abs < qpacktableDroppedCount(t)) || (abs >= qpacktableInsertCount(t))) {
		return nil
	} else if alHas(qpacktableEntries(t), abs) {
		return alNarrow[*QpackEntry](alGet(qpacktableEntries(t), abs))
	} else {
		panic("non-exhaustive")
	}
}

// Scan dynamic entries from newest (abs) down to dropped for exact or name-only match; -1 on miss.
// local
func dynFindLoop(entries map[int64]QpackEntry, abs int64, dropped int64, name string, value string, wantValue bool) int64 {
	if ((abs < dropped) || (!(alHas(entries, abs)))) {
		return -1
	} else {
		e := entries[abs]
		if (alEqual(qpackentryName(e), name) &&
			((!alTruthy(wantValue)) || alEqual(qpackentryValue(e), value))) {
			return abs
		} else {
			return dynFindLoop(entries, alWrap((abs - 1)), dropped, name, value, wantValue)
		}
	}
}

// Find the newest live dynamic table entry matching name (and value when want-value), or -1.
func qpackTableFind(t QpackTable, name string, value string, wantValue bool) int64 {
	if (!alTruthy(tableConsistentP(t))) {
		return -1
	} else {
		return dynFindLoop(
			qpacktableEntries(t),
			alWrap((qpacktableInsertCount(t) - 1)),
			qpacktableDroppedCount(t),
			name,
			value,
			wantValue,
		)
	}
}

// RFC 9204 Section 4.5.1.1 wire encoding of Required Insert Count.
func qpackEncodeRic(maxCap int64, ric int64) int64 {
	me := alWrap(alDiv(maxCap, 32))
	if ((ric <= 0) || (me <= 0)) {
		return 0
	} else {
		return alWrap((alMod(ric, alWrap((2 * me))) + 1))
	}
}

// RFC 9204 Section 4.5.1.1 wire decoding of Encoded Insert Count; returns decoded RIC >= 0, or -1 on error.
func qpackDecodeRic(maxCap int64, totalInserts int64, encRic int64) int64 {
	if (encRic == 0) {
		return 0
	} else if ((maxCap < 0) || (totalInserts < 0)) {
		return -1
	} else {
		me := alWrap(alDiv(maxCap, 32))
		if ((me <= 0) || (totalInserts > alWrap((1152921504606846975 - me)))) {
			return -1
		} else {
			fr := alWrap((2 * me))
			if ((encRic < 0) || (encRic > fr)) {
				return -1
			} else {
				maxv := alWrap((totalInserts + me))
				maxw := alWrap((alWrap(alDiv(maxv, fr)) * fr))
				if (alWrap((encRic - 1)) > alWrap((1152921504606846975 - maxw))) {
					return -1
				} else {
					r0 := alWrap((maxw + alWrap((encRic - 1))))
					if (r0 <= maxv) {
						if (r0 == 0) {
							return -1
						} else {
							return r0
						}
					} else if (r0 <= fr) {
						return -1
					} else {
						r1 := alWrap((r0 - fr))
						if (r1 <= 0) {
							return -1
						} else {
							return r1
						}
					}
				}
			}
		}
	}
}

// Encode Set Dynamic Table Capacity (001xxxxx, 5-bit prefix).
func qpackEncSetCap(cap_2 int64) string {
	return qpackEncodeInt(32, 5, cap_2)
}

// Encode Insert With Name Reference (1Txxxxxx, 6-bit prefix + value string literal).
func qpackEncInsertNameRef(static bool, idx int64, val string, useHuff bool, ht huff.Hufftable) string {
	return alCat(qpackEncodeInt(func() any { if alTruthy(static) { return 192 }; return 128 }(), 6, idx), qpackEncodeStr(0, 7, val, useHuff, ht))
}

// Encode Insert With Literal Name (01Hxxxxx, 5-bit prefix name + 7-bit prefix value).
func qpackEncInsertLiteral(name string, val string, useHuff bool, ht huff.Hufftable) string {
	return alCat(qpackEncodeStr(64, 5, name, useHuff, ht), qpackEncodeStr(0, 7, val, useHuff, ht))
}

// Encode Duplicate (000xxxxx, 5-bit prefix relative dynamic index).
func qpackEncDuplicate(relIdx int64) string {
	return qpackEncodeInt(0, 5, relIdx)
}

// Encode Section Acknowledgment (1xxxxxxx, 7-bit prefix stream id).
func qpackEncSectionAck(sid int64) string {
	return qpackEncodeInt(128, 7, sid)
}

// Encode Stream Cancellation (01xxxxxx, 6-bit prefix stream id).
func qpackEncStreamCancel(sid int64) string {
	return qpackEncodeInt(64, 6, sid)
}

// Encode Insert Count Increment (00xxxxxx, 6-bit prefix increment > 0).
func qpackEncIcInc(inc int64) string {
	return qpackEncodeInt(0, 6, inc)
}

// Walk continuation bytes to distinguish truncation from shift overflow or value > max-val.
// local
func intTruncLoop(s string, off int64, acc int64, shift int64, maxVal int64) bool {
	if ((shift > 49) || (acc > maxVal)) {
		return nil
	} else if (off >= alLen(s)) {
		return true
	} else if (alAt(s, off) < 128) {
		return nil
	} else {
		nextAcc := alWrap((acc + alWrap(alShl((alAt(s, off) & 127), shift))))
		if ((nextAcc < 0) || (nextAcc > maxVal)) {
			return nil
		} else {
			return intTruncLoop(s, alWrap((off + 1)), nextAcc, alWrap((shift + 7)), maxVal)
		}
	}
}

// True when a prefix integer starting at off is truncated and can still decode <= max-val.
// local
func intTruncatedBoundedP(s string, off int64, n int64, maxVal int64) bool {
	lim := alLen(s)
	if (maxVal < 0) {
		return nil
	} else if (off >= lim) {
		return true
	} else {
		maxp := alWrap((alWrap(alShl(1, n)) - 1))
		if (((alAt(s, off) & maxp) < maxp) || (maxp > maxVal)) {
			return nil
		} else {
			return intTruncLoop(s, alWrap((off + 1)), maxp, 0, maxVal)
		}
	}
}

// True when a prefix integer starting at off is merely truncated (more stream bytes may complete it).
// local
func intTruncatedP(s string, off int64, n int64) bool {
	return intTruncatedBoundedP(s, off, n, qintMax())
}

// Maximum wire bytes for a string literal of at most max-len decoded bytes.
// When the Huffman H bit (bit n) is set, RFC 7541 Appendix B codes use up to 30 bits/byte + 7 pad bits.
// local
func strWireMax(s string, off int64, n int64, maxLen int64) int64 {
	if ((off >= 0) && (off < alLen(s)) && (!((alAt(s, off) & alWrap(alShl(1, n))) == 0))) {
		return alWrap(alDiv(alWrap((alWrap((maxLen * 30)) + 7)), 8))
	} else {
		return maxLen
	}
}

// True when a string literal starting at off is truncated and its declared wire length fits in str-wire-max.
// local
func strTruncatedP(s string, off int64, n int64, maxLen int64) bool {
	if (maxLen < 0) {
		return nil
	} else if (off >= alLen(s)) {
		return true
	} else {
		wmax := strWireMax(s, off, n, maxLen)
		r := qpackDecodeInt(s, off, n)
		if (r == nil) {
			return intTruncatedBoundedP(s, off, n, wmax)
		} else {
			return ((alHead(r) >= 0) && (alHead(r) <= wmax) && (alHead(r) > alWrap((alLen(s) - alTail(r)))))
		}
	}
}

// Resolve a QPACK encoder name reference: fixed table when is-st, else relative dynamic index; nil if invalid.
// local
func encRefName(tbl QpackTable, isSt bool, idx int64) *string {
	if alTruthy(isSt) {
		if ((idx < 0) || (idx >= 99)) {
			return nil
		} else {
			return qpackStaticName(idx)
		}
	} else {
		e := qpackTableGetAbs(tbl, alWrap((alWrap((qpacktableInsertCount(tbl) - 1)) - idx)))
		if (e == nil) {
			return nil
		} else {
			return qpackentryName(e)
		}
	}
}

// Minimum total buffer length needed for a string literal at off (plus tail following bytes),
// 0 when all bytes are already present, or -1 if invalid/oversized for str-wire-max.
// local
func strNeedBytes(s string, off int64, n int64, maxLen int64, tail int64) int64 {
	slen := alLen(s)
	if (maxLen < 0) {
		return -1
	} else if (off >= slen) {
		return alWrap((off + alWrap((1 + tail))))
	} else {
		wmax := strWireMax(s, off, n, maxLen)
		r := qpackDecodeInt(s, off, n)
		if (r == nil) {
			if alTruthy(intTruncatedBoundedP(s, off, n, wmax)) {
				return alWrap((slen + 1))
			} else {
				return -1
			}
		} else {
			dlen := alHead(r)
			start := alTail(r)
			if ((dlen < 0) || (dlen > wmax)) {
				return -1
			} else {
				need := alWrap((alWrap((start + dlen)) + tail))
				if (need > slen) {
					return need
				} else {
					return 0
				}
			}
		}
	}
}

// Minimum total bytes required before the pending encoder stream instruction at offset 0 of buf
// can complete: returns > len(buf) when more bytes are needed, 0 when ready to decode, or -1 on error 513.
func qpackEncStreamNeed(tbl QpackTable, buf string) int64 {
	slen := alLen(buf)
	if (slen == 0) {
		return 0
	} else {
		b := alAt(buf, 0)
		cap_2 := qpacktableCap(tbl)
		if ((b & 128) == 128) {
			if (cap_2 < 32) {
				return -1
			} else {
				isSt := ((b & 64) == 64)
				ri := qpackDecodeInt(buf, 0, 6)
				if (ri == nil) {
					if alTruthy(intTruncatedBoundedP(
						buf,
						0,
						6,
						func() any { if alTruthy(isSt) { return 98 }; return alWrap((qpacktableInsertCount(tbl) - 1)) }(),
					)) {
						return alWrap((slen + 1))
					} else {
						return -1
					}
				} else {
					nm := encRefName(tbl, isSt, alHead(ri))
					if (nm == nil) {
						return -1
					} else {
						return strNeedBytes(buf, alTail(ri), 7, alWrap((alWrap((cap_2 - 32)) - alLen(nm))), 0)
					}
				}
			}
		} else if ((b & 192) == 64) {
			nameMax := alWrap((cap_2 - 32))
			nn := strNeedBytes(buf, 0, 5, nameMax, 1)
			if (!(nn == 0)) {
				return nn
			} else {
				rn := qpackDecodeStr(buf, 0, 5, true, qpacktableHuff(tbl), nameMax)
				if (rn == nil) {
					return -1
				} else {
					return strNeedBytes(buf, alTail(rn), 7, alWrap((nameMax - alLen(alHead(rn)))), 0)
				}
			}
		} else if ((b & 224) == 32) {
			rc := qpackDecodeInt(buf, 0, 5)
			if (rc == nil) {
				if alTruthy(intTruncatedBoundedP(buf, 0, 5, qpacktableMaxCap(tbl))) {
					return alWrap((slen + 1))
				} else {
					return -1
				}
			} else if ((alHead(rc) < 0) || (alHead(rc) > qpacktableMaxCap(tbl))) {
				return -1
			} else {
				return 0
			}
		} else {
			rd := qpackDecodeInt(buf, 0, 5)
			if (rd == nil) {
				if alTruthy(intTruncatedBoundedP(buf, 0, 5, alWrap((qpacktableInsertCount(tbl) - 1)))) {
					return alWrap((slen + 1))
				} else {
					return -1
				}
			} else {
				return 0
			}
		}
	}
}

// Apply Insert With Name Reference (1Txxxxxx) at off; status 0=ok, 1=need-more, 2=error 513.
// local
func encInstNameRef(tbl QpackTable, s string, off int64, isSt bool) struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } } {
	cap_2 := qpacktableCap(tbl)
	ht := qpacktableHuff(tbl)
	if (cap_2 < 32) {
		return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: 2, Tail: alCons(tbl, off)}
	} else {
		ri := qpackDecodeInt(s, off, 6)
		if (ri == nil) {
			return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: func() any {
				if alTruthy(intTruncatedBoundedP(
					s,
					off,
					6,
					func() any { if alTruthy(isSt) { return 98 }; return alWrap((qpacktableInsertCount(tbl) - 1)) }(),
				)) {
					return 1
				} else {
					return 2
				}
			}(), Tail: alCons(tbl, off)}
		} else {
			nm := encRefName(tbl, isSt, alHead(ri))
			if (nm == nil) {
				return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: 2, Tail: alCons(tbl, off)}
			} else {
				valMax := alWrap((alWrap((cap_2 - 32)) - alLen(nm)))
				if (valMax < 0) {
					return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: 2, Tail: alCons(tbl, off)}
				} else {
					rv := qpackDecodeStr(s, alTail(ri), 7, true, ht, valMax)
					if (rv == nil) {
						return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: func() any { if alTruthy(strTruncatedP(s, alTail(ri), 7, valMax)) { return 1 }; return 2 }(), Tail: alCons(tbl, off)}
					} else {
						t2 := qpackTableInsert(tbl, nm, alHead(rv))
						if (t2 == nil) {
							return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: 2, Tail: alCons(tbl, off)}
						} else {
							return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: 0, Tail: alCons(t2, alTail(rv))}
						}
					}
				}
			}
		}
	}
}

// Apply Insert With Literal Name (01Hxxxxx) at off; status 0=ok, 1=need-more, 2=error 513.
// local
func encInstLitName(tbl QpackTable, s string, off int64) struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } } {
	nameMax := alWrap((qpacktableCap(tbl) - 32))
	ht := qpacktableHuff(tbl)
	if (nameMax < 0) {
		return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: 2, Tail: alCons(tbl, off)}
	} else {
		rn := qpackDecodeStr(s, off, 5, true, ht, nameMax)
		if (rn == nil) {
			return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: func() any { if alTruthy(strTruncatedP(s, off, 5, nameMax)) { return 1 }; return 2 }(), Tail: alCons(tbl, off)}
		} else {
			valMax := alWrap((nameMax - alLen(alHead(rn))))
			if (valMax < 0) {
				return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: 2, Tail: alCons(tbl, off)}
			} else {
				rv := qpackDecodeStr(s, alTail(rn), 7, true, ht, valMax)
				if (rv == nil) {
					return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: func() any { if alTruthy(strTruncatedP(s, alTail(rn), 7, valMax)) { return 1 }; return 2 }(), Tail: alCons(tbl, off)}
				} else {
					t2 := qpackTableInsert(tbl, alHead(rn), alHead(rv))
					if (t2 == nil) {
						return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: 2, Tail: alCons(tbl, off)}
					} else {
						return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: 0, Tail: alCons(t2, alTail(rv))}
					}
				}
			}
		}
	}
}

// Apply one QPACK encoder stream instruction at off; returns (status . (tbl . next-off)) where
// status 0 = consumed, 1 = need more bytes, 2 = QPACK_ENCODER_STREAM_ERROR (513).
// local
func encInstStep(tbl QpackTable, s string, off int64) struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } } {
	b := alAt(s, off)
	if ((b & 128) == 128) {
		return encInstNameRef(tbl, s, off, ((b & 64) == 64))
	} else if ((b & 192) == 64) {
		return encInstLitName(tbl, s, off)
	} else if ((b & 224) == 32) {
		rc := qpackDecodeInt(s, off, 5)
		if (rc == nil) {
			return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: func() any { if alTruthy(intTruncatedBoundedP(s, off, 5, qpacktableMaxCap(tbl))) { return 1 }; return 2 }(), Tail: alCons(tbl, off)}
		} else {
			t2 := qpackTableSetCap(tbl, alHead(rc))
			if (t2 == nil) {
				return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: 2, Tail: alCons(tbl, off)}
			} else {
				return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: 0, Tail: alCons(t2, alTail(rc))}
			}
		}
	} else {
		rd := qpackDecodeInt(s, off, 5)
		if (rd == nil) {
			return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: func() any { if alTruthy(intTruncatedBoundedP(s, off, 5, alWrap((qpacktableInsertCount(tbl) - 1)))) { return 1 }; return 2 }(), Tail: alCons(tbl, off)}
		} else {
			e := qpackTableGetAbs(tbl, alWrap((alWrap((qpacktableInsertCount(tbl) - 1)) - alHead(rd))))
			if (e == nil) {
				return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: 2, Tail: alCons(tbl, off)}
			} else {
				t2 := qpackTableInsert(tbl, qpackentryName(e), qpackentryValue(e))
				if (t2 == nil) {
					return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: 2, Tail: alCons(tbl, off)}
				} else {
					return struct{ Head int64; Tail struct{ Head QpackTable; Tail int64 } }{Head: 0, Tail: alCons(t2, alTail(rd))}
				}
			}
		}
	}
}

// Fold encoder stream instructions over buf[off..len(buf)).
// local
func encStreamLoop(tbl QpackTable, buf string, off int64) QpackStreamRes {
	if (off >= alLen(buf)) {
		return makeQpackstreamres(tbl, "", 0)
	} else {
		r := encInstStep(tbl, buf, off)
		if (alHead(r) == 0) {
			return encStreamLoop(alHead(alTail(r)), buf, alTail(alTail(r)))
		} else if (alHead(r) == 1) {
			return makeQpackstreamres(tbl, alSub(buf, off, alLen(buf)), 0)
		} else {
			return makeQpackstreamres(tbl, "", 513)
		}
	}
}

// Apply incoming bytes from the peer's QPACK encoder stream (0x02); err=513 on protocol violation.
func qpackApplyEncoderStream(tbl QpackTable, buf string) QpackStreamRes {
	return encStreamLoop(tbl, buf, 0)
}

// Fold decoder stream (0x03) instructions over buf[off..len(buf)); err=514 on protocol violation.
// local
func decStreamLoop(tbl QpackTable, buf string, off int64) QpackStreamRes {
	if (off >= alLen(buf)) {
		return makeQpackstreamres(tbl, "", 0)
	} else {
		b := alAt(buf, off)
		if ((b & 128) == 128) {
			r := qpackDecodeInt(buf, off, 7)
			if (r == nil) {
				if alTruthy(intTruncatedP(buf, off, 7)) {
					return makeQpackstreamres(tbl, alSub(buf, off, alLen(buf)), 0)
				} else {
					return makeQpackstreamres(tbl, "", 514)
				}
			} else if (alHead(r) < 0) {
				return makeQpackstreamres(tbl, "", 514)
			} else {
				sid := alHead(r)
				ua := qpacktableUnacked(tbl)
				if ((!(alHas(ua, sid))) || (alGet(ua, sid) == nil)) {
					return makeQpackstreamres(tbl, "", 514)
				} else {
					refs := alGet(ua, sid)
					ref := alHead(refs)
					restRefs := alTail(refs)
					ua2 := func() any { if (restRefs == nil) { return alDel(ua, sid) }; return alPut(ua, sid, restRefs) }()
					uc2 := func() any {
						n := alWrap((qpacktableUnackedCount(tbl) - 1))
						if (n < 0) {
							return 0
						} else {
							return n
						}
					}()
					kr := qpacktableKnownReceived(tbl)
					kr2 := func() any { if (qpacksecrefRic(ref) > kr) { return qpacksecrefRic(ref) }; return kr }()
					tbl2 := qpacktableWithUnackedCount(
						qpacktableWithKnownReceived(qpacktableWithUnacked(tbl, ua2), kr2),
						uc2,
					)
					return decStreamLoop(tbl2, buf, alTail(r))
				}
			}
		} else if ((b & 192) == 64) {
			r := qpackDecodeInt(buf, off, 6)
			if (r == nil) {
				if alTruthy(intTruncatedP(buf, off, 6)) {
					return makeQpackstreamres(tbl, alSub(buf, off, alLen(buf)), 0)
				} else {
					return makeQpackstreamres(tbl, "", 514)
				}
			} else if (alHead(r) < 0) {
				return makeQpackstreamres(tbl, "", 514)
			} else {
				sid := alHead(r)
				ua := qpacktableUnacked(tbl)
				tbl2 := func() any {
					if alHas(ua, sid) {
						dropN := alLen(alGet(ua, sid))
						uc2 := alWrap((qpacktableUnackedCount(tbl) - dropN))
						return qpacktableWithUnackedCount(
							qpacktableWithUnacked(tbl, alDel(ua, sid)),
							func() any { if (uc2 < 0) { return 0 }; return uc2 }(),
						)
					} else {
						return tbl
					}
				}()
				return decStreamLoop(tbl2, buf, alTail(r))
			}
		} else {
			r := qpackDecodeInt(buf, off, 6)
			if (r == nil) {
				if alTruthy(intTruncatedP(buf, off, 6)) {
					return makeQpackstreamres(tbl, alSub(buf, off, alLen(buf)), 0)
				} else {
					return makeQpackstreamres(tbl, "", 514)
				}
			} else if ((alHead(r) <= 0) ||
				(alHead(r) > alWrap((qpacktableInsertCount(tbl) - qpacktableKnownReceived(tbl))))) {
				return makeQpackstreamres(tbl, "", 514)
			} else {
				return decStreamLoop(
					qpacktableWithKnownReceived(tbl, alWrap((qpacktableKnownReceived(tbl) + alHead(r)))),
					buf,
					alTail(r),
				)
			}
		}
	}
}

// Apply incoming bytes from the peer's QPACK decoder stream (0x03); err=514 on protocol violation.
func qpackApplyDecoderStream(tbl QpackTable, buf string) QpackStreamRes {
	return decStreamLoop(tbl, buf, 0)
}

// Fast-path static QPACK encoding for common HTTP/3 headers (zero static-table linear scan).
// local
func encFieldFast(name string, value string) string {
	if (alEqual(name, ":method") && alEqual(value, "GET")) {
		return bytesByte(209)
	} else if (alEqual(name, ":method") && alEqual(value, "POST")) {
		return bytesByte(212)
	} else if (alEqual(name, ":scheme") && alEqual(value, "https")) {
		return bytesByte(215)
	} else if (alEqual(name, ":status") && alEqual(value, "200")) {
		return bytesByte(217)
	} else if (alEqual(name, ":path") && alEqual(value, "/")) {
		return bytesByte(193)
	} else if alEqual(name, ":path") {
		return alCat(bytesByte(81), qpackEncodeStr(0, 7, value, nil, nil))
	} else if (alEqual(name, ":authority") && (alLen(value) > 0)) {
		return alCat(bytesByte(80), qpackEncodeStr(0, 7, value, nil, nil))
	} else if alEqual(name, "content-length") {
		if alEqual(value, "0") {
			return bytesByte(196)
		} else {
			return alCat(bytesByte(84), qpackEncodeStr(0, 7, value, nil, nil))
		}
	} else if (alEqual(name, "x-content-type-options") && alEqual(value, "nosniff")) {
		return bytesByte(253)
	} else if alEqual(name, "content-type") {
		if alEqual(value, "application/json") {
			return bytesByte(238)
		} else if alEqual(value, "text/html; charset=utf-8") {
			return bytesByte(244)
		} else if alEqual(value, "text/plain") {
			return bytesByte(245)
		} else if (alEqual(value, "application/json; charset=utf-8") ||
			alEqual(value, "text/plain; charset=utf-8")) {
			return alCat(bytesByte(95), bytesByte(29), qpackEncodeStr(0, 7, value, nil, nil))
		} else {
			return ""
		}
	} else {
		return ""
	}
}

// Encode one field line using only the static table and raw literals.
// local
func encFieldStatic(name string, value string) string {
	fast := encFieldFast(name, value)
	if (alLen(fast) > 0) {
		return fast
	} else {
		exact := qpackStaticFind(name, value, true)
		if (exact >= 0) {
			return qpackEncodeInt(192, 6, exact)
		} else {
			ni := qpackStaticFind(name, "", nil)
			if (ni >= 0) {
				return alCat(qpackEncodeInt(80, 4, ni), qpackEncodeStr(0, 7, value, nil, nil))
			} else {
				return alCat(qpackEncodeStr(32, 3, name, nil, nil), qpackEncodeStr(0, 7, value, nil, nil))
			}
		}
	}
}

// Encode static-only field lines in order.
// local
func encFieldsStatic(fs []struct{ Head string; Tail string }, acc []string) string {
	if (fs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return encFieldsStatic(alTail(fs), alCons(encFieldStatic(alHead(alHead(fs)), alTail(alHead(fs))), acc))
	}
}

// Encode a static-only field section (Required Insert Count = 0, Delta Base = 0).
func qpackEncodeFieldSectionStatic(fields []struct{ Head string; Tail string }) string {
	return alCat(bytesByte(0), bytesByte(0), encFieldsStatic(fields, nil))
}

// Decode one static-only field line at off (rejecting dynamic refs and Huffman literals), bounded by rem bytes.
// local
func decFieldStatic(s string, off int64, rem int64) *struct{ Head struct{ Head string; Tail string }; Tail int64 } {
	if (rem < 0) {
		return nil
	} else {
		b := alAt(s, off)
		if ((b & 192) == 192) {
			r := qpackDecodeInt(s, off, 6)
			if ((r == nil) || (alHead(r) < 0) || (alHead(r) >= 99)) {
				return nil
			} else {
				return alCons(alCons(qpackStaticName(alHead(r)), qpackStaticVal(alHead(r))), alTail(r))
			}
		} else if ((b & 208) == 80) {
			r := qpackDecodeInt(s, off, 4)
			if ((r == nil) || (alHead(r) < 0) || (alHead(r) >= 99)) {
				return nil
			} else {
				nm := qpackStaticName(alHead(r))
				vbud := alWrap((rem - alLen(nm)))
				if (vbud < 0) {
					return nil
				} else {
					v := qpackDecodeStr(s, alTail(r), 7, nil, nil, vbud)
					if (v == nil) {
						return nil
					} else {
						return alCons(alCons(nm, alHead(v)), alTail(v))
					}
				}
			}
		} else if ((b & 224) == 32) {
			nm := qpackDecodeStr(s, off, 3, nil, nil, rem)
			if (nm == nil) {
				return nil
			} else {
				vbud := alWrap((rem - alLen(alHead(nm))))
				if (vbud < 0) {
					return nil
				} else {
					v := qpackDecodeStr(s, alTail(nm), 7, nil, nil, vbud)
					if (v == nil) {
						return nil
					} else {
						return alCons(alCons(alHead(nm), alHead(v)), alTail(v))
					}
				}
			}
		} else {
			return nil
		}
	}
}

// Decode static-only field lines enforcing RFC 9114 field section size and line limits before allocating literals.
// local
func decFieldsStatic(s string, off int64, size int64, n int64, acc []struct{ Head string; Tail string }) *[]struct{ Head string; Tail string } {
	if (off >= alLen(s)) {
		return reverse(acc)
	} else if (n >= maxFieldLines()) {
		return nil
	} else {
		r := decFieldStatic(s, off, alWrap((alWrap((maxFieldSectionSize() - size)) - 32)))
		if (r == nil) {
			return nil
		} else {
			sz := alWrap((size + alWrap((32 + alWrap((alLen(alHead(alHead(r))) + alLen(alTail(alHead(r)))))))))
			if (sz > maxFieldSectionSize()) {
				return nil
			} else {
				return decFieldsStatic(s, alTail(r), sz, alWrap((n + 1)), alCons(alHead(r), acc))
			}
		}
	}
}

// Decode a static-only field section (zero RIC, non-negative base, no dynamic refs or Huffman).
func qpackDecodeFieldSectionStatic(s string) *[]struct{ Head string; Tail string } {
	ric := qpackDecodeInt(s, 0, 8)
	if ((ric == nil) ||
		(!(alHead(ric) == 0)) ||
		(alTail(ric) >= alLen(s)) ||
		((alAt(s, alTail(ric)) & 128) == 128)) {
		return nil
	} else {
		base := qpackDecodeInt(s, alTail(ric), 7)
		if (base == nil) {
			return nil
		} else {
			return decFieldsStatic(s, alTail(base), 0, 0, nil)
		}
	}
}

// Minimum referenced absolute index across a stream's unacknowledged sections.
// local
func refsMinAbs(rs []QpackSecRef, best int64) int64 {
	if (rs == nil) {
		return best
	} else {
		m := qpacksecrefMinRef(alHead(rs))
		return refsMinAbs(alTail(rs), func() any { if (m < best) { return m }; return best }())
	}
}

// Minimum referenced absolute index across all streams in unacked, bounded above by best.
// local
func unackedMinAbs(ua map[int64][]QpackSecRef, ks []int64, best int64) int64 {
	if (ks == nil) {
		return best
	} else {
		return unackedMinAbs(ua, alTail(ks), refsMinAbs(ua[alHead(ks)], best))
	}
}

// Exclusive upper bound on absolute indices safe to evict (never evict unacked or >= known-received).
// local
func safeEvictLimit(tbl QpackTable, curMinAbs int64) int64 {
	kr := qpacktableKnownReceived(tbl)
	u := func() any { if (qpacktableUnackedCount(tbl) <= 0) { return kr }; return unackedMinAbs(qpacktableUnacked(tbl), mapKeys(qpacktableUnacked(tbl)), kr) }()
	if ((curMinAbs >= 0) && (curMinAbs < u)) {
		return curMinAbs
	} else {
		return u
	}
}

// True when evicting only entries strictly below lim suffices to bring table size <= target.
// local
func canEvictTo(entries map[int64]QpackEntry, size int64, dropped int64, lim int64, target int64) bool {
	if (size <= target) {
		return true
	} else if ((dropped >= lim) || (!(alHas(entries, dropped)))) {
		return nil
	} else {
		ns := alWrap((size - qpackentrySize(entries[dropped])))
		return canEvictTo(
			entries,
			func() any { if (ns < 0) { return 0 }; return ns }(),
			alWrap((dropped + 1)),
			lim,
			target,
		)
	}
}

// True when any unacknowledged section in rs has Required Insert Count > known-received.
// local
func refsBlockingP(rs []QpackSecRef, kr int64) bool {
	if (rs == nil) {
		return nil
	} else if (qpacksecrefRic(alHead(rs)) > kr) {
		return true
	} else {
		return refsBlockingP(alTail(rs), kr)
	}
}

// Count streams with at least one potentially blocking unacknowledged section.
// local
func countBlockedLoop(ua map[int64][]QpackSecRef, ks []int64, kr int64, acc int64) int64 {
	if (ks == nil) {
		return acc
	} else {
		return countBlockedLoop(
			ua,
			alTail(ks),
			kr,
			func() any { if alTruthy(refsBlockingP(ua[alHead(ks)], kr)) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Number of currently potentially-blocking streams tracked by encoder table tbl (RFC 9204 Section 2.1.2).
func qpackTableBlockedCount(tbl QpackTable) int64 {
	if (qpacktableUnackedCount(tbl) <= 0) {
		return 0
	} else {
		return countBlockedLoop(
			qpacktableUnacked(tbl),
			mapKeys(qpacktableUnacked(tbl)),
			qpacktableKnownReceived(tbl),
			0,
		)
	}
}

// True when stream sid is permitted to emit a blocking section (RIC > known-received) under max-blocked.
// local
func canBlockStream(tbl QpackTable, sid int64) bool {
	mb := qpacktableMaxBlocked(tbl)
	if (mb <= 0) {
		return nil
	} else if ((sid >= 0) &&
		alHas(qpacktableUnacked(tbl), sid) &&
		alTruthy(refsBlockingP(alGet(qpacktableUnacked(tbl), sid), qpacktableKnownReceived(tbl)))) {
		return true
	} else {
		return (qpackTableBlockedCount(tbl) < mb)
	}
}

// Encode a literal field line with static name ref when available, else literal name.
// local
func encLitField(sni int64, name string, value string, useHuff bool, ht huff.Hufftable) string {
	if (sni >= 0) {
		return alCat(qpackEncodeInt(80, 4, sni), qpackEncodeStr(0, 7, value, useHuff, ht))
	} else {
		return alCat(qpackEncodeStr(32, 3, name, useHuff, ht), qpackEncodeStr(0, 7, value, useHuff, ht))
	}
}

// Encode one field line with safe eviction and peer blocked-stream enforcement; tracks (max-abs . min-abs).
// Returns (tbl . (inst-str . (field-line-str . (max-abs . min-abs)))).
// local
func encFieldDyn(tbl QpackTable, base int64, name string, value string, useHuff bool, canBlock bool, maxAbs int64, minAbs int64) struct{ Head QpackTable; Tail struct{ Head string; Tail struct{ Head string; Tail struct{ Head int64; Tail int64 } } } } {
	ht := qpacktableHuff(tbl)
	fast := encFieldFast(name, value)
	mm := alCons(maxAbs, minAbs)
	if (alLen(fast) > 0) {
		return struct{ Head QpackTable; Tail struct{ Head string; Tail struct{ Head string; Tail struct{ Head int64; Tail int64 } } } }{Head: tbl, Tail: alCons("", alCons(fast, mm))}
	} else {
		sexact := qpackStaticFind(name, value, true)
		if (sexact >= 0) {
			return struct{ Head QpackTable; Tail struct{ Head string; Tail struct{ Head string; Tail struct{ Head int64; Tail int64 } } } }{Head: tbl, Tail: alCons("", alCons(qpackEncodeInt(192, 6, sexact), mm))}
		} else {
			maxRef := func() any { if alTruthy(canBlock) { return alWrap((qpacktableInsertCount(tbl) - 1)) }; return alWrap((qpacktableKnownReceived(tbl) - 1)) }()
			dexact := dynFindLoop(qpacktableEntries(tbl), maxRef, qpacktableDroppedCount(tbl), name, value, true)
			if (dexact >= 0) {
				line := func() any { if (dexact < base) { return qpackEncodeInt(128, 6, alWrap((alWrap((base - 1)) - dexact))) }; return qpackEncodeInt(16, 4, alWrap((dexact - base))) }()
				nmax := func() any { if (dexact > maxAbs) { return dexact }; return maxAbs }()
				nmin := func() any { if ((minAbs < 0) || (dexact < minAbs)) { return dexact }; return minAbs }()
				return struct{ Head QpackTable; Tail struct{ Head string; Tail struct{ Head string; Tail struct{ Head int64; Tail int64 } } } }{Head: tbl, Tail: alCons("", alCons(line, alCons(nmax, nmin)))}
			} else {
				esz := qpackEntrySize(name, value)
				cap_2 := qpacktableCap(tbl)
				sni := qpackStaticFind(name, "", nil)
				lit := encLitField(sni, name, value, useHuff, ht)
				already := ((!alTruthy(canBlock)) && (qpackTableFind(tbl, name, value, true) >= 0))
				evLim := safeEvictLimit(tbl, minAbs)
				safeIns := alAnd(
					(!alTruthy(already)),
					func() any {
						return alAnd(
							(cap_2 > 0),
							func() any {
								return alAnd(
									(esz <= cap_2),
									func() any {
										return canEvictTo(
											qpacktableEntries(tbl),
											qpacktableSize(tbl),
											qpacktableDroppedCount(tbl),
											evLim,
											alWrap((cap_2 - esz)),
										)
									},
								)
							},
						)
					},
				)
				if (!alTruthy(safeIns)) {
					return struct{ Head QpackTable; Tail struct{ Head string; Tail struct{ Head string; Tail struct{ Head int64; Tail int64 } } } }{Head: tbl, Tail: alCons("", alCons(lit, mm))}
				} else {
					dni := func() any { if (sni >= 0) { return -1 }; return qpackTableFind(tbl, name, "", nil) }()
					inst := func() any {
						if (sni >= 0) {
							return qpackEncInsertNameRef(true, sni, value, useHuff, ht)
						} else if (dni >= 0) {
							return qpackEncInsertNameRef(
								nil,
								alWrap((alWrap((qpacktableInsertCount(tbl) - 1)) - dni)),
								value,
								useHuff,
								ht,
							)
						} else {
							return qpackEncInsertLiteral(name, value, useHuff, ht)
						}
					}()
					t2 := qpackTableInsert(tbl, name, value)
					if (t2 == nil) {
						return struct{ Head QpackTable; Tail struct{ Head string; Tail struct{ Head string; Tail struct{ Head int64; Tail int64 } } } }{Head: tbl, Tail: alCons("", alCons(lit, mm))}
					} else if (!alTruthy(canBlock)) {
						return struct{ Head QpackTable; Tail struct{ Head string; Tail struct{ Head string; Tail struct{ Head int64; Tail int64 } } } }{Head: t2, Tail: alCons(inst, alCons(lit, mm))}
					} else {
						nabs := alWrap((qpacktableInsertCount(t2) - 1))
						line := qpackEncodeInt(16, 4, alWrap((nabs - base)))
						nmax := func() any { if (nabs > maxAbs) { return nabs }; return maxAbs }()
						nmin := func() any { if ((minAbs < 0) || (nabs < minAbs)) { return nabs }; return minAbs }()
						return struct{ Head QpackTable; Tail struct{ Head string; Tail struct{ Head string; Tail struct{ Head int64; Tail int64 } } } }{Head: t2, Tail: alCons(inst, alCons(line, alCons(nmax, nmin)))}
					}
				}
			}
		}
	}
}

// Fold dynamic field line encoding across fields with fixed Base = initial insert-count.
// local
func encFieldsDynLoop(tbl QpackTable, sid int64, base int64, fs []struct{ Head string; Tail string }, useHuff bool, canBlock bool, insts []string, lines []string, maxAbs int64, minAbs int64) QpackEncRes {
	if (fs == nil) {
		ric := func() any { if (maxAbs < 0) { return 0 }; return alWrap((maxAbs + 1)) }()
		eric := qpackEncodeRic(qpacktablePeerMaxCap(tbl), ric)
		prefix := func() any {
			if (ric == 0) {
				return alCat(bytesByte(0), bytesByte(0))
			} else if (base >= ric) {
				return alCat(qpackEncodeInt(0, 8, eric), qpackEncodeInt(0, 7, alWrap((base - ric))))
			} else {
				return alCat(qpackEncodeInt(0, 8, eric), qpackEncodeInt(128, 7, alWrap((alWrap((ric - base)) - 1))))
			}
		}()
		tbl2 := func() any {
			if (ric <= 0) {
				return tbl
			} else {
				ua := qpacktableUnacked(tbl)
				prev := func() any { if alHas(ua, sid) { return alGet(ua, sid) }; return nil }()
				return qpacktableWithUnackedCount(
					qpacktableWithUnacked(tbl, alPut(ua, sid, append(prev, []any{makeQpacksecref(ric, minAbs)}))),
					alWrap((qpacktableUnackedCount(tbl) + 1)),
				)
			}
		}()
		return makeQpackencres(
			tbl2,
			bytesConcat(reverse(insts)),
			alCat(prefix, bytesConcat(reverse(lines))),
			ric,
		)
	} else {
		f := alHead(fs)
		r := encFieldDyn(tbl, base, alHead(f), alTail(f), useHuff, canBlock, maxAbs, minAbs)
		t2 := alHead(r)
		inst := alHead(alTail(r))
		line := alHead(alTail(alTail(r)))
		mm := alTail(alTail(alTail(r)))
		return encFieldsDynLoop(
			t2,
			sid,
			base,
			alTail(fs),
			useHuff,
			canBlock,
			func() any { if (alLen(inst) > 0) { return alCons(inst, insts) }; return insts }(),
			alCons(line, lines),
			alHead(mm),
			alTail(mm),
		)
	}
}

// Encode a field section for stream sid using QPACK dynamic table tbl (static-only when cap == 0
// or when tracked unacknowledged sections reach max-unacked-sections).
func qpackEncodeSectionStream(tbl QpackTable, sid int64, fields []struct{ Head string; Tail string }, useHuff bool) QpackEncRes {
	if ((qpacktableCap(tbl) <= 0) || (qpacktableUnackedCount(tbl) >= maxUnackedSections())) {
		return makeQpackencres(tbl, "", qpackEncodeFieldSectionStatic(fields), 0)
	} else {
		return encFieldsDynLoop(
			tbl,
			sid,
			qpacktableInsertCount(tbl),
			fields,
			useHuff,
			canBlockStream(tbl, sid),
			nil,
			nil,
			-1,
			-1,
		)
	}
}

// Encode a field section using QPACK dynamic table tbl without an explicit stream id (sid = -1).
func qpackEncodeSectionDyn(tbl QpackTable, fields []struct{ Head string; Tail string }, useHuff bool) QpackEncRes {
	return qpackEncodeSectionStream(tbl, -1, fields, useHuff)
}

// Look up a dynamic entry at abs-idx, verifying it is strictly below ric and not evicted.
// local
func dynChecked(tbl QpackTable, abs int64, ric int64) *QpackEntry {
	if ((abs < 0) || (abs >= ric)) {
		return nil
	} else {
		return qpackTableGetAbs(tbl, abs)
	}
}

// Decode one dynamic-capable RFC 9204 Section 4.5 field line at off, validating indices and enforcing rem budget first.
// local
func decFieldDyn(tbl QpackTable, base int64, ric int64, s string, off int64, rem int64) *struct{ Head struct{ Head string; Tail string }; Tail int64 } {
	if (rem < 0) {
		return nil
	} else {
		b := alAt(s, off)
		ht := qpacktableHuff(tbl)
		if ((b & 128) == 128) {
			isSt := ((b & 64) == 64)
			r := qpackDecodeInt(s, off, 6)
			if (r == nil) {
				return nil
			} else if alTruthy(isSt) {
				if ((alHead(r) < 0) || (alHead(r) >= 99)) {
					return nil
				} else {
					return alCons(alCons(qpackStaticName(alHead(r)), qpackStaticVal(alHead(r))), alTail(r))
				}
			} else {
				e := dynChecked(tbl, alWrap((alWrap((base - 1)) - alHead(r))), ric)
				if (e == nil) {
					return nil
				} else {
					return alCons(alCons(qpackentryName(e), qpackentryValue(e)), alTail(r))
				}
			}
		} else if ((b & 240) == 16) {
			r := qpackDecodeInt(s, off, 4)
			if (r == nil) {
				return nil
			} else {
				e := dynChecked(tbl, alWrap((base + alHead(r))), ric)
				if (e == nil) {
					return nil
				} else {
					return alCons(alCons(qpackentryName(e), qpackentryValue(e)), alTail(r))
				}
			}
		} else if ((b & 192) == 64) {
			isSt := ((b & 16) == 16)
			r := qpackDecodeInt(s, off, 4)
			if (r == nil) {
				return nil
			} else {
				nm := func() any {
					if alTruthy(isSt) {
						if ((alHead(r) < 0) || (alHead(r) >= 99)) {
							return nil
						} else {
							return qpackStaticName(alHead(r))
						}
					} else {
						e := dynChecked(tbl, alWrap((alWrap((base - 1)) - alHead(r))), ric)
						if (e == nil) {
							return nil
						} else {
							return qpackentryName(e)
						}
					}
				}()
				if (nm == nil) {
					return nil
				} else {
					vbud := alWrap((rem - alLen(nm)))
					if (vbud < 0) {
						return nil
					} else {
						v := qpackDecodeStr(s, alTail(r), 7, true, ht, vbud)
						if (v == nil) {
							return nil
						} else {
							return alCons(alCons(nm, alHead(v)), alTail(v))
						}
					}
				}
			}
		} else if ((b & 224) == 32) {
			nm := qpackDecodeStr(s, off, 3, true, ht, rem)
			if (nm == nil) {
				return nil
			} else {
				vbud := alWrap((rem - alLen(alHead(nm))))
				if (vbud < 0) {
					return nil
				} else {
					v := qpackDecodeStr(s, alTail(nm), 7, true, ht, vbud)
					if (v == nil) {
						return nil
					} else {
						return alCons(alCons(alHead(nm), alHead(v)), alTail(v))
					}
				}
			}
		} else if ((b & 240) == 0) {
			r := qpackDecodeInt(s, off, 3)
			if (r == nil) {
				return nil
			} else {
				e := dynChecked(tbl, alWrap((base + alHead(r))), ric)
				if (e == nil) {
					return nil
				} else {
					vbud := alWrap((rem - alLen(qpackentryName(e))))
					if (vbud < 0) {
						return nil
					} else {
						v := qpackDecodeStr(s, alTail(r), 7, true, ht, vbud)
						if (v == nil) {
							return nil
						} else {
							return alCons(alCons(qpackentryName(e), alHead(v)), alTail(v))
						}
					}
				}
			}
		} else {
			return nil
		}
	}
}

// Decode dynamic field lines until end of section, enforcing size and line-count limits before decoding literals.
// local
func decFieldsDynLoop(tbl QpackTable, base int64, ric int64, s string, off int64, size int64, n int64, acc []struct{ Head string; Tail string }) QpackDecRes {
	if (off >= alLen(s)) {
		return makeQpackdecres(0, reverse(acc), ric, 0)
	} else if (n >= maxFieldLines()) {
		return makeQpackdecres(2, nil, 0, 512)
	} else {
		r := decFieldDyn(tbl, base, ric, s, off, alWrap((alWrap((maxFieldSectionSize() - size)) - 32)))
		if (r == nil) {
			return makeQpackdecres(2, nil, 0, 512)
		} else {
			sz := alWrap((size + alWrap((32 + alWrap((alLen(alHead(alHead(r))) + alLen(alTail(alHead(r)))))))))
			if (sz > maxFieldSectionSize()) {
				return makeQpackdecres(2, nil, 0, 512)
			} else {
				return decFieldsDynLoop(tbl, base, ric, s, alTail(r), sz, alWrap((n + 1)), alCons(alHead(r), acc))
			}
		}
	}
}

// Decode a QPACK field section against dynamic table tbl: returns status 0 (ok), 1 (blocked on ric),
// or 2 (QPACK_DECOMPRESSION_FAILED = 512).
func qpackDecodeSectionDyn(tbl QpackTable, s string) QpackDecRes {
	eric := qpackDecodeInt(s, 0, 8)
	if ((eric == nil) || (alTail(eric) >= alLen(s))) {
		return makeQpackdecres(2, nil, 0, 512)
	} else {
		ric := qpackDecodeRic(qpacktableMaxCap(tbl), qpacktableInsertCount(tbl), alHead(eric))
		if (ric < 0) {
			return makeQpackdecres(2, nil, 0, 512)
		} else if (ric > qpacktableInsertCount(tbl)) {
			return makeQpackdecres(1, nil, ric, 0)
		} else {
			sb := alAt(s, alTail(eric))
			neg := ((sb & 128) == 128)
			db := qpackDecodeInt(s, alTail(eric), 7)
			if (db == nil) {
				return makeQpackdecres(2, nil, 0, 512)
			} else {
				base := func() any { if alTruthy(neg) { return alWrap((alWrap((ric - alHead(db))) - 1)) }; return alWrap((ric + alHead(db))) }()
				if (base < 0) {
					return makeQpackdecres(2, nil, 0, 512)
				} else {
					return decFieldsDynLoop(tbl, base, ric, s, alTail(db), 0, 0, nil)
				}
			}
		}
	}
}

