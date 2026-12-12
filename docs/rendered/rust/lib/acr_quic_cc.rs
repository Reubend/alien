// [Alien pure view (rust) | 36 fns, 4 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_quic_cc {
    // export: qpath, make-qpath, qpath-ip, qpath-port, qpath-challenge, qpath-rx, qpath-tx, qpath-sent-ns, qpath-probe, qpath-secret, qpath-seq, qpath-with-rx, qpath-with-tx, qpath-with-probe, qpath-with-seq, empty-path, path-clear, path-next-token, path-record-client-chal, path-start-probe, path-amp-ok, path-add-rx, path-add-tx, qpeercid, make-qpeercid, qpeercid-seq, qpeercid-cid, qpeercid-tok, qlocalcid, make-qlocalcid, qlocalcid-seq, qlocalcid-cid, qcids, make-qcids, qcids-active-seq, qcids-retire-hi, qcids-peer, qcids-local, qcids-local-max, qcids-ep-reg, qcids-ep-unreg, cids-init, cids-has-local, cids-local-list, cids-issue-local, cids-retire-local, cids-clear-ep, cids-on-peer-new, cids-pop-peer, icbrt, cubic-k-ms, cubic-w-cubic, cubic-new-cong, cubic-on-path-change, cubic-rtt-update, cubic-on-ack, cubic-on-loss, cubic-burst-cap

    use acr_quic_wire as w;

    /// Candidate peer address awaiting PATH_CHALLENGE / PATH_RESPONSE validation (ip "" = none),
    /// plus per-connection 32-byte CSPRNG secret and monotonic counter for unpredictable tokens.
    pub struct QPath {
        pub ip: String,
        pub port: i64,
        pub challenge: String,
        pub rx: i64,
        pub tx: i64,
        pub sent_ns: i64,
        pub probe: String,
        pub secret: String,
        pub seq: i64,
    }

    pub fn make_qpath(ip: String, port: i64, challenge: String, rx: i64, tx: i64, sent_ns: i64, probe: String, secret: String, seq: i64) -> QPath {
        QPath { ip, port, challenge, rx, tx, sent_ns, probe, secret, seq }
    }

    /// Empty path state carrying the connection's 32-byte CSPRNG path secret.
    pub fn empty_path(secret: String) -> QPath {
        make_qpath("", 0, "", 0, 0, 0, "", secret, 0)
    }

    /// Clear the active candidate path while preserving the connection's CSPRNG secret and counter.
    pub fn path_clear(p: QPath) -> QPath {
        make_qpath("", 0, "", 0, 0, 0, "", qpath_secret(p), qpath_seq(p))
    }

    /// Derive an unpredictable 8-byte PATH_CHALLENGE token via sha256(secret || counter || ip || port)
    /// and increment the monotonic per-connection counter (RFC 9000 Section 8.2.1).
    pub fn path_next_token(p: QPath, ip: String, port: i64) -> (QPath, String) {
        let n = al_wrap((qpath_seq(p) + 1));
        let cnt = concat(w::be32((n >> 32)), w::be32(n));
        let tok = (&(sha256(concat(qpath_secret(p), cnt, ip, ":", port.to_string())))[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        cons(qpath_with_seq(p, n), tok)
    }

    /// Record a client-initiated PATH_CHALLENGE token awaiting matching PATH_RESPONSE (RFC 9000 Section 9.2).
    pub fn path_record_client_chal(p: QPath, tok: String, now: i64) -> QPath {
        make_qpath("", 0, tok, 0, 0, now, "", qpath_secret(p), qpath_seq(p))
    }

    /// Start or continue probing candidate path (ip, port): reuse challenge on same candidate, else mint fresh token.
    pub fn path_start_probe(p: QPath, ip: String, port: i64, rx: i64, now: i64) -> QPath {
        if ((ip == qpath_ip(p)) && (port == qpath_port(p)) && (qpath_challenge(p).len() > 0)) {
            path_add_rx(p, rx)
        } else {
            let nt = path_next_token(p, ip, port);
            make_qpath(ip, port, tail(nt), rx, 0, now, "", qpath_secret(head(nt)), qpath_seq(head(nt)))
        }
    }

    /// True when sending n bytes to the unvalidated candidate path respects the 3x anti-amplification limit.
    pub fn path_amp_ok(p: QPath, n: i64) -> bool {
        (
            (n >= 0) &&
            (w::fx_sat_add(w::imax(0, qpath_tx(p)), n) <= w::fx_sat_mul_pos(3, w::imax(0, qpath_rx(p))))
        )
    }

    /// Credit n received bytes on the candidate path (clamped non-negative, saturating at 2^60 - 1).
    pub fn path_add_rx(p: QPath, n: i64) -> QPath {
        qpath_with_rx(p, w::fx_sat_add(w::imax(0, qpath_rx(p)), w::imax(0, n)))
    }

    /// Debit n transmitted bytes on the candidate path (clamped non-negative, saturating at 2^60 - 1).
    pub fn path_add_tx(p: QPath, n: i64) -> QPath {
        qpath_with_tx(p, w::fx_sat_add(w::imax(0, qpath_tx(p)), w::imax(0, n)))
    }

    /// Binary search for floor(cbrt(n)) over [lo, hi] with hi <= 1048575 so mid^3 stays below 2^60.
    // local
    fn icbrt_loop(n: i64, lo: i64, hi: i64) -> i64 {
        if (lo > hi) {
            hi
        } else {
            let mid = (al_wrap((lo + hi)) >> 1);
            let cube = al_wrap((al_wrap((mid * mid)) * mid));
            if (cube == n) {
                mid
            } else if (cube < n) {
                icbrt_loop(n, al_wrap((mid + 1)), hi)
            } else {
                icbrt_loop(n, lo, al_wrap((mid - 1)))
            }
        }
    }

    /// Exact integer floor cube root for non-negative fixnums.
    pub fn icbrt(n: i64) -> i64 {
        if (n <= 0) {
            0
        } else if (n <= 1) {
            1
        } else {
            icbrt_loop(n, 1, w::imin(n, 1048575))
        }
    }

    /// RFC 9438 Section 4.1 inflection time K in milliseconds: cbrt((W_max / SMSS) * (1 - beta) / C) * 1000
    /// = cbrt(W_max * 625000) for SMSS = 1200, beta = 0.7, C = 0.4.
    pub fn cubic_k_ms(w_max: i64) -> i64 {
        if (w_max <= 0) {
            0
        } else {
            icbrt(al_wrap((w::imin(w_max, 1000000000) * 625000)))
        }
    }

    /// RFC 9438 Section 4.1 W_cubic(t) in bytes at elapsed time t-ms (ms) for origin w-max and K = k-ms.
    /// W_cubic(t) = W_max + 0.4 * 1200 * ((t - K) / 1000)^3 = W_max + (480 * (t - K)^3) / 10^9.
    pub fn cubic_w_cubic(w_max: i64, k_ms: i64, t_ms: i64) -> i64 {
        let raw = w::fx_sat_sub(t_ms, k_ms);
        let d = w::imax(-100000, w::imin(100000, raw));
        let delta = if ((d >= -10000) && (d <= 10000)) {
            al_wrap(al_div(al_wrap((al_wrap((al_wrap((d * d)) * d)) * 480)), 1000000000))
        } else {
            al_wrap(al_div(al_wrap((al_wrap((al_wrap(al_div(al_wrap((d * d)), 1000)) * d)) * 480)), 1000000))
        };
        w::imax(2400, w::fx_sat_add(w_max, delta))
    }

    /// Fresh RFC 9438 CUBIC congestion state (10-packet initial window = 12000 B, 333 ms initial SRTT).
    pub fn cubic_new_cong() -> w::Qcong {
        w::make_qcong(
            12000,
            1000000000000,
            0,
            0,
            333000000,
            166000000,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            12000,
            0,
            0,
            0,
            0
        )
    }

    /// RFC 9000 Section 9.4: reset congestion controller and RTT estimator when peer IP changes;
    /// preserve state across port-only NAT rebinding.
    pub fn cubic_on_path_change(cc: w::Qcong, old_ip: String, new_ip: String) -> w::Qcong {
        if (old_ip == new_ip) {
            cc
        } else {
            cubic_new_cong()
        }
    }

    /// Update RFC 9002 RTT estimates and HyStart++ (RFC 9406) slow-start delay detector.
    pub fn cubic_rtt_update(cc: w::Qcong, sample: i64) -> w::Qcong {
        let s = w::imax(sample, 1000);
        let cc1 = w::rtt_update(cc, s);
        let mr0 = w::qcong_min_rtt(cc1);
        let mr = (if ((mr0 <= 0) || (s < mr0)) { s } else { mr0 });
        let cc2 = w::qcong_with_min_rtt(cc1, mr);
        if ((w::qcong_cwnd(cc2) >= w::qcong_ssthresh(cc2)) || (w::qcong_cwnd(cc2) < 19200)) {
            cc2
        } else {
            let cm0 = w::qcong_curr_rtt_min(cc2);
            let cm = (if ((cm0 <= 0) || (s < cm0)) { s } else { cm0 });
            let n = al_wrap((w::qcong_rtt_samples(cc2) + 1));
            if (n < 8) {
                w::qcong_with_rtt_samples(w::qcong_with_curr_rtt_min(cc2, cm), n)
            } else {
                let thresh = w::imax(4000000, w::imin(16000000, al_wrap(al_div(mr, 8))));
                let spike = (cm >= w::fx_sat_add(mr, thresh));
                let css = w::qcong_css_rounds(cc2);
                let cc3 = w::qcong_with_rtt_samples(w::qcong_with_curr_rtt_min(cc2, 0), 0);
                if (al_truthy(&(spike)) && (css == 0)) {
                    w::qcong_with_css_rounds(cc3, 5)
                } else if (al_truthy(&(spike)) && (css == 1)) {
                    w::qcong_with_css_rounds(w::qcong_with_ssthresh(cc3, w::qcong_cwnd(cc3)), 0)
                } else if (css > 0) {
                    w::qcong_with_css_rounds(cc3, al_wrap((css - 1)))
                } else {
                    cc3
                }
            }
        }
    }

    /// Overflow-free floor((acked * 10800) / (17 * cw-safe)) for Reno-friendly W_est increment.
    // local
    fn cubic_west_inc(acked: i64, cw_safe: i64) -> i64 {
        if ((acked <= 100000000000000) && (cw_safe <= 67818912035696880)) {
            al_wrap(al_div(al_wrap((acked * 10800)), al_wrap((17 * cw_safe))))
        } else {
            al_wrap(al_div(w::fx_sat_mul_pos(al_wrap(al_div(acked, 17)), 10800), cw_safe))
        }
    }

    /// Overflow-free floor((diff * acked) / cw-safe) with diff > 0, acked >= 0, cw-safe >= 1200.
    // local
    fn cubic_scale_div(diff: i64, acked: i64, cw_safe: i64) -> i64 {
        if (acked <= 0) {
            0
        } else if (diff <= al_wrap(al_div(1152921504606846975, acked))) {
            al_wrap(al_div(al_wrap((diff * acked)), cw_safe))
        } else if (acked >= cw_safe) {
            w::fx_sat_add(
                w::fx_sat_mul_pos(al_wrap(al_div(acked, cw_safe)), diff),
                al_wrap(al_div(w::fx_sat_mul_pos(al_mod(acked, cw_safe), (diff >> 30)), w::imax(1, (cw_safe >> 30))))
            )
        } else {
            al_wrap(al_div(w::fx_sat_mul_pos((diff >> 30), acked), w::imax(1, (cw_safe >> 30))))
        }
    }

    /// Exact overflow-free floor((cw * num) / den) for small positive den (10 or 20) up to 2^60 - 1.
    // local
    fn cubic_mul_ratio(cw: i64, num: i64, den: i64) -> i64 {
        let c = w::imax(0, cw);
        al_wrap((al_wrap((al_wrap(al_div(c, den)) * num)) + al_wrap(al_div(al_wrap((al_mod(c, den) * num)), den))))
    }

    /// CUBIC congestion avoidance step on one acknowledged packet of size acked at timestamp now (ns).
    // local
    fn cubic_ca_ack(cc: w::Qcong, acked: i64, now: i64) -> w::Qcong {
        let cw = w::imax(0, w::qcong_cwnd(cc));
        let ap = w::imax(0, acked);
        let ep0 = w::qcong_epoch_start(cc);
        let cc1 = if (ep0 > 0) {
            cc
        } else {
            {
                let wm = w::qcong_w_max(cc);
                let orig = (if (cw < wm) { wm } else { cw });
                let kms = (if (cw < wm) { cubic_k_ms(wm) } else { 0 });
                w::qcong_with_w_est(
                    w::qcong_with_k_ms(
                        w::qcong_with_origin_point(w::qcong_with_epoch_start(cc, w::imax(1, now)), orig),
                        kms
                    ),
                    cw
                )
            }
        };
        let t_ms = w::imax(0, al_wrap(al_div(w::fx_sat_sub(now, w::qcong_epoch_start(cc1)), 1000000)));
        let rtt_ms = w::imax(1, al_wrap(al_div(w::imax(0, w::qcong_srtt(cc1)), 1000000)));
        let wt = cubic_w_cubic(w::qcong_origin_point(cc1), w::qcong_k_ms(cc1), w::fx_sat_add(t_ms, rtt_ms));
        let cw_safe = w::imax(1200, cw);
        let west = w::fx_sat_add(w::qcong_w_est(cc1), w::imax(1, cubic_west_inc(ap, cw_safe)));
        let cap15 = w::fx_sat_add(cw, al_wrap(al_div(cw, 2)));
        let target = w::imin(cap15, w::imax(wt, west));
        let inc = if (target > cw) {
            w::imax(1, cubic_scale_div(al_wrap((target - cw)), ap, cw_safe))
        } else {
            w::imax(
                1,
                if (ap <= al_wrap(al_div(1152921504606846975, 12))) {
                    al_wrap(al_div(al_wrap((ap * 12)), cw_safe))
                } else {
                    w::fx_sat_mul_pos(12, al_wrap(al_div(ap, cw_safe)))
                }
            )
        };
        w::qcong_with_w_est(w::qcong_with_cwnd(cc1, w::fx_sat_add(cw, inc)), west)
    }

    /// RFC 9438 CUBIC window growth for one acknowledged packet at timestamp now (ns).
    pub fn cubic_on_ack<F>(cc: w::Qcong, p: w::Qsent<F>, now: i64) -> w::Qcong {
        let sz = w::imax(0, w::qsent_size(p));
        let bif = w::qcong_with_bif(cc, w::imax(0, w::fx_sat_sub(w::qcong_bif(cc), sz)));
        if (w::qsent_time(p) <= w::qcong_recovery(cc)) {
            bif
        } else if (w::qcong_cwnd(cc) < w::qcong_ssthresh(cc)) {
            let grow = (if (w::qcong_css_rounds(cc) > 0) { w::imax(1, (sz >> 2)) } else { sz });
            w::qcong_with_cwnd(bif, w::fx_sat_add(w::imax(0, w::qcong_cwnd(cc)), grow))
        } else {
            cubic_ca_ack(bif, sz, now)
        }
    }

    /// RFC 9438 Section 4.6/4.7 CUBIC congestion event: multiplicative decrease beta = 0.7 with fast convergence.
    pub fn cubic_on_loss(cc: w::Qcong, sent_time: i64, now: i64) -> w::Qcong {
        if (sent_time <= w::qcong_recovery(cc)) {
            cc
        } else {
            let cw = w::imax(0, w::qcong_cwnd(cc));
            let wlast = w::qcong_w_last_max(cc);
            let wmax = (if (cw < wlast) { cubic_mul_ratio(cw, 17, 20) } else { cw });
            let ncw = w::imax(2400, cubic_mul_ratio(cw, 7, 10));
            w::qcong_with_css_rounds(
                w::qcong_with_epoch_start(
                    w::qcong_with_w_last_max(
                        w::qcong_with_w_max(
                            w::qcong_with_cwnd(w::qcong_with_ssthresh(w::qcong_with_recovery(cc, now), ncw), ncw),
                            wmax
                        ),
                        cw
                    ),
                    0
                ),
                0
            )
        }
    }

    /// Paced burst cap (in packets) for a single 1-RTT flush based on available congestion window.
    pub fn cubic_burst_cap(cc: w::Qcong) -> i64 {
        if (w::qcong_probes(cc) > 0) {
            2
        } else {
            let avail = w::imax(0, w::fx_sat_sub(w::qcong_cwnd(cc), w::qcong_bif(cc)));
            if (avail >= 38400) {
                32
            } else {
                w::imax(1, al_wrap(al_div(al_wrap((avail + 1199)), 1200)))
            }
        }
    }

    /// One spare peer-issued Connection ID received via NEW_CONNECTION_ID.
    pub struct QPeerCid {
        pub seq: i64,
        pub cid: String,
        pub tok: String,
    }

    pub fn make_qpeercid(seq: i64, cid: String, tok: String) -> QPeerCid {
        QPeerCid { seq, cid, tok }
    }

    /// One active locally issued Connection ID (seq 0 is initial scid; seq >= 1 issued via NEW_CONNECTION_ID).
    pub struct QLocalCid {
        pub seq: i64,
        pub cid: String,
    }

    pub fn make_qlocalcid(seq: i64, cid: String) -> QLocalCid {
        QLocalCid { seq, cid }
    }

    /// Per-connection CID pool tracking active peer DCID seq, retire_prior_to watermark, bounded spare peer
    /// CIDs (max 8), active local SCIDs and pending endpoint routing table updates.
    pub struct QCids {
        pub active_seq: i64,
        pub retire_hi: i64,
        pub peer: Vec<QPeerCid>,
        pub local: Vec<QLocalCid>,
        pub local_max: i64,
        pub ep_reg: Vec<String>,
        pub ep_unreg: Vec<String>,
    }

    pub fn make_qcids(active_seq: i64, retire_hi: i64, peer: Vec<QPeerCid>, local: Vec<QLocalCid>, local_max: i64, ep_reg: Vec<String>, ep_unreg: Vec<String>) -> QCids {
        QCids { active_seq, retire_hi, peer, local, local_max, ep_reg, ep_unreg }
    }

    /// Initial CID pool seeded with the connection's initial local SCID at sequence number 0.
    pub fn cids_init(scid: String) -> QCids {
        make_qcids(0, 0, None, vec![make_qlocalcid(0, scid)], 0, None, None)
    }

    /// True when cid matches any currently active local CID in xs.
    // local
    fn local_has_loop(xs: Vec<QLocalCid>, cid: String) -> bool {
        if xs.is_none() {
            None
        } else if (qlocalcid_cid(head(xs)) == cid) {
            true
        } else {
            local_has_loop(tail(xs), cid)
        }
    }

    /// True when cid is an active local Connection ID for this connection.
    pub fn cids_has_local(cs: QCids, cid: String) -> bool {
        local_has_loop(qcids_local(cs), cid)
    }

    /// Extract the raw byte strings of all active local CIDs.
    // local
    fn local_cids_loop(xs: Vec<QLocalCid>, acc: Vec<String>) -> Vec<String> {
        if xs.is_none() {
            reverse(acc)
        } else {
            local_cids_loop(tail(xs), cons(qlocalcid_cid(head(xs)), acc))
        }
    }

    /// List of all active local CID strings (for endpoint cleanup on close).
    pub fn cids_local_list(cs: QCids) -> Vec<String> {
        local_cids_loop(qcids_local(cs), None)
    }

    /// Mint rem fresh 8-byte CSPRNG-derived local CIDs and 16-byte stateless reset tokens starting at seq.
    // local
    fn issue_local_loop(secret: String, seq: i64, rem: i64, loc: Vec<QLocalCid>, reg: Vec<String>, out: Vec<(i64, (String, String))>) -> (Vec<QLocalCid>, (Vec<String>, Vec<(i64, (String, String))>)) {
        if (rem <= 0) {
            cons(loc, cons(reg, reverse(out)))
        } else {
            let cid = (&(sha256(concat(secret, "cid-id:", seq.to_string())))[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let tok = (&(sha256(concat(secret, "cid-rst:", seq.to_string())))[0..16] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            issue_local_loop(secret, al_wrap((seq + 1)), al_wrap((rem - 1)), append(loc, vec![make_qlocalcid(seq, cid)]), cons(cid, reg), cons(cons(seq, cons(cid, tok)), out))
        }
    }

    /// Issue count spare local CIDs, recording them in local and ep-reg and returning (cs . ((seq . (cid . tok)) ...)).
    pub fn cids_issue_local(cs: QCids, secret: String, count: i64) -> (QCids, Vec<(i64, (String, String))>) {
        if (count <= 0) {
            cons(cs, None)
        } else {
            let start = al_wrap((qcids_local_max(cs) + 1));
            let r = issue_local_loop(secret, start, count, qcids_local(cs), qcids_ep_reg(cs), None);
            let cs1 = make_qcids(
                qcids_active_seq(cs),
                qcids_retire_hi(cs),
                qcids_peer(cs),
                head(r),
                al_wrap((qcids_local_max(cs) + count)),
                head(tail(r)),
                qcids_ep_unreg(cs)
            );
            cons(cs1, tail(tail(r)))
        }
    }

    /// Remove local CID with sequence number seq, returning (remaining-reversed . retired-cid-or-empty).
    // local
    fn drop_local_seq(xs: Vec<QLocalCid>, seq: i64, acc: Vec<QLocalCid>, found: String) -> (Vec<QLocalCid>, String) {
        if xs.is_none() {
            cons(reverse(acc), found)
        } else if (qlocalcid_seq(head(xs)) == seq) {
            drop_local_seq(tail(xs), seq, acc, qlocalcid_cid(head(xs)))
        } else {
            drop_local_seq(tail(xs), seq, cons(head(xs), acc), found)
        }
    }

    /// Handle RETIRE_CONNECTION_ID(seq): status 1 = PROTOCOL_VIOLATION (unknown seq), 0 = ok (unregisters retired CID).
    pub fn cids_retire_local(cs: QCids, seq: i64) -> (QCids, i64) {
        if ((seq < 0) || (seq > qcids_local_max(cs))) {
            cons(cs, 1)
        } else if (qcids_local(cs).len() <= 1) {
            cons(cs, 0)
        } else {
            let r = drop_local_seq(qcids_local(cs), seq, None, "");
            let rcid = tail(r);
            if (rcid.len() == 0) {
                cons(cs, 0)
            } else {
                cons(
                    make_qcids(
                        qcids_active_seq(cs),
                        qcids_retire_hi(cs),
                        qcids_peer(cs),
                        head(r),
                        qcids_local_max(cs),
                        qcids_ep_reg(cs),
                        cons(rcid, qcids_ep_unreg(cs))
                    ),
                    0
                )
            }
        }
    }

    /// Clear pending endpoint registration/unregistration queues after flushing them to the endpoint actor.
    pub fn cids_clear_ep(cs: QCids) -> QCids {
        make_qcids(
            qcids_active_seq(cs),
            qcids_retire_hi(cs),
            qcids_peer(cs),
            qcids_local(cs),
            qcids_local_max(cs),
            None,
            None
        )
    }

    /// True when peer CID sequence number seq is already stored in xs.
    // local
    fn peer_has_seq(xs: Vec<QPeerCid>, seq: i64) -> bool {
        if xs.is_none() {
            None
        } else if (qpeercid_seq(head(xs)) == seq) {
            true
        } else {
            peer_has_seq(tail(xs), seq)
        }
    }

    /// Drop peer CIDs with seq < rhi, returning (kept . retired-seqs).
    // local
    fn peer_retire_below(xs: Vec<QPeerCid>, rhi: i64, kept: Vec<QPeerCid>, rseqs: Vec<i64>) -> (Vec<QPeerCid>, Vec<i64>) {
        if xs.is_none() {
            cons(reverse(kept), reverse(rseqs))
        } else {
            let e = head(xs);
            if (qpeercid_seq(e) < rhi) {
                peer_retire_below(tail(xs), rhi, kept, cons(qpeercid_seq(e), rseqs))
            } else {
                peer_retire_below(tail(xs), rhi, cons(e, kept), rseqs)
            }
        }
    }

    /// Record a validated peer NEW_CONNECTION_ID(seq, ret, cid, tok), enforcing retire_prior_to and 8-entry cap.
    /// Sequence numbers already below the prior retire_prior_to watermark are ignored (no duplicate retires).
    /// Returns (updated-cs . (active-dcid . retire-seqs-to-send)).
    pub fn cids_on_peer_new(cs: QCids, cur_dcid: String, seq: i64, ret: i64, cid: String, tok: String) -> (QCids, (String, Vec<i64>)) {
        let old_rhi = qcids_retire_hi(cs);
        let rhi = w::imax(old_rhi, ret);
        let aseq = qcids_active_seq(cs);
        if (seq < old_rhi) {
            cons(cs, cons(cur_dcid, None))
        } else if (seq < rhi) {
            cons(cs, cons(cur_dcid, (if (seq == aseq) { None } else { vec![seq] })))
        } else {
            let pr = peer_retire_below(qcids_peer(cs), rhi, None, None);
            let kept = head(pr);
            let rseqs = tail(pr);
            let add = ((!(seq == aseq)) && ((!(al_truthy(&(peer_has_seq(kept, seq))))) && (kept.len() < 8)));
            let kept2 = (if al_truthy(&(add)) { append(kept, vec![make_qpeercid(seq, cid, tok)]) } else { kept });
            if ((aseq < rhi) && (!kept2.is_none())) {
                let nxt = head(kept2);
                cons(
                    make_qcids(
                        qpeercid_seq(nxt),
                        rhi,
                        tail(kept2),
                        qcids_local(cs),
                        qcids_local_max(cs),
                        qcids_ep_reg(cs),
                        qcids_ep_unreg(cs)
                    ),
                    cons(qpeercid_cid(nxt), cons(aseq, rseqs))
                )
            } else {
                cons(
                    make_qcids(
                        aseq,
                        rhi,
                        kept2,
                        qcids_local(cs),
                        qcids_local_max(cs),
                        qcids_ep_reg(cs),
                        qcids_ep_unreg(cs)
                    ),
                    cons(cur_dcid, rseqs)
                )
            }
        }
    }

    /// Pop the next unused spare peer CID for active migration (RFC 9000 Section 9.5), returning
    /// (updated-cs . (old-active-seq . new-dcid)), or nil when no unused peer CID is available.
    pub fn cids_pop_peer(cs: QCids) -> Option<(QCids, (i64, String))> {
        let ps = qcids_peer(cs);
        if ps.is_none() {
            None
        } else {
            let nxt = head(ps);
            let old_seq = qcids_active_seq(cs);
            let cs1 = make_qcids(
                qpeercid_seq(nxt),
                qcids_retire_hi(cs),
                tail(ps),
                qcids_local(cs),
                qcids_local_max(cs),
                qcids_ep_reg(cs),
                qcids_ep_unreg(cs)
            );
            cons(cs1, cons(old_seq, qpeercid_cid(nxt)))
        }
    }

}

