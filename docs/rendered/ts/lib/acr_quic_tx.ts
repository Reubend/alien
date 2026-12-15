// [Alien pure view (ts) | 80 fns, 10 structs | 11 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a: any, b: any) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a: any, b: any): any => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

import * as net from "./acr_net";

import * as tls from "./acr_tls";

import * as sup from "./acr_supervisor";

import * as w from "./acr_quic_wire";

import * as qc from "./acr_quic_crypto";

import * as qcc from "./acr_quic_cc";

import * as tc from "./acr_tls_crypto";

export namespace acr_quic_tx {
  // export: qgso, make-qgso, qgso-ok, qgso-gro, qgso-bursts, qgso-pkts, qgso-with-ok, qgso-with-gro, tx-gso-send, gro-drain, qkeyup, make-qkeyup, qkeyup-tx-sec, qkeyup-rx-sec, qkeyup-tx-phase, qkeyup-rx-phase, qkeyup-updates, qkeyup-first-tx-pn, qkeyup-first-rx-pn, qkeyup-prev-rx-key, qkeyup-prev-rx-iv, qkeyup-tx-pkts, qkeyup-rx-fails, qkeyup-integ-limit, qkeyup-conf-limit, qkeyup-with-tx-pkts, qkeyup-with-integ-limit, qkeyup-with-conf-limit, kuopenres, kuopenres-status, kuopenres-pn, kuopenres-payload, kuopenres-b0, kuopenres-ku, kuopenres-rx-key, kuopenres-rx-iv, kuopenres-rotate-tx, ku-empty, ku-init, ku-can-initiate, ku-derive-key-iv, ku-rotate-tx, ku-inc-tx-pkts, ku-clear-prev, ku-precompute-next-rx, ku-unprotect-1rtt, ku-unprotect-1rtt-cached, qslotku, qslotku-tx-phase, qslotku-rx-phase, qslotku-updates, qslotku-first-tx-pn, qslotku-first-rx-pn, qslotku-tx-pkts, qslotku-rx-fails, qslotku-integ-limit, qslotku-conf-limit, qslotku-with-tx-pkts, qslotku-with-integ-limit, qslotku-with-conf-limit, skuopenres, skuopenres-status, skuopenres-pn, skuopenres-payload, skuopenres-b0, skuopenres-ku, skuopenres-rotate-tx, sku-empty, sku-init, sku-live-p, sku-can-initiate, sku-clear-prev!, sku-rotate-tx!, sku-inc-tx-pkts, sku-unprotect-1rtt, sku-commit-rx!, sku-protect-1rtt, sku-mig-finish-probe, sku-wipe!, hsstepres, hsstepres-err, hsstepres-reason, hsstepres-hs, hsstepres-flow, hsstepres-c0, hsstepres-c1, hsstepres-hs-tx, hsstepres-hs-rx, hsstepres-ap-tx, hsstepres-ap-rx, hsstepres-est, hsstepres-discard, hs-step-msg, streampartres, streampartres-err, streampartres-msg, streampartres-streams, streampartres-new, streampartres-flow, stream-part-check, mig-build-probe, ack-fold, stream-gc-ready, rxpull, rxpull-data, rxpull-rest, rxpull-rest-len, rxpull-fin, pull-rx-chunks, stream-append-tx, stream-reset-tx, fillstep, fillstep-ok, fillstep-st, fillstep-fl, fillstep-off, fillstep-data, fillstep-fin, fillstep-used, fillstep-more, fill-one-stream, split-send-chunks, pto-deadline-val, chunk-dgrams, recv-dgram-batch, stop-reader-generic, close-after-reader-generic, kill-all-generic, close-all-generic, app-frame-room, ku-next-deadline, close-space-idx, mig-finish-probe, protect-space-pkt, bind-any-udp, initial-secrets-raw, conn-idle-expired, pid-alive-p

  /** Per-connection UDP GSO/GRO runtime state and transmit telemetry. */
  export interface QGso {
    readonly ok: boolean;
    readonly gro: boolean;
    readonly bursts: bigint;
    readonly pkts: bigint;
  }

  /** True when a negative sendmsg(UDP_SEGMENT) errno indicates unsupported GSO on this host/kernel/QEMU. */
  // local
  function gsoUnsupportedErrno(rc: bigint): boolean {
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
  function takeGsoRun(pkts: readonly string[], seg: bigint, tot: bigint, cnt: bigint, acc: readonly string[]): [readonly string[], readonly string[]] {
    if (((pkts === null) || (cnt >= 48n))) {
      return cons(reverse(acc), pkts);
    } else {
      const p = head(pkts);
      const n = al_len(p);
      if (((n <= 0n) || (al_wrap((tot + n)) > 60000n))) {
        return cons(reverse(acc), pkts);
      } else if ((n === seg)) {
        return takeGsoRun(tail(pkts), seg, al_wrap((tot + n)), al_wrap((cnt + 1n)), cons(p, acc));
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
  /** @caps !io */
  function txGsoLoop(fd: bigint, ip: string, port: bigint, pkts: readonly string[], g: QGso): QGso {
    if ((pkts === null)) {
      return g;
    } else if ((tail(pkts) === null)) {
      net.acrUdpSendToOpt(fd, ip, port, head(pkts), 0n);
      return g;
    } else if ((!al_truthy(qgsoOk(g)))) {
      net.udpSendBatch(fd, ip, port, pkts, 0n);
      return g;
    } else {
      const seg = al_len(head(pkts));
      const run = ((seg > 0n) ? takeGsoRun(pkts, seg, 0n, 0n, null) : cons(null, pkts));
      const grp = run[0];
      const rest = run[1];
      const cnt = al_len(grp);
      if ((cnt < 2n)) {
        net.acrUdpSendToOpt(fd, ip, port, head(pkts), 0n);
        return txGsoLoop(fd, ip, port, tail(pkts), g);
      } else {
        const rc = net.acrUdpSendGso(fd, ip, port, bytesConcat(grp), seg, 0n);
        if ((rc >= 0n)) {
          return txGsoLoop(fd, ip, port, rest, makeQgso(true, qgsoGro(g), al_wrap((qgsoBursts(g) + 1n)), al_wrap((qgsoPkts(g) + cnt))));
        } else if (al_truthy(gsoUnsupportedErrno(rc))) {
          net.udpSendBatch(fd, ip, port, pkts, 0n);
          return qgsoWithOk(g, null);
        } else {
          net.udpSendBatch(fd, ip, port, pkts, 0n);
          return g;
        }
      }
    }
  }

  /** Transmit a reversed packet list acc to ip:port using GSO coalescing with sendmmsg/sendto fallback. */
  /** @caps !io */
  export function txGsoSend(fd: bigint, ip: string, port: bigint, acc: readonly string[], g: QGso): QGso {
    if ((acc === null)) {
      return g;
    } else if ((tail(acc) === null)) {
      net.acrUdpSendToOpt(fd, ip, port, head(acc), 0n);
      return g;
    } else {
      return txGsoLoop(fd, ip, port, reverse(acc), g);
    }
  }

  /** Non-blocking drain of up to n additional ready UDP datagrams on a GRO socket. */
  /** @caps !io */
  export function groDrain(fd: bigint, n: bigint, acc: readonly [string, [string, readonly bigint[]]][]): readonly [string, [string, readonly bigint[]]][] {
    if ((n <= 0n)) {
      return acc;
    } else {
      const more = net.acrUdpRecvGro(fd, 65535n, 0n);
      if ((more === null)) {
        return acc;
      } else {
        return groDrain(fd, al_wrap((n - 1n)), append(acc, more));
      }
    }
  }

  /** Per-connection 1-RTT Key Update secrets, phase bits, previous read keys, and AEAD limit counters. */
  export interface QKeyUp {
    readonly txSec: string;
    readonly rxSec: string;
    readonly txPhase: bigint;
    readonly rxPhase: bigint;
    readonly updates: bigint;
    readonly firstTxPn: bigint;
    readonly firstRxPn: bigint;
    readonly prevRxKey: string;
    readonly prevRxIv: string;
    readonly txPkts: bigint;
    readonly rxFails: bigint;
    readonly integLimit: bigint;
    readonly confLimit: bigint;
  }

  /** Outcome of 1-RTT short-header unprotect: status 0 auth failure, 1 current/prev phase ok, 2 key update committed. */
  export interface KuOpenRes {
    readonly status: bigint;
    readonly pn: bigint;
    readonly payload: string;
    readonly b0: bigint;
    readonly ku: QKeyUp;
    readonly rxKey: string;
    readonly rxIv: string;
    readonly rotateTx: boolean;
  }

  /** Empty Key Update state before 1-RTT keys are installed. */
  export function kuEmpty(): QKeyUp {
    return makeQkeyup("", "", 0n, 0n, 0n, -1n, 0n, "", "", 0n, 0n, 4503599627370496n, 8388608n);
  }

  /** Initialize 1-RTT Key Update state from the initial application traffic secrets and negotiated cipher. */
  export function kuInit(cipher: bigint, txSec: string, rxSec: string): QKeyUp {
    return makeQkeyup(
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
  export function kuCanInitiate(ku: QKeyUp, largestAcked: bigint): boolean {
    return (
      al_truthy(qc.quicSecretLenOk(qkeyupTxSec(ku)))
        ? (
          al_bool((qkeyupTxPhase(ku) === qkeyupRxPhase(ku))) &&
          (al_bool((qkeyupFirstTxPn(ku) >= 0n)) && al_bool((largestAcked >= qkeyupFirstTxPn(ku))))
        )
        : null
    );
  }

  /** Discard previous-phase 1-RTT receive keys once the 3-PTO reordering window expires (RFC 9001 Section 6.5). */
  export function kuClearPrev(ku: QKeyUp): QKeyUp {
    if ((al_len(qkeyupPrevRxKey(ku)) === 0n)) {
      return ku;
    } else {
      return qkeyupWithPrevRxIv(qkeyupWithPrevRxKey(ku, ""), "");
    }
  }

  /**
   * Derive (key . iv) for a rotated 1-RTT application secret under its hash (HKDF-SHA384 for a 48-byte
   * TLS_AES_256_GCM_SHA384 secret, else HKDF-SHA256); the header protection key never changes.
   */
  export function kuDeriveKeyIv(cipher: bigint, sec: string): [string, string] {
    return cons(
      qc.quicHkdfLabel(sec, "quic key", qc.quicKeyLen(cipher)),
      qc.quicHkdfLabel(sec, "quic iv", 12n)
    );
  }

  /** Advance local 1-RTT write keys to the next key phase, returning (updated-ku . (new-key . new-iv)). */
  export function kuRotateTx(ku: QKeyUp, cipher: bigint, nextPn: bigint): [QKeyUp, [string, string]] {
    const ns = qc.quicNextAppSecret(qkeyupTxSec(ku));
    const kv = kuDeriveKeyIv(cipher, ns);
    const np = (qkeyupTxPhase(ku) ^ 1n);
    const ku2 = makeQkeyup(
      ns,
      qkeyupRxSec(ku),
      np,
      qkeyupRxPhase(ku),
      qkeyupUpdates(ku),
      nextPn,
      qkeyupFirstRxPn(ku),
      qkeyupPrevRxKey(ku),
      qkeyupPrevRxIv(ku),
      0n,
      qkeyupRxFails(ku),
      qkeyupIntegLimit(ku),
      qkeyupConfLimit(ku)
    );
    return cons(ku2, kv);
  }

  /** Increment the count of packets encrypted under the current 1-RTT write key. */
  export function kuIncTxPkts(ku: QKeyUp): QKeyUp {
    return qkeyupWithTxPkts(ku, al_wrap((qkeyupTxPkts(ku) + 1n)));
  }

  /** Record one 1-RTT AEAD authentication failure without mutating any key material or phase state. */
  // local
  function kuFail(ku: QKeyUp): KuOpenRes {
    return makeKuopenres(
      0n,
      -1n,
      "",
      0n,
      qkeyupWithRxFails(ku, al_wrap((qkeyupRxFails(ku) + 1n))),
      "",
      "",
      null
    );
  }

  /** Pre-derive the next-phase 1-RTT receive (secret . (key . iv)) once per epoch so forged flipped-phase packets do 0 HKDF work. */
  export function kuPrecomputeNextRx(cipher: bigint, rxSec: string): [string, [string, string]] {
    if ((!al_truthy(qc.quicSecretLenOk(rxSec)))) {
      return cons("", cons("", ""));
    } else {
      const ns = qc.quicNextAppSecret(rxSec);
      const kv = kuDeriveKeyIv(cipher, ns);
      return cons(ns, kv);
    }
  }

  /**
   * Unprotect a 1-RTT short header packet with RFC 9001 Section 6 Key Update and Section 6.4 out-of-order
   * previous-phase key retention; AEAD authentication MUST succeed before any key update is committed.
   * Uses precomputed next-phase (n-sec, n-key, n-iv) when provided so unauthenticated packets never trigger HKDF.
   */
  export function kuUnprotect1rttCached(ku: QKeyUp, cipher: bigint, pkt: string, pnoff: bigint, end: bigint, curKey: string, curIv: string, hp: string, largest: bigint, nSec: string, nKey: string, nIv: string): KuOpenRes {
    const u = qc.unmaskShortCipher(cipher, pkt, pnoff, end, hp, largest);
    if ((u === null)) {
      return kuFail(ku);
    } else {
      const pn = qc.unmaskedshortPn(u);
      const b0 = qc.unmaskedshortB0(u);
      const kp = ((b0 >> 2n) & 1n);
      const rxp = qkeyupRxPhase(ku);
      if ((kp === rxp)) {
        const pt = qc.openShortUnmasked(cipher, pkt, u, end, curKey, curIv);
        if ((pt === null)) {
          return kuFail(ku);
        } else {
          const ku2 = ((pn < qkeyupFirstRxPn(ku)) ? qkeyupWithFirstRxPn(ku, pn) : ku);
          return makeKuopenres(1n, pn, pt, b0, ku2, "", "", null);
        }
      } else if ((pn < qkeyupFirstRxPn(ku))) {
        if ((al_len(qkeyupPrevRxKey(ku)) > 0n)) {
          const pt = qc.openShortUnmasked(cipher, pkt, u, end, qkeyupPrevRxKey(ku), qkeyupPrevRxIv(ku));
          if ((pt === null)) {
            return kuFail(ku);
          } else {
            return makeKuopenres(1n, pn, pt, b0, ku, "", "", null);
          }
        } else {
          return kuFail(ku);
        }
      } else if ((!al_truthy(qc.quicSecretLenOk(qkeyupRxSec(ku))))) {
        return kuFail(ku);
      } else {
        const useCache = (al_bool((al_len(nSec) > 0n)) && (al_bool((al_len(nKey) > 0n)) && al_bool((al_len(nIv) > 0n))));
        const ns = (al_truthy(useCache) ? nSec : qc.quicNextAppSecret(qkeyupRxSec(ku)));
        const nk = (al_truthy(useCache) ? nKey : head(kuDeriveKeyIv(cipher, ns)));
        const niv = (al_truthy(useCache) ? nIv : tail(kuDeriveKeyIv(cipher, ns)));
        const pt = qc.openShortUnmasked(cipher, pkt, u, end, nk, niv);
        if ((pt === null)) {
          return kuFail(ku);
        } else {
          const rotTx = al_bool((!(qkeyupTxPhase(ku) === kp)));
          const ku2 = makeQkeyup(
            qkeyupTxSec(ku),
            ns,
            qkeyupTxPhase(ku),
            kp,
            al_wrap((qkeyupUpdates(ku) + 1n)),
            qkeyupFirstTxPn(ku),
            pn,
            curKey,
            curIv,
            qkeyupTxPkts(ku),
            qkeyupRxFails(ku),
            qkeyupIntegLimit(ku),
            qkeyupConfLimit(ku)
          );
          return makeKuopenres(2n, pn, pt, b0, ku2, nk, niv, rotTx);
        }
      }
    }
  }

  /** Unprotect a 1-RTT short header packet without a precomputed next-phase key cache (derives on demand). */
  export function kuUnprotect1rtt(ku: QKeyUp, cipher: bigint, pkt: string, pnoff: bigint, end: bigint, curKey: string, curIv: string, hp: string, largest: bigint): KuOpenRes {
    return kuUnprotect1rttCached(ku, cipher, pkt, pnoff, end, curKey, curIv, hp, largest, "", "", "");
  }

  /** Live 1-RTT connection key state backed by non-moving wipeable SecretSlots (zero GC traffic secrets/keys). */
  export interface QSlotKu {
    readonly cipher: bigint;
    readonly txSecSl: bigint;
    readonly rxSecSl: bigint;
    readonly txPhase: bigint;
    readonly rxPhase: bigint;
    readonly updates: bigint;
    readonly firstTxPn: bigint;
    readonly firstRxPn: bigint;
    readonly txKeySl: bigint;
    readonly txIv: string;
    readonly txHpSl: bigint;
    readonly txHp: string;
    readonly rxKeySl: bigint;
    readonly rxIv: string;
    readonly rxHpSl: bigint;
    readonly rxHp: string;
    readonly prevRxKeySl: bigint;
    readonly prevRxIv: string;
    readonly nextRxSecSl: bigint;
    readonly nextRxKeySl: bigint;
    readonly nextRxIv: string;
    readonly txPkts: bigint;
    readonly rxFails: bigint;
    readonly integLimit: bigint;
    readonly confLimit: bigint;
  }

  /** Outcome of 1-RTT SecretSlot unprotect: status 0 auth fail, 1 cur/prev ok, 2 candidate KU authenticated. */
  export interface SkuOpenRes {
    readonly status: bigint;
    readonly pn: bigint;
    readonly payload: string;
    readonly b0: bigint;
    readonly ku: QSlotKu;
    readonly rotateTx: boolean;
  }

  /** RFC 8446 / 9001 HkdfLabel wire encoding for secret-slot-hkdf-expand / -iv12. */
  // local
  function skuHkdfInfo(outLen: bigint, label: string): string {
    const full = ("tls13 " + label);
    return (bytesByte(((outLen >> 8n) & 255n)) + bytesByte((outLen & 255n)) + bytesByte(al_len(full)) + full + bytesByte(0n));
  }

  /** Hash algorithm ID (1=SHA-256, 2=SHA-384) and secret length (32/48) for cipher. */
  // local
  function skuHalg(cipher: bigint): bigint {
    if ((cipher === qc.cipherAes256Gcm())) {
      return 2n;
    } else {
      return 1n;
    }
  }

  /** Secret length in bytes (48 for AES-256-GCM-SHA384, 32 otherwise). */
  // local
  function skuSeclen(cipher: bigint): bigint {
    if ((cipher === qc.cipherAes256Gcm())) {
      return 48n;
    } else {
      return 32n;
    }
  }

  /** Wipe a SecretSlot handle if positive and live. */
  // local
  function wipeIf(h: bigint): boolean {
    if (((h > 0n) && al_truthy(secretSlotLiveP(h)))) {
      return secretSlotWipeBang(h);
    } else {
      return null;
    }
  }

  /** Empty SecretSlot 1-RTT key state prior to handshake completion. */
  export function skuEmpty(): QSlotKu {
    return makeQslotku(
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
  export function skuLiveP(sk: QSlotKu): boolean {
    return (
      (qslotkuTxKeySl(sk) > 0n)
        ? (
          al_truthy(secretSlotLiveP(qslotkuTxKeySl(sk)))
            ? ((qslotkuRxKeySl(sk) > 0n) ? secretSlotLiveP(qslotkuRxKeySl(sk)) : null)
            : null
        )
        : null
    );
  }

  /**
   * Initialize QSlotKu from initial 1-RTT application traffic secrets, moving all keys/secrets into SecretSlots
   * and precomputing the next RX key phase directly SecretSlot -> SecretSlot.
   */
  export function skuInit(cipher: bigint, txSec: string, rxSec: string): QSlotKu {
    const halg = ((al_len(rxSec) === 48n) ? 2n : 1n);
    const hl = al_len(rxSec);
    const kl = qc.quicKeyLen(cipher);
    const tSs = secretSlotFromBytes(txSec);
    const rSs = secretSlotFromBytes(rxSec);
    const tKs = secretSlotHkdfExpand(halg, tSs, skuHkdfInfo(kl, "quic key"), kl);
    const tIv = secretSlotHkdfIv12(halg, tSs, skuHkdfInfo(12n, "quic iv"));
    const rKs = secretSlotHkdfExpand(halg, rSs, skuHkdfInfo(kl, "quic key"), kl);
    const rIv = secretSlotHkdfIv12(halg, rSs, skuHkdfInfo(12n, "quic iv"));
    const aes128 = al_bool((cipher === qc.cipherAes128Gcm()));
    const tHps = (al_truthy(aes128) ? secretSlotHkdfExpand(halg, tSs, skuHkdfInfo(16n, "quic hp"), 16n) : 0n);
    const tHp = (al_truthy(aes128) ? "" : qc.quicHkdfLabel(txSec, "quic hp", kl));
    const rHps = (al_truthy(aes128) ? secretSlotHkdfExpand(halg, rSs, skuHkdfInfo(16n, "quic hp"), 16n) : 0n);
    const rHp = (al_truthy(aes128) ? "" : qc.quicHkdfLabel(rxSec, "quic hp", kl));
    const nrSs = secretSlotHkdfExpand(halg, rSs, skuHkdfInfo(hl, "quic ku"), hl);
    const nrKs = secretSlotHkdfExpand(halg, nrSs, skuHkdfInfo(kl, "quic key"), kl);
    const nrIv = secretSlotHkdfIv12(halg, nrSs, skuHkdfInfo(12n, "quic iv"));
    return makeQslotku(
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
  export function skuCanInitiate(sk: QSlotKu, largestAcked: bigint): boolean {
    return (
      al_truthy(skuLiveP(sk))
        ? (
          (qslotkuTxSecSl(sk) > 0n)
            ? (
              al_truthy(secretSlotLiveP(qslotkuTxSecSl(sk)))
                ? (
                  al_bool((qslotkuTxPhase(sk) === qslotkuRxPhase(sk))) &&
                  (al_bool((qslotkuFirstTxPn(sk) >= 0n)) && al_bool((largestAcked >= qslotkuFirstTxPn(sk))))
                )
                : null
            )
            : null
        )
        : null
    );
  }

  /** Deterministically wipe and clear previous-phase 1-RTT RX SecretSlot once 3-PTO window expires. */
  export function skuClearPrevBang(sk: QSlotKu): QSlotKu {
    const psl = qslotkuPrevRxKeySl(sk);
    if ((psl <= 0n)) {
      return sk;
    } else {
      const _w = wipeIf(psl);
      return qslotkuWithPrevRxIv(qslotkuWithPrevRxKeySl(sk, 0n), "");
    }
  }

  /** Advance local 1-RTT TX SecretSlots to the next key phase directly SecretSlot -> SecretSlot, wiping old TX slots. */
  export function skuRotateTxBang(sk: QSlotKu, nextPn: bigint): QSlotKu {
    const cipher = qslotkuCipher(sk);
    const oldSs = qslotkuTxSecSl(sk);
    const oldKs = qslotkuTxKeySl(sk);
    const hl = skuSeclen(cipher);
    const halg = skuHalg(cipher);
    const kl = qc.quicKeyLen(cipher);
    const nss = secretSlotHkdfExpand(halg, oldSs, skuHkdfInfo(hl, "quic ku"), hl);
    const nks = secretSlotHkdfExpand(halg, nss, skuHkdfInfo(kl, "quic key"), kl);
    const niv = secretSlotHkdfIv12(halg, nss, skuHkdfInfo(12n, "quic iv"));
    const _w1 = wipeIf(oldKs);
    const _w2 = wipeIf(oldSs);
    return makeQslotku(
      cipher,
      nss,
      qslotkuRxSecSl(sk),
      (qslotkuTxPhase(sk) ^ 1n),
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
      0n,
      qslotkuRxFails(sk),
      qslotkuIntegLimit(sk),
      qslotkuConfLimit(sk)
    );
  }

  /** Increment the count of packets encrypted under the current 1-RTT TX SecretSlot. */
  export function skuIncTxPkts(sk: QSlotKu): QSlotKu {
    return qslotkuWithTxPkts(sk, al_wrap((qslotkuTxPkts(sk) + 1n)));
  }

  /** Record one 1-RTT AEAD authentication failure without mutating any SecretSlot. */
  // local
  function skuFail(sk: QSlotKu): SkuOpenRes {
    return makeSkuopenres(0n, -1n, "", 0n, qslotkuWithRxFails(sk, al_wrap((qslotkuRxFails(sk) + 1n))), null);
  }

  /**
   * Unprotect a 1-RTT packet using SecretSlot current/prev/next keys WITHOUT committing a candidate Key Update
   * until caller passes state/reserved-bit/dup-PN checks (zero SecretSlot mutation on rejected candidate).
   */
  export function skuUnprotect1rtt(sk: QSlotKu, pkt: string, pnoff: bigint, end: bigint, largest: bigint): SkuOpenRes {
    if ((!al_truthy(skuLiveP(sk)))) {
      return skuFail(sk);
    } else {
      const cipher = qslotkuCipher(sk);
      const u = qc.unmaskShortSlotCipher(cipher, pkt, pnoff, end, qslotkuRxHpSl(sk), qslotkuRxHp(sk), largest);
      if ((u === null)) {
        return skuFail(sk);
      } else {
        const pn = qc.unmaskedshortPn(u);
        const b0 = qc.unmaskedshortB0(u);
        const kp = ((b0 >> 2n) & 1n);
        const rxp = qslotkuRxPhase(sk);
        if ((kp === rxp)) {
          const pt = qc.openShortSlotUnmasked(cipher, pkt, u, end, qslotkuRxKeySl(sk), qslotkuRxIv(sk));
          if ((pt === null)) {
            return skuFail(sk);
          } else {
            const sk2 = ((pn < qslotkuFirstRxPn(sk)) ? qslotkuWithFirstRxPn(sk, pn) : sk);
            return makeSkuopenres(1n, pn, pt, b0, sk2, null);
          }
        } else if ((pn < qslotkuFirstRxPn(sk))) {
          if ((qslotkuPrevRxKeySl(sk) > 0n)) {
            const pt = qc.openShortSlotUnmasked(cipher, pkt, u, end, qslotkuPrevRxKeySl(sk), qslotkuPrevRxIv(sk));
            if ((pt === null)) {
              return skuFail(sk);
            } else {
              return makeSkuopenres(1n, pn, pt, b0, sk, null);
            }
          } else {
            return skuFail(sk);
          }
        } else if (((qslotkuNextRxKeySl(sk) <= 0n) || (!al_truthy(secretSlotLiveP(qslotkuNextRxKeySl(sk)))))) {
          return skuFail(sk);
        } else {
          const pt = qc.openShortSlotUnmasked(cipher, pkt, u, end, qslotkuNextRxKeySl(sk), qslotkuNextRxIv(sk));
          if ((pt === null)) {
            return skuFail(sk);
          } else {
            return makeSkuopenres(2n, pn, pt, b0, sk, al_bool((!(qslotkuTxPhase(sk) === kp))));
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
  export function skuCommitRxBang(sk: QSlotKu, pn: bigint, rotTx: boolean, nextTxPn: bigint): QSlotKu {
    const cipher = qslotkuCipher(sk);
    const hl = skuSeclen(cipher);
    const halg = skuHalg(cipher);
    const kl = qc.quicKeyLen(cipher);
    const newRxSs = qslotkuNextRxSecSl(sk);
    const newRxKs = qslotkuNextRxKeySl(sk);
    const newRxIv = qslotkuNextRxIv(sk);
    const _w1 = wipeIf(qslotkuRxSecSl(sk));
    const _w2 = wipeIf(qslotkuPrevRxKeySl(sk));
    const nnSs = secretSlotHkdfExpand(halg, newRxSs, skuHkdfInfo(hl, "quic ku"), hl);
    const nnKs = secretSlotHkdfExpand(halg, nnSs, skuHkdfInfo(kl, "quic key"), kl);
    const nnIv = secretSlotHkdfIv12(halg, nnSs, skuHkdfInfo(12n, "quic iv"));
    const sk1 = makeQslotku(
      cipher,
      qslotkuTxSecSl(sk),
      newRxSs,
      qslotkuTxPhase(sk),
      (qslotkuRxPhase(sk) ^ 1n),
      al_wrap((qslotkuUpdates(sk) + 1n)),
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
      qslotkuConfLimit(sk)
    );
    if (al_truthy(rotTx)) {
      return skuRotateTxBang(sk1, nextTxPn);
    } else {
      return sk1;
    }
  }

  /** Protect a 1-RTT short header packet directly from QSlotKu TX SecretSlots (optional 1200 B path padding). */
  export function skuProtect1rtt(sk: QSlotKu, dcid: string, pn: bigint, la: bigint, raw: string, padPath: boolean): string {
    if ((!al_truthy(skuLiveP(sk)))) {
      return "";
    } else {
      const payload = (al_truthy(padPath) ? w.padShort1200(raw, al_len(dcid), pn, la) : raw);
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
        qslotkuTxHp(sk)
      );
    }
  }

  /** Build a padded migration probe packet directly from QSlotKu TX SecretSlots if anti-amplification permits. */
  export function skuMigFinishProbe(p1: qcc.Qpath, sk: QSlotKu, dcid: string, pn: bigint, la: bigint, raw: string): [qcc.Qpath, boolean] {
    const ppkt = skuProtect1rtt(sk, dcid, pn, la, raw, qcc.pathAmpOk(p1, 1200n));
    const ok = ((al_len(ppkt) > 0n) ? qcc.pathAmpOk(p1, al_len(ppkt)) : null);
    return cons((al_truthy(ok) ? qcc.qpathWithProbe(qcc.pathAddTx(p1, al_len(ppkt)), ppkt) : p1), ok);
  }

  /** Deterministically wipe (store-rel + fence) every live SecretSlot owned by QSlotKu. */
  export function skuWipeBang(sk: QSlotKu): QSlotKu {
    const _1 = wipeIf(qslotkuTxSecSl(sk));
    const _2 = wipeIf(qslotkuRxSecSl(sk));
    const _3 = wipeIf(qslotkuTxKeySl(sk));
    const _4 = wipeIf(qslotkuRxKeySl(sk));
    const _5 = wipeIf(qslotkuPrevRxKeySl(sk));
    const _6 = wipeIf(qslotkuNextRxSecSl(sk));
    const _7 = wipeIf(qslotkuNextRxKeySl(sk));
    const _8 = wipeIf(qslotkuTxHpSl(sk));
    const _9 = wipeIf(qslotkuRxHpSl(sk));
    return skuEmpty();
  }

  /** Outcome of processing one TLS 1.3 handshake message inside QUIC CRYPTO frames. */
  export interface HsStepRes {
    readonly err: bigint;
    readonly reason: string;
    readonly hs: w.Qhs;
    readonly flow: w.Qflow;
    readonly c0: string;
    readonly c1: string;
    readonly hsTx: string;
    readonly hsRx: string;
    readonly apTx: string;
    readonly apRx: string;
    readonly est: boolean;
    readonly discard: bigint;
  }

  /** Construct an error handshake step result. */
  // local
  function hsErr(code: bigint, reason: string, hs: w.Qhs, fl: w.Qflow): HsStepRes {
    return makeHsstepres(code, reason, hs, fl, "", "", "", "", "", "", null, 0n);
  }

  /** Construct a successful handshake step result updating only hs and flow. */
  // local
  function hsOk(hs: w.Qhs, fl: w.Qflow): HsStepRes {
    return makeHsstepres(-1n, "", hs, fl, "", "", "", "", "", "", null, 0n);
  }

  /**
   * Drop ephemeral private material, handshake secrets, and transcript once handshake completes so live QHs cannot
   * reconstruct initial 1-RTT secrets after key updates.
   */
  // local
  function qhsScrub(hs: w.Qhs, step: bigint): w.Qhs {
    return w.makeQhs("", "", "", "", "", "", "", w.qhsPeerKey(hs), step, w.qhsCipher(hs), w.qhsCipherPref(hs));
  }

  /** Client: ServerHello -> cipher suite, X25519/X25519MLKEM768 secret, handshake traffic secrets. */
  // local
  function hsCliSh(hs: w.Qhs, fl: w.Qflow, body: string, raw: string): HsStepRes {
    const sh = qc.tlsParseSh(body, w.qhsCipherPref(hs));
    if ((sh === null)) {
      return hsErr(306n, "bad ServerHello", hs, fl);
    } else {
      const cipher = head(sh);
      const shared = qc.quicCliKex(w.qhsPriv(hs), tail(sh));
      if ((al_len(shared) === 0n)) {
        return hsErr(303n, "degenerate key share", hs, fl);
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
        return makeHsstepres(-1n, "", hs2, fl, "", "", nth(1n, sec), nth(2n, sec), "", "", null, 0n);
      }
    }
  }

  /** Client: EncryptedExtensions -> ALPN check and peer transport parameters. */
  // local
  function hsCliEe(hs: w.Qhs, fl: w.Qflow, alpn: string, dcid: string, odcid: string, body: string, raw: string): HsStepRes {
    const ee = qc.tlsParseEe(body);
    if ((ee === null)) {
      return hsErr(306n, "bad EncryptedExtensions", hs, fl);
    } else {
      const tpm = w.decodeTp(tail(ee), 0n, new Map());
      if ((!(al_equal(head(ee), alpn)))) {
        return hsErr(376n, "ALPN mismatch", hs, fl);
      } else if ((tpm === null)) {
        return hsErr(8n, "malformed transport parameters", hs, fl);
      } else {
        const fl2 = w.peerTpFlow(tpm, fl, true, dcid, odcid);
        if ((fl2 === null)) {
          return hsErr(8n, "transport parameter error", hs, fl);
        } else {
          return hsOk(w.qhsWithStep(w.qhsWithTranscript(hs, (w.qhsTranscript(hs) + raw)), 2n), fl2);
        }
      }
    }
  }

  /** Client: Certificate (X.509 DER Ed25519 or ML-DSA-44/65/87) -> extract the leaf public key and verify the pin. */
  // local
  function hsCliCert(hs: w.Qhs, fl: w.Qflow, pin: string, body: string, raw: string): HsStepRes {
    const ck = qc.tlsParseCertKey(body);
    const pub = ((ck === null) ? "" : tail(ck));
    if ((al_len(pub) === 0n)) {
      return hsErr(298n, "bad certificate", hs, fl);
    } else if (((al_len(pin) > 0n) && (!(al_equal(pin, pub))))) {
      return hsErr(298n, "server key does not match pin", hs, fl);
    } else {
      return hsOk(w.qhsWithStep(w.qhsWithPeerKey(w.qhsWithTranscript(hs, (w.qhsTranscript(hs) + raw)), pub), 3n), fl);
    }
  }

  /** Client: CertificateVerify -> Ed25519 or ML-DSA proof of possession over the suite's transcript hash. */
  // local
  function hsCliCv(hs: w.Qhs, fl: w.Qflow, body: string, raw: string): HsStepRes {
    const th = tc.tlsTh(w.qhsCipher(hs), w.qhsTranscript(hs));
    const cv = qc.tlsParseCv(body);
    if (((cv === null) || (!(al_truthy(qc.quicCvVerify(w.qhsPeerKey(hs), head(cv), tail(cv), th)))))) {
      return hsErr(307n, "CertificateVerify failed", hs, fl);
    } else {
      return hsOk(w.qhsWithStep(w.qhsWithTranscript(hs, (w.qhsTranscript(hs) + raw)), 4n), fl);
    }
  }

  /** Client: server Finished -> 1-RTT secrets, client Finished, discard Initial space. */
  // local
  function hsCliFin(hs: w.Qhs, fl: w.Qflow, body: string, raw: string): HsStepRes {
    const expect = w.finishedMac(w.qhsSHs(hs), tc.tlsTh(w.qhsCipher(hs), w.qhsTranscript(hs)));
    if ((!(al_truthy(w.ctEq(body, expect))))) {
      return hsErr(307n, "server Finished mismatch", hs, fl);
    } else {
      const tr = (w.qhsTranscript(hs) + raw);
      const th = tc.tlsTh(w.qhsCipher(hs), tr);
      const aps = w.apSecrets(w.qhsHsSecret(hs), th);
      const cfin = w.hsWrap(20n, w.finishedMac(w.qhsCHs(hs), th));
      const hs2 = qhsScrub(hs, 5n);
      return makeHsstepres(-1n, "", hs2, fl, "", cfin, "", "", head(aps), tail(aps), true, 1n);
    }
  }

  /** Server: ClientHello -> ServerHello, full server flight, handshake and 1-RTT traffic secrets. */
  // local
  function hsSrvCh(hs: w.Qhs, fl: w.Qflow, alpn: string, seed: string, pub: string, dcid: string, odcid: string, localTp: string, body: string, raw: string): HsStepRes {
    const ch = qc.tlsParseCh(body, alpn, w.qhsCipherPref(hs));
    if ((!(qc.tlschparsedErr(ch) === 0n))) {
      return hsErr(qc.tlschparsedErr(ch), "bad ClientHello", hs, fl);
    } else {
      const tpm = w.decodeTp(qc.tlschparsedTp(ch), 0n, new Map());
      const kx = qc.quicSrvKex(w.qhsPriv(hs), qc.tlschparsedPeerPub(ch));
      if ((tpm === null)) {
        return hsErr(8n, "malformed transport parameters", hs, fl);
      } else if ((al_len(tail(kx)) === 0n)) {
        return hsErr(303n, "degenerate key share", hs, fl);
      } else if ((!(al_truthy(qc.tlsChSigOffered(body, qc.quicServerScheme(seed, pub)))))) {
        return hsErr(296n, "no common signature algorithm", hs, fl);
      } else {
        const fl2 = w.peerTpFlow(tpm, fl, null, dcid, odcid);
        if ((fl2 === null)) {
          return hsErr(8n, "transport parameter error", hs, fl);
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
          return makeHsstepres(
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
  function hsSrvFin(hs: w.Qhs, fl: w.Qflow, body: string): HsStepRes {
    const expect = w.finishedMac(w.qhsCHs(hs), tc.tlsTh(w.qhsCipher(hs), w.qhsTranscript(hs)));
    if ((!(al_truthy(w.ctEq(body, expect))))) {
      return hsErr(307n, "client Finished mismatch", hs, fl);
    } else {
      return makeHsstepres(-1n, "", qhsScrub(hs, 12n), fl, "", "", "", "", "", "", true, 2n);
    }
  }

  /** Dispatch one complete TLS 1.3 handshake message by role, space, and expected step. */
  export function hsStepMsg(cl: boolean, i: bigint, mt: bigint, hs: w.Qhs, fl: w.Qflow, alpn: string, seed: string, pub: string, dcid: string, odcid: string, localTp: string, body: string, raw: string): HsStepRes {
    const step = w.qhsStep(hs);
    if ((al_truthy(cl) && (i === 0n) && (mt === 2n) && (step === 0n))) {
      return hsCliSh(hs, fl, body, raw);
    } else if ((al_truthy(cl) && (i === 1n) && (mt === 8n) && (step === 1n))) {
      return hsCliEe(hs, fl, alpn, dcid, odcid, body, raw);
    } else if ((al_truthy(cl) && (i === 1n) && (mt === 11n) && (step === 2n))) {
      return hsCliCert(hs, fl, pub, body, raw);
    } else if ((al_truthy(cl) && (i === 1n) && (mt === 15n) && (step === 3n))) {
      return hsCliCv(hs, fl, body, raw);
    } else if ((al_truthy(cl) && (i === 1n) && (mt === 20n) && (step === 4n))) {
      return hsCliFin(hs, fl, body, raw);
    } else if (((!al_truthy(cl)) && (i === 0n) && (mt === 1n) && (step === 10n))) {
      return hsSrvCh(hs, fl, alpn, seed, pub, dcid, odcid, localTp, body, raw);
    } else if (((!al_truthy(cl)) && (i === 1n) && (mt === 20n) && (step === 11n))) {
      return hsSrvFin(hs, fl, body);
    } else {
      return hsErr(266n, "unexpected handshake message", hs, fl);
    }
  }

  /** Result of validating a receive- or send-side stream frame and opening implicit peer streams. */
  export interface StreamPartRes {
    readonly err: bigint;
    readonly msg: string;
    readonly streams: ReadonlyMap<bigint, w.Qstream>;
    readonly new_: readonly bigint[];
    readonly flow: w.Qflow;
  }

  /** Implicitly open peer streams of one type with indices from..to in O(n) via reversed accumulation (RFC 9000 3.2). */
  // local
  function openPeerAcc(cl: boolean, uni: boolean, from: bigint, to_2: bigint, msd: bigint, sm: ReadonlyMap<bigint, w.Qstream>, acc: readonly bigint[], ns: readonly bigint[], fl: w.Qflow): StreamPartRes {
    if ((from > to_2)) {
      return makeStreampartres(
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
      return openPeerAcc(cl, uni, al_wrap((from + 1n)), to_2, msd, mapPut(sm, sid, st), cons(sid, acc), ns, fl);
    }
  }

  /** Implicitly open peer streams of one type with indices from..to (RFC 9000 Section 3.2). */
  // local
  function openPeerLoop(cl: boolean, uni: boolean, from: bigint, to_2: bigint, msd: bigint, sm: ReadonlyMap<bigint, w.Qstream>, ns: readonly bigint[], fl: w.Qflow): StreamPartRes {
    return openPeerAcc(cl, uni, from, to_2, msd, sm, null, ns, fl);
  }

  /**
   * Validate a receive-side (send-side = nil) or send-side (send-side = t) stream frame,
   * enforcing direction/limits and opening implicit peer streams as required by RFC 9000 Section 3.2.
   */
  export function streamPartCheck(cl: boolean, sendSide: boolean, sid: bigint, what: string, msd: bigint, sm: ReadonlyMap<bigint, w.Qstream>, ns: readonly bigint[], fl: w.Qflow): StreamPartRes {
    const local = al_bool(((sid & 1n) === (al_truthy(cl) ? 0n : 1n)));
    const uni = w.uniSid(sid);
    const idx = (sid >> 2n);
    if (((!al_truthy(sendSide)) && al_truthy(local) && al_truthy(uni))) {
      return makeStreampartres(5n, (what + " on send-only stream"), sm, ns, fl);
    } else if ((al_truthy(sendSide) && al_truthy(uni) && (!al_truthy(local)))) {
      return makeStreampartres(5n, (what + " on receive-only stream"), sm, ns, fl);
    } else if (sm.has(sid)) {
      return makeStreampartres(-1n, "", sm, ns, fl);
    } else if (al_truthy(local)) {
      const nxt = ((al_truthy(sendSide) && al_truthy(uni)) ? w.qflowNextUni(fl) : w.qflowNextBidi(fl));
      if ((idx < nxt)) {
        return makeStreampartres(-1n, "", sm, ns, fl);
      } else {
        return makeStreampartres(5n, (what + " on unopened stream"), sm, ns, fl);
      }
    } else {
      const cnt = (
        ((!al_truthy(sendSide)) && al_truthy(uni))
          ? w.qflowPeerUniCount(fl)
          : w.qflowPeerBidiCount(fl)
      );
      const lim = (((!al_truthy(sendSide)) && al_truthy(uni)) ? w.qflowOurMaxUni(fl) : w.qflowOurMaxBidi(fl));
      if ((idx < cnt)) {
        return makeStreampartres(-1n, "", sm, ns, fl);
      } else if ((idx >= lim)) {
        return makeStreampartres(4n, "stream limit exceeded", sm, ns, fl);
      } else {
        return openPeerLoop(cl, ((!al_truthy(sendSide)) ? uni : null), cnt, idx, msd, sm, ns, fl);
      }
    }
  }

  /** Build a padded RFC 9000 Section 8.2.1 1-RTT migration probe packet if candidate-path budget allows. */
  export function migBuildProbe(cipher: bigint, phase: bigint, dcid: string, pn: bigint, la: bigint, raw: string, key: string, iv: string, hp: string, pad1200: boolean): string {
    const pl = (al_truthy(pad1200) ? w.padShort1200(raw, al_len(dcid), pn, la) : raw);
    return qc.protectShortCipher(cipher, phase, dcid, pn, la, pl, key, iv, hp);
  }

  /** Fold newly acknowledged packets ps (in order) through CUBIC. */
  // local
  function ackCcFold<F>(cc: w.Qcong, ps: readonly w.Qsent<F>[], now: bigint): w.Qcong {
    if ((ps === null)) {
      return cc;
    } else {
      return ackCcFold(qcc.cubicOnAck(cc, head(ps), now), tail(ps), now);
    }
  }

  /**
   * Retire the packets ps that the ACK ranges rs cover from SentTree (one O(log n) range cut per ACK range,
   * not one delete per packet) and fold them through CUBIC, without copying QConn.
   */
  export function ackFold<F>(sent: w.Senttree<F>, cc: w.Qcong, ps: readonly w.Qsent<F>[], rs: readonly [bigint, bigint][], now: bigint): [w.Senttree<F>, w.Qcong] {
    return cons(w.snDelAcked(sent, rs), ackCcFold(cc, ps, now));
  }

  /** True when both receive and transmit directions of stream st are finished so it can be garbage collected. */
  export function streamGcReady(st: w.Qstream, local: boolean, uni: boolean): boolean {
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
  export interface RxPull {
    readonly data: string;
    readonly rest: readonly string[];
    readonly restLen: bigint;
    readonly fin: boolean;
  }

  /** Take leading chunks from forward-ordered xs up to max-bytes (always taking at least one chunk). */
  // local
  function takeRxChunks(xs: readonly string[], maxB: bigint, got: bigint, acc: readonly string[]): [readonly string[], readonly string[]] {
    if ((xs === null)) {
      return cons(reverse(acc), null);
    } else {
      const c = head(xs);
      const n = al_len(c);
      if (((!(acc === null)) && (al_wrap((got + n)) > maxB))) {
        return cons(reverse(acc), xs);
      } else {
        return takeRxChunks(tail(xs), maxB, al_wrap((got + n)), cons(c, acc));
      }
    }
  }

  /** Pull up to max-b bytes from reversed ready queue rq (total length rlen), preserving chunk order. */
  export function pullRxChunks(rq: readonly string[], rlen: bigint, finAll: boolean, maxB: bigint): RxPull {
    if ((rq === null)) {
      return makeRxpull("", null, 0n, finAll);
    } else if ((rlen <= maxB)) {
      const data = ((tail(rq) === null) ? head(rq) : bytesConcat(reverse(rq)));
      return makeRxpull(data, null, 0n, finAll);
    } else {
      const fwd = reverse(rq);
      const tk = takeRxChunks(fwd, maxB, 0n, null);
      const taken = tk[0];
      const rem = tk[1];
      const data = ((tail(taken) === null) ? head(taken) : bytesConcat(taken));
      return makeRxpull(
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
  function withTx(st: w.Qstream, head_2: string, pos: bigint, q: readonly string[], rq: readonly string[], unsent: bigint, off: bigint, fin: boolean, finSent: boolean): w.Qstream {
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
  export function streamAppendTx(st: w.Qstream, data: string, fin: boolean): w.Qstream {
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
      return withTx(st, data, 0n, null, null, n, w.qstreamTxOff(st), f, w.qstreamTxFinSent(st));
    } else {
      return withTx(st, w.qstreamTxHead(st), w.qstreamTxPos(st), w.qstreamTxQ(st), cons(data, w.qstreamTxRq(st)), al_wrap((u + n)), w.qstreamTxOff(st), f, w.qstreamTxFinSent(st));
    }
  }

  /** Abandon the send side (RFC 9000 Section 3.1 "Reset Sent"): mark st reset and drop every queued chunk. */
  export function streamResetTx(st: w.Qstream): w.Qstream {
    return w.qstreamWithTxReset(
      withTx(st, "", 0n, null, null, 0n, w.qstreamTxOff(st), w.qstreamTxFin(st), w.qstreamTxFinSent(st)),
      true
    );
  }

  /** Bytes taken off the front of a send queue and the queue (head, pos, q, rq) left behind. */
  export interface TxTake {
    readonly data: string;
    readonly head: string;
    readonly pos: bigint;
    readonly q: readonly string[];
    readonly rq: readonly string[];
  }

  /** One frame payload from the reversed pieces ps (zero-copy when a single piece). */
  // local
  function txqJoin(ps: readonly string[]): string {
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
  function txqTake(head_2: string, pos: bigint, q: readonly string[], rq: readonly string[], n: bigint, pieces: readonly string[]): TxTake {
    const hl = al_len(head_2);
    const r = al_wrap((hl - pos));
    if ((n < r)) {
      return makeTxtake(
        txqJoin(cons(al_sub(head_2, pos, al_wrap((pos + n))), pieces)),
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
        return makeTxtake(txqJoin(ps), "", 0n, null, null);
      } else if ((n === r)) {
        return makeTxtake(txqJoin(ps), head(fq), 0n, tail(fq), frq);
      } else {
        return txqTake(head(fq), 0n, tail(fq), frq, al_wrap((n - r)), ps);
      }
    }
  }

  /** Result of carving one STREAM frame payload out of a stream within room and flow credit. */
  export interface FillStep {
    readonly ok: boolean;
    readonly st: w.Qstream;
    readonly fl: w.Qflow;
    readonly off: bigint;
    readonly data: string;
    readonly fin: boolean;
    readonly used: bigint;
    readonly more: boolean;
  }

  /**
   * Carve one STREAM frame out of st within room bytes and stream/connection flow credit, coalescing across
   * queued chunk boundaries; FIN rides on the frame that drains the queue (or alone once it is empty).
   */
  export function fillOneStream(st: w.Qstream, fl: w.Qflow, sid: bigint, room: bigint): FillStep {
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
      return makeFillstep(null, st, fl, off, "", null, 0n, null);
    } else {
      const tk = (
        (n > 0n)
          ? txqTake(w.qstreamTxHead(st), w.qstreamTxPos(st), w.qstreamTxQ(st), w.qstreamTxRq(st), n, null)
          : makeTxtake("", "", 0n, null, null)
      );
      const d = txtakeData(tk);
      const m = al_len(d);
      const st2 = withTx(st, txtakeHead(tk), txtakePos(tk), txtakeQ(tk), txtakeRq(tk), al_wrap((rem - m)), al_wrap((off + m)), w.qstreamTxFin(st), al_or(w.qstreamTxFinSent(st), () => finNow));
      const fl2 = w.qflowWithTxData(fl, al_wrap((w.qflowTxData(fl) + m)));
      return makeFillstep(true, st2, fl2, off, d, finNow, al_wrap((hdr + m)), w.streamSendable(st2));
    }
  }

  /** Split a payload string into <= chunk-sz pieces so cross-actor stream sends hit the 4 KiB slab cache. */
  // local
  function splitChunksLoop(s: string, pos: bigint, n: bigint, csz: bigint, acc: readonly string[]): readonly string[] {
    if ((pos >= n)) {
      return reverse(acc);
    } else {
      const e = w.imin(n, al_wrap((pos + csz)));
      return splitChunksLoop(s, e, n, csz, cons(al_sub(s, pos, e), acc));
    }
  }

  /** Split s into <= csz byte slices (zero-copy single-element list when csz <= 0 or (len s) <= csz). */
  export function splitSendChunks(s: string, csz: bigint): readonly string[] {
    if (((csz <= 0n) || (al_len(s) <= csz))) {
      return [s];
    } else {
      return splitChunksLoop(s, 0n, al_len(s), csz, null);
    }
  }

  /** Compute PTO deadline for space i given latest in-flight send time ls and congestion state cc, or -1. */
  export function ptoDeadlineVal(ls: bigint, hasTx: boolean, cc: w.Qcong, i: bigint): bigint {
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
  function chunkDgramsLoop(ds: readonly [string, [string, readonly bigint[]]][], bytes: bigint, cur: readonly [string, [string, readonly bigint[]]][], out: readonly (readonly [string, [string, readonly bigint[]]][])[]): readonly (readonly [string, [string, readonly bigint[]]][])[] {
    if ((ds === null)) {
      return reverse(((cur === null) ? out : cons(reverse(cur), out)));
    } else {
      const it = head(ds);
      const sz = al_wrap((al_len(it[0]) + 96n));
      if (((!(cur === null)) && (al_wrap((bytes + sz)) > 3400n))) {
        return chunkDgramsLoop(tail(ds), sz, [it], cons(reverse(cur), out));
      } else {
        return chunkDgramsLoop(tail(ds), al_wrap((bytes + sz)), cons(it, cur), out);
      }
    }
  }

  /** Partition ds into <= 3400 B arrival-order sublists for lock-free 4 KiB actor mailbox delivery. */
  export function chunkDgrams(ds: readonly [string, [string, readonly bigint[]]][]): readonly (readonly [string, [string, readonly bigint[]]][])[] {
    return chunkDgramsLoop(ds, 0n, null, null);
  }

  /** Receive a batch of UDP datagrams via UDP_GRO recvmsg (with small-packet drain) or recvmmsg(2). */
  /** @caps !io */
  export function recvDgramBatch(fd: bigint, gro: boolean): readonly [string, [string, readonly bigint[]]][] {
    const b0 = (al_truthy(gro) ? net.acrUdpRecvGro(fd, 65535n, 100n) : net.udpRecvBatch(fd, 2048n, 24n, 100n));
    if ((al_truthy(gro) && (!(b0 === null)) && (tail(b0) === null) && (al_len(head(head(b0))) < 400n))) {
      return groDrain(fd, 7n, b0);
    } else {
      return b0;
    }
  }

  /** Kill a monitored socket reader and wait for its :DOWN notice, retrying up to tries times (2 s each). */
  /** @caps (!io !actors) */
  export function stopReaderGeneric<M>(rd: Pid<M>, tries: bigint): boolean {
    if ((tries <= 0n)) {
      return null;
    } else {
      sup.exitActor(rd, sym("kill"));
      const __xar_msg = recvTimeout(2000n); // recv-match
      if (__xar_msg === null) {
        return stopReaderGeneric(rd, al_wrap((tries - 1n)));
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
  /** @caps (!io !actors) */
  export function closeAfterReaderGeneric<M>(rd: Pid<M>, fd: bigint): boolean {
    if (al_truthy(stopReaderGeneric(rd, 10n))) {
      net.acrUdpClose(fd);
      return true;
    } else {
      return null;
    }
  }

  /** Force-kill every actor in ps. */
  /** @caps !actors */
  export function killAllGeneric<M>(ps: readonly Pid<M>[]): boolean {
    if ((ps === null)) {
      return true;
    } else {
      sup.exitActor(head(ps), sym("kill"));
      return killAllGeneric(tail(ps));
    }
  }

  /** Send msg once to every distinct pid in ps. */
  /** @caps !actors */
  export function closeAllGeneric<M>(ps: readonly Pid<M>[], seen: readonly Pid<M>[], msg: M): boolean {
    if ((ps === null)) {
      return true;
    } else if (al_truthy(member(head(ps), seen))) {
      return closeAllGeneric(tail(ps), seen, msg);
    } else {
      send(head(ps), msg);
      return closeAllGeneric(tail(ps), cons(head(ps), seen), msg);
    }
  }

  /** Compute safe 1-RTT frame room from local max-dgram (default 1200) and peer max_udp_payload_size. */
  export function appFrameRoom(maxDgram: bigint, peerMaxUdp: bigint): bigint {
    const lim = w.imin(maxDgram, peerMaxUdp);
    if ((lim <= 1200n)) {
      return 1140n;
    } else {
      return w.imax(1140n, al_wrap((lim - 48n)));
    }
  }

  /** Convert idle-ms to nanoseconds, clamped to [0, 57646075230] ms (~1.8 yr) so 61-bit ns math never wraps. */
  // local
  function idleTimeoutNs(idleMs: bigint): bigint {
    return al_wrap((w.imax(0n, w.imin(idleMs, 57646075230n)) * 1000000n));
  }

  /** Compute earliest connection timer deadline across calls, close, handshake, idle, PTO, and loss. */
  export function kuNextDeadline(state: bigint, client: boolean, calls: bigint, crd: bigint, linger: bigint, born: bigint, hsTmo: bigint, lastRx: bigint, idleMs: bigint, pto: bigint, l0: bigint, l1: bigint, l2: bigint): bigint {
    if ((state >= 2n)) {
      return w.dlMin(calls, linger);
    } else {
      return w.dlMin(
        w.dlMin(calls, crd),
        w.dlMin(
          ((al_truthy(client) || (!(state === 0n))) ? -1n : w.fxSatAdd(born, w.imax(0n, hsTmo))),
          w.dlMin(w.fxSatAdd(lastRx, idleTimeoutNs(idleMs)), w.dlMin(pto, w.dlMin(l0, w.dlMin(l1, l2))))
        )
      );
    }
  }

  /** Highest space with send keys, preferring 1-RTT for application closes. */
  export function closeSpaceIdx(k0: boolean, k1: boolean, k2: boolean, state: bigint): bigint {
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
  export function migFinishProbe(p1: qcc.Qpath, cipher: bigint, phase: bigint, dcid: string, pn: bigint, la: bigint, raw: string, key: string, iv: string, hp: string): [qcc.Qpath, boolean] {
    const ppkt = migBuildProbe(cipher, phase, dcid, pn, la, raw, key, iv, hp, qcc.pathAmpOk(p1, 1200n));
    const ok = qcc.pathAmpOk(p1, al_len(ppkt));
    return cons((al_truthy(ok) ? qcc.qpathWithProbe(qcc.pathAddTx(p1, al_len(ppkt)), ppkt) : p1), ok);
  }

  /** Protect a single packet in space i (0 Initial, 1 Handshake, 2 1-RTT) with optional path padding. */
  export function protectSpacePkt(i: bigint, cipher: bigint, phase: bigint, dcid: string, scid: string, pn: bigint, la: bigint, raw: string, key: string, iv: string, hp: string, padPath: boolean): string {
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
  /** @caps !io */
  export function bindAnyUdp(ip: string): [bigint, bigint] | null {
    return net.acrUdpBindOpt(((bytesFindByte(ip, 0n, 58n) >= 0n) ? "::" : "0.0.0.0"), 0n);
  }

  /** RFC 9001 Section 5.2 Initial secrets (client . server) for the client's original DCID. */
  export function initialSecretsRaw(odcid: string): [string, string] {
    const init = tls.hkdfExtract(w.hexc("38762cf7f55934b34d179ae6a4c80cadccbb7f0a"), odcid);
    return cons(
      tls.hkdfExpandLabel(init, "client in", "", 32n),
      tls.hkdfExpandLabel(init, "server in", "", 32n)
    );
  }

  /** True when a connection has hit its idle timeout or unestablished server handshake timeout. */
  export function connIdleExpired(now: bigint, lastRx: bigint, idleMs: bigint, client: boolean, state: bigint, born: bigint, hsTmo: bigint): boolean {
    return (
      al_bool((al_wrap((now - lastRx)) >= idleTimeoutNs(idleMs))) ||
      (
        al_bool((!al_truthy(client))) &&
        (al_bool((state === 0n)) && al_bool((al_wrap((now - born)) >= hsTmo)))
      )
    );
  }

  /** Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p). */
  // local
  /** @caps !actors */
  function __acr_rt_pid_alive<M>(p: Pid<M>): boolean {
    const _s = self();
    if (al_eq(p, _s)) {
      return true;
    } else {
      return pidp(p);
    }
  }

  /** Return t iff local actor p is still alive (zero leaked monitors). */
  /** @caps !actors */
  export function pidAliveP<M>(p: Pid<M>): boolean {
    return __acr_rt_pid_alive(p);
  }

}

