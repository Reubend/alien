// [Alien pure view (ts) | 25 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
function al_bytes(s: any): any { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out: number[] = [];
  for (const ch of s) {
    const c = ch.codePointAt(0)!;
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}

import * as res from "./result";

import * as qa from "./os_net_quic_access";

import * as qv1 from "./os_net_quic_v1";

import * as core from "./acr_quic_sansio_core";

export namespace acr_quic_sansio {
  // export: acr-quic-sansio-init-ctx, acr-quic-sansio-port, acr-quic-sansio-discard-hs-keys!, acr-quic-sansio-ku-retire-prev!, acr-quic-sansio-slots-live-p, acr-quic-sansio-epoch-keys-open, acr-quic-sansio-epoch-keys-live-p, acr-quic-sansio-epoch-seal-1rtt, acr-quic-sansio-epoch-open-1rtt, acr-quic-sansio-epoch-hp-mask, acr-quic-sansio-epoch-protect-1rtt-into, acr-quic-sansio-epoch-unprotect-1rtt-into, acr-quic-sansio-epoch-unprotect-1rtt-into!, acr-quic-sansio-epoch-keys-wipe!, acr-quic-sansio-build-server-flight, acr-quic-sansio-srv-seal-1rtt, acr-quic-sansio-srv-open-1rtt, acr-quic-sansio-srv-ku-advance!

  /** Convert os_net_quic_v1 QuicCryptoCtx into core QsoCtx. */
  // local
  function toCoreCtx(cr: qv1.Quiccryptoctx): core.Qsoctx {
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
  function fromCoreCtx(cr: core.Qsoctx): qv1.Quiccryptoctx {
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
  function toCorePol(pol: qv1.Quictlspolicy): core.Qsopolicy {
    return core.makeQsopolicy(
      qv1.quictlspolicySni(pol),
      qv1.quictlspolicyPins(pol),
      qv1.quictlspolicyKexPolicy(pol)
    );
  }

  /** Convert core QsoFacts into os_net_quic_v1 QuicTlsFacts. */
  // local
  function fromCoreFacts(f: core.Qsofacts): qv1.Quictlsfacts {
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
  function fromCoreStep(st: core.Qsotlsstep): qv1.Quictlsstep {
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
      fromCoreFacts(core.qsotlsstepFacts(st))
    );
  }

  /** Convert core QsoCandToken into os_net_quic_v1 VerifiedCandToken. */
  // local
  function fromCoreTok(tok: core.Qsocandtoken): qv1.Verifiedcandtoken {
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
  function mapCtxBytes(r0: res.Result<[core.Qsoctx, string], string>): res.Result<[qv1.Quiccryptoctx, string], string> {
    const __xar_m = r0;
    if (false) {
      return res.err(e);
    }
    if (false) {
      return res.ok(cons(fromCoreCtx(head(pr)), tail(pr)));
    }
    return null;
  }

  /** Initialize a SecretSlot-backed os_net_quic_v1 QuicCryptoCtx directly from (orig-dcid, client-scid, seed32). */
  export function acrQuicSansioInitCtx(sessionId: bigint, gen: bigint, origDcid: string, clientScid: string, seed32: string): res.Result<qv1.Quiccryptoctx, string> {
    const __xar_m = core.qsoInitCtx(sessionId, gen, origDcid, clientScid, seed32);
    if (false) {
      return res.err(e);
    }
    if (false) {
      return res.ok(fromCoreCtx(cr));
    }
    return null;
  }

  /** Explicitly discard retained Handshake keys on HANDSHAKE_DONE (clears hs-state == ""). */
  export function acrQuicSansioDiscardHsKeysBang(cr: qv1.Quiccryptoctx): qv1.Quiccryptoctx {
    return fromCoreCtx(core.qsoDiscardHsKeysBang(toCoreCtx(cr)));
  }

  /** Explicitly retire previous-epoch 1-RTT RX SecretSlot after 3-PTO window (restores hs-state == ""). */
  export function acrQuicSansioKuRetirePrevBang(cr: qv1.Quiccryptoctx): qv1.Quiccryptoctx {
    return fromCoreCtx(core.qsoKuRetirePrevBang(toCoreCtx(cr)));
  }

  /** True iff cr is unwiped and its SecretSlot opaque-handle is live. */
  export function acrQuicSansioSlotsLiveP(cr: qv1.Quiccryptoctx): boolean {
    return core.qsoSlotsLiveP(toCoreCtx(cr));
  }

  /** Derive a persistent per-epoch Qso1RttKeys cache from an established os_net_quic_v1 QuicCryptoCtx. */
  export function acrQuicSansioEpochKeysOpen(cr: qv1.Quiccryptoctx): res.Result<core.Qso1rttkeys, string> {
    return core.qsoEpochKeysOpen(toCoreCtx(cr));
  }

  /** True iff every SecretSlot inside Qso1RttKeys k is live and unwiped. */
  export function acrQuicSansioEpochKeysLiveP(k: core.Qso1rttkeys): boolean {
    return core.qsoEpochKeysLiveP(k);
  }

  /** Seal a 1-RTT QUIC packet using cached TX AES-128-GCM key slot. */
  export function acrQuicSansioEpochSeal1rtt(k: core.Qso1rttkeys, pn: bigint, hdr: string, pt: string): res.Result<string, string> {
    return core.qsoEpochSeal1rtt(k, pn, hdr, pt);
  }

  /** Open a 1-RTT QUIC packet using cached RX AES-128-GCM key slot. */
  export function acrQuicSansioEpochOpen1rtt(k: core.Qso1rttkeys, pn: bigint, hdr: string, ct: string): res.Result<string, string> {
    return core.qsoEpochOpen1rtt(k, pn, hdr, ct);
  }

  /** Compute 5-byte 1-RTT AES-128-ECB header protection mask using cached HP key slot. */
  export function acrQuicSansioEpochHpMask(k: core.Qso1rttkeys, txP: boolean, sample16: string): res.Result<string, string> {
    return core.qsoEpochHpMask(k, txP, sample16);
  }

  /** Zero-allocation 1-RTT packet protection (AEAD seal + AES-128-ECB HP in place) using cached 44 B key bundle. */
  /** @unique pkt: !u8-vec, -> !u8-vec */
  export function acrQuicSansioEpochProtect1rttInto(pkt: Uint8Array, k: core.Qso1rttkeys, pn: bigint, pnOff: bigint, pnLen: bigint, pt: Readonly<Uint8Array>, ptLen: bigint): Uint8Array {
    return core.qsoEpochProtect1rttInto(pkt, k, pn, pnOff, pnLen, pt, ptLen);
  }

  /** Zero-allocation 1-RTT packet unprotection (HP removal + PN recovery + AEAD open); nil on auth failure. */
  /** @unique dst: !u8-vec */
  export function acrQuicSansioEpochUnprotect1rttInto(dst: Uint8Array, k: core.Qso1rttkeys, largestPn: bigint, pnOff: bigint, pkt: Readonly<Uint8Array>, pktLen: bigint): Uint8Array | null {
    return core.qsoEpochUnprotect1rttInto(dst, k, largestPn, pnOff, pkt, pktLen);
  }

  /** Zero-allocation 1-RTT packet unprotection preserving `!u8-vec` uniqueness in-place (errors on auth failure). */
  /** @unique dst: !u8-vec, -> !u8-vec */
  export function acrQuicSansioEpochUnprotect1rttIntoBang(dst: Uint8Array, k: core.Qso1rttkeys, largestPn: bigint, pnOff: bigint, pkt: Readonly<Uint8Array>, pktLen: bigint): Uint8Array {
    return core.qsoEpochUnprotect1rttIntoBang(dst, k, largestPn, pnOff, pkt, pktLen);
  }

  /** Deterministically wipe every SecretSlot in Qso1RttKeys k. */
  export function acrQuicSansioEpochKeysWipeBang(k: core.Qso1rttkeys): core.Qso1rttkeys {
    return core.qsoEpochKeysWipeBang(k);
  }

  /**
   * Construct a pure (--caps none --strict-types) os_net_quic_v1/QuicCryptoPort backed by SecretSlot.
   * Supports both pre-initialized contexts (acr-quic-sansio-init-ctx) and drop-in bootstrap from
   * os_net_quic_host placeholder contexts (hs-state == "" on first Initial tls-step).
   */
  export function acrQuicSansioPort(origDcid: string, clientScid: string, ephSeed32: string): qv1.Quiccryptoport {
    const openInitFn = ((cr: qv1.Quiccryptoctx, pn: bigint, hdr: string, ct: string): res.Result<[qv1.Quiccryptoctx, string], string> => {
      return mapCtxBytes(core.qsoOpenInitial(toCoreCtx(cr), pn, hdr, ct));
    });
    const sealInitFn = ((cr: qv1.Quiccryptoctx, pn: bigint, hdr: string, pt: string): res.Result<[qv1.Quiccryptoctx, string], string> => {
      return mapCtxBytes(core.qsoSealInitial(toCoreCtx(cr), pn, hdr, pt));
    });
    const openHsFn = ((cr: qv1.Quiccryptoctx, pn: bigint, hdr: string, ct: string): res.Result<[qv1.Quiccryptoctx, string], string> => {
      return mapCtxBytes(core.qsoOpenHs(toCoreCtx(cr), pn, hdr, ct));
    });
    const sealHsFn = ((cr: qv1.Quiccryptoctx, pn: bigint, hdr: string, pt: string): res.Result<[qv1.Quiccryptoctx, string], string> => {
      return mapCtxBytes(core.qsoSealHs(toCoreCtx(cr), pn, hdr, pt));
    });
    const open1rttCurFn = ((cr: qv1.Quiccryptoctx, pn: bigint, hdr: string, ct: string): res.Result<[qv1.Quiccryptoctx, string], string> => {
      return mapCtxBytes(core.qsoOpen1rttCur(toCoreCtx(cr), pn, hdr, ct));
    });
    const open1rttPrevFn = ((cr: qv1.Quiccryptoctx, pn: bigint, hdr: string, ct: string): res.Result<[qv1.Quiccryptoctx, string], string> => {
      return mapCtxBytes(core.qsoOpen1rttPrev(toCoreCtx(cr), pn, hdr, ct));
    });
    const open1rttCandFn = ((cr: qv1.Quiccryptoctx, pn: bigint, hdr: string, ct: string): res.Result<[string, qv1.Verifiedcandtoken], string> => {
      const __xar_m = core.qsoOpen1rttCand(toCoreCtx(cr), pn, hdr, ct);
      if (false) {
        return res.err(e);
      }
      if (false) {
        return res.ok(cons(head(pr), fromCoreTok(tail(pr))));
      }
      return null;
    });
    const kuCommitFn = ((cr: qv1.Quiccryptoctx, tok: qv1.Verifiedcandtoken): res.Result<qv1.Quiccryptoctx, string> => {
      const __xar_m = core.qsoKuCommitPortEpochBang(
      toCoreCtx(cr),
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
        return res.ok(fromCoreCtx(cr2));
      }
      return null;
    });
    const kuAdvTxFn = ((cr: qv1.Quiccryptoctx): res.Result<qv1.Quiccryptoctx, string> => {
      const __xar_m = core.qsoKuAdvanceTxPortBang(toCoreCtx(cr));
      if (false) {
        return res.err(e);
      }
      if (false) {
        return res.ok(fromCoreCtx(cr2));
      }
      return null;
    });
    const seal1rttFn = ((cr: qv1.Quiccryptoctx, pn: bigint, hdr: string, pt: string): res.Result<[qv1.Quiccryptoctx, string], string> => {
      return mapCtxBytes(core.qsoSeal1rtt(toCoreCtx(cr), pn, hdr, pt));
    });
    const retryFn = ((od: string, rp: string): boolean => {
      return core.qsoVerifyRetryTag(od, rp);
    });
    const hpFn = ((cr: qv1.Quiccryptoctx, sp: bigint, s16: string): res.Result<string, string> => {
      return core.qsoHpMask(toCoreCtx(cr), sp, s16);
    });
    const tlsFn = ((cr: qv1.Quiccryptoctx, sp: bigint, inC: string, pol: qv1.Quictlspolicy): res.Result<[qv1.Quiccryptoctx, qv1.Quictlsstep], string> => {
      const qIn = toCoreCtx(cr);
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
        const __xar_m_2 = core.qsoTlsStep(q0, sp, inC, toCorePol(pol), ephSeed32);
        if (false) {
          return res.err(e);
        }
        if (false) {
          return res.ok(cons(fromCoreCtx(head(pr)), fromCoreStep(tail(pr))));
        }
        return null;
      }
      return null;
    });
    const rekeyFn = ((cr: qv1.Quiccryptoctx, rscid: string): res.Result<qv1.Quiccryptoctx, string> => {
      const __xar_m = core.qsoRekeyInitialBang(toCoreCtx(cr), rscid);
      if (false) {
        return res.err(e);
      }
      if (false) {
        return res.ok(fromCoreCtx(cr2));
      }
      return null;
    });
    const scrubFn = ((cr: qv1.Quiccryptoctx): qv1.Quiccryptoctx => {
      return fromCoreCtx(core.qsoScrubKeysBang(toCoreCtx(cr)));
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
  export function acrQuicSansioBuildServerFlight(clientCh: string, sni: string, origDcid: string, srvScid: string, retryScid: string, resetTok16: string, srvSeed32: string): res.Result<core.Qsosrvflight, string> {
    return core.qsoBuildServerFlight(clientCh, sni, origDcid, srvScid, retryScid, resetTok16, srvSeed32);
  }

  /** Seal a server-side 1-RTT packet using the server 96 B SecretSlot from QsoSrvFlight. */
  export function acrQuicSansioSrvSeal1rtt(srvAppSl: bigint, pn: bigint, hdr: string, pt: string): string | null {
    return core.qsoSrvSeal1rtt(srvAppSl, pn, hdr, pt);
  }

  /** Open a client-side 1-RTT packet using the server 96 B SecretSlot from QsoSrvFlight. */
  export function acrQuicSansioSrvOpen1rtt(srvAppSl: bigint, pn: bigint, hdr: string, ct: string): string | null {
    return core.qsoSrvOpen1rtt(srvAppSl, pn, hdr, ct);
  }

  /** Advance server 96 B SecretSlot across one RFC 9001 Section 6 Key Update generation, wiping the old slot. */
  export function acrQuicSansioSrvKuAdvanceBang(srvAppSl: bigint, advTx: boolean, advRx: boolean): bigint {
    return core.qsoSrvKuAdvanceBang(srvAppSl, advTx, advRx);
  }

}

