// [Alien pure view (go) | 80 fns, 10 structs | 11 effectful]
package acr_quic_tx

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
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alIsPair(x any) bool { _, ok := x.(AlPair); return ok }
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
func alRecvTimeout(ms int64) any { _ = ms; return nil }

// module acr_quic_tx

// export: qgso, make-qgso, qgso-ok, qgso-gro, qgso-bursts, qgso-pkts, qgso-with-ok, qgso-with-gro, tx-gso-send, gro-drain, qkeyup, make-qkeyup, qkeyup-tx-sec, qkeyup-rx-sec, qkeyup-tx-phase, qkeyup-rx-phase, qkeyup-updates, qkeyup-first-tx-pn, qkeyup-first-rx-pn, qkeyup-prev-rx-key, qkeyup-prev-rx-iv, qkeyup-tx-pkts, qkeyup-rx-fails, qkeyup-integ-limit, qkeyup-conf-limit, qkeyup-with-tx-pkts, qkeyup-with-integ-limit, qkeyup-with-conf-limit, kuopenres, kuopenres-status, kuopenres-pn, kuopenres-payload, kuopenres-b0, kuopenres-ku, kuopenres-rx-key, kuopenres-rx-iv, kuopenres-rotate-tx, ku-empty, ku-init, ku-can-initiate, ku-derive-key-iv, ku-rotate-tx, ku-inc-tx-pkts, ku-clear-prev, ku-precompute-next-rx, ku-unprotect-1rtt, ku-unprotect-1rtt-cached, qslotku, qslotku-tx-phase, qslotku-rx-phase, qslotku-updates, qslotku-first-tx-pn, qslotku-first-rx-pn, qslotku-tx-pkts, qslotku-rx-fails, qslotku-integ-limit, qslotku-conf-limit, qslotku-with-tx-pkts, qslotku-with-integ-limit, qslotku-with-conf-limit, skuopenres, skuopenres-status, skuopenres-pn, skuopenres-payload, skuopenres-b0, skuopenres-ku, skuopenres-rotate-tx, sku-empty, sku-init, sku-live-p, sku-can-initiate, sku-clear-prev!, sku-rotate-tx!, sku-inc-tx-pkts, sku-unprotect-1rtt, sku-commit-rx!, sku-protect-1rtt, sku-mig-finish-probe, sku-wipe!, hsstepres, hsstepres-err, hsstepres-reason, hsstepres-hs, hsstepres-flow, hsstepres-c0, hsstepres-c1, hsstepres-hs-tx, hsstepres-hs-rx, hsstepres-ap-tx, hsstepres-ap-rx, hsstepres-est, hsstepres-discard, hs-step-msg, streampartres, streampartres-err, streampartres-msg, streampartres-streams, streampartres-new, streampartres-flow, stream-part-check, mig-build-probe, ack-fold, stream-gc-ready, rxpull, rxpull-data, rxpull-rest, rxpull-rest-len, rxpull-fin, pull-rx-chunks, stream-append-tx, stream-reset-tx, fillstep, fillstep-ok, fillstep-st, fillstep-fl, fillstep-off, fillstep-data, fillstep-fin, fillstep-used, fillstep-more, fill-one-stream, split-send-chunks, pto-deadline-val, chunk-dgrams, recv-dgram-batch, stop-reader-generic, close-after-reader-generic, kill-all-generic, close-all-generic, app-frame-room, ku-next-deadline, close-space-idx, mig-finish-probe, protect-space-pkt, bind-any-udp, initial-secrets-raw, conn-idle-expired, pid-alive-p

// import acr_net as net

// import acr_tls as tls

// import acr_supervisor as sup

// import acr_quic_wire as w

// import acr_quic_crypto as qc

// import acr_quic_cc as qcc

// import acr_tls_crypto as tc

// Per-connection UDP GSO/GRO runtime state and transmit telemetry.
type QGso struct {
	Ok bool
	Gro bool
	Bursts int64
	Pkts int64
}

func makeQgso(ok bool, gro bool, bursts int64, pkts int64) QGso {
	return QGso{Ok: ok, Gro: gro, Bursts: bursts, Pkts: pkts}
}

// True when a negative sendmsg(UDP_SEGMENT) errno indicates unsupported GSO on this host/kernel/QEMU.
// local
func gsoUnsupportedErrno(rc int64) bool {
	return ((rc == -92) || (rc == -5) || (rc == -22) || (rc == -38) || (rc == -95))
}

// Take a maximal prefix of pkts suitable for one UDP_SEGMENT GSO sendmsg: up to 48 packets and
// 60 KiB where all leading packets have length seg and an optional trailing packet has length <= seg.
// local
func takeGsoRun(pkts []string, seg int64, tot int64, cnt int64, acc []string) struct{ Head []string; Tail []string } {
	if ((pkts == nil) || (cnt >= 48)) {
		return struct{ Head []string; Tail []string }{Head: reverse(acc), Tail: pkts}
	} else {
		p := alHead(pkts)
		n := alLen(p)
		if ((n <= 0) || (alWrap((tot + n)) > 60000)) {
			return struct{ Head []string; Tail []string }{Head: reverse(acc), Tail: pkts}
		} else if (n == seg) {
			return takeGsoRun(alTail(pkts), seg, alWrap((tot + n)), alWrap((cnt + 1)), alCons(p, acc))
		} else if (n < seg) {
			return struct{ Head []string; Tail []string }{Head: reverse(alCons(p, acc)), Tail: alTail(pkts)}
		} else {
			return struct{ Head []string; Tail []string }{Head: reverse(acc), Tail: pkts}
		}
	}
}

// Transmit forward-ordered pkts via UDP_SEGMENT GSO bursts where eligible, falling back transparently
// to sendmmsg on unsupported kernels or non-GSO runs; returns updated QGso telemetry.
// local
// !caps: !io
func txGsoLoop(fd int64, ip string, port int64, pkts []string, g QGso) QGso {
	if (pkts == nil) {
		return g
	} else if (alTail(pkts) == nil) {
		net.acrUdpSendToOpt(fd, ip, port, alHead(pkts), 0)
		return g
	} else if (!alTruthy(qgsoOk(g))) {
		net.udpSendBatch(fd, ip, port, pkts, 0)
		return g
	} else {
		seg := alLen(alHead(pkts))
		run := func() any { if (seg > 0) { return takeGsoRun(pkts, seg, 0, 0, nil) }; return alCons(nil, pkts) }()
		grp := alHead(run)
		rest := alTail(run)
		cnt := alLen(grp)
		if (cnt < 2) {
			net.acrUdpSendToOpt(fd, ip, port, alHead(pkts), 0)
			return txGsoLoop(fd, ip, port, alTail(pkts), g)
		} else {
			rc := net.acrUdpSendGso(fd, ip, port, bytesConcat(grp), seg, 0)
			if (rc >= 0) {
				return txGsoLoop(
					fd,
					ip,
					port,
					rest,
					makeQgso(true, qgsoGro(g), alWrap((qgsoBursts(g) + 1)), alWrap((qgsoPkts(g) + cnt))),
				)
			} else if alTruthy(gsoUnsupportedErrno(rc)) {
				net.udpSendBatch(fd, ip, port, pkts, 0)
				return qgsoWithOk(g, nil)
			} else {
				net.udpSendBatch(fd, ip, port, pkts, 0)
				return g
			}
		}
	}
}

// Transmit a reversed packet list acc to ip:port using GSO coalescing with sendmmsg/sendto fallback.
// !caps: !io
func txGsoSend(fd int64, ip string, port int64, acc []string, g QGso) QGso {
	if (acc == nil) {
		return g
	} else if (alTail(acc) == nil) {
		net.acrUdpSendToOpt(fd, ip, port, alHead(acc), 0)
		return g
	} else {
		return txGsoLoop(fd, ip, port, reverse(acc), g)
	}
}

// Non-blocking drain of up to n additional ready UDP datagrams on a GRO socket.
// !caps: !io
func groDrain(fd int64, n int64, acc []struct{ Head string; Tail struct{ Head string; Tail []int64 } }) []struct{ Head string; Tail struct{ Head string; Tail []int64 } } {
	if (n <= 0) {
		return acc
	} else {
		more := net.acrUdpRecvGro(fd, 65535, 0)
		if (more == nil) {
			return acc
		} else {
			return groDrain(fd, alWrap((n - 1)), append(acc, more))
		}
	}
}

// Per-connection 1-RTT Key Update secrets, phase bits, previous read keys, and AEAD limit counters.
type QKeyUp struct {
	TxSec string
	RxSec string
	TxPhase int64
	RxPhase int64
	Updates int64
	FirstTxPn int64
	FirstRxPn int64
	PrevRxKey string
	PrevRxIv string
	TxPkts int64
	RxFails int64
	IntegLimit int64
	ConfLimit int64
}

func makeQkeyup(txSec string, rxSec string, txPhase int64, rxPhase int64, updates int64, firstTxPn int64, firstRxPn int64, prevRxKey string, prevRxIv string, txPkts int64, rxFails int64, integLimit int64, confLimit int64) QKeyUp {
	return QKeyUp{TxSec: txSec, RxSec: rxSec, TxPhase: txPhase, RxPhase: rxPhase, Updates: updates, FirstTxPn: firstTxPn, FirstRxPn: firstRxPn, PrevRxKey: prevRxKey, PrevRxIv: prevRxIv, TxPkts: txPkts, RxFails: rxFails, IntegLimit: integLimit, ConfLimit: confLimit}
}

// Outcome of 1-RTT short-header unprotect: status 0 auth failure, 1 current/prev phase ok, 2 key update committed.
type KuOpenRes struct {
	Status int64
	Pn int64
	Payload string
	B0 int64
	Ku QKeyUp
	RxKey string
	RxIv string
	RotateTx bool
}

func makeKuopenres(status int64, pn int64, payload string, b0 int64, ku QKeyUp, rxKey string, rxIv string, rotateTx bool) KuOpenRes {
	return KuOpenRes{Status: status, Pn: pn, Payload: payload, B0: b0, Ku: ku, RxKey: rxKey, RxIv: rxIv, RotateTx: rotateTx}
}

// Empty Key Update state before 1-RTT keys are installed.
func kuEmpty() QKeyUp {
	return makeQkeyup("", "", 0, 0, 0, -1, 0, "", "", 0, 0, 4503599627370496, 8388608)
}

// Initialize 1-RTT Key Update state from the initial application traffic secrets and negotiated cipher.
func kuInit(cipher int64, txSec string, rxSec string) QKeyUp {
	return makeQkeyup(
		txSec,
		rxSec,
		0,
		0,
		0,
		0,
		0,
		"",
		"",
		0,
		0,
		qc.quicAeadIntegLimit(cipher),
		qc.quicAeadConfLimit(cipher),
	)
}

// True when this endpoint is permitted to initiate a Key Update (RFC 9001 Section 6.2): no local update
// is still awaiting peer confirmation and at least one packet from the current phase was acknowledged.
func kuCanInitiate(ku QKeyUp, largestAcked int64) bool {
	return (alTruthy(qc.quicSecretLenOk(qkeyupTxSec(ku))) &&
		(qkeyupTxPhase(ku) == qkeyupRxPhase(ku)) &&
		(qkeyupFirstTxPn(ku) >= 0) &&
		(largestAcked >= qkeyupFirstTxPn(ku)))
}

// Discard previous-phase 1-RTT receive keys once the 3-PTO reordering window expires (RFC 9001 Section 6.5).
func kuClearPrev(ku QKeyUp) QKeyUp {
	if (alLen(qkeyupPrevRxKey(ku)) == 0) {
		return ku
	} else {
		return qkeyupWithPrevRxIv(qkeyupWithPrevRxKey(ku, ""), "")
	}
}

// Derive (key . iv) for a rotated 1-RTT application secret under its hash (HKDF-SHA384 for a 48-byte
// TLS_AES_256_GCM_SHA384 secret, else HKDF-SHA256); the header protection key never changes.
func kuDeriveKeyIv(cipher int64, sec string) struct{ Head string; Tail string } {
	return struct{ Head string; Tail string }{Head: qc.quicHkdfLabel(sec, "quic key", qc.quicKeyLen(cipher)), Tail: qc.quicHkdfLabel(sec, "quic iv", 12)}
}

// Advance local 1-RTT write keys to the next key phase, returning (updated-ku . (new-key . new-iv)).
func kuRotateTx(ku QKeyUp, cipher int64, nextPn int64) struct{ Head QKeyUp; Tail struct{ Head string; Tail string } } {
	ns := qc.quicNextAppSecret(qkeyupTxSec(ku))
	kv := kuDeriveKeyIv(cipher, ns)
	np := (qkeyupTxPhase(ku) ^ 1)
	ku2 := makeQkeyup(
		ns,
		qkeyupRxSec(ku),
		np,
		qkeyupRxPhase(ku),
		qkeyupUpdates(ku),
		nextPn,
		qkeyupFirstRxPn(ku),
		qkeyupPrevRxKey(ku),
		qkeyupPrevRxIv(ku),
		0,
		qkeyupRxFails(ku),
		qkeyupIntegLimit(ku),
		qkeyupConfLimit(ku),
	)
	return struct{ Head QKeyUp; Tail struct{ Head string; Tail string } }{Head: ku2, Tail: kv}
}

// Increment the count of packets encrypted under the current 1-RTT write key.
func kuIncTxPkts(ku QKeyUp) QKeyUp {
	return qkeyupWithTxPkts(ku, alWrap((qkeyupTxPkts(ku) + 1)))
}

// Record one 1-RTT AEAD authentication failure without mutating any key material or phase state.
// local
func kuFail(ku QKeyUp) KuOpenRes {
	return makeKuopenres(0, -1, "", 0, qkeyupWithRxFails(ku, alWrap((qkeyupRxFails(ku) + 1))), "", "", nil)
}

// Pre-derive the next-phase 1-RTT receive (secret . (key . iv)) once per epoch so forged flipped-phase packets do 0 HKDF work.
func kuPrecomputeNextRx(cipher int64, rxSec string) struct{ Head string; Tail struct{ Head string; Tail string } } {
	if (!alTruthy(qc.quicSecretLenOk(rxSec))) {
		return struct{ Head string; Tail struct{ Head string; Tail string } }{Head: "", Tail: alCons("", "")}
	} else {
		ns := qc.quicNextAppSecret(rxSec)
		kv := kuDeriveKeyIv(cipher, ns)
		return struct{ Head string; Tail struct{ Head string; Tail string } }{Head: ns, Tail: kv}
	}
}

// Unprotect a 1-RTT short header packet with RFC 9001 Section 6 Key Update and Section 6.4 out-of-order
// previous-phase key retention; AEAD authentication MUST succeed before any key update is committed.
// Uses precomputed next-phase (n-sec, n-key, n-iv) when provided so unauthenticated packets never trigger HKDF.
func kuUnprotect1rttCached(ku QKeyUp, cipher int64, pkt string, pnoff int64, end int64, curKey string, curIv string, hp string, largest int64, nSec string, nKey string, nIv string) KuOpenRes {
	u := qc.unmaskShortCipher(cipher, pkt, pnoff, end, hp, largest)
	if (u == nil) {
		return kuFail(ku)
	} else {
		pn := qc.unmaskedshortPn(u)
		b0 := qc.unmaskedshortB0(u)
		kp := (alShr(b0, 2) & 1)
		rxp := qkeyupRxPhase(ku)
		if (kp == rxp) {
			pt := qc.openShortUnmasked(cipher, pkt, u, end, curKey, curIv)
			if (pt == nil) {
				return kuFail(ku)
			} else {
				ku2 := func() any { if (pn < qkeyupFirstRxPn(ku)) { return qkeyupWithFirstRxPn(ku, pn) }; return ku }()
				return makeKuopenres(1, pn, pt, b0, ku2, "", "", nil)
			}
		} else if (pn < qkeyupFirstRxPn(ku)) {
			if (alLen(qkeyupPrevRxKey(ku)) > 0) {
				pt := qc.openShortUnmasked(cipher, pkt, u, end, qkeyupPrevRxKey(ku), qkeyupPrevRxIv(ku))
				if (pt == nil) {
					return kuFail(ku)
				} else {
					return makeKuopenres(1, pn, pt, b0, ku, "", "", nil)
				}
			} else {
				return kuFail(ku)
			}
		} else if (!alTruthy(qc.quicSecretLenOk(qkeyupRxSec(ku)))) {
			return kuFail(ku)
		} else {
			useCache := ((alLen(nSec) > 0) && (alLen(nKey) > 0) && (alLen(nIv) > 0))
			ns := func() any { if alTruthy(useCache) { return nSec }; return qc.quicNextAppSecret(qkeyupRxSec(ku)) }()
			nk := func() any { if alTruthy(useCache) { return nKey }; return alHead(kuDeriveKeyIv(cipher, ns)) }()
			niv := func() any { if alTruthy(useCache) { return nIv }; return alTail(kuDeriveKeyIv(cipher, ns)) }()
			pt := qc.openShortUnmasked(cipher, pkt, u, end, nk, niv)
			if (pt == nil) {
				return kuFail(ku)
			} else {
				rotTx := (!(qkeyupTxPhase(ku) == kp))
				ku2 := makeQkeyup(
					qkeyupTxSec(ku),
					ns,
					qkeyupTxPhase(ku),
					kp,
					alWrap((qkeyupUpdates(ku) + 1)),
					qkeyupFirstTxPn(ku),
					pn,
					curKey,
					curIv,
					qkeyupTxPkts(ku),
					qkeyupRxFails(ku),
					qkeyupIntegLimit(ku),
					qkeyupConfLimit(ku),
				)
				return makeKuopenres(2, pn, pt, b0, ku2, nk, niv, rotTx)
			}
		}
	}
}

// Unprotect a 1-RTT short header packet without a precomputed next-phase key cache (derives on demand).
func kuUnprotect1rtt(ku QKeyUp, cipher int64, pkt string, pnoff int64, end int64, curKey string, curIv string, hp string, largest int64) KuOpenRes {
	return kuUnprotect1rttCached(ku, cipher, pkt, pnoff, end, curKey, curIv, hp, largest, "", "", "")
}

// Live 1-RTT connection key state backed by non-moving wipeable SecretSlots (zero GC traffic secrets/keys).
type QSlotKu struct {
	Cipher int64
	TxSecSl int64
	RxSecSl int64
	TxPhase int64
	RxPhase int64
	Updates int64
	FirstTxPn int64
	FirstRxPn int64
	TxKeySl int64
	TxIv string
	TxHpSl int64
	TxHp string
	RxKeySl int64
	RxIv string
	RxHpSl int64
	RxHp string
	PrevRxKeySl int64
	PrevRxIv string
	NextRxSecSl int64
	NextRxKeySl int64
	NextRxIv string
	TxPkts int64
	RxFails int64
	IntegLimit int64
	ConfLimit int64
}

func makeQslotku(cipher int64, txSecSl int64, rxSecSl int64, txPhase int64, rxPhase int64, updates int64, firstTxPn int64, firstRxPn int64, txKeySl int64, txIv string, txHpSl int64, txHp string, rxKeySl int64, rxIv string, rxHpSl int64, rxHp string, prevRxKeySl int64, prevRxIv string, nextRxSecSl int64, nextRxKeySl int64, nextRxIv string, txPkts int64, rxFails int64, integLimit int64, confLimit int64) QSlotKu {
	return QSlotKu{Cipher: cipher, TxSecSl: txSecSl, RxSecSl: rxSecSl, TxPhase: txPhase, RxPhase: rxPhase, Updates: updates, FirstTxPn: firstTxPn, FirstRxPn: firstRxPn, TxKeySl: txKeySl, TxIv: txIv, TxHpSl: txHpSl, TxHp: txHp, RxKeySl: rxKeySl, RxIv: rxIv, RxHpSl: rxHpSl, RxHp: rxHp, PrevRxKeySl: prevRxKeySl, PrevRxIv: prevRxIv, NextRxSecSl: nextRxSecSl, NextRxKeySl: nextRxKeySl, NextRxIv: nextRxIv, TxPkts: txPkts, RxFails: rxFails, IntegLimit: integLimit, ConfLimit: confLimit}
}

// Outcome of 1-RTT SecretSlot unprotect: status 0 auth fail, 1 cur/prev ok, 2 candidate KU authenticated.
type SkuOpenRes struct {
	Status int64
	Pn int64
	Payload string
	B0 int64
	Ku QSlotKu
	RotateTx bool
}

func makeSkuopenres(status int64, pn int64, payload string, b0 int64, ku QSlotKu, rotateTx bool) SkuOpenRes {
	return SkuOpenRes{Status: status, Pn: pn, Payload: payload, B0: b0, Ku: ku, RotateTx: rotateTx}
}

// RFC 8446 / 9001 HkdfLabel wire encoding for secret-slot-hkdf-expand / -iv12.
// local
func skuHkdfInfo(outLen int64, label string) string {
	full := alCat("tls13 ", label)
	return alCat(bytesByte((alShr(outLen, 8) & 255)), bytesByte((outLen & 255)), bytesByte(alLen(full)), full, bytesByte(0))
}

// Hash algorithm ID (1=SHA-256, 2=SHA-384) and secret length (32/48) for cipher.
// local
func skuHalg(cipher int64) int64 {
	if (cipher == qc.cipherAes256Gcm()) {
		return 2
	} else {
		return 1
	}
}

// Secret length in bytes (48 for AES-256-GCM-SHA384, 32 otherwise).
// local
func skuSeclen(cipher int64) int64 {
	if (cipher == qc.cipherAes256Gcm()) {
		return 48
	} else {
		return 32
	}
}

// Wipe a SecretSlot handle if positive and live.
// local
func wipeIf(h int64) bool {
	if ((h > 0) && alTruthy(secretSlotLiveP(h))) {
		return secretSlotWipeBang(h)
	} else {
		panic("non-exhaustive")
	}
}

// Empty SecretSlot 1-RTT key state prior to handshake completion.
func skuEmpty() QSlotKu {
	return makeQslotku(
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
		8388608,
	)
}

// True iff live 1-RTT TX and RX AEAD SecretSlots are installed.
func skuLiveP(sk QSlotKu) bool {
	return ((qslotkuTxKeySl(sk) > 0) &&
		alTruthy(secretSlotLiveP(qslotkuTxKeySl(sk))) &&
		(qslotkuRxKeySl(sk) > 0) &&
		alTruthy(secretSlotLiveP(qslotkuRxKeySl(sk))))
}

// Initialize QSlotKu from initial 1-RTT application traffic secrets, moving all keys/secrets into SecretSlots
// and precomputing the next RX key phase directly SecretSlot -> SecretSlot.
func skuInit(cipher int64, txSec string, rxSec string) QSlotKu {
	halg := func() any { if (alLen(rxSec) == 48) { return 2 }; return 1 }()
	hl := alLen(rxSec)
	kl := qc.quicKeyLen(cipher)
	tSs := secretSlotFromBytes(txSec)
	rSs := secretSlotFromBytes(rxSec)
	tKs := secretSlotHkdfExpand(halg, tSs, skuHkdfInfo(kl, "quic key"), kl)
	tIv := secretSlotHkdfIv12(halg, tSs, skuHkdfInfo(12, "quic iv"))
	rKs := secretSlotHkdfExpand(halg, rSs, skuHkdfInfo(kl, "quic key"), kl)
	rIv := secretSlotHkdfIv12(halg, rSs, skuHkdfInfo(12, "quic iv"))
	aes128 := (cipher == qc.cipherAes128Gcm())
	tHps := func() any { if alTruthy(aes128) { return secretSlotHkdfExpand(halg, tSs, skuHkdfInfo(16, "quic hp"), 16) }; return 0 }()
	tHp := func() any { if alTruthy(aes128) { return "" }; return qc.quicHkdfLabel(txSec, "quic hp", kl) }()
	rHps := func() any { if alTruthy(aes128) { return secretSlotHkdfExpand(halg, rSs, skuHkdfInfo(16, "quic hp"), 16) }; return 0 }()
	rHp := func() any { if alTruthy(aes128) { return "" }; return qc.quicHkdfLabel(rxSec, "quic hp", kl) }()
	nrSs := secretSlotHkdfExpand(halg, rSs, skuHkdfInfo(hl, "quic ku"), hl)
	nrKs := secretSlotHkdfExpand(halg, nrSs, skuHkdfInfo(kl, "quic key"), kl)
	nrIv := secretSlotHkdfIv12(halg, nrSs, skuHkdfInfo(12, "quic iv"))
	return makeQslotku(
		cipher,
		tSs,
		rSs,
		0,
		0,
		0,
		0,
		0,
		tKs,
		tIv,
		tHps,
		tHp,
		rKs,
		rIv,
		rHps,
		rHp,
		0,
		"",
		nrSs,
		nrKs,
		nrIv,
		0,
		0,
		qc.quicAeadIntegLimit(cipher),
		qc.quicAeadConfLimit(cipher),
	)
}

// True when local 1-RTT Key Update initiation is permitted per RFC 9001 Section 6.2.
func skuCanInitiate(sk QSlotKu, largestAcked int64) bool {
	return (alTruthy(skuLiveP(sk)) &&
		(qslotkuTxSecSl(sk) > 0) &&
		alTruthy(secretSlotLiveP(qslotkuTxSecSl(sk))) &&
		(qslotkuTxPhase(sk) == qslotkuRxPhase(sk)) &&
		(qslotkuFirstTxPn(sk) >= 0) &&
		(largestAcked >= qslotkuFirstTxPn(sk)))
}

// Deterministically wipe and clear previous-phase 1-RTT RX SecretSlot once 3-PTO window expires.
func skuClearPrevBang(sk QSlotKu) QSlotKu {
	psl := qslotkuPrevRxKeySl(sk)
	if (psl <= 0) {
		return sk
	} else {
		_w := wipeIf(psl)
		return qslotkuWithPrevRxIv(qslotkuWithPrevRxKeySl(sk, 0), "")
	}
}

// Advance local 1-RTT TX SecretSlots to the next key phase directly SecretSlot -> SecretSlot, wiping old TX slots.
func skuRotateTxBang(sk QSlotKu, nextPn int64) QSlotKu {
	cipher := qslotkuCipher(sk)
	oldSs := qslotkuTxSecSl(sk)
	oldKs := qslotkuTxKeySl(sk)
	hl := skuSeclen(cipher)
	halg := skuHalg(cipher)
	kl := qc.quicKeyLen(cipher)
	nss := secretSlotHkdfExpand(halg, oldSs, skuHkdfInfo(hl, "quic ku"), hl)
	nks := secretSlotHkdfExpand(halg, nss, skuHkdfInfo(kl, "quic key"), kl)
	niv := secretSlotHkdfIv12(halg, nss, skuHkdfInfo(12, "quic iv"))
	_w1 := wipeIf(oldKs)
	_w2 := wipeIf(oldSs)
	return makeQslotku(
		cipher,
		nss,
		qslotkuRxSecSl(sk),
		(qslotkuTxPhase(sk) ^ 1),
		qslotkuRxPhase(sk),
		qslotkuUpdates(sk),
		nextPn,
		qslotkuFirstRxPn(sk),
		nks,
		niv,
		qslotkuTxHpSl(sk),
		qslotkuTxHp(sk),
		qslotkuRxKeySl(sk),
		qslotkuRxIv(sk),
		qslotkuRxHpSl(sk),
		qslotkuRxHp(sk),
		qslotkuPrevRxKeySl(sk),
		qslotkuPrevRxIv(sk),
		qslotkuNextRxSecSl(sk),
		qslotkuNextRxKeySl(sk),
		qslotkuNextRxIv(sk),
		0,
		qslotkuRxFails(sk),
		qslotkuIntegLimit(sk),
		qslotkuConfLimit(sk),
	)
}

// Increment the count of packets encrypted under the current 1-RTT TX SecretSlot.
func skuIncTxPkts(sk QSlotKu) QSlotKu {
	return qslotkuWithTxPkts(sk, alWrap((qslotkuTxPkts(sk) + 1)))
}

// Record one 1-RTT AEAD authentication failure without mutating any SecretSlot.
// local
func skuFail(sk QSlotKu) SkuOpenRes {
	return makeSkuopenres(0, -1, "", 0, qslotkuWithRxFails(sk, alWrap((qslotkuRxFails(sk) + 1))), nil)
}

// Unprotect a 1-RTT packet using SecretSlot current/prev/next keys WITHOUT committing a candidate Key Update
// until caller passes state/reserved-bit/dup-PN checks (zero SecretSlot mutation on rejected candidate).
func skuUnprotect1rtt(sk QSlotKu, pkt string, pnoff int64, end int64, largest int64) SkuOpenRes {
	if (!alTruthy(skuLiveP(sk))) {
		return skuFail(sk)
	} else {
		cipher := qslotkuCipher(sk)
		u := qc.unmaskShortSlotCipher(cipher, pkt, pnoff, end, qslotkuRxHpSl(sk), qslotkuRxHp(sk), largest)
		if (u == nil) {
			return skuFail(sk)
		} else {
			pn := qc.unmaskedshortPn(u)
			b0 := qc.unmaskedshortB0(u)
			kp := (alShr(b0, 2) & 1)
			rxp := qslotkuRxPhase(sk)
			if (kp == rxp) {
				pt := qc.openShortSlotUnmasked(cipher, pkt, u, end, qslotkuRxKeySl(sk), qslotkuRxIv(sk))
				if (pt == nil) {
					return skuFail(sk)
				} else {
					sk2 := func() any { if (pn < qslotkuFirstRxPn(sk)) { return qslotkuWithFirstRxPn(sk, pn) }; return sk }()
					return makeSkuopenres(1, pn, pt, b0, sk2, nil)
				}
			} else if (pn < qslotkuFirstRxPn(sk)) {
				if (qslotkuPrevRxKeySl(sk) > 0) {
					pt := qc.openShortSlotUnmasked(cipher, pkt, u, end, qslotkuPrevRxKeySl(sk), qslotkuPrevRxIv(sk))
					if (pt == nil) {
						return skuFail(sk)
					} else {
						return makeSkuopenres(1, pn, pt, b0, sk, nil)
					}
				} else {
					return skuFail(sk)
				}
			} else if ((qslotkuNextRxKeySl(sk) <= 0) || (!alTruthy(secretSlotLiveP(qslotkuNextRxKeySl(sk))))) {
				return skuFail(sk)
			} else {
				pt := qc.openShortSlotUnmasked(cipher, pkt, u, end, qslotkuNextRxKeySl(sk), qslotkuNextRxIv(sk))
				if (pt == nil) {
					return skuFail(sk)
				} else {
					return makeSkuopenres(2, pn, pt, b0, sk, (!(qslotkuTxPhase(sk) == kp)))
				}
			}
		}
	}
}

// Commit an authenticated candidate 1-RTT Key Update: wipes old rx-sec & old prev-rx-key SecretSlots,
// moves current rx-key into prev-rx-key, promotes next-rx -> current, precomputes fresh next-rx directly
// SecretSlot -> SecretSlot, and rotates TX if rotate-tx is true.
func skuCommitRxBang(sk QSlotKu, pn int64, rotTx bool, nextTxPn int64) QSlotKu {
	cipher := qslotkuCipher(sk)
	hl := skuSeclen(cipher)
	halg := skuHalg(cipher)
	kl := qc.quicKeyLen(cipher)
	newRxSs := qslotkuNextRxSecSl(sk)
	newRxKs := qslotkuNextRxKeySl(sk)
	newRxIv := qslotkuNextRxIv(sk)
	_w1 := wipeIf(qslotkuRxSecSl(sk))
	_w2 := wipeIf(qslotkuPrevRxKeySl(sk))
	nnSs := secretSlotHkdfExpand(halg, newRxSs, skuHkdfInfo(hl, "quic ku"), hl)
	nnKs := secretSlotHkdfExpand(halg, nnSs, skuHkdfInfo(kl, "quic key"), kl)
	nnIv := secretSlotHkdfIv12(halg, nnSs, skuHkdfInfo(12, "quic iv"))
	sk1 := makeQslotku(
		cipher,
		qslotkuTxSecSl(sk),
		newRxSs,
		qslotkuTxPhase(sk),
		(qslotkuRxPhase(sk) ^ 1),
		alWrap((qslotkuUpdates(sk) + 1)),
		qslotkuFirstTxPn(sk),
		pn,
		qslotkuTxKeySl(sk),
		qslotkuTxIv(sk),
		qslotkuTxHpSl(sk),
		qslotkuTxHp(sk),
		newRxKs,
		newRxIv,
		qslotkuRxHpSl(sk),
		qslotkuRxHp(sk),
		qslotkuRxKeySl(sk),
		qslotkuRxIv(sk),
		nnSs,
		nnKs,
		nnIv,
		qslotkuTxPkts(sk),
		qslotkuRxFails(sk),
		qslotkuIntegLimit(sk),
		qslotkuConfLimit(sk),
	)
	if alTruthy(rotTx) {
		return skuRotateTxBang(sk1, nextTxPn)
	} else {
		return sk1
	}
}

// Protect a 1-RTT short header packet directly from QSlotKu TX SecretSlots (optional 1200 B path padding).
func skuProtect1rtt(sk QSlotKu, dcid string, pn int64, la int64, raw string, padPath bool) string {
	if (!alTruthy(skuLiveP(sk))) {
		return ""
	} else {
		payload := func() any { if alTruthy(padPath) { return w.padShort1200(raw, alLen(dcid), pn, la) }; return raw }()
		return qc.protectShortSlotCipher(
			qslotkuCipher(sk),
			qslotkuTxPhase(sk),
			dcid,
			pn,
			la,
			payload,
			qslotkuTxKeySl(sk),
			qslotkuTxIv(sk),
			qslotkuTxHpSl(sk),
			qslotkuTxHp(sk),
		)
	}
}

// Build a padded migration probe packet directly from QSlotKu TX SecretSlots if anti-amplification permits.
func skuMigFinishProbe(p1 qcc.Qpath, sk QSlotKu, dcid string, pn int64, la int64, raw string) struct{ Head qcc.Qpath; Tail bool } {
	ppkt := skuProtect1rtt(sk, dcid, pn, la, raw, qcc.pathAmpOk(p1, 1200))
	ok := alAnd((alLen(ppkt) > 0), func() any { return qcc.pathAmpOk(p1, alLen(ppkt)) })
	return struct{ Head qcc.Qpath; Tail bool }{Head: func() any { if alTruthy(ok) { return qcc.qpathWithProbe(qcc.pathAddTx(p1, alLen(ppkt)), ppkt) }; return p1 }(), Tail: ok}
}

// Deterministically wipe (store-rel + fence) every live SecretSlot owned by QSlotKu.
func skuWipeBang(sk QSlotKu) QSlotKu {
	_1 := wipeIf(qslotkuTxSecSl(sk))
	_2 := wipeIf(qslotkuRxSecSl(sk))
	_3 := wipeIf(qslotkuTxKeySl(sk))
	_4 := wipeIf(qslotkuRxKeySl(sk))
	_5 := wipeIf(qslotkuPrevRxKeySl(sk))
	_6 := wipeIf(qslotkuNextRxSecSl(sk))
	_7 := wipeIf(qslotkuNextRxKeySl(sk))
	_8 := wipeIf(qslotkuTxHpSl(sk))
	_9 := wipeIf(qslotkuRxHpSl(sk))
	return skuEmpty()
}

// Outcome of processing one TLS 1.3 handshake message inside QUIC CRYPTO frames.
type HsStepRes struct {
	Err int64
	Reason string
	Hs w.Qhs
	Flow w.Qflow
	C0 string
	C1 string
	HsTx string
	HsRx string
	ApTx string
	ApRx string
	Est bool
	Discard int64
}

func makeHsstepres(err int64, reason string, hs w.Qhs, flow w.Qflow, c0 string, c1 string, hsTx string, hsRx string, apTx string, apRx string, est bool, discard int64) HsStepRes {
	return HsStepRes{Err: err, Reason: reason, Hs: hs, Flow: flow, C0: c0, C1: c1, HsTx: hsTx, HsRx: hsRx, ApTx: apTx, ApRx: apRx, Est: est, Discard: discard}
}

// Construct an error handshake step result.
// local
func hsErr(code int64, reason string, hs w.Qhs, fl w.Qflow) HsStepRes {
	return makeHsstepres(code, reason, hs, fl, "", "", "", "", "", "", nil, 0)
}

// Construct a successful handshake step result updating only hs and flow.
// local
func hsOk(hs w.Qhs, fl w.Qflow) HsStepRes {
	return makeHsstepres(-1, "", hs, fl, "", "", "", "", "", "", nil, 0)
}

// Drop ephemeral private material, handshake secrets, and transcript once handshake completes so live QHs cannot
// reconstruct initial 1-RTT secrets after key updates.
// local
func qhsScrub(hs w.Qhs, step int64) w.Qhs {
	return w.makeQhs(
		"",
		"",
		"",
		"",
		"",
		"",
		"",
		w.qhsPeerKey(hs),
		step,
		w.qhsCipher(hs),
		w.qhsCipherPref(hs),
	)
}

// Client: ServerHello -> cipher suite, X25519/X25519MLKEM768 secret, handshake traffic secrets.
// local
func hsCliSh(hs w.Qhs, fl w.Qflow, body string, raw string) HsStepRes {
	sh := qc.tlsParseSh(body, w.qhsCipherPref(hs))
	if (sh == nil) {
		return hsErr(306, "bad ServerHello", hs, fl)
	} else {
		cipher := alHead(sh)
		shared := qc.quicCliKex(w.qhsPriv(hs), alTail(sh))
		if (alLen(shared) == 0) {
			return hsErr(303, "degenerate key share", hs, fl)
		} else {
			tr := alCat(w.qhsTranscript(hs), raw)
			sec := w.hsSecrets(shared, tc.tlsTh(cipher, tr))
			hs2 := w.qhsWithPriv(
				w.qhsWithCipher(
					w.qhsWithStep(
						w.qhsWithSHs(
							w.qhsWithCHs(w.qhsWithHsSecret(w.qhsWithTranscript(hs, tr), nth(0, sec)), nth(1, sec)),
							nth(2, sec),
						),
						1,
					),
					cipher,
				),
				"",
			)
			return makeHsstepres(-1, "", hs2, fl, "", "", nth(1, sec), nth(2, sec), "", "", nil, 0)
		}
	}
}

// Client: EncryptedExtensions -> ALPN check and peer transport parameters.
// local
func hsCliEe(hs w.Qhs, fl w.Qflow, alpn string, dcid string, odcid string, body string, raw string) HsStepRes {
	ee := qc.tlsParseEe(body)
	if (ee == nil) {
		return hsErr(306, "bad EncryptedExtensions", hs, fl)
	} else {
		tpm := w.decodeTp(alTail(ee), 0, map[any]any{})
		if (!(alEqual(alHead(ee), alpn))) {
			return hsErr(376, "ALPN mismatch", hs, fl)
		} else if (tpm == nil) {
			return hsErr(8, "malformed transport parameters", hs, fl)
		} else {
			fl2 := w.peerTpFlow(tpm, fl, true, dcid, odcid)
			if (fl2 == nil) {
				return hsErr(8, "transport parameter error", hs, fl)
			} else {
				return hsOk(w.qhsWithStep(w.qhsWithTranscript(hs, alCat(w.qhsTranscript(hs), raw)), 2), fl2)
			}
		}
	}
}

// Client: Certificate (X.509 DER Ed25519 or ML-DSA-44/65/87) -> extract the leaf public key and verify the pin.
// local
func hsCliCert(hs w.Qhs, fl w.Qflow, pin string, body string, raw string) HsStepRes {
	ck := qc.tlsParseCertKey(body)
	pub := func() any { if (ck == nil) { return "" }; return alTail(ck) }()
	if (alLen(pub) == 0) {
		return hsErr(298, "bad certificate", hs, fl)
	} else if ((alLen(pin) > 0) && (!(alEqual(pin, pub)))) {
		return hsErr(298, "server key does not match pin", hs, fl)
	} else {
		return hsOk(
			w.qhsWithStep(
				w.qhsWithPeerKey(w.qhsWithTranscript(hs, alCat(w.qhsTranscript(hs), raw)), pub),
				3,
			),
			fl,
		)
	}
}

// Client: CertificateVerify -> Ed25519 or ML-DSA proof of possession over the suite's transcript hash.
// local
func hsCliCv(hs w.Qhs, fl w.Qflow, body string, raw string) HsStepRes {
	th := tc.tlsTh(w.qhsCipher(hs), w.qhsTranscript(hs))
	cv := qc.tlsParseCv(body)
	if ((cv == nil) || (!(alTruthy(qc.quicCvVerify(w.qhsPeerKey(hs), alHead(cv), alTail(cv), th))))) {
		return hsErr(307, "CertificateVerify failed", hs, fl)
	} else {
		return hsOk(w.qhsWithStep(w.qhsWithTranscript(hs, alCat(w.qhsTranscript(hs), raw)), 4), fl)
	}
}

// Client: server Finished -> 1-RTT secrets, client Finished, discard Initial space.
// local
func hsCliFin(hs w.Qhs, fl w.Qflow, body string, raw string) HsStepRes {
	expect := w.finishedMac(w.qhsSHs(hs), tc.tlsTh(w.qhsCipher(hs), w.qhsTranscript(hs)))
	if (!(alTruthy(w.ctEq(body, expect)))) {
		return hsErr(307, "server Finished mismatch", hs, fl)
	} else {
		tr := alCat(w.qhsTranscript(hs), raw)
		th := tc.tlsTh(w.qhsCipher(hs), tr)
		aps := w.apSecrets(w.qhsHsSecret(hs), th)
		cfin := w.hsWrap(20, w.finishedMac(w.qhsCHs(hs), th))
		hs2 := qhsScrub(hs, 5)
		return makeHsstepres(-1, "", hs2, fl, "", cfin, "", "", alHead(aps), alTail(aps), true, 1)
	}
}

// Server: ClientHello -> ServerHello, full server flight, handshake and 1-RTT traffic secrets.
// local
func hsSrvCh(hs w.Qhs, fl w.Qflow, alpn string, seed string, pub string, dcid string, odcid string, localTp string, body string, raw string) HsStepRes {
	ch := qc.tlsParseCh(body, alpn, w.qhsCipherPref(hs))
	if (!(qc.tlschparsedErr(ch) == 0)) {
		return hsErr(qc.tlschparsedErr(ch), "bad ClientHello", hs, fl)
	} else {
		tpm := w.decodeTp(qc.tlschparsedTp(ch), 0, map[any]any{})
		kx := qc.quicSrvKex(w.qhsPriv(hs), qc.tlschparsedPeerPub(ch))
		if (tpm == nil) {
			return hsErr(8, "malformed transport parameters", hs, fl)
		} else if (alLen(alTail(kx)) == 0) {
			return hsErr(303, "degenerate key share", hs, fl)
		} else if (!(alTruthy(qc.tlsChSigOffered(body, qc.quicServerScheme(seed, pub))))) {
			return hsErr(296, "no common signature algorithm", hs, fl)
		} else {
			fl2 := w.peerTpFlow(tpm, fl, nil, dcid, odcid)
			if (fl2 == nil) {
				return hsErr(8, "transport parameter error", hs, fl)
			} else {
				cipher := qc.tlschparsedCipher(ch)
				sh := qc.tlsBuildSh(w.qhsRandom(hs), qc.tlschparsedSessionId(ch), cipher, alHead(kx))
				tr1 := alCat(raw, sh)
				sec := w.hsSecrets(alTail(kx), tc.tlsTh(cipher, tr1))
				ee := qc.tlsBuildEe(qc.tlschparsedAlpn(ch), localTp)
				cert := qc.tlsBuildCert(qc.quicServerCert(seed, pub))
				tr2 := alCat(tr1, ee, cert)
				cv := qc.quicServerCv(
					seed,
					pub,
					tc.tlsTh(cipher, tr2),
					tls.hkdfExpandLabel(w.qhsPriv(hs), "quic mldsa rnd", "", 32),
				)
				tr3 := alCat(tr2, cv)
				sfin := w.hsWrap(20, w.finishedMac(nth(2, sec), tc.tlsTh(cipher, tr3)))
				tr4 := alCat(tr3, sfin)
				aps := w.apSecrets(nth(0, sec), tc.tlsTh(cipher, tr4))
				hs2 := w.qhsWithPriv(
					w.qhsWithCipher(
						w.qhsWithStep(
							w.qhsWithSHs(
								w.qhsWithCHs(w.qhsWithHsSecret(w.qhsWithTranscript(hs, tr4), nth(0, sec)), nth(1, sec)),
								nth(2, sec),
							),
							11,
						),
						cipher,
					),
					"",
				)
				return makeHsstepres(
					-1,
					"",
					hs2,
					fl2,
					sh,
					alCat(ee, cert, cv, sfin),
					nth(2, sec),
					nth(1, sec),
					alTail(aps),
					alHead(aps),
					nil,
					0,
				)
			}
		}
	}
}

// Server: client Finished -> verify MAC, scrub handshake secrets, and mark handshake established.
// local
func hsSrvFin(hs w.Qhs, fl w.Qflow, body string) HsStepRes {
	expect := w.finishedMac(w.qhsCHs(hs), tc.tlsTh(w.qhsCipher(hs), w.qhsTranscript(hs)))
	if (!(alTruthy(w.ctEq(body, expect)))) {
		return hsErr(307, "client Finished mismatch", hs, fl)
	} else {
		return makeHsstepres(-1, "", qhsScrub(hs, 12), fl, "", "", "", "", "", "", true, 2)
	}
}

// Dispatch one complete TLS 1.3 handshake message by role, space, and expected step.
func hsStepMsg(cl bool, i int64, mt int64, hs w.Qhs, fl w.Qflow, alpn string, seed string, pub string, dcid string, odcid string, localTp string, body string, raw string) HsStepRes {
	step := w.qhsStep(hs)
	if (alTruthy(cl) && (i == 0) && (mt == 2) && (step == 0)) {
		return hsCliSh(hs, fl, body, raw)
	} else if (alTruthy(cl) && (i == 1) && (mt == 8) && (step == 1)) {
		return hsCliEe(hs, fl, alpn, dcid, odcid, body, raw)
	} else if (alTruthy(cl) && (i == 1) && (mt == 11) && (step == 2)) {
		return hsCliCert(hs, fl, pub, body, raw)
	} else if (alTruthy(cl) && (i == 1) && (mt == 15) && (step == 3)) {
		return hsCliCv(hs, fl, body, raw)
	} else if (alTruthy(cl) && (i == 1) && (mt == 20) && (step == 4)) {
		return hsCliFin(hs, fl, body, raw)
	} else if ((!alTruthy(cl)) && (i == 0) && (mt == 1) && (step == 10)) {
		return hsSrvCh(hs, fl, alpn, seed, pub, dcid, odcid, localTp, body, raw)
	} else if ((!alTruthy(cl)) && (i == 1) && (mt == 20) && (step == 11)) {
		return hsSrvFin(hs, fl, body)
	} else {
		return hsErr(266, "unexpected handshake message", hs, fl)
	}
}

// Result of validating a receive- or send-side stream frame and opening implicit peer streams.
type StreamPartRes struct {
	Err int64
	Msg string
	Streams map[int64]w.Qstream
	New []int64
	Flow w.Qflow
}

func makeStreampartres(err int64, msg string, streams map[int64]w.Qstream, new []int64, flow w.Qflow) StreamPartRes {
	return StreamPartRes{Err: err, Msg: msg, Streams: streams, New: new, Flow: flow}
}

// Implicitly open peer streams of one type with indices from..to in O(n) via reversed accumulation (RFC 9000 3.2).
// local
func openPeerAcc(cl bool, uni bool, from int64, to_2 int64, msd int64, sm map[int64]w.Qstream, acc []int64, ns []int64, fl w.Qflow) StreamPartRes {
	if (from > to_2) {
		return makeStreampartres(
			-1,
			"",
			sm,
			append(ns, reverse(acc)),
			func() any { if alTruthy(uni) { return w.qflowWithPeerUniCount(fl, alWrap((to_2 + 1))) }; return w.qflowWithPeerBidiCount(fl, alWrap((to_2 + 1))) }(),
		)
	} else {
		sid := alWrap((alWrap((from * 4)) + alWrap((func() any { if alTruthy(cl) { return 1 }; return 0 }() + func() any { if alTruthy(uni) { return 2 }; return 0 }()))))
		st := w.newStream(
			sid,
			func() any { if alTruthy(uni) { return 0 }; return w.qflowPeerSdBl(fl) }(),
			msd,
		)
		return openPeerAcc(
			cl,
			uni,
			alWrap((from + 1)),
			to_2,
			msd,
			alPut(sm, sid, st),
			alCons(sid, acc),
			ns,
			fl,
		)
	}
}

// Implicitly open peer streams of one type with indices from..to (RFC 9000 Section 3.2).
// local
func openPeerLoop(cl bool, uni bool, from int64, to_2 int64, msd int64, sm map[int64]w.Qstream, ns []int64, fl w.Qflow) StreamPartRes {
	return openPeerAcc(cl, uni, from, to_2, msd, sm, nil, ns, fl)
}

// Validate a receive-side (send-side = nil) or send-side (send-side = t) stream frame,
// enforcing direction/limits and opening implicit peer streams as required by RFC 9000 Section 3.2.
func streamPartCheck(cl bool, sendSide bool, sid int64, what string, msd int64, sm map[int64]w.Qstream, ns []int64, fl w.Qflow) StreamPartRes {
	local := ((sid & 1) == func() any { if alTruthy(cl) { return 0 }; return 1 }())
	uni := w.uniSid(sid)
	idx := alShr(sid, 2)
	if ((!alTruthy(sendSide)) && alTruthy(local) && alTruthy(uni)) {
		return makeStreampartres(5, alCat(what, " on send-only stream"), sm, ns, fl)
	} else if (alTruthy(sendSide) && alTruthy(uni) && (!alTruthy(local))) {
		return makeStreampartres(5, alCat(what, " on receive-only stream"), sm, ns, fl)
	} else if alHas(sm, sid) {
		return makeStreampartres(-1, "", sm, ns, fl)
	} else if alTruthy(local) {
		nxt := func() any { if (alTruthy(sendSide) && alTruthy(uni)) { return w.qflowNextUni(fl) }; return w.qflowNextBidi(fl) }()
		if (idx < nxt) {
			return makeStreampartres(-1, "", sm, ns, fl)
		} else {
			return makeStreampartres(5, alCat(what, " on unopened stream"), sm, ns, fl)
		}
	} else {
		cnt := func() any { if ((!alTruthy(sendSide)) && alTruthy(uni)) { return w.qflowPeerUniCount(fl) }; return w.qflowPeerBidiCount(fl) }()
		lim := func() any { if ((!alTruthy(sendSide)) && alTruthy(uni)) { return w.qflowOurMaxUni(fl) }; return w.qflowOurMaxBidi(fl) }()
		if (idx < cnt) {
			return makeStreampartres(-1, "", sm, ns, fl)
		} else if (idx >= lim) {
			return makeStreampartres(4, "stream limit exceeded", sm, ns, fl)
		} else {
			return openPeerLoop(
				cl,
				alAnd((!alTruthy(sendSide)), func() any { return uni }),
				cnt,
				idx,
				msd,
				sm,
				ns,
				fl,
			)
		}
	}
}

// Build a padded RFC 9000 Section 8.2.1 1-RTT migration probe packet if candidate-path budget allows.
func migBuildProbe(cipher int64, phase int64, dcid string, pn int64, la int64, raw string, key string, iv string, hp string, pad1200 bool) string {
	pl := func() any { if alTruthy(pad1200) { return w.padShort1200(raw, alLen(dcid), pn, la) }; return raw }()
	return qc.protectShortCipher(cipher, phase, dcid, pn, la, pl, key, iv, hp)
}

// Fold newly acknowledged packets ps (in order) through CUBIC.
// local
func ackCcFold[F any](cc w.Qcong, ps []w.Qsent[F], now int64) w.Qcong {
	if (ps == nil) {
		return cc
	} else {
		return ackCcFold(qcc.cubicOnAck(cc, alHead(ps), now), alTail(ps), now)
	}
}

// Retire the packets ps that the ACK ranges rs cover from SentTree (one O(log n) range cut per ACK range,
// not one delete per packet) and fold them through CUBIC, without copying QConn.
func ackFold[F any](sent w.Senttree[F], cc w.Qcong, ps []w.Qsent[F], rs []struct{ Head int64; Tail int64 }, now int64) struct{ Head w.Senttree[F]; Tail w.Qcong } {
	return struct{ Head w.Senttree[F]; Tail w.Qcong }{Head: w.snDelAcked(sent, rs), Tail: ackCcFold(cc, ps, now)}
}

// True when both receive and transmit directions of stream st are finished so it can be garbage collected.
func streamGcReady(st w.Qstream, local bool, uni bool) bool {
	return (((alTruthy(uni) && alTruthy(local)) ||
			alTruthy(w.qstreamFinDelivered(st)) ||
			(w.qstreamRxReset(st) >= 0)) &&
		((alTruthy(uni) && (!alTruthy(local))) ||
			alTruthy(w.qstreamTxReset(st)) ||
			alTruthy(w.streamTxDone(st))))
}

// Result of pulling up to max-bytes of ready stream chunks (fitting within the 4 KiB actor message slab).
type RxPull struct {
	Data string
	Rest []string
	RestLen int64
	Fin bool
}

func makeRxpull(data string, rest []string, restLen int64, fin bool) RxPull {
	return RxPull{Data: data, Rest: rest, RestLen: restLen, Fin: fin}
}

// Take leading chunks from forward-ordered xs up to max-bytes (always taking at least one chunk).
// local
func takeRxChunks(xs []string, maxB int64, got int64, acc []string) struct{ Head []string; Tail []string } {
	if (xs == nil) {
		return struct{ Head []string; Tail []string }{Head: reverse(acc), Tail: nil}
	} else {
		c := alHead(xs)
		n := alLen(c)
		if ((!(acc == nil)) && (alWrap((got + n)) > maxB)) {
			return struct{ Head []string; Tail []string }{Head: reverse(acc), Tail: xs}
		} else {
			return takeRxChunks(alTail(xs), maxB, alWrap((got + n)), alCons(c, acc))
		}
	}
}

// Pull up to max-b bytes from reversed ready queue rq (total length rlen), preserving chunk order.
func pullRxChunks(rq []string, rlen int64, finAll bool, maxB int64) RxPull {
	if (rq == nil) {
		return makeRxpull("", nil, 0, finAll)
	} else if (rlen <= maxB) {
		data := func() any { if (alTail(rq) == nil) { return alHead(rq) }; return bytesConcat(reverse(rq)) }()
		return makeRxpull(data, nil, 0, finAll)
	} else {
		fwd := reverse(rq)
		tk := takeRxChunks(fwd, maxB, 0, nil)
		taken := alHead(tk)
		rem := alTail(tk)
		data := func() any { if (alTail(taken) == nil) { return alHead(taken) }; return bytesConcat(taken) }()
		return makeRxpull(
			data,
			reverse(rem),
			alWrap((rlen - alLen(data))),
			alAnd(finAll, func() any { return (rem == nil) }),
		)
	}
}

// Stream st with its whole send side replaced in one record copy: head chunk, read position in it, forward
// (q) and reversed (rq) tail chunks, unsent byte total, next send offset, FIN requested and FIN sent.
// local
func withTx(st w.Qstream, head string, pos int64, q []string, rq []string, unsent int64, off int64, fin bool, finSent bool) w.Qstream {
	return w.makeQstream(
		w.qstreamId(st),
		head,
		pos,
		q,
		rq,
		unsent,
		off,
		fin,
		finSent,
		w.qstreamTxMax(st),
		w.qstreamTxReset(st),
		w.qstreamRxChunks(st),
		w.qstreamRxOff(st),
		w.qstreamRxReady(st),
		w.qstreamRxReadyLen(st),
		w.qstreamRxFin(st),
		w.qstreamRxHigh(st),
		w.qstreamRxMax(st),
		w.qstreamRxRead(st),
		w.qstreamRxReset(st),
		w.qstreamFinDelivered(st),
	)
}

// Append outbound data (and a latched FIN) onto st in O(1): an empty queue takes data as its head chunk, a busy
// one conses it onto the reversed tail; an empty write stores no chunk and returns st itself when FIN is unchanged.
func streamAppendTx(st w.Qstream, data string, fin bool) w.Qstream {
	n := alLen(data)
	u := w.qstreamTxUnsent(st)
	f := alOr(w.qstreamTxFin(st), func() any { return fin })
	if (n == 0) {
		if alEq(f, w.qstreamTxFin(st)) {
			return st
		} else {
			return w.qstreamWithTxFin(st, f)
		}
	} else if (u == 0) {
		return withTx(st, data, 0, nil, nil, n, w.qstreamTxOff(st), f, w.qstreamTxFinSent(st))
	} else {
		return withTx(
			st,
			w.qstreamTxHead(st),
			w.qstreamTxPos(st),
			w.qstreamTxQ(st),
			alCons(data, w.qstreamTxRq(st)),
			alWrap((u + n)),
			w.qstreamTxOff(st),
			f,
			w.qstreamTxFinSent(st),
		)
	}
}

// Abandon the send side (RFC 9000 Section 3.1 "Reset Sent"): mark st reset and drop every queued chunk.
func streamResetTx(st w.Qstream) w.Qstream {
	return w.qstreamWithTxReset(
		withTx(st, "", 0, nil, nil, 0, w.qstreamTxOff(st), w.qstreamTxFin(st), w.qstreamTxFinSent(st)),
		true,
	)
}

// Bytes taken off the front of a send queue and the queue (head, pos, q, rq) left behind.
type TxTake struct {
	Data string
	Head string
	Pos int64
	Q []string
	Rq []string
}

func makeTxtake(data string, head string, pos int64, q []string, rq []string) TxTake {
	return TxTake{Data: data, Head: head, Pos: pos, Q: q, Rq: rq}
}

// One frame payload from the reversed pieces ps (zero-copy when a single piece).
// local
func txqJoin(ps []string) string {
	if (alTail(ps) == nil) {
		return alHead(ps)
	} else {
		return bytesConcat(reverse(ps))
	}
}

// Take n > 0 bytes from pos of head on, then from q, then from rq reversed once per refill (amortized O(1) per chunk);
// pieces holds earlier parts newest first. A whole unread head passes through uncopied; an emptied queue leaves "".
// local
func txqTake(head string, pos int64, q []string, rq []string, n int64, pieces []string) TxTake {
	hl := alLen(head)
	r := alWrap((hl - pos))
	if (n < r) {
		return makeTxtake(
			txqJoin(alCons(alSub(head, pos, alWrap((pos + n))), pieces)),
			head,
			alWrap((pos + n)),
			q,
			rq,
		)
	} else {
		ps := alCons(func() any { if (pos == 0) { return head }; return alSub(head, pos, hl) }(), pieces)
		fq := func() any { if (q == nil) { return reverse(rq) }; return q }()
		frq := func() any { if (q == nil) { return nil }; return rq }()
		if (fq == nil) {
			return makeTxtake(txqJoin(ps), "", 0, nil, nil)
		} else if (n == r) {
			return makeTxtake(txqJoin(ps), alHead(fq), 0, alTail(fq), frq)
		} else {
			return txqTake(alHead(fq), 0, alTail(fq), frq, alWrap((n - r)), ps)
		}
	}
}

// Result of carving one STREAM frame payload out of a stream within room and flow credit.
type FillStep struct {
	Ok bool
	St w.Qstream
	Fl w.Qflow
	Off int64
	Data string
	Fin bool
	Used int64
	More bool
}

func makeFillstep(ok bool, st w.Qstream, fl w.Qflow, off int64, data string, fin bool, used int64, more bool) FillStep {
	return FillStep{Ok: ok, St: st, Fl: fl, Off: off, Data: data, Fin: fin, Used: used, More: more}
}

// Carve one STREAM frame out of st within room bytes and stream/connection flow credit, coalescing across
// queued chunk boundaries; FIN rides on the frame that drains the queue (or alone once it is empty).
func fillOneStream(st w.Qstream, fl w.Qflow, sid int64, room int64) FillStep {
	rem := w.qstreamTxUnsent(st)
	off := w.qstreamTxOff(st)
	hdr := alWrap((3 + alWrap((w.vlqLen(sid) + func() any { if (off > 0) { return w.vlqLen(off) }; return 0 }()))))
	credit := w.imin(alWrap((w.qstreamTxMax(st) - off)), alWrap((w.qflowPeerMaxData(fl) - w.qflowTxData(fl))))
	n := w.imax(0, w.imin(w.imin(rem, credit), alWrap((room - hdr))))
	finNow := alAnd(
		w.qstreamTxFin(st),
		func() any {
			return ((!alTruthy(w.qstreamTxFinSent(st))) && (n == rem))
		},
	)
	if (alTruthy(w.qstreamTxReset(st)) || (room < hdr) || ((n == 0) && (!alTruthy(finNow)))) {
		return makeFillstep(nil, st, fl, off, "", nil, 0, nil)
	} else {
		tk := func() any { if (n > 0) { return txqTake(w.qstreamTxHead(st), w.qstreamTxPos(st), w.qstreamTxQ(st), w.qstreamTxRq(st), n, nil) }; return makeTxtake("", "", 0, nil, nil) }()
		d := txtakeData(tk)
		m := alLen(d)
		st2 := withTx(
			st,
			txtakeHead(tk),
			txtakePos(tk),
			txtakeQ(tk),
			txtakeRq(tk),
			alWrap((rem - m)),
			alWrap((off + m)),
			w.qstreamTxFin(st),
			alOr(w.qstreamTxFinSent(st), func() any { return finNow }),
		)
		fl2 := w.qflowWithTxData(fl, alWrap((w.qflowTxData(fl) + m)))
		return makeFillstep(true, st2, fl2, off, d, finNow, alWrap((hdr + m)), w.streamSendable(st2))
	}
}

// Split a payload string into <= chunk-sz pieces so cross-actor stream sends hit the 4 KiB slab cache.
// local
func splitChunksLoop(s string, pos int64, n int64, csz int64, acc []string) []string {
	if (pos >= n) {
		return reverse(acc)
	} else {
		e := w.imin(n, alWrap((pos + csz)))
		return splitChunksLoop(s, e, n, csz, alCons(alSub(s, pos, e), acc))
	}
}

// Split s into <= csz byte slices (zero-copy single-element list when csz <= 0 or (len s) <= csz).
func splitSendChunks(s string, csz int64) []string {
	if ((csz <= 0) || (alLen(s) <= csz)) {
		return []any{s}
	} else {
		return splitChunksLoop(s, 0, alLen(s), csz, nil)
	}
}

// Compute PTO deadline for space i given latest in-flight send time ls and congestion state cc, or -1.
func ptoDeadlineVal(ls int64, hasTx bool, cc w.Qcong, i int64) int64 {
	if ((ls < 0) || (!alTruthy(hasTx))) {
		return -1
	} else {
		return w.fxSatAdd(
			ls,
			w.fxSatMulPos(w.ptoPeriod(cc, i), alWrap(alShl(1, w.imin(10, w.imax(0, w.qcongPtoCount(cc)))))),
		)
	}
}

// Partition a batch of UDP datagrams into <= 3400 B sublists so every actor message hits the 4 KiB slab cache.
// local
func chunkDgramsLoop(ds []struct{ Head string; Tail struct{ Head string; Tail []int64 } }, bytes int64, cur []struct{ Head string; Tail struct{ Head string; Tail []int64 } }, out [][]struct{ Head string; Tail struct{ Head string; Tail []int64 } }) [][]struct{ Head string; Tail struct{ Head string; Tail []int64 } } {
	if (ds == nil) {
		return reverse(func() any { if (cur == nil) { return out }; return alCons(reverse(cur), out) }())
	} else {
		it := alHead(ds)
		sz := alWrap((alLen(alHead(it)) + 96))
		if ((!(cur == nil)) && (alWrap((bytes + sz)) > 3400)) {
			return chunkDgramsLoop(alTail(ds), sz, []any{it}, alCons(reverse(cur), out))
		} else {
			return chunkDgramsLoop(alTail(ds), alWrap((bytes + sz)), alCons(it, cur), out)
		}
	}
}

// Partition ds into <= 3400 B arrival-order sublists for lock-free 4 KiB actor mailbox delivery.
func chunkDgrams(ds []struct{ Head string; Tail struct{ Head string; Tail []int64 } }) [][]struct{ Head string; Tail struct{ Head string; Tail []int64 } } {
	return chunkDgramsLoop(ds, 0, nil, nil)
}

// Receive a batch of UDP datagrams via UDP_GRO recvmsg (with small-packet drain) or recvmmsg(2).
// !caps: !io
func recvDgramBatch(fd int64, gro bool) []struct{ Head string; Tail struct{ Head string; Tail []int64 } } {
	b0 := func() any { if alTruthy(gro) { return net.acrUdpRecvGro(fd, 65535, 100) }; return net.udpRecvBatch(fd, 2048, 24, 100) }()
	if (alTruthy(gro) && (!(b0 == nil)) && (alTail(b0) == nil) && (alLen(alHead(alHead(b0))) < 400)) {
		return groDrain(fd, 7, b0)
	} else {
		return b0
	}
}

// Kill a monitored socket reader and wait for its :DOWN notice, retrying up to tries times (2 s each).
// !caps: (!io !actors)
func stopReaderGeneric[M any](rd AlPid[M], tries int64) bool {
	if (tries <= 0) {
		return nil
	} else {
		sup.exitActor(rd, alSym("kill"))
		__xar_msg := alRecvTimeout(2000) // recv-match
		if __xar_msg == nil {
			return stopReaderGeneric(rd, alWrap((tries - 1)))
		} else {
			__xar_m := alAt(__xar_msg, 1)
			if (alIsPair(__xar_m) &&
				(alHead(__xar_m) == alSym("down")) &&
				(alIsPair(alTail(__xar_m)) &&
					(alIsPair(alTail(alTail(__xar_m))) && (alTail(alTail(alTail(__xar_m))) == nil)))) {
				p := alHead(alTail(__xar_m))
				_ = p
				if alEqual(p, rd) {
					return true
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Close fd only after the reader actor's exit is confirmed by :DOWN.
// !caps: (!io !actors)
func closeAfterReaderGeneric[M any](rd AlPid[M], fd int64) bool {
	if alTruthy(stopReaderGeneric(rd, 10)) {
		net.acrUdpClose(fd)
		return true
	} else {
		panic("non-exhaustive")
	}
}

// Force-kill every actor in ps.
// !caps: !actors
func killAllGeneric[M any](ps []AlPid[M]) bool {
	if (ps == nil) {
		return true
	} else {
		sup.exitActor(alHead(ps), alSym("kill"))
		return killAllGeneric(alTail(ps))
	}
}

// Send msg once to every distinct pid in ps.
// !caps: !actors
func closeAllGeneric[M any](ps []AlPid[M], seen []AlPid[M], msg M) bool {
	if (ps == nil) {
		return true
	} else if alTruthy(member(alHead(ps), seen)) {
		return closeAllGeneric(alTail(ps), seen, msg)
	} else {
		send(alHead(ps), msg)
		return closeAllGeneric(alTail(ps), alCons(alHead(ps), seen), msg)
	}
}

// Compute safe 1-RTT frame room from local max-dgram (default 1200) and peer max_udp_payload_size.
func appFrameRoom(maxDgram int64, peerMaxUdp int64) int64 {
	lim := w.imin(maxDgram, peerMaxUdp)
	if (lim <= 1200) {
		return 1140
	} else {
		return w.imax(1140, alWrap((lim - 48)))
	}
}

// Convert idle-ms to nanoseconds, clamped to [0, 57646075230] ms (~1.8 yr) so 61-bit ns math never wraps.
// local
func idleTimeoutNs(idleMs int64) int64 {
	return alWrap((w.imax(0, w.imin(idleMs, 57646075230)) * 1000000))
}

// Compute earliest connection timer deadline across calls, close, handshake, idle, PTO, and loss.
func kuNextDeadline(state int64, client bool, calls int64, crd int64, linger int64, born int64, hsTmo int64, lastRx int64, idleMs int64, pto int64, l0 int64, l1 int64, l2 int64) int64 {
	if (state >= 2) {
		return w.dlMin(calls, linger)
	} else {
		return w.dlMin(
			w.dlMin(calls, crd),
			w.dlMin(
				func() any { if (alTruthy(client) || (!(state == 0))) { return -1 }; return w.fxSatAdd(born, w.imax(0, hsTmo)) }(),
				w.dlMin(w.fxSatAdd(lastRx, idleTimeoutNs(idleMs)), w.dlMin(pto, w.dlMin(l0, w.dlMin(l1, l2)))),
			),
		)
	}
}

// Highest space with send keys, preferring 1-RTT for application closes.
func closeSpaceIdx(k0 bool, k1 bool, k2 bool, state int64) int64 {
	if alTruthy(k2) {
		if (state == 1) {
			return 2
		} else if alTruthy(k1) {
			return 1
		} else {
			return 2
		}
	} else if alTruthy(k1) {
		return 1
	} else if alTruthy(k0) {
		return 0
	} else {
		return -1
	}
}

// Build a padded migration probe packet for candidate path p1 if anti-amplification budget permits.
func migFinishProbe(p1 qcc.Qpath, cipher int64, phase int64, dcid string, pn int64, la int64, raw string, key string, iv string, hp string) struct{ Head qcc.Qpath; Tail bool } {
	ppkt := migBuildProbe(cipher, phase, dcid, pn, la, raw, key, iv, hp, qcc.pathAmpOk(p1, 1200))
	ok := qcc.pathAmpOk(p1, alLen(ppkt))
	return struct{ Head qcc.Qpath; Tail bool }{Head: func() any { if alTruthy(ok) { return qcc.qpathWithProbe(qcc.pathAddTx(p1, alLen(ppkt)), ppkt) }; return p1 }(), Tail: ok}
}

// Protect a single packet in space i (0 Initial, 1 Handshake, 2 1-RTT) with optional path padding.
func protectSpacePkt(i int64, cipher int64, phase int64, dcid string, scid string, pn int64, la int64, raw string, key string, iv string, hp string, padPath bool) string {
	payload := func() any {
		if (i == 0) {
			return w.padMin(raw, 1162)
		} else if ((i == 2) && alTruthy(padPath)) {
			return w.padShort1200(raw, alLen(dcid), pn, la)
		} else {
			return raw
		}
	}()
	if (i < 0) {
		return ""
	} else if (i == 2) {
		return qc.protectShortCipher(cipher, phase, dcid, pn, la, payload, key, iv, hp)
	} else {
		return qc.protectLongCipher(
			qc.quicSuiteForKey(cipher, key),
			func() any { if (i == 0) { return 0 }; return 2 }(),
			dcid,
			scid,
			"",
			pn,
			la,
			payload,
			key,
			iv,
			hp,
		)
	}
}

// Bind an ephemeral local UDP socket matching the address family of peer ip.
// !caps: !io
func bindAnyUdp(ip string) *struct{ Head int64; Tail int64 } {
	return net.acrUdpBindOpt(
		func() any { if (bytesFindByte(ip, 0, 58) >= 0) { return "::" }; return "0.0.0.0" }(),
		0,
	)
}

// RFC 9001 Section 5.2 Initial secrets (client . server) for the client's original DCID.
func initialSecretsRaw(odcid string) struct{ Head string; Tail string } {
	init := tls.hkdfExtract(w.hexc("38762cf7f55934b34d179ae6a4c80cadccbb7f0a"), odcid)
	return struct{ Head string; Tail string }{Head: tls.hkdfExpandLabel(init, "client in", "", 32), Tail: tls.hkdfExpandLabel(init, "server in", "", 32)}
}

// True when a connection has hit its idle timeout or unestablished server handshake timeout.
func connIdleExpired(now int64, lastRx int64, idleMs int64, client bool, state int64, born int64, hsTmo int64) bool {
	return ((alWrap((now - lastRx)) >= idleTimeoutNs(idleMs)) ||
		((!alTruthy(client)) && (state == 0) && (alWrap((now - born)) >= hsTmo)))
}

// Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
// local
// !caps: !actors
func __acr_rt_pid_alive[M any](p AlPid[M]) bool {
	_s := self()
	if alEq(p, _s) {
		return true
	} else {
		return pidp(p)
	}
}

// Return t iff local actor p is still alive (zero leaked monitors).
// !caps: !actors
func pidAliveP[M any](p AlPid[M]) bool {
	return __acr_rt_pid_alive(p)
}

