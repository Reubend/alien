// [Alien pure view (go) | 125 fns, 22 structs | 74 effectful]
// effects: spawn=4
package acr_grpc_stream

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
func alSliceHeadOpt[T any](xs []T) *T {
	if len(xs) == 0 { return nil }
	v := xs[0]
	return &v
}

// module acr_grpc_stream

// export: grpctlslink, make-grpctlslink, grpctlslink-transport, grpctlslink-ctl, grpctlslink-cipher, grpctlslink-alpn, grpctlslink-peer-cert, grpcstreamresponse, make-grpcstreamresponse, grpcstreamresponse-status, grpcstreamresponse-message, grpcstreamresponse-messages, grpcstreamresponse-headers, grpcstreamresponse-trailers, grpcrecvitem, grpcrecvmsg, grpcrecveof, grpcrecverr, grpcfeedres, grpcfeedres-buf, grpcfeedres-msgs, grpcfeedres-err, grpcinput, grpc-input-empty, grpc-input-pending-p, grpc-feed-frames, grpc-msgs-bytes, msgqueue, make-msgqueue, msgqueue-front, msgqueue-back, msgqueue-count, msgqueue-bytes, mq-empty, mq-empty-p, mq-push-one, mq-push-list, mq-pop, mq-peek, mq-to-list, mq-pressure-bytes, mq-max-queued-msgs, grpc-max-conn-buf, grpc-in-buffered, grpc-buf-sub, grpc-tls-link, grpc-h2-tls-transport, grpc-h2-start-tls, grpc-h2-connect-tls, grpc-h2-tls-rekey, grpc-status-name-impl, grpc-code-impl, gs-decode-frame-impl, gs-write-loop-impl, tls-opts-ok-impl, gs-hs-ms-impl, gsreadframe, gsrfok, gsrferr, gsrfeof, gs-read-frame-step, grpcresponse, make-grpcresponse, grpcresponse-status, grpcresponse-message, grpcresponse-payload, grpcresponse-headers, grpcresponse-trailers, grpcclient, make-grpcclient, grpcclient-h2, grpcclient-transport, grpcclient-ctl, grpcclient-authority, grpcclient-cipher, grpcclient-alpn, grpcclient-peer-cert, grpc-connect-impl, grpc-connect-tls-impl, grpc-call-raw-impl, grpc-call-stream-impl, grpc-call-impl, grpc-rekey-impl, grpc-close-impl, grpcstreamconn, grpcstreamconn-transport, grpcstreamconn-ctl, grpcstreamconn-authority, grpcstreamconn-cipher, grpcstreamconn-alpn, grpcstreamconn-peer-cert, grpcclientstream, grpcclientstream-sid, grpc-stream-connect, grpc-stream-connect-opts, grpc-stream-connect-tls, grpc-stream-connect-tls-opts, grpc-open-bidi, grpc-open-client-stream, grpc-client-send, grpc-client-close-send, grpc-client-recv, grpc-client-recv-timeout, grpc-client-cancel, grpc-client-finish, grpc-stream-rekey, grpc-stream-close, gsmgrmsg, gsmgraccept, gsmgracceptordone, gsmgrstop, gspoolmsg, gshsdone, gsacceptack, gsacceptacked, gsmgrreply, gsmgrstopped, gs-tcp-accept-loop, gs-tls-accept-loop

// import acr_net as net

// import acr_h2 as h2

// import acr_h2_hpack as hp

// import acr_h2_conn as h2c

// import acr_tls as tls

// import acr_proto as pb

// import acr_supervisor as sup

// import result

// import acr_grpc_codec as gc

// import acr_grpc_tls as gt

// An established TLS 1.3 ALPN h2 link: actor-backed H2 transport, writer control handle,
// and negotiated cipher suite, ALPN protocol and peer certificate (DER, "" when none).
type GrpcTlsLink struct {
	Transport h2.H2transport
	Ctl AlPid[gt.Grpctlsctl]
	Cipher int64
	Alpn string
	PeerCert string
}

func makeGrpctlslink(transport h2.H2transport, ctl AlPid[gt.Grpctlsctl], cipher int64, alpn string, peerCert string) GrpcTlsLink {
	return GrpcTlsLink{Transport: transport, Ctl: ctl, Cipher: cipher, Alpn: alpn, PeerCert: peerCert}
}

// Outcome of a unary call: status code, decoded grpc-message, response payload ("" unless OK),
// initial response headers, and trailers.
type GrpcResponse struct {
	Status int64
	Message string
	Payload string
	Headers map[string]string
	Trailers map[string]string
}

func makeGrpcresponse(status int64, message string, payload string, headers map[string]string, trailers map[string]string) GrpcResponse {
	return GrpcResponse{Status: status, Message: message, Payload: payload, Headers: headers, Trailers: trailers}
}

// A connected unary/server-streaming gRPC client over h2c or TLS 1.3 ALPN h2.
type GrpcClient struct {
	H2 h2.H2client
	Transport h2.H2transport
	Ctl *AlPid[gt.Grpctlsctl]
	Authority string
	Cipher int64
	Alpn string
	PeerCert string
}

func makeGrpcclient(h2 h2.H2client, transport h2.H2transport, ctl *AlPid[gt.Grpctlsctl], authority string, cipher int64, alpn string, peerCert string) GrpcClient {
	return GrpcClient{H2: h2, Transport: transport, Ctl: ctl, Authority: authority, Cipher: cipher, Alpn: alpn, PeerCert: peerCert}
}

// Canonical upper-case name of a gRPC status code, or "CODE_<n>" for codes outside 0..16.
func grpcStatusNameImpl(code int64) string {
	names := []any{
		"OK",
		"CANCELLED",
		"UNKNOWN",
		"INVALID_ARGUMENT",
		"DEADLINE_EXCEEDED",
		"NOT_FOUND",
		"ALREADY_EXISTS",
		"PERMISSION_DENIED",
		"RESOURCE_EXHAUSTED",
		"FAILED_PRECONDITION",
		"ABORTED",
		"OUT_OF_RANGE",
		"UNIMPLEMENTED",
		"INTERNAL",
		"UNAVAILABLE",
		"DATA_LOSS",
		"UNAUTHENTICATED",
	}
	if ((code >= 0) && (code <= 16)) {
		return nth(code, names)
	} else {
		return alCat("CODE_", alStr(code))
	}
}

// Position of name in names from i, or -1.
// local
func codeIndex(names []AlSym, name AlSym, i int64) int64 {
	if (names == nil) {
		return -1
	} else if alEq(alHead(names), name) {
		return i
	} else {
		return codeIndex(alTail(names), name, alWrap((i + 1)))
	}
}

// Status code for a lowercase symbol name ('ok .. 'unauthenticated), or -1 for unknown.
func grpcCodeImpl(name AlSym) int64 {
	return codeIndex(
		[]any{
			alSym("ok"),
			alSym("cancelled"),
			alSym("unknown"),
			alSym("invalid-argument"),
			alSym("deadline-exceeded"),
			alSym("not-found"),
			alSym("already-exists"),
			alSym("permission-denied"),
			alSym("resource-exhausted"),
			alSym("failed-precondition"),
			alSym("aborted"),
			alSym("out-of-range"),
			alSym("unimplemented"),
			alSym("internal"),
			alSym("unavailable"),
			alSym("data-loss"),
			alSym("unauthenticated"),
		},
		name,
		0,
	)
}

// Decode frames, preserving the stream ID of a zero WINDOW_UPDATE for scoped validation.
func gsDecodeFrameImpl(buf string) h2.H2framedecoderes {
	if ((alLen(buf) >= 13) &&
		(alAt(buf, 0) == 0) &&
		(gc.rdU16(buf, 1) == 4) &&
		(alAt(buf, 3) == 8) &&
		((gc.rdU32(buf, 9) & 2147483647) == 0)) {
		return h2.h2frameok(
			h2.makeH2frame(8, alAt(buf, 4), (gc.rdU32(buf, 5) & 2147483647), alSub(buf, 9, 13)),
			alSub(buf, 13, alLen(buf)),
		)
	} else {
		return h2.acrH2DecodeFrame(buf, 16384)
	}
}

// Result of one O(N) cursor-based HTTP/2 frame read on a gRPC transport (zero per-read or per-frame O(N^2) copy).
type GsReadFrame interface {
	isGsReadFrame()
}

type GsRfOk struct {
	Frame h2.H2frame
	Buf string
	Off int64
}

func (GsRfOk) isGsReadFrame() {}

type GsRfErr struct {
	Code int64
	Detail string
}

func (GsRfErr) isGsReadFrame() {}

type GsRfEof struct{}

func (GsRfEof) isGsReadFrame() {}

// Gather transport chunks in O(N) until at least need bytes are collected, joining once; returns nil on EOF.
// local
// !caps: (!io !actors !try)
func gsGatherAtLeast(tr h2.H2transport, chunks []string, got int64, need int64) *string {
	if (got >= need) {
		if (alTail(chunks) == nil) {
			return alSliceHeadOpt(chunks)
		} else {
			return bytesConcat(reverse(chunks))
		}
	} else {
		chunk := gt.trRead(tr, 65536)
		if ((chunk == nil) || (alLen(chunk) == 0)) {
			return nil
		} else {
			return gsGatherAtLeast(tr, alCons(chunk, chunks), alWrap((got + alLen(chunk))), need)
		}
	}
}

// Read and validate one HTTP/2 frame from tr + buf[off..) in strictly O(wire) time, advancing off in place and
// compacting only when more bytes must be read from tr (preserving zero WINDOW_UPDATE stream IDs for scoped checks).
// !caps: (!io !actors !try)
func gsReadFrameStep(tr h2.H2transport, buf string, off int64) GsReadFrame {
	blen := alLen(buf)
	avail := alWrap((blen - off))
	if (avail < 9) {
		nb := gsGatherAtLeast(
			tr,
			func() any { if (avail == 0) { return nil }; return []any{func() any { if (off == 0) { return buf }; return alSub(buf, off, blen) }()} }(),
			avail,
			9,
		)
		if (nb == nil) {
			return GsRfEof{}
		} else {
			return gsReadFrameStep(tr, nb, 0)
		}
	} else {
		plen := hp.readU24Be(buf, off)
		ftype := alAt(buf, alWrap((off + 3)))
		flags := alAt(buf, alWrap((off + 4)))
		sid := hp.readU31Be(buf, alWrap((off + 5)))
		if (plen > 16384) {
			return GsRfErr{Code: 6, Detail: "frame length exceeds SETTINGS_MAX_FRAME_SIZE"}
		} else {
			need := alWrap((9 + plen))
			if (avail < need) {
				nb := gsGatherAtLeast(
					tr,
					[]any{func() any { if (off == 0) { return buf }; return alSub(buf, off, blen) }()},
					avail,
					need,
				)
				if (nb == nil) {
					return GsRfEof{}
				} else {
					return gsReadFrameStep(tr, nb, 0)
				}
			} else {
				pstart := alWrap((off + 9))
				next := alWrap((off + need))
				payload := func() any { if (plen == 0) { return "" }; return alSub(buf, pstart, next) }()
				nbuf := func() any { if (next == blen) { return "" }; return buf }()
				noff := func() any { if (next == blen) { return 0 }; return next }()
				frame := h2.makeH2frame(ftype, flags, sid, payload)
				if ((ftype == 8) && (plen == 4) && (hp.readU31Be(payload, 0) == 0)) {
					return GsRfOk{Frame: frame, Buf: nbuf, Off: noff}
				} else {
					__xar_t18_tmp807 := hp.validateH2Frame(frame)
					if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp807) {
						return GsRfOk{Frame: frame, Buf: nbuf, Off: noff}
					} else {
						verr := __xar_t18_tmp807
						return GsRfErr{Code: alHead(verr), Detail: alTail(verr)}
					}
				}
			}
		}
	}
}

// Write data from off in 256 KiB chunks, each under its own ms budget.
// !caps: (!io !actors !try)
func gsWriteLoopImpl(tr h2.H2transport, data string, off int64, ms int64) bool {
	if (off >= alLen(data)) {
		return true
	} else {
		end := gc.imin(alLen(data), alWrap((off + 262144)))
		return (alTruthy(gt.trWriteAll(tr, alSub(data, off, end), ms)) &&
			alTruthy(gsWriteLoopImpl(tr, data, end, ms)))
	}
}

// True for a TLS option value naming a supported key kind and cipher preference.
func tlsOptsOkImpl(key string, certDer string, topts map[AlSym]string) bool {
	kk := alMapGetOr(topts, alSym("key-kind"), "ed25519")
	cp := alMapGetOr(topts, alSym("cipher-pref"), "")
	return ((alLen(key) == 32) &&
		(alLen(certDer) > 0) &&
		(alEqual(kk, "ed25519") || alEqual(kk, "p256")) &&
		(alEqual(cp, "") || alEqual(cp, "aes128gcm") || alEqual(cp, "chacha20")))
}

// Handshake budget from 'timeout-ms option (1..9 digits) or dflt; -1 if malformed.
func gsHsMsImpl(topts map[AlSym]string, dflt int64) int64 {
	s := alMapGetOr(topts, alSym("timeout-ms"), "")
	if (!(alHas(topts, alSym("timeout-ms")))) {
		return dflt
	} else if ((alLen(s) == 0) || (alLen(s) > 9)) {
		return -1
	} else {
		return gc.parseDigits(s, 0, alLen(s), 0)
	}
}

// Outcome of a streaming or client-streaming call: status code, decoded grpc-message,
// received messages in order, initial response headers, and trailers.
type GrpcStreamResponse struct {
	Status int64
	Message string
	Messages []string
	Headers map[string]string
	Trailers map[string]string
}

func makeGrpcstreamresponse(status int64, message string, messages []string, headers map[string]string, trailers map[string]string) GrpcStreamResponse {
	return GrpcStreamResponse{Status: status, Message: message, Messages: messages, Headers: headers, Trailers: trailers}
}

// One item received incrementally from a server or client gRPC stream.
type GrpcRecvItem interface {
	isGrpcRecvItem()
}

type GrpcRecvMsg struct {
	Payload string
}

func (GrpcRecvMsg) isGrpcRecvItem() {}

type GrpcRecvEof struct{}

func (GrpcRecvEof) isGrpcRecvItem() {}

type GrpcRecvErr struct {
	Code int64
	Detail string
}

func (GrpcRecvErr) isGrpcRecvItem() {}

// Unfinished gRPC message. The prefix is at most four bytes; payload fragments are compacted in batches.
type GrpcInput struct {
	Prefix string
	Size int64
	Buffered int64
	Blocks []string
	Tail []string
	TailBytes int64
}

func makeGrpcinput(prefix string, size int64, buffered int64, blocks []string, tail []string, tailBytes int64) GrpcInput {
	return GrpcInput{Prefix: prefix, Size: size, Buffered: buffered, Blocks: blocks, Tail: tail, TailBytes: tailBytes}
}

// Result of feeding one DATA chunk into an incremental 5-byte gRPC frame decoder.
type GrpcFeedRes struct {
	Buf GrpcInput
	Msgs []string
	Err *struct{ Head int64; Tail string }
}

func makeGrpcfeedres(buf GrpcInput, msgs []string, err *struct{ Head int64; Tail string }) GrpcFeedRes {
	return GrpcFeedRes{Buf: buf, Msgs: msgs, Err: err}
}

// Sum of byte lengths across a list of decoded messages.
func grpcMsgsBytes(msgs []string, acc int64) int64 {
	if (msgs == nil) {
		return acc
	} else {
		return grpcMsgsBytes(alTail(msgs), alWrap((acc + alLen(alHead(msgs)))))
	}
}

// O(1) amortized two-list FIFO queue (front . rev-back) tracking message count and payload bytes.
type MsgQueue struct {
	Front []string
	Back []string
	Count int64
	Bytes int64
}

func makeMsgqueue(front []string, back []string, count int64, bytes int64) MsgQueue {
	return MsgQueue{Front: front, Back: back, Count: count, Bytes: bytes}
}

// Construct an empty MsgQueue.
func mqEmpty() MsgQueue {
	return makeMsgqueue(nil, nil, 0, 0)
}

// True when MsgQueue q holds no messages.
func mqEmptyP(q MsgQueue) bool {
	return (msgqueueCount(q) == 0)
}

// Push one message onto the back of q in O(1).
func mqPushOne(q MsgQueue, m string) MsgQueue {
	return makeMsgqueue(
		msgqueueFront(q),
		alCons(m, msgqueueBack(q)),
		alWrap((msgqueueCount(q) + 1)),
		alWrap((msgqueueBytes(q) + alLen(m))),
	)
}

// Push a list of newly decoded messages (in chronological order) onto q in O(k).
func mqPushList(q MsgQueue, ms []string) MsgQueue {
	if (ms == nil) {
		return q
	} else {
		return mqPushList(mqPushOne(q, alHead(ms)), alTail(ms))
	}
}

// Pop the oldest message from q in O(1) amortized time, returning (cons msg-or-nil updated-q).
func mqPop(q MsgQueue) struct{ Head *string; Tail MsgQueue } {
	fr := msgqueueFront(q)
	bk := msgqueueBack(q)
	if (!(fr == nil)) {
		m := alHead(fr)
		return struct{ Head *string; Tail MsgQueue }{Head: m, Tail: makeMsgqueue(
			alTail(fr),
			bk,
			alWrap((msgqueueCount(q) - 1)),
			alWrap((msgqueueBytes(q) - alLen(m))),
		)}
	} else if (!(bk == nil)) {
		rev := reverse(bk)
		m := alHead(rev)
		return struct{ Head *string; Tail MsgQueue }{Head: m, Tail: makeMsgqueue(
			alTail(rev),
			nil,
			alWrap((msgqueueCount(q) - 1)),
			alWrap((msgqueueBytes(q) - alLen(m))),
		)}
	} else {
		return struct{ Head *string; Tail MsgQueue }{Head: nil, Tail: q}
	}
}

// Peek at the oldest message in q (normalizing front if needed), returning (cons msg-or-nil normalized-q).
func mqPeek(q MsgQueue) struct{ Head *string; Tail MsgQueue } {
	fr := msgqueueFront(q)
	bk := msgqueueBack(q)
	if (!(fr == nil)) {
		return struct{ Head *string; Tail MsgQueue }{Head: alHead(fr), Tail: q}
	} else if (!(bk == nil)) {
		rev := reverse(bk)
		return struct{ Head *string; Tail MsgQueue }{Head: alHead(rev), Tail: makeMsgqueue(rev, nil, msgqueueCount(q), msgqueueBytes(q))}
	} else {
		return struct{ Head *string; Tail MsgQueue }{Head: nil, Tail: q}
	}
}

// Materialize all queued messages in FIFO order.
func mqToList(q MsgQueue) []string {
	return append(msgqueueFront(q), reverse(msgqueueBack(q)))
}

// Backpressure byte accounting for complete queued messages: payload bytes + 64 bytes per message overhead.
func mqPressureBytes(q MsgQueue) int64 {
	return alWrap((msgqueueBytes(q) + alWrap((msgqueueCount(q) * 64))))
}

// Hard per-stream queued complete-message count cap above which WINDOW_UPDATE credit is withheld.
func mqMaxQueuedMsgs() int64 {
	return 4096
}

// Per-connection buffered request-body byte cap across all open server streams (16 MiB, matching acr_h2).
func grpcMaxConnBuf() int64 {
	return 16777216
}

// Total unread request bytes held in a streaming input buffer and its decoded message queue (including 64 B/msg overhead).
func grpcInBuffered(buf GrpcInput, mq MsgQueue) int64 {
	return alWrap((alWrap((alLen(grpcinputPrefix(buf)) + grpcinputBuffered(buf))) + alWrap((msgqueueBytes(mq) + alWrap((msgqueueCount(mq) * 64))))))
}

// Subtract released bytes from a connection buffer counter, clamping at zero.
func grpcBufSub(cur int64, delta int64) int64 {
	n := alWrap((cur - delta))
	if (n > 0) {
		return n
	} else {
		return 0
	}
}

// Start at a message boundary with no retained bytes.
func grpcInputEmpty() GrpcInput {
	return makeGrpcinput("", -1, 0, nil, nil, 0)
}

// True for an unfinished prefix or payload (including a parsed prefix with no payload yet).
func grpcInputPendingP(in GrpcInput) bool {
	return ((grpcinputSize(in) >= 0) || (alLen(grpcinputPrefix(in)) > 0))
}

// Keep small fragments until 4 KiB is available, then compact once. Each stored block is at least
// 4 KiB and each unmerged fragment is nonempty, bounding list overhead even on one-byte DATA.
// local
func inputPush(in GrpcInput, piece string) GrpcInput {
	tail := grpcinputTail(in)
	blocks := grpcinputBlocks(in)
	pending := alWrap((grpcinputTailBytes(in) + alLen(piece)))
	total := alWrap((grpcinputBuffered(in) + alLen(piece)))
	size := grpcinputSize(in)
	if (pending < 4096) {
		return makeGrpcinput("", size, total, blocks, alCons(piece, tail), pending)
	} else {
		block := func() any { if (tail == nil) { return piece }; return bytesConcat(reverse(alCons(piece, tail))) }()
		return makeGrpcinput("", size, total, alCons(block, blocks), nil, 0)
	}
}

// Flatten an entire payload once. Unfragmented messages need only the final slice.
// local
func inputFinish(in GrpcInput, last string) string {
	blocks := grpcinputBlocks(in)
	tail := grpcinputTail(in)
	if ((blocks == nil) && (tail == nil)) {
		return last
	} else {
		return bytesConcat(append(reverse(blocks), reverse(alCons(last, tail))))
	}
}

// Parse each five-byte prefix once and walk new DATA by offset, retaining only unfinished payload segments.
// local
func feedLoop(in GrpcInput, chunk string, off int64, maxRecv int64, acc []string) GrpcFeedRes {
	size := grpcinputSize(in)
	avail := alWrap((alLen(chunk) - off))
	if (avail == 0) {
		return makeGrpcfeedres(in, reverse(acc), nil)
	} else if (size < 0) {
		prefix := grpcinputPrefix(in)
		need := alWrap((5 - alLen(prefix)))
		if (avail < need) {
			return makeGrpcfeedres(
				makeGrpcinput(alCat(prefix, alSub(chunk, off, alLen(chunk))), -1, 0, nil, nil, 0),
				reverse(acc),
				nil,
			)
		} else {
			end := alWrap((off + need))
			buf := func() any { if (need == 5) { return chunk }; return alCat(prefix, alSub(chunk, off, end)) }()
			start := func() any { if (need == 5) { return off }; return 0 }()
			mlen := gc.rdU32(buf, alWrap((start + 1)))
			if (!(alAt(buf, start) == 0)) {
				return makeGrpcfeedres(
					grpcInputEmpty(),
					reverse(acc),
					alCons(13, "compressed message without grpc-encoding"),
				)
			} else if (mlen > maxRecv) {
				return makeGrpcfeedres(
					grpcInputEmpty(),
					reverse(acc),
					alCons(8, "message exceeds max receive message size"),
				)
			} else if (mlen == 0) {
				return feedLoop(grpcInputEmpty(), chunk, end, maxRecv, alCons("", acc))
			} else {
				return feedLoop(makeGrpcinput("", mlen, 0, nil, nil, 0), chunk, end, maxRecv, acc)
			}
		}
	} else {
		need := alWrap((size - grpcinputBuffered(in)))
		if (avail < need) {
			return makeGrpcfeedres(inputPush(in, alSub(chunk, off, alLen(chunk))), reverse(acc), nil)
		} else {
			end := alWrap((off + need))
			return feedLoop(
				grpcInputEmpty(),
				chunk,
				end,
				maxRecv,
				alCons(inputFinish(in, alSub(chunk, off, end)), acc),
			)
		}
	}
}

// Decode all complete messages and reject an unfinished prefix or payload on END_STREAM.
func grpcFeedFrames(buf GrpcInput, chunk string, maxRecv int64, es bool) GrpcFeedRes {
	r := feedLoop(buf, chunk, 0, maxRecv, nil)
	if ((grpcfeedresErr(r) == nil) && alTruthy(es) && alTruthy(grpcInputPendingP(grpcfeedresBuf(r)))) {
		return makeGrpcfeedres(
			grpcInputEmpty(),
			grpcfeedresMsgs(r),
			alCons(13, "truncated grpc message frame"),
		)
	} else {
		return r
	}
}

// Consume an h2 TLS state through the one-shot handoff. On ALPN mismatch, close only if still live.
// !caps: (!io !actors !try)
func grpcH2TlsTransport(conn tls.Tlsconnection) *h2.H2transport {
	if alEqual(tls.acrTlsAlpn(conn), "h2") {
		sp := gt.tlsSplit(conn)
		if (sp == nil) {
			return nil
		} else {
			return alHead(sp)
		}
	} else {
		tls.acrTlsClose(conn)
		return nil
	}
}

// Build a GrpcTlsLink from a handshaken connection, failing closed unless negotiated ALPN is "h2".
// !caps: (!io !actors !try)
func grpcTlsLink(conn *tls.Tlsconnection) *GrpcTlsLink {
	if (conn == nil) {
		return nil
	} else if (!(alEqual(tls.acrTlsAlpn(conn), "h2"))) {
		tls.acrTlsClose(conn)
		return nil
	} else {
		sp := gt.tlsSplit(conn)
		if (sp == nil) {
			return nil
		} else {
			return makeGrpctlslink(
				alHead(sp),
				alTail(sp),
				tls.acrTlsCipher(conn),
				tls.acrTlsAlpn(conn),
				tls.acrTlsPeerCert(conn),
			)
		}
	}
}

// Accept one TLS 1.3 connection on listener lfd with ALPN forced to "h2".
// !caps: (!io !fs-ro !actors !try)
func grpcH2StartTls(lfd int64, certDer string, key string, opts map[AlSym]string) *GrpcTlsLink {
	return grpcTlsLink(tls.acrTlsAcceptOpts(lfd, certDer, key, alPut(opts, alSym("alpn"), "h2")))
}

// Connect TLS 1.3 to host:port offering only ALPN "h2"; nil unless "h2" was negotiated.
// !caps: (!io !fs-ro !actors !try)
func grpcH2ConnectTls(host string, port int64, sni string, opts map[AlSym]string) *GrpcTlsLink {
	return grpcTlsLink(tls.acrTlsConnectOpts(host, port, sni, alPut(opts, alSym("alpn"), "h2")))
}

// Ask a TLS link's writer to send a KeyUpdate (request-peer also asks the peer to rotate its keys).
// !caps: !actors
func grpcH2TlsRekey(ctl AlPid[gt.Grpctlsctl], requestPeer bool) bool {
	send(ctl, gt.grpctlskeyupdate(requestPeer))
	return true
}

// Build a failed GrpcStreamResponse for paths with neither messages nor metadata.
// local
func streamErr(code int64, detail string) GrpcStreamResponse {
	return makeGrpcstreamresponse(code, detail, nil, map[any]any{}, map[any]any{})
}

// True when any decoded frame sets the compressed flag.
// local
func framesCompressed(fs []pb.Grpcframe) bool {
	if (fs == nil) {
		return nil
	} else if alTruthy(pb.grpcframeCompressed(alHead(fs))) {
		return true
	} else {
		return framesCompressed(alTail(fs))
	}
}

// Payloads of decoded frames in order.
// local
func framePayloads(fs []pb.Grpcframe, acc []string) []string {
	if (fs == nil) {
		return reverse(acc)
	} else {
		return framePayloads(alTail(fs), alCons(pb.grpcframePayload(alHead(fs)), acc))
	}
}

// Interpret gRPC status and message framing from an H2Result.
// local
func interpretH2(res h2.H2result) GrpcStreamResponse {
	_ = res
	if false {
		headers := gc.mdDecode(hdrs)
		trailers := gc.mdDecode(trl)
		src := func() any { if ((alLen(trl) == 0) && (alLen(body) == 0)) { return hdrs }; return trl }()
		code := gc.parseStatus(alMapGetOr(src, "grpc-status", ""))
		msg := gc.grpcPctDecode(alMapGetOr(src, "grpc-message", ""))
		if ((!(status == 200)) && ((code < 0) || (code == 0))) {
			return makeGrpcstreamresponse(
				gc.grpcHttpStatusToCode(status),
				alCat("HTTP status ", alStr(status)),
				nil,
				headers,
				trailers,
			)
		} else if ((!(alTruthy(gc.grpcContentTypeP(alMapGetOr(hdrs, "content-type", ""))))) &&
			((code < 0) || (code == 0))) {
			return makeGrpcstreamresponse(2, "invalid response content-type", nil, headers, trailers)
		} else if (code < 0) {
			return makeGrpcstreamresponse(13, "missing or malformed grpc-status", nil, headers, trailers)
		} else {
			_ = pb.grpcDecodeStream(body)
			if false {
				return makeGrpcstreamresponse(13, alCat("malformed grpc response frame: ", e), nil, headers, trailers)
			}
			if false {
				if alTruthy(framesCompressed(frames)) {
					return makeGrpcstreamresponse(13, "compressed message without grpc-encoding", nil, headers, trailers)
				} else {
					return makeGrpcstreamresponse(code, msg, framePayloads(frames, nil), headers, trailers)
				}
			}
			panic("non-exhaustive")
		}
	}
	if false {
		return streamErr(
			func() any {
				if (code == 8) {
					return 1
				} else if (code == 7) {
					return 14
				} else {
					return 13
				}
			}(),
			alCat("stream reset (HTTP/2 error ", alStr(code), ")"),
		)
	}
	if false {
		return streamErr(14, alCat("connection GOAWAY (HTTP/2 error ", alStr(code), ")"))
	}
	if false {
		if alEqual(detail, "request timeout") {
			return streamErr(4, "deadline exceeded")
		} else {
			return streamErr(14, detail)
		}
	}
	panic("non-exhaustive")
}

// One-shot replies isolate late admission, completion and reset messages from the next call.
type GrpcCallReply interface {
	isGrpcCallReply()
}

type GrpcCallDone struct {
	From AlPid[GrpcCallReply]
	Res h2.H2result
}

func (GrpcCallDone) isGrpcCallReply() {}

// Perform one H2 request bounded by monotonic deadline until, cancelling on timeout.
// local
// !caps: (!io !actors)
func callH2(client h2.H2client, path string, body string, md map[string]string, timeoutP bool, until int64) h2.H2result {
	left := gc.msUntil(until, net.acrMonotonicNs())
	if (left == 0) {
		return h2.h2err("request timeout")
	} else {
		handle := h2.acrH2RequestAsyncWithin(
			client,
			"POST",
			path,
			gc.callHeaders(md, func() any { if alTruthy(timeoutP) { return left }; return 0 }()),
			body,
			left,
		)
		remaining := gc.msUntil(until, net.acrMonotonicNs())
		r := func() any { if (remaining == 0) { return h2.h2err("request timeout") }; return h2.acrH2Await(handle, remaining) }()
		sid := h2.h2streamhandleStreamId(handle)
		{
			_ = r
			if false {
				if (alEqual(detail, "request timeout") && (sid >= 0)) {
					h2.acrH2CancelStream(client, sid)
				}
			} else {
				_ = nil
			}
		}
		return r
	}
}

// Consume the down notice of a proxy that is exiting so no monitor message outlives the call.
// local
// !caps: !actors
func callReap(proxy AlPid[GrpcCallReply]) bool {
	__xar_msg := alRecvTimeout(2000) // recv-match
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
			if alEqual(p, proxy) {
				return true
			}
		}
		panic("non-exhaustive")
	}
}

// After the caller's deadline, collect the proxy's final reply or normal exit.
// local
// !caps: !actors
func callWindDown(proxy AlPid[GrpcCallReply]) h2.H2result {
	__xar_msg := alRecvTimeout(2000) // recv-match
	if __xar_msg == nil {
		return h2.h2err("request timeout")
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(GrpcCallDone); ok {
			from := __xar_v.From
			_ = from
			r := __xar_v.Res
			_ = r
			if alEqual(from, proxy) {
				callReap(proxy)
				return r
			}
		}
		if (alIsPair(__xar_m) &&
			(alHead(__xar_m) == alSym("down")) &&
			(alIsPair(alTail(__xar_m)) &&
				(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
			p := alHead(alTail(__xar_m))
			_ = p
			if alEqual(p, proxy) {
				return h2.h2err("request timeout")
			}
		}
		panic("non-exhaustive")
	}
}

// Wait for the proxy's reply until the deadline, consuming its down notice on every path.
// local
// !caps: (!io !actors)
func callAwait(proxy AlPid[GrpcCallReply], until int64) h2.H2result {
	__xar_msg := alRecvTimeout(gc.msUntil(until, net.acrMonotonicNs())) // recv-match
	if __xar_msg == nil {
		return callWindDown(proxy)
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(GrpcCallDone); ok {
			from := __xar_v.From
			_ = from
			r := __xar_v.Res
			_ = r
			if alEqual(from, proxy) {
				callReap(proxy)
				return r
			}
		}
		if (alIsPair(__xar_m) &&
			(alHead(__xar_m) == alSym("down")) &&
			(alIsPair(alTail(__xar_m)) &&
				(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
			p := alHead(alTail(__xar_m))
			_ = p
			reason := alHead(alTail(alTail(__xar_m)))
			_ = reason
			if alEqual(p, proxy) {
				if alEq(reason, alSym("normal")) {
					return h2.h2err("request timeout")
				} else {
					return h2.h2err("request proxy failed")
				}
			}
		}
		panic("non-exhaustive")
	}
}

// Proxy body of one unary/server-stream call, spawned with plain arguments.
// local
// !caps: (!io !actors)
func callProxy(me AlPid[GrpcCallReply], client h2.H2client, path string, body string, md map[string]string, timeoutP bool, until int64) AlSym {
	r := callH2(client, path, body, md, timeoutP, until)
	if (gc.msUntil(until, net.acrMonotonicNs()) > 0) {
		send(me, GrpcCallDone{From: self(), Res: r})
	}
	return alSym("done")
}

// Execute a raw gRPC call over an H2Client under one deadline in a monitored proxy actor.
// !caps: (!io !actors)
func grpcCallRawImpl(client h2.H2client, path string, body string, md map[string]string, timeoutMs int64) GrpcStreamResponse {
	if (!alTruthy(gc.grpcPathOk(path))) {
		return streamErr(3, "invalid grpc request path")
	} else {
		wait := func() any { if (timeoutMs > 0) { return gc.imin(timeoutMs, 86400000) }; return 3600000 }()
		until := alWrap((net.acrMonotonicNs() + alWrap((wait * 1000000))))
		var me AlPid[GrpcCallReply] = self()
		var proxy AlPid[GrpcCallReply] = spawn(callProxy, []any{me, client, path, body, md, (timeoutMs > 0), until})
		monitor(proxy)
		return interpretH2(callAwait(proxy, until))
	}
}

// Connect a cleartext h2c unary/server-streaming gRPC client to host:port; nil on failure.
// !caps: (!io !actors)
func grpcConnectImpl(host string, port int64) *GrpcClient {
	fd := net.acrTcpConnectOpt(host, port, 10000)
	if (fd == nil) {
		return nil
	} else {
		tr := h2.h2tcptransport(fd)
		auth := alCat(host, ":", alStr(port))
		c := h2.acrH2ConnectTransportOpts(tr, auth, "http", 16777221)
		if (c == nil) {
			return nil
		} else {
			return makeGrpcclient(c, tr, nil, auth, 0, "", "")
		}
	}
}

// Connect a TLS 1.3 ALPN h2 unary/server-streaming gRPC client; nil on failure or ALPN mismatch.
// !caps: (!io !fs-ro !actors !try)
func grpcConnectTlsImpl(host string, port int64, sni string, opts map[AlSym]string) *GrpcClient {
	link := grpcH2ConnectTls(host, port, sni, opts)
	if (link == nil) {
		return nil
	} else {
		tr := grpctlslinkTransport(link)
		auth := alCat(func() any { if (alLen(sni) > 0) { return sni }; return host }(), ":", alStr(port))
		c := h2.acrH2ConnectTransportOpts(tr, auth, "https", 16777221)
		if (c == nil) {
			return nil
		} else {
			return makeGrpcclient(
				c,
				tr,
				grpctlslinkCtl(link),
				auth,
				grpctlslinkCipher(link),
				grpctlslinkAlpn(link),
				grpctlslinkPeerCert(link),
			)
		}
	}
}

// Perform a server-streaming call returning every response message.
// !caps: (!io !actors)
func grpcCallStreamImpl(c GrpcClient, service string, method string, req string, md map[string]string, timeoutMs int64) GrpcStreamResponse {
	_ = pb.grpcEncodeFrame(nil, req)
	if false {
		return streamErr(8, e)
	}
	if false {
		return grpcCallRawImpl(grpcclientH2(c), alCat("/", service, "/", method), wire, md, timeoutMs)
	}
	panic("non-exhaustive")
}

// Perform a unary call: a successful response must carry exactly one message.
// !caps: (!io !actors)
func grpcCallImpl(c GrpcClient, service string, method string, req string, md map[string]string, timeoutMs int64) GrpcResponse {
	r := grpcCallStreamImpl(c, service, method, req, md, timeoutMs)
	msgs := grpcstreamresponseMessages(r)
	hs := grpcstreamresponseHeaders(r)
	ts := grpcstreamresponseTrailers(r)
	if (!(grpcstreamresponseStatus(r) == 0)) {
		return makeGrpcresponse(grpcstreamresponseStatus(r), grpcstreamresponseMessage(r), "", hs, ts)
	} else if (!(alLen(msgs) == 1)) {
		return makeGrpcresponse(
			13,
			alCat("unary response must carry exactly one message, got ", alStr(alLen(msgs))),
			"",
			hs,
			ts,
		)
	} else {
		return makeGrpcresponse(0, grpcstreamresponseMessage(r), alHead(msgs), hs, ts)
	}
}

// Rotate a GrpcClient's TLS sending keys; nil on h2c.
// !caps: !actors
func grpcRekeyImpl(c GrpcClient, requestPeer bool) bool {
	ctl := grpcclientCtl(c)
	if (ctl == nil) {
		return nil
	} else {
		return grpcH2TlsRekey(ctl, requestPeer)
	}
}

// Close a GrpcClient and confirm transport closure within 5 s.
// !caps: (!io !actors)
func grpcCloseImpl(c GrpcClient) bool {
	__xar_m := grpcclientTransport(c)
	if false {
		return h2.acrH2Close(grpcclientH2(c))
	}
	if false {
		until := gt.tlsUntil(5000)
		monitor(writer)
		ok := h2.acrH2Close(grpcclientH2(c))
		__xar_msg := alRecvTimeout(gt.tlsLeft(until)) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m_2 := alAt(__xar_msg, 1)
			if (alIsPair(__xar_m_2) &&
				(alHead(__xar_m_2) == alSym("down")) &&
				(alIsPair(alTail(__xar_m_2)) &&
					(alIsPair(alTail(alTail(__xar_m_2))) && (alTail(alTail(alTail(__xar_m_2))) == nil)))) {
				p := alHead(alTail(__xar_m_2))
				_ = p
				reason := alHead(alTail(alTail(__xar_m_2)))
				_ = reason
				if alEqual(p, writer) {
					return (alTruthy(ok) && alEq(reason, alSym("normal")))
				}
			}
			panic("non-exhaustive")
		}
	}
	panic("non-exhaustive")
}

// Replies sent from the streaming client coordinator back to caller actors.
type GcReply interface {
	isGcReply()
}

type GcOpenRes struct {
	Tok int64
	Sid int64
}

func (GcOpenRes) isGcReply() {}

type GcBoolRes struct {
	Tok int64
	Ok bool
}

func (GcBoolRes) isGcReply() {}

type GcRecvRes struct {
	Tok int64
	Item GrpcRecvItem
}

func (GcRecvRes) isGcReply() {}

type GcFinishRes struct {
	Tok int64
	Resp GrpcStreamResponse
}

func (GcFinishRes) isGcReply() {}

// Reader flow-control acknowledgement so the client frame reader delivers one frame at a time.
type GcReadAck interface {
	isGcReadAck()
}

type GcReadNext struct{}

func (GcReadNext) isGcReadAck() {}

// Commands accepted by the streaming client connection coordinator actor.
type GcMsg interface {
	isGcMsg()
}

type GcInFrame struct {
	Frame h2.H2frame
}

func (GcInFrame) isGcMsg() {}

type GcInEnd struct {
	Code int64
	Detail string
}

func (GcInEnd) isGcMsg() {}

type GcOpen struct {
	Path string
	Md map[string]string
	TimeoutMs int64
	ReplyTo AlPid[GcReply]
	Tok int64
}

func (GcOpen) isGcMsg() {}

type GcSend struct {
	Sid int64
	Payload string
	ReplyTo AlPid[GcReply]
	Tok int64
}

func (GcSend) isGcMsg() {}

type GcSendCancel struct {
	Sid int64
	Tok int64
}

func (GcSendCancel) isGcMsg() {}

type GcCloseSend struct {
	Sid int64
	ReplyTo AlPid[GcReply]
	Tok int64
}

func (GcCloseSend) isGcMsg() {}

type GcCloseSendCancel struct {
	Sid int64
	Tok int64
}

func (GcCloseSendCancel) isGcMsg() {}

type GcRecv struct {
	Sid int64
	ReplyTo AlPid[GcReply]
	Tok int64
}

func (GcRecv) isGcMsg() {}

type GcRecvCancel struct {
	Sid int64
	Tok int64
}

func (GcRecvCancel) isGcMsg() {}

type GcCancel struct {
	Sid int64
}

func (GcCancel) isGcMsg() {}

type GcFinish struct {
	Sid int64
	ReplyTo AlPid[GcReply]
	Tok int64
}

func (GcFinish) isGcMsg() {}

type GcClose struct {
	ReplyTo AlPid[GcReply]
	Tok int64
}

func (GcClose) isGcMsg() {}

// Multiplexed streaming gRPC client connection handle (supports concurrent bidi & client streams).
type GrpcStreamConn struct {
	Coord AlPid[GcMsg]
	Transport h2.H2transport
	Ctl *AlPid[gt.Grpctlsctl]
	Authority string
	Cipher int64
	Alpn string
	PeerCert string
}

func makeGrpcstreamconn(coord AlPid[GcMsg], transport h2.H2transport, ctl *AlPid[gt.Grpctlsctl], authority string, cipher int64, alpn string, peerCert string) GrpcStreamConn {
	return GrpcStreamConn{Coord: coord, Transport: transport, Ctl: ctl, Authority: authority, Cipher: cipher, Alpn: alpn, PeerCert: peerCert}
}

// Handle to one open client-streaming or bidirectional gRPC stream on a GrpcStreamConn.
type GrpcClientStream struct {
	Coord AlPid[GcMsg]
	Sid int64
	Deadline int64
}

func makeGrpcclientstream(coord AlPid[GcMsg], sid int64, deadline int64) GrpcClientStream {
	return GrpcClientStream{Coord: coord, Sid: sid, Deadline: deadline}
}

// Per-stream state tracked inside the streaming client connection coordinator.
type GcStream struct {
	SendWin int64
	Out MsgQueue
	OutOff int64
	OutBytes int64
	LocalClosing bool
	LocalClosed bool
	RecvWin int64
	Unacked int64
	HeadersDone bool
	HttpStatus int64
	Interim int64
	Clen int64
	RecvBytes int64
	Headers map[string]string
	Trailers map[string]string
	InBuf GrpcInput
	InMsgs MsgQueue
	Done bool
	Status int64
	Message string
	Deadline int64
	SendWaiter *struct{ Head AlPid[GcReply]; Tail int64 }
	CloseWaiter *struct{ Head AlPid[GcReply]; Tail int64 }
	RecvWaiter *struct{ Head AlPid[GcReply]; Tail int64 }
	FinishWaiter *struct{ Head AlPid[GcReply]; Tail int64 }
}

func makeGcstream(sendWin int64, out MsgQueue, outOff int64, outBytes int64, localClosing bool, localClosed bool, recvWin int64, unacked int64, headersDone bool, httpStatus int64, interim int64, clen int64, recvBytes int64, headers map[string]string, trailers map[string]string, inBuf GrpcInput, inMsgs MsgQueue, done bool, status int64, message string, deadline int64, sendWaiter *struct{ Head AlPid[GcReply]; Tail int64 }, closeWaiter *struct{ Head AlPid[GcReply]; Tail int64 }, recvWaiter *struct{ Head AlPid[GcReply]; Tail int64 }, finishWaiter *struct{ Head AlPid[GcReply]; Tail int64 }) GcStream {
	return GcStream{SendWin: sendWin, Out: out, OutOff: outOff, OutBytes: outBytes, LocalClosing: localClosing, LocalClosed: localClosed, RecvWin: recvWin, Unacked: unacked, HeadersDone: headersDone, HttpStatus: httpStatus, Interim: interim, Clen: clen, RecvBytes: recvBytes, Headers: headers, Trailers: trailers, InBuf: inBuf, InMsgs: inMsgs, Done: done, Status: status, Message: message, Deadline: deadline, SendWaiter: sendWaiter, CloseWaiter: closeWaiter, RecvWaiter: recvWaiter, FinishWaiter: finishWaiter}
}

// Complete state of a streaming client connection coordinator.
type GcConn struct {
	Tr h2.H2transport
	Scheme string
	Authority string
	Dec h2.Hpackctx
	Enc h2.Hpackctx
	Streams map[int64]GcStream
	NextSid int64
	ContSid int64
	ContChunks []string
	ContEs bool
	ConnRecvWin int64
	ConnUnacked int64
	ConnSendWin int64
	PeerInitWin int64
	PeerMaxFrame int64
	PeerMaxStreams int64
	GoawayIn bool
	GotSettings bool
	CtlRecv int64
	MaxRecv int64
	MaxSend int64
	Wbuf []string
}

func makeGcconn(tr h2.H2transport, scheme string, authority string, dec h2.Hpackctx, enc h2.Hpackctx, streams map[int64]GcStream, nextSid int64, contSid int64, contChunks []string, contEs bool, connRecvWin int64, connUnacked int64, connSendWin int64, peerInitWin int64, peerMaxFrame int64, peerMaxStreams int64, goawayIn bool, gotSettings bool, ctlRecv int64, maxRecv int64, maxSend int64, wbuf []string) GcConn {
	return GcConn{Tr: tr, Scheme: scheme, Authority: authority, Dec: dec, Enc: enc, Streams: streams, NextSid: nextSid, ContSid: contSid, ContChunks: contChunks, ContEs: contEs, ConnRecvWin: connRecvWin, ConnUnacked: connUnacked, ConnSendWin: connSendWin, PeerInitWin: peerInitWin, PeerMaxFrame: peerMaxFrame, PeerMaxStreams: peerMaxStreams, GoawayIn: goawayIn, GotSettings: gotSettings, CtlRecv: ctlRecv, MaxRecv: maxRecv, MaxSend: maxSend, Wbuf: wbuf}
}

// Result of one outbound DATA drain pass on the streaming client.
type GcPass struct {
	St GcConn
	Progressed bool
}

func makeGcpass(st GcConn, progressed bool) GcPass {
	return GcPass{St: st, Progressed: progressed}
}

// Per-stream initial receive window advertised by the streaming client (1 MiB).
// local
func gcStreamWin() int64 {
	return 1048576
}

// Connection receive window advertised by the streaming client (16 MiB).
// local
func gcConnWin() int64 {
	return 16777216
}

// Queued outbound bytes per stream above which grpc-client-send blocks for backpressure.
// local
func gcSendBound() int64 {
	return 1048576
}

// Append wire bytes to the coordinator's outbound buffer.
// local
func gcPush(st GcConn, wire string) GcConn {
	return gcconnWithWbuf(st, alCons(wire, gcconnWbuf(st)))
}

// Store an updated per-stream record.
// local
func gcPut(st GcConn, sid int64, s GcStream) GcConn {
	return gcconnWithStreams(st, alPut(gcconnStreams(st), sid, s))
}

// HPACK-encode header pairs and queue HEADERS/CONTINUATION frames.
// local
func gcEmitHeaders(st GcConn, sid int64, pairs []struct{ Head string; Tail string }, es bool) GcConn {
	enc := h2.acrH2HpackEncode(gcconnEnc(st), pairs, true)
	return gcPush(
		gcconnWithEnc(st, alTail(enc)),
		gc.headerFrames(sid, alHead(enc), 0, gcconnPeerMaxFrame(st), es, true, nil),
	)
}

// Reply with a boolean result to an optional waiter.
// local
// !caps: (!actors !try)
func gcAckBool(w *struct{ Head AlPid[GcReply]; Tail int64 }, ok bool) bool {
	if (w == nil) {
		_ = nil
	} else {
		gt.grpcSend(alHead(w), GcBoolRes{Tok: alTail(w), Ok: ok})
	}
	return true
}

// Reply with a received item to an optional waiter.
// local
// !caps: (!actors !try)
func gcAckRecv(w *struct{ Head AlPid[GcReply]; Tail int64 }, item GrpcRecvItem) bool {
	if (w == nil) {
		_ = nil
	} else {
		gt.grpcSend(alHead(w), GcRecvRes{Tok: alTail(w), Item: item})
	}
	return true
}

// Reply with a final GrpcStreamResponse to an optional finish waiter.
// local
// !caps: (!actors !try)
func gcAckFinish(w *struct{ Head AlPid[GcReply]; Tail int64 }, resp GrpcStreamResponse) bool {
	if (w == nil) {
		_ = nil
	} else {
		gt.grpcSend(alHead(w), GcFinishRes{Tok: alTail(w), Resp: resp})
	}
	return true
}

// Convert a completed GcStream into its GrpcStreamResponse.
// local
func gcStreamResp(s GcStream) GrpcStreamResponse {
	return makeGrpcstreamresponse(
		gcstreamStatus(s),
		gcstreamMessage(s),
		mqToList(gcstreamInMsgs(s)),
		gcstreamHeaders(s),
		gcstreamTrailers(s),
	)
}

// Mark stream sid completed with status/message, waking pending send/close/recv/finish waiters.
// local
// !caps: (!actors !try)
func gcCompleteStream(st GcConn, sid int64, status int64, message string, trailers map[string]string) GcConn {
	ss := gcconnStreams(st)
	if ((!(alHas(ss, sid))) || alTruthy(gcstreamDone(alGet(ss, sid)))) {
		return st
	} else {
		s := alGet(ss, sid)
		s1 := gcstreamWithTrailers(
			gcstreamWithMessage(gcstreamWithStatus(gcstreamWithDone(s, true), status), message),
			trailers,
		)
		gcAckBool(gcstreamSendWaiter(s1), nil)
		gcAckBool(gcstreamCloseWaiter(s1), nil)
		rw := gcstreamRecvWaiter(s1)
		mq := gcstreamInMsgs(s1)
		s2 := func() any {
			if (rw == nil) {
				return s1
			} else if (!alTruthy(mqEmptyP(mq))) {
				pr := mqPop(mq)
				m := alHead(pr)
				if (!(m == nil)) {
					gcAckRecv(rw, GrpcRecvMsg{Payload: m})
				}
				return gcstreamWithRecvWaiter(gcstreamWithInMsgs(s1, alTail(pr)), nil)
			} else if (status == 0) {
				gcAckRecv(rw, GrpcRecvEof{})
				return gcstreamWithRecvWaiter(s1, nil)
			} else {
				gcAckRecv(rw, GrpcRecvErr{Code: status, Detail: message})
				return gcstreamWithRecvWaiter(s1, nil)
			}
		}()
		fw := gcstreamFinishWaiter(s2)
		s3 := gcstreamWithCloseWaiter(gcstreamWithSendWaiter(s2, nil), nil)
		if (!(fw == nil)) {
			gcAckFinish(fw, gcStreamResp(s3))
			return gcconnWithStreams(st, alDel(ss, sid))
		} else {
			return gcPut(st, sid, s3)
		}
	}
}

// Send one outbound DATA frame for stream s when windows permit.
// local
func gcSendOne(st GcConn, sid int64, s GcStream) GcPass {
	out := gcstreamOut(s)
	if (alTruthy(mqEmptyP(out)) || alTruthy(gcstreamDone(s)) || alTruthy(gcstreamLocalClosed(s))) {
		return makeGcpass(st, nil)
	} else {
		pk := mqPeek(out)
		head := alHead(pk)
		out0 := alTail(pk)
		off := gcstreamOutOff(s)
		rem := func() any { if (head == nil) { return 0 }; return alWrap((alLen(head) - off)) }()
		avail := gc.imin(
			gc.imin(gcconnConnSendWin(st), gcstreamSendWin(s)),
			gc.imin(gc.imin(gcconnPeerMaxFrame(st), 16384), rem),
		)
		if ((head == nil) || (avail <= 0)) {
			return makeGcpass(st, nil)
		} else {
			noff := alWrap((off + avail))
			done := (noff >= alLen(head))
			restOut := func() any { if alTruthy(done) { return alTail(mqPop(out0)) }; return out0 }()
			closeNow := alAnd(mqEmptyP(restOut), func() any { return gcstreamLocalClosing(s) })
			s1 := gcstreamWithLocalClosed(
				gcstreamWithOutBytes(
					gcstreamWithOutOff(
						gcstreamWithOut(gcstreamWithSendWin(s, alWrap((gcstreamSendWin(s) - avail))), restOut),
						func() any { if alTruthy(done) { return 0 }; return noff }(),
					),
					alWrap((gcstreamOutBytes(s) - avail)),
				),
				closeNow,
			)
			frame := h2.acrH2EncodeFrame(
				0,
				func() any { if alTruthy(closeNow) { return 1 }; return 0 }(),
				sid,
				alSub(head, off, noff),
			)
			st1 := gcPush(gcconnWithConnSendWin(st, alWrap((gcconnConnSendWin(st) - avail))), frame)
			return makeGcpass(gcPut(st1, sid, s1), true)
		}
	}
}

// Release send/close waiters on stream sid once buffered outbound bytes/count drop below bounds or finish.
// local
// !caps: (!actors !try)
func gcStreamTail(st GcConn, sid int64) GcConn {
	ss := gcconnStreams(st)
	if (!(alHas(ss, sid))) {
		return st
	} else {
		s := alGet(ss, sid)
		sw := gcstreamSendWaiter(s)
		out := gcstreamOut(s)
		underBound := ((mqPressureBytes(out) < gcSendBound()) && (msgqueueCount(out) < mqMaxQueuedMsgs()))
		s1 := func() any {
			if ((!(sw == nil)) && alTruthy(underBound)) {
				gcAckBool(sw, true)
				return gcstreamWithSendWaiter(s, nil)
			} else {
				return s
			}
		}()
		emitEs := alAnd(
			gcstreamLocalClosing(s1),
			func() any {
				return alAnd((!alTruthy(gcstreamLocalClosed(s1))), func() any { return mqEmptyP(gcstreamOut(s1)) })
			},
		)
		st1 := func() any { if alTruthy(emitEs) { return gcPush(st, h2.acrH2EncodeFrame(0, 1, sid, "")) }; return st }()
		s2 := func() any { if alTruthy(emitEs) { return gcstreamWithLocalClosed(s1, true) }; return s1 }()
		cw := gcstreamCloseWaiter(s2)
		s3 := func() any {
			if ((!(cw == nil)) && alTruthy(gcstreamLocalClosed(s2))) {
				gcAckBool(cw, true)
				return gcstreamWithCloseWaiter(s2, nil)
			} else {
				return s2
			}
		}()
		return gcPut(st1, sid, s3)
	}
}

// One round-robin pass draining outbound DATA across all streams.
// local
// !caps: (!actors !try)
func gcDrainPass(st GcConn, sids []int64, progressed bool) GcPass {
	if (sids == nil) {
		return makeGcpass(st, progressed)
	} else {
		sid := alHead(sids)
		ss := gcconnStreams(st)
		if (!(alHas(ss, sid))) {
			return gcDrainPass(st, alTail(sids), progressed)
		} else {
			r := gcSendOne(st, sid, alGet(ss, sid))
			st1 := gcStreamTail(gcpassSt(r), sid)
			return gcDrainPass(st1, alTail(sids), alOr(progressed, func() any { return gcpassProgressed(r) }))
		}
	}
}

// Drain outbound DATA until blocked by flow control or 1 MiB leaves the connection window.
// local
// !caps: (!actors !try)
func gcDrainFrom(st GcConn, win0 int64) GcConn {
	r := gcDrainPass(st, mapKeys(gcconnStreams(st)), nil)
	if (alTruthy(gcpassProgressed(r)) && (alWrap((win0 - gcconnConnSendWin(gcpassSt(r)))) < 1048576)) {
		return gcDrainFrom(gcpassSt(r), win0)
	} else {
		return gcpassSt(r)
	}
}

// Drain all sendable outbound DATA frames.
// local
// !caps: (!actors !try)
func gcDrain(st GcConn) GcConn {
	return gcDrainFrom(st, gcconnConnSendWin(st))
}

// Build ordered HTTP/2 request header pairs for opening a client gRPC stream.
// local
func gcReqPairs(scheme string, auth string, path string, md map[string]string, timeoutMs int64) []struct{ Head string; Tail string } {
	hdrs := gc.callHeaders(md, timeoutMs)
	ks := mapKeys(hdrs)
	return append(
		[]any{
			alCons(":method", "POST"),
			alCons(":scheme", scheme),
			alCons(":path", path),
			alCons(":authority", auth),
		},
		gcMapPairs(hdrs, ks, nil),
	)
}

// Convert a string map to a list of header pairs.
// local
func gcMapPairs(m map[string]string, ks []string, acc []struct{ Head string; Tail string }) []struct{ Head string; Tail string } {
	if (ks == nil) {
		return reverse(acc)
	} else {
		return gcMapPairs(m, alTail(ks), alCons(alCons(alHead(ks), m[alHead(ks)]), acc))
	}
}

// Count active (non-completed) streams on the connection.
// local
func gcActiveCount(ss map[int64]GcStream, ks []int64, acc int64) int64 {
	if (ks == nil) {
		return acc
	} else {
		return gcActiveCount(
			ss,
			alTail(ks),
			func() any { if alTruthy(gcstreamDone(ss[alHead(ks)])) { return acc }; return alWrap((acc + 1)) }(),
		)
	}
}

// Handle GcOpen: validate path and limits, assign odd stream ID, send HEADERS without END_STREAM.
// local
// !caps: (!io !actors !try)
func gcOnOpen(st GcConn, path string, md map[string]string, timeoutMs int64, replyTo AlPid[GcReply], tok int64) GcConn {
	sid := gcconnNextSid(st)
	if (alTruthy(gcconnGoawayIn(st)) ||
		(!alTruthy(gc.grpcPathOk(path))) ||
		(sid > 2147483647) ||
		(gcActiveCount(gcconnStreams(st), mapKeys(gcconnStreams(st)), 0) >= gcconnPeerMaxStreams(st))) {
		gt.grpcSend(replyTo, GcOpenRes{Tok: tok, Sid: -1})
		return st
	} else {
		deadline := func() any { if (timeoutMs > 0) { return alWrap((net.acrMonotonicNs() + alWrap((gc.imin(timeoutMs, 86400000) * 1000000)))) }; return 0 }()
		pairs := gcReqPairs(gcconnScheme(st), gcconnAuthority(st), path, md, timeoutMs)
		s := makeGcstream(
			gcconnPeerInitWin(st),
			mqEmpty(),
			0,
			0,
			nil,
			nil,
			gcStreamWin(),
			0,
			nil,
			0,
			0,
			-1,
			0,
			map[any]any{},
			map[any]any{},
			grpcInputEmpty(),
			mqEmpty(),
			nil,
			0,
			"",
			deadline,
			nil,
			nil,
			nil,
			nil,
		)
		st1 := gcEmitHeaders(gcPut(gcconnWithNextSid(st, alWrap((sid + 2))), sid, s), sid, pairs, nil)
		gt.grpcSend(replyTo, GcOpenRes{Tok: tok, Sid: sid})
		return st1
	}
}

// Handle GcSend: frame payload, enforce max-send, queue outbound DATA in O(1), and drain.
// local
// !caps: (!actors !try)
func gcOnSend(st GcConn, sid int64, payload string, replyTo AlPid[GcReply], tok int64) GcConn {
	ss := gcconnStreams(st)
	w := alCons(replyTo, tok)
	if ((!(alHas(ss, sid))) ||
		alTruthy(gcstreamDone(alGet(ss, sid))) ||
		alTruthy(gcstreamLocalClosing(alGet(ss, sid))) ||
		alTruthy(gcstreamLocalClosed(alGet(ss, sid))) ||
		(!(gcstreamSendWaiter(alGet(ss, sid)) == nil))) {
		gcAckBool(w, nil)
		return st
	} else if (alLen(payload) > gcconnMaxSend(st)) {
		gcAckBool(w, nil)
		return st
	} else {
		_ = pb.grpcEncodeFrame(nil, payload)
		if false {
			gcAckBool(w, nil)
			return st
		}
		if false {
			s := alGet(ss, sid)
			s1 := gcstreamWithSendWaiter(
				gcstreamWithOutBytes(
					gcstreamWithOut(s, mqPushOne(gcstreamOut(s), wire)),
					alWrap((gcstreamOutBytes(s) + alLen(wire))),
				),
				w,
			)
			return gcDrain(gcPut(st, sid, s1))
		}
		panic("non-exhaustive")
	}
}

// Handle GcCloseSend: mark stream half-closing and emit END_STREAM once queued DATA is flushed.
// local
// !caps: (!actors !try)
func gcOnCloseSend(st GcConn, sid int64, replyTo AlPid[GcReply], tok int64) GcConn {
	ss := gcconnStreams(st)
	w := alCons(replyTo, tok)
	if ((!(alHas(ss, sid))) || alTruthy(gcstreamDone(alGet(ss, sid)))) {
		gcAckBool(w, nil)
		return st
	} else if alTruthy(gcstreamLocalClosed(alGet(ss, sid))) {
		gcAckBool(w, true)
		return st
	} else {
		s := alGet(ss, sid)
		s1 := gcstreamWithCloseWaiter(gcstreamWithLocalClosing(s, true), w)
		return gcStreamTail(gcDrain(gcPut(st, sid, s1)), sid)
	}
}

// Credit stream receive window based solely on complete unconsumed queued messages (excluding the
// in-progress frame in in-buf so large single messages up to max-recv never deadlock), charging
// 64 B per-message overhead and enforcing mq-max-queued-msgs to prevent zero-length message DoS.
// local
func gcCreditStream(st GcConn, sid int64) GcConn {
	ss := gcconnStreams(st)
	if (!(alHas(ss, sid))) {
		return st
	} else {
		s := alGet(ss, sid)
		un := gcstreamUnacked(s)
		mq := gcstreamInMsgs(s)
		if ((!alTruthy(gcstreamDone(s))) &&
			(un >= alWrap(alDiv(gcStreamWin(), 4))) &&
			(mqPressureBytes(mq) < alWrap(alDiv(gcStreamWin(), 2))) &&
			(msgqueueCount(mq) < mqMaxQueuedMsgs())) {
			s1 := gcstreamWithUnacked(gcstreamWithRecvWin(s, alWrap((gcstreamRecvWin(s) + un))), 0)
			return gcPush(gcPut(st, sid, s1), h2.acrH2FrameWindowUpdate(sid, un))
		} else {
			return st
		}
	}
}

// Handle GcRecv: deliver next queued message in O(1), EOF/error if done, or park waiter until data arrives.
// local
// !caps: (!actors !try)
func gcOnRecv(st GcConn, sid int64, replyTo AlPid[GcReply], tok int64) GcConn {
	ss := gcconnStreams(st)
	w := alCons(replyTo, tok)
	if (!(alHas(ss, sid))) {
		gcAckRecv(w, GrpcRecvErr{Code: 1, Detail: "stream closed"})
		return st
	} else {
		s := alGet(ss, sid)
		mq := gcstreamInMsgs(s)
		if (!alTruthy(mqEmptyP(mq))) {
			pr := mqPop(mq)
			m := alHead(pr)
			if (!(m == nil)) {
				gcAckRecv(w, GrpcRecvMsg{Payload: m})
			}
			return gcCreditStream(gcPut(st, sid, gcstreamWithInMsgs(s, alTail(pr))), sid)
		} else if alTruthy(gcstreamDone(s)) {
			if (gcstreamStatus(s) == 0) {
				gcAckRecv(w, GrpcRecvEof{})
			} else {
				gcAckRecv(w, GrpcRecvErr{Code: gcstreamStatus(s), Detail: gcstreamMessage(s)})
			}
			return st
		} else {
			if (!(gcstreamRecvWaiter(s) == nil)) {
				gcAckRecv(gcstreamRecvWaiter(s), GrpcRecvErr{Code: 1, Detail: "superseded recv"})
			}
			return gcPut(st, sid, gcstreamWithRecvWaiter(s, w))
		}
	}
}

// Retract a timed-out recv waiter without cancelling the stream.
// local
func gcOnRecvCancel(st GcConn, sid int64, tok int64) GcConn {
	ss := gcconnStreams(st)
	if (!(alHas(ss, sid))) {
		return st
	} else {
		s := alGet(ss, sid)
		rw := gcstreamRecvWaiter(s)
		if ((!(rw == nil)) && (alTail(rw) == tok)) {
			return gcPut(st, sid, gcstreamWithRecvWaiter(s, nil))
		} else {
			return st
		}
	}
}

// Retract a timed-out send waiter so subsequent sends are not wedged.
// local
func gcOnSendCancel(st GcConn, sid int64, tok int64) GcConn {
	ss := gcconnStreams(st)
	if (!(alHas(ss, sid))) {
		return st
	} else {
		s := alGet(ss, sid)
		sw := gcstreamSendWaiter(s)
		if ((!(sw == nil)) && (alTail(sw) == tok)) {
			return gcPut(st, sid, gcstreamWithSendWaiter(s, nil))
		} else {
			return st
		}
	}
}

// Retract a timed-out close-send waiter without wedging the stream.
// local
func gcOnCloseSendCancel(st GcConn, sid int64, tok int64) GcConn {
	ss := gcconnStreams(st)
	if (!(alHas(ss, sid))) {
		return st
	} else {
		s := alGet(ss, sid)
		cw := gcstreamCloseWaiter(s)
		if ((!(cw == nil)) && (alTail(cw) == tok)) {
			return gcPut(st, sid, gcstreamWithCloseWaiter(s, nil))
		} else {
			return st
		}
	}
}

// Handle GcCancel: send RST_STREAM(CANCEL) if still active and delete stream state immediately.
// local
// !caps: (!actors !try)
func gcOnCancel(st GcConn, sid int64) GcConn {
	ss := gcconnStreams(st)
	if (!(alHas(ss, sid))) {
		return st
	} else {
		s := alGet(ss, sid)
		st1 := func() any { if alTruthy(gcstreamDone(s)) { return st }; return gcPush(st, h2.acrH2FrameRstStream(sid, 8)) }()
		gcAckBool(gcstreamSendWaiter(s), nil)
		gcAckBool(gcstreamCloseWaiter(s), nil)
		gcAckRecv(gcstreamRecvWaiter(s), GrpcRecvErr{Code: 1, Detail: "cancelled"})
		gcAckFinish(gcstreamFinishWaiter(s), streamErr(1, "cancelled"))
		return gcconnWithStreams(st1, alDel(gcconnStreams(st1), sid))
	}
}

// Handle GcFinish: return final status/trailers/remaining-messages immediately if done, else wait.
// local
// !caps: (!actors !try)
func gcOnFinish(st GcConn, sid int64, replyTo AlPid[GcReply], tok int64) GcConn {
	ss := gcconnStreams(st)
	w := alCons(replyTo, tok)
	if (!(alHas(ss, sid))) {
		gcAckFinish(w, streamErr(1, "stream closed"))
		return st
	} else {
		s := alGet(ss, sid)
		if alTruthy(gcstreamDone(s)) {
			gcAckFinish(w, gcStreamResp(s))
			return gcconnWithStreams(st, alDel(ss, sid))
		} else {
			return gcPut(st, sid, gcstreamWithFinishWaiter(s, w))
		}
	}
}

// True when stream id sid is invalid or still idle on this client connection (even or >= next-sid).
// local
func gcIdleOrBadSidP(st GcConn, sid int64) bool {
	return ((sid <= 0) || ((sid & 1) == 0) || (sid >= gcconnNextSid(st)))
}

// Interpret terminal gRPC status from response headers or trailers.
// local
func gcResolveStatus(httpStatus int64, hdrs map[string]string, trl map[string]string, trailersOnly bool) struct{ Head int64; Tail string } {
	src := func() any { if alTruthy(trailersOnly) { return hdrs }; return trl }()
	code := gc.parseStatus(alMapGetOr(src, "grpc-status", ""))
	msg := gc.grpcPctDecode(alMapGetOr(src, "grpc-message", ""))
	if ((!(httpStatus == 200)) && ((code < 0) || (code == 0))) {
		return struct{ Head int64; Tail string }{Head: gc.grpcHttpStatusToCode(httpStatus), Tail: alCat("HTTP status ", alStr(httpStatus))}
	} else if ((!(alTruthy(gc.grpcContentTypeP(alMapGetOr(hdrs, "content-type", ""))))) &&
		((code < 0) || (code == 0))) {
		return struct{ Head int64; Tail string }{Head: 2, Tail: "invalid response content-type"}
	} else if (code < 0) {
		return struct{ Head int64; Tail string }{Head: 13, Tail: "missing or malformed grpc-status"}
	} else {
		return struct{ Head int64; Tail string }{Head: code, Tail: msg}
	}
}

// Send GOAWAY with exact RFC 9113 error code, flush, close transport, fail unfinished streams,
// and serve pending GcRecv/GcFinish/GcClose calls until all streams are collected.
// local
// !caps: (!io !actors !try)
func gcFatal(st GcConn, code int64, detail string) *GcConn {
	st1 := gcPush(st, h2.acrH2FrameGoaway(0, code, detail))
	gcFlush(st1)
	gcClosedLoop(gcShutdown(st1, detail))
	return nil
}

// Enforce the RFC 9113 control-frame ACK budget for server PING and SETTINGS frames.
// local
// !caps: (!io !actors !try)
func gcCtlReserve(st GcConn) *GcConn {
	nrecv := alWrap((gcconnCtlRecv(st) + 1))
	if (nrecv > h2.acrH2MaxCtlFrames()) {
		return gcFatal(st, 11, "control frame flood")
	} else {
		return gcconnWithCtlRecv(st, nrecv)
	}
}

// Process a complete decoded HEADERS/CONTINUATION block for client stream sid.
// local
// !caps: (!io !actors !try)
func gcFinishHeaders(st GcConn, sid int64, block string, es bool) *GcConn {
	_ = gc.gsHpackDecode(gcconnDec(st), block, 0, 0, 0, 0, nil)
	if false {
		return gcFatal(st, 9, detail)
	}
	if false {
		st1 := gcconnWithDec(st, dec1)
		ss := gcconnStreams(st1)
		if ((!(alHas(ss, sid))) || alTruthy(gcstreamDone(alGet(ss, sid)))) {
			return st1
		} else {
			s := alGet(ss, sid)
			if (!alTruthy(gcstreamHeadersDone(s))) {
				ph := h2c.parseHeaderBlock(pairs, 1)
				perr := h2c.h2parsedheadersErr(ph)
				hst := h2c.h2parsedheadersStatus(ph)
				clen := h2c.h2parsedheadersClen(ph)
				hdrs := gc.mdDecode(h2c.h2parsedheadersHeaders(ph))
				if (!(alEqual(perr, ""))) {
					return gcCompleteStream(
						gcPush(st1, h2.acrH2FrameRstStream(sid, 1)),
						sid,
						13,
						alCat("malformed response headers: ", perr),
						map[any]any{},
					)
				} else if ((hst >= 100) && (hst < 200)) {
					if (alTruthy(es) || (hst == 101)) {
						return gcCompleteStream(
							gcPush(st1, h2.acrH2FrameRstStream(sid, 1)),
							sid,
							13,
							"invalid informational response",
							map[any]any{},
						)
					} else if (gcstreamInterim(s) >= 8) {
						return gcCompleteStream(
							gcPush(st1, h2.acrH2FrameRstStream(sid, 11)),
							sid,
							13,
							"too many interim responses",
							map[any]any{},
						)
					} else {
						return gcPut(st1, sid, gcstreamWithInterim(s, alWrap((gcstreamInterim(s) + 1))))
					}
				} else if (alTruthy(es) && (clen > 0)) {
					return gcCompleteStream(
						gcPush(st1, h2.acrH2FrameRstStream(sid, 1)),
						sid,
						13,
						"content-length mismatch",
						map[any]any{},
					)
				} else if alTruthy(es) {
					stMsg := gcResolveStatus(hst, hdrs, map[any]any{}, true)
					s1 := gcstreamWithClen(
						gcstreamWithHeaders(gcstreamWithHttpStatus(gcstreamWithHeadersDone(s, true), hst), hdrs),
						clen,
					)
					return gcCompleteStream(gcPut(st1, sid, s1), sid, alHead(stMsg), alTail(stMsg), map[any]any{})
				} else {
					return gcPut(
						st1,
						sid,
						gcstreamWithClen(
							gcstreamWithHeaders(gcstreamWithHttpStatus(gcstreamWithHeadersDone(s, true), hst), hdrs),
							clen,
						),
					)
				}
			} else if (!alTruthy(es)) {
				return gcCompleteStream(
					gcPush(st1, h2.acrH2FrameRstStream(sid, 1)),
					sid,
					13,
					"trailers without END_STREAM",
					map[any]any{},
				)
			} else if ((gcstreamClen(s) >= 0) && (!(gcstreamRecvBytes(s) == gcstreamClen(s)))) {
				return gcCompleteStream(
					gcPush(st1, h2.acrH2FrameRstStream(sid, 1)),
					sid,
					13,
					"content-length mismatch",
					map[any]any{},
				)
			} else {
				ph := h2c.parseHeaderBlock(pairs, 2)
				perr := h2c.h2parsedheadersErr(ph)
				if (!(alEqual(perr, ""))) {
					return gcCompleteStream(
						gcPush(st1, h2.acrH2FrameRstStream(sid, 1)),
						sid,
						13,
						alCat("malformed trailers: ", perr),
						map[any]any{},
					)
				} else {
					trl := gc.mdDecode(h2c.h2parsedheadersHeaders(ph))
					fr := func() any { if alTruthy(grpcInputPendingP(gcstreamInBuf(s))) { return alCons(13, "truncated grpc response frame") }; return nil }()
					stMsg := func() any { if (!(fr == nil)) { return fr }; return gcResolveStatus(gcstreamHttpStatus(s), gcstreamHeaders(s), trl, nil) }()
					return gcCompleteStream(st1, sid, alHead(stMsg), alTail(stMsg), trl)
				}
			}
		}
	}
	panic("non-exhaustive")
}

// Credit the connection receive window once a quarter of it is consumed.
// local
func gcCreditConn(st GcConn, n int64) GcConn {
	un := alWrap((gcconnConnUnacked(st) + n))
	if (un >= alWrap(alDiv(gcConnWin(), 4))) {
		return gcPush(
			gcconnWithConnUnacked(gcconnWithConnRecvWin(st, alWrap((gcconnConnRecvWin(st) + un))), 0),
			h2.acrH2FrameWindowUpdate(0, un),
		)
	} else {
		return gcconnWithConnUnacked(st, un)
	}
}

// Handle an incoming DATA frame on client stream sid.
// local
// !caps: (!io !actors !try)
func gcOnData(st GcConn, frame h2.H2frame) *GcConn {
	sid := h2.h2frameStreamId(frame)
	flags := h2.h2frameFlags(frame)
	payload := h2.h2framePayload(frame)
	n := alLen(payload)
	es := (!((flags & 1) == 0))
	cwin := alWrap((gcconnConnRecvWin(st) - n))
	if alTruthy(gcIdleOrBadSidP(st, sid)) {
		return gcFatal(st, 1, "DATA on idle or invalid stream")
	} else if (cwin < 0) {
		return gcFatal(st, 3, "connection receive window exceeded")
	} else {
		st0 := gcCreditConn(gcconnWithConnRecvWin(st, cwin), n)
		ss := gcconnStreams(st0)
		if ((!(alHas(ss, sid))) || alTruthy(gcstreamDone(alGet(ss, sid)))) {
			return st0
		} else {
			s := alGet(ss, sid)
			swin := alWrap((gcstreamRecvWin(s) - n))
			if (!alTruthy(gcstreamHeadersDone(s))) {
				return gcCompleteStream(
					gcPush(st0, h2.acrH2FrameRstStream(sid, 1)),
					sid,
					13,
					"DATA before response HEADERS",
					map[any]any{},
				)
			} else if (swin < 0) {
				return gcCompleteStream(
					gcPush(st0, h2.acrH2FrameRstStream(sid, 3)),
					sid,
					13,
					"stream flow control error",
					map[any]any{},
				)
			} else {
				data := gc.stripData(flags, payload)
				nbytes := alWrap((gcstreamRecvBytes(s) + alLen(data)))
				clen := gcstreamClen(s)
				if ((clen >= 0) && ((nbytes > clen) || (alTruthy(es) && (!(nbytes == clen))))) {
					return gcCompleteStream(
						gcPush(st0, h2.acrH2FrameRstStream(sid, 1)),
						sid,
						13,
						"content-length mismatch",
						map[any]any{},
					)
				} else {
					fr := grpcFeedFrames(gcstreamInBuf(s), data, gcconnMaxRecv(st0), es)
					ferr := grpcfeedresErr(fr)
					mq1 := mqPushList(gcstreamInMsgs(s), grpcfeedresMsgs(fr))
					rw := gcstreamRecvWaiter(s)
					deliver := ((!(rw == nil)) && (!alTruthy(mqEmptyP(mq1))))
					popRes := func() any { if alTruthy(deliver) { return mqPop(mq1) }; return alCons(nil, mq1) }()
					popM := alHead(popRes)
					remMq := alTail(popRes)
					s1 := gcstreamWithRecvBytes(
						gcstreamWithRecvWaiter(
							gcstreamWithInMsgs(
								gcstreamWithInBuf(
									gcstreamWithUnacked(gcstreamWithRecvWin(s, swin), alWrap((gcstreamUnacked(s) + n))),
									grpcfeedresBuf(fr),
								),
								remMq,
							),
							func() any { if alTruthy(deliver) { return nil }; return rw }(),
						),
						nbytes,
					)
					st1 := gcCreditStream(gcPut(st0, sid, s1), sid)
					if (alTruthy(deliver) && (!(popM == nil))) {
						gcAckRecv(rw, GrpcRecvMsg{Payload: popM})
					}
					if (!(ferr == nil)) {
						return gcCompleteStream(
							gcPush(st1, h2.acrH2FrameRstStream(sid, 8)),
							sid,
							alHead(ferr),
							alTail(ferr),
							map[any]any{},
						)
					} else if alTruthy(es) {
						stMsg := gcResolveStatus(gcstreamHttpStatus(s1), gcstreamHeaders(s1), map[any]any{}, (nbytes == 0))
						return gcCompleteStream(st1, sid, alHead(stMsg), alTail(stMsg), map[any]any{})
					} else {
						return st1
					}
				}
			}
		}
	}
}

// Maximum send window across active (non-done) client streams (or -2^32 when none are active).
// local
func gcMaxWin(ss map[int64]GcStream, ks []int64, best int64) int64 {
	if (ks == nil) {
		return best
	} else {
		s := ss[alHead(ks)]
		if alTruthy(gcstreamDone(s)) {
			return gcMaxWin(ss, alTail(ks), best)
		} else {
			w := gcstreamSendWin(s)
			return gcMaxWin(ss, alTail(ks), func() any { if (w > best) { return w }; return best }())
		}
	}
}

// Adjust every active stream send window by delta in one linear pass (overflow already checked against peak).
// local
func gcAdjustWins(ss map[int64]GcStream, ks []int64, delta int64) map[int64]GcStream {
	if (ks == nil) {
		return ss
	} else {
		sid := alHead(ks)
		s := ss[sid]
		if alTruthy(gcstreamDone(s)) {
			return gcAdjustWins(ss, alTail(ks), delta)
		} else {
			return gcAdjustWins(
				alPut(ss, sid, gcstreamWithSendWin(s, alWrap((gcstreamSendWin(s) + delta)))),
				alTail(ks),
				delta,
			)
		}
	}
}

// Apply and validate peer SETTINGS in O(K + M) (RFC 9113 Section 6.5.2/6.5.3), returning (cons err-code st).
// local
func gcSettingsLoop(st GcConn, p string, _off int64) struct{ Head int64; Tail GcConn } {
	ss := gcconnStreams(st)
	oldIw := gcconnPeerInitWin(st)
	mw := func() any { if alTruthy(gc.grpcSettingsHasIwsP(p, 0, alLen(p))) { return gcMaxWin(ss, mapKeys(ss), -4294967296) }; return -4294967296 }()
	res := gc.grpcParseSettings(p, oldIw, mw, gcconnPeerMaxFrame(st), gcconnPeerMaxStreams(st), true)
	err := gc.grpcsettingsErr(res)
	if (!(err == 0)) {
		return struct{ Head int64; Tail GcConn }{Head: err, Tail: st}
	} else {
		enc0 := gcconnEnc(st)
		enc1 := func() any {
			if alTruthy(gc.grpcsettingsHasHt(res)) {
				return h2.acrH2HpackSetProtoMax(
					h2.acrH2HpackSetProtoMax(enc0, gc.grpcsettingsMinHt(res)),
					gc.grpcsettingsHt(res),
				)
			} else {
				return enc0
			}
		}()
		iw := gc.grpcsettingsIw(res)
		delta := alWrap((iw - oldIw))
		ss1 := func() any { if (delta == 0) { return ss }; return gcAdjustWins(ss, mapKeys(ss), delta) }()
		return struct{ Head int64; Tail GcConn }{Head: 0, Tail: gcconnWithPeerMaxStreams(
			gcconnWithPeerMaxFrame(
				gcconnWithPeerInitWin(gcconnWithStreams(gcconnWithEnc(st, enc1), ss1), iw),
				gc.grpcsettingsMf(res),
			),
			gc.grpcsettingsMs(res),
		)}
	}
}

// Handle WINDOW_UPDATE enforcing RFC 9113 Section 6.9.1 zero-increment and 2^31 - 1 overflow rules.
// local
// !caps: (!io !actors !try)
func gcOnWindowUpdate(st GcConn, sid int64, inc int64) *GcConn {
	if ((inc == 0) && (sid == 0)) {
		return gcFatal(st, 1, "zero connection WINDOW_UPDATE")
	} else if (inc == 0) {
		if alHas(gcconnStreams(st), sid) {
			return gcCompleteStream(
				gcPush(st, h2.acrH2FrameRstStream(sid, 1)),
				sid,
				13,
				"zero stream WINDOW_UPDATE",
				map[any]any{},
			)
		} else if ((sid >= gcconnNextSid(st)) || ((sid & 1) == 0)) {
			return gcFatal(st, 1, "zero WINDOW_UPDATE on idle stream")
		} else {
			return gcPush(st, h2.acrH2FrameRstStream(sid, 1))
		}
	} else if (sid == 0) {
		nw := alWrap((gcconnConnSendWin(st) + inc))
		if (nw > 2147483647) {
			return gcFatal(st, 3, "connection window overflow")
		} else {
			return gcDrain(gcconnWithConnSendWin(st, nw))
		}
	} else if alHas(gcconnStreams(st), sid) {
		s := alGet(gcconnStreams(st), sid)
		nw := alWrap((gcstreamSendWin(s) + inc))
		if (nw > 2147483647) {
			return gcCompleteStream(
				gcPush(st, h2.acrH2FrameRstStream(sid, 3)),
				sid,
				13,
				"stream send window overflow",
				map[any]any{},
			)
		} else {
			return gcDrain(gcPut(st, sid, gcstreamWithSendWin(s, nw)))
		}
	} else if alTruthy(gcIdleOrBadSidP(st, sid)) {
		return gcFatal(st, 1, "WINDOW_UPDATE on idle or invalid stream")
	} else {
		return st
	}
}

// Fail all streams above last-sid when GOAWAY arrives or all streams when connection closes.
// local
// !caps: (!actors !try)
func gcFailStreams(st GcConn, ks []int64, lastSid int64, code int64, detail string) GcConn {
	if (ks == nil) {
		return st
	} else {
		sid := alHead(ks)
		return gcFailStreams(
			func() any { if (sid > lastSid) { return gcCompleteStream(st, sid, code, detail, map[any]any{}) }; return st }(),
			alTail(ks),
			lastSid,
			code,
			detail,
		)
	}
}

// Dispatch one incoming HTTP/2 frame on the streaming client connection.
// local
// !caps: (!io !actors !try)
func gcOnFrame(st GcConn, frame h2.H2frame) *GcConn {
	ftype := h2.h2frameFtype(frame)
	flags := h2.h2frameFlags(frame)
	sid := h2.h2frameStreamId(frame)
	payload := h2.h2framePayload(frame)
	if (!(gcconnContSid(st) == 0)) {
		if ((!(ftype == 9)) || (!(sid == gcconnContSid(st)))) {
			return gcFatal(st, 1, "expected CONTINUATION")
		} else {
			chunks := alCons(payload, gcconnContChunks(st))
			if ((alLen(chunks) > 64) || (gc.chunksLen(chunks, 0) > 262144)) {
				return gcFatal(st, 11, "header block too large")
			} else if ((flags & 4) == 0) {
				return gcconnWithContChunks(st, chunks)
			} else {
				return gcFinishHeaders(
					gcconnWithContEs(gcconnWithContChunks(gcconnWithContSid(st, 0), nil), nil),
					sid,
					bytesConcat(reverse(chunks)),
					gcconnContEs(st),
				)
			}
		}
	} else if ((!alTruthy(gcconnGotSettings(st))) && (!((ftype == 4) && ((flags & 1) == 0)))) {
		return gcFatal(st, 1, "first server frame must be SETTINGS")
	} else if (ftype == 0) {
		return gcOnData(st, frame)
	} else if (ftype == 1) {
		if alTruthy(gcIdleOrBadSidP(st, sid)) {
			return gcFatal(st, 1, "HEADERS on idle or invalid stream")
		} else {
			es := (!((flags & 1) == 0))
			eh := (!((flags & 4) == 0))
			block := gc.stripHeaders(flags, payload)
			if alTruthy(eh) {
				return gcFinishHeaders(st, sid, block, es)
			} else {
				return gcconnWithContEs(gcconnWithContChunks(gcconnWithContSid(st, sid), []any{block}), es)
			}
		}
	} else if (ftype == 3) {
		if alTruthy(gcIdleOrBadSidP(st, sid)) {
			return gcFatal(st, 1, "RST_STREAM on idle or invalid stream")
		} else {
			ecode := gc.rdU32(payload, 0)
			return gcCompleteStream(
				st,
				sid,
				func() any {
					if (ecode == 8) {
						return 1
					} else if (ecode == 7) {
						return 14
					} else if (ecode == 11) {
						return 8
					} else {
						return 13
					}
				}(),
				alCat("stream reset (HTTP/2 error ", alStr(ecode), ")"),
				map[any]any{},
			)
		}
	} else if (ftype == 4) {
		if (!((flags & 1) == 0)) {
			return st
		} else {
			r := gcSettingsLoop(st, payload, 0)
			if (!(alHead(r) == 0)) {
				return gcFatal(st, alHead(r), "invalid SETTINGS")
			} else {
				st1 := gcCtlReserve(gcconnWithGotSettings(alTail(r), true))
				if (st1 == nil) {
					return nil
				} else {
					return gcDrain(gcPush(st1, h2.acrH2FrameSettingsAck()))
				}
			}
		}
	} else if (ftype == 5) {
		return gcFatal(st, 1, "PUSH_PROMISE received with ENABLE_PUSH=0")
	} else if (ftype == 6) {
		if (!((flags & 1) == 0)) {
			return st
		} else {
			st1 := gcCtlReserve(st)
			if (st1 == nil) {
				return nil
			} else {
				return gcPush(st1, h2.acrH2FramePing(payload, true))
			}
		}
	} else if (ftype == 7) {
		lsid := (gc.rdU32(payload, 0) & 2147483647)
		ecode := gc.rdU32(payload, 4)
		return gcFailStreams(
			gcconnWithGoawayIn(st, true),
			mapKeys(gcconnStreams(st)),
			lsid,
			14,
			alCat("connection GOAWAY (HTTP/2 error ", alStr(ecode), ")"),
		)
	} else if (ftype == 8) {
		return gcOnWindowUpdate(st, sid, (gc.rdU32(payload, 0) & 2147483647))
	} else if (ftype == 9) {
		return gcFatal(st, 1, "unexpected CONTINUATION")
	} else {
		return st
	}
}

// Expire active streams whose per-RPC deadline elapsed, sending RST_STREAM(CANCEL).
// local
// !caps: (!actors !try)
func gcExpireDue(st GcConn, ks []int64, now int64) GcConn {
	if (ks == nil) {
		return st
	} else {
		sid := alHead(ks)
		s := alGet(gcconnStreams(st), sid)
		d := gcstreamDeadline(s)
		return gcExpireDue(
			func() any {
				if ((!alTruthy(gcstreamDone(s))) && (d > 0) && (d <= now)) {
					return gcCompleteStream(
						gcPush(st, h2.acrH2FrameRstStream(sid, 8)),
						sid,
						4,
						"deadline exceeded",
						map[any]any{},
					)
				} else {
					return st
				}
			}(),
			alTail(ks),
			now,
		)
	}
}

// Earliest active stream deadline in ns, or 0 when no active stream has a deadline.
// local
func gcNextDeadline(ss map[int64]GcStream, ks []int64, best int64) int64 {
	if (ks == nil) {
		return best
	} else {
		s := ss[alHead(ks)]
		d := gcstreamDeadline(s)
		next := func() any { if ((!alTruthy(gcstreamDone(s))) && (d > 0) && ((best == 0) || (d < best))) { return d }; return best }()
		return gcNextDeadline(ss, alTail(ks), next)
	}
}

// Flush buffered outbound frames to the transport.
// local
// !caps: (!io !actors !try)
func gcFlush(st GcConn) bool {
	wb := gcconnWbuf(st)
	if (wb == nil) {
		return true
	} else {
		return gt.trWriteAll(gcconnTr(st), bytesConcat(reverse(wb)), 10000)
	}
}

// Shutdown transport and mark every unfinished stream failed with UNAVAILABLE.
// local
// !caps: (!io !actors !try)
func gcShutdown(st GcConn, detail string) GcConn {
	gt.trClose(gcconnTr(st))
	return gcFailStreams(st, mapKeys(gcconnStreams(st)), 0, 14, detail)
}

// Serve remaining buffered messages and final responses after transport EOF until closed or empty.
// local
// !caps: (!actors !try)
func gcClosedLoop(st GcConn) AlSym {
	if (alLen(gcconnStreams(st)) == 0) {
		return alSym("closed")
	} else {
		__xar_msg := alRecvTimeout(5000) // recv-match
		if __xar_msg == nil {
			return alSym("closed")
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(GcRecv); ok {
				sid := __xar_v.Sid
				_ = sid
				replyTo := __xar_v.ReplyTo
				_ = replyTo
				tok := __xar_v.Tok
				_ = tok
				return gcClosedLoop(gcOnRecv(st, sid, replyTo, tok))
			}
			if __xar_v, ok := __xar_m.(GcFinish); ok {
				sid := __xar_v.Sid
				_ = sid
				replyTo := __xar_v.ReplyTo
				_ = replyTo
				tok := __xar_v.Tok
				_ = tok
				return gcClosedLoop(gcOnFinish(st, sid, replyTo, tok))
			}
			if __xar_v, ok := __xar_m.(GcSend); ok {
				_sid := __xar_v.Sid
				_ = _sid
				_p := __xar_v.Payload
				_ = _p
				replyTo := __xar_v.ReplyTo
				_ = replyTo
				tok := __xar_v.Tok
				_ = tok
				gt.grpcSend(replyTo, GcBoolRes{Tok: tok, Ok: nil})
				return gcClosedLoop(st)
			}
			if __xar_v, ok := __xar_m.(GcCloseSend); ok {
				_sid := __xar_v.Sid
				_ = _sid
				replyTo := __xar_v.ReplyTo
				_ = replyTo
				tok := __xar_v.Tok
				_ = tok
				gt.grpcSend(replyTo, GcBoolRes{Tok: tok, Ok: nil})
				return gcClosedLoop(st)
			}
			if __xar_v, ok := __xar_m.(GcOpen); ok {
				_p := __xar_v.Path
				_ = _p
				_m := __xar_v.Md
				_ = _m
				_t := __xar_v.TimeoutMs
				_ = _t
				replyTo := __xar_v.ReplyTo
				_ = replyTo
				tok := __xar_v.Tok
				_ = tok
				gt.grpcSend(replyTo, GcOpenRes{Tok: tok, Sid: -1})
				return gcClosedLoop(st)
			}
			if __xar_v, ok := __xar_m.(GcCancel); ok {
				sid := __xar_v.Sid
				_ = sid
				return gcClosedLoop(gcOnCancel(st, sid))
			}
			if __xar_v, ok := __xar_m.(GcClose); ok {
				replyTo := __xar_v.ReplyTo
				_ = replyTo
				tok := __xar_v.Tok
				_ = tok
				gt.grpcSend(replyTo, GcBoolRes{Tok: tok, Ok: true})
				return alSym("closed")
			}
			panic("non-exhaustive")
		}
	}
}

// Frame reader actor for a streaming client connection (O(wire) cursor + chunk-gather framing).
// local
// !caps: (!io !actors !try)
func gcReaderLoop(tr h2.H2transport, buf string, off int64, coord AlPid[GcMsg]) AlSym {
	__xar_m := gsReadFrameStep(tr, buf, off)
	if __xar_v, ok := __xar_m.(GsRfOk); ok {
		frame := __xar_v.Frame
		_ = frame
		nbuf := __xar_v.Buf
		_ = nbuf
		noff := __xar_v.Off
		_ = noff
		if (!(alTruthy(gt.grpcSend(coord, GcInFrame{Frame: frame})))) {
			return alSym("coord-gone")
		} else {
			__xar_msg := alRecvTimeout(20000) // recv-match
			if __xar_msg == nil {
				return alSym("coord-timeout")
			} else {
				__xar_m_2 := alAt(__xar_msg, 1)
				if _, ok := __xar_m_2.(GcReadNext); ok {
					return gcReaderLoop(tr, nbuf, noff, coord)
				}
				if (alIsPair(__xar_m_2) &&
					(alHead(__xar_m_2) == alSym("down")) &&
					(alIsPair(alTail(__xar_m_2)) &&
						(alIsPair(alTail(alTail(__xar_m_2))) && (alTail(alTail(alTail(__xar_m_2))) == nil)))) {
					p := alHead(alTail(__xar_m_2))
					_ = p
					if alEqual(p, coord) {
						return alSym("coord-down")
					}
				}
				panic("non-exhaustive")
			}
		}
	}
	if __xar_v, ok := __xar_m.(GsRfErr); ok {
		code := __xar_v.Code
		_ = code
		detail := __xar_v.Detail
		_ = detail
		gt.grpcSend(coord, GcInEnd{Code: code, Detail: detail})
		return alSym("proto-err")
	}
	if _, ok := __xar_m.(GsRfEof); ok {
		gt.grpcSend(coord, GcInEnd{Code: 0, Detail: "eof"})
		return alSym("eof")
	}
	panic("non-exhaustive")
}

// Handle one coordinator message, returning updated state or nil when connection closed.
// local
// !caps: (!io !actors !try)
func gcHandleMsg(st GcConn, reader AlPid[GcReadAck], until int64) *GcConn {
	waitMs := func() any { if (until > 0) { return gc.msUntil(until, net.acrMonotonicNs()) }; return 60000 }()
	__xar_msg := alRecvTimeout(waitMs) // recv-match
	if __xar_msg == nil {
		return st
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(GcInFrame); ok {
			frame := __xar_v.Frame
			_ = frame
			if alTruthy(gt.grpcSend(reader, GcReadNext{})) {
				return gcOnFrame(st, frame)
			} else {
				gcShutdown(st, "reader unavailable")
				return nil
			}
		}
		if __xar_v, ok := __xar_m.(GcInEnd); ok {
			code := __xar_v.Code
			_ = code
			detail := __xar_v.Detail
			_ = detail
			if (code == 0) {
				st1 := gcShutdown(st, detail)
				gcClosedLoop(st1)
				return nil
			} else {
				return gcFatal(st, code, detail)
			}
		}
		if (alIsPair(__xar_m) &&
			(alHead(__xar_m) == alSym("down")) &&
			(alIsPair(alTail(__xar_m)) &&
				(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
			p := alHead(alTail(__xar_m))
			_ = p
			if alEqual(p, reader) {
				st1 := gcShutdown(st, "connection closed")
				gcClosedLoop(st1)
				return nil
			}
		}
		if __xar_v, ok := __xar_m.(GcOpen); ok {
			path := __xar_v.Path
			_ = path
			md := __xar_v.Md
			_ = md
			tmo := __xar_v.TimeoutMs
			_ = tmo
			replyTo := __xar_v.ReplyTo
			_ = replyTo
			tok := __xar_v.Tok
			_ = tok
			return gcOnOpen(st, path, md, tmo, replyTo, tok)
		}
		if __xar_v, ok := __xar_m.(GcSend); ok {
			sid := __xar_v.Sid
			_ = sid
			payload := __xar_v.Payload
			_ = payload
			replyTo := __xar_v.ReplyTo
			_ = replyTo
			tok := __xar_v.Tok
			_ = tok
			return gcOnSend(st, sid, payload, replyTo, tok)
		}
		if __xar_v, ok := __xar_m.(GcSendCancel); ok {
			sid := __xar_v.Sid
			_ = sid
			tok := __xar_v.Tok
			_ = tok
			return gcOnSendCancel(st, sid, tok)
		}
		if __xar_v, ok := __xar_m.(GcCloseSend); ok {
			sid := __xar_v.Sid
			_ = sid
			replyTo := __xar_v.ReplyTo
			_ = replyTo
			tok := __xar_v.Tok
			_ = tok
			return gcOnCloseSend(st, sid, replyTo, tok)
		}
		if __xar_v, ok := __xar_m.(GcCloseSendCancel); ok {
			sid := __xar_v.Sid
			_ = sid
			tok := __xar_v.Tok
			_ = tok
			return gcOnCloseSendCancel(st, sid, tok)
		}
		if __xar_v, ok := __xar_m.(GcRecv); ok {
			sid := __xar_v.Sid
			_ = sid
			replyTo := __xar_v.ReplyTo
			_ = replyTo
			tok := __xar_v.Tok
			_ = tok
			return gcOnRecv(st, sid, replyTo, tok)
		}
		if __xar_v, ok := __xar_m.(GcRecvCancel); ok {
			sid := __xar_v.Sid
			_ = sid
			tok := __xar_v.Tok
			_ = tok
			return gcOnRecvCancel(st, sid, tok)
		}
		if __xar_v, ok := __xar_m.(GcCancel); ok {
			sid := __xar_v.Sid
			_ = sid
			return gcOnCancel(st, sid)
		}
		if __xar_v, ok := __xar_m.(GcFinish); ok {
			sid := __xar_v.Sid
			_ = sid
			replyTo := __xar_v.ReplyTo
			_ = replyTo
			tok := __xar_v.Tok
			_ = tok
			return gcOnFinish(st, sid, replyTo, tok)
		}
		if __xar_v, ok := __xar_m.(GcClose); ok {
			replyTo := __xar_v.ReplyTo
			_ = replyTo
			tok := __xar_v.Tok
			_ = tok
			st1 := gcPush(st, h2.acrH2FrameGoaway(0, 0, "client close"))
			gcFlush(st1)
			ok := gt.trClose(gcconnTr(st1))
			gcFailStreams(st1, mapKeys(gcconnStreams(st1)), 0, 14, "client closed")
			gt.grpcSend(replyTo, GcBoolRes{Tok: tok, Ok: ok})
			return nil
		}
		panic("non-exhaustive")
	}
}

// Main coordinator loop for a streaming gRPC client connection.
// local
// !caps: (!io !actors !try)
func gcLoop(st GcConn, reader AlPid[GcReadAck]) AlSym {
	now := net.acrMonotonicNs()
	s0 := gcDrain(gcExpireDue(st, mapKeys(gcconnStreams(st)), now))
	if (!alTruthy(gcFlush(s0))) {
		gcShutdown(s0, "write failed")
		return alSym("write-failed")
	} else {
		s1 := gcconnWithWbuf(s0, nil)
		until := gcNextDeadline(gcconnStreams(s1), mapKeys(gcconnStreams(s1)), 0)
		r := gcHandleMsg(s1, reader, until)
		if (r == nil) {
			return alSym("closed")
		} else {
			return gcLoop(r, reader)
		}
	}
}

// Start a streaming client coordinator over transport tr.
// local
// !caps: (!io !actors !try)
func gcStartConn(tr h2.H2transport, ctl *AlPid[gt.Grpctlsctl], scheme string, auth string, cipher int64, alpn string, peerCert string, maxRecv int64, maxSend int64) *GrpcStreamConn {
	initWire := alCat(h2.acrH2Preface(), h2.acrH2FrameSettings([]any{alCons(2, 0), alCons(4, gcStreamWin()), alCons(5, 16384), alCons(6, 65536)}), h2.acrH2FrameWindowUpdate(0, alWrap((gcConnWin() - 65535))))
	mr := func() any { if (maxRecv > 0) { return gc.imin(maxRecv, 16777216) }; return 4194304 }()
	ms := func() any { if (maxSend > 0) { return gc.imin(maxSend, 16777216) }; return 4194304 }()
	if (!(alTruthy(gt.trWriteAll(tr, initWire, 10000)))) {
		gt.trClose(tr)
		return nil
	} else {
		coord := spawn(
			func() any {
				var me AlPid[GcMsg] = self()
				var reader AlPid[GcReadAck] = spawn(
					func() any {
						monitor(me)
						gt.trWatch(tr)
						return gcReaderLoop(tr, "", 0, me)
					},
					nil,
				)
				st := makeGcconn(
					tr,
					scheme,
					auth,
					h2.acrH2HpackNew(4096),
					h2.acrH2HpackNew(4096),
					map[any]any{},
					1,
					0,
					nil,
					nil,
					gcConnWin(),
					0,
					65535,
					65535,
					16384,
					100,
					nil,
					nil,
					0,
					mr,
					ms,
					nil,
				)
				monitor(reader)
				return gcLoop(st, reader)
			},
			nil,
		)
		return makeGrpcstreamconn(coord, tr, ctl, auth, cipher, alpn, peerCert)
	}
}

// Connect a cleartext h2c streaming gRPC client with explicit message size bounds.
// !caps: (!io !actors !try)
func grpcStreamConnectOpts(host string, port int64, maxRecv int64, maxSend int64) *GrpcStreamConn {
	fd := net.acrTcpConnectOpt(host, port, 10000)
	if (fd == nil) {
		return nil
	} else {
		return gcStartConn(
			h2.h2tcptransport(fd),
			nil,
			"http",
			alCat(host, ":", alStr(port)),
			0,
			"",
			"",
			maxRecv,
			maxSend,
		)
	}
}

// Connect a cleartext h2c streaming gRPC client with default 4 MiB message bounds.
// !caps: (!io !actors !try)
func grpcStreamConnect(host string, port int64) *GrpcStreamConn {
	return grpcStreamConnectOpts(host, port, 4194304, 4194304)
}

// Connect a TLS 1.3 ALPN h2 streaming gRPC client with explicit message size bounds.
// !caps: (!io !fs-ro !actors !try)
func grpcStreamConnectTlsOpts(host string, port int64, sni string, opts map[AlSym]string, maxRecv int64, maxSend int64) *GrpcStreamConn {
	link := grpcH2ConnectTls(host, port, sni, opts)
	if (link == nil) {
		return nil
	} else {
		auth := alCat(func() any { if (alLen(sni) > 0) { return sni }; return host }(), ":", alStr(port))
		return gcStartConn(
			grpctlslinkTransport(link),
			grpctlslinkCtl(link),
			"https",
			auth,
			grpctlslinkCipher(link),
			grpctlslinkAlpn(link),
			grpctlslinkPeerCert(link),
			maxRecv,
			maxSend,
		)
	}
}

// Connect a TLS 1.3 ALPN h2 streaming gRPC client with default 4 MiB message bounds.
// !caps: (!io !fs-ro !actors !try)
func grpcStreamConnectTls(host string, port int64, sni string, opts map[AlSym]string) *GrpcStreamConn {
	return grpcStreamConnectTlsOpts(host, port, sni, opts, 4194304, 4194304)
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

// Await any GcReply matching tok from coord up to rem ms, fast-failing if coord exits (zero leaked monitors).
// local
// !caps: !actors
func awaitGcReply(coord AlPid[GcMsg], tok int64, slice int64, rem int64) *GcReply {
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
			if __xar_v, ok := __xar_m.(GcOpenRes); ok {
				t0 := __xar_v.Tok
				_ = t0
				s := __xar_v.Sid
				_ = s
				if (t0 == tok) {
					return GcOpenRes{Tok: t0, Sid: s}
				}
			}
			if __xar_v, ok := __xar_m.(GcBoolRes); ok {
				t0 := __xar_v.Tok
				_ = t0
				ok := __xar_v.Ok
				_ = ok
				if (t0 == tok) {
					return GcBoolRes{Tok: t0, Ok: ok}
				}
			}
			if __xar_v, ok := __xar_m.(GcRecvRes); ok {
				t0 := __xar_v.Tok
				_ = t0
				item := __xar_v.Item
				_ = item
				if (t0 == tok) {
					return GcRecvRes{Tok: t0, Item: item}
				}
			}
			if __xar_v, ok := __xar_m.(GcFinishRes); ok {
				t0 := __xar_v.Tok
				_ = t0
				resp := __xar_v.Resp
				_ = resp
				if (t0 == tok) {
					return GcFinishRes{Tok: t0, Resp: resp}
				}
			}
			return nil
		}
	}()
	if (!(got == nil)) {
		return got
	} else if (alWrap((rem - w)) <= 0) {
		return nil
	} else if alTruthy(__acr_rt_pid_alive(coord)) {
		return awaitGcReply(
			coord,
			tok,
			func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 250 }(),
			alWrap((rem - w)),
		)
	} else {
		return awaitGcReply(coord, tok, 0, 0)
	}
}

// Open a streaming gRPC RPC (bidi or client-stream) on conn; returns nil when refused, closed, or invalid.
// local
// !caps: (!io !actors)
func openStreamImpl(conn GrpcStreamConn, service string, method string, md map[string]string, timeoutMs int64) *GrpcClientStream {
	coord := grpcstreamconnCoord(conn)
	if (!alTruthy(__acr_rt_pid_alive(coord))) {
		return nil
	} else {
		path := alCat("/", service, "/", method)
		tok := net.acrMonotonicNs()
		deadline := func() any { if (timeoutMs > 0) { return alWrap((tok + alWrap((gc.imin(timeoutMs, 86400000) * 1000000)))) }; return 0 }()
		var me AlPid[GcReply] = self()
		send(coord, GcOpen{Path: path, Md: md, TimeoutMs: timeoutMs, ReplyTo: me, Tok: tok})
		sid := func() any {
			__xar_m := awaitGcReply(coord, tok, 25, 10000)
			if __xar_v, ok := __xar_m.(GcOpenRes); ok {
				s := __xar_v.Sid
				_ = s
				return s
			}
			return -1
		}()
		if (sid < 0) {
			return nil
		} else {
			return makeGrpcclientstream(coord, sid, deadline)
		}
	}
}

// Open a bidirectional streaming RPC on conn; returns nil if the stream cannot be opened.
// !caps: (!io !actors)
func grpcOpenBidi(conn GrpcStreamConn, service string, method string, md map[string]string, timeoutMs int64) *GrpcClientStream {
	return openStreamImpl(conn, service, method, md, timeoutMs)
}

// Open a client-streaming RPC on conn; returns nil if the stream cannot be opened.
// !caps: (!io !actors)
func grpcOpenClientStream(conn GrpcStreamConn, service string, method string, md map[string]string, timeoutMs int64) *GrpcClientStream {
	return openStreamImpl(conn, service, method, md, timeoutMs)
}

// Remaining wait budget in ms for a client stream operation (clamped to cap-ms).
// local
// !caps: !io
func streamWaitMs(cs GrpcClientStream, capMs int64) int64 {
	d := grpcclientstreamDeadline(cs)
	if (d > 0) {
		return gc.imin(capMs, alWrap((gc.msUntil(d, net.acrMonotonicNs()) + 2000)))
	} else {
		return capMs
	}
}

// Send one framed protobuf payload message on an open client/bidi stream; nil if closed/failed.
// !caps: (!io !actors)
func grpcClientSend(cs GrpcClientStream, payload string) bool {
	coord := grpcclientstreamCoord(cs)
	if (!alTruthy(__acr_rt_pid_alive(coord))) {
		return nil
	} else {
		sid := grpcclientstreamSid(cs)
		tok := net.acrMonotonicNs()
		var me AlPid[GcReply] = self()
		wait := streamWaitMs(cs, 60000)
		send(coord, GcSend{Sid: sid, Payload: payload, ReplyTo: me, Tok: tok})
		__xar_m := awaitGcReply(coord, tok, 25, wait)
		if __xar_v, ok := __xar_m.(GcBoolRes); ok {
			ok := __xar_v.Ok
			_ = ok
			return ok
		}
		if alTruthy(__acr_rt_pid_alive(coord)) {
			send(coord, GcSendCancel{Sid: sid, Tok: tok})
		}
		return nil
	}
}

// Half-close the client send side (HTTP/2 END_STREAM on DATA) after flushing queued messages.
// !caps: (!io !actors)
func grpcClientCloseSend(cs GrpcClientStream) bool {
	coord := grpcclientstreamCoord(cs)
	if (!alTruthy(__acr_rt_pid_alive(coord))) {
		return nil
	} else {
		sid := grpcclientstreamSid(cs)
		tok := net.acrMonotonicNs()
		var me AlPid[GcReply] = self()
		wait := streamWaitMs(cs, 30000)
		send(coord, GcCloseSend{Sid: sid, ReplyTo: me, Tok: tok})
		__xar_m := awaitGcReply(coord, tok, 25, wait)
		if __xar_v, ok := __xar_m.(GcBoolRes); ok {
			ok := __xar_v.Ok
			_ = ok
			return ok
		}
		if alTruthy(__acr_rt_pid_alive(coord)) {
			send(coord, GcCloseSendCancel{Sid: sid, Tok: tok})
		}
		return nil
	}
}

// Receive the next framed message (or EOF/error) from the server, waiting at most timeout-ms.
// !caps: (!io !actors)
func grpcClientRecvTimeout(cs GrpcClientStream, timeoutMs int64) GrpcRecvItem {
	coord := grpcclientstreamCoord(cs)
	if (!alTruthy(__acr_rt_pid_alive(coord))) {
		return GrpcRecvErr{Code: 14, Detail: "connection closed"}
	} else {
		sid := grpcclientstreamSid(cs)
		tok := net.acrMonotonicNs()
		var me AlPid[GcReply] = self()
		wait := func() any { if (timeoutMs > 0) { return timeoutMs }; return streamWaitMs(cs, 60000) }()
		send(coord, GcRecv{Sid: sid, ReplyTo: me, Tok: tok})
		__xar_m := awaitGcReply(coord, tok, 25, wait)
		if __xar_v, ok := __xar_m.(GcRecvRes); ok {
			item := __xar_v.Item
			_ = item
			return item
		}
		if alTruthy(__acr_rt_pid_alive(coord)) {
			send(coord, GcRecvCancel{Sid: sid, Tok: tok})
			return GrpcRecvErr{Code: 4, Detail: "recv timeout"}
		} else {
			return GrpcRecvErr{Code: 14, Detail: "connection closed"}
		}
	}
}

// Receive the next framed message (or EOF/error) from the server, bounded by the RPC deadline.
// !caps: (!io !actors)
func grpcClientRecv(cs GrpcClientStream) GrpcRecvItem {
	return grpcClientRecvTimeout(cs, 0)
}

// Cancel an active client/bidi stream immediately with HTTP/2 RST_STREAM(CANCEL).
// !caps: !actors
func grpcClientCancel(cs GrpcClientStream) bool {
	send(grpcclientstreamCoord(cs), GcCancel{Sid: grpcclientstreamSid(cs)})
	return true
}

// Await stream completion and return final gRPC status, message, headers, trailers, and any unread messages.
// !caps: (!io !actors)
func grpcClientFinish(cs GrpcClientStream) GrpcStreamResponse {
	coord := grpcclientstreamCoord(cs)
	if (!alTruthy(__acr_rt_pid_alive(coord))) {
		return streamErr(14, "connection closed")
	} else {
		tok := net.acrMonotonicNs()
		var me AlPid[GcReply] = self()
		wait := streamWaitMs(cs, 60000)
		send(coord, GcFinish{Sid: grpcclientstreamSid(cs), ReplyTo: me, Tok: tok})
		__xar_m := awaitGcReply(coord, tok, 25, wait)
		if __xar_v, ok := __xar_m.(GcFinishRes); ok {
			resp := __xar_v.Resp
			_ = resp
			return resp
		}
		if alTruthy(__acr_rt_pid_alive(coord)) {
			return streamErr(4, "deadline exceeded")
		} else {
			return streamErr(14, "connection closed")
		}
	}
}

// Rotate TLS sending keys on a streaming client connection; nil on h2c.
// !caps: !actors
func grpcStreamRekey(conn GrpcStreamConn, requestPeer bool) bool {
	ctl := grpcstreamconnCtl(conn)
	if (ctl == nil) {
		return nil
	} else {
		return grpcH2TlsRekey(ctl, requestPeer)
	}
}

// Gracefully close a streaming client connection with GOAWAY(NO_ERROR) and wait for closure.
// !caps: (!io !actors !try)
func grpcStreamClose(conn GrpcStreamConn) bool {
	coord := grpcstreamconnCoord(conn)
	tok := net.acrMonotonicNs()
	var me AlPid[GcReply] = self()
	monitor(coord)
	{
		_ = grpcstreamconnTransport(conn)
		if false {
			_ = nil
		} else if false {
			monitor(writer)
		}
	}
	send(coord, GcClose{ReplyTo: me, Tok: tok})
	ok := func() any {
		__xar_msg := alRecvTimeout(5000) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(GcBoolRes); ok {
				t0 := __xar_v.Tok
				_ = t0
				r := __xar_v.Ok
				_ = r
				if (t0 == tok) {
					{
						__xar_msg_2 := alRecvTimeout(5000) // recv-match
						if __xar_msg_2 == nil {
							_ = nil
						} else {
							__xar_m_2 := alAt(__xar_msg_2, 1)
							if ((alIsPair(__xar_m_2) &&
									(alHead(__xar_m_2) == alSym("down")) &&
									(alIsPair(alTail(__xar_m_2)) &&
										(alIsPair(alTail(alTail(__xar_m_2))) && (alTail(alTail(alTail(__xar_m_2))) == nil)))) &&
								func() bool { p := alHead(alTail(__xar_m_2)); _ = p; return alEqual(p, coord) }()) {
								p := alHead(alTail(__xar_m_2))
								_ = p
								_ = true
							}
						}
					}
					return r
				}
			}
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				p := alHead(alTail(__xar_m))
				_ = p
				if alEqual(p, coord) {
					return nil
				}
			}
			return nil
		}
	}()
	__xar_m := grpcstreamconnTransport(conn)
	if false {
		return ok
	}
	if false {
		__xar_msg := alRecvTimeout(5000) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m_2 := alAt(__xar_msg, 1)
			if (alIsPair(__xar_m_2) &&
				(alHead(__xar_m_2) == alSym("down")) &&
				(alIsPair(alTail(__xar_m_2)) &&
					(alIsPair(alTail(alTail(__xar_m_2))) && (alTail(alTail(alTail(__xar_m_2))) == nil)))) {
				p := alHead(alTail(__xar_m_2))
				_ = p
				reason := alHead(alTail(alTail(__xar_m_2)))
				_ = reason
				if alEqual(p, writer) {
					return (alTruthy(ok) && (alEq(reason, alSym("normal")) || alEq(reason, alSym("noproc"))))
				}
			}
			panic("non-exhaustive")
		}
	}
	panic("non-exhaustive")
}

// Messages handled by the server manager actor that owns every live connection.
type GsMgrMsg interface {
	isGsMgrMsg()
}

type GsMgrAccept struct {
	Tr h2.H2transport
	PeerCert string
	Acceptor AlPid[GsAcceptAck]
	Deadline int64
}

func (GsMgrAccept) isGsMgrMsg() {}

type GsMgrAcceptorDone struct{}

func (GsMgrAcceptorDone) isGsMgrMsg() {}

type GsMgrStop struct {
	ReplyTo AlPid[GsMgrReply]
}

func (GsMgrStop) isGsMgrMsg() {}

// Report from a TLS handshake actor to its accept loop: its socket is no longer the loop's to close.
type GsPoolMsg interface {
	isGsPoolMsg()
}

type GsHsDone struct {
	Acceptor AlPid[GsAcceptAck]
}

func (GsHsDone) isGsPoolMsg() {}

// Acknowledgement transfers transport ownership; the acceptor closes on refusal or timeout.
type GsAcceptAck interface {
	isGsAcceptAck()
}

type GsAcceptAcked struct {
	Deadline int64
	Owned bool
}

func (GsAcceptAcked) isGsAcceptAck() {}

// Reply from the server manager once shutdown completed.
type GsMgrReply interface {
	isGsMgrReply()
}

type GsMgrStopped struct {
	Ok bool
}

func (GsMgrStopped) isGsMgrReply() {}

// In-flight TLS handshakes: handshake actor to the accepted socket the loop still owns.
type GsHs = map[AlPid[GsAcceptAck]]int64

// Transfer a transport only after acknowledged admission; otherwise close it here.
// local
// !caps: (!io !actors !try)
func gsHandoff(mgr AlPid[GsMgrMsg], tr h2.H2transport, pc string) bool {
	deadline := alWrap((net.acrMonotonicNs() + 1000000000))
	if (alTruthy(gt.grpcSend(mgr, GsMgrAccept{Tr: tr, PeerCert: pc, Acceptor: self(), Deadline: deadline})) &&
		alTruthy(func() any {
			__xar_msg := alRecv() // recv-match
			if __xar_v, ok := __xar_msg.(GsAcceptAcked); ok {
				d := __xar_v.Deadline
				_ = d
				owned := __xar_v.Owned
				_ = owned
				if (d == deadline) {
					return owned
				}
			}
			if (alIsPair(__xar_msg) &&
				(alHead(__xar_msg) == alSym("down")) &&
				(alIsPair(alTail(__xar_msg)) &&
					(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
				p := alHead(alTail(__xar_msg))
				_ = p
				if alEqual(p, mgr) {
					return nil
				}
			}
			return nil
		}())) {
		return true
	} else {
		gt.trClose(tr)
		return nil
	}
}

// One TLS handshake actor: run the parsed server profile (ALPN h2 enforced) on one accepted socket.
// local
// !caps: (!io !fs-ro !actors !try)
func gsTlsHsOne(fd int64, cfg tls.Tlsservercfg, tmo int64, mgr AlPid[GsMgrMsg], lp AlPid[GsPoolMsg]) AlSym {
	link := grpcTlsLink(tls.acrTlsAcceptFdOpts(fd, cfg, tmo))
	var me AlPid[GsAcceptAck] = self()
	gt.grpcSend(lp, GsHsDone{Acceptor: me})
	if (link == nil) {
		return alSym("failed")
	} else {
		gsHandoff(mgr, grpctlslinkTransport(link), grpctlslinkPeerCert(link))
		return alSym("accepted")
	}
}

// Forget finished handshakes whose reports already arrived, closing sockets of crashed handshake actors.
// local
// !caps: (!io !actors)
func gsHsReap(hs GsHs) GsHs {
	__xar_msg := alRecvTimeout(0) // recv-match
	if __xar_msg == nil {
		return hs
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(GsHsDone); ok {
			a := __xar_v.Acceptor
			_ = a
			return gsHsReap(alDel(hs, a))
		}
		if (alIsPair(__xar_m) &&
			(alHead(__xar_m) == alSym("down")) &&
			(alIsPair(alTail(__xar_m)) &&
				(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
			a := alHead(alTail(__xar_m))
			_ = a
			if alHas(hs, a) {
				net.acrTcpClose(alGet(hs, a))
			}
			return gsHsReap(alDel(hs, a))
		}
		panic("non-exhaustive")
	}
}

// Close every in-flight handshake socket so a stopping server never waits for slow clients.
// local
// !caps: !io
func gsHsCancel(hs GsHs, ks []AlPid[GsAcceptAck]) bool {
	if (ks == nil) {
		return true
	} else {
		net.acrTcpClose(alGet(hs, alHead(ks)))
		return gsHsCancel(hs, alTail(ks))
	}
}

// Wait (bounded by until) for cancelled handshake actors to report or exit.
// local
// !caps: (!io !actors)
func gsHsDrain(hs GsHs, until int64) bool {
	left := gc.msUntil(until, net.acrMonotonicNs())
	if ((alLen(hs) == 0) || (left == 0)) {
		return (alLen(hs) == 0)
	} else {
		__xar_msg := alRecvTimeout(left) // recv-match
		if __xar_msg == nil {
			return gsHsDrain(hs, until)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(GsHsDone); ok {
				a := __xar_v.Acceptor
				_ = a
				return gsHsDrain(alDel(hs, a), until)
			}
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				a := alHead(alTail(__xar_m))
				_ = a
				return gsHsDrain(alDel(hs, a), until)
			}
			panic("non-exhaustive")
		}
	}
}

// TLS accept loop: accept TCP sockets and spawn one bounded handshake actor per socket (max 256).
// !caps: (!io !fs-ro !actors !try)
func gsTlsAcceptLoop(lfd int64, cfg tls.Tlsservercfg, tmo int64, mgr AlPid[GsMgrMsg], hs GsHs) AlSym {
	fd := net.acrTcpAcceptOpt(lfd, -1)
	hs1 := gsHsReap(hs)
	if (!(fd == nil)) {
		if (alLen(hs1) >= 256) {
			net.acrTcpClose(fd)
			return gsTlsAcceptLoop(lfd, cfg, tmo, mgr, hs1)
		} else {
			var lp AlPid[GsPoolMsg] = self()
			var a AlPid[GsAcceptAck] = spawn(
				func() any {
					monitor(mgr)
					return gsTlsHsOne(fd, cfg, tmo, mgr, lp)
				},
				nil,
			)
			monitor(a)
			return gsTlsAcceptLoop(lfd, cfg, tmo, mgr, alPut(hs1, a, fd))
		}
	} else if (net.acrTcpReadOpt(lfd, 0, 0) == nil) {
		gsHsCancel(hs1, mapKeys(hs1))
		gsHsDrain(hs1, alWrap((net.acrMonotonicNs() + 2000000000)))
		gt.grpcSend(mgr, GsMgrAcceptorDone{})
		return alSym("stopped")
	} else {
		{
			__xar_msg := alRecvTimeout(20) // recv-match
			if __xar_msg == nil {
				_ = nil
			} else {
			}
		}
		return gsTlsAcceptLoop(lfd, cfg, tmo, mgr, hs1)
	}
}

// Cleartext h2c accept loop: hand each accepted socket to the manager until the listener closes.
// !caps: (!io !actors !try)
func gsTcpAcceptLoop(lfd int64, mgr AlPid[GsMgrMsg]) AlSym {
	fd := net.acrTcpAcceptOpt(lfd, -1)
	if (!(fd == nil)) {
		gsHandoff(mgr, h2.h2tcptransport(fd), "")
		return gsTcpAcceptLoop(lfd, mgr)
	} else if (net.acrTcpReadOpt(lfd, 0, 0) == nil) {
		gt.grpcSend(mgr, GsMgrAcceptorDone{})
		return alSym("stopped")
	} else {
		{
			__xar_msg := alRecvTimeout(20) // recv-match
			if __xar_msg == nil {
				_ = nil
			} else {
			}
		}
		return gsTcpAcceptLoop(lfd, mgr)
	}
}

