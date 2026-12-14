// [Alien pure view (js) | 25 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}

// module acr_quic_sansio

// export: acr-quic-sansio-init-ctx, acr-quic-sansio-port, acr-quic-sansio-discard-hs-keys!, acr-quic-sansio-ku-retire-prev!, acr-quic-sansio-slots-live-p, acr-quic-sansio-epoch-keys-open, acr-quic-sansio-epoch-keys-live-p, acr-quic-sansio-epoch-seal-1rtt, acr-quic-sansio-epoch-open-1rtt, acr-quic-sansio-epoch-hp-mask, acr-quic-sansio-epoch-protect-1rtt-into, acr-quic-sansio-epoch-unprotect-1rtt-into, acr-quic-sansio-epoch-unprotect-1rtt-into!, acr-quic-sansio-epoch-keys-wipe!, acr-quic-sansio-build-server-flight, acr-quic-sansio-srv-seal-1rtt, acr-quic-sansio-srv-open-1rtt, acr-quic-sansio-srv-ku-advance!

// import result as res

// import os_net_quic_access as qa

// import os_net_quic_v1 as qv1

// import acr_quic_sansio_core as core

/** Convert os_net_quic_v1 QuicCryptoCtx into core QsoCtx. */
// local
/** @param {qv1.Quiccryptoctx} cr @returns {core.Qsoctx} */
function acr_quic_sansio__toCoreCtx(cr) {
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
    qv1.quiccryptoctxHsState(cr)
  );
}

/** Convert core QsoCtx back into os_net_quic_v1 QuicCryptoCtx. */
// local
/** @param {core.Qsoctx} cr @returns {qv1.Quiccryptoctx} */
function acr_quic_sansio__fromCoreCtx(cr) {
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
    core.qsoctxHsState(cr)
  );
}

/** Convert os_net_quic_v1 QuicTlsPolicy into core QsoPolicy. */
// local
/** @param {qv1.Quictlspolicy} pol @returns {core.Qsopolicy} */
function acr_quic_sansio__toCorePol(pol) {
  return core.makeQsopolicy(
    qv1.quictlspolicySni(pol),
    qv1.quictlspolicyPins(pol),
    qv1.quictlspolicyKexPolicy(pol)
  );
}

/** Convert core QsoFacts into os_net_quic_v1 QuicTlsFacts. */
// local
/** @param {core.Qsofacts} f @returns {qv1.Quictlsfacts} */
function acr_quic_sansio__fromCoreFacts(f) {
  return qv1.makeQuictlsfacts(
    core.qsofactsTlsVer(f),
    core.qsofactsChainOk(f),
    core.qsofactsSanOk(f),
    core.qsofactsPinOk(f),
    core.qsofactsKexHybrid(f),
    core.qsofactsAlpn(f),
    core.qsofactsResumed(f),
    core.qsofactsKeyOk(f)
  );
}

/** Convert core QsoTlsStep into os_net_quic_v1 QuicTlsStep. */
// local
/** @param {core.Qsotlsstep} st @returns {qv1.Quictlsstep} */
function acr_quic_sansio__fromCoreStep(st) {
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
    acr_quic_sansio__fromCoreFacts(core.qsotlsstepFacts(st))
  );
}

/** Convert core QsoCandToken into os_net_quic_v1 VerifiedCandToken. */
// local
/** @param {core.Qsocandtoken} tok @returns {qv1.Verifiedcandtoken} */
function acr_quic_sansio__fromCoreTok(tok) {
  return qv1.makeVerifiedcandtoken(
    core.qsocandtokenSessionId(tok),
    core.qsocandtokenGen(tok),
    core.qsocandtokenPrevRxEpoch(tok),
    core.qsocandtokenNextRxEpoch(tok),
    core.qsocandtokenNextPhase(tok),
    core.qsocandtokenTriggerPn(tok),
    core.qsocandtokenValid(tok)
  );
}

/** Map a core (Result (pair QsoCtx str) str) into (Result (pair QuicCryptoCtx str) str). */
// local
/** @param {res.Result<[core.Qsoctx, string], string>} r0 @returns {res.Result<[qv1.Quiccryptoctx, string], string>} */
function acr_quic_sansio__mapCtxBytes(r0) {
  const __xar_m = r0;
  if (false) {
    return res.err(e);
  }
  if (false) {
    return res.ok(cons(acr_quic_sansio__fromCoreCtx(head(pr)), tail(pr)));
  }
  return null;
}

/** Initialize a SecretSlot-backed os_net_quic_v1 QuicCryptoCtx directly from (orig-dcid, client-scid, seed32). */
/** @param {bigint} sessionId @param {bigint} gen @param {string} origDcid @param {string} clientScid @param {string} seed32 @returns {res.Result<qv1.Quiccryptoctx, string>} */
function acr_quic_sansio__acrQuicSansioInitCtx(sessionId, gen, origDcid, clientScid, seed32) {
  const __xar_m = core.qsoInitCtx(sessionId, gen, origDcid, clientScid, seed32);
  if (false) {
    return res.err(e);
  }
  if (false) {
    return res.ok(acr_quic_sansio__fromCoreCtx(cr));
  }
  return null;
}

/** Explicitly discard retained Handshake keys on HANDSHAKE_DONE (clears hs-state == ""). */
/** @param {qv1.Quiccryptoctx} cr @returns {qv1.Quiccryptoctx} */
function acr_quic_sansio__acrQuicSansioDiscardHsKeysBang(cr) {
  return acr_quic_sansio__fromCoreCtx(core.qsoDiscardHsKeysBang(acr_quic_sansio__toCoreCtx(cr)));
}

/** Explicitly retire previous-epoch 1-RTT RX SecretSlot after 3-PTO window (restores hs-state == ""). */
/** @param {qv1.Quiccryptoctx} cr @returns {qv1.Quiccryptoctx} */
function acr_quic_sansio__acrQuicSansioKuRetirePrevBang(cr) {
  return acr_quic_sansio__fromCoreCtx(core.qsoKuRetirePrevBang(acr_quic_sansio__toCoreCtx(cr)));
}

/** True iff cr is unwiped and its SecretSlot opaque-handle is live. */
/** @param {qv1.Quiccryptoctx} cr @returns {boolean} */
function acr_quic_sansio__acrQuicSansioSlotsLiveP(cr) {
  return core.qsoSlotsLiveP(acr_quic_sansio__toCoreCtx(cr));
}

/** Derive a persistent per-epoch Qso1RttKeys cache from an established os_net_quic_v1 QuicCryptoCtx. */
/** @param {qv1.Quiccryptoctx} cr @returns {res.Result<core.Qso1rttkeys, string>} */
function acr_quic_sansio__acrQuicSansioEpochKeysOpen(cr) {
  return core.qsoEpochKeysOpen(acr_quic_sansio__toCoreCtx(cr));
}

/** True iff every SecretSlot inside Qso1RttKeys k is live and unwiped. */
/** @param {core.Qso1rttkeys} k @returns {boolean} */
function acr_quic_sansio__acrQuicSansioEpochKeysLiveP(k) {
  return core.qsoEpochKeysLiveP(k);
}

/** Seal a 1-RTT QUIC packet using cached TX AES-128-GCM key slot. */
/** @param {core.Qso1rttkeys} k @param {bigint} pn @param {string} hdr @param {string} pt @returns {res.Result<string, string>} */
function acr_quic_sansio__acrQuicSansioEpochSeal1rtt(k, pn, hdr, pt) {
  return core.qsoEpochSeal1rtt(k, pn, hdr, pt);
}

/** Open a 1-RTT QUIC packet using cached RX AES-128-GCM key slot. */
/** @param {core.Qso1rttkeys} k @param {bigint} pn @param {string} hdr @param {string} ct @returns {res.Result<string, string>} */
function acr_quic_sansio__acrQuicSansioEpochOpen1rtt(k, pn, hdr, ct) {
  return core.qsoEpochOpen1rtt(k, pn, hdr, ct);
}

/** Compute 5-byte 1-RTT AES-128-ECB header protection mask using cached HP key slot. */
/** @param {core.Qso1rttkeys} k @param {boolean} txP @param {string} sample16 @returns {res.Result<string, string>} */
function acr_quic_sansio__acrQuicSansioEpochHpMask(k, txP, sample16) {
  return core.qsoEpochHpMask(k, txP, sample16);
}

/** Zero-allocation 1-RTT packet protection (AEAD seal + AES-128-ECB HP in place) using cached 44 B key bundle. */
/** @param {Uint8Array} pkt @param {core.Qso1rttkeys} k @param {bigint} pn @param {bigint} pnOff @param {bigint} pnLen @param {Uint8Array} pt @param {bigint} ptLen @unique pkt: !u8-vec, -> !u8-vec @returns {Uint8Array} */
function acr_quic_sansio__acrQuicSansioEpochProtect1rttInto(pkt, k, pn, pnOff, pnLen, pt, ptLen) {
  return core.qsoEpochProtect1rttInto(pkt, k, pn, pnOff, pnLen, pt, ptLen);
}

/** Zero-allocation 1-RTT packet unprotection (HP removal + PN recovery + AEAD open); nil on auth failure. */
/** @param {Uint8Array} dst @param {core.Qso1rttkeys} k @param {bigint} largestPn @param {bigint} pnOff @param {Uint8Array} pkt @param {bigint} pktLen @unique dst: !u8-vec @returns {(Uint8Array | null)} */
function acr_quic_sansio__acrQuicSansioEpochUnprotect1rttInto(dst, k, largestPn, pnOff, pkt, pktLen) {
  return core.qsoEpochUnprotect1rttInto(dst, k, largestPn, pnOff, pkt, pktLen);
}

/** Zero-allocation 1-RTT packet unprotection preserving `!u8-vec` uniqueness in-place (errors on auth failure). */
/** @param {Uint8Array} dst @param {core.Qso1rttkeys} k @param {bigint} largestPn @param {bigint} pnOff @param {Uint8Array} pkt @param {bigint} pktLen @unique dst: !u8-vec, -> !u8-vec @returns {Uint8Array} */
function acr_quic_sansio__acrQuicSansioEpochUnprotect1rttIntoBang(dst, k, largestPn, pnOff, pkt, pktLen) {
  return core.qsoEpochUnprotect1rttIntoBang(dst, k, largestPn, pnOff, pkt, pktLen);
}

/** Deterministically wipe every SecretSlot in Qso1RttKeys k. */
/** @param {core.Qso1rttkeys} k @returns {core.Qso1rttkeys} */
function acr_quic_sansio__acrQuicSansioEpochKeysWipeBang(k) {
  return core.qsoEpochKeysWipeBang(k);
}

/**
 * Construct a pure (--caps none --strict-types) os_net_quic_v1/QuicCryptoPort backed by SecretSlot.
 * Supports both pre-initialized contexts (acr-quic-sansio-init-ctx) and drop-in bootstrap from
 * os_net_quic_host placeholder contexts (hs-state == "" on first Initial tls-step).
 */
/** @param {string} origDcid @param {string} clientScid @param {string} ephSeed32 @returns {qv1.Quiccryptoport} */
function acr_quic_sansio__acrQuicSansioPort(origDcid, clientScid, ephSeed32) {
  const openInitFn = ((cr, pn, hdr, ct) => {
    return acr_quic_sansio__mapCtxBytes(core.qsoOpenInitial(acr_quic_sansio__toCoreCtx(cr), pn, hdr, ct));
  });
  const sealInitFn = ((cr, pn, hdr, pt) => {
    return acr_quic_sansio__mapCtxBytes(core.qsoSealInitial(acr_quic_sansio__toCoreCtx(cr), pn, hdr, pt));
  });
  const openHsFn = ((cr, pn, hdr, ct) => {
    return acr_quic_sansio__mapCtxBytes(core.qsoOpenHs(acr_quic_sansio__toCoreCtx(cr), pn, hdr, ct));
  });
  const sealHsFn = ((cr, pn, hdr, pt) => {
    return acr_quic_sansio__mapCtxBytes(core.qsoSealHs(acr_quic_sansio__toCoreCtx(cr), pn, hdr, pt));
  });
  const open1rttCurFn = ((cr, pn, hdr, ct) => {
    return acr_quic_sansio__mapCtxBytes(core.qsoOpen1rttCur(acr_quic_sansio__toCoreCtx(cr), pn, hdr, ct));
  });
  const open1rttPrevFn = ((cr, pn, hdr, ct) => {
    return acr_quic_sansio__mapCtxBytes(core.qsoOpen1rttPrev(acr_quic_sansio__toCoreCtx(cr), pn, hdr, ct));
  });
  const open1rttCandFn = ((cr, pn, hdr, ct) => {
    const __xar_m = core.qsoOpen1rttCand(acr_quic_sansio__toCoreCtx(cr), pn, hdr, ct);
    if (false) {
      return res.err(e);
    }
    if (false) {
      return res.ok(cons(head(pr), acr_quic_sansio__fromCoreTok(tail(pr))));
    }
    return null;
  });
  const kuCommitFn = ((cr, tok) => {
    const __xar_m = core.qsoKuCommitPortEpochBang(
    acr_quic_sansio__toCoreCtx(cr),
    qv1.verifiedcandtokenSessionId(tok),
    qv1.verifiedcandtokenGen(tok),
    qv1.verifiedcandtokenPrevRxEpoch(tok),
    qv1.verifiedcandtokenNextRxEpoch(tok),
    qv1.verifiedcandtokenNextPhase(tok),
    qv1.verifiedcandtokenTriggerPn(tok),
    qv1.verifiedcandtokenValid(tok)
  );
    if (false) {
      return res.err(e);
    }
    if (false) {
      return res.ok(acr_quic_sansio__fromCoreCtx(cr2));
    }
    return null;
  });
  const kuAdvTxFn = ((cr) => {
    const __xar_m = core.qsoKuAdvanceTxPortBang(acr_quic_sansio__toCoreCtx(cr));
    if (false) {
      return res.err(e);
    }
    if (false) {
      return res.ok(acr_quic_sansio__fromCoreCtx(cr2));
    }
    return null;
  });
  const seal1rttFn = ((cr, pn, hdr, pt) => {
    return acr_quic_sansio__mapCtxBytes(core.qsoSeal1rtt(acr_quic_sansio__toCoreCtx(cr), pn, hdr, pt));
  });
  const retryFn = ((od, rp) => {
    return core.qsoVerifyRetryTag(od, rp);
  });
  const hpFn = ((cr, sp, s16) => {
    return core.qsoHpMask(acr_quic_sansio__toCoreCtx(cr), sp, s16);
  });
  const tlsFn = ((cr, sp, inC, pol) => {
    const qIn = acr_quic_sansio__toCoreCtx(cr);
    const isPlaceholder = (
      al_bool((!al_truthy(qv1.quiccryptoctxScrubbed(cr)))) &&
      (
        al_bool((al_len(qv1.quiccryptoctxHsState(cr)) === 0n)) &&
        (
          al_bool((!al_truthy(core.qsoSlotsLiveP(qIn)))) &&
          (
            al_bool((qv1.quiccryptoctxRxKuEpoch(cr) === 0n)) &&
            (
              al_bool((qv1.quiccryptoctxTxKuEpoch(cr) === 0n)) &&
              (al_bool((sp === qa.quicSpaceInitial())) && al_bool((al_len(inC) === 0n)))
            )
          )
        )
      )
    );
    const cInitR = (
      al_truthy(isPlaceholder)
        ? core.qsoInitCtx(
          qv1.quiccryptoctxSessionId(cr),
          qv1.quiccryptoctxGen(cr),
          origDcid,
          clientScid,
          ephSeed32
        )
        : res.ok(qIn)
    );
    const __xar_m = cInitR;
    if (false) {
      return res.err(e);
    }
    if (false) {
      const __xar_m_2 = core.qsoTlsStep(q0, sp, inC, acr_quic_sansio__toCorePol(pol), ephSeed32);
      if (false) {
        return res.err(e);
      }
      if (false) {
        return res.ok(cons(acr_quic_sansio__fromCoreCtx(head(pr)), acr_quic_sansio__fromCoreStep(tail(pr))));
      }
      return null;
    }
    return null;
  });
  const rekeyFn = ((cr, rscid) => {
    const __xar_m = core.qsoRekeyInitialBang(acr_quic_sansio__toCoreCtx(cr), rscid);
    if (false) {
      return res.err(e);
    }
    if (false) {
      return res.ok(acr_quic_sansio__fromCoreCtx(cr2));
    }
    return null;
  });
  const scrubFn = ((cr) => {
    return acr_quic_sansio__fromCoreCtx(core.qsoScrubKeysBang(acr_quic_sansio__toCoreCtx(cr)));
  });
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
    scrubFn
  );
}

/** Build a deterministic RFC 9001 server flight bundle for zero-I/O loopback and boot self-tests. */
/** @param {string} clientCh @param {string} sni @param {string} origDcid @param {string} srvScid @param {string} retryScid @param {string} resetTok16 @param {string} srvSeed32 @returns {res.Result<core.Qsosrvflight, string>} */
function acr_quic_sansio__acrQuicSansioBuildServerFlight(clientCh, sni, origDcid, srvScid, retryScid, resetTok16, srvSeed32) {
  return core.qsoBuildServerFlight(clientCh, sni, origDcid, srvScid, retryScid, resetTok16, srvSeed32);
}

/** Seal a server-side 1-RTT packet using the server 96 B SecretSlot from QsoSrvFlight. */
/** @param {bigint} srvAppSl @param {bigint} pn @param {string} hdr @param {string} pt @returns {(string | null)} */
function acr_quic_sansio__acrQuicSansioSrvSeal1rtt(srvAppSl, pn, hdr, pt) {
  return core.qsoSrvSeal1rtt(srvAppSl, pn, hdr, pt);
}

/** Open a client-side 1-RTT packet using the server 96 B SecretSlot from QsoSrvFlight. */
/** @param {bigint} srvAppSl @param {bigint} pn @param {string} hdr @param {string} ct @returns {(string | null)} */
function acr_quic_sansio__acrQuicSansioSrvOpen1rtt(srvAppSl, pn, hdr, ct) {
  return core.qsoSrvOpen1rtt(srvAppSl, pn, hdr, ct);
}

/** Advance server 96 B SecretSlot across one RFC 9001 Section 6 Key Update generation, wiping the old slot. */
/** @param {bigint} srvAppSl @param {boolean} advTx @param {boolean} advRx @returns {bigint} */
function acr_quic_sansio__acrQuicSansioSrvKuAdvanceBang(srvAppSl, advTx, advRx) {
  return core.qsoSrvKuAdvanceBang(srvAppSl, advTx, advRx);
}

