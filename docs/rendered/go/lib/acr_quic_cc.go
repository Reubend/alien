// [Alien pure view (go) | 36 fns, 4 structs | 0 effectful]
package acr_quic_cc

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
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
func alList(xs ...any) []any { return xs }

// module acr_quic_cc

// export: qpath, make-qpath, qpath-ip, qpath-port, qpath-challenge, qpath-rx, qpath-tx, qpath-sent-ns, qpath-probe, qpath-secret, qpath-seq, qpath-with-rx, qpath-with-tx, qpath-with-probe, qpath-with-seq, empty-path, path-clear, path-next-token, path-record-client-chal, path-start-probe, path-amp-ok, path-add-rx, path-add-tx, qpeercid, make-qpeercid, qpeercid-seq, qpeercid-cid, qpeercid-tok, qlocalcid, make-qlocalcid, qlocalcid-seq, qlocalcid-cid, qcids, make-qcids, qcids-active-seq, qcids-retire-hi, qcids-peer, qcids-local, qcids-local-max, qcids-ep-reg, qcids-ep-unreg, cids-init, cids-has-local, cids-local-list, cids-issue-local, cids-retire-local, cids-clear-ep, cids-on-peer-new, cids-pop-peer, icbrt, cubic-k-ms, cubic-w-cubic, cubic-new-cong, cubic-on-path-change, cubic-rtt-update, cubic-on-ack, cubic-on-loss, cubic-burst-cap

// import acr_quic_wire as w

// Candidate peer address awaiting PATH_CHALLENGE / PATH_RESPONSE validation (ip "" = none),
// plus per-connection 32-byte CSPRNG secret and monotonic counter for unpredictable tokens.
type QPath struct {
	Ip string
	Port int64
	Challenge string
	Rx int64
	Tx int64
	SentNs int64
	Probe string
	Secret string
	Seq int64
}

func makeQpath(ip string, port int64, challenge string, rx int64, tx int64, sentNs int64, probe string, secret string, seq int64) QPath {
	return QPath{Ip: ip, Port: port, Challenge: challenge, Rx: rx, Tx: tx, SentNs: sentNs, Probe: probe, Secret: secret, Seq: seq}
}

// Empty path state carrying the connection's 32-byte CSPRNG path secret.
func emptyPath(secret string) QPath {
	return makeQpath("", 0, "", 0, 0, 0, "", secret, 0)
}

// Clear the active candidate path while preserving the connection's CSPRNG secret and counter.
func pathClear(p QPath) QPath {
	return makeQpath("", 0, "", 0, 0, 0, "", qpathSecret(p), qpathSeq(p))
}

// Derive an unpredictable 8-byte PATH_CHALLENGE token via sha256(secret || counter || ip || port)
// and increment the monotonic per-connection counter (RFC 9000 Section 8.2.1).
func pathNextToken(p QPath, ip string, port int64) struct{ Head QPath; Tail string } {
	n := alWrap((qpathSeq(p) + 1))
	cnt := alCat(w.be32(alShr(n, 32)), w.be32(n))
	tok := alSub(sha256(alCat(qpathSecret(p), cnt, ip, ":", alStr(port))), 0, 8)
	return struct{ Head QPath; Tail string }{Head: qpathWithSeq(p, n), Tail: tok}
}

// Record a client-initiated PATH_CHALLENGE token awaiting matching PATH_RESPONSE (RFC 9000 Section 9.2).
func pathRecordClientChal(p QPath, tok string, now int64) QPath {
	return makeQpath("", 0, tok, 0, 0, now, "", qpathSecret(p), qpathSeq(p))
}

// Start or continue probing candidate path (ip, port): reuse challenge on same candidate, else mint fresh token.
func pathStartProbe(p QPath, ip string, port int64, rx int64, now int64) QPath {
	if (alEqual(ip, qpathIp(p)) && (port == qpathPort(p)) && (alLen(qpathChallenge(p)) > 0)) {
		return pathAddRx(p, rx)
	} else {
		nt := pathNextToken(p, ip, port)
		return makeQpath(ip, port, alTail(nt), rx, 0, now, "", qpathSecret(alHead(nt)), qpathSeq(alHead(nt)))
	}
}

// True when sending n bytes to the unvalidated candidate path respects the 3x anti-amplification limit.
func pathAmpOk(p QPath, n int64) bool {
	return ((n >= 0) && (w.fxSatAdd(w.imax(0, qpathTx(p)), n) <= w.fxSatMulPos(3, w.imax(0, qpathRx(p)))))
}

// Credit n received bytes on the candidate path (clamped non-negative, saturating at 2^60 - 1).
func pathAddRx(p QPath, n int64) QPath {
	return qpathWithRx(p, w.fxSatAdd(w.imax(0, qpathRx(p)), w.imax(0, n)))
}

// Debit n transmitted bytes on the candidate path (clamped non-negative, saturating at 2^60 - 1).
func pathAddTx(p QPath, n int64) QPath {
	return qpathWithTx(p, w.fxSatAdd(w.imax(0, qpathTx(p)), w.imax(0, n)))
}

// Binary search for floor(cbrt(n)) over [lo, hi] with hi <= 1048575 so mid^3 stays below 2^60.
// local
func icbrtLoop(n int64, lo int64, hi int64) int64 {
	if (lo > hi) {
		return hi
	} else {
		mid := alShr(alWrap((lo + hi)), 1)
		cube := alWrap((alWrap((mid * mid)) * mid))
		if (cube == n) {
			return mid
		} else if (cube < n) {
			return icbrtLoop(n, alWrap((mid + 1)), hi)
		} else {
			return icbrtLoop(n, lo, alWrap((mid - 1)))
		}
	}
}

// Exact integer floor cube root for non-negative fixnums.
func icbrt(n int64) int64 {
	if (n <= 0) {
		return 0
	} else if (n <= 1) {
		return 1
	} else {
		return icbrtLoop(n, 1, w.imin(n, 1048575))
	}
}

// RFC 9438 Section 4.1 inflection time K in milliseconds: cbrt((W_max / SMSS) * (1 - beta) / C) * 1000
// = cbrt(W_max * 625000) for SMSS = 1200, beta = 0.7, C = 0.4.
func cubicKMs(wMax int64) int64 {
	if (wMax <= 0) {
		return 0
	} else {
		return icbrt(alWrap((w.imin(wMax, 1000000000) * 625000)))
	}
}

// RFC 9438 Section 4.1 W_cubic(t) in bytes at elapsed time t-ms (ms) for origin w-max and K = k-ms.
// W_cubic(t) = W_max + 0.4 * 1200 * ((t - K) / 1000)^3 = W_max + (480 * (t - K)^3) / 10^9.
func cubicWCubic(wMax int64, kMs int64, tMs int64) int64 {
	raw := w.fxSatSub(tMs, kMs)
	d := w.imax(-100000, w.imin(100000, raw))
	delta := func() any { if ((d >= -10000) && (d <= 10000)) { return alWrap(alDiv(alWrap((alWrap((alWrap((d * d)) * d)) * 480)), 1000000000)) }; return alWrap(alDiv(alWrap((alWrap((alWrap(alDiv(alWrap((d * d)), 1000)) * d)) * 480)), 1000000)) }()
	return w.imax(2400, w.fxSatAdd(wMax, delta))
}

// Fresh RFC 9438 CUBIC congestion state (10-packet initial window = 12000 B, 333 ms initial SRTT).
func cubicNewCong() w.Qcong {
	return w.makeQcong(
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
		0,
	)
}

// RFC 9000 Section 9.4: reset congestion controller and RTT estimator when peer IP changes;
// preserve state across port-only NAT rebinding.
func cubicOnPathChange(cc w.Qcong, oldIp string, newIp string) w.Qcong {
	if alEqual(oldIp, newIp) {
		return cc
	} else {
		return cubicNewCong()
	}
}

// Update RFC 9002 RTT estimates and HyStart++ (RFC 9406) slow-start delay detector.
func cubicRttUpdate(cc w.Qcong, sample int64) w.Qcong {
	s := w.imax(sample, 1000)
	cc1 := w.rttUpdate(cc, s)
	mr0 := w.qcongMinRtt(cc1)
	mr := func() any { if ((mr0 <= 0) || (s < mr0)) { return s }; return mr0 }()
	cc2 := w.qcongWithMinRtt(cc1, mr)
	if ((w.qcongCwnd(cc2) >= w.qcongSsthresh(cc2)) || (w.qcongCwnd(cc2) < 19200)) {
		return cc2
	} else {
		cm0 := w.qcongCurrRttMin(cc2)
		cm := func() any { if ((cm0 <= 0) || (s < cm0)) { return s }; return cm0 }()
		n := alWrap((w.qcongRttSamples(cc2) + 1))
		if (n < 8) {
			return w.qcongWithRttSamples(w.qcongWithCurrRttMin(cc2, cm), n)
		} else {
			thresh := w.imax(4000000, w.imin(16000000, alWrap(alDiv(mr, 8))))
			spike := (cm >= w.fxSatAdd(mr, thresh))
			css := w.qcongCssRounds(cc2)
			cc3 := w.qcongWithRttSamples(w.qcongWithCurrRttMin(cc2, 0), 0)
			if (alTruthy(spike) && (css == 0)) {
				return w.qcongWithCssRounds(cc3, 5)
			} else if (alTruthy(spike) && (css == 1)) {
				return w.qcongWithCssRounds(w.qcongWithSsthresh(cc3, w.qcongCwnd(cc3)), 0)
			} else if (css > 0) {
				return w.qcongWithCssRounds(cc3, alWrap((css - 1)))
			} else {
				return cc3
			}
		}
	}
}

// Overflow-free floor((acked * 10800) / (17 * cw-safe)) for Reno-friendly W_est increment.
// local
func cubicWestInc(acked int64, cwSafe int64) int64 {
	if ((acked <= 100000000000000) && (cwSafe <= 67818912035696880)) {
		return alWrap(alDiv(alWrap((acked * 10800)), alWrap((17 * cwSafe))))
	} else {
		return alWrap(alDiv(w.fxSatMulPos(alWrap(alDiv(acked, 17)), 10800), cwSafe))
	}
}

// Overflow-free floor((diff * acked) / cw-safe) with diff > 0, acked >= 0, cw-safe >= 1200.
// local
func cubicScaleDiv(diff int64, acked int64, cwSafe int64) int64 {
	if (acked <= 0) {
		return 0
	} else if (diff <= alWrap(alDiv(1152921504606846975, acked))) {
		return alWrap(alDiv(alWrap((diff * acked)), cwSafe))
	} else if (acked >= cwSafe) {
		return w.fxSatAdd(
			w.fxSatMulPos(alWrap(alDiv(acked, cwSafe)), diff),
			alWrap(alDiv(w.fxSatMulPos(alMod(acked, cwSafe), alShr(diff, 30)), w.imax(1, alShr(cwSafe, 30)))),
		)
	} else {
		return alWrap(alDiv(w.fxSatMulPos(alShr(diff, 30), acked), w.imax(1, alShr(cwSafe, 30))))
	}
}

// Exact overflow-free floor((cw * num) / den) for small positive den (10 or 20) up to 2^60 - 1.
// local
func cubicMulRatio(cw int64, num int64, den int64) int64 {
	c := w.imax(0, cw)
	return alWrap((alWrap((alWrap(alDiv(c, den)) * num)) + alWrap(alDiv(alWrap((alMod(c, den) * num)), den))))
}

// CUBIC congestion avoidance step on one acknowledged packet of size acked at timestamp now (ns).
// local
func cubicCaAck(cc w.Qcong, acked int64, now int64) w.Qcong {
	cw := w.imax(0, w.qcongCwnd(cc))
	ap := w.imax(0, acked)
	ep0 := w.qcongEpochStart(cc)
	cc1 := func() any {
		if (ep0 > 0) {
			return cc
		} else {
			wm := w.qcongWMax(cc)
			orig := func() any { if (cw < wm) { return wm }; return cw }()
			kms := func() any { if (cw < wm) { return cubicKMs(wm) }; return 0 }()
			return w.qcongWithWEst(
				w.qcongWithKMs(w.qcongWithOriginPoint(w.qcongWithEpochStart(cc, w.imax(1, now)), orig), kms),
				cw,
			)
		}
	}()
	tMs := w.imax(0, alWrap(alDiv(w.fxSatSub(now, w.qcongEpochStart(cc1)), 1000000)))
	rttMs := w.imax(1, alWrap(alDiv(w.imax(0, w.qcongSrtt(cc1)), 1000000)))
	wt := cubicWCubic(w.qcongOriginPoint(cc1), w.qcongKMs(cc1), w.fxSatAdd(tMs, rttMs))
	cwSafe := w.imax(1200, cw)
	west := w.fxSatAdd(w.qcongWEst(cc1), w.imax(1, cubicWestInc(ap, cwSafe)))
	cap15 := w.fxSatAdd(cw, alWrap(alDiv(cw, 2)))
	target := w.imin(cap15, w.imax(wt, west))
	inc := func() any {
		if (target > cw) {
			return w.imax(1, cubicScaleDiv(alWrap((target - cw)), ap, cwSafe))
		} else {
			return w.imax(
				1,
				func() any { if (ap <= alWrap(alDiv(1152921504606846975, 12))) { return alWrap(alDiv(alWrap((ap * 12)), cwSafe)) }; return w.fxSatMulPos(12, alWrap(alDiv(ap, cwSafe))) }(),
			)
		}
	}()
	return w.qcongWithWEst(w.qcongWithCwnd(cc1, w.fxSatAdd(cw, inc)), west)
}

// RFC 9438 CUBIC window growth for one acknowledged packet at timestamp now (ns).
func cubicOnAck[F any](cc w.Qcong, p w.Qsent[F], now int64) w.Qcong {
	sz := w.imax(0, w.qsentSize(p))
	bif := w.qcongWithBif(cc, w.imax(0, w.fxSatSub(w.qcongBif(cc), sz)))
	if (w.qsentTime(p) <= w.qcongRecovery(cc)) {
		return bif
	} else if (w.qcongCwnd(cc) < w.qcongSsthresh(cc)) {
		grow := func() any { if (w.qcongCssRounds(cc) > 0) { return w.imax(1, alShr(sz, 2)) }; return sz }()
		return w.qcongWithCwnd(bif, w.fxSatAdd(w.imax(0, w.qcongCwnd(cc)), grow))
	} else {
		return cubicCaAck(bif, sz, now)
	}
}

// RFC 9438 Section 4.6/4.7 CUBIC congestion event: multiplicative decrease beta = 0.7 with fast convergence.
func cubicOnLoss(cc w.Qcong, sentTime int64, now int64) w.Qcong {
	if (sentTime <= w.qcongRecovery(cc)) {
		return cc
	} else {
		cw := w.imax(0, w.qcongCwnd(cc))
		wlast := w.qcongWLastMax(cc)
		wmax := func() any { if (cw < wlast) { return cubicMulRatio(cw, 17, 20) }; return cw }()
		ncw := w.imax(2400, cubicMulRatio(cw, 7, 10))
		return w.qcongWithCssRounds(
			w.qcongWithEpochStart(
				w.qcongWithWLastMax(
					w.qcongWithWMax(
						w.qcongWithCwnd(w.qcongWithSsthresh(w.qcongWithRecovery(cc, now), ncw), ncw),
						wmax,
					),
					cw,
				),
				0,
			),
			0,
		)
	}
}

// Paced burst cap (in packets) for a single 1-RTT flush based on available congestion window.
func cubicBurstCap(cc w.Qcong) int64 {
	if (w.qcongProbes(cc) > 0) {
		return 2
	} else {
		avail := w.imax(0, w.fxSatSub(w.qcongCwnd(cc), w.qcongBif(cc)))
		if (avail >= 38400) {
			return 32
		} else {
			return w.imax(1, alWrap(alDiv(alWrap((avail + 1199)), 1200)))
		}
	}
}

// One spare peer-issued Connection ID received via NEW_CONNECTION_ID.
type QPeerCid struct {
	Seq int64
	Cid string
	Tok string
}

func makeQpeercid(seq int64, cid string, tok string) QPeerCid {
	return QPeerCid{Seq: seq, Cid: cid, Tok: tok}
}

// One active locally issued Connection ID (seq 0 is initial scid; seq >= 1 issued via NEW_CONNECTION_ID).
type QLocalCid struct {
	Seq int64
	Cid string
}

func makeQlocalcid(seq int64, cid string) QLocalCid {
	return QLocalCid{Seq: seq, Cid: cid}
}

// Per-connection CID pool tracking active peer DCID seq, retire_prior_to watermark, bounded spare peer
// CIDs (max 8), active local SCIDs and pending endpoint routing table updates.
type QCids struct {
	ActiveSeq int64
	RetireHi int64
	Peer []QPeerCid
	Local []QLocalCid
	LocalMax int64
	EpReg []string
	EpUnreg []string
}

func makeQcids(activeSeq int64, retireHi int64, peer []QPeerCid, local []QLocalCid, localMax int64, epReg []string, epUnreg []string) QCids {
	return QCids{ActiveSeq: activeSeq, RetireHi: retireHi, Peer: peer, Local: local, LocalMax: localMax, EpReg: epReg, EpUnreg: epUnreg}
}

// Initial CID pool seeded with the connection's initial local SCID at sequence number 0.
func cidsInit(scid string) QCids {
	return makeQcids(0, 0, nil, []any{makeQlocalcid(0, scid)}, 0, nil, nil)
}

// True when cid matches any currently active local CID in xs.
// local
func localHasLoop(xs []QLocalCid, cid string) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(qlocalcidCid(alHead(xs)), cid) {
		return true
	} else {
		return localHasLoop(alTail(xs), cid)
	}
}

// True when cid is an active local Connection ID for this connection.
func cidsHasLocal(cs QCids, cid string) bool {
	return localHasLoop(qcidsLocal(cs), cid)
}

// Extract the raw byte strings of all active local CIDs.
// local
func localCidsLoop(xs []QLocalCid, acc []string) []string {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return localCidsLoop(alTail(xs), alCons(qlocalcidCid(alHead(xs)), acc))
	}
}

// List of all active local CID strings (for endpoint cleanup on close).
func cidsLocalList(cs QCids) []string {
	return localCidsLoop(qcidsLocal(cs), nil)
}

// Mint rem fresh 8-byte CSPRNG-derived local CIDs and 16-byte stateless reset tokens starting at seq.
// local
func issueLocalLoop(secret string, seq int64, rem int64, loc []QLocalCid, reg []string, out []struct{ Head int64; Tail struct{ Head string; Tail string } }) struct{ Head []QLocalCid; Tail struct{ Head []string; Tail []struct{ Head int64; Tail struct{ Head string; Tail string } } } } {
	if (rem <= 0) {
		return struct{ Head []QLocalCid; Tail struct{ Head []string; Tail []struct{ Head int64; Tail struct{ Head string; Tail string } } } }{Head: loc, Tail: alCons(reg, reverse(out))}
	} else {
		cid := alSub(sha256(alCat(secret, "cid-id:", alStr(seq))), 0, 8)
		tok := alSub(sha256(alCat(secret, "cid-rst:", alStr(seq))), 0, 16)
		return issueLocalLoop(
			secret,
			alWrap((seq + 1)),
			alWrap((rem - 1)),
			append(loc, []any{makeQlocalcid(seq, cid)}),
			alCons(cid, reg),
			alCons(alCons(seq, alCons(cid, tok)), out),
		)
	}
}

// Issue count spare local CIDs, recording them in local and ep-reg and returning (cs . ((seq . (cid . tok)) ...)).
func cidsIssueLocal(cs QCids, secret string, count int64) struct{ Head QCids; Tail []struct{ Head int64; Tail struct{ Head string; Tail string } } } {
	if (count <= 0) {
		return struct{ Head QCids; Tail []struct{ Head int64; Tail struct{ Head string; Tail string } } }{Head: cs, Tail: nil}
	} else {
		start := alWrap((qcidsLocalMax(cs) + 1))
		r := issueLocalLoop(secret, start, count, qcidsLocal(cs), qcidsEpReg(cs), nil)
		cs1 := makeQcids(
			qcidsActiveSeq(cs),
			qcidsRetireHi(cs),
			qcidsPeer(cs),
			alHead(r),
			alWrap((qcidsLocalMax(cs) + count)),
			alHead(alTail(r)),
			qcidsEpUnreg(cs),
		)
		return struct{ Head QCids; Tail []struct{ Head int64; Tail struct{ Head string; Tail string } } }{Head: cs1, Tail: alTail(alTail(r))}
	}
}

// Remove local CID with sequence number seq, returning (remaining-reversed . retired-cid-or-empty).
// local
func dropLocalSeq(xs []QLocalCid, seq int64, acc []QLocalCid, found string) struct{ Head []QLocalCid; Tail string } {
	if (xs == nil) {
		return struct{ Head []QLocalCid; Tail string }{Head: reverse(acc), Tail: found}
	} else if (qlocalcidSeq(alHead(xs)) == seq) {
		return dropLocalSeq(alTail(xs), seq, acc, qlocalcidCid(alHead(xs)))
	} else {
		return dropLocalSeq(alTail(xs), seq, alCons(alHead(xs), acc), found)
	}
}

// Handle RETIRE_CONNECTION_ID(seq): status 1 = PROTOCOL_VIOLATION (unknown seq), 0 = ok (unregisters retired CID).
func cidsRetireLocal(cs QCids, seq int64) struct{ Head QCids; Tail int64 } {
	if ((seq < 0) || (seq > qcidsLocalMax(cs))) {
		return struct{ Head QCids; Tail int64 }{Head: cs, Tail: 1}
	} else if (alLen(qcidsLocal(cs)) <= 1) {
		return struct{ Head QCids; Tail int64 }{Head: cs, Tail: 0}
	} else {
		r := dropLocalSeq(qcidsLocal(cs), seq, nil, "")
		rcid := alTail(r)
		if (alLen(rcid) == 0) {
			return struct{ Head QCids; Tail int64 }{Head: cs, Tail: 0}
		} else {
			return struct{ Head QCids; Tail int64 }{Head: makeQcids(
				qcidsActiveSeq(cs),
				qcidsRetireHi(cs),
				qcidsPeer(cs),
				alHead(r),
				qcidsLocalMax(cs),
				qcidsEpReg(cs),
				alCons(rcid, qcidsEpUnreg(cs)),
			), Tail: 0}
		}
	}
}

// Clear pending endpoint registration/unregistration queues after flushing them to the endpoint actor.
func cidsClearEp(cs QCids) QCids {
	return makeQcids(
		qcidsActiveSeq(cs),
		qcidsRetireHi(cs),
		qcidsPeer(cs),
		qcidsLocal(cs),
		qcidsLocalMax(cs),
		nil,
		nil,
	)
}

// True when peer CID sequence number seq is already stored in xs.
// local
func peerHasSeq(xs []QPeerCid, seq int64) bool {
	if (xs == nil) {
		return nil
	} else if (qpeercidSeq(alHead(xs)) == seq) {
		return true
	} else {
		return peerHasSeq(alTail(xs), seq)
	}
}

// Drop peer CIDs with seq < rhi, returning (kept . retired-seqs).
// local
func peerRetireBelow(xs []QPeerCid, rhi int64, kept []QPeerCid, rseqs []int64) struct{ Head []QPeerCid; Tail []int64 } {
	if (xs == nil) {
		return struct{ Head []QPeerCid; Tail []int64 }{Head: reverse(kept), Tail: reverse(rseqs)}
	} else {
		e := alHead(xs)
		if (qpeercidSeq(e) < rhi) {
			return peerRetireBelow(alTail(xs), rhi, kept, alCons(qpeercidSeq(e), rseqs))
		} else {
			return peerRetireBelow(alTail(xs), rhi, alCons(e, kept), rseqs)
		}
	}
}

// Record a validated peer NEW_CONNECTION_ID(seq, ret, cid, tok), enforcing retire_prior_to and 8-entry cap.
// Sequence numbers already below the prior retire_prior_to watermark are ignored (no duplicate retires).
// Returns (updated-cs . (active-dcid . retire-seqs-to-send)).
func cidsOnPeerNew(cs QCids, curDcid string, seq int64, ret int64, cid string, tok string) struct{ Head QCids; Tail struct{ Head string; Tail []int64 } } {
	oldRhi := qcidsRetireHi(cs)
	rhi := w.imax(oldRhi, ret)
	aseq := qcidsActiveSeq(cs)
	if (seq < oldRhi) {
		return struct{ Head QCids; Tail struct{ Head string; Tail []int64 } }{Head: cs, Tail: alCons(curDcid, nil)}
	} else if (seq < rhi) {
		return struct{ Head QCids; Tail struct{ Head string; Tail []int64 } }{Head: cs, Tail: alCons(curDcid, func() any { if (seq == aseq) { return nil }; return []any{seq} }())}
	} else {
		pr := peerRetireBelow(qcidsPeer(cs), rhi, nil, nil)
		kept := alHead(pr)
		rseqs := alTail(pr)
		add := ((!(seq == aseq)) && (!(alTruthy(peerHasSeq(kept, seq)))) && (alLen(kept) < 8))
		kept2 := func() any { if alTruthy(add) { return append(kept, []any{makeQpeercid(seq, cid, tok)}) }; return kept }()
		if ((aseq < rhi) && (!(kept2 == nil))) {
			nxt := alHead(kept2)
			return struct{ Head QCids; Tail struct{ Head string; Tail []int64 } }{Head: makeQcids(
				qpeercidSeq(nxt),
				rhi,
				alTail(kept2),
				qcidsLocal(cs),
				qcidsLocalMax(cs),
				qcidsEpReg(cs),
				qcidsEpUnreg(cs),
			), Tail: alCons(qpeercidCid(nxt), alCons(aseq, rseqs))}
		} else {
			return struct{ Head QCids; Tail struct{ Head string; Tail []int64 } }{Head: makeQcids(aseq, rhi, kept2, qcidsLocal(cs), qcidsLocalMax(cs), qcidsEpReg(cs), qcidsEpUnreg(cs)), Tail: alCons(curDcid, rseqs)}
		}
	}
}

// Pop the next unused spare peer CID for active migration (RFC 9000 Section 9.5), returning
// (updated-cs . (old-active-seq . new-dcid)), or nil when no unused peer CID is available.
func cidsPopPeer(cs QCids) *struct{ Head QCids; Tail struct{ Head int64; Tail string } } {
	ps := qcidsPeer(cs)
	if (ps == nil) {
		return nil
	} else {
		nxt := alHead(ps)
		oldSeq := qcidsActiveSeq(cs)
		cs1 := makeQcids(
			qpeercidSeq(nxt),
			qcidsRetireHi(cs),
			alTail(ps),
			qcidsLocal(cs),
			qcidsLocalMax(cs),
			qcidsEpReg(cs),
			qcidsEpUnreg(cs),
		)
		return alCons(cs1, alCons(oldSeq, qpeercidCid(nxt)))
	}
}

