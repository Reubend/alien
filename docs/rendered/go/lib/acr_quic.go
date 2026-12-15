// [Alien pure view (go) | 218 fns, 16 structs | 73 effectful]
// effects: spawn=6
package acr_quic

// Alien semantics helpers used below
type AlSym string

type AlPid[M any] any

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
func alIsPair(x any) bool { _, ok := x.(AlPair); return ok }
func alList(xs ...any) []any { return xs }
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alAssert(ok bool, kind string) { if !ok { panic(kind + " contract failed") } }
func alRecvTimeout(ms int64) any { _ = ms; return nil }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }

// module acr_quic

// export: quicconfig, quicidentity, quicconn, quiclistener, quicstats, qkeys, qhdr, qpacket, qframe, fpadding, fping, fack, fresetstream, fstopsending, fcrypto, fnewtoken, fstream, fmaxdata, fmaxstreamdata, fmaxstreams, fblocked, fnewconnid, fretireconnid, fpathchallenge, fpathresponse, fconnclose, fhandshakedone, qmsg, qreply, qrbool, qrint, qrdata, qrconn, qrinfo, qrpair, qrrpc, make-quicconfig, quicconfig-alpn, quicconfig-drop-every, quicconfig-pub, quicconfig-max-dgram, quicidentity-seed, quicidentity-pub, make-qkeys, qkeys-key, qkeys-iv, qkeys-hp, qhdr-long, qhdr-ptype, qhdr-dcid, qhdr-scid, qhdr-token, qhdr-pnoff, qhdr-end, qpacket-pn, qpacket-payload, make-quicconn, quicconn-pid, quicconn-client, quiclistener-port, quicstats-state, quicstats-cwnd, quicstats-ssthresh, quicstats-bif, quicstats-sent, quicstats-recv, quicstats-lost, quicstats-retx, quicstats-dropped, quicstats-srtt-us, quicstats-peer-code, quicstats-local-code, quicstats-streams, quicstats-dcid, quic-hex, quic-unhex, quic-vlq-len, quic-vlq-encode, quic-vlq-decode, quic-vlq-decode-min, quic-pn-encode-len, quic-pn-decode, quic-encode-frame, quic-encode-frames, quic-decode-frames, quic-parse-header, quic-unprotect, quic-protect-long, quic-protect-short, quic-initial-secrets, quic-derive-keys, quic-derive-aes128-keys, quic-derive-keys-for, quic-new-identity, quic-server-config, quic-client-config, quic-config-with-drop, quic-config-with-windows, quic-config-with-max-datagram, quic-listen, quic-listen-cipher, quic-listen-no-mig, quic-listener-port, quic-listener-conns, quic-accept, quic-accept-async, quic-listener-close, quic-pn-window-add, quic-pn-window-dup, quic-debug-frames, quic-debug-dgrams, quic-debug-acks, quic-debug-mig, quic-debug-ku, quic-debug-abort, quic-connect, quic-connect-cipher, quic-migrate, quic-open-stream, quic-stream-send, quic-stream-send-async, quic-open-send, quic-stream-rpc, quic-set-goaway, quic-stream-recv, quic-stream-reset, quic-stream-abort, quic-accept-stream, quic-accept-stream-async, quic-accept-stream-data-async, quic-close, quic-stats, quic-key-update, quic-key-phase, quic-gso-stats

// import acr_net

// import acr_tls as tls

// import acr_quic_wire

// import acr_quic_crypto as qc

// import acr_quic_cc as qcc

// import acr_quic_tx as qtx

// 1. Wire re-exports: hex, RFC 9000 Section 16 varints & Section 17.1 packet numbers
// Lowercase hex encoding of a byte string, used by tests and diagnostics.
func quicHex(s string) string {
	return hexLoop(s, alWrap((alLen(s) - 1)), nil)
}

// Decode a hex string to bytes, or nil for odd length or invalid digits.
func quicUnhex(s string) *string {
	return unhex(s)
}

// Minimal encoded size of v in bytes (1, 2, 4 or 8).
func quicVlqLen(v int64) int64 {
	return vlqLen(v)
}

// Minimal varint encoding of v, or nil when v is negative or above the fixnum ceiling.
func quicVlqEncode(v int64) *string {
	return vlqEncode(v)
}

// Decode a varint at off as (value . next-offset), or nil when truncated or overflowing.
func quicVlqDecode(s string, off int64) *struct{ Head int64; Tail int64 } {
	return vlqDecode(s, off)
}

// Like quic-vlq-decode but also rejects non-minimal encodings (required for frame types).
func quicVlqDecodeMin(s string, off int64) *struct{ Head int64; Tail int64 } {
	return vlqDecodeMin(s, off)
}

// Bytes needed to encode pn so the peer can recover it given our largest acknowledged packet.
func quicPnEncodeLen(pn int64, largestAcked int64) int64 {
	return pnEncodeLen(pn, largestAcked)
}

// Recover a full packet number from its truncated nbits encoding (RFC 9000 Appendix A.3).
func quicPnDecode(largest int64, truncated int64, nbits int64) int64 {
	return pnDecode(largest, truncated, nbits)
}

// QUIC frames; FAck ranges are descending (largest . smallest) pairs, FBlocked kind is the
// wire type 0x14..0x17 (DATA_BLOCKED, STREAM_DATA_BLOCKED, STREAMS_BLOCKED bidi/uni).
type QFrame interface {
	isQFrame()
}

type FPadding struct {
	N int64
}

func (FPadding) isQFrame() {}

type FPing struct{}

func (FPing) isQFrame() {}

type FAck struct {
	Delay int64
	Ranges []struct{ Head int64; Tail int64 }
}

func (FAck) isQFrame() {}

type FResetStream struct {
	Sid int64
	Code int64
	Final int64
}

func (FResetStream) isQFrame() {}

type FStopSending struct {
	Sid int64
	Code int64
}

func (FStopSending) isQFrame() {}

type FCrypto struct {
	Off int64
	Data string
}

func (FCrypto) isQFrame() {}

type FNewToken struct {
	Token string
}

func (FNewToken) isQFrame() {}

type FStream struct {
	Sid int64
	Off int64
	Data string
	Fin bool
}

func (FStream) isQFrame() {}

type FMaxData struct {
	Limit int64
}

func (FMaxData) isQFrame() {}

type FMaxStreamData struct {
	Sid int64
	Limit int64
}

func (FMaxStreamData) isQFrame() {}

type FMaxStreams struct {
	Bidi bool
	Limit int64
}

func (FMaxStreams) isQFrame() {}

type FBlocked struct {
	Kind int64
	Sid int64
	Limit int64
}

func (FBlocked) isQFrame() {}

type FNewConnId struct {
	Seq int64
	Retire int64
	Cid string
	Token string
}

func (FNewConnId) isQFrame() {}

type FRetireConnId struct {
	Seq int64
}

func (FRetireConnId) isQFrame() {}

type FPathChallenge struct {
	Data string
}

func (FPathChallenge) isQFrame() {}

type FPathResponse struct {
	Data string
}

func (FPathResponse) isQFrame() {}

type FConnClose struct {
	App bool
	Code int64
	Ftype int64
	Reason string
}

func (FConnClose) isQFrame() {}

type FHandshakeDone struct{}

func (FHandshakeDone) isQFrame() {}

// STREAM frame header (type with OFF/LEN/FIN bits, stream id, optional offset, explicit length).
// local
func streamHdr(sid int64, off int64, n int64, fin bool) string {
	return alCat(b1((10 | (func() any { if (off > 0) { return 4 }; return 0 }() | func() any { if alTruthy(fin) { return 1 }; return 0 }()))), vlq(sid), func() any { if (off > 0) { return vlq(off) }; return "" }(), vlq(n))
}

// Wire encoding of one frame; STREAM frames always carry an explicit length.
func quicEncodeFrame(f QFrame) string {
	__xar_m := f
	if __xar_v, ok := __xar_m.(FPadding); ok {
		n := __xar_v.N
		_ = n
		return zeros(n)
	}
	if _, ok := __xar_m.(FPing); ok {
		return b1(1)
	}
	if __xar_v, ok := __xar_m.(FAck); ok {
		delay := __xar_v.Delay
		_ = delay
		rs := __xar_v.Ranges
		_ = rs
		return encAck(delay, rs)
	}
	if __xar_v, ok := __xar_m.(FResetStream); ok {
		sid := __xar_v.Sid
		_ = sid
		code := __xar_v.Code
		_ = code
		fin := __xar_v.Final
		_ = fin
		return alCat(b1(4), vlq(sid), vlq(code), vlq(fin))
	}
	if __xar_v, ok := __xar_m.(FStopSending); ok {
		sid := __xar_v.Sid
		_ = sid
		code := __xar_v.Code
		_ = code
		return alCat(b1(5), vlq(sid), vlq(code))
	}
	if __xar_v, ok := __xar_m.(FCrypto); ok {
		off := __xar_v.Off
		_ = off
		d := __xar_v.Data
		_ = d
		return alCat(b1(6), vlq(off), vlq(alLen(d)), d)
	}
	if __xar_v, ok := __xar_m.(FNewToken); ok {
		tk := __xar_v.Token
		_ = tk
		return alCat(b1(7), vlq(alLen(tk)), tk)
	}
	if __xar_v, ok := __xar_m.(FStream); ok {
		sid := __xar_v.Sid
		_ = sid
		off := __xar_v.Off
		_ = off
		d := __xar_v.Data
		_ = d
		fin := __xar_v.Fin
		_ = fin
		return alCat(streamHdr(sid, off, alLen(d), fin), d)
	}
	if __xar_v, ok := __xar_m.(FMaxData); ok {
		n := __xar_v.Limit
		_ = n
		return alCat(b1(16), vlq(n))
	}
	if __xar_v, ok := __xar_m.(FMaxStreamData); ok {
		sid := __xar_v.Sid
		_ = sid
		n := __xar_v.Limit
		_ = n
		return alCat(b1(17), vlq(sid), vlq(n))
	}
	if __xar_v, ok := __xar_m.(FMaxStreams); ok {
		bidi := __xar_v.Bidi
		_ = bidi
		n := __xar_v.Limit
		_ = n
		return alCat(b1(func() any { if alTruthy(bidi) { return 18 }; return 19 }()), vlq(n))
	}
	if __xar_v, ok := __xar_m.(FBlocked); ok {
		kind := __xar_v.Kind
		_ = kind
		sid := __xar_v.Sid
		_ = sid
		n := __xar_v.Limit
		_ = n
		if (kind == 21) {
			return alCat(b1(21), vlq(sid), vlq(n))
		} else {
			return alCat(b1(kind), vlq(n))
		}
	}
	if __xar_v, ok := __xar_m.(FNewConnId); ok {
		seq := __xar_v.Seq
		_ = seq
		ret := __xar_v.Retire
		_ = ret
		cid := __xar_v.Cid
		_ = cid
		tok := __xar_v.Token
		_ = tok
		return alCat(b1(24), vlq(seq), vlq(ret), b1(alLen(cid)), cid, tok)
	}
	if __xar_v, ok := __xar_m.(FRetireConnId); ok {
		seq := __xar_v.Seq
		_ = seq
		return alCat(b1(25), vlq(seq))
	}
	if __xar_v, ok := __xar_m.(FPathChallenge); ok {
		d := __xar_v.Data
		_ = d
		return alCat(b1(26), d)
	}
	if __xar_v, ok := __xar_m.(FPathResponse); ok {
		d := __xar_v.Data
		_ = d
		return alCat(b1(27), d)
	}
	if __xar_v, ok := __xar_m.(FConnClose); ok {
		app := __xar_v.App
		_ = app
		code := __xar_v.Code
		_ = code
		ft := __xar_v.Ftype
		_ = ft
		reason := __xar_v.Reason
		_ = reason
		return alCat(b1(func() any { if alTruthy(app) { return 29 }; return 28 }()), vlq(code), func() any { if alTruthy(app) { return "" }; return vlq(ft) }(), vlq(alLen(reason)), reason)
	}
	if _, ok := __xar_m.(FHandshakeDone); ok {
		return b1(30)
	}
	panic("non-exhaustive")
}

// Encode frames into chunks, preserving order; STREAM payloads join the final concat uncopied.
// local
func encFramesLoop(fs []QFrame, acc []string) string {
	if (fs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return encFramesLoop(
			alTail(fs),
			func() any {
				__xar_m := alHead(fs)
				if __xar_v, ok := __xar_m.(FStream); ok {
					sid := __xar_v.Sid
					_ = sid
					off := __xar_v.Off
					_ = off
					d := __xar_v.Data
					_ = d
					fin := __xar_v.Fin
					_ = fin
					return alCons(d, alCons(streamHdr(sid, off, alLen(d), fin), acc))
				}
				f := __xar_m
				_ = f
				return alCons(quicEncodeFrame(f), acc)
			}(),
		)
	}
}

// Concatenated wire encoding of a frame list (fast path for single-frame packets).
func quicEncodeFrames(fs []QFrame) string {
	if (fs == nil) {
		return ""
	} else if (alTail(fs) == nil) {
		return quicEncodeFrame(alHead(fs))
	} else {
		return encFramesLoop(fs, nil)
	}
}

// Decode an ACK frame body (ECN counts are parsed and discarded for type 0x03).
// local
func decAck(s string, p int64, end int64, ecn bool) *struct{ Head QFrame; Tail int64 } {
	r := decAckRaw(s, p, end, ecn)
	if (r == nil) {
		return nil
	} else {
		return alCons(FAck{Delay: alHead(alHead(r)), Ranges: alTail(alHead(r))}, alTail(r))
	}
}

// Decode a STREAM frame body using the OFF/LEN/FIN bits of its type byte.
// local
func decStream(s string, p int64, end int64, ft int64) *struct{ Head QFrame; Tail int64 } {
	r := decStreamRaw(s, p, end, ft)
	if (r == nil) {
		return nil
	} else {
		return alCons(FStream{Sid: alHead(alHead(alHead(r))), Off: alTail(alHead(alHead(r))), Data: alHead(alTail(alHead(r))), Fin: alTail(alTail(alHead(r)))}, alTail(r))
	}
}

// Decode a CONNECTION_CLOSE body (transport 0x1c carries the offending frame type).
// local
func decClose(s string, p int64, end int64, app bool) *struct{ Head QFrame; Tail int64 } {
	r := decCloseRaw(s, p, end, app)
	if (r == nil) {
		return nil
	} else {
		return alCons(FConnClose{App: app, Code: alHead(alHead(alHead(r))), Ftype: alTail(alHead(alHead(r))), Reason: alTail(alHead(r))}, alTail(r))
	}
}

// Decode a frame whose body is n varints, building it with mk.
// local
func decInts(s string, p int64, end int64, n int64, mk func([]int64) QFrame) *struct{ Head QFrame; Tail int64 } {
	r := vlqs(s, p, end, n, nil)
	if (r == nil) {
		return nil
	} else {
		return alCons(mk(alHead(r)), alTail(r))
	}
}

// Decode the body of a non-PADDING frame of wire type ft starting at p.
// local
func decFrame(s string, p int64, end int64, ft int64) *struct{ Head QFrame; Tail int64 } {
	if (ft == 1) {
		return alCons(FPing{}, p)
	} else if ((ft == 2) || (ft == 3)) {
		return decAck(s, p, end, (ft == 3))
	} else if (ft == 4) {
		return decInts(
			s,
			p,
			end,
			3,
			func(v []int64) QFrame {
				return FResetStream{Sid: nth(0, v), Code: nth(1, v), Final: nth(2, v)}
			},
		)
	} else if (ft == 5) {
		return decInts(
			s,
			p,
			end,
			2,
			func(v []int64) QFrame {
				return FStopSending{Sid: nth(0, v), Code: nth(1, v)}
			},
		)
	} else if (ft == 6) {
		if (!(alTruthy(vlqOk(s, p, end)))) {
			return nil
		} else {
			rs := decLenbytes(s, alWrap((p + vlqSizeAt(s, p))), end)
			if ((rs == nil) || (vlqAt(s, p) > alWrap((vlqCeiling() - alLen(alHead(rs)))))) {
				return nil
			} else {
				return alCons(FCrypto{Off: vlqAt(s, p), Data: alHead(rs)}, alTail(rs))
			}
		}
	} else if (ft == 7) {
		rs := decLenbytes(s, p, end)
		if ((rs == nil) || (alLen(alHead(rs)) == 0)) {
			return nil
		} else {
			return alCons(FNewToken{Token: alHead(rs)}, alTail(rs))
		}
	} else if ((ft >= 8) && (ft <= 15)) {
		return decStream(s, p, end, ft)
	} else if (ft == 16) {
		return decInts(
			s,
			p,
			end,
			1,
			func(v []int64) QFrame {
				return FMaxData{Limit: nth(0, v)}
			},
		)
	} else if (ft == 17) {
		return decInts(
			s,
			p,
			end,
			2,
			func(v []int64) QFrame {
				return FMaxStreamData{Sid: nth(0, v), Limit: nth(1, v)}
			},
		)
	} else if ((ft == 18) || (ft == 19)) {
		r := streamCountAt(s, p, end)
		if (r == nil) {
			return nil
		} else {
			return alCons(FMaxStreams{Bidi: (ft == 18), Limit: alHead(r)}, alTail(r))
		}
	} else if (ft == 21) {
		return decInts(
			s,
			p,
			end,
			2,
			func(v []int64) QFrame {
				return FBlocked{Kind: 21, Sid: nth(0, v), Limit: nth(1, v)}
			},
		)
	} else if (ft == 20) {
		return decInts(
			s,
			p,
			end,
			1,
			func(v []int64) QFrame {
				return FBlocked{Kind: 20, Sid: 0, Limit: nth(0, v)}
			},
		)
	} else if ((ft == 22) || (ft == 23)) {
		r := streamCountAt(s, p, end)
		if (r == nil) {
			return nil
		} else {
			return alCons(FBlocked{Kind: ft, Sid: 0, Limit: alHead(r)}, alTail(r))
		}
	} else if (ft == 24) {
		r := decNewCidRaw(s, p, end)
		if (r == nil) {
			return nil
		} else {
			return alCons(FNewConnId{Seq: alHead(alHead(r)), Retire: alTail(alHead(r)), Cid: alHead(alHead(alTail(r))), Token: alTail(alHead(alTail(r)))}, alTail(alTail(r)))
		}
	} else if (ft == 25) {
		if (!(alTruthy(vlqOk(s, p, end)))) {
			return nil
		} else {
			return alCons(FRetireConnId{Seq: vlqAt(s, p)}, alWrap((p + vlqSizeAt(s, p))))
		}
	} else if ((ft == 26) || (ft == 27)) {
		if (alWrap((p + 8)) > end) {
			return nil
		} else {
			return alCons(func() any { if (ft == 26) { return FPathChallenge{Data: alSub(s, p, alWrap((p + 8)))} }; return FPathResponse{Data: alSub(s, p, alWrap((p + 8)))} }(), alWrap((p + 8)))
		}
	} else if ((ft == 28) || (ft == 29)) {
		return decClose(s, p, end, (ft == 29))
	} else if (ft == 30) {
		return alCons(FHandshakeDone{}, p)
	} else {
		return nil
	}
}

// Decode frames until end; frame types must be minimally encoded and fully present.
// local
func decFramesLoop(s string, off int64, end int64, acc []QFrame) *[]QFrame {
	if (off >= end) {
		return reverse(acc)
	} else if (!(alTruthy(vlqOk(s, off, end)))) {
		return nil
	} else {
		ft := vlqAt(s, off)
		sz := vlqSizeAt(s, off)
		if (!(sz == quicVlqLen(ft))) {
			return nil
		} else if (ft == 0) {
			stop := zeroRun(s, off, end)
			return decFramesLoop(s, stop, end, alCons(FPadding{N: alWrap((stop - off))}, acc))
		} else {
			r := decFrame(s, alWrap((off + sz)), end, ft)
			if (r == nil) {
				return nil
			} else {
				return decFramesLoop(s, alTail(r), end, alCons(alHead(r), acc))
			}
		}
	}
}

// Decode a packet payload into frames, or nil when empty or malformed (FRAME_ENCODING_ERROR).
func quicDecodeFrames(payload string) *[]QFrame {
	if (alLen(payload) == 0) {
		return nil
	} else {
		return decFramesLoop(payload, 0, alLen(payload), nil)
	}
}

// True when a frame obliges the peer to acknowledge its packet.
// local
func frameEliciting(f QFrame) bool {
	__xar_m := f
	if _, ok := __xar_m.(FPadding); ok {
		return nil
	}
	if _, ok := __xar_m.(FAck); ok {
		return nil
	}
	if _, ok := __xar_m.(FConnClose); ok {
		return nil
	}
	return true
}

// True when any frame in fs is ack-eliciting.
// local
func framesEliciting(fs []QFrame) bool {
	if (fs == nil) {
		return nil
	} else if alTruthy(frameEliciting(alHead(fs))) {
		return true
	} else {
		return framesEliciting(alTail(fs))
	}
}

// Packet protection material for one direction of one packet number space ("" key = absent).
type QKeys struct {
	Key string
	Iv string
	Hp string
}

func makeQkeys(key string, iv string, hp string) QKeys {
	return QKeys{Key: key, Iv: iv, Hp: hp}
}

// Parsed but still protected packet header; pnoff and end are offsets into the packet bytes.
type QHdr struct {
	Long bool
	Ptype int64
	Dcid string
	Scid string
	Token string
	Pnoff int64
	End int64
}

func makeQhdr(long bool, ptype int64, dcid string, scid string, token string, pnoff int64, end int64) QHdr {
	return QHdr{Long: long, Ptype: ptype, Dcid: dcid, Scid: scid, Token: token, Pnoff: pnoff, End: end}
}

// Successfully authenticated packet: full packet number, plaintext payload, unmasked first byte.
type QPacket struct {
	Pn int64
	Payload string
	First int64
}

func makeQpacket(pn int64, payload string, first int64) QPacket {
	return QPacket{Pn: pn, Payload: payload, First: first}
}

// Absent key material for spaces whose keys are not yet derived or already discarded.
// local
func noKeys() QKeys {
	return makeQkeys("", "", "")
}

// True when the keys can protect packets (16 B AES-128-GCM or 32 B ChaCha20-Poly1305).
// local
func keysOk(k QKeys) bool {
	return ((alLen(qkeysKey(k)) == 16) || (alLen(qkeysKey(k)) == 32))
}

// Derive ChaCha20-Poly1305 packet keys from a traffic secret with the RFC 9001 labels.
func quicDeriveKeys(secret string) QKeys {
	return quicDeriveKeysFor(qc.cipherChacha20Poly1305(), secret)
}

// Derive RFC 9001 AES-128-GCM packet keys (16-byte key/hp, 12-byte iv) for Initial and TLS_AES_128_GCM_SHA256.
func quicDeriveAes128Keys(secret string) QKeys {
	return quicDeriveKeysFor(qc.cipherAes128Gcm(), secret)
}

// Derive packet keys matching the negotiated TLS 1.3 cipher suite (0x1301 AES-128-GCM or 0x1303 ChaCha20).
func quicDeriveKeysFor(cipher int64, secret string) QKeys {
	ks := qc.quicPacketKeys(cipher, secret)
	return makeQkeys(nth(0, ks), nth(1, ks), nth(2, ks))
}

// RFC 9001 Section 5.2 Initial secrets (client . server) for the client's original DCID.
func quicInitialSecrets(odcid string) struct{ Head string; Tail string } {
	return qtx.initialSecretsRaw(odcid)
}

// Build a protected 1-RTT short header packet (spin and key phase bits zero).
func quicProtectShort(dcid string, pn int64, largestAcked int64, payload string, k QKeys) string {
	return qc.protectShortRaw(dcid, pn, largestAcked, payload, qkeysKey(k), qkeysIv(k), qkeysHp(k))
}

// Build a protected long header packet; ptype 0 is Initial (with token) and 2 is Handshake.
func quicProtectLong(ptype int64, dcid string, scid string, token string, pn int64, largestAcked int64, payload string, k QKeys) string {
	return qc.protectLongRaw(
		ptype,
		dcid,
		scid,
		token,
		pn,
		largestAcked,
		payload,
		qkeysKey(k),
		qkeysIv(k),
		qkeysHp(k),
	)
}

// Parse the invariant and version 1 header fields of the first packet in s; short headers use
// short-dcid-len. Returns nil for malformed, Retry, 0-RTT-less version mismatches and truncation.
func quicParseHeader(s string, shortDcidLen int64) *QHdr {
	r := parseHdrRaw(s, shortDcidLen)
	if (r == nil) {
		return nil
	} else {
		return makeQhdr(
			hdrrawLong(r),
			hdrrawPtype(r),
			hdrrawDcid(r),
			hdrrawScid(r),
			hdrrawToken(r),
			hdrrawPnoff(r),
			hdrrawEnd(r),
		)
	}
}

// Remove header protection and authenticate the packet; nil on any failure, including nonzero
// reserved bits after unmasking and a short header Key Phase of 1 (key updates are not implemented).
func quicUnprotect(pkt string, h QHdr, k QKeys, largest int64) *QPacket {
	r := qc.unprotectRaw(
		pkt,
		qhdrPnoff(h),
		qhdrEnd(h),
		qhdrLong(h),
		qkeysKey(k),
		qkeysIv(k),
		qkeysHp(k),
		largest,
	)
	if (r == nil) {
		return nil
	} else {
		return makeQpacket(alHead(r), alHead(alTail(r)), alTail(alTail(r)))
	}
}

// Header protection removal and AEAD authentication under negotiated suite cs, leaving reserved bits to the caller.
// local
func unprotectAny(cs int64, pkt string, h QHdr, k QKeys, largest int64) *QPacket {
	r := qc.unprotectRawAnyFor(
		cs,
		pkt,
		qhdrPnoff(h),
		qhdrEnd(h),
		qhdrLong(h),
		qkeysKey(k),
		qkeysIv(k),
		qkeysHp(k),
		largest,
	)
	if (r == nil) {
		return nil
	} else {
		return makeQpacket(alHead(r), alHead(alTail(r)), alTail(alTail(r)))
	}
}

// Endpoint configuration: Ed25519 seed (server), server public key (server) or pinned key (client,
// "" accepts any key that proves possession), ALPN, simulated loss, idle timeout, flow control
// windows and peer stream limit (high bits 30..40 of max-streams store optional max-dgram 1200..1452).
type QuicConfig struct {
	Seed string
	Pub string
	Alpn string
	DropEvery int64
	IdleMs int64
	MaxData int64
	MaxStreamData int64
	MaxStreams int64
}

func makeQuicconfig(seed string, pub string, alpn string, dropEvery int64, idleMs int64, maxData int64, maxStreamData int64, maxStreams int64) QuicConfig {
	return QuicConfig{Seed: seed, Pub: pub, Alpn: alpn, DropEvery: dropEvery, IdleMs: idleMs, MaxData: maxData, MaxStreamData: maxStreamData, MaxStreams: maxStreams}
}

// Unpacked peer stream limit from QuicConfig, clamped safely below 2^30 (0..1073741823).
// local
func cfgMaxStreams(c QuicConfig) int64 {
	v := quicconfigMaxStreams(c)
	if (v >= 0) {
		return imin(1073741823, v)
	} else if ((v <= -1288490188800) && (v >= -1560146870271)) {
		return (alWrap((0 - v)) & 1073741823)
	} else {
		return 0
	}
}

// Configured maximum 1-RTT UDP datagram size (1200..1452 bytes; defaults to RFC 9000 Section 14 safe 1200).
func quicconfigMaxDgram(c QuicConfig) int64 {
	v := quicconfigMaxStreams(c)
	if ((v <= -1288490188800) && (v >= -1560146870271)) {
		return alShr(alWrap((0 - v)), 30)
	} else {
		return 1200
	}
}

// Server Ed25519 identity: 32-byte private seed and raw public key.
type QuicIdentity struct {
	Seed string
	Pub string
}

func makeQuicidentity(seed string, pub string) QuicIdentity {
	return QuicIdentity{Seed: seed, Pub: pub}
}

// Snapshot of connection state: state 0 handshake, 1 established, 2 closing, 3 draining/closed;
// close codes are -1 until a CONNECTION_CLOSE is received (peer) or sent (local).
type QuicStats struct {
	State int64
	Cwnd int64
	Ssthresh int64
	Bif int64
	Sent int64
	Recv int64
	Lost int64
	Retx int64
	Dropped int64
	SrttUs int64
	PeerCode int64
	LocalCode int64
	Streams int64
	Dcid string
}

func makeQuicstats(state int64, cwnd int64, ssthresh int64, bif int64, sent int64, recv int64, lost int64, retx int64, dropped int64, srttUs int64, peerCode int64, localCode int64, streams int64, dcid string) QuicStats {
	return QuicStats{State: state, Cwnd: cwnd, Ssthresh: ssthresh, Bif: bif, Sent: sent, Recv: recv, Lost: lost, Retx: retx, Dropped: dropped, SrttUs: srttUs, PeerCode: peerCode, LocalCode: localCode, Streams: streams, Dcid: dcid}
}

// Mailbox protocol of the QUIC endpoint (listener) and connection actors.
type QMsg interface {
	isQMsg()
}

type QDgram struct {
	Data string
	Ip string
	Port int64
}

func (QDgram) isQMsg() {}

type QDgrams struct {
	Items []struct{ Head string; Tail struct{ Head string; Tail []int64 } }
}

func (QDgrams) isQMsg() {}

type QOpen struct {
	Reply AlPid[QReply]
	Tag int64
	Bidi bool
}

func (QOpen) isQMsg() {}

type QSend struct {
	Reply AlPid[QReply]
	Tag int64
	Sid int64
	Data string
	Fin bool
}

func (QSend) isQMsg() {}

type QSendAsync struct {
	Sid int64
	Data string
	Fin bool
}

func (QSendAsync) isQMsg() {}

type QSendPart struct {
	Sid int64
	Data string
}

func (QSendPart) isQMsg() {}

type QOpenSend struct {
	Reply AlPid[QReply]
	Tag int64
	Bidi bool
	Data string
	Fin bool
}

func (QOpenSend) isQMsg() {}

type QOpenBuf struct {
	Reply AlPid[QReply]
	Tag int64
	Data string
}

func (QOpenBuf) isQMsg() {}

type QSendRecv struct {
	Reply AlPid[QReply]
	Tag int64
	Sid int64
	Data string
	Tmo int64
}

func (QSendRecv) isQMsg() {}

type QOpenSendRecv struct {
	Reply AlPid[QReply]
	Tag int64
	Data string
	Tmo int64
}

func (QOpenSendRecv) isQMsg() {}

type QSetGoaway struct {
	Reply AlPid[QReply]
	Tag int64
	Id int64
}

func (QSetGoaway) isQMsg() {}

type QRecv struct {
	Reply AlPid[QReply]
	Tag int64
	Sid int64
	Tmo int64
}

func (QRecv) isQMsg() {}

type QReset struct {
	Reply AlPid[QReply]
	Tag int64
	Sid int64
	Code int64
}

func (QReset) isQMsg() {}

type QAbort struct {
	Sid int64
	Code int64
}

func (QAbort) isQMsg() {}

type QAcceptStream struct {
	Reply AlPid[QReply]
	Tag int64
	Tmo int64
}

func (QAcceptStream) isQMsg() {}

type QAcceptStreamData struct {
	Reply AlPid[QReply]
	Tag int64
	Tmo int64
}

func (QAcceptStreamData) isQMsg() {}

type QWaitReady struct {
	Reply AlPid[QReply]
	Tag int64
	Tmo int64
}

func (QWaitReady) isQMsg() {}

type QClose struct {
	Reply AlPid[QReply]
	Tag int64
	Code int64
	Reason string
}

func (QClose) isQMsg() {}

type QMigrate struct {
	Reply AlPid[QReply]
	Tag int64
}

func (QMigrate) isQMsg() {}

type QKeyUpdate struct {
	Reply AlPid[QReply]
	Tag int64
}

func (QKeyUpdate) isQMsg() {}

type QKuInfo struct {
	Reply AlPid[QReply]
	Tag int64
}

func (QKuInfo) isQMsg() {}

type QGsoInfo struct {
	Reply AlPid[QReply]
	Tag int64
}

func (QGsoInfo) isQMsg() {}

type QInfo struct {
	Reply AlPid[QReply]
	Tag int64
}

func (QInfo) isQMsg() {}

type QConnUp struct {
	Conn AlPid[QMsg]
}

func (QConnUp) isQMsg() {}

type QConnDown struct {
	Cids []string
}

func (QConnDown) isQMsg() {}

type QRegCids struct {
	Conn AlPid[QMsg]
	Cids []string
}

func (QRegCids) isQMsg() {}

type QAccept struct {
	Reply AlPid[QReply]
	Tag int64
	Tmo int64
}

func (QAccept) isQMsg() {}

type QStop struct {
	Reply AlPid[QReply]
	Tag int64
}

func (QStop) isQMsg() {}

// Replies to API callers, correlated by the caller's tag. QRData: ok nil means error/reset/closed,
// ok t with empty data and fin nil means the receive timed out.
type QReply interface {
	isQReply()
}

type QRBool struct {
	Tag int64
	Ok bool
}

func (QRBool) isQReply() {}

type QRInt struct {
	Tag int64
	V int64
}

func (QRInt) isQReply() {}

type QRData struct {
	Tag int64
	Data string
	Fin bool
	Ok bool
}

func (QRData) isQReply() {}

type QRConn struct {
	Tag int64
	Conn *AlPid[QMsg]
}

func (QRConn) isQReply() {}

type QRInfo struct {
	Tag int64
	Info QuicStats
}

func (QRInfo) isQReply() {}

type QRPair struct {
	Tag int64
	A int64
	B int64
}

func (QRPair) isQReply() {}

type QRRpc struct {
	Tag int64
	Sid int64
	Data string
	Fin bool
	Ok bool
}

func (QRRpc) isQReply() {}

// Handle to a QUIC connection actor.
type QuicConn struct {
	Pid AlPid[QMsg]
	Client bool
}

func makeQuicconn(pid AlPid[QMsg], client bool) QuicConn {
	return QuicConn{Pid: pid, Client: client}
}

// Handle to a QUIC listener (endpoint actor, bound port and UDP socket handle).
type QuicListener struct {
	Pid AlPid[QMsg]
	Port int64
	Fd int64
}

func makeQuiclistener(pid AlPid[QMsg], port int64, fd int64) QuicListener {
	return QuicListener{Pid: pid, Port: port, Fd: fd}
}

// Create a fresh server identity from the kernel CSPRNG.
// !caps: !fs-ro
func quicNewIdentity() QuicIdentity {
	cert := tls.acrTlsSelfSignedCert()
	pub := tls.acrTlsCertPubkey(alHead(cert))
	if (pub == nil) {
		panic("acr_quic: identity generation failed")
	} else {
		return makeQuicidentity(alTail(cert), pub)
	}
}

// Server configuration with defaults (30 s idle, 1 MiB connection / 256 KiB stream windows).
func quicServerConfig(id QuicIdentity, alpn string) QuicConfig {
	return makeQuicconfig(quicidentitySeed(id), quicidentityPub(id), alpn, 0, 30000, 1048576, 262144, 100)
}

// Client configuration pinning the server Ed25519 key (pin "" accepts any authenticated key).
func quicClientConfig(pin string, alpn string) QuicConfig {
	return makeQuicconfig("", pin, alpn, 0, 30000, 1048576, 262144, 100)
}

// Enable deterministic simulated loss of every nth outbound 1-RTT ack-eliciting packet.
func quicConfigWithDrop(c QuicConfig, n int64) QuicConfig {
	return quicconfigWithDropEvery(c, n)
}

// Override the advertised connection and per-stream receive windows.
func quicConfigWithWindows(c QuicConfig, maxData int64, maxStreamData int64) QuicConfig {
	return quicconfigWithMaxStreamData(quicconfigWithMaxData(c, maxData), maxStreamData)
}

// Opt into a larger validated 1-RTT datagram size (clamped to 1200..1452 bytes).
func quicConfigWithMaxDatagram(c QuicConfig, n int64) QuicConfig {
	return quicconfigWithMaxStreams(
		c,
		alWrap((0 - (cfgMaxStreams(c) | alWrap(alShl(imax(1200, imin(1452, n)), 30))))),
	)
}

// One packet number space: numbering, received ranges and replay floor, sent packets, queued frames, CRYPTO
// stream state (reassembly chunks, contiguous offset, unparsed handshake bytes) and keys.
type QSpace struct {
	NextPn int64
	LargestRx int64
	RxRanges []struct{ Head int64; Tail int64 }
	RxFloor int64
	AckPending bool
	LargestAcked int64
	Sent Senttree[QFrame]
	Pending []QFrame
	CryptoTx int64
	CryptoRx Chunktree
	CryptoRxOff int64
	CryptoBuf string
	Tx QKeys
	Rx QKeys
}

func makeQspace(nextPn int64, largestRx int64, rxRanges []struct{ Head int64; Tail int64 }, rxFloor int64, ackPending bool, largestAcked int64, sent Senttree[QFrame], pending []QFrame, cryptoTx int64, cryptoRx Chunktree, cryptoRxOff int64, cryptoBuf string, tx QKeys, rx QKeys) QSpace {
	return QSpace{NextPn: nextPn, LargestRx: largestRx, RxRanges: rxRanges, RxFloor: rxFloor, AckPending: ackPending, LargestAcked: largestAcked, Sent: sent, Pending: pending, CryptoTx: cryptoTx, CryptoRx: cryptoRx, CryptoRxOff: cryptoRxOff, CryptoBuf: cryptoBuf, Tx: tx, Rx: rx}
}

// A blocked API call waiting for data (rpc t sends QRRpc with sid), a peer stream or handshake completion.
type QPend struct {
	Reply AlPid[QReply]
	Tag int64
	Sid int64
	Deadline int64
	Rpc bool
}

func makeQpend(reply AlPid[QReply], tag int64, sid int64, deadline int64, rpc bool) QPend {
	return QPend{Reply: reply, Tag: tag, Sid: sid, Deadline: deadline, Rpc: rpc}
}

// Complete connection actor state; born, rx-bytes, tx-bytes and validated drive the server
// handshake timeout and the RFC 9000 Section 8.1 anti-amplification limit, and path-resps counts
// queued PATH_RESPONSE frames so a PATH_CHALLENGE flood cannot grow the send queue.
type QConn struct {
	Client bool
	Fd int64
	Ip string
	Port int64
	Dcid string
	Scid string
	Odcid string
	Cfg QuicConfig
	State int64
	Sp0 QSpace
	Sp1 QSpace
	Sp2 QSpace
	Streams map[int64]Qstream
	Sendq []int64
	NewStreams []int64
	Flow Qflow
	Cc Qcong
	Cnt Qcnt
	Hs Qhs
	Reads []QPend
	Accepts []QPend
	Readys []QPend
	Endpoint *AlPid[QMsg]
	Early []string
	LastRx int64
	ErrCode int64
	ErrReason string
	PeerCode int64
	LocalCode int64
	CloseReq *QPend
	CloseCode int64
	CloseReason string
	CloseDgram string
	CloseResends int64
	CloseDue bool
	Linger int64
	Discard int64
	Announced bool
	Born int64
	RxBytes int64
	TxBytes int64
	Validated bool
	PathResps int64
	Path qcc.Qpath
	Cids qcc.Qcids
	Rd *AlPid[QMsg]
	Ku qtx.Qslotku
	KuPrevExp int64
	Gso qtx.Qgso
	AppGoaway int64
}

func makeQconn(client bool, fd int64, ip string, port int64, dcid string, scid string, odcid string, cfg QuicConfig, state int64, sp0 QSpace, sp1 QSpace, sp2 QSpace, streams map[int64]Qstream, sendq []int64, newStreams []int64, flow Qflow, cc Qcong, cnt Qcnt, hs Qhs, reads []QPend, accepts []QPend, readys []QPend, endpoint *AlPid[QMsg], early []string, lastRx int64, errCode int64, errReason string, peerCode int64, localCode int64, closeReq *QPend, closeCode int64, closeReason string, closeDgram string, closeResends int64, closeDue bool, linger int64, discard int64, announced bool, born int64, rxBytes int64, txBytes int64, validated bool, pathResps int64, path qcc.Qpath, cids qcc.Qcids, rd *AlPid[QMsg], ku qtx.Qslotku, kuPrevExp int64, gso qtx.Qgso, appGoaway int64) QConn {
	return QConn{Client: client, Fd: fd, Ip: ip, Port: port, Dcid: dcid, Scid: scid, Odcid: odcid, Cfg: cfg, State: state, Sp0: sp0, Sp1: sp1, Sp2: sp2, Streams: streams, Sendq: sendq, NewStreams: newStreams, Flow: flow, Cc: cc, Cnt: cnt, Hs: hs, Reads: reads, Accepts: accepts, Readys: readys, Endpoint: endpoint, Early: early, LastRx: lastRx, ErrCode: errCode, ErrReason: errReason, PeerCode: peerCode, LocalCode: localCode, CloseReq: closeReq, CloseCode: closeCode, CloseReason: closeReason, CloseDgram: closeDgram, CloseResends: closeResends, CloseDue: closeDue, Linger: linger, Discard: discard, Announced: announced, Born: born, RxBytes: rxBytes, TxBytes: txBytes, Validated: validated, PathResps: pathResps, Path: path, Cids: cids, Rd: rd, Ku: ku, KuPrevExp: kuPrevExp, Gso: gso, AppGoaway: appGoaway}
}

// True when space i has active send keys (1-RTT reads live SecretSlots from qconn-ku).
// local
func spaceTxOk(c QConn, i int64) bool {
	if (i == 2) {
		return qtx.skuLiveP(qconnKu(c))
	} else {
		return keysOk(qspaceTx(cspace(c, i)))
	}
}

// Fresh packet number space with the given keys.
// local
func newSpace(tx QKeys, rx QKeys) QSpace {
	return makeQspace(0, -1, nil, 0, nil, -1, sntip(), nil, 0, cktip(), 0, "", tx, rx)
}

// Build connection state; RFC 9001 Initial keys (AES-128-GCM) come from the client's original DCID.
// local
func newConn(client bool, fd int64, ip string, port int64, dcid string, scid string, odcid string, cfg QuicConfig, seed string, now int64, endpoint *AlPid[QMsg], cipherPref int64, noMig bool, rd *AlPid[QMsg]) QConn {
	secs := quicInitialSecrets(odcid)
	ck := quicDeriveAes128Keys(alHead(secs))
	sk := quicDeriveAes128Keys(alTail(secs))
	priv := seedBytes(seed, "x25519")
	ms := cfgMaxStreams(cfg)
	flow := makeQflow(
		0,
		0,
		quicconfigMaxData(cfg),
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		ms,
		ms,
		0,
		0,
		2,
		nil,
		noMig,
		1200,
	)
	hs := makeQhs(
		priv,
		tls.x25519Base(priv),
		seedBytes(seed, "random"),
		"",
		"",
		"",
		"",
		"",
		func() any { if alTruthy(client) { return 0 }; return 10 }(),
		qc.cipherAes128Gcm(),
		cipherPref,
	)
	return makeQconn(
		client,
		fd,
		ip,
		port,
		dcid,
		scid,
		odcid,
		cfg,
		0,
		func() any { if alTruthy(client) { return newSpace(ck, sk) }; return newSpace(sk, ck) }(),
		newSpace(noKeys(), noKeys()),
		newSpace(noKeys(), noKeys()),
		map[any]any{},
		nil,
		nil,
		flow,
		qcc.cubicNewCong(),
		makeQcnt(0, 0, 0, 0, 0, 0),
		hs,
		nil,
		nil,
		nil,
		endpoint,
		nil,
		now,
		-1,
		"",
		-1,
		-1,
		nil,
		0,
		"",
		"",
		0,
		nil,
		0,
		0,
		nil,
		now,
		0,
		0,
		client,
		0,
		qcc.emptyPath(seedBytes(seed, "path-secret")),
		qcc.cidsInit(scid),
		rd,
		qtx.skuEmpty(),
		-1,
		qtx.makeQgso(true, nil, 0, 0),
		-1,
	)
}

// Space i of the connection (0 Initial, 1 Handshake, 2 application).
// local
func cspace(c QConn, i int64) QSpace {
	if (i == 0) {
		return qconnSp0(c)
	} else if (i == 1) {
		return qconnSp1(c)
	} else {
		return qconnSp2(c)
	}
}

// Replace space i.
// local
func cset(c QConn, i int64, sp QSpace) QConn {
	if (i == 0) {
		return qconnWithSp0(c, sp)
	} else if (i == 1) {
		return qconnWithSp1(c, sp)
	} else {
		return qconnWithSp2(c, sp)
	}
}

// Record the first fatal error; the connection step closes with this transport error code.
// local
func fail(c QConn, code int64, reason string) QConn {
	if (qconnErrCode(c) >= 0) {
		return c
	} else {
		return qconnWithErrReason(qconnWithErrCode(c, code), reason)
	}
}

// True once the connection stopped processing packets.
// local
func connDone(c QConn) bool {
	return ((qconnErrCode(c) >= 0) || (qconnState(c) >= 2))
}

// True when n more bytes may be sent: a server whose client address is not yet validated may send
// at most three times the bytes it received (RFC 9000 Section 8.1).
// local
func ampOk(c QConn, n int64) bool {
	return (alTruthy(qconnValidated(c)) ||
		((n >= 0) &&
			(fxSatAdd(imax(0, qconnTxBytes(c)), n) <= fxSatMulPos(3, imax(0, qconnRxBytes(c))))))
}

// Account n transmitted bytes against the anti-amplification budget (no-op once address is validated).
// local
func addTx(c QConn, n int64) QConn {
	if alTruthy(qconnValidated(c)) {
		return c
	} else {
		return qconnWithTxBytes(c, fxSatAdd(imax(0, qconnTxBytes(c)), imax(0, n)))
	}
}

// Server handshake deadline: an unestablished server connection is dropped after 5 s (or the idle
// timeout when shorter) so unauthenticated Initials cannot pin connection slots.
// local
func hsTimeoutNs(c QConn) int64 {
	return alWrap((imin(5000, imax(0, quicconfigIdleMs(qconnCfg(c)))) * 1000000))
}

// Append a control frame to space i.
// local
func queueFrame(c QConn, i int64, f QFrame) QConn {
	sp := cspace(c, i)
	return cset(c, i, qspaceWithPending(sp, append(qspacePending(sp), []any{f})))
}

// Split handshake bytes into CRYPTO frames of at most 900 bytes.
// local
func cryptoFrames(data string, off int64, pos int64, acc []QFrame) []QFrame {
	if (pos >= alLen(data)) {
		return reverse(acc)
	} else {
		n := imin(900, alWrap((alLen(data) - pos)))
		return cryptoFrames(
			data,
			off,
			alWrap((pos + n)),
			alCons(FCrypto{Off: alWrap((off + pos)), Data: alSub(data, pos, alWrap((pos + n)))}, acc),
		)
	}
}

// Queue handshake bytes on the CRYPTO stream of space i.
// local
func queueCrypto(c QConn, i int64, data string) QConn {
	sp := cspace(c, i)
	fs := cryptoFrames(data, qspaceCryptoTx(sp), 0, nil)
	return cset(
		c,
		i,
		qspaceWithCryptoTx(
			qspaceWithPending(sp, append(qspacePending(sp), fs)),
			alWrap((qspaceCryptoTx(sp) + alLen(data))),
		),
	)
}

// Install traffic keys for space i.
// local
func installKeys(c QConn, i int64, tx QKeys, rx QKeys) QConn {
	return cset(c, i, qspaceWithRx(qspaceWithTx(cspace(c, i), tx), rx))
}

// Discard space i (RFC 9001 Section 4.9): drop keys, queued frames and in-flight accounting.
// local
func discardSpace(c QConn, i int64) QConn {
	sp := cspace(c, i)
	sent := qspaceSent(sp)
	cc := qconnCc(c)
	freed := sentBytes(snAll(sent, nil), 0)
	return qconnWithCc(
		cset(
			c,
			i,
			qspaceWithAckPending(
				qspaceWithPending(
					qspaceWithSent(qspaceWithRx(qspaceWithTx(sp, noKeys()), noKeys()), sntip()),
					nil,
				),
				nil,
			),
		),
		qcongWithBif(cc, imax(0, alWrap((qcongBif(cc) - freed)))),
	)
}

// Record pn in the received ranges (keeping the 32 most recent) and raise the replay floor past evicted ranges.
func quicPnWindowAdd(rs []struct{ Head int64; Tail int64 }, floor int64, pn int64) struct{ Head []struct{ Head int64; Tail int64 }; Tail int64 } {
	return pnWindowAdd(rs, floor, pn)
}

// True when pn must be ignored: already received or below the replay floor (RFC 9000 Section 12.3).
func quicPnWindowDup(rs []struct{ Head int64; Tail int64 }, floor int64, pn int64) bool {
	return pnWindowDup(rs, floor, pn)
}

// Our RFC 9000 Section 18 transport parameters (the server also echoes original_destination_connection_id).
// local
func encodeTp(c QConn) string {
	cfg := qconnCfg(c)
	return encodeTpRaw(
		qconnClient(c),
		qconnOdcid(c),
		qconnScid(c),
		quicconfigIdleMs(cfg),
		quicconfigMaxData(cfg),
		quicconfigMaxStreamData(cfg),
		cfgMaxStreams(cfg),
		qflowLocalNoMig(qconnFlow(c)),
	)
}

// Start the client handshake by queueing a standard RFC 8446 TLS 1.3 ClientHello in the Initial space.
// local
func clientStart(c QConn) QConn {
	hs := qconnHs(c)
	ch := qc.quicBuildCh(
		qhsRandom(hs),
		qhsPriv(hs),
		quicconfigAlpn(qconnCfg(c)),
		encodeTp(c),
		qhsCipherPref(hs),
	)
	return queueCrypto(qconnWithHs(c, qhsWithTranscript(hs, ch)), 0, ch)
}

// Queue NEW_CONNECTION_ID frames for newly minted local spare CIDs.
// local
func queueNewCids(c QConn, xs []struct{ Head int64; Tail struct{ Head string; Tail string } }) QConn {
	if (xs == nil) {
		return c
	} else {
		e := alHead(xs)
		return queueNewCids(
			queueFrame(
				c,
				2,
				FNewConnId{Seq: alHead(e), Retire: 0, Cid: alHead(alTail(e)), Token: alTail(alTail(e))},
			),
			alTail(xs),
		)
	}
}

// Server: once client Finished passes, queue HANDSHAKE_DONE and spare NEW_CONNECTION_IDs.
// local
func srvFinishEst(c QConn) QConn {
	c1 := queueFrame(c, 2, FHandshakeDone{})
	n := imin(2, imax(0, alWrap((qflowPeerAcl(qconnFlow(c1)) - 1))))
	r := qcc.cidsIssueLocal(qconnCids(c1), qcc.qpathSecret(qconnPath(c1)), n)
	return queueNewCids(qconnWithCids(c1, alHead(r)), alTail(r))
}

// Dispatch one complete handshake message via lib/acr_quic_tx.aln and apply its keys/crypto output.
// local
func hsMsg(c QConn, i int64, mt int64, body string, raw string) QConn {
	cfg := qconnCfg(c)
	r := qtx.hsStepMsg(
		qconnClient(c),
		i,
		mt,
		qconnHs(c),
		qconnFlow(c),
		quicconfigAlpn(cfg),
		quicconfigSeed(cfg),
		quicconfigPub(cfg),
		qconnDcid(c),
		qconnOdcid(c),
		encodeTp(c),
		body,
		raw,
	)
	if (qtx.hsstepresErr(r) >= 0) {
		return fail(c, qtx.hsstepresErr(r), qtx.hsstepresReason(r))
	} else {
		hs2 := qtx.hsstepresHs(r)
		cipher := qhsCipher(hs2)
		c1 := qconnWithFlow(qconnWithHs(c, hs2), qtx.hsstepresFlow(r))
		c2 := func() any { if (alLen(qtx.hsstepresC0(r)) > 0) { return queueCrypto(c1, 0, qtx.hsstepresC0(r)) }; return c1 }()
		c3 := func() any {
			if (alLen(qtx.hsstepresHsTx(r)) > 0) {
				return installKeys(
					c2,
					1,
					quicDeriveKeysFor(cipher, qtx.hsstepresHsTx(r)),
					quicDeriveKeysFor(cipher, qtx.hsstepresHsRx(r)),
				)
			} else {
				return c2
			}
		}()
		c4 := func() any { if (alLen(qtx.hsstepresC1(r)) > 0) { return queueCrypto(c3, 1, qtx.hsstepresC1(r)) }; return c3 }()
		c5 := func() any {
			if (alLen(qtx.hsstepresApTx(r)) > 0) {
				_old := qtx.skuWipeBang(qconnKu(c4))
				return qconnWithKu(c4, qtx.skuInit(cipher, qtx.hsstepresApTx(r), qtx.hsstepresApRx(r)))
			} else {
				return c4
			}
		}()
		c6 := func() any { if (alTruthy(qtx.hsstepresEst(r)) && (!alTruthy(qconnClient(c5)))) { return srvFinishEst(c5) }; return c5 }()
		c7 := func() any { if alTruthy(qtx.hsstepresEst(r)) { return qconnWithState(c6, 1) }; return c6 }()
		if (qtx.hsstepresDiscard(r) > 0) {
			return qconnWithDiscard(c7, (qconnDiscard(c7) | qtx.hsstepresDiscard(r)))
		} else {
			return c7
		}
	}
}

// Parse and dispatch every complete handshake message buffered in space i.
// local
func hsDrive(c QConn, i int64) QConn {
	sp := cspace(c, i)
	buf := qspaceCryptoBuf(sp)
	if ((alLen(buf) < 4) || alTruthy(connDone(c))) {
		return c
	} else {
		mlen := rd24(buf, 1)
		if (mlen > 16384) {
			return fail(c, 306, "handshake message too large")
		} else if (alWrap((4 + mlen)) > alLen(buf)) {
			return c
		} else {
			raw := alSub(buf, 0, alWrap((4 + mlen)))
			c1 := cset(c, i, qspaceWithCryptoBuf(sp, alSub(buf, alWrap((4 + mlen)), alLen(buf))))
			return hsDrive(hsMsg(c1, i, alAt(raw, 0), alSub(raw, 4, alLen(raw)), raw), i)
		}
	}
}

// Reassemble CRYPTO data in space i and run the handshake on any newly contiguous bytes.
// local
func onCrypto(c QConn, i int64, off int64, d string) QConn {
	sp := cspace(c, i)
	rxo := qspaceCryptoRxOff(sp)
	if (off < 0) {
		return fail(c, 7, "negative CRYPTO offset")
	} else if (off > alWrap((alWrap((rxo + 65536)) - alLen(d)))) {
		return fail(c, 13, "CRYPTO buffer exceeded")
	} else if (off <= alWrap((rxo - alLen(d)))) {
		return c
	} else {
		ins := reasmInsert(qspaceCryptoRx(sp), rxo, off, d, cryptoChunkCap())
		if (!alTruthy(rxinsOk(ins))) {
			return fail(c, 13, "too many CRYPTO fragments")
		} else {
			sp2 := qspaceWithCryptoBuf(
				qspaceWithCryptoRxOff(qspaceWithCryptoRx(sp, rxinsChunks(ins)), rxinsOff(ins)),
				bytesConcat(alCons(qspaceCryptoBuf(sp), rxinsData(ins))),
			)
			return hsDrive(cset(c, i, sp2), i)
		}
	}
}

// Keep only frames worth retransmitting (ACK, PADDING, CLOSE and PATH_RESPONSE are regenerated).
// local
func retxFrames(fs []QFrame, acc []QFrame) []QFrame {
	if (fs == nil) {
		return reverse(acc)
	} else {
		return retxFrames(
			alTail(fs),
			func() any {
				__xar_m := alHead(fs)
				if _, ok := __xar_m.(FAck); ok {
					return acc
				}
				if _, ok := __xar_m.(FPadding); ok {
					return acc
				}
				if _, ok := __xar_m.(FConnClose); ok {
					return acc
				}
				if _, ok := __xar_m.(FPathResponse); ok {
					return acc
				}
				f := __xar_m
				_ = f
				return alCons(f, acc)
			}(),
		)
	}
}

// Drop retransmissions of STREAM data for streams that were reset or garbage collected after FIN.
// local
func liveFrames(c QConn, fs []QFrame, acc []QFrame) []QFrame {
	if (fs == nil) {
		return reverse(acc)
	} else {
		f := alHead(fs)
		dead := func() any {
			__xar_m := f
			if __xar_v, ok := __xar_m.(FStream); ok {
				sid := __xar_v.Sid
				_ = sid
				return alAnd(
					alHas(qconnStreams(c), sid),
					func() any {
						return qstreamTxReset(alGet(qconnStreams(c), sid))
					},
				)
			}
			return nil
		}()
		return liveFrames(
			c,
			alTail(fs),
			func() any { if alTruthy(dead) { return acc }; return alCons(f, acc) }(),
		)
	}
}

// Requeue the retransmittable frames of a lost packet ahead of other queued frames in space i.
// local
func requeue(c QConn, i int64, p Qsent[QFrame]) QConn {
	fs := liveFrames(c, retxFrames(qsentFrames(p), nil), nil)
	sp := cspace(c, i)
	cnt := qconnCnt(c)
	return qconnWithCnt(
		cset(c, i, qspaceWithPending(sp, append(fs, qspacePending(sp)))),
		qcntWithRetx(cnt, alWrap((qcntRetx(cnt) + alLen(fs)))),
	)
}

// Declare packets lost: release in-flight bytes, requeue their frames and react once to congestion.
// local
func declareLost(c QConn, i int64, ps []Qsent[QFrame], latest int64, now int64) QConn {
	if (ps == nil) {
		return qconnWithCc(c, qcc.cubicOnLoss(qconnCc(c), latest, now))
	} else {
		sp := cspace(c, i)
		p := alHead(ps)
		c1 := cset(c, i, qspaceWithSent(sp, snDel(qspaceSent(sp), qsentPn(p))))
		cc := qconnCc(c1)
		cnt := qconnCnt(c1)
		c2 := qconnWithCnt(
			qconnWithCc(c1, qcongWithBif(cc, imax(0, alWrap((qcongBif(cc) - qsentSize(p)))))),
			qcntWithLost(cnt, alWrap((qcntLost(cnt) + 1))),
		)
		return declareLost(requeue(c2, i, p), i, alTail(ps), imax(latest, qsentTime(p)), now)
	}
}

// In-flight packets of space i numbered below its largest acknowledged packet, descending.
// local
func belowLargestAcked(sp QSpace) []any {
	result := snRangeDesc(qspaceSent(sp), -1, alWrap((qspaceLargestAcked(sp) - 1)), nil)
	alAssert(alTruthy(qsent(qframe)), "ensures")
	return result
}

// Run packet- and time-threshold loss detection on space i.
// local
func detectLoss(c QConn, i int64, now int64) QConn {
	sp := cspace(c, i)
	la := qspaceLargestAcked(sp)
	if (la < 0) {
		return c
	} else {
		lost := lostPackets(belowLargestAcked(sp), la, alWrap((now - lossDelay(qconnCc(c)))), nil)
		if (lost == nil) {
			return c
		} else {
			return declareLost(c, i, lost, 0, now)
		}
	}
}

// Handle an ACK frame for space i: release acked packets in one pass, sample RTT, then detect losses.
// local
func onAck(c QConn, i int64, rs []struct{ Head int64; Tail int64 }, now int64) QConn {
	if (rs == nil) {
		return fail(c, 7, "empty ACK ranges")
	} else {
		sp := cspace(c, i)
		largest := alHead(alHead(rs))
		if (largest >= qspaceNextPn(sp)) {
			return fail(c, 10, "ACK of unsent packet")
		} else {
			sent := qspaceSent(sp)
			acked := ackedPackets(sent, rs)
			if (acked == nil) {
				return c
			} else {
				af := qtx.ackFold(sent, qconnCc(c), acked, rs, now)
				lp := snGet(sent, largest)
				cc1 := func() any { if (lp == nil) { return alTail(af) }; return qcc.cubicRttUpdate(alTail(af), alWrap((now - qsentTime(lp)))) }()
				sp2 := qspaceWithLargestAcked(qspaceWithSent(sp, alHead(af)), imax(largest, qspaceLargestAcked(sp)))
				c1 := qconnWithCc(cset(c, i, sp2), qcongWithPtoCount(cc1, 0))
				return detectLoss(c1, i, now)
			}
		}
	}
}

// Earliest time-threshold loss deadline for space i, or -1.
// local
func lossDeadline(c QConn, i int64) int64 {
	return lossDeadlineLoop(belowLargestAcked(cspace(c, i)), lossDelay(qconnCc(c)), -1)
}

// PTO deadline for space i (backoff 2^pto-count), or -1 when nothing is in flight.
// local
func ptoDeadline(c QConn, i int64) int64 {
	sp := cspace(c, i)
	return qtx.ptoDeadlineVal(snTmax(qspaceSent(sp)), spaceTxOk(c, i), qconnCc(c), i)
}

// Earliest PTO deadline across spaces.
// local
func ptoAny(c QConn) int64 {
	return dlMin(ptoDeadline(c, 0), dlMin(ptoDeadline(c, 1), ptoDeadline(c, 2)))
}

// Requeue the oldest in-flight packet of space i as a probe (counted as lost, without a cwnd cut).
// local
func probeSpace(c QConn, i int64) QConn {
	sp := cspace(c, i)
	p := snMin(qspaceSent(sp))
	if ((p == nil) || (!(alTruthy(spaceTxOk(c, i))))) {
		return c
	} else {
		c1 := cset(c, i, qspaceWithSent(sp, snDropMin(qspaceSent(sp))))
		cc := qconnCc(c1)
		return requeue(qconnWithCc(c1, qcongWithBif(cc, imax(0, alWrap((qcongBif(cc) - qsentSize(p)))))), i, p)
	}
}

// PTO expiry: back off and send up to two probe packets that bypass the congestion window.
// local
func onPto(c QConn) QConn {
	c1 := probeSpace(probeSpace(probeSpace(c, 0), 1), 2)
	cc := qconnCc(c1)
	return qconnWithCc(c1, qcongWithProbes(qcongWithPtoCount(cc, alWrap((qcongPtoCount(cc) + 1))), 2))
}

// True when sid was initiated by this endpoint.
// local
func localSid(c QConn, sid int64) bool {
	return ((sid & 1) == func() any { if alTruthy(qconnClient(c)) { return 0 }; return 1 }())
}

// Replace stream sid.
// local
func putStream(c QConn, st Qstream) QConn {
	return qconnWithStreams(c, alPut(qconnStreams(c), qstreamId(st), st))
}

// Append sid to the round-robin send queue unless already present.
// local
func enqueueSend(c QConn, sid int64) QConn {
	if alTruthy(member(sid, qconnSendq(c))) {
		return c
	} else {
		return qconnWithSendq(c, append(qconnSendq(c), []any{sid}))
	}
}

// Re-enqueue every stream with pending data (after a MAX_DATA credit increase).
// local
func enqueueAll(c QConn, ks []int64) QConn {
	if (ks == nil) {
		return c
	} else {
		return enqueueAll(
			func() any { if alTruthy(streamSendable(alGet(qconnStreams(c), alHead(ks)))) { return enqueueSend(c, alHead(ks)) }; return c }(),
			alTail(ks),
		)
	}
}

// Validate a receive- or send-side stream frame and apply any implicitly opened peer streams.
// local
func checkPartFrame(c QConn, sendSide bool, sid int64, what string) QConn {
	r := qtx.streamPartCheck(
		qconnClient(c),
		sendSide,
		sid,
		what,
		quicconfigMaxStreamData(qconnCfg(c)),
		qconnStreams(c),
		qconnNewStreams(c),
		qconnFlow(c),
	)
	if (qtx.streampartresErr(r) >= 0) {
		return fail(c, qtx.streampartresErr(r), qtx.streampartresMsg(r))
	} else if (alEq(qtx.streampartresStreams(r), qconnStreams(c)) &&
		alEq(qtx.streampartresFlow(r), qconnFlow(c))) {
		return c
	} else {
		return qconnWithFlow(
			qconnWithNewStreams(qconnWithStreams(c, qtx.streampartresStreams(r)), qtx.streampartresNew(r)),
			qtx.streampartresFlow(r),
		)
	}
}

// Garbage collect a stream once both directions are finished; peer streams return MAX_STREAMS credit.
// local
func maybeGc(c QConn, sid int64) QConn {
	if (!(alHas(qconnStreams(c), sid))) {
		return c
	} else {
		local := localSid(c, sid)
		uni := uniSid(sid)
		if (!(alTruthy(qtx.streamGcReady(alGet(qconnStreams(c), sid), local, uni)))) {
			return c
		} else {
			c1 := qconnWithNewStreams(
				qconnWithStreams(c, alDel(qconnStreams(c), sid)),
				dropSid(qconnNewStreams(c), sid, nil),
			)
			if alTruthy(local) {
				return c1
			} else {
				return creditStreams(c1, uni)
			}
		}
	}
}

// Count a closed peer stream and raise MAX_STREAMS when half the window has been used.
// local
func creditStreams(c QConn, uni bool) QConn {
	r := flowCreditStreams(qconnFlow(c), cfgMaxStreams(qconnCfg(c)), uni)
	c1 := qconnWithFlow(c, alHead(r))
	if (alTail(r) > 0) {
		return queueFrame(c1, 2, FMaxStreams{Bidi: (!alTruthy(uni)), Limit: alTail(r)})
	} else {
		return c1
	}
}

// Accept STREAM data for an existing stream with flow control and final size checks.
// local
func streamRx(c QConn, sid int64, off int64, d string, fin bool) QConn {
	r := streamRxStep(alGet(qconnStreams(c), sid), qconnFlow(c), off, d, fin)
	if (streamrxresErr(r) >= 0) {
		return fail(c, streamrxresErr(r), streamrxresMsg(r))
	} else {
		return qconnWithFlow(putStream(c, streamrxresSt(r)), streamrxresFl(r))
	}
}

// RESET_STREAM from the peer: validate final size and flow limits (RFC 9000 Sections 4.5, 19.4),
// drop buffered data, return credit and collect the stream once both directions are done.
// local
func onReset(c QConn, sid int64, code int64, final int64) QConn {
	c1 := checkPartFrame(c, nil, sid, "RESET_STREAM")
	if (alTruthy(connDone(c1)) || (!(alHas(qconnStreams(c1), sid)))) {
		return c1
	} else {
		r := streamResetStep(alGet(qconnStreams(c1), sid), qconnFlow(c1), code, final)
		if (streamresetresErr(r) >= 0) {
			return fail(c1, streamresetresErr(r), streamresetresMsg(r))
		} else if (streamresetresCredit(r) < 0) {
			return c1
		} else {
			st2 := streamresetresSt(r)
			c2 := qconnWithFlow(putStream(c1, st2), streamresetresFl(r))
			return maybeGc(consumeCredit(c2, st2, streamresetresCredit(r)), sid)
		}
	}
}

// Abandon sending on a stream with RESET_STREAM carrying the bytes already sent as final size.
// local
func resetLocal(c QConn, sid int64, code int64) QConn {
	if (!(alHas(qconnStreams(c), sid))) {
		return c
	} else {
		st := alGet(qconnStreams(c), sid)
		if (alTruthy(qstreamTxReset(st)) || (alTruthy(uniSid(sid)) && (!(alTruthy(localSid(c, sid)))))) {
			return c
		} else {
			return maybeGc(
				queueFrame(
					putStream(c, qtx.streamResetTx(st)),
					2,
					FResetStream{Sid: sid, Code: code, Final: qstreamTxOff(st)},
				),
				sid,
			)
		}
	}
}

// Abandon sid (RFC 9000 Section 3.5): STOP_SENDING once (rx-reset -2 marks it), RESET_STREAM only while bytes or FIN are unsent.
// local
func abortStream(c QConn, sid int64, code int64) QConn {
	if ((!(qconnState(c) == 1)) || (!(alHas(qconnStreams(c), sid)))) {
		return c
	} else {
		st := alGet(qconnStreams(c), sid)
		c1 := func() any {
			if ((qstreamRxFin(st) >= 0) ||
				(!(qstreamRxReset(st) == -1)) ||
				(alTruthy(uniSid(sid)) && alTruthy(localSid(c, sid)))) {
				return c
			} else {
				return queueFrame(putStream(c, qstreamWithRxReset(st, -2)), 2, FStopSending{Sid: sid, Code: code})
			}
		}()
		if alTruthy(streamTxDone(st)) {
			return c1
		} else {
			return resetLocal(c1, sid, code)
		}
	}
}

// Apply a MAX_STREAM_DATA credit and wake the stream's sender.
// local
func onMaxStreamData(c QConn, sid int64, n int64) QConn {
	if (!(alHas(qconnStreams(c), sid))) {
		return c
	} else {
		st := alGet(qconnStreams(c), sid)
		if (n <= qstreamTxMax(st)) {
			return c
		} else {
			c1 := putStream(c, qstreamWithTxMax(st, n))
			if alTruthy(streamSendable(st)) {
				return enqueueSend(c1, sid)
			} else {
				return c1
			}
		}
	}
}

// Answer a PATH_CHALLENGE by prepending its PATH_RESPONSE (O(1), sent first) while fewer than
// max-path-resps responses are queued.
// local
func onPathChallenge(c QConn, d string) QConn {
	if (qconnPathResps(c) >= maxPathResps()) {
		return c
	} else {
		sp := cspace(c, 2)
		return qconnWithPathResps(
			cset(c, 2, qspaceWithPending(sp, alCons(FPathResponse{Data: d}, qspacePending(sp)))),
			alWrap((qconnPathResps(c) + 1)),
		)
	}
}

// Number of PATH_RESPONSE frames among fs.
// local
func countPathResps(fs []QFrame, acc int64) int64 {
	if (fs == nil) {
		return acc
	} else {
		return countPathResps(
			alTail(fs),
			func() any {
				__xar_m := alHead(fs)
				if _, ok := __xar_m.(FPathResponse); ok {
					return alWrap((acc + 1))
				}
				return acc
			}(),
		)
	}
}

// Count queued RETIRE_CONNECTION_ID frames in pending space 2.
// local
func countRetires(fs []QFrame, acc int64) int64 {
	if (fs == nil) {
		return acc
	} else {
		return countRetires(
			alTail(fs),
			func() any {
				__xar_m := alHead(fs)
				if _, ok := __xar_m.(FRetireConnId); ok {
					return alWrap((acc + 1))
				}
				return acc
			}(),
		)
	}
}

// Queue RETIRE_CONNECTION_ID frames for sequence numbers retired by retire_prior_to.
// local
func queueRetires(c QConn, seqs []int64) QConn {
	if (seqs == nil) {
		return c
	} else {
		return queueRetires(queueFrame(c, 2, FRetireConnId{Seq: alHead(seqs)}), alTail(seqs))
	}
}

// Validate and apply a peer NEW_CONNECTION_ID frame (RFC 9000 Section 19.15), capping queued retires at 8.
// local
func onNewConnId(c QConn, seq int64, ret int64, cid string, tok string) QConn {
	if ((seq < 1) ||
		(ret < 0) ||
		(ret > seq) ||
		(alLen(cid) < 1) ||
		(alLen(cid) > 20) ||
		(!(alLen(tok) == 16))) {
		return fail(c, 7, "invalid NEW_CONNECTION_ID")
	} else {
		r := qcc.cidsOnPeerNew(qconnCids(c), qconnDcid(c), seq, ret, cid, tok)
		rseqs := alTail(alTail(r))
		c1 := qconnWithDcid(qconnWithCids(c, alHead(r)), alHead(alTail(r)))
		if (alWrap((countRetires(qspacePending(qconnSp2(c1)), 0) + alLen(rseqs))) > 8) {
			return fail(c1, 9, "CONNECTION_ID_LIMIT_ERROR")
		} else {
			return queueRetires(c1, rseqs)
		}
	}
}

// Process an application-space-only frame.
// local
func onAppFrame(c QConn, f QFrame) QConn {
	__xar_m := f
	if __xar_v, ok := __xar_m.(FStream); ok {
		sid := __xar_v.Sid
		_ = sid
		off := __xar_v.Off
		_ = off
		d := __xar_v.Data
		_ = d
		fin := __xar_v.Fin
		_ = fin
		c1 := checkPartFrame(c, nil, sid, "STREAM")
		if (alTruthy(connDone(c1)) || (!(alHas(qconnStreams(c1), sid)))) {
			return c1
		} else {
			return streamRx(c1, sid, off, d, fin)
		}
	}
	if __xar_v, ok := __xar_m.(FResetStream); ok {
		sid := __xar_v.Sid
		_ = sid
		code := __xar_v.Code
		_ = code
		final := __xar_v.Final
		_ = final
		return onReset(c, sid, code, final)
	}
	if __xar_v, ok := __xar_m.(FStopSending); ok {
		sid := __xar_v.Sid
		_ = sid
		code := __xar_v.Code
		_ = code
		c1 := checkPartFrame(c, true, sid, "STOP_SENDING")
		if alTruthy(connDone(c1)) {
			return c1
		} else {
			return resetLocal(c1, sid, code)
		}
	}
	if __xar_v, ok := __xar_m.(FMaxData); ok {
		n := __xar_v.Limit
		_ = n
		fl := qconnFlow(c)
		if (n <= qflowPeerMaxData(fl)) {
			return c
		} else {
			return enqueueAll(qconnWithFlow(c, qflowWithPeerMaxData(fl, n)), mapKeys(qconnStreams(c)))
		}
	}
	if __xar_v, ok := __xar_m.(FMaxStreamData); ok {
		sid := __xar_v.Sid
		_ = sid
		n := __xar_v.Limit
		_ = n
		c1 := checkPartFrame(c, true, sid, "MAX_STREAM_DATA")
		if alTruthy(connDone(c1)) {
			return c1
		} else {
			return onMaxStreamData(c1, sid, n)
		}
	}
	if __xar_v, ok := __xar_m.(FMaxStreams); ok {
		bidi := __xar_v.Bidi
		_ = bidi
		n := __xar_v.Limit
		_ = n
		fl := qconnFlow(c)
		lim := imin(n, maxStreamCount())
		return qconnWithFlow(
			c,
			func() any { if alTruthy(bidi) { return qflowWithPeerMaxBidi(fl, imax(lim, qflowPeerMaxBidi(fl))) }; return qflowWithPeerMaxUni(fl, imax(lim, qflowPeerMaxUni(fl))) }(),
		)
	}
	if __xar_v, ok := __xar_m.(FBlocked); ok {
		kind := __xar_v.Kind
		_ = kind
		sid := __xar_v.Sid
		_ = sid
		if (kind == 21) {
			return checkPartFrame(c, nil, sid, "STREAM_DATA_BLOCKED")
		} else {
			return c
		}
	}
	if __xar_v, ok := __xar_m.(FNewConnId); ok {
		seq := __xar_v.Seq
		_ = seq
		ret := __xar_v.Retire
		_ = ret
		cid := __xar_v.Cid
		_ = cid
		tok := __xar_v.Token
		_ = tok
		return onNewConnId(c, seq, ret, cid, tok)
	}
	if __xar_v, ok := __xar_m.(FRetireConnId); ok {
		seq := __xar_v.Seq
		_ = seq
		r := qcc.cidsRetireLocal(qconnCids(c), seq)
		if (!(alTail(r) == 0)) {
			return fail(c, 10, "invalid RETIRE_CONNECTION_ID")
		} else {
			return qconnWithCids(c, alHead(r))
		}
	}
	if __xar_v, ok := __xar_m.(FPathChallenge); ok {
		d := __xar_v.Data
		_ = d
		return onPathChallenge(c, d)
	}
	if __xar_v, ok := __xar_m.(FPathResponse); ok {
		d := __xar_v.Data
		_ = d
		ch := qcc.qpathChallenge(qconnPath(c))
		if ((alLen(ch) > 0) && alTruthy(ctEq(d, ch))) {
			return qconnWithPath(c, qcc.pathClear(qconnPath(c)))
		} else {
			return c
		}
	}
	if _, ok := __xar_m.(FNewToken); ok {
		if alTruthy(qconnClient(c)) {
			return c
		} else {
			return fail(c, 10, "NEW_TOKEN from client")
		}
	}
	if _, ok := __xar_m.(FHandshakeDone); ok {
		if alTruthy(qconnClient(c)) {
			return qconnWithDiscard(c, (qconnDiscard(c) | 2))
		} else {
			return fail(c, 10, "HANDSHAKE_DONE from client")
		}
	}
	return c
}

// Process one frame from space i.
// local
func onFrame(c QConn, i int64, f QFrame, now int64) QConn {
	__xar_m := f
	if _, ok := __xar_m.(FPadding); ok {
		return c
	}
	if _, ok := __xar_m.(FPing); ok {
		return c
	}
	if __xar_v, ok := __xar_m.(FAck); ok {
		rs := __xar_v.Ranges
		_ = rs
		return onAck(c, i, rs, now)
	}
	if __xar_v, ok := __xar_m.(FCrypto); ok {
		off := __xar_v.Off
		_ = off
		d := __xar_v.Data
		_ = d
		return onCrypto(c, i, off, d)
	}
	if __xar_v, ok := __xar_m.(FConnClose); ok {
		app := __xar_v.App
		_ = app
		code := __xar_v.Code
		_ = code
		if (alTruthy(app) && (i < 2)) {
			return fail(c, 10, "application CONNECTION_CLOSE in handshake space")
		} else {
			return qconnWithPeerCode(qconnWithState(c, 3), code)
		}
	}
	if (i < 2) {
		return fail(c, 10, "frame not permitted in handshake space")
	} else {
		return onAppFrame(c, f)
	}
}

// Process frames in order until an error or close.
// local
func framesLoop(c QConn, i int64, fs []QFrame, now int64) QConn {
	if ((fs == nil) || alTruthy(connDone(c))) {
		return c
	} else {
		return framesLoop(onFrame(c, i, alHead(fs), now), i, alTail(fs), now)
	}
}

// Record an authenticated packet and process its frames; a server treats an authenticated Handshake
// packet as client address validation (RFC 9000 Section 8.1). Set reserved bits are PROTOCOL_VIOLATION
// and a duplicate is only re-acknowledged when it is ack-eliciting and not below the replay floor.
// local
func acceptPacket(c QConn, i int64, h QHdr, up QPacket, now int64) QConn {
	sp := cspace(c, i)
	pn := qpacketPn(up)
	fs := quicDecodeFrames(qpacketPayload(up))
	if alTruthy(reservedSet(qhdrLong(h), qpacketFirst(up))) {
		return fail(c, 10, "reserved header bits set")
	} else if alTruthy(quicPnWindowDup(qspaceRxRanges(sp), qspaceRxFloor(sp), pn)) {
		if ((pn >= qspaceRxFloor(sp)) && (!(fs == nil)) && alTruthy(framesEliciting(fs))) {
			return cset(c, i, qspaceWithAckPending(sp, true))
		} else {
			return c
		}
	} else if (fs == nil) {
		return fail(c, 7, "frame encoding error")
	} else {
		win := quicPnWindowAdd(qspaceRxRanges(sp), qspaceRxFloor(sp), pn)
		sp2 := qspaceWithAckPending(
			qspaceWithLargestRx(
				qspaceWithRxFloor(qspaceWithRxRanges(sp, alHead(win)), alTail(win)),
				imax(pn, qspaceLargestRx(sp)),
			),
			alOr(qspaceAckPending(sp), func() any { return framesEliciting(fs) }),
		)
		c1 := cset(c, i, sp2)
		c2 := func() any { if (alTruthy(qconnClient(c1)) && (i < 2) && alEqual(qconnDcid(c1), qconnOdcid(c1))) { return qconnWithDcid(c1, qhdrScid(h)) }; return c1 }()
		cnt := qconnCnt(c2)
		c3 := qconnWithLastRx(qconnWithCnt(c2, qcntWithRecv(cnt, alWrap((qcntRecv(cnt) + 1)))), now)
		c3v := func() any { if (i == 1) { return qconnWithValidated(c3, true) }; return c3 }()
		c4 := framesLoop(c3v, i, fs, now)
		if ((!alTruthy(qconnClient(c4))) && (i == 1) && alTruthy(keysOk(qspaceTx(qconnSp0(c4))))) {
			return discardSpace(c4, 0)
		} else {
			return c4
		}
	}
}

// Rotate local 1-RTT write SecretSlots to the next key phase, preserving the header protection key.
// local
func rotateTxKeys(c QConn) QConn {
	return qconnWithKu(c, qtx.skuRotateTxBang(qconnKu(c), qspaceNextPn(qconnSp2(c))))
}

// Clear and wipe expired previous-phase 1-RTT receive SecretSlot once the 3-PTO window elapses (RFC 9001 Section 6.5).
// local
func expirePrevKu(c QConn, now int64) QConn {
	exp := qconnKuPrevExp(c)
	if ((exp >= 0) && (now >= exp)) {
		return qconnWithKuPrevExp(qconnWithKu(c, qtx.skuClearPrevBang(qconnKu(c))), -1)
	} else {
		return c
	}
}

// Commit a verified 1-RTT SecretSlot Key Update result (status 1 or 2) after state, reserved-bit and dup-PN checks.
// local
func commit1rttKu(c QConn, res qtx.Skuopenres, st int64, ku2 qtx.Qslotku, now int64) QConn {
	if (st == 1) {
		if (qtx.qslotkuFirstRxPn(ku2) == qtx.qslotkuFirstRxPn(qconnKu(c))) {
			return c
		} else {
			return qconnWithKu(c, ku2)
		}
	} else {
		exp := fxSatAdd(now, fxSatMulPos(3, imax(0, qtx.ptoDeadlineVal(0, true, qconnCc(c), 2))))
		return qconnWithKuPrevExp(
			qconnWithKu(
				c,
				qtx.skuCommitRxBang(
					ku2,
					qtx.skuopenresPn(res),
					qtx.skuopenresRotateTx(res),
					qspaceNextPn(qconnSp2(c)),
				),
			),
			exp,
		)
	}
}

// Count a 1-RTT authentication failure; reaching the integrity limit is AEAD_LIMIT_REACHED (RFC 9001 Section 6.6).
// local
func openFailed(c QConn, ku2 qtx.Qslotku) QConn {
	c1 := qconnWithKu(c, ku2)
	if (qtx.qslotkuRxFails(ku2) >= qtx.qslotkuIntegLimit(ku2)) {
		return fail(c1, 15, "AEAD_LIMIT_REACHED")
	} else {
		return c1
	}
}

// Unprotect a 1-RTT packet with SecretSlot RFC 9001 Section 6 Key Update, Section 6.4/6.5 bounded prev-phase keys,
// and Section 6.6 AEAD integrity limit enforcement (AEAD_LIMIT_REACHED = 0x0f).
// local
func on1rttPacket(c0 QConn, pkt string, h QHdr, now int64) QConn {
	c := expirePrevKu(c0, now)
	sp := qconnSp2(c)
	res := qtx.skuUnprotect1rtt(qconnKu(c), pkt, qhdrPnoff(h), qhdrEnd(h), qspaceLargestRx(sp))
	st := qtx.skuopenresStatus(res)
	ku2 := qtx.skuopenresKu(res)
	if (st == 0) {
		return openFailed(c, ku2)
	} else if ((st == 2) && (!(qconnState(c) == 1))) {
		return fail(c, 14, "KEY_UPDATE_ERROR")
	} else if ((st == 2) && alTruthy(reservedSet(nil, qtx.skuopenresB0(res)))) {
		return fail(c, 10, "reserved header bits set")
	} else if ((st == 2) &&
		alTruthy(quicPnWindowDup(qspaceRxRanges(sp), qspaceRxFloor(sp), qtx.skuopenresPn(res)))) {
		return c
	} else {
		return acceptPacket(
			commit1rttKu(c, res, st, ku2, now),
			2,
			h,
			makeQpacket(qtx.skuopenresPn(res), qtx.skuopenresPayload(res), qtx.skuopenresB0(res)),
			now,
		)
	}
}

// Total bytes currently held in pre-authentication early 1-RTT packet buffer.
// local
func listByteSum(xs []string, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else {
		return listByteSum(alTail(xs), alWrap((acc + alLen(alHead(xs)))))
	}
}

// Decrypt and process one packet (pkt starts at the packet; h parsed from it); a client drops server
// Initials with a non-empty token (RFC 9000 Section 17.2.2).
// local
func onPacket(c QConn, pkt string, h QHdr, now int64) QConn {
	i := func() any {
		if (!alTruthy(qhdrLong(h))) {
			return 2
		} else if (qhdrPtype(h) == 0) {
			return 0
		} else if (qhdrPtype(h) == 2) {
			return 1
		} else {
			return -1
		}
	}()
	dcid := qhdrDcid(h)
	dcidOk := alOr(
		qcc.cidsHasLocal(qconnCids(c), dcid),
		func() any {
			return ((!alTruthy(qconnClient(c))) && (i < 2) && alEqual(dcid, qconnOdcid(c)))
		},
	)
	if ((i < 0) ||
		(!alTruthy(dcidOk)) ||
		(alTruthy(qconnClient(c)) && (i == 0) && (alLen(qhdrToken(h)) > 0))) {
		return c
	} else {
		sp := cspace(c, i)
		if ((i == 2) && (!alTruthy(qconnClient(c))) && (qconnState(c) == 0)) {
			if ((alLen(qconnEarly(c)) < 16) &&
				(alLen(pkt) <= 1500) &&
				(alWrap((listByteSum(qconnEarly(c), 0) + alLen(pkt))) <= 16384)) {
				return qconnWithEarly(c, append(qconnEarly(c), []any{pkt}))
			} else {
				return c
			}
		} else if ((i == 2) && alTruthy(qtx.skuLiveP(qconnKu(c)))) {
			return on1rttPacket(c, pkt, h, now)
		} else if alTruthy(keysOk(qspaceRx(sp))) {
			up := unprotectAny(qhsCipher(qconnHs(c)), pkt, h, qspaceRx(sp), qspaceLargestRx(sp))
			if (up == nil) {
				return c
			} else {
				return acceptPacket(c, i, h, up, now)
			}
		} else {
			return c
		}
	}
}

// Server: 1-RTT packets that arrived before the handshake completed.
// local
func replayEarly(c QConn, xs []string, now int64) QConn {
	if ((xs == nil) || alTruthy(connDone(c))) {
		return c
	} else {
		h := quicParseHeader(alHead(xs), 8)
		return replayEarly(
			func() any { if (h == nil) { return c }; return onPacket(c, alHead(xs), h, now) }(),
			alTail(xs),
			now,
		)
	}
}

// Process every coalesced packet in a datagram; a packet that would not advance strictly past its
// packet number offset (or past the datagram) ends processing, so the loop always terminates.
// local
func pktLoop(c QConn, d string, now int64) QConn {
	if ((alLen(d) == 0) || alTruthy(connDone(c))) {
		return c
	} else {
		h := quicParseHeader(d, 8)
		if (h == nil) {
			return c
		} else {
			end := qhdrEnd(h)
			if ((end <= qhdrPnoff(h)) || (end <= 0) || (end > alLen(d))) {
				return c
			} else {
				return pktLoop(onPacket(c, alSub(d, 0, end), h, now), alSub(d, end, alLen(d)), now)
			}
		}
	}
}

// Find a PATH_RESPONSE matching want in fs.
// local
func hasPathResp(fs []QFrame, want string) bool {
	return ((!(fs == nil)) &&
		(alTruthy(func() any {
				__xar_m := alHead(fs)
				if __xar_v, ok := __xar_m.(FPathResponse); ok {
					d := __xar_v.Data
					_ = d
					return ctEq(d, want)
				}
				return nil
			}()) ||
			alTruthy(hasPathResp(alTail(fs), want))))
}

// Extract the first PATH_CHALLENGE token in fs, or "".
// local
func firstPathChal(fs []QFrame) string {
	if (fs == nil) {
		return ""
	} else {
		__xar_m := alHead(fs)
		if __xar_v, ok := __xar_m.(FPathChallenge); ok {
			d := __xar_v.Data
			_ = d
			return d
		}
		return firstPathChal(alTail(fs))
	}
}

// Handle an authenticated 1-RTT datagram from a new peer address (RFC 9000 Section 9):
// drop unauthenticated or replayed (duplicate PN) packets before touching candidate state, promote on
// matching PATH_RESPONSE (resetting CC/RTT on IP change per Section 9.4), else probe padded to 1200 B
// when the 3x anti-amplification budget allows (RFC 9000 Section 8.2.1).
// local
func onMigDgram(c QConn, d string, ip string, port int64, now int64) QConn {
	if (!(qconnState(c) == 1)) {
		return c
	} else {
		h := quicParseHeader(d, 8)
		if ((h == nil) ||
			alTruthy(qhdrLong(h)) ||
			(!(alTruthy(qcc.cidsHasLocal(qconnCids(c), qhdrDcid(h))))) ||
			(!alTruthy(qtx.skuLiveP(qconnKu(c))))) {
			return c
		} else {
			cEx := expirePrevKu(c, now)
			sp2 := qconnSp2(cEx)
			res := qtx.skuUnprotect1rtt(qconnKu(cEx), d, qhdrPnoff(h), qhdrEnd(h), qspaceLargestRx(sp2))
			st := qtx.skuopenresStatus(res)
			ku2 := qtx.skuopenresKu(res)
			if (st == 0) {
				return openFailed(cEx, ku2)
			} else if alTruthy(reservedSet(nil, qtx.skuopenresB0(res))) {
				return fail(cEx, 10, "reserved header bits set")
			} else if alTruthy(quicPnWindowDup(qspaceRxRanges(sp2), qspaceRxFloor(sp2), qtx.skuopenresPn(res))) {
				return cEx
			} else {
				up := makeQpacket(qtx.skuopenresPn(res), qtx.skuopenresPayload(res), qtx.skuopenresB0(res))
				fs := quicDecodeFrames(qpacketPayload(up))
				if (fs == nil) {
					return fail(cEx, 7, "frame encoding error")
				} else {
					c0 := commit1rttKu(cEx, res, st, ku2, now)
					sp2b := qconnSp2(c0)
					p0 := qconnPath(c0)
					if (alEqual(ip, qcc.qpathIp(p0)) &&
						(port == qcc.qpathPort(p0)) &&
						(alLen(qcc.qpathChallenge(p0)) > 0) &&
						alTruthy(hasPathResp(fs, qcc.qpathChallenge(p0)))) {
						c1 := qconnWithCc(c0, qcc.cubicOnPathChange(qconnCc(c0), qconnIp(c0), ip))
						return acceptPacket(
							qconnWithPath(qconnWithPort(qconnWithIp(c1, ip), port), qcc.pathClear(p0)),
							2,
							h,
							up,
							now,
						)
					} else {
						p1 := qcc.pathStartProbe(p0, ip, port, alLen(d), now)
						rchal := firstPathChal(fs)
						pfs := func() any { if (alLen(rchal) > 0) { return []any{FPathResponse{Data: rchal}, FPathChallenge{Data: qcc.qpathChallenge(p1)}} }; return []any{FPathChallenge{Data: qcc.qpathChallenge(p1)}} }()
						kuM := qconnKu(c0)
						canSeal := (qtx.qslotkuTxPkts(kuM) < alWrap((qtx.qslotkuConfLimit(kuM) - 1)))
						pn := qspaceNextPn(sp2b)
						pr := func() any {
							if alTruthy(canSeal) {
								return qtx.skuMigFinishProbe(
									p1,
									kuM,
									qconnDcid(c0),
									pn,
									qspaceLargestAcked(sp2b),
									quicEncodeFrames(pfs),
								)
							} else {
								return alCons(p1, nil)
							}
						}()
						c1 := func() any { if alTruthy(alTail(pr)) { return qconnWithKu(cset(c0, 2, qspaceWithNextPn(sp2b, alWrap((pn + 1)))), qtx.skuIncTxPkts(kuM)) }; return c0 }()
						return acceptPacket(qconnWithPath(c1, alHead(pr)), 2, h, up, now)
					}
				}
			}
		}
	}
}

// Entry point for a datagram from the network; closing connections answer with CONNECTION_CLOSE.
// local
func onDgram(c QConn, d string, ip string, port int64, now int64) QConn {
	if (!(alEqual(ip, qconnIp(c)) && (port == qconnPort(c)))) {
		return onMigDgram(c, d, ip, port, now)
	} else if (qconnState(c) == 2) {
		c1 := qconnWithRxBytes(c, alWrap((qconnRxBytes(c) + alLen(d))))
		if (qconnCloseResends(c1) < 3) {
			return qconnWithCloseDue(c1, true)
		} else {
			return c1
		}
	} else if (qconnState(c) == 3) {
		return c
	} else {
		c0 := func() any { if alTruthy(qconnValidated(c)) { return c }; return qconnWithRxBytes(c, alWrap((qconnRxBytes(c) + alLen(d)))) }()
		c1 := pktLoop(c0, d, now)
		if ((qconnState(c1) == 1) && (!alTruthy(qconnClient(c1))) && (!(qconnEarly(c1) == nil))) {
			return replayEarly(qconnWithEarly(c1, nil), qconnEarly(c1), now)
		} else {
			return c1
		}
	}
}

// Process a batch of datagrams returned by udp-recv-batch.
// local
func onDgrams(c QConn, ds []struct{ Head string; Tail struct{ Head string; Tail []int64 } }, now int64) QConn {
	if (ds == nil) {
		return c
	} else {
		it := alHead(ds)
		return onDgrams(
			onDgram(c, alHead(it), alHead(alTail(it)), alHead(alTail(alTail(it))), now),
			alTail(ds),
			now,
		)
	}
}

// Build a fresh offline connection for deterministic quic-debug-* test hooks.
// local
func debugConn(client bool, ip string, port int64, cfg QuicConfig, seed string) QConn {
	return newConn(
		client,
		-1,
		ip,
		port,
		"peerscid",
		"ourscid1",
		"origdcid",
		cfg,
		seed,
		0,
		nil,
		0,
		nil,
		nil,
	)
}

// Test hook: process frames as the payload of one packet in space i of a fresh connection (space 2
// starts established) and report (err-code close-space streams rx-data buffered-bytes chunks
// contiguous-offset accept-queue app-pending rx-max-data).
func quicDebugFrames(cfg QuicConfig, client bool, i int64, fs []QFrame) []int64 {
	c0 := debugConn(client, "", 0, cfg, sha256("acr_quic debug"))
	c := framesLoop(func() any { if (i == 2) { return qconnWithState(c0, 1) }; return c0 }(), i, fs, 0)
	sp := cspace(c, i)
	cr := qspaceCryptoRx(sp)
	tot := streamTotalsMap(qconnStreams(c), mapKeys(qconnStreams(c)), 0, 0, 0)
	return []any{
		qconnErrCode(c),
		closeSpace(c),
		alLen(qconnStreams(c)),
		qflowRxData(qconnFlow(c)),
		alWrap((nth(0, tot) + ckBytes(cr))),
		alWrap((nth(1, tot) + ckCount(cr))),
		alWrap((nth(2, tot) + qspaceCryptoRxOff(sp))),
		alLen(qconnNewStreams(c)),
		alLen(qspacePending(qconnSp2(c))),
		qflowRxMaxData(qconnFlow(c)),
	}
}

// Test hook: abort (twice when abort, taking in-order then out-of-order STREAM data in between) bidi stream 0 of a fresh
// client, its "GET" request buffered or sent with FIN (sent), then consume n bytes; return the frames queued for 1-RTT.
func quicDebugAbort(cfg QuicConfig, sent bool, abort bool, n int64) []QFrame {
	st := qstreamWithTxFin(newStream(0, 65536, 65536), true)
	c0 := putStream(
		qconnWithState(debugConn(true, "", 0, cfg, sha256("acr_quic debug")), 1),
		func() any { if alTruthy(sent) { return qstreamWithTxFinSent(qstreamWithTxOff(st, 3), true) }; return qtx.streamAppendTx(st, "GET", true) }(),
	)
	c1 := func() any {
		if alTruthy(abort) {
			return abortStream(
				streamRx(streamRx(abortStream(c0, 0, 268), 0, 0, "ab", nil), 0, 10, "xy", nil),
				0,
				268,
			)
		} else {
			return c0
		}
	}()
	return qspacePending(qconnSp2(func() any { if alHas(qconnStreams(c1), 0) { return consumeCredit(c1, alGet(qconnStreams(c1), 0), n) }; return c1 }()))
}

// Feed datagrams into conn (from its peer address) one at a time, recording (err-code ack-pending recv)
// after each and clearing ack-pending as a flush would.
// local
func debugDgramsLoop(c QConn, i int64, ds []string, acc [][]int64) [][]int64 {
	if (ds == nil) {
		return reverse(acc)
	} else {
		c1 := onDgram(c, alHead(ds), qconnIp(c), qconnPort(c), 0)
		sp := cspace(c1, i)
		return debugDgramsLoop(
			cset(c1, i, qspaceWithAckPending(sp, nil)),
			i,
			alTail(ds),
			alCons([]any{
				qconnErrCode(c1),
				func() any { if alTruthy(qspaceAckPending(sp)) { return 1 }; return 0 }(),
				qcntRecv(qconnCnt(c1)),
			}, acc),
		)
	}
}

// Test hook: run raw datagrams through the receive path of a fresh connection (scid "ourscid1",
// original DCID "origdcid", Initial keys only) and report (err-code ack-pending recv-count) of space i
// after each datagram.
func quicDebugDgrams(cfg QuicConfig, client bool, i int64, ds []string) [][]int64 {
	return debugDgramsLoop(debugConn(client, "", 0, cfg, sha256("acr_quic debug")), i, ds, nil)
}

// Packets pn, pn+step, ... below hi added to st: packet pn has 1000 + 50 * (pn mod 5) bytes, was sent at
// time 10 + pn and carries MAX_DATA pn.
// local
func debugSent(pn int64, hi int64, step int64, st Senttree[QFrame]) Senttree[QFrame] {
	if (pn >= hi) {
		return st
	} else {
		return debugSent(
			alWrap((pn + step)),
			hi,
			step,
			snPut(
				st,
				makeQsent(
					pn,
					alWrap((10 + pn)),
					alWrap((1000 + alWrap((50 * alMod(pn, 5))))),
					[]any{FMaxData{Limit: pn}},
				),
			),
		)
	}
}

// Order-sensitive digest of queued MAX_DATA frames: the sum of (position + 1) * limit.
// local
func pendingDigest(fs []QFrame, i int64, acc int64) int64 {
	if (fs == nil) {
		return acc
	} else {
		return pendingDigest(
			alTail(fs),
			alWrap((i + 1)),
			func() any {
				__xar_m := alHead(fs)
				if __xar_v, ok := __xar_m.(FMaxData); ok {
					v := __xar_v.Limit
					_ = v
					return alWrap((acc + alWrap((alWrap((i + 1)) * v))))
				}
				return acc
			}(),
		)
	}
}

// Run k PTO expiries.
// local
func debugPtos(c QConn, k int64) QConn {
	if (k <= 0) {
		return c
	} else {
		return debugPtos(onPto(c), alWrap((k - 1)))
	}
}

// Test hook: feed an ACK into an established connection with n/step packets in flight, then run PTOs.
func quicDebugAcks(cfg QuicConfig, n int64, step int64, fs []QFrame, now int64, ptos int64) []int64 {
	sec := sha256("acr_quic debug acks")
	c0 := qconnWithKu(
		qconnWithState(debugConn(nil, "", 0, cfg, sha256("acr_quic debug")), 1),
		qtx.skuInit(qc.cipherChacha20Poly1305(), sec, sec),
	)
	sp := cspace(c0, 2)
	sent := debugSent(0, n, imax(step, 1), sntip())
	c1 := qconnWithCc(
		cset(c0, 2, qspaceWithNextPn(qspaceWithSent(sp, sent), n)),
		qcongWithBif(qconnCc(c0), sentBytes(snAll(sent, nil), 0)),
	)
	c := debugPtos(framesLoop(c1, 2, fs, now), ptos)
	sp2 := cspace(c, 2)
	left := snAll(qspaceSent(sp2), nil)
	ptoDl := ptoDeadline(c, 2)
	_w := qtx.skuWipeBang(qconnKu(c))
	return []any{
		qconnErrCode(c),
		alLen(left),
		qcongBif(qconnCc(c)),
		qspaceLargestAcked(sp2),
		qcongCwnd(qconnCc(c)),
		qcntLost(qconnCnt(c)),
		alLen(qspacePending(sp2)),
		pnSum(left, 0),
		lossDeadline(c, 2),
		ptoDl,
		pendingDigest(qspacePending(sp2), 0, 0),
	}
}

// Feed (dgram . (ip . port)) migration test datagrams into c.
// local
func debugMigLoop(c QConn, ds []struct{ Head string; Tail struct{ Head string; Tail int64 } }, now int64) QConn {
	if (ds == nil) {
		return c
	} else {
		x := alHead(ds)
		return debugMigLoop(
			onDgram(c, alHead(x), alHead(alTail(x)), alTail(alTail(x)), now),
			alTail(ds),
			alWrap((now + 1000)),
		)
	}
}

// Test hook: run 1-RTT migration on a seeded path; return (ip port cwnd srtt challenge probe-len).
func quicDebugMig(cfg QuicConfig, seed string, ds []struct{ Head string; Tail struct{ Head string; Tail int64 } }) []string {
	sec := sha256("acr_quic debug mig")
	cc0 := qcongWithSrtt(qcongWithCwnd(qcc.cubicNewCong(), 60000), 20000000)
	c00 := debugConn(nil, "10.0.0.1", 4433, cfg, seed)
	c0 := qconnWithHs(
		qconnWithCc(
			qconnWithKu(qconnWithState(c00, 1), qtx.skuInit(qc.cipherChacha20Poly1305(), sec, sec)),
			cc0,
		),
		qhsWithCipher(qconnHs(c00), qc.cipherChacha20Poly1305()),
	)
	c := debugMigLoop(c0, ds, 1000)
	_w := qtx.skuWipeBang(qconnKu(c))
	return []any{
		qconnIp(c),
		alStr(qconnPort(c)),
		alStr(qcongCwnd(qconnCc(c))),
		alStr(qcongSrtt(qconnCc(c))),
		qcc.qpathChallenge(qconnPath(c)),
		alStr(alLen(qcc.qpathProbe(qconnPath(c)))),
	}
}

// Test hook: exercise 1-RTT Key Update, migration AEAD limits, build-packet short-circuit, and MTU cap.
func quicDebugKu(cfg QuicConfig, cipher int64, txSec string, rxSec string, st0 int64, integLim int64, confLim int64, mode int64, ds []struct{ Head string; Tail struct{ Head string; Tail int64 } }) []int64 {
	ku0 := qtx.qslotkuWithConfLimit(
		qtx.qslotkuWithIntegLimit(qtx.skuInit(cipher, txSec, rxSec), integLim),
		confLim,
	)
	c00 := debugConn((st0 == 0), "10.0.0.1", 4433, cfg, sha256("debug-ku"))
	c0 := qconnWithFlow(
		qconnWithKu(qconnWithHs(qconnWithState(c00, st0), qhsWithCipher(qconnHs(c00), cipher)), ku0),
		qflowWithPeerMaxUdp(qflowWithPeerMaxData(qconnFlow(c00), 65536), 65527),
	)
	res := func() any {
		if (mode == 0) {
			return alCons(debugMigLoop(c0, ds, 1000), "")
		} else if (mode == 1) {
			return buildPacket(qconnWithKu(c0, qtx.qslotkuWithTxPkts(ku0, confLim)), 2, []any{FPing{}}, 1000)
		} else {
			c1 := qconnWithSendq(
				putStream(c0, qtx.streamAppendTx(newStream(1, 65536, 65536), zeros(2000), nil)),
				[]any{1},
			)
			np := nextPacket(c1, 2)
			return buildPacket(alHead(np), 2, alTail(np), 1000)
		}
	}()
	ku := qconnKu(alHead(res))
	out := []any{
		qconnErrCode(alHead(res)),
		qtx.qslotkuRxPhase(ku),
		qtx.qslotkuTxPhase(ku),
		qtx.qslotkuUpdates(ku),
		qtx.qslotkuRxFails(ku),
		qtx.qslotkuTxPkts(ku),
		qspaceNextPn(qconnSp2(alHead(res))),
		alLen(alTail(res)),
	}
	_w := qtx.skuWipeBang(ku)
	return out
}

// ACK frame for the received ranges of a space.
// local
func makeAck(sp QSpace) QFrame {
	return FAck{Delay: 0, Ranges: takeRanges(qspaceRxRanges(sp), 16, nil)}
}

// Take queued frames in order while they fit in room bytes; returns (taken-reversed . rest).
// local
func takePending(fs []QFrame, room int64, acc []QFrame) struct{ Head []QFrame; Tail []QFrame } {
	if (fs == nil) {
		return struct{ Head []QFrame; Tail []QFrame }{Head: acc, Tail: nil}
	} else {
		n := alLen(quicEncodeFrame(alHead(fs)))
		if (n > room) {
			return struct{ Head []QFrame; Tail []QFrame }{Head: acc, Tail: fs}
		} else {
			return takePending(alTail(fs), alWrap((room - n)), alCons(alHead(fs), acc))
		}
	}
}

// Pack STREAM frames round-robin; blocked streams rejoin on MAX_DATA or MAX_STREAM_DATA.
// local
func fillStreams(c QConn, room int64, acc []QFrame, tries int64) struct{ Head QConn; Tail []QFrame } {
	q := qconnSendq(c)
	if ((q == nil) || (room < 48) || (tries > 64)) {
		return struct{ Head QConn; Tail []QFrame }{Head: c, Tail: acc}
	} else {
		sid := alHead(q)
		rest := alTail(q)
		if (!(alHas(qconnStreams(c), sid))) {
			return fillStreams(qconnWithSendq(c, rest), room, acc, tries)
		} else {
			fs := qtx.fillOneStream(alGet(qconnStreams(c), sid), qconnFlow(c), sid, room)
			if (!alTruthy(qtx.fillstepOk(fs))) {
				return fillStreams(qconnWithSendq(c, rest), room, acc, alWrap((tries + 1)))
			} else {
				nq := func() any { if alTruthy(qtx.fillstepMore(fs)) { return append(rest, []any{sid}) }; return rest }()
				c1 := qconnWithFlow(qconnWithSendq(putStream(c, qtx.fillstepSt(fs)), nq), qtx.fillstepFl(fs))
				c2 := func() any { if alTruthy(qtx.fillstepFin(fs)) { return maybeGc(c1, sid) }; return c1 }()
				return fillStreams(
					c2,
					alWrap((room - qtx.fillstepUsed(fs))),
					alCons(FStream{Sid: sid, Off: qtx.fillstepOff(fs), Data: qtx.fillstepData(fs), Fin: qtx.fillstepFin(fs)}, acc),
					tries,
				)
			}
		}
	}
}

// Choose the frames of the next packet in space i: ACK first, then queued frames, then stream data,
// with ack-eliciting content limited by the congestion window unless PTO probes are owed.
// local
func nextPacket(c QConn, i int64) struct{ Head QConn; Tail []QFrame } {
	sp := cspace(c, i)
	cc := qconnCc(c)
	ack := func() any { if alTruthy(qspaceAckPending(sp)) { return []any{makeAck(sp)} }; return nil }()
	baseRoom := func() any { if (i == 2) { return qtx.appFrameRoom(quicconfigMaxDgram(qconnCfg(c)), qflowPeerMaxUdp(qconnFlow(c))) }; return 1080 }()
	room := alWrap((baseRoom - func() any { if (ack == nil) { return 0 }; return alLen(quicEncodeFrame(alHead(ack))) }()))
	can := ((qcongProbes(cc) > 0) || (alWrap((qcongBif(cc) + 1200)) <= qcongCwnd(cc)))
	tp := func() any { if ((!alTruthy(can)) || (qspacePending(sp) == nil)) { return alCons(nil, qspacePending(sp)) }; return takePending(qspacePending(sp), room, nil) }()
	taken := alHead(tp)
	c0 := func() any { if ((ack == nil) && (taken == nil)) { return c }; return cset(c, i, qspaceWithPending(qspaceWithAckPending(sp, nil), alTail(tp))) }()
	dpr := countPathResps(taken, 0)
	c1 := func() any { if (dpr > 0) { return qconnWithPathResps(c0, imax(0, alWrap((qconnPathResps(c0) - dpr)))) }; return c0 }()
	fr := func() any {
		if (alTruthy(can) && (i == 2) && (qconnState(c) == 1) && (!(qconnSendq(c1) == nil))) {
			return fillStreams(
				c1,
				alWrap((room - func() any { if (taken == nil) { return 0 }; return alLen(quicEncodeFrames(taken)) }())),
				nil,
				0,
			)
		} else {
			return alCons(c1, nil)
		}
	}()
	return struct{ Head QConn; Tail []QFrame }{Head: alHead(fr), Tail: append(ack, reverse(taken), reverse(alTail(fr)))}
}

// True when fs contains PATH_CHALLENGE or PATH_RESPONSE (must be padded to 1200 B per RFC 9000 Section 8.2.1).
// local
func hasPathFrame(fs []QFrame) bool {
	if (fs == nil) {
		return nil
	} else {
		__xar_m := alHead(fs)
		if _, ok := __xar_m.(FPathChallenge); ok {
			return true
		}
		if _, ok := __xar_m.(FPathResponse); ok {
			return true
		}
		return hasPathFrame(alTail(fs))
	}
}

// Protect frames as the next packet of space i (reserving 1 packet for terminal close at conf-limit - 1)
// and flag client Initial discard upon sending the first Handshake packet (RFC 9001 Section 4.9.1).
// local
func buildPacket(c0 QConn, i int64, fs []QFrame, now int64) struct{ Head QConn; Tail string } {
	ku0 := qconnKu(c0)
	c := func() any { if ((i == 2) && (qtx.qslotkuTxPkts(ku0) >= alWrap((qtx.qslotkuConfLimit(ku0) - 1)))) { return func() any { if alTruthy(qtx.skuCanInitiate(ku0, qspaceLargestAcked(qconnSp2(c0)))) { return rotateTxKeys(c0) }; return fail(c0, 15, "AEAD_LIMIT_REACHED") }() }; return c0 }()
	if alTruthy(connDone(c)) {
		return struct{ Head QConn; Tail string }{Head: c, Tail: ""}
	} else {
		sp := cspace(c, i)
		pn := qspaceNextPn(sp)
		elic := framesEliciting(fs)
		tx := qspaceTx(sp)
		rawFs := quicEncodeFrames(fs)
		pkt := func() any {
			if (i == 2) {
				return qtx.skuProtect1rtt(
					qconnKu(c),
					qconnDcid(c),
					pn,
					qspaceLargestAcked(sp),
					rawFs,
					alAnd(hasPathFrame(fs), func() any { return ampOk(c, 1200) }),
				)
			} else {
				return qtx.protectSpacePkt(
					i,
					qhsCipher(qconnHs(c)),
					0,
					qconnDcid(c),
					qconnScid(c),
					pn,
					qspaceLargestAcked(sp),
					rawFs,
					qkeysKey(tx),
					qkeysIv(tx),
					qkeysHp(tx),
					nil,
				)
			}
		}()
		cnt := qconnCnt(c)
		app := alAnd((i == 2), func() any { return elic })
		every := quicconfigDropEvery(qconnCfg(c))
		drop := alAnd(
			app,
			func() any {
				return ((every > 0) && (alMod(qcntAppElic(cnt), every) == alWrap((every - 1))))
			},
		)
		cc := qconnCc(c)
		sp2 := qspaceWithNextPn(
			func() any { if alTruthy(elic) { return qspaceWithSent(sp, snPut(qspaceSent(sp), makeQsent(pn, now, alLen(pkt), fs))) }; return sp }(),
			alWrap((pn + 1)),
		)
		cc2 := func() any {
			if alTruthy(elic) {
				return qcongWithProbes(
					qcongWithBif(cc, alWrap((qcongBif(cc) + alLen(pkt)))),
					imax(0, alWrap((qcongProbes(cc) - 1))),
				)
			} else {
				return cc
			}
		}()
		cnt2 := qcntWithDropped(
			qcntWithAppElic(
				qcntWithSent(cnt, alWrap((qcntSent(cnt) + 1))),
				alWrap((qcntAppElic(cnt) + func() any { if alTruthy(app) { return 1 }; return 0 }())),
			),
			alWrap((qcntDropped(cnt) + func() any { if alTruthy(drop) { return 1 }; return 0 }())),
		)
		c1 := func() any { if (i == 2) { return qconnWithKu(c, qtx.skuIncTxPkts(qconnKu(c))) }; return c }()
		c2 := func() any { if (alTruthy(qconnClient(c1)) && (i == 1) && alTruthy(keysOk(qspaceTx(qconnSp0(c1))))) { return qconnWithDiscard(c1, (qconnDiscard(c1) | 1)) }; return c1 }()
		return struct{ Head QConn; Tail string }{Head: addTx(qconnWithCnt(qconnWithCc(cset(c2, i, sp2), cc2), cnt2), alLen(pkt)), Tail: func() any { if alTruthy(drop) { return "" }; return pkt }()}
	}
}

// Transmit accumulated burst acc via GSO/sendmmsg and update QGso only when telemetry changed.
// local
// !caps: !io
func flushGso(c QConn, acc []string) QConn {
	if (acc == nil) {
		return c
	} else {
		g0 := qconnGso(c)
		g1 := qtx.txGsoSend(qconnFd(c), qconnIp(c), qconnPort(c), acc, g0)
		if (alEq(qtx.qgsoOk(g0), qtx.qgsoOk(g1)) && (qtx.qgsoBursts(g0) == qtx.qgsoBursts(g1))) {
			return c
		} else {
			return qconnWithGso(c, g1)
		}
	}
}

// Collect packets for space i up to burst cap and transmit via UDP_SEGMENT GSO with sendmmsg fallback.
// local
// !caps: !io
func flushBatch(c QConn, i int64, now int64, n int64, lim int64, acc []string) QConn {
	if ((n >= lim) ||
		alTruthy(connDone(c)) ||
		(!(alTruthy(spaceTxOk(c, i)))) ||
		(!(alTruthy(ampOk(c, maxPkt()))))) {
		return flushGso(c, acc)
	} else {
		r := nextPacket(c, i)
		fs := alTail(r)
		if (fs == nil) {
			return flushGso(alHead(r), acc)
		} else {
			bp := buildPacket(alHead(r), i, fs, now)
			return flushBatch(
				alHead(bp),
				i,
				now,
				alWrap((n + 1)),
				lim,
				func() any { if (alLen(alTail(bp)) > 0) { return alCons(alTail(bp), acc) }; return acc }(),
			)
		}
	}
}

// Send packets in space i honouring CUBIC paced burst cap and anti-amplification budget.
// local
// !caps: !io
func flushSpace(c QConn, i int64, now int64, n int64) QConn {
	if (!(alTruthy(spaceTxOk(c, i)))) {
		return c
	} else {
		return flushBatch(
			c,
			i,
			now,
			n,
			func() any { if (i == 2) { return qcc.cubicBurstCap(qconnCc(c)) }; return 16 }(),
			nil,
		)
	}
}

// Send any pending migration PATH_CHALLENGE/PATH_RESPONSE probe to the candidate peer address.
// local
// !caps: !io
func flushMigProbe(c QConn) QConn {
	p := qconnPath(c)
	pkt := qcc.qpathProbe(p)
	if (alLen(pkt) == 0) {
		return c
	} else {
		acr_net.acrUdpSendToOpt(qconnFd(c), qcc.qpathIp(p), qcc.qpathPort(p), pkt, 0)
		return qconnWithPath(c, qcc.qpathWithProbe(p, ""))
	}
}

// Discard the spaces flagged by the handshake once their final ACKs went out (no copy when none is flagged).
// local
func applyDiscards(c QConn) QConn {
	d := qconnDiscard(c)
	c1 := func() any { if ((d & 1) == 1) { return discardSpace(c, 0) }; return c }()
	c2 := func() any { if ((d & 2) == 2) { return discardSpace(c1, 1) }; return c1 }()
	if (d == 0) {
		return c
	} else {
		return qconnWithDiscard(c2, 0)
	}
}

// Transmit everything that is ready in all spaces; closing connections only repeat their close.
// local
// !caps: !io
func flush(c QConn, now int64) QConn {
	if (qconnState(c) == 3) {
		return c
	} else if (qconnState(c) == 2) {
		if (!alTruthy(qconnCloseDue(c))) {
			return c
		} else if (!(alTruthy(ampOk(c, alLen(qconnCloseDgram(c)))))) {
			return qconnWithCloseDue(c, nil)
		} else {
			acr_net.acrUdpSendToOpt(qconnFd(c), qconnIp(c), qconnPort(c), qconnCloseDgram(c), 0)
			return addTx(
				qconnWithCloseResends(qconnWithCloseDue(c, nil), alWrap((qconnCloseResends(c) + 1))),
				alLen(qconnCloseDgram(c)),
			)
		}
	} else {
		return applyDiscards(flushSpace(flushSpace(flushSpace(flushMigProbe(c), 0, now, 0), 1, now, 0), 2, now, 0))
	}
}

// Highest space with send keys, preferring 1-RTT for application closes.
// local
func closeSpace(c QConn) int64 {
	return qtx.closeSpaceIdx(
		keysOk(qspaceTx(qconnSp0(c))),
		keysOk(qspaceTx(qconnSp1(c))),
		qtx.skuLiveP(qconnKu(c)),
		qconnState(c),
	)
}

// Send CONNECTION_CLOSE immediately and enter the closing state, enforcing the 1-RTT AEAD send budget.
// local
// !caps: !io
func localClose(c QConn, app bool, code int64, reason string, now int64) QConn {
	i := closeSpace(c)
	f := func() any { if (alTruthy(app) && (i == 2)) { return FConnClose{App: true, Code: code, Ftype: 0, Reason: reason} }; return FConnClose{App: nil, Code: func() any { if alTruthy(app) { return 12 }; return code }(), Ftype: 0, Reason: reason} }()
	sp := func() any { if (i < 0) { return cspace(c, 0) }; return cspace(c, i) }()
	tx := qspaceTx(sp)
	ku := qconnKu(c)
	inBudget := ((!(i == 2)) || (qtx.qslotkuTxPkts(ku) < qtx.qslotkuConfLimit(ku)))
	pkt := func() any {
		if alTruthy(inBudget) {
			if (i == 2) {
				return qtx.skuProtect1rtt(
					ku,
					qconnDcid(c),
					qspaceNextPn(sp),
					qspaceLargestAcked(sp),
					quicEncodeFrame(f),
					nil,
				)
			} else {
				return qtx.protectSpacePkt(
					i,
					qhsCipher(qconnHs(c)),
					0,
					qconnDcid(c),
					qconnScid(c),
					qspaceNextPn(sp),
					qspaceLargestAcked(sp),
					quicEncodeFrame(f),
					qkeysKey(tx),
					qkeysIv(tx),
					qkeysHp(tx),
					nil,
				)
			}
		} else {
			return ""
		}
	}()
	sendable := alAnd((alLen(pkt) > 0), func() any { return ampOk(c, alLen(pkt)) })
	_s := func() any { if alTruthy(sendable) { return acr_net.acrUdpSendToOpt(qconnFd(c), qconnIp(c), qconnPort(c), pkt, 0) }; return nil }()
	c1 := func() any { if ((i == 2) && (alLen(pkt) > 0)) { return qconnWithKu(c, qtx.skuIncTxPkts(ku)) }; return c }()
	return addTx(
		qconnWithLocalCode(qconnWithCloseDgram(qconnWithState(c1, 2), pkt), code),
		func() any { if alTruthy(sendable) { return alLen(pkt) }; return 0 }(),
	)
}

// Result of a read attempt: status 0 nothing yet, 1 data/FIN delivered, 2 error.
type RdRes struct {
	C QConn
	Status int64
	Data string
	Fin bool
}

func makeRdres(c QConn, status int64, data string, fin bool) RdRes {
	return RdRes{C: c, Status: status, Data: data, Fin: fin}
}

// Raise the receive windows after the application consumed n bytes; a stopped or reset stream gets only MAX_DATA.
// local
func consumeCredit(c QConn, st Qstream, n int64) QConn {
	cfg := qconnCfg(c)
	w := func() any { if (qstreamRxReset(st) == -1) { return quicconfigMaxStreamData(cfg) }; return 0 }()
	r := flowConsumeCredit(st, qconnFlow(c), w, quicconfigMaxData(cfg), n)
	c1 := qconnWithFlow(putStream(c, creditresSt(r)), creditresFl(r))
	c2 := func() any { if (creditresSmax(r) > 0) { return queueFrame(c1, 2, FMaxStreamData{Sid: qstreamId(st), Limit: creditresSmax(r)}) }; return c1 }()
	if (creditresCmax(r) > 0) {
		return queueFrame(c2, 2, FMaxData{Limit: creditresCmax(r)})
	} else {
		return c2
	}
}

// Deliver everything readable on stream sid.
// local
func readReady(c QConn, sid int64) RdRes {
	if (!(alHas(qconnStreams(c), sid))) {
		return makeRdres(c, 2, "", nil)
	} else {
		st := alGet(qconnStreams(c), sid)
		fin := ((qstreamRxFin(st) >= 0) && (qstreamRxOff(st) == qstreamRxFin(st)))
		if (qstreamRxReset(st) >= 0) {
			return makeRdres(c, 2, "", nil)
		} else if (qstreamRxReadyLen(st) > 0) {
			p := qtx.pullRxChunks(qstreamRxReady(st), qstreamRxReadyLen(st), fin, 3600)
			data := qtx.rxpullData(p)
			pfin := qtx.rxpullFin(p)
			st2 := qstreamWithFinDelivered(
				qstreamWithRxReadyLen(qstreamWithRxReady(st, qtx.rxpullRest(p)), qtx.rxpullRestLen(p)),
				pfin,
			)
			c1 := consumeCredit(c, st2, alLen(data))
			return makeRdres(
				func() any { if alTruthy(pfin) { return maybeGc(c1, sid) }; return c1 }(),
				1,
				data,
				pfin,
			)
		} else if alTruthy(fin) {
			return makeRdres(maybeGc(putStream(c, qstreamWithFinDelivered(st, true)), sid), 1, "", true)
		} else if (qconnState(c) >= 2) {
			return makeRdres(c, 2, "", nil)
		} else if (alTruthy(localSid(c, sid)) && alTruthy(uniSid(sid))) {
			return makeRdres(c, 2, "", nil)
		} else {
			return makeRdres(c, 0, "", nil)
		}
	}
}

// Send a read reply in either QRRpc (for combined open+send+recv) or QRData shape.
// local
// !caps: !actors
func replyRead(p QPend, data string, fin bool, ok bool) bool {
	return send(
		qpendReply(p),
		func() any { if alTruthy(qpendRpc(p)) { return QRRpc{Tag: qpendTag(p), Sid: qpendSid(p), Data: data, Fin: fin, Ok: ok} }; return QRData{Tag: qpendTag(p), Data: data, Fin: fin, Ok: ok} }(),
	)
}

// Answer or keep pending stream reads (c is returned as is when every waiter keeps waiting).
// local
// !caps: !actors
func serviceReads(c QConn, ps []QPend, keep []QPend, now int64) QConn {
	if (ps == nil) {
		if (alLen(keep) == alLen(qconnReads(c))) {
			return c
		} else {
			return qconnWithReads(c, reverse(keep))
		}
	} else {
		p := alHead(ps)
		r := readReady(c, qpendSid(p))
		st := rdresStatus(r)
		if (st == 1) {
			replyRead(p, rdresData(r), rdresFin(r), true)
			return serviceReads(rdresC(r), alTail(ps), keep, now)
		} else if (st == 2) {
			replyRead(p, "", nil, nil)
			return serviceReads(rdresC(r), alTail(ps), keep, now)
		} else if (qpendDeadline(p) <= now) {
			replyRead(p, "", nil, true)
			return serviceReads(rdresC(r), alTail(ps), keep, now)
		} else {
			return serviceReads(rdresC(r), alTail(ps), alCons(p, keep), now)
		}
	}
}

// Reply to an accept-stream waiter, optionally bundling ready bidi request bytes + FIN (rpc = t).
// local
// !caps: !actors
func deliverAccept(c QConn, p QPend, sid int64) QConn {
	if (!alTruthy(qpendRpc(p))) {
		send(qpendReply(p), QRInt{Tag: qpendTag(p), V: sid})
		return c
	} else {
		r := func() any { if alTruthy(uniSid(sid)) { return makeRdres(c, 0, "", nil) }; return readReady(c, sid) }()
		if (rdresStatus(r) == 1) {
			send(
				qpendReply(p),
				QRRpc{Tag: qpendTag(p), Sid: sid, Data: rdresData(r), Fin: rdresFin(r), Ok: true},
			)
			return rdresC(r)
		} else {
			send(qpendReply(p), QRRpc{Tag: qpendTag(p), Sid: sid, Data: "", Fin: nil, Ok: true})
			return c
		}
	}
}

// Hand newly opened peer streams to waiting accept-stream calls.
// local
// !caps: !actors
func serviceAccepts(c QConn, ps []QPend, keep []QPend, now int64) QConn {
	if (ps == nil) {
		if (alLen(keep) == alLen(qconnAccepts(c))) {
			return c
		} else {
			return qconnWithAccepts(c, reverse(keep))
		}
	} else {
		p := alHead(ps)
		ns := qconnNewStreams(c)
		if (!(ns == nil)) {
			return serviceAccepts(
				deliverAccept(qconnWithNewStreams(c, alTail(ns)), p, alHead(ns)),
				alTail(ps),
				keep,
				now,
			)
		} else if ((qconnState(c) >= 2) || (qpendDeadline(p) <= now)) {
			send(
				qpendReply(p),
				func() any { if alTruthy(qpendRpc(p)) { return QRRpc{Tag: qpendTag(p), Sid: -1, Data: "", Fin: nil, Ok: nil} }; return QRInt{Tag: qpendTag(p), V: -1} }(),
			)
			return serviceAccepts(c, alTail(ps), keep, now)
		} else {
			return serviceAccepts(c, alTail(ps), alCons(p, keep), now)
		}
	}
}

// Answer handshake completion waiters.
// local
// !caps: !actors
func serviceReadys(c QConn, ps []QPend, keep []QPend, now int64) QConn {
	if (ps == nil) {
		if (alLen(keep) == alLen(qconnReadys(c))) {
			return c
		} else {
			return qconnWithReadys(c, reverse(keep))
		}
	} else {
		p := alHead(ps)
		if ((qconnState(c) >= 1) || (qpendDeadline(p) <= now)) {
			send(qpendReply(p), QRBool{Tag: qpendTag(p), Ok: (qconnState(c) == 1)})
			return serviceReadys(c, alTail(ps), keep, now)
		} else {
			return serviceReadys(c, alTail(ps), alCons(p, keep), now)
		}
	}
}

// Answer every kind of pending call (skipping empty waiter lists to avoid redundant QConn copies).
// local
// !caps: !actors
func service(c QConn, now int64) QConn {
	c1 := func() any { if (qconnReads(c) == nil) { return c }; return serviceReads(c, qconnReads(c), nil, now) }()
	c2 := func() any { if (qconnAccepts(c1) == nil) { return c1 }; return serviceAccepts(c1, qconnAccepts(c1), nil, now) }()
	if (qconnReadys(c2) == nil) {
		return c2
	} else {
		return serviceReadys(c2, qconnReadys(c2), nil, now)
	}
}

// Snapshot connection statistics.
// local
func statsOf(c QConn) QuicStats {
	cc := qconnCc(c)
	cnt := qconnCnt(c)
	return makeQuicstats(
		qconnState(c),
		qcongCwnd(cc),
		imin(qcongSsthresh(cc), 1000000000),
		qcongBif(cc),
		qcntSent(cnt),
		qcntRecv(cnt),
		qcntLost(cnt),
		qcntRetx(cnt),
		qcntDropped(cnt),
		alWrap(alDiv(qcongSrtt(cc), 1000)),
		qconnPeerCode(c),
		qconnLocalCode(c),
		alLen(qconnStreams(c)),
		qconnDcid(c),
	)
}

// Open a local stream if the peer's stream limit allows; returns (conn . sid or -1).
// local
func apiOpen(c QConn, bidi bool) struct{ Head QConn; Tail int64 } {
	if (!(qconnState(c) == 1)) {
		return struct{ Head QConn; Tail int64 }{Head: c, Tail: -1}
	} else {
		r := flowOpenStream(qconnFlow(c), qconnClient(c), bidi, quicconfigMaxStreamData(qconnCfg(c)))
		if (r == nil) {
			return struct{ Head QConn; Tail int64 }{Head: c, Tail: -1}
		} else {
			return struct{ Head QConn; Tail int64 }{Head: qconnWithFlow(putStream(c, alTail(r)), alHead(r)), Tail: qstreamId(alTail(r))}
		}
	}
}

// Buffer application data (and FIN) on a stream we may send on.
// local
func apiSend(c QConn, sid int64, data string, fin bool) struct{ Head QConn; Tail bool } {
	if ((!(alHas(qconnStreams(c), sid))) || (!(qconnState(c) == 1))) {
		return struct{ Head QConn; Tail bool }{Head: c, Tail: nil}
	} else {
		st := alGet(qconnStreams(c), sid)
		if (alTruthy(qstreamTxFin(st)) ||
			alTruthy(qstreamTxReset(st)) ||
			(alTruthy(uniSid(sid)) && (!(alTruthy(localSid(c, sid)))))) {
			return struct{ Head QConn; Tail bool }{Head: c, Tail: nil}
		} else {
			return struct{ Head QConn; Tail bool }{Head: enqueueSend(putStream(c, qtx.streamAppendTx(st, data, fin)), sid), Tail: true}
		}
	}
}

// Earliest pending-call deadline.
// local
func pendDeadline(ps []QPend, best int64) int64 {
	if (ps == nil) {
		return best
	} else {
		return pendDeadline(alTail(ps), dlMin(best, qpendDeadline(alHead(ps))))
	}
}

// Next timer deadline: loss, PTO, call deadlines, idle and handshake timeouts, close drain and linger.
// local
func nextDeadline(c QConn) int64 {
	calls := pendDeadline(qconnReads(c), pendDeadline(qconnAccepts(c), pendDeadline(qconnReadys(c), -1)))
	cr := qconnCloseReq(c)
	return qtx.kuNextDeadline(
		qconnState(c),
		qconnClient(c),
		calls,
		func() any { if (cr == nil) { return -1 }; return qpendDeadline(cr) }(),
		qconnLinger(c),
		qconnBorn(c),
		hsTimeoutNs(c),
		qconnLastRx(c),
		quicconfigIdleMs(qconnCfg(c)),
		ptoAny(c),
		lossDeadline(c, 0),
		lossDeadline(c, 1),
		lossDeadline(c, 2),
	)
}

// Timer expiry: time-threshold losses, PTO probes, prev-phase key expiry, idle and server handshake timeouts.
// local
func onTimer(c QConn, now int64) QConn {
	if (qconnState(c) >= 2) {
		return c
	} else {
		c0 := expirePrevKu(c, now)
		c1 := detectLoss(detectLoss(detectLoss(c0, 0, now), 1, now), 2, now)
		pto := ptoAny(c1)
		c2 := func() any { if ((pto >= 0) && (pto <= now)) { return onPto(c1) }; return c1 }()
		if alTruthy(qtx.connIdleExpired(
			now,
			qconnLastRx(c2),
			quicconfigIdleMs(qconnCfg(c2)),
			qconnClient(c2),
			qconnState(c2),
			qconnBorn(c2),
			hsTimeoutNs(c2),
		)) {
			return qconnWithState(c2, 3)
		} else {
			return c2
		}
	}
}

// Apply fatal errors and graceful close requests, notify the endpoint and set the linger deadline
// (1 s for server connections sharing the listener socket, 3 s for clients owning their socket).
// local
// !caps: (!io !actors)
func checkClose(c QConn, now int64) QConn {
	cr := qconnCloseReq(c)
	doneAll := ((qconnSendq(c) == nil) &&
		(qspacePending(qconnSp2(c)) == nil) &&
		(snCount(qspaceSent(qconnSp2(c))) == 0))
	c1 := func() any {
		if ((qconnErrCode(c) >= 0) && (qconnState(c) < 2)) {
			return localClose(c, nil, qconnErrCode(c), qconnErrReason(c), now)
		} else if ((!(cr == nil)) &&
			(qconnState(c) < 2) &&
			((qconnState(c) == 0) || alTruthy(doneAll) || (qpendDeadline(cr) <= now))) {
			return localClose(c, true, qconnCloseCode(c), qconnCloseReason(c), now)
		} else {
			return c
		}
	}()
	done := (qconnState(c1) >= 2)
	cr1 := qconnCloseReq(c1)
	c2 := func() any {
		if ((!alTruthy(done)) || (cr1 == nil)) {
			return c1
		} else {
			send(qpendReply(cr1), QRBool{Tag: qpendTag(cr1), Ok: true})
			return qconnWithCloseReq(c1, nil)
		}
	}()
	ep := qconnEndpoint(c2)
	if (alTruthy(done) && (qconnLinger(c2) == 0)) {
		if (ep == nil) {
			_ = nil
		} else {
			send(
				ep,
				QConnDown{Cids: func() any { if (qconnState(c2) == 2) { return []any{qconnOdcid(c2)} }; return alCons(qconnOdcid(c2), qcc.cidsLocalList(qconnCids(c2))) }()},
			)
		}
		return qconnWithLinger(
			c2,
			alWrap((now + func() any { if alTruthy(qconnClient(c2)) { return 3000000000 }; return 1000000000 }())),
		)
	} else {
		return c2
	}
}

// Tell the endpoint a server connection is ready to be accepted (once).
// local
// !caps: !actors
func announce(c QConn) QConn {
	ep := qconnEndpoint(c)
	if (alTruthy(qconnAnnounced(c)) || (!(qconnState(c) == 1)) || (ep == nil)) {
		return c
	} else {
		send(ep, QConnUp{Conn: self()})
		return qconnWithAnnounced(c, true)
	}
}

// Absorb further queued datagrams before flushing so one flush acknowledges a burst.
// local
// !caps: (!io !actors)
func drainDgrams(c QConn, n int64) QConn {
	if (n >= 32) {
		return c
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return c
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(QDgram); ok {
				d := __xar_v.Data
				_ = d
				ip := __xar_v.Ip
				_ = ip
				port := __xar_v.Port
				_ = port
				return drainDgrams(onDgram(c, d, ip, port, sysTimeNs()), alWrap((n + 1)))
			}
			if __xar_v, ok := __xar_m.(QDgrams); ok {
				ds := __xar_v.Items
				_ = ds
				return drainDgrams(onDgrams(c, ds, sysTimeNs()), alWrap((n + alLen(ds))))
			}
			panic("non-exhaustive")
		}
	}
}

// Rebind the client UDP socket to a fresh ephemeral port and initiate RFC 9000 Section 9 active
// migration: refuse if peer sent disable_active_migration (0x0c) or no unused spare peer CID exists
// (Section 9.5), rotate DCID, retire the old CID, and send a padded PATH_CHALLENGE awaiting response.
// local
// !caps: (!io !actors)
func apiMigrate(c QConn) struct{ Head QConn; Tail bool } {
	ok := alAnd(
		qconnClient(c),
		func() any {
			return ((qconnState(c) == 1) && (!alTruthy(qflowPeerNoMig(qconnFlow(c)))))
		},
	)
	popped := func() any { if alTruthy(ok) { return qcc.cidsPopPeer(qconnCids(c)) }; return nil }()
	b := func() any { if (popped == nil) { return nil }; return qtx.bindAnyUdp(qconnIp(c)) }()
	if ((popped == nil) || (b == nil)) {
		return struct{ Head QConn; Tail bool }{Head: c, Tail: nil}
	} else {
		nfd := alHead(b)
		me := self()
		nrd := spawn(
			func() any {
				return readerStart(nfd, me)
			},
			nil,
		)
		_m := monitor(nrd)
		oldRd := qconnRd(c)
		_cl := func() any { if (oldRd == nil) { return true }; return qtx.closeAfterReaderGeneric(oldRd, qconnFd(c)) }()
		nt := qcc.pathNextToken(qconnPath(c), qconnIp(c), qconnPort(c))
		p1 := qcc.pathRecordClientChal(alHead(nt), alTail(nt), sysTimeNs())
		c1 := qconnWithDcid(
			qconnWithCids(qconnWithPath(qconnWithRd(qconnWithFd(c, nfd), nrd), p1), alHead(popped)),
			alTail(alTail(popped)),
		)
		c2 := queueFrame(
			queueFrame(c1, 2, FPathChallenge{Data: alTail(nt)}),
			2,
			FRetireConnId{Seq: alHead(alTail(popped))},
		)
		return struct{ Head QConn; Tail bool }{Head: c2, Tail: true}
	}
}

// Synchronize newly issued or retired local CIDs with the endpoint's routing table before flushing.
// local
// !caps: !actors
func syncEpCids(c QConn) QConn {
	ep := qconnEndpoint(c)
	cs := qconnCids(c)
	if ((ep == nil) || ((qcc.qcidsEpReg(cs) == nil) && (qcc.qcidsEpUnreg(cs) == nil))) {
		return c
	} else {
		if (qcc.qcidsEpReg(cs) == nil) {
			_ = nil
		} else {
			send(ep, QRegCids{Conn: self(), Cids: qcc.qcidsEpReg(cs)})
		}
		if (qcc.qcidsEpUnreg(cs) == nil) {
			_ = nil
		} else {
			send(ep, QConnDown{Cids: qcc.qcidsEpUnreg(cs)})
		}
		return qconnWithCids(c, qcc.cidsClearEp(cs))
	}
}

// Answer every pending call before the connection actor exits, deterministically wipe all 1-RTT SecretSlots,
// and close client reader/socket if owned.
// local
// !caps: (!io !actors)
func connExit(c QConn) AlSym {
	qtx.skuWipeBang(qconnKu(c))
	service(c, alWrap((sysTimeNs() + 1000000000000000)))
	{
		rd := qconnRd(c)
		if (alTruthy(qconnClient(c)) && (!(rd == nil))) {
			qtx.closeAfterReaderGeneric(rd, qconnFd(c))
		}
	}
	return alSym("closed")
}

// Advance transmission and timers before handling a message already dequeued by the send batcher.
// local
// !caps: (!io !actors)
func connStepNext(c QConn, next *QMsg) AlSym {
	now := sysTimeNs()
	c1 := syncEpCids(checkClose(c, now))
	c2 := announce(flush(c1, now))
	c3 := service(c2, now)
	if ((qconnState(c3) >= 2) && (qconnLinger(c3) > 0) && (now >= qconnLinger(c3))) {
		return connExit(c3)
	} else if (next == nil) {
		return connLoop(c3)
	} else {
		return connOnMsg(c3, next)
	}
}

// Run the normal connection progress step when no message has yet been dequeued.
// local
// !caps: (!io !actors)
func connStep(c QConn) AlSym {
	return connStepNext(c, nil)
}

// Initiate an RFC 9001 Section 6.2 self-initiated Key Update when allowed; returns (conn . ok).
// local
func apiKeyUpdate(c QConn) struct{ Head QConn; Tail bool } {
	if ((qconnState(c) == 1) &&
		alTruthy(qtx.skuCanInitiate(qconnKu(c), qspaceLargestAcked(qconnSp2(c))))) {
		return struct{ Head QConn; Tail bool }{Head: queueFrame(rotateTxKeys(c), 2, FPing{}), Tail: true}
	} else {
		return struct{ Head QConn; Tail bool }{Head: c, Tail: nil}
	}
}

// Append a waiter for reply/tag on sid that expires tmo ms from now (rpc t answers with QRRpc).
// local
// !caps: !io
func park(ps []QPend, reply AlPid[QReply], tag int64, sid int64, tmo int64, rpc bool) []QPend {
	return append(ps, []any{makeQpend(reply, tag, sid, deadlineAfter(sysTimeNs(), tmo), rpc)})
}

// Handle QRecv on the fast path: reply immediately if data/EOF/error is already buffered, else park.
// local
// !caps: (!io !actors)
func handleRecv(c QConn, reply AlPid[QReply], tag int64, sid int64, tmo int64) AlSym {
	r := readReady(c, sid)
	st := rdresStatus(r)
	if (st == 1) {
		send(reply, QRData{Tag: tag, Data: rdresData(r), Fin: rdresFin(r), Ok: true})
		c1 := rdresC(r)
		if (qspacePending(qconnSp2(c1)) == nil) {
			return connLoop(c1)
		} else {
			return connStep(c1)
		}
	} else if (st == 2) {
		send(reply, QRData{Tag: tag, Data: "", Fin: nil, Ok: nil})
		return connLoop(c)
	} else if (tmo <= 0) {
		send(reply, QRData{Tag: tag, Data: "", Fin: nil, Ok: true})
		return connLoop(c)
	} else {
		return connLoop(qconnWithReads(c, park(qconnReads(c), reply, tag, sid, tmo, nil)))
	}
}

// Queue an RPC's final write and park its reader, or report that the stream cannot send.
// local
// !caps: (!io !actors)
func queueRpc(c QConn, reply AlPid[QReply], tag int64, sid int64, data string, tmo int64) QConn {
	r := func() any { if (sid < 0) { return alCons(c, nil) }; return apiSend(c, sid, data, true) }()
	c1 := alHead(r)
	if alTruthy(alTail(r)) {
		return qconnWithReads(c1, park(qconnReads(c1), reply, tag, sid, tmo, true))
	} else {
		send(reply, QRRpc{Tag: tag, Sid: sid, Data: "", Fin: nil, Ok: nil})
		return c1
	}
}

// Open a stream unless gated and GOAWAY has frozen opens; returns (conn . sid or -1).
// local
func gatedOpen(c QConn, bidi bool, gated bool) struct{ Head QConn; Tail int64 } {
	if (alTruthy(gated) && (qconnAppGoaway(c) >= 0)) {
		return struct{ Head QConn; Tail int64 }{Head: c, Tail: -1}
	} else {
		return apiOpen(c, bidi)
	}
}

// Open a stream and buffer data (and FIN) on it, replying with its id or -1.
// local
// !caps: !actors
func openSend(c QConn, reply AlPid[QReply], tag int64, bidi bool, data string, fin bool, gated bool) QConn {
	ro := gatedOpen(c, bidi, gated)
	rs := func() any { if (alTail(ro) < 0) { return alCons(alHead(ro), nil) }; return apiSend(alHead(ro), alTail(ro), data, fin) }()
	send(
		reply,
		QRInt{Tag: tag, V: func() any { if alTruthy(alTail(rs)) { return alTail(ro) }; return -1 }()},
	)
	return alHead(rs)
}

// Apply a stream write command as (conn . bytes written), or nil for any other message; a multiplexed RPC
// allocates its bidirectional stream unless GOAWAY has frozen opens.
// local
// !caps: (!io !actors)
func writeMsg(c QConn, msg QMsg) *struct{ Head QConn; Tail int64 } {
	__xar_m := msg
	if __xar_v, ok := __xar_m.(QSendAsync); ok {
		sid := __xar_v.Sid
		_ = sid
		data := __xar_v.Data
		_ = data
		fin := __xar_v.Fin
		_ = fin
		return alCons(alHead(apiSend(c, sid, data, fin)), alLen(data))
	}
	if __xar_v, ok := __xar_m.(QSendPart); ok {
		sid := __xar_v.Sid
		_ = sid
		data := __xar_v.Data
		_ = data
		return alCons(alHead(apiSend(c, sid, data, nil)), alLen(data))
	}
	if __xar_v, ok := __xar_m.(QOpenSendRecv); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		data := __xar_v.Data
		_ = data
		tmo := __xar_v.Tmo
		_ = tmo
		r := gatedOpen(c, true, true)
		return alCons(queueRpc(alHead(r), reply, tag, alTail(r), data, tmo), alLen(data))
	}
	if __xar_v, ok := __xar_m.(QSendRecv); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		sid := __xar_v.Sid
		_ = sid
		data := __xar_v.Data
		_ = data
		tmo := __xar_v.Tmo
		_ = tmo
		return alCons(queueRpc(c, reply, tag, sid, data, tmo), alLen(data))
	}
	return nil
}

// Gather at most 16 slab-sized writes without waiting (a larger write ends the burst). Process received
// datagrams before servicing readers, so DATA already dequeued can satisfy a read whose deadline fell during the burst.
// local
// !caps: (!io !actors)
func connSendBurst(c QConn, left int64) AlSym {
	if (left <= 0) {
		return connStep(c)
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return connStep(c)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(QDgram); ok {
				d := __xar_v.Data
				_ = d
				ip := __xar_v.Ip
				_ = ip
				port := __xar_v.Port
				_ = port
				return connStep(drainDgrams(onDgram(c, d, ip, port, sysTimeNs()), 0))
			}
			if __xar_v, ok := __xar_m.(QDgrams); ok {
				ds := __xar_v.Items
				_ = ds
				return connStep(drainDgrams(onDgrams(c, ds, sysTimeNs()), 0))
			}
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				return connStep(c)
			}
			next := __xar_m
			_ = next
			w := writeMsg(c, next)
			if (w == nil) {
				return connStepNext(c, next)
			} else {
				return connSendBurst(
					alHead(w),
					func() any { if (alTail(w) > 3600) { return 0 }; return alWrap((left - 1)) }(),
				)
			}
		}
	}
}

// Wait for the first message or timer before starting another connection turn.
// local
// !caps: (!io !actors)
func connLoop(c QConn) AlSym {
	dl := nextDeadline(c)
	ms := func() any { if (dl < 0) { return 60000 }; return imax(0, imin(60000, alWrap(alDiv(alWrap((alWrap((dl - sysTimeNs())) + 999999)), 1000000)))) }()
	__xar_msg := alRecvTimeout(ms) // recv-match
	if __xar_msg == nil {
		return connStep(onTimer(c, sysTimeNs()))
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if (alIsPair(__xar_m) &&
			(alHead(__xar_m) == alSym("down")) &&
			(alIsPair(alTail(__xar_m)) &&
				(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
			return connLoop(c)
		}
		msg := __xar_m
		_ = msg
		return connOnMsg(c, msg)
	}
}

// Enforce absolute handshake deadline even during continuous datagram traffic.
// local
func checkHsDeadline(c QConn, now int64) QConn {
	if ((!alTruthy(qconnClient(c))) &&
		(qconnState(c) == 0) &&
		alTruthy(qtx.connIdleExpired(
			now,
			qconnLastRx(c),
			quicconfigIdleMs(qconnCfg(c)),
			nil,
			0,
			qconnBorn(c),
			hsTimeoutNs(c),
		))) {
		return qconnWithState(c, 3)
	} else {
		return c
	}
}

// Dispatch one connection command or network datagram, preserving the per-stream send order.
// local
// !caps: (!io !actors)
func connOnMsg(c QConn, msg QMsg) AlSym {
	__xar_m := msg
	if __xar_v, ok := __xar_m.(QDgram); ok {
		d := __xar_v.Data
		_ = d
		ip := __xar_v.Ip
		_ = ip
		port := __xar_v.Port
		_ = port
		now := sysTimeNs()
		return connStep(checkHsDeadline(drainDgrams(onDgram(c, d, ip, port, now), 0), now))
	}
	if __xar_v, ok := __xar_m.(QDgrams); ok {
		ds := __xar_v.Items
		_ = ds
		now := sysTimeNs()
		return connStep(checkHsDeadline(drainDgrams(onDgrams(c, ds, now), 0), now))
	}
	if __xar_v, ok := __xar_m.(QOpen); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		bidi := __xar_v.Bidi
		_ = bidi
		r := apiOpen(c, bidi)
		send(reply, QRInt{Tag: tag, V: alTail(r)})
		return connLoop(alHead(r))
	}
	if __xar_v, ok := __xar_m.(QSend); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		sid := __xar_v.Sid
		_ = sid
		data := __xar_v.Data
		_ = data
		fin := __xar_v.Fin
		_ = fin
		r := apiSend(c, sid, data, fin)
		send(reply, QRBool{Tag: tag, Ok: alTail(r)})
		return connStep(alHead(r))
	}
	if __xar_v, ok := __xar_m.(QSendPart); ok {
		sid := __xar_v.Sid
		_ = sid
		data := __xar_v.Data
		_ = data
		return connLoop(alHead(apiSend(c, sid, data, nil)))
	}
	if __xar_v, ok := __xar_m.(QOpenSend); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		bidi := __xar_v.Bidi
		_ = bidi
		data := __xar_v.Data
		_ = data
		fin := __xar_v.Fin
		_ = fin
		return connStep(openSend(c, reply, tag, bidi, data, fin, nil))
	}
	if __xar_v, ok := __xar_m.(QOpenBuf); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		data := __xar_v.Data
		_ = data
		return connLoop(openSend(c, reply, tag, true, data, nil, true))
	}
	if __xar_v, ok := __xar_m.(QSetGoaway); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		id := __xar_v.Id
		_ = id
		send(reply, QRBool{Tag: tag, Ok: true})
		return connLoop(qconnWithAppGoaway(c, id))
	}
	if __xar_v, ok := __xar_m.(QRecv); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		sid := __xar_v.Sid
		_ = sid
		tmo := __xar_v.Tmo
		_ = tmo
		return handleRecv(c, reply, tag, sid, tmo)
	}
	if __xar_v, ok := __xar_m.(QReset); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		sid := __xar_v.Sid
		_ = sid
		code := __xar_v.Code
		_ = code
		ok := ((qconnState(c) == 1) &&
			alHas(qconnStreams(c), sid) &&
			(!(alTruthy(uniSid(sid)) && (!(alTruthy(localSid(c, sid)))))))
		send(reply, QRBool{Tag: tag, Ok: ok})
		return connStep(func() any { if alTruthy(ok) { return resetLocal(c, sid, code) }; return c }())
	}
	if __xar_v, ok := __xar_m.(QAbort); ok {
		sid := __xar_v.Sid
		_ = sid
		code := __xar_v.Code
		_ = code
		return connStep(abortStream(c, sid, code))
	}
	if __xar_v, ok := __xar_m.(QAcceptStream); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		tmo := __xar_v.Tmo
		_ = tmo
		ns := qconnNewStreams(c)
		if (!(ns == nil)) {
			send(reply, QRInt{Tag: tag, V: alHead(ns)})
			return connLoop(qconnWithNewStreams(c, alTail(ns)))
		} else {
			return connStep(qconnWithAccepts(c, park(qconnAccepts(c), reply, tag, -1, tmo, nil)))
		}
	}
	if __xar_v, ok := __xar_m.(QAcceptStreamData); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		tmo := __xar_v.Tmo
		_ = tmo
		ns := qconnNewStreams(c)
		if (!(ns == nil)) {
			c1 := deliverAccept(
				qconnWithNewStreams(c, alTail(ns)),
				makeQpend(reply, tag, -1, 0, true),
				alHead(ns),
			)
			if (qspacePending(qconnSp2(c1)) == nil) {
				return connLoop(c1)
			} else {
				return connStep(c1)
			}
		} else {
			return connLoop(qconnWithAccepts(c, park(qconnAccepts(c), reply, tag, -1, tmo, true)))
		}
	}
	if __xar_v, ok := __xar_m.(QWaitReady); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		tmo := __xar_v.Tmo
		_ = tmo
		return connStep(qconnWithReadys(c, park(qconnReadys(c), reply, tag, -1, tmo, nil)))
	}
	if __xar_v, ok := __xar_m.(QClose); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		code := __xar_v.Code
		_ = code
		reason := __xar_v.Reason
		_ = reason
		if ((qconnState(c) >= 2) || (!(qconnCloseReq(c) == nil))) {
			send(reply, QRBool{Tag: tag, Ok: true})
			return connStep(c)
		} else {
			return connStep(
				qconnWithCloseReason(
					qconnWithCloseCode(
						qconnWithCloseReq(c, makeQpend(reply, tag, -1, deadlineAfter(sysTimeNs(), 2000), nil)),
						code,
					),
					reason,
				),
			)
		}
	}
	if __xar_v, ok := __xar_m.(QMigrate); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		r := apiMigrate(c)
		send(reply, QRBool{Tag: tag, Ok: alTail(r)})
		return connStep(alHead(r))
	}
	if __xar_v, ok := __xar_m.(QKeyUpdate); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		r := apiKeyUpdate(c)
		send(reply, QRBool{Tag: tag, Ok: alTail(r)})
		return connStep(alHead(r))
	}
	if __xar_v, ok := __xar_m.(QKuInfo); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		ku := qconnKu(c)
		send(reply, QRPair{Tag: tag, A: qtx.qslotkuTxPhase(ku), B: qtx.qslotkuUpdates(ku)})
		return connLoop(c)
	}
	if __xar_v, ok := __xar_m.(QGsoInfo); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		g := qconnGso(c)
		send(reply, QRPair{Tag: tag, A: qtx.qgsoBursts(g), B: qtx.qgsoPkts(g)})
		return connLoop(c)
	}
	if __xar_v, ok := __xar_m.(QInfo); ok {
		reply := __xar_v.Reply
		_ = reply
		tag := __xar_v.Tag
		_ = tag
		send(reply, QRInfo{Tag: tag, Info: statsOf(c)})
		return connLoop(c)
	}
	w := writeMsg(c, msg)
	if (w == nil) {
		return connLoop(c)
	} else {
		return connSendBurst(alHead(w), func() any { if (alTail(w) > 3600) { return 0 }; return 15 }())
	}
}

// Send pre-chunked datagram sublists to target as QDgram / QDgrams messages.
// local
// !caps: !actors
func sendChunkList(target AlPid[QMsg], cs [][]struct{ Head string; Tail struct{ Head string; Tail []int64 } }) bool {
	if (cs == nil) {
		return true
	} else {
		g := alHead(cs)
		if (alTail(g) == nil) {
			x := alHead(g)
			send(target, QDgram{Data: alHead(x), Ip: alHead(alTail(x)), Port: alHead(alTail(alTail(x)))})
		} else {
			send(target, QDgrams{Items: g})
		}
		return sendChunkList(target, alTail(cs))
	}
}

// Forward batched datagrams from the UDP socket via UDP_GRO or recvmmsg(2) until owner exits.
// local
// !caps: (!io !actors)
func readerLoop(fd int64, target AlPid[QMsg], gro bool) AlSym {
	batch := qtx.recvDgramBatch(fd, gro)
	if (batch == nil) {
		_ = nil
	} else {
		sendChunkList(target, qtx.chunkDgrams(batch))
	}
	__xar_msg := alRecvTimeout(0) // recv-match
	if __xar_msg == nil {
		return readerLoop(fd, target, gro)
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if (alIsPair(__xar_m) &&
			(alHead(__xar_m) == alSym("down")) &&
			(alIsPair(alTail(__xar_m)) &&
				(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
			return alSym("owner-down")
		}
		panic("non-exhaustive")
	}
}

// Reader actor entry: monitor the owner and enable UDP_GRO when supported by the kernel.
// local
// !caps: (!io !actors)
func readerStart(fd int64, target AlPid[QMsg]) AlSym {
	gro := acr_net.acrUdpSetGro(fd, true)
	monitor(target)
	return readerLoop(fd, target, gro)
}

// Client connection actor: own the UDP socket and reader, run the connection (conn-exit closes socket/reader).
// local
// !caps: (!io !actors)
func clientActor(fd int64, ip string, port int64, cfg QuicConfig, seed string, cipherPref int64) AlSym {
	me := self()
	rd := spawn(
		func() any {
			return readerStart(fd, me)
		},
		nil,
	)
	_m := monitor(rd)
	dcid := alSub(seedBytes(seed, "dcid"), 0, 8)
	scid := alSub(seedBytes(seed, "scid"), 0, 8)
	c := newConn(true, fd, ip, port, dcid, scid, dcid, cfg, seed, sysTimeNs(), nil, cipherPref, nil, rd)
	return connStep(clientStart(c))
}

// Server connection actor: created by the endpoint for a new client Initial.
// local
// !caps: (!io !actors)
func serverActor(fd int64, ip string, port int64, peerScid string, odcid string, scid string, cfg QuicConfig, seed string, ep AlPid[QMsg], cipherPref int64, noMig bool) AlSym {
	return connLoop(
		newConn(
			nil,
			fd,
			ip,
			port,
			peerScid,
			scid,
			odcid,
			cfg,
			seed,
			sysTimeNs(),
			ep,
			cipherPref,
			noMig,
			nil,
		),
	)
}

// Listener state: socket, routing table DCID -> connection, monitored live server connection actors,
// accept queue, waiters, optional TLS 1.3 cipher preference and disable_active_migration flag.
type QEp struct {
	Fd int64
	Port int64
	Cfg QuicConfig
	Conns map[string]AlPid[QMsg]
	Live map[AlPid[QMsg]]int64
	Ready []AlPid[QMsg]
	Waiters []QPend
	Stopping *QPend
	Kills int64
	CipherPref int64
	NoMig bool
}

func makeQep(fd int64, port int64, cfg QuicConfig, conns map[string]AlPid[QMsg], live map[AlPid[QMsg]]int64, ready []AlPid[QMsg], waiters []QPend, stopping *QPend, kills int64, cipherPref int64, noMig bool) QEp {
	return QEp{Fd: fd, Port: port, Cfg: cfg, Conns: conns, Live: live, Ready: ready, Waiters: waiters, Stopping: stopping, Kills: kills, CipherPref: cipherPref, NoMig: noMig}
}

// True when any frame is a non-empty CRYPTO frame.
// local
func hasCrypto(fs []QFrame) bool {
	if (fs == nil) {
		return nil
	} else {
		__xar_m := alHead(fs)
		if __xar_v, ok := __xar_m.(FCrypto); ok {
			d := __xar_v.Data
			_ = d
			if (alLen(d) > 0) {
				return true
			} else {
				return hasCrypto(alTail(fs))
			}
		}
		return hasCrypto(alTail(fs))
	}
}

// True when a new connection's first packet authenticates under RFC 9001 AES-128-GCM Initial keys
// of its DCID and carries CRYPTO data; checked before any actor or routing entry exists.
// local
func initialOk(d string, h QHdr) bool {
	k := quicDeriveAes128Keys(alHead(quicInitialSecrets(qhdrDcid(h))))
	up := quicUnprotect(d, h, k, -1)
	fs := func() any { if (up == nil) { return nil }; return quicDecodeFrames(qpacketPayload(up)) }()
	return ((!(fs == nil)) && alTruthy(hasCrypto(fs)))
}

// Route a datagram to its connection, or create a server connection for a new Initial only after
// the packet authenticated (junk never allocates an actor or a routing entry).
// local
// !caps: (!io !actors !fs-ro)
func epRoute(ep QEp, d string, ip string, port int64) QEp {
	dcid := dgramDcid(d)
	conns := qepConns(ep)
	if alHas(conns, dcid) {
		send(alGet(conns, dcid), QDgram{Data: d, Ip: ip, Port: port})
		return ep
	} else if ((!(qepStopping(ep) == nil)) || (alLen(d) < 1200) || (alLen(qepLive(ep)) >= maxServerConns())) {
		return ep
	} else {
		h := quicParseHeader(d, 8)
		if ((h == nil) ||
			(!alTruthy(qhdrLong(h))) ||
			(!(qhdrPtype(h) == 0)) ||
			(alLen(qhdrDcid(h)) < 8) ||
			(!(alTruthy(initialOk(d, h))))) {
			return ep
		} else {
			seed := randomSeed()
			scid := alSub(seedBytes(seed, "scid"), 0, 8)
			me := self()
			fd := qepFd(ep)
			cfg := qepCfg(ep)
			cp := qepCipherPref(ep)
			nm := qepNoMig(ep)
			pscid := qhdrScid(h)
			pid := spawn(
				func() any {
					return serverActor(fd, ip, port, pscid, dcid, scid, cfg, seed, me, cp, nm)
				},
				nil,
			)
			monitor(pid)
			send(pid, QDgram{Data: d, Ip: ip, Port: port})
			return qepWithLive(
				qepWithConns(ep, alPut(alPut(conns, dcid, pid), scid, pid)),
				alPut(qepLive(ep), pid, 1),
			)
		}
	}
}

// Send the datagrams gathered for connection cur (if any) as 4 KiB-slab-friendly QDgrams messages.
// local
// !caps: !actors
func routeFlush(cur *AlPid[QMsg], acc []struct{ Head string; Tail struct{ Head string; Tail []int64 } }) bool {
	if (cur == nil) {
		return nil
	} else {
		return sendChunkList(cur, qtx.chunkDgrams(reverse(acc)))
	}
}

// Route a batch of datagrams returned by udp-recv-batch/acr-udp-recv-gro, coalescing consecutive
// datagrams targeting the same connection pid.
// local
// !caps: (!io !actors !fs-ro)
func epRouteRun(ep QEp, ds []struct{ Head string; Tail struct{ Head string; Tail []int64 } }, cur *AlPid[QMsg], acc []struct{ Head string; Tail struct{ Head string; Tail []int64 } }) QEp {
	if (ds == nil) {
		routeFlush(cur, acc)
		return ep
	} else {
		it := alHead(ds)
		conns := qepConns(ep)
		p := alMapGetOr(conns, dgramDcid(alHead(it)), nil)
		if ((!(p == nil)) && alEqual(p, cur)) {
			return epRouteRun(ep, alTail(ds), cur, alCons(it, acc))
		} else if (!(p == nil)) {
			routeFlush(cur, acc)
			return epRouteRun(ep, alTail(ds), p, []any{it})
		} else {
			routeFlush(cur, acc)
			return epRouteRun(
				epRoute(ep, alHead(it), alHead(alTail(it)), alHead(alTail(alTail(it)))),
				alTail(ds),
				nil,
				nil,
			)
		}
	}
}

// A server connection actor exited: forget it, remove it from the ready queue and drop its routing keys.
// local
func epDown(ep QEp, p AlPid[QMsg]) QEp {
	conns := qepConns(ep)
	live := qepLive(ep)
	return qepWithReady(
		qepWithLive(
			qepWithConns(ep, mapDelKeys(conns, mapKeysFor(conns, mapKeys(conns), p, nil))),
			func() any { if alHas(live, p) { return alDel(live, p) }; return live }(),
		),
		listDropEq(qepReady(ep), p, nil),
	)
}

// Match ready connections with accept waiters and expire waiters.
// local
// !caps: !actors
func epService(ep QEp, ws []QPend, keep []QPend, now int64) QEp {
	if (ws == nil) {
		return qepWithWaiters(ep, reverse(keep))
	} else {
		w := alHead(ws)
		rd := qepReady(ep)
		if ((!(rd == nil)) || (qpendDeadline(w) <= now)) {
			send(
				qpendReply(w),
				QRConn{Tag: qpendTag(w), Conn: func() any { if (rd == nil) { return nil }; return alHead(rd) }()},
			)
			return epService(
				func() any { if (rd == nil) { return ep }; return qepWithReady(ep, alTail(rd)) }(),
				alTail(ws),
				keep,
				now,
			)
		} else {
			return epService(ep, alTail(ws), alCons(w, keep), now)
		}
	}
}

// Endpoint event loop (message arms re-read the clock after waking); after QStop it waits for every server connection actor to exit, force-killing
// lingering ones at each soft deadline (up to 10 rounds of 2 s), and closes the shared socket only
// once every connection actor and the reader confirmed their exit with :DOWN.
// local
// !caps: (!io !actors !fs-ro)
func epLoop(ep QEp, rd AlPid[QMsg]) AlSym {
	now := sysTimeNs()
	st := qepStopping(ep)
	dl := dlMin(
		pendDeadline(qepWaiters(ep), -1),
		func() any { if (st == nil) { return -1 }; return qpendDeadline(st) }(),
	)
	ms := func() any { if (dl < 0) { return 60000 }; return imax(0, imin(60000, alWrap(alDiv(alWrap((alWrap((dl - now)) + 999999)), 1000000)))) }()
	if ((!(st == nil)) &&
		((alLen(qepLive(ep)) == 0) || ((qpendDeadline(st) <= now) && (qepKills(ep) >= 10)))) {
		clean := alAnd((alLen(qepLive(ep)) == 0), func() any { return qtx.stopReaderGeneric(rd, 10) })
		if alTruthy(clean) {
			acr_net.acrUdpClose(qepFd(ep))
		}
		epService(qepWithReady(ep, nil), qepWaiters(ep), nil, alWrap((now + 1000000000000000)))
		send(qpendReply(st), QRBool{Tag: qpendTag(st), Ok: clean})
		return alSym("stopped")
	} else if ((!(st == nil)) && (qpendDeadline(st) <= now)) {
		qtx.killAllGeneric(mapKeys(qepLive(ep)))
		return epLoop(
			qepWithKills(
				qepWithStopping(ep, makeQpend(qpendReply(st), qpendTag(st), -1, deadlineAfter(now, 2000), nil)),
				alWrap((qepKills(ep) + 1)),
			),
			rd,
		)
	} else {
		__xar_msg := alRecvTimeout(ms) // recv-match
		if __xar_msg == nil {
			return epLoop(epService(ep, qepWaiters(ep), nil, sysTimeNs()), rd)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(QDgram); ok {
				d := __xar_v.Data
				_ = d
				ip := __xar_v.Ip
				_ = ip
				port := __xar_v.Port
				_ = port
				return epLoop(epRoute(ep, d, ip, port), rd)
			}
			if __xar_v, ok := __xar_m.(QDgrams); ok {
				ds := __xar_v.Items
				_ = ds
				return epLoop(epRouteRun(ep, ds, nil, nil), rd)
			}
			if __xar_v, ok := __xar_m.(QConnUp); ok {
				p := __xar_v.Conn
				_ = p
				return epLoop(
					epService(qepWithReady(ep, append(qepReady(ep), []any{p})), qepWaiters(ep), nil, sysTimeNs()),
					rd,
				)
			}
			if __xar_v, ok := __xar_m.(QConnDown); ok {
				cids := __xar_v.Cids
				_ = cids
				return epLoop(qepWithConns(ep, mapDelKeys(qepConns(ep), cids)), rd)
			}
			if __xar_v, ok := __xar_m.(QRegCids); ok {
				p := __xar_v.Conn
				_ = p
				cids := __xar_v.Cids
				_ = cids
				return epLoop(
					func() any { if alHas(qepLive(ep), p) { return qepWithConns(ep, mapPutVal(qepConns(ep), cids, p)) }; return ep }(),
					rd,
				)
			}
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				p := alHead(alTail(__xar_m))
				_ = p
				return epLoop(epDown(ep, p), rd)
			}
			if __xar_v, ok := __xar_m.(QInfo); ok {
				reply := __xar_v.Reply
				_ = reply
				tag := __xar_v.Tag
				_ = tag
				send(reply, QRInt{Tag: tag, V: alLen(qepLive(ep))})
				return epLoop(ep, rd)
			}
			if __xar_v, ok := __xar_m.(QAccept); ok {
				reply := __xar_v.Reply
				_ = reply
				tag := __xar_v.Tag
				_ = tag
				tmo := __xar_v.Tmo
				_ = tmo
				return epLoop(epService(ep, park(qepWaiters(ep), reply, tag, -1, tmo, nil), nil, sysTimeNs()), rd)
			}
			if __xar_v, ok := __xar_m.(QStop); ok {
				reply := __xar_v.Reply
				_ = reply
				tag := __xar_v.Tag
				_ = tag
				if (!(qepStopping(ep) == nil)) {
					send(reply, QRBool{Tag: tag, Ok: nil})
					return epLoop(ep, rd)
				} else {
					qtx.closeAllGeneric(
						mapKeys(qepLive(ep)),
						nil,
						QClose{Reply: self(), Tag: 0, Code: 0, Reason: "listener closed"},
					)
					return epLoop(
						qepWithStopping(ep, makeQpend(reply, tag, -1, deadlineAfter(sysTimeNs(), 3000), nil)),
						rd,
					)
				}
			}
			return epLoop(ep, rd)
		}
	}
}

// Endpoint actor entry: spawn the socket reader, then serve.
// local
// !caps: (!io !actors !fs-ro)
func epStart(fd int64, port int64, cfg QuicConfig, cipherPref int64, noMig bool) AlSym {
	me := self()
	rd := spawn(
		func() any {
			return readerStart(fd, me)
		},
		nil,
	)
	monitor(rd)
	return epLoop(
		makeQep(fd, port, cfg, map[any]any{}, map[any]any{}, nil, nil, nil, 0, cipherPref, noMig),
		rd,
	)
}

// Bind a UDP socket on host:port and start a QUIC listener with optional cipher preference and disable_active_migration.
// local
// !caps: (!io !actors !fs-ro)
func listenOpts(host string, port int64, cfg QuicConfig, cipherPref int64, noMig bool) *QuicListener {
	b := acr_net.acrUdpBindOpt(host, port)
	if (b == nil) {
		return nil
	} else {
		fd := alHead(b)
		p := alTail(b)
		pid := spawn(
			func() any {
				return epStart(fd, p, cfg, cipherPref, noMig)
			},
			nil,
		)
		return makeQuiclistener(pid, p, fd)
	}
}

// Bind a UDP socket on host:port and start a QUIC listener with an optional cipher preference OR qc/kex-* bits.
// !caps: (!io !actors !fs-ro)
func quicListenCipher(host string, port int64, cfg QuicConfig, cipherPref int64) *QuicListener {
	return listenOpts(host, port, cfg, cipherPref, nil)
}

// Bind a UDP socket on host:port and start a QUIC listener advertising disable_active_migration (0x0c).
// !caps: (!io !actors !fs-ro)
func quicListenNoMig(host string, port int64, cfg QuicConfig) *QuicListener {
	return listenOpts(host, port, cfg, 0, true)
}

// Bind a UDP socket on host:port (port 0 picks an ephemeral port) and start a QUIC listener.
// !caps: (!io !actors !fs-ro)
func quicListen(host string, port int64, cfg QuicConfig) *QuicListener {
	return quicListenCipher(host, port, cfg, 0)
}

// Bound UDP port of a listener.
func quicListenerPort(l QuicListener) int64 {
	return quiclistenerPort(l)
}

// Ask the listener for the next established connection; the reply is (QRConn tag conn-or-nil).
// !caps: !actors
func quicAcceptAsync(l QuicListener, tag int64, tmo int64) bool {
	return send(quiclistenerPid(l), QAccept{Reply: self(), Tag: tag, Tmo: tmo})
}

// Await any QReply matching tag from peer up to rem ms, fast-failing if peer exits (zero leaked monitors).
// local
// !caps: !actors
func awaitQreply(peer AlPid[QMsg], tag int64, slice int64, rem int64) *QReply {
	w := func() any {
		if (rem <= 0) {
			return 0
		} else if (rem < slice) {
			return rem
		} else {
			return slice
		}
	}()
	got := func() any {
		__xar_msg := alRecvTimeout(w) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(QRBool); ok {
				tg := __xar_v.Tag
				_ = tg
				v := __xar_v.Ok
				_ = v
				if (tg == tag) {
					return QRBool{Tag: tg, Ok: v}
				}
			}
			if __xar_v, ok := __xar_m.(QRInt); ok {
				tg := __xar_v.Tag
				_ = tg
				v := __xar_v.V
				_ = v
				if (tg == tag) {
					return QRInt{Tag: tg, V: v}
				}
			}
			if __xar_v, ok := __xar_m.(QRData); ok {
				tg := __xar_v.Tag
				_ = tg
				d := __xar_v.Data
				_ = d
				f := __xar_v.Fin
				_ = f
				ok := __xar_v.Ok
				_ = ok
				if (tg == tag) {
					return QRData{Tag: tg, Data: d, Fin: f, Ok: ok}
				}
			}
			if __xar_v, ok := __xar_m.(QRConn); ok {
				tg := __xar_v.Tag
				_ = tg
				p := __xar_v.Conn
				_ = p
				if (tg == tag) {
					return QRConn{Tag: tg, Conn: p}
				}
			}
			if __xar_v, ok := __xar_m.(QRInfo); ok {
				tg := __xar_v.Tag
				_ = tg
				info := __xar_v.Info
				_ = info
				if (tg == tag) {
					return QRInfo{Tag: tg, Info: info}
				}
			}
			if __xar_v, ok := __xar_m.(QRPair); ok {
				tg := __xar_v.Tag
				_ = tg
				a := __xar_v.A
				_ = a
				b := __xar_v.B
				_ = b
				if (tg == tag) {
					return QRPair{Tag: tg, A: a, B: b}
				}
			}
			if __xar_v, ok := __xar_m.(QRRpc); ok {
				tg := __xar_v.Tag
				_ = tg
				s := __xar_v.Sid
				_ = s
				d := __xar_v.Data
				_ = d
				f := __xar_v.Fin
				_ = f
				ok := __xar_v.Ok
				_ = ok
				if (tg == tag) {
					return QRRpc{Tag: tg, Sid: s, Data: d, Fin: f, Ok: ok}
				}
			}
			return nil
		}
	}()
	if (!(got == nil)) {
		return got
	} else if (alWrap((rem - w)) <= 0) {
		return nil
	} else if alTruthy(qtx.pidAliveP(peer)) {
		return awaitQreply(
			peer,
			tag,
			func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }(),
			alWrap((rem - w)),
		)
	} else {
		return awaitQreply(peer, tag, 0, 0)
	}
}

// Wait for a reply whose first field matches tag from peer, fast-failing if peer exits.
// macro
func quicAwait(peer any, tag any, wait any, reply any, result any, timedOut any) any {
	return alQuasiquote(alList(alSym("match"), alList(alSym("await-qreply"), alUnquote(peer), alUnquote(tag), 25, alUnquote(wait)), alList(alUnquote(reply), alUnquote(result)), alList(alSym("_"), alUnquote(timedOut))))
}

// Wait up to tmo ms for the next established server connection.
// !caps: (!io !actors)
func quicAccept(l QuicListener, tmo int64) *QuicConn {
	p := quiclistenerPid(l)
	if (!alTruthy(qtx.pidAliveP(p))) {
		return nil
	} else {
		tag := callTag()
		quicAcceptAsync(l, tag, tmo)
		return quicAwait(
			p,
			tag,
			fxSatAdd(imax(0, tmo), 5000),
			QRConn{Tag: tg, Conn: c},
			func() any { if alTruthy(pidp(c)) { return makeQuicconn(c, nil) }; return nil }(),
			nil,
		)
	}
}

// Number of live server connection actors of a listener (handshaking, established or lingering),
// or -1 when the listener does not answer.
// !caps: (!io !actors)
func quicListenerConns(l QuicListener) int64 {
	p := quiclistenerPid(l)
	if (!alTruthy(qtx.pidAliveP(p))) {
		return -1
	} else {
		tag := callTag()
		send(p, QInfo{Reply: self(), Tag: tag})
		return quicAwait(p, tag, 5000, QRInt{Tag: tg, V: v}, v, -1)
	}
}

// Close every connection of the listener, stop it and release its socket; true only when every
// connection actor and the reader confirmed their exit before the socket was closed.
// !caps: (!io !actors)
func quicListenerClose(l QuicListener) bool {
	p := quiclistenerPid(l)
	if (!alTruthy(qtx.pidAliveP(p))) {
		return nil
	} else {
		tag := callTag()
		send(p, QStop{Reply: self(), Tag: tag})
		return quicAwait(p, tag, 60000, QRBool{Tag: tg, Ok: ok}, ok, nil)
	}
}

// Connect to host:port with an optional TLS 1.3 cipher preference (0, 0x1301, 0x1302 or 0x1303) OR qc/kex-* bits.
// !caps: (!io !actors !fs-ro)
func quicConnectCipher(host string, port int64, cfg QuicConfig, tmo int64, cipherPref int64) *QuicConn {
	ip := func() any { if alEqual(host, "localhost") { return "127.0.0.1" }; return host }()
	b := qtx.bindAnyUdp(ip)
	if (b == nil) {
		return nil
	} else {
		fd := alHead(b)
		seed := randomSeed()
		pid := spawn(
			func() any {
				return clientActor(fd, ip, port, cfg, seed, cipherPref)
			},
			nil,
		)
		tag := callTag()
		send(pid, QWaitReady{Reply: self(), Tag: tag, Tmo: tmo})
		ok := quicAwait(pid, tag, fxSatAdd(imax(0, tmo), 5000), QRBool{Tag: tg, Ok: ok}, ok, nil)
		if alTruthy(ok) {
			return makeQuicconn(pid, true)
		} else {
			ctag := callTag()
			callBool(
				makeQuicconn(pid, true),
				QClose{Reply: self(), Tag: ctag, Code: 0, Reason: "connect failed"},
				ctag,
				3000,
			)
			return nil
		}
	}
}

// Connect to host:port (IP literal or "localhost") and complete the authenticated handshake.
// !caps: (!io !actors !fs-ro)
func quicConnect(host string, port int64, cfg QuicConfig, tmo int64) *QuicConn {
	return quicConnectCipher(host, port, cfg, tmo, 0)
}

// Trigger RFC 9000 Section 9 active connection migration on a client connection (rebind UDP socket + PATH_CHALLENGE).
// !caps: (!io !actors)
func quicMigrate(c QuicConn) bool {
	tag := callTag()
	return callBool(c, QMigrate{Reply: self(), Tag: tag}, tag, 10000)
}

// Send a request and wait for its QRInt reply, fast-failing if the connection actor is gone.
// local
// !caps: (!io !actors)
func callInt(c QuicConn, msg QMsg, tag int64, wait int64) int64 {
	p := quicconnPid(c)
	if (!alTruthy(qtx.pidAliveP(p))) {
		return -1
	} else {
		send(p, msg)
		return quicAwait(p, tag, wait, QRInt{Tag: tg, V: v}, v, -1)
	}
}

// Send a request and wait for its QRBool reply, fast-failing if the connection actor is gone.
// local
// !caps: (!io !actors)
func callBool(c QuicConn, msg QMsg, tag int64, wait int64) bool {
	p := quicconnPid(c)
	if (!alTruthy(qtx.pidAliveP(p))) {
		return nil
	} else {
		send(p, msg)
		return quicAwait(p, tag, wait, QRBool{Tag: tg, Ok: v}, v, nil)
	}
}

// Open a bidirectional (bidi t) or unidirectional stream; returns its id or -1.
// !caps: (!io !actors)
func quicOpenStream(c QuicConn, bidi bool) int64 {
	tag := callTag()
	return callInt(c, QOpen{Reply: self(), Tag: tag, Bidi: bidi}, tag, 10000)
}

// Queue data (and optionally FIN) on a stream; returns nil if the stream cannot send.
// !caps: (!io !actors)
func quicStreamSend(c QuicConn, sid int64, data string, fin bool) bool {
	tag := callTag()
	return callBool(c, QSend{Reply: self(), Tag: tag, Sid: sid, Data: data, Fin: fin}, tag, 10000)
}

// Send every chunk of a non-empty list but the last as QSendPart and return the last one.
// local
// !caps: !actors
func sendParts(p AlPid[QMsg], sid int64, cs []string) string {
	if (alTail(cs) == nil) {
		return alHead(cs)
	} else {
		send(p, QSendPart{Sid: sid, Data: alHead(cs)})
		return sendParts(p, sid, alTail(cs))
	}
}

// Queue data (and optionally FIN) on a stream asynchronously in <= 3600 B slab-friendly chunks.
// !caps: !actors
func quicStreamSendAsync(c QuicConn, sid int64, data string, fin bool) bool {
	p := quicconnPid(c)
	return send(
		p,
		QSendAsync{Sid: sid, Data: sendParts(p, sid, qtx.splitSendChunks(data, 3600)), Fin: fin},
	)
}

// Open a stream and queue data (and optionally FIN) in one actor message; returns stream id or -1.
// !caps: (!io !actors)
func quicOpenSend(c QuicConn, bidi bool, data string, fin bool) int64 {
	tag := callTag()
	return callInt(c, QOpenSend{Reply: self(), Tag: tag, Bidi: bidi, Data: data, Fin: fin}, tag, 10000)
}

// Open a bidi stream, send data+FIN in <= 3600 B slab-friendly chunks, and wait up to tmo ms for the
// first response chunk as (sid . (data . fin)), or nil (also nil once quic-set-goaway was set).
// !caps: (!io !actors)
func quicStreamRpc(c QuicConn, data string, tmo int64) *struct{ Head int64; Tail struct{ Head string; Tail bool } } {
	p := quicconnPid(c)
	if (!alTruthy(qtx.pidAliveP(p))) {
		return nil
	} else {
		tag := callTag()
		big := (alLen(data) > 3600)
		cs := func() any { if alTruthy(big) { return qtx.splitSendChunks(data, 3600) }; return nil }()
		sid := func() any { if alTruthy(big) { return callInt(c, QOpenBuf{Reply: self(), Tag: tag, Data: alHead(cs)}, tag, 10000) }; return 0 }()
		rtag := func() any { if alTruthy(big) { return callTag() }; return tag }()
		if (sid < 0) {
			return nil
		} else {
			send(
				p,
				func() any { if alTruthy(big) { return QSendRecv{Reply: self(), Tag: rtag, Sid: sid, Data: sendParts(p, sid, alTail(cs)), Tmo: tmo} }; return QOpenSendRecv{Reply: self(), Tag: tag, Data: data, Tmo: tmo} }(),
			)
			return quicAwait(
				p,
				rtag,
				fxSatAdd(imax(0, tmo), 5000),
				QRRpc{Tag: tg, Sid: s2, Data: d, Fin: fin, Ok: ok},
				func() any { if alTruthy(ok) { return alCons(s2, alCons(d, fin)) }; return nil }(),
				nil,
			)
		}
	}
}

// Record an application-level GOAWAY id on the QUIC connection so quic-stream-rpc fails fast without an extra RPC.
// !caps: (!io !actors)
func quicSetGoaway(c QuicConn, id int64) bool {
	tag := callTag()
	return callBool(c, QSetGoaway{Reply: self(), Tag: tag, Id: id}, tag, 5000)
}

// Initiate an RFC 9001 Section 6.2 self-initiated 1-RTT Key Update; returns nil if not yet permitted.
// !caps: (!io !actors)
func quicKeyUpdate(c QuicConn) bool {
	tag := callTag()
	return callBool(c, QKeyUpdate{Reply: self(), Tag: tag}, tag, 10000)
}

// Send a request and wait for its QRPair reply, returning defval on timeout or dead connection.
// local
// !caps: (!io !actors)
func callPair(c QuicConn, msg QMsg, tag int64, defval struct{ Head int64; Tail int64 }) struct{ Head int64; Tail int64 } {
	p := quicconnPid(c)
	if (!alTruthy(qtx.pidAliveP(p))) {
		return defval
	} else {
		send(p, msg)
		return quicAwait(p, tag, 5000, QRPair{Tag: tg, A: a, B: b}, alCons(a, b), defval)
	}
}

// Return (tx-key-phase . completed-key-updates) for a connection, or (-1 . -1) if closed.
// !caps: (!io !actors)
func quicKeyPhase(c QuicConn) struct{ Head int64; Tail int64 } {
	tag := callTag()
	return callPair(c, QKuInfo{Reply: self(), Tag: tag}, tag, alCons(-1, -1))
}

// Return (gso-bursts . gso-packets) transmitted on this connection, or (0 . 0) if closed.
// !caps: (!io !actors)
func quicGsoStats(c QuicConn) struct{ Head int64; Tail int64 } {
	tag := callTag()
	return callPair(c, QGsoInfo{Reply: self(), Tag: tag}, tag, alCons(0, 0))
}

// Receive available stream data: (data . fin), ("" . nil) on timeout, nil on reset/close/error.
// !caps: (!io !actors)
func quicStreamRecv(c QuicConn, sid int64, tmo int64) *struct{ Head string; Tail bool } {
	p := quicconnPid(c)
	if (!alTruthy(qtx.pidAliveP(p))) {
		return nil
	} else {
		tag := callTag()
		send(p, QRecv{Reply: self(), Tag: tag, Sid: sid, Tmo: tmo})
		return quicAwait(
			p,
			tag,
			fxSatAdd(imax(0, tmo), 5000),
			QRData{Tag: tg, Data: d, Fin: fin, Ok: ok},
			func() any { if alTruthy(ok) { return alCons(d, fin) }; return nil }(),
			nil,
		)
	}
}

// Abort sending on a stream with RESET_STREAM and an application error code.
// !caps: (!io !actors)
func quicStreamReset(c QuicConn, sid int64, code int64) bool {
	tag := callTag()
	return callBool(c, QReset{Reply: self(), Tag: tag, Sid: sid, Code: code}, tag, 10000)
}

// Fire-and-forget cancel of both directions of a stream with one application error code: STOP_SENDING unless
// the peer finished or the stream is our unidirectional one, RESET_STREAM unless it is the peer's; other streams go on.
// !caps: !actors
func quicStreamAbort(c QuicConn, sid int64, code int64) bool {
	return send(quicconnPid(c), QAbort{Sid: sid, Code: code})
}

// Ask for the next peer-initiated stream; the reply is (QRInt tag sid-or--1).
// !caps: !actors
func quicAcceptStreamAsync(c QuicConn, tag int64, tmo int64) bool {
	return send(quicconnPid(c), QAcceptStream{Reply: self(), Tag: tag, Tmo: tmo})
}

// Ask for the next peer-initiated stream plus any already-buffered bidi data; reply is (QRRpc tag sid data fin ok).
// !caps: !actors
func quicAcceptStreamDataAsync(c QuicConn, tag int64, tmo int64) bool {
	return send(quicconnPid(c), QAcceptStreamData{Reply: self(), Tag: tag, Tmo: tmo})
}

// Wait up to tmo ms for the next peer-initiated stream id, or -1.
// !caps: (!io !actors)
func quicAcceptStream(c QuicConn, tmo int64) int64 {
	tag := callTag()
	return callInt(c, QAcceptStream{Reply: self(), Tag: tag, Tmo: tmo}, tag, fxSatAdd(imax(0, tmo), 5000))
}

// Gracefully close: wait (up to 2 s) for queued stream data to be acknowledged, then send an
// application CONNECTION_CLOSE with code and reason.
// !caps: (!io !actors)
func quicClose(c QuicConn, code int64, reason string) bool {
	tag := callTag()
	return callBool(c, QClose{Reply: self(), Tag: tag, Code: code, Reason: reason}, tag, 10000)
}

// Snapshot of congestion, loss and close statistics, or nil if the connection actor is gone.
// !caps: (!io !actors)
func quicStats(c QuicConn) *QuicStats {
	p := quicconnPid(c)
	if (!alTruthy(qtx.pidAliveP(p))) {
		return nil
	} else {
		tag := callTag()
		send(p, QInfo{Reply: self(), Tag: tag})
		return quicAwait(p, tag, 5000, QRInfo{Tag: tg, Info: info}, info, nil)
	}
}

