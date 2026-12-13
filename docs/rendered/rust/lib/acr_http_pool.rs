// [Alien pure view (rust) | 112 fns, 17 structs | 70 effectful]
// effects: spawn=4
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

pub mod acr_http_pool {
    // export: httppoolopts, make-httppoolopts, httppoolopts-max-conns-per-origin, httppoolopts-max-idle-ms, httppoolopts-request-timeout-ms, httppoolopts-max-concurrent-streams, httppoolopts-tls-opts, httppoolresp, make-httppoolresp, httppoolresp-status, httppoolresp-headers, httppoolresp-body, httppoolresp-reused, httppoolresp-resumed, httppoolresp-protocol, httppoolstats, make-httppoolstats, httppoolstats-requests, httppoolstats-connects, httppoolstats-reuses, httppoolstats-stale-retries, httppoolstats-idle-evictions, httppoolstats-psk-resumptions, httppoolstats-psk-tickets-cached, httppoolstats-h2-conns-opened, httppoolstats-h2-streams-muxed, httppoolstats-idle-conns, httppoolstats-active-conns, httppool, httppooldial, make-httppooldial, httppooldial-dial-ip, httppooldial-authority, httppooldial-partition-key, httppooldial-tls-opts, httppooldial-max-response-bytes, http-pool-default-opts, http-pool-new, http-pool-request, http-pool-request-opts, http-pool-dial, http-pool-dial-error, http-pool-request-pinned, http-pool-stats, http-pool-close, httppoolreqopts, make-httppoolreqopts, httppoolreqopts-p, httppoolreqopts-deadline-ns, httppoolreqopts-max-header-bytes, httppoolreqopts-max-response-bytes, httppoolreqopts-no-reuse, http-pool-req-opts-default, httppoolrespex, make-httppoolrespex, httppoolrespex-p, httppoolrespex-status, httppoolrespex-header-list, httppoolrespex-head-bytes, httppoolrespex-body, httppoolerr, poolerrinvalid, poolerrtrust, poolerrconnect, poolerrtlsorconnect, poolerrreset0, poolerrreset, poolerrtimeout, poolerrheadtoolarge, poolerrbodytoolarge, poolerrprotocol, poolerrbusy, poolerrclosed, http-pool-request-pinned-ex

    use result as res;

    use acr_net as net;

    use acr_tls as tls;

    use acr_tls_asn1 as asn1;

    use acr_tls_psk as psk;

    use acr_http_parse as hp;

    use acr_http_client as hc;

    use acr_h2 as h2;

    use acr_grpc_tls as gt;

    /// Heterogeneous response map value type returned by acr_http_client readers.
    pub type RespVal = AlienVal<(i64, String, HashMap<String, String>)>;

    /// Pool configuration bounds and default TLS client options.
    pub struct HttpPoolOpts {
        pub max_conns_per_origin: i64,
        pub max_idle_ms: i64,
        pub request_timeout_ms: i64,
        pub max_concurrent_streams: i64,
        pub tls_opts: HashMap<Symbol, String>,
    }

    pub fn make_httppoolopts(max_conns_per_origin: i64, max_idle_ms: i64, request_timeout_ms: i64, max_concurrent_streams: i64, tls_opts: HashMap<Symbol, String>) -> HttpPoolOpts {
        HttpPoolOpts { max_conns_per_origin, max_idle_ms, request_timeout_ms, max_concurrent_streams, tls_opts }
    }

    /// Strongly-typed pooled HTTP/HTTPS/H2 response with reuse, PSK resumption, and protocol telemetry.
    pub struct HttpPoolResp {
        pub status: i64,
        pub headers: HashMap<String, String>,
        pub body: String,
        pub reused: bool,
        pub resumed: bool,
        pub protocol: String,
    }

    pub fn make_httppoolresp(status: i64, headers: HashMap<String, String>, body: String, reused: bool, resumed: bool, protocol: String) -> HttpPoolResp {
        HttpPoolResp { status, headers, body, reused, resumed, protocol }
    }

    /// Opt-in pinned dial target: dial-ip (IPv4 literal) is dialed verbatim, authority ("host[:port]") is sent as
    /// Host / :authority with its host as TLS SNI, partition-key isolates per top-level site, tls-opts overlays the
    /// pool TLS options, and max-response-bytes > 0 caps the returned body (0 keeps the 16 MiB reader bound).
    pub struct HttpPoolDial {
        pub dial_ip: String,
        pub authority: String,
        pub partition_key: String,
        pub tls_opts: HashMap<Symbol, String>,
        pub max_response_bytes: i64,
    }

    pub fn make_httppooldial(dial_ip: String, authority: String, partition_key: String, tls_opts: HashMap<Symbol, String>, max_response_bytes: i64) -> HttpPoolDial {
        HttpPoolDial { dial_ip, authority, partition_key, tls_opts, max_response_bytes }
    }

    /// Aggregate runtime statistics snapshot returned by http-pool-stats.
    pub struct HttpPoolStats {
        pub requests: i64,
        pub connects: i64,
        pub reuses: i64,
        pub stale_retries: i64,
        pub idle_evictions: i64,
        pub psk_resumptions: i64,
        pub psk_tickets_cached: i64,
        pub h2_conns_opened: i64,
        pub h2_streams_muxed: i64,
        pub idle_conns: i64,
        pub active_conns: i64,
    }

    pub fn make_httppoolstats(requests: i64, connects: i64, reuses: i64, stale_retries: i64, idle_evictions: i64, psk_resumptions: i64, psk_tickets_cached: i64, h2_conns_opened: i64, h2_streams_muxed: i64, idle_conns: i64, active_conns: i64) -> HttpPoolStats {
        HttpPoolStats { requests, connects, reuses, stale_retries, idle_evictions, psk_resumptions, psk_tickets_cached, h2_conns_opened, h2_streams_muxed, idle_conns, active_conns }
    }

    /// Monotonic checkout token allocator messages.
    #[derive(Debug, Clone, PartialEq)]
    pub enum TokReply {
        TokVal(i64),
    }

    #[derive(Debug, Clone, PartialEq)]
    pub enum TokCmd {
        TokNext(Pid<TokReply>),
        TokStop,
    }

    /// Opaque handle to an actor-supervised connection pool.
    pub struct HttpPool {
        pub coord: Pid<PoolCmd>,
        pub tok_gen: Pid<TokCmd>,
        pub opts: HttpPoolOpts,
    }

    pub fn make_httppool(coord: Pid<PoolCmd>, tok_gen: Pid<TokCmd>, opts: HttpPoolOpts) -> HttpPool {
        HttpPool { coord, tok_gen, opts }
    }

    /// Default pool configuration: 8 conns/origin, 30 s idle TTL, 10 s request timeout, 100 H2 streams/conn.
    pub fn http_pool_default_opts() -> HttpPoolOpts {
        make_httppoolopts(8, 30000, 10000, 100, HashMap::new())
    }

    /// Clamp positive option value into [lo, hi], substituting dflt when non-positive.
    // local
    fn clamp_pos(v: i64, dflt: i64, lo: i64, hi: i64) -> i64 {
        let x = (if (v > 0) { v } else { dflt });
        if (x < lo) {
            lo
        } else if (x > hi) {
            hi
        } else {
            x
        }
    }

    /// Normalize user pool options into safe operational bounds.
    // local
    fn norm_opts(o: HttpPoolOpts) -> HttpPoolOpts {
        make_httppoolopts(
            clamp_pos(httppoolopts_max_conns_per_origin(o), 8, 1, 256),
            clamp_pos(httppoolopts_max_idle_ms(o), 30000, 10, 86400000),
            clamp_pos(httppoolopts_request_timeout_ms(o), 10000, 50, 86400000),
            clamp_pos(httppoolopts_max_concurrent_streams(o), 100, 1, 1024),
            httppoolopts_tls_opts(o)
        )
    }

    /// Actor loop handing out strictly monotonic 64-bit sequence tokens; exits when coord stops or TokStop arrives.
    // local
    // !caps: !actors
    fn tok_gen_loop(seq: i64, coord: Pid<PoolCmd>) -> Symbol {
        let __xar_msg = recv(); // recv-match
        if matches!(__xar_msg, acr_http_pool::TokCmd::TokNext(..)) {
            let reply_to = __xar_msg.reply_to;
            send(reply_to, acr_http_pool::TokReply::TokVal(seq));
            tok_gen_loop(al_wrap((seq + 1)), coord)
        } else if matches!(__xar_msg, acr_http_pool::TokCmd::TokStop) {
            sym("stopped")
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|p| (p == coord))(head(tail(__xar_msg)))) {
            let p = head(tail(__xar_msg));
            sym("stopped")
        } else {
            None
        }
    }

    /// Allocate the next globally unique monotonic token for pool, or -1 if the pool is already stopped.
    // local
    // !caps: !actors
    fn next_tok(pool: HttpPool) -> i64 {
        let me: Pid<TokReply> = self_();
        send(httppool_tok_gen(pool), acr_http_pool::TokCmd::TokNext(me));
        let __xar_msg = recv_timeout(2000); // recv-match
        match __xar_msg {
            None => {
                -1
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_http_pool::TokReply::TokVal(t0) => {
                        t0
                    }
                }
            }
        }
    }

    /// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to the runtime's registration-free liveness probe
    /// (no monitor): whether a local pid names a live actor.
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

    /// Compare two ASCII/UTF-8 strings lexicographically by byte value.
    // local
    fn str_lt_loop(a: String, b: String, i: i64, na: i64, nb: i64) -> bool {
        if ((i >= na) && (i >= nb)) {
            None
        } else if (i >= na) {
            true
        } else if (i >= nb) {
            None
        } else if (al_at(a, i) < al_at(b, i)) {
            true
        } else if (al_at(a, i) > al_at(b, i)) {
            None
        } else {
            str_lt_loop(a, b, al_wrap((i + 1)), na, nb)
        }
    }

    /// Reverse-prepend a prefix of (key-str . sym) pairs onto tail in O(1) stack.
    // local
    fn rev_sym_onto(pre: Vec<(String, Symbol)>, tail_2: Vec<(String, Symbol)>) -> Vec<(String, Symbol)> {
        if pre.is_none() {
            tail_2
        } else {
            rev_sym_onto(tail(pre), cons(head(pre), tail_2))
        }
    }

    /// Tail-recursive insertion of (cons key-str sym) into a sorted list ascending by key-str (O(1) stack).
    // local
    fn insert_sym_key_loop(item: (String, Symbol), xs: Vec<(String, Symbol)>, pre: Vec<(String, Symbol)>) -> Vec<(String, Symbol)> {
        if xs.is_none() {
            rev_sym_onto(pre, vec![item])
        } else if al_truthy(&(str_lt_loop(item.0, head(xs).0, 0, item.0.len(), head(xs).0.len()))) {
            rev_sym_onto(pre, cons(item, xs))
        } else {
            insert_sym_key_loop(item, tail(xs), cons(head(xs), pre))
        }
    }

    /// Insert (cons key-str sym) into a sorted list ascending by key-str.
    // local
    fn insert_sym_key(item: (String, Symbol), xs: Vec<(String, Symbol)>) -> Vec<(String, Symbol)> {
        insert_sym_key_loop(item, xs, None)
    }

    /// Sort symbol keys deterministically by their string names.
    // local
    fn sort_sym_keys(ks: Vec<Symbol>, acc: Vec<(String, Symbol)>) -> Vec<(String, Symbol)> {
        if ks.is_none() {
            acc
        } else {
            let k = head(ks);
            sort_sym_keys(tail(ks), insert_sym_key(cons(k.to_string(), k), acc))
        }
    }

    /// Hash every sorted TLS security option key/value pair into acc.
    // local
    fn hash_tls_opts_loop(m: HashMap<Symbol, String>, ks: Vec<(String, Symbol)>, acc: Vec<String>) -> Vec<String> {
        if ks.is_none() {
            reverse(acc)
        } else {
            let k = tail(head(ks));
            let ks0 = head(head(ks));
            let v = m.get(k);
            hash_tls_opts_loop(m, tail(ks), cons(concat(sha256(ks0), sha256(v)), acc))
        }
    }

    /// Compute a canonical 32-byte SHA-256 digest binding scheme, host, port, SNI, ALPN, and ALL TLS security
    /// options (excluding transient 'session-ticket and 'timeout-ms) so distinct trust scopes never share conns.
    // local
    fn tls_scope_digest(scheme: String, host: String, port: i64, topts: HashMap<Symbol, String>, alpn: String) -> String {
        let sni = al_map_get_or(topts, sym("sni"), host);
        let insec = if (al_map_get_or(topts, sym("insecure-skip-verify"), "false") == "true") {
            "true"
        } else {
            "false"
        };
        let m0 = map_del(map_del(topts, sym("session-ticket")), sym("timeout-ms"));
        let m1 = map_put(map_put(map_put(m0, sym("sni"), sni), sym("alpn"), alpn), sym("insecure-skip-verify"), insec);
        let sorted = sort_sym_keys(map_keys(m1), None);
        let hdr = concat("alien-http-pool-tls-scope-v1", sha256(scheme), sha256(host), sha256(port.to_string()));
        let parts = hash_tls_opts_loop(m1, sorted, vec![hdr]);
        sha256(bytes_concat(parts))
    }

    /// Canonical origin + security scope key; TLS schemes ("https", "h2") include full TLS scope digest.
    // local
    fn origin_key_for(scheme: String, host: String, port: i64, topts: HashMap<Symbol, String>) -> String {
        if (scheme == "https") {
            concat("https://", host, ":", port.to_string(), "#", tls_scope_digest("https", host, port, topts, "http/1.1"))
        } else if (scheme == "h2") {
            concat("h2://", host, ":", port.to_string(), "#", tls_scope_digest("h2", host, port, topts, "h2"))
        } else {
            concat(scheme, "://", host, ":", port.to_string())
        }
    }

    /// True when s[i, n) holds no control byte, space or DEL (partition keys are opaque visible strings).
    // local
    fn visible_p(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else if ((al_at(s, i) <= 32) || (al_at(s, i) == 127)) {
            None
        } else {
            visible_p(s, al_wrap((i + 1)), n)
        }
    }

    /// Drop every caller header whose OWS-trimmed name is "host" (any case) so only the pinned authority is sent.
    // local
    fn strip_host_headers(hdrs: HashMap<String, String>, ks: Vec<String>, acc: HashMap<String, String>) -> HashMap<String, String> {
        if ks.is_none() {
            acc
        } else {
            let k = head(ks);
            strip_host_headers(hdrs, tail(ks), if (hp::http_ascii_lower(hp::http_trim_ows(k)) == "host") {
                acc
            } else {
                map_put(acc, k, hdrs.get(k))
            })
        }
    }

    /// Reject caller-controlled HTTP/1.1 framing and connection headers (case-insensitive, OWS-trimmed) so a
    /// caller cannot smuggle pipelined requests or desynchronize keep-alive state on a pooled connection.
    // local
    fn pool_h1_headers_safe_p(headers: HashMap<String, String>, keys: Vec<String>) -> bool {
        if keys.is_none() {
            true
        } else {
            let name = hp::http_ascii_lower(hp::http_trim_ows(head(keys)));
            if (!((name == "transfer-encoding") || (name == "content-length") || (name == "connection"))) {
                pool_h1_headers_safe_p(headers, tail(keys))
            } else {
                None
            }
        }
    }

    /// Pool key binding partition-key, scheme, dial-ip, port, authority, body cap (an H2 connection's max-body) and,
    /// for TLS, the full TLS scope digest; the "dial:" prefix keeps it disjoint from every legacy origin key.
    // local
    fn dial_origin_key(scheme: String, ip: String, port: i64, auth: String, part: String, topts: HashMap<Symbol, String>, cap: i64) -> String {
        let tls_d = (if (scheme == "https") { tls_scope_digest("https", ip, port, topts, "http/1.1") } else { (if (scheme == "h2") { tls_scope_digest("h2", ip, port, topts, "h2") } else { "" }) });
        concat("dial:", scheme, "://", ip, ":", port.to_string(), "#", sha256(
            bytes_concat(
                vec![
                    "alien-http-pool-dial-v1",
                    sha256(scheme),
                    sha256(ip),
                    sha256(port.to_string()),
                    sha256(auth),
                    sha256(part),
                    sha256(tls_d),
                    sha256(cap.to_string())
                ]
            )
        ))
    }

    /// One idle HTTP/1.1 or HTTPS connection awaiting reuse before its expiry deadline.
    #[derive(Debug, Clone, PartialEq)]
    pub enum IdleConn {
        IdleTcp(i64, i64),
        IdleTls(tls::Tlsconnection, i64),
    }

    /// One active multiplexed HTTP/2 client connection for an h2c/h2 origin (draining stops new checkouts).
    pub struct H2Slot {
        pub id: i64,
        pub client: h2::H2client,
        pub in_flight: i64,
        pub last_used_ns: i64,
        pub draining: bool,
    }

    pub fn make_h2slot(id: i64, client: h2::H2client, in_flight: i64, last_used_ns: i64, draining: bool) -> H2Slot {
        H2Slot { id, client, in_flight, last_used_ns, draining }
    }

    /// A lease retains the generation-checked TCP handle, even as the borrower spends TLS epochs.
    #[derive(Debug, Clone, PartialEq)]
    pub enum PoolLease {
        LeaseH1(String, Option<i64>),
        LeaseH2Conn(String),
        LeaseH2Stream(String, i64),
    }

    /// Replies sent from the pool coordinator to caller actors.
    #[derive(Debug, Clone, PartialEq)]
    pub enum PoolReply {
        CheckoutTcp(i64, i64),
        CheckoutTls(i64, tls::Tlsconnection, String),
        CheckoutFresh(i64, String),
        H1Opened(i64, Option<hp::Dlsrc>),
        CheckoutH2Use(i64, i64, h2::H2client, bool),
        CheckoutH2Connect(i64, String),
        CheckoutDenied(i64, String),
        PoolCancelAck(i64),
        PoolStatsRes(i64, HttpPoolStats),
        PoolAck(i64, bool),
    }

    /// Commands accepted by the pool coordinator actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum PoolCmd {
        PoolCheckout(String, bool, Pid<PoolReply>, i64),
        PoolWaitCancel(String, bool, Pid<PoolReply>, i64),
        PoolH1Opened(Pid<PoolReply>, i64, Option<hp::Dlsrc>),
        PoolReleaseH1(String, Option<IdleConn>, bool, bool, bool, String, Pid<PoolReply>, i64),
        PoolH2Register(String, Option<h2::H2client>, bool, String, Pid<PoolReply>, i64, i64),
        PoolH2Done(String, i64, Symbol, bool, Pid<PoolReply>, i64),
        PoolStatsReq(Pid<PoolReply>, i64),
        PoolClose(Pid<PoolReply>, i64),
    }

    /// Per-origin state: HTTP/1.1+HTTPS idle queue, active count, H2 slots, PSK ticket, and waiters.
    pub struct OriginSt {
        pub idle: Vec<IdleConn>,
        pub active: i64,
        pub waiters: Vec<(Pid<PoolReply>, i64)>,
        pub h2_slots: Vec<H2Slot>,
        pub h2_connecting: i64,
        pub h2_waiters: Vec<(Pid<PoolReply>, i64)>,
        pub ticket: String,
    }

    pub fn make_originst(idle: Vec<IdleConn>, active: i64, waiters: Vec<(Pid<PoolReply>, i64)>, h2_slots: Vec<H2Slot>, h2_connecting: i64, h2_waiters: Vec<(Pid<PoolReply>, i64)>, ticket: String) -> OriginSt {
        OriginSt { idle, active, waiters, h2_slots, h2_connecting, h2_waiters, ticket }
    }

    /// Complete pool coordinator state including active holder leases, monitored PIDs, and graceful-close drain state.
    pub struct PoolSt {
        pub opts: HttpPoolOpts,
        pub origins: HashMap<String, OriginSt>,
        pub leases: HashMap<Pid<PoolReply>, HashMap<i64, PoolLease>>,
        pub monitored: HashMap<Pid<PoolReply>, bool>,
        pub closing: bool,
        pub close_waiters: Vec<(Pid<PoolReply>, i64)>,
        pub next_h2_id: i64,
        pub requests: i64,
        pub connects: i64,
        pub reuses: i64,
        pub stale_retries: i64,
        pub idle_evictions: i64,
        pub psk_resumptions: i64,
        pub h2_conns_opened: i64,
        pub h2_streams_muxed: i64,
    }

    pub fn make_poolst(opts: HttpPoolOpts, origins: HashMap<String, OriginSt>, leases: HashMap<Pid<PoolReply>, HashMap<i64, PoolLease>>, monitored: HashMap<Pid<PoolReply>, bool>, closing: bool, close_waiters: Vec<(Pid<PoolReply>, i64)>, next_h2_id: i64, requests: i64, connects: i64, reuses: i64, stale_retries: i64, idle_evictions: i64, psk_resumptions: i64, h2_conns_opened: i64, h2_streams_muxed: i64) -> PoolSt {
        PoolSt { opts, origins, leases, monitored, closing, close_waiters, next_h2_id, requests, connects, reuses, stale_retries, idle_evictions, psk_resumptions, h2_conns_opened, h2_streams_muxed }
    }

    /// Empty per-origin state record.
    // local
    fn empty_origin() -> OriginSt {
        make_originst(None, 0, None, None, 0, None, "")
    }

    /// True when method is safe for one transparent retry after a 0-byte stale keep-alive EOF/reset.
    // local
    fn idempotent_method_p(method: String) -> bool {
        ((method == "GET") || ((method == "HEAD") || ((method == "PUT") || (method == "DELETE"))))
    }

    /// Remaining milliseconds until deadline-ns (0 when expired).
    // local
    // !caps: !io
    fn ms_left(deadline_ns: i64) -> i64 {
        let rem = al_wrap((deadline_ns - net::acr_monotonic_ns()));
        if (rem <= 0) {
            0
        } else {
            al_wrap(al_div(al_wrap((rem + 999999)), 1000000))
        }
    }

    /// Safe send ignoring full/dead mailboxes on cleanup or cancel paths.
    // local
    // !caps: (!actors !try)
    fn safe_send<M>(to: Pid<M>, msg: M) -> bool {
        let r = xa_try(
            (|| -> bool {
                send(to, msg);
                true
            })
        );
        (vecp(r) && al_eq(al_at(r, 0), sym("ok")))
    }

    /// Close one IdleConn (plain TCP fd or TLSConnection) cleanly.
    // local
    // !caps: (!io !try)
    fn close_idle_conn(c: IdleConn) -> bool {
        match c {
            acr_http_pool::IdleConn::IdleTcp(fd, _) => {
                net::acr_tcp_close(fd)
            }
            acr_http_pool::IdleConn::IdleTls(conn, _) => {
                let _ = xa_try(
                    (|| -> bool {
                        tls::acr_tls_close(conn)
                    })
                );
                true
            }
        }
    }

    /// Close one H2Client asynchronously so the coordinator never blocks on transport teardown.
    // local
    // !caps: (!io !actors !try)
    fn close_h2_async(cli: h2::H2client) -> bool {
        spawn(
            (|| {
                xa_try(
                    (|| -> bool {
                        h2::acr_h2_close(cli)
                    })
                );
                sym("closed")
            }),
            None
        );
        true
    }

    /// Extract the stable transport handle without relying on an old TLS epoch to close it.
    // local
    fn src_handle(s: hp::Dlsrc) -> i64 {
        let __xar_m = s;
        if false {
            fd
        } else if false {
            let __xar_m_2 = tc;
            if false {
                fd
            } else {
                None
            }
        } else {
            None
        }
    }

    /// The handle remains safe to close after another path closes the same generation.
    // local
    fn idle_handle(c: IdleConn) -> i64 {
        match c {
            acr_http_pool::IdleConn::IdleTcp(fd, _) => {
                fd
            }
            acr_http_pool::IdleConn::IdleTls(tc, _) => {
                src_handle(hp::dltls(tc))
            }
        }
    }

    /// Expiry timestamp in ns of an IdleConn.
    // local
    fn idle_expires(c: IdleConn) -> i64 {
        match c {
            acr_http_pool::IdleConn::IdleTcp(_, exp) => {
                exp
            }
            acr_http_pool::IdleConn::IdleTls(_, exp) => {
                exp
            }
        }
    }

    /// Close every IdleConn in xs and return the count closed.
    // local
    // !caps: (!io !try)
    fn close_idle_list(xs: Vec<IdleConn>, acc: i64) -> i64 {
        if xs.is_none() {
            acc
        } else {
            close_idle_conn(head(xs));
            close_idle_list(tail(xs), al_wrap((acc + 1)))
        }
    }

    /// Partition idle entries into unexpired (kept in order) and expired (closed immediately).
    // local
    // !caps: (!io !try)
    fn prune_idle_list(xs: Vec<IdleConn>, now: i64, keep: Vec<IdleConn>, evicted: i64) -> (Vec<IdleConn>, i64) {
        if xs.is_none() {
            cons(reverse(keep), evicted)
        } else {
            let c = head(xs);
            if (idle_expires(c) <= now) {
                close_idle_conn(c);
                prune_idle_list(tail(xs), now, keep, al_wrap((evicted + 1)))
            } else {
                prune_idle_list(tail(xs), now, cons(c, keep), evicted)
            }
        }
    }

    /// Evict idle H2 slots (in-flight == 0) that are past idle-ns or draining; returns (cons kept evicted).
    // local
    // !caps: (!io !actors !try)
    fn prune_h2_slots(slots: Vec<H2Slot>, now: i64, idle_ns: i64, keep: Vec<H2Slot>, evicted: i64) -> (Vec<H2Slot>, i64) {
        if slots.is_none() {
            cons(reverse(keep), evicted)
        } else {
            let s = head(slots);
            if ((h2slot_in_flight(s) == 0) &&
                (al_truthy(&(h2slot_draining(s))) || (al_wrap((h2slot_last_used_ns(s) + idle_ns)) <= now))) {
                close_h2_async(h2slot_client(s));
                prune_h2_slots(tail(slots), now, idle_ns, keep, al_wrap((evicted + 1)))
            } else {
                prune_h2_slots(tail(slots), now, idle_ns, cons(s, keep), evicted)
            }
        }
    }

    /// No outstanding work can depend on an origin once its leases and waiters are gone.
    // local
    fn origin_quiescent_p(o: OriginSt) -> bool {
        if (originst_active(o) == 0) {
            if (originst_h2_connecting(o) == 0) {
                if originst_waiters(o).is_none() {
                    (if originst_h2_waiters(o).is_none() { h2_slots_idle_p(originst_h2_slots(o)) } else { None })
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    }

    /// Do not evict an H2 origin while any multiplexed stream still uses it.
    // local
    fn h2_slots_idle_p(xs: Vec<H2Slot>) -> bool {
        if xs.is_none() {
            true
        } else {
            (if (h2slot_in_flight(head(xs)) == 0) { h2_slots_idle_p(tail(xs)) } else { None })
        }
    }

    /// Evict expired connections and tickets, then drop origins with no remaining state.
    // local
    // !caps: (!io !actors !try)
    fn prune_all_origins(st: PoolSt, ks: Vec<String>, now: i64) -> PoolSt {
        if ks.is_none() {
            st
        } else {
            let k = head(ks);
            let o = poolst_origins(st).get(k);
            let idle_ns = al_wrap((httppoolopts_max_idle_ms(poolst_opts(st)) * 1000000));
            let pr1 = prune_idle_list(originst_idle(o), now, None, 0);
            let pr2 = prune_h2_slots(originst_h2_slots(o), now, idle_ns, None, 0);
            let ticket = fresh_ticket_or_empty(originst_ticket(o));
            let o1 = originst_with_ticket(originst_with_h2_slots(originst_with_idle(o, head(pr1)), head(pr2)), ticket);
            let ev = al_wrap((tail(pr1) + tail(pr2)));
            let empty = if head(pr1).is_none() {
                if head(pr2).is_none() {
                    (if (ticket == "") { origin_quiescent_p(o1) } else { None })
                } else {
                    None
                }
            } else {
                None
            };
            let origins = poolst_origins(st);
            let st1 = poolst_with_idle_evictions(
                poolst_with_origins(
                    st,
                    (if al_truthy(&(empty)) { map_del(origins, k) } else { map_put(origins, k, o1) })
                ),
                al_wrap((poolst_idle_evictions(st) + ev))
            );
            prune_all_origins(st1, tail(ks), now)
        }
    }

    /// Bound retained origin keys, including those holding only idle sockets or TLS tickets.
    // local
    fn max_origins() -> i64 {
        256
    }

    /// Evict one quiescent origin under table pressure, even if it still has idle sockets or a fresh ticket.
    // local
    // !caps: (!io !actors !try)
    fn evict_origin(st: PoolSt, ks: Vec<String>) -> PoolSt {
        if ks.is_none() {
            st
        } else {
            let os = poolst_origins(st);
            let k = head(ks);
            let o = os.get(k);
            if (!al_truthy(&(origin_quiescent_p(o)))) {
                evict_origin(st, tail(ks))
            } else {
                let h1 = close_idle_list(originst_idle(o), 0);
                let h2_2 = originst_h2_slots(o);
                drain_h2_slots_on_close(h2_2, None);
                poolst_with_idle_evictions(
                    poolst_with_origins(st, map_del(os, k)),
                    al_wrap((poolst_idle_evictions(st) + al_wrap((h1 + h2_2.len()))))
                )
            }
        }
    }

    /// Earliest idle expiry timestamp across a single H1 idle list.
    // local
    fn min_idle_exp(xs: Vec<IdleConn>, best: i64) -> i64 {
        if xs.is_none() {
            best
        } else {
            let e = idle_expires(head(xs));
            min_idle_exp(tail(xs), (if ((best == 0) || (e < best)) { e } else { best }))
        }
    }

    /// Earliest idle expiry timestamp across idle (in-flight == 0) H2 slots.
    // local
    fn min_h2_exp(slots: Vec<H2Slot>, idle_ns: i64, best: i64) -> i64 {
        if slots.is_none() {
            best
        } else {
            let s = head(slots);
            if (h2slot_in_flight(s) == 0) {
                let e = al_wrap((h2slot_last_used_ns(s) + idle_ns));
                min_h2_exp(tail(slots), idle_ns, (if ((best == 0) || (e < best)) { e } else { best }))
            } else {
                min_h2_exp(tail(slots), idle_ns, best)
            }
        }
    }

    /// Earliest idle expiry timestamp across all origins (0 when no idle connections exist).
    // local
    fn next_evict_ns(origins: HashMap<String, OriginSt>, ks: Vec<String>, idle_ns: i64, best: i64) -> i64 {
        if ks.is_none() {
            best
        } else {
            let o = origins.get(head(ks));
            let b1 = min_idle_exp(originst_idle(o), best);
            let b2 = min_h2_exp(originst_h2_slots(o), idle_ns, b1);
            next_evict_ns(origins, tail(ks), idle_ns, b2)
        }
    }

    /// Remove a waiter matching both reply-to pid and tok from a waiter queue.
    // local
    fn drop_waiter(ws: Vec<(Pid<PoolReply>, i64)>, who: Pid<PoolReply>, tok: i64, acc: Vec<(Pid<PoolReply>, i64)>) -> Vec<(Pid<PoolReply>, i64)> {
        if ws.is_none() {
            reverse(acc)
        } else if ((head(head(ws)) == who) && (tail(head(ws)) == tok)) {
            drop_waiter(tail(ws), who, tok, acc)
        } else {
            drop_waiter(tail(ws), who, tok, cons(head(ws), acc))
        }
    }

    /// Remove every waiter belonging to exited actor who from a waiter queue.
    // local
    fn drop_waiters_of(ws: Vec<(Pid<PoolReply>, i64)>, who: Pid<PoolReply>, acc: Vec<(Pid<PoolReply>, i64)>) -> Vec<(Pid<PoolReply>, i64)> {
        if ws.is_none() {
            reverse(acc)
        } else if (head(head(ws)) == who) {
            drop_waiters_of(tail(ws), who, acc)
        } else {
            drop_waiters_of(tail(ws), who, cons(head(ws), acc))
        }
    }

    /// Reply CheckoutDenied to every waiting actor in ws.
    // local
    // !caps: (!actors !try)
    fn fail_waiters(ws: Vec<(Pid<PoolReply>, i64)>, reason: String) -> bool {
        if ws.is_none() {
            true
        } else {
            safe_send(head(head(ws)), acr_http_pool::PoolReply::CheckoutDenied(tail(head(ws)), reason));
            fail_waiters(tail(ws), reason)
        }
    }

    /// Reply PoolAck to every pending PoolClose caller.
    // local
    // !caps: (!actors !try)
    fn ack_close_waiters(ws: Vec<(Pid<PoolReply>, i64)>, ok: bool) -> bool {
        if ws.is_none() {
            true
        } else {
            safe_send(head(head(ws)), acr_http_pool::PoolReply::PoolAck(tail(head(ws)), ok));
            ack_close_waiters(tail(ws), ok)
        }
    }

    /// Close idle H2 slots immediately and mark busy H2 slots as draining during PoolClose.
    // local
    // !caps: (!io !actors !try)
    fn drain_h2_slots_on_close(slots: Vec<H2Slot>, keep: Vec<H2Slot>) -> Vec<H2Slot> {
        if slots.is_none() {
            reverse(keep)
        } else {
            let s = head(slots);
            if (h2slot_in_flight(s) == 0) {
                close_h2_async(h2slot_client(s));
                drain_h2_slots_on_close(tail(slots), keep)
            } else {
                drain_h2_slots_on_close(tail(slots), cons(h2slot_with_draining(s, true), keep))
            }
        }
    }

    /// Begin graceful close across all origins: close idle conns/H2 slots, mark busy H2 draining, fail waiters.
    // local
    // !caps: (!io !actors !try)
    fn begin_close_origins(origins: HashMap<String, OriginSt>, ks: Vec<String>) -> HashMap<String, OriginSt> {
        if ks.is_none() {
            origins
        } else {
            let k = head(ks);
            let o = origins.get(k);
            close_idle_list(originst_idle(o), 0);
            fail_waiters(originst_waiters(o), "pool closed");
            fail_waiters(originst_h2_waiters(o), "pool closed");
            let rem_h2 = drain_h2_slots_on_close(originst_h2_slots(o), None);
            let o1 = originst_with_h2_waiters(
                originst_with_h2_slots(originst_with_waiters(originst_with_idle(o, None), None), rem_h2),
                None
            );
            begin_close_origins(map_put(origins, k, o1), tail(ks))
        }
    }

    /// True when zero in-flight H1 requests, zero H2 connects, and zero busy H2 slots remain across all origins.
    // local
    fn origins_drained_p(origins: HashMap<String, OriginSt>, ks: Vec<String>) -> bool {
        if ks.is_none() {
            true
        } else {
            let o = origins.get(head(ks));
            if ((originst_active(o) > 0) ||
                (originst_h2_connecting(o) > 0) ||
                (!originst_h2_slots(o).is_none())) {
                None
            } else {
                origins_drained_p(origins, tail(ks))
            }
        }
    }

    /// Record a holder's active lease, monitoring each caller PID at most once until its 'down arrives.
    // local
    // !caps: !actors
    fn track_lease(st: PoolSt, holder: Pid<PoolReply>, tok: i64, lease: PoolLease) -> PoolSt {
        let ls = poolst_leases(st);
        let hm = al_map_get_or(ls, holder, None);
        let mon = poolst_monitored(st);
        let st0 = if mon.contains_key(holder) {
            st
        } else {
            {
                monitor(holder);
                poolst_with_monitored(st, map_put(mon, holder, true))
            }
        };
        poolst_with_leases(
            st0,
            map_put(ls, holder, map_put((if hm.is_none() { HashMap::new() } else { hm }), tok, lease))
        )
    }

    /// Look up the lease before accepting a socket from a fresh connector or releasing a handle.
    // local
    fn holder_lease(st: PoolSt, holder: Pid<PoolReply>, tok: i64) -> Option<PoolLease> {
        let hm = al_map_get_or(poolst_leases(st), holder, None);
        if hm.is_none() {
            None
        } else {
            al_map_get_or(hm, tok, None)
        }
    }

    /// Remove a holder's lease for tok; returns (cons updated-st found-bool).
    // local
    fn untrack_lease(st: PoolSt, holder: Pid<PoolReply>, tok: i64) -> (PoolSt, bool) {
        let ls = poolst_leases(st);
        let hm = al_map_get_or(ls, holder, None);
        if (hm.is_none() || (!hm.contains_key(tok))) {
            cons(st, None)
        } else {
            let hm1 = map_del(hm, tok);
            let ls1 = (if (hm1.len() == 0) { map_del(ls, holder) } else { map_put(ls, holder, hm1) });
            cons(poolst_with_leases(st, ls1), true)
        }
    }

    /// Aggregate idle/active/ticket counts across origins for http-pool-stats.
    // local
    fn sum_origin_counts(origins: HashMap<String, OriginSt>, ks: Vec<String>, idle_c: i64, act_c: i64, tkt_c: i64) -> (i64, i64, i64) {
        if ks.is_none() {
            vec![idle_c, act_c, tkt_c]
        } else {
            let o = origins.get(head(ks));
            let ic = al_wrap((idle_c + originst_idle(o).len()));
            let ac = al_wrap((act_c + al_wrap((originst_active(o) + originst_h2_slots(o).len()))));
            let tc = (if (originst_ticket(o).len() > 0) { al_wrap((tkt_c + 1)) } else { tkt_c });
            sum_origin_counts(origins, tail(ks), ic, ac, tc)
        }
    }

    /// Build an HttpPoolStats snapshot from current coordinator state.
    // local
    fn build_stats(st: PoolSt) -> HttpPoolStats {
        let c = sum_origin_counts(poolst_origins(st), map_keys(poolst_origins(st)), 0, 0, 0);
        make_httppoolstats(
            poolst_requests(st),
            poolst_connects(st),
            poolst_reuses(st),
            poolst_stale_retries(st),
            poolst_idle_evictions(st),
            poolst_psk_resumptions(st),
            al_at(c, 2),
            poolst_h2_conns_opened(st),
            poolst_h2_streams_muxed(st),
            al_at(c, 0),
            al_at(c, 1)
        )
    }

    /// Count non-draining H2 slots for an origin.
    // local
    fn h2_live_slot_count(slots: Vec<H2Slot>, acc: i64) -> i64 {
        if slots.is_none() {
            acc
        } else {
            h2_live_slot_count(tail(slots), (if al_truthy(&(h2slot_draining(head(slots)))) { acc } else { al_wrap((acc + 1)) }))
        }
    }

    /// Find the first non-draining H2Slot with in-flight < max-streams, returning (cons matched updated-slots).
    // local
    fn h2_acquire_slot(slots: Vec<H2Slot>, max_s: i64, now: i64, acc: Vec<H2Slot>) -> (Option<H2Slot>, Vec<H2Slot>) {
        if slots.is_none() {
            cons(None, reverse(acc))
        } else {
            let s = head(slots);
            if ((!al_truthy(&(h2slot_draining(s)))) && (h2slot_in_flight(s) < max_s)) {
                let s1 = h2slot_with_last_used_ns(h2slot_with_in_flight(s, al_wrap((h2slot_in_flight(s) + 1))), now);
                cons(s1, append(reverse(acc), cons(s1, tail(slots))))
            } else {
                h2_acquire_slot(tail(slots), max_s, now, cons(s, acc))
            }
        }
    }

    /// Transfer a checked-out connection without dropping the coordinator's closeable reference.
    // local
    // !caps: (!actors !try)
    fn grant_h1(st: PoolSt, origin: String, holder: Pid<PoolReply>, tok: i64, c: Option<IdleConn>, ticket: String) -> (PoolSt, bool) {
        let next = track_lease(st, holder, tok, acr_http_pool::PoolLease::LeaseH1(origin, (if c.is_none() { None } else { idle_handle(c) })));
        let ok = if al_truthy(&(__acr_rt_pid_alive(holder))) {
            {
                match c {
                    acr_http_pool::IdleConn::IdleTcp(fd, _) => {
                        safe_send(holder, acr_http_pool::PoolReply::CheckoutTcp(tok, fd))
                    }
                    acr_http_pool::IdleConn::IdleTls(tc, _) => {
                        safe_send(holder, acr_http_pool::PoolReply::CheckoutTls(tok, tc, ticket))
                    }
                    _ => {
                        safe_send(holder, acr_http_pool::PoolReply::CheckoutFresh(tok, ticket))
                    }
                }
            }
        } else {
            None
        };
        cons(next, ok)
    }

    /// Abandon an undelivered grant; close the handle before freeing the slot.
    // local
    // !caps: (!io !actors !try)
    fn abandon_h1(st: PoolSt, origin: String, holder: Pid<PoolReply>, tok: i64, handle: Option<i64>) -> PoolSt {
        if handle.is_none() {
            None;
        } else {
            net::acr_tcp_close(handle);
        }
        release_h1_core(head(untrack_lease(st, holder, tok)), origin, None)
    }

    /// Handle an HTTP/1.1 or HTTPS checkout request for origin.
    // local
    // !caps: (!io !actors !try)
    fn coord_checkout_h1(st: PoolSt, origin: String, reply_to: Pid<PoolReply>, tok: i64, now: i64) -> PoolSt {
        if al_truthy(&(poolst_closing(st))) {
            safe_send(reply_to, acr_http_pool::PoolReply::CheckoutDenied(tok, "pool closed"));
            st
        } else {
            let o0 = al_map_get_or(poolst_origins(st), origin, empty_origin());
            let pr = prune_idle_list(originst_idle(o0), now, None, 0);
            let o = originst_with_idle(o0, head(pr));
            let st0 = poolst_with_idle_evictions(
                poolst_with_requests(st, al_wrap((poolst_requests(st) + 1))),
                al_wrap((poolst_idle_evictions(st) + tail(pr)))
            );
            let idle = originst_idle(o);
            let max_c = httppoolopts_max_conns_per_origin(poolst_opts(st0));
            if (!idle.is_none()) {
                let c = head(idle);
                let o1 = originst_with_active(originst_with_idle(o, tail(idle)), al_wrap((originst_active(o) + 1)));
                let st1 = poolst_with_reuses(
                    poolst_with_origins(st0, map_put(poolst_origins(st0), origin, o1)),
                    al_wrap((poolst_reuses(st0) + 1))
                );
                let g = grant_h1(st1, origin, reply_to, tok, c, originst_ticket(o));
                if al_truthy(&(tail(g))) {
                    head(g)
                } else {
                    abandon_h1(head(g), origin, reply_to, tok, idle_handle(c))
                }
            } else if (originst_active(o) < max_c) {
                let o1 = originst_with_active(o, al_wrap((originst_active(o) + 1)));
                let st1 = poolst_with_origins(st0, map_put(poolst_origins(st0), origin, o1));
                let g = grant_h1(st1, origin, reply_to, tok, None, originst_ticket(o));
                if al_truthy(&(tail(g))) {
                    head(g)
                } else {
                    abandon_h1(head(g), origin, reply_to, tok, None)
                }
            } else if al_truthy(&(__acr_rt_pid_alive(reply_to))) {
                let o1 = originst_with_waiters(o, append(originst_waiters(o), vec![cons(reply_to, tok)]));
                poolst_with_origins(st0, map_put(poolst_origins(st0), origin, o1))
            } else {
                st0
            }
        }
    }

    /// Handle an H2 (h2c or h2 over TLS) checkout request for origin, sharing non-draining slots up to max-streams.
    // local
    // !caps: (!actors !try)
    fn coord_checkout_h2(st: PoolSt, origin: String, reply_to: Pid<PoolReply>, tok: i64, now: i64) -> PoolSt {
        if al_truthy(&(poolst_closing(st))) {
            safe_send(reply_to, acr_http_pool::PoolReply::CheckoutDenied(tok, "pool closed"));
            st
        } else {
            let o = al_map_get_or(poolst_origins(st), origin, empty_origin());
            let st0 = poolst_with_requests(st, al_wrap((poolst_requests(st) + 1)));
            let max_c = httppoolopts_max_conns_per_origin(poolst_opts(st0));
            let max_s = httppoolopts_max_concurrent_streams(poolst_opts(st0));
            let live_cnt = h2_live_slot_count(originst_h2_slots(o), 0);
            let acq = h2_acquire_slot(originst_h2_slots(o), max_s, now, None);
            let slot = head(acq);
            if (!al_truthy(&(__acr_rt_pid_alive(reply_to)))) {
                st0
            } else if (!slot.is_none()) {
                if al_truthy(&(safe_send(reply_to, acr_http_pool::PoolReply::CheckoutH2Use(tok, h2slot_id(slot), h2slot_client(slot), true)))) {
                    track_lease(poolst_with_h2_streams_muxed(
                        poolst_with_reuses(
                            poolst_with_origins(st0, map_put(poolst_origins(st0), origin, originst_with_h2_slots(o, tail(acq)))),
                            al_wrap((poolst_reuses(st0) + 1))
                        ),
                        al_wrap((poolst_h2_streams_muxed(st0) + 1))
                    ), reply_to, tok, acr_http_pool::PoolLease::LeaseH2Stream(origin, h2slot_id(slot)))
                } else {
                    st0
                }
            } else if ((live_cnt == 0) && (originst_h2_connecting(o) > 0)) {
                let o1 = originst_with_h2_waiters(o, append(originst_h2_waiters(o), vec![cons(reply_to, tok)]));
                poolst_with_origins(st0, map_put(poolst_origins(st0), origin, o1))
            } else if (al_wrap((live_cnt + originst_h2_connecting(o))) < max_c) {
                if al_truthy(&(safe_send(reply_to, acr_http_pool::PoolReply::CheckoutH2Connect(tok, originst_ticket(o))))) {
                    let o1 = originst_with_h2_connecting(o, al_wrap((originst_h2_connecting(o) + 1)));
                    track_lease(poolst_with_origins(st0, map_put(poolst_origins(st0), origin, o1)), reply_to, tok, acr_http_pool::PoolLease::LeaseH2Conn(origin))
                } else {
                    st0
                }
            } else {
                let o1 = originst_with_h2_waiters(o, append(originst_h2_waiters(o), vec![cons(reply_to, tok)]));
                poolst_with_origins(st0, map_put(poolst_origins(st0), origin, o1))
            }
        }
    }

    /// Dispatch waiting H2 actors onto available non-draining slots or allow one to open a fresh H2 connection.
    // local
    // !caps: (!actors !try)
    fn h2_wake_waiters(st: PoolSt, origin: String, o: OriginSt, now: i64) -> PoolSt {
        let ws = originst_h2_waiters(o);
        if (ws.is_none() || al_truthy(&(poolst_closing(st)))) {
            poolst_with_origins(st, map_put(poolst_origins(st), origin, o))
        } else {
            let w = head(ws);
            let max_s = httppoolopts_max_concurrent_streams(poolst_opts(st));
            let max_c = httppoolopts_max_conns_per_origin(poolst_opts(st));
            let live_cnt = h2_live_slot_count(originst_h2_slots(o), 0);
            let acq = h2_acquire_slot(originst_h2_slots(o), max_s, now, None);
            let slot = head(acq);
            if (!al_truthy(&(__acr_rt_pid_alive(head(w))))) {
                h2_wake_waiters(st, origin, originst_with_h2_waiters(o, tail(ws)), now)
            } else if (!slot.is_none()) {
                if al_truthy(&(safe_send(head(w), acr_http_pool::PoolReply::CheckoutH2Use(tail(w), h2slot_id(slot), h2slot_client(slot), true)))) {
                    let o1 = originst_with_h2_waiters(originst_with_h2_slots(o, tail(acq)), tail(ws));
                    let st1 = track_lease(poolst_with_h2_streams_muxed(
                        poolst_with_reuses(st, al_wrap((poolst_reuses(st) + 1))),
                        al_wrap((poolst_h2_streams_muxed(st) + 1))
                    ), head(w), tail(w), acr_http_pool::PoolLease::LeaseH2Stream(origin, h2slot_id(slot)));
                    h2_wake_waiters(st1, origin, o1, now)
                } else {
                    h2_wake_waiters(st, origin, originst_with_h2_waiters(o, tail(ws)), now)
                }
            } else if ((originst_h2_connecting(o) == 0) && (live_cnt < max_c)) {
                if al_truthy(&(safe_send(head(w), acr_http_pool::PoolReply::CheckoutH2Connect(tail(w), originst_ticket(o))))) {
                    let o1 = originst_with_h2_connecting(originst_with_h2_waiters(o, tail(ws)), 1);
                    track_lease(poolst_with_origins(st, map_put(poolst_origins(st), origin, o1)), head(w), tail(w), acr_http_pool::PoolLease::LeaseH2Conn(origin))
                } else {
                    h2_wake_waiters(st, origin, originst_with_h2_waiters(o, tail(ws)), now)
                }
            } else {
                poolst_with_origins(st, map_put(poolst_origins(st), origin, o))
            }
        }
    }

    /// Release one H1 slot on origin (handing conn directly to next waiter, pooling, or closing if pool closing).
    // local
    // !caps: (!io !actors !try)
    fn release_h1_core(st: PoolSt, origin: String, conn: Option<IdleConn>) -> PoolSt {
        let o1 = al_map_get_or(poolst_origins(st), origin, empty_origin());
        let ws = originst_waiters(o1);
        if al_truthy(&(poolst_closing(st))) {
            if (!conn.is_none()) {
                close_idle_conn(conn);
            }
            let act = (if (originst_active(o1) > 0) { al_wrap((originst_active(o1) - 1)) } else { 0 });
            let o2 = originst_with_active(o1, act);
            poolst_with_origins(st, map_put(poolst_origins(st), origin, o2))
        } else if (!ws.is_none()) {
            let w = head(ws);
            let o2 = originst_with_waiters(o1, tail(ws));
            let st1 = poolst_with_origins(st, map_put(poolst_origins(st), origin, o2));
            let st2 = (if conn.is_none() { st1 } else { poolst_with_reuses(st1, al_wrap((poolst_reuses(st1) + 1))) });
            let g = grant_h1(st2, origin, head(w), tail(w), conn, originst_ticket(o2));
            if al_truthy(&(tail(g))) {
                head(g)
            } else {
                if conn.is_none() {
                    None;
                } else {
                    net::acr_tcp_close(idle_handle(conn));
                }
                release_h1_core(head(untrack_lease(head(g), head(w), tail(w))), origin, None)
            }
        } else {
            let act = (if (originst_active(o1) > 0) { al_wrap((originst_active(o1) - 1)) } else { 0 });
            let idle1 = (if conn.is_none() { originst_idle(o1) } else { cons(conn, originst_idle(o1)) });
            let o2 = originst_with_active(originst_with_idle(o1, idle1), act);
            poolst_with_origins(st, map_put(poolst_origins(st), origin, o2))
        }
    }

    /// Handle PoolReleaseH1: untrack holder lease, update stats/ticket, and return/close conn.
    // local
    // !caps: (!io !actors !try)
    fn coord_release_h1(st: PoolSt, origin: String, conn: Option<IdleConn>, connected: bool, resumed: bool, stale_retry: bool, ticket: String, holder: Pid<PoolReply>, tok: i64) -> PoolSt {
        let lease = holder_lease(st, holder, tok);
        let st0 = head(untrack_lease(st, holder, tok));
        if lease.is_none() {
            if (!conn.is_none()) {
                close_idle_conn(conn);
            }
            st0
        } else {
            let o0 = al_map_get_or(poolst_origins(st0), origin, empty_origin());
            let o1 = (if (ticket.len() > 0) { originst_with_ticket(o0, ticket) } else { o0 });
            let st1 = poolst_with_psk_resumptions(
                poolst_with_stale_retries(
                    poolst_with_connects(
                        poolst_with_origins(st0, map_put(poolst_origins(st0), origin, o1)),
                        if al_truthy(&(connected)) {
                            al_wrap((poolst_connects(st0) + 1))
                        } else {
                            poolst_connects(st0)
                        }
                    ),
                    if al_truthy(&(stale_retry)) {
                        al_wrap((poolst_stale_retries(st0) + 1))
                    } else {
                        poolst_stale_retries(st0)
                    }
                ),
                if al_truthy(&(resumed)) {
                    al_wrap((poolst_psk_resumptions(st0) + 1))
                } else {
                    poolst_psk_resumptions(st0)
                }
            );
            {
                match lease {
                    acr_http_pool::PoolLease::LeaseH1(_, fd) => {
                        if (conn.is_none() && (!fd.is_none())) {
                            net::acr_tcp_close(fd);
                        }
                    }
                    _ => {
                        None;
                    }
                }
            }
            release_h1_core(st1, origin, conn)
        }
    }

    /// Accept a worker's fresh socket only while the borrower still holds its slot. Register before replying.
    // local
    // !caps: (!io !actors !try)
    fn coord_h1_opened(st: PoolSt, holder: Pid<PoolReply>, tok: i64, src: Option<hp::Dlsrc>) -> PoolSt {
        let fd = (if src.is_none() { None } else { src_handle(src) });
        match holder_lease(st, holder, tok) {
            acr_http_pool::PoolLease::LeaseH1(origin, prev) => {
                if prev.is_none() {
                    None;
                } else {
                    net::acr_tcp_close(prev);
                }
                let next = track_lease(st, holder, tok, acr_http_pool::PoolLease::LeaseH1(origin, fd));
                if (al_truthy(&(__acr_rt_pid_alive(holder))) &&
                    al_truthy(&(safe_send(holder, acr_http_pool::PoolReply::H1Opened(tok, src))))) {
                    next
                } else {
                    abandon_h1(next, origin, holder, tok, fd)
                }
            }
            _ => {
                if fd.is_none() {
                    None;
                } else {
                    net::acr_tcp_close(fd);
                }
                st
            }
        }
    }

    /// Register a newly connected H2Client (or nil on failure) and wake queued H2 waiters.
    // local
    // !caps: (!io !actors !try)
    fn coord_h2_register(st: PoolSt, origin: String, client: Option<h2::H2client>, resumed: bool, ticket: String, reply_to: Pid<PoolReply>, conn_tok: i64, reg_tok: i64, now: i64) -> PoolSt {
        let ur = untrack_lease(st, reply_to, conn_tok);
        let st0 = head(ur);
        let had_lease = tail(ur);
        if ((!al_truthy(&(had_lease))) || al_truthy(&(poolst_closing(st0)))) {
            let o0 = al_map_get_or(poolst_origins(st0), origin, empty_origin());
            let o1 = if al_truthy(&(had_lease)) {
                originst_with_h2_connecting(
                    o0,
                    (if (originst_h2_connecting(o0) > 0) { al_wrap((originst_h2_connecting(o0) - 1)) } else { 0 })
                )
            } else {
                o0
            };
            if (!client.is_none()) {
                close_h2_async(client);
            }
            safe_send(reply_to, acr_http_pool::PoolReply::CheckoutDenied(reg_tok, "pool closed"));
            if al_truthy(&(had_lease)) {
                poolst_with_origins(st0, map_put(poolst_origins(st0), origin, o1))
            } else {
                st0
            }
        } else {
            let o0 = al_map_get_or(poolst_origins(st0), origin, empty_origin());
            let o1 = originst_with_h2_connecting(
                (if (ticket.len() > 0) { originst_with_ticket(o0, ticket) } else { o0 }),
                (if (originst_h2_connecting(o0) > 0) { al_wrap((originst_h2_connecting(o0) - 1)) } else { 0 })
            );
            if client.is_none() {
                safe_send(reply_to, acr_http_pool::PoolReply::CheckoutDenied(reg_tok, "h2 connect failed"));
                h2_wake_waiters(st0, origin, o1, now)
            } else {
                let sid = poolst_next_h2_id(st0);
                let delivered = if al_truthy(&(__acr_rt_pid_alive(reply_to))) {
                    safe_send(reply_to, acr_http_pool::PoolReply::CheckoutH2Use(reg_tok, sid, client, None))
                } else {
                    None
                };
                let slot = make_h2slot(sid, client, (if al_truthy(&(delivered)) { 1 } else { 0 }), now, None);
                let o2 = originst_with_h2_slots(o1, cons(slot, originst_h2_slots(o1)));
                let st_base = poolst_with_h2_conns_opened(
                    poolst_with_psk_resumptions(
                        poolst_with_connects(
                            poolst_with_next_h2_id(st0, al_wrap((sid + 1))),
                            al_wrap((poolst_connects(st0) + 1))
                        ),
                        if al_truthy(&(resumed)) {
                            al_wrap((poolst_psk_resumptions(st0) + 1))
                        } else {
                            poolst_psk_resumptions(st0)
                        }
                    ),
                    al_wrap((poolst_h2_conns_opened(st0) + 1))
                );
                let st1 = if al_truthy(&(delivered)) {
                    track_lease(poolst_with_h2_streams_muxed(st_base, al_wrap((poolst_h2_streams_muxed(st_base) + 1))), reply_to, reg_tok, acr_http_pool::PoolLease::LeaseH2Stream(origin, sid))
                } else {
                    st_base
                };
                h2_wake_waiters(st1, origin, o2, now)
            }
        }
    }

    /// Update, drain, or evict an H2Slot when one multiplexed stream finishes.
    /// health is 'ok (healthy), 'drain (GOAWAY: no new checkouts, close once in-flight == 0), or 'dead (close now).
    // local
    fn h2_release_slot(slots: Vec<H2Slot>, slot_id: i64, health: Symbol, closing: bool, now: i64, acc: Vec<H2Slot>) -> (Option<h2::H2client>, Vec<H2Slot>) {
        if slots.is_none() {
            cons(None, reverse(acc))
        } else {
            let s = head(slots);
            if (!(h2slot_id(s) == slot_id)) {
                h2_release_slot(tail(slots), slot_id, health, closing, now, cons(s, acc))
            } else if al_eq(health, sym("dead")) {
                cons(h2slot_client(s), append(reverse(acc), tail(slots)))
            } else {
                let inf = (if (h2slot_in_flight(s) > 0) { al_wrap((h2slot_in_flight(s) - 1)) } else { 0 });
                let dr = if al_truthy(&(closing)) {
                    closing
                } else {
                    (if al_eq(health, sym("drain")) { true } else { h2slot_draining(s) })
                };
                if (al_truthy(&(dr)) && (inf == 0)) {
                    cons(h2slot_client(s), append(reverse(acc), tail(slots)))
                } else {
                    let s1 = h2slot_with_draining(h2slot_with_last_used_ns(h2slot_with_in_flight(s, inf), now), dr);
                    cons(None, append(reverse(acc), cons(s1, tail(slots))))
                }
            }
        }
    }

    /// Release one H2 slot stream lease without untrack (shared by PoolH2Done and holder crash reclamation).
    // local
    // !caps: (!io !actors !try)
    fn release_h2_core(st: PoolSt, origin: String, slot_id: i64, health: Symbol, now: i64) -> PoolSt {
        let o = al_map_get_or(poolst_origins(st), origin, empty_origin());
        let res_2 = h2_release_slot(originst_h2_slots(o), slot_id, health, poolst_closing(st), now, None);
        let dead_cli = head(res_2);
        let o1 = originst_with_h2_slots(o, tail(res_2));
        if (!dead_cli.is_none()) {
            close_h2_async(dead_cli);
        }
        h2_wake_waiters(st, origin, o1, now)
    }

    /// Handle completion of one H2 multiplexed stream, supporting graceful GOAWAY drain and fatal eviction.
    // local
    // !caps: (!io !actors !try)
    fn coord_h2_done(st: PoolSt, origin: String, slot_id: i64, health: Symbol, stale_retry: bool, holder: Pid<PoolReply>, tok: i64, now: i64) -> PoolSt {
        let ur = untrack_lease(st, holder, tok);
        let st0 = head(ur);
        if (!al_truthy(&(tail(ur)))) {
            st0
        } else {
            let st1 = if al_truthy(&(stale_retry)) {
                poolst_with_stale_retries(st0, al_wrap((poolst_stale_retries(st0) + 1)))
            } else {
                st0
            };
            release_h2_core(st1, origin, slot_id, health, now)
        }
    }

    /// Cancel a timed-out checkout waiter from origin's queue and send PoolCancelAck so the caller can drain races.
    // local
    // !caps: (!actors !try)
    fn coord_cancel_wait(st: PoolSt, origin: String, h2_p: bool, who: Pid<PoolReply>, tok: i64) -> PoolSt {
        let st1 = if (!poolst_origins(st).contains_key(origin)) {
            st
        } else {
            {
                let o = poolst_origins(st).get(origin);
                let o1 = if al_truthy(&(h2_p)) {
                    originst_with_h2_waiters(o, drop_waiter(originst_h2_waiters(o), who, tok, None))
                } else {
                    originst_with_waiters(o, drop_waiter(originst_waiters(o), who, tok, None))
                };
                poolst_with_origins(st, map_put(poolst_origins(st), origin, o1))
            }
        };
        safe_send(who, acr_http_pool::PoolReply::PoolCancelAck(tok));
        st1
    }

    /// Remove exited actor who from all origin waiter queues.
    // local
    fn purge_waiters_all(origins: HashMap<String, OriginSt>, ks: Vec<String>, who: Pid<PoolReply>) -> HashMap<String, OriginSt> {
        if ks.is_none() {
            origins
        } else {
            let k = head(ks);
            let o = origins.get(k);
            let o1 = originst_with_h2_waiters(
                originst_with_waiters(o, drop_waiters_of(originst_waiters(o), who, None)),
                drop_waiters_of(originst_h2_waiters(o), who, None)
            );
            purge_waiters_all(map_put(origins, k, o1), tail(ks), who)
        }
    }

    /// Reclaim every active lease held by a crashed/killed caller actor.
    // local
    // !caps: (!io !actors !try)
    fn reclaim_leases_loop(st: PoolSt, hm: HashMap<i64, PoolLease>, ks: Vec<i64>, now: i64) -> PoolSt {
        if ks.is_none() {
            st
        } else {
            let st1 = {
                match hm.get(head(ks)) {
                    acr_http_pool::PoolLease::LeaseH1(origin, fd) => {
                        if fd.is_none() {
                            None;
                        } else {
                            net::acr_tcp_close(fd);
                        }
                        release_h1_core(st, origin, None)
                    }
                    acr_http_pool::PoolLease::LeaseH2Conn(origin) => {
                        let o0 = al_map_get_or(poolst_origins(st), origin, empty_origin());
                        let o1 = originst_with_h2_connecting(
                            o0,
                            (if (originst_h2_connecting(o0) > 0) { al_wrap((originst_h2_connecting(o0) - 1)) } else { 0 })
                        );
                        h2_wake_waiters(st, origin, o1, now)
                    }
                    acr_http_pool::PoolLease::LeaseH2Stream(origin, sid) => {
                        release_h2_core(st, origin, sid, sym("ok"), now)
                    }
                }
            };
            reclaim_leases_loop(st1, hm, tail(ks), now)
        }
    }

    /// Handle 'down for a monitored checkout holder, clearing its monitor entry, reclaiming slots, and purging waiters.
    // local
    // !caps: (!io !actors !try)
    fn coord_holder_down(st: PoolSt, who: Pid<PoolReply>, now: i64) -> PoolSt {
        let ls = poolst_leases(st);
        let hm = al_map_get_or(ls, who, None);
        let mon = poolst_monitored(st);
        let mon1 = (if mon.contains_key(who) { map_del(mon, who) } else { mon });
        let origins1 = purge_waiters_all(poolst_origins(st), map_keys(poolst_origins(st)), who);
        let st0 = poolst_with_monitored(
            poolst_with_origins(
                poolst_with_leases(st, (if hm.is_none() { ls } else { map_del(ls, who) })),
                origins1
            ),
            mon1
        );
        if hm.is_none() {
            st0
        } else {
            reclaim_leases_loop(st0, hm, map_keys(hm), now)
        }
    }

    /// Handle PoolClose: close idle connections immediately, drain in-flight requests, and record close waiter.
    // local
    // !caps: (!io !actors !try)
    fn coord_begin_close(st: PoolSt, reply_to: Pid<PoolReply>, tok: i64) -> PoolSt {
        let origins1 = begin_close_origins(poolst_origins(st), map_keys(poolst_origins(st)));
        let st1 = poolst_with_close_waiters(
            poolst_with_closing(poolst_with_origins(st, origins1), true),
            cons(cons(reply_to, tok), poolst_close_waiters(st))
        );
        st1
    }

    /// Admit existing keys, or make room for a new key within the global cap without disturbing in-flight work.
    // local
    // !caps: (!io !actors !try)
    fn coord_checkout(st: PoolSt, origin: String, h2_p: bool, holder: Pid<PoolReply>, tok: i64) -> PoolSt {
        let os = poolst_origins(st);
        let full = ((!os.contains_key(origin)) && (os.len() >= max_origins()));
        let s = if (al_truthy(&(full)) && (!al_truthy(&(poolst_closing(st))))) {
            evict_origin(st, map_keys(os))
        } else {
            st
        };
        if al_truthy(&(poolst_closing(s))) {
            safe_send(holder, acr_http_pool::PoolReply::CheckoutDenied(tok, "pool closed"));
            s
        } else if (al_truthy(&(full)) && (poolst_origins(s).len() >= max_origins())) {
            safe_send(holder, acr_http_pool::PoolReply::CheckoutDenied(tok, "origin capacity"));
            s
        } else if al_truthy(&(h2_p)) {
            coord_checkout_h2(s, origin, holder, tok, net::acr_monotonic_ns())
        } else {
            coord_checkout_h1(s, origin, holder, tok, net::acr_monotonic_ns())
        }
    }

    /// Pool coordinator actor loop with automatic idle TTL eviction, holder crash reclamation, and drain-on-close.
    // local
    // !caps: (!io !actors !try)
    fn pool_coord_loop(st: PoolSt) -> Symbol {
        if (al_truthy(&(poolst_closing(st))) &&
            al_truthy(&(origins_drained_p(poolst_origins(st), map_keys(poolst_origins(st)))))) {
            ack_close_waiters(poolst_close_waiters(st), true);
            sym("closed")
        } else {
            let now = net::acr_monotonic_ns();
            let idle_ns = al_wrap((httppoolopts_max_idle_ms(poolst_opts(st)) * 1000000));
            let st0 = if al_truthy(&(poolst_closing(st))) {
                st
            } else {
                prune_all_origins(st, map_keys(poolst_origins(st)), now)
            };
            let nxt = if al_truthy(&(poolst_closing(st0))) {
                0
            } else {
                next_evict_ns(poolst_origins(st0), map_keys(poolst_origins(st0)), idle_ns, 0)
            };
            let wait_ms = if (nxt == 0) {
                60000
            } else {
                {
                    let diff = al_wrap((nxt - now));
                    clamp_pos(al_wrap((al_wrap(al_div(diff, 1000000)) + 1)), 1, 1, 60000)
                }
            };
            let __xar_msg = recv_timeout(wait_ms); // recv-match
            match __xar_msg {
                None => {
                    pool_coord_loop(st0)
                }
                Some(__xar_m) => {
                    if matches!(__xar_m, acr_http_pool::PoolCmd::PoolCheckout(..)) {
                        let origin = __xar_m.origin;
                        let h2_p = __xar_m.h2_p;
                        let reply_to = __xar_m.reply_to;
                        let tok = __xar_m.tok;
                        pool_coord_loop(coord_checkout(st0, origin, h2_p, reply_to, tok))
                    } else if matches!(__xar_m, acr_http_pool::PoolCmd::PoolH1Opened(..)) {
                        let holder = __xar_m.holder;
                        let tok = __xar_m.tok;
                        let src = __xar_m.conn;
                        pool_coord_loop(coord_h1_opened(st0, holder, tok, src))
                    } else if matches!(__xar_m, acr_http_pool::PoolCmd::PoolWaitCancel(..)) {
                        let origin = __xar_m.origin;
                        let h2_p = __xar_m.h2_p;
                        let who = __xar_m.reply_to;
                        let tok = __xar_m.tok;
                        pool_coord_loop(coord_cancel_wait(st0, origin, h2_p, who, tok))
                    } else if matches!(__xar_m, acr_http_pool::PoolCmd::PoolReleaseH1(..)) {
                        let origin = __xar_m.origin;
                        let conn = __xar_m.conn;
                        let connected = __xar_m.connected;
                        let resumed = __xar_m.resumed;
                        let stale_retry = __xar_m.stale_retry;
                        let ticket = __xar_m.ticket;
                        let holder = __xar_m.holder;
                        let tok = __xar_m.tok;
                        pool_coord_loop(coord_release_h1(st0, origin, conn, connected, resumed, stale_retry, ticket, holder, tok))
                    } else if matches!(__xar_m, acr_http_pool::PoolCmd::PoolH2Register(..)) {
                        let origin = __xar_m.origin;
                        let client = __xar_m.client;
                        let resumed = __xar_m.resumed;
                        let ticket = __xar_m.ticket;
                        let reply_to = __xar_m.reply_to;
                        let conn_tok = __xar_m.conn_tok;
                        let reg_tok = __xar_m.reg_tok;
                        pool_coord_loop(coord_h2_register(st0, origin, client, resumed, ticket, reply_to, conn_tok, reg_tok, net::acr_monotonic_ns()))
                    } else if matches!(__xar_m, acr_http_pool::PoolCmd::PoolH2Done(..)) {
                        let origin = __xar_m.origin;
                        let slot_id = __xar_m.slot_id;
                        let health = __xar_m.health;
                        let stale_retry = __xar_m.stale_retry;
                        let holder = __xar_m.holder;
                        let tok = __xar_m.tok;
                        pool_coord_loop(coord_h2_done(st0, origin, slot_id, health, stale_retry, holder, tok, net::acr_monotonic_ns()))
                    } else if matches!(__xar_m, acr_http_pool::PoolCmd::PoolStatsReq(..)) {
                        let reply_to = __xar_m.reply_to;
                        let tok = __xar_m.tok;
                        let st1 = if al_truthy(&(poolst_closing(st0))) {
                            st0
                        } else {
                            prune_all_origins(st0, map_keys(poolst_origins(st0)), net::acr_monotonic_ns())
                        };
                        safe_send(reply_to, acr_http_pool::PoolReply::PoolStatsRes(tok, build_stats(st1)));
                        pool_coord_loop(st1)
                    } else if matches!(__xar_m, acr_http_pool::PoolCmd::PoolClose(..)) {
                        let reply_to = __xar_m.reply_to;
                        let tok = __xar_m.tok;
                        pool_coord_loop(coord_begin_close(st0, reply_to, tok))
                    } else if (is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) {
                        let p = head(tail(__xar_m));
                        pool_coord_loop(coord_holder_down(st0, p, net::acr_monotonic_ns()))
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// Fold raw (name . value) response headers into a lowercase map, joining duplicates with ", ".
    // local
    fn ex_headers_to_map(hl: Vec<(String, String)>, acc: HashMap<String, String>) -> HashMap<String, String> {
        if hl.is_none() {
            acc
        } else {
            let k = hp::http_ascii_lower(head(head(hl)));
            let v = tail(head(hl));
            ex_headers_to_map(tail(hl), map_put(acc, k, (if acc.contains_key(k) { concat(acc.get(k), ", ", v) } else { v })))
        }
    }

    /// Extract strongly-typed HttpPoolResp fields from a deadline-bounded HttpRespEx record.
    // local
    fn resp_ex_to_struct(rp: hc::Httprespex, reused: bool, resumed: bool) -> HttpPoolResp {
        make_httppoolresp(
            hc::httprespex_status(rp),
            ex_headers_to_map(hc::httprespex_header_list(rp), HashMap::new()),
            hc::httprespex_body(rp),
            reused,
            resumed,
            "http/1.1"
        )
    }

    /// Return ticket when it holds a valid unexpired ACT1 client ticket (after its 32-byte scope prefix), else "".
    // local
    // !caps: !io
    fn fresh_ticket_or_empty(ticket: String) -> String {
        if (ticket.len() <= 36) {
            ""
        } else {
            let now0 = asn1::x509_now_seconds();
            let body = (&ticket[32..ticket.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let d0 = (if (now0 < 0) { None } else { psk::tls_psk_decode_client_ticket(body, now0) });
            let d1 = if (d0.is_none() && (now0 >= 0)) {
                psk::tls_psk_decode_client_ticket(body, al_wrap((now0 + 1)))
            } else {
                d0
            };
            if ((!d1.is_none()) &&
                al_truthy(&(psk::tls_psk_client_fresh_p(d1, (if d0.is_none() { al_wrap((now0 + 1)) } else { now0 }))))) {
                ticket
            } else {
                ""
            }
        }
    }

    /// Overlay keys from src onto dst.
    // local
    fn merge_sym_map(dst: HashMap<Symbol, String>, src: HashMap<Symbol, String>, ks: Vec<Symbol>) -> HashMap<Symbol, String> {
        if ks.is_none() {
            dst
        } else {
            merge_sym_map(map_put(dst, head(ks), src.get(head(ks))), src, tail(ks))
        }
    }

    /// Merge caller TLS options with optional validated PSK ticket and ALPN override.
    /// Single-use 'ephemeral-seed is stripped so pooled connections and retries always use fresh OS CSPRNG entropy.
    // local
    // !caps: !io
    fn build_tls_opts(base: HashMap<Symbol, String>, override_: Option<HashMap<Symbol, String>>, ticket: String, alpn: String) -> HashMap<Symbol, String> {
        let m0 = map_del((if override_.is_none() { base } else { merge_sym_map(base, override_, map_keys(override_)) }), sym("ephemeral-seed"));
        let m1 = (if (alpn.len() > 0) { map_put(m0, sym("alpn"), alpn) } else { m0 });
        let tkt = fresh_ticket_or_empty(ticket);
        if (tkt.len() > 0) {
            map_put(m1, sym("session-ticket"), tkt)
        } else {
            m1
        }
    }

    /// Release an H1 connection back to coord, closing it locally if coord is unreachable.
    // local
    // !caps: (!io !actors !try)
    fn send_release_h1(coord: Pid<PoolCmd>, origin: String, conn: Option<IdleConn>, connected: bool, resumed: bool, stale_retry: bool, ticket: String, me: Pid<PoolReply>, tok: i64) -> bool {
        if al_truthy(&(safe_send(coord, acr_http_pool::PoolCmd::PoolReleaseH1(
            origin,
            conn,
            connected,
            resumed,
            stale_retry,
            ticket,
            me,
            tok
        )))) {
            true
        } else {
            if (!conn.is_none()) {
                close_idle_conn(conn);
            }
            None
        }
    }

    /// Connect in an independent worker so borrower exit during a dial or TLS handshake cannot orphan the socket.
    /// Delivery to the coordinator transfers ownership, not to the borrower until its lease has the handle.
    // local
    // !caps: (!io !fs-ro !actors !try)
    fn open_h1_worker(coord: Pid<PoolCmd>, holder: Pid<PoolReply>, tok: i64, host: String, port: i64, topts: Option<HashMap<Symbol, String>>, dl: i64) -> bool {
        let ms = ms_left(dl);
        let src: Option<hp::Dlsrc> = (if (ms <= 0) { None } else { (if topts.is_none() { {
            let fd = net::acr_tcp_connect_opt(host, port, ms);
            if fd.is_none() {
                None
            } else {
                hp::dlfd(fd)
            }
        } } else { {
            let c = hc::tls_connect_safe(
                host,
                port,
                al_map_get_or(topts, sym("sni"), host),
                map_put(topts, sym("timeout-ms"), ms.to_string())
            );
            if c.is_none() {
                None
            } else {
                hp::dltls(c)
            }
        } }) });
        if (al_truthy(&(safe_send(coord, acr_http_pool::PoolCmd::PoolH1Opened(holder, tok, src)))) &&
            al_truthy(&(__acr_rt_pid_alive(coord)))) {
            true
        } else if src.is_none() {
            None
        } else {
            net::acr_tcp_close(src_handle(src))
        }
    }

    /// Fence a raced fresh grant after giving up its lease, so its reply cannot accumulate in the mailbox.
    // local
    // !caps: !actors
    fn drain_h1_open(tok: i64) -> bool {
        let __xar_msg = recv_timeout(2000); // recv-match
        match __xar_msg {
            None => {
                None
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_http_pool::PoolReply::H1Opened(t0, _) if (t0 == tok) => {
                        drain_h1_open(tok)
                    }
                    acr_http_pool::PoolReply::PoolCancelAck(t0) if (t0 == tok) => {
                        true
                    }
                    _ => None
                }
            }
        }
    }

    /// Wait for a registered fresh connection within the exchange deadline.
    // local
    // !caps: (!io !fs-ro !actors !try)
    fn open_h1(coord: Pid<PoolCmd>, origin: String, holder: Pid<PoolReply>, tok: i64, host: String, port: i64, topts: Option<HashMap<Symbol, String>>, dl: i64) -> Option<hp::Dlsrc> {
        if (ms_left(dl) <= 0) {
            None
        } else {
            spawn(open_h1_worker, vec![coord, holder, tok, host, port, topts, dl]);
            let left = ms_left(dl);
            let __xar_msg = recv_timeout(left); // recv-match
            match __xar_msg {
                None => {
                    send_release_h1(coord, origin, None, None, None, None, "", holder, tok);
                    if (al_truthy(&(safe_send(coord, acr_http_pool::PoolCmd::PoolWaitCancel(origin, None, holder, tok)))) &&
                        al_truthy(&(__acr_rt_pid_alive(coord)))) {
                        drain_h1_open(tok);
                    }
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_http_pool::PoolReply::H1Opened(t0, src) if (t0 == tok) => {
                            src
                        }
                        _ => None
                    }
                }
            }
        }
    }

    /// Execute one HTTP/1.1 exchange under deadline-ns; returns #(resp keep-alive stale-0byte-eof).
    /// Enforces absolute deadline-ns across write and every read; marks stale only on 0-byte EOF/reset before deadline.
    // local
    // !caps: !io
    fn exchange_http(fd: i64, host: String, port: i64, method: String, path: String, headers: HashMap<String, String>, body: String, deadline_ns: i64, cap: i64, reused: bool) -> (Option<HttpPoolResp>, bool, bool) {
        if (ms_left(deadline_ns) <= 0) {
            vec![None, None, None]
        } else {
            let wire = hc::format_http_request_wire(host, port, method, path, headers, body, true);
            let r = exchange_ex(hp::dlfd(fd), wire, method, deadline_ns, 65536, cap);
            let rp = hc::httpreadex_resp(r);
            let tg = hc::httpreadex_tag(r);
            if (!rp.is_none()) {
                vec![resp_ex_to_struct(rp, reused, None), hc::httprespex_keep_alive(rp), None]
            } else {
                vec![
                    None,
                    None,
                    if al_truthy(&(reused)) {
                        (al_eq(tg, sym("closed")) || (al_eq(tg, sym("reset0")) && (ms_left(deadline_ns) > 5)))
                    } else {
                        None
                    }
                ]
            }
        }
    }

    /// Execute one HTTPS exchange under deadline-ns; returns #(resp keep-alive next-conn ticket stale-0byte-eof).
    /// Enforces absolute deadline-ns across write and every read; marks stale only on 0-byte EOF/reset before deadline.
    // local
    // !caps: !io
    fn exchange_https(conn: tls::Tlsconnection, host: String, port: i64, method: String, path: String, headers: HashMap<String, String>, body: String, deadline_ns: i64, cap: i64, reused: bool, resumed: bool) -> (Option<HttpPoolResp>, bool, tls::Tlsconnection, String, bool) {
        if (ms_left(deadline_ns) <= 0) {
            vec![None, None, conn, "", None]
        } else {
            let wire = hc::format_http_request_wire(host, port, method, path, headers, body, true);
            let r = exchange_ex(hp::dltls(conn), wire, method, deadline_ns, 65536, cap);
            let rp = hc::httpreadex_resp(r);
            let tg = hc::httpreadex_tag(r);
            let c3 = {
                let __xar_m = hc::httpreadex_src(r);
                if false {
                    c
                } else {
                    conn
                }
            };
            let tkt = tls::acr_tls_take_ticket(c3);
            if (!rp.is_none()) {
                vec![resp_ex_to_struct(rp, reused, resumed), hc::httprespex_keep_alive(rp), c3, tkt, None]
            } else {
                vec![
                    None,
                    None,
                    c3,
                    tkt,
                    if al_truthy(&(reused)) {
                        (al_eq(tg, sym("closed")) || (al_eq(tg, sym("reset0")) && (ms_left(deadline_ns) > 5)))
                    } else {
                        None
                    }
                ]
            }
        }
    }

    /// Perform one fresh HTTP/1.1 connect + exchange under deadline-ns and release back to pool.
    // local
    // !caps: (!io !fs-ro !actors !try)
    fn run_fresh_http(coord: Pid<PoolCmd>, origin: String, host: String, port: i64, method: String, path: String, headers: HashMap<String, String>, body: String, deadline_ns: i64, cap: i64, idle_ns: i64, stale_retry: bool, me: Pid<PoolReply>, tok: i64) -> Option<HttpPoolResp> {
        let __xar_m = open_h1(coord, origin, me, tok, host, port, None, deadline_ns);
        if false {
            let ex = exchange_http(fd, host, port, method, path, headers, body, deadline_ns, cap, None);
            let resp = al_at(ex, 0);
            let ka = al_at(ex, 1);
            let ret = if ((!resp.is_none()) && al_truthy(&(ka))) {
                acr_http_pool::IdleConn::IdleTcp(fd, al_wrap((net::acr_monotonic_ns() + idle_ns)))
            } else {
                None
            };
            if ret.is_none() {
                net::acr_tcp_close(fd);
            }
            send_release_h1(coord, origin, ret, true, None, stale_retry, "", me, tok);
            resp
        } else {
            send_release_h1(coord, origin, None, None, None, stale_retry, "", me, tok);
            None
        }
    }

    /// Perform one fresh HTTPS (TLS 1.3 + optional PSK ticket) connect + exchange under deadline-ns and release.
    // local
    // !caps: (!io !fs-ro !actors !try)
    fn run_fresh_https(coord: Pid<PoolCmd>, origin: String, host: String, port: i64, method: String, path: String, headers: HashMap<String, String>, body: String, deadline_ns: i64, cap: i64, idle_ns: i64, topts: HashMap<Symbol, String>, ticket: String, stale_retry: bool, me: Pid<PoolReply>, tok: i64) -> Option<HttpPoolResp> {
        let __xar_m = open_h1(coord, origin, me, tok, host, port, build_tls_opts(topts, None, ticket, "http/1.1"), deadline_ns);
        if false {
            let resumed = tls::acr_tls_resumed(conn);
            let ex = exchange_https(conn, host, port, method, path, headers, body, deadline_ns, cap, None, resumed);
            let resp = al_at(ex, 0);
            let ka = al_at(ex, 1);
            let c3 = al_at(ex, 2);
            let tkt = al_at(ex, 3);
            let ret = if ((!resp.is_none()) && al_truthy(&(ka))) {
                acr_http_pool::IdleConn::IdleTls(c3, al_wrap((net::acr_monotonic_ns() + idle_ns)))
            } else {
                None
            };
            if ret.is_none() {
                xa_try(
                    (|| -> bool {
                        tls::acr_tls_close(c3)
                    })
                );
            }
            send_release_h1(coord, origin, ret, true, resumed, stale_retry, tkt, me, tok);
            resp
        } else {
            send_release_h1(coord, origin, None, None, None, stale_retry, "", me, tok);
            None
        }
    }

    /// Drain any racing H1 checkout reply delivered before PoolCancelAck, returning resources cleanly.
    // local
    // !caps: (!io !actors !try)
    fn drain_cancel_h1(coord: Pid<PoolCmd>, origin: String, idle_ns: i64, me: Pid<PoolReply>, tok: i64) -> bool {
        let __xar_msg = recv_timeout(2000); // recv-match
        match __xar_msg {
            None => {
                None
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_http_pool::PoolReply::PoolCancelAck(t0) if (t0 == tok) => {
                        true
                    }
                    acr_http_pool::PoolReply::CheckoutTcp(t0, fd) if (t0 == tok) => {
                        send_release_h1(coord, origin, acr_http_pool::IdleConn::IdleTcp(fd, al_wrap((net::acr_monotonic_ns() + idle_ns))), None, None, None, "", me, tok);
                        drain_cancel_h1(coord, origin, idle_ns, me, tok)
                    }
                    acr_http_pool::PoolReply::CheckoutTls(t0, c, tkt) if (t0 == tok) => {
                        send_release_h1(coord, origin, acr_http_pool::IdleConn::IdleTls(c, al_wrap((net::acr_monotonic_ns() + idle_ns))), None, None, None, tkt, me, tok);
                        drain_cancel_h1(coord, origin, idle_ns, me, tok)
                    }
                    acr_http_pool::PoolReply::CheckoutFresh(t0, _) if (t0 == tok) => {
                        send_release_h1(coord, origin, None, None, None, None, "", me, tok);
                        drain_cancel_h1(coord, origin, idle_ns, me, tok)
                    }
                    acr_http_pool::PoolReply::CheckoutDenied(t0, _) if (t0 == tok) => {
                        drain_cancel_h1(coord, origin, idle_ns, me, tok)
                    }
                    _ => None
                }
            }
        }
    }

    /// Execute an HTTP/1.1 or HTTPS request under deadline-ns, retrying strictly on 0-byte stale keep-alive EOF/reset.
    // local
    // !caps: (!io !fs-ro !actors !try)
    fn exec_h1(pool: HttpPool, origin: String, https_p: bool, host: String, port: i64, method: String, path: String, headers: HashMap<String, String>, body: String, deadline_ns: i64, cap: i64, topts: HashMap<Symbol, String>) -> Option<HttpPoolResp> {
        let coord = httppool_coord(pool);
        let idle_ns = al_wrap((httppoolopts_max_idle_ms(httppool_opts(pool)) * 1000000));
        let tok = next_tok(pool);
        let w_ms = ms_left(deadline_ns);
        let me: Pid<PoolReply> = self_();
        if ((tok < 0) ||
            (w_ms <= 0) ||
            (!(al_truthy(&(safe_send(coord, acr_http_pool::PoolCmd::PoolCheckout(origin, None, me, tok))))))) {
            None
        } else {
            let co = {
                let __xar_msg = recv_timeout(w_ms); // recv-match
                match __xar_msg {
                    None => {
                        safe_send(coord, acr_http_pool::PoolCmd::PoolWaitCancel(origin, None, me, tok));
                        drain_cancel_h1(coord, origin, idle_ns, me, tok);
                        acr_http_pool::PoolReply::CheckoutDenied(tok, "checkout timeout")
                    }
                    Some(__xar_m) => {
                        match __xar_m {
                            acr_http_pool::PoolReply::CheckoutTcp(t0, fd) if (t0 == tok) => {
                                acr_http_pool::PoolReply::CheckoutTcp(t0, fd)
                            }
                            acr_http_pool::PoolReply::CheckoutTls(t0, c, tkt) if (t0 == tok) => {
                                acr_http_pool::PoolReply::CheckoutTls(t0, c, tkt)
                            }
                            acr_http_pool::PoolReply::CheckoutFresh(t0, tkt) if (t0 == tok) => {
                                acr_http_pool::PoolReply::CheckoutFresh(t0, tkt)
                            }
                            acr_http_pool::PoolReply::CheckoutDenied(t0, r) if (t0 == tok) => {
                                acr_http_pool::PoolReply::CheckoutDenied(t0, r)
                            }
                            _ => None
                        }
                    }
                }
            };
            match co {
                acr_http_pool::PoolReply::CheckoutFresh(_, tkt) => {
                    if al_truthy(&(https_p)) {
                        run_fresh_https(coord, origin, host, port, method, path, headers, body, deadline_ns, cap, idle_ns, topts, tkt, None, me, tok)
                    } else {
                        run_fresh_http(coord, origin, host, port, method, path, headers, body, deadline_ns, cap, idle_ns, None, me, tok)
                    }
                }
                acr_http_pool::PoolReply::CheckoutTcp(_, fd) => {
                    let ex = exchange_http(fd, host, port, method, path, headers, body, deadline_ns, cap, true);
                    let resp = al_at(ex, 0);
                    let ka = al_at(ex, 1);
                    let stale = al_at(ex, 2);
                    if (!resp.is_none()) {
                        let ret = if al_truthy(&(ka)) {
                            acr_http_pool::IdleConn::IdleTcp(fd, al_wrap((net::acr_monotonic_ns() + idle_ns)))
                        } else {
                            None
                        };
                        if ret.is_none() {
                            net::acr_tcp_close(fd);
                        }
                        send_release_h1(coord, origin, ret, None, None, None, "", me, tok);
                        resp
                    } else if (al_truthy(&(stale)) && al_truthy(&(idempotent_method_p(method))) && (ms_left(deadline_ns) > 0)) {
                        net::acr_tcp_close(fd);
                        run_fresh_http(coord, origin, host, port, method, path, headers, body, deadline_ns, cap, idle_ns, true, me, tok)
                    } else {
                        net::acr_tcp_close(fd);
                        send_release_h1(coord, origin, None, None, None, None, "", me, tok);
                        None
                    }
                }
                acr_http_pool::PoolReply::CheckoutTls(_, conn, cached_tkt) => {
                    let ex = exchange_https(conn, host, port, method, path, headers, body, deadline_ns, cap, true, None);
                    let resp = al_at(ex, 0);
                    let ka = al_at(ex, 1);
                    let c3 = al_at(ex, 2);
                    let tkt = al_at(ex, 3);
                    let stale = al_at(ex, 4);
                    let best_tkt = (if (tkt.len() > 0) { tkt } else { cached_tkt });
                    if (!resp.is_none()) {
                        let ret = if al_truthy(&(ka)) {
                            acr_http_pool::IdleConn::IdleTls(c3, al_wrap((net::acr_monotonic_ns() + idle_ns)))
                        } else {
                            None
                        };
                        if ret.is_none() {
                            xa_try(
                                (|| -> bool {
                                    tls::acr_tls_close(c3)
                                })
                            );
                        }
                        send_release_h1(coord, origin, ret, None, None, None, best_tkt, me, tok);
                        resp
                    } else if (al_truthy(&(stale)) && al_truthy(&(idempotent_method_p(method))) && (ms_left(deadline_ns) > 0)) {
                        xa_try(
                            (|| -> bool {
                                tls::acr_tls_close(c3)
                            })
                        );
                        run_fresh_https(coord, origin, host, port, method, path, headers, body, deadline_ns, cap, idle_ns, topts, best_tkt, true, me, tok)
                    } else {
                        xa_try(
                            (|| -> bool {
                                tls::acr_tls_close(c3)
                            })
                        );
                        send_release_h1(coord, origin, None, None, None, None, best_tkt, me, tok);
                        None
                    }
                }
                _ => {
                    None
                }
            }
        }
    }

    /// Open one fresh HTTP/2 client connection (h2c or TLS 1.3 ALPN h2) under deadline-ns; a non-empty auth is the
    /// RFC 9113 :authority (else host:port for h2c, sni:port for h2).
    // local
    // !caps: (!io !fs-ro !actors !try)
    fn connect_h2_one(tls_p: bool, host: String, auth: String, port: i64, topts: HashMap<Symbol, String>, ticket: String, deadline_ns: i64, cap: i64) -> (Option<h2::H2client>, bool, String) {
        let c_ms = ms_left(deadline_ns);
        if (c_ms <= 0) {
            vec![None, None, ""]
        } else if (!al_truthy(&(tls_p))) {
            let fd = net::acr_tcp_connect_opt(host, port, c_ms);
            if fd.is_none() {
                vec![None, None, ""]
            } else {
                vec![
                    h2::acr_h2_connect_transport_opts(
                        h2::acr_h2_tcp_transport(fd),
                        (if (auth.len() > 0) { auth } else { concat(host, ":", port.to_string()) }),
                        "http",
                        cap
                    ),
                    None,
                    ""
                ]
            }
        } else {
            let sni = al_map_get_or(topts, sym("sni"), host);
            let copts0 = build_tls_opts(topts, None, ticket, "h2");
            let copts = map_put(copts0, sym("timeout-ms"), c_ms.to_string());
            let conn = hc::tls_connect_safe(host, port, sni, copts);
            if conn.is_none() {
                vec![None, None, ""]
            } else if (!(tls::acr_tls_alpn(conn) == "h2")) {
                xa_try(
                    (|| -> bool {
                        tls::acr_tls_close(conn)
                    })
                );
                vec![None, None, ""]
            } else {
                let resumed = tls::acr_tls_resumed(conn);
                let tkt = tls::acr_tls_take_ticket(conn);
                let sp = gt::tls_split(conn);
                if sp.is_none() {
                    xa_try(
                        (|| -> bool {
                            tls::acr_tls_close(conn)
                        })
                    );
                    vec![None, resumed, tkt]
                } else {
                    let a1 = if (auth.len() > 0) {
                        auth
                    } else {
                        concat((if (sni.len() > 0) { sni } else { host }), ":", port.to_string())
                    };
                    let cli = h2::acr_h2_connect_transport_opts(head(sp), a1, "https", cap);
                    vec![cli, resumed, tkt]
                }
            }
        }
    }

    /// Drain any racing H2 checkout reply delivered before PoolCancelAck, returning slots cleanly.
    // local
    // !caps: (!io !actors !try)
    fn drain_cancel_h2(coord: Pid<PoolCmd>, origin: String, me: Pid<PoolReply>, tok: i64) -> bool {
        let __xar_msg = recv_timeout(2000); // recv-match
        match __xar_msg {
            None => {
                None
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_http_pool::PoolReply::PoolCancelAck(t0) if (t0 == tok) => {
                        true
                    }
                    acr_http_pool::PoolReply::CheckoutH2Use(t0, sid, _, _) if (t0 == tok) => {
                        safe_send(coord, acr_http_pool::PoolCmd::PoolH2Done(origin, sid, sym("ok"), None, me, tok));
                        drain_cancel_h2(coord, origin, me, tok)
                    }
                    acr_http_pool::PoolReply::CheckoutH2Connect(t0, _) if (t0 == tok) => {
                        safe_send(coord, acr_http_pool::PoolCmd::PoolH2Register(origin, None, None, "", me, tok, tok));
                        drain_cancel_h2(coord, origin, me, tok)
                    }
                    acr_http_pool::PoolReply::CheckoutDenied(t0, _) if (t0 == tok) => {
                        drain_cancel_h2(coord, origin, me, tok)
                    }
                    _ => None
                }
            }
        }
    }

    /// Execute an HTTP/2 request under one overall deadline-ns, with stream-isolated timeouts and GOAWAY drain.
    // local
    // !caps: (!io !fs-ro !actors !try)
    fn exec_h2(pool: HttpPool, origin: String, tls_p: bool, host: String, auth: String, port: i64, method: String, path: String, headers: HashMap<String, String>, body: String, deadline_ns: i64, cap: i64, topts: HashMap<Symbol, String>, can_retry: bool) -> Option<HttpPoolResp> {
        let coord = httppool_coord(pool);
        let tok = next_tok(pool);
        let w_ms = ms_left(deadline_ns);
        let me: Pid<PoolReply> = self_();
        if ((tok < 0) ||
            (w_ms <= 0) ||
            (!(al_truthy(&(safe_send(coord, acr_http_pool::PoolCmd::PoolCheckout(origin, true, me, tok))))))) {
            None
        } else {
            let co = {
                let __xar_msg = recv_timeout(w_ms); // recv-match
                match __xar_msg {
                    None => {
                        safe_send(coord, acr_http_pool::PoolCmd::PoolWaitCancel(origin, true, me, tok));
                        drain_cancel_h2(coord, origin, me, tok);
                        acr_http_pool::PoolReply::CheckoutDenied(tok, "checkout timeout")
                    }
                    Some(__xar_m) => {
                        match __xar_m {
                            acr_http_pool::PoolReply::CheckoutH2Use(t0, sid, cli, reused) if (t0 == tok) => {
                                acr_http_pool::PoolReply::CheckoutH2Use(t0, sid, cli, reused)
                            }
                            acr_http_pool::PoolReply::CheckoutH2Connect(t0, tkt) if (t0 == tok) => {
                                acr_http_pool::PoolReply::CheckoutH2Connect(t0, tkt)
                            }
                            acr_http_pool::PoolReply::CheckoutDenied(t0, r) if (t0 == tok) => {
                                acr_http_pool::PoolReply::CheckoutDenied(t0, r)
                            }
                            _ => None
                        }
                    }
                }
            };
            match co {
                acr_http_pool::PoolReply::CheckoutH2Connect(_, tkt) => {
                    let cr = connect_h2_one(tls_p, host, auth, port, topts, tkt, deadline_ns, cap);
                    let cli = al_at(cr, 0);
                    let resumed = al_at(cr, 1);
                    let tkt1 = al_at(cr, 2);
                    let tok2 = next_tok(pool);
                    let r_ms = ms_left(deadline_ns);
                    if (tok2 < 0) {
                        if (!cli.is_none()) {
                            close_h2_async(cli);
                        }
                        safe_send(coord, acr_http_pool::PoolCmd::PoolH2Register(origin, None, None, "", me, tok, 0));
                        None
                    } else if (!(al_truthy(&(safe_send(coord, acr_http_pool::PoolCmd::PoolH2Register(origin, cli, resumed, tkt1, me, tok, tok2)))))) {
                        if (!cli.is_none()) {
                            close_h2_async(cli);
                        }
                        None
                    } else {
                        let reg = {
                            let __xar_msg = recv_timeout((if (r_ms > 0) { r_ms } else { 500 })); // recv-match
                            match __xar_msg {
                                None => {
                                    safe_send(coord, acr_http_pool::PoolCmd::PoolWaitCancel(origin, true, me, tok2));
                                    drain_cancel_h2(coord, origin, me, tok2);
                                    acr_http_pool::PoolReply::CheckoutDenied(tok2, "register timeout")
                                }
                                Some(__xar_m) => {
                                    match __xar_m {
                                        acr_http_pool::PoolReply::CheckoutH2Use(t0, sid, c0, reused) if (t0 == tok2) => {
                                            acr_http_pool::PoolReply::CheckoutH2Use(t0, sid, c0, reused)
                                        }
                                        acr_http_pool::PoolReply::CheckoutDenied(t0, r) if (t0 == tok2) => {
                                            acr_http_pool::PoolReply::CheckoutDenied(t0, r)
                                        }
                                        _ => None
                                    }
                                }
                            }
                        };
                        match reg {
                            acr_http_pool::PoolReply::CheckoutH2Use(_, sid, c0, reused) => {
                                run_h2_on_slot(pool, origin, tls_p, host, auth, port, method, path, headers, body, deadline_ns, cap, topts, sid, c0, reused, resumed, can_retry, me, tok2)
                            }
                            _ => {
                                None
                            }
                        }
                    }
                }
                acr_http_pool::PoolReply::CheckoutH2Use(_, sid, cli, reused) => {
                    run_h2_on_slot(pool, origin, tls_p, host, auth, port, method, path, headers, body, deadline_ns, cap, topts, sid, cli, reused, None, can_retry, me, tok)
                }
                _ => {
                    None
                }
            }
        }
    }

    /// Run one H2 request strictly within deadline-ns, cancelling the stream via RST_STREAM on timeout.
    // local
    // !caps: (!io !actors)
    fn h2_request_until(cli: h2::H2client, method: String, path: String, headers: HashMap<String, String>, body: String, deadline_ns: i64) -> h2::H2result {
        let a_ms = ms_left(deadline_ns);
        if (a_ms <= 0) {
            h2::h2err("request timeout")
        } else {
            let h = h2::acr_h2_request_async_within(cli, method, path, headers, body, a_ms);
            let sid = h2::h2streamhandle_stream_id(h);
            if (sid < 0) {
                h2::h2err("stream failed to start")
            } else {
                let r_ms = ms_left(deadline_ns);
                let r = (if (r_ms <= 0) { h2::h2err("request timeout") } else { h2::acr_h2_await(h, r_ms) });
                let __xar_m = r;
                if false {
                    if (d == "request timeout") {
                        h2::acr_h2_cancel_stream(cli, sid);
                    }
                    r
                } else {
                    r
                }
            }
        }
    }

    /// Execute one HTTP/2 stream on a checked-out H2Slot:
    ///   - per-stream timeout / RST_STREAM keeps the shared H2 connection healthy ('ok), never killing siblings
    ///   - GOAWAY marks the slot draining ('drain) so sibling streams <= last-stream-id finish cleanly
    ///   - fatal transport/protocol errors evict & close immediately ('dead)
    // local
    // !caps: (!io !fs-ro !actors !try)
    fn run_h2_on_slot(pool: HttpPool, origin: String, tls_p: bool, host: String, auth: String, port: i64, method: String, path: String, headers: HashMap<String, String>, body: String, deadline_ns: i64, cap: i64, topts: HashMap<Symbol, String>, slot_id: i64, cli: h2::H2client, reused: bool, resumed: bool, can_retry: bool, me: Pid<PoolReply>, tok: i64) -> Option<HttpPoolResp> {
        let coord = httppool_coord(pool);
        let res_2 = h2_request_until(cli, method, path, headers, body, deadline_ns);
        let __xar_m = res_2;
        if false {
            safe_send(coord, acr_http_pool::PoolCmd::PoolH2Done(origin, slot_id, sym("ok"), None, me, tok));
            make_httppoolresp(status, hdrs, rbody, reused, resumed, "h2")
        } else if false {
            safe_send(coord, acr_http_pool::PoolCmd::PoolH2Done(origin, slot_id, sym("ok"), None, me, tok));
            None
        } else if false {
            let retry = if al_truthy(&(can_retry)) {
                if al_truthy(&(reused)) {
                    (if al_truthy(&(idempotent_method_p(method))) { (ms_left(deadline_ns) > 0) } else { None })
                } else {
                    None
                }
            } else {
                None
            };
            safe_send(coord, acr_http_pool::PoolCmd::PoolH2Done(origin, slot_id, sym("drain"), retry, me, tok));
            if al_truthy(&(retry)) {
                exec_h2(pool, origin, tls_p, host, auth, port, method, path, headers, body, deadline_ns, cap, topts, None)
            } else {
                None
            }
        } else if false {
            if ((detail == "request timeout") || (detail == "response body exceeds max-body")) {
                safe_send(coord, acr_http_pool::PoolCmd::PoolH2Done(origin, slot_id, sym("ok"), None, me, tok));
                None
            } else if (detail == "stream failed to start") {
                let retry = (if al_truthy(&(can_retry)) { (ms_left(deadline_ns) > 0) } else { None });
                safe_send(coord, acr_http_pool::PoolCmd::PoolH2Done(origin, slot_id, sym("drain"), retry, me, tok));
                if al_truthy(&(retry)) {
                    exec_h2(pool, origin, tls_p, host, auth, port, method, path, headers, body, deadline_ns, cap, topts, None)
                } else {
                    None
                }
            } else {
                let retry = if al_truthy(&(can_retry)) {
                    if al_truthy(&(reused)) {
                        (if al_truthy(&(idempotent_method_p(method))) { (ms_left(deadline_ns) > 0) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                };
                safe_send(coord, acr_http_pool::PoolCmd::PoolH2Done(origin, slot_id, sym("dead"), retry, me, tok));
                if al_truthy(&(retry)) {
                    exec_h2(pool, origin, tls_p, host, auth, port, method, path, headers, body, deadline_ns, cap, topts, None)
                } else {
                    None
                }
            }
        } else {
            None
        }
    }

    /// Create a new actor-supervised persistent HTTP/1.1 + HTTPS/TLS-PSK + HTTP/2 connection pool.
    // !caps: (!io !actors !try)
    pub fn http_pool_new(opts: HttpPoolOpts) -> HttpPool {
        let o = norm_opts(opts);
        let st = make_poolst(
            o,
            HashMap::new(),
            HashMap::new(),
            HashMap::new(),
            None,
            None,
            1,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0
        );
        let coord = spawn(pool_coord_loop, vec![st]);
        let tgen = spawn(
            (|| {
                monitor(coord);
                tok_gen_loop(1, coord)
            }),
            None
        );
        make_httppool(coord, tgen, o)
    }

    /// Validate the request line target and route one pooled request to the HTTP/1.1, HTTPS, h2c or h2 executor;
    /// host is the socket dial target, a non-empty auth overrides the HTTP/2 :authority, and cap bounds the body read.
    // local
    // !caps: (!io !fs-ro !actors !try)
    fn pool_dispatch(pool: HttpPool, scheme: String, origin: String, host: String, auth: String, port: i64, method: String, path: String, headers: HashMap<String, String>, body: String, timeout_ms: i64, topts: HashMap<Symbol, String>, cap: i64) -> Option<HttpPoolResp> {
        let req_path = (if (path.len() > 0) { path } else { "/" });
        let tmo = clamp_pos(timeout_ms, httppoolopts_request_timeout_ms(httppool_opts(pool)), 1, 86400000);
        let deadline_ns = al_wrap((net::acr_monotonic_ns() + al_wrap((tmo * 1000000))));
        if (!(al_truthy(&(hp::http_token_range_p(method, 0, method.len()))) &&
            al_truthy(&(hp::wire_atom_p(req_path))) &&
            al_truthy(&(hp::wire_atom_p(host))) &&
            (port > 0))) {
            None
        } else if (scheme == "http") {
            if al_truthy(&(pool_h1_headers_safe_p(headers, map_keys(headers)))) {
                exec_h1(pool, origin, None, host, port, method, req_path, headers, body, deadline_ns, cap, topts)
            } else {
                None
            }
        } else if (scheme == "https") {
            if al_truthy(&(pool_h1_headers_safe_p(headers, map_keys(headers)))) {
                exec_h1(pool, origin, true, host, port, method, req_path, headers, body, deadline_ns, cap, topts)
            } else {
                None
            }
        } else if (scheme == "h2c") {
            exec_h2(pool, origin, None, host, auth, port, method, req_path, headers, body, deadline_ns, cap, topts, true)
        } else if (scheme == "h2") {
            exec_h2(pool, origin, true, host, auth, port, method, req_path, headers, body, deadline_ns, cap, topts, true)
        } else {
            None
        }
    }

    /// Perform a pooled HTTP/HTTPS/H2 request with explicit timeout-ms (<= 0 uses pool default) and optional TLS overrides.
    /// Supported schemes: "http" (HTTP/1.1), "https" (TLS 1.3 + PSK), "h2c" (cleartext HTTP/2), "h2" (TLS 1.3 ALPN h2).
    // !caps: (!io !fs-ro !actors !try)
    pub fn http_pool_request_opts(pool: HttpPool, scheme: String, host: String, port: i64, method: String, path: String, headers: HashMap<String, String>, body: String, timeout_ms: i64, tls_override: Option<HashMap<Symbol, String>>) -> Option<HttpPoolResp> {
        let base = httppoolopts_tls_opts(httppool_opts(pool));
        let has_seed = (
            base.contains_key(sym("ephemeral-seed")) ||
            ((!tls_override.is_none()) && tls_override.contains_key(sym("ephemeral-seed")))
        );
        if (al_truthy(&(has_seed)) && ((scheme == "https") || (scheme == "h2"))) {
            None
        } else {
            let topts = build_tls_opts(base, tls_override, "", "");
            pool_dispatch(pool, scheme, origin_key_for(scheme, host, port, topts), host, "", port, method, path, headers, body, timeout_ms, topts, 16777216)
        }
    }

    /// Build a pinned dial target with no extra response cap (see HttpPoolDial for field semantics).
    pub fn http_pool_dial(dial_ip: String, authority: String, partition_key: String, tls_opts: HashMap<Symbol, String>) -> HttpPoolDial {
        make_httppooldial(dial_ip, authority, partition_key, tls_opts, 0)
    }

    /// Fail-closed check of a pinned request: "" when valid, else the first defect as a stable ERR_POOL_* code. An
    /// authority port must equal port. TLS schemes need a DNS-name or IPv4 authority (no bracketed IPv6 SNI), a 32-byte
    /// 'pin or a 'ca-pem after merging pool defaults (CA contents are verified at connect), never
    /// 'insecure-skip-verify, and any explicit 'sni must equal the authority host.
    // !caps: !io
    pub fn http_pool_dial_error(pool: HttpPool, scheme: String, d: HttpPoolDial, port: i64) -> String {
        let ip = httppooldial_dial_ip(d);
        let asp = hc::http_authority_split(httppooldial_authority(d));
        let ah = head(asp);
        let pk = httppooldial_partition_key(d);
        let to = build_tls_opts(httppoolopts_tls_opts(httppool_opts(pool)), httppooldial_tls_opts(d), "", "");
        let pin = al_map_get_or(to, sym("pin"), "");
        if (!((scheme == "http") || (scheme == "https") || (scheme == "h2c") || (scheme == "h2"))) {
            "ERR_POOL_SCHEME"
        } else if (!((port > 0) && (port <= 65535))) {
            "ERR_POOL_PORT"
        } else if (!al_truthy(&(hc::http_ipv4_literal_p(ip)))) {
            "ERR_POOL_DIAL_IP"
        } else if ((ah == "") || (!((tail(asp) == 0) || (tail(asp) == port)))) {
            "ERR_POOL_AUTHORITY"
        } else if (!((pk.len() <= 2048) && al_truthy(&(visible_p(pk, 0, pk.len()))))) {
            "ERR_POOL_PARTITION"
        } else if (httppooldial_max_response_bytes(d) < 0) {
            "ERR_POOL_LIMIT"
        } else if ((scheme == "http") || (scheme == "h2c")) {
            ""
        } else if (httppoolopts_tls_opts(httppool_opts(pool)).contains_key(sym("ephemeral-seed")) ||
            httppooldial_tls_opts(d).contains_key(sym("ephemeral-seed"))) {
            "ERR_POOL_TLS_SEED"
        } else if ((al_at(httppooldial_authority(d), 0) == 91) || (!(al_map_get_or(to, sym("sni"), ah) == ah))) {
            "ERR_POOL_SNI"
        } else if (!(al_map_get_or(to, sym("insecure-skip-verify"), "false") == "false")) {
            "ERR_POOL_TLS_INSECURE"
        } else if (!((pin.len() == 32) || ((pin == "") && ((al_map_get_or(to, sym("ca-pem"), "")).len() > 0)))) {
            "ERR_POOL_TLS_TRUST"
        } else {
            ""
        }
    }

    /// DNS-rebind-safe pooled request: dials the validated dial-ip verbatim while sending the authority as the only
    /// HTTP/1.1 Host (caller host headers are dropped) or as HTTP/2 :authority, and its host as TLS SNI. Connections,
    /// H2 streams and PSK tickets are keyed by (partition-key, scheme, dial-ip, port, authority, cap, TLS scope), so
    /// distinct sites, vhosts or pins never share one (a caller or pool-default 'session-ticket is dropped). Returns nil
    /// on invalid input (before any I/O), on an unloadable 'ca-pem or client identity, on failure, or once a body exceeds
    /// max-response-bytes (the read stops there and that HTTP/1.1 connection is not pooled).
    // !caps: (!io !fs-ro !actors !try)
    pub fn http_pool_request_pinned(pool: HttpPool, scheme: String, d: HttpPoolDial, port: i64, method: String, path: String, headers: HashMap<String, String>, body: String, timeout_ms: i64) -> Option<HttpPoolResp> {
        if (!(http_pool_dial_error(pool, scheme, d, port) == "")) {
            None
        } else {
            let auth = httppooldial_authority(d);
            let ip = httppooldial_dial_ip(d);
            let to = map_del(build_tls_opts(httppoolopts_tls_opts(httppool_opts(pool)), httppooldial_tls_opts(d), "", ""), sym("session-ticket"));
            let topts = map_put(to, sym("sni"), head(hc::http_authority_split(auth)));
            let h1_p = ((scheme == "http") || (scheme == "https"));
            let hdrs0 = strip_host_headers(headers, map_keys(headers), HashMap::new());
            let cap0 = httppooldial_max_response_bytes(d);
            let cap = (if ((cap0 > 0) && (cap0 < 16777216)) { cap0 } else { 16777216 });
            let origin = dial_origin_key(scheme, ip, port, auth, httppooldial_partition_key(d), topts, cap);
            pool_dispatch(pool, scheme, origin, ip, (if al_truthy(&(h1_p)) { "" } else { auth }), port, method, path, (if al_truthy(&(h1_p)) { map_put(hdrs0, "Host", auth) } else { hdrs0 }), body, timeout_ms, topts, cap)
        }
    }

    /// Perform a pooled HTTP/HTTPS/H2 request using the pool's default timeout and TLS options.
    // !caps: (!io !fs-ro !actors !try)
    pub fn http_pool_request(pool: HttpPool, scheme: String, host: String, port: i64, method: String, path: String, headers: HashMap<String, String>, body: String) -> Option<HttpPoolResp> {
        http_pool_request_opts(pool, scheme, host, port, method, path, headers, body, 0, None)
    }

    /// Return a point-in-time HttpPoolStats snapshot (evicting expired idle sockets first).
    // !caps: (!io !actors)
    pub fn http_pool_stats(pool: HttpPool) -> HttpPoolStats {
        let coord = httppool_coord(pool);
        let tok = next_tok(pool);
        let me: Pid<PoolReply> = self_();
        if (tok < 0) {
            make_httppoolstats(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        } else {
            send(coord, acr_http_pool::PoolCmd::PoolStatsReq(me, tok));
            let __xar_msg = recv_timeout(5000); // recv-match
            match __xar_msg {
                None => {
                    make_httppoolstats(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_http_pool::PoolReply::PoolStatsRes(t0, st) if (t0 == tok) => {
                            st
                        }
                        _ => None
                    }
                }
            }
        }
    }

    /// Gracefully close all idle HTTP/1.1, HTTPS, and H2 connections, drain in-flight requests without leaking fds,
    /// and stop the pool coordinator.
    // !caps: (!io !actors)
    pub fn http_pool_close(pool: HttpPool) -> bool {
        let coord = httppool_coord(pool);
        let tok = next_tok(pool);
        let me: Pid<PoolReply> = self_();
        monitor(coord);
        if (tok < 0) {
            true
        } else {
            send(coord, acr_http_pool::PoolCmd::PoolClose(me, tok));
            let ok = {
                let __xar_msg = recv_timeout(10000); // recv-match
                match __xar_msg {
                    None => {
                        None
                    }
                    Some(__xar_m) => {
                        if (matches!(__xar_m, acr_http_pool::PoolReply::PoolAck(..)) &&
                            (|t0, ok0| (t0 == tok))(__xar_m.tok, __xar_m.ok)) {
                            let t0 = __xar_m.tok;
                            let ok0 = __xar_m.ok;
                            {
                                let __xar_msg_2 = recv_timeout(5000); // recv-match
                                match __xar_msg_2 {
                                    None => {
                                        None;
                                    }
                                    Some(__xar_m_2) => {
                                        if ((is_pair(__xar_m_2) && (head(__xar_m_2) == sym("down")) && (is_pair(tail(__xar_m_2)) && (is_pair(tail(tail(__xar_m_2))) && tail(tail(tail(__xar_m_2))).is_none()))) &&
                                            (|p| (p == coord))(head(tail(__xar_m_2)))) {
                                            let p = head(tail(__xar_m_2));
                                            true;
                                        }
                                    }
                                }
                            }
                            ok0
                        } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                            (|p| (p == coord))(head(tail(__xar_m)))) {
                            let p = head(tail(__xar_m));
                            true
                        } else {
                            None
                        }
                    }
                }
            };
            send(httppool_tok_gen(pool), acr_http_pool::TokCmd::TokStop);
            ok
        }
    }

    /// Options of http-pool-request-pinned-ex: absolute monotonic deadline (net/acr-monotonic-ns), wire head cap
    /// (1..1 MiB, cumulative over interim heads), body cap (0 keeps 16 MiB) and no-reuse (fresh, closed after use).
    pub struct HttpPoolReqOpts {
        pub deadline_ns: i64,
        pub max_header_bytes: i64,
        pub max_response_bytes: i64,
        pub no_reuse: bool,
    }

    pub fn make_httppoolreqopts(deadline_ns: i64, max_header_bytes: i64, max_response_bytes: i64, no_reuse: bool) -> HttpPoolReqOpts {
        HttpPoolReqOpts { deadline_ns, max_header_bytes, max_response_bytes, no_reuse }
    }

    /// Typed pinned response: status, raw header lines in wire order, the final head's raw byte count and the body.
    pub struct HttpPoolRespEx {
        pub status: i64,
        pub header_list: Vec<(String, String)>,
        pub head_bytes: i64,
        pub body: String,
    }

    pub fn make_httppoolrespex(status: i64, header_list: Vec<(String, String)>, head_bytes: i64, body: String) -> HttpPoolRespEx {
        HttpPoolRespEx { status, header_list, head_bytes, body }
    }

    /// Typed pinned failure. PoolErrTrust is a pre-I/O TLS policy refusal; PoolErrTlsOrConnect is every nil of the
    /// TLS connector (never retried); only plaintext dials report PoolErrConnect. PoolErrReset0 means no response byte
    /// arrived, unlike PoolErrReset. PoolErrBusy means all retained origin slots are in use.
    #[derive(Debug, Clone, PartialEq)]
    pub enum HttpPoolErr {
        PoolErrInvalid(String),
        PoolErrTrust,
        PoolErrConnect,
        PoolErrTlsOrConnect,
        PoolErrReset0,
        PoolErrReset,
        PoolErrTimeout,
        PoolErrHeadTooLarge,
        PoolErrBodyTooLarge,
        PoolErrProtocol(String),
        PoolErrBusy,
        PoolErrClosed,
    }

    /// Default pinned-ex options: deadline timeout-ms from now (clamped to 1..86400000 ms), 64 KiB head cap,
    /// 16 MiB body cap, reuse allowed.
    // !caps: !io
    pub fn http_pool_req_opts_default(timeout_ms: i64) -> HttpPoolReqOpts {
        make_httppoolreqopts(
            al_wrap((net::acr_monotonic_ns() + al_wrap((clamp_pos(timeout_ms, 10000, 1, 86400000) * 1000000)))),
            65536,
            16777216,
            None
        )
    }

    /// HttpPoolErr of a failed -ex read outcome.
    // local
    fn read_err(r: hc::Httpreadex) -> HttpPoolErr {
        let tg = hc::httpreadex_tag(r);
        if al_eq(tg, sym("timeout")) {
            acr_http_pool::HttpPoolErr::PoolErrTimeout
        } else if al_eq(tg, sym("head-too-large")) {
            acr_http_pool::HttpPoolErr::PoolErrHeadTooLarge
        } else if al_eq(tg, sym("body-too-large")) {
            acr_http_pool::HttpPoolErr::PoolErrBodyTooLarge
        } else if al_eq(tg, sym("closed")) {
            acr_http_pool::HttpPoolErr::PoolErrClosed
        } else if al_eq(tg, sym("reset0")) {
            acr_http_pool::HttpPoolErr::PoolErrReset0
        } else if al_eq(tg, sym("reset")) {
            acr_http_pool::HttpPoolErr::PoolErrReset
        } else {
            acr_http_pool::HttpPoolErr::PoolErrProtocol(hc::httpreadex_why(r))
        }
    }

    /// Write wire[i..] to fd in slices of at most 16 KiB, the deadline checked before each slice: t iff all were sent.
    // local
    // !caps: !io
    fn write_slices_dl(fd: i64, wire: String, i: i64, dl: i64) -> bool {
        if (i >= wire.len()) {
            true
        } else {
            let left = ms_left(dl);
            let j = (if (al_wrap((i + 16384)) < wire.len()) { al_wrap((i + 16384)) } else { wire.len() });
            let nw = if (left <= 0) {
                None
            } else {
                net::acr_tcp_write_opt(
                    fd,
                    (&wire[i..j] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    left
                )
            };
            if ((!nw.is_none()) && (nw == al_wrap((j - i)))) {
                write_slices_dl(fd, wire, j, dl)
            } else {
                None
            }
        }
    }

    /// Outcome of a failed request write on src: 'reset0 (no response byte arrived) or 'timeout.
    // local
    // !caps: !io
    fn write_fail(src: hp::Dlsrc, dl: i64) -> hc::Httpreadex {
        hc::make_httpreadex(
            (if (ms_left(dl) <= 0) { sym("timeout") } else { sym("reset0") }),
            "write failed",
            None,
            "",
            src
        )
    }

    /// One request and response on src before dl.
    // local
    // !caps: !io
    fn exchange_ex(src: hp::Dlsrc, wire: String, method: String, dl: i64, mh: i64, mb: i64) -> hc::Httpreadex {
        let __xar_m = src;
        if false {
            if al_truthy(&(write_slices_dl(fd, wire, 0, dl))) {
                hc::read_http_response_ex(src, "", method, dl, mh, mb)
            } else {
                write_fail(src, dl)
            }
        } else if false {
            let c2 = tls::acr_tls_write_deadline(c, wire, dl);
            if c2.is_none() {
                write_fail(src, dl)
            } else {
                hc::tls_read_http_response_ex(c2, "", method, dl, mh, mb)
            }
        } else {
            None
        }
    }

    /// Close the connection of src (TLS close_notify best effort).
    // local
    // !caps: (!io !try)
    fn close_src(src: hp::Dlsrc) -> bool {
        let __xar_m = src;
        if false {
            net::acr_tcp_close(fd)
        } else if false {
            let _ = xa_try(
                (|| -> bool {
                    tls::acr_tls_close(c)
                })
            );
            true
        } else {
            None
        }
    }

    /// Return src to the idle set when keep, else close it, then release the checkout slot (with any TLS ticket).
    // local
    // !caps: (!io !actors !try)
    fn release_ex(coord: Pid<PoolCmd>, origin: String, src: hp::Dlsrc, keep: bool, connected: bool, resumed: bool, tkt: String, idle_ns: i64, me: Pid<PoolReply>, tok: i64) -> bool {
        let exp = al_wrap((net::acr_monotonic_ns() + idle_ns));
        let ic: Option<IdleConn> = if al_truthy(&(keep)) {
            {
                let __xar_m = src;
                if false {
                    acr_http_pool::IdleConn::IdleTcp(fd, exp)
                } else if false {
                    acr_http_pool::IdleConn::IdleTls(c, exp)
                } else {
                    None
                }
            }
        } else {
            None
        };
        if ic.is_none() {
            close_src(src);
        }
        send_release_h1(coord, origin, ic, connected, resumed, None, tkt, me, tok)
    }

    /// Typed result of a finished exchange, releasing its connection (pooled only when ok, keep-alive and reusable); a
    /// no-reuse exchange stores no TLS session ticket, so no-reuse callers never share resumption state.
    // local
    // !caps: (!io !actors !try)
    fn finish_ex(coord: Pid<PoolCmd>, origin: String, r: hc::Httpreadex, reuse: bool, connected: bool, resumed: bool, tkt0: String, idle_ns: i64, me: Pid<PoolReply>, tok: i64) -> res::Result<HttpPoolRespEx, HttpPoolErr> {
        let src = hc::httpreadex_src(r);
        let rp = hc::httpreadex_resp(r);
        let tkt = if (!al_truthy(&(reuse))) {
            ""
        } else {
            {
                let __xar_m = src;
                if false {
                    let t1 = tls::acr_tls_take_ticket(c);
                    if (t1.len() > 0) {
                        t1
                    } else {
                        tkt0
                    }
                } else {
                    tkt0
                }
            }
        };
        release_ex(coord, origin, src, if al_truthy(&(reuse)) {
            (if (!rp.is_none()) { hc::httprespex_keep_alive(rp) } else { None })
        } else {
            None
        }, connected, resumed, tkt, idle_ns, me, tok);
        if rp.is_none() {
            res::err(read_err(r))
        } else {
            res::ok(
                make_httppoolrespex(
                    hc::httprespex_status(rp),
                    hc::httprespex_header_list(rp),
                    hc::httprespex_head_bytes(rp),
                    hc::httprespex_body(rp)
                )
            )
        }
    }

    /// Fresh connection and exchange: http dials under the deadline (nil is PoolErrConnect); https gives the TLS
    /// connector min(remaining, 15 s) as 'timeout-ms, and every nil it returns is PoolErrTlsOrConnect. A no-reuse
    /// request never offers a cached PSK ticket.
    // local
    // !caps: (!io !fs-ro !actors !try)
    fn fresh_ex(coord: Pid<PoolCmd>, origin: String, https_p: bool, ip: String, port: i64, topts: HashMap<Symbol, String>, tkt: String, wire: String, method: String, o: HttpPoolReqOpts, mb: i64, idle_ns: i64, me: Pid<PoolReply>, tok: i64) -> res::Result<HttpPoolRespEx, HttpPoolErr> {
        let dl = httppoolreqopts_deadline_ns(o);
        let expired = (ms_left(dl) <= 0);
        let mh = httppoolreqopts_max_header_bytes(o);
        let top = if al_truthy(&(https_p)) {
            build_tls_opts(topts, None, (if al_truthy(&(httppoolreqopts_no_reuse(o))) { "" } else { tkt }), "http/1.1")
        } else {
            None
        };
        let tls_dl = al_wrap((net::acr_monotonic_ns() + 15000000000));
        let dial_dl = (if (al_truthy(&(https_p)) && (tls_dl < dl)) { tls_dl } else { dl });
        let src = open_h1(coord, origin, me, tok, ip, port, top, dial_dl);
        if src.is_none() {
            send_release_h1(coord, origin, None, None, None, None, "", me, tok);
            res::err((if al_truthy(&(expired)) { acr_http_pool::HttpPoolErr::PoolErrTimeout } else { (if al_truthy(&(https_p)) { acr_http_pool::HttpPoolErr::PoolErrTlsOrConnect } else { (if (ms_left(dl) <= 0) { acr_http_pool::HttpPoolErr::PoolErrTimeout } else { acr_http_pool::HttpPoolErr::PoolErrConnect }) }) }))
        } else {
            finish_ex(coord, origin, exchange_ex(src, wire, method, dl, mh, mb), (!al_truthy(&(httppoolreqopts_no_reuse(o)))), true, {
                let __xar_m = src;
                if false {
                    tls::acr_tls_resumed(c)
                } else {
                    None
                }
            }, "", idle_ns, me, tok)
        }
    }

    /// Exchange on a pooled connection; a 0-byte stale keep-alive EOF or reset of an idempotent request is retried once
    /// on a fresh connection under the same deadline and checkout slot.
    // local
    // !caps: (!io !fs-ro !actors !try)
    fn reused_ex(coord: Pid<PoolCmd>, origin: String, https_p: bool, ip: String, port: i64, topts: HashMap<Symbol, String>, tkt: String, src: hp::Dlsrc, wire: String, method: String, o: HttpPoolReqOpts, mb: i64, idle_ns: i64, me: Pid<PoolReply>, tok: i64) -> res::Result<HttpPoolRespEx, HttpPoolErr> {
        let dl = httppoolreqopts_deadline_ns(o);
        let r = exchange_ex(src, wire, method, dl, httppoolreqopts_max_header_bytes(o), mb);
        let tg = hc::httpreadex_tag(r);
        if ((al_eq(tg, sym("closed")) || al_eq(tg, sym("reset0"))) &&
            al_truthy(&(idempotent_method_p(method))) &&
            (ms_left(dl) > 0)) {
            close_src(hc::httpreadex_src(r));
            fresh_ex(coord, origin, https_p, ip, port, topts, tkt, wire, method, o, mb, idle_ns, me, tok)
        } else {
            finish_ex(coord, origin, r, true, None, None, tkt, idle_ns, me, tok)
        }
    }

    /// Checkout under the absolute deadline (a timed-out wait is withdrawn by token and a late grant fenced) and dispatch.
    /// A closed pool (token allocator or coordinator gone) answers PoolErrClosed at once, before the deadline check.
    // local
    // !caps: (!io !fs-ro !actors !try)
    fn pinned_ex_run(pool: HttpPool, origin: String, https_p: bool, ip: String, port: i64, topts: HashMap<Symbol, String>, wire: String, method: String, o: HttpPoolReqOpts, mb: i64) -> res::Result<HttpPoolRespEx, HttpPoolErr> {
        let coord = httppool_coord(pool);
        let idle_ns = al_wrap((httppoolopts_max_idle_ms(httppool_opts(pool)) * 1000000));
        let live = if al_truthy(&(__acr_rt_pid_alive(httppool_tok_gen(pool)))) {
            __acr_rt_pid_alive(coord)
        } else {
            None
        };
        let tok = (if al_truthy(&(live)) { next_tok(pool) } else { -1 });
        let w_ms = ms_left(httppoolreqopts_deadline_ns(o));
        let me: Pid<PoolReply> = self_();
        if ((tok < 0) ||
            (w_ms <= 0) ||
            (!(al_truthy(&(safe_send(coord, acr_http_pool::PoolCmd::PoolCheckout(origin, None, me, tok))))))) {
            res::err(
                if ((tok < 0) || (w_ms > 0)) {
                    acr_http_pool::HttpPoolErr::PoolErrClosed
                } else {
                    acr_http_pool::HttpPoolErr::PoolErrTimeout
                }
            )
        } else {
            match {
        let __xar_msg = recv_timeout(w_ms); // recv-match
        match __xar_msg {
            None => {
                safe_send(coord, acr_http_pool::PoolCmd::PoolWaitCancel(origin, None, me, tok));
                drain_cancel_h1(coord, origin, idle_ns, me, tok);
                acr_http_pool::PoolReply::CheckoutDenied(tok, "checkout timeout")
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_http_pool::PoolReply::CheckoutTcp(t0, fd) if (t0 == tok) => {
                        acr_http_pool::PoolReply::CheckoutTcp(t0, fd)
                    }
                    acr_http_pool::PoolReply::CheckoutTls(t0, c, tkt) if (t0 == tok) => {
                        acr_http_pool::PoolReply::CheckoutTls(t0, c, tkt)
                    }
                    acr_http_pool::PoolReply::CheckoutFresh(t0, tkt) if (t0 == tok) => {
                        acr_http_pool::PoolReply::CheckoutFresh(t0, tkt)
                    }
                    acr_http_pool::PoolReply::CheckoutDenied(t0, r) if (t0 == tok) => {
                        acr_http_pool::PoolReply::CheckoutDenied(t0, r)
                    }
                    _ => None
                }
            }
        }
    } {
                acr_http_pool::PoolReply::CheckoutFresh(_, tkt) => {
                    fresh_ex(coord, origin, https_p, ip, port, topts, tkt, wire, method, o, mb, idle_ns, me, tok)
                }
                acr_http_pool::PoolReply::CheckoutTcp(_, fd) => {
                    reused_ex(coord, origin, https_p, ip, port, topts, "", hp::dlfd(fd), wire, method, o, mb, idle_ns, me, tok)
                }
                acr_http_pool::PoolReply::CheckoutTls(_, c, tkt) => {
                    reused_ex(coord, origin, https_p, ip, port, topts, tkt, hp::dltls(c), wire, method, o, mb, idle_ns, me, tok)
                }
                acr_http_pool::PoolReply::CheckoutDenied(_, r) => {
                    res::err((if (r == "checkout timeout") { acr_http_pool::HttpPoolErr::PoolErrTimeout } else { (if (r == "origin capacity") { acr_http_pool::HttpPoolErr::PoolErrBusy } else { acr_http_pool::HttpPoolErr::PoolErrClosed }) }))
                }
                _ => {
                    res::err(acr_http_pool::HttpPoolErr::PoolErrClosed)
                }
            }
        }
    }

    /// http-pool-request-pinned with one absolute deadline, a wire head cap and typed errors (HTTP/1.1 schemes "http" and
    /// "https"): every dial, checkout, read, plaintext write slice and TLS write batch stops at o's deadline-ns (only the
    /// TLS handshake connector is bounded by min(remaining, 15 s)), 101 is refused, and the raw header list is returned.
    /// With no-reuse the connection is fresh and closed after the response. Validation happens before any I/O.
    // !caps: (!io !fs-ro !actors !try)
    pub fn http_pool_request_pinned_ex(pool: HttpPool, scheme: String, d: HttpPoolDial, port: i64, method: String, path: String, headers: HashMap<String, String>, body: String, o: HttpPoolReqOpts) -> res::Result<HttpPoolRespEx, HttpPoolErr> {
        let code = http_pool_dial_error(pool, scheme, d, port);
        let req_path = (if (path.len() > 0) { path } else { "/" });
        let mh = httppoolreqopts_max_header_bytes(o);
        let mb0 = httppoolreqopts_max_response_bytes(o);
        let cap0 = httppooldial_max_response_bytes(d);
        let mb = {
            let a = (if (mb0 > 0) { mb0 } else { 16777216 });
            if ((cap0 > 0) && (cap0 < a)) {
                cap0
            } else {
                a
            }
        };
        if ((code == "ERR_POOL_SNI") ||
            (code == "ERR_POOL_TLS_INSECURE") ||
            (code == "ERR_POOL_TLS_TRUST")) {
            res::err(acr_http_pool::HttpPoolErr::PoolErrTrust)
        } else if (!(code == "")) {
            res::err(acr_http_pool::HttpPoolErr::PoolErrInvalid(code))
        } else if (!((scheme == "http") || (scheme == "https"))) {
            res::err(acr_http_pool::HttpPoolErr::PoolErrInvalid("ERR_POOL_SCHEME"))
        } else if (!(al_truthy(&(hp::http_token_range_p(method, 0, method.len()))) &&
            (!(method == "CONNECT")) &&
            al_truthy(&(hp::wire_atom_p(req_path))) &&
            al_truthy(&(pool_h1_headers_safe_p(headers, map_keys(headers)))))) {
            res::err(acr_http_pool::HttpPoolErr::PoolErrInvalid("ERR_POOL_REQUEST"))
        } else if ((mh < 64) || (mh > 1048576) || (mb0 < 0) || (mb0 > 1073741824) || (mb > 1073741824)) {
            res::err(acr_http_pool::HttpPoolErr::PoolErrInvalid("ERR_POOL_LIMIT"))
        } else if (ms_left(httppoolreqopts_deadline_ns(o)) <= 0) {
            res::err(acr_http_pool::HttpPoolErr::PoolErrTimeout)
        } else {
            let auth = httppooldial_authority(d);
            let ip = httppooldial_dial_ip(d);
            let to = map_del(build_tls_opts(httppoolopts_tls_opts(httppool_opts(pool)), httppooldial_tls_opts(d), "", ""), sym("session-ticket"));
            let topts = map_put(to, sym("sni"), head(hc::http_authority_split(auth)));
            let nr = httppoolreqopts_no_reuse(o);
            let origin = concat(dial_origin_key(scheme, ip, port, auth, httppooldial_partition_key(d), topts, mb), (if al_truthy(&(nr)) { "#no-reuse" } else { "#ex" }));
            let wire = hc::format_http_request_wire(
                ip,
                port,
                method,
                req_path,
                map_put(strip_host_headers(headers, map_keys(headers), HashMap::new()), "Host", auth),
                body,
                (!al_truthy(&(nr)))
            );
            pinned_ex_run(pool, origin, (scheme == "https"), ip, port, topts, wire, method, o, mb)
        }
    }

}

