// [Alien pure view (go) | 151 fns, 18 structs | 91 effectful]
// effects: spawn=11
package acr_h2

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
func alList(xs ...any) []any { return xs }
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

// module acr_h2

// export: h2transport, h2tcptransport, h2actortransport, h2transportcmd, h2trread, h2trwrite, h2trclose, h2transportreply, h2trreadres, h2trwriteres, h2trcloseres, h2frame, h2framedecoderes, h2frameok, h2frameneedmore, h2frameerr, hpackintres, hpackintok, hpackinterr, hpackctx, hpackdecoderes, hpackok, hpackerr, h2reqmap, h2respmap, h2result, h2ok, h2streamreset, h2goawayerr, h2err, h2client, h2streamhandle, h2server, make-h2frame, h2frame-ftype, h2frame-flags, h2frame-stream-id, h2frame-payload, h2streamhandle-stream-id, hpackctx-entries, hpackctx-size, hpackctx-max-size, acr-h2-preface, acr-h2-encode-frame, acr-h2-decode-frame, acr-h2-frame-settings, acr-h2-frame-settings-ack, acr-h2-frame-ping, acr-h2-frame-goaway, acr-h2-frame-rst-stream, acr-h2-frame-window-update, acr-h2-hpack-int-encode, acr-h2-hpack-int-decode, acr-h2-huffman-encode, acr-h2-huffman-decode, acr-h2-hpack-new, acr-h2-hpack-set-max-size, acr-h2-hpack-set-proto-max, acr-h2-hpack-encode, acr-h2-hpack-decode, acr-h2-tcp-transport, acr-h2-make-transport, acr-h2-response, acr-h2-req-method, acr-h2-req-path, acr-h2-req-scheme, acr-h2-req-authority, acr-h2-req-headers, acr-h2-req-body, acr-h2-req-trailers, acr-h2-default-max-body, acr-h2-max-header-list, acr-h2-max-conn-buffer, acr-h2-max-pending-ctl, acr-h2-max-ctl-frames, acr-h2-reader-window, acr-h2-resp-status, acr-h2-resp-headers, acr-h2-resp-body, acr-h2-serve-transport, acr-h2-serve-transport-opts, acr-h2-start, acr-h2-start-opts, acr-h2-serve, acr-h2-port, acr-h2-stop, acr-h2-connect-transport, acr-h2-connect-transport-opts, acr-h2-connect, acr-h2-connect-opts, acr-h2-request, acr-h2-request-timeout, acr-h2-request-async, acr-h2-request-async-within, acr-h2-await, acr-h2-reset-stream, acr-h2-cancel-stream, acr-h2-ping, acr-h2-close

// import acr_net as net

// import acr_supervisor as sup

// import acr_h2_hpack as hp

// import acr_h2_conn

// Commands accepted by a pluggable custom transport actor (e.g. TLS 1.3 ALPN h2).
type H2TransportCmd interface {
	isH2TransportCmd()
}

type H2TrRead struct {
	ReplyTo AlPid[H2TransportReply]
	MaxBytes int64
	TimeoutMs int64
}

func (H2TrRead) isH2TransportCmd() {}

type H2TrWrite struct {
	ReplyTo AlPid[H2TransportReply]
	Data string
	TimeoutMs int64
}

func (H2TrWrite) isH2TransportCmd() {}

type H2TrClose struct {
	ReplyTo AlPid[H2TransportReply]
}

func (H2TrClose) isH2TransportCmd() {}

// Replies from a pluggable custom transport actor.
type H2TransportReply interface {
	isH2TransportReply()
}

type H2TrReadRes struct {
	From AlPid[H2TransportCmd]
	Data *string
}

func (H2TrReadRes) isH2TransportReply() {}

type H2TrWriteRes struct {
	From AlPid[H2TransportCmd]
	Wrote *int64
}

func (H2TrWriteRes) isH2TransportReply() {}

type H2TrCloseRes struct {
	From AlPid[H2TransportCmd]
	Ok bool
}

func (H2TrCloseRes) isH2TransportReply() {}

// Pluggable byte-stream transport (cleartext TCP h2c or full-duplex actor-backed TLS 1.3 ALPN h2).
type H2Transport interface {
	isH2Transport()
}

type H2TcpTransport struct {
	Fd int64
}

func (H2TcpTransport) isH2Transport() {}

type H2ActorTransport struct {
	Reader AlPid[H2TransportCmd]
	Writer AlPid[H2TransportCmd]
}

func (H2ActorTransport) isH2Transport() {}

// Decoded RFC 9113 HTTP/2 frame header and payload bytes (the record lives in lib/acr_h2_hpack.aln).
type H2Frame = hp.H2frame

// Build a decoded frame record from its type, flags, stream ID and payload.
func makeH2frame(ftype int64, flags int64, streamId int64, payload string) H2Frame {
	return hp.makeH2frame(ftype, flags, streamId, payload)
}

// Frame type byte of a decoded frame.
func h2frameFtype(f H2Frame) int64 {
	return hp.h2frameFtype(f)
}

// Flags byte of a decoded frame.
func h2frameFlags(f H2Frame) int64 {
	return hp.h2frameFlags(f)
}

// 31-bit stream identifier of a decoded frame.
func h2frameStreamId(f H2Frame) int64 {
	return hp.h2frameStreamId(f)
}

// Payload bytes of a decoded frame.
func h2framePayload(f H2Frame) string {
	return hp.h2framePayload(f)
}

// RFC 7541 HPACK dynamic table state with cached Huffman tables (the record lives in lib/acr_h2_hpack.aln).
type HpackCtx = hp.Hpackctx

// Dynamic table entries of an HPACK context, newest first.
func hpackctxEntries(c HpackCtx) []struct{ Head string; Tail string } {
	return hp.hpackctxEntries(c)
}

// Current RFC 7541 size of the dynamic table in bytes.
func hpackctxSize(c HpackCtx) int64 {
	return hp.hpackctxSize(c)
}

// Active maximum dynamic table size in bytes.
func hpackctxMaxSize(c HpackCtx) int64 {
	return hp.hpackctxMaxSize(c)
}

// Result of decoding and validating one RFC 9113 frame from a byte buffer.
type H2FrameDecodeRes interface {
	isH2FrameDecodeRes()
}

type H2FrameOk struct {
	Frame H2Frame
	Rest string
}

func (H2FrameOk) isH2FrameDecodeRes() {}

type H2FrameNeedMore struct{}

func (H2FrameNeedMore) isH2FrameDecodeRes() {}

type H2FrameErr struct {
	Code int64
	Detail string
}

func (H2FrameErr) isH2FrameDecodeRes() {}

// Result of decoding an HPACK prefix-coded integer (value and next byte offset).
type HpackIntRes interface {
	isHpackIntRes()
}

type HpackIntOk struct {
	Val int64
	NextPos int64
}

func (HpackIntOk) isHpackIntRes() {}

type HpackIntErr struct {
	Detail string
}

func (HpackIntErr) isHpackIntRes() {}

// Result of decoding an HPACK header block.
type HpackDecodeRes interface {
	isHpackDecodeRes()
}

type HpackOk struct {
	Headers []struct{ Head string; Tail string }
	Ctx HpackCtx
}

func (HpackOk) isHpackDecodeRes() {}

type HpackErr struct {
	Detail string
}

func (HpackErr) isHpackDecodeRes() {}

// HTTP/2 request record containing :method, :path, :scheme, :authority, :headers, :trailers, :body.
type H2ReqMap = map[any]any /* record {:authority string; :body string; :headers map[string]string; :method string; :path string; :scheme string; :trailers map[string]string} */

// HTTP/2 response record containing :status, :headers, :body.
type H2RespMap = map[any]any /* record {:body string; :headers map[string]string; :status int64} */

// Outcome of an HTTP/2 client request; trailers are kept apart from the initial response headers.
type H2Result interface {
	isH2Result()
}

type H2Ok struct {
	Status int64
	Headers map[string]string
	Body string
	StreamId int64
	Trailers map[string]string
}

func (H2Ok) isH2Result() {}

type H2StreamReset struct {
	StreamId int64
	ErrCode int64
}

func (H2StreamReset) isH2Result() {}

type H2GoAwayErr struct {
	LastStreamId int64
	ErrCode int64
	Debug string
}

func (H2GoAwayErr) isH2Result() {}

type H2Err struct {
	Detail string
}

func (H2Err) isH2Result() {}

// Replies sent from the client coordinator actor to callers.
type H2ClientReply interface {
	isH2ClientReply()
}

type H2StreamStarted struct {
	From AlPid[H2ClientCmd]
	Sid int64
}

func (H2StreamStarted) isH2ClientReply() {}

type H2StreamDone struct {
	From AlPid[H2ClientCmd]
	Sid int64
	Res H2Result
}

func (H2StreamDone) isH2ClientReply() {}

type H2PingStarted struct {
	From AlPid[H2ClientCmd]
	Token int64
}

func (H2PingStarted) isH2ClientReply() {}

type H2PingAns struct {
	From AlPid[H2ClientCmd]
	Token int64
	Opaque *string
}

func (H2PingAns) isH2ClientReply() {}

type H2ResetAns struct {
	From AlPid[H2ClientCmd]
	Ok bool
}

func (H2ResetAns) isH2ClientReply() {}

type H2CloseAns struct {
	From AlPid[H2ClientCmd]
	Ok bool
}

func (H2CloseAns) isH2ClientReply() {}

// Commands, writer events, and incoming frame events handled by the client coordinator actor.
type H2ClientCmd interface {
	isH2ClientCmd()
}

type H2CliReq struct {
	ReplyTo AlPid[H2ClientReply]
	Method string
	Path string
	Headers map[string]string
	Body string
}

func (H2CliReq) isH2ClientCmd() {}

type H2CliPing struct {
	ReplyTo AlPid[H2ClientReply]
	Opaque8 string
}

func (H2CliPing) isH2ClientCmd() {}

type H2CliPingCancel struct {
	Token int64
}

func (H2CliPingCancel) isH2ClientCmd() {}

type H2CliReset struct {
	ReplyTo AlPid[H2ClientReply]
	Sid int64
	ErrCode int64
}

func (H2CliReset) isH2ClientCmd() {}

type H2CliCancel struct {
	Sid int64
}

func (H2CliCancel) isH2ClientCmd() {}

type H2CliClose struct {
	ReplyTo AlPid[H2ClientReply]
}

func (H2CliClose) isH2ClientCmd() {}

type H2CliWriterEv struct {
	Sid int64
	Kind int64
}

func (H2CliWriterEv) isH2ClientCmd() {}

type H2CliCtlAck struct{}

func (H2CliCtlAck) isH2ClientCmd() {}

type H2CliInFrame struct {
	Frame H2Frame
}

func (H2CliInFrame) isH2ClientCmd() {}

type H2CliInErr struct {
	Code int64
	Detail string
}

func (H2CliInErr) isH2ClientCmd() {}

type H2CliInEof struct{}

func (H2CliInEof) isH2ClientCmd() {}

// Per-stream client receive assembly state (clen is -1 when no content-length was received).
type H2CliStream struct {
	ReplyTo AlPid[H2ClientReply]
	Method string
	Status int64
	Headers map[string]string
	BodyChunks []string
	RecvBytes int64
	Clen int64
	RecvWin int64
	RecvConsumed int64
	HeadersDone bool
	Interim int64
}

func makeH2clistream(replyTo AlPid[H2ClientReply], method string, status int64, headers map[string]string, bodyChunks []string, recvBytes int64, clen int64, recvWin int64, recvConsumed int64, headersDone bool, interim int64) H2CliStream {
	return H2CliStream{ReplyTo: replyTo, Method: method, Status: status, Headers: headers, BodyChunks: bodyChunks, RecvBytes: recvBytes, Clen: clen, RecvWin: recvWin, RecvConsumed: recvConsumed, HeadersDone: headersDone, Interim: interim}
}

// A client request with an assigned stream ID waiting for a peer MAX_CONCURRENT_STREAMS slot.
type H2CliQueued struct {
	Sid int64
	ReplyTo AlPid[H2ClientReply]
	Method string
	Path string
	Headers map[string]string
	Body string
}

func makeH2cliqueued(sid int64, replyTo AlPid[H2ClientReply], method string, path string, headers map[string]string, body string) H2CliQueued {
	return H2CliQueued{Sid: sid, ReplyTo: replyTo, Method: method, Path: path, Headers: headers, Body: body}
}

// Outstanding client PING keyed by opaque payload; a nil reply-to marks a timed-out (stale) waiter.
type H2PingWait struct {
	Token int64
	ReplyTo *AlPid[H2ClientReply]
}

func makeH2pingwait(token int64, replyTo *AlPid[H2ClientReply]) H2PingWait {
	return H2PingWait{Token: token, ReplyTo: replyTo}
}

// Complete client coordinator state threaded through its actor loop; ctl-pending counts control
// replies handed to the writer but not yet flushed, ctl-recv counts PING/SETTINGS frames received,
// and rd-consumed counts frames awaiting a reader credit refill.
type H2CliState struct {
	Writer AlPid[H2writercmd]
	Reader AlPid[H2readermsg]
	Authority string
	Scheme string
	NextSid int64
	LastSent int64
	Hpack HpackCtx
	Streams map[int64]H2CliStream
	Queue []H2CliQueued
	Pings map[string]H2PingWait
	PingSeq int64
	ContSid int64
	ContChunks []string
	ContEs bool
	ConnWin int64
	ConnConsumed int64
	PeerInitWin int64
	PeerMaxFrame int64
	PeerHdrTbl int64
	PeerMaxStreams int64
	GotSettings bool
	GoawayRecvd bool
	MaxBody int64
	CtlPending int64
	CtlRecv int64
	RdConsumed int64
}

func makeH2clistate(writer AlPid[H2writercmd], reader AlPid[H2readermsg], authority string, scheme string, nextSid int64, lastSent int64, hpack HpackCtx, streams map[int64]H2CliStream, queue []H2CliQueued, pings map[string]H2PingWait, pingSeq int64, contSid int64, contChunks []string, contEs bool, connWin int64, connConsumed int64, peerInitWin int64, peerMaxFrame int64, peerHdrTbl int64, peerMaxStreams int64, gotSettings bool, goawayRecvd bool, maxBody int64, ctlPending int64, ctlRecv int64, rdConsumed int64) H2CliState {
	return H2CliState{Writer: writer, Reader: reader, Authority: authority, Scheme: scheme, NextSid: nextSid, LastSent: lastSent, Hpack: hpack, Streams: streams, Queue: queue, Pings: pings, PingSeq: pingSeq, ContSid: contSid, ContChunks: contChunks, ContEs: contEs, ConnWin: connWin, ConnConsumed: connConsumed, PeerInitWin: peerInitWin, PeerMaxFrame: peerMaxFrame, PeerHdrTbl: peerHdrTbl, PeerMaxStreams: peerMaxStreams, GotSettings: gotSettings, GoawayRecvd: goawayRecvd, MaxBody: maxBody, CtlPending: ctlPending, CtlRecv: ctlRecv, RdConsumed: rdConsumed}
}

// Handle to a multiplexed HTTP/2 client connection.
type H2Client struct {
	Coord AlPid[H2ClientCmd]
	Authority string
	Scheme string
}

func makeH2client(coord AlPid[H2ClientCmd], authority string, scheme string) H2Client {
	return H2Client{Coord: coord, Authority: authority, Scheme: scheme}
}

// Handle to an in-flight asynchronous HTTP/2 client stream.
type H2StreamHandle struct {
	StreamId int64
	Coord AlPid[H2ClientCmd]
}

func makeH2streamhandle(streamId int64, coord AlPid[H2ClientCmd]) H2StreamHandle {
	return H2StreamHandle{StreamId: streamId, Coord: coord}
}

// Running multiplexed HTTP/2 server handle.
type H2Server struct {
	Lfd int64
	Port int64
	Mgr AlPid[H2srvmgrmsg]
}

func makeH2server(lfd int64, port int64, mgr AlPid[H2srvmgrmsg]) H2Server {
	return H2Server{Lfd: lfd, Port: port, Mgr: mgr}
}

// Writer actor state: open-stream send windows (swins doubles as the set of streams the writer
// may still send on), pending DATA, and the coordinator to notify when a stream ends or resets.
type H2WState struct {
	Tr H2Transport
	Hpack HpackCtx
	ConnWin int64
	PeerInitWin int64
	MaxFrame int64
	Swins map[int64]int64
	Pending []H2pendingdata
	Closed bool
	SrvOwner *AlPid[H2srvcoordmsg]
	CliOwner *AlPid[H2ClientCmd]
	Out H2outbuf
	Rcache *H2resphpcache
}

func makeH2wstate(tr H2Transport, hpack HpackCtx, connWin int64, peerInitWin int64, maxFrame int64, swins map[int64]int64, pending []H2pendingdata, closed bool, srvOwner *AlPid[H2srvcoordmsg], cliOwner *AlPid[H2ClientCmd], out H2outbuf, rcache *H2resphpcache) H2WState {
	return H2WState{Tr: tr, Hpack: hpack, ConnWin: connWin, PeerInitWin: peerInitWin, MaxFrame: maxFrame, Swins: swins, Pending: pending, Closed: closed, SrvOwner: srvOwner, CliOwner: cliOwner, Out: out, Rcache: rcache}
}

// Result of one round-robin pass draining pending outbound DATA frames.
type DrainPassRes struct {
	Ws H2WState
	Progressed bool
}

func makeDrainpassres(ws H2WState, progressed bool) DrainPassRes {
	return DrainPassRes{Ws: ws, Progressed: progressed}
}

// Return the 24-byte RFC 9113 client connection preface.
func acrH2Preface() string {
	return hp.acrH2Preface()
}

// Encode one RFC 9113 frame with 9-byte header (24-bit len, 8-bit type, 8-bit flags, 31-bit stream ID).
func acrH2EncodeFrame(ftype int64, flags int64, streamId int64, payload string) string {
	return hp.acrH2EncodeFrame(ftype, flags, streamId, payload)
}

// Decode and validate one RFC 9113 frame from buf, enforcing max-frame-size.
func acrH2DecodeFrame(buf string, maxFrameSize int64) H2FrameDecodeRes {
	blen := alLen(buf)
	if (blen < 9) {
		return H2FrameNeedMore{}
	} else {
		plen := hp.readU24Be(buf, 0)
		ftype := alAt(buf, 3)
		flags := alAt(buf, 4)
		sid := hp.readU31Be(buf, 5)
		if (plen > maxFrameSize) {
			return H2FrameErr{Code: 6, Detail: "frame length exceeds SETTINGS_MAX_FRAME_SIZE"}
		} else if (blen < alWrap((9 + plen))) {
			return H2FrameNeedMore{}
		} else {
			payload := alSub(buf, 9, alWrap((9 + plen)))
			rest := func() any { if (blen == alWrap((9 + plen))) { return "" }; return alSub(buf, alWrap((9 + plen)), blen) }()
			frame := makeH2frame(ftype, flags, sid, payload)
			__xar_t18_tmp933 := hp.validateH2Frame(frame)
			if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
				return H2FrameOk{Frame: frame, Rest: rest}
			} else {
				verr := __xar_t18_tmp933
				return H2FrameErr{Code: alHead(verr), Detail: alTail(verr)}
			}
		}
	}
}

// Build a SETTINGS frame from a list of (setting-id . value) pairs.
func acrH2FrameSettings(pairs []struct{ Head int64; Tail int64 }) string {
	return hp.acrH2FrameSettings(pairs)
}

// Build an empty SETTINGS ACK frame.
func acrH2FrameSettingsAck() string {
	return hp.acrH2FrameSettingsAck()
}

// Build a PING (ack=nil) or PING ACK (ack=t) frame with an 8-byte opaque payload.
func acrH2FramePing(opaque8 string, ack bool) string {
	return hp.acrH2FramePing(opaque8, ack)
}

// Build a GOAWAY frame carrying last-stream-id, error-code, and optional debug bytes.
func acrH2FrameGoaway(lastSid int64, errCode int64, debug string) string {
	return hp.acrH2FrameGoaway(lastSid, errCode, debug)
}

// Build a RST_STREAM frame for stream-id with a 32-bit error code.
func acrH2FrameRstStream(sid int64, errCode int64) string {
	return hp.acrH2FrameRstStream(sid, errCode)
}

// Build a WINDOW_UPDATE frame for stream-id (0 for connection) with a 31-bit increment.
func acrH2FrameWindowUpdate(sid int64, inc int64) string {
	return hp.acrH2FrameWindowUpdate(sid, inc)
}

// Encode non-negative integer val using RFC 7541 N-bit prefix coding ORed with prefix-bits.
func acrH2HpackIntEncode(val int64, prefixBits int64, n int64) string {
	return hp.acrH2HpackIntEncode(val, prefixBits, n)
}

// Encode s using RFC 7541 Appendix B Huffman coding.
func acrH2HuffmanEncode(s string) string {
	return hp.acrH2HuffmanEncode(s)
}

// Decode an RFC 7541 Appendix B Huffman-encoded byte string, returning nil on invalid code or padding.
func acrH2HuffmanDecode(s string) *string {
	return hp.acrH2HuffmanDecode(s)
}

// Construct a fresh HPACK context with the given initial and protocol max dynamic table size.
func acrH2HpackNew(maxTableSize int64) HpackCtx {
	return hp.acrH2HpackNew(maxTableSize)
}

// Update the HPACK context's active max dynamic table size, evicting entries as needed.
func acrH2HpackSetMaxSize(ctx HpackCtx, newMax int64) HpackCtx {
	return hp.acrH2HpackSetMaxSize(ctx, newMax)
}

// Apply a peer SETTINGS_HEADER_TABLE_SIZE to an encoder context; a shrink evicts entries and
// queues the RFC 7541 Section 4.2 dynamic table size update for the next header block.
func acrH2HpackSetProtoMax(ctx HpackCtx, protoMax int64) HpackCtx {
	return hp.acrH2HpackSetProtoMax(ctx, protoMax)
}

// Encode a list of (name . value) header pairs into an HPACK header block, returning (cons wire ctx).
func acrH2HpackEncode(ctx HpackCtx, headers []struct{ Head string; Tail string }, useHuffman bool) struct{ Head string; Tail HpackCtx } {
	return hp.acrH2HpackEncode(ctx, headers, useHuffman)
}

// Decoded header list bound (RFC 7541 Section 4.1 sizes: name + value + 32 per field). Indexed
// references to one large dynamic entry would otherwise expand a 256 KiB block into gigabytes of
// repeated fields (an HPACK bomb), so decoding fails closed past this many bytes.
func acrH2MaxHeaderList() int64 {
	return hp.acrH2MaxHeaderList()
}

// Decode an RFC 7541 N-bit prefix-coded integer from s starting at pos.
func acrH2HpackIntDecode(s string, pos int64, n int64) HpackIntRes {
	_ = hp.hpackIntDecode(s, pos, n)
	if false {
		return HpackIntOk{Val: v, NextPos: p}
	}
	if false {
		return HpackIntErr{Detail: d}
	}
	panic("non-exhaustive")
}

// Decode an RFC 7541 HPACK header block, returning HpackOk(headers, updated-ctx) or HpackErr.
func acrH2HpackDecode(ctx HpackCtx, block string) HpackDecodeRes {
	_ = hp.hpackDecodeBlock(ctx, block)
	if false {
		return HpackOk{Headers: hs, Ctx: c}
	}
	if false {
		return HpackErr{Detail: d}
	}
	panic("non-exhaustive")
}

// Wrap a lib/acr_net.aln TCP socket descriptor in a pluggable H2Transport.
func acrH2TcpTransport(fd int64) H2Transport {
	return H2TcpTransport{Fd: fd}
}

// Actor loop backing a closure-based pluggable H2Transport; only the owns-close actor invokes cfn
// so the underlying descriptor is closed exactly once.
// The !e parameter publishes the closures' capabilities, so each call is statically effect-checked.
// local
// !caps: (!io !actors !e)
func h2ClosureTrLoop(rfn func(int64, int64) *string, wfn func(string, int64) *int64, cfn func() bool, ownsClose bool) AlSym {
	tself := self()
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(H2TrRead); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		maxBytes := __xar_v.MaxBytes
		_ = maxBytes
		timeoutMs := __xar_v.TimeoutMs
		_ = timeoutMs
		send(replyTo, H2TrReadRes{From: tself, Data: rfn(maxBytes, timeoutMs)})
		return h2ClosureTrLoop(rfn, wfn, cfn, ownsClose)
	}
	if __xar_v, ok := __xar_msg.(H2TrWrite); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		data := __xar_v.Data
		_ = data
		timeoutMs := __xar_v.TimeoutMs
		_ = timeoutMs
		send(replyTo, H2TrWriteRes{From: tself, Wrote: wfn(data, timeoutMs)})
		return h2ClosureTrLoop(rfn, wfn, cfn, ownsClose)
	}
	if __xar_v, ok := __xar_msg.(H2TrClose); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		send(
			replyTo,
			H2TrCloseRes{From: tself, Ok: func() any { if alTruthy(ownsClose) { return cfn() }; return true }()},
		)
		return alSym("closed")
	}
	panic("non-exhaustive")
}

// Construct a full-duplex pluggable H2Transport from read, write, and close closures (e.g. TLS 1.3 ALPN h2).
// !caps: (!io !actors !e)
func acrH2MakeTransport(rfn func(int64, int64) *string, wfn func(string, int64) *int64, cfn func() bool) H2Transport {
	rActor := spawn(
		func() any {
			return h2ClosureTrLoop(rfn, wfn, cfn, nil)
		},
		nil,
	)
	wActor := spawn(
		func() any {
			return h2ClosureTrLoop(rfn, wfn, cfn, true)
		},
		nil,
	)
	return H2ActorTransport{Reader: rActor, Writer: wActor}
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

// Clamp a millisecond timeout to [0, 86400000] so adding 5000 ms never overflows 61-bit fixnums.
// local
func h2ClampTmo(ms int64) int64 {
	if (ms <= 0) {
		return 0
	} else if (ms > 86400000) {
		return 86400000
	} else {
		return ms
	}
}

// Wait up to rem-ms for H2TrWriteRes from writer, fast-failing if writer exits (zero leaked monitors).
// local
// !caps: !actors
func trAwaitWrite(writer AlPid[H2TransportCmd], slice int64, rem int64) *int64 {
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
			return alCons(nil, nil)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(H2TrWriteRes); ok {
				from := __xar_v.From
				_ = from
				wrote := __xar_v.Wrote
				_ = wrote
				if alEqual(from, writer) {
					return alCons(true, wrote)
				}
			}
			return nil
		}
	}()
	if alTruthy(alHead(got)) {
		return alTail(got)
	} else if (alWrap((rem - w)) <= 0) {
		return nil
	} else if alTruthy(__acr_rt_pid_alive(writer)) {
		return trAwaitWrite(
			writer,
			func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 500 }(),
			alWrap((rem - w)),
		)
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(H2TrWriteRes); ok {
				from := __xar_v.From
				_ = from
				wrote := __xar_v.Wrote
				_ = wrote
				if alEqual(from, writer) {
					return wrote
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Perform one read on H2Transport tr; a negative timeout-ms waits indefinitely (idle connections).
// local
// !caps: (!io !actors)
func transportRead(tr H2Transport, maxBytes int64, timeoutMs int64) *string {
	__xar_m := tr
	if __xar_v, ok := __xar_m.(H2TcpTransport); ok {
		fd := __xar_v.Fd
		_ = fd
		return net.acrTcpReadOpt(fd, maxBytes, timeoutMs)
	}
	if __xar_v, ok := __xar_m.(H2ActorTransport); ok {
		reader := __xar_v.Reader
		_ = reader
		_writer := __xar_v.Writer
		_ = _writer
		if (!alTruthy(__acr_rt_pid_alive(reader))) {
			return nil
		} else {
			send(reader, H2TrRead{ReplyTo: self(), MaxBytes: maxBytes, TimeoutMs: timeoutMs})
			if (timeoutMs < 0) {
				__xar_msg := alRecv() // recv-match
				if __xar_v_2, ok := __xar_msg.(H2TrReadRes); ok {
					from := __xar_v_2.From
					_ = from
					data := __xar_v_2.Data
					_ = data
					if alEqual(from, reader) {
						return data
					}
				}
				if (alIsPair(__xar_msg) &&
					(alHead(__xar_msg) == alSym("down")) &&
					(alIsPair(alTail(__xar_msg)) &&
						(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
					p := alHead(alTail(__xar_msg))
					_ = p
					if alEqual(p, reader) {
						return nil
					}
				}
				panic("non-exhaustive")
			} else {
				__xar_msg := alRecvTimeout(alWrap((h2ClampTmo(timeoutMs) + 5000))) // recv-match
				if __xar_msg == nil {
					return nil
				} else {
					__xar_m_2 := alAt(__xar_msg, 1)
					if __xar_v_2, ok := __xar_m_2.(H2TrReadRes); ok {
						from := __xar_v_2.From
						_ = from
						data := __xar_v_2.Data
						_ = data
						if alEqual(from, reader) {
							return data
						}
					}
					if (alIsPair(__xar_m_2) &&
						(alHead(__xar_m_2) == alSym("down")) &&
						(alIsPair(alTail(__xar_m_2)) &&
							(alIsPair(alTail(alTail(__xar_m_2))) && (alTail(alTail(alTail(__xar_m_2))) == nil)))) {
						p := alHead(alTail(__xar_m_2))
						_ = p
						if alEqual(p, reader) {
							return nil
						}
					}
					panic("non-exhaustive")
				}
			}
		}
	}
	panic("non-exhaustive")
}

// Monitor an actor-backed transport's read actor so close wakes an indefinitely blocked frame reader.
// local
// !caps: !actors
func transportWatch(tr H2Transport) bool {
	__xar_m := tr
	if __xar_v, ok := __xar_m.(H2ActorTransport); ok {
		reader := __xar_v.Reader
		_ = reader
		_writer := __xar_v.Writer
		_ = _writer
		monitor(reader)
		return true
	}
	return nil
}

// Perform one write on H2Transport tr, fast-failing if an actor-backed writer already exited.
// local
// !caps: (!io !actors)
func transportWrite(tr H2Transport, data string, timeoutMs int64) *int64 {
	__xar_m := tr
	if __xar_v, ok := __xar_m.(H2TcpTransport); ok {
		fd := __xar_v.Fd
		_ = fd
		return net.acrTcpWriteOpt(fd, data, timeoutMs)
	}
	if __xar_v, ok := __xar_m.(H2ActorTransport); ok {
		_reader := __xar_v.Reader
		_ = _reader
		writer := __xar_v.Writer
		_ = writer
		if (!alTruthy(__acr_rt_pid_alive(writer))) {
			return nil
		} else {
			send(writer, H2TrWrite{ReplyTo: self(), Data: data, TimeoutMs: timeoutMs})
			return trAwaitWrite(writer, 25, alWrap((h2ClampTmo(timeoutMs) + 5000)))
		}
	}
	panic("non-exhaustive")
}

// Close H2Transport tr within tmo-ms, monitoring actor writer so an already-exited writer never stalls.
// local
// !caps: (!io !actors)
func transportClose(tr H2Transport, tmoMs int64) bool {
	__xar_m := tr
	if __xar_v, ok := __xar_m.(H2TcpTransport); ok {
		fd := __xar_v.Fd
		_ = fd
		return net.acrTcpClose(fd)
	}
	if __xar_v, ok := __xar_m.(H2ActorTransport); ok {
		reader := __xar_v.Reader
		_ = reader
		writer := __xar_v.Writer
		_ = writer
		me := self()
		wait := func() any { if (tmoMs > 0) { return tmoMs }; return 0 }()
		monitor(writer)
		send(writer, H2TrClose{ReplyTo: me})
		ok := func() any {
			__xar_msg := alRecvTimeout(wait) // recv-match
			if __xar_msg == nil {
				return nil
			} else {
				__xar_m_2 := alAt(__xar_msg, 1)
				if __xar_v_2, ok := __xar_m_2.(H2TrCloseRes); ok {
					from := __xar_v_2.From
					_ = from
					res := __xar_v_2.Ok
					_ = res
					if alEqual(from, writer) {
						return res
					}
				}
				if (alIsPair(__xar_m_2) &&
					(alHead(__xar_m_2) == alSym("down")) &&
					(alIsPair(alTail(__xar_m_2)) &&
						(alIsPair(alTail(alTail(__xar_m_2))) && (alTail(alTail(alTail(__xar_m_2))) == nil)))) {
					p := alHead(alTail(__xar_m_2))
					_ = p
					if alEqual(p, writer) {
						return nil
					}
				}
				return nil
			}
		}()
		send(reader, H2TrClose{ReplyTo: me})
		return ok
	}
	panic("non-exhaustive")
}

// Write all bytes of data to tr, returning t on full write or nil on error/EOF.
// local
// !caps: (!io !actors)
func transportWriteAll(tr H2Transport, data string, timeoutMs int64) bool {
	n := alLen(data)
	if (n == 0) {
		return true
	} else {
		__xar_t18_tmp933 := transportWrite(tr, data, timeoutMs)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
			return nil
		} else {
			wrote := __xar_t18_tmp933
			if (wrote <= 0) {
				return nil
			} else if (wrote >= n) {
				return true
			} else {
				return transportWriteAll(tr, alSub(data, wrote, n), timeoutMs)
			}
		}
	}
}

// Gather short transport reads without recopying the accumulated prefix or unread tail on every read.
// local
// !caps: (!io !actors)
func transportReadMore(tr H2Transport, rem int64, timeoutMs int64, chunks []string) H2exactres {
	__xar_t18_tmp933 := transportRead(tr, hp.fxMax(4096, rem), timeoutMs)
	if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
		return h2exacteof()
	} else {
		chunk := __xar_t18_tmp933
		n := alLen(chunk)
		if (n == 0) {
			return h2exacteof()
		} else if (n < rem) {
			return transportReadMore(tr, alWrap((rem - n)), timeoutMs, alCons(chunk, chunks))
		} else {
			last := func() any { if (n == rem) { return chunk }; return alSub(chunk, 0, rem) }()
			return h2exactok(
				func() any { if (chunks == nil) { return last }; return bytesConcat(reverse(alCons(last, chunks))) }(),
				func() any { if (n == rem) { return "" }; return chunk }(),
				func() any { if (n == rem) { return 0 }; return rem }(),
			)
		}
	}
}

// Read exactly need bytes from buf[off..) then tr, advancing off in place with zero O(N^2) tail copying.
// local
// !caps: (!io !actors)
func transportReadExact(tr H2Transport, buf string, off int64, need int64, timeoutMs int64) H2exactres {
	blen := alLen(buf)
	avail := alWrap((blen - off))
	if (need == 0) {
		return h2exactok("", buf, off)
	} else if (avail == need) {
		return h2exactok(func() any { if (off == 0) { return buf }; return alSub(buf, off, blen) }(), "", 0)
	} else if (avail > need) {
		return h2exactok(alSub(buf, off, alWrap((off + need))), buf, alWrap((off + need)))
	} else {
		return transportReadMore(
			tr,
			alWrap((need - avail)),
			timeoutMs,
			func() any { if (avail == 0) { return nil }; return []any{func() any { if (off == 0) { return buf }; return alSub(buf, off, blen) }()} }(),
		)
	}
}

// Build a typed HTTP/2 response record with :status, :headers, and :body.
func acrH2Response(status int64, headers map[string]string, body string) H2RespMap {
	return map[any]any{alSym(":status"): status, alSym(":headers"): headers, alSym(":body"): body}
}

// Return the :method string from an HTTP/2 request record.
func acrH2ReqMethod(req H2ReqMap) string {
	__xar_t18_tmp933 := req
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp933) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp933, alSym(":method"))) {
		m := func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp933, alSym(":method")))
		return m
	} else {
		panic("Match failure")
	}
}

// Return the :path string from an HTTP/2 request record.
func acrH2ReqPath(req H2ReqMap) string {
	__xar_t18_tmp933 := req
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp933) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp933, alSym(":path"))) {
		p := func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp933, alSym(":path")))
		return p
	} else {
		panic("Match failure")
	}
}

// Return the :scheme string from an HTTP/2 request record.
func acrH2ReqScheme(req H2ReqMap) string {
	__xar_t18_tmp933 := req
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp933) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp933, alSym(":scheme"))) {
		s := func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp933, alSym(":scheme")))
		return s
	} else {
		panic("Match failure")
	}
}

// Return the :authority string from an HTTP/2 request record.
func acrH2ReqAuthority(req H2ReqMap) string {
	__xar_t18_tmp933 := req
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp933) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp933, alSym(":authority"))) {
		a := func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp933, alSym(":authority")))
		return a
	} else {
		panic("Match failure")
	}
}

// Return the :headers map from an HTTP/2 request record.
func acrH2ReqHeaders(req H2ReqMap) map[string]string {
	__xar_t18_tmp933 := req
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp933) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp933, alSym(":headers"))) {
		h := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp933, alSym(":headers"))
		return h
	} else {
		panic("Match failure")
	}
}

// Return the :body string from an HTTP/2 request record.
func acrH2ReqBody(req H2ReqMap) string {
	__xar_t18_tmp933 := req
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp933) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp933, alSym(":body"))) {
		b := func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp933, alSym(":body")))
		return b
	} else {
		panic("Match failure")
	}
}

// Return the :status code from an HTTP/2 response record.
func acrH2RespStatus(resp H2RespMap) int64 {
	__xar_t18_tmp933 := resp
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp933) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp933, alSym(":status"))) {
		s := alNarrow[int64](func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp933, alSym(":status")))
		return s
	} else {
		panic("Match failure")
	}
}

// Return the :headers map from an HTTP/2 response record.
func acrH2RespHeaders(resp H2RespMap) map[string]string {
	__xar_t18_tmp933 := resp
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp933) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp933, alSym(":headers"))) {
		h := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp933, alSym(":headers"))
		return h
	} else {
		panic("Match failure")
	}
}

// Return the :body string from an HTTP/2 response record.
func acrH2RespBody(resp H2RespMap) string {
	__xar_t18_tmp933 := resp
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp933) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp933, alSym(":body"))) {
		b := func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp933, alSym(":body")))
		return b
	} else {
		panic("Match failure")
	}
}

// Return the request trailer fields (kept apart from :headers so trailers never override them).
func acrH2ReqTrailers(req H2ReqMap) map[string]string {
	__xar_t18_tmp933 := req
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp933) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp933, alSym(":trailers"))) {
		tr := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp933, alSym(":trailers"))
		return tr
	} else {
		panic("Match failure")
	}
}

// Build an HTTP/2 request record from decoded pseudo-headers, regular headers, trailers, and body.
// local
func makeReqMap(method string, path string, scheme string, authority string, headers map[string]string, trailers map[string]string, body string) H2ReqMap {
	return map[any]any{
		alSym(":method"): method,
		alSym(":path"): path,
		alSym(":scheme"): scheme,
		alSym(":authority"): authority,
		alSym(":headers"): headers,
		alSym(":trailers"): trailers,
		alSym(":body"): body,
	}
}

// Return the default receive body bound (16 MiB) applied by servers and clients.
func acrH2DefaultMaxBody() int64 {
	return hp.acrH2DefaultMaxBody()
}

// Aggregate request-body bytes one connection may buffer across all of its streams before the server
// withholds connection-level WINDOW_UPDATE credit (16 MiB), so unread uploads cannot grow unbounded.
func acrH2MaxConnBuffer() int64 {
	return hp.acrH2MaxConnBuffer()
}

// Control replies (PING ACK / SETTINGS ACK) a coordinator may hand to its writer before the writer
// has flushed them. Past this the peer is flooding faster than the socket drains: GOAWAY
// ENHANCE_YOUR_CALM (0x0b) and close instead of queueing without bound.
func acrH2MaxPendingCtl() int64 {
	return hp.acrH2MaxPendingCtl()
}

// PING and SETTINGS frames one connection may send in total; a keep-alive peer needs a handful, so a
// flood past this earns GOAWAY ENHANCE_YOUR_CALM even when it drains every answer.
func acrH2MaxCtlFrames() int64 {
	return hp.acrH2MaxCtlFrames()
}

// Frames a reader actor may push to its coordinator before waiting for credit, and the batch size the
// coordinator refills after consuming. The window bounds the coordinator's mailbox under any flood.
func acrH2ReaderWindow() int64 {
	return hp.acrH2ReaderWindow()
}

// Emit an HPACK header block split across contiguous HEADERS and CONTINUATION frames per peer-max-frame.
// local
// !caps: (!io !actors)
func writeHeaderBlock(ws H2WState, sid int64, hblock string, off int64, endStream bool, first bool) H2WState {
	hlen := alLen(hblock)
	take := hp.fxMin(alWrap((hlen - off)), h2wstateMaxFrame(ws))
	isLast := (alWrap((off + take)) >= hlen)
	fEs := func() any { if (alTruthy(first) && alTruthy(endStream)) { return 1 }; return 0 }()
	fEh := func() any { if alTruthy(isLast) { return 4 }; return 0 }()
	seg := func() any { if ((off == 0) && alTruthy(isLast)) { return hblock }; return alSub(hblock, off, alWrap((off + take))) }()
	ws1 := writerWrite(
		ws,
		acrH2EncodeFrame(
			func() any { if alTruthy(first) { return 1 }; return 9 }(),
			(fEs | fEh),
			sid,
			seg,
		),
	)
	if (alTruthy(isLast) || alTruthy(h2wstateClosed(ws1))) {
		return ws1
	} else {
		return writeHeaderBlock(ws1, sid, hblock, alWrap((off + take)), endStream, nil)
	}
}

// Queue a coordinator event behind the frames already batched, so it is only reported once they
// have actually reached the transport.
// local
func writerDefer(ws H2WState, ev int64) H2WState {
	return h2wstateWithOut(ws, outbufDefer(h2wstateOut(ws), ev))
}

// Report to the owning coordinator that the writer finished sending (kind 0) or reset (kind 1) sid.
// local
func writerNotify(ws H2WState, sid int64, kind int64) H2WState {
	return writerDefer(ws, alWrap((alWrap((sid * 2)) + kind)))
}

// Report that one control reply left the writer, returning its credit to the coordinator.
// local
func writerCtlAck(ws H2WState) H2WState {
	return writerDefer(ws, -1)
}

// Deliver deferred coordinator events in the order they were queued.
// local
// !caps: !actors
func writerEmitEvs(ws H2WState, evs []int64) bool {
	if (evs == nil) {
		return true
	} else {
		so := h2wstateSrvOwner(ws)
		co := h2wstateCliOwner(ws)
		ev := alHead(evs)
		if (ev < 0) {
			{
				__xar_t18_tmp933 := so
				if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
					_ = nil
				} else {
					s := __xar_t18_tmp933
					send(s, h2srvctlack())
				}
			}
			__xar_t18_tmp933 := co
			if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
				_ = nil
			} else {
				c := __xar_t18_tmp933
				send(c, H2CliCtlAck{})
			}
		} else {
			{
				__xar_t18_tmp933 := so
				if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
					_ = nil
				} else {
					s := __xar_t18_tmp933
					send(s, h2srvwriterev(alWrap(alDiv(ev, 2)), (ev & 1)))
				}
			}
			__xar_t18_tmp933 := co
			if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
				_ = nil
			} else {
				c := __xar_t18_tmp933
				send(c, H2CliWriterEv{Sid: alWrap(alDiv(ev, 2)), Kind: (ev & 1)})
			}
		}
		return writerEmitEvs(ws, alTail(evs))
	}
}

// Close the transport exactly once (waking the reader) and drop all send state and unsent bytes;
// deferred events stay queued so every coordinator waiter is still answered.
// local
// !caps: (!io !actors)
func writerFail(ws H2WState) H2WState {
	if alTruthy(h2wstateClosed(ws)) {
		return ws
	} else {
		transportClose(h2wstateTr(ws), 5000)
		return h2wstateWithOut(
			h2wstateWithClosed(h2wstateWithPending(h2wstateWithSwins(ws, map[any]any{}), nil), true),
			outbufDropBytes(h2wstateOut(ws)),
		)
	}
}

// Hand the whole batch to ONE transport write (a single TLS record / sendto when it fits), then
// release its deferred events; server events batch into one H2SrvWriterEvs message to cut lock contention.
// local
// !caps: (!io !actors)
func writerFlush(ws H2WState, tmo int64) H2WState {
	ob := h2wstateOut(ws)
	ok := alOr(
		h2wstateClosed(ws),
		func() any {
			return alOr(
				(h2outbufBytes(ob) == 0),
				func() any {
					return transportWriteAll(h2wstateTr(ws), outbufWire(ob), tmo)
				},
			)
		},
	)
	ws1 := func() any { if alTruthy(ok) { return ws }; return writerFail(ws) }()
	evs := h2outbufEvs(ob)
	so := h2wstateSrvOwner(ws1)
	if ((!(so == nil)) && (!(evs == nil)) && (h2wstateCliOwner(ws1) == nil)) {
		send(so, h2srvwriterevs(reverse(evs)))
	} else {
		writerEmitEvs(ws1, reverse(evs))
	}
	return h2wstateWithOut(ws1, outbufNew())
}

// Flush queued wire bytes and close the transport, returning t iff BOTH flush and transport close succeeded.
// local
// !caps: (!io !actors)
func writerFlushAndClose(ws H2WState, tmo int64) bool {
	ws1 := writerFlush(ws, tmo)
	flushOk := (!alTruthy(h2wstateClosed(ws1)))
	closeOk := func() any { if alTruthy(flushOk) { return transportClose(h2wstateTr(ws1), tmo) }; return nil }()
	return (alTruthy(flushOk) && alTruthy(closeOk))
}

// Flush everything still batched, then close the transport.
// local
// !caps: (!io !actors)
func writerClose(ws H2WState, tmo int64) H2WState {
	return writerFail(writerFlush(ws, tmo))
}

// Per-write batch cap: one 16 KiB TLS plaintext record for actor-backed (TLS) transports, 64 KiB
// for cleartext h2c sockets.
// local
func writerCap(ws H2WState) int64 {
	__xar_m := h2wstateTr(ws)
	if __xar_v, ok := __xar_m.(H2TcpTransport); ok {
		_fd := __xar_v.Fd
		_ = _fd
		return 65536
	}
	return 16384
}

// Append wire bytes to the outbound batch unless already closed; a frame that would overflow the cap
// flushes the batch first, and a full batch is flushed at once, so wire order is always preserved.
// local
// !caps: (!io !actors)
func writerWrite(ws H2WState, wire string) H2WState {
	if alTruthy(h2wstateClosed(ws)) {
		return ws
	} else {
		cap_2 := writerCap(ws)
		ws1 := func() any { if alTruthy(outbufFitsP(h2wstateOut(ws), alLen(wire), cap_2)) { return ws }; return writerFlush(ws, 15000) }()
		if alTruthy(h2wstateClosed(ws1)) {
			return ws1
		} else {
			ws2 := h2wstateWithOut(ws1, outbufPush(h2wstateOut(ws1), wire))
			if alTruthy(outbufFullP(h2wstateOut(ws2), cap_2)) {
				return writerFlush(ws2, 15000)
			} else {
				return ws2
			}
		}
	}
}

// Forget stream sid: drop its send window (so late responses are discarded) and pending DATA.
// local
func writerDropStream(ws H2WState, sid int64) H2WState {
	return h2wstateWithPending(
		h2wstateWithSwins(ws, alDel(h2wstateSwins(ws), sid)),
		dropPendingStream(h2wstatePending(ws), sid, nil),
	)
}

// Run one round-robin pass over pending DATA, sending up to one frame per unblocked open stream.
// local
// !caps: (!io !actors)
func drainPendingPass(ws H2WState, items []H2pendingdata, kept []H2pendingdata, progressed bool) DrainPassRes {
	if alTruthy(h2wstateClosed(ws)) {
		return makeDrainpassres(ws, nil)
	} else if (items == nil) {
		return makeDrainpassres(h2wstateWithPending(ws, reverse(kept)), progressed)
	} else {
		item := alHead(items)
		sid := h2pendingdataSid(item)
		swins := h2wstateSwins(ws)
		if (!(alHas(swins, sid))) {
			return drainPendingPass(ws, alTail(items), kept, progressed)
		} else {
			data := h2pendingdataData(item)
			off := h2pendingdataOff(item)
			es := h2pendingdataEndStream(item)
			rem := alWrap((alLen(data) - off))
			swin := alGet(swins, sid)
			cwin := h2wstateConnWin(ws)
			avail := hp.fxMin(
				hp.fxMin(cwin, swin),
				hp.fxMin(
					hp.fxMin(h2wstateMaxFrame(ws), rem),
					outbufDataLimit(h2wstateOut(ws), writerCap(ws), rem),
				),
			)
			if (avail <= 0) {
				return drainPendingPass(ws, alTail(items), alCons(item, kept), progressed)
			} else {
				noff := alWrap((off + avail))
				done := (noff >= alLen(data))
				fin := alAnd(done, func() any { return es })
				wire := acrH2EncodeFrame(
					0,
					func() any { if alTruthy(fin) { return 1 }; return 0 }(),
					sid,
					alSub(data, off, noff),
				)
				ws1 := writerWrite(ws, wire)
				if alTruthy(h2wstateClosed(ws1)) {
					return makeDrainpassres(ws1, nil)
				} else {
					ws2 := h2wstateWithConnWin(ws1, alWrap((cwin - avail)))
					ws3 := h2wstateWithSwins(
						ws2,
						func() any { if alTruthy(fin) { return alDel(swins, sid) }; return alPut(swins, sid, alWrap((swin - avail))) }(),
					)
					kept1 := func() any { if alTruthy(done) { return kept }; return alCons(makeH2pendingdata(sid, data, noff, es), kept) }()
					return drainPendingPass(
						func() any { if alTruthy(fin) { return writerNotify(ws3, sid, 0) }; return ws3 }(),
						alTail(items),
						kept1,
						true,
					)
				}
			}
		}
	}
}

// Repeatedly drain pending outbound DATA until all is sent or flow-control windows block.
// local
// !caps: (!io !actors)
func drainPendingAll(ws H2WState) H2WState {
	if (alTruthy(h2wstateClosed(ws)) || (h2wstatePending(ws) == nil) || (h2wstateConnWin(ws) <= 0)) {
		return ws
	} else {
		r := drainPendingPass(ws, h2wstatePending(ws), nil, nil)
		if alTruthy(drainpassresProgressed(r)) {
			return drainPendingAll(drainpassresWs(r))
		} else {
			return drainpassresWs(r)
		}
	}
}

// Emit a pre-encoded HPACK block and body; small bodies with open flow-control windows write directly.
// local
// !caps: (!io !actors)
func writerEmitBlock(ws H2WState, sid int64, hblock string, body string) H2WState {
	blen := alLen(body)
	ws1 := writeHeaderBlock(ws, sid, hblock, 0, (blen == 0), true)
	if alTruthy(h2wstateClosed(ws1)) {
		return ws1
	} else if (blen == 0) {
		return h2wstateWithSwins(writerNotify(ws1, sid, 0), alDel(h2wstateSwins(ws1), sid))
	} else {
		sw := h2wstateSwins(ws1)
		swin := func() any { if alHas(sw, sid) { return alGet(sw, sid) }; return h2wstatePeerInitWin(ws1) }()
		cwin := h2wstateConnWin(ws1)
		if ((h2wstatePending(ws1) == nil) &&
			(blen <= cwin) &&
			(blen <= swin) &&
			(blen <= h2wstateMaxFrame(ws1))) {
			ws2 := writerWrite(ws1, acrH2EncodeFrame(0, 1, sid, body))
			if alTruthy(h2wstateClosed(ws2)) {
				return ws2
			} else {
				return writerNotify(
					h2wstateWithSwins(h2wstateWithConnWin(ws2, alWrap((cwin - blen))), alDel(sw, sid)),
					sid,
					0,
				)
			}
		} else {
			return drainPendingAll(
				h2wstateWithPending(
					h2wstateWithSwins(
						ws1,
						func() any { if alHas(sw, sid) { return sw }; return alPut(sw, sid, swin) }(),
					),
					append(h2wstatePending(ws1), []any{makeH2pendingdata(sid, body, 0, true)}),
				),
			)
		}
	}
}

// HPACK-encode and emit a header block for sid with optional body.
// local
// !caps: (!io !actors)
func writerSendHeaders(ws H2WState, sid int64, pseudo []struct{ Head string; Tail string }, headers map[string]string, body string) H2WState {
	enc := acrH2HpackEncode(
		h2wstateHpack(ws),
		append(pseudo, mapToHeaderPairs(headers, mapKeys(headers), nil)),
		true,
	)
	return writerEmitBlock(h2wstateWithHpack(ws, alTail(enc)), sid, alHead(enc), body)
}

// Emit a response using the single-slot HPACK response cache via acr_h2_conn/resp-hpack-encode.
// local
// !caps: (!io !actors)
func writerSendResp(ws H2WState, sid int64, st int64, headers map[string]string, body string) H2WState {
	res := respHpackEncode(h2wstateHpack(ws), h2wstateRcache(ws), st, headers)
	ws1 := h2wstateWithRcache(h2wstateWithHpack(ws, alAt(res, 1)), alAt(res, 2))
	return writerEmitBlock(ws1, sid, alAt(res, 0), body)
}

// HPACK-encode an interim 103 Early Hints HEADERS block (no END_STREAM) on a stream the writer still tracks.
// local
// !caps: (!io !actors)
func writerSendInfo(ws H2WState, sid int64, headers map[string]string) H2WState {
	if (alTruthy(h2wstateClosed(ws)) || (!(alHas(h2wstateSwins(ws), sid)))) {
		return ws
	} else {
		enc := acrH2HpackEncode(
			h2wstateHpack(ws),
			alCons(alCons(":status", "103"), mapToHeaderPairs(headers, mapKeys(headers), nil)),
			true,
		)
		return writeHeaderBlock(h2wstateWithHpack(ws, alTail(enc)), sid, alHead(enc), 0, nil, true)
	}
}

// Apply a peer WINDOW_UPDATE: connection overflow is a GOAWAY, stream overflow resets only that
// stream (notifying the coordinator), and updates for streams the writer no longer tracks are ignored.
// local
// !caps: (!io !actors)
func writerWindowUpdate(ws H2WState, sid int64, inc int64) H2WState {
	swins := h2wstateSwins(ws)
	if alTruthy(h2wstateClosed(ws)) {
		return ws
	} else if (sid == 0) {
		nw := alWrap((h2wstateConnWin(ws) + inc))
		if (nw > 2147483647) {
			return writerClose(writerWrite(ws, acrH2FrameGoaway(0, 3, "connection window overflow")), 5000)
		} else {
			return drainPendingAll(h2wstateWithConnWin(ws, nw))
		}
	} else if (!(alHas(swins, sid))) {
		return ws
	} else {
		nw := alWrap((alGet(swins, sid) + inc))
		if (nw > 2147483647) {
			return writerNotify(writerDropStream(writerWrite(ws, acrH2FrameRstStream(sid, 3)), sid), sid, 1)
		} else {
			return drainPendingAll(h2wstateWithSwins(ws, alPut(swins, sid, nw)))
		}
	}
}

// Apply peer SETTINGS to the writer, failing closed with GOAWAY(FLOW_CONTROL_ERROR) when any
// INITIAL_WINDOW_SIZE entry (including intermediate duplicates) pushes a stream window above 2^31 - 1.
// local
// !caps: (!io !actors)
func writerPeerSettings(ws H2WState, mf int64, iw int64, ht int64, minHt int64, peakIw int64) H2WState {
	if alTruthy(h2wstateClosed(ws)) {
		return ws
	} else {
		oldIw := h2wstatePeerInitWin(ws)
		sw0 := h2wstateSwins(ws)
		ks := mapKeys(sw0)
		peakOvf := alAnd(
			(peakIw > iw),
			func() any {
				return alAnd(
					(peakIw > oldIw),
					func() any {
						return streamWinsOverflowP(adjustStreamWins(sw0, ks, alWrap((peakIw - oldIw))), ks)
					},
				)
			},
		)
		delta := alWrap((iw - oldIw))
		sw1 := func() any { if (delta == 0) { return sw0 }; return adjustStreamWins(sw0, ks, delta) }()
		hp1 := acrH2HpackSetProtoMax(acrH2HpackSetProtoMax(h2wstateHpack(ws), minHt), ht)
		ws1 := makeH2wstate(
			h2wstateTr(ws),
			hp1,
			h2wstateConnWin(ws),
			iw,
			mf,
			sw1,
			h2wstatePending(ws),
			nil,
			h2wstateSrvOwner(ws),
			h2wstateCliOwner(ws),
			h2wstateOut(ws),
			nil,
		)
		if (alTruthy(peakOvf) || alTruthy(streamWinsOverflowP(sw1, ks))) {
			return writerClose(writerWrite(ws1, acrH2FrameGoaway(0, 3, "initial window size overflow")), 5000)
		} else {
			return drainPendingAll(ws1)
		}
	}
}

// Dedicated per-connection writer actor owning HPACK encoder, wire writes, and send flow control;
// any write failure closes the transport exactly once so descriptors never leak. Frames from every
// command already queued are batched and flushed in one write once the mailbox is momentarily empty.
// local
// !caps: (!io !actors)
func h2WriterLoop(ws H2WState) AlSym {
	__xar_msg := alRecvTimeout(func() any { if alTruthy(outbufIdleP(h2wstateOut(ws))) { return 3600000 }; return 0 }()) // recv-match
	if __xar_msg == nil {
		return h2WriterLoop(writerFlush(ws, 15000))
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if false {
			return h2WriterLoop(writerWrite(ws, wire))
		}
		if false {
			return h2WriterLoop(writerCtlAck(writerWrite(ws, wire)))
		}
		if false {
			if alTruthy(h2wstateClosed(ws)) {
				return h2WriterLoop(ws)
			} else {
				return h2WriterLoop(h2wstateWithSwins(ws, alPut(h2wstateSwins(ws), sid, h2wstatePeerInitWin(ws))))
			}
		}
		if false {
			if alTruthy(h2wstateClosed(ws)) {
				return h2WriterLoop(ws)
			} else {
				return h2WriterLoop(
					writerSendHeaders(
						ws,
						sid,
						func() any {
							if alEqual(method, "CONNECT") {
								return []any{alCons(":method", method), alCons(":authority", authority)}
							} else {
								return []any{
									alCons(":method", method),
									alCons(":scheme", scheme),
									alCons(":authority", authority),
									alCons(":path", path),
								}
							}
						}(),
						headers,
						body,
					),
				)
			}
		}
		if false {
			return h2WriterLoop(writerSendInfo(ws, sid, headers))
		}
		if false {
			if (alTruthy(h2wstateClosed(ws)) || (!(alHas(h2wstateSwins(ws), sid)))) {
				return h2WriterLoop(ws)
			} else {
				st := func() any { if ((status >= 200) && (status <= 599)) { return status }; return 500 }()
				return h2WriterLoop(writerSendResp(ws, sid, st, headers, body))
			}
		}
		if false {
			return h2WriterLoop(writerWindowUpdate(ws, sid, inc))
		}
		if false {
			return h2WriterLoop(writerPeerSettings(ws, newMaxFrame, newInitWin, newHdrTbl, minHt, peakIw))
		}
		if false {
			return h2WriterLoop(writerDropStream(ws, sid))
		}
		if false {
			return h2WriterLoop(writerDropStream(writerWrite(ws, acrH2FrameRstStream(sid, errCode)), sid))
		}
		if false {
			if alHas(h2wstateSwins(ws), sid) {
				return h2WriterLoop(writerDropStream(writerWrite(ws, acrH2FrameRstStream(sid, errCode)), sid))
			} else {
				return h2WriterLoop(ws)
			}
		}
		if false {
			return h2WriterLoop(writerWrite(ws, acrH2FrameGoaway(lastSid, errCode, debug)))
		}
		if false {
			ok := writerFlushAndClose(writerWrite(ws, acrH2FrameGoaway(lastSid, errCode, debug)), 3000)
			writerAckClose(replyTo, ok)
			return alSym("closed")
		}
		if false {
			writerClose(ws, 3000)
			writerAck(replyTo)
			return alSym("stopped")
		}
		panic("non-exhaustive")
	}
}

// Read one full validated RFC 9113 frame from tr + buf[off..) into a ReadFrameRes record in O(wire) time.
// local
// !caps: (!io !actors)
func readFrameFromTransport(tr H2Transport, buf string, off int64, maxFrame int64) Readframeres {
	_ = transportReadExact(tr, buf, off, 9, -1)
	if false {
		return makeReadframeres(alSym("eof"), nil, 0, "", "", 0)
	}
	if false {
		plen := hp.readU24Be(hdr9, 0)
		ftype := alAt(hdr9, 3)
		flags := alAt(hdr9, 4)
		sid := hp.readU31Be(hdr9, 5)
		if (plen > maxFrame) {
			return makeReadframeres(alSym("err"), nil, 6, "frame exceeds SETTINGS_MAX_FRAME_SIZE", "", 0)
		} else {
			_ = transportReadExact(tr, buf1, off1, plen, -1)
			if false {
				return makeReadframeres(alSym("eof"), nil, 0, "", "", 0)
			}
			if false {
				frame := makeH2frame(ftype, flags, sid, payload)
				__xar_t18_tmp933 := hp.validateH2Frame(frame)
				if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
					return makeReadframeres(alSym("ok"), frame, 0, "", buf2, off2)
				} else {
					verr := __xar_t18_tmp933
					return makeReadframeres(alSym("err"), nil, alHead(verr), alTail(verr), "", 0)
				}
			}
			panic("non-exhaustive")
		}
	}
	panic("non-exhaustive")
}

// Reader actor for a client connection: pushes decoded frames to the client coordinator, never more
// than acr-h2-reader-window ahead of it.
// local
// !caps: (!io !actors)
func h2CliReaderLoop(tr H2Transport, buf string, off int64, maxFrame int64, coord AlPid[H2ClientCmd], credits int64) AlSym {
	cr := readerAwaitCredit(credits)
	if (cr < 0) {
		return alSym("stopped")
	} else {
		r := readFrameFromTransport(tr, buf, off, maxFrame)
		tag := readframeresTag(r)
		mframe := readframeresFrame(r)
		if (alEq(tag, alSym("ok")) && (!(mframe == nil))) {
			send(coord, H2CliInFrame{Frame: mframe})
			return h2CliReaderLoop(tr, readframeresRest(r), readframeresOff(r), maxFrame, coord, alWrap((cr - 1)))
		} else if alEq(tag, alSym("err")) {
			send(coord, H2CliInErr{Code: readframeresErrCode(r), Detail: readframeresErrDetail(r)})
			return alSym("err")
		} else {
			send(coord, H2CliInEof{})
			return alSym("eof")
		}
	}
}

// Reader actor for a server connection: pushes decoded frames to the server coordinator, never more
// than acr-h2-reader-window ahead of it.
// local
// !caps: (!io !actors)
func h2SrvReaderLoop(tr H2Transport, buf string, off int64, maxFrame int64, coord AlPid[H2srvcoordmsg], credits int64) AlSym {
	cr := readerAwaitCredit(credits)
	if (cr < 0) {
		return alSym("stopped")
	} else {
		r := readFrameFromTransport(tr, buf, off, maxFrame)
		tag := readframeresTag(r)
		mframe := readframeresFrame(r)
		if (alEq(tag, alSym("ok")) && (!(mframe == nil))) {
			send(coord, h2srvinframe(mframe))
			return h2SrvReaderLoop(tr, readframeresRest(r), readframeresOff(r), maxFrame, coord, alWrap((cr - 1)))
		} else if alEq(tag, alSym("err")) {
			send(coord, h2srvinerr(readframeresErrCode(r), readframeresErrDetail(r)))
			return alSym("err")
		} else {
			send(coord, h2srvineof())
			return alSym("eof")
		}
	}
}

// Run one request on a pooled worker. Notify the coordinator before queueing the response on the writer so
// H2SrvWorkerDone is in the coordinator's FIFO mailbox before the peer can observe the response and send a
// follow-up request (the stream's open bit still holds its slot until the writer finishes); a large body asks
// to retire the worker (srv-small-job-p).
// local
// !caps: (!io !actors !e)
func srvWorkerRun(handler func(H2ReqMap) H2RespMap, writer AlPid[H2writercmd], coord AlPid[H2srvcoordmsg], sid int64, req H2ReqMap) bool {
	__xar_t18_tmp933 := handler(req)
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp933) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp933, alSym(":status")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp933, alSym(":headers")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp933, alSym(":body"))) {
		status := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp933, alSym(":status"))
		hdrs := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp933, alSym(":headers"))
		body := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp933, alSym(":body"))
		send(coord, h2srvworkerdone(sid, self(), srvSmallJobP(acrH2ReqBody(req), body)))
		srvSendResp(writer, sid, status, hdrs, body)
		return true
	} else {
		panic("Match failure")
	}
}

// Pooled handler worker of one connection (like an HTTP/1.1 keep-alive connection actor), one stream at a time;
// only clean completions of unreset streams are reused. It exits on a stop, a missing verdict, coordinator exit,
// or a minute idle (asking first, so a job already sent is still served); stray messages are dropped while idle.
// local
// !caps: (!io !actors !e)
func h2SrvWorkerLoop(handler func(H2ReqMap) H2RespMap, writer AlPid[H2writercmd], coord AlPid[H2srvcoordmsg], retiring bool) AlSym {
	__xar_msg := alRecvTimeout(func() any { if alTruthy(retiring) { return 5000 }; return 60000 }()) // recv-match
	if __xar_msg == nil {
		if alTruthy(retiring) {
			return alSym("retired")
		} else {
			send(coord, h2srvworkeridleexit(self()))
			return h2SrvWorkerLoop(handler, writer, coord, true)
		}
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if false {
			srvWorkerRun(
				handler,
				writer,
				coord,
				sid,
				makeReqMap(method, path, scheme, authority, headers, trailers, body),
			)
			if alTruthy(srvWorkerVerdict(coord, alWrap((sysTimeNs() + 10000000000)), 10000)) {
				return h2SrvWorkerLoop(handler, writer, coord, nil)
			} else {
				return alSym("stopped")
			}
		}
		if false {
			return alSym("stopped")
		}
		if (alIsPair(__xar_m) &&
			(alHead(__xar_m) == alSym("down")) &&
			(alIsPair(alTail(__xar_m)) &&
				(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
			p := alHead(alTail(__xar_m))
			_ = p
			if alEqual(p, coord) {
				return alSym("orphaned")
			}
		}
		return h2SrvWorkerLoop(handler, writer, coord, retiring)
	}
}

// Spawn a pooled worker, each side monitoring the other; the handler closure is copied once per worker
// rather than once per stream.
// local
// !caps: (!io !actors !e)
func spawnSrvWorker(handler func(H2ReqMap) H2RespMap, writer AlPid[H2writercmd]) AlPid[H2workermsg] {
	coord := self()
	var w AlPid[H2workermsg] = spawn(
		func() any {
			monitor(coord)
			return h2SrvWorkerLoop(handler, writer, coord, nil)
		},
		nil,
	)
	monitor(w)
	return w
}

// Dispatch a complete request on sid to an idle pooled worker (spawning one only when none is idle) and
// mark the handler live.
// local
// !caps: (!io !actors !e)
func srvDispatch(ss H2srvstate, sid int64, method string, path string, scheme string, authority string, headers map[string]string, trailers map[string]string, body string, handler func(H2ReqMap) H2RespMap) H2srvstate {
	w := func() any {
		__xar_t18_tmp933 := srvWorkerTake(ss)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
			return spawnSrvWorker(handler, h2srvstateWriter(ss))
		} else {
			pooled := __xar_t18_tmp933
			return pooled
		}
	}()
	send(w, h2wkrun(sid, method, path, scheme, authority, headers, trailers, body))
	return h2srvstateWithActive(
		srvDropStream(srvWorkerAssign(ss, w, sid), sid),
		activeSet(h2srvstateActive(ss), sid, 2),
	)
}

// Open a new client stream: refuse past max-streams (counting reset streams whose handlers still
// run), reject malformed headers, and dispatch at once when the request carries no body.
// local
// !caps: (!io !actors !e)
func srvOnNewStream(ss H2srvstate, sid int64, pairs []struct{ Head string; Tail string }, es bool, handler func(H2ReqMap) H2RespMap) *H2srvstate {
	ss_2 := srvAwaitSlot(ss, 100)
	ph := parseHeaderBlock(pairs, 0)
	writer := h2srvstateWriter(ss_2)
	if (alLen(h2srvstateActive(ss_2)) >= h2srvstateMaxStreams(ss_2)) {
		return srvResetStreamChecked(ss_2, sid, 7)
	} else if (!(alEqual(h2parsedheadersErr(ph), ""))) {
		return srvResetStreamChecked(ss_2, sid, 1)
	} else if (h2parsedheadersClen(ph) > h2srvstateMaxBody(ss_2)) {
		return srvResetStreamChecked(ss_2, sid, 8)
	} else {
		send(writer, h2wopenstream(sid))
		ss1 := h2srvstateWithActive(ss_2, activeSet(h2srvstateActive(ss_2), sid, 1))
		if (alTruthy(es) && (h2parsedheadersClen(ph) > 0)) {
			return srvResetStreamChecked(ss1, sid, 1)
		} else if alTruthy(es) {
			return srvDispatch(
				ss1,
				sid,
				h2parsedheadersMethod(ph),
				h2parsedheadersPath(ph),
				h2parsedheadersScheme(ph),
				h2parsedheadersAuthority(ph),
				h2parsedheadersHeaders(ph),
				map[any]any{},
				"",
				handler,
			)
		} else {
			return h2srvstateWithStreams(
				ss1,
				alPut(h2srvstateStreams(ss1), sid, makeH2srvstream(
					h2parsedheadersMethod(ph),
					h2parsedheadersPath(ph),
					h2parsedheadersScheme(ph),
					h2parsedheadersAuthority(ph),
					h2parsedheadersHeaders(ph),
					nil,
					0,
					h2parsedheadersClen(ph),
					65535,
					0,
				)),
			)
		}
	}
}

// Handle trailing HEADERS on an open server stream: it must carry END_STREAM, hold no
// pseudo-headers, and satisfy content-length; trailers are delivered apart from the headers.
// local
// !caps: (!io !actors !e)
func srvOnTrailers(ss H2srvstate, sid int64, pairs []struct{ Head string; Tail string }, es bool, handler func(H2ReqMap) H2RespMap) *H2srvstate {
	st := alGet(h2srvstateStreams(ss), sid)
	ph := parseHeaderBlock(pairs, 2)
	if ((!alTruthy(es)) || (!(alEqual(h2parsedheadersErr(ph), "")))) {
		return srvResetStreamChecked(ss, sid, 1)
	} else if ((h2srvstreamClen(st) >= 0) && (!(h2srvstreamClen(st) == h2srvstreamRecvBytes(st)))) {
		return srvResetStreamChecked(ss, sid, 1)
	} else {
		return srvDispatch(
			ss,
			sid,
			h2srvstreamMethod(st),
			h2srvstreamPath(st),
			h2srvstreamScheme(st),
			h2srvstreamAuthority(st),
			h2srvstreamHeaders(st),
			h2parsedheadersHeaders(ph),
			bytesConcat(reverse(h2srvstreamBodyChunks(st))),
			handler,
		)
	}
}

// Decode a complete server header block (keeping HPACK state in sync even for refused streams).
// local
// !caps: (!io !actors !e)
func srvFinishHeaders(ss H2srvstate, sid int64, hblock string, es bool, handler func(H2ReqMap) H2RespMap) *H2srvstate {
	_ = hp.hpackDecodeBlock(h2srvstateHpack(ss), hblock)
	if false {
		return srvGoaway(ss, 9, detail)
	}
	if false {
		ss1 := h2srvstateWithHpack(ss, hpack1)
		if alHas(h2srvstateStreams(ss1), sid) {
			return srvOnTrailers(ss1, sid, pairs, es, handler)
		} else {
			return srvOnNewStream(ss1, sid, pairs, es, handler)
		}
	}
	panic("non-exhaustive")
}

// Handle a CONTINUATION frame while a header block is open on cont-sid.
// local
// !caps: (!io !actors !e)
func srvOnContinuation(ss H2srvstate, frame H2Frame, handler func(H2ReqMap) H2RespMap) *H2srvstate {
	contSid := h2srvstateContSid(ss)
	if ((!(h2frameFtype(frame) == 9)) || (!(h2frameStreamId(frame) == contSid))) {
		return srvGoaway(ss, 1, "expected CONTINUATION frame")
	} else {
		chunks1 := alCons(h2framePayload(frame), h2srvstateContChunks(ss))
		eh := (!((h2frameFlags(frame) & 4) == 0))
		if alTruthy(headerBlockTooBig(chunks1)) {
			return srvGoaway(ss, 11, "header block too large")
		} else if (!alTruthy(eh)) {
			return h2srvstateWithContChunks(ss, chunks1)
		} else {
			return srvFinishHeaders(
				srvClearCont(ss),
				contSid,
				bytesConcat(reverse(chunks1)),
				h2srvstateContEs(ss),
				handler,
			)
		}
	}
}

// Handle a HEADERS frame: open a new stream (odd, increasing ID) or deliver trailers.
// local
// !caps: (!io !actors !e)
func srvOnHeaders(ss H2srvstate, frame H2Frame, handler func(H2ReqMap) H2RespMap) *H2srvstate {
	sid := h2frameStreamId(frame)
	flags := h2frameFlags(frame)
	if ((!(alHas(h2srvstateStreams(ss), sid))) && (((sid & 1) == 0) || (sid <= h2srvstateLastSid(ss)))) {
		return srvGoaway(ss, 1, "invalid client stream ID")
	} else {
		frag := hp.stripHeadersEnvelope(flags, h2framePayload(frame))
		es := (!((flags & 1) == 0))
		eh := (!((flags & 4) == 0))
		isNew := (!(alHas(h2srvstateStreams(ss), sid)))
		ss0 := func() any { if alTruthy(isNew) { return srvNoteOpen(ss) }; return ss }()
		ss1 := h2srvstateWithLastSid(ss0, hp.fxMax(sid, h2srvstateLastSid(ss0)))
		if (!alTruthy(eh)) {
			return h2srvstateWithContEs(h2srvstateWithContChunks(h2srvstateWithContSid(ss1, sid), []any{frag}), es)
		} else {
			return srvFinishHeaders(ss1, sid, frag, es, handler)
		}
	}
}

// Handle a DATA frame: connection flow control, idle/closed checks, stream window, max-body,
// content-length enforcement, the per-connection buffered-body budget, and dispatch on END_STREAM.
// local
// !caps: (!io !actors !e)
func srvOnData(ss H2srvstate, frame H2Frame, handler func(H2ReqMap) H2RespMap) *H2srvstate {
	sid := h2frameStreamId(frame)
	flags := h2frameFlags(frame)
	payload := h2framePayload(frame)
	flen := alLen(payload)
	writer := h2srvstateWriter(ss)
	connWin := h2srvstateConnWin(ss)
	if (flen > connWin) {
		return srvGoaway(ss, 3, "connection receive window exceeded")
	} else {
		cwin1 := alWrap((connWin - flen))
		ccons1 := alWrap((h2srvstateConnConsumed(ss) + flen))
		updC := (ccons1 >= 16384)
		ss1 := h2srvstateWithConnConsumed(
			h2srvstateWithConnWin(
				ss,
				func() any { if alTruthy(updC) { return alWrap((cwin1 + ccons1)) }; return cwin1 }(),
			),
			func() any { if alTruthy(updC) { return 0 }; return ccons1 }(),
		)
		if alTruthy(updC) {
			send(writer, h2wsendraw(acrH2FrameWindowUpdate(0, ccons1)))
		}
		if alTruthy(srvIdleP(ss1, sid)) {
			return srvGoaway(ss1, 1, "DATA on idle stream")
		} else if (!(alHas(h2srvstateStreams(ss1), sid))) {
			return srvResetStreamChecked(ss1, sid, 5)
		} else {
			st := alGet(h2srvstateStreams(ss1), sid)
			data := hp.stripDataPadding(flags, payload)
			dlen := alLen(data)
			nbytes := alWrap((h2srvstreamRecvBytes(st) + dlen))
			nbuffered := alWrap((h2srvstateBuffered(ss1) + dlen))
			clen := h2srvstreamClen(st)
			es := (!((flags & 1) == 0))
			chunks1 := func() any { if (dlen == 0) { return h2srvstreamBodyChunks(st) }; return alCons(data, h2srvstreamBodyChunks(st)) }()
			if (flen > h2srvstreamRecvWin(st)) {
				return srvResetStreamChecked(ss1, sid, 3)
			} else if (nbytes > h2srvstateMaxBody(ss1)) {
				return srvResetStreamChecked(ss1, sid, 8)
			} else if ((clen >= 0) && (nbytes > clen)) {
				return srvResetStreamChecked(ss1, sid, 1)
			} else if (alTruthy(es) && (clen >= 0) && (!(nbytes == clen))) {
				return srvResetStreamChecked(ss1, sid, 1)
			} else if alTruthy(es) {
				return srvDispatch(
					ss1,
					sid,
					h2srvstreamMethod(st),
					h2srvstreamPath(st),
					h2srvstreamScheme(st),
					h2srvstreamAuthority(st),
					h2srvstreamHeaders(st),
					map[any]any{},
					bytesConcat(reverse(chunks1)),
					handler,
				)
			} else if (nbuffered > h2srvstateBufMax(ss1)) {
				return srvResetStreamChecked(ss1, sid, 11)
			} else {
				swin1 := alWrap((h2srvstreamRecvWin(st) - flen))
				scons1 := alWrap((h2srvstreamRecvConsumed(st) + flen))
				updS := (scons1 >= 16384)
				st1 := makeH2srvstream(
					h2srvstreamMethod(st),
					h2srvstreamPath(st),
					h2srvstreamScheme(st),
					h2srvstreamAuthority(st),
					h2srvstreamHeaders(st),
					chunks1,
					nbytes,
					clen,
					func() any { if alTruthy(updS) { return alWrap((swin1 + scons1)) }; return swin1 }(),
					func() any { if alTruthy(updS) { return 0 }; return scons1 }(),
				)
				if alTruthy(updS) {
					send(writer, h2wsendraw(acrH2FrameWindowUpdate(sid, scons1)))
				}
				return h2srvstateWithBuffered(
					h2srvstateWithStreams(ss1, alPut(h2srvstateStreams(ss1), sid, st1)),
					nbuffered,
				)
			}
		}
	}
}

// Dispatch one validated incoming frame on a server connection; nil ends the connection.
// local
// !caps: (!io !actors !e)
func srvOnFrame(ss H2srvstate, frame H2Frame, handler func(H2ReqMap) H2RespMap) *H2srvstate {
	ftype := h2frameFtype(frame)
	flags := h2frameFlags(frame)
	sid := h2frameStreamId(frame)
	payload := h2framePayload(frame)
	writer := h2srvstateWriter(ss)
	if (h2srvstateContSid(ss) > 0) {
		return srvOnContinuation(ss, frame, handler)
	} else if ((!alTruthy(h2srvstateGotSettings(ss))) && (!((ftype == 4) && ((flags & 1) == 0)))) {
		return srvGoaway(ss, 1, "first frame must be SETTINGS")
	} else if (ftype == 9) {
		return srvGoaway(ss, 1, "unexpected CONTINUATION frame")
	} else if (ftype == 4) {
		if (!((flags & 1) == 0)) {
			return ss
		} else {
			return srvOnSettings(ss, payload)
		}
	} else if (ftype == 6) {
		if ((flags & 1) == 0) {
			return srvSendCtl(ss, acrH2FramePing(payload, true))
		} else {
			return ss
		}
	} else if (ftype == 8) {
		if (sid == 0) {
			send(writer, h2wwindowupdate(0, hp.readU31Be(payload, 0)))
			return ss
		} else if alTruthy(srvIdleP(ss, sid)) {
			return srvGoaway(ss, 1, "WINDOW_UPDATE on idle stream")
		} else if alHas(h2srvstateActive(ss), sid) {
			send(writer, h2wwindowupdate(sid, hp.readU31Be(payload, 0)))
			return ss
		} else {
			return ss
		}
	} else if (ftype == 3) {
		if alTruthy(srvIdleP(ss, sid)) {
			return srvGoaway(ss, 1, "RST_STREAM on idle stream")
		} else {
			return srvOnRst(ss, sid)
		}
	} else if (ftype == 7) {
		send(writer, h2wstop(nil))
		srvWakeReader(ss)
		return nil
	} else if (ftype == 5) {
		return srvGoaway(ss, 1, "PUSH_PROMISE from client")
	} else if (ftype == 1) {
		return srvOnHeaders(ss, frame, handler)
	} else if (ftype == 0) {
		return srvOnData(ss, frame, handler)
	} else {
		return ss
	}
}

// Confirm GOAWAY wire-buffer flush and transport close within 3.5 s; on stall kill writer & close transport.
// local
// !caps: (!io !actors)
func srvStopConnClose(ss H2srvstate, tr H2Transport) AlSym {
	dl := alWrap((net.acrMonotonicNs() + 3500000000))
	w := h2srvstateWriter(ss)
	var rep AlPid[H2writerack] = self()
	monitor(w)
	send(w, h2wgoawayandclose(h2srvstateLastSid(ss), 0, "server stopping", rep))
	ok := func() any {
		__xar_msg := alRecvTimeout(3500) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if false {
				if alEqual(from, w) {
					return res
				}
			}
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				p := alHead(alTail(__xar_m))
				_ = p
				if alEqual(p, w) {
					return nil
				}
			}
			return nil
		}
	}()
	srvWakeReader(ss)
	srvStopWorkers(ss)
	if alTruthy(ok) {
		return alSym("stopped")
	} else {
		rem := alWrap(alDiv(alWrap((dl - net.acrMonotonicNs())), 1000000))
		sup.unlink(w)
		sup.exitActor(w, alSym("kill"))
		if (!(alTruthy(transportClose(tr, rem)))) {
			__xar_m := tr
			if func() bool { _, ok := __xar_m.(H2ActorTransport); return ok }() {
				rd := __xar_m.(H2ActorTransport).Reader
				_ = rd
				wr := __xar_m.(H2ActorTransport).Writer
				_ = wr
				sup.exitActor(wr, alSym("kill"))
				sup.exitActor(rd, alSym("kill"))
				_ = nil
			} else {
				_ = nil
			}
		}
		return alSym("timeout")
	}
}

// Server connection coordinator loop: processes frames and lifecycle events without blocking on handlers.
// local
// !caps: (!io !actors !e)
func h2SrvCoordLoop(ss H2srvstate, tr H2Transport, handler func(H2ReqMap) H2RespMap) AlSym {
	__xar_msg := alRecv() // recv-match
	if false {
		return srvStopConnClose(ss, tr)
	}
	if false {
		send(h2srvstateWriter(ss), h2wstop(nil))
		srvWakeReader(ss)
		srvStopWorkers(ss)
		return alSym("eof")
	}
	if false {
		send(h2srvstateWriter(ss), h2wgoawayandclose(h2srvstateLastSid(ss), code, detail, nil))
		srvWakeReader(ss)
		srvStopWorkers(ss)
		return alSym("proto-err")
	}
	if false {
		__xar_t18_tmp933 := srvCheckWriterFlood(srvApplyWriterEv(ss, sid, kind))
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
			srvStopWorkers(ss)
			return alSym("closed")
		} else {
			r := __xar_t18_tmp933
			return h2SrvCoordLoop(r, tr, handler)
		}
	}
	if false {
		__xar_t18_tmp933 := srvCheckWriterFlood(srvApplyWriterEvs(ss, evs))
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
			srvStopWorkers(ss)
			return alSym("closed")
		} else {
			r := __xar_t18_tmp933
			return h2SrvCoordLoop(r, tr, handler)
		}
	}
	if false {
		return h2SrvCoordLoop(
			h2srvstateWithCtlPending(ss, hp.fxMax(0, alWrap((h2srvstateCtlPending(ss) - 1)))),
			tr,
			handler,
		)
	}
	if false {
		return h2SrvCoordLoop(srvWorkerDone(ss, sid, w, reuse), tr, handler)
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		if alHas(h2srvstateWorkers(ss), p) {
			return h2SrvCoordLoop(srvWorkerDown(ss, p), tr, handler)
		}
	}
	if false {
		return h2SrvCoordLoop(srvWorkerIdleExit(ss, w), tr, handler)
	}
	if false {
		__xar_t18_tmp933 := srvOnFrame(ss, frame, handler)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
			srvStopWorkers(ss)
			return alSym("closed")
		} else {
			r := __xar_t18_tmp933
			return h2SrvCoordLoop(srvGrantCredit(r), tr, handler)
		}
	}
	panic("non-exhaustive")
}

// Run the HTTP/2 server protocol over a connected transport with explicit receive body and
// concurrent-stream bounds (advertised as SETTINGS_MAX_CONCURRENT_STREAMS).
// !caps: (!io !actors !e)
func acrH2ServeTransportOpts(tr H2Transport, handler func(H2ReqMap) H2RespMap, maxBody int64, maxStreams int64) AlSym {
	__xar_m := transportReadExact(tr, "", 0, 24, 10000)
	if false {
		transportClose(tr, 5000)
		return alSym("bad-preface")
	}
	if false {
		if (!(alEqual(pref, acrH2Preface()))) {
			transportClose(tr, 5000)
			return alSym("bad-preface")
		} else {
			initSettings := acrH2FrameSettings(
				[]any{
					alCons(3, maxStreams),
					alCons(4, 65535),
					alCons(5, 16384),
					alCons(6, acrH2MaxHeaderList()),
				},
			)
			okW := transportWriteAll(tr, initSettings, 10000)
			if (!alTruthy(okW)) {
				transportClose(tr, 5000)
				return alSym("write-err")
			} else {
				coord := self()
				writer := spawn(
					func() any {
						return h2WriterLoop(
							makeH2wstate(
								tr,
								acrH2HpackNew(4096),
								65535,
								65535,
								16384,
								map[any]any{},
								nil,
								nil,
								coord,
								nil,
								outbufNew(),
								nil,
							),
						)
					},
					nil,
				)
				_lw := sup.link(writer)
				var reader AlPid[H2readermsg] = spawn(
					func() any {
						__xar_msg := alRecv() // recv-match
						if false {
							transportWatch(tr)
							return h2SrvReaderLoop(tr, rest, roff, 16384, coord, n)
						}
						if false {
							return alSym("stopped")
						}
						return nil
					},
					nil,
				)
				_lr := sup.link(reader)
				_sr := send(reader, h2rdcredit(acrH2ReaderWindow()))
				return h2SrvCoordLoop(
					makeH2srvstate(
						writer,
						reader,
						acrH2HpackNew(4096),
						map[any]any{},
						map[any]any{},
						0,
						nil,
						nil,
						65535,
						0,
						0,
						65535,
						16384,
						4096,
						nil,
						maxBody,
						maxStreams,
						0,
						hp.fxMax(acrH2MaxConnBuffer(), maxBody),
						0,
						0,
						0,
						map[any]any{},
						nil,
						map[any]any{},
						0,
						0,
					),
					tr,
					handler,
				)
			}
		}
	}
	panic("non-exhaustive")
}

// Run the HTTP/2 server protocol over an already-connected pluggable H2Transport (h2c or TLS ALPN h2).
// !caps: (!io !actors !e)
func acrH2ServeTransport(tr H2Transport, handler func(H2ReqMap) H2RespMap) AlSym {
	return acrH2ServeTransportOpts(tr, handler, acrH2DefaultMaxBody(), 128)
}

// Server manager actor tracking accepted connections; on stop it drains the accepter before
// closing the listener so no accepted descriptor is ever orphaned.
// local
// !caps: (!io !actors !e)
func h2SrvMgrLoop(handler func(H2ReqMap) H2RespMap, lfd int64, maxBody int64, maxStreams int64, acc AlPid[H2acceptmsg], conns map[AlPid[H2srvcoordmsg]]bool) AlSym {
	mself := self()
	__xar_msg := alRecv() // recv-match
	if false {
		cpid := spawn(
			func() any {
				acrH2ServeTransportOpts(acrH2TcpTransport(cfd), handler, maxBody, maxStreams)
				send(mself, h2mgrconndone(self()))
				return alSym("done")
			},
			nil,
		)
		return h2SrvMgrLoop(handler, lfd, maxBody, maxStreams, acc, alPut(conns, cpid, true))
	}
	if false {
		return h2SrvMgrLoop(handler, lfd, maxBody, maxStreams, acc, alDel(conns, cpid))
	}
	if false {
		return h2SrvMgrLoop(handler, lfd, maxBody, maxStreams, acc, conns)
	}
	if false {
		send(acc, h2acceptstop())
		h2SrvMgrDrain()
		net.acrTcpClose(lfd)
		stopAllSrvConns(mapKeys(conns))
		send(replyTo, h2mgrstopped(mself))
		return alSym("stopped")
	}
	panic("non-exhaustive")
}

// Start a multiplexed HTTP/2 (h2c) server with explicit max request body and max concurrent streams.
// !caps: (!io !actors !e)
func acrH2StartOpts(port int64, handler func(H2ReqMap) H2RespMap, maxBody int64, maxStreams int64) *H2Server {
	__xar_t18_tmp933 := net.acrTcpListenOpt(port)
	if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
		return nil
	} else {
		lp := __xar_t18_tmp933
		lfd := alHead(lp)
		bport := alTail(lp)
		mgr := spawn(
			func() any {
				mself := self()
				acc := spawn(
					func() any {
						return h2AcceptLoop(lfd, mself)
					},
					nil,
				)
				return h2SrvMgrLoop(handler, lfd, maxBody, maxStreams, acc, map[any]any{})
			},
			nil,
		)
		return makeH2server(lfd, bport, mgr)
	}
}

// Start a multiplexed HTTP/2 (h2c) server on port (0 for ephemeral) with handler and default bounds.
// !caps: (!io !actors !e)
func acrH2Start(port int64, handler func(H2ReqMap) H2RespMap) *H2Server {
	return acrH2StartOpts(port, handler, acrH2DefaultMaxBody(), 128)
}

// Alias for acr-h2-start matching acr_http/acr_ws naming conventions.
// !caps: (!io !actors !e)
func acrH2Serve(port int64, handler func(H2ReqMap) H2RespMap) *H2Server {
	return acrH2Start(port, handler)
}

// Return the bound TCP port of a running H2Server.
func acrH2Port(srv H2Server) int64 {
	return h2serverPort(srv)
}

// Stop a running H2Server: the manager stops the accepter, closes late descriptors and the
// listener, and notifies active connections before confirming.
// !caps: (!io !actors)
func acrH2Stop(srv H2Server) bool {
	me := self()
	mgr := h2serverMgr(srv)
	send(mgr, h2mgrstop(me))
	__xar_msg := alRecvTimeout(10000) // recv-match
	if __xar_msg == nil {
		return nil
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if false {
			if alEqual(from, mgr) {
				return true
			}
		}
		panic("non-exhaustive")
	}
}

// Fail all pending client streams with res.
// local
// !caps: !actors
func failAllCliStreams(streams map[int64]H2CliStream, ks []int64, cself AlPid[H2ClientCmd], res H2Result) bool {
	if (ks == nil) {
		return true
	} else {
		sid := alHead(ks)
		st := streams[sid]
		send(h2clistreamReplyTo(st), H2StreamDone{From: cself, Sid: sid, Res: res})
		return failAllCliStreams(streams, alTail(ks), cself, res)
	}
}

// Fail all queued (never sent) client requests with res.
// local
// !caps: !actors
func failCliQueue(q []H2CliQueued, cself AlPid[H2ClientCmd], res H2Result) bool {
	if (q == nil) {
		return true
	} else {
		item := alHead(q)
		send(h2cliqueuedReplyTo(item), H2StreamDone{From: cself, Sid: h2cliqueuedSid(item), Res: res})
		return failCliQueue(alTail(q), cself, res)
	}
}

// Fail every live PING waiter with a nil answer.
// local
// !caps: !actors
func failAllPingWaiters(waiters map[string]H2PingWait, ks []string, cself AlPid[H2ClientCmd]) bool {
	if (ks == nil) {
		return true
	} else {
		w := waiters[alHead(ks)]
		{
			__xar_t18_tmp933 := h2pingwaitReplyTo(w)
			if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
				_ = nil
			} else {
				rt := __xar_t18_tmp933
				send(rt, H2PingAns{From: cself, Token: h2pingwaitToken(w), Opaque: nil})
			}
		}
		return failAllPingWaiters(waiters, alTail(ks), cself)
	}
}

// Fail every stream, queued request, and PING waiter of a client connection.
// local
// !caps: !actors
func cliFailEverything(cs H2CliState, res H2Result) bool {
	cself := self()
	streams := h2clistateStreams(cs)
	pings := h2clistatePings(cs)
	failAllCliStreams(streams, mapKeys(streams), cself, res)
	failCliQueue(h2clistateQueue(cs), cself, res)
	return failAllPingWaiters(pings, mapKeys(pings), cself)
}

// Tell this connection's reader to exit, so a reader parked on credit never outlives its
// coordinator. Harmless when the reader already exited: a send to a dead actor is dropped.
// local
// !caps: !actors
func cliWakeReader(cs H2CliState) bool {
	send(h2clistateReader(cs), h2rdstop())
	return true
}

// Send a connection error GOAWAY, fail everything, and end the coordinator (nil result).
// local
// !caps: !actors
func cliFatal(cs H2CliState, code int64, detail string) *H2CliState {
	send(h2clistateWriter(cs), h2wgoawayandclose(0, code, detail, nil))
	cliWakeReader(cs)
	cliFailEverything(cs, H2Err{Detail: detail})
	return nil
}

// Hand one control reply (PING ACK / SETTINGS ACK) to the writer under bounded credit; past
// acr-h2-max-pending-ctl unflushed replies or acr-h2-max-ctl-frames control frames from this server,
// answer GOAWAY ENHANCE_YOUR_CALM (0x0b) and end the connection rather than queueing without bound.
// local
// !caps: !actors
func cliCtlReserve(cs H2CliState) *H2CliState {
	nrecv := alWrap((h2clistateCtlRecv(cs) + 1))
	if ((h2clistateCtlPending(cs) >= acrH2MaxPendingCtl()) || (nrecv > acrH2MaxCtlFrames())) {
		return cliFatal(cs, 11, "control frame flood")
	} else {
		return h2clistateWithCtlRecv(
			h2clistateWithCtlPending(cs, alWrap((h2clistateCtlPending(cs) + 1))),
			nrecv,
		)
	}
}

// Queue one reserved control reply for the writer.
// local
// !caps: !actors
func cliCtlEmit(cs H2CliState, wire string) H2CliState {
	send(h2clistateWriter(cs), h2wsendctl(wire))
	return cs
}

// Reserve credit for one control reply and queue it.
// local
// !caps: !actors
func cliSendCtl(cs H2CliState, wire string) *H2CliState {
	__xar_t18_tmp933 := cliCtlReserve(cs)
	if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
		return nil
	} else {
		res := __xar_t18_tmp933
		return cliCtlEmit(res, wire)
	}
}

// Count one consumed frame and refill the reader's credit window in batches.
// local
// !caps: !actors
func cliGrantCredit(cs H2CliState) H2CliState {
	n := alWrap((h2clistateRdConsumed(cs) + 1))
	if (n < readerRefill()) {
		return h2clistateWithRdConsumed(cs, n)
	} else {
		send(h2clistateReader(cs), h2rdcredit(n))
		return h2clistateWithRdConsumed(cs, 0)
	}
}

// Send queued requests while the peer's MAX_CONCURRENT_STREAMS allows more open streams.
// local
// !caps: !actors
func cliDispatch(cs H2CliState) H2CliState {
	q := h2clistateQueue(cs)
	streams := h2clistateStreams(cs)
	if ((q == nil) ||
		alTruthy(h2clistateGoawayRecvd(cs)) ||
		(alLen(streams) >= h2clistatePeerMaxStreams(cs))) {
		return cs
	} else {
		item := alHead(q)
		sid := h2cliqueuedSid(item)
		st := makeH2clistream(
			h2cliqueuedReplyTo(item),
			h2cliqueuedMethod(item),
			0,
			map[any]any{},
			nil,
			0,
			-1,
			65535,
			0,
			nil,
			0,
		)
		send(
			h2clistateWriter(cs),
			h2wsendreq(
				sid,
				h2cliqueuedMethod(item),
				h2cliqueuedPath(item),
				h2clistateScheme(cs),
				h2clistateAuthority(cs),
				h2cliqueuedHeaders(item),
				h2cliqueuedBody(item),
			),
		)
		return cliDispatch(
			h2clistateWithLastSent(
				h2clistateWithStreams(h2clistateWithQueue(cs, alTail(q)), alPut(streams, sid, st)),
				sid,
			),
		)
	}
}

// Complete stream sid with res, dropping any unsent upload body in the writer and freeing its slot.
// local
// !caps: !actors
func cliStreamDone(cs H2CliState, sid int64, res H2Result) H2CliState {
	st := alGet(h2clistateStreams(cs), sid)
	send(h2clistateWriter(cs), h2wcancelstream(sid))
	send(h2clistreamReplyTo(st), H2StreamDone{From: self(), Sid: sid, Res: res})
	return cliDispatch(h2clistateWithStreams(cs, alDel(h2clistateStreams(cs), sid)))
}

// Reset stream sid with err-code and fail its caller with an H2Err detail.
// local
// !caps: !actors
func cliStreamError(cs H2CliState, sid int64, errCode int64, detail string) H2CliState {
	send(h2clistateWriter(cs), h2wcancelandreset(sid, errCode))
	return cliStreamDone(cs, sid, H2Err{Detail: detail})
}

// Return t when sid is a stream this client never sent (or an even server-initiated ID).
// local
func cliIdleP(cs H2CliState, sid int64) bool {
	return (((sid & 1) == 0) || (sid > h2clistateLastSent(cs)))
}

// HEAD, 204 and 304 cannot carry content, regardless of their advertised length.
// local
func cliBodylessP(st H2CliStream) bool {
	return (alEqual(h2clistreamMethod(st), "HEAD") ||
		(h2clistreamStatus(st) == 204) ||
		(h2clistreamStatus(st) == 304))
}

// Only responses that can carry content must match a declared length.
// local
func cliClenEnforced(st H2CliStream) bool {
	return ((!alTruthy(cliBodylessP(st))) && (h2clistreamClen(st) >= 0))
}

// Finish stream sid with H2Ok after verifying the received body against content-length.
// Cancel any still-open upload on sid (e.g. early trailers-only rejection) so the writer drops it.
// local
// !caps: !actors
func cliComplete(cs H2CliState, sid int64, st H2CliStream, trailers map[string]string) H2CliState {
	if (alTruthy(cliClenEnforced(st)) && (!(h2clistreamClen(st) == h2clistreamRecvBytes(st)))) {
		return cliStreamError(cs, sid, 1, "content-length mismatch")
	} else {
		send(h2clistateWriter(cs), h2wresetifopen(sid, 8))
		return cliStreamDone(
			cs,
			sid,
			H2Ok{Status: h2clistreamStatus(st), Headers: h2clistreamHeaders(st), Body: bytesConcat(reverse(h2clistreamBodyChunks(st))), StreamId: sid, Trailers: trailers},
		)
	}
}

// Handle the response HEADERS block: validate pseudo-headers, skip interim 1xx, and complete or record it.
// local
// !caps: !actors
func cliOnResponseHeaders(cs H2CliState, sid int64, st H2CliStream, pairs []struct{ Head string; Tail string }, es bool) H2CliState {
	ph := parseHeaderBlock(pairs, 1)
	status := h2parsedheadersStatus(ph)
	if (!(alEqual(h2parsedheadersErr(ph), ""))) {
		return cliStreamError(cs, sid, 1, alCat("malformed response headers: ", h2parsedheadersErr(ph)))
	} else if (status < 200) {
		if (alTruthy(es) || (status == 101)) {
			return cliStreamError(cs, sid, 1, "invalid interim response")
		} else if (h2clistreamInterim(st) >= 8) {
			return cliStreamError(cs, sid, 11, "too many interim responses")
		} else {
			return h2clistateWithStreams(
				cs,
				alPut(h2clistateStreams(cs), sid, h2clistreamWithInterim(st, alWrap((h2clistreamInterim(st) + 1)))),
			)
		}
	} else {
		st1 := makeH2clistream(
			h2clistreamReplyTo(st),
			h2clistreamMethod(st),
			status,
			h2parsedheadersHeaders(ph),
			h2clistreamBodyChunks(st),
			h2clistreamRecvBytes(st),
			h2parsedheadersClen(ph),
			h2clistreamRecvWin(st),
			h2clistreamRecvConsumed(st),
			true,
			h2clistreamInterim(st),
		)
		if alTruthy(es) {
			return cliComplete(cs, sid, st1, map[any]any{})
		} else {
			return h2clistateWithStreams(cs, alPut(h2clistateStreams(cs), sid, st1))
		}
	}
}

// Handle trailing HEADERS: they must end the stream and hold no pseudo-headers.
// local
// !caps: !actors
func cliOnTrailers(cs H2CliState, sid int64, st H2CliStream, pairs []struct{ Head string; Tail string }, es bool) H2CliState {
	ph := parseHeaderBlock(pairs, 2)
	if (!alTruthy(es)) {
		return cliStreamError(cs, sid, 1, "trailers without END_STREAM")
	} else if (!(alEqual(h2parsedheadersErr(ph), ""))) {
		return cliStreamError(cs, sid, 1, alCat("malformed trailers: ", h2parsedheadersErr(ph)))
	} else {
		return cliComplete(cs, sid, st, h2parsedheadersHeaders(ph))
	}
}

// Decode a complete client header block (HPACK state stays in sync for closed streams too).
// local
// !caps: !actors
func cliFinishHeaders(cs H2CliState, sid int64, hblock string, es bool) *H2CliState {
	_ = hp.hpackDecodeBlock(h2clistateHpack(cs), hblock)
	if false {
		return cliFatal(cs, 9, detail)
	}
	if false {
		cs1 := h2clistateWithHpack(cs, hpack1)
		if (!(alHas(h2clistateStreams(cs1), sid))) {
			return cs1
		} else {
			st := alGet(h2clistateStreams(cs1), sid)
			if alTruthy(h2clistreamHeadersDone(st)) {
				return cliOnTrailers(cs1, sid, st, pairs, es)
			} else {
				return cliOnResponseHeaders(cs1, sid, st, pairs, es)
			}
		}
	}
	panic("non-exhaustive")
}

// Clear any pending CONTINUATION accumulation.
// local
func cliClearCont(cs H2CliState) H2CliState {
	return h2clistateWithContEs(h2clistateWithContChunks(h2clistateWithContSid(cs, 0), nil), nil)
}

// Handle a CONTINUATION frame while a header block is open on cont-sid.
// local
// !caps: !actors
func cliOnContinuation(cs H2CliState, frame H2Frame) *H2CliState {
	contSid := h2clistateContSid(cs)
	if ((!(h2frameFtype(frame) == 9)) || (!(h2frameStreamId(frame) == contSid))) {
		return cliFatal(cs, 1, "expected CONTINUATION frame")
	} else {
		chunks1 := alCons(h2framePayload(frame), h2clistateContChunks(cs))
		eh := (!((h2frameFlags(frame) & 4) == 0))
		if alTruthy(headerBlockTooBig(chunks1)) {
			return cliFatal(cs, 11, "header block too large")
		} else if (!alTruthy(eh)) {
			return h2clistateWithContChunks(cs, chunks1)
		} else {
			return cliFinishHeaders(cliClearCont(cs), contSid, bytesConcat(reverse(chunks1)), h2clistateContEs(cs))
		}
	}
}

// Handle DATA: enforce flow control, frame order, body rules and length, and complete on END_STREAM.
// local
// !caps: !actors
func cliOnData(cs H2CliState, frame H2Frame) *H2CliState {
	sid := h2frameStreamId(frame)
	flags := h2frameFlags(frame)
	payload := h2framePayload(frame)
	flen := alLen(payload)
	writer := h2clistateWriter(cs)
	connWin := h2clistateConnWin(cs)
	if (flen > connWin) {
		return cliFatal(cs, 3, "connection receive window exceeded")
	} else {
		cwin1 := alWrap((connWin - flen))
		ccons1 := alWrap((h2clistateConnConsumed(cs) + flen))
		updC := (ccons1 >= 16384)
		cs1 := h2clistateWithConnConsumed(
			h2clistateWithConnWin(
				cs,
				func() any { if alTruthy(updC) { return alWrap((cwin1 + ccons1)) }; return cwin1 }(),
			),
			func() any { if alTruthy(updC) { return 0 }; return ccons1 }(),
		)
		if alTruthy(updC) {
			send(writer, h2wsendraw(acrH2FrameWindowUpdate(0, ccons1)))
		}
		if alTruthy(cliIdleP(cs1, sid)) {
			return cliFatal(cs1, 1, "DATA on idle stream")
		} else if (!(alHas(h2clistateStreams(cs1), sid))) {
			return cs1
		} else {
			st := alGet(h2clistateStreams(cs1), sid)
			data := hp.stripDataPadding(flags, payload)
			nbytes := alWrap((h2clistreamRecvBytes(st) + alLen(data)))
			es := (!((flags & 1) == 0))
			chunks1 := func() any { if (alLen(data) == 0) { return h2clistreamBodyChunks(st) }; return alCons(data, h2clistreamBodyChunks(st)) }()
			swin1 := alWrap((h2clistreamRecvWin(st) - flen))
			scons1 := alWrap((h2clistreamRecvConsumed(st) + flen))
			updS := ((!alTruthy(es)) && (scons1 >= 16384))
			st1 := makeH2clistream(
				h2clistreamReplyTo(st),
				h2clistreamMethod(st),
				h2clistreamStatus(st),
				h2clistreamHeaders(st),
				chunks1,
				nbytes,
				h2clistreamClen(st),
				func() any { if alTruthy(updS) { return alWrap((swin1 + scons1)) }; return swin1 }(),
				func() any { if alTruthy(updS) { return 0 }; return scons1 }(),
				true,
				h2clistreamInterim(st),
			)
			if (!alTruthy(h2clistreamHeadersDone(st))) {
				return cliStreamError(cs1, sid, 1, "DATA before response HEADERS")
			} else if (flen > h2clistreamRecvWin(st)) {
				return cliStreamError(cs1, sid, 3, "stream flow control error")
			} else if ((alLen(data) > 0) && alTruthy(cliBodylessP(st))) {
				return cliStreamError(cs1, sid, 1, "DATA on bodyless response")
			} else if (nbytes > h2clistateMaxBody(cs1)) {
				return cliStreamError(cs1, sid, 8, "response body exceeds max-body")
			} else if (alTruthy(cliClenEnforced(st)) && (nbytes > h2clistreamClen(st))) {
				return cliStreamError(cs1, sid, 1, "content-length mismatch")
			} else if alTruthy(es) {
				return cliComplete(cs1, sid, st1, map[any]any{})
			} else {
				if alTruthy(updS) {
					send(writer, h2wsendraw(acrH2FrameWindowUpdate(sid, scons1)))
				}
				return h2clistateWithStreams(cs1, alPut(h2clistateStreams(cs1), sid, st1))
			}
		}
	}
}

// Handle a non-ACK SETTINGS frame from the server, including SETTINGS_MAX_CONCURRENT_STREAMS.
// local
// !caps: !actors
func cliOnSettings(cs H2CliState, payload string) *H2CliState {
	ht0 := h2clistatePeerHdrTbl(cs)
	iw0 := h2clistatePeerInitWin(cs)
	sv := hp.parseSettingsForRole(
		payload,
		0,
		alLen(payload),
		hp.makeH2settingsvals(
			true,
			0,
			ht0,
			iw0,
			h2clistatePeerMaxFrame(cs),
			h2clistatePeerMaxStreams(cs),
			ht0,
			iw0,
		),
		true,
	)
	if (!alTruthy(hp.h2settingsvalsOk(sv))) {
		return cliFatal(cs, hp.h2settingsvalsErrCode(sv), "invalid peer SETTINGS")
	} else {
		__xar_t18_tmp933 := cliCtlReserve(cs)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
			return nil
		} else {
			acked := __xar_t18_tmp933
			writer := h2clistateWriter(acked)
			send(
				writer,
				h2wpeersettings(
					hp.h2settingsvalsMaxFrame(sv),
					hp.h2settingsvalsInitWin(sv),
					hp.h2settingsvalsHdrTbl(sv),
					hp.h2settingsvalsMinHdrTbl(sv),
					hp.h2settingsvalsPeakInitWin(sv),
				),
			)
			cliCtlEmit(acked, acrH2FrameSettingsAck())
			return cliDispatch(
				h2clistateWithGotSettings(
					h2clistateWithPeerMaxStreams(
						h2clistateWithPeerHdrTbl(
							h2clistateWithPeerInitWin(
								h2clistateWithPeerMaxFrame(acked, hp.h2settingsvalsMaxFrame(sv)),
								hp.h2settingsvalsInitWin(sv),
							),
							hp.h2settingsvalsHdrTbl(sv),
						),
						hp.h2settingsvalsMaxStreams(sv),
					),
					true,
				),
			)
		}
	}
}

// Fail streams above last-sid on GOAWAY, cancelling their outbound uploads in the writer.
// local
// !caps: !actors
func failStreamsAfterGoaway(cs H2CliState, ks []int64, lastSid int64, res H2Result) H2CliState {
	if (ks == nil) {
		return cs
	} else {
		sid := alHead(ks)
		if (sid > lastSid) {
			st := alGet(h2clistateStreams(cs), sid)
			send(h2clistateWriter(cs), h2wcancelstream(sid))
			send(h2clistreamReplyTo(st), H2StreamDone{From: self(), Sid: sid, Res: res})
			return failStreamsAfterGoaway(
				h2clistateWithStreams(cs, alDel(h2clistateStreams(cs), sid)),
				alTail(ks),
				lastSid,
				res,
			)
		} else {
			return failStreamsAfterGoaway(cs, alTail(ks), lastSid, res)
		}
	}
}

// Handle a GOAWAY frame: unprocessed streams and every queued request fail; no new streams open.
// local
// !caps: !actors
func cliOnGoaway(cs H2CliState, payload string) H2CliState {
	lsid := hp.readU31Be(payload, 0)
	ecode := hp.readU32Be(payload, 4)
	dbg := func() any { if (alLen(payload) > 8) { return alSub(payload, 8, alLen(payload)) }; return "" }()
	res := H2GoAwayErr{LastStreamId: lsid, ErrCode: ecode, Debug: dbg}
	cs1 := failStreamsAfterGoaway(cs, mapKeys(h2clistateStreams(cs)), lsid, res)
	failCliQueue(h2clistateQueue(cs1), self(), res)
	return h2clistateWithGoawayRecvd(h2clistateWithQueue(cs1, nil), true)
}

// Handle a PING frame: answer pings under bounded control credit and resolve the matching waiter of
// a PING ACK.
// local
// !caps: !actors
func cliOnPing(cs H2CliState, flags int64, payload string) *H2CliState {
	pings := h2clistatePings(cs)
	if ((flags & 1) == 0) {
		return cliSendCtl(cs, acrH2FramePing(payload, true))
	} else if (!(alHas(pings, payload))) {
		return cs
	} else {
		w := alGet(pings, payload)
		{
			__xar_t18_tmp933 := h2pingwaitReplyTo(w)
			if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
				_ = nil
			} else {
				rt := __xar_t18_tmp933
				send(rt, H2PingAns{From: self(), Token: h2pingwaitToken(w), Opaque: payload})
			}
		}
		return h2clistateWithPings(cs, alDel(pings, payload))
	}
}

// Dispatch one validated incoming frame on a client connection; nil ends the connection.
// local
// !caps: !actors
func cliOnFrame(cs H2CliState, frame H2Frame) *H2CliState {
	ftype := h2frameFtype(frame)
	flags := h2frameFlags(frame)
	sid := h2frameStreamId(frame)
	payload := h2framePayload(frame)
	writer := h2clistateWriter(cs)
	if (h2clistateContSid(cs) > 0) {
		return cliOnContinuation(cs, frame)
	} else if ((!alTruthy(h2clistateGotSettings(cs))) && (!((ftype == 4) && ((flags & 1) == 0)))) {
		return cliFatal(cs, 1, "first server frame must be SETTINGS")
	} else if (ftype == 9) {
		return cliFatal(cs, 1, "unexpected CONTINUATION frame")
	} else if (ftype == 4) {
		if (!((flags & 1) == 0)) {
			return cs
		} else {
			return cliOnSettings(cs, payload)
		}
	} else if (ftype == 6) {
		return cliOnPing(cs, flags, payload)
	} else if (ftype == 8) {
		if ((!(sid == 0)) && alTruthy(cliIdleP(cs, sid))) {
			return cliFatal(cs, 1, "WINDOW_UPDATE on idle stream")
		} else {
			send(writer, h2wwindowupdate(sid, hp.readU31Be(payload, 0)))
			return cs
		}
	} else if (ftype == 3) {
		if alTruthy(cliIdleP(cs, sid)) {
			return cliFatal(cs, 1, "RST_STREAM on idle stream")
		} else if alHas(h2clistateStreams(cs), sid) {
			send(writer, h2wcancelstream(sid))
			return cliStreamDone(cs, sid, H2StreamReset{StreamId: sid, ErrCode: hp.readU32Be(payload, 0)})
		} else {
			return cs
		}
	} else if (ftype == 7) {
		return cliOnGoaway(cs, payload)
	} else if (ftype == 5) {
		return cliFatal(cs, 1, "PUSH_PROMISE received with ENABLE_PUSH=0")
	} else if (ftype == 1) {
		if alTruthy(cliIdleP(cs, sid)) {
			return cliFatal(cs, 1, "HEADERS on idle stream")
		} else {
			frag := hp.stripHeadersEnvelope(flags, payload)
			es := (!((flags & 1) == 0))
			eh := (!((flags & 4) == 0))
			if (!alTruthy(eh)) {
				return h2clistateWithContEs(h2clistateWithContChunks(h2clistateWithContSid(cs, sid), []any{frag}), es)
			} else {
				return cliFinishHeaders(cs, sid, frag, es)
			}
		}
	} else if (ftype == 0) {
		return cliOnData(cs, frame)
	} else {
		return cs
	}
}

// Queue a new request with the next stream ID (sent as soon as a concurrency slot is free).
// local
// !caps: !actors
func cliOnReq(cs H2CliState, replyTo AlPid[H2ClientReply], method string, path string, headers map[string]string, body string) H2CliState {
	sid := h2clistateNextSid(cs)
	cself := self()
	if (alTruthy(h2clistateGoawayRecvd(cs)) ||
		(sid > 2147483647) ||
		(alLen(h2clistateQueue(cs)) >= 4096)) {
		send(replyTo, H2StreamStarted{From: cself, Sid: -1})
		return cs
	} else {
		send(replyTo, H2StreamStarted{From: cself, Sid: sid})
		return cliDispatch(
			h2clistateWithNextSid(
				h2clistateWithQueue(
					cs,
					append(h2clistateQueue(cs), []any{makeH2cliqueued(sid, replyTo, method, path, headers, body)}),
				),
				alWrap((sid + 2)),
			),
		)
	}
}

// Return t when q holds a queued request for sid.
// local
func cliQueueHas(q []H2CliQueued, sid int64) bool {
	if (q == nil) {
		return nil
	} else if (h2cliqueuedSid(alHead(q)) == sid) {
		return true
	} else {
		return cliQueueHas(alTail(q), sid)
	}
}

// Remove the queued request for sid from q.
// local
func cliQueueRemove(q []H2CliQueued, sid int64, acc []H2CliQueued) []H2CliQueued {
	if (q == nil) {
		return reverse(acc)
	} else if (h2cliqueuedSid(alHead(q)) == sid) {
		return cliQueueRemove(alTail(q), sid, acc)
	} else {
		return cliQueueRemove(alTail(q), sid, alCons(alHead(q), acc))
	}
}

// Cancel stream sid locally: RST_STREAM an open stream, or drop a queued (never sent) request.
// local
// !caps: !actors
func cliCancelStream(cs H2CliState, sid int64, errCode int64) H2CliState {
	if alHas(h2clistateStreams(cs), sid) {
		send(h2clistateWriter(cs), h2wcancelandreset(sid, errCode))
		return cliDispatch(h2clistateWithStreams(cs, alDel(h2clistateStreams(cs), sid)))
	} else {
		return h2clistateWithQueue(cs, cliQueueRemove(h2clistateQueue(cs), sid, nil))
	}
}

// Find the payload key of the oldest stale (timed-out, reply-to=nil) PING entry, or nil if none.
// local
func cliOldestStalePing(pings map[string]H2PingWait, ks []string, bestK *string, bestTok int64) *string {
	if (ks == nil) {
		return bestK
	} else {
		k := alHead(ks)
		w := pings[k]
		tok := h2pingwaitToken(w)
		if ((h2pingwaitReplyTo(w) == nil) && ((bestK == nil) || (tok < bestTok))) {
			return cliOldestStalePing(pings, alTail(ks), k, tok)
		} else {
			return cliOldestStalePing(pings, alTail(ks), bestK, bestTok)
		}
	}
}

// Register a PING waiter; refuses any payload already in the 64-slot table (live or stale) to
// prevent ACK aliasing, and refuses when all 64 slots hold live waiters. When full for a distinct
// fresh payload, evicts the oldest stale timed-out entry so transient timeouts cannot wedge PINGs.
// local
// !caps: !actors
func cliOnPingReq(cs H2CliState, replyTo AlPid[H2ClientReply], opaque8 string) H2CliState {
	pings0 := h2clistatePings(cs)
	cself := self()
	tok := h2clistatePingSeq(cs)
	evict := func() any { if ((!(alHas(pings0, opaque8))) && (alLen(pings0) >= 64)) { return cliOldestStalePing(pings0, mapKeys(pings0), nil, 0) }; return nil }()
	pings := func() any { if (evict == nil) { return pings0 }; return alDel(pings0, evict) }()
	if (alHas(pings, opaque8) || (alLen(pings) >= 64)) {
		send(replyTo, H2PingStarted{From: cself, Token: -1})
		return cs
	} else {
		send(h2clistateWriter(cs), h2wsendraw(acrH2FramePing(opaque8, nil)))
		send(replyTo, H2PingStarted{From: cself, Token: tok})
		return h2clistateWithPingSeq(
			h2clistateWithPings(cs, alPut(pings, opaque8, makeH2pingwait(tok, replyTo))),
			alWrap((tok + 1)),
		)
	}
}

// Mark the waiter holding token as stale so its late ACK is absorbed without answering anyone.
// local
func cliPingCancelLoop(pings map[string]H2PingWait, ks []string, tok int64) map[string]H2PingWait {
	if (ks == nil) {
		return pings
	} else {
		w := pings[alHead(ks)]
		if (h2pingwaitToken(w) == tok) {
			return alNarrow[map[string]H2PingWait](alPut(pings, alHead(ks), makeH2pingwait(tok, nil)))
		} else {
			return cliPingCancelLoop(pings, alTail(ks), tok)
		}
	}
}

// Client connection coordinator loop: multiplexes streams, flow control, PING, RST_STREAM, and GOAWAY.
// local
// !caps: !actors
func h2CliCoordLoop(cs H2CliState) AlSym {
	cself := self()
	writer := h2clistateWriter(cs)
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(H2CliReq); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		method := __xar_v.Method
		_ = method
		path := __xar_v.Path
		_ = path
		headers := __xar_v.Headers
		_ = headers
		body := __xar_v.Body
		_ = body
		return h2CliCoordLoop(cliOnReq(cs, replyTo, method, path, headers, body))
	}
	if __xar_v, ok := __xar_msg.(H2CliPing); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		opaque8 := __xar_v.Opaque8
		_ = opaque8
		return h2CliCoordLoop(cliOnPingReq(cs, replyTo, opaque8))
	}
	if __xar_v, ok := __xar_msg.(H2CliPingCancel); ok {
		tok := __xar_v.Token
		_ = tok
		pings := h2clistatePings(cs)
		return h2CliCoordLoop(h2clistateWithPings(cs, cliPingCancelLoop(pings, mapKeys(pings), tok)))
	}
	if __xar_v, ok := __xar_msg.(H2CliReset); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		sid := __xar_v.Sid
		_ = sid
		errCode := __xar_v.ErrCode
		_ = errCode
		known := alOr(
			alHas(h2clistateStreams(cs), sid),
			func() any {
				return cliQueueHas(h2clistateQueue(cs), sid)
			},
		)
		send(replyTo, H2ResetAns{From: cself, Ok: known})
		return h2CliCoordLoop(cliCancelStream(cs, sid, errCode))
	}
	if __xar_v, ok := __xar_msg.(H2CliCancel); ok {
		sid := __xar_v.Sid
		_ = sid
		return h2CliCoordLoop(cliCancelStream(cs, sid, 8))
	}
	if __xar_v, ok := __xar_msg.(H2CliWriterEv); ok {
		sid := __xar_v.Sid
		_ = sid
		kind := __xar_v.Kind
		_ = kind
		if ((kind == 1) && alHas(h2clistateStreams(cs), sid)) {
			return h2CliCoordLoop(cliStreamDone(cs, sid, H2StreamReset{StreamId: sid, ErrCode: 3}))
		} else {
			return h2CliCoordLoop(cs)
		}
	}
	if _, ok := __xar_msg.(H2CliCtlAck); ok {
		return h2CliCoordLoop(h2clistateWithCtlPending(cs, hp.fxMax(0, alWrap((h2clistateCtlPending(cs) - 1)))))
	}
	if __xar_v, ok := __xar_msg.(H2CliClose); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		monitor(writer)
		send(writer, h2wgoawayandclose(0, 0, "client close", nil))
		closedOk := func() any {
			__xar_msg_2 := alRecvTimeout(2000) // recv-match
			if __xar_msg_2 == nil {
				return nil
			} else {
				__xar_m := alAt(__xar_msg_2, 1)
				if (alIsPair(__xar_m) &&
					(alHead(__xar_m) == alSym("down")) &&
					(alIsPair(alTail(__xar_m)) &&
						(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
					p := alHead(alTail(__xar_m))
					_ = p
					if alEqual(p, writer) {
						return true
					}
				}
				return nil
			}
		}()
		cliWakeReader(cs)
		cliFailEverything(cs, H2Err{Detail: "client closed"})
		send(replyTo, H2CloseAns{From: cself, Ok: closedOk})
		return alSym("closed")
	}
	if _, ok := __xar_msg.(H2CliInEof); ok {
		send(writer, h2wstop(nil))
		cliWakeReader(cs)
		cliFailEverything(cs, H2Err{Detail: "connection closed"})
		return alSym("eof")
	}
	if __xar_v, ok := __xar_msg.(H2CliInErr); ok {
		code := __xar_v.Code
		_ = code
		detail := __xar_v.Detail
		_ = detail
		send(writer, h2wgoawayandclose(0, code, detail, nil))
		cliWakeReader(cs)
		cliFailEverything(cs, H2Err{Detail: detail})
		return alSym("proto-err")
	}
	if __xar_v, ok := __xar_msg.(H2CliInFrame); ok {
		frame := __xar_v.Frame
		_ = frame
		__xar_t18_tmp933 := cliOnFrame(cs, frame)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
			return alSym("closed")
		} else {
			r := __xar_t18_tmp933
			return h2CliCoordLoop(cliGrantCredit(r))
		}
	}
	panic("non-exhaustive")
}

// Establish an HTTP/2 client connection over a transport with an explicit response body bound;
// the coordinator owns its writer (to receive stream lifecycle events) and reader.
// !caps: (!io !actors)
func acrH2ConnectTransportOpts(tr H2Transport, authority string, scheme string, maxBody int64) *H2Client {
	initWire := alCat(acrH2Preface(), acrH2FrameSettings([]any{alCons(2, 0), alCons(4, 65535), alCons(5, 16384), alCons(6, acrH2MaxHeaderList())}))
	ok := transportWriteAll(tr, initWire, 10000)
	if (!alTruthy(ok)) {
		transportClose(tr, 5000)
		return nil
	} else {
		coord := spawn(
			func() any {
				cself := self()
				writer := spawn(
					func() any {
						return h2WriterLoop(
							makeH2wstate(
								tr,
								acrH2HpackNew(4096),
								65535,
								65535,
								16384,
								map[any]any{},
								nil,
								nil,
								nil,
								cself,
								outbufNew(),
								nil,
							),
						)
					},
					nil,
				)
				var reader AlPid[H2readermsg] = spawn(
					func() any {
						transportWatch(tr)
						return h2CliReaderLoop(tr, "", 0, 16384, cself, acrH2ReaderWindow())
					},
					nil,
				)
				return h2CliCoordLoop(
					makeH2clistate(
						writer,
						reader,
						authority,
						scheme,
						1,
						0,
						acrH2HpackNew(4096),
						map[any]any{},
						nil,
						map[any]any{},
						0,
						0,
						nil,
						nil,
						65535,
						0,
						65535,
						16384,
						4096,
						2147483647,
						nil,
						nil,
						maxBody,
						0,
						0,
						0,
					),
				)
			},
			nil,
		)
		return makeH2client(coord, authority, scheme)
	}
}

// Establish an HTTP/2 client connection over an existing pluggable H2Transport (h2c or TLS ALPN h2).
// !caps: (!io !actors)
func acrH2ConnectTransport(tr H2Transport, authority string, scheme string) *H2Client {
	return acrH2ConnectTransportOpts(tr, authority, scheme, acrH2DefaultMaxBody())
}

// Connect a cleartext HTTP/2 (h2c) client to host:port with an explicit response body bound.
// !caps: (!io !actors)
func acrH2ConnectOpts(host string, port int64, maxBody int64) *H2Client {
	__xar_t18_tmp933 := net.acrTcpConnectOpt(host, port, 10000)
	if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp933) {
		return nil
	} else {
		fd := __xar_t18_tmp933
		return acrH2ConnectTransportOpts(acrH2TcpTransport(fd), alCat(host, ":", alStr(port)), "http", maxBody)
	}
}

// Connect a cleartext HTTP/2 (h2c) client to host:port over ACR non-blocking TCP.
// !caps: (!io !actors)
func acrH2Connect(host string, port int64) *H2Client {
	return acrH2ConnectOpts(host, port, acrH2DefaultMaxBody())
}

// Emit one liveness-sliced coordinator await helper (zero leaked monitors, drains final reply on exit).
// macro
func defH2CoordAwait(name any, extraParams any, extraArgs any, retTy any, pat any, guard any, okExpr any, deadExpr any, tmoExpr any) any {
	return alQuasiquote(alList(alSym("def-"), alUnquote(name), alList(alList(alSym("coord"), alList(alSym("pid"), alSym("h2clientcmd"))), alUnquoteSplice(extraParams), alList(alSym("slice"), alSym("i64")), alList(alSym("rem"), alSym("i64"))), alSym("->"), alUnquote(retTy), alSym("!actors"), alList(alSym("let*"), alList(alList(alSym("w"), alList(alSym("cond"), alList(alList(alSym("fx<="), alSym("rem"), 0), 0), alList(alList(alSym("fx<"), alSym("rem"), alSym("slice")), alSym("rem")), alList(true, alSym("slice")))), alList(alSym("got"), alList(alSym("recv-match"), alList(alUnquote(pat), alSym(":when"), alUnquote(guard), alList(alSym("cons"), true, alUnquote(okExpr))), alList(alList(alSym(":after"), alSym("w")), alList(alSym("cons"), nil, alUnquote(tmoExpr)))))), alList(alSym("cond"), alList(alList(alSym("car"), alSym("got")), alList(alSym("cdr"), alSym("got"))), alList(alList(alSym("fx<="), alList(alSym("fx-"), alSym("rem"), alSym("w")), 0), alUnquote(tmoExpr)), alList(alList(alSym("__acr_rt_pid_alive"), alSym("coord")), alList(alUnquote(name), alSym("coord"), alUnquoteSplice(extraArgs), alList(alSym("if"), alList(alSym("fx<"), alSym("slice"), 250), alList(alSym("fx*"), alSym("slice"), 2), 500), alList(alSym("fx-"), alSym("rem"), alSym("w")))), alList(true, alList(alSym("recv-match"), alList(alUnquote(pat), alSym(":when"), alUnquote(guard), alUnquote(okExpr)), alList(alList(alSym(":after"), 0), alUnquote(deadExpr))))))))
}

func init() {
	defH2CoordAwait(
		h2AwaitStarted,
		nil,
		nil,
		i64,
		H2StreamStarted{From: from, Sid: s},
		alEqual(from, coord),
		s,
		-1,
		-1,
	)
}

func init() {
	defH2CoordAwait(
		h2AwaitDone,
		sid(i64)(),
		sid(),
		h2result,
		H2StreamDone{From: from, Sid: rsid, Res: res},
		(alEqual(from, coord) && (rsid == sid)),
		res,
		H2Err{Detail: "connection closed"},
		H2Err{Detail: "request timeout"},
	)
}

func init() {
	defH2CoordAwait(
		h2AwaitReset,
		nil,
		nil,
		bool,
		H2ResetAns{From: from, Ok: ok},
		alEqual(from, coord),
		ok,
		nil,
		nil,
	)
}

func init() {
	defH2CoordAwait(
		h2AwaitPingTok,
		nil,
		nil,
		i64,
		H2PingStarted{From: from, Token: tk},
		alEqual(from, coord),
		tk,
		-1,
		-1,
	)
}

func init() {
	defH2CoordAwait(
		h2AwaitPingAns,
		tok(i64)(),
		tok(),
		P(str),
		H2PingAns{From: from, Token: tk, Opaque: ans},
		(alEqual(from, coord) && (tk == tok)),
		ans,
		nil,
		nil,
	)
}

// Start an asynchronous HTTP/2 request on client, returning its H2StreamHandle (sid -1 if closed/timeout).
// !caps: !actors
func acrH2RequestAsync(client H2Client, method string, path string, headers map[string]string, body string) H2StreamHandle {
	return acrH2RequestAsyncWithin(client, method, path, headers, body, 10000)
}

// acr-h2-request-async waiting at most admit-ms for the stream ID; fast-fails immediately when coord is dead.
// !caps: !actors
func acrH2RequestAsyncWithin(client H2Client, method string, path string, headers map[string]string, body string, admitMs int64) H2StreamHandle {
	coord := h2clientCoord(client)
	if (!alTruthy(__acr_rt_pid_alive(coord))) {
		return makeH2streamhandle(-1, coord)
	} else {
		send(coord, H2CliReq{ReplyTo: self(), Method: method, Path: path, Headers: headers, Body: body})
		return makeH2streamhandle(h2AwaitStarted(coord, 25, hp.fxMax(admitMs, 0)), coord)
	}
}

// Wait up to timeout-ms for an asynchronous HTTP/2 stream handle to complete, fast-failing if coord dies.
// !caps: !actors
func acrH2Await(handle H2StreamHandle, timeoutMs int64) H2Result {
	sid := h2streamhandleStreamId(handle)
	coord := h2streamhandleCoord(handle)
	if (sid < 0) {
		return H2Err{Detail: "stream failed to start"}
	} else if (!alTruthy(__acr_rt_pid_alive(coord))) {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return H2Err{Detail: "connection closed"}
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(H2StreamDone); ok {
				from := __xar_v.From
				_ = from
				rsid := __xar_v.Sid
				_ = rsid
				res := __xar_v.Res
				_ = res
				if (alEqual(from, coord) && (rsid == sid)) {
					return res
				}
			}
			panic("non-exhaustive")
		}
	} else {
		return h2AwaitDone(coord, sid, 25, hp.fxMax(timeoutMs, 0))
	}
}

// Perform a synchronous request with a deadline; on timeout the stream is cancelled (RST_STREAM CANCEL or dequeued).
// !caps: !actors
func acrH2RequestTimeout(client H2Client, method string, path string, headers map[string]string, body string, timeoutMs int64) H2Result {
	h := acrH2RequestAsync(client, method, path, headers, body)
	r := acrH2Await(h, timeoutMs)
	__xar_m := r
	if __xar_v, ok := __xar_m.(H2Err); ok {
		d := __xar_v.Detail
		_ = d
		if (alEqual(d, "request timeout") && (h2streamhandleStreamId(h) >= 0)) {
			send(h2streamhandleCoord(h), H2CliCancel{Sid: h2streamhandleStreamId(h)})
		}
		return r
	}
	return r
}

// Perform a synchronous HTTP/2 request on client (30 s deadline) and return its H2Result.
// !caps: !actors
func acrH2Request(client H2Client, method string, path string, headers map[string]string, body string) H2Result {
	return acrH2RequestTimeout(client, method, path, headers, body, 30000)
}

// Cancel an active or queued client stream (RST_STREAM err-code); fast-fails immediately if coord is dead.
// !caps: !actors
func acrH2ResetStream(client H2Client, streamId int64, errCode int64) bool {
	coord := h2clientCoord(client)
	if (!alTruthy(__acr_rt_pid_alive(coord))) {
		return nil
	} else {
		send(coord, H2CliReset{ReplyTo: self(), Sid: streamId, ErrCode: errCode})
		return h2AwaitReset(coord, 25, 5000)
	}
}

// Cancel a client stream like acr-h2-reset-stream with CANCEL (8) without waiting for an answer.
// !caps: !actors
func acrH2CancelStream(client H2Client, streamId int64) bool {
	send(h2clientCoord(client), H2CliCancel{Sid: streamId})
	return true
}

// Send an HTTP/2 PING with an 8-byte opaque payload and wait up to timeout-ms for its ACK; fast-fails if coord died.
// !caps: !actors
func acrH2Ping(client H2Client, opaque8 string, timeoutMs int64) *string {
	coord := h2clientCoord(client)
	if ((!(alLen(opaque8) == 8)) || (!alTruthy(__acr_rt_pid_alive(coord)))) {
		return nil
	} else {
		send(coord, H2CliPing{ReplyTo: self(), Opaque8: opaque8})
		tok := h2AwaitPingTok(coord, 25, 5000)
		if (tok < 0) {
			return nil
		} else {
			ans := h2AwaitPingAns(coord, tok, 25, hp.fxMax(timeoutMs, 0))
			if (ans == nil) {
				send(coord, H2CliPingCancel{Token: tok})
				return nil
			} else {
				return ans
			}
		}
	}
}

// Gracefully close an HTTP/2 client connection by sending GOAWAY(NO_ERROR) and closing transport.
// !caps: !actors
func acrH2Close(client H2Client) bool {
	me := self()
	coord := h2clientCoord(client)
	if (!alTruthy(__acr_rt_pid_alive(coord))) {
		return nil
	} else {
		monitor(coord)
		send(coord, H2CliClose{ReplyTo: me})
		__xar_msg := alRecvTimeout(5000) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(H2CloseAns); ok {
				from := __xar_v.From
				_ = from
				ok := __xar_v.Ok
				_ = ok
				if alEqual(from, coord) {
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
					return ok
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
			panic("non-exhaustive")
		}
	}
}

