// [Alien pure view (go) | 103 fns, 8 structs | 0 effectful]
package acr_quic_sansio_core

// Alien semantics helpers used below
type AlSym string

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
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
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
func alInt(x any) int64 {
	switch v := x.(type) {
	case int64:
		return v
	case int:
		return int64(v)
	case float64:
		return int64(v)
	case string:
		var n int64
		neg := false
		i := 0
		if i < len(v) && v[i] == '-' { neg = true; i++ }
		for ; i < len(v) && v[i] >= '0' && v[i] <= '9'; i++ { n = n*10 + int64(v[i]-'0') }
		if neg { return -n }
		return n
	default:
		return 0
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

// module acr_quic_sansio_core

// export: qso-suite-gcm128, qso-aead-limit-gcm, qso-space-initial, qso-space-handshake, qso-space-1rtt, qsopolicy, make-qsopolicy, qsopolicy-sni, qsopolicy-pins, qsopolicy-kex-policy, qsofacts, make-qsofacts, qsofacts-tls-ver, qsofacts-chain-ok, qsofacts-san-ok, qsofacts-pin-ok, qsofacts-kex-hybrid, qsofacts-alpn, qsofacts-resumed, qsofacts-key-ok, qsotlsstep, make-qsotlsstep, qsotlsstep-tx-crypto-init, qsotlsstep-tx-crypto-hs, qsotlsstep-hs-keys-ready, qsotlsstep-app-keys-ready, qsotlsstep-verified-id-fin, qsotlsstep-alpn, qsotlsstep-tp-init-scid, qsotlsstep-tp-orig-dcid, qsotlsstep-tp-retry-scid, qsotlsstep-tp-max-data, qsotlsstep-tp-max-stream-data, qsotlsstep-tp-max-bidi, qsotlsstep-tp-max-uni, qsotlsstep-tp-reset-token, qsotlsstep-facts, qsoctx, make-qsoctx, qsoctx-session-id, qsoctx-gen, qsoctx-suite-id, qsoctx-aead-limit, qsoctx-rx-ku-epoch, qsoctx-tx-ku-epoch, qsoctx-cur-rx-phase, qsoctx-cur-tx-phase, qsoctx-prev-key-live, qsoctx-scrubbed, qsoctx-opaque-handle, qsoctx-hs-state, qsocandtoken, qsocandtoken-session-id, qsocandtoken-gen, qsocandtoken-prev-rx-epoch, qsocandtoken-next-rx-epoch, qsocandtoken-next-phase, qsocandtoken-trigger-pn, qsocandtoken-valid, qso-init-ctx, qso-rekey-initial!, qso-discard-hs-keys!, qso-ku-retire-prev!, qso-scrub-keys!, qso-slots-live-p, qso-seal-initial, qso-open-initial, qso-seal-hs, qso-open-hs, qso-seal-1rtt, qso-open-1rtt-cur, qso-open-1rtt-prev, qso-open-1rtt-cand, qso-ku-commit-rx-and-respond-tx!, qso-ku-commit-port-epoch!, qso-ku-advance-tx!, qso-ku-advance-tx-port!, qso-hp-mask, qso-verify-retry-tag, qso-compute-retry-tag, qso-tls-step, qso-decode-transport-params, qso1rttkeys, qso1rttkeys-tx-epoch, qso1rttkeys-rx-epoch, qso1rttkeys-wiped, qso-epoch-keys-open, qso-epoch-keys-live-p, qso-epoch-seal-1rtt, qso-epoch-open-1rtt, qso-epoch-seal-1rtt-into, qso-epoch-open-1rtt-into, qso-epoch-open-1rtt-into!, qso-epoch-hp-mask, qso-epoch-hp-mask!, qso-epoch-protect-1rtt-into, qso-epoch-unprotect-1rtt-into, qso-epoch-unprotect-1rtt-into!, qso-epoch-keys-wipe!, qsosrvflight, make-qsosrvflight, qsosrvflight-sh, qsosrvflight-hs-flight, qsosrvflight-init-slot, qsosrvflight-hs-slot, qsosrvflight-app-slot, qsosrvflight-leaf-pin, qsosrvflight-leaf-ed-pub, qso-build-server-flight, qso-srv-seal-1rtt, qso-srv-open-1rtt, qso-srv-ku-advance!

// import result as r

// import crypto as c

// import crypto_mlkem as kem

// import acr_tls_crypto as tc

// import acr_tls_pqc as pqc

// import x509 as x509

// import x509_ext as xext

// import x509_verify as xver

// import x509_pqc as xpqc

// TLS_AES_128_GCM_SHA256 (0x1301).
func qsoSuiteGcm128() int64 {
	return 4865
}

// RFC 9001 Section 6.6 AEAD confidentiality packet limit for AES-GCM (2^23).
func qsoAeadLimitGcm() int64 {
	return 8388608
}

// Packet number spaces matching os_net_quic_access.
func qsoSpaceInitial() int64 {
	return 0
}

// Handshake packet number space.
func qsoSpaceHandshake() int64 {
	return 1
}

// 1-RTT application packet number space.
func qsoSpace1rtt() int64 {
	return 2
}

// Hard DoS limits for sans-I/O QUIC handshake buffering.
// local
func maxHsBuf() int64 {
	return 16384
}

// local
func maxTranscript() int64 {
	return 24576
}

// Per-connection TLS policy passed into qso-tls-step.
type QsoPolicy struct {
	Sni string
	Pins []string
	KexPolicy int64
}

func makeQsopolicy(sni string, pins []string, kexPolicy int64) QsoPolicy {
	return QsoPolicy{Sni: sni, Pins: pins, KexPolicy: kexPolicy}
}

// Verified TLS 1.3 handshake facts returned on handshake completion.
type QsoFacts struct {
	TlsVer int64
	ChainOk int64
	SanOk int64
	PinOk int64
	KexHybrid int64
	Alpn string
	Resumed int64
	KeyOk int64
}

func makeQsofacts(tlsVer int64, chainOk int64, sanOk int64, pinOk int64, kexHybrid int64, alpn string, resumed int64, keyOk int64) QsoFacts {
	return QsoFacts{TlsVer: tlsVer, ChainOk: chainOk, SanOk: sanOk, PinOk: pinOk, KexHybrid: kexHybrid, Alpn: alpn, Resumed: resumed, KeyOk: keyOk}
}

// Output of one pure TLS-over-QUIC handshake step including RFC 9000 Section 7.3 CID params.
type QsoTlsStep struct {
	TxCryptoInit string
	TxCryptoHs string
	HsKeysReady bool
	AppKeysReady bool
	VerifiedIdFin bool
	Alpn string
	TpInitScid string
	TpOrigDcid string
	TpRetryScid string
	TpMaxData int64
	TpMaxStreamData int64
	TpMaxBidi int64
	TpMaxUni int64
	TpResetToken string
	Facts QsoFacts
}

func makeQsotlsstep(txCryptoInit string, txCryptoHs string, hsKeysReady bool, appKeysReady bool, verifiedIdFin bool, alpn string, tpInitScid string, tpOrigDcid string, tpRetryScid string, tpMaxData int64, tpMaxStreamData int64, tpMaxBidi int64, tpMaxUni int64, tpResetToken string, facts QsoFacts) QsoTlsStep {
	return QsoTlsStep{TxCryptoInit: txCryptoInit, TxCryptoHs: txCryptoHs, HsKeysReady: hsKeysReady, AppKeysReady: appKeysReady, VerifiedIdFin: verifiedIdFin, Alpn: alpn, TpInitScid: tpInitScid, TpOrigDcid: tpOrigDcid, TpRetryScid: tpRetryScid, TpMaxData: tpMaxData, TpMaxStreamData: tpMaxStreamData, TpMaxBidi: tpMaxBidi, TpMaxUni: tpMaxUni, TpResetToken: tpResetToken, Facts: facts}
}

// Pure sans-I/O QUIC crypto context; post-handshake opaque-handle holds ONE 128-byte SecretSlot
// (cur_tx_sec[32] || cur_rx_sec[32] || prev_rx_sec[32] || tx_hp[16] || rx_hp[16]) and hs-state == "".
type QsoCtx struct {
	SessionId int64
	Gen int64
	SuiteId int64
	AeadLimit int64
	RxKuEpoch int64
	TxKuEpoch int64
	CurRxPhase int64
	CurTxPhase int64
	PrevKeyLive bool
	Scrubbed bool
	OpaqueHandle int64
	HsState string
}

func makeQsoctx(sessionId int64, gen int64, suiteId int64, aeadLimit int64, rxKuEpoch int64, txKuEpoch int64, curRxPhase int64, curTxPhase int64, prevKeyLive bool, scrubbed bool, opaqueHandle int64, hsState string) QsoCtx {
	return QsoCtx{SessionId: sessionId, Gen: gen, SuiteId: suiteId, AeadLimit: aeadLimit, RxKuEpoch: rxKuEpoch, TxKuEpoch: txKuEpoch, CurRxPhase: curRxPhase, CurTxPhase: curTxPhase, PrevKeyLive: prevKeyLive, Scrubbed: scrubbed, OpaqueHandle: opaqueHandle, HsState: hsState}
}

// Authenticated candidate KeyUpdate token minted ONLY on successful qso-open-1rtt-cand AEAD open.
type QsoCandToken struct {
	SessionId int64
	Gen int64
	PrevRxEpoch int64
	NextRxEpoch int64
	NextPhase int64
	TriggerPn int64
	Valid bool
}

func makeQsocandtoken(sessionId int64, gen int64, prevRxEpoch int64, nextRxEpoch int64, nextPhase int64, triggerPn int64, valid bool) QsoCandToken {
	return QsoCandToken{SessionId: sessionId, Gen: gen, PrevRxEpoch: prevRxEpoch, NextRxEpoch: nextRxEpoch, NextPhase: nextPhase, TriggerPn: triggerPn, Valid: valid}
}

// Deterministic RFC 9001 server flight bundle for self-tests and loopback interop.
type QsoSrvFlight struct {
	Sh string
	HsFlight string
	InitSlot int64
	HsSlot int64
	AppSlot int64
	LeafPin string
	LeafEdPub string
}

func makeQsosrvflight(sh string, hsFlight string, initSlot int64, hsSlot int64, appSlot int64, leafPin string, leafEdPub string) QsoSrvFlight {
	return QsoSrvFlight{Sh: sh, HsFlight: hsFlight, InitSlot: initSlot, HsSlot: hsSlot, AppSlot: appSlot, LeafPin: leafPin, LeafEdPub: leafEdPub}
}

// Wipe a SecretSlot handle if positive and live.
// local
func wipeSl(h int64) bool {
	if ((h > 0) && alTruthy(secretSlotLiveP(h))) {
		return secretSlotWipeBang(h)
	} else {
		panic("non-exhaustive")
	}
}

// Big-endian 16-bit encoding.
// local
func u16be(v int64) string {
	return alCat(bytesByte((alShr(v, 8) & 255)), bytesByte((v & 255)))
}

// Big-endian 24-bit encoding.
// local
func u24be(v int64) string {
	return alCat(bytesByte((alShr(v, 16) & 255)), bytesByte((alShr(v, 8) & 255)), bytesByte((v & 255)))
}

// Read big-endian 16-bit integer at s[p..p+2).
// local
func rd16(s string, p int64) int64 {
	return bytesU16beAt(s, p)
}

// Read big-endian 24-bit integer at s[p..p+3).
// local
func rd24(s string, p int64) int64 {
	return (alWrap(alShl(bytesU16beAt(s, p), 8)) | alAt(s, alWrap((p + 2))))
}

// Encode QUIC VLQ integer (RFC 9000 Section 16).
// local
func encVlq(v int64) string {
	if (v < 64) {
		return bytesByte(v)
	} else if (v < 16384) {
		return u16be((16384 | v))
	} else if (v < 1073741824) {
		return alCat(u16be((32768 | alShr(v, 16))), u16be((v & 65535)))
	} else {
		return alCat(u16be((49152 | alShr(v, 48))), u16be((alShr(v, 32) & 65535)), u16be((alShr(v, 16) & 65535)), u16be((v & 65535)))
	}
}

// Decode one QUIC VLQ integer at s[p..end), returning (val . next-p) or nil.
// local
func decVlq(s string, p int64, end int64) *struct{ Head int64; Tail int64 } {
	if (p >= end) {
		return nil
	} else {
		b0 := alAt(s, p)
		k := alShr(b0, 6)
		__xar_case_k := k
		switch __xar_case_k {
		case 0:
			return alCons((b0 & 63), alWrap((p + 1)))
		case 1:
			if (alWrap((p + 2)) > end) {
				return nil
			} else {
				return alCons((alWrap(alShl((b0 & 63), 8)) | alAt(s, alWrap((p + 1)))), alWrap((p + 2)))
			}
		case 2:
			if (alWrap((p + 4)) > end) {
				return nil
			} else {
				return alCons((alWrap(alShl((b0 & 63), 24)) | (alWrap(alShl(alAt(s, alWrap((p + 1))), 16)) | bytesU16beAt(s, alWrap((p + 2))))), alWrap((p + 4)))
			}
		default:
			if (alWrap((p + 8)) > end) {
				return nil
			} else {
				hi := (alWrap(alShl((b0 & 63), 24)) | (alWrap(alShl(alAt(s, alWrap((p + 1))), 16)) | bytesU16beAt(s, alWrap((p + 2)))))
				lo := bytesU32beAt(s, alWrap((p + 4)))
				if (hi > 268435455) {
					return nil
				} else {
					return alCons((alWrap(alShl(hi, 32)) | lo), alWrap((p + 8)))
				}
			}
		}
	}
}

// Length-prefixed 16-bit TLS vector.
// local
func vec16(s string) string {
	return alCat(u16be(alLen(s)), s)
}

// Length-prefixed 24-bit TLS vector.
// local
func vec24(s string) string {
	return alCat(u24be(alLen(s)), s)
}

// TLS extension (type u16, len u16, body).
// local
func tlsExt(etype int64, body string) string {
	return alCat(u16be(etype), vec16(body))
}

// Wrap a TLS handshake message (type u8, len u24, body).
// local
func hsWrap(mt int64, body string) string {
	return alCat(bytesByte(mt), vec24(body))
}

// Decode known-valid constant hex string.
// local
func hx(s string) string {
	_ = c.hexDecode(s)
	if false {
		return b
	}
	if false {
		return ""
	}
	panic("non-exhaustive")
}

// Produce n zero bytes.
// local
func zbytes(n int64) string {
	return zbytesLoop(strbufNew(n), n)
}

// Append n zero bytes into sb.
// local
// !unique: sb: !strbuf
func zbytesLoop(sb Strbuf, n int64) string {
	if (n <= 0) {
		return strbufToStr(sb)
	} else {
		return zbytesLoop(strbufPushByteBang(sb, 0), alWrap((n - 1)))
	}
}

// RFC 8446 / 9001 HkdfLabel wire encoding (length u16 || "tls13 " + label || context).
// local
func hkdfLabelInfo(outLen int64, label string, ctx string) string {
	full := alCat("tls13 ", label)
	return alCat(u16be(outLen), bytesByte(alLen(full)), full, bytesByte(alLen(ctx)), ctx)
}

// Pre-encoded RFC 9001 HkdfLabel byte strings for hot packet-protection and KeyUpdate paths.
// local
func hkdfQuicKey() string {
	return hx("00100e746c7331332071756963206b657900")
}

// local
func hkdfQuicIv() string {
	return hx("000c0d746c733133207175696320697600")
}

// local
func hkdfQuicHp() string {
	return hx("00100d746c733133207175696320687000")
}

// local
func hkdfQuicKu() string {
	return hx("00200d746c7331332071756963206b7500")
}

// Byte-swap an unsigned 32-bit integer (little-endian <-> big-endian) without branching.
// local
func bswap32(x int64) int64 {
	return (alWrap(alShl((x & 255), 24)) | (alWrap(alShl((alShr(x, 8) & 255), 16)) | (alWrap(alShl((alShr(x, 16) & 255), 8)) | (alShr(x, 24) & 255))))
}

// XOR 12-byte base IV with 64-bit big-endian packet number pn (RFC 9001 Section 5.3; 3x u32 CT-verified).
// local
func pnNonce(iv string, pn int64) string {
	var sb Strbuf = strbufNew(12) // !unique
	var sb_2 Strbuf = strbufPushU32Bang(sb, bytesU32At(iv, 0)) // !unique
	var sb_3 Strbuf = strbufPushU32Bang(sb_2, (bytesU32At(iv, 4) ^ bswap32((alShr(pn, 32) & 4294967295)))) // !unique
	return strbufToStr(strbufPushU32Bang(sb_3, (bytesU32At(iv, 8) ^ bswap32((pn & 4294967295)))))
}

// Derive RFC 9001 Section 5.2 Initial secrets (client_in[32] || server_in[32]) into ONE 64 B SecretSlot.
// local
func deriveInitialPairSlot(odcid string) int64 {
	salt := hx("38762cf7f55934b34d179ae6a4c80cadccbb7f0a")
	initPrk := secretSlotFromBytes(c.hkdfExtract(salt, odcid))
	cSl := secretSlotHkdfExpand(1, initPrk, hkdfLabelInfo(32, "client in", ""), 32)
	sSl := secretSlotHkdfExpand(1, initPrk, hkdfLabelInfo(32, "server in", ""), 32)
	pairSl := secretSlotConcat(cSl, sSl)
	_w1 := wipeSl(initPrk)
	_w2 := wipeSl(cSl)
	_w3 := wipeSl(sSl)
	return pairSl
}

// Pack 4 post-handshake 1-RTT secrets (cur_tx[32] || cur_rx[32] || tx_hp[16] || rx_hp[16])
// into ONE 96-byte SecretSlot (exact SecretSlot payload capacity), wiping concat intermediates.
// local
func pack1rtt96(txSl int64, rxSl int64, txHp int64, rxHp int64) int64 {
	ab := secretSlotConcat(txSl, rxSl)
	cd := secretSlotConcat(txHp, rxHp)
	all := secretSlotConcat(ab, cd)
	_w1 := wipeSl(ab)
	_w2 := wipeSl(cd)
	return all
}

// Seal one AES-128-GCM QUIC packet using 32-byte traffic secret at [off..off+32) inside slot-h.
// local
func sealFromSecSlice(slotH int64, off int64, pn int64, hdr string, pt string) *string {
	if ((slotH <= 0) || (!alTruthy(secretSlotLiveP(slotH))) || (pn < 0)) {
		return nil
	} else {
		sec := secretSlotSlice(slotH, off, 32)
		ks := secretSlotHkdfExpand(1, sec, hkdfQuicKey(), 16)
		iv := secretSlotHkdfIv12(1, sec, hkdfQuicIv())
		ct := secretSlotAeadSeal(1, ks, pnNonce(iv, pn), hdr, pt)
		_w1 := wipeSl(ks)
		_w2 := wipeSl(sec)
		return ct
	}
}

// Open one AES-128-GCM QUIC packet using 32-byte traffic secret at [off..off+32) inside slot-h.
// local
func openFromSecSlice(slotH int64, off int64, pn int64, hdr string, ct string) *string {
	if ((slotH <= 0) || (!alTruthy(secretSlotLiveP(slotH))) || (pn < 0) || (alLen(ct) < 16)) {
		return nil
	} else {
		sec := secretSlotSlice(slotH, off, 32)
		ks := secretSlotHkdfExpand(1, sec, hkdfQuicKey(), 16)
		iv := secretSlotHkdfIv12(1, sec, hkdfQuicIv())
		pt := secretSlotAeadOpen(1, ks, pnNonce(iv, pn), hdr, ct)
		_w1 := wipeSl(ks)
		_w2 := wipeSl(sec)
		return pt
	}
}

// Compute 5-byte AES-128-ECB HP mask from 32-byte traffic secret at [off..off+32) inside slot-h.
// local
func hpFromSecSlice(slotH int64, off int64, sample16 string) *string {
	if ((slotH <= 0) || (!alTruthy(secretSlotLiveP(slotH))) || (!(alLen(sample16) == 16))) {
		return nil
	} else {
		sec := secretSlotSlice(slotH, off, 32)
		hps := secretSlotHkdfExpand(1, sec, hkdfQuicHp(), 16)
		blk := secretSlotAes128Ecb(hps, sample16)
		_w1 := wipeSl(hps)
		_w2 := wipeSl(sec)
		return alSub(blk, 0, 5)
	}
}

// XOR 3 pre-decoded little-endian u32 IV words with 64-bit big-endian packet number pn.
// local
func pnNonceW(w0 int64, w1 int64, w2 int64, pn int64) string {
	var sb Strbuf = strbufNew(12) // !unique
	var sb_2 Strbuf = strbufPushU32Bang(sb, w0) // !unique
	var sb_3 Strbuf = strbufPushU32Bang(sb_2, (w1 ^ bswap32((alShr(pn, 32) & 4294967295)))) // !unique
	return strbufToStr(strbufPushU32Bang(sb_3, (w2 ^ bswap32((pn & 4294967295)))))
}

// XOR 12-byte base IV with 64-bit big-endian packet number pn using fast 1-call bytes-patch-u32 when pn < 2^32.
// local
func pnNonceFast(iv string, w0 int64, w1 int64, w2 int64, pn int64) string {
	if (alShr(pn, 32) == 0) {
		return bytesPatchU32(iv, 8, (w2 ^ bswap32(pn)))
	} else {
		return pnNonceW(w0, w1, w2, pn)
	}
}

// Cached per-epoch 1-RTT SecretSlot key set (persistent TX/RX AES-128-GCM key slots, pre-decoded IVs, HP slots,
// and packed 44-byte `key(16) || iv(12) || hp(16)` bundles for single-call zero-allocation 1-RTT packet protection).
type Qso1RttKeys struct {
	TxEpoch int64
	RxEpoch int64
	TxKeySl int64
	TxIv string
	TxW0 int64
	TxW1 int64
	TxW2 int64
	RxKeySl int64
	RxIv string
	RxW0 int64
	RxW1 int64
	RxW2 int64
	TxHpSl int64
	RxHpSl int64
	TxQuicSl int64
	RxQuicSl int64
	Wiped bool
}

func makeQso1rttkeys(txEpoch int64, rxEpoch int64, txKeySl int64, txIv string, txW0 int64, txW1 int64, txW2 int64, rxKeySl int64, rxIv string, rxW0 int64, rxW1 int64, rxW2 int64, txHpSl int64, rxHpSl int64, txQuicSl int64, rxQuicSl int64, wiped bool) Qso1RttKeys {
	return Qso1RttKeys{TxEpoch: txEpoch, RxEpoch: rxEpoch, TxKeySl: txKeySl, TxIv: txIv, TxW0: txW0, TxW1: txW1, TxW2: txW2, RxKeySl: rxKeySl, RxIv: rxIv, RxW0: rxW0, RxW1: rxW1, RxW2: rxW2, TxHpSl: txHpSl, RxHpSl: rxHpSl, TxQuicSl: txQuicSl, RxQuicSl: rxQuicSl, Wiped: wiped}
}

// Pack `key(16) || iv(12) || hp(16)` into one 44-byte SecretSlot without copying secret bytes onto the GC heap.
// local
func packQuic44(ks int64, sec int64, hp int64) int64 {
	ivSl := secretSlotHkdfExpand(1, sec, hkdfQuicIv(), 12)
	kiv := secretSlotConcat(ks, ivSl)
	all := secretSlotConcat(kiv, hp)
	_w1 := wipeSl(ivSl)
	_w2 := wipeSl(kiv)
	return all
}

// Derive a persistent per-epoch Qso1RttKeys cache from an established 1-RTT QsoCtx.
func qsoEpochKeysOpen(cr QsoCtx) r.Result[Qso1RttKeys, string] {
	if (!alTruthy(app1rttReadyP(cr))) {
		return r.err("ERR_STATE")
	} else {
		sl := qsoctxOpaqueHandle(cr)
		txSec := secretSlotSlice(sl, 0, 32)
		rxSec := secretSlotSlice(sl, 32, 32)
		txKs := secretSlotHkdfExpand(1, txSec, hkdfQuicKey(), 16)
		txIv := secretSlotHkdfIv12(1, txSec, hkdfQuicIv())
		rxKs := secretSlotHkdfExpand(1, rxSec, hkdfQuicKey(), 16)
		rxIv := secretSlotHkdfIv12(1, rxSec, hkdfQuicIv())
		txHp := secretSlotSlice(sl, 64, 16)
		rxHp := secretSlotSlice(sl, 80, 16)
		txQsl := packQuic44(txKs, txSec, txHp)
		rxQsl := packQuic44(rxKs, rxSec, rxHp)
		_w1 := wipeSl(txSec)
		_w2 := wipeSl(rxSec)
		return r.ok(
			makeQso1rttkeys(
				qsoctxTxKuEpoch(cr),
				qsoctxRxKuEpoch(cr),
				txKs,
				txIv,
				bytesU32At(txIv, 0),
				bytesU32At(txIv, 4),
				bytesU32At(txIv, 8),
				rxKs,
				rxIv,
				bytesU32At(rxIv, 0),
				bytesU32At(rxIv, 4),
				bytesU32At(rxIv, 8),
				txHp,
				rxHp,
				txQsl,
				rxQsl,
				nil,
			),
		)
	}
}

// True iff every SecretSlot inside Qso1RttKeys k is live and unwiped.
func qsoEpochKeysLiveP(k Qso1RttKeys) bool {
	return ((!alTruthy(qso1rttkeysWiped(k))) &&
		(qso1rttkeysTxKeySl(k) > 0) &&
		alTruthy(secretSlotLiveP(qso1rttkeysTxKeySl(k))) &&
		(qso1rttkeysRxKeySl(k) > 0) &&
		alTruthy(secretSlotLiveP(qso1rttkeysRxKeySl(k))) &&
		(qso1rttkeysTxHpSl(k) > 0) &&
		alTruthy(secretSlotLiveP(qso1rttkeysTxHpSl(k))) &&
		(qso1rttkeysRxHpSl(k) > 0) &&
		alTruthy(secretSlotLiveP(qso1rttkeysRxHpSl(k))) &&
		(qso1rttkeysTxQuicSl(k) > 0) &&
		alTruthy(secretSlotLiveP(qso1rttkeysTxQuicSl(k))) &&
		(qso1rttkeysRxQuicSl(k) > 0) &&
		alTruthy(secretSlotLiveP(qso1rttkeysRxQuicSl(k))))
}

// Seal a 1-RTT packet using cached TX AES-128-GCM key slot (zero per-packet HKDF/slot churn).
func qsoEpochSeal1rtt(k Qso1RttKeys, pn int64, hdr string, pt string) r.Result[string, string] {
	ks := qso1rttkeysTxKeySl(k)
	if (alTruthy(qso1rttkeysWiped(k)) || (ks <= 0) || (!alTruthy(secretSlotLiveP(ks))) || (pn < 0)) {
		return r.err("ERR_STATE")
	} else {
		return r.ok(
			secretSlotAeadSeal(
				1,
				ks,
				pnNonceW(qso1rttkeysTxW0(k), qso1rttkeysTxW1(k), qso1rttkeysTxW2(k), pn),
				hdr,
				pt,
			),
		)
	}
}

// Open a 1-RTT packet using cached RX AES-128-GCM key slot (zero per-packet HKDF/slot churn).
func qsoEpochOpen1rtt(k Qso1RttKeys, pn int64, hdr string, ct string) r.Result[string, string] {
	ks := qso1rttkeysRxKeySl(k)
	if (alTruthy(qso1rttkeysWiped(k)) ||
		(ks <= 0) ||
		(!alTruthy(secretSlotLiveP(ks))) ||
		(pn < 0) ||
		(alLen(ct) < 16)) {
		return r.err("ERR_STATE")
	} else {
		pt := secretSlotAeadOpen(
			1,
			ks,
			pnNonceW(qso1rttkeysRxW0(k), qso1rttkeysRxW1(k), qso1rttkeysRxW2(k), pn),
			hdr,
			ct,
		)
		if (pt == nil) {
			return r.err("ERR_PROTO")
		} else {
			return r.ok(pt)
		}
	}
}

// Zero-allocation FBIP 1-RTT seal directly into !u8-vec dst from &u8-vec pt[0..pt-len).
// secret-slot-aead-seal-into validates handle generation atomically under the slot lock.
// !unique: dst: !u8-vec, -> !u8-vec
// &borrow: pt: &u8-vec
func qsoEpochSeal1rttInto(dst []uint8, k Qso1RttKeys, pn int64, hdr string, pt []uint8, ptLen int64) []uint8 {
	ks := qso1rttkeysTxKeySl(k)
	if (alTruthy(qso1rttkeysWiped(k)) || (ks <= 0) || (pn < 0)) {
		panic("qso: wiped or invalid 1-RTT epoch key")
	} else {
		return secretSlotAeadSealInto(
			dst,
			1,
			ks,
			pnNonceFast(qso1rttkeysTxIv(k), qso1rttkeysTxW0(k), qso1rttkeysTxW1(k), qso1rttkeysTxW2(k), pn),
			hdr,
			pt,
			ptLen,
		)
	}
}

// Zero-allocation FBIP 1-RTT open directly into !u8-vec dst from &u8-vec ct[0..ct-len); nil on auth failure.
// !unique: dst: !u8-vec
// &borrow: ct: &u8-vec
func qsoEpochOpen1rttInto(dst []uint8, k Qso1RttKeys, pn int64, hdr string, ct []uint8, ctLen int64) *[]uint8 {
	ks := qso1rttkeysRxKeySl(k)
	if (alTruthy(qso1rttkeysWiped(k)) ||
		(ks <= 0) ||
		(!alTruthy(secretSlotLiveP(ks))) ||
		(pn < 0) ||
		(ctLen < 16)) {
		return nil
	} else {
		return secretSlotAeadOpenInto(
			dst,
			1,
			ks,
			pnNonceFast(qso1rttkeysRxIv(k), qso1rttkeysRxW0(k), qso1rttkeysRxW1(k), qso1rttkeysRxW2(k), pn),
			hdr,
			ct,
			ctLen,
		)
	}
}

// Zero-allocation FBIP 1-RTT open preserving !u8-vec uniqueness in-place (fails closed via error on auth failure).
// secret-slot-aead-open-into validates handle generation atomically under the slot lock.
// !unique: dst: !u8-vec, -> !u8-vec
// &borrow: ct: &u8-vec
func qsoEpochOpen1rttIntoBang(dst []uint8, k Qso1RttKeys, pn int64, hdr string, ct []uint8, ctLen int64) []uint8 {
	ks := qso1rttkeysRxKeySl(k)
	if (alTruthy(qso1rttkeysWiped(k)) || (ks <= 0) || (pn < 0) || (ctLen < 16)) {
		panic("qso: wiped or invalid 1-RTT epoch key")
	} else {
		var res *[]uint8 = secretSlotAeadOpenInto(
			dst,
			1,
			ks,
			pnNonceFast(qso1rttkeysRxIv(k), qso1rttkeysRxW0(k), qso1rttkeysRxW1(k), qso1rttkeysRxW2(k), pn),
			hdr,
			ct,
			ctLen,
		)
		if u8Vecp(res) {
			return *res
		} else {
			panic("qso: 1-RTT authentication failed")
		}
	}
}

// Compute 5-byte 1-RTT AES-128-ECB header protection mask using cached HP key slot (tx-p=t for TX, nil for RX).
func qsoEpochHpMask(k Qso1RttKeys, txP bool, sample16 string) r.Result[string, string] {
	hps := func() any { if alTruthy(txP) { return qso1rttkeysTxHpSl(k) }; return qso1rttkeysRxHpSl(k) }()
	if (alTruthy(qso1rttkeysWiped(k)) ||
		(hps <= 0) ||
		(!alTruthy(secretSlotLiveP(hps))) ||
		(!(alLen(sample16) == 16))) {
		return r.err("ERR_STATE")
	} else {
		return r.ok(alSub(secretSlotAes128Ecb(hps, sample16), 0, 5))
	}
}

// Fast non-Result 5-byte 1-RTT AES-128-ECB header protection mask (fails closed via error on wiped/invalid key).
// secret-slot-aes128-ecb validates handle generation and sample length atomically.
func qsoEpochHpMaskBang(k Qso1RttKeys, txP bool, sample16 string) string {
	hps := func() any { if alTruthy(txP) { return qso1rttkeysTxHpSl(k) }; return qso1rttkeysRxHpSl(k) }()
	if (alTruthy(qso1rttkeysWiped(k)) || (hps <= 0)) {
		panic("qso: wiped or invalid 1-RTT HP key")
	} else {
		return alSub(secretSlotAes128Ecb(hps, sample16), 0, 5)
	}
}

// Zero-allocation 1-RTT packet protection (AEAD seal + AES-128-ECB header protection in place inside `pkt`).
// !unique: pkt: !u8-vec, -> !u8-vec
// &borrow: pt: &u8-vec
func qsoEpochProtect1rttInto(pkt []uint8, k Qso1RttKeys, pn int64, pnOff int64, pnLen int64, pt []uint8, ptLen int64) []uint8 {
	qsl := qso1rttkeysTxQuicSl(k)
	if (alTruthy(qso1rttkeysWiped(k)) || (qsl <= 0) || (pn < 0)) {
		panic("qso: wiped or invalid 1-RTT epoch key")
	} else {
		return secretSlotQuic1rttSealInto(pkt, 1, qsl, pn, pnOff, pnLen, pt, ptLen)
	}
}

// Zero-allocation 1-RTT packet unprotection (HP removal + RFC 9000 App A.3 PN recovery + AEAD open); nil on failure.
// !unique: dst: !u8-vec
// &borrow: pkt: &u8-vec
func qsoEpochUnprotect1rttInto(dst []uint8, k Qso1RttKeys, largestPn int64, pnOff int64, pkt []uint8, pktLen int64) *[]uint8 {
	qsl := qso1rttkeysRxQuicSl(k)
	if (alTruthy(qso1rttkeysWiped(k)) ||
		(qsl <= 0) ||
		(!alTruthy(secretSlotLiveP(qsl))) ||
		(largestPn < -1)) {
		return nil
	} else {
		return secretSlotQuic1rttOpenInto(dst, 1, qsl, largestPn, pnOff, pkt, pktLen)
	}
}

// Zero-allocation 1-RTT packet unprotection preserving `!u8-vec` uniqueness in-place (errors on auth failure).
// !unique: dst: !u8-vec, -> !u8-vec
// &borrow: pkt: &u8-vec
func qsoEpochUnprotect1rttIntoBang(dst []uint8, k Qso1RttKeys, largestPn int64, pnOff int64, pkt []uint8, pktLen int64) []uint8 {
	qsl := qso1rttkeysRxQuicSl(k)
	if (alTruthy(qso1rttkeysWiped(k)) || (qsl <= 0) || (largestPn < -1)) {
		panic("qso: wiped or invalid 1-RTT epoch key")
	} else {
		var res *[]uint8 = secretSlotQuic1rttOpenInto(dst, 1, qsl, largestPn, pnOff, pkt, pktLen)
		if u8Vecp(res) {
			return *res
		} else {
			panic("qso: 1-RTT authentication failed")
		}
	}
}

// Deterministically wipe all six SecretSlots in Qso1RttKeys k.
func qsoEpochKeysWipeBang(k Qso1RttKeys) Qso1RttKeys {
	_1 := wipeSl(qso1rttkeysTxKeySl(k))
	_2 := wipeSl(qso1rttkeysRxKeySl(k))
	_3 := wipeSl(qso1rttkeysTxHpSl(k))
	_4 := wipeSl(qso1rttkeysRxHpSl(k))
	_5 := wipeSl(qso1rttkeysTxQuicSl(k))
	_6 := wipeSl(qso1rttkeysRxQuicSl(k))
	return makeQso1rttkeys(
		qso1rttkeysTxEpoch(k),
		qso1rttkeysRxEpoch(k),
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
		true,
	)
}

// Compute 5-byte AES-128-ECB HP mask directly from 16-byte HP key at [off..off+16) inside 96 B 1-RTT slot.
// local
func hpFrom1rttSlice(slot96 int64, off int64, sample16 string) *string {
	if ((slot96 <= 0) ||
		(!alTruthy(secretSlotLiveP(slot96))) ||
		(!(secretSlotLen(slot96) == 96)) ||
		(!(alLen(sample16) == 16))) {
		return nil
	} else {
		hps := secretSlotSlice(slot96, off, 16)
		blk := secretSlotAes128Ecb(hps, sample16)
		_w := wipeSl(hps)
		return alSub(blk, 0, 5)
	}
}

// Decoded non-secret handshake state (ALL secret keys live exclusively in SecretSlot handles;
// wrapped-fkc is AEAD-sealed under wrap-sl so zero plaintext secrets reside in hs-state).
type HsState struct {
	Stage int64
	InitSl int64
	HsSl int64
	WrapSl int64
	HsSecSl int64
	ClientScid string
	OrigDcid string
	Transcript string
	HsBuf string
	WrappedFkc string
}

func makeHsstate(stage int64, initSl int64, hsSl int64, wrapSl int64, hsSecSl int64, clientScid string, origDcid string, transcript string, hsBuf string, wrappedFkc string) HsState {
	return HsState{Stage: stage, InitSl: initSl, HsSl: hsSl, WrapSl: wrapSl, HsSecSl: hsSecSl, ClientScid: clientScid, OrigDcid: origDcid, Transcript: transcript, HsBuf: hsBuf, WrappedFkc: wrappedFkc}
}

// Encode a length-prefixed field (u32be len || bytes).
// local
func lpEnc(s string) string {
	n := alLen(s)
	return alCat(u16be(alShr(n, 16)), u16be((n & 65535)), s)
}

// Encode an integer field as decimal ASCII length-prefixed string.
// local
func lpInt(v int64) string {
	return lpEnc(alStr(v))
}

// Decode one length-prefixed field at s[p..end) returning (bytes . next-p) or nil.
// local
func lpDec(s string, p int64, end int64) *struct{ Head string; Tail int64 } {
	if (alWrap((p + 4)) > end) {
		return nil
	} else {
		n := bytesU32beAt(s, p)
		if ((n < 0) || (alWrap((alWrap((p + 4)) + n)) > end)) {
			return nil
		} else {
			return alCons(alSub(s, alWrap((p + 4)), alWrap((alWrap((p + 4)) + n))), alWrap((alWrap((p + 4)) + n)))
		}
	}
}

// Serialize HsState into hs-state string (non-secret handles + public TLS handshake bytes + AEAD-wrapped fk_c).
// local
func encodeHsState(h HsState) string {
	return alCat("QSO1", lpInt(hsstateStage(h)), lpInt(hsstateInitSl(h)), lpInt(hsstateHsSl(h)), lpInt(hsstateWrapSl(h)), lpInt(hsstateHsSecSl(h)), lpEnc(hsstateClientScid(h)), lpEnc(hsstateOrigDcid(h)), lpEnc(hsstateTranscript(h)), lpEnc(hsstateHsBuf(h)), lpEnc(hsstateWrappedFkc(h)))
}

// Extract string value from a proven non-null lp-dec pair.
// local
func lpVal(p *struct{ Head string; Tail int64 }) string {
	if (p == nil) {
		return ""
	} else {
		return alHead(p)
	}
}

// Deserialize hs-state string back into HsState, or nil on empty/malformed state.
// local
func decodeHsState(s string) *HsState {
	n := alLen(s)
	if ((n < 4) || (!(alEqual(alSub(s, 0, 4), "QSO1")))) {
		return nil
	} else {
		f0 := lpDec(s, 4, n)
		f1 := func() any { if (f0 == nil) { return nil }; return lpDec(s, alTail(f0), n) }()
		f2 := func() any { if (f1 == nil) { return nil }; return lpDec(s, alTail(f1), n) }()
		f3 := func() any { if (f2 == nil) { return nil }; return lpDec(s, alTail(f2), n) }()
		f4 := func() any { if (f3 == nil) { return nil }; return lpDec(s, alTail(f3), n) }()
		f5 := func() any { if (f4 == nil) { return nil }; return lpDec(s, alTail(f4), n) }()
		f6 := func() any { if (f5 == nil) { return nil }; return lpDec(s, alTail(f5), n) }()
		f7 := func() any { if (f6 == nil) { return nil }; return lpDec(s, alTail(f6), n) }()
		f8 := func() any { if (f7 == nil) { return nil }; return lpDec(s, alTail(f7), n) }()
		f9 := func() any { if (f8 == nil) { return nil }; return lpDec(s, alTail(f8), n) }()
		if ((f9 == nil) || (!(alTail(f9) == n))) {
			return nil
		} else {
			return makeHsstate(
				alInt(lpVal(f0)),
				alInt(lpVal(f1)),
				alInt(lpVal(f2)),
				alInt(lpVal(f3)),
				alInt(lpVal(f4)),
				lpVal(f5),
				lpVal(f6),
				lpVal(f7),
				lpVal(f8),
				lpVal(f9),
			)
		}
	}
}

// Parse post-FIN pending Handshake TX handle "QHSF:<hs-sl>" (used solely to seal Client Finished once).
// local
func parsePendingHsSl(s string) int64 {
	if ((alLen(s) > 5) && alEqual(alSub(s, 0, 5), "QHSF:")) {
		return alInt(alSub(s, 5, alLen(s)))
	} else {
		return 0
	}
}

// Parse previous-epoch 1-RTT RX secret handle "QPRV:<prev-sl>" (transient 3-PTO KU overlap window).
// local
func parsePrevRxSl(s string) int64 {
	if ((alLen(s) > 5) && alEqual(alSub(s, 0, 5), "QPRV:")) {
		return alInt(alSub(s, 5, alLen(s)))
	} else {
		return 0
	}
}

// Wipe every SecretSlot referenced by HsState.
// local
func wipeHsStateBang(h *HsState) bool {
	if (h == nil) {
		return nil
	} else {
		_1 := wipeSl(hsstateInitSl(h))
		_2 := wipeSl(hsstateHsSl(h))
		_3 := wipeSl(hsstateWrapSl(h))
		_4 := wipeSl(hsstateHsSecSl(h))
		return true
	}
}

// Initialize a pure sans-I/O QUIC crypto context from orig-dcid, client-scid, and a 32-byte seed.
// Moves seed and Initial secrets immediately into non-moving wipeable SecretSlots.
func qsoInitCtx(sessionId int64, gen int64, origDcid string, clientScid string, seed32 string) r.Result[QsoCtx, string] {
	if ((alLen(origDcid) < 1) || (alLen(origDcid) > 20)) {
		return r.err("ERR_ARG")
	} else if (alLen(clientScid) > 20) {
		return r.err("ERR_ARG")
	} else if (!(alLen(seed32) == 32)) {
		return r.err("ERR_ARG")
	} else {
		initSl := deriveInitialPairSlot(origDcid)
		wrapSl := secretSlotFromBytes(c.sha256(alCat("qso-wrap:", seed32)))
		hs := makeHsstate(0, initSl, 0, wrapSl, 0, clientScid, origDcid, "", "", "")
		return r.ok(
			makeQsoctx(
				sessionId,
				gen,
				qsoSuiteGcm128(),
				qsoAeadLimitGcm(),
				0,
				0,
				0,
				0,
				nil,
				nil,
				initSl,
				encodeHsState(hs),
			),
		)
	}
}

// Re-key Initial secrets after a verified RFC 9000 Retry packet (Stage 0/1 only; wipes previous Initial
// SecretSlot and resets handshake transcript/buffer for the post-Retry ClientHello).
func qsoRekeyInitialBang(cr QsoCtx, retryScid string) r.Result[QsoCtx, string] {
	hs := decodeHsState(qsoctxHsState(cr))
	if (alTruthy(qsoctxScrubbed(cr)) || (hs == nil)) {
		return r.err("ERR_STATE")
	} else if ((!(hsstateStage(hs) == 0)) && (!(hsstateStage(hs) == 1))) {
		return r.err("ERR_STATE")
	} else if ((alLen(retryScid) < 1) || (alLen(retryScid) > 20)) {
		return r.err("ERR_ARG")
	} else {
		_w := wipeSl(hsstateInitSl(hs))
		ninit := deriveInitialPairSlot(retryScid)
		hs2 := makeHsstate(
			0,
			ninit,
			hsstateHsSl(hs),
			hsstateWrapSl(hs),
			hsstateHsSecSl(hs),
			hsstateClientScid(hs),
			hsstateOrigDcid(hs),
			"",
			"",
			"",
		)
		return r.ok(
			makeQsoctx(
				qsoctxSessionId(cr),
				qsoctxGen(cr),
				qsoctxSuiteId(cr),
				qsoctxAeadLimit(cr),
				qsoctxRxKuEpoch(cr),
				qsoctxTxKuEpoch(cr),
				qsoctxCurRxPhase(cr),
				qsoctxCurTxPhase(cr),
				qsoctxPrevKeyLive(cr),
				nil,
				ninit,
				encodeHsState(hs2),
			),
		)
	}
}

// Discard Handshake keys upon RFC 9001 Section 4.9.2 handshake confirmation (HANDSHAKE_DONE):
// wipes the retained post-FIN Handshake SecretSlot and clears hs-state to "".
func qsoDiscardHsKeysBang(cr QsoCtx) QsoCtx {
	pendSl := parsePendingHsSl(qsoctxHsState(cr))
	if (pendSl <= 0) {
		return cr
	} else {
		_w := wipeSl(pendSl)
		return makeQsoctx(
			qsoctxSessionId(cr),
			qsoctxGen(cr),
			qsoctxSuiteId(cr),
			qsoctxAeadLimit(cr),
			qsoctxRxKuEpoch(cr),
			qsoctxTxKuEpoch(cr),
			qsoctxCurRxPhase(cr),
			qsoctxCurTxPhase(cr),
			qsoctxPrevKeyLive(cr),
			qsoctxScrubbed(cr),
			qsoctxOpaqueHandle(cr),
			"",
		)
	}
}

// Retire previous-epoch 1-RTT RX SecretSlot after RFC 9001 Section 6.5 3-PTO reordering window,
// restoring hs-state == "" and prev-key-live == nil for strict forward secrecy.
func qsoKuRetirePrevBang(cr QsoCtx) QsoCtx {
	prevSl := parsePrevRxSl(qsoctxHsState(cr))
	if ((prevSl <= 0) && (!alTruthy(qsoctxPrevKeyLive(cr)))) {
		return cr
	} else {
		_w := wipeSl(prevSl)
		return makeQsoctx(
			qsoctxSessionId(cr),
			qsoctxGen(cr),
			qsoctxSuiteId(cr),
			qsoctxAeadLimit(cr),
			qsoctxRxKuEpoch(cr),
			qsoctxTxKuEpoch(cr),
			qsoctxCurRxPhase(cr),
			qsoctxCurTxPhase(cr),
			nil,
			qsoctxScrubbed(cr),
			qsoctxOpaqueHandle(cr),
			"",
		)
	}
}

// Unconditionally wipe EVERY live SecretSlot (handshake + pending FIN + prev RX + 1-RTT) and clear hs-state to "".
func qsoScrubKeysBang(cr QsoCtx) QsoCtx {
	_1 := wipeHsStateBang(decodeHsState(qsoctxHsState(cr)))
	_2 := wipeSl(parsePendingHsSl(qsoctxHsState(cr)))
	_3 := wipeSl(parsePrevRxSl(qsoctxHsState(cr)))
	_4 := wipeSl(qsoctxOpaqueHandle(cr))
	return makeQsoctx(
		qsoctxSessionId(cr),
		qsoctxGen(cr),
		qsoctxSuiteId(cr),
		qsoctxAeadLimit(cr),
		qsoctxRxKuEpoch(cr),
		qsoctxTxKuEpoch(cr),
		qsoctxCurRxPhase(cr),
		qsoctxCurTxPhase(cr),
		nil,
		true,
		0,
		"",
	)
}

// True iff cr is unwiped and its opaque-handle SecretSlot is live.
func qsoSlotsLiveP(cr QsoCtx) bool {
	return ((!alTruthy(qsoctxScrubbed(cr))) &&
		(qsoctxOpaqueHandle(cr) > 0) &&
		alTruthy(secretSlotLiveP(qsoctxOpaqueHandle(cr))))
}

// Compute the 16-byte RFC 9001 Section 5.8 Retry Integrity Tag over orig-dcid and retry-pkt-without-tag.
func qsoComputeRetryTag(origDcid string, retryNoTag string) string {
	key := hx("be0c690b9f66575a1d766b54e368c84e")
	nonce := hx("461599d35d632bf2239825bb")
	pseudo := alCat(bytesByte(alLen(origDcid)), origDcid, retryNoTag)
	return bytesAes128GcmSeal(key, nonce, pseudo, "")
}

// Verify RFC 9001 Section 5.8 Retry Integrity Tag on raw-retry-pkt in constant time.
func qsoVerifyRetryTag(origDcid string, rawRetryPkt string) bool {
	n := alLen(rawRetryPkt)
	if ((alLen(origDcid) > 20) || (n < 17)) {
		return nil
	} else {
		want := qsoComputeRetryTag(origDcid, alSub(rawRetryPkt, 0, alWrap((n - 16))))
		got := alSub(rawRetryPkt, alWrap((n - 16)), n)
		return c.ctEq(want, got)
	}
}

// Seal an Initial packet (client TX = [0..32) of init-sl).
func qsoSealInitial(cr QsoCtx, pn int64, hdr string, pt string) r.Result[struct{ Head QsoCtx; Tail string }, string] {
	hs := decodeHsState(qsoctxHsState(cr))
	if (alTruthy(qsoctxScrubbed(cr)) || (hs == nil)) {
		return r.err("ERR_STATE")
	} else {
		ct := sealFromSecSlice(hsstateInitSl(hs), 0, pn, hdr, pt)
		if (ct == nil) {
			return r.err("ERR_PROTO")
		} else {
			return r.ok(alCons(cr, ct))
		}
	}
}

// Open an Initial packet (client RX = [32..64) of init-sl).
func qsoOpenInitial(cr QsoCtx, pn int64, hdr string, ct string) r.Result[struct{ Head QsoCtx; Tail string }, string] {
	hs := decodeHsState(qsoctxHsState(cr))
	if (alTruthy(qsoctxScrubbed(cr)) || (hs == nil)) {
		return r.err("ERR_STATE")
	} else {
		pt := openFromSecSlice(hsstateInitSl(hs), 32, pn, hdr, ct)
		if (pt == nil) {
			return r.err("ERR_PROTO")
		} else {
			return r.ok(alCons(cr, pt))
		}
	}
}

// Seal a Handshake packet (client TX = [0..32) of hs-sl); keeps QHSF:<hs-sl> alive for HP masking and
// Client Finished retransmission until explicit qso-discard-hs-keys! on HANDSHAKE_DONE or qso-scrub-keys!.
func qsoSealHs(cr QsoCtx, pn int64, hdr string, pt string) r.Result[struct{ Head QsoCtx; Tail string }, string] {
	hs := decodeHsState(qsoctxHsState(cr))
	pendSl := parsePendingHsSl(qsoctxHsState(cr))
	if alTruthy(qsoctxScrubbed(cr)) {
		return r.err("ERR_STATE")
	} else if ((!(hs == nil)) && (hsstateHsSl(hs) > 0)) {
		ct := sealFromSecSlice(hsstateHsSl(hs), 0, pn, hdr, pt)
		if (ct == nil) {
			return r.err("ERR_PROTO")
		} else {
			return r.ok(alCons(cr, ct))
		}
	} else if (pendSl > 0) {
		ct := sealFromSecSlice(pendSl, 0, pn, hdr, pt)
		if (ct == nil) {
			return r.err("ERR_PROTO")
		} else {
			return r.ok(alCons(cr, ct))
		}
	} else {
		return r.err("ERR_STATE")
	}
}

// Open a Handshake packet (client RX = [32..64) of hs-sl, including Handshake ACKs while QHSF:<hs-sl> is live).
func qsoOpenHs(cr QsoCtx, pn int64, hdr string, ct string) r.Result[struct{ Head QsoCtx; Tail string }, string] {
	hs := decodeHsState(qsoctxHsState(cr))
	pendSl := parsePendingHsSl(qsoctxHsState(cr))
	if alTruthy(qsoctxScrubbed(cr)) {
		return r.err("ERR_STATE")
	} else if ((!(hs == nil)) && (hsstateHsSl(hs) > 0)) {
		pt := openFromSecSlice(hsstateHsSl(hs), 32, pn, hdr, ct)
		if (pt == nil) {
			return r.err("ERR_PROTO")
		} else {
			return r.ok(alCons(cr, pt))
		}
	} else if (pendSl > 0) {
		pt := openFromSecSlice(pendSl, 32, pn, hdr, ct)
		if (pt == nil) {
			return r.err("ERR_PROTO")
		} else {
			return r.ok(alCons(cr, pt))
		}
	} else {
		return r.err("ERR_STATE")
	}
}

// True iff cr holds an active 96-byte post-handshake 1-RTT SecretSlot.
// local
func app1rttReadyP(cr QsoCtx) bool {
	return ((!alTruthy(qsoctxScrubbed(cr))) &&
		(qsoctxOpaqueHandle(cr) > 0) &&
		alTruthy(secretSlotLiveP(qsoctxOpaqueHandle(cr))) &&
		(secretSlotLen(qsoctxOpaqueHandle(cr)) == 96))
}

// Seal a 1-RTT packet using cur_tx_sec at [0..32) of the 96 B SecretSlot.
func qsoSeal1rtt(cr QsoCtx, pn int64, hdr string, pt string) r.Result[struct{ Head QsoCtx; Tail string }, string] {
	if (!alTruthy(app1rttReadyP(cr))) {
		return r.err("ERR_STATE")
	} else {
		ct := sealFromSecSlice(qsoctxOpaqueHandle(cr), 0, pn, hdr, pt)
		if (ct == nil) {
			return r.err("ERR_PROTO")
		} else {
			return r.ok(alCons(cr, ct))
		}
	}
}

// Open a current-phase 1-RTT packet using cur_rx_sec at [32..64) of the 96 B SecretSlot.
func qsoOpen1rttCur(cr QsoCtx, pn int64, hdr string, ct string) r.Result[struct{ Head QsoCtx; Tail string }, string] {
	if (!alTruthy(app1rttReadyP(cr))) {
		return r.err("ERR_STATE")
	} else {
		pt := openFromSecSlice(qsoctxOpaqueHandle(cr), 32, pn, hdr, ct)
		if (pt == nil) {
			return r.err("ERR_PROTO")
		} else {
			return r.ok(alCons(cr, pt))
		}
	}
}

// Open a reordered previous-phase 1-RTT packet using the retained prev_rx SecretSlot (only when prev-key-live).
func qsoOpen1rttPrev(cr QsoCtx, pn int64, hdr string, ct string) r.Result[struct{ Head QsoCtx; Tail string }, string] {
	prevSl := parsePrevRxSl(qsoctxHsState(cr))
	if ((!alTruthy(app1rttReadyP(cr))) || (!alTruthy(qsoctxPrevKeyLive(cr))) || (prevSl <= 0)) {
		return r.err("ERR_STATE")
	} else {
		pt := openFromSecSlice(prevSl, 0, pn, hdr, ct)
		if (pt == nil) {
			return r.err("ERR_PROTO")
		} else {
			return r.ok(alCons(cr, pt))
		}
	}
}

// Probe a candidate opposite-phase 1-RTT packet under ku(cur_rx_sec) WITHOUT mutating cr;
// mints a valid QsoCandToken ONLY on AEAD authentication success.
func qsoOpen1rttCand(cr QsoCtx, pn int64, hdr string, ct string) r.Result[struct{ Head string; Tail QsoCandToken }, string] {
	if ((!alTruthy(app1rttReadyP(cr))) || (pn < 0) || (alLen(ct) < 16)) {
		return r.err("ERR_STATE")
	} else {
		sl := qsoctxOpaqueHandle(cr)
		curRx := secretSlotSlice(sl, 32, 32)
		candRx := secretSlotHkdfExpand(1, curRx, hkdfLabelInfo(32, "quic ku", ""), 32)
		ks := secretSlotHkdfExpand(1, candRx, hkdfLabelInfo(16, "quic key", ""), 16)
		iv := secretSlotHkdfIv12(1, candRx, hkdfLabelInfo(12, "quic iv", ""))
		pt := secretSlotAeadOpen(1, ks, pnNonce(iv, pn), hdr, ct)
		_w1 := wipeSl(ks)
		_w2 := wipeSl(candRx)
		_w3 := wipeSl(curRx)
		if (pt == nil) {
			return r.err("ERR_PROTO")
		} else {
			rxEp := qsoctxRxKuEpoch(cr)
			return r.ok(
				alCons(pt, makeQsocandtoken(
					qsoctxSessionId(cr),
					qsoctxGen(cr),
					rxEp,
					alWrap((rxEp + 1)),
					(qsoctxCurRxPhase(cr) ^ 1),
					pn,
					true,
				)),
			)
		}
	}
}

// Atomically commit a verified candidate RX Key Update and respond with TX rotation when rx_epoch' > tx_epoch
// (RFC 9001 Section 6.2), rejecting pre-confirmation KU and wiping superseded SecretSlots deterministically.
func qsoKuCommitRxAndRespondTxBang(cr QsoCtx, tok QsoCandToken) r.Result[QsoCtx, string] {
	if ((!alTruthy(app1rttReadyP(cr))) || (parsePendingHsSl(qsoctxHsState(cr)) > 0)) {
		return r.err("ERR_STATE")
	} else if ((!alTruthy(qsocandtokenValid(tok))) ||
		(!(qsocandtokenSessionId(tok) == qsoctxSessionId(cr))) ||
		(!(qsocandtokenGen(tok) == qsoctxGen(cr))) ||
		(!(qsocandtokenPrevRxEpoch(tok) == qsoctxRxKuEpoch(cr))) ||
		(!(qsocandtokenNextRxEpoch(tok) == alWrap((qsoctxRxKuEpoch(cr) + 1)))) ||
		(!(qsocandtokenNextPhase(tok) == (qsoctxCurRxPhase(cr) ^ 1)))) {
		return r.err("ERR_PROTO")
	} else {
		oldSl := qsoctxOpaqueHandle(cr)
		oldPrev := parsePrevRxSl(qsoctxHsState(cr))
		nrxEp := qsocandtokenNextRxEpoch(tok)
		rotTx := (nrxEp > qsoctxTxKuEpoch(cr))
		oldTx := secretSlotSlice(oldSl, 0, 32)
		oldRx := secretSlotSlice(oldSl, 32, 32)
		txHp := secretSlotSlice(oldSl, 64, 16)
		rxHp := secretSlotSlice(oldSl, 80, 16)
		newRx := secretSlotHkdfExpand(1, oldRx, hkdfLabelInfo(32, "quic ku", ""), 32)
		newTx := func() any { if alTruthy(rotTx) { return secretSlotHkdfExpand(1, oldTx, hkdfLabelInfo(32, "quic ku", ""), 32) }; return oldTx }()
		newSl := pack1rtt96(newTx, newRx, txHp, rxHp)
		_w0 := wipeSl(oldPrev)
		_w1 := func() any { if alTruthy(rotTx) { return wipeSl(newTx) }; return nil }()
		_w2 := wipeSl(newRx)
		_w3 := wipeSl(oldTx)
		_w5 := wipeSl(txHp)
		_w6 := wipeSl(rxHp)
		_w7 := wipeSl(oldSl)
		return r.ok(
			makeQsoctx(
				qsoctxSessionId(cr),
				qsoctxGen(cr),
				qsoctxSuiteId(cr),
				qsoctxAeadLimit(cr),
				nrxEp,
				func() any { if alTruthy(rotTx) { return alWrap((qsoctxTxKuEpoch(cr) + 1)) }; return qsoctxTxKuEpoch(cr) }(),
				qsocandtokenNextPhase(tok),
				func() any { if alTruthy(rotTx) { return (qsoctxCurTxPhase(cr) ^ 1) }; return qsoctxCurTxPhase(cr) }(),
				true,
				nil,
				newSl,
				alCat("QPRV:", alStr(oldRx)),
			),
		)
	}
}

// Trusted QuicCryptoPort adapter bridge for os_net_quic_v1 Q8-verified peer Key Update: validates all
// epoch/phase/session/gen/trigger-pn invariants BEFORE mutating or discarding any retained QHSF Handshake
// SecretSlot (zero stale-slot side effects on error; callers must still authenticate via qso-open-1rtt-cand).
func qsoKuCommitPortEpochBang(cr QsoCtx, sid int64, gen int64, prevEp int64, nextEp int64, nextPhase int64, trigPn int64, valid bool) r.Result[QsoCtx, string] {
	if (!alTruthy(app1rttReadyP(cr))) {
		return r.err("ERR_STATE")
	} else if ((!alTruthy(valid)) ||
		(trigPn < 0) ||
		(!(sid == qsoctxSessionId(cr))) ||
		(!(gen == qsoctxGen(cr))) ||
		(!(prevEp == qsoctxRxKuEpoch(cr))) ||
		(!(nextEp == alWrap((qsoctxRxKuEpoch(cr) + 1)))) ||
		(!(nextPhase == (qsoctxCurRxPhase(cr) ^ 1)))) {
		return r.err("ERR_PROTO")
	} else {
		cClean := qsoDiscardHsKeysBang(cr)
		return qsoKuCommitRxAndRespondTxBang(
			cClean,
			makeQsocandtoken(sid, gen, prevEp, nextEp, nextPhase, trigPn, true),
		)
	}
}

// Trusted QuicCryptoPort adapter bridge for os_net_quic_v1 Q8-confirmed local TX Key Update:
// validates 1-RTT readiness and tx_ku_epoch == rx_ku_epoch BEFORE discarding any retained QHSF slot.
func qsoKuAdvanceTxPortBang(cr QsoCtx) r.Result[QsoCtx, string] {
	if ((!alTruthy(app1rttReadyP(cr))) || (!(qsoctxTxKuEpoch(cr) == qsoctxRxKuEpoch(cr)))) {
		return r.err("ERR_STATE")
	} else {
		return qsoKuAdvanceTxBang(qsoDiscardHsKeysBang(cr))
	}
}

// Locally initiate a 1-RTT TX Key Update (RFC 9001 Section 6.2): requires handshake confirmed
// (hs keys discarded) and tx_ku_epoch == rx_ku_epoch (no unconfirmed local update in flight).
func qsoKuAdvanceTxBang(cr QsoCtx) r.Result[QsoCtx, string] {
	if ((!alTruthy(app1rttReadyP(cr))) ||
		(parsePendingHsSl(qsoctxHsState(cr)) > 0) ||
		(!(qsoctxTxKuEpoch(cr) == qsoctxRxKuEpoch(cr)))) {
		return r.err("ERR_STATE")
	} else {
		oldSl := qsoctxOpaqueHandle(cr)
		oldTx := secretSlotSlice(oldSl, 0, 32)
		curRx := secretSlotSlice(oldSl, 32, 32)
		txHp := secretSlotSlice(oldSl, 64, 16)
		rxHp := secretSlotSlice(oldSl, 80, 16)
		newTx := secretSlotHkdfExpand(1, oldTx, hkdfLabelInfo(32, "quic ku", ""), 32)
		newSl := pack1rtt96(newTx, curRx, txHp, rxHp)
		_w1 := wipeSl(newTx)
		_w2 := wipeSl(oldTx)
		_w3 := wipeSl(curRx)
		_w5 := wipeSl(txHp)
		_w6 := wipeSl(rxHp)
		_w7 := wipeSl(oldSl)
		return r.ok(
			makeQsoctx(
				qsoctxSessionId(cr),
				qsoctxGen(cr),
				qsoctxSuiteId(cr),
				qsoctxAeadLimit(cr),
				qsoctxRxKuEpoch(cr),
				alWrap((qsoctxTxKuEpoch(cr) + 1)),
				qsoctxCurRxPhase(cr),
				(qsoctxCurTxPhase(cr) ^ 1),
				qsoctxPrevKeyLive(cr),
				nil,
				newSl,
				qsoctxHsState(cr),
			),
		)
	}
}

// Compute 5-byte RFC 9001 Section 5.4.3 AES-128-ECB header protection mask for space (0/1/2 RX or 10/11/12 TX).
func qsoHpMask(cr QsoCtx, space int64, sample16 string) r.Result[string, string] {
	if (alTruthy(qsoctxScrubbed(cr)) || (!(alLen(sample16) == 16))) {
		return r.err("ERR_STATE")
	} else if ((space == 2) || (space == 12)) {
		m := hpFrom1rttSlice(
			qsoctxOpaqueHandle(cr),
			func() any { if (space == 12) { return 64 }; return 80 }(),
			sample16,
		)
		if (m == nil) {
			return r.err("ERR_STATE")
		} else {
			return r.ok(m)
		}
	} else {
		hs := decodeHsState(qsoctxHsState(cr))
		pendSl := parsePendingHsSl(qsoctxHsState(cr))
		if ((!(hs == nil)) && ((space == 0) || (space == 10))) {
			m := hpFromSecSlice(
				hsstateInitSl(hs),
				func() any { if (space == 10) { return 0 }; return 32 }(),
				sample16,
			)
			if (m == nil) {
				return r.err("ERR_STATE")
			} else {
				return r.ok(m)
			}
		} else if ((!(hs == nil)) && ((space == 1) || (space == 11))) {
			m := hpFromSecSlice(
				hsstateHsSl(hs),
				func() any { if (space == 11) { return 0 }; return 32 }(),
				sample16,
			)
			if (m == nil) {
				return r.err("ERR_STATE")
			} else {
				return r.ok(m)
			}
		} else if ((pendSl > 0) && ((space == 1) || (space == 11))) {
			m := hpFromSecSlice(pendSl, func() any { if (space == 11) { return 0 }; return 32 }(), sample16)
			if (m == nil) {
				return r.err("ERR_STATE")
			} else {
				return r.ok(m)
			}
		} else {
			return r.err("ERR_STATE")
		}
	}
}

// Empty default QsoFacts before handshake verification.
// local
func emptyFacts() QsoFacts {
	return makeQsofacts(0, 0, 0, 0, 0, "", 0, 0)
}

// Encode one QUIC transport parameter (id, bytes).
// local
func tpBytes(id int64, b string) string {
	return alCat(encVlq(id), encVlq(alLen(b)), b)
}

// Encode one QUIC integer transport parameter.
// local
func tpInt(id int64, v int64) string {
	return tpBytes(id, encVlq(v))
}

// Build client QUIC transport parameters carrying initial_source_connection_id and conservative limits.
// local
func buildClientTp(scid string) string {
	return alCat(tpInt(1, 30000), tpInt(3, 1452), tpInt(4, 1048576), tpInt(5, 262144), tpInt(6, 262144), tpInt(7, 262144), tpInt(8, 100), tpInt(9, 100), tpInt(14, 4), tpBytes(15, scid))
}

// Decode QUIC transport parameters into (map id -> raw bytes), rejecting duplicates and truncation.
// Parameter IDs span the full RFC 9000 62-bit VLQ range: IDs < 2^60 are stored by numeric i64 key in acc,
// while unknown IDs in [2^60, 2^62-1] have unique 8-byte wire encodings tracked in seen-hi for exact
// duplicate detection and skipped after checking their value length against remaining bytes (end - p).
// local
func decodeTp(s string, off int64, end int64, acc map[int64]string, seenHi map[string]bool) *map[int64]string {
	if (off >= end) {
		return acc
	} else {
		b0 := alAt(s, off)
		k := alShr(b0, 6)
		if ((k == 3) &&
			(alWrap((off + 8)) <= end) &&
			((alWrap(alShl((b0 & 63), 24)) | (alWrap(alShl(alAt(s, alWrap((off + 1))), 16)) | bytesU16beAt(s, alWrap((off + 2))))) > 268435455)) {
			rawId := alSub(s, off, alWrap((off + 8)))
			lenR := decVlq(s, alWrap((off + 8)), end)
			if ((lenR == nil) || alHas(seenHi, rawId)) {
				return nil
			} else {
				p := alTail(lenR)
				n := alHead(lenR)
				if ((n < 0) || (n > alWrap((end - p)))) {
					return nil
				} else {
					return decodeTp(s, alWrap((p + n)), end, acc, alPut(seenHi, rawId, true))
				}
			}
		} else {
			idR := decVlq(s, off, end)
			if (idR == nil) {
				return nil
			} else {
				lenR := decVlq(s, alTail(idR), end)
				if (lenR == nil) {
					return nil
				} else {
					p := alTail(lenR)
					n := alHead(lenR)
					if ((n < 0) || (n > alWrap((end - p))) || alHas(acc, alHead(idR))) {
						return nil
					} else {
						return decodeTp(s, alWrap((p + n)), end, alPut(acc, alHead(idR), alSub(s, p, alWrap((p + n)))), seenHi)
					}
				}
			}
		}
	}
}

// Decode a raw QUIC transport_parameters extension body into (map id -> raw bytes) for IDs < 2^60, or nil on truncation or duplicates.
// Unknown IDs >= 2^60 (up to 2^62 - 1) are duplicate-checked and length-checked, then skipped rather than inserted into the map.
func qsoDecodeTransportParams(s string) *map[int64]string {
	return decodeTp(s, 0, alLen(s), map[any]any{}, map[any]any{})
}

// Decode integer transport parameter or default/error (-1).
// local
func tpGetInt(m map[int64]string, id int64, dflt int64) int64 {
	if (!(alHas(m, id))) {
		return dflt
	} else {
		raw := m[id]
		r0 := decVlq(raw, 0, alLen(raw))
		if ((!(r0 == nil)) && (alTail(r0) == alLen(raw))) {
			return alHead(r0)
		} else {
			return -1
		}
	}
}

// Build TLS 1.3 QUIC ClientHello (ALPN "h3", TLS_AES_128_GCM_SHA256, X25519MLKEM768 + X25519, ext 0x0039).
// local
func buildQuicCh(sni string, scid string, seed32 string, kexPolicy int64) r.Result[string, string] {
	rnd := tc.hkdfExpandLabelH(32, seed32, "qso ch random", "", 32)
	xpk := func() any {
		if (kexPolicy == 1) {
			return ""
		} else {
			xsk := tc.hkdfExpandLabelH(32, seed32, "qso x25519", "", 32)
			_ = c.x25519Base(xsk)
			if false {
				return p
			}
			if false {
				return ""
			}
			return nil
		}
	}()
	hybPk := func() any {
		if (kexPolicy == 2) {
			return ""
		} else {
			mlSeed := tc.hkdfExpandLabelH(32, seed32, "qso mlkem seed", "", 64)
			hybXsk := tc.hkdfExpandLabelH(32, seed32, "qso hyb x25519", "", 32)
			_ = kem.x25519Mlkem768ClientShare(mlSeed, hybXsk)
			if false {
				return p
			}
			if false {
				return ""
			}
			return nil
		}
	}()
	if ((!(kexPolicy == 1)) && (!(alLen(xpk) == 32))) {
		return r.err("ERR_PROTO")
	} else if ((kexPolicy == 1) && (!(alLen(hybPk) == 1216))) {
		return r.err("ERR_PROTO")
	} else {
		sniExt := func() any { if (alLen(sni) == 0) { return "" }; return tlsExt(0, vec16(alCat(bytesByte(0), vec16(sni)))) }()
		alpnExt := tlsExt(16, vec16(alCat(bytesByte(2), "h3")))
		svExt := tlsExt(43, alCat(bytesByte(2), u16be(772)))
		saExt := tlsExt(
			13,
			vec16(alCat(u16be(2055), u16be(1027), u16be(1283), u16be(2052), u16be(2308), u16be(2309), u16be(2310))),
		)
		useHyb := (alLen(hybPk) == 1216)
		onlyHyb := alAnd(useHyb, func() any { return (kexPolicy == 1) })
		groups := func() any {
			if alTruthy(onlyHyb) {
				return u16be(4588)
			} else if alTruthy(useHyb) {
				return alCat(u16be(4588), u16be(29))
			} else {
				return u16be(29)
			}
		}()
		shares := func() any {
			if alTruthy(onlyHyb) {
				return alCat(u16be(4588), vec16(hybPk))
			} else if alTruthy(useHyb) {
				return alCat(u16be(4588), vec16(hybPk), u16be(29), vec16(xpk))
			} else {
				return alCat(u16be(29), vec16(xpk))
			}
		}()
		sgExt := tlsExt(10, vec16(groups))
		ksExt := tlsExt(51, vec16(shares))
		tpExt := tlsExt(57, buildClientTp(scid))
		exts := alCat(sniExt, alpnExt, svExt, saExt, sgExt, ksExt, tpExt)
		body := alCat(u16be(771), rnd, bytesByte(0), vec16(u16be(4865)), alCat(bytesByte(1), bytesByte(0)), vec16(exts))
		return r.ok(hsWrap(1, body))
	}
}

// Parse ServerHello extensions rejecting duplicates and malformed lengths on known extensions (43, 51).
// local
func parseShExts(s string, p int64, end int64, seen map[int64]bool, ver int64, grp int64, sh string) *struct{ Head int64; Tail struct{ Head int64; Tail string } } {
	if (p == end) {
		return alCons(ver, alCons(grp, sh))
	} else if (alWrap((p + 4)) > end) {
		return nil
	} else {
		et := rd16(s, p)
		el := rd16(s, alWrap((p + 2)))
		vp := alWrap((p + 4))
		nxt := alWrap((vp + el))
		if ((nxt > end) || alHas(seen, et)) {
			return nil
		} else if (et == 43) {
			if (!(el == 2)) {
				return nil
			} else {
				return parseShExts(s, nxt, end, alPut(seen, et, true), rd16(s, vp), grp, sh)
			}
		} else if (et == 51) {
			if (el < 4) {
				return nil
			} else {
				g := rd16(s, vp)
				kl := rd16(s, alWrap((vp + 2)))
				if (!(alWrap((4 + kl)) == el)) {
					return nil
				} else {
					return parseShExts(s, nxt, end, alPut(seen, et, true), ver, g, alSub(s, alWrap((vp + 4)), nxt))
				}
			}
		} else {
			return parseShExts(s, nxt, end, alPut(seen, et, true), ver, grp, sh)
		}
	}
}

// Parse ServerHello body, verifying legacy_version 0x0303, 0-byte echoed session ID, TLS 1.3 (0x0304),
// suite 0x1301, and rejecting HRR magic + RFC 8446 Section 4.1.3 downgrade sentinels.
// local
func parseSh(body string) *struct{ Head int64; Tail string } {
	n := alLen(body)
	if (n < 40) {
		return nil
	} else {
		lver := rd16(body, 0)
		rnd := alSub(body, 2, 34)
		tail8 := alSub(body, 26, 34)
		sidLen := alAt(body, 34)
		p1 := alWrap((35 + sidLen))
		if ((!(lver == 771)) ||
			(!(sidLen == 0)) ||
			alEqual(rnd, hx("cf21ad74e59a6111be1d8c021e65b891c2a211167abb8c5e079e09e2c8a8339c")) ||
			alEqual(tail8, hx("444f574e47524401")) ||
			alEqual(tail8, hx("444f574e47524400")) ||
			(alWrap((p1 + 5)) > n)) {
			return nil
		} else {
			cs := rd16(body, p1)
			comp := alAt(body, alWrap((p1 + 2)))
			el := rd16(body, alWrap((p1 + 3)))
			if ((!(cs == 4865)) || (!(comp == 0)) || (!(alWrap((alWrap((p1 + 5)) + el)) == n))) {
				return nil
			} else {
				ex := parseShExts(body, alWrap((p1 + 5)), n, map[any]any{}, 0, 0, "")
				if ((ex == nil) || (!(alHead(ex) == 772))) {
					return nil
				} else {
					return alTail(ex)
				}
			}
		}
	}
}

// Parse EncryptedExtensions rejecting duplicates and malformed ALPN lengths; returns (alpn . tp-bytes) or nil.
// local
func parseEeLoop(s string, p int64, end int64, seen map[int64]bool, alpn string, tp string) *struct{ Head string; Tail string } {
	if (p == end) {
		return alCons(alpn, tp)
	} else if (alWrap((p + 4)) > end) {
		return nil
	} else {
		et := rd16(s, p)
		el := rd16(s, alWrap((p + 2)))
		vp := alWrap((p + 4))
		nxt := alWrap((vp + el))
		if ((nxt > end) || alHas(seen, et)) {
			return nil
		} else if (et == 16) {
			if (el < 4) {
				return nil
			} else {
				ll := rd16(s, vp)
				pl := alAt(s, alWrap((vp + 2)))
				if ((!(alWrap((2 + ll)) == el)) || (!(alWrap((1 + pl)) == ll)) || (pl == 0)) {
					return nil
				} else {
					return parseEeLoop(s, nxt, end, alPut(seen, et, true), alSub(s, alWrap((vp + 3)), nxt), tp)
				}
			}
		} else if (et == 57) {
			return parseEeLoop(s, nxt, end, alPut(seen, et, true), alpn, alSub(s, vp, nxt))
		} else {
			return parseEeLoop(s, nxt, end, alPut(seen, et, true), alpn, tp)
		}
	}
}

// Extract leaf DER certificate from a TLS 1.3 Certificate message body, requiring empty request context
// (RFC 8446 Section 4.4.2) and valid CertificateEntry extensions bounds, or "".
// local
func parseCertLeaf(body string) string {
	n := alLen(body)
	if ((n < 4) || (!(alAt(body, 0) == 0))) {
		return ""
	} else {
		clen := rd24(body, 1)
		if ((!(alWrap((4 + clen)) == n)) || (clen < 5)) {
			return ""
		} else {
			dlen := rd24(body, 4)
			if ((dlen <= 0) || (alWrap((9 + dlen)) > n)) {
				return ""
			} else {
				elen := rd16(body, alWrap((7 + dlen)))
				if (alWrap((alWrap((9 + dlen)) + elen)) > n) {
					return ""
				} else {
					return alSub(body, 7, alWrap((7 + dlen)))
				}
			}
		}
	}
}

// True iff pins contains a 32-byte match for either SHA-256(spki-der) or raw 32-byte Ed25519 leaf pubkey.
// local
func pinMatchesP(pins []string, spkiPin string, rawEd string) bool {
	if (pins == nil) {
		return nil
	} else if ((alLen(alHead(pins)) == 32) &&
		(alTruthy(c.ctEq(alHead(pins), spkiPin)) ||
			((alLen(rawEd) == 32) && alTruthy(c.ctEq(alHead(pins), rawEd))))) {
		return true
	} else {
		return pinMatchesP(alTail(pins), spkiPin, rawEd)
	}
}

// Verify TLS 1.3 CertificateVerify signature over transcript hash th using parsed leaf cert public key.
// local
func verifyLeafCv(cert xext.X509cert, scheme int64, sig string, th string) bool {
	msg := alCat(zbytes(0), "                                                                ", "TLS 1.3, server CertificateVerify", bytesByte(0), th)
	pub := xext.x509certSpki(cert)
	salg := func() any {
		if (scheme == 2055) {
			return xext.makeSigalg("1.3.101.112", alSym("ed25519"), nil)
		} else if (scheme == 1027) {
			return xext.makeSigalg("1.2.840.10045.4.3.2", alSym("ecdsa-sha256"), nil)
		} else if (scheme == 1283) {
			return xext.makeSigalg("1.2.840.10045.4.3.3", alSym("ecdsa-sha384"), nil)
		} else if (scheme == 2052) {
			return xext.makeSigalg(
				"1.2.840.113549.1.1.10",
				alSym("rsa-pss"),
				xext.makePssparams(alSym("sha256"), alSym("sha256"), 32),
			)
		} else if (scheme == 2308) {
			return xext.makeSigalg("2.16.840.1.101.3.4.3.17", alSym("mldsa44"), nil)
		} else if (scheme == 2309) {
			return xext.makeSigalg("2.16.840.1.101.3.4.3.18", alSym("mldsa65"), nil)
		} else if (scheme == 2310) {
			return xext.makeSigalg("2.16.840.1.101.3.4.3.19", alSym("mldsa87"), nil)
		} else {
			return nil
		}
	}()
	if (salg == nil) {
		return nil
	} else {
		_ = xver.x509VerifySignature(msg, salg, sig, pub, 2048, nil)
		if false {
			return ok
		}
		if false {
			return nil
		}
		panic("non-exhaustive")
	}
}

// Walk TLS 1.3 Handshake flight messages (EE, Certificate, CertificateVerify, Finished) from buf.
// local
func parseHsFlight(buf string, p int64, n int64, acc []struct{ Head int64; Tail struct{ Head string; Tail string } }) r.Result[struct{ Head []struct{ Head int64; Tail struct{ Head string; Tail string } }; Tail string }, string] {
	if (alWrap((n - p)) < 4) {
		return r.ok(alCons(reverse(acc), alSub(buf, p, n)))
	} else {
		mt := alAt(buf, p)
		ml := rd24(buf, alWrap((p + 1)))
		if (ml > maxHsBuf()) {
			return r.err("ERR_PROTO")
		} else if (alWrap((alWrap((p + 4)) + ml)) > n) {
			return r.ok(alCons(reverse(acc), alSub(buf, p, n)))
		} else {
			end := alWrap((alWrap((p + 4)) + ml))
			return parseHsFlight(
				buf,
				end,
				n,
				alCons(alCons(mt, alCons(alSub(buf, alWrap((p + 4)), end), alSub(buf, p, end))), acc),
			)
		}
	}
}

// Complete Handshake flight verification (EE + Cert + CV + Fin), derive 1-RTT 128 B SecretSlot,
// wipe handshake SecretSlots, clear hs-state == "", and return Client Finished in tx-crypto-hs.
// local
func finishHsFlight(cr QsoCtx, hs HsState, msgs []struct{ Head int64; Tail struct{ Head string; Tail string } }, pol QsoPolicy) r.Result[struct{ Head QsoCtx; Tail QsoTlsStep }, string] {
	if (!(alLen(msgs) == 4)) {
		return r.err("ERR_PROTO")
	} else {
		mEe := nth(0, msgs)
		mCt := nth(1, msgs)
		mCv := nth(2, msgs)
		mFn := nth(3, msgs)
		if (!((alHead(mEe) == 8) && (alHead(mCt) == 11) && (alHead(mCv) == 15) && (alHead(mFn) == 20))) {
			return r.err("ERR_PROTO")
		} else {
			eeB := alHead(alTail(mEe))
			eeR := func() any { if ((alLen(eeB) >= 2) && (alWrap((2 + rd16(eeB, 0))) == alLen(eeB))) { return parseEeLoop(eeB, 2, alLen(eeB), map[any]any{}, "", "") }; return nil }()
			tpm := func() any { if (eeR == nil) { return nil }; return qsoDecodeTransportParams(alTail(eeR)) }()
			if ((eeR == nil) || (tpm == nil) || (alLen(alTail(eeR)) == 0)) {
				return r.err("ERR_PROTO")
			} else {
				alpn := alHead(eeR)
				tpOdcid := alMapGetOr(tpm, 0, "")
				tpIscid := alMapGetOr(tpm, 15, "")
				tpMd := tpGetInt(tpm, 4, 0)
				tpSdBl := tpGetInt(tpm, 5, 0)
				tpSdBr := tpGetInt(tpm, 6, 0)
				tpSdU := tpGetInt(tpm, 7, 0)
				tpMb := tpGetInt(tpm, 8, 0)
				tpMu := tpGetInt(tpm, 9, 0)
				tpAde := tpGetInt(tpm, 10, 3)
				tpMad := tpGetInt(tpm, 11, 25)
				tpAcl := tpGetInt(tpm, 14, 2)
				tpMigBad := (alHas(tpm, 12) && (!(alLen(alGet(tpm, 12)) == 0)))
				rtok := alMapGetOr(tpm, 2, "")
				tpOk := alAnd(
					alEqual(alpn, "h3"),
					func() any {
						return alAnd(
							alHas(tpm, 0),
							func() any {
								return alAnd(
									c.ctEq(tpOdcid, hsstateOrigDcid(hs)),
									func() any {
										return (alHas(tpm, 15) &&
											(alLen(tpIscid) > 0) &&
											(alLen(tpIscid) <= 20) &&
											((!(alHas(tpm, 2))) || (alLen(rtok) == 16)) &&
											(!alTruthy(tpMigBad)) &&
											(tpMd >= 0) &&
											(tpSdBl >= 0) &&
											(tpSdBr >= 0) &&
											(tpSdU >= 0) &&
											(tpMb >= 0) &&
											(tpMu >= 0) &&
											(tpAde >= 0) &&
											(tpAde <= 20) &&
											(tpMad >= 0) &&
											(tpMad < 16384) &&
											(tpAcl >= 2))
									},
								)
							},
						)
					},
				)
				leafDer := parseCertLeaf(alHead(alTail(mCt)))
				certR := func() any { if (alTruthy(tpOk) && (alLen(leafDer) > 0)) { return x509.x509ParseDer(leafDer) }; return r.err("bad") }()
				cvB := alHead(alTail(mCv))
				trEe := alCat(hsstateTranscript(hs), alTail(alTail(mEe)))
				trCt := alCat(trEe, alTail(alTail(mCt)))
				trCv := alCat(trCt, alTail(alTail(mCv)))
				trSf := alCat(trCv, alTail(alTail(mFn)))
				_ = certR
				if false {
					return r.err("ERR_PROTO")
				}
				if false {
					if ((alLen(cvB) < 4) || (!(alWrap((4 + rd16(cvB, 2))) == alLen(cvB)))) {
						return r.err("ERR_PROTO")
					} else {
						cvOk := verifyLeafCv(cert, rd16(cvB, 0), alSub(cvB, 4, alLen(cvB)), c.sha256(trCt))
						hasSni := (alLen(qsopolicySni(pol)) > 0)
						sanOk := alAnd(
							hasSni,
							func() any {
								return func() any {
									_ = xext.x509VerifyHost(cert, qsopolicySni(pol), true)
									if false {
										return ok
									}
									if false {
										return nil
									}
									return nil
								}()
							},
						)
						spkiPin := c.sha256(xext.x509certSpkiDer(cert))
						rawEd := func() any {
							_ = xext.x509certSpki(cert)
							if false {
								return pk
							}
							return ""
						}()
						pinOk := pinMatchesP(qsopolicyPins(pol), spkiPin, rawEd)
						sfinRaw := alHead(alTail(mFn))
						finOk := func() any {
							if (!(alLen(sfinRaw) == 32)) {
								return nil
							} else {
								sHsSl := secretSlotSlice(hsstateHsSl(hs), 32, 32)
								fkSSl := secretSlotHkdfExpand(1, sHsSl, hkdfLabelInfo(32, "finished", ""), 32)
								expSfinSl := secretSlotHmacInto(1, fkSSl, c.sha256(trCv))
								gotSfinSl := secretSlotFromBytes(sfinRaw)
								eqOk := secretSlotCtEq(expSfinSl, gotSfinSl)
								_wf1 := wipeSl(sHsSl)
								_wf2 := wipeSl(fkSSl)
								_wf3 := wipeSl(expSfinSl)
								_wf4 := wipeSl(gotSfinSl)
								return eqOk
							}
						}()
						if ((!alTruthy(cvOk)) || (!alTruthy(finOk))) {
							return r.err("ERR_PROTO")
						} else if ((!alTruthy(sanOk)) || (!alTruthy(pinOk))) {
							return r.err("ERR_RIGHTS")
						} else {
							hsSecSl := hsstateHsSecSl(hs)
							dSl := secretSlotHkdfExpand(1, hsSecSl, hkdfLabelInfo(32, "derived", c.sha256("")), 32)
							masterSl := secretSlotHmacInto(1, dSl, zbytes(32))
							thSf := c.sha256(trSf)
							cApSl := secretSlotHkdfExpand(1, masterSl, hkdfLabelInfo(32, "c ap traffic", thSf), 32)
							sApSl := secretSlotHkdfExpand(1, masterSl, hkdfLabelInfo(32, "s ap traffic", thSf), 32)
							txHpSl := secretSlotHkdfExpand(1, cApSl, hkdfLabelInfo(16, "quic hp", ""), 16)
							rxHpSl := secretSlotHkdfExpand(1, sApSl, hkdfLabelInfo(16, "quic hp", ""), 16)
							slot96 := pack1rtt96(cApSl, sApSl, txHpSl, rxHpSl)
							fkC := secretSlotAeadOpen(2, hsstateWrapSl(hs), zbytes(12), "qso-fkc", hsstateWrappedFkc(hs))
							cfinVd := func() any { if ((!(fkC == nil)) && (alLen(fkC) == 32)) { return c.hmacSha256(fkC, thSf) }; return "" }()
							_wm1 := wipeSl(dSl)
							_wm2 := wipeSl(masterSl)
							_wm3 := wipeSl(cApSl)
							_wm4 := wipeSl(sApSl)
							_wm6 := wipeSl(txHpSl)
							_wm7 := wipeSl(rxHpSl)
							_wi := wipeSl(hsstateInitSl(hs))
							_ww := wipeSl(hsstateWrapSl(hs))
							_ws := wipeSl(hsstateHsSecSl(hs))
							hybBit := func() any { if (hsstateStage(hs) == 2) { return 1 }; return 0 }()
							if (!(alLen(cfinVd) == 32)) {
								wipeSl(hsstateHsSl(hs))
								wipeSl(slot96)
								return r.err("ERR_STATE")
							} else {
								cfinMsg := hsWrap(20, cfinVd)
								cr2 := makeQsoctx(
									qsoctxSessionId(cr),
									qsoctxGen(cr),
									qsoSuiteGcm128(),
									qsoctxAeadLimit(cr),
									0,
									0,
									0,
									0,
									nil,
									nil,
									slot96,
									alCat("QHSF:", alStr(hsstateHsSl(hs))),
								)
								facts := makeQsofacts(
									772,
									0,
									func() any { if alTruthy(sanOk) { return 1 }; return 0 }(),
									func() any { if alTruthy(pinOk) { return 1 }; return 0 }(),
									hybBit,
									alpn,
									0,
									1,
								)
								step := makeQsotlsstep(
									"",
									cfinMsg,
									true,
									true,
									true,
									alpn,
									tpIscid,
									tpOdcid,
									alMapGetOr(tpm, 16, ""),
									tpMd,
									tpSdBr,
									tpMb,
									tpMu,
									rtok,
									facts,
								)
								return r.ok(alCons(cr2, step))
							}
						}
					}
				}
				panic("non-exhaustive")
			}
		}
	}
}

// Execute one pure TLS-over-QUIC 1.3 handshake step (Initial CH/SH with fragmented SH buffering, or
// Handshake EE+Cert+CV+Fin). Requires a 32-byte eph-seed32 during Stages 0 and 1.
func qsoTlsStep(cr QsoCtx, space int64, inCrypto string, pol QsoPolicy, ephSeed32 string) r.Result[struct{ Head QsoCtx; Tail QsoTlsStep }, string] {
	hs := decodeHsState(qsoctxHsState(cr))
	if (alTruthy(qsoctxScrubbed(cr)) || (hs == nil)) {
		return r.err("ERR_STATE")
	} else if ((hsstateStage(hs) == 0) && (space == qsoSpaceInitial()) && (alLen(inCrypto) == 0)) {
		if (!(alLen(ephSeed32) == 32)) {
			return r.err("ERR_ARG")
		} else {
			_ = buildQuicCh(qsopolicySni(pol), hsstateClientScid(hs), ephSeed32, qsopolicyKexPolicy(pol))
			if false {
				return r.err(e)
			}
			if false {
				hs2 := makeHsstate(
					1,
					hsstateInitSl(hs),
					0,
					hsstateWrapSl(hs),
					0,
					hsstateClientScid(hs),
					hsstateOrigDcid(hs),
					ch,
					"",
					"",
				)
				cr2 := makeQsoctx(
					qsoctxSessionId(cr),
					qsoctxGen(cr),
					qsoctxSuiteId(cr),
					qsoctxAeadLimit(cr),
					0,
					0,
					0,
					0,
					nil,
					nil,
					hsstateInitSl(hs),
					encodeHsState(hs2),
				)
				st0 := makeQsotlsstep(ch, "", nil, nil, nil, "", "", "", "", 0, 0, 0, 0, "", emptyFacts())
				return r.ok(alCons(cr2, st0))
			}
			panic("non-exhaustive")
		}
	} else if ((hsstateStage(hs) == 1) && (space == qsoSpaceInitial())) {
		shbuf := alCat(hsstateHsBuf(hs), inCrypto)
		if (!(alLen(ephSeed32) == 32)) {
			return r.err("ERR_ARG")
		} else if (alLen(shbuf) > maxHsBuf()) {
			return r.err("ERR_PROTO")
		} else if (alLen(shbuf) < 4) {
			hs2 := makeHsstate(
				1,
				hsstateInitSl(hs),
				0,
				hsstateWrapSl(hs),
				0,
				hsstateClientScid(hs),
				hsstateOrigDcid(hs),
				hsstateTranscript(hs),
				shbuf,
				"",
			)
			cr2 := makeQsoctx(
				qsoctxSessionId(cr),
				qsoctxGen(cr),
				qsoctxSuiteId(cr),
				qsoctxAeadLimit(cr),
				0,
				0,
				0,
				0,
				nil,
				nil,
				hsstateInitSl(hs),
				encodeHsState(hs2),
			)
			return r.ok(alCons(cr2, makeQsotlsstep("", "", nil, nil, nil, "", "", "", "", 0, 0, 0, 0, "", emptyFacts())))
		} else {
			mt := alAt(shbuf, 0)
			ml := rd24(shbuf, 1)
			if ((!(mt == 2)) || (ml > maxHsBuf())) {
				return r.err("ERR_PROTO")
			} else if (alLen(shbuf) < alWrap((4 + ml))) {
				hs2 := makeHsstate(
					1,
					hsstateInitSl(hs),
					0,
					hsstateWrapSl(hs),
					0,
					hsstateClientScid(hs),
					hsstateOrigDcid(hs),
					hsstateTranscript(hs),
					shbuf,
					"",
				)
				cr2 := makeQsoctx(
					qsoctxSessionId(cr),
					qsoctxGen(cr),
					qsoctxSuiteId(cr),
					qsoctxAeadLimit(cr),
					0,
					0,
					0,
					0,
					nil,
					nil,
					hsstateInitSl(hs),
					encodeHsState(hs2),
				)
				return r.ok(alCons(cr2, makeQsotlsstep("", "", nil, nil, nil, "", "", "", "", 0, 0, 0, 0, "", emptyFacts())))
			} else if (!(alWrap((4 + ml)) == alLen(shbuf))) {
				return r.err("ERR_PROTO")
			} else {
				sh := parseSh(alSub(shbuf, 4, alLen(shbuf)))
				if (sh == nil) {
					return r.err("ERR_PROTO")
				} else {
					grp := alHead(sh)
					peerShare := alTail(sh)
					isHyb := (grp == 4588)
					polOk := func() any {
						if (qsopolicyKexPolicy(pol) == 1) {
							return isHyb
						} else if (qsopolicyKexPolicy(pol) == 2) {
							return (grp == 29)
						} else {
							return alOr(isHyb, func() any { return (grp == 29) })
						}
					}()
					ss := func() any {
						if (!alTruthy(polOk)) {
							return ""
						} else if (alTruthy(isHyb) && (alLen(peerShare) == 1120)) {
							mlSeed := tc.hkdfExpandLabelH(32, ephSeed32, "qso mlkem seed", "", 64)
							hxsk := tc.hkdfExpandLabelH(32, ephSeed32, "qso hyb x25519", "", 32)
							_ = kem.x25519Mlkem768ClientDecaps(mlSeed, hxsk, peerShare)
							if false {
								return s
							}
							if false {
								return ""
							}
							return nil
						} else if ((grp == 29) && (alLen(peerShare) == 32)) {
							xsk := tc.hkdfExpandLabelH(32, ephSeed32, "qso x25519", "", 32)
							_ = c.x25519(xsk, peerShare)
							if false {
								return s
							}
							if false {
								return ""
							}
							return nil
						} else {
							return ""
						}
					}()
					if (alLen(ss) == 0) {
						return r.err("ERR_PROTO")
					} else {
						tr := alCat(hsstateTranscript(hs), shbuf)
						th := c.sha256(tr)
						early := c.hkdfExtract(zbytes(32), zbytes(32))
						d0 := tc.deriveSecretH(32, early, "derived", "")
						hsSecRaw := c.hkdfExtract(d0, ss)
						hsSecSl := secretSlotFromBytes(hsSecRaw)
						cHsRaw := tc.hkdfExpandLabelH(32, hsSecRaw, "c hs traffic", th, 32)
						fkCRaw := tc.hkdfExpandLabelH(32, cHsRaw, "finished", "", 32)
						wrappedFkc := secretSlotAeadSeal(2, hsstateWrapSl(hs), zbytes(12), "qso-fkc", fkCRaw)
						cHsSl := secretSlotHkdfExpand(1, hsSecSl, hkdfLabelInfo(32, "c hs traffic", th), 32)
						sHsSl := secretSlotHkdfExpand(1, hsSecSl, hkdfLabelInfo(32, "s hs traffic", th), 32)
						hsPairSl := secretSlotConcat(cHsSl, sHsSl)
						_w1 := wipeSl(cHsSl)
						_w2 := wipeSl(sHsSl)
						hs2 := makeHsstate(
							func() any { if alTruthy(isHyb) { return 2 }; return 3 }(),
							hsstateInitSl(hs),
							hsPairSl,
							hsstateWrapSl(hs),
							hsSecSl,
							hsstateClientScid(hs),
							hsstateOrigDcid(hs),
							tr,
							"",
							wrappedFkc,
						)
						cr2 := makeQsoctx(
							qsoctxSessionId(cr),
							qsoctxGen(cr),
							qsoctxSuiteId(cr),
							qsoctxAeadLimit(cr),
							0,
							0,
							0,
							0,
							nil,
							nil,
							hsPairSl,
							encodeHsState(hs2),
						)
						st1 := makeQsotlsstep("", "", true, nil, nil, "", "", "", "", 0, 0, 0, 0, "", emptyFacts())
						return r.ok(alCons(cr2, st1))
					}
				}
			}
		}
	} else if (((hsstateStage(hs) == 2) || (hsstateStage(hs) == 3)) && (space == qsoSpaceHandshake())) {
		nbuf := alCat(hsstateHsBuf(hs), inCrypto)
		if (alLen(nbuf) > maxHsBuf()) {
			return r.err("ERR_PROTO")
		} else {
			_ = parseHsFlight(nbuf, 0, alLen(nbuf), nil)
			if false {
				return r.err(e)
			}
			if false {
				msgs := alHead(pr)
				rem := alTail(pr)
				if (alLen(msgs) < 4) {
					hs2 := makeHsstate(
						hsstateStage(hs),
						hsstateInitSl(hs),
						hsstateHsSl(hs),
						hsstateWrapSl(hs),
						hsstateHsSecSl(hs),
						hsstateClientScid(hs),
						hsstateOrigDcid(hs),
						hsstateTranscript(hs),
						nbuf,
						hsstateWrappedFkc(hs),
					)
					cr2 := makeQsoctx(
						qsoctxSessionId(cr),
						qsoctxGen(cr),
						qsoctxSuiteId(cr),
						qsoctxAeadLimit(cr),
						0,
						0,
						0,
						0,
						nil,
						nil,
						qsoctxOpaqueHandle(cr),
						encodeHsState(hs2),
					)
					return r.ok(alCons(cr2, makeQsotlsstep("", "", true, nil, nil, "", "", "", "", 0, 0, 0, 0, "", emptyFacts())))
				} else if (alLen(rem) > 0) {
					return r.err("ERR_PROTO")
				} else {
					return finishHsFlight(cr, hs, msgs, pol)
				}
			}
			panic("non-exhaustive")
		}
	} else {
		return r.err("ERR_STATE")
	}
}

// Extract client key share (group . share-bytes) from a ClientHello built by build-quic-ch.
// local
func findChShare(s string, p int64, end int64) *struct{ Head int64; Tail string } {
	if (alWrap((p + 4)) > end) {
		return nil
	} else {
		et := rd16(s, p)
		el := rd16(s, alWrap((p + 2)))
		vp := alWrap((p + 4))
		nxt := alWrap((vp + el))
		if (nxt > end) {
			return nil
		} else if ((et == 51) && (el >= 6)) {
			g := rd16(s, alWrap((vp + 2)))
			kl := rd16(s, alWrap((vp + 4)))
			if (alWrap((alWrap((vp + 6)) + kl)) > nxt) {
				return nil
			} else {
				return alCons(g, alSub(s, alWrap((vp + 6)), alWrap((alWrap((vp + 6)) + kl))))
			}
		} else {
			return findChShare(s, nxt, end)
		}
	}
}

// Build a complete RFC 9001 server handshake flight (SH + EE/Cert/CV/Fin) + server SecretSlots
// answering client-ch for sni, orig-dcid, srv-scid, retry-scid ("" if no Retry), and 16-byte reset-token.
func qsoBuildServerFlight(clientCh string, sni string, origDcid string, srvScid string, retryScid string, resetTok16 string, srvSeed32 string) r.Result[QsoSrvFlight, string] {
	if ((alLen(clientCh) < 45) || (!(alLen(srvSeed32) == 32))) {
		return r.err("ERR_ARG")
	} else {
		chB := alSub(clientCh, 4, alLen(clientCh))
		p1 := alWrap((35 + alAt(chB, 34)))
		p2 := alWrap((alWrap((p1 + 2)) + rd16(chB, p1)))
		p3 := alWrap((alWrap((p2 + 1)) + alAt(chB, p2)))
		exEnd := alWrap((alWrap((p3 + 2)) + rd16(chB, p3)))
		ks := func() any { if (exEnd <= alLen(chB)) { return findChShare(chB, alWrap((p3 + 2)), exEnd) }; return nil }()
		if (ks == nil) {
			return r.err("ERR_PROTO")
		} else {
			grp := alHead(ks)
			cliPub := alTail(ks)
			kexR := func() any {
				if (grp == 4588) {
					_ = kem.x25519Mlkem768ServerEncaps(
						cliPub,
						tc.hkdfExpandLabelH(32, srvSeed32, "qso srv m", "", 32),
						tc.hkdfExpandLabelH(32, srvSeed32, "qso srv hyb x", "", 32),
					)
					if false {
						return alCons(kem.kemencCt(e), kem.kemencSs(e))
					}
					if false {
						return alCons("", "")
					}
					return nil
				} else {
					xsk := tc.hkdfExpandLabelH(32, srvSeed32, "qso srv x", "", 32)
					_ = c.x25519(xsk, cliPub)
					if false {
						_ = c.x25519Base(xsk)
						if false {
							return alCons(pk, ss)
						}
						if false {
							return alCons("", "")
						}
						return nil
					}
					if false {
						return alCons("", "")
					}
					return nil
				}
			}()
			srvShare := alHead(kexR)
			ss := alTail(kexR)
			if (alLen(ss) == 0) {
				return r.err("ERR_PROTO")
			} else {
				srnd := tc.hkdfExpandLabelH(32, srvSeed32, "qso sh rnd", "", 32)
				shExts := alCat(tlsExt(43, u16be(772)), tlsExt(51, alCat(u16be(grp), vec16(srvShare))))
				sh := hsWrap(2, alCat(u16be(771), srnd, bytesByte(0), u16be(4865), bytesByte(0), vec16(shExts)))
				trSh := alCat(clientCh, sh)
				thSh := c.sha256(trSh)
				early := c.hkdfExtract(zbytes(32), zbytes(32))
				d0 := tc.deriveSecretH(32, early, "derived", "")
				hsSec := c.hkdfExtract(d0, ss)
				cHs := tc.hkdfExpandLabelH(32, hsSec, "c hs traffic", thSh, 32)
				sHs := tc.hkdfExpandLabelH(32, hsSec, "s hs traffic", thSh, 32)
				edSeed := tc.hkdfExpandLabelH(32, srvSeed32, "qso leaf ed25519", "", 32)
				edPub := func() any {
					_ = c.ed25519PublicKey(edSeed)
					if false {
						return p
					}
					if false {
						return ""
					}
					return nil
				}()
				dn := []any{alCons("CN", sni)}
				spec := x509.makeCertbuildspec(
					1,
					dn,
					dn,
					1700000000,
					1900000000,
					nil,
					nil,
					0,
					xext.kuDigitalSignature(),
					[]any{xext.oidEkuServerAuth()},
					[]any{sni},
					nil,
					nil,
					nil,
					nil,
					nil,
					nil,
					nil,
				)
				leafDer := func() any {
					_ = x509.x509BuildCert(spec, xext.pked25519(edPub), x509.prived25519(edSeed, edPub))
					if false {
						return d
					}
					if false {
						return ""
					}
					return nil
				}()
				leafCert := func() any {
					_ = x509.x509ParseDer(leafDer)
					if false {
						return ct
					}
					if false {
						panic(e)
					}
					return nil
				}()
				leafPin := c.sha256(xext.x509certSpkiDer(leafCert))
				srvTp := alCat(tpBytes(0, origDcid), func() any { if (alLen(resetTok16) == 16) { return tpBytes(2, resetTok16) }; return "" }(), tpInt(4, 1048576), tpInt(5, 262144), tpInt(6, 262144), tpInt(7, 262144), tpInt(8, 100), tpInt(9, 100), tpBytes(15, srvScid), func() any { if (alLen(retryScid) > 0) { return tpBytes(16, retryScid) }; return "" }())
				ee := hsWrap(8, vec16(alCat(tlsExt(16, vec16(alCat(bytesByte(2), "h3"))), tlsExt(57, srvTp))))
				certMsg := hsWrap(11, alCat(bytesByte(0), vec24(alCat(vec24(leafDer), u16be(0)))))
				trCt := alCat(trSh, ee, certMsg)
				cvMsgBytes := alCat("                                                                ", "TLS 1.3, server CertificateVerify", bytesByte(0), c.sha256(trCt))
				cvSig := func() any {
					_ = c.ed25519Sign(edSeed, cvMsgBytes)
					if false {
						return sg
					}
					if false {
						return ""
					}
					return nil
				}()
				cv := hsWrap(15, alCat(u16be(2055), vec16(cvSig)))
				trCv := alCat(trCt, cv)
				sfin := hsWrap(20, tc.tls13FinishedVerify(sHs, c.sha256(trCv)))
				trSf := alCat(trCv, sfin)
				thSf := c.sha256(trSf)
				d1 := tc.deriveSecretH(32, hsSec, "derived", "")
				master := c.hkdfExtract(d1, zbytes(32))
				cAp := tc.hkdfExpandLabelH(32, master, "c ap traffic", thSf, 32)
				sAp := tc.hkdfExpandLabelH(32, master, "s ap traffic", thSf, 32)
				sApSl := secretSlotFromBytes(sAp)
				cApSl := secretSlotFromBytes(cAp)
				txHp := secretSlotHkdfExpand(1, sApSl, hkdfLabelInfo(16, "quic hp", ""), 16)
				rxHp := secretSlotHkdfExpand(1, cApSl, hkdfLabelInfo(16, "quic hp", ""), 16)
				srvAppSl := pack1rtt96(sApSl, cApSl, txHp, rxHp)
				srvInitSl := deriveInitialPairSlot(origDcid)
				cHsSl := secretSlotFromBytes(cHs)
				sHsSl := secretSlotFromBytes(sHs)
				srvHsSl := secretSlotConcat(cHsSl, sHsSl)
				_w1 := wipeSl(sApSl)
				_w2 := wipeSl(cApSl)
				_w4 := wipeSl(txHp)
				_w5 := wipeSl(rxHp)
				_w6 := wipeSl(cHsSl)
				_w7 := wipeSl(sHsSl)
				return r.ok(makeQsosrvflight(sh, alCat(ee, certMsg, cv, sfin), srvInitSl, srvHsSl, srvAppSl, leafPin, edPub))
			}
		}
	}
}

// Server-side 1-RTT seal using server 96 B SecretSlot ([0..32) = s_ap).
func qsoSrvSeal1rtt(srvAppSl int64, pn int64, hdr string, pt string) *string {
	return sealFromSecSlice(srvAppSl, 0, pn, hdr, pt)
}

// Server-side 1-RTT open using server 96 B SecretSlot ([32..64) = c_ap).
func qsoSrvOpen1rtt(srvAppSl int64, pn int64, hdr string, ct string) *string {
	return openFromSecSlice(srvAppSl, 32, pn, hdr, ct)
}

// Advance server 96 B SecretSlot (tx and/or rx) by one RFC 9001 Key Update generation, wiping old slot.
func qsoSrvKuAdvanceBang(srvAppSl int64, advTx bool, advRx bool) int64 {
	oldTx := secretSlotSlice(srvAppSl, 0, 32)
	oldRx := secretSlotSlice(srvAppSl, 32, 32)
	txHp := secretSlotSlice(srvAppSl, 64, 16)
	rxHp := secretSlotSlice(srvAppSl, 80, 16)
	newTx := func() any { if alTruthy(advTx) { return secretSlotHkdfExpand(1, oldTx, hkdfLabelInfo(32, "quic ku", ""), 32) }; return oldTx }()
	newRx := func() any { if alTruthy(advRx) { return secretSlotHkdfExpand(1, oldRx, hkdfLabelInfo(32, "quic ku", ""), 32) }; return oldRx }()
	newSl := pack1rtt96(newTx, newRx, txHp, rxHp)
	_w1 := func() any { if alTruthy(advTx) { return wipeSl(newTx) }; return nil }()
	_w2 := func() any { if alTruthy(advRx) { return wipeSl(newRx) }; return nil }()
	_w3 := wipeSl(oldTx)
	_w4 := wipeSl(oldRx)
	_w6 := wipeSl(txHp)
	_w7 := wipeSl(rxHp)
	_w8 := wipeSl(srvAppSl)
	return newSl
}

