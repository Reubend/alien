// [Alien pure view (go) | 25 fns, 0 structs | 0 effectful]
package acr_quic_sansio

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// module acr_quic_sansio

// export: acr-quic-sansio-init-ctx, acr-quic-sansio-port, acr-quic-sansio-discard-hs-keys!, acr-quic-sansio-ku-retire-prev!, acr-quic-sansio-slots-live-p, acr-quic-sansio-epoch-keys-open, acr-quic-sansio-epoch-keys-live-p, acr-quic-sansio-epoch-seal-1rtt, acr-quic-sansio-epoch-open-1rtt, acr-quic-sansio-epoch-hp-mask, acr-quic-sansio-epoch-protect-1rtt-into, acr-quic-sansio-epoch-unprotect-1rtt-into, acr-quic-sansio-epoch-unprotect-1rtt-into!, acr-quic-sansio-epoch-keys-wipe!, acr-quic-sansio-build-server-flight, acr-quic-sansio-srv-seal-1rtt, acr-quic-sansio-srv-open-1rtt, acr-quic-sansio-srv-ku-advance!

// import result as res

// import os_net_quic_access as qa

// import os_net_quic_v1 as qv1

// import acr_quic_sansio_core as core

// Convert os_net_quic_v1 QuicCryptoCtx into core QsoCtx.
// local
func toCoreCtx(cr qv1.Quiccryptoctx) core.Qsoctx {
	return core.makeQsoctx(
		qv1.quiccryptoctxSessionId(cr),
		qv1.quiccryptoctxGen(cr),
		qv1.quiccryptoctxSuiteId(cr),
		qv1.quiccryptoctxAeadLimit(cr),
		qv1.quiccryptoctxRxKuEpoch(cr),
		qv1.quiccryptoctxTxKuEpoch(cr),
		qv1.quiccryptoctxCurRxPhase(cr),
		qv1.quiccryptoctxCurTxPhase(cr),
		qv1.quiccryptoctxPrevKeyLive(cr),
		qv1.quiccryptoctxScrubbed(cr),
		qv1.quiccryptoctxOpaqueHandle(cr),
		qv1.quiccryptoctxHsState(cr),
	)
}

// Convert core QsoCtx back into os_net_quic_v1 QuicCryptoCtx.
// local
func fromCoreCtx(cr core.Qsoctx) qv1.Quiccryptoctx {
	return qv1.makeQuiccryptoctx(
		core.qsoctxSessionId(cr),
		core.qsoctxGen(cr),
		core.qsoctxSuiteId(cr),
		core.qsoctxAeadLimit(cr),
		core.qsoctxRxKuEpoch(cr),
		core.qsoctxTxKuEpoch(cr),
		core.qsoctxCurRxPhase(cr),
		core.qsoctxCurTxPhase(cr),
		core.qsoctxPrevKeyLive(cr),
		core.qsoctxScrubbed(cr),
		core.qsoctxOpaqueHandle(cr),
		core.qsoctxHsState(cr),
	)
}

// Convert os_net_quic_v1 QuicTlsPolicy into core QsoPolicy.
// local
func toCorePol(pol qv1.Quictlspolicy) core.Qsopolicy {
	return core.makeQsopolicy(
		qv1.quictlspolicySni(pol),
		qv1.quictlspolicyPins(pol),
		qv1.quictlspolicyKexPolicy(pol),
	)
}

// Convert core QsoFacts into os_net_quic_v1 QuicTlsFacts.
// local
func fromCoreFacts(f core.Qsofacts) qv1.Quictlsfacts {
	return qv1.makeQuictlsfacts(
		core.qsofactsTlsVer(f),
		core.qsofactsChainOk(f),
		core.qsofactsSanOk(f),
		core.qsofactsPinOk(f),
		core.qsofactsKexHybrid(f),
		core.qsofactsAlpn(f),
		core.qsofactsResumed(f),
		core.qsofactsKeyOk(f),
	)
}

// Convert core QsoTlsStep into os_net_quic_v1 QuicTlsStep.
// local
func fromCoreStep(st core.Qsotlsstep) qv1.Quictlsstep {
	return qv1.makeQuictlsstep(
		core.qsotlsstepTxCryptoInit(st),
		core.qsotlsstepTxCryptoHs(st),
		core.qsotlsstepHsKeysReady(st),
		core.qsotlsstepAppKeysReady(st),
		core.qsotlsstepVerifiedIdFin(st),
		core.qsotlsstepAlpn(st),
		core.qsotlsstepTpInitScid(st),
		core.qsotlsstepTpOrigDcid(st),
		core.qsotlsstepTpRetryScid(st),
		core.qsotlsstepTpMaxData(st),
		core.qsotlsstepTpMaxStreamData(st),
		core.qsotlsstepTpMaxBidi(st),
		core.qsotlsstepTpMaxUni(st),
		core.qsotlsstepTpResetToken(st),
		fromCoreFacts(core.qsotlsstepFacts(st)),
	)
}

// Convert core QsoCandToken into os_net_quic_v1 VerifiedCandToken.
// local
func fromCoreTok(tok core.Qsocandtoken) qv1.Verifiedcandtoken {
	return qv1.makeVerifiedcandtoken(
		core.qsocandtokenSessionId(tok),
		core.qsocandtokenGen(tok),
		core.qsocandtokenPrevRxEpoch(tok),
		core.qsocandtokenNextRxEpoch(tok),
		core.qsocandtokenNextPhase(tok),
		core.qsocandtokenTriggerPn(tok),
		core.qsocandtokenValid(tok),
	)
}

// Map a core (Result (pair QsoCtx str) str) into (Result (pair QuicCryptoCtx str) str).
// local
func mapCtxBytes(r0 res.Result[struct{ Head core.Qsoctx; Tail string }, string]) res.Result[struct{ Head qv1.Quiccryptoctx; Tail string }, string] {
	_ = r0
	if false {
		return res.err(e)
	}
	if false {
		return res.ok(alCons(fromCoreCtx(alHead(pr)), alTail(pr)))
	}
	panic("non-exhaustive")
}

// Initialize a SecretSlot-backed os_net_quic_v1 QuicCryptoCtx directly from (orig-dcid, client-scid, seed32).
func acrQuicSansioInitCtx(sessionId int64, gen int64, origDcid string, clientScid string, seed32 string) res.Result[qv1.Quiccryptoctx, string] {
	_ = core.qsoInitCtx(sessionId, gen, origDcid, clientScid, seed32)
	if false {
		return res.err(e)
	}
	if false {
		return res.ok(fromCoreCtx(cr))
	}
	panic("non-exhaustive")
}

// Explicitly discard retained Handshake keys on HANDSHAKE_DONE (clears hs-state == "").
func acrQuicSansioDiscardHsKeysBang(cr qv1.Quiccryptoctx) qv1.Quiccryptoctx {
	return fromCoreCtx(core.qsoDiscardHsKeysBang(toCoreCtx(cr)))
}

// Explicitly retire previous-epoch 1-RTT RX SecretSlot after 3-PTO window (restores hs-state == "").
func acrQuicSansioKuRetirePrevBang(cr qv1.Quiccryptoctx) qv1.Quiccryptoctx {
	return fromCoreCtx(core.qsoKuRetirePrevBang(toCoreCtx(cr)))
}

// True iff cr is unwiped and its SecretSlot opaque-handle is live.
func acrQuicSansioSlotsLiveP(cr qv1.Quiccryptoctx) bool {
	return core.qsoSlotsLiveP(toCoreCtx(cr))
}

// Derive a persistent per-epoch Qso1RttKeys cache from an established os_net_quic_v1 QuicCryptoCtx.
func acrQuicSansioEpochKeysOpen(cr qv1.Quiccryptoctx) res.Result[core.Qso1rttkeys, string] {
	return core.qsoEpochKeysOpen(toCoreCtx(cr))
}

// True iff every SecretSlot inside Qso1RttKeys k is live and unwiped.
func acrQuicSansioEpochKeysLiveP(k core.Qso1rttkeys) bool {
	return core.qsoEpochKeysLiveP(k)
}

// Seal a 1-RTT QUIC packet using cached TX AES-128-GCM key slot.
func acrQuicSansioEpochSeal1rtt(k core.Qso1rttkeys, pn int64, hdr string, pt string) res.Result[string, string] {
	return core.qsoEpochSeal1rtt(k, pn, hdr, pt)
}

// Open a 1-RTT QUIC packet using cached RX AES-128-GCM key slot.
func acrQuicSansioEpochOpen1rtt(k core.Qso1rttkeys, pn int64, hdr string, ct string) res.Result[string, string] {
	return core.qsoEpochOpen1rtt(k, pn, hdr, ct)
}

// Compute 5-byte 1-RTT AES-128-ECB header protection mask using cached HP key slot.
func acrQuicSansioEpochHpMask(k core.Qso1rttkeys, txP bool, sample16 string) res.Result[string, string] {
	return core.qsoEpochHpMask(k, txP, sample16)
}

// Zero-allocation 1-RTT packet protection (AEAD seal + AES-128-ECB HP in place) using cached 44 B key bundle.
// !unique: pkt: !u8-vec, -> !u8-vec
// &borrow: pt: &u8-vec
func acrQuicSansioEpochProtect1rttInto(pkt []uint8, k core.Qso1rttkeys, pn int64, pnOff int64, pnLen int64, pt []uint8, ptLen int64) []uint8 {
	return core.qsoEpochProtect1rttInto(pkt, k, pn, pnOff, pnLen, pt, ptLen)
}

// Zero-allocation 1-RTT packet unprotection (HP removal + PN recovery + AEAD open); nil on auth failure.
// !unique: dst: !u8-vec
// &borrow: pkt: &u8-vec
func acrQuicSansioEpochUnprotect1rttInto(dst []uint8, k core.Qso1rttkeys, largestPn int64, pnOff int64, pkt []uint8, pktLen int64) *[]uint8 {
	return core.qsoEpochUnprotect1rttInto(dst, k, largestPn, pnOff, pkt, pktLen)
}

// Zero-allocation 1-RTT packet unprotection preserving `!u8-vec` uniqueness in-place (errors on auth failure).
// !unique: dst: !u8-vec, -> !u8-vec
// &borrow: pkt: &u8-vec
func acrQuicSansioEpochUnprotect1rttIntoBang(dst []uint8, k core.Qso1rttkeys, largestPn int64, pnOff int64, pkt []uint8, pktLen int64) []uint8 {
	return core.qsoEpochUnprotect1rttIntoBang(dst, k, largestPn, pnOff, pkt, pktLen)
}

// Deterministically wipe every SecretSlot in Qso1RttKeys k.
func acrQuicSansioEpochKeysWipeBang(k core.Qso1rttkeys) core.Qso1rttkeys {
	return core.qsoEpochKeysWipeBang(k)
}

// Construct a pure (--caps none --strict-types) os_net_quic_v1/QuicCryptoPort backed by SecretSlot.
// Supports both pre-initialized contexts (acr-quic-sansio-init-ctx) and drop-in bootstrap from
// os_net_quic_host placeholder contexts (hs-state == "" on first Initial tls-step).
func acrQuicSansioPort(origDcid string, clientScid string, ephSeed32 string) qv1.Quiccryptoport {
	openInitFn := func(cr qv1.Quiccryptoctx, pn int64, hdr string, ct string) res.Result[struct{ Head qv1.Quiccryptoctx; Tail string }, string] {
		return mapCtxBytes(core.qsoOpenInitial(toCoreCtx(cr), pn, hdr, ct))
	}
	sealInitFn := func(cr qv1.Quiccryptoctx, pn int64, hdr string, pt string) res.Result[struct{ Head qv1.Quiccryptoctx; Tail string }, string] {
		return mapCtxBytes(core.qsoSealInitial(toCoreCtx(cr), pn, hdr, pt))
	}
	openHsFn := func(cr qv1.Quiccryptoctx, pn int64, hdr string, ct string) res.Result[struct{ Head qv1.Quiccryptoctx; Tail string }, string] {
		return mapCtxBytes(core.qsoOpenHs(toCoreCtx(cr), pn, hdr, ct))
	}
	sealHsFn := func(cr qv1.Quiccryptoctx, pn int64, hdr string, pt string) res.Result[struct{ Head qv1.Quiccryptoctx; Tail string }, string] {
		return mapCtxBytes(core.qsoSealHs(toCoreCtx(cr), pn, hdr, pt))
	}
	open1rttCurFn := func(cr qv1.Quiccryptoctx, pn int64, hdr string, ct string) res.Result[struct{ Head qv1.Quiccryptoctx; Tail string }, string] {
		return mapCtxBytes(core.qsoOpen1rttCur(toCoreCtx(cr), pn, hdr, ct))
	}
	open1rttPrevFn := func(cr qv1.Quiccryptoctx, pn int64, hdr string, ct string) res.Result[struct{ Head qv1.Quiccryptoctx; Tail string }, string] {
		return mapCtxBytes(core.qsoOpen1rttPrev(toCoreCtx(cr), pn, hdr, ct))
	}
	open1rttCandFn := func(cr qv1.Quiccryptoctx, pn int64, hdr string, ct string) res.Result[struct{ Head string; Tail qv1.Verifiedcandtoken }, string] {
		_ = core.qsoOpen1rttCand(toCoreCtx(cr), pn, hdr, ct)
		if false {
			return res.err(e)
		}
		if false {
			return res.ok(alCons(alHead(pr), fromCoreTok(alTail(pr))))
		}
		panic("non-exhaustive")
	}
	kuCommitFn := func(cr qv1.Quiccryptoctx, tok qv1.Verifiedcandtoken) res.Result[qv1.Quiccryptoctx, string] {
		_ = core.qsoKuCommitPortEpochBang(
			toCoreCtx(cr),
			qv1.verifiedcandtokenSessionId(tok),
			qv1.verifiedcandtokenGen(tok),
			qv1.verifiedcandtokenPrevRxEpoch(tok),
			qv1.verifiedcandtokenNextRxEpoch(tok),
			qv1.verifiedcandtokenNextPhase(tok),
			qv1.verifiedcandtokenTriggerPn(tok),
			qv1.verifiedcandtokenValid(tok),
		)
		if false {
			return res.err(e)
		}
		if false {
			return res.ok(fromCoreCtx(cr2))
		}
		panic("non-exhaustive")
	}
	kuAdvTxFn := func(cr qv1.Quiccryptoctx) res.Result[qv1.Quiccryptoctx, string] {
		_ = core.qsoKuAdvanceTxPortBang(toCoreCtx(cr))
		if false {
			return res.err(e)
		}
		if false {
			return res.ok(fromCoreCtx(cr2))
		}
		panic("non-exhaustive")
	}
	seal1rttFn := func(cr qv1.Quiccryptoctx, pn int64, hdr string, pt string) res.Result[struct{ Head qv1.Quiccryptoctx; Tail string }, string] {
		return mapCtxBytes(core.qsoSeal1rtt(toCoreCtx(cr), pn, hdr, pt))
	}
	retryFn := func(od string, rp string) bool {
		return core.qsoVerifyRetryTag(od, rp)
	}
	hpFn := func(cr qv1.Quiccryptoctx, sp int64, s16 string) res.Result[string, string] {
		return core.qsoHpMask(toCoreCtx(cr), sp, s16)
	}
	tlsFn := func(cr qv1.Quiccryptoctx, sp int64, inC string, pol qv1.Quictlspolicy) res.Result[struct{ Head qv1.Quiccryptoctx; Tail qv1.Quictlsstep }, string] {
		qIn := toCoreCtx(cr)
		isPlaceholder := ((!alTruthy(qv1.quiccryptoctxScrubbed(cr))) &&
			(alLen(qv1.quiccryptoctxHsState(cr)) == 0) &&
			(!alTruthy(core.qsoSlotsLiveP(qIn))) &&
			(qv1.quiccryptoctxRxKuEpoch(cr) == 0) &&
			(qv1.quiccryptoctxTxKuEpoch(cr) == 0) &&
			(sp == qa.quicSpaceInitial()) &&
			(alLen(inC) == 0))
		cInitR := func() any {
			if alTruthy(isPlaceholder) {
				return core.qsoInitCtx(
					qv1.quiccryptoctxSessionId(cr),
					qv1.quiccryptoctxGen(cr),
					origDcid,
					clientScid,
					ephSeed32,
				)
			} else {
				return res.ok(qIn)
			}
		}()
		_ = cInitR
		if false {
			return res.err(e)
		}
		if false {
			_ = core.qsoTlsStep(q0, sp, inC, toCorePol(pol), ephSeed32)
			if false {
				return res.err(e)
			}
			if false {
				return res.ok(alCons(fromCoreCtx(alHead(pr)), fromCoreStep(alTail(pr))))
			}
			panic("non-exhaustive")
		}
		panic("non-exhaustive")
	}
	rekeyFn := func(cr qv1.Quiccryptoctx, rscid string) res.Result[qv1.Quiccryptoctx, string] {
		_ = core.qsoRekeyInitialBang(toCoreCtx(cr), rscid)
		if false {
			return res.err(e)
		}
		if false {
			return res.ok(fromCoreCtx(cr2))
		}
		panic("non-exhaustive")
	}
	scrubFn := func(cr qv1.Quiccryptoctx) qv1.Quiccryptoctx {
		return fromCoreCtx(core.qsoScrubKeysBang(toCoreCtx(cr)))
	}
	return qv1.makeQuiccryptoport(
		openInitFn,
		sealInitFn,
		openHsFn,
		sealHsFn,
		open1rttCurFn,
		open1rttPrevFn,
		open1rttCandFn,
		kuCommitFn,
		kuAdvTxFn,
		seal1rttFn,
		retryFn,
		hpFn,
		tlsFn,
		rekeyFn,
		scrubFn,
	)
}

// Build a deterministic RFC 9001 server flight bundle for zero-I/O loopback and boot self-tests.
func acrQuicSansioBuildServerFlight(clientCh string, sni string, origDcid string, srvScid string, retryScid string, resetTok16 string, srvSeed32 string) res.Result[core.Qsosrvflight, string] {
	return core.qsoBuildServerFlight(clientCh, sni, origDcid, srvScid, retryScid, resetTok16, srvSeed32)
}

// Seal a server-side 1-RTT packet using the server 96 B SecretSlot from QsoSrvFlight.
func acrQuicSansioSrvSeal1rtt(srvAppSl int64, pn int64, hdr string, pt string) *string {
	return core.qsoSrvSeal1rtt(srvAppSl, pn, hdr, pt)
}

// Open a client-side 1-RTT packet using the server 96 B SecretSlot from QsoSrvFlight.
func acrQuicSansioSrvOpen1rtt(srvAppSl int64, pn int64, hdr string, ct string) *string {
	return core.qsoSrvOpen1rtt(srvAppSl, pn, hdr, ct)
}

// Advance server 96 B SecretSlot across one RFC 9001 Section 6 Key Update generation, wiping the old slot.
func acrQuicSansioSrvKuAdvanceBang(srvAppSl int64, advTx bool, advRx bool) int64 {
	return core.qsoSrvKuAdvanceBang(srvAppSl, advTx, advRx)
}

