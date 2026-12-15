// [Alien pure view (rust) | 108 fns, 14 structs | 50 effectful]
// effects: spawn=3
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_redis {
    // export: resp-max-depth, resp-max-bulk-len, resp-max-elems, resp-max-line-len, resp-max-push-skip, redis-max-timeout-ms, redis-pool-checkout-ms, respval, respsimple, resperror, respint, respbulk, respnull, respbool, respdouble, respbignum, respbloberror, respverbatim, resparray, respmap, respset, resppush, redisconn, make-redisconn, redisconn-p, redisconn-actor, redisconn-timeout-ms, redisconnmsg, rconncmd, rconnpipeline, rconnclose, rconnshutdown, redisconnreply, rconnvalreply, rconnpipereply, rconnclosereply, redispool, make-redispool, redispool-p, redispool-actor, redispoolmsg, rpoolcheckout, rpoolcheckin, rpooldrop, rpoolcancel, rpoolconnected, rpoolstats, rpoolstop, redispoolreply, rpoolconnreply, rpoolcancelack, rpoolstatsreply, rpoolstopreply, redispoolstats, make-redispoolstats, redispoolstats-p, redispoolstats-idle, redispoolstats-leased, redispoolstats-open, redispoolstats-waiters, redispoolstats-pending, redispoolstats-stopping, resp-encode, resp-encode-cmd, resp-decode-at, resp-decode, redis-connect, redis-cmd, redis-get, redis-set, redis-del, redis-incr, redis-pipeline, redis-close, redis-pool-start, redis-pool-checkout, redis-pool-checkin, redis-pool-drop, redis-pool-cmd, redis-pool-cmd-opts, redis-pool-stats, redis-pool-stop

    use acr_net as net;

    use acr_ref as ref_;

    use result::*;

    /// Maximum aggregate nesting depth allowed during RESP3/RESP2 encoding and decoding.
    pub fn resp_max_depth() -> i64 {
        64
    }

    /// Maximum bulk string, blob error, or verbatim string payload length (16 MiB).
    pub fn resp_max_bulk_len() -> i64 {
        16777216
    }

    /// Maximum element count allowed in a single RESP3 array, map, set, or push.
    pub fn resp_max_elems() -> i64 {
        65536
    }

    /// Maximum single RESP header/simple line length before CRLF (64 KiB).
    pub fn resp_max_line_len() -> i64 {
        65536
    }

    /// Maximum consecutive out-of-band RESP3 Push frames skipped while awaiting one command reply.
    pub fn resp_max_push_skip() -> i64 {
        4096
    }

    /// Largest accepted per-request timeout-ms for Redis connections (1 hour); timeouts must be >= 1.
    pub fn redis_max_timeout_ms() -> i64 {
        3600000
    }

    /// Default time redis-pool-cmd waits for a pool checkout before cancelling its queued request.
    pub fn redis_pool_checkout_ms() -> i64 {
        30000
    }

    /// Unified RESP3 and RESP2 value AST supporting all wire types.
    #[derive(Debug, Clone, PartialEq)]
    pub enum RespVal {
        RespSimple(String),
        RespError(String),
        RespInt(i64),
        RespBulk(String),
        RespNull,
        RespBool(bool),
        RespDouble(f64),
        RespBigNum(String),
        RespBlobError(String),
        RespVerbatim(String, String),
        RespArray(Vec<RespVal>),
        RespMap(Vec<(RespVal, RespVal)>),
        RespSet(Vec<RespVal>),
        RespPush(Vec<RespVal>),
    }

    /// Typed request protocol sent to a Redis connection actor (RConnShutdown closes without a reply).
    #[derive(Debug, Clone, PartialEq)]
    pub enum RedisConnMsg {
        RConnCmd(Pid<RedisConnReply>, i64, Vec<String>),
        RConnPipeline(Pid<RedisConnReply>, i64, Vec<Vec<String>>),
        RConnClose(Pid<RedisConnReply>, i64),
        RConnShutdown,
    }

    /// Typed response protocol returned by a Redis connection actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum RedisConnReply {
        RConnValReply(i64, Result<RespVal, String>),
        RConnPipeReply(i64, Result<Vec<RespVal>, String>),
        RConnCloseReply(i64, bool),
    }

    /// Handle wrapping a live Redis TCP connection actor and its per-request timeout.
    pub struct RedisConn {
        pub actor: Pid<RedisConnMsg>,
        pub timeout_ms: i64,
    }

    pub fn make_redisconn(actor: Pid<RedisConnMsg>, timeout_ms: i64) -> RedisConn {
        RedisConn { actor, timeout_ms }
    }

    /// Snapshot of pool accounting: idle and leased connections, open slots (idle + leased + pending
    /// connects), queued waiters, in-flight background connects, and whether the pool is stopping.
    pub struct RedisPoolStats {
        pub idle: i64,
        pub leased: i64,
        pub open: i64,
        pub waiters: i64,
        pub pending: i64,
        pub stopping: bool,
    }

    pub fn make_redispoolstats(idle: i64, leased: i64, open: i64, waiters: i64, pending: i64, stopping: bool) -> RedisPoolStats {
        RedisPoolStats { idle, leased, open, waiters, pending, stopping }
    }

    /// Typed request protocol sent to a Redis connection pool manager actor. RPoolConnected is sent
    /// only by the pool's own background connector actors.
    #[derive(Debug, Clone, PartialEq)]
    pub enum RedisPoolMsg {
        RPoolCheckout(Pid<RedisPoolReply>, i64),
        RPoolCheckin(RedisConn),
        RPoolDrop(RedisConn),
        RPoolCancel(Pid<RedisPoolReply>, i64),
        RPoolConnected(Result<RedisConn, String>),
        RPoolStats(Pid<RedisPoolReply>, i64),
        RPoolStop(Pid<RedisPoolReply>, i64),
    }

    /// Typed response protocol returned by a Redis connection pool manager actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum RedisPoolReply {
        RPoolConnReply(i64, Result<RedisConn, String>),
        RPoolCancelAck(i64),
        RPoolStatsReply(i64, RedisPoolStats),
        RPoolStopReply(i64, bool),
    }

    /// Handle wrapping a running Redis connection pool manager actor.
    pub struct RedisPool {
        pub actor: Pid<RedisPoolMsg>,
    }

    pub fn make_redispool(actor: Pid<RedisPoolMsg>) -> RedisPool {
        RedisPool { actor }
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

    /// Process-wide unique correlation ref via acr-make-ref (falling back to monotonic clock on stock runtime).
    // local
    // !caps: (!io !actors)
    fn fresh_ref() -> i64 {
        let r = ref_::acr_make_ref();
        if r.is_none() {
            sys_time_ns()
        } else {
            r
        }
    }

    /// Pre-allocated decimal strings for 0..63 to avoid per-token integer formatting allocations.
    // local
    fn small_int_table() -> Vec<String> {
        vec!["0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24", "25", "26", "27", "28", "29", "30", "31", "32", "33", "34", "35", "36", "37", "38", "39", "40", "41", "42", "43", "44", "45", "46", "47", "48", "49", "50", "51", "52", "53", "54", "55", "56", "57", "58", "59", "60", "61", "62", "63"]
    }

    /// Format integer n as decimal string, using the zero-alloc constant table for 0..63.
    // local
    fn int_str(n: i64) -> String {
        if ((n >= 0) && (n < 64)) {
            al_vec_ref(small_int_table(), n)
        } else {
            n.to_string()
        }
    }

    /// Return t iff s can be framed as a RESP line: no CR or LF bytes and at most RESP-MAX-LINE-LEN bytes.
    // local
    fn line_safe_p(s: String) -> bool {
        ((s.len() <= 65536) && ((bytes_find_byte(s, 0, 13) < 0) && (bytes_find_byte(s, 0, 10) < 0)))
    }

    /// Push a length-prefixed blob (bulk string or blob error) onto reversed chunk list acc.
    // local
    fn push_blob(prefix: String, s: String, acc: Vec<String>) -> Result<Vec<String>, String> {
        let n = s.len();
        if (n > 16777216) {
            err("limit: RESP bulk payload exceeds 16 MiB")
        } else {
            ok(cons("\r\n", cons(s, cons("\r\n", cons(int_str(n), cons(prefix, acc))))))
        }
    }

    /// Prepend reversed RespVal items tagged with depth onto worklist rest in wire order (O(1) stack).
    // local
    fn push_enc_items_rev(rxs: Vec<RespVal>, depth: i64, rest: Vec<(RespVal, i64)>) -> Vec<(RespVal, i64)> {
        if rxs.is_none() {
            rest
        } else {
            push_enc_items_rev(tail(rxs), depth, cons(cons(head(rxs), depth), rest))
        }
    }

    /// Prepend reversed (key . val) RespVal pairs tagged with depth onto worklist rest so keys precede values (O(1) stack).
    // local
    fn push_enc_pairs_rev(rxs: Vec<(RespVal, RespVal)>, depth: i64, rest: Vec<(RespVal, i64)>) -> Vec<(RespVal, i64)> {
        if rxs.is_none() {
            rest
        } else {
            let kv = head(rxs);
            push_enc_pairs_rev(tail(rxs), depth, cons(cons(head(kv), depth), cons(cons(tail(kv), depth), rest)))
        }
    }

    /// Strictly self-tail-recursive explicit-worklist RESP3 encoder (O(1) stack under Wasm32 --wasm-no-tail-call).
    // local
    fn encode_stack_loop(work: Vec<(RespVal, i64)>, acc: Vec<String>) -> Result<Vec<String>, String> {
        if work.is_none() {
            ok(acc)
        } else {
            let item = head(work);
            let v = head(item);
            let depth = tail(item);
            let tail_2 = tail(work);
            if (depth > 64) {
                err("limit: RESP nesting depth exceeds 64")
            } else {
                match v {
                    acr_redis::RespVal::RespSimple(s) => {
                        if al_truthy(&(line_safe_p(s))) {
                            encode_stack_loop(tail_2, cons("\r\n", cons(s, cons("+", acc))))
                        } else {
                            err("protocol: CR/LF in RESP simple string")
                        }
                    }
                    acr_redis::RespVal::RespError(s) => {
                        if al_truthy(&(line_safe_p(s))) {
                            encode_stack_loop(tail_2, cons("\r\n", cons(s, cons("-", acc))))
                        } else {
                            err("protocol: CR/LF in RESP simple error")
                        }
                    }
                    acr_redis::RespVal::RespInt(n) => {
                        encode_stack_loop(tail_2, cons("\r\n", cons(int_str(n), cons(":", acc))))
                    }
                    acr_redis::RespVal::RespBulk(s) => {
                        let __xar_m = push_blob("$", s, acc);
                        if false {
                            err(e)
                        } else if false {
                            encode_stack_loop(tail_2, acc1)
                        } else {
                            None
                        }
                    }
                    acr_redis::RespVal::RespNull => {
                        encode_stack_loop(tail_2, cons("_\r\n", acc))
                    }
                    acr_redis::RespVal::RespBool(b) => {
                        encode_stack_loop(tail_2, cons((if al_truthy(&(b)) { "#t\r\n" } else { "#f\r\n" }), acc))
                    }
                    acr_redis::RespVal::RespDouble(d) => {
                        let s = f64_to_str(d);
                        let __xar_m = parse_resp_double(s);
                        if false {
                            err("protocol: RESP3 double has no valid wire form")
                        } else if false {
                            encode_stack_loop(tail_2, cons("\r\n", cons(s, cons(",", acc))))
                        } else {
                            None
                        }
                    }
                    acr_redis::RespVal::RespBigNum(s) => {
                        if (al_truthy(&(line_safe_p(s))) && al_truthy(&(valid_bignum_p(s)))) {
                            encode_stack_loop(tail_2, cons("\r\n", cons(s, cons("(", acc))))
                        } else {
                            err("protocol: invalid RESP3 bignum")
                        }
                    }
                    acr_redis::RespVal::RespBlobError(s) => {
                        let __xar_m = push_blob("!", s, acc);
                        if false {
                            err(e)
                        } else if false {
                            encode_stack_loop(tail_2, acc1)
                        } else {
                            None
                        }
                    }
                    acr_redis::RespVal::RespVerbatim(enc, s) => {
                        if (!(enc.len() == 3)) {
                            err("protocol: RESP3 verbatim encoding must be 3 bytes")
                        } else {
                            let n = al_wrap((4 + s.len()));
                            if (n > 16777216) {
                                err("limit: RESP bulk payload exceeds 16 MiB")
                            } else {
                                encode_stack_loop(tail_2, cons("\r\n", cons(s, cons(":", cons(enc, cons("\r\n", cons(int_str(n), cons("=", acc))))))))
                            }
                        }
                    }
                    acr_redis::RespVal::RespArray(items) => {
                        let cnt = items.len();
                        if (cnt > 65536) {
                            err("limit: RESP aggregate exceeds 65536 elements")
                        } else {
                            encode_stack_loop(push_enc_items_rev(reverse(items), al_wrap((depth + 1)), tail_2), cons("\r\n", cons(int_str(cnt), cons("*", acc))))
                        }
                    }
                    acr_redis::RespVal::RespMap(entries) => {
                        let cnt = entries.len();
                        if (cnt > 65536) {
                            err("limit: RESP aggregate exceeds 65536 elements")
                        } else {
                            encode_stack_loop(push_enc_pairs_rev(reverse(entries), al_wrap((depth + 1)), tail_2), cons("\r\n", cons(int_str(cnt), cons("%", acc))))
                        }
                    }
                    acr_redis::RespVal::RespSet(items) => {
                        let cnt = items.len();
                        if (cnt > 65536) {
                            err("limit: RESP aggregate exceeds 65536 elements")
                        } else {
                            encode_stack_loop(push_enc_items_rev(reverse(items), al_wrap((depth + 1)), tail_2), cons("\r\n", cons(int_str(cnt), cons("~", acc))))
                        }
                    }
                    acr_redis::RespVal::RespPush(items) => {
                        let cnt = items.len();
                        if (cnt > 65536) {
                            err("limit: RESP aggregate exceeds 65536 elements")
                        } else {
                            encode_stack_loop(push_enc_items_rev(reverse(items), al_wrap((depth + 1)), tail_2), cons("\r\n", cons(int_str(cnt), cons(">", acc))))
                        }
                    }
                }
            }
        }
    }

    /// Encode one RespVal at nesting depth onto reversed chunk list acc using O(1) call stack.
    // local
    fn encode_depth_acc(v: RespVal, depth: i64, acc: Vec<String>) -> Result<Vec<String>, String> {
        encode_stack_loop(vec![cons(v, depth)], acc)
    }

    /// Encode any RespVal into canonical RESP3 wire bytes in a single pass, or (Err msg) on error.
    pub fn resp_encode(v: RespVal) -> Result<String, String> {
        match v {
            acr_redis::RespVal::RespSimple(s) => {
                if al_truthy(&(line_safe_p(s))) {
                    ok(concat("+", s, "\r\n"))
                } else {
                    err("protocol: CR/LF in RESP simple string")
                }
            }
            acr_redis::RespVal::RespError(s) => {
                if al_truthy(&(line_safe_p(s))) {
                    ok(concat("-", s, "\r\n"))
                } else {
                    err("protocol: CR/LF in RESP simple error")
                }
            }
            acr_redis::RespVal::RespInt(n) => {
                ok(concat(":", int_str(n), "\r\n"))
            }
            acr_redis::RespVal::RespBulk(s) => {
                let n = s.len();
                if (n > 16777216) {
                    err("limit: RESP bulk payload exceeds 16 MiB")
                } else {
                    ok(concat("$", int_str(n), "\r\n", s, "\r\n"))
                }
            }
            acr_redis::RespVal::RespNull => {
                ok("_\r\n")
            }
            acr_redis::RespVal::RespBool(b) => {
                ok((if al_truthy(&(b)) { "#t\r\n" } else { "#f\r\n" }))
            }
            _ => {
                let __xar_m = encode_depth_acc(v, 0, None);
                if false {
                    err(e)
                } else if false {
                    ok(bytes_concat(reverse(chunks)))
                } else {
                    None
                }
            }
        }
    }

    /// Push bulk string argument tokens onto reversed chunk list acc.
    // local
    fn push_cmd_args(args: Vec<String>, acc: Vec<String>) -> Vec<String> {
        if args.is_none() {
            acc
        } else {
            let a = head(args);
            push_cmd_args(tail(args), cons("\r\n", cons(a, cons("\r\n", cons(int_str(a.len()), cons("$", acc))))))
        }
    }

    /// Encode a Redis command (list of argument strings) as a RESP array of length-prefixed bulk strings,
    /// which is binary-safe and therefore immune to CRLF frame injection. Fast-paths 1..4 arg commands.
    pub fn resp_encode_cmd(args: Vec<String>) -> String {
        if args.is_none() {
            "*0\r\n"
        } else {
            let a0 = head(args);
            let r1 = tail(args);
            if r1.is_none() {
                concat("*1\r\n$", int_str(a0.len()), "\r\n", a0, "\r\n")
            } else {
                let a1 = head(r1);
                let r2 = tail(r1);
                if r2.is_none() {
                    concat("*2\r\n$", int_str(a0.len()), "\r\n", a0, "\r\n$", int_str(a1.len()), "\r\n", a1, "\r\n")
                } else {
                    let a2 = head(r2);
                    let r3 = tail(r2);
                    if r3.is_none() {
                        concat("*3\r\n$", int_str(a0.len()), "\r\n", a0, "\r\n$", int_str(a1.len()), "\r\n", a1, "\r\n$", int_str(a2.len()), "\r\n", a2, "\r\n")
                    } else {
                        let a3 = head(r3);
                        let r4 = tail(r3);
                        if r4.is_none() {
                            concat("*4\r\n$", int_str(a0.len()), "\r\n", a0, "\r\n$", int_str(a1.len()), "\r\n", a1, "\r\n$", int_str(a2.len()), "\r\n", a2, "\r\n$", int_str(a3.len()), "\r\n", a3, "\r\n")
                        } else {
                            bytes_concat(reverse(push_cmd_args(args, cons("\r\n", cons(int_str(args.len()), vec!["*"])))))
                        }
                    }
                }
            }
        }
    }

    /// Find the next CRLF starting at pos within limit bytes, rejecting bare CR or LF inside the line.
    /// Returns >= 0 on found, -1 if incomplete, -2 if line exceeds limit, -3 on bare CR or LF.
    // local
    fn find_crlf(buf: String, n: i64, pos: i64, limit: i64) -> i64 {
        let cr = bytes_find_byte(buf, pos, 13);
        let lf = bytes_find_byte(buf, pos, 10);
        if ((lf >= 0) && ((cr < 0) || (lf < cr))) {
            if (al_wrap((lf - pos)) > limit) {
                -2
            } else {
                -3
            }
        } else if (cr < 0) {
            if (al_wrap((n - pos)) > limit) {
                -2
            } else {
                -1
            }
        } else if (al_wrap((cr - pos)) > limit) {
            -2
        } else if (al_wrap((cr + 1)) >= n) {
            -1
        } else if (al_at(buf, al_wrap((cr + 1))) == 10) {
            cr
        } else {
            -3
        }
    }

    /// Strictly parse decimal digits in s[pos..end) by accumulating negative values so -2^60 fits exactly.
    // local
    fn parse_strict_int_loop(s: String, pos: i64, end: i64, neg: bool, acc: i64) -> Result<i64, String> {
        if (pos == end) {
            ok((if al_truthy(&(neg)) { acc } else { al_wrap((0 - acc)) }))
        } else {
            let c = al_at(s, pos);
            if ((c < 48) || (c > 57)) {
                err("protocol: invalid integer digit in RESP frame")
            } else {
                let d = al_wrap((c - 48));
                let max_last = (if al_truthy(&(neg)) { 6 } else { 5 });
                if ((acc < -115292150460684697) || ((acc == -115292150460684697) && (d > max_last))) {
                    err("limit: RESP integer overflows 61-bit i64")
                } else {
                    parse_strict_int_loop(s, al_wrap((pos + 1)), end, neg, al_wrap((al_wrap((acc * 10)) - d)))
                }
            }
        }
    }

    /// Strictly parse an exact signed 61-bit decimal integer from s[start..end) with zero slicing
    /// (non-empty, optional leading '-' or '+').
    // local
    fn parse_strict_int_range(s: String, start: i64, end: i64) -> Result<i64, String> {
        if (start >= end) {
            err("protocol: empty integer in RESP frame")
        } else if (al_at(s, start) == 45) {
            if (al_wrap((start + 1)) == end) {
                err("protocol: lone minus sign in RESP integer")
            } else {
                parse_strict_int_loop(s, al_wrap((start + 1)), end, true, 0)
            }
        } else if (al_at(s, start) == 43) {
            if (al_wrap((start + 1)) == end) {
                err("protocol: lone plus sign in RESP integer")
            } else {
                parse_strict_int_loop(s, al_wrap((start + 1)), end, None, 0)
            }
        } else {
            parse_strict_int_loop(s, start, end, None, 0)
        }
    }

    /// Parse a non-negative RESP length directly from s[start..end) with zero slicing, rejecting '+'
    /// signs, '-0', and negative lengths other than literal "-1" when allow-neg1 is true.
    // local
    fn parse_resp_len_range(s: String, start: i64, end: i64, allow_neg1: bool) -> Result<i64, String> {
        if (start >= end) {
            err("protocol: empty length in RESP frame")
        } else if (al_truthy(&(allow_neg1)) &&
            (al_wrap((end - start)) == 2) &&
            (al_at(s, start) == 45) &&
            (al_at(s, al_wrap((start + 1))) == 49)) {
            ok(-1)
        } else if (al_at(s, start) == 45) {
            err("protocol: invalid negative RESP length")
        } else if (al_at(s, start) == 43) {
            err("protocol: invalid signed RESP length")
        } else {
            parse_strict_int_loop(s, start, end, None, 0)
        }
    }

    /// Verify that s is a syntactically valid decimal big number (optional '-' or '+', 1+ ASCII digits).
    // local
    fn valid_bignum_loop(s: String, pos: i64, n: i64) -> bool {
        if (pos == n) {
            true
        } else {
            let c = al_at(s, pos);
            if ((c >= 48) && (c <= 57)) {
                valid_bignum_loop(s, al_wrap((pos + 1)), n)
            } else {
                None
            }
        }
    }

    /// Validate a RESP3 BigNumber payload string.
    // local
    fn valid_bignum_p(s: String) -> bool {
        let n = s.len();
        if (n == 0) {
            None
        } else if ((al_at(s, 0) == 45) || (al_at(s, 0) == 43)) {
            (if (n > 1) { valid_bignum_loop(s, 1, n) } else { None })
        } else {
            valid_bignum_loop(s, 0, n)
        }
    }

    /// Return the index of the first non-digit byte in s at or after pos (n when all digits).
    // local
    fn skip_digits(s: String, pos: i64, n: i64) -> i64 {
        if ((pos < n) && (al_at(s, pos) >= 48) && (al_at(s, pos) <= 57)) {
            skip_digits(s, al_wrap((pos + 1)), n)
        } else {
            pos
        }
    }

    /// Validate the exponent tail `[eE][+-]?digit+` (or nothing) of a RESP3 double starting at pos.
    // local
    fn valid_double_exp(s: String, pos: i64, n: i64) -> bool {
        if (pos == n) {
            true
        } else if (!((al_at(s, pos) == 101) || (al_at(s, pos) == 69))) {
            None
        } else {
            let p1 = al_wrap((pos + 1));
            let p2 = if ((p1 < n) && ((al_at(s, p1) == 43) || (al_at(s, p1) == 45))) {
                al_wrap((p1 + 1))
            } else {
                p1
            };
            let p3 = skip_digits(s, p2, n);
            ((p3 > p2) && (p3 == n))
        }
    }

    /// Validate a finite RESP3 double `[+-]?digit+(.digit+)?([eE][+-]?digit+)?` before calling f64.
    // local
    fn valid_double_p(s: String) -> bool {
        let n = s.len();
        let p0 = (if ((n > 0) && ((al_at(s, 0) == 45) || (al_at(s, 0) == 43))) { 1 } else { 0 });
        let p1 = skip_digits(s, p0, n);
        if (p1 == p0) {
            None
        } else if ((p1 < n) && (al_at(s, p1) == 46)) {
            let p2 = skip_digits(s, al_wrap((p1 + 1)), n);
            (if (p2 > al_wrap((p1 + 1))) { valid_double_exp(s, p2, n) } else { None })
        } else {
            valid_double_exp(s, p1, n)
        }
    }

    /// Parse a RESP3 double payload (supporting inf, +inf, -inf, nan, and finite decimal/scientific forms).
    // local
    fn parse_resp_double(s: String) -> Result<f64, String> {
        if ((s == "inf") || (s == "+inf")) {
            ok(f64("inf"))
        } else if (s == "-inf") {
            ok(f64("-inf"))
        } else if (s == "nan") {
            ok(f64("nan"))
        } else if al_truthy(&(valid_double_p(s))) {
            ok(f64(s))
        } else {
            err("protocol: invalid RESP3 double literal")
        }
    }

    /// Decode a length-prefixed bulk payload starting after the header CRLF.
    // local
    fn decode_bulk_payload(buf: String, n: i64, body_start: i64, blen: i64) -> Result<(String, i64), String> {
        if (blen > 16777216) {
            err("limit: RESP bulk length exceeds 16 MiB")
        } else if (blen < 0) {
            err("protocol: invalid negative RESP bulk length")
        } else if (al_wrap((al_wrap((body_start + blen)) + 2)) > n) {
            err("incomplete: bulk payload truncated")
        } else {
            let end = al_wrap((body_start + blen));
            if ((al_at(buf, end) == 13) && (al_at(buf, al_wrap((end + 1))) == 10)) {
                ok(
                    cons(
                        (&buf[body_start..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        al_wrap((end + 2))
                    )
                )
            } else {
                err("protocol: missing CRLF after RESP bulk payload")
            }
        }
    }

    /// Unwrap Result bindings sequentially, short-circuiting immediately on Err.
    // macro
    pub fn let_ok(bnds: Val, body: Val) -> Val {
        let go = (|self_, bs| {
            if bs.is_none() {
                if tail(body).is_none() {
                    head(body)
                } else {
                    cons(sym("progn"), body)
                }
            } else {
                let v = head(head(bs));
                let expr = head(tail(head(bs)));
                vec![
                    sym("match"),
                    expr,
                    vec![vec![sym("err"), sym("__e")], vec![sym("err"), sym("__e")]],
                    vec![vec![sym("ok"), v], self_(self_, tail(bs))]
                ]
            }
        });
        go(go, bnds)
    }

    /// Find the header CRLF at lstart, binding cr-var on success or returning the standard RESP header Err.
    // macro
    pub fn with_crlf(cr_var: Val, buf: Val, n: Val, lstart: Val, body: Val) -> Val {
        vec![
            sym("let"),
            vec![vec![cr_var, vec![sym("find-crlf"), buf, n, lstart, 65536]]],
            vec![
                sym("cond"),
                vec![vec![sym("fx="), cr_var, -1], vec![sym("err"), "incomplete: header line awaiting CRLF"]],
                vec![vec![sym("fx="), cr_var, -2], vec![sym("err"), "limit: RESP header line exceeds 64 KiB"]],
                vec![vec![sym("fx="), cr_var, -3], vec![sym("err"), "protocol: bare CR or LF in RESP header line"]],
                vec![true, body]
            ]
        ]
    }

    /// Emit an inline bounds + CRLF check for a fast-path RESP bulk string slice.
    // macro
    pub fn decode_bulk_slice(buf: Val, n: Val, bstart: Val, blen: Val) -> Val {
        vec![
            sym("let*"),
            vec![
                vec![sym("__bl"), blen],
                vec![sym("__bs"), bstart],
                vec![sym("__end"), vec![sym("fx+"), sym("__bs"), sym("__bl")]]
            ],
            vec![
                sym("cond"),
                vec![
                    vec![sym("fx>"), vec![sym("fx+"), sym("__end"), 2], n],
                    vec![sym("err"), "incomplete: bulk payload truncated"]
                ],
                vec![
                    vec![
                        sym("and"),
                        vec![sym("fx="), vec![sym("byte"), buf, sym("__end")], 13],
                        vec![sym("fx="), vec![sym("byte"), buf, vec![sym("fx+"), sym("__end"), 1]], 10]
                    ],
                    vec![
                        sym("ok"),
                        vec![
                            sym("cons"),
                            vec![sym("respbulk"), vec![sym("sub"), buf, sym("__bs"), sym("__end")]],
                            vec![sym("fx+"), sym("__end"), 2]
                        ]
                    ]
                ],
                vec![true, vec![sym("err"), "protocol: missing CRLF after RESP bulk payload"]]
            ]
        ]
    }

    /// Explicit continuation frame for O(1)-stack RESP3 aggregate decoding under Wasm32 --wasm-no-tail-call.
    /// DecSeq kind: 0 = RespArray, 1 = RespSet, 2 = RespPush.
    #[derive(Debug, Clone, PartialEq)]
    pub enum RespDecFrame {
        DecSeq(i64, i64, Vec<RespVal>),
        DecMap(i64, Option<RespVal>, Vec<(RespVal, RespVal)>),
        DecAttr(i64),
    }

    /// Wrap a completed sequence of RESP items according to DecSeq kind (0=Array, 1=Set, 2=Push).
    // local
    fn wrap_seq_val(kind: i64, items: Vec<RespVal>) -> RespVal {
        if (kind == 0) {
            acr_redis::RespVal::RespArray(items)
        } else if (kind == 1) {
            acr_redis::RespVal::RespSet(items)
        } else {
            acr_redis::RespVal::RespPush(items)
        }
    }

    /// Unwind completed aggregate frames after decoding one RespVal; returns (values done? top-val frames depth).
    // local
    fn deliver_resp_frames(val: RespVal, frames: Vec<RespDecFrame>, depth: i64) -> (bool, RespVal, Vec<RespDecFrame>, i64) {
        if frames.is_none() {
            (true, val, None, depth)
        } else {
            let top = head(frames);
            let rest = tail(frames);
            match top {
                acr_redis::RespDecFrame::DecSeq(kind, rem, items) => {
                    let items1 = cons(val, items);
                    let rem1 = al_wrap((rem - 1));
                    if (rem1 == 0) {
                        deliver_resp_frames(wrap_seq_val(kind, reverse(items1)), rest, al_wrap((depth - 1)))
                    } else {
                        (None, val, cons(acr_redis::RespDecFrame::DecSeq(kind, rem1, items1), rest), depth)
                    }
                }
                acr_redis::RespDecFrame::DecMap(rem, key, entries) => {
                    if key.is_none() {
                        (None, val, cons(acr_redis::RespDecFrame::DecMap(rem, val, entries), rest), depth)
                    } else {
                        let entries1 = cons(cons(key, val), entries);
                        let rem1 = al_wrap((rem - 1));
                        if (rem1 == 0) {
                            deliver_resp_frames(acr_redis::RespVal::RespMap(reverse(entries1)), rest, al_wrap((depth - 1)))
                        } else {
                            (None, val, cons(acr_redis::RespDecFrame::DecMap(rem1, None, entries1), rest), depth)
                        }
                    }
                }
                acr_redis::RespDecFrame::DecAttr(rem_vals) => {
                    if (rem_vals == 0) {
                        deliver_resp_frames(val, rest, al_wrap((depth - 1)))
                    } else {
                        (None, val, cons(acr_redis::RespDecFrame::DecAttr(al_wrap((rem_vals - 1))), rest), depth)
                    }
                }
            }
        }
    }

    /// General bulk string decoder fallback after prefix '$' when length is not 1-2 ASCII digits.
    // local
    fn decode_bulk_slow(buf: String, n: i64, lstart: i64) -> Result<(RespVal, i64), String> {
        with_crlf(cr, buf, n, lstart, let_ok((blen(parse_resp_len_range(buf, lstart, cr, true)))(), if (blen == -1) {
            ok(cons(acr_redis::RespVal::RespNull, al_wrap((cr + 2))))
        } else {
            let_ok((p(decode_bulk_payload(buf, n, al_wrap((cr + 2)), blen)))(), ok(cons(acr_redis::RespVal::RespBulk(head(p)), tail(p))))
        }))
    }

    /// Fast-path bulk string decode after prefix '$': handles 1-digit and 2-digit lengths without
    /// calling find-crlf or allocating intermediate Result/pair wrappers.
    // local
    fn decode_bulk_fast(buf: String, n: i64, lstart: i64) -> Result<(RespVal, i64), String> {
        let b0 = (if (lstart < n) { al_at(buf, lstart) } else { -1 });
        if ((b0 >= 48) && (b0 <= 57) && (al_wrap((lstart + 2)) < n)) {
            let b1 = al_at(buf, al_wrap((lstart + 1)));
            if ((b1 == 13) && (al_at(buf, al_wrap((lstart + 2))) == 10)) {
                decode_bulk_slice(buf, n, al_wrap((lstart + 3)), al_wrap((b0 - 48)))
            } else if ((b1 >= 48) &&
                (b1 <= 57) &&
                (al_wrap((lstart + 3)) < n) &&
                (al_at(buf, al_wrap((lstart + 2))) == 13) &&
                (al_at(buf, al_wrap((lstart + 3))) == 10)) {
                decode_bulk_slice(buf, n, al_wrap((lstart + 4)), al_wrap((al_wrap((al_wrap((b0 - 48)) * 10)) + al_wrap((b1 - 48)))))
            } else {
                decode_bulk_slow(buf, n, lstart)
            }
        } else {
            decode_bulk_slow(buf, n, lstart)
        }
    }

    /// Decode one leaf (non-aggregate) RESP3/RESP2 frame whose header line spans buf[lstart..cr).
    // local
    fn decode_leaf_frame(prefix: i64, buf: String, n: i64, lstart: i64, cr: i64, next: i64) -> Result<(RespVal, i64), String> {
        if (prefix == 43) {
            ok(
                cons(
                    acr_redis::RespVal::RespSimple((&buf[lstart..cr] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                    next
                )
            )
        } else if (prefix == 58) {
            let_ok((v(parse_strict_int_range(buf, lstart, cr)))(), ok(cons(acr_redis::RespVal::RespInt(v), next)))
        } else if (prefix == 45) {
            ok(
                cons(
                    acr_redis::RespVal::RespError((&buf[lstart..cr] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                    next
                )
            )
        } else if (prefix == 95) {
            if (cr == lstart) {
                ok(cons(acr_redis::RespVal::RespNull, next))
            } else {
                err("protocol: non-empty RESP3 null frame")
            }
        } else if (prefix == 35) {
            if (al_wrap((cr - lstart)) == 1) {
                let bc = al_at(buf, lstart);
                if (bc == 116) {
                    ok(cons(acr_redis::RespVal::RespBool(true), next))
                } else if (bc == 102) {
                    ok(cons(acr_redis::RespVal::RespBool(None), next))
                } else {
                    err("protocol: invalid RESP3 boolean (expected t or f)")
                }
            } else {
                err("protocol: invalid RESP3 boolean (expected t or f)")
            }
        } else if (prefix == 44) {
            let_ok((d(parse_resp_double((&buf[lstart..cr] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))(), ok(cons(acr_redis::RespVal::RespDouble(d), next)))
        } else if (prefix == 40) {
            let line = (&buf[lstart..cr] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            if al_truthy(&(valid_bignum_p(line))) {
                ok(cons(acr_redis::RespVal::RespBigNum(line), next))
            } else {
                err("protocol: invalid RESP3 bignum")
            }
        } else if (prefix == 33) {
            let_ok((blen(parse_resp_len_range(buf, lstart, cr, None)))(p(decode_bulk_payload(buf, n, next, blen))), ok(cons(acr_redis::RespVal::RespBlobError(head(p)), tail(p))))
        } else if (prefix == 61) {
            let_ok((blen(parse_resp_len_range(buf, lstart, cr, None)))(), if (blen < 4) {
                err("protocol: RESP3 verbatim length < 4")
            } else {
                let_ok((p(decode_bulk_payload(buf, n, next, blen)))(), {
                    let body = head(p);
                    if (!(al_at(body, 3) == 58)) {
                        err("protocol: RESP3 verbatim missing ':' separator")
                    } else {
                        ok(
                            cons(
                                acr_redis::RespVal::RespVerbatim(
                                    (&body[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                                    (&body[4..body.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                                ),
                                tail(p)
                            )
                        )
                    }
                })
            })
        } else {
            err("protocol: unknown RESP prefix byte")
        }
    }

    /// Strictly self-tail-recursive explicit-stack RESP3/RESP2 decoder (O(1) stack on Wasm32 --wasm-no-tail-call).
    // local
    fn decode_resp_loop(buf: String, n: i64, pos: i64, depth: i64, frames: Vec<RespDecFrame>) -> Result<(RespVal, i64), String> {
        if (depth > 64) {
            err("limit: RESP nesting depth exceeds 64")
        } else if (pos >= n) {
            err("incomplete: empty buffer")
        } else {
            let prefix = al_at(buf, pos);
            let lstart = al_wrap((pos + 1));
            if (prefix == 36) {
                let_ok((p(decode_bulk_fast(buf, n, lstart)))(), {
                    let (done, v, fs, d1): (bool, RespVal, Vec<RespDecFrame>, i64) = deliver_resp_frames(head(p), frames, depth);
                    if al_truthy(&(done)) {
                        ok(cons(v, tail(p)))
                    } else {
                        decode_resp_loop(buf, n, tail(p), d1, fs)
                    }
                })
            } else {
                with_crlf(cr, buf, n, lstart, {
                    let next = al_wrap((cr + 2));
                    if ((prefix == 42) || (prefix == 126) || (prefix == 62)) {
                        let_ok((cnt(parse_resp_len_range(buf, lstart, cr, (prefix == 42))))(), (if ((prefix == 42) && (cnt == -1)) { {
                            let (done, v, fs, d1): (bool, RespVal, Vec<RespDecFrame>, i64) = deliver_resp_frames(acr_redis::RespVal::RespNull, frames, depth);
                            if al_truthy(&(done)) {
                                ok(cons(v, next))
                            } else {
                                decode_resp_loop(buf, n, next, d1, fs)
                            }
                        } } else { (if ((cnt < 0) || (cnt > 65536)) { err((if (prefix == 42) { "limit: RESP array length out of bounds" } else { (if (prefix == 126) { "limit: RESP3 set length out of bounds" } else { "limit: RESP3 push length out of bounds" }) })) } else { (if (cnt == 0) { {
                            let empty_v = (if (prefix == 42) { acr_redis::RespVal::RespArray(None) } else { (if (prefix == 126) { acr_redis::RespVal::RespSet(None) } else { acr_redis::RespVal::RespPush(None) }) });
                            let (done, v, fs, d1): (bool, RespVal, Vec<RespDecFrame>, i64) = deliver_resp_frames(empty_v, frames, depth);
                            if al_truthy(&(done)) {
                                ok(cons(v, next))
                            } else {
                                decode_resp_loop(buf, n, next, d1, fs)
                            }
                        } } else { {
                            let kind = (if (prefix == 42) { 0 } else { (if (prefix == 126) { 1 } else { 2 }) });
                            decode_resp_loop(buf, n, next, al_wrap((depth + 1)), cons(acr_redis::RespDecFrame::DecSeq(kind, cnt, None), frames))
                        } }) }) }))
                    } else if (prefix == 37) {
                        let_ok((cnt(parse_resp_len_range(buf, lstart, cr, None)))(), (if ((cnt < 0) || (cnt > 65536)) { err("limit: RESP3 map length out of bounds") } else { (if (cnt == 0) { {
                            let (done, v, fs, d1): (bool, RespVal, Vec<RespDecFrame>, i64) = deliver_resp_frames(acr_redis::RespVal::RespMap(None), frames, depth);
                            if al_truthy(&(done)) {
                                ok(cons(v, next))
                            } else {
                                decode_resp_loop(buf, n, next, d1, fs)
                            }
                        } } else { decode_resp_loop(buf, n, next, al_wrap((depth + 1)), cons(acr_redis::RespDecFrame::DecMap(cnt, None, None), frames)) }) }))
                    } else if (prefix == 124) {
                        let_ok((cnt(parse_resp_len_range(buf, lstart, cr, None)))(), if ((cnt < 0) || (cnt > 65536)) {
                            err("limit: RESP3 attribute length out of bounds")
                        } else {
                            decode_resp_loop(buf, n, next, al_wrap((depth + 1)), cons(acr_redis::RespDecFrame::DecAttr(al_wrap((cnt << 1))), frames))
                        })
                    } else {
                        let_ok((p(decode_leaf_frame(prefix, buf, n, lstart, cr, next)))(), {
                            let (done, v, fs, d1): (bool, RespVal, Vec<RespDecFrame>, i64) = deliver_resp_frames(head(p), frames, depth);
                            if al_truthy(&(done)) {
                                ok(cons(v, tail(p)))
                            } else {
                                decode_resp_loop(buf, n, tail(p), d1, fs)
                            }
                        })
                    }
                })
            }
        }
    }

    /// Decode one RESP3/RESP2 frame at pos with explicit nesting depth guard in O(1) call stack.
    // local
    fn decode_resp_depth(buf: String, n: i64, pos: i64, depth: i64) -> Result<(RespVal, i64), String> {
        decode_resp_loop(buf, n, pos, depth, None)
    }

    /// Decode one RESP3/RESP2 frame starting at pos, returning (Ok (cons RespVal next-pos)).
    pub fn resp_decode_at(buf: String, pos: i64) -> Result<(RespVal, i64), String> {
        if (pos < 0) {
            err("protocol: negative decode offset")
        } else {
            decode_resp_depth(buf, buf.len(), pos, 0)
        }
    }

    /// Decode a single RESP3/RESP2 frame from buf starting at offset 0.
    pub fn resp_decode(buf: String) -> Result<RespVal, String> {
        let_ok((p(resp_decode_at(buf, 0)))(), ok(head(p)))
    }

    /// Return t iff err starts with "incomplete:" (meaning more TCP bytes are required).
    // local
    fn err_incomplete_p(err: String) -> bool {
        string_eq_at(err, 0, "incomplete:")
    }

    /// Monotonic deadline in nanoseconds timeout-ms from now.
    // local
    // !caps: !io
    fn deadline_after(timeout_ms: i64) -> i64 {
        al_wrap((sys_time_ns() + al_wrap((timeout_ms * 1000000))))
    }

    /// Milliseconds left before deadline (rounded up), or 0 once it has passed.
    // local
    // !caps: !io
    fn remaining_ms(deadline: i64) -> i64 {
        let left = al_wrap((deadline - sys_time_ns()));
        if (left <= 0) {
            0
        } else {
            al_wrap((al_wrap(al_div(left, 1000000)) + 1))
        }
    }

    /// Write all bytes of data to fd before deadline, returning t on full write.
    // local
    // !caps: !io
    fn tcp_write_all(fd: i64, data: String, deadline: i64) -> bool {
        let tmo = remaining_ms(deadline);
        if (tmo <= 0) {
            None
        } else {
            let w = net::acr_tcp_write_opt(fd, data, tmo);
            ((!w.is_none()) && (w == data.len()))
        }
    }

    /// Join a newest-first chunk list into one buffer with a single copy.
    // local
    fn join_chunks(chunks: Vec<String>) -> String {
        if tail(chunks).is_none() {
            head(chunks)
        } else {
            bytes_concat(reverse(chunks))
        }
    }

    /// Incremental O(N) RESP2/RESP3 frame-completion scanner for trickled reads (avoids O(N^2) buffer copy & re-parse).
    /// status: 0 = need more bytes, 1 = frame complete or malformed (join chunks once and run resp-decode-at).
    pub struct RespScan {
        pub status: i64,
        pub rem: i64,
        pub skip: i64,
        pub line_chunks: Vec<String>,
        pub line_len: i64,
        pub prev_cr: bool,
    }

    pub fn make_respscan(status: i64, rem: i64, skip: i64, line_chunks: Vec<String>, line_len: i64, prev_cr: bool) -> RespScan {
        RespScan { status, rem, skip, line_chunks, line_len, prev_cr }
    }

    /// Construct a terminal RespScan signaling resp-fill to join once and run resp-decode-at.
    // local
    fn resp_scan_done() -> RespScan {
        make_respscan(1, 0, 0, None, 0, None)
    }

    /// Advance RespScan over one complete CRLF-terminated header line s[lo..hi).
    // local
    fn resp_scan_line_range(s: String, lo: i64, hi: i64, rem: i64) -> RespScan {
        if (lo >= hi) {
            resp_scan_done()
        } else {
            let prefix = al_at(s, lo);
            let lstart = al_wrap((lo + 1));
            if ((prefix == 36) || (prefix == 33) || (prefix == 61)) {
                let __xar_m = parse_resp_len_range(s, lstart, hi, (prefix == 36));
                if false {
                    resp_scan_done()
                } else if false {
                    if ((prefix == 36) && (blen == -1)) {
                        let rem1 = al_wrap((rem - 1));
                        if (rem1 <= 0) {
                            resp_scan_done()
                        } else {
                            make_respscan(0, rem1, 0, None, 0, None)
                        }
                    } else if ((blen < 0) || (blen > 16777216)) {
                        resp_scan_done()
                    } else {
                        make_respscan(0, rem, al_wrap((blen + 2)), None, 0, None)
                    }
                } else {
                    None
                }
            } else if ((prefix == 42) || (prefix == 126) || (prefix == 62)) {
                let __xar_m = parse_resp_len_range(s, lstart, hi, (prefix == 42));
                if false {
                    resp_scan_done()
                } else if false {
                    if ((prefix == 42) && (cnt == -1)) {
                        let rem1 = al_wrap((rem - 1));
                        if (rem1 <= 0) {
                            resp_scan_done()
                        } else {
                            make_respscan(0, rem1, 0, None, 0, None)
                        }
                    } else if ((cnt < 0) || (cnt > 65536)) {
                        resp_scan_done()
                    } else {
                        let rem1 = al_wrap((al_wrap((rem - 1)) + cnt));
                        if ((rem1 <= 0) || (rem1 > 16842768)) {
                            resp_scan_done()
                        } else {
                            make_respscan(0, rem1, 0, None, 0, None)
                        }
                    }
                } else {
                    None
                }
            } else if ((prefix == 37) || (prefix == 124)) {
                let __xar_m = parse_resp_len_range(s, lstart, hi, None);
                if false {
                    resp_scan_done()
                } else if false {
                    if ((cnt < 0) || (cnt > 65536)) {
                        resp_scan_done()
                    } else {
                        let rem1 = al_wrap(((if (prefix == 37) { al_wrap((rem - 1)) } else { rem }) + al_wrap((cnt << 1))));
                        if ((rem1 <= 0) || (rem1 > 16842768)) {
                            resp_scan_done()
                        } else {
                            make_respscan(0, rem1, 0, None, 0, None)
                        }
                    }
                } else {
                    None
                }
            } else if ((prefix == 43) ||
                (prefix == 45) ||
                (prefix == 58) ||
                (prefix == 95) ||
                (prefix == 35) ||
                (prefix == 44) ||
                (prefix == 40)) {
                let rem1 = al_wrap((rem - 1));
                if (rem1 <= 0) {
                    resp_scan_done()
                } else {
                    make_respscan(0, rem1, 0, None, 0, None)
                }
            } else {
                resp_scan_done()
            }
        }
    }

    /// Incrementally scan newly arrived chunk[pos..n) in O(|chunk|), skipping bulk payloads in O(1).
    // local
    fn resp_scan_chunk(sc: RespScan, chunk: String, pos: i64, n: i64) -> RespScan {
        if ((!(respscan_status(sc) == 0)) || (pos >= n)) {
            sc
        } else if (respscan_skip(sc) > 0) {
            let avail = al_wrap((n - pos));
            let sk = respscan_skip(sc);
            if (avail < sk) {
                respscan_with_skip(sc, al_wrap((sk - avail)))
            } else {
                let rem1 = al_wrap((respscan_rem(sc) - 1));
                if (rem1 <= 0) {
                    resp_scan_done()
                } else {
                    resp_scan_chunk(make_respscan(0, rem1, 0, None, 0, None), chunk, al_wrap((pos + sk)), n)
                }
            }
        } else if (al_truthy(&(respscan_prev_cr(sc))) && (al_at(chunk, pos) == 10)) {
            let raw = join_chunks(respscan_line_chunks(sc));
            let rlen = raw.len();
            let sc1 = resp_scan_line_range(raw, 0, (if (rlen > 0) { al_wrap((rlen - 1)) } else { 0 }), respscan_rem(sc));
            resp_scan_chunk(sc1, chunk, al_wrap((pos + 1)), n)
        } else {
            let lf = bytes_find_byte(chunk, pos, 10);
            let lcs = respscan_line_chunks(sc);
            let llen = respscan_line_len(sc);
            if (lf < 0) {
                let nl = al_wrap((llen + al_wrap((n - pos))));
                if (nl > 65538) {
                    resp_scan_done()
                } else {
                    let seg = if (pos == 0) {
                        chunk
                    } else {
                        (&chunk[pos..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                    };
                    make_respscan(0, respscan_rem(sc), 0, cons(seg, lcs), nl, (al_at(chunk, al_wrap((n - 1))) == 13))
                }
            } else if ((lf > pos) && (al_at(chunk, al_wrap((lf - 1))) == 13)) {
                let sc1 = if lcs.is_none() {
                    resp_scan_line_range(chunk, pos, al_wrap((lf - 1)), respscan_rem(sc))
                } else {
                    {
                        let line = join_chunks(cons(
                            (&chunk[pos..al_wrap((lf - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                            lcs
                        ));
                        resp_scan_line_range(line, 0, line.len(), respscan_rem(sc))
                    }
                };
                resp_scan_chunk(sc1, chunk, al_wrap((lf + 1)), n)
            } else {
                let nl = al_wrap((llen + al_wrap((al_wrap((lf + 1)) - pos))));
                if (nl > 65538) {
                    resp_scan_done()
                } else {
                    resp_scan_chunk(make_respscan(
                        0,
                        respscan_rem(sc),
                        0,
                        cons(
                            (&chunk[pos..al_wrap((lf + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                            lcs
                        ),
                        nl,
                        None
                    ), chunk, al_wrap((lf + 1)), n)
                }
            }
        }
    }

    /// Read one socket chunk into chunks before deadline, advancing RespScan and continuing resp-fill.
    // local
    // !caps: !io
    fn resp_fill_read(fd: i64, chunks: Vec<String>, total: i64, sc: RespScan, deadline: i64, blocking: bool) -> Result<(RespVal, (String, i64)), String> {
        let tmo = (if al_truthy(&(blocking)) { remaining_ms(deadline) } else { 0 });
        let rem_cap = al_wrap((16842768 - total));
        let sk = respscan_skip(sc);
        let rem_exact = (if ((sk > 0) && (respscan_rem(sc) == 1)) { sk } else { rem_cap });
        let want0 = (if (rem_exact < rem_cap) { rem_exact } else { rem_cap });
        let want = (if (want0 > 65536) { 65536 } else { (if (want0 < 1) { 1 } else { want0 }) });
        if (al_truthy(&(blocking)) && (tmo <= 0)) {
            err("io: Redis request deadline exceeded")
        } else {
            let chunk = net::acr_tcp_read_opt(fd, want, tmo);
            if chunk.is_none() {
                if al_truthy(&(blocking)) {
                    err("io: TCP read timeout or error")
                } else {
                    resp_fill_read(fd, chunks, total, sc, deadline, true)
                }
            } else if (chunk.len() == 0) {
                let joined = join_chunks(chunks);
                let __xar_m = resp_decode_at(joined, 0);
                if false {
                    ok(cons(head(p), cons(joined, tail(p))))
                } else if false {
                    if al_truthy(&(err_incomplete_p(e))) {
                        err("io: unexpected EOF from Redis server")
                    } else {
                        err(e)
                    }
                } else {
                    None
                }
            } else {
                let cn = chunk.len();
                let sc1 = resp_scan_chunk(sc, chunk, 0, cn);
                resp_fill(fd, cons(chunk, chunks), al_wrap((total + cn)), sc1, deadline, None)
            }
        }
    }

    /// Self-tail-recursive RESP read/decode loop: accumulates trickled chunks without intermediate copies
    /// or re-parses, joining and invoking resp-decode-at once when RespScan marks the frame complete (O(N)).
    /// On an incomplete decode after a scanner stop, forces a blocking socket read via resp-fill-read so
    /// the loop can never spin without I/O progress or bypass deadline.
    // local
    // !caps: !io
    fn resp_fill(fd: i64, chunks: Vec<String>, total: i64, sc: RespScan, deadline: i64, blocking: bool) -> Result<(RespVal, (String, i64)), String> {
        if ((!(respscan_status(sc) == 0)) || (total >= 16842768)) {
            let joined = join_chunks(chunks);
            let __xar_m = resp_decode_at(joined, 0);
            if false {
                ok(cons(head(p), cons(joined, tail(p))))
            } else if false {
                if al_truthy(&(err_incomplete_p(e))) {
                    if (total >= 16842768) {
                        err("limit: RESP frame buffer exceeded 16 MiB")
                    } else {
                        let sc2 = resp_scan_chunk(make_respscan(0, 1, 0, None, 0, None), joined, 0, total);
                        resp_fill_read(fd, vec![joined], total, sc2, deadline, true)
                    }
                } else {
                    err(e)
                }
            } else {
                None
            }
        } else {
            resp_fill_read(fd, chunks, total, sc, deadline, blocking)
        }
    }

    /// Read one complete RESP frame at cursor cur (buffer . offset). Frames already buffered decode in
    /// place without copying; otherwise the unread tail is compacted once and more bytes are read.
    // local
    // !caps: !io
    fn read_one_resp(fd: i64, cur: (String, i64), deadline: i64) -> Result<(RespVal, (String, i64)), String> {
        let buf = cur.0;
        let pos = cur.1;
        let __xar_m = resp_decode_at(buf, pos);
        if false {
            ok(cons(head(p), cons(buf, tail(p))))
        } else if false {
            if al_truthy(&(err_incomplete_p(e))) {
                let rest = if (pos == 0) {
                    buf
                } else {
                    (&buf[pos..buf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                };
                let rlen = rest.len();
                let sc0 = resp_scan_chunk(make_respscan(0, 1, 0, None, 0, None), rest, 0, rlen);
                resp_fill(fd, (if (rlen == 0) { None } else { vec![rest] }), rlen, sc0, deadline, true)
            } else {
                err(e)
            }
        } else {
            None
        }
    }

    /// Read the reply to one command, skipping (at most RESP-MAX-PUSH-SKIP) out-of-band RESP3 Push frames
    /// so unsolicited pushes never shift command/reply correlation.
    // local
    // !caps: !io
    fn read_reply(fd: i64, cur: (String, i64), deadline: i64, skipped: i64) -> Result<(RespVal, (String, i64)), String> {
        let __xar_m = read_one_resp(fd, cur, deadline);
        if false {
            err(e)
        } else if false {
            match head(p) {
                acr_redis::RespVal::RespPush(_) => {
                    if (skipped >= 4096) {
                        err("limit: too many out-of-band RESP3 push frames")
                    } else {
                        read_reply(fd, tail(p), deadline, al_wrap((skipped + 1)))
                    }
                }
                _ => {
                    ok(p)
                }
            }
        } else {
            None
        }
    }

    /// Read rem consecutive command replies for a pipelined batch, returning the replies and the cursor.
    // local
    // !caps: !io
    fn read_n_resps(fd: i64, cur: (String, i64), deadline: i64, rem: i64, acc: Vec<RespVal>) -> Result<(Vec<RespVal>, (String, i64)), String> {
        if (rem == 0) {
            ok(cons(reverse(acc), cur))
        } else {
            let __xar_m = read_reply(fd, cur, deadline, 0);
            if false {
                err(e)
            } else if false {
                read_n_resps(fd, tail(p), deadline, al_wrap((rem - 1)), cons(head(p), acc))
            } else {
                None
            }
        }
    }

    /// Compact a cursor to its unread tail, copying at most once per request.
    // local
    fn cur_rest(cur: (String, i64)) -> String {
        let buf = cur.0;
        let pos = cur.1;
        if (pos == 0) {
            buf
        } else if (pos >= buf.len()) {
            ""
        } else {
            (&buf[pos..buf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }

    /// Reject an empty Redis command locally (Redis does not reply to *0, which would otherwise stall
    /// until timeout), without capping argument count or argument size below what Redis accepts.
    // local
    fn validate_cmd_args(args: Vec<String>) -> Option<String> {
        if args.is_none() {
            "protocol: empty Redis command"
        } else {
            None
        }
    }

    /// Reject any empty command inside a pipelined batch so reply framing stays aligned with cmds.
    // local
    fn validate_pipeline_cmds(cmds: Vec<Vec<String>>) -> Option<String> {
        if cmds.is_none() {
            None
        } else if head(cmds).is_none() {
            "protocol: empty Redis command"
        } else {
            validate_pipeline_cmds(tail(cmds))
        }
    }

    /// Encode a list of Redis commands into one contiguous pipelined byte buffer in a single pass.
    // local
    fn encode_pipeline(cmds: Vec<Vec<String>>, acc: Vec<String>) -> String {
        if cmds.is_none() {
            bytes_concat(reverse(acc))
        } else {
            let args = head(cmds);
            encode_pipeline(tail(cmds), push_cmd_args(args, cons("\r\n", cons(int_str(args.len()), cons("*", acc)))))
        }
    }

    /// Tail-recursive Wave-T9A connection actor owning the TCP socket fd and leftover read buffer.
    /// Each request runs against one monotonic deadline of timeout-ms covering its write and all reads.
    // local
    // !caps: (!io !actors)
    fn redis_conn_loop(fd: i64, buf: String, timeout_ms: i64, closed: bool) -> Symbol {
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            acr_redis::RedisConnMsg::RConnCmd(reply, ref__2, args) => {
                let verr = validate_cmd_args(args);
                if al_truthy(&(closed)) {
                    send(reply, acr_redis::RedisConnReply::RConnValReply(ref__2, err("io: connection closed")));
                    redis_conn_loop(fd, buf, timeout_ms, true)
                } else if (!verr.is_none()) {
                    send(reply, acr_redis::RedisConnReply::RConnValReply(ref__2, err(verr)));
                    redis_conn_loop(fd, buf, timeout_ms, None)
                } else {
                    let wire = resp_encode_cmd(args);
                    let deadline = deadline_after(timeout_ms);
                    if (!(al_truthy(&(tcp_write_all(fd, wire, deadline))))) {
                        net::acr_tcp_close(fd);
                        send(reply, acr_redis::RedisConnReply::RConnValReply(ref__2, err("io: TCP write failed")));
                        redis_conn_loop(fd, "", timeout_ms, true)
                    } else {
                        let __xar_m = read_reply(fd, cons(buf, 0), deadline, 0);
                        if false {
                            send(reply, acr_redis::RedisConnReply::RConnValReply(ref__2, ok(head(p))));
                            redis_conn_loop(fd, cur_rest(tail(p)), timeout_ms, None)
                        } else if false {
                            net::acr_tcp_close(fd);
                            send(reply, acr_redis::RedisConnReply::RConnValReply(ref__2, err(e)));
                            redis_conn_loop(fd, "", timeout_ms, true)
                        } else {
                            None
                        }
                    }
                }
            }
            acr_redis::RedisConnMsg::RConnPipeline(reply, ref__2, cmds) => {
                let verr = (if cmds.is_none() { None } else { validate_pipeline_cmds(cmds) });
                if al_truthy(&(closed)) {
                    send(reply, acr_redis::RedisConnReply::RConnPipeReply(ref__2, err("io: connection closed")));
                    redis_conn_loop(fd, buf, timeout_ms, true)
                } else if cmds.is_none() {
                    send(reply, acr_redis::RedisConnReply::RConnPipeReply(ref__2, ok(None)));
                    redis_conn_loop(fd, buf, timeout_ms, None)
                } else if (!verr.is_none()) {
                    send(reply, acr_redis::RedisConnReply::RConnPipeReply(ref__2, err(verr)));
                    redis_conn_loop(fd, buf, timeout_ms, None)
                } else {
                    let wire = encode_pipeline(cmds, None);
                    let deadline = deadline_after(timeout_ms);
                    if (!(al_truthy(&(tcp_write_all(fd, wire, deadline))))) {
                        net::acr_tcp_close(fd);
                        send(reply, acr_redis::RedisConnReply::RConnPipeReply(ref__2, err("io: TCP pipeline write failed")));
                        redis_conn_loop(fd, "", timeout_ms, true)
                    } else {
                        let __xar_m = read_n_resps(fd, cons(buf, 0), deadline, cmds.len(), None);
                        if false {
                            send(reply, acr_redis::RedisConnReply::RConnPipeReply(ref__2, ok(head(p))));
                            redis_conn_loop(fd, cur_rest(tail(p)), timeout_ms, None)
                        } else if false {
                            net::acr_tcp_close(fd);
                            send(reply, acr_redis::RedisConnReply::RConnPipeReply(ref__2, err(e)));
                            redis_conn_loop(fd, "", timeout_ms, true)
                        } else {
                            None
                        }
                    }
                }
            }
            acr_redis::RedisConnMsg::RConnClose(reply, ref__2) => {
                if (!al_truthy(&(closed))) {
                    net::acr_tcp_close(fd);
                }
                send(reply, acr_redis::RedisConnReply::RConnCloseReply(ref__2, true));
                sym("closed")
            }
            acr_redis::RedisConnMsg::RConnShutdown => {
                if (!al_truthy(&(closed))) {
                    net::acr_tcp_close(fd);
                }
                sym("closed")
            }
        }
    }

    /// Open a non-blocking ACR TCP connection to a Redis server at host:port and spawn its actor.
    /// timeout-ms (1..REDIS-MAX-TIMEOUT-MS) bounds the connect and every later request end to end.
    // !caps: (!io !actors)
    pub fn redis_connect(host: String, port: i64, timeout_ms: i64) -> Result<RedisConn, String> {
        if ((timeout_ms < 1) || (timeout_ms > 3600000)) {
            err("io: Redis timeout-ms must be in 1..3600000")
        } else {
            let fd = net::acr_tcp_connect_opt(host, port, timeout_ms);
            if fd.is_none() {
                err("io: failed to connect to Redis server")
            } else {
                let actor = spawn(
                    (|| {
                        redis_conn_loop(fd, "", timeout_ms, None)
                    }),
                    None
                );
                ok(make_redisconn(actor, timeout_ms))
            }
        }
    }

    /// Caller-side reply wait: the actor's own request deadline plus queueing and scheduling slack.
    // local
    fn reply_wait_ms(conn: RedisConn) -> i64 {
        al_wrap((al_wrap((2 * redisconn_timeout_ms(conn))) + 1000))
    }

    /// Discard stale connection replies left by earlier timed-out requests of this (synchronous) caller.
    // local
    // !caps: !actors
    fn drain_conn_replies() -> bool {
        let got = {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_redis::RedisConnReply::RConnValReply(_, _) => {
                            true
                        }
                        acr_redis::RedisConnReply::RConnPipeReply(_, _) => {
                            true
                        }
                        acr_redis::RedisConnReply::RConnCloseReply(_, _) => {
                            true
                        }
                    }
                }
            }
        };
        if al_truthy(&(got)) {
            drain_conn_replies()
        } else {
            true
        }
    }

    /// Await RConnValReply matching ref from actor up to rem ms, probing actor liveness on exponential slices.
    // local
    // !caps: !actors
    fn await_rconn_val(actor: Pid<RedisConnMsg>, ref_: i64, slice: i64, rem: i64, dead_val: Result<RespVal, String>, timeout_val: Result<RespVal, String>) -> Result<RespVal, String> {
        let w = (if (rem <= 0) { 0 } else { (if (rem < slice) { rem } else { slice }) });
        let got = {
            let __xar_msg = recv_timeout(w); // recv-match
            match __xar_msg {
                None => {
                    cons(None, timeout_val)
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_redis::RedisConnReply::RConnValReply(r, val) if (r == ref_) => {
                            cons(true, val)
                        }
                        _ => None
                    }
                }
            }
        };
        if al_truthy(&(head(got))) {
            tail(got)
        } else if (al_wrap((rem - w)) <= 0) {
            timeout_val
        } else if al_truthy(&(__acr_rt_pid_alive(actor))) {
            await_rconn_val(actor, ref_, (if (slice < 250) { al_wrap((slice * 2)) } else { 250 }), al_wrap((rem - w)), dead_val, timeout_val)
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    dead_val
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_redis::RedisConnReply::RConnValReply(r, val) if (r == ref_) => {
                            val
                        }
                        _ => None
                    }
                }
            }
        }
    }

    /// Await RConnPipeReply matching ref from actor up to rem ms, probing actor liveness on exponential slices.
    // local
    // !caps: !actors
    fn await_rconn_pipe(actor: Pid<RedisConnMsg>, ref_: i64, slice: i64, rem: i64, dead_val: Result<Vec<RespVal>, String>, timeout_val: Result<Vec<RespVal>, String>) -> Result<Vec<RespVal>, String> {
        let w = (if (rem <= 0) { 0 } else { (if (rem < slice) { rem } else { slice }) });
        let got = {
            let __xar_msg = recv_timeout(w); // recv-match
            match __xar_msg {
                None => {
                    cons(None, timeout_val)
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_redis::RedisConnReply::RConnPipeReply(r, val) if (r == ref_) => {
                            cons(true, val)
                        }
                        _ => None
                    }
                }
            }
        };
        if al_truthy(&(head(got))) {
            tail(got)
        } else if (al_wrap((rem - w)) <= 0) {
            timeout_val
        } else if al_truthy(&(__acr_rt_pid_alive(actor))) {
            await_rconn_pipe(actor, ref_, (if (slice < 250) { al_wrap((slice * 2)) } else { 250 }), al_wrap((rem - w)), dead_val, timeout_val)
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    dead_val
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_redis::RedisConnReply::RConnPipeReply(r, val) if (r == ref_) => {
                            val
                        }
                        _ => None
                    }
                }
            }
        }
    }

    /// Emit a synchronous Redis connection-actor RPC: fast-fail if dead, drain stale replies, send req,
    /// and await matching ref via sliced liveness probing (zero leaked monitors).
    // macro
    pub fn conn_rpc(conn: Val, req_ctor: Val, req_args: Val, await_fn: Val, dead_val: Val, timeout_val: Val) -> Val {
        vec![
            sym("let"),
            vec![vec![sym("actor"), vec![sym("redisconn-actor"), conn]]],
            vec![
                sym("if"),
                vec![sym("not"), vec![sym("__acr_rt_pid_alive"), sym("actor")]],
                dead_val,
                vec![
                    sym("progn"),
                    vec![sym("drain-conn-replies")],
                    vec![
                        sym("let"),
                        vec![vec![sym("ref"), vec![sym("fresh-ref")]], vec![sym("wait"), vec![sym("reply-wait-ms"), conn]]],
                        vec![sym("send"), sym("actor"), cons(req_ctor, cons(vec![sym("self")], cons(sym("ref"), req_args)))],
                        vec![await_fn, sym("actor"), sym("ref"), 25, sym("wait"), dead_val, timeout_val]
                    ]
                ]
            ]
        ]
    }

    /// Run a Redis command and match its RespVal against clauses, mapping RespError/RespBlobError/unexpected to Err.
    // macro
    pub fn redis_cmd_match(conn: Val, cmd_expr: Val, cmd_name: Val, clauses: Val) -> Val {
        vec![
            sym("let-ok"),
            vec![vec![sym("__v"), vec![sym("redis-cmd"), conn, cmd_expr]]],
            cons(
                sym("match"),
                cons(
                    sym("__v"),
                    append(
                        clauses,
                        vec![
                            vec![vec![sym("resperror"), sym("__msg")], vec![sym("err"), sym("__msg")]],
                            vec![vec![sym("respbloberror"), sym("__msg")], vec![sym("err"), sym("__msg")]],
                            vec![sym("_"), vec![sym("err"), concat("protocol: unexpected RESP type for ", cmd_name)]]
                        ]
                    )
                )
            )
        ]
    }

    /// Execute a raw Redis command (list of argument strings) and return the decoded RespVal.
    // !caps: (!io !actors)
    pub fn redis_cmd(conn: RedisConn, args: Vec<String>) -> Result<RespVal, String> {
        conn_rpc(conn, rconncmd, args(), await_rconn_val, err("io: connection closed"), err("io: redis-cmd actor reply timeout"))
    }

    /// Execute GET key, returning (Ok nil) on RESP null, (Ok val) on string, or (Err msg).
    // !caps: (!io !actors)
    pub fn redis_get(conn: RedisConn, key: String) -> Result<Option<String>, String> {
        redis_cmd_match(conn, vec!["GET", key], "GET", acr_redis::RespVal::RespNull(ok(None)), acr_redis::RespVal::RespBulk(s)(ok(s)), acr_redis::RespVal::RespSimple(s)(ok(s)))
    }

    /// Execute SET key val, returning (Ok t) on success or (Err msg) on error.
    // !caps: (!io !actors)
    pub fn redis_set(conn: RedisConn, key: String, val: String) -> Result<bool, String> {
        redis_cmd_match(conn, vec!["SET", key, val], "SET", acr_redis::RespVal::RespSimple(s)((if (s == "OK") { ok(true) } else { err(s) })), acr_redis::RespVal::RespBulk(s)((if (s == "OK") { ok(true) } else { err(s) })))
    }

    /// Execute DEL key, returning the integer count of removed keys.
    // !caps: (!io !actors)
    pub fn redis_del(conn: RedisConn, key: String) -> Result<i64, String> {
        redis_cmd_match(conn, vec!["DEL", key], "DEL", acr_redis::RespVal::RespInt(n)(ok(n)))
    }

    /// Execute INCR key, returning the incremented integer value.
    // !caps: (!io !actors)
    pub fn redis_incr(conn: RedisConn, key: String) -> Result<i64, String> {
        redis_cmd_match(conn, vec!["INCR", key], "INCR", acr_redis::RespVal::RespInt(n)(ok(n)))
    }

    /// Send a batch of Redis commands in a single TCP write and return all RespVal replies in order.
    // !caps: (!io !actors)
    pub fn redis_pipeline(conn: RedisConn, cmds: Vec<Vec<String>>) -> Result<Vec<RespVal>, String> {
        conn_rpc(conn, rconnpipeline, cmds(), await_rconn_pipe, err("io: connection closed"), err("io: redis-pipeline actor reply timeout"))
    }

    /// Close the underlying Redis TCP connection, stop its connection actor, and consume its DOWN so
    /// subsequent operations observe the closed actor immediately with zero stale mail.
    // !caps: (!io !actors)
    pub fn redis_close(conn: RedisConn) -> bool {
        let actor = redisconn_actor(conn);
        if (!al_truthy(&(__acr_rt_pid_alive(actor)))) {
            None
        } else {
            drain_conn_replies();
            let ref__2 = fresh_ref();
            let wait = reply_wait_ms(conn);
            monitor(actor);
            send(actor, acr_redis::RedisConnMsg::RConnClose(self_(), ref__2));
            let __xar_msg = recv_timeout(wait); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if (matches!(__xar_m, acr_redis::RedisConnReply::RConnCloseReply(..)) &&
                        (|r, ok| (r == ref__2))(__xar_m.ref_, __xar_m.ok)) {
                        let r = __xar_m.ref_;
                        let ok = __xar_m.ok;
                        {
                            let __xar_msg_2 = recv_timeout(2000); // recv-match
                            match __xar_msg_2 {
                                None => {
                                    None;
                                }
                                Some(__xar_m_2) => {
                                    if ((is_pair(__xar_m_2) && (head(__xar_m_2) == sym("down")) && (is_pair(tail(__xar_m_2)) && (is_pair(tail(tail(__xar_m_2))) && tail(tail(tail(__xar_m_2))).is_none()))) &&
                                        (|p| (p == actor))(head(tail(__xar_m_2)))) {
                                        let p = head(tail(__xar_m_2));
                                        true;
                                    }
                                }
                            }
                        }
                        ok
                    } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| (p == actor))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        None
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// Static pool configuration used by background connector actors.
    pub struct PoolCfg {
        pub host: String,
        pub port: i64,
        pub timeout_ms: i64,
        pub size: i64,
    }

    pub fn make_poolcfg(host: String, port: i64, timeout_ms: i64, size: i64) -> PoolCfg {
        PoolCfg { host, port, timeout_ms, size }
    }

    /// Queued pool checkout request: the caller pid and its per-request correlation ref.
    pub struct PoolWaiter {
        pub reply: Pid<RedisPoolReply>,
        pub ref_: i64,
    }

    pub fn make_poolwaiter(reply: Pid<RedisPoolReply>, ref_: i64) -> PoolWaiter {
        PoolWaiter { reply, ref_ }
    }

    /// Active lease: the monitored caller holding conn under checkout ref.
    pub struct PoolLease {
        pub holder: Pid<RedisPoolReply>,
        pub ref_: i64,
        pub conn: RedisConn,
    }

    pub fn make_poollease(holder: Pid<RedisPoolReply>, ref_: i64, conn: RedisConn) -> PoolLease {
        PoolLease { holder, ref_, conn }
    }

    /// Pool manager state. open counts idle + leased + pending connects and never exceeds the pool size;
    /// waiters are newest-first; mons lists callers already monitored for crash cleanup.
    pub struct PoolSt {
        pub idle: Vec<RedisConn>,
        pub waiters: Vec<PoolWaiter>,
        pub leases: Vec<PoolLease>,
        pub open: i64,
        pub pending: i64,
        pub mons: Vec<Pid<RedisPoolReply>>,
        pub stopping: bool,
    }

    pub fn make_poolst(idle: Vec<RedisConn>, waiters: Vec<PoolWaiter>, leases: Vec<PoolLease>, open: i64, pending: i64, mons: Vec<Pid<RedisPoolReply>>, stopping: bool) -> PoolSt {
        PoolSt { idle, waiters, leases, open, pending, mons, stopping }
    }

    /// Ask a connection actor to close its socket and exit without waiting (never blocks the pool loop).
    // local
    // !caps: !actors
    fn shutdown_conn(c: RedisConn) -> bool {
        send(redisconn_actor(c), acr_redis::RedisConnMsg::RConnShutdown);
        true
    }

    /// Shut down every RedisConn in a list without waiting.
    // local
    // !caps: !actors
    fn shutdown_conn_list(xs: Vec<RedisConn>) -> bool {
        if xs.is_none() {
            true
        } else {
            shutdown_conn(head(xs));
            shutdown_conn_list(tail(xs))
        }
    }

    /// Open count Redis connections upfront for a pool, shutting down partial connections on failure.
    // local
    // !caps: (!io !actors)
    fn open_pool_conns(host: String, port: i64, timeout_ms: i64, rem: i64, acc: Vec<RedisConn>) -> Result<Vec<RedisConn>, String> {
        if (rem <= 0) {
            ok(reverse(acc))
        } else {
            let __xar_m = redis_connect(host, port, timeout_ms);
            if false {
                open_pool_conns(host, port, timeout_ms, al_wrap((rem - 1)), cons(c, acc))
            } else if false {
                shutdown_conn_list(acc);
                err(e)
            } else {
                None
            }
        }
    }

    /// Return t iff connections a and b share the same connection actor.
    // local
    fn same_conn_p(a: RedisConn, b: RedisConn) -> bool {
        (redisconn_actor(a) == redisconn_actor(b))
    }

    /// Return t iff pid p appears in xs.
    // local
    fn pid_member_p(xs: Vec<Pid<RedisPoolReply>>, p: Pid<RedisPoolReply>) -> bool {
        if xs.is_none() {
            None
        } else if (head(xs) == p) {
            true
        } else {
            pid_member_p(tail(xs), p)
        }
    }

    /// Remove every occurrence of pid p from xs.
    // local
    fn pid_remove(xs: Vec<Pid<RedisPoolReply>>, p: Pid<RedisPoolReply>, acc: Vec<Pid<RedisPoolReply>>) -> Vec<Pid<RedisPoolReply>> {
        if xs.is_none() {
            reverse(acc)
        } else if (head(xs) == p) {
            pid_remove(tail(xs), p, acc)
        } else {
            pid_remove(tail(xs), p, cons(head(xs), acc))
        }
    }

    /// Find the lease holding conn, or nil when conn is not currently leased (stale or duplicate return).
    // local
    fn find_lease_conn(ls: Vec<PoolLease>, conn: RedisConn) -> Option<PoolLease> {
        if ls.is_none() {
            None
        } else if al_truthy(&(same_conn_p(poollease_conn(head(ls)), conn))) {
            head(ls)
        } else {
            find_lease_conn(tail(ls), conn)
        }
    }

    /// Remove the lease holding conn.
    // local
    fn remove_lease_conn(ls: Vec<PoolLease>, conn: RedisConn, acc: Vec<PoolLease>) -> Vec<PoolLease> {
        if ls.is_none() {
            reverse(acc)
        } else if al_truthy(&(same_conn_p(poollease_conn(head(ls)), conn))) {
            remove_lease_conn(tail(ls), conn, acc)
        } else {
            remove_lease_conn(tail(ls), conn, cons(head(ls), acc))
        }
    }

    /// Find the lease granted to holder under checkout ref, or nil.
    // local
    fn find_lease_ref(ls: Vec<PoolLease>, holder: Pid<RedisPoolReply>, ref_: i64) -> Option<PoolLease> {
        if ls.is_none() {
            None
        } else if ((poollease_ref(head(ls)) == ref_) && (poollease_holder(head(ls)) == holder)) {
            head(ls)
        } else {
            find_lease_ref(tail(ls), holder, ref_)
        }
    }

    /// Return t iff a waiter (reply, ref) is queued.
    // local
    fn waiter_member_p(ws: Vec<PoolWaiter>, reply: Pid<RedisPoolReply>, ref_: i64) -> bool {
        if ws.is_none() {
            None
        } else if ((poolwaiter_ref(head(ws)) == ref_) && (poolwaiter_reply(head(ws)) == reply)) {
            true
        } else {
            waiter_member_p(tail(ws), reply, ref_)
        }
    }

    /// Remove the queued waiter (reply, ref), preserving queue order.
    // local
    fn waiter_remove(ws: Vec<PoolWaiter>, reply: Pid<RedisPoolReply>, ref_: i64, acc: Vec<PoolWaiter>) -> Vec<PoolWaiter> {
        if ws.is_none() {
            reverse(acc)
        } else if ((poolwaiter_ref(head(ws)) == ref_) && (poolwaiter_reply(head(ws)) == reply)) {
            waiter_remove(tail(ws), reply, ref_, acc)
        } else {
            waiter_remove(tail(ws), reply, ref_, cons(head(ws), acc))
        }
    }

    /// Remove every queued waiter belonging to caller p (used when p exits).
    // local
    fn waiters_without(ws: Vec<PoolWaiter>, p: Pid<RedisPoolReply>, acc: Vec<PoolWaiter>) -> Vec<PoolWaiter> {
        if ws.is_none() {
            reverse(acc)
        } else if (poolwaiter_reply(head(ws)) == p) {
            waiters_without(tail(ws), p, acc)
        } else {
            waiters_without(tail(ws), p, cons(head(ws), acc))
        }
    }

    /// Split leases into those held by p (shut down, returning the count) and the rest.
    // local
    // !caps: !actors
    fn reap_holder(ls: Vec<PoolLease>, p: Pid<RedisPoolReply>, keep: Vec<PoolLease>, n: i64) -> (Vec<PoolLease>, i64) {
        if ls.is_none() {
            cons(reverse(keep), n)
        } else if (poollease_holder(head(ls)) == p) {
            shutdown_conn(poollease_conn(head(ls)));
            reap_holder(tail(ls), p, keep, al_wrap((n + 1)))
        } else {
            reap_holder(tail(ls), p, cons(head(ls), keep), n)
        }
    }

    /// Notify all queued checkout waiters (oldest first) of failure why.
    // local
    // !caps: !actors
    fn fail_waiters(ws: Vec<PoolWaiter>, why: String) -> bool {
        if ws.is_none() {
            true
        } else {
            let w = head(ws);
            send(poolwaiter_reply(w), acr_redis::RedisPoolReply::RPoolConnReply(poolwaiter_ref(w), err(why)));
            fail_waiters(tail(ws), why)
        }
    }

    /// Lease conn to waiter w and record the lease.
    // local
    // !caps: !actors
    fn pool_grant(st: PoolSt, w: PoolWaiter, conn: RedisConn) -> PoolSt {
        send(poolwaiter_reply(w), acr_redis::RedisPoolReply::RPoolConnReply(poolwaiter_ref(w), ok(conn)));
        poolst_with_leases(
            st,
            cons(make_poollease(poolwaiter_reply(w), poolwaiter_ref(w), conn), poolst_leases(st))
        )
    }

    /// Return a healthy unleased conn to service: shut it down while stopping, hand it to the oldest
    /// waiter, or park it idle.
    // local
    // !caps: !actors
    fn pool_release(st: PoolSt, conn: RedisConn) -> PoolSt {
        if al_truthy(&(poolst_stopping(st))) {
            shutdown_conn(conn);
            poolst_with_open(st, al_wrap((poolst_open(st) - 1)))
        } else if (!poolst_waiters(st).is_none()) {
            let rev = reverse(poolst_waiters(st));
            pool_grant(poolst_with_waiters(st, reverse(tail(rev))), head(rev), conn)
        } else {
            poolst_with_idle(st, cons(conn, poolst_idle(st)))
        }
    }

    /// Start background connects (off the pool loop) while waiters outnumber in-flight connects and
    /// open capacity remains, so a transient failure never permanently shrinks the pool.
    // local
    // !caps: (!io !actors)
    fn pool_ensure_connects(cfg: PoolCfg, st: PoolSt, pself: Pid<RedisPoolMsg>) -> PoolSt {
        if ((!al_truthy(&(poolst_stopping(st)))) &&
            (poolst_pending(st) < poolst_waiters(st).len()) &&
            (poolst_open(st) < poolcfg_size(cfg))) {
            let host = poolcfg_host(cfg);
            let port = poolcfg_port(cfg);
            let tmo = poolcfg_timeout_ms(cfg);
            spawn(
                (|| {
                    send(pself, acr_redis::RedisPoolMsg::RPoolConnected(redis_connect(host, port, tmo)))
                }),
                None
            );
            pool_ensure_connects(cfg, poolst_with_open(
                poolst_with_pending(st, al_wrap((poolst_pending(st) + 1))),
                al_wrap((poolst_open(st) + 1))
            ), pself)
        } else {
            st
        }
    }

    /// Monitor caller p once so its leases and queued waiters are reclaimed if it exits.
    // local
    // !caps: !actors
    fn pool_monitor(st: PoolSt, p: Pid<RedisPoolReply>) -> PoolSt {
        if al_truthy(&(pid_member_p(poolst_mons(st), p))) {
            st
        } else {
            monitor(p);
            poolst_with_mons(st, cons(p, poolst_mons(st)))
        }
    }

    /// Snapshot pool accounting for redis-pool-stats.
    // local
    fn pool_stats_of(st: PoolSt) -> RedisPoolStats {
        make_redispoolstats(
            poolst_idle(st).len(),
            poolst_leases(st).len(),
            poolst_open(st),
            poolst_waiters(st).len(),
            poolst_pending(st),
            poolst_stopping(st)
        )
    }

    /// Handle a checkout: refuse while stopping, lease an idle conn, or queue and connect lazily.
    // local
    // !caps: (!io !actors)
    fn pool_on_checkout(cfg: PoolCfg, st: PoolSt, pself: Pid<RedisPoolMsg>, reply: Pid<RedisPoolReply>, ref_: i64) -> PoolSt {
        if al_truthy(&(poolst_stopping(st))) {
            send(reply, acr_redis::RedisPoolReply::RPoolConnReply(ref_, err("pool: stopped")));
            st
        } else {
            let st1 = pool_monitor(st, reply);
            let w = make_poolwaiter(reply, ref_);
            if (!poolst_idle(st1).is_none()) {
                pool_grant(poolst_with_idle(st1, tail(poolst_idle(st1))), w, head(poolst_idle(st1)))
            } else {
                pool_ensure_connects(cfg, poolst_with_waiters(st1, cons(w, poolst_waiters(st1))), pself)
            }
        }
    }

    /// Handle a background connect result; on failure with nothing left to serve waiters, fail them.
    // local
    // !caps: (!io !actors)
    fn pool_on_connected(cfg: PoolCfg, st: PoolSt, pself: Pid<RedisPoolMsg>, res: Result<RedisConn, String>) -> PoolSt {
        let st1 = poolst_with_pending(st, al_wrap((poolst_pending(st) - 1)));
        let __xar_m = res;
        if false {
            pool_ensure_connects(cfg, pool_release(st1, c), pself)
        } else if false {
            let st2 = poolst_with_open(st1, al_wrap((poolst_open(st1) - 1)));
            if (poolst_leases(st2).is_none() && (poolst_pending(st2) == 0)) {
                fail_waiters(reverse(poolst_waiters(st2)), concat("pool: reconnect failed: ", e));
                poolst_with_waiters(st2, None)
            } else {
                st2
            }
        } else {
            None
        }
    }

    /// Handle a caller exit notice: drop its waiters, shut down its leased conns, and refill capacity.
    // local
    // !caps: (!io !actors)
    fn pool_on_down(cfg: PoolCfg, st: PoolSt, pself: Pid<RedisPoolMsg>, p: Pid<RedisPoolReply>) -> PoolSt {
        let reaped = reap_holder(poolst_leases(st), p, None, 0);
        let st1 = make_poolst(
            poolst_idle(st),
            waiters_without(poolst_waiters(st), p, None),
            head(reaped),
            al_wrap((poolst_open(st) - tail(reaped))),
            poolst_pending(st),
            pid_remove(poolst_mons(st), p, None),
            poolst_stopping(st)
        );
        pool_ensure_connects(cfg, st1, pself)
    }

    /// Handle a checkout cancel: dequeue the waiter, or reclaim a lease granted just before the cancel.
    // local
    // !caps: !actors
    fn pool_on_cancel(st: PoolSt, reply: Pid<RedisPoolReply>, ref_: i64) -> PoolSt {
        let st1 = if al_truthy(&(waiter_member_p(poolst_waiters(st), reply, ref_))) {
            poolst_with_waiters(st, waiter_remove(poolst_waiters(st), reply, ref_, None))
        } else {
            {
                let l = find_lease_ref(poolst_leases(st), reply, ref_);
                if l.is_none() {
                    st
                } else {
                    pool_release(poolst_with_leases(st, remove_lease_conn(poolst_leases(st), poollease_conn(l), None)), poollease_conn(l))
                }
            }
        };
        send(reply, acr_redis::RedisPoolReply::RPoolCancelAck(ref_));
        st1
    }

    /// Dispatch one pool manager message and return the next state.
    // local
    // !caps: (!io !actors)
    fn pool_step(cfg: PoolCfg, st: PoolSt, pself: Pid<RedisPoolMsg>) -> PoolSt {
        let __xar_msg = recv(); // recv-match
        if matches!(__xar_msg, acr_redis::RedisPoolMsg::RPoolCheckout(..)) {
            let reply = __xar_msg.reply;
            let ref__2 = __xar_msg.ref_;
            pool_on_checkout(cfg, st, pself, reply, ref__2)
        } else if matches!(__xar_msg, acr_redis::RedisPoolMsg::RPoolCheckin(..)) {
            let conn = __xar_msg.conn;
            if (find_lease_conn(poolst_leases(st), conn)).is_none() {
                st
            } else {
                pool_release(poolst_with_leases(st, remove_lease_conn(poolst_leases(st), conn, None)), conn)
            }
        } else if matches!(__xar_msg, acr_redis::RedisPoolMsg::RPoolDrop(..)) {
            let conn = __xar_msg.conn;
            if (find_lease_conn(poolst_leases(st), conn)).is_none() {
                st
            } else {
                shutdown_conn(conn);
                pool_ensure_connects(cfg, poolst_with_open(
                    poolst_with_leases(st, remove_lease_conn(poolst_leases(st), conn, None)),
                    al_wrap((poolst_open(st) - 1))
                ), pself)
            }
        } else if matches!(__xar_msg, acr_redis::RedisPoolMsg::RPoolCancel(..)) {
            let reply = __xar_msg.reply;
            let ref__2 = __xar_msg.ref_;
            pool_on_cancel(st, reply, ref__2)
        } else if matches!(__xar_msg, acr_redis::RedisPoolMsg::RPoolConnected(..)) {
            let res = __xar_msg.res;
            pool_on_connected(cfg, st, pself, res)
        } else if matches!(__xar_msg, acr_redis::RedisPoolMsg::RPoolStats(..)) {
            let reply = __xar_msg.reply;
            let ref__2 = __xar_msg.ref_;
            send(reply, acr_redis::RedisPoolReply::RPoolStatsReply(ref__2, pool_stats_of(st)));
            st
        } else if matches!(__xar_msg, acr_redis::RedisPoolMsg::RPoolStop(..)) {
            let reply = __xar_msg.reply;
            let ref__2 = __xar_msg.ref_;
            shutdown_conn_list(poolst_idle(st));
            fail_waiters(reverse(poolst_waiters(st)), "pool: stopped");
            send(reply, acr_redis::RedisPoolReply::RPoolStopReply(ref__2, true));
            make_poolst(
                None,
                None,
                poolst_leases(st),
                al_wrap((poolst_open(st) - poolst_idle(st).len())),
                poolst_pending(st),
                poolst_mons(st),
                true
            )
        } else if (is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) {
            let p = head(tail(__xar_msg));
            pool_on_down(cfg, st, pself, p)
        } else {
            st
        }
    }

    /// Tail-recursive Wave-T9A pool manager actor. It never blocks on network I/O: connects run in
    /// background actors and closes are fire-and-forget. After RPoolStop it keeps running until every
    /// leased conn is returned (and shut down) or its holder exits, then stops.
    // local
    // !caps: (!io !actors)
    fn redis_pool_loop(cfg: PoolCfg, st: PoolSt) -> Symbol {
        let st2 = pool_step(cfg, st, self_());
        if (al_truthy(&(poolst_stopping(st2))) && (poolst_open(st2) <= 0)) {
            sym("stopped")
        } else {
            redis_pool_loop(cfg, st2)
        }
    }

    /// Start an ACR Redis connection pool with pool-size pre-connected sockets.
    // !caps: (!io !actors)
    pub fn redis_pool_start(host: String, port: i64, pool_size: i64, timeout_ms: i64) -> Result<RedisPool, String> {
        if ((pool_size < 1) || (pool_size > 256)) {
            err("pool: pool-size must be in 1..256")
        } else {
            let __xar_m = open_pool_conns(host, port, timeout_ms, pool_size, None);
            if false {
                err(e)
            } else if false {
                let cfg = make_poolcfg(host, port, timeout_ms, pool_size);
                let st = make_poolst(conns, None, None, pool_size, 0, None, None);
                let actor = spawn(
                    (|| {
                        redis_pool_loop(cfg, st)
                    }),
                    None
                );
                ok(make_redispool(actor))
            } else {
                None
            }
        }
    }

    /// Discard stale pool replies left by this caller's earlier timed-out requests. Any stale lease was
    /// already reclaimed by the pool when it processed the matching RPoolCancel.
    // local
    // !caps: !actors
    fn drain_pool_replies() -> bool {
        let got = {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_redis::RedisPoolReply::RPoolConnReply(_, _) => {
                            true
                        }
                        acr_redis::RedisPoolReply::RPoolCancelAck(_) => {
                            true
                        }
                        acr_redis::RedisPoolReply::RPoolStatsReply(_, _) => {
                            true
                        }
                        acr_redis::RedisPoolReply::RPoolStopReply(_, _) => {
                            true
                        }
                    }
                }
            }
        };
        if al_truthy(&(got)) {
            drain_pool_replies()
        } else {
            true
        }
    }

    /// Await RPoolConnReply matching ref from pactor up to rem ms, returning nil on timeout or dead pool.
    // local
    // !caps: !actors
    fn await_rpool_conn(pactor: Pid<RedisPoolMsg>, ref_: i64, slice: i64, rem: i64) -> P {
        let result = {
            let w = (if (rem <= 0) { 0 } else { (if (rem < slice) { rem } else { slice }) });
            let got = {
                let __xar_msg = recv_timeout(w); // recv-match
                match __xar_msg {
                    None => {
                        None
                    }
                    Some(__xar_m) => {
                        match __xar_m {
                            acr_redis::RedisPoolReply::RPoolConnReply(r, res) if (r == ref_) => {
                                res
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
            } else if al_truthy(&(__acr_rt_pid_alive(pactor))) {
                await_rpool_conn(pactor, ref_, (if (slice < 250) { al_wrap((slice * 2)) } else { 250 }), al_wrap((rem - w)))
            } else {
                let __xar_msg = recv_timeout(0); // recv-match
                match __xar_msg {
                    None => {
                        None
                    }
                    Some(__xar_m) => {
                        match __xar_m {
                            acr_redis::RedisPoolReply::RPoolConnReply(r, res) if (r == ref_) => {
                                res
                            }
                            _ => None
                        }
                    }
                }
            }
        };
        debug_assert!(al_truthy(&(result(redisconn, str))));
        result
    }

    /// Await RPoolCancelAck matching ref from pactor up to rem ms, fast-failing if pactor exits.
    // local
    // !caps: !actors
    fn await_rpool_cancel(pactor: Pid<RedisPoolMsg>, ref_: i64, slice: i64, rem: i64) -> bool {
        let w = (if (rem <= 0) { 0 } else { (if (rem < slice) { rem } else { slice }) });
        let got = {
            let __xar_msg = recv_timeout(w); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_redis::RedisPoolReply::RPoolCancelAck(r) if (r == ref_) => {
                            true
                        }
                        _ => None
                    }
                }
            }
        };
        if al_truthy(&(got)) {
            true
        } else if (al_wrap((rem - w)) <= 0) {
            None
        } else if al_truthy(&(__acr_rt_pid_alive(pactor))) {
            await_rpool_cancel(pactor, ref_, (if (slice < 250) { al_wrap((slice * 2)) } else { 250 }), al_wrap((rem - w)))
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_redis::RedisPoolReply::RPoolCancelAck(r) if (r == ref_) => {
                            true
                        }
                        _ => None
                    }
                }
            }
        }
    }

    /// Check out a pooled connection within timeout-ms. Fails immediately if the pool has exited; on
    /// timeout the request is cancelled with the pool (which dequeues it or reclaims a just-granted lease).
    // !caps: (!io !actors)
    pub fn redis_pool_checkout(pool: RedisPool, timeout_ms: i64) -> Result<RedisConn, String> {
        let pactor = redispool_actor(pool);
        if (timeout_ms < 0) {
            err("pool: checkout timeout-ms must be >= 0")
        } else if (!al_truthy(&(__acr_rt_pid_alive(pactor)))) {
            err("pool: stopped")
        } else {
            drain_pool_replies();
            let ref__2 = fresh_ref();
            let me = self_();
            send(pactor, acr_redis::RedisPoolMsg::RPoolCheckout(me, ref__2));
            let __xar_t18_tmp475 = await_rpool_conn(pactor, ref__2, 25, timeout_ms);
            if (__xar_t18_tmp475).is_none() {
                if al_truthy(&(__acr_rt_pid_alive(pactor))) {
                    send(pactor, acr_redis::RedisPoolMsg::RPoolCancel(me, ref__2));
                    await_rpool_cancel(pactor, ref__2, 25, 5000);
                }
                drain_pool_replies();
                if al_truthy(&(__acr_rt_pid_alive(pactor))) {
                    err("pool: checkout timeout")
                } else {
                    err("pool: stopped")
                }
            } else {
                let res = __xar_t18_tmp475;
                res
            }
        }
    }

    /// Return a healthy checked-out connection to the pool.
    // !caps: !actors
    pub fn redis_pool_checkin(pool: RedisPool, conn: RedisConn) -> bool {
        send(redispool_actor(pool), acr_redis::RedisPoolMsg::RPoolCheckin(conn));
        true
    }

    /// Return a broken checked-out connection; the pool shuts it down and reconnects lazily on demand.
    // !caps: !actors
    pub fn redis_pool_drop(pool: RedisPool, conn: RedisConn) -> bool {
        send(redispool_actor(pool), acr_redis::RedisPoolMsg::RPoolDrop(conn));
        true
    }

    /// Execute a Redis command on a connection checked out within checkout-ms, returning it to the pool
    /// (or dropping it on an I/O or protocol error).
    // !caps: (!io !actors)
    pub fn redis_pool_cmd_opts(pool: RedisPool, args: Vec<String>, checkout_ms: i64) -> Result<RespVal, String> {
        let __xar_m = redis_pool_checkout(pool, checkout_ms);
        if false {
            err(e)
        } else if false {
            let res = redis_cmd(conn, args);
            let __xar_m_2 = res;
            if false {
                redis_pool_checkin(pool, conn);
                ok(v)
            } else if false {
                redis_pool_drop(pool, conn);
                err(e)
            } else {
                None
            }
        } else {
            None
        }
    }

    /// Execute a Redis command on a pooled connection with the default REDIS-POOL-CHECKOUT-MS checkout wait.
    // !caps: (!io !actors)
    pub fn redis_pool_cmd(pool: RedisPool, args: Vec<String>) -> Result<RespVal, String> {
        redis_pool_cmd_opts(pool, args, 30000)
    }

    /// Await RPoolStatsReply matching ref from pactor up to rem ms, fast-failing if pactor exits.
    // local
    // !caps: !actors
    fn await_rpool_stats(pactor: Pid<RedisPoolMsg>, ref_: i64, slice: i64, rem: i64) -> Option<RedisPoolStats> {
        let w = (if (rem <= 0) { 0 } else { (if (rem < slice) { rem } else { slice }) });
        let got = {
            let __xar_msg = recv_timeout(w); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_redis::RedisPoolReply::RPoolStatsReply(r, val) if (r == ref_) => {
                            val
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
        } else if al_truthy(&(__acr_rt_pid_alive(pactor))) {
            await_rpool_stats(pactor, ref_, (if (slice < 250) { al_wrap((slice * 2)) } else { 250 }), al_wrap((rem - w)))
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_redis::RedisPoolReply::RPoolStatsReply(r, val) if (r == ref_) => {
                            val
                        }
                        _ => None
                    }
                }
            }
        }
    }

    /// Await RPoolStopReply matching ref from pactor up to rem ms, fast-failing if pactor exits.
    // local
    // !caps: !actors
    fn await_rpool_stop(pactor: Pid<RedisPoolMsg>, ref_: i64, slice: i64, rem: i64) -> bool {
        let w = (if (rem <= 0) { 0 } else { (if (rem < slice) { rem } else { slice }) });
        let got = {
            let __xar_msg = recv_timeout(w); // recv-match
            match __xar_msg {
                None => {
                    cons(None, None)
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_redis::RedisPoolReply::RPoolStopReply(r, val) if (r == ref_) => {
                            cons(true, val)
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
        } else if al_truthy(&(__acr_rt_pid_alive(pactor))) {
            await_rpool_stop(pactor, ref_, (if (slice < 250) { al_wrap((slice * 2)) } else { 250 }), al_wrap((rem - w)))
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_redis::RedisPoolReply::RPoolStopReply(r, val) if (r == ref_) => {
                            val
                        }
                        _ => None
                    }
                }
            }
        }
    }

    /// Emit a synchronous Redis pool-actor RPC: fast-fail if dead, drain stale replies, send req,
    /// and await matching ref via sliced liveness probing (zero leaked monitors).
    // macro
    pub fn pool_rpc(pool: Val, req_ctor: Val, await_fn: Val, timeout_ms: Val) -> Val {
        vec![
            sym("let"),
            vec![vec![sym("pactor"), vec![sym("redispool-actor"), pool]]],
            vec![
                sym("if"),
                vec![sym("not"), vec![sym("__acr_rt_pid_alive"), sym("pactor")]],
                None,
                vec![
                    sym("progn"),
                    vec![sym("drain-pool-replies")],
                    vec![
                        sym("let"),
                        vec![vec![sym("ref"), vec![sym("fresh-ref")]]],
                        vec![sym("send"), sym("pactor"), vec![req_ctor, vec![sym("self")], sym("ref")]],
                        vec![await_fn, sym("pactor"), sym("ref"), 25, timeout_ms]
                    ]
                ]
            ]
        ]
    }

    /// Query pool accounting, returning nil if the pool does not answer within 5 seconds.
    // !caps: (!io !actors)
    pub fn redis_pool_stats(pool: RedisPool) -> Option<RedisPoolStats> {
        pool_rpc(pool, rpoolstats, await_rpool_stats, 5000)
    }

    /// Stop a Redis connection pool: reject new checkouts, fail queued waiters, shut down idle conns now,
    /// and shut down leased conns as they are returned or their holders exit.
    // !caps: (!io !actors)
    pub fn redis_pool_stop(pool: RedisPool) -> bool {
        pool_rpc(pool, rpoolstop, await_rpool_stop, 10000)
    }

}

