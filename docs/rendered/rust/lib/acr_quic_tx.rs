// [Alien pure view (rust) | 80 fns, 10 structs | 11 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_quic_tx {
    // export: qgso, make-qgso, qgso-ok, qgso-gro, qgso-bursts, qgso-pkts, qgso-with-ok, qgso-with-gro, tx-gso-send, gro-drain, qkeyup, make-qkeyup, qkeyup-tx-sec, qkeyup-rx-sec, qkeyup-tx-phase, qkeyup-rx-phase, qkeyup-updates, qkeyup-first-tx-pn, qkeyup-first-rx-pn, qkeyup-prev-rx-key, qkeyup-prev-rx-iv, qkeyup-tx-pkts, qkeyup-rx-fails, qkeyup-integ-limit, qkeyup-conf-limit, qkeyup-with-tx-pkts, qkeyup-with-integ-limit, qkeyup-with-conf-limit, kuopenres, kuopenres-status, kuopenres-pn, kuopenres-payload, kuopenres-b0, kuopenres-ku, kuopenres-rx-key, kuopenres-rx-iv, kuopenres-rotate-tx, ku-empty, ku-init, ku-can-initiate, ku-derive-key-iv, ku-rotate-tx, ku-inc-tx-pkts, ku-clear-prev, ku-precompute-next-rx, ku-unprotect-1rtt, ku-unprotect-1rtt-cached, qslotku, qslotku-tx-phase, qslotku-rx-phase, qslotku-updates, qslotku-first-tx-pn, qslotku-first-rx-pn, qslotku-tx-pkts, qslotku-rx-fails, qslotku-integ-limit, qslotku-conf-limit, qslotku-with-tx-pkts, qslotku-with-integ-limit, qslotku-with-conf-limit, skuopenres, skuopenres-status, skuopenres-pn, skuopenres-payload, skuopenres-b0, skuopenres-ku, skuopenres-rotate-tx, sku-empty, sku-init, sku-live-p, sku-can-initiate, sku-clear-prev!, sku-rotate-tx!, sku-inc-tx-pkts, sku-unprotect-1rtt, sku-commit-rx!, sku-protect-1rtt, sku-mig-finish-probe, sku-wipe!, hsstepres, hsstepres-err, hsstepres-reason, hsstepres-hs, hsstepres-flow, hsstepres-c0, hsstepres-c1, hsstepres-hs-tx, hsstepres-hs-rx, hsstepres-ap-tx, hsstepres-ap-rx, hsstepres-est, hsstepres-discard, hs-step-msg, streampartres, streampartres-err, streampartres-msg, streampartres-streams, streampartres-new, streampartres-flow, stream-part-check, mig-build-probe, ack-fold, stream-gc-ready, rxpull, rxpull-data, rxpull-rest, rxpull-rest-len, rxpull-fin, pull-rx-chunks, stream-append-tx, stream-reset-tx, fillstep, fillstep-ok, fillstep-st, fillstep-fl, fillstep-off, fillstep-data, fillstep-fin, fillstep-used, fillstep-more, fill-one-stream, split-send-chunks, pto-deadline-val, chunk-dgrams, recv-dgram-batch, stop-reader-generic, close-after-reader-generic, kill-all-generic, close-all-generic, app-frame-room, ku-next-deadline, close-space-idx, mig-finish-probe, protect-space-pkt, bind-any-udp, initial-secrets-raw, conn-idle-expired, pid-alive-p

    use acr_net as net;

    use acr_tls as tls;

    use acr_supervisor as sup;

    use acr_quic_wire as w;

    use acr_quic_crypto as qc;

    use acr_quic_cc as qcc;

    use acr_tls_crypto as tc;

    /// Per-connection UDP GSO/GRO runtime state and transmit telemetry.
    pub struct QGso {
        pub ok: bool,
        pub gro: bool,
        pub bursts: i64,
        pub pkts: i64,
    }

    pub fn make_qgso(ok: bool, gro: bool, bursts: i64, pkts: i64) -> QGso {
        QGso { ok, gro, bursts, pkts }
    }

    /// True when a negative sendmsg(UDP_SEGMENT) errno indicates unsupported GSO on this host/kernel/QEMU.
    // local
    fn gso_unsupported_errno(rc: i64) -> bool {
        ((rc == -92) || ((rc == -5) || ((rc == -22) || ((rc == -38) || (rc == -95)))))
    }

    /// Take a maximal prefix of pkts suitable for one UDP_SEGMENT GSO sendmsg: up to 48 packets and
    /// 60 KiB where all leading packets have length seg and an optional trailing packet has length <= seg.
    // local
    fn take_gso_run(pkts: Vec<String>, seg: i64, tot: i64, cnt: i64, acc: Vec<String>) -> (Vec<String>, Vec<String>) {
        if (pkts.is_none() || (cnt >= 48)) {
            cons(reverse(acc), pkts)
        } else {
            let p = head(pkts);
            let n = p.len();
            if ((n <= 0) || (al_wrap((tot + n)) > 60000)) {
                cons(reverse(acc), pkts)
            } else if (n == seg) {
                take_gso_run(tail(pkts), seg, al_wrap((tot + n)), al_wrap((cnt + 1)), cons(p, acc))
            } else if (n < seg) {
                cons(reverse(cons(p, acc)), tail(pkts))
            } else {
                cons(reverse(acc), pkts)
            }
        }
    }

    /// Transmit forward-ordered pkts via UDP_SEGMENT GSO bursts where eligible, falling back transparently
    /// to sendmmsg on unsupported kernels or non-GSO runs; returns updated QGso telemetry.
    // local
    // !caps: !io
    fn tx_gso_loop(fd: i64, ip: String, port: i64, pkts: Vec<String>, g: QGso) -> QGso {
        if pkts.is_none() {
            g
        } else if tail(pkts).is_none() {
            net::acr_udp_send_to_opt(fd, ip, port, head(pkts), 0);
            g
        } else if (!al_truthy(&(qgso_ok(g)))) {
            net::udp_send_batch(fd, ip, port, pkts, 0);
            g
        } else {
            let seg = head(pkts).len();
            let run = (if (seg > 0) { take_gso_run(pkts, seg, 0, 0, None) } else { cons(None, pkts) });
            let grp = head(run);
            let rest = tail(run);
            let cnt = grp.len();
            if (cnt < 2) {
                net::acr_udp_send_to_opt(fd, ip, port, head(pkts), 0);
                tx_gso_loop(fd, ip, port, tail(pkts), g)
            } else {
                let rc = net::acr_udp_send_gso(fd, ip, port, bytes_concat(grp), seg, 0);
                if (rc >= 0) {
                    tx_gso_loop(fd, ip, port, rest, make_qgso(true, qgso_gro(g), al_wrap((qgso_bursts(g) + 1)), al_wrap((qgso_pkts(g) + cnt))))
                } else if al_truthy(&(gso_unsupported_errno(rc))) {
                    net::udp_send_batch(fd, ip, port, pkts, 0);
                    qgso_with_ok(g, None)
                } else {
                    net::udp_send_batch(fd, ip, port, pkts, 0);
                    g
                }
            }
        }
    }

    /// Transmit a reversed packet list acc to ip:port using GSO coalescing with sendmmsg/sendto fallback.
    // !caps: !io
    pub fn tx_gso_send(fd: i64, ip: String, port: i64, acc: Vec<String>, g: QGso) -> QGso {
        if acc.is_none() {
            g
        } else if tail(acc).is_none() {
            net::acr_udp_send_to_opt(fd, ip, port, head(acc), 0);
            g
        } else {
            tx_gso_loop(fd, ip, port, reverse(acc), g)
        }
    }

    /// Non-blocking drain of up to n additional ready UDP datagrams on a GRO socket.
    // !caps: !io
    pub fn gro_drain(fd: i64, n: i64, acc: Vec<(String, (String, Vec<i64>))>) -> Vec<(String, (String, Vec<i64>))> {
        if (n <= 0) {
            acc
        } else {
            let more = net::acr_udp_recv_gro(fd, 65535, 0);
            if more.is_none() {
                acc
            } else {
                gro_drain(fd, al_wrap((n - 1)), append(acc, more))
            }
        }
    }

    /// Per-connection 1-RTT Key Update secrets, phase bits, previous read keys, and AEAD limit counters.
    pub struct QKeyUp {
        pub tx_sec: String,
        pub rx_sec: String,
        pub tx_phase: i64,
        pub rx_phase: i64,
        pub updates: i64,
        pub first_tx_pn: i64,
        pub first_rx_pn: i64,
        pub prev_rx_key: String,
        pub prev_rx_iv: String,
        pub tx_pkts: i64,
        pub rx_fails: i64,
        pub integ_limit: i64,
        pub conf_limit: i64,
    }

    pub fn make_qkeyup(tx_sec: String, rx_sec: String, tx_phase: i64, rx_phase: i64, updates: i64, first_tx_pn: i64, first_rx_pn: i64, prev_rx_key: String, prev_rx_iv: String, tx_pkts: i64, rx_fails: i64, integ_limit: i64, conf_limit: i64) -> QKeyUp {
        QKeyUp { tx_sec, rx_sec, tx_phase, rx_phase, updates, first_tx_pn, first_rx_pn, prev_rx_key, prev_rx_iv, tx_pkts, rx_fails, integ_limit, conf_limit }
    }

    /// Outcome of 1-RTT short-header unprotect: status 0 auth failure, 1 current/prev phase ok, 2 key update committed.
    pub struct KuOpenRes {
        pub status: i64,
        pub pn: i64,
        pub payload: String,
        pub b0: i64,
        pub ku: QKeyUp,
        pub rx_key: String,
        pub rx_iv: String,
        pub rotate_tx: bool,
    }

    pub fn make_kuopenres(status: i64, pn: i64, payload: String, b0: i64, ku: QKeyUp, rx_key: String, rx_iv: String, rotate_tx: bool) -> KuOpenRes {
        KuOpenRes { status, pn, payload, b0, ku, rx_key, rx_iv, rotate_tx }
    }

    /// Empty Key Update state before 1-RTT keys are installed.
    pub fn ku_empty() -> QKeyUp {
        make_qkeyup("", "", 0, 0, 0, -1, 0, "", "", 0, 0, 4503599627370496, 8388608)
    }

    /// Initialize 1-RTT Key Update state from the initial application traffic secrets and negotiated cipher.
    pub fn ku_init(cipher: i64, tx_sec: String, rx_sec: String) -> QKeyUp {
        make_qkeyup(
            tx_sec,
            rx_sec,
            0,
            0,
            0,
            0,
            0,
            "",
            "",
            0,
            0,
            qc::quic_aead_integ_limit(cipher),
            qc::quic_aead_conf_limit(cipher)
        )
    }

    /// True when this endpoint is permitted to initiate a Key Update (RFC 9001 Section 6.2): no local update
    /// is still awaiting peer confirmation and at least one packet from the current phase was acknowledged.
    pub fn ku_can_initiate(ku: QKeyUp, largest_acked: i64) -> bool {
        if al_truthy(&(qc::quic_secret_len_ok(qkeyup_tx_sec(ku)))) {
            (
                (qkeyup_tx_phase(ku) == qkeyup_rx_phase(ku)) &&
                ((qkeyup_first_tx_pn(ku) >= 0) && (largest_acked >= qkeyup_first_tx_pn(ku)))
            )
        } else {
            None
        }
    }

    /// Discard previous-phase 1-RTT receive keys once the 3-PTO reordering window expires (RFC 9001 Section 6.5).
    pub fn ku_clear_prev(ku: QKeyUp) -> QKeyUp {
        if (qkeyup_prev_rx_key(ku).len() == 0) {
            ku
        } else {
            qkeyup_with_prev_rx_iv(qkeyup_with_prev_rx_key(ku, ""), "")
        }
    }

    /// Derive (key . iv) for a rotated 1-RTT application secret under its hash (HKDF-SHA384 for a 48-byte
    /// TLS_AES_256_GCM_SHA384 secret, else HKDF-SHA256); the header protection key never changes.
    pub fn ku_derive_key_iv(cipher: i64, sec: String) -> (String, String) {
        cons(
            qc::quic_hkdf_label(sec, "quic key", qc::quic_key_len(cipher)),
            qc::quic_hkdf_label(sec, "quic iv", 12)
        )
    }

    /// Advance local 1-RTT write keys to the next key phase, returning (updated-ku . (new-key . new-iv)).
    pub fn ku_rotate_tx(ku: QKeyUp, cipher: i64, next_pn: i64) -> (QKeyUp, (String, String)) {
        let ns = qc::quic_next_app_secret(qkeyup_tx_sec(ku));
        let kv = ku_derive_key_iv(cipher, ns);
        let np = (qkeyup_tx_phase(ku) ^ 1);
        let ku2 = make_qkeyup(
            ns,
            qkeyup_rx_sec(ku),
            np,
            qkeyup_rx_phase(ku),
            qkeyup_updates(ku),
            next_pn,
            qkeyup_first_rx_pn(ku),
            qkeyup_prev_rx_key(ku),
            qkeyup_prev_rx_iv(ku),
            0,
            qkeyup_rx_fails(ku),
            qkeyup_integ_limit(ku),
            qkeyup_conf_limit(ku)
        );
        cons(ku2, kv)
    }

    /// Increment the count of packets encrypted under the current 1-RTT write key.
    pub fn ku_inc_tx_pkts(ku: QKeyUp) -> QKeyUp {
        qkeyup_with_tx_pkts(ku, al_wrap((qkeyup_tx_pkts(ku) + 1)))
    }

    /// Record one 1-RTT AEAD authentication failure without mutating any key material or phase state.
    // local
    fn ku_fail(ku: QKeyUp) -> KuOpenRes {
        make_kuopenres(
            0,
            -1,
            "",
            0,
            qkeyup_with_rx_fails(ku, al_wrap((qkeyup_rx_fails(ku) + 1))),
            "",
            "",
            None
        )
    }

    /// Pre-derive the next-phase 1-RTT receive (secret . (key . iv)) once per epoch so forged flipped-phase packets do 0 HKDF work.
    pub fn ku_precompute_next_rx(cipher: i64, rx_sec: String) -> (String, (String, String)) {
        if (!al_truthy(&(qc::quic_secret_len_ok(rx_sec)))) {
            cons("", cons("", ""))
        } else {
            let ns = qc::quic_next_app_secret(rx_sec);
            let kv = ku_derive_key_iv(cipher, ns);
            cons(ns, kv)
        }
    }

    /// Unprotect a 1-RTT short header packet with RFC 9001 Section 6 Key Update and Section 6.4 out-of-order
    /// previous-phase key retention; AEAD authentication MUST succeed before any key update is committed.
    /// Uses precomputed next-phase (n-sec, n-key, n-iv) when provided so unauthenticated packets never trigger HKDF.
    pub fn ku_unprotect_1rtt_cached(ku: QKeyUp, cipher: i64, pkt: String, pnoff: i64, end: i64, cur_key: String, cur_iv: String, hp: String, largest: i64, n_sec: String, n_key: String, n_iv: String) -> KuOpenRes {
        let u = qc::unmask_short_cipher(cipher, pkt, pnoff, end, hp, largest);
        if u.is_none() {
            ku_fail(ku)
        } else {
            let pn = qc::unmaskedshort_pn(u);
            let b0 = qc::unmaskedshort_b0(u);
            let kp = ((b0 >> 2) & 1);
            let rxp = qkeyup_rx_phase(ku);
            if (kp == rxp) {
                let pt = qc::open_short_unmasked(cipher, pkt, u, end, cur_key, cur_iv);
                if pt.is_none() {
                    ku_fail(ku)
                } else {
                    let ku2 = (if (pn < qkeyup_first_rx_pn(ku)) { qkeyup_with_first_rx_pn(ku, pn) } else { ku });
                    make_kuopenres(1, pn, pt, b0, ku2, "", "", None)
                }
            } else if (pn < qkeyup_first_rx_pn(ku)) {
                if (qkeyup_prev_rx_key(ku).len() > 0) {
                    let pt = qc::open_short_unmasked(cipher, pkt, u, end, qkeyup_prev_rx_key(ku), qkeyup_prev_rx_iv(ku));
                    if pt.is_none() {
                        ku_fail(ku)
                    } else {
                        make_kuopenres(1, pn, pt, b0, ku, "", "", None)
                    }
                } else {
                    ku_fail(ku)
                }
            } else if (!al_truthy(&(qc::quic_secret_len_ok(qkeyup_rx_sec(ku))))) {
                ku_fail(ku)
            } else {
                let use_cache = ((n_sec.len() > 0) && ((n_key.len() > 0) && (n_iv.len() > 0)));
                let ns = (if al_truthy(&(use_cache)) { n_sec } else { qc::quic_next_app_secret(qkeyup_rx_sec(ku)) });
                let nk = (if al_truthy(&(use_cache)) { n_key } else { head(ku_derive_key_iv(cipher, ns)) });
                let niv = (if al_truthy(&(use_cache)) { n_iv } else { tail(ku_derive_key_iv(cipher, ns)) });
                let pt = qc::open_short_unmasked(cipher, pkt, u, end, nk, niv);
                if pt.is_none() {
                    ku_fail(ku)
                } else {
                    let rot_tx = (!(qkeyup_tx_phase(ku) == kp));
                    let ku2 = make_qkeyup(
                        qkeyup_tx_sec(ku),
                        ns,
                        qkeyup_tx_phase(ku),
                        kp,
                        al_wrap((qkeyup_updates(ku) + 1)),
                        qkeyup_first_tx_pn(ku),
                        pn,
                        cur_key,
                        cur_iv,
                        qkeyup_tx_pkts(ku),
                        qkeyup_rx_fails(ku),
                        qkeyup_integ_limit(ku),
                        qkeyup_conf_limit(ku)
                    );
                    make_kuopenres(2, pn, pt, b0, ku2, nk, niv, rot_tx)
                }
            }
        }
    }

    /// Unprotect a 1-RTT short header packet without a precomputed next-phase key cache (derives on demand).
    pub fn ku_unprotect_1rtt(ku: QKeyUp, cipher: i64, pkt: String, pnoff: i64, end: i64, cur_key: String, cur_iv: String, hp: String, largest: i64) -> KuOpenRes {
        ku_unprotect_1rtt_cached(ku, cipher, pkt, pnoff, end, cur_key, cur_iv, hp, largest, "", "", "")
    }

    /// Live 1-RTT connection key state backed by non-moving wipeable SecretSlots (zero GC traffic secrets/keys).
    pub struct QSlotKu {
        pub cipher: i64,
        pub tx_sec_sl: i64,
        pub rx_sec_sl: i64,
        pub tx_phase: i64,
        pub rx_phase: i64,
        pub updates: i64,
        pub first_tx_pn: i64,
        pub first_rx_pn: i64,
        pub tx_key_sl: i64,
        pub tx_iv: String,
        pub tx_hp_sl: i64,
        pub tx_hp: String,
        pub rx_key_sl: i64,
        pub rx_iv: String,
        pub rx_hp_sl: i64,
        pub rx_hp: String,
        pub prev_rx_key_sl: i64,
        pub prev_rx_iv: String,
        pub next_rx_sec_sl: i64,
        pub next_rx_key_sl: i64,
        pub next_rx_iv: String,
        pub tx_pkts: i64,
        pub rx_fails: i64,
        pub integ_limit: i64,
        pub conf_limit: i64,
    }

    pub fn make_qslotku(cipher: i64, tx_sec_sl: i64, rx_sec_sl: i64, tx_phase: i64, rx_phase: i64, updates: i64, first_tx_pn: i64, first_rx_pn: i64, tx_key_sl: i64, tx_iv: String, tx_hp_sl: i64, tx_hp: String, rx_key_sl: i64, rx_iv: String, rx_hp_sl: i64, rx_hp: String, prev_rx_key_sl: i64, prev_rx_iv: String, next_rx_sec_sl: i64, next_rx_key_sl: i64, next_rx_iv: String, tx_pkts: i64, rx_fails: i64, integ_limit: i64, conf_limit: i64) -> QSlotKu {
        QSlotKu { cipher, tx_sec_sl, rx_sec_sl, tx_phase, rx_phase, updates, first_tx_pn, first_rx_pn, tx_key_sl, tx_iv, tx_hp_sl, tx_hp, rx_key_sl, rx_iv, rx_hp_sl, rx_hp, prev_rx_key_sl, prev_rx_iv, next_rx_sec_sl, next_rx_key_sl, next_rx_iv, tx_pkts, rx_fails, integ_limit, conf_limit }
    }

    /// Outcome of 1-RTT SecretSlot unprotect: status 0 auth fail, 1 cur/prev ok, 2 candidate KU authenticated.
    pub struct SkuOpenRes {
        pub status: i64,
        pub pn: i64,
        pub payload: String,
        pub b0: i64,
        pub ku: QSlotKu,
        pub rotate_tx: bool,
    }

    pub fn make_skuopenres(status: i64, pn: i64, payload: String, b0: i64, ku: QSlotKu, rotate_tx: bool) -> SkuOpenRes {
        SkuOpenRes { status, pn, payload, b0, ku, rotate_tx }
    }

    /// RFC 8446 / 9001 HkdfLabel wire encoding for secret-slot-hkdf-expand / -iv12.
    // local
    fn sku_hkdf_info(out_len: i64, label: String) -> String {
        let full = concat("tls13 ", label);
        concat(bytes_byte(((out_len >> 8) & 255)), bytes_byte((out_len & 255)), bytes_byte(full.len()), full, bytes_byte(0))
    }

    /// Hash algorithm ID (1=SHA-256, 2=SHA-384) and secret length (32/48) for cipher.
    // local
    fn sku_halg(cipher: i64) -> i64 {
        if (cipher == qc::cipher_aes_256_gcm()) {
            2
        } else {
            1
        }
    }

    /// Secret length in bytes (48 for AES-256-GCM-SHA384, 32 otherwise).
    // local
    fn sku_seclen(cipher: i64) -> i64 {
        if (cipher == qc::cipher_aes_256_gcm()) {
            48
        } else {
            32
        }
    }

    /// Wipe a SecretSlot handle if positive and live.
    // local
    fn wipe_if(h: i64) -> bool {
        if ((h > 0) && al_truthy(&(secret_slot_live_p(h)))) {
            secret_slot_wipe_bang(h)
        } else {
            None
        }
    }

    /// Empty SecretSlot 1-RTT key state prior to handshake completion.
    pub fn sku_empty() -> QSlotKu {
        make_qslotku(
            0,
            0,
            0,
            0,
            0,
            0,
            -1,
            0,
            0,
            "",
            0,
            "",
            0,
            "",
            0,
            "",
            0,
            "",
            0,
            0,
            "",
            0,
            0,
            4503599627370496,
            8388608
        )
    }

    /// True iff live 1-RTT TX and RX AEAD SecretSlots are installed.
    pub fn sku_live_p(sk: QSlotKu) -> bool {
        if (qslotku_tx_key_sl(sk) > 0) {
            if al_truthy(&(secret_slot_live_p(qslotku_tx_key_sl(sk)))) {
                (if (qslotku_rx_key_sl(sk) > 0) { secret_slot_live_p(qslotku_rx_key_sl(sk)) } else { None })
            } else {
                None
            }
        } else {
            None
        }
    }

    /// Initialize QSlotKu from initial 1-RTT application traffic secrets, moving all keys/secrets into SecretSlots
    /// and precomputing the next RX key phase directly SecretSlot -> SecretSlot.
    pub fn sku_init(cipher: i64, tx_sec: String, rx_sec: String) -> QSlotKu {
        let halg = (if (rx_sec.len() == 48) { 2 } else { 1 });
        let hl = rx_sec.len();
        let kl = qc::quic_key_len(cipher);
        let t_ss = secret_slot_from_bytes(tx_sec);
        let r_ss = secret_slot_from_bytes(rx_sec);
        let t_ks = secret_slot_hkdf_expand(halg, t_ss, sku_hkdf_info(kl, "quic key"), kl);
        let t_iv = secret_slot_hkdf_iv12(halg, t_ss, sku_hkdf_info(12, "quic iv"));
        let r_ks = secret_slot_hkdf_expand(halg, r_ss, sku_hkdf_info(kl, "quic key"), kl);
        let r_iv = secret_slot_hkdf_iv12(halg, r_ss, sku_hkdf_info(12, "quic iv"));
        let aes128 = (cipher == qc::cipher_aes_128_gcm());
        let t_hps = if al_truthy(&(aes128)) {
            secret_slot_hkdf_expand(halg, t_ss, sku_hkdf_info(16, "quic hp"), 16)
        } else {
            0
        };
        let t_hp = (if al_truthy(&(aes128)) { "" } else { qc::quic_hkdf_label(tx_sec, "quic hp", kl) });
        let r_hps = if al_truthy(&(aes128)) {
            secret_slot_hkdf_expand(halg, r_ss, sku_hkdf_info(16, "quic hp"), 16)
        } else {
            0
        };
        let r_hp = (if al_truthy(&(aes128)) { "" } else { qc::quic_hkdf_label(rx_sec, "quic hp", kl) });
        let nr_ss = secret_slot_hkdf_expand(halg, r_ss, sku_hkdf_info(hl, "quic ku"), hl);
        let nr_ks = secret_slot_hkdf_expand(halg, nr_ss, sku_hkdf_info(kl, "quic key"), kl);
        let nr_iv = secret_slot_hkdf_iv12(halg, nr_ss, sku_hkdf_info(12, "quic iv"));
        make_qslotku(
            cipher,
            t_ss,
            r_ss,
            0,
            0,
            0,
            0,
            0,
            t_ks,
            t_iv,
            t_hps,
            t_hp,
            r_ks,
            r_iv,
            r_hps,
            r_hp,
            0,
            "",
            nr_ss,
            nr_ks,
            nr_iv,
            0,
            0,
            qc::quic_aead_integ_limit(cipher),
            qc::quic_aead_conf_limit(cipher)
        )
    }

    /// True when local 1-RTT Key Update initiation is permitted per RFC 9001 Section 6.2.
    pub fn sku_can_initiate(sk: QSlotKu, largest_acked: i64) -> bool {
        if al_truthy(&(sku_live_p(sk))) {
            if (qslotku_tx_sec_sl(sk) > 0) {
                if al_truthy(&(secret_slot_live_p(qslotku_tx_sec_sl(sk)))) {
                    (
                        (qslotku_tx_phase(sk) == qslotku_rx_phase(sk)) &&
                        ((qslotku_first_tx_pn(sk) >= 0) && (largest_acked >= qslotku_first_tx_pn(sk)))
                    )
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

    /// Deterministically wipe and clear previous-phase 1-RTT RX SecretSlot once 3-PTO window expires.
    pub fn sku_clear_prev_bang(sk: QSlotKu) -> QSlotKu {
        let psl = qslotku_prev_rx_key_sl(sk);
        if (psl <= 0) {
            sk
        } else {
            let _w = wipe_if(psl);
            qslotku_with_prev_rx_iv(qslotku_with_prev_rx_key_sl(sk, 0), "")
        }
    }

    /// Advance local 1-RTT TX SecretSlots to the next key phase directly SecretSlot -> SecretSlot, wiping old TX slots.
    pub fn sku_rotate_tx_bang(sk: QSlotKu, next_pn: i64) -> QSlotKu {
        let cipher = qslotku_cipher(sk);
        let old_ss = qslotku_tx_sec_sl(sk);
        let old_ks = qslotku_tx_key_sl(sk);
        let hl = sku_seclen(cipher);
        let halg = sku_halg(cipher);
        let kl = qc::quic_key_len(cipher);
        let nss = secret_slot_hkdf_expand(halg, old_ss, sku_hkdf_info(hl, "quic ku"), hl);
        let nks = secret_slot_hkdf_expand(halg, nss, sku_hkdf_info(kl, "quic key"), kl);
        let niv = secret_slot_hkdf_iv12(halg, nss, sku_hkdf_info(12, "quic iv"));
        let _w1 = wipe_if(old_ks);
        let _w2 = wipe_if(old_ss);
        make_qslotku(
            cipher,
            nss,
            qslotku_rx_sec_sl(sk),
            (qslotku_tx_phase(sk) ^ 1),
            qslotku_rx_phase(sk),
            qslotku_updates(sk),
            next_pn,
            qslotku_first_rx_pn(sk),
            nks,
            niv,
            qslotku_tx_hp_sl(sk),
            qslotku_tx_hp(sk),
            qslotku_rx_key_sl(sk),
            qslotku_rx_iv(sk),
            qslotku_rx_hp_sl(sk),
            qslotku_rx_hp(sk),
            qslotku_prev_rx_key_sl(sk),
            qslotku_prev_rx_iv(sk),
            qslotku_next_rx_sec_sl(sk),
            qslotku_next_rx_key_sl(sk),
            qslotku_next_rx_iv(sk),
            0,
            qslotku_rx_fails(sk),
            qslotku_integ_limit(sk),
            qslotku_conf_limit(sk)
        )
    }

    /// Increment the count of packets encrypted under the current 1-RTT TX SecretSlot.
    pub fn sku_inc_tx_pkts(sk: QSlotKu) -> QSlotKu {
        qslotku_with_tx_pkts(sk, al_wrap((qslotku_tx_pkts(sk) + 1)))
    }

    /// Record one 1-RTT AEAD authentication failure without mutating any SecretSlot.
    // local
    fn sku_fail(sk: QSlotKu) -> SkuOpenRes {
        make_skuopenres(0, -1, "", 0, qslotku_with_rx_fails(sk, al_wrap((qslotku_rx_fails(sk) + 1))), None)
    }

    /// Unprotect a 1-RTT packet using SecretSlot current/prev/next keys WITHOUT committing a candidate Key Update
    /// until caller passes state/reserved-bit/dup-PN checks (zero SecretSlot mutation on rejected candidate).
    pub fn sku_unprotect_1rtt(sk: QSlotKu, pkt: String, pnoff: i64, end: i64, largest: i64) -> SkuOpenRes {
        if (!al_truthy(&(sku_live_p(sk)))) {
            sku_fail(sk)
        } else {
            let cipher = qslotku_cipher(sk);
            let u = qc::unmask_short_slot_cipher(
                cipher,
                pkt,
                pnoff,
                end,
                qslotku_rx_hp_sl(sk),
                qslotku_rx_hp(sk),
                largest
            );
            if u.is_none() {
                sku_fail(sk)
            } else {
                let pn = qc::unmaskedshort_pn(u);
                let b0 = qc::unmaskedshort_b0(u);
                let kp = ((b0 >> 2) & 1);
                let rxp = qslotku_rx_phase(sk);
                if (kp == rxp) {
                    let pt = qc::open_short_slot_unmasked(cipher, pkt, u, end, qslotku_rx_key_sl(sk), qslotku_rx_iv(sk));
                    if pt.is_none() {
                        sku_fail(sk)
                    } else {
                        let sk2 = (if (pn < qslotku_first_rx_pn(sk)) { qslotku_with_first_rx_pn(sk, pn) } else { sk });
                        make_skuopenres(1, pn, pt, b0, sk2, None)
                    }
                } else if (pn < qslotku_first_rx_pn(sk)) {
                    if (qslotku_prev_rx_key_sl(sk) > 0) {
                        let pt = qc::open_short_slot_unmasked(
                            cipher,
                            pkt,
                            u,
                            end,
                            qslotku_prev_rx_key_sl(sk),
                            qslotku_prev_rx_iv(sk)
                        );
                        if pt.is_none() {
                            sku_fail(sk)
                        } else {
                            make_skuopenres(1, pn, pt, b0, sk, None)
                        }
                    } else {
                        sku_fail(sk)
                    }
                } else if ((qslotku_next_rx_key_sl(sk) <= 0) ||
                    (!al_truthy(&(secret_slot_live_p(qslotku_next_rx_key_sl(sk)))))) {
                    sku_fail(sk)
                } else {
                    let pt = qc::open_short_slot_unmasked(
                        cipher,
                        pkt,
                        u,
                        end,
                        qslotku_next_rx_key_sl(sk),
                        qslotku_next_rx_iv(sk)
                    );
                    if pt.is_none() {
                        sku_fail(sk)
                    } else {
                        make_skuopenres(2, pn, pt, b0, sk, (!(qslotku_tx_phase(sk) == kp)))
                    }
                }
            }
        }
    }

    /// Commit an authenticated candidate 1-RTT Key Update: wipes old rx-sec & old prev-rx-key SecretSlots,
    /// moves current rx-key into prev-rx-key, promotes next-rx -> current, precomputes fresh next-rx directly
    /// SecretSlot -> SecretSlot, and rotates TX if rotate-tx is true.
    pub fn sku_commit_rx_bang(sk: QSlotKu, pn: i64, rot_tx: bool, next_tx_pn: i64) -> QSlotKu {
        let cipher = qslotku_cipher(sk);
        let hl = sku_seclen(cipher);
        let halg = sku_halg(cipher);
        let kl = qc::quic_key_len(cipher);
        let new_rx_ss = qslotku_next_rx_sec_sl(sk);
        let new_rx_ks = qslotku_next_rx_key_sl(sk);
        let new_rx_iv = qslotku_next_rx_iv(sk);
        let _w1 = wipe_if(qslotku_rx_sec_sl(sk));
        let _w2 = wipe_if(qslotku_prev_rx_key_sl(sk));
        let nn_ss = secret_slot_hkdf_expand(halg, new_rx_ss, sku_hkdf_info(hl, "quic ku"), hl);
        let nn_ks = secret_slot_hkdf_expand(halg, nn_ss, sku_hkdf_info(kl, "quic key"), kl);
        let nn_iv = secret_slot_hkdf_iv12(halg, nn_ss, sku_hkdf_info(12, "quic iv"));
        let sk1 = make_qslotku(
            cipher,
            qslotku_tx_sec_sl(sk),
            new_rx_ss,
            qslotku_tx_phase(sk),
            (qslotku_rx_phase(sk) ^ 1),
            al_wrap((qslotku_updates(sk) + 1)),
            qslotku_first_tx_pn(sk),
            pn,
            qslotku_tx_key_sl(sk),
            qslotku_tx_iv(sk),
            qslotku_tx_hp_sl(sk),
            qslotku_tx_hp(sk),
            new_rx_ks,
            new_rx_iv,
            qslotku_rx_hp_sl(sk),
            qslotku_rx_hp(sk),
            qslotku_rx_key_sl(sk),
            qslotku_rx_iv(sk),
            nn_ss,
            nn_ks,
            nn_iv,
            qslotku_tx_pkts(sk),
            qslotku_rx_fails(sk),
            qslotku_integ_limit(sk),
            qslotku_conf_limit(sk)
        );
        if al_truthy(&(rot_tx)) {
            sku_rotate_tx_bang(sk1, next_tx_pn)
        } else {
            sk1
        }
    }

    /// Protect a 1-RTT short header packet directly from QSlotKu TX SecretSlots (optional 1200 B path padding).
    pub fn sku_protect_1rtt(sk: QSlotKu, dcid: String, pn: i64, la: i64, raw: String, pad_path: bool) -> String {
        if (!al_truthy(&(sku_live_p(sk)))) {
            ""
        } else {
            let payload = (if al_truthy(&(pad_path)) { w::pad_short_1200(raw, dcid.len(), pn, la) } else { raw });
            qc::protect_short_slot_cipher(
                qslotku_cipher(sk),
                qslotku_tx_phase(sk),
                dcid,
                pn,
                la,
                payload,
                qslotku_tx_key_sl(sk),
                qslotku_tx_iv(sk),
                qslotku_tx_hp_sl(sk),
                qslotku_tx_hp(sk)
            )
        }
    }

    /// Build a padded migration probe packet directly from QSlotKu TX SecretSlots if anti-amplification permits.
    pub fn sku_mig_finish_probe(p1: qcc::Qpath, sk: QSlotKu, dcid: String, pn: i64, la: i64, raw: String) -> (qcc::Qpath, bool) {
        let ppkt = sku_protect_1rtt(sk, dcid, pn, la, raw, qcc::path_amp_ok(p1, 1200));
        let ok = (if (ppkt.len() > 0) { qcc::path_amp_ok(p1, ppkt.len()) } else { None });
        cons(
            if al_truthy(&(ok)) {
                qcc::qpath_with_probe(qcc::path_add_tx(p1, ppkt.len()), ppkt)
            } else {
                p1
            },
            ok
        )
    }

    /// Deterministically wipe (store-rel + fence) every live SecretSlot owned by QSlotKu.
    pub fn sku_wipe_bang(sk: QSlotKu) -> QSlotKu {
        let _1 = wipe_if(qslotku_tx_sec_sl(sk));
        let _2 = wipe_if(qslotku_rx_sec_sl(sk));
        let _3 = wipe_if(qslotku_tx_key_sl(sk));
        let _4 = wipe_if(qslotku_rx_key_sl(sk));
        let _5 = wipe_if(qslotku_prev_rx_key_sl(sk));
        let _6 = wipe_if(qslotku_next_rx_sec_sl(sk));
        let _7 = wipe_if(qslotku_next_rx_key_sl(sk));
        let _8 = wipe_if(qslotku_tx_hp_sl(sk));
        let _9 = wipe_if(qslotku_rx_hp_sl(sk));
        sku_empty()
    }

    /// Outcome of processing one TLS 1.3 handshake message inside QUIC CRYPTO frames.
    pub struct HsStepRes {
        pub err: i64,
        pub reason: String,
        pub hs: w::Qhs,
        pub flow: w::Qflow,
        pub c0: String,
        pub c1: String,
        pub hs_tx: String,
        pub hs_rx: String,
        pub ap_tx: String,
        pub ap_rx: String,
        pub est: bool,
        pub discard: i64,
    }

    pub fn make_hsstepres(err: i64, reason: String, hs: w::Qhs, flow: w::Qflow, c0: String, c1: String, hs_tx: String, hs_rx: String, ap_tx: String, ap_rx: String, est: bool, discard: i64) -> HsStepRes {
        HsStepRes { err, reason, hs, flow, c0, c1, hs_tx, hs_rx, ap_tx, ap_rx, est, discard }
    }

    /// Construct an error handshake step result.
    // local
    fn hs_err(code: i64, reason: String, hs: w::Qhs, fl: w::Qflow) -> HsStepRes {
        make_hsstepres(code, reason, hs, fl, "", "", "", "", "", "", None, 0)
    }

    /// Construct a successful handshake step result updating only hs and flow.
    // local
    fn hs_ok(hs: w::Qhs, fl: w::Qflow) -> HsStepRes {
        make_hsstepres(-1, "", hs, fl, "", "", "", "", "", "", None, 0)
    }

    /// Drop ephemeral private material, handshake secrets, and transcript once handshake completes so live QHs cannot
    /// reconstruct initial 1-RTT secrets after key updates.
    // local
    fn qhs_scrub(hs: w::Qhs, step: i64) -> w::Qhs {
        w::make_qhs(
            "",
            "",
            "",
            "",
            "",
            "",
            "",
            w::qhs_peer_key(hs),
            step,
            w::qhs_cipher(hs),
            w::qhs_cipher_pref(hs)
        )
    }

    /// Client: ServerHello -> cipher suite, X25519/X25519MLKEM768 secret, handshake traffic secrets.
    // local
    fn hs_cli_sh(hs: w::Qhs, fl: w::Qflow, body: String, raw: String) -> HsStepRes {
        let sh = qc::tls_parse_sh(body, w::qhs_cipher_pref(hs));
        if sh.is_none() {
            hs_err(306, "bad ServerHello", hs, fl)
        } else {
            let cipher = head(sh);
            let shared = qc::quic_cli_kex(w::qhs_priv(hs), tail(sh));
            if (shared.len() == 0) {
                hs_err(303, "degenerate key share", hs, fl)
            } else {
                let tr = concat(w::qhs_transcript(hs), raw);
                let sec = w::hs_secrets(shared, tc::tls_th(cipher, tr));
                let hs2 = w::qhs_with_priv(
                    w::qhs_with_cipher(
                        w::qhs_with_step(
                            w::qhs_with_s_hs(
                                w::qhs_with_c_hs(w::qhs_with_hs_secret(w::qhs_with_transcript(hs, tr), nth(0, sec)), nth(1, sec)),
                                nth(2, sec)
                            ),
                            1
                        ),
                        cipher
                    ),
                    ""
                );
                make_hsstepres(-1, "", hs2, fl, "", "", nth(1, sec), nth(2, sec), "", "", None, 0)
            }
        }
    }

    /// Client: EncryptedExtensions -> ALPN check and peer transport parameters.
    // local
    fn hs_cli_ee(hs: w::Qhs, fl: w::Qflow, alpn: String, dcid: String, odcid: String, body: String, raw: String) -> HsStepRes {
        let ee = qc::tls_parse_ee(body);
        if ee.is_none() {
            hs_err(306, "bad EncryptedExtensions", hs, fl)
        } else {
            let tpm = w::decode_tp(tail(ee), 0, HashMap::new());
            if (!(head(ee) == alpn)) {
                hs_err(376, "ALPN mismatch", hs, fl)
            } else if tpm.is_none() {
                hs_err(8, "malformed transport parameters", hs, fl)
            } else {
                let fl2 = w::peer_tp_flow(tpm, fl, true, dcid, odcid);
                if fl2.is_none() {
                    hs_err(8, "transport parameter error", hs, fl)
                } else {
                    hs_ok(w::qhs_with_step(w::qhs_with_transcript(hs, concat(w::qhs_transcript(hs), raw)), 2), fl2)
                }
            }
        }
    }

    /// Client: Certificate (X.509 DER Ed25519 or ML-DSA-44/65/87) -> extract the leaf public key and verify the pin.
    // local
    fn hs_cli_cert(hs: w::Qhs, fl: w::Qflow, pin: String, body: String, raw: String) -> HsStepRes {
        let ck = qc::tls_parse_cert_key(body);
        let pub_ = (if ck.is_none() { "" } else { tail(ck) });
        if (pub_.len() == 0) {
            hs_err(298, "bad certificate", hs, fl)
        } else if ((pin.len() > 0) && (!(pin == pub_))) {
            hs_err(298, "server key does not match pin", hs, fl)
        } else {
            hs_ok(w::qhs_with_step(
                w::qhs_with_peer_key(w::qhs_with_transcript(hs, concat(w::qhs_transcript(hs), raw)), pub_),
                3
            ), fl)
        }
    }

    /// Client: CertificateVerify -> Ed25519 or ML-DSA proof of possession over the suite's transcript hash.
    // local
    fn hs_cli_cv(hs: w::Qhs, fl: w::Qflow, body: String, raw: String) -> HsStepRes {
        let th = tc::tls_th(w::qhs_cipher(hs), w::qhs_transcript(hs));
        let cv = qc::tls_parse_cv(body);
        if (cv.is_none() ||
            (!(al_truthy(&(qc::quic_cv_verify(w::qhs_peer_key(hs), head(cv), tail(cv), th)))))) {
            hs_err(307, "CertificateVerify failed", hs, fl)
        } else {
            hs_ok(w::qhs_with_step(w::qhs_with_transcript(hs, concat(w::qhs_transcript(hs), raw)), 4), fl)
        }
    }

    /// Client: server Finished -> 1-RTT secrets, client Finished, discard Initial space.
    // local
    fn hs_cli_fin(hs: w::Qhs, fl: w::Qflow, body: String, raw: String) -> HsStepRes {
        let expect = w::finished_mac(w::qhs_s_hs(hs), tc::tls_th(w::qhs_cipher(hs), w::qhs_transcript(hs)));
        if (!(al_truthy(&(w::ct_eq(body, expect))))) {
            hs_err(307, "server Finished mismatch", hs, fl)
        } else {
            let tr = concat(w::qhs_transcript(hs), raw);
            let th = tc::tls_th(w::qhs_cipher(hs), tr);
            let aps = w::ap_secrets(w::qhs_hs_secret(hs), th);
            let cfin = w::hs_wrap(20, w::finished_mac(w::qhs_c_hs(hs), th));
            let hs2 = qhs_scrub(hs, 5);
            make_hsstepres(-1, "", hs2, fl, "", cfin, "", "", head(aps), tail(aps), true, 1)
        }
    }

    /// Server: ClientHello -> ServerHello, full server flight, handshake and 1-RTT traffic secrets.
    // local
    fn hs_srv_ch(hs: w::Qhs, fl: w::Qflow, alpn: String, seed: String, pub_: String, dcid: String, odcid: String, local_tp: String, body: String, raw: String) -> HsStepRes {
        let ch = qc::tls_parse_ch(body, alpn, w::qhs_cipher_pref(hs));
        if (!(qc::tlschparsed_err(ch) == 0)) {
            hs_err(qc::tlschparsed_err(ch), "bad ClientHello", hs, fl)
        } else {
            let tpm = w::decode_tp(qc::tlschparsed_tp(ch), 0, HashMap::new());
            let kx = qc::quic_srv_kex(w::qhs_priv(hs), qc::tlschparsed_peer_pub(ch));
            if tpm.is_none() {
                hs_err(8, "malformed transport parameters", hs, fl)
            } else if (tail(kx).len() == 0) {
                hs_err(303, "degenerate key share", hs, fl)
            } else if (!(al_truthy(&(qc::tls_ch_sig_offered(body, qc::quic_server_scheme(seed, pub_)))))) {
                hs_err(296, "no common signature algorithm", hs, fl)
            } else {
                let fl2 = w::peer_tp_flow(tpm, fl, None, dcid, odcid);
                if fl2.is_none() {
                    hs_err(8, "transport parameter error", hs, fl)
                } else {
                    let cipher = qc::tlschparsed_cipher(ch);
                    let sh = qc::tls_build_sh(w::qhs_random(hs), qc::tlschparsed_session_id(ch), cipher, head(kx));
                    let tr1 = concat(raw, sh);
                    let sec = w::hs_secrets(tail(kx), tc::tls_th(cipher, tr1));
                    let ee = qc::tls_build_ee(qc::tlschparsed_alpn(ch), local_tp);
                    let cert = qc::tls_build_cert(qc::quic_server_cert(seed, pub_));
                    let tr2 = concat(tr1, ee, cert);
                    let cv = qc::quic_server_cv(
                        seed,
                        pub_,
                        tc::tls_th(cipher, tr2),
                        tls::hkdf_expand_label(w::qhs_priv(hs), "quic mldsa rnd", "", 32)
                    );
                    let tr3 = concat(tr2, cv);
                    let sfin = w::hs_wrap(20, w::finished_mac(nth(2, sec), tc::tls_th(cipher, tr3)));
                    let tr4 = concat(tr3, sfin);
                    let aps = w::ap_secrets(nth(0, sec), tc::tls_th(cipher, tr4));
                    let hs2 = w::qhs_with_priv(
                        w::qhs_with_cipher(
                            w::qhs_with_step(
                                w::qhs_with_s_hs(
                                    w::qhs_with_c_hs(w::qhs_with_hs_secret(w::qhs_with_transcript(hs, tr4), nth(0, sec)), nth(1, sec)),
                                    nth(2, sec)
                                ),
                                11
                            ),
                            cipher
                        ),
                        ""
                    );
                    make_hsstepres(
                        -1,
                        "",
                        hs2,
                        fl2,
                        sh,
                        concat(ee, cert, cv, sfin),
                        nth(2, sec),
                        nth(1, sec),
                        tail(aps),
                        head(aps),
                        None,
                        0
                    )
                }
            }
        }
    }

    /// Server: client Finished -> verify MAC, scrub handshake secrets, and mark handshake established.
    // local
    fn hs_srv_fin(hs: w::Qhs, fl: w::Qflow, body: String) -> HsStepRes {
        let expect = w::finished_mac(w::qhs_c_hs(hs), tc::tls_th(w::qhs_cipher(hs), w::qhs_transcript(hs)));
        if (!(al_truthy(&(w::ct_eq(body, expect))))) {
            hs_err(307, "client Finished mismatch", hs, fl)
        } else {
            make_hsstepres(-1, "", qhs_scrub(hs, 12), fl, "", "", "", "", "", "", true, 2)
        }
    }

    /// Dispatch one complete TLS 1.3 handshake message by role, space, and expected step.
    pub fn hs_step_msg(cl: bool, i: i64, mt: i64, hs: w::Qhs, fl: w::Qflow, alpn: String, seed: String, pub_: String, dcid: String, odcid: String, local_tp: String, body: String, raw: String) -> HsStepRes {
        let step = w::qhs_step(hs);
        if (al_truthy(&(cl)) && (i == 0) && (mt == 2) && (step == 0)) {
            hs_cli_sh(hs, fl, body, raw)
        } else if (al_truthy(&(cl)) && (i == 1) && (mt == 8) && (step == 1)) {
            hs_cli_ee(hs, fl, alpn, dcid, odcid, body, raw)
        } else if (al_truthy(&(cl)) && (i == 1) && (mt == 11) && (step == 2)) {
            hs_cli_cert(hs, fl, pub_, body, raw)
        } else if (al_truthy(&(cl)) && (i == 1) && (mt == 15) && (step == 3)) {
            hs_cli_cv(hs, fl, body, raw)
        } else if (al_truthy(&(cl)) && (i == 1) && (mt == 20) && (step == 4)) {
            hs_cli_fin(hs, fl, body, raw)
        } else if ((!al_truthy(&(cl))) && (i == 0) && (mt == 1) && (step == 10)) {
            hs_srv_ch(hs, fl, alpn, seed, pub_, dcid, odcid, local_tp, body, raw)
        } else if ((!al_truthy(&(cl))) && (i == 1) && (mt == 20) && (step == 11)) {
            hs_srv_fin(hs, fl, body)
        } else {
            hs_err(266, "unexpected handshake message", hs, fl)
        }
    }

    /// Result of validating a receive- or send-side stream frame and opening implicit peer streams.
    pub struct StreamPartRes {
        pub err: i64,
        pub msg: String,
        pub streams: HashMap<i64, w::Qstream>,
        pub new: Vec<i64>,
        pub flow: w::Qflow,
    }

    pub fn make_streampartres(err: i64, msg: String, streams: HashMap<i64, w::Qstream>, new: Vec<i64>, flow: w::Qflow) -> StreamPartRes {
        StreamPartRes { err, msg, streams, new, flow }
    }

    /// Implicitly open peer streams of one type with indices from..to in O(n) via reversed accumulation (RFC 9000 3.2).
    // local
    fn open_peer_acc(cl: bool, uni: bool, from: i64, to: i64, msd: i64, sm: HashMap<i64, w::Qstream>, acc: Vec<i64>, ns: Vec<i64>, fl: w::Qflow) -> StreamPartRes {
        if (from > to) {
            make_streampartres(
                -1,
                "",
                sm,
                append(ns, reverse(acc)),
                if al_truthy(&(uni)) {
                    w::qflow_with_peer_uni_count(fl, al_wrap((to + 1)))
                } else {
                    w::qflow_with_peer_bidi_count(fl, al_wrap((to + 1)))
                }
            )
        } else {
            let sid = al_wrap((al_wrap((from * 4)) + al_wrap(((if al_truthy(&(cl)) { 1 } else { 0 }) + (if al_truthy(&(uni)) { 2 } else { 0 })))));
            let st = w::new_stream(sid, (if al_truthy(&(uni)) { 0 } else { w::qflow_peer_sd_bl(fl) }), msd);
            open_peer_acc(cl, uni, al_wrap((from + 1)), to, msd, map_put(sm, sid, st), cons(sid, acc), ns, fl)
        }
    }

    /// Implicitly open peer streams of one type with indices from..to (RFC 9000 Section 3.2).
    // local
    fn open_peer_loop(cl: bool, uni: bool, from: i64, to: i64, msd: i64, sm: HashMap<i64, w::Qstream>, ns: Vec<i64>, fl: w::Qflow) -> StreamPartRes {
        open_peer_acc(cl, uni, from, to, msd, sm, None, ns, fl)
    }

    /// Validate a receive-side (send-side = nil) or send-side (send-side = t) stream frame,
    /// enforcing direction/limits and opening implicit peer streams as required by RFC 9000 Section 3.2.
    pub fn stream_part_check(cl: bool, send_side: bool, sid: i64, what: String, msd: i64, sm: HashMap<i64, w::Qstream>, ns: Vec<i64>, fl: w::Qflow) -> StreamPartRes {
        let local = ((sid & 1) == (if al_truthy(&(cl)) { 0 } else { 1 }));
        let uni = w::uni_sid(sid);
        let idx = (sid >> 2);
        if ((!al_truthy(&(send_side))) && al_truthy(&(local)) && al_truthy(&(uni))) {
            make_streampartres(5, concat(what, " on send-only stream"), sm, ns, fl)
        } else if (al_truthy(&(send_side)) && al_truthy(&(uni)) && (!al_truthy(&(local)))) {
            make_streampartres(5, concat(what, " on receive-only stream"), sm, ns, fl)
        } else if sm.contains_key(sid) {
            make_streampartres(-1, "", sm, ns, fl)
        } else if al_truthy(&(local)) {
            let nxt = if (al_truthy(&(send_side)) && al_truthy(&(uni))) {
                w::qflow_next_uni(fl)
            } else {
                w::qflow_next_bidi(fl)
            };
            if (idx < nxt) {
                make_streampartres(-1, "", sm, ns, fl)
            } else {
                make_streampartres(5, concat(what, " on unopened stream"), sm, ns, fl)
            }
        } else {
            let cnt = if ((!al_truthy(&(send_side))) && al_truthy(&(uni))) {
                w::qflow_peer_uni_count(fl)
            } else {
                w::qflow_peer_bidi_count(fl)
            };
            let lim = if ((!al_truthy(&(send_side))) && al_truthy(&(uni))) {
                w::qflow_our_max_uni(fl)
            } else {
                w::qflow_our_max_bidi(fl)
            };
            if (idx < cnt) {
                make_streampartres(-1, "", sm, ns, fl)
            } else if (idx >= lim) {
                make_streampartres(4, "stream limit exceeded", sm, ns, fl)
            } else {
                open_peer_loop(cl, (if (!al_truthy(&(send_side))) { uni } else { None }), cnt, idx, msd, sm, ns, fl)
            }
        }
    }

    /// Build a padded RFC 9000 Section 8.2.1 1-RTT migration probe packet if candidate-path budget allows.
    pub fn mig_build_probe(cipher: i64, phase: i64, dcid: String, pn: i64, la: i64, raw: String, key: String, iv: String, hp: String, pad1200: bool) -> String {
        let pl = (if al_truthy(&(pad1200)) { w::pad_short_1200(raw, dcid.len(), pn, la) } else { raw });
        qc::protect_short_cipher(cipher, phase, dcid, pn, la, pl, key, iv, hp)
    }

    /// Fold newly acknowledged packets ps (in order) through CUBIC.
    // local
    fn ack_cc_fold<F>(cc: w::Qcong, ps: Vec<w::Qsent<F>>, now: i64) -> w::Qcong {
        if ps.is_none() {
            cc
        } else {
            ack_cc_fold(qcc::cubic_on_ack(cc, head(ps), now), tail(ps), now)
        }
    }

    /// Retire the packets ps that the ACK ranges rs cover from SentTree (one O(log n) range cut per ACK range,
    /// not one delete per packet) and fold them through CUBIC, without copying QConn.
    pub fn ack_fold<F>(sent: w::Senttree<F>, cc: w::Qcong, ps: Vec<w::Qsent<F>>, rs: Vec<(i64, i64)>, now: i64) -> (w::Senttree<F>, w::Qcong) {
        cons(w::sn_del_acked(sent, rs), ack_cc_fold(cc, ps, now))
    }

    /// True when both receive and transmit directions of stream st are finished so it can be garbage collected.
    pub fn stream_gc_ready(st: w::Qstream, local: bool, uni: bool) -> bool {
        if al_truthy(&(al_or(
                (if al_truthy(&(uni)) { local } else { None }),
                || al_or(w::qstream_fin_delivered(st), || (w::qstream_rx_reset(st) >= 0))
            ))) {
            al_or(
                (if al_truthy(&(uni)) { (!al_truthy(&(local))) } else { None }),
                || al_or(w::qstream_tx_reset(st), || w::stream_tx_done(st))
            )
        } else {
            None
        }
    }

    /// Result of pulling up to max-bytes of ready stream chunks (fitting within the 4 KiB actor message slab).
    pub struct RxPull {
        pub data: String,
        pub rest: Vec<String>,
        pub rest_len: i64,
        pub fin: bool,
    }

    pub fn make_rxpull(data: String, rest: Vec<String>, rest_len: i64, fin: bool) -> RxPull {
        RxPull { data, rest, rest_len, fin }
    }

    /// Take leading chunks from forward-ordered xs up to max-bytes (always taking at least one chunk).
    // local
    fn take_rx_chunks(xs: Vec<String>, max_b: i64, got: i64, acc: Vec<String>) -> (Vec<String>, Vec<String>) {
        if xs.is_none() {
            cons(reverse(acc), None)
        } else {
            let c = head(xs);
            let n = c.len();
            if ((!acc.is_none()) && (al_wrap((got + n)) > max_b)) {
                cons(reverse(acc), xs)
            } else {
                take_rx_chunks(tail(xs), max_b, al_wrap((got + n)), cons(c, acc))
            }
        }
    }

    /// Pull up to max-b bytes from reversed ready queue rq (total length rlen), preserving chunk order.
    pub fn pull_rx_chunks(rq: Vec<String>, rlen: i64, fin_all: bool, max_b: i64) -> RxPull {
        if rq.is_none() {
            make_rxpull("", None, 0, fin_all)
        } else if (rlen <= max_b) {
            let data = (if tail(rq).is_none() { head(rq) } else { bytes_concat(reverse(rq)) });
            make_rxpull(data, None, 0, fin_all)
        } else {
            let fwd = reverse(rq);
            let tk = take_rx_chunks(fwd, max_b, 0, None);
            let taken = head(tk);
            let rem = tail(tk);
            let data = (if tail(taken).is_none() { head(taken) } else { bytes_concat(taken) });
            make_rxpull(
                data,
                reverse(rem),
                al_wrap((rlen - data.len())),
                (if al_truthy(&(fin_all)) { rem.is_none() } else { None })
            )
        }
    }

    /// Stream st with its whole send side replaced in one record copy: head chunk, read position in it, forward
    /// (q) and reversed (rq) tail chunks, unsent byte total, next send offset, FIN requested and FIN sent.
    // local
    fn with_tx(st: w::Qstream, head_2: String, pos: i64, q: Vec<String>, rq: Vec<String>, unsent: i64, off: i64, fin: bool, fin_sent: bool) -> w::Qstream {
        w::make_qstream(
            w::qstream_id(st),
            head_2,
            pos,
            q,
            rq,
            unsent,
            off,
            fin,
            fin_sent,
            w::qstream_tx_max(st),
            w::qstream_tx_reset(st),
            w::qstream_rx_chunks(st),
            w::qstream_rx_off(st),
            w::qstream_rx_ready(st),
            w::qstream_rx_ready_len(st),
            w::qstream_rx_fin(st),
            w::qstream_rx_high(st),
            w::qstream_rx_max(st),
            w::qstream_rx_read(st),
            w::qstream_rx_reset(st),
            w::qstream_fin_delivered(st)
        )
    }

    /// Append outbound data (and a latched FIN) onto st in O(1): an empty queue takes data as its head chunk, a busy
    /// one conses it onto the reversed tail; an empty write stores no chunk and returns st itself when FIN is unchanged.
    pub fn stream_append_tx(st: w::Qstream, data: String, fin: bool) -> w::Qstream {
        let n = data.len();
        let u = w::qstream_tx_unsent(st);
        let f = al_or(w::qstream_tx_fin(st), || fin);
        if (n == 0) {
            if al_eq(f, w::qstream_tx_fin(st)) {
                st
            } else {
                w::qstream_with_tx_fin(st, f)
            }
        } else if (u == 0) {
            with_tx(st, data, 0, None, None, n, w::qstream_tx_off(st), f, w::qstream_tx_fin_sent(st))
        } else {
            with_tx(st, w::qstream_tx_head(st), w::qstream_tx_pos(st), w::qstream_tx_q(st), cons(data, w::qstream_tx_rq(st)), al_wrap((u + n)), w::qstream_tx_off(st), f, w::qstream_tx_fin_sent(st))
        }
    }

    /// Abandon the send side (RFC 9000 Section 3.1 "Reset Sent"): mark st reset and drop every queued chunk.
    pub fn stream_reset_tx(st: w::Qstream) -> w::Qstream {
        w::qstream_with_tx_reset(
            with_tx(st, "", 0, None, None, 0, w::qstream_tx_off(st), w::qstream_tx_fin(st), w::qstream_tx_fin_sent(st)),
            true
        )
    }

    /// Bytes taken off the front of a send queue and the queue (head, pos, q, rq) left behind.
    pub struct TxTake {
        pub data: String,
        pub head: String,
        pub pos: i64,
        pub q: Vec<String>,
        pub rq: Vec<String>,
    }

    pub fn make_txtake(data: String, head: String, pos: i64, q: Vec<String>, rq: Vec<String>) -> TxTake {
        TxTake { data, head, pos, q, rq }
    }

    /// One frame payload from the reversed pieces ps (zero-copy when a single piece).
    // local
    fn txq_join(ps: Vec<String>) -> String {
        if tail(ps).is_none() {
            head(ps)
        } else {
            bytes_concat(reverse(ps))
        }
    }

    /// Take n > 0 bytes from pos of head on, then from q, then from rq reversed once per refill (amortized O(1) per chunk);
    /// pieces holds earlier parts newest first. A whole unread head passes through uncopied; an emptied queue leaves "".
    // local
    fn txq_take(head_2: String, pos: i64, q: Vec<String>, rq: Vec<String>, n: i64, pieces: Vec<String>) -> TxTake {
        let hl = head_2.len();
        let r = al_wrap((hl - pos));
        if (n < r) {
            make_txtake(
                txq_join(cons(
                    (&head_2[pos..al_wrap((pos + n))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    pieces
                )),
                head_2,
                al_wrap((pos + n)),
                q,
                rq
            )
        } else {
            let ps = cons(
                if (pos == 0) {
                    head_2
                } else {
                    (&head_2[pos..hl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                },
                pieces
            );
            let fq = (if q.is_none() { reverse(rq) } else { q });
            let frq = (if q.is_none() { None } else { rq });
            if fq.is_none() {
                make_txtake(txq_join(ps), "", 0, None, None)
            } else if (n == r) {
                make_txtake(txq_join(ps), head(fq), 0, tail(fq), frq)
            } else {
                txq_take(head(fq), 0, tail(fq), frq, al_wrap((n - r)), ps)
            }
        }
    }

    /// Result of carving one STREAM frame payload out of a stream within room and flow credit.
    pub struct FillStep {
        pub ok: bool,
        pub st: w::Qstream,
        pub fl: w::Qflow,
        pub off: i64,
        pub data: String,
        pub fin: bool,
        pub used: i64,
        pub more: bool,
    }

    pub fn make_fillstep(ok: bool, st: w::Qstream, fl: w::Qflow, off: i64, data: String, fin: bool, used: i64, more: bool) -> FillStep {
        FillStep { ok, st, fl, off, data, fin, used, more }
    }

    /// Carve one STREAM frame out of st within room bytes and stream/connection flow credit, coalescing across
    /// queued chunk boundaries; FIN rides on the frame that drains the queue (or alone once it is empty).
    pub fn fill_one_stream(st: w::Qstream, fl: w::Qflow, sid: i64, room: i64) -> FillStep {
        let rem = w::qstream_tx_unsent(st);
        let off = w::qstream_tx_off(st);
        let hdr = al_wrap((3 + al_wrap((w::vlq_len(sid) + (if (off > 0) { w::vlq_len(off) } else { 0 })))));
        let credit = w::imin(
            al_wrap((w::qstream_tx_max(st) - off)),
            al_wrap((w::qflow_peer_max_data(fl) - w::qflow_tx_data(fl)))
        );
        let n = w::imax(0, w::imin(w::imin(rem, credit), al_wrap((room - hdr))));
        let fin_now = if al_truthy(&(w::qstream_tx_fin(st))) {
            ((!al_truthy(&(w::qstream_tx_fin_sent(st)))) && (n == rem))
        } else {
            None
        };
        if (al_truthy(&(w::qstream_tx_reset(st))) ||
            (room < hdr) ||
            ((n == 0) && (!al_truthy(&(fin_now))))) {
            make_fillstep(None, st, fl, off, "", None, 0, None)
        } else {
            let tk = if (n > 0) {
                txq_take(w::qstream_tx_head(st), w::qstream_tx_pos(st), w::qstream_tx_q(st), w::qstream_tx_rq(st), n, None)
            } else {
                make_txtake("", "", 0, None, None)
            };
            let d = txtake_data(tk);
            let m = d.len();
            let st2 = with_tx(st, txtake_head(tk), txtake_pos(tk), txtake_q(tk), txtake_rq(tk), al_wrap((rem - m)), al_wrap((off + m)), w::qstream_tx_fin(st), al_or(w::qstream_tx_fin_sent(st), || fin_now));
            let fl2 = w::qflow_with_tx_data(fl, al_wrap((w::qflow_tx_data(fl) + m)));
            make_fillstep(true, st2, fl2, off, d, fin_now, al_wrap((hdr + m)), w::stream_sendable(st2))
        }
    }

    /// Split a payload string into <= chunk-sz pieces so cross-actor stream sends hit the 4 KiB slab cache.
    // local
    fn split_chunks_loop(s: String, pos: i64, n: i64, csz: i64, acc: Vec<String>) -> Vec<String> {
        if (pos >= n) {
            reverse(acc)
        } else {
            let e = w::imin(n, al_wrap((pos + csz)));
            split_chunks_loop(s, e, n, csz, cons((&s[pos..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
        }
    }

    /// Split s into <= csz byte slices (zero-copy single-element list when csz <= 0 or (len s) <= csz).
    pub fn split_send_chunks(s: String, csz: i64) -> Vec<String> {
        if ((csz <= 0) || (s.len() <= csz)) {
            vec![s]
        } else {
            split_chunks_loop(s, 0, s.len(), csz, None)
        }
    }

    /// Compute PTO deadline for space i given latest in-flight send time ls and congestion state cc, or -1.
    pub fn pto_deadline_val(ls: i64, has_tx: bool, cc: w::Qcong, i: i64) -> i64 {
        if ((ls < 0) || (!al_truthy(&(has_tx)))) {
            -1
        } else {
            w::fx_sat_add(
                ls,
                w::fx_sat_mul_pos(
                    w::pto_period(cc, i),
                    al_wrap((1 << (w::imin(10, w::imax(0, w::qcong_pto_count(cc))) & 63)))
                )
            )
        }
    }

    /// Partition a batch of UDP datagrams into <= 3400 B sublists so every actor message hits the 4 KiB slab cache.
    // local
    fn chunk_dgrams_loop(ds: Vec<(String, (String, Vec<i64>))>, bytes: i64, cur: Vec<(String, (String, Vec<i64>))>, out: Vec<Vec<(String, (String, Vec<i64>))>>) -> Vec<Vec<(String, (String, Vec<i64>))>> {
        if ds.is_none() {
            reverse((if cur.is_none() { out } else { cons(reverse(cur), out) }))
        } else {
            let it = head(ds);
            let sz = al_wrap((head(it).len() + 96));
            if ((!cur.is_none()) && (al_wrap((bytes + sz)) > 3400)) {
                chunk_dgrams_loop(tail(ds), sz, vec![it], cons(reverse(cur), out))
            } else {
                chunk_dgrams_loop(tail(ds), al_wrap((bytes + sz)), cons(it, cur), out)
            }
        }
    }

    /// Partition ds into <= 3400 B arrival-order sublists for lock-free 4 KiB actor mailbox delivery.
    pub fn chunk_dgrams(ds: Vec<(String, (String, Vec<i64>))>) -> Vec<Vec<(String, (String, Vec<i64>))>> {
        chunk_dgrams_loop(ds, 0, None, None)
    }

    /// Receive a batch of UDP datagrams via UDP_GRO recvmsg (with small-packet drain) or recvmmsg(2).
    // !caps: !io
    pub fn recv_dgram_batch(fd: i64, gro: bool) -> Vec<(String, (String, Vec<i64>))> {
        let b0 = if al_truthy(&(gro)) {
            net::acr_udp_recv_gro(fd, 65535, 100)
        } else {
            net::udp_recv_batch(fd, 2048, 24, 100)
        };
        if (al_truthy(&(gro)) && (!b0.is_none()) && tail(b0).is_none() && (head(head(b0)).len() < 400)) {
            gro_drain(fd, 7, b0)
        } else {
            b0
        }
    }

    /// Kill a monitored socket reader and wait for its :DOWN notice, retrying up to tries times (2 s each).
    // !caps: (!io !actors)
    pub fn stop_reader_generic<M>(rd: Pid<M>, tries: i64) -> bool {
        if (tries <= 0) {
            None
        } else {
            sup::exit_actor(rd, sym("kill"));
            let __xar_msg = recv_timeout(2000); // recv-match
            match __xar_msg {
                None => {
                    stop_reader_generic(rd, al_wrap((tries - 1)))
                }
                Some(__xar_m) => {
                    if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| (p == rd))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        true
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// Close fd only after the reader actor's exit is confirmed by :DOWN.
    // !caps: (!io !actors)
    pub fn close_after_reader_generic<M>(rd: Pid<M>, fd: i64) -> bool {
        if al_truthy(&(stop_reader_generic(rd, 10))) {
            net::acr_udp_close(fd);
            true
        } else {
            None
        }
    }

    /// Force-kill every actor in ps.
    // !caps: !actors
    pub fn kill_all_generic<M>(ps: Vec<Pid<M>>) -> bool {
        if ps.is_none() {
            true
        } else {
            sup::exit_actor(head(ps), sym("kill"));
            kill_all_generic(tail(ps))
        }
    }

    /// Send msg once to every distinct pid in ps.
    // !caps: !actors
    pub fn close_all_generic<M>(ps: Vec<Pid<M>>, seen: Vec<Pid<M>>, msg: M) -> bool {
        if ps.is_none() {
            true
        } else if al_truthy(&(member(head(ps), seen))) {
            close_all_generic(tail(ps), seen, msg)
        } else {
            send(head(ps), msg);
            close_all_generic(tail(ps), cons(head(ps), seen), msg)
        }
    }

    /// Compute safe 1-RTT frame room from local max-dgram (default 1200) and peer max_udp_payload_size.
    pub fn app_frame_room(max_dgram: i64, peer_max_udp: i64) -> i64 {
        let lim = w::imin(max_dgram, peer_max_udp);
        if (lim <= 1200) {
            1140
        } else {
            w::imax(1140, al_wrap((lim - 48)))
        }
    }

    /// Convert idle-ms to nanoseconds, clamped to [0, 57646075230] ms (~1.8 yr) so 61-bit ns math never wraps.
    // local
    fn idle_timeout_ns(idle_ms: i64) -> i64 {
        al_wrap((w::imax(0, w::imin(idle_ms, 57646075230)) * 1000000))
    }

    /// Compute earliest connection timer deadline across calls, close, handshake, idle, PTO, and loss.
    pub fn ku_next_deadline(state: i64, client: bool, calls: i64, crd: i64, linger: i64, born: i64, hs_tmo: i64, last_rx: i64, idle_ms: i64, pto: i64, l0: i64, l1: i64, l2: i64) -> i64 {
        if (state >= 2) {
            w::dl_min(calls, linger)
        } else {
            w::dl_min(
                w::dl_min(calls, crd),
                w::dl_min(
                    if (al_truthy(&(client)) || (!(state == 0))) {
                        -1
                    } else {
                        w::fx_sat_add(born, w::imax(0, hs_tmo))
                    },
                    w::dl_min(
                        w::fx_sat_add(last_rx, idle_timeout_ns(idle_ms)),
                        w::dl_min(pto, w::dl_min(l0, w::dl_min(l1, l2)))
                    )
                )
            )
        }
    }

    /// Highest space with send keys, preferring 1-RTT for application closes.
    pub fn close_space_idx(k0: bool, k1: bool, k2: bool, state: i64) -> i64 {
        if al_truthy(&(k2)) {
            if (state == 1) {
                2
            } else if al_truthy(&(k1)) {
                1
            } else {
                2
            }
        } else if al_truthy(&(k1)) {
            1
        } else if al_truthy(&(k0)) {
            0
        } else {
            -1
        }
    }

    /// Build a padded migration probe packet for candidate path p1 if anti-amplification budget permits.
    pub fn mig_finish_probe(p1: qcc::Qpath, cipher: i64, phase: i64, dcid: String, pn: i64, la: i64, raw: String, key: String, iv: String, hp: String) -> (qcc::Qpath, bool) {
        let ppkt = mig_build_probe(cipher, phase, dcid, pn, la, raw, key, iv, hp, qcc::path_amp_ok(p1, 1200));
        let ok = qcc::path_amp_ok(p1, ppkt.len());
        cons(
            if al_truthy(&(ok)) {
                qcc::qpath_with_probe(qcc::path_add_tx(p1, ppkt.len()), ppkt)
            } else {
                p1
            },
            ok
        )
    }

    /// Protect a single packet in space i (0 Initial, 1 Handshake, 2 1-RTT) with optional path padding.
    pub fn protect_space_pkt(i: i64, cipher: i64, phase: i64, dcid: String, scid: String, pn: i64, la: i64, raw: String, key: String, iv: String, hp: String, pad_path: bool) -> String {
        let payload = (if (i == 0) { w::pad_min(raw, 1162) } else { (if ((i == 2) && al_truthy(&(pad_path))) { w::pad_short_1200(raw, dcid.len(), pn, la) } else { raw }) });
        if (i < 0) {
            ""
        } else if (i == 2) {
            qc::protect_short_cipher(cipher, phase, dcid, pn, la, payload, key, iv, hp)
        } else {
            qc::protect_long_cipher(
                qc::quic_suite_for_key(cipher, key),
                (if (i == 0) { 0 } else { 2 }),
                dcid,
                scid,
                "",
                pn,
                la,
                payload,
                key,
                iv,
                hp
            )
        }
    }

    /// Bind an ephemeral local UDP socket matching the address family of peer ip.
    // !caps: !io
    pub fn bind_any_udp(ip: String) -> Option<(i64, i64)> {
        net::acr_udp_bind_opt((if (bytes_find_byte(ip, 0, 58) >= 0) { "::" } else { "0.0.0.0" }), 0)
    }

    /// RFC 9001 Section 5.2 Initial secrets (client . server) for the client's original DCID.
    pub fn initial_secrets_raw(odcid: String) -> (String, String) {
        let init = tls::hkdf_extract(w::hexc("38762cf7f55934b34d179ae6a4c80cadccbb7f0a"), odcid);
        cons(
            tls::hkdf_expand_label(init, "client in", "", 32),
            tls::hkdf_expand_label(init, "server in", "", 32)
        )
    }

    /// True when a connection has hit its idle timeout or unestablished server handshake timeout.
    pub fn conn_idle_expired(now: i64, last_rx: i64, idle_ms: i64, client: bool, state: i64, born: i64, hs_tmo: i64) -> bool {
        (
            (al_wrap((now - last_rx)) >= idle_timeout_ns(idle_ms)) ||
            ((!al_truthy(&(client))) && ((state == 0) && (al_wrap((now - born)) >= hs_tmo)))
        )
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

    /// Return t iff local actor p is still alive (zero leaked monitors).
    // !caps: !actors
    pub fn pid_alive_p<M>(p: Pid<M>) -> bool {
        __acr_rt_pid_alive(p)
    }

}

