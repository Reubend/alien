// [Alien pure view (rust) | 111 fns, 7 structs | 90 effectful]
// effects: spawn=6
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
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_http {
    // export: httpreq, httpsendfilereq, httpresp, httpstreamhandle, httpstreamdone, httphandlerout, httpserverhandle, httpstartopts, httpclientresp, tlsgatecmd, acr-http-start, acr-http-listen, acr-http-serve, acr-http-serve-multi, acr-http-stop, acr-http-port, acr-http-response, acr-http-json, acr-http-text, acr-http-stream-start, acr-http-stream-chunk, acr-http-stream-end, acr-http-send-file, acr-http-router, acr-http-router-typed, acr-http-route, acr-http-route-prefix, route, acr-http-request, acr-http-get, acr-http-post, acr-http-pool-start, acr-http-pool-request, acr-http-pool-stats, acr-http-pool-stop, httppoolcmd, httpssession, acr-https-serve, acr-https-serve-opts, acr-https-serve-routes, acr-https-serve-routes-opts, acr-https-fetch-pinned, acr-https-connect-pinned, acr-https-session-request, acr-https-session-close

    use acr_net as net;

    use acr_supervisor as sup;

    use acr_tls as tls;

    use acr_http_parse::*;

    use acr_http_client as hc;

    /// Commands to a connection's TLS stream gate, the only encrypter of streamed HTTPS records: Claim hands over the
    /// request's TLSConnection and head for one epoch, Write sends a chunk (or the terminator) of stream sid, Close
    /// ends the epoch. Claim and Close come only from the connection actor; each command gets one keyed reply.
    #[derive(Debug, Clone, PartialEq)]
    pub enum TlsGateCmd {
        TlsGateClaim(Pid<TlsGateAns>, i64, i64, tls::Tlsconnection, String, bool),
        TlsGateWrite(Pid<TlsGateAns>, i64, i64, String, bool),
        TlsGateClose(Pid<TlsGateAns>, i64, i64),
    }

    /// Gate replies: 'ok or 'fail for Claim and Write; for Close 'free (no stream, the connection's own state is
    /// current), 'done (finished: continue with conn) or 'abort (close without another record).
    #[derive(Debug, Clone, PartialEq)]
    pub enum TlsGateAns {
        TlsGateReply(Pid<TlsGateCmd>, i64, i64, Symbol, Option<tls::Tlsconnection>, bool),
    }

    /// A waited gate reply #(outcome conn ka); outcome is also 'gone (the gate is dead) or 'timeout.
    pub type GateRes = (Symbol, Option<tls::Tlsconnection>, bool);

    /// Mailbox protocol of a per-connection HTTP/HTTPS actor as the reaper sees it: the reaper only monitors and
    /// kills it, so it never sends a module message through this handle. The marker names that empty protocol and
    /// closes the reaper alias chain; no value of it is built or sent.
    #[derive(Debug, Clone, PartialEq)]
    pub enum HttpConnMsg {
        HttpConnUnmodelled,
    }

    /// Messages accepted by the HTTPS reaper: (list 'accept-fd client-fd), (list 'closed conn-pid), (list 'drained
    /// acceptor), (list 'drain n reply-to) and (list 'stop reply-to). The accept loop hands over a raw accepted
    /// socket; its TLS handshake runs inside the per-connection actor the reaper spawns.
    pub type HttpsReaperMsg = Vec<AlienVal<(Symbol, i64, Pid<HttpConnMsg>, Pid<sup::Supnotice>, sup::Suppid)>>;

    /// Messages accepted by the plain-HTTP connection reaper: a bare accepted client fd, or one of the
    /// list commands (list 'accept fd), (list 'closed conn-pid), (list 'drained acceptor), (list 'drain n reply-to)
    /// and (list 'stop reply-to). Typed senders build those commands with cons so the wire list keeps one
    /// closed-union element type.
    pub type HttpReaperMsg = AlienVal<(i64, Vec<AlienVal<(Symbol, i64, Pid<HttpConnMsg>, Pid<sup::Supnotice>, sup::Suppid)>>)>;

    /// The manager transfers idle sockets; callers perform all connect/write/read operations.
    #[derive(Debug, Clone, PartialEq)]
    pub enum HttpPoolCmd {
        HttpPoolCheckout(Pid<HttpPoolReply>, i64, String, i64),
        HttpPoolClaim(Pid<HttpPoolReply>, i64),
        HttpPoolRelease(Pid<HttpPoolReply>, i64),
        HttpPoolCheckin(Pid<HttpPoolReply>, i64, String, Option<i64>, bool, bool),
        HttpPoolStats(Pid<HttpPoolReply>, i64),
        HttpPoolStop(Pid<HttpPoolReply>, i64),
    }

    /// Re-export parsed client response record from acr_http_client.
    pub type HttpClientResp = hc::Httpclientresp;

    /// HTTP/1.1 request record passed to server handlers (HTTPS adds optional :tls-conn and gate bindings).
    pub type HttpReq = HashMap<Val, Val> /* record {:body: String, :fd: i64, :headers: Httpheaders, :keep-alive: bool, :method: String, :path: String, :query: String, :tls-conn?: tls::Tlsconnection, :tls-epoch?: i64, :tls-gate?: Pid<TlsGateCmd>, :tls-owner?: Pid<TlsGateAns>, :version: String, :write-timeout-ms: i64} */;

    /// Minimal request record accepted by acr-http-stream-start (satisfied by HttpReq, extended maps, and bare map).
    pub type HttpStreamReq = HashMap<Val, Val> /* record {:fd: i64, :keep-alive: bool, :method: String, :tls-conn?: tls::Tlsconnection, :tls-epoch?: i64, :tls-gate?: Pid<TlsGateCmd>, :tls-owner?: Pid<TlsGateAns>, :version: String, :write-timeout-ms: i64} open */;

    /// Minimal request record accepted by acr-http-send-file (satisfied by HttpReq and lightweight test maps).
    pub type HttpSendFileReq = HashMap<Val, Val> /* record {:fd?: i64, :keep-alive?: bool, :method: String, :tls-conn?: tls::Tlsconnection, :write-timeout-ms?: i64} open */;

    /// Buffered HTTP/1.1 response record built by acr-http-response / acr-http-json / acr-http-text.
    pub type HttpResp = HashMap<Val, Val> /* record {:body: String, :headers: Httprespheaders, :status: i64} */;

    /// Active chunked/SSE stream handle returned by acr-http-stream-start.
    pub type HttpStreamHandle = HashMap<Val, Val> /* record {:fd: i64, :keep-alive: bool, :no-body: bool, :ok: bool, :raw: bool, :timeout-ms: i64, :tls-fd?: i64, :tls-gate?: Pid<TlsGateCmd>, :tls-sid?: i64, :tls-starter?: Pid<TlsGateAns>} */;

    /// Stream completion marker returned by acr-http-stream-end and zero-copy acr-http-send-file.
    pub type HttpStreamDone = HashMap<Val, Val> /* record {:keep-alive: bool, :ok: bool, :streamed: bool} */;

    /// Handler return union: either a buffered HttpResp or an HttpStreamDone completion marker.
    pub type HttpHandlerOut = AlienVal<(HttpResp, HttpStreamDone)>;

    /// Running HTTP/HTTPS server handle returned by acr-http-start and acr-https-serve*.
    pub type HttpServerHandle = HashMap<Val, Val> /* record {:acceptors?: i64, :lfd: i64, :listeners?: Vec<i64>, :port: i64, :reaper: AlienVal<(Pid<HttpReaperMsg>, Pid<HttpsReaperMsg>)>, :sup: Pid<sup::Supctl>} */;

    /// Optional server startup configuration record accepted by acr-http-start and acr-https-serve-opts.
    pub type HttpStartOpts = HashMap<Val, Val> /* record {:accept-poll-ms?: i64, :acceptors?: i64, :handshake-timeout-ms?: i64, :max-body-bytes?: i64, :max-header-bytes?: i64, :max-keep-alive-requests?: i64, :read-timeout-ms?: i64, :reuseport?: bool, :tls-session-tickets?: bool, :write-timeout-ms?: i64} open */;

    /// Replies are correlated with the pool PID so independent pools can share a caller mailbox.
    #[derive(Debug, Clone, PartialEq)]
    pub enum HttpPoolReply {
        HttpPoolSocket(Pid<HttpPoolCmd>, i64, i64, Option<i64>),
        HttpPoolReturned(Pid<HttpPoolCmd>, i64),
        HttpPoolCounts(Pid<HttpPoolCmd>, i64, HashMap<Symbol, i64>),
        HttpPoolStopped(Pid<HttpPoolCmd>, i64),
    }

    /// Persistent keep-alive pinned HTTPS client session (thread latest returned value per request).
    pub struct HttpsSession {
        pub conn: tls::Tlsconnection,
        pub host: String,
        pub port: i64,
        pub buf: String,
    }

    pub fn make_httpssession(conn: tls::Tlsconnection, host: String, port: i64, buf: String) -> HttpsSession {
        HttpsSession { conn, host, port, buf }
    }

    /// Extract the underlying raw TCP file descriptor from an opaque TLSConnection without touching acr_tls.
    /// The pattern lists every TLSConnection field (fd first, then keys, sequences, traffic secrets, KeyUpdate flag).
    // local
    fn tls_conn_fd(conn: tls::Tlsconnection) -> i64 {
        let __xar_m = conn;
        if false {
            fd
        } else {
            None
        }
    }

    /// Builds an HTTP response record with :status, :headers, and :body fields.
    pub fn acr_http_response(status: i64, headers: Option<Httprespheaders>, body: String) -> HttpResp {
        HashMap::from([
            (sym(":status"), status),
            (sym(":headers"), (if headers.is_none() { HashMap::new() } else { headers })),
            (sym(":body"), (if stringp(body) { body } else { "" }))
        ])
    }

    /// Builds a JSON HTTP response with Content-Type: application/json; charset=utf-8.
    pub fn acr_http_json(status: i64, body: String) -> HttpResp {
        acr_http_response(status, HashMap::from([("content-type", "application/json; charset=utf-8")]), body)
    }

    /// Builds a plain-text HTTP response with Content-Type: text/plain; charset=utf-8.
    pub fn acr_http_text(status: i64, body: String) -> HttpResp {
        acr_http_response(status, HashMap::from([("content-type", "text/plain; charset=utf-8")]), body)
    }

    /// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_tcp_read) fd max-bytes timeout-ms).
    // local
    // !caps: !io
    fn __acr_rt_tcp_read(fd: i64, max_bytes: i64, timeout_ms: i64) -> Option<String> {
        let _t = sys_time_ns();
        if ((_t == 0) || (fd < 0) || (max_bytes < 0) || (timeout_ms < -1)) {
            None
        } else {
            ""
        }
    }

    /// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_tcp_write) fd data timeout-ms).
    // local
    // !caps: !io
    fn __acr_rt_tcp_write(fd: i64, data: String, timeout_ms: i64) -> Option<i64> {
        let _t = sys_time_ns();
        if ((_t == 0) || (fd < 0) || (!stringp(data)) || (timeout_ms < -1)) {
            None
        } else {
            0
        }
    }

    /// Writes an already framed response, checking that no partial write is reported as success.
    // local
    // !caps: !io
    fn write_http_wire(fd: i64, wire: String, timeout_ms: i64) -> bool {
        let __xar_t18_tmp697 = __acr_rt_tcp_write(fd, wire, timeout_ms);
        if (__xar_t18_tmp697).is_none() {
            None
        } else {
            let nw = __xar_t18_tmp697;
            (nw == wire.len())
        }
    }

    /// Serializes and writes a complete non-chunked HTTP/1.1 response from pre-extracted fields.
    // local
    // !caps: !io
    fn write_http_response_parts(fd: i64, status: i64, hdrs: Httprespheaders, body: String, keep_alive: bool, timeout_ms: i64, head_p: bool) -> bool {
        write_http_wire(fd, format_http_response_parts(status, hdrs, body, keep_alive, head_p), timeout_ms)
    }

    /// Serializes and writes a complete non-chunked HTTP/1.1 response to fd in a single write.
    // local
    // !caps: !io
    fn write_http_response(fd: i64, resp: HttpResp, keep_alive: bool, timeout_ms: i64, head_p: bool) -> bool {
        let __xar_t18_tmp697 = resp;
        if (true &&
            ((__xar_t18_tmp697).contains_key(&(sym(":status")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":headers")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":body"))))) {
            let status = ((__xar_t18_tmp697).get(&(sym(":status"))).cloned()).expect("record key present");
            let hdrs = ((__xar_t18_tmp697).get(&(sym(":headers"))).cloned()).expect("record key present");
            let body = ((__xar_t18_tmp697).get(&(sym(":body"))).cloned()).expect("record key present");
            write_http_response_parts(fd, status, hdrs, body, keep_alive, timeout_ms, head_p)
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Serializes and writes a complete non-chunked HTTP/1.1 response over TLS 1.3 from pre-extracted fields.
    // local
    // !caps: !io
    fn tls_write_http_response_parts(conn: tls::Tlsconnection, status: i64, hdrs: Httprespheaders, body: String, keep_alive: bool, head_p: bool) -> Option<tls::Tlsconnection> {
        let wire = format_http_response_parts(status, hdrs, body, keep_alive, head_p);
        tls::acr_tls_write(conn, wire)
    }

    /// Serializes and writes a complete non-chunked HTTP/1.1 response over TLS 1.3, returning updated TLSConnection or nil.
    // local
    // !caps: !io
    fn tls_write_http_response(conn: tls::Tlsconnection, resp: HttpResp, keep_alive: bool, head_p: bool) -> Option<tls::Tlsconnection> {
        let __xar_t18_tmp697 = resp;
        if (true &&
            ((__xar_t18_tmp697).contains_key(&(sym(":status")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":headers")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":body"))))) {
            let status = ((__xar_t18_tmp697).get(&(sym(":status"))).cloned()).expect("record key present");
            let hdrs = ((__xar_t18_tmp697).get(&(sym(":headers"))).cloned()).expect("record key present");
            let body = ((__xar_t18_tmp697).get(&(sym(":body"))).cloned()).expect("record key present");
            tls_write_http_response_parts(conn, status, hdrs, body, keep_alive, head_p)
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p): whether a
    /// local pid names a live actor, with no monitor, spawn or allocation. Calls (self) so stock -O2 leaf inlining
    /// never eliminates the direct call site.
    // local
    // !caps: !actors
    fn __acr_rt_pid_alive<M>(p: Pid<M>) -> bool {
        let _s = self_();
        if al_eq(p, _s) {
            true
        } else {
            pidp(p)
        }
    }

    /// Connection-scoped TLS stream gate. Holding the stream's TLSConnection here, not as a marker in the handler's
    /// mailbox, means no drain (recv, recv-timeout, wildcard recv-match) or ALIEN_ACR_MAX_MBOX can hide a hand-off:
    /// one Claim per epoch, and Close tells the connection actor whether its own state is still current.
    /// st: 'idle, 'open (streaming), 'done (conn kept for Close) or 'dead; used: some stream was ever granted.
    // local
    // !caps: (!io !actors)
    fn tls_gate_loop(owner: Pid<TlsGateAns>, epoch: i64, st: Symbol, conn: Option<tls::Tlsconnection>, ka: bool, used: bool) -> Symbol {
        let me: Pid<TlsGateCmd> = self_();
        if (!al_truthy(&(__acr_rt_pid_alive(owner)))) {
            tls_gate_owner_down(me, used)
        } else {
            let __xar_msg = recv(); // recv-match
            if matches!(__xar_msg, acr_http::TlsGateCmd::TlsGateClaim(..)) {
                let r = __xar_msg.reply_to;
                let e = __xar_msg.epoch;
                let n = __xar_msg.nonce;
                let c = __xar_msg.conn;
                let wire = __xar_msg.wire;
                let k = __xar_msg.ka;
                if (al_eq(st, sym("idle")) && (e == epoch) && (r == owner)) {
                    let c2 = tls::acr_tls_write(c, wire);
                    send(
                        r,
                        acr_http::TlsGateAns::TlsGateReply(
                            me,
                            e,
                            n,
                            (if c2.is_none() { sym("fail") } else { sym("ok") }),
                            None,
                            None
                        )
                    );
                    tls_gate_loop(owner, epoch, (if c2.is_none() { sym("dead") } else { sym("open") }), c2, k, true)
                } else {
                    send(r, acr_http::TlsGateAns::TlsGateReply(me, e, n, sym("fail"), None, None));
                    tls_gate_loop(owner, epoch, st, conn, ka, used)
                }
            } else if matches!(__xar_msg, acr_http::TlsGateCmd::TlsGateWrite(..)) {
                let r = __xar_msg.reply_to;
                let sid = __xar_msg.sid;
                let n = __xar_msg.nonce;
                let wire = __xar_msg.wire;
                let fin = __xar_msg.finish;
                if (al_eq(st, sym("open")) && (sid == epoch) && (!conn.is_none())) {
                    let c2 = (if (wire.len() == 0) { conn } else { tls::acr_tls_write(conn, wire) });
                    send(
                        r,
                        acr_http::TlsGateAns::TlsGateReply(
                            me,
                            sid,
                            n,
                            (if c2.is_none() { sym("fail") } else { sym("ok") }),
                            None,
                            None
                        )
                    );
                    tls_gate_loop(owner, epoch, (if c2.is_none() { sym("dead") } else { (if al_truthy(&(fin)) { sym("done") } else { sym("open") }) }), c2, ka, used)
                } else {
                    send(r, acr_http::TlsGateAns::TlsGateReply(me, sid, n, sym("fail"), None, None));
                    tls_gate_loop(owner, epoch, st, conn, ka, used)
                }
            } else if matches!(__xar_msg, acr_http::TlsGateCmd::TlsGateClose(..)) {
                let r = __xar_msg.reply_to;
                let e = __xar_msg.epoch;
                let n = __xar_msg.nonce;
                if (!((r == owner) && (e == epoch))) {
                    send(r, acr_http::TlsGateAns::TlsGateReply(me, e, n, sym("abort"), None, None));
                    tls_gate_loop(owner, epoch, st, conn, ka, used)
                } else if al_eq(st, sym("idle")) {
                    send(r, acr_http::TlsGateAns::TlsGateReply(me, e, n, sym("free"), None, None));
                    tls_gate_loop(owner, al_wrap((epoch + 1)), sym("idle"), None, None, used)
                } else if al_eq(st, sym("done")) {
                    send(r, acr_http::TlsGateAns::TlsGateReply(me, e, n, sym("done"), conn, ka));
                    tls_gate_loop(owner, al_wrap((epoch + 1)), sym("idle"), None, None, used)
                } else {
                    send(r, acr_http::TlsGateAns::TlsGateReply(me, e, n, sym("abort"), None, None));
                    tls_gate_loop(owner, epoch, sym("dead"), None, None, used)
                }
            } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
                (|p| (p == owner))(head(tail(__xar_msg)))) {
                let p = head(tail(__xar_msg));
                tls_gate_owner_down(me, used)
            } else {
                tls_gate_loop(owner, epoch, st, conn, ka, used)
            }
        }
    }

    /// The gate's connection actor exited: a gate that never streamed exits at once (no producer can hold one of
    /// its handles); one that streamed lingers 500 ms first.
    // local
    // !caps: (!io !actors)
    fn tls_gate_owner_down(me: Pid<TlsGateCmd>, used: bool) -> Symbol {
        if al_truthy(&(used)) {
            tls_gate_linger(me, al_wrap((sys_time_ns() + 500000000)))
        } else {
            sym("owner-down")
        }
    }

    /// Linger until deadline-ns, failing every command (queued ones first) so a late producer returns at once; the
    /// deadline is checked before each receive, so continuous producer traffic cannot extend it. Later callers find
    /// the gate dead through the runtime's liveness check.
    // local
    // !caps: (!io !actors)
    fn tls_gate_linger(me: Pid<TlsGateCmd>, deadline_ns: i64) -> Symbol {
        let left_ms = al_wrap(al_div(al_wrap((deadline_ns - sys_time_ns())), 1000000));
        if (left_ms <= 0) {
            sym("owner-down")
        } else {
            let __xar_msg = recv_timeout(left_ms); // recv-match
            match __xar_msg {
                None => {
                    sym("owner-down")
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_http::TlsGateCmd::TlsGateWrite(r, sid, n, _w, _f) => {
                            send(r, acr_http::TlsGateAns::TlsGateReply(me, sid, n, sym("fail"), None, None));
                            tls_gate_linger(me, deadline_ns)
                        }
                        acr_http::TlsGateCmd::TlsGateClaim(r, e, n, _c, _w, _k) => {
                            send(r, acr_http::TlsGateAns::TlsGateReply(me, e, n, sym("fail"), None, None));
                            tls_gate_linger(me, deadline_ns)
                        }
                        acr_http::TlsGateCmd::TlsGateClose(r, e, n) => {
                            send(r, acr_http::TlsGateAns::TlsGateReply(me, e, n, sym("abort"), None, None));
                            tls_gate_linger(me, deadline_ns)
                        }
                        _ => {
                            tls_gate_linger(me, deadline_ns)
                        }
                    }
                }
            }
        }
    }

    /// Spawn the gate for connection actor owner; it exits with owner (after the grace period if it streamed).
    // local
    // !caps: (!io !actors)
    fn tls_gate_spawn(owner: Pid<TlsGateAns>) -> Pid<TlsGateCmd> {
        spawn(
            (|| {
                monitor(owner);
                tls_gate_loop(owner, 1, sym("idle"), None, None, None)
            }),
            None
        )
    }

    /// Build a GateRes; the typed signature carries the tuple type out of recv-match clauses.
    // local
    fn gate_res(outcome: Symbol, conn: Option<tls::Tlsconnection>, ka: bool) -> GateRes {
        vec![outcome, conn, ka]
    }

    /// Wait for the gate's reply to (key, nonce) without monitoring it: after each silent slice (doubling to 1 s) ask
    /// the runtime whether the gate still lives. Returns the reply, 'gone (gate dead) or 'timeout at deadline-ns.
    // local
    // !caps: (!io !actors)
    fn tls_gate_await(gate: Pid<TlsGateCmd>, key: i64, nonce: i64, slice_ms: i64, deadline_ns: i64) -> GateRes {
        let left_ms = al_wrap(al_div(al_wrap((deadline_ns - sys_time_ns())), 1000000));
        let last = (left_ms <= slice_ms);
        let wait_ms = (if (!al_truthy(&(last))) { slice_ms } else { (if (left_ms > 0) { left_ms } else { 0 }) });
        let res: GateRes = {
            let __xar_msg = recv_timeout(wait_ms); // recv-match
            match __xar_msg {
                None => {
                    gate_res((if al_truthy(&(last)) { sym("timeout") } else { sym("slow") }), None, None)
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_http::TlsGateAns::TlsGateReply(from, k, n, outcome, conn, ka) if ((from == gate) && (k == key) && (n == nonce)) => {
                            gate_res(outcome, conn, ka)
                        }
                        _ => None
                    }
                }
            }
        };
        if (!(al_eq(al_at(res, 0), sym("slow")))) {
            res
        } else if al_truthy(&(__acr_rt_pid_alive(gate))) {
            tls_gate_await(gate, key, nonce, (if (slice_ms < 500) { al_wrap((slice_ms * 2)) } else { 1000 }), deadline_ns)
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    gate_res(sym("gone"), None, None)
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_http::TlsGateAns::TlsGateReply(from, k, n, outcome, conn, ka) if ((from == gate) && (k == key) && (n == nonce)) => {
                            gate_res(outcome, conn, ka)
                        }
                        _ => None
                    }
                }
            }
        }
    }

    /// Send cmd, keyed by key and nonce, to gate and wait up to wait-ms (1 ms to one day) for its reply; a gate that
    /// already exited answers 'gone at once. A timeout aborts the connection by closing raw-fd, which fails any
    /// blocked gate write at once, then collects that late reply.
    // local
    // !caps: (!io !actors)
    fn tls_gate_request(gate: Pid<TlsGateCmd>, cmd: TlsGateCmd, key: i64, nonce: i64, wait_ms: i64, raw_fd: i64) -> GateRes {
        if (!al_truthy(&(__acr_rt_pid_alive(gate)))) {
            gate_res(sym("gone"), None, None)
        } else {
            let ms = (if (wait_ms > 86400000) { 86400000 } else { (if (wait_ms < 1) { 1 } else { wait_ms }) });
            let _s = send(gate, cmd);
            let res = tls_gate_await(gate, key, nonce, 1, al_wrap((sys_time_ns() + al_wrap((ms * 1000000)))));
            if al_eq(al_at(res, 0), sym("timeout")) {
                net::acr_tcp_close(raw_fd);
                tls_gate_await(gate, key, nonce, 1, al_wrap((sys_time_ns() + 1000000000)));
                res
            } else {
                res
            }
        }
    }

    /// Write one chunk (finish nil) or the terminator (finish t) of HTTPS stream st through its gate, from the
    /// connection actor or any other actor, returning whether the gate encrypted and sent it.
    // local
    // !caps: (!io !actors)
    fn tls_gate_call(st: HttpStreamHandle, wire: String, finish: bool) -> bool {
        let __xar_t18_tmp697 = st;
        if (true &&
            ((__xar_t18_tmp697).contains_key(&(sym(":tls-gate")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":tls-sid")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":tls-fd")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":timeout-ms"))))) {
            let gate = ((__xar_t18_tmp697).get(&(sym(":tls-gate"))).cloned()).expect("record key present");
            let sid = ((__xar_t18_tmp697).get(&(sym(":tls-sid"))).cloned()).expect("record key present");
            let raw_fd = ((__xar_t18_tmp697).get(&(sym(":tls-fd"))).cloned()).expect("record key present");
            let tmo = ((__xar_t18_tmp697).get(&(sym(":timeout-ms"))).cloned()).expect("record key present");
            let me: Pid<TlsGateAns> = self_();
            let nonce = sys_time_ns();
            let res = tls_gate_request(gate, acr_http::TlsGateCmd::TlsGateWrite(me, sid, nonce, wire, finish), sid, nonce, (if (tmo > 0) { tmo } else { 15000 }), raw_fd);
            al_eq(al_at(res, 0), sym("ok"))
        } else {
            None
        }
    }

    /// Start a chunked/SSE response, or a header-only response when the method or status forbids a body.
    /// Handler framing fields are replaced; an informational status never keeps the connection alive. Over HTTPS
    /// only the connection actor may start, with the unmodified current request record (anything else is refused
    /// without writing); its TLS gate grants one stream per request, whose handle any actor may write and end.
    /// RFC 9112 Section 6.1: an HTTP/1.0 request never gets Transfer-Encoding, so its body streams raw and the
    /// connection closes to delimit it (:raw), while HTTP/1.1 keeps chunked framing.
    // !caps: (!io !actors)
    pub fn acr_http_stream_start<K, U>(rq: HttpStreamReq, status0: i64, headers: Option<HashMap<K, U>>) -> HttpStreamHandle {
        let __xar_t18_tmp697 = rq;
        if (true &&
            ((__xar_t18_tmp697).contains_key(&(sym(":fd")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":method")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":version")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":keep-alive")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":write-timeout-ms"))))) {
            let fd = ((__xar_t18_tmp697).get(&(sym(":fd"))).cloned()).expect("record key present");
            let method = ((__xar_t18_tmp697).get(&(sym(":method"))).cloned()).expect("record key present");
            let version = ((__xar_t18_tmp697).get(&(sym(":version"))).cloned()).expect("record key present");
            let req_ka = ((__xar_t18_tmp697).get(&(sym(":keep-alive"))).cloned()).expect("record key present");
            let tmo = ((__xar_t18_tmp697).get(&(sym(":write-timeout-ms"))).cloned()).expect("record key present");
            let status = valid_http_status(status0);
            let no_body = al_or(status_no_body_p(status), || (method == "HEAD"));
            let raw = ((!al_truthy(&(no_body))) && (version == "HTTP/1.0"));
            let ka = (if al_truthy(&(status_interim_p(status))) { None } else { req_ka });
            let hdrs = (if headers.is_none() { HashMap::new() } else { headers });
            let ka_eff = if al_truthy(&(ka)) {
                ((!al_truthy(&(raw))) && (!al_truthy(&(headers_closes_conn_p(hdrs)))))
            } else {
                None
            };
            let wire = stream_head_wire(status, hdrs, no_body, raw, ka_eff);
            let __xar_t18_tmp697_2 = rq;
            if (true &&
                ((__xar_t18_tmp697_2).contains_key(&(sym(":tls-conn")))) &&
                ((__xar_t18_tmp697_2).contains_key(&(sym(":tls-owner")))) &&
                ((__xar_t18_tmp697_2).contains_key(&(sym(":tls-gate")))) &&
                ((__xar_t18_tmp697_2).contains_key(&(sym(":tls-epoch"))))) {
                let tls_conn = ((__xar_t18_tmp697_2).get(&(sym(":tls-conn"))).cloned()).expect("record key present");
                let owner = ((__xar_t18_tmp697_2).get(&(sym(":tls-owner"))).cloned()).expect("record key present");
                let gate = ((__xar_t18_tmp697_2).get(&(sym(":tls-gate"))).cloned()).expect("record key present");
                let epoch = ((__xar_t18_tmp697_2).get(&(sym(":tls-epoch"))).cloned()).expect("record key present");
                let me: Pid<TlsGateAns> = self_();
                if (me == owner) {
                    let raw_fd = tls_conn_fd(tls_conn);
                    let nonce = sys_time_ns();
                    let res = tls_gate_request(gate, acr_http::TlsGateCmd::TlsGateClaim(me, epoch, nonce, tls_conn, wire, ka_eff), epoch, nonce, (if (tmo > 0) { tmo } else { 15000 }), raw_fd);
                    HashMap::from([
                        (sym(":fd"), fd),
                        (sym(":keep-alive"), ka_eff),
                        (sym(":timeout-ms"), tmo),
                        (sym(":ok"), al_eq(al_at(res, 0), sym("ok"))),
                        (sym(":no-body"), no_body),
                        (sym(":raw"), raw),
                        (sym(":tls-gate"), gate),
                        (sym(":tls-sid"), epoch),
                        (sym(":tls-fd"), raw_fd),
                        (sym(":tls-starter"), me)
                    ])
                } else {
                    HashMap::from([
                        (sym(":fd"), fd),
                        (sym(":keep-alive"), None),
                        (sym(":timeout-ms"), tmo),
                        (sym(":ok"), None),
                        (sym(":no-body"), no_body),
                        (sym(":raw"), None)
                    ])
                }
            } else if (true && ((__xar_t18_tmp697_2).contains_key(&(sym(":tls-conn"))))) {
                HashMap::from([
                    (sym(":fd"), fd),
                    (sym(":keep-alive"), None),
                    (sym(":timeout-ms"), tmo),
                    (sym(":ok"), None),
                    (sym(":no-body"), no_body),
                    (sym(":raw"), None)
                ])
            } else {
                let ok = {
                    let __xar_t18_tmp697_3 = net::acr_tcp_write_opt(fd, wire, tmo);
                    if (__xar_t18_tmp697_3).is_none() {
                        None
                    } else {
                        let nw = __xar_t18_tmp697_3;
                        (nw == wire.len())
                    }
                };
                HashMap::from([
                    (sym(":fd"), fd),
                    (sym(":keep-alive"), ka_eff),
                    (sym(":timeout-ms"), tmo),
                    (sym(":ok"), ok),
                    (sym(":no-body"), no_body),
                    (sym(":raw"), raw)
                ])
            }
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Writes one HTTP/1.1 chunked transfer-encoding frame (raw bytes for an HTTP/1.0 :raw stream) to stream
    /// handle st (HTTP or HTTPS), returning t on success.
    // !caps: (!io !actors)
    pub fn acr_http_stream_chunk(st: HttpStreamHandle, data: String) -> bool {
        let __xar_t18_tmp697 = st;
        if (true &&
            ((__xar_t18_tmp697).contains_key(&(sym(":ok")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":no-body")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":fd")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":timeout-ms")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":raw"))))) {
            let ok = ((__xar_t18_tmp697).get(&(sym(":ok"))).cloned()).expect("record key present");
            let no_body = ((__xar_t18_tmp697).get(&(sym(":no-body"))).cloned()).expect("record key present");
            let fd = ((__xar_t18_tmp697).get(&(sym(":fd"))).cloned()).expect("record key present");
            let tmo = ((__xar_t18_tmp697).get(&(sym(":timeout-ms"))).cloned()).expect("record key present");
            let raw = ((__xar_t18_tmp697).get(&(sym(":raw"))).cloned()).expect("record key present");
            let gate = ((__xar_t18_tmp697).get(&(sym(":tls-gate"))).cloned());
            if (!al_truthy(&(ok))) {
                None
            } else if (al_truthy(&(no_body)) || (data.len() == 0)) {
                true
            } else {
                let frame = (if al_truthy(&(raw)) { data } else { concat(int_to_hex(data.len()), "\r\n", data, "\r\n") });
                let __xar_t18_tmp697_2 = gate;
                if (__xar_t18_tmp697_2).is_none() {
                    let __xar_t18_tmp697_3 = net::acr_tcp_write_opt(fd, frame, tmo);
                    if (__xar_t18_tmp697_3).is_none() {
                        None
                    } else {
                        let nw = __xar_t18_tmp697_3;
                        (nw == frame.len())
                    }
                } else {
                    tls_gate_call(st, frame, None)
                }
            }
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Finish a chunked stream (no terminator on header-only or HTTP/1.0 :raw responses, whose close ends the body),
    /// returning a streamed completion marker record handlers can return directly; HTTPS final state stays at the gate.
    // !caps: (!io !actors)
    pub fn acr_http_stream_end(st: HttpStreamHandle) -> HttpStreamDone {
        let __xar_t18_tmp697 = st;
        if (true &&
            ((__xar_t18_tmp697).contains_key(&(sym(":ok")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":keep-alive")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":no-body")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":raw")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":fd")))) &&
            ((__xar_t18_tmp697).contains_key(&(sym(":timeout-ms"))))) {
            let ok = ((__xar_t18_tmp697).get(&(sym(":ok"))).cloned()).expect("record key present");
            let ka = ((__xar_t18_tmp697).get(&(sym(":keep-alive"))).cloned()).expect("record key present");
            let no_body = ((__xar_t18_tmp697).get(&(sym(":no-body"))).cloned()).expect("record key present");
            let raw = ((__xar_t18_tmp697).get(&(sym(":raw"))).cloned()).expect("record key present");
            let fd = ((__xar_t18_tmp697).get(&(sym(":fd"))).cloned()).expect("record key present");
            let tmo = ((__xar_t18_tmp697).get(&(sym(":timeout-ms"))).cloned()).expect("record key present");
            let gate = ((__xar_t18_tmp697).get(&(sym(":tls-gate"))).cloned());
            if (!al_truthy(&(ok))) {
                HashMap::from([(sym(":streamed"), true), (sym(":keep-alive"), None), (sym(":ok"), None)])
            } else if (!gate.is_none()) {
                let wrote_ok = tls_gate_call(st, (if (al_truthy(&(no_body)) || al_truthy(&(raw))) { "" } else { "0\r\n\r\n" }), true);
                HashMap::from([
                    (sym(":streamed"), true),
                    (sym(":keep-alive"), (if al_truthy(&(wrote_ok)) { ka } else { None })),
                    (sym(":ok"), wrote_ok)
                ])
            } else if (al_truthy(&(no_body)) || al_truthy(&(raw))) {
                HashMap::from([(sym(":streamed"), true), (sym(":keep-alive"), ka), (sym(":ok"), true)])
            } else {
                let wrote_ok = {
                    let __xar_t18_tmp697_2 = net::acr_tcp_write_opt(fd, "0\r\n\r\n", tmo);
                    if (__xar_t18_tmp697_2).is_none() {
                        None
                    } else {
                        let nw = __xar_t18_tmp697_2;
                        (nw == 5)
                    }
                };
                HashMap::from([
                    (sym(":streamed"), true),
                    (sym(":keep-alive"), (if al_truthy(&(wrote_ok)) { ka } else { None })),
                    (sym(":ok"), wrote_ok)
                ])
            }
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Read path into a buffered HTTP response for HTTPS or fd-less requests, turning any read failure into 404.
    // local
    // !caps: (!fs-ro !try)
    fn send_file_read_fallback<K, U>(status: i64, hdrs: HashMap<K, U>, closes: bool, path: String) -> HttpHandlerOut {
        let rd = xa_try(
            (|| -> String {
                read_file(path)
            })
        );
        let hdrs_tls = copy_str_headers(
            hdrs,
            map_keys(hdrs),
            (if al_truthy(&(closes)) { HashMap::from([("connection", "close")]) } else { HashMap::new() })
        );
        if (vecp(rd) && al_eq(al_at(rd, 0), sym("ok")) && stringp(al_at(rd, 1))) {
            acr_http_response(status, hdrs_tls, al_at(rd, 1))
        } else {
            acr_http_text(404, "Not Found")
        }
    }

    /// Zero-copy send-file path for plain TCP: writes headers and file bytes directly to fd.
    // local
    // !caps: (!io !fs-ro !actors)
    fn send_file_zero_copy<K, U>(fd: i64, method: String, req_ka: bool, tmo: i64, status: i64, hdrs: HashMap<K, U>, closes: bool, path: String, size: i64) -> HttpHandlerOut {
        let bodyless = al_or(status_no_body_p(status), || (method == "HEAD"));
        let ka = (if al_truthy(&(status_interim_p(status))) { None } else { req_ka });
        let ka_eff = (if al_truthy(&(ka)) { (!al_truthy(&(closes))) } else { None });
        let ft = format_headers_tracked(
            hdrs,
            map_keys(hdrs),
            vec![format_status_line(status)],
            None,
            None,
            None,
            None,
            true,
            true
        );
        let h1 = al_at(ft, 0);
        let h2 = if al_truthy(&(status_no_body_p(status))) {
            h1
        } else {
            cons(concat("content-length: ", size.to_string(), "\r\n"), h1)
        };
        let h3 = cons(
            (if al_truthy(&(ka_eff)) { "connection: keep-alive\r\n" } else { "connection: close\r\n" }),
            h2
        );
        let wire = bytes_concat(reverse(cons("\r\n", h3)));
        let body_cnt = (if al_truthy(&(bodyless)) { 0 } else { size });
        if ((body_cnt + wire.len()) > 1152921504606846975) {
            acr_http_text(500, "Internal Server Error")
        } else {
            let __xar_t18_tmp697 = net::acr_net_sendfile_status(fd, wire, path, 0, body_cnt, tmo);
            if (__xar_t18_tmp697).is_none() {
                HashMap::from([(sym(":streamed"), true), (sym(":keep-alive"), None), (sym(":ok"), None)])
            } else {
                let nw = __xar_t18_tmp697;
                if (nw < 0) {
                    acr_http_text(404, "Not Found")
                } else {
                    let ok = (nw == al_wrap((wire.len() + body_cnt)));
                    HashMap::from([
                        (sym(":streamed"), true),
                        (sym(":keep-alive"), (if al_truthy(&(ok)) { ka_eff } else { None })),
                        (sym(":ok"), ok)
                    ])
                }
            }
        }
    }

    /// Serves regular file path as a complete response from inside a handler. Handler Content-Length,
    /// Transfer-Encoding and Connection entries are normalized (one canonical Connection: close is emitted
    /// if closing), on both transports. Over plain TCP (including HEAD/304) the runtime reopens path
    /// non-blocking and validates regular-file mode & size before writing headers + zero-copy body; over
    /// HTTPS the fallback catches open/read failures cleanly as 404. A missing, unreadable, or non-regular
    /// path (directory, FIFO, socket, device) yields a 404 response; a size beyond the fixnum range yields 500.
    // !caps: (!io !actors !fs-ro !try)
    pub fn acr_http_send_file<K, U>(rq: HttpSendFileReq, status0: i64, headers: Option<HashMap<K, U>>, path: String) -> HttpHandlerOut {
        let status = valid_http_status(status0);
        let st = sys_stat(path);
        let hdrs0 = (if headers.is_none() { HashMap::new() } else { headers });
        let closes = headers_closes_conn_p(hdrs0);
        let hdrs = strip_framing_loop(hdrs0, map_keys(hdrs0));
        if (st.is_none() || (!((nth(2, st) & 61440) == 32768))) {
            acr_http_text(404, "Not Found")
        } else if (head(st) > 1152921504606846975) {
            acr_http_text(500, "Internal Server Error")
        } else {
            let __xar_t18_tmp697 = rq;
            if (true && ((__xar_t18_tmp697).contains_key(&(sym(":tls-conn"))))) {
                send_file_read_fallback(status, hdrs, closes, path)
            } else if (true &&
                ((__xar_t18_tmp697).contains_key(&(sym(":fd")))) &&
                ((__xar_t18_tmp697).contains_key(&(sym(":method"))))) {
                let __xar_t18_tmp698 = if ((__xar_t18_tmp697).contains_key(&(sym(":keep-alive")))) {
                    ((__xar_t18_tmp697).get(&(sym(":keep-alive"))).cloned()).expect("record key present")
                } else {
                    None
                };
                let __xar_t18_tmp699 = if ((__xar_t18_tmp697).contains_key(&(sym(":write-timeout-ms")))) {
                    ((__xar_t18_tmp697).get(&(sym(":write-timeout-ms"))).cloned()).expect("record key present")
                } else {
                    15000
                };
                let fd = ((__xar_t18_tmp697).get(&(sym(":fd"))).cloned()).expect("record key present");
                let method = ((__xar_t18_tmp697).get(&(sym(":method"))).cloned()).expect("record key present");
                let req_ka = __xar_t18_tmp698;
                let tmo = __xar_t18_tmp699;
                send_file_zero_copy(fd, method, req_ka, tmo, status, hdrs, closes, path, head(st))
            } else {
                send_file_read_fallback(status, hdrs, closes, path)
            }
        }
    }

    /// Checks whether route method matches request method ("*" matches any method).
    // local
    fn route_method_ok_p(route_method: String, req_method: String) -> bool {
        ((route_method == "*") || (route_method == req_method))
    }

    /// One dispatch entry: its method ("*" matches any), match path, prefix flag and request handler.
    /// The !e parameter publishes the handler's capabilities, so dispatch needs no dynamic call.
    pub struct Route {
        pub method: String,
        pub path: String,
        pub prefix: bool,
        pub handler: Box<dyn Fn(HttpReq) -> HttpHandlerOut>,
    }

    pub fn make_route(method: String, path: String, prefix: bool, handler: Box<dyn Fn(HttpReq) -> HttpHandlerOut>) -> Route {
        Route { method, path, prefix, handler }
    }

    /// Builds an exact-path route for acr-http-router-typed ("*" as the method matches every method).
    // !caps: !e
    pub fn acr_http_route(method: String, path: String, handler: impl Fn(HttpReq) -> HttpHandlerOut) -> Route {
        make_route(method, path, None, handler)
    }

    /// Builds a prefix route matching every request path that starts with path.
    // !caps: !e
    pub fn acr_http_route_prefix(method: String, path: String, handler: impl Fn(HttpReq) -> HttpHandlerOut) -> Route {
        make_route(method, path, true, handler)
    }

    /// The rank lets earlier prefix and wildcard routes retain precedence over an exact hit.
    pub type ExactRoutes = HashMap<String, HashMap<String, i64>>;

    /// Index exact routes once, retaining the first declaration for each method/path pair.
    /// Two map levels avoid allocating a composite string at dispatch or conflating keys with spaces.
    // local
    // !caps: !e
    fn index_routes(routes: Vec<Route>, rank: i64, exact: ExactRoutes, dynamic: Vec<i64>) -> (ExactRoutes, Vec<i64>) {
        if routes.is_none() {
            cons(exact, reverse(dynamic))
        } else {
            let r = head(routes);
            let method = route_method(r);
            let path = route_path(r);
            if (al_truthy(&(route_prefix(r))) || (method == "*")) {
                index_routes(tail(routes), al_wrap((rank + 1)), exact, cons(rank, dynamic))
            } else {
                let paths = {
                    let __xar_t18_tmp697 = exact.get(method);
                    if (__xar_t18_tmp697).is_none() {
                        HashMap::new()
                    } else {
                        let old = __xar_t18_tmp697;
                        old
                    }
                };
                index_routes(tail(routes), al_wrap((rank + 1)), if paths.contains_key(path) {
                    exact
                } else {
                    map_put(exact, method, map_put(paths, path, rank))
                }, dynamic)
            }
        }
    }

    /// The request fields a router reads. A router checks only these: the route handler it calls checks the request
    /// as its own declaration demands, so a request is not checked twice on every call.
    pub type RouteReq = HashMap<Val, Val> /* record {:method: String, :path: String} open */;

    /// Only prefix or wildcard routes declared before an exact match can override it. The dead-branch union hands the
    /// request to the handler unchecked here (see RouteReq).
    // local
    // !caps: (!io !actors !e)
    fn route_dispatch_loop(routes: Vec<Route>, dynamic: Vec<i64>, req: RouteReq, method: String, path: String, exact: Option<i64>) -> HttpHandlerOut {
        if (dynamic.is_none() || ((!exact.is_none()) && (head(dynamic) >= exact))) {
            if exact.is_none() {
                acr_http_text(404, "Not Found")
            } else {
                (route_handler(al_at(routes, exact)))((if (0 == 1) { sym("req") } else { req }))
            }
        } else {
            let r = al_at(routes, head(dynamic));
            if (al_truthy(&(route_method_ok_p(route_method(r), method))) &&
                al_truthy(&(if al_truthy(&(route_prefix(r))) {
                    starts_with_p(path, route_path(r))
                } else {
                    (path == route_path(r))
                }))) {
                route_handler(r)((if (0 == 1) { sym("req") } else { req }))
            } else {
                route_dispatch_loop(routes, tail(dynamic), req, method, path, exact)
            }
        }
    }

    /// Builds a typed handler with constant-time exact lookup and declaration-order fallback. The closures declare no
    /// result type: each branch returns a route handler's HttpHandlerOut or a 404 HttpResp, so the result needs no
    /// second runtime check on every request, and they check only the RouteReq fields of the request.
    // !caps: (!io !actors !e)
    pub fn acr_http_router_typed(routes: Vec<Route>) -> impl Fn(HttpReq) -> HttpHandlerOut {
        if ((!routes.is_none()) && tail(routes).is_none() && (!al_truthy(&(route_prefix(head(routes)))))) {
            let r = head(routes);
            let method = http_intern_method(route_method(r));
            let path = route_path(r);
            let action = route_handler(r);
            let any_method = (method == "*");
            (|req: RouteReq| {
                let m = req.get(sym(":method"));
                let p = req.get(sym(":path"));
                if ((al_truthy(&(any_method)) || al_eq(method, m) || (method == m)) &&
                    (al_eq(path, p) || (path == p))) {
                    action((if (0 == 1) { sym("req") } else { req }))
                } else {
                    acr_http_text(404, "Not Found")
                }
            })
        } else {
            let table = index_routes(routes, 0, HashMap::new(), None);
            let exact = head(table);
            let dynamic = tail(table);
            let entries: Vec<Route> = apply(vec, routes);
            (|req: RouteReq| {
                let __xar_t18_tmp697 = req;
                if (mapp(__xar_t18_tmp697) &&
                    ((__xar_t18_tmp697).contains_key(&(sym(":method")))) &&
                    ((__xar_t18_tmp697).contains_key(&(sym(":path"))))) {
                    let method = ((__xar_t18_tmp697).get(&(sym(":method"))).cloned()).expect("record key present");
                    let path = ((__xar_t18_tmp697).get(&(sym(":path"))).cloned()).expect("record key present");
                    let hit = {
                        let __xar_t18_tmp697_2 = exact.get(method);
                        if (__xar_t18_tmp697_2).is_none() {
                            None
                        } else {
                            let by_path = __xar_t18_tmp697_2;
                            by_path.get(path)
                        }
                    };
                    route_dispatch_loop(entries, dynamic, req, method, path, hit)
                } else {
                    panic!("{}", "Match failure");
                }
            })
        }
    }

    /// Route table built from a legacy untyped route list: its handlers publish no effects, so the
    /// table is instantiated at !dyn and only the legacy adapter below pays for dynamic dispatch.
    pub type LegacyRoute = Route;

    /// Keeps a legacy route's method/path typed: a non-string field can never match a request.
    // local
    fn route_field_str<A>(field: A) -> String {
        if stringp(field) {
            field.to_string()
        } else {
            ""
        }
    }

    /// Coerce a runtime-checked map into HttpRespHeaders at the shallow container guard boundary.
    // local
    fn coerce_resp_hdrs(h: Httprespheaders) -> Httprespheaders {
        h
    }

    /// Normalize any map returned by an untyped/legacy handler into HttpHandlerOut (defaulting missing
    /// :headers to an empty map, dropping unknown extra keys, and ignoring a falsy :streamed nil).
    // local
    fn normalize_handler_map<V>(res: HashMap<Symbol, V>) -> HttpHandlerOut {
        if (res.contains_key(sym(":streamed")) && (!res.get(sym(":streamed")).is_none())) {
            HashMap::from([
                (sym(":streamed"), true),
                (sym(":keep-alive"), (res.contains_key(sym(":keep-alive")) && (!res.get(sym(":keep-alive")).is_none()))),
                (sym(":ok"), (if res.contains_key(sym(":ok")) { (!res.get(sym(":ok")).is_none()) } else { true }))
            ])
        } else {
            let s0 = (if res.contains_key(sym(":status")) { res.get(sym(":status")) } else { 200 });
            let status = (if (al_truthy(&(fixnump(s0))) && (s0 >= 100) && (s0 <= 999)) { s0 } else { 200 });
            let h0 = (if res.contains_key(sym(":headers")) { res.get(sym(":headers")) } else { None });
            let hdrs = (if mapp(h0) { coerce_resp_hdrs(h0) } else { HashMap::new() });
            let b0 = (if res.contains_key(sym(":body")) { res.get(sym(":body")) } else { "" });
            let body = (if stringp(b0) { b0 } else { "" });
            HashMap::from([(sym(":status"), status), (sym(":headers"), hdrs), (sym(":body"), body)])
        }
    }

    /// True when a legacy handler's map already is a normalized buffered response: exactly the three fields
    /// :status (a valid 3-digit fixnum), :headers (a map) and :body (a string), which normalize-handler-map copies unchanged.
    // local
    fn normalized_resp_p<V>(res: HashMap<Symbol, V>) -> bool {
        let st = res.get(sym(":status"));
        if (res.len() == 3) {
            if al_truthy(&(fixnump(st))) {
                (
                    (st >= 100) &&
                    ((st <= 999) && (mapp(res.get(sym(":headers"))) && stringp(res.get(sym(":body")))))
                )
            } else {
                None
            }
        } else {
            None
        }
    }

    /// Views a response map that normalized-resp-p accepted as an HttpResp; the parameter check proves the record.
    // local
    fn as_http_resp(r: HttpResp) -> HttpResp {
        r
    }

    /// Wrap an untyped legacy route handler in a closure whose return value is normalized to HttpHandlerOut.
    // local
    // !caps: !dyn
    fn wrap_legacy_handler<H>(handler: H) -> impl Fn(HttpReq) -> HttpHandlerOut {
        (|req| {
            let out = (if (0 == 1) { sym("fn") } else { handler })((if (0 == 1) { sym("req") } else { req }));
            let res = (if (0 == 1) { sym("res") } else { out });
            if (!mapp(res)) {
                acr_http_text(500, "Invalid Handler Response")
            } else if al_truthy(&(normalized_resp_p(res))) {
                out
            } else {
                normalize_handler_map(res)
            }
        })
    }

    /// Converts one legacy (method path handler) or ('prefix method path handler) list into a Route,
    /// normalizing a trailing-star pattern to a prefix match; nil for a malformed entry.
    // local
    // !caps: !dyn
    fn legacy_route<R>(route0: R) -> Option<LegacyRoute> {
        let route = (if (0 == 1) { sym("route") } else { route0 });
        if (!pairp(route)) {
            None
        } else if al_eq(head(route), sym("prefix")) {
            make_route(
                route_field_str(nth(1, route)),
                route_field_str(nth(2, route)),
                true,
                wrap_legacy_handler(nth(3, route))
            )
        } else {
            let pattern = route_field_str(nth(1, route));
            let n = pattern.len();
            if ((n > 0) && (al_at(pattern, al_wrap((n - 1))) == 42)) {
                make_route(
                    route_field_str(nth(0, route)),
                    (&pattern[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    true,
                    wrap_legacy_handler(nth(2, route))
                )
            } else {
                make_route(route_field_str(nth(0, route)), pattern, None, wrap_legacy_handler(nth(2, route)))
            }
        }
    }

    /// Builds the typed route table of a legacy route list, preserving declaration order and skipping malformed entries.
    // local
    // !caps: !dyn
    fn legacy_routes<R>(routes: Vec<R>, acc: Vec<LegacyRoute>) -> Vec<LegacyRoute> {
        if routes.is_none() {
            reverse(acc)
        } else {
            let rt = legacy_route(head(routes));
            legacy_routes(tail(routes), (if rt.is_none() { acc } else { cons(rt, acc) }))
        }
    }

    /// Dispatches a single exact 4..8B legacy route with direct closure call and zero-tag-check 32-bit path compares.
    // local
    // !caps: !dyn
    fn legacy_single_exact_4_8<H>(method: String, plen: i64, w0: i64, off1: i64, w1: i64, handler: H) -> impl Fn(HttpReq) -> HttpHandlerOut {
        (|req| {
            if (!mapp(req)) {
                acr_http_text(404, "Not Found")
            } else {
                let m = req.get(sym(":method"));
                let p = req.get(sym(":path"));
                if ((al_eq(method, m) || (method == m)) &&
                    stringp(p) &&
                    al_eq(p.len(), plen) &&
                    al_eq(bytes_u32_at(p, 0), w0) &&
                    al_eq(bytes_u32_at(p, off1), w1)) {
                    let out = (if (0 == 1) { sym("fn") } else { handler })((if (0 == 1) { sym("req") } else { req }));
                    let res = (if (0 == 1) { sym("res") } else { out });
                    if (!mapp(res)) {
                        acr_http_text(500, "Invalid Handler Response")
                    } else if (al_eq(res.len(), 3) &&
                        al_truthy(&({
                            let st = res.get(sym(":status"));
                            (if al_truthy(&(fixnump(st))) { ((st >= 100) && (st <= 999)) } else { None })
                        })) &&
                        mapp(res.get(sym(":headers"))) &&
                        stringp(res.get(sym(":body")))) {
                        out
                    } else {
                        normalize_handler_map(res)
                    }
                } else {
                    acr_http_text(404, "Not Found")
                }
            }
        })
    }

    /// Dispatches a single exact legacy route in one fused closure: specializes exact-method 4..8B paths into a
    /// typed-capture direct-call closure and keeps a compact fused closure for wildcard or non-4..8B paths.
    // local
    // !caps: !dyn
    fn legacy_single_exact_router<H>(method0: String, path: String, handler: H) -> impl Fn(HttpReq) -> HttpHandlerOut {
        let method = http_intern_method(method0);
        let any_method = (method == "*");
        let plen = path.len();
        if ((!al_truthy(&(any_method))) && (plen >= 4) && (plen <= 8)) {
            legacy_single_exact_4_8(method, plen, bytes_u32_at(path, 0), al_wrap((plen - 4)), bytes_u32_at(path, al_wrap((plen - 4))), handler)
        } else {
            (|req| {
                if (!mapp(req)) {
                    acr_http_text(404, "Not Found")
                } else {
                    let m = req.get(sym(":method"));
                    let p = req.get(sym(":path"));
                    if ((al_truthy(&(any_method)) || al_eq(method, m) || (method == m)) &&
                        stringp(p) &&
                        (al_eq(path, p) || (path == p))) {
                        let out = (if (0 == 1) { sym("fn") } else { handler })((if (0 == 1) { sym("req") } else { req }));
                        let res = (if (0 == 1) { sym("res") } else { out });
                        if (!mapp(res)) {
                            acr_http_text(500, "Invalid Handler Response")
                        } else if al_truthy(&(normalized_resp_p(res))) {
                            out
                        } else {
                            normalize_handler_map(res)
                        }
                    } else {
                        acr_http_text(404, "Not Found")
                    }
                }
            })
        }
    }

    /// Builds an HTTP request handler closure dispatching exact and prefix routes with 404 fallback.
    /// Legacy route lists carry untyped handlers, so their effects stay dynamic; acr-http-router-typed takes static tables.
    // !caps: (!io !actors !dyn)
    pub fn acr_http_router<R>(routes: Vec<R>) -> impl Fn(HttpReq) -> HttpHandlerOut {
        if ((!routes.is_none()) && tail(routes).is_none()) {
            let r0 = (if (0 == 1) { sym("route") } else { head(routes) });
            if (pairp(r0) && (!(al_eq(head(r0), sym("prefix"))))) {
                let pat = route_field_str(nth(1, r0));
                let n = pat.len();
                if ((n > 0) && (al_at(pat, al_wrap((n - 1))) == 42)) {
                    acr_http_router_typed(legacy_routes(routes, None))
                } else {
                    legacy_single_exact_router(route_field_str(nth(0, r0)), pat, nth(2, r0))
                }
            } else {
                acr_http_router_typed(legacy_routes(routes, None))
            }
        } else {
            acr_http_router_typed(legacy_routes(routes, None))
        }
    }

    /// Invokes the handler on every request, including cache hits, and reports whether to read again. The request
    /// type q is the handler's own parameter type, so a request the parser just built reaches the handler without a
    /// second record check here; the handler checks it as its own declaration demands.
    // local
    // !caps: (!io !actors !e)
    fn serve_tcp_request<V, Q>(fd: i64, handler: impl Fn(Q) -> HashMap<Symbol, V>, req: Q, ka: bool, head_p: bool, wr_tmo: i64) -> bool {
        serve_response(fd, handler(req), ka, head_p, wr_tmo)
    }

    /// Writes one handler response and reports whether to read again.
    /// An informational response ends the connection: it cannot be followed by another final response.
    // local
    // !caps: !io
    fn serve_response<V>(fd: i64, resp: HashMap<Symbol, V>, ka: bool, head_p: bool, wr_tmo: i64) -> bool {
        if (!mapp(resp)) {
            write_http_response(fd, acr_http_text(500, "Invalid Handler Response"), None, wr_tmo, None);
            None
        } else if (resp.contains_key(sym(":streamed")) && (!resp.get(sym(":streamed")).is_none())) {
            if al_truthy(&(ka)) {
                (resp.contains_key(sym(":keep-alive")) && (!resp.get(sym(":keep-alive")).is_none()))
            } else {
                None
            }
        } else {
            let s0 = (if resp.contains_key(sym(":status")) { resp.get(sym(":status")) } else { 200 });
            let status = (if (al_truthy(&(fixnump(s0))) && (s0 >= 100) && (s0 <= 999)) { s0 } else { 200 });
            let line = (if (status == 200) { "HTTP/1.1 200 OK\r\n" } else { (if (status == 404) { "HTTP/1.1 404 Not Found\r\n" } else { None }) });
            let h0 = (if resp.contains_key(sym(":headers")) { resp.get(sym(":headers")) } else { None });
            let hdrs = (if mapp(h0) { coerce_resp_hdrs(h0) } else { HashMap::new() });
            let type_line = if ((!line.is_none()) && (hdrs.len() == 1)) {
                canonical_content_type_line(hdrs.get("content-type"))
            } else {
                None
            };
            let b0 = (if resp.contains_key(sym(":body")) { resp.get(sym(":body")) } else { "" });
            let body = (if stringp(b0) { b0 } else { "" });
            if ((!type_line.is_none()) && (!line.is_none())) {
                let conn = (if al_truthy(&(ka)) { "connection: keep-alive\r\n\r\n" } else { "connection: close\r\n\r\n" });
                let wire = format_simple_response(
                    line,
                    type_line,
                    conn,
                    (if al_truthy(&(head_p)) { "" } else { body }),
                    body.len(),
                    None
                );
                (if al_truthy(&(write_http_wire(fd, wire, wr_tmo))) { ka } else { None })
            } else {
                let keep = if al_truthy(&(ka)) {
                    ((!al_truthy(&(status_interim_p(status)))) && (!al_truthy(&(hdrs_closes_conn_p(hdrs)))))
                } else {
                    None
                };
                if al_truthy(&(write_http_response_parts(fd, status, hdrs, body, keep, wr_tmo, head_p))) {
                    keep
                } else {
                    None
                }
            }
        }
    }

    /// Last canonical keep-alive response on this connection: #(status body content-type wire wire-len head-p headers
    /// resp). Kept as a tuple so per-request slot-7 identity reads avoid a struct-accessor HttpResp record check.
    pub type WireCache = (i64, String, Option<String>, String, i64, bool, Option<Httprespheaders>, Option<HttpResp>);

    /// Start each connection with no response to reuse.
    // local
    fn empty_wire_cache() -> WireCache {
        vec![0, "", None, "", 0, None, None, None]
    }

    /// Inspect a fresh response header map only when it is not the cached single-entry map.
    // local
    fn repeat_content_type<H>(headers0: H, cache: WireCache) -> Option<String> {
        let headers = (if (0 == 1) { sym("headers") } else { headers0 });
        let ch = al_at(cache, 6);
        if ((!ch.is_none()) && al_eq(headers, ch)) {
            al_at(cache, 2)
        } else if (mapp(headers) && (headers.len() == 1)) {
            let ct = headers.get("content-type");
            if stringp(ct) {
                ct
            } else {
                None
            }
        } else {
            None
        }
    }

    /// Handle a response that missed the cached-response pointer hit in serve-keep-alive, conn-serve-exact, or conn-serve-memo.
    // local
    // !caps: !io
    fn serve_keep_alive_miss<V>(fd: i64, resp: HashMap<Symbol, V>, head_p: bool, wr_tmo: i64, cache: WireCache) -> Option<WireCache> {
        if ((!mapp(resp)) || (!resp.get(sym(":streamed")).is_none())) {
            if al_truthy(&(serve_response(fd, resp, true, head_p, wr_tmo))) {
                cache
            } else {
                None
            }
        } else {
            serve_fresh_keep_alive(fd, resp, head_p, wr_tmo, cache)
        }
    }

    /// Always run the handler. Reuse response framing when the handler returns the cached response object itself, or
    /// when status, body and content-type objects match, and both requests agree on HEAD. Returns the next cache, or
    /// nil to stop. Generic in the request type q for the reason given at serve-tcp-request; a missing field reads as
    /// nil, so each is looked up once.
    // local
    // !caps: (!io !actors !e)
    fn serve_keep_alive<V, Q>(fd: i64, handler: impl Fn(Q) -> HashMap<Symbol, V>, req: Q, head_p: bool, wr_tmo: i64, cache: WireCache) -> Option<WireCache> {
        let resp = handler(req);
        if (al_eq(resp, al_at(cache, 7)) && (!resp.is_none()) && al_eq(head_p, al_at(cache, 5))) {
            let __xar_t18_tmp697 = __acr_rt_tcp_write(fd, al_at(cache, 3), wr_tmo);
            if (__xar_t18_tmp697).is_none() {
                None
            } else {
                let nw = __xar_t18_tmp697;
                if (nw == al_at(cache, 4)) {
                    cache
                } else {
                    None
                }
            }
        } else {
            serve_keep_alive_miss(fd, resp, head_p, wr_tmo, cache)
        }
    }

    /// serve-keep-alive for a buffered response map that is not the cached response object.
    // local
    // !caps: !io
    fn serve_fresh_keep_alive<V>(fd: i64, resp: HashMap<Symbol, V>, head_p: bool, wr_tmo: i64, cache: WireCache) -> Option<WireCache> {
        let s0 = resp.get(sym(":status"));
        let status = (if (al_truthy(&(fixnump(s0))) && (s0 >= 100) && (s0 <= 999)) { s0 } else { 200 });
        let hdrs0 = resp.get(sym(":headers"));
        let b0 = resp.get(sym(":body"));
        let body0 = (if stringp(b0) { b0 } else { "" });
        let ct = repeat_content_type(hdrs0, cache);
        if ((!ct.is_none()) &&
            (status == al_at(cache, 0)) &&
            al_eq(body0, al_at(cache, 1)) &&
            al_eq(ct, al_at(cache, 2)) &&
            al_eq(head_p, al_at(cache, 5))) {
            let __xar_t18_tmp697 = __acr_rt_tcp_write(fd, al_at(cache, 3), wr_tmo);
            if (__xar_t18_tmp697).is_none() {
                None
            } else {
                let nw = __xar_t18_tmp697;
                if (nw == al_at(cache, 4)) {
                    cache
                } else {
                    None
                }
            }
        } else {
            let line = (if (status == 200) { "HTTP/1.1 200 OK\r\n" } else { (if (status == 404) { "HTTP/1.1 404 Not Found\r\n" } else { None }) });
            let type_line = (if ((!line.is_none()) && (!ct.is_none())) { canonical_content_type_line(ct) } else { None });
            if ((!line.is_none()) && (!type_line.is_none()) && stringp(ct)) {
                let wire = format_simple_response(
                    line,
                    type_line,
                    "connection: keep-alive\r\n\r\n",
                    (if al_truthy(&(head_p)) { "" } else { body0 }),
                    body0.len(),
                    None
                );
                if al_truthy(&(write_http_wire(fd, wire, wr_tmo))) {
                    vec![
                        (if (status == 200) { 200 } else { 404 }),
                        body0,
                        ct,
                        wire,
                        wire.len(),
                        head_p,
                        (if mapp(hdrs0) { coerce_resp_hdrs(hdrs0) } else { None }),
                        if al_truthy(&(normalized_resp_p(resp))) {
                            as_http_resp((if (0 == 1) { sym("resp") } else { resp }))
                        } else {
                            None
                        }
                    ]
                } else {
                    None
                }
            } else if al_truthy(&(serve_response(fd, resp, true, head_p, wr_tmo))) {
                cache
            } else {
                None
            }
        }
    }

    /// Inline 7-byte SWAR visible non-space ASCII test [33..126]: proves both RFC 9112 non-CTL and zero OWS in one check.
    // local
    fn vis_nosp_word7_p(w: i64) -> bool {
        let high = 36170086419038336;
        (
            ((w & high) == 0) &&
            (
                ((al_wrap(((w | high) - 9325100404908321)) & high) == high) &&
                ((al_wrap((w + 282578800148737)) & high) == 0)
            )
        )
    }

    /// Inline 7-byte SWAR visible ASCII test [32..126] (private to acr_http for closed-world inlining in memo-extract-slow).
    // local
    fn vis_word7_p(w: i64) -> bool {
        let high = 36170086419038336;
        (
            ((w & high) == 0) &&
            (
                ((al_wrap(((w | high) - 9042521604759584)) & high) == high) &&
                ((al_wrap((w + 282578800148737)) & high) == 0)
            )
        )
    }

    /// Serve the first single-header-delta request after try-delta-step succeeds, then enter the unpacked memo loop.
    // local
    // !caps: (!io !actors !e)
    fn conn_serve_delta_enter<V, U, R>(fd: i64, handler: impl Fn(HttpReq) -> HashMap<Symbol, V>, cfg: Httpcfg, rem_reqs: i64, nwire: String, nreq: HashMap<Symbol, U>, nhdrs: Httpheaders, memo: Deltamemo, head_p: bool, want: i64, rd_tmo: i64, wr_tmo: i64, cache: WireCache, cwire: String, cwlen: i64, cresp: R) -> Symbol {
        let resp = handler((if (0 == 1) { sym("req") } else { nreq }));
        let wlen = nwire.len();
        let suflen = al_at(memo, 3);
        let wel = al_wrap((wlen - suflen));
        let wtail7 = (if (wel >= 7) { bytes_u56_at(nwire, al_wrap((wel - 7))) } else { -1 });
        if ((!cresp.is_none()) && al_eq(resp, cresp)) {
            let __xar_t18_tmp697 = __acr_rt_tcp_write(fd, cwire, wr_tmo);
            if (__xar_t18_tmp697).is_none() {
                sym("done")
            } else {
                let nw = __xar_t18_tmp697;
                if (nw == cwlen) {
                    conn_serve_memo(fd, handler, cfg, al_wrap((rem_reqs - 1)), nwire, wlen, wtail7, nreq, nhdrs, al_at(memo, 0), al_at(memo, 1), al_at(memo, 2), suflen, al_at(memo, 4), head_p, want, rd_tmo, wr_tmo, cache, cwire, cwlen, cresp)
                } else {
                    sym("done")
                }
            }
        } else {
            let __xar_t18_tmp697 = serve_keep_alive_miss(fd, resp, head_p, wr_tmo, cache);
            if (__xar_t18_tmp697).is_none() {
                sym("done")
            } else {
                let nc = __xar_t18_tmp697;
                conn_serve_memo(fd, handler, cfg, al_wrap((rem_reqs - 1)), nwire, wlen, wtail7, nreq, nhdrs, al_at(memo, 0), al_at(memo, 1), al_at(memo, 2), suflen, al_at(memo, 4), head_p, want, rd_tmo, wr_tmo, nc, al_at(nc, 3), al_at(nc, 4), (if al_eq(head_p, al_at(nc, 5)) { al_at(nc, 7) } else { None }))
            }
        }
    }

    /// Cold fallback for conn-serve-memo when the inline 7-byte SWAR fast path sees OWS, obs-text, long values or CTLs.
    // local
    fn memo_extract_slow(chunk: String, vlo0: i64, nel: i64) -> Option<String> {
        let vl = al_wrap((nel - vlo0));
        if (!(al_truthy(&((if (vl <= 0) { true } else { (if ((vl >= 8) && (vl <= 14)) { if (al_truthy(&(vis_word7_p(bytes_u56_at(chunk, vlo0)))) &&
                al_truthy(&(vis_word7_p(bytes_u56_at(chunk, al_wrap((nel - 7))))))) {
            true
        } else {
            http_no_ctl_p(chunk, vlo0, nel)
        } } else { (if ((vl <= 7) && (nel >= 7) && al_truthy(&(vis_word7_p(bytes_u56_at(chunk, al_wrap((nel - 7))))))) { true } else { http_no_ctl_p(chunk, vlo0, nel) }) }) }))))) {
            None
        } else {
            let v1 = al_wrap((vlo0 + 1));
            let vlo = if ((vlo0 < nel) && (al_at(chunk, vlo0) <= 32)) {
                if ((al_at(chunk, vlo0) == 32) && (v1 < nel) && (al_at(chunk, v1) > 32)) {
                    v1
                } else {
                    http_trim_left(chunk, vlo0, nel)
                }
            } else {
                vlo0
            };
            let vhi = if ((nel > vlo) && (al_at(chunk, al_wrap((nel - 1))) <= 32)) {
                http_trim_right(chunk, vlo, nel)
            } else {
                nel
            };
            if (vlo < vhi) {
                (&chunk[vlo..vhi] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                ""
            }
        }
    }

    /// Unpacked direct keep-alive loop for single-header-delta GET/HEAD requests; runs handlers outside any arena so
    /// large FBIP vectors keep in-place updates and fresh dynamic responses never trigger old-gen arena evacuation.
    // local
    // !caps: (!io !actors !e)
    fn conn_serve_memo<V, U, R>(fd: i64, handler: impl Fn(HttpReq) -> HashMap<Symbol, V>, cfg: Httpcfg, rem_reqs: i64, wire: String, wlen: i64, wtail7: i64, req: HashMap<Symbol, U>, hdrs: Httpheaders, pre: String, suf: String, vlo0: i64, suflen: i64, key: String, head_p: bool, want: i64, rd_tmo: i64, wr_tmo: i64, cache: WireCache, cwire: String, cwlen: i64, cresp: R) -> Symbol {
        let chunk = __acr_rt_tcp_read(fd, want, rd_tmo);
        if (!stringp(chunk)) {
            sym("timeout")
        } else {
            let cn = chunk.len();
            let nel = al_wrap((cn - suflen));
            if (cn == 0) {
                sym("eof")
            } else if (rem_reqs <= 1) {
                conn_serve_loop(fd, chunk, 0, handler, cfg, rem_reqs, cache, make_prev_req((if (0 == 1) { sym("req") } else { req }), wire))
            } else if ((cn > 256) ||
                (nel < vlo0) ||
                (!(al_truthy(&(string_eq_at(chunk, nel, suf))))) ||
                (!(al_truthy(&(string_eq_at(chunk, 0, pre)))))) {
                let (st, nreq, nhdrs, nmemo): (i64, HashMap<Symbol, U>, Httpheaders, Option<Deltamemo>) = try_delta_step(chunk, wire, req, hdrs, key);
                if ((st == 2) && (!nmemo.is_none())) {
                    conn_serve_delta_enter(fd, handler, cfg, rem_reqs, chunk, nreq, nhdrs, nmemo, head_p, want, rd_tmo, wr_tmo, cache, cwire, cwlen, cresp)
                } else {
                    conn_serve_loop(fd, chunk, 0, handler, cfg, rem_reqs, cache, make_prev_req((if (0 == 1) { sym("req") } else { req }), wire))
                }
            } else {
                let has_t7 = (nel >= 7);
                let tail7 = (if al_truthy(&(has_t7)) { bytes_u56_at(chunk, al_wrap((nel - 7))) } else { -1 });
                let same_val = if (cn == wlen) {
                    if (vlo0 == nel) {
                        true
                    } else {
                        if al_truthy(&(if (al_truthy(&(has_t7)) && (wtail7 >= 0)) {
                                (tail7 == wtail7)
                            } else {
                                (al_at(chunk, al_wrap((nel - 1))) == al_at(wire, al_wrap((nel - 1))))
                            })) {
                            (http_common_prefix_len(chunk, wire, vlo0, nel) == nel)
                        } else {
                            None
                        }
                    }
                } else {
                    None
                };
                if al_truthy(&(same_val)) {
                    let resp = handler((if (0 == 1) { sym("req") } else { req }));
                    if ((!cresp.is_none()) && al_eq(resp, cresp)) {
                        let __xar_t18_tmp697 = __acr_rt_tcp_write(fd, cwire, wr_tmo);
                        if (__xar_t18_tmp697).is_none() {
                            sym("done")
                        } else {
                            let nw = __xar_t18_tmp697;
                            if (nw == cwlen) {
                                conn_serve_memo(fd, handler, cfg, al_wrap((rem_reqs - 1)), wire, wlen, wtail7, req, hdrs, pre, suf, vlo0, suflen, key, head_p, want, rd_tmo, wr_tmo, cache, cwire, cwlen, cresp)
                            } else {
                                sym("done")
                            }
                        }
                    } else {
                        let __xar_t18_tmp697 = serve_keep_alive_miss(fd, resp, head_p, wr_tmo, cache);
                        if (__xar_t18_tmp697).is_none() {
                            sym("done")
                        } else {
                            let nc = __xar_t18_tmp697;
                            conn_serve_memo(fd, handler, cfg, al_wrap((rem_reqs - 1)), wire, wlen, wtail7, req, hdrs, pre, suf, vlo0, suflen, key, head_p, want, rd_tmo, wr_tmo, nc, al_at(nc, 3), al_at(nc, 4), (if al_eq(head_p, al_at(nc, 5)) { al_at(nc, 7) } else { None }))
                        }
                    }
                } else {
                    let vl = al_wrap((nel - vlo0));
                    let val = (if ((vl >= 8) &&
                        (vl <= 14) &&
                        al_truthy(&(has_t7)) &&
                        al_truthy(&(vis_nosp_word7_p(bytes_u56_at(chunk, vlo0)))) &&
                        al_truthy(&(vis_nosp_word7_p(tail7)))) { (&chunk[vlo0..nel] /* approximate: byte-string sub, panics off a UTF-8 boundary */) } else { (if ((vl > 0) && (vl <= 7) && al_truthy(&(has_t7)) && al_truthy(&(vis_nosp_word7_p(tail7)))) { (&chunk[vlo0..nel] /* approximate: byte-string sub, panics off a UTF-8 boundary */) } else { memo_extract_slow(chunk, vlo0, nel) }) });
                    if val.is_none() {
                        let (st, nreq, nhdrs, nmemo): (i64, HashMap<Symbol, U>, Httpheaders, Option<Deltamemo>) = try_delta_step(chunk, wire, req, hdrs, key);
                        if ((st == 2) && (!nmemo.is_none())) {
                            conn_serve_delta_enter(fd, handler, cfg, rem_reqs, chunk, nreq, nhdrs, nmemo, head_p, want, rd_tmo, wr_tmo, cache, cwire, cwlen, cresp)
                        } else {
                            conn_serve_loop(fd, chunk, 0, handler, cfg, rem_reqs, cache, make_prev_req((if (0 == 1) { sym("req") } else { req }), wire))
                        }
                    } else {
                        let nhdrs = map_put(hdrs, key, val);
                        let nreq = map_put(req, sym(":headers"), (if (0 == 1) { req.get(sym(":headers")) } else { nhdrs }));
                        let resp = handler((if (0 == 1) { sym("req") } else { nreq }));
                        if ((!cresp.is_none()) && al_eq(resp, cresp)) {
                            let __xar_t18_tmp697 = __acr_rt_tcp_write(fd, cwire, wr_tmo);
                            if (__xar_t18_tmp697).is_none() {
                                sym("done")
                            } else {
                                let nw = __xar_t18_tmp697;
                                if (nw == cwlen) {
                                    conn_serve_memo(fd, handler, cfg, al_wrap((rem_reqs - 1)), wire, wlen, wtail7, req, hdrs, pre, suf, vlo0, suflen, key, head_p, want, rd_tmo, wr_tmo, cache, cwire, cwlen, cresp)
                                } else {
                                    sym("done")
                                }
                            }
                        } else {
                            let __xar_t18_tmp697 = serve_keep_alive_miss(fd, resp, head_p, wr_tmo, cache);
                            if (__xar_t18_tmp697).is_none() {
                                sym("done")
                            } else {
                                let nc = __xar_t18_tmp697;
                                conn_serve_memo(fd, handler, cfg, al_wrap((rem_reqs - 1)), wire, wlen, wtail7, req, hdrs, pre, suf, vlo0, suflen, key, head_p, want, rd_tmo, wr_tmo, nc, al_at(nc, 3), al_at(nc, 4), (if al_eq(head_p, al_at(nc, 5)) { al_at(nc, 7) } else { None }))
                            }
                        }
                    }
                }
            }
        }
    }

    /// Direct keep-alive loop for byte-identical GET/HEAD requests; promotes to conn-serve-memo on a single non-framing
    /// header delta, or falls back to conn-serve-loop on any other frame without opening an arena around user handlers.
    // local
    // !caps: (!io !actors !e)
    fn conn_serve_exact<V, U, R>(fd: i64, handler: impl Fn(HttpReq) -> HashMap<Symbol, V>, cfg: Httpcfg, rem_reqs: i64, wire: String, wlen: i64, req: HashMap<Symbol, U>, hdrs: Httpheaders, head_p: bool, want: i64, rd_tmo: i64, wr_tmo: i64, cache: WireCache, cwire: String, cwlen: i64, cresp: R) -> Symbol {
        let chunk = __acr_rt_tcp_read(fd, want, rd_tmo);
        if (!stringp(chunk)) {
            sym("timeout")
        } else {
            let cn = chunk.len();
            if (cn == 0) {
                sym("eof")
            } else if (rem_reqs <= 1) {
                conn_serve_loop(fd, chunk, 0, handler, cfg, rem_reqs, cache, make_prev_req((if (0 == 1) { sym("req") } else { req }), wire))
            } else if ((!(cn == wlen)) || (!(al_truthy(&(string_eq_at(chunk, 0, wire)))))) {
                let (st, nreq, nhdrs, nmemo): (i64, HashMap<Symbol, U>, Httpheaders, Option<Deltamemo>) = try_delta_step(chunk, wire, req, hdrs, "");
                if ((st == 2) && (!nmemo.is_none())) {
                    conn_serve_delta_enter(fd, handler, cfg, rem_reqs, chunk, nreq, nhdrs, nmemo, head_p, want, rd_tmo, wr_tmo, cache, cwire, cwlen, cresp)
                } else {
                    conn_serve_loop(fd, chunk, 0, handler, cfg, rem_reqs, cache, make_prev_req((if (0 == 1) { sym("req") } else { req }), wire))
                }
            } else {
                let resp = handler((if (0 == 1) { sym("req") } else { req }));
                if ((!cresp.is_none()) && al_eq(resp, cresp)) {
                    let __xar_t18_tmp697 = __acr_rt_tcp_write(fd, cwire, wr_tmo);
                    if (__xar_t18_tmp697).is_none() {
                        sym("done")
                    } else {
                        let nw = __xar_t18_tmp697;
                        if (nw == cwlen) {
                            conn_serve_exact(fd, handler, cfg, al_wrap((rem_reqs - 1)), wire, wlen, req, hdrs, head_p, want, rd_tmo, wr_tmo, cache, cwire, cwlen, cresp)
                        } else {
                            sym("done")
                        }
                    }
                } else {
                    let __xar_t18_tmp697 = serve_keep_alive_miss(fd, resp, head_p, wr_tmo, cache);
                    if (__xar_t18_tmp697).is_none() {
                        sym("done")
                    } else {
                        let nc = __xar_t18_tmp697;
                        conn_serve_exact(fd, handler, cfg, al_wrap((rem_reqs - 1)), wire, wlen, req, hdrs, head_p, want, rd_tmo, wr_tmo, nc, al_at(nc, 3), al_at(nc, 4), (if al_eq(head_p, al_at(nc, 5)) { al_at(nc, 7) } else { None }))
                    }
                }
            }
        }
    }

    /// Serves sequential requests, retaining an unread pipeline suffix via its cursor. prev is the previous parse
    /// on the connection, the template of the next request record (no-prev-req before the first).
    // local
    // !caps: (!io !actors !e)
    fn conn_serve_loop<V>(fd: i64, buf: String, start: i64, handler: impl Fn(HttpReq) -> HashMap<Symbol, V>, cfg: Httpcfg, rem_reqs: i64, cache: WireCache, prev: Tcpreq) -> Symbol {
        if (rem_reqs <= 0) {
            sym("max-requests")
        } else {
            let __xar_t18_tmp697 = cfg;
            if (mapp(__xar_t18_tmp697) &&
                ((__xar_t18_tmp697).contains_key(&(sym(":read-timeout-ms")))) &&
                ((__xar_t18_tmp697).contains_key(&(sym(":write-timeout-ms")))) &&
                ((__xar_t18_tmp697).contains_key(&(sym(":max-header-bytes")))) &&
                ((__xar_t18_tmp697).contains_key(&(sym(":max-body-bytes"))))) {
                let rd_tmo = ((__xar_t18_tmp697).get(&(sym(":read-timeout-ms"))).cloned()).expect("record key present");
                let wr_tmo = ((__xar_t18_tmp697).get(&(sym(":write-timeout-ms"))).cloned()).expect("record key present");
                let max_hdr = ((__xar_t18_tmp697).get(&(sym(":max-header-bytes"))).cloned()).expect("record key present");
                let max_body = ((__xar_t18_tmp697).get(&(sym(":max-body-bytes"))).cloned()).expect("record key present");
                let rr = read_http_request_from(fd, buf, start, rd_tmo, max_hdr, max_body, wr_tmo, prev);
                let req0 = al_at(rr, 2);
                if ((!(al_eq(al_at(rr, 0), sym("ok")))) || req0.is_none()) {
                    let tag = al_at(rr, 0);
                    if al_eq(tag, sym("too-large")) {
                        write_http_response(fd, acr_http_text(431, "Request Header Fields Too Large"), None, wr_tmo, None);
                    } else if al_eq(tag, sym("body-too-large")) {
                        write_http_response(fd, acr_http_text(413, "Content Too Large"), None, wr_tmo, None);
                    } else if al_eq(tag, sym("bad-request")) {
                        write_http_response(fd, acr_http_text(400, "Bad Request"), None, wr_tmo, None);
                    } else {
                        None;
                    }
                    tag
                } else {
                    let __xar_t18_tmp697_2 = req0;
                    if (mapp(__xar_t18_tmp697_2) &&
                        ((__xar_t18_tmp697_2).contains_key(&(sym(":keep-alive")))) &&
                        ((__xar_t18_tmp697_2).contains_key(&(sym(":method")))) &&
                        ((__xar_t18_tmp697_2).contains_key(&(sym(":headers"))))) {
                        let req_ka = ((__xar_t18_tmp697_2).get(&(sym(":keep-alive"))).cloned()).expect("record key present");
                        let method = ((__xar_t18_tmp697_2).get(&(sym(":method"))).cloned()).expect("record key present");
                        let hdrs = ((__xar_t18_tmp697_2).get(&(sym(":headers"))).cloned()).expect("record key present");
                        let next_buf = al_at(rr, 3);
                        let next_start = al_at(rr, 4);
                        let ka = (if al_truthy(&(req_ka)) { (rem_reqs > 1) } else { None });
                        let req = (if al_eq(req_ka, ka) { req0 } else { map_put(req0, sym(":keep-alive"), ka) });
                        let head_p = (method == "HEAD");
                        if (!al_truthy(&(ka))) {
                            serve_tcp_request(fd, handler, req, None, head_p, wr_tmo);
                            sym("done")
                        } else {
                            let __xar_t18_tmp697_3 = serve_keep_alive(fd, handler, req, head_p, wr_tmo, cache);
                            if (__xar_t18_tmp697_3).is_none() {
                                sym("done")
                            } else {
                                let next = __xar_t18_tmp697_3;
                                if al_truthy(&(al_at(rr, 5))) {
                                    let lim = al_wrap((max_hdr + 4));
                                    conn_serve_exact(fd, handler, cfg, al_wrap((rem_reqs - 1)), next_buf, next_buf.len(), req, hdrs, head_p, (if (lim < 4096) { lim } else { 4096 }), rd_tmo, wr_tmo, next, al_at(next, 3), al_at(next, 4), (if al_eq(head_p, al_at(next, 5)) { al_at(next, 7) } else { None }))
                                } else {
                                    conn_serve_loop(fd, next_buf, next_start, handler, cfg, al_wrap((rem_reqs - 1)), next, rr)
                                }
                            }
                        }
                    } else {
                        panic!("{}", "Match failure");
                    }
                }
            } else {
                panic!("{}", "Match failure");
            }
        }
    }

    /// RFC 9112 9.6: closing a socket that still holds unread input makes the kernel reset the connection, which drops
    /// response bytes still queued for the client. Wait up to first-ms for input (0 only takes what is pending); once
    /// some arrives, discard input until the client closes or goes quiet for 100 ms (1 s at most) so the caller's close
    /// is graceful. Returns nil only when that budget ran out.
    // local
    // !caps: !io
    fn linger_drain(fd: i64, first_ms: i64) -> bool {
        let first = net::acr_tcp_read_opt(fd, 65536, first_ms);
        if (first.is_none() || (first.len() == 0)) {
            true
        } else {
            linger_drain_loop(fd, al_wrap((sys_time_ns() + 1000000000)))
        }
    }

    /// Discard input in 64 KiB reads until EOF, an error, a 100 ms lull or deadline-ns.
    // local
    // !caps: !io
    fn linger_drain_loop(fd: i64, deadline_ns: i64) -> bool {
        let left_ms = al_wrap(al_div(al_wrap((deadline_ns - sys_time_ns())), 1000000));
        if (left_ms <= 0) {
            None
        } else {
            let chunk = net::acr_tcp_read_opt(fd, 65536, (if (left_ms < 100) { left_ms } else { 100 }));
            if (chunk.is_none() || (chunk.len() == 0)) {
                true
            } else {
                linger_drain_loop(fd, deadline_ns)
            }
        }
    }

    /// Per-connection green actor: serves requests, closes fd cleanly (lingering briefly on early error rejections
    /// per RFC 9112 9.6 so in-flight client writes do not provoke a TCP RST that drops the 400/413/431 response),
    /// and notifies reaper before exiting.
    // local
    // !caps: (!io !actors !e)
    fn conn_actor<V>(fd: i64, handler: impl Fn(HttpReq) -> HashMap<Symbol, V>, cfg: Httpcfg, reaper: Pid<HttpReaperMsg>) -> Symbol {
        {
            let tag = conn_serve_loop(fd, "", 0, handler, cfg, cfg.get(sym(":max-keep-alive-requests")), empty_wire_cache(), no_prev_req());
            if (al_eq(tag, sym("eof")) || al_eq(tag, sym("eof-partial"))) {
                None;
            } else if (al_eq(tag, sym("too-large")) ||
                al_eq(tag, sym("body-too-large")) ||
                al_eq(tag, sym("bad-request"))) {
                linger_drain(fd, 20);
            } else {
                linger_drain(fd, 0);
            }
        }
        net::acr_tcp_close(fd);
        send(reaper, cons(sym("closed"), cons(self_(), None)));
        sym("ok")
    }

    /// Close every active connection socket (when fd >= 0) and forcefully kill its actor during server shutdown.
    // local
    // !caps: (!io !actors)
    fn reaper_kill_all<M>(active: HashMap<Pid<M>, i64>, pids: Vec<Pid<M>>) -> bool {
        if pids.is_none() {
            true
        } else {
            let cpid = head(pids);
            let cfd = active.get(cpid);
            if (cfd >= 0) {
                net::acr_tcp_close(cfd);
            }
            sup::exit_actor(cpid, sym("kill"));
            reaper_kill_all(active, tail(pids))
        }
    }

    /// Wait for 'down from every killed plain-HTTP connection actor (or deadline), closing any late accepted sockets.
    // local
    // !caps: (!io !actors)
    fn reaper_await_downs(active: HashMap<Pid<HttpConnMsg>, i64>, deadline_ns: i64) -> bool {
        if (active.len() == 0) {
            true
        } else {
            let rem_ms = al_div((deadline_ns - sys_time_ns()), 1000000);
            if (rem_ms <= 0) {
                None
            } else {
                let __xar_t18_tmp697 = recv_timeout(rem_ms);
                if (__xar_t18_tmp697).is_none() {
                    None
                } else {
                    let got = __xar_t18_tmp697;
                    let msg = tail(got);
                    if (pairp(msg) && al_eq(head(msg), sym("down"))) {
                        let cpid = nth(1, msg);
                        reaper_await_downs(if (al_truthy(&(pidp(cpid))) && active.contains_key(cpid)) {
                            map_del(active, cpid)
                        } else {
                            active
                        }, deadline_ns)
                    } else if (numberp(msg) && (!f64p(msg))) {
                        net::acr_tcp_close(msg);
                        reaper_await_downs(active, deadline_ns)
                    } else if (pairp(msg) && al_eq(head(msg), sym("accept"))) {
                        net::acr_tcp_close(nth(1, msg));
                        reaper_await_downs(active, deadline_ns)
                    } else {
                        reaper_await_downs(active, deadline_ns)
                    }
                }
            }
        }
    }

    /// Ends a reaper drain: in their original order, every request set aside while draining is re-queued, except
    /// that a concurrent stop's own drain request is answered at once (this drain has just covered it).
    // local
    // !caps: !actors
    fn reaper_drain_finish<H>(held: Vec<H>) -> bool {
        if held.is_none() {
            true
        } else {
            let msg = (if (0 == 1) { sym("held") } else { head(held) });
            if (pairp(msg) && al_eq(head(msg), sym("drain"))) {
                send(nth(2, msg), vec![sym("reaper-drained"), self_()]);
            } else {
                send(self_(), msg);
            }
            reaper_drain_finish(tail(held))
        }
    }

    /// Stop-time drain of a plain or HTTPS reaper (acr-http-stop): until pending distinct acceptors have reported
    /// 'drained (each after handing over its last accepted fd; acked lists them, so a repeated report never counts
    /// twice) or deadline-ns passes, every accepted socket still arriving is closed instead of served, and connection
    /// exits are tracked as usual. Other requests are set aside for reaper-drain-finish.
    /// Returns the updated active map.
    // local
    // !caps: (!io !actors)
    fn reaper_drain<M, A, H>(active: HashMap<Pid<M>, i64>, pending: i64, acked: Vec<A>, deadline_ns: i64, held: Vec<H>) -> HashMap<Pid<M>, i64> {
        let rem_ms = al_div((deadline_ns - sys_time_ns()), 1000000);
        if ((pending <= 0) || (rem_ms <= 0)) {
            reaper_drain_finish(reverse(held));
            active
        } else {
            let got = recv_timeout(rem_ms);
            if got.is_none() {
                reaper_drain_finish(reverse(held));
                active
            } else {
                let msg = tail(got);
                if (numberp(msg) && (!f64p(msg))) {
                    net::acr_tcp_close(msg);
                    reaper_drain(active, pending, acked, deadline_ns, held)
                } else if (pairp(msg) && (al_eq(head(msg), sym("accept")) || al_eq(head(msg), sym("accept-fd")))) {
                    net::acr_tcp_close(nth(1, msg));
                    reaper_drain(active, pending, acked, deadline_ns, held)
                } else if (pairp(msg) && al_eq(head(msg), sym("drained"))) {
                    let from = nth(1, msg);
                    if al_truthy(&(member(from, acked))) {
                        reaper_drain(active, pending, acked, deadline_ns, held)
                    } else {
                        reaper_drain(active, al_wrap((pending - 1)), cons(from, acked), deadline_ns, held)
                    }
                } else if (pairp(msg) && al_eq(head(msg), sym("closed"))) {
                    let cpid = nth(1, msg);
                    reaper_drain((if active.contains_key(cpid) { map_del(active, cpid) } else { active }), pending, acked, deadline_ns, held)
                } else if (pairp(msg) && al_eq(head(msg), sym("down"))) {
                    let cpid = nth(1, msg);
                    if active.contains_key(cpid) {
                        let cfd = active.get(cpid);
                        if ((!(al_eq(nth(2, msg), sym("normal")))) && (cfd >= 0)) {
                            net::acr_tcp_close(cfd);
                        }
                        reaper_drain(map_del(active, cpid), pending, acked, deadline_ns, held)
                    } else {
                        reaper_drain(active, pending, acked, deadline_ns, held)
                    }
                } else {
                    reaper_drain(active, pending, acked, deadline_ns, cons(msg, held))
                }
            }
        }
    }

    /// Waits for the acceptor drain only once per reaper.
    // local
    // !caps: (!io !actors)
    fn reaper_start_drain(active: HashMap<Pid<HttpConnMsg>, i64>, n: i64, drained: bool) -> HashMap<Pid<HttpConnMsg>, i64> {
        if al_truthy(&(drained)) {
            active
        } else {
            reaper_drain(active, n, None, (sys_time_ns() + 3000000000), None)
        }
    }

    /// Spawns connection actors and closes their sockets if they crash.
    // local
    // !caps: (!io !actors !e)
    fn conn_reaper_loop<V>(handler: impl Fn(HttpReq) -> HashMap<Symbol, V>, cfg: Httpcfg, reaper_self: Pid<HttpReaperMsg>, active: HashMap<Pid<HttpConnMsg>, i64>, drained: bool) -> Symbol {
        let msg = recv();
        if ((numberp(msg) && (!f64p(msg))) || (pairp(msg) && al_eq(head(msg), sym("accept")))) {
            let cfd = (if pairp(msg) { nth(1, msg) } else { msg });
            if al_truthy(&(drained)) {
                net::acr_tcp_close(cfd);
                conn_reaper_loop(handler, cfg, reaper_self, active, true)
            } else {
                let cpid = spawn(
                    (|| {
                        conn_actor(cfd, handler, cfg, reaper_self)
                    }),
                    None
                );
                monitor(cpid);
                conn_reaper_loop(handler, cfg, reaper_self, map_put(active, cpid, cfd), None)
            }
        } else if (pairp(msg) && al_eq(head(msg), sym("closed"))) {
            let cpid = nth(1, msg);
            let next_active = (if active.contains_key(cpid) { map_del(active, cpid) } else { active });
            conn_reaper_loop(handler, cfg, reaper_self, next_active, drained)
        } else if (pairp(msg) && al_eq(head(msg), sym("down"))) {
            let cpid = nth(1, msg);
            let reason = nth(2, msg);
            if active.contains_key(cpid) {
                if (!(al_eq(reason, sym("normal")))) {
                    net::acr_tcp_close(active.get(cpid));
                }
                conn_reaper_loop(handler, cfg, reaper_self, map_del(active, cpid), drained)
            } else {
                conn_reaper_loop(handler, cfg, reaper_self, active, drained)
            }
        } else if (pairp(msg) && al_eq(head(msg), sym("drain"))) {
            let next = reaper_start_drain(active, nth(1, msg), drained);
            send(nth(2, msg), vec![sym("reaper-drained"), reaper_self]);
            conn_reaper_loop(handler, cfg, reaper_self, next, true)
        } else if (pairp(msg) && al_eq(head(msg), sym("stop"))) {
            reaper_kill_all(active, map_keys(active));
            reaper_await_downs(active, (sys_time_ns() + 2000000000));
            send(nth(1, msg), vec![sym("reaper-stopped"), reaper_self]);
            sym("stopped")
        } else {
            conn_reaper_loop(handler, cfg, reaper_self, active, drained)
        }
    }

    /// True once listener handle lfd has been closed (acr-http-stop closes every listener before its acceptors drain).
    /// A zero-byte read only borrows the handle, never touching the socket: "" while it is open, nil once closed.
    // local
    // !caps: !io
    fn listener_closed_p(lfd: i64) -> bool {
        (net::acr_tcp_read_opt(lfd, 0, 0)).is_none()
    }

    /// A drained acceptor holds no socket and only waits for the supervisor to terminate it.
    // local
    // !caps: !actors
    fn acceptor_park() -> Symbol {
        let _m = recv();
        acceptor_park()
    }

    /// Supervised TCP accept loop forwarding each accepted client fd to the connection reaper. It drains on its own
    /// once its listener is closed: every fd it accepted has then been handed over, so it reports (drained self) to
    /// the reaper behind its last fd and parks, and the supervisor's stop never kills it while it holds a socket.
    // local
    // !caps: (!io !actors)
    fn accept_loop_actor(lfd: i64, reaper: Pid<HttpReaperMsg>, poll_ms: i64) -> Symbol {
        let __xar_t18_tmp697 = net::acr_tcp_accept_opt(lfd, poll_ms);
        if (__xar_t18_tmp697).is_none() {
            if al_truthy(&(listener_closed_p(lfd))) {
                send(reaper, cons(sym("drained"), cons(self_(), None)));
                acceptor_park()
            } else {
                accept_loop_actor(lfd, reaper, poll_ms)
            }
        } else {
            let cfd = __xar_t18_tmp697;
            send(reaper, cfd);
            accept_loop_actor(lfd, reaper, poll_ms)
        }
    }

    /// Closes every listener acquired by this server, including partial groups on bind failure.
    // local
    // !caps: !io
    fn close_http_listeners(listeners: Vec<i64>) -> bool {
        if listeners.is_none() {
            true
        } else {
            net::acr_tcp_close(head(listeners));
            close_http_listeners(tail(listeners))
        }
    }

    /// Binds the rest of a reuseport group to the first socket's address and actual port.
    // local
    // !caps: !io
    fn bind_http_listeners(port: i64, remaining: i64, listeners: Vec<i64>) -> Vec<i64> {
        if (remaining <= 0) {
            reverse(listeners)
        } else {
            let __xar_t18_tmp697 = net::acr_tcp_listen_reuseport_opt(port);
            if (__xar_t18_tmp697).is_none() {
                close_http_listeners(listeners);
                None
            } else {
                let lp = __xar_t18_tmp697;
                bind_http_listeners(port, al_wrap((remaining - 1)), cons(head(lp), listeners))
            }
        }
    }

    /// Repeats a shared listener for concurrent accept actors without binding the port again.
    // local
    fn http_shared_listeners(fd: i64, n: i64) -> Vec<i64> {
        if (n <= 0) {
            None
        } else {
            cons(fd, http_shared_listeners(fd, al_wrap((n - 1))))
        }
    }

    /// Builds supervisor specs for all listeners so shutdown covers the entire group; each listener child gets a
    /// distinct id (http-listener-<i>) because the supervisor rejects duplicate child ids.
    /// Each spec carries the listener's accept-actor thunk, so the supervisor starts it statically.
    // local
    // !caps: (!io !actors !e)
    fn http_listener_specs(listeners: Vec<i64>, reaper: Pid<HttpReaperMsg>, poll_ms: i64, idx: i64) -> Vec<Val> {
        let result = if listeners.is_none() {
            None
        } else {
            cons(
                sup::acr_child_spec(
                    string_to_symbol(concat("http-listener-", idx.to_string())),
                    (|| {
                        accept_loop_actor(head(listeners), reaper, poll_ms)
                    })
                ),
                http_listener_specs(tail(listeners), reaper, poll_ms, al_wrap((idx + 1)))
            )
        };
        debug_assert!(al_truthy(&(sup::childspec(sym, sym, _bange))));
        result
    }

    /// Build an HttpCfg record from optional startup options.
    // local
    fn build_http_cfg(opts: Option<HttpStartOpts>) -> Httpcfg {
        let __xar_t18_tmp697 = opts;
        if (__xar_t18_tmp697).is_none() {
            HashMap::from([
                (sym(":read-timeout-ms"), 15000),
                (sym(":write-timeout-ms"), 15000),
                (sym(":max-header-bytes"), 65536),
                (sym(":max-body-bytes"), 16777216),
                (sym(":max-keep-alive-requests"), 1000)
            ])
        } else if (__xar_t18_tmp697).is_some() {
            let __xar_t18_tmp698 = if (__xar_t18_tmp697).as_ref().map_or(false, |__m| __m.contains_key(&(sym(":read-timeout-ms")))) {
                (__xar_t18_tmp697).as_ref().and_then(|__m| __m.get(&(sym(":read-timeout-ms"))).cloned()).expect("record key present")
            } else {
                15000
            };
            let __xar_t18_tmp699 = if (__xar_t18_tmp697).as_ref().map_or(false, |__m| __m.contains_key(&(sym(":write-timeout-ms")))) {
                (__xar_t18_tmp697).as_ref().and_then(|__m| __m.get(&(sym(":write-timeout-ms"))).cloned()).expect("record key present")
            } else {
                15000
            };
            let __xar_t18_tmp700 = if (__xar_t18_tmp697).as_ref().map_or(false, |__m| __m.contains_key(&(sym(":max-header-bytes")))) {
                (__xar_t18_tmp697).as_ref().and_then(|__m| __m.get(&(sym(":max-header-bytes"))).cloned()).expect("record key present")
            } else {
                65536
            };
            let __xar_t18_tmp701 = if (__xar_t18_tmp697).as_ref().map_or(false, |__m| __m.contains_key(&(sym(":max-body-bytes")))) {
                (__xar_t18_tmp697).as_ref().and_then(|__m| __m.get(&(sym(":max-body-bytes"))).cloned()).expect("record key present")
            } else {
                16777216
            };
            let __xar_t18_tmp702 = if (__xar_t18_tmp697).as_ref().map_or(false, |__m| __m.contains_key(&(sym(":max-keep-alive-requests")))) {
                (__xar_t18_tmp697).as_ref().and_then(|__m| __m.get(&(sym(":max-keep-alive-requests"))).cloned()).expect("record key present")
            } else {
                1000
            };
            let rd = __xar_t18_tmp698;
            let wr = __xar_t18_tmp699;
            let mh = __xar_t18_tmp700;
            let mb = __xar_t18_tmp701;
            let mk = __xar_t18_tmp702;
            HashMap::from([
                (sym(":read-timeout-ms"), rd),
                (sym(":write-timeout-ms"), wr),
                (sym(":max-header-bytes"), mh),
                (sym(":max-body-bytes"), mb),
                (sym(":max-keep-alive-requests"), mk)
            ])
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Acquires all listeners before starting actors, returning nil if any bind fails.
    // local
    // !caps: (!io !actors !e)
    fn http_start_impl<V>(port: i64, handler: impl Fn(HttpReq) -> HashMap<Symbol, V>, opts: Option<HttpStartOpts>, n: i64, reuseport: bool) -> Option<HttpServerHandle> {
        let __xar_t18_tmp697 = if al_truthy(&(reuseport)) {
            net::acr_tcp_listen_reuseport_opt(port)
        } else {
            net::acr_tcp_listen_opt(port)
        };
        if (__xar_t18_tmp697).is_none() {
            None
        } else {
            let lp = __xar_t18_tmp697;
            let lfd = head(lp);
            let bound_port = tail(lp);
            let listeners = if al_truthy(&(reuseport)) {
                bind_http_listeners((if (port < 0) { al_wrap((0 - bound_port)) } else { bound_port }), al_wrap((n - 1)), vec![lfd])
            } else {
                vec![lfd]
            };
            let accept_listeners = (if al_truthy(&(reuseport)) { listeners } else { http_shared_listeners(lfd, n) });
            if listeners.is_none() {
                None
            } else {
                let cfg = build_http_cfg(opts);
                let poll_ms = {
                    let __xar_t18_tmp697_2 = opts;
                    if (__xar_t18_tmp697_2).is_some() {
                        let __xar_t18_tmp698 = if (__xar_t18_tmp697_2).as_ref().map_or(false, |__m| __m.contains_key(&(sym(":accept-poll-ms")))) {
                            (__xar_t18_tmp697_2).as_ref().and_then(|__m| __m.get(&(sym(":accept-poll-ms"))).cloned()).expect("record key present")
                        } else {
                            200
                        };
                        let p = __xar_t18_tmp698;
                        p
                    } else {
                        200
                    }
                };
                let reaper: Pid<HttpReaperMsg> = spawn(
                    (|| {
                        conn_reaper_loop(handler, cfg, self_(), HashMap::new(), None)
                    }),
                    None
                );
                let specs = http_listener_specs(accept_listeners, reaper, poll_ms, 0);
                let sup_pid = sup::start_supervisor_typed_opts(sym("one-for-one"), specs, 100, 60);
                let handle = HashMap::from([
                    (sym(":lfd"), lfd),
                    (sym(":listeners"), listeners),
                    (sym(":port"), bound_port),
                    (sym(":sup"), sup_pid),
                    (sym(":reaper"), reaper),
                    (sym(":acceptors"), accept_listeners.len())
                ]);
                let __xar_msg = recv_timeout(5000); // recv-match
                match __xar_msg {
                    None => {
                        acr_http_stop(handle);
                        None
                    }
                    Some(__xar_m) => {
                        if ((is_pair(__xar_m) && (head(__xar_m) == sym("sup-ready")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                            (|p| (p == sup_pid))(head(tail(__xar_m)))) {
                            let p = head(tail(__xar_m));
                            handle
                        } else {
                            None
                        }
                    }
                }
            }
        }
    }

    /// Starts an exclusive HTTP server with concurrent acceptors sharing one listener by default.
    /// :reuseport t explicitly permits kernel port sharing; :acceptors sets the count (1..16).
    // !caps: (!io !actors !e)
    pub fn acr_http_start<V>(port: i64, handler: impl Fn(HttpReq) -> HashMap<Symbol, V>, opts: Option<HttpStartOpts>) -> Option<HttpServerHandle> {
        let def_n = (if (port < 0) { 1 } else { 4 });
        let __xar_t18_tmp697 = opts;
        if (__xar_t18_tmp697).is_none() {
            http_start_impl(port, handler, opts, def_n, None)
        } else if (__xar_t18_tmp697).is_some() {
            let __xar_t18_tmp698 = if (__xar_t18_tmp697).as_ref().map_or(false, |__m| __m.contains_key(&(sym(":acceptors")))) {
                (__xar_t18_tmp697).as_ref().and_then(|__m| __m.get(&(sym(":acceptors"))).cloned()).expect("record key present")
            } else {
                def_n
            };
            let __xar_t18_tmp699 = if (__xar_t18_tmp697).as_ref().map_or(false, |__m| __m.contains_key(&(sym(":reuseport")))) {
                (__xar_t18_tmp697).as_ref().and_then(|__m| __m.get(&(sym(":reuseport"))).cloned()).expect("record key present")
            } else {
                None
            };
            let n = __xar_t18_tmp698;
            let reuseport = __xar_t18_tmp699;
            http_start_impl(port, handler, opts, (if (n < 1) { 1 } else { (if (n > 16) { 16 } else { n }) }), reuseport)
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Starts a green-actor HTTP/1.1 server on port with default options, returning a server handle record.
    // !caps: (!io !actors !e)
    pub fn acr_http_listen<V>(port: i64, handler: impl Fn(HttpReq) -> HashMap<Symbol, V>) -> Option<HttpServerHandle> {
        acr_http_start(port, handler, HashMap::new())
    }

    /// Alias for acr-http-listen starting a green-actor HTTP/1.1 server on port with default options.
    // !caps: (!io !actors !e)
    pub fn acr_http_serve<V>(port: i64, handler: impl Fn(HttpReq) -> HashMap<Symbol, V>) -> Option<HttpServerHandle> {
        acr_http_start(port, handler, HashMap::new())
    }

    /// Returns the bound TCP port number of a running HTTP server handle.
    pub fn acr_http_port(handle: Option<HttpServerHandle>) -> i64 {
        let __xar_t18_tmp697 = handle;
        if (__xar_t18_tmp697).is_none() {
            panic!("{}", "acr-http-port: nil server handle");
        } else if ((__xar_t18_tmp697).is_some() &&
            (__xar_t18_tmp697).as_ref().map_or(false, |__m| __m.contains_key(&(sym(":port"))))) {
            let port = (__xar_t18_tmp697).as_ref().and_then(|__m| __m.get(&(sym(":port"))).cloned()).expect("record key present");
            port
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Consumes one queued (tag from) acknowledgement if present so stop leaves no stale replies in the caller mailbox.
    // local
    // !caps: !actors
    fn stop_drain_reply<P>(tag: Symbol, from: P) -> bool {
        let __xar_msg = recv_timeout(0); // recv-match
        match __xar_msg {
            None => {
                None
            }
            Some(__xar_m) => {
                if ((is_pair(__xar_m) && (is_pair(tail(__xar_m)) && tail(tail(__xar_m)).is_none())) &&
                    (|k, pid| (al_eq(k, tag) && (pid == from)))(head(__xar_m), head(tail(__xar_m)))) {
                    let k = head(__xar_m);
                    let pid = head(tail(__xar_m));
                    true
                } else {
                    None
                }
            }
        }
    }

    /// Awaits the monitored child rather than its optional protocol acknowledgement.
    // local
    // !caps: !actors
    fn stop_await_down<P>(child: P) -> bool {
        let __xar_msg = recv_timeout(5000); // recv-match
        match __xar_msg {
            None => {
                None
            }
            Some(__xar_m) => {
                if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                    (|pid| (pid == child))(head(tail(__xar_m)))) {
                    let pid = head(tail(__xar_m));
                    true
                } else {
                    None
                }
            }
        }
    }

    /// Drain accepts before shutdown, then monitor both children so concurrent or repeated stops do not wait on timeouts.
    // !caps: (!io !actors)
    pub fn acr_http_stop(handle: Option<HttpServerHandle>) -> bool {
        let __xar_t18_tmp697 = handle;
        if (__xar_t18_tmp697).is_none() {
            None
        } else if ((__xar_t18_tmp697).is_some() &&
            (__xar_t18_tmp697).as_ref().map_or(false, |__m| __m.contains_key(&(sym(":sup")))) &&
            (__xar_t18_tmp697).as_ref().map_or(false, |__m| __m.contains_key(&(sym(":lfd")))) &&
            (__xar_t18_tmp697).as_ref().map_or(false, |__m| __m.contains_key(&(sym(":reaper"))))) {
            let __xar_t18_tmp698 = if (__xar_t18_tmp697).as_ref().map_or(false, |__m| __m.contains_key(&(sym(":acceptors")))) {
                (__xar_t18_tmp697).as_ref().and_then(|__m| __m.get(&(sym(":acceptors"))).cloned()).expect("record key present")
            } else {
                1
            };
            let sup_pid = (__xar_t18_tmp697).as_ref().and_then(|__m| __m.get(&(sym(":sup"))).cloned()).expect("record key present");
            let lfd = (__xar_t18_tmp697).as_ref().and_then(|__m| __m.get(&(sym(":lfd"))).cloned()).expect("record key present");
            let reaper = (__xar_t18_tmp697).as_ref().and_then(|__m| __m.get(&(sym(":reaper"))).cloned()).expect("record key present");
            let acceptors = __xar_t18_tmp698;
            let me: Pid<sup::Supnotice> = self_();
            monitor(reaper);
            send(reaper, cons(sym("drain"), cons(acceptors, cons(me, None))));
            {
                let __xar_t18_tmp697_2 = handle;
                if ((__xar_t18_tmp697_2).is_some() &&
                    (__xar_t18_tmp697_2).as_ref().map_or(false, |__m| __m.contains_key(&(sym(":listeners"))))) {
                    let ls = (__xar_t18_tmp697_2).as_ref().and_then(|__m| __m.get(&(sym(":listeners"))).cloned()).expect("record key present");
                    close_http_listeners(ls);
                } else {
                    net::acr_tcp_close(lfd);
                }
            }
            let reaper_dead = {
                let __xar_msg = recv_timeout(5000); // recv-match
                match __xar_msg {
                    None => {
                        None
                    }
                    Some(__xar_m) => {
                        if ((is_pair(__xar_m) && (head(__xar_m) == sym("reaper-drained")) && (is_pair(tail(__xar_m)) && tail(tail(__xar_m)).is_none())) &&
                            (|p| (p == reaper))(head(tail(__xar_m)))) {
                            let p = head(tail(__xar_m));
                            None
                        } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                            (|p| (p == reaper))(head(tail(__xar_m)))) {
                            let p = head(tail(__xar_m));
                            true
                        } else {
                            None
                        }
                    }
                }
            };
            monitor(sup_pid);
            send(sup_pid, cons(sym("stop"), cons(me, None)));
            stop_await_down(sup_pid);
            stop_drain_reply(sym("sup-stopped"), sup_pid);
            if al_truthy(&(reaper_dead)) {
                None;
            } else {
                send(reaper, cons(sym("stop"), cons(me, None)));
                stop_await_down(reaper);
                stop_drain_reply(sym("reaper-stopped"), reaper);
            }
            stop_drain_reply(sym("reaper-drained"), reaper);
            true
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Upgrade a parsed HTTPS request into HttpReq with its effective keep-alive flag and TLS gate binding.
    // local
    fn https_bind_req(req: HttpReq, ka: bool, owner: Pid<TlsGateAns>, gate: Pid<TlsGateCmd>, epoch: i64) -> HttpReq {
        let r1 = if al_eq(req.get(sym(":keep-alive")), ka) {
            req
        } else {
            map_put(req, sym(":keep-alive"), ka)
        };
        map_put(map_put(map_put(r1, sym(":tls-owner"), owner), sym(":tls-gate"), gate), sym(":tls-epoch"), epoch)
    }

    /// Serves sequential keep-alive requests over one TLS 1.3 connection, closing each request's epoch at the
    /// connection's TLS gate (spawned with the first request) before writing: its own state only on 'free, the
    /// gate's final state on 'done, nothing otherwise. Returns the TLSConnection for close_notify, or nil.
    // local
    // !caps: (!io !actors !e)
    fn https_conn_serve_loop<V>(conn: tls::Tlsconnection, buf: String, handler: impl Fn(HttpReq) -> HashMap<Symbol, V>, cfg: Httpcfg, rem_reqs: i64, gate0: Option<Pid<TlsGateCmd>>, epoch: i64) -> Option<tls::Tlsconnection> {
        if (rem_reqs <= 0) {
            conn
        } else {
            let rr = tls_read_http_request(conn, buf, cfg);
            let req0 = al_at(rr, 2);
            let c1 = al_at(rr, 4);
            if ((!(al_eq(al_at(rr, 0), sym("ok")))) || req0.is_none()) {
                let tag = al_at(rr, 0);
                if al_eq(tag, sym("too-large")) {
                    tls_write_http_response(c1, acr_http_text(431, "Request Header Fields Too Large"), None, None)
                } else if al_eq(tag, sym("body-too-large")) {
                    tls_write_http_response(c1, acr_http_text(413, "Content Too Large"), None, None)
                } else if al_eq(tag, sym("bad-request")) {
                    tls_write_http_response(c1, acr_http_text(400, "Bad Request"), None, None)
                } else {
                    c1
                }
            } else {
                let __xar_t18_tmp697 = req0;
                if (mapp(__xar_t18_tmp697) &&
                    ((__xar_t18_tmp697).contains_key(&(sym(":keep-alive")))) &&
                    ((__xar_t18_tmp697).contains_key(&(sym(":method"))))) {
                    let req_ka = ((__xar_t18_tmp697).get(&(sym(":keep-alive"))).cloned()).expect("record key present");
                    let method = ((__xar_t18_tmp697).get(&(sym(":method"))).cloned()).expect("record key present");
                    let me: Pid<TlsGateAns> = self_();
                    let gate = {
                        let __xar_t18_tmp697_2 = gate0;
                        if (__xar_t18_tmp697_2).is_none() {
                            tls_gate_spawn(me)
                        } else {
                            let g = (__xar_t18_tmp697_2).as_ref().expect("non-nil binding").clone();
                            g
                        }
                    };
                    let next_buf = al_at(rr, 3);
                    let ka = (if al_truthy(&(req_ka)) { (rem_reqs > 1) } else { None });
                    let req = https_bind_req(req0, ka, me, gate, epoch);
                    let head_p = (method == "HEAD");
                    let resp = handler(req);
                    let tmo = cfg.get(sym(":write-timeout-ms"));
                    let nonce = sys_time_ns();
                    let closed = tls_gate_request(gate, acr_http::TlsGateCmd::TlsGateClose(me, epoch, nonce), epoch, nonce, (if (tmo > 0) { tmo } else { 15000 }), tls_conn_fd(c1));
                    let outcome = al_at(closed, 0);
                    if al_eq(outcome, sym("done")) {
                        let __xar_t18_tmp697_2 = al_at(closed, 1);
                        if (__xar_t18_tmp697_2).is_none() {
                            None
                        } else {
                            let cf = __xar_t18_tmp697_2;
                            if (al_truthy(&(ka)) &&
                                al_truthy(&(al_at(closed, 2))) &&
                                mapp(resp) &&
                                resp.contains_key(sym(":streamed")) &&
                                (!resp.get(sym(":streamed")).is_none()) &&
                                resp.contains_key(sym(":keep-alive")) &&
                                (!resp.get(sym(":keep-alive")).is_none())) {
                                https_conn_serve_loop(cf, next_buf, handler, cfg, al_wrap((rem_reqs - 1)), gate, al_wrap((epoch + 1)))
                            } else {
                                cf
                            }
                        }
                    } else if (!(al_eq(outcome, sym("free")))) {
                        None
                    } else if (!mapp(resp)) {
                        tls_write_http_response(c1, acr_http_text(500, "Invalid Handler Response"), None, None)
                    } else if (resp.contains_key(sym(":streamed")) && (!resp.get(sym(":streamed")).is_none())) {
                        None
                    } else {
                        let s0 = (if resp.contains_key(sym(":status")) { resp.get(sym(":status")) } else { 200 });
                        let status = (if (al_truthy(&(fixnump(s0))) && (s0 >= 100) && (s0 <= 999)) { s0 } else { 200 });
                        let h0 = (if resp.contains_key(sym(":headers")) { resp.get(sym(":headers")) } else { None });
                        let hdrs = (if mapp(h0) { coerce_resp_hdrs(h0) } else { HashMap::new() });
                        let b0 = (if resp.contains_key(sym(":body")) { resp.get(sym(":body")) } else { "" });
                        let body = (if stringp(b0) { b0 } else { "" });
                        let ka2 = if al_truthy(&(ka)) {
                            ((!al_truthy(&(status_interim_p(status)))) && (!al_truthy(&(hdrs_closes_conn_p(hdrs)))))
                        } else {
                            None
                        };
                        let __xar_t18_tmp697_2 = tls_write_http_response_parts(c1, status, hdrs, body, ka2, head_p);
                        if (__xar_t18_tmp697_2).is_none() {
                            None
                        } else {
                            let c2 = __xar_t18_tmp697_2;
                            if al_truthy(&(ka2)) {
                                https_conn_serve_loop(c2, next_buf, handler, cfg, al_wrap((rem_reqs - 1)), gate, al_wrap((epoch + 1)))
                            } else {
                                c2
                            }
                        }
                    }
                } else {
                    panic!("{}", "Match failure");
                }
            }
        }
    }

    /// Per-connection green actor for HTTPS: runs the TLS 1.3 handshake on the raw socket the reaper
    /// already tracks (so one slow or idle client blocks only itself, never the accept loop), then serves
    /// keep-alive requests, sends close_notify, lingers over unanswered input, closes, and notifies the reaper.
    // local
    // !caps: (!io !fs-ro !actors !e)
    fn https_conn_actor<V>(cfd: i64, tcfg: Option<tls::Tlsservercfg>, handler: impl Fn(HttpReq) -> HashMap<Symbol, V>, cfg: Httpcfg, hs_tmo: i64, reaper: Pid<HttpsReaperMsg>) -> Symbol {
        let __xar_t18_tmp697 = {
            let __xar_t18_tmp697 = tcfg;
            if (__xar_t18_tmp697).is_none() {
                None
            } else {
                let tc = (__xar_t18_tmp697).as_ref().expect("non-nil binding").clone();
                tls::acr_tls_accept_fd_opts(cfd, tc, hs_tmo)
            }
        };
        if (__xar_t18_tmp697).is_none() {
            net::acr_tcp_close(cfd);
            send(reaper, cons(sym("closed"), cons(self_(), None)));
            sym("bad-handshake")
        } else {
            let conn = __xar_t18_tmp697;
            {
                let __xar_t18_tmp697_2 = https_conn_serve_loop(conn, "", handler, cfg, cfg.get(sym(":max-keep-alive-requests")), None, 1);
                if (__xar_t18_tmp697_2).is_none() {
                    None;
                } else {
                    let final_conn = __xar_t18_tmp697_2;
                    tls::acr_tls_close_notify(final_conn);
                    linger_drain(cfd, 20);
                }
            }
            net::acr_tcp_close(cfd);
            send(reaper, cons(sym("closed"), cons(self_(), None)));
            sym("ok")
        }
    }

    /// Wait for 'down from every killed HTTPS connection actor (or deadline), closing any late accepted sockets.
    // local
    // !caps: (!io !actors)
    fn https_reaper_await_downs(active: HashMap<Pid<HttpConnMsg>, i64>, deadline_ns: i64) -> bool {
        if (active.len() == 0) {
            true
        } else {
            let rem_ms = al_div((deadline_ns - sys_time_ns()), 1000000);
            if (rem_ms <= 0) {
                None
            } else {
                let __xar_t18_tmp697 = recv_timeout(rem_ms);
                if (__xar_t18_tmp697).is_none() {
                    None
                } else {
                    let got = __xar_t18_tmp697;
                    let msg = tail(got);
                    if (pairp(msg) && al_eq(head(msg), sym("down"))) {
                        let cpid = nth(1, msg);
                        https_reaper_await_downs(if (al_truthy(&(pidp(cpid))) && active.contains_key(cpid)) {
                            map_del(active, cpid)
                        } else {
                            active
                        }, deadline_ns)
                    } else if (pairp(msg) && al_eq(head(msg), sym("accept-fd"))) {
                        net::acr_tcp_close(nth(1, msg));
                        https_reaper_await_downs(active, deadline_ns)
                    } else {
                        https_reaper_await_downs(active, deadline_ns)
                    }
                }
            }
        }
    }

    /// Connection spawner & crash-cleanup reaper for HTTPS connections. Tracks only raw TCP fds (never TLS seq state),
    /// so cleanup cannot reuse an AEAD nonce; each TLS gate monitors its connection actor and ends with it.
    // local
    // !caps: (!io !fs-ro !actors !e)
    fn https_reaper_loop<V>(tcfg: Option<tls::Tlsservercfg>, handler: impl Fn(HttpReq) -> HashMap<Symbol, V>, cfg: Httpcfg, hs_tmo: i64, reaper_self: Pid<HttpsReaperMsg>, active: HashMap<Pid<HttpConnMsg>, i64>, drained: bool) -> Symbol {
        let msg = recv();
        if (pairp(msg) && al_eq(head(msg), sym("accept-fd"))) {
            let cfd = nth(1, msg);
            if al_truthy(&(drained)) {
                net::acr_tcp_close(cfd);
                https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, active, drained)
            } else {
                let cpid = spawn(
                    (|| {
                        https_conn_actor(cfd, tcfg, handler, cfg, hs_tmo, reaper_self)
                    }),
                    None
                );
                monitor(cpid);
                https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, map_put(active, cpid, cfd), drained)
            }
        } else if (pairp(msg) && al_eq(head(msg), sym("closed"))) {
            let cpid = nth(1, msg);
            let next_active = (if active.contains_key(cpid) { map_del(active, cpid) } else { active });
            https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, next_active, drained)
        } else if (pairp(msg) && al_eq(head(msg), sym("down"))) {
            let cpid = nth(1, msg);
            let reason = nth(2, msg);
            if active.contains_key(cpid) {
                if (!(al_eq(reason, sym("normal")))) {
                    net::acr_tcp_close(active.get(cpid));
                }
                https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, map_del(active, cpid), drained)
            } else {
                https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, active, drained)
            }
        } else if (pairp(msg) && al_eq(head(msg), sym("drain"))) {
            let next = reaper_start_drain(active, nth(1, msg), drained);
            send(nth(2, msg), vec![sym("reaper-drained"), reaper_self]);
            https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, next, true)
        } else if (pairp(msg) && al_eq(head(msg), sym("stop"))) {
            reaper_kill_all(active, map_keys(active));
            https_reaper_await_downs(active, (sys_time_ns() + 2000000000));
            send(nth(1, msg), vec![sym("reaper-stopped"), reaper_self]);
            sym("stopped")
        } else {
            https_reaper_loop(tcfg, handler, cfg, hs_tmo, reaper_self, active, drained)
        }
    }

    /// Supervised TCP accept loop handing each accepted socket to the HTTPS reaper. Only the raw accept
    /// happens here: the TLS handshake runs in the per-connection actor, so an idle or stalled client
    /// cannot hold up every other connection for the handshake timeout. Drains like accept-loop-actor.
    // local
    // !caps: (!io !actors)
    fn https_accept_loop_actor(lfd: i64, reaper: Pid<HttpsReaperMsg>, poll_ms: i64) -> Symbol {
        let __xar_t18_tmp697 = net::acr_tcp_accept_opt(lfd, poll_ms);
        if (__xar_t18_tmp697).is_none() {
            if al_truthy(&(listener_closed_p(lfd))) {
                send(reaper, cons(sym("drained"), cons(self_(), None)));
                acceptor_park()
            } else {
                https_accept_loop_actor(lfd, reaper, poll_ms)
            }
        } else {
            let cfd = __xar_t18_tmp697;
            send(reaper, cons(sym("accept-fd"), cons(cfd, None)));
            https_accept_loop_actor(lfd, reaper, poll_ms)
        }
    }

    /// Bind and supervise HTTPS once the shared TLS configuration has been validated.
    // local
    // !caps: (!io !fs-ro !actors !e)
    fn https_start_impl<V>(port: i64, handler: impl Fn(HttpReq) -> HashMap<Symbol, V>, tcfg: tls::Tlsservercfg, opts: Option<HttpStartOpts>) -> Option<HttpServerHandle> {
        let __xar_t18_tmp697 = net::acr_tcp_listen_opt(port);
        if (__xar_t18_tmp697).is_none() {
            None
        } else {
            let lp = __xar_t18_tmp697;
            let lfd = head(lp);
            let bound_port = tail(lp);
            let cfg = build_http_cfg(opts);
            let rd_tmo = cfg.get(sym(":read-timeout-ms"));
            let hs_tmo = {
                let __xar_t18_tmp697_2 = opts;
                if (__xar_t18_tmp697_2).is_some() {
                    let __xar_t18_tmp698 = if (__xar_t18_tmp697_2).as_ref().map_or(false, |__m| __m.contains_key(&(sym(":handshake-timeout-ms")))) {
                        (__xar_t18_tmp697_2).as_ref().and_then(|__m| __m.get(&(sym(":handshake-timeout-ms"))).cloned()).expect("record key present")
                    } else {
                        rd_tmo
                    };
                    let h = __xar_t18_tmp698;
                    h
                } else {
                    rd_tmo
                }
            };
            let poll_ms = {
                let __xar_t18_tmp697_2 = opts;
                if (__xar_t18_tmp697_2).is_some() {
                    let __xar_t18_tmp698 = if (__xar_t18_tmp697_2).as_ref().map_or(false, |__m| __m.contains_key(&(sym(":accept-poll-ms")))) {
                        (__xar_t18_tmp697_2).as_ref().and_then(|__m| __m.get(&(sym(":accept-poll-ms"))).cloned()).expect("record key present")
                    } else {
                        200
                    };
                    let p = __xar_t18_tmp698;
                    p
                } else {
                    200
                }
            };
            let reaper: Pid<HttpsReaperMsg> = spawn(
                (|| {
                    https_reaper_loop(tcfg, handler, cfg, hs_tmo, self_(), HashMap::new(), None)
                }),
                None
            );
            let specs = vec![
                sup::acr_child_spec(
                    sym("https-listener"),
                    (|| {
                        https_accept_loop_actor(lfd, reaper, poll_ms)
                    })
                )
            ];
            let sup_pid = sup::start_supervisor_typed_opts(sym("one-for-one"), specs, 100, 60);
            let _ready = {
                let __xar_msg = recv_timeout(5000); // recv-match
                match __xar_msg {
                    None => {
                        sym("timeout")
                    }
                    Some(__xar_m) => {
                        if ((is_pair(__xar_m) && (head(__xar_m) == sym("sup-ready")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                            (|p| (p == sup_pid))(head(tail(__xar_m)))) {
                            let p = head(tail(__xar_m));
                            sym("ok")
                        } else {
                            None
                        }
                    }
                }
            };
            HashMap::from([
                (sym(":lfd"), lfd),
                (sym(":port"), bound_port),
                (sym(":sup"), sup_pid),
                (sym(":reaper"), reaper),
                (sym(":acceptors"), 1)
            ])
        }
    }

    /// Starts a supervised green-actor HTTPS (TLS 1.3) server on port with handler, Ed25519 cert/seed, and opts.
    /// Returned server handle works with acr-http-port and acr-http-stop.
    // !caps: (!io !fs-ro !actors !e)
    pub fn acr_https_serve_opts<V>(port: i64, handler: impl Fn(HttpReq) -> HashMap<Symbol, V>, cert_der: String, priv_seed: String, opts: Option<HttpStartOpts>) -> Option<HttpServerHandle> {
        let tickets = {
            let __xar_t18_tmp697 = opts;
            if (__xar_t18_tmp697).is_some() {
                let __xar_t18_tmp698 = if (__xar_t18_tmp697).as_ref().map_or(false, |__m| __m.contains_key(&(sym(":tls-session-tickets")))) {
                    (__xar_t18_tmp697).as_ref().and_then(|__m| __m.get(&(sym(":tls-session-tickets"))).cloned()).expect("record key present")
                } else {
                    None
                };
                let enabled = __xar_t18_tmp698;
                enabled
            } else {
                None
            }
        };
        let topts = if al_truthy(&(tickets)) {
            HashMap::from([(sym("session-tickets"), "true")])
        } else {
            HashMap::new()
        };
        let __xar_t18_tmp697 = tls::acr_tls_server_cfg_opts(cert_der, priv_seed, topts);
        if (__xar_t18_tmp697).is_none() {
            None
        } else {
            let tcfg = __xar_t18_tmp697;
            https_start_impl(port, handler, tcfg, opts)
        }
    }

    /// Starts a supervised green-actor HTTPS (TLS 1.3) server on port with default options.
    // !caps: (!io !fs-ro !actors !e)
    pub fn acr_https_serve<V>(port: i64, handler: impl Fn(HttpReq) -> HashMap<Symbol, V>, cert_der: String, priv_seed: String) -> Option<HttpServerHandle> {
        acr_https_serve_opts(port, handler, cert_der, priv_seed, HashMap::new())
    }

    /// Starts a supervised HTTPS server dispatching routes via acr-http-router with custom options.
    // !caps: (!io !fs-ro !actors !dyn)
    pub fn acr_https_serve_routes_opts<E>(port: i64, routes: Vec<E>, cert_der: String, priv_seed: String, opts: Option<HttpStartOpts>) -> Option<HttpServerHandle> {
        acr_https_serve_opts(port, acr_http_router(routes), cert_der, priv_seed, opts)
    }

    /// Starts a supervised HTTPS server dispatching routes via acr-http-router with default options.
    // !caps: (!io !fs-ro !actors !dyn)
    pub fn acr_https_serve_routes<E>(port: i64, routes: Vec<E>, cert_der: String, priv_seed: String) -> Option<HttpServerHandle> {
        acr_https_serve_opts(port, acr_http_router(routes), cert_der, priv_seed, HashMap::new())
    }

    /// Performs an HTTP/1.1 request to host:port with method, path, headers map, body, and timeout-ms.
    /// Supports Content-Length and Transfer-Encoding: chunked responses; returns HttpClientResp or nil.
    /// Returns nil without connecting when method is not a token or path/host hold SP, CTL, or DEL bytes,
    /// so caller-supplied strings can never inject extra header lines or a second pipelined request.
    // !caps: !io
    pub fn acr_http_request<K, U>(host: String, port: i64, method: String, path: String, headers: Option<HashMap<K, U>>, body: String, timeout_ms: i64) -> Option<HttpClientResp> {
        hc::http_request_impl(host, port, method, path, headers, body, timeout_ms)
    }

    /// Convenience HTTP/1.1 GET client returning response record or nil on error.
    // !caps: !io
    pub fn acr_http_get(host: String, port: i64, path: String) -> Option<HttpClientResp> {
        acr_http_request(host, port, "GET", path, HashMap::new(), "", 10000)
    }

    /// Convenience HTTP/1.1 POST client returning response record or nil on error.
    // !caps: !io
    pub fn acr_http_post<K, U>(host: String, port: i64, path: String, headers: Option<HashMap<K, U>>, body: String) -> Option<HttpClientResp> {
        acr_http_request(host, port, "POST", path, headers, body, 10000)
    }

    /// Performs a one-shot pinned HTTPS/1.1 request returning the full HttpClientResp or nil.
    /// Pins server identity to the 32-byte Ed25519 public key expected-pub and validates request inputs.
    // !caps: (!io !fs-ro)
    pub fn acr_https_fetch_pinned<K, U>(host: String, port: i64, method: String, path: String, headers: Option<HashMap<K, U>>, body: String, expected_pub: String, timeout_ms: i64) -> Option<HttpClientResp> {
        hc::https_fetch_pinned_impl(host, port, method, path, headers, body, expected_pub, timeout_ms)
    }

    /// Opens a persistent pinned TLS 1.3 HTTPS keep-alive session to host:port.
    // !caps: (!io !fs-ro)
    pub fn acr_https_connect_pinned(host: String, port: i64, expected_pub: String, timeout_ms: i64) -> Option<HttpsSession> {
        if (!(al_truthy(&(wire_atom_p(host))) && (expected_pub.len() == 32))) {
            None
        } else {
            let __xar_t18_tmp697 = tls::acr_tls_connect_pinned(host, port, expected_pub, timeout_ms);
            if (__xar_t18_tmp697).is_none() {
                None
            } else {
                let conn = __xar_t18_tmp697;
                make_httpssession(conn, host, port, "")
            }
        }
    }

    /// Internal implementation of acr-https-session-request returning (? (pair HttpsSession HttpClientResp)).
    /// Always closes the session TLS connection on invalid inputs or framing/read error before returning nil.
    // local
    // !caps: !io
    fn https_session_request_impl<K, U>(sess: HttpsSession, method: String, path: String, headers: Option<HashMap<K, U>>, body: String, timeout_ms: i64) -> Option<(HttpsSession, HttpClientResp)> {
        let req_path = (if (stringp(path) && (path.len() > 0)) { path } else { "/" });
        if (!(stringp(method) &&
            al_truthy(&(http_token_range_p(method, 0, method.len()))) &&
            al_truthy(&(wire_atom_p(req_path))))) {
            tls::acr_tls_close(httpssession_conn(sess));
            None
        } else {
            let conn = httpssession_conn(sess);
            let host = httpssession_host(sess);
            let port = httpssession_port(sess);
            let buf = httpssession_buf(sess);
            let wire = hc::format_http_request_wire(host, port, method, req_path, headers, body, true);
            let __xar_t18_tmp697 = tls::acr_tls_write(conn, wire);
            if (__xar_t18_tmp697).is_none() {
                None
            } else {
                let c2 = __xar_t18_tmp697;
                let rr = hc::tls_read_http_response_loop(c2, buf, method, timeout_ms, 16);
                let resp = al_at(rr, 1);
                if (al_eq(al_at(rr, 0), sym("ok")) && (!resp.is_none())) {
                    cons(make_httpssession(al_at(rr, 3), host, port, al_at(rr, 2)), resp)
                } else {
                    tls::acr_tls_close(al_at(rr, 3));
                    None
                }
            }
        }
    }

    /// Sends one HTTP/1.1 keep-alive request on an open pinned HttpsSession.
    /// Returns (cons updated-session response-record) on success, or nil on error (closing the session socket).
    // !caps: !io
    pub fn acr_https_session_request<K, U>(sess: HttpsSession, method: String, path: String, headers: Option<HashMap<K, U>>, body: String, timeout_ms: i64) -> Option<(HttpsSession, HttpClientResp)> {
        https_session_request_impl(sess, method, path, headers, body, timeout_ms)
    }

    /// Cleanly closes a persistent pinned HttpsSession with authenticated TLS 1.3 close_notify.
    // !caps: !io
    pub fn acr_https_session_close(sess: HttpsSession) -> bool {
        tls::acr_tls_close(httpssession_conn(sess))
    }

    /// Starts a supervised HTTP/1.1 server with 1..16 listeners on the same bind address.
    // !caps: (!io !actors !e)
    pub fn acr_http_serve_multi<V>(port: i64, handler: impl Fn(HttpReq) -> HashMap<Symbol, V>, n_acceptors: i64, opts: Option<HttpStartOpts>) -> Option<HttpServerHandle> {
        http_start_impl(port, handler, opts, (if (n_acceptors < 1) { 1 } else { (if (n_acceptors > 16) { 16 } else { n_acceptors }) }), true)
    }

    /// Unclaimed checkouts are retained until reconciliation, release, or sweep expiry.
    /// Each pending entry stores #(fd deadline claim-nonce) keyed by caller PID.
    pub type HttpPoolPending = HashMap<Pid<HttpPoolReply>, (i64, i64, i64)>;

    /// Sweeps unclaimed checkouts 30 s after their deadline so queued claims have time to land.
    /// Checkout reconciliation, explicit release and graceful stop still close immediately.
    // local
    // !caps: !io
    fn pool_expire_pending(pending: HttpPoolPending, keys: Vec<Pid<HttpPoolReply>>, now: i64, stop: bool) -> HttpPoolPending {
        if keys.is_none() {
            pending
        } else {
            let entry = pending.get(head(keys));
            if (al_truthy(&(stop)) || (al_wrap((al_at(entry, 1) + 30000000000)) <= now)) {
                net::acr_tcp_close(al_at(entry, 0));
                pool_expire_pending(map_del(pending, head(keys)), tail(keys), now, stop)
            } else {
                pool_expire_pending(pending, tail(keys), now, stop)
            }
        }
    }

    /// Only manages idle ownership and statistics; no connect/read/write can stall other callers.
    /// Full map sweeps run on idle timeout, every 64 messages, or on stats/stop; checkout and
    /// full-origin checkin still enforce exact per-entry expiry and pending reconciliation immediately.
    // local
    // !caps: (!io !actors)
    fn pool_actor_loop(limit: i64, idle_ns: i64, old_idle: hc::Httppoolidle, old_pending: HttpPoolPending, hits: i64, misses: i64, sweep_cnt: i64, seq: i64) -> Symbol {
        let got = recv_timeout(1000);
        let now = net::acr_monotonic_ns();
        let sweep_due = (got.is_none() || (sweep_cnt >= 63));
        let next_sweep = (if al_truthy(&(sweep_due)) { 0 } else { al_wrap((sweep_cnt + 1)) });
        let idle = if (al_truthy(&(sweep_due)) && (old_idle.len() > 0)) {
            hc::pool_expire_idle(old_idle, map_keys(old_idle), now, None)
        } else {
            old_idle
        };
        let pending = if (al_truthy(&(sweep_due)) && (old_pending.len() > 0)) {
            pool_expire_pending(old_pending, map_keys(old_pending), now, None)
        } else {
            old_pending
        };
        match (if got.is_none() { None } else { tail(got) }) {
            acr_http::HttpPoolCmd::HttpPoolCheckout(reply_to, nonce, key, deadline) => {
                let entries = al_map_get_or(idle, key, None);
                let popped = if (entries.is_none() || (now >= deadline)) {
                    cons(None, entries)
                } else {
                    hc::pool_pop_live(entries, now)
                };
                let cached = head(popped);
                let rem_entries = tail(popped);
                let rest = (if entries.is_none() { idle } else { (if rem_entries.is_none() { map_del(idle, key) } else { (if (cached.is_none() && (now >= deadline)) { idle } else { map_put(idle, key, rem_entries) }) }) });
                let prev_pend = al_map_get_or(pending, reply_to, None);
                let pending1 = if prev_pend.is_none() {
                    pending
                } else {
                    {
                        net::acr_tcp_close(al_at(prev_pend, 0));
                        map_del(pending, reply_to)
                    }
                };
                let next_seq = (if cached.is_none() { seq } else { al_wrap((seq + 1)) });
                let next_pending = if cached.is_none() {
                    pending1
                } else {
                    map_put(pending1, reply_to, vec![cached, deadline, next_seq])
                };
                send(
                    reply_to,
                    acr_http::HttpPoolReply::HttpPoolSocket(
                        self_(),
                        nonce,
                        (if cached.is_none() { 0 } else { next_seq }),
                        cached
                    )
                );
                pool_actor_loop(limit, idle_ns, rest, next_pending, hits, misses, next_sweep, next_seq)
            }
            acr_http::HttpPoolCmd::HttpPoolClaim(reply_to, claim_nonce) => {
                let cur = al_map_get_or(pending, reply_to, None);
                pool_actor_loop(limit, idle_ns, idle, if ((!cur.is_none()) && (al_at(cur, 2) == claim_nonce)) {
                    map_del(pending, reply_to)
                } else {
                    pending
                }, hits, misses, next_sweep, seq)
            }
            acr_http::HttpPoolCmd::HttpPoolRelease(reply_to, claim_nonce) => {
                let cur = al_map_get_or(pending, reply_to, None);
                if ((!cur.is_none()) && (al_at(cur, 2) == claim_nonce)) {
                    net::acr_tcp_close(al_at(cur, 0));
                    pool_actor_loop(limit, idle_ns, idle, map_del(pending, reply_to), hits, misses, next_sweep, seq)
                } else {
                    pool_actor_loop(limit, idle_ns, idle, pending, hits, misses, next_sweep, seq)
                }
            }
            acr_http::HttpPoolCmd::HttpPoolCheckin(reply_to, nonce, key, fd, hit, miss) => {
                let entries = al_map_get_or(idle, key, None);
                let live = if ((!fd.is_none()) && (idle_ns > 0) && (entries.len() >= limit)) {
                    hc::pool_expire_entries(entries, now, None)
                } else {
                    entries
                };
                let retain = ((!fd.is_none()) && ((idle_ns > 0) && (live.len() < limit)));
                let next_idle = (if al_truthy(&(retain)) { if fd.is_none() {
                    idle
                } else {
                    map_put(idle, key, cons(cons(fd, al_wrap((now + idle_ns))), live))
                } } else { (if ((!entries.is_none()) && live.is_none()) { map_del(idle, key) } else { (if ((!entries.is_none()) && (live.len() < entries.len())) { map_put(idle, key, live) } else { idle }) }) });
                if ((!fd.is_none()) && (!al_truthy(&(retain)))) {
                    net::acr_tcp_close(fd);
                }
                send(reply_to, acr_http::HttpPoolReply::HttpPoolReturned(self_(), nonce));
                pool_actor_loop(limit, idle_ns, next_idle, pending, (if al_truthy(&(hit)) { al_wrap((hits + 1)) } else { hits }), (if al_truthy(&(miss)) { al_wrap((misses + 1)) } else { misses }), next_sweep, seq)
            }
            acr_http::HttpPoolCmd::HttpPoolStats(reply_to, nonce) => {
                let s_idle = if ((!al_truthy(&(sweep_due))) && (idle.len() > 0)) {
                    hc::pool_expire_idle(idle, map_keys(idle), now, None)
                } else {
                    idle
                };
                let s_pending = if ((!al_truthy(&(sweep_due))) && (pending.len() > 0)) {
                    pool_expire_pending(pending, map_keys(pending), now, None)
                } else {
                    pending
                };
                send(
                    reply_to,
                    acr_http::HttpPoolReply::HttpPoolCounts(
                        self_(),
                        nonce,
                        HashMap::from([
                            (sym("hits"), hits),
                            (sym("misses"), misses),
                            (sym("idle"), hc::pool_idle_count(s_idle, map_keys(s_idle)))
                        ])
                    )
                );
                pool_actor_loop(limit, idle_ns, s_idle, s_pending, hits, misses, 0, seq)
            }
            acr_http::HttpPoolCmd::HttpPoolStop(reply_to, nonce) => {
                hc::pool_expire_idle(idle, map_keys(idle), now, true);
                pool_expire_pending(pending, map_keys(pending), now, true);
                send(reply_to, acr_http::HttpPoolReply::HttpPoolStopped(self_(), nonce));
                sym("stopped")
            }
            _ => {
                pool_actor_loop(limit, idle_ns, idle, pending, hits, misses, next_sweep, seq)
            }
        }
    }

    /// Wait up to rem-ms for a matching HttpPoolReply from pool, fast-failing if pool dies mid-RPC (zero leaked monitors).
    // local
    // !caps: !actors
    fn pool_await_reply(pool: Pid<HttpPoolCmd>, nonce: i64, slice: i64, rem: i64) -> Option<HttpPoolReply> {
        let w = (if (rem < slice) { rem } else { slice });
        let got = {
            let __xar_msg = recv_timeout(w); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_http::HttpPoolReply::HttpPoolSocket(from, tag, cn, fd) if ((from == pool) && (tag == nonce)) => {
                            acr_http::HttpPoolReply::HttpPoolSocket(from, tag, cn, fd)
                        }
                        acr_http::HttpPoolReply::HttpPoolReturned(from, tag) if ((from == pool) && (tag == nonce)) => {
                            acr_http::HttpPoolReply::HttpPoolReturned(from, tag)
                        }
                        acr_http::HttpPoolReply::HttpPoolCounts(from, tag, c) if ((from == pool) && (tag == nonce)) => {
                            acr_http::HttpPoolReply::HttpPoolCounts(from, tag, c)
                        }
                        _ => None
                    }
                }
            }
        };
        if (!got.is_none()) {
            got
        } else if (al_wrap((rem - w)) <= 0) {
            None
        } else if al_truthy(&(__acr_rt_pid_alive(pool))) {
            pool_await_reply(pool, nonce, (if (slice < 250) { al_wrap((slice * 2)) } else { 500 }), al_wrap((rem - w)))
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_http::HttpPoolReply::HttpPoolSocket(from, tag, cn, fd) if ((from == pool) && (tag == nonce)) => {
                            acr_http::HttpPoolReply::HttpPoolSocket(from, tag, cn, fd)
                        }
                        acr_http::HttpPoolReply::HttpPoolReturned(from, tag) if ((from == pool) && (tag == nonce)) => {
                            acr_http::HttpPoolReply::HttpPoolReturned(from, tag)
                        }
                        acr_http::HttpPoolReply::HttpPoolCounts(from, tag, c) if ((from == pool) && (tag == nonce)) => {
                            acr_http::HttpPoolReply::HttpPoolCounts(from, tag, c)
                        }
                        _ => None
                    }
                }
            }
        }
    }

    /// Runs caller-owned I/O and retries a failed cached exchange once, only for GET/HEAD/OPTIONS.
    // local
    // !caps: (!io !actors)
    fn pool_caller_exchange(pool: Pid<HttpPoolCmd>, key: String, cached: Option<i64>, host: String, port: i64, method: String, wire: String, timeout_ms: i64) -> Option<HttpClientResp> {
        let clean = ((!cached.is_none()) && (net::acr_tcp_read_opt(cached, 1, 0)).is_none());
        let fd = if al_truthy(&(clean)) {
            cached
        } else {
            {
                if (!cached.is_none()) {
                    net::acr_tcp_close(cached);
                }
                net::acr_tcp_connect_opt(host, port, timeout_ms)
            }
        };
        let first = if fd.is_none() {
            vec![None, None, None]
        } else {
            hc::pool_exchange(fd, wire, method, timeout_ms)
        };
        let retry = if al_truthy(&(clean)) {
            (
                ((!(al_truthy(&(al_at(first, 2))))) || (al_at(first, 0)).is_none()) &&
                ((method == "GET") || ((method == "HEAD") || (method == "OPTIONS")))
            )
        } else {
            None
        };
        let fresh = if al_truthy(&(retry)) {
            {
                if (!fd.is_none()) {
                    net::acr_tcp_close(fd);
                }
                net::acr_tcp_connect_opt(host, port, timeout_ms)
            }
        } else {
            fd
        };
        let result = if al_truthy(&(retry)) {
            if fresh.is_none() {
                vec![None, None, None]
            } else {
                hc::pool_exchange(fresh, wire, method, timeout_ms)
            }
        } else {
            first
        };
        let retain = (if (!fresh.is_none()) { al_at(result, 1) } else { None });
        let hit = if al_truthy(&(clean)) {
            (if al_truthy(&(al_at(first, 2))) { (!((al_at(first, 0)).is_none())) } else { None })
        } else {
            None
        };
        if ((!fresh.is_none()) && (!al_truthy(&(retain)))) {
            net::acr_tcp_close(fresh);
        }
        if (!al_truthy(&(__acr_rt_pid_alive(pool)))) {
            if (al_truthy(&(retain)) && (!fresh.is_none())) {
                net::acr_tcp_close(fresh);
            }
        } else {
            let nonce = net::acr_monotonic_ns();
            send(
                pool,
                acr_http::HttpPoolCmd::HttpPoolCheckin(
                    self_(),
                    nonce,
                    key,
                    (if al_truthy(&(retain)) { fresh } else { None }),
                    hit,
                    (if (!al_truthy(&(clean))) { true } else { retry })
                )
            );
            if ((pool_await_reply(pool, nonce, 25, 2000)).is_none() &&
                al_truthy(&(retain)) &&
                (!fresh.is_none())) {
                net::acr_tcp_close(fresh);
            }
        }
        al_at(result, 0)
    }

    /// Starts a bounded per-origin idle pool; caller actors perform exchanges concurrently.
    // !caps: (!io !actors)
    pub fn acr_http_pool_start(max_idle_per_host: i64, idle_timeout_ms: i64) -> Pid<HttpPoolCmd> {
        let idle_ms = (if ((max_idle_per_host <= 0) || (idle_timeout_ms < 0)) { 0 } else { (if (idle_timeout_ms > 86400000) { 86400000 } else { idle_timeout_ms }) });
        spawn(
            (|| {
                pool_actor_loop(max_idle_per_host, al_wrap((idle_ms * 1000000)), HashMap::new(), HashMap::new(), 0, 0, 0, 0)
            }),
            None
        )
    }

    /// Validates framing, checks out an idle socket, then performs TCP I/O in the caller.
    // local
    // !caps: (!io !actors)
    fn pool_request_impl<K, U>(pool: Pid<HttpPoolCmd>, host: String, port: i64, method: String, path: String, headers: Option<HashMap<K, U>>, body: String, timeout_ms: i64) -> Option<HttpClientResp> {
        let req_path = (if (path.len() > 0) { path } else { "/" });
        if ((!al_truthy(&(__acr_rt_pid_alive(pool)))) ||
            (!(al_truthy(&(http_token_range_p(method, 0, method.len()))) &&
                al_truthy(&(wire_atom_p(req_path))) &&
                al_truthy(&(wire_atom_p(host))) &&
                (headers.is_none() || al_truthy(&(hc::pool_headers_safe_p(headers, map_keys(headers)))))))) {
            None
        } else {
            let wire = hc::format_http_request_wire(host, port, method, req_path, headers, body, true);
            let nonce = net::acr_monotonic_ns();
            let key = concat(host, ":", port.to_string());
            let io_ms = (if (timeout_ms < 0) { 15000 } else { (if (timeout_ms > 86400000) { 86400000 } else { timeout_ms }) });
            let deadline = al_wrap((nonce + 2000000000));
            send(pool, acr_http::HttpPoolCmd::HttpPoolCheckout(self_(), nonce, key, deadline));
            let rep = pool_await_reply(pool, nonce, 25, 2000);
            if rep.is_none() {
                None
            } else {
                match rep {
                    acr_http::HttpPoolReply::HttpPoolSocket(_, _, claim_nonce, fd) => {
                        if (net::acr_monotonic_ns() >= al_wrap((deadline - 50000000))) {
                            if (!fd.is_none()) {
                                send(pool, acr_http::HttpPoolCmd::HttpPoolRelease(self_(), claim_nonce));
                            }
                            None
                        } else {
                            if (!fd.is_none()) {
                                send(pool, acr_http::HttpPoolCmd::HttpPoolClaim(self_(), claim_nonce));
                            }
                            pool_caller_exchange(pool, key, fd, host, port, method, wire, io_ms)
                        }
                    }
                    _ => {
                        None
                    }
                }
            }
        }
    }

    /// Returns the response or nil; rejects caller Transfer-Encoding, Content-Length and Connection headers.
    // !caps: (!io !actors)
    pub fn acr_http_pool_request<K, U>(pool: Pid<HttpPoolCmd>, host: String, port: i64, method: String, path: String, headers: Option<HashMap<K, U>>, body: String, timeout_ms: i64) -> Option<HttpClientResp> {
        pool_request_impl(pool, host, port, method, path, headers, body, timeout_ms)
    }

    /// Returns counts of reused, newly opened, and currently cached sockets (zero map if pool is stopped).
    // !caps: (!io !actors)
    pub fn acr_http_pool_stats(pool: Pid<HttpPoolCmd>) -> HashMap<Symbol, i64> {
        if (!al_truthy(&(__acr_rt_pid_alive(pool)))) {
            HashMap::from([(sym("hits"), 0), (sym("misses"), 0), (sym("idle"), 0)])
        } else {
            let nonce = sys_time_ns();
            send(pool, acr_http::HttpPoolCmd::HttpPoolStats(self_(), nonce));
            let rep = pool_await_reply(pool, nonce, 25, 2000);
            if rep.is_none() {
                HashMap::from([(sym("hits"), 0), (sym("misses"), 0), (sym("idle"), 0)])
            } else {
                match rep {
                    acr_http::HttpPoolReply::HttpPoolCounts(_, _, counts) => {
                        counts
                    }
                    _ => {
                        HashMap::from([(sym("hits"), 0), (sym("misses"), 0), (sym("idle"), 0)])
                    }
                }
            }
        }
    }

    /// Stops the pool, releasing idle sockets and consuming its DOWN notice before returning (zero stale mail).
    // !caps: (!io !actors)
    pub fn acr_http_pool_stop(pool: Pid<HttpPoolCmd>) -> bool {
        if (!al_truthy(&(__acr_rt_pid_alive(pool)))) {
            None
        } else {
            let nonce = sys_time_ns();
            monitor(pool);
            send(pool, acr_http::HttpPoolCmd::HttpPoolStop(self_(), nonce));
            let __xar_msg = recv_timeout(2000); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if (matches!(__xar_m, acr_http::HttpPoolReply::HttpPoolStopped(..)) &&
                        (|from, tag| ((from == pool) && (tag == nonce)))(__xar_m.from, __xar_m.nonce)) {
                        let from = __xar_m.from;
                        let tag = __xar_m.nonce;
                        {
                            let __xar_msg_2 = recv_timeout(2000); // recv-match
                            match __xar_msg_2 {
                                None => {
                                    None;
                                }
                                Some(__xar_m_2) => {
                                    if ((is_pair(__xar_m_2) && (head(__xar_m_2) == sym("down")) && (is_pair(tail(__xar_m_2)) && (is_pair(tail(tail(__xar_m_2))) && tail(tail(tail(__xar_m_2))).is_none()))) &&
                                        (|p| (p == pool))(head(tail(__xar_m_2)))) {
                                        let p = head(tail(__xar_m_2));
                                        true;
                                    }
                                }
                            }
                        }
                        true
                    } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| (p == pool))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        None
                    } else {
                        None
                    }
                }
            }
        }
    }

}

