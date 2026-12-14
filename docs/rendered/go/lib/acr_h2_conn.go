// [Alien pure view (go) | 96 fns, 16 structs | 31 effectful]
package acr_h2_conn

// Alien semantics helpers used below
type AlSym string

type AlPid[M any] any

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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
func alRecvTimeout(ms int64) any { _ = ms; return nil }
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

// module acr_h2_conn

// export: h2pendingdata, make-h2pendingdata, h2pendingdata-sid, h2pendingdata-data, h2pendingdata-off, h2pendingdata-end-stream, h2writercmd, h2wsendraw, h2wsendctl, h2wopenstream, h2wsendreq, h2wsendresp, h2wwindowupdate, h2wpeersettings, h2wcancelstream, h2wcancelandreset, h2wresetifopen, h2wgoaway, h2wgoawayandclose, h2wstop, h2srvstream, make-h2srvstream, h2srvstream-method, h2srvstream-path, h2srvstream-scheme, h2srvstream-authority, h2srvstream-headers, h2srvstream-body-chunks, h2srvstream-recv-bytes, h2srvstream-clen, h2srvstream-recv-win, h2srvstream-recv-consumed, h2srvcoordmsg, h2srvinframe, h2srvinerr, h2srvineof, h2srvwriterev, h2srvwriterevs, h2srvctlack, h2srvworkerdone, h2srvworkeridleexit, h2srvstopconn, h2readermsg, h2rdcredit, h2rdstop, h2srvstate, make-h2srvstate, h2srvstate-writer, h2srvstate-hpack, h2srvstate-streams, h2srvstate-active, h2srvstate-cont-sid, h2srvstate-cont-chunks, h2srvstate-cont-es, h2srvstate-conn-win, h2srvstate-conn-consumed, h2srvstate-last-sid, h2srvstate-got-settings, h2srvstate-max-body, h2srvstate-max-streams, h2srvstate-buffered, h2srvstate-buf-max, h2srvstate-ctl-pending, h2srvstate-with-hpack, h2srvstate-with-streams, h2srvstate-with-active, h2srvstate-with-cont-sid, h2srvstate-with-cont-chunks, h2srvstate-with-cont-es, h2srvstate-with-conn-win, h2srvstate-with-conn-consumed, h2srvstate-with-last-sid, h2srvstate-with-buffered, h2srvstate-with-ctl-pending, h2srvstate-workers, h2srvstate-idle, h2srvstate-wsid, h2workermsg, h2wkrun, h2wkpooled, h2wkstop, h2srvmgrmsg, h2mgraccept, h2mgraccepterdone, h2mgrconndone, h2mgrstop, h2mgrstopped, h2acceptmsg, h2acceptstop, h2exactres, h2exactok, h2exacteof, h2parsedheaders, h2parsedheaders-err, h2parsedheaders-method, h2parsedheaders-path, h2parsedheaders-scheme, h2parsedheaders-authority, h2parsedheaders-status, h2parsedheaders-headers, h2parsedheaders-clen, readframeres, make-readframeres, readframeres-tag, readframeres-frame, readframeres-err-code, readframeres-err-detail, readframeres-rest, readframeres-off, reader-refill, parse-header-block, map-to-header-pairs, drop-pending-stream, adjust-stream-wins, stream-wins-overflow-p, writer-ack, writer-ack-close, reader-await-credit, header-block-too-big, active-set, active-clear, srv-idle-p, srv-wake-reader, srv-goaway, srv-drop-stream, srv-send-ctl, srv-grant-credit, srv-reset-stream, srv-reset-stream-checked, srv-check-writer-flood, srv-apply-writer-ev, srv-apply-writer-evs, srv-await-slot, srv-clear-cont, srv-on-settings, stop-all-srv-conns, h2-srv-mgr-drain, h2-accept-loop, h2writerack, h2wdone, h2wcloseresult, srv-pool-cap, srv-worker-take, srv-worker-assign, srv-worker-cancel, srv-worker-done, srv-worker-down, srv-worker-idle-exit, srv-stop-workers, srv-worker-verdict, srv-small-job-p, h2srvmgrreply, h2outbuf, h2outbuf-bytes, h2outbuf-evs, outbuf-new, outbuf-push, outbuf-defer, outbuf-drop-bytes, outbuf-wire, outbuf-fits-p, outbuf-full-p, outbuf-idle-p, outbuf-data-limit, h2resphpcache, resp-hpack-encode, h2wsendinfo, srv-send-resp, srv-note-open, srv-on-rst

// import acr_net as net

// import acr_h2_hpack

// import http1_lex as h1x

// Cached HPACK response header block when a response's headers are already indexed without mutating HpackCtx.
type H2RespHpCache struct {
	St int64
	Hdrs map[string]string
	Hp Hpackctx
	Blk string
}

func makeH2resphpcache(st int64, hdrs map[string]string, hp Hpackctx, blk string) H2RespHpCache {
	return H2RespHpCache{St: st, Hdrs: hdrs, Hp: hp, Blk: blk}
}

// Pending outbound DATA buffer for one stream awaiting connection or stream flow-control window.
type H2PendingData struct {
	Sid int64
	Data string
	Off int64
	EndStream bool
}

func makeH2pendingdata(sid int64, data string, off int64, endStream bool) H2PendingData {
	return H2PendingData{Sid: sid, Data: data, Off: off, EndStream: endStream}
}

// Frames the writer encoded but has not yet handed to the transport (newest first), flushed as one
// write; evs holds coordinator events (-1 = control-reply ack, else sid*2+kind) released after it.
type H2OutBuf struct {
	Chunks []string
	Bytes int64
	Frames int64
	Evs []int64
}

func makeH2outbuf(chunks []string, bytes int64, frames int64, evs []int64) H2OutBuf {
	return H2OutBuf{Chunks: chunks, Bytes: bytes, Frames: frames, Evs: evs}
}

// Commands accepted by a connection's dedicated writer actor.
type H2WriterCmd interface {
	isH2WriterCmd()
}

type H2WSendRaw struct {
	Wire string
}

func (H2WSendRaw) isH2WriterCmd() {}

type H2WSendCtl struct {
	Wire string
}

func (H2WSendCtl) isH2WriterCmd() {}

type H2WOpenStream struct {
	Sid int64
}

func (H2WOpenStream) isH2WriterCmd() {}

type H2WSendReq struct {
	Sid int64
	Method string
	Path string
	Scheme string
	Authority string
	Headers map[string]string
	Body string
}

func (H2WSendReq) isH2WriterCmd() {}

type H2WSendResp struct {
	Sid int64
	Status int64
	Headers map[string]string
	Body string
}

func (H2WSendResp) isH2WriterCmd() {}

type H2WSendInfo struct {
	Sid int64
	Headers map[string]string
}

func (H2WSendInfo) isH2WriterCmd() {}

type H2WWindowUpdate struct {
	Sid int64
	Inc int64
}

func (H2WWindowUpdate) isH2WriterCmd() {}

type H2WPeerSettings struct {
	MaxFrame int64
	InitWin int64
	HdrTbl int64
	MinHdrTbl int64
	PeakInitWin int64
}

func (H2WPeerSettings) isH2WriterCmd() {}

type H2WCancelStream struct {
	Sid int64
}

func (H2WCancelStream) isH2WriterCmd() {}

type H2WCancelAndReset struct {
	Sid int64
	ErrCode int64
}

func (H2WCancelAndReset) isH2WriterCmd() {}

type H2WResetIfOpen struct {
	Sid int64
	ErrCode int64
}

func (H2WResetIfOpen) isH2WriterCmd() {}

type H2WGoAway struct {
	LastSid int64
	ErrCode int64
	Debug string
}

func (H2WGoAway) isH2WriterCmd() {}

type H2WGoAwayAndClose struct {
	LastSid int64
	ErrCode int64
	Debug string
	ReplyTo *AlPid[H2WriterAck]
}

func (H2WGoAwayAndClose) isH2WriterCmd() {}

type H2WStop struct {
	ReplyTo *AlPid[H2WriterAck]
}

func (H2WStop) isH2WriterCmd() {}

// Synchronous completion acknowledgement from the writer actor on shutdown.
type H2WriterAck interface {
	isH2WriterAck()
}

type H2WDone struct {
	From AlPid[H2WriterCmd]
}

func (H2WDone) isH2WriterAck() {}

type H2WCloseResult struct {
	From AlPid[H2WriterCmd]
	Ok bool
}

func (H2WCloseResult) isH2WriterAck() {}

// Per-stream server receive assembly state (clen is -1 when no content-length was received).
type H2SrvStream struct {
	Method string
	Path string
	Scheme string
	Authority string
	Headers map[string]string
	BodyChunks []string
	RecvBytes int64
	Clen int64
	RecvWin int64
	RecvConsumed int64
}

func makeH2srvstream(method string, path string, scheme string, authority string, headers map[string]string, bodyChunks []string, recvBytes int64, clen int64, recvWin int64, recvConsumed int64) H2SrvStream {
	return H2SrvStream{Method: method, Path: path, Scheme: scheme, Authority: authority, Headers: headers, BodyChunks: bodyChunks, RecvBytes: recvBytes, Clen: clen, RecvWin: recvWin, RecvConsumed: recvConsumed}
}

// Messages to a pooled per-connection handler worker: run one complete request of stream sid, the
// coordinator's verdict on a finished job (pooled for reuse), or exit.
type H2WorkerMsg interface {
	isH2WorkerMsg()
}

type H2WkRun struct {
	Sid int64
	Method string
	Path string
	Scheme string
	Authority string
	Headers map[string]string
	Trailers map[string]string
	Body string
}

func (H2WkRun) isH2WorkerMsg() {}

type H2WkPooled struct{}

func (H2WkPooled) isH2WorkerMsg() {}

type H2WkStop struct{}

func (H2WkStop) isH2WorkerMsg() {}

// Incoming frame events, writer/worker lifecycle events, and control signals for a server connection.
// H2SrvWorkerDone reports a clean handler completion (reuse nil after a large body: retire, do not pool the
// worker); H2SrvWorkerIdleExit asks to retire an idle worker.
type H2SrvCoordMsg interface {
	isH2SrvCoordMsg()
}

type H2SrvInFrame struct {
	Frame H2frame
}

func (H2SrvInFrame) isH2SrvCoordMsg() {}

type H2SrvInErr struct {
	Code int64
	Detail string
}

func (H2SrvInErr) isH2SrvCoordMsg() {}

type H2SrvInEof struct{}

func (H2SrvInEof) isH2SrvCoordMsg() {}

type H2SrvWriterEv struct {
	Sid int64
	Kind int64
}

func (H2SrvWriterEv) isH2SrvCoordMsg() {}

type H2SrvWriterEvs struct {
	Evs []int64
}

func (H2SrvWriterEvs) isH2SrvCoordMsg() {}

type H2SrvCtlAck struct{}

func (H2SrvCtlAck) isH2SrvCoordMsg() {}

type H2SrvWorkerDone struct {
	Sid int64
	W AlPid[H2WorkerMsg]
	Reuse bool
}

func (H2SrvWorkerDone) isH2SrvCoordMsg() {}

type H2SrvWorkerIdleExit struct {
	W AlPid[H2WorkerMsg]
}

func (H2SrvWorkerIdleExit) isH2SrvCoordMsg() {}

type H2SrvStopConn struct{}

func (H2SrvStopConn) isH2SrvCoordMsg() {}

// Receive credit a coordinator grants its frame reader actor, bounding frames in flight between them
// so a flood cannot grow the coordinator mailbox without limit.
type H2ReaderMsg interface {
	isH2ReaderMsg()
}

type H2RdCredit struct {
	N int64
}

func (H2RdCredit) isH2ReaderMsg() {}

type H2RdStop struct{}

func (H2RdStop) isH2ReaderMsg() {}

// Complete server connection coordinator state; active maps a stream ID to a bit set
// (1 = stream open until its response ends or it is reset, 2 = handler still running). buffered is
// the total request-body bytes held across live streams (bounded by buf-max), ctl-pending counts
// control replies handed to the writer but not yet flushed, ctl-recv counts PING/SETTINGS frames
// received on this connection, and rd-consumed counts frames awaiting a reader credit refill.
// workers maps each live monitored handler worker to its state (0 idle, sid > 0 running stream sid,
// -sid still running stream sid after the client reset it, srv-retired-tag stopping), idle lists
// the pooled idle workers, and wsid maps a running stream to its worker.
type H2SrvState struct {
	Writer AlPid[H2WriterCmd]
	Reader AlPid[H2ReaderMsg]
	Hpack Hpackctx
	Streams map[int64]H2SrvStream
	Active map[int64]int64
	ContSid int64
	ContChunks []string
	ContEs bool
	ConnWin int64
	ConnConsumed int64
	LastSid int64
	PeerInitWin int64
	PeerMaxFrame int64
	PeerHdrTbl int64
	GotSettings bool
	MaxBody int64
	MaxStreams int64
	Buffered int64
	BufMax int64
	CtlPending int64
	CtlRecv int64
	RdConsumed int64
	Workers map[AlPid[H2WorkerMsg]]int64
	Idle []AlPid[H2WorkerMsg]
	Wsid map[int64]AlPid[H2WorkerMsg]
	StreamsOpened int64
	RstRecv int64
}

func makeH2srvstate(writer AlPid[H2WriterCmd], reader AlPid[H2ReaderMsg], hpack Hpackctx, streams map[int64]H2SrvStream, active map[int64]int64, contSid int64, contChunks []string, contEs bool, connWin int64, connConsumed int64, lastSid int64, peerInitWin int64, peerMaxFrame int64, peerHdrTbl int64, gotSettings bool, maxBody int64, maxStreams int64, buffered int64, bufMax int64, ctlPending int64, ctlRecv int64, rdConsumed int64, workers map[AlPid[H2WorkerMsg]]int64, idle []AlPid[H2WorkerMsg], wsid map[int64]AlPid[H2WorkerMsg], streamsOpened int64, rstRecv int64) H2SrvState {
	return H2SrvState{Writer: writer, Reader: reader, Hpack: hpack, Streams: streams, Active: active, ContSid: contSid, ContChunks: contChunks, ContEs: contEs, ConnWin: connWin, ConnConsumed: connConsumed, LastSid: lastSid, PeerInitWin: peerInitWin, PeerMaxFrame: peerMaxFrame, PeerHdrTbl: peerHdrTbl, GotSettings: gotSettings, MaxBody: maxBody, MaxStreams: maxStreams, Buffered: buffered, BufMax: bufMax, CtlPending: ctlPending, CtlRecv: ctlRecv, RdConsumed: rdConsumed, Workers: workers, Idle: idle, Wsid: wsid, StreamsOpened: streamsOpened, RstRecv: rstRecv}
}

// Messages handled by the server manager / connection tracker actor.
type H2SrvMgrMsg interface {
	isH2SrvMgrMsg()
}

type H2MgrAccept struct {
	Cfd int64
}

func (H2MgrAccept) isH2SrvMgrMsg() {}

type H2MgrAccepterDone struct{}

func (H2MgrAccepterDone) isH2SrvMgrMsg() {}

type H2MgrConnDone struct {
	Cpid AlPid[H2SrvCoordMsg]
}

func (H2MgrConnDone) isH2SrvMgrMsg() {}

type H2MgrStop struct {
	ReplyTo AlPid[H2SrvMgrReply]
}

func (H2MgrStop) isH2SrvMgrMsg() {}

// Reply from the server manager confirming shutdown.
type H2SrvMgrReply interface {
	isH2SrvMgrReply()
}

type H2MgrStopped struct {
	From AlPid[H2SrvMgrMsg]
}

func (H2MgrStopped) isH2SrvMgrReply() {}

// Stop request for the server accept loop actor.
type H2AcceptMsg interface {
	isH2AcceptMsg()
}

type H2AcceptStop struct{}

func (H2AcceptStop) isH2AcceptMsg() {}

// Result of reading exact byte count from a transport with leftover cursor (rest, off).
type H2ExactRes interface {
	isH2ExactRes()
}

type H2ExactOk struct {
	Data string
	Rest string
	Off int64
}

func (H2ExactOk) isH2ExactRes() {}

type H2ExactEof struct{}

func (H2ExactEof) isH2ExactRes() {}

// Validated RFC 9113 header block: err is "" when well-formed, status is -1 when absent,
// and clen is the declared content-length or -1.
type H2ParsedHeaders struct {
	Err string
	Method string
	Path string
	Scheme string
	Authority string
	Status int64
	Headers map[string]string
	Clen int64
}

func makeH2parsedheaders(err string, method string, path string, scheme string, authority string, status int64, headers map[string]string, clen int64) H2ParsedHeaders {
	return H2ParsedHeaders{Err: err, Method: method, Path: path, Scheme: scheme, Authority: authority, Status: status, Headers: headers, Clen: clen}
}

// Result of reading one full validated frame from a transport with leftover cursor (rest, off).
type ReadFrameRes struct {
	Tag AlSym
	Frame *H2frame
	ErrCode int64
	ErrDetail string
	Rest string
	Off int64
}

func makeReadframeres(tag AlSym, frame *H2frame, errCode int64, errDetail string, rest string, off int64) ReadFrameRes {
	return ReadFrameRes{Tag: tag, Frame: frame, ErrCode: errCode, ErrDetail: errDetail, Rest: rest, Off: off}
}

// Frames a coordinator consumes before granting the reader another batch of credit.
func readerRefill() int64 {
	return 32
}

// Return t when c is an RFC 9110 tchar byte valid in lowercase HTTP/2 field names.
// local
func lowerTcharP(c int64) bool {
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

// Return t when c is any RFC 9110 tchar byte (including uppercase ASCII letters for :method).
// local
func tokenByteP(c int64) bool {
	return (((c >= 65) && (c <= 90)) || alTruthy(lowerTcharP(c)))
}

// Check field-name bytes from i against strict lowercase RFC 9110 tchar (RFC 9113 Section 8.2.1).
// local
func hdrNameOkLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if alTruthy(lowerTcharP(alAt(s, i))) {
		return hdrNameOkLoop(s, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// Return t when name is a valid lowercase field name, or a pseudo-header with a valid suffix.
// local
func hdrNameOk(name string) bool {
	n := alLen(name)
	if (n == 0) {
		return nil
	} else if (alAt(name, 0) == 58) {
		return ((n > 1) && alTruthy(hdrNameOkLoop(name, 1, n)))
	} else {
		return hdrNameOkLoop(name, 0, n)
	}
}

// Check field-value bytes from i: HTAB (9), visible ASCII (32..126), or obs-text (>= 128) only.
// local
func hdrValueOkLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		c := alAt(s, i)
		if ((c == 9) || ((c >= 32) && (c <= 126)) || (c >= 128)) {
			return hdrValueOkLoop(s, alWrap((i + 1)), n)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Return t when s[i..n) consists solely of RFC 9110 token bytes.
// local
func tokenOkLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		return (alTruthy(tokenByteP(alAt(s, i))) && alTruthy(tokenOkLoop(s, alWrap((i + 1)), n)))
	}
}

// Return t when s is a non-empty RFC 9110 token (for :method).
// local
func tokenOk(s string) bool {
	return ((alLen(s) > 0) && alTruthy(tokenOkLoop(s, 0, alLen(s))))
}

// Return t when s[i..n) holds valid RFC 3986 scheme continuation bytes.
// local
func schemeTailOk(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		c := alAt(s, i)
		if (((c >= 65) && (c <= 90)) ||
			((c >= 97) && (c <= 122)) ||
			((c >= 48) && (c <= 57)) ||
			(c == 43) ||
			(c == 45) ||
			(c == 46)) {
			return schemeTailOk(s, alWrap((i + 1)), n)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Return t when s is a valid RFC 3986 scheme (ALPHA *( ALPHA / DIGIT / "+" / "-" / "." )).
// local
func schemeOk(s string) bool {
	n := alLen(s)
	return ((n > 0) &&
		alTruthy(func() any {
			c0 := alAt(s, 0)
			return (((c0 >= 65) && (c0 <= 90)) || ((c0 >= 97) && (c0 <= 122)))
		}()) &&
		alTruthy(schemeTailOk(s, 1, n)))
}

// Return t when s[i..n) contains no SP or HTAB bytes.
// local
func noWsLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		c := alAt(s, i)
		if ((c == 32) || (c == 9)) {
			return nil
		} else {
			return noWsLoop(s, alWrap((i + 1)), n)
		}
	}
}

// Return t when s is a valid RFC 9113 Section 8.3.1 :authority or Host value (non-empty host[:port]).
// local
func authorityOk(s string) bool {
	return ((alLen(s) > 0) && alTruthy(h1x.validHostValueP(s)))
}

// Return t when validated authority a carries an explicit ":port" suffix (RFC 9113 Section 8.5 CONNECT).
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

// Return t for message-framing/routing fields forbidden in trailers (RFC 9110 Section 6.5.1).
// local
func forbiddenTrailerP(k string) bool {
	return (alEqual(k, "content-length") || alEqual(k, "host") || alEqual(k, "te"))
}

// Case-insensitive ASCII byte equality over equal-length strings a and b from index i.
// local
func asciiCiEqLoop(a string, b string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		ca := alAt(a, i)
		cb := alAt(b, i)
		la := func() any { if ((ca >= 65) && (ca <= 90)) { return alWrap((ca + 32)) }; return ca }()
		lb := func() any { if ((cb >= 65) && (cb <= 90)) { return alWrap((cb + 32)) }; return cb }()
		if (la == lb) {
			return asciiCiEqLoop(a, b, alWrap((i + 1)), n)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Return t when a and b match under ASCII case-insensitive equality.
// local
func asciiCiEq(a string, b string) bool {
	return ((alLen(a) == alLen(b)) && alTruthy(asciiCiEqLoop(a, b, 0, alLen(a))))
}

// Return t when scheme is "http" or "https" (ASCII case-insensitive).
// local
func httpSchemeP(scheme string) bool {
	return (alTruthy(asciiCiEq(scheme, "http")) || alTruthy(asciiCiEq(scheme, "https")))
}

// Return t for space or horizontal tab.
// local
func hdrWsP(c int64) bool {
	return ((c == 32) || (c == 9))
}

// Return t when a field value has only valid RFC 9110 bytes and no leading or trailing whitespace.
// local
func hdrValueOk(v string) bool {
	n := alLen(v)
	if (n == 0) {
		return true
	} else {
		return ((!(alTruthy(hdrWsP(alAt(v, 0))))) &&
			(!(alTruthy(hdrWsP(alAt(v, alWrap((n - 1))))))) &&
			alTruthy(hdrValueOkLoop(v, 0, n)))
	}
}

// Return t for connection-specific fields that RFC 9113 Section 8.2.2 forbids in HTTP/2.
// local
func connSpecificHdrP(k string) bool {
	return (alEqual(k, "connection") ||
		alEqual(k, "transfer-encoding") ||
		alEqual(k, "keep-alive") ||
		alEqual(k, "proxy-connection") ||
		alEqual(k, "upgrade"))
}

// Parse a 3-digit :status value into 100..599, or -1 when malformed.
// local
func parseStatus(v string) int64 {
	if (!(alLen(v) == 3)) {
		return -1
	} else {
		n := parseDec(v)
		if ((n >= 100) && (n <= 599)) {
			return n
		} else {
			return -1
		}
	}
}

// Separator for a repeated regular field: cookie joins with "; " (RFC 9113 Section 8.2.3), set-cookie
// joins with LF (never valid inside a value, so the split is lossless), and others join with ", ".
// local
func hdrJoinSep(k string) string {
	if alEqual(k, "cookie") {
		return "; "
	} else if alEqual(k, "set-cookie") {
		return "\n"
	} else {
		return ", "
	}
}

// Record one regular field value, newest first, so repeated fields are joined once (linear time).
// local
func hdrFragAdd(frags map[string][]string, k string, v string) map[string][]string {
	return alNarrow[map[string][]string](alPut(frags, k, alCons(v, func() any { if alHas(frags, k) { return frags[k] }; return nil }())))
}

// Join each field's collected values once with its separator into the regular header map.
// local
func hdrJoinFrags(frags map[string][]string, keys []string, hdrs map[string]string) map[string]string {
	if (keys == nil) {
		return hdrs
	} else {
		k := alHead(keys)
		return hdrJoinFrags(frags, alTail(keys), alPut(hdrs, k, stringJoin(reverse(frags[k]), hdrJoinSep(k))))
	}
}

// Return ph marked malformed with detail.
// local
func phFail(ph H2ParsedHeaders, detail string) H2ParsedHeaders {
	return h2parsedheadersWithErr(ph, detail)
}

// Record one request pseudo-header, validating its syntax and rejecting unknown names (mode 0 only).
// local
func phSetReqPseudo(ph H2ParsedHeaders, k string, v string) H2ParsedHeaders {
	if alEqual(k, ":method") {
		if alTruthy(tokenOk(v)) {
			return h2parsedheadersWithMethod(ph, v)
		} else {
			return phFail(ph, "invalid :method")
		}
	} else if alEqual(k, ":path") {
		if ((alLen(v) > 0) && alTruthy(noWsLoop(v, 0, alLen(v)))) {
			return h2parsedheadersWithPath(ph, v)
		} else {
			return phFail(ph, "invalid :path")
		}
	} else if alEqual(k, ":scheme") {
		if alTruthy(schemeOk(v)) {
			return h2parsedheadersWithScheme(ph, v)
		} else {
			return phFail(ph, "invalid :scheme")
		}
	} else if alEqual(k, ":authority") {
		if alTruthy(authorityOk(v)) {
			return h2parsedheadersWithAuthority(ph, v)
		} else {
			return phFail(ph, "invalid :authority")
		}
	} else {
		return phFail(ph, alCat("unknown request pseudo-header ", k))
	}
}

// Record one content-length field, rejecting malformed or conflicting duplicates.
// local
func phAddClen(ph H2ParsedHeaders, v string) H2ParsedHeaders {
	n := parseDec(v)
	old := h2parsedheadersClen(ph)
	if (n < 0) {
		return phFail(ph, "invalid content-length")
	} else if ((old >= 0) && (!(old == n))) {
		return phFail(ph, "conflicting content-length")
	} else if (old >= 0) {
		return ph
	} else {
		return h2parsedheadersWithHeaders(
			h2parsedheadersWithClen(ph, n),
			alPut(h2parsedheadersHeaders(ph), "content-length", v),
		)
	}
}

// Validate header pairs in order for mode 0 (request), 1 (response), or 2 (trailers).
// local
func parseHdrLoop(pairs []struct{ Head string; Tail string }, mode int64, seenReg bool, seen map[string]bool, ph H2ParsedHeaders, frags map[string][]string) H2ParsedHeaders {
	if (!(alEqual(h2parsedheadersErr(ph), ""))) {
		return ph
	} else if (pairs == nil) {
		return finishParsedHeaders(
			h2parsedheadersWithHeaders(ph, hdrJoinFrags(frags, mapKeys(frags), h2parsedheadersHeaders(ph))),
			mode,
			seen,
		)
	} else {
		k := alHead(alHead(pairs))
		v := alTail(alHead(pairs))
		rest := alTail(pairs)
		if (!alTruthy(hdrNameOk(k))) {
			return phFail(ph, "invalid header field name")
		} else if (!alTruthy(hdrValueOk(v))) {
			return phFail(ph, alCat("invalid header field value for ", k))
		} else if (alAt(k, 0) == 58) {
			if alTruthy(seenReg) {
				return phFail(ph, "pseudo-header after regular header")
			} else if (mode == 2) {
				return phFail(ph, "pseudo-header in trailers")
			} else if alHas(seen, k) {
				return phFail(ph, alCat("duplicate pseudo-header ", k))
			} else if (mode == 1) {
				if alEqual(k, ":status") {
					return parseHdrLoop(
						rest,
						mode,
						nil,
						alPut(seen, k, true),
						h2parsedheadersWithStatus(ph, parseStatus(v)),
						frags,
					)
				} else {
					return phFail(ph, alCat("unknown response pseudo-header ", k))
				}
			} else {
				return parseHdrLoop(rest, mode, nil, alPut(seen, k, true), phSetReqPseudo(ph, k, v), frags)
			}
		} else if alTruthy(connSpecificHdrP(k)) {
			return phFail(ph, alCat("connection-specific header ", k))
		} else if ((mode == 2) && alTruthy(forbiddenTrailerP(k))) {
			return phFail(ph, alCat("forbidden trailer header ", k))
		} else if alEqual(k, "te") {
			if ((!(alEqual(v, "trailers"))) || alHas(frags, "te")) {
				return phFail(ph, "TE other than single trailers")
			} else {
				return parseHdrLoop(rest, mode, true, seen, ph, hdrFragAdd(frags, k, v))
			}
		} else if ((mode == 0) && alEqual(k, "host")) {
			if (alHas(frags, "host") || (!alTruthy(authorityOk(v)))) {
				return phFail(ph, "duplicate or invalid host header")
			} else {
				return parseHdrLoop(rest, mode, true, seen, ph, hdrFragAdd(frags, k, v))
			}
		} else if alEqual(k, "content-length") {
			return parseHdrLoop(rest, mode, true, seen, phAddClen(ph, v), frags)
		} else {
			return parseHdrLoop(rest, mode, true, seen, ph, hdrFragAdd(frags, k, v))
		}
	}
}

// Apply the required pseudo-header and host/:authority consistency rules once all fields are parsed.
// local
func finishParsedHeaders(ph H2ParsedHeaders, mode int64, seen map[string]bool) H2ParsedHeaders {
	method := h2parsedheadersMethod(ph)
	path := h2parsedheadersPath(ph)
	scheme := h2parsedheadersScheme(ph)
	auth := h2parsedheadersAuthority(ph)
	hdrs := h2parsedheadersHeaders(ph)
	hostV := func() any { if alHas(hdrs, "host") { return alGet(hdrs, "host") }; return "" }()
	if (mode == 1) {
		st := h2parsedheadersStatus(ph)
		if (st < 100) {
			return phFail(ph, "missing or invalid :status")
		} else if (st == 101) {
			return phFail(ph, ":status 101 is not allowed in HTTP/2")
		} else if ((h2parsedheadersClen(ph) >= 0) && ((st < 200) || (st == 204))) {
			return phFail(ph, "content-length forbidden on 1xx/204 response")
		} else {
			return ph
		}
	} else if (mode == 2) {
		return ph
	} else if ((!(alHas(seen, ":method"))) || (alLen(method) == 0)) {
		return phFail(ph, "missing :method")
	} else if (alHas(seen, ":authority") && alHas(hdrs, "host") && (!(alTruthy(asciiCiEq(auth, hostV))))) {
		return phFail(ph, "conflicting :authority and host")
	} else if alEqual(method, "CONNECT") {
		if (alHas(seen, ":scheme") || alHas(seen, ":path") || (!alTruthy(hasPortP(auth)))) {
			return phFail(ph, "malformed CONNECT request")
		} else {
			return ph
		}
	} else if ((!(alHas(seen, ":scheme"))) || (!(alHas(seen, ":path")))) {
		return phFail(ph, "missing :scheme or :path")
	} else if ((alLen(path) == 0) || (alLen(scheme) == 0)) {
		return phFail(ph, "empty :path or :scheme")
	} else if (alTruthy(httpSchemeP(scheme)) &&
		(!((alAt(path, 0) == 47) || (alEqual(method, "OPTIONS") && alEqual(path, "*"))))) {
		return phFail(ph, "invalid :path form for http/https")
	} else {
		return ph
	}
}

// Validate a decoded header block for mode 0 (request), 1 (response), or 2 (trailers).
func parseHeaderBlock(pairs []struct{ Head string; Tail string }, mode int64) H2ParsedHeaders {
	return parseHdrLoop(
		pairs,
		mode,
		nil,
		map[any]any{},
		makeH2parsedheaders("", "", "", "", "", -1, map[any]any{}, -1),
		map[any]any{},
	)
}

// Split s on LF bytes from i into a reversed list of pieces.
// local
func splitLfLoop(s string, i int64, start int64, n int64, acc []string) []string {
	if (i >= n) {
		return alCons(alSub(s, start, n), acc)
	} else if (alAt(s, i) == 10) {
		return splitLfLoop(s, alWrap((i + 1)), alWrap((i + 1)), n, alCons(alSub(s, start, i), acc))
	} else {
		return splitLfLoop(s, alWrap((i + 1)), start, n, acc)
	}
}

// Append (name . value) pairs for each valid value piece onto acc (reversed order).
// local
func pushHdrValues(name string, vals []string, acc []struct{ Head string; Tail string }) []struct{ Head string; Tail string } {
	if (vals == nil) {
		return acc
	} else {
		return pushHdrValues(
			name,
			alTail(vals),
			func() any { if alTruthy(hdrValueOk(alHead(vals))) { return alCons(alCons(name, alHead(vals)), acc) }; return acc }(),
		)
	}
}

// Convert a regular header map into lowercased HPACK (name . value) pairs: connection-specific,
// pseudo, and malformed names are dropped, set-cookie is split on LF into separate fields, and
// values containing NUL/CR/LF are dropped so handlers can never inject header lines.
func mapToHeaderPairs(m map[string]string, keys []string, acc []struct{ Head string; Tail string }) []struct{ Head string; Tail string } {
	if (keys == nil) {
		return reverse(acc)
	} else {
		k := alHead(keys)
		kl := stringDowncase(k)
		v := m[k]
		if ((!alTruthy(hdrNameOk(kl))) ||
			(alAt(kl, 0) == 58) ||
			alTruthy(connSpecificHdrP(kl)) ||
			(alEqual(kl, "te") && (!(alEqual(v, "trailers"))))) {
			return mapToHeaderPairs(m, alTail(keys), acc)
		} else if alEqual(kl, "set-cookie") {
			return mapToHeaderPairs(
				m,
				alTail(keys),
				pushHdrValues(kl, reverse(splitLfLoop(v, 0, 0, alLen(v), nil)), acc),
			)
		} else {
			return mapToHeaderPairs(m, alTail(keys), pushHdrValues(kl, []any{v}, acc))
		}
	}
}

// Remove all pending outbound DATA entries belonging to stream sid.
func dropPendingStream(xs []H2PendingData, sid int64, acc []H2PendingData) []H2PendingData {
	if (xs == nil) {
		return reverse(acc)
	} else {
		p := alHead(xs)
		if (h2pendingdataSid(p) == sid) {
			return dropPendingStream(alTail(xs), sid, acc)
		} else {
			return dropPendingStream(alTail(xs), sid, alCons(p, acc))
		}
	}
}

// Adjust every open per-stream send window by delta when peer SETTINGS_INITIAL_WINDOW_SIZE changes.
func adjustStreamWins(swins map[int64]int64, ks []int64, delta int64) map[int64]int64 {
	if (ks == nil) {
		return swins
	} else {
		sid := alHead(ks)
		return adjustStreamWins(alPut(swins, sid, alWrap((swins[sid] + delta))), alTail(ks), delta)
	}
}

// Return t when any stream send window exceeds the 2^31 - 1 maximum (RFC 9113 Section 6.9.2).
func streamWinsOverflowP(swins map[int64]int64, ks []int64) bool {
	if (ks == nil) {
		return nil
	} else if (swins[alHead(ks)] > 2147483647) {
		return true
	} else {
		return streamWinsOverflowP(swins, alTail(ks))
	}
}

// Reply to an optional shutdown waiter.
// !caps: !actors
func writerAck(replyTo *AlPid[H2WriterAck]) bool {
	if (!(replyTo == nil)) {
		send(replyTo, H2WDone{From: self()})
	}
	return true
}

// Reply with confirmed GOAWAY flush and transport close status to an optional waiter.
// !caps: !actors
func writerAckClose(replyTo *AlPid[H2WriterAck], ok bool) bool {
	if (!(replyTo == nil)) {
		send(replyTo, H2WCloseResult{From: self(), Ok: ok})
	}
	return true
}

// Fresh empty writer output batch.
func outbufNew() H2OutBuf {
	return makeH2outbuf(nil, 0, 0, nil)
}

// Append one encoded frame to the batch, keeping wire order.
func outbufPush(ob H2OutBuf, wire string) H2OutBuf {
	return makeH2outbuf(
		alCons(wire, h2outbufChunks(ob)),
		alWrap((h2outbufBytes(ob) + alLen(wire))),
		alWrap((h2outbufFrames(ob) + 1)),
		h2outbufEvs(ob),
	)
}

// Defer one coordinator event until the bytes buffered so far have been flushed.
func outbufDefer(ob H2OutBuf, ev int64) H2OutBuf {
	return h2outbufWithEvs(ob, alCons(ev, h2outbufEvs(ob)))
}

// Drop the buffered bytes (the transport failed) while keeping the deferred events to deliver.
func outbufDropBytes(ob H2OutBuf) H2OutBuf {
	return makeH2outbuf(nil, 0, 0, h2outbufEvs(ob))
}

// Concatenate the batch into the single byte string handed to one transport write.
func outbufWire(ob H2OutBuf) string {
	cs := h2outbufChunks(ob)
	if ((!(cs == nil)) && (alTail(cs) == nil)) {
		return alHead(cs)
	} else {
		return bytesConcat(reverse(cs))
	}
}

// Return t when n more bytes still fit the batch cap (an empty batch always accepts a frame).
func outbufFitsP(ob H2OutBuf, n int64, cap_2 int64) bool {
	cur := h2outbufBytes(ob)
	return ((cur == 0) || ((n >= 0) && (cur <= cap_2) && (n <= alWrap((cap_2 - cur)))))
}

// Return t when the batch reached its byte cap or 64 frames and must be flushed now.
func outbufFullP(ob H2OutBuf, cap_2 int64) bool {
	return ((h2outbufBytes(ob) >= cap_2) || (h2outbufFrames(ob) >= 64))
}

// Largest DATA payload to encode next: fill the rest of the batch when the remaining body fits or at
// least 1 KiB of room is left (so a TLS record is never split into a full record plus a 9-byte tail),
// otherwise size a fresh cap-sized frame that flushes the batch first.
func outbufDataLimit(ob H2OutBuf, cap_2 int64, rem int64) int64 {
	fill := alWrap((alWrap((cap_2 - h2outbufBytes(ob))) - 9))
	if ((fill >= rem) || (fill >= 1024)) {
		return fill
	} else {
		return alWrap((cap_2 - 9))
	}
}

// Return t when nothing is buffered and no event awaits a flush.
func outbufIdleP(ob H2OutBuf) bool {
	return ((h2outbufChunks(ob) == nil) && (h2outbufEvs(ob) == nil))
}

// Block until the coordinator grants more read credit, returning -1 once it tells this reader to
// stop. Every coordinator exit path sends that stop, so a parked reader never outlives its
// connection; the timeout is only a last resort for a coordinator that died without one.
// !caps: !actors
func readerAwaitCredit(credits int64) int64 {
	if (credits > 0) {
		return credits
	} else {
		__xar_msg := alRecvTimeout(30000) // recv-match
		if __xar_msg == nil {
			return 1
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(H2RdCredit); ok {
				n := __xar_v.N
				_ = n
				return alWrap((credits + n))
			}
			if _, ok := __xar_m.(H2RdStop); ok {
				return -1
			}
			panic("non-exhaustive")
		}
	}
}

// Sum the byte lengths of a list of header block fragments.
// local
func chunksTotalLen(xs []string, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else {
		return chunksTotalLen(alTail(xs), alWrap((acc + alLen(alHead(xs)))))
	}
}

// Return t when an accumulating HEADERS+CONTINUATION block exceeds 64 frames or 256 KiB, the
// bound that stops CONTINUATION floods from growing memory without limit.
func headerBlockTooBig(chunks []string) bool {
	return ((alLen(chunks) > 64) || (chunksTotalLen(chunks, 0) > 262144))
}

// Set bit in the active-stream bit set for sid.
func activeSet(act map[int64]int64, sid int64, bit int64) map[int64]int64 {
	return alNarrow[map[int64]int64](alPut(act, sid, (alMapGetOr(act, sid, 0) | bit)))
}

// Clear bit for sid, dropping the entry once neither the stream nor its handler is live.
func activeClear(act map[int64]int64, sid int64, bit int64) map[int64]int64 {
	if (!(alHas(act, sid))) {
		return act
	} else {
		nv := (act[sid] & alWrap((3 - bit)))
		if (nv == 0) {
			return alNarrow[map[int64]int64](alDel(act, sid))
		} else {
			return alNarrow[map[int64]int64](alPut(act, sid, nv))
		}
	}
}

// Return t when sid names a stream the client has not opened yet (or an even server-push ID).
func srvIdleP(ss H2SrvState, sid int64) bool {
	return (((sid & 1) == 0) || (sid > h2srvstateLastSid(ss)))
}

// Tell this connection's reader to exit, so a reader parked on credit never outlives its
// coordinator. Harmless when the reader already exited: a send to a dead actor is dropped.
// !caps: !actors
func srvWakeReader(ss H2SrvState) bool {
	send(h2srvstateReader(ss), H2RdStop{})
	return true
}

// Send a connection error GOAWAY and end the coordinator (nil result).
// !caps: !actors
func srvGoaway(ss H2SrvState, code int64, detail string) *H2SrvState {
	send(
		h2srvstateWriter(ss),
		H2WGoAwayAndClose{LastSid: h2srvstateLastSid(ss), ErrCode: code, Debug: detail, ReplyTo: nil},
	)
	srvWakeReader(ss)
	return nil
}

// Drop stream sid's receive state, returning its buffered request-body bytes to the connection budget.
func srvDropStream(ss H2SrvState, sid int64) H2SrvState {
	streams := h2srvstateStreams(ss)
	if (!(alHas(streams, sid))) {
		return ss
	} else {
		return h2srvstateWithStreams(
			h2srvstateWithBuffered(
				ss,
				fxMax(0, alWrap((h2srvstateBuffered(ss) - h2srvstreamRecvBytes(alGet(streams, sid))))),
			),
			alDel(streams, sid),
		)
	}
}

// Discard incoming frames, keeping the reader credited, until deadline-ns. A socket closed while the
// peer still has frames in flight is reset, which would discard the GOAWAY the peer must read, so a
// flooding peer is drained briefly (and its frames thrown away) before the connection goes down.
// local
// !caps: (!io !actors)
func srvLingerDrain(ss H2SrvState, deadlineNs int64) bool {
	rem := alWrap(alDiv(alWrap((deadlineNs - sysTimeNs())), 1000000))
	if (rem <= 0) {
		return true
	} else {
		__xar_msg := alRecvTimeout(rem) // recv-match
		if __xar_msg == nil {
			return true
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(H2SrvInFrame); ok {
				_f := __xar_v.Frame
				_ = _f
				send(h2srvstateReader(ss), H2RdCredit{N: 1})
				return srvLingerDrain(ss, deadlineNs)
			}
			if _, ok := __xar_m.(H2SrvInEof); ok {
				return true
			}
			if __xar_v, ok := __xar_m.(H2SrvInErr); ok {
				_code := __xar_v.Code
				_ = _code
				_detail := __xar_v.Detail
				_ = _detail
				return true
			}
			panic("non-exhaustive")
		}
	}
}

// Answer an excessive-load peer with GOAWAY ENHANCE_YOUR_CALM, let it drain for a grace period so it
// actually receives that frame, then close. Ends the coordinator (nil result).
// local
// !caps: (!io !actors)
func srvGoawayCalm(ss H2SrvState, detail string) *H2SrvState {
	send(
		h2srvstateWriter(ss),
		H2WGoAway{LastSid: h2srvstateLastSid(ss), ErrCode: 11, Debug: detail},
	)
	srvLingerDrain(ss, alWrap((sysTimeNs() + 300000000)))
	send(h2srvstateWriter(ss), H2WStop{ReplyTo: nil})
	srvWakeReader(ss)
	return nil
}

// Reserve credit for one control reply (PING ACK / SETTINGS ACK): past acr-h2-max-pending-ctl
// replies the writer has not flushed, or acr-h2-max-ctl-frames control frames on this connection,
// the peer is generating excessive load, so answer GOAWAY ENHANCE_YOUR_CALM (0x0b) and end the
// connection instead of queueing replies without bound.
// local
// !caps: (!io !actors)
func srvCtlReserve(ss H2SrvState) *H2SrvState {
	nrecv := alWrap((h2srvstateCtlRecv(ss) + 1))
	if ((h2srvstateCtlPending(ss) >= acrH2MaxPendingCtl()) || (nrecv > acrH2MaxCtlFrames())) {
		return srvGoawayCalm(ss, "control frame flood")
	} else {
		return h2srvstateWithCtlRecv(
			h2srvstateWithCtlPending(ss, alWrap((h2srvstateCtlPending(ss) + 1))),
			nrecv,
		)
	}
}

// Queue one reserved control reply for the writer.
// local
// !caps: !actors
func srvCtlEmit(ss H2SrvState, wire string) H2SrvState {
	send(h2srvstateWriter(ss), H2WSendCtl{Wire: wire})
	return ss
}

// Reserve credit for one control reply and queue it.
// !caps: (!io !actors)
func srvSendCtl(ss H2SrvState, wire string) *H2SrvState {
	res := srvCtlReserve(ss)
	if (res == nil) {
		return nil
	} else {
		return srvCtlEmit(res, wire)
	}
}

// Count one consumed frame and refill the reader's credit window in batches, bounding how far the
// reader may run ahead of this coordinator.
// !caps: !actors
func srvGrantCredit(ss H2SrvState) H2SrvState {
	n := alWrap((h2srvstateRdConsumed(ss) + 1))
	if (n < readerRefill()) {
		return h2srvstateWithRdConsumed(ss, n)
	} else {
		send(h2srvstateReader(ss), H2RdCredit{N: n})
		return h2srvstateWithRdConsumed(ss, 0)
	}
}

// Reset stream sid with err-code and drop its receive state and open bit.
// !caps: !actors
func srvResetStream(ss H2SrvState, sid int64, errCode int64) H2SrvState {
	send(h2srvstateWriter(ss), H2WCancelAndReset{Sid: sid, ErrCode: errCode})
	return h2srvstateWithActive(srvDropStream(ss, sid), activeClear(h2srvstateActive(ss), sid, 1))
}

// True when cumulative client/server stream resets exceed the rapid-reset budget (streams-opened/2 + 1000).
// local
func srvRstFloodedP(ss H2SrvState) bool {
	return (h2srvstateRstRecv(ss) > alWrap((alShr(h2srvstateStreamsOpened(ss), 1) + 1000)))
}

// Account for one client-triggered or server-emitted error RST_STREAM (CVE-2023-44487 / CVE-2025-8671);
// terminates with GOAWAY(ENHANCE_YOUR_CALM) once the rapid-reset budget is exceeded.
// local
// !caps: (!io !actors)
func srvCountRst(ss H2SrvState) *H2SrvState {
	ss1 := h2srvstateWithRstRecv(ss, alWrap((h2srvstateRstRecv(ss) + 1)))
	if alTruthy(srvRstFloodedP(ss1)) {
		return srvGoawayCalm(ss, "rapid reset flood")
	} else {
		return ss1
	}
}

// Reset stream sid with err-code and enforce the rapid-reset / MadeYouReset flood cap.
// !caps: (!io !actors)
func srvResetStreamChecked(ss H2SrvState, sid int64, errCode int64) *H2SrvState {
	__xar_t18_tmp502 := srvCountRst(ss)
	if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp502) {
		return nil
	} else {
		ss1 := __xar_t18_tmp502
		return srvResetStream(ss1, sid, errCode)
	}
}

// Check whether writer-triggered stream resets (e.g. WINDOW_UPDATE overflow) pushed past the flood cap.
// !caps: (!io !actors)
func srvCheckWriterFlood(ss H2SrvState) *H2SrvState {
	if alTruthy(srvRstFloodedP(ss)) {
		return srvGoawayCalm(ss, "rapid reset flood")
	} else {
		return ss
	}
}

// Apply a writer lifecycle event: the stream is no longer open (kind 1 also drops receive state and counts reset).
// !caps: !actors
func srvApplyWriterEv(ss H2SrvState, sid int64, kind int64) H2SrvState {
	ss1 := h2srvstateWithActive(ss, activeClear(h2srvstateActive(ss), sid, 1))
	if (kind == 1) {
		return h2srvstateWithRstRecv(srvDropStream(ss1, sid), alWrap((h2srvstateRstRecv(ss1) + 1)))
	} else {
		return ss1
	}
}

// Apply a batch of deferred writer events (control acks and stream completions/resets) in wire order.
// !caps: !actors
func srvApplyWriterEvs(ss H2SrvState, evs []int64) H2SrvState {
	if (evs == nil) {
		return ss
	} else {
		ev := alHead(evs)
		if (ev < 0) {
			return srvApplyWriterEvs(
				h2srvstateWithCtlPending(ss, fxMax(0, alWrap((h2srvstateCtlPending(ss) - 1)))),
				alTail(evs),
			)
		} else {
			return srvApplyWriterEvs(srvApplyWriterEv(ss, alWrap(alDiv(ev, 2)), (ev & 1)), alTail(evs))
		}
	}
}

// At the concurrency limit, absorb already-sent writer/handler completion events for up to ms so
// a stream whose END_STREAM was just written is not miscounted (the peer may legally reuse its slot).
// !caps: !actors
func srvAwaitSlot(ss H2SrvState, ms int64) H2SrvState {
	if ((alLen(h2srvstateActive(ss)) < h2srvstateMaxStreams(ss)) || (ms <= 0)) {
		return ss
	} else {
		__xar_msg := alRecvTimeout(ms) // recv-match
		if __xar_msg == nil {
			return ss
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(H2SrvWriterEv); ok {
				sid := __xar_v.Sid
				_ = sid
				kind := __xar_v.Kind
				_ = kind
				return srvAwaitSlot(srvApplyWriterEv(ss, sid, kind), ms)
			}
			if __xar_v, ok := __xar_m.(H2SrvWriterEvs); ok {
				evs := __xar_v.Evs
				_ = evs
				return srvAwaitSlot(srvApplyWriterEvs(ss, evs), ms)
			}
			if __xar_v, ok := __xar_m.(H2SrvWorkerDone); ok {
				sid := __xar_v.Sid
				_ = sid
				w := __xar_v.W
				_ = w
				reuse := __xar_v.Reuse
				_ = reuse
				return srvAwaitSlot(srvWorkerDone(ss, sid, w, reuse), ms)
			}
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				p := alHead(alTail(__xar_m))
				_ = p
				if alHas(h2srvstateWorkers(ss), p) {
					return srvAwaitSlot(srvWorkerDown(ss, p), ms)
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Clear any pending CONTINUATION accumulation.
func srvClearCont(ss H2SrvState) H2SrvState {
	return h2srvstateWithContEs(h2srvstateWithContChunks(h2srvstateWithContSid(ss, 0), nil), nil)
}

// Record a newly opened client stream for CVE-2023-44487 rapid-reset rate accounting.
func srvNoteOpen(ss H2SrvState) H2SrvState {
	return h2srvstateWithStreamsOpened(ss, alWrap((h2srvstateStreamsOpened(ss) + 1)))
}

// Handle a client RST_STREAM on non-idle sid; terminate with GOAWAY(ENHANCE_YOUR_CALM) on rapid-reset floods
// (allows up to streams-opened/2 + 1000 resets per connection, matching H7 burst headroom while stopping CVE-2023-44487).
// !caps: (!io !actors)
func srvOnRst(ss H2SrvState, sid int64) *H2SrvState {
	__xar_t18_tmp502 := srvCountRst(ss)
	if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp502) {
		return nil
	} else {
		ss1 := __xar_t18_tmp502
		send(h2srvstateWriter(ss1), H2WCancelStream{Sid: sid})
		return srvWorkerCancel(
			h2srvstateWithActive(srvDropStream(ss1, sid), activeClear(h2srvstateActive(ss1), sid, 1)),
			sid,
		)
	}
}

// Handle a non-ACK SETTINGS frame from the client.
// !caps: (!io !actors)
func srvOnSettings(ss H2SrvState, payload string) *H2SrvState {
	ht0 := h2srvstatePeerHdrTbl(ss)
	iw0 := h2srvstatePeerInitWin(ss)
	sv := parseSettingsForRole(
		payload,
		0,
		alLen(payload),
		makeH2settingsvals(true, 0, ht0, iw0, h2srvstatePeerMaxFrame(ss), 0, ht0, iw0),
		nil,
	)
	if (!alTruthy(h2settingsvalsOk(sv))) {
		return srvGoaway(ss, h2settingsvalsErrCode(sv), "invalid SETTINGS")
	} else {
		acked := srvCtlReserve(ss)
		if (acked == nil) {
			return nil
		} else {
			writer := h2srvstateWriter(acked)
			send(
				writer,
				H2WPeerSettings{MaxFrame: h2settingsvalsMaxFrame(sv), InitWin: h2settingsvalsInitWin(sv), HdrTbl: h2settingsvalsHdrTbl(sv), MinHdrTbl: h2settingsvalsMinHdrTbl(sv), PeakInitWin: h2settingsvalsPeakInitWin(sv)},
			)
			srvCtlEmit(acked, acrH2FrameSettingsAck())
			return h2srvstateWithGotSettings(
				h2srvstateWithPeerHdrTbl(
					h2srvstateWithPeerInitWin(
						h2srvstateWithPeerMaxFrame(acked, h2settingsvalsMaxFrame(sv)),
						h2settingsvalsInitWin(sv),
					),
					h2settingsvalsHdrTbl(sv),
				),
				true,
			)
		}
	}
}

// Notify all active server connection coordinators to stop gracefully.
// !caps: !actors
func stopAllSrvConns(conns []AlPid[H2SrvCoordMsg]) bool {
	if (conns == nil) {
		return true
	} else {
		send(alHead(conns), H2SrvStopConn{})
		return stopAllSrvConns(alTail(conns))
	}
}

// After asking the accepter to stop, close every descriptor it still hands over until it confirms exit.
// !caps: (!io !actors)
func h2SrvMgrDrain() bool {
	__xar_msg := alRecvTimeout(5000) // recv-match
	if __xar_msg == nil {
		return nil
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if __xar_v, ok := __xar_m.(H2MgrAccept); ok {
			cfd := __xar_v.Cfd
			_ = cfd
			net.acrTcpClose(cfd)
			return h2SrvMgrDrain()
		}
		if _, ok := __xar_m.(H2MgrAccepterDone); ok {
			return true
		}
		panic("non-exhaustive")
	}
}

// TCP accept loop forwarding accepted fds to the manager; the stop request is checked before every
// accept, and the manager is told when the loop has exited.
// !caps: (!io !actors)
func h2AcceptLoop(lfd int64, mgr AlPid[H2SrvMgrMsg]) AlSym {
	__xar_msg := alRecvTimeout(0) // recv-match
	if __xar_msg == nil {
		cfd := net.acrTcpAcceptOpt(lfd, 200)
		if (!(cfd == nil)) {
			send(mgr, H2MgrAccept{Cfd: cfd})
		}
		return h2AcceptLoop(lfd, mgr)
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if _, ok := __xar_m.(H2AcceptStop); ok {
			send(mgr, H2MgrAccepterDone{})
			return alSym("stopped")
		}
		panic("non-exhaustive")
	}
}

// Worker state of a worker told to stop (pool full or idle retirement) whose down notice is pending.
// local
func srvRetiredTag() int64 {
	return -1152921504606846976
}

// Idle workers a connection keeps for reuse: at most 32 and never more than max-streams.
func srvPoolCap(ss H2SrvState) int64 {
	return fxMin(32, h2srvstateMaxStreams(ss))
}

// Largest request or response body (bytes) a job may carry and still return its worker to the pool. An idle
// pooled worker keeps its whole heap until it next runs, so a larger body would stay resident for up to its
// minute of idleness on each of up to 32 idle workers per connection; such a worker is retired instead.
// local
func srvReuseMaxBody() int64 {
	return 65535
}

// True when neither the request body nor the response body of a finished job exceeds srv-reuse-max-body,
// so its worker may be pooled.
func srvSmallJobP(reqBody string, respBody string) bool {
	return ((alLen(reqBody) <= srvReuseMaxBody()) && (alLen(respBody) <= srvReuseMaxBody()))
}

// Most recently pooled idle worker, or nil when none is idle (the caller then spawns a fresh one).
func srvWorkerTake(ss H2SrvState) *AlPid[H2WorkerMsg] {
	idle := h2srvstateIdle(ss)
	if (idle == nil) {
		return nil
	} else {
		return alHead(idle)
	}
}

// Record worker w (the pooled head or a freshly spawned one) as running stream sid.
func srvWorkerAssign(ss H2SrvState, w AlPid[H2WorkerMsg], sid int64) H2SrvState {
	idle := h2srvstateIdle(ss)
	return h2srvstateWithWsid(
		h2srvstateWithWorkers(
			h2srvstateWithIdle(
				ss,
				func() any { if ((!(idle == nil)) && alEqual(alHead(idle), w)) { return alTail(idle) }; return idle }(),
			),
			alPut(h2srvstateWorkers(ss), w, sid),
		),
		alPut(h2srvstateWsid(ss), sid, w),
	)
}

// After a client reset of stream sid, mark its running worker cancelled. As before pooling, the handler
// runs to completion and keeps its slot (the writer drops its response), but the worker is never reused.
func srvWorkerCancel(ss H2SrvState, sid int64) H2SrvState {
	m := h2srvstateWsid(ss)
	if (!(alHas(m, sid))) {
		return ss
	} else {
		return h2srvstateWithWsid(
			h2srvstateWithWorkers(ss, alPut(h2srvstateWorkers(ss), alGet(m, sid), alWrap((0 - sid)))),
			alDel(m, sid),
		)
	}
}

// Tell worker w to exit, keeping it tracked until its down notice arrives.
// local
// !caps: !actors
func srvRetireWorker(ss H2SrvState, w AlPid[H2WorkerMsg]) H2SrvState {
	send(w, H2WkStop{})
	return h2srvstateWithWorkers(ss, alPut(h2srvstateWorkers(ss), w, srvRetiredTag()))
}

// Remove pid p from a worker list.
// local
func removePid(xs []AlPid[H2WorkerMsg], p AlPid[H2WorkerMsg], acc []AlPid[H2WorkerMsg]) []AlPid[H2WorkerMsg] {
	if (xs == nil) {
		return reverse(acc)
	} else if alEqual(alHead(xs), p) {
		return removePid(alTail(xs), p, acc)
	} else {
		return removePid(alTail(xs), p, alCons(alHead(xs), acc))
	}
}

// A worker finished stream sid cleanly (response queueing follows on the writer): release the handler
// bit (bit 1 remains held until writer completion) and pool the worker, or stop it past the pool bound,
// when the stream was reset, or when the job carried a large body (reuse nil).
// !caps: !actors
func srvWorkerDone(ss H2SrvState, sid int64, w AlPid[H2WorkerMsg], reuse bool) H2SrvState {
	workers := h2srvstateWorkers(ss)
	st := alMapGetOr(workers, w, 0)
	if (!((st == sid) || (st == alWrap((0 - sid))))) {
		return ss
	} else {
		ss1 := h2srvstateWithWsid(
			h2srvstateWithActive(ss, activeClear(h2srvstateActive(ss), sid, 2)),
			alDel(h2srvstateWsid(ss), sid),
		)
		if (alTruthy(reuse) && (st == sid) && (alLen(h2srvstateIdle(ss1)) < srvPoolCap(ss1))) {
			send(w, H2WkPooled{})
			return h2srvstateWithIdle(
				h2srvstateWithWorkers(ss1, alPut(workers, w, 0)),
				alCons(w, h2srvstateIdle(ss1)),
			)
		} else {
			return srvRetireWorker(ss1, w)
		}
	}
}

// A monitored worker exited. One still running a stream crashed, so that stream is reset with INTERNAL_ERROR
// (when still open) and both its open and handler bits are cleared (the writer reports no end for a reset);
// a cancelled one releases the handler slot of its reset stream; an idle one leaves the pool.
// !caps: !actors
func srvWorkerDown(ss H2SrvState, p AlPid[H2WorkerMsg]) H2SrvState {
	st := alGet(h2srvstateWorkers(ss), p)
	ss1 := h2srvstateWithWorkers(ss, alDel(h2srvstateWorkers(ss), p))
	if (st == srvRetiredTag()) {
		return ss1
	} else if (st == 0) {
		return h2srvstateWithIdle(ss1, removePid(h2srvstateIdle(ss1), p, nil))
	} else if (st > 0) {
		send(h2srvstateWriter(ss1), H2WResetIfOpen{Sid: st, ErrCode: 2})
		return h2srvstateWithWsid(
			h2srvstateWithActive(ss1, activeClear(h2srvstateActive(ss1), st, 3)),
			alDel(h2srvstateWsid(ss1), st),
		)
	} else {
		return h2srvstateWithActive(ss1, activeClear(h2srvstateActive(ss1), alWrap((0 - st)), 2))
	}
}

// An idle worker asked to retire after a long idle spell: stop it while it is still idle (a job
// already sent to it wins, and the worker serves that job instead).
// !caps: !actors
func srvWorkerIdleExit(ss H2SrvState, w AlPid[H2WorkerMsg]) H2SrvState {
	workers := h2srvstateWorkers(ss)
	if (alHas(workers, w) && (alGet(workers, w) == 0)) {
		return srvRetireWorker(h2srvstateWithIdle(ss, removePid(h2srvstateIdle(ss), w, nil)), w)
	} else {
		return ss
	}
}

// After reporting a finished job, wait for the coordinator's verdict: t once pooled, nil to exit (told to
// stop, coordinator gone, or no verdict by deadline-ns because the coordinator loop ended while the handler
// swallowed its stop). Stray messages, such as a handler's leftovers, are dropped so no job inherits them.
// rem-ms is the wait left until deadline-ns, which the caller derives on entry, so stray messages never
// extend the deadline.
// !caps: (!io !actors)
func srvWorkerVerdict(coord AlPid[H2SrvCoordMsg], deadlineNs int64, remMs int64) bool {
	if (remMs <= 0) {
		return nil
	} else {
		__xar_msg := alRecvTimeout(remMs) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if _, ok := __xar_m.(H2WkPooled); ok {
				return true
			}
			if _, ok := __xar_m.(H2WkStop); ok {
				return nil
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
			return srvWorkerVerdict(coord, deadlineNs, alWrap(alDiv(alWrap((deadlineNs - sysTimeNs())), 1000000)))
		}
	}
}

// Send a stop to each worker in ws.
// local
// !caps: !actors
func stopWorkerList(ws []AlPid[H2WorkerMsg]) bool {
	if (ws == nil) {
		return true
	} else {
		send(alHead(ws), H2WkStop{})
		return stopWorkerList(alTail(ws))
	}
}

// Tell every live worker to exit as the connection ends: idle ones exit at once and running ones as soon
// as their handler returns (the closed writer drops their responses).
// !caps: !actors
func srvStopWorkers(ss H2SrvState) bool {
	return stopWorkerList(mapKeys(h2srvstateWorkers(ss)))
}

// Encode response status + headers with a single-slot HPACK cache (reused when status, headers and HpackCtx match).
// Returns #(hblock new-hpack new-rcache).
func respHpackEncode(hp Hpackctx, rc *H2RespHpCache, st int64, headers map[string]string) []any {
	if ((!(rc == nil)) &&
		(h2resphpcacheSt(rc) == st) &&
		alEq(h2resphpcacheHp(rc), hp) &&
		(alLen(headers) == alLen(h2resphpcacheHdrs(rc))) &&
		alEqual(h2resphpcacheHdrs(rc), headers)) {
		return []any{h2resphpcacheBlk(rc), hp, rc}
	} else {
		sts := func() any { if (st == 200) { return "200" }; return alStr(st) }()
		reg := mapToHeaderPairs(headers, mapKeys(headers), nil)
		enc := acrH2HpackEncode(hp, alCons(alCons(":status", sts), reg), true)
		hp1 := alTail(enc)
		return []any{
			alHead(enc),
			hp1,
			func() any { if alEq(hp1, hp) { return makeH2resphpcache(st, headers, hp1, alHead(enc)) }; return rc }(),
		}
	}
}

// Fields of the interim RFC 8297 103 Early Hints HEADERS frame a handler requested through the reserved
// :early-hints key (comma-joined Link values), or nil when absent, empty, or the final status is 304, 4xx or 5xx.
// local
func respEarlyHintsInfo(st int64, headers map[string]string) *map[string]string {
	v := headers[":early-hints"]
	if (stringp(v) && (alLen(v) > 0) && (st >= 200) && (st <= 399) && (!(st == 304))) {
		return map[any]any{"link": v}
	} else {
		panic("non-exhaustive")
	}
}

// The final response fields without the reserved :early-hints key (zero copy when it is absent).
// local
func respStripEarlyHints(headers map[string]string) map[string]string {
	if alHas(headers, ":early-hints") {
		return alNarrow[map[string]string](alDel(headers, ":early-hints"))
	} else {
		return headers
	}
}

// Queue a handler response on the writer: the interim 103 Early Hints HEADERS frame first when requested
// (no END_STREAM), then the final HEADERS and DATA.
// !caps: !actors
func srvSendResp(writer AlPid[H2WriterCmd], sid int64, status int64, headers map[string]string, body string) bool {
	{
		__xar_t18_tmp502 := respEarlyHintsInfo(status, headers)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp502) {
			_ = nil
		} else {
			info := __xar_t18_tmp502
			send(writer, H2WSendInfo{Sid: sid, Headers: info})
		}
	}
	send(
		writer,
		H2WSendResp{Sid: sid, Status: status, Headers: respStripEarlyHints(headers), Body: body},
	)
	return true
}

