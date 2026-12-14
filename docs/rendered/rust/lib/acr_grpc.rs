// [Alien pure view (rust) | 232 fns, 26 structs | 134 effectful]
// effects: spawn=9
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_grpc {
    // export: grpc-ok, grpc-cancelled, grpc-unknown, grpc-invalid-argument, grpc-deadline-exceeded, grpc-not-found, grpc-already-exists, grpc-permission-denied, grpc-resource-exhausted, grpc-failed-precondition, grpc-aborted, grpc-out-of-range, grpc-unimplemented, grpc-internal, grpc-unavailable, grpc-data-loss, grpc-unauthenticated, grpc-status-name, grpc-code, grpctlsctl, grpctlskeyupdate, grpctlslink, make-grpctlslink, grpctlslink-transport, grpctlslink-ctl, grpctlslink-cipher, grpctlslink-alpn, grpctlslink-peer-cert, grpcreply, make-grpcreply, grpcreply-payload, grpcreply-status, grpcreply-message, grpcreply-trailers, grpcstatus, make-grpcstatus, grpcstatus-status, grpcstatus-message, grpcstatus-trailers, grpcunaryfn, grpcstreamfn, grpcemitter, grpc-emit, grpcroutes, make-grpcroutes, grpcroutes-unary, grpcroutes-stream, grpcunaryfnof, grpcstreamfnof, grpcroutesof, make-grpcroutesof, grpcroutesof-unary, grpcroutesof-stream, grpcroutesof-client-stream, grpcroutesof-bidi, grpcunarym, make-grpcunarym, grpcunarym-f, grpcstreamm, make-grpcstreamm, grpcstreamm-f, grpcstream, grpcstream-sid, grpc-stream-recv, grpc-stream-recv-timeout, grpc-stream-send, grpcclientstreamfn, grpcclientstreamfnof, grpcclientstreamm, make-grpcclientstreamm, grpcclientstreamm-f, grpcbidifn, grpcbidifnof, grpcbidim, make-grpcbidim, grpcbidim-f, grpccallinfo, make-grpccallinfo, grpccallinfo-path, grpccallinfo-metadata, grpccallinfo-deadline-ns, grpccallinfo-kind, grpcinterceptres, grpcinterceptallow, grpcinterceptdeny, grpcinterceptorof, grpcinterceptorm, make-grpcinterceptorm, grpcinterceptorm-f, grpcpostinterceptorof, grpcpostinterceptorm, make-grpcpostinterceptorm, grpcpostinterceptorm-f, grpc-route-client-stream, grpc-route-bidi, grpc-with-interceptor, grpc-with-post-interceptor, grpcrecvitem, grpcrecvmsg, grpcrecveof, grpcrecverr, grpcstreamconn, grpcstreamconn-transport, grpcstreamconn-ctl, grpcstreamconn-authority, grpcstreamconn-cipher, grpcstreamconn-alpn, grpcstreamconn-peer-cert, grpcclientstream, grpcclientstream-sid, grpc-stream-connect, grpc-stream-connect-opts, grpc-stream-connect-tls, grpc-stream-connect-tls-opts, grpc-open-bidi, grpc-open-client-stream, grpc-client-send, grpc-client-close-send, grpc-client-recv, grpc-client-recv-timeout, grpc-client-cancel, grpc-client-finish, grpc-stream-rekey, grpc-stream-close, grpcresponse, make-grpcresponse, grpcresponse-status, grpcresponse-message, grpcresponse-payload, grpcresponse-headers, grpcresponse-trailers, grpcstreamresponse, make-grpcstreamresponse, grpcstreamresponse-status, grpcstreamresponse-message, grpcstreamresponse-messages, grpcstreamresponse-headers, grpcstreamresponse-trailers, grpcserveropts, make-grpcserveropts, grpcserveropts-max-recv, grpcserveropts-max-send, grpcserveropts-max-streams, grpcserveropts-max-handler-ms, grpcserveropts-acceptors, grpcserveropts-handshake-ms, grpcserveropts-idle-ms, grpc-max-message, grpcclient, grpcclient-h2, grpcclient-transport, grpcclient-ctl, grpcclient-authority, grpcclient-cipher, grpcclient-alpn, grpcclient-peer-cert, grpcserver, grpcserver-port, grpc-reply-full, grpc-ok, grpc-error, grpc-status-ok, grpc-status-error, grpc-new-routes, grpc-route-unary, grpc-route-stream, grpc-default-server-opts, grpc-pct-encode, grpc-pct-decode, grpc-base64-encode, grpc-base64-decode, grpc-binary-metadata-values, grpc-parse-timeout, grpc-format-timeout, grpc-http-status-to-code, grpc-h2-tls-transport, grpc-h2-start-tls, grpc-h2-connect-tls, grpc-h2-tls-rekey, grpc-server-start, grpc-server-start-opts, grpc-server-start-tls, grpc-server-start-tls-opts, gsmsg, gsdispatchof, grpc-dispatch-unary, grpc-dispatch-stream, grpc-server-start-dispatch-opts, grpc-server-start-dispatch-tls-opts, grpc-server-port, grpc-server-stop, grpc-connect, grpc-connect-tls, grpc-call, grpc-call-stream, grpc-call-raw, grpc-rekey, grpc-close

    use acr_net as net;

    use acr_h2 as h2;

    use acr_tls as tls;

    use acr_proto as pb;

    use acr_supervisor as sup;

    use result::*;

    use acr_grpc_codec as gc;

    use acr_grpc_tls as gt;

    use acr_grpc_stream as gs;

    /// gRPC status 0: the call completed successfully.
    pub fn grpc_ok() -> i64 {
        0
    }

    /// gRPC status 1: the call was cancelled (typically by the caller).
    pub fn grpc_cancelled() -> i64 {
        1
    }

    /// gRPC status 2: unknown error (also used for unmapped HTTP statuses and crashed handlers).
    pub fn grpc_unknown() -> i64 {
        2
    }

    /// gRPC status 3: the client supplied an invalid argument.
    pub fn grpc_invalid_argument() -> i64 {
        3
    }

    /// gRPC status 4: the deadline expired before the call completed.
    pub fn grpc_deadline_exceeded() -> i64 {
        4
    }

    /// gRPC status 5: a requested entity was not found.
    pub fn grpc_not_found() -> i64 {
        5
    }

    /// gRPC status 6: the entity the client tried to create already exists.
    pub fn grpc_already_exists() -> i64 {
        6
    }

    /// gRPC status 7: the caller lacks permission for the operation.
    pub fn grpc_permission_denied() -> i64 {
        7
    }

    /// gRPC status 8: a resource (such as the message size bound) was exhausted.
    pub fn grpc_resource_exhausted() -> i64 {
        8
    }

    /// gRPC status 9: the system is not in a state required for the operation.
    pub fn grpc_failed_precondition() -> i64 {
        9
    }

    /// gRPC status 10: the operation was aborted (concurrency conflict).
    pub fn grpc_aborted() -> i64 {
        10
    }

    /// gRPC status 11: the operation was attempted past the valid range.
    pub fn grpc_out_of_range() -> i64 {
        11
    }

    /// gRPC status 12: the method is not implemented or not registered.
    pub fn grpc_unimplemented() -> i64 {
        12
    }

    /// gRPC status 13: an internal invariant (including wire framing) was broken.
    pub fn grpc_internal() -> i64 {
        13
    }

    /// gRPC status 14: the service is unavailable (transport failure, refused stream, GOAWAY).
    pub fn grpc_unavailable() -> i64 {
        14
    }

    /// gRPC status 15: unrecoverable data loss or corruption.
    pub fn grpc_data_loss() -> i64 {
        15
    }

    /// gRPC status 16: the request lacks valid authentication credentials.
    pub fn grpc_unauthenticated() -> i64 {
        16
    }

    /// Canonical upper-case name of a gRPC status code, or "CODE_<n>" for codes outside 0..16.
    pub fn grpc_status_name(code: i64) -> String {
        gs::grpc_status_name_impl(code)
    }

    /// Status code for a lowercase symbol name ('ok .. 'unauthenticated), or -1 for unknown.
    pub fn grpc_code(name: Symbol) -> i64 {
        gs::grpc_code_impl(name)
    }

    /// Control messages accepted by a TLS transport writer actor (defined in lib/acr_grpc_tls.aln).
    pub type GrpcTlsCtl = gt::Grpctlsctl;

    /// Ask a TLS transport writer to send a KeyUpdate (request-peer also asks the peer to rotate its keys).
    pub fn grpctlskeyupdate(request_peer: bool) -> GrpcTlsCtl {
        gt::grpctlskeyupdate(request_peer)
    }

    /// Established TLS 1.3 ALPN h2 link (defined in lib/acr_grpc_stream.aln).
    pub type GrpcTlsLink = gs::Grpctlslink;

    /// Construct a GrpcTlsLink (re-export wrapper).
    pub fn make_grpctlslink(tr: h2::H2transport, ctl: Pid<GrpcTlsCtl>, cipher: i64, alpn: String, pc: String) -> GrpcTlsLink {
        gs::make_grpctlslink(tr, ctl, cipher, alpn, pc)
    }

    /// Transport of a GrpcTlsLink.
    pub fn grpctlslink_transport(l: GrpcTlsLink) -> h2::H2transport {
        gs::grpctlslink_transport(l)
    }

    /// Control pid of a GrpcTlsLink.
    pub fn grpctlslink_ctl(l: GrpcTlsLink) -> Pid<GrpcTlsCtl> {
        gs::grpctlslink_ctl(l)
    }

    /// Negotiated TLS cipher suite of a GrpcTlsLink.
    pub fn grpctlslink_cipher(l: GrpcTlsLink) -> i64 {
        gs::grpctlslink_cipher(l)
    }

    /// Negotiated ALPN protocol of a GrpcTlsLink.
    pub fn grpctlslink_alpn(l: GrpcTlsLink) -> String {
        gs::grpctlslink_alpn(l)
    }

    /// Peer DER certificate of a GrpcTlsLink.
    pub fn grpctlslink_peer_cert(l: GrpcTlsLink) -> String {
        gs::grpctlslink_peer_cert(l)
    }

    /// Incremental receive item for server/client gRPC streams (defined in lib/acr_grpc_stream.aln).
    pub type GrpcRecvItem = gs::Grpcrecvitem;

    /// Construct a received message item.
    pub fn grpcrecvmsg(payload: String) -> GrpcRecvItem {
        gs::grpcrecvmsg(payload)
    }

    /// Construct an end-of-stream item.
    pub fn grpcrecveof() -> GrpcRecvItem {
        gs::grpcrecveof()
    }

    /// Construct a stream receive error item.
    pub fn grpcrecverr(code: i64, detail: String) -> GrpcRecvItem {
        gs::grpcrecverr(code, detail)
    }

    /// Multiplexed streaming gRPC client connection (defined in lib/acr_grpc_stream.aln).
    pub type GrpcStreamConn = gs::Grpcstreamconn;

    /// Open client/bidi stream handle on a GrpcStreamConn.
    pub type GrpcClientStream = gs::Grpcclientstream;

    /// Transport of a GrpcStreamConn.
    pub fn grpcstreamconn_transport(c: GrpcStreamConn) -> h2::H2transport {
        gs::grpcstreamconn_transport(c)
    }

    /// TLS control handle of a GrpcStreamConn.
    pub fn grpcstreamconn_ctl(c: GrpcStreamConn) -> Option<Pid<GrpcTlsCtl>> {
        gs::grpcstreamconn_ctl(c)
    }

    /// Authority string of a GrpcStreamConn.
    pub fn grpcstreamconn_authority(c: GrpcStreamConn) -> String {
        gs::grpcstreamconn_authority(c)
    }

    /// Negotiated TLS cipher of a GrpcStreamConn.
    pub fn grpcstreamconn_cipher(c: GrpcStreamConn) -> i64 {
        gs::grpcstreamconn_cipher(c)
    }

    /// Negotiated ALPN protocol of a GrpcStreamConn.
    pub fn grpcstreamconn_alpn(c: GrpcStreamConn) -> String {
        gs::grpcstreamconn_alpn(c)
    }

    /// Peer DER certificate of a GrpcStreamConn.
    pub fn grpcstreamconn_peer_cert(c: GrpcStreamConn) -> String {
        gs::grpcstreamconn_peer_cert(c)
    }

    /// HTTP/2 stream ID of an open GrpcClientStream.
    pub fn grpcclientstream_sid(cs: GrpcClientStream) -> i64 {
        gs::grpcclientstream_sid(cs)
    }

    /// Unary handler result: response message bytes (sent only when status is GRPC-OK), status code,
    /// status message, and custom trailing metadata.
    pub struct GrpcReply {
        pub payload: String,
        pub status: i64,
        pub message: String,
        pub trailers: HashMap<String, String>,
    }

    pub fn make_grpcreply(payload: String, status: i64, message: String, trailers: HashMap<String, String>) -> GrpcReply {
        GrpcReply { payload, status, message, trailers }
    }

    /// Final status of a server-streaming handler (its messages were already sent by emit).
    pub struct GrpcStatus {
        pub status: i64,
        pub message: String,
        pub trailers: HashMap<String, String>,
    }

    pub fn make_grpcstatus(status: i64, message: String, trailers: HashMap<String, String>) -> GrpcStatus {
        GrpcStatus { status, message, trailers }
    }

    /// Unary method implementation: (request bytes, metadata) -> GrpcReply, publishing its own effects !e.
    pub type GrpcUnaryFnOf = Box<dyn Fn(String, HashMap<String, String>) -> GrpcReply>;

    /// Unary handler at the default ACR handler effects, for callers naming the type without an !e.
    pub type GrpcUnaryFn = GrpcUnaryFnOf;

    /// One registered unary method; the nominal wrapper keeps route maps free of raw callback containers.
    pub struct GrpcUnaryM {
        pub f: GrpcUnaryFnOf,
    }

    pub fn make_grpcunarym(f: GrpcUnaryFnOf) -> GrpcUnaryM {
        GrpcUnaryM { f }
    }

    /// Handle given to a server-streaming handler for sending response messages with grpc-emit.
    pub struct GrpcEmitter {
        pub coord: Pid<GsMsg>,
        pub sid: i64,
        pub me: Pid<GsAck>,
    }

    pub fn make_grpcemitter(coord: Pid<GsMsg>, sid: i64, me: Pid<GsAck>) -> GrpcEmitter {
        GrpcEmitter { coord, sid, me }
    }

    /// Server-streaming method implementation: (request, metadata, emitter) -> GrpcStatus, effects !e.
    pub type GrpcStreamFnOf = Box<dyn Fn(String, HashMap<String, String>, GrpcEmitter) -> GrpcStatus>;

    /// Server-streaming handler at the default ACR handler effects.
    pub type GrpcStreamFn = GrpcStreamFnOf;

    /// One registered server-streaming method, wrapped like GrpcUnaryM.
    pub struct GrpcStreamM {
        pub f: GrpcStreamFnOf,
    }

    pub fn make_grpcstreamm(f: GrpcStreamFnOf) -> GrpcStreamM {
        GrpcStreamM { f }
    }

    /// Handle given to a client-streaming or bidirectional handler for incremental recv and optional send.
    pub struct GrpcStream {
        pub coord: Pid<GsMsg>,
        pub sid: i64,
        pub can_send: bool,
    }

    pub fn make_grpcstream(coord: Pid<GsMsg>, sid: i64, can_send: bool) -> GrpcStream {
        GrpcStream { coord, sid, can_send }
    }

    /// Client-streaming method implementation: (metadata, stream) -> GrpcReply, effects !e.
    pub type GrpcClientStreamFnOf = Box<dyn Fn(HashMap<String, String>, GrpcStream) -> GrpcReply>;

    /// Client-streaming handler at the default ACR handler effects.
    pub type GrpcClientStreamFn = GrpcClientStreamFnOf;

    /// One registered client-streaming method wrapper.
    pub struct GrpcClientStreamM {
        pub f: GrpcClientStreamFnOf,
    }

    pub fn make_grpcclientstreamm(f: GrpcClientStreamFnOf) -> GrpcClientStreamM {
        GrpcClientStreamM { f }
    }

    /// Bidirectional streaming method implementation: (metadata, stream) -> GrpcStatus, effects !e.
    pub type GrpcBidiFnOf = Box<dyn Fn(HashMap<String, String>, GrpcStream) -> GrpcStatus>;

    /// Bidirectional streaming handler at the default ACR handler effects.
    pub type GrpcBidiFn = GrpcBidiFnOf;

    /// One registered bidirectional streaming method wrapper.
    pub struct GrpcBidiM {
        pub f: GrpcBidiFnOf,
    }

    pub fn make_grpcbidim(f: GrpcBidiFnOf) -> GrpcBidiM {
        GrpcBidiM { f }
    }

    /// Call context passed to server interceptors: method path, decoded metadata, monotonic deadline ns (0 = none),
    /// and RPC kind ('unary, 'server-stream, 'client-stream, 'bidi).
    pub struct GrpcCallInfo {
        pub path: String,
        pub metadata: HashMap<String, String>,
        pub deadline_ns: i64,
        pub kind: Symbol,
    }

    pub fn make_grpccallinfo(path: String, metadata: HashMap<String, String>, deadline_ns: i64, kind: Symbol) -> GrpcCallInfo {
        GrpcCallInfo { path, metadata, deadline_ns, kind }
    }

    /// Result of a pre-call server interceptor: allow with updated metadata or reject immediately with status.
    #[derive(Debug, Clone, PartialEq)]
    pub enum GrpcInterceptRes {
        GrpcInterceptAllow(HashMap<String, String>),
        GrpcInterceptDeny(i64, String, HashMap<String, String>),
    }

    /// Pre-call server interceptor function with covariant effect variable !e.
    pub type GrpcInterceptorOf = Box<dyn Fn(GrpcCallInfo) -> GrpcInterceptRes>;

    /// Nominal wrapper for one pre-call interceptor.
    pub struct GrpcInterceptorM {
        pub f: GrpcInterceptorOf,
    }

    pub fn make_grpcinterceptorm(f: GrpcInterceptorOf) -> GrpcInterceptorM {
        GrpcInterceptorM { f }
    }

    /// Post-call server interceptor receiving (info, status, message, trailers) and returning updated trailers.
    pub type GrpcPostInterceptorOf = Box<dyn Fn(GrpcCallInfo, i64, String, HashMap<String, String>) -> HashMap<String, String>>;

    /// Nominal wrapper for one post-call interceptor.
    pub struct GrpcPostInterceptorM {
        pub f: GrpcPostInterceptorOf,
    }

    pub fn make_grpcpostinterceptorm(f: GrpcPostInterceptorOf) -> GrpcPostInterceptorM {
        GrpcPostInterceptorM { f }
    }

    /// Route tables keyed by "/<service>/<method>" plus ordered pre/post interceptor chains; covariant !e
    /// publishes every handler and interceptor capability statically.
    pub struct GrpcRoutesOf {
        pub unary: HashMap<String, GrpcUnaryM>,
        pub stream: HashMap<String, GrpcStreamM>,
        pub client_stream: HashMap<String, GrpcClientStreamM>,
        pub bidi: HashMap<String, GrpcBidiM>,
        pub interceptors: Vec<GrpcInterceptorM>,
        pub post_interceptors: Vec<GrpcPostInterceptorM>,
    }

    pub fn make_grpcroutesof(unary: HashMap<String, GrpcUnaryM>, stream: HashMap<String, GrpcStreamM>, client_stream: HashMap<String, GrpcClientStreamM>, bidi: HashMap<String, GrpcBidiM>, interceptors: Vec<GrpcInterceptorM>, post_interceptors: Vec<GrpcPostInterceptorM>) -> GrpcRoutesOf {
        GrpcRoutesOf { unary, stream, client_stream, bidi, interceptors, post_interceptors }
    }

    /// Route table at the default ACR handler effects.
    pub type GrpcRoutes = GrpcRoutesOf;

    /// Outcome of a unary call (defined in lib/acr_grpc_stream.aln).
    pub type GrpcResponse = gs::Grpcresponse;

    /// Construct a GrpcResponse.
    pub fn make_grpcresponse(status: i64, msg: String, payload: String, hdrs: HashMap<String, String>, trl: HashMap<String, String>) -> GrpcResponse {
        gs::make_grpcresponse(status, msg, payload, hdrs, trl)
    }

    /// Status code of a GrpcResponse.
    pub fn grpcresponse_status(r: GrpcResponse) -> i64 {
        gs::grpcresponse_status(r)
    }

    /// Decoded status message of a GrpcResponse.
    pub fn grpcresponse_message(r: GrpcResponse) -> String {
        gs::grpcresponse_message(r)
    }

    /// Payload bytes of a GrpcResponse.
    pub fn grpcresponse_payload(r: GrpcResponse) -> String {
        gs::grpcresponse_payload(r)
    }

    /// Response headers of a GrpcResponse.
    pub fn grpcresponse_headers(r: GrpcResponse) -> HashMap<String, String> {
        gs::grpcresponse_headers(r)
    }

    /// Response trailers of a GrpcResponse.
    pub fn grpcresponse_trailers(r: GrpcResponse) -> HashMap<String, String> {
        gs::grpcresponse_trailers(r)
    }

    /// Outcome of a streaming call (defined in lib/acr_grpc_stream.aln).
    pub type GrpcStreamResponse = gs::Grpcstreamresponse;

    /// Construct a GrpcStreamResponse.
    pub fn make_grpcstreamresponse(status: i64, msg: String, msgs: Vec<String>, hdrs: HashMap<String, String>, trl: HashMap<String, String>) -> GrpcStreamResponse {
        gs::make_grpcstreamresponse(status, msg, msgs, hdrs, trl)
    }

    /// Status code of a GrpcStreamResponse.
    pub fn grpcstreamresponse_status(r: GrpcStreamResponse) -> i64 {
        gs::grpcstreamresponse_status(r)
    }

    /// Decoded status message of a GrpcStreamResponse.
    pub fn grpcstreamresponse_message(r: GrpcStreamResponse) -> String {
        gs::grpcstreamresponse_message(r)
    }

    /// Received message payloads of a GrpcStreamResponse.
    pub fn grpcstreamresponse_messages(r: GrpcStreamResponse) -> Vec<String> {
        gs::grpcstreamresponse_messages(r)
    }

    /// Response headers of a GrpcStreamResponse.
    pub fn grpcstreamresponse_headers(r: GrpcStreamResponse) -> HashMap<String, String> {
        gs::grpcstreamresponse_headers(r)
    }

    /// Response trailers of a GrpcStreamResponse.
    pub fn grpcstreamresponse_trailers(r: GrpcStreamResponse) -> HashMap<String, String> {
        gs::grpcstreamresponse_trailers(r)
    }

    /// Server bounds: message sizes (clamped to the 16 MiB framing limit), streams per connection, RPC
    /// lifetime (0 = only grpc-timeout), acceptors (compatibility only), handshake timeout, and the idle
    /// budget after which a connection with no progress is closed with GOAWAY. 256 connections per server.
    pub struct GrpcServerOpts {
        pub max_recv: i64,
        pub max_send: i64,
        pub max_streams: i64,
        pub max_handler_ms: i64,
        pub acceptors: i64,
        pub handshake_ms: i64,
        pub idle_ms: i64,
    }

    pub fn make_grpcserveropts(max_recv: i64, max_send: i64, max_streams: i64, max_handler_ms: i64, acceptors: i64, handshake_ms: i64, idle_ms: i64) -> GrpcServerOpts {
        GrpcServerOpts { max_recv, max_send, max_streams, max_handler_ms, acceptors, handshake_ms, idle_ms }
    }

    /// Connected gRPC client handle (defined in lib/acr_grpc_stream.aln).
    pub type GrpcClient = gs::Grpcclient;

    /// Underlying H2Client of a GrpcClient.
    pub fn grpcclient_h2(c: GrpcClient) -> h2::H2client {
        gs::grpcclient_h2(c)
    }

    /// Underlying H2Transport of a GrpcClient.
    pub fn grpcclient_transport(c: GrpcClient) -> h2::H2transport {
        gs::grpcclient_transport(c)
    }

    /// TLS control handle of a GrpcClient.
    pub fn grpcclient_ctl(c: GrpcClient) -> Option<Pid<GrpcTlsCtl>> {
        gs::grpcclient_ctl(c)
    }

    /// Authority string of a GrpcClient.
    pub fn grpcclient_authority(c: GrpcClient) -> String {
        gs::grpcclient_authority(c)
    }

    /// Negotiated TLS cipher of a GrpcClient.
    pub fn grpcclient_cipher(c: GrpcClient) -> i64 {
        gs::grpcclient_cipher(c)
    }

    /// Negotiated ALPN protocol of a GrpcClient.
    pub fn grpcclient_alpn(c: GrpcClient) -> String {
        gs::grpcclient_alpn(c)
    }

    /// Peer DER certificate of a GrpcClient.
    pub fn grpcclient_peer_cert(c: GrpcClient) -> String {
        gs::grpcclient_peer_cert(c)
    }

    /// Running gRPC server handle.
    pub struct GrpcServer {
        pub lfd: i64,
        pub port: i64,
        pub mgr: Pid<gs::Gsmgrmsg>,
    }

    pub fn make_grpcserver(lfd: i64, port: i64, mgr: Pid<gs::Gsmgrmsg>) -> GrpcServer {
        GrpcServer { lfd, port, mgr }
    }

    /// Messages to a pooled handler watcher: run stream sid in a fresh handler actor, or cancel stream sid (0 stops
    /// the watcher; a stale id is ignored).
    #[derive(Debug, Clone, PartialEq)]
    pub enum GsWatchMsg {
        GsWatchRun(i64, String, String, HashMap<String, String>, i64),
        GsWatchCancel(i64),
    }

    /// Messages handled by a server connection coordinator: frames and end-of-input from its reader,
    /// streamed messages, client-stream pulls and final statuses from handler actors, idle reports, and stop.
    #[derive(Debug, Clone, PartialEq)]
    pub enum GsMsg {
        GsInFrame(h2::H2frame, i64),
        GsInEnd(i64, String),
        GsEmit(i64, String, Pid<GsAck>, i64),
        GsEmitCancel(i64, i64),
        GsPull(i64, Pid<GsAck>, i64),
        GsPullCancel(i64, i64),
        GsFinish(i64, i64, String, String, bool, HashMap<String, String>),
        GsWatchIdle(Pid<GsWatchMsg>),
        GsStop,
    }

    /// Acknowledgements to streaming handler emit and pull operations.
    #[derive(Debug, Clone, PartialEq)]
    pub enum GsAck {
        GsAckOk(i64, bool),
        GsPullRes(i64, GrpcRecvItem),
    }

    /// The coordinator admits just one frame at a time from the reader.
    #[derive(Debug, Clone, PartialEq)]
    pub enum GsReadAck {
        GsReadNext,
    }

    /// Incremental segmented input, O(1) FIFO message queue, and pull waiter state for one stream.
    pub struct GsInState {
        pub active: bool,
        pub buf: gs::Grpcinput,
        pub msgs: gs::Msgqueue,
        pub err: Option<(i64, String)>,
        pub waiter: Option<(Pid<GsAck>, i64)>,
    }

    pub fn make_gsinstate(active: bool, buf: gs::Grpcinput, msgs: gs::Msgqueue, err: Option<(i64, String)>, waiter: Option<(Pid<GsAck>, i64)>) -> GsInState {
        GsInState { active, buf, msgs, err, waiter }
    }

    /// Per-stream server state: path, headers, chunks, windows, response queue, trailers, deadline, clen, and input.
    pub struct GsStream {
        pub path: String,
        pub headers: HashMap<String, String>,
        pub chunks: Vec<String>,
        pub recv_bytes: i64,
        pub recv_win: i64,
        pub unacked: i64,
        pub remote_closed: bool,
        pub watcher: Option<Pid<GsWatchMsg>>,
        pub send_win: i64,
        pub resp_started: bool,
        pub out: Vec<String>,
        pub out_off: i64,
        pub out_bytes: i64,
        pub trailers: Option<Vec<(String, String)>>,
        pub finished: bool,
        pub waiter: Option<(Pid<GsAck>, i64)>,
        pub deadline: i64,
        pub rx_at: i64,
        pub clen: i64,
        pub data_bytes: i64,
        pub in_: GsInState,
    }

    pub fn make_gsstream(path: String, headers: HashMap<String, String>, chunks: Vec<String>, recv_bytes: i64, recv_win: i64, unacked: i64, remote_closed: bool, watcher: Option<Pid<GsWatchMsg>>, send_win: i64, resp_started: bool, out: Vec<String>, out_off: i64, out_bytes: i64, trailers: Option<Vec<(String, String)>>, finished: bool, waiter: Option<(Pid<GsAck>, i64)>, deadline: i64, rx_at: i64, clen: i64, data_bytes: i64, in_: GsInState) -> GsStream {
        GsStream { path, headers, chunks, recv_bytes, recv_win, unacked, remote_closed, watcher, send_win, resp_started, out, out_off, out_bytes, trailers, finished, waiter, deadline, rx_at, clen, data_bytes, in_ }
    }

    /// Dispatch thunk of a running server: starts the method registered at path for one stream, as the entry of that
    /// stream's fresh handler actor. Its !e publishes the handler capabilities, so no dispatch here is dynamic. It should
    /// end by tail-calling grpc-dispatch-unary or grpc-dispatch-stream: work after the final status still holds an
    /// in-flight handler slot, with no stream deadline left to cancel it. A top-level function is spawned directly, so no
    /// closure is copied per call.
    pub type GsDispatchOf = Box<dyn Fn(Pid<GsMsg>, i64, String, String, HashMap<String, String>) -> bool>;

    /// What a running server dispatches through: a caller-supplied thunk or a route table (use-routes
    /// selects). Both publish their handlers' effects as the covariant !e, so no call here is dynamic.
    pub struct GsDisp {
        pub thunk: GsDispatchOf,
        pub routes: GrpcRoutesOf,
        pub use_routes: bool,
    }

    pub fn make_gsdisp(thunk: GsDispatchOf, routes: GrpcRoutesOf, use_routes: bool) -> GsDisp {
        GsDisp { thunk, routes, use_routes }
    }

    /// Server connection coordinator state threaded through its actor loop; wbuf holds wire bytes (newest
    /// first), progress-at the last progress event, activity its count, rx-progress the body bytes since
    /// the last unit, and watchers every live handler watcher (cancelled ones included) with the stream it runs (0 once
    /// its stream finished); idle holds the watchers that reported their handler gone and may take a new stream.
    pub struct GsConn {
        pub tr: h2::H2transport,
        pub dec: h2::Hpackctx,
        pub enc: h2::Hpackctx,
        pub streams: HashMap<i64, GsStream>,
        pub last_sid: i64,
        pub cont_sid: i64,
        pub cont_chunks: Vec<String>,
        pub cont_es: bool,
        pub conn_recv_win: i64,
        pub conn_unacked: i64,
        pub conn_send_win: i64,
        pub peer_init_win: i64,
        pub peer_max_frame: i64,
        pub got_settings: bool,
        pub goaway_in: bool,
        pub wbuf: Vec<String>,
        pub wbytes: i64,
        pub routes_dispatch: GsDisp,
        pub routes_paths: HashMap<String, i64>,
        pub opts: GrpcServerOpts,
        pub peer_cert: String,
        pub preface_until: i64,
        pub cont_at: i64,
        pub progress_at: i64,
        pub activity: i64,
        pub rx_progress: i64,
        pub buf_bytes: i64,
        pub watchers: HashMap<Pid<GsWatchMsg>, i64>,
        pub idle: Vec<Pid<GsWatchMsg>>,
        pub flood: gc::Gsflood,
    }

    pub fn make_gsconn(tr: h2::H2transport, dec: h2::Hpackctx, enc: h2::Hpackctx, streams: HashMap<i64, GsStream>, last_sid: i64, cont_sid: i64, cont_chunks: Vec<String>, cont_es: bool, conn_recv_win: i64, conn_unacked: i64, conn_send_win: i64, peer_init_win: i64, peer_max_frame: i64, got_settings: bool, goaway_in: bool, wbuf: Vec<String>, wbytes: i64, routes_dispatch: GsDisp, routes_paths: HashMap<String, i64>, opts: GrpcServerOpts, peer_cert: String, preface_until: i64, cont_at: i64, progress_at: i64, activity: i64, rx_progress: i64, buf_bytes: i64, watchers: HashMap<Pid<GsWatchMsg>, i64>, idle: Vec<Pid<GsWatchMsg>>, flood: gc::Gsflood) -> GsConn {
        GsConn { tr, dec, enc, streams, last_sid, cont_sid, cont_chunks, cont_es, conn_recv_win, conn_unacked, conn_send_win, peer_init_win, peer_max_frame, got_settings, goaway_in, wbuf, wbytes, routes_dispatch, routes_paths, opts, peer_cert, preface_until, cont_at, progress_at, activity, rx_progress, buf_bytes, watchers, idle, flood }
    }

    /// Result of applying a SETTINGS payload: err is 0 or an HTTP/2 error code.
    pub struct GsSet {
        pub err: i64,
        pub st: GsConn,
    }

    pub fn make_gsset(err: i64, st: GsConn) -> GsSet {
        GsSet { err, st }
    }

    /// Result of one round-robin DATA drain pass.
    pub struct GsPass {
        pub st: GsConn,
        pub progressed: bool,
    }

    pub fn make_gspass(st: GsConn, progressed: bool) -> GsPass {
        GsPass { st, progressed }
    }

    /// Percent-encode a status message for the grpc-message header.
    pub fn grpc_pct_encode(s: String) -> String {
        gc::grpc_pct_encode(s)
    }

    /// Decode a percent-encoded grpc-message value.
    pub fn grpc_pct_decode(s: String) -> String {
        gc::grpc_pct_decode(s)
    }

    /// Base64-encode binary metadata ("-bin" header values).
    pub fn grpc_base64_encode(s: String) -> String {
        gc::grpc_base64_encode(s)
    }

    /// Decode padded or unpadded Base64 (gRPC binary metadata); nil when malformed.
    pub fn grpc_base64_decode(s: String) -> Option<String> {
        gc::grpc_base64_decode(s)
    }

    /// Read all decoded occurrences of a binary metadata key, in wire order.
    pub fn grpc_binary_metadata_values(md: HashMap<String, String>, k: String) -> Vec<String> {
        gc::grpc_binary_metadata_values(md, k)
    }

    /// Parse a grpc-timeout value into milliseconds; -1 when malformed.
    pub fn grpc_parse_timeout(s: String) -> i64 {
        gc::grpc_parse_timeout(s)
    }

    /// Format a millisecond deadline as grpc-timeout ("250m", or whole seconds when too large).
    pub fn grpc_format_timeout(ms: i64) -> String {
        gc::grpc_format_timeout(ms)
    }

    /// Map a non-200 HTTP status to a gRPC code (gRPC HTTP-to-gRPC status mapping).
    pub fn grpc_http_status_to_code(status: i64) -> i64 {
        gc::grpc_http_status_to_code(status)
    }

    /// Build a unary handler reply.
    pub fn grpc_reply_full(payload: String, status: i64, message: String, trailers: HashMap<String, String>) -> GrpcReply {
        make_grpcreply(payload, status, message, trailers)
    }

    /// Successful unary reply carrying payload and no custom trailers.
    pub fn grpc_ok(payload: String) -> GrpcReply {
        make_grpcreply(payload, 0, "", HashMap::new())
    }

    /// Failed unary reply (sent as a trailers-only response).
    pub fn grpc_error(status: i64, message: String) -> GrpcReply {
        make_grpcreply("", status, message, HashMap::new())
    }

    /// Successful final status for a server-streaming handler.
    pub fn grpc_status_ok() -> GrpcStatus {
        make_grpcstatus(0, "", HashMap::new())
    }

    /// Failed final status for a server-streaming handler.
    pub fn grpc_status_error(status: i64, message: String) -> GrpcStatus {
        make_grpcstatus(status, message, HashMap::new())
    }

    /// An empty route table. It is pure, so covariance widens it into whatever effects its methods use.
    pub fn grpc_new_routes() -> GrpcRoutesOf {
        let u: HashMap<String, GrpcUnaryM> = HashMap::new();
        let s: HashMap<String, GrpcStreamM> = HashMap::new();
        let c: HashMap<String, GrpcClientStreamM> = HashMap::new();
        let b: HashMap<String, GrpcBidiM> = HashMap::new();
        make_grpcroutesof(u, s, c, b, None, None)
    }

    /// Build a route table from its unary and server-streaming method maps (back-compat constructor).
    // !caps: !e
    pub fn make_grpcroutes(unary: HashMap<String, GrpcUnaryM>, stream: HashMap<String, GrpcStreamM>) -> GrpcRoutesOf {
        let c: HashMap<String, GrpcClientStreamM> = HashMap::new();
        let b: HashMap<String, GrpcBidiM> = HashMap::new();
        make_grpcroutesof(unary, stream, c, b, None, None)
    }

    /// Unary method map of a route table (back-compat accessor).
    // !caps: !e
    pub fn grpcroutes_unary(routes: GrpcRoutesOf) -> HashMap<String, GrpcUnaryM> {
        grpcroutesof_unary(routes)
    }

    /// Server-streaming method map of a route table (back-compat accessor).
    // !caps: !e
    pub fn grpcroutes_stream(routes: GrpcRoutesOf) -> HashMap<String, GrpcStreamM> {
        grpcroutesof_stream(routes)
    }

    /// Register a unary method under /<service>/<method> (replacing any method at that path).
    // !caps: !e
    pub fn grpc_route_unary(routes: GrpcRoutesOf, service: String, method: String, f: GrpcUnaryFnOf) -> GrpcRoutesOf {
        let path = concat("/", service, "/", method);
        make_grpcroutesof(
            map_put(grpcroutesof_unary(routes), path, make_grpcunarym(f)),
            map_del(grpcroutesof_stream(routes), path),
            map_del(grpcroutesof_client_stream(routes), path),
            map_del(grpcroutesof_bidi(routes), path),
            grpcroutesof_interceptors(routes),
            grpcroutesof_post_interceptors(routes)
        )
    }

    /// Register a server-streaming method under /<service>/<method> (replacing any method at that path).
    // !caps: !e
    pub fn grpc_route_stream(routes: GrpcRoutesOf, service: String, method: String, f: GrpcStreamFnOf) -> GrpcRoutesOf {
        let path = concat("/", service, "/", method);
        make_grpcroutesof(
            map_del(grpcroutesof_unary(routes), path),
            map_put(grpcroutesof_stream(routes), path, make_grpcstreamm(f)),
            map_del(grpcroutesof_client_stream(routes), path),
            map_del(grpcroutesof_bidi(routes), path),
            grpcroutesof_interceptors(routes),
            grpcroutesof_post_interceptors(routes)
        )
    }

    /// Register a client-streaming method under /<service>/<method> (replacing any method at that path).
    // !caps: !e
    pub fn grpc_route_client_stream(routes: GrpcRoutesOf, service: String, method: String, f: GrpcClientStreamFnOf) -> GrpcRoutesOf {
        let path = concat("/", service, "/", method);
        make_grpcroutesof(
            map_del(grpcroutesof_unary(routes), path),
            map_del(grpcroutesof_stream(routes), path),
            map_put(grpcroutesof_client_stream(routes), path, make_grpcclientstreamm(f)),
            map_del(grpcroutesof_bidi(routes), path),
            grpcroutesof_interceptors(routes),
            grpcroutesof_post_interceptors(routes)
        )
    }

    /// Register a bidirectional streaming method under /<service>/<method> (replacing any method at that path).
    // !caps: !e
    pub fn grpc_route_bidi(routes: GrpcRoutesOf, service: String, method: String, f: GrpcBidiFnOf) -> GrpcRoutesOf {
        let path = concat("/", service, "/", method);
        make_grpcroutesof(
            map_del(grpcroutesof_unary(routes), path),
            map_del(grpcroutesof_stream(routes), path),
            map_del(grpcroutesof_client_stream(routes), path),
            map_put(grpcroutesof_bidi(routes), path, make_grpcbidim(f)),
            grpcroutesof_interceptors(routes),
            grpcroutesof_post_interceptors(routes)
        )
    }

    /// Prepend a pre-call server interceptor to routes (outermost added runs first for all RPC kinds).
    // !caps: !e
    pub fn grpc_with_interceptor(routes: GrpcRoutesOf, ic: GrpcInterceptorOf) -> GrpcRoutesOf {
        grpcroutesof_with_interceptors(
            routes,
            cons(make_grpcinterceptorm(ic), grpcroutesof_interceptors(routes))
        )
    }

    /// Prepend a post-call server interceptor to routes (runs after handler or denial for logging/trailers).
    // !caps: !e
    pub fn grpc_with_post_interceptor(routes: GrpcRoutesOf, ic: GrpcPostInterceptorOf) -> GrpcRoutesOf {
        grpcroutesof_with_post_interceptors(
            routes,
            cons(make_grpcpostinterceptorm(ic), grpcroutesof_post_interceptors(routes))
        )
    }

    /// Add every key of a method map to a path-mode map (1 = buffered request, 2 = streaming input).
    // local
    fn path_set_add(ks: Vec<String>, mode: i64, acc: HashMap<String, i64>) -> HashMap<String, i64> {
        if ks.is_none() {
            acc
        } else {
            path_set_add(tail(ks), mode, map_put(acc, head(ks), mode))
        }
    }

    /// Registered method paths of a route table with dispatch mode (1 = unary/server-stream, 2 = client-stream/bidi).
    // local
    // !caps: !e
    fn route_paths(routes: GrpcRoutesOf) -> HashMap<String, i64> {
        path_set_add(map_keys(grpcroutesof_unary(routes)), 1, path_set_add(map_keys(grpcroutesof_stream(routes)), 1, path_set_add(map_keys(grpcroutesof_client_stream(routes)), 2, path_set_add(map_keys(grpcroutesof_bidi(routes)), 2, HashMap::new()))))
    }

    /// Convert a legacy bool path set to buffered-request mode entries.
    // local
    fn bool_paths_to_modes(ps: HashMap<String, bool>) -> HashMap<String, i64> {
        path_set_add(map_keys(ps), 1, HashMap::new())
    }

    /// Default server bounds: 4 MiB messages, 100 streams, no extra handler limit, acceptors 4 (unused),
    /// 10 s TLS handshakes, 15 s idle budget.
    pub fn grpc_default_server_opts() -> GrpcServerOpts {
        make_grpcserveropts(4194304, 4194304, 100, 0, 4, 10000, 15000)
    }

    /// Largest gRPC message the 5-byte framing carries (16 MiB); max-recv and max-send are clamped to it.
    pub fn grpc_max_message() -> i64 {
        16777216
    }

    /// Clamp v into [lo, hi], replacing a non-positive value with dflt first.
    // local
    fn clamp_opt(v: i64, dflt: i64, lo: i64, hi: i64) -> i64 {
        let x = (if (v > 0) { v } else { dflt });
        if (x < lo) {
            lo
        } else if (x > hi) {
            hi
        } else {
            x
        }
    }

    /// Normalize server bounds once at start: message limits within the framing limit, at least one
    /// stream, acceptors within 1..256, and positive handshake and idle budgets.
    // local
    fn gs_norm_opts(o: GrpcServerOpts) -> GrpcServerOpts {
        make_grpcserveropts(
            clamp_opt(grpcserveropts_max_recv(o), 4194304, 1, grpc_max_message()),
            clamp_opt(grpcserveropts_max_send(o), 4194304, 1, grpc_max_message()),
            clamp_opt(grpcserveropts_max_streams(o), 100, 1, 2147483647),
            if (grpcserveropts_max_handler_ms(o) > 0) {
                gc::imin(grpcserveropts_max_handler_ms(o), 1000000000)
            } else {
                0
            },
            clamp_opt(grpcserveropts_acceptors(o), 4, 1, 256),
            clamp_opt(grpcserveropts_handshake_ms(o), 10000, 1, 86400000),
            clamp_opt(grpcserveropts_idle_ms(o), 15000, 1, 86400000)
        )
    }

    /// Consume an h2 TLS state through the one-shot handoff; nil on ALPN mismatch.
    // !caps: (!io !actors !try)
    pub fn grpc_h2_tls_transport(conn: tls::Tlsconnection) -> Option<h2::H2transport> {
        gs::grpc_h2_tls_transport(conn)
    }

    /// Accept one TLS 1.3 connection on listener lfd with ALPN forced to "h2".
    // !caps: (!io !fs-ro !actors !try)
    pub fn grpc_h2_start_tls(lfd: i64, cert_der: String, key: String, opts: HashMap<Symbol, String>) -> Option<GrpcTlsLink> {
        gs::grpc_h2_start_tls(lfd, cert_der, key, opts)
    }

    /// Connect TLS 1.3 to host:port offering only ALPN "h2".
    // !caps: (!io !fs-ro !actors !try)
    pub fn grpc_h2_connect_tls(host: String, port: i64, sni: String, opts: HashMap<Symbol, String>) -> Option<GrpcTlsLink> {
        gs::grpc_h2_connect_tls(host, port, sni, opts)
    }

    /// Ask a TLS link's writer to send a KeyUpdate.
    // !caps: !actors
    pub fn grpc_h2_tls_rekey(ctl: Pid<GrpcTlsCtl>, request_peer: bool) -> bool {
        gs::grpc_h2_tls_rekey(ctl, request_peer)
    }

    /// Decode frames, preserving the stream ID of a zero WINDOW_UPDATE for scoped validation.
    // local
    fn gs_decode_frame(buf: String) -> h2::H2framedecoderes {
        gs::gs_decode_frame_impl(buf)
    }

    /// If a mailbox cannot take the terminal message, kill the coordinator so the manager's monitor closes
    /// the transport exactly once (avoiding double-close on raw TCP fds).
    // local
    // !caps: (!actors !try)
    fn gs_reader_abort(coord: Pid<GsMsg>) -> Symbol {
        sup::exit_actor(coord, sym("kill"));
        sym("coord-unavailable")
    }

    /// Forward EOF or a protocol error, with an out-of-band teardown on mailbox failure.
    // local
    // !caps: (!actors !try)
    fn gs_reader_end(coord: Pid<GsMsg>, code: i64, detail: String) -> Symbol {
        if al_truthy(&(gt::grpc_send(coord, acr_grpc::GsMsg::GsInEnd(code, detail)))) {
            sym("input-ended")
        } else {
            gs_reader_abort(coord)
        }
    }

    /// Deliver one frame at a time, aborting when the coordinator cannot keep up.
    // local
    // !caps: (!io !actors !try)
    fn gs_reader_loop(tr: h2::H2transport, buf: String, coord: Pid<GsMsg>) -> Symbol {
        let __xar_m = gs_decode_frame(buf);
        if false {
            if (!(al_truthy(&(gt::grpc_send(coord, acr_grpc::GsMsg::GsInFrame(frame, net::acr_monotonic_ns())))))) {
                gs_reader_abort(coord)
            } else {
                let __xar_msg = recv_timeout(20000); // recv-match
                match __xar_msg {
                    None => {
                        gs_reader_abort(coord)
                    }
                    Some(__xar_m_2) => {
                        if matches!(__xar_m_2, acr_grpc::GsReadAck::GsReadNext) {
                            gs_reader_loop(tr, rest, coord)
                        } else if ((is_pair(__xar_m_2) && (head(__xar_m_2) == sym("down")) && (is_pair(tail(__xar_m_2)) && (is_pair(tail(tail(__xar_m_2))) && tail(tail(tail(__xar_m_2))).is_none()))) &&
                            (|p| (p == coord))(head(tail(__xar_m_2)))) {
                            let p = head(tail(__xar_m_2));
                            sym("coord-down")
                        } else {
                            None
                        }
                    }
                }
            }
        } else if false {
            gs_reader_end(coord, code, detail)
        } else if false {
            let chunk = gt::tr_read(tr, 65536);
            if (chunk.is_none() || (chunk.len() == 0)) {
                gs_reader_end(coord, 0, "eof")
            } else {
                gs_reader_loop(tr, concat(buf, chunk), coord)
            }
        } else {
            None
        }
    }

    /// Read and verify the 24-byte client connection preface, failing fast on the first mismatching byte.
    // local
    // !caps: (!io !actors !try)
    fn gs_reader_preface(tr: h2::H2transport, buf: String, coord: Pid<GsMsg>) -> Symbol {
        let pre = h2::acr_h2_preface();
        let n = gc::imin(buf.len(), 24);
        if (!((&buf[0..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == (&pre[0..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))) {
            gs_reader_end(coord, 1, "invalid connection preface")
        } else if (buf.len() >= 24) {
            gs_reader_loop(tr, (&buf[24..buf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), coord)
        } else {
            let chunk = gt::tr_read(tr, 65536);
            if (chunk.is_none() || (chunk.len() == 0)) {
                gs_reader_end(coord, 0, "eof")
            } else {
                gs_reader_preface(tr, concat(buf, chunk), coord)
            }
        }
    }

    /// Per-stream initial receive window advertised in our SETTINGS.
    // local
    fn gs_stream_window() -> i64 {
        1048576
    }

    /// Connection receive window after our initial WINDOW_UPDATE.
    // local
    fn gs_conn_window() -> i64 {
        16777216
    }

    /// Queued response bytes above which a streaming handler's emit waits for the peer.
    // local
    fn gs_emit_bound() -> i64 {
        1048576
    }

    /// Append wire bytes to the connection's output buffer.
    // local
    // !caps: !e
    fn gs_push(st: GsConn, wire: String) -> GsConn {
        gsconn_with_wbytes(
            gsconn_with_wbuf(st, cons(wire, gsconn_wbuf(st))),
            al_wrap((gsconn_wbytes(st) + wire.len()))
        )
    }

    /// HPACK-encode pairs (advancing the encoder state in wire order) and queue the header frames.
    // local
    // !caps: !e
    fn gs_emit_headers(st: GsConn, sid: i64, pairs: Vec<(String, String)>, es: bool) -> GsConn {
        let enc = h2::acr_h2_hpack_encode(gsconn_enc(st), pairs, true);
        gs_push(gsconn_with_enc(st, tail(enc)), gc::header_frames(sid, head(enc), 0, gsconn_peer_max_frame(st), es, true, None))
    }

    /// Tell a waiting streaming handler whether its emit succeeded.
    // local
    // !caps: !actors
    fn gs_ack(w: Option<(Pid<GsAck>, i64)>, ok: bool) -> bool {
        if w.is_none() {
            None;
        } else {
            send(head(w), acr_grpc::GsAck::GsAckOk(tail(w), ok));
        }
        true
    }

    /// Reply to a waiting streaming-input pull waiter.
    // local
    // !caps: !actors
    fn gs_ack_pull(w: Option<(Pid<GsAck>, i64)>, item: GrpcRecvItem) -> bool {
        if w.is_none() {
            None;
        } else {
            send(head(w), acr_grpc::GsAck::GsPullRes(tail(w), item));
        }
        true
    }

    /// Forget stream sid: cancel its handler watcher, release buffered request bytes, and wake waiters.
    // local
    // !caps: (!actors !e)
    fn gs_drop(st: GsConn, sid: i64) -> GsConn {
        let ss = gsconn_streams(st);
        if (!ss.contains_key(sid)) {
            st
        } else {
            let s = ss.get(sid);
            let w = gsstream_watcher(s);
            let nbuf = gs::grpc_buf_sub(gsconn_buf_bytes(st), gsstream_recv_bytes(s));
            if w.is_none() {
                None;
            } else {
                send(w, acr_grpc::GsWatchMsg::GsWatchCancel(sid));
            }
            gs_ack(gsstream_waiter(s), None);
            gs_ack_pull(gsinstate_waiter(gsstream_in(s)), gs::grpcrecverr(1, "stream cancelled"));
            gsconn_with_buf_bytes(gsconn_with_streams(st, map_del(ss, sid)), nbuf)
        }
    }

    /// Reset stream sid with err-code and forget it.
    // local
    // !caps: (!actors !e)
    fn gs_reset(st: GsConn, sid: i64, err_code: i64) -> GsConn {
        gs_drop(gs_push(st, h2::acr_h2_frame_rst_stream(sid, err_code)), sid)
    }

    /// Reset stream sid while counting against the rapid-reset / MadeYouReset flood budget (GOAWAY ENHANCE_YOUR_CALM).
    // local
    // !caps: (!io !actors !try !e)
    fn gs_reset_checked(st: GsConn, sid: i64, err_code: i64) -> Option<GsConn> {
        let fl = gc::gs_flood_reset(gsconn_flood(st));
        if fl.is_none() {
            gs_fatal(st, 11, "rapid reset flood")
        } else {
            gs_reset(gsconn_with_flood(st, fl), sid, err_code)
        }
    }

    /// Send an HTTP-level error response (no gRPC status) and end the stream.
    // local
    // !caps: !e
    fn gs_http_error(st: GsConn, sid: i64, status: i64) -> GsConn {
        gs_emit_headers(st, sid, vec![cons(":status", status.to_string()), cons("content-type", "text/plain")], true)
    }

    /// Send a trailers-only gRPC response (HEADERS with :status 200, grpc-status and END_STREAM).
    // local
    // !caps: !e
    fn gs_trailers_only(st: GsConn, sid: i64, status: i64, message: String, md: HashMap<String, String>) -> GsConn {
        gs_emit_headers(st, sid, append(gc::resp_pairs(), gc::status_pairs(status, message, md)), true)
    }

    /// Reject a new stream before its body: answer with a trailers-only status, and when the client is
    /// still sending, reset with NO_ERROR so it stops (the stream is then forgotten).
    // local
    // !caps: (!actors !e)
    fn gs_reject(st: GsConn, sid: i64, es: bool, status: i64, message: String) -> GsConn {
        let st1 = gs_trailers_only(st, sid, status, message, HashMap::new());
        gs_drop((if al_truthy(&(es)) { st1 } else { gs_push(st1, h2::acr_h2_frame_rst_stream(sid, 0)) }), sid)
    }

    /// Reject with an HTTP status (405, 415) in the same way.
    // local
    // !caps: (!actors !e)
    fn gs_reject_http(st: GsConn, sid: i64, es: bool, status: i64) -> GsConn {
        let st1 = gs_http_error(st, sid, status);
        gs_drop((if al_truthy(&(es)) { st1 } else { gs_push(st1, h2::acr_h2_frame_rst_stream(sid, 0)) }), sid)
    }

    /// Store an updated stream record.
    // local
    // !caps: !e
    fn gs_put(st: GsConn, sid: i64, s: GsStream) -> GsConn {
        gsconn_with_streams(st, map_put(gsconn_streams(st), sid, s))
    }

    /// Largest DATA payload sent per frame, whatever SETTINGS_MAX_FRAME_SIZE the peer allows, so one frame
    /// can never overshoot the per-iteration drain cap.
    // local
    fn gs_data_frame_max() -> i64 {
        16384
    }

    /// Send one DATA frame for stream s when windows allow, returning the updated connection and stream.
    // local
    // !caps: !e
    fn gs_send_one(st: GsConn, sid: i64, s: GsStream) -> GsPass {
        let out = gsstream_out(s);
        if out.is_none() {
            make_gspass(st, None)
        } else {
            let head_2 = head(out);
            let off = gsstream_out_off(s);
            let rem = al_wrap((head_2.len() - off));
            let avail = gc::imin(
                gc::imin(gsconn_conn_send_win(st), gsstream_send_win(s)),
                gc::imin(gc::imin(gsconn_peer_max_frame(st), gs_data_frame_max()), rem)
            );
            if (avail <= 0) {
                make_gspass(st, None)
            } else {
                let noff = al_wrap((off + avail));
                let done = (noff >= head_2.len());
                let s1 = gsstream_with_out_bytes(
                    gsstream_with_out_off(
                        gsstream_with_out(
                            gsstream_with_send_win(s, al_wrap((gsstream_send_win(s) - avail))),
                            (if al_truthy(&(done)) { tail(out) } else { out })
                        ),
                        (if al_truthy(&(done)) { 0 } else { noff })
                    ),
                    al_wrap((gsstream_out_bytes(s) - avail))
                );
                let st1 = gs_push(gs_bump(gsconn_with_conn_send_win(st, al_wrap((gsconn_conn_send_win(st) - avail)))), h2::acr_h2_encode_frame(
                    0,
                    0,
                    sid,
                    (&head_2[off..noff] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                ));
                make_gspass(gs_put(st1, sid, s1), true)
            }
        }
    }

    /// After DATA progress: release an emit waiter below the bound, and once all bytes are out send
    /// the pending trailers with END_STREAM (plus RST_STREAM NO_ERROR if client still sending) and drop.
    // local
    // !caps: (!actors !e)
    fn gs_stream_tail(st: GsConn, sid: i64) -> GsConn {
        let ss = gsconn_streams(st);
        if (!ss.contains_key(sid)) {
            st
        } else {
            let s = ss.get(sid);
            let w = gsstream_waiter(s);
            let trl = gsstream_trailers(s);
            if (gsstream_out(s).is_none() && (!trl.is_none())) {
                gs_ack(w, true);
                let st1 = (if w.is_none() { st } else { gs_put(st, sid, gsstream_with_waiter(s, None)) });
                let st2 = gs_emit_headers(st1, sid, trl, true);
                gs_drop(if al_truthy(&(gsstream_remote_closed(s))) {
                    st2
                } else {
                    gs_push(st2, h2::acr_h2_frame_rst_stream(sid, 0))
                }, sid)
            } else if ((!w.is_none()) && (gsstream_out_bytes(s) < gs_emit_bound())) {
                gs_ack(w, true);
                gs_put(st, sid, gsstream_with_waiter(s, None))
            } else {
                st
            }
        }
    }

    /// One round-robin pass sending at most one DATA frame per stream in sids.
    // local
    // !caps: (!actors !e)
    fn gs_drain_pass(st: GsConn, sids: Vec<i64>, progressed: bool) -> GsPass {
        if sids.is_none() {
            make_gspass(st, progressed)
        } else {
            let sid = head(sids);
            let s = al_map_get_or(gsconn_streams(st), sid, None);
            if (s.is_none() ||
                (gsstream_out(s).is_none() && gsstream_trailers(s).is_none() && gsstream_waiter(s).is_none())) {
                gs_drain_pass(st, tail(sids), progressed)
            } else {
                let r = gs_send_one(st, sid, s);
                let st1 = gs_stream_tail(gspass_st(r), sid);
                gs_drain_pass(st1, tail(sids), (if al_truthy(&(progressed)) { progressed } else { gspass_progressed(r) }))
            }
        }
    }

    /// Most response DATA bytes queued by one drain, so the coordinator returns to its loop (deadlines,
    /// resets, window updates) between socket writes to a slow reader.
    // local
    fn gs_drain_cap() -> i64 {
        1048576
    }

    /// Drain passes until nothing progresses or gs-drain-cap bytes left the connection window since win0.
    // local
    // !caps: (!actors !e)
    fn gs_drain_from(st: GsConn, win0: i64) -> GsConn {
        let r = gs_drain_pass(st, map_keys(gsconn_streams(st)), None);
        if (al_truthy(&(gspass_progressed(r))) &&
            (al_wrap((win0 - gsconn_conn_send_win(gspass_st(r)))) < gs_drain_cap())) {
            gs_drain_from(gspass_st(r), win0)
        } else {
            gspass_st(r)
        }
    }

    /// Send queued DATA round-robin until everything is out, the windows block, or the drain cap is hit.
    // local
    // !caps: (!actors !e)
    fn gs_drain(st: GsConn) -> GsConn {
        gs_drain_from(st, gsconn_conn_send_win(st))
    }

    /// True when some stream still has queued DATA the current windows allow sending.
    // local
    // !caps: !e
    fn gs_sendable_p(st: GsConn, ks: Vec<i64>) -> bool {
        if (ks.is_none() || (gsconn_conn_send_win(st) <= 0)) {
            None
        } else if al_truthy(&({
            let s = gsconn_streams(st).get(head(ks));
            ((!gsstream_out(s).is_none()) && (gsstream_send_win(s) > 0))
        })) {
            true
        } else {
            gs_sendable_p(st, tail(ks))
        }
    }

    /// Queue one encoded gRPC message on stream sid, sending the response HEADERS first if needed.
    // local
    // !caps: !e
    fn gs_queue_msg(st: GsConn, sid: i64, s: GsStream, wire: String) -> GsConn {
        let st1 = if al_truthy(&(gsstream_resp_started(s))) {
            st
        } else {
            gs_emit_headers(st, sid, gc::resp_pairs(), None)
        };
        let s1 = gsstream_with_out_bytes(
            gsstream_with_out(gsstream_with_resp_started(s, true), append(gsstream_out(s), vec![wire])),
            al_wrap((gsstream_out_bytes(s) + wire.len()))
        );
        gs_put(st1, sid, s1)
    }

    /// Handle a streamed message from a server-streaming handler.
    // local
    // !caps: (!actors !e)
    fn gs_on_emit(st: GsConn, sid: i64, data: String, reply_to: Pid<GsAck>, token: i64) -> GsConn {
        let ss = gsconn_streams(st);
        let waiter = cons(reply_to, token);
        if ((!ss.contains_key(sid)) ||
            al_truthy(&(gsstream_finished(ss.get(sid)))) ||
            (!gsstream_waiter(ss.get(sid)).is_none())) {
            gs_ack(waiter, None);
            st
        } else if (data.len() > grpcserveropts_max_send(gsconn_opts(st))) {
            gs_ack(waiter, None);
            gs_on_finish(st, sid, 8, "response message exceeds max send message size", "", None, HashMap::new())
        } else {
            let __xar_m = pb::grpc_encode_frame(None, data);
            if false {
                gs_ack(waiter, None);
                gs_on_finish(st, sid, 8, "response message exceeds gRPC framing limit", "", None, HashMap::new())
            } else if false {
                let st1 = gs_queue_msg(st, sid, ss.get(sid), wire);
                let s1 = gsconn_streams(st1).get(sid);
                let st2 = gs_put(st1, sid, gsstream_with_waiter(s1, waiter));
                gs_drain(st2)
            } else {
                None
            }
        }
    }

    /// Handle a handler's final status: the first one wins; unary success sends HEADERS + DATA + trailers,
    /// and any status before response headers becomes a trailers-only response.
    // local
    // !caps: (!actors !e)
    fn gs_on_finish(st: GsConn, sid: i64, status: i64, message: String, payload: String, unary: bool, md: HashMap<String, String>) -> GsConn {
        let ss = gsconn_streams(st);
        if ((!ss.contains_key(sid)) || al_truthy(&(gsstream_finished(ss.get(sid))))) {
            st
        } else {
            let too_big = if al_truthy(&(unary)) {
                ((status == 0) && (payload.len() > grpcserveropts_max_send(gsconn_opts(st))))
            } else {
                None
            };
            let framed = if (al_truthy(&(unary)) && (status == 0) && (!al_truthy(&(too_big)))) {
                {
                    let __xar_m = pb::grpc_encode_frame(None, payload);
                    if false {
                        w
                    } else if false {
                        None
                    } else {
                        None
                    }
                }
            } else {
                ""
            };
            let status1 = (if (al_truthy(&(too_big)) || framed.is_none()) { 8 } else { status });
            let message1 = (if al_truthy(&(too_big)) { "response exceeds max send message size" } else { (if framed.is_none() { "response exceeds gRPC framing limit" } else { message }) });
            let wire = (if framed.is_none() { "" } else { framed });
            let st1 = gs_bump((if (wire.len() > 0) { gs_queue_msg(st, sid, ss.get(sid), wire) } else { st }));
            let s1 = gsconn_streams(st1).get(sid);
            if ((!al_truthy(&(gsstream_resp_started(s1)))) && gsstream_out(s1).is_none()) {
                let st2 = gs_trailers_only(st1, sid, status1, message1, md);
                gs_drop(if al_truthy(&(gsstream_remote_closed(s1))) {
                    st2
                } else {
                    gs_push(st2, h2::acr_h2_frame_rst_stream(sid, 0))
                }, sid)
            } else {
                let in1 = gsstream_in(s1);
                let nbuf = gs::grpc_buf_sub(gsconn_buf_bytes(st1), gsstream_recv_bytes(s1));
                let s2 = gsstream_with_recv_bytes(
                    gsstream_with_in(
                        gsstream_with_finished(gsstream_with_trailers(s1, gc::status_pairs(status1, message1, md)), true),
                        make_gsinstate(gsinstate_active(in1), gs::grpc_input_empty(), gs::mq_empty(), None, None)
                    ),
                    0
                );
                gs_ack_pull(gsinstate_waiter(in1), gs::grpcrecverr(1, "stream closed"));
                gs_drain(gs_put(gsconn_with_buf_bytes(st1, nbuf), sid, s2))
            }
        }
    }

    /// Credit stream receive window based solely on complete unconsumed queued messages (excluding the
    /// in-progress frame in buf so large single messages up to max-recv never deadlock), charging
    /// 64 B per-message overhead and enforcing mq-max-queued-msgs against zero-length message DoS.
    // local
    // !caps: !e
    fn gs_credit_stream_in(st: GsConn, sid: i64) -> GsConn {
        let ss = gsconn_streams(st);
        if (!ss.contains_key(sid)) {
            st
        } else {
            let s = ss.get(sid);
            let in_ = gsstream_in(s);
            let un = gsstream_unacked(s);
            let mq = gsinstate_msgs(in_);
            if ((!al_truthy(&(gsstream_remote_closed(s)))) &&
                (un >= al_wrap(al_div(gs_stream_window(), 4))) &&
                (gs::mq_pressure_bytes(mq) < al_wrap(al_div(gs_stream_window(), 2))) &&
                (gs::msgqueue_count(mq) < gs::mq_max_queued_msgs())) {
                let s1 = gsstream_with_unacked(gsstream_with_recv_win(s, al_wrap((gsstream_recv_win(s) + un))), 0);
                gs_push(gs_put(st, sid, s1), h2::acr_h2_frame_window_update(sid, un))
            } else {
                st
            }
        }
    }

    /// Handle GsPull from a client-streaming or bidi handler: pop buffered message in O(1), return EOF/error, or park.
    // local
    // !caps: (!actors !e)
    fn gs_on_pull(st: GsConn, sid: i64, reply_to: Pid<GsAck>, token: i64) -> GsConn {
        let ss = gsconn_streams(st);
        let w = cons(reply_to, token);
        if ((!ss.contains_key(sid)) || al_truthy(&(gsstream_finished(ss.get(sid))))) {
            gs_ack_pull(w, gs::grpcrecverr(1, "stream closed"));
            st
        } else {
            let s = ss.get(sid);
            let in_ = gsstream_in(s);
            let mq = gsinstate_msgs(in_);
            let err = gsinstate_err(in_);
            if (!al_truthy(&(gs::mq_empty_p(mq)))) {
                let pr = gs::mq_pop(mq);
                let m = head(pr);
                let new_held = gs::grpc_in_buffered(gsinstate_buf(in_), tail(pr));
                let nbuf = al_wrap((gs::grpc_buf_sub(gsconn_buf_bytes(st), gsstream_recv_bytes(s)) + new_held));
                if (!m.is_none()) {
                    gs_ack_pull(w, gs::grpcrecvmsg(m));
                }
                gs_credit_stream_in(gs_put(gsconn_with_buf_bytes(st, nbuf), sid, gsstream_with_recv_bytes(gsstream_with_in(s, gsinstate_with_msgs(in_, tail(pr))), new_held)), sid)
            } else if (!err.is_none()) {
                gs_ack_pull(w, gs::grpcrecverr(head(err), tail(err)));
                st
            } else if al_truthy(&(gsstream_remote_closed(s))) {
                gs_ack_pull(w, gs::grpcrecveof());
                st
            } else {
                if (!gsinstate_waiter(in_).is_none()) {
                    gs_ack_pull(gsinstate_waiter(in_), gs::grpcrecverr(1, "superseded recv"));
                }
                gs_put(st, sid, gsstream_with_in(s, gsinstate_with_waiter(in_, w)))
            }
        }
    }

    /// Retract a timed-out pull waiter on stream sid without closing the stream.
    // local
    // !caps: !e
    fn gs_cancel_pull(st: GsConn, sid: i64, token: i64) -> GsConn {
        let s = al_map_get_or(gsconn_streams(st), sid, None);
        if s.is_none() {
            st
        } else {
            let in_ = gsstream_in(s);
            let w = gsinstate_waiter(in_);
            if ((!w.is_none()) && (tail(w) == token)) {
                gs_put(st, sid, gsstream_with_in(s, gsinstate_with_waiter(in_, None)))
            } else {
                st
            }
        }
    }

    /// Run a unary handler in its actor and report its final status and payload.
    // local
    // !caps: (!io !actors !e)
    fn gs_run_unary(coord: Pid<GsMsg>, sid: i64, f: impl Fn(String, HashMap<String, String>) -> GrpcReply, req: String, md: HashMap<String, String>) -> bool {
        let r = f(req, md);
        send(
            coord,
            acr_grpc::GsMsg::GsFinish(
                sid,
                grpcreply_status(r),
                grpcreply_message(r),
                grpcreply_payload(r),
                true,
                grpcreply_trailers(r)
            )
        );
        true
    }

    /// Run a server-streaming handler in its actor with a synchronous emit, then report its final status.
    // local
    // !caps: (!io !actors !e)
    fn gs_run_stream(coord: Pid<GsMsg>, sid: i64, f: impl Fn(String, HashMap<String, String>, GrpcEmitter) -> GrpcStatus, req: String, md: HashMap<String, String>) -> bool {
        let me: Pid<GsAck> = self_();
        let r = f(req, md, make_grpcemitter(coord, sid, me));
        send(
            coord,
            acr_grpc::GsMsg::GsFinish(
                sid,
                grpcstatus_status(r),
                grpcstatus_message(r),
                "",
                None,
                grpcstatus_trailers(r)
            )
        );
        true
    }

    /// Run a typed unary handler for stream sid, for a GsDispatchOf thunk: !e publishes the handler's
    /// capabilities, so a typed server dispatches its methods with no dynamic call at all.
    // !caps: (!io !actors !e)
    pub fn grpc_dispatch_unary(coord: Pid<GsMsg>, sid: i64, f: impl Fn(String, HashMap<String, String>) -> GrpcReply, req: String, md: HashMap<String, String>) -> bool {
        gs_run_unary(coord, sid, f, req, md)
    }

    /// Run a typed server-streaming handler for stream sid, for a GsDispatchOf thunk.
    // !caps: (!io !actors !e)
    pub fn grpc_dispatch_stream(coord: Pid<GsMsg>, sid: i64, f: impl Fn(String, HashMap<String, String>, GrpcEmitter) -> GrpcStatus, req: String, md: HashMap<String, String>) -> bool {
        gs_run_stream(coord, sid, f, req, md)
    }

    /// Discard acknowledgements from earlier emits without extending the current wait.
    // local
    // !caps: (!io !actors)
    fn gs_await_emit(coord: Pid<GsMsg>, sid: i64, token: i64, until: i64) -> bool {
        let left = gc::ms_until(until, net::acr_monotonic_ns());
        if (left == 0) {
            send(coord, acr_grpc::GsMsg::GsEmitCancel(sid, token));
            None
        } else {
            let __xar_msg = recv_timeout(left); // recv-match
            match __xar_msg {
                None => {
                    send(coord, acr_grpc::GsMsg::GsEmitCancel(sid, token));
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_grpc::GsAck::GsAckOk(tok, ok) if (tok == token) => {
                            ok
                        }
                        acr_grpc::GsAck::GsAckOk(_, _) => {
                            gs_await_emit(coord, sid, token, until)
                        }
                    }
                }
            }
        }
    }

    /// Wait for this emit only. Timeout retracts its waiter by terminating the stream if still pending.
    // !caps: (!io !actors)
    pub fn grpc_emit(em: GrpcEmitter, msg: String) -> bool {
        let coord = grpcemitter_coord(em);
        let sid = grpcemitter_sid(em);
        let token = net::acr_monotonic_ns();
        send(coord, acr_grpc::GsMsg::GsEmit(sid, msg, grpcemitter_me(em), token));
        gs_await_emit(coord, sid, token, al_wrap((token + 60000000000)))
    }

    /// Send one framed response message from a bidirectional streaming handler; nil on client-stream or failure.
    // !caps: (!io !actors)
    pub fn grpc_stream_send(strm: GrpcStream, msg: String) -> bool {
        if (!al_truthy(&(grpcstream_can_send(strm)))) {
            None
        } else {
            let me: Pid<GsAck> = self_();
            let coord = grpcstream_coord(strm);
            let sid = grpcstream_sid(strm);
            let token = net::acr_monotonic_ns();
            send(coord, acr_grpc::GsMsg::GsEmit(sid, msg, me, token));
            gs_await_emit(coord, sid, token, al_wrap((token + 60000000000)))
        }
    }

    /// Discard stale pull replies and wait up to until for token's GrpcRecvItem.
    // local
    // !caps: (!io !actors)
    fn gs_await_pull(coord: Pid<GsMsg>, sid: i64, token: i64, until: i64) -> GrpcRecvItem {
        let left = gc::ms_until(until, net::acr_monotonic_ns());
        if (left == 0) {
            send(coord, acr_grpc::GsMsg::GsPullCancel(sid, token));
            gs::grpcrecverr(4, "recv timeout")
        } else {
            let __xar_msg = recv_timeout(left); // recv-match
            match __xar_msg {
                None => {
                    send(coord, acr_grpc::GsMsg::GsPullCancel(sid, token));
                    gs::grpcrecverr(4, "recv timeout")
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_grpc::GsAck::GsPullRes(tok, item) if (tok == token) => {
                            item
                        }
                        acr_grpc::GsAck::GsPullRes(_, _) => {
                            gs_await_pull(coord, sid, token, until)
                        }
                    }
                }
            }
        }
    }

    /// Receive the next client message (or EOF/error) on a client-stream or bidi handler within timeout-ms.
    // !caps: (!io !actors)
    pub fn grpc_stream_recv_timeout(strm: GrpcStream, timeout_ms: i64) -> GrpcRecvItem {
        let me: Pid<GsAck> = self_();
        let coord = grpcstream_coord(strm);
        let sid = grpcstream_sid(strm);
        let token = net::acr_monotonic_ns();
        let ms = (if (timeout_ms > 0) { gc::imin(timeout_ms, 86400000) } else { 60000 });
        send(coord, acr_grpc::GsMsg::GsPull(sid, me, token));
        gs_await_pull(coord, sid, token, al_wrap((token + al_wrap((ms * 1000000)))))
    }

    /// Receive the next client message (or EOF/error) on a client-stream or bidi handler.
    // !caps: (!io !actors)
    pub fn grpc_stream_recv(strm: GrpcStream) -> GrpcRecvItem {
        grpc_stream_recv_timeout(strm, 60000)
    }

    /// Run pre-call interceptors in order, threading modified metadata or short-circuiting on denial.
    // local
    // !caps: !e
    fn gs_run_pre(ics: Vec<GrpcInterceptorM>, info: GrpcCallInfo) -> GrpcInterceptRes {
        if ics.is_none() {
            acr_grpc::GrpcInterceptRes::GrpcInterceptAllow(grpccallinfo_metadata(info))
        } else {
            match grpcinterceptorm_f(head(ics))(info) {
                acr_grpc::GrpcInterceptRes::GrpcInterceptAllow(md1) => {
                    gs_run_pre(tail(ics), grpccallinfo_with_metadata(info, md1))
                }
                acr_grpc::GrpcInterceptRes::GrpcInterceptDeny(code, msg, trl) => {
                    acr_grpc::GrpcInterceptRes::GrpcInterceptDeny(code, msg, trl)
                }
            }
        }
    }

    /// Run post-call interceptors in order, threading response trailers.
    // local
    // !caps: !e
    fn gs_run_post(pics: Vec<GrpcPostInterceptorM>, info: GrpcCallInfo, status: i64, msg: String, trl: HashMap<String, String>) -> HashMap<String, String> {
        if pics.is_none() {
            trl
        } else {
            gs_run_post(tail(pics), info, status, msg, grpcpostinterceptorm_f(head(pics))(info, status, msg, trl))
        }
    }

    /// Identify the RPC kind registered for path in routes.
    // local
    // !caps: !e
    fn gs_route_kind(routes: GrpcRoutesOf, path: String) -> Symbol {
        if grpcroutesof_unary(routes).contains_key(path) {
            sym("unary")
        } else if grpcroutesof_stream(routes).contains_key(path) {
            sym("server-stream")
        } else if grpcroutesof_client_stream(routes).contains_key(path) {
            sym("client-stream")
        } else {
            sym("bidi")
        }
    }

    /// Run post-call interceptors and send GsFinish to the connection coordinator.
    // local
    // !caps: (!actors !e)
    fn gs_finish_send(coord: Pid<GsMsg>, sid: i64, pics: Vec<GrpcPostInterceptorM>, info: GrpcCallInfo, status: i64, msg: String, payload: String, unary: bool, trl: HashMap<String, String>) -> bool {
        let trl1 = gs_run_post(pics, info, status, msg, trl);
        send(coord, acr_grpc::GsMsg::GsFinish(sid, status, msg, payload, unary, trl1));
        true
    }

    /// Run the method registered at path (unary, server-stream, client-stream, or bidi) wrapped by any
    /// configured pre/post interceptors.
    // local
    // !caps: (!io !actors !e)
    fn gs_run_handler(coord: Pid<GsMsg>, sid: i64, routes: GrpcRoutesOf, path: String, req: String, md: HashMap<String, String>, deadline: i64) -> bool {
        let kind = gs_route_kind(routes, path);
        let info0 = make_grpccallinfo(path, md, deadline, kind);
        let pics = grpcroutesof_post_interceptors(routes);
        match gs_run_pre(grpcroutesof_interceptors(routes), info0) {
            acr_grpc::GrpcInterceptRes::GrpcInterceptDeny(code, msg, trl) => {
                gs_finish_send(coord, sid, pics, info0, code, msg, "", None, trl)
            }
            acr_grpc::GrpcInterceptRes::GrpcInterceptAllow(md1) => {
                let info1 = grpccallinfo_with_metadata(info0, md1);
                if al_eq(kind, sym("unary")) {
                    let r = grpcunarym_f(grpcroutesof_unary(routes).get(path))(req, md1);
                    gs_finish_send(coord, sid, pics, info1, grpcreply_status(r), grpcreply_message(r), grpcreply_payload(r), true, grpcreply_trailers(r))
                } else if al_eq(kind, sym("server-stream")) {
                    let me: Pid<GsAck> = self_();
                    let r = grpcstreamm_f(grpcroutesof_stream(routes).get(path))(req, md1, make_grpcemitter(coord, sid, me));
                    gs_finish_send(coord, sid, pics, info1, grpcstatus_status(r), grpcstatus_message(r), "", None, grpcstatus_trailers(r))
                } else if al_eq(kind, sym("client-stream")) {
                    let r = grpcclientstreamm_f(grpcroutesof_client_stream(routes).get(path))(md1, make_grpcstream(coord, sid, None));
                    gs_finish_send(coord, sid, pics, info1, grpcreply_status(r), grpcreply_message(r), grpcreply_payload(r), true, grpcreply_trailers(r))
                } else {
                    let r = grpcbidim_f(grpcroutesof_bidi(routes).get(path))(md1, make_grpcstream(coord, sid, true));
                    gs_finish_send(coord, sid, pics, info1, grpcstatus_status(r), grpcstatus_message(r), "", None, grpcstatus_trailers(r))
                }
            }
        }
    }

    /// Placeholder thunk stored by a route-table dispatch source; it is never called.
    // local
    // !caps: !e
    fn gs_no_dispatch(coord: Pid<GsMsg>, sid: i64, path: String, req: String, md: HashMap<String, String>) -> bool {
        None
    }

    /// Kill the handler and exit only once it is really gone (a handler in dirty I/O dies late), so the
    /// watcher's exit, which frees the coordinator's in-flight slot, never precedes the handler's.
    // local
    // !caps: (!actors !try)
    fn gs_kill_handler(hp: Pid<GsAck>) -> Symbol {
        sup::exit_actor(hp, sym("kill"));
        let __xar_msg = recv(); // recv-match
        if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|p| (p == hp))(head(tail(__xar_msg)))) {
            let p = head(tail(__xar_msg));
            sym("cancelled")
        } else {
            None
        }
    }

    /// Run post-call interceptors on handler crash safely inside xa-try, returning updated trailers.
    // local
    // !caps: (!e !try)
    fn gs_crash_trailers(dispatch: GsDisp, info: GrpcCallInfo) -> HashMap<String, String> {
        if (!al_truthy(&(gsdisp_use_routes(dispatch)))) {
            HashMap::new()
        } else {
            let pics = grpcroutesof_post_interceptors(gsdisp_routes(dispatch));
            let r = if pics.is_none() {
                None
            } else {
                xa_try(
                    (|| -> HashMap<String, String> {
                        gs_run_post(pics, info, 2, "handler crashed", HashMap::new())
                    })
                )
            };
            if (vecp(r) && al_eq(al_at(r, 0), sym("ok"))) {
                al_at(r, 1)
            } else {
                HashMap::new()
            }
        }
    }

    /// Supervise the fresh handler of stream sid: kill it when the stream is cancelled or the coordinator exits.
    /// Once it is gone, report the watcher idle after a normal exit (its final status was sent first), or run
    /// post-interceptors and report any other exit as a crash.
    // local
    // !caps: (!io !actors !e !try)
    fn gs_watch(coord: Pid<GsMsg>, dispatch: GsDisp, sid: i64, hp: Pid<GsAck>, info: GrpcCallInfo) -> Symbol {
        let __xar_msg = recv(); // recv-match
        if (matches!(__xar_msg, acr_grpc::GsWatchMsg::GsWatchCancel(..)) &&
            (|c| ((c == sid) || (c == 0)))(__xar_msg.sid)) {
            let c = __xar_msg.sid;
            gs_kill_handler(hp)
        } else if matches!(__xar_msg, acr_grpc::GsWatchMsg::GsWatchCancel(..)) {
            gs_watch(coord, dispatch, sid, hp, info)
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|p| (p == coord))(head(tail(__xar_msg)))) {
            let p = head(tail(__xar_msg));
            gs_kill_handler(hp)
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|p, reason| (p == hp))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))))) {
            let p = head(tail(__xar_msg));
            let reason = head(tail(tail(__xar_msg)));
            if (!(al_eq(reason, sym("normal")))) {
                {
                    let trl = gs_crash_trailers(dispatch, info);
                    if al_truthy(&(gt::grpc_send(coord, acr_grpc::GsMsg::GsFinish(sid, 2, "handler crashed", "", None, trl)))) {
                        None;
                    } else {
                        sup::exit_actor(coord, sym("kill"));
                    }
                }
                sym("crashed")
            } else if al_truthy(&(gt::grpc_send(coord, acr_grpc::GsMsg::GsWatchIdle(self_())))) {
                gs_watch_idle(coord, dispatch)
            } else {
                sup::exit_actor(coord, sym("kill"));
                sym("crashed")
            }
        } else {
            None
        }
    }

    /// An idle pooled watcher: run the next stream in a fresh handler actor (so no mailbox, link or monitor of one
    /// call reaches the next), or exit when stopped or when the coordinator exits.
    // local
    // !caps: (!io !actors !e !try)
    fn gs_watch_idle(coord: Pid<GsMsg>, dispatch: GsDisp) -> Symbol {
        let __xar_msg = recv(); // recv-match
        if matches!(__xar_msg, acr_grpc::GsWatchMsg::GsWatchRun(..)) {
            let sid = __xar_msg.sid;
            let path = __xar_msg.path;
            let req = __xar_msg.req;
            let md = __xar_msg.md;
            let deadline = __xar_msg.deadline;
            let kind = if al_truthy(&(gsdisp_use_routes(dispatch))) {
                gs_route_kind(gsdisp_routes(dispatch), path)
            } else {
                sym("unary")
            };
            let info = make_grpccallinfo(path, md, deadline, kind);
            let hp = gs_spawn_handler(coord, dispatch, sid, path, req, md, deadline);
            monitor(hp);
            gs_watch(coord, dispatch, sid, hp, info)
        } else if (matches!(__xar_msg, acr_grpc::GsWatchMsg::GsWatchCancel(..)) && (|c| (c == 0))(__xar_msg.sid)) {
            let c = __xar_msg.sid;
            sym("stopped")
        } else if matches!(__xar_msg, acr_grpc::GsWatchMsg::GsWatchCancel(..)) {
            gs_watch_idle(coord, dispatch)
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|p| (p == coord))(head(tail(__xar_msg)))) {
            let p = head(tail(__xar_msg));
            sym("coordinator-down")
        } else {
            None
        }
    }

    /// Spawn a dispatch thunk as the entry of a fresh handler actor with plain arguments: a top-level function is
    /// spawned without copying any closure (a capturing lambda still has its captures copied).
    // local
    // !caps: (!io !actors !e)
    fn gs_spawn_thunk(thunk: GsDispatchOf, coord: Pid<GsMsg>, sid: i64, path: String, req: String, md: HashMap<String, String>) -> Pid<GsAck> {
        spawn(thunk, vec![coord, sid, path, req, md])
    }

    /// Spawn the fresh handler actor of one stream: the server's dispatch thunk itself, or a closure over its route
    /// table (spawning a closure copies what it captures). Watchers run no user code.
    // local
    // !caps: (!io !actors !e !try)
    fn gs_spawn_handler(coord: Pid<GsMsg>, disp: GsDisp, sid: i64, path: String, req: String, md: HashMap<String, String>, deadline: i64) -> Pid<GsAck> {
        if al_truthy(&(gsdisp_use_routes(disp))) {
            let routes = gsdisp_routes(disp);
            spawn(
                (|| {
                    gs_run_handler(coord, sid, routes, path, req, md, deadline)
                }),
                None
            )
        } else {
            gs_spawn_thunk(gsdisp_thunk(disp), coord, sid, path, req, md)
        }
    }

    /// Spawn a pooled watcher. Watchers outlive their streams (only their handlers are per call), so a busy
    /// connection spawns one actor per RPC rather than two.
    // local
    // !caps: (!io !actors !e !try)
    fn gs_spawn_watcher(coord: Pid<GsMsg>, dispatch: GsDisp) -> Pid<GsWatchMsg> {
        spawn(
            (|| {
                monitor(coord);
                gs_watch_idle(coord, dispatch)
            }),
            None
        )
    }

    /// Idle watchers a connection keeps for reuse (never more than max-streams); a watcher reporting idle past this
    /// bound is stopped.
    // local
    fn gs_pool_cap() -> i64 {
        64
    }

    /// Live watchers that are not idle: running a handler, finishing one, or being cancelled.
    // local
    // !caps: !e
    fn gs_busy_handlers(st: GsConn) -> i64 {
        al_wrap((gsconn_watchers(st).len() - gsconn_idle(st).len()))
    }

    /// Run stream sid through an idle watcher, or a new monitored one, and record it on the stream.
    // local
    // !caps: (!io !actors !e !try)
    fn gs_start_handler(st: GsConn, sid: i64, s0: GsStream, req: String, md: HashMap<String, String>) -> GsConn {
        let idle = gsconn_idle(st);
        let w: Pid<GsWatchMsg> = if idle.is_none() {
            gs_spawn_watcher(self_(), gsconn_routes_dispatch(st))
        } else {
            head(idle)
        };
        if idle.is_none() {
            monitor(w);
        }
        send(w, acr_grpc::GsWatchMsg::GsWatchRun(sid, gsstream_path(s0), req, md, gsstream_deadline(s0)));
        gs_put(gs_bump(gsconn_with_watchers(
            gsconn_with_idle(st, (if idle.is_none() { idle } else { tail(idle) })),
            map_put(gsconn_watchers(st), w, sid)
        )), sid, gsstream_with_watcher(s0, w))
    }

    /// Unlink watcher w from stream sid, if the stream still names it, so completing or dropping the stream no
    /// longer cancels a watcher whose handler already finished.
    // local
    // !caps: !e
    fn gs_detach(st: GsConn, sid: i64, w: Pid<GsWatchMsg>) -> GsConn {
        let s = al_map_get_or(gsconn_streams(st), sid, None);
        if (s.is_none() || (!(gsstream_watcher(s) == w))) {
            st
        } else {
            gs_put(st, sid, gsstream_with_watcher(s, None))
        }
    }

    /// A handler reported stream sid's final status: unlink the stream's watcher first (it reports idle once the
    /// handler is gone).
    // local
    // !caps: !e
    fn gs_finished_by(st: GsConn, sid: i64) -> GsConn {
        let s = al_map_get_or(gsconn_streams(st), sid, None);
        let w = (if s.is_none() { None } else { gsstream_watcher(s) });
        if (w.is_none() || (!(al_map_get_or(gsconn_watchers(st), w, 0) == sid))) {
            st
        } else {
            gs_detach(gsconn_with_watchers(st, map_put(gsconn_watchers(st), w, 0)), sid, w)
        }
    }

    /// A watcher's handler exited normally: fail its stream if no final status arrived first (a handler that ended
    /// itself early), then pool the watcher, or stop it past the pool bound.
    // local
    // !caps: (!actors !e)
    fn gs_watcher_idle(st: GsConn, w: Pid<GsWatchMsg>) -> GsConn {
        let sid = al_map_get_or(gsconn_watchers(st), w, -1);
        if (sid < 0) {
            st
        } else {
            let s = al_map_get_or(gsconn_streams(st), sid, None);
            let st0 = gsconn_with_watchers(st, map_put(gsconn_watchers(st), w, 0));
            let st1 = if (s.is_none() || (!(gsstream_watcher(s) == w))) {
                st0
            } else {
                gs_on_finish(gs_detach(st0, sid, w), sid, 2, "handler exited without a status", "", None, HashMap::new())
            };
            if (gsconn_idle(st1).len() >= gc::imin(gs_pool_cap(), grpcserveropts_max_streams(gsconn_opts(st1)))) {
                send(w, acr_grpc::GsWatchMsg::GsWatchCancel(0));
                st1
            } else {
                gsconn_with_idle(st1, cons(w, gsconn_idle(st1)))
            }
        }
    }

    /// Handler metadata: request headers with "-bin" values decoded, client-sent grpc-peer-cert-bin
    /// removed, and the verified mTLS client certificate (DER) added under grpc-peer-cert-bin.
    // local
    // !caps: !e
    fn gs_handler_md(st: GsConn, hdrs: HashMap<String, String>) -> HashMap<String, String> {
        let md = gc::md_decode(map_del(map_del(hdrs, "grpc-peer-cert-bin"), "grpc-peer-cert"));
        if (gsconn_peer_cert(st).len() == 0) {
            md
        } else {
            map_put(md, "grpc-peer-cert-bin", gsconn_peer_cert(st))
        }
    }

    /// Calculate one RPC deadline from the first HEADERS, including the configured server cap.
    /// Clamps effective duration to 1_000_000_000 ms (~11.5 days) so ns conversion never wraps i64.
    // local
    // !caps: !e
    fn gs_deadline(st: GsConn, hdrs: HashMap<String, String>, at_ns: i64) -> i64 {
        let cap = grpcserveropts_max_handler_ms(gsconn_opts(st));
        let tmo = if hdrs.contains_key("grpc-timeout") {
            grpc_parse_timeout(hdrs.get("grpc-timeout"))
        } else {
            -1
        };
        let eff0 = (if (tmo < 0) { (if (cap > 0) { cap } else { -1 }) } else { (if (cap > 0) { gc::imin(cap, tmo) } else { tmo }) });
        let eff = (if (eff0 > 1000000000) { 1000000000 } else { eff0 });
        if (eff < 0) {
            0
        } else {
            al_wrap((at_ns + al_wrap((eff * 1000000))))
        }
    }

    /// Detect expiration without treating the zero sentinel as an elapsed deadline.
    // local
    fn gs_expired_p(s: GsStream, now: i64) -> bool {
        ((gsstream_deadline(s) > 0) && (gsstream_deadline(s) <= now))
    }

    /// Drop unsent DATA at expiration. Reset if sending trailers would leave a partial gRPC message.
    // local
    // !caps: (!actors !e)
    fn gs_expire(st: GsConn, sid: i64, s: GsStream) -> GsConn {
        if (!al_truthy(&(gsstream_resp_started(s)))) {
            gs_reject(st, sid, gsstream_remote_closed(s), 4, "deadline exceeded")
        } else if (gsstream_out_off(s) > 0) {
            gs_reset(st, sid, 8)
        } else {
            gs_drop(gs_emit_headers(st, sid, gc::status_pairs(4, "deadline exceeded", HashMap::new()), true), sid)
        }
    }

    /// Validate a complete request body (exactly one uncompressed message within max-recv, else INTERNAL or
    /// RESOURCE_EXHAUSTED), then start the handler actor unless max-streams handlers are already live.
    // local
    // !caps: (!io !actors !e !try)
    fn gs_dispatch_body(st: GsConn, sid: i64, s0: GsStream, body: String) -> GsConn {
        let __xar_m = pb::grpc_decode_stream(body);
        if false {
            gs_drop(gs_trailers_only(st, sid, 13, concat("malformed grpc request frame: ", e), HashMap::new()), sid)
        } else if false {
            if (!(frames.len() == 1)) {
                gs_drop(gs_trailers_only(st, sid, 13, concat("unary request must carry exactly one message, got ", frames.len().to_string()), HashMap::new()), sid)
            } else if al_truthy(&(pb::grpcframe_compressed(head(frames)))) {
                gs_drop(gs_trailers_only(st, sid, 13, "compressed message without grpc-encoding", HashMap::new()), sid)
            } else if (pb::grpcframe_payload(head(frames)).len() > grpcserveropts_max_recv(gsconn_opts(st))) {
                gs_drop(gs_trailers_only(st, sid, 8, "request exceeds max receive message size", HashMap::new()), sid)
            } else if (gs_busy_handlers(st) >= grpcserveropts_max_streams(gsconn_opts(st))) {
                gs_drop(gs_trailers_only(st, sid, 14, "too many in-flight handlers", HashMap::new()), sid)
            } else {
                let md = gs_handler_md(st, gsstream_headers(s0));
                if al_truthy(&(gs_expired_p(s0, net::acr_monotonic_ns()))) {
                    gs_expire(st, sid, s0)
                } else {
                    gs_start_handler(st, sid, s0, pb::grpcframe_payload(head(frames)), md)
                }
            }
        } else {
            None
        }
    }

    /// Dispatch a stream whose request is complete; releases buffered request bytes before running the
    /// handler. Only a started handler counts as idle-budget progress.
    // local
    // !caps: (!io !actors !e !try)
    fn gs_dispatch(st: GsConn, sid: i64, s: GsStream) -> GsConn {
        let nbuf = gs::grpc_buf_sub(gsconn_buf_bytes(st), gsstream_recv_bytes(s));
        let s0 = gsstream_with_recv_bytes(gsstream_with_chunks(s, None), 0);
        let st0 = gs_put(gsconn_with_buf_bytes(st, nbuf), sid, s0);
        if al_truthy(&(gs_expired_p(s0, net::acr_monotonic_ns()))) {
            gs_expire(st0, sid, s0)
        } else {
            gs_dispatch_body(st0, sid, s0, bytes_concat(reverse(gsstream_chunks(s))))
        }
    }

    /// Open a validated new stream: answer HTTP and gRPC protocol errors at once, otherwise record it
    /// (dispatching immediately when the HEADERS already ended the stream).
    // local
    // !caps: (!io !actors !e !try)
    fn gs_open_stream(st: GsConn, sid: i64, pairs: Vec<(String, String)>, es: bool, at_ns: i64) -> Option<GsConn> {
        let r = gc::gs_req_hdrs(pairs);
        let ps = gc::gsreqhdrs_pseudo(r);
        let hs = gc::gsreqhdrs_headers(r);
        let path = al_map_get_or(ps, ":path", "");
        let tmo_s = al_map_get_or(hs, "grpc-timeout", "");
        let enc = al_map_get_or(hs, "grpc-encoding", "identity");
        let clen = gc::gs_hdr_clen(hs);
        if (!(gc::gsreqhdrs_err(r) == "")) {
            gs_reset_checked(st, sid, 1)
        } else if (al_truthy(&(es)) && (clen > 0)) {
            gs_reset_checked(st, sid, 1)
        } else if (!(ps.get(":method") == "POST")) {
            gs_reject_http(st, sid, es, 405)
        } else if (!(al_truthy(&(gc::grpc_content_type_p(al_map_get_or(hs, "content-type", "")))))) {
            gs_reject_http(st, sid, es, 415)
        } else if (!(al_map_get_or(hs, "te", "") == "trailers")) {
            gs_reject(st, sid, es, 13, "te: trailers required")
        } else if (!(enc == "identity")) {
            gs_reject(st, sid, es, 12, concat("unsupported grpc-encoding ", enc))
        } else if (hs.contains_key("grpc-timeout") && (grpc_parse_timeout(tmo_s) < 0)) {
            gs_reject(st, sid, es, 13, "malformed grpc-timeout")
        } else if (!gsconn_routes_paths(st).contains_key(path)) {
            gs_reject(st, sid, es, 12, concat("unknown method ", path))
        } else {
            let stream_in = (gsconn_routes_paths(st).get(path) == 2);
            let s = make_gsstream(
                path,
                hs,
                None,
                0,
                gs_stream_window(),
                0,
                es,
                None,
                gsconn_peer_init_win(st),
                None,
                None,
                0,
                0,
                None,
                None,
                None,
                gs_deadline(st, hs, at_ns),
                at_ns,
                clen,
                0,
                make_gsinstate(stream_in, gs::grpc_input_empty(), gs::mq_empty(), None, None)
            );
            let st1 = gs_put(st, sid, s);
            if ((!al_truthy(&(stream_in))) && (clen > al_wrap((grpcserveropts_max_recv(gsconn_opts(st)) + 5)))) {
                gs_reject(st1, sid, es, 8, "request exceeds max receive message size")
            } else if al_truthy(&(gs_expired_p(s, net::acr_monotonic_ns()))) {
                gs_expire(st1, sid, s)
            } else if al_truthy(&(stream_in)) {
                if (gs_busy_handlers(st1) >= grpcserveropts_max_streams(gsconn_opts(st1))) {
                    gs_reject(st1, sid, es, 14, "too many in-flight handlers")
                } else {
                    gs_start_handler(st1, sid, s, "", gs_handler_md(st1, hs))
                }
            } else if al_truthy(&(es)) {
                gs_dispatch(st1, sid, s)
            } else {
                st1
            }
        }
    }

    /// Decode before admitting the stream, since all header blocks share a dynamic table.
    // local
    // !caps: (!io !actors !e !try)
    fn gs_finish_headers(st: GsConn, sid: i64, block: String, es: bool, at_ns: i64) -> Option<GsConn> {
        let __xar_m = gc::gs_hpack_decode(gsconn_dec(st), block, 0, 0, 0, 0, None);
        if false {
            gs_fatal(st, 9, detail)
        } else if false {
            let st1 = gsconn_with_dec(st, dec1);
            let ss = gsconn_streams(st1);
            if ss.contains_key(sid) {
                let s = ss.get(sid);
                if al_truthy(&(gsstream_remote_closed(s))) {
                    gs_reset_checked(st1, sid, 5)
                } else if (!al_truthy(&(es))) {
                    gs_reset_checked(st1, sid, 1)
                } else if (!(gc::gsreqhdrs_err(
                    gc::gs_parse_hdrs(
                        pairs,
                        true,
                        None,
                        gc::make_gsreqhdrs("", HashMap::new(), HashMap::new()),
                        HashMap::new()
                    )
                ) == "")) {
                    gs_reset_checked(st1, sid, 1)
                } else if ((gsstream_clen(s) >= 0) && (!(gsstream_data_bytes(s) == gsstream_clen(s)))) {
                    gs_reset_checked(st1, sid, 1)
                } else if al_truthy(&(gsstream_finished(s))) {
                    gs_put(st1, sid, gsstream_with_remote_closed(s, true))
                } else if al_truthy(&(gsinstate_active(gsstream_in(s)))) {
                    gs_on_data_stream(st1, sid, s, "", 0, true, at_ns)
                } else {
                    let s1 = gsstream_with_remote_closed(s, true);
                    gs_dispatch(gs_put(st1, sid, s1), sid, s1)
                }
            } else if ((sid & 1) == 0) {
                gs_fatal(st1, 1, "even stream id from client")
            } else if (sid <= gsconn_last_sid(st1)) {
                gs_fatal(st1, 1, "HEADERS on closed or non-increasing stream ID")
            } else {
                let st2 = gsconn_with_flood(gsconn_with_last_sid(st1, sid), gc::gs_flood_open(gsconn_flood(st1)));
                if al_truthy(&(gsconn_goaway_in(st2))) {
                    gs_reset_checked(st2, sid, 7)
                } else if ((gsconn_streams(st2).len() >= grpcserveropts_max_streams(gsconn_opts(st2))) ||
                    (gs_busy_handlers(st2) >= grpcserveropts_max_streams(gsconn_opts(st2)))) {
                    gs_reset_checked(st2, sid, 7)
                } else {
                    gs_open_stream(st2, sid, pairs, es, at_ns)
                }
            }
        } else {
            None
        }
    }

    /// Handle HEADERS: start a CONTINUATION sequence or finish the block now.
    // local
    // !caps: (!io !actors !e !try)
    fn gs_on_headers(st: GsConn, frame: h2::H2frame, at_ns: i64) -> Option<GsConn> {
        let flags = h2::h2frame_flags(frame);
        let sid = h2::h2frame_stream_id(frame);
        let es = (!((flags & 1) == 0));
        let block = gc::strip_headers(flags, h2::h2frame_payload(frame));
        if ((flags & 4) == 0) {
            gsconn_with_cont_at(
                gsconn_with_cont_es(gsconn_with_cont_chunks(gsconn_with_cont_sid(st, sid), vec![block]), es),
                at_ns
            )
        } else {
            gs_finish_headers(st, sid, block, es, at_ns)
        }
    }

    /// Handle a frame while a header block is open: only CONTINUATION on the same stream is legal, and
    /// blocks over 64 frames or 256 KiB are refused (ENHANCE_YOUR_CALM).
    // local
    // !caps: (!io !actors !e !try)
    fn gs_on_continuation(st: GsConn, frame: h2::H2frame) -> Option<GsConn> {
        let sid = gsconn_cont_sid(st);
        if ((!(h2::h2frame_ftype(frame) == 9)) || (!(h2::h2frame_stream_id(frame) == sid))) {
            gs_fatal(st, 1, "expected CONTINUATION")
        } else {
            let chunks = cons(h2::h2frame_payload(frame), gsconn_cont_chunks(st));
            if ((chunks.len() > 64) || (gc::chunks_len(chunks, 0) > 262144)) {
                gs_fatal(st, 11, "header block too large")
            } else if ((h2::h2frame_flags(frame) & 4) == 0) {
                gsconn_with_cont_chunks(st, chunks)
            } else {
                let es = gsconn_cont_es(st);
                gs_finish_headers(gsconn_with_cont_es(gsconn_with_cont_chunks(gsconn_with_cont_sid(st, 0), None), None), sid, bytes_concat(reverse(chunks)), es, gsconn_cont_at(st))
            }
        }
    }

    /// Credit the connection receive window once a quarter of it has been consumed.
    // local
    // !caps: !e
    fn gs_credit_conn(st: GsConn, n: i64) -> GsConn {
        let un = al_wrap((gsconn_conn_unacked(st) + n));
        if (un >= al_wrap(al_div(gs_conn_window(), 4))) {
            gs_push(gsconn_with_conn_unacked(gsconn_with_conn_recv_win(st, al_wrap((gsconn_conn_recv_win(st) + un))), 0), h2::acr_h2_frame_window_update(0, un))
        } else {
            gsconn_with_conn_unacked(st, un)
        }
    }

    /// Request body bytes that count as one unit of idle-budget progress, so a 1-byte trickle cannot
    /// keep an otherwise idle connection alive.
    // local
    fn gs_rx_unit() -> i64 {
        16384
    }

    /// Record one progress event (first SETTINGS, handler start or finish, response DATA, request body).
    // local
    // !caps: !e
    fn gs_bump(st: GsConn) -> GsConn {
        gsconn_with_activity(st, al_wrap((gsconn_activity(st) + 1)))
    }

    /// Count accepted request body bytes, recording progress once per gs-rx-unit bytes.
    // local
    // !caps: !e
    fn gs_rx_credit(st: GsConn, n: i64) -> GsConn {
        let total = al_wrap((gsconn_rx_progress(st) + n));
        if (total >= gs_rx_unit()) {
            gs_bump(gsconn_with_rx_progress(st, 0))
        } else {
            gsconn_with_rx_progress(st, total)
        }
    }

    /// Feed DATA bytes into a streaming-input (client-stream or bidi) stream in O(1) amortized queue time,
    /// enforcing the per-connection buffered request cap and waking a pull waiter or failing on framing error.
    // local
    // !caps: (!io !actors !try !e)
    fn gs_on_data_stream(st: GsConn, sid: i64, s: GsStream, data: String, n: i64, es: bool, at_ns: i64) -> Option<GsConn> {
        let in_ = gsstream_in(s);
        let pw = gsinstate_waiter(in_);
        let base_buf = gs::grpc_buf_sub(gsconn_buf_bytes(st), gsstream_recv_bytes(s));
        if (pw.is_none() && (al_wrap((gsconn_buf_bytes(st) + data.len())) > gs::grpc_max_conn_buf())) {
            gs_reset_checked(st, sid, 11)
        } else {
            let fr = gs::grpc_feed_frames(gsinstate_buf(in_), data, grpcserveropts_max_recv(gsconn_opts(st)), es);
            let ferr = gs::grpcfeedres_err(fr);
            let mq1 = gs::mq_push_list(gsinstate_msgs(in_), gs::grpcfeedres_msgs(fr));
            let deliver_msg = ((!pw.is_none()) && (!al_truthy(&(gs::mq_empty_p(mq1)))));
            let deliver_err = ((!al_truthy(&(deliver_msg))) && ((!pw.is_none()) && (!ferr.is_none())));
            let deliver_eof = if (!al_truthy(&(deliver_msg))) {
                (if (!al_truthy(&(deliver_err))) { (if (!pw.is_none()) { es } else { None }) } else { None })
            } else {
                None
            };
            let pop_res = (if al_truthy(&(deliver_msg)) { gs::mq_pop(mq1) } else { cons(None, mq1) });
            let pop_m = head(pop_res);
            let new_held = gs::grpc_in_buffered(gs::grpcfeedres_buf(fr), tail(pop_res));
            let nbuf = al_wrap((base_buf + new_held));
            if (nbuf > gs::grpc_max_conn_buf()) {
                gs_reset_checked(st, sid, 11)
            } else {
                let in1 = make_gsinstate(
                    true,
                    gs::grpcfeedres_buf(fr),
                    tail(pop_res),
                    (if gsinstate_err(in_).is_none() { ferr } else { gsinstate_err(in_) }),
                    if (al_truthy(&(deliver_msg)) || al_truthy(&(deliver_err)) || al_truthy(&(deliver_eof))) {
                        None
                    } else {
                        pw
                    }
                );
                let s1 = gsstream_with_in(
                    gsstream_with_rx_at(
                        gsstream_with_remote_closed(
                            gsstream_with_unacked(
                                gsstream_with_recv_win(gsstream_with_recv_bytes(s, new_held), al_wrap((gsstream_recv_win(s) - n))),
                                al_wrap((gsstream_unacked(s) + n))
                            ),
                            es
                        ),
                        (if (data.len() > 0) { at_ns } else { gsstream_rx_at(s) })
                    ),
                    in1
                );
                let st1 = gs_credit_stream_in(gs_put(gs_rx_credit(gsconn_with_buf_bytes(st, nbuf), data.len()), sid, s1), sid);
                if (al_truthy(&(deliver_msg)) && (!pw.is_none()) && (!pop_m.is_none())) {
                    gs_ack_pull(pw, gs::grpcrecvmsg(pop_m));
                } else if (al_truthy(&(deliver_err)) && (!pw.is_none()) && (!ferr.is_none())) {
                    gs_ack_pull(pw, gs::grpcrecverr(head(ferr), tail(ferr)));
                } else if (al_truthy(&(deliver_eof)) && (!pw.is_none())) {
                    gs_ack_pull(pw, gs::grpcrecveof());
                } else {
                    None;
                }
                if (!ferr.is_none()) {
                    gs_on_finish(st1, sid, head(ferr), tail(ferr), "", None, HashMap::new())
                } else {
                    st1
                }
            }
        }
    }

    /// Handle DATA: enforce connection and stream receive windows, per-stream and per-connection request
    /// buffer caps, content-length, and stream state; buffer the body (or decode incrementally) and dispatch on END_STREAM.
    // local
    // !caps: (!io !actors !e !try)
    fn gs_on_data(st: GsConn, frame: h2::H2frame, at_ns: i64) -> Option<GsConn> {
        let sid = h2::h2frame_stream_id(frame);
        let flags = h2::h2frame_flags(frame);
        let payload = h2::h2frame_payload(frame);
        let n = payload.len();
        let es = (!((flags & 1) == 0));
        let cwin = al_wrap((gsconn_conn_recv_win(st) - n));
        if (cwin < 0) {
            gs_fatal(st, 3, "connection receive window exceeded")
        } else {
            let st0 = gs_credit_conn(gsconn_with_conn_recv_win(st, cwin), n);
            let ss = gsconn_streams(st0);
            let s0 = al_map_get_or(ss, sid, None);
            if (s0.is_none() && al_truthy(&(gs_idle_sid_p(st0, sid)))) {
                gs_fatal(st0, 1, "DATA on idle stream")
            } else if s0.is_none() {
                st0
            } else if al_truthy(&(gsstream_remote_closed(s0))) {
                gs_reset_checked(st0, sid, 5)
            } else if (al_wrap((gsstream_recv_win(s0) - n)) < 0) {
                gs_reset_checked(st0, sid, 3)
            } else if al_truthy(&(gsstream_finished(s0))) {
                gs_put(st0, sid, gsstream_with_remote_closed(gsstream_with_recv_win(s0, al_wrap((gsstream_recv_win(s0) - n))), es))
            } else {
                let data = gc::strip_data(flags, payload);
                let dlen = data.len();
                let dtot = al_wrap((gsstream_data_bytes(s0) + dlen));
                let clen = gsstream_clen(s0);
                let s = gsstream_with_data_bytes(s0, dtot);
                if ((clen >= 0) && ((dtot > clen) || (al_truthy(&(es)) && (!(dtot == clen))))) {
                    gs_reset_checked(st0, sid, 1)
                } else if al_truthy(&(gsinstate_active(gsstream_in(s)))) {
                    gs_on_data_stream(st0, sid, s, data, n, es, at_ns)
                } else {
                    let total = al_wrap((gsstream_recv_bytes(s) + dlen));
                    let nbuf = al_wrap((gsconn_buf_bytes(st0) + dlen));
                    if (total > al_wrap((grpcserveropts_max_recv(gsconn_opts(st0)) + 5))) {
                        gs_reject(st0, sid, es, 8, "request exceeds max receive message size")
                    } else if (nbuf > gs::grpc_max_conn_buf()) {
                        gs_reset_checked(st0, sid, 11)
                    } else {
                        let un = al_wrap((gsstream_unacked(s) + n));
                        let credit = ((!al_truthy(&(es))) && (un >= al_wrap(al_div(gs_stream_window(), 4))));
                        let s1 = gsstream_with_rx_at(
                            gsstream_with_remote_closed(
                                gsstream_with_unacked(
                                    gsstream_with_recv_win(
                                        gsstream_with_recv_bytes(
                                            gsstream_with_chunks(
                                                s,
                                                (if (dlen > 0) { cons(data, gsstream_chunks(s)) } else { gsstream_chunks(s) })
                                            ),
                                            total
                                        ),
                                        al_wrap((al_wrap((gsstream_recv_win(s) - n)) + (if al_truthy(&(credit)) { un } else { 0 })))
                                    ),
                                    (if al_truthy(&(credit)) { 0 } else { un })
                                ),
                                es
                            ),
                            (if (dlen > 0) { at_ns } else { gsstream_rx_at(s) })
                        );
                        let st1 = gs_put(gs_rx_credit(gsconn_with_buf_bytes(
                            (if al_truthy(&(credit)) { gs_push(st0, h2::acr_h2_frame_window_update(sid, un)) } else { st0 }),
                            nbuf
                        ), dlen), sid, s1);
                        if al_truthy(&(es)) {
                            gs_dispatch(st1, sid, s1)
                        } else {
                            st1
                        }
                    }
                }
            }
        }
    }

    /// Maximum send window across active server streams (or -2^32 when none are open).
    // local
    fn gs_max_win(ss: HashMap<i64, GsStream>, ks: Vec<i64>, best: i64) -> i64 {
        if ks.is_none() {
            best
        } else {
            let w = gsstream_send_win(ss.get(head(ks)));
            gs_max_win(ss, tail(ks), (if (w > best) { w } else { best }))
        }
    }

    /// Add delta to every stream send window in one linear pass (overflow already checked against peak).
    // local
    fn gs_adjust_wins(ss: HashMap<i64, GsStream>, ks: Vec<i64>, delta: i64) -> HashMap<i64, GsStream> {
        if ks.is_none() {
            ss
        } else {
            let s = ss.get(head(ks));
            let nw = al_wrap((gsstream_send_win(s) + delta));
            gs_adjust_wins(map_put(ss, head(ks), gsstream_with_send_win(s, nw)), tail(ks), delta)
        }
    }

    /// Apply peer SETTINGS in O(K + M) (RFC 9113 Section 6.5.2/6.5.3), returning the first error code or 0.
    // local
    // !caps: !e
    fn gs_settings_loop(st: GsConn, p: String, _off: i64) -> GsSet {
        let ss = gsconn_streams(st);
        let old_iw = gsconn_peer_init_win(st);
        let mw = if al_truthy(&(gc::grpc_settings_has_iws_p(p, 0, p.len()))) {
            gs_max_win(ss, map_keys(ss), -4294967296)
        } else {
            -4294967296
        };
        let res = gc::grpc_parse_settings(p, old_iw, mw, gsconn_peer_max_frame(st), 0, None);
        let err = gc::grpcsettings_err(res);
        if (!(err == 0)) {
            make_gsset(err, st)
        } else {
            let enc0 = gsconn_enc(st);
            let enc1 = if al_truthy(&(gc::grpcsettings_has_ht(res))) {
                h2::acr_h2_hpack_set_proto_max(
                    h2::acr_h2_hpack_set_proto_max(enc0, gc::grpcsettings_min_ht(res)),
                    gc::grpcsettings_ht(res)
                )
            } else {
                enc0
            };
            let iw = gc::grpcsettings_iw(res);
            let delta = al_wrap((iw - old_iw));
            let ss1 = (if (delta == 0) { ss } else { gs_adjust_wins(ss, map_keys(ss), delta) });
            make_gsset(
                0,
                gsconn_with_peer_max_frame(
                    gsconn_with_peer_init_win(gsconn_with_streams(gsconn_with_enc(st, enc1), ss1), iw),
                    gc::grpcsettings_mf(res)
                )
            )
        }
    }

    /// True for a stream ID that is still idle: every even ID (the server never pushes) and every odd ID
    /// above the highest one the client opened (RFC 9113 Sections 5.1 and 5.1.1).
    // local
    // !caps: !e
    fn gs_idle_sid_p(st: GsConn, sid: i64) -> bool {
        (((sid & 1) == 0) || (sid > gsconn_last_sid(st)))
    }

    /// Handle WINDOW_UPDATE for the connection or one stream, then send any DATA it unblocked.
    // local
    // !caps: (!io !actors !try !e)
    fn gs_on_window_update(st: GsConn, sid: i64, inc: i64) -> Option<GsConn> {
        let ss = gsconn_streams(st);
        if ((inc == 0) && (sid == 0)) {
            gs_fatal(st, 1, "zero connection WINDOW_UPDATE")
        } else if ((inc == 0) && (!ss.contains_key(sid)) && al_truthy(&(gs_idle_sid_p(st, sid)))) {
            gs_fatal(st, 1, "WINDOW_UPDATE on idle stream")
        } else if (inc == 0) {
            gs_reset_checked(st, sid, 1)
        } else if (sid == 0) {
            let nw = al_wrap((gsconn_conn_send_win(st) + inc));
            if (nw > 2147483647) {
                gs_fatal(st, 3, "connection window overflow")
            } else {
                gs_drain(gsconn_with_conn_send_win(st, nw))
            }
        } else if ss.contains_key(sid) {
            let nw = al_wrap((gsstream_send_win(ss.get(sid)) + inc));
            if (nw > 2147483647) {
                gs_reset_checked(st, sid, 3)
            } else {
                gs_drain(gs_put(st, sid, gsstream_with_send_win(ss.get(sid), nw)))
            }
        } else if al_truthy(&(gs_idle_sid_p(st, sid))) {
            gs_fatal(st, 1, "WINDOW_UPDATE on idle stream")
        } else {
            st
        }
    }

    /// Dispatch one validated frame by type; nil means the connection was torn down.
    // local
    // !caps: (!io !actors !e !try)
    fn gs_on_frame(st: GsConn, frame: h2::H2frame, at_ns: i64) -> Option<GsConn> {
        let ftype = h2::h2frame_ftype(frame);
        let flags = h2::h2frame_flags(frame);
        let sid = h2::h2frame_stream_id(frame);
        let payload = h2::h2frame_payload(frame);
        if (!(gsconn_cont_sid(st) == 0)) {
            gs_on_continuation(st, frame)
        } else if ((!al_truthy(&(gsconn_got_settings(st)))) && (!((ftype == 4) && ((flags & 1) == 0)))) {
            gs_fatal(st, 1, "first frame must be SETTINGS")
        } else if (ftype == 0) {
            gs_on_data(st, frame, at_ns)
        } else if (ftype == 1) {
            gs_on_headers(st, frame, at_ns)
        } else if (ftype == 3) {
            if ((!gsconn_streams(st).contains_key(sid)) && al_truthy(&(gs_idle_sid_p(st, sid)))) {
                gs_fatal(st, 1, "RST_STREAM on idle stream")
            } else {
                let fl = gc::gs_flood_reset(gsconn_flood(st));
                if fl.is_none() {
                    gs_fatal(st, 11, "rapid reset flood")
                } else {
                    gs_drop(gsconn_with_flood(st, fl), sid)
                }
            }
        } else if (ftype == 4) {
            if (!((flags & 1) == 0)) {
                st
            } else {
                let fl = gc::gs_flood_ctl(gsconn_flood(st));
                if fl.is_none() {
                    gs_fatal(st, 11, "control frame flood")
                } else {
                    let r = gs_settings_loop(gsconn_with_flood(
                        if al_truthy(&(gsconn_got_settings(st))) {
                            st
                        } else {
                            gs_bump(gsconn_with_got_settings(st, true))
                        },
                        fl
                    ), payload, 0);
                    if (gsset_err(r) == 0) {
                        gs_drain(gs_push(gsset_st(r), h2::acr_h2_frame_settings_ack()))
                    } else {
                        gs_fatal(st, gsset_err(r), "invalid SETTINGS")
                    }
                }
            }
        } else if (ftype == 5) {
            gs_fatal(st, 1, "PUSH_PROMISE from client")
        } else if (ftype == 6) {
            if (!((flags & 1) == 0)) {
                st
            } else {
                let fl = gc::gs_flood_ctl(gsconn_flood(st));
                if fl.is_none() {
                    gs_fatal(st, 11, "control frame flood")
                } else {
                    gs_push(gsconn_with_flood(st, fl), h2::acr_h2_frame_ping(payload, true))
                }
            }
        } else if (ftype == 7) {
            gsconn_with_goaway_in(st, true)
        } else if (ftype == 8) {
            gs_on_window_update(st, sid, (gc::rd_u32(payload, 0) & 2147483647))
        } else if (ftype == 9) {
            gs_fatal(st, 1, "unexpected CONTINUATION")
        } else {
            st
        }
    }

    /// Cancel every live handler watcher and release every waiting emit.
    // local
    // !caps: (!actors !e)
    fn gs_cancel_all(st: GsConn, ks: Vec<i64>) -> bool {
        if ks.is_none() {
            true
        } else {
            gs_drop(st, head(ks));
            gs_cancel_all(st, tail(ks))
        }
    }

    /// Reset the wire batch after a successful write without copying an already-empty state.
    // local
    // !caps: !e
    fn gs_clear_out(st: GsConn) -> GsConn {
        if gsconn_wbuf(st).is_none() {
            st
        } else {
            gsconn_with_wbytes(gsconn_with_wbuf(st, None), 0)
        }
    }

    /// Flush the output buffer under budget ms (at least 1).
    // local
    // !caps: (!io !actors !try !e)
    fn gs_write_out_ms(st: GsConn, ms: i64) -> bool {
        let wb = gsconn_wbuf(st);
        if wb.is_none() {
            true
        } else {
            gs::gs_write_loop_impl(gsconn_tr(st), bytes_concat(reverse(wb)), 0, (if (ms < 1) { 1 } else { ms }))
        }
    }

    /// Try to deliver already queued frames on input failure without holding teardown behind a slow peer.
    // local
    // !caps: (!io !actors !try !e)
    fn gs_input_closed(st: GsConn) -> Option<GsConn> {
        gs_write_out_ms(st, 1000);
        gs_shutdown(st);
        None
    }

    /// Flush the output buffer: bounded by the preface deadline until SETTINGS arrived, then 10 s per chunk.
    // local
    // !caps: (!io !actors !try !e)
    fn gs_write_out(st: GsConn) -> bool {
        gs_write_out_ms(st, if al_truthy(&(gsconn_got_settings(st))) {
            10000
        } else {
            gc::ms_until(gsconn_preface_until(st), net::acr_monotonic_ns())
        })
    }

    /// Tear the connection down: cancel handlers, stop idle watchers and close the transport exactly once.
    // local
    // !caps: (!io !actors !try !e)
    fn gs_shutdown(st: GsConn) -> bool {
        gs_cancel_all(st, map_keys(gsconn_streams(st)));
        gs_stop_idle(gsconn_idle(st));
        gt::tr_close(gsconn_tr(st))
    }

    /// Stop every idle pooled watcher.
    // local
    // !caps: !actors
    fn gs_stop_idle(ws: Vec<Pid<GsWatchMsg>>) -> bool {
        if ws.is_none() {
            true
        } else {
            send(head(ws), acr_grpc::GsWatchMsg::GsWatchCancel(0));
            gs_stop_idle(tail(ws))
        }
    }

    /// Connection error: queue GOAWAY with code and detail, write it (1 s budget: the peer may be the
    /// reason the connection is going away), and tear down (always nil).
    // local
    // !caps: (!io !actors !try !e)
    fn gs_fatal(st: GsConn, code: i64, detail: String) -> Option<GsConn> {
        let st1 = gs_push(st, h2::acr_h2_frame_goaway(gsconn_last_sid(st), code, detail));
        gs_write_out_ms(st1, 1000);
        gs_shutdown(st1);
        None
    }

    /// Idle budget of a connection in nanoseconds.
    // local
    // !caps: !e
    fn gs_idle_ns(st: GsConn) -> i64 {
        al_wrap((grpcserveropts_idle_ms(gsconn_opts(st)) * 1000000))
    }

    /// True for a stream still waiting for its request (no END_STREAM yet, so no handler).
    // local
    fn gs_awaiting_p(s: GsStream) -> bool {
        ((!al_truthy(&(gsstream_remote_closed(s)))) && gsstream_watcher(s).is_none())
    }

    /// True for an incomplete request that received no bytes for the idle budget.
    // local
    fn gs_stalled_p(s: GsStream, now: i64, idle_ns: i64) -> bool {
        if al_truthy(&(gs_awaiting_p(s))) {
            (al_wrap((gsstream_rx_at(s) + idle_ns)) <= now)
        } else {
            None
        }
    }

    /// Expire all due RPCs and cancel stalled requests before processing another frame or handler output.
    // local
    // !caps: (!actors !e)
    fn gs_expire_due(st: GsConn, keys: Vec<i64>, now: i64) -> GsConn {
        if keys.is_none() {
            st
        } else {
            let sid = head(keys);
            let s = gsconn_streams(st).get(sid);
            gs_expire_due((if al_truthy(&(gs_expired_p(s, now))) { gs_expire(st, sid, s) } else { (if al_truthy(&(gs_stalled_p(s, now, gs_idle_ns(st)))) { if al_truthy(&(gsstream_resp_started(s))) {
                gs_reset(st, sid, 8)
            } else {
                gs_reject(st, sid, None, 1, "request idle timeout")
            } } else { st }) }), tail(keys), now)
        }
    }

    /// Recheck expiry after a blocking receive, before accepting new work for any stream.
    // local
    // !caps: (!io !actors !e)
    fn gs_check_deadlines(st: GsConn) -> GsConn {
        gs_expire_due(st, map_keys(gsconn_streams(st)), net::acr_monotonic_ns())
    }

    /// Bound the next blocking operation by the earliest RPC deadline or stalled-request cutoff.
    // local
    fn gs_next_deadline(streams: HashMap<i64, GsStream>, keys: Vec<i64>, until: i64, idle_ns: i64) -> i64 {
        if keys.is_none() {
            until
        } else {
            let s = streams.get(head(keys));
            let d = gsstream_deadline(s);
            let u1 = (if (d > 0) { gc::imin(until, d) } else { until });
            let u2 = if al_truthy(&(gs_awaiting_p(s))) {
                gc::imin(u1, al_wrap((gsstream_rx_at(s) + idle_ns)))
            } else {
                u1
            };
            gs_next_deadline(streams, tail(keys), u2, idle_ns)
        }
    }

    /// True when some stream's handler is still running: the connection then never counts as idle.
    // local
    fn gs_busy_p(streams: HashMap<i64, GsStream>, keys: Vec<i64>) -> bool {
        if keys.is_none() {
            None
        } else if al_truthy(&({
            let s = streams.get(head(keys));
            ((!gsstream_watcher(s).is_none()) && (!al_truthy(&(gsstream_finished(s)))))
        })) {
            true
        } else {
            gs_busy_p(streams, tail(keys))
        }
    }

    /// Retract a timed-out emit, leaving a later emit's waiter untouched.
    // local
    // !caps: (!actors !e)
    fn gs_cancel_emit(st: GsConn, sid: i64, token: i64) -> GsConn {
        let s = al_map_get_or(gsconn_streams(st), sid, None);
        if s.is_none() {
            st
        } else {
            let w = gsstream_waiter(s);
            if ((!w.is_none()) && (tail(w) == token)) {
                gs_reset(st, sid, 8)
            } else {
                st
            }
        }
    }

    /// Forget a watcher that exited, freeing its in-flight slot. A stream it was still running fails with UNKNOWN,
    /// so a stream handed to a watcher that died first never waits for its deadline.
    // local
    // !caps: (!actors !e)
    fn gs_watcher_down(st: GsConn, w: Pid<GsWatchMsg>) -> GsConn {
        if (!gsconn_watchers(st).contains_key(w)) {
            st
        } else {
            let sid = gsconn_watchers(st).get(w);
            let st1 = gsconn_with_idle(
                gsconn_with_watchers(st, map_del(gsconn_watchers(st), w)),
                gs_without(gsconn_idle(st), w, None)
            );
            let s = al_map_get_or(gsconn_streams(st1), sid, None);
            if (s.is_none() || (!(gsstream_watcher(s) == w))) {
                st1
            } else {
                gs_on_finish(gs_detach(st1, sid, w), sid, 2, "handler crashed", "", None, HashMap::new())
            }
        }
    }

    /// ws without w.
    // local
    fn gs_without(ws: Vec<Pid<GsWatchMsg>>, w: Pid<GsWatchMsg>, acc: Vec<Pid<GsWatchMsg>>) -> Vec<Pid<GsWatchMsg>> {
        if ws.is_none() {
            reverse(acc)
        } else if (head(ws) == w) {
            gs_without(tail(ws), w, acc)
        } else {
            gs_without(tail(ws), w, cons(head(ws), acc))
        }
    }

    /// Coalesce small writes across ready events in FIFO order, without waiting for more work. The
    /// turn and byte caps bound control-frame delay; a full TLS plaintext record flushes immediately.
    // local
    // !caps: (!io !actors !e !try)
    fn gs_loop(st: GsConn, reader: Pid<GsReadAck>, seen: i64, turn: i64) -> Symbol {
        let now = net::acr_monotonic_ns();
        let init = (!al_truthy(&(gsconn_got_settings(st))));
        let in_cont = (!(gsconn_cont_sid(st) == 0));
        let cont_until = (if al_truthy(&(in_cont)) { al_wrap((gsconn_cont_at(st) + 2000000000)) } else { 0 });
        let s0 = gs_expire_due(st, map_keys(gsconn_streams(st)), now);
        let sendable = gs_sendable_p(s0, map_keys(gsconn_streams(s0)));
        let s1 = (if al_truthy(&(sendable)) { gs_drain(s0) } else { s0 });
        let ss = gsconn_streams(s1);
        let keys = map_keys(ss);
        let busy = gs_busy_p(ss, keys);
        let s = if (al_truthy(&(busy)) || (!(gsconn_activity(s1) == seen))) {
            gsconn_with_progress_at(s1, now)
        } else {
            s1
        };
        let idle_ns = gs_idle_ns(s);
        let idle_at = al_wrap((gsconn_progress_at(s) + idle_ns));
        let base_until = (if al_truthy(&(init)) { gsconn_preface_until(s) } else { idle_at });
        let batch = ((turn > 0) && ((gsconn_wbytes(s) > 0) && (gsconn_wbytes(s) < 16384)));
        let until = if (al_truthy(&(batch)) || (al_truthy(&(sendable)) && al_truthy(&(gs_sendable_p(s, keys))))) {
            now
        } else {
            gs_next_deadline(ss, keys, (if al_truthy(&(in_cont)) { gc::imin(base_until, cont_until) } else { base_until }), idle_ns)
        };
        if (al_truthy(&(init)) && (now >= gsconn_preface_until(s))) {
            gs_shutdown(s);
            sym("preface-timeout")
        } else if (al_truthy(&(in_cont)) && (now >= cont_until)) {
            gs_fatal(s, 1, "header block timeout");
            sym("header-timeout")
        } else if ((!al_truthy(&(init))) && (!al_truthy(&(busy))) && (now >= idle_at)) {
            gs_fatal(s, 0, "idle timeout");
            sym("idle-timeout")
        } else if ((!al_truthy(&(batch))) && (!al_truthy(&(gs_write_out(s))))) {
            gs_shutdown(s);
            sym("write-failed")
        } else {
            let s2: GsConn = (if al_truthy(&(batch)) { s } else { gs_clear_out(s) });
            let r: Option<GsConn> = {
                let __xar_msg = recv_timeout(gc::ms_until(until, net::acr_monotonic_ns())); // recv-match
                match __xar_msg {
                    None => {
                        if (!al_truthy(&(batch))) {
                            s2
                        } else if al_truthy(&(gs_write_out(s2))) {
                            gs_clear_out(s2)
                        } else {
                            gs_shutdown(s2);
                            None
                        }
                    }
                    Some(__xar_m) => {
                        if matches!(__xar_m, acr_grpc::GsMsg::GsInFrame(..)) {
                            let frame = __xar_m.frame;
                            let at_ns = __xar_m.at_ns;
                            if al_truthy(&(gt::grpc_send(reader, acr_grpc::GsReadAck::GsReadNext))) {
                                gs_on_frame(gs_check_deadlines(s2), frame, at_ns)
                            } else {
                                gs_input_closed(s2)
                            }
                        } else if matches!(__xar_m, acr_grpc::GsMsg::GsInEnd(..)) {
                            let code = __xar_m.code;
                            let detail = __xar_m.detail;
                            if (code == 0) {
                                gs_input_closed(s2)
                            } else {
                                gs_fatal(s2, code, detail)
                            }
                        } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                            (|p| (p == reader))(head(tail(__xar_m)))) {
                            let p = head(tail(__xar_m));
                            gs_input_closed(s2)
                        } else if (is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) {
                            let p = head(tail(__xar_m));
                            gs_watcher_down(s2, p)
                        } else if matches!(__xar_m, acr_grpc::GsMsg::GsEmit(..)) {
                            let sid = __xar_m.sid;
                            let data = __xar_m.data;
                            let reply_to = __xar_m.reply_to;
                            let token = __xar_m.token;
                            gs_on_emit(gs_check_deadlines(s2), sid, data, reply_to, token)
                        } else if matches!(__xar_m, acr_grpc::GsMsg::GsEmitCancel(..)) {
                            let sid = __xar_m.sid;
                            let token = __xar_m.token;
                            gs_cancel_emit(s2, sid, token)
                        } else if matches!(__xar_m, acr_grpc::GsMsg::GsPull(..)) {
                            let sid = __xar_m.sid;
                            let reply_to = __xar_m.reply_to;
                            let token = __xar_m.token;
                            gs_on_pull(gs_check_deadlines(s2), sid, reply_to, token)
                        } else if matches!(__xar_m, acr_grpc::GsMsg::GsPullCancel(..)) {
                            let sid = __xar_m.sid;
                            let token = __xar_m.token;
                            gs_cancel_pull(s2, sid, token)
                        } else if matches!(__xar_m, acr_grpc::GsMsg::GsFinish(..)) {
                            let sid = __xar_m.sid;
                            let status = __xar_m.status;
                            let message = __xar_m.message;
                            let payload = __xar_m.payload;
                            let unary = __xar_m.unary;
                            let md = __xar_m.trailers;
                            gs_on_finish(gs_finished_by(gs_check_deadlines(s2), sid), sid, status, message, payload, unary, md)
                        } else if matches!(__xar_m, acr_grpc::GsMsg::GsWatchIdle(..)) {
                            let w = __xar_m.w;
                            gs_watcher_idle(s2, w)
                        } else if matches!(__xar_m, acr_grpc::GsMsg::GsStop) {
                            gs_fatal(s2, 0, "server shutdown")
                        } else {
                            None
                        }
                    }
                }
            };
            if r.is_none() {
                sym("closed")
            } else if (al_truthy(&(gsconn_goaway_in(r))) && (gsconn_streams(r).len() == 0)) {
                gs_write_out_ms(r, 1000);
                gs_shutdown(r);
                sym("goaway")
            } else {
                gs_loop(r, reader, gsconn_activity(s), (if al_truthy(&(batch)) { al_wrap((turn - 1)) } else { 8 }))
            }
        }
    }

    /// Run one server connection: spawn its frame reader, send SETTINGS and the connection window
    /// increment, then enter the coordinator loop.
    // local
    // !caps: (!io !actors !e !try)
    fn gs_conn_run(tr: h2::H2transport, dispatch: GsDisp, paths: HashMap<String, i64>, opts: GrpcServerOpts, peer_cert: String) -> Symbol {
        let me: Pid<GsMsg> = self_();
        let now = net::acr_monotonic_ns();
        let until = al_wrap((now + 2000000000));
        let reader: Pid<GsReadAck> = spawn(
            (|| {
                monitor(me);
                gt::tr_watch(tr);
                gs_reader_preface(tr, "", me)
            }),
            None
        );
        let init = concat(h2::acr_h2_frame_settings(vec![cons(3, grpcserveropts_max_streams(opts)), cons(4, gs_stream_window()), cons(6, 65536)]), h2::acr_h2_frame_window_update(0, al_wrap((gs_conn_window() - 65535))));
        let st = make_gsconn(
            tr,
            h2::acr_h2_hpack_new(4096),
            h2::acr_h2_hpack_new(4096),
            HashMap::new(),
            0,
            0,
            None,
            None,
            gs_conn_window(),
            0,
            65535,
            65535,
            16384,
            None,
            None,
            vec![init],
            init.len(),
            dispatch,
            paths,
            opts,
            peer_cert,
            until,
            0,
            now,
            0,
            0,
            0,
            HashMap::new(),
            None,
            gc::gs_flood_new()
        );
        monitor(reader);
        gs_loop(st, reader, 0, 0)
    }

    /// Live connections: coordinator pid to its transport (closed by the manager if the coordinator crashes).
    pub type GsConns = HashMap<Pid<GsMsg>, h2::H2transport>;

    /// Server manager state: routes, bounds, live connections, and the count of acceptor loops (the h2c
    /// accept loop or the TLS handshake pool) that have not reported done.
    pub struct GsMgr {
        pub routes_dispatch: GsDisp,
        pub routes_paths: HashMap<String, i64>,
        pub opts: GrpcServerOpts,
        pub conns: GsConns,
        pub loops: i64,
    }

    pub fn make_gsmgr(routes_dispatch: GsDisp, routes_paths: HashMap<String, i64>, opts: GrpcServerOpts, conns: GsConns, loops: i64) -> GsMgr {
        GsMgr { routes_dispatch, routes_paths, opts, conns, loops }
    }

    /// Live connections per server.
    // local
    fn gs_conn_cap() -> i64 {
        256
    }

    /// Ask every connection coordinator to stop.
    // local
    // !caps: (!actors !try)
    fn gs_stop_conns(ks: Vec<Pid<GsMsg>>) -> bool {
        if ks.is_none() {
            true
        } else {
            if al_truthy(&(gt::grpc_send(head(ks), acr_grpc::GsMsg::GsStop))) {
                None;
            } else {
                sup::exit_actor(head(ks), sym("kill"));
            }
            gs_stop_conns(tail(ks))
        }
    }

    /// Forget a coordinator that went down; one that did not exit normally may not have closed its
    /// transport, so a helper actor closes it (without blocking the manager on an unresponsive transport).
    // local
    // !caps: (!io !actors !try)
    fn gs_conn_down(conns: GsConns, p: Pid<GsMsg>, reason: Symbol) -> GsConns {
        if (!conns.contains_key(p)) {
            conns
        } else {
            let tr = conns.get(p);
            if al_eq(reason, sym("normal")) {
                None;
            } else {
                spawn(
                    (|| {
                        gt::tr_close(tr)
                    }),
                    None
                );
            }
            map_del(conns, p)
        }
    }

    /// Drain after stop: refuse late-accepted transports and wait (bounded by deadline-ns) until every
    /// acceptor loop reported done and every connection is down.
    // local
    // !caps: (!io !actors !try !e)
    fn gs_mgr_drain(m: GsMgr, deadline_ns: i64) -> bool {
        let left = al_wrap(al_div(al_wrap((deadline_ns - net::acr_monotonic_ns())), 1000000));
        let done = ((gsmgr_conns(m).len() == 0) && (gsmgr_loops(m) <= 0));
        if (al_truthy(&(done)) || (left <= 0)) {
            done
        } else {
            let __xar_msg = recv_timeout(left); // recv-match
            match __xar_msg {
                None => {
                    gs_mgr_drain(m, deadline_ns)
                }
                Some(__xar_m) => {
                    if false {
                        gt::grpc_send(acceptor, gs::gsacceptacked(deadline, None));
                        gs_mgr_drain(m, deadline_ns)
                    } else if false {
                        gs_mgr_drain(gsmgr_with_loops(m, al_wrap((gsmgr_loops(m) - 1))), deadline_ns)
                    } else if (is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) {
                        let p = head(tail(__xar_m));
                        let reason = head(tail(tail(__xar_m)));
                        gs_mgr_drain(gsmgr_with_conns(m, gs_conn_down(gsmgr_conns(m), p, reason)), deadline_ns)
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// Admit one handed-off transport: spawn and monitor its coordinator unless the server is at its
    /// connection cap or the offer already expired; the acceptor closes the transport when not owned.
    // local
    // !caps: (!io !actors !e !try)
    fn gs_mgr_admit(m: GsMgr, tr: h2::H2transport, pc: String, acceptor: Pid<gs::Gsacceptack>, deadline: i64) -> GsMgr {
        if ((!(net::acr_monotonic_ns() < deadline)) || (gsmgr_conns(m).len() >= gs_conn_cap())) {
            gt::grpc_send(acceptor, gs::gsacceptacked(deadline, None));
            m
        } else {
            let dispatch = gsmgr_routes_dispatch(m);
            let paths = gsmgr_routes_paths(m);
            let opts = gsmgr_opts(m);
            let c: Pid<GsMsg> = spawn(
                (|| {
                    gs_conn_run(tr, dispatch, paths, opts, pc)
                }),
                None
            );
            monitor(c);
            if al_truthy(&(gt::grpc_send(acceptor, gs::gsacceptacked(deadline, true)))) {
                None;
            } else if al_truthy(&(gt::grpc_send(c, acr_grpc::GsMsg::GsStop))) {
                None;
            } else {
                sup::exit_actor(c, sym("kill"));
            }
            gsmgr_with_conns(m, map_put(gsmgr_conns(m), c, tr))
        }
    }

    /// Manager loop: spawns and monitors one coordinator per accepted transport and stops them all on
    /// GsMgrStop, replying once draining completes.
    // local
    // !caps: (!io !actors !e !try)
    fn gs_mgr_loop(m: GsMgr) -> Symbol {
        let __xar_msg = recv(); // recv-match
        if false {
            gs_mgr_loop(gs_mgr_admit(m, tr, pc, acceptor, deadline))
        } else if false {
            gs_mgr_loop(gsmgr_with_loops(m, al_wrap((gsmgr_loops(m) - 1))))
        } else if (is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) {
            let p = head(tail(__xar_msg));
            let reason = head(tail(tail(__xar_msg)));
            gs_mgr_loop(gsmgr_with_conns(m, gs_conn_down(gsmgr_conns(m), p, reason)))
        } else if false {
            gs_stop_conns(map_keys(gsmgr_conns(m)));
            let ok = gs_mgr_drain(m, al_wrap((net::acr_monotonic_ns() + al_wrap((al_wrap((grpcserveropts_handshake_ms(gsmgr_opts(m)) + 3000)) * 1000000)))));
            gt::grpc_send(reply_to, gs::gsmgrstopped(ok));
            sym("stopped")
        } else {
            None
        }
    }

    /// Spawn the server manager actor expecting loops acceptor-loop done reports.
    // local
    // !caps: (!io !actors !e !try)
    fn gs_spawn_mgr(dispatch: GsDisp, paths: HashMap<String, i64>, opts: GrpcServerOpts, loops: i64) -> Pid<gs::Gsmgrmsg> {
        spawn(
            (|| {
                gs_mgr_loop(make_gsmgr(dispatch, paths, opts, HashMap::new(), loops))
            }),
            None
        )
    }

    /// Bind port (0 picks an ephemeral one) and run an h2c server over a dispatch source; nil when the
    /// port cannot be bound.
    // local
    // !caps: (!io !actors !e !try)
    fn gs_start_h2c(port: i64, disp: GsDisp, paths: HashMap<String, i64>, opts: GrpcServerOpts) -> Option<GrpcServer> {
        let lr = net::acr_tcp_listen_opt(port);
        if lr.is_none() {
            None
        } else {
            let lfd = head(lr);
            let mgr = gs_spawn_mgr(disp, paths, gs_norm_opts(opts), 1);
            spawn(
                (|| {
                    monitor(mgr);
                    gs::gs_tcp_accept_loop(lfd, mgr)
                }),
                None
            );
            make_grpcserver(lfd, tail(lr), mgr)
        }
    }

    /// Start a cleartext h2c gRPC server dispatching through a statically effect-checked thunk: paths
    /// names every method the server answers (anything else is UNIMPLEMENTED) and dispatch starts the
    /// method at path in its handler actor. No dynamic dispatch, whatever capabilities the handlers use.
    // !caps: (!io !actors !e !try)
    pub fn grpc_server_start_dispatch_opts(port: i64, dispatch: GsDispatchOf, paths: HashMap<String, bool>, opts: GrpcServerOpts) -> Option<GrpcServer> {
        gs_start_h2c(port, make_gsdisp(dispatch, grpc_new_routes(), None), bool_paths_to_modes(paths), opts)
    }

    /// Start a cleartext h2c gRPC server on port (0 picks an ephemeral port) with explicit bounds.
    // !caps: (!io !actors !e !try)
    pub fn grpc_server_start_opts(port: i64, routes: GrpcRoutesOf, opts: GrpcServerOpts) -> Option<GrpcServer> {
        gs_start_h2c(port, make_gsdisp(gs_no_dispatch, routes, true), route_paths(routes), opts)
    }

    /// Start a cleartext h2c gRPC server with default bounds.
    // !caps: (!io !actors !e !try)
    pub fn grpc_server_start(port: i64, routes: GrpcRoutesOf) -> Option<GrpcServer> {
        grpc_server_start_opts(port, routes, grpc_default_server_opts())
    }

    /// Bind port and run a TLS 1.3 ALPN h2 server over a dispatch source: the options are parsed once and
    /// one accept loop hands every socket to its own handshake actor. nil on invalid options or bind failure.
    // local
    // !caps: (!io !fs-ro !actors !e !try)
    fn gs_start_tls(port: i64, disp: GsDisp, paths: HashMap<String, i64>, cert_der: String, key: String, topts: HashMap<Symbol, String>, opts: GrpcServerOpts) -> Option<GrpcServer> {
        let o = gs_norm_opts(opts);
        let tmo = gs::gs_hs_ms_impl(topts, grpcserveropts_handshake_ms(o));
        let cfg = if (al_truthy(&(gs::tls_opts_ok_impl(key, cert_der, topts))) && (tmo > 0)) {
            {
                let r = xa_try(
                    (|| -> Option<tls::Tlsservercfg> {
                        tls::acr_tls_server_cfg_opts(cert_der, key, map_put(topts, sym("alpn"), "h2"))
                    })
                );
                if (vecp(r) && al_eq(al_at(r, 0), sym("ok"))) {
                    al_at(r, 1)
                } else {
                    None
                }
            }
        } else {
            None
        };
        if cfg.is_none() {
            None
        } else {
            let lr = net::acr_tcp_listen_opt(port);
            if lr.is_none() {
                None
            } else {
                let lfd = head(lr);
                let mgr = gs_spawn_mgr(disp, paths, o, 1);
                spawn(
                    (|| {
                        monitor(mgr);
                        gs::gs_tls_accept_loop(lfd, cfg, tmo, mgr, HashMap::new())
                    }),
                    None
                );
                make_grpcserver(lfd, tail(lr), mgr)
            }
        }
    }

    /// Start a TLS 1.3 ALPN h2 gRPC server dispatching through a statically effect-checked thunk: cert-der
    /// and key (32-byte Ed25519 seed or P-256 scalar per 'key-kind) plus acr-tls-accept-opts options
    /// ('cipher-pref, 'client-ca-pem, 'require-client-cert for mTLS, 'timeout-ms); ALPN is always "h2".
    // !caps: (!io !fs-ro !actors !e !try)
    pub fn grpc_server_start_dispatch_tls_opts(port: i64, dispatch: GsDispatchOf, paths: HashMap<String, bool>, cert_der: String, key: String, topts: HashMap<Symbol, String>, opts: GrpcServerOpts) -> Option<GrpcServer> {
        gs_start_tls(port, make_gsdisp(dispatch, grpc_new_routes(), None), bool_paths_to_modes(paths), cert_der, key, topts, opts)
    }

    /// Start a TLS 1.3 ALPN h2 gRPC server from a route table, with explicit bounds.
    // !caps: (!io !fs-ro !actors !e !try)
    pub fn grpc_server_start_tls_opts(port: i64, routes: GrpcRoutesOf, cert_der: String, key: String, topts: HashMap<Symbol, String>, opts: GrpcServerOpts) -> Option<GrpcServer> {
        gs_start_tls(port, make_gsdisp(gs_no_dispatch, routes, true), route_paths(routes), cert_der, key, topts, opts)
    }

    /// Start a TLS 1.3 ALPN h2 gRPC server with default bounds.
    // !caps: (!io !fs-ro !actors !e !try)
    pub fn grpc_server_start_tls(port: i64, routes: GrpcRoutesOf, cert_der: String, key: String, topts: HashMap<Symbol, String>) -> Option<GrpcServer> {
        grpc_server_start_tls_opts(port, routes, cert_der, key, topts, grpc_default_server_opts())
    }

    /// Bound port of a running server.
    pub fn grpc_server_port(srv: GrpcServer) -> i64 {
        grpcserver_port(srv)
    }

    /// Stop a server: close the listener, GOAWAY and close every connection, and wait until acceptors and
    /// connections are gone; t on a timely shutdown. The caller's mailbox is left exactly as it was.
    // !caps: (!io !actors)
    pub fn grpc_server_stop(srv: GrpcServer) -> bool {
        let me: Pid<gs::Gsmgrreply> = self_();
        let mgr = grpcserver_mgr(srv);
        net::acr_tcp_close(grpcserver_lfd(srv));
        monitor(mgr);
        send(mgr, gs::gsmgrstop(me));
        let __xar_msg = recv_timeout(30000); // recv-match
        match __xar_msg {
            None => {
                None
            }
            Some(__xar_m) => {
                if false {
                    {
                        let __xar_msg_2 = recv_timeout(5000); // recv-match
                        match __xar_msg_2 {
                            None => {
                                None;
                            }
                            Some(__xar_m_2) => {
                                if ((is_pair(__xar_m_2) && (head(__xar_m_2) == sym("down")) && (is_pair(tail(__xar_m_2)) && (is_pair(tail(tail(__xar_m_2))) && tail(tail(tail(__xar_m_2))).is_none()))) &&
                                    (|p| (p == mgr))(head(tail(__xar_m_2)))) {
                                    let p = head(tail(__xar_m_2));
                                    true;
                                }
                            }
                        }
                    }
                    ok
                } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                    (|p| (p == mgr))(head(tail(__xar_m)))) {
                    let p = head(tail(__xar_m));
                    None
                } else {
                    None
                }
            }
        }
    }

    /// Connect a cleartext h2c gRPC client to host:port; nil on failure.
    // !caps: (!io !actors)
    pub fn grpc_connect(host: String, port: i64) -> Option<GrpcClient> {
        gs::grpc_connect_impl(host, port)
    }

    /// Connect a gRPC client over TLS 1.3 offering only ALPN "h2".
    // !caps: (!io !fs-ro !actors !try)
    pub fn grpc_connect_tls(host: String, port: i64, sni: String, opts: HashMap<Symbol, String>) -> Option<GrpcClient> {
        gs::grpc_connect_tls_impl(host, port, sni, opts)
    }

    /// Execute a raw gRPC call under one deadline.
    // !caps: (!io !actors)
    pub fn grpc_call_raw(c: GrpcClient, path: String, body: String, md: HashMap<String, String>, timeout_ms: i64) -> GrpcStreamResponse {
        gs::grpc_call_raw_impl(grpcclient_h2(c), path, body, md, timeout_ms)
    }

    /// Perform a server-streaming call returning every response message.
    // !caps: (!io !actors)
    pub fn grpc_call_stream(c: GrpcClient, service: String, method: String, req: String, md: HashMap<String, String>, timeout_ms: i64) -> GrpcStreamResponse {
        gs::grpc_call_stream_impl(c, service, method, req, md, timeout_ms)
    }

    /// Perform a unary call: a successful response must carry exactly one message.
    // !caps: (!io !actors)
    pub fn grpc_call(c: GrpcClient, service: String, method: String, req: String, md: HashMap<String, String>, timeout_ms: i64) -> GrpcResponse {
        gs::grpc_call_impl(c, service, method, req, md, timeout_ms)
    }

    /// Rotate the client's TLS sending keys; nil on h2c.
    // !caps: !actors
    pub fn grpc_rekey(c: GrpcClient, request_peer: bool) -> bool {
        gs::grpc_rekey_impl(c, request_peer)
    }

    /// Close a client and confirm transport closure.
    // !caps: (!io !actors)
    pub fn grpc_close(c: GrpcClient) -> bool {
        gs::grpc_close_impl(c)
    }

    /// Connect a cleartext h2c multiplexed streaming gRPC client.
    // !caps: (!io !actors !try)
    pub fn grpc_stream_connect(host: String, port: i64) -> Option<GrpcStreamConn> {
        gs::grpc_stream_connect(host, port)
    }

    /// Connect a cleartext h2c multiplexed streaming gRPC client with explicit message size bounds.
    // !caps: (!io !actors !try)
    pub fn grpc_stream_connect_opts(host: String, port: i64, max_recv: i64, max_send: i64) -> Option<GrpcStreamConn> {
        gs::grpc_stream_connect_opts(host, port, max_recv, max_send)
    }

    /// Connect a TLS 1.3 ALPN h2 multiplexed streaming gRPC client.
    // !caps: (!io !fs-ro !actors !try)
    pub fn grpc_stream_connect_tls(host: String, port: i64, sni: String, opts: HashMap<Symbol, String>) -> Option<GrpcStreamConn> {
        gs::grpc_stream_connect_tls(host, port, sni, opts)
    }

    /// Connect a TLS 1.3 ALPN h2 multiplexed streaming gRPC client with explicit message size bounds.
    // !caps: (!io !fs-ro !actors !try)
    pub fn grpc_stream_connect_tls_opts(host: String, port: i64, sni: String, opts: HashMap<Symbol, String>, max_recv: i64, max_send: i64) -> Option<GrpcStreamConn> {
        gs::grpc_stream_connect_tls_opts(host, port, sni, opts, max_recv, max_send)
    }

    /// Open a bidirectional streaming RPC on conn.
    // !caps: (!io !actors)
    pub fn grpc_open_bidi(conn: GrpcStreamConn, service: String, method: String, md: HashMap<String, String>, timeout_ms: i64) -> Option<GrpcClientStream> {
        gs::grpc_open_bidi(conn, service, method, md, timeout_ms)
    }

    /// Open a client-streaming RPC on conn.
    // !caps: (!io !actors)
    pub fn grpc_open_client_stream(conn: GrpcStreamConn, service: String, method: String, md: HashMap<String, String>, timeout_ms: i64) -> Option<GrpcClientStream> {
        gs::grpc_open_client_stream(conn, service, method, md, timeout_ms)
    }

    /// Send one framed payload message on an open client/bidi stream.
    // !caps: (!io !actors)
    pub fn grpc_client_send(cs: GrpcClientStream, payload: String) -> bool {
        gs::grpc_client_send(cs, payload)
    }

    /// Half-close the client send side (END_STREAM) on an open client/bidi stream.
    // !caps: (!io !actors)
    pub fn grpc_client_close_send(cs: GrpcClientStream) -> bool {
        gs::grpc_client_close_send(cs)
    }

    /// Receive the next framed server message (or EOF/error) on an open client/bidi stream.
    // !caps: (!io !actors)
    pub fn grpc_client_recv(cs: GrpcClientStream) -> GrpcRecvItem {
        gs::grpc_client_recv(cs)
    }

    /// Receive the next framed server message (or EOF/error) within timeout-ms.
    // !caps: (!io !actors)
    pub fn grpc_client_recv_timeout(cs: GrpcClientStream, timeout_ms: i64) -> GrpcRecvItem {
        gs::grpc_client_recv_timeout(cs, timeout_ms)
    }

    /// Cancel an active client/bidi stream with HTTP/2 RST_STREAM(CANCEL).
    // !caps: !actors
    pub fn grpc_client_cancel(cs: GrpcClientStream) -> bool {
        gs::grpc_client_cancel(cs)
    }

    /// Await stream completion and return final gRPC status, message, trailers, and any unread messages.
    // !caps: (!io !actors)
    pub fn grpc_client_finish(cs: GrpcClientStream) -> GrpcStreamResponse {
        gs::grpc_client_finish(cs)
    }

    /// Rotate TLS sending keys on a streaming client connection.
    // !caps: !actors
    pub fn grpc_stream_rekey(conn: GrpcStreamConn, request_peer: bool) -> bool {
        gs::grpc_stream_rekey(conn, request_peer)
    }

    /// Gracefully close a streaming client connection.
    // !caps: (!io !actors !try)
    pub fn grpc_stream_close(conn: GrpcStreamConn) -> bool {
        gs::grpc_stream_close(conn)
    }

}

