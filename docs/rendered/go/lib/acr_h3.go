// [Alien pure view (go) | 169 fns, 16 structs | 63 effectful]
// effects: spawn=9
package acr_h3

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
func alRecv() any { return nil }
func alRecvTimeout(ms int64) any { _ = ms; return nil }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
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

// module acr_h3

// export: h3frame, h3data, h3headers, h3settings, h3goaway, h3cancelpush, h3maxpushid, h3unknown, h3request, h3response, h3server, h3client, make-h3request, h3request-method, h3request-path, h3request-authority, h3request-headers, h3request-body, make-h3response, h3response-status, h3response-headers, h3response-body, h3client-conn, qpack-static-count, qpack-static-entry, qpack-encode-int, qpack-decode-int, qpack-encode-field-section, qpack-decode-field-section, h3-encode-frame, h3-encode-frames, h3-decode-frames, h3-header-get, h3-parse-request, h3-parse-response, h3-parse-response-with, h3-control-check, h3-control-check-client, h3-request-frame-check, h3-uni-check, h3-scan-data-bytes, h3-qpack-enc-check, h3-qpack-parse-probe, acr-h3-start, acr-h3-start-opts, acr-h3-start-qpack, acr-h3-port, acr-h3-stop, acr-h3-stop-deadline, acr-h3-connect, acr-h3-connect-qpack, acr-h3-qpack-stats, acr-h3-client-with-authority, acr-h3-request, acr-h3-request-cap, acr-h3-request-cap-result, acr-h3-goaway, acr-h3-client-polling, acr-h3-close

// import acr_net as net

// import acr_supervisor as sup

// import acr_quic as q

// import acr_quic_wire as qw

// import acr_h3_qpack as qp

// import http1_lex as h1x

// import result as res

// Encode v with an n-bit prefix; flags supplies the bits above the prefix in the first byte.
func qpackEncodeInt(flags int64, n int64, v int64) string {
	return qp.qpackEncodeInt(flags, n, v)
}

// Decode an n-bit prefix integer at off as (value . next-offset), or nil when truncated/oversized.
func qpackDecodeInt(s string, off int64, n int64) *struct{ Head int64; Tail int64 } {
	return qp.qpackDecodeInt(s, off, n)
}

// Number of static table entries (99).
func qpackStaticCount() int64 {
	return qp.qpackStaticCount()
}

// Static table entry i as (name . value); i must be 0..98.
func qpackStaticEntry(i int64) struct{ Head string; Tail string } {
	return qp.qpackStaticEntry(i)
}

// Encode a static-only field section (Required Insert Count = 0, Delta Base = 0).
func qpackEncodeFieldSection(fields []struct{ Head string; Tail string }) string {
	return qp.qpackEncodeFieldSectionStatic(fields)
}

// Decode a static-only field section (rejecting dynamic references and Huffman literals).
func qpackDecodeFieldSection(s string) *[]struct{ Head string; Tail string } {
	return qp.qpackDecodeFieldSectionStatic(s)
}

// Value of the first field named name, or "".
func h3HeaderGet(fs []struct{ Head string; Tail string }, name string) string {
	if (fs == nil) {
		return ""
	} else if alEqual(alHead(alHead(fs)), name) {
		return alTail(alHead(fs))
	} else {
		return h3HeaderGet(alTail(fs), name)
	}
}

// HTTP/3 frames; H3Unknown keeps reserved/unknown frame types so receivers can skip them.
type H3Frame interface {
	isH3Frame()
}

type H3Data struct {
	Data string
}

func (H3Data) isH3Frame() {}

type H3Headers struct {
	Block string
}

func (H3Headers) isH3Frame() {}

type H3Settings struct {
	Pairs []struct{ Head int64; Tail int64 }
}

func (H3Settings) isH3Frame() {}

type H3Goaway struct {
	Id int64
}

func (H3Goaway) isH3Frame() {}

type H3CancelPush struct {
	Id int64
}

func (H3CancelPush) isH3Frame() {}

type H3MaxPushId struct {
	Id int64
}

func (H3MaxPushId) isH3Frame() {}

type H3Unknown struct {
	Ftype int64
	Payload string
}

func (H3Unknown) isH3Frame() {}

// Encode a varint the library produced itself; an out-of-range value is a bug.
// local
func vlq(v int64) string {
	e := q.quicVlqEncode(v)
	if (e == nil) {
		panic("acr_h3: varint out of range")
	} else {
		return e
	}
}

// Encode SETTINGS identifier/value pairs.
// local
func encSettings(ps []struct{ Head int64; Tail int64 }, acc []string) string {
	if (ps == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return encSettings(alTail(ps), alCons(alCat(vlq(alHead(alHead(ps))), vlq(alTail(alHead(ps)))), acc))
	}
}

// Frame type and payload of a frame.
// local
func frameParts(f H3Frame) struct{ Head int64; Tail string } {
	__xar_m := f
	if __xar_v, ok := __xar_m.(H3Data); ok {
		d := __xar_v.Data
		_ = d
		return struct{ Head int64; Tail string }{Head: 0, Tail: d}
	}
	if __xar_v, ok := __xar_m.(H3Headers); ok {
		b := __xar_v.Block
		_ = b
		return struct{ Head int64; Tail string }{Head: 1, Tail: b}
	}
	if __xar_v, ok := __xar_m.(H3Settings); ok {
		ps := __xar_v.Pairs
		_ = ps
		return struct{ Head int64; Tail string }{Head: 4, Tail: encSettings(ps, nil)}
	}
	if __xar_v, ok := __xar_m.(H3Goaway); ok {
		id := __xar_v.Id
		_ = id
		return struct{ Head int64; Tail string }{Head: 7, Tail: vlq(id)}
	}
	if __xar_v, ok := __xar_m.(H3CancelPush); ok {
		id := __xar_v.Id
		_ = id
		return struct{ Head int64; Tail string }{Head: 3, Tail: vlq(id)}
	}
	if __xar_v, ok := __xar_m.(H3MaxPushId); ok {
		id := __xar_v.Id
		_ = id
		return struct{ Head int64; Tail string }{Head: 13, Tail: vlq(id)}
	}
	if __xar_v, ok := __xar_m.(H3Unknown); ok {
		ft := __xar_v.Ftype
		_ = ft
		p := __xar_v.Payload
		_ = p
		return struct{ Head int64; Tail string }{Head: ft, Tail: p}
	}
	panic("non-exhaustive")
}

// Wire encoding: type varint, length varint, payload.
func h3EncodeFrame(f H3Frame) string {
	p := frameParts(f)
	return alCat(vlq(alHead(p)), vlq(alLen(alTail(p))), alTail(p))
}

// Append type varint, length varint, and payload of each frame into a single reversed chunk list.
// local
func h3EncParts(fs []H3Frame, acc []string) []string {
	if (fs == nil) {
		return reverse(acc)
	} else {
		p := frameParts(alHead(fs))
		return h3EncParts(
			alTail(fs),
			alCons(alTail(p), alCons(vlq(alLen(alTail(p))), alCons(vlq(alHead(p)), acc))),
		)
	}
}

// Concatenated wire encoding of several frames in a single bytes-concat allocation.
func h3EncodeFrames(fs []H3Frame) string {
	if (fs == nil) {
		return ""
	} else {
		return bytesConcat(h3EncParts(fs, nil))
	}
}

// True for identifiers reserved for greasing (0x1f * N + 0x21).
// local
func reservedId(v int64) bool {
	return ((v >= 33) && (alMod(alWrap((v - 33)), 31) == 0))
}

// True when a SETTINGS payload is a complete list of pairs with no duplicate and no HTTP/2-only ids;
// seen ids live in a map so the duplicate check stays linear.
// local
func settingsValid(s string, off int64, seen map[int64]bool) bool {
	if (off >= alLen(s)) {
		return true
	} else {
		k := q.quicVlqDecode(s, off)
		if (k == nil) {
			return nil
		} else {
			v := q.quicVlqDecode(s, alTail(k))
			if (v == nil) {
				return nil
			} else if ((alHead(k) == 0) || ((alHead(k) >= 2) && (alHead(k) <= 5))) {
				return nil
			} else if alHas(seen, alHead(k)) {
				return nil
			} else {
				return settingsValid(s, alTail(v), alPut(seen, alHead(k), true))
			}
		}
	}
}

// Bind adjacent QUIC varint results without attempting the second read when the first fails.
// macro
func withVlqPair(names any, s any, off any, body ...any) any {
	fst := alHead(names)
	snd := alHead(alTail(names))
	return alQuasiquote(alList(alSym("let*"), alList(alList(alUnquote(fst), alList(alSym("q/quic-vlq-decode"), alUnquote(s), alUnquote(off))), alList(alUnquote(snd), alList(alSym("if"), alList(alSym("null"), alUnquote(fst)), nil, alList(alSym("q/quic-vlq-decode"), alUnquote(s), alList(alSym("cdr"), alUnquote(fst)))))), alUnquoteSplice(body)))
}

// Decode the pairs of a validated SETTINGS payload.
// local
func decSettings(s string, off int64, acc []struct{ Head int64; Tail int64 }) []struct{ Head int64; Tail int64 } {
	return withVlqPair(
		k(v),
		s,
		off,
		func() any { if ((k == nil) || (v == nil)) { return reverse(acc) }; return decSettings(s, alTail(v), alCons(alCons(alHead(k), alHead(v)), acc)) }(),
	)
}

// Decode a payload that must be exactly one varint.
// local
func decOne(p string) int64 {
	r := q.quicVlqDecode(p, 0)
	if ((!(r == nil)) && (alTail(r) == alLen(p))) {
		return alHead(r)
	} else {
		return -1
	}
}

// Build a frame of type ft from its payload; nil for malformed payloads, PUSH_PROMISE and HTTP/2 types.
// local
func makeFrame(ft int64, p string) *H3Frame {
	if (ft == 0) {
		return H3Data{Data: p}
	} else if (ft == 1) {
		return H3Headers{Block: p}
	} else if (ft == 4) {
		if alTruthy(settingsValid(p, 0, map[any]any{})) {
			return H3Settings{Pairs: decSettings(p, 0, nil)}
		} else {
			panic("non-exhaustive")
		}
	} else if ((ft == 3) || (ft == 7) || (ft == 13)) {
		v := decOne(p)
		if (v < 0) {
			return nil
		} else if (ft == 3) {
			return H3CancelPush{Id: v}
		} else if (ft == 7) {
			return H3Goaway{Id: v}
		} else {
			return H3MaxPushId{Id: v}
		}
	} else if ((ft == 2) || (ft == 5) || (ft == 6) || (ft == 8) || (ft == 9)) {
		return nil
	} else {
		return H3Unknown{Ftype: ft, Payload: p}
	}
}

// Status of the frame at off: 1 complete, 0 incomplete, -1 malformed (a varint that does not decode
// although 8 bytes are present); bounds use subtraction so a huge length cannot wrap.
// local
func frameStatus(s string, off int64) int64 {
	t1 := q.quicVlqDecode(s, off)
	if (t1 == nil) {
		if (8 <= alWrap((alLen(s) - off))) {
			return -1
		} else {
			return 0
		}
	} else {
		l1 := q.quicVlqDecode(s, alTail(t1))
		if (l1 == nil) {
			if (8 <= alWrap((alLen(s) - alTail(t1)))) {
				return -1
			} else {
				return 0
			}
		} else if ((alHead(l1) < 0) || (alHead(l1) > alWrap((alLen(s) - alTail(l1))))) {
			return 0
		} else {
			return 1
		}
	}
}

// Decode the complete frame at off as (frame . next).
// local
func frameAt(s string, off int64) *struct{ Head H3Frame; Tail int64 } {
	return withVlqPair(
		t1(l1),
		s,
		off,
		func() any {
			if ((t1 == nil) || (l1 == nil)) {
				return nil
			} else {
				p0 := alTail(l1)
				n := alHead(l1)
				f := func() any { if ((n < 0) || (n > alWrap((alLen(s) - p0)))) { return nil }; return makeFrame(alHead(t1), alSub(s, p0, alWrap((p0 + n)))) }()
				if (f == nil) {
					return nil
				} else {
					return alCons(f, alWrap((p0 + n)))
				}
			}
		}(),
	)
}

// Decode every frame in a complete buffer.
// local
func decFrames(s string, off int64, acc []H3Frame) *[]H3Frame {
	if (off >= alLen(s)) {
		return reverse(acc)
	} else {
		r := frameAt(s, off)
		if (r == nil) {
			return nil
		} else {
			return decFrames(s, alTail(r), alCons(alHead(r), acc))
		}
	}
}

// Decode a complete sequence of frames (a finished request or response stream), or nil.
func h3DecodeFrames(s string) *[]H3Frame {
	return decFrames(s, 0, nil)
}

// An HTTP/3 request as seen by handlers (headers exclude pseudo-header fields).
type H3Request struct {
	Method string
	Path string
	Authority string
	Headers []struct{ Head string; Tail string }
	Body string
}

func makeH3request(method string, path string, authority string, headers []struct{ Head string; Tail string }, body string) H3Request {
	return H3Request{Method: method, Path: path, Authority: authority, Headers: headers, Body: body}
}

// An HTTP/3 response (headers exclude :status).
type H3Response struct {
	Status int64
	Headers []struct{ Head string; Tail string }
	Body string
}

func makeH3response(status int64, headers []struct{ Head string; Tail string }, body string) H3Response {
	return H3Response{Status: status, Headers: headers, Body: body}
}

// Command protocol for pooled per-connection HTTP/3 request worker actors.
type H3WkCmd interface {
	isH3WkCmd()
}

type H3WkRun struct {
	Sid int64
	Qon bool
	Init string
	InitFin bool
}

func (H3WkRun) isH3WkCmd() {}

type H3WkPooled struct{}

func (H3WkPooled) isH3WkCmd() {}

type H3WkStop struct{}

func (H3WkStop) isH3WkCmd() {}

// Control protocol of HTTP/3 server and client helper actors. H3Charge asks a server connection
// actor to reserve n buffered request-body bytes for the sending stream (n <= 0 releases, unanswered).
type H3Ctl interface {
	isH3Ctl()
}

type H3Stop struct {
	Reply AlPid[H3Ack]
	Tag int64
}

func (H3Stop) isH3Ctl() {}

type H3StopDeadline struct {
	Reply AlPid[H3Ack]
	Tag int64
	DlNs int64
}

func (H3StopDeadline) isH3Ctl() {}

type H3GoawaySeen struct {
	Id int64
}

func (H3GoawaySeen) isH3Ctl() {}

type H3PeerSettings struct {
	Qcap int64
	Qblocked int64
}

func (H3PeerSettings) isH3Ctl() {}

type H3QpackEncBytes struct {
	Data string
}

func (H3QpackEncBytes) isH3Ctl() {}

type H3QpackDecBytes struct {
	Data string
}

func (H3QpackDecBytes) isH3Ctl() {}

type H3QpackEncReq struct {
	Reply AlPid[H3Ack]
	Tag int64
	Sid int64
	Fields []struct{ Head string; Tail string }
}

func (H3QpackEncReq) isH3Ctl() {}

type H3QpackDecReq struct {
	Reply AlPid[H3Ack]
	Tag int64
	Sid int64
	Blk string
}

func (H3QpackDecReq) isH3Ctl() {}

type H3QpackCancel struct {
	Sid int64
}

func (H3QpackCancel) isH3Ctl() {}

type H3QpackStats struct {
	Reply AlPid[H3Ack]
	Tag int64
}

func (H3QpackStats) isH3Ctl() {}

type H3Query struct {
	Reply AlPid[H3Ack]
	Tag int64
}

func (H3Query) isH3Ctl() {}

type H3Polling struct {
	Reply AlPid[H3Ack]
	Tag int64
}

func (H3Polling) isH3Ctl() {}

type H3Claim struct {
	Reply AlPid[H3Ack]
	Tag int64
	Ty int64
}

func (H3Claim) isH3Ctl() {}

type H3Charge struct {
	Reply AlPid[H3Ack]
	Tag int64
	N int64
}

func (H3Charge) isH3Ctl() {}

type H3WkDone struct {
	W AlPid[H3WkCmd]
	Sid int64
	Reuse bool
}

func (H3WkDone) isH3Ctl() {}

// Replies to H3Ctl RPCs.
type H3Ack interface {
	isH3Ack()
}

type H3Ok struct {
	Tag int64
	V int64
}

func (H3Ok) isH3Ack() {}

type H3EncReply struct {
	Tag int64
	Blk string
}

func (H3EncReply) isH3Ack() {}

type H3DecReply struct {
	Tag int64
	Fields *[]struct{ Head string; Tail string }
	Err int64
}

func (H3DecReply) isH3Ack() {}

type H3Pair struct {
	Tag int64
	A int64
	B int64
}

func (H3Pair) isH3Ack() {}

// Running HTTP/3 server handle.
type H3Server struct {
	Lst q.Quiclistener
	Pid AlPid[H3Ctl]
	Port int64
}

func makeH3server(lst q.Quiclistener, pid AlPid[H3Ctl], port int64) H3Server {
	return H3Server{Lst: lst, Pid: pid, Port: port}
}

// Connected HTTP/3 client handle: QUIC connection, control stream id, helper actor, authority, and QPACK flag.
type H3Client struct {
	Conn q.Quicconn
	CtlSid int64
	Ctl AlPid[H3Ctl]
	Host string
	Qpack bool
}

func makeH3client(conn q.Quicconn, ctlSid int64, ctl AlPid[H3Ctl], host string, qpack bool) H3Client {
	return H3Client{Conn: conn, CtlSid: ctlSid, Ctl: ctl, Host: host, Qpack: qpack}
}

// Our SETTINGS: QPACK table capacity & blocked stream cap, 64 KiB field sections, plus one grease pair.
// local
func ourSettings(qcap int64, qblocked int64) H3Frame {
	return H3Settings{Pairs: []any{alCons(1, qcap), alCons(7, qblocked), alCons(6, 65536), alCons(64, 7)}}
}

// Control stream preface: stream type 0x00, SETTINGS, then a reserved frame receivers must skip.
// local
func controlPreface(qcap int64, qblocked int64) string {
	return alCat(bytesByte(0), h3EncodeFrame(ourSettings(qcap, qblocked)), h3EncodeFrame(H3Unknown{Ftype: 33, Payload: "grease"}))
}

// Lowercase ASCII header names (RFC 9114 Section 4.2 requires lowercase field names).
// local
func lowerLoop(s string, i int64, acc []string) string {
	if (i >= alLen(s)) {
		return bytesConcat(reverse(acc))
	} else {
		c := alAt(s, i)
		return lowerLoop(
			s,
			alWrap((i + 1)),
			alCons(bytesByte(func() any { if ((c >= 65) && (c <= 90)) { return alWrap((c + 32)) }; return c }()), acc),
		)
	}
}

// Lowercase every header name.
// local
func lowerHeaders(hs []struct{ Head string; Tail string }, acc []struct{ Head string; Tail string }) []struct{ Head string; Tail string } {
	if (hs == nil) {
		return reverse(acc)
	} else {
		return lowerHeaders(
			alTail(hs),
			alCons(alCons(lowerLoop(alHead(alHead(hs)), 0, nil), alTail(alHead(hs))), acc),
		)
	}
}

// True for an RFC 9110 tchar that may appear in an HTTP/3 field name: lowercase letters, digits and
// !#$%&'*+-.^_`|~ (uppercase is malformed in HTTP/3, RFC 9114 Section 4.2).
// local
func tcharLower(c int64) bool {
	return (((c >= 97) && (c <= 122)) ||
		((c >= 48) && (c <= 57)) ||
		(c == 33) ||
		(c == 35) ||
		(c == 36) ||
		(c == 37) ||
		(c == 38) ||
		(c == 39) ||
		(c == 42) ||
		(c == 43) ||
		(c == 45) ||
		(c == 46) ||
		(c == 94) ||
		(c == 95) ||
		(c == 96) ||
		(c == 124) ||
		(c == 126))
}

// True when s[i..] is non-empty and made only of lowercase tchar bytes (an RFC 9110 token).
// local
func tokenLower(s string, i int64) bool {
	if (i >= alLen(s)) {
		return (i > 0)
	} else if alTruthy(tcharLower(alAt(s, i))) {
		return tokenLower(s, alWrap((i + 1)))
	} else {
		return nil
	}
}

// True for any RFC 9110 tchar byte (including uppercase letters, used to validate :method).
// local
func tchar(c int64) bool {
	return (((c >= 65) && (c <= 90)) || alTruthy(tcharLower(c)))
}

// True when s[i..] is non-empty and made only of RFC 9110 tchar bytes.
// local
func tokenOk(s string, i int64) bool {
	if (i >= alLen(s)) {
		return (i > 0)
	} else if alTruthy(tchar(alAt(s, i))) {
		return tokenOk(s, alWrap((i + 1)))
	} else {
		return nil
	}
}

// True for an ASCII letter (A-Z or a-z).
// local
func alphaP(c int64) bool {
	return (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)))
}

// True when s[i..] matches RFC 3986 Section 3.1 scheme tail characters (ALPHA / DIGIT / "+" / "-" / ".").
// local
func schemeTail(s string, i int64) bool {
	if (i >= alLen(s)) {
		return true
	} else {
		c := alAt(s, i)
		if (alTruthy(alphaP(c)) || ((c >= 48) && (c <= 57)) || (c == 43) || (c == 45) || (c == 46)) {
			return schemeTail(s, alWrap((i + 1)))
		} else {
			panic("non-exhaustive")
		}
	}
}

// True when s is a valid RFC 3986 URI scheme.
// local
func schemeOk(s string) bool {
	return ((alLen(s) > 0) && alTruthy(alphaP(alAt(s, 0))) && alTruthy(schemeTail(s, 1)))
}

// True when s contains ASCII space or horizontal tab.
// local
func hasWs(s string) bool {
	return ((bytesFindByte(s, 0, 32) >= 0) || (bytesFindByte(s, 0, 9) >= 0))
}

// True when s is a well-formed RFC 9114 Section 4.3.1 :authority or host value (non-empty host[:port]).
// local
func authorityOk(s string) bool {
	return ((alLen(s) > 0) && alTruthy(h1x.validHostValueP(s)))
}

// True when validated authority a carries an explicit ":port" suffix (RFC 9114 Section 4.4 CONNECT).
// local
func hasPortP(a string) bool {
	n := alLen(a)
	if (n == 0) {
		return nil
	} else if (alAt(a, 0) == 91) {
		rb := bytesFindByte(a, 1, 93)
		return ((rb > 1) && (alWrap((rb + 2)) < n) && (alAt(a, alWrap((rb + 1))) == 58))
	} else {
		return (bytesFindByte(a, 0, 58) > 0)
	}
}

// True when n is a valid field name: a lowercase token, or ':' followed by one for pseudo-headers.
// local
func nameOk(n string) bool {
	if alTruthy(pseudoP(n)) {
		return ((alLen(n) > 1) && alTruthy(tokenLower(alSub(n, 1, alLen(n)), 0)))
	} else {
		return tokenLower(n, 0)
	}
}

// True for a byte allowed in a field value: HTAB, SP, VCHAR or obs-text (RFC 9110 Section 5.5).
// local
func valueByte(b int64) bool {
	return ((b == 9) || ((b >= 32) && (b <= 126)) || (b >= 128))
}

// True when s[i..] holds only field value bytes.
// local
func valueBytes(s string, i int64) bool {
	if (i >= alLen(s)) {
		return true
	} else if alTruthy(valueByte(alAt(s, i))) {
		return valueBytes(s, alWrap((i + 1)))
	} else {
		return nil
	}
}

// True when b is SP or HTAB.
// local
func owsByte(b int64) bool {
	return ((b == 32) || (b == 9))
}

// True when s is not a valid field-content sequence: a control byte (NUL, CR, LF and other CTLs, DEL)
// or leading/trailing SP/HTAB makes the field malformed (RFC 9114 Sections 4.2 and 10.3).
// local
func hasCtl(s string) bool {
	return ((!(alTruthy(valueBytes(s, 0)))) ||
		((alLen(s) > 0) &&
			(alTruthy(owsByte(alAt(s, 0))) || alTruthy(owsByte(alAt(s, alWrap((alLen(s) - 1))))))))
}

// True when field names are lowercase RFC 9110 tokens, every value is valid field-content and every
// pseudo-header precedes the regular fields.
// local
func fieldsValid(fs []struct{ Head string; Tail string }, seenRegular bool) bool {
	if (fs == nil) {
		return true
	} else {
		n := alHead(alHead(fs))
		pseudo := pseudoP(n)
		if ((!alTruthy(nameOk(n))) || alTruthy(hasCtl(alTail(alHead(fs))))) {
			return nil
		} else if (alTruthy(pseudo) && alTruthy(seenRegular)) {
			return nil
		} else {
			return fieldsValid(alTail(fs), alOr(seenRegular, func() any { return (!alTruthy(pseudo)) }))
		}
	}
}

// True for a pseudo-header field name (leading colon).
// local
func pseudoP(n string) bool {
	return ((alLen(n) > 0) && (alAt(n, 0) == 58))
}

// True for connection-specific fields that make an HTTP/3 message malformed (RFC 9114 Section 4.2);
// te is allowed only with the value "trailers".
// local
func connSpecific(n string, v string) bool {
	return (alEqual(n, "connection") ||
		alEqual(n, "keep-alive") ||
		alEqual(n, "proxy-connection") ||
		alEqual(n, "transfer-encoding") ||
		alEqual(n, "upgrade") ||
		(alEqual(n, "te") && (!(alEqual(v, "trailers")))))
}

// True when every pseudo-header is one of allowed and appears once, no connection-specific field is present,
// and te: trailers appears at most once (RFC 9114 Sections 4.2 and 4.3).
// local
func fieldsAllowed(fs []struct{ Head string; Tail string }, allowed []string, seen []string) bool {
	if (fs == nil) {
		return true
	} else {
		n := alHead(alHead(fs))
		if alTruthy(connSpecific(n, alTail(alHead(fs)))) {
			return nil
		} else if alEqual(n, "te") {
			if (!(member("te", seen) == nil)) {
				return nil
			} else {
				return fieldsAllowed(alTail(fs), allowed, alCons("te", seen))
			}
		} else if alTruthy(pseudoP(n)) {
			if ((member(n, allowed) == nil) || (!(member(n, seen) == nil))) {
				return nil
			} else {
				return fieldsAllowed(alTail(fs), allowed, alCons(n, seen))
			}
		} else {
			return fieldsAllowed(alTail(fs), allowed, seen)
		}
	}
}

// Number of fields named name.
// local
func countField(fs []struct{ Head string; Tail string }, name string, acc int64) int64 {
	if (fs == nil) {
		return acc
	} else {
		return countField(
			alTail(fs),
			name,
			func() any { if alEqual(alHead(alHead(fs)), name) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// True when :authority and host headers (when present) are valid and consistent (RFC 9114 Section 4.3.1).
// local
func hostAuthorityOk(fs []struct{ Head string; Tail string }) bool {
	ac := countField(fs, ":authority", 0)
	hc := countField(fs, "host", 0)
	au := h3HeaderGet(fs, ":authority")
	ho := h3HeaderGet(fs, "host")
	return ((hc <= 1) &&
		((ac == 0) || alTruthy(authorityOk(au))) &&
		((hc == 0) ||
			(alTruthy(authorityOk(ho)) &&
				((ac == 0) || alEqual(lowerLoop(au, 0, nil), lowerLoop(ho, 0, nil))))))
}

// True when :path is valid for the request scheme and method (RFC 9114 Section 4.3.1).
// local
func pathOk(m string, sc string, p string) bool {
	sl := lowerLoop(sc, 0, nil)
	return ((alLen(p) > 0) &&
		(!alTruthy(hasWs(p))) &&
		((!(alEqual(sl, "http") || alEqual(sl, "https"))) ||
			(alAt(p, 0) == 47) ||
			(alEqual(m, "OPTIONS") && alEqual(p, "*"))))
}

// True for a well-formed request header section: valid names/values, only request pseudo-headers, each at
// most once, valid :method token, consistent :authority/host, and :scheme plus :path for every method but CONNECT.
// local
func requestFieldsOk(fs []struct{ Head string; Tail string }) bool {
	m := h3HeaderGet(fs, ":method")
	sc := h3HeaderGet(fs, ":scheme")
	p := h3HeaderGet(fs, ":path")
	return (alTruthy(fieldsValid(fs, nil)) &&
		alTruthy(fieldsAllowed(fs, []any{":method", ":scheme", ":authority", ":path"}, nil)) &&
		alTruthy(tokenOk(m, 0)) &&
		alTruthy(hostAuthorityOk(fs)) &&
		alTruthy(func() any {
			if alEqual(m, "CONNECT") {
				return alAnd(
					(countField(fs, ":scheme", 0) == 0),
					func() any {
						return alAnd(
							(countField(fs, ":path", 0) == 0),
							func() any {
								return alAnd(
									(countField(fs, ":authority", 0) == 1),
									func() any {
										return hasPortP(h3HeaderGet(fs, ":authority"))
									},
								)
							},
						)
					},
				)
			} else {
				return alAnd(schemeOk(sc), func() any { return pathOk(m, sc, p) })
			}
		}()))
}

// True for a well-formed response header section: valid names and exactly one :status pseudo-header.
// local
func responseFieldsOk(fs []struct{ Head string; Tail string }) bool {
	return (alTruthy(fieldsValid(fs, nil)) &&
		alTruthy(fieldsAllowed(fs, []any{":status"}, nil)) &&
		(countField(fs, ":status", 0) == 1))
}

// True when a decoded trailer section is well formed: valid names, no pseudo-headers, no
// connection-specific fields, and no forbidden framing/routing trailers (RFC 9114 Section 4.1, RFC 9110 Section 6.5.1).
// local
func trailersFieldsOk(fs *[]struct{ Head string; Tail string }) bool {
	return ((!(fs == nil)) &&
		alTruthy(fieldsValid(fs, nil)) &&
		alTruthy(fieldsAllowed(fs, nil, nil)) &&
		(countField(fs, "content-length", 0) == 0) &&
		(countField(fs, "host", 0) == 0) &&
		(countField(fs, "te", 0) == 0))
}

// Regular (non-pseudo) fields in order.
// local
func regularFields(fs []struct{ Head string; Tail string }, acc []struct{ Head string; Tail string }) []struct{ Head string; Tail string } {
	if (fs == nil) {
		return reverse(acc)
	} else {
		return regularFields(
			alTail(fs),
			func() any { if alTruthy(pseudoP(alHead(alHead(fs)))) { return acc }; return alCons(alHead(fs), acc) }(),
		)
	}
}

// Split DATA bodies into frames of at most 16 KiB (zero-copy fast path for <= 16 KiB).
// local
func dataFrames(body string, off int64, acc []H3Frame) []H3Frame {
	if ((off == 0) && (alLen(body) == 0)) {
		return nil
	} else if ((off == 0) && (alLen(body) <= 16384)) {
		return []any{H3Data{Data: body}}
	} else if (off >= alLen(body)) {
		return reverse(acc)
	} else {
		e := func() any { if (alWrap((off + 16384)) < alLen(body)) { return alWrap((off + 16384)) }; return alLen(body) }()
		return dataFrames(body, e, alCons(H3Data{Data: alSub(body, off, e)}, acc))
	}
}

// Parse a decimal string of 1..18 digits, or -1.
// local
func parseDec(s string, i int64, acc int64) int64 {
	if ((alLen(s) == 0) || (alLen(s) > 18)) {
		return -1
	} else if (i >= alLen(s)) {
		return acc
	} else if ((alAt(s, i) >= 48) && (alAt(s, i) <= 57)) {
		return parseDec(s, alWrap((i + 1)), alWrap((alWrap((acc * 10)) + alWrap((alAt(s, i) - 48)))))
	} else {
		return -1
	}
}

// True when content-length appears at most once with a decimal value that (when check) equals the
// received body length; duplicate, empty or non-numeric values are malformed.
// local
func lengthOk(fields []struct{ Head string; Tail string }, n int64, check bool) bool {
	k := countField(fields, "content-length", 0)
	if (k == 0) {
		return true
	} else if (k > 1) {
		return nil
	} else {
		v := parseDec(h3HeaderGet(fields, "content-length"), 0, 0)
		return ((v >= 0) && ((!alTruthy(check)) || (v == n)))
	}
}

// Parse a three-digit :status value in 100..599, or -1.
// local
func parseStatus(s string) int64 {
	if (!(alLen(s) == 3)) {
		return -1
	} else {
		a := alWrap((alAt(s, 0) - 48))
		b := alWrap((alAt(s, 1) - 48))
		c := alWrap((alAt(s, 2) - 48))
		if ((a < 1) || (a > 5) || (b < 0) || (b > 9) || (c < 0) || (c > 9)) {
			return -1
		} else {
			return alWrap((alWrap((a * 100)) + alWrap((alWrap((b * 10)) + c))))
		}
	}
}

// Preserve connection-level framing errors without allocating a frame list.
type H3Parsed struct {
	Code int64
	Fields []struct{ Head string; Tail string }
	Status int64
	Body string
}

func makeH3parsed(code int64, fields []struct{ Head string; Tail string }, status int64, body string) H3Parsed {
	return H3Parsed{Code: code, Fields: fields, Status: status, Body: body}
}

// Bound work on frames that make no progress on headers or body bytes.
// local
func ignorableFrameLimit() int64 {
	return 8192
}

// Maximum interim 1xx HEADERS frames accepted on one response stream (matches HTTP/1.1).
// local
func interimLimit() int64 {
	return 8
}

// Charge empty DATA and extensions only, after checking for forbidden frame types.
// local
func ignorableFrame(ft int64, n int64) bool {
	if (ft == 0) {
		return (n == 0)
	} else {
		return (!(ft == 1))
	}
}

// Connection-level error for a prohibited type or truncated frame header/payload.
// local
func messageFrameError(ft int64, valid bool, response bool) int64 {
	if (ft == 5) {
		if alTruthy(response) {
			return 264
		} else {
			return 261
		}
	} else if alTruthy(reqForbidden(ft)) {
		return 261
	} else if (!alTruthy(valid)) {
		return 262
	} else {
		return 0
	}
}

// Verify initial headers. A valid interim response has status 1 until final headers arrive.
// local
func messageStatus(fs []struct{ Head string; Tail string }, response bool) int64 {
	if (fs == nil) {
		return -1
	} else if (!alTruthy(response)) {
		if alTruthy(requestFieldsOk(fs)) {
			return 0
		} else {
			return -1
		}
	} else if (!alTruthy(responseFieldsOk(fs))) {
		return -1
	} else {
		st := parseStatus(h3HeaderGet(fs, ":status"))
		if ((st < 0) || (st == 101)) {
			return -1
		} else if (st >= 200) {
			return st
		} else if ((countField(fs, "content-length", 0) > 0) || (countField(fs, "transfer-encoding", 0) > 0)) {
			return -1
		} else {
			return 1
		}
	}
}

// Static QPACK field-section decoder adapter returning (fields . timed-out).
// local
func decodeStatic(blk string) struct{ Head *[]struct{ Head string; Tail string }; Tail bool } {
	return struct{ Head *[]struct{ Head string; Tail string }; Tail bool }{Head: qpackDecodeFieldSection(blk), Tail: nil}
}

// Assemble DATA in an affine, growing buffer, with no per-frame slices or retained list cells.
// Negative status (-1 malformed, -2 QPACK timeout) still checks frame envelopes but stops collecting payloads.
// local
// !caps: !e
// !unique: body: !strbuf
func messageLoop(wire string, off int64, left int64, interim int64, response bool, decode func(string) struct{ Head *[]struct{ Head string; Tail string }; Tail bool }, fs []struct{ Head string; Tail string }, st int64, body Strbuf, trailers bool) H3Parsed {
	if (off == alLen(wire)) {
		return makeH3parsed(
			func() any { if (st == -2) { return -1 }; return 0 }(),
			fs,
			st,
			func() any { if (st < 0) { return "" }; return strbufToStr(body) }(),
		)
	} else {
		size := alLen(wire)
		typeOk := qw.vlqOk(wire, off, size)
		ft := func() any { if alTruthy(typeOk) { return qw.vlqAt(wire, off) }; return -1 }()
		lo := func() any { if alTruthy(typeOk) { return alWrap((off + qw.vlqSizeAt(wire, off))) }; return off }()
		lenOk := alAnd(typeOk, func() any { return qw.vlqOk(wire, lo, size) })
		p := func() any { if alTruthy(lenOk) { return alWrap((lo + qw.vlqSizeAt(wire, lo))) }; return off }()
		n := func() any { if alTruthy(lenOk) { return qw.vlqAt(wire, lo) }; return 0 }()
		rem := func() any { if alTruthy(ignorableFrame(ft, n)) { return alWrap((left - 1)) }; return left }()
		err := messageFrameError(ft, alAnd(lenOk, func() any { return (n <= alWrap((size - p))) }), response)
		end := func() any { if (err == 0) { return alWrap((p + n)) }; return p }()
		if (err > 0) {
			return makeH3parsed(err, nil, -1, "")
		} else if (rem < 0) {
			return makeH3parsed(0, nil, -1, "")
		} else if (st < 0) {
			return messageLoop(wire, end, rem, interim, response, decode, nil, st, body, nil)
		} else if (ft == 0) {
			if ((fs == nil) || alTruthy(trailers)) {
				return messageLoop(wire, end, rem, interim, response, decode, nil, -1, body, nil)
			} else if (n == 0) {
				return messageLoop(wire, end, rem, interim, response, decode, fs, st, body, nil)
			} else {
				return messageLoop(
					wire,
					end,
					rem,
					interim,
					response,
					decode,
					fs,
					st,
					strbufPushSliceBang(body, wire, p, end),
					nil,
				)
			}
		} else if (ft == 1) {
			if (fs == nil) {
				dec := decode(alSub(wire, p, end))
				fields := alHead(dec)
				status := func() any { if alTruthy(alTail(dec)) { return -2 }; return messageStatus(fields, response) }()
				if ((status == 1) && (interim >= interimLimit())) {
					return makeH3parsed(0, nil, -1, "")
				} else {
					return messageLoop(
						wire,
						end,
						rem,
						func() any { if (status == 1) { return alWrap((interim + 1)) }; return interim }(),
						response,
						decode,
						func() any { if ((status < 0) || (status == 1)) { return nil }; return fields }(),
						status,
						body,
						nil,
					)
				}
			} else if (!alTruthy(trailers)) {
				dec := decode(alSub(wire, p, end))
				if alTruthy(alTail(dec)) {
					return messageLoop(wire, end, rem, interim, response, decode, nil, -2, body, nil)
				} else if alTruthy(trailersFieldsOk(alHead(dec))) {
					return messageLoop(wire, end, rem, interim, response, decode, fs, st, body, true)
				} else {
					return messageLoop(wire, end, rem, interim, response, decode, nil, -1, body, nil)
				}
			} else {
				return messageLoop(wire, end, rem, interim, response, decode, nil, -1, body, nil)
			}
		} else {
			return messageLoop(wire, end, rem, interim, response, decode, fs, st, body, trailers)
		}
	}
}

// Build a validated request, checking content-length against the assembled DATA.
// local
func parsedRequest(p H3Parsed) *H3Request {
	fs := h3parsedFields(p)
	body := h3parsedBody(p)
	if ((fs == nil) || (!(alTruthy(lengthOk(fs, alLen(body), true))))) {
		return nil
	} else {
		return makeH3request(
			h3HeaderGet(fs, ":method"),
			h3HeaderGet(fs, ":path"),
			h3HeaderGet(fs, ":authority"),
			regularFields(fs, nil),
			body,
		)
	}
}

// Build a final response; HEAD, 204 and 304 forbid content independently of content-length.
// local
func parsedResponse(p H3Parsed, head bool) *H3Response {
	fs := h3parsedFields(p)
	body := h3parsedBody(p)
	st := h3parsedStatus(p)
	noContent := alOr(head, func() any { return ((st == 204) || (st == 304)) })
	if ((fs == nil) ||
		(alTruthy(noContent) && (alLen(body) > 0)) ||
		(!(alTruthy(lengthOk(fs, alLen(body), (!alTruthy(noContent))))))) {
		return nil
	} else {
		return makeH3response(st, regularFields(fs, nil), body)
	}
}

// Parse a complete request with static QPACK, or nil on malformed or excessive framing.
func h3ParseRequest(wire string) *H3Request {
	return parsedRequest(messageLoop(wire, 0, ignorableFrameLimit(), 0, nil, decodeStatic, nil, 0, strbufNew(0), nil))
}

// Parse a complete response with static QPACK, skipping valid interim responses.
func h3ParseResponse(wire string, head bool) *H3Response {
	return parsedResponse(
		messageLoop(wire, 0, ignorableFrameLimit(), 0, true, decodeStatic, nil, 0, strbufNew(0), nil),
		head,
	)
}

// Parse a complete response with a caller-provided QPACK decoder for both headers and trailers.
// !caps: !e
func h3ParseResponseWith(wire string, head bool, decode func(string) *[]struct{ Head string; Tail string }) *H3Response {
	return parsedResponse(
		messageLoop(
			wire,
			0,
			ignorableFrameLimit(),
			0,
			true,
			func(blk string) any {
				return alCons(decode(blk), nil)
			},
			nil,
			0,
			strbufNew(0),
			nil,
		),
		head,
	)
}

// Drop pseudo-headers, content-length, connection-specific, and invalid/CTL-bearing fields so
// the library-generated message stays well formed and immune to header injection.
// local
func userHeaders(hs []struct{ Head string; Tail string }, acc []struct{ Head string; Tail string }) []struct{ Head string; Tail string } {
	if (hs == nil) {
		return reverse(acc)
	} else {
		n := alHead(alHead(hs))
		v := alTail(alHead(hs))
		return userHeaders(
			alTail(hs),
			func() any {
				if (alTruthy(pseudoP(n)) ||
					(!alTruthy(nameOk(n))) ||
					alTruthy(hasCtl(v)) ||
					alEqual(n, "content-length") ||
					alEqual(n, "te") ||
					alTruthy(connSpecific(n, v))) {
					return acc
				} else {
					return alCons(alHead(hs), acc)
				}
			}(),
		)
	}
}

// Response header fields for r. A HEAD response sends no content (RFC 9110 8.6): a strict decimal content-length
// supplied by the handler is the GET length it reports; without one the body length is used when a body was
// supplied, and content-length is omitted for an empty body.
// local
func responseFields(r H3Response, head bool) []struct{ Head string; Tail string } {
	body := h3responseBody(r)
	st := h3responseStatus(r)
	bare := ((st == 204) || (st == 304))
	uhs := h3responseHeaders(r)
	hcl := func() any { if alTruthy(head) { return parseDec(h3HeaderGet(lowerHeaders(uhs, nil), "content-length"), 0, 0) }; return -1 }()
	cl := func() any {
		if alTruthy(bare) {
			return nil
		} else if (hcl >= 0) {
			return []any{alCons("content-length", alStr(hcl))}
		} else if (alTruthy(head) && (alLen(body) == 0)) {
			return nil
		} else {
			return []any{alCons("content-length", alStr(alLen(body)))}
		}
	}()
	if (uhs == nil) {
		return alCons(alCons(":status", alStr(st)), cl)
	} else {
		return append([]any{alCons(":status", alStr(st))}, userHeaders(lowerHeaders(uhs, nil), nil), cl)
	}
}

// Wire form of a response using a pre-encoded QPACK header block blk.
// local
func responseWireBlk(r H3Response, head bool, blk string) string {
	st := h3responseStatus(r)
	return h3EncodeFrames(alCons(H3Headers{Block: blk}, func() any { if (alTruthy(head) || (st == 204) || (st == 304)) { return nil }; return dataFrames(h3responseBody(r), 0, nil) }()))
}

// Wire form of a response using static-only QPACK encoding.
// local
func responseWire(r H3Response, head bool) string {
	return responseWireBlk(r, head, qpackEncodeFieldSection(responseFields(r, head)))
}

// H3 connection error for the first frame that may not appear on a request stream (RFC 9114 Sections
// 7.1, 7.2): HTTP/2-only types (0x02, 0x06, 0x08, 0x09) and control-only frames (CANCEL_PUSH,
// SETTINGS, GOAWAY, MAX_PUSH_ID) are H3_FRAME_UNEXPECTED (261), as is a client's PUSH_PROMISE; a
// server's PUSH_PROMISE is H3_ID_ERROR (264) since push is never enabled, and a frame truncated by the
// end of the stream is H3_FRAME_ERROR (262). Budget exhaustion is stream-local, so returns 0.
// local
func requestFrameCode(s string, off int64, fromServer bool, left int64) int64 {
	if (off == alLen(s)) {
		return 0
	} else {
		return withVlqPair(
			t1(l1),
			s,
			off,
			func() any {
				ft := func() any { if (t1 == nil) { return -1 }; return alHead(t1) }()
				err := messageFrameError(
					ft,
					((!(l1 == nil)) && (alHead(l1) <= alWrap((alLen(s) - alTail(l1))))),
					fromServer,
				)
				if ((err > 0) || (l1 == nil)) {
					return err
				} else if (!(alTruthy(ignorableFrame(ft, alHead(l1))))) {
					return requestFrameCode(s, alWrap((alTail(l1) + alHead(l1))), fromServer, left)
				} else if (left == 0) {
					return 0
				} else {
					return requestFrameCode(s, alWrap((alTail(l1) + alHead(l1))), fromServer, alWrap((left - 1)))
				}
			}(),
		)
	}
}

// Frame types never allowed on a request stream (RFC 9114 Section 7.2): reserved HTTP/2 types, SETTINGS,
// PUSH_PROMISE, GOAWAY and MAX_PUSH_ID.
// local
func reqForbidden(ft int64) bool {
	return (((ft >= 2) && (ft <= 9)) || (ft == 13))
}

// Test hook: the H3 connection error for a complete request (from-server nil) or response stream, or 0.
func h3RequestFrameCheck(wire string, fromServer bool) int64 {
	return requestFrameCode(wire, 0, fromServer, ignorableFrameLimit())
}

// Incremental response scan for the wire/body caps. Negative ft marks start (-1), a framing error (-2),
// or an exhausted frame budget (-3). hb holds a split header; left counts ignorable frame slots; hdrs
// counts HEADERS frames and phase tracks DATA/trailers (0 before DATA, 1 after DATA, 2 after trailers).
type H3Scan struct {
	Ft int64
	Rem int64
	Data int64
	Hb string
	Left int64
	Hdrs int64
	Phase int64
}

func makeH3scan(ft int64, rem int64, data int64, hb string, left int64, hdrs int64, phase int64) H3Scan {
	return H3Scan{Ft: ft, Rem: rem, Data: data, Hb: hb, Left: left, Hdrs: hdrs, Phase: phase}
}

// Advance the response byte counter without per-frame allocations. Only a split header needs copying.
// local
func scanChunkLoop(s string, i int64, ft int64, rem int64, n int64, hb string, left int64, hdrs int64, phase int64) H3Scan {
	if ((i >= alLen(s)) || (ft <= -2)) {
		return makeH3scan(ft, rem, n, hb, left, hdrs, phase)
	} else if (rem > 0) {
		k := func() any { if (rem < alWrap((alLen(s) - i))) { return rem }; return alWrap((alLen(s) - i)) }()
		return scanChunkLoop(
			s,
			alWrap((i + k)),
			ft,
			alWrap((rem - k)),
			func() any { if (ft == 0) { return alWrap((n + k)) }; return n }(),
			"",
			left,
			hdrs,
			phase,
		)
	} else {
		carry := alLen(hb)
		start := func() any { if (carry == 0) { return i }; return 0 }()
		end := func() any { if (alWrap((i + 16)) < alLen(s)) { return alWrap((i + 16)) }; return alLen(s) }()
		b := func() any { if (carry == 0) { return s }; return alCat(hb, alSub(s, i, end)) }()
		typeOk := qw.vlqOk(b, start, alLen(b))
		ty := func() any { if alTruthy(typeOk) { return qw.vlqAt(b, start) }; return -1 }()
		lo := func() any { if alTruthy(typeOk) { return alWrap((start + qw.vlqSizeAt(b, start))) }; return start }()
		lenOk := alAnd(typeOk, func() any { return qw.vlqOk(b, lo, alLen(b)) })
		if (alTruthy(reqForbidden(ty)) || ((!alTruthy(lenOk)) && (alWrap((alLen(b) - lo)) >= 8))) {
			return makeH3scan(-2, 0, n, "", left, hdrs, phase)
		} else if alTruthy(lenOk) {
			next := alWrap((lo + qw.vlqSizeAt(b, lo)))
			size := qw.vlqAt(b, lo)
			slots := func() any { if alTruthy(ignorableFrame(ty, size)) { return alWrap((left - 1)) }; return left }()
			hdrOver := func() any {
				if (ty == 1) {
					if (phase == 0) {
						return (hdrs >= alWrap((interimLimit() + 2)))
					} else if (phase == 1) {
						return nil
					} else {
						return true
					}
				} else if ((ty == 0) && (phase == 0)) {
					return (hdrs > alWrap((interimLimit() + 1)))
				} else {
					return nil
				}
			}()
			nhdrs := func() any { if (ty == 1) { return alWrap((hdrs + 1)) }; return hdrs }()
			nphase := func() any {
				if ((ty == 1) && (phase == 1)) {
					return 2
				} else if ((ty == 0) && (phase == 0) && (hdrs > 0)) {
					return 1
				} else {
					return phase
				}
			}()
			if ((slots < 0) || alTruthy(hdrOver)) {
				return makeH3scan(-3, 0, n, "", 0, nhdrs, nphase)
			} else {
				return scanChunkLoop(
					s,
					func() any { if (carry == 0) { return next }; return alWrap((i + alWrap((next - carry)))) }(),
					ty,
					size,
					n,
					"",
					slots,
					nhdrs,
					nphase,
				)
			}
		} else {
			return makeH3scan(ft, 0, n, alCat(hb, alSub(s, i, alLen(s))), left, hdrs, phase)
		}
	}
}

// Count DATA while receiving, so over-cap responses can be refused before FIN.
// local
func scanChunk(sc H3Scan, s string, i int64) H3Scan {
	return scanChunkLoop(
		s,
		i,
		h3scanFt(sc),
		h3scanRem(sc),
		h3scanData(sc),
		h3scanHb(sc),
		h3scanLeft(sc),
		h3scanHdrs(sc),
		h3scanPhase(sc),
	)
}

// Test hook: DATA bytes counted across chunks, -1 for a bad header, or -2 for frame-budget exhaustion.
func h3ScanDataBytes(chunks []string) int64 {
	sc := scanAll(makeH3scan(-1, 0, 0, "", ignorableFrameLimit(), 0, 0), chunks)
	ft := h3scanFt(sc)
	if (ft == -3) {
		return -2
	} else if (ft == -2) {
		return -1
	} else {
		return h3scanData(sc)
	}
}

// Scan every chunk in order.
// local
func scanAll(sc H3Scan, cs []string) H3Scan {
	if (cs == nil) {
		return sc
	} else {
		return scanAll(scanChunk(sc, alHead(cs), 0), alTail(cs))
	}
}

// Scan a response stream as chunks arrive. Pass FIN or bad framing to the final parser but report the
// ignorable-frame budget, byte caps (64 MiB raw or cap + 128 KiB) and deadline separately.
// local
// !caps: (!io !actors)
func readResponse(c q.Quicconn, sid int64, acc []string, total int64, sc H3Scan, fin bool, cap_2 int64, deadline int64) struct{ Head AlSym; Tail string } {
	left := alWrap(alDiv(alWrap((deadline - sysTimeNs())), 1000000))
	raw := func() any { if ((cap_2 >= 0) && (cap_2 < alWrap((67108864 - 131072)))) { return alWrap((cap_2 + 131072)) }; return 67108864 }()
	if (h3scanFt(sc) == -3) {
		return struct{ Head AlSym; Tail string }{Head: alSym("frame-budget"), Tail: ""}
	} else if ((!(h3scanFt(sc) == -2)) && ((total > raw) || ((cap_2 >= 0) && (h3scanData(sc) > cap_2)))) {
		return struct{ Head AlSym; Tail string }{Head: alSym("too-large"), Tail: ""}
	} else if (alTruthy(fin) || (h3scanFt(sc) == -2)) {
		return struct{ Head AlSym; Tail string }{Head: alSym("ok"), Tail: func() any { if (alTail(acc) == nil) { return alHead(acc) }; return bytesConcat(reverse(acc)) }()}
	} else if (left <= 0) {
		return struct{ Head AlSym; Tail string }{Head: alSym("timeout"), Tail: ""}
	} else {
		r := q.quicStreamRecv(c, sid, func() any { if (left < 5000) { return left }; return 5000 }())
		if (r == nil) {
			return struct{ Head AlSym; Tail string }{Head: alSym("transport"), Tail: ""}
		} else {
			return readResponse(
				c,
				sid,
				alCons(alHead(r), acc),
				alWrap((total + alLen(alHead(r)))),
				scanChunk(sc, alHead(r), 0),
				alTail(r),
				cap_2,
				deadline,
			)
		}
	}
}

// Abort only this stream, then drain for up to 10 s to return connection credit and collect the stream state.
// local
// !caps: (!io !actors)
func cancelStream(c q.Quicconn, sid int64, code int64) bool {
	q.quicStreamAbort(c, sid, code)
	spawn(
		func() any {
			return drainUntil(c, sid, alWrap((sysTimeNs() + 10000000000)))
		},
		nil,
	)
	return true
}

// Look up setting identifier k in decoded SETTINGS pairs, returning defval when absent.
// local
func settingVal(ps []struct{ Head int64; Tail int64 }, k int64, defval int64) int64 {
	if (ps == nil) {
		return defval
	} else if (alHead(alHead(ps)) == k) {
		return alTail(alHead(ps))
	} else {
		return settingVal(alTail(ps), k, defval)
	}
}

// Outcome of examining a frame at off in a control stream buffer: code 0 means more data is needed, 1
// means one frame was consumed (next offset, GOAWAY id or -1, SETTINGS flag, peer QPACK cap & blocked),
// and any code >= 256 is the H3 error to close the connection with.
type H3CtlStep struct {
	Code int64
	Next int64
	Goaway int64
	Settings bool
	Qcap int64
	Qblk int64
}

func makeH3ctlstep(code int64, next int64, goaway int64, settings bool, qcap int64, qblk int64) H3CtlStep {
	return H3CtlStep{Code: code, Next: next, Goaway: goaway, Settings: settings, Qcap: qcap, Qblk: qblk}
}

// Largest control stream buffer kept while waiting for a frame to complete (64 KiB).
// local
func ctlBufMax() int64 {
	return 65536
}

// H3 error for a complete control frame at off that failed to decode: malformed SETTINGS is
// H3_SETTINGS_ERROR, other malformed known frames H3_FRAME_ERROR and reserved HTTP/2 or
// PUSH_PROMISE types H3_FRAME_UNEXPECTED, all preceded by the SETTINGS-first rule.
// local
func badCtlCode(buf string, off int64, got bool) int64 {
	t1 := q.quicVlqDecode(buf, off)
	ft := func() any { if (t1 == nil) { return -1 }; return alHead(t1) }()
	if (ft == 4) {
		if alTruthy(got) {
			return 261
		} else {
			return 265
		}
	} else if (!alTruthy(got)) {
		return 266
	} else if ((ft == 3) || (ft == 7) || (ft == 13)) {
		return 262
	} else {
		return 261
	}
}

// Declared payload length of the frame at off in buf, or -1 while its header is incomplete.
// local
func declaredLen(buf string, off int64) int64 {
	return withVlqPair(t1(l1), buf, off, func() any { if (l1 == nil) { return -1 }; return alHead(l1) }())
}

// Apply the control stream rules (RFC 9114 Sections 5.2, 6.2.1, 7.2, 9) to the frame at off in buf.
// local
func controlNext(buf string, off int64, got bool, client bool, last int64) H3CtlStep {
	st := frameStatus(buf, off)
	if (st < 0) {
		return makeH3ctlstep(262, 0, -1, nil, 0, 0)
	} else if (declaredLen(buf, off) > ctlBufMax()) {
		return makeH3ctlstep(263, 0, -1, nil, 0, 0)
	} else if (st == 0) {
		if (alWrap((alLen(buf) - off)) > alWrap((ctlBufMax() + 16))) {
			return makeH3ctlstep(263, 0, -1, nil, 0, 0)
		} else {
			return makeH3ctlstep(0, 0, -1, nil, 0, 0)
		}
	} else {
		r := frameAt(buf, off)
		if (r == nil) {
			return makeH3ctlstep(badCtlCode(buf, off, got), 0, -1, nil, 0, 0)
		} else {
			nx := alTail(r)
			__xar_m := alHead(r)
			if __xar_v, ok := __xar_m.(H3Settings); ok {
				ps := __xar_v.Pairs
				_ = ps
				if alTruthy(got) {
					return makeH3ctlstep(261, 0, -1, nil, 0, 0)
				} else {
					return makeH3ctlstep(1, nx, -1, true, settingVal(ps, 1, 0), settingVal(ps, 7, 0))
				}
			}
			if __xar_v, ok := __xar_m.(H3Goaway); ok {
				id := __xar_v.Id
				_ = id
				if (!alTruthy(got)) {
					return makeH3ctlstep(266, 0, -1, nil, 0, 0)
				} else if ((alTruthy(client) && (!((id & 3) == 0))) || ((last >= 0) && (id > last))) {
					return makeH3ctlstep(264, 0, -1, nil, 0, 0)
				} else {
					return makeH3ctlstep(1, nx, id, nil, 0, 0)
				}
			}
			if _, ok := __xar_m.(H3Unknown); ok {
				if alTruthy(got) {
					return makeH3ctlstep(1, nx, -1, nil, 0, 0)
				} else {
					return makeH3ctlstep(266, 0, -1, nil, 0, 0)
				}
			}
			if _, ok := __xar_m.(H3MaxPushId); ok {
				if (!alTruthy(got)) {
					return makeH3ctlstep(266, 0, -1, nil, 0, 0)
				} else if alTruthy(client) {
					return makeH3ctlstep(261, 0, -1, nil, 0, 0)
				} else {
					return makeH3ctlstep(1, nx, -1, nil, 0, 0)
				}
			}
			if _, ok := __xar_m.(H3CancelPush); ok {
				if alTruthy(got) {
					return makeH3ctlstep(1, nx, -1, nil, 0, 0)
				} else {
					return makeH3ctlstep(266, 0, -1, nil, 0, 0)
				}
			}
			return makeH3ctlstep(func() any { if alTruthy(got) { return 261 }; return 266 }(), 0, -1, nil, 0, 0)
		}
	}
}

// Fold control-next over buf by offset (zero per-frame copies), returning the first H3 error code or 0.
// local
func ctlCheck(buf string, off int64, got bool, client bool, last int64) int64 {
	s := controlNext(buf, off, got, client, last)
	if (h3ctlstepCode(s) == 1) {
		return ctlCheck(
			buf,
			h3ctlstepNext(s),
			alOr(got, func() any { return h3ctlstepSettings(s) }),
			client,
			func() any { if (h3ctlstepGoaway(s) >= 0) { return h3ctlstepGoaway(s) }; return last }(),
		)
	} else {
		return h3ctlstepCode(s)
	}
}

// Test hook: run the control stream rules a server applies to a client's control stream bytes
// (after the stream type); returns the H3 error code the connection would close with, or 0.
func h3ControlCheck(buf string) int64 {
	return ctlCheck(buf, 0, nil, nil, -1)
}

// Test hook: the control stream rules a client applies to a server's control stream bytes.
func h3ControlCheckClient(buf string) int64 {
	return ctlCheck(buf, 0, nil, true, -1)
}

// H3 error for a new peer unidirectional stream of type ty given the critical types already seen:
// push streams and duplicate control/QPACK streams are H3_STREAM_CREATION_ERROR (259), else 0.
func h3UniCheck(claimed []int64, ty int64) int64 {
	if (ty == 1) {
		return 259
	} else if (((ty == 0) || (ty == 2) || (ty == 3)) && (!(member(ty, claimed) == nil))) {
		return 259
	} else {
		return 0
	}
}

// True while the QUIC connection is still open (a closed or vanished connection ends reads quietly).
// local
// !caps: (!io !actors)
func connOpen(c q.Quicconn) bool {
	st := q.quicStats(c)
	return ((!(st == nil)) && (q.quicstatsState(st) < 2))
}

// A critical stream ended: close with H3_CLOSED_CRITICAL_STREAM unless the connection is already closing.
// local
// !caps: (!io !actors)
func criticalClosed(c q.Quicconn) AlSym {
	if alTruthy(connOpen(c)) {
		q.quicClose(c, 260, "critical stream closed")
		return alSym("error")
	} else {
		return alSym("closed")
	}
}

// Bytes required before the leading control frame in buf can decode: exact header + payload length
// once both QUIC varints arrive, -2 if declared length exceeds ctl-buf-max, or -1 on invalid varint.
// local
func ctlFrameNeed(buf string) int64 {
	n := alLen(buf)
	if (n == 0) {
		return 2
	} else {
		t1 := q.quicVlqDecode(buf, 0)
		if (t1 == nil) {
			ts := alWrap(alShl(1, alShr(alAt(buf, 0), 6)))
			if (ts > n) {
				return alWrap((ts + 1))
			} else {
				return -1
			}
		} else {
			p1 := alTail(t1)
			if (p1 >= n) {
				return alWrap((p1 + 1))
			} else {
				l1 := q.quicVlqDecode(buf, p1)
				if (l1 == nil) {
					ls := alWrap(alShl(1, alShr(alAt(buf, p1), 6)))
					if (alWrap((p1 + ls)) > n) {
						return alWrap((p1 + ls))
					} else {
						return -1
					}
				} else {
					plen := alHead(l1)
					if (plen > ctlBufMax()) {
						return -2
					} else {
						return alWrap((alTail(l1) + plen))
					}
				}
			}
		}
	}
}

// Accumulate trickled control-stream chunks in O(1) per arrival without copying until have >= need,
// then join once and hand the complete frame buffer back to control-loop (prevents O(N^2) buffer copy DoS).
// local
// !caps: (!io !actors)
func controlFill(c q.Quicconn, sid int64, chunks []string, have int64, need int64, gotSettings bool, owner AlPid[H3Ctl], client bool, last int64) AlSym {
	if (have >= need) {
		joined := func() any {
			if (chunks == nil) {
				return ""
			} else if (alTail(chunks) == nil) {
				return alHead(chunks)
			} else {
				return bytesConcat(reverse(chunks))
			}
		}()
		need2 := ctlFrameNeed(joined)
		if (need2 == -2) {
			q.quicClose(c, 263, "control stream error")
			return alSym("error")
		} else if ((need2 < 0) || (have >= need2)) {
			return controlLoop(c, sid, joined, 0, gotSettings, owner, client, last)
		} else {
			return controlFill(c, sid, []any{joined}, have, need2, gotSettings, owner, client, last)
		}
	} else {
		r := q.quicStreamRecv(c, sid, 30000)
		if ((r == nil) || alTruthy(alTail(r))) {
			return criticalClosed(c)
		} else if (alLen(alHead(r)) == 0) {
			return controlFill(c, sid, chunks, have, need, gotSettings, owner, client, last)
		} else {
			ch := alHead(r)
			return controlFill(
				c,
				sid,
				alCons(ch, chunks),
				alWrap((have + alLen(ch))),
				need,
				gotSettings,
				owner,
				client,
				last,
			)
		}
	}
}

// Read and act on a peer control stream: SETTINGS first, GOAWAY reported to owner; walks buf by offset
// and accumulates trickled frames in a chunk list (O(N) copies). Violations close with the H3 error;
// stream EOF closes with 260.
// local
// !caps: (!io !actors)
func controlLoop(c q.Quicconn, sid int64, buf string, off int64, gotSettings bool, owner AlPid[H3Ctl], client bool, last int64) AlSym {
	s := controlNext(buf, off, gotSettings, client, last)
	code := h3ctlstepCode(s)
	if (code >= 256) {
		q.quicClose(c, code, "control stream error")
		return alSym("error")
	} else if (code == 1) {
		if alTruthy(h3ctlstepSettings(s)) {
			send(owner, H3PeerSettings{Qcap: h3ctlstepQcap(s), Qblocked: h3ctlstepQblk(s)})
		}
		if (h3ctlstepGoaway(s) >= 0) {
			send(owner, H3GoawaySeen{Id: h3ctlstepGoaway(s)})
		}
		return controlLoop(
			c,
			sid,
			buf,
			h3ctlstepNext(s),
			alOr(gotSettings, func() any { return h3ctlstepSettings(s) }),
			owner,
			client,
			func() any { if (h3ctlstepGoaway(s) >= 0) { return h3ctlstepGoaway(s) }; return last }(),
		)
	} else {
		rem := func() any {
			if (off == 0) {
				return buf
			} else if (off >= alLen(buf)) {
				return ""
			} else {
				return alSub(buf, off, alLen(buf))
			}
		}()
		rlen := alLen(rem)
		nd0 := ctlFrameNeed(rem)
		if (nd0 == -2) {
			q.quicClose(c, 263, "control stream error")
			return alSym("error")
		} else {
			need := func() any { if (nd0 > rlen) { return nd0 }; return alWrap((rlen + 1)) }()
			return controlFill(
				c,
				sid,
				func() any { if (rlen == 0) { return nil }; return []any{rem} }(),
				rlen,
				need,
				gotSettings,
				owner,
				client,
				last,
			)
		}
	}
}

// Discard the rest of an unknown unidirectional stream.
// local
// !caps: (!io !actors)
func drainLoop(c q.Quicconn, sid int64) AlSym {
	r := q.quicStreamRecv(c, sid, 30000)
	if ((r == nil) || alTruthy(alTail(r))) {
		return alSym("done")
	} else {
		return drainLoop(c, sid)
	}
}

// Forward QPACK encoder (0x02) or decoder (0x03) stream bytes to owner; closing is H3_CLOSED_CRITICAL_STREAM.
// local
// !caps: (!io !actors)
func qpackUniLoop(c q.Quicconn, sid int64, owner AlPid[H3Ctl], isEnc bool, init string) AlSym {
	if (alLen(init) > 0) {
		send(
			owner,
			func() any { if alTruthy(isEnc) { return H3QpackEncBytes{Data: init} }; return H3QpackDecBytes{Data: init} }(),
		)
	}
	r := q.quicStreamRecv(c, sid, 30000)
	if ((r == nil) || alTruthy(alTail(r))) {
		return criticalClosed(c)
	} else {
		return qpackUniLoop(c, sid, owner, isEnc, alHead(r))
	}
}

// Ask the connection owner to register a critical stream type; returns the H3 error code (0 = ok,
// -1 when the owner did not answer).
// local
// !caps: (!io !actors)
func claimType(owner AlPid[H3Ctl], ty int64) int64 {
	tag := sysTimeNs()
	send(owner, H3Claim{Reply: self(), Tag: tag, Ty: ty})
	__xar_msg := alRecvTimeout(5000) // recv-match
	if __xar_msg == nil {
		return -1
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(H3Ok); ok {
			tg := __xar_v.Tag
			_ = tg
			v := __xar_v.V
			_ = v
			if (tg == tag) {
				return v
			}
		}
		panic("non-exhaustive")
	}
}

// Peer unidirectional stream: dispatch on the stream type varint (at most 8 bytes; larger types
// are unknown and drained); control and QPACK streams are registered with the owner first.
// local
// !caps: (!io !actors)
func uniStream(c q.Quicconn, sid int64, owner AlPid[H3Ctl], buf string, client bool) AlSym {
	ty := q.quicVlqDecode(buf, 0)
	if ((ty == nil) && (alLen(buf) >= 8)) {
		return drainLoop(c, sid)
	} else if (ty == nil) {
		r := q.quicStreamRecv(c, sid, 30000)
		if ((r == nil) || (alTruthy(alTail(r)) && (alLen(alHead(r)) == 0))) {
			return alSym("closed")
		} else {
			return uniStream(c, sid, owner, alCat(buf, alHead(r)), client)
		}
	} else if (alHead(ty) > 3) {
		return drainLoop(c, sid)
	} else {
		code := claimType(owner, alHead(ty))
		rest := alSub(buf, alTail(ty), alLen(buf))
		if (code < 0) {
			return alSym("closed")
		} else if (code > 0) {
			q.quicClose(c, code, "unidirectional stream not allowed")
			return alSym("error")
		} else if (alHead(ty) == 0) {
			return controlLoop(c, sid, rest, 0, nil, owner, client, -1)
		} else if (alHead(ty) == 2) {
			return qpackUniLoop(c, sid, owner, true, rest)
		} else {
			return qpackUniLoop(c, sid, owner, nil, rest)
		}
	}
}

// One stream blocked awaiting Required Insert Count <= decoder insert-count.
type H3QpackBlk struct {
	Reply AlPid[H3Ack]
	Tag int64
	Sid int64
	Blk string
	Ric int64
}

func makeH3qpackblk(reply AlPid[H3Ack], tag int64, sid int64, blk string, ric int64) H3QpackBlk {
	return H3QpackBlk{Reply: reply, Tag: tag, Sid: sid, Blk: blk, Ric: ric}
}

// Linear chunk-list accumulator for peer QPACK encoder stream bytes: buffers incomplete chunks in O(1)
// per arrival and flattens only once enough bytes arrive to decode or validate the next instruction.
type H3QpackEncState struct {
	Tbl qp.Qpacktable
	Chunks []string
	Bytes int64
	Need int64
	Err int64
}

func makeH3qpackencstate(tbl qp.Qpacktable, chunks []string, bytes int64, need int64, err int64) H3QpackEncState {
	return H3QpackEncState{Tbl: tbl, Chunks: chunks, Bytes: bytes, Need: need, Err: err}
}

// Per-connection QPACK state owned by server-conn or client-ctl.
type H3QpackCtx struct {
	LocalCap int64
	LocalBlk int64
	EncSid int64
	DecSid int64
	DecAcked int64
	EncTbl qp.Qpacktable
	DecTbl qp.Qpacktable
	EncChunks []string
	EncBytes int64
	EncNeed int64
	DecBuf string
	Blocked []H3QpackBlk
}

func makeH3qpackctx(localCap int64, localBlk int64, encSid int64, decSid int64, decAcked int64, encTbl qp.Qpacktable, decTbl qp.Qpacktable, encChunks []string, encBytes int64, encNeed int64, decBuf string, blocked []H3QpackBlk) H3QpackCtx {
	return H3QpackCtx{LocalCap: localCap, LocalBlk: localBlk, EncSid: encSid, DecSid: decSid, DecAcked: decAcked, EncTbl: encTbl, DecTbl: decTbl, EncChunks: encChunks, EncBytes: encBytes, EncNeed: encNeed, DecBuf: decBuf, Blocked: blocked}
}

// Build initial QPACK connection context (enc-tbl stays cap=0 until peer SETTINGS advertises > 0).
// local
func h3QpackNew(localCap int64, localBlk int64, encSid int64, decSid int64) H3QpackCtx {
	return makeH3qpackctx(
		localCap,
		localBlk,
		encSid,
		decSid,
		0,
		qp.qpackTableNew(0, 0),
		qp.qpackTableNew(localCap, localBlk),
		nil,
		0,
		0,
		"",
		nil,
	)
}

// Open local QPACK encoder (0x02) and decoder (0x03) uni streams when local-cap > 0; returns (enc . dec).
// local
// !caps: (!io !actors)
func openQpackStreams(c q.Quicconn, localCap int64) struct{ Head int64; Tail int64 } {
	if (localCap <= 0) {
		return struct{ Head int64; Tail int64 }{Head: -1, Tail: -1}
	} else {
		es := q.quicOpenStream(c, nil)
		ds := q.quicOpenStream(c, nil)
		if (es >= 0) {
			q.quicStreamSend(c, es, bytesByte(2), nil)
		}
		if (ds >= 0) {
			q.quicStreamSend(c, ds, bytesByte(3), nil)
		}
		return struct{ Head int64; Tail int64 }{Head: es, Tail: ds}
	}
}

// Apply peer's advertised SETTINGS_QPACK_MAX_TABLE_CAPACITY and SETTINGS_QPACK_BLOCKED_STREAMS,
// preserving peer-max-cap separately from active eff-cap for RFC 9204 Section 3.2.3 MaxEntries.
// local
// !caps: (!io !actors)
func h3QpackOnSettings(c q.Quicconn, qctx H3QpackCtx, pcap int64, pblk int64) H3QpackCtx {
	lcap := h3qpackctxLocalCap(qctx)
	eff := func() any {
		if ((lcap <= 0) || (pcap <= 0)) {
			return 0
		} else if (lcap < pcap) {
			return lcap
		} else {
			return pcap
		}
	}()
	es := h3qpackctxEncSid(qctx)
	if ((eff <= 0) || (es < 0)) {
		return qctx
	} else {
		t1 := qp.qpackTableNewEncoder(pcap, eff, pblk)
		if (t1 == nil) {
			return qctx
		} else {
			q.quicStreamSend(c, es, qp.qpackEncSetCap(eff), nil)
			return h3qpackctxWithEncTbl(qctx, t1)
		}
	}
}

// Retry blocked QPACK decode waiters after dec-tbl insert-count advances; returns (kept . dec-acked).
// local
// !caps: (!io !actors)
func h3QpackUnblock(c q.Quicconn, decSid int64, dt qp.Qpacktable, ws []H3QpackBlk, keep []H3QpackBlk, dack int64) struct{ Head []H3QpackBlk; Tail int64 } {
	if (ws == nil) {
		return struct{ Head []H3QpackBlk; Tail int64 }{Head: reverse(keep), Tail: dack}
	} else {
		w := alHead(ws)
		if (h3qpackblkRic(w) > qp.qpacktableInsertCount(dt)) {
			return h3QpackUnblock(c, decSid, dt, alTail(ws), alCons(w, keep), dack)
		} else {
			r := qp.qpackDecodeSectionDyn(dt, h3qpackblkBlk(w))
			if (qp.qpackdecresStatus(r) == 0) {
				ric := qp.qpackdecresRic(r)
				ndack := func() any {
					if ((ric > 0) && (decSid >= 0)) {
						q.quicStreamSend(c, decSid, qp.qpackEncSectionAck(h3qpackblkSid(w)), nil)
						if (ric > dack) {
							return ric
						} else {
							return dack
						}
					} else {
						return dack
					}
				}()
				send(
					h3qpackblkReply(w),
					H3DecReply{Tag: h3qpackblkTag(w), Fields: qp.qpackdecresFields(r), Err: 0},
				)
				return h3QpackUnblock(c, decSid, dt, alTail(ws), keep, ndack)
			} else {
				q.quicClose(c, 512, "QPACK decompression failed")
				send(h3qpackblkReply(w), H3DecReply{Tag: h3qpackblkTag(w), Fields: nil, Err: 512})
				return h3QpackUnblock(c, decSid, dt, alTail(ws), keep, dack)
			}
		}
	}
}

// Maximum bytes buffered for one incomplete QPACK encoder stream instruction (active cap + header overhead).
// local
func h3QpackEncCap(dt qp.Qpacktable) int64 {
	return alWrap((qp.qpacktableCap(dt) + 32))
}

// Store residual encoder stream bytes into an H3QpackEncState, computing the next byte target or error 513.
// local
func h3QpackEncStore(dt qp.Qpacktable, rest string) H3QpackEncState {
	rlen := alLen(rest)
	if (rlen == 0) {
		return makeH3qpackencstate(dt, nil, 0, 0, 0)
	} else {
		need := qp.qpackEncStreamNeed(dt, rest)
		if ((need < 0) || (rlen > h3QpackEncCap(dt))) {
			return makeH3qpackencstate(dt, nil, 0, 0, 513)
		} else {
			return makeH3qpackencstate(dt, []any{rest}, rlen, need, 0)
		}
	}
}

// Advance the encoder stream chunk accumulator by one incoming chunk without quadratic copying.
// local
func h3QpackEncStep(st H3QpackEncState, chunk string) H3QpackEncState {
	clen := alLen(chunk)
	if (h3qpackencstateErr(st) > 0) {
		return st
	} else if (clen == 0) {
		return st
	} else {
		dt0 := h3qpackencstateTbl(st)
		prev := h3qpackencstateChunks(st)
		chunks1 := alCons(chunk, prev)
		nbytes := alWrap((h3qpackencstateBytes(st) + clen))
		need := h3qpackencstateNeed(st)
		if ((need > 0) && (nbytes < need)) {
			if (nbytes > h3QpackEncCap(dt0)) {
				return makeH3qpackencstate(dt0, nil, 0, 0, 513)
			} else {
				return makeH3qpackencstate(dt0, chunks1, nbytes, need, 0)
			}
		} else {
			buf := func() any { if (prev == nil) { return chunk }; return bytesConcat(reverse(chunks1)) }()
			r := qp.qpackApplyEncoderStream(dt0, buf)
			if (qp.qpackstreamresErr(r) > 0) {
				return makeH3qpackencstate(dt0, nil, 0, 0, qp.qpackstreamresErr(r))
			} else {
				return h3QpackEncStore(qp.qpackstreamresTbl(r), qp.qpackstreamresRest(r))
			}
		}
	}
}

// Fold chunks through h3-qpack-enc-step, returning (err . (insert-count . chunks-consumed)).
// local
func h3QpackEncCheckLoop(st H3QpackEncState, chunks []string, n int64) struct{ Head int64; Tail struct{ Head int64; Tail int64 } } {
	if (h3qpackencstateErr(st) > 0) {
		return struct{ Head int64; Tail struct{ Head int64; Tail int64 } }{Head: h3qpackencstateErr(st), Tail: alCons(qp.qpacktableInsertCount(h3qpackencstateTbl(st)), n)}
	} else if (chunks == nil) {
		return struct{ Head int64; Tail struct{ Head int64; Tail int64 } }{Head: 0, Tail: alCons(qp.qpacktableInsertCount(h3qpackencstateTbl(st)), n)}
	} else {
		return h3QpackEncCheckLoop(h3QpackEncStep(st, alHead(chunks)), alTail(chunks), alWrap((n + 1)))
	}
}

// Test hook: feed peer QPACK encoder stream chunks through the linear accumulator with decoder max-cap;
// returns (err . (insert-count . chunks-consumed)) stopping immediately on error 513.
func h3QpackEncCheck(maxCap int64, chunks []string) struct{ Head int64; Tail struct{ Head int64; Tail int64 } } {
	return h3QpackEncCheckLoop(makeH3qpackencstate(qp.qpackTableNew(maxCap, 16), nil, 0, 0, 0), chunks, 0)
}

// Apply incoming peer QPACK encoder stream bytes (0x02), buffering incomplete chunks linearly in a list,
// waking unblocked streams, and emitting Insert Count Increment for inserts not covered by Section Ack.
// local
// !caps: (!io !actors)
func h3QpackOnEnc(c q.Quicconn, qctx H3QpackCtx, chunk string) H3QpackCtx {
	dt0 := h3qpackctxDecTbl(qctx)
	st0 := makeH3qpackencstate(
		dt0,
		h3qpackctxEncChunks(qctx),
		h3qpackctxEncBytes(qctx),
		h3qpackctxEncNeed(qctx),
		0,
	)
	st1 := h3QpackEncStep(st0, chunk)
	if (h3qpackencstateErr(st1) > 0) {
		q.quicClose(c, h3qpackencstateErr(st1), "QPACK encoder stream error")
		return h3qpackctxWithEncNeed(h3qpackctxWithEncBytes(h3qpackctxWithEncChunks(qctx, nil), 0), 0)
	} else {
		dt2 := h3qpackencstateTbl(st1)
		ds := h3qpackctxDecSid(qctx)
		dack0 := h3qpackctxDecAcked(qctx)
		nic := qp.qpacktableInsertCount(dt2)
		ub := func() any { if ((h3qpackctxBlocked(qctx) == nil) || (nic == qp.qpacktableInsertCount(dt0))) { return alCons(h3qpackctxBlocked(qctx), dack0) }; return h3QpackUnblock(c, ds, dt2, h3qpackctxBlocked(qctx), nil, dack0) }()
		rem := alHead(ub)
		dack1 := alTail(ub)
		dack2 := func() any {
			if ((nic > dack1) && (ds >= 0)) {
				q.quicStreamSend(c, ds, qp.qpackEncIcInc(alWrap((nic - dack1))), nil)
				return nic
			} else {
				return dack1
			}
		}()
		return h3qpackctxWithDecAcked(
			h3qpackctxWithBlocked(
				h3qpackctxWithEncNeed(
					h3qpackctxWithEncBytes(
						h3qpackctxWithEncChunks(h3qpackctxWithDecTbl(qctx, dt2), h3qpackencstateChunks(st1)),
						h3qpackencstateBytes(st1),
					),
					h3qpackencstateNeed(st1),
				),
				rem,
			),
			dack2,
		)
	}
}

// Apply incoming peer QPACK decoder stream bytes (0x03).
// local
// !caps: (!io !actors)
func h3QpackOnDec(c q.Quicconn, qctx H3QpackCtx, chunk string) H3QpackCtx {
	buf := func() any { if (alLen(h3qpackctxDecBuf(qctx)) == 0) { return chunk }; return alCat(h3qpackctxDecBuf(qctx), chunk) }()
	r := qp.qpackApplyDecoderStream(h3qpackctxEncTbl(qctx), buf)
	if (qp.qpackstreamresErr(r) > 0) {
		q.quicClose(c, qp.qpackstreamresErr(r), "QPACK decoder stream error")
		return qctx
	} else {
		return h3qpackctxWithDecBuf(
			h3qpackctxWithEncTbl(qctx, qp.qpackstreamresTbl(r)),
			qp.qpackstreamresRest(r),
		)
	}
}

// Partition blocked waiters removing entries for sid; returns (kept . removed-any).
// local
func dropBlockedSid(ws []H3QpackBlk, sid int64, keep []H3QpackBlk, hit bool) struct{ Head []H3QpackBlk; Tail bool } {
	if (ws == nil) {
		return struct{ Head []H3QpackBlk; Tail bool }{Head: reverse(keep), Tail: hit}
	} else if (h3qpackblkSid(alHead(ws)) == sid) {
		return dropBlockedSid(alTail(ws), sid, keep, true)
	} else {
		return dropBlockedSid(alTail(ws), sid, alCons(alHead(ws), keep), hit)
	}
}

// Release any blocked QPACK decoder entry for stream sid and emit RFC 9204 Section 4.4.2
// Stream Cancellation whenever QPACK dynamic table decoding is active.
// local
// !caps: (!io !actors)
func h3QpackCancelSid(c q.Quicconn, qctx H3QpackCtx, sid int64) H3QpackCtx {
	ds := h3qpackctxDecSid(qctx)
	active := ((sid >= 0) && (ds >= 0) && (qp.qpacktableMaxCap(h3qpackctxDecTbl(qctx)) > 0))
	r := func() any { if (h3qpackctxBlocked(qctx) == nil) { return alCons(nil, nil) }; return dropBlockedSid(h3qpackctxBlocked(qctx), sid, nil, nil) }()
	if alTruthy(active) {
		q.quicStreamSend(c, ds, qp.qpackEncStreamCancel(sid), nil)
	}
	if alTruthy(alTail(r)) {
		return h3qpackctxWithBlocked(qctx, alHead(r))
	} else {
		return qctx
	}
}

// Encode outbound fields for stream sid via dynamic table, transmitting encoder stream instructions first.
// local
// !caps: (!io !actors)
func h3QpackDoEnc(c q.Quicconn, qctx H3QpackCtx, reply AlPid[H3Ack], tag int64, sid int64, fields []struct{ Head string; Tail string }) H3QpackCtx {
	r := qp.qpackEncodeSectionStream(h3qpackctxEncTbl(qctx), sid, fields, true)
	insts := qp.qpackencresEncInsts(r)
	if ((alLen(insts) > 0) && (h3qpackctxEncSid(qctx) >= 0)) {
		q.quicStreamSend(c, h3qpackctxEncSid(qctx), insts, nil)
	}
	send(reply, H3EncReply{Tag: tag, Blk: qp.qpackencresBlock(r)})
	return h3qpackctxWithEncTbl(qctx, qp.qpackencresTbl(r))
}

// Decode an inbound HEADERS block via dynamic table, enforcing 64 KiB blocked cap & SETTINGS_QPACK_BLOCKED_STREAMS.
// local
// !caps: (!io !actors)
func h3QpackDoDec(c q.Quicconn, qctx H3QpackCtx, reply AlPid[H3Ack], tag int64, sid int64, blk string) H3QpackCtx {
	if (alLen(blk) > 65536) {
		q.quicClose(c, 512, "QPACK field section exceeds 64 KiB cap")
		send(reply, H3DecReply{Tag: tag, Fields: nil, Err: 512})
		return qctx
	} else {
		r := qp.qpackDecodeSectionDyn(h3qpackctxDecTbl(qctx), blk)
		if (qp.qpackdecresStatus(r) == 0) {
			ric := qp.qpackdecresRic(r)
			ds := h3qpackctxDecSid(qctx)
			dack := h3qpackctxDecAcked(qctx)
			ndack := func() any {
				if ((ric > 0) && (ds >= 0)) {
					q.quicStreamSend(c, ds, qp.qpackEncSectionAck(sid), nil)
					if (ric > dack) {
						return ric
					} else {
						return dack
					}
				} else {
					return dack
				}
			}()
			send(reply, H3DecReply{Tag: tag, Fields: qp.qpackdecresFields(r), Err: 0})
			if (ndack == dack) {
				return qctx
			} else {
				return h3qpackctxWithDecAcked(qctx, ndack)
			}
		} else if (qp.qpackdecresStatus(r) == 1) {
			if (alLen(h3qpackctxBlocked(qctx)) >= h3qpackctxLocalBlk(qctx)) {
				q.quicClose(c, 512, "QPACK blocked streams exceeded")
				send(reply, H3DecReply{Tag: tag, Fields: nil, Err: 512})
				return qctx
			} else {
				return h3qpackctxWithBlocked(
					qctx,
					append(
						h3qpackctxBlocked(qctx),
						[]any{makeH3qpackblk(reply, tag, sid, blk, qp.qpackdecresRic(r))},
					),
				)
			}
		} else {
			q.quicClose(c, 512, "QPACK decompression failed")
			send(reply, H3DecReply{Tag: tag, Fields: nil, Err: 512})
			return qctx
		}
	}
}

// RPC helper: encode fields for stream sid via owner's QPACK encoder stream; returns nil on 5 s timeout.
// local
// !caps: (!io !actors)
func qpackRpcEncOpt(owner AlPid[H3Ctl], sid int64, fields []struct{ Head string; Tail string }) *string {
	tag := sysTimeNs()
	send(owner, H3QpackEncReq{Reply: self(), Tag: tag, Sid: sid, Fields: fields})
	__xar_msg := alRecvTimeout(5000) // recv-match
	if __xar_msg == nil {
		return nil
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(H3EncReply); ok {
			tg := __xar_v.Tag
			_ = tg
			blk := __xar_v.Blk
			_ = blk
			if (tg == tag) {
				return blk
			}
		}
		panic("non-exhaustive")
	}
}

// RPC helper: encode fields for stream sid via owner's QPACK encoder stream, falling back to static encoding on timeout.
// local
// !caps: (!io !actors)
func qpackRpcEnc(owner AlPid[H3Ctl], sid int64, fields []struct{ Head string; Tail string }) string {
	blk := qpackRpcEncOpt(owner, sid, fields)
	if (blk == nil) {
		return qpackEncodeFieldSection(fields)
	} else {
		return blk
	}
}

// RPC helper: decode HEADERS block via owner's QPACK decoder table, canceling blocked slot on timeout. Returns
// (fields . timed-out); waits at most 5 s and uses ceiling ms up to dl (absolute sys-time-ns, 0 for none) so a
// sub-millisecond remaining window never truncates to 0 and deadline aborts are always classified as 'timeout.
// local
// !caps: (!io !actors)
func qpackRpcDec(owner AlPid[H3Ctl], sid int64, blk string, dl int64) struct{ Head *[]struct{ Head string; Tail string }; Tail bool } {
	tag := sysTimeNs()
	remNs := func() any { if (dl <= 0) { return 5000000000 }; return alWrap((dl - tag)) }()
	wait := func() any {
		if (remNs <= 0) {
			return 0
		} else if (remNs >= 5000000000) {
			return 5000
		} else {
			return alWrap(alDiv(alWrap((remNs + 999999)), 1000000))
		}
	}()
	if (wait <= 0) {
		return struct{ Head *[]struct{ Head string; Tail string }; Tail bool }{Head: nil, Tail: true}
	} else {
		send(owner, H3QpackDecReq{Reply: self(), Tag: tag, Sid: sid, Blk: blk})
		__xar_msg := alRecvTimeout(wait) // recv-match
		if __xar_msg == nil {
			send(owner, H3QpackCancel{Sid: sid})
			return struct{ Head *[]struct{ Head string; Tail string }; Tail bool }{Head: nil, Tail: true}
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(H3DecReply); ok {
				tg := __xar_v.Tag
				_ = tg
				fs := __xar_v.Fields
				_ = fs
				if (tg == tag) {
					return struct{ Head *[]struct{ Head string; Tail string }; Tail bool }{Head: fs, Tail: nil}
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Largest request (frames as received) one stream may buffer before it is refused (16 MiB).
// local
func maxRequestBytes() int64 {
	return 16777216
}

// Default request-body bytes one server connection may buffer across all of its unfinished request
// streams (16 MiB, the acr_h2 per-connection cap; acr-h3-start-opts sets another); without it a single peer
// could pin up to 100 streams x 16 MiB, since QUIC keeps granting credit while each stream's reader consumes.
// local
func connBodyBudget() int64 {
	return 16777216
}

// Bytes each request stream buffers before charging the connection budget, and the reservation step
// after that, so requests up to 64 KiB never message the connection actor.
// local
func bodyQuantum() int64 {
	return 65536
}

// Ask the connection actor to reserve n more buffered request bytes for this stream; nil when the
// connection budget is exhausted or the actor does not answer.
// local
// !caps: (!io !actors)
func reserve(owner AlPid[H3Ctl], n int64) bool {
	tag := sysTimeNs()
	send(owner, H3Charge{Reply: self(), Tag: tag, N: n})
	__xar_msg := alRecvTimeout(5000) // recv-match
	if __xar_msg == nil {
		return nil
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(H3Ok); ok {
			tg := __xar_v.Tag
			_ = tg
			v := __xar_v.V
			_ = v
			if (tg == tag) {
				return (v == 1)
			}
		}
		panic("non-exhaustive")
	}
}

// Outcome of reading one request stream: the frames (nil on error, timeout, size limit or refusal),
// the bytes reserved from the connection budget (to release) and whether the budget refused it.
type H3Body struct {
	Wire *string
	Held int64
	Refused bool
}

func makeH3body(wire *string, held int64, refused bool) H3Body {
	return H3Body{Wire: wire, Held: held, Refused: refused}
}

// Server read-to-fin: past the free first quantum, buffered bytes are reserved from the connection
// budget one quantum at a time, and a refusal stops buffering at once.
// local
// !caps: (!io !actors)
func readRequest(c q.Quicconn, sid int64, owner AlPid[H3Ctl], acc []string, total int64, held int64, deadline int64) H3Body {
	left := alWrap(alDiv(alWrap((deadline - sysTimeNs())), 1000000))
	if (left <= 0) {
		return makeH3body(nil, held, nil)
	} else {
		r := q.quicStreamRecv(c, sid, func() any { if (left < 5000) { return left }; return 5000 }())
		if (r == nil) {
			return makeH3body(nil, held, nil)
		} else {
			n := alWrap((total + alLen(alHead(r))))
			need := alWrap((n - alWrap((bodyQuantum() + held))))
			grant := func() any { if (need <= 0) { return 0 }; return alWrap((bodyQuantum() * alWrap(alDiv(alWrap((need + alWrap((bodyQuantum() - 1)))), bodyQuantum())))) }()
			if (n > maxRequestBytes()) {
				return makeH3body(nil, held, nil)
			} else if ((grant > 0) && (!(alTruthy(reserve(owner, grant))))) {
				return makeH3body(nil, held, true)
			} else if alTruthy(alTail(r)) {
				return makeH3body(
					func() any { if (acc == nil) { return alHead(r) }; return bytesConcat(reverse(alCons(alHead(r), acc))) }(),
					alWrap((held + grant)),
					nil,
				)
			} else {
				return readRequest(c, sid, owner, alCons(alHead(r), acc), n, alWrap((held + grant)), deadline)
			}
		}
	}
}

// Discard the rest of a refused request stream until FIN, reset or the deadline: without
// STOP_SENDING the peer keeps sending, and only reading returns that flow-control credit.
// local
// !caps: (!io !actors)
func drainUntil(c q.Quicconn, sid int64, deadline int64) AlSym {
	left := alWrap(alDiv(alWrap((deadline - sysTimeNs())), 1000000))
	if (left <= 0) {
		return alSym("drained")
	} else {
		r := q.quicStreamRecv(c, sid, func() any { if (left < 5000) { return left }; return 5000 }())
		if ((r == nil) || alTruthy(alTail(r))) {
			return alSym("drained")
		} else {
			return drainUntil(c, sid, deadline)
		}
	}
}

// Parse a stream with optional dynamic QPACK, using the same bounded frame walk in both modes. Dynamic decodes
// (each interim response, the final response and its trailers) share the deadline dl (absolute sys-time-ns, 0 for none).
// local
// !caps: (!io !actors)
func parseMessageOpt(wire string, sid int64, owner AlPid[H3Ctl], response bool, qpackOn bool, dl int64) H3Parsed {
	if alTruthy(qpackOn) {
		return messageLoop(
			wire,
			0,
			ignorableFrameLimit(),
			0,
			response,
			func(blk string) any {
				return qpackRpcDec(owner, sid, blk, dl)
			},
			nil,
			0,
			strbufNew(0),
			nil,
		)
	} else {
		return messageLoop(
			wire,
			0,
			ignorableFrameLimit(),
			0,
			response,
			decodeStatic,
			nil,
			0,
			strbufNew(0),
			nil,
		)
	}
}

// Stand-in QPACK owner for h3-qpack-parse-probe: answers each decode request with the static decoding after
// delay-ms, and answers H3QpackStats with the number of decode requests it answered, then exits.
// local
// !caps: (!actors)
func probeOwnerLoop(delayMs int64, n int64) bool {
	__xar_msg := alRecvTimeout(30000) // recv-match
	if __xar_msg == nil {
		return true
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(H3QpackDecReq); ok {
			r := __xar_v.Reply
			_ = r
			tag := __xar_v.Tag
			_ = tag
			blk := __xar_v.Blk
			_ = blk
			{
				__xar_msg_2 := alRecvTimeout(delayMs) // recv-match
				if __xar_msg_2 == nil {
					_ = nil
				} else {
				}
			}
			send(r, H3DecReply{Tag: tag, Fields: qpackDecodeFieldSection(blk), Err: 0})
			return probeOwnerLoop(delayMs, alWrap((n + 1)))
		}
		if __xar_v, ok := __xar_m.(H3QpackStats); ok {
			r := __xar_v.Reply
			_ = r
			tag := __xar_v.Tag
			_ = tag
			send(r, H3Pair{Tag: tag, A: n, B: 0})
			return true
		}
		if _, ok := __xar_m.(H3QpackCancel); ok {
			return probeOwnerLoop(delayMs, n)
		}
		panic("non-exhaustive")
	}
}

// Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
// local
// !caps: !actors
func __acr_rt_pid_alive[M any](p AlPid[M]) bool {
	_s := self()
	if alEq(p, _s) {
		return true
	} else {
		return pidp(p)
	}
}

// Clamp a non-negative timeout in ms to [0, 86400000] so ms->ns conversion never overflows 61-bit fixnums.
// local
func h3ClampMs(ms int64) int64 {
	if (ms <= 0) {
		return 0
	} else if (ms > 86400000) {
		return 86400000
	} else {
		return ms
	}
}

// Clamp a positive microsecond deadline to [1, 86400000000] so us->ns conversion never overflows 61-bit fixnums.
// local
func h3ClampUs(us int64) int64 {
	if (us > 86400000000) {
		return 86400000000
	} else {
		return us
	}
}

// Test hook: parse a response stream through the dynamic-QPACK decode path against a stand-in owner that answers
// every field section after delay-ms, under a deadline dl-us microseconds from now (0 for none); returns
// (Result H3Response sym . decodes answered), matching finish-response's 'timeout vs 'invalid-response classification.
// !caps: (!io !actors)
func h3QpackParseProbe(wire string, delayMs int64, dlUs int64) struct{ Head res.Result[H3Response, AlSym]; Tail int64 } {
	var owner AlPid[H3Ctl] = spawn(
		func() any {
			return probeOwnerLoop(delayMs, 0)
		},
		nil,
	)
	dl := func() any { if (dlUs <= 0) { return 0 }; return alWrap((sysTimeNs() + alWrap((h3ClampUs(dlUs) * 1000)))) }()
	parsed := parseMessageOpt(wire, 0, owner, true, true, dl)
	code := h3parsedCode(parsed)
	pr := parsedResponse(parsed, nil)
	res_2 := func() any {
		if (code > 0) {
			return res.err(alSym("invalid-response"))
		} else if (!(pr == nil)) {
			return res.ok(pr)
		} else if (code < 0) {
			return res.err(alSym("timeout"))
		} else {
			return res.err(alSym("invalid-response"))
		}
	}()
	tag := sysTimeNs()
	send(owner, H3QpackStats{Reply: self(), Tag: tag})
	return struct{ Head res.Result[H3Response, AlSym]; Tail int64 }{Head: res_2, Tail: func() any {
		__xar_msg := alRecvTimeout(30000) // recv-match
		if __xar_msg == nil {
			return -1
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(H3Pair); ok {
				tg := __xar_v.Tag
				_ = tg
				n := __xar_v.A
				_ = n
				if (tg == tag) {
					return n
				}
			}
			return nil
		}
	}()}
}

// Serve one HTTP/3 request stream: consume pre-delivered bytes (or read within the connection budget),
// release any reservation, run the handler and write the response with FIN asynchronously.
// Skips the deadline clock read on the fast path where the complete request arrived in init.
// local
// !caps: (!io !actors !e)
func requestActor(c q.Quicconn, sid int64, owner AlPid[H3Ctl], handler func(H3Request) H3Response, qpackOn bool, init string, initFin bool) bool {
	ilen := alLen(init)
	fast := alAnd(initFin, func() any { return (ilen <= bodyQuantum()) })
	deadline := func() any { if alTruthy(fast) { return 0 }; return alWrap((sysTimeNs() + 30000000000)) }()
	rd := func() any {
		if alTruthy(fast) {
			return makeH3body(init, 0, nil)
		} else if (ilen > 0) {
			need := alWrap((ilen - bodyQuantum()))
			grant := func() any { if (need <= 0) { return 0 }; return alWrap((bodyQuantum() * alWrap(alDiv(alWrap((need + alWrap((bodyQuantum() - 1)))), bodyQuantum())))) }()
			if (ilen > maxRequestBytes()) {
				return makeH3body(nil, 0, nil)
			} else if ((grant > 0) && (!(alTruthy(reserve(owner, grant))))) {
				return makeH3body(nil, 0, true)
			} else if alTruthy(initFin) {
				return makeH3body(init, grant, nil)
			} else {
				return readRequest(c, sid, owner, []any{init}, ilen, grant, deadline)
			}
		} else {
			return readRequest(c, sid, owner, nil, 0, 0, deadline)
		}
	}()
	wire := h3bodyWire(rd)
	parsed := func() any { if (wire == nil) { return makeH3parsed(0, nil, -1, "") }; return parseMessageOpt(wire, sid, owner, nil, qpackOn, deadline) }()
	code := h3parsedCode(parsed)
	req := parsedRequest(parsed)
	_rel := func() any { if (h3bodyHeld(rd) > 0) { return send(owner, H3Charge{Reply: self(), Tag: 0, N: alWrap((0 - h3bodyHeld(rd)))}) }; return nil }()
	if (code > 0) {
		q.quicClose(c, code, "frame not allowed on request stream")
		return nil
	} else if (req == nil) {
		if alTruthy(qpackOn) {
			send(owner, H3QpackCancel{Sid: sid})
		}
		q.quicStreamReset(
			c,
			sid,
			func() any { if alTruthy(h3bodyRefused(rd)) { return 263 }; return 270 }(),
		)
		if (wire == nil) {
			drainUntil(
				c,
				sid,
				func() any { if (deadline == 0) { return alWrap((sysTimeNs() + 30000000000)) }; return deadline }(),
			)
		}
		return nil
	} else {
		resp := handler(req)
		head := alEqual(h3requestMethod(req), "HEAD")
		encBlk := func() any { if alTruthy(qpackOn) { return qpackRpcEncOpt(owner, sid, responseFields(resp, head)) }; return nil }()
		encOk := ((!alTruthy(qpackOn)) || (!(encBlk == nil)))
		out := func() any {
			if alTruthy(qpackOn) {
				return responseWireBlk(
					resp,
					head,
					func() any { if (encBlk == nil) { return qpackEncodeFieldSection(responseFields(resp, head)) }; return encBlk }(),
				)
			} else {
				return responseWire(resp, head)
			}
		}()
		q.quicStreamSendAsync(c, sid, out, true)
		return (alTruthy(fast) && alTruthy(encOk) && (h3responseStatus(resp) < 500) && (alLen(out) <= 16384))
	}
}

// Wait for the connection actor's pool verdict after H3WkDone, draining any stray messages left
// behind by the handler or late RPC replies so the next request sees a clean mailbox.
// local
// !caps: (!io !actors)
func workerVerdict(owner AlPid[H3Ctl], deadlineNs int64, remMs int64) bool {
	if (remMs <= 0) {
		return nil
	} else {
		__xar_msg := alRecvTimeout(remMs) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if _, ok := __xar_m.(H3WkPooled); ok {
				return true
			}
			if _, ok := __xar_m.(H3WkStop); ok {
				return nil
			}
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				p := alHead(alTail(__xar_m))
				_ = p
				if alEqual(p, owner) {
					return nil
				}
			}
			return workerVerdict(owner, deadlineNs, alWrap(alDiv(alWrap((deadlineNs - sysTimeNs())), 1000000)))
		}
	}
}

// Pooled per-connection HTTP/3 request worker: serves small requests repeatedly without per-stream spawn/monitor.
// Waits for the owner's pool verdict after each reusable request to drain stray mailbox messages before reuse.
// local
// !caps: (!io !actors !e)
func requestWorkerLoop(c q.Quicconn, owner AlPid[H3Ctl], handler func(H3Request) H3Response) AlSym {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(H3WkRun); ok {
		sid := __xar_v.Sid
		_ = sid
		qon := __xar_v.Qon
		_ = qon
		init := __xar_v.Init
		_ = init
		fin := __xar_v.InitFin
		_ = fin
		reuse := requestActor(c, sid, owner, handler, qon, init, fin)
		var me AlPid[H3WkCmd] = self()
		send(owner, H3WkDone{W: me, Sid: sid, Reuse: reuse})
		if (alTruthy(reuse) && alTruthy(workerVerdict(owner, alWrap((sysTimeNs() + 10000000000)), 10000))) {
			return requestWorkerLoop(c, owner, handler)
		} else {
			return alSym("retired")
		}
	}
	if _, ok := __xar_msg.(H3WkStop); ok {
		return alSym("stopped")
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		if alEqual(p, owner) {
			return alSym("orphaned")
		}
	}
	return requestWorkerLoop(c, owner, handler)
}

// Send H3WkStop to every idle worker in ws.
// local
// !caps: !actors
func stopIdleWorkers(ws []AlPid[H3WkCmd]) bool {
	if (ws == nil) {
		return true
	} else {
		send(alHead(ws), H3WkStop{})
		return stopIdleWorkers(alTail(ws))
	}
}

// Remove worker p from an idle worker list.
// local
func dropIdleWorker(ws []AlPid[H3WkCmd], p AlPid[H3WkCmd], acc []AlPid[H3WkCmd]) []AlPid[H3WkCmd] {
	if (ws == nil) {
		return reverse(acc)
	} else if alEqual(alHead(ws), p) {
		return dropIdleWorker(alTail(ws), p, acc)
	} else {
		return dropIdleWorker(alTail(ws), p, alCons(alHead(ws), acc))
	}
}

// Per-connection request-body accounting: the byte cap, the bytes currently reserved and each request
// actor's share (released when its body is complete or the actor exits).
type H3Budget struct {
	Cap int64
	Held int64
	Charged map[AlPid[H3Ack]]int64
}

func makeH3budget(cap int64, held int64, charged map[AlPid[H3Ack]]int64) H3Budget {
	return H3Budget{Cap: cap, Held: held, Charged: charged}
}

// Apply one H3Charge of n bytes from requester r (n <= 0 releases at most what r holds): returns
// (reply . budget), reply 1 when granted and 0 when the cap would be exceeded.
// local
func budgetStep(b H3Budget, r AlPid[H3Ack], n int64) struct{ Head int64; Tail H3Budget } {
	charged := h3budgetCharged(b)
	held := h3budgetHeld(b)
	cap_2 := h3budgetCap(b)
	have := alMapGetOr(charged, r, 0)
	d := func() any {
		if (n > 0) {
			if ((held <= cap_2) && (n <= alWrap((cap_2 - held)))) {
				return n
			} else {
				return 0
			}
		} else if (n < alWrap((0 - have))) {
			return alWrap((0 - have))
		} else {
			return n
		}
	}()
	left := alWrap((have + d))
	return struct{ Head int64; Tail H3Budget }{Head: func() any { if ((n <= 0) || (d > 0)) { return 1 }; return 0 }(), Tail: makeH3budget(
		cap_2,
		alWrap((held + d)),
		func() any {
			if (left > 0) {
				return alPut(charged, r, left)
			} else if alHas(charged, r) {
				return alDel(charged, r)
			} else {
				return charged
			}
		}(),
	)}
}

// Release whatever an exited request actor p still held.
// local
func budgetDrop(b H3Budget, p AlPid[H3Ack]) H3Budget {
	charged := h3budgetCharged(b)
	if alHas(charged, p) {
		return makeH3budget(h3budgetCap(b), alWrap((h3budgetHeld(b) - alGet(charged, p))), alDel(charged, p))
	} else {
		return b
	}
}

// Remove one entry from a request tracking map if present.
// local
func untrack(active map[AlPid[H3WkCmd]]int64, p AlPid[H3WkCmd]) map[AlPid[H3WkCmd]]int64 {
	if alHas(active, p) {
		return alNarrow[map[AlPid[H3WkCmd]]int64](alDel(active, p))
	} else {
		return active
	}
}

// Wait for in-flight requests to finish (bounded), then close with H3_NO_ERROR. Budget requests keep
// being answered so uploads already in flight can complete during the drain.
// local
// !caps: (!io !actors)
func connDrain(c q.Quicconn, active map[AlPid[H3WkCmd]]int64, deadline int64, bud H3Budget) bool {
	if ((alLen(mapKeys(active)) == 0) || (sysTimeNs() >= deadline)) {
		return q.quicClose(c, 256, "server shutdown")
	} else {
		__xar_msg := alRecvTimeout(50) // recv-match
		if __xar_msg == nil {
			return connDrain(c, active, deadline, bud)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(H3WkDone); ok {
				w := __xar_v.W
				_ = w
				reuse := __xar_v.Reuse
				_ = reuse
				if alTruthy(reuse) {
					send(w, H3WkStop{})
				}
				return connDrain(c, untrack(active, w), deadline, bud)
			}
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				p := alHead(alTail(__xar_m))
				_ = p
				return connDrain(c, untrack(active, p), deadline, budgetDrop(bud, p))
			}
			if __xar_v, ok := __xar_m.(H3Charge); ok {
				reply := __xar_v.Reply
				_ = reply
				rtag := __xar_v.Tag
				_ = rtag
				n := __xar_v.N
				_ = n
				r := budgetStep(bud, reply, n)
				if (n > 0) {
					send(reply, H3Ok{Tag: rtag, V: alHead(r)})
				}
				return connDrain(c, active, deadline, alTail(r))
			}
			panic("non-exhaustive")
		}
	}
}

// Per-connection server actor: control stream, pooled request worker dispatch, critical unidirectional stream
// registration, QPACK dynamic table encoder/decoder streams, request-body budget, and graceful GOAWAY.
// local
// !caps: (!io !actors !e)
func serverConn(c q.Quicconn, handler func(H3Request) H3Response, ctlSid int64, tag int64, active map[AlPid[H3WkCmd]]int64, idle []AlPid[H3WkCmd], maxBidi int64, claimed []int64, bud H3Budget, qctx H3QpackCtx) AlSym {
	__xar_msg := alRecvTimeout(60000) // recv-match
	if __xar_msg == nil {
		return serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, qctx)
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if false {
			if (tg == tag) {
				if (sid >= 0) {
					me := self()
					ntag := alWrap((tag + 1))
					_acc := q.quicAcceptStreamDataAsync(c, ntag, 1000)
					if ((sid & 2) == 2) {
						up := spawn(
							func() any {
								return uniStream(c, sid, me, "", nil)
							},
							nil,
						)
						monitor(up)
						return serverConn(c, handler, ctlSid, ntag, active, idle, maxBidi, claimed, bud, qctx)
					} else {
						qon := (h3qpackctxLocalCap(qctx) > 0)
						haveIdle := (!(idle == nil))
						var w AlPid[H3WkCmd] = func() any {
							if alTruthy(haveIdle) {
								return alHead(idle)
							} else {
								var nw AlPid[H3WkCmd] = spawn(
									func() any {
										monitor(me)
										return requestWorkerLoop(c, me, handler)
									},
									nil,
								)
								monitor(nw)
								return nw
							}
						}()
						idle1 := func() any { if alTruthy(haveIdle) { return alTail(idle) }; return idle }()
						send(w, H3WkRun{Sid: sid, Qon: qon, Init: init, InitFin: fin})
						return serverConn(
							c,
							handler,
							ctlSid,
							ntag,
							alPut(active, w, sid),
							idle1,
							func() any { if (sid > maxBidi) { return sid }; return maxBidi }(),
							claimed,
							bud,
							qctx,
						)
					}
				} else {
					if (!alTruthy(connOpen(c))) {
						stopIdleWorkers(idle)
						return alSym("closed")
					} else {
						ntag := alWrap((tag + 1))
						q.quicAcceptStreamDataAsync(c, ntag, 1000)
						return serverConn(c, handler, ctlSid, ntag, active, idle, maxBidi, claimed, bud, qctx)
					}
				}
			}
		}
		if __xar_v, ok := __xar_m.(H3WkDone); ok {
			w := __xar_v.W
			_ = w
			sid := __xar_v.Sid
			_ = sid
			reuse := __xar_v.Reuse
			_ = reuse
			qctx2 := func() any {
				if (h3qpackctxBlocked(qctx) == nil) {
					return qctx
				} else {
					r := dropBlockedSid(h3qpackctxBlocked(qctx), sid, nil, nil)
					if alTruthy(alTail(r)) {
						return h3QpackCancelSid(c, qctx, sid)
					} else {
						return qctx
					}
				}
			}()
			poolOk := alAnd(reuse, func() any { return (alLen(idle) < 32) })
			idle1 := func() any { if alTruthy(poolOk) { return alCons(w, idle) }; return idle }()
			if alTruthy(reuse) {
				send(w, func() any { if alTruthy(poolOk) { return H3WkPooled{} }; return H3WkStop{} }())
			}
			return serverConn(c, handler, ctlSid, tag, untrack(active, w), idle1, maxBidi, claimed, bud, qctx2)
		}
		if __xar_v, ok := __xar_m.(H3Claim); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			ty := __xar_v.Ty
			_ = ty
			code := h3UniCheck(claimed, ty)
			send(reply, H3Ok{Tag: rtag, V: code})
			return serverConn(
				c,
				handler,
				ctlSid,
				tag,
				active,
				idle,
				maxBidi,
				func() any { if (code == 0) { return alCons(ty, claimed) }; return claimed }(),
				bud,
				qctx,
			)
		}
		if __xar_v, ok := __xar_m.(H3PeerSettings); ok {
			pcap := __xar_v.Qcap
			_ = pcap
			pblk := __xar_v.Qblocked
			_ = pblk
			return serverConn(
				c,
				handler,
				ctlSid,
				tag,
				active,
				idle,
				maxBidi,
				claimed,
				bud,
				h3QpackOnSettings(c, qctx, pcap, pblk),
			)
		}
		if __xar_v, ok := __xar_m.(H3QpackEncBytes); ok {
			chunk := __xar_v.Data
			_ = chunk
			return serverConn(
				c,
				handler,
				ctlSid,
				tag,
				active,
				idle,
				maxBidi,
				claimed,
				bud,
				h3QpackOnEnc(c, qctx, chunk),
			)
		}
		if __xar_v, ok := __xar_m.(H3QpackDecBytes); ok {
			chunk := __xar_v.Data
			_ = chunk
			return serverConn(
				c,
				handler,
				ctlSid,
				tag,
				active,
				idle,
				maxBidi,
				claimed,
				bud,
				h3QpackOnDec(c, qctx, chunk),
			)
		}
		if __xar_v, ok := __xar_m.(H3QpackEncReq); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			sid := __xar_v.Sid
			_ = sid
			fields := __xar_v.Fields
			_ = fields
			return serverConn(
				c,
				handler,
				ctlSid,
				tag,
				active,
				idle,
				maxBidi,
				claimed,
				bud,
				h3QpackDoEnc(c, qctx, reply, rtag, sid, fields),
			)
		}
		if __xar_v, ok := __xar_m.(H3QpackDecReq); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			sid := __xar_v.Sid
			_ = sid
			blk := __xar_v.Blk
			_ = blk
			return serverConn(
				c,
				handler,
				ctlSid,
				tag,
				active,
				idle,
				maxBidi,
				claimed,
				bud,
				h3QpackDoDec(c, qctx, reply, rtag, sid, blk),
			)
		}
		if __xar_v, ok := __xar_m.(H3QpackCancel); ok {
			sid := __xar_v.Sid
			_ = sid
			return serverConn(
				c,
				handler,
				ctlSid,
				tag,
				active,
				idle,
				maxBidi,
				claimed,
				bud,
				h3QpackCancelSid(c, qctx, sid),
			)
		}
		if __xar_v, ok := __xar_m.(H3Charge); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			n := __xar_v.N
			_ = n
			r := budgetStep(bud, reply, n)
			if (n > 0) {
				send(reply, H3Ok{Tag: rtag, V: alHead(r)})
			}
			return serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, alTail(r), qctx)
		}
		if (alIsPair(__xar_m) &&
			(alHead(__xar_m) == alSym("down")) &&
			(alIsPair(alTail(__xar_m)) &&
				(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
			p := alHead(alTail(__xar_m))
			_ = p
			reason := alHead(alTail(alTail(__xar_m)))
			_ = reason
			qctx2 := func() any {
				if alHas(active, p) {
					asid := active[p]
					if (!(alEq(reason, alSym("normal")))) {
						q.quicStreamReset(c, asid, 258)
						return h3QpackCancelSid(c, qctx, asid)
					} else if (h3qpackctxBlocked(qctx) == nil) {
						return qctx
					} else {
						r := dropBlockedSid(h3qpackctxBlocked(qctx), asid, nil, nil)
						if alTruthy(alTail(r)) {
							return h3QpackCancelSid(c, qctx, asid)
						} else {
							return qctx
						}
					}
				} else {
					return qctx
				}
			}()
			return serverConn(
				c,
				handler,
				ctlSid,
				tag,
				untrack(active, p),
				dropIdleWorker(idle, p, nil),
				maxBidi,
				claimed,
				budgetDrop(bud, p),
				qctx2,
			)
		}
		if __xar_v, ok := __xar_m.(H3Stop); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			goaway := func() any {
				if (maxBidi < 0) {
					return 0
				} else if (maxBidi > alWrap((qw.vlqCeiling() - 4))) {
					return qw.vlqCeiling()
				} else {
					return alWrap((maxBidi + 4))
				}
			}()
			stopIdleWorkers(idle)
			q.quicStreamSend(c, ctlSid, h3EncodeFrame(H3Goaway{Id: goaway}), nil)
			connDrain(c, active, alWrap((sysTimeNs() + 5000000000)), bud)
			send(reply, H3Ok{Tag: rtag, V: goaway})
			return alSym("stopped")
		}
		if __xar_v, ok := __xar_m.(H3StopDeadline); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			dlNs := __xar_v.DlNs
			_ = dlNs
			goaway := func() any {
				if (maxBidi < 0) {
					return 0
				} else if (maxBidi > alWrap((qw.vlqCeiling() - 4))) {
					return qw.vlqCeiling()
				} else {
					return alWrap((maxBidi + 4))
				}
			}()
			rem := alWrap((dlNs - net.acrMonotonicNs()))
			span := func() any {
				if (rem <= 0) {
					return 0
				} else if (rem < 5000000000) {
					return rem
				} else {
					return 5000000000
				}
			}()
			stopIdleWorkers(idle)
			q.quicStreamSend(c, ctlSid, h3EncodeFrame(H3Goaway{Id: goaway}), nil)
			connDrain(c, active, alWrap((sysTimeNs() + span)), bud)
			send(reply, H3Ok{Tag: rtag, V: goaway})
			return alSym("stopped")
		}
		if _, ok := __xar_m.(H3GoawaySeen); ok {
			return serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, qctx)
		}
		panic("non-exhaustive")
	}
}

// Per-connection actor entry: open the control stream (and QPACK uni streams if enabled), then serve.
// local
// !caps: (!io !actors !e)
func serverConnStart(c q.Quicconn, handler func(H3Request) H3Response, cap_2 int64, qcap int64, qblk int64) AlSym {
	ctl := q.quicOpenStream(c, nil)
	tag := 1
	if (ctl < 0) {
		q.quicClose(c, 259, "cannot open control stream")
		return alSym("error")
	} else {
		qs := openQpackStreams(c, qcap)
		q.quicStreamSend(c, ctl, controlPreface(qcap, qblk), nil)
		q.quicAcceptStreamDataAsync(c, tag, 1000)
		return serverConn(
			c,
			handler,
			ctl,
			tag,
			map[any]any{},
			nil,
			-1,
			nil,
			makeH3budget(cap_2, 0, map[any]any{}),
			h3QpackNew(qcap, qblk, alHead(qs), alTail(qs)),
		)
	}
}

// Ask every connection actor to shut down gracefully, all at once.
// local
// !caps: !actors
func sendStops(ps []AlPid[H3Ctl], tag int64) bool {
	if (ps == nil) {
		return true
	} else {
		send(alHead(ps), H3Stop{Reply: self(), Tag: tag})
		return sendStops(alTail(ps), tag)
	}
}

// Ask every connection actor to shut down within dl-ns, all at once.
// local
// !caps: !actors
func sendStopsDl(ps []AlPid[H3Ctl], tag int64, dlNs int64) bool {
	if (ps == nil) {
		return true
	} else {
		send(alHead(ps), H3StopDeadline{Reply: self(), Tag: tag, DlNs: dlNs})
		return sendStopsDl(alTail(ps), tag, dlNs)
	}
}

// Run live acr_quic's 60 s quic-listener-close inside a spawned bounded-wait helper clipped to dl-ns.
// Kills the wait helper on timeout and returns nil so callers report ShutdownDeadlineExpired.
// local
// !caps: (!io !actors)
func closeQuicListenerBounded(l q.Quiclistener, dlNs int64) bool {
	tag := net.acrMonotonicNs()
	var me AlPid[H3Ack] = self()
	helper := spawn(
		func() bool {
			ok := q.quicListenerClose(l)
			send(me, H3Ok{Tag: tag, V: func() any { if alTruthy(ok) { return 1 }; return 0 }()})
			return ok
		},
		nil,
	)
	remMs := alWrap(alDiv(alWrap((dlNs - net.acrMonotonicNs())), 1000000))
	waitMs := func() any { if (remMs > 0) { return remMs }; return 0 }()
	__xar_msg := alRecvTimeout(waitMs) // recv-match
	if __xar_msg == nil {
		sup.exitActor(helper, alSym("kill"))
		return nil
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(H3Ok); ok {
			tg := __xar_v.Tag
			_ = tg
			v := __xar_v.V
			_ = v
			if (tg == tag) {
				return (v == 1)
			}
		}
		panic("non-exhaustive")
	}
}

// Wait (bounded by deadline) until every connection actor acknowledged or exited.
// local
// !caps: (!io !actors)
func awaitStops(ps []AlPid[H3Ctl], tag int64, deadline int64) bool {
	left := alWrap(alDiv(alWrap((deadline - sysTimeNs())), 1000000))
	if ((ps == nil) || (left <= 0)) {
		return (ps == nil)
	} else {
		__xar_msg := alRecvTimeout(left) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				p := alHead(alTail(__xar_m))
				_ = p
				return awaitStops(removePid(ps, p, nil), tag, deadline)
			}
			if __xar_v, ok := __xar_m.(H3Ok); ok {
				tg := __xar_v.Tag
				_ = tg
				if (tg == tag) {
					return awaitStops(ps, tag, deadline)
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Force-kill surviving H3 connection actors after deadline expiry so none are orphaned.
// local
// !caps: !actors
func killH3Conns(ps []AlPid[H3Ctl]) bool {
	if (ps == nil) {
		return nil
	} else {
		sup.exitActor(alHead(ps), alSym("kill"))
		return killH3Conns(alTail(ps))
	}
}

// Wait (bounded by deadline) until every connection actor exits; kills survivors on expiry.
// local
// !caps: (!io !actors)
func awaitStopsKill(ps []AlPid[H3Ctl], tag int64, deadline int64) bool {
	left := alWrap(alDiv(alWrap((deadline - sysTimeNs())), 1000000))
	if (ps == nil) {
		return true
	} else if (left <= 0) {
		return killH3Conns(ps)
	} else {
		__xar_msg := alRecvTimeout(left) // recv-match
		if __xar_msg == nil {
			return killH3Conns(ps)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				p := alHead(alTail(__xar_m))
				_ = p
				return awaitStopsKill(removePid(ps, p, nil), tag, deadline)
			}
			if __xar_v, ok := __xar_m.(H3Ok); ok {
				tg := __xar_v.Tag
				_ = tg
				if (tg == tag) {
					return awaitStopsKill(ps, tag, deadline)
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Remove a pid from a list.
// local
func removePid(ps []AlPid[H3Ctl], p AlPid[H3Ctl], acc []AlPid[H3Ctl]) []AlPid[H3Ctl] {
	if (ps == nil) {
		return reverse(acc)
	} else if alEqual(alHead(ps), p) {
		return removePid(alTail(ps), p, acc)
	} else {
		return removePid(alTail(ps), p, alCons(alHead(ps), acc))
	}
}

// Acceptor actor: accept QUIC connections and spawn a server actor for each until stopped.
// local
// !caps: (!io !actors !e)
func acceptor(l q.Quiclistener, handler func(H3Request) H3Response, tag int64, conns []AlPid[H3Ctl], cap_2 int64, qcap int64, qblk int64) AlSym {
	__xar_msg := alRecvTimeout(60000) // recv-match
	if __xar_msg == nil {
		return acceptor(l, handler, tag, conns, cap_2, qcap, qblk)
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if false {
			if (tg == tag) {
				ntag := sysTimeNs()
				q.quicAcceptAsync(l, ntag, 1000)
				if alTruthy(pidp(p)) {
					qc := q.makeQuicconn(p, nil)
					cp := spawn(
						func() any {
							return serverConnStart(qc, handler, cap_2, qcap, qblk)
						},
						nil,
					)
					monitor(cp)
					return acceptor(l, handler, ntag, alCons(cp, conns), cap_2, qcap, qblk)
				} else {
					return acceptor(l, handler, ntag, conns, cap_2, qcap, qblk)
				}
			}
		}
		if (alIsPair(__xar_m) &&
			(alHead(__xar_m) == alSym("down")) &&
			(alIsPair(alTail(__xar_m)) &&
				(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
			p := alHead(alTail(__xar_m))
			_ = p
			return acceptor(l, handler, tag, removePid(conns, p, nil), cap_2, qcap, qblk)
		}
		if __xar_v, ok := __xar_m.(H3Stop); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			{
				tag2 := sysTimeNs()
				sendStops(conns, tag2)
				awaitStops(conns, tag2, alWrap((sysTimeNs() + 20000000000)))
			}
			q.quicListenerClose(l)
			send(reply, H3Ok{Tag: rtag, V: alLen(conns)})
			return alSym("stopped")
		}
		if __xar_v, ok := __xar_m.(H3StopDeadline); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			dlNs := __xar_v.DlNs
			_ = dlNs
			tag2 := sysTimeNs()
			rem := alWrap((dlNs - net.acrMonotonicNs()))
			cdl := alWrap((sysTimeNs() + func() any { if (rem > 0) { return rem }; return 0 }()))
			sendStopsDl(conns, tag2, dlNs)
			connsOk := awaitStopsKill(conns, tag2, cdl)
			qOk := closeQuicListenerBounded(l, dlNs)
			send(
				reply,
				H3Ok{Tag: rtag, V: func() any { if (alTruthy(connsOk) && alTruthy(qOk)) { return 1 }; return 0 }()},
			)
			return alSym("stopped")
		}
		panic("non-exhaustive")
	}
}

// Start an HTTP/3 server with explicit request-body budget and RFC 9204 QPACK dynamic table limits.
// !caps: (!io !actors !fs-ro !e)
func acrH3StartQpack(host string, port int64, cfg q.Quicconfig, handler func(H3Request) H3Response, maxBuffered int64, qpackCap int64, qpackBlocked int64) *H3Server {
	l := q.quicListen(host, port, cfg)
	cap_2 := func() any { if (maxBuffered < 0) { return 0 }; return maxBuffered }()
	qc := func() any {
		if (qpackCap < 0) {
			return 0
		} else if (qpackCap > 65536) {
			return 65536
		} else {
			return qpackCap
		}
	}()
	qb := func() any {
		if (qpackBlocked < 0) {
			return 0
		} else if (qpackBlocked > 1024) {
			return 1024
		} else {
			return qpackBlocked
		}
	}()
	if (l == nil) {
		return nil
	} else {
		p := spawn(
			func() any {
				tag := sysTimeNs()
				q.quicAcceptAsync(l, tag, 1000)
				return acceptor(l, handler, tag, nil, cap_2, qc, qb)
			},
			nil,
		)
		return makeH3server(l, p, q.quicListenerPort(l))
	}
}

// Start an HTTP/3 server on host:port with max-buffered request-body budget and static QPACK (cap=0).
// !caps: (!io !actors !fs-ro !e)
func acrH3StartOpts(host string, port int64, cfg q.Quicconfig, handler func(H3Request) H3Response, maxBuffered int64) *H3Server {
	return acrH3StartQpack(host, port, cfg, handler, maxBuffered, 0, 0)
}

// Start an HTTP/3 server with the default 16 MiB per-connection request-body budget.
// !caps: (!io !actors !fs-ro !e)
func acrH3Start(host string, port int64, cfg q.Quicconfig, handler func(H3Request) H3Response) *H3Server {
	return acrH3StartOpts(host, port, cfg, handler, connBodyBudget())
}

// Bound UDP port of a server.
func acrH3Port(s H3Server) int64 {
	return h3serverPort(s)
}

// Gracefully stop: GOAWAY on every connection, drain in-flight requests, CONNECTION_CLOSE
// with H3_NO_ERROR, then close the listener. Fast-fails if the acceptor is already gone and
// consumes its DOWN notice so zero stale mail leaks.
// !caps: (!io !actors)
func acrH3Stop(s H3Server) bool {
	ap := h3serverPid(s)
	if (!alTruthy(__acr_rt_pid_alive(ap))) {
		return nil
	} else {
		tag := sysTimeNs()
		monitor(ap)
		send(ap, H3Stop{Reply: self(), Tag: tag})
		__xar_msg := alRecvTimeout(30000) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(H3Ok); ok {
				tg := __xar_v.Tag
				_ = tg
				if (tg == tag) {
					{
						__xar_msg_2 := alRecvTimeout(2000) // recv-match
						if __xar_msg_2 == nil {
							_ = nil
						} else {
							__xar_m_2 := alAt(__xar_msg_2, 1)
							if ((alIsPair(__xar_m_2) &&
									(alHead(__xar_m_2) == alSym("down")) &&
									(alIsPair(alTail(__xar_m_2)) &&
										(alIsPair(alTail(alTail(__xar_m_2))) && (alTail(alTail(alTail(__xar_m_2))) == nil)))) &&
								func() bool { p := alHead(alTail(__xar_m_2)); _ = p; return alEqual(p, ap) }()) {
								p := alHead(alTail(__xar_m_2))
								_ = p
								_ = true
							}
						}
					}
					return true
				}
			}
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				p := alHead(alTail(__xar_m))
				_ = p
				if alEqual(p, ap) {
					return nil
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Bounded deadline stop: bounds connection drain and quic-listener-close to monotonic dl-ns
// with a 250 ms inner margin so the acceptor completes force-kill cleanup before the caller times out.
// !caps: (!io !actors)
func acrH3StopDeadline(s H3Server, dlNs int64) bool {
	ap := h3serverPid(s)
	if (!alTruthy(__acr_rt_pid_alive(ap))) {
		return nil
	} else {
		now := net.acrMonotonicNs()
		inner0 := alWrap((dlNs - 250000000))
		innerDl := func() any { if (inner0 > now) { return inner0 }; return now }()
		tag := now
		var me AlPid[H3Ack] = self()
		remMs := alWrap(alDiv(alWrap((dlNs - now)), 1000000))
		waitMs := func() any { if (remMs > 0) { return remMs }; return 0 }()
		monitor(ap)
		send(ap, H3StopDeadline{Reply: me, Tag: tag, DlNs: innerDl})
		__xar_msg := alRecvTimeout(waitMs) // recv-match
		if __xar_msg == nil {
			sup.exitActor(ap, alSym("kill"))
			{
				__xar_msg_2 := alRecvTimeout(500) // recv-match
				if __xar_msg_2 == nil {
					_ = nil
				} else {
					__xar_m := alAt(__xar_msg_2, 1)
					if ((alIsPair(__xar_m) &&
							(alHead(__xar_m) == alSym("down")) &&
							(alIsPair(alTail(__xar_m)) &&
								(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) &&
						func() bool { p := alHead(alTail(__xar_m)); _ = p; return alEqual(p, ap) }()) {
						p := alHead(alTail(__xar_m))
						_ = p
						_ = true
					}
				}
			}
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(H3Ok); ok {
				tg := __xar_v.Tag
				_ = tg
				v := __xar_v.V
				_ = v
				if (tg == tag) {
					{
						__xar_msg_2 := alRecvTimeout(2000) // recv-match
						if __xar_msg_2 == nil {
							_ = nil
						} else {
							__xar_m_2 := alAt(__xar_msg_2, 1)
							if ((alIsPair(__xar_m_2) &&
									(alHead(__xar_m_2) == alSym("down")) &&
									(alIsPair(alTail(__xar_m_2)) &&
										(alIsPair(alTail(alTail(__xar_m_2))) && (alTail(alTail(alTail(__xar_m_2))) == nil)))) &&
								func() bool { p := alHead(alTail(__xar_m_2)); _ = p; return alEqual(p, ap) }()) {
								p := alHead(alTail(__xar_m_2))
								_ = p
								_ = true
							}
						}
					}
					return (v == 1)
				}
			}
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				p := alHead(alTail(__xar_m))
				_ = p
				if alEqual(p, ap) {
					return nil
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Client helper actor: read server unidirectional streams, enforce critical stream uniqueness,
// drive RFC 9204 QPACK dynamic table streams, and track GOAWAY until the QUIC connection closes.
// local
// !caps: (!io !actors)
func clientCtl(c q.Quicconn, tag int64, goaway int64, claimed []int64, qctx H3QpackCtx) AlSym {
	__xar_msg := alRecvTimeout(60000) // recv-match
	if __xar_msg == nil {
		if alTruthy(connOpen(c)) {
			return clientCtl(c, tag, goaway, claimed, qctx)
		} else {
			return clientCtlClosed(goaway)
		}
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if (alIsPair(__xar_m) &&
			(alHead(__xar_m) == alSym("down")) &&
			(alIsPair(alTail(__xar_m)) &&
				(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
			p := alHead(alTail(__xar_m))
			_ = p
			if alEqual(p, q.quicconnPid(c)) {
				return clientCtlClosed(goaway)
			}
		}
		if false {
			if (tg == tag) {
				if ((sid < 0) && (!alTruthy(connOpen(c)))) {
					return clientCtlClosed(goaway)
				} else if ((sid >= 0) && ((sid & 2) == 0)) {
					q.quicClose(c, 259, "server-initiated bidirectional stream")
					return clientCtlClosed(goaway)
				} else {
					ntag := sysTimeNs()
					me := self()
					if (sid >= 0) {
						spawn(
							func() any {
								return uniStream(c, sid, me, "", true)
							},
							nil,
						)
					}
					q.quicAcceptStreamAsync(c, ntag, 1000)
					return clientCtl(c, ntag, goaway, claimed, qctx)
				}
			}
		}
		if __xar_v, ok := __xar_m.(H3Claim); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			ty := __xar_v.Ty
			_ = ty
			code := h3UniCheck(claimed, ty)
			send(reply, H3Ok{Tag: rtag, V: code})
			return clientCtl(
				c,
				tag,
				goaway,
				func() any { if (code == 0) { return alCons(ty, claimed) }; return claimed }(),
				qctx,
			)
		}
		if __xar_v, ok := __xar_m.(H3PeerSettings); ok {
			pcap := __xar_v.Qcap
			_ = pcap
			pblk := __xar_v.Qblocked
			_ = pblk
			return clientCtl(c, tag, goaway, claimed, h3QpackOnSettings(c, qctx, pcap, pblk))
		}
		if __xar_v, ok := __xar_m.(H3QpackEncBytes); ok {
			chunk := __xar_v.Data
			_ = chunk
			return clientCtl(c, tag, goaway, claimed, h3QpackOnEnc(c, qctx, chunk))
		}
		if __xar_v, ok := __xar_m.(H3QpackDecBytes); ok {
			chunk := __xar_v.Data
			_ = chunk
			return clientCtl(c, tag, goaway, claimed, h3QpackOnDec(c, qctx, chunk))
		}
		if __xar_v, ok := __xar_m.(H3QpackEncReq); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			sid := __xar_v.Sid
			_ = sid
			fields := __xar_v.Fields
			_ = fields
			return clientCtl(c, tag, goaway, claimed, h3QpackDoEnc(c, qctx, reply, rtag, sid, fields))
		}
		if __xar_v, ok := __xar_m.(H3QpackDecReq); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			sid := __xar_v.Sid
			_ = sid
			blk := __xar_v.Blk
			_ = blk
			return clientCtl(c, tag, goaway, claimed, h3QpackDoDec(c, qctx, reply, rtag, sid, blk))
		}
		if __xar_v, ok := __xar_m.(H3QpackCancel); ok {
			sid := __xar_v.Sid
			_ = sid
			return clientCtl(c, tag, goaway, claimed, h3QpackCancelSid(c, qctx, sid))
		}
		if __xar_v, ok := __xar_m.(H3QpackStats); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			send(
				reply,
				H3Pair{Tag: rtag, A: qp.qpacktableInsertCount(h3qpackctxEncTbl(qctx)), B: qp.qpacktableInsertCount(h3qpackctxDecTbl(qctx))},
			)
			return clientCtl(c, tag, goaway, claimed, qctx)
		}
		if __xar_v, ok := __xar_m.(H3GoawaySeen); ok {
			id := __xar_v.Id
			_ = id
			if ((goaway >= 0) && (id > goaway)) {
				q.quicClose(c, 264, "GOAWAY id increased")
				return clientCtl(c, tag, goaway, claimed, qctx)
			} else {
				q.quicSetGoaway(c, id)
				return clientCtl(c, tag, id, claimed, qctx)
			}
		}
		if __xar_v, ok := __xar_m.(H3Query); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			send(reply, H3Ok{Tag: rtag, V: goaway})
			return clientCtl(c, tag, goaway, claimed, qctx)
		}
		if __xar_v, ok := __xar_m.(H3Polling); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			send(reply, H3Ok{Tag: rtag, V: 1})
			return clientCtl(c, tag, goaway, claimed, qctx)
		}
		if __xar_v, ok := __xar_m.(H3Stop); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			send(reply, H3Ok{Tag: rtag, V: goaway})
			return alSym("stopped")
		}
		panic("non-exhaustive")
	}
}

// Client helper after the QUIC connection closed: answer queries without polling the connection.
// local
// !caps: !actors
func clientCtlClosed(goaway int64) AlSym {
	__xar_msg := alRecvTimeout(60000) // recv-match
	if __xar_msg == nil {
		return alSym("closed")
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(H3GoawaySeen); ok {
			id := __xar_v.Id
			_ = id
			return clientCtlClosed(func() any { if (goaway < 0) { return id }; return goaway }())
		}
		if __xar_v, ok := __xar_m.(H3Claim); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			send(reply, H3Ok{Tag: rtag, V: 0})
			return clientCtlClosed(goaway)
		}
		if __xar_v, ok := __xar_m.(H3Query); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			send(reply, H3Ok{Tag: rtag, V: goaway})
			return clientCtlClosed(goaway)
		}
		if __xar_v, ok := __xar_m.(H3Polling); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			send(reply, H3Ok{Tag: rtag, V: 0})
			return clientCtlClosed(goaway)
		}
		if __xar_v, ok := __xar_m.(H3QpackStats); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			send(reply, H3Pair{Tag: rtag, A: 0, B: 0})
			return clientCtlClosed(goaway)
		}
		if __xar_v, ok := __xar_m.(H3QpackDecReq); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			send(reply, H3DecReply{Tag: rtag, Fields: nil, Err: 512})
			return clientCtlClosed(goaway)
		}
		if __xar_v, ok := __xar_m.(H3QpackEncReq); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			fields := __xar_v.Fields
			_ = fields
			send(reply, H3EncReply{Tag: rtag, Blk: qpackEncodeFieldSection(fields)})
			return clientCtlClosed(goaway)
		}
		if _, ok := __xar_m.(H3QpackCancel); ok {
			return clientCtlClosed(goaway)
		}
		if __xar_v, ok := __xar_m.(H3Stop); ok {
			reply := __xar_v.Reply
			_ = reply
			rtag := __xar_v.Tag
			_ = rtag
			send(reply, H3Ok{Tag: rtag, V: goaway})
			return alSym("closed")
		}
		panic("non-exhaustive")
	}
}

// Connect to an HTTP/3 server with explicit RFC 9204 QPACK dynamic table capacity and blocked-stream cap.
// !caps: (!io !actors !fs-ro)
func acrH3ConnectQpack(host string, port int64, cfg q.Quicconfig, tmo int64, qpackCap int64, qpackBlocked int64) *H3Client {
	c := q.quicConnect(host, port, cfg, tmo)
	qc := func() any {
		if (qpackCap < 0) {
			return 0
		} else if (qpackCap > 65536) {
			return 65536
		} else {
			return qpackCap
		}
	}()
	qb := func() any {
		if (qpackBlocked < 0) {
			return 0
		} else if (qpackBlocked > 1024) {
			return 1024
		} else {
			return qpackBlocked
		}
	}()
	if (c == nil) {
		return nil
	} else {
		ctl := q.quicOpenStream(c, nil)
		if ((ctl < 0) || (!(alTruthy(q.quicStreamSend(c, ctl, controlPreface(qc, qb), nil))))) {
			q.quicClose(c, 258, "control stream")
			return nil
		} else {
			qs := openQpackStreams(c, qc)
			qctx := h3QpackNew(qc, qb, alHead(qs), alTail(qs))
			p := spawn(
				func() any {
					tag := sysTimeNs()
					monitor(q.quicconnPid(c))
					q.quicAcceptStreamAsync(c, tag, 1000)
					return clientCtl(c, tag, -1, nil, qctx)
				},
				nil,
			)
			return makeH3client(c, ctl, p, host, (qc > 0))
		}
	}
}

// Connect to an HTTP/3 server with static QPACK (SETTINGS_QPACK_MAX_TABLE_CAPACITY = 0).
// !caps: (!io !actors !fs-ro)
func acrH3Connect(host string, port int64, cfg q.Quicconfig, tmo int64) *H3Client {
	return acrH3ConnectQpack(host, port, cfg, tmo, 0, 0)
}

// Return a copy of cl sending explicit RFC 9114 :authority (e.g. "host:port") on requests.
func acrH3ClientWithAuthority(cl H3Client, authority string) H3Client {
	return h3clientWithHost(cl, authority)
}

// Wait up to rem-ms for H3Pair(tag) from ctl, fast-failing if ctl exits (zero leaked monitors).
// local
// !caps: !actors
func h3AwaitPair(ctl AlPid[H3Ctl], tag int64, slice int64, rem int64) struct{ Head int64; Tail int64 } {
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
			return alCons(nil, alCons(0, 0))
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(H3Pair); ok {
				tg := __xar_v.Tag
				_ = tg
				a := __xar_v.A
				_ = a
				b := __xar_v.B
				_ = b
				if (tg == tag) {
					return alCons(true, alCons(a, b))
				}
			}
			return nil
		}
	}()
	if alTruthy(alHead(got)) {
		return alTail(got)
	} else if (alWrap((rem - w)) <= 0) {
		return struct{ Head int64; Tail int64 }{Head: 0, Tail: 0}
	} else if alTruthy(__acr_rt_pid_alive(ctl)) {
		return h3AwaitPair(
			ctl,
			tag,
			func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 500 }(),
			alWrap((rem - w)),
		)
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return struct{ Head int64; Tail int64 }{Head: 0, Tail: 0}
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(H3Pair); ok {
				tg := __xar_v.Tag
				_ = tg
				a := __xar_v.A
				_ = a
				b := __xar_v.B
				_ = b
				if (tg == tag) {
					return struct{ Head int64; Tail int64 }{Head: a, Tail: b}
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Wait up to rem-ms for H3Ok(tag) from ctl, fast-failing if ctl exits (zero leaked monitors).
// local
// !caps: !actors
func h3AwaitOk(ctl AlPid[H3Ctl], tag int64, slice int64, rem int64) int64 {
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
			return alCons(nil, -1)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(H3Ok); ok {
				tg := __xar_v.Tag
				_ = tg
				v := __xar_v.V
				_ = v
				if (tg == tag) {
					return alCons(true, v)
				}
			}
			return nil
		}
	}()
	if alTruthy(alHead(got)) {
		return alTail(got)
	} else if (alWrap((rem - w)) <= 0) {
		return -1
	} else if alTruthy(__acr_rt_pid_alive(ctl)) {
		return h3AwaitOk(
			ctl,
			tag,
			func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 500 }(),
			alWrap((rem - w)),
		)
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return -1
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(H3Ok); ok {
				tg := __xar_v.Tag
				_ = tg
				v := __xar_v.V
				_ = v
				if (tg == tag) {
					return v
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Return (encoder-insert-count . decoder-insert-count) for an HTTP/3 client connection (fast-fails if closed).
// !caps: (!io !actors)
func acrH3QpackStats(cl H3Client) struct{ Head int64; Tail int64 } {
	ctl := h3clientCtl(cl)
	if (!alTruthy(__acr_rt_pid_alive(ctl))) {
		return struct{ Head int64; Tail int64 }{Head: 0, Tail: 0}
	} else {
		tag := sysTimeNs()
		send(ctl, H3QpackStats{Reply: self(), Tag: tag})
		return h3AwaitPair(ctl, tag, 25, 5000)
	}
}

// GOAWAY stream id received from the server, or -1 when none arrived yet or the client is closed.
// !caps: (!io !actors)
func acrH3Goaway(cl H3Client) int64 {
	ctl := h3clientCtl(cl)
	if (!alTruthy(__acr_rt_pid_alive(ctl))) {
		return -1
	} else {
		tag := sysTimeNs()
		send(ctl, H3Query{Reply: self(), Tag: tag})
		return h3AwaitOk(ctl, tag, 25, 5000)
	}
}

// Diagnostic hook: 1 while the client helper still polls the QUIC connection for peer streams, 0
// once it noticed the connection is gone, -1 when the helper does not answer or is closed.
// !caps: (!io !actors)
func acrH3ClientPolling(cl H3Client) int64 {
	ctl := h3clientCtl(cl)
	if (!alTruthy(__acr_rt_pid_alive(ctl))) {
		return -1
	} else {
		tag := sysTimeNs()
		send(ctl, H3Polling{Reply: self(), Tag: tag})
		return h3AwaitOk(ctl, tag, 25, 5000)
	}
}

// Send one request on a new bidirectional stream (single-RPC quic-stream-rpc when static, or explicit
// stream open + stream-scoped QPACK dynamic encoding when QPACK is enabled) and wait up to tmo ms.
// !caps: (!io !actors)
func acrH3Request(cl H3Client, method string, path string, headers []struct{ Head string; Tail string }, body string, tmo int64) *H3Response {
	return acrH3RequestCap(cl, method, path, headers, body, tmo, -1)
}

// As acr-h3-request, but with max-bytes >= 0 a response whose DATA payload exceeds max-bytes is refused while
// it streams in: only its stream is cancelled (H3_REQUEST_CANCELLED) and nil is returned, so the shared QUIC
// connection keeps serving concurrent and later requests. A timed-out request is cancelled the same way.
// !caps: (!io !actors)
func acrH3RequestCap(cl H3Client, method string, path string, headers []struct{ Head string; Tail string }, body string, tmo int64, maxBytes int64) *H3Response {
	_ = acrH3RequestCapResult(cl, method, path, headers, body, tmo, maxBytes)
	if false {
		return r
	}
	if false {
		return nil
	}
	panic("non-exhaustive")
}

// Capped request with a diagnostic result. 'frame-budget means too many empty DATA or extension frames;
// 'too-large, 'timeout, 'transport and 'invalid-response distinguish other known failures.
// !caps: (!io !actors)
func acrH3RequestCapResult(cl H3Client, method string, path string, headers []struct{ Head string; Tail string }, body string, tmo int64, maxBytes int64) res.Result[H3Response, AlSym] {
	c := h3clientConn(cl)
	qon := h3clientQpack(cl)
	base := []any{
		alCons(":method", method),
		alCons(":scheme", "https"),
		alCons(":authority", h3clientHost(cl)),
		alCons(":path", path),
	}
	tail := func() any { if (alLen(body) > 0) { return []any{alCons("content-length", alStr(alLen(body)))} }; return nil }()
	fields := func() any { if (headers == nil) { return func() any { if (tail == nil) { return base }; return append(base, tail) }() }; return append(base, userHeaders(lowerHeaders(headers, nil), nil), tail) }()
	tmoC := h3ClampMs(tmo)
	deadline := alWrap((sysTimeNs() + alWrap((tmoC * 1000000))))
	sc0 := makeH3scan(-1, 0, 0, "", ignorableFrameLimit(), 0, 0)
	if (!alTruthy(qon)) {
		wire := h3EncodeFrames(alCons(H3Headers{Block: qpackEncodeFieldSection(fields)}, dataFrames(body, 0, nil)))
		r0 := q.quicStreamRpc(c, wire, tmoC)
		if (r0 == nil) {
			return res.err(alSym("transport"))
		} else {
			sid := alHead(r0)
			first := alHead(alTail(r0))
			return finishResponse(
				cl,
				sid,
				readResponse(
					c,
					sid,
					[]any{first},
					alLen(first),
					scanChunk(sc0, first, 0),
					alTail(alTail(r0)),
					maxBytes,
					deadline,
				),
				alEqual(method, "HEAD"),
				deadline,
			)
		}
	} else if (acrH3Goaway(cl) >= 0) {
		return res.err(alSym("transport"))
	} else {
		sid := q.quicOpenStream(c, true)
		if (sid < 0) {
			return res.err(alSym("transport"))
		} else {
			hblk := qpackRpcEnc(h3clientCtl(cl), sid, fields)
			wire := h3EncodeFrames(alCons(H3Headers{Block: hblk}, dataFrames(body, 0, nil)))
			_s := q.quicStreamSendAsync(c, sid, wire, true)
			return finishResponse(
				cl,
				sid,
				readResponse(c, sid, []any{""}, 0, sc0, nil, maxBytes, deadline),
				alEqual(method, "HEAD"),
				deadline,
			)
		}
	}
}

// Parse the response or return a stream-local error. Only framing violations close the connection. Dynamic-QPACK
// decodes share the request deadline, and a parse cut short by it reports 'timeout.
// local
// !caps: (!io !actors)
func finishResponse(cl H3Client, sid int64, rr struct{ Head AlSym; Tail string }, head bool, deadline int64) res.Result[H3Response, AlSym] {
	c := h3clientConn(cl)
	qon := h3clientQpack(cl)
	tag := rr.Head
	parsed := func() any { if alEq(tag, alSym("ok")) { return parseMessageOpt(rr.Tail, sid, h3clientCtl(cl), true, qon, deadline) }; return makeH3parsed(0, nil, -1, "") }()
	code := h3parsedCode(parsed)
	pr := parsedResponse(parsed, head)
	if (code > 0) {
		q.quicClose(c, code, "frame not allowed on request stream")
		return res.err(alSym("invalid-response"))
	} else if (!(pr == nil)) {
		return res.ok(pr)
	} else {
		if alTruthy(qon) {
			send(h3clientCtl(cl), H3QpackCancel{Sid: sid})
		}
		if alEq(tag, alSym("frame-budget")) {
			cancelStream(c, sid, 263)
		} else if (alEq(tag, alSym("too-large")) || alEq(tag, alSym("timeout"))) {
			cancelStream(c, sid, 268)
		} else {
			_ = nil
		}
		return res.err(
			func() any {
				if (!(alEq(tag, alSym("ok")))) {
					return tag
				} else if (code < 0) {
					return alSym("timeout")
				} else {
					return alSym("invalid-response")
				}
			}(),
		)
	}
}

// Close the client: GOAWAY on the control stream, stop the helper (consuming its DOWN), then close QUIC.
// !caps: (!io !actors)
func acrH3Close(cl H3Client) bool {
	c := h3clientConn(cl)
	ctl := h3clientCtl(cl)
	if alTruthy(__acr_rt_pid_alive(ctl)) {
		tag := sysTimeNs()
		q.quicStreamSend(c, h3clientCtlSid(cl), h3EncodeFrame(H3Goaway{Id: 0}), nil)
		monitor(ctl)
		send(ctl, H3Stop{Reply: self(), Tag: tag})
		__xar_msg := alRecvTimeout(2000) // recv-match
		if __xar_msg == nil {
			_ = nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if (func() bool { _, ok := __xar_m.(H3Ok); return ok }() &&
				func() bool { tg := __xar_m.(H3Ok).Tag; _ = tg; return (tg == tag) }()) {
				tg := __xar_m.(H3Ok).Tag
				_ = tg
				{
					__xar_msg_2 := alRecvTimeout(2000) // recv-match
					if __xar_msg_2 == nil {
						_ = nil
					} else {
						__xar_m_2 := alAt(__xar_msg_2, 1)
						if ((alIsPair(__xar_m_2) &&
								(alHead(__xar_m_2) == alSym("down")) &&
								(alIsPair(alTail(__xar_m_2)) &&
									(alIsPair(alTail(alTail(__xar_m_2))) && (alTail(alTail(alTail(__xar_m_2))) == nil)))) &&
							func() bool { p := alHead(alTail(__xar_m_2)); _ = p; return alEqual(p, ctl) }()) {
							p := alHead(alTail(__xar_m_2))
							_ = p
							_ = true
						}
					}
				}
				_ = true
			} else if ((alIsPair(__xar_m) &&
					(alHead(__xar_m) == alSym("down")) &&
					(alIsPair(alTail(__xar_m)) &&
						(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) &&
				func() bool { p := alHead(alTail(__xar_m)); _ = p; return alEqual(p, ctl) }()) {
				p := alHead(alTail(__xar_m))
				_ = p
				_ = true
			}
		}
	}
	return q.quicClose(c, 256, "client done")
}

