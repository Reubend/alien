// [Alien pure view (rust) | 29 fns, 7 structs | 16 effectful]
// effects: spawn=2
// Alien `int` is an exact integer; this Rust view spells it i128 (AlienInt): int arithmetic is checked and
// panics past the i128 range, and an integer literal outside it is a compile error.
pub type AlienInt = i128;
pub fn al_int_add(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_add(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
pub fn al_int_sub(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_sub(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
pub fn al_int_mul(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_mul(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
// Alien `num` is any number: an exact integer or an f64; mixing the two in arithmetic or a comparison panics,
// as Alien raises a type error.
#[derive(Debug, Clone, Copy, PartialEq)]
pub enum AlienNum {
    Int(AlienInt),
    F64(f64),
}
impl From<i32> for AlienNum {
    fn from(x: i32) -> Self {
        AlienNum::Int(x as AlienInt)
    }
}
impl From<i64> for AlienNum {
    fn from(x: i64) -> Self {
        AlienNum::Int(x as AlienInt)
    }
}
impl From<i128> for AlienNum {
    fn from(x: i128) -> Self {
        AlienNum::Int(x)
    }
}
impl From<f64> for AlienNum {
    fn from(x: f64) -> Self {
        AlienNum::F64(x)
    }
}
impl PartialOrd for AlienNum {
    fn partial_cmp(&self, o: &Self) -> Option<std::cmp::Ordering> {
        match (self, o) {
            (AlienNum::Int(a), AlienNum::Int(b)) => a.partial_cmp(b),
            (AlienNum::F64(a), AlienNum::F64(b)) => a.partial_cmp(b),
            _ => panic!("Alien num comparison: cannot mix int and f64"),
        }
    }
}
impl std::fmt::Display for AlienNum {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            AlienNum::Int(v) => write!(f, "{}", v),
            AlienNum::F64(v) => write!(f, "{:?}", v),
        }
    }
}
pub fn al_num_from<T: Into<AlienNum>>(x: T) -> AlienNum {
    x.into()
}
pub fn al_num_arith(a: AlienNum, b: AlienNum, op: char) -> AlienNum {
    match (a, b) {
        (AlienNum::Int(x), AlienNum::Int(y)) => AlienNum::Int(match op { '+' => al_int_add(x, y), '-' => al_int_sub(x, y), _ => al_int_mul(x, y) }),
        (AlienNum::F64(x), AlienNum::F64(y)) => AlienNum::F64(match op { '+' => x + y, '-' => x - y, _ => x * y }),
        _ => panic!("Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)"),
    }
}
pub fn al_num_add(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '+')
}
impl std::ops::Add for AlienNum {
    type Output = AlienNum;
    fn add(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '+')
    }
}
pub fn al_num_sub(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '-')
}
impl std::ops::Sub for AlienNum {
    type Output = AlienNum;
    fn sub(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '-')
    }
}
pub fn al_num_mul(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '*')
}
impl std::ops::Mul for AlienNum {
    type Output = AlienNum;
    fn mul(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '*')
    }
}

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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_grpc_health {
    // export: grpc-health-unknown, grpc-health-serving, grpc-health-not-serving, grpc-health-service-unknown, grpc-health-status-name, grpc-health-encode-req, grpc-health-decode-req, grpc-health-encode-resp, grpc-health-decode-resp, grpchealth, grpchealthcheckres, make-grpchealthcheckres, grpchealthcheckres-grpc-status, grpchealthcheckres-serving-status, grpchealthcheckres-message, grpc-health-new, grpc-health-set, grpc-health-del, grpc-health-get, grpc-health-stop, grpc-health-mount, grpc-health-check

    use acr_proto as pb;

    use common_util as _cu;

    use acr_grpc as grpc;

    use result::*;

    /// HealthCheckResponse.ServingStatus UNKNOWN (0).
    pub fn grpc_health_unknown() -> i64 {
        0
    }

    /// HealthCheckResponse.ServingStatus SERVING (1).
    pub fn grpc_health_serving() -> i64 {
        1
    }

    /// HealthCheckResponse.ServingStatus NOT_SERVING (2).
    pub fn grpc_health_not_serving() -> i64 {
        2
    }

    /// HealthCheckResponse.ServingStatus SERVICE_UNKNOWN (3).
    pub fn grpc_health_service_unknown() -> i64 {
        3
    }

    /// Canonical enum name of a ServingStatus code.
    pub fn grpc_health_status_name(status: i64) -> String {
        if (status == 0) {
            "UNKNOWN"
        } else if (status == 1) {
            "SERVING"
        } else if (status == 2) {
            "NOT_SERVING"
        } else if (status == 3) {
            "SERVICE_UNKNOWN"
        } else {
            concat("STATUS_", status.to_string())
        }
    }

    /// Validate RFC 3629 UTF-8 encoding of string s over [i, n), rejecting overlongs and surrogates.
    // local
    fn utf8_valid_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else {
            let b0 = al_at(s, i);
            if (b0 <= 127) {
                utf8_valid_loop(s, al_wrap((i + 1)), n)
            } else if ((b0 >= 194) && (b0 <= 223)) {
                if (al_wrap((i + 2)) <= n) {
                    if al_truthy(&(_cu::utf8_cont_p(al_at(s, al_wrap((i + 1)))))) {
                        utf8_valid_loop(s, al_wrap((i + 2)), n)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else if ((b0 >= 224) && (b0 <= 239)) {
                if (al_wrap((i + 3)) <= n) {
                    {
                        let b1 = al_at(s, al_wrap((i + 1)));
                        let b2 = al_at(s, al_wrap((i + 2)));
                        if al_truthy(&(_cu::utf8_cont_p(b2))) {
                            if al_truthy(&((if (b0 == 224) { ((b1 >= 160) && (b1 <= 191)) } else { (if (b0 == 237) { ((b1 >= 128) && (b1 <= 159)) } else { _cu::utf8_cont_p(b1) }) }))) {
                                utf8_valid_loop(s, al_wrap((i + 3)), n)
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    }
                } else {
                    None
                }
            } else if ((b0 >= 240) && (b0 <= 244)) {
                if (al_wrap((i + 4)) <= n) {
                    {
                        let b1 = al_at(s, al_wrap((i + 1)));
                        let b2 = al_at(s, al_wrap((i + 2)));
                        let b3 = al_at(s, al_wrap((i + 3)));
                        if al_truthy(&(_cu::utf8_cont_p(b2))) {
                            if al_truthy(&(_cu::utf8_cont_p(b3))) {
                                if al_truthy(&((if (b0 == 240) { ((b1 >= 144) && (b1 <= 191)) } else { (if (b0 == 244) { ((b1 >= 128) && (b1 <= 143)) } else { _cu::utf8_cont_p(b1) }) }))) {
                                    utf8_valid_loop(s, al_wrap((i + 4)), n)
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
                } else {
                    None
                }
            } else {
                None
            }
        }
    }

    /// Find the LAST occurrence of field number num in fields (proto3 scalar last-wins semantics).
    // local
    fn find_last_field(fields: Vec<pb::Protofield>, num: i64, best: Option<pb::Protofield>) -> Option<pb::Protofield> {
        if fields.is_none() {
            best
        } else {
            let f = head(fields);
            find_last_field(tail(fields), num, (if (pb::protofield_num(f) == num) { f } else { best }))
        }
    }

    /// Step backward from cut while pointing at a UTF-8 continuation byte so truncation stays valid UTF-8.
    // local
    fn utf8_trunc_pos(s: String, cut: i64) -> i64 {
        if ((cut <= 0) || (!(al_truthy(&(_cu::utf8_cont_p(al_at(s, cut))))))) {
            cut
        } else {
            utf8_trunc_pos(s, al_wrap((cut - 1)))
        }
    }

    /// Bound a service name echoed into grpc-message trailers to at most 128 valid UTF-8 bytes.
    // local
    fn safe_echo_service(svc: String) -> String {
        if (svc.len() <= 128) {
            svc
        } else {
            concat((&svc[0..utf8_trunc_pos(svc, 125)] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "...")
        }
    }

    /// Encode HealthCheckRequest { string service = 1; } (proto3 omits default empty string).
    pub fn grpc_health_encode_req(service: String) -> String {
        if (service.len() == 0) {
            ""
        } else {
            let __xar_m = pb::proto_field_string(1, service);
            if false {
                w
            } else if false {
                panic!("{}", concat("grpc-health-encode-req: ", e));
            } else {
                None
            }
        }
    }

    /// Decode HealthCheckRequest { string service = 1; } with proto3 last-wins and UTF-8 validation.
    pub fn grpc_health_decode_req(wire: String) -> Result<String, String> {
        if (wire.len() == 0) {
            ok("")
        } else {
            let __xar_m = pb::proto_decode_message(wire);
            if false {
                err(concat("invalid HealthCheckRequest: ", e))
            } else if false {
                let f = find_last_field(fields, 1, None);
                if f.is_none() {
                    ok("")
                } else {
                    let __xar_m_2 = pb::protofield_val(f);
                    if false {
                        if al_truthy(&(utf8_valid_loop(s, 0, s.len()))) {
                            ok(s)
                        } else {
                            err("HealthCheckRequest.service is not valid UTF-8")
                        }
                    } else {
                        err("HealthCheckRequest.service must be length-delimited string")
                    }
                }
            } else {
                None
            }
        }
    }

    /// Encode HealthCheckResponse { ServingStatus status = 1; } (proto3 omits default 0 = UNKNOWN).
    pub fn grpc_health_encode_resp(status: i64) -> String {
        if (status == 0) {
            ""
        } else {
            let __xar_m = pb::proto_field_varint(1, status);
            if false {
                w
            } else if false {
                panic!("{}", concat("grpc-health-encode-resp: ", e));
            } else {
                None
            }
        }
    }

    /// Decode HealthCheckResponse { ServingStatus status = 1; } with proto3 last-wins semantics.
    pub fn grpc_health_decode_resp(wire: String) -> Result<i64, String> {
        if (wire.len() == 0) {
            ok(0)
        } else {
            let __xar_m = pb::proto_decode_message(wire);
            if false {
                err(concat("invalid HealthCheckResponse: ", e))
            } else if false {
                let f = find_last_field(fields, 1, None);
                if f.is_none() {
                    ok(0)
                } else {
                    let __xar_m_2 = pb::protofield_val(f);
                    if false {
                        pb::proto_u64_to_i64(u)
                    } else {
                        err("HealthCheckResponse.status must be varint")
                    }
                }
            } else {
                None
            }
        }
    }

    /// Monotonic token generator messages for correlating health registry replies.
    #[derive(Debug, Clone, PartialEq)]
    pub enum HTokReply {
        HTokVal(i64),
    }

    #[derive(Debug, Clone, PartialEq)]
    pub enum HTokCmd {
        HTokNext(Pid<HTokReply>),
        HTokStop,
    }

    /// Replies returned by the health registry actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum HealthReply {
        HealthVal(i64, bool, i64),
        HealthAck(i64, bool),
    }

    /// Internal tri-state lookup outcome distinguishing not-found from registry timeout/unavailable.
    #[derive(Debug, Clone, PartialEq)]
    pub enum HealthLookupRes {
        HealthFound(i64),
        HealthNotFound,
        HealthUnavailable,
    }

    /// Commands accepted by the health registry actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum HealthCmd {
        HealthSet(i64, String, i64, Pid<HealthReply>),
        HealthDel(i64, String, Pid<HealthReply>),
        HealthLookup(i64, String, Pid<HealthReply>),
        HealthStop(i64, Pid<HealthReply>),
    }

    /// Handle to a running concurrency-safe gRPC health registry actor.
    pub struct GrpcHealth {
        pub pid: Pid<HealthCmd>,
        pub tok_gen: Pid<HTokCmd>,
    }

    pub fn make_grpchealth(pid: Pid<HealthCmd>, tok_gen: Pid<HTokCmd>) -> GrpcHealth {
        GrpcHealth { pid, tok_gen }
    }

    /// Client result of a grpc.health.v1.Health/Check call.
    pub struct GrpcHealthCheckRes {
        pub grpc_status: i64,
        pub serving_status: i64,
        pub message: String,
    }

    pub fn make_grpchealthcheckres(grpc_status: i64, serving_status: i64, message: String) -> GrpcHealthCheckRes {
        GrpcHealthCheckRes { grpc_status, serving_status, message }
    }

    /// Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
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

    /// Monotonic token counter loop; exits when the registry actor stops or HTokStop arrives.
    // local
    // !caps: !actors
    fn htok_loop(seq: i64, hp: Pid<HealthCmd>) -> Symbol {
        let __xar_msg = recv(); // recv-match
        if matches!(__xar_msg, acr_grpc_health::HTokCmd::HTokNext(..)) {
            let reply_to = __xar_msg.reply_to;
            send(reply_to, acr_grpc_health::HTokReply::HTokVal(seq));
            htok_loop(al_wrap((seq + 1)), hp)
        } else if matches!(__xar_msg, acr_grpc_health::HTokCmd::HTokStop) {
            sym("stopped")
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|p| (p == hp))(head(tail(__xar_msg)))) {
            let p = head(tail(__xar_msg));
            sym("stopped")
        } else {
            None
        }
    }

    /// Wait up to rem-ms for an HTokVal reply, checking tok-gen liveness on short slices so a stopped registry never stalls.
    // local
    // !caps: !actors
    fn await_htok(tg: Pid<HTokCmd>, slice: i64, rem: i64) -> i64 {
        let w = (if (rem < slice) { rem } else { slice });
        let got = {
            let __xar_msg = recv_timeout(w); // recv-match
            match __xar_msg {
                None => {
                    -1
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_grpc_health::HTokReply::HTokVal(t0) => {
                            t0
                        }
                    }
                }
            }
        };
        if (got >= 0) {
            got
        } else if (al_wrap((rem - w)) <= 0) {
            -1
        } else if al_truthy(&(__acr_rt_pid_alive(tg))) {
            await_htok(tg, (if (slice < 250) { al_wrap((slice * 2)) } else { 500 }), al_wrap((rem - w)))
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    -1
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_grpc_health::HTokReply::HTokVal(t0) => {
                            t0
                        }
                    }
                }
            }
        }
    }

    /// Allocate the next monotonic correlation token for health registry h, or -1 immediately if stopped.
    // local
    // !caps: !actors
    fn next_health_tok(h: GrpcHealth) -> i64 {
        let tg = grpchealth_tok_gen(h);
        if (!al_truthy(&(__acr_rt_pid_alive(tg)))) {
            -1
        } else {
            let me: Pid<HTokReply> = self_();
            send(tg, acr_grpc_health::HTokCmd::HTokNext(me));
            await_htok(tg, 25, 2000)
        }
    }

    /// Wait up to rem-ms for HealthAck(tok), fast-failing if hp dies mid-request (zero leaked monitors).
    // local
    // !caps: !actors
    fn await_health_ack(hp: Pid<HealthCmd>, tok: i64, slice: i64, rem: i64) -> bool {
        let w = (if (rem < slice) { rem } else { slice });
        let got = {
            let __xar_msg = recv_timeout(w); // recv-match
            match __xar_msg {
                None => {
                    cons(None, None)
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_grpc_health::HealthReply::HealthAck(t0, ok) if (t0 == tok) => {
                            cons(true, ok)
                        }
                        _ => None
                    }
                }
            }
        };
        if al_truthy(&(head(got))) {
            tail(got)
        } else if (al_wrap((rem - w)) <= 0) {
            None
        } else if al_truthy(&(__acr_rt_pid_alive(hp))) {
            await_health_ack(hp, tok, (if (slice < 250) { al_wrap((slice * 2)) } else { 500 }), al_wrap((rem - w)))
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_grpc_health::HealthReply::HealthAck(t0, ok) if (t0 == tok) => {
                            ok
                        }
                        _ => None
                    }
                }
            }
        }
    }

    /// Wait up to rem-ms for HealthVal(tok), fast-failing if hp dies mid-request (zero leaked monitors).
    // local
    // !caps: !actors
    fn await_health_val(hp: Pid<HealthCmd>, tok: i64, slice: i64, rem: i64) -> HealthLookupRes {
        let w = (if (rem < slice) { rem } else { slice });
        let got = {
            let __xar_msg = recv_timeout(w); // recv-match
            match __xar_msg {
                None => {
                    cons(None, acr_grpc_health::HealthLookupRes::HealthUnavailable)
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_grpc_health::HealthReply::HealthVal(t0, found, st) if (t0 == tok) => {
                            cons(
                                true,
                                if al_truthy(&(found)) {
                                    acr_grpc_health::HealthLookupRes::HealthFound(st)
                                } else {
                                    acr_grpc_health::HealthLookupRes::HealthNotFound
                                }
                            )
                        }
                        _ => None
                    }
                }
            }
        };
        if al_truthy(&(head(got))) {
            tail(got)
        } else if (al_wrap((rem - w)) <= 0) {
            acr_grpc_health::HealthLookupRes::HealthUnavailable
        } else if al_truthy(&(__acr_rt_pid_alive(hp))) {
            await_health_val(hp, tok, (if (slice < 250) { al_wrap((slice * 2)) } else { 500 }), al_wrap((rem - w)))
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    acr_grpc_health::HealthLookupRes::HealthUnavailable
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_grpc_health::HealthReply::HealthVal(t0, found, st) if (t0 == tok) => {
                            if al_truthy(&(found)) {
                                acr_grpc_health::HealthLookupRes::HealthFound(st)
                            } else {
                                acr_grpc_health::HealthLookupRes::HealthNotFound
                            }
                        }
                        _ => None
                    }
                }
            }
        }
    }

    /// Registry actor loop owning the service -> ServingStatus map.
    // local
    // !caps: !actors
    fn health_actor_loop(tab: HashMap<String, i64>) -> Symbol {
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            acr_grpc_health::HealthCmd::HealthSet(tok, svc, st, reply_to) => {
                send(reply_to, acr_grpc_health::HealthReply::HealthAck(tok, true));
                health_actor_loop(map_put(tab, svc, st))
            }
            acr_grpc_health::HealthCmd::HealthDel(tok, svc, reply_to) => {
                send(reply_to, acr_grpc_health::HealthReply::HealthAck(tok, true));
                health_actor_loop(map_del(tab, svc))
            }
            acr_grpc_health::HealthCmd::HealthLookup(tok, svc, reply_to) => {
                if tab.contains_key(svc) {
                    send(reply_to, acr_grpc_health::HealthReply::HealthVal(tok, true, tab.get(svc)));
                } else {
                    send(reply_to, acr_grpc_health::HealthReply::HealthVal(tok, None, 3));
                }
                health_actor_loop(tab)
            }
            acr_grpc_health::HealthCmd::HealthStop(tok, reply_to) => {
                send(reply_to, acr_grpc_health::HealthReply::HealthAck(tok, true));
                sym("stopped")
            }
        }
    }

    /// Create a new actor-backed health registry with overall server health ("") set to SERVING.
    // !caps: !actors
    pub fn grpc_health_new() -> GrpcHealth {
        let p = spawn(health_actor_loop, vec![map_put(HashMap::new(), "", 1)]);
        let tg = spawn(
            (|| {
                monitor(p);
                htok_loop(1, p)
            }),
            None
        );
        make_grpchealth(p, tg)
    }

    /// Set the serving status for service ("" for overall server health); returns t on acknowledgement.
    // !caps: !actors
    pub fn grpc_health_set(h: GrpcHealth, service: String, status: i64) -> bool {
        let hp = grpchealth_pid(h);
        if (!al_truthy(&(__acr_rt_pid_alive(hp)))) {
            None
        } else {
            let me: Pid<HealthReply> = self_();
            let tok = next_health_tok(h);
            if (tok < 0) {
                None
            } else {
                send(hp, acr_grpc_health::HealthCmd::HealthSet(tok, service, status, me));
                await_health_ack(hp, tok, 25, 5000)
            }
        }
    }

    /// Remove service from the health registry (subsequent checks report unknown service).
    // !caps: !actors
    pub fn grpc_health_del(h: GrpcHealth, service: String) -> bool {
        let hp = grpchealth_pid(h);
        if (!al_truthy(&(__acr_rt_pid_alive(hp)))) {
            None
        } else {
            let me: Pid<HealthReply> = self_();
            let tok = next_health_tok(h);
            if (tok < 0) {
                None
            } else {
                send(hp, acr_grpc_health::HealthCmd::HealthDel(tok, service, me));
                await_health_ack(hp, tok, 25, 5000)
            }
        }
    }

    /// Look up service status with correlation token, distinguishing absent from timeout/unavailable.
    // local
    // !caps: !actors
    fn health_lookup(h: GrpcHealth, service: String) -> HealthLookupRes {
        let hp = grpchealth_pid(h);
        if (!al_truthy(&(__acr_rt_pid_alive(hp)))) {
            acr_grpc_health::HealthLookupRes::HealthUnavailable
        } else {
            let me: Pid<HealthReply> = self_();
            let tok = next_health_tok(h);
            if (tok < 0) {
                acr_grpc_health::HealthLookupRes::HealthUnavailable
            } else {
                send(hp, acr_grpc_health::HealthCmd::HealthLookup(tok, service, me));
                await_health_val(hp, tok, 25, 5000)
            }
        }
    }

    /// Query the current ServingStatus for service (returns SERVICE_UNKNOWN if absent, UNKNOWN if unavailable).
    // !caps: !actors
    pub fn grpc_health_get(h: GrpcHealth, service: String) -> i64 {
        match health_lookup(h, service) {
            acr_grpc_health::HealthLookupRes::HealthFound(st) => {
                st
            }
            acr_grpc_health::HealthLookupRes::HealthNotFound => {
                3
            }
            acr_grpc_health::HealthLookupRes::HealthUnavailable => {
                0
            }
        }
    }

    /// Stop the token generator actor synchronously if still alive, consuming its DOWN notice.
    // local
    // !caps: !actors
    fn stop_htok(tg: Pid<HTokCmd>) -> bool {
        if (!al_truthy(&(__acr_rt_pid_alive(tg)))) {
            true
        } else {
            monitor(tg);
            send(tg, acr_grpc_health::HTokCmd::HTokStop);
            let __xar_msg = recv_timeout(2000); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| (p == tg))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        true
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// Stop the health registry actor cleanly and idempotently, consuming all DOWN notices with zero stale mail.
    // !caps: !actors
    pub fn grpc_health_stop(h: GrpcHealth) -> bool {
        let me: Pid<HealthReply> = self_();
        let hp = grpchealth_pid(h);
        let tg = grpchealth_tok_gen(h);
        if (!al_truthy(&(__acr_rt_pid_alive(hp)))) {
            stop_htok(tg);
            true
        } else {
            let tok0 = next_health_tok(h);
            let tok = (if (tok0 < 0) { 0 } else { tok0 });
            monitor(hp);
            send(hp, acr_grpc_health::HealthCmd::HealthStop(tok, me));
            let ok = {
                let __xar_msg = recv_timeout(5000); // recv-match
                match __xar_msg {
                    None => {
                        None
                    }
                    Some(__xar_m) => {
                        if (matches!(__xar_m, acr_grpc_health::HealthReply::HealthAck(..)) &&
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
                                            (|p| (p == hp))(head(tail(__xar_m_2)))) {
                                            let p = head(tail(__xar_m_2));
                                            true;
                                        }
                                    }
                                }
                            }
                            ok0
                        } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                            (|p| (p == hp))(head(tail(__xar_m)))) {
                            let p = head(tail(__xar_m));
                            true
                        } else {
                            None
                        }
                    }
                }
            };
            stop_htok(tg);
            ok
        }
    }

    /// Mount /grpc.health.v1.Health/Check onto routes backed by health registry h.
    // !caps: (!actors !e)
    pub fn grpc_health_mount(routes: grpc::Grpcroutesof, h: GrpcHealth) -> grpc::Grpcroutesof {
        let result = grpc::grpc_route_unary(
            routes,
            "grpc.health.v1.Health",
            "Check",
            (|req: String, _md: HashMap<String, String>| -> grpc::Grpcreply {
                let __xar_m = grpc_health_decode_req(req);
                if false {
                    grpc::grpc_error(grpc::grpc_invalid_argument(), e)
                } else if false {
                    match health_lookup(h, svc) {
                        acr_grpc_health::HealthLookupRes::HealthFound(st) => {
                            grpc::grpc_ok(grpc_health_encode_resp(st))
                        }
                        acr_grpc_health::HealthLookupRes::HealthNotFound => {
                            grpc::grpc_error(grpc::grpc_not_found(), concat("unknown service: ", safe_echo_service(svc)))
                        }
                        acr_grpc_health::HealthLookupRes::HealthUnavailable => {
                            grpc::grpc_error(grpc::grpc_unavailable(), "health registry unavailable")
                        }
                    }
                } else {
                    None
                }
            })
        );
        debug_assert!(al_truthy(&(_bangactors(_bange))));
        result
    }

    /// Call /grpc.health.v1.Health/Check for service on client c with timeout-ms.
    /// Maps GRPC-NOT-FOUND cleanly to GRPC-HEALTH-SERVICE-UNKNOWN in serving-status.
    // !caps: (!io !actors)
    pub fn grpc_health_check(c: grpc::Grpcclient, service: String, timeout_ms: i64) -> GrpcHealthCheckRes {
        let resp = grpc::grpc_call(
            c,
            "grpc.health.v1.Health",
            "Check",
            grpc_health_encode_req(service),
            HashMap::new(),
            timeout_ms
        );
        let gst = grpc::grpcresponse_status(resp);
        let gmsg = grpc::grpcresponse_message(resp);
        if (gst == grpc::grpc_not_found()) {
            make_grpchealthcheckres(gst, 3, gmsg)
        } else if (!(gst == 0)) {
            make_grpchealthcheckres(gst, 0, gmsg)
        } else {
            let __xar_m = grpc_health_decode_resp(grpc::grpcresponse_payload(resp));
            if false {
                make_grpchealthcheckres(0, st, "")
            } else if false {
                make_grpchealthcheckres(grpc::grpc_internal(), 0, e)
            } else {
                None
            }
        }
    }

}

