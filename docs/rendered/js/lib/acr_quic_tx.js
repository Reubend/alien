// [Alien pure view (js) | 80 fns, 10 structs | 11 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

// module acr_quic_tx

// export: qgso, make-qgso, qgso-ok, qgso-gro, qgso-bursts, qgso-pkts, qgso-with-ok, qgso-with-gro, tx-gso-send, gro-drain, qkeyup, make-qkeyup, qkeyup-tx-sec, qkeyup-rx-sec, qkeyup-tx-phase, qkeyup-rx-phase, qkeyup-updates, qkeyup-first-tx-pn, qkeyup-first-rx-pn, qkeyup-prev-rx-key, qkeyup-prev-rx-iv, qkeyup-tx-pkts, qkeyup-rx-fails, qkeyup-integ-limit, qkeyup-conf-limit, qkeyup-with-tx-pkts, qkeyup-with-integ-limit, qkeyup-with-conf-limit, kuopenres, kuopenres-status, kuopenres-pn, kuopenres-payload, kuopenres-b0, kuopenres-ku, kuopenres-rx-key, kuopenres-rx-iv, kuopenres-rotate-tx, ku-empty, ku-init, ku-can-initiate, ku-derive-key-iv, ku-rotate-tx, ku-inc-tx-pkts, ku-clear-prev, ku-precompute-next-rx, ku-unprotect-1rtt, ku-unprotect-1rtt-cached, qslotku, qslotku-tx-phase, qslotku-rx-phase, qslotku-updates, qslotku-first-tx-pn, qslotku-first-rx-pn, qslotku-tx-pkts, qslotku-rx-fails, qslotku-integ-limit, qslotku-conf-limit, qslotku-with-tx-pkts, qslotku-with-integ-limit, qslotku-with-conf-limit, skuopenres, skuopenres-status, skuopenres-pn, skuopenres-payload, skuopenres-b0, skuopenres-ku, skuopenres-rotate-tx, sku-empty, sku-init, sku-live-p, sku-can-initiate, sku-clear-prev!, sku-rotate-tx!, sku-inc-tx-pkts, sku-unprotect-1rtt, sku-commit-rx!, sku-protect-1rtt, sku-mig-finish-probe, sku-wipe!, hsstepres, hsstepres-err, hsstepres-reason, hsstepres-hs, hsstepres-flow, hsstepres-c0, hsstepres-c1, hsstepres-hs-tx, hsstepres-hs-rx, hsstepres-ap-tx, hsstepres-ap-rx, hsstepres-est, hsstepres-discard, hs-step-msg, streampartres, streampartres-err, streampartres-msg, streampartres-streams, streampartres-new, streampartres-flow, stream-part-check, mig-build-probe, ack-fold, stream-gc-ready, rxpull, rxpull-data, rxpull-rest, rxpull-rest-len, rxpull-fin, pull-rx-chunks, stream-append-tx, stream-reset-tx, fillstep, fillstep-ok, fillstep-st, fillstep-fl, fillstep-off, fillstep-data, fillstep-fin, fillstep-used, fillstep-more, fill-one-stream, split-send-chunks, pto-deadline-val, chunk-dgrams, recv-dgram-batch, stop-reader-generic, close-after-reader-generic, kill-all-generic, close-all-generic, app-frame-room, ku-next-deadline, close-space-idx, mig-finish-probe, protect-space-pkt, bind-any-udp, initial-secrets-raw, conn-idle-expired, pid-alive-p

// import acr_net as net

// import acr_tls as tls

// import acr_supervisor as sup

// import acr_quic_wire as w

// import acr_quic_crypto as qc

// import acr_quic_cc as qcc

// import acr_tls_crypto as tc

/** Per-connection UDP GSO/GRO runtime state and transmit telemetry. */
class AcrQuicTx__QGso {
  constructor(ok, gro, bursts, pkts) {
    this.ok = ok;
    this.gro = gro;
    this.bursts = bursts;
    this.pkts = pkts;
    Object.freeze(this);
  }
}

/** True when a negative sendmsg(UDP_SEGMENT) errno indicates unsupported GSO on this host/kernel/QEMU. */
// local
/** @param {bigint} rc @returns {boolean} */
function acr_quic_tx__gsoUnsupportedErrno(rc) {
  return (
    al_bool((rc === -92n)) ||
    (
      al_bool((rc === -5n)) ||
      (al_bool((rc === -22n)) || (al_bool((rc === -38n)) || al_bool((rc === -95n))))
    )
  );
}

/**
 * Take a maximal prefix of pkts suitable for one UDP_SEGMENT GSO sendmsg: up to 48 packets and
 * 60 KiB where all leading packets have length seg and an optional trailing packet has length <= seg.
 */
// local
/** @param {readonly string[]} pkts @param {bigint} seg @param {bigint} tot @param {bigint} cnt @param {readonly string[]} acc @returns {[readonly string[], readonly string[]]} */
function acr_quic_tx__takeGsoRun(pkts, seg, tot, cnt, acc) {
  if (((pkts === null) || (cnt >= 48n))) {
    return cons(reverse(acc), pkts);
  } else {
    const p = head(pkts);
    const n = al_len(p);
    if (((n <= 0n) || (al_wrap((tot + n)) > 60000n))) {
      return cons(reverse(acc), pkts);
    } else if ((n === seg)) {
      return acr_quic_tx__takeGsoRun(tail(pkts), seg, al_wrap((tot + n)), al_wrap((cnt + 1n)), cons(p, acc));
    } else if ((n < seg)) {
      return cons(reverse(cons(p, acc)), tail(pkts));
    } else {
      return cons(reverse(acc), pkts);
    }
  }
}

/**
 * Transmit forward-ordered pkts via UDP_SEGMENT GSO bursts where eligible, falling back transparently
 * to sendmmsg on unsupported kernels or non-GSO runs; returns updated QGso telemetry.
 */
// local
/** @param {bigint} fd @param {string} ip @param {bigint} port @param {readonly string[]} pkts @param {AcrQuicTx__QGso} g @caps !io @returns {AcrQuicTx__QGso} */
function acr_quic_tx__txGsoLoop(fd, ip, port, pkts, g) {
  if ((pkts === null)) {
    return g;
  } else if ((tail(pkts) === null)) {
    net.acrUdpSendToOpt(fd, ip, port, head(pkts), 0n);
    return g;
  } else if ((!al_truthy(acr_quic_tx__qgsoOk(g)))) {
    net.udpSendBatch(fd, ip, port, pkts, 0n);
    return g;
  } else {
    const seg = al_len(head(pkts));
    const run = ((seg > 0n) ? acr_quic_tx__takeGsoRun(pkts, seg, 0n, 0n, null) : cons(null, pkts));
    const grp = head(run);
    const rest = tail(run);
    const cnt = al_len(grp);
    if ((cnt < 2n)) {
      net.acrUdpSendToOpt(fd, ip, port, head(pkts), 0n);
      return acr_quic_tx__txGsoLoop(fd, ip, port, tail(pkts), g);
    } else {
      const rc = net.acrUdpSendGso(fd, ip, port, bytesConcat(grp), seg, 0n);
      if ((rc >= 0n)) {
        return acr_quic_tx__txGsoLoop(fd, ip, port, rest, acr_quic_tx__makeQgso(
          true,
          acr_quic_tx__qgsoGro(g),
          al_wrap((acr_quic_tx__qgsoBursts(g) + 1n)),
          al_wrap((acr_quic_tx__qgsoPkts(g) + cnt))
        ));
      } else if (al_truthy(acr_quic_tx__gsoUnsupportedErrno(rc))) {
        net.udpSendBatch(fd, ip, port, pkts, 0n);
        return acr_quic_tx__qgsoWithOk(g, null);
      } else {
        net.udpSendBatch(fd, ip, port, pkts, 0n);
        return g;
      }
    }
  }
}

/** Transmit a reversed packet list acc to ip:port using GSO coalescing with sendmmsg/sendto fallback. */
/** @param {bigint} fd @param {string} ip @param {bigint} port @param {readonly string[]} acc @param {AcrQuicTx__QGso} g @caps !io @returns {AcrQuicTx__QGso} */
function acr_quic_tx__txGsoSend(fd, ip, port, acc, g) {
  if ((acc === null)) {
    return g;
  } else if ((tail(acc) === null)) {
    net.acrUdpSendToOpt(fd, ip, port, head(acc), 0n);
    return g;
  } else {
    return acr_quic_tx__txGsoLoop(fd, ip, port, reverse(acc), g);
  }
}

/** Non-blocking drain of up to n additional ready UDP datagrams on a GRO socket. */
/** @param {bigint} fd @param {bigint} n @param {readonly [string, [string, readonly bigint[]]][]} acc @caps !io @returns {readonly [string, [string, readonly bigint[]]][]} */
function acr_quic_tx__groDrain(fd, n, acc) {
  if ((n <= 0n)) {
    return acc;
  } else {
    const more = net.acrUdpRecvGro(fd, 65535n, 0n);
    if ((more === null)) {
      return acc;
    } else {
      return acr_quic_tx__groDrain(fd, al_wrap((n - 1n)), append(acc, more));
    }
  }
}

/** Per-connection 1-RTT Key Update secrets, phase bits, previous read keys, and AEAD limit counters. */
class AcrQuicTx__QKeyUp {
  constructor(txSec, rxSec, txPhase, rxPhase, updates, firstTxPn, firstRxPn, prevRxKey, prevRxIv, txPkts, rxFails, integLimit, confLimit) {
    this.txSec = txSec;
    this.rxSec = rxSec;
    this.txPhase = txPhase;
    this.rxPhase = rxPhase;
    this.updates = updates;
    this.firstTxPn = firstTxPn;
    this.firstRxPn = firstRxPn;
    this.prevRxKey = prevRxKey;
    this.prevRxIv = prevRxIv;
    this.txPkts = txPkts;
    this.rxFails = rxFails;
    this.integLimit = integLimit;
    this.confLimit = confLimit;
    Object.freeze(this);
  }
}

/** Outcome of 1-RTT short-header unprotect: status 0 auth failure, 1 current/prev phase ok, 2 key update committed. */
class AcrQuicTx__KuOpenRes {
  constructor(status, pn, payload, b0, ku, rxKey, rxIv, rotateTx) {
    this.status = status;
    this.pn = pn;
    this.payload = payload;
    this.b0 = b0;
    this.ku = ku;
    this.rxKey = rxKey;
    this.rxIv = rxIv;
    this.rotateTx = rotateTx;
    Object.freeze(this);
  }
}

/** Empty Key Update state before 1-RTT keys are installed. */
/** @returns {AcrQuicTx__QKeyUp} */
function acr_quic_tx__kuEmpty() {
  return acr_quic_tx__makeQkeyup("", "", 0n, 0n, 0n, -1n, 0n, "", "", 0n, 0n, 4503599627370496n, 8388608n);
}

/** Initialize 1-RTT Key Update state from the initial application traffic secrets and negotiated cipher. */
/** @param {bigint} cipher @param {string} txSec @param {string} rxSec @returns {AcrQuicTx__QKeyUp} */
function acr_quic_tx__kuInit(cipher, txSec, rxSec) {
  return acr_quic_tx__makeQkeyup(
    txSec,
    rxSec,
    0n,
    0n,
    0n,
    0n,
    0n,
    "",
    "",
    0n,
    0n,
    qc.quicAeadIntegLimit(cipher),
    qc.quicAeadConfLimit(cipher)
  );
}

/**
 * True when this endpoint is permitted to initiate a Key Update (RFC 9001 Section 6.2): no local update
 * is still awaiting peer confirmation and at least one packet from the current phase was acknowledged.
 */
/** @param {AcrQuicTx__QKeyUp} ku @param {bigint} largestAcked @returns {boolean} */
function acr_quic_tx__kuCanInitiate(ku, largestAcked) {
  return (
    al_truthy(qc.quicSecretLenOk(acr_quic_tx__qkeyupTxSec(ku)))
      ? (
        al_bool((acr_quic_tx__qkeyupTxPhase(ku) === acr_quic_tx__qkeyupRxPhase(ku))) &&
        (
          al_bool((acr_quic_tx__qkeyupFirstTxPn(ku) >= 0n)) &&
          al_bool((largestAcked >= acr_quic_tx__qkeyupFirstTxPn(ku)))
        )
      )
      : null
  );
}

/** Discard previous-phase 1-RTT receive keys once the 3-PTO reordering window expires (RFC 9001 Section 6.5). */
/** @param {AcrQuicTx__QKeyUp} ku @returns {AcrQuicTx__QKeyUp} */
function acr_quic_tx__kuClearPrev(ku) {
  if ((al_len(acr_quic_tx__qkeyupPrevRxKey(ku)) === 0n)) {
    return ku;
  } else {
    return acr_quic_tx__qkeyupWithPrevRxIv(acr_quic_tx__qkeyupWithPrevRxKey(ku, ""), "");
  }
}

/**
 * Derive (key . iv) for a rotated 1-RTT application secret under its hash (HKDF-SHA384 for a 48-byte
 * TLS_AES_256_GCM_SHA384 secret, else HKDF-SHA256); the header protection key never changes.
 */
/** @param {bigint} cipher @param {string} sec @returns {[string, string]} */
function acr_quic_tx__kuDeriveKeyIv(cipher, sec) {
  return cons(
    qc.quicHkdfLabel(sec, "quic key", qc.quicKeyLen(cipher)),
    qc.quicHkdfLabel(sec, "quic iv", 12n)
  );
}

/** Advance local 1-RTT write keys to the next key phase, returning (updated-ku . (new-key . new-iv)). */
/** @param {AcrQuicTx__QKeyUp} ku @param {bigint} cipher @param {bigint} nextPn @returns {[AcrQuicTx__QKeyUp, [string, string]]} */
function acr_quic_tx__kuRotateTx(ku, cipher, nextPn) {
  const ns = qc.quicNextAppSecret(acr_quic_tx__qkeyupTxSec(ku));
  const kv = acr_quic_tx__kuDeriveKeyIv(cipher, ns);
  const np = (acr_quic_tx__qkeyupTxPhase(ku) ^ 1n);
  const ku2 = acr_quic_tx__makeQkeyup(
    ns,
    acr_quic_tx__qkeyupRxSec(ku),
    np,
    acr_quic_tx__qkeyupRxPhase(ku),
    acr_quic_tx__qkeyupUpdates(ku),
    nextPn,
    acr_quic_tx__qkeyupFirstRxPn(ku),
    acr_quic_tx__qkeyupPrevRxKey(ku),
    acr_quic_tx__qkeyupPrevRxIv(ku),
    0n,
    acr_quic_tx__qkeyupRxFails(ku),
    acr_quic_tx__qkeyupIntegLimit(ku),
    acr_quic_tx__qkeyupConfLimit(ku)
  );
  return cons(ku2, kv);
}

/** Increment the count of packets encrypted under the current 1-RTT write key. */
/** @param {AcrQuicTx__QKeyUp} ku @returns {AcrQuicTx__QKeyUp} */
function acr_quic_tx__kuIncTxPkts(ku) {
  return acr_quic_tx__qkeyupWithTxPkts(ku, al_wrap((acr_quic_tx__qkeyupTxPkts(ku) + 1n)));
}

/** Record one 1-RTT AEAD authentication failure without mutating any key material or phase state. */
// local
/** @param {AcrQuicTx__QKeyUp} ku @returns {AcrQuicTx__KuOpenRes} */
function acr_quic_tx__kuFail(ku) {
  return acr_quic_tx__makeKuopenres(
    0n,
    -1n,
    "",
    0n,
    acr_quic_tx__qkeyupWithRxFails(ku, al_wrap((acr_quic_tx__qkeyupRxFails(ku) + 1n))),
    "",
    "",
    null
  );
}

/** Pre-derive the next-phase 1-RTT receive (secret . (key . iv)) once per epoch so forged flipped-phase packets do 0 HKDF work. */
/** @param {bigint} cipher @param {string} rxSec @returns {[string, [string, string]]} */
function acr_quic_tx__kuPrecomputeNextRx(cipher, rxSec) {
  if ((!al_truthy(qc.quicSecretLenOk(rxSec)))) {
    return cons("", cons("", ""));
  } else {
    const ns = qc.quicNextAppSecret(rxSec);
    const kv = acr_quic_tx__kuDeriveKeyIv(cipher, ns);
    return cons(ns, kv);
  }
}

/**
 * Unprotect a 1-RTT short header packet with RFC 9001 Section 6 Key Update and Section 6.4 out-of-order
 * previous-phase key retention; AEAD authentication MUST succeed before any key update is committed.
 * Uses precomputed next-phase (n-sec, n-key, n-iv) when provided so unauthenticated packets never trigger HKDF.
 */
/** @param {AcrQuicTx__QKeyUp} ku @param {bigint} cipher @param {string} pkt @param {bigint} pnoff @param {bigint} end @param {string} curKey @param {string} curIv @param {string} hp @param {bigint} largest @param {string} nSec @param {string} nKey @param {string} nIv @returns {AcrQuicTx__KuOpenRes} */
function acr_quic_tx__kuUnprotect1rttCached(ku, cipher, pkt, pnoff, end, curKey, curIv, hp, largest, nSec, nKey, nIv) {
  const u = qc.unmaskShortCipher(cipher, pkt, pnoff, end, hp, largest);
  if ((u === null)) {
    return acr_quic_tx__kuFail(ku);
  } else {
    const pn = qc.unmaskedshortPn(u);
    const b0 = qc.unmaskedshortB0(u);
    const kp = ((b0 >> 2n) & 1n);
    const rxp = acr_quic_tx__qkeyupRxPhase(ku);
    if ((kp === rxp)) {
      const pt = qc.openShortUnmasked(cipher, pkt, u, end, curKey, curIv);
      if ((pt === null)) {
        return acr_quic_tx__kuFail(ku);
      } else {
        const ku2 = ((pn < acr_quic_tx__qkeyupFirstRxPn(ku)) ? acr_quic_tx__qkeyupWithFirstRxPn(ku, pn) : ku);
        return acr_quic_tx__makeKuopenres(1n, pn, pt, b0, ku2, "", "", null);
      }
    } else if ((pn < acr_quic_tx__qkeyupFirstRxPn(ku))) {
      if ((al_len(acr_quic_tx__qkeyupPrevRxKey(ku)) > 0n)) {
        const pt = qc.openShortUnmasked(
          cipher,
          pkt,
          u,
          end,
          acr_quic_tx__qkeyupPrevRxKey(ku),
          acr_quic_tx__qkeyupPrevRxIv(ku)
        );
        if ((pt === null)) {
          return acr_quic_tx__kuFail(ku);
        } else {
          return acr_quic_tx__makeKuopenres(1n, pn, pt, b0, ku, "", "", null);
        }
      } else {
        return acr_quic_tx__kuFail(ku);
      }
    } else if ((!al_truthy(qc.quicSecretLenOk(acr_quic_tx__qkeyupRxSec(ku))))) {
      return acr_quic_tx__kuFail(ku);
    } else {
      const useCache = (al_bool((al_len(nSec) > 0n)) && (al_bool((al_len(nKey) > 0n)) && al_bool((al_len(nIv) > 0n))));
      const ns = (al_truthy(useCache) ? nSec : qc.quicNextAppSecret(acr_quic_tx__qkeyupRxSec(ku)));
      const nk = (al_truthy(useCache) ? nKey : head(acr_quic_tx__kuDeriveKeyIv(cipher, ns)));
      const niv = (al_truthy(useCache) ? nIv : tail(acr_quic_tx__kuDeriveKeyIv(cipher, ns)));
      const pt = qc.openShortUnmasked(cipher, pkt, u, end, nk, niv);
      if ((pt === null)) {
        return acr_quic_tx__kuFail(ku);
      } else {
        const rotTx = al_bool((!(acr_quic_tx__qkeyupTxPhase(ku) === kp)));
        const ku2 = acr_quic_tx__makeQkeyup(
          acr_quic_tx__qkeyupTxSec(ku),
          ns,
          acr_quic_tx__qkeyupTxPhase(ku),
          kp,
          al_wrap((acr_quic_tx__qkeyupUpdates(ku) + 1n)),
          acr_quic_tx__qkeyupFirstTxPn(ku),
          pn,
          curKey,
          curIv,
          acr_quic_tx__qkeyupTxPkts(ku),
          acr_quic_tx__qkeyupRxFails(ku),
          acr_quic_tx__qkeyupIntegLimit(ku),
          acr_quic_tx__qkeyupConfLimit(ku)
        );
        return acr_quic_tx__makeKuopenres(2n, pn, pt, b0, ku2, nk, niv, rotTx);
      }
    }
  }
}

/** Unprotect a 1-RTT short header packet without a precomputed next-phase key cache (derives on demand). */
/** @param {AcrQuicTx__QKeyUp} ku @param {bigint} cipher @param {string} pkt @param {bigint} pnoff @param {bigint} end @param {string} curKey @param {string} curIv @param {string} hp @param {bigint} largest @returns {AcrQuicTx__KuOpenRes} */
function acr_quic_tx__kuUnprotect1rtt(ku, cipher, pkt, pnoff, end, curKey, curIv, hp, largest) {
  return acr_quic_tx__kuUnprotect1rttCached(ku, cipher, pkt, pnoff, end, curKey, curIv, hp, largest, "", "", "");
}

/** Live 1-RTT connection key state backed by non-moving wipeable SecretSlots (zero GC traffic secrets/keys). */
class AcrQuicTx__QSlotKu {
  constructor(cipher, txSecSl, rxSecSl, txPhase, rxPhase, updates, firstTxPn, firstRxPn, txKeySl, txIv, txHpSl, txHp, rxKeySl, rxIv, rxHpSl, rxHp, prevRxKeySl, prevRxIv, nextRxSecSl, nextRxKeySl, nextRxIv, txPkts, rxFails, integLimit, confLimit) {
    this.cipher = cipher;
    this.txSecSl = txSecSl;
    this.rxSecSl = rxSecSl;
    this.txPhase = txPhase;
    this.rxPhase = rxPhase;
    this.updates = updates;
    this.firstTxPn = firstTxPn;
    this.firstRxPn = firstRxPn;
    this.txKeySl = txKeySl;
    this.txIv = txIv;
    this.txHpSl = txHpSl;
    this.txHp = txHp;
    this.rxKeySl = rxKeySl;
    this.rxIv = rxIv;
    this.rxHpSl = rxHpSl;
    this.rxHp = rxHp;
    this.prevRxKeySl = prevRxKeySl;
    this.prevRxIv = prevRxIv;
    this.nextRxSecSl = nextRxSecSl;
    this.nextRxKeySl = nextRxKeySl;
    this.nextRxIv = nextRxIv;
    this.txPkts = txPkts;
    this.rxFails = rxFails;
    this.integLimit = integLimit;
    this.confLimit = confLimit;
    Object.freeze(this);
  }
}

/** Outcome of 1-RTT SecretSlot unprotect: status 0 auth fail, 1 cur/prev ok, 2 candidate KU authenticated. */
class AcrQuicTx__SkuOpenRes {
  constructor(status, pn, payload, b0, ku, rotateTx) {
    this.status = status;
    this.pn = pn;
    this.payload = payload;
    this.b0 = b0;
    this.ku = ku;
    this.rotateTx = rotateTx;
    Object.freeze(this);
  }
}

/** RFC 8446 / 9001 HkdfLabel wire encoding for secret-slot-hkdf-expand / -iv12. */
// local
/** @param {bigint} outLen @param {string} label @returns {string} */
function acr_quic_tx__skuHkdfInfo(outLen, label) {
  const full = ("tls13 " + label);
  return (bytesByte(((outLen >> 8n) & 255n)) + bytesByte((outLen & 255n)) + bytesByte(al_len(full)) + full + bytesByte(0n));
}

/** Hash algorithm ID (1=SHA-256, 2=SHA-384) and secret length (32/48) for cipher. */
// local
/** @param {bigint} cipher @returns {bigint} */
function acr_quic_tx__skuHalg(cipher) {
  if ((cipher === qc.cipherAes256Gcm())) {
    return 2n;
  } else {
    return 1n;
  }
}

/** Secret length in bytes (48 for AES-256-GCM-SHA384, 32 otherwise). */
// local
/** @param {bigint} cipher @returns {bigint} */
function acr_quic_tx__skuSeclen(cipher) {
  if ((cipher === qc.cipherAes256Gcm())) {
    return 48n;
  } else {
    return 32n;
  }
}

/** Wipe a SecretSlot handle if positive and live. */
// local
/** @param {bigint} h @returns {boolean} */
function acr_quic_tx__wipeIf(h) {
  if (((h > 0n) && al_truthy(secretSlotLiveP(h)))) {
    return secretSlotWipeBang(h);
  } else {
    return null;
  }
}

/** Empty SecretSlot 1-RTT key state prior to handshake completion. */
/** @returns {AcrQuicTx__QSlotKu} */
function acr_quic_tx__skuEmpty() {
  return acr_quic_tx__makeQslotku(
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    -1n,
    0n,
    0n,
    "",
    0n,
    "",
    0n,
    "",
    0n,
    "",
    0n,
    "",
    0n,
    0n,
    "",
    0n,
    0n,
    4503599627370496n,
    8388608n
  );
}

/** True iff live 1-RTT TX and RX AEAD SecretSlots are installed. */
/** @param {AcrQuicTx__QSlotKu} sk @returns {boolean} */
function acr_quic_tx__skuLiveP(sk) {
  return (
    (acr_quic_tx__qslotkuTxKeySl(sk) > 0n)
      ? (
        al_truthy(secretSlotLiveP(acr_quic_tx__qslotkuTxKeySl(sk)))
          ? (
            (acr_quic_tx__qslotkuRxKeySl(sk) > 0n)
              ? secretSlotLiveP(acr_quic_tx__qslotkuRxKeySl(sk))
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Initialize QSlotKu from initial 1-RTT application traffic secrets, moving all keys/secrets into SecretSlots
 * and precomputing the next RX key phase directly SecretSlot -> SecretSlot.
 */
/** @param {bigint} cipher @param {string} txSec @param {string} rxSec @returns {AcrQuicTx__QSlotKu} */
function acr_quic_tx__skuInit(cipher, txSec, rxSec) {
  const halg = ((al_len(rxSec) === 48n) ? 2n : 1n);
  const hl = al_len(rxSec);
  const kl = qc.quicKeyLen(cipher);
  const tSs = secretSlotFromBytes(txSec);
  const rSs = secretSlotFromBytes(rxSec);
  const tKs = secretSlotHkdfExpand(halg, tSs, acr_quic_tx__skuHkdfInfo(kl, "quic key"), kl);
  const tIv = secretSlotHkdfIv12(halg, tSs, acr_quic_tx__skuHkdfInfo(12n, "quic iv"));
  const rKs = secretSlotHkdfExpand(halg, rSs, acr_quic_tx__skuHkdfInfo(kl, "quic key"), kl);
  const rIv = secretSlotHkdfIv12(halg, rSs, acr_quic_tx__skuHkdfInfo(12n, "quic iv"));
  const aes128 = al_bool((cipher === qc.cipherAes128Gcm()));
  const tHps = (
    al_truthy(aes128)
      ? secretSlotHkdfExpand(halg, tSs, acr_quic_tx__skuHkdfInfo(16n, "quic hp"), 16n)
      : 0n
  );
  const tHp = (al_truthy(aes128) ? "" : qc.quicHkdfLabel(txSec, "quic hp", kl));
  const rHps = (
    al_truthy(aes128)
      ? secretSlotHkdfExpand(halg, rSs, acr_quic_tx__skuHkdfInfo(16n, "quic hp"), 16n)
      : 0n
  );
  const rHp = (al_truthy(aes128) ? "" : qc.quicHkdfLabel(rxSec, "quic hp", kl));
  const nrSs = secretSlotHkdfExpand(halg, rSs, acr_quic_tx__skuHkdfInfo(hl, "quic ku"), hl);
  const nrKs = secretSlotHkdfExpand(halg, nrSs, acr_quic_tx__skuHkdfInfo(kl, "quic key"), kl);
  const nrIv = secretSlotHkdfIv12(halg, nrSs, acr_quic_tx__skuHkdfInfo(12n, "quic iv"));
  return acr_quic_tx__makeQslotku(
    cipher,
    tSs,
    rSs,
    0n,
    0n,
    0n,
    0n,
    0n,
    tKs,
    tIv,
    tHps,
    tHp,
    rKs,
    rIv,
    rHps,
    rHp,
    0n,
    "",
    nrSs,
    nrKs,
    nrIv,
    0n,
    0n,
    qc.quicAeadIntegLimit(cipher),
    qc.quicAeadConfLimit(cipher)
  );
}

/** True when local 1-RTT Key Update initiation is permitted per RFC 9001 Section 6.2. */
/** @param {AcrQuicTx__QSlotKu} sk @param {bigint} largestAcked @returns {boolean} */
function acr_quic_tx__skuCanInitiate(sk, largestAcked) {
  return (
    al_truthy(acr_quic_tx__skuLiveP(sk))
      ? (
        (acr_quic_tx__qslotkuTxSecSl(sk) > 0n)
          ? (
            al_truthy(secretSlotLiveP(acr_quic_tx__qslotkuTxSecSl(sk)))
              ? (
                al_bool((acr_quic_tx__qslotkuTxPhase(sk) === acr_quic_tx__qslotkuRxPhase(sk))) &&
                (
                  al_bool((acr_quic_tx__qslotkuFirstTxPn(sk) >= 0n)) &&
                  al_bool((largestAcked >= acr_quic_tx__qslotkuFirstTxPn(sk)))
                )
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Deterministically wipe and clear previous-phase 1-RTT RX SecretSlot once 3-PTO window expires. */
/** @param {AcrQuicTx__QSlotKu} sk @returns {AcrQuicTx__QSlotKu} */
function acr_quic_tx__skuClearPrevBang(sk) {
  const psl = acr_quic_tx__qslotkuPrevRxKeySl(sk);
  if ((psl <= 0n)) {
    return sk;
  } else {
    const _w = acr_quic_tx__wipeIf(psl);
    return acr_quic_tx__qslotkuWithPrevRxIv(acr_quic_tx__qslotkuWithPrevRxKeySl(sk, 0n), "");
  }
}

/** Advance local 1-RTT TX SecretSlots to the next key phase directly SecretSlot -> SecretSlot, wiping old TX slots. */
/** @param {AcrQuicTx__QSlotKu} sk @param {bigint} nextPn @returns {AcrQuicTx__QSlotKu} */
function acr_quic_tx__skuRotateTxBang(sk, nextPn) {
  const cipher = acr_quic_tx__qslotkuCipher(sk);
  const oldSs = acr_quic_tx__qslotkuTxSecSl(sk);
  const oldKs = acr_quic_tx__qslotkuTxKeySl(sk);
  const hl = acr_quic_tx__skuSeclen(cipher);
  const halg = acr_quic_tx__skuHalg(cipher);
  const kl = qc.quicKeyLen(cipher);
  const nss = secretSlotHkdfExpand(halg, oldSs, acr_quic_tx__skuHkdfInfo(hl, "quic ku"), hl);
  const nks = secretSlotHkdfExpand(halg, nss, acr_quic_tx__skuHkdfInfo(kl, "quic key"), kl);
  const niv = secretSlotHkdfIv12(halg, nss, acr_quic_tx__skuHkdfInfo(12n, "quic iv"));
  const _w1 = acr_quic_tx__wipeIf(oldKs);
  const _w2 = acr_quic_tx__wipeIf(oldSs);
  return acr_quic_tx__makeQslotku(
    cipher,
    nss,
    acr_quic_tx__qslotkuRxSecSl(sk),
    (acr_quic_tx__qslotkuTxPhase(sk) ^ 1n),
    acr_quic_tx__qslotkuRxPhase(sk),
    acr_quic_tx__qslotkuUpdates(sk),
    nextPn,
    acr_quic_tx__qslotkuFirstRxPn(sk),
    nks,
    niv,
    acr_quic_tx__qslotkuTxHpSl(sk),
    acr_quic_tx__qslotkuTxHp(sk),
    acr_quic_tx__qslotkuRxKeySl(sk),
    acr_quic_tx__qslotkuRxIv(sk),
    acr_quic_tx__qslotkuRxHpSl(sk),
    acr_quic_tx__qslotkuRxHp(sk),
    acr_quic_tx__qslotkuPrevRxKeySl(sk),
    acr_quic_tx__qslotkuPrevRxIv(sk),
    acr_quic_tx__qslotkuNextRxSecSl(sk),
    acr_quic_tx__qslotkuNextRxKeySl(sk),
    acr_quic_tx__qslotkuNextRxIv(sk),
    0n,
    acr_quic_tx__qslotkuRxFails(sk),
    acr_quic_tx__qslotkuIntegLimit(sk),
    acr_quic_tx__qslotkuConfLimit(sk)
  );
}

/** Increment the count of packets encrypted under the current 1-RTT TX SecretSlot. */
/** @param {AcrQuicTx__QSlotKu} sk @returns {AcrQuicTx__QSlotKu} */
function acr_quic_tx__skuIncTxPkts(sk) {
  return acr_quic_tx__qslotkuWithTxPkts(sk, al_wrap((acr_quic_tx__qslotkuTxPkts(sk) + 1n)));
}

/** Record one 1-RTT AEAD authentication failure without mutating any SecretSlot. */
// local
/** @param {AcrQuicTx__QSlotKu} sk @returns {AcrQuicTx__SkuOpenRes} */
function acr_quic_tx__skuFail(sk) {
  return acr_quic_tx__makeSkuopenres(
    0n,
    -1n,
    "",
    0n,
    acr_quic_tx__qslotkuWithRxFails(sk, al_wrap((acr_quic_tx__qslotkuRxFails(sk) + 1n))),
    null
  );
}

/**
 * Unprotect a 1-RTT packet using SecretSlot current/prev/next keys WITHOUT committing a candidate Key Update
 * until caller passes state/reserved-bit/dup-PN checks (zero SecretSlot mutation on rejected candidate).
 */
/** @param {AcrQuicTx__QSlotKu} sk @param {string} pkt @param {bigint} pnoff @param {bigint} end @param {bigint} largest @returns {AcrQuicTx__SkuOpenRes} */
function acr_quic_tx__skuUnprotect1rtt(sk, pkt, pnoff, end, largest) {
  if ((!al_truthy(acr_quic_tx__skuLiveP(sk)))) {
    return acr_quic_tx__skuFail(sk);
  } else {
    const cipher = acr_quic_tx__qslotkuCipher(sk);
    const u = qc.unmaskShortSlotCipher(
      cipher,
      pkt,
      pnoff,
      end,
      acr_quic_tx__qslotkuRxHpSl(sk),
      acr_quic_tx__qslotkuRxHp(sk),
      largest
    );
    if ((u === null)) {
      return acr_quic_tx__skuFail(sk);
    } else {
      const pn = qc.unmaskedshortPn(u);
      const b0 = qc.unmaskedshortB0(u);
      const kp = ((b0 >> 2n) & 1n);
      const rxp = acr_quic_tx__qslotkuRxPhase(sk);
      if ((kp === rxp)) {
        const pt = qc.openShortSlotUnmasked(
          cipher,
          pkt,
          u,
          end,
          acr_quic_tx__qslotkuRxKeySl(sk),
          acr_quic_tx__qslotkuRxIv(sk)
        );
        if ((pt === null)) {
          return acr_quic_tx__skuFail(sk);
        } else {
          const sk2 = ((pn < acr_quic_tx__qslotkuFirstRxPn(sk)) ? acr_quic_tx__qslotkuWithFirstRxPn(sk, pn) : sk);
          return acr_quic_tx__makeSkuopenres(1n, pn, pt, b0, sk2, null);
        }
      } else if ((pn < acr_quic_tx__qslotkuFirstRxPn(sk))) {
        if ((acr_quic_tx__qslotkuPrevRxKeySl(sk) > 0n)) {
          const pt = qc.openShortSlotUnmasked(
            cipher,
            pkt,
            u,
            end,
            acr_quic_tx__qslotkuPrevRxKeySl(sk),
            acr_quic_tx__qslotkuPrevRxIv(sk)
          );
          if ((pt === null)) {
            return acr_quic_tx__skuFail(sk);
          } else {
            return acr_quic_tx__makeSkuopenres(1n, pn, pt, b0, sk, null);
          }
        } else {
          return acr_quic_tx__skuFail(sk);
        }
      } else if (((acr_quic_tx__qslotkuNextRxKeySl(sk) <= 0n) ||
        (!al_truthy(secretSlotLiveP(acr_quic_tx__qslotkuNextRxKeySl(sk)))))) {
        return acr_quic_tx__skuFail(sk);
      } else {
        const pt = qc.openShortSlotUnmasked(
          cipher,
          pkt,
          u,
          end,
          acr_quic_tx__qslotkuNextRxKeySl(sk),
          acr_quic_tx__qslotkuNextRxIv(sk)
        );
        if ((pt === null)) {
          return acr_quic_tx__skuFail(sk);
        } else {
          return acr_quic_tx__makeSkuopenres(
            2n,
            pn,
            pt,
            b0,
            sk,
            al_bool((!(acr_quic_tx__qslotkuTxPhase(sk) === kp)))
          );
        }
      }
    }
  }
}

/**
 * Commit an authenticated candidate 1-RTT Key Update: wipes old rx-sec & old prev-rx-key SecretSlots,
 * moves current rx-key into prev-rx-key, promotes next-rx -> current, precomputes fresh next-rx directly
 * SecretSlot -> SecretSlot, and rotates TX if rotate-tx is true.
 */
/** @param {AcrQuicTx__QSlotKu} sk @param {bigint} pn @param {boolean} rotTx @param {bigint} nextTxPn @returns {AcrQuicTx__QSlotKu} */
function acr_quic_tx__skuCommitRxBang(sk, pn, rotTx, nextTxPn) {
  const cipher = acr_quic_tx__qslotkuCipher(sk);
  const hl = acr_quic_tx__skuSeclen(cipher);
  const halg = acr_quic_tx__skuHalg(cipher);
  const kl = qc.quicKeyLen(cipher);
  const newRxSs = acr_quic_tx__qslotkuNextRxSecSl(sk);
  const newRxKs = acr_quic_tx__qslotkuNextRxKeySl(sk);
  const newRxIv = acr_quic_tx__qslotkuNextRxIv(sk);
  const _w1 = acr_quic_tx__wipeIf(acr_quic_tx__qslotkuRxSecSl(sk));
  const _w2 = acr_quic_tx__wipeIf(acr_quic_tx__qslotkuPrevRxKeySl(sk));
  const nnSs = secretSlotHkdfExpand(halg, newRxSs, acr_quic_tx__skuHkdfInfo(hl, "quic ku"), hl);
  const nnKs = secretSlotHkdfExpand(halg, nnSs, acr_quic_tx__skuHkdfInfo(kl, "quic key"), kl);
  const nnIv = secretSlotHkdfIv12(halg, nnSs, acr_quic_tx__skuHkdfInfo(12n, "quic iv"));
  const sk1 = acr_quic_tx__makeQslotku(
    cipher,
    acr_quic_tx__qslotkuTxSecSl(sk),
    newRxSs,
    acr_quic_tx__qslotkuTxPhase(sk),
    (acr_quic_tx__qslotkuRxPhase(sk) ^ 1n),
    al_wrap((acr_quic_tx__qslotkuUpdates(sk) + 1n)),
    acr_quic_tx__qslotkuFirstTxPn(sk),
    pn,
    acr_quic_tx__qslotkuTxKeySl(sk),
    acr_quic_tx__qslotkuTxIv(sk),
    acr_quic_tx__qslotkuTxHpSl(sk),
    acr_quic_tx__qslotkuTxHp(sk),
    newRxKs,
    newRxIv,
    acr_quic_tx__qslotkuRxHpSl(sk),
    acr_quic_tx__qslotkuRxHp(sk),
    acr_quic_tx__qslotkuRxKeySl(sk),
    acr_quic_tx__qslotkuRxIv(sk),
    nnSs,
    nnKs,
    nnIv,
    acr_quic_tx__qslotkuTxPkts(sk),
    acr_quic_tx__qslotkuRxFails(sk),
    acr_quic_tx__qslotkuIntegLimit(sk),
    acr_quic_tx__qslotkuConfLimit(sk)
  );
  if (al_truthy(rotTx)) {
    return acr_quic_tx__skuRotateTxBang(sk1, nextTxPn);
  } else {
    return sk1;
  }
}

/** Protect a 1-RTT short header packet directly from QSlotKu TX SecretSlots (optional 1200 B path padding). */
/** @param {AcrQuicTx__QSlotKu} sk @param {string} dcid @param {bigint} pn @param {bigint} la @param {string} raw @param {boolean} padPath @returns {string} */
function acr_quic_tx__skuProtect1rtt(sk, dcid, pn, la, raw, padPath) {
  if ((!al_truthy(acr_quic_tx__skuLiveP(sk)))) {
    return "";
  } else {
    const payload = (al_truthy(padPath) ? w.padShort1200(raw, al_len(dcid), pn, la) : raw);
    return qc.protectShortSlotCipher(
      acr_quic_tx__qslotkuCipher(sk),
      acr_quic_tx__qslotkuTxPhase(sk),
      dcid,
      pn,
      la,
      payload,
      acr_quic_tx__qslotkuTxKeySl(sk),
      acr_quic_tx__qslotkuTxIv(sk),
      acr_quic_tx__qslotkuTxHpSl(sk),
      acr_quic_tx__qslotkuTxHp(sk)
    );
  }
}

/** Build a padded migration probe packet directly from QSlotKu TX SecretSlots if anti-amplification permits. */
/** @param {qcc.Qpath} p1 @param {AcrQuicTx__QSlotKu} sk @param {string} dcid @param {bigint} pn @param {bigint} la @param {string} raw @returns {[qcc.Qpath, boolean]} */
function acr_quic_tx__skuMigFinishProbe(p1, sk, dcid, pn, la, raw) {
  const ppkt = acr_quic_tx__skuProtect1rtt(sk, dcid, pn, la, raw, qcc.pathAmpOk(p1, 1200n));
  const ok = ((al_len(ppkt) > 0n) ? qcc.pathAmpOk(p1, al_len(ppkt)) : null);
  return cons((al_truthy(ok) ? qcc.qpathWithProbe(qcc.pathAddTx(p1, al_len(ppkt)), ppkt) : p1), ok);
}

/** Deterministically wipe (store-rel + fence) every live SecretSlot owned by QSlotKu. */
/** @param {AcrQuicTx__QSlotKu} sk @returns {AcrQuicTx__QSlotKu} */
function acr_quic_tx__skuWipeBang(sk) {
  const _1 = acr_quic_tx__wipeIf(acr_quic_tx__qslotkuTxSecSl(sk));
  const _2 = acr_quic_tx__wipeIf(acr_quic_tx__qslotkuRxSecSl(sk));
  const _3 = acr_quic_tx__wipeIf(acr_quic_tx__qslotkuTxKeySl(sk));
  const _4 = acr_quic_tx__wipeIf(acr_quic_tx__qslotkuRxKeySl(sk));
  const _5 = acr_quic_tx__wipeIf(acr_quic_tx__qslotkuPrevRxKeySl(sk));
  const _6 = acr_quic_tx__wipeIf(acr_quic_tx__qslotkuNextRxSecSl(sk));
  const _7 = acr_quic_tx__wipeIf(acr_quic_tx__qslotkuNextRxKeySl(sk));
  const _8 = acr_quic_tx__wipeIf(acr_quic_tx__qslotkuTxHpSl(sk));
  const _9 = acr_quic_tx__wipeIf(acr_quic_tx__qslotkuRxHpSl(sk));
  return acr_quic_tx__skuEmpty();
}

/** Outcome of processing one TLS 1.3 handshake message inside QUIC CRYPTO frames. */
class AcrQuicTx__HsStepRes {
  constructor(err, reason, hs, flow, c0, c1, hsTx, hsRx, apTx, apRx, est, discard) {
    this.err = err;
    this.reason = reason;
    this.hs = hs;
    this.flow = flow;
    this.c0 = c0;
    this.c1 = c1;
    this.hsTx = hsTx;
    this.hsRx = hsRx;
    this.apTx = apTx;
    this.apRx = apRx;
    this.est = est;
    this.discard = discard;
    Object.freeze(this);
  }
}

/** Construct an error handshake step result. */
// local
/** @param {bigint} code @param {string} reason @param {w.Qhs} hs @param {w.Qflow} fl @returns {AcrQuicTx__HsStepRes} */
function acr_quic_tx__hsErr(code, reason, hs, fl) {
  return acr_quic_tx__makeHsstepres(code, reason, hs, fl, "", "", "", "", "", "", null, 0n);
}

/** Construct a successful handshake step result updating only hs and flow. */
// local
/** @param {w.Qhs} hs @param {w.Qflow} fl @returns {AcrQuicTx__HsStepRes} */
function acr_quic_tx__hsOk(hs, fl) {
  return acr_quic_tx__makeHsstepres(-1n, "", hs, fl, "", "", "", "", "", "", null, 0n);
}

/**
 * Drop ephemeral private material, handshake secrets, and transcript once handshake completes so live QHs cannot
 * reconstruct initial 1-RTT secrets after key updates.
 */
// local
/** @param {w.Qhs} hs @param {bigint} step @returns {w.Qhs} */
function acr_quic_tx__qhsScrub(hs, step) {
  return w.makeQhs("", "", "", "", "", "", "", w.qhsPeerKey(hs), step, w.qhsCipher(hs), w.qhsCipherPref(hs));
}

/** Client: ServerHello -> cipher suite, X25519/X25519MLKEM768 secret, handshake traffic secrets. */
// local
/** @param {w.Qhs} hs @param {w.Qflow} fl @param {string} body @param {string} raw @returns {AcrQuicTx__HsStepRes} */
function acr_quic_tx__hsCliSh(hs, fl, body, raw) {
  const sh = qc.tlsParseSh(body, w.qhsCipherPref(hs));
  if ((sh === null)) {
    return acr_quic_tx__hsErr(306n, "bad ServerHello", hs, fl);
  } else {
    const cipher = head(sh);
    const shared = qc.quicCliKex(w.qhsPriv(hs), tail(sh));
    if ((al_len(shared) === 0n)) {
      return acr_quic_tx__hsErr(303n, "degenerate key share", hs, fl);
    } else {
      const tr = (w.qhsTranscript(hs) + raw);
      const sec = w.hsSecrets(shared, tc.tlsTh(cipher, tr));
      const hs2 = w.qhsWithPriv(
        w.qhsWithCipher(
          w.qhsWithStep(
            w.qhsWithSHs(
              w.qhsWithCHs(w.qhsWithHsSecret(w.qhsWithTranscript(hs, tr), nth(0n, sec)), nth(1n, sec)),
              nth(2n, sec)
            ),
            1n
          ),
          cipher
        ),
        ""
      );
      return acr_quic_tx__makeHsstepres(-1n, "", hs2, fl, "", "", nth(1n, sec), nth(2n, sec), "", "", null, 0n);
    }
  }
}

/** Client: EncryptedExtensions -> ALPN check and peer transport parameters. */
// local
/** @param {w.Qhs} hs @param {w.Qflow} fl @param {string} alpn @param {string} dcid @param {string} odcid @param {string} body @param {string} raw @returns {AcrQuicTx__HsStepRes} */
function acr_quic_tx__hsCliEe(hs, fl, alpn, dcid, odcid, body, raw) {
  const ee = qc.tlsParseEe(body);
  if ((ee === null)) {
    return acr_quic_tx__hsErr(306n, "bad EncryptedExtensions", hs, fl);
  } else {
    const tpm = w.decodeTp(tail(ee), 0n, new Map());
    if ((!(al_equal(head(ee), alpn)))) {
      return acr_quic_tx__hsErr(376n, "ALPN mismatch", hs, fl);
    } else if ((tpm === null)) {
      return acr_quic_tx__hsErr(8n, "malformed transport parameters", hs, fl);
    } else {
      const fl2 = w.peerTpFlow(tpm, fl, true, dcid, odcid);
      if ((fl2 === null)) {
        return acr_quic_tx__hsErr(8n, "transport parameter error", hs, fl);
      } else {
        return acr_quic_tx__hsOk(w.qhsWithStep(w.qhsWithTranscript(hs, (w.qhsTranscript(hs) + raw)), 2n), fl2);
      }
    }
  }
}

/** Client: Certificate (X.509 DER Ed25519 or ML-DSA-44/65/87) -> extract the leaf public key and verify the pin. */
// local
/** @param {w.Qhs} hs @param {w.Qflow} fl @param {string} pin @param {string} body @param {string} raw @returns {AcrQuicTx__HsStepRes} */
function acr_quic_tx__hsCliCert(hs, fl, pin, body, raw) {
  const ck = qc.tlsParseCertKey(body);
  const pub = ((ck === null) ? "" : tail(ck));
  if ((al_len(pub) === 0n)) {
    return acr_quic_tx__hsErr(298n, "bad certificate", hs, fl);
  } else if (((al_len(pin) > 0n) && (!(al_equal(pin, pub))))) {
    return acr_quic_tx__hsErr(298n, "server key does not match pin", hs, fl);
  } else {
    return acr_quic_tx__hsOk(w.qhsWithStep(w.qhsWithPeerKey(w.qhsWithTranscript(hs, (w.qhsTranscript(hs) + raw)), pub), 3n), fl);
  }
}

/** Client: CertificateVerify -> Ed25519 or ML-DSA proof of possession over the suite's transcript hash. */
// local
/** @param {w.Qhs} hs @param {w.Qflow} fl @param {string} body @param {string} raw @returns {AcrQuicTx__HsStepRes} */
function acr_quic_tx__hsCliCv(hs, fl, body, raw) {
  const th = tc.tlsTh(w.qhsCipher(hs), w.qhsTranscript(hs));
  const cv = qc.tlsParseCv(body);
  if (((cv === null) || (!(al_truthy(qc.quicCvVerify(w.qhsPeerKey(hs), head(cv), tail(cv), th)))))) {
    return acr_quic_tx__hsErr(307n, "CertificateVerify failed", hs, fl);
  } else {
    return acr_quic_tx__hsOk(w.qhsWithStep(w.qhsWithTranscript(hs, (w.qhsTranscript(hs) + raw)), 4n), fl);
  }
}

/** Client: server Finished -> 1-RTT secrets, client Finished, discard Initial space. */
// local
/** @param {w.Qhs} hs @param {w.Qflow} fl @param {string} body @param {string} raw @returns {AcrQuicTx__HsStepRes} */
function acr_quic_tx__hsCliFin(hs, fl, body, raw) {
  const expect = w.finishedMac(w.qhsSHs(hs), tc.tlsTh(w.qhsCipher(hs), w.qhsTranscript(hs)));
  if ((!(al_truthy(w.ctEq(body, expect))))) {
    return acr_quic_tx__hsErr(307n, "server Finished mismatch", hs, fl);
  } else {
    const tr = (w.qhsTranscript(hs) + raw);
    const th = tc.tlsTh(w.qhsCipher(hs), tr);
    const aps = w.apSecrets(w.qhsHsSecret(hs), th);
    const cfin = w.hsWrap(20n, w.finishedMac(w.qhsCHs(hs), th));
    const hs2 = acr_quic_tx__qhsScrub(hs, 5n);
    return acr_quic_tx__makeHsstepres(-1n, "", hs2, fl, "", cfin, "", "", head(aps), tail(aps), true, 1n);
  }
}

/** Server: ClientHello -> ServerHello, full server flight, handshake and 1-RTT traffic secrets. */
// local
/** @param {w.Qhs} hs @param {w.Qflow} fl @param {string} alpn @param {string} seed @param {string} pub @param {string} dcid @param {string} odcid @param {string} localTp @param {string} body @param {string} raw @returns {AcrQuicTx__HsStepRes} */
function acr_quic_tx__hsSrvCh(hs, fl, alpn, seed, pub, dcid, odcid, localTp, body, raw) {
  const ch = qc.tlsParseCh(body, alpn, w.qhsCipherPref(hs));
  if ((!(qc.tlschparsedErr(ch) === 0n))) {
    return acr_quic_tx__hsErr(qc.tlschparsedErr(ch), "bad ClientHello", hs, fl);
  } else {
    const tpm = w.decodeTp(qc.tlschparsedTp(ch), 0n, new Map());
    const kx = qc.quicSrvKex(w.qhsPriv(hs), qc.tlschparsedPeerPub(ch));
    if ((tpm === null)) {
      return acr_quic_tx__hsErr(8n, "malformed transport parameters", hs, fl);
    } else if ((al_len(tail(kx)) === 0n)) {
      return acr_quic_tx__hsErr(303n, "degenerate key share", hs, fl);
    } else if ((!(al_truthy(qc.tlsChSigOffered(body, qc.quicServerScheme(seed, pub)))))) {
      return acr_quic_tx__hsErr(296n, "no common signature algorithm", hs, fl);
    } else {
      const fl2 = w.peerTpFlow(tpm, fl, null, dcid, odcid);
      if ((fl2 === null)) {
        return acr_quic_tx__hsErr(8n, "transport parameter error", hs, fl);
      } else {
        const cipher = qc.tlschparsedCipher(ch);
        const sh = qc.tlsBuildSh(w.qhsRandom(hs), qc.tlschparsedSessionId(ch), cipher, head(kx));
        const tr1 = (raw + sh);
        const sec = w.hsSecrets(tail(kx), tc.tlsTh(cipher, tr1));
        const ee = qc.tlsBuildEe(qc.tlschparsedAlpn(ch), localTp);
        const cert = qc.tlsBuildCert(qc.quicServerCert(seed, pub));
        const tr2 = (tr1 + ee + cert);
        const cv = qc.quicServerCv(
          seed,
          pub,
          tc.tlsTh(cipher, tr2),
          tls.hkdfExpandLabel(w.qhsPriv(hs), "quic mldsa rnd", "", 32n)
        );
        const tr3 = (tr2 + cv);
        const sfin = w.hsWrap(20n, w.finishedMac(nth(2n, sec), tc.tlsTh(cipher, tr3)));
        const tr4 = (tr3 + sfin);
        const aps = w.apSecrets(nth(0n, sec), tc.tlsTh(cipher, tr4));
        const hs2 = w.qhsWithPriv(
          w.qhsWithCipher(
            w.qhsWithStep(
              w.qhsWithSHs(
                w.qhsWithCHs(w.qhsWithHsSecret(w.qhsWithTranscript(hs, tr4), nth(0n, sec)), nth(1n, sec)),
                nth(2n, sec)
              ),
              11n
            ),
            cipher
          ),
          ""
        );
        return acr_quic_tx__makeHsstepres(
          -1n,
          "",
          hs2,
          fl2,
          sh,
          (ee + cert + cv + sfin),
          nth(2n, sec),
          nth(1n, sec),
          tail(aps),
          head(aps),
          null,
          0n
        );
      }
    }
  }
}

/** Server: client Finished -> verify MAC, scrub handshake secrets, and mark handshake established. */
// local
/** @param {w.Qhs} hs @param {w.Qflow} fl @param {string} body @returns {AcrQuicTx__HsStepRes} */
function acr_quic_tx__hsSrvFin(hs, fl, body) {
  const expect = w.finishedMac(w.qhsCHs(hs), tc.tlsTh(w.qhsCipher(hs), w.qhsTranscript(hs)));
  if ((!(al_truthy(w.ctEq(body, expect))))) {
    return acr_quic_tx__hsErr(307n, "client Finished mismatch", hs, fl);
  } else {
    return acr_quic_tx__makeHsstepres(
      -1n,
      "",
      acr_quic_tx__qhsScrub(hs, 12n),
      fl,
      "",
      "",
      "",
      "",
      "",
      "",
      true,
      2n
    );
  }
}

/** Dispatch one complete TLS 1.3 handshake message by role, space, and expected step. */
/** @param {boolean} cl @param {bigint} i @param {bigint} mt @param {w.Qhs} hs @param {w.Qflow} fl @param {string} alpn @param {string} seed @param {string} pub @param {string} dcid @param {string} odcid @param {string} localTp @param {string} body @param {string} raw @returns {AcrQuicTx__HsStepRes} */
function acr_quic_tx__hsStepMsg(cl, i, mt, hs, fl, alpn, seed, pub, dcid, odcid, localTp, body, raw) {
  const step = w.qhsStep(hs);
  if ((al_truthy(cl) && (i === 0n) && (mt === 2n) && (step === 0n))) {
    return acr_quic_tx__hsCliSh(hs, fl, body, raw);
  } else if ((al_truthy(cl) && (i === 1n) && (mt === 8n) && (step === 1n))) {
    return acr_quic_tx__hsCliEe(hs, fl, alpn, dcid, odcid, body, raw);
  } else if ((al_truthy(cl) && (i === 1n) && (mt === 11n) && (step === 2n))) {
    return acr_quic_tx__hsCliCert(hs, fl, pub, body, raw);
  } else if ((al_truthy(cl) && (i === 1n) && (mt === 15n) && (step === 3n))) {
    return acr_quic_tx__hsCliCv(hs, fl, body, raw);
  } else if ((al_truthy(cl) && (i === 1n) && (mt === 20n) && (step === 4n))) {
    return acr_quic_tx__hsCliFin(hs, fl, body, raw);
  } else if (((!al_truthy(cl)) && (i === 0n) && (mt === 1n) && (step === 10n))) {
    return acr_quic_tx__hsSrvCh(hs, fl, alpn, seed, pub, dcid, odcid, localTp, body, raw);
  } else if (((!al_truthy(cl)) && (i === 1n) && (mt === 20n) && (step === 11n))) {
    return acr_quic_tx__hsSrvFin(hs, fl, body);
  } else {
    return acr_quic_tx__hsErr(266n, "unexpected handshake message", hs, fl);
  }
}

/** Result of validating a receive- or send-side stream frame and opening implicit peer streams. */
class AcrQuicTx__StreamPartRes {
  constructor(err, msg, streams, new_, flow) {
    this.err = err;
    this.msg = msg;
    this.streams = streams;
    this.new_ = new_;
    this.flow = flow;
    Object.freeze(this);
  }
}

/** Implicitly open peer streams of one type with indices from..to in O(n) via reversed accumulation (RFC 9000 3.2). */
// local
/** @param {boolean} cl @param {boolean} uni @param {bigint} from @param {bigint} to_2 @param {bigint} msd @param {ReadonlyMap<bigint, w.Qstream>} sm @param {readonly bigint[]} acc @param {readonly bigint[]} ns @param {w.Qflow} fl @returns {AcrQuicTx__StreamPartRes} */
function acr_quic_tx__openPeerAcc(cl, uni, from, to_2, msd, sm, acc, ns, fl) {
  if ((from > to_2)) {
    return acr_quic_tx__makeStreampartres(
      -1n,
      "",
      sm,
      append(ns, reverse(acc)),
      (
        al_truthy(uni)
          ? w.qflowWithPeerUniCount(fl, al_wrap((to_2 + 1n)))
          : w.qflowWithPeerBidiCount(fl, al_wrap((to_2 + 1n)))
      )
    );
  } else {
    const sid = al_wrap((al_wrap((from * 4n)) + al_wrap(((al_truthy(cl) ? 1n : 0n) + (al_truthy(uni) ? 2n : 0n)))));
    const st = w.newStream(sid, (al_truthy(uni) ? 0n : w.qflowPeerSdBl(fl)), msd);
    return acr_quic_tx__openPeerAcc(cl, uni, al_wrap((from + 1n)), to_2, msd, mapPut(sm, sid, st), cons(sid, acc), ns, fl);
  }
}

/** Implicitly open peer streams of one type with indices from..to (RFC 9000 Section 3.2). */
// local
/** @param {boolean} cl @param {boolean} uni @param {bigint} from @param {bigint} to_2 @param {bigint} msd @param {ReadonlyMap<bigint, w.Qstream>} sm @param {readonly bigint[]} ns @param {w.Qflow} fl @returns {AcrQuicTx__StreamPartRes} */
function acr_quic_tx__openPeerLoop(cl, uni, from, to_2, msd, sm, ns, fl) {
  return acr_quic_tx__openPeerAcc(cl, uni, from, to_2, msd, sm, null, ns, fl);
}

/**
 * Validate a receive-side (send-side = nil) or send-side (send-side = t) stream frame,
 * enforcing direction/limits and opening implicit peer streams as required by RFC 9000 Section 3.2.
 */
/** @param {boolean} cl @param {boolean} sendSide @param {bigint} sid @param {string} what @param {bigint} msd @param {ReadonlyMap<bigint, w.Qstream>} sm @param {readonly bigint[]} ns @param {w.Qflow} fl @returns {AcrQuicTx__StreamPartRes} */
function acr_quic_tx__streamPartCheck(cl, sendSide, sid, what, msd, sm, ns, fl) {
  const local = al_bool(((sid & 1n) === (al_truthy(cl) ? 0n : 1n)));
  const uni = w.uniSid(sid);
  const idx = (sid >> 2n);
  if (((!al_truthy(sendSide)) && al_truthy(local) && al_truthy(uni))) {
    return acr_quic_tx__makeStreampartres(5n, (what + " on send-only stream"), sm, ns, fl);
  } else if ((al_truthy(sendSide) && al_truthy(uni) && (!al_truthy(local)))) {
    return acr_quic_tx__makeStreampartres(5n, (what + " on receive-only stream"), sm, ns, fl);
  } else if (sm.has(sid)) {
    return acr_quic_tx__makeStreampartres(-1n, "", sm, ns, fl);
  } else if (al_truthy(local)) {
    const nxt = ((al_truthy(sendSide) && al_truthy(uni)) ? w.qflowNextUni(fl) : w.qflowNextBidi(fl));
    if ((idx < nxt)) {
      return acr_quic_tx__makeStreampartres(-1n, "", sm, ns, fl);
    } else {
      return acr_quic_tx__makeStreampartres(5n, (what + " on unopened stream"), sm, ns, fl);
    }
  } else {
    const cnt = (
      ((!al_truthy(sendSide)) && al_truthy(uni))
        ? w.qflowPeerUniCount(fl)
        : w.qflowPeerBidiCount(fl)
    );
    const lim = (((!al_truthy(sendSide)) && al_truthy(uni)) ? w.qflowOurMaxUni(fl) : w.qflowOurMaxBidi(fl));
    if ((idx < cnt)) {
      return acr_quic_tx__makeStreampartres(-1n, "", sm, ns, fl);
    } else if ((idx >= lim)) {
      return acr_quic_tx__makeStreampartres(4n, "stream limit exceeded", sm, ns, fl);
    } else {
      return acr_quic_tx__openPeerLoop(cl, ((!al_truthy(sendSide)) ? uni : null), cnt, idx, msd, sm, ns, fl);
    }
  }
}

/** Build a padded RFC 9000 Section 8.2.1 1-RTT migration probe packet if candidate-path budget allows. */
/** @param {bigint} cipher @param {bigint} phase @param {string} dcid @param {bigint} pn @param {bigint} la @param {string} raw @param {string} key @param {string} iv @param {string} hp @param {boolean} pad1200 @returns {string} */
function acr_quic_tx__migBuildProbe(cipher, phase, dcid, pn, la, raw, key, iv, hp, pad1200) {
  const pl = (al_truthy(pad1200) ? w.padShort1200(raw, al_len(dcid), pn, la) : raw);
  return qc.protectShortCipher(cipher, phase, dcid, pn, la, pl, key, iv, hp);
}

/** Fold newly acknowledged packets ps (in order) through CUBIC. */
// local
/** @template F @param {w.Qcong} cc @param {readonly w.Qsent<F>[]} ps @param {bigint} now @returns {w.Qcong} */
function acr_quic_tx__ackCcFold(cc, ps, now) {
  if ((ps === null)) {
    return cc;
  } else {
    return acr_quic_tx__ackCcFold(qcc.cubicOnAck(cc, head(ps), now), tail(ps), now);
  }
}

/**
 * Retire the packets ps that the ACK ranges rs cover from SentTree (one O(log n) range cut per ACK range,
 * not one delete per packet) and fold them through CUBIC, without copying QConn.
 */
/** @template F @param {w.Senttree<F>} sent @param {w.Qcong} cc @param {readonly w.Qsent<F>[]} ps @param {readonly [bigint, bigint][]} rs @param {bigint} now @returns {[w.Senttree<F>, w.Qcong]} */
function acr_quic_tx__ackFold(sent, cc, ps, rs, now) {
  return cons(w.snDelAcked(sent, rs), acr_quic_tx__ackCcFold(cc, ps, now));
}

/** True when both receive and transmit directions of stream st are finished so it can be garbage collected. */
/** @param {w.Qstream} st @param {boolean} local @param {boolean} uni @returns {boolean} */
function acr_quic_tx__streamGcReady(st, local, uni) {
  return (
    al_truthy(al_or(
      (al_truthy(uni) ? local : null),
      () => al_or(w.qstreamFinDelivered(st), () => al_bool((w.qstreamRxReset(st) >= 0n)))
    ))
      ? al_or(
        (al_truthy(uni) ? al_bool((!al_truthy(local))) : null),
        () => al_or(w.qstreamTxReset(st), () => w.streamTxDone(st))
      )
      : null
  );
}

/** Result of pulling up to max-bytes of ready stream chunks (fitting within the 4 KiB actor message slab). */
class AcrQuicTx__RxPull {
  constructor(data, rest, restLen, fin) {
    this.data = data;
    this.rest = rest;
    this.restLen = restLen;
    this.fin = fin;
    Object.freeze(this);
  }
}

/** Take leading chunks from forward-ordered xs up to max-bytes (always taking at least one chunk). */
// local
/** @param {readonly string[]} xs @param {bigint} maxB @param {bigint} got @param {readonly string[]} acc @returns {[readonly string[], readonly string[]]} */
function acr_quic_tx__takeRxChunks(xs, maxB, got, acc) {
  if ((xs === null)) {
    return cons(reverse(acc), null);
  } else {
    const c = head(xs);
    const n = al_len(c);
    if (((!(acc === null)) && (al_wrap((got + n)) > maxB))) {
      return cons(reverse(acc), xs);
    } else {
      return acr_quic_tx__takeRxChunks(tail(xs), maxB, al_wrap((got + n)), cons(c, acc));
    }
  }
}

/** Pull up to max-b bytes from reversed ready queue rq (total length rlen), preserving chunk order. */
/** @param {readonly string[]} rq @param {bigint} rlen @param {boolean} finAll @param {bigint} maxB @returns {AcrQuicTx__RxPull} */
function acr_quic_tx__pullRxChunks(rq, rlen, finAll, maxB) {
  if ((rq === null)) {
    return acr_quic_tx__makeRxpull("", null, 0n, finAll);
  } else if ((rlen <= maxB)) {
    const data = ((tail(rq) === null) ? head(rq) : bytesConcat(reverse(rq)));
    return acr_quic_tx__makeRxpull(data, null, 0n, finAll);
  } else {
    const fwd = reverse(rq);
    const tk = acr_quic_tx__takeRxChunks(fwd, maxB, 0n, null);
    const taken = head(tk);
    const rem = tail(tk);
    const data = ((tail(taken) === null) ? head(taken) : bytesConcat(taken));
    return acr_quic_tx__makeRxpull(
      data,
      reverse(rem),
      al_wrap((rlen - al_len(data))),
      (al_truthy(finAll) ? al_bool((rem === null)) : null)
    );
  }
}

/**
 * Stream st with its whole send side replaced in one record copy: head chunk, read position in it, forward
 * (q) and reversed (rq) tail chunks, unsent byte total, next send offset, FIN requested and FIN sent.
 */
// local
/** @param {w.Qstream} st @param {string} head_2 @param {bigint} pos @param {readonly string[]} q @param {readonly string[]} rq @param {bigint} unsent @param {bigint} off @param {boolean} fin @param {boolean} finSent @returns {w.Qstream} */
function acr_quic_tx__withTx(st, head_2, pos, q, rq, unsent, off, fin, finSent) {
  return w.makeQstream(
    w.qstreamId(st),
    head_2,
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
    w.qstreamFinDelivered(st)
  );
}

/**
 * Append outbound data (and a latched FIN) onto st in O(1): an empty queue takes data as its head chunk, a busy
 * one conses it onto the reversed tail; an empty write stores no chunk and returns st itself when FIN is unchanged.
 */
/** @param {w.Qstream} st @param {string} data @param {boolean} fin @returns {w.Qstream} */
function acr_quic_tx__streamAppendTx(st, data, fin) {
  const n = al_len(data);
  const u = w.qstreamTxUnsent(st);
  const f = al_or(w.qstreamTxFin(st), () => fin);
  if ((n === 0n)) {
    if (al_eq(f, w.qstreamTxFin(st))) {
      return st;
    } else {
      return w.qstreamWithTxFin(st, f);
    }
  } else if ((u === 0n)) {
    return acr_quic_tx__withTx(st, data, 0n, null, null, n, w.qstreamTxOff(st), f, w.qstreamTxFinSent(st));
  } else {
    return acr_quic_tx__withTx(st, w.qstreamTxHead(st), w.qstreamTxPos(st), w.qstreamTxQ(st), cons(data, w.qstreamTxRq(st)), al_wrap((u + n)), w.qstreamTxOff(st), f, w.qstreamTxFinSent(st));
  }
}

/** Abandon the send side (RFC 9000 Section 3.1 "Reset Sent"): mark st reset and drop every queued chunk. */
/** @param {w.Qstream} st @returns {w.Qstream} */
function acr_quic_tx__streamResetTx(st) {
  return w.qstreamWithTxReset(
    acr_quic_tx__withTx(st, "", 0n, null, null, 0n, w.qstreamTxOff(st), w.qstreamTxFin(st), w.qstreamTxFinSent(st)),
    true
  );
}

/** Bytes taken off the front of a send queue and the queue (head, pos, q, rq) left behind. */
class AcrQuicTx__TxTake {
  constructor(data, head, pos, q, rq) {
    this.data = data;
    this.head = head;
    this.pos = pos;
    this.q = q;
    this.rq = rq;
    Object.freeze(this);
  }
}

/** One frame payload from the reversed pieces ps (zero-copy when a single piece). */
// local
/** @param {readonly string[]} ps @returns {string} */
function acr_quic_tx__txqJoin(ps) {
  if ((tail(ps) === null)) {
    return head(ps);
  } else {
    return bytesConcat(reverse(ps));
  }
}

/**
 * Take n > 0 bytes from pos of head on, then from q, then from rq reversed once per refill (amortized O(1) per chunk);
 * pieces holds earlier parts newest first. A whole unread head passes through uncopied; an emptied queue leaves "".
 */
// local
/** @param {string} head_2 @param {bigint} pos @param {readonly string[]} q @param {readonly string[]} rq @param {bigint} n @param {readonly string[]} pieces @returns {AcrQuicTx__TxTake} */
function acr_quic_tx__txqTake(head_2, pos, q, rq, n, pieces) {
  const hl = al_len(head_2);
  const r = al_wrap((hl - pos));
  if ((n < r)) {
    return acr_quic_tx__makeTxtake(
      acr_quic_tx__txqJoin(cons(al_sub(head_2, pos, al_wrap((pos + n))), pieces)),
      head_2,
      al_wrap((pos + n)),
      q,
      rq
    );
  } else {
    const ps = cons(((pos === 0n) ? head_2 : al_sub(head_2, pos, hl)), pieces);
    const fq = ((q === null) ? reverse(rq) : q);
    const frq = ((q === null) ? null : rq);
    if ((fq === null)) {
      return acr_quic_tx__makeTxtake(acr_quic_tx__txqJoin(ps), "", 0n, null, null);
    } else if ((n === r)) {
      return acr_quic_tx__makeTxtake(acr_quic_tx__txqJoin(ps), head(fq), 0n, tail(fq), frq);
    } else {
      return acr_quic_tx__txqTake(head(fq), 0n, tail(fq), frq, al_wrap((n - r)), ps);
    }
  }
}

/** Result of carving one STREAM frame payload out of a stream within room and flow credit. */
class AcrQuicTx__FillStep {
  constructor(ok, st, fl, off, data, fin, used, more) {
    this.ok = ok;
    this.st = st;
    this.fl = fl;
    this.off = off;
    this.data = data;
    this.fin = fin;
    this.used = used;
    this.more = more;
    Object.freeze(this);
  }
}

/**
 * Carve one STREAM frame out of st within room bytes and stream/connection flow credit, coalescing across
 * queued chunk boundaries; FIN rides on the frame that drains the queue (or alone once it is empty).
 */
/** @param {w.Qstream} st @param {w.Qflow} fl @param {bigint} sid @param {bigint} room @returns {AcrQuicTx__FillStep} */
function acr_quic_tx__fillOneStream(st, fl, sid, room) {
  const rem = w.qstreamTxUnsent(st);
  const off = w.qstreamTxOff(st);
  const hdr = al_wrap((3n + al_wrap((w.vlqLen(sid) + ((off > 0n) ? w.vlqLen(off) : 0n)))));
  const credit = w.imin(al_wrap((w.qstreamTxMax(st) - off)), al_wrap((w.qflowPeerMaxData(fl) - w.qflowTxData(fl))));
  const n = w.imax(0n, w.imin(w.imin(rem, credit), al_wrap((room - hdr))));
  const finNow = (
    al_truthy(w.qstreamTxFin(st))
      ? (al_bool((!al_truthy(w.qstreamTxFinSent(st)))) && al_bool((n === rem)))
      : null
  );
  if ((al_truthy(w.qstreamTxReset(st)) || (room < hdr) || ((n === 0n) && (!al_truthy(finNow))))) {
    return acr_quic_tx__makeFillstep(null, st, fl, off, "", null, 0n, null);
  } else {
    const tk = (
      (n > 0n)
        ? acr_quic_tx__txqTake(w.qstreamTxHead(st), w.qstreamTxPos(st), w.qstreamTxQ(st), w.qstreamTxRq(st), n, null)
        : acr_quic_tx__makeTxtake("", "", 0n, null, null)
    );
    const d = acr_quic_tx__txtakeData(tk);
    const m = al_len(d);
    const st2 = acr_quic_tx__withTx(st, acr_quic_tx__txtakeHead(tk), acr_quic_tx__txtakePos(tk), acr_quic_tx__txtakeQ(tk), acr_quic_tx__txtakeRq(tk), al_wrap((rem - m)), al_wrap((off + m)), w.qstreamTxFin(st), al_or(w.qstreamTxFinSent(st), () => finNow));
    const fl2 = w.qflowWithTxData(fl, al_wrap((w.qflowTxData(fl) + m)));
    return acr_quic_tx__makeFillstep(true, st2, fl2, off, d, finNow, al_wrap((hdr + m)), w.streamSendable(st2));
  }
}

/** Split a payload string into <= chunk-sz pieces so cross-actor stream sends hit the 4 KiB slab cache. */
// local
/** @param {string} s @param {bigint} pos @param {bigint} n @param {bigint} csz @param {readonly string[]} acc @returns {readonly string[]} */
function acr_quic_tx__splitChunksLoop(s, pos, n, csz, acc) {
  if ((pos >= n)) {
    return reverse(acc);
  } else {
    const e = w.imin(n, al_wrap((pos + csz)));
    return acr_quic_tx__splitChunksLoop(s, e, n, csz, cons(al_sub(s, pos, e), acc));
  }
}

/** Split s into <= csz byte slices (zero-copy single-element list when csz <= 0 or (len s) <= csz). */
/** @param {string} s @param {bigint} csz @returns {readonly string[]} */
function acr_quic_tx__splitSendChunks(s, csz) {
  if (((csz <= 0n) || (al_len(s) <= csz))) {
    return [s];
  } else {
    return acr_quic_tx__splitChunksLoop(s, 0n, al_len(s), csz, null);
  }
}

/** Compute PTO deadline for space i given latest in-flight send time ls and congestion state cc, or -1. */
/** @param {bigint} ls @param {boolean} hasTx @param {w.Qcong} cc @param {bigint} i @returns {bigint} */
function acr_quic_tx__ptoDeadlineVal(ls, hasTx, cc, i) {
  if (((ls < 0n) || (!al_truthy(hasTx)))) {
    return -1n;
  } else {
    return w.fxSatAdd(
      ls,
      w.fxSatMulPos(
        w.ptoPeriod(cc, i),
        al_wrap((1n << (w.imin(10n, w.imax(0n, w.qcongPtoCount(cc))) & 63n)))
      )
    );
  }
}

/** Partition a batch of UDP datagrams into <= 3400 B sublists so every actor message hits the 4 KiB slab cache. */
// local
/** @param {readonly [string, [string, readonly bigint[]]][]} ds @param {bigint} bytes @param {readonly [string, [string, readonly bigint[]]][]} cur @param {readonly (readonly [string, [string, readonly bigint[]]][])[]} out @returns {readonly (readonly [string, [string, readonly bigint[]]][])[]} */
function acr_quic_tx__chunkDgramsLoop(ds, bytes, cur, out) {
  if ((ds === null)) {
    return reverse(((cur === null) ? out : cons(reverse(cur), out)));
  } else {
    const it = head(ds);
    const sz = al_wrap((al_len(head(it)) + 96n));
    if (((!(cur === null)) && (al_wrap((bytes + sz)) > 3400n))) {
      return acr_quic_tx__chunkDgramsLoop(tail(ds), sz, [it], cons(reverse(cur), out));
    } else {
      return acr_quic_tx__chunkDgramsLoop(tail(ds), al_wrap((bytes + sz)), cons(it, cur), out);
    }
  }
}

/** Partition ds into <= 3400 B arrival-order sublists for lock-free 4 KiB actor mailbox delivery. */
/** @param {readonly [string, [string, readonly bigint[]]][]} ds @returns {readonly (readonly [string, [string, readonly bigint[]]][])[]} */
function acr_quic_tx__chunkDgrams(ds) {
  return acr_quic_tx__chunkDgramsLoop(ds, 0n, null, null);
}

/** Receive a batch of UDP datagrams via UDP_GRO recvmsg (with small-packet drain) or recvmmsg(2). */
/** @param {bigint} fd @param {boolean} gro @caps !io @returns {readonly [string, [string, readonly bigint[]]][]} */
function acr_quic_tx__recvDgramBatch(fd, gro) {
  const b0 = (al_truthy(gro) ? net.acrUdpRecvGro(fd, 65535n, 100n) : net.udpRecvBatch(fd, 2048n, 24n, 100n));
  if ((al_truthy(gro) && (!(b0 === null)) && (tail(b0) === null) && (al_len(head(head(b0))) < 400n))) {
    return acr_quic_tx__groDrain(fd, 7n, b0);
  } else {
    return b0;
  }
}

/** Kill a monitored socket reader and wait for its :DOWN notice, retrying up to tries times (2 s each). */
/** @template M @param {Pid<M>} rd @param {bigint} tries @caps (!io !actors) @returns {boolean} */
function acr_quic_tx__stopReaderGeneric(rd, tries) {
  if ((tries <= 0n)) {
    return null;
  } else {
    sup.exitActor(rd, sym("kill"));
    const __xar_msg = recvTimeout(2000n); // recv-match
    if (__xar_msg === null) {
      return acr_quic_tx__stopReaderGeneric(rd, al_wrap((tries - 1n)));
    } else {
      const __xar_m = __xar_msg[1];
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        if (al_equal(p, rd)) {
          return true;
        }
      }
      return null;
    }
  }
}

/** Close fd only after the reader actor's exit is confirmed by :DOWN. */
/** @template M @param {Pid<M>} rd @param {bigint} fd @caps (!io !actors) @returns {boolean} */
function acr_quic_tx__closeAfterReaderGeneric(rd, fd) {
  if (al_truthy(acr_quic_tx__stopReaderGeneric(rd, 10n))) {
    net.acrUdpClose(fd);
    return true;
  } else {
    return null;
  }
}

/** Force-kill every actor in ps. */
/** @template M @param {readonly Pid<M>[]} ps @caps !actors @returns {boolean} */
function acr_quic_tx__killAllGeneric(ps) {
  if ((ps === null)) {
    return true;
  } else {
    sup.exitActor(head(ps), sym("kill"));
    return acr_quic_tx__killAllGeneric(tail(ps));
  }
}

/** Send msg once to every distinct pid in ps. */
/** @template M @param {readonly Pid<M>[]} ps @param {readonly Pid<M>[]} seen @param {M} msg @caps !actors @returns {boolean} */
function acr_quic_tx__closeAllGeneric(ps, seen, msg) {
  if ((ps === null)) {
    return true;
  } else if (al_truthy(member(head(ps), seen))) {
    return acr_quic_tx__closeAllGeneric(tail(ps), seen, msg);
  } else {
    send(head(ps), msg);
    return acr_quic_tx__closeAllGeneric(tail(ps), cons(head(ps), seen), msg);
  }
}

/** Compute safe 1-RTT frame room from local max-dgram (default 1200) and peer max_udp_payload_size. */
/** @param {bigint} maxDgram @param {bigint} peerMaxUdp @returns {bigint} */
function acr_quic_tx__appFrameRoom(maxDgram, peerMaxUdp) {
  const lim = w.imin(maxDgram, peerMaxUdp);
  if ((lim <= 1200n)) {
    return 1140n;
  } else {
    return w.imax(1140n, al_wrap((lim - 48n)));
  }
}

/** Convert idle-ms to nanoseconds, clamped to [0, 57646075230] ms (~1.8 yr) so 61-bit ns math never wraps. */
// local
/** @param {bigint} idleMs @returns {bigint} */
function acr_quic_tx__idleTimeoutNs(idleMs) {
  return al_wrap((w.imax(0n, w.imin(idleMs, 57646075230n)) * 1000000n));
}

/** Compute earliest connection timer deadline across calls, close, handshake, idle, PTO, and loss. */
/** @param {bigint} state @param {boolean} client @param {bigint} calls @param {bigint} crd @param {bigint} linger @param {bigint} born @param {bigint} hsTmo @param {bigint} lastRx @param {bigint} idleMs @param {bigint} pto @param {bigint} l0 @param {bigint} l1 @param {bigint} l2 @returns {bigint} */
function acr_quic_tx__kuNextDeadline(state, client, calls, crd, linger, born, hsTmo, lastRx, idleMs, pto, l0, l1, l2) {
  if ((state >= 2n)) {
    return w.dlMin(calls, linger);
  } else {
    return w.dlMin(
      w.dlMin(calls, crd),
      w.dlMin(
        ((al_truthy(client) || (!(state === 0n))) ? -1n : w.fxSatAdd(born, w.imax(0n, hsTmo))),
        w.dlMin(
          w.fxSatAdd(lastRx, acr_quic_tx__idleTimeoutNs(idleMs)),
          w.dlMin(pto, w.dlMin(l0, w.dlMin(l1, l2)))
        )
      )
    );
  }
}

/** Highest space with send keys, preferring 1-RTT for application closes. */
/** @param {boolean} k0 @param {boolean} k1 @param {boolean} k2 @param {bigint} state @returns {bigint} */
function acr_quic_tx__closeSpaceIdx(k0, k1, k2, state) {
  if (al_truthy(k2)) {
    if ((state === 1n)) {
      return 2n;
    } else if (al_truthy(k1)) {
      return 1n;
    } else {
      return 2n;
    }
  } else if (al_truthy(k1)) {
    return 1n;
  } else if (al_truthy(k0)) {
    return 0n;
  } else {
    return -1n;
  }
}

/** Build a padded migration probe packet for candidate path p1 if anti-amplification budget permits. */
/** @param {qcc.Qpath} p1 @param {bigint} cipher @param {bigint} phase @param {string} dcid @param {bigint} pn @param {bigint} la @param {string} raw @param {string} key @param {string} iv @param {string} hp @returns {[qcc.Qpath, boolean]} */
function acr_quic_tx__migFinishProbe(p1, cipher, phase, dcid, pn, la, raw, key, iv, hp) {
  const ppkt = acr_quic_tx__migBuildProbe(cipher, phase, dcid, pn, la, raw, key, iv, hp, qcc.pathAmpOk(p1, 1200n));
  const ok = qcc.pathAmpOk(p1, al_len(ppkt));
  return cons((al_truthy(ok) ? qcc.qpathWithProbe(qcc.pathAddTx(p1, al_len(ppkt)), ppkt) : p1), ok);
}

/** Protect a single packet in space i (0 Initial, 1 Handshake, 2 1-RTT) with optional path padding. */
/** @param {bigint} i @param {bigint} cipher @param {bigint} phase @param {string} dcid @param {string} scid @param {bigint} pn @param {bigint} la @param {string} raw @param {string} key @param {string} iv @param {string} hp @param {boolean} padPath @returns {string} */
function acr_quic_tx__protectSpacePkt(i, cipher, phase, dcid, scid, pn, la, raw, key, iv, hp, padPath) {
  const payload = ((i === 0n) ? w.padMin(raw, 1162n) : (((i === 2n) && al_truthy(padPath)) ? w.padShort1200(raw, al_len(dcid), pn, la) : raw));
  if ((i < 0n)) {
    return "";
  } else if ((i === 2n)) {
    return qc.protectShortCipher(cipher, phase, dcid, pn, la, payload, key, iv, hp);
  } else {
    return qc.protectLongCipher(
      qc.quicSuiteForKey(cipher, key),
      ((i === 0n) ? 0n : 2n),
      dcid,
      scid,
      "",
      pn,
      la,
      payload,
      key,
      iv,
      hp
    );
  }
}

/** Bind an ephemeral local UDP socket matching the address family of peer ip. */
/** @param {string} ip @caps !io @returns {([bigint, bigint] | null)} */
function acr_quic_tx__bindAnyUdp(ip) {
  return net.acrUdpBindOpt(((bytesFindByte(ip, 0n, 58n) >= 0n) ? "::" : "0.0.0.0"), 0n);
}

/** RFC 9001 Section 5.2 Initial secrets (client . server) for the client's original DCID. */
/** @param {string} odcid @returns {[string, string]} */
function acr_quic_tx__initialSecretsRaw(odcid) {
  const init = tls.hkdfExtract(w.hexc("38762cf7f55934b34d179ae6a4c80cadccbb7f0a"), odcid);
  return cons(
    tls.hkdfExpandLabel(init, "client in", "", 32n),
    tls.hkdfExpandLabel(init, "server in", "", 32n)
  );
}

/** True when a connection has hit its idle timeout or unestablished server handshake timeout. */
/** @param {bigint} now @param {bigint} lastRx @param {bigint} idleMs @param {boolean} client @param {bigint} state @param {bigint} born @param {bigint} hsTmo @returns {boolean} */
function acr_quic_tx__connIdleExpired(now, lastRx, idleMs, client, state, born, hsTmo) {
  return (
    al_bool((al_wrap((now - lastRx)) >= acr_quic_tx__idleTimeoutNs(idleMs))) ||
    (
      al_bool((!al_truthy(client))) &&
      (al_bool((state === 0n)) && al_bool((al_wrap((now - born)) >= hsTmo)))
    )
  );
}

/** Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p). */
// local
/** @template M @param {Pid<M>} p @caps !actors @returns {boolean} */
function acr_quic_tx____acr_rt_pid_alive(p) {
  const _s = self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return pidp(p);
  }
}

/** Return t iff local actor p is still alive (zero leaked monitors). */
/** @template M @param {Pid<M>} p @caps !actors @returns {boolean} */
function acr_quic_tx__pidAliveP(p) {
  return acr_quic_tx____acr_rt_pid_alive(p);
}

