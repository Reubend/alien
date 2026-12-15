// [Alien pure view (go) | 109 fns, 23 structs | 81 effectful]
// effects: spawn=9
package acr_ws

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

// module acr_ws

// export: wsconn, wsmessage, wsserver, wsopts, make-wsopts, wsopts-max-frame-bytes, wsopts-read-timeout-ms, wsopts-write-timeout-ms, wsopts-accept-poll-ms, wsmessage-kind, wsmessage-data, wsmessage-code, wsconn-path, wsconn-headers, wsconn-is-client, wsconn-max-frame-bytes, acr-ws-sha1, acr-ws-base64-encode, acr-ws-accept-key, acr-ws-rand-bytes, acr-ws-default-opts, acr-ws-upgrade, acr-ws-serve-opts, acr-ws-serve, acr-ws-port, acr-ws-stop, acr-ws-connect-opts, acr-ws-connect, acr-ws-send-text, acr-ws-send-binary, acr-ws-send-fragment, acr-ws-ping, acr-ws-recv, acr-ws-recv-timeout, acr-ws-close, acr-wss-serve, acr-wss-serve-opts, acr-wss-connect-pinned, acr-wss-connect-ca

// import acr_net as net

// import acr_supervisor as sup

// import acr_tls as tls

// import acr_ws_wire as wire

// import http1_lex as h1x

// Configuration options for WebSocket servers, upgrades, and clients.
// max-frame-bytes caps both single frames and reassembled fragmented messages (default 4 MiB).
type WsOpts struct {
	MaxFrameBytes int64
	ReadTimeoutMs int64
	WriteTimeoutMs int64
	AcceptPollMs int64
}

func makeWsopts(maxFrameBytes int64, readTimeoutMs int64, writeTimeoutMs int64, acceptPollMs int64) WsOpts {
	return WsOpts{MaxFrameBytes: maxFrameBytes, ReadTimeoutMs: readTimeoutMs, WriteTimeoutMs: writeTimeoutMs, AcceptPollMs: acceptPollMs}
}

// Full-duplex-safe actor-native WebSocket connection handle.
// Dedicated writer and reader actors serialize concurrent sends and buffered reads across green actors.
type WsConn struct {
	Fd int64
	IsClient bool
	MaxFrameBytes int64
	TimeoutMs int64
	Writer AlPid[WsWriterCmd]
	Reader AlPid[WsReaderCmd]
	Path string
	Headers map[string]string
}

func makeWsconn(fd int64, isClient bool, maxFrameBytes int64, timeoutMs int64, writer AlPid[WsWriterCmd], reader AlPid[WsReaderCmd], path string, headers map[string]string) WsConn {
	return WsConn{Fd: fd, IsClient: isClient, MaxFrameBytes: maxFrameBytes, TimeoutMs: timeoutMs, Writer: writer, Reader: reader, Path: path, Headers: headers}
}

// Decoded WebSocket message returned by acr-ws-recv / acr-ws-recv-timeout.
// kind is one of 'text, 'binary, 'pong, 'close, or 'error; code is status code (0 for data/pong).
type WsMessage struct {
	Kind AlSym
	Data string
	Code int64
}

func makeWsmessage(kind AlSym, data string, code int64) WsMessage {
	return WsMessage{Kind: kind, Data: data, Code: code}
}

// Running supervised WebSocket server handle.
type WsServer struct {
	Lfd int64
	Port int64
	Sup AlPid[sup.Supctl]
	Reaper AlPid[WsReaperMsg]
}

func makeWsserver(lfd int64, port int64, sup AlPid[sup.Supctl], reaper AlPid[WsReaperMsg]) WsServer {
	return WsServer{Lfd: lfd, Port: port, Sup: sup, Reaper: reaper}
}

// Replies an actor owning a WsConn receives from the connection's dedicated writer and reader actors.
type WsConnReply = any /* WsWriterReply | WsReaderReply */

// Messages sent to a connection's dedicated writer actor.
type WsWriterCmd interface {
	isWsWriterCmd()
}

type WsWriteFrame struct {
	ReplyTo AlPid[WsWriterReply]
	Opcode int64
	Fin bool
	Payload string
}

func (WsWriteFrame) isWsWriterCmd() {}

type WsWriteClose struct {
	ReplyTo AlPid[WsWriterReply]
	Code int64
	Reason string
	ShutdownFd bool
}

func (WsWriteClose) isWsWriterCmd() {}

type WsWriterStop struct {
	ReplyTo AlPid[WsWriterReply]
}

func (WsWriterStop) isWsWriterCmd() {}

type WsWriteKeyUpdate struct{}

func (WsWriteKeyUpdate) isWsWriterCmd() {}

// Reply from writer actor confirming whether the frame/close completed, tagged with writer pid.
type WsWriterReply interface {
	isWsWriterReply()
}

type WsWriteAck struct {
	From AlPid[WsWriterCmd]
	Ok bool
	AlreadyClosed bool
}

func (WsWriteAck) isWsWriterReply() {}

// Messages sent to a connection's dedicated reader actor.
// WsReaderPumpData / WsReaderPumpEof carry decrypted plaintext from a WSS connection's TLS pump.
type WsReaderCmd interface {
	isWsReaderCmd()
}

type WsReadMsg struct {
	ReplyTo AlPid[WsReaderReply]
	TimeoutMs int64
}

func (WsReadMsg) isWsReaderCmd() {}

type WsReaderDrainClose struct {
	ReplyTo AlPid[WsReaderReply]
	TimeoutMs int64
}

func (WsReaderDrainClose) isWsReaderCmd() {}

type WsReaderStop struct {
	ReplyTo AlPid[WsReaderReply]
}

func (WsReaderStop) isWsReaderCmd() {}

type WsReaderPumpData struct {
	Chunk string
}

func (WsReaderPumpData) isWsReaderCmd() {}

type WsReaderPumpEof struct{}

func (WsReaderPumpEof) isWsReaderCmd() {}

// Reply from reader actor carrying decoded message or nil on timeout/EOF, tagged with reader pid.
// Callers drain stale answers and kill a reader that misses its deadline, so tags never go stale.
type WsReaderReply interface {
	isWsReaderReply()
}

type WsReadAns struct {
	From AlPid[WsReaderCmd]
	Msg *WsMessage
}

func (WsReadAns) isWsReaderReply() {}

// Internal messages handled by the WebSocket server connection reaper actor.
type WsReaperMsg interface {
	isWsReaperMsg()
}

type WsReaperAccept struct {
	Cfd int64
}

func (WsReaperAccept) isWsReaperMsg() {}

type WsReaperTrack struct {
	Cpid AlPid[WsConnReply]
	Writer AlPid[WsWriterCmd]
	Reader AlPid[WsReaderCmd]
}

func (WsReaperTrack) isWsReaperMsg() {}

type WsReaperClosed struct {
	Cpid AlPid[WsConnReply]
}

func (WsReaperClosed) isWsReaperMsg() {}

type WsReaperStop struct {
	ReplyTo AlPid[WsReaperReply]
}

func (WsReaperStop) isWsReaperMsg() {}

// Reply from the reaper actor confirming shutdown, tagged with the reaper pid.
type WsReaperReply interface {
	isWsReaperReply()
}

type WsReaperStopped struct {
	From AlPid[WsReaperMsg]
}

func (WsReaperStopped) isWsReaperReply() {}

// Tracked resource record for one active server connection actor.
type WsConnTrack struct {
	Cfd int64
	Writer *AlPid[WsWriterCmd]
	Reader *AlPid[WsReaderCmd]
}

func makeWsconntrack(cfd int64, writer *AlPid[WsWriterCmd], reader *AlPid[WsReaderCmd]) WsConnTrack {
	return WsConnTrack{Cfd: cfd, Writer: writer, Reader: reader}
}

// Actors the reaper killed and still owes a 'down notice, kept one map per protocol so every
// tracked handle keeps its own invariant message type.
type WsPendingDowns struct {
	Conns map[AlPid[WsConnReply]]bool
	Writers map[AlPid[WsWriterCmd]]bool
	Readers map[AlPid[WsReaderCmd]]bool
}

func makeWspendingdowns(conns map[AlPid[WsConnReply]]bool, writers map[AlPid[WsWriterCmd]]bool, readers map[AlPid[WsReaderCmd]]bool) WsPendingDowns {
	return WsPendingDowns{Conns: conns, Writers: writers, Readers: readers}
}

// Result of reading one raw WebSocket frame from the buffered TCP stream at cursor (next-buf, next-off).
type WsFrameRes interface {
	isWsFrameRes()
}

type WsFrameOk struct {
	Fin bool
	Rsv int64
	Opcode int64
	Masked bool
	Payload string
	NextBuf string
	NextOff int64
}

func (WsFrameOk) isWsFrameRes() {}

type WsFrameProtoErr struct {
	Code int64
	Detail string
	NextBuf string
	NextOff int64
}

func (WsFrameProtoErr) isWsFrameRes() {}

type WsFrameTimeout struct {
	PartialBuf string
	PartialOff int64
}

func (WsFrameTimeout) isWsFrameRes() {}

type WsFrameEof struct{}

func (WsFrameEof) isWsFrameRes() {}

// Result of reading an HTTP Upgrade header block from a socket.
type WsHdrReadRes interface {
	isWsHdrReadRes()
}

type WsHdrOk struct {
	Block string
	Rest string
}

func (WsHdrOk) isWsHdrReadRes() {}

type WsHdrErr struct {
	Tag AlSym
	Detail string
}

func (WsHdrErr) isWsHdrReadRes() {}

// Result of gathering at least want bytes from a buffered TCP stream, preserving partial bytes on timeout.
type WsExactRes interface {
	isWsExactRes()
}

type WsExactOk struct {
	Data string
}

func (WsExactOk) isWsExactRes() {}

type WsExactTimeout struct {
	PartialBuf string
}

func (WsExactTimeout) isWsExactRes() {}

type WsExactErr struct{}

func (WsExactErr) isWsExactRes() {}

// In-progress fragmented message state preserved across ws:// receive timeouts.
type WsFragState struct {
	Op int64
	TotalLen int64
	Parts []string
	Count int64
}

func makeWsfragstate(op int64, totalLen int64, parts []string, count int64) WsFragState {
	return WsFragState{Op: op, TotalLen: totalLen, Parts: parts, Count: count}
}

// One-slot auto-Pong credit window for ws:// reader (mirrors WssRd pong-out/pong-pend, RFC 6455 5.5.3).
type WsPongWin struct {
	Out bool
	Pend *string
}

func makeWspongwin(out bool, pend *string) WsPongWin {
	return WsPongWin{Out: out, Pend: pend}
}

// Outcome of one ws-read-message-loop invocation: decoded message, leftover cursor, fragment state, pong window, and terminal flag.
type WsReadStep struct {
	Msg *WsMessage
	NextBuf string
	NextOff int64
	Frag WsFragState
	Pong WsPongWin
	Terminal bool
}

func makeWsreadstep(msg *WsMessage, nextBuf string, nextOff int64, frag WsFragState, pong WsPongWin, terminal bool) WsReadStep {
	return WsReadStep{Msg: msg, NextBuf: nextBuf, NextOff: nextOff, Frag: frag, Pong: pong, Terminal: terminal}
}

// Compute the raw 20-byte SHA-1 digest of msg (RFC 3174).
func acrWsSha1(msg string) string {
	return wire.acrWsSha1(msg)
}

// Encode raw byte string data using standard RFC 4648 Base64 with '=' padding.
func acrWsBase64Encode(data string) string {
	return wire.acrWsBase64Encode(data)
}

// Compute RFC 6455 Sec-WebSocket-Accept = Base64(SHA-1(key + GUID)).
func acrWsAcceptKey(clientKey string) string {
	return wire.acrWsAcceptKey(clientKey)
}

// Generate n cryptographic random bytes from the OS CSPRNG (0 <= n <= 1048576).
// !caps: !fs-ro
func acrWsRandBytes(n int64) string {
	return wire.acrWsRandBytes(n)
}

// Return the last n bytes of s (or all of s when shorter) for O(N) delimiter overlap probing.
// local
func wsTail(s string, n int64) string {
	m := alLen(s)
	if (m <= n) {
		return s
	} else {
		return alSub(s, alWrap((m - n)), m)
	}
}

// Timeout for the next header read: -1 (wait forever) for the infinite deadline -1, 0 once it expired.
// local
// !caps: !io
func wsHdrMsLeft(deadlineNs int64) int64 {
	if (deadlineNs < 0) {
		return -1
	} else {
		return wssMsLeft(deadlineNs)
	}
}

// Split a completed HTTP Upgrade header buffer at "\r\n\r\n" offset idx, failing closed above max-bytes.
// local
func wsHdrSplit(full string, idx int64, maxBytes int64) WsHdrReadRes {
	if (idx > maxBytes) {
		return WsHdrErr{Tag: alSym("too-large"), Detail: "header too large"}
	} else {
		after := alWrap((idx + 4))
		flen := alLen(full)
		return WsHdrOk{Block: alSub(full, 0, idx), Rest: func() any { if (after == flen) { return "" }; return alSub(full, after, flen) }()}
	}
}

// O(N) gather loop behind read-http-hdr-block: accumulates chunks in parts and probes only (tail + chunk)
// for "\r\n\r\n" under one monotonic deadline-ns (prevents quadratic copying on 1-byte TCP trickles).
// local
// !caps: !io
func readHttpHdrGather(fd int64, parts []string, total int64, tail string, maxBytes int64, deadlineNs int64) WsHdrReadRes {
	ms := wsHdrMsLeft(deadlineNs)
	if (total >= alWrap((maxBytes + 4))) {
		return WsHdrErr{Tag: alSym("too-large"), Detail: "header too large"}
	} else if (ms == 0) {
		return WsHdrErr{Tag: alSym("timeout"), Detail: "header read timeout"}
	} else {
		rem := alWrap((alWrap((maxBytes + 4)) - total))
		want := func() any { if (rem < 4096) { return rem }; return 4096 }()
		chunk := net.acrTcpReadOpt(fd, want, ms)
		if (chunk == nil) {
			return WsHdrErr{Tag: alSym("timeout"), Detail: "header read timeout"}
		} else if (alLen(chunk) == 0) {
			return WsHdrErr{Tag: alSym("eof"), Detail: func() any { if (total == 0) { return "unexpected eof" }; return "unexpected eof in headers" }()}
		} else {
			probe := func() any { if (alLen(tail) == 0) { return chunk }; return alCat(tail, chunk) }()
			k := stringFind(probe, "\r\n\r\n", 0)
			nextParts := alCons(chunk, parts)
			nextTotal := alWrap((total + alLen(chunk)))
			if (k >= 0) {
				return wsHdrSplit(wsJoinChunks(nextParts), alWrap((alWrap((total - alLen(tail))) + k)), maxBytes)
			} else {
				return readHttpHdrGather(fd, nextParts, nextTotal, wsTail(probe, 3), maxBytes, deadlineNs)
			}
		}
	}
}

// Read HTTP headers until "\r\n\r\n" (bounded by max-bytes and one deadline of timeout-ms across all reads,
// like the WSS handshake, so a 1-byte trickle cannot hold the handshake open or cause O(N^2) copying).
// local
// !caps: !io
func readHttpHdrBlock(fd int64, buf string, maxBytes int64, timeoutMs int64, scanFrom int64) WsHdrReadRes {
	blen := alLen(buf)
	idx := func() any { if (blen == 0) { return -1 }; return stringFind(buf, "\r\n\r\n", scanFrom) }()
	if (idx >= 0) {
		return wsHdrSplit(buf, idx, maxBytes)
	} else if (blen >= alWrap((maxBytes + 4))) {
		return WsHdrErr{Tag: alSym("too-large"), Detail: "header too large"}
	} else {
		return readHttpHdrGather(
			fd,
			func() any { if (blen == 0) { return nil }; return []any{buf} }(),
			blen,
			wsTail(buf, 3),
			maxBytes,
			wssDeadline(timeoutMs),
		)
	}
}

// Return an empty ws:// fragmentation state.
// local
func wsEmptyFrag() WsFragState {
	return makeWsfragstate(0, 0, nil, 0)
}

// Return an idle ws:// auto-Pong credit window with no Pong in flight.
// local
func wsEmptyPong() WsPongWin {
	return makeWspongwin(nil, nil)
}

// Retire one in-flight ws:// Pong on writer ack: dispatch the latest queued Ping payload if any, unless closed.
// local
// !caps: !actors
func wsPongAcked(pw WsPongWin, writer AlPid[WsWriterCmd], closed bool) WsPongWin {
	pending := wspongwinPend(pw)
	if alTruthy(closed) {
		return wsEmptyPong()
	} else if (pending == nil) {
		return makeWspongwin(nil, nil)
	} else {
		wssPostFrame(writer, 10, pending)
		return makeWspongwin(true, nil)
	}
}

// Non-blockingly drain ready writer acknowledgements in the ws:// reader mailbox to free Pong credit.
// local
// !caps: !actors
func wsPongDrainAcks(pw WsPongWin, writer AlPid[WsWriterCmd]) WsPongWin {
	__xar_msg := alRecvTimeout(0) // recv-match
	if __xar_msg == nil {
		return pw
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if _, ok := __xar_m.(WsWriteAck); ok {
			return wsPongDrainAcks(wsPongAcked(pw, writer, nil), writer)
		}
		panic("non-exhaustive")
	}
}

// Answer a ws:// Ping with at most one in-flight Pong (RFC 6455 5.5.3), never blocking on writer backpressure.
// local
// !caps: !actors
func wsQueuePong(pw WsPongWin, writer AlPid[WsWriterCmd], payload string) WsPongWin {
	pw1 := wsPongDrainAcks(pw, writer)
	if alTruthy(wspongwinOut(pw1)) {
		return makeWspongwin(true, payload)
	} else {
		wssPostFrame(writer, 10, payload)
		return makeWspongwin(true, nil)
	}
}

// Join a reversed chunk list into one contiguous byte string.
// local
func wsJoinChunks(chunks []string) string {
	if (chunks == nil) {
		return ""
	} else if (alTail(chunks) == nil) {
		return alHead(chunks)
	} else {
		return bytesConcat(reverse(chunks))
	}
}

// Convert a relative ws:// read timeout-ms to a deadline token: -1 infinite, -2 non-blocking poll (0), or >= 0 ns.
// local
// !caps: !io
func wsReadDeadline(timeoutMs int64) int64 {
	if (timeoutMs < 0) {
		return -1
	} else if (timeoutMs == 0) {
		return -2
	} else {
		return wssDeadline(timeoutMs)
	}
}

// True when a non-blocking poll (-2) has completed one step or a monotonic deadline-ns has elapsed.
// local
// !caps: !io
func wsDeadlineExpiredP(deadlineNs int64) bool {
	return ((deadlineNs == -2) || ((deadlineNs >= 0) && (wssMsLeft(deadlineNs) == 0)))
}

// Read from fd into reversed chunk list until at least want bytes are gathered, preserving all
// already-read bytes on timeout. deadline-ns is -1 (infinite), -2 (non-blocking MSG_DONTWAIT), or >= 0.
// local
// !caps: !io
func readAtLeastMore(fd int64, want int64, got int64, deadlineNs int64, chunks []string) WsExactRes {
	if (got >= want) {
		return WsExactOk{Data: wsJoinChunks(chunks)}
	} else {
		rem := alWrap((want - got))
		ask := func() any {
			if (rem < 4096) {
				return 4096
			} else if (rem > 65536) {
				return 65536
			} else {
				return rem
			}
		}()
		ms := func() any {
			if (deadlineNs == -1) {
				return -1
			} else if (deadlineNs == -2) {
				return 0
			} else {
				return wssMsLeft(deadlineNs)
			}
		}()
		chunk := func() any { if ((deadlineNs >= 0) && (ms == 0)) { return nil }; return net.acrTcpReadOpt(fd, ask, ms) }()
		if (chunk == nil) {
			return WsExactTimeout{PartialBuf: wsJoinChunks(chunks)}
		} else if (alLen(chunk) == 0) {
			return WsExactErr{}
		} else {
			return readAtLeastMore(fd, want, alWrap((got + alLen(chunk))), deadlineNs, alCons(chunk, chunks))
		}
	}
}

// Write complete string data to fd within timeout-ms, returning t iff every byte was sent.
// local
// !caps: !io
func tcpWriteAll(fd int64, data string, timeoutMs int64) bool {
	nw := net.acrTcpWriteOpt(fd, data, timeoutMs)
	return ((!(nw == nil)) && (nw == alLen(data)))
}

// Read and validate one RFC 6455 frame from fd + buf[off..) in O(wire) time using wss-parse-frame:
// advances off in place without copying the unread remainder, compacting only when more bytes are needed.
// local
// !caps: !io
func readOneFrame(fd int64, buf string, off int64, isClient bool, maxFrameBytes int64, deadlineNs int64) WsFrameRes {
	__xar_m := wssParseFrame(buf, off, isClient, maxFrameBytes)
	if __xar_v, ok := __xar_m.(WssParseFrame); ok {
		fin := __xar_v.Fin
		_ = fin
		opcode := __xar_v.Opcode
		_ = opcode
		payload := __xar_v.Payload
		_ = payload
		used := __xar_v.Used
		_ = used
		off1 := alWrap((off + used))
		blen := alLen(buf)
		if (off1 == blen) {
			return WsFrameOk{Fin: fin, Rsv: 0, Opcode: opcode, Masked: nil, Payload: payload, NextBuf: "", NextOff: 0}
		} else {
			return WsFrameOk{Fin: fin, Rsv: 0, Opcode: opcode, Masked: nil, Payload: payload, NextBuf: buf, NextOff: off1}
		}
	}
	if __xar_v, ok := __xar_m.(WssParseErr); ok {
		code := __xar_v.Code
		_ = code
		detail := __xar_v.Detail
		_ = detail
		return WsFrameProtoErr{Code: code, Detail: detail, NextBuf: buf, NextOff: off}
	}
	if __xar_v, ok := __xar_m.(WssParseNeed); ok {
		need := __xar_v.Need
		_ = need
		blen := alLen(buf)
		rest := func() any { if (off == 0) { return buf }; return alSub(buf, off, blen) }()
		rlen := alLen(rest)
		__xar_m_2 := readAtLeastMore(
			fd,
			need,
			rlen,
			deadlineNs,
			func() any { if (rlen == 0) { return nil }; return []any{rest} }(),
		)
		if __xar_v_2, ok := __xar_m_2.(WsExactOk); ok {
			buf1 := __xar_v_2.Data
			_ = buf1
			return readOneFrame(fd, buf1, 0, isClient, maxFrameBytes, deadlineNs)
		}
		if __xar_v_2, ok := __xar_m_2.(WsExactTimeout); ok {
			partial := __xar_v_2.PartialBuf
			_ = partial
			return WsFrameTimeout{PartialBuf: partial, PartialOff: 0}
		}
		if _, ok := __xar_m_2.(WsExactErr); ok {
			return WsFrameEof{}
		}
		panic("non-exhaustive")
	}
	panic("non-exhaustive")
}

// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p):
// registration-free local actor liveness check (no monitor allocation per send/recv).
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

// Discard writer acknowledgements left over from an earlier timed-out request (requests are synchronous).
// local
// !caps: !actors
func wsFlushWriteAcks() bool {
	__xar_msg := alRecvTimeout(0) // recv-match
	if __xar_msg == nil {
		return true
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if _, ok := __xar_m.(WsWriteAck); ok {
			return wsFlushWriteAcks()
		}
		panic("non-exhaustive")
	}
}

// Wait up to rem-ms for writer's acknowledgement, checking liveness on doubling slices so a closed or
// crashed writer returns nil promptly instead of stalling for 30 s.
// local
// !caps: !actors
func wsAwaitWriteAck(writer AlPid[WsWriterCmd], sliceMs int64, remMs int64) bool {
	if (remMs <= 0) {
		return nil
	} else {
		w := func() any { if (remMs < sliceMs) { return remMs }; return sliceMs }()
		st := func() any {
			__xar_msg := alRecvTimeout(w) // recv-match
			if __xar_msg == nil {
				return alSym("wait")
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if __xar_v, ok := __xar_m.(WsWriteAck); ok {
					from := __xar_v.From
					_ = from
					ok := __xar_v.Ok
					_ = ok
					if alEqual(from, writer) {
						if alTruthy(ok) {
							return alSym("ok")
						} else {
							return alSym("fail")
						}
					}
				}
				return nil
			}
		}()
		if alEq(st, alSym("ok")) {
			return true
		} else if alEq(st, alSym("fail")) {
			return nil
		} else if alTruthy(__acr_rt_pid_alive(writer)) {
			return wsAwaitWriteAck(
				writer,
				func() any { if (sliceMs < 500) { return alWrap((sliceMs * 2)) }; return 500 }(),
				alWrap((remMs - w)),
			)
		} else {
			__xar_msg := alRecvTimeout(0) // recv-match
			if __xar_msg == nil {
				return nil
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if __xar_v, ok := __xar_m.(WsWriteAck); ok {
					from := __xar_v.From
					_ = from
					ok := __xar_v.Ok
					_ = ok
					if alEqual(from, writer) {
						return ok
					}
				}
				panic("non-exhaustive")
			}
		}
	}
}

// Synchronously request writer actor to transmit one frame, returning t on success (nil immediately if dead).
// local
// !caps: !actors
func writerSendFrame(writer AlPid[WsWriterCmd], opcode int64, fin bool, payload string) bool {
	wsFlushWriteAcks()
	if (!alTruthy(__acr_rt_pid_alive(writer))) {
		return nil
	} else {
		me := self()
		send(writer, WsWriteFrame{ReplyTo: me, Opcode: opcode, Fin: fin, Payload: payload})
		return wsAwaitWriteAck(writer, 50, 30000)
	}
}

// Dedicated per-connection writer actor serializing all outgoing frames and close handshake on fd.
// local
// !caps: (!io !fs-ro !actors)
func wsWriterLoop(fd int64, isClient bool, writeTmo int64, closeSent bool, fdClosed bool, owner *AlPid[WsConnReply]) AlSym {
	wself := self()
	__xar_msg := alRecv() // recv-match
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		reason := alHead(alTail(alTail(__xar_msg)))
		_ = reason
		if ((!(owner == nil)) && alEqual(p, owner)) {
			if (alEq(reason, alSym("normal")) && (!alTruthy(fdClosed))) {
				net.acrTcpClose(fd)
			}
			return alSym("owner-down")
		}
	}
	if __xar_v, ok := __xar_msg.(WsWriteFrame); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		opcode := __xar_v.Opcode
		_ = opcode
		fin := __xar_v.Fin
		_ = fin
		payload := __xar_v.Payload
		_ = payload
		if (alTruthy(closeSent) || alTruthy(fdClosed)) {
			send(replyTo, WsWriteAck{From: wself, Ok: nil, AlreadyClosed: true})
			return wsWriterLoop(fd, isClient, writeTmo, closeSent, fdClosed, owner)
		} else {
			mask4 := func() any { if alTruthy(isClient) { return acrWsRandBytes(4) }; return "" }()
			wire_2 := wire.encodeWsFrame(opcode, fin, isClient, mask4, payload)
			ok := tcpWriteAll(fd, wire_2, writeTmo)
			send(replyTo, WsWriteAck{From: wself, Ok: ok, AlreadyClosed: nil})
			return wsWriterLoop(fd, isClient, writeTmo, closeSent, fdClosed, owner)
		}
	}
	if __xar_v, ok := __xar_msg.(WsWriteClose); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		code := __xar_v.Code
		_ = code
		reason := __xar_v.Reason
		_ = reason
		shutdownFd := __xar_v.ShutdownFd
		_ = shutdownFd
		already := closeSent
		ok := func() any {
			if (alTruthy(closeSent) || alTruthy(fdClosed)) {
				return true
			} else {
				payload := wire.encodeClosePayload(code, reason)
				mask4 := func() any { if alTruthy(isClient) { return acrWsRandBytes(4) }; return "" }()
				wire_2 := wire.encodeWsFrame(8, true, isClient, mask4, payload)
				return tcpWriteAll(fd, wire_2, writeTmo)
			}
		}()
		_cl := func() any { if (alTruthy(shutdownFd) && (!alTruthy(fdClosed))) { return net.acrTcpClose(fd) }; return nil }()
		nextClosed := alOr(fdClosed, func() any { return shutdownFd })
		send(replyTo, WsWriteAck{From: wself, Ok: ok, AlreadyClosed: already})
		return wsWriterLoop(fd, isClient, writeTmo, true, nextClosed, owner)
	}
	if __xar_v, ok := __xar_msg.(WsWriterStop); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		if (!alTruthy(fdClosed)) {
			net.acrTcpClose(fd)
		}
		send(replyTo, WsWriteAck{From: wself, Ok: true, AlreadyClosed: true})
		return alSym("stopped")
	}
	return wsWriterLoop(fd, isClient, writeTmo, closeSent, fdClosed, owner)
}

// Read one complete WebSocket message (handling fragmentation, credit-bounded auto-Pong on Ping, and
// Close reply) under one shared monotonic deadline-ns (-1 = infinite, -2 = non-blocking poll, >= 0 = ns)
// so Ping floods or Slowloris frames cannot stretch a receive past its timeout while preserving partial
// cursor, fragment state, and in-flight Pong state across timeouts.
// local
// !caps: (!io !actors)
func wsReadMessageLoop(fd int64, buf string, off int64, isClient bool, maxFrameBytes int64, deadlineNs int64, writer AlPid[WsWriterCmd], frag WsFragState, pong WsPongWin) WsReadStep {
	fragOp := wsfragstateOp(frag)
	fragLen := wsfragstateTotalLen(frag)
	fragParts := wsfragstateParts(frag)
	fragCount := wsfragstateCount(frag)
	__xar_m := readOneFrame(fd, buf, off, isClient, maxFrameBytes, deadlineNs)
	if __xar_v, ok := __xar_m.(WsFrameTimeout); ok {
		partialBuf := __xar_v.PartialBuf
		_ = partialBuf
		partialOff := __xar_v.PartialOff
		_ = partialOff
		return makeWsreadstep(nil, partialBuf, partialOff, frag, pong, nil)
	}
	if _, ok := __xar_m.(WsFrameEof); ok {
		return makeWsreadstep(nil, "", 0, wsEmptyFrag(), wsEmptyPong(), true)
	}
	if __xar_v, ok := __xar_m.(WsFrameProtoErr); ok {
		code := __xar_v.Code
		_ = code
		detail := __xar_v.Detail
		_ = detail
		buf1 := __xar_v.NextBuf
		_ = buf1
		off1 := __xar_v.NextOff
		_ = off1
		wssPostClose(writer, code, detail, nil)
		return makeWsreadstep(
			makeWsmessage(alSym("error"), detail, code),
			buf1,
			off1,
			wsEmptyFrag(),
			wsEmptyPong(),
			true,
		)
	}
	if __xar_v, ok := __xar_m.(WsFrameOk); ok {
		fin := __xar_v.Fin
		_ = fin
		_rsv := __xar_v.Rsv
		_ = _rsv
		opcode := __xar_v.Opcode
		_ = opcode
		_masked := __xar_v.Masked
		_ = _masked
		payload := __xar_v.Payload
		_ = payload
		buf1 := __xar_v.NextBuf
		_ = buf1
		off1 := __xar_v.NextOff
		_ = off1
		if (opcode == 9) {
			pong1 := wsQueuePong(pong, writer, payload)
			if alTruthy(wsDeadlineExpiredP(deadlineNs)) {
				return makeWsreadstep(nil, buf1, off1, frag, pong1, nil)
			} else {
				return wsReadMessageLoop(fd, buf1, off1, isClient, maxFrameBytes, deadlineNs, writer, frag, pong1)
			}
		} else if (opcode == 10) {
			if (fragOp > 0) {
				if alTruthy(wsDeadlineExpiredP(deadlineNs)) {
					return makeWsreadstep(nil, buf1, off1, frag, pong, nil)
				} else {
					return wsReadMessageLoop(fd, buf1, off1, isClient, maxFrameBytes, deadlineNs, writer, frag, pong)
				}
			} else {
				return makeWsreadstep(makeWsmessage(alSym("pong"), payload, 0), buf1, off1, wsEmptyFrag(), pong, nil)
			}
		} else if (opcode == 8) {
			plen := alLen(payload)
			if (plen == 0) {
				wssPostClose(writer, 0, "", nil)
				return makeWsreadstep(
					makeWsmessage(alSym("close"), "", 1005),
					buf1,
					off1,
					wsEmptyFrag(),
					wsEmptyPong(),
					true,
				)
			} else if (plen == 1) {
				wssPostClose(writer, 1002, "invalid close payload length", nil)
				return makeWsreadstep(
					makeWsmessage(alSym("error"), "invalid close payload length", 1002),
					buf1,
					off1,
					wsEmptyFrag(),
					wsEmptyPong(),
					true,
				)
			} else {
				code := wire.u16BeAt(payload, 0)
				reason := func() any { if (plen > 2) { return alSub(payload, 2, plen) }; return "" }()
				if (!alTruthy(wire.wsValidCloseCodeP(code))) {
					wssPostClose(writer, 1002, "invalid close status code", nil)
					return makeWsreadstep(
						makeWsmessage(alSym("error"), "invalid close status code", 1002),
						buf1,
						off1,
						wsEmptyFrag(),
						wsEmptyPong(),
						true,
					)
				} else if (!alTruthy(wire.wsValidUtf8P(reason))) {
					wssPostClose(writer, 1007, "invalid UTF-8 in close reason", nil)
					return makeWsreadstep(
						makeWsmessage(alSym("error"), "invalid UTF-8 in close reason", 1007),
						buf1,
						off1,
						wsEmptyFrag(),
						wsEmptyPong(),
						true,
					)
				} else {
					wssPostClose(writer, code, reason, nil)
					return makeWsreadstep(
						makeWsmessage(alSym("close"), reason, code),
						buf1,
						off1,
						wsEmptyFrag(),
						wsEmptyPong(),
						true,
					)
				}
			}
		} else if (opcode == 0) {
			if (fragOp == 0) {
				wssPostClose(writer, 1002, "unexpected continuation frame", nil)
				return makeWsreadstep(
					makeWsmessage(alSym("error"), "unexpected continuation frame", 1002),
					buf1,
					off1,
					wsEmptyFrag(),
					wsEmptyPong(),
					true,
				)
			} else if (alLen(payload) > alWrap((maxFrameBytes - fragLen))) {
				wssPostClose(writer, 1009, "fragmented message exceeds max-frame-bytes", nil)
				return makeWsreadstep(
					makeWsmessage(alSym("error"), "fragmented message exceeds max-frame-bytes", 1009),
					buf1,
					off1,
					wsEmptyFrag(),
					wsEmptyPong(),
					true,
				)
			} else if (fragCount >= wssMaxFragments()) {
				wssPostClose(writer, 1009, "fragmented message has too many frames", nil)
				return makeWsreadstep(
					makeWsmessage(alSym("error"), "fragmented message has too many frames", 1009),
					buf1,
					off1,
					wsEmptyFrag(),
					wsEmptyPong(),
					true,
				)
			} else {
				parts1 := func() any { if (alLen(payload) == 0) { return fragParts }; return alCons(payload, fragParts) }()
				frag1 := makeWsfragstate(fragOp, alWrap((fragLen + alLen(payload))), parts1, alWrap((fragCount + 1)))
				if alTruthy(fin) {
					full := bytesConcat(reverse(parts1))
					if ((fragOp == 1) && (!alTruthy(wire.wsValidUtf8P(full)))) {
						wssPostClose(writer, 1007, "invalid UTF-8 in text message", nil)
						return makeWsreadstep(
							makeWsmessage(alSym("error"), "invalid UTF-8 in text message", 1007),
							buf1,
							off1,
							wsEmptyFrag(),
							wsEmptyPong(),
							true,
						)
					} else {
						kind := func() any { if (fragOp == 1) { return alSym("text") }; return alSym("binary") }()
						return makeWsreadstep(makeWsmessage(kind, full, 0), buf1, off1, wsEmptyFrag(), pong, nil)
					}
				} else if alTruthy(wsDeadlineExpiredP(deadlineNs)) {
					return makeWsreadstep(nil, buf1, off1, frag1, pong, nil)
				} else {
					return wsReadMessageLoop(fd, buf1, off1, isClient, maxFrameBytes, deadlineNs, writer, frag1, pong)
				}
			}
		} else {
			if (fragOp > 0) {
				wssPostClose(writer, 1002, "data frame interleaved in fragmented message", nil)
				return makeWsreadstep(
					makeWsmessage(alSym("error"), "data frame interleaved in fragmented message", 1002),
					buf1,
					off1,
					wsEmptyFrag(),
					wsEmptyPong(),
					true,
				)
			} else if alTruthy(fin) {
				if ((opcode == 1) && (!alTruthy(wire.wsValidUtf8P(payload)))) {
					wssPostClose(writer, 1007, "invalid UTF-8 in text frame", nil)
					return makeWsreadstep(
						makeWsmessage(alSym("error"), "invalid UTF-8 in text frame", 1007),
						buf1,
						off1,
						wsEmptyFrag(),
						wsEmptyPong(),
						true,
					)
				} else {
					kind := func() any { if (opcode == 1) { return alSym("text") }; return alSym("binary") }()
					return makeWsreadstep(makeWsmessage(kind, payload, 0), buf1, off1, wsEmptyFrag(), pong, nil)
				}
			} else {
				frag1 := makeWsfragstate(
					opcode,
					alLen(payload),
					func() any { if (alLen(payload) == 0) { return nil }; return []any{payload} }(),
					1,
				)
				if alTruthy(wsDeadlineExpiredP(deadlineNs)) {
					return makeWsreadstep(nil, buf1, off1, frag1, pong, nil)
				} else {
					return wsReadMessageLoop(fd, buf1, off1, isClient, maxFrameBytes, deadlineNs, writer, frag1, pong)
				}
			}
		}
	}
	panic("non-exhaustive")
}

// After this side sent Close, keep reading (discarding in-flight data and Pong messages) until the
// peer's Close, a protocol error, EOF, or the shared deadline; returns the terminating message or nil.
// local
// !caps: (!io !actors)
func wsDrainCloseLoop(fd int64, buf string, off int64, isClient bool, maxFrameBytes int64, writer AlPid[WsWriterCmd], frag WsFragState, pong WsPongWin, deadlineNs int64) *WsMessage {
	if (wsHdrMsLeft(deadlineNs) == 0) {
		return nil
	} else {
		step := wsReadMessageLoop(fd, buf, off, isClient, maxFrameBytes, deadlineNs, writer, frag, pong)
		msg := wsreadstepMsg(step)
		if ((msg == nil) || alTruthy(wsreadstepTerminal(step))) {
			return msg
		} else if (alEq(wsmessageKind(msg), alSym("close")) || alEq(wsmessageKind(msg), alSym("error"))) {
			return msg
		} else {
			return wsDrainCloseLoop(
				fd,
				wsreadstepNextBuf(step),
				wsreadstepNextOff(step),
				isClient,
				maxFrameBytes,
				writer,
				wsreadstepFrag(step),
				wsreadstepPong(step),
				deadlineNs,
			)
		}
	}
}

// Dedicated per-connection reader actor owning the leftover byte cursor, reassembly state, and Pong window.
// Retires in-flight auto-Pong acknowledgements between reads so Pong bursts never backpressure the reader.
// local
// !caps: (!io !actors)
func wsReaderLoop(fd int64, buf string, off int64, isClient bool, maxFrameBytes int64, writer AlPid[WsWriterCmd], frag WsFragState, pong WsPongWin, closed bool, owner *AlPid[WsConnReply]) AlSym {
	rself := self()
	__xar_msg := alRecv() // recv-match
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		if ((!(owner == nil)) && alEqual(p, owner)) {
			return alSym("owner-down")
		}
	}
	if _, ok := __xar_msg.(WsWriteAck); ok {
		return wsReaderLoop(
			fd,
			buf,
			off,
			isClient,
			maxFrameBytes,
			writer,
			frag,
			wsPongAcked(pong, writer, closed),
			closed,
			owner,
		)
	}
	if __xar_v, ok := __xar_msg.(WsReadMsg); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		timeoutMs := __xar_v.TimeoutMs
		_ = timeoutMs
		if alTruthy(closed) {
			send(replyTo, WsReadAns{From: rself, Msg: nil})
			return wsReaderLoop(
				fd,
				"",
				0,
				isClient,
				maxFrameBytes,
				writer,
				wsEmptyFrag(),
				wsEmptyPong(),
				true,
				owner,
			)
		} else {
			step := wsReadMessageLoop(
				fd,
				buf,
				off,
				isClient,
				maxFrameBytes,
				wsReadDeadline(timeoutMs),
				writer,
				frag,
				pong,
			)
			msg := wsreadstepMsg(step)
			buf1 := wsreadstepNextBuf(step)
			off1 := wsreadstepNextOff(step)
			frag1 := wsreadstepFrag(step)
			pong1 := wsreadstepPong(step)
			isTerm := wsreadstepTerminal(step)
			send(replyTo, WsReadAns{From: rself, Msg: msg})
			return wsReaderLoop(
				fd,
				func() any { if alTruthy(isTerm) { return "" }; return buf1 }(),
				func() any { if alTruthy(isTerm) { return 0 }; return off1 }(),
				isClient,
				maxFrameBytes,
				writer,
				func() any { if alTruthy(isTerm) { return wsEmptyFrag() }; return frag1 }(),
				func() any { if alTruthy(isTerm) { return wsEmptyPong() }; return pong1 }(),
				isTerm,
				owner,
			)
		}
	}
	if __xar_v, ok := __xar_msg.(WsReaderDrainClose); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		timeoutMs := __xar_v.TimeoutMs
		_ = timeoutMs
		if alTruthy(closed) {
			send(replyTo, WsReadAns{From: rself, Msg: nil})
			return alSym("stopped")
		} else {
			msg := wsDrainCloseLoop(
				fd,
				buf,
				off,
				isClient,
				maxFrameBytes,
				writer,
				frag,
				pong,
				wssDeadline(timeoutMs),
			)
			send(replyTo, WsReadAns{From: rself, Msg: msg})
			return alSym("stopped")
		}
	}
	if __xar_v, ok := __xar_msg.(WsReaderStop); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		send(replyTo, WsReadAns{From: rself, Msg: nil})
		return alSym("stopped")
	}
	return wsReaderLoop(fd, buf, off, isClient, maxFrameBytes, writer, frag, pong, closed, owner)
}

// Construct a WsConn spawning its dedicated writer and reader green actors (monitoring owner when set).
// local
// !caps: (!io !fs-ro !actors)
func wsMakeConn(fd int64, isClient bool, opts WsOpts, leftover string, path string, headers map[string]string, owner *AlPid[WsConnReply]) WsConn {
	maxFb := wsoptsMaxFrameBytes(opts)
	rdTmo := wsoptsReadTimeoutMs(opts)
	wrTmo := wsoptsWriteTimeoutMs(opts)
	writer := spawn(
		func() any {
			if (!(owner == nil)) {
				monitor(owner)
			}
			return wsWriterLoop(fd, isClient, wrTmo, nil, nil, owner)
		},
		nil,
	)
	reader := spawn(
		func() any {
			if (!(owner == nil)) {
				monitor(owner)
			}
			return wsReaderLoop(fd, leftover, 0, isClient, maxFb, writer, wsEmptyFrag(), wsEmptyPong(), nil, owner)
		},
		nil,
	)
	return makeWsconn(fd, isClient, maxFb, rdTmo, writer, reader, path, headers)
}

// Return default WebSocket options (4 MiB max frame/message size, 30s read, 15s write, 200ms accept poll).
func acrWsDefaultOpts() WsOpts {
	return makeWsopts(4194304, 30000, 15000, 200)
}

// Send an HTTP error response on a failed WebSocket Upgrade handshake.
// local
// !caps: !io
func sendUpgradeReject(fd int64, statusLine string, body string, tmo int64) bool {
	wire_2 := alCat(statusLine, "Content-Type: text/plain\r\n", "Content-Length: ", alStr(alLen(body)), "\r\n", "Connection: close\r\n\r\n", body)
	return tcpWriteAll(fd, wire_2, tmo)
}

// Validate an HTTP/1.1 Upgrade request line "GET <path> HTTP/1.1", returning (? path).
// local
func parseWsReqLine(line string) *string {
	sp1 := bytesFindByte(line, 0, 32)
	if (sp1 <= 0) {
		return nil
	} else {
		sp2 := bytesFindByte(line, alWrap((sp1 + 1)), 32)
		if ((sp2 <= alWrap((sp1 + 1))) || (alWrap((sp2 + 1)) >= alLen(line))) {
			return nil
		} else {
			method := alSub(line, 0, sp1)
			target := alSub(line, alWrap((sp1 + 1)), sp2)
			ver := alSub(line, alWrap((sp2 + 1)), alLen(line))
			if (alEqual(method, "GET") && alEqual(ver, "HTTP/1.1") && alTruthy(wire.wireAtomP(target))) {
				return target
			} else {
				panic("non-exhaustive")
			}
		}
	}
}

// Return t if Host header value is a non-empty, OWS-trimmed, valid RFC 9110 host[:port].
// local
func wsValidHostP(host string) bool {
	trimmed := wire.trimOws(host)
	return ((alLen(trimmed) > 0) && alEqual(trimmed, host) && alTruthy(h1x.validHostValueP(trimmed)))
}

// Bind path and hdrs from a parsed HTTP/1.1 Upgrade request head (hdrs is nil unless the request line and
// framing are valid), then evaluate body. Shared by the plain-TCP and TLS server upgrades.
// macro
func wsWithReqHead(block any, path any, hdrs any, body any) any {
	return alQuasiquote(alList(alSym("let*"), alList(alList(alSym("blen"), alList(alSym("len"), alUnquote(block))), alList(alSym("first-crlf"), alList(alSym("string-find"), alUnquote(block), "\r\n", 0)), alList(alSym("rline"), alList(alSym("if"), alList(alSym("fx>="), alSym("first-crlf"), 0), alList(alSym("sub"), alUnquote(block), 0, alSym("first-crlf")), alUnquote(block))), alList(alSym("hdr-start"), alList(alSym("if"), alList(alSym("fx>="), alSym("first-crlf"), 0), alList(alSym("fx+"), alSym("first-crlf"), 2), alSym("blen"))), alList(alUnquote(path), alList(alSym("if"), alList(alSym("wire/head-framing-ok-p"), alUnquote(block)), alList(alSym("parse-ws-req-line"), alSym("rline")), nil)), alList(alUnquote(hdrs), alList(alSym("if"), alList(alSym("null"), alUnquote(path)), nil, alList(alSym("wire/parse-headers-loop"), alUnquote(block), alSym("hdr-start"), alSym("blen"), alList(alSym("map")))))), alUnquote(body)))
}

// Bind hdrs from a parsed HTTP/1.1 101 response head (nil unless status line and framing are valid), then
// evaluate body. Shared by the plain-TCP and TLS clients.
// macro
func wsWithRespHead(block any, hdrs any, body any) any {
	return alQuasiquote(alList(alSym("let*"), alList(alList(alSym("blen"), alList(alSym("len"), alUnquote(block))), alList(alSym("first-crlf"), alList(alSym("string-find"), alUnquote(block), "\r\n", 0)), alList(alSym("sline"), alList(alSym("if"), alList(alSym("fx>="), alSym("first-crlf"), 0), alList(alSym("sub"), alUnquote(block), 0, alSym("first-crlf")), alUnquote(block))), alList(alSym("hdr-start"), alList(alSym("if"), alList(alSym("fx>="), alSym("first-crlf"), 0), alList(alSym("fx+"), alSym("first-crlf"), 2), alSym("blen"))), alList(alUnquote(hdrs), alList(alSym("if"), alList(alSym("and"), alList(alSym("wire/head-framing-ok-p"), alUnquote(block)), alList(alSym("ws-status-101-p"), alSym("sline"))), alList(alSym("wire/parse-headers-loop"), alUnquote(block), alSym("hdr-start"), alSym("blen"), alList(alSym("map"))), nil))), alUnquote(body)))
}

// True when an HTTP/1.1 Upgrade request carries Transfer-Encoding or a non-zero/duplicate Content-Length
// (RFC 9112 / RFC 6455 request smuggling: body bytes would otherwise be parsed as WebSocket frames).
// local
func wsReqBodyFramingP(hdrs map[string]string) bool {
	return (alHas(hdrs, "transfer-encoding") ||
		(alHas(hdrs, "content-length") && (!(alEqual(hdrs["content-length"], "0")))))
}

// Validate the Upgrade request in order: request line, body framing, version, then headers.
// Run the matching rejection and return nil, or run the success form.
// macro
func wsUpgradeDispatch(path any, hdrs any, badReq any, badVer any, badHdrs any, ok any) any {
	return alQuasiquote(alList(alSym("cond"), alList(alList(alSym("or"), alList(alSym("null"), alUnquote(path)), alList(alSym("null"), alUnquote(hdrs)), alList(alSym("ws-req-body-framing-p"), alUnquote(hdrs))), alUnquote(badReq), nil), alList(alList(alSym("not"), alList(alSym("equal"), alList(alSym("get-or"), alUnquote(hdrs), "sec-websocket-version", ""), "13")), alUnquote(badVer), nil), alList(alList(alSym("not"), alList(alSym("and"), alList(alSym("ws-valid-host-p"), alList(alSym("get-or"), alUnquote(hdrs), "host", "")), alList(alSym("wire/header-has-token-ci"), alList(alSym("get-or"), alUnquote(hdrs), "upgrade", ""), "websocket"), alList(alSym("wire/header-has-token-ci"), alList(alSym("get-or"), alUnquote(hdrs), "connection", ""), "upgrade"), alList(alSym("wire/ws-valid-client-key-p"), alList(alSym("get-or"), alUnquote(hdrs), "sec-websocket-key", "")))), alUnquote(badHdrs), nil), alList(true, alUnquote(ok))))
}

// The 101 Switching Protocols response wire text carrying the computed accept value.
// macro
func ws101Wire(accept any) any {
	return alQuasiquote(alList(alSym("cat"), "HTTP/1.1 101 Switching Protocols\r\n", "Upgrade: websocket\r\n", "Connection: Upgrade\r\n", "Sec-WebSocket-Accept: ", alUnquote(accept), "\r\n\r\n"))
}

// The client Upgrade request for host:port at req-path with key ws-key (bracketing raw IPv6 literals).
// macro
func wsClientReqWire(reqPath any, host any, port any, wsKey any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("host-hdr#"), alList(alSym("if"), alList(alSym("and"), alList(alSym("fx>"), alList(alSym("len"), alUnquote(host)), 0), alList(alSym("fx>="), alList(alSym("bytes-find-byte"), alUnquote(host), 0, 58), 0), alList(alSym("not"), alList(alSym("fx="), alList(alSym("byte"), alUnquote(host), 0), 91))), alList(alSym("cat"), "[", alUnquote(host), "]"), alUnquote(host)))), alList(alSym("cat"), "GET ", alUnquote(reqPath), " HTTP/1.1\r\n", "Host: ", alSym("host-hdr#"), ":", alList(alSym("str"), alUnquote(port)), "\r\n", "Upgrade: websocket\r\n", "Connection: Upgrade\r\n", "Sec-WebSocket-Key: ", alUnquote(wsKey), "\r\n", "Sec-WebSocket-Version: 13\r\n\r\n")))
}

// t when the parsed 101 response hdrs is non-nil, carries no forbidden 1xx body framing headers
// (RFC 9112 Section 6.1/6.3), upgrades to websocket, offers neither a subprotocol nor an extension
// (the client offered none), and carries the exact expected Sec-WebSocket-Accept.
// macro
func wsClientRespOkP(hdrs any, expectedAccept any) any {
	return alQuasiquote(alList(alSym("and"), alList(alSym("not"), alList(alSym("null"), alUnquote(hdrs))), alList(alSym("not"), alList(alSym("has"), alUnquote(hdrs), "transfer-encoding")), alList(alSym("not"), alList(alSym("has"), alUnquote(hdrs), "content-length")), alList(alSym("wire/header-has-token-ci"), alList(alSym("get-or"), alUnquote(hdrs), "upgrade", ""), "websocket"), alList(alSym("wire/header-has-token-ci"), alList(alSym("get-or"), alUnquote(hdrs), "connection", ""), "upgrade"), alList(alSym("not"), alList(alSym("has"), alUnquote(hdrs), "sec-websocket-protocol")), alList(alSym("not"), alList(alSym("has"), alUnquote(hdrs), "sec-websocket-extensions")), alList(alSym("wire/bytes-ct-eq"), alList(alSym("get-or"), alUnquote(hdrs), "sec-websocket-accept", ""), alUnquote(expectedAccept))))
}

// Internal HTTP/1.1 Upgrade handshake allowing server connections to bind reader/writer lifetime to owner.
// local
// !caps: (!io !fs-ro !actors)
func wsUpgradeImpl(fd int64, opts WsOpts, owner *AlPid[WsConnReply]) *WsConn {
	rdTmo := wsoptsReadTimeoutMs(opts)
	wrTmo := wsoptsWriteTimeoutMs(opts)
	__xar_m := readHttpHdrBlock(fd, "", 16384, rdTmo, 0)
	if _, ok := __xar_m.(WsHdrErr); ok {
		return nil
	}
	if __xar_v, ok := __xar_m.(WsHdrOk); ok {
		block := __xar_v.Block
		_ = block
		rest := __xar_v.Rest
		_ = rest
		return wsWithReqHead(
			block,
			path,
			hdrs,
			wsUpgradeDispatch(
				path,
				hdrs,
				sendUpgradeReject(fd, "HTTP/1.1 400 Bad Request\r\n", "Bad WebSocket Upgrade Request", wrTmo),
				sendUpgradeReject(
					fd,
					"HTTP/1.1 426 Upgrade Required\r\nSec-WebSocket-Version: 13\r\n",
					"Unsupported WebSocket Version",
					wrTmo,
				),
				sendUpgradeReject(
					fd,
					"HTTP/1.1 400 Bad Request\r\n",
					"Missing or Invalid WebSocket Headers",
					wrTmo,
				),
				func() any {
					accept := acrWsAcceptKey(alGet(hdrs, "sec-websocket-key"))
					resp := ws101Wire(accept)
					if (!(alTruthy(tcpWriteAll(fd, resp, wrTmo)))) {
						return nil
					} else {
						return wsMakeConn(fd, nil, opts, rest, path, hdrs, owner)
					}
				}(),
			),
		)
	}
	panic("non-exhaustive")
}

// Upgrade an already-accepted TCP socket fd via RFC 6455 HTTP/1.1 Upgrade handshake.
// Returns WsConn on success, or sends 400/426 and returns nil on invalid handshake.
// !caps: (!io !fs-ro !actors)
func acrWsUpgrade(fd int64, opts WsOpts) *WsConn {
	return wsUpgradeImpl(fd, opts, nil)
}

// Validate HTTP/1.1 101 Switching Protocols response status line, rejecting CTL/DEL bytes in the reason phrase.
// local
func wsStatus101P(line string) bool {
	sp1 := bytesFindByte(line, 0, 32)
	if (sp1 <= 0) {
		return nil
	} else {
		ver := alSub(line, 0, sp1)
		sp2 := bytesFindByte(line, alWrap((sp1 + 1)), 32)
		code := func() any { if (sp2 >= 0) { return alSub(line, alWrap((sp1 + 1)), sp2) }; return alSub(line, alWrap((sp1 + 1)), alLen(line)) }()
		return (alEqual(ver, "HTTP/1.1") &&
			alEqual(code, "101") &&
			((sp2 < 0) || alTruthy(h1x.allFieldBytesLoop(line, alWrap((sp2 + 1)), alLen(line)))))
	}
}

// Connect as a WebSocket client to host:port at path with custom WsOpts.
// Generates a cryptographic 16-byte Sec-WebSocket-Key and verifies 101 + Sec-WebSocket-Accept exact match.
// !caps: (!io !fs-ro !actors)
func acrWsConnectOpts(host string, port int64, path string, opts WsOpts) *WsConn {
	reqPath := func() any { if (alLen(path) > 0) { return path }; return "/" }()
	rdTmo := wsoptsReadTimeoutMs(opts)
	wrTmo := wsoptsWriteTimeoutMs(opts)
	if (!(alTruthy(wire.wireAtomP(host)) && alTruthy(wire.wireAtomP(reqPath)))) {
		return nil
	} else {
		fd := net.acrTcpConnectOpt(host, port, rdTmo)
		if (fd == nil) {
			return nil
		} else {
			nonce16 := acrWsRandBytes(16)
			wsKey := acrWsBase64Encode(nonce16)
			expectedAccept := acrWsAcceptKey(wsKey)
			req := wsClientReqWire(reqPath, host, port, wsKey)
			if (!(alTruthy(tcpWriteAll(fd, req, wrTmo)))) {
				net.acrTcpClose(fd)
				return nil
			} else {
				__xar_m := readHttpHdrBlock(fd, "", 16384, rdTmo, 0)
				if _, ok := __xar_m.(WsHdrErr); ok {
					net.acrTcpClose(fd)
					return nil
				}
				if __xar_v, ok := __xar_m.(WsHdrOk); ok {
					block := __xar_v.Block
					_ = block
					rest := __xar_v.Rest
					_ = rest
					return wsWithRespHead(
						block,
						hdrs,
						func() any {
							if alTruthy(wsClientRespOkP(hdrs, expectedAccept)) {
								return wsMakeConn(fd, true, opts, rest, reqPath, hdrs, nil)
							} else {
								net.acrTcpClose(fd)
								return nil
							}
						}(),
					)
				}
				panic("non-exhaustive")
			}
		}
	}
}

// Connect as a WebSocket client to host:port at path using default WsOpts.
// !caps: (!io !fs-ro !actors)
func acrWsConnect(host string, port int64, path string) *WsConn {
	return acrWsConnectOpts(host, port, path, acrWsDefaultOpts())
}

// Send a complete RFC 6455 text frame (opcode 0x1, FIN=1), rejecting invalid UTF-8 and returning t on success.
// !caps: !actors
func acrWsSendText(conn WsConn, text string) bool {
	if (!alTruthy(wire.wsValidUtf8P(text))) {
		return nil
	} else {
		return writerSendFrame(wsconnWriter(conn), 1, true, text)
	}
}

// Send a complete RFC 6455 binary frame (opcode 0x2, FIN=1), returning t on success.
// !caps: !actors
func acrWsSendBinary(conn WsConn, data string) bool {
	return writerSendFrame(wsconnWriter(conn), 2, true, data)
}

// Send an individual data or continuation frame (opcode 0x0/0x1/0x2, explicit fin flag).
// !caps: !actors
func acrWsSendFragment(conn WsConn, opcode int64, fin bool, payload string) bool {
	if (!((opcode == 0) || (opcode == 1) || (opcode == 2))) {
		return nil
	} else if ((opcode == 1) && alTruthy(fin) && (!alTruthy(wire.wsValidUtf8P(payload)))) {
		return nil
	} else {
		return writerSendFrame(wsconnWriter(conn), opcode, fin, payload)
	}
}

// Send an RFC 6455 Ping control frame (opcode 0x9, payload <= 125 bytes), returning t on success.
// !caps: !actors
func acrWsPing(conn WsConn, payload string) bool {
	if (alLen(payload) > 125) {
		return nil
	} else {
		return writerSendFrame(wsconnWriter(conn), 9, true, payload)
	}
}

// Discard reader answers left over from an earlier call; receives are synchronous, so none are current.
// local
// !caps: !actors
func wsFlushReadAnswers() bool {
	__xar_msg := alRecvTimeout(0) // recv-match
	if __xar_msg == nil {
		return true
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if _, ok := __xar_m.(WsReadAns); ok {
			return wsFlushReadAnswers()
		}
		panic("non-exhaustive")
	}
}

// Retire a reader that missed its answer deadline: kill it, wait for its 'down so it can send nothing
// more, then drop any answer it sent meanwhile, so a late answer can never satisfy a later receive.
// local
// !caps: !actors
func wsAbandonReader(reader AlPid[WsReaderCmd]) bool {
	monitor(reader)
	sup.exitActor(reader, alSym("kill"))
	{
		__xar_msg := alRecvTimeout(1000) // recv-match
		if __xar_msg == nil {
			_ = nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if ((alIsPair(__xar_m) &&
					(alHead(__xar_m) == alSym("down")) &&
					(alIsPair(alTail(__xar_m)) &&
						(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) &&
				func() bool { p := alHead(alTail(__xar_m)); _ = p; return alEqual(p, reader) }()) {
				p := alHead(alTail(__xar_m))
				_ = p
				_ = true
			}
		}
	}
	return wsFlushReadAnswers()
}

// Wait indefinitely for reader's answer, checking liveness on doubling slices so a closed/dead reader never hangs.
// local
// !caps: !actors
func wsAwaitReadInf(reader AlPid[WsReaderCmd], sliceMs int64) *WsMessage {
	got := func() any {
		__xar_msg := alRecvTimeout(sliceMs) // recv-match
		if __xar_msg == nil {
			return alCons(nil, nil)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(WsReadAns); ok {
				from := __xar_v.From
				_ = from
				msg := __xar_v.Msg
				_ = msg
				if alEqual(from, reader) {
					return alCons(true, msg)
				}
			}
			return nil
		}
	}()
	if alTruthy(alHead(got)) {
		return alTail(got)
	} else if alTruthy(__acr_rt_pid_alive(reader)) {
		return wsAwaitReadInf(
			reader,
			func() any { if (sliceMs < 500) { return alWrap((sliceMs * 2)) }; return 1000 }(),
		)
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(WsReadAns); ok {
				from := __xar_v.From
				_ = from
				msg := __xar_v.Msg
				_ = msg
				if alEqual(from, reader) {
					return msg
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Wait up to rem-ms for reader's answer, returning nil promptly if reader exits and abandoning it on deadline miss.
// local
// !caps: !actors
func wsAwaitReadBounded(reader AlPid[WsReaderCmd], sliceMs int64, remMs int64) *WsMessage {
	if (remMs <= 0) {
		wsAbandonReader(reader)
		return nil
	} else {
		w := func() any { if (remMs < sliceMs) { return remMs }; return sliceMs }()
		got := func() any {
			__xar_msg := alRecvTimeout(w) // recv-match
			if __xar_msg == nil {
				return alCons(nil, nil)
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if __xar_v, ok := __xar_m.(WsReadAns); ok {
					from := __xar_v.From
					_ = from
					msg := __xar_v.Msg
					_ = msg
					if alEqual(from, reader) {
						return alCons(true, msg)
					}
				}
				return nil
			}
		}()
		if alTruthy(alHead(got)) {
			return alTail(got)
		} else if (alWrap((remMs - w)) <= 0) {
			wsAbandonReader(reader)
			return nil
		} else if alTruthy(__acr_rt_pid_alive(reader)) {
			return wsAwaitReadBounded(
				reader,
				func() any { if (sliceMs < 500) { return alWrap((sliceMs * 2)) }; return 1000 }(),
				alWrap((remMs - w)),
			)
		} else {
			__xar_msg := alRecvTimeout(0) // recv-match
			if __xar_msg == nil {
				return nil
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if __xar_v, ok := __xar_m.(WsReadAns); ok {
					from := __xar_v.From
					_ = from
					msg := __xar_v.Msg
					_ = msg
					if alEqual(from, reader) {
						return msg
					}
				}
				panic("non-exhaustive")
			}
		}
	}
}

// Receive the next WebSocket message with explicit timeout-ms (handling fragmentation and Ping->Pong).
// Values < 0 or > 1e12 ms wait until a message arrives or the reader exits, 0 polls non-blockingly, and
// other values return nil on timeout (killing an unresponsive reader after timeout-ms + 5 s).
// !caps: !actors
func acrWsRecvTimeout(conn WsConn, timeoutMs int64) *WsMessage {
	me := self()
	reader := wsconnReader(conn)
	wsFlushReadAnswers()
	if (!alTruthy(__acr_rt_pid_alive(reader))) {
		return nil
	} else {
		send(reader, WsReadMsg{ReplyTo: me, TimeoutMs: timeoutMs})
		if ((timeoutMs < 0) || (timeoutMs > 1000000000000)) {
			return wsAwaitReadInf(reader, 50)
		} else {
			return wsAwaitReadBounded(reader, 50, alWrap((timeoutMs + 5000)))
		}
	}
}

// Receive the next WebSocket message using the connection's configured read timeout.
// !caps: !actors
func acrWsRecv(conn WsConn) *WsMessage {
	return acrWsRecvTimeout(conn, wsconnTimeoutMs(conn))
}

// Abandon a wedged Close handshake: kill the reader (and with it any TLS pump) and queue WsWriterStop,
// which the writer runs as soon as its bounded in-progress write returns, closing the socket exactly once.
// local
// !caps: !actors
func wsForceTeardown(conn WsConn) bool {
	me := self()
	writer := wsconnWriter(conn)
	reader := wsconnReader(conn)
	sup.exitActor(reader, alSym("kill"))
	send(writer, WsWriterStop{ReplyTo: me})
	{
		__xar_msg := alRecvTimeout(1000) // recv-match
		if __xar_msg == nil {
			_ = nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if ((alIsPair(__xar_m) &&
					(alHead(__xar_m) == alSym("down")) &&
					(alIsPair(alTail(__xar_m)) &&
						(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) &&
				func() bool { p := alHead(alTail(__xar_m)); _ = p; return alEqual(p, reader) }()) {
				p := alHead(alTail(__xar_m))
				_ = p
				_ = true
			}
		}
	}
	return wsFlushReadAnswers()
}

// Perform a clean, idempotent RFC 6455 Close handshake (validating UTF-8 reason and wire close code),
// stop helper actors, drain monitor notices, and close fd. Returns nil for an invalid code/reason or
// when the writer could not finish within 5 s (the connection is then torn down forcibly).
// !caps: !actors
func acrWsClose(conn WsConn, code int64, reason string) bool {
	if ((!alTruthy(wire.wsValidUtf8P(reason))) ||
		((code <= 0) && (alLen(reason) > 0)) ||
		((code > 0) && (!alTruthy(wire.wsValidCloseCodeP(code))))) {
		return nil
	} else {
		me := self()
		writer := wsconnWriter(conn)
		reader := wsconnReader(conn)
		wsFlushReadAnswers()
		wsFlushWriteAcks()
		monitor(writer)
		monitor(reader)
		send(writer, WsWriteClose{ReplyTo: me, Code: code, Reason: reason, ShutdownFd: nil})
		wState := func() any {
			__xar_msg := alRecvTimeout(5000) // recv-match
			if __xar_msg == nil {
				return alSym("timeout")
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if __xar_v, ok := __xar_m.(WsWriteAck); ok {
					from := __xar_v.From
					_ = from
					already := __xar_v.AlreadyClosed
					_ = already
					if alEqual(from, writer) {
						if alTruthy(already) {
							return alSym("already")
						} else {
							return alSym("sent")
						}
					}
				}
				if (alIsPair(__xar_m) &&
					(alHead(__xar_m) == alSym("down")) &&
					(alIsPair(alTail(__xar_m)) &&
						(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
					p := alHead(alTail(__xar_m))
					_ = p
					if alEqual(p, writer) {
						return alSym("dead")
					}
				}
				return nil
			}
		}()
		if alEq(wState, alSym("dead")) {
			{
				__xar_msg := alRecvTimeout(50) // recv-match
				if __xar_msg == nil {
					_ = true
				} else {
					__xar_m := alAt(__xar_msg, 1)
					if ((alIsPair(__xar_m) &&
							(alHead(__xar_m) == alSym("down")) &&
							(alIsPair(alTail(__xar_m)) &&
								(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) &&
						func() bool { p := alHead(alTail(__xar_m)); _ = p; return alEqual(p, reader) }()) {
						p := alHead(alTail(__xar_m))
						_ = p
						_ = true
					}
				}
			}
			return true
		} else if alEq(wState, alSym("timeout")) {
			wsForceTeardown(conn)
			return nil
		} else {
			if alEq(wState, alSym("sent")) {
				send(reader, WsReaderDrainClose{ReplyTo: me, TimeoutMs: 500})
			} else {
				send(reader, WsReaderStop{ReplyTo: me})
			}
			{
				answered := func() any {
					__xar_msg := alRecvTimeout(1500) // recv-match
					if __xar_msg == nil {
						return nil
					} else {
						__xar_m := alAt(__xar_msg, 1)
						if __xar_v, ok := __xar_m.(WsReadAns); ok {
							from := __xar_v.From
							_ = from
							if alEqual(from, reader) {
								return true
							}
						}
						if (alIsPair(__xar_m) &&
							(alHead(__xar_m) == alSym("down")) &&
							(alIsPair(alTail(__xar_m)) &&
								(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
							p := alHead(alTail(__xar_m))
							_ = p
							if alEqual(p, reader) {
								return true
							}
						}
						return nil
					}
				}()
				if alTruthy(answered) {
					_ = nil
				} else {
					sup.exitActor(reader, alSym("kill"))
				}
			}
			send(writer, WsWriterStop{ReplyTo: me})
			{
				__xar_msg := alRecvTimeout(2000) // recv-match
				if __xar_msg == nil {
					_ = nil
				} else {
					__xar_m := alAt(__xar_msg, 1)
					if (func() bool { _, ok := __xar_m.(WsWriteAck); return ok }() &&
						func() bool { from := __xar_m.(WsWriteAck).From; _ = from; return alEqual(from, writer) }()) {
						from := __xar_m.(WsWriteAck).From
						_ = from
						_ = true
					} else if ((alIsPair(__xar_m) &&
							(alHead(__xar_m) == alSym("down")) &&
							(alIsPair(alTail(__xar_m)) &&
								(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) &&
						func() bool { p := alHead(alTail(__xar_m)); _ = p; return alEqual(p, writer) }()) {
						p := alHead(alTail(__xar_m))
						_ = p
						_ = true
					}
				}
			}
			{
				__xar_msg := alRecvTimeout(200) // recv-match
				if __xar_msg == nil {
					_ = nil
				} else {
					__xar_m := alAt(__xar_msg, 1)
					if ((alIsPair(__xar_m) &&
							(alHead(__xar_m) == alSym("down")) &&
							(alIsPair(alTail(__xar_m)) &&
								(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) &&
						func() bool { p := alHead(alTail(__xar_m)); _ = p; return alEqual(p, writer) }()) {
						p := alHead(alTail(__xar_m))
						_ = p
						_ = true
					}
				}
			}
			{
				__xar_msg := alRecvTimeout(200) // recv-match
				if __xar_msg == nil {
					_ = nil
				} else {
					__xar_m := alAt(__xar_msg, 1)
					if ((alIsPair(__xar_m) &&
							(alHead(__xar_m) == alSym("down")) &&
							(alIsPair(alTail(__xar_m)) &&
								(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) &&
						func() bool { p := alHead(alTail(__xar_m)); _ = p; return alEqual(p, reader) }()) {
						p := alHead(alTail(__xar_m))
						_ = p
						_ = true
					}
				}
			}
			wsFlushReadAnswers()
			return true
		}
	}
}

// Per-connection green actor: performs Upgrade handshake, invokes user handler, and cleans up.
// local
// !caps: (!io !fs-ro !actors !e)
func wsConnActor[R any](cfd int64, handler func(WsConn) R, opts WsOpts, reaper AlPid[WsReaperMsg]) AlSym {
	conn := wsUpgradeImpl(cfd, opts, self())
	if (conn == nil) {
		net.acrTcpClose(cfd)
		send(reaper, WsReaperClosed{Cpid: self()})
		return alSym("bad-upgrade")
	} else {
		send(
			reaper,
			WsReaperTrack{Cpid: self(), Writer: wsconnWriter(conn), Reader: wsconnReader(conn)},
		)
		handler(conn)
		acrWsClose(conn, 1000, "")
		send(reaper, WsReaperClosed{Cpid: self()})
		return alSym("ok")
	}
}

// Cleanly close socket fd and terminate helper actors when a WebSocket connection actor crashes.
// local
// !caps: (!io !actors)
func wsReaperCleanup(tr WsConnTrack) bool {
	w := wsconntrackWriter(tr)
	r := wsconntrackReader(tr)
	net.acrTcpClose(wsconntrackCfd(tr))
	if (!(r == nil)) {
		sup.exitActor(r, alSym("kill"))
	}
	if (!(w == nil)) {
		sup.exitActor(w, alSym("kill"))
	}
	return true
}

// Close every active connection socket, monitor helper actors, kill all active actors, and return the
// grouped set of handles still owing a 'down notice.
// local
// !caps: (!io !actors)
func wsReaperKillAll(active map[AlPid[WsConnReply]]WsConnTrack, pids []AlPid[WsConnReply], pending WsPendingDowns) WsPendingDowns {
	if (pids == nil) {
		return pending
	} else {
		cpid := alHead(pids)
		tr := active[cpid]
		w := wsconntrackWriter(tr)
		r := wsconntrackReader(tr)
		p1 := makeWspendingdowns(
			alPut(wspendingdownsConns(pending), cpid, true),
			wspendingdownsWriters(pending),
			wspendingdownsReaders(pending),
		)
		p2 := func() any {
			if (!(r == nil)) {
				monitor(r)
				return makeWspendingdowns(
					wspendingdownsConns(p1),
					wspendingdownsWriters(p1),
					alPut(wspendingdownsReaders(p1), r, true),
				)
			} else {
				return p1
			}
		}()
		p3 := func() any {
			if (!(w == nil)) {
				monitor(w)
				return makeWspendingdowns(
					wspendingdownsConns(p2),
					alPut(wspendingdownsWriters(p2), w, true),
					wspendingdownsReaders(p2),
				)
			} else {
				return p2
			}
		}()
		net.acrTcpClose(wsconntrackCfd(tr))
		sup.exitActor(cpid, alSym("kill"))
		if (!(r == nil)) {
			sup.exitActor(r, alSym("kill"))
		}
		if (!(w == nil)) {
			sup.exitActor(w, alSym("kill"))
		}
		return wsReaperKillAll(active, alTail(pids), p3)
	}
}

// Count of killed actors still owing a 'down notice across all three protocol maps.
// local
func wsPendingDownsCount(pending WsPendingDowns) int64 {
	return alWrap((alLen(wspendingdownsConns(pending)) + alWrap((alLen(wspendingdownsWriters(pending)) + alLen(wspendingdownsReaders(pending))))))
}

// Wait for 'down from every killed connection/reader/writer actor (or deadline), cleaning up late arrivals.
// local
// !caps: (!io !actors)
func wsReaperAwaitDowns(pending WsPendingDowns, deadlineNs int64) bool {
	if (wsPendingDownsCount(pending) == 0) {
		return true
	} else {
		remMs := alDiv((deadlineNs - sysTimeNs()), 1000000)
		if (remMs <= 0) {
			return nil
		} else {
			__xar_msg := alRecvTimeout(remMs) // recv-match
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
					return wsReaperAwaitDowns(
						func() any {
							if alTruthy(pidp(p)) {
								cm := wspendingdownsConns(pending)
								wm := wspendingdownsWriters(pending)
								rm := wspendingdownsReaders(pending)
								return makeWspendingdowns(
									func() any { if alHas(cm, p) { return alDel(cm, p) }; return cm }(),
									func() any { if alHas(wm, p) { return alDel(wm, p) }; return wm }(),
									func() any { if alHas(rm, p) { return alDel(rm, p) }; return rm }(),
								)
							} else {
								return pending
							}
						}(),
						deadlineNs,
					)
				}
				if __xar_v, ok := __xar_m.(WsReaperTrack); ok {
					writer := __xar_v.Writer
					_ = writer
					reader := __xar_v.Reader
					_ = reader
					monitor(reader)
					monitor(writer)
					sup.exitActor(reader, alSym("kill"))
					sup.exitActor(writer, alSym("kill"))
					return wsReaperAwaitDowns(
						makeWspendingdowns(
							wspendingdownsConns(pending),
							alPut(wspendingdownsWriters(pending), writer, true),
							alPut(wspendingdownsReaders(pending), reader, true),
						),
						deadlineNs,
					)
				}
				if __xar_v, ok := __xar_m.(WsReaperAccept); ok {
					cfd := __xar_v.Cfd
					_ = cfd
					net.acrTcpClose(cfd)
					return wsReaperAwaitDowns(pending, deadlineNs)
				}
				panic("non-exhaustive")
			}
		}
	}
}

// Connection spawner & crash-cleanup reaper for supervised WebSocket servers.
// local
// !caps: (!io !fs-ro !actors !e)
func wsReaperLoop[R any](handler func(WsConn) R, opts WsOpts, reaperSelf AlPid[WsReaperMsg], active map[AlPid[WsConnReply]]WsConnTrack) AlSym {
	__xar_msg := alRecv() // recv-match
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		cpid := alHead(alTail(__xar_msg))
		_ = cpid
		reason := alHead(alTail(alTail(__xar_msg)))
		_ = reason
		if (alTruthy(pidp(cpid)) && alHas(active, cpid)) {
			if (!(alEq(reason, alSym("normal")))) {
				wsReaperCleanup(active[cpid])
			}
			return wsReaperLoop(handler, opts, reaperSelf, alDel(active, cpid))
		} else {
			return wsReaperLoop(handler, opts, reaperSelf, active)
		}
	}
	if __xar_v, ok := __xar_msg.(WsReaperAccept); ok {
		cfd := __xar_v.Cfd
		_ = cfd
		cpid := spawn(
			func() any {
				return wsConnActor(cfd, handler, opts, reaperSelf)
			},
			nil,
		)
		monitor(cpid)
		return wsReaperLoop(handler, opts, reaperSelf, alPut(active, cpid, makeWsconntrack(cfd, nil, nil)))
	}
	if __xar_v, ok := __xar_msg.(WsReaperTrack); ok {
		cpid := __xar_v.Cpid
		_ = cpid
		writer := __xar_v.Writer
		_ = writer
		reader := __xar_v.Reader
		_ = reader
		if alHas(active, cpid) {
			tr := active[cpid]
			return wsReaperLoop(
				handler,
				opts,
				reaperSelf,
				alPut(active, cpid, makeWsconntrack(wsconntrackCfd(tr), writer, reader)),
			)
		} else {
			return wsReaperLoop(handler, opts, reaperSelf, active)
		}
	}
	if __xar_v, ok := __xar_msg.(WsReaperClosed); ok {
		cpid := __xar_v.Cpid
		_ = cpid
		return wsReaperLoop(
			handler,
			opts,
			reaperSelf,
			func() any { if alHas(active, cpid) { return alDel(active, cpid) }; return active }(),
		)
	}
	if __xar_v, ok := __xar_msg.(WsReaperStop); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		{
			pending := wsReaperKillAll(
				active,
				mapKeys(active),
				makeWspendingdowns(map[any]any{}, map[any]any{}, map[any]any{}),
			)
			wsReaperAwaitDowns(pending, (sysTimeNs() + 2000000000))
		}
		send(replyTo, WsReaperStopped{From: reaperSelf})
		return alSym("stopped")
	}
	return wsReaperLoop(handler, opts, reaperSelf, active)
}

// Supervised TCP accept loop forwarding each accepted socket to the WebSocket reaper.
// local
// !caps: (!io !actors)
func wsAcceptLoop(lfd int64, reaper AlPid[WsReaperMsg], pollMs int64) AlSym {
	cfd := net.acrTcpAcceptOpt(lfd, pollMs)
	if (!(cfd == nil)) {
		send(reaper, WsReaperAccept{Cfd: cfd})
	}
	return wsAcceptLoop(lfd, reaper, pollMs)
}

// Open the shared WS/WSS TCP listener and supervise the accept loop feeding its reaper.
// Return the server handle, or nil if the port cannot be bound.
// macro
func wsServeListener(port any, opts any, child any, reaperExpr any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("lp"), alList(alSym("net/acr-tcp-listen-opt"), alUnquote(port)))), alList(alSym("if"), alList(alSym("null"), alSym("lp")), nil, alList(alSym("let*"), alList(alList(alSym("lfd"), alList(alSym("car"), alSym("lp"))), alList(alSym("bound-port"), alList(alSym("cdr"), alSym("lp"))), alList(alSym("poll-ms"), alList(alSym("wsopts-accept-poll-ms"), alUnquote(opts))), alList(alSym("reaper"), alUnquote(reaperExpr)), alList(alSym("specs"), alList(alSym("list"), alList(alSym("sup/acr-child-spec"), alUnquote(child), alList(alSym("lambda"), nil, alList(alSym("ws-accept-loop"), alSym("lfd"), alSym("reaper"), alSym("poll-ms")))))), alList(alList(alSym("sup-pid"), alList(alSym("pid"), alSym("sup/supctl"))), alList(alSym("sup/start-supervisor-typed-opts"), alList(alSym("quote"), alSym("one-for-one")), alSym("specs"), 100, 60)), alList(alSym("_ready"), alList(alSym("recv-match"), alList(alList(alSym("list"), alList(alSym("quote"), alSym("sup-ready")), alSym("p"), alSym("_")), alSym(":when"), alList(alSym("equal"), alSym("p"), alSym("sup-pid")), alList(alSym("quote"), alSym("ok"))), alList(alList(alSym(":after"), 5000), alList(alSym("quote"), alSym("timeout")))))), alList(alSym("make-wsserver"), alSym("lfd"), alSym("bound-port"), alSym("sup-pid"), alSym("reaper"))))))
}

// Start a supervised green-actor WebSocket server on port (0 = ephemeral) with custom WsOpts.
// !caps: (!io !fs-ro !actors !e)
func acrWsServeOpts[R any](port int64, handler func(WsConn) R, opts WsOpts) *WsServer {
	return wsServeListener(
		port,
		opts,
		alSym("ws-listener"),
		spawn(
			func() any {
				return wsReaperLoop(handler, opts, self(), map[any]any{})
			},
			nil,
		),
	)
}

// Start a supervised green-actor WebSocket server on port (0 = ephemeral) with default WsOpts.
// !caps: (!io !fs-ro !actors !e)
func acrWsServe[R any](port int64, handler func(WsConn) R) *WsServer {
	return acrWsServeOpts(port, handler, acrWsDefaultOpts())
}

// Return the bound TCP port number of a running WebSocket server.
func acrWsPort(srv WsServer) int64 {
	return wsserverPort(srv)
}

// Cleanly stop a running WebSocket server: stop supervisor, close listener socket, stop reaper.
// !caps: (!io !actors)
func acrWsStop(srv WsServer) bool {
	supPid := wsserverSup(srv)
	lfd := wsserverLfd(srv)
	reaper := wsserverReaper(srv)
	me := self()
	send(supPid, alCons(alSym("stop"), alCons(me, nil)))
	net.acrTcpClose(lfd)
	{
		__xar_msg := alRecvTimeout(5000) // recv-match
		if __xar_msg == nil {
			alSym("timeout")
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if ((alIsPair(__xar_m) &&
					(alHead(__xar_m) == alSym("sup-stopped")) &&
					(alIsPair(alTail(__xar_m)) && (alTail(alTail(__xar_m)) == nil))) &&
				func() bool { p := alHead(alTail(__xar_m)); _ = p; return alEqual(p, supPid) }()) {
				p := alHead(alTail(__xar_m))
				_ = p
				alSym("ok")
			}
		}
	}
	send(reaper, WsReaperStop{ReplyTo: me})
	{
		__xar_msg := alRecvTimeout(5000) // recv-match
		if __xar_msg == nil {
			alSym("timeout")
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if (func() bool { _, ok := __xar_m.(WsReaperStopped); return ok }() &&
				func() bool { p := __xar_m.(WsReaperStopped).From; _ = p; return alEqual(p, reaper) }()) {
				p := __xar_m.(WsReaperStopped).From
				_ = p
				alSym("ok")
			}
		}
	}
	return true
}

// Result of reading an HTTP Upgrade header block from a TLS stream; both carry the latest TLS state.
type WssTlsHdr interface {
	isWssTlsHdr()
}

type WssTlsHdrOk struct {
	Tconn tls.Tlsconnection
	Block string
	Rest string
}

func (WssTlsHdrOk) isWssTlsHdr() {}

type WssTlsHdrErr struct {
	Tconn tls.Tlsconnection
	Tag AlSym
	Detail string
}

func (WssTlsHdrErr) isWssTlsHdr() {}

// Result of parsing one WebSocket frame from buffered plaintext: bytes still needed past the offset,
// a complete frame and the bytes it used, or a protocol error with its close code.
type WssParse interface {
	isWssParse()
}

type WssParseNeed struct {
	Need int64
}

func (WssParseNeed) isWssParse() {}

type WssParseFrame struct {
	Fin bool
	Opcode int64
	Payload string
	Used int64
}

func (WssParseFrame) isWssParse() {}

type WssParseErr struct {
	Code int64
	Detail string
}

func (WssParseErr) isWssParse() {}

// Messages accepted by a WSS TLS pump actor: credits returned by the reader as it consumes chunks.
type WssPumpCmd interface {
	isWssPumpCmd()
}

type WssPumpCredit struct {
	N int64
}

func (WssPumpCredit) isWssPumpCmd() {}

// WSS reader buffering state: plaintext buf from off, unjoined chunks (newest first) with their byte
// count, bytes needed for progress, fragmented-message reassembly, pump EOF / terminal flags, and the
// auto-Pong window: whether a Pong awaits the writer's acknowledgement, and the latest unanswered Ping.
type WssRd struct {
	Buf string
	Off int64
	Pend []string
	PendLen int64
	Need int64
	FragOp int64
	FragLen int64
	FragParts []string
	FragCount int64
	Eof bool
	Closed bool
	PongOut bool
	PongPend *string
}

func makeWssrd(buf string, off int64, pend []string, pendLen int64, need int64, fragOp int64, fragLen int64, fragParts []string, fragCount int64, eof bool, closed bool, pongOut bool, pongPend *string) WssRd {
	return WssRd{Buf: buf, Off: off, Pend: pend, PendLen: pendLen, Need: need, FragOp: fragOp, FragLen: fragLen, FragParts: fragParts, FragCount: fragCount, Eof: eof, Closed: closed, PongOut: pongOut, PongPend: pongPend}
}

// One reader step: the updated buffering state and the message to deliver (nil on timeout or EOF).
type WssRdOut struct {
	St WssRd
	Msg *WsMessage
}

func makeWssrdout(st WssRd, msg *WsMessage) WssRdOut {
	return WssRdOut{St: st, Msg: msg}
}

// Extract the underlying TCP socket descriptor from a TLSConnection.
// local
func wssTlsFd(conn tls.Tlsconnection) int64 {
	_ = conn
	if false {
		return f
	}
	panic("non-exhaustive")
}

// Write complete plaintext data through TLS, returning the updated connection or nil (socket closed).
// local
// !caps: !io
func wssTlsWriteAll(conn tls.Tlsconnection, data string) *tls.Tlsconnection {
	return tls.acrTlsWrite(conn, data)
}

// Milliseconds left before an absolute deadline (at least 1 while time remains, 0 once expired).
// local
// !caps: !io
func wssMsLeft(deadlineNs int64) int64 {
	left := alWrap((deadlineNs - sysTimeNs()))
	if (left <= 0) {
		return 0
	} else {
		return alWrap((alWrap(alDiv(left, 1000000)) + 1))
	}
}

// Absolute deadline for a relative timeout, or -1 for an infinite (negative or overflow-clamped) timeout.
// local
// !caps: !io
func wssDeadline(timeoutMs int64) int64 {
	if (timeoutMs < 0) {
		return -1
	} else {
		now := sysTimeNs()
		maxMs := alWrap(alDiv(alWrap((1152921504606846975 - now)), 1000000))
		if (timeoutMs > maxMs) {
			return -1
		} else {
			return alWrap((now + alWrap((timeoutMs * 1000000))))
		}
	}
}

// Split a completed WSS TLS Upgrade header buffer at "\r\n\r\n" offset idx, failing closed above max-bytes.
// local
func wssTlsHdrSplit(conn tls.Tlsconnection, full string, idx int64, maxBytes int64) WssTlsHdr {
	if (idx > maxBytes) {
		return WssTlsHdrErr{Tconn: conn, Tag: alSym("too-large"), Detail: "header too large"}
	} else {
		after := alWrap((idx + 4))
		flen := alLen(full)
		return WssTlsHdrOk{Tconn: conn, Block: alSub(full, 0, idx), Rest: func() any { if (after == flen) { return "" }; return alSub(full, after, flen) }()}
	}
}

// O(N) TLS header gather loop: accumulates decrypted records in parts and probes only (tail + data)
// for "\r\n\r\n" under one deadline-ns (prevents quadratic copying on 1-byte TLS record trickles).
// local
// !caps: !io
func wssTlsHdrGather(conn tls.Tlsconnection, parts []string, total int64, tail string, maxBytes int64, deadlineNs int64, emptyBudget int64) WssTlsHdr {
	if (total >= alWrap((maxBytes + 4))) {
		return WssTlsHdrErr{Tconn: conn, Tag: alSym("too-large"), Detail: "header too large"}
	} else {
		ms := wsHdrMsLeft(deadlineNs)
		if (ms == 0) {
			return WssTlsHdrErr{Tconn: conn, Tag: alSym("timeout"), Detail: "header read timeout"}
		} else {
			rd := tls.acrTlsRead(conn, ms)
			if (rd == nil) {
				return WssTlsHdrErr{Tconn: conn, Tag: alSym("eof"), Detail: "tls read failed"}
			} else if (!stringp(alTail(rd))) {
				return WssTlsHdrErr{Tconn: alHead(rd), Tag: alSym("eof"), Detail: "unexpected eof in headers"}
			} else if (alLen(alTail(rd)) == 0) {
				if (emptyBudget <= 0) {
					return WssTlsHdrErr{Tconn: alHead(rd), Tag: alSym("eof"), Detail: "empty record flood"}
				} else {
					return wssTlsHdrGather(alHead(rd), parts, total, tail, maxBytes, deadlineNs, alWrap((emptyBudget - 1)))
				}
			} else {
				data := alTail(rd)
				probe := func() any { if (alLen(tail) == 0) { return data }; return alCat(tail, data) }()
				k := stringFind(probe, "\r\n\r\n", 0)
				nextParts := alCons(data, parts)
				nextTotal := alWrap((total + alLen(data)))
				if (k >= 0) {
					return wssTlsHdrSplit(
						alHead(rd),
						wsJoinChunks(nextParts),
						alWrap((alWrap((total - alLen(tail))) + k)),
						maxBytes,
					)
				} else {
					return wssTlsHdrGather(alHead(rd), nextParts, nextTotal, wsTail(probe, 3), maxBytes, deadlineNs, 32)
				}
			}
		}
	}
}

// Read HTTP headers from TLS until "\r\n\r\n" (bounded by max-bytes and one absolute deadline) in O(N) time.
// A nil TLS read is terminal, so every error returns the latest state for the caller to close.
// local
// !caps: !io
func wssTlsReadHttpHdr(conn tls.Tlsconnection, buf string, maxBytes int64, deadlineNs int64, scanFrom int64, emptyBudget int64) WssTlsHdr {
	blen := alLen(buf)
	idx := func() any { if (blen == 0) { return -1 }; return stringFind(buf, "\r\n\r\n", scanFrom) }()
	if (idx >= 0) {
		return wssTlsHdrSplit(conn, buf, idx, maxBytes)
	} else if (blen >= alWrap((maxBytes + 4))) {
		return WssTlsHdrErr{Tconn: conn, Tag: alSym("too-large"), Detail: "header too large"}
	} else {
		return wssTlsHdrGather(
			conn,
			func() any { if (blen == 0) { return nil }; return []any{buf} }(),
			blen,
			wsTail(buf, 3),
			maxBytes,
			deadlineNs,
			emptyBudget,
		)
	}
}

// Finish parsing once header and payload length are known: wait for the whole frame, then unmask it.
// Guard against 61-bit fixnum wraparound when plen approaches 2^60 - 1.
// local
func wssParseBody(buf string, off int64, n int64, fin bool, opcode int64, masked bool, hlen int64, plen int64) WssParse {
	hdr := alWrap((hlen + func() any { if alTruthy(masked) { return 4 }; return 0 }()))
	fxMax := 1152921504606846975
	if ((n < hdr) || (plen > alWrap((n - hdr)))) {
		return WssParseNeed{Need: func() any { if (plen > alWrap((fxMax - hdr))) { return fxMax }; return alWrap((hdr + plen)) }()}
	} else {
		pstart := alWrap((off + hdr))
		return WssParseFrame{Fin: fin, Opcode: opcode, Payload: func() any { if alTruthy(masked) { return wire.wsUnmask(buf, pstart, plen, alWrap((off + hlen))) }; return alSub(buf, pstart, alWrap((pstart + plen))) }(), Used: alWrap((hdr + plen))}
	}
}

// Parse and validate one RFC 6455 frame at buf[off..]: RSV, opcode, control-frame FIN and length,
// mask direction, minimal length encoding, and max-frame-bytes, reporting errors as soon as known.
// local
func wssParseFrame(buf string, off int64, isClient bool, maxFrameBytes int64) WssParse {
	n := alWrap((alLen(buf) - off))
	if (n < 2) {
		return WssParseNeed{Need: 2}
	} else {
		b0 := alAt(buf, off)
		b1 := alAt(buf, alWrap((off + 1)))
		fin := (!((b0 & 128) == 0))
		rsv := (b0 & 112)
		opcode := (b0 & 15)
		masked := (!((b1 & 128) == 0))
		len7 := (b1 & 127)
		isCtrl := (opcode >= 8)
		hlen := func() any {
			if (len7 == 126) {
				return 4
			} else if (len7 == 127) {
				return 10
			} else {
				return 2
			}
		}()
		if (!(rsv == 0)) {
			return WssParseErr{Code: 1002, Detail: "non-zero RSV bits"}
		} else if (!alTruthy(wire.wsValidOpcodeP(opcode))) {
			return WssParseErr{Code: 1002, Detail: "unsupported opcode"}
		} else if (alTruthy(isCtrl) && (!alTruthy(fin))) {
			return WssParseErr{Code: 1002, Detail: "fragmented control frame"}
		} else if (alTruthy(isCtrl) && (len7 > 125)) {
			return WssParseErr{Code: 1002, Detail: "control frame payload > 125"}
		} else if ((!alTruthy(isClient)) && (!alTruthy(masked))) {
			return WssParseErr{Code: 1002, Detail: "unmasked client frame"}
		} else if (alTruthy(isClient) && alTruthy(masked)) {
			return WssParseErr{Code: 1002, Detail: "masked server frame"}
		} else if (len7 <= 125) {
			if (len7 > maxFrameBytes) {
				return WssParseErr{Code: 1009, Detail: "frame exceeds max-frame-bytes"}
			} else {
				return wssParseBody(buf, off, n, fin, opcode, masked, 2, len7)
			}
		} else if (n < hlen) {
			return WssParseNeed{Need: hlen}
		} else if (len7 == 126) {
			plen := wire.u16BeAt(buf, alWrap((off + 2)))
			if (plen < 126) {
				return WssParseErr{Code: 1002, Detail: "non-minimal 16-bit payload length"}
			} else if (plen > maxFrameBytes) {
				return WssParseErr{Code: 1009, Detail: "frame exceeds max-frame-bytes"}
			} else {
				return wssParseBody(buf, off, n, fin, opcode, masked, 4, plen)
			}
		} else {
			hi := wire.u32BeAt(buf, alWrap((off + 2)))
			lo := wire.u32BeAt(buf, alWrap((off + 6)))
			maxHi := alShr(maxFrameBytes, 32)
			maxLo := (maxFrameBytes & 4294967295)
			if (!((hi & 2147483648) == 0)) {
				return WssParseErr{Code: 1002, Detail: "64-bit payload length has MSB set"}
			} else if ((hi == 0) && (lo < 65536)) {
				return WssParseErr{Code: 1002, Detail: "non-minimal 64-bit payload length"}
			} else if ((hi > maxHi) || ((hi == maxHi) && (lo > maxLo))) {
				return WssParseErr{Code: 1009, Detail: "frame exceeds max-frame-bytes"}
			} else {
				return wssParseBody(buf, off, n, fin, opcode, masked, 10, (alWrap(alShl(hi, 32)) | lo))
			}
		}
	}
}

// Maximum frames (including empty continuations) in one fragmented message, for ws:// and wss://.
// local
func wssMaxFragments() int64 {
	return 65536
}

// Plaintext chunks the pump may forward before it must wait for reader credit.
// local
func wssPumpWindow() int64 {
	return 16
}

// Fresh reader state holding the plaintext left over from the HTTP upgrade.
// local
func wssRdInit(leftover string) WssRd {
	return makeWssrd(leftover, 0, nil, 0, 2, 0, 0, nil, 0, nil, nil, nil, nil)
}

// Copy a WssRd, replacing the named fields: (wssrd-copy st buf expr off expr ...). Every other field is
// read from st through its accessor, in declaration order.
// macro
func wssrdCopy(st any, kvs ...any) any {
	defaults := []any{
		alCons(alSym("buf"), alQuasiquote(alList(alSym("wssrd-buf"), alUnquote(st)))),
		alCons(alSym("off"), alQuasiquote(alList(alSym("wssrd-off"), alUnquote(st)))),
		alCons(alSym("pend"), alQuasiquote(alList(alSym("wssrd-pend"), alUnquote(st)))),
		alCons(alSym("pend-len"), alQuasiquote(alList(alSym("wssrd-pend-len"), alUnquote(st)))),
		alCons(alSym("need"), alQuasiquote(alList(alSym("wssrd-need"), alUnquote(st)))),
		alCons(alSym("frag-op"), alQuasiquote(alList(alSym("wssrd-frag-op"), alUnquote(st)))),
		alCons(alSym("frag-len"), alQuasiquote(alList(alSym("wssrd-frag-len"), alUnquote(st)))),
		alCons(alSym("frag-parts"), alQuasiquote(alList(alSym("wssrd-frag-parts"), alUnquote(st)))),
		alCons(alSym("frag-count"), alQuasiquote(alList(alSym("wssrd-frag-count"), alUnquote(st)))),
		alCons(alSym("eof"), alQuasiquote(alList(alSym("wssrd-eof"), alUnquote(st)))),
		alCons(alSym("closed"), alQuasiquote(alList(alSym("wssrd-closed"), alUnquote(st)))),
		alCons(alSym("pong-out"), alQuasiquote(alList(alSym("wssrd-pong-out"), alUnquote(st)))),
		alCons(alSym("pong-pend"), alQuasiquote(alList(alSym("wssrd-pong-pend"), alUnquote(st)))),
	}
	find := func(self any, k any, xs any) any {
		if (xs == nil) {
			return nil
		} else if alEq(alHead(xs), k) {
			return xs
		} else {
			return self(self, k, alTail(alTail(xs)))
		}
	}
	fill := func(self any, fields any) any {
		if (fields == nil) {
			return nil
		} else {
			field := alHead(fields)
			hit := find(find, alHead(field), kvs)
			return alCons(func() any { if (hit == nil) { return alTail(field) }; return alHead(alTail(hit)) }(), self(self, alTail(fields)))
		}
	}
	return alQuasiquote(alList(alSym("make-wssrd"), alUnquoteSplice(fill(fill, defaults))))
}

// Copy a reader state with new buffer position, need, and fragment state.
// local
func wssRdWith(st WssRd, buf string, off int64, need int64, fragOp int64, fragLen int64, fragParts []string, fragCount int64) WssRd {
	return wssrdCopy(
		st,
		buf,
		buf,
		off,
		off,
		need,
		need,
		fragOp,
		fragOp,
		fragLen,
		fragLen,
		fragParts,
		fragParts,
		fragCount,
		fragCount,
	)
}

// Terminal reader state: every buffer released and further reads answered with nil.
// local
func wssRdClosed(st WssRd) WssRd {
	return makeWssrd("", 0, nil, 0, 2, 0, 0, nil, 0, true, true, nil, nil)
}

// Join pending chunks onto the unread tail of buf in one copy.
// local
func wssRdCompact(st WssRd) WssRd {
	buf := wssrdBuf(st)
	tail := alSub(buf, wssrdOff(st), alLen(buf))
	return wssrdCopy(
		st,
		buf,
		bytesConcat(alCons(tail, reverse(wssrdPend(st)))),
		off,
		0,
		pend,
		nil,
		pendLen,
		0,
	)
}

// Queue one plaintext chunk from the pump without copying the buffer.
// local
func wssRdAddChunk(st WssRd, chunk string) WssRd {
	return wssrdCopy(
		st,
		pend,
		alCons(chunk, wssrdPend(st)),
		pendLen,
		alWrap((wssrdPendLen(st) + alLen(chunk))),
	)
}

// Record that the pump finished (TLS EOF, close_notify, or a terminal TLS error).
// local
func wssRdSetEof(st WssRd) WssRd {
	return wssrdCopy(st, eof, true)
}

// Copy a reader state with a new auto-Pong window (in-flight flag and pending Ping payload).
// local
func wssRdPong(st WssRd, out bool, pending *string) WssRd {
	return wssrdCopy(st, pongOut, out, pongPend, pending)
}

// Queue a frame on the writer without waiting for its acknowledgement, so a backpressured writer cannot
// stretch a receive past its deadline; the acknowledgement comes back to this reader.
// local
// !caps: !actors
func wssPostFrame(writer AlPid[WsWriterCmd], opcode int64, payload string) bool {
	var me AlPid[WsWriterReply] = self()
	return send(writer, WsWriteFrame{ReplyTo: me, Opcode: opcode, Fin: true, Payload: payload})
}

// Answer a Ping. At most one Pong is in flight: while the writer has not acknowledged it, only the
// latest Ping payload is remembered (RFC 6455 5.5.3), so a Ping flood cannot queue unbounded Pong
// records on the writer or acknowledgements on this reader.
// local
// !caps: !actors
func wssRdQueuePong(st WssRd, writer AlPid[WsWriterCmd], payload string) WssRd {
	if alTruthy(wssrdPongOut(st)) {
		return wssRdPong(st, true, payload)
	} else {
		wssPostFrame(writer, 10, payload)
		return wssRdPong(st, true, nil)
	}
}

// A writer acknowledgement retires the in-flight Pong: send the latest pending Ping's Pong, if any,
// or leave the window empty. Terminal states ignore it (only the Close acknowledgement remains).
// local
// !caps: !actors
func wssRdPongAcked(st WssRd, writer AlPid[WsWriterCmd]) WssRd {
	pending := wssrdPongPend(st)
	if alTruthy(wssrdClosed(st)) {
		return st
	} else if (pending == nil) {
		return wssRdPong(st, nil, nil)
	} else {
		wssPostFrame(writer, 10, pending)
		return wssRdPong(st, true, nil)
	}
}

// Queue a Close frame (at most once per connection) on the writer, optionally closing the transport.
// local
// !caps: !actors
func wssPostClose(writer AlPid[WsWriterCmd], code int64, reason string, shutdown bool) bool {
	var me AlPid[WsWriterReply] = self()
	return send(writer, WsWriteClose{ReplyTo: me, Code: code, Reason: reason, ShutdownFd: shutdown})
}

// Fail the connection with a protocol error: queue the Close and deliver a terminal 'error message.
// local
// !caps: !actors
func wssRdFail(writer AlPid[WsWriterCmd], code int64, detail string) WssRdOut {
	wssPostClose(writer, code, detail, nil)
	return makeWssrdout(wssRdClosed(wssRdInit("")), makeWsmessage(alSym("error"), detail, code))
}

// Handle a validated peer Close frame: check status code and UTF-8 reason, echo Close, and finish.
// local
// !caps: !actors
func wssRdCloseFrame(writer AlPid[WsWriterCmd], payload string) WssRdOut {
	plen := alLen(payload)
	done := wssRdClosed(wssRdInit(""))
	if (plen == 0) {
		wssPostClose(writer, 0, "", nil)
		return makeWssrdout(done, makeWsmessage(alSym("close"), "", 1005))
	} else if (plen == 1) {
		return wssRdFail(writer, 1002, "invalid close payload length")
	} else {
		code := wire.u16BeAt(payload, 0)
		reason := func() any { if (plen > 2) { return alSub(payload, 2, plen) }; return "" }()
		if (!alTruthy(wire.wsValidCloseCodeP(code))) {
			return wssRdFail(writer, 1002, "invalid close status code")
		} else if (!alTruthy(wire.wsValidUtf8P(reason))) {
			return wssRdFail(writer, 1007, "invalid UTF-8 in close reason")
		} else {
			wssPostClose(writer, code, reason, nil)
			return makeWssrdout(done, makeWsmessage(alSym("close"), reason, code))
		}
	}
}

// True when a non-negative WSS deadline has elapsed.
// local
// !caps: !io
func wssDeadlineExpiredP(deadlineNs int64) bool {
	return ((deadlineNs >= 0) && (wssMsLeft(deadlineNs) == 0))
}

// Wait (until the deadline, -1 = forever, 0 ms = non-blocking poll of already-queued pump chunks) for the
// pump's next chunk or EOF, returning credit for each chunk consumed and retiring the in-flight Pong on each
// writer acknowledgement; on timeout the state is returned with a nil message.
// local
// !caps: (!io !actors)
func wssRdWait(st WssRd, isClient bool, maxFrameBytes int64, writer AlPid[WsWriterCmd], pump *AlPid[WssPumpCmd], deadlineNs int64) WssRdOut {
	ms := func() any { if (deadlineNs < 0) { return -1 }; return wssMsLeft(deadlineNs) }()
	if (ms < 0) {
		__xar_msg := alRecv() // recv-match
		if __xar_v, ok := __xar_msg.(WsReaderPumpData); ok {
			chunk := __xar_v.Chunk
			_ = chunk
			if (pump == nil) {
				_ = nil
			} else {
				send(pump, WssPumpCredit{N: 1})
			}
			return wssRdNext(wssRdAddChunk(st, chunk), isClient, maxFrameBytes, writer, pump, deadlineNs)
		}
		if _, ok := __xar_msg.(WsReaderPumpEof); ok {
			return wssRdNext(wssRdSetEof(st), isClient, maxFrameBytes, writer, pump, deadlineNs)
		}
		if _, ok := __xar_msg.(WsWriteAck); ok {
			return wssRdWait(wssRdPongAcked(st, writer), isClient, maxFrameBytes, writer, pump, deadlineNs)
		}
		panic("non-exhaustive")
	} else {
		__xar_msg := alRecvTimeout(ms) // recv-match
		if __xar_msg == nil {
			return makeWssrdout(st, nil)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(WsReaderPumpData); ok {
				chunk := __xar_v.Chunk
				_ = chunk
				if (pump == nil) {
					_ = nil
				} else {
					send(pump, WssPumpCredit{N: 1})
				}
				return wssRdNext(wssRdAddChunk(st, chunk), isClient, maxFrameBytes, writer, pump, deadlineNs)
			}
			if _, ok := __xar_m.(WsReaderPumpEof); ok {
				return wssRdNext(wssRdSetEof(st), isClient, maxFrameBytes, writer, pump, deadlineNs)
			}
			if _, ok := __xar_m.(WsWriteAck); ok {
				return wssRdWait(wssRdPongAcked(st, writer), isClient, maxFrameBytes, writer, pump, deadlineNs)
			}
			panic("non-exhaustive")
		}
	}
}

// Apply one parsed frame: answer Pings through the one-Pong window, deliver Pongs outside fragmentation,
// finish on Close, and reassemble data/continuation frames with size, fragment-count, and UTF-8 checks.
// local
// !caps: (!io !actors)
func wssRdFrame(st WssRd, fin bool, opcode int64, payload string, used int64, isClient bool, maxFrameBytes int64, writer AlPid[WsWriterCmd], pump *AlPid[WssPumpCmd], deadlineNs int64) WssRdOut {
	fragOp := wssrdFragOp(st)
	fragLen := wssrdFragLen(st)
	parts := wssrdFragParts(st)
	fcount := wssrdFragCount(st)
	buf := wssrdBuf(st)
	off1 := alWrap((wssrdOff(st) + used))
	plen := alLen(payload)
	if (opcode == 9) {
		st1 := wssRdQueuePong(wssRdWith(st, buf, off1, 2, fragOp, fragLen, parts, fcount), writer, payload)
		if alTruthy(wssDeadlineExpiredP(deadlineNs)) {
			return makeWssrdout(st1, nil)
		} else {
			return wssRdNext(st1, isClient, maxFrameBytes, writer, pump, deadlineNs)
		}
	} else if (opcode == 10) {
		st1 := wssRdWith(st, buf, off1, 2, fragOp, fragLen, parts, fcount)
		if (fragOp > 0) {
			if alTruthy(wssDeadlineExpiredP(deadlineNs)) {
				return makeWssrdout(st1, nil)
			} else {
				return wssRdNext(st1, isClient, maxFrameBytes, writer, pump, deadlineNs)
			}
		} else {
			return makeWssrdout(st1, makeWsmessage(alSym("pong"), payload, 0))
		}
	} else if (opcode == 8) {
		return wssRdCloseFrame(writer, payload)
	} else if (opcode == 0) {
		if (fragOp == 0) {
			return wssRdFail(writer, 1002, "unexpected continuation frame")
		} else if (plen > alWrap((maxFrameBytes - fragLen))) {
			return wssRdFail(writer, 1009, "fragmented message exceeds max-frame-bytes")
		} else if (fcount >= wssMaxFragments()) {
			return wssRdFail(writer, 1009, "fragmented message has too many frames")
		} else if alTruthy(fin) {
			full := bytesConcat(reverse(func() any { if (plen == 0) { return parts }; return alCons(payload, parts) }()))
			if ((fragOp == 1) && (!alTruthy(wire.wsValidUtf8P(full)))) {
				return wssRdFail(writer, 1007, "invalid UTF-8 in text message")
			} else {
				return makeWssrdout(
					wssRdWith(st, buf, off1, 2, 0, 0, nil, 0),
					makeWsmessage(
						func() any { if (fragOp == 1) { return alSym("text") }; return alSym("binary") }(),
						full,
						0,
					),
				)
			}
		} else {
			st1 := wssRdWith(
				st,
				buf,
				off1,
				2,
				fragOp,
				alWrap((fragLen + plen)),
				func() any { if (plen == 0) { return parts }; return alCons(payload, parts) }(),
				alWrap((fcount + 1)),
			)
			if alTruthy(wssDeadlineExpiredP(deadlineNs)) {
				return makeWssrdout(st1, nil)
			} else {
				return wssRdNext(st1, isClient, maxFrameBytes, writer, pump, deadlineNs)
			}
		}
	} else if (fragOp > 0) {
		return wssRdFail(writer, 1002, "data frame interleaved in fragmented message")
	} else if alTruthy(fin) {
		if ((opcode == 1) && (!alTruthy(wire.wsValidUtf8P(payload)))) {
			return wssRdFail(writer, 1007, "invalid UTF-8 in text frame")
		} else {
			return makeWssrdout(
				wssRdWith(st, buf, off1, 2, 0, 0, nil, 0),
				makeWsmessage(
					func() any { if (opcode == 1) { return alSym("text") }; return alSym("binary") }(),
					payload,
					0,
				),
			)
		}
	} else {
		st1 := wssRdWith(
			st,
			buf,
			off1,
			2,
			opcode,
			plen,
			func() any { if (plen == 0) { return nil }; return []any{payload} }(),
			1,
		)
		if alTruthy(wssDeadlineExpiredP(deadlineNs)) {
			return makeWssrdout(st1, nil)
		} else {
			return wssRdNext(st1, isClient, maxFrameBytes, writer, pump, deadlineNs)
		}
	}
}

// Produce the next complete message from buffered plaintext, pulling pump chunks until the deadline.
// Pending chunks are joined only once enough bytes for the next parse step have arrived.
// local
// !caps: (!io !actors)
func wssRdNext(st WssRd, isClient bool, maxFrameBytes int64, writer AlPid[WsWriterCmd], pump *AlPid[WssPumpCmd], deadlineNs int64) WssRdOut {
	avail := alWrap((alWrap((alLen(wssrdBuf(st)) - wssrdOff(st))) + wssrdPendLen(st)))
	if alTruthy(wssrdClosed(st)) {
		return makeWssrdout(st, nil)
	} else if ((!(wssrdPend(st) == nil)) && (avail >= wssrdNeed(st))) {
		return wssRdNext(wssRdCompact(st), isClient, maxFrameBytes, writer, pump, deadlineNs)
	} else {
		__xar_m := wssParseFrame(wssrdBuf(st), wssrdOff(st), isClient, maxFrameBytes)
		if __xar_v, ok := __xar_m.(WssParseErr); ok {
			code := __xar_v.Code
			_ = code
			detail := __xar_v.Detail
			_ = detail
			return wssRdFail(writer, code, detail)
		}
		if __xar_v, ok := __xar_m.(WssParseFrame); ok {
			fin := __xar_v.Fin
			_ = fin
			opcode := __xar_v.Opcode
			_ = opcode
			payload := __xar_v.Payload
			_ = payload
			used := __xar_v.Used
			_ = used
			return wssRdFrame(st, fin, opcode, payload, used, isClient, maxFrameBytes, writer, pump, deadlineNs)
		}
		if __xar_v, ok := __xar_m.(WssParseNeed); ok {
			k := __xar_v.Need
			_ = k
			st1 := wssRdWith(
				st,
				wssrdBuf(st),
				wssrdOff(st),
				k,
				wssrdFragOp(st),
				wssrdFragLen(st),
				wssrdFragParts(st),
				wssrdFragCount(st),
			)
			if ((!(wssrdPend(st) == nil)) && (avail >= k)) {
				return wssRdNext(wssRdCompact(st1), isClient, maxFrameBytes, writer, pump, deadlineNs)
			} else if alTruthy(wssrdEof(st)) {
				return makeWssrdout(wssRdClosed(st), nil)
			} else {
				return wssRdWait(st1, isClient, maxFrameBytes, writer, pump, deadlineNs)
			}
		}
		panic("non-exhaustive")
	}
}

// After the peer's Close was requested, keep reading (discarding in-flight data and Pongs) until the
// peer's Close, a protocol error, EOF, or the shared deadline.
// local
// !caps: (!io !actors)
func wssRdDrain(st WssRd, isClient bool, maxFrameBytes int64, writer AlPid[WsWriterCmd], pump *AlPid[WssPumpCmd], deadlineNs int64) *WsMessage {
	out := wssRdNext(st, isClient, maxFrameBytes, writer, pump, deadlineNs)
	msg := wssrdoutMsg(out)
	st1 := wssrdoutSt(out)
	if ((msg == nil) || alTruthy(wssrdClosed(st1))) {
		return msg
	} else if (alEq(wsmessageKind(msg), alSym("close")) || alEq(wsmessageKind(msg), alSym("error"))) {
		return msg
	} else {
		return wssRdDrain(st1, isClient, maxFrameBytes, writer, pump, deadlineNs)
	}
}

// Collect returned credits without blocking, then block for credit while the window is full; a dead
// reader never returns credit, but its link then kills the pump.
// local
// !caps: !actors
func wssPumpCredits(inflight int64) int64 {
	if (inflight >= wssPumpWindow()) {
		__xar_msg := alRecv() // recv-match
		if __xar_v, ok := __xar_msg.(WssPumpCredit); ok {
			n := __xar_v.N
			_ = n
			return wssPumpCredits(alWrap((inflight - n)))
		}
		panic("non-exhaustive")
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return inflight
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(WssPumpCredit); ok {
				n := __xar_v.N
				_ = n
				return wssPumpCredits(alWrap((inflight - n)))
			}
			panic("non-exhaustive")
		}
	}
}

// Forward plaintext to the reader; signal authenticated KeyUpdate requests even without following data.
// local
// !caps: (!io !actors)
func wssPumpLoop(conn tls.Tlsconnection, reader AlPid[WsReaderCmd], writer AlPid[WsWriterCmd], inflight int64) AlSym {
	credit := wssPumpCredits(inflight)
	rd := tls.acrTlsReadDuplex(
		conn,
		-1,
		func() any {
			send(writer, WsWriteKeyUpdate{})
			return true
		},
	)
	if (rd == nil) {
		send(reader, WsReaderPumpEof{})
		return alSym("tls-error")
	} else if (!stringp(alTail(rd))) {
		send(reader, WsReaderPumpEof{})
		return alSym("close-notify")
	} else {
		c1 := alHead(rd)
		chunk := alTail(rd)
		if (alLen(chunk) == 0) {
			return wssPumpLoop(c1, reader, writer, credit)
		} else {
			send(reader, WsReaderPumpData{Chunk: chunk})
			return wssPumpLoop(c1, reader, writer, alWrap((credit + 1)))
		}
	}
}

// Prioritize already authenticated KeyUpdate requests over a queued application frame.
// local
// !caps: (!io !actors)
func wssWriteReady(c *tls.Tlsconnection) *tls.Tlsconnection {
	if (c == nil) {
		return nil
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return c
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if _, ok := __xar_m.(WsWriteKeyUpdate); ok {
				return wssWriteReady(tls.acrTlsKeyUpdate(c, nil))
			}
			panic("non-exhaustive")
		}
	}
}

// Dedicated WSS writer actor serializing outgoing frames through TLS (never reuses AEAD nonces). It
// also answers a KeyUpdate the peer requested and sends close_notify with its latest state.
// local
// !caps: (!io !fs-ro !actors)
func wssWriterLoop(conn *tls.Tlsconnection, isClient bool, closeSent bool, connClosed bool, owner *AlPid[WsConnReply]) AlSym {
	wself := self()
	__xar_msg := alRecv() // recv-match
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		reason := alHead(alTail(alTail(__xar_msg)))
		_ = reason
		if ((!(owner == nil)) && alEqual(p, owner)) {
			if (alEq(reason, alSym("normal")) && (!alTruthy(connClosed)) && (!(conn == nil))) {
				tls.acrTlsClose(conn)
			}
			return alSym("owner-down")
		}
	}
	if __xar_v, ok := __xar_msg.(WsWriteFrame); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		opcode := __xar_v.Opcode
		_ = opcode
		fin := __xar_v.Fin
		_ = fin
		payload := __xar_v.Payload
		_ = payload
		if (alTruthy(closeSent) || alTruthy(connClosed) || (conn == nil)) {
			send(replyTo, WsWriteAck{From: wself, Ok: nil, AlreadyClosed: true})
			return wssWriterLoop(conn, isClient, closeSent, connClosed, owner)
		} else {
			mask4 := func() any { if alTruthy(isClient) { return acrWsRandBytes(4) }; return "" }()
			wire_2 := wire.encodeWsFrame(opcode, fin, isClient, mask4, payload)
			ready := wssWriteReady(conn)
			c1 := func() any { if (ready == nil) { return nil }; return wssTlsWriteAll(ready, wire_2) }()
			ok := (!(c1 == nil))
			send(replyTo, WsWriteAck{From: wself, Ok: ok, AlreadyClosed: nil})
			return wssWriterLoop(
				func() any { if alTruthy(ok) { return c1 }; return conn }(),
				isClient,
				closeSent,
				(!alTruthy(ok)),
				owner,
			)
		}
	}
	if _, ok := __xar_msg.(WsWriteKeyUpdate); ok {
		if (alTruthy(connClosed) || (conn == nil)) {
			return wssWriterLoop(conn, isClient, closeSent, connClosed, owner)
		} else {
			c1 := tls.acrTlsKeyUpdate(conn, nil)
			return wssWriterLoop(
				func() any { if (c1 == nil) { return conn }; return c1 }(),
				isClient,
				closeSent,
				(c1 == nil),
				owner,
			)
		}
	}
	if __xar_v, ok := __xar_msg.(WsWriteClose); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		code := __xar_v.Code
		_ = code
		reason := __xar_v.Reason
		_ = reason
		shutdownFd := __xar_v.ShutdownFd
		_ = shutdownFd
		already := closeSent
		c1 := func() any {
			if (alTruthy(closeSent) || alTruthy(connClosed) || (conn == nil)) {
				return conn
			} else {
				payload := wire.encodeClosePayload(code, reason)
				mask4 := func() any { if alTruthy(isClient) { return acrWsRandBytes(4) }; return "" }()
				wire_2 := wire.encodeWsFrame(8, true, isClient, mask4, payload)
				ready := wssWriteReady(conn)
				if (ready == nil) {
					return nil
				} else {
					return wssTlsWriteAll(ready, wire_2)
				}
			}
		}()
		ok := alOr(
			closeSent,
			func() any {
				return alOr(connClosed, func() any { return ((conn == nil) || (!(c1 == nil))) })
			},
		)
		writeFailed := ((!alTruthy(closeSent)) && (!alTruthy(connClosed)) && (!(conn == nil)) && (c1 == nil))
		alreadyClosed := alOr(connClosed, func() any { return writeFailed })
		_cl := func() any { if (alTruthy(shutdownFd) && (!alTruthy(alreadyClosed)) && (!(c1 == nil))) { return tls.acrTlsClose(c1) }; return nil }()
		nextClosed := alOr(alreadyClosed, func() any { return shutdownFd })
		send(replyTo, WsWriteAck{From: wself, Ok: ok, AlreadyClosed: already})
		return wssWriterLoop(
			func() any { if (c1 == nil) { return conn }; return c1 }(),
			isClient,
			true,
			nextClosed,
			owner,
		)
	}
	if __xar_v, ok := __xar_msg.(WsWriterStop); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		if ((!alTruthy(connClosed)) && (!(conn == nil))) {
			tls.acrTlsClose(conn)
		}
		send(replyTo, WsWriteAck{From: wself, Ok: true, AlreadyClosed: true})
		return alSym("stopped")
	}
	return wssWriterLoop(conn, isClient, closeSent, connClosed, owner)
}

// Unlink (so its death cannot propagate back to the reader), kill the pump if still running, and wait
// briefly for its 'down so it is gone before the writer closes the socket.
// local
// !caps: !actors
func wssStopPump(pump *AlPid[WssPumpCmd]) bool {
	if (pump == nil) {
		return true
	} else {
		sup.unlink(pump)
		monitor(pump)
		sup.exitActor(pump, alSym("kill"))
		__xar_msg := alRecvTimeout(1000) // recv-match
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
				if alEqual(p, pump) {
					return true
				}
			}
			panic("non-exhaustive")
		}
	}
}

// React to the reader reaching a terminal state: stop the pump, and on a client (which has no owning
// connection actor) ask the writer to close the transport so a dropped handle leaks nothing.
// local
// !caps: !actors
func wssRdTerminal(isClient bool, writer AlPid[WsWriterCmd], pump *AlPid[WssPumpCmd], owner *AlPid[WsConnReply]) bool {
	wssStopPump(pump)
	if (alTruthy(isClient) && (owner == nil)) {
		return wssPostClose(writer, 0, "", true)
	} else {
		panic("non-exhaustive")
	}
}

// Dedicated WSS reader actor: owns buffered plaintext and reassembly state, answers each request by its
// deadline, and leaves pump chunks in its mailbox between requests (preserving TLS backpressure).
// local
// !caps: (!io !actors)
func wssReaderLoop(st WssRd, isClient bool, maxFrameBytes int64, writer AlPid[WsWriterCmd], pump *AlPid[WssPumpCmd], owner *AlPid[WsConnReply]) AlSym {
	rself := self()
	__xar_msg := alRecv() // recv-match
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		if ((!(owner == nil)) && alEqual(p, owner)) {
			wssStopPump(pump)
			return alSym("owner-down")
		}
	}
	if __xar_v, ok := __xar_msg.(WsReadMsg); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		timeoutMs := __xar_v.TimeoutMs
		_ = timeoutMs
		out := wssRdNext(st, isClient, maxFrameBytes, writer, pump, wssDeadline(timeoutMs))
		st1 := wssrdoutSt(out)
		nowClosed := alAnd(wssrdClosed(st1), func() any { return (!alTruthy(wssrdClosed(st))) })
		if alTruthy(nowClosed) {
			wssRdTerminal(isClient, writer, pump, owner)
		}
		send(replyTo, WsReadAns{From: rself, Msg: wssrdoutMsg(out)})
		return wssReaderLoop(
			st1,
			isClient,
			maxFrameBytes,
			writer,
			func() any { if alTruthy(wssrdClosed(st1)) { return nil }; return pump }(),
			owner,
		)
	}
	if __xar_v, ok := __xar_msg.(WsReaderDrainClose); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		timeoutMs := __xar_v.TimeoutMs
		_ = timeoutMs
		msg := func() any { if alTruthy(wssrdClosed(st)) { return nil }; return wssRdDrain(st, isClient, maxFrameBytes, writer, pump, wssDeadline(timeoutMs)) }()
		wssStopPump(pump)
		send(replyTo, WsReadAns{From: rself, Msg: msg})
		return alSym("stopped")
	}
	if __xar_v, ok := __xar_msg.(WsReaderStop); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		wssStopPump(pump)
		send(replyTo, WsReadAns{From: rself, Msg: nil})
		return alSym("stopped")
	}
	if _, ok := __xar_msg.(WsWriteAck); ok {
		return wssReaderLoop(wssRdPongAcked(st, writer), isClient, maxFrameBytes, writer, pump, owner)
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		return wssReaderLoop(st, isClient, maxFrameBytes, writer, pump, owner)
	}
	panic("non-exhaustive")
}

// Give the writer only the sending capability and the linked pump only the receiving capability.
// local
// !caps: (!io !fs-ro !actors)
func wssStartOwned(tx tls.Tlsconnection, rx tls.Tlsconnection, isClient bool, opts WsOpts, leftover string, path string, headers map[string]string, owner *AlPid[WsConnReply]) WsConn {
	maxFb := wsoptsMaxFrameBytes(opts)
	rdTmo := wsoptsReadTimeoutMs(opts)
	fd := wssTlsFd(tx)
	var writer AlPid[WsWriterCmd] = spawn(
		func() any {
			if (!(owner == nil)) {
				monitor(owner)
			}
			return wssWriterLoop(tx, isClient, nil, nil, owner)
		},
		nil,
	)
	var reader AlPid[WsReaderCmd] = spawn(
		func() any {
			if (!(owner == nil)) {
				monitor(owner)
			}
			var rself AlPid[WsReaderCmd] = self()
			var pump AlPid[WssPumpCmd] = spawn(
				func() any {
					__xar_msg := alRecv() // recv-match
					if __xar_v, ok := __xar_msg.(WssPumpCredit); ok {
						n := __xar_v.N
						_ = n
						return wssPumpLoop(rx, rself, writer, n)
					}
					return nil
				},
				nil,
			)
			_lp := sup.link(pump)
			_sp := send(pump, WssPumpCredit{N: 0})
			return wssReaderLoop(wssRdInit(leftover), isClient, maxFb, writer, pump, owner)
		},
		nil,
	)
	return makeWsconn(fd, isClient, maxFb, rdTmo, writer, reader, path, headers)
}

// Consume the upgraded TLS state before starting either actor, never by copying the original handle.
// local
// !caps: (!io !fs-ro !actors)
func wssMakeConn(conn tls.Tlsconnection, isClient bool, opts WsOpts, leftover string, path string, headers map[string]string, owner *AlPid[WsConnReply]) *WsConn {
	owned := tls.acrTlsHandoffDuplex(conn)
	if (owned == nil) {
		return nil
	} else {
		return wssStartOwned(alHead(owned), alTail(owned), isClient, opts, leftover, path, headers, owner)
	}
}

// Send an HTTP rejection over TLS, then close with the state returned by that write (never an older
// one, so close_notify cannot reuse the response's AEAD nonce); a nil write already closed the socket.
// local
// !caps: !io
func wssReject(conn tls.Tlsconnection, wire string) bool {
	c1 := wssTlsWriteAll(conn, wire)
	if (c1 == nil) {
		return nil
	} else {
		return tls.acrTlsClose(c1)
	}
}

// Perform HTTP/1.1 WebSocket Upgrade over an accepted TLS 1.3 connection. On any failure the TLS
// connection is closed here with its latest state and nil returned; the caller must not close it again.
// local
// !caps: (!io !fs-ro !actors)
func wssUpgradeImpl(tlsConn tls.Tlsconnection, opts WsOpts, owner *AlPid[WsConnReply]) *WsConn {
	rdTmo := wsoptsReadTimeoutMs(opts)
	__xar_m := wssTlsReadHttpHdr(
		tlsConn,
		"",
		16384,
		wssDeadline(func() any { if (rdTmo > 0) { return rdTmo }; return 15000 }()),
		0,
		32,
	)
	if __xar_v, ok := __xar_m.(WssTlsHdrErr); ok {
		c1 := __xar_v.Tconn
		_ = c1
		tls.acrTlsClose(c1)
		return nil
	}
	if __xar_v, ok := __xar_m.(WssTlsHdrOk); ok {
		c1 := __xar_v.Tconn
		_ = c1
		block := __xar_v.Block
		_ = block
		rest := __xar_v.Rest
		_ = rest
		return wsWithReqHead(
			block,
			path,
			hdrs,
			wsUpgradeDispatch(
				path,
				hdrs,
				wssReject(c1, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"),
				wssReject(
					c1,
					alCat("HTTP/1.1 426 Upgrade Required\r\nSec-WebSocket-Version: 13\r\n", "Content-Length: 0\r\nConnection: close\r\n\r\n"),
				),
				wssReject(c1, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"),
				func() any {
					accept := acrWsAcceptKey(alGet(hdrs, "sec-websocket-key"))
					resp := ws101Wire(accept)
					c2 := wssTlsWriteAll(c1, resp)
					if (c2 == nil) {
						return nil
					} else {
						return wssMakeConn(c2, nil, opts, rest, path, hdrs, owner)
					}
				}(),
			),
		)
	}
	panic("non-exhaustive")
}

// Complete client-side HTTP/1.1 WebSocket Upgrade over an established TLS 1.3 connection, closing the
// TLS connection with its latest state on any failure.
// local
// !caps: (!io !fs-ro !actors)
func wssClientUpgrade(tlsConn tls.Tlsconnection, host string, port int64, reqPath string, opts WsOpts) *WsConn {
	rdTmo := wsoptsReadTimeoutMs(opts)
	nonce16 := acrWsRandBytes(16)
	wsKey := acrWsBase64Encode(nonce16)
	expectedAccept := acrWsAcceptKey(wsKey)
	req := wsClientReqWire(reqPath, host, port, wsKey)
	c1 := wssTlsWriteAll(tlsConn, req)
	if (c1 == nil) {
		return nil
	} else {
		__xar_m := wssTlsReadHttpHdr(
			c1,
			"",
			16384,
			wssDeadline(func() any { if (rdTmo > 0) { return rdTmo }; return 15000 }()),
			0,
			32,
		)
		if __xar_v, ok := __xar_m.(WssTlsHdrErr); ok {
			c2 := __xar_v.Tconn
			_ = c2
			tls.acrTlsClose(c2)
			return nil
		}
		if __xar_v, ok := __xar_m.(WssTlsHdrOk); ok {
			c2 := __xar_v.Tconn
			_ = c2
			block := __xar_v.Block
			_ = block
			rest := __xar_v.Rest
			_ = rest
			return wsWithRespHead(
				block,
				hdrs,
				func() any {
					if alTruthy(wsClientRespOkP(hdrs, expectedAccept)) {
						return wssMakeConn(c2, true, opts, rest, reqPath, hdrs, nil)
					} else {
						tls.acrTlsClose(c2)
						return nil
					}
				}(),
			)
		}
		panic("non-exhaustive")
	}
}

// Connect as a WSS client with Ed25519 public key pinning.
// !caps: (!io !fs-ro !actors)
func acrWssConnectPinned(host string, port int64, path string, expectedPub string, opts WsOpts) *WsConn {
	reqPath := func() any { if (alLen(path) > 0) { return path }; return "/" }()
	rdTmo := wsoptsReadTimeoutMs(opts)
	if (!(alTruthy(wire.wireAtomP(host)) && alTruthy(wire.wireAtomP(reqPath)))) {
		return nil
	} else {
		tlsConn := tls.acrTlsConnectPinned(host, port, expectedPub, rdTmo)
		if (tlsConn == nil) {
			return nil
		} else {
			return wssClientUpgrade(tlsConn, host, port, reqPath, opts)
		}
	}
}

// Connect as a WSS client with CA-based certificate validation.
// !caps: (!io !fs-ro !actors)
func acrWssConnectCa(host string, port int64, sni string, path string, caPemOrPath string, opts WsOpts) *WsConn {
	reqPath := func() any { if (alLen(path) > 0) { return path }; return "/" }()
	if (!(alTruthy(wire.wireAtomP(host)) && alTruthy(wire.wireAtomP(reqPath)))) {
		return nil
	} else {
		tlsConn := tls.acrTlsConnectCa(host, port, sni, caPemOrPath)
		if (tlsConn == nil) {
			return nil
		} else {
			return wssClientUpgrade(tlsConn, host, port, reqPath, opts)
		}
	}
}

// Per-connection WSS green actor: runs the TLS handshake on the raw socket the reaper already tracks
// (so a stalled client blocks only itself and is closed on stop), then upgrades and runs the handler.
// local
// !caps: (!io !fs-ro !actors !e)
func wssConnActor[R any](cfd int64, certDer string, privSeed string, handler func(WsConn) R, opts WsOpts, reaper AlPid[WsReaperMsg]) AlSym {
	rdTmo := wsoptsReadTimeoutMs(opts)
	tlsConn := tls.acrTlsAcceptFd(
		cfd,
		certDer,
		privSeed,
		func() any { if (rdTmo > 0) { return rdTmo }; return 15000 }(),
	)
	if (tlsConn == nil) {
		send(reaper, WsReaperClosed{Cpid: self()})
		return alSym("bad-handshake")
	} else {
		wsConn := wssUpgradeImpl(tlsConn, opts, self())
		if (wsConn == nil) {
			send(reaper, WsReaperClosed{Cpid: self()})
			return alSym("bad-upgrade")
		} else {
			send(
				reaper,
				WsReaperTrack{Cpid: self(), Writer: wsconnWriter(wsConn), Reader: wsconnReader(wsConn)},
			)
			handler(wsConn)
			acrWsClose(wsConn, 1000, "")
			send(reaper, WsReaperClosed{Cpid: self()})
			return alSym("ok")
		}
	}
}

// WSS reaper: takes ownership of each accepted socket before its handshake, spawns its connection
// actor, and closes sockets / kills helpers of crashed or (on stop) still-running connections.
// local
// !caps: (!io !fs-ro !actors !e)
func wssReaperLoop[R any](certDer string, privSeed string, handler func(WsConn) R, opts WsOpts, reaperSelf AlPid[WsReaperMsg], active map[AlPid[WsConnReply]]WsConnTrack) AlSym {
	__xar_msg := alRecv() // recv-match
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		cpid := alHead(alTail(__xar_msg))
		_ = cpid
		reason := alHead(alTail(alTail(__xar_msg)))
		_ = reason
		if (alTruthy(pidp(cpid)) && alHas(active, cpid)) {
			if (!(alEq(reason, alSym("normal")))) {
				wsReaperCleanup(active[cpid])
			}
			return wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, alDel(active, cpid))
		} else {
			return wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, active)
		}
	}
	if __xar_v, ok := __xar_msg.(WsReaperAccept); ok {
		cfd := __xar_v.Cfd
		_ = cfd
		cpid := spawn(
			func() any {
				return wssConnActor(cfd, certDer, privSeed, handler, opts, reaperSelf)
			},
			nil,
		)
		monitor(cpid)
		return wssReaperLoop(
			certDer,
			privSeed,
			handler,
			opts,
			reaperSelf,
			alPut(active, cpid, makeWsconntrack(cfd, nil, nil)),
		)
	}
	if __xar_v, ok := __xar_msg.(WsReaperTrack); ok {
		cpid := __xar_v.Cpid
		_ = cpid
		writer := __xar_v.Writer
		_ = writer
		reader := __xar_v.Reader
		_ = reader
		if alHas(active, cpid) {
			tr := active[cpid]
			return wssReaperLoop(
				certDer,
				privSeed,
				handler,
				opts,
				reaperSelf,
				alPut(active, cpid, makeWsconntrack(wsconntrackCfd(tr), writer, reader)),
			)
		} else {
			return wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, active)
		}
	}
	if __xar_v, ok := __xar_msg.(WsReaperClosed); ok {
		cpid := __xar_v.Cpid
		_ = cpid
		return wssReaperLoop(
			certDer,
			privSeed,
			handler,
			opts,
			reaperSelf,
			func() any { if alHas(active, cpid) { return alDel(active, cpid) }; return active }(),
		)
	}
	if __xar_v, ok := __xar_msg.(WsReaperStop); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		{
			pending := wsReaperKillAll(
				active,
				mapKeys(active),
				makeWspendingdowns(map[any]any{}, map[any]any{}, map[any]any{}),
			)
			wsReaperAwaitDowns(pending, (sysTimeNs() + 2000000000))
		}
		send(replyTo, WsReaperStopped{From: reaperSelf})
		return alSym("stopped")
	}
	return wssReaperLoop(certDer, privSeed, handler, opts, reaperSelf, active)
}

// Start a supervised green-actor WSS server on port (0 = ephemeral) with custom WsOpts. The accept loop
// only accepts raw TCP (polling every accept-poll-ms); each TLS handshake runs in its own actor, bounded
// by read-timeout-ms (15 s when <= 0). TLS record writes use acr_tls's fixed per-record write timeout.
// !caps: (!io !fs-ro !actors !e)
func acrWssServeOpts[R any](port int64, certDer string, privSeed string, handler func(WsConn) R, opts WsOpts) *WsServer {
	return wsServeListener(
		port,
		opts,
		alSym("wss-listener"),
		spawn(
			func() any {
				return wssReaperLoop(certDer, privSeed, handler, opts, self(), map[any]any{})
			},
			nil,
		),
	)
}

// Start a supervised green-actor WSS server on port (0 = ephemeral) with default WsOpts.
// !caps: (!io !fs-ro !actors !e)
func acrWssServe[R any](port int64, certDer string, privSeed string, handler func(WsConn) R) *WsServer {
	return acrWssServeOpts(port, certDer, privSeed, handler, acrWsDefaultOpts())
}

