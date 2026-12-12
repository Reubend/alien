// [Alien pure view (ts) | 36 fns, 4 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
function al_equal(a: any, b: any): any { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s: any): any { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out: number[] = [];
  for (const ch of s) {
    const c = ch.codePointAt(0)!;
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i: any): number { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

import * as w from "./acr_quic_wire";

export namespace acr_quic_cc {
  // export: qpath, make-qpath, qpath-ip, qpath-port, qpath-challenge, qpath-rx, qpath-tx, qpath-sent-ns, qpath-probe, qpath-secret, qpath-seq, qpath-with-rx, qpath-with-tx, qpath-with-probe, qpath-with-seq, empty-path, path-clear, path-next-token, path-record-client-chal, path-start-probe, path-amp-ok, path-add-rx, path-add-tx, qpeercid, make-qpeercid, qpeercid-seq, qpeercid-cid, qpeercid-tok, qlocalcid, make-qlocalcid, qlocalcid-seq, qlocalcid-cid, qcids, make-qcids, qcids-active-seq, qcids-retire-hi, qcids-peer, qcids-local, qcids-local-max, qcids-ep-reg, qcids-ep-unreg, cids-init, cids-has-local, cids-local-list, cids-issue-local, cids-retire-local, cids-clear-ep, cids-on-peer-new, cids-pop-peer, icbrt, cubic-k-ms, cubic-w-cubic, cubic-new-cong, cubic-on-path-change, cubic-rtt-update, cubic-on-ack, cubic-on-loss, cubic-burst-cap

  /**
   * Candidate peer address awaiting PATH_CHALLENGE / PATH_RESPONSE validation (ip "" = none),
   * plus per-connection 32-byte CSPRNG secret and monotonic counter for unpredictable tokens.
   */
  export interface QPath {
    readonly ip: string;
    readonly port: bigint;
    readonly challenge: string;
    readonly rx: bigint;
    readonly tx: bigint;
    readonly sentNs: bigint;
    readonly probe: string;
    readonly secret: string;
    readonly seq: bigint;
  }

  /** Empty path state carrying the connection's 32-byte CSPRNG path secret. */
  export function emptyPath(secret: string): QPath {
    return makeQpath("", 0n, "", 0n, 0n, 0n, "", secret, 0n);
  }

  /** Clear the active candidate path while preserving the connection's CSPRNG secret and counter. */
  export function pathClear(p: QPath): QPath {
    return makeQpath("", 0n, "", 0n, 0n, 0n, "", qpathSecret(p), qpathSeq(p));
  }

  /**
   * Derive an unpredictable 8-byte PATH_CHALLENGE token via sha256(secret || counter || ip || port)
   * and increment the monotonic per-connection counter (RFC 9000 Section 8.2.1).
   */
  export function pathNextToken(p: QPath, ip: string, port: bigint): [QPath, string] {
    const n = al_wrap((qpathSeq(p) + 1n));
    const cnt = (w.be32((n >> 32n)) + w.be32(n));
    const tok = al_sub((sha256((qpathSecret(p) + cnt + ip + ":" + al_str(port)))), 0n, 8n);
    return cons(qpathWithSeq(p, n), tok);
  }

  /** Record a client-initiated PATH_CHALLENGE token awaiting matching PATH_RESPONSE (RFC 9000 Section 9.2). */
  export function pathRecordClientChal(p: QPath, tok: string, now: bigint): QPath {
    return makeQpath("", 0n, tok, 0n, 0n, now, "", qpathSecret(p), qpathSeq(p));
  }

  /** Start or continue probing candidate path (ip, port): reuse challenge on same candidate, else mint fresh token. */
  export function pathStartProbe(p: QPath, ip: string, port: bigint, rx: bigint, now: bigint): QPath {
    if ((al_equal(ip, qpathIp(p)) && (port === qpathPort(p)) && (al_len(qpathChallenge(p)) > 0n))) {
      return pathAddRx(p, rx);
    } else {
      const nt = pathNextToken(p, ip, port);
      return makeQpath(ip, port, nt[1], rx, 0n, now, "", qpathSecret(nt[0]), qpathSeq(nt[0]));
    }
  }

  /** True when sending n bytes to the unvalidated candidate path respects the 3x anti-amplification limit. */
  export function pathAmpOk(p: QPath, n: bigint): boolean {
    return (
      al_bool((n >= 0n)) &&
      al_bool((w.fxSatAdd(w.imax(0n, qpathTx(p)), n) <= w.fxSatMulPos(3n, w.imax(0n, qpathRx(p)))))
    );
  }

  /** Credit n received bytes on the candidate path (clamped non-negative, saturating at 2^60 - 1). */
  export function pathAddRx(p: QPath, n: bigint): QPath {
    return qpathWithRx(p, w.fxSatAdd(w.imax(0n, qpathRx(p)), w.imax(0n, n)));
  }

  /** Debit n transmitted bytes on the candidate path (clamped non-negative, saturating at 2^60 - 1). */
  export function pathAddTx(p: QPath, n: bigint): QPath {
    return qpathWithTx(p, w.fxSatAdd(w.imax(0n, qpathTx(p)), w.imax(0n, n)));
  }

  /** Binary search for floor(cbrt(n)) over [lo, hi] with hi <= 1048575 so mid^3 stays below 2^60. */
  // local
  function icbrtLoop(n: bigint, lo: bigint, hi: bigint): bigint {
    if ((lo > hi)) {
      return hi;
    } else {
      const mid = (al_wrap((lo + hi)) >> 1n);
      const cube = al_wrap((al_wrap((mid * mid)) * mid));
      if ((cube === n)) {
        return mid;
      } else if ((cube < n)) {
        return icbrtLoop(n, al_wrap((mid + 1n)), hi);
      } else {
        return icbrtLoop(n, lo, al_wrap((mid - 1n)));
      }
    }
  }

  /** Exact integer floor cube root for non-negative fixnums. */
  export function icbrt(n: bigint): bigint {
    if ((n <= 0n)) {
      return 0n;
    } else if ((n <= 1n)) {
      return 1n;
    } else {
      return icbrtLoop(n, 1n, w.imin(n, 1048575n));
    }
  }

  /**
   * RFC 9438 Section 4.1 inflection time K in milliseconds: cbrt((W_max / SMSS) * (1 - beta) / C) * 1000
   * = cbrt(W_max * 625000) for SMSS = 1200, beta = 0.7, C = 0.4.
   */
  export function cubicKMs(wMax: bigint): bigint {
    if ((wMax <= 0n)) {
      return 0n;
    } else {
      return icbrt(al_wrap((w.imin(wMax, 1000000000n) * 625000n)));
    }
  }

  /**
   * RFC 9438 Section 4.1 W_cubic(t) in bytes at elapsed time t-ms (ms) for origin w-max and K = k-ms.
   * W_cubic(t) = W_max + 0.4 * 1200 * ((t - K) / 1000)^3 = W_max + (480 * (t - K)^3) / 10^9.
   */
  export function cubicWCubic(wMax: bigint, kMs: bigint, tMs: bigint): bigint {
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
  export function cubicNewCong(): w.Qcong {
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
  export function cubicOnPathChange(cc: w.Qcong, oldIp: string, newIp: string): w.Qcong {
    if (al_equal(oldIp, newIp)) {
      return cc;
    } else {
      return cubicNewCong();
    }
  }

  /** Update RFC 9002 RTT estimates and HyStart++ (RFC 9406) slow-start delay detector. */
  export function cubicRttUpdate(cc: w.Qcong, sample: bigint): w.Qcong {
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
  function cubicWestInc(acked: bigint, cwSafe: bigint): bigint {
    if (((acked <= 100000000000000n) && (cwSafe <= 67818912035696880n))) {
      return al_wrap(al_div(al_wrap((acked * 10800n)), al_wrap((17n * cwSafe))));
    } else {
      return al_wrap(al_div(w.fxSatMulPos(al_wrap(al_div(acked, 17n)), 10800n), cwSafe));
    }
  }

  /** Overflow-free floor((diff * acked) / cw-safe) with diff > 0, acked >= 0, cw-safe >= 1200. */
  // local
  function cubicScaleDiv(diff: bigint, acked: bigint, cwSafe: bigint): bigint {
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
  function cubicMulRatio(cw: bigint, num: bigint, den: bigint): bigint {
    const c = w.imax(0n, cw);
    return al_wrap((al_wrap((al_wrap(al_div(c, den)) * num)) + al_wrap(al_div(al_wrap((al_mod(c, den) * num)), den))));
  }

  /** CUBIC congestion avoidance step on one acknowledged packet of size acked at timestamp now (ns). */
  // local
  function cubicCaAck(cc: w.Qcong, acked: bigint, now: bigint): w.Qcong {
    const cw = w.imax(0n, w.qcongCwnd(cc));
    const ap = w.imax(0n, acked);
    const ep0 = w.qcongEpochStart(cc);
    const cc1 = (
      (ep0 > 0n)
        ? cc
        : (() => {
          const wm = w.qcongWMax(cc);
          const orig = ((cw < wm) ? wm : cw);
          const kms = ((cw < wm) ? cubicKMs(wm) : 0n);
          return w.qcongWithWEst(
            w.qcongWithKMs(w.qcongWithOriginPoint(w.qcongWithEpochStart(cc, w.imax(1n, now)), orig), kms),
            cw
          );
        })()
    );
    const tMs = w.imax(0n, al_wrap(al_div(w.fxSatSub(now, w.qcongEpochStart(cc1)), 1000000n)));
    const rttMs = w.imax(1n, al_wrap(al_div(w.imax(0n, w.qcongSrtt(cc1)), 1000000n)));
    const wt = cubicWCubic(w.qcongOriginPoint(cc1), w.qcongKMs(cc1), w.fxSatAdd(tMs, rttMs));
    const cwSafe = w.imax(1200n, cw);
    const west = w.fxSatAdd(w.qcongWEst(cc1), w.imax(1n, cubicWestInc(ap, cwSafe)));
    const cap15 = w.fxSatAdd(cw, al_wrap(al_div(cw, 2n)));
    const target = w.imin(cap15, w.imax(wt, west));
    const inc = (
      (target > cw)
        ? w.imax(1n, cubicScaleDiv(al_wrap((target - cw)), ap, cwSafe))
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
  export function cubicOnAck<F>(cc: w.Qcong, p: w.Qsent<F>, now: bigint): w.Qcong {
    const sz = w.imax(0n, w.qsentSize(p));
    const bif = w.qcongWithBif(cc, w.imax(0n, w.fxSatSub(w.qcongBif(cc), sz)));
    if ((w.qsentTime(p) <= w.qcongRecovery(cc))) {
      return bif;
    } else if ((w.qcongCwnd(cc) < w.qcongSsthresh(cc))) {
      const grow = ((w.qcongCssRounds(cc) > 0n) ? w.imax(1n, (sz >> 2n)) : sz);
      return w.qcongWithCwnd(bif, w.fxSatAdd(w.imax(0n, w.qcongCwnd(cc)), grow));
    } else {
      return cubicCaAck(bif, sz, now);
    }
  }

  /** RFC 9438 Section 4.6/4.7 CUBIC congestion event: multiplicative decrease beta = 0.7 with fast convergence. */
  export function cubicOnLoss(cc: w.Qcong, sentTime: bigint, now: bigint): w.Qcong {
    if ((sentTime <= w.qcongRecovery(cc))) {
      return cc;
    } else {
      const cw = w.imax(0n, w.qcongCwnd(cc));
      const wlast = w.qcongWLastMax(cc);
      const wmax = ((cw < wlast) ? cubicMulRatio(cw, 17n, 20n) : cw);
      const ncw = w.imax(2400n, cubicMulRatio(cw, 7n, 10n));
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
  export function cubicBurstCap(cc: w.Qcong): bigint {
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
  export interface QPeerCid {
    readonly seq: bigint;
    readonly cid: string;
    readonly tok: string;
  }

  /** One active locally issued Connection ID (seq 0 is initial scid; seq >= 1 issued via NEW_CONNECTION_ID). */
  export interface QLocalCid {
    readonly seq: bigint;
    readonly cid: string;
  }

  /**
   * Per-connection CID pool tracking active peer DCID seq, retire_prior_to watermark, bounded spare peer
   * CIDs (max 8), active local SCIDs and pending endpoint routing table updates.
   */
  export interface QCids {
    readonly activeSeq: bigint;
    readonly retireHi: bigint;
    readonly peer: readonly QPeerCid[];
    readonly local: readonly QLocalCid[];
    readonly localMax: bigint;
    readonly epReg: readonly string[];
    readonly epUnreg: readonly string[];
  }

  /** Initial CID pool seeded with the connection's initial local SCID at sequence number 0. */
  export function cidsInit(scid: string): QCids {
    return makeQcids(0n, 0n, null, [makeQlocalcid(0n, scid)], 0n, null, null);
  }

  /** True when cid matches any currently active local CID in xs. */
  // local
  function localHasLoop(xs: readonly QLocalCid[], cid: string): boolean {
    if ((xs === null)) {
      return null;
    } else if (al_equal(qlocalcidCid(head(xs)), cid)) {
      return true;
    } else {
      return localHasLoop(tail(xs), cid);
    }
  }

  /** True when cid is an active local Connection ID for this connection. */
  export function cidsHasLocal(cs: QCids, cid: string): boolean {
    return localHasLoop(qcidsLocal(cs), cid);
  }

  /** Extract the raw byte strings of all active local CIDs. */
  // local
  function localCidsLoop(xs: readonly QLocalCid[], acc: readonly string[]): readonly string[] {
    if ((xs === null)) {
      return reverse(acc);
    } else {
      return localCidsLoop(tail(xs), cons(qlocalcidCid(head(xs)), acc));
    }
  }

  /** List of all active local CID strings (for endpoint cleanup on close). */
  export function cidsLocalList(cs: QCids): readonly string[] {
    return localCidsLoop(qcidsLocal(cs), null);
  }

  /** Mint rem fresh 8-byte CSPRNG-derived local CIDs and 16-byte stateless reset tokens starting at seq. */
  // local
  function issueLocalLoop(secret: string, seq: bigint, rem: bigint, loc: readonly QLocalCid[], reg: readonly string[], out: readonly [bigint, [string, string]][]): [readonly QLocalCid[], [readonly string[], readonly [bigint, [string, string]][]]] {
    if ((rem <= 0n)) {
      return cons(loc, cons(reg, reverse(out)));
    } else {
      const cid = al_sub((sha256((secret + "cid-id:" + al_str(seq)))), 0n, 8n);
      const tok = al_sub((sha256((secret + "cid-rst:" + al_str(seq)))), 0n, 16n);
      return issueLocalLoop(secret, al_wrap((seq + 1n)), al_wrap((rem - 1n)), append(loc, [makeQlocalcid(seq, cid)]), cons(cid, reg), cons(cons(seq, cons(cid, tok)), out));
    }
  }

  /** Issue count spare local CIDs, recording them in local and ep-reg and returning (cs . ((seq . (cid . tok)) ...)). */
  export function cidsIssueLocal(cs: QCids, secret: string, count: bigint): [QCids, readonly [bigint, [string, string]][]] {
    if ((count <= 0n)) {
      return cons(cs, null);
    } else {
      const start = al_wrap((qcidsLocalMax(cs) + 1n));
      const r = issueLocalLoop(secret, start, count, qcidsLocal(cs), qcidsEpReg(cs), null);
      const cs1 = makeQcids(
        qcidsActiveSeq(cs),
        qcidsRetireHi(cs),
        qcidsPeer(cs),
        r[0],
        al_wrap((qcidsLocalMax(cs) + count)),
        r[1][0],
        qcidsEpUnreg(cs)
      );
      return cons(cs1, r[1][1]);
    }
  }

  /** Remove local CID with sequence number seq, returning (remaining-reversed . retired-cid-or-empty). */
  // local
  function dropLocalSeq(xs: readonly QLocalCid[], seq: bigint, acc: readonly QLocalCid[], found: string): [readonly QLocalCid[], string] {
    if ((xs === null)) {
      return cons(reverse(acc), found);
    } else if ((qlocalcidSeq(head(xs)) === seq)) {
      return dropLocalSeq(tail(xs), seq, acc, qlocalcidCid(head(xs)));
    } else {
      return dropLocalSeq(tail(xs), seq, cons(head(xs), acc), found);
    }
  }

  /** Handle RETIRE_CONNECTION_ID(seq): status 1 = PROTOCOL_VIOLATION (unknown seq), 0 = ok (unregisters retired CID). */
  export function cidsRetireLocal(cs: QCids, seq: bigint): [QCids, bigint] {
    if (((seq < 0n) || (seq > qcidsLocalMax(cs)))) {
      return cons(cs, 1n);
    } else if ((al_len(qcidsLocal(cs)) <= 1n)) {
      return cons(cs, 0n);
    } else {
      const r = dropLocalSeq(qcidsLocal(cs), seq, null, "");
      const rcid = r[1];
      if ((al_len(rcid) === 0n)) {
        return cons(cs, 0n);
      } else {
        return cons(
          makeQcids(
            qcidsActiveSeq(cs),
            qcidsRetireHi(cs),
            qcidsPeer(cs),
            r[0],
            qcidsLocalMax(cs),
            qcidsEpReg(cs),
            cons(rcid, qcidsEpUnreg(cs))
          ),
          0n
        );
      }
    }
  }

  /** Clear pending endpoint registration/unregistration queues after flushing them to the endpoint actor. */
  export function cidsClearEp(cs: QCids): QCids {
    return makeQcids(
      qcidsActiveSeq(cs),
      qcidsRetireHi(cs),
      qcidsPeer(cs),
      qcidsLocal(cs),
      qcidsLocalMax(cs),
      null,
      null
    );
  }

  /** True when peer CID sequence number seq is already stored in xs. */
  // local
  function peerHasSeq(xs: readonly QPeerCid[], seq: bigint): boolean {
    if ((xs === null)) {
      return null;
    } else if ((qpeercidSeq(head(xs)) === seq)) {
      return true;
    } else {
      return peerHasSeq(tail(xs), seq);
    }
  }

  /** Drop peer CIDs with seq < rhi, returning (kept . retired-seqs). */
  // local
  function peerRetireBelow(xs: readonly QPeerCid[], rhi: bigint, kept: readonly QPeerCid[], rseqs: readonly bigint[]): [readonly QPeerCid[], readonly bigint[]] {
    if ((xs === null)) {
      return cons(reverse(kept), reverse(rseqs));
    } else {
      const e = head(xs);
      if ((qpeercidSeq(e) < rhi)) {
        return peerRetireBelow(tail(xs), rhi, kept, cons(qpeercidSeq(e), rseqs));
      } else {
        return peerRetireBelow(tail(xs), rhi, cons(e, kept), rseqs);
      }
    }
  }

  /**
   * Record a validated peer NEW_CONNECTION_ID(seq, ret, cid, tok), enforcing retire_prior_to and 8-entry cap.
   * Sequence numbers already below the prior retire_prior_to watermark are ignored (no duplicate retires).
   * Returns (updated-cs . (active-dcid . retire-seqs-to-send)).
   */
  export function cidsOnPeerNew(cs: QCids, curDcid: string, seq: bigint, ret: bigint, cid: string, tok: string): [QCids, [string, readonly bigint[]]] {
    const oldRhi = qcidsRetireHi(cs);
    const rhi = w.imax(oldRhi, ret);
    const aseq = qcidsActiveSeq(cs);
    if ((seq < oldRhi)) {
      return cons(cs, cons(curDcid, null));
    } else if ((seq < rhi)) {
      return cons(cs, cons(curDcid, ((seq === aseq) ? null : [seq])));
    } else {
      const pr = peerRetireBelow(qcidsPeer(cs), rhi, null, null);
      const kept = pr[0];
      const rseqs = pr[1];
      const add = (
        al_bool((!(seq === aseq))) &&
        (al_bool((!(al_truthy(peerHasSeq(kept, seq))))) && al_bool((al_len(kept) < 8n)))
      );
      const kept2 = (al_truthy(add) ? append(kept, [makeQpeercid(seq, cid, tok)]) : kept);
      if (((aseq < rhi) && (!(kept2 === null)))) {
        const nxt = head(kept2);
        return cons(
          makeQcids(
            qpeercidSeq(nxt),
            rhi,
            tail(kept2),
            qcidsLocal(cs),
            qcidsLocalMax(cs),
            qcidsEpReg(cs),
            qcidsEpUnreg(cs)
          ),
          cons(qpeercidCid(nxt), cons(aseq, rseqs))
        );
      } else {
        return cons(
          makeQcids(aseq, rhi, kept2, qcidsLocal(cs), qcidsLocalMax(cs), qcidsEpReg(cs), qcidsEpUnreg(cs)),
          cons(curDcid, rseqs)
        );
      }
    }
  }

  /**
   * Pop the next unused spare peer CID for active migration (RFC 9000 Section 9.5), returning
   * (updated-cs . (old-active-seq . new-dcid)), or nil when no unused peer CID is available.
   */
  export function cidsPopPeer(cs: QCids): [QCids, [bigint, string]] | null {
    const ps = qcidsPeer(cs);
    if ((ps === null)) {
      return null;
    } else {
      const nxt = head(ps);
      const oldSeq = qcidsActiveSeq(cs);
      const cs1 = makeQcids(
        qpeercidSeq(nxt),
        qcidsRetireHi(cs),
        tail(ps),
        qcidsLocal(cs),
        qcidsLocalMax(cs),
        qcidsEpReg(cs),
        qcidsEpUnreg(cs)
      );
      return cons(cs1, cons(oldSeq, qpeercidCid(nxt)));
    }
  }

}

