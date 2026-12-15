// [Alien pure view (go) | 111 fns, 7 structs | 90 effectful]
// effects: spawn=6
package acr_http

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
func alApply(fn any, args any) any { _ = args; return fn }
func alAssert(ok bool, kind string) { if !ok { panic(kind + " contract failed") } }
func alRecv() any { return nil }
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

// module acr_http

// export: httpreq, httpsendfilereq, httpresp, httpstreamhandle, httpstreamdone, httphandlerout, httpserverhandle, httpstartopts, httpclientresp, tlsgatecmd, acr-http-start, acr-http-listen, acr-http-serve, acr-http-serve-multi, acr-http-stop, acr-http-port, acr-http-response, acr-http-json, acr-http-text, acr-http-stream-start, acr-http-stream-chunk, acr-http-stream-end, acr-http-send-file, acr-http-router, acr-http-router-typed, acr-http-route, acr-http-route-prefix, route, acr-http-request, acr-http-get, acr-http-post, acr-http-pool-start, acr-http-pool-request, acr-http-pool-stats, acr-http-pool-stop, httppoolcmd, httpssession, acr-https-serve, acr-https-serve-opts, acr-https-serve-routes, acr-https-serve-routes-opts, acr-https-fetch-pinned, acr-https-connect-pinned, acr-https-session-request, acr-https-session-close

// import acr_net as net

// import acr_supervisor as sup

// import acr_tls as tls

// import acr_http_parse

// import acr_http_client as hc

// Commands to a connection's TLS stream gate, the only encrypter of streamed HTTPS records: Claim hands over the
// request's TLSConnection and head for one epoch, Write sends a chunk (or the terminator) of stream sid, Close
// ends the epoch. Claim and Close come only from the connection actor; each command gets one keyed reply.
type TlsGateCmd interface {
	isTlsGateCmd()
}

type TlsGateClaim struct {
	ReplyTo AlPid[TlsGateAns]
	Epoch int64
	Nonce int64
	Conn tls.Tlsconnection
	Wire string
	Ka bool
}

func (TlsGateClaim) isTlsGateCmd() {}

type TlsGateWrite struct {
	ReplyTo AlPid[TlsGateAns]
	Sid int64
	Nonce int64
	Wire string
	Finish bool
}

func (TlsGateWrite) isTlsGateCmd() {}

type TlsGateClose struct {
	ReplyTo AlPid[TlsGateAns]
	Epoch int64
	Nonce int64
}

func (TlsGateClose) isTlsGateCmd() {}

// Gate replies: 'ok or 'fail for Claim and Write; for Close 'free (no stream, the connection's own state is
// current), 'done (finished: continue with conn) or 'abort (close without another record).
type TlsGateAns interface {
	isTlsGateAns()
}

type TlsGateReply struct {
	From AlPid[TlsGateCmd]
	Key int64
	Nonce int64
	Outcome AlSym
	Conn *tls.Tlsconnection
	Ka bool
}

func (TlsGateReply) isTlsGateAns() {}

// A waited gate reply #(outcome conn ka); outcome is also 'gone (the gate is dead) or 'timeout.
type GateRes = []any

// Mailbox protocol of a per-connection HTTP/HTTPS actor as the reaper sees it: the reaper only monitors and
// kills it, so it never sends a module message through this handle. The marker names that empty protocol and
// closes the reaper alias chain; no value of it is built or sent.
type HttpConnMsg interface {
	isHttpConnMsg()
}

type HttpConnUnmodelled struct{}

func (HttpConnUnmodelled) isHttpConnMsg() {}

// Messages accepted by the HTTPS reaper: (list 'accept-fd client-fd), (list 'closed conn-pid), (list 'drained
// acceptor), (list 'drain n reply-to) and (list 'stop reply-to). The accept loop hands over a raw accepted
// socket; its TLS handshake runs inside the per-connection actor the reaper spawns.
type HttpsReaperMsg = []any /* AlSym | int64 | AlPid[HttpConnMsg] | AlPid[sup.Supnotice] | sup.Suppid */

// Messages accepted by the plain-HTTP connection reaper: a bare accepted client fd, or one of the
// list commands (list 'accept fd), (list 'closed conn-pid), (list 'drained acceptor), (list 'drain n reply-to)
// and (list 'stop reply-to). Typed senders build those commands with cons so the wire list keeps one
// closed-union element type.
type HttpReaperMsg = any /* int64 | []any */

// The manager transfers idle sockets; callers perform all connect/write/read operations.
type HttpPoolCmd interface {
	isHttpPoolCmd()
}

type HttpPoolCheckout struct {
	ReplyTo AlPid[HttpPoolReply]
	Nonce int64
	Key string
	Deadline int64
}

func (HttpPoolCheckout) isHttpPoolCmd() {}

type HttpPoolClaim struct {
	ReplyTo AlPid[HttpPoolReply]
	ClaimNonce int64
}

func (HttpPoolClaim) isHttpPoolCmd() {}

type HttpPoolRelease struct {
	ReplyTo AlPid[HttpPoolReply]
	ClaimNonce int64
}

func (HttpPoolRelease) isHttpPoolCmd() {}

type HttpPoolCheckin struct {
	ReplyTo AlPid[HttpPoolReply]
	Nonce int64
	Key string
	Fd *int64
	Hit bool
	Miss bool
}

func (HttpPoolCheckin) isHttpPoolCmd() {}

type HttpPoolStats struct {
	ReplyTo AlPid[HttpPoolReply]
	Nonce int64
}

func (HttpPoolStats) isHttpPoolCmd() {}

type HttpPoolStop struct {
	ReplyTo AlPid[HttpPoolReply]
	Nonce int64
}

func (HttpPoolStop) isHttpPoolCmd() {}

// Re-export parsed client response record from acr_http_client.
type HttpClientResp = hc.Httpclientresp

// HTTP/1.1 request record passed to server handlers (HTTPS adds optional :tls-conn and gate bindings).
type HttpReq = map[any]any /* record {:body string; :fd int64; :headers Httpheaders; :keep-alive bool; :method string; :path string; :query string; :tls-conn?: tls.Tlsconnection; :tls-epoch?: int64; :tls-gate?: AlPid[TlsGateCmd]; :tls-owner?: AlPid[TlsGateAns]; :version string; :write-timeout-ms int64} */

// Minimal request record accepted by acr-http-stream-start (satisfied by HttpReq, extended maps, and bare map).
type HttpStreamReq = map[any]any /* record {:fd int64; :keep-alive bool; :method string; :tls-conn?: tls.Tlsconnection; :tls-epoch?: int64; :tls-gate?: AlPid[TlsGateCmd]; :tls-owner?: AlPid[TlsGateAns]; :version string; :write-timeout-ms int64} open */

// Minimal request record accepted by acr-http-send-file (satisfied by HttpReq and lightweight test maps).
type HttpSendFileReq = map[any]any /* record {:fd?: int64; :keep-alive?: bool; :method string; :tls-conn?: tls.Tlsconnection; :write-timeout-ms?: int64} open */

// Buffered HTTP/1.1 response record built by acr-http-response / acr-http-json / acr-http-text.
type HttpResp = map[any]any /* record {:body string; :headers Httprespheaders; :status int64} */

// Active chunked/SSE stream handle returned by acr-http-stream-start.
type HttpStreamHandle = map[any]any /* record {:fd int64; :keep-alive bool; :no-body bool; :ok bool; :raw bool; :timeout-ms int64; :tls-fd?: int64; :tls-gate?: AlPid[TlsGateCmd]; :tls-sid?: int64; :tls-starter?: AlPid[TlsGateAns]} */

// Stream completion marker returned by acr-http-stream-end and zero-copy acr-http-send-file.
type HttpStreamDone = map[any]any /* record {:keep-alive bool; :ok bool; :streamed bool} */

// Handler return union: either a buffered HttpResp or an HttpStreamDone completion marker.
type HttpHandlerOut = any /* HttpResp | HttpStreamDone */

// Running HTTP/HTTPS server handle returned by acr-http-start and acr-https-serve*.
type HttpServerHandle = map[any]any /* record {:acceptors?: int64; :lfd int64; :listeners?: []int64; :port int64; :reaper any; :sup AlPid[sup.Supctl]} */

// Optional server startup configuration record accepted by acr-http-start and acr-https-serve-opts.
type HttpStartOpts = map[any]any /* record {:accept-poll-ms?: int64; :acceptors?: int64; :handshake-timeout-ms?: int64; :max-body-bytes?: int64; :max-header-bytes?: int64; :max-keep-alive-requests?: int64; :read-timeout-ms?: int64; :reuseport?: bool; :tls-session-tickets?: bool; :write-timeout-ms?: int64} open */

// Replies are correlated with the pool PID so independent pools can share a caller mailbox.
type HttpPoolReply interface {
	isHttpPoolReply()
}

type HttpPoolSocket struct {
	From AlPid[HttpPoolCmd]
	Nonce int64
	ClaimNonce int64
	Fd *int64
}

func (HttpPoolSocket) isHttpPoolReply() {}

type HttpPoolReturned struct {
	From AlPid[HttpPoolCmd]
	Nonce int64
}

func (HttpPoolReturned) isHttpPoolReply() {}

type HttpPoolCounts struct {
	From AlPid[HttpPoolCmd]
	Nonce int64
	Counts map[AlSym]int64
}

func (HttpPoolCounts) isHttpPoolReply() {}

type HttpPoolStopped struct {
	From AlPid[HttpPoolCmd]
	Nonce int64
}

func (HttpPoolStopped) isHttpPoolReply() {}

// Persistent keep-alive pinned HTTPS client session (thread latest returned value per request).
type HttpsSession struct {
	Conn tls.Tlsconnection
	Host string
	Port int64
	Buf string
}

func makeHttpssession(conn tls.Tlsconnection, host string, port int64, buf string) HttpsSession {
	return HttpsSession{Conn: conn, Host: host, Port: port, Buf: buf}
}

// Extract the underlying raw TCP file descriptor from an opaque TLSConnection without touching acr_tls.
// The pattern lists every TLSConnection field (fd first, then keys, sequences, traffic secrets, KeyUpdate flag).
// local
func tlsConnFd(conn tls.Tlsconnection) int64 {
	_ = conn
	if false {
		return fd
	}
	panic("non-exhaustive")
}

// Builds an HTTP response record with :status, :headers, and :body fields.
func acrHttpResponse(status int64, headers *Httprespheaders, body string) HttpResp {
	return map[any]any{
		alSym(":status"): status,
		alSym(":headers"): func() any { if (headers == nil) { return map[any]any{} }; return headers }(),
		alSym(":body"): func() any { if stringp(body) { return body }; return "" }(),
	}
}

// Builds a JSON HTTP response with Content-Type: application/json; charset=utf-8.
func acrHttpJson(status int64, body string) HttpResp {
	return acrHttpResponse(status, map[any]any{"content-type": "application/json; charset=utf-8"}, body)
}

// Builds a plain-text HTTP response with Content-Type: text/plain; charset=utf-8.
func acrHttpText(status int64, body string) HttpResp {
	return acrHttpResponse(status, map[any]any{"content-type": "text/plain; charset=utf-8"}, body)
}

// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_tcp_read) fd max-bytes timeout-ms).
// local
// !caps: !io
func __acr_rt_tcp_read(fd int64, maxBytes int64, timeoutMs int64) *string {
	_t := sysTimeNs()
	if ((_t == 0) || (fd < 0) || (maxBytes < 0) || (timeoutMs < -1)) {
		return nil
	} else {
		return ""
	}
}

// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_tcp_write) fd data timeout-ms).
// local
// !caps: !io
func __acr_rt_tcp_write(fd int64, data string, timeoutMs int64) *int64 {
	_t := sysTimeNs()
	if ((_t == 0) || (fd < 0) || (!stringp(data)) || (timeoutMs < -1)) {
		return nil
	} else {
		return 0
	}
}

// Writes an already framed response, checking that no partial write is reported as success.
// local
// !caps: !io
func writeHttpWire(fd int64, wire string, timeoutMs int64) bool {
	__xar_t18_tmp697 := __acr_rt_tcp_write(fd, wire, timeoutMs)
	if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
		return nil
	} else {
		nw := __xar_t18_tmp697
		return (nw == alLen(wire))
	}
}

// Serializes and writes a complete non-chunked HTTP/1.1 response from pre-extracted fields.
// local
// !caps: !io
func writeHttpResponseParts(fd int64, status int64, hdrs Httprespheaders, body string, keepAlive bool, timeoutMs int64, headP bool) bool {
	return writeHttpWire(fd, formatHttpResponseParts(status, hdrs, body, keepAlive, headP), timeoutMs)
}

// Serializes and writes a complete non-chunked HTTP/1.1 response to fd in a single write.
// local
// !caps: !io
func writeHttpResponse(fd int64, resp HttpResp, keepAlive bool, timeoutMs int64, headP bool) bool {
	__xar_t18_tmp697 := resp
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":status")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":headers")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":body"))) {
		status := alNarrow[int64](func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":status")))
		hdrs := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":headers"))
		body := func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":body")))
		return writeHttpResponseParts(fd, status, hdrs, body, keepAlive, timeoutMs, headP)
	} else {
		panic("Match failure")
	}
}

// Serializes and writes a complete non-chunked HTTP/1.1 response over TLS 1.3 from pre-extracted fields.
// local
// !caps: !io
func tlsWriteHttpResponseParts(conn tls.Tlsconnection, status int64, hdrs Httprespheaders, body string, keepAlive bool, headP bool) *tls.Tlsconnection {
	wire := formatHttpResponseParts(status, hdrs, body, keepAlive, headP)
	return tls.acrTlsWrite(conn, wire)
}

// Serializes and writes a complete non-chunked HTTP/1.1 response over TLS 1.3, returning updated TLSConnection or nil.
// local
// !caps: !io
func tlsWriteHttpResponse(conn tls.Tlsconnection, resp HttpResp, keepAlive bool, headP bool) *tls.Tlsconnection {
	__xar_t18_tmp697 := resp
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":status")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":headers")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":body"))) {
		status := alNarrow[int64](func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":status")))
		hdrs := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":headers"))
		body := func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":body")))
		return tlsWriteHttpResponseParts(conn, status, hdrs, body, keepAlive, headP)
	} else {
		panic("Match failure")
	}
}

// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p): whether a
// local pid names a live actor, with no monitor, spawn or allocation. Calls (self) so stock -O2 leaf inlining
// never eliminates the direct call site.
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

// Connection-scoped TLS stream gate. Holding the stream's TLSConnection here, not as a marker in the handler's
// mailbox, means no drain (recv, recv-timeout, wildcard recv-match) or ALIEN_ACR_MAX_MBOX can hide a hand-off:
// one Claim per epoch, and Close tells the connection actor whether its own state is still current.
// st: 'idle, 'open (streaming), 'done (conn kept for Close) or 'dead; used: some stream was ever granted.
// local
// !caps: (!io !actors)
func tlsGateLoop(owner AlPid[TlsGateAns], epoch int64, st AlSym, conn *tls.Tlsconnection, ka bool, used bool) AlSym {
	var me AlPid[TlsGateCmd] = self()
	if (!alTruthy(__acr_rt_pid_alive(owner))) {
		return tlsGateOwnerDown(me, used)
	} else {
		__xar_msg := alRecv() // recv-match
		if __xar_v, ok := __xar_msg.(TlsGateClaim); ok {
			r := __xar_v.ReplyTo
			_ = r
			e := __xar_v.Epoch
			_ = e
			n := __xar_v.Nonce
			_ = n
			c := __xar_v.Conn
			_ = c
			wire := __xar_v.Wire
			_ = wire
			k := __xar_v.Ka
			_ = k
			if (alEq(st, alSym("idle")) && (e == epoch) && alEqual(r, owner)) {
				c2 := tls.acrTlsWrite(c, wire)
				send(
					r,
					TlsGateReply{From: me, Key: e, Nonce: n, Outcome: func() any { if (c2 == nil) { return alSym("fail") }; return alSym("ok") }(), Conn: nil, Ka: nil},
				)
				return tlsGateLoop(
					owner,
					epoch,
					func() any { if (c2 == nil) { return alSym("dead") }; return alSym("open") }(),
					c2,
					k,
					true,
				)
			} else {
				send(r, TlsGateReply{From: me, Key: e, Nonce: n, Outcome: alSym("fail"), Conn: nil, Ka: nil})
				return tlsGateLoop(owner, epoch, st, conn, ka, used)
			}
		}
		if __xar_v, ok := __xar_msg.(TlsGateWrite); ok {
			r := __xar_v.ReplyTo
			_ = r
			sid := __xar_v.Sid
			_ = sid
			n := __xar_v.Nonce
			_ = n
			wire := __xar_v.Wire
			_ = wire
			fin := __xar_v.Finish
			_ = fin
			if (alEq(st, alSym("open")) && (sid == epoch) && (!(conn == nil))) {
				c2 := func() any { if (alLen(wire) == 0) { return conn }; return tls.acrTlsWrite(conn, wire) }()
				send(
					r,
					TlsGateReply{From: me, Key: sid, Nonce: n, Outcome: func() any { if (c2 == nil) { return alSym("fail") }; return alSym("ok") }(), Conn: nil, Ka: nil},
				)
				return tlsGateLoop(
					owner,
					epoch,
					func() any {
						if (c2 == nil) {
							return alSym("dead")
						} else if alTruthy(fin) {
							return alSym("done")
						} else {
							return alSym("open")
						}
					}(),
					c2,
					ka,
					used,
				)
			} else {
				send(r, TlsGateReply{From: me, Key: sid, Nonce: n, Outcome: alSym("fail"), Conn: nil, Ka: nil})
				return tlsGateLoop(owner, epoch, st, conn, ka, used)
			}
		}
		if __xar_v, ok := __xar_msg.(TlsGateClose); ok {
			r := __xar_v.ReplyTo
			_ = r
			e := __xar_v.Epoch
			_ = e
			n := __xar_v.Nonce
			_ = n
			if (!(alEqual(r, owner) && (e == epoch))) {
				send(r, TlsGateReply{From: me, Key: e, Nonce: n, Outcome: alSym("abort"), Conn: nil, Ka: nil})
				return tlsGateLoop(owner, epoch, st, conn, ka, used)
			} else if alEq(st, alSym("idle")) {
				send(r, TlsGateReply{From: me, Key: e, Nonce: n, Outcome: alSym("free"), Conn: nil, Ka: nil})
				return tlsGateLoop(owner, alWrap((epoch + 1)), alSym("idle"), nil, nil, used)
			} else if alEq(st, alSym("done")) {
				send(r, TlsGateReply{From: me, Key: e, Nonce: n, Outcome: alSym("done"), Conn: conn, Ka: ka})
				return tlsGateLoop(owner, alWrap((epoch + 1)), alSym("idle"), nil, nil, used)
			} else {
				send(r, TlsGateReply{From: me, Key: e, Nonce: n, Outcome: alSym("abort"), Conn: nil, Ka: nil})
				return tlsGateLoop(owner, epoch, alSym("dead"), nil, nil, used)
			}
		}
		if (alIsPair(__xar_msg) &&
			(alHead(__xar_msg) == alSym("down")) &&
			(alIsPair(alTail(__xar_msg)) &&
				(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
			p := alHead(alTail(__xar_msg))
			_ = p
			if alEqual(p, owner) {
				return tlsGateOwnerDown(me, used)
			}
		}
		return tlsGateLoop(owner, epoch, st, conn, ka, used)
	}
}

// The gate's connection actor exited: a gate that never streamed exits at once (no producer can hold one of
// its handles); one that streamed lingers 500 ms first.
// local
// !caps: (!io !actors)
func tlsGateOwnerDown(me AlPid[TlsGateCmd], used bool) AlSym {
	if alTruthy(used) {
		return tlsGateLinger(me, alWrap((sysTimeNs() + 500000000)))
	} else {
		return alSym("owner-down")
	}
}

// Linger until deadline-ns, failing every command (queued ones first) so a late producer returns at once; the
// deadline is checked before each receive, so continuous producer traffic cannot extend it. Later callers find
// the gate dead through the runtime's liveness check.
// local
// !caps: (!io !actors)
func tlsGateLinger(me AlPid[TlsGateCmd], deadlineNs int64) AlSym {
	leftMs := alWrap(alDiv(alWrap((deadlineNs - sysTimeNs())), 1000000))
	if (leftMs <= 0) {
		return alSym("owner-down")
	} else {
		__xar_msg := alRecvTimeout(leftMs) // recv-match
		if __xar_msg == nil {
			return alSym("owner-down")
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(TlsGateWrite); ok {
				r := __xar_v.ReplyTo
				_ = r
				sid := __xar_v.Sid
				_ = sid
				n := __xar_v.Nonce
				_ = n
				_w := __xar_v.Wire
				_ = _w
				_f := __xar_v.Finish
				_ = _f
				send(r, TlsGateReply{From: me, Key: sid, Nonce: n, Outcome: alSym("fail"), Conn: nil, Ka: nil})
				return tlsGateLinger(me, deadlineNs)
			}
			if __xar_v, ok := __xar_m.(TlsGateClaim); ok {
				r := __xar_v.ReplyTo
				_ = r
				e := __xar_v.Epoch
				_ = e
				n := __xar_v.Nonce
				_ = n
				_c := __xar_v.Conn
				_ = _c
				_w := __xar_v.Wire
				_ = _w
				_k := __xar_v.Ka
				_ = _k
				send(r, TlsGateReply{From: me, Key: e, Nonce: n, Outcome: alSym("fail"), Conn: nil, Ka: nil})
				return tlsGateLinger(me, deadlineNs)
			}
			if __xar_v, ok := __xar_m.(TlsGateClose); ok {
				r := __xar_v.ReplyTo
				_ = r
				e := __xar_v.Epoch
				_ = e
				n := __xar_v.Nonce
				_ = n
				send(r, TlsGateReply{From: me, Key: e, Nonce: n, Outcome: alSym("abort"), Conn: nil, Ka: nil})
				return tlsGateLinger(me, deadlineNs)
			}
			return tlsGateLinger(me, deadlineNs)
		}
	}
}

// Spawn the gate for connection actor owner; it exits with owner (after the grace period if it streamed).
// local
// !caps: (!io !actors)
func tlsGateSpawn(owner AlPid[TlsGateAns]) AlPid[TlsGateCmd] {
	return spawn(
		func() any {
			monitor(owner)
			return tlsGateLoop(owner, 1, alSym("idle"), nil, nil, nil)
		},
		nil,
	)
}

// Build a GateRes; the typed signature carries the tuple type out of recv-match clauses.
// local
func gateRes(outcome AlSym, conn *tls.Tlsconnection, ka bool) GateRes {
	return []any{outcome, conn, ka}
}

// Wait for the gate's reply to (key, nonce) without monitoring it: after each silent slice (doubling to 1 s) ask
// the runtime whether the gate still lives. Returns the reply, 'gone (gate dead) or 'timeout at deadline-ns.
// local
// !caps: (!io !actors)
func tlsGateAwait(gate AlPid[TlsGateCmd], key int64, nonce int64, sliceMs int64, deadlineNs int64) GateRes {
	leftMs := alWrap(alDiv(alWrap((deadlineNs - sysTimeNs())), 1000000))
	last := (leftMs <= sliceMs)
	waitMs := func() any {
		if (!alTruthy(last)) {
			return sliceMs
		} else if (leftMs > 0) {
			return leftMs
		} else {
			return 0
		}
	}()
	var res GateRes = func() any {
		__xar_msg := alRecvTimeout(waitMs) // recv-match
		if __xar_msg == nil {
			return gateRes(
				func() any { if alTruthy(last) { return alSym("timeout") }; return alSym("slow") }(),
				nil,
				nil,
			)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(TlsGateReply); ok {
				from := __xar_v.From
				_ = from
				k := __xar_v.Key
				_ = k
				n := __xar_v.Nonce
				_ = n
				outcome := __xar_v.Outcome
				_ = outcome
				conn := __xar_v.Conn
				_ = conn
				ka := __xar_v.Ka
				_ = ka
				if (alEqual(from, gate) && (k == key) && (n == nonce)) {
					return gateRes(outcome, conn, ka)
				}
			}
			return nil
		}
	}()
	if (!(alEq(alAt(res, 0), alSym("slow")))) {
		return res
	} else if alTruthy(__acr_rt_pid_alive(gate)) {
		return tlsGateAwait(
			gate,
			key,
			nonce,
			func() any { if (sliceMs < 500) { return alWrap((sliceMs * 2)) }; return 1000 }(),
			deadlineNs,
		)
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return gateRes(alSym("gone"), nil, nil)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(TlsGateReply); ok {
				from := __xar_v.From
				_ = from
				k := __xar_v.Key
				_ = k
				n := __xar_v.Nonce
				_ = n
				outcome := __xar_v.Outcome
				_ = outcome
				conn := __xar_v.Conn
				_ = conn
				ka := __xar_v.Ka
				_ = ka
				if (alEqual(from, gate) && (k == key) && (n == nonce)) {
					return gateRes(outcome, conn, ka)
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Send cmd, keyed by key and nonce, to gate and wait up to wait-ms (1 ms to one day) for its reply; a gate that
// already exited answers 'gone at once. A timeout aborts the connection by closing raw-fd, which fails any
// blocked gate write at once, then collects that late reply.
// local
// !caps: (!io !actors)
func tlsGateRequest(gate AlPid[TlsGateCmd], cmd TlsGateCmd, key int64, nonce int64, waitMs int64, rawFd int64) GateRes {
	if (!alTruthy(__acr_rt_pid_alive(gate))) {
		return gateRes(alSym("gone"), nil, nil)
	} else {
		ms := func() any {
			if (waitMs > 86400000) {
				return 86400000
			} else if (waitMs < 1) {
				return 1
			} else {
				return waitMs
			}
		}()
		_s := send(gate, cmd)
		res := tlsGateAwait(gate, key, nonce, 1, alWrap((sysTimeNs() + alWrap((ms * 1000000)))))
		if alEq(alAt(res, 0), alSym("timeout")) {
			net.acrTcpClose(rawFd)
			tlsGateAwait(gate, key, nonce, 1, alWrap((sysTimeNs() + 1000000000)))
			return res
		} else {
			return res
		}
	}
}

// Write one chunk (finish nil) or the terminator (finish t) of HTTPS stream st through its gate, from the
// connection actor or any other actor, returning whether the gate encrypted and sent it.
// local
// !caps: (!io !actors)
func tlsGateCall(st HttpStreamHandle, wire string, finish bool) bool {
	__xar_t18_tmp697 := st
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":tls-gate")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":tls-sid")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":tls-fd")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":timeout-ms"))) {
		gate := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":tls-gate"))
		sid := alNarrow[int64](func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":tls-sid")))
		rawFd := alNarrow[int64](func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":tls-fd")))
		tmo := alNarrow[int64](func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":timeout-ms")))
		var me AlPid[TlsGateAns] = self()
		nonce := sysTimeNs()
		res := tlsGateRequest(
			gate,
			TlsGateWrite{ReplyTo: me, Sid: sid, Nonce: nonce, Wire: wire, Finish: finish},
			sid,
			nonce,
			func() any { if (tmo > 0) { return tmo }; return 15000 }(),
			rawFd,
		)
		return alEq(alAt(res, 0), alSym("ok"))
	} else {
		panic("non-exhaustive")
	}
}

// Start a chunked/SSE response, or a header-only response when the method or status forbids a body.
// Handler framing fields are replaced; an informational status never keeps the connection alive. Over HTTPS
// only the connection actor may start, with the unmodified current request record (anything else is refused
// without writing); its TLS gate grants one stream per request, whose handle any actor may write and end.
// RFC 9112 Section 6.1: an HTTP/1.0 request never gets Transfer-Encoding, so its body streams raw and the
// connection closes to delimit it (:raw), while HTTP/1.1 keeps chunked framing.
// !caps: (!io !actors)
func acrHttpStreamStart[K any, U any](rq HttpStreamReq, status0 int64, headers *map[K]U) HttpStreamHandle {
	__xar_t18_tmp697 := rq
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":fd")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":method")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":version")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":keep-alive")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":write-timeout-ms"))) {
		fd := alNarrow[int64](func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":fd")))
		method := func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":method")))
		version := func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":version")))
		reqKa := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":keep-alive"))
		tmo := alNarrow[int64](func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":write-timeout-ms")))
		status := validHttpStatus(status0)
		noBody := alOr(statusNoBodyP(status), func() any { return alEqual(method, "HEAD") })
		raw := ((!alTruthy(noBody)) && alEqual(version, "HTTP/1.0"))
		ka := func() any { if alTruthy(statusInterimP(status)) { return nil }; return reqKa }()
		hdrs := func() any { if (headers == nil) { return map[any]any{} }; return headers }()
		kaEff := alAnd(ka, func() any { return ((!alTruthy(raw)) && (!alTruthy(headersClosesConnP(hdrs)))) })
		wire := streamHeadWire(status, hdrs, noBody, raw, kaEff)
		__xar_t18_tmp697_2 := rq
		if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697_2) &&
			func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697_2, alSym(":tls-conn")) &&
			func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697_2, alSym(":tls-owner")) &&
			func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697_2, alSym(":tls-gate")) &&
			func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697_2, alSym(":tls-epoch"))) {
			tlsConn := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697_2, alSym(":tls-conn"))
			owner := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697_2, alSym(":tls-owner"))
			gate := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697_2, alSym(":tls-gate"))
			epoch := alNarrow[int64](func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697_2, alSym(":tls-epoch")))
			var me AlPid[TlsGateAns] = self()
			if alEqual(me, owner) {
				rawFd := tlsConnFd(tlsConn)
				nonce := sysTimeNs()
				res := tlsGateRequest(
					gate,
					TlsGateClaim{ReplyTo: me, Epoch: epoch, Nonce: nonce, Conn: tlsConn, Wire: wire, Ka: kaEff},
					epoch,
					nonce,
					func() any { if (tmo > 0) { return tmo }; return 15000 }(),
					rawFd,
				)
				return map[any]any{
					alSym(":fd"): fd,
					alSym(":keep-alive"): kaEff,
					alSym(":timeout-ms"): tmo,
					alSym(":ok"): alEq(alAt(res, 0), alSym("ok")),
					alSym(":no-body"): noBody,
					alSym(":raw"): raw,
					alSym(":tls-gate"): gate,
					alSym(":tls-sid"): epoch,
					alSym(":tls-fd"): rawFd,
					alSym(":tls-starter"): me,
				}
			} else {
				return map[any]any{
					alSym(":fd"): fd,
					alSym(":keep-alive"): nil,
					alSym(":timeout-ms"): tmo,
					alSym(":ok"): nil,
					alSym(":no-body"): noBody,
					alSym(":raw"): nil,
				}
			}
		} else if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697_2) &&
			func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697_2, alSym(":tls-conn"))) {
			return map[any]any{
				alSym(":fd"): fd,
				alSym(":keep-alive"): nil,
				alSym(":timeout-ms"): tmo,
				alSym(":ok"): nil,
				alSym(":no-body"): noBody,
				alSym(":raw"): nil,
			}
		} else {
			ok := func() any {
				__xar_t18_tmp697_3 := net.acrTcpWriteOpt(fd, wire, tmo)
				if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697_3) {
					return nil
				} else {
					nw := __xar_t18_tmp697_3
					return (nw == alLen(wire))
				}
			}()
			return map[any]any{
				alSym(":fd"): fd,
				alSym(":keep-alive"): kaEff,
				alSym(":timeout-ms"): tmo,
				alSym(":ok"): ok,
				alSym(":no-body"): noBody,
				alSym(":raw"): raw,
			}
		}
	} else {
		panic("Match failure")
	}
}

// Writes one HTTP/1.1 chunked transfer-encoding frame (raw bytes for an HTTP/1.0 :raw stream) to stream
// handle st (HTTP or HTTPS), returning t on success.
// !caps: (!io !actors)
func acrHttpStreamChunk(st HttpStreamHandle, data string) bool {
	__xar_t18_tmp697 := st
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":ok")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":no-body")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":fd")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":timeout-ms")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":raw"))) {
		ok := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":ok"))
		noBody := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":no-body"))
		fd := alNarrow[int64](func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":fd")))
		tmo := alNarrow[int64](func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":timeout-ms")))
		raw := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":raw"))
		gate := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":tls-gate"))
		if (!alTruthy(ok)) {
			return nil
		} else if (alTruthy(noBody) || (alLen(data) == 0)) {
			return true
		} else {
			frame := func() any { if alTruthy(raw) { return data }; return alCat(intToHex(alLen(data)), "\r\n", data, "\r\n") }()
			__xar_t18_tmp697_2 := gate
			if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697_2) {
				__xar_t18_tmp697_3 := net.acrTcpWriteOpt(fd, frame, tmo)
				if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697_3) {
					return nil
				} else {
					nw := __xar_t18_tmp697_3
					return (nw == alLen(frame))
				}
			} else {
				return tlsGateCall(st, frame, nil)
			}
		}
	} else {
		panic("Match failure")
	}
}

// Finish a chunked stream (no terminator on header-only or HTTP/1.0 :raw responses, whose close ends the body),
// returning a streamed completion marker record handlers can return directly; HTTPS final state stays at the gate.
// !caps: (!io !actors)
func acrHttpStreamEnd(st HttpStreamHandle) HttpStreamDone {
	__xar_t18_tmp697 := st
	if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":ok")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":keep-alive")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":no-body")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":raw")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":fd")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":timeout-ms"))) {
		ok := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":ok"))
		ka := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":keep-alive"))
		noBody := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":no-body"))
		raw := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":raw"))
		fd := alNarrow[int64](func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":fd")))
		tmo := alNarrow[int64](func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":timeout-ms")))
		gate := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":tls-gate"))
		if (!alTruthy(ok)) {
			return map[any]any{alSym(":streamed"): true, alSym(":keep-alive"): nil, alSym(":ok"): nil}
		} else if (!(gate == nil)) {
			wroteOk := tlsGateCall(
				st,
				func() any { if (alTruthy(noBody) || alTruthy(raw)) { return "" }; return "0\r\n\r\n" }(),
				true,
			)
			return map[any]any{
				alSym(":streamed"): true,
				alSym(":keep-alive"): alAnd(wroteOk, func() any { return ka }),
				alSym(":ok"): wroteOk,
			}
		} else if (alTruthy(noBody) || alTruthy(raw)) {
			return map[any]any{alSym(":streamed"): true, alSym(":keep-alive"): ka, alSym(":ok"): true}
		} else {
			wroteOk := func() any {
				__xar_t18_tmp697_2 := net.acrTcpWriteOpt(fd, "0\r\n\r\n", tmo)
				if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697_2) {
					return nil
				} else {
					nw := __xar_t18_tmp697_2
					return (nw == 5)
				}
			}()
			return map[any]any{
				alSym(":streamed"): true,
				alSym(":keep-alive"): alAnd(wroteOk, func() any { return ka }),
				alSym(":ok"): wroteOk,
			}
		}
	} else {
		panic("Match failure")
	}
}

// Read path into a buffered HTTP response for HTTPS or fd-less requests, turning any read failure into 404.
// local
// !caps: (!fs-ro !try)
func sendFileReadFallback[K any, U any](status int64, hdrs map[K]U, closes bool, path string) HttpHandlerOut {
	rd := xaTry(
		func() string {
			return readFile(path)
		},
	)
	hdrsTls := copyStrHeaders(
		hdrs,
		mapKeys(hdrs),
		func() any { if alTruthy(closes) { return map[any]any{"connection": "close"} }; return map[any]any{} }(),
	)
	if (vecp(rd) && alEq(alAt(rd, 0), alSym("ok")) && stringp(alAt(rd, 1))) {
		return acrHttpResponse(status, hdrsTls, alAt(rd, 1))
	} else {
		return acrHttpText(404, "Not Found")
	}
}

// Zero-copy send-file path for plain TCP: writes headers and file bytes directly to fd.
// local
// !caps: (!io !fs-ro !actors)
func sendFileZeroCopy[K any, U any](fd int64, method string, reqKa bool, tmo int64, status int64, hdrs map[K]U, closes bool, path string, size int64) HttpHandlerOut {
	bodyless := alOr(statusNoBodyP(status), func() any { return alEqual(method, "HEAD") })
	ka := func() any { if alTruthy(statusInterimP(status)) { return nil }; return reqKa }()
	kaEff := alAnd(ka, func() any { return (!alTruthy(closes)) })
	ft := formatHeadersTracked(
		hdrs,
		mapKeys(hdrs),
		[]any{formatStatusLine(status)},
		nil,
		nil,
		nil,
		nil,
		true,
		true,
	)
	h1 := alAt(ft, 0)
	h2 := func() any { if alTruthy(statusNoBodyP(status)) { return h1 }; return alCons(alCat("content-length: ", alStr(size), "\r\n"), h1) }()
	h3 := alCons(func() any { if alTruthy(kaEff) { return "connection: keep-alive\r\n" }; return "connection: close\r\n" }(), h2)
	wire := bytesConcat(reverse(alCons("\r\n", h3)))
	bodyCnt := func() any { if alTruthy(bodyless) { return 0 }; return size }()
	if ((bodyCnt + alLen(wire)) > 1152921504606846975) {
		return acrHttpText(500, "Internal Server Error")
	} else {
		__xar_t18_tmp697 := net.acrNetSendfileStatus(fd, wire, path, 0, bodyCnt, tmo)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
			return map[any]any{alSym(":streamed"): true, alSym(":keep-alive"): nil, alSym(":ok"): nil}
		} else {
			nw := __xar_t18_tmp697
			if (nw < 0) {
				return acrHttpText(404, "Not Found")
			} else {
				ok := (nw == alWrap((alLen(wire) + bodyCnt)))
				return map[any]any{
					alSym(":streamed"): true,
					alSym(":keep-alive"): alAnd(ok, func() any { return kaEff }),
					alSym(":ok"): ok,
				}
			}
		}
	}
}

// Serves regular file path as a complete response from inside a handler. Handler Content-Length,
// Transfer-Encoding and Connection entries are normalized (one canonical Connection: close is emitted
// if closing), on both transports. Over plain TCP (including HEAD/304) the runtime reopens path
// non-blocking and validates regular-file mode & size before writing headers + zero-copy body; over
// HTTPS the fallback catches open/read failures cleanly as 404. A missing, unreadable, or non-regular
// path (directory, FIFO, socket, device) yields a 404 response; a size beyond the fixnum range yields 500.
// !caps: (!io !actors !fs-ro !try)
func acrHttpSendFile[K any, U any](rq HttpSendFileReq, status0 int64, headers *map[K]U, path string) HttpHandlerOut {
	status := validHttpStatus(status0)
	st := sysStat(path)
	hdrs0 := func() any { if (headers == nil) { return map[any]any{} }; return headers }()
	closes := headersClosesConnP(hdrs0)
	hdrs := stripFramingLoop(hdrs0, mapKeys(hdrs0))
	if ((st == nil) || (!((nth(2, st) & 61440) == 32768))) {
		return acrHttpText(404, "Not Found")
	} else if (alHead(st) > 1152921504606846975) {
		return acrHttpText(500, "Internal Server Error")
	} else {
		__xar_t18_tmp697 := rq
		if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697) &&
			func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":tls-conn"))) {
			return sendFileReadFallback(status, hdrs, closes, path)
		} else if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697) &&
			func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":fd")) &&
			func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":method"))) {
			__xar_t18_tmp698 := func() any { if func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":keep-alive")) { return func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":keep-alive")) }; return nil }()
			__xar_t18_tmp699 := alNarrow[int64](func() any { if func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":write-timeout-ms")) { return func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":write-timeout-ms")) }; return 15000 }())
			fd := alNarrow[int64](func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":fd")))
			method := func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":method")))
			reqKa := __xar_t18_tmp698
			tmo := __xar_t18_tmp699
			return sendFileZeroCopy(fd, method, reqKa, tmo, status, hdrs, closes, path, alHead(st))
		} else {
			return sendFileReadFallback(status, hdrs, closes, path)
		}
	}
}

// Checks whether route method matches request method ("*" matches any method).
// local
func routeMethodOkP(routeMethod string, reqMethod string) bool {
	return (alEqual(routeMethod, "*") || alEqual(routeMethod, reqMethod))
}

// One dispatch entry: its method ("*" matches any), match path, prefix flag and request handler.
// The !e parameter publishes the handler's capabilities, so dispatch needs no dynamic call.
type Route struct {
	Method string
	Path string
	Prefix bool
	Handler func(HttpReq) HttpHandlerOut
}

func makeRoute(method string, path string, prefix bool, handler func(HttpReq) HttpHandlerOut) Route {
	return Route{Method: method, Path: path, Prefix: prefix, Handler: handler}
}

// Builds an exact-path route for acr-http-router-typed ("*" as the method matches every method).
// !caps: !e
func acrHttpRoute(method string, path string, handler func(HttpReq) HttpHandlerOut) Route {
	return makeRoute(method, path, nil, handler)
}

// Builds a prefix route matching every request path that starts with path.
// !caps: !e
func acrHttpRoutePrefix(method string, path string, handler func(HttpReq) HttpHandlerOut) Route {
	return makeRoute(method, path, true, handler)
}

// The rank lets earlier prefix and wildcard routes retain precedence over an exact hit.
type ExactRoutes = map[string]map[string]int64

// Index exact routes once, retaining the first declaration for each method/path pair.
// Two map levels avoid allocating a composite string at dispatch or conflating keys with spaces.
// local
// !caps: !e
func indexRoutes(routes []Route, rank int64, exact ExactRoutes, dynamic []int64) struct{ Head ExactRoutes; Tail []int64 } {
	if (routes == nil) {
		return struct{ Head ExactRoutes; Tail []int64 }{Head: exact, Tail: reverse(dynamic)}
	} else {
		r := alHead(routes)
		method := routeMethod(r)
		path := routePath(r)
		if (alTruthy(routePrefix(r)) || alEqual(method, "*")) {
			return indexRoutes(alTail(routes), alWrap((rank + 1)), exact, alCons(rank, dynamic))
		} else {
			paths := func() any {
				__xar_t18_tmp697 := alGet(exact, method)
				if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
					return map[any]any{}
				} else {
					old := __xar_t18_tmp697
					return old
				}
			}()
			return indexRoutes(
				alTail(routes),
				alWrap((rank + 1)),
				func() any { if alHas(paths, path) { return exact }; return alPut(exact, method, alPut(paths, path, rank)) }(),
				dynamic,
			)
		}
	}
}

// The request fields a router reads. A router checks only these: the route handler it calls checks the request
// as its own declaration demands, so a request is not checked twice on every call.
type RouteReq = map[any]any /* record {:method string; :path string} open */

// Only prefix or wildcard routes declared before an exact match can override it. The dead-branch union hands the
// request to the handler unchecked here (see RouteReq).
// local
// !caps: (!io !actors !e)
func routeDispatchLoop(routes []Route, dynamic []int64, req RouteReq, method string, path string, exact *int64) HttpHandlerOut {
	if ((dynamic == nil) || ((!(exact == nil)) && (alHead(dynamic) >= exact))) {
		if (exact == nil) {
			return acrHttpText(404, "Not Found")
		} else {
			return (routeHandler(alAt(routes, exact)))(func() any { if (0 == 1) { return alSym("req") }; return req }())
		}
	} else {
		r := alAt(routes, alHead(dynamic))
		if (alTruthy(routeMethodOkP(routeMethod(r), method)) &&
			alTruthy(func() any { if alTruthy(routePrefix(r)) { return startsWithP(path, routePath(r)) }; return alEqual(path, routePath(r)) }())) {
			return routeHandler(r)(func() any { if (0 == 1) { return alSym("req") }; return req }())
		} else {
			return routeDispatchLoop(routes, alTail(dynamic), req, method, path, exact)
		}
	}
}

// Builds a typed handler with constant-time exact lookup and declaration-order fallback. The closures declare no
// result type: each branch returns a route handler's HttpHandlerOut or a 404 HttpResp, so the result needs no
// second runtime check on every request, and they check only the RouteReq fields of the request.
// !caps: (!io !actors !e)
func acrHttpRouterTyped(routes []Route) func(HttpReq) HttpHandlerOut {
	if ((!(routes == nil)) && (alTail(routes) == nil) && (!alTruthy(routePrefix(alHead(routes))))) {
		r := alHead(routes)
		method := httpInternMethod(routeMethod(r))
		path := routePath(r)
		action := routeHandler(r)
		anyMethod := alEqual(method, "*")
		return func(req RouteReq) any {
			m := alGet(req, alSym(":method"))
			p := alGet(req, alSym(":path"))
			if ((alTruthy(anyMethod) || alEq(method, m) || alEqual(method, m)) &&
				(alEq(path, p) || alEqual(path, p))) {
				return action(func() any { if (0 == 1) { return alSym("req") }; return req }())
			} else {
				return acrHttpText(404, "Not Found")
			}
		}
	} else {
		table := indexRoutes(routes, 0, map[any]any{}, nil)
		exact := alHead(table)
		dynamic := alTail(table)
		var entries []Route = alApply(vec, routes)
		return func(req RouteReq) any {
			__xar_t18_tmp697 := req
			if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697) &&
				func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":method")) &&
				func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":path"))) {
				method := func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":method")))
				path := func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":path")))
				hit := func() any {
					__xar_t18_tmp697_2 := alGet(exact, method)
					if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697_2) {
						return nil
					} else {
						byPath := __xar_t18_tmp697_2
						return alGet(byPath, path)
					}
				}()
				return routeDispatchLoop(entries, dynamic, req, method, path, hit)
			} else {
				panic("Match failure")
			}
		}
	}
}

// Route table built from a legacy untyped route list: its handlers publish no effects, so the
// table is instantiated at !dyn and only the legacy adapter below pays for dynamic dispatch.
type LegacyRoute = Route

// Keeps a legacy route's method/path typed: a non-string field can never match a request.
// local
func routeFieldStr[A any](field A) string {
	if stringp(field) {
		return alStr(field)
	} else {
		return ""
	}
}

// Coerce a runtime-checked map into HttpRespHeaders at the shallow container guard boundary.
// local
func coerceRespHdrs(h Httprespheaders) Httprespheaders {
	return h
}

// Normalize any map returned by an untyped/legacy handler into HttpHandlerOut (defaulting missing
// :headers to an empty map, dropping unknown extra keys, and ignoring a falsy :streamed nil).
// local
func normalizeHandlerMap[V any](res map[AlSym]V) HttpHandlerOut {
	if (alHas(res, alSym(":streamed")) && (!(res[alSym(":streamed")] == nil))) {
		return map[any]any{
			alSym(":streamed"): true,
			alSym(":keep-alive"): (alHas(res, alSym(":keep-alive")) && (!(res[alSym(":keep-alive")] == nil))),
			alSym(":ok"): func() any { if alHas(res, alSym(":ok")) { return (!(res[alSym(":ok")] == nil)) }; return true }(),
		}
	} else {
		s0 := func() any { if alHas(res, alSym(":status")) { return res[alSym(":status")] }; return 200 }()
		status := func() any { if (alTruthy(fixnump(s0)) && (s0 >= 100) && (s0 <= 999)) { return s0 }; return 200 }()
		h0 := func() any { if alHas(res, alSym(":headers")) { return res[alSym(":headers")] }; return nil }()
		hdrs := func() any { if mapp(h0) { return coerceRespHdrs(h0) }; return map[any]any{} }()
		b0 := func() any { if alHas(res, alSym(":body")) { return res[alSym(":body")] }; return "" }()
		body := func() any { if stringp(b0) { return b0 }; return "" }()
		return map[any]any{alSym(":status"): status, alSym(":headers"): hdrs, alSym(":body"): body}
	}
}

// True when a legacy handler's map already is a normalized buffered response: exactly the three fields
// :status (a valid 3-digit fixnum), :headers (a map) and :body (a string), which normalize-handler-map copies unchanged.
// local
func normalizedRespP[V any](res map[AlSym]V) bool {
	st := res[alSym(":status")]
	return ((alLen(res) == 3) &&
		alTruthy(fixnump(st)) &&
		(st >= 100) &&
		(st <= 999) &&
		mapp(res[alSym(":headers")]) &&
		stringp(res[alSym(":body")]))
}

// Views a response map that normalized-resp-p accepted as an HttpResp; the parameter check proves the record.
// local
func asHttpResp(r HttpResp) HttpResp {
	return r
}

// Wrap an untyped legacy route handler in a closure whose return value is normalized to HttpHandlerOut.
// local
// !caps: !dyn
func wrapLegacyHandler[H any](handler H) func(HttpReq) HttpHandlerOut {
	return func(req any) any {
		out := (func() any { if (0 == 1) { return alSym("fn") }; return handler }())(func() any { if (0 == 1) { return alSym("req") }; return req }())
		res := func() any { if (0 == 1) { return alSym("res") }; return out }()
		if (!mapp(res)) {
			return acrHttpText(500, "Invalid Handler Response")
		} else if alTruthy(normalizedRespP(res)) {
			return out
		} else {
			return normalizeHandlerMap(res)
		}
	}
}

// Converts one legacy (method path handler) or ('prefix method path handler) list into a Route,
// normalizing a trailing-star pattern to a prefix match; nil for a malformed entry.
// local
// !caps: !dyn
func legacyRoute[R any](route0 R) *LegacyRoute {
	route := func() any { if (0 == 1) { return alSym("route") }; return route0 }()
	if (!pairp(route)) {
		return nil
	} else if alEq(alHead(route), alSym("prefix")) {
		return makeRoute(
			routeFieldStr(nth(1, route)),
			routeFieldStr(nth(2, route)),
			true,
			wrapLegacyHandler(nth(3, route)),
		)
	} else {
		pattern := routeFieldStr(nth(1, route))
		n := alLen(pattern)
		if ((n > 0) && (alAt(pattern, alWrap((n - 1))) == 42)) {
			return makeRoute(
				routeFieldStr(nth(0, route)),
				alSub(pattern, 0, alWrap((n - 1))),
				true,
				wrapLegacyHandler(nth(2, route)),
			)
		} else {
			return makeRoute(routeFieldStr(nth(0, route)), pattern, nil, wrapLegacyHandler(nth(2, route)))
		}
	}
}

// Builds the typed route table of a legacy route list, preserving declaration order and skipping malformed entries.
// local
// !caps: !dyn
func legacyRoutes[R any](routes []R, acc []LegacyRoute) []LegacyRoute {
	if (routes == nil) {
		return reverse(acc)
	} else {
		rt := legacyRoute(alHead(routes))
		return legacyRoutes(
			alTail(routes),
			func() any { if (rt == nil) { return acc }; return alCons(rt, acc) }(),
		)
	}
}

// Dispatches a single exact 4..8B legacy route with direct closure call and zero-tag-check 32-bit path compares.
// local
// !caps: !dyn
func legacySingleExact48[H any](method string, plen int64, w0 int64, off1 int64, w1 int64, handler H) func(HttpReq) HttpHandlerOut {
	return func(req any) any {
		if (!mapp(req)) {
			return acrHttpText(404, "Not Found")
		} else {
			m := alGet(req, alSym(":method"))
			p := alGet(req, alSym(":path"))
			if ((alEq(method, m) || alEqual(method, m)) &&
				stringp(p) &&
				alEq(alLen(p), plen) &&
				alEq(bytesU32At(p, 0), w0) &&
				alEq(bytesU32At(p, off1), w1)) {
				out := (func() any { if (0 == 1) { return alSym("fn") }; return handler }())(func() any { if (0 == 1) { return alSym("req") }; return req }())
				res := func() any { if (0 == 1) { return alSym("res") }; return out }()
				if (!mapp(res)) {
					return acrHttpText(500, "Invalid Handler Response")
				} else if (alEq(alLen(res), 3) &&
					alTruthy(func() any {
						st := alGet(res, alSym(":status"))
						return alAnd(fixnump(st), func() any { return ((st >= 100) && (st <= 999)) })
					}()) &&
					mapp(alGet(res, alSym(":headers"))) &&
					stringp(alGet(res, alSym(":body")))) {
					return out
				} else {
					return normalizeHandlerMap(res)
				}
			} else {
				return acrHttpText(404, "Not Found")
			}
		}
	}
}

// Dispatches a single exact legacy route in one fused closure: specializes exact-method 4..8B paths into a
// typed-capture direct-call closure and keeps a compact fused closure for wildcard or non-4..8B paths.
// local
// !caps: !dyn
func legacySingleExactRouter[H any](method0 string, path string, handler H) func(HttpReq) HttpHandlerOut {
	method := httpInternMethod(method0)
	anyMethod := alEqual(method, "*")
	plen := alLen(path)
	if ((!alTruthy(anyMethod)) && (plen >= 4) && (plen <= 8)) {
		return legacySingleExact48(
			method,
			plen,
			bytesU32At(path, 0),
			alWrap((plen - 4)),
			bytesU32At(path, alWrap((plen - 4))),
			handler,
		)
	} else {
		return func(req any) any {
			if (!mapp(req)) {
				return acrHttpText(404, "Not Found")
			} else {
				m := alGet(req, alSym(":method"))
				p := alGet(req, alSym(":path"))
				if ((alTruthy(anyMethod) || alEq(method, m) || alEqual(method, m)) &&
					stringp(p) &&
					(alEq(path, p) || alEqual(path, p))) {
					out := (func() any { if (0 == 1) { return alSym("fn") }; return handler }())(func() any { if (0 == 1) { return alSym("req") }; return req }())
					res := func() any { if (0 == 1) { return alSym("res") }; return out }()
					if (!mapp(res)) {
						return acrHttpText(500, "Invalid Handler Response")
					} else if alTruthy(normalizedRespP(res)) {
						return out
					} else {
						return normalizeHandlerMap(res)
					}
				} else {
					return acrHttpText(404, "Not Found")
				}
			}
		}
	}
}

// Builds an HTTP request handler closure dispatching exact and prefix routes with 404 fallback.
// Legacy route lists carry untyped handlers, so their effects stay dynamic; acr-http-router-typed takes static tables.
// !caps: (!io !actors !dyn)
func acrHttpRouter[R any](routes []R) func(HttpReq) HttpHandlerOut {
	if ((!(routes == nil)) && (alTail(routes) == nil)) {
		r0 := func() any { if (0 == 1) { return alSym("route") }; return alHead(routes) }()
		if (pairp(r0) && (!(alEq(alHead(r0), alSym("prefix"))))) {
			pat := routeFieldStr(nth(1, r0))
			n := alLen(pat)
			if ((n > 0) && (alAt(pat, alWrap((n - 1))) == 42)) {
				return acrHttpRouterTyped(legacyRoutes(routes, nil))
			} else {
				return legacySingleExactRouter(routeFieldStr(nth(0, r0)), pat, nth(2, r0))
			}
		} else {
			return acrHttpRouterTyped(legacyRoutes(routes, nil))
		}
	} else {
		return acrHttpRouterTyped(legacyRoutes(routes, nil))
	}
}

// Invokes the handler on every request, including cache hits, and reports whether to read again. The request
// type q is the handler's own parameter type, so a request the parser just built reaches the handler without a
// second record check here; the handler checks it as its own declaration demands.
// local
// !caps: (!io !actors !e)
func serveTcpRequest[V any, Q any](fd int64, handler func(Q) map[AlSym]V, req Q, ka bool, headP bool, wrTmo int64) bool {
	return serveResponse(fd, handler(req), ka, headP, wrTmo)
}

// Writes one handler response and reports whether to read again.
// An informational response ends the connection: it cannot be followed by another final response.
// local
// !caps: !io
func serveResponse[V any](fd int64, resp map[AlSym]V, ka bool, headP bool, wrTmo int64) bool {
	if (!mapp(resp)) {
		writeHttpResponse(fd, acrHttpText(500, "Invalid Handler Response"), nil, wrTmo, nil)
		return nil
	} else if (alHas(resp, alSym(":streamed")) && (!(resp[alSym(":streamed")] == nil))) {
		return (alTruthy(ka) && alHas(resp, alSym(":keep-alive")) && (!(resp[alSym(":keep-alive")] == nil)))
	} else {
		s0 := func() any { if alHas(resp, alSym(":status")) { return resp[alSym(":status")] }; return 200 }()
		status := func() any { if (alTruthy(fixnump(s0)) && (s0 >= 100) && (s0 <= 999)) { return s0 }; return 200 }()
		line := func() any {
			if (status == 200) {
				return "HTTP/1.1 200 OK\r\n"
			} else if (status == 404) {
				return "HTTP/1.1 404 Not Found\r\n"
			} else {
				return nil
			}
		}()
		h0 := func() any { if alHas(resp, alSym(":headers")) { return resp[alSym(":headers")] }; return nil }()
		hdrs := func() any { if mapp(h0) { return coerceRespHdrs(h0) }; return map[any]any{} }()
		typeLine := func() any { if ((!(line == nil)) && (alLen(hdrs) == 1)) { return canonicalContentTypeLine(alGet(hdrs, "content-type")) }; return nil }()
		b0 := func() any { if alHas(resp, alSym(":body")) { return resp[alSym(":body")] }; return "" }()
		body := func() any { if stringp(b0) { return b0 }; return "" }()
		if ((!(typeLine == nil)) && (!(line == nil))) {
			conn := func() any { if alTruthy(ka) { return "connection: keep-alive\r\n\r\n" }; return "connection: close\r\n\r\n" }()
			wire := formatSimpleResponse(
				line,
				typeLine,
				conn,
				func() any { if alTruthy(headP) { return "" }; return body }(),
				alLen(body),
				nil,
			)
			return (alTruthy(writeHttpWire(fd, wire, wrTmo)) && alTruthy(ka))
		} else {
			keep := alAnd(
				ka,
				func() any {
					return ((!alTruthy(statusInterimP(status))) && (!alTruthy(hdrsClosesConnP(hdrs))))
				},
			)
			return (alTruthy(writeHttpResponseParts(fd, status, hdrs, body, keep, wrTmo, headP)) && alTruthy(keep))
		}
	}
}

// Last canonical keep-alive response on this connection: #(status body content-type wire wire-len head-p headers
// resp). Kept as a tuple so per-request slot-7 identity reads avoid a struct-accessor HttpResp record check.
type WireCache = []any

// Start each connection with no response to reuse.
// local
func emptyWireCache() WireCache {
	return []any{0, "", nil, "", 0, nil, nil, nil}
}

// Inspect a fresh response header map only when it is not the cached single-entry map.
// local
func repeatContentType[H any](headers0 H, cache WireCache) *string {
	headers := func() any { if (0 == 1) { return alSym("headers") }; return headers0 }()
	ch := alAt(cache, 6)
	if ((!(ch == nil)) && alEq(headers, ch)) {
		return alNarrow[*string](alAt(cache, 2))
	} else if (mapp(headers) && (alLen(headers) == 1)) {
		ct := alGet(headers, "content-type")
		if stringp(ct) {
			return ct
		} else {
			panic("non-exhaustive")
		}
	} else {
		return nil
	}
}

// Handle a response that missed the cached-response pointer hit in serve-keep-alive, conn-serve-exact, or conn-serve-memo.
// local
// !caps: !io
func serveKeepAliveMiss[V any](fd int64, resp map[AlSym]V, headP bool, wrTmo int64, cache WireCache) *WireCache {
	if ((!mapp(resp)) || (!(resp[alSym(":streamed")] == nil))) {
		if alTruthy(serveResponse(fd, resp, true, headP, wrTmo)) {
			return cache
		} else {
			panic("non-exhaustive")
		}
	} else {
		return serveFreshKeepAlive(fd, resp, headP, wrTmo, cache)
	}
}

// Always run the handler. Reuse response framing when the handler returns the cached response object itself, or
// when status, body and content-type objects match, and both requests agree on HEAD. Returns the next cache, or
// nil to stop. Generic in the request type q for the reason given at serve-tcp-request; a missing field reads as
// nil, so each is looked up once.
// local
// !caps: (!io !actors !e)
func serveKeepAlive[V any, Q any](fd int64, handler func(Q) map[AlSym]V, req Q, headP bool, wrTmo int64, cache WireCache) *WireCache {
	resp := handler(req)
	if (alEq(resp, alAt(cache, 7)) && (!(resp == nil)) && alEq(headP, alAt(cache, 5))) {
		__xar_t18_tmp697 := __acr_rt_tcp_write(fd, alAt(cache, 3), wrTmo)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
			return nil
		} else {
			nw := __xar_t18_tmp697
			if (nw == alAt(cache, 4)) {
				return cache
			} else {
				panic("non-exhaustive")
			}
		}
	} else {
		return serveKeepAliveMiss(fd, resp, headP, wrTmo, cache)
	}
}

// serve-keep-alive for a buffered response map that is not the cached response object.
// local
// !caps: !io
func serveFreshKeepAlive[V any](fd int64, resp map[AlSym]V, headP bool, wrTmo int64, cache WireCache) *WireCache {
	s0 := resp[alSym(":status")]
	status := func() any { if (alTruthy(fixnump(s0)) && (s0 >= 100) && (s0 <= 999)) { return s0 }; return 200 }()
	hdrs0 := resp[alSym(":headers")]
	b0 := resp[alSym(":body")]
	body0 := func() any { if stringp(b0) { return b0 }; return "" }()
	ct := repeatContentType(hdrs0, cache)
	if ((!(ct == nil)) &&
		(status == alAt(cache, 0)) &&
		alEq(body0, alAt(cache, 1)) &&
		alEq(ct, alAt(cache, 2)) &&
		alEq(headP, alAt(cache, 5))) {
		__xar_t18_tmp697 := __acr_rt_tcp_write(fd, alAt(cache, 3), wrTmo)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
			return nil
		} else {
			nw := __xar_t18_tmp697
			if (nw == alAt(cache, 4)) {
				return cache
			} else {
				panic("non-exhaustive")
			}
		}
	} else {
		line := func() any {
			if (status == 200) {
				return "HTTP/1.1 200 OK\r\n"
			} else if (status == 404) {
				return "HTTP/1.1 404 Not Found\r\n"
			} else {
				return nil
			}
		}()
		typeLine := func() any { if ((!(line == nil)) && (!(ct == nil))) { return canonicalContentTypeLine(ct) }; return nil }()
		if ((!(line == nil)) && (!(typeLine == nil)) && stringp(ct)) {
			wire := formatSimpleResponse(
				line,
				typeLine,
				"connection: keep-alive\r\n\r\n",
				func() any { if alTruthy(headP) { return "" }; return body0 }(),
				alLen(body0),
				nil,
			)
			if alTruthy(writeHttpWire(fd, wire, wrTmo)) {
				return []any{
					func() any { if (status == 200) { return 200 }; return 404 }(),
					body0,
					ct,
					wire,
					alLen(wire),
					headP,
					func() any { if mapp(hdrs0) { return coerceRespHdrs(hdrs0) }; return nil }(),
					func() any { if alTruthy(normalizedRespP(resp)) { return asHttpResp(func() any { if (0 == 1) { return alSym("resp") }; return resp }()) }; return nil }(),
				}
			} else {
				panic("non-exhaustive")
			}
		} else if alTruthy(serveResponse(fd, resp, true, headP, wrTmo)) {
			return cache
		} else {
			return nil
		}
	}
}

// Inline 7-byte SWAR visible non-space ASCII test [33..126]: proves both RFC 9112 non-CTL and zero OWS in one check.
// local
func visNospWord7P(w int64) bool {
	high := 36170086419038336
	return (((w & high) == 0) &&
		((alWrap(((w | high) - 9325100404908321)) & high) == high) &&
		((alWrap((w + 282578800148737)) & high) == 0))
}

// Inline 7-byte SWAR visible ASCII test [32..126] (private to acr_http for closed-world inlining in memo-extract-slow).
// local
func visWord7P(w int64) bool {
	high := 36170086419038336
	return (((w & high) == 0) &&
		((alWrap(((w | high) - 9042521604759584)) & high) == high) &&
		((alWrap((w + 282578800148737)) & high) == 0))
}

// Serve the first single-header-delta request after try-delta-step succeeds, then enter the unpacked memo loop.
// local
// !caps: (!io !actors !e)
func connServeDeltaEnter[V any, U any, R any](fd int64, handler func(HttpReq) map[AlSym]V, cfg Httpcfg, remReqs int64, nwire string, nreq map[AlSym]U, nhdrs Httpheaders, memo Deltamemo, headP bool, want int64, rdTmo int64, wrTmo int64, cache WireCache, cwire string, cwlen int64, cresp R) AlSym {
	resp := handler(func() any { if (0 == 1) { return alSym("req") }; return nreq }())
	wlen := alLen(nwire)
	suflen := alAt(memo, 3)
	wel := alWrap((wlen - suflen))
	wtail7 := func() any { if (wel >= 7) { return bytesU56At(nwire, alWrap((wel - 7))) }; return -1 }()
	if ((!(cresp == nil)) && alEq(resp, cresp)) {
		__xar_t18_tmp697 := __acr_rt_tcp_write(fd, cwire, wrTmo)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
			return alSym("done")
		} else {
			nw := __xar_t18_tmp697
			if (nw == cwlen) {
				return connServeMemo(
					fd,
					handler,
					cfg,
					alWrap((remReqs - 1)),
					nwire,
					wlen,
					wtail7,
					nreq,
					nhdrs,
					alAt(memo, 0),
					alAt(memo, 1),
					alAt(memo, 2),
					suflen,
					alAt(memo, 4),
					headP,
					want,
					rdTmo,
					wrTmo,
					cache,
					cwire,
					cwlen,
					cresp,
				)
			} else {
				return alSym("done")
			}
		}
	} else {
		__xar_t18_tmp697 := serveKeepAliveMiss(fd, resp, headP, wrTmo, cache)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
			return alSym("done")
		} else {
			nc := __xar_t18_tmp697
			return connServeMemo(
				fd,
				handler,
				cfg,
				alWrap((remReqs - 1)),
				nwire,
				wlen,
				wtail7,
				nreq,
				nhdrs,
				alAt(memo, 0),
				alAt(memo, 1),
				alAt(memo, 2),
				suflen,
				alAt(memo, 4),
				headP,
				want,
				rdTmo,
				wrTmo,
				nc,
				alAt(nc, 3),
				alAt(nc, 4),
				func() any { if alEq(headP, alAt(nc, 5)) { return alAt(nc, 7) }; return nil }(),
			)
		}
	}
}

// Cold fallback for conn-serve-memo when the inline 7-byte SWAR fast path sees OWS, obs-text, long values or CTLs.
// local
func memoExtractSlow(chunk string, vlo0 int64, nel int64) *string {
	vl := alWrap((nel - vlo0))
	if (!(alTruthy(func() any {
		if (vl <= 0) {
			return true
		} else if ((vl >= 8) && (vl <= 14)) {
			if (alTruthy(visWord7P(bytesU56At(chunk, vlo0))) &&
				alTruthy(visWord7P(bytesU56At(chunk, alWrap((nel - 7)))))) {
				return true
			} else {
				return httpNoCtlP(chunk, vlo0, nel)
			}
		} else if ((vl <= 7) && (nel >= 7) && alTruthy(visWord7P(bytesU56At(chunk, alWrap((nel - 7)))))) {
			return true
		} else {
			return httpNoCtlP(chunk, vlo0, nel)
		}
	}()))) {
		return nil
	} else {
		v1 := alWrap((vlo0 + 1))
		vlo := func() any { if ((vlo0 < nel) && (alAt(chunk, vlo0) <= 32)) { return func() any { if ((alAt(chunk, vlo0) == 32) && (v1 < nel) && (alAt(chunk, v1) > 32)) { return v1 }; return httpTrimLeft(chunk, vlo0, nel) }() }; return vlo0 }()
		vhi := func() any { if ((nel > vlo) && (alAt(chunk, alWrap((nel - 1))) <= 32)) { return httpTrimRight(chunk, vlo, nel) }; return nel }()
		if (vlo < vhi) {
			return alSub(chunk, vlo, vhi)
		} else {
			return ""
		}
	}
}

// Unpacked direct keep-alive loop for single-header-delta GET/HEAD requests; runs handlers outside any arena so
// large FBIP vectors keep in-place updates and fresh dynamic responses never trigger old-gen arena evacuation.
// local
// !caps: (!io !actors !e)
func connServeMemo[V any, U any, R any](fd int64, handler func(HttpReq) map[AlSym]V, cfg Httpcfg, remReqs int64, wire string, wlen int64, wtail7 int64, req map[AlSym]U, hdrs Httpheaders, pre string, suf string, vlo0 int64, suflen int64, key string, headP bool, want int64, rdTmo int64, wrTmo int64, cache WireCache, cwire string, cwlen int64, cresp R) AlSym {
	chunk := __acr_rt_tcp_read(fd, want, rdTmo)
	if (!stringp(chunk)) {
		return alSym("timeout")
	} else {
		cn := alLen(chunk)
		nel := alWrap((cn - suflen))
		if (cn == 0) {
			return alSym("eof")
		} else if (remReqs <= 1) {
			return connServeLoop(
				fd,
				chunk,
				0,
				handler,
				cfg,
				remReqs,
				cache,
				makePrevReq(func() any { if (0 == 1) { return alSym("req") }; return req }(), wire),
			)
		} else if ((cn > 256) ||
			(nel < vlo0) ||
			(!(alTruthy(stringEqAt(chunk, nel, suf)))) ||
			(!(alTruthy(stringEqAt(chunk, 0, pre))))) {
			st, nreq, nhdrs, nmemo := tryDeltaStep(chunk, wire, req, hdrs, key)
			if ((st == 2) && (!(nmemo == nil))) {
				return connServeDeltaEnter(
					fd,
					handler,
					cfg,
					remReqs,
					chunk,
					nreq,
					nhdrs,
					nmemo,
					headP,
					want,
					rdTmo,
					wrTmo,
					cache,
					cwire,
					cwlen,
					cresp,
				)
			} else {
				return connServeLoop(
					fd,
					chunk,
					0,
					handler,
					cfg,
					remReqs,
					cache,
					makePrevReq(func() any { if (0 == 1) { return alSym("req") }; return req }(), wire),
				)
			}
		} else {
			hasT7 := (nel >= 7)
			tail7 := func() any { if alTruthy(hasT7) { return bytesU56At(chunk, alWrap((nel - 7))) }; return -1 }()
			sameVal := alAnd(
				(cn == wlen),
				func() any {
					return alOr(
						(vlo0 == nel),
						func() any {
							return alAnd(
								func() any { if (alTruthy(hasT7) && (wtail7 >= 0)) { return (tail7 == wtail7) }; return (alAt(chunk, alWrap((nel - 1))) == alAt(wire, alWrap((nel - 1)))) }(),
								func() any {
									return (httpCommonPrefixLen(chunk, wire, vlo0, nel) == nel)
								},
							)
						},
					)
				},
			)
			if alTruthy(sameVal) {
				resp := handler(func() any { if (0 == 1) { return alSym("req") }; return req }())
				if ((!(cresp == nil)) && alEq(resp, cresp)) {
					__xar_t18_tmp697 := __acr_rt_tcp_write(fd, cwire, wrTmo)
					if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
						return alSym("done")
					} else {
						nw := __xar_t18_tmp697
						if (nw == cwlen) {
							return connServeMemo(
								fd,
								handler,
								cfg,
								alWrap((remReqs - 1)),
								wire,
								wlen,
								wtail7,
								req,
								hdrs,
								pre,
								suf,
								vlo0,
								suflen,
								key,
								headP,
								want,
								rdTmo,
								wrTmo,
								cache,
								cwire,
								cwlen,
								cresp,
							)
						} else {
							return alSym("done")
						}
					}
				} else {
					__xar_t18_tmp697 := serveKeepAliveMiss(fd, resp, headP, wrTmo, cache)
					if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
						return alSym("done")
					} else {
						nc := __xar_t18_tmp697
						return connServeMemo(
							fd,
							handler,
							cfg,
							alWrap((remReqs - 1)),
							wire,
							wlen,
							wtail7,
							req,
							hdrs,
							pre,
							suf,
							vlo0,
							suflen,
							key,
							headP,
							want,
							rdTmo,
							wrTmo,
							nc,
							alAt(nc, 3),
							alAt(nc, 4),
							func() any { if alEq(headP, alAt(nc, 5)) { return alAt(nc, 7) }; return nil }(),
						)
					}
				}
			} else {
				vl := alWrap((nel - vlo0))
				val := func() any {
					if ((vl >= 8) &&
						(vl <= 14) &&
						alTruthy(hasT7) &&
						alTruthy(visNospWord7P(bytesU56At(chunk, vlo0))) &&
						alTruthy(visNospWord7P(tail7))) {
						return alSub(chunk, vlo0, nel)
					} else if ((vl > 0) && (vl <= 7) && alTruthy(hasT7) && alTruthy(visNospWord7P(tail7))) {
						return alSub(chunk, vlo0, nel)
					} else {
						return memoExtractSlow(chunk, vlo0, nel)
					}
				}()
				if (val == nil) {
					st, nreq, nhdrs, nmemo := tryDeltaStep(chunk, wire, req, hdrs, key)
					if ((st == 2) && (!(nmemo == nil))) {
						return connServeDeltaEnter(
							fd,
							handler,
							cfg,
							remReqs,
							chunk,
							nreq,
							nhdrs,
							nmemo,
							headP,
							want,
							rdTmo,
							wrTmo,
							cache,
							cwire,
							cwlen,
							cresp,
						)
					} else {
						return connServeLoop(
							fd,
							chunk,
							0,
							handler,
							cfg,
							remReqs,
							cache,
							makePrevReq(func() any { if (0 == 1) { return alSym("req") }; return req }(), wire),
						)
					}
				} else {
					nhdrs := alPut(hdrs, key, val)
					nreq := alPut(req, alSym(":headers"), func() any { if (0 == 1) { return req[alSym(":headers")] }; return nhdrs }())
					resp := handler(func() any { if (0 == 1) { return alSym("req") }; return nreq }())
					if ((!(cresp == nil)) && alEq(resp, cresp)) {
						__xar_t18_tmp697 := __acr_rt_tcp_write(fd, cwire, wrTmo)
						if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
							return alSym("done")
						} else {
							nw := __xar_t18_tmp697
							if (nw == cwlen) {
								return connServeMemo(
									fd,
									handler,
									cfg,
									alWrap((remReqs - 1)),
									wire,
									wlen,
									wtail7,
									req,
									hdrs,
									pre,
									suf,
									vlo0,
									suflen,
									key,
									headP,
									want,
									rdTmo,
									wrTmo,
									cache,
									cwire,
									cwlen,
									cresp,
								)
							} else {
								return alSym("done")
							}
						}
					} else {
						__xar_t18_tmp697 := serveKeepAliveMiss(fd, resp, headP, wrTmo, cache)
						if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
							return alSym("done")
						} else {
							nc := __xar_t18_tmp697
							return connServeMemo(
								fd,
								handler,
								cfg,
								alWrap((remReqs - 1)),
								wire,
								wlen,
								wtail7,
								req,
								hdrs,
								pre,
								suf,
								vlo0,
								suflen,
								key,
								headP,
								want,
								rdTmo,
								wrTmo,
								nc,
								alAt(nc, 3),
								alAt(nc, 4),
								func() any { if alEq(headP, alAt(nc, 5)) { return alAt(nc, 7) }; return nil }(),
							)
						}
					}
				}
			}
		}
	}
}

// Direct keep-alive loop for byte-identical GET/HEAD requests; promotes to conn-serve-memo on a single non-framing
// header delta, or falls back to conn-serve-loop on any other frame without opening an arena around user handlers.
// local
// !caps: (!io !actors !e)
func connServeExact[V any, U any, R any](fd int64, handler func(HttpReq) map[AlSym]V, cfg Httpcfg, remReqs int64, wire string, wlen int64, req map[AlSym]U, hdrs Httpheaders, headP bool, want int64, rdTmo int64, wrTmo int64, cache WireCache, cwire string, cwlen int64, cresp R) AlSym {
	chunk := __acr_rt_tcp_read(fd, want, rdTmo)
	if (!stringp(chunk)) {
		return alSym("timeout")
	} else {
		cn := alLen(chunk)
		if (cn == 0) {
			return alSym("eof")
		} else if (remReqs <= 1) {
			return connServeLoop(
				fd,
				chunk,
				0,
				handler,
				cfg,
				remReqs,
				cache,
				makePrevReq(func() any { if (0 == 1) { return alSym("req") }; return req }(), wire),
			)
		} else if ((!(cn == wlen)) || (!(alTruthy(stringEqAt(chunk, 0, wire))))) {
			st, nreq, nhdrs, nmemo := tryDeltaStep(chunk, wire, req, hdrs, "")
			if ((st == 2) && (!(nmemo == nil))) {
				return connServeDeltaEnter(
					fd,
					handler,
					cfg,
					remReqs,
					chunk,
					nreq,
					nhdrs,
					nmemo,
					headP,
					want,
					rdTmo,
					wrTmo,
					cache,
					cwire,
					cwlen,
					cresp,
				)
			} else {
				return connServeLoop(
					fd,
					chunk,
					0,
					handler,
					cfg,
					remReqs,
					cache,
					makePrevReq(func() any { if (0 == 1) { return alSym("req") }; return req }(), wire),
				)
			}
		} else {
			resp := handler(func() any { if (0 == 1) { return alSym("req") }; return req }())
			if ((!(cresp == nil)) && alEq(resp, cresp)) {
				__xar_t18_tmp697 := __acr_rt_tcp_write(fd, cwire, wrTmo)
				if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
					return alSym("done")
				} else {
					nw := __xar_t18_tmp697
					if (nw == cwlen) {
						return connServeExact(
							fd,
							handler,
							cfg,
							alWrap((remReqs - 1)),
							wire,
							wlen,
							req,
							hdrs,
							headP,
							want,
							rdTmo,
							wrTmo,
							cache,
							cwire,
							cwlen,
							cresp,
						)
					} else {
						return alSym("done")
					}
				}
			} else {
				__xar_t18_tmp697 := serveKeepAliveMiss(fd, resp, headP, wrTmo, cache)
				if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
					return alSym("done")
				} else {
					nc := __xar_t18_tmp697
					return connServeExact(
						fd,
						handler,
						cfg,
						alWrap((remReqs - 1)),
						wire,
						wlen,
						req,
						hdrs,
						headP,
						want,
						rdTmo,
						wrTmo,
						nc,
						alAt(nc, 3),
						alAt(nc, 4),
						func() any { if alEq(headP, alAt(nc, 5)) { return alAt(nc, 7) }; return nil }(),
					)
				}
			}
		}
	}
}

// Serves sequential requests, retaining an unread pipeline suffix via its cursor. prev is the previous parse
// on the connection, the template of the next request record (no-prev-req before the first).
// local
// !caps: (!io !actors !e)
func connServeLoop[V any](fd int64, buf string, start int64, handler func(HttpReq) map[AlSym]V, cfg Httpcfg, remReqs int64, cache WireCache, prev Tcpreq) AlSym {
	if (remReqs <= 0) {
		return alSym("max-requests")
	} else {
		__xar_t18_tmp697 := cfg
		if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697) &&
			func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":read-timeout-ms")) &&
			func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":write-timeout-ms")) &&
			func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":max-header-bytes")) &&
			func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":max-body-bytes"))) {
			rdTmo := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":read-timeout-ms"))
			wrTmo := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":write-timeout-ms"))
			maxHdr := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":max-header-bytes"))
			maxBody := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":max-body-bytes"))
			rr := readHttpRequestFrom(fd, buf, start, rdTmo, maxHdr, maxBody, wrTmo, prev)
			req0 := alAt(rr, 2)
			if ((!(alEq(alAt(rr, 0), alSym("ok")))) || (req0 == nil)) {
				tag := alAt(rr, 0)
				if alEq(tag, alSym("too-large")) {
					writeHttpResponse(fd, acrHttpText(431, "Request Header Fields Too Large"), nil, wrTmo, nil)
				} else if alEq(tag, alSym("body-too-large")) {
					writeHttpResponse(fd, acrHttpText(413, "Content Too Large"), nil, wrTmo, nil)
				} else if alEq(tag, alSym("bad-request")) {
					writeHttpResponse(fd, acrHttpText(400, "Bad Request"), nil, wrTmo, nil)
				} else {
					_ = nil
				}
				return tag
			} else {
				__xar_t18_tmp697_2 := req0
				if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697_2) &&
					func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697_2, alSym(":keep-alive")) &&
					func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697_2, alSym(":method")) &&
					func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697_2, alSym(":headers"))) {
					reqKa := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697_2, alSym(":keep-alive"))
					method := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697_2, alSym(":method"))
					hdrs := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697_2, alSym(":headers"))
					nextBuf := alAt(rr, 3)
					nextStart := alAt(rr, 4)
					ka := alAnd(reqKa, func() any { return (remReqs > 1) })
					req := func() any { if alEq(reqKa, ka) { return req0 }; return alPut(req0, alSym(":keep-alive"), ka) }()
					headP := alEqual(method, "HEAD")
					if (!alTruthy(ka)) {
						serveTcpRequest(fd, handler, req, nil, headP, wrTmo)
						return alSym("done")
					} else {
						__xar_t18_tmp697_3 := serveKeepAlive(fd, handler, req, headP, wrTmo, cache)
						if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697_3) {
							return alSym("done")
						} else {
							next := __xar_t18_tmp697_3
							if alTruthy(alAt(rr, 5)) {
								lim := alWrap((maxHdr + 4))
								return connServeExact(
									fd,
									handler,
									cfg,
									alWrap((remReqs - 1)),
									nextBuf,
									alLen(nextBuf),
									req,
									hdrs,
									headP,
									func() any { if (lim < 4096) { return lim }; return 4096 }(),
									rdTmo,
									wrTmo,
									next,
									alAt(next, 3),
									alAt(next, 4),
									func() any { if alEq(headP, alAt(next, 5)) { return alAt(next, 7) }; return nil }(),
								)
							} else {
								return connServeLoop(fd, nextBuf, nextStart, handler, cfg, alWrap((remReqs - 1)), next, rr)
							}
						}
					}
				} else {
					panic("Match failure")
				}
			}
		} else {
			panic("Match failure")
		}
	}
}

// RFC 9112 9.6: closing a socket that still holds unread input makes the kernel reset the connection, which drops
// response bytes still queued for the client. Wait up to first-ms for input (0 only takes what is pending); once
// some arrives, discard input until the client closes or goes quiet for 100 ms (1 s at most) so the caller's close
// is graceful. Returns nil only when that budget ran out.
// local
// !caps: !io
func lingerDrain(fd int64, firstMs int64) bool {
	first := net.acrTcpReadOpt(fd, 65536, firstMs)
	if ((first == nil) || (alLen(first) == 0)) {
		return true
	} else {
		return lingerDrainLoop(fd, alWrap((sysTimeNs() + 1000000000)))
	}
}

// Discard input in 64 KiB reads until EOF, an error, a 100 ms lull or deadline-ns.
// local
// !caps: !io
func lingerDrainLoop(fd int64, deadlineNs int64) bool {
	leftMs := alWrap(alDiv(alWrap((deadlineNs - sysTimeNs())), 1000000))
	if (leftMs <= 0) {
		return nil
	} else {
		chunk := net.acrTcpReadOpt(fd, 65536, func() any { if (leftMs < 100) { return leftMs }; return 100 }())
		if ((chunk == nil) || (alLen(chunk) == 0)) {
			return true
		} else {
			return lingerDrainLoop(fd, deadlineNs)
		}
	}
}

// Per-connection green actor: serves requests, closes fd cleanly (lingering briefly on early error rejections
// per RFC 9112 9.6 so in-flight client writes do not provoke a TCP RST that drops the 400/413/431 response),
// and notifies reaper before exiting.
// local
// !caps: (!io !actors !e)
func connActor[V any](fd int64, handler func(HttpReq) map[AlSym]V, cfg Httpcfg, reaper AlPid[HttpReaperMsg]) AlSym {
	{
		tag := connServeLoop(
			fd,
			"",
			0,
			handler,
			cfg,
			alGet(cfg, alSym(":max-keep-alive-requests")),
			emptyWireCache(),
			noPrevReq(),
		)
		if (alEq(tag, alSym("eof")) || alEq(tag, alSym("eof-partial"))) {
			_ = nil
		} else if (alEq(tag, alSym("too-large")) ||
			alEq(tag, alSym("body-too-large")) ||
			alEq(tag, alSym("bad-request"))) {
			lingerDrain(fd, 20)
		} else {
			lingerDrain(fd, 0)
		}
	}
	net.acrTcpClose(fd)
	send(reaper, alCons(alSym("closed"), alCons(self(), nil)))
	return alSym("ok")
}

// Close every active connection socket (when fd >= 0) and forcefully kill its actor during server shutdown.
// local
// !caps: (!io !actors)
func reaperKillAll[M any](active map[AlPid[M]]int64, pids []AlPid[M]) bool {
	if (pids == nil) {
		return true
	} else {
		cpid := alHead(pids)
		cfd := active[cpid]
		if (cfd >= 0) {
			net.acrTcpClose(cfd)
		}
		sup.exitActor(cpid, alSym("kill"))
		return reaperKillAll(active, alTail(pids))
	}
}

// Wait for 'down from every killed plain-HTTP connection actor (or deadline), closing any late accepted sockets.
// local
// !caps: (!io !actors)
func reaperAwaitDowns(active map[AlPid[HttpConnMsg]]int64, deadlineNs int64) bool {
	if (alLen(active) == 0) {
		return true
	} else {
		remMs := alDiv((deadlineNs - sysTimeNs()), 1000000)
		if (remMs <= 0) {
			return nil
		} else {
			__xar_t18_tmp697 := recvTimeout(remMs)
			if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
				return nil
			} else {
				got := __xar_t18_tmp697
				msg := alTail(got)
				if (pairp(msg) && alEq(alHead(msg), alSym("down"))) {
					cpid := nth(1, msg)
					return reaperAwaitDowns(
						func() any { if (alTruthy(pidp(cpid)) && alHas(active, cpid)) { return alDel(active, cpid) }; return active }(),
						deadlineNs,
					)
				} else if (numberp(msg) && (!f64p(msg))) {
					net.acrTcpClose(msg)
					return reaperAwaitDowns(active, deadlineNs)
				} else if (pairp(msg) && alEq(alHead(msg), alSym("accept"))) {
					net.acrTcpClose(nth(1, msg))
					return reaperAwaitDowns(active, deadlineNs)
				} else {
					return reaperAwaitDowns(active, deadlineNs)
				}
			}
		}
	}
}

// Ends a reaper drain: in their original order, every request set aside while draining is re-queued, except
// that a concurrent stop's own drain request is answered at once (this drain has just covered it).
// local
// !caps: !actors
func reaperDrainFinish[H any](held []H) bool {
	if (held == nil) {
		return true
	} else {
		msg := func() any { if (0 == 1) { return alSym("held") }; return alHead(held) }()
		if (pairp(msg) && alEq(alHead(msg), alSym("drain"))) {
			send(nth(2, msg), []any{alSym("reaper-drained"), self()})
		} else {
			send(self(), msg)
		}
		return reaperDrainFinish(alTail(held))
	}
}

// Stop-time drain of a plain or HTTPS reaper (acr-http-stop): until pending distinct acceptors have reported
// 'drained (each after handing over its last accepted fd; acked lists them, so a repeated report never counts
// twice) or deadline-ns passes, every accepted socket still arriving is closed instead of served, and connection
// exits are tracked as usual. Other requests are set aside for reaper-drain-finish.
// Returns the updated active map.
// local
// !caps: (!io !actors)
func reaperDrain[M any, A any, H any](active map[AlPid[M]]int64, pending int64, acked []A, deadlineNs int64, held []H) map[AlPid[M]]int64 {
	remMs := alDiv((deadlineNs - sysTimeNs()), 1000000)
	if ((pending <= 0) || (remMs <= 0)) {
		reaperDrainFinish(reverse(held))
		return active
	} else {
		got := recvTimeout(remMs)
		if (got == nil) {
			reaperDrainFinish(reverse(held))
			return active
		} else {
			msg := alTail(got)
			if (numberp(msg) && (!f64p(msg))) {
				net.acrTcpClose(msg)
				return reaperDrain(active, pending, acked, deadlineNs, held)
			} else if (pairp(msg) && (alEq(alHead(msg), alSym("accept")) || alEq(alHead(msg), alSym("accept-fd")))) {
				net.acrTcpClose(nth(1, msg))
				return reaperDrain(active, pending, acked, deadlineNs, held)
			} else if (pairp(msg) && alEq(alHead(msg), alSym("drained"))) {
				from := nth(1, msg)
				if alTruthy(member(from, acked)) {
					return reaperDrain(active, pending, acked, deadlineNs, held)
				} else {
					return reaperDrain(active, alWrap((pending - 1)), alCons(from, acked), deadlineNs, held)
				}
			} else if (pairp(msg) && alEq(alHead(msg), alSym("closed"))) {
				cpid := nth(1, msg)
				return reaperDrain(
					func() any { if alHas(active, cpid) { return alDel(active, cpid) }; return active }(),
					pending,
					acked,
					deadlineNs,
					held,
				)
			} else if (pairp(msg) && alEq(alHead(msg), alSym("down"))) {
				cpid := nth(1, msg)
				if alHas(active, cpid) {
					cfd := active[cpid]
					if ((!(alEq(nth(2, msg), alSym("normal")))) && (cfd >= 0)) {
						net.acrTcpClose(cfd)
					}
					return reaperDrain(alDel(active, cpid), pending, acked, deadlineNs, held)
				} else {
					return reaperDrain(active, pending, acked, deadlineNs, held)
				}
			} else {
				return reaperDrain(active, pending, acked, deadlineNs, alCons(msg, held))
			}
		}
	}
}

// Waits for the acceptor drain only once per reaper.
// local
// !caps: (!io !actors)
func reaperStartDrain(active map[AlPid[HttpConnMsg]]int64, n int64, drained bool) map[AlPid[HttpConnMsg]]int64 {
	if alTruthy(drained) {
		return active
	} else {
		return reaperDrain(active, n, nil, (sysTimeNs() + 3000000000), nil)
	}
}

// Spawns connection actors and closes their sockets if they crash.
// local
// !caps: (!io !actors !e)
func connReaperLoop[V any](handler func(HttpReq) map[AlSym]V, cfg Httpcfg, reaperSelf AlPid[HttpReaperMsg], active map[AlPid[HttpConnMsg]]int64, drained bool) AlSym {
	msg := recv()
	if ((numberp(msg) && (!f64p(msg))) || (pairp(msg) && alEq(alHead(msg), alSym("accept")))) {
		cfd := func() any { if pairp(msg) { return nth(1, msg) }; return msg }()
		if alTruthy(drained) {
			net.acrTcpClose(cfd)
			return connReaperLoop(handler, cfg, reaperSelf, active, true)
		} else {
			cpid := spawn(
				func() any {
					return connActor(cfd, handler, cfg, reaperSelf)
				},
				nil,
			)
			monitor(cpid)
			return connReaperLoop(handler, cfg, reaperSelf, alPut(active, cpid, cfd), nil)
		}
	} else if (pairp(msg) && alEq(alHead(msg), alSym("closed"))) {
		cpid := nth(1, msg)
		nextActive := func() any { if alHas(active, cpid) { return alDel(active, cpid) }; return active }()
		return connReaperLoop(handler, cfg, reaperSelf, nextActive, drained)
	} else if (pairp(msg) && alEq(alHead(msg), alSym("down"))) {
		cpid := nth(1, msg)
		reason := nth(2, msg)
		if alHas(active, cpid) {
			if (!(alEq(reason, alSym("normal")))) {
				net.acrTcpClose(active[cpid])
			}
			return connReaperLoop(handler, cfg, reaperSelf, alDel(active, cpid), drained)
		} else {
			return connReaperLoop(handler, cfg, reaperSelf, active, drained)
		}
	} else if (pairp(msg) && alEq(alHead(msg), alSym("drain"))) {
		next := reaperStartDrain(active, nth(1, msg), drained)
		send(nth(2, msg), []any{alSym("reaper-drained"), reaperSelf})
		return connReaperLoop(handler, cfg, reaperSelf, next, true)
	} else if (pairp(msg) && alEq(alHead(msg), alSym("stop"))) {
		reaperKillAll(active, mapKeys(active))
		reaperAwaitDowns(active, (sysTimeNs() + 2000000000))
		send(nth(1, msg), []any{alSym("reaper-stopped"), reaperSelf})
		return alSym("stopped")
	} else {
		return connReaperLoop(handler, cfg, reaperSelf, active, drained)
	}
}

// True once listener handle lfd has been closed (acr-http-stop closes every listener before its acceptors drain).
// A zero-byte read only borrows the handle, never touching the socket: "" while it is open, nil once closed.
// local
// !caps: !io
func listenerClosedP(lfd int64) bool {
	return (net.acrTcpReadOpt(lfd, 0, 0) == nil)
}

// A drained acceptor holds no socket and only waits for the supervisor to terminate it.
// local
// !caps: !actors
func acceptorPark() AlSym {
	_m := recv()
	return acceptorPark()
}

// Supervised TCP accept loop forwarding each accepted client fd to the connection reaper. It drains on its own
// once its listener is closed: every fd it accepted has then been handed over, so it reports (drained self) to
// the reaper behind its last fd and parks, and the supervisor's stop never kills it while it holds a socket.
// local
// !caps: (!io !actors)
func acceptLoopActor(lfd int64, reaper AlPid[HttpReaperMsg], pollMs int64) AlSym {
	__xar_t18_tmp697 := net.acrTcpAcceptOpt(lfd, pollMs)
	if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
		if alTruthy(listenerClosedP(lfd)) {
			send(reaper, alCons(alSym("drained"), alCons(self(), nil)))
			return acceptorPark()
		} else {
			return acceptLoopActor(lfd, reaper, pollMs)
		}
	} else {
		cfd := __xar_t18_tmp697
		send(reaper, cfd)
		return acceptLoopActor(lfd, reaper, pollMs)
	}
}

// Closes every listener acquired by this server, including partial groups on bind failure.
// local
// !caps: !io
func closeHttpListeners(listeners []int64) bool {
	if (listeners == nil) {
		return true
	} else {
		net.acrTcpClose(alHead(listeners))
		return closeHttpListeners(alTail(listeners))
	}
}

// Binds the rest of a reuseport group to the first socket's address and actual port.
// local
// !caps: !io
func bindHttpListeners(port int64, remaining int64, listeners []int64) []int64 {
	if (remaining <= 0) {
		return reverse(listeners)
	} else {
		__xar_t18_tmp697 := net.acrTcpListenReuseportOpt(port)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
			closeHttpListeners(listeners)
			return nil
		} else {
			lp := __xar_t18_tmp697
			return bindHttpListeners(port, alWrap((remaining - 1)), alCons(alHead(lp), listeners))
		}
	}
}

// Repeats a shared listener for concurrent accept actors without binding the port again.
// local
func httpSharedListeners(fd int64, n int64) []int64 {
	if (n <= 0) {
		return nil
	} else {
		return alCons(fd, httpSharedListeners(fd, alWrap((n - 1))))
	}
}

// Builds supervisor specs for all listeners so shutdown covers the entire group; each listener child gets a
// distinct id (http-listener-<i>) because the supervisor rejects duplicate child ids.
// Each spec carries the listener's accept-actor thunk, so the supervisor starts it statically.
// local
// !caps: (!io !actors !e)
func httpListenerSpecs(listeners []int64, reaper AlPid[HttpReaperMsg], pollMs int64, idx int64) []any {
	result := func() []any {
		if (listeners == nil) {
			return nil
		} else {
			return alCons(sup.acrChildSpec(
				alSym(alCat("http-listener-", alStr(idx))),
				func() any {
					return acceptLoopActor(alHead(listeners), reaper, pollMs)
				},
			), httpListenerSpecs(alTail(listeners), reaper, pollMs, alWrap((idx + 1))))
		}
	}()
	alAssert(alTruthy(sup.childspec(sym, sym, Bange)), "ensures")
	return result
}

// Build an HttpCfg record from optional startup options.
// local
func buildHttpCfg(opts *HttpStartOpts) Httpcfg {
	__xar_t18_tmp697 := opts
	if (__xar_t18_tmp697 == nil) {
		return map[any]any{
			alSym(":read-timeout-ms"): 15000,
			alSym(":write-timeout-ms"): 15000,
			alSym(":max-header-bytes"): 65536,
			alSym(":max-body-bytes"): 16777216,
			alSym(":max-keep-alive-requests"): 1000,
		}
	} else if func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697) {
		__xar_t18_tmp698 := alNarrow[int64](func() any { if func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":read-timeout-ms")) { return func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":read-timeout-ms")) }; return 15000 }())
		__xar_t18_tmp699 := alNarrow[int64](func() any { if func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":write-timeout-ms")) { return func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":write-timeout-ms")) }; return 15000 }())
		__xar_t18_tmp700 := alNarrow[int64](func() any { if func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":max-header-bytes")) { return func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":max-header-bytes")) }; return 65536 }())
		__xar_t18_tmp701 := alNarrow[int64](func() any { if func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":max-body-bytes")) { return func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":max-body-bytes")) }; return 16777216 }())
		__xar_t18_tmp702 := alNarrow[int64](func() any { if func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":max-keep-alive-requests")) { return func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":max-keep-alive-requests")) }; return 1000 }())
		rd := __xar_t18_tmp698
		wr := __xar_t18_tmp699
		mh := __xar_t18_tmp700
		mb := __xar_t18_tmp701
		mk := __xar_t18_tmp702
		return map[any]any{
			alSym(":read-timeout-ms"): rd,
			alSym(":write-timeout-ms"): wr,
			alSym(":max-header-bytes"): mh,
			alSym(":max-body-bytes"): mb,
			alSym(":max-keep-alive-requests"): mk,
		}
	} else {
		panic("Match failure")
	}
}

// Acquires all listeners before starting actors, returning nil if any bind fails.
// local
// !caps: (!io !actors !e)
func httpStartImpl[V any](port int64, handler func(HttpReq) map[AlSym]V, opts *HttpStartOpts, n int64, reuseport bool) *HttpServerHandle {
	__xar_t18_tmp697 := func() any { if alTruthy(reuseport) { return net.acrTcpListenReuseportOpt(port) }; return net.acrTcpListenOpt(port) }()
	if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
		return nil
	} else {
		lp := __xar_t18_tmp697
		lfd := alHead(lp)
		boundPort := alTail(lp)
		listeners := func() any {
			if alTruthy(reuseport) {
				return bindHttpListeners(
					func() any { if (port < 0) { return alWrap((0 - boundPort)) }; return boundPort }(),
					alWrap((n - 1)),
					[]any{lfd},
				)
			} else {
				return []any{lfd}
			}
		}()
		acceptListeners := func() any { if alTruthy(reuseport) { return listeners }; return httpSharedListeners(lfd, n) }()
		if (listeners == nil) {
			return nil
		} else {
			cfg := buildHttpCfg(opts)
			pollMs := func() any {
				__xar_t18_tmp697_2 := opts
				if func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697_2) {
					__xar_t18_tmp698 := alNarrow[int64](func() any { if func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697_2, alSym(":accept-poll-ms")) { return func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697_2, alSym(":accept-poll-ms")) }; return 200 }())
					p := __xar_t18_tmp698
					return p
				} else {
					return 200
				}
			}()
			var reaper AlPid[HttpReaperMsg] = spawn(
				func() any {
					return connReaperLoop(handler, cfg, self(), map[any]any{}, nil)
				},
				nil,
			)
			specs := httpListenerSpecs(acceptListeners, reaper, pollMs, 0)
			supPid := sup.startSupervisorTypedOpts(alSym("one-for-one"), specs, 100, 60)
			handle := map[any]any{
				alSym(":lfd"): lfd,
				alSym(":listeners"): listeners,
				alSym(":port"): boundPort,
				alSym(":sup"): supPid,
				alSym(":reaper"): reaper,
				alSym(":acceptors"): alLen(acceptListeners),
			}
			__xar_msg := alRecvTimeout(5000) // recv-match
			if __xar_msg == nil {
				acrHttpStop(handle)
				return nil
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if (alIsPair(__xar_m) &&
					(alHead(__xar_m) == alSym("sup-ready")) &&
					(alIsPair(alTail(__xar_m)) &&
						(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
					p := alHead(alTail(__xar_m))
					_ = p
					if alEqual(p, supPid) {
						return handle
					}
				}
				panic("non-exhaustive")
			}
		}
	}
}

// Starts an exclusive HTTP server with concurrent acceptors sharing one listener by default.
// :reuseport t explicitly permits kernel port sharing; :acceptors sets the count (1..16).
// !caps: (!io !actors !e)
func acrHttpStart[V any](port int64, handler func(HttpReq) map[AlSym]V, opts *HttpStartOpts) *HttpServerHandle {
	defN := func() any { if (port < 0) { return 1 }; return 4 }()
	__xar_t18_tmp697 := opts
	if (__xar_t18_tmp697 == nil) {
		return httpStartImpl(port, handler, opts, defN, nil)
	} else if func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697) {
		__xar_t18_tmp698 := alNarrow[int64](func() any { if func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":acceptors")) { return func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":acceptors")) }; return defN }())
		__xar_t18_tmp699 := func() any { if func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":reuseport")) { return func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":reuseport")) }; return nil }()
		n := __xar_t18_tmp698
		reuseport := __xar_t18_tmp699
		return httpStartImpl(
			port,
			handler,
			opts,
			func() any { if (n < 1) { return 1 }; return func() any { if (n > 16) { return 16 }; return n }() }(),
			reuseport,
		)
	} else {
		panic("Match failure")
	}
}

// Starts a green-actor HTTP/1.1 server on port with default options, returning a server handle record.
// !caps: (!io !actors !e)
func acrHttpListen[V any](port int64, handler func(HttpReq) map[AlSym]V) *HttpServerHandle {
	return acrHttpStart(port, handler, map[any]any{})
}

// Alias for acr-http-listen starting a green-actor HTTP/1.1 server on port with default options.
// !caps: (!io !actors !e)
func acrHttpServe[V any](port int64, handler func(HttpReq) map[AlSym]V) *HttpServerHandle {
	return acrHttpStart(port, handler, map[any]any{})
}

// Returns the bound TCP port number of a running HTTP server handle.
func acrHttpPort(handle *HttpServerHandle) int64 {
	__xar_t18_tmp697 := handle
	if (__xar_t18_tmp697 == nil) {
		panic("acr-http-port: nil server handle")
	} else if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":port"))) {
		port := alNarrow[int64](func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":port")))
		return port
	} else {
		panic("Match failure")
	}
}

// Consumes one queued (tag from) acknowledgement if present so stop leaves no stale replies in the caller mailbox.
// local
// !caps: !actors
func stopDrainReply[P any](tag AlSym, from P) bool {
	__xar_msg := alRecvTimeout(0) // recv-match
	if __xar_msg == nil {
		return nil
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if (alIsPair(__xar_m) && (alIsPair(alTail(__xar_m)) && (alTail(alTail(__xar_m)) == nil))) {
			k := alHead(__xar_m)
			_ = k
			pid := alHead(alTail(__xar_m))
			_ = pid
			if (alEq(k, tag) && alEqual(pid, from)) {
				return true
			}
		}
		panic("non-exhaustive")
	}
}

// Awaits the monitored child rather than its optional protocol acknowledgement.
// local
// !caps: !actors
func stopAwaitDown[P any](child P) bool {
	__xar_msg := alRecvTimeout(5000) // recv-match
	if __xar_msg == nil {
		return nil
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if (alIsPair(__xar_m) &&
			(alHead(__xar_m) == alSym("down")) &&
			(alIsPair(alTail(__xar_m)) &&
				(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
			pid := alHead(alTail(__xar_m))
			_ = pid
			if alEqual(pid, child) {
				return true
			}
		}
		panic("non-exhaustive")
	}
}

// Drain accepts before shutdown, then monitor both children so concurrent or repeated stops do not wait on timeouts.
// !caps: (!io !actors)
func acrHttpStop(handle *HttpServerHandle) bool {
	__xar_t18_tmp697 := handle
	if (__xar_t18_tmp697 == nil) {
		return nil
	} else if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":sup")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":lfd")) &&
		func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":reaper"))) {
		__xar_t18_tmp698 := alNarrow[int64](func() any { if func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":acceptors")) { return func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":acceptors")) }; return 1 }())
		supPid := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":sup"))
		lfd := alNarrow[int64](func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":lfd")))
		reaper := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":reaper"))
		acceptors := __xar_t18_tmp698
		var me AlPid[sup.Supnotice] = self()
		monitor(reaper)
		send(reaper, alCons(alSym("drain"), alCons(acceptors, alCons(me, nil))))
		{
			__xar_t18_tmp697_2 := handle
			if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697_2) &&
				func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697_2, alSym(":listeners"))) {
				ls := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697_2, alSym(":listeners"))
				closeHttpListeners(ls)
			} else {
				net.acrTcpClose(lfd)
			}
		}
		reaperDead := func() any {
			__xar_msg := alRecvTimeout(5000) // recv-match
			if __xar_msg == nil {
				return nil
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if (alIsPair(__xar_m) &&
					(alHead(__xar_m) == alSym("reaper-drained")) &&
					(alIsPair(alTail(__xar_m)) && (alTail(alTail(__xar_m)) == nil))) {
					p := alHead(alTail(__xar_m))
					_ = p
					if alEqual(p, reaper) {
						return nil
					}
				}
				if (alIsPair(__xar_m) &&
					(alHead(__xar_m) == alSym("down")) &&
					(alIsPair(alTail(__xar_m)) &&
						(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
					p := alHead(alTail(__xar_m))
					_ = p
					if alEqual(p, reaper) {
						return true
					}
				}
				return nil
			}
		}()
		monitor(supPid)
		send(supPid, alCons(alSym("stop"), alCons(me, nil)))
		stopAwaitDown(supPid)
		stopDrainReply(alSym("sup-stopped"), supPid)
		if alTruthy(reaperDead) {
			_ = nil
		} else {
			send(reaper, alCons(alSym("stop"), alCons(me, nil)))
			stopAwaitDown(reaper)
			stopDrainReply(alSym("reaper-stopped"), reaper)
		}
		stopDrainReply(alSym("reaper-drained"), reaper)
		return true
	} else {
		panic("Match failure")
	}
}

// Upgrade a parsed HTTPS request into HttpReq with its effective keep-alive flag and TLS gate binding.
// local
func httpsBindReq(req HttpReq, ka bool, owner AlPid[TlsGateAns], gate AlPid[TlsGateCmd], epoch int64) HttpReq {
	r1 := func() any { if alEq(alNarrow[bool](alGet(req, alSym(":keep-alive"))), ka) { return req }; return alPut(req, alSym(":keep-alive"), ka) }()
	return alNarrow[HttpReq](alPut(alPut(alPut(r1, alSym(":tls-owner"), owner), alSym(":tls-gate"), gate), alSym(":tls-epoch"), epoch))
}

// Serves sequential keep-alive requests over one TLS 1.3 connection, closing each request's epoch at the
// connection's TLS gate (spawned with the first request) before writing: its own state only on 'free, the
// gate's final state on 'done, nothing otherwise. Returns the TLSConnection for close_notify, or nil.
// local
// !caps: (!io !actors !e)
func httpsConnServeLoop[V any](conn tls.Tlsconnection, buf string, handler func(HttpReq) map[AlSym]V, cfg Httpcfg, remReqs int64, gate0 *AlPid[TlsGateCmd], epoch int64) *tls.Tlsconnection {
	if (remReqs <= 0) {
		return conn
	} else {
		rr := tlsReadHttpRequest(conn, buf, cfg)
		req0 := alAt(rr, 2)
		c1 := alAt(rr, 4)
		if ((!(alEq(alAt(rr, 0), alSym("ok")))) || (req0 == nil)) {
			tag := alAt(rr, 0)
			if alEq(tag, alSym("too-large")) {
				return tlsWriteHttpResponse(c1, acrHttpText(431, "Request Header Fields Too Large"), nil, nil)
			} else if alEq(tag, alSym("body-too-large")) {
				return tlsWriteHttpResponse(c1, acrHttpText(413, "Content Too Large"), nil, nil)
			} else if alEq(tag, alSym("bad-request")) {
				return tlsWriteHttpResponse(c1, acrHttpText(400, "Bad Request"), nil, nil)
			} else {
				return c1
			}
		} else {
			__xar_t18_tmp697 := req0
			if (func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697) &&
				func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":keep-alive")) &&
				func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":method"))) {
				reqKa := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":keep-alive"))
				method := func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":method"))
				var me AlPid[TlsGateAns] = self()
				gate := func() any {
					__xar_t18_tmp697_2 := gate0
					if (__xar_t18_tmp697_2 == nil) {
						return tlsGateSpawn(me)
					} else {
						g := (*__xar_t18_tmp697_2)
						return g
					}
				}()
				nextBuf := alAt(rr, 3)
				ka := alAnd(reqKa, func() any { return (remReqs > 1) })
				req := httpsBindReq(req0, ka, me, gate, epoch)
				headP := alEqual(method, "HEAD")
				resp := handler(req)
				tmo := alGet(cfg, alSym(":write-timeout-ms"))
				nonce := sysTimeNs()
				closed := tlsGateRequest(
					gate,
					TlsGateClose{ReplyTo: me, Epoch: epoch, Nonce: nonce},
					epoch,
					nonce,
					func() any { if (tmo > 0) { return tmo }; return 15000 }(),
					tlsConnFd(c1),
				)
				outcome := alAt(closed, 0)
				if alEq(outcome, alSym("done")) {
					__xar_t18_tmp697_2 := alAt(closed, 1)
					if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697_2) {
						return nil
					} else {
						cf := __xar_t18_tmp697_2
						if (alTruthy(ka) &&
							alTruthy(alAt(closed, 2)) &&
							mapp(resp) &&
							alHas(resp, alSym(":streamed")) &&
							(!(alGet(resp, alSym(":streamed")) == nil)) &&
							alHas(resp, alSym(":keep-alive")) &&
							(!(alGet(resp, alSym(":keep-alive")) == nil))) {
							return httpsConnServeLoop(cf, nextBuf, handler, cfg, alWrap((remReqs - 1)), gate, alWrap((epoch + 1)))
						} else {
							return cf
						}
					}
				} else if (!(alEq(outcome, alSym("free")))) {
					return nil
				} else if (!mapp(resp)) {
					return tlsWriteHttpResponse(c1, acrHttpText(500, "Invalid Handler Response"), nil, nil)
				} else if (alHas(resp, alSym(":streamed")) && (!(alGet(resp, alSym(":streamed")) == nil))) {
					return nil
				} else {
					s0 := func() any { if alHas(resp, alSym(":status")) { return alGet(resp, alSym(":status")) }; return 200 }()
					status := func() any { if (alTruthy(fixnump(s0)) && (s0 >= 100) && (s0 <= 999)) { return s0 }; return 200 }()
					h0 := func() any { if alHas(resp, alSym(":headers")) { return alGet(resp, alSym(":headers")) }; return nil }()
					hdrs := func() any { if mapp(h0) { return coerceRespHdrs(h0) }; return map[any]any{} }()
					b0 := func() any { if alHas(resp, alSym(":body")) { return alGet(resp, alSym(":body")) }; return "" }()
					body := func() any { if stringp(b0) { return b0 }; return "" }()
					ka2 := alAnd(
						ka,
						func() any {
							return ((!alTruthy(statusInterimP(status))) && (!alTruthy(hdrsClosesConnP(hdrs))))
						},
					)
					__xar_t18_tmp697_2 := tlsWriteHttpResponseParts(c1, status, hdrs, body, ka2, headP)
					if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697_2) {
						return nil
					} else {
						c2 := __xar_t18_tmp697_2
						if alTruthy(ka2) {
							return httpsConnServeLoop(c2, nextBuf, handler, cfg, alWrap((remReqs - 1)), gate, alWrap((epoch + 1)))
						} else {
							return c2
						}
					}
				}
			} else {
				panic("Match failure")
			}
		}
	}
}

// Per-connection green actor for HTTPS: runs the TLS 1.3 handshake on the raw socket the reaper
// already tracks (so one slow or idle client blocks only itself, never the accept loop), then serves
// keep-alive requests, sends close_notify, lingers over unanswered input, closes, and notifies the reaper.
// local
// !caps: (!io !fs-ro !actors !e)
func httpsConnActor[V any](cfd int64, tcfg *tls.Tlsservercfg, handler func(HttpReq) map[AlSym]V, cfg Httpcfg, hsTmo int64, reaper AlPid[HttpsReaperMsg]) AlSym {
	__xar_t18_tmp697 := func() any {
		__xar_t18_tmp697 := tcfg
		if (__xar_t18_tmp697 == nil) {
			return nil
		} else {
			tc := (*__xar_t18_tmp697)
			return tls.acrTlsAcceptFdOpts(cfd, tc, hsTmo)
		}
	}()
	if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
		net.acrTcpClose(cfd)
		send(reaper, alCons(alSym("closed"), alCons(self(), nil)))
		return alSym("bad-handshake")
	} else {
		conn := __xar_t18_tmp697
		{
			__xar_t18_tmp697_2 := httpsConnServeLoop(
				conn,
				"",
				handler,
				cfg,
				alGet(cfg, alSym(":max-keep-alive-requests")),
				nil,
				1,
			)
			if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697_2) {
				_ = nil
			} else {
				finalConn := __xar_t18_tmp697_2
				tls.acrTlsCloseNotify(finalConn)
				lingerDrain(cfd, 20)
			}
		}
		net.acrTcpClose(cfd)
		send(reaper, alCons(alSym("closed"), alCons(self(), nil)))
		return alSym("ok")
	}
}

// Wait for 'down from every killed HTTPS connection actor (or deadline), closing any late accepted sockets.
// local
// !caps: (!io !actors)
func httpsReaperAwaitDowns(active map[AlPid[HttpConnMsg]]int64, deadlineNs int64) bool {
	if (alLen(active) == 0) {
		return true
	} else {
		remMs := alDiv((deadlineNs - sysTimeNs()), 1000000)
		if (remMs <= 0) {
			return nil
		} else {
			__xar_t18_tmp697 := recvTimeout(remMs)
			if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
				return nil
			} else {
				got := __xar_t18_tmp697
				msg := alTail(got)
				if (pairp(msg) && alEq(alHead(msg), alSym("down"))) {
					cpid := nth(1, msg)
					return httpsReaperAwaitDowns(
						func() any { if (alTruthy(pidp(cpid)) && alHas(active, cpid)) { return alDel(active, cpid) }; return active }(),
						deadlineNs,
					)
				} else if (pairp(msg) && alEq(alHead(msg), alSym("accept-fd"))) {
					net.acrTcpClose(nth(1, msg))
					return httpsReaperAwaitDowns(active, deadlineNs)
				} else {
					return httpsReaperAwaitDowns(active, deadlineNs)
				}
			}
		}
	}
}

// Connection spawner & crash-cleanup reaper for HTTPS connections. Tracks only raw TCP fds (never TLS seq state),
// so cleanup cannot reuse an AEAD nonce; each TLS gate monitors its connection actor and ends with it.
// local
// !caps: (!io !fs-ro !actors !e)
func httpsReaperLoop[V any](tcfg *tls.Tlsservercfg, handler func(HttpReq) map[AlSym]V, cfg Httpcfg, hsTmo int64, reaperSelf AlPid[HttpsReaperMsg], active map[AlPid[HttpConnMsg]]int64, drained bool) AlSym {
	msg := recv()
	if (pairp(msg) && alEq(alHead(msg), alSym("accept-fd"))) {
		cfd := nth(1, msg)
		if alTruthy(drained) {
			net.acrTcpClose(cfd)
			return httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, active, drained)
		} else {
			cpid := spawn(
				func() any {
					return httpsConnActor(cfd, tcfg, handler, cfg, hsTmo, reaperSelf)
				},
				nil,
			)
			monitor(cpid)
			return httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, alPut(active, cpid, cfd), drained)
		}
	} else if (pairp(msg) && alEq(alHead(msg), alSym("closed"))) {
		cpid := nth(1, msg)
		nextActive := func() any { if alHas(active, cpid) { return alDel(active, cpid) }; return active }()
		return httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, nextActive, drained)
	} else if (pairp(msg) && alEq(alHead(msg), alSym("down"))) {
		cpid := nth(1, msg)
		reason := nth(2, msg)
		if alHas(active, cpid) {
			if (!(alEq(reason, alSym("normal")))) {
				net.acrTcpClose(active[cpid])
			}
			return httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, alDel(active, cpid), drained)
		} else {
			return httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, active, drained)
		}
	} else if (pairp(msg) && alEq(alHead(msg), alSym("drain"))) {
		next := reaperStartDrain(active, nth(1, msg), drained)
		send(nth(2, msg), []any{alSym("reaper-drained"), reaperSelf})
		return httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, next, true)
	} else if (pairp(msg) && alEq(alHead(msg), alSym("stop"))) {
		reaperKillAll(active, mapKeys(active))
		httpsReaperAwaitDowns(active, (sysTimeNs() + 2000000000))
		send(nth(1, msg), []any{alSym("reaper-stopped"), reaperSelf})
		return alSym("stopped")
	} else {
		return httpsReaperLoop(tcfg, handler, cfg, hsTmo, reaperSelf, active, drained)
	}
}

// Supervised TCP accept loop handing each accepted socket to the HTTPS reaper. Only the raw accept
// happens here: the TLS handshake runs in the per-connection actor, so an idle or stalled client
// cannot hold up every other connection for the handshake timeout. Drains like accept-loop-actor.
// local
// !caps: (!io !actors)
func httpsAcceptLoopActor(lfd int64, reaper AlPid[HttpsReaperMsg], pollMs int64) AlSym {
	__xar_t18_tmp697 := net.acrTcpAcceptOpt(lfd, pollMs)
	if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
		if alTruthy(listenerClosedP(lfd)) {
			send(reaper, alCons(alSym("drained"), alCons(self(), nil)))
			return acceptorPark()
		} else {
			return httpsAcceptLoopActor(lfd, reaper, pollMs)
		}
	} else {
		cfd := __xar_t18_tmp697
		send(reaper, alCons(alSym("accept-fd"), alCons(cfd, nil)))
		return httpsAcceptLoopActor(lfd, reaper, pollMs)
	}
}

// Bind and supervise HTTPS once the shared TLS configuration has been validated.
// local
// !caps: (!io !fs-ro !actors !e)
func httpsStartImpl[V any](port int64, handler func(HttpReq) map[AlSym]V, tcfg tls.Tlsservercfg, opts *HttpStartOpts) *HttpServerHandle {
	__xar_t18_tmp697 := net.acrTcpListenOpt(port)
	if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
		return nil
	} else {
		lp := __xar_t18_tmp697
		lfd := alHead(lp)
		boundPort := alTail(lp)
		cfg := buildHttpCfg(opts)
		rdTmo := alGet(cfg, alSym(":read-timeout-ms"))
		hsTmo := func() any {
			__xar_t18_tmp697_2 := opts
			if func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697_2) {
				__xar_t18_tmp698 := alNarrow[int64](func() any { if func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697_2, alSym(":handshake-timeout-ms")) { return func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697_2, alSym(":handshake-timeout-ms")) }; return rdTmo }())
				h := __xar_t18_tmp698
				return h
			} else {
				return rdTmo
			}
		}()
		pollMs := func() any {
			__xar_t18_tmp697_2 := opts
			if func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697_2) {
				__xar_t18_tmp698 := alNarrow[int64](func() any { if func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697_2, alSym(":accept-poll-ms")) { return func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697_2, alSym(":accept-poll-ms")) }; return 200 }())
				p := __xar_t18_tmp698
				return p
			} else {
				return 200
			}
		}()
		var reaper AlPid[HttpsReaperMsg] = spawn(
			func() any {
				return httpsReaperLoop(tcfg, handler, cfg, hsTmo, self(), map[any]any{}, nil)
			},
			nil,
		)
		specs := []any{
			sup.acrChildSpec(
				alSym("https-listener"),
				func() any {
					return httpsAcceptLoopActor(lfd, reaper, pollMs)
				},
			),
		}
		supPid := sup.startSupervisorTypedOpts(alSym("one-for-one"), specs, 100, 60)
		_ready := func() any {
			__xar_msg := alRecvTimeout(5000) // recv-match
			if __xar_msg == nil {
				return alSym("timeout")
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if (alIsPair(__xar_m) &&
					(alHead(__xar_m) == alSym("sup-ready")) &&
					(alIsPair(alTail(__xar_m)) &&
						(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
					p := alHead(alTail(__xar_m))
					_ = p
					if alEqual(p, supPid) {
						return alSym("ok")
					}
				}
				return nil
			}
		}()
		return map[any]any{
			alSym(":lfd"): lfd,
			alSym(":port"): boundPort,
			alSym(":sup"): supPid,
			alSym(":reaper"): reaper,
			alSym(":acceptors"): 1,
		}
	}
}

// Starts a supervised green-actor HTTPS (TLS 1.3) server on port with handler, Ed25519 cert/seed, and opts.
// Returned server handle works with acr-http-port and acr-http-stop.
// !caps: (!io !fs-ro !actors !e)
func acrHttpsServeOpts[V any](port int64, handler func(HttpReq) map[AlSym]V, certDer string, privSeed string, opts *HttpStartOpts) *HttpServerHandle {
	tickets := func() any {
		__xar_t18_tmp697 := opts
		if func(x any) bool { switch m := x.(type) { case map[any]any: return m != nil; case *map[any]any: return m != nil && *m != nil; case map[AlSym]any: return m != nil; case *map[AlSym]any: return m != nil && *m != nil; default: return false } }(__xar_t18_tmp697) {
			__xar_t18_tmp698 := func() any { if func(m any, k any) bool { switch mp := m.(type) { case map[any]any: _, ok := mp[k]; return ok; case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; default: return false } }(__xar_t18_tmp697, alSym(":tls-session-tickets")) { return func(m any, k any) any { switch mp := m.(type) { case map[any]any: return mp[k]; case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; default: return nil } }(__xar_t18_tmp697, alSym(":tls-session-tickets")) }; return nil }()
			enabled := __xar_t18_tmp698
			return enabled
		} else {
			return nil
		}
	}()
	topts := func() any { if alTruthy(tickets) { return map[any]any{alSym("session-tickets"): "true"} }; return map[any]any{} }()
	__xar_t18_tmp697 := tls.acrTlsServerCfgOpts(certDer, privSeed, topts)
	if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
		return nil
	} else {
		tcfg := __xar_t18_tmp697
		return httpsStartImpl(port, handler, tcfg, opts)
	}
}

// Starts a supervised green-actor HTTPS (TLS 1.3) server on port with default options.
// !caps: (!io !fs-ro !actors !e)
func acrHttpsServe[V any](port int64, handler func(HttpReq) map[AlSym]V, certDer string, privSeed string) *HttpServerHandle {
	return acrHttpsServeOpts(port, handler, certDer, privSeed, map[any]any{})
}

// Starts a supervised HTTPS server dispatching routes via acr-http-router with custom options.
// !caps: (!io !fs-ro !actors !dyn)
func acrHttpsServeRoutesOpts[E any](port int64, routes []E, certDer string, privSeed string, opts *HttpStartOpts) *HttpServerHandle {
	return acrHttpsServeOpts(port, acrHttpRouter(routes), certDer, privSeed, opts)
}

// Starts a supervised HTTPS server dispatching routes via acr-http-router with default options.
// !caps: (!io !fs-ro !actors !dyn)
func acrHttpsServeRoutes[E any](port int64, routes []E, certDer string, privSeed string) *HttpServerHandle {
	return acrHttpsServeOpts(port, acrHttpRouter(routes), certDer, privSeed, map[any]any{})
}

// Performs an HTTP/1.1 request to host:port with method, path, headers map, body, and timeout-ms.
// Supports Content-Length and Transfer-Encoding: chunked responses; returns HttpClientResp or nil.
// Returns nil without connecting when method is not a token or path/host hold SP, CTL, or DEL bytes,
// so caller-supplied strings can never inject extra header lines or a second pipelined request.
// !caps: !io
func acrHttpRequest[K any, U any](host string, port int64, method string, path string, headers *map[K]U, body string, timeoutMs int64) *HttpClientResp {
	return hc.httpRequestImpl(host, port, method, path, headers, body, timeoutMs)
}

// Convenience HTTP/1.1 GET client returning response record or nil on error.
// !caps: !io
func acrHttpGet(host string, port int64, path string) *HttpClientResp {
	return acrHttpRequest(host, port, "GET", path, map[any]any{}, "", 10000)
}

// Convenience HTTP/1.1 POST client returning response record or nil on error.
// !caps: !io
func acrHttpPost[K any, U any](host string, port int64, path string, headers *map[K]U, body string) *HttpClientResp {
	return acrHttpRequest(host, port, "POST", path, headers, body, 10000)
}

// Performs a one-shot pinned HTTPS/1.1 request returning the full HttpClientResp or nil.
// Pins server identity to the 32-byte Ed25519 public key expected-pub and validates request inputs.
// !caps: (!io !fs-ro)
func acrHttpsFetchPinned[K any, U any](host string, port int64, method string, path string, headers *map[K]U, body string, expectedPub string, timeoutMs int64) *HttpClientResp {
	return hc.httpsFetchPinnedImpl(host, port, method, path, headers, body, expectedPub, timeoutMs)
}

// Opens a persistent pinned TLS 1.3 HTTPS keep-alive session to host:port.
// !caps: (!io !fs-ro)
func acrHttpsConnectPinned(host string, port int64, expectedPub string, timeoutMs int64) *HttpsSession {
	if (!(alTruthy(wireAtomP(host)) && (alLen(expectedPub) == 32))) {
		return nil
	} else {
		__xar_t18_tmp697 := tls.acrTlsConnectPinned(host, port, expectedPub, timeoutMs)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
			return nil
		} else {
			conn := __xar_t18_tmp697
			return makeHttpssession(conn, host, port, "")
		}
	}
}

// Internal implementation of acr-https-session-request returning (? (pair HttpsSession HttpClientResp)).
// Always closes the session TLS connection on invalid inputs or framing/read error before returning nil.
// local
// !caps: !io
func httpsSessionRequestImpl[K any, U any](sess HttpsSession, method string, path string, headers *map[K]U, body string, timeoutMs int64) *struct{ Head HttpsSession; Tail HttpClientResp } {
	reqPath := func() any { if (stringp(path) && (alLen(path) > 0)) { return path }; return "/" }()
	if (!(stringp(method) &&
		alTruthy(httpTokenRangeP(method, 0, alLen(method))) &&
		alTruthy(wireAtomP(reqPath)))) {
		tls.acrTlsClose(httpssessionConn(sess))
		return nil
	} else {
		conn := httpssessionConn(sess)
		host := httpssessionHost(sess)
		port := httpssessionPort(sess)
		buf := httpssessionBuf(sess)
		wire := hc.formatHttpRequestWire(host, port, method, reqPath, headers, body, true)
		__xar_t18_tmp697 := tls.acrTlsWrite(conn, wire)
		if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp697) {
			return nil
		} else {
			c2 := __xar_t18_tmp697
			rr := hc.tlsReadHttpResponseLoop(c2, buf, method, timeoutMs, 16)
			resp := alAt(rr, 1)
			if (alEq(alAt(rr, 0), alSym("ok")) && (!(resp == nil))) {
				return alCons(makeHttpssession(alAt(rr, 3), host, port, alAt(rr, 2)), resp)
			} else {
				tls.acrTlsClose(alAt(rr, 3))
				return nil
			}
		}
	}
}

// Sends one HTTP/1.1 keep-alive request on an open pinned HttpsSession.
// Returns (cons updated-session response-record) on success, or nil on error (closing the session socket).
// !caps: !io
func acrHttpsSessionRequest[K any, U any](sess HttpsSession, method string, path string, headers *map[K]U, body string, timeoutMs int64) *struct{ Head HttpsSession; Tail HttpClientResp } {
	return httpsSessionRequestImpl(sess, method, path, headers, body, timeoutMs)
}

// Cleanly closes a persistent pinned HttpsSession with authenticated TLS 1.3 close_notify.
// !caps: !io
func acrHttpsSessionClose(sess HttpsSession) bool {
	return tls.acrTlsClose(httpssessionConn(sess))
}

// Starts a supervised HTTP/1.1 server with 1..16 listeners on the same bind address.
// !caps: (!io !actors !e)
func acrHttpServeMulti[V any](port int64, handler func(HttpReq) map[AlSym]V, nAcceptors int64, opts *HttpStartOpts) *HttpServerHandle {
	return httpStartImpl(
		port,
		handler,
		opts,
		func() any { if (nAcceptors < 1) { return 1 }; return func() any { if (nAcceptors > 16) { return 16 }; return nAcceptors }() }(),
		true,
	)
}

// Unclaimed checkouts are retained until reconciliation, release, or sweep expiry.
// Each pending entry stores #(fd deadline claim-nonce) keyed by caller PID.
type HttpPoolPending = map[AlPid[HttpPoolReply]][]any

// Sweeps unclaimed checkouts 30 s after their deadline so queued claims have time to land.
// Checkout reconciliation, explicit release and graceful stop still close immediately.
// local
// !caps: !io
func poolExpirePending(pending HttpPoolPending, keys []AlPid[HttpPoolReply], now int64, stop bool) HttpPoolPending {
	if (keys == nil) {
		return pending
	} else {
		entry := alGet(pending, alHead(keys))
		if (alTruthy(stop) || (alWrap((alAt(entry, 1) + 30000000000)) <= now)) {
			net.acrTcpClose(alAt(entry, 0))
			return poolExpirePending(alDel(pending, alHead(keys)), alTail(keys), now, stop)
		} else {
			return poolExpirePending(pending, alTail(keys), now, stop)
		}
	}
}

// Only manages idle ownership and statistics; no connect/read/write can stall other callers.
// Full map sweeps run on idle timeout, every 64 messages, or on stats/stop; checkout and
// full-origin checkin still enforce exact per-entry expiry and pending reconciliation immediately.
// local
// !caps: (!io !actors)
func poolActorLoop(limit int64, idleNs int64, oldIdle hc.Httppoolidle, oldPending HttpPoolPending, hits int64, misses int64, sweepCnt int64, seq int64) AlSym {
	got := recvTimeout(1000)
	now := net.acrMonotonicNs()
	sweepDue := ((got == nil) || (sweepCnt >= 63))
	nextSweep := func() any { if alTruthy(sweepDue) { return 0 }; return alWrap((sweepCnt + 1)) }()
	idle := func() any { if (alTruthy(sweepDue) && (alLen(oldIdle) > 0)) { return hc.poolExpireIdle(oldIdle, mapKeys(oldIdle), now, nil) }; return oldIdle }()
	pending := func() any { if (alTruthy(sweepDue) && (alLen(oldPending) > 0)) { return poolExpirePending(oldPending, mapKeys(oldPending), now, nil) }; return oldPending }()
	__xar_m := func() any { if (got == nil) { return nil }; return alTail(got) }()
	if __xar_v, ok := __xar_m.(HttpPoolCheckout); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		nonce := __xar_v.Nonce
		_ = nonce
		key := __xar_v.Key
		_ = key
		deadline := __xar_v.Deadline
		_ = deadline
		entries := alMapGetOr(idle, key, nil)
		popped := func() any { if ((entries == nil) || (now >= deadline)) { return alCons(nil, entries) }; return hc.poolPopLive(entries, now) }()
		cached := alHead(popped)
		remEntries := alTail(popped)
		rest := func() any {
			if (entries == nil) {
				return idle
			} else if (remEntries == nil) {
				return alDel(idle, key)
			} else if ((cached == nil) && (now >= deadline)) {
				return idle
			} else {
				return alPut(idle, key, remEntries)
			}
		}()
		prevPend := alMapGetOr(pending, replyTo, nil)
		pending1 := func() any {
			if (prevPend == nil) {
				return pending
			} else {
				net.acrTcpClose(alAt(prevPend, 0))
				return alDel(pending, replyTo)
			}
		}()
		nextSeq := func() any { if (cached == nil) { return seq }; return alWrap((seq + 1)) }()
		nextPending := func() any { if (cached == nil) { return pending1 }; return alPut(pending1, replyTo, []any{cached, deadline, nextSeq}) }()
		send(
			replyTo,
			HttpPoolSocket{From: self(), Nonce: nonce, ClaimNonce: func() any { if (cached == nil) { return 0 }; return nextSeq }(), Fd: cached},
		)
		return poolActorLoop(limit, idleNs, rest, nextPending, hits, misses, nextSweep, nextSeq)
	}
	if __xar_v, ok := __xar_m.(HttpPoolClaim); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		claimNonce := __xar_v.ClaimNonce
		_ = claimNonce
		cur := alMapGetOr(pending, replyTo, nil)
		return poolActorLoop(
			limit,
			idleNs,
			idle,
			func() any { if ((!(cur == nil)) && (alAt(cur, 2) == claimNonce)) { return alDel(pending, replyTo) }; return pending }(),
			hits,
			misses,
			nextSweep,
			seq,
		)
	}
	if __xar_v, ok := __xar_m.(HttpPoolRelease); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		claimNonce := __xar_v.ClaimNonce
		_ = claimNonce
		cur := alMapGetOr(pending, replyTo, nil)
		if ((!(cur == nil)) && (alAt(cur, 2) == claimNonce)) {
			net.acrTcpClose(alAt(cur, 0))
			return poolActorLoop(limit, idleNs, idle, alDel(pending, replyTo), hits, misses, nextSweep, seq)
		} else {
			return poolActorLoop(limit, idleNs, idle, pending, hits, misses, nextSweep, seq)
		}
	}
	if __xar_v, ok := __xar_m.(HttpPoolCheckin); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		nonce := __xar_v.Nonce
		_ = nonce
		key := __xar_v.Key
		_ = key
		fd := __xar_v.Fd
		_ = fd
		hit := __xar_v.Hit
		_ = hit
		miss := __xar_v.Miss
		_ = miss
		entries := alMapGetOr(idle, key, nil)
		live := func() any { if ((!(fd == nil)) && (idleNs > 0) && (alLen(entries) >= limit)) { return hc.poolExpireEntries(entries, now, nil) }; return entries }()
		retain := ((!(fd == nil)) && (idleNs > 0) && (alLen(live) < limit))
		nextIdle := func() any {
			if alTruthy(retain) {
				if (fd == nil) {
					return idle
				} else {
					return alPut(idle, key, alCons(alCons(fd, alWrap((now + idleNs))), live))
				}
			} else if ((!(entries == nil)) && (live == nil)) {
				return alDel(idle, key)
			} else if ((!(entries == nil)) && (alLen(live) < alLen(entries))) {
				return alPut(idle, key, live)
			} else {
				return idle
			}
		}()
		if ((!(fd == nil)) && (!alTruthy(retain))) {
			net.acrTcpClose(fd)
		}
		send(replyTo, HttpPoolReturned{From: self(), Nonce: nonce})
		return poolActorLoop(
			limit,
			idleNs,
			nextIdle,
			pending,
			func() any { if alTruthy(hit) { return alWrap((hits + 1)) }; return hits }(),
			func() any { if alTruthy(miss) { return alWrap((misses + 1)) }; return misses }(),
			nextSweep,
			seq,
		)
	}
	if __xar_v, ok := __xar_m.(HttpPoolStats); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		nonce := __xar_v.Nonce
		_ = nonce
		sIdle := func() any { if ((!alTruthy(sweepDue)) && (alLen(idle) > 0)) { return hc.poolExpireIdle(idle, mapKeys(idle), now, nil) }; return idle }()
		sPending := func() any { if ((!alTruthy(sweepDue)) && (alLen(pending) > 0)) { return poolExpirePending(pending, mapKeys(pending), now, nil) }; return pending }()
		send(
			replyTo,
			HttpPoolCounts{From: self(), Nonce: nonce, Counts: map[any]any{
				alSym("hits"): hits,
				alSym("misses"): misses,
				alSym("idle"): hc.poolIdleCount(sIdle, mapKeys(sIdle)),
			}},
		)
		return poolActorLoop(limit, idleNs, sIdle, sPending, hits, misses, 0, seq)
	}
	if __xar_v, ok := __xar_m.(HttpPoolStop); ok {
		replyTo := __xar_v.ReplyTo
		_ = replyTo
		nonce := __xar_v.Nonce
		_ = nonce
		hc.poolExpireIdle(idle, mapKeys(idle), now, true)
		poolExpirePending(pending, mapKeys(pending), now, true)
		send(replyTo, HttpPoolStopped{From: self(), Nonce: nonce})
		return alSym("stopped")
	}
	return poolActorLoop(limit, idleNs, idle, pending, hits, misses, nextSweep, seq)
}

// Wait up to rem-ms for a matching HttpPoolReply from pool, fast-failing if pool dies mid-RPC (zero leaked monitors).
// local
// !caps: !actors
func poolAwaitReply(pool AlPid[HttpPoolCmd], nonce int64, slice int64, rem int64) *HttpPoolReply {
	w := func() any { if (rem < slice) { return rem }; return slice }()
	got := func() any {
		__xar_msg := alRecvTimeout(w) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(HttpPoolSocket); ok {
				from := __xar_v.From
				_ = from
				tag := __xar_v.Nonce
				_ = tag
				cn := __xar_v.ClaimNonce
				_ = cn
				fd := __xar_v.Fd
				_ = fd
				if (alEqual(from, pool) && (tag == nonce)) {
					return HttpPoolSocket{From: from, Nonce: tag, ClaimNonce: cn, Fd: fd}
				}
			}
			if __xar_v, ok := __xar_m.(HttpPoolReturned); ok {
				from := __xar_v.From
				_ = from
				tag := __xar_v.Nonce
				_ = tag
				if (alEqual(from, pool) && (tag == nonce)) {
					return HttpPoolReturned{From: from, Nonce: tag}
				}
			}
			if __xar_v, ok := __xar_m.(HttpPoolCounts); ok {
				from := __xar_v.From
				_ = from
				tag := __xar_v.Nonce
				_ = tag
				c := __xar_v.Counts
				_ = c
				if (alEqual(from, pool) && (tag == nonce)) {
					return HttpPoolCounts{From: from, Nonce: tag, Counts: c}
				}
			}
			return nil
		}
	}()
	if (!(got == nil)) {
		return got
	} else if (alWrap((rem - w)) <= 0) {
		return nil
	} else if alTruthy(__acr_rt_pid_alive(pool)) {
		return poolAwaitReply(
			pool,
			nonce,
			func() any { if (slice < 250) { return alWrap((slice * 2)) }; return 500 }(),
			alWrap((rem - w)),
		)
	} else {
		__xar_msg := alRecvTimeout(0) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(HttpPoolSocket); ok {
				from := __xar_v.From
				_ = from
				tag := __xar_v.Nonce
				_ = tag
				cn := __xar_v.ClaimNonce
				_ = cn
				fd := __xar_v.Fd
				_ = fd
				if (alEqual(from, pool) && (tag == nonce)) {
					return HttpPoolSocket{From: from, Nonce: tag, ClaimNonce: cn, Fd: fd}
				}
			}
			if __xar_v, ok := __xar_m.(HttpPoolReturned); ok {
				from := __xar_v.From
				_ = from
				tag := __xar_v.Nonce
				_ = tag
				if (alEqual(from, pool) && (tag == nonce)) {
					return HttpPoolReturned{From: from, Nonce: tag}
				}
			}
			if __xar_v, ok := __xar_m.(HttpPoolCounts); ok {
				from := __xar_v.From
				_ = from
				tag := __xar_v.Nonce
				_ = tag
				c := __xar_v.Counts
				_ = c
				if (alEqual(from, pool) && (tag == nonce)) {
					return HttpPoolCounts{From: from, Nonce: tag, Counts: c}
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Runs caller-owned I/O and retries a failed cached exchange once, only for GET/HEAD/OPTIONS.
// local
// !caps: (!io !actors)
func poolCallerExchange(pool AlPid[HttpPoolCmd], key string, cached *int64, host string, port int64, method string, wire string, timeoutMs int64) *HttpClientResp {
	clean := ((!(cached == nil)) && (net.acrTcpReadOpt(cached, 1, 0) == nil))
	fd := func() any {
		if alTruthy(clean) {
			return cached
		} else {
			if (!(cached == nil)) {
				net.acrTcpClose(cached)
			}
			return net.acrTcpConnectOpt(host, port, timeoutMs)
		}
	}()
	first := func() any { if (fd == nil) { return []any{nil, nil, nil} }; return hc.poolExchange(fd, wire, method, timeoutMs) }()
	retry := alAnd(
		clean,
		func() any {
			return (((!(alTruthy(alAt(first, 2)))) || (alAt(first, 0) == nil)) &&
				(alEqual(method, "GET") || alEqual(method, "HEAD") || alEqual(method, "OPTIONS")))
		},
	)
	fresh := func() any {
		if alTruthy(retry) {
			if (!(fd == nil)) {
				net.acrTcpClose(fd)
			}
			return net.acrTcpConnectOpt(host, port, timeoutMs)
		} else {
			return fd
		}
	}()
	result := func() any { if alTruthy(retry) { return func() any { if (fresh == nil) { return []any{nil, nil, nil} }; return hc.poolExchange(fresh, wire, method, timeoutMs) }() }; return first }()
	retain := alAnd((!(fresh == nil)), func() any { return alAt(result, 1) })
	hit := alAnd(
		clean,
		func() any {
			return alAnd(alAt(first, 2), func() any { return (!(alAt(first, 0) == nil)) })
		},
	)
	if ((!(fresh == nil)) && (!alTruthy(retain))) {
		net.acrTcpClose(fresh)
	}
	if (!alTruthy(__acr_rt_pid_alive(pool))) {
		if (alTruthy(retain) && (!(fresh == nil))) {
			net.acrTcpClose(fresh)
		}
	} else {
		nonce := net.acrMonotonicNs()
		send(
			pool,
			HttpPoolCheckin{ReplyTo: self(), Nonce: nonce, Key: key, Fd: func() any { if alTruthy(retain) { return fresh }; return nil }(), Hit: hit, Miss: alOr((!alTruthy(clean)), func() any { return retry })},
		)
		if ((poolAwaitReply(pool, nonce, 25, 2000) == nil) && alTruthy(retain) && (!(fresh == nil))) {
			net.acrTcpClose(fresh)
		}
	}
	return alNarrow[*HttpClientResp](alAt(result, 0))
}

// Starts a bounded per-origin idle pool; caller actors perform exchanges concurrently.
// !caps: (!io !actors)
func acrHttpPoolStart(maxIdlePerHost int64, idleTimeoutMs int64) AlPid[HttpPoolCmd] {
	idleMs := func() any {
		if ((maxIdlePerHost <= 0) || (idleTimeoutMs < 0)) {
			return 0
		} else if (idleTimeoutMs > 86400000) {
			return 86400000
		} else {
			return idleTimeoutMs
		}
	}()
	return spawn(
		func() any {
			return poolActorLoop(
				maxIdlePerHost,
				alWrap((idleMs * 1000000)),
				map[any]any{},
				map[any]any{},
				0,
				0,
				0,
				0,
			)
		},
		nil,
	)
}

// Validates framing, checks out an idle socket, then performs TCP I/O in the caller.
// local
// !caps: (!io !actors)
func poolRequestImpl[K any, U any](pool AlPid[HttpPoolCmd], host string, port int64, method string, path string, headers *map[K]U, body string, timeoutMs int64) *HttpClientResp {
	reqPath := func() any { if (alLen(path) > 0) { return path }; return "/" }()
	if ((!alTruthy(__acr_rt_pid_alive(pool))) ||
		(!(alTruthy(httpTokenRangeP(method, 0, alLen(method))) &&
			alTruthy(wireAtomP(reqPath)) &&
			alTruthy(wireAtomP(host)) &&
			((headers == nil) || alTruthy(hc.poolHeadersSafeP(headers, mapKeys(headers))))))) {
		return nil
	} else {
		wire := hc.formatHttpRequestWire(host, port, method, reqPath, headers, body, true)
		nonce := net.acrMonotonicNs()
		key := alCat(host, ":", alStr(port))
		ioMs := func() any {
			if (timeoutMs < 0) {
				return 15000
			} else if (timeoutMs > 86400000) {
				return 86400000
			} else {
				return timeoutMs
			}
		}()
		deadline := alWrap((nonce + 2000000000))
		send(pool, HttpPoolCheckout{ReplyTo: self(), Nonce: nonce, Key: key, Deadline: deadline})
		rep := poolAwaitReply(pool, nonce, 25, 2000)
		if (rep == nil) {
			return nil
		} else {
			__xar_m := rep
			if __xar_v, ok := __xar_m.(HttpPoolSocket); ok {
				claimNonce := __xar_v.ClaimNonce
				_ = claimNonce
				fd := __xar_v.Fd
				_ = fd
				if (net.acrMonotonicNs() >= alWrap((deadline - 50000000))) {
					if (!(fd == nil)) {
						send(pool, HttpPoolRelease{ReplyTo: self(), ClaimNonce: claimNonce})
					}
					return nil
				} else {
					if (!(fd == nil)) {
						send(pool, HttpPoolClaim{ReplyTo: self(), ClaimNonce: claimNonce})
					}
					return poolCallerExchange(pool, key, fd, host, port, method, wire, ioMs)
				}
			}
			return nil
		}
	}
}

// Returns the response or nil; rejects caller Transfer-Encoding, Content-Length and Connection headers.
// !caps: (!io !actors)
func acrHttpPoolRequest[K any, U any](pool AlPid[HttpPoolCmd], host string, port int64, method string, path string, headers *map[K]U, body string, timeoutMs int64) *HttpClientResp {
	return poolRequestImpl(pool, host, port, method, path, headers, body, timeoutMs)
}

// Returns counts of reused, newly opened, and currently cached sockets (zero map if pool is stopped).
// !caps: (!io !actors)
func acrHttpPoolStats(pool AlPid[HttpPoolCmd]) map[AlSym]int64 {
	if (!alTruthy(__acr_rt_pid_alive(pool))) {
		return map[AlSym]int64{alSym("hits"): 0, alSym("misses"): 0, alSym("idle"): 0}
	} else {
		nonce := sysTimeNs()
		send(pool, HttpPoolStats{ReplyTo: self(), Nonce: nonce})
		rep := poolAwaitReply(pool, nonce, 25, 2000)
		if (rep == nil) {
			return map[AlSym]int64{alSym("hits"): 0, alSym("misses"): 0, alSym("idle"): 0}
		} else {
			__xar_m := rep
			if __xar_v, ok := __xar_m.(HttpPoolCounts); ok {
				counts := __xar_v.Counts
				_ = counts
				return counts
			}
			return map[AlSym]int64{alSym("hits"): 0, alSym("misses"): 0, alSym("idle"): 0}
		}
	}
}

// Stops the pool, releasing idle sockets and consuming its DOWN notice before returning (zero stale mail).
// !caps: (!io !actors)
func acrHttpPoolStop(pool AlPid[HttpPoolCmd]) bool {
	if (!alTruthy(__acr_rt_pid_alive(pool))) {
		return nil
	} else {
		nonce := sysTimeNs()
		monitor(pool)
		send(pool, HttpPoolStop{ReplyTo: self(), Nonce: nonce})
		__xar_msg := alRecvTimeout(2000) // recv-match
		if __xar_msg == nil {
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(HttpPoolStopped); ok {
				from := __xar_v.From
				_ = from
				tag := __xar_v.Nonce
				_ = tag
				if (alEqual(from, pool) && (tag == nonce)) {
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
								func() bool { p := alHead(alTail(__xar_m_2)); _ = p; return alEqual(p, pool) }()) {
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
				if alEqual(p, pool) {
					return nil
				}
			}
			panic("non-exhaustive")
		}
	}
}

