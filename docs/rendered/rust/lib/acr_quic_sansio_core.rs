// [Alien pure view (rust) | 103 fns, 8 structs | 0 effectful]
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

pub mod acr_quic_sansio_core {
    // export: qso-suite-gcm128, qso-aead-limit-gcm, qso-space-initial, qso-space-handshake, qso-space-1rtt, qsopolicy, make-qsopolicy, qsopolicy-sni, qsopolicy-pins, qsopolicy-kex-policy, qsofacts, make-qsofacts, qsofacts-tls-ver, qsofacts-chain-ok, qsofacts-san-ok, qsofacts-pin-ok, qsofacts-kex-hybrid, qsofacts-alpn, qsofacts-resumed, qsofacts-key-ok, qsotlsstep, make-qsotlsstep, qsotlsstep-tx-crypto-init, qsotlsstep-tx-crypto-hs, qsotlsstep-hs-keys-ready, qsotlsstep-app-keys-ready, qsotlsstep-verified-id-fin, qsotlsstep-alpn, qsotlsstep-tp-init-scid, qsotlsstep-tp-orig-dcid, qsotlsstep-tp-retry-scid, qsotlsstep-tp-max-data, qsotlsstep-tp-max-stream-data, qsotlsstep-tp-max-bidi, qsotlsstep-tp-max-uni, qsotlsstep-tp-reset-token, qsotlsstep-facts, qsoctx, make-qsoctx, qsoctx-session-id, qsoctx-gen, qsoctx-suite-id, qsoctx-aead-limit, qsoctx-rx-ku-epoch, qsoctx-tx-ku-epoch, qsoctx-cur-rx-phase, qsoctx-cur-tx-phase, qsoctx-prev-key-live, qsoctx-scrubbed, qsoctx-opaque-handle, qsoctx-hs-state, qsocandtoken, qsocandtoken-session-id, qsocandtoken-gen, qsocandtoken-prev-rx-epoch, qsocandtoken-next-rx-epoch, qsocandtoken-next-phase, qsocandtoken-trigger-pn, qsocandtoken-valid, qso-init-ctx, qso-rekey-initial!, qso-discard-hs-keys!, qso-ku-retire-prev!, qso-scrub-keys!, qso-slots-live-p, qso-seal-initial, qso-open-initial, qso-seal-hs, qso-open-hs, qso-seal-1rtt, qso-open-1rtt-cur, qso-open-1rtt-prev, qso-open-1rtt-cand, qso-ku-commit-rx-and-respond-tx!, qso-ku-commit-port-epoch!, qso-ku-advance-tx!, qso-ku-advance-tx-port!, qso-hp-mask, qso-verify-retry-tag, qso-compute-retry-tag, qso-tls-step, qso-decode-transport-params, qso1rttkeys, qso1rttkeys-tx-epoch, qso1rttkeys-rx-epoch, qso1rttkeys-wiped, qso-epoch-keys-open, qso-epoch-keys-live-p, qso-epoch-seal-1rtt, qso-epoch-open-1rtt, qso-epoch-seal-1rtt-into, qso-epoch-open-1rtt-into, qso-epoch-open-1rtt-into!, qso-epoch-hp-mask, qso-epoch-hp-mask!, qso-epoch-protect-1rtt-into, qso-epoch-unprotect-1rtt-into, qso-epoch-unprotect-1rtt-into!, qso-epoch-keys-wipe!, qsosrvflight, make-qsosrvflight, qsosrvflight-sh, qsosrvflight-hs-flight, qsosrvflight-init-slot, qsosrvflight-hs-slot, qsosrvflight-app-slot, qsosrvflight-leaf-pin, qsosrvflight-leaf-ed-pub, qso-build-server-flight, qso-srv-seal-1rtt, qso-srv-open-1rtt, qso-srv-ku-advance!

    use result as r;

    use crypto as c;

    use crypto_mlkem as kem;

    use acr_tls_crypto as tc;

    use acr_tls_pqc as pqc;

    use x509 as x509;

    use x509_ext as xext;

    use x509_verify as xver;

    use x509_pqc as xpqc;

    /// TLS_AES_128_GCM_SHA256 (0x1301).
    pub fn qso_suite_gcm128() -> i64 {
        4865
    }

    /// RFC 9001 Section 6.6 AEAD confidentiality packet limit for AES-GCM (2^23).
    pub fn qso_aead_limit_gcm() -> i64 {
        8388608
    }

    /// Packet number spaces matching os_net_quic_access.
    pub fn qso_space_initial() -> i64 {
        0
    }

    /// Handshake packet number space.
    pub fn qso_space_handshake() -> i64 {
        1
    }

    /// 1-RTT application packet number space.
    pub fn qso_space_1rtt() -> i64 {
        2
    }

    /// Hard DoS limits for sans-I/O QUIC handshake buffering.
    // local
    fn max_hs_buf() -> i64 {
        16384
    }

    // local
    fn max_transcript() -> i64 {
        24576
    }

    /// Per-connection TLS policy passed into qso-tls-step.
    pub struct QsoPolicy {
        pub sni: String,
        pub pins: Vec<String>,
        pub kex_policy: i64,
    }

    pub fn make_qsopolicy(sni: String, pins: Vec<String>, kex_policy: i64) -> QsoPolicy {
        QsoPolicy { sni, pins, kex_policy }
    }

    /// Verified TLS 1.3 handshake facts returned on handshake completion.
    pub struct QsoFacts {
        pub tls_ver: i64,
        pub chain_ok: i64,
        pub san_ok: i64,
        pub pin_ok: i64,
        pub kex_hybrid: i64,
        pub alpn: String,
        pub resumed: i64,
        pub key_ok: i64,
    }

    pub fn make_qsofacts(tls_ver: i64, chain_ok: i64, san_ok: i64, pin_ok: i64, kex_hybrid: i64, alpn: String, resumed: i64, key_ok: i64) -> QsoFacts {
        QsoFacts { tls_ver, chain_ok, san_ok, pin_ok, kex_hybrid, alpn, resumed, key_ok }
    }

    /// Output of one pure TLS-over-QUIC handshake step including RFC 9000 Section 7.3 CID params.
    pub struct QsoTlsStep {
        pub tx_crypto_init: String,
        pub tx_crypto_hs: String,
        pub hs_keys_ready: bool,
        pub app_keys_ready: bool,
        pub verified_id_fin: bool,
        pub alpn: String,
        pub tp_init_scid: String,
        pub tp_orig_dcid: String,
        pub tp_retry_scid: String,
        pub tp_max_data: i64,
        pub tp_max_stream_data: i64,
        pub tp_max_bidi: i64,
        pub tp_max_uni: i64,
        pub tp_reset_token: String,
        pub facts: QsoFacts,
    }

    pub fn make_qsotlsstep(tx_crypto_init: String, tx_crypto_hs: String, hs_keys_ready: bool, app_keys_ready: bool, verified_id_fin: bool, alpn: String, tp_init_scid: String, tp_orig_dcid: String, tp_retry_scid: String, tp_max_data: i64, tp_max_stream_data: i64, tp_max_bidi: i64, tp_max_uni: i64, tp_reset_token: String, facts: QsoFacts) -> QsoTlsStep {
        QsoTlsStep { tx_crypto_init, tx_crypto_hs, hs_keys_ready, app_keys_ready, verified_id_fin, alpn, tp_init_scid, tp_orig_dcid, tp_retry_scid, tp_max_data, tp_max_stream_data, tp_max_bidi, tp_max_uni, tp_reset_token, facts }
    }

    /// Pure sans-I/O QUIC crypto context; post-handshake opaque-handle holds ONE 128-byte SecretSlot
    /// (cur_tx_sec[32] || cur_rx_sec[32] || prev_rx_sec[32] || tx_hp[16] || rx_hp[16]) and hs-state == "".
    pub struct QsoCtx {
        pub session_id: i64,
        pub gen: i64,
        pub suite_id: i64,
        pub aead_limit: i64,
        pub rx_ku_epoch: i64,
        pub tx_ku_epoch: i64,
        pub cur_rx_phase: i64,
        pub cur_tx_phase: i64,
        pub prev_key_live: bool,
        pub scrubbed: bool,
        pub opaque_handle: i64,
        pub hs_state: String,
    }

    pub fn make_qsoctx(session_id: i64, gen: i64, suite_id: i64, aead_limit: i64, rx_ku_epoch: i64, tx_ku_epoch: i64, cur_rx_phase: i64, cur_tx_phase: i64, prev_key_live: bool, scrubbed: bool, opaque_handle: i64, hs_state: String) -> QsoCtx {
        QsoCtx { session_id, gen, suite_id, aead_limit, rx_ku_epoch, tx_ku_epoch, cur_rx_phase, cur_tx_phase, prev_key_live, scrubbed, opaque_handle, hs_state }
    }

    /// Authenticated candidate KeyUpdate token minted ONLY on successful qso-open-1rtt-cand AEAD open.
    pub struct QsoCandToken {
        pub session_id: i64,
        pub gen: i64,
        pub prev_rx_epoch: i64,
        pub next_rx_epoch: i64,
        pub next_phase: i64,
        pub trigger_pn: i64,
        pub valid: bool,
    }

    pub fn make_qsocandtoken(session_id: i64, gen: i64, prev_rx_epoch: i64, next_rx_epoch: i64, next_phase: i64, trigger_pn: i64, valid: bool) -> QsoCandToken {
        QsoCandToken { session_id, gen, prev_rx_epoch, next_rx_epoch, next_phase, trigger_pn, valid }
    }

    /// Deterministic RFC 9001 server flight bundle for self-tests and loopback interop.
    pub struct QsoSrvFlight {
        pub sh: String,
        pub hs_flight: String,
        pub init_slot: i64,
        pub hs_slot: i64,
        pub app_slot: i64,
        pub leaf_pin: String,
        pub leaf_ed_pub: String,
    }

    pub fn make_qsosrvflight(sh: String, hs_flight: String, init_slot: i64, hs_slot: i64, app_slot: i64, leaf_pin: String, leaf_ed_pub: String) -> QsoSrvFlight {
        QsoSrvFlight { sh, hs_flight, init_slot, hs_slot, app_slot, leaf_pin, leaf_ed_pub }
    }

    /// Wipe a SecretSlot handle if positive and live.
    // local
    fn wipe_sl(h: i64) -> bool {
        if ((h > 0) && al_truthy(&(secret_slot_live_p(h)))) {
            secret_slot_wipe_bang(h)
        } else {
            None
        }
    }

    /// Big-endian 16-bit encoding.
    // local
    fn u16be(v: i64) -> String {
        concat(bytes_byte(((v >> 8) & 255)), bytes_byte((v & 255)))
    }

    /// Big-endian 24-bit encoding.
    // local
    fn u24be(v: i64) -> String {
        concat(bytes_byte(((v >> 16) & 255)), bytes_byte(((v >> 8) & 255)), bytes_byte((v & 255)))
    }

    /// Read big-endian 16-bit integer at s[p..p+2).
    // local
    fn rd16(s: String, p: i64) -> i64 {
        bytes_u16be_at(s, p)
    }

    /// Read big-endian 24-bit integer at s[p..p+3).
    // local
    fn rd24(s: String, p: i64) -> i64 {
        (al_wrap((bytes_u16be_at(s, p) << 8)) | al_at(s, al_wrap((p + 2))))
    }

    /// Encode QUIC VLQ integer (RFC 9000 Section 16).
    // local
    fn enc_vlq(v: i64) -> String {
        if (v < 64) {
            bytes_byte(v)
        } else if (v < 16384) {
            u16be((16384 | v))
        } else if (v < 1073741824) {
            concat(u16be((32768 | (v >> 16))), u16be((v & 65535)))
        } else {
            concat(u16be((49152 | (v >> 48))), u16be(((v >> 32) & 65535)), u16be(((v >> 16) & 65535)), u16be((v & 65535)))
        }
    }

    /// Decode one QUIC VLQ integer at s[p..end), returning (val . next-p) or nil.
    // local
    fn dec_vlq(s: String, p: i64, end: i64) -> Option<(i64, i64)> {
        if (p >= end) {
            None
        } else {
            let b0 = al_at(s, p);
            let k = (b0 >> 6);
            match k {
                0 => {
                    cons((b0 & 63), al_wrap((p + 1)))
                }
                1 => {
                    if (al_wrap((p + 2)) > end) {
                        None
                    } else {
                        cons((al_wrap(((b0 & 63) << 8)) | al_at(s, al_wrap((p + 1)))), al_wrap((p + 2)))
                    }
                }
                2 => {
                    if (al_wrap((p + 4)) > end) {
                        None
                    } else {
                        cons(
                            (al_wrap(((b0 & 63) << 24)) | (al_wrap((al_at(s, al_wrap((p + 1))) << 16)) | bytes_u16be_at(s, al_wrap((p + 2))))),
                            al_wrap((p + 4))
                        )
                    }
                }
                _ => {
                    if (al_wrap((p + 8)) > end) {
                        None
                    } else {
                        let hi = (al_wrap(((b0 & 63) << 24)) | (al_wrap((al_at(s, al_wrap((p + 1))) << 16)) | bytes_u16be_at(s, al_wrap((p + 2)))));
                        let lo = bytes_u32be_at(s, al_wrap((p + 4)));
                        if (hi > 268435455) {
                            None
                        } else {
                            cons((al_wrap((hi << 32)) | lo), al_wrap((p + 8)))
                        }
                    }
                }
            }
        }
    }

    /// Length-prefixed 16-bit TLS vector.
    // local
    fn vec16(s: String) -> String {
        concat(u16be(s.len()), s)
    }

    /// Length-prefixed 24-bit TLS vector.
    // local
    fn vec24(s: String) -> String {
        concat(u24be(s.len()), s)
    }

    /// TLS extension (type u16, len u16, body).
    // local
    fn tls_ext(etype: i64, body: String) -> String {
        concat(u16be(etype), vec16(body))
    }

    /// Wrap a TLS handshake message (type u8, len u24, body).
    // local
    fn hs_wrap(mt: i64, body: String) -> String {
        concat(bytes_byte(mt), vec24(body))
    }

    /// Decode known-valid constant hex string.
    // local
    fn hx(s: String) -> String {
        let __xar_m = c::hex_decode(s);
        if false {
            b
        } else if false {
            ""
        } else {
            None
        }
    }

    /// Produce n zero bytes.
    // local
    fn zbytes(n: i64) -> String {
        zbytes_loop(strbuf_new(n), n)
    }

    /// Append n zero bytes into sb.
    // local
    // !unique: sb: !strbuf
    fn zbytes_loop(sb: Strbuf, n: i64) -> String {
        if (n <= 0) {
            strbuf_to_str(sb)
        } else {
            zbytes_loop(strbuf_push_byte_bang(sb, 0), al_wrap((n - 1)))
        }
    }

    /// RFC 8446 / 9001 HkdfLabel wire encoding (length u16 || "tls13 " + label || context).
    // local
    fn hkdf_label_info(out_len: i64, label: String, ctx: String) -> String {
        let full = concat("tls13 ", label);
        concat(u16be(out_len), bytes_byte(full.len()), full, bytes_byte(ctx.len()), ctx)
    }

    /// Pre-encoded RFC 9001 HkdfLabel byte strings for hot packet-protection and KeyUpdate paths.
    // local
    fn hkdf_quic_key() -> String {
        hx("00100e746c7331332071756963206b657900")
    }

    // local
    fn hkdf_quic_iv() -> String {
        hx("000c0d746c733133207175696320697600")
    }

    // local
    fn hkdf_quic_hp() -> String {
        hx("00100d746c733133207175696320687000")
    }

    // local
    fn hkdf_quic_ku() -> String {
        hx("00200d746c7331332071756963206b7500")
    }

    /// Byte-swap an unsigned 32-bit integer (little-endian <-> big-endian) without branching.
    // local
    fn bswap32(x: i64) -> i64 {
        (al_wrap(((x & 255) << 24)) | (al_wrap((((x >> 8) & 255) << 16)) | (al_wrap((((x >> 16) & 255) << 8)) | ((x >> 24) & 255))))
    }

    /// XOR 12-byte base IV with 64-bit big-endian packet number pn (RFC 9001 Section 5.3; 3x u32 CT-verified).
    // local
    fn pn_nonce(iv: String, pn: i64) -> String {
        let sb: Strbuf = strbuf_new(12); // !unique
        let sb_2: Strbuf = strbuf_push_u32_bang(sb, bytes_u32_at(iv, 0)); // !unique
        let sb_3: Strbuf = strbuf_push_u32_bang(sb_2, (bytes_u32_at(iv, 4) ^ bswap32(((pn >> 32) & 4294967295)))); // !unique
        strbuf_to_str(strbuf_push_u32_bang(sb_3, (bytes_u32_at(iv, 8) ^ bswap32((pn & 4294967295)))))
    }

    /// Derive RFC 9001 Section 5.2 Initial secrets (client_in[32] || server_in[32]) into ONE 64 B SecretSlot.
    // local
    fn derive_initial_pair_slot(odcid: String) -> i64 {
        let salt = hx("38762cf7f55934b34d179ae6a4c80cadccbb7f0a");
        let init_prk = secret_slot_from_bytes(c::hkdf_extract(salt, odcid));
        let c_sl = secret_slot_hkdf_expand(1, init_prk, hkdf_label_info(32, "client in", ""), 32);
        let s_sl = secret_slot_hkdf_expand(1, init_prk, hkdf_label_info(32, "server in", ""), 32);
        let pair_sl = secret_slot_concat(c_sl, s_sl);
        let _w1 = wipe_sl(init_prk);
        let _w2 = wipe_sl(c_sl);
        let _w3 = wipe_sl(s_sl);
        pair_sl
    }

    /// Pack 4 post-handshake 1-RTT secrets (cur_tx[32] || cur_rx[32] || tx_hp[16] || rx_hp[16])
    /// into ONE 96-byte SecretSlot (exact SecretSlot payload capacity), wiping concat intermediates.
    // local
    fn pack_1rtt_96(tx_sl: i64, rx_sl: i64, tx_hp: i64, rx_hp: i64) -> i64 {
        let ab = secret_slot_concat(tx_sl, rx_sl);
        let cd = secret_slot_concat(tx_hp, rx_hp);
        let all = secret_slot_concat(ab, cd);
        let _w1 = wipe_sl(ab);
        let _w2 = wipe_sl(cd);
        all
    }

    /// Seal one AES-128-GCM QUIC packet using 32-byte traffic secret at [off..off+32) inside slot-h.
    // local
    fn seal_from_sec_slice(slot_h: i64, off: i64, pn: i64, hdr: String, pt: String) -> Option<String> {
        if ((slot_h <= 0) || (!al_truthy(&(secret_slot_live_p(slot_h)))) || (pn < 0)) {
            None
        } else {
            let sec = secret_slot_slice(slot_h, off, 32);
            let ks = secret_slot_hkdf_expand(1, sec, hkdf_quic_key(), 16);
            let iv = secret_slot_hkdf_iv12(1, sec, hkdf_quic_iv());
            let ct = secret_slot_aead_seal(1, ks, pn_nonce(iv, pn), hdr, pt);
            let _w1 = wipe_sl(ks);
            let _w2 = wipe_sl(sec);
            ct
        }
    }

    /// Open one AES-128-GCM QUIC packet using 32-byte traffic secret at [off..off+32) inside slot-h.
    // local
    fn open_from_sec_slice(slot_h: i64, off: i64, pn: i64, hdr: String, ct: String) -> Option<String> {
        if ((slot_h <= 0) || (!al_truthy(&(secret_slot_live_p(slot_h)))) || (pn < 0) || (ct.len() < 16)) {
            None
        } else {
            let sec = secret_slot_slice(slot_h, off, 32);
            let ks = secret_slot_hkdf_expand(1, sec, hkdf_quic_key(), 16);
            let iv = secret_slot_hkdf_iv12(1, sec, hkdf_quic_iv());
            let pt = secret_slot_aead_open(1, ks, pn_nonce(iv, pn), hdr, ct);
            let _w1 = wipe_sl(ks);
            let _w2 = wipe_sl(sec);
            pt
        }
    }

    /// Compute 5-byte AES-128-ECB HP mask from 32-byte traffic secret at [off..off+32) inside slot-h.
    // local
    fn hp_from_sec_slice(slot_h: i64, off: i64, sample16: String) -> Option<String> {
        if ((slot_h <= 0) || (!al_truthy(&(secret_slot_live_p(slot_h)))) || (!(sample16.len() == 16))) {
            None
        } else {
            let sec = secret_slot_slice(slot_h, off, 32);
            let hps = secret_slot_hkdf_expand(1, sec, hkdf_quic_hp(), 16);
            let blk = secret_slot_aes128_ecb(hps, sample16);
            let _w1 = wipe_sl(hps);
            let _w2 = wipe_sl(sec);
            (&blk[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }

    /// XOR 3 pre-decoded little-endian u32 IV words with 64-bit big-endian packet number pn.
    // local
    fn pn_nonce_w(w0: i64, w1: i64, w2: i64, pn: i64) -> String {
        let sb: Strbuf = strbuf_new(12); // !unique
        let sb_2: Strbuf = strbuf_push_u32_bang(sb, w0); // !unique
        let sb_3: Strbuf = strbuf_push_u32_bang(sb_2, (w1 ^ bswap32(((pn >> 32) & 4294967295)))); // !unique
        strbuf_to_str(strbuf_push_u32_bang(sb_3, (w2 ^ bswap32((pn & 4294967295)))))
    }

    /// XOR 12-byte base IV with 64-bit big-endian packet number pn using fast 1-call bytes-patch-u32 when pn < 2^32.
    // local
    fn pn_nonce_fast(iv: String, w0: i64, w1: i64, w2: i64, pn: i64) -> String {
        if ((pn >> 32) == 0) {
            bytes_patch_u32(iv, 8, (w2 ^ bswap32(pn)))
        } else {
            pn_nonce_w(w0, w1, w2, pn)
        }
    }

    /// Cached per-epoch 1-RTT SecretSlot key set (persistent TX/RX AES-128-GCM key slots, pre-decoded IVs, HP slots,
    /// and packed 44-byte `key(16) || iv(12) || hp(16)` bundles for single-call zero-allocation 1-RTT packet protection).
    pub struct Qso1RttKeys {
        pub tx_epoch: i64,
        pub rx_epoch: i64,
        pub tx_key_sl: i64,
        pub tx_iv: String,
        pub tx_w0: i64,
        pub tx_w1: i64,
        pub tx_w2: i64,
        pub rx_key_sl: i64,
        pub rx_iv: String,
        pub rx_w0: i64,
        pub rx_w1: i64,
        pub rx_w2: i64,
        pub tx_hp_sl: i64,
        pub rx_hp_sl: i64,
        pub tx_quic_sl: i64,
        pub rx_quic_sl: i64,
        pub wiped: bool,
    }

    pub fn make_qso1rttkeys(tx_epoch: i64, rx_epoch: i64, tx_key_sl: i64, tx_iv: String, tx_w0: i64, tx_w1: i64, tx_w2: i64, rx_key_sl: i64, rx_iv: String, rx_w0: i64, rx_w1: i64, rx_w2: i64, tx_hp_sl: i64, rx_hp_sl: i64, tx_quic_sl: i64, rx_quic_sl: i64, wiped: bool) -> Qso1RttKeys {
        Qso1RttKeys { tx_epoch, rx_epoch, tx_key_sl, tx_iv, tx_w0, tx_w1, tx_w2, rx_key_sl, rx_iv, rx_w0, rx_w1, rx_w2, tx_hp_sl, rx_hp_sl, tx_quic_sl, rx_quic_sl, wiped }
    }

    /// Pack `key(16) || iv(12) || hp(16)` into one 44-byte SecretSlot without copying secret bytes onto the GC heap.
    // local
    fn pack_quic_44(ks: i64, sec: i64, hp: i64) -> i64 {
        let iv_sl = secret_slot_hkdf_expand(1, sec, hkdf_quic_iv(), 12);
        let kiv = secret_slot_concat(ks, iv_sl);
        let all = secret_slot_concat(kiv, hp);
        let _w1 = wipe_sl(iv_sl);
        let _w2 = wipe_sl(kiv);
        all
    }

    /// Derive a persistent per-epoch Qso1RttKeys cache from an established 1-RTT QsoCtx.
    pub fn qso_epoch_keys_open(cr: QsoCtx) -> r::Result<Qso1RttKeys, String> {
        if (!al_truthy(&(app_1rtt_ready_p(cr)))) {
            r::err("ERR_STATE")
        } else {
            let sl = qsoctx_opaque_handle(cr);
            let tx_sec = secret_slot_slice(sl, 0, 32);
            let rx_sec = secret_slot_slice(sl, 32, 32);
            let tx_ks = secret_slot_hkdf_expand(1, tx_sec, hkdf_quic_key(), 16);
            let tx_iv = secret_slot_hkdf_iv12(1, tx_sec, hkdf_quic_iv());
            let rx_ks = secret_slot_hkdf_expand(1, rx_sec, hkdf_quic_key(), 16);
            let rx_iv = secret_slot_hkdf_iv12(1, rx_sec, hkdf_quic_iv());
            let tx_hp = secret_slot_slice(sl, 64, 16);
            let rx_hp = secret_slot_slice(sl, 80, 16);
            let tx_qsl = pack_quic_44(tx_ks, tx_sec, tx_hp);
            let rx_qsl = pack_quic_44(rx_ks, rx_sec, rx_hp);
            let _w1 = wipe_sl(tx_sec);
            let _w2 = wipe_sl(rx_sec);
            r::ok(
                make_qso1rttkeys(
                    qsoctx_tx_ku_epoch(cr),
                    qsoctx_rx_ku_epoch(cr),
                    tx_ks,
                    tx_iv,
                    bytes_u32_at(tx_iv, 0),
                    bytes_u32_at(tx_iv, 4),
                    bytes_u32_at(tx_iv, 8),
                    rx_ks,
                    rx_iv,
                    bytes_u32_at(rx_iv, 0),
                    bytes_u32_at(rx_iv, 4),
                    bytes_u32_at(rx_iv, 8),
                    tx_hp,
                    rx_hp,
                    tx_qsl,
                    rx_qsl,
                    None
                )
            )
        }
    }

    /// True iff every SecretSlot inside Qso1RttKeys k is live and unwiped.
    pub fn qso_epoch_keys_live_p(k: Qso1RttKeys) -> bool {
        if (!al_truthy(&(qso1rttkeys_wiped(k)))) {
            if (qso1rttkeys_tx_key_sl(k) > 0) {
                if al_truthy(&(secret_slot_live_p(qso1rttkeys_tx_key_sl(k)))) {
                    if (qso1rttkeys_rx_key_sl(k) > 0) {
                        if al_truthy(&(secret_slot_live_p(qso1rttkeys_rx_key_sl(k)))) {
                            if (qso1rttkeys_tx_hp_sl(k) > 0) {
                                if al_truthy(&(secret_slot_live_p(qso1rttkeys_tx_hp_sl(k)))) {
                                    if (qso1rttkeys_rx_hp_sl(k) > 0) {
                                        if al_truthy(&(secret_slot_live_p(qso1rttkeys_rx_hp_sl(k)))) {
                                            if (qso1rttkeys_tx_quic_sl(k) > 0) {
                                                if al_truthy(&(secret_slot_live_p(qso1rttkeys_tx_quic_sl(k)))) {
                                                    if (qso1rttkeys_rx_quic_sl(k) > 0) {
                                                        secret_slot_live_p(qso1rttkeys_rx_quic_sl(k))
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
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

    /// Seal a 1-RTT packet using cached TX AES-128-GCM key slot (zero per-packet HKDF/slot churn).
    pub fn qso_epoch_seal_1rtt(k: Qso1RttKeys, pn: i64, hdr: String, pt: String) -> r::Result<String, String> {
        let ks = qso1rttkeys_tx_key_sl(k);
        if (al_truthy(&(qso1rttkeys_wiped(k))) ||
            (ks <= 0) ||
            (!al_truthy(&(secret_slot_live_p(ks)))) ||
            (pn < 0)) {
            r::err("ERR_STATE")
        } else {
            r::ok(
                secret_slot_aead_seal(
                    1,
                    ks,
                    pn_nonce_w(qso1rttkeys_tx_w0(k), qso1rttkeys_tx_w1(k), qso1rttkeys_tx_w2(k), pn),
                    hdr,
                    pt
                )
            )
        }
    }

    /// Open a 1-RTT packet using cached RX AES-128-GCM key slot (zero per-packet HKDF/slot churn).
    pub fn qso_epoch_open_1rtt(k: Qso1RttKeys, pn: i64, hdr: String, ct: String) -> r::Result<String, String> {
        let ks = qso1rttkeys_rx_key_sl(k);
        if (al_truthy(&(qso1rttkeys_wiped(k))) ||
            (ks <= 0) ||
            (!al_truthy(&(secret_slot_live_p(ks)))) ||
            (pn < 0) ||
            (ct.len() < 16)) {
            r::err("ERR_STATE")
        } else {
            let pt = secret_slot_aead_open(
                1,
                ks,
                pn_nonce_w(qso1rttkeys_rx_w0(k), qso1rttkeys_rx_w1(k), qso1rttkeys_rx_w2(k), pn),
                hdr,
                ct
            );
            if pt.is_none() {
                r::err("ERR_PROTO")
            } else {
                r::ok(pt)
            }
        }
    }

    /// Zero-allocation FBIP 1-RTT seal directly into !u8-vec dst from &u8-vec pt[0..pt-len).
    /// secret-slot-aead-seal-into validates handle generation atomically under the slot lock.
    // !unique: dst: !u8-vec, -> !u8-vec
    pub fn qso_epoch_seal_1rtt_into(dst: Vec<u8>, k: Qso1RttKeys, pn: i64, hdr: String, pt: &[u8], pt_len: i64) -> Vec<u8> {
        let ks = qso1rttkeys_tx_key_sl(k);
        if (al_truthy(&(qso1rttkeys_wiped(k))) || (ks <= 0) || (pn < 0)) {
            panic!("{}", "qso: wiped or invalid 1-RTT epoch key");
        } else {
            secret_slot_aead_seal_into(
                dst,
                1,
                ks,
                pn_nonce_fast(qso1rttkeys_tx_iv(k), qso1rttkeys_tx_w0(k), qso1rttkeys_tx_w1(k), qso1rttkeys_tx_w2(k), pn),
                hdr,
                pt,
                pt_len
            )
        }
    }

    /// Zero-allocation FBIP 1-RTT open directly into !u8-vec dst from &u8-vec ct[0..ct-len); nil on auth failure.
    // !unique: dst: !u8-vec
    pub fn qso_epoch_open_1rtt_into(dst: Vec<u8>, k: Qso1RttKeys, pn: i64, hdr: String, ct: &[u8], ct_len: i64) -> Option<Vec<u8>> {
        let ks = qso1rttkeys_rx_key_sl(k);
        if (al_truthy(&(qso1rttkeys_wiped(k))) ||
            (ks <= 0) ||
            (!al_truthy(&(secret_slot_live_p(ks)))) ||
            (pn < 0) ||
            (ct_len < 16)) {
            None
        } else {
            secret_slot_aead_open_into(
                dst,
                1,
                ks,
                pn_nonce_fast(qso1rttkeys_rx_iv(k), qso1rttkeys_rx_w0(k), qso1rttkeys_rx_w1(k), qso1rttkeys_rx_w2(k), pn),
                hdr,
                ct,
                ct_len
            )
        }
    }

    /// Zero-allocation FBIP 1-RTT open preserving !u8-vec uniqueness in-place (fails closed via error on auth failure).
    /// secret-slot-aead-open-into validates handle generation atomically under the slot lock.
    // !unique: dst: !u8-vec, -> !u8-vec
    pub fn qso_epoch_open_1rtt_into_bang(dst: Vec<u8>, k: Qso1RttKeys, pn: i64, hdr: String, ct: &[u8], ct_len: i64) -> Vec<u8> {
        let ks = qso1rttkeys_rx_key_sl(k);
        if (al_truthy(&(qso1rttkeys_wiped(k))) || (ks <= 0) || (pn < 0) || (ct_len < 16)) {
            panic!("{}", "qso: wiped or invalid 1-RTT epoch key");
        } else {
            let res: Option<Vec<u8>> = secret_slot_aead_open_into(
                dst,
                1,
                ks,
                pn_nonce_fast(qso1rttkeys_rx_iv(k), qso1rttkeys_rx_w0(k), qso1rttkeys_rx_w1(k), qso1rttkeys_rx_w2(k), pn),
                hdr,
                ct,
                ct_len
            );
            if u8_vecp(res) {
                res
            } else {
                panic!("{}", "qso: 1-RTT authentication failed");
            }
        }
    }

    /// Compute 5-byte 1-RTT AES-128-ECB header protection mask using cached HP key slot (tx-p=t for TX, nil for RX).
    pub fn qso_epoch_hp_mask(k: Qso1RttKeys, tx_p: bool, sample16: String) -> r::Result<String, String> {
        let hps = (if al_truthy(&(tx_p)) { qso1rttkeys_tx_hp_sl(k) } else { qso1rttkeys_rx_hp_sl(k) });
        if (al_truthy(&(qso1rttkeys_wiped(k))) ||
            (hps <= 0) ||
            (!al_truthy(&(secret_slot_live_p(hps)))) ||
            (!(sample16.len() == 16))) {
            r::err("ERR_STATE")
        } else {
            r::ok((&(secret_slot_aes128_ecb(hps, sample16))[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        }
    }

    /// Fast non-Result 5-byte 1-RTT AES-128-ECB header protection mask (fails closed via error on wiped/invalid key).
    /// secret-slot-aes128-ecb validates handle generation and sample length atomically.
    pub fn qso_epoch_hp_mask_bang(k: Qso1RttKeys, tx_p: bool, sample16: String) -> String {
        let hps = (if al_truthy(&(tx_p)) { qso1rttkeys_tx_hp_sl(k) } else { qso1rttkeys_rx_hp_sl(k) });
        if (al_truthy(&(qso1rttkeys_wiped(k))) || (hps <= 0)) {
            panic!("{}", "qso: wiped or invalid 1-RTT HP key");
        } else {
            (&(secret_slot_aes128_ecb(hps, sample16))[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }

    /// Zero-allocation 1-RTT packet protection (AEAD seal + AES-128-ECB header protection in place inside `pkt`).
    // !unique: pkt: !u8-vec, -> !u8-vec
    pub fn qso_epoch_protect_1rtt_into(pkt: Vec<u8>, k: Qso1RttKeys, pn: i64, pn_off: i64, pn_len: i64, pt: &[u8], pt_len: i64) -> Vec<u8> {
        let qsl = qso1rttkeys_tx_quic_sl(k);
        if (al_truthy(&(qso1rttkeys_wiped(k))) || (qsl <= 0) || (pn < 0)) {
            panic!("{}", "qso: wiped or invalid 1-RTT epoch key");
        } else {
            secret_slot_quic_1rtt_seal_into(pkt, 1, qsl, pn, pn_off, pn_len, pt, pt_len)
        }
    }

    /// Zero-allocation 1-RTT packet unprotection (HP removal + RFC 9000 App A.3 PN recovery + AEAD open); nil on failure.
    // !unique: dst: !u8-vec
    pub fn qso_epoch_unprotect_1rtt_into(dst: Vec<u8>, k: Qso1RttKeys, largest_pn: i64, pn_off: i64, pkt: &[u8], pkt_len: i64) -> Option<Vec<u8>> {
        let qsl = qso1rttkeys_rx_quic_sl(k);
        if (al_truthy(&(qso1rttkeys_wiped(k))) ||
            (qsl <= 0) ||
            (!al_truthy(&(secret_slot_live_p(qsl)))) ||
            (largest_pn < -1)) {
            None
        } else {
            secret_slot_quic_1rtt_open_into(dst, 1, qsl, largest_pn, pn_off, pkt, pkt_len)
        }
    }

    /// Zero-allocation 1-RTT packet unprotection preserving `!u8-vec` uniqueness in-place (errors on auth failure).
    // !unique: dst: !u8-vec, -> !u8-vec
    pub fn qso_epoch_unprotect_1rtt_into_bang(dst: Vec<u8>, k: Qso1RttKeys, largest_pn: i64, pn_off: i64, pkt: &[u8], pkt_len: i64) -> Vec<u8> {
        let qsl = qso1rttkeys_rx_quic_sl(k);
        if (al_truthy(&(qso1rttkeys_wiped(k))) || (qsl <= 0) || (largest_pn < -1)) {
            panic!("{}", "qso: wiped or invalid 1-RTT epoch key");
        } else {
            let res: Option<Vec<u8>> = secret_slot_quic_1rtt_open_into(dst, 1, qsl, largest_pn, pn_off, pkt, pkt_len);
            if u8_vecp(res) {
                res
            } else {
                panic!("{}", "qso: 1-RTT authentication failed");
            }
        }
    }

    /// Deterministically wipe all six SecretSlots in Qso1RttKeys k.
    pub fn qso_epoch_keys_wipe_bang(k: Qso1RttKeys) -> Qso1RttKeys {
        let _1 = wipe_sl(qso1rttkeys_tx_key_sl(k));
        let _2 = wipe_sl(qso1rttkeys_rx_key_sl(k));
        let _3 = wipe_sl(qso1rttkeys_tx_hp_sl(k));
        let _4 = wipe_sl(qso1rttkeys_rx_hp_sl(k));
        let _5 = wipe_sl(qso1rttkeys_tx_quic_sl(k));
        let _6 = wipe_sl(qso1rttkeys_rx_quic_sl(k));
        make_qso1rttkeys(
            qso1rttkeys_tx_epoch(k),
            qso1rttkeys_rx_epoch(k),
            0,
            "",
            0,
            0,
            0,
            0,
            "",
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            true
        )
    }

    /// Compute 5-byte AES-128-ECB HP mask directly from 16-byte HP key at [off..off+16) inside 96 B 1-RTT slot.
    // local
    fn hp_from_1rtt_slice(slot96: i64, off: i64, sample16: String) -> Option<String> {
        if ((slot96 <= 0) ||
            (!al_truthy(&(secret_slot_live_p(slot96)))) ||
            (!(secret_slot_len(slot96) == 96)) ||
            (!(sample16.len() == 16))) {
            None
        } else {
            let hps = secret_slot_slice(slot96, off, 16);
            let blk = secret_slot_aes128_ecb(hps, sample16);
            let _w = wipe_sl(hps);
            (&blk[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }

    /// Decoded non-secret handshake state (ALL secret keys live exclusively in SecretSlot handles;
    /// wrapped-fkc is AEAD-sealed under wrap-sl so zero plaintext secrets reside in hs-state).
    pub struct HsState {
        pub stage: i64,
        pub init_sl: i64,
        pub hs_sl: i64,
        pub wrap_sl: i64,
        pub hs_sec_sl: i64,
        pub client_scid: String,
        pub orig_dcid: String,
        pub transcript: String,
        pub hs_buf: String,
        pub wrapped_fkc: String,
    }

    pub fn make_hsstate(stage: i64, init_sl: i64, hs_sl: i64, wrap_sl: i64, hs_sec_sl: i64, client_scid: String, orig_dcid: String, transcript: String, hs_buf: String, wrapped_fkc: String) -> HsState {
        HsState { stage, init_sl, hs_sl, wrap_sl, hs_sec_sl, client_scid, orig_dcid, transcript, hs_buf, wrapped_fkc }
    }

    /// Encode a length-prefixed field (u32be len || bytes).
    // local
    fn lp_enc(s: String) -> String {
        let n = s.len();
        concat(u16be((n >> 16)), u16be((n & 65535)), s)
    }

    /// Encode an integer field as decimal ASCII length-prefixed string.
    // local
    fn lp_int(v: i64) -> String {
        lp_enc(v.to_string())
    }

    /// Decode one length-prefixed field at s[p..end) returning (bytes . next-p) or nil.
    // local
    fn lp_dec(s: String, p: i64, end: i64) -> Option<(String, i64)> {
        if (al_wrap((p + 4)) > end) {
            None
        } else {
            let n = bytes_u32be_at(s, p);
            if ((n < 0) || (al_wrap((al_wrap((p + 4)) + n)) > end)) {
                None
            } else {
                cons(
                    (&s[al_wrap((p + 4))..al_wrap((al_wrap((p + 4)) + n))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    al_wrap((al_wrap((p + 4)) + n))
                )
            }
        }
    }

    /// Serialize HsState into hs-state string (non-secret handles + public TLS handshake bytes + AEAD-wrapped fk_c).
    // local
    fn encode_hs_state(h: HsState) -> String {
        concat("QSO1", lp_int(hsstate_stage(h)), lp_int(hsstate_init_sl(h)), lp_int(hsstate_hs_sl(h)), lp_int(hsstate_wrap_sl(h)), lp_int(hsstate_hs_sec_sl(h)), lp_enc(hsstate_client_scid(h)), lp_enc(hsstate_orig_dcid(h)), lp_enc(hsstate_transcript(h)), lp_enc(hsstate_hs_buf(h)), lp_enc(hsstate_wrapped_fkc(h)))
    }

    /// Extract string value from a proven non-null lp-dec pair.
    // local
    fn lp_val(p: Option<(String, i64)>) -> String {
        if p.is_none() {
            ""
        } else {
            head(p)
        }
    }

    /// Deserialize hs-state string back into HsState, or nil on empty/malformed state.
    // local
    fn decode_hs_state(s: String) -> Option<HsState> {
        let n = s.len();
        if ((n < 4) ||
            (!((&s[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "QSO1"))) {
            None
        } else {
            let f0 = lp_dec(s, 4, n);
            let f1 = (if f0.is_none() { None } else { lp_dec(s, tail(f0), n) });
            let f2 = (if f1.is_none() { None } else { lp_dec(s, tail(f1), n) });
            let f3 = (if f2.is_none() { None } else { lp_dec(s, tail(f2), n) });
            let f4 = (if f3.is_none() { None } else { lp_dec(s, tail(f3), n) });
            let f5 = (if f4.is_none() { None } else { lp_dec(s, tail(f4), n) });
            let f6 = (if f5.is_none() { None } else { lp_dec(s, tail(f5), n) });
            let f7 = (if f6.is_none() { None } else { lp_dec(s, tail(f6), n) });
            let f8 = (if f7.is_none() { None } else { lp_dec(s, tail(f7), n) });
            let f9 = (if f8.is_none() { None } else { lp_dec(s, tail(f8), n) });
            if (f9.is_none() || (!(tail(f9) == n))) {
                None
            } else {
                make_hsstate(
                    (lp_val(f0) as i64),
                    (lp_val(f1) as i64),
                    (lp_val(f2) as i64),
                    (lp_val(f3) as i64),
                    (lp_val(f4) as i64),
                    lp_val(f5),
                    lp_val(f6),
                    lp_val(f7),
                    lp_val(f8),
                    lp_val(f9)
                )
            }
        }
    }

    /// Parse post-FIN pending Handshake TX handle "QHSF:<hs-sl>" (used solely to seal Client Finished once).
    // local
    fn parse_pending_hs_sl(s: String) -> i64 {
        if ((s.len() > 5) &&
            ((&s[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "QHSF:")) {
            ((&s[5..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) as i64)
        } else {
            0
        }
    }

    /// Parse previous-epoch 1-RTT RX secret handle "QPRV:<prev-sl>" (transient 3-PTO KU overlap window).
    // local
    fn parse_prev_rx_sl(s: String) -> i64 {
        if ((s.len() > 5) &&
            ((&s[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "QPRV:")) {
            ((&s[5..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) as i64)
        } else {
            0
        }
    }

    /// Wipe every SecretSlot referenced by HsState.
    // local
    fn wipe_hs_state_bang(h: Option<HsState>) -> bool {
        if h.is_none() {
            None
        } else {
            let _1 = wipe_sl(hsstate_init_sl(h));
            let _2 = wipe_sl(hsstate_hs_sl(h));
            let _3 = wipe_sl(hsstate_wrap_sl(h));
            let _4 = wipe_sl(hsstate_hs_sec_sl(h));
            true
        }
    }

    /// Initialize a pure sans-I/O QUIC crypto context from orig-dcid, client-scid, and a 32-byte seed.
    /// Moves seed and Initial secrets immediately into non-moving wipeable SecretSlots.
    pub fn qso_init_ctx(session_id: i64, gen: i64, orig_dcid: String, client_scid: String, seed32: String) -> r::Result<QsoCtx, String> {
        if ((orig_dcid.len() < 1) || (orig_dcid.len() > 20)) {
            r::err("ERR_ARG")
        } else if (client_scid.len() > 20) {
            r::err("ERR_ARG")
        } else if (!(seed32.len() == 32)) {
            r::err("ERR_ARG")
        } else {
            let init_sl = derive_initial_pair_slot(orig_dcid);
            let wrap_sl = secret_slot_from_bytes(c::sha256(concat("qso-wrap:", seed32)));
            let hs = make_hsstate(0, init_sl, 0, wrap_sl, 0, client_scid, orig_dcid, "", "", "");
            r::ok(
                make_qsoctx(
                    session_id,
                    gen,
                    qso_suite_gcm128(),
                    qso_aead_limit_gcm(),
                    0,
                    0,
                    0,
                    0,
                    None,
                    None,
                    init_sl,
                    encode_hs_state(hs)
                )
            )
        }
    }

    /// Re-key Initial secrets after a verified RFC 9000 Retry packet (Stage 0/1 only; wipes previous Initial
    /// SecretSlot and resets handshake transcript/buffer for the post-Retry ClientHello).
    pub fn qso_rekey_initial_bang(cr: QsoCtx, retry_scid: String) -> r::Result<QsoCtx, String> {
        let hs = decode_hs_state(qsoctx_hs_state(cr));
        if (al_truthy(&(qsoctx_scrubbed(cr))) || hs.is_none()) {
            r::err("ERR_STATE")
        } else if ((!(hsstate_stage(hs) == 0)) && (!(hsstate_stage(hs) == 1))) {
            r::err("ERR_STATE")
        } else if ((retry_scid.len() < 1) || (retry_scid.len() > 20)) {
            r::err("ERR_ARG")
        } else {
            let _w = wipe_sl(hsstate_init_sl(hs));
            let ninit = derive_initial_pair_slot(retry_scid);
            let hs2 = make_hsstate(
                0,
                ninit,
                hsstate_hs_sl(hs),
                hsstate_wrap_sl(hs),
                hsstate_hs_sec_sl(hs),
                hsstate_client_scid(hs),
                hsstate_orig_dcid(hs),
                "",
                "",
                ""
            );
            r::ok(
                make_qsoctx(
                    qsoctx_session_id(cr),
                    qsoctx_gen(cr),
                    qsoctx_suite_id(cr),
                    qsoctx_aead_limit(cr),
                    qsoctx_rx_ku_epoch(cr),
                    qsoctx_tx_ku_epoch(cr),
                    qsoctx_cur_rx_phase(cr),
                    qsoctx_cur_tx_phase(cr),
                    qsoctx_prev_key_live(cr),
                    None,
                    ninit,
                    encode_hs_state(hs2)
                )
            )
        }
    }

    /// Discard Handshake keys upon RFC 9001 Section 4.9.2 handshake confirmation (HANDSHAKE_DONE):
    /// wipes the retained post-FIN Handshake SecretSlot and clears hs-state to "".
    pub fn qso_discard_hs_keys_bang(cr: QsoCtx) -> QsoCtx {
        let pend_sl = parse_pending_hs_sl(qsoctx_hs_state(cr));
        if (pend_sl <= 0) {
            cr
        } else {
            let _w = wipe_sl(pend_sl);
            make_qsoctx(
                qsoctx_session_id(cr),
                qsoctx_gen(cr),
                qsoctx_suite_id(cr),
                qsoctx_aead_limit(cr),
                qsoctx_rx_ku_epoch(cr),
                qsoctx_tx_ku_epoch(cr),
                qsoctx_cur_rx_phase(cr),
                qsoctx_cur_tx_phase(cr),
                qsoctx_prev_key_live(cr),
                qsoctx_scrubbed(cr),
                qsoctx_opaque_handle(cr),
                ""
            )
        }
    }

    /// Retire previous-epoch 1-RTT RX SecretSlot after RFC 9001 Section 6.5 3-PTO reordering window,
    /// restoring hs-state == "" and prev-key-live == nil for strict forward secrecy.
    pub fn qso_ku_retire_prev_bang(cr: QsoCtx) -> QsoCtx {
        let prev_sl = parse_prev_rx_sl(qsoctx_hs_state(cr));
        if ((prev_sl <= 0) && (!al_truthy(&(qsoctx_prev_key_live(cr))))) {
            cr
        } else {
            let _w = wipe_sl(prev_sl);
            make_qsoctx(
                qsoctx_session_id(cr),
                qsoctx_gen(cr),
                qsoctx_suite_id(cr),
                qsoctx_aead_limit(cr),
                qsoctx_rx_ku_epoch(cr),
                qsoctx_tx_ku_epoch(cr),
                qsoctx_cur_rx_phase(cr),
                qsoctx_cur_tx_phase(cr),
                None,
                qsoctx_scrubbed(cr),
                qsoctx_opaque_handle(cr),
                ""
            )
        }
    }

    /// Unconditionally wipe EVERY live SecretSlot (handshake + pending FIN + prev RX + 1-RTT) and clear hs-state to "".
    pub fn qso_scrub_keys_bang(cr: QsoCtx) -> QsoCtx {
        let _1 = wipe_hs_state_bang(decode_hs_state(qsoctx_hs_state(cr)));
        let _2 = wipe_sl(parse_pending_hs_sl(qsoctx_hs_state(cr)));
        let _3 = wipe_sl(parse_prev_rx_sl(qsoctx_hs_state(cr)));
        let _4 = wipe_sl(qsoctx_opaque_handle(cr));
        make_qsoctx(
            qsoctx_session_id(cr),
            qsoctx_gen(cr),
            qsoctx_suite_id(cr),
            qsoctx_aead_limit(cr),
            qsoctx_rx_ku_epoch(cr),
            qsoctx_tx_ku_epoch(cr),
            qsoctx_cur_rx_phase(cr),
            qsoctx_cur_tx_phase(cr),
            None,
            true,
            0,
            ""
        )
    }

    /// True iff cr is unwiped and its opaque-handle SecretSlot is live.
    pub fn qso_slots_live_p(cr: QsoCtx) -> bool {
        if (!al_truthy(&(qsoctx_scrubbed(cr)))) {
            if (qsoctx_opaque_handle(cr) > 0) {
                secret_slot_live_p(qsoctx_opaque_handle(cr))
            } else {
                None
            }
        } else {
            None
        }
    }

    /// Compute the 16-byte RFC 9001 Section 5.8 Retry Integrity Tag over orig-dcid and retry-pkt-without-tag.
    pub fn qso_compute_retry_tag(orig_dcid: String, retry_no_tag: String) -> String {
        let key = hx("be0c690b9f66575a1d766b54e368c84e");
        let nonce = hx("461599d35d632bf2239825bb");
        let pseudo = concat(bytes_byte(orig_dcid.len()), orig_dcid, retry_no_tag);
        bytes_aes128_gcm_seal(key, nonce, pseudo, "")
    }

    /// Verify RFC 9001 Section 5.8 Retry Integrity Tag on raw-retry-pkt in constant time.
    pub fn qso_verify_retry_tag(orig_dcid: String, raw_retry_pkt: String) -> bool {
        let n = raw_retry_pkt.len();
        if ((orig_dcid.len() > 20) || (n < 17)) {
            None
        } else {
            let want = qso_compute_retry_tag(orig_dcid, (&raw_retry_pkt[0..al_wrap((n - 16))] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let got = (&raw_retry_pkt[al_wrap((n - 16))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            c::ct_eq(want, got)
        }
    }

    /// Seal an Initial packet (client TX = [0..32) of init-sl).
    pub fn qso_seal_initial(cr: QsoCtx, pn: i64, hdr: String, pt: String) -> r::Result<(QsoCtx, String), String> {
        let hs = decode_hs_state(qsoctx_hs_state(cr));
        if (al_truthy(&(qsoctx_scrubbed(cr))) || hs.is_none()) {
            r::err("ERR_STATE")
        } else {
            let ct = seal_from_sec_slice(hsstate_init_sl(hs), 0, pn, hdr, pt);
            if ct.is_none() {
                r::err("ERR_PROTO")
            } else {
                r::ok(cons(cr, ct))
            }
        }
    }

    /// Open an Initial packet (client RX = [32..64) of init-sl).
    pub fn qso_open_initial(cr: QsoCtx, pn: i64, hdr: String, ct: String) -> r::Result<(QsoCtx, String), String> {
        let hs = decode_hs_state(qsoctx_hs_state(cr));
        if (al_truthy(&(qsoctx_scrubbed(cr))) || hs.is_none()) {
            r::err("ERR_STATE")
        } else {
            let pt = open_from_sec_slice(hsstate_init_sl(hs), 32, pn, hdr, ct);
            if pt.is_none() {
                r::err("ERR_PROTO")
            } else {
                r::ok(cons(cr, pt))
            }
        }
    }

    /// Seal a Handshake packet (client TX = [0..32) of hs-sl); keeps QHSF:<hs-sl> alive for HP masking and
    /// Client Finished retransmission until explicit qso-discard-hs-keys! on HANDSHAKE_DONE or qso-scrub-keys!.
    pub fn qso_seal_hs(cr: QsoCtx, pn: i64, hdr: String, pt: String) -> r::Result<(QsoCtx, String), String> {
        let hs = decode_hs_state(qsoctx_hs_state(cr));
        let pend_sl = parse_pending_hs_sl(qsoctx_hs_state(cr));
        if al_truthy(&(qsoctx_scrubbed(cr))) {
            r::err("ERR_STATE")
        } else if ((!hs.is_none()) && (hsstate_hs_sl(hs) > 0)) {
            let ct = seal_from_sec_slice(hsstate_hs_sl(hs), 0, pn, hdr, pt);
            if ct.is_none() {
                r::err("ERR_PROTO")
            } else {
                r::ok(cons(cr, ct))
            }
        } else if (pend_sl > 0) {
            let ct = seal_from_sec_slice(pend_sl, 0, pn, hdr, pt);
            if ct.is_none() {
                r::err("ERR_PROTO")
            } else {
                r::ok(cons(cr, ct))
            }
        } else {
            r::err("ERR_STATE")
        }
    }

    /// Open a Handshake packet (client RX = [32..64) of hs-sl, including Handshake ACKs while QHSF:<hs-sl> is live).
    pub fn qso_open_hs(cr: QsoCtx, pn: i64, hdr: String, ct: String) -> r::Result<(QsoCtx, String), String> {
        let hs = decode_hs_state(qsoctx_hs_state(cr));
        let pend_sl = parse_pending_hs_sl(qsoctx_hs_state(cr));
        if al_truthy(&(qsoctx_scrubbed(cr))) {
            r::err("ERR_STATE")
        } else if ((!hs.is_none()) && (hsstate_hs_sl(hs) > 0)) {
            let pt = open_from_sec_slice(hsstate_hs_sl(hs), 32, pn, hdr, ct);
            if pt.is_none() {
                r::err("ERR_PROTO")
            } else {
                r::ok(cons(cr, pt))
            }
        } else if (pend_sl > 0) {
            let pt = open_from_sec_slice(pend_sl, 32, pn, hdr, ct);
            if pt.is_none() {
                r::err("ERR_PROTO")
            } else {
                r::ok(cons(cr, pt))
            }
        } else {
            r::err("ERR_STATE")
        }
    }

    /// True iff cr holds an active 96-byte post-handshake 1-RTT SecretSlot.
    // local
    fn app_1rtt_ready_p(cr: QsoCtx) -> bool {
        if (!al_truthy(&(qsoctx_scrubbed(cr)))) {
            if (qsoctx_opaque_handle(cr) > 0) {
                if al_truthy(&(secret_slot_live_p(qsoctx_opaque_handle(cr)))) {
                    (secret_slot_len(qsoctx_opaque_handle(cr)) == 96)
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

    /// Seal a 1-RTT packet using cur_tx_sec at [0..32) of the 96 B SecretSlot.
    pub fn qso_seal_1rtt(cr: QsoCtx, pn: i64, hdr: String, pt: String) -> r::Result<(QsoCtx, String), String> {
        if (!al_truthy(&(app_1rtt_ready_p(cr)))) {
            r::err("ERR_STATE")
        } else {
            let ct = seal_from_sec_slice(qsoctx_opaque_handle(cr), 0, pn, hdr, pt);
            if ct.is_none() {
                r::err("ERR_PROTO")
            } else {
                r::ok(cons(cr, ct))
            }
        }
    }

    /// Open a current-phase 1-RTT packet using cur_rx_sec at [32..64) of the 96 B SecretSlot.
    pub fn qso_open_1rtt_cur(cr: QsoCtx, pn: i64, hdr: String, ct: String) -> r::Result<(QsoCtx, String), String> {
        if (!al_truthy(&(app_1rtt_ready_p(cr)))) {
            r::err("ERR_STATE")
        } else {
            let pt = open_from_sec_slice(qsoctx_opaque_handle(cr), 32, pn, hdr, ct);
            if pt.is_none() {
                r::err("ERR_PROTO")
            } else {
                r::ok(cons(cr, pt))
            }
        }
    }

    /// Open a reordered previous-phase 1-RTT packet using the retained prev_rx SecretSlot (only when prev-key-live).
    pub fn qso_open_1rtt_prev(cr: QsoCtx, pn: i64, hdr: String, ct: String) -> r::Result<(QsoCtx, String), String> {
        let prev_sl = parse_prev_rx_sl(qsoctx_hs_state(cr));
        if ((!al_truthy(&(app_1rtt_ready_p(cr)))) ||
            (!al_truthy(&(qsoctx_prev_key_live(cr)))) ||
            (prev_sl <= 0)) {
            r::err("ERR_STATE")
        } else {
            let pt = open_from_sec_slice(prev_sl, 0, pn, hdr, ct);
            if pt.is_none() {
                r::err("ERR_PROTO")
            } else {
                r::ok(cons(cr, pt))
            }
        }
    }

    /// Probe a candidate opposite-phase 1-RTT packet under ku(cur_rx_sec) WITHOUT mutating cr;
    /// mints a valid QsoCandToken ONLY on AEAD authentication success.
    pub fn qso_open_1rtt_cand(cr: QsoCtx, pn: i64, hdr: String, ct: String) -> r::Result<(String, QsoCandToken), String> {
        if ((!al_truthy(&(app_1rtt_ready_p(cr)))) || (pn < 0) || (ct.len() < 16)) {
            r::err("ERR_STATE")
        } else {
            let sl = qsoctx_opaque_handle(cr);
            let cur_rx = secret_slot_slice(sl, 32, 32);
            let cand_rx = secret_slot_hkdf_expand(1, cur_rx, hkdf_label_info(32, "quic ku", ""), 32);
            let ks = secret_slot_hkdf_expand(1, cand_rx, hkdf_label_info(16, "quic key", ""), 16);
            let iv = secret_slot_hkdf_iv12(1, cand_rx, hkdf_label_info(12, "quic iv", ""));
            let pt = secret_slot_aead_open(1, ks, pn_nonce(iv, pn), hdr, ct);
            let _w1 = wipe_sl(ks);
            let _w2 = wipe_sl(cand_rx);
            let _w3 = wipe_sl(cur_rx);
            if pt.is_none() {
                r::err("ERR_PROTO")
            } else {
                let rx_ep = qsoctx_rx_ku_epoch(cr);
                r::ok(
                    cons(
                        pt,
                        make_qsocandtoken(
                            qsoctx_session_id(cr),
                            qsoctx_gen(cr),
                            rx_ep,
                            al_wrap((rx_ep + 1)),
                            (qsoctx_cur_rx_phase(cr) ^ 1),
                            pn,
                            true
                        )
                    )
                )
            }
        }
    }

    /// Atomically commit a verified candidate RX Key Update and respond with TX rotation when rx_epoch' > tx_epoch
    /// (RFC 9001 Section 6.2), rejecting pre-confirmation KU and wiping superseded SecretSlots deterministically.
    pub fn qso_ku_commit_rx_and_respond_tx_bang(cr: QsoCtx, tok: QsoCandToken) -> r::Result<QsoCtx, String> {
        if ((!al_truthy(&(app_1rtt_ready_p(cr)))) || (parse_pending_hs_sl(qsoctx_hs_state(cr)) > 0)) {
            r::err("ERR_STATE")
        } else if ((!al_truthy(&(qsocandtoken_valid(tok)))) ||
            (!(qsocandtoken_session_id(tok) == qsoctx_session_id(cr))) ||
            (!(qsocandtoken_gen(tok) == qsoctx_gen(cr))) ||
            (!(qsocandtoken_prev_rx_epoch(tok) == qsoctx_rx_ku_epoch(cr))) ||
            (!(qsocandtoken_next_rx_epoch(tok) == al_wrap((qsoctx_rx_ku_epoch(cr) + 1)))) ||
            (!(qsocandtoken_next_phase(tok) == (qsoctx_cur_rx_phase(cr) ^ 1)))) {
            r::err("ERR_PROTO")
        } else {
            let old_sl = qsoctx_opaque_handle(cr);
            let old_prev = parse_prev_rx_sl(qsoctx_hs_state(cr));
            let nrx_ep = qsocandtoken_next_rx_epoch(tok);
            let rot_tx = (nrx_ep > qsoctx_tx_ku_epoch(cr));
            let old_tx = secret_slot_slice(old_sl, 0, 32);
            let old_rx = secret_slot_slice(old_sl, 32, 32);
            let tx_hp = secret_slot_slice(old_sl, 64, 16);
            let rx_hp = secret_slot_slice(old_sl, 80, 16);
            let new_rx = secret_slot_hkdf_expand(1, old_rx, hkdf_label_info(32, "quic ku", ""), 32);
            let new_tx = if al_truthy(&(rot_tx)) {
                secret_slot_hkdf_expand(1, old_tx, hkdf_label_info(32, "quic ku", ""), 32)
            } else {
                old_tx
            };
            let new_sl = pack_1rtt_96(new_tx, new_rx, tx_hp, rx_hp);
            let _w0 = wipe_sl(old_prev);
            let _w1 = (if al_truthy(&(rot_tx)) { wipe_sl(new_tx) } else { None });
            let _w2 = wipe_sl(new_rx);
            let _w3 = wipe_sl(old_tx);
            let _w5 = wipe_sl(tx_hp);
            let _w6 = wipe_sl(rx_hp);
            let _w7 = wipe_sl(old_sl);
            r::ok(
                make_qsoctx(
                    qsoctx_session_id(cr),
                    qsoctx_gen(cr),
                    qsoctx_suite_id(cr),
                    qsoctx_aead_limit(cr),
                    nrx_ep,
                    if al_truthy(&(rot_tx)) {
                        al_wrap((qsoctx_tx_ku_epoch(cr) + 1))
                    } else {
                        qsoctx_tx_ku_epoch(cr)
                    },
                    qsocandtoken_next_phase(tok),
                    (if al_truthy(&(rot_tx)) { (qsoctx_cur_tx_phase(cr) ^ 1) } else { qsoctx_cur_tx_phase(cr) }),
                    true,
                    None,
                    new_sl,
                    concat("QPRV:", old_rx.to_string())
                )
            )
        }
    }

    /// Trusted QuicCryptoPort adapter bridge for os_net_quic_v1 Q8-verified peer Key Update: validates all
    /// epoch/phase/session/gen/trigger-pn invariants BEFORE mutating or discarding any retained QHSF Handshake
    /// SecretSlot (zero stale-slot side effects on error; callers must still authenticate via qso-open-1rtt-cand).
    pub fn qso_ku_commit_port_epoch_bang(cr: QsoCtx, sid: i64, gen: i64, prev_ep: i64, next_ep: i64, next_phase: i64, trig_pn: i64, valid: bool) -> r::Result<QsoCtx, String> {
        if (!al_truthy(&(app_1rtt_ready_p(cr)))) {
            r::err("ERR_STATE")
        } else if ((!al_truthy(&(valid))) ||
            (trig_pn < 0) ||
            (!(sid == qsoctx_session_id(cr))) ||
            (!(gen == qsoctx_gen(cr))) ||
            (!(prev_ep == qsoctx_rx_ku_epoch(cr))) ||
            (!(next_ep == al_wrap((qsoctx_rx_ku_epoch(cr) + 1)))) ||
            (!(next_phase == (qsoctx_cur_rx_phase(cr) ^ 1)))) {
            r::err("ERR_PROTO")
        } else {
            let c_clean = qso_discard_hs_keys_bang(cr);
            qso_ku_commit_rx_and_respond_tx_bang(c_clean, make_qsocandtoken(sid, gen, prev_ep, next_ep, next_phase, trig_pn, true))
        }
    }

    /// Trusted QuicCryptoPort adapter bridge for os_net_quic_v1 Q8-confirmed local TX Key Update:
    /// validates 1-RTT readiness and tx_ku_epoch == rx_ku_epoch BEFORE discarding any retained QHSF slot.
    pub fn qso_ku_advance_tx_port_bang(cr: QsoCtx) -> r::Result<QsoCtx, String> {
        if ((!al_truthy(&(app_1rtt_ready_p(cr)))) || (!(qsoctx_tx_ku_epoch(cr) == qsoctx_rx_ku_epoch(cr)))) {
            r::err("ERR_STATE")
        } else {
            qso_ku_advance_tx_bang(qso_discard_hs_keys_bang(cr))
        }
    }

    /// Locally initiate a 1-RTT TX Key Update (RFC 9001 Section 6.2): requires handshake confirmed
    /// (hs keys discarded) and tx_ku_epoch == rx_ku_epoch (no unconfirmed local update in flight).
    pub fn qso_ku_advance_tx_bang(cr: QsoCtx) -> r::Result<QsoCtx, String> {
        if ((!al_truthy(&(app_1rtt_ready_p(cr)))) ||
            (parse_pending_hs_sl(qsoctx_hs_state(cr)) > 0) ||
            (!(qsoctx_tx_ku_epoch(cr) == qsoctx_rx_ku_epoch(cr)))) {
            r::err("ERR_STATE")
        } else {
            let old_sl = qsoctx_opaque_handle(cr);
            let old_tx = secret_slot_slice(old_sl, 0, 32);
            let cur_rx = secret_slot_slice(old_sl, 32, 32);
            let tx_hp = secret_slot_slice(old_sl, 64, 16);
            let rx_hp = secret_slot_slice(old_sl, 80, 16);
            let new_tx = secret_slot_hkdf_expand(1, old_tx, hkdf_label_info(32, "quic ku", ""), 32);
            let new_sl = pack_1rtt_96(new_tx, cur_rx, tx_hp, rx_hp);
            let _w1 = wipe_sl(new_tx);
            let _w2 = wipe_sl(old_tx);
            let _w3 = wipe_sl(cur_rx);
            let _w5 = wipe_sl(tx_hp);
            let _w6 = wipe_sl(rx_hp);
            let _w7 = wipe_sl(old_sl);
            r::ok(
                make_qsoctx(
                    qsoctx_session_id(cr),
                    qsoctx_gen(cr),
                    qsoctx_suite_id(cr),
                    qsoctx_aead_limit(cr),
                    qsoctx_rx_ku_epoch(cr),
                    al_wrap((qsoctx_tx_ku_epoch(cr) + 1)),
                    qsoctx_cur_rx_phase(cr),
                    (qsoctx_cur_tx_phase(cr) ^ 1),
                    qsoctx_prev_key_live(cr),
                    None,
                    new_sl,
                    qsoctx_hs_state(cr)
                )
            )
        }
    }

    /// Compute 5-byte RFC 9001 Section 5.4.3 AES-128-ECB header protection mask for space (0/1/2 RX or 10/11/12 TX).
    pub fn qso_hp_mask(cr: QsoCtx, space: i64, sample16: String) -> r::Result<String, String> {
        if (al_truthy(&(qsoctx_scrubbed(cr))) || (!(sample16.len() == 16))) {
            r::err("ERR_STATE")
        } else if ((space == 2) || (space == 12)) {
            let m = hp_from_1rtt_slice(qsoctx_opaque_handle(cr), (if (space == 12) { 64 } else { 80 }), sample16);
            if m.is_none() {
                r::err("ERR_STATE")
            } else {
                r::ok(m)
            }
        } else {
            let hs = decode_hs_state(qsoctx_hs_state(cr));
            let pend_sl = parse_pending_hs_sl(qsoctx_hs_state(cr));
            if ((!hs.is_none()) && ((space == 0) || (space == 10))) {
                let m = hp_from_sec_slice(hsstate_init_sl(hs), (if (space == 10) { 0 } else { 32 }), sample16);
                if m.is_none() {
                    r::err("ERR_STATE")
                } else {
                    r::ok(m)
                }
            } else if ((!hs.is_none()) && ((space == 1) || (space == 11))) {
                let m = hp_from_sec_slice(hsstate_hs_sl(hs), (if (space == 11) { 0 } else { 32 }), sample16);
                if m.is_none() {
                    r::err("ERR_STATE")
                } else {
                    r::ok(m)
                }
            } else if ((pend_sl > 0) && ((space == 1) || (space == 11))) {
                let m = hp_from_sec_slice(pend_sl, (if (space == 11) { 0 } else { 32 }), sample16);
                if m.is_none() {
                    r::err("ERR_STATE")
                } else {
                    r::ok(m)
                }
            } else {
                r::err("ERR_STATE")
            }
        }
    }

    /// Empty default QsoFacts before handshake verification.
    // local
    fn empty_facts() -> QsoFacts {
        make_qsofacts(0, 0, 0, 0, 0, "", 0, 0)
    }

    /// Encode one QUIC transport parameter (id, bytes).
    // local
    fn tp_bytes(id: i64, b: String) -> String {
        concat(enc_vlq(id), enc_vlq(b.len()), b)
    }

    /// Encode one QUIC integer transport parameter.
    // local
    fn tp_int(id: i64, v: i64) -> String {
        tp_bytes(id, enc_vlq(v))
    }

    /// Build client QUIC transport parameters carrying initial_source_connection_id and conservative limits.
    // local
    fn build_client_tp(scid: String) -> String {
        concat(tp_int(1, 30000), tp_int(3, 1452), tp_int(4, 1048576), tp_int(5, 262144), tp_int(6, 262144), tp_int(7, 262144), tp_int(8, 100), tp_int(9, 100), tp_int(14, 4), tp_bytes(15, scid))
    }

    /// Decode QUIC transport parameters into (map id -> raw bytes), rejecting duplicates and truncation.
    /// Parameter IDs span the full RFC 9000 62-bit VLQ range: IDs < 2^60 are stored by numeric i64 key in acc,
    /// while unknown IDs in [2^60, 2^62-1] have unique 8-byte wire encodings tracked in seen-hi for exact
    /// duplicate detection and skipped after checking their value length against remaining bytes (end - p).
    // local
    fn decode_tp(s: String, off: i64, end: i64, acc: HashMap<i64, String>, seen_hi: HashMap<String, bool>) -> Option<HashMap<i64, String>> {
        if (off >= end) {
            acc
        } else {
            let b0 = al_at(s, off);
            let k = (b0 >> 6);
            if ((k == 3) &&
                (al_wrap((off + 8)) <= end) &&
                ((al_wrap(((b0 & 63) << 24)) | (al_wrap((al_at(s, al_wrap((off + 1))) << 16)) | bytes_u16be_at(s, al_wrap((off + 2))))) > 268435455)) {
                let raw_id = (&s[off..al_wrap((off + 8))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let len_r = dec_vlq(s, al_wrap((off + 8)), end);
                if (len_r.is_none() || seen_hi.contains_key(raw_id)) {
                    None
                } else {
                    let p = tail(len_r);
                    let n = head(len_r);
                    if ((n < 0) || (n > al_wrap((end - p)))) {
                        None
                    } else {
                        decode_tp(s, al_wrap((p + n)), end, acc, map_put(seen_hi, raw_id, true))
                    }
                }
            } else {
                let id_r = dec_vlq(s, off, end);
                if id_r.is_none() {
                    None
                } else {
                    let len_r = dec_vlq(s, tail(id_r), end);
                    if len_r.is_none() {
                        None
                    } else {
                        let p = tail(len_r);
                        let n = head(len_r);
                        if ((n < 0) || (n > al_wrap((end - p))) || acc.contains_key(head(id_r))) {
                            None
                        } else {
                            decode_tp(s, al_wrap((p + n)), end, map_put(acc, head(id_r), (&s[p..al_wrap((p + n))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)), seen_hi)
                        }
                    }
                }
            }
        }
    }

    /// Decode a raw QUIC transport_parameters extension body into (map id -> raw bytes) for IDs < 2^60, or nil on truncation or duplicates.
    /// Unknown IDs >= 2^60 (up to 2^62 - 1) are duplicate-checked and length-checked, then skipped rather than inserted into the map.
    pub fn qso_decode_transport_params(s: String) -> Option<HashMap<i64, String>> {
        decode_tp(s, 0, s.len(), HashMap::new(), HashMap::new())
    }

    /// Decode integer transport parameter or default/error (-1).
    // local
    fn tp_get_int(m: HashMap<i64, String>, id: i64, dflt: i64) -> i64 {
        if (!m.contains_key(id)) {
            dflt
        } else {
            let raw = m.get(id);
            let r0 = dec_vlq(raw, 0, raw.len());
            if ((!r0.is_none()) && (tail(r0) == raw.len())) {
                head(r0)
            } else {
                -1
            }
        }
    }

    /// Build TLS 1.3 QUIC ClientHello (ALPN "h3", TLS_AES_128_GCM_SHA256, X25519MLKEM768 + X25519, ext 0x0039).
    // local
    fn build_quic_ch(sni: String, scid: String, seed32: String, kex_policy: i64) -> r::Result<String, String> {
        let rnd = tc::hkdf_expand_label_h(32, seed32, "qso ch random", "", 32);
        let xpk = if (kex_policy == 1) {
            ""
        } else {
            {
                let xsk = tc::hkdf_expand_label_h(32, seed32, "qso x25519", "", 32);
                let __xar_m = c::x25519_base(xsk);
                if false {
                    p
                } else if false {
                    ""
                } else {
                    None
                }
            }
        };
        let hyb_pk = if (kex_policy == 2) {
            ""
        } else {
            {
                let ml_seed = tc::hkdf_expand_label_h(32, seed32, "qso mlkem seed", "", 64);
                let hyb_xsk = tc::hkdf_expand_label_h(32, seed32, "qso hyb x25519", "", 32);
                let __xar_m = kem::x25519_mlkem768_client_share(ml_seed, hyb_xsk);
                if false {
                    p
                } else if false {
                    ""
                } else {
                    None
                }
            }
        };
        if ((!(kex_policy == 1)) && (!(xpk.len() == 32))) {
            r::err("ERR_PROTO")
        } else if ((kex_policy == 1) && (!(hyb_pk.len() == 1216))) {
            r::err("ERR_PROTO")
        } else {
            let sni_ext = (if (sni.len() == 0) { "" } else { tls_ext(0, vec16(concat(bytes_byte(0), vec16(sni)))) });
            let alpn_ext = tls_ext(16, vec16(concat(bytes_byte(2), "h3")));
            let sv_ext = tls_ext(43, concat(bytes_byte(2), u16be(772)));
            let sa_ext = tls_ext(13, vec16(concat(u16be(2055), u16be(1027), u16be(1283), u16be(2052), u16be(2308), u16be(2309), u16be(2310))));
            let use_hyb = (hyb_pk.len() == 1216);
            let only_hyb = (if al_truthy(&(use_hyb)) { (kex_policy == 1) } else { None });
            let groups = (if al_truthy(&(only_hyb)) { u16be(4588) } else { (if al_truthy(&(use_hyb)) { concat(u16be(4588), u16be(29)) } else { u16be(29) }) });
            let shares = (if al_truthy(&(only_hyb)) { concat(u16be(4588), vec16(hyb_pk)) } else { (if al_truthy(&(use_hyb)) { concat(u16be(4588), vec16(hyb_pk), u16be(29), vec16(xpk)) } else { concat(u16be(29), vec16(xpk)) }) });
            let sg_ext = tls_ext(10, vec16(groups));
            let ks_ext = tls_ext(51, vec16(shares));
            let tp_ext = tls_ext(57, build_client_tp(scid));
            let exts = concat(sni_ext, alpn_ext, sv_ext, sa_ext, sg_ext, ks_ext, tp_ext);
            let body = concat(u16be(771), rnd, bytes_byte(0), vec16(u16be(4865)), concat(bytes_byte(1), bytes_byte(0)), vec16(exts));
            r::ok(hs_wrap(1, body))
        }
    }

    /// Parse ServerHello extensions rejecting duplicates and malformed lengths on known extensions (43, 51).
    // local
    fn parse_sh_exts(s: String, p: i64, end: i64, seen: HashMap<i64, bool>, ver: i64, grp: i64, sh: String) -> Option<(i64, (i64, String))> {
        if (p == end) {
            cons(ver, cons(grp, sh))
        } else if (al_wrap((p + 4)) > end) {
            None
        } else {
            let et = rd16(s, p);
            let el = rd16(s, al_wrap((p + 2)));
            let vp = al_wrap((p + 4));
            let nxt = al_wrap((vp + el));
            if ((nxt > end) || seen.contains_key(et)) {
                None
            } else if (et == 43) {
                if (!(el == 2)) {
                    None
                } else {
                    parse_sh_exts(s, nxt, end, map_put(seen, et, true), rd16(s, vp), grp, sh)
                }
            } else if (et == 51) {
                if (el < 4) {
                    None
                } else {
                    let g = rd16(s, vp);
                    let kl = rd16(s, al_wrap((vp + 2)));
                    if (!(al_wrap((4 + kl)) == el)) {
                        None
                    } else {
                        parse_sh_exts(s, nxt, end, map_put(seen, et, true), ver, g, (&s[al_wrap((vp + 4))..nxt] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
                    }
                }
            } else {
                parse_sh_exts(s, nxt, end, map_put(seen, et, true), ver, grp, sh)
            }
        }
    }

    /// Parse ServerHello body, verifying legacy_version 0x0303, 0-byte echoed session ID, TLS 1.3 (0x0304),
    /// suite 0x1301, and rejecting HRR magic + RFC 8446 Section 4.1.3 downgrade sentinels.
    // local
    fn parse_sh(body: String) -> Option<(i64, String)> {
        let n = body.len();
        if (n < 40) {
            None
        } else {
            let lver = rd16(body, 0);
            let rnd = (&body[2..34] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let tail8 = (&body[26..34] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let sid_len = al_at(body, 34);
            let p1 = al_wrap((35 + sid_len));
            if ((!(lver == 771)) ||
                (!(sid_len == 0)) ||
                (rnd == hx("cf21ad74e59a6111be1d8c021e65b891c2a211167abb8c5e079e09e2c8a8339c")) ||
                (tail8 == hx("444f574e47524401")) ||
                (tail8 == hx("444f574e47524400")) ||
                (al_wrap((p1 + 5)) > n)) {
                None
            } else {
                let cs = rd16(body, p1);
                let comp = al_at(body, al_wrap((p1 + 2)));
                let el = rd16(body, al_wrap((p1 + 3)));
                if ((!(cs == 4865)) || (!(comp == 0)) || (!(al_wrap((al_wrap((p1 + 5)) + el)) == n))) {
                    None
                } else {
                    let ex = parse_sh_exts(body, al_wrap((p1 + 5)), n, HashMap::new(), 0, 0, "");
                    if (ex.is_none() || (!(head(ex) == 772))) {
                        None
                    } else {
                        tail(ex)
                    }
                }
            }
        }
    }

    /// Parse EncryptedExtensions rejecting duplicates and malformed ALPN lengths; returns (alpn . tp-bytes) or nil.
    // local
    fn parse_ee_loop(s: String, p: i64, end: i64, seen: HashMap<i64, bool>, alpn: String, tp: String) -> Option<(String, String)> {
        if (p == end) {
            cons(alpn, tp)
        } else if (al_wrap((p + 4)) > end) {
            None
        } else {
            let et = rd16(s, p);
            let el = rd16(s, al_wrap((p + 2)));
            let vp = al_wrap((p + 4));
            let nxt = al_wrap((vp + el));
            if ((nxt > end) || seen.contains_key(et)) {
                None
            } else if (et == 16) {
                if (el < 4) {
                    None
                } else {
                    let ll = rd16(s, vp);
                    let pl = al_at(s, al_wrap((vp + 2)));
                    if ((!(al_wrap((2 + ll)) == el)) || (!(al_wrap((1 + pl)) == ll)) || (pl == 0)) {
                        None
                    } else {
                        parse_ee_loop(s, nxt, end, map_put(seen, et, true), (&s[al_wrap((vp + 3))..nxt] /* approximate: byte-string sub, panics off a UTF-8 boundary */), tp)
                    }
                }
            } else if (et == 57) {
                parse_ee_loop(s, nxt, end, map_put(seen, et, true), alpn, (&s[vp..nxt] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
            } else {
                parse_ee_loop(s, nxt, end, map_put(seen, et, true), alpn, tp)
            }
        }
    }

    /// Extract leaf DER certificate from a TLS 1.3 Certificate message body, requiring empty request context
    /// (RFC 8446 Section 4.4.2) and valid CertificateEntry extensions bounds, or "".
    // local
    fn parse_cert_leaf(body: String) -> String {
        let n = body.len();
        if ((n < 4) || (!(al_at(body, 0) == 0))) {
            ""
        } else {
            let clen = rd24(body, 1);
            if ((!(al_wrap((4 + clen)) == n)) || (clen < 5)) {
                ""
            } else {
                let dlen = rd24(body, 4);
                if ((dlen <= 0) || (al_wrap((9 + dlen)) > n)) {
                    ""
                } else {
                    let elen = rd16(body, al_wrap((7 + dlen)));
                    if (al_wrap((al_wrap((9 + dlen)) + elen)) > n) {
                        ""
                    } else {
                        (&body[7..al_wrap((7 + dlen))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                    }
                }
            }
        }
    }

    /// True iff pins contains a 32-byte match for either SHA-256(spki-der) or raw 32-byte Ed25519 leaf pubkey.
    // local
    fn pin_matches_p(pins: Vec<String>, spki_pin: String, raw_ed: String) -> bool {
        if pins.is_none() {
            None
        } else if ((head(pins).len() == 32) &&
            (al_truthy(&(c::ct_eq(head(pins), spki_pin))) ||
                ((raw_ed.len() == 32) && al_truthy(&(c::ct_eq(head(pins), raw_ed)))))) {
            true
        } else {
            pin_matches_p(tail(pins), spki_pin, raw_ed)
        }
    }

    /// Verify TLS 1.3 CertificateVerify signature over transcript hash th using parsed leaf cert public key.
    // local
    fn verify_leaf_cv(cert: xext::X509cert, scheme: i64, sig: String, th: String) -> bool {
        let msg = concat(zbytes(0), "                                                                ", "TLS 1.3, server CertificateVerify", bytes_byte(0), th);
        let pub_ = xext::x509cert_spki(cert);
        let salg = (if (scheme == 2055) { xext::make_sigalg("1.3.101.112", sym("ed25519"), None) } else { (if (scheme == 1027) { xext::make_sigalg("1.2.840.10045.4.3.2", sym("ecdsa-sha256"), None) } else { (if (scheme == 1283) { xext::make_sigalg("1.2.840.10045.4.3.3", sym("ecdsa-sha384"), None) } else { (if (scheme == 2052) { xext::make_sigalg(
            "1.2.840.113549.1.1.10",
            sym("rsa-pss"),
            xext::make_pssparams(sym("sha256"), sym("sha256"), 32)
        ) } else { (if (scheme == 2308) { xext::make_sigalg("2.16.840.1.101.3.4.3.17", sym("mldsa44"), None) } else { (if (scheme == 2309) { xext::make_sigalg("2.16.840.1.101.3.4.3.18", sym("mldsa65"), None) } else { (if (scheme == 2310) { xext::make_sigalg("2.16.840.1.101.3.4.3.19", sym("mldsa87"), None) } else { None }) }) }) }) }) }) });
        if salg.is_none() {
            None
        } else {
            let __xar_m = xver::x509_verify_signature(msg, salg, sig, pub_, 2048, None);
            if false {
                ok
            } else if false {
                None
            } else {
                None
            }
        }
    }

    /// Walk TLS 1.3 Handshake flight messages (EE, Certificate, CertificateVerify, Finished) from buf.
    // local
    fn parse_hs_flight(buf: String, p: i64, n: i64, acc: Vec<(i64, (String, String))>) -> r::Result<(Vec<(i64, (String, String))>, String), String> {
        if (al_wrap((n - p)) < 4) {
            r::ok(cons(reverse(acc), (&buf[p..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
        } else {
            let mt = al_at(buf, p);
            let ml = rd24(buf, al_wrap((p + 1)));
            if (ml > max_hs_buf()) {
                r::err("ERR_PROTO")
            } else if (al_wrap((al_wrap((p + 4)) + ml)) > n) {
                r::ok(cons(reverse(acc), (&buf[p..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
            } else {
                let end = al_wrap((al_wrap((p + 4)) + ml));
                parse_hs_flight(buf, end, n, cons(
                    cons(
                        mt,
                        cons(
                            (&buf[al_wrap((p + 4))..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                            (&buf[p..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                        )
                    ),
                    acc
                ))
            }
        }
    }

    /// Complete Handshake flight verification (EE + Cert + CV + Fin), derive 1-RTT 128 B SecretSlot,
    /// wipe handshake SecretSlots, clear hs-state == "", and return Client Finished in tx-crypto-hs.
    // local
    fn finish_hs_flight(cr: QsoCtx, hs: HsState, msgs: Vec<(i64, (String, String))>, pol: QsoPolicy) -> r::Result<(QsoCtx, QsoTlsStep), String> {
        if (!(msgs.len() == 4)) {
            r::err("ERR_PROTO")
        } else {
            let m_ee = nth(0, msgs);
            let m_ct = nth(1, msgs);
            let m_cv = nth(2, msgs);
            let m_fn = nth(3, msgs);
            if (!((head(m_ee) == 8) && (head(m_ct) == 11) && (head(m_cv) == 15) && (head(m_fn) == 20))) {
                r::err("ERR_PROTO")
            } else {
                let ee_b = head(tail(m_ee));
                let ee_r = if ((ee_b.len() >= 2) && (al_wrap((2 + rd16(ee_b, 0))) == ee_b.len())) {
                    parse_ee_loop(ee_b, 2, ee_b.len(), HashMap::new(), "", "")
                } else {
                    None
                };
                let tpm = (if ee_r.is_none() { None } else { qso_decode_transport_params(tail(ee_r)) });
                if (ee_r.is_none() || tpm.is_none() || (tail(ee_r).len() == 0)) {
                    r::err("ERR_PROTO")
                } else {
                    let alpn = head(ee_r);
                    let tp_odcid = al_map_get_or(tpm, 0, "");
                    let tp_iscid = al_map_get_or(tpm, 15, "");
                    let tp_md = tp_get_int(tpm, 4, 0);
                    let tp_sd_bl = tp_get_int(tpm, 5, 0);
                    let tp_sd_br = tp_get_int(tpm, 6, 0);
                    let tp_sd_u = tp_get_int(tpm, 7, 0);
                    let tp_mb = tp_get_int(tpm, 8, 0);
                    let tp_mu = tp_get_int(tpm, 9, 0);
                    let tp_ade = tp_get_int(tpm, 10, 3);
                    let tp_mad = tp_get_int(tpm, 11, 25);
                    let tp_acl = tp_get_int(tpm, 14, 2);
                    let tp_mig_bad = (tpm.contains_key(12) && (!(tpm.get(12).len() == 0)));
                    let rtok = al_map_get_or(tpm, 2, "");
                    let tp_ok = if (alpn == "h3") {
                        if tpm.contains_key(0) {
                            if al_truthy(&(c::ct_eq(tp_odcid, hsstate_orig_dcid(hs)))) {
                                (
                                    tpm.contains_key(15) &&
                                    (
                                        (tp_iscid.len() > 0) &&
                                        (
                                            (tp_iscid.len() <= 20) &&
                                            (
                                                ((!tpm.contains_key(2)) || (rtok.len() == 16)) &&
                                                (
                                                    (!al_truthy(&(tp_mig_bad))) &&
                                                    (
                                                        (tp_md >= 0) &&
                                                        (
                                                            (tp_sd_bl >= 0) &&
                                                            (
                                                                (tp_sd_br >= 0) &&
                                                                (
                                                                    (tp_sd_u >= 0) &&
                                                                    (
                                                                        (tp_mb >= 0) &&
                                                                        (
                                                                            (tp_mu >= 0) &&
                                                                            ((tp_ade >= 0) && ((tp_ade <= 20) && ((tp_mad >= 0) && ((tp_mad < 16384) && (tp_acl >= 2)))))
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    let leaf_der = parse_cert_leaf(head(tail(m_ct)));
                    let cert_r = if (al_truthy(&(tp_ok)) && (leaf_der.len() > 0)) {
                        x509::x509_parse_der(leaf_der)
                    } else {
                        r::err("bad")
                    };
                    let cv_b = head(tail(m_cv));
                    let tr_ee = concat(hsstate_transcript(hs), tail(tail(m_ee)));
                    let tr_ct = concat(tr_ee, tail(tail(m_ct)));
                    let tr_cv = concat(tr_ct, tail(tail(m_cv)));
                    let tr_sf = concat(tr_cv, tail(tail(m_fn)));
                    let __xar_m = cert_r;
                    if false {
                        r::err("ERR_PROTO")
                    } else if false {
                        if ((cv_b.len() < 4) || (!(al_wrap((4 + rd16(cv_b, 2))) == cv_b.len()))) {
                            r::err("ERR_PROTO")
                        } else {
                            let cv_ok = verify_leaf_cv(cert, rd16(cv_b, 0), (&cv_b[4..cv_b.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), c::sha256(tr_ct));
                            let has_sni = (qsopolicy_sni(pol).len() > 0);
                            let san_ok = if al_truthy(&(has_sni)) {
                                {
                                    let __xar_m_2 = xext::x509_verify_host(cert, qsopolicy_sni(pol), true);
                                    if false {
                                        ok
                                    } else if false {
                                        None
                                    } else {
                                        None
                                    }
                                }
                            } else {
                                None
                            };
                            let spki_pin = c::sha256(xext::x509cert_spki_der(cert));
                            let raw_ed = {
                                let __xar_m_2 = xext::x509cert_spki(cert);
                                if false {
                                    pk
                                } else {
                                    ""
                                }
                            };
                            let pin_ok = pin_matches_p(qsopolicy_pins(pol), spki_pin, raw_ed);
                            let sfin_raw = head(tail(m_fn));
                            let fin_ok = if (!(sfin_raw.len() == 32)) {
                                None
                            } else {
                                {
                                    let s_hs_sl = secret_slot_slice(hsstate_hs_sl(hs), 32, 32);
                                    let fk_s_sl = secret_slot_hkdf_expand(1, s_hs_sl, hkdf_label_info(32, "finished", ""), 32);
                                    let exp_sfin_sl = secret_slot_hmac_into(1, fk_s_sl, c::sha256(tr_cv));
                                    let got_sfin_sl = secret_slot_from_bytes(sfin_raw);
                                    let eq_ok = secret_slot_ct_eq(exp_sfin_sl, got_sfin_sl);
                                    let _wf1 = wipe_sl(s_hs_sl);
                                    let _wf2 = wipe_sl(fk_s_sl);
                                    let _wf3 = wipe_sl(exp_sfin_sl);
                                    let _wf4 = wipe_sl(got_sfin_sl);
                                    eq_ok
                                }
                            };
                            if ((!al_truthy(&(cv_ok))) || (!al_truthy(&(fin_ok)))) {
                                r::err("ERR_PROTO")
                            } else if ((!al_truthy(&(san_ok))) || (!al_truthy(&(pin_ok)))) {
                                r::err("ERR_RIGHTS")
                            } else {
                                let hs_sec_sl = hsstate_hs_sec_sl(hs);
                                let d_sl = secret_slot_hkdf_expand(1, hs_sec_sl, hkdf_label_info(32, "derived", c::sha256("")), 32);
                                let master_sl = secret_slot_hmac_into(1, d_sl, zbytes(32));
                                let th_sf = c::sha256(tr_sf);
                                let c_ap_sl = secret_slot_hkdf_expand(1, master_sl, hkdf_label_info(32, "c ap traffic", th_sf), 32);
                                let s_ap_sl = secret_slot_hkdf_expand(1, master_sl, hkdf_label_info(32, "s ap traffic", th_sf), 32);
                                let tx_hp_sl = secret_slot_hkdf_expand(1, c_ap_sl, hkdf_label_info(16, "quic hp", ""), 16);
                                let rx_hp_sl = secret_slot_hkdf_expand(1, s_ap_sl, hkdf_label_info(16, "quic hp", ""), 16);
                                let slot96 = pack_1rtt_96(c_ap_sl, s_ap_sl, tx_hp_sl, rx_hp_sl);
                                let fk_c = secret_slot_aead_open(2, hsstate_wrap_sl(hs), zbytes(12), "qso-fkc", hsstate_wrapped_fkc(hs));
                                let cfin_vd = (if ((!fk_c.is_none()) && (fk_c.len() == 32)) { c::hmac_sha256(fk_c, th_sf) } else { "" });
                                let _wm1 = wipe_sl(d_sl);
                                let _wm2 = wipe_sl(master_sl);
                                let _wm3 = wipe_sl(c_ap_sl);
                                let _wm4 = wipe_sl(s_ap_sl);
                                let _wm6 = wipe_sl(tx_hp_sl);
                                let _wm7 = wipe_sl(rx_hp_sl);
                                let _wi = wipe_sl(hsstate_init_sl(hs));
                                let _ww = wipe_sl(hsstate_wrap_sl(hs));
                                let _ws = wipe_sl(hsstate_hs_sec_sl(hs));
                                let hyb_bit = (if (hsstate_stage(hs) == 2) { 1 } else { 0 });
                                if (!(cfin_vd.len() == 32)) {
                                    wipe_sl(hsstate_hs_sl(hs));
                                    wipe_sl(slot96);
                                    r::err("ERR_STATE")
                                } else {
                                    let cfin_msg = hs_wrap(20, cfin_vd);
                                    let cr2 = make_qsoctx(
                                        qsoctx_session_id(cr),
                                        qsoctx_gen(cr),
                                        qso_suite_gcm128(),
                                        qsoctx_aead_limit(cr),
                                        0,
                                        0,
                                        0,
                                        0,
                                        None,
                                        None,
                                        slot96,
                                        concat("QHSF:", hsstate_hs_sl(hs).to_string())
                                    );
                                    let facts = make_qsofacts(
                                        772,
                                        0,
                                        (if al_truthy(&(san_ok)) { 1 } else { 0 }),
                                        (if al_truthy(&(pin_ok)) { 1 } else { 0 }),
                                        hyb_bit,
                                        alpn,
                                        0,
                                        1
                                    );
                                    let step = make_qsotlsstep(
                                        "",
                                        cfin_msg,
                                        true,
                                        true,
                                        true,
                                        alpn,
                                        tp_iscid,
                                        tp_odcid,
                                        al_map_get_or(tpm, 16, ""),
                                        tp_md,
                                        tp_sd_br,
                                        tp_mb,
                                        tp_mu,
                                        rtok,
                                        facts
                                    );
                                    r::ok(cons(cr2, step))
                                }
                            }
                        }
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// Execute one pure TLS-over-QUIC 1.3 handshake step (Initial CH/SH with fragmented SH buffering, or
    /// Handshake EE+Cert+CV+Fin). Requires a 32-byte eph-seed32 during Stages 0 and 1.
    pub fn qso_tls_step(cr: QsoCtx, space: i64, in_crypto: String, pol: QsoPolicy, eph_seed32: String) -> r::Result<(QsoCtx, QsoTlsStep), String> {
        let hs = decode_hs_state(qsoctx_hs_state(cr));
        if (al_truthy(&(qsoctx_scrubbed(cr))) || hs.is_none()) {
            r::err("ERR_STATE")
        } else if ((hsstate_stage(hs) == 0) && (space == qso_space_initial()) && (in_crypto.len() == 0)) {
            if (!(eph_seed32.len() == 32)) {
                r::err("ERR_ARG")
            } else {
                let __xar_m = build_quic_ch(qsopolicy_sni(pol), hsstate_client_scid(hs), eph_seed32, qsopolicy_kex_policy(pol));
                if false {
                    r::err(e)
                } else if false {
                    let hs2 = make_hsstate(
                        1,
                        hsstate_init_sl(hs),
                        0,
                        hsstate_wrap_sl(hs),
                        0,
                        hsstate_client_scid(hs),
                        hsstate_orig_dcid(hs),
                        ch,
                        "",
                        ""
                    );
                    let cr2 = make_qsoctx(
                        qsoctx_session_id(cr),
                        qsoctx_gen(cr),
                        qsoctx_suite_id(cr),
                        qsoctx_aead_limit(cr),
                        0,
                        0,
                        0,
                        0,
                        None,
                        None,
                        hsstate_init_sl(hs),
                        encode_hs_state(hs2)
                    );
                    let st0 = make_qsotlsstep(ch, "", None, None, None, "", "", "", "", 0, 0, 0, 0, "", empty_facts());
                    r::ok(cons(cr2, st0))
                } else {
                    None
                }
            }
        } else if ((hsstate_stage(hs) == 1) && (space == qso_space_initial())) {
            let shbuf = concat(hsstate_hs_buf(hs), in_crypto);
            if (!(eph_seed32.len() == 32)) {
                r::err("ERR_ARG")
            } else if (shbuf.len() > max_hs_buf()) {
                r::err("ERR_PROTO")
            } else if (shbuf.len() < 4) {
                let hs2 = make_hsstate(
                    1,
                    hsstate_init_sl(hs),
                    0,
                    hsstate_wrap_sl(hs),
                    0,
                    hsstate_client_scid(hs),
                    hsstate_orig_dcid(hs),
                    hsstate_transcript(hs),
                    shbuf,
                    ""
                );
                let cr2 = make_qsoctx(
                    qsoctx_session_id(cr),
                    qsoctx_gen(cr),
                    qsoctx_suite_id(cr),
                    qsoctx_aead_limit(cr),
                    0,
                    0,
                    0,
                    0,
                    None,
                    None,
                    hsstate_init_sl(hs),
                    encode_hs_state(hs2)
                );
                r::ok(cons(cr2, make_qsotlsstep("", "", None, None, None, "", "", "", "", 0, 0, 0, 0, "", empty_facts())))
            } else {
                let mt = al_at(shbuf, 0);
                let ml = rd24(shbuf, 1);
                if ((!(mt == 2)) || (ml > max_hs_buf())) {
                    r::err("ERR_PROTO")
                } else if (shbuf.len() < al_wrap((4 + ml))) {
                    let hs2 = make_hsstate(
                        1,
                        hsstate_init_sl(hs),
                        0,
                        hsstate_wrap_sl(hs),
                        0,
                        hsstate_client_scid(hs),
                        hsstate_orig_dcid(hs),
                        hsstate_transcript(hs),
                        shbuf,
                        ""
                    );
                    let cr2 = make_qsoctx(
                        qsoctx_session_id(cr),
                        qsoctx_gen(cr),
                        qsoctx_suite_id(cr),
                        qsoctx_aead_limit(cr),
                        0,
                        0,
                        0,
                        0,
                        None,
                        None,
                        hsstate_init_sl(hs),
                        encode_hs_state(hs2)
                    );
                    r::ok(cons(cr2, make_qsotlsstep("", "", None, None, None, "", "", "", "", 0, 0, 0, 0, "", empty_facts())))
                } else if (!(al_wrap((4 + ml)) == shbuf.len())) {
                    r::err("ERR_PROTO")
                } else {
                    let sh = parse_sh((&shbuf[4..shbuf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                    if sh.is_none() {
                        r::err("ERR_PROTO")
                    } else {
                        let grp = head(sh);
                        let peer_share = tail(sh);
                        let is_hyb = (grp == 4588);
                        let pol_ok = (if (qsopolicy_kex_policy(pol) == 1) { is_hyb } else { (if (qsopolicy_kex_policy(pol) == 2) { (grp == 29) } else { (if al_truthy(&(is_hyb)) { is_hyb } else { (grp == 29) }) }) });
                        let ss = (if (!al_truthy(&(pol_ok))) { "" } else { (if (al_truthy(&(is_hyb)) && (peer_share.len() == 1120)) { {
                            let ml_seed = tc::hkdf_expand_label_h(32, eph_seed32, "qso mlkem seed", "", 64);
                            let hxsk = tc::hkdf_expand_label_h(32, eph_seed32, "qso hyb x25519", "", 32);
                            let __xar_m = kem::x25519_mlkem768_client_decaps(ml_seed, hxsk, peer_share);
                            if false {
                                s
                            } else if false {
                                ""
                            } else {
                                None
                            }
                        } } else { (if ((grp == 29) && (peer_share.len() == 32)) { {
                            let xsk = tc::hkdf_expand_label_h(32, eph_seed32, "qso x25519", "", 32);
                            let __xar_m = c::x25519(xsk, peer_share);
                            if false {
                                s
                            } else if false {
                                ""
                            } else {
                                None
                            }
                        } } else { "" }) }) });
                        if (ss.len() == 0) {
                            r::err("ERR_PROTO")
                        } else {
                            let tr = concat(hsstate_transcript(hs), shbuf);
                            let th = c::sha256(tr);
                            let early = c::hkdf_extract(zbytes(32), zbytes(32));
                            let d0 = tc::derive_secret_h(32, early, "derived", "");
                            let hs_sec_raw = c::hkdf_extract(d0, ss);
                            let hs_sec_sl = secret_slot_from_bytes(hs_sec_raw);
                            let c_hs_raw = tc::hkdf_expand_label_h(32, hs_sec_raw, "c hs traffic", th, 32);
                            let fk_c_raw = tc::hkdf_expand_label_h(32, c_hs_raw, "finished", "", 32);
                            let wrapped_fkc = secret_slot_aead_seal(2, hsstate_wrap_sl(hs), zbytes(12), "qso-fkc", fk_c_raw);
                            let c_hs_sl = secret_slot_hkdf_expand(1, hs_sec_sl, hkdf_label_info(32, "c hs traffic", th), 32);
                            let s_hs_sl = secret_slot_hkdf_expand(1, hs_sec_sl, hkdf_label_info(32, "s hs traffic", th), 32);
                            let hs_pair_sl = secret_slot_concat(c_hs_sl, s_hs_sl);
                            let _w1 = wipe_sl(c_hs_sl);
                            let _w2 = wipe_sl(s_hs_sl);
                            let hs2 = make_hsstate(
                                (if al_truthy(&(is_hyb)) { 2 } else { 3 }),
                                hsstate_init_sl(hs),
                                hs_pair_sl,
                                hsstate_wrap_sl(hs),
                                hs_sec_sl,
                                hsstate_client_scid(hs),
                                hsstate_orig_dcid(hs),
                                tr,
                                "",
                                wrapped_fkc
                            );
                            let cr2 = make_qsoctx(
                                qsoctx_session_id(cr),
                                qsoctx_gen(cr),
                                qsoctx_suite_id(cr),
                                qsoctx_aead_limit(cr),
                                0,
                                0,
                                0,
                                0,
                                None,
                                None,
                                hs_pair_sl,
                                encode_hs_state(hs2)
                            );
                            let st1 = make_qsotlsstep("", "", true, None, None, "", "", "", "", 0, 0, 0, 0, "", empty_facts());
                            r::ok(cons(cr2, st1))
                        }
                    }
                }
            }
        } else if (((hsstate_stage(hs) == 2) || (hsstate_stage(hs) == 3)) && (space == qso_space_handshake())) {
            let nbuf = concat(hsstate_hs_buf(hs), in_crypto);
            if (nbuf.len() > max_hs_buf()) {
                r::err("ERR_PROTO")
            } else {
                let __xar_m = parse_hs_flight(nbuf, 0, nbuf.len(), None);
                if false {
                    r::err(e)
                } else if false {
                    let msgs = head(pr);
                    let rem = tail(pr);
                    if (msgs.len() < 4) {
                        let hs2 = make_hsstate(
                            hsstate_stage(hs),
                            hsstate_init_sl(hs),
                            hsstate_hs_sl(hs),
                            hsstate_wrap_sl(hs),
                            hsstate_hs_sec_sl(hs),
                            hsstate_client_scid(hs),
                            hsstate_orig_dcid(hs),
                            hsstate_transcript(hs),
                            nbuf,
                            hsstate_wrapped_fkc(hs)
                        );
                        let cr2 = make_qsoctx(
                            qsoctx_session_id(cr),
                            qsoctx_gen(cr),
                            qsoctx_suite_id(cr),
                            qsoctx_aead_limit(cr),
                            0,
                            0,
                            0,
                            0,
                            None,
                            None,
                            qsoctx_opaque_handle(cr),
                            encode_hs_state(hs2)
                        );
                        r::ok(cons(cr2, make_qsotlsstep("", "", true, None, None, "", "", "", "", 0, 0, 0, 0, "", empty_facts())))
                    } else if (rem.len() > 0) {
                        r::err("ERR_PROTO")
                    } else {
                        finish_hs_flight(cr, hs, msgs, pol)
                    }
                } else {
                    None
                }
            }
        } else {
            r::err("ERR_STATE")
        }
    }

    /// Extract client key share (group . share-bytes) from a ClientHello built by build-quic-ch.
    // local
    fn find_ch_share(s: String, p: i64, end: i64) -> Option<(i64, String)> {
        if (al_wrap((p + 4)) > end) {
            None
        } else {
            let et = rd16(s, p);
            let el = rd16(s, al_wrap((p + 2)));
            let vp = al_wrap((p + 4));
            let nxt = al_wrap((vp + el));
            if (nxt > end) {
                None
            } else if ((et == 51) && (el >= 6)) {
                let g = rd16(s, al_wrap((vp + 2)));
                let kl = rd16(s, al_wrap((vp + 4)));
                if (al_wrap((al_wrap((vp + 6)) + kl)) > nxt) {
                    None
                } else {
                    cons(
                        g,
                        (&s[al_wrap((vp + 6))..al_wrap((al_wrap((vp + 6)) + kl))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                    )
                }
            } else {
                find_ch_share(s, nxt, end)
            }
        }
    }

    /// Build a complete RFC 9001 server handshake flight (SH + EE/Cert/CV/Fin) + server SecretSlots
    /// answering client-ch for sni, orig-dcid, srv-scid, retry-scid ("" if no Retry), and 16-byte reset-token.
    pub fn qso_build_server_flight(client_ch: String, sni: String, orig_dcid: String, srv_scid: String, retry_scid: String, reset_tok16: String, srv_seed32: String) -> r::Result<QsoSrvFlight, String> {
        if ((client_ch.len() < 45) || (!(srv_seed32.len() == 32))) {
            r::err("ERR_ARG")
        } else {
            let ch_b = (&client_ch[4..client_ch.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let p1 = al_wrap((35 + al_at(ch_b, 34)));
            let p2 = al_wrap((al_wrap((p1 + 2)) + rd16(ch_b, p1)));
            let p3 = al_wrap((al_wrap((p2 + 1)) + al_at(ch_b, p2)));
            let ex_end = al_wrap((al_wrap((p3 + 2)) + rd16(ch_b, p3)));
            let ks = (if (ex_end <= ch_b.len()) { find_ch_share(ch_b, al_wrap((p3 + 2)), ex_end) } else { None });
            if ks.is_none() {
                r::err("ERR_PROTO")
            } else {
                let grp = head(ks);
                let cli_pub = tail(ks);
                let kex_r = if (grp == 4588) {
                    {
                        let __xar_m = kem::x25519_mlkem768_server_encaps(
                        cli_pub,
                        tc::hkdf_expand_label_h(32, srv_seed32, "qso srv m", "", 32),
                        tc::hkdf_expand_label_h(32, srv_seed32, "qso srv hyb x", "", 32)
                    );
                        if false {
                            cons(kem::kemenc_ct(e), kem::kemenc_ss(e))
                        } else if false {
                            cons("", "")
                        } else {
                            None
                        }
                    }
                } else {
                    {
                        let xsk = tc::hkdf_expand_label_h(32, srv_seed32, "qso srv x", "", 32);
                        let __xar_m = c::x25519(xsk, cli_pub);
                        if false {
                            let __xar_m_2 = c::x25519_base(xsk);
                            if false {
                                cons(pk, ss)
                            } else if false {
                                cons("", "")
                            } else {
                                None
                            }
                        } else if false {
                            cons("", "")
                        } else {
                            None
                        }
                    }
                };
                let srv_share = head(kex_r);
                let ss = tail(kex_r);
                if (ss.len() == 0) {
                    r::err("ERR_PROTO")
                } else {
                    let srnd = tc::hkdf_expand_label_h(32, srv_seed32, "qso sh rnd", "", 32);
                    let sh_exts = concat(tls_ext(43, u16be(772)), tls_ext(51, concat(u16be(grp), vec16(srv_share))));
                    let sh = hs_wrap(2, concat(u16be(771), srnd, bytes_byte(0), u16be(4865), bytes_byte(0), vec16(sh_exts)));
                    let tr_sh = concat(client_ch, sh);
                    let th_sh = c::sha256(tr_sh);
                    let early = c::hkdf_extract(zbytes(32), zbytes(32));
                    let d0 = tc::derive_secret_h(32, early, "derived", "");
                    let hs_sec = c::hkdf_extract(d0, ss);
                    let c_hs = tc::hkdf_expand_label_h(32, hs_sec, "c hs traffic", th_sh, 32);
                    let s_hs = tc::hkdf_expand_label_h(32, hs_sec, "s hs traffic", th_sh, 32);
                    let ed_seed = tc::hkdf_expand_label_h(32, srv_seed32, "qso leaf ed25519", "", 32);
                    let ed_pub = {
                        let __xar_m = c::ed25519_public_key(ed_seed);
                        if false {
                            p
                        } else if false {
                            ""
                        } else {
                            None
                        }
                    };
                    let dn = vec![cons("CN", sni)];
                    let spec = x509::make_certbuildspec(
                        1,
                        dn,
                        dn,
                        1700000000,
                        1900000000,
                        None,
                        None,
                        0,
                        xext::ku_digital_signature(),
                        vec![xext::oid_eku_server_auth()],
                        vec![sni],
                        None,
                        None,
                        None,
                        None,
                        None,
                        None,
                        None
                    );
                    let leaf_der = {
                        let __xar_m = x509::x509_build_cert(spec, xext::pked25519(ed_pub), x509::prived25519(ed_seed, ed_pub));
                        if false {
                            d
                        } else if false {
                            ""
                        } else {
                            None
                        }
                    };
                    let leaf_cert = {
                        let __xar_m = x509::x509_parse_der(leaf_der);
                        if false {
                            ct
                        } else if false {
                            panic!("{}", e);
                        } else {
                            None
                        }
                    };
                    let leaf_pin = c::sha256(xext::x509cert_spki_der(leaf_cert));
                    let srv_tp = concat(tp_bytes(0, orig_dcid), (if (reset_tok16.len() == 16) { tp_bytes(2, reset_tok16) } else { "" }), tp_int(4, 1048576), tp_int(5, 262144), tp_int(6, 262144), tp_int(7, 262144), tp_int(8, 100), tp_int(9, 100), tp_bytes(15, srv_scid), (if (retry_scid.len() > 0) { tp_bytes(16, retry_scid) } else { "" }));
                    let ee = hs_wrap(8, vec16(concat(tls_ext(16, vec16(concat(bytes_byte(2), "h3"))), tls_ext(57, srv_tp))));
                    let cert_msg = hs_wrap(11, concat(bytes_byte(0), vec24(concat(vec24(leaf_der), u16be(0)))));
                    let tr_ct = concat(tr_sh, ee, cert_msg);
                    let cv_msg_bytes = concat("                                                                ", "TLS 1.3, server CertificateVerify", bytes_byte(0), c::sha256(tr_ct));
                    let cv_sig = {
                        let __xar_m = c::ed25519_sign(ed_seed, cv_msg_bytes);
                        if false {
                            sg
                        } else if false {
                            ""
                        } else {
                            None
                        }
                    };
                    let cv = hs_wrap(15, concat(u16be(2055), vec16(cv_sig)));
                    let tr_cv = concat(tr_ct, cv);
                    let sfin = hs_wrap(20, tc::tls13_finished_verify(s_hs, c::sha256(tr_cv)));
                    let tr_sf = concat(tr_cv, sfin);
                    let th_sf = c::sha256(tr_sf);
                    let d1 = tc::derive_secret_h(32, hs_sec, "derived", "");
                    let master = c::hkdf_extract(d1, zbytes(32));
                    let c_ap = tc::hkdf_expand_label_h(32, master, "c ap traffic", th_sf, 32);
                    let s_ap = tc::hkdf_expand_label_h(32, master, "s ap traffic", th_sf, 32);
                    let s_ap_sl = secret_slot_from_bytes(s_ap);
                    let c_ap_sl = secret_slot_from_bytes(c_ap);
                    let tx_hp = secret_slot_hkdf_expand(1, s_ap_sl, hkdf_label_info(16, "quic hp", ""), 16);
                    let rx_hp = secret_slot_hkdf_expand(1, c_ap_sl, hkdf_label_info(16, "quic hp", ""), 16);
                    let srv_app_sl = pack_1rtt_96(s_ap_sl, c_ap_sl, tx_hp, rx_hp);
                    let srv_init_sl = derive_initial_pair_slot(orig_dcid);
                    let c_hs_sl = secret_slot_from_bytes(c_hs);
                    let s_hs_sl = secret_slot_from_bytes(s_hs);
                    let srv_hs_sl = secret_slot_concat(c_hs_sl, s_hs_sl);
                    let _w1 = wipe_sl(s_ap_sl);
                    let _w2 = wipe_sl(c_ap_sl);
                    let _w4 = wipe_sl(tx_hp);
                    let _w5 = wipe_sl(rx_hp);
                    let _w6 = wipe_sl(c_hs_sl);
                    let _w7 = wipe_sl(s_hs_sl);
                    r::ok(
                        make_qsosrvflight(
                            sh,
                            concat(ee, cert_msg, cv, sfin),
                            srv_init_sl,
                            srv_hs_sl,
                            srv_app_sl,
                            leaf_pin,
                            ed_pub
                        )
                    )
                }
            }
        }
    }

    /// Server-side 1-RTT seal using server 96 B SecretSlot ([0..32) = s_ap).
    pub fn qso_srv_seal_1rtt(srv_app_sl: i64, pn: i64, hdr: String, pt: String) -> Option<String> {
        seal_from_sec_slice(srv_app_sl, 0, pn, hdr, pt)
    }

    /// Server-side 1-RTT open using server 96 B SecretSlot ([32..64) = c_ap).
    pub fn qso_srv_open_1rtt(srv_app_sl: i64, pn: i64, hdr: String, ct: String) -> Option<String> {
        open_from_sec_slice(srv_app_sl, 32, pn, hdr, ct)
    }

    /// Advance server 96 B SecretSlot (tx and/or rx) by one RFC 9001 Key Update generation, wiping old slot.
    pub fn qso_srv_ku_advance_bang(srv_app_sl: i64, adv_tx: bool, adv_rx: bool) -> i64 {
        let old_tx = secret_slot_slice(srv_app_sl, 0, 32);
        let old_rx = secret_slot_slice(srv_app_sl, 32, 32);
        let tx_hp = secret_slot_slice(srv_app_sl, 64, 16);
        let rx_hp = secret_slot_slice(srv_app_sl, 80, 16);
        let new_tx = if al_truthy(&(adv_tx)) {
            secret_slot_hkdf_expand(1, old_tx, hkdf_label_info(32, "quic ku", ""), 32)
        } else {
            old_tx
        };
        let new_rx = if al_truthy(&(adv_rx)) {
            secret_slot_hkdf_expand(1, old_rx, hkdf_label_info(32, "quic ku", ""), 32)
        } else {
            old_rx
        };
        let new_sl = pack_1rtt_96(new_tx, new_rx, tx_hp, rx_hp);
        let _w1 = (if al_truthy(&(adv_tx)) { wipe_sl(new_tx) } else { None });
        let _w2 = (if al_truthy(&(adv_rx)) { wipe_sl(new_rx) } else { None });
        let _w3 = wipe_sl(old_tx);
        let _w4 = wipe_sl(old_rx);
        let _w6 = wipe_sl(tx_hp);
        let _w7 = wipe_sl(rx_hp);
        let _w8 = wipe_sl(srv_app_sl);
        new_sl
    }

}

