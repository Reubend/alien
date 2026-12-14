// [Alien pure view (go) | 232 fns, 26 structs | 134 effectful]
// effects: spawn=9
package acr_grpc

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

// module acr_grpc

// export: grpc-ok, grpc-cancelled, grpc-unknown, grpc-invalid-argument, grpc-deadline-exceeded, grpc-not-found, grpc-already-exists, grpc-permission-denied, grpc-resource-exhausted, grpc-failed-precondition, grpc-aborted, grpc-out-of-range, grpc-unimplemented, grpc-internal, grpc-unavailable, grpc-data-loss, grpc-unauthenticated, grpc-status-name, grpc-code, grpctlsctl, grpctlskeyupdate, grpctlslink, make-grpctlslink, grpctlslink-transport, grpctlslink-ctl, grpctlslink-cipher, grpctlslink-alpn, grpctlslink-peer-cert, grpcreply, make-grpcreply, grpcreply-payload, grpcreply-status, grpcreply-message, grpcreply-trailers, grpcstatus, make-grpcstatus, grpcstatus-status, grpcstatus-message, grpcstatus-trailers, grpcunaryfn, grpcstreamfn, grpcemitter, grpc-emit, grpcroutes, make-grpcroutes, grpcroutes-unary, grpcroutes-stream, grpcunaryfnof, grpcstreamfnof, grpcroutesof, make-grpcroutesof, grpcroutesof-unary, grpcroutesof-stream, grpcroutesof-client-stream, grpcroutesof-bidi, grpcunarym, make-grpcunarym, grpcunarym-f, grpcstreamm, make-grpcstreamm, grpcstreamm-f, grpcstream, grpcstream-sid, grpc-stream-recv, grpc-stream-recv-timeout, grpc-stream-send, grpcclientstreamfn, grpcclientstreamfnof, grpcclientstreamm, make-grpcclientstreamm, grpcclientstreamm-f, grpcbidifn, grpcbidifnof, grpcbidim, make-grpcbidim, grpcbidim-f, grpccallinfo, make-grpccallinfo, grpccallinfo-path, grpccallinfo-metadata, grpccallinfo-deadline-ns, grpccallinfo-kind, grpcinterceptres, grpcinterceptallow, grpcinterceptdeny, grpcinterceptorof, grpcinterceptorm, make-grpcinterceptorm, grpcinterceptorm-f, grpcpostinterceptorof, grpcpostinterceptorm, make-grpcpostinterceptorm, grpcpostinterceptorm-f, grpc-route-client-stream, grpc-route-bidi, grpc-with-interceptor, grpc-with-post-interceptor, grpcrecvitem, grpcrecvmsg, grpcrecveof, grpcrecverr, grpcstreamconn, grpcstreamconn-transport, grpcstreamconn-ctl, grpcstreamconn-authority, grpcstreamconn-cipher, grpcstreamconn-alpn, grpcstreamconn-peer-cert, grpcclientstream, grpcclientstream-sid, grpc-stream-connect, grpc-stream-connect-opts, grpc-stream-connect-tls, grpc-stream-connect-tls-opts, grpc-open-bidi, grpc-open-client-stream, grpc-client-send, grpc-client-close-send, grpc-client-recv, grpc-client-recv-timeout, grpc-client-cancel, grpc-client-finish, grpc-stream-rekey, grpc-stream-close, grpcresponse, make-grpcresponse, grpcresponse-status, grpcresponse-message, grpcresponse-payload, grpcresponse-headers, grpcresponse-trailers, grpcstreamresponse, make-grpcstreamresponse, grpcstreamresponse-status, grpcstreamresponse-message, grpcstreamresponse-messages, grpcstreamresponse-headers, grpcstreamresponse-trailers, grpcserveropts, make-grpcserveropts, grpcserveropts-max-recv, grpcserveropts-max-send, grpcserveropts-max-streams, grpcserveropts-max-handler-ms, grpcserveropts-acceptors, grpcserveropts-handshake-ms, grpcserveropts-idle-ms, grpc-max-message, grpcclient, grpcclient-h2, grpcclient-transport, grpcclient-ctl, grpcclient-authority, grpcclient-cipher, grpcclient-alpn, grpcclient-peer-cert, grpcserver, grpcserver-port, grpc-reply-full, grpc-ok, grpc-error, grpc-status-ok, grpc-status-error, grpc-new-routes, grpc-route-unary, grpc-route-stream, grpc-default-server-opts, grpc-pct-encode, grpc-pct-decode, grpc-base64-encode, grpc-base64-decode, grpc-binary-metadata-values, grpc-parse-timeout, grpc-format-timeout, grpc-http-status-to-code, grpc-h2-tls-transport, grpc-h2-start-tls, grpc-h2-connect-tls, grpc-h2-tls-rekey, grpc-server-start, grpc-server-start-opts, grpc-server-start-tls, grpc-server-start-tls-opts, gsmsg, gsdispatchof, grpc-dispatch-unary, grpc-dispatch-stream, grpc-server-start-dispatch-opts, grpc-server-start-dispatch-tls-opts, grpc-server-port, grpc-server-stop, grpc-connect, grpc-connect-tls, grpc-call, grpc-call-stream, grpc-call-raw, grpc-rekey, grpc-close

// import acr_net as net

// import acr_h2 as h2

// import acr_tls as tls

// import acr_proto as pb

// import acr_supervisor as sup

// import result

// import acr_grpc_codec as gc

// import acr_grpc_tls as gt

// import acr_grpc_stream as gs

// gRPC status 0: the call completed successfully.
func grpcOk() int64 {
	return 0
}

// gRPC status 1: the call was cancelled (typically by the caller).
func grpcCancelled() int64 {
	return 1
}

// gRPC status 2: unknown error (also used for unmapped HTTP statuses and crashed handlers).
func grpcUnknown() int64 {
	return 2
}

// gRPC status 3: the client supplied an invalid argument.
func grpcInvalidArgument() int64 {
	return 3
}

// gRPC status 4: the deadline expired before the call completed.
func grpcDeadlineExceeded() int64 {
	return 4
}

// gRPC status 5: a requested entity was not found.
func grpcNotFound() int64 {
	return 5
}

// gRPC status 6: the entity the client tried to create already exists.
func grpcAlreadyExists() int64 {
	return 6
}

// gRPC status 7: the caller lacks permission for the operation.
func grpcPermissionDenied() int64 {
	return 7
}

// gRPC status 8: a resource (such as the message size bound) was exhausted.
func grpcResourceExhausted() int64 {
	return 8
}

// gRPC status 9: the system is not in a state required for the operation.
func grpcFailedPrecondition() int64 {
	return 9
}

// gRPC status 10: the operation was aborted (concurrency conflict).
func grpcAborted() int64 {
	return 10
}

// gRPC status 11: the operation was attempted past the valid range.
func grpcOutOfRange() int64 {
	return 11
}

// gRPC status 12: the method is not implemented or not registered.
func grpcUnimplemented() int64 {
	return 12
}

// gRPC status 13: an internal invariant (including wire framing) was broken.
func grpcInternal() int64 {
	return 13
}

// gRPC status 14: the service is unavailable (transport failure, refused stream, GOAWAY).
func grpcUnavailable() int64 {
	return 14
}

// gRPC status 15: unrecoverable data loss or corruption.
func grpcDataLoss() int64 {
	return 15
}

// gRPC status 16: the request lacks valid authentication credentials.
func grpcUnauthenticated() int64 {
	return 16
}

// Canonical upper-case name of a gRPC status code, or "CODE_<n>" for codes outside 0..16.
func grpcStatusName(code int64) string {
	return gs.grpcStatusNameImpl(code)
}

// Status code for a lowercase symbol name ('ok .. 'unauthenticated), or -1 for unknown.
func grpcCode(name AlSym) int64 {
	return gs.grpcCodeImpl(name)
}

// Control messages accepted by a TLS transport writer actor (defined in lib/acr_grpc_tls.aln).
type GrpcTlsCtl = gt.Grpctlsctl

// Ask a TLS transport writer to send a KeyUpdate (request-peer also asks the peer to rotate its keys).
func grpctlskeyupdate(requestPeer bool) GrpcTlsCtl {
	return gt.grpctlskeyupdate(requestPeer)
}

// Established TLS 1.3 ALPN h2 link (defined in lib/acr_grpc_stream.aln).
type GrpcTlsLink = gs.Grpctlslink

// Construct a GrpcTlsLink (re-export wrapper).
func makeGrpctlslink(tr h2.H2transport, ctl AlPid[GrpcTlsCtl], cipher int64, alpn string, pc string) GrpcTlsLink {
	return gs.makeGrpctlslink(tr, ctl, cipher, alpn, pc)
}

// Transport of a GrpcTlsLink.
func grpctlslinkTransport(l GrpcTlsLink) h2.H2transport {
	return gs.grpctlslinkTransport(l)
}

// Control pid of a GrpcTlsLink.
func grpctlslinkCtl(l GrpcTlsLink) AlPid[GrpcTlsCtl] {
	return gs.grpctlslinkCtl(l)
}

// Negotiated TLS cipher suite of a GrpcTlsLink.
func grpctlslinkCipher(l GrpcTlsLink) int64 {
	return gs.grpctlslinkCipher(l)
}

// Negotiated ALPN protocol of a GrpcTlsLink.
func grpctlslinkAlpn(l GrpcTlsLink) string {
	return gs.grpctlslinkAlpn(l)
}

// Peer DER certificate of a GrpcTlsLink.
func grpctlslinkPeerCert(l GrpcTlsLink) string {
	return gs.grpctlslinkPeerCert(l)
}

// Incremental receive item for server/client gRPC streams (defined in lib/acr_grpc_stream.aln).
type GrpcRecvItem = gs.Grpcrecvitem

// Construct a received message item.
func grpcrecvmsg(payload string) GrpcRecvItem {
	return gs.grpcrecvmsg(payload)
}

// Construct an end-of-stream item.
func grpcrecveof() GrpcRecvItem {
	return gs.grpcrecveof()
}

// Construct a stream receive error item.
func grpcrecverr(code int64, detail string) GrpcRecvItem {
	return gs.grpcrecverr(code, detail)
}

// Multiplexed streaming gRPC client connection (defined in lib/acr_grpc_stream.aln).
type GrpcStreamConn = gs.Grpcstreamconn

// Open client/bidi stream handle on a GrpcStreamConn.
type GrpcClientStream = gs.Grpcclientstream

// Transport of a GrpcStreamConn.
func grpcstreamconnTransport(c GrpcStreamConn) h2.H2transport {
	return gs.grpcstreamconnTransport(c)
}

// TLS control handle of a GrpcStreamConn.
func grpcstreamconnCtl(c GrpcStreamConn) *AlPid[GrpcTlsCtl] {
	return gs.grpcstreamconnCtl(c)
}

// Authority string of a GrpcStreamConn.
func grpcstreamconnAuthority(c GrpcStreamConn) string {
	return gs.grpcstreamconnAuthority(c)
}

// Negotiated TLS cipher of a GrpcStreamConn.
func grpcstreamconnCipher(c GrpcStreamConn) int64 {
	return gs.grpcstreamconnCipher(c)
}

// Negotiated ALPN protocol of a GrpcStreamConn.
func grpcstreamconnAlpn(c GrpcStreamConn) string {
	return gs.grpcstreamconnAlpn(c)
}

// Peer DER certificate of a GrpcStreamConn.
func grpcstreamconnPeerCert(c GrpcStreamConn) string {
	return gs.grpcstreamconnPeerCert(c)
}

// HTTP/2 stream ID of an open GrpcClientStream.
func grpcclientstreamSid(cs GrpcClientStream) int64 {
	return gs.grpcclientstreamSid(cs)
}

// Unary handler result: response message bytes (sent only when status is GRPC-OK), status code,
// status message, and custom trailing metadata.
type GrpcReply struct {
	Payload string
	Status int64
	Message string
	Trailers map[string]string
}

func makeGrpcreply(payload string, status int64, message string, trailers map[string]string) GrpcReply {
	return GrpcReply{Payload: payload, Status: status, Message: message, Trailers: trailers}
}

// Final status of a server-streaming handler (its messages were already sent by emit).
type GrpcStatus struct {
	Status int64
	Message string
	Trailers map[string]string
}

func makeGrpcstatus(status int64, message string, trailers map[string]string) GrpcStatus {
	return GrpcStatus{Status: status, Message: message, Trailers: trailers}
}

// Unary method implementation: (request bytes, metadata) -> GrpcReply, publishing its own effects !e.
type GrpcUnaryFnOf = func(string, map[string]string) GrpcReply

// Unary handler at the default ACR handler effects, for callers naming the type without an !e.
type GrpcUnaryFn = GrpcUnaryFnOf

// One registered unary method; the nominal wrapper keeps route maps free of raw callback containers.
type GrpcUnaryM struct {
	F GrpcUnaryFnOf
}

func makeGrpcunarym(f GrpcUnaryFnOf) GrpcUnaryM {
	return GrpcUnaryM{F: f}
}

// Handle given to a server-streaming handler for sending response messages with grpc-emit.
type GrpcEmitter struct {
	Coord AlPid[GsMsg]
	Sid int64
	Me AlPid[GsAck]
}

func makeGrpcemitter(coord AlPid[GsMsg], sid int64, me AlPid[GsAck]) GrpcEmitter {
	return GrpcEmitter{Coord: coord, Sid: sid, Me: me}
}

// Server-streaming method implementation: (request, metadata, emitter) -> GrpcStatus, effects !e.
type GrpcStreamFnOf = func(string, map[string]string, GrpcEmitter) GrpcStatus

// Server-streaming handler at the default ACR handler effects.
type GrpcStreamFn = GrpcStreamFnOf

// One registered server-streaming method, wrapped like GrpcUnaryM.
type GrpcStreamM struct {
	F GrpcStreamFnOf
}

func makeGrpcstreamm(f GrpcStreamFnOf) GrpcStreamM {
	return GrpcStreamM{F: f}
}

// Handle given to a client-streaming or bidirectional handler for incremental recv and optional send.
type GrpcStream struct {
	Coord AlPid[GsMsg]
	Sid int64
	CanSend bool
}

func makeGrpcstream(coord AlPid[GsMsg], sid int64, canSend bool) GrpcStream {
	return GrpcStream{Coord: coord, Sid: sid, CanSend: canSend}
}

// Client-streaming method implementation: (metadata, stream) -> GrpcReply, effects !e.
type GrpcClientStreamFnOf = func(map[string]string, GrpcStream) GrpcReply

// Client-streaming handler at the default ACR handler effects.
type GrpcClientStreamFn = GrpcClientStreamFnOf

// One registered client-streaming method wrapper.
type GrpcClientStreamM struct {
	F GrpcClientStreamFnOf
}

func makeGrpcclientstreamm(f GrpcClientStreamFnOf) GrpcClientStreamM {
	return GrpcClientStreamM{F: f}
}

// Bidirectional streaming method implementation: (metadata, stream) -> GrpcStatus, effects !e.
type GrpcBidiFnOf = func(map[string]string, GrpcStream) GrpcStatus

// Bidirectional streaming handler at the default ACR handler effects.
type GrpcBidiFn = GrpcBidiFnOf

// One registered bidirectional streaming method wrapper.
type GrpcBidiM struct {
	F GrpcBidiFnOf
}

func makeGrpcbidim(f GrpcBidiFnOf) GrpcBidiM {
	return GrpcBidiM{F: f}
}

// Call context passed to server interceptors: method path, decoded metadata, monotonic deadline ns (0 = none),
// and RPC kind ('unary, 'server-stream, 'client-stream, 'bidi).
type GrpcCallInfo struct {
	Path string
	Metadata map[string]string
	DeadlineNs int64
	Kind AlSym
}

func makeGrpccallinfo(path string, metadata map[string]string, deadlineNs int64, kind AlSym) GrpcCallInfo {
	return GrpcCallInfo{Path: path, Metadata: metadata, DeadlineNs: deadlineNs, Kind: kind}
}

// Result of a pre-call server interceptor: allow with updated metadata or reject immediately with status.
type GrpcInterceptRes interface {
	isGrpcInterceptRes()
}

type GrpcInterceptAllow struct {
	Md map[string]string
}

func (GrpcInterceptAllow) isGrpcInterceptRes() {}

type GrpcInterceptDeny struct {
	Status int64
	Message string
	Trailers map[string]string
}

func (GrpcInterceptDeny) isGrpcInterceptRes() {}

// Pre-call server interceptor function with covariant effect variable !e.
type GrpcInterceptorOf = func(GrpcCallInfo) GrpcInterceptRes

// Nominal wrapper for one pre-call interceptor.
type GrpcInterceptorM struct {
	F GrpcInterceptorOf
}

func makeGrpcinterceptorm(f GrpcInterceptorOf) GrpcInterceptorM {
	return GrpcInterceptorM{F: f}
}

// Post-call server interceptor receiving (info, status, message, trailers) and returning updated trailers.
type GrpcPostInterceptorOf = func(GrpcCallInfo, int64, string, map[string]string) map[string]string

// Nominal wrapper for one post-call interceptor.
type GrpcPostInterceptorM struct {
	F GrpcPostInterceptorOf
}

func makeGrpcpostinterceptorm(f GrpcPostInterceptorOf) GrpcPostInterceptorM {
	return GrpcPostInterceptorM{F: f}
}

// Route tables keyed by "/<service>/<method>" plus ordered pre/post interceptor chains; covariant !e
// publishes every handler and interceptor capability statically.
type GrpcRoutesOf struct {
	Unary map[string]GrpcUnaryM
	Stream map[string]GrpcStreamM
	ClientStream map[string]GrpcClientStreamM
	Bidi map[string]GrpcBidiM
	Interceptors []GrpcInterceptorM
	PostInterceptors []GrpcPostInterceptorM
}

func makeGrpcroutesof(unary map[string]GrpcUnaryM, stream map[string]GrpcStreamM, clientStream map[string]GrpcClientStreamM, bidi map[string]GrpcBidiM, interceptors []GrpcInterceptorM, postInterceptors []GrpcPostInterceptorM) GrpcRoutesOf {
	return GrpcRoutesOf{Unary: unary, Stream: stream, ClientStream: clientStream, Bidi: bidi, Interceptors: interceptors, PostInterceptors: postInterceptors}
}

// Route table at the default ACR handler effects.
type GrpcRoutes = GrpcRoutesOf

// Outcome of a unary call (defined in lib/acr_grpc_stream.aln).
type GrpcResponse = gs.Grpcresponse

// Construct a GrpcResponse.
func makeGrpcresponse(status int64, msg string, payload string, hdrs map[string]string, trl map[string]string) GrpcResponse {
	return gs.makeGrpcresponse(status, msg, payload, hdrs, trl)
}

// Status code of a GrpcResponse.
func grpcresponseStatus(r GrpcResponse) int64 {
	return gs.grpcresponseStatus(r)
}

// Decoded status message of a GrpcResponse.
func grpcresponseMessage(r GrpcResponse) string {
	return gs.grpcresponseMessage(r)
}

// Payload bytes of a GrpcResponse.
func grpcresponsePayload(r GrpcResponse) string {
	return gs.grpcresponsePayload(r)
}

// Response headers of a GrpcResponse.
func grpcresponseHeaders(r GrpcResponse) map[string]string {
	return gs.grpcresponseHeaders(r)
}

// Response trailers of a GrpcResponse.
func grpcresponseTrailers(r GrpcResponse) map[string]string {
	return gs.grpcresponseTrailers(r)
}

// Outcome of a streaming call (defined in lib/acr_grpc_stream.aln).
type GrpcStreamResponse = gs.Grpcstreamresponse

// Construct a GrpcStreamResponse.
func makeGrpcstreamresponse(status int64, msg string, msgs []string, hdrs map[string]string, trl map[string]string) GrpcStreamResponse {
	return gs.makeGrpcstreamresponse(status, msg, msgs, hdrs, trl)
}

// Status code of a GrpcStreamResponse.
func grpcstreamresponseStatus(r GrpcStreamResponse) int64 {
	return gs.grpcstreamresponseStatus(r)
}

// Decoded status message of a GrpcStreamResponse.
func grpcstreamresponseMessage(r GrpcStreamResponse) string {
	return gs.grpcstreamresponseMessage(r)
}

// Received message payloads of a GrpcStreamResponse.
func grpcstreamresponseMessages(r GrpcStreamResponse) []string {
	return gs.grpcstreamresponseMessages(r)
}

// Response headers of a GrpcStreamResponse.
func grpcstreamresponseHeaders(r GrpcStreamResponse) map[string]string {
	return gs.grpcstreamresponseHeaders(r)
}

// Response trailers of a GrpcStreamResponse.
func grpcstreamresponseTrailers(r GrpcStreamResponse) map[string]string {
	return gs.grpcstreamresponseTrailers(r)
}

// Server bounds: message sizes (clamped to the 16 MiB framing limit), streams per connection, RPC
// lifetime (0 = only grpc-timeout), acceptors (compatibility only), handshake timeout, and the idle
// budget after which a connection with no progress is closed with GOAWAY. 256 connections per server.
type GrpcServerOpts struct {
	MaxRecv int64
	MaxSend int64
	MaxStreams int64
	MaxHandlerMs int64
	Acceptors int64
	HandshakeMs int64
	IdleMs int64
}

func makeGrpcserveropts(maxRecv int64, maxSend int64, maxStreams int64, maxHandlerMs int64, acceptors int64, handshakeMs int64, idleMs int64) GrpcServerOpts {
	return GrpcServerOpts{MaxRecv: maxRecv, MaxSend: maxSend, MaxStreams: maxStreams, MaxHandlerMs: maxHandlerMs, Acceptors: acceptors, HandshakeMs: handshakeMs, IdleMs: idleMs}
}

// Connected gRPC client handle (defined in lib/acr_grpc_stream.aln).
type GrpcClient = gs.Grpcclient

// Underlying H2Client of a GrpcClient.
func grpcclientH2(c GrpcClient) h2.H2client {
	return gs.grpcclientH2(c)
}

// Underlying H2Transport of a GrpcClient.
func grpcclientTransport(c GrpcClient) h2.H2transport {
	return gs.grpcclientTransport(c)
}

// TLS control handle of a GrpcClient.
func grpcclientCtl(c GrpcClient) *AlPid[GrpcTlsCtl] {
	return gs.grpcclientCtl(c)
}

// Authority string of a GrpcClient.
func grpcclientAuthority(c GrpcClient) string {
	return gs.grpcclientAuthority(c)
}

// Negotiated TLS cipher of a GrpcClient.
func grpcclientCipher(c GrpcClient) int64 {
	return gs.grpcclientCipher(c)
}

// Negotiated ALPN protocol of a GrpcClient.
func grpcclientAlpn(c GrpcClient) string {
	return gs.grpcclientAlpn(c)
}

// Peer DER certificate of a GrpcClient.
func grpcclientPeerCert(c GrpcClient) string {
	return gs.grpcclientPeerCert(c)
}

// Running gRPC server handle.
type GrpcServer struct {
	Lfd int64
	Port int64
	Mgr AlPid[gs.Gsmgrmsg]
}

func makeGrpcserver(lfd int64, port int64, mgr AlPid[gs.Gsmgrmsg]) GrpcServer {
	return GrpcServer{Lfd: lfd, Port: port, Mgr: mgr}
}

// Messages to a pooled handler watcher: run stream sid in a fresh handler actor, or cancel stream sid (0 stops
// the watcher; a stale id is ignored).
type GsWatchMsg interface {
	isGsWatchMsg()
}

type GsWatchRun struct {
	Sid int64
	Path string
	Req string
	Md map[string]string
	Deadline int64
}

func (GsWatchRun) isGsWatchMsg() {}

type GsWatchCancel struct {
	Sid int64
}

func (GsWatchCancel) isGsWatchMsg() {}

// Messages handled by a server connection coordinator: frames and end-of-input from its reader,
// streamed messages, client-stream pulls and final statuses from handler actors, idle reports, and stop.
type GsMsg interface {
	isGsMsg()
}

type GsInFrame struct {
	Frame h2.H2frame
	AtNs int64
}

func (GsInFrame) isGsMsg() {}

type GsInEnd struct {
	Code int64
	Detail string
}

func (GsInEnd) isGsMsg() {}

type GsEmit struct {
	Sid int64
	Data string
	ReplyTo AlPid[GsAck]
	Token int64
}

func (GsEmit) isGsMsg() {}

type GsEmitCancel struct {
	Sid int64
	Token int64
}

func (GsEmitCancel) isGsMsg() {}

type GsPull struct {
	Sid int64
	ReplyTo AlPid[GsAck]
	Token int64
}

func (GsPull) isGsMsg() {}

type GsPullCancel struct {
	Sid int64
	Token int64
}

func (GsPullCancel) isGsMsg() {}

type GsFinish struct {
	Sid int64
	Status int64
	Message string
	Payload string
	Unary bool
	Trailers map[string]string
}

func (GsFinish) isGsMsg() {}

type GsWatchIdle struct {
	W AlPid[GsWatchMsg]
}

func (GsWatchIdle) isGsMsg() {}

type GsStop struct{}

func (GsStop) isGsMsg() {}

// Acknowledgements to streaming handler emit and pull operations.
type GsAck interface {
	isGsAck()
}

type GsAckOk struct {
	Token int64
	Ok bool
}

func (GsAckOk) isGsAck() {}

type GsPullRes struct {
	Token int64
	Item GrpcRecvItem
}

func (GsPullRes) isGsAck() {}

// The coordinator admits just one frame at a time from the reader.
type GsReadAck interface {
	isGsReadAck()
}

type GsReadNext struct{}

func (GsReadNext) isGsReadAck() {}

// Incremental segmented input, O(1) FIFO message queue, and pull waiter state for one stream.
type GsInState struct {
	Active bool
	Buf gs.Grpcinput
	Msgs gs.Msgqueue
	Err *struct{ Head int64; Tail string }
	Waiter *struct{ Head AlPid[GsAck]; Tail int64 }
}

func makeGsinstate(active bool, buf gs.Grpcinput, msgs gs.Msgqueue, err *struct{ Head int64; Tail string }, waiter *struct{ Head AlPid[GsAck]; Tail int64 }) GsInState {
	return GsInState{Active: active, Buf: buf, Msgs: msgs, Err: err, Waiter: waiter}
}

// Per-stream server state: path, headers, chunks, windows, response queue, trailers, deadline, clen, and input.
type GsStream struct {
	Path string
	Headers map[string]string
	Chunks []string
	RecvBytes int64
	RecvWin int64
	Unacked int64
	RemoteClosed bool
	Watcher *AlPid[GsWatchMsg]
	SendWin int64
	RespStarted bool
	Out []string
	OutOff int64
	OutBytes int64
	Trailers *[]struct{ Head string; Tail string }
	Finished bool
	Waiter *struct{ Head AlPid[GsAck]; Tail int64 }
	Deadline int64
	RxAt int64
	Clen int64
	DataBytes int64
	In GsInState
}

func makeGsstream(path string, headers map[string]string, chunks []string, recvBytes int64, recvWin int64, unacked int64, remoteClosed bool, watcher *AlPid[GsWatchMsg], sendWin int64, respStarted bool, out []string, outOff int64, outBytes int64, trailers *[]struct{ Head string; Tail string }, finished bool, waiter *struct{ Head AlPid[GsAck]; Tail int64 }, deadline int64, rxAt int64, clen int64, dataBytes int64, in GsInState) GsStream {
	return GsStream{Path: path, Headers: headers, Chunks: chunks, RecvBytes: recvBytes, RecvWin: recvWin, Unacked: unacked, RemoteClosed: remoteClosed, Watcher: watcher, SendWin: sendWin, RespStarted: respStarted, Out: out, OutOff: outOff, OutBytes: outBytes, Trailers: trailers, Finished: finished, Waiter: waiter, Deadline: deadline, RxAt: rxAt, Clen: clen, DataBytes: dataBytes, In: in}
}

// Dispatch thunk of a running server: starts the method registered at path for one stream, as the entry of that
// stream's fresh handler actor. Its !e publishes the handler capabilities, so no dispatch here is dynamic. It should
// end by tail-calling grpc-dispatch-unary or grpc-dispatch-stream: work after the final status still holds an
// in-flight handler slot, with no stream deadline left to cancel it. A top-level function is spawned directly, so no
// closure is copied per call.
type GsDispatchOf = func(AlPid[GsMsg], int64, string, string, map[string]string) bool

// What a running server dispatches through: a caller-supplied thunk or a route table (use-routes
// selects). Both publish their handlers' effects as the covariant !e, so no call here is dynamic.
type GsDisp struct {
	Thunk GsDispatchOf
	Routes GrpcRoutesOf
	UseRoutes bool
}

func makeGsdisp(thunk GsDispatchOf, routes GrpcRoutesOf, useRoutes bool) GsDisp {
	return GsDisp{Thunk: thunk, Routes: routes, UseRoutes: useRoutes}
}

// Server connection coordinator state threaded through its actor loop; wbuf holds wire bytes (newest
// first), progress-at the last progress event, activity its count, rx-progress the body bytes since
// the last unit, and watchers every live handler watcher (cancelled ones included) with the stream it runs (0 once
// its stream finished); idle holds the watchers that reported their handler gone and may take a new stream.
type GsConn struct {
	Tr h2.H2transport
	Dec h2.Hpackctx
	Enc h2.Hpackctx
	Streams map[int64]GsStream
	LastSid int64
	ContSid int64
	ContChunks []string
	ContEs bool
	ConnRecvWin int64
	ConnUnacked int64
	ConnSendWin int64
	PeerInitWin int64
	PeerMaxFrame int64
	GotSettings bool
	GoawayIn bool
	Wbuf []string
	Wbytes int64
	RoutesDispatch GsDisp
	RoutesPaths map[string]int64
	Opts GrpcServerOpts
	PeerCert string
	PrefaceUntil int64
	ContAt int64
	ProgressAt int64
	Activity int64
	RxProgress int64
	BufBytes int64
	Watchers map[AlPid[GsWatchMsg]]int64
	Idle []AlPid[GsWatchMsg]
	Flood gc.Gsflood
}

func makeGsconn(tr h2.H2transport, dec h2.Hpackctx, enc h2.Hpackctx, streams map[int64]GsStream, lastSid int64, contSid int64, contChunks []string, contEs bool, connRecvWin int64, connUnacked int64, connSendWin int64, peerInitWin int64, peerMaxFrame int64, gotSettings bool, goawayIn bool, wbuf []string, wbytes int64, routesDispatch GsDisp, routesPaths map[string]int64, opts GrpcServerOpts, peerCert string, prefaceUntil int64, contAt int64, progressAt int64, activity int64, rxProgress int64, bufBytes int64, watchers map[AlPid[GsWatchMsg]]int64, idle []AlPid[GsWatchMsg], flood gc.Gsflood) GsConn {
	return GsConn{Tr: tr, Dec: dec, Enc: enc, Streams: streams, LastSid: lastSid, ContSid: contSid, ContChunks: contChunks, ContEs: contEs, ConnRecvWin: connRecvWin, ConnUnacked: connUnacked, ConnSendWin: connSendWin, PeerInitWin: peerInitWin, PeerMaxFrame: peerMaxFrame, GotSettings: gotSettings, GoawayIn: goawayIn, Wbuf: wbuf, Wbytes: wbytes, RoutesDispatch: routesDispatch, RoutesPaths: routesPaths, Opts: opts, PeerCert: peerCert, PrefaceUntil: prefaceUntil, ContAt: contAt, ProgressAt: progressAt, Activity: activity, RxProgress: rxProgress, BufBytes: bufBytes, Watchers: watchers, Idle: idle, Flood: flood}
}

// Result of applying a SETTINGS payload: err is 0 or an HTTP/2 error code.
type GsSet struct {
	Err int64
	St GsConn
}

func makeGsset(err int64, st GsConn) GsSet {
	return GsSet{Err: err, St: st}
}

// Result of one round-robin DATA drain pass.
type GsPass struct {
	St GsConn
	Progressed bool
}

func makeGspass(st GsConn, progressed bool) GsPass {
	return GsPass{St: st, Progressed: progressed}
}

// Percent-encode a status message for the grpc-message header.
func grpcPctEncode(s string) string {
	return gc.grpcPctEncode(s)
}

// Decode a percent-encoded grpc-message value.
func grpcPctDecode(s string) string {
	return gc.grpcPctDecode(s)
}

// Base64-encode binary metadata ("-bin" header values).
func grpcBase64Encode(s string) string {
	return gc.grpcBase64Encode(s)
}

// Decode padded or unpadded Base64 (gRPC binary metadata); nil when malformed.
func grpcBase64Decode(s string) *string {
	return gc.grpcBase64Decode(s)
}

// Read all decoded occurrences of a binary metadata key, in wire order.
func grpcBinaryMetadataValues(md map[string]string, k string) []string {
	return gc.grpcBinaryMetadataValues(md, k)
}

// Parse a grpc-timeout value into milliseconds; -1 when malformed.
func grpcParseTimeout(s string) int64 {
	return gc.grpcParseTimeout(s)
}

// Format a millisecond deadline as grpc-timeout ("250m", or whole seconds when too large).
func grpcFormatTimeout(ms int64) string {
	return gc.grpcFormatTimeout(ms)
}

// Map a non-200 HTTP status to a gRPC code (gRPC HTTP-to-gRPC status mapping).
func grpcHttpStatusToCode(status int64) int64 {
	return gc.grpcHttpStatusToCode(status)
}

// Build a unary handler reply.
func grpcReplyFull(payload string, status int64, message string, trailers map[string]string) GrpcReply {
	return makeGrpcreply(payload, status, message, trailers)
}

// Successful unary reply carrying payload and no custom trailers.
func grpcOk(payload string) GrpcReply {
	return makeGrpcreply(payload, 0, "", map[any]any{})
}

// Failed unary reply (sent as a trailers-only response).
func grpcError(status int64, message string) GrpcReply {
	return makeGrpcreply("", status, message, map[any]any{})
}

// Successful final status for a server-streaming handler.
func grpcStatusOk() GrpcStatus {
	return makeGrpcstatus(0, "", map[any]any{})
}

// Failed final status for a server-streaming handler.
func grpcStatusError(status int64, message string) GrpcStatus {
	return makeGrpcstatus(status, message, map[any]any{})
}

// An empty route table. It is pure, so covariance widens it into whatever effects its methods use.
func grpcNewRoutes() GrpcRoutesOf {
	var u map[string]GrpcUnaryM = map[any]any{}
	var s map[string]GrpcStreamM = map[any]any{}
	var c map[string]GrpcClientStreamM = map[any]any{}
	var b map[string]GrpcBidiM = map[any]any{}
	return makeGrpcroutesof(u, s, c, b, nil, nil)
}

// Build a route table from its unary and server-streaming method maps (back-compat constructor).
// !caps: !e
func makeGrpcroutes(unary map[string]GrpcUnaryM, stream map[string]GrpcStreamM) GrpcRoutesOf {
	var c map[string]GrpcClientStreamM = map[any]any{}
	var b map[string]GrpcBidiM = map[any]any{}
	return makeGrpcroutesof(unary, stream, c, b, nil, nil)
}

// Unary method map of a route table (back-compat accessor).
// !caps: !e
func grpcroutesUnary(routes GrpcRoutesOf) map[string]GrpcUnaryM {
	return grpcroutesofUnary(routes)
}

// Server-streaming method map of a route table (back-compat accessor).
// !caps: !e
func grpcroutesStream(routes GrpcRoutesOf) map[string]GrpcStreamM {
	return grpcroutesofStream(routes)
}

// Register a unary method under /<service>/<method> (replacing any method at that path).
// !caps: !e
func grpcRouteUnary(routes GrpcRoutesOf, service string, method string, f GrpcUnaryFnOf) GrpcRoutesOf {
	path := alCat("/", service, "/", method)
	return makeGrpcroutesof(
		alPut(grpcroutesofUnary(routes), path, makeGrpcunarym(f)),
		alDel(grpcroutesofStream(routes), path),
		alDel(grpcroutesofClientStream(routes), path),
		alDel(grpcroutesofBidi(routes), path),
		grpcroutesofInterceptors(routes),
		grpcroutesofPostInterceptors(routes),
	)
}

// Register a server-streaming method under /<service>/<method> (replacing any method at that path).
// !caps: !e
func grpcRouteStream(routes GrpcRoutesOf, service string, method string, f GrpcStreamFnOf) GrpcRoutesOf {
	path := alCat("/", service, "/", method)
	return makeGrpcroutesof(
		alDel(grpcroutesofUnary(routes), path),
		alPut(grpcroutesofStream(routes), path, makeGrpcstreamm(f)),
		alDel(grpcroutesofClientStream(routes), path),
		alDel(grpcroutesofBidi(routes), path),
		grpcroutesofInterceptors(routes),
		grpcroutesofPostInterceptors(routes),
	)
}

// Register a client-streaming method under /<service>/<method> (replacing any method at that path).
// !caps: !e
func grpcRouteClientStream(routes GrpcRoutesOf, service string, method string, f GrpcClientStreamFnOf) GrpcRoutesOf {
	path := alCat("/", service, "/", method)
	return makeGrpcroutesof(
		alDel(grpcroutesofUnary(routes), path),
		alDel(grpcroutesofStream(routes), path),
		alPut(grpcroutesofClientStream(routes), path, makeGrpcclientstreamm(f)),
		alDel(grpcroutesofBidi(routes), path),
		grpcroutesofInterceptors(routes),
		grpcroutesofPostInterceptors(routes),
	)
}

// Register a bidirectional streaming method under /<service>/<method> (replacing any method at that path).
// !caps: !e
func grpcRouteBidi(routes GrpcRoutesOf, service string, method string, f GrpcBidiFnOf) GrpcRoutesOf {
	path := alCat("/", service, "/", method)
	return makeGrpcroutesof(
		alDel(grpcroutesofUnary(routes), path),
		alDel(grpcroutesofStream(routes), path),
		alDel(grpcroutesofClientStream(routes), path),
		alPut(grpcroutesofBidi(routes), path, makeGrpcbidim(f)),
		grpcroutesofInterceptors(routes),
		grpcroutesofPostInterceptors(routes),
	)
}

// Prepend a pre-call server interceptor to routes (outermost added runs first for all RPC kinds).
// !caps: !e
func grpcWithInterceptor(routes GrpcRoutesOf, ic GrpcInterceptorOf) GrpcRoutesOf {
	return grpcroutesofWithInterceptors(
		routes,
		alCons(makeGrpcinterceptorm(ic), grpcroutesofInterceptors(routes)),
	)
}

// Prepend a post-call server interceptor to routes (runs after handler or denial for logging/trailers).
// !caps: !e
func grpcWithPostInterceptor(routes GrpcRoutesOf, ic GrpcPostInterceptorOf) GrpcRoutesOf {
	return grpcroutesofWithPostInterceptors(
		routes,
		alCons(makeGrpcpostinterceptorm(ic), grpcroutesofPostInterceptors(routes)),
	)
}

// Add every key of a method map to a path-mode map (1 = buffered request, 2 = streaming input).
// local
func pathSetAdd(ks []string, mode int64, acc map[string]int64) map[string]int64 {
	if (ks == nil) {
		return acc
	} else {
		return pathSetAdd(alTail(ks), mode, alPut(acc, alHead(ks), mode))
	}
}

// Registered method paths of a route table with dispatch mode (1 = unary/server-stream, 2 = client-stream/bidi).
// local
// !caps: !e
func routePaths(routes GrpcRoutesOf) map[string]int64 {
	return pathSetAdd(
		mapKeys(grpcroutesofUnary(routes)),
		1,
		pathSetAdd(
			mapKeys(grpcroutesofStream(routes)),
			1,
			pathSetAdd(
				mapKeys(grpcroutesofClientStream(routes)),
				2,
				pathSetAdd(mapKeys(grpcroutesofBidi(routes)), 2, map[any]any{}),
			),
		),
	)
}

// Convert a legacy bool path set to buffered-request mode entries.
// local
func boolPathsToModes(ps map[string]bool) map[string]int64 {
	return pathSetAdd(mapKeys(ps), 1, map[any]any{})
}

// Default server bounds: 4 MiB messages, 100 streams, no extra handler limit, acceptors 4 (unused),
// 10 s TLS handshakes, 15 s idle budget.
func grpcDefaultServerOpts() GrpcServerOpts {
	return makeGrpcserveropts(4194304, 4194304, 100, 0, 4, 10000, 15000)
}

// Largest gRPC message the 5-byte framing carries (16 MiB); max-recv and max-send are clamped to it.
func grpcMaxMessage() int64 {
	return 16777216
}

// Clamp v into [lo, hi], replacing a non-positive value with dflt first.
// local
func clampOpt(v int64, dflt int64, lo int64, hi int64) int64 {
	x := func() any { if (v > 0) { return v }; return dflt }()
	if (x < lo) {
		return lo
	} else if (x > hi) {
		return hi
	} else {
		return x
	}
}

// Normalize server bounds once at start: message limits within the framing limit, at least one
// stream, acceptors within 1..256, and positive handshake and idle budgets.
// local
func gsNormOpts(o GrpcServerOpts) GrpcServerOpts {
	return makeGrpcserveropts(
		clampOpt(grpcserveroptsMaxRecv(o), 4194304, 1, grpcMaxMessage()),
		clampOpt(grpcserveroptsMaxSend(o), 4194304, 1, grpcMaxMessage()),
		clampOpt(grpcserveroptsMaxStreams(o), 100, 1, 2147483647),
		func() any { if (grpcserveroptsMaxHandlerMs(o) > 0) { return gc.imin(grpcserveroptsMaxHandlerMs(o), 1000000000) }; return 0 }(),
		clampOpt(grpcserveroptsAcceptors(o), 4, 1, 256),
		clampOpt(grpcserveroptsHandshakeMs(o), 10000, 1, 86400000),
		clampOpt(grpcserveroptsIdleMs(o), 15000, 1, 86400000),
	)
}

// Consume an h2 TLS state through the one-shot handoff; nil on ALPN mismatch.
// !caps: (!io !actors !try)
func grpcH2TlsTransport(conn tls.Tlsconnection) *h2.H2transport {
	return gs.grpcH2TlsTransport(conn)
}

// Accept one TLS 1.3 connection on listener lfd with ALPN forced to "h2".
// !caps: (!io !fs-ro !actors !try)
func grpcH2StartTls(lfd int64, certDer string, key string, opts map[AlSym]string) *GrpcTlsLink {
	return gs.grpcH2StartTls(lfd, certDer, key, opts)
}

// Connect TLS 1.3 to host:port offering only ALPN "h2".
// !caps: (!io !fs-ro !actors !try)
func grpcH2ConnectTls(host string, port int64, sni string, opts map[AlSym]string) *GrpcTlsLink {
	return gs.grpcH2ConnectTls(host, port, sni, opts)
}

// Ask a TLS link's writer to send a KeyUpdate.
// !caps: !actors
func grpcH2TlsRekey(ctl AlPid[GrpcTlsCtl], requestPeer bool) bool {
	return gs.grpcH2TlsRekey(ctl, requestPeer)
}

// Decode frames, preserving the stream ID of a zero WINDOW_UPDATE for scoped validation.
// local
func gsDecodeFrame(buf string) h2.H2framedecoderes {
	return gs.gsDecodeFrameImpl(buf)
}

// If a mailbox cannot take the terminal message, kill the coordinator so the manager's monitor closes
// the transport exactly once (avoiding double-close on raw TCP fds).
// local
// !caps: (!actors !try)
func gsReaderAbort(coord AlPid[GsMsg]) AlSym {
	sup.exitActor(coord, alSym("kill"))
	return alSym("coord-unavailable")
}

// Forward EOF or a protocol error, with an out-of-band teardown on mailbox failure.
// local
// !caps: (!actors !try)
func gsReaderEnd(coord AlPid[GsMsg], code int64, detail string) AlSym {
	if alTruthy(gt.grpcSend(coord, GsInEnd{Code: code, Detail: detail})) {
		return alSym("input-ended")
	} else {
		return gsReaderAbort(coord)
	}
}

// Deliver one frame at a time, aborting when the coordinator cannot keep up.
// local
// !caps: (!io !actors !try)
func gsReaderLoop(tr h2.H2transport, buf string, coord AlPid[GsMsg]) AlSym {
	__xar_m := gsDecodeFrame(buf)
	if false {
		if (!(alTruthy(gt.grpcSend(coord, GsInFrame{Frame: frame, AtNs: net.acrMonotonicNs()})))) {
			return gsReaderAbort(coord)
		} else {
			__xar_msg := alRecvTimeout(20000) // recv-match
			if __xar_msg == nil {
				return gsReaderAbort(coord)
			} else {
				__xar_m_2 := alAt(__xar_msg, 1)
				if _, ok := __xar_m_2.(GsReadNext); ok {
					return gsReaderLoop(tr, rest, coord)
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
	if false {
		return gsReaderEnd(coord, code, detail)
	}
	if false {
		chunk := gt.trRead(tr, 65536)
		if ((chunk == nil) || (alLen(chunk) == 0)) {
			return gsReaderEnd(coord, 0, "eof")
		} else {
			return gsReaderLoop(tr, alCat(buf, chunk), coord)
		}
	}
	panic("non-exhaustive")
}

// Read and verify the 24-byte client connection preface, failing fast on the first mismatching byte.
// local
// !caps: (!io !actors !try)
func gsReaderPreface(tr h2.H2transport, buf string, coord AlPid[GsMsg]) AlSym {
	pre := h2.acrH2Preface()
	n := gc.imin(alLen(buf), 24)
	if (!(alEqual(alSub(buf, 0, n), alSub(pre, 0, n)))) {
		return gsReaderEnd(coord, 1, "invalid connection preface")
	} else if (alLen(buf) >= 24) {
		return gsReaderLoop(tr, alSub(buf, 24, alLen(buf)), coord)
	} else {
		chunk := gt.trRead(tr, 65536)
		if ((chunk == nil) || (alLen(chunk) == 0)) {
			return gsReaderEnd(coord, 0, "eof")
		} else {
			return gsReaderPreface(tr, alCat(buf, chunk), coord)
		}
	}
}

// Per-stream initial receive window advertised in our SETTINGS.
// local
func gsStreamWindow() int64 {
	return 1048576
}

// Connection receive window after our initial WINDOW_UPDATE.
// local
func gsConnWindow() int64 {
	return 16777216
}

// Queued response bytes above which a streaming handler's emit waits for the peer.
// local
func gsEmitBound() int64 {
	return 1048576
}

// Append wire bytes to the connection's output buffer.
// local
// !caps: !e
func gsPush(st GsConn, wire string) GsConn {
	return gsconnWithWbytes(
		gsconnWithWbuf(st, alCons(wire, gsconnWbuf(st))),
		alWrap((gsconnWbytes(st) + alLen(wire))),
	)
}

// HPACK-encode pairs (advancing the encoder state in wire order) and queue the header frames.
// local
// !caps: !e
func gsEmitHeaders(st GsConn, sid int64, pairs []struct{ Head string; Tail string }, es bool) GsConn {
	enc := h2.acrH2HpackEncode(gsconnEnc(st), pairs, true)
	return gsPush(
		gsconnWithEnc(st, alTail(enc)),
		gc.headerFrames(sid, alHead(enc), 0, gsconnPeerMaxFrame(st), es, true, nil),
	)
}

// Tell a waiting streaming handler whether its emit succeeded.
// local
// !caps: !actors
func gsAck(w *struct{ Head AlPid[GsAck]; Tail int64 }, ok bool) bool {
	if (w == nil) {
		_ = nil
	} else {
		send(alHead(w), GsAckOk{Token: alTail(w), Ok: ok})
	}
	return true
}

// Reply to a waiting streaming-input pull waiter.
// local
// !caps: !actors
func gsAckPull(w *struct{ Head AlPid[GsAck]; Tail int64 }, item GrpcRecvItem) bool {
	if (w == nil) {
		_ = nil
	} else {
		send(alHead(w), GsPullRes{Token: alTail(w), Item: item})
	}
	return true
}

// Forget stream sid: cancel its handler watcher, release buffered request bytes, and wake waiters.
// local
// !caps: (!actors !e)
func gsDrop(st GsConn, sid int64) GsConn {
	ss := gsconnStreams(st)
	if (!(alHas(ss, sid))) {
		return st
	} else {
		s := alGet(ss, sid)
		w := gsstreamWatcher(s)
		nbuf := gs.grpcBufSub(gsconnBufBytes(st), gsstreamRecvBytes(s))
		if (w == nil) {
			_ = nil
		} else {
			send(w, GsWatchCancel{Sid: sid})
		}
		gsAck(gsstreamWaiter(s), nil)
		gsAckPull(gsinstateWaiter(gsstreamIn(s)), gs.grpcrecverr(1, "stream cancelled"))
		return gsconnWithBufBytes(gsconnWithStreams(st, alDel(ss, sid)), nbuf)
	}
}

// Reset stream sid with err-code and forget it.
// local
// !caps: (!actors !e)
func gsReset(st GsConn, sid int64, errCode int64) GsConn {
	return gsDrop(gsPush(st, h2.acrH2FrameRstStream(sid, errCode)), sid)
}

// Reset stream sid while counting against the rapid-reset / MadeYouReset flood budget (GOAWAY ENHANCE_YOUR_CALM).
// local
// !caps: (!io !actors !try !e)
func gsResetChecked(st GsConn, sid int64, errCode int64) *GsConn {
	fl := gc.gsFloodReset(gsconnFlood(st))
	if (fl == nil) {
		return gsFatal(st, 11, "rapid reset flood")
	} else {
		return gsReset(gsconnWithFlood(st, fl), sid, errCode)
	}
}

// Send an HTTP-level error response (no gRPC status) and end the stream.
// local
// !caps: !e
func gsHttpError(st GsConn, sid int64, status int64) GsConn {
	return gsEmitHeaders(
		st,
		sid,
		[]any{alCons(":status", alStr(status)), alCons("content-type", "text/plain")},
		true,
	)
}

// Send a trailers-only gRPC response (HEADERS with :status 200, grpc-status and END_STREAM).
// local
// !caps: !e
func gsTrailersOnly(st GsConn, sid int64, status int64, message string, md map[string]string) GsConn {
	return gsEmitHeaders(st, sid, append(gc.respPairs(), gc.statusPairs(status, message, md)), true)
}

// Reject a new stream before its body: answer with a trailers-only status, and when the client is
// still sending, reset with NO_ERROR so it stops (the stream is then forgotten).
// local
// !caps: (!actors !e)
func gsReject(st GsConn, sid int64, es bool, status int64, message string) GsConn {
	st1 := gsTrailersOnly(st, sid, status, message, map[any]any{})
	return gsDrop(
		func() any { if alTruthy(es) { return st1 }; return gsPush(st1, h2.acrH2FrameRstStream(sid, 0)) }(),
		sid,
	)
}

// Reject with an HTTP status (405, 415) in the same way.
// local
// !caps: (!actors !e)
func gsRejectHttp(st GsConn, sid int64, es bool, status int64) GsConn {
	st1 := gsHttpError(st, sid, status)
	return gsDrop(
		func() any { if alTruthy(es) { return st1 }; return gsPush(st1, h2.acrH2FrameRstStream(sid, 0)) }(),
		sid,
	)
}

// Store an updated stream record.
// local
// !caps: !e
func gsPut(st GsConn, sid int64, s GsStream) GsConn {
	return gsconnWithStreams(st, alPut(gsconnStreams(st), sid, s))
}

// Largest DATA payload sent per frame, whatever SETTINGS_MAX_FRAME_SIZE the peer allows, so one frame
// can never overshoot the per-iteration drain cap.
// local
func gsDataFrameMax() int64 {
	return 16384
}

// Send one DATA frame for stream s when windows allow, returning the updated connection and stream.
// local
// !caps: !e
func gsSendOne(st GsConn, sid int64, s GsStream) GsPass {
	out := gsstreamOut(s)
	if (out == nil) {
		return makeGspass(st, nil)
	} else {
		head := alHead(out)
		off := gsstreamOutOff(s)
		rem := alWrap((alLen(head) - off))
		avail := gc.imin(
			gc.imin(gsconnConnSendWin(st), gsstreamSendWin(s)),
			gc.imin(gc.imin(gsconnPeerMaxFrame(st), gsDataFrameMax()), rem),
		)
		if (avail <= 0) {
			return makeGspass(st, nil)
		} else {
			noff := alWrap((off + avail))
			done := (noff >= alLen(head))
			s1 := gsstreamWithOutBytes(
				gsstreamWithOutOff(
					gsstreamWithOut(
						gsstreamWithSendWin(s, alWrap((gsstreamSendWin(s) - avail))),
						func() any { if alTruthy(done) { return alTail(out) }; return out }(),
					),
					func() any { if alTruthy(done) { return 0 }; return noff }(),
				),
				alWrap((gsstreamOutBytes(s) - avail)),
			)
			st1 := gsPush(
				gsBump(gsconnWithConnSendWin(st, alWrap((gsconnConnSendWin(st) - avail)))),
				h2.acrH2EncodeFrame(0, 0, sid, alSub(head, off, noff)),
			)
			return makeGspass(gsPut(st1, sid, s1), true)
		}
	}
}

// After DATA progress: release an emit waiter below the bound, and once all bytes are out send
// the pending trailers with END_STREAM (plus RST_STREAM NO_ERROR if client still sending) and drop.
// local
// !caps: (!actors !e)
func gsStreamTail(st GsConn, sid int64) GsConn {
	ss := gsconnStreams(st)
	if (!(alHas(ss, sid))) {
		return st
	} else {
		s := alGet(ss, sid)
		w := gsstreamWaiter(s)
		trl := gsstreamTrailers(s)
		if ((gsstreamOut(s) == nil) && (!(trl == nil))) {
			gsAck(w, true)
			st1 := func() any { if (w == nil) { return st }; return gsPut(st, sid, gsstreamWithWaiter(s, nil)) }()
			st2 := gsEmitHeaders(st1, sid, trl, true)
			return gsDrop(
				func() any { if alTruthy(gsstreamRemoteClosed(s)) { return st2 }; return gsPush(st2, h2.acrH2FrameRstStream(sid, 0)) }(),
				sid,
			)
		} else if ((!(w == nil)) && (gsstreamOutBytes(s) < gsEmitBound())) {
			gsAck(w, true)
			return gsPut(st, sid, gsstreamWithWaiter(s, nil))
		} else {
			return st
		}
	}
}

// One round-robin pass sending at most one DATA frame per stream in sids.
// local
// !caps: (!actors !e)
func gsDrainPass(st GsConn, sids []int64, progressed bool) GsPass {
	if (sids == nil) {
		return makeGspass(st, progressed)
	} else {
		sid := alHead(sids)
		s := alMapGetOr(gsconnStreams(st), sid, nil)
		if ((s == nil) ||
			((gsstreamOut(s) == nil) && (gsstreamTrailers(s) == nil) && (gsstreamWaiter(s) == nil))) {
			return gsDrainPass(st, alTail(sids), progressed)
		} else {
			r := gsSendOne(st, sid, s)
			st1 := gsStreamTail(gspassSt(r), sid)
			return gsDrainPass(st1, alTail(sids), alOr(progressed, func() any { return gspassProgressed(r) }))
		}
	}
}

// Most response DATA bytes queued by one drain, so the coordinator returns to its loop (deadlines,
// resets, window updates) between socket writes to a slow reader.
// local
func gsDrainCap() int64 {
	return 1048576
}

// Drain passes until nothing progresses or gs-drain-cap bytes left the connection window since win0.
// local
// !caps: (!actors !e)
func gsDrainFrom(st GsConn, win0 int64) GsConn {
	r := gsDrainPass(st, mapKeys(gsconnStreams(st)), nil)
	if (alTruthy(gspassProgressed(r)) &&
		(alWrap((win0 - gsconnConnSendWin(gspassSt(r)))) < gsDrainCap())) {
		return gsDrainFrom(gspassSt(r), win0)
	} else {
		return gspassSt(r)
	}
}

// Send queued DATA round-robin until everything is out, the windows block, or the drain cap is hit.
// local
// !caps: (!actors !e)
func gsDrain(st GsConn) GsConn {
	return gsDrainFrom(st, gsconnConnSendWin(st))
}

// True when some stream still has queued DATA the current windows allow sending.
// local
// !caps: !e
func gsSendableP(st GsConn, ks []int64) bool {
	if ((ks == nil) || (gsconnConnSendWin(st) <= 0)) {
		return nil
	} else if alTruthy(func() any {
		s := alGet(gsconnStreams(st), alHead(ks))
		return ((!(gsstreamOut(s) == nil)) && (gsstreamSendWin(s) > 0))
	}()) {
		return true
	} else {
		return gsSendableP(st, alTail(ks))
	}
}

// Queue one encoded gRPC message on stream sid, sending the response HEADERS first if needed.
// local
// !caps: !e
func gsQueueMsg(st GsConn, sid int64, s GsStream, wire string) GsConn {
	st1 := func() any { if alTruthy(gsstreamRespStarted(s)) { return st }; return gsEmitHeaders(st, sid, gc.respPairs(), nil) }()
	s1 := gsstreamWithOutBytes(
		gsstreamWithOut(gsstreamWithRespStarted(s, true), append(gsstreamOut(s), []any{wire})),
		alWrap((gsstreamOutBytes(s) + alLen(wire))),
	)
	return gsPut(st1, sid, s1)
}

// Handle a streamed message from a server-streaming handler.
// local
// !caps: (!actors !e)
func gsOnEmit(st GsConn, sid int64, data string, replyTo AlPid[GsAck], token int64) GsConn {
	ss := gsconnStreams(st)
	waiter := alCons(replyTo, token)
	if ((!(alHas(ss, sid))) ||
		alTruthy(gsstreamFinished(alGet(ss, sid))) ||
		(!(gsstreamWaiter(alGet(ss, sid)) == nil))) {
		gsAck(waiter, nil)
		return st
	} else if (alLen(data) > grpcserveroptsMaxSend(gsconnOpts(st))) {
		gsAck(waiter, nil)
		return gsOnFinish(st, sid, 8, "response message exceeds max send message size", "", nil, map[any]any{})
	} else {
		_ = pb.grpcEncodeFrame(nil, data)
		if false {
			gsAck(waiter, nil)
			return gsOnFinish(st, sid, 8, "response message exceeds gRPC framing limit", "", nil, map[any]any{})
		}
		if false {
			st1 := gsQueueMsg(st, sid, alGet(ss, sid), wire)
			s1 := alGet(gsconnStreams(st1), sid)
			st2 := gsPut(st1, sid, gsstreamWithWaiter(s1, waiter))
			return gsDrain(st2)
		}
		panic("non-exhaustive")
	}
}

// Handle a handler's final status: the first one wins; unary success sends HEADERS + DATA + trailers,
// and any status before response headers becomes a trailers-only response.
// local
// !caps: (!actors !e)
func gsOnFinish(st GsConn, sid int64, status int64, message string, payload string, unary bool, md map[string]string) GsConn {
	ss := gsconnStreams(st)
	if ((!(alHas(ss, sid))) || alTruthy(gsstreamFinished(alGet(ss, sid)))) {
		return st
	} else {
		tooBig := alAnd(
			unary,
			func() any {
				return ((status == 0) && (alLen(payload) > grpcserveroptsMaxSend(gsconnOpts(st))))
			},
		)
		framed := func() any {
			if (alTruthy(unary) && (status == 0) && (!alTruthy(tooBig))) {
				_ = pb.grpcEncodeFrame(nil, payload)
				if false {
					return w
				}
				if false {
					return nil
				}
				return nil
			} else {
				return ""
			}
		}()
		status1 := func() any { if (alTruthy(tooBig) || (framed == nil)) { return 8 }; return status }()
		message1 := func() any {
			if alTruthy(tooBig) {
				return "response exceeds max send message size"
			} else if (framed == nil) {
				return "response exceeds gRPC framing limit"
			} else {
				return message
			}
		}()
		wire := func() any { if (framed == nil) { return "" }; return framed }()
		st1 := gsBump(func() any { if (alLen(wire) > 0) { return gsQueueMsg(st, sid, alGet(ss, sid), wire) }; return st }())
		s1 := alGet(gsconnStreams(st1), sid)
		if ((!alTruthy(gsstreamRespStarted(s1))) && (gsstreamOut(s1) == nil)) {
			st2 := gsTrailersOnly(st1, sid, status1, message1, md)
			return gsDrop(
				func() any { if alTruthy(gsstreamRemoteClosed(s1)) { return st2 }; return gsPush(st2, h2.acrH2FrameRstStream(sid, 0)) }(),
				sid,
			)
		} else {
			in1 := gsstreamIn(s1)
			nbuf := gs.grpcBufSub(gsconnBufBytes(st1), gsstreamRecvBytes(s1))
			s2 := gsstreamWithRecvBytes(
				gsstreamWithIn(
					gsstreamWithFinished(gsstreamWithTrailers(s1, gc.statusPairs(status1, message1, md)), true),
					makeGsinstate(gsinstateActive(in1), gs.grpcInputEmpty(), gs.mqEmpty(), nil, nil),
				),
				0,
			)
			gsAckPull(gsinstateWaiter(in1), gs.grpcrecverr(1, "stream closed"))
			return gsDrain(gsPut(gsconnWithBufBytes(st1, nbuf), sid, s2))
		}
	}
}

// Credit stream receive window based solely on complete unconsumed queued messages (excluding the
// in-progress frame in buf so large single messages up to max-recv never deadlock), charging
// 64 B per-message overhead and enforcing mq-max-queued-msgs against zero-length message DoS.
// local
// !caps: !e
func gsCreditStreamIn(st GsConn, sid int64) GsConn {
	ss := gsconnStreams(st)
	if (!(alHas(ss, sid))) {
		return st
	} else {
		s := alGet(ss, sid)
		in := gsstreamIn(s)
		un := gsstreamUnacked(s)
		mq := gsinstateMsgs(in)
		if ((!alTruthy(gsstreamRemoteClosed(s))) &&
			(un >= alWrap(alDiv(gsStreamWindow(), 4))) &&
			(gs.mqPressureBytes(mq) < alWrap(alDiv(gsStreamWindow(), 2))) &&
			(gs.msgqueueCount(mq) < gs.mqMaxQueuedMsgs())) {
			s1 := gsstreamWithUnacked(gsstreamWithRecvWin(s, alWrap((gsstreamRecvWin(s) + un))), 0)
			return gsPush(gsPut(st, sid, s1), h2.acrH2FrameWindowUpdate(sid, un))
		} else {
			return st
		}
	}
}

// Handle GsPull from a client-streaming or bidi handler: pop buffered message in O(1), return EOF/error, or park.
// local
// !caps: (!actors !e)
func gsOnPull(st GsConn, sid int64, replyTo AlPid[GsAck], token int64) GsConn {
	ss := gsconnStreams(st)
	w := alCons(replyTo, token)
	if ((!(alHas(ss, sid))) || alTruthy(gsstreamFinished(alGet(ss, sid)))) {
		gsAckPull(w, gs.grpcrecverr(1, "stream closed"))
		return st
	} else {
		s := alGet(ss, sid)
		in := gsstreamIn(s)
		mq := gsinstateMsgs(in)
		err := gsinstateErr(in)
		if (!alTruthy(gs.mqEmptyP(mq))) {
			pr := gs.mqPop(mq)
			m := alHead(pr)
			newHeld := gs.grpcInBuffered(gsinstateBuf(in), alTail(pr))
			nbuf := alWrap((gs.grpcBufSub(gsconnBufBytes(st), gsstreamRecvBytes(s)) + newHeld))
			if (!(m == nil)) {
				gsAckPull(w, gs.grpcrecvmsg(m))
			}
			return gsCreditStreamIn(
				gsPut(
					gsconnWithBufBytes(st, nbuf),
					sid,
					gsstreamWithRecvBytes(gsstreamWithIn(s, gsinstateWithMsgs(in, alTail(pr))), newHeld),
				),
				sid,
			)
		} else if (!(err == nil)) {
			gsAckPull(w, gs.grpcrecverr(alHead(err), alTail(err)))
			return st
		} else if alTruthy(gsstreamRemoteClosed(s)) {
			gsAckPull(w, gs.grpcrecveof())
			return st
		} else {
			if (!(gsinstateWaiter(in) == nil)) {
				gsAckPull(gsinstateWaiter(in), gs.grpcrecverr(1, "superseded recv"))
			}
			return gsPut(st, sid, gsstreamWithIn(s, gsinstateWithWaiter(in, w)))
		}
	}
}

// Retract a timed-out pull waiter on stream sid without closing the stream.
// local
// !caps: !e
func gsCancelPull(st GsConn, sid int64, token int64) GsConn {
	s := alMapGetOr(gsconnStreams(st), sid, nil)
	if (s == nil) {
		return st
	} else {
		in := gsstreamIn(s)
		w := gsinstateWaiter(in)
		if ((!(w == nil)) && (alTail(w) == token)) {
			return gsPut(st, sid, gsstreamWithIn(s, gsinstateWithWaiter(in, nil)))
		} else {
			return st
		}
	}
}

// Run a unary handler in its actor and report its final status and payload.
// local
// !caps: (!io !actors !e)
func gsRunUnary(coord AlPid[GsMsg], sid int64, f func(string, map[string]string) GrpcReply, req string, md map[string]string) bool {
	r := f(req, md)
	send(
		coord,
		GsFinish{Sid: sid, Status: grpcreplyStatus(r), Message: grpcreplyMessage(r), Payload: grpcreplyPayload(r), Unary: true, Trailers: grpcreplyTrailers(r)},
	)
	return true
}

// Run a server-streaming handler in its actor with a synchronous emit, then report its final status.
// local
// !caps: (!io !actors !e)
func gsRunStream(coord AlPid[GsMsg], sid int64, f func(string, map[string]string, GrpcEmitter) GrpcStatus, req string, md map[string]string) bool {
	var me AlPid[GsAck] = self()
	r := f(req, md, makeGrpcemitter(coord, sid, me))
	send(
		coord,
		GsFinish{Sid: sid, Status: grpcstatusStatus(r), Message: grpcstatusMessage(r), Payload: "", Unary: nil, Trailers: grpcstatusTrailers(r)},
	)
	return true
}

// Run a typed unary handler for stream sid, for a GsDispatchOf thunk: !e publishes the handler's
// capabilities, so a typed server dispatches its methods with no dynamic call at all.
// !caps: (!io !actors !e)
func grpcDispatchUnary(coord AlPid[GsMsg], sid int64, f func(string, map[string]string) GrpcReply, req string, md map[string]string) bool {
	return gsRunUnary(coord, sid, f, req, md)
}

// Run a typed server-streaming handler for stream sid, for a GsDispatchOf thunk.
// !caps: (!io !actors !e)
func grpcDispatchStream(coord AlPid[GsMsg], sid int64, f func(string, map[string]string, GrpcEmitter) GrpcStatus, req string, md map[string]string) bool {
	return gsRunStream(coord, sid, f, req, md)
}

// Discard acknowledgements from earlier emits without extending the current wait.
// local
// !caps: (!io !actors)
func gsAwaitEmit(coord AlPid[GsMsg], sid int64, token int64, until int64) bool {
	left := gc.msUntil(until, net.acrMonotonicNs())
	if (left == 0) {
		send(coord, GsEmitCancel{Sid: sid, Token: token})
		return nil
	} else {
		__xar_msg := alRecvTimeout(left) // recv-match
		if __xar_msg == nil {
			send(coord, GsEmitCancel{Sid: sid, Token: token})
			return nil
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(GsAckOk); ok {
				tok := __xar_v.Token
				_ = tok
				ok := __xar_v.Ok
				_ = ok
				if (tok == token) {
					return ok
				}
			}
			if _, ok := __xar_m.(GsAckOk); ok {
				return gsAwaitEmit(coord, sid, token, until)
			}
			panic("non-exhaustive")
		}
	}
}

// Wait for this emit only. Timeout retracts its waiter by terminating the stream if still pending.
// !caps: (!io !actors)
func grpcEmit(em GrpcEmitter, msg string) bool {
	coord := grpcemitterCoord(em)
	sid := grpcemitterSid(em)
	token := net.acrMonotonicNs()
	send(coord, GsEmit{Sid: sid, Data: msg, ReplyTo: grpcemitterMe(em), Token: token})
	return gsAwaitEmit(coord, sid, token, alWrap((token + 60000000000)))
}

// Send one framed response message from a bidirectional streaming handler; nil on client-stream or failure.
// !caps: (!io !actors)
func grpcStreamSend(strm GrpcStream, msg string) bool {
	if (!alTruthy(grpcstreamCanSend(strm))) {
		return nil
	} else {
		var me AlPid[GsAck] = self()
		coord := grpcstreamCoord(strm)
		sid := grpcstreamSid(strm)
		token := net.acrMonotonicNs()
		send(coord, GsEmit{Sid: sid, Data: msg, ReplyTo: me, Token: token})
		return gsAwaitEmit(coord, sid, token, alWrap((token + 60000000000)))
	}
}

// Discard stale pull replies and wait up to until for token's GrpcRecvItem.
// local
// !caps: (!io !actors)
func gsAwaitPull(coord AlPid[GsMsg], sid int64, token int64, until int64) GrpcRecvItem {
	left := gc.msUntil(until, net.acrMonotonicNs())
	if (left == 0) {
		send(coord, GsPullCancel{Sid: sid, Token: token})
		return gs.grpcrecverr(4, "recv timeout")
	} else {
		__xar_msg := alRecvTimeout(left) // recv-match
		if __xar_msg == nil {
			send(coord, GsPullCancel{Sid: sid, Token: token})
			return gs.grpcrecverr(4, "recv timeout")
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if __xar_v, ok := __xar_m.(GsPullRes); ok {
				tok := __xar_v.Token
				_ = tok
				item := __xar_v.Item
				_ = item
				if (tok == token) {
					return item
				}
			}
			if _, ok := __xar_m.(GsPullRes); ok {
				return gsAwaitPull(coord, sid, token, until)
			}
			panic("non-exhaustive")
		}
	}
}

// Receive the next client message (or EOF/error) on a client-stream or bidi handler within timeout-ms.
// !caps: (!io !actors)
func grpcStreamRecvTimeout(strm GrpcStream, timeoutMs int64) GrpcRecvItem {
	var me AlPid[GsAck] = self()
	coord := grpcstreamCoord(strm)
	sid := grpcstreamSid(strm)
	token := net.acrMonotonicNs()
	ms := func() any { if (timeoutMs > 0) { return gc.imin(timeoutMs, 86400000) }; return 60000 }()
	send(coord, GsPull{Sid: sid, ReplyTo: me, Token: token})
	return gsAwaitPull(coord, sid, token, alWrap((token + alWrap((ms * 1000000)))))
}

// Receive the next client message (or EOF/error) on a client-stream or bidi handler.
// !caps: (!io !actors)
func grpcStreamRecv(strm GrpcStream) GrpcRecvItem {
	return grpcStreamRecvTimeout(strm, 60000)
}

// Run pre-call interceptors in order, threading modified metadata or short-circuiting on denial.
// local
// !caps: !e
func gsRunPre(ics []GrpcInterceptorM, info GrpcCallInfo) GrpcInterceptRes {
	if (ics == nil) {
		return GrpcInterceptAllow{Md: grpccallinfoMetadata(info)}
	} else {
		__xar_m := grpcinterceptormF(alHead(ics))(info)
		if __xar_v, ok := __xar_m.(GrpcInterceptAllow); ok {
			md1 := __xar_v.Md
			_ = md1
			return gsRunPre(alTail(ics), grpccallinfoWithMetadata(info, md1))
		}
		if __xar_v, ok := __xar_m.(GrpcInterceptDeny); ok {
			code := __xar_v.Status
			_ = code
			msg := __xar_v.Message
			_ = msg
			trl := __xar_v.Trailers
			_ = trl
			return GrpcInterceptDeny{Status: code, Message: msg, Trailers: trl}
		}
		panic("non-exhaustive")
	}
}

// Run post-call interceptors in order, threading response trailers.
// local
// !caps: !e
func gsRunPost(pics []GrpcPostInterceptorM, info GrpcCallInfo, status int64, msg string, trl map[string]string) map[string]string {
	if (pics == nil) {
		return trl
	} else {
		return gsRunPost(
			alTail(pics),
			info,
			status,
			msg,
			grpcpostinterceptormF(alHead(pics))(info, status, msg, trl),
		)
	}
}

// Identify the RPC kind registered for path in routes.
// local
// !caps: !e
func gsRouteKind(routes GrpcRoutesOf, path string) AlSym {
	if alHas(grpcroutesofUnary(routes), path) {
		return alSym("unary")
	} else if alHas(grpcroutesofStream(routes), path) {
		return alSym("server-stream")
	} else if alHas(grpcroutesofClientStream(routes), path) {
		return alSym("client-stream")
	} else {
		return alSym("bidi")
	}
}

// Run post-call interceptors and send GsFinish to the connection coordinator.
// local
// !caps: (!actors !e)
func gsFinishSend(coord AlPid[GsMsg], sid int64, pics []GrpcPostInterceptorM, info GrpcCallInfo, status int64, msg string, payload string, unary bool, trl map[string]string) bool {
	trl1 := gsRunPost(pics, info, status, msg, trl)
	send(
		coord,
		GsFinish{Sid: sid, Status: status, Message: msg, Payload: payload, Unary: unary, Trailers: trl1},
	)
	return true
}

// Run the method registered at path (unary, server-stream, client-stream, or bidi) wrapped by any
// configured pre/post interceptors.
// local
// !caps: (!io !actors !e)
func gsRunHandler(coord AlPid[GsMsg], sid int64, routes GrpcRoutesOf, path string, req string, md map[string]string, deadline int64) bool {
	kind := gsRouteKind(routes, path)
	info0 := makeGrpccallinfo(path, md, deadline, kind)
	pics := grpcroutesofPostInterceptors(routes)
	__xar_m := gsRunPre(grpcroutesofInterceptors(routes), info0)
	if __xar_v, ok := __xar_m.(GrpcInterceptDeny); ok {
		code := __xar_v.Status
		_ = code
		msg := __xar_v.Message
		_ = msg
		trl := __xar_v.Trailers
		_ = trl
		return gsFinishSend(coord, sid, pics, info0, code, msg, "", nil, trl)
	}
	if __xar_v, ok := __xar_m.(GrpcInterceptAllow); ok {
		md1 := __xar_v.Md
		_ = md1
		info1 := grpccallinfoWithMetadata(info0, md1)
		if alEq(kind, alSym("unary")) {
			r := (grpcunarymF(alGet(grpcroutesofUnary(routes), path)))(req, md1)
			return gsFinishSend(
				coord,
				sid,
				pics,
				info1,
				grpcreplyStatus(r),
				grpcreplyMessage(r),
				grpcreplyPayload(r),
				true,
				grpcreplyTrailers(r),
			)
		} else if alEq(kind, alSym("server-stream")) {
			var me AlPid[GsAck] = self()
			r := (grpcstreammF(alGet(grpcroutesofStream(routes), path)))(req, md1, makeGrpcemitter(coord, sid, me))
			return gsFinishSend(
				coord,
				sid,
				pics,
				info1,
				grpcstatusStatus(r),
				grpcstatusMessage(r),
				"",
				nil,
				grpcstatusTrailers(r),
			)
		} else if alEq(kind, alSym("client-stream")) {
			r := (grpcclientstreammF(alGet(grpcroutesofClientStream(routes), path)))(md1, makeGrpcstream(coord, sid, nil))
			return gsFinishSend(
				coord,
				sid,
				pics,
				info1,
				grpcreplyStatus(r),
				grpcreplyMessage(r),
				grpcreplyPayload(r),
				true,
				grpcreplyTrailers(r),
			)
		} else {
			r := (grpcbidimF(alGet(grpcroutesofBidi(routes), path)))(md1, makeGrpcstream(coord, sid, true))
			return gsFinishSend(
				coord,
				sid,
				pics,
				info1,
				grpcstatusStatus(r),
				grpcstatusMessage(r),
				"",
				nil,
				grpcstatusTrailers(r),
			)
		}
	}
	panic("non-exhaustive")
}

// Placeholder thunk stored by a route-table dispatch source; it is never called.
// local
// !caps: !e
func gsNoDispatch(coord AlPid[GsMsg], sid int64, path string, req string, md map[string]string) bool {
	return nil
}

// Kill the handler and exit only once it is really gone (a handler in dirty I/O dies late), so the
// watcher's exit, which frees the coordinator's in-flight slot, never precedes the handler's.
// local
// !caps: (!actors !try)
func gsKillHandler(hp AlPid[GsAck]) AlSym {
	sup.exitActor(hp, alSym("kill"))
	__xar_msg := alRecv() // recv-match
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		if alEqual(p, hp) {
			return alSym("cancelled")
		}
	}
	panic("non-exhaustive")
}

// Run post-call interceptors on handler crash safely inside xa-try, returning updated trailers.
// local
// !caps: (!e !try)
func gsCrashTrailers(dispatch GsDisp, info GrpcCallInfo) map[string]string {
	if (!alTruthy(gsdispUseRoutes(dispatch))) {
		return map[string]string{}
	} else {
		pics := grpcroutesofPostInterceptors(gsdispRoutes(dispatch))
		r := func() any {
			if (pics == nil) {
				return nil
			} else {
				return xaTry(
					func() map[string]string {
						return gsRunPost(pics, info, 2, "handler crashed", map[any]any{})
					},
				)
			}
		}()
		if (vecp(r) && alEq(alAt(r, 0), alSym("ok"))) {
			return alAt(r, 1)
		} else {
			return map[string]string{}
		}
	}
}

// Supervise the fresh handler of stream sid: kill it when the stream is cancelled or the coordinator exits.
// Once it is gone, report the watcher idle after a normal exit (its final status was sent first), or run
// post-interceptors and report any other exit as a crash.
// local
// !caps: (!io !actors !e !try)
func gsWatch(coord AlPid[GsMsg], dispatch GsDisp, sid int64, hp AlPid[GsAck], info GrpcCallInfo) AlSym {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(GsWatchCancel); ok {
		c := __xar_v.Sid
		_ = c
		if ((c == sid) || (c == 0)) {
			return gsKillHandler(hp)
		}
	}
	if _, ok := __xar_msg.(GsWatchCancel); ok {
		return gsWatch(coord, dispatch, sid, hp, info)
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		if alEqual(p, coord) {
			return gsKillHandler(hp)
		}
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		reason := alHead(alTail(alTail(__xar_msg)))
		_ = reason
		if alEqual(p, hp) {
			if (!(alEq(reason, alSym("normal")))) {
				{
					trl := gsCrashTrailers(dispatch, info)
					if alTruthy(gt.grpcSend(
						coord,
						GsFinish{Sid: sid, Status: 2, Message: "handler crashed", Payload: "", Unary: nil, Trailers: trl},
					)) {
						_ = nil
					} else {
						sup.exitActor(coord, alSym("kill"))
					}
				}
				return alSym("crashed")
			} else if alTruthy(gt.grpcSend(coord, GsWatchIdle{W: self()})) {
				return gsWatchIdle(coord, dispatch)
			} else {
				sup.exitActor(coord, alSym("kill"))
				return alSym("crashed")
			}
		}
	}
	panic("non-exhaustive")
}

// An idle pooled watcher: run the next stream in a fresh handler actor (so no mailbox, link or monitor of one
// call reaches the next), or exit when stopped or when the coordinator exits.
// local
// !caps: (!io !actors !e !try)
func gsWatchIdle(coord AlPid[GsMsg], dispatch GsDisp) AlSym {
	__xar_msg := alRecv() // recv-match
	if __xar_v, ok := __xar_msg.(GsWatchRun); ok {
		sid := __xar_v.Sid
		_ = sid
		path := __xar_v.Path
		_ = path
		req := __xar_v.Req
		_ = req
		md := __xar_v.Md
		_ = md
		deadline := __xar_v.Deadline
		_ = deadline
		kind := func() any { if alTruthy(gsdispUseRoutes(dispatch)) { return gsRouteKind(gsdispRoutes(dispatch), path) }; return alSym("unary") }()
		info := makeGrpccallinfo(path, md, deadline, kind)
		hp := gsSpawnHandler(coord, dispatch, sid, path, req, md, deadline)
		monitor(hp)
		return gsWatch(coord, dispatch, sid, hp, info)
	}
	if __xar_v, ok := __xar_msg.(GsWatchCancel); ok {
		c := __xar_v.Sid
		_ = c
		if (c == 0) {
			return alSym("stopped")
		}
	}
	if _, ok := __xar_msg.(GsWatchCancel); ok {
		return gsWatchIdle(coord, dispatch)
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		if alEqual(p, coord) {
			return alSym("coordinator-down")
		}
	}
	panic("non-exhaustive")
}

// Spawn a dispatch thunk as the entry of a fresh handler actor with plain arguments: a top-level function is
// spawned without copying any closure (a capturing lambda still has its captures copied).
// local
// !caps: (!io !actors !e)
func gsSpawnThunk(thunk GsDispatchOf, coord AlPid[GsMsg], sid int64, path string, req string, md map[string]string) AlPid[GsAck] {
	return spawn(thunk, []any{coord, sid, path, req, md})
}

// Spawn the fresh handler actor of one stream: the server's dispatch thunk itself, or a closure over its route
// table (spawning a closure copies what it captures). Watchers run no user code.
// local
// !caps: (!io !actors !e !try)
func gsSpawnHandler(coord AlPid[GsMsg], disp GsDisp, sid int64, path string, req string, md map[string]string, deadline int64) AlPid[GsAck] {
	if alTruthy(gsdispUseRoutes(disp)) {
		routes := gsdispRoutes(disp)
		return spawn(
			func() any {
				return gsRunHandler(coord, sid, routes, path, req, md, deadline)
			},
			nil,
		)
	} else {
		return gsSpawnThunk(gsdispThunk(disp), coord, sid, path, req, md)
	}
}

// Spawn a pooled watcher. Watchers outlive their streams (only their handlers are per call), so a busy
// connection spawns one actor per RPC rather than two.
// local
// !caps: (!io !actors !e !try)
func gsSpawnWatcher(coord AlPid[GsMsg], dispatch GsDisp) AlPid[GsWatchMsg] {
	return spawn(
		func() any {
			monitor(coord)
			return gsWatchIdle(coord, dispatch)
		},
		nil,
	)
}

// Idle watchers a connection keeps for reuse (never more than max-streams); a watcher reporting idle past this
// bound is stopped.
// local
func gsPoolCap() int64 {
	return 64
}

// Live watchers that are not idle: running a handler, finishing one, or being cancelled.
// local
// !caps: !e
func gsBusyHandlers(st GsConn) int64 {
	return alWrap((alLen(gsconnWatchers(st)) - alLen(gsconnIdle(st))))
}

// Run stream sid through an idle watcher, or a new monitored one, and record it on the stream.
// local
// !caps: (!io !actors !e !try)
func gsStartHandler(st GsConn, sid int64, s0 GsStream, req string, md map[string]string) GsConn {
	idle := gsconnIdle(st)
	var w AlPid[GsWatchMsg] = func() any { if (idle == nil) { return gsSpawnWatcher(self(), gsconnRoutesDispatch(st)) }; return alHead(idle) }()
	if (idle == nil) {
		monitor(w)
	}
	send(
		w,
		GsWatchRun{Sid: sid, Path: gsstreamPath(s0), Req: req, Md: md, Deadline: gsstreamDeadline(s0)},
	)
	return gsPut(
		gsBump(
			gsconnWithWatchers(
				gsconnWithIdle(st, func() any { if (idle == nil) { return idle }; return alTail(idle) }()),
				alPut(gsconnWatchers(st), w, sid),
			),
		),
		sid,
		gsstreamWithWatcher(s0, w),
	)
}

// Unlink watcher w from stream sid, if the stream still names it, so completing or dropping the stream no
// longer cancels a watcher whose handler already finished.
// local
// !caps: !e
func gsDetach(st GsConn, sid int64, w AlPid[GsWatchMsg]) GsConn {
	s := alMapGetOr(gsconnStreams(st), sid, nil)
	if ((s == nil) || (!(alEqual(gsstreamWatcher(s), w)))) {
		return st
	} else {
		return gsPut(st, sid, gsstreamWithWatcher(s, nil))
	}
}

// A handler reported stream sid's final status: unlink the stream's watcher first (it reports idle once the
// handler is gone).
// local
// !caps: !e
func gsFinishedBy(st GsConn, sid int64) GsConn {
	s := alMapGetOr(gsconnStreams(st), sid, nil)
	w := func() any { if (s == nil) { return nil }; return gsstreamWatcher(s) }()
	if ((w == nil) || (!(alEqual(alMapGetOr(gsconnWatchers(st), w, 0), sid)))) {
		return st
	} else {
		return gsDetach(gsconnWithWatchers(st, alPut(gsconnWatchers(st), w, 0)), sid, w)
	}
}

// A watcher's handler exited normally: fail its stream if no final status arrived first (a handler that ended
// itself early), then pool the watcher, or stop it past the pool bound.
// local
// !caps: (!actors !e)
func gsWatcherIdle(st GsConn, w AlPid[GsWatchMsg]) GsConn {
	sid := alMapGetOr(gsconnWatchers(st), w, -1)
	if (sid < 0) {
		return st
	} else {
		s := alMapGetOr(gsconnStreams(st), sid, nil)
		st0 := gsconnWithWatchers(st, alPut(gsconnWatchers(st), w, 0))
		st1 := func() any {
			if ((s == nil) || (!(alEqual(gsstreamWatcher(s), w)))) {
				return st0
			} else {
				return gsOnFinish(
					gsDetach(st0, sid, w),
					sid,
					2,
					"handler exited without a status",
					"",
					nil,
					map[any]any{},
				)
			}
		}()
		if (alLen(gsconnIdle(st1)) >= gc.imin(gsPoolCap(), grpcserveroptsMaxStreams(gsconnOpts(st1)))) {
			send(w, GsWatchCancel{Sid: 0})
			return st1
		} else {
			return gsconnWithIdle(st1, alCons(w, gsconnIdle(st1)))
		}
	}
}

// Handler metadata: request headers with "-bin" values decoded, client-sent grpc-peer-cert-bin
// removed, and the verified mTLS client certificate (DER) added under grpc-peer-cert-bin.
// local
// !caps: !e
func gsHandlerMd(st GsConn, hdrs map[string]string) map[string]string {
	md := gc.mdDecode(alDel(alDel(hdrs, "grpc-peer-cert-bin"), "grpc-peer-cert"))
	if (alLen(gsconnPeerCert(st)) == 0) {
		return md
	} else {
		return alNarrow[map[string]string](alPut(md, "grpc-peer-cert-bin", gsconnPeerCert(st)))
	}
}

// Calculate one RPC deadline from the first HEADERS, including the configured server cap.
// Clamps effective duration to 1_000_000_000 ms (~11.5 days) so ns conversion never wraps i64.
// local
// !caps: !e
func gsDeadline(st GsConn, hdrs map[string]string, atNs int64) int64 {
	cap_2 := grpcserveroptsMaxHandlerMs(gsconnOpts(st))
	tmo := func() any { if alHas(hdrs, "grpc-timeout") { return grpcParseTimeout(hdrs["grpc-timeout"]) }; return -1 }()
	eff0 := func() any {
		if (tmo < 0) {
			if (cap_2 > 0) {
				return cap_2
			} else {
				return -1
			}
		} else if (cap_2 > 0) {
			return gc.imin(cap_2, tmo)
		} else {
			return tmo
		}
	}()
	eff := func() any { if (eff0 > 1000000000) { return 1000000000 }; return eff0 }()
	if (eff < 0) {
		return 0
	} else {
		return alWrap((atNs + alWrap((eff * 1000000))))
	}
}

// Detect expiration without treating the zero sentinel as an elapsed deadline.
// local
func gsExpiredP(s GsStream, now int64) bool {
	return ((gsstreamDeadline(s) > 0) && (gsstreamDeadline(s) <= now))
}

// Drop unsent DATA at expiration. Reset if sending trailers would leave a partial gRPC message.
// local
// !caps: (!actors !e)
func gsExpire(st GsConn, sid int64, s GsStream) GsConn {
	if (!alTruthy(gsstreamRespStarted(s))) {
		return gsReject(st, sid, gsstreamRemoteClosed(s), 4, "deadline exceeded")
	} else if (gsstreamOutOff(s) > 0) {
		return gsReset(st, sid, 8)
	} else {
		return gsDrop(gsEmitHeaders(st, sid, gc.statusPairs(4, "deadline exceeded", map[any]any{}), true), sid)
	}
}

// Validate a complete request body (exactly one uncompressed message within max-recv, else INTERNAL or
// RESOURCE_EXHAUSTED), then start the handler actor unless max-streams handlers are already live.
// local
// !caps: (!io !actors !e !try)
func gsDispatchBody(st GsConn, sid int64, s0 GsStream, body string) GsConn {
	_ = pb.grpcDecodeStream(body)
	if false {
		return gsDrop(
			gsTrailersOnly(st, sid, 13, alCat("malformed grpc request frame: ", e), map[any]any{}),
			sid,
		)
	}
	if false {
		if (!(alLen(frames) == 1)) {
			return gsDrop(
				gsTrailersOnly(
					st,
					sid,
					13,
					alCat("unary request must carry exactly one message, got ", alStr(alLen(frames))),
					map[any]any{},
				),
				sid,
			)
		} else if alTruthy(pb.grpcframeCompressed(alHead(frames))) {
			return gsDrop(
				gsTrailersOnly(st, sid, 13, "compressed message without grpc-encoding", map[any]any{}),
				sid,
			)
		} else if (alLen(pb.grpcframePayload(alHead(frames))) > grpcserveroptsMaxRecv(gsconnOpts(st))) {
			return gsDrop(
				gsTrailersOnly(st, sid, 8, "request exceeds max receive message size", map[any]any{}),
				sid,
			)
		} else if (gsBusyHandlers(st) >= grpcserveroptsMaxStreams(gsconnOpts(st))) {
			return gsDrop(gsTrailersOnly(st, sid, 14, "too many in-flight handlers", map[any]any{}), sid)
		} else {
			md := gsHandlerMd(st, gsstreamHeaders(s0))
			if alTruthy(gsExpiredP(s0, net.acrMonotonicNs())) {
				return gsExpire(st, sid, s0)
			} else {
				return gsStartHandler(st, sid, s0, pb.grpcframePayload(alHead(frames)), md)
			}
		}
	}
	panic("non-exhaustive")
}

// Dispatch a stream whose request is complete; releases buffered request bytes before running the
// handler. Only a started handler counts as idle-budget progress.
// local
// !caps: (!io !actors !e !try)
func gsDispatch(st GsConn, sid int64, s GsStream) GsConn {
	nbuf := gs.grpcBufSub(gsconnBufBytes(st), gsstreamRecvBytes(s))
	s0 := gsstreamWithRecvBytes(gsstreamWithChunks(s, nil), 0)
	st0 := gsPut(gsconnWithBufBytes(st, nbuf), sid, s0)
	if alTruthy(gsExpiredP(s0, net.acrMonotonicNs())) {
		return gsExpire(st0, sid, s0)
	} else {
		return gsDispatchBody(st0, sid, s0, bytesConcat(reverse(gsstreamChunks(s))))
	}
}

// Open a validated new stream: answer HTTP and gRPC protocol errors at once, otherwise record it
// (dispatching immediately when the HEADERS already ended the stream).
// local
// !caps: (!io !actors !e !try)
func gsOpenStream(st GsConn, sid int64, pairs []struct{ Head string; Tail string }, es bool, atNs int64) *GsConn {
	r := gc.gsReqHdrs(pairs)
	ps := gc.gsreqhdrsPseudo(r)
	hs := gc.gsreqhdrsHeaders(r)
	path := alMapGetOr(ps, ":path", "")
	tmoS := alMapGetOr(hs, "grpc-timeout", "")
	enc := alMapGetOr(hs, "grpc-encoding", "identity")
	clen := gc.gsHdrClen(hs)
	if (!(alEqual(gc.gsreqhdrsErr(r), ""))) {
		return gsResetChecked(st, sid, 1)
	} else if (alTruthy(es) && (clen > 0)) {
		return gsResetChecked(st, sid, 1)
	} else if (!(alEqual(alGet(ps, ":method"), "POST"))) {
		return gsRejectHttp(st, sid, es, 405)
	} else if (!(alTruthy(gc.grpcContentTypeP(alMapGetOr(hs, "content-type", ""))))) {
		return gsRejectHttp(st, sid, es, 415)
	} else if (!(alEqual(alMapGetOr(hs, "te", ""), "trailers"))) {
		return gsReject(st, sid, es, 13, "te: trailers required")
	} else if (!(alEqual(enc, "identity"))) {
		return gsReject(st, sid, es, 12, alCat("unsupported grpc-encoding ", enc))
	} else if (alHas(hs, "grpc-timeout") && (grpcParseTimeout(tmoS) < 0)) {
		return gsReject(st, sid, es, 13, "malformed grpc-timeout")
	} else if (!(alHas(gsconnRoutesPaths(st), path))) {
		return gsReject(st, sid, es, 12, alCat("unknown method ", path))
	} else {
		streamIn := (alGet(gsconnRoutesPaths(st), path) == 2)
		s := makeGsstream(
			path,
			hs,
			nil,
			0,
			gsStreamWindow(),
			0,
			es,
			nil,
			gsconnPeerInitWin(st),
			nil,
			nil,
			0,
			0,
			nil,
			nil,
			nil,
			gsDeadline(st, hs, atNs),
			atNs,
			clen,
			0,
			makeGsinstate(streamIn, gs.grpcInputEmpty(), gs.mqEmpty(), nil, nil),
		)
		st1 := gsPut(st, sid, s)
		if ((!alTruthy(streamIn)) && (clen > alWrap((grpcserveroptsMaxRecv(gsconnOpts(st)) + 5)))) {
			return gsReject(st1, sid, es, 8, "request exceeds max receive message size")
		} else if alTruthy(gsExpiredP(s, net.acrMonotonicNs())) {
			return gsExpire(st1, sid, s)
		} else if alTruthy(streamIn) {
			if (gsBusyHandlers(st1) >= grpcserveroptsMaxStreams(gsconnOpts(st1))) {
				return gsReject(st1, sid, es, 14, "too many in-flight handlers")
			} else {
				return gsStartHandler(st1, sid, s, "", gsHandlerMd(st1, hs))
			}
		} else if alTruthy(es) {
			return gsDispatch(st1, sid, s)
		} else {
			return st1
		}
	}
}

// Decode before admitting the stream, since all header blocks share a dynamic table.
// local
// !caps: (!io !actors !e !try)
func gsFinishHeaders(st GsConn, sid int64, block string, es bool, atNs int64) *GsConn {
	_ = gc.gsHpackDecode(gsconnDec(st), block, 0, 0, 0, 0, nil)
	if false {
		return gsFatal(st, 9, detail)
	}
	if false {
		st1 := gsconnWithDec(st, dec1)
		ss := gsconnStreams(st1)
		if alHas(ss, sid) {
			s := alGet(ss, sid)
			if alTruthy(gsstreamRemoteClosed(s)) {
				return gsResetChecked(st1, sid, 5)
			} else if (!alTruthy(es)) {
				return gsResetChecked(st1, sid, 1)
			} else if (!(alEqual(gc.gsreqhdrsErr(
				gc.gsParseHdrs(
					pairs,
					true,
					nil,
					gc.makeGsreqhdrs("", map[any]any{}, map[any]any{}),
					map[any]any{},
				),
			), ""))) {
				return gsResetChecked(st1, sid, 1)
			} else if ((gsstreamClen(s) >= 0) && (!(gsstreamDataBytes(s) == gsstreamClen(s)))) {
				return gsResetChecked(st1, sid, 1)
			} else if alTruthy(gsstreamFinished(s)) {
				return gsPut(st1, sid, gsstreamWithRemoteClosed(s, true))
			} else if alTruthy(gsinstateActive(gsstreamIn(s))) {
				return gsOnDataStream(st1, sid, s, "", 0, true, atNs)
			} else {
				s1 := gsstreamWithRemoteClosed(s, true)
				return gsDispatch(gsPut(st1, sid, s1), sid, s1)
			}
		} else if ((sid & 1) == 0) {
			return gsFatal(st1, 1, "even stream id from client")
		} else if (sid <= gsconnLastSid(st1)) {
			return gsFatal(st1, 1, "HEADERS on closed or non-increasing stream ID")
		} else {
			st2 := gsconnWithFlood(gsconnWithLastSid(st1, sid), gc.gsFloodOpen(gsconnFlood(st1)))
			if alTruthy(gsconnGoawayIn(st2)) {
				return gsResetChecked(st2, sid, 7)
			} else if ((alLen(gsconnStreams(st2)) >= grpcserveroptsMaxStreams(gsconnOpts(st2))) ||
				(gsBusyHandlers(st2) >= grpcserveroptsMaxStreams(gsconnOpts(st2)))) {
				return gsResetChecked(st2, sid, 7)
			} else {
				return gsOpenStream(st2, sid, pairs, es, atNs)
			}
		}
	}
	panic("non-exhaustive")
}

// Handle HEADERS: start a CONTINUATION sequence or finish the block now.
// local
// !caps: (!io !actors !e !try)
func gsOnHeaders(st GsConn, frame h2.H2frame, atNs int64) *GsConn {
	flags := h2.h2frameFlags(frame)
	sid := h2.h2frameStreamId(frame)
	es := (!((flags & 1) == 0))
	block := gc.stripHeaders(flags, h2.h2framePayload(frame))
	if ((flags & 4) == 0) {
		return gsconnWithContAt(
			gsconnWithContEs(gsconnWithContChunks(gsconnWithContSid(st, sid), []any{block}), es),
			atNs,
		)
	} else {
		return gsFinishHeaders(st, sid, block, es, atNs)
	}
}

// Handle a frame while a header block is open: only CONTINUATION on the same stream is legal, and
// blocks over 64 frames or 256 KiB are refused (ENHANCE_YOUR_CALM).
// local
// !caps: (!io !actors !e !try)
func gsOnContinuation(st GsConn, frame h2.H2frame) *GsConn {
	sid := gsconnContSid(st)
	if ((!(h2.h2frameFtype(frame) == 9)) || (!(h2.h2frameStreamId(frame) == sid))) {
		return gsFatal(st, 1, "expected CONTINUATION")
	} else {
		chunks := alCons(h2.h2framePayload(frame), gsconnContChunks(st))
		if ((alLen(chunks) > 64) || (gc.chunksLen(chunks, 0) > 262144)) {
			return gsFatal(st, 11, "header block too large")
		} else if ((h2.h2frameFlags(frame) & 4) == 0) {
			return gsconnWithContChunks(st, chunks)
		} else {
			es := gsconnContEs(st)
			return gsFinishHeaders(
				gsconnWithContEs(gsconnWithContChunks(gsconnWithContSid(st, 0), nil), nil),
				sid,
				bytesConcat(reverse(chunks)),
				es,
				gsconnContAt(st),
			)
		}
	}
}

// Credit the connection receive window once a quarter of it has been consumed.
// local
// !caps: !e
func gsCreditConn(st GsConn, n int64) GsConn {
	un := alWrap((gsconnConnUnacked(st) + n))
	if (un >= alWrap(alDiv(gsConnWindow(), 4))) {
		return gsPush(
			gsconnWithConnUnacked(gsconnWithConnRecvWin(st, alWrap((gsconnConnRecvWin(st) + un))), 0),
			h2.acrH2FrameWindowUpdate(0, un),
		)
	} else {
		return gsconnWithConnUnacked(st, un)
	}
}

// Request body bytes that count as one unit of idle-budget progress, so a 1-byte trickle cannot
// keep an otherwise idle connection alive.
// local
func gsRxUnit() int64 {
	return 16384
}

// Record one progress event (first SETTINGS, handler start or finish, response DATA, request body).
// local
// !caps: !e
func gsBump(st GsConn) GsConn {
	return gsconnWithActivity(st, alWrap((gsconnActivity(st) + 1)))
}

// Count accepted request body bytes, recording progress once per gs-rx-unit bytes.
// local
// !caps: !e
func gsRxCredit(st GsConn, n int64) GsConn {
	total := alWrap((gsconnRxProgress(st) + n))
	if (total >= gsRxUnit()) {
		return gsBump(gsconnWithRxProgress(st, 0))
	} else {
		return gsconnWithRxProgress(st, total)
	}
}

// Feed DATA bytes into a streaming-input (client-stream or bidi) stream in O(1) amortized queue time,
// enforcing the per-connection buffered request cap and waking a pull waiter or failing on framing error.
// local
// !caps: (!io !actors !try !e)
func gsOnDataStream(st GsConn, sid int64, s GsStream, data string, n int64, es bool, atNs int64) *GsConn {
	in := gsstreamIn(s)
	pw := gsinstateWaiter(in)
	baseBuf := gs.grpcBufSub(gsconnBufBytes(st), gsstreamRecvBytes(s))
	if ((pw == nil) && (alWrap((gsconnBufBytes(st) + alLen(data))) > gs.grpcMaxConnBuf())) {
		return gsResetChecked(st, sid, 11)
	} else {
		fr := gs.grpcFeedFrames(gsinstateBuf(in), data, grpcserveroptsMaxRecv(gsconnOpts(st)), es)
		ferr := gs.grpcfeedresErr(fr)
		mq1 := gs.mqPushList(gsinstateMsgs(in), gs.grpcfeedresMsgs(fr))
		deliverMsg := ((!(pw == nil)) && (!alTruthy(gs.mqEmptyP(mq1))))
		deliverErr := ((!alTruthy(deliverMsg)) && (!(pw == nil)) && (!(ferr == nil)))
		deliverEof := alAnd(
			(!alTruthy(deliverMsg)),
			func() any {
				return alAnd(
					(!alTruthy(deliverErr)),
					func() any {
						return alAnd((!(pw == nil)), func() any { return es })
					},
				)
			},
		)
		popRes := func() any { if alTruthy(deliverMsg) { return gs.mqPop(mq1) }; return alCons(nil, mq1) }()
		popM := alHead(popRes)
		newHeld := gs.grpcInBuffered(gs.grpcfeedresBuf(fr), alTail(popRes))
		nbuf := alWrap((baseBuf + newHeld))
		if (nbuf > gs.grpcMaxConnBuf()) {
			return gsResetChecked(st, sid, 11)
		} else {
			in1 := makeGsinstate(
				true,
				gs.grpcfeedresBuf(fr),
				alTail(popRes),
				func() any { if (gsinstateErr(in) == nil) { return ferr }; return gsinstateErr(in) }(),
				func() any { if (alTruthy(deliverMsg) || alTruthy(deliverErr) || alTruthy(deliverEof)) { return nil }; return pw }(),
			)
			s1 := gsstreamWithIn(
				gsstreamWithRxAt(
					gsstreamWithRemoteClosed(
						gsstreamWithUnacked(
							gsstreamWithRecvWin(gsstreamWithRecvBytes(s, newHeld), alWrap((gsstreamRecvWin(s) - n))),
							alWrap((gsstreamUnacked(s) + n)),
						),
						es,
					),
					func() any { if (alLen(data) > 0) { return atNs }; return gsstreamRxAt(s) }(),
				),
				in1,
			)
			st1 := gsCreditStreamIn(gsPut(gsRxCredit(gsconnWithBufBytes(st, nbuf), alLen(data)), sid, s1), sid)
			if (alTruthy(deliverMsg) && (!(pw == nil)) && (!(popM == nil))) {
				gsAckPull(pw, gs.grpcrecvmsg(popM))
			} else if (alTruthy(deliverErr) && (!(pw == nil)) && (!(ferr == nil))) {
				gsAckPull(pw, gs.grpcrecverr(alHead(ferr), alTail(ferr)))
			} else if (alTruthy(deliverEof) && (!(pw == nil))) {
				gsAckPull(pw, gs.grpcrecveof())
			} else {
				_ = nil
			}
			if (!(ferr == nil)) {
				return gsOnFinish(st1, sid, alHead(ferr), alTail(ferr), "", nil, map[any]any{})
			} else {
				return st1
			}
		}
	}
}

// Handle DATA: enforce connection and stream receive windows, per-stream and per-connection request
// buffer caps, content-length, and stream state; buffer the body (or decode incrementally) and dispatch on END_STREAM.
// local
// !caps: (!io !actors !e !try)
func gsOnData(st GsConn, frame h2.H2frame, atNs int64) *GsConn {
	sid := h2.h2frameStreamId(frame)
	flags := h2.h2frameFlags(frame)
	payload := h2.h2framePayload(frame)
	n := alLen(payload)
	es := (!((flags & 1) == 0))
	cwin := alWrap((gsconnConnRecvWin(st) - n))
	if (cwin < 0) {
		return gsFatal(st, 3, "connection receive window exceeded")
	} else {
		st0 := gsCreditConn(gsconnWithConnRecvWin(st, cwin), n)
		ss := gsconnStreams(st0)
		s0 := alMapGetOr(ss, sid, nil)
		if ((s0 == nil) && alTruthy(gsIdleSidP(st0, sid))) {
			return gsFatal(st0, 1, "DATA on idle stream")
		} else if (s0 == nil) {
			return st0
		} else if alTruthy(gsstreamRemoteClosed(s0)) {
			return gsResetChecked(st0, sid, 5)
		} else if (alWrap((gsstreamRecvWin(s0) - n)) < 0) {
			return gsResetChecked(st0, sid, 3)
		} else if alTruthy(gsstreamFinished(s0)) {
			return gsPut(
				st0,
				sid,
				gsstreamWithRemoteClosed(gsstreamWithRecvWin(s0, alWrap((gsstreamRecvWin(s0) - n))), es),
			)
		} else {
			data := gc.stripData(flags, payload)
			dlen := alLen(data)
			dtot := alWrap((gsstreamDataBytes(s0) + dlen))
			clen := gsstreamClen(s0)
			s := gsstreamWithDataBytes(s0, dtot)
			if ((clen >= 0) && ((dtot > clen) || (alTruthy(es) && (!(dtot == clen))))) {
				return gsResetChecked(st0, sid, 1)
			} else if alTruthy(gsinstateActive(gsstreamIn(s))) {
				return gsOnDataStream(st0, sid, s, data, n, es, atNs)
			} else {
				total := alWrap((gsstreamRecvBytes(s) + dlen))
				nbuf := alWrap((gsconnBufBytes(st0) + dlen))
				if (total > alWrap((grpcserveroptsMaxRecv(gsconnOpts(st0)) + 5))) {
					return gsReject(st0, sid, es, 8, "request exceeds max receive message size")
				} else if (nbuf > gs.grpcMaxConnBuf()) {
					return gsResetChecked(st0, sid, 11)
				} else {
					un := alWrap((gsstreamUnacked(s) + n))
					credit := ((!alTruthy(es)) && (un >= alWrap(alDiv(gsStreamWindow(), 4))))
					s1 := gsstreamWithRxAt(
						gsstreamWithRemoteClosed(
							gsstreamWithUnacked(
								gsstreamWithRecvWin(
									gsstreamWithRecvBytes(
										gsstreamWithChunks(
											s,
											func() any { if (dlen > 0) { return alCons(data, gsstreamChunks(s)) }; return gsstreamChunks(s) }(),
										),
										total,
									),
									alWrap((alWrap((gsstreamRecvWin(s) - n)) + func() any { if alTruthy(credit) { return un }; return 0 }())),
								),
								func() any { if alTruthy(credit) { return 0 }; return un }(),
							),
							es,
						),
						func() any { if (dlen > 0) { return atNs }; return gsstreamRxAt(s) }(),
					)
					st1 := gsPut(
						gsRxCredit(
							gsconnWithBufBytes(
								func() any { if alTruthy(credit) { return gsPush(st0, h2.acrH2FrameWindowUpdate(sid, un)) }; return st0 }(),
								nbuf,
							),
							dlen,
						),
						sid,
						s1,
					)
					if alTruthy(es) {
						return gsDispatch(st1, sid, s1)
					} else {
						return st1
					}
				}
			}
		}
	}
}

// Maximum send window across active server streams (or -2^32 when none are open).
// local
func gsMaxWin(ss map[int64]GsStream, ks []int64, best int64) int64 {
	if (ks == nil) {
		return best
	} else {
		w := gsstreamSendWin(ss[alHead(ks)])
		return gsMaxWin(ss, alTail(ks), func() any { if (w > best) { return w }; return best }())
	}
}

// Add delta to every stream send window in one linear pass (overflow already checked against peak).
// local
func gsAdjustWins(ss map[int64]GsStream, ks []int64, delta int64) map[int64]GsStream {
	if (ks == nil) {
		return ss
	} else {
		s := ss[alHead(ks)]
		nw := alWrap((gsstreamSendWin(s) + delta))
		return gsAdjustWins(alPut(ss, alHead(ks), gsstreamWithSendWin(s, nw)), alTail(ks), delta)
	}
}

// Apply peer SETTINGS in O(K + M) (RFC 9113 Section 6.5.2/6.5.3), returning the first error code or 0.
// local
// !caps: !e
func gsSettingsLoop(st GsConn, p string, _off int64) GsSet {
	ss := gsconnStreams(st)
	oldIw := gsconnPeerInitWin(st)
	mw := func() any { if alTruthy(gc.grpcSettingsHasIwsP(p, 0, alLen(p))) { return gsMaxWin(ss, mapKeys(ss), -4294967296) }; return -4294967296 }()
	res := gc.grpcParseSettings(p, oldIw, mw, gsconnPeerMaxFrame(st), 0, nil)
	err := gc.grpcsettingsErr(res)
	if (!(err == 0)) {
		return makeGsset(err, st)
	} else {
		enc0 := gsconnEnc(st)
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
		ss1 := func() any { if (delta == 0) { return ss }; return gsAdjustWins(ss, mapKeys(ss), delta) }()
		return makeGsset(
			0,
			gsconnWithPeerMaxFrame(
				gsconnWithPeerInitWin(gsconnWithStreams(gsconnWithEnc(st, enc1), ss1), iw),
				gc.grpcsettingsMf(res),
			),
		)
	}
}

// True for a stream ID that is still idle: every even ID (the server never pushes) and every odd ID
// above the highest one the client opened (RFC 9113 Sections 5.1 and 5.1.1).
// local
// !caps: !e
func gsIdleSidP(st GsConn, sid int64) bool {
	return (((sid & 1) == 0) || (sid > gsconnLastSid(st)))
}

// Handle WINDOW_UPDATE for the connection or one stream, then send any DATA it unblocked.
// local
// !caps: (!io !actors !try !e)
func gsOnWindowUpdate(st GsConn, sid int64, inc int64) *GsConn {
	ss := gsconnStreams(st)
	if ((inc == 0) && (sid == 0)) {
		return gsFatal(st, 1, "zero connection WINDOW_UPDATE")
	} else if ((inc == 0) && (!(alHas(ss, sid))) && alTruthy(gsIdleSidP(st, sid))) {
		return gsFatal(st, 1, "WINDOW_UPDATE on idle stream")
	} else if (inc == 0) {
		return gsResetChecked(st, sid, 1)
	} else if (sid == 0) {
		nw := alWrap((gsconnConnSendWin(st) + inc))
		if (nw > 2147483647) {
			return gsFatal(st, 3, "connection window overflow")
		} else {
			return gsDrain(gsconnWithConnSendWin(st, nw))
		}
	} else if alHas(ss, sid) {
		nw := alWrap((gsstreamSendWin(alGet(ss, sid)) + inc))
		if (nw > 2147483647) {
			return gsResetChecked(st, sid, 3)
		} else {
			return gsDrain(gsPut(st, sid, gsstreamWithSendWin(alGet(ss, sid), nw)))
		}
	} else if alTruthy(gsIdleSidP(st, sid)) {
		return gsFatal(st, 1, "WINDOW_UPDATE on idle stream")
	} else {
		return st
	}
}

// Dispatch one validated frame by type; nil means the connection was torn down.
// local
// !caps: (!io !actors !e !try)
func gsOnFrame(st GsConn, frame h2.H2frame, atNs int64) *GsConn {
	ftype := h2.h2frameFtype(frame)
	flags := h2.h2frameFlags(frame)
	sid := h2.h2frameStreamId(frame)
	payload := h2.h2framePayload(frame)
	if (!(gsconnContSid(st) == 0)) {
		return gsOnContinuation(st, frame)
	} else if ((!alTruthy(gsconnGotSettings(st))) && (!((ftype == 4) && ((flags & 1) == 0)))) {
		return gsFatal(st, 1, "first frame must be SETTINGS")
	} else if (ftype == 0) {
		return gsOnData(st, frame, atNs)
	} else if (ftype == 1) {
		return gsOnHeaders(st, frame, atNs)
	} else if (ftype == 3) {
		if ((!(alHas(gsconnStreams(st), sid))) && alTruthy(gsIdleSidP(st, sid))) {
			return gsFatal(st, 1, "RST_STREAM on idle stream")
		} else {
			fl := gc.gsFloodReset(gsconnFlood(st))
			if (fl == nil) {
				return gsFatal(st, 11, "rapid reset flood")
			} else {
				return gsDrop(gsconnWithFlood(st, fl), sid)
			}
		}
	} else if (ftype == 4) {
		if (!((flags & 1) == 0)) {
			return st
		} else {
			fl := gc.gsFloodCtl(gsconnFlood(st))
			if (fl == nil) {
				return gsFatal(st, 11, "control frame flood")
			} else {
				r := gsSettingsLoop(
					gsconnWithFlood(
						func() any { if alTruthy(gsconnGotSettings(st)) { return st }; return gsBump(gsconnWithGotSettings(st, true)) }(),
						fl,
					),
					payload,
					0,
				)
				if (gssetErr(r) == 0) {
					return gsDrain(gsPush(gssetSt(r), h2.acrH2FrameSettingsAck()))
				} else {
					return gsFatal(st, gssetErr(r), "invalid SETTINGS")
				}
			}
		}
	} else if (ftype == 5) {
		return gsFatal(st, 1, "PUSH_PROMISE from client")
	} else if (ftype == 6) {
		if (!((flags & 1) == 0)) {
			return st
		} else {
			fl := gc.gsFloodCtl(gsconnFlood(st))
			if (fl == nil) {
				return gsFatal(st, 11, "control frame flood")
			} else {
				return gsPush(gsconnWithFlood(st, fl), h2.acrH2FramePing(payload, true))
			}
		}
	} else if (ftype == 7) {
		return gsconnWithGoawayIn(st, true)
	} else if (ftype == 8) {
		return gsOnWindowUpdate(st, sid, (gc.rdU32(payload, 0) & 2147483647))
	} else if (ftype == 9) {
		return gsFatal(st, 1, "unexpected CONTINUATION")
	} else {
		return st
	}
}

// Cancel every live handler watcher and release every waiting emit.
// local
// !caps: (!actors !e)
func gsCancelAll(st GsConn, ks []int64) bool {
	if (ks == nil) {
		return true
	} else {
		gsDrop(st, alHead(ks))
		return gsCancelAll(st, alTail(ks))
	}
}

// Reset the wire batch after a successful write without copying an already-empty state.
// local
// !caps: !e
func gsClearOut(st GsConn) GsConn {
	if (gsconnWbuf(st) == nil) {
		return st
	} else {
		return gsconnWithWbytes(gsconnWithWbuf(st, nil), 0)
	}
}

// Flush the output buffer under budget ms (at least 1).
// local
// !caps: (!io !actors !try !e)
func gsWriteOutMs(st GsConn, ms int64) bool {
	wb := gsconnWbuf(st)
	if (wb == nil) {
		return true
	} else {
		return gs.gsWriteLoopImpl(
			gsconnTr(st),
			bytesConcat(reverse(wb)),
			0,
			func() any { if (ms < 1) { return 1 }; return ms }(),
		)
	}
}

// Try to deliver already queued frames on input failure without holding teardown behind a slow peer.
// local
// !caps: (!io !actors !try !e)
func gsInputClosed(st GsConn) *GsConn {
	gsWriteOutMs(st, 1000)
	gsShutdown(st)
	return nil
}

// Flush the output buffer: bounded by the preface deadline until SETTINGS arrived, then 10 s per chunk.
// local
// !caps: (!io !actors !try !e)
func gsWriteOut(st GsConn) bool {
	return gsWriteOutMs(
		st,
		func() any { if alTruthy(gsconnGotSettings(st)) { return 10000 }; return gc.msUntil(gsconnPrefaceUntil(st), net.acrMonotonicNs()) }(),
	)
}

// Tear the connection down: cancel handlers, stop idle watchers and close the transport exactly once.
// local
// !caps: (!io !actors !try !e)
func gsShutdown(st GsConn) bool {
	gsCancelAll(st, mapKeys(gsconnStreams(st)))
	gsStopIdle(gsconnIdle(st))
	return gt.trClose(gsconnTr(st))
}

// Stop every idle pooled watcher.
// local
// !caps: !actors
func gsStopIdle(ws []AlPid[GsWatchMsg]) bool {
	if (ws == nil) {
		return true
	} else {
		send(alHead(ws), GsWatchCancel{Sid: 0})
		return gsStopIdle(alTail(ws))
	}
}

// Connection error: queue GOAWAY with code and detail, write it (1 s budget: the peer may be the
// reason the connection is going away), and tear down (always nil).
// local
// !caps: (!io !actors !try !e)
func gsFatal(st GsConn, code int64, detail string) *GsConn {
	st1 := gsPush(st, h2.acrH2FrameGoaway(gsconnLastSid(st), code, detail))
	gsWriteOutMs(st1, 1000)
	gsShutdown(st1)
	return nil
}

// Idle budget of a connection in nanoseconds.
// local
// !caps: !e
func gsIdleNs(st GsConn) int64 {
	return alWrap((grpcserveroptsIdleMs(gsconnOpts(st)) * 1000000))
}

// True for a stream still waiting for its request (no END_STREAM yet, so no handler).
// local
func gsAwaitingP(s GsStream) bool {
	return ((!alTruthy(gsstreamRemoteClosed(s))) && (gsstreamWatcher(s) == nil))
}

// True for an incomplete request that received no bytes for the idle budget.
// local
func gsStalledP(s GsStream, now int64, idleNs int64) bool {
	return (alTruthy(gsAwaitingP(s)) && (alWrap((gsstreamRxAt(s) + idleNs)) <= now))
}

// Expire all due RPCs and cancel stalled requests before processing another frame or handler output.
// local
// !caps: (!actors !e)
func gsExpireDue(st GsConn, keys []int64, now int64) GsConn {
	if (keys == nil) {
		return st
	} else {
		sid := alHead(keys)
		s := alGet(gsconnStreams(st), sid)
		return gsExpireDue(
			func() any {
				if alTruthy(gsExpiredP(s, now)) {
					return gsExpire(st, sid, s)
				} else if alTruthy(gsStalledP(s, now, gsIdleNs(st))) {
					if alTruthy(gsstreamRespStarted(s)) {
						return gsReset(st, sid, 8)
					} else {
						return gsReject(st, sid, nil, 1, "request idle timeout")
					}
				} else {
					return st
				}
			}(),
			alTail(keys),
			now,
		)
	}
}

// Recheck expiry after a blocking receive, before accepting new work for any stream.
// local
// !caps: (!io !actors !e)
func gsCheckDeadlines(st GsConn) GsConn {
	return gsExpireDue(st, mapKeys(gsconnStreams(st)), net.acrMonotonicNs())
}

// Bound the next blocking operation by the earliest RPC deadline or stalled-request cutoff.
// local
func gsNextDeadline(streams map[int64]GsStream, keys []int64, until int64, idleNs int64) int64 {
	if (keys == nil) {
		return until
	} else {
		s := streams[alHead(keys)]
		d := gsstreamDeadline(s)
		u1 := func() any { if (d > 0) { return gc.imin(until, d) }; return until }()
		u2 := func() any { if alTruthy(gsAwaitingP(s)) { return gc.imin(u1, alWrap((gsstreamRxAt(s) + idleNs))) }; return u1 }()
		return gsNextDeadline(streams, alTail(keys), u2, idleNs)
	}
}

// True when some stream's handler is still running: the connection then never counts as idle.
// local
func gsBusyP(streams map[int64]GsStream, keys []int64) bool {
	if (keys == nil) {
		return nil
	} else if alTruthy(func() any {
		s := streams[alHead(keys)]
		return ((!(gsstreamWatcher(s) == nil)) && (!alTruthy(gsstreamFinished(s))))
	}()) {
		return true
	} else {
		return gsBusyP(streams, alTail(keys))
	}
}

// Retract a timed-out emit, leaving a later emit's waiter untouched.
// local
// !caps: (!actors !e)
func gsCancelEmit(st GsConn, sid int64, token int64) GsConn {
	s := alMapGetOr(gsconnStreams(st), sid, nil)
	if (s == nil) {
		return st
	} else {
		w := gsstreamWaiter(s)
		if ((!(w == nil)) && (alTail(w) == token)) {
			return gsReset(st, sid, 8)
		} else {
			return st
		}
	}
}

// Forget a watcher that exited, freeing its in-flight slot. A stream it was still running fails with UNKNOWN,
// so a stream handed to a watcher that died first never waits for its deadline.
// local
// !caps: (!actors !e)
func gsWatcherDown(st GsConn, w AlPid[GsWatchMsg]) GsConn {
	if (!(alHas(gsconnWatchers(st), w))) {
		return st
	} else {
		sid := alGet(gsconnWatchers(st), w)
		st1 := gsconnWithIdle(
			gsconnWithWatchers(st, alDel(gsconnWatchers(st), w)),
			gsWithout(gsconnIdle(st), w, nil),
		)
		s := alMapGetOr(gsconnStreams(st1), sid, nil)
		if ((s == nil) || (!(alEqual(gsstreamWatcher(s), w)))) {
			return st1
		} else {
			return gsOnFinish(gsDetach(st1, sid, w), sid, 2, "handler crashed", "", nil, map[any]any{})
		}
	}
}

// ws without w.
// local
func gsWithout(ws []AlPid[GsWatchMsg], w AlPid[GsWatchMsg], acc []AlPid[GsWatchMsg]) []AlPid[GsWatchMsg] {
	if (ws == nil) {
		return reverse(acc)
	} else if alEqual(alHead(ws), w) {
		return gsWithout(alTail(ws), w, acc)
	} else {
		return gsWithout(alTail(ws), w, alCons(alHead(ws), acc))
	}
}

// Coalesce small writes across ready events in FIFO order, without waiting for more work. The
// turn and byte caps bound control-frame delay; a full TLS plaintext record flushes immediately.
// local
// !caps: (!io !actors !e !try)
func gsLoop(st GsConn, reader AlPid[GsReadAck], seen int64, turn int64) AlSym {
	now := net.acrMonotonicNs()
	init := (!alTruthy(gsconnGotSettings(st)))
	inCont := (!(gsconnContSid(st) == 0))
	contUntil := func() any { if alTruthy(inCont) { return alWrap((gsconnContAt(st) + 2000000000)) }; return 0 }()
	s0 := gsExpireDue(st, mapKeys(gsconnStreams(st)), now)
	sendable := gsSendableP(s0, mapKeys(gsconnStreams(s0)))
	s1 := func() any { if alTruthy(sendable) { return gsDrain(s0) }; return s0 }()
	ss := gsconnStreams(s1)
	keys := mapKeys(ss)
	busy := gsBusyP(ss, keys)
	s := func() any { if (alTruthy(busy) || (!(gsconnActivity(s1) == seen))) { return gsconnWithProgressAt(s1, now) }; return s1 }()
	idleNs := gsIdleNs(s)
	idleAt := alWrap((gsconnProgressAt(s) + idleNs))
	baseUntil := func() any { if alTruthy(init) { return gsconnPrefaceUntil(s) }; return idleAt }()
	batch := ((turn > 0) && (gsconnWbytes(s) > 0) && (gsconnWbytes(s) < 16384))
	until := func() any {
		if (alTruthy(batch) || (alTruthy(sendable) && alTruthy(gsSendableP(s, keys)))) {
			return now
		} else {
			return gsNextDeadline(
				ss,
				keys,
				func() any { if alTruthy(inCont) { return gc.imin(baseUntil, contUntil) }; return baseUntil }(),
				idleNs,
			)
		}
	}()
	if (alTruthy(init) && (now >= gsconnPrefaceUntil(s))) {
		gsShutdown(s)
		return alSym("preface-timeout")
	} else if (alTruthy(inCont) && (now >= contUntil)) {
		gsFatal(s, 1, "header block timeout")
		return alSym("header-timeout")
	} else if ((!alTruthy(init)) && (!alTruthy(busy)) && (now >= idleAt)) {
		gsFatal(s, 0, "idle timeout")
		return alSym("idle-timeout")
	} else if ((!alTruthy(batch)) && (!alTruthy(gsWriteOut(s)))) {
		gsShutdown(s)
		return alSym("write-failed")
	} else {
		var s2 GsConn = func() any { if alTruthy(batch) { return s }; return gsClearOut(s) }()
		var r *GsConn = func() any {
			__xar_msg := alRecvTimeout(gc.msUntil(until, net.acrMonotonicNs())) // recv-match
			if __xar_msg == nil {
				if (!alTruthy(batch)) {
					return s2
				} else if alTruthy(gsWriteOut(s2)) {
					return gsClearOut(s2)
				} else {
					gsShutdown(s2)
					return nil
				}
			} else {
				__xar_m := alAt(__xar_msg, 1)
				if __xar_v, ok := __xar_m.(GsInFrame); ok {
					frame := __xar_v.Frame
					_ = frame
					atNs := __xar_v.AtNs
					_ = atNs
					if alTruthy(gt.grpcSend(reader, GsReadNext{})) {
						return gsOnFrame(gsCheckDeadlines(s2), frame, atNs)
					} else {
						return gsInputClosed(s2)
					}
				}
				if __xar_v, ok := __xar_m.(GsInEnd); ok {
					code := __xar_v.Code
					_ = code
					detail := __xar_v.Detail
					_ = detail
					if (code == 0) {
						return gsInputClosed(s2)
					} else {
						return gsFatal(s2, code, detail)
					}
				}
				if (alIsPair(__xar_m) &&
					(alHead(__xar_m) == alSym("down")) &&
					(alIsPair(alTail(__xar_m)) &&
						(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
					p := alHead(alTail(__xar_m))
					_ = p
					if alEqual(p, reader) {
						return gsInputClosed(s2)
					}
				}
				if (alIsPair(__xar_m) &&
					(alHead(__xar_m) == alSym("down")) &&
					(alIsPair(alTail(__xar_m)) &&
						(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
					p := alHead(alTail(__xar_m))
					_ = p
					return gsWatcherDown(s2, p)
				}
				if __xar_v, ok := __xar_m.(GsEmit); ok {
					sid := __xar_v.Sid
					_ = sid
					data := __xar_v.Data
					_ = data
					replyTo := __xar_v.ReplyTo
					_ = replyTo
					token := __xar_v.Token
					_ = token
					return gsOnEmit(gsCheckDeadlines(s2), sid, data, replyTo, token)
				}
				if __xar_v, ok := __xar_m.(GsEmitCancel); ok {
					sid := __xar_v.Sid
					_ = sid
					token := __xar_v.Token
					_ = token
					return gsCancelEmit(s2, sid, token)
				}
				if __xar_v, ok := __xar_m.(GsPull); ok {
					sid := __xar_v.Sid
					_ = sid
					replyTo := __xar_v.ReplyTo
					_ = replyTo
					token := __xar_v.Token
					_ = token
					return gsOnPull(gsCheckDeadlines(s2), sid, replyTo, token)
				}
				if __xar_v, ok := __xar_m.(GsPullCancel); ok {
					sid := __xar_v.Sid
					_ = sid
					token := __xar_v.Token
					_ = token
					return gsCancelPull(s2, sid, token)
				}
				if __xar_v, ok := __xar_m.(GsFinish); ok {
					sid := __xar_v.Sid
					_ = sid
					status := __xar_v.Status
					_ = status
					message := __xar_v.Message
					_ = message
					payload := __xar_v.Payload
					_ = payload
					unary := __xar_v.Unary
					_ = unary
					md := __xar_v.Trailers
					_ = md
					return gsOnFinish(gsFinishedBy(gsCheckDeadlines(s2), sid), sid, status, message, payload, unary, md)
				}
				if __xar_v, ok := __xar_m.(GsWatchIdle); ok {
					w := __xar_v.W
					_ = w
					return gsWatcherIdle(s2, w)
				}
				if _, ok := __xar_m.(GsStop); ok {
					return gsFatal(s2, 0, "server shutdown")
				}
				return nil
			}
		}()
		if (r == nil) {
			return alSym("closed")
		} else if (alTruthy(gsconnGoawayIn(r)) && (alLen(gsconnStreams(r)) == 0)) {
			gsWriteOutMs(r, 1000)
			gsShutdown(r)
			return alSym("goaway")
		} else {
			return gsLoop(
				r,
				reader,
				gsconnActivity(s),
				func() any { if alTruthy(batch) { return alWrap((turn - 1)) }; return 8 }(),
			)
		}
	}
}

// Run one server connection: spawn its frame reader, send SETTINGS and the connection window
// increment, then enter the coordinator loop.
// local
// !caps: (!io !actors !e !try)
func gsConnRun(tr h2.H2transport, dispatch GsDisp, paths map[string]int64, opts GrpcServerOpts, peerCert string) AlSym {
	var me AlPid[GsMsg] = self()
	now := net.acrMonotonicNs()
	until := alWrap((now + 2000000000))
	var reader AlPid[GsReadAck] = spawn(
		func() any {
			monitor(me)
			gt.trWatch(tr)
			return gsReaderPreface(tr, "", me)
		},
		nil,
	)
	init := alCat(h2.acrH2FrameSettings([]any{alCons(3, grpcserveroptsMaxStreams(opts)), alCons(4, gsStreamWindow()), alCons(6, 65536)}), h2.acrH2FrameWindowUpdate(0, alWrap((gsConnWindow() - 65535))))
	st := makeGsconn(
		tr,
		h2.acrH2HpackNew(4096),
		h2.acrH2HpackNew(4096),
		map[any]any{},
		0,
		0,
		nil,
		nil,
		gsConnWindow(),
		0,
		65535,
		65535,
		16384,
		nil,
		nil,
		[]any{init},
		alLen(init),
		dispatch,
		paths,
		opts,
		peerCert,
		until,
		0,
		now,
		0,
		0,
		0,
		map[any]any{},
		nil,
		gc.gsFloodNew(),
	)
	monitor(reader)
	return gsLoop(st, reader, 0, 0)
}

// Live connections: coordinator pid to its transport (closed by the manager if the coordinator crashes).
type GsConns = map[AlPid[GsMsg]]h2.H2transport

// Server manager state: routes, bounds, live connections, and the count of acceptor loops (the h2c
// accept loop or the TLS handshake pool) that have not reported done.
type GsMgr struct {
	RoutesDispatch GsDisp
	RoutesPaths map[string]int64
	Opts GrpcServerOpts
	Conns GsConns
	Loops int64
}

func makeGsmgr(routesDispatch GsDisp, routesPaths map[string]int64, opts GrpcServerOpts, conns GsConns, loops int64) GsMgr {
	return GsMgr{RoutesDispatch: routesDispatch, RoutesPaths: routesPaths, Opts: opts, Conns: conns, Loops: loops}
}

// Live connections per server.
// local
func gsConnCap() int64 {
	return 256
}

// Ask every connection coordinator to stop.
// local
// !caps: (!actors !try)
func gsStopConns(ks []AlPid[GsMsg]) bool {
	if (ks == nil) {
		return true
	} else {
		if alTruthy(gt.grpcSend(alHead(ks), GsStop{})) {
			_ = nil
		} else {
			sup.exitActor(alHead(ks), alSym("kill"))
		}
		return gsStopConns(alTail(ks))
	}
}

// Forget a coordinator that went down; one that did not exit normally may not have closed its
// transport, so a helper actor closes it (without blocking the manager on an unresponsive transport).
// local
// !caps: (!io !actors !try)
func gsConnDown(conns GsConns, p AlPid[GsMsg], reason AlSym) GsConns {
	if (!(alHas(conns, p))) {
		return conns
	} else {
		tr := alGet(conns, p)
		if alEq(reason, alSym("normal")) {
			_ = nil
		} else {
			spawn(
				func() any {
					return gt.trClose(tr)
				},
				nil,
			)
		}
		return alNarrow[GsConns](alDel(conns, p))
	}
}

// Drain after stop: refuse late-accepted transports and wait (bounded by deadline-ns) until every
// acceptor loop reported done and every connection is down.
// local
// !caps: (!io !actors !try !e)
func gsMgrDrain(m GsMgr, deadlineNs int64) bool {
	left := alWrap(alDiv(alWrap((deadlineNs - net.acrMonotonicNs())), 1000000))
	done := ((alLen(gsmgrConns(m)) == 0) && (gsmgrLoops(m) <= 0))
	if (alTruthy(done) || (left <= 0)) {
		return done
	} else {
		__xar_msg := alRecvTimeout(left) // recv-match
		if __xar_msg == nil {
			return gsMgrDrain(m, deadlineNs)
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if false {
				gt.grpcSend(acceptor, gs.gsacceptacked(deadline, nil))
				return gsMgrDrain(m, deadlineNs)
			}
			if false {
				return gsMgrDrain(gsmgrWithLoops(m, alWrap((gsmgrLoops(m) - 1))), deadlineNs)
			}
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				p := alHead(alTail(__xar_m))
				_ = p
				reason := alHead(alTail(alTail(__xar_m)))
				_ = reason
				return gsMgrDrain(gsmgrWithConns(m, gsConnDown(gsmgrConns(m), p, reason)), deadlineNs)
			}
			panic("non-exhaustive")
		}
	}
}

// Admit one handed-off transport: spawn and monitor its coordinator unless the server is at its
// connection cap or the offer already expired; the acceptor closes the transport when not owned.
// local
// !caps: (!io !actors !e !try)
func gsMgrAdmit(m GsMgr, tr h2.H2transport, pc string, acceptor AlPid[gs.Gsacceptack], deadline int64) GsMgr {
	if ((!(net.acrMonotonicNs() < deadline)) || (alLen(gsmgrConns(m)) >= gsConnCap())) {
		gt.grpcSend(acceptor, gs.gsacceptacked(deadline, nil))
		return m
	} else {
		dispatch := gsmgrRoutesDispatch(m)
		paths := gsmgrRoutesPaths(m)
		opts := gsmgrOpts(m)
		var c AlPid[GsMsg] = spawn(
			func() any {
				return gsConnRun(tr, dispatch, paths, opts, pc)
			},
			nil,
		)
		monitor(c)
		if alTruthy(gt.grpcSend(acceptor, gs.gsacceptacked(deadline, true))) {
			_ = nil
		} else if alTruthy(gt.grpcSend(c, GsStop{})) {
			_ = nil
		} else {
			sup.exitActor(c, alSym("kill"))
		}
		return gsmgrWithConns(m, alPut(gsmgrConns(m), c, tr))
	}
}

// Manager loop: spawns and monitors one coordinator per accepted transport and stops them all on
// GsMgrStop, replying once draining completes.
// local
// !caps: (!io !actors !e !try)
func gsMgrLoop(m GsMgr) AlSym {
	__xar_msg := alRecv() // recv-match
	if false {
		return gsMgrLoop(gsMgrAdmit(m, tr, pc, acceptor, deadline))
	}
	if false {
		return gsMgrLoop(gsmgrWithLoops(m, alWrap((gsmgrLoops(m) - 1))))
	}
	if (alIsPair(__xar_msg) &&
		(alHead(__xar_msg) == alSym("down")) &&
		(alIsPair(alTail(__xar_msg)) &&
			(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
		p := alHead(alTail(__xar_msg))
		_ = p
		reason := alHead(alTail(alTail(__xar_msg)))
		_ = reason
		return gsMgrLoop(gsmgrWithConns(m, gsConnDown(gsmgrConns(m), p, reason)))
	}
	if false {
		gsStopConns(mapKeys(gsmgrConns(m)))
		ok := gsMgrDrain(
			m,
			alWrap((net.acrMonotonicNs() + alWrap((alWrap((grpcserveroptsHandshakeMs(gsmgrOpts(m)) + 3000)) * 1000000)))),
		)
		gt.grpcSend(replyTo, gs.gsmgrstopped(ok))
		return alSym("stopped")
	}
	panic("non-exhaustive")
}

// Spawn the server manager actor expecting loops acceptor-loop done reports.
// local
// !caps: (!io !actors !e !try)
func gsSpawnMgr(dispatch GsDisp, paths map[string]int64, opts GrpcServerOpts, loops int64) AlPid[gs.Gsmgrmsg] {
	return spawn(
		func() any {
			return gsMgrLoop(makeGsmgr(dispatch, paths, opts, map[any]any{}, loops))
		},
		nil,
	)
}

// Bind port (0 picks an ephemeral one) and run an h2c server over a dispatch source; nil when the
// port cannot be bound.
// local
// !caps: (!io !actors !e !try)
func gsStartH2c(port int64, disp GsDisp, paths map[string]int64, opts GrpcServerOpts) *GrpcServer {
	lr := net.acrTcpListenOpt(port)
	if (lr == nil) {
		return nil
	} else {
		lfd := alHead(lr)
		mgr := gsSpawnMgr(disp, paths, gsNormOpts(opts), 1)
		spawn(
			func() any {
				monitor(mgr)
				return gs.gsTcpAcceptLoop(lfd, mgr)
			},
			nil,
		)
		return makeGrpcserver(lfd, alTail(lr), mgr)
	}
}

// Start a cleartext h2c gRPC server dispatching through a statically effect-checked thunk: paths
// names every method the server answers (anything else is UNIMPLEMENTED) and dispatch starts the
// method at path in its handler actor. No dynamic dispatch, whatever capabilities the handlers use.
// !caps: (!io !actors !e !try)
func grpcServerStartDispatchOpts(port int64, dispatch GsDispatchOf, paths map[string]bool, opts GrpcServerOpts) *GrpcServer {
	return gsStartH2c(port, makeGsdisp(dispatch, grpcNewRoutes(), nil), boolPathsToModes(paths), opts)
}

// Start a cleartext h2c gRPC server on port (0 picks an ephemeral port) with explicit bounds.
// !caps: (!io !actors !e !try)
func grpcServerStartOpts(port int64, routes GrpcRoutesOf, opts GrpcServerOpts) *GrpcServer {
	return gsStartH2c(port, makeGsdisp(gsNoDispatch, routes, true), routePaths(routes), opts)
}

// Start a cleartext h2c gRPC server with default bounds.
// !caps: (!io !actors !e !try)
func grpcServerStart(port int64, routes GrpcRoutesOf) *GrpcServer {
	return grpcServerStartOpts(port, routes, grpcDefaultServerOpts())
}

// Bind port and run a TLS 1.3 ALPN h2 server over a dispatch source: the options are parsed once and
// one accept loop hands every socket to its own handshake actor. nil on invalid options or bind failure.
// local
// !caps: (!io !fs-ro !actors !e !try)
func gsStartTls(port int64, disp GsDisp, paths map[string]int64, certDer string, key string, topts map[AlSym]string, opts GrpcServerOpts) *GrpcServer {
	o := gsNormOpts(opts)
	tmo := gs.gsHsMsImpl(topts, grpcserveroptsHandshakeMs(o))
	cfg := func() any {
		if (alTruthy(gs.tlsOptsOkImpl(key, certDer, topts)) && (tmo > 0)) {
			r := xaTry(
				func() *tls.Tlsservercfg {
					return tls.acrTlsServerCfgOpts(certDer, key, alPut(topts, alSym("alpn"), "h2"))
				},
			)
			if (vecp(r) && alEq(alAt(r, 0), alSym("ok"))) {
				return alAt(r, 1)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}()
	if (cfg == nil) {
		return nil
	} else {
		lr := net.acrTcpListenOpt(port)
		if (lr == nil) {
			return nil
		} else {
			lfd := alHead(lr)
			mgr := gsSpawnMgr(disp, paths, o, 1)
			spawn(
				func() any {
					monitor(mgr)
					return gs.gsTlsAcceptLoop(lfd, cfg, tmo, mgr, map[any]any{})
				},
				nil,
			)
			return makeGrpcserver(lfd, alTail(lr), mgr)
		}
	}
}

// Start a TLS 1.3 ALPN h2 gRPC server dispatching through a statically effect-checked thunk: cert-der
// and key (32-byte Ed25519 seed or P-256 scalar per 'key-kind) plus acr-tls-accept-opts options
// ('cipher-pref, 'client-ca-pem, 'require-client-cert for mTLS, 'timeout-ms); ALPN is always "h2".
// !caps: (!io !fs-ro !actors !e !try)
func grpcServerStartDispatchTlsOpts(port int64, dispatch GsDispatchOf, paths map[string]bool, certDer string, key string, topts map[AlSym]string, opts GrpcServerOpts) *GrpcServer {
	return gsStartTls(
		port,
		makeGsdisp(dispatch, grpcNewRoutes(), nil),
		boolPathsToModes(paths),
		certDer,
		key,
		topts,
		opts,
	)
}

// Start a TLS 1.3 ALPN h2 gRPC server from a route table, with explicit bounds.
// !caps: (!io !fs-ro !actors !e !try)
func grpcServerStartTlsOpts(port int64, routes GrpcRoutesOf, certDer string, key string, topts map[AlSym]string, opts GrpcServerOpts) *GrpcServer {
	return gsStartTls(
		port,
		makeGsdisp(gsNoDispatch, routes, true),
		routePaths(routes),
		certDer,
		key,
		topts,
		opts,
	)
}

// Start a TLS 1.3 ALPN h2 gRPC server with default bounds.
// !caps: (!io !fs-ro !actors !e !try)
func grpcServerStartTls(port int64, routes GrpcRoutesOf, certDer string, key string, topts map[AlSym]string) *GrpcServer {
	return grpcServerStartTlsOpts(port, routes, certDer, key, topts, grpcDefaultServerOpts())
}

// Bound port of a running server.
func grpcServerPort(srv GrpcServer) int64 {
	return grpcserverPort(srv)
}

// Stop a server: close the listener, GOAWAY and close every connection, and wait until acceptors and
// connections are gone; t on a timely shutdown. The caller's mailbox is left exactly as it was.
// !caps: (!io !actors)
func grpcServerStop(srv GrpcServer) bool {
	var me AlPid[gs.Gsmgrreply] = self()
	mgr := grpcserverMgr(srv)
	net.acrTcpClose(grpcserverLfd(srv))
	monitor(mgr)
	send(mgr, gs.gsmgrstop(me))
	__xar_msg := alRecvTimeout(30000) // recv-match
	if __xar_msg == nil {
		return nil
	} else {
		__xar_m := alAt(__xar_msg, 1)
		if false {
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
						func() bool { p := alHead(alTail(__xar_m_2)); _ = p; return alEqual(p, mgr) }()) {
						p := alHead(alTail(__xar_m_2))
						_ = p
						_ = true
					}
				}
			}
			return ok
		}
		if (alIsPair(__xar_m) &&
			(alHead(__xar_m) == alSym("down")) &&
			(alIsPair(alTail(__xar_m)) &&
				(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
			p := alHead(alTail(__xar_m))
			_ = p
			if alEqual(p, mgr) {
				return nil
			}
		}
		panic("non-exhaustive")
	}
}

// Connect a cleartext h2c gRPC client to host:port; nil on failure.
// !caps: (!io !actors)
func grpcConnect(host string, port int64) *GrpcClient {
	return gs.grpcConnectImpl(host, port)
}

// Connect a gRPC client over TLS 1.3 offering only ALPN "h2".
// !caps: (!io !fs-ro !actors !try)
func grpcConnectTls(host string, port int64, sni string, opts map[AlSym]string) *GrpcClient {
	return gs.grpcConnectTlsImpl(host, port, sni, opts)
}

// Execute a raw gRPC call under one deadline.
// !caps: (!io !actors)
func grpcCallRaw(c GrpcClient, path string, body string, md map[string]string, timeoutMs int64) GrpcStreamResponse {
	return gs.grpcCallRawImpl(grpcclientH2(c), path, body, md, timeoutMs)
}

// Perform a server-streaming call returning every response message.
// !caps: (!io !actors)
func grpcCallStream(c GrpcClient, service string, method string, req string, md map[string]string, timeoutMs int64) GrpcStreamResponse {
	return gs.grpcCallStreamImpl(c, service, method, req, md, timeoutMs)
}

// Perform a unary call: a successful response must carry exactly one message.
// !caps: (!io !actors)
func grpcCall(c GrpcClient, service string, method string, req string, md map[string]string, timeoutMs int64) GrpcResponse {
	return gs.grpcCallImpl(c, service, method, req, md, timeoutMs)
}

// Rotate the client's TLS sending keys; nil on h2c.
// !caps: !actors
func grpcRekey(c GrpcClient, requestPeer bool) bool {
	return gs.grpcRekeyImpl(c, requestPeer)
}

// Close a client and confirm transport closure.
// !caps: (!io !actors)
func grpcClose(c GrpcClient) bool {
	return gs.grpcCloseImpl(c)
}

// Connect a cleartext h2c multiplexed streaming gRPC client.
// !caps: (!io !actors !try)
func grpcStreamConnect(host string, port int64) *GrpcStreamConn {
	return gs.grpcStreamConnect(host, port)
}

// Connect a cleartext h2c multiplexed streaming gRPC client with explicit message size bounds.
// !caps: (!io !actors !try)
func grpcStreamConnectOpts(host string, port int64, maxRecv int64, maxSend int64) *GrpcStreamConn {
	return gs.grpcStreamConnectOpts(host, port, maxRecv, maxSend)
}

// Connect a TLS 1.3 ALPN h2 multiplexed streaming gRPC client.
// !caps: (!io !fs-ro !actors !try)
func grpcStreamConnectTls(host string, port int64, sni string, opts map[AlSym]string) *GrpcStreamConn {
	return gs.grpcStreamConnectTls(host, port, sni, opts)
}

// Connect a TLS 1.3 ALPN h2 multiplexed streaming gRPC client with explicit message size bounds.
// !caps: (!io !fs-ro !actors !try)
func grpcStreamConnectTlsOpts(host string, port int64, sni string, opts map[AlSym]string, maxRecv int64, maxSend int64) *GrpcStreamConn {
	return gs.grpcStreamConnectTlsOpts(host, port, sni, opts, maxRecv, maxSend)
}

// Open a bidirectional streaming RPC on conn.
// !caps: (!io !actors)
func grpcOpenBidi(conn GrpcStreamConn, service string, method string, md map[string]string, timeoutMs int64) *GrpcClientStream {
	return gs.grpcOpenBidi(conn, service, method, md, timeoutMs)
}

// Open a client-streaming RPC on conn.
// !caps: (!io !actors)
func grpcOpenClientStream(conn GrpcStreamConn, service string, method string, md map[string]string, timeoutMs int64) *GrpcClientStream {
	return gs.grpcOpenClientStream(conn, service, method, md, timeoutMs)
}

// Send one framed payload message on an open client/bidi stream.
// !caps: (!io !actors)
func grpcClientSend(cs GrpcClientStream, payload string) bool {
	return gs.grpcClientSend(cs, payload)
}

// Half-close the client send side (END_STREAM) on an open client/bidi stream.
// !caps: (!io !actors)
func grpcClientCloseSend(cs GrpcClientStream) bool {
	return gs.grpcClientCloseSend(cs)
}

// Receive the next framed server message (or EOF/error) on an open client/bidi stream.
// !caps: (!io !actors)
func grpcClientRecv(cs GrpcClientStream) GrpcRecvItem {
	return gs.grpcClientRecv(cs)
}

// Receive the next framed server message (or EOF/error) within timeout-ms.
// !caps: (!io !actors)
func grpcClientRecvTimeout(cs GrpcClientStream, timeoutMs int64) GrpcRecvItem {
	return gs.grpcClientRecvTimeout(cs, timeoutMs)
}

// Cancel an active client/bidi stream with HTTP/2 RST_STREAM(CANCEL).
// !caps: !actors
func grpcClientCancel(cs GrpcClientStream) bool {
	return gs.grpcClientCancel(cs)
}

// Await stream completion and return final gRPC status, message, trailers, and any unread messages.
// !caps: (!io !actors)
func grpcClientFinish(cs GrpcClientStream) GrpcStreamResponse {
	return gs.grpcClientFinish(cs)
}

// Rotate TLS sending keys on a streaming client connection.
// !caps: !actors
func grpcStreamRekey(conn GrpcStreamConn, requestPeer bool) bool {
	return gs.grpcStreamRekey(conn, requestPeer)
}

// Gracefully close a streaming client connection.
// !caps: (!io !actors !try)
func grpcStreamClose(conn GrpcStreamConn) bool {
	return gs.grpcStreamClose(conn)
}

