// [Alien pure view (go) | 152 fns, 13 structs | 2 effectful]
package acr_quic_wire

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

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

// module acr_quic_wire

// export: b1, be32, rd24, rd32, be-int, zeros, xor-bytes, ct-eq, imin, imax, fx-sat-add, fx-sat-sub, fx-sat-mul-pos, hex-loop, unhex, hexc, vlq-ceiling, vlq-encode, vlq, vlq-size-at, vlq-ok, vlq-at, vlq-decode, vlqs, pn-bytes, enc-ack, max-stream-count, zero-run, stream-count-at, dec-ack-ranges, dec-lenbytes, pn-nonce, hp-mask, pad-min, pad-short-1200, reserved-set, qsent, make-qsent, qsent-pn, qsent-time, qsent-size, qsent-frames, chunktree, cktip, senttree, sntip, qstream, make-qstream, qstream-id, qstream-tx-head, qstream-tx-pos, qstream-tx-q, qstream-tx-rq, qstream-tx-unsent, qstream-tx-off, qstream-tx-fin, qstream-tx-fin-sent, qstream-tx-max, qstream-tx-reset, qstream-rx-chunks, qstream-rx-off, qstream-rx-ready, qstream-rx-ready-len, qstream-rx-fin, qstream-rx-high, qstream-rx-max, qstream-rx-read, qstream-rx-reset, qstream-fin-delivered, qstream-with-tx-off, qstream-with-tx-fin, qstream-with-tx-fin-sent, qstream-with-tx-max, qstream-with-tx-reset, qstream-with-rx-chunks, qstream-with-rx-ready, qstream-with-rx-ready-len, qstream-with-rx-fin, qstream-with-rx-max, qstream-with-rx-read, qstream-with-rx-reset, qstream-with-fin-delivered, qcong, make-qcong, qcong-cwnd, qcong-ssthresh, qcong-bif, qcong-recovery, qcong-srtt, qcong-rttvar, qcong-latest, qcong-pto-count, qcong-probes, qcong-w-max, qcong-w-last-max, qcong-epoch-start, qcong-origin-point, qcong-k-ms, qcong-w-est, qcong-min-rtt, qcong-curr-rtt-min, qcong-rtt-samples, qcong-css-rounds, qcong-with-cwnd, qcong-with-ssthresh, qcong-with-bif, qcong-with-recovery, qcong-with-srtt, qcong-with-rttvar, qcong-with-latest, qcong-with-pto-count, qcong-with-probes, qcong-with-w-max, qcong-with-w-last-max, qcong-with-epoch-start, qcong-with-origin-point, qcong-with-k-ms, qcong-with-w-est, qcong-with-min-rtt, qcong-with-curr-rtt-min, qcong-with-rtt-samples, qcong-with-css-rounds, qflow, make-qflow, qflow-peer-max-data, qflow-tx-data, qflow-rx-max-data, qflow-rx-data, qflow-rx-read, qflow-peer-sd-bl, qflow-peer-sd-br, qflow-peer-sd-uni, qflow-peer-max-bidi, qflow-peer-max-uni, qflow-next-bidi, qflow-next-uni, qflow-peer-bidi-count, qflow-peer-uni-count, qflow-our-max-bidi, qflow-our-max-uni, qflow-peer-bidi-closed, qflow-peer-uni-closed, qflow-peer-acl, qflow-peer-no-mig, qflow-local-no-mig, qflow-peer-max-udp, qflow-with-peer-max-data, qflow-with-tx-data, qflow-with-rx-max-data, qflow-with-rx-data, qflow-with-rx-read, qflow-with-peer-max-bidi, qflow-with-peer-max-uni, qflow-with-next-bidi, qflow-with-next-uni, qflow-with-peer-bidi-count, qflow-with-peer-uni-count, qflow-with-our-max-bidi, qflow-with-our-max-uni, qflow-with-peer-bidi-closed, qflow-with-peer-uni-closed, qflow-with-peer-acl, qflow-with-peer-no-mig, qflow-with-peer-max-udp, qcnt, make-qcnt, qcnt-sent, qcnt-recv, qcnt-lost, qcnt-retx, qcnt-dropped, qcnt-app-elic, qcnt-with-sent, qcnt-with-recv, qcnt-with-lost, qcnt-with-retx, qcnt-with-dropped, qcnt-with-app-elic, qhs, make-qhs, qhs-priv, qhs-pub, qhs-random, qhs-transcript, qhs-hs-secret, qhs-c-hs, qhs-s-hs, qhs-peer-key, qhs-step, qhs-cipher, qhs-cipher-pref, qhs-with-priv, qhs-with-transcript, qhs-with-hs-secret, qhs-with-c-hs, qhs-with-s-hs, qhs-with-peer-key, qhs-with-step, qhs-with-cipher, new-stream, seed-bytes, random-seed, sent-bytes, take-ranges, ranges-add-loop, drop-ranges, ranges-has, rxins, rxins-chunks, rxins-off, rxins-data, rxins-ok, stream-chunk-cap, crypto-chunk-cap, ck-count, ck-bytes, reasm-insert, chunks-len, rev-onto, tp-int, tp-bytes, decode-tp, peer-tp-flow, hs-wrap, hs-secrets, ap-secrets, finished-mac, cv-content, alpn-bytes, sn-count, sn-tmax, sn-put, sn-get, sn-min, sn-drop-min, sn-del, sn-del-acked, sn-range-desc, sn-all, loss-delay, pto-period, rtt-update, cc-on-ack, cc-on-loss, acked-packets, lost-packets, loss-deadline-loop, dl-min, uni-sid, stream-sendable, stream-tx-done, drop-sid, max-path-resps, pn-sum, max-pkt, deadline-after, max-server-conns, dgram-dcid, call-tag, vlq-len, vlq-decode-min, pn-encode-len, pn-decode, pn-window-add, pn-window-dup, hdrraw, hdrraw-long, hdrraw-ptype, hdrraw-dcid, hdrraw-scid, hdrraw-token, hdrraw-pnoff, hdrraw-end, parse-hdr-raw, map-keys-for, list-drop-eq, map-del-keys, map-put-val, dec-ack-raw, dec-stream-raw, dec-close-raw, dec-new-cid-raw, stream-totals-map, window-end, encode-tp-raw, streamrxres, streamrxres-err, streamrxres-msg, streamrxres-st, streamrxres-fl, stream-rx-step, streamresetres, streamresetres-err, streamresetres-msg, streamresetres-st, streamresetres-fl, streamresetres-credit, stream-reset-step, flow-credit-streams, flow-open-stream, creditres, creditres-st, creditres-fl, creditres-smax, creditres-cmax, flow-consume-credit

// import acr_tls as tls

// import acr_tls_crypto as tc

// Encode the low 8 bits of v as one byte.
func b1(v int64) string {
	return bytesByte((v & 255))
}

// Encode the low 16 bits of v big-endian.
// local
func be16(v int64) string {
	return alCat(b1(alShr(v, 8)), b1(v))
}

// Swap the 4 bytes of an unsigned 32-bit word between big-endian and little-endian order.
// local
func swap32(v int64) int64 {
	return ((alWrap(alShl((v & 255), 24)) | alWrap(alShl((v & 65280), 8))) | ((alShr(v, 8) & 65280) | (alShr(v, 24) & 255)))
}

// Encode the low 24 bits of v big-endian (handshake message lengths).
// local
func be24(v int64) string {
	return alCat(b1(alShr(v, 16)), b1(alShr(v, 8)), b1(v))
}

// Encode the low 32 bits of v big-endian via a single native bytes-u32 allocation.
func be32(v int64) string {
	return bytesU32(swap32(v))
}

// Encode a non-negative fixnum as 8 big-endian bytes (AEAD nonce packet number).
// local
func be64(v int64) string {
	return alCat(be32(alShr(v, 32)), be32(v))
}

// Read a big-endian 24-bit integer at offset i.
func rd24(s string, i int64) int64 {
	return (alWrap(alShl(alAt(s, i), 16)) | (alWrap(alShl(alAt(s, alWrap((i + 1))), 8)) | alAt(s, alWrap((i + 2)))))
}

// Read a big-endian 32-bit integer at offset i.
func rd32(s string, i int64) int64 {
	return (alWrap(alShl(rd24(s, i), 8)) | alAt(s, alWrap((i + 3))))
}

// Fold a bounded big-endian byte span into an integer for packet numbers and varints.
func beInt(s string, i int64, end int64, acc int64) int64 {
	if (i >= end) {
		return acc
	} else {
		return beInt(s, alWrap((i + 1)), end, (alWrap(alShl(acc, 8)) | alAt(s, i)))
	}
}

// Accumulate n copies of byte b into chunk list acc.
// local
func repLoop(n int64, b string, acc []string) string {
	if (n <= 0) {
		return bytesConcat(acc)
	} else {
		return repLoop(alWrap((n - 1)), b, alCons(b, acc))
	}
}

// Build n zero bytes for padding, nonces and HKDF inputs.
func zeros(n int64) string {
	if (n <= 0) {
		return ""
	} else {
		return zerosPos(n)
	}
}

// n > 0 zero bytes built from 8-byte chunks.
// local
func zerosPos(n int64) string {
	return repLoop(alShr(n, 3), bytesU64(0), []any{alSub(bytesU64(0), 0, (n & 7))})
}

// Append XOR of a[i..n) and b[i..n) into sb.
// local
// !unique: sb: !strbuf
func xorSbLoop(a string, b string, i int64, n int64, sb Strbuf) string {
	if (i >= n) {
		return strbufToStr(sb)
	} else {
		return xorSbLoop(a, b, alWrap((i + 1)), n, strbufPushByteBang(sb, (alAt(a, i) ^ alAt(b, i))))
	}
}

// XOR equal-length byte strings with zero-loop fast paths for 1..4 byte packet number masks.
func xorBytes(a string, b string) string {
	n := alLen(a)
	if (n == 1) {
		return bytesByte((alAt(a, 0) ^ alAt(b, 0)))
	} else if (n == 2) {
		return alCat(bytesByte((alAt(a, 0) ^ alAt(b, 0))), bytesByte((alAt(a, 1) ^ alAt(b, 1))))
	} else if (n == 4) {
		return bytesU32((bytesU32At(a, 0) ^ bytesU32At(b, 0)))
	} else {
		return xorSbLoop(a, b, 0, n, strbufNew(n))
	}
}

// Accumulate byte differences so the comparison time depends only on the length.
// local
func ctEqLoop(a string, b string, i int64, d int64) bool {
	if (i >= alLen(a)) {
		return (d == 0)
	} else {
		return ctEqLoop(a, b, alWrap((i + 1)), (d | (alAt(a, i) ^ alAt(b, i))))
	}
}

// Constant-time equality for Finished verification.
func ctEq(a string, b string) bool {
	return ((alLen(a) == alLen(b)) && alTruthy(ctEqLoop(a, b, 0, 0)))
}

// Smaller of two fixnums.
func imin(a int64, b int64) int64 {
	if (a < b) {
		return a
	} else {
		return b
	}
}

// Larger of two fixnums.
func imax(a int64, b int64) int64 {
	if (a > b) {
		return a
	} else {
		return b
	}
}

// Saturating 61-bit signed fixnum addition (clamps at +/-2^60 boundaries instead of wrapping).
func fxSatAdd(a int64, b int64) int64 {
	if ((b > 0) && (a > alWrap((1152921504606846975 - b)))) {
		return 1152921504606846975
	} else if ((b < 0) && (a < alWrap((-1152921504606846976 - b)))) {
		return -1152921504606846976
	} else {
		return alWrap((a + b))
	}
}

// Saturating 61-bit signed fixnum subtraction (clamps at +/-2^60 boundaries instead of wrapping).
func fxSatSub(a int64, b int64) int64 {
	if ((b < 0) && (a > alWrap((1152921504606846975 + b)))) {
		return 1152921504606846975
	} else if ((b > 0) && (a < alWrap((-1152921504606846976 + b)))) {
		return -1152921504606846976
	} else {
		return alWrap((a - b))
	}
}

// Saturating 61-bit multiplication for non-negative fixnums (returns 0 when either operand <= 0).
func fxSatMulPos(a int64, b int64) int64 {
	if ((a <= 0) || (b <= 0)) {
		return 0
	} else if (a > alWrap(alDiv(1152921504606846975, b))) {
		return 1152921504606846975
	} else {
		return alWrap((a * b))
	}
}

// Lowercase hex digit for a nibble.
// local
func hexNib(v int64) string {
	return bytesByte(func() any { if (v < 10) { return alWrap((48 + v)) }; return alWrap((87 + v)) }())
}

// Hex-encode s from the end so the chunk list comes out in order.
func hexLoop(s string, i int64, acc []string) string {
	if (i < 0) {
		return bytesConcat(acc)
	} else {
		return hexLoop(
			s,
			alWrap((i - 1)),
			alCons(hexNib(alShr(alAt(s, i), 4)), alCons(hexNib((alAt(s, i) & 15)), acc)),
		)
	}
}

// Decode one hex digit to 0..15, or -1 when invalid.
// local
func unhexVal(c int64) int64 {
	if ((c >= 48) && (c <= 57)) {
		return alWrap((c - 48))
	} else if ((c >= 97) && (c <= 102)) {
		return alWrap((c - 87))
	} else if ((c >= 65) && (c <= 70)) {
		return alWrap((c - 55))
	} else {
		return -1
	}
}

// Decode hex pairs from offset i, failing on any invalid digit.
// local
func unhexLoop(s string, i int64, acc []string) *string {
	if (i >= alLen(s)) {
		return bytesConcat(reverse(acc))
	} else {
		h := unhexVal(alAt(s, i))
		l := unhexVal(alAt(s, alWrap((i + 1))))
		if ((h < 0) || (l < 0)) {
			return nil
		} else {
			return unhexLoop(s, alWrap((i + 2)), alCons(b1((alWrap(alShl(h, 4)) | l)), acc))
		}
	}
}

// Decode a hex string to bytes, or nil for odd length or invalid digits.
func unhex(s string) *string {
	if ((alLen(s) & 1) == 1) {
		return nil
	} else {
		return unhexLoop(s, 0, nil)
	}
}

// Decode a trusted constant hex string, failing loudly on a typo.
func hexc(s string) string {
	r := unhex(s)
	if (r == nil) {
		panic("acr_quic: bad hex constant")
	} else {
		return r
	}
}

// Largest varint this implementation represents (fixnum ceiling 2^60-1, below the RFC's 2^62-1).
func vlqCeiling() int64 {
	return 1152921504606846975
}

// Minimal varint encoding of v, or nil when v is negative or above the fixnum ceiling.
func vlqEncode(v int64) *string {
	if ((v < 0) || (v > vlqCeiling())) {
		return nil
	} else if (v < 64) {
		return b1(v)
	} else if (v < 16384) {
		return be16((v | 16384))
	} else if (v < 1073741824) {
		return be32((v | 2147483648))
	} else {
		return alCat(be32((alShr(v, 32) | 3221225472)), be32(v))
	}
}

// Encode a varint the implementation produced itself; an out-of-range value is a bug.
func vlq(v int64) string {
	e := vlqEncode(v)
	if (e == nil) {
		panic("acr_quic: varint out of range")
	} else {
		return e
	}
}

// Encoded size announced by the two high bits of the first byte.
func vlqSizeAt(s string, off int64) int64 {
	return alWrap(alShl(1, alShr(alAt(s, off), 6)))
}

// True when a complete varint fits before end and its value stays within the fixnum ceiling.
func vlqOk(s string, off int64, end int64) bool {
	return ((off >= 0) &&
		(off < end) &&
		(alWrap((off + vlqSizeAt(s, off))) <= end) &&
		((alAt(s, off) < 192) || ((alAt(s, off) & 63) < 16)))
}

// Value of the varint at off (caller has checked vlq-ok).
func vlqAt(s string, off int64) int64 {
	return beInt(s, alWrap((off + 1)), alWrap((off + vlqSizeAt(s, off))), (alAt(s, off) & 63))
}

// Decode a varint at off as (value . next-offset), or nil when truncated or overflowing.
func vlqDecode(s string, off int64) *struct{ Head int64; Tail int64 } {
	if alTruthy(vlqOk(s, off, alLen(s))) {
		return alCons(vlqAt(s, off), alWrap((off + vlqSizeAt(s, off))))
	} else {
		panic("non-exhaustive")
	}
}

// Read n consecutive varints before end as (values . next-offset), or nil when malformed.
func vlqs(s string, off int64, end int64, n int64, acc []int64) *struct{ Head []int64; Tail int64 } {
	if (n <= 0) {
		return alCons(reverse(acc), off)
	} else if alTruthy(vlqOk(s, off, end)) {
		return vlqs(s, alWrap((off + vlqSizeAt(s, off))), end, alWrap((n - 1)), alCons(vlqAt(s, off), acc))
	} else {
		return nil
	}
}

// Low n bytes of pn, big-endian (fast paths for common 1- and 2-byte packet numbers).
func pnBytes(pn int64, n int64) string {
	if (n == 1) {
		return bytesByte((pn & 255))
	} else if (n == 2) {
		return alCat(bytesByte((alShr(pn, 8) & 255)), bytesByte((pn & 255)))
	} else if (n == 4) {
		return be32(pn)
	} else {
		return alSub(be32(pn), alWrap((4 - n)), 4)
	}
}

// Encode the additional ACK ranges as gap/length varint pairs after the first range.
// local
func encAckRanges(prevLo int64, rs []struct{ Head int64; Tail int64 }, acc []string) string {
	if (rs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		hi := alHead(alHead(rs))
		lo := alTail(alHead(rs))
		return encAckRanges(
			lo,
			alTail(rs),
			alCons(alCat(vlq(alWrap((alWrap((prevLo - hi)) - 2))), vlq(alWrap((hi - lo)))), acc),
		)
	}
}

// Encode an ACK frame (type 0x02) from descending ranges.
func encAck(delay int64, rs []struct{ Head int64; Tail int64 }) string {
	hi := alHead(alHead(rs))
	lo := alTail(alHead(rs))
	return alCat(b1(2), vlq(hi), vlq(delay), vlq(alWrap((alLen(rs) - 1))), vlq(alWrap((hi - lo))), encAckRanges(lo, alTail(rs), nil))
}

// Largest stream count we open or grant (index n has ID 4n+3, so more would pass the fixnum ceiling 2^60-1);
// received counts up to the RFC 9000 maximum 2^60 are legal and are clamped to it.
func maxStreamCount() int64 {
	return 288230376151711744
}

// Count a run of zero bytes (consecutive PADDING frames).
func zeroRun(s string, i int64, end int64) int64 {
	if ((i < end) && (alAt(s, i) == 0)) {
		return zeroRun(s, alWrap((i + 1)), end)
	} else {
		return i
	}
}

// Stream count at off as (count . next-offset), nil when truncated or above the RFC 9000 maximum 2^60 (Sections
// 4.6, 18.2, 19.11, 19.14); 2^60's only encoding (d0 00 .. 00) exceeds the fixnum ceiling and reads as 2^60-1.
func streamCountAt(s string, off int64, end int64) *struct{ Head int64; Tail int64 } {
	if alTruthy(vlqOk(s, off, end)) {
		return alCons(vlqAt(s, off), alWrap((off + vlqSizeAt(s, off))))
	} else if ((off >= 0) &&
		(alWrap((off + 8)) <= end) &&
		(alAt(s, off) == 208) &&
		(zeroRun(s, alWrap((off + 1)), alWrap((off + 8))) == alWrap((off + 8)))) {
		return alCons(vlqCeiling(), alWrap((off + 8)))
	} else {
		return nil
	}
}

// Decode additional ACK ranges, rejecting any that would go below packet number zero.
func decAckRanges(s string, p int64, end int64, n int64, prevLo int64, acc []struct{ Head int64; Tail int64 }) *struct{ Head []struct{ Head int64; Tail int64 }; Tail int64 } {
	if (n <= 0) {
		return alCons(reverse(acc), p)
	} else {
		r := vlqs(s, p, end, 2, nil)
		if (r == nil) {
			return nil
		} else {
			gap := nth(0, alHead(r))
			rl := nth(1, alHead(r))
			if ((gap < 0) || (prevLo < 2) || (gap > alWrap((prevLo - 2)))) {
				return nil
			} else {
				hi := alWrap((alWrap((prevLo - gap)) - 2))
				if ((rl < 0) || (rl > hi)) {
					return nil
				} else {
					return decAckRanges(
						s,
						alTail(r),
						end,
						alWrap((n - 1)),
						alWrap((hi - rl)),
						alCons(alCons(hi, alWrap((hi - rl))), acc),
					)
				}
			}
		}
	}
}

// Decode a varint length followed by that many bytes as (bytes . next), or nil.
func decLenbytes(s string, p int64, end int64) *struct{ Head string; Tail int64 } {
	if (!(alTruthy(vlqOk(s, p, end)))) {
		return nil
	} else {
		n := vlqAt(s, p)
		q := alWrap((p + vlqSizeAt(s, p)))
		if ((n < 0) || (n > alWrap((end - q)))) {
			return nil
		} else {
			return alCons(alSub(s, q, alWrap((q + n))), alWrap((q + n)))
		}
	}
}

// Per-packet AEAD nonce: the 12-byte IV XORed with the left-padded 64-bit big-endian packet number.
func pnNonce(iv string, pn int64) string {
	w1 := (bytesU32At(iv, 4) ^ swap32(alShr(pn, 32)))
	w2 := (bytesU32At(iv, 8) ^ swap32(pn))
	return alCat(alSub(iv, 0, 4), bytesU32(w1), bytesU32(w2))
}

// ChaCha20 header protection mask (RFC 9001 Section 5.4.4): counter and nonce come from the sample.
func hpMask(hp string, sample string) string {
	return alSub(tls.chacha20Block(hp, bytesU32At(sample, 0), alSub(sample, 4, 16)), 0, 5)
}

// Append zero bytes (PADDING frames) until payload has at least n bytes.
func padMin(payload string, n int64) string {
	if (alLen(payload) >= n) {
		return payload
	} else {
		return alCat(payload, zeros(alWrap((n - alLen(payload)))))
	}
}

// Pad a 1-RTT short-header payload so the protected datagram reaches at least 1200 bytes (RFC 9000 Section 8.2.1).
func padShort1200(payload string, dcidLen int64, pn int64, largestAcked int64) string {
	return padMin(payload, imax(0, alWrap((alWrap((1183 - dcidLen)) - pnEncodeLen(pn, largestAcked)))))
}

// True when the reserved bits of an unmasked first byte are set (long 0x0c, short 0x18).
func reservedSet(long bool, b0 int64) bool {
	return (!((b0 & func() any { if alTruthy(long) { return 12 }; return 24 }()) == 0))
}

// One sent ack-eliciting packet awaiting acknowledgement.
type QSent[F any] struct {
	Pn int64
	Time int64
	Size int64
	Frames []F
}

func makeQsent[F any](pn int64, time int64, size int64, frames []F) QSent[F] {
	return QSent[F]{Pn: pn, Time: time, Size: size, Frames: frames}
}

// Out-of-order reassembly chunks of one CRYPTO or STREAM receive side, ordered by start offset: an AVL
// tree whose nodes cache their height and chunk count (CkTip is the empty tree).
type ChunkTree interface {
	isChunkTree()
}

type CkTip struct{}

func (CkTip) isChunkTree() {}

type CkNode struct {
	L ChunkTree
	K int64
	V string
	R ChunkTree
	H int64
	N int64
}

func (CkNode) isChunkTree() {}

// In-flight packets of one packet number space, ordered by packet number: an AVL tree whose nodes cache
// their height, packet count and latest send time (SnTip is the empty tree).
type SentTree[F any] interface {
	isSentTree()
}

type SnTip[F any] struct{}

func (SnTip[F]) isSentTree() {}

type SnNode[F any] struct {
	L SentTree[F]
	P QSent[F]
	R SentTree[F]
	H int64
	N int64
	Tmax int64
}

func (SnNode[F]) isSentTree() {}

// One stream: chunked send queue (head chunk and read position, forward and reversed tail chunks, unsent bytes), send
// offset/FIN/limit/reset, and receive reassembly, ready queue (reversed), final size, high offset, limit, read, reset.
type QStream struct {
	Id int64
	TxHead string
	TxPos int64
	TxQ []string
	TxRq []string
	TxUnsent int64
	TxOff int64
	TxFin bool
	TxFinSent bool
	TxMax int64
	TxReset bool
	RxChunks ChunkTree
	RxOff int64
	RxReady []string
	RxReadyLen int64
	RxFin int64
	RxHigh int64
	RxMax int64
	RxRead int64
	RxReset int64
	FinDelivered bool
}

func makeQstream(id int64, txHead string, txPos int64, txQ []string, txRq []string, txUnsent int64, txOff int64, txFin bool, txFinSent bool, txMax int64, txReset bool, rxChunks ChunkTree, rxOff int64, rxReady []string, rxReadyLen int64, rxFin int64, rxHigh int64, rxMax int64, rxRead int64, rxReset int64, finDelivered bool) QStream {
	return QStream{Id: id, TxHead: txHead, TxPos: txPos, TxQ: txQ, TxRq: txRq, TxUnsent: txUnsent, TxOff: txOff, TxFin: txFin, TxFinSent: txFinSent, TxMax: txMax, TxReset: txReset, RxChunks: rxChunks, RxOff: rxOff, RxReady: rxReady, RxReadyLen: rxReadyLen, RxFin: rxFin, RxHigh: rxHigh, RxMax: rxMax, RxRead: rxRead, RxReset: rxReset, FinDelivered: finDelivered}
}

// RFC 9002 / RFC 9438 CUBIC congestion, HyStart++ and RTT state (nanoseconds).
type QCong struct {
	Cwnd int64
	Ssthresh int64
	Bif int64
	Recovery int64
	Srtt int64
	Rttvar int64
	Latest int64
	PtoCount int64
	Probes int64
	WMax int64
	WLastMax int64
	EpochStart int64
	OriginPoint int64
	KMs int64
	WEst int64
	MinRtt int64
	CurrRttMin int64
	RttSamples int64
	CssRounds int64
}

func makeQcong(cwnd int64, ssthresh int64, bif int64, recovery int64, srtt int64, rttvar int64, latest int64, ptoCount int64, probes int64, wMax int64, wLastMax int64, epochStart int64, originPoint int64, kMs int64, wEst int64, minRtt int64, currRttMin int64, rttSamples int64, cssRounds int64) QCong {
	return QCong{Cwnd: cwnd, Ssthresh: ssthresh, Bif: bif, Recovery: recovery, Srtt: srtt, Rttvar: rttvar, Latest: latest, PtoCount: ptoCount, Probes: probes, WMax: wMax, WLastMax: wLastMax, EpochStart: epochStart, OriginPoint: originPoint, KMs: kMs, WEst: wEst, MinRtt: minRtt, CurrRttMin: currRttMin, RttSamples: rttSamples, CssRounds: cssRounds}
}

// Connection flow control, stream accounting and migration transport parameter flags.
type QFlow struct {
	PeerMaxData int64
	TxData int64
	RxMaxData int64
	RxData int64
	RxRead int64
	PeerSdBl int64
	PeerSdBr int64
	PeerSdUni int64
	PeerMaxBidi int64
	PeerMaxUni int64
	NextBidi int64
	NextUni int64
	PeerBidiCount int64
	PeerUniCount int64
	OurMaxBidi int64
	OurMaxUni int64
	PeerBidiClosed int64
	PeerUniClosed int64
	PeerAcl int64
	PeerNoMig bool
	LocalNoMig bool
	PeerMaxUdp int64
}

func makeQflow(peerMaxData int64, txData int64, rxMaxData int64, rxData int64, rxRead int64, peerSdBl int64, peerSdBr int64, peerSdUni int64, peerMaxBidi int64, peerMaxUni int64, nextBidi int64, nextUni int64, peerBidiCount int64, peerUniCount int64, ourMaxBidi int64, ourMaxUni int64, peerBidiClosed int64, peerUniClosed int64, peerAcl int64, peerNoMig bool, localNoMig bool, peerMaxUdp int64) QFlow {
	return QFlow{PeerMaxData: peerMaxData, TxData: txData, RxMaxData: rxMaxData, RxData: rxData, RxRead: rxRead, PeerSdBl: peerSdBl, PeerSdBr: peerSdBr, PeerSdUni: peerSdUni, PeerMaxBidi: peerMaxBidi, PeerMaxUni: peerMaxUni, NextBidi: nextBidi, NextUni: nextUni, PeerBidiCount: peerBidiCount, PeerUniCount: peerUniCount, OurMaxBidi: ourMaxBidi, OurMaxUni: ourMaxUni, PeerBidiClosed: peerBidiClosed, PeerUniClosed: peerUniClosed, PeerAcl: peerAcl, PeerNoMig: peerNoMig, LocalNoMig: localNoMig, PeerMaxUdp: peerMaxUdp}
}

// Packet counters.
type QCnt struct {
	Sent int64
	Recv int64
	Lost int64
	Retx int64
	Dropped int64
	AppElic int64
}

func makeQcnt(sent int64, recv int64, lost int64, retx int64, dropped int64, appElic int64) QCnt {
	return QCnt{Sent: sent, Recv: recv, Lost: lost, Retx: retx, Dropped: dropped, AppElic: appElic}
}

// Handshake secrets, progress (client steps 0..5, server steps 10..12) and negotiated TLS 1.3 cipher.
type QHs struct {
	Priv string
	Pub string
	Random string
	Transcript string
	HsSecret string
	CHs string
	SHs string
	PeerKey string
	Step int64
	Cipher int64
	CipherPref int64
}

func makeQhs(priv string, pub string, random string, transcript string, hsSecret string, cHs string, sHs string, peerKey string, step int64, cipher int64, cipherPref int64) QHs {
	return QHs{Priv: priv, Pub: pub, Random: random, Transcript: transcript, HsSecret: hsSecret, CHs: cHs, SHs: sHs, PeerKey: peerKey, Step: step, Cipher: cipher, CipherPref: cipherPref}
}

// Fresh stream with the given send and receive limits.
func newStream(sid int64, txMax int64, rxMax int64) QStream {
	return makeQstream(
		sid,
		"",
		0,
		nil,
		nil,
		0,
		0,
		nil,
		nil,
		txMax,
		nil,
		CkTip{},
		0,
		nil,
		0,
		-1,
		0,
		rxMax,
		0,
		-1,
		nil,
	)
}

// Derive 32 independent bytes for purpose label from a connection seed.
func seedBytes(seed string, label string) string {
	return hmacSha256(seed, label)
}

// Fresh 32-byte connection seed straight from the OS CSPRNG (runtime PAL getrandom / arc4random_buf /
// BCryptGenRandom); sys-random-bytes raises instead of returning short or predictable output.
// !caps: !fs-ro
func randomSeed() string {
	r := sysRandomBytes(32)
	if (alLen(r) == 32) {
		return r
	} else {
		panic("acr_quic: OS CSPRNG returned short output")
	}
}

// Sum the in-flight bytes of sent packets.
func sentBytes[F any](ps []QSent[F], acc int64) int64 {
	if (ps == nil) {
		return acc
	} else {
		return sentBytes(alTail(ps), alWrap((acc + qsentSize(alHead(ps)))))
	}
}

// Keep at most n leading ranges.
func takeRanges(rs []struct{ Head int64; Tail int64 }, n int64, acc []struct{ Head int64; Tail int64 }) []struct{ Head int64; Tail int64 } {
	if ((rs == nil) || (n <= 0)) {
		return reverse(acc)
	} else {
		return takeRanges(alTail(rs), alWrap((n - 1)), alCons(alHead(rs), acc))
	}
}

// Insert pn into descending disjoint ranges, merging neighbours (overflow-safe at hi = 2^60 - 1).
func rangesAddLoop(rs []struct{ Head int64; Tail int64 }, pn int64, prefix []struct{ Head int64; Tail int64 }) []struct{ Head int64; Tail int64 } {
	if (rs == nil) {
		return append(reverse(prefix), []any{alCons(pn, pn)})
	} else {
		hi := alHead(alHead(rs))
		lo := alTail(alHead(rs))
		if ((pn > hi) && (alWrap((pn - hi)) > 1)) {
			return append(reverse(prefix), alCons(alCons(pn, pn), rs))
		} else if ((pn > hi) && (alWrap((pn - hi)) == 1)) {
			return append(reverse(prefix), alCons(alCons(pn, lo), alTail(rs)))
		} else if (pn >= lo) {
			return append(reverse(prefix), rs)
		} else if (alWrap((lo - pn)) == 1) {
			rest := alTail(rs)
			if ((!(rest == nil)) && (pn > alHead(alHead(rest))) && (alWrap((pn - alHead(alHead(rest)))) == 1)) {
				return append(reverse(prefix), alCons(alCons(hi, alTail(alHead(rest))), alTail(rest)))
			} else {
				return append(reverse(prefix), alCons(alCons(hi, pn), rest))
			}
		} else {
			return rangesAddLoop(alTail(rs), pn, alCons(alHead(rs), prefix))
		}
	}
}

// Ranges after the first n (the ones take-ranges drops).
func dropRanges(rs []struct{ Head int64; Tail int64 }, n int64) []struct{ Head int64; Tail int64 } {
	if ((rs == nil) || (n <= 0)) {
		return rs
	} else {
		return dropRanges(alTail(rs), alWrap((n - 1)))
	}
}

// True when pn was already received (duplicate suppression).
func rangesHas(rs []struct{ Head int64; Tail int64 }, pn int64) bool {
	if (rs == nil) {
		return nil
	} else if ((pn <= alHead(alHead(rs))) && (pn >= alTail(alHead(rs)))) {
		return true
	} else {
		return rangesHas(alTail(rs), pn)
	}
}

// True when pn lies in one of the acknowledged ranges.
// local
func inRanges(rs []struct{ Head int64; Tail int64 }, pn int64) bool {
	return rangesHas(rs, pn)
}

// Reassembly outcome: remaining out-of-order chunks (disjoint, all above off), new contiguous offset,
// newly contiguous data, and ok nil when the insert would exceed the chunk-count cap.
type RxIns struct {
	Chunks ChunkTree
	Off int64
	Data []string
	Ok bool
}

func makeRxins(chunks ChunkTree, off int64, data []string, ok bool) RxIns {
	return RxIns{Chunks: chunks, Off: off, Data: data, Ok: ok}
}

// Most out-of-order chunks buffered per stream (legitimate 1000-byte framing of a 256 KiB window
// needs about 262).
func streamChunkCap() int64 {
	return 1024
}

// Most out-of-order CRYPTO chunks buffered per packet number space (a 64 KiB window of 900-byte
// frames needs about 73).
func cryptoChunkCap() int64 {
	return 256
}

// Height of a chunk tree (0 when empty).
// local
func ckHeight(ck ChunkTree) int64 {
	__xar_m := ck
	if __xar_v, ok := __xar_m.(CkNode); ok {
		h := __xar_v.H
		_ = h
		return h
	}
	return 0
}

// Number of chunks in a chunk tree, cached in every node so the chunk-cap check is O(1).
func ckCount(ck ChunkTree) int64 {
	__xar_m := ck
	if __xar_v, ok := __xar_m.(CkNode); ok {
		n := __xar_v.N
		_ = n
		return n
	}
	return 0
}

// Node over two subtrees with its cached height and chunk count.
// local
func ckNode(l ChunkTree, k int64, v string, r ChunkTree) ChunkTree {
	return CkNode{L: l, K: k, V: v, R: r, H: alWrap((1 + imax(ckHeight(l), ckHeight(r)))), N: alWrap((1 + alWrap((ckCount(l) + ckCount(r)))))}
}

// Node over subtrees whose heights differ by at most 2, rotated back into AVL balance.
// local
func ckBalance(l ChunkTree, k int64, v string, r ChunkTree) ChunkTree {
	hl := ckHeight(l)
	hr := ckHeight(r)
	if (hl > alWrap((hr + 1))) {
		__xar_m := l
		if __xar_v, ok := __xar_m.(CkNode); ok {
			ll := __xar_v.L
			_ = ll
			lk := __xar_v.K
			_ = lk
			lv := __xar_v.V
			_ = lv
			lr := __xar_v.R
			_ = lr
			if (ckHeight(ll) >= ckHeight(lr)) {
				return ckNode(ll, lk, lv, ckNode(lr, k, v, r))
			} else {
				__xar_m_2 := lr
				if __xar_v_2, ok := __xar_m_2.(CkNode); ok {
					ml := __xar_v_2.L
					_ = ml
					mk := __xar_v_2.K
					_ = mk
					mv := __xar_v_2.V
					_ = mv
					mr := __xar_v_2.R
					_ = mr
					return ckNode(ckNode(ll, lk, lv, ml), mk, mv, ckNode(mr, k, v, r))
				}
				return ckNode(l, k, v, r)
			}
		}
		return ckNode(l, k, v, r)
	} else if (hr > alWrap((hl + 1))) {
		__xar_m := r
		if __xar_v, ok := __xar_m.(CkNode); ok {
			rl := __xar_v.L
			_ = rl
			rk := __xar_v.K
			_ = rk
			rv := __xar_v.V
			_ = rv
			rr := __xar_v.R
			_ = rr
			if (ckHeight(rr) >= ckHeight(rl)) {
				return ckNode(ckNode(l, k, v, rl), rk, rv, rr)
			} else {
				__xar_m_2 := rl
				if __xar_v_2, ok := __xar_m_2.(CkNode); ok {
					ml := __xar_v_2.L
					_ = ml
					mk := __xar_v_2.K
					_ = mk
					mv := __xar_v_2.V
					_ = mv
					mr := __xar_v_2.R
					_ = mr
					return ckNode(ckNode(l, k, v, ml), mk, mv, ckNode(mr, rk, rv, rr))
				}
				return ckNode(l, k, v, r)
			}
		}
		return ckNode(l, k, v, r)
	} else {
		return ckNode(l, k, v, r)
	}
}

// Insert the chunk v starting at k (replacing a chunk with an equal start).
// local
func ckPut(ck ChunkTree, k int64, v string) ChunkTree {
	__xar_m := ck
	if __xar_v, ok := __xar_m.(CkNode); ok {
		l := __xar_v.L
		_ = l
		k0 := __xar_v.K
		_ = k0
		v0 := __xar_v.V
		_ = v0
		r := __xar_v.R
		_ = r
		if (k < k0) {
			return ckBalance(ckPut(l, k, v), k0, v0, r)
		} else if (k > k0) {
			return ckBalance(l, k0, v0, ckPut(r, k, v))
		} else {
			return ckNode(l, k, v, r)
		}
	}
	return ckNode(CkTip{}, k, v, CkTip{})
}

// Lowest chunk as (start . data), or nil when the tree is empty.
// local
func ckMin(ck ChunkTree) *struct{ Head int64; Tail string } {
	__xar_m := ck
	if __xar_v, ok := __xar_m.(CkNode); ok {
		l := __xar_v.L
		_ = l
		k := __xar_v.K
		_ = k
		v := __xar_v.V
		_ = v
		if (ckCount(l) == 0) {
			return alCons(k, v)
		} else {
			return ckMin(l)
		}
	}
	return nil
}

// Tree without its lowest chunk.
// local
func ckDropMin(ck ChunkTree) ChunkTree {
	__xar_m := ck
	if __xar_v, ok := __xar_m.(CkNode); ok {
		l := __xar_v.L
		_ = l
		k := __xar_v.K
		_ = k
		v := __xar_v.V
		_ = v
		r := __xar_v.R
		_ = r
		if (ckCount(l) == 0) {
			return r
		} else {
			return ckBalance(ckDropMin(l), k, v, r)
		}
	}
	return ck
}

// Chunk with the greatest start at or below x as (start . data), else best.
// local
func ckFloor(ck ChunkTree, x int64, best *struct{ Head int64; Tail string }) *struct{ Head int64; Tail string } {
	__xar_m := ck
	if __xar_v, ok := __xar_m.(CkNode); ok {
		l := __xar_v.L
		_ = l
		k := __xar_v.K
		_ = k
		v := __xar_v.V
		_ = v
		r := __xar_v.R
		_ = r
		if (k == x) {
			return alCons(k, v)
		} else if (k < x) {
			return ckFloor(r, x, alCons(k, v))
		} else {
			return ckFloor(l, x, best)
		}
	}
	return best
}

// Chunks starting in [lo, hi) as (start . data) in ascending start order, prepended to acc.
// local
func ckRange(ck ChunkTree, lo int64, hi int64, acc []struct{ Head int64; Tail string }) []struct{ Head int64; Tail string } {
	__xar_m := ck
	if __xar_v, ok := __xar_m.(CkNode); ok {
		l := __xar_v.L
		_ = l
		k := __xar_v.K
		_ = k
		v := __xar_v.V
		_ = v
		r := __xar_v.R
		_ = r
		acc1 := func() any { if (alWrap((k + 1)) < hi) { return ckRange(r, lo, hi, acc) }; return acc }()
		acc2 := func() any { if ((k >= lo) && (k < hi)) { return alCons(alCons(k, v), acc1) }; return acc1 }()
		if (k > lo) {
			return ckRange(l, lo, hi, acc2)
		} else {
			return acc2
		}
	}
	return acc
}

// Total bytes buffered in a chunk tree.
func ckBytes(ck ChunkTree) int64 {
	__xar_m := ck
	if __xar_v, ok := __xar_m.(CkNode); ok {
		l := __xar_v.L
		_ = l
		v := __xar_v.V
		_ = v
		r := __xar_v.R
		_ = r
		return alWrap((alLen(v) + alWrap((ckBytes(l) + ckBytes(r)))))
	}
	return 0
}

// Maximal sub-ranges of d (placed at off, ending at end) that the ascending buffered chunks cs leave
// uncovered from a onward, prepended to acc.
// local
func gapPieces(d string, off int64, end int64, a int64, cs []struct{ Head int64; Tail string }, acc []struct{ Head int64; Tail string }) []struct{ Head int64; Tail string } {
	if (cs == nil) {
		if (a < end) {
			return alCons(alCons(a, alSub(d, alWrap((a - off)), alWrap((end - off)))), acc)
		} else {
			return acc
		}
	} else {
		k := alHead(alHead(cs))
		acc1 := func() any { if (a < k) { return alCons(alCons(a, alSub(d, alWrap((a - off)), alWrap((k - off)))), acc) }; return acc }()
		return gapPieces(d, off, end, imax(a, alWrap((k + alLen(alTail(alHead(cs)))))), alTail(cs), acc1)
	}
}

// Pieces of d at off that no buffered chunk covers yet. Only the chunk starting at or below off and the
// chunks starting inside the frame can overlap it, so this costs O(log n) plus the overlapped chunks.
// local
func uncoveredPieces(ck ChunkTree, off int64, d string) []struct{ Head int64; Tail string } {
	end := alWrap((off + alLen(d)))
	p := ckFloor(ck, off, nil)
	a := func() any { if (p == nil) { return off }; return imax(off, alWrap((alHead(p) + alLen(alTail(p))))) }()
	return gapPieces(d, off, end, a, ckRange(ck, alWrap((off + 1)), end, nil), nil)
}

// Store disjoint pieces in the chunk tree.
// local
func putPieces(ck ChunkTree, ps []struct{ Head int64; Tail string }) ChunkTree {
	if (ps == nil) {
		return ck
	} else {
		return putPieces(ckPut(ck, alHead(alHead(ps)), alTail(alHead(ps))), alTail(ps))
	}
}

// Drop buffered chunks that start below end (newly covered by contiguous data), lowest first, returning
// (chunks . tail) where tail is the part of the one chunk that may straddle end.
// local
func absorb(ck ChunkTree, end int64, tail string) struct{ Head ChunkTree; Tail string } {
	m := ckMin(ck)
	if (m == nil) {
		return struct{ Head ChunkTree; Tail string }{Head: ck, Tail: tail}
	} else {
		k := alHead(m)
		x := alTail(m)
		if (k >= end) {
			return struct{ Head ChunkTree; Tail string }{Head: ck, Tail: tail}
		} else {
			return absorb(
				ckDropMin(ck),
				end,
				func() any { if (alWrap((k + alLen(x))) > end) { return alSub(x, alWrap((end - k)), alLen(x)) }; return tail }(),
			)
		}
	}
}

// Pull buffered chunks that start exactly at the contiguous offset rxo (chunks are disjoint and above rxo).
// local
func reasmDrain(ck ChunkTree, rxo int64, acc []string) RxIns {
	m := ckMin(ck)
	if (m == nil) {
		return makeRxins(ck, rxo, reverse(acc), true)
	} else if (!(alHead(m) == rxo)) {
		return makeRxins(ck, rxo, reverse(acc), true)
	} else {
		return reasmDrain(ckDropMin(ck), alWrap((rxo + alLen(alTail(m)))), alCons(alTail(m), acc))
	}
}

// Insert data at off into a reassembly buffer whose contiguous prefix ends at rxo. Overlaps are
// trimmed on insert so buffered bytes never exceed the receive window, and at most cap chunks are
// held (ok nil when an insert would exceed it or off + len(d) would wrap past 2^60-1); empty data
// is a no-op so it never replaces a buffered chunk or spends the chunk cap. The ordered chunk tree
// keeps every frame, duplicates included, at O(log n) plus the chunks it overlaps, never a pass
// over every buffered chunk.
func reasmInsert(chunks ChunkTree, rxo int64, off int64, d string, cap_2 int64) RxIns {
	dlen := alLen(d)
	if ((off < 0) || (off > alWrap((vlqCeiling() - dlen)))) {
		return makeRxins(chunks, rxo, nil, nil)
	} else {
		end := alWrap((off + dlen))
		if ((dlen == 0) || (end <= rxo)) {
			return makeRxins(chunks, rxo, nil, true)
		} else if (off <= rxo) {
			head := alSub(d, alWrap((rxo - off)), dlen)
			ab := absorb(chunks, end, "")
			first := func() any { if (alLen(alTail(ab)) == 0) { return []any{head} }; return []any{alTail(ab), head} }()
			return reasmDrain(alHead(ab), alWrap((end + alLen(alTail(ab)))), first)
		} else {
			ps := uncoveredPieces(chunks, off, d)
			if (ps == nil) {
				return makeRxins(chunks, rxo, nil, true)
			} else if (alWrap((ckCount(chunks) + alLen(ps))) > cap_2) {
				return makeRxins(chunks, rxo, nil, nil)
			} else {
				return makeRxins(putPieces(chunks, ps), rxo, nil, true)
			}
		}
	}
}

// Total length of byte chunks.
func chunksLen(xs []string, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else {
		return chunksLen(alTail(xs), alWrap((acc + alLen(alHead(xs)))))
	}
}

// Prepend xs onto acc in reverse (pushes in-order chunks onto a reversed queue).
func revOnto(xs []string, acc []string) []string {
	if (xs == nil) {
		return acc
	} else {
		return revOnto(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Encode one integer transport parameter.
func tpInt(id int64, v int64) string {
	e := vlq(v)
	return alCat(vlq(id), vlq(alLen(e)), e)
}

// Encode one byte-string transport parameter.
func tpBytes(id int64, b string) string {
	return alCat(vlq(id), vlq(alLen(b)), b)
}

// Decode transport parameters into id -> raw value, rejecting duplicates and truncation.
func decodeTp(s string, off int64, acc map[int64]string) *map[int64]string {
	if (off >= alLen(s)) {
		return acc
	} else if (!(alTruthy(vlqOk(s, off, alLen(s))))) {
		return nil
	} else {
		id := vlqAt(s, off)
		rs := decLenbytes(s, alWrap((off + vlqSizeAt(s, off))), alLen(s))
		if ((rs == nil) || alHas(acc, id)) {
			return nil
		} else {
			return decodeTp(s, alTail(rs), alPut(acc, id, alHead(rs)))
		}
	}
}

// Integer transport parameter id, dflt when absent, or -1 when malformed.
// local
func tpGet(m map[int64]string, id int64, dflt int64) int64 {
	if (!(alHas(m, id))) {
		return dflt
	} else {
		raw := m[id]
		r := vlqDecode(raw, 0)
		if ((!(r == nil)) && (alTail(r) == alLen(raw))) {
			return alHead(r)
		} else {
			return -1
		}
	}
}

// Stream-count transport parameter (initial_max_streams_bidi/uni) clamped to max-stream-count, dflt when
// absent, or -1 when malformed or above the RFC 9000 Section 18.2 maximum 2^60.
// local
func tpStreamCount(m map[int64]string, id int64, dflt int64) int64 {
	if (!(alHas(m, id))) {
		return dflt
	} else {
		raw := m[id]
		r := streamCountAt(raw, 0, alLen(raw))
		if ((!(r == nil)) && (alTail(r) == alLen(raw))) {
			return imin(alHead(r), maxStreamCount())
		} else {
			return -1
		}
	}
}

// Authenticate the peer's transport parameters (RFC 9000 Sections 7.3, 18.2) and fold its limits into fl,
// or nil on any violation: a client must not send server-only parameters (0x00, 0x02, 0x0d, 0x10),
// 0x02 (stateless_reset_token) must be 16 bytes, 0x0d (preferred_address) must be 41 + cid_len (cid_len <= 20),
// and without Retry neither side sends 0x10.
func peerTpFlow(m map[int64]string, fl QFlow, client bool, dcid string, odcid string) *QFlow {
	idle := tpGet(m, 1, 0)
	udp := tpGet(m, 3, 65527)
	md := tpGet(m, 4, 0)
	bl := tpGet(m, 5, 0)
	br := tpGet(m, 6, 0)
	uni := tpGet(m, 7, 0)
	mb := tpStreamCount(m, 8, 0)
	mu := tpStreamCount(m, 9, 0)
	ade := tpGet(m, 10, 3)
	mad := tpGet(m, 11, 25)
	acl := tpGet(m, 14, 2)
	migBad := (alHas(m, 12) && (!(alLen(m[12]) == 0)))
	srtBad := (alHas(m, 2) && (!(alLen(m[2]) == 16)))
	paBad := alAnd(
		alHas(m, 13),
		func() any {
			return func() any {
				pa := m[13]
				return alOr(
					(alLen(pa) < 41),
					func() any {
						return func() any {
							cl := alAt(pa, 24)
							return ((cl > 20) || (!(alLen(pa) == alWrap((41 + cl)))))
						}()
					},
				)
			}()
		},
	)
	cidOk := (alHas(m, 15) && alEqual(m[15], dcid))
	odcidOk := ((!alTruthy(client)) || (alHas(m, 0) && alEqual(m[0], odcid)))
	roleOk := func() any { if alTruthy(client) { return (!(alHas(m, 16))) }; return (!(alHas(m, 0) || alHas(m, 2) || alHas(m, 13) || alHas(m, 16))) }()
	bad := alOr(
		migBad,
		func() any {
			return alOr(
				srtBad,
				func() any {
					return alOr(
						paBad,
						func() any {
							return ((idle < 0) ||
								(udp < 1200) ||
								(md < 0) ||
								(bl < 0) ||
								(br < 0) ||
								(uni < 0) ||
								(mb < 0) ||
								(mu < 0) ||
								(ade < 0) ||
								(ade > 20) ||
								(mad < 0) ||
								(mad >= 16384) ||
								(acl < 2))
						},
					)
				},
			)
		},
	)
	if (alTruthy(bad) || (!alTruthy(cidOk)) || (!alTruthy(odcidOk)) || (!alTruthy(roleOk))) {
		return nil
	} else {
		return qflowWithPeerMaxUdp(
			qflowWithPeerNoMig(
				qflowWithPeerAcl(
					qflowWithPeerMaxUni(
						qflowWithPeerMaxBidi(
							qflowWithPeerSdUni(
								qflowWithPeerSdBr(qflowWithPeerSdBl(qflowWithPeerMaxData(fl, md), bl), br),
								uni,
							),
							mb,
						),
						mu,
					),
					acl,
				),
				alHas(m, 12),
			),
			imin(1452, udp),
		)
	}
}

// Frame one handshake message as type, 24-bit length and body.
func hsWrap(mt int64, body string) string {
	return alCat(b1(mt), be24(alLen(body)), body)
}

// TLS 1.3 handshake secrets (hs-secret c-hs s-hs) from the (EC)DHE secret and hello transcript hash; a 48-byte
// hash selects the TLS_AES_256_GCM_SHA384 schedule (HKDF-SHA384, 48-byte secrets), any other SHA-256.
func hsSecrets(shared string, th string) []string {
	hl := func() any { if (alLen(th) == 48) { return 48 }; return 32 }()
	z := zeros(hl)
	early := tc.hkdfExtractH(hl, z, z)
	hs := tc.hkdfExtractH(hl, tc.deriveSecretH(hl, early, "derived", ""), shared)
	return []any{
		hs,
		tc.hkdfExpandLabelH(hl, hs, "c hs traffic", th, hl),
		tc.hkdfExpandLabelH(hl, hs, "s hs traffic", th, hl),
	}
}

// TLS 1.3 application secrets (c-ap . s-ap) from the handshake secret and full transcript hash (SHA-384 when the
// hash is 48 bytes).
func apSecrets(hs string, th string) struct{ Head string; Tail string } {
	hl := func() any { if (alLen(th) == 48) { return 48 }; return 32 }()
	master := tc.hkdfExtractH(hl, tc.deriveSecretH(hl, hs, "derived", ""), zeros(hl))
	return struct{ Head string; Tail string }{Head: tc.hkdfExpandLabelH(hl, master, "c ap traffic", th, hl), Tail: tc.hkdfExpandLabelH(hl, master, "s ap traffic", th, hl)}
}

// Finished verify_data: HMAC of the transcript hash under the finished key of base (HMAC-SHA384 for a 48-byte
// SHA-384 traffic secret, else HMAC-SHA256).
func finishedMac(base string, th string) string {
	return tc.tls13FinishedVerify(base, th)
}

// TLS 1.3 CertificateVerify signed content for the server.
func cvContent(th string) string {
	return alCat(repLoop(64, " ", nil), "TLS 1.3, server CertificateVerify", b1(0), th)
}

// Encode ALPN as a one-byte length prefix and the protocol name.
func alpnBytes(alpn string) string {
	return alCat(b1(alLen(alpn)), alpn)
}

// Height of a sent-packet tree (0 when empty).
// local
func snHeight[F any](st SentTree[F]) int64 {
	__xar_m := st
	if __xar_v, ok := __xar_m.(SnNode[F]); ok {
		h := __xar_v.H
		_ = h
		return h
	}
	return 0
}

// Number of in-flight packets in a sent-packet tree, cached in every node.
func snCount[F any](st SentTree[F]) int64 {
	__xar_m := st
	if __xar_v, ok := __xar_m.(SnNode[F]); ok {
		n := __xar_v.N
		_ = n
		return n
	}
	return 0
}

// Latest send time in a sent-packet tree, cached in every node; never below -1, the empty tree's value.
func snTmax[F any](st SentTree[F]) int64 {
	__xar_m := st
	if __xar_v, ok := __xar_m.(SnNode[F]); ok {
		tm := __xar_v.Tmax
		_ = tm
		return tm
	}
	return -1
}

// Node over two subtrees with its cached height, packet count and latest send time (at least -1). Reads
// each child's cached fields with one match instead of six accessor calls: this is the SentTree hot path.
// local
func snNode[F any](l SentTree[F], p QSent[F], r SentTree[F]) SentTree[F] {
	tp := qsentTime(p)
	__xar_m := l
	if __xar_v, ok := __xar_m.(SnNode[F]); ok {
		hl := __xar_v.H
		_ = hl
		nl := __xar_v.N
		_ = nl
		tl := __xar_v.Tmax
		_ = tl
		t1 := func() any { if (tp > tl) { return tp }; return tl }()
		__xar_m_2 := r
		if __xar_v_2, ok := __xar_m_2.(SnNode[F]); ok {
			hr := __xar_v_2.H
			_ = hr
			nr := __xar_v_2.N
			_ = nr
			tr := __xar_v_2.Tmax
			_ = tr
			return SnNode[F]{L: l, P: p, R: r, H: alWrap((1 + func() any { if (hl > hr) { return hl }; return hr }())), N: alWrap((1 + alWrap((nl + nr)))), Tmax: func() any { if (t1 > tr) { return t1 }; return tr }()}
		}
		return SnNode[F]{L: l, P: p, R: r, H: alWrap((1 + hl)), N: alWrap((1 + nl)), Tmax: t1}
	}
	__xar_m_2 := r
	if __xar_v, ok := __xar_m_2.(SnNode[F]); ok {
		hr := __xar_v.H
		_ = hr
		nr := __xar_v.N
		_ = nr
		tr := __xar_v.Tmax
		_ = tr
		return SnNode[F]{L: l, P: p, R: r, H: alWrap((1 + hr)), N: alWrap((1 + nr)), Tmax: func() any { if (tp > tr) { return tp }; return tr }()}
	}
	return SnNode[F]{L: l, P: p, R: r, H: 1, N: 1, Tmax: func() any { if (tp > -1) { return tp }; return -1 }()}
}

// Node over subtrees whose heights differ by at most 2, rotated back into AVL balance.
// local
func snBalance[F any](l SentTree[F], p QSent[F], r SentTree[F]) SentTree[F] {
	hl := func() any {
		__xar_m := l
		if __xar_v, ok := __xar_m.(SnNode[F]); ok {
			h := __xar_v.H
			_ = h
			return h
		}
		return 0
	}()
	hr := func() any {
		__xar_m := r
		if __xar_v, ok := __xar_m.(SnNode[F]); ok {
			h := __xar_v.H
			_ = h
			return h
		}
		return 0
	}()
	if (hl > alWrap((hr + 1))) {
		__xar_m := l
		if __xar_v, ok := __xar_m.(SnNode[F]); ok {
			ll := __xar_v.L
			_ = ll
			lp := __xar_v.P
			_ = lp
			lr := __xar_v.R
			_ = lr
			if (snHeight(ll) >= snHeight(lr)) {
				return snNode(ll, lp, snNode(lr, p, r))
			} else {
				__xar_m_2 := lr
				if __xar_v_2, ok := __xar_m_2.(SnNode); ok {
					ml := __xar_v_2.L
					_ = ml
					mp := __xar_v_2.P
					_ = mp
					mr := __xar_v_2.R
					_ = mr
					return snNode(snNode(ll, lp, ml), mp, snNode(mr, p, r))
				}
				return snNode(l, p, r)
			}
		}
		return snNode(l, p, r)
	} else if (hr > alWrap((hl + 1))) {
		__xar_m := r
		if __xar_v, ok := __xar_m.(SnNode[F]); ok {
			rl := __xar_v.L
			_ = rl
			rp := __xar_v.P
			_ = rp
			rr := __xar_v.R
			_ = rr
			if (snHeight(rr) >= snHeight(rl)) {
				return snNode(snNode(l, p, rl), rp, rr)
			} else {
				__xar_m_2 := rl
				if __xar_v_2, ok := __xar_m_2.(SnNode); ok {
					ml := __xar_v_2.L
					_ = ml
					mp := __xar_v_2.P
					_ = mp
					mr := __xar_v_2.R
					_ = mr
					return snNode(snNode(l, p, ml), mp, snNode(mr, rp, rr))
				}
				return snNode(l, p, r)
			}
		}
		return snNode(l, p, r)
	} else {
		return snNode(l, p, r)
	}
}

// Insert packet p (replacing an entry with the same packet number).
func snPut[F any](st SentTree[F], p QSent[F]) SentTree[F] {
	__xar_m := st
	if __xar_v, ok := __xar_m.(SnNode[F]); ok {
		l := __xar_v.L
		_ = l
		q := __xar_v.P
		_ = q
		r := __xar_v.R
		_ = r
		if (qsentPn(p) < qsentPn(q)) {
			return snBalance(snPut(l, p), q, r)
		} else if (qsentPn(p) > qsentPn(q)) {
			return snBalance(l, q, snPut(r, p))
		} else {
			return snNode(l, p, r)
		}
	}
	return snNode(SnTip[F]{}, p, SnTip[F]{})
}

// In-flight packet pn, or nil.
func snGet[F any](st SentTree[F], pn int64) *QSent[F] {
	__xar_m := st
	if __xar_v, ok := __xar_m.(SnNode[F]); ok {
		l := __xar_v.L
		_ = l
		q := __xar_v.P
		_ = q
		r := __xar_v.R
		_ = r
		if (pn < qsentPn(q)) {
			return snGet(l, pn)
		} else if (pn > qsentPn(q)) {
			return snGet(r, pn)
		} else {
			return q
		}
	}
	return nil
}

// Oldest (lowest numbered) in-flight packet, or nil when the tree is empty.
func snMin[F any](st SentTree[F]) *QSent[F] {
	__xar_m := st
	if __xar_v, ok := __xar_m.(SnNode[F]); ok {
		l := __xar_v.L
		_ = l
		q := __xar_v.P
		_ = q
		if (snCount(l) == 0) {
			return q
		} else {
			return snMin(l)
		}
	}
	return nil
}

// Tree without its lowest numbered packet.
func snDropMin[F any](st SentTree[F]) SentTree[F] {
	__xar_m := st
	if __xar_v, ok := __xar_m.(SnNode[F]); ok {
		l := __xar_v.L
		_ = l
		q := __xar_v.P
		_ = q
		r := __xar_v.R
		_ = r
		if (snCount(l) == 0) {
			return r
		} else {
			return snBalance(snDropMin(l), q, r)
		}
	}
	return st
}

// Tree without packet pn (unchanged when pn is not in flight).
func snDel[F any](st SentTree[F], pn int64) SentTree[F] {
	__xar_m := st
	if __xar_v, ok := __xar_m.(SnNode[F]); ok {
		l := __xar_v.L
		_ = l
		q := __xar_v.P
		_ = q
		r := __xar_v.R
		_ = r
		if (pn < qsentPn(q)) {
			return snBalance(snDel(l, pn), q, r)
		} else if (pn > qsentPn(q)) {
			return snBalance(l, q, snDel(r, pn))
		} else {
			m := snMin(r)
			if (m == nil) {
				return l
			} else {
				return snBalance(l, m, snDropMin(r))
			}
		}
	}
	return st
}

// Join l, p and r, where every packet of l is numbered below p and every packet of r above it, into one
// AVL tree in O(|height l - height r|) by descending the taller side's inner spine.
// local
func snJoin3[F any](l SentTree[F], p QSent[F], r SentTree[F]) SentTree[F] {
	hl := snHeight(l)
	hr := snHeight(r)
	if (hl > alWrap((hr + 1))) {
		__xar_m := l
		if __xar_v, ok := __xar_m.(SnNode[F]); ok {
			ll := __xar_v.L
			_ = ll
			lp := __xar_v.P
			_ = lp
			lr := __xar_v.R
			_ = lr
			return snBalance(ll, lp, snJoin3(lr, p, r))
		}
		return snNode(l, p, r)
	} else if (hr > alWrap((hl + 1))) {
		__xar_m := r
		if __xar_v, ok := __xar_m.(SnNode[F]); ok {
			rl := __xar_v.L
			_ = rl
			rp := __xar_v.P
			_ = rp
			rr := __xar_v.R
			_ = rr
			return snBalance(snJoin3(l, p, rl), rp, rr)
		}
		return snNode(l, p, r)
	} else {
		return snNode(l, p, r)
	}
}

// Join two trees where every packet of l is numbered below every packet of r (r itself when l is empty, so the
// right boundary of a cut stays O(log n)).
// local
func snJoin2[F any](l SentTree[F], r SentTree[F]) SentTree[F] {
	__xar_m := l
	if _, ok := __xar_m.(SnNode[F]); ok {
		m := snMin(r)
		if (m == nil) {
			return l
		} else {
			return snJoin3(l, m, snDropMin(r))
		}
	}
	return r
}

// Tree without packets numbered in [lo, hi], where every packet of st is numbered in [a, b]: a subtree inside the
// range drops whole, so a range costs O(log n) rebuilds however many packets it removes (st itself when none).
// local
func snCut[F any](st SentTree[F], lo int64, hi int64, a int64, b int64) SentTree[F] {
	__xar_m := st
	if __xar_v, ok := __xar_m.(SnNode[F]); ok {
		l := __xar_v.L
		_ = l
		q := __xar_v.P
		_ = q
		r := __xar_v.R
		_ = r
		k := qsentPn(q)
		lb := func() any { if (k > a) { return alWrap((k - 1)) }; return k }()
		rb := func() any { if (k < b) { return alWrap((k + 1)) }; return k }()
		if ((a >= lo) && (b <= hi)) {
			return SnTip[F]{}
		} else if (k < lo) {
			r2 := snCut(r, lo, hi, rb, b)
			if alEq(r2, r) {
				return st
			} else {
				return snJoin3(l, q, r2)
			}
		} else if (k > hi) {
			l2 := snCut(l, lo, hi, a, lb)
			if alEq(l2, l) {
				return st
			} else {
				return snJoin3(l2, q, r)
			}
		} else {
			return snJoin2(snCut(l, lo, hi, a, lb), snCut(r, lo, hi, rb, b))
		}
	}
	return st
}

// Tree without every packet that any (hi . lo) range of rs acknowledges: exactly the packets acked-packets
// returns for rs, removed one range at a time instead of one O(log n) delete per acknowledged packet.
func snDelAcked[F any](st SentTree[F], rs []struct{ Head int64; Tail int64 }) SentTree[F] {
	if (rs == nil) {
		return st
	} else {
		return snDelAcked(
			snCut(st, alTail(alHead(rs)), alHead(alHead(rs)), -1152921504606846976, 1152921504606846975),
			alTail(rs),
		)
	}
}

// Packets numbered in [lo, hi] in descending packet number order, prepended to acc: O(log n) plus the
// packets returned.
func snRangeDesc[F any](st SentTree[F], lo int64, hi int64, acc []QSent[F]) []QSent[F] {
	__xar_m := st
	if __xar_v, ok := __xar_m.(SnNode[F]); ok {
		l := __xar_v.L
		_ = l
		q := __xar_v.P
		_ = q
		r := __xar_v.R
		_ = r
		k := qsentPn(q)
		acc1 := func() any { if (k > lo) { return snRangeDesc(l, lo, hi, acc) }; return acc }()
		acc2 := func() any { if ((k >= lo) && (k <= hi)) { return alCons(q, acc1) }; return acc1 }()
		if (k < hi) {
			return snRangeDesc(r, lo, hi, acc2)
		} else {
			return acc2
		}
	}
	return acc
}

// Every in-flight packet in descending packet number order, prepended to acc.
func snAll[F any](st SentTree[F], acc []QSent[F]) []QSent[F] {
	__xar_m := st
	if __xar_v, ok := __xar_m.(SnNode[F]); ok {
		l := __xar_v.L
		_ = l
		q := __xar_v.P
		_ = q
		r := __xar_v.R
		_ = r
		return snAll(r, alCons(q, snAll(l, acc)))
	}
	return acc
}

// Time-threshold loss delay: 9/8 of the larger RTT estimate without 61-bit multiply or add wrap, at least 1 ms.
func lossDelay(cc QCong) int64 {
	r := imax(0, imax(qcongSrtt(cc), qcongLatest(cc)))
	return imax(1000000, fxSatAdd(r, alWrap(alDiv(r, 8))))
}

// Probe timeout period for space i, before exponential backoff (saturating 61-bit ns math).
func ptoPeriod(cc QCong, i int64) int64 {
	return fxSatAdd(
		imax(0, qcongSrtt(cc)),
		fxSatAdd(
			imax(fxSatMulPos(4, imax(0, qcongRttvar(cc))), 1000000),
			func() any { if (i == 2) { return 5000000 }; return 0 }(),
		),
	)
}

// Fold an RTT sample into the smoothed estimates (RFC 9002 Section 5.3) without 61-bit multiply wrap.
func rttUpdate(cc QCong, sample int64) QCong {
	s := imax(sample, 1000)
	if (qcongLatest(cc) == 0) {
		return qcongWithLatest(qcongWithRttvar(qcongWithSrtt(cc, s), alWrap(alDiv(s, 2))), s)
	} else {
		srtt := qcongSrtt(cc)
		rv := qcongRttvar(cc)
		diff := func() any { if (srtt >= s) { return alWrap((srtt - s)) }; return alWrap((s - srtt)) }()
		rv34 := alWrap((alWrap((alWrap(alDiv(rv, 4)) * 3)) + alWrap(alDiv(alWrap(((rv & 3) * 3)), 4))))
		var_ := alWrap((rv34 + alWrap(alDiv(diff, 4))))
		sr78 := alWrap((alWrap((alWrap(alDiv(srtt, 8)) * 7)) + alWrap(alDiv(alWrap(((srtt & 7) * 7)), 8))))
		return qcongWithLatest(
			qcongWithRttvar(qcongWithSrtt(cc, alWrap((sr78 + alWrap(alDiv(s, 8))))), var_),
			s,
		)
	}
}

// NewReno growth for one acknowledged packet: slow start below ssthresh, else congestion avoidance.
func ccOnAck[F any](cc QCong, p QSent[F]) QCong {
	sz := imax(0, qsentSize(p))
	cw := imax(1, qcongCwnd(cc))
	bif := qcongWithBif(cc, imax(0, fxSatSub(qcongBif(cc), sz)))
	if (qsentTime(p) <= qcongRecovery(cc)) {
		return bif
	} else if (qcongCwnd(cc) < qcongSsthresh(cc)) {
		return qcongWithCwnd(bif, fxSatAdd(cw, sz))
	} else {
		inc := func() any { if (sz <= alWrap(alDiv(1152921504606846975, 1200))) { return alWrap(alDiv(alWrap((1200 * sz)), cw)) }; return fxSatMulPos(1200, alWrap(alDiv(sz, cw))) }()
		return qcongWithCwnd(bif, fxSatAdd(cw, imax(1, inc)))
	}
}

// NewReno congestion event: halve the window once per recovery period.
func ccOnLoss(cc QCong, sentTime int64, now int64) QCong {
	if (sentTime <= qcongRecovery(cc)) {
		return cc
	} else {
		half := imax(2400, alWrap(alDiv(qcongCwnd(cc), 2)))
		return qcongWithCwnd(qcongWithSsthresh(qcongWithRecovery(cc, now), half), half)
	}
}

// True when every range of rs is non-empty and lies strictly below the range before it, as in every
// decoded ACK frame, so no packet number falls in two ranges.
// local
func rangesDescending(rs []struct{ Head int64; Tail int64 }) bool {
	if (rs == nil) {
		return true
	} else {
		return rangesDescLoop(alTail(rs), alHead(rs))
	}
}

// ranges-descending step: prev is the range before rs.
// local
func rangesDescLoop(rs []struct{ Head int64; Tail int64 }, prev struct{ Head int64; Tail int64 }) bool {
	if (prev.Tail > prev.Head) {
		return nil
	} else if (rs == nil) {
		return true
	} else if (alHead(alHead(rs)) >= prev.Tail) {
		return nil
	} else {
		return rangesDescLoop(alTail(rs), alHead(rs))
	}
}

// In-flight packets of ps (ascending) inside any range of rs, prepended to acc (so in descending order).
// local
func ackedScan[F any](ps []QSent[F], rs []struct{ Head int64; Tail int64 }, acc []QSent[F]) []QSent[F] {
	if (ps == nil) {
		return acc
	} else {
		return ackedScan(
			alTail(ps),
			rs,
			func() any { if alTruthy(inRanges(rs, qsentPn(alHead(ps)))) { return alCons(alHead(ps), acc) }; return acc }(),
		)
	}
}

// In-flight packets of the ascending disjoint ranges rs, each range prepended to acc in descending order.
// local
func ackedRangesLoop[F any](sent SentTree[F], rs []struct{ Head int64; Tail int64 }, acc []QSent[F]) []QSent[F] {
	if (rs == nil) {
		return acc
	} else {
		return ackedRangesLoop(
			sent,
			alTail(rs),
			snRangeDesc(sent, alTail(alHead(rs)), alHead(alHead(rs)), acc),
		)
	}
}

// In-flight packets the ACK ranges cover, in descending packet number order. Decoded ranges are disjoint
// and descending, so each costs one O(log n) range query plus the packets it acknowledges, never a pass
// over every packet in flight; any other range list (built only by local callers) is scanned in full.
func ackedPackets[F any](sent SentTree[F], rs []struct{ Head int64; Tail int64 }) []QSent[F] {
	if alTruthy(rangesDescending(rs)) {
		return ackedRangesLoop(sent, reverse(rs), nil)
	} else {
		return ackedScan(reverse(snAll(sent, nil)), rs, nil)
	}
}

// Packets of ps (in flight, numbered below la, descending) that cross the packet or time threshold, in
// the same order.
func lostPackets[F any](ps []QSent[F], la int64, cutoff int64, acc []QSent[F]) []QSent[F] {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return lostPackets(
			alTail(ps),
			la,
			cutoff,
			func() any { if ((alWrap((la - qsentPn(p))) >= 3) || (qsentTime(p) <= cutoff)) { return alCons(p, acc) }; return acc }(),
		)
	}
}

// Earliest non-negative deadline of ps (send time plus delay, saturating), else best.
func lossDeadlineLoop[F any](ps []QSent[F], delay int64, best int64) int64 {
	if (ps == nil) {
		return best
	} else {
		dl := fxSatAdd(qsentTime(alHead(ps)), imax(0, delay))
		return lossDeadlineLoop(
			alTail(ps),
			delay,
			func() any { if ((dl >= 0) && ((best < 0) || (dl < best))) { return dl }; return best }(),
		)
	}
}

// Minimum of two deadlines where -1 means none.
func dlMin(a int64, b int64) int64 {
	if (a < 0) {
		return b
	} else if (b < 0) {
		return a
	} else if (a < b) {
		return a
	} else {
		return b
	}
}

// True for unidirectional stream ids.
func uniSid(sid int64) bool {
	return ((sid & 2) == 2)
}

// True when a stream has bytes or a FIN waiting to be sent.
func streamSendable(st QStream) bool {
	return ((!alTruthy(qstreamTxReset(st))) &&
		((qstreamTxUnsent(st) > 0) || (alTruthy(qstreamTxFin(st)) && (!alTruthy(qstreamTxFinSent(st))))))
}

// True once every queued byte and the FIN have been sent (RFC 9000 Section 3.1 "Data Sent" or later).
func streamTxDone(st QStream) bool {
	return (alTruthy(qstreamTxFinSent(st)) && (qstreamTxUnsent(st) == 0))
}

// Remove sid from a pending accept queue, so a collected stream never stays queued and the queue
// stays bounded by the live stream map (itself bounded by MAX_STREAMS).
func dropSid(xs []int64, sid int64, acc []int64) []int64 {
	if (xs == nil) {
		return reverse(acc)
	} else if (alHead(xs) == sid) {
		return dropSid(alTail(xs), sid, acc)
	} else {
		return dropSid(alTail(xs), sid, alCons(alHead(xs), acc))
	}
}

// Most PATH_RESPONSE frames queued at once; further PATH_CHALLENGEs are dropped until one is sent.
func maxPathResps() int64 {
	return 8
}

// Sum of the packet numbers of ps.
func pnSum[F any](ps []QSent[F], acc int64) int64 {
	if (ps == nil) {
		return acc
	} else {
		return pnSum(alTail(ps), alWrap((acc + qsentPn(alHead(ps)))))
	}
}

// Largest protected packet the send path builds (padded Initial with a 20-byte DCID), used to keep
// the anti-amplification check conservative.
func maxPkt() int64 {
	return 1300
}

// Absolute deadline tmo milliseconds after now (saturates at 2^60 - 1 instead of wrapping).
func deadlineAfter(now int64, tmo int64) int64 {
	return fxSatAdd(now, fxSatMulPos(imax(0, tmo), 1000000))
}

// Most concurrently live server connections per listener.
func maxServerConns() int64 {
	return 512
}

// Destination connection ID of a datagram's first packet, or "".
func dgramDcid(d string) string {
	if (alLen(d) < 9) {
		return ""
	} else if ((alAt(d, 0) & 128) == 0) {
		return alSub(d, 1, 9)
	} else if (alWrap((6 + alAt(d, 5))) > alLen(d)) {
		return ""
	} else {
		return alSub(d, 6, alWrap((6 + alAt(d, 5))))
	}
}

// Unique tag for correlating one call with its reply.
// !caps: !io
func callTag() int64 {
	return sysTimeNs()
}

// Minimal encoded size of v in bytes (1, 2, 4 or 8).
func vlqLen(v int64) int64 {
	if (v < 64) {
		return 1
	} else if (v < 16384) {
		return 2
	} else if (v < 1073741824) {
		return 4
	} else {
		return 8
	}
}

// Decode a minimally encoded varint at off as (value . next-offset), or nil.
func vlqDecodeMin(s string, off int64) *struct{ Head int64; Tail int64 } {
	if (alTruthy(vlqOk(s, off, alLen(s))) && (vlqSizeAt(s, off) == vlqLen(vlqAt(s, off)))) {
		return alCons(vlqAt(s, off), alWrap((off + vlqSizeAt(s, off))))
	} else {
		panic("non-exhaustive")
	}
}

// Bytes needed to encode pn so the peer can recover it given our largest acknowledged packet.
func pnEncodeLen(pn int64, largestAcked int64) int64 {
	num := func() any { if (largestAcked < 0) { return fxSatAdd(imax(0, pn), 1) }; return imax(0, fxSatSub(pn, largestAcked)) }()
	if (num < 128) {
		return 1
	} else if (num < 32768) {
		return 2
	} else if (num < 8388608) {
		return 3
	} else {
		return 4
	}
}

// Recover a full packet number from its truncated nbits encoding (RFC 9000 Appendix A.3).
func pnDecode(largest int64, truncated int64, nbits int64) int64 {
	expected := func() any {
		if (largest < 0) {
			return 0
		} else if (largest >= vlqCeiling()) {
			return vlqCeiling()
		} else {
			return alWrap((largest + 1))
		}
	}()
	win := alWrap(alShl(1, imax(1, imin(32, nbits))))
	hwin := alShr(win, 1)
	mask := alWrap((win - 1))
	cand := (alWrap((expected - (expected & mask))) | (truncated & mask))
	if ((cand <= alWrap((expected - hwin))) && (cand < alWrap((vlqCeiling() - win)))) {
		return alWrap((cand + win))
	} else if ((alWrap((cand - hwin)) > expected) && (cand >= win)) {
		return alWrap((cand - win))
	} else {
		return cand
	}
}

// Record pn in the received ranges (keeping the 32 most recent) and raise the replay floor past evicted ranges.
func pnWindowAdd(rs []struct{ Head int64; Tail int64 }, floor int64, pn int64) struct{ Head []struct{ Head int64; Tail int64 }; Tail int64 } {
	all := rangesAddLoop(rs, pn, nil)
	gone := dropRanges(all, 32)
	return struct{ Head []struct{ Head int64; Tail int64 }; Tail int64 }{Head: takeRanges(all, 32, nil), Tail: func() any { if (gone == nil) { return floor }; return imax(floor, alWrap((alHead(alHead(gone)) + 1))) }()}
}

// True when pn was already received or lies below the replay floor.
func pnWindowDup(rs []struct{ Head int64; Tail int64 }, floor int64, pn int64) bool {
	return ((pn < floor) || alTruthy(rangesHas(rs, pn)))
}

// Parsed raw QUIC header fields before wrapping in QHdr.
type HdrRaw struct {
	Long bool
	Ptype int64
	Dcid string
	Scid string
	Token string
	Pnoff int64
	End int64
}

func makeHdrraw(long bool, ptype int64, dcid string, scid string, token string, pnoff int64, end int64) HdrRaw {
	return HdrRaw{Long: long, Ptype: ptype, Dcid: dcid, Scid: scid, Token: token, Pnoff: pnoff, End: end}
}

// Parse the invariant and version 1 header fields of the first packet in s.
func parseHdrRaw(s string, shortDcidLen int64) *HdrRaw {
	n := alLen(s)
	if (n < 1) {
		return nil
	} else if ((alAt(s, 0) & 64) == 0) {
		return nil
	} else if ((alAt(s, 0) & 128) == 0) {
		if ((shortDcidLen < 0) || (shortDcidLen > 20) || (n < alWrap((1 + shortDcidLen)))) {
			return nil
		} else {
			return makeHdrraw(
				nil,
				3,
				alSub(s, 1, alWrap((1 + shortDcidLen))),
				"",
				"",
				alWrap((1 + shortDcidLen)),
				n,
			)
		}
	} else if ((n < 7) || (!(rd32(s, 1) == 1))) {
		return nil
	} else {
		ptype := (alShr(alAt(s, 0), 4) & 3)
		dl := alAt(s, 5)
		p1 := alWrap((6 + dl))
		if ((dl > 20) || (p1 >= n) || (ptype == 3)) {
			return nil
		} else {
			sl := alAt(s, p1)
			p2 := alWrap((alWrap((p1 + 1)) + sl))
			if ((sl > 20) || (p2 > n)) {
				return nil
			} else {
				tk := func() any { if (ptype == 0) { return decLenbytes(s, p2, n) }; return alCons("", p2) }()
				if ((tk == nil) || (!(alTruthy(vlqOk(s, alTail(tk), n))))) {
					return nil
				} else {
					plen := vlqAt(s, alTail(tk))
					pnoff := alWrap((alTail(tk) + vlqSizeAt(s, alTail(tk))))
					if ((plen < 0) || (plen > alWrap((n - pnoff)))) {
						return nil
					} else {
						return makeHdrraw(
							true,
							ptype,
							alSub(s, 6, p1),
							alSub(s, alWrap((p1 + 1)), p2),
							alHead(tk),
							pnoff,
							alWrap((pnoff + plen)),
						)
					}
				}
			}
		}
	}
}

// Keys of map m whose value equals target.
func mapKeysFor[V any](m map[string]V, ks []string, target V, acc []string) []string {
	if (ks == nil) {
		return acc
	} else if alEqual(m[alHead(ks)], target) {
		return mapKeysFor(m, alTail(ks), target, alCons(alHead(ks), acc))
	} else {
		return mapKeysFor(m, alTail(ks), target, acc)
	}
}

// Remove all entries equal to target from xs, preserving order.
func listDropEq[V any](xs []V, target V, acc []V) []V {
	if (xs == nil) {
		return reverse(acc)
	} else if alEqual(alHead(xs), target) {
		return listDropEq(alTail(xs), target, acc)
	} else {
		return listDropEq(alTail(xs), target, alCons(alHead(xs), acc))
	}
}

// Delete every key in ks from map m.
func mapDelKeys[V any](m map[string]V, ks []string) map[string]V {
	if (ks == nil) {
		return m
	} else {
		return mapDelKeys(
			func() any { if alHas(m, alHead(ks)) { return alDel(m, alHead(ks)) }; return m }(),
			alTail(ks),
		)
	}
}

// Associate every key in ks with val in map m.
func mapPutVal[V any](m map[string]V, ks []string, val V) map[string]V {
	if (ks == nil) {
		return m
	} else {
		return mapPutVal(alPut(m, alHead(ks), val), alTail(ks), val)
	}
}

// Decode an ACK frame body into ((delay . ranges) . next-offset), or nil.
func decAckRaw(s string, p int64, end int64, ecn bool) *struct{ Head struct{ Head int64; Tail []struct{ Head int64; Tail int64 } }; Tail int64 } {
	r := vlqs(s, p, end, 4, nil)
	if (r == nil) {
		return nil
	} else {
		vs := alHead(r)
		largest := nth(0, vs)
		delay := nth(1, vs)
		cnt := nth(2, vs)
		first := nth(3, vs)
		if ((first > largest) || (cnt > 256)) {
			return nil
		} else {
			rr := decAckRanges(s, alTail(r), end, cnt, alWrap((largest - first)), nil)
			if (rr == nil) {
				return nil
			} else {
				after := func() any { if alTruthy(ecn) { return vlqs(s, alTail(rr), end, 3, nil) }; return alCons(nil, alTail(rr)) }()
				if (after == nil) {
					return nil
				} else {
					return alCons(alCons(delay, alCons(alCons(largest, alWrap((largest - first))), alHead(rr))), alTail(after))
				}
			}
		}
	}
}

// Decode a STREAM frame body into (((sid . off) . (data . fin)) . next-offset), or nil.
func decStreamRaw(s string, p int64, end int64, ft int64) *struct{ Head struct{ Head struct{ Head int64; Tail int64 }; Tail struct{ Head string; Tail bool } }; Tail int64 } {
	if (!(alTruthy(vlqOk(s, p, end)))) {
		return nil
	} else {
		sid := vlqAt(s, p)
		p1 := alWrap((p + vlqSizeAt(s, p)))
		hasOff := ((ft & 4) == 4)
		hasLen := ((ft & 2) == 2)
		if (alTruthy(hasOff) && (!(alTruthy(vlqOk(s, p1, end))))) {
			return nil
		} else {
			off := func() any { if alTruthy(hasOff) { return vlqAt(s, p1) }; return 0 }()
			p2 := func() any { if alTruthy(hasOff) { return alWrap((p1 + vlqSizeAt(s, p1))) }; return p1 }()
			if (alTruthy(hasLen) && (!(alTruthy(vlqOk(s, p2, end))))) {
				return nil
			} else {
				n := func() any { if alTruthy(hasLen) { return vlqAt(s, p2) }; return alWrap((end - p2)) }()
				p3 := func() any { if alTruthy(hasLen) { return alWrap((p2 + vlqSizeAt(s, p2))) }; return p2 }()
				if ((n < 0) || (n > alWrap((end - p3))) || (off > alWrap((vlqCeiling() - n)))) {
					return nil
				} else {
					return alCons(alCons(alCons(sid, off), alCons(alSub(s, p3, alWrap((p3 + n))), ((ft & 1) == 1))), alWrap((p3 + n)))
				}
			}
		}
	}
}

// Decode a CONNECTION_CLOSE body into (((code . ftype) . reason) . next-offset), or nil.
func decCloseRaw(s string, p int64, end int64, app bool) *struct{ Head struct{ Head struct{ Head int64; Tail int64 }; Tail string }; Tail int64 } {
	r := vlqs(s, p, end, func() any { if alTruthy(app) { return 1 }; return 2 }(), nil)
	if (r == nil) {
		return nil
	} else {
		rs := decLenbytes(s, alTail(r), end)
		if (rs == nil) {
			return nil
		} else {
			return alCons(alCons(alCons(nth(0, alHead(r)), func() any { if alTruthy(app) { return 0 }; return nth(1, alHead(r)) }()), alHead(rs)), alTail(rs))
		}
	}
}

// Decode a NEW_CONNECTION_ID (0x18) frame body into ((seq . retire) . ((cid . token) . next)), or nil.
// Enforces RFC 9000 Section 19.15: seq >= 1, 0 <= retire_prior_to <= seq, 1 <= cid_len <= 20, 16-byte token.
func decNewCidRaw(s string, p int64, end int64) *struct{ Head struct{ Head int64; Tail int64 }; Tail struct{ Head struct{ Head string; Tail string }; Tail int64 } } {
	r := vlqs(s, p, end, 2, nil)
	if ((r == nil) || (alTail(r) >= end)) {
		return nil
	} else {
		seq := nth(0, alHead(r))
		ret := nth(1, alHead(r))
		q := alTail(r)
		cl := alAt(s, q)
		c0 := alWrap((q + 1))
		c1 := alWrap((c0 + cl))
		nxt := alWrap((c1 + 16))
		if ((seq < 1) || (ret < 0) || (ret > seq) || (cl < 1) || (cl > 20) || (nxt > end)) {
			return nil
		} else {
			return alCons(alCons(seq, ret), alCons(alCons(alSub(s, c0, c1), alSub(s, c1, nxt)), nxt))
		}
	}
}

// Sum (buffered-bytes chunk-count contiguous-offset) over streams in map m.
func streamTotalsMap(m map[int64]QStream, ks []int64, b int64, n int64, off int64) []int64 {
	if (ks == nil) {
		return []any{b, n, off}
	} else {
		st := m[alHead(ks)]
		ch := qstreamRxChunks(st)
		return streamTotalsMap(
			m,
			alTail(ks),
			alWrap((b + ckBytes(ch))),
			alWrap((n + ckCount(ch))),
			alWrap((off + qstreamRxOff(st))),
		)
	}
}

// Receive limit consumed + w, capped at the varint ceiling 2^60-1 instead of wrapping past it.
func windowEnd(consumed int64, w int64) int64 {
	c := imax(0, consumed)
	win := imax(0, w)
	if (win > alWrap((vlqCeiling() - c))) {
		return vlqCeiling()
	} else {
		return alWrap((c + win))
	}
}

// Encode standard RFC 9000 Section 18 transport parameters (active_connection_id_limit = 4, optional 0x0c).
func encodeTpRaw(client bool, odcid string, scid string, idleMs int64, maxData int64, msd int64, ms int64, noMig bool) string {
	return alCat(func() any { if alTruthy(client) { return "" }; return tpBytes(0, odcid) }(), tpInt(1, idleMs), tpInt(3, 1452), tpInt(4, maxData), tpInt(5, msd), tpInt(6, msd), tpInt(7, msd), tpInt(8, ms), tpInt(9, ms), tpInt(10, 3), tpInt(11, 25), func() any { if alTruthy(noMig) { return tpBytes(12, "") }; return "" }(), tpInt(14, 4), tpBytes(15, scid))
}

// Result of validating and reassembling one STREAM frame against a stream and flow state (err < 0 = ok).
type StreamRxRes struct {
	Err int64
	Msg string
	St QStream
	Fl QFlow
}

func makeStreamrxres(err int64, msg string, st QStream, fl QFlow) StreamRxRes {
	return StreamRxRes{Err: err, Msg: msg, St: st, Fl: fl}
}

// Apply one STREAM frame to an existing stream with flow-control, final-size and reassembly checks.
func streamRxStep(st QStream, fl QFlow, off int64, d string, fin bool) StreamRxRes {
	sid := qstreamId(st)
	rxfin := qstreamRxFin(st)
	high := qstreamRxHigh(st)
	end := func() any { if ((off < 0) || (off > alWrap((qstreamRxMax(st) - alLen(d))))) { return -1 }; return alWrap((off + alLen(d))) }()
	if (off < 0) {
		return makeStreamrxres(7, "negative STREAM offset", st, fl)
	} else if ((qstreamRxReset(st) >= 0) && (off > alWrap((rxfin - alLen(d))))) {
		return makeStreamrxres(6, "data beyond reset final size", st, fl)
	} else if ((qstreamRxReset(st) >= 0) && alTruthy(fin) && (!(alWrap((off + alLen(d))) == rxfin))) {
		return makeStreamrxres(6, "final size changed after reset", st, fl)
	} else if (qstreamRxReset(st) >= 0) {
		return makeStreamrxres(-1, "", st, fl)
	} else if (end < 0) {
		return makeStreamrxres(3, "stream flow control exceeded", st, fl)
	} else if ((rxfin >= 0) && (end > rxfin)) {
		return makeStreamrxres(6, "data beyond final size", st, fl)
	} else if (alTruthy(fin) && (rxfin >= 0) && (!(end == rxfin))) {
		return makeStreamrxres(6, "final size changed", st, fl)
	} else if (alTruthy(fin) && (end < high)) {
		return makeStreamrxres(6, "final size below received data", st, fl)
	} else {
		delta := imax(0, alWrap((end - high)))
		if (delta > alWrap((qflowRxMaxData(fl) - qflowRxData(fl)))) {
			return makeStreamrxres(3, "connection flow control exceeded", st, fl)
		} else {
			rxo := qstreamRxOff(st)
			ch := qstreamRxChunks(st)
			dlen := alLen(d)
			if ((off == rxo) &&
				alTruthy(func() any {
					__xar_m := ch
					if _, ok := __xar_m.(CkTip); ok {
						return true
					}
					return nil
				}())) {
				st2 := makeQstream(
					sid,
					qstreamTxHead(st),
					qstreamTxPos(st),
					qstreamTxQ(st),
					qstreamTxRq(st),
					qstreamTxUnsent(st),
					qstreamTxOff(st),
					qstreamTxFin(st),
					qstreamTxFinSent(st),
					qstreamTxMax(st),
					qstreamTxReset(st),
					ch,
					end,
					func() any { if (dlen > 0) { return alCons(d, qstreamRxReady(st)) }; return qstreamRxReady(st) }(),
					alWrap((qstreamRxReadyLen(st) + dlen)),
					func() any { if alTruthy(fin) { return end }; return rxfin }(),
					imax(high, end),
					qstreamRxMax(st),
					qstreamRxRead(st),
					qstreamRxReset(st),
					qstreamFinDelivered(st),
				)
				return makeStreamrxres(
					-1,
					"",
					st2,
					func() any { if (delta == 0) { return fl }; return qflowWithRxData(fl, alWrap((qflowRxData(fl) + delta))) }(),
				)
			} else {
				ins := reasmInsert(ch, rxo, off, d, streamChunkCap())
				if (!alTruthy(rxinsOk(ins))) {
					return makeStreamrxres(10, "too many out-of-order stream fragments", st, fl)
				} else {
					new_2 := rxinsData(ins)
					st2 := makeQstream(
						sid,
						qstreamTxHead(st),
						qstreamTxPos(st),
						qstreamTxQ(st),
						qstreamTxRq(st),
						qstreamTxUnsent(st),
						qstreamTxOff(st),
						qstreamTxFin(st),
						qstreamTxFinSent(st),
						qstreamTxMax(st),
						qstreamTxReset(st),
						rxinsChunks(ins),
						rxinsOff(ins),
						revOnto(new_2, qstreamRxReady(st)),
						alWrap((qstreamRxReadyLen(st) + chunksLen(new_2, 0))),
						func() any { if alTruthy(fin) { return end }; return rxfin }(),
						imax(high, end),
						qstreamRxMax(st),
						qstreamRxRead(st),
						qstreamRxReset(st),
						qstreamFinDelivered(st),
					)
					return makeStreamrxres(-1, "", st2, qflowWithRxData(fl, alWrap((qflowRxData(fl) + delta))))
				}
			}
		}
	}
}

// Result of validating a peer RESET_STREAM against an existing stream (err < 0 = ok, credit = bytes to return).
type StreamResetRes struct {
	Err int64
	Msg string
	St QStream
	Fl QFlow
	Credit int64
}

func makeStreamresetres(err int64, msg string, st QStream, fl QFlow, credit int64) StreamResetRes {
	return StreamResetRes{Err: err, Msg: msg, St: st, Fl: fl, Credit: credit}
}

// Validate and apply a peer RESET_STREAM to an existing stream, returning updated state and credit delta.
func streamResetStep(st QStream, fl QFlow, code int64, final int64) StreamResetRes {
	delta := imax(0, alWrap((final - qstreamRxHigh(st))))
	if (qstreamRxReset(st) >= 0) {
		if (final == qstreamRxFin(st)) {
			return makeStreamresetres(-1, "", st, fl, -1)
		} else {
			return makeStreamresetres(6, "reset final size changed", st, fl, 0)
		}
	} else if (final < qstreamRxHigh(st)) {
		return makeStreamresetres(6, "reset final size below received data", st, fl, 0)
	} else if ((qstreamRxFin(st) >= 0) && (!(final == qstreamRxFin(st)))) {
		return makeStreamresetres(6, "reset final size changed", st, fl, 0)
	} else if (final > qstreamRxMax(st)) {
		return makeStreamresetres(3, "reset final size exceeds stream flow control", st, fl, 0)
	} else if (delta > alWrap((qflowRxMaxData(fl) - qflowRxData(fl)))) {
		return makeStreamresetres(3, "reset final size exceeds connection flow control", st, fl, 0)
	} else {
		st2 := qstreamWithRxChunks(
			qstreamWithRxReadyLen(
				qstreamWithRxReady(qstreamWithRxFin(qstreamWithRxReset(st, code), final), nil),
				0,
			),
			CkTip{},
		)
		return makeStreamresetres(
			-1,
			"",
			st2,
			qflowWithRxData(fl, alWrap((qflowRxData(fl) + delta))),
			imax(0, alWrap((final - qstreamRxRead(st)))),
		)
	}
}

// Count a closed peer stream and compute any MAX_STREAMS update as (updated-flow . new-limit-or-0),
// clamping at max-stream-count without 61-bit overflow.
func flowCreditStreams(fl QFlow, w int64, uni bool) struct{ Head QFlow; Tail int64 } {
	closed := alWrap((1 + func() any { if alTruthy(uni) { return qflowPeerUniClosed(fl) }; return qflowPeerBidiClosed(fl) }()))
	lim := func() any { if alTruthy(uni) { return qflowOurMaxUni(fl) }; return qflowOurMaxBidi(fl) }()
	fl1 := func() any { if alTruthy(uni) { return qflowWithPeerUniClosed(fl, closed) }; return qflowWithPeerBidiClosed(fl, closed) }()
	if (alWrap((lim - closed)) >= imax(1, alWrap(alDiv(w, 2)))) {
		return struct{ Head QFlow; Tail int64 }{Head: fl1, Tail: 0}
	} else {
		cap_2 := maxStreamCount()
		wpos := imax(0, w)
		nl := func() any { if ((closed >= cap_2) || (wpos > alWrap((cap_2 - closed)))) { return cap_2 }; return alWrap((closed + wpos)) }()
		if (nl <= lim) {
			return struct{ Head QFlow; Tail int64 }{Head: fl1, Tail: 0}
		} else {
			return struct{ Head QFlow; Tail int64 }{Head: func() any { if alTruthy(uni) { return qflowWithOurMaxUni(fl1, nl) }; return qflowWithOurMaxBidi(fl1, nl) }(), Tail: nl}
		}
	}
}

// Open the next local stream in fl if within peer limits and max-stream-count, returning (updated-flow . new-stream) or nil.
func flowOpenStream(fl QFlow, client bool, bidi bool, rxMax int64) *struct{ Head QFlow; Tail QStream } {
	n := func() any { if alTruthy(bidi) { return qflowNextBidi(fl) }; return qflowNextUni(fl) }()
	lim := func() any { if alTruthy(bidi) { return qflowPeerMaxBidi(fl) }; return qflowPeerMaxUni(fl) }()
	if ((n < 0) || (n >= lim) || (n >= maxStreamCount())) {
		return nil
	} else {
		sid := alWrap((alWrap((n * 4)) + alWrap((func() any { if alTruthy(client) { return 0 }; return 1 }() + func() any { if alTruthy(bidi) { return 0 }; return 2 }()))))
		return alCons(func() any { if alTruthy(bidi) { return qflowWithNextBidi(fl, alWrap((n + 1))) }; return qflowWithNextUni(fl, alWrap((n + 1))) }(), newStream(
			sid,
			func() any { if alTruthy(bidi) { return qflowPeerSdBr(fl) }; return qflowPeerSdUni(fl) }(),
			func() any { if alTruthy(bidi) { return rxMax }; return 0 }(),
		))
	}
}

// Result of advancing stream and connection receive windows after consuming n bytes (0 = no update).
type CreditRes struct {
	St QStream
	Fl QFlow
	Smax int64
	Cmax int64
}

func makeCreditres(st QStream, fl QFlow, smax int64, cmax int64) CreditRes {
	return CreditRes{St: st, Fl: fl, Smax: smax, Cmax: cmax}
}

// Advance stream and connection receive windows after consuming n bytes, returning updated state and new limits.
func flowConsumeCredit(st QStream, fl QFlow, w int64, cw int64, n int64) CreditRes {
	dn := imax(0, n)
	read := fxSatAdd(imax(0, qstreamRxRead(st)), dn)
	smax := windowEnd(read, w)
	bump := ((qstreamRxFin(st) < 0) &&
		(fxSatSub(qstreamRxMax(st), read) < imax(1, alWrap(alDiv(imax(0, w), 2)))) &&
		(smax > qstreamRxMax(st)))
	st2 := qstreamWithRxMax(
		qstreamWithRxRead(st, read),
		func() any { if alTruthy(bump) { return smax }; return qstreamRxMax(st) }(),
	)
	tot := fxSatAdd(imax(0, qflowRxRead(fl)), dn)
	cmax := windowEnd(tot, cw)
	cbump := ((fxSatSub(qflowRxMaxData(fl), tot) < imax(1, alWrap(alDiv(imax(0, cw), 2)))) &&
		(cmax > qflowRxMaxData(fl)))
	fl2 := qflowWithRxMaxData(
		qflowWithRxRead(fl, tot),
		func() any { if alTruthy(cbump) { return cmax }; return qflowRxMaxData(fl) }(),
	)
	return makeCreditres(
		st2,
		fl2,
		func() any { if alTruthy(bump) { return smax }; return 0 }(),
		func() any { if alTruthy(cbump) { return cmax }; return 0 }(),
	)
}

