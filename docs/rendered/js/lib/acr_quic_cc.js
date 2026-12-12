// [Alien pure view (js) | 36 fns, 4 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_div(a, b) { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

// module acr_quic_cc

// export: qpath, make-qpath, qpath-ip, qpath-port, qpath-challenge, qpath-rx, qpath-tx, qpath-sent-ns, qpath-probe, qpath-secret, qpath-seq, qpath-with-rx, qpath-with-tx, qpath-with-probe, qpath-with-seq, empty-path, path-clear, path-next-token, path-record-client-chal, path-start-probe, path-amp-ok, path-add-rx, path-add-tx, qpeercid, make-qpeercid, qpeercid-seq, qpeercid-cid, qpeercid-tok, qlocalcid, make-qlocalcid, qlocalcid-seq, qlocalcid-cid, qcids, make-qcids, qcids-active-seq, qcids-retire-hi, qcids-peer, qcids-local, qcids-local-max, qcids-ep-reg, qcids-ep-unreg, cids-init, cids-has-local, cids-local-list, cids-issue-local, cids-retire-local, cids-clear-ep, cids-on-peer-new, cids-pop-peer, icbrt, cubic-k-ms, cubic-w-cubic, cubic-new-cong, cubic-on-path-change, cubic-rtt-update, cubic-on-ack, cubic-on-loss, cubic-burst-cap

// import acr_quic_wire as w

/**
 * Candidate peer address awaiting PATH_CHALLENGE / PATH_RESPONSE validation (ip "" = none),
 * plus per-connection 32-byte CSPRNG secret and monotonic counter for unpredictable tokens.
 */
class AcrQuicCc__QPath {
  constructor(ip, port, challenge, rx, tx, sentNs, probe, secret, seq) {
    this.ip = ip;
    this.port = port;
    this.challenge = challenge;
    this.rx = rx;
    this.tx = tx;
    this.sentNs = sentNs;
    this.probe = probe;
    this.secret = secret;
    this.seq = seq;
    Object.freeze(this);
  }
}

/** Empty path state carrying the connection's 32-byte CSPRNG path secret. */
/** @param {string} secret @returns {AcrQuicCc__QPath} */
function acr_quic_cc__emptyPath(secret) {
  return acr_quic_cc__makeQpath("", 0n, "", 0n, 0n, 0n, "", secret, 0n);
}

/** Clear the active candidate path while preserving the connection's CSPRNG secret and counter. */
/** @param {AcrQuicCc__QPath} p @returns {AcrQuicCc__QPath} */
function acr_quic_cc__pathClear(p) {
  return acr_quic_cc__makeQpath(
    "",
    0n,
    "",
    0n,
    0n,
    0n,
    "",
    acr_quic_cc__qpathSecret(p),
    acr_quic_cc__qpathSeq(p)
  );
}

/**
 * Derive an unpredictable 8-byte PATH_CHALLENGE token via sha256(secret || counter || ip || port)
 * and increment the monotonic per-connection counter (RFC 9000 Section 8.2.1).
 */
/** @param {AcrQuicCc__QPath} p @param {string} ip @param {bigint} port @returns {[AcrQuicCc__QPath, string]} */
function acr_quic_cc__pathNextToken(p, ip, port) {
  const n = al_wrap((acr_quic_cc__qpathSeq(p) + 1n));
  const cnt = (w.be32((n >> 32n)) + w.be32(n));
  const tok = al_sub((sha256((acr_quic_cc__qpathSecret(p) + cnt + ip + ":" + al_str(port)))), 0n, 8n);
  return cons(acr_quic_cc__qpathWithSeq(p, n), tok);
}

/** Record a client-initiated PATH_CHALLENGE token awaiting matching PATH_RESPONSE (RFC 9000 Section 9.2). */
/** @param {AcrQuicCc__QPath} p @param {string} tok @param {bigint} now @returns {AcrQuicCc__QPath} */
function acr_quic_cc__pathRecordClientChal(p, tok, now) {
  return acr_quic_cc__makeQpath(
    "",
    0n,
    tok,
    0n,
    0n,
    now,
    "",
    acr_quic_cc__qpathSecret(p),
    acr_quic_cc__qpathSeq(p)
  );
}

/** Start or continue probing candidate path (ip, port): reuse challenge on same candidate, else mint fresh token. */
/** @param {AcrQuicCc__QPath} p @param {string} ip @param {bigint} port @param {bigint} rx @param {bigint} now @returns {AcrQuicCc__QPath} */
function acr_quic_cc__pathStartProbe(p, ip, port, rx, now) {
  if ((al_equal(ip, acr_quic_cc__qpathIp(p)) &&
    (port === acr_quic_cc__qpathPort(p)) &&
    (al_len(acr_quic_cc__qpathChallenge(p)) > 0n))) {
    return acr_quic_cc__pathAddRx(p, rx);
  } else {
    const nt = acr_quic_cc__pathNextToken(p, ip, port);
    return acr_quic_cc__makeQpath(
      ip,
      port,
      tail(nt),
      rx,
      0n,
      now,
      "",
      acr_quic_cc__qpathSecret(head(nt)),
      acr_quic_cc__qpathSeq(head(nt))
    );
  }
}

/** True when sending n bytes to the unvalidated candidate path respects the 3x anti-amplification limit. */
/** @param {AcrQuicCc__QPath} p @param {bigint} n @returns {boolean} */
function acr_quic_cc__pathAmpOk(p, n) {
  return (
    al_bool((n >= 0n)) &&
    al_bool((w.fxSatAdd(w.imax(0n, acr_quic_cc__qpathTx(p)), n) <= w.fxSatMulPos(3n, w.imax(0n, acr_quic_cc__qpathRx(p)))))
  );
}

/** Credit n received bytes on the candidate path (clamped non-negative, saturating at 2^60 - 1). */
/** @param {AcrQuicCc__QPath} p @param {bigint} n @returns {AcrQuicCc__QPath} */
function acr_quic_cc__pathAddRx(p, n) {
  return acr_quic_cc__qpathWithRx(p, w.fxSatAdd(w.imax(0n, acr_quic_cc__qpathRx(p)), w.imax(0n, n)));
}

/** Debit n transmitted bytes on the candidate path (clamped non-negative, saturating at 2^60 - 1). */
/** @param {AcrQuicCc__QPath} p @param {bigint} n @returns {AcrQuicCc__QPath} */
function acr_quic_cc__pathAddTx(p, n) {
  return acr_quic_cc__qpathWithTx(p, w.fxSatAdd(w.imax(0n, acr_quic_cc__qpathTx(p)), w.imax(0n, n)));
}

/** Binary search for floor(cbrt(n)) over [lo, hi] with hi <= 1048575 so mid^3 stays below 2^60. */
// local
/** @param {bigint} n @param {bigint} lo @param {bigint} hi @returns {bigint} */
function acr_quic_cc__icbrtLoop(n, lo, hi) {
  if ((lo > hi)) {
    return hi;
  } else {
    const mid = (al_wrap((lo + hi)) >> 1n);
    const cube = al_wrap((al_wrap((mid * mid)) * mid));
    if ((cube === n)) {
      return mid;
    } else if ((cube < n)) {
      return acr_quic_cc__icbrtLoop(n, al_wrap((mid + 1n)), hi);
    } else {
      return acr_quic_cc__icbrtLoop(n, lo, al_wrap((mid - 1n)));
    }
  }
}

/** Exact integer floor cube root for non-negative fixnums. */
/** @param {bigint} n @returns {bigint} */
function acr_quic_cc__icbrt(n) {
  if ((n <= 0n)) {
    return 0n;
  } else if ((n <= 1n)) {
    return 1n;
  } else {
    return acr_quic_cc__icbrtLoop(n, 1n, w.imin(n, 1048575n));
  }
}

/**
 * RFC 9438 Section 4.1 inflection time K in milliseconds: cbrt((W_max / SMSS) * (1 - beta) / C) * 1000
 * = cbrt(W_max * 625000) for SMSS = 1200, beta = 0.7, C = 0.4.
 */
/** @param {bigint} wMax @returns {bigint} */
function acr_quic_cc__cubicKMs(wMax) {
  if ((wMax <= 0n)) {
    return 0n;
  } else {
    return acr_quic_cc__icbrt(al_wrap((w.imin(wMax, 1000000000n) * 625000n)));
  }
}

/**
 * RFC 9438 Section 4.1 W_cubic(t) in bytes at elapsed time t-ms (ms) for origin w-max and K = k-ms.
 * W_cubic(t) = W_max + 0.4 * 1200 * ((t - K) / 1000)^3 = W_max + (480 * (t - K)^3) / 10^9.
 */
/** @param {bigint} wMax @param {bigint} kMs @param {bigint} tMs @returns {bigint} */
function acr_quic_cc__cubicWCubic(wMax, kMs, tMs) {
  const raw = w.fxSatSub(tMs, kMs);
  const d = w.imax(-100000n, w.imin(100000n, raw));
  const delta = (
    ((d >= -10000n) && (d <= 10000n))
      ? al_wrap(al_div(al_wrap((al_wrap((al_wrap((d * d)) * d)) * 480n)), 1000000000n))
      : al_wrap(al_div(al_wrap((al_wrap((al_wrap(al_div(al_wrap((d * d)), 1000n)) * d)) * 480n)), 1000000n))
  );
  return w.imax(2400n, w.fxSatAdd(wMax, delta));
}

/** Fresh RFC 9438 CUBIC congestion state (10-packet initial window = 12000 B, 333 ms initial SRTT). */
/** @returns {w.Qcong} */
function acr_quic_cc__cubicNewCong() {
  return w.makeQcong(
    12000n,
    1000000000000n,
    0n,
    0n,
    333000000n,
    166000000n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    0n,
    12000n,
    0n,
    0n,
    0n,
    0n
  );
}

/**
 * RFC 9000 Section 9.4: reset congestion controller and RTT estimator when peer IP changes;
 * preserve state across port-only NAT rebinding.
 */
/** @param {w.Qcong} cc @param {string} oldIp @param {string} newIp @returns {w.Qcong} */
function acr_quic_cc__cubicOnPathChange(cc, oldIp, newIp) {
  if (al_equal(oldIp, newIp)) {
    return cc;
  } else {
    return acr_quic_cc__cubicNewCong();
  }
}

/** Update RFC 9002 RTT estimates and HyStart++ (RFC 9406) slow-start delay detector. */
/** @param {w.Qcong} cc @param {bigint} sample @returns {w.Qcong} */
function acr_quic_cc__cubicRttUpdate(cc, sample) {
  const s = w.imax(sample, 1000n);
  const cc1 = w.rttUpdate(cc, s);
  const mr0 = w.qcongMinRtt(cc1);
  const mr = (((mr0 <= 0n) || (s < mr0)) ? s : mr0);
  const cc2 = w.qcongWithMinRtt(cc1, mr);
  if (((w.qcongCwnd(cc2) >= w.qcongSsthresh(cc2)) || (w.qcongCwnd(cc2) < 19200n))) {
    return cc2;
  } else {
    const cm0 = w.qcongCurrRttMin(cc2);
    const cm = (((cm0 <= 0n) || (s < cm0)) ? s : cm0);
    const n = al_wrap((w.qcongRttSamples(cc2) + 1n));
    if ((n < 8n)) {
      return w.qcongWithRttSamples(w.qcongWithCurrRttMin(cc2, cm), n);
    } else {
      const thresh = w.imax(4000000n, w.imin(16000000n, al_wrap(al_div(mr, 8n))));
      const spike = al_bool((cm >= w.fxSatAdd(mr, thresh)));
      const css = w.qcongCssRounds(cc2);
      const cc3 = w.qcongWithRttSamples(w.qcongWithCurrRttMin(cc2, 0n), 0n);
      if ((al_truthy(spike) && (css === 0n))) {
        return w.qcongWithCssRounds(cc3, 5n);
      } else if ((al_truthy(spike) && (css === 1n))) {
        return w.qcongWithCssRounds(w.qcongWithSsthresh(cc3, w.qcongCwnd(cc3)), 0n);
      } else if ((css > 0n)) {
        return w.qcongWithCssRounds(cc3, al_wrap((css - 1n)));
      } else {
        return cc3;
      }
    }
  }
}

/** Overflow-free floor((acked * 10800) / (17 * cw-safe)) for Reno-friendly W_est increment. */
// local
/** @param {bigint} acked @param {bigint} cwSafe @returns {bigint} */
function acr_quic_cc__cubicWestInc(acked, cwSafe) {
  if (((acked <= 100000000000000n) && (cwSafe <= 67818912035696880n))) {
    return al_wrap(al_div(al_wrap((acked * 10800n)), al_wrap((17n * cwSafe))));
  } else {
    return al_wrap(al_div(w.fxSatMulPos(al_wrap(al_div(acked, 17n)), 10800n), cwSafe));
  }
}

/** Overflow-free floor((diff * acked) / cw-safe) with diff > 0, acked >= 0, cw-safe >= 1200. */
// local
/** @param {bigint} diff @param {bigint} acked @param {bigint} cwSafe @returns {bigint} */
function acr_quic_cc__cubicScaleDiv(diff, acked, cwSafe) {
  if ((acked <= 0n)) {
    return 0n;
  } else if ((diff <= al_wrap(al_div(1152921504606846975n, acked)))) {
    return al_wrap(al_div(al_wrap((diff * acked)), cwSafe));
  } else if ((acked >= cwSafe)) {
    return w.fxSatAdd(
      w.fxSatMulPos(al_wrap(al_div(acked, cwSafe)), diff),
      al_wrap(al_div(w.fxSatMulPos(al_mod(acked, cwSafe), (diff >> 30n)), w.imax(1n, (cwSafe >> 30n))))
    );
  } else {
    return al_wrap(al_div(w.fxSatMulPos((diff >> 30n), acked), w.imax(1n, (cwSafe >> 30n))));
  }
}

/** Exact overflow-free floor((cw * num) / den) for small positive den (10 or 20) up to 2^60 - 1. */
// local
/** @param {bigint} cw @param {bigint} num @param {bigint} den @returns {bigint} */
function acr_quic_cc__cubicMulRatio(cw, num, den) {
  const c = w.imax(0n, cw);
  return al_wrap((al_wrap((al_wrap(al_div(c, den)) * num)) + al_wrap(al_div(al_wrap((al_mod(c, den) * num)), den))));
}

/** CUBIC congestion avoidance step on one acknowledged packet of size acked at timestamp now (ns). */
// local
/** @param {w.Qcong} cc @param {bigint} acked @param {bigint} now @returns {w.Qcong} */
function acr_quic_cc__cubicCaAck(cc, acked, now) {
  const cw = w.imax(0n, w.qcongCwnd(cc));
  const ap = w.imax(0n, acked);
  const ep0 = w.qcongEpochStart(cc);
  const cc1 = (
    (ep0 > 0n)
      ? cc
      : (() => {
        const wm = w.qcongWMax(cc);
        const orig = ((cw < wm) ? wm : cw);
        const kms = ((cw < wm) ? acr_quic_cc__cubicKMs(wm) : 0n);
        return w.qcongWithWEst(
          w.qcongWithKMs(w.qcongWithOriginPoint(w.qcongWithEpochStart(cc, w.imax(1n, now)), orig), kms),
          cw
        );
      })()
  );
  const tMs = w.imax(0n, al_wrap(al_div(w.fxSatSub(now, w.qcongEpochStart(cc1)), 1000000n)));
  const rttMs = w.imax(1n, al_wrap(al_div(w.imax(0n, w.qcongSrtt(cc1)), 1000000n)));
  const wt = acr_quic_cc__cubicWCubic(w.qcongOriginPoint(cc1), w.qcongKMs(cc1), w.fxSatAdd(tMs, rttMs));
  const cwSafe = w.imax(1200n, cw);
  const west = w.fxSatAdd(w.qcongWEst(cc1), w.imax(1n, acr_quic_cc__cubicWestInc(ap, cwSafe)));
  const cap15 = w.fxSatAdd(cw, al_wrap(al_div(cw, 2n)));
  const target = w.imin(cap15, w.imax(wt, west));
  const inc = (
    (target > cw)
      ? w.imax(1n, acr_quic_cc__cubicScaleDiv(al_wrap((target - cw)), ap, cwSafe))
      : w.imax(
        1n,
        (
          (ap <= al_wrap(al_div(1152921504606846975n, 12n)))
            ? al_wrap(al_div(al_wrap((ap * 12n)), cwSafe))
            : w.fxSatMulPos(12n, al_wrap(al_div(ap, cwSafe)))
        )
      )
  );
  return w.qcongWithWEst(w.qcongWithCwnd(cc1, w.fxSatAdd(cw, inc)), west);
}

/** RFC 9438 CUBIC window growth for one acknowledged packet at timestamp now (ns). */
/** @template F @param {w.Qcong} cc @param {w.Qsent<F>} p @param {bigint} now @returns {w.Qcong} */
function acr_quic_cc__cubicOnAck(cc, p, now) {
  const sz = w.imax(0n, w.qsentSize(p));
  const bif = w.qcongWithBif(cc, w.imax(0n, w.fxSatSub(w.qcongBif(cc), sz)));
  if ((w.qsentTime(p) <= w.qcongRecovery(cc))) {
    return bif;
  } else if ((w.qcongCwnd(cc) < w.qcongSsthresh(cc))) {
    const grow = ((w.qcongCssRounds(cc) > 0n) ? w.imax(1n, (sz >> 2n)) : sz);
    return w.qcongWithCwnd(bif, w.fxSatAdd(w.imax(0n, w.qcongCwnd(cc)), grow));
  } else {
    return acr_quic_cc__cubicCaAck(bif, sz, now);
  }
}

/** RFC 9438 Section 4.6/4.7 CUBIC congestion event: multiplicative decrease beta = 0.7 with fast convergence. */
/** @param {w.Qcong} cc @param {bigint} sentTime @param {bigint} now @returns {w.Qcong} */
function acr_quic_cc__cubicOnLoss(cc, sentTime, now) {
  if ((sentTime <= w.qcongRecovery(cc))) {
    return cc;
  } else {
    const cw = w.imax(0n, w.qcongCwnd(cc));
    const wlast = w.qcongWLastMax(cc);
    const wmax = ((cw < wlast) ? acr_quic_cc__cubicMulRatio(cw, 17n, 20n) : cw);
    const ncw = w.imax(2400n, acr_quic_cc__cubicMulRatio(cw, 7n, 10n));
    return w.qcongWithCssRounds(
      w.qcongWithEpochStart(
        w.qcongWithWLastMax(
          w.qcongWithWMax(w.qcongWithCwnd(w.qcongWithSsthresh(w.qcongWithRecovery(cc, now), ncw), ncw), wmax),
          cw
        ),
        0n
      ),
      0n
    );
  }
}

/** Paced burst cap (in packets) for a single 1-RTT flush based on available congestion window. */
/** @param {w.Qcong} cc @returns {bigint} */
function acr_quic_cc__cubicBurstCap(cc) {
  if ((w.qcongProbes(cc) > 0n)) {
    return 2n;
  } else {
    const avail = w.imax(0n, w.fxSatSub(w.qcongCwnd(cc), w.qcongBif(cc)));
    if ((avail >= 38400n)) {
      return 32n;
    } else {
      return w.imax(1n, al_wrap(al_div(al_wrap((avail + 1199n)), 1200n)));
    }
  }
}

/** One spare peer-issued Connection ID received via NEW_CONNECTION_ID. */
class AcrQuicCc__QPeerCid {
  constructor(seq, cid, tok) {
    this.seq = seq;
    this.cid = cid;
    this.tok = tok;
    Object.freeze(this);
  }
}

/** One active locally issued Connection ID (seq 0 is initial scid; seq >= 1 issued via NEW_CONNECTION_ID). */
class AcrQuicCc__QLocalCid {
  constructor(seq, cid) {
    this.seq = seq;
    this.cid = cid;
    Object.freeze(this);
  }
}

/**
 * Per-connection CID pool tracking active peer DCID seq, retire_prior_to watermark, bounded spare peer
 * CIDs (max 8), active local SCIDs and pending endpoint routing table updates.
 */
class AcrQuicCc__QCids {
  constructor(activeSeq, retireHi, peer, local, localMax, epReg, epUnreg) {
    this.activeSeq = activeSeq;
    this.retireHi = retireHi;
    this.peer = peer;
    this.local = local;
    this.localMax = localMax;
    this.epReg = epReg;
    this.epUnreg = epUnreg;
    Object.freeze(this);
  }
}

/** Initial CID pool seeded with the connection's initial local SCID at sequence number 0. */
/** @param {string} scid @returns {AcrQuicCc__QCids} */
function acr_quic_cc__cidsInit(scid) {
  return acr_quic_cc__makeQcids(0n, 0n, null, [acr_quic_cc__makeQlocalcid(0n, scid)], 0n, null, null);
}

/** True when cid matches any currently active local CID in xs. */
// local
/** @param {readonly AcrQuicCc__QLocalCid[]} xs @param {string} cid @returns {boolean} */
function acr_quic_cc__localHasLoop(xs, cid) {
  if ((xs === null)) {
    return null;
  } else if (al_equal(acr_quic_cc__qlocalcidCid(head(xs)), cid)) {
    return true;
  } else {
    return acr_quic_cc__localHasLoop(tail(xs), cid);
  }
}

/** True when cid is an active local Connection ID for this connection. */
/** @param {AcrQuicCc__QCids} cs @param {string} cid @returns {boolean} */
function acr_quic_cc__cidsHasLocal(cs, cid) {
  return acr_quic_cc__localHasLoop(acr_quic_cc__qcidsLocal(cs), cid);
}

/** Extract the raw byte strings of all active local CIDs. */
// local
/** @param {readonly AcrQuicCc__QLocalCid[]} xs @param {readonly string[]} acc @returns {readonly string[]} */
function acr_quic_cc__localCidsLoop(xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return acr_quic_cc__localCidsLoop(tail(xs), cons(acr_quic_cc__qlocalcidCid(head(xs)), acc));
  }
}

/** List of all active local CID strings (for endpoint cleanup on close). */
/** @param {AcrQuicCc__QCids} cs @returns {readonly string[]} */
function acr_quic_cc__cidsLocalList(cs) {
  return acr_quic_cc__localCidsLoop(acr_quic_cc__qcidsLocal(cs), null);
}

/** Mint rem fresh 8-byte CSPRNG-derived local CIDs and 16-byte stateless reset tokens starting at seq. */
// local
/** @param {string} secret @param {bigint} seq @param {bigint} rem @param {readonly AcrQuicCc__QLocalCid[]} loc @param {readonly string[]} reg @param {readonly [bigint, [string, string]][]} out @returns {[readonly AcrQuicCc__QLocalCid[], [readonly string[], readonly [bigint, [string, string]][]]]} */
function acr_quic_cc__issueLocalLoop(secret, seq, rem, loc, reg, out) {
  if ((rem <= 0n)) {
    return cons(loc, cons(reg, reverse(out)));
  } else {
    const cid = al_sub((sha256((secret + "cid-id:" + al_str(seq)))), 0n, 8n);
    const tok = al_sub((sha256((secret + "cid-rst:" + al_str(seq)))), 0n, 16n);
    return acr_quic_cc__issueLocalLoop(secret, al_wrap((seq + 1n)), al_wrap((rem - 1n)), append(loc, [acr_quic_cc__makeQlocalcid(seq, cid)]), cons(cid, reg), cons(cons(seq, cons(cid, tok)), out));
  }
}

/** Issue count spare local CIDs, recording them in local and ep-reg and returning (cs . ((seq . (cid . tok)) ...)). */
/** @param {AcrQuicCc__QCids} cs @param {string} secret @param {bigint} count @returns {[AcrQuicCc__QCids, readonly [bigint, [string, string]][]]} */
function acr_quic_cc__cidsIssueLocal(cs, secret, count) {
  if ((count <= 0n)) {
    return cons(cs, null);
  } else {
    const start = al_wrap((acr_quic_cc__qcidsLocalMax(cs) + 1n));
    const r = acr_quic_cc__issueLocalLoop(secret, start, count, acr_quic_cc__qcidsLocal(cs), acr_quic_cc__qcidsEpReg(cs), null);
    const cs1 = acr_quic_cc__makeQcids(
      acr_quic_cc__qcidsActiveSeq(cs),
      acr_quic_cc__qcidsRetireHi(cs),
      acr_quic_cc__qcidsPeer(cs),
      head(r),
      al_wrap((acr_quic_cc__qcidsLocalMax(cs) + count)),
      head(tail(r)),
      acr_quic_cc__qcidsEpUnreg(cs)
    );
    return cons(cs1, tail(tail(r)));
  }
}

/** Remove local CID with sequence number seq, returning (remaining-reversed . retired-cid-or-empty). */
// local
/** @param {readonly AcrQuicCc__QLocalCid[]} xs @param {bigint} seq @param {readonly AcrQuicCc__QLocalCid[]} acc @param {string} found @returns {[readonly AcrQuicCc__QLocalCid[], string]} */
function acr_quic_cc__dropLocalSeq(xs, seq, acc, found) {
  if ((xs === null)) {
    return cons(reverse(acc), found);
  } else if ((acr_quic_cc__qlocalcidSeq(head(xs)) === seq)) {
    return acr_quic_cc__dropLocalSeq(tail(xs), seq, acc, acr_quic_cc__qlocalcidCid(head(xs)));
  } else {
    return acr_quic_cc__dropLocalSeq(tail(xs), seq, cons(head(xs), acc), found);
  }
}

/** Handle RETIRE_CONNECTION_ID(seq): status 1 = PROTOCOL_VIOLATION (unknown seq), 0 = ok (unregisters retired CID). */
/** @param {AcrQuicCc__QCids} cs @param {bigint} seq @returns {[AcrQuicCc__QCids, bigint]} */
function acr_quic_cc__cidsRetireLocal(cs, seq) {
  if (((seq < 0n) || (seq > acr_quic_cc__qcidsLocalMax(cs)))) {
    return cons(cs, 1n);
  } else if ((al_len(acr_quic_cc__qcidsLocal(cs)) <= 1n)) {
    return cons(cs, 0n);
  } else {
    const r = acr_quic_cc__dropLocalSeq(acr_quic_cc__qcidsLocal(cs), seq, null, "");
    const rcid = tail(r);
    if ((al_len(rcid) === 0n)) {
      return cons(cs, 0n);
    } else {
      return cons(
        acr_quic_cc__makeQcids(
          acr_quic_cc__qcidsActiveSeq(cs),
          acr_quic_cc__qcidsRetireHi(cs),
          acr_quic_cc__qcidsPeer(cs),
          head(r),
          acr_quic_cc__qcidsLocalMax(cs),
          acr_quic_cc__qcidsEpReg(cs),
          cons(rcid, acr_quic_cc__qcidsEpUnreg(cs))
        ),
        0n
      );
    }
  }
}

/** Clear pending endpoint registration/unregistration queues after flushing them to the endpoint actor. */
/** @param {AcrQuicCc__QCids} cs @returns {AcrQuicCc__QCids} */
function acr_quic_cc__cidsClearEp(cs) {
  return acr_quic_cc__makeQcids(
    acr_quic_cc__qcidsActiveSeq(cs),
    acr_quic_cc__qcidsRetireHi(cs),
    acr_quic_cc__qcidsPeer(cs),
    acr_quic_cc__qcidsLocal(cs),
    acr_quic_cc__qcidsLocalMax(cs),
    null,
    null
  );
}

/** True when peer CID sequence number seq is already stored in xs. */
// local
/** @param {readonly AcrQuicCc__QPeerCid[]} xs @param {bigint} seq @returns {boolean} */
function acr_quic_cc__peerHasSeq(xs, seq) {
  if ((xs === null)) {
    return null;
  } else if ((acr_quic_cc__qpeercidSeq(head(xs)) === seq)) {
    return true;
  } else {
    return acr_quic_cc__peerHasSeq(tail(xs), seq);
  }
}

/** Drop peer CIDs with seq < rhi, returning (kept . retired-seqs). */
// local
/** @param {readonly AcrQuicCc__QPeerCid[]} xs @param {bigint} rhi @param {readonly AcrQuicCc__QPeerCid[]} kept @param {readonly bigint[]} rseqs @returns {[readonly AcrQuicCc__QPeerCid[], readonly bigint[]]} */
function acr_quic_cc__peerRetireBelow(xs, rhi, kept, rseqs) {
  if ((xs === null)) {
    return cons(reverse(kept), reverse(rseqs));
  } else {
    const e = head(xs);
    if ((acr_quic_cc__qpeercidSeq(e) < rhi)) {
      return acr_quic_cc__peerRetireBelow(tail(xs), rhi, kept, cons(acr_quic_cc__qpeercidSeq(e), rseqs));
    } else {
      return acr_quic_cc__peerRetireBelow(tail(xs), rhi, cons(e, kept), rseqs);
    }
  }
}

/**
 * Record a validated peer NEW_CONNECTION_ID(seq, ret, cid, tok), enforcing retire_prior_to and 8-entry cap.
 * Sequence numbers already below the prior retire_prior_to watermark are ignored (no duplicate retires).
 * Returns (updated-cs . (active-dcid . retire-seqs-to-send)).
 */
/** @param {AcrQuicCc__QCids} cs @param {string} curDcid @param {bigint} seq @param {bigint} ret @param {string} cid @param {string} tok @returns {[AcrQuicCc__QCids, [string, readonly bigint[]]]} */
function acr_quic_cc__cidsOnPeerNew(cs, curDcid, seq, ret, cid, tok) {
  const oldRhi = acr_quic_cc__qcidsRetireHi(cs);
  const rhi = w.imax(oldRhi, ret);
  const aseq = acr_quic_cc__qcidsActiveSeq(cs);
  if ((seq < oldRhi)) {
    return cons(cs, cons(curDcid, null));
  } else if ((seq < rhi)) {
    return cons(cs, cons(curDcid, ((seq === aseq) ? null : [seq])));
  } else {
    const pr = acr_quic_cc__peerRetireBelow(acr_quic_cc__qcidsPeer(cs), rhi, null, null);
    const kept = head(pr);
    const rseqs = tail(pr);
    const add = (
      al_bool((!(seq === aseq))) &&
      (al_bool((!(al_truthy(acr_quic_cc__peerHasSeq(kept, seq))))) && al_bool((al_len(kept) < 8n)))
    );
    const kept2 = (al_truthy(add) ? append(kept, [acr_quic_cc__makeQpeercid(seq, cid, tok)]) : kept);
    if (((aseq < rhi) && (!(kept2 === null)))) {
      const nxt = head(kept2);
      return cons(
        acr_quic_cc__makeQcids(
          acr_quic_cc__qpeercidSeq(nxt),
          rhi,
          tail(kept2),
          acr_quic_cc__qcidsLocal(cs),
          acr_quic_cc__qcidsLocalMax(cs),
          acr_quic_cc__qcidsEpReg(cs),
          acr_quic_cc__qcidsEpUnreg(cs)
        ),
        cons(acr_quic_cc__qpeercidCid(nxt), cons(aseq, rseqs))
      );
    } else {
      return cons(
        acr_quic_cc__makeQcids(
          aseq,
          rhi,
          kept2,
          acr_quic_cc__qcidsLocal(cs),
          acr_quic_cc__qcidsLocalMax(cs),
          acr_quic_cc__qcidsEpReg(cs),
          acr_quic_cc__qcidsEpUnreg(cs)
        ),
        cons(curDcid, rseqs)
      );
    }
  }
}

/**
 * Pop the next unused spare peer CID for active migration (RFC 9000 Section 9.5), returning
 * (updated-cs . (old-active-seq . new-dcid)), or nil when no unused peer CID is available.
 */
/** @param {AcrQuicCc__QCids} cs @returns {([AcrQuicCc__QCids, [bigint, string]] | null)} */
function acr_quic_cc__cidsPopPeer(cs) {
  const ps = acr_quic_cc__qcidsPeer(cs);
  if ((ps === null)) {
    return null;
  } else {
    const nxt = head(ps);
    const oldSeq = acr_quic_cc__qcidsActiveSeq(cs);
    const cs1 = acr_quic_cc__makeQcids(
      acr_quic_cc__qpeercidSeq(nxt),
      acr_quic_cc__qcidsRetireHi(cs),
      tail(ps),
      acr_quic_cc__qcidsLocal(cs),
      acr_quic_cc__qcidsLocalMax(cs),
      acr_quic_cc__qcidsEpReg(cs),
      acr_quic_cc__qcidsEpUnreg(cs)
    );
    return cons(cs1, cons(oldSeq, acr_quic_cc__qpeercidCid(nxt)));
  }
}

