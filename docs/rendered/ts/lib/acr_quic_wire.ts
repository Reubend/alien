// [Alien pure view (ts) | 152 fns, 13 structs | 2 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_at(v: any, i: any): any { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

import * as tls from "./acr_tls";

import * as tc from "./acr_tls_crypto";

export namespace acr_quic_wire {
  // export: b1, be32, rd24, rd32, be-int, zeros, xor-bytes, ct-eq, imin, imax, fx-sat-add, fx-sat-sub, fx-sat-mul-pos, hex-loop, unhex, hexc, vlq-ceiling, vlq-encode, vlq, vlq-size-at, vlq-ok, vlq-at, vlq-decode, vlqs, pn-bytes, enc-ack, max-stream-count, zero-run, stream-count-at, dec-ack-ranges, dec-lenbytes, pn-nonce, hp-mask, pad-min, pad-short-1200, reserved-set, qsent, make-qsent, qsent-pn, qsent-time, qsent-size, qsent-frames, chunktree, cktip, senttree, sntip, qstream, make-qstream, qstream-id, qstream-tx-head, qstream-tx-pos, qstream-tx-q, qstream-tx-rq, qstream-tx-unsent, qstream-tx-off, qstream-tx-fin, qstream-tx-fin-sent, qstream-tx-max, qstream-tx-reset, qstream-rx-chunks, qstream-rx-off, qstream-rx-ready, qstream-rx-ready-len, qstream-rx-fin, qstream-rx-high, qstream-rx-max, qstream-rx-read, qstream-rx-reset, qstream-fin-delivered, qstream-with-tx-off, qstream-with-tx-fin, qstream-with-tx-fin-sent, qstream-with-tx-max, qstream-with-tx-reset, qstream-with-rx-chunks, qstream-with-rx-ready, qstream-with-rx-ready-len, qstream-with-rx-fin, qstream-with-rx-max, qstream-with-rx-read, qstream-with-rx-reset, qstream-with-fin-delivered, qcong, make-qcong, qcong-cwnd, qcong-ssthresh, qcong-bif, qcong-recovery, qcong-srtt, qcong-rttvar, qcong-latest, qcong-pto-count, qcong-probes, qcong-w-max, qcong-w-last-max, qcong-epoch-start, qcong-origin-point, qcong-k-ms, qcong-w-est, qcong-min-rtt, qcong-curr-rtt-min, qcong-rtt-samples, qcong-css-rounds, qcong-with-cwnd, qcong-with-ssthresh, qcong-with-bif, qcong-with-recovery, qcong-with-srtt, qcong-with-rttvar, qcong-with-latest, qcong-with-pto-count, qcong-with-probes, qcong-with-w-max, qcong-with-w-last-max, qcong-with-epoch-start, qcong-with-origin-point, qcong-with-k-ms, qcong-with-w-est, qcong-with-min-rtt, qcong-with-curr-rtt-min, qcong-with-rtt-samples, qcong-with-css-rounds, qflow, make-qflow, qflow-peer-max-data, qflow-tx-data, qflow-rx-max-data, qflow-rx-data, qflow-rx-read, qflow-peer-sd-bl, qflow-peer-sd-br, qflow-peer-sd-uni, qflow-peer-max-bidi, qflow-peer-max-uni, qflow-next-bidi, qflow-next-uni, qflow-peer-bidi-count, qflow-peer-uni-count, qflow-our-max-bidi, qflow-our-max-uni, qflow-peer-bidi-closed, qflow-peer-uni-closed, qflow-peer-acl, qflow-peer-no-mig, qflow-local-no-mig, qflow-peer-max-udp, qflow-with-peer-max-data, qflow-with-tx-data, qflow-with-rx-max-data, qflow-with-rx-data, qflow-with-rx-read, qflow-with-peer-max-bidi, qflow-with-peer-max-uni, qflow-with-next-bidi, qflow-with-next-uni, qflow-with-peer-bidi-count, qflow-with-peer-uni-count, qflow-with-our-max-bidi, qflow-with-our-max-uni, qflow-with-peer-bidi-closed, qflow-with-peer-uni-closed, qflow-with-peer-acl, qflow-with-peer-no-mig, qflow-with-peer-max-udp, qcnt, make-qcnt, qcnt-sent, qcnt-recv, qcnt-lost, qcnt-retx, qcnt-dropped, qcnt-app-elic, qcnt-with-sent, qcnt-with-recv, qcnt-with-lost, qcnt-with-retx, qcnt-with-dropped, qcnt-with-app-elic, qhs, make-qhs, qhs-priv, qhs-pub, qhs-random, qhs-transcript, qhs-hs-secret, qhs-c-hs, qhs-s-hs, qhs-peer-key, qhs-step, qhs-cipher, qhs-cipher-pref, qhs-with-priv, qhs-with-transcript, qhs-with-hs-secret, qhs-with-c-hs, qhs-with-s-hs, qhs-with-peer-key, qhs-with-step, qhs-with-cipher, new-stream, seed-bytes, random-seed, sent-bytes, take-ranges, ranges-add-loop, drop-ranges, ranges-has, rxins, rxins-chunks, rxins-off, rxins-data, rxins-ok, stream-chunk-cap, crypto-chunk-cap, ck-count, ck-bytes, reasm-insert, chunks-len, rev-onto, tp-int, tp-bytes, decode-tp, peer-tp-flow, hs-wrap, hs-secrets, ap-secrets, finished-mac, cv-content, alpn-bytes, sn-count, sn-tmax, sn-put, sn-get, sn-min, sn-drop-min, sn-del, sn-del-acked, sn-range-desc, sn-all, loss-delay, pto-period, rtt-update, cc-on-ack, cc-on-loss, acked-packets, lost-packets, loss-deadline-loop, dl-min, uni-sid, stream-sendable, stream-tx-done, drop-sid, max-path-resps, pn-sum, max-pkt, deadline-after, max-server-conns, dgram-dcid, call-tag, vlq-len, vlq-decode-min, pn-encode-len, pn-decode, pn-window-add, pn-window-dup, hdrraw, hdrraw-long, hdrraw-ptype, hdrraw-dcid, hdrraw-scid, hdrraw-token, hdrraw-pnoff, hdrraw-end, parse-hdr-raw, map-keys-for, list-drop-eq, map-del-keys, map-put-val, dec-ack-raw, dec-stream-raw, dec-close-raw, dec-new-cid-raw, stream-totals-map, window-end, encode-tp-raw, streamrxres, streamrxres-err, streamrxres-msg, streamrxres-st, streamrxres-fl, stream-rx-step, streamresetres, streamresetres-err, streamresetres-msg, streamresetres-st, streamresetres-fl, streamresetres-credit, stream-reset-step, flow-credit-streams, flow-open-stream, creditres, creditres-st, creditres-fl, creditres-smax, creditres-cmax, flow-consume-credit

  /** Encode the low 8 bits of v as one byte. */
  export function b1(v: bigint): string {
    return bytesByte((v & 255n));
  }

  /** Encode the low 16 bits of v big-endian. */
  // local
  function be16(v: bigint): string {
    return (b1((v >> 8n)) + b1(v));
  }

  /** Swap the 4 bytes of an unsigned 32-bit word between big-endian and little-endian order. */
  // local
  function swap32(v: bigint): bigint {
    return ((al_wrap(((v & 255n) << 24n)) | al_wrap(((v & 65280n) << 8n))) | (((v >> 8n) & 65280n) | ((v >> 24n) & 255n)));
  }

  /** Encode the low 24 bits of v big-endian (handshake message lengths). */
  // local
  function be24(v: bigint): string {
    return (b1((v >> 16n)) + b1((v >> 8n)) + b1(v));
  }

  /** Encode the low 32 bits of v big-endian via a single native bytes-u32 allocation. */
  export function be32(v: bigint): string {
    return bytesU32(swap32(v));
  }

  /** Encode a non-negative fixnum as 8 big-endian bytes (AEAD nonce packet number). */
  // local
  function be64(v: bigint): string {
    return (be32((v >> 32n)) + be32(v));
  }

  /** Read a big-endian 24-bit integer at offset i. */
  export function rd24(s: string, i: bigint): bigint {
    return (al_wrap((al_at(s, i) << 16n)) | (al_wrap((al_at(s, al_wrap((i + 1n))) << 8n)) | al_at(s, al_wrap((i + 2n)))));
  }

  /** Read a big-endian 32-bit integer at offset i. */
  export function rd32(s: string, i: bigint): bigint {
    return (al_wrap((rd24(s, i) << 8n)) | al_at(s, al_wrap((i + 3n))));
  }

  /** Fold a bounded big-endian byte span into an integer for packet numbers and varints. */
  export function beInt(s: string, i: bigint, end: bigint, acc: bigint): bigint {
    if ((i >= end)) {
      return acc;
    } else {
      return beInt(s, al_wrap((i + 1n)), end, (al_wrap((acc << 8n)) | al_at(s, i)));
    }
  }

  /** Accumulate n copies of byte b into chunk list acc. */
  // local
  function repLoop(n: bigint, b: string, acc: readonly string[]): string {
    if ((n <= 0n)) {
      return bytesConcat(acc);
    } else {
      return repLoop(al_wrap((n - 1n)), b, cons(b, acc));
    }
  }

  /** Build n zero bytes for padding, nonces and HKDF inputs. */
  export function zeros(n: bigint): string {
    if ((n <= 0n)) {
      return "";
    } else {
      return zerosPos(n);
    }
  }

  /** n > 0 zero bytes built from 8-byte chunks. */
  // local
  function zerosPos(n: bigint): string {
    return repLoop((n >> 3n), bytesU64(0n), [al_sub(bytesU64(0n), 0n, (n & 7n))]);
  }

  /** Append XOR of a[i..n) and b[i..n) into sb. */
  // local
  /** @unique sb: !strbuf */
  function xorSbLoop(a: string, b: string, i: bigint, n: bigint, sb: Strbuf): string {
    if ((i >= n)) {
      return strbufToStr(sb);
    } else {
      return xorSbLoop(a, b, al_wrap((i + 1n)), n, strbufPushByteBang(sb, (al_at(a, i) ^ al_at(b, i))));
    }
  }

  /** XOR equal-length byte strings with zero-loop fast paths for 1..4 byte packet number masks. */
  export function xorBytes(a: string, b: string): string {
    const n = al_len(a);
    if ((n === 1n)) {
      return bytesByte((al_at(a, 0n) ^ al_at(b, 0n)));
    } else if ((n === 2n)) {
      return (bytesByte((al_at(a, 0n) ^ al_at(b, 0n))) + bytesByte((al_at(a, 1n) ^ al_at(b, 1n))));
    } else if ((n === 4n)) {
      return bytesU32((bytesU32At(a, 0n) ^ bytesU32At(b, 0n)));
    } else {
      return xorSbLoop(a, b, 0n, n, strbufNew(n));
    }
  }

  /** Accumulate byte differences so the comparison time depends only on the length. */
  // local
  function ctEqLoop(a: string, b: string, i: bigint, d: bigint): boolean {
    if ((i >= al_len(a))) {
      return al_bool((d === 0n));
    } else {
      return ctEqLoop(a, b, al_wrap((i + 1n)), (d | (al_at(a, i) ^ al_at(b, i))));
    }
  }

  /** Constant-time equality for Finished verification. */
  export function ctEq(a: string, b: string): boolean {
    return ((al_len(a) === al_len(b)) ? ctEqLoop(a, b, 0n, 0n) : null);
  }

  /** Smaller of two fixnums. */
  export function imin(a: bigint, b: bigint): bigint {
    if ((a < b)) {
      return a;
    } else {
      return b;
    }
  }

  /** Larger of two fixnums. */
  export function imax(a: bigint, b: bigint): bigint {
    if ((a > b)) {
      return a;
    } else {
      return b;
    }
  }

  /** Saturating 61-bit signed fixnum addition (clamps at +/-2^60 boundaries instead of wrapping). */
  export function fxSatAdd(a: bigint, b: bigint): bigint {
    if (((b > 0n) && (a > al_wrap((1152921504606846975n - b))))) {
      return 1152921504606846975n;
    } else if (((b < 0n) && (a < al_wrap((-1152921504606846976n - b))))) {
      return -1152921504606846976n;
    } else {
      return al_wrap((a + b));
    }
  }

  /** Saturating 61-bit signed fixnum subtraction (clamps at +/-2^60 boundaries instead of wrapping). */
  export function fxSatSub(a: bigint, b: bigint): bigint {
    if (((b < 0n) && (a > al_wrap((1152921504606846975n + b))))) {
      return 1152921504606846975n;
    } else if (((b > 0n) && (a < al_wrap((-1152921504606846976n + b))))) {
      return -1152921504606846976n;
    } else {
      return al_wrap((a - b));
    }
  }

  /** Saturating 61-bit multiplication for non-negative fixnums (returns 0 when either operand <= 0). */
  export function fxSatMulPos(a: bigint, b: bigint): bigint {
    if (((a <= 0n) || (b <= 0n))) {
      return 0n;
    } else if ((a > al_wrap(al_div(1152921504606846975n, b)))) {
      return 1152921504606846975n;
    } else {
      return al_wrap((a * b));
    }
  }

  /** Lowercase hex digit for a nibble. */
  // local
  function hexNib(v: bigint): string {
    return bytesByte(((v < 10n) ? al_wrap((48n + v)) : al_wrap((87n + v))));
  }

  /** Hex-encode s from the end so the chunk list comes out in order. */
  export function hexLoop(s: string, i: bigint, acc: readonly string[]): string {
    if ((i < 0n)) {
      return bytesConcat(acc);
    } else {
      return hexLoop(s, al_wrap((i - 1n)), cons(hexNib((al_at(s, i) >> 4n)), cons(hexNib((al_at(s, i) & 15n)), acc)));
    }
  }

  /** Decode one hex digit to 0..15, or -1 when invalid. */
  // local
  function unhexVal(c: bigint): bigint {
    if (((c >= 48n) && (c <= 57n))) {
      return al_wrap((c - 48n));
    } else if (((c >= 97n) && (c <= 102n))) {
      return al_wrap((c - 87n));
    } else if (((c >= 65n) && (c <= 70n))) {
      return al_wrap((c - 55n));
    } else {
      return -1n;
    }
  }

  /** Decode hex pairs from offset i, failing on any invalid digit. */
  // local
  function unhexLoop(s: string, i: bigint, acc: readonly string[]): string | null {
    if ((i >= al_len(s))) {
      return bytesConcat(reverse(acc));
    } else {
      const h = unhexVal(al_at(s, i));
      const l = unhexVal(al_at(s, al_wrap((i + 1n))));
      if (((h < 0n) || (l < 0n))) {
        return null;
      } else {
        return unhexLoop(s, al_wrap((i + 2n)), cons(b1((al_wrap((h << 4n)) | l)), acc));
      }
    }
  }

  /** Decode a hex string to bytes, or nil for odd length or invalid digits. */
  export function unhex(s: string): string | null {
    if (((al_len(s) & 1n) === 1n)) {
      return null;
    } else {
      return unhexLoop(s, 0n, null);
    }
  }

  /** Decode a trusted constant hex string, failing loudly on a typo. */
  export function hexc(s: string): string {
    const r = unhex(s);
    if ((r === null)) {
      throw new Error("acr_quic: bad hex constant");
    } else {
      return r;
    }
  }

  /** Largest varint this implementation represents (fixnum ceiling 2^60-1, below the RFC's 2^62-1). */
  export function vlqCeiling(): bigint {
    return 1152921504606846975n;
  }

  /** Minimal varint encoding of v, or nil when v is negative or above the fixnum ceiling. */
  export function vlqEncode(v: bigint): string | null {
    if (((v < 0n) || (v > vlqCeiling()))) {
      return null;
    } else if ((v < 64n)) {
      return b1(v);
    } else if ((v < 16384n)) {
      return be16((v | 16384n));
    } else if ((v < 1073741824n)) {
      return be32((v | 2147483648n));
    } else {
      return (be32(((v >> 32n) | 3221225472n)) + be32(v));
    }
  }

  /** Encode a varint the implementation produced itself; an out-of-range value is a bug. */
  export function vlq(v: bigint): string {
    const e = vlqEncode(v);
    if ((e === null)) {
      throw new Error("acr_quic: varint out of range");
    } else {
      return e;
    }
  }

  /** Encoded size announced by the two high bits of the first byte. */
  export function vlqSizeAt(s: string, off: bigint): bigint {
    return al_wrap((1n << ((al_at(s, off) >> 6n) & 63n)));
  }

  /** True when a complete varint fits before end and its value stays within the fixnum ceiling. */
  export function vlqOk(s: string, off: bigint, end: bigint): boolean {
    return (
      al_bool((off >= 0n)) &&
      (
        al_bool((off < end)) &&
        (
          al_bool((al_wrap((off + vlqSizeAt(s, off))) <= end)) &&
          (al_bool((al_at(s, off) < 192n)) || al_bool(((al_at(s, off) & 63n) < 16n)))
        )
      )
    );
  }

  /** Value of the varint at off (caller has checked vlq-ok). */
  export function vlqAt(s: string, off: bigint): bigint {
    return beInt(s, al_wrap((off + 1n)), al_wrap((off + vlqSizeAt(s, off))), (al_at(s, off) & 63n));
  }

  /** Decode a varint at off as (value . next-offset), or nil when truncated or overflowing. */
  export function vlqDecode(s: string, off: bigint): [bigint, bigint] | null {
    if (al_truthy(vlqOk(s, off, al_len(s)))) {
      return cons(vlqAt(s, off), al_wrap((off + vlqSizeAt(s, off))));
    } else {
      return null;
    }
  }

  /** Read n consecutive varints before end as (values . next-offset), or nil when malformed. */
  export function vlqs(s: string, off: bigint, end: bigint, n: bigint, acc: readonly bigint[]): [readonly bigint[], bigint] | null {
    if ((n <= 0n)) {
      return cons(reverse(acc), off);
    } else if (al_truthy(vlqOk(s, off, end))) {
      return vlqs(s, al_wrap((off + vlqSizeAt(s, off))), end, al_wrap((n - 1n)), cons(vlqAt(s, off), acc));
    } else {
      return null;
    }
  }

  /** Low n bytes of pn, big-endian (fast paths for common 1- and 2-byte packet numbers). */
  export function pnBytes(pn: bigint, n: bigint): string {
    if ((n === 1n)) {
      return bytesByte((pn & 255n));
    } else if ((n === 2n)) {
      return (bytesByte(((pn >> 8n) & 255n)) + bytesByte((pn & 255n)));
    } else if ((n === 4n)) {
      return be32(pn);
    } else {
      return al_sub(be32(pn), al_wrap((4n - n)), 4n);
    }
  }

  /** Encode the additional ACK ranges as gap/length varint pairs after the first range. */
  // local
  function encAckRanges(prevLo: bigint, rs: readonly [bigint, bigint][], acc: readonly string[]): string {
    if ((rs === null)) {
      return bytesConcat(reverse(acc));
    } else {
      const hi = head(rs)[0];
      const lo = head(rs)[1];
      return encAckRanges(lo, tail(rs), cons((vlq(al_wrap((al_wrap((prevLo - hi)) - 2n))) + vlq(al_wrap((hi - lo)))), acc));
    }
  }

  /** Encode an ACK frame (type 0x02) from descending ranges. */
  export function encAck(delay: bigint, rs: readonly [bigint, bigint][]): string {
    const hi = head(rs)[0];
    const lo = head(rs)[1];
    return (b1(2n) + vlq(hi) + vlq(delay) + vlq(al_wrap((al_len(rs) - 1n))) + vlq(al_wrap((hi - lo))) + encAckRanges(lo, tail(rs), null));
  }

  /**
   * Largest stream count we open or grant (index n has ID 4n+3, so more would pass the fixnum ceiling 2^60-1);
   * received counts up to the RFC 9000 maximum 2^60 are legal and are clamped to it.
   */
  export function maxStreamCount(): bigint {
    return 288230376151711744n;
  }

  /** Count a run of zero bytes (consecutive PADDING frames). */
  export function zeroRun(s: string, i: bigint, end: bigint): bigint {
    if (((i < end) && (al_at(s, i) === 0n))) {
      return zeroRun(s, al_wrap((i + 1n)), end);
    } else {
      return i;
    }
  }

  /**
   * Stream count at off as (count . next-offset), nil when truncated or above the RFC 9000 maximum 2^60 (Sections
   * 4.6, 18.2, 19.11, 19.14); 2^60's only encoding (d0 00 .. 00) exceeds the fixnum ceiling and reads as 2^60-1.
   */
  export function streamCountAt(s: string, off: bigint, end: bigint): [bigint, bigint] | null {
    if (al_truthy(vlqOk(s, off, end))) {
      return cons(vlqAt(s, off), al_wrap((off + vlqSizeAt(s, off))));
    } else if (((off >= 0n) &&
      (al_wrap((off + 8n)) <= end) &&
      (al_at(s, off) === 208n) &&
      (zeroRun(s, al_wrap((off + 1n)), al_wrap((off + 8n))) === al_wrap((off + 8n))))) {
      return cons(vlqCeiling(), al_wrap((off + 8n)));
    } else {
      return null;
    }
  }

  /** Decode additional ACK ranges, rejecting any that would go below packet number zero. */
  export function decAckRanges(s: string, p: bigint, end: bigint, n: bigint, prevLo: bigint, acc: readonly [bigint, bigint][]): [readonly [bigint, bigint][], bigint] | null {
    if ((n <= 0n)) {
      return cons(reverse(acc), p);
    } else {
      const r = vlqs(s, p, end, 2n, null);
      if ((r === null)) {
        return null;
      } else {
        const gap = nth(0n, head(r));
        const rl = nth(1n, head(r));
        if (((gap < 0n) || (prevLo < 2n) || (gap > al_wrap((prevLo - 2n))))) {
          return null;
        } else {
          const hi = al_wrap((al_wrap((prevLo - gap)) - 2n));
          if (((rl < 0n) || (rl > hi))) {
            return null;
          } else {
            return decAckRanges(s, tail(r), end, al_wrap((n - 1n)), al_wrap((hi - rl)), cons(cons(hi, al_wrap((hi - rl))), acc));
          }
        }
      }
    }
  }

  /** Decode a varint length followed by that many bytes as (bytes . next), or nil. */
  export function decLenbytes(s: string, p: bigint, end: bigint): [string, bigint] | null {
    if ((!(al_truthy(vlqOk(s, p, end))))) {
      return null;
    } else {
      const n = vlqAt(s, p);
      const q = al_wrap((p + vlqSizeAt(s, p)));
      if (((n < 0n) || (n > al_wrap((end - q))))) {
        return null;
      } else {
        return cons(al_sub(s, q, al_wrap((q + n))), al_wrap((q + n)));
      }
    }
  }

  /** Per-packet AEAD nonce: the 12-byte IV XORed with the left-padded 64-bit big-endian packet number. */
  export function pnNonce(iv: string, pn: bigint): string {
    const w1 = (bytesU32At(iv, 4n) ^ swap32((pn >> 32n)));
    const w2 = (bytesU32At(iv, 8n) ^ swap32(pn));
    return (al_sub(iv, 0n, 4n) + bytesU32(w1) + bytesU32(w2));
  }

  /** ChaCha20 header protection mask (RFC 9001 Section 5.4.4): counter and nonce come from the sample. */
  export function hpMask(hp: string, sample: string): string {
    return al_sub((tls.chacha20Block(hp, bytesU32At(sample, 0n), al_sub(sample, 4n, 16n))), 0n, 5n);
  }

  /** Append zero bytes (PADDING frames) until payload has at least n bytes. */
  export function padMin(payload: string, n: bigint): string {
    if ((al_len(payload) >= n)) {
      return payload;
    } else {
      return (payload + zeros(al_wrap((n - al_len(payload)))));
    }
  }

  /** Pad a 1-RTT short-header payload so the protected datagram reaches at least 1200 bytes (RFC 9000 Section 8.2.1). */
  export function padShort1200(payload: string, dcidLen: bigint, pn: bigint, largestAcked: bigint): string {
    return padMin(payload, imax(0n, al_wrap((al_wrap((1183n - dcidLen)) - pnEncodeLen(pn, largestAcked)))));
  }

  /** True when the reserved bits of an unmasked first byte are set (long 0x0c, short 0x18). */
  export function reservedSet(long: boolean, b0: bigint): boolean {
    return al_bool((!((b0 & (al_truthy(long) ? 12n : 24n)) === 0n)));
  }

  /** One sent ack-eliciting packet awaiting acknowledgement. */
  export interface QSent<F> {
    readonly pn: bigint;
    readonly time: bigint;
    readonly size: bigint;
    readonly frames: readonly F[];
  }

  /**
   * Out-of-order reassembly chunks of one CRYPTO or STREAM receive side, ordered by start offset: an AVL
   * tree whose nodes cache their height and chunk count (CkTip is the empty tree).
   */
  export type ChunkTree = { tag: "CkTip" } | { tag: "CkNode"; l: ChunkTree; k: bigint; v: string; r: ChunkTree; h: bigint; n: bigint };
  export function CkTip(): ChunkTree { return { tag: "CkTip" }; }
  export function CkNode(l: ChunkTree, k: bigint, v: string, r: ChunkTree, h: bigint, n: bigint): ChunkTree { return { tag: "CkNode", l, k, v, r, h, n }; }

  /**
   * In-flight packets of one packet number space, ordered by packet number: an AVL tree whose nodes cache
   * their height, packet count and latest send time (SnTip is the empty tree).
   */
  export type SentTree<F> = { tag: "SnTip" } | { tag: "SnNode"; l: SentTree<F>; p: QSent<F>; r: SentTree<F>; h: bigint; n: bigint; tmax: bigint };
  export function SnTip<F>(): SentTree<F> { return { tag: "SnTip" }; }
  export function SnNode<F>(l: SentTree<F>, p: QSent<F>, r: SentTree<F>, h: bigint, n: bigint, tmax: bigint): SentTree<F> { return { tag: "SnNode", l, p, r, h, n, tmax }; }

  /**
   * One stream: chunked send queue (head chunk and read position, forward and reversed tail chunks, unsent bytes), send
   * offset/FIN/limit/reset, and receive reassembly, ready queue (reversed), final size, high offset, limit, read, reset.
   */
  export interface QStream {
    readonly id: bigint;
    readonly txHead: string;
    readonly txPos: bigint;
    readonly txQ: readonly string[];
    readonly txRq: readonly string[];
    readonly txUnsent: bigint;
    readonly txOff: bigint;
    readonly txFin: boolean;
    readonly txFinSent: boolean;
    readonly txMax: bigint;
    readonly txReset: boolean;
    readonly rxChunks: ChunkTree;
    readonly rxOff: bigint;
    readonly rxReady: readonly string[];
    readonly rxReadyLen: bigint;
    readonly rxFin: bigint;
    readonly rxHigh: bigint;
    readonly rxMax: bigint;
    readonly rxRead: bigint;
    readonly rxReset: bigint;
    readonly finDelivered: boolean;
  }

  /** RFC 9002 / RFC 9438 CUBIC congestion, HyStart++ and RTT state (nanoseconds). */
  export interface QCong {
    readonly cwnd: bigint;
    readonly ssthresh: bigint;
    readonly bif: bigint;
    readonly recovery: bigint;
    readonly srtt: bigint;
    readonly rttvar: bigint;
    readonly latest: bigint;
    readonly ptoCount: bigint;
    readonly probes: bigint;
    readonly wMax: bigint;
    readonly wLastMax: bigint;
    readonly epochStart: bigint;
    readonly originPoint: bigint;
    readonly kMs: bigint;
    readonly wEst: bigint;
    readonly minRtt: bigint;
    readonly currRttMin: bigint;
    readonly rttSamples: bigint;
    readonly cssRounds: bigint;
  }

  /** Connection flow control, stream accounting and migration transport parameter flags. */
  export interface QFlow {
    readonly peerMaxData: bigint;
    readonly txData: bigint;
    readonly rxMaxData: bigint;
    readonly rxData: bigint;
    readonly rxRead: bigint;
    readonly peerSdBl: bigint;
    readonly peerSdBr: bigint;
    readonly peerSdUni: bigint;
    readonly peerMaxBidi: bigint;
    readonly peerMaxUni: bigint;
    readonly nextBidi: bigint;
    readonly nextUni: bigint;
    readonly peerBidiCount: bigint;
    readonly peerUniCount: bigint;
    readonly ourMaxBidi: bigint;
    readonly ourMaxUni: bigint;
    readonly peerBidiClosed: bigint;
    readonly peerUniClosed: bigint;
    readonly peerAcl: bigint;
    readonly peerNoMig: boolean;
    readonly localNoMig: boolean;
    readonly peerMaxUdp: bigint;
  }

  /** Packet counters. */
  export interface QCnt {
    readonly sent: bigint;
    readonly recv: bigint;
    readonly lost: bigint;
    readonly retx: bigint;
    readonly dropped: bigint;
    readonly appElic: bigint;
  }

  /** Handshake secrets, progress (client steps 0..5, server steps 10..12) and negotiated TLS 1.3 cipher. */
  export interface QHs {
    readonly priv: string;
    readonly pub: string;
    readonly random: string;
    readonly transcript: string;
    readonly hsSecret: string;
    readonly cHs: string;
    readonly sHs: string;
    readonly peerKey: string;
    readonly step: bigint;
    readonly cipher: bigint;
    readonly cipherPref: bigint;
  }

  /** Fresh stream with the given send and receive limits. */
  export function newStream(sid: bigint, txMax: bigint, rxMax: bigint): QStream {
    return makeQstream(
      sid,
      "",
      0n,
      null,
      null,
      0n,
      0n,
      null,
      null,
      txMax,
      null,
      CkTip(),
      0n,
      null,
      0n,
      -1n,
      0n,
      rxMax,
      0n,
      -1n,
      null
    );
  }

  /** Derive 32 independent bytes for purpose label from a connection seed. */
  export function seedBytes(seed: string, label: string): string {
    return hmacSha256(seed, label);
  }

  /**
   * Fresh 32-byte connection seed straight from the OS CSPRNG (runtime PAL getrandom / arc4random_buf /
   * BCryptGenRandom); sys-random-bytes raises instead of returning short or predictable output.
   */
  /** @caps !fs-ro */
  export function randomSeed(): string {
    const r = sysRandomBytes(32n);
    if ((al_len(r) === 32n)) {
      return r;
    } else {
      throw new Error("acr_quic: OS CSPRNG returned short output");
    }
  }

  /** Sum the in-flight bytes of sent packets. */
  export function sentBytes<F>(ps: readonly QSent<F>[], acc: bigint): bigint {
    if ((ps === null)) {
      return acc;
    } else {
      return sentBytes(tail(ps), al_wrap((acc + qsentSize(head(ps)))));
    }
  }

  /** Keep at most n leading ranges. */
  export function takeRanges(rs: readonly [bigint, bigint][], n: bigint, acc: readonly [bigint, bigint][]): readonly [bigint, bigint][] {
    if (((rs === null) || (n <= 0n))) {
      return reverse(acc);
    } else {
      return takeRanges(tail(rs), al_wrap((n - 1n)), cons(head(rs), acc));
    }
  }

  /** Insert pn into descending disjoint ranges, merging neighbours (overflow-safe at hi = 2^60 - 1). */
  export function rangesAddLoop(rs: readonly [bigint, bigint][], pn: bigint, prefix: readonly [bigint, bigint][]): readonly [bigint, bigint][] {
    if ((rs === null)) {
      return append(reverse(prefix), [cons(pn, pn)]);
    } else {
      const hi = head(rs)[0];
      const lo = head(rs)[1];
      if (((pn > hi) && (al_wrap((pn - hi)) > 1n))) {
        return append(reverse(prefix), cons(cons(pn, pn), rs));
      } else if (((pn > hi) && (al_wrap((pn - hi)) === 1n))) {
        return append(reverse(prefix), cons(cons(pn, lo), tail(rs)));
      } else if ((pn >= lo)) {
        return append(reverse(prefix), rs);
      } else if ((al_wrap((lo - pn)) === 1n)) {
        const rest = tail(rs);
        if (((!(rest === null)) && (pn > head(head(rest))) && (al_wrap((pn - head(head(rest)))) === 1n))) {
          return append(reverse(prefix), cons(cons(hi, tail(head(rest))), tail(rest)));
        } else {
          return append(reverse(prefix), cons(cons(hi, pn), rest));
        }
      } else {
        return rangesAddLoop(tail(rs), pn, cons(head(rs), prefix));
      }
    }
  }

  /** Ranges after the first n (the ones take-ranges drops). */
  export function dropRanges(rs: readonly [bigint, bigint][], n: bigint): readonly [bigint, bigint][] {
    if (((rs === null) || (n <= 0n))) {
      return rs;
    } else {
      return dropRanges(tail(rs), al_wrap((n - 1n)));
    }
  }

  /** True when pn was already received (duplicate suppression). */
  export function rangesHas(rs: readonly [bigint, bigint][], pn: bigint): boolean {
    if ((rs === null)) {
      return null;
    } else if (((pn <= head(rs)[0]) && (pn >= head(rs)[1]))) {
      return true;
    } else {
      return rangesHas(tail(rs), pn);
    }
  }

  /** True when pn lies in one of the acknowledged ranges. */
  // local
  function inRanges(rs: readonly [bigint, bigint][], pn: bigint): boolean {
    return rangesHas(rs, pn);
  }

  /**
   * Reassembly outcome: remaining out-of-order chunks (disjoint, all above off), new contiguous offset,
   * newly contiguous data, and ok nil when the insert would exceed the chunk-count cap.
   */
  export interface RxIns {
    readonly chunks: ChunkTree;
    readonly off: bigint;
    readonly data: readonly string[];
    readonly ok: boolean;
  }

  /**
   * Most out-of-order chunks buffered per stream (legitimate 1000-byte framing of a 256 KiB window
   * needs about 262).
   */
  export function streamChunkCap(): bigint {
    return 1024n;
  }

  /**
   * Most out-of-order CRYPTO chunks buffered per packet number space (a 64 KiB window of 900-byte
   * frames needs about 73).
   */
  export function cryptoChunkCap(): bigint {
    return 256n;
  }

  /** Height of a chunk tree (0 when empty). */
  // local
  function ckHeight(ck: ChunkTree): bigint {
    const __xar_m = ck;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CkNode")) {
      const h = __xar_m.h;
      return h;
    }
    return 0n;
  }

  /** Number of chunks in a chunk tree, cached in every node so the chunk-cap check is O(1). */
  export function ckCount(ck: ChunkTree): bigint {
    const __xar_m = ck;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CkNode")) {
      const n = __xar_m.n;
      return n;
    }
    return 0n;
  }

  /** Node over two subtrees with its cached height and chunk count. */
  // local
  function ckNode(l: ChunkTree, k: bigint, v: string, r: ChunkTree): ChunkTree {
    return CkNode(
      l,
      k,
      v,
      r,
      al_wrap((1n + imax(ckHeight(l), ckHeight(r)))),
      al_wrap((1n + al_wrap((ckCount(l) + ckCount(r)))))
    );
  }

  /** Node over subtrees whose heights differ by at most 2, rotated back into AVL balance. */
  // local
  function ckBalance(l: ChunkTree, k: bigint, v: string, r: ChunkTree): ChunkTree {
    const hl = ckHeight(l);
    const hr = ckHeight(r);
    if ((hl > al_wrap((hr + 1n)))) {
      const __xar_m = l;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CkNode")) {
        const ll = __xar_m.l;
        const lk = __xar_m.k;
        const lv = __xar_m.v;
        const lr = __xar_m.r;
        if ((ckHeight(ll) >= ckHeight(lr))) {
          return ckNode(ll, lk, lv, ckNode(lr, k, v, r));
        } else {
          const __xar_m_2 = lr;
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "CkNode")) {
            const ml = __xar_m_2.l;
            const mk = __xar_m_2.k;
            const mv = __xar_m_2.v;
            const mr = __xar_m_2.r;
            return ckNode(ckNode(ll, lk, lv, ml), mk, mv, ckNode(mr, k, v, r));
          }
          return ckNode(l, k, v, r);
        }
      }
      return ckNode(l, k, v, r);
    } else if ((hr > al_wrap((hl + 1n)))) {
      const __xar_m = r;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CkNode")) {
        const rl = __xar_m.l;
        const rk = __xar_m.k;
        const rv = __xar_m.v;
        const rr = __xar_m.r;
        if ((ckHeight(rr) >= ckHeight(rl))) {
          return ckNode(ckNode(l, k, v, rl), rk, rv, rr);
        } else {
          const __xar_m_2 = rl;
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "CkNode")) {
            const ml = __xar_m_2.l;
            const mk = __xar_m_2.k;
            const mv = __xar_m_2.v;
            const mr = __xar_m_2.r;
            return ckNode(ckNode(l, k, v, ml), mk, mv, ckNode(mr, rk, rv, rr));
          }
          return ckNode(l, k, v, r);
        }
      }
      return ckNode(l, k, v, r);
    } else {
      return ckNode(l, k, v, r);
    }
  }

  /** Insert the chunk v starting at k (replacing a chunk with an equal start). */
  // local
  function ckPut(ck: ChunkTree, k: bigint, v: string): ChunkTree {
    const __xar_m = ck;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CkNode")) {
      const l = __xar_m.l;
      const k0 = __xar_m.k;
      const v0 = __xar_m.v;
      const r = __xar_m.r;
      if ((k < k0)) {
        return ckBalance(ckPut(l, k, v), k0, v0, r);
      } else if ((k > k0)) {
        return ckBalance(l, k0, v0, ckPut(r, k, v));
      } else {
        return ckNode(l, k, v, r);
      }
    }
    return ckNode(CkTip(), k, v, CkTip());
  }

  /** Lowest chunk as (start . data), or nil when the tree is empty. */
  // local
  function ckMin(ck: ChunkTree): [bigint, string] | null {
    const __xar_m = ck;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CkNode")) {
      const l = __xar_m.l;
      const k = __xar_m.k;
      const v = __xar_m.v;
      if ((ckCount(l) === 0n)) {
        return cons(k, v);
      } else {
        return ckMin(l);
      }
    }
    return null;
  }

  /** Tree without its lowest chunk. */
  // local
  function ckDropMin(ck: ChunkTree): ChunkTree {
    const __xar_m = ck;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CkNode")) {
      const l = __xar_m.l;
      const k = __xar_m.k;
      const v = __xar_m.v;
      const r = __xar_m.r;
      if ((ckCount(l) === 0n)) {
        return r;
      } else {
        return ckBalance(ckDropMin(l), k, v, r);
      }
    }
    return ck;
  }

  /** Chunk with the greatest start at or below x as (start . data), else best. */
  // local
  function ckFloor(ck: ChunkTree, x: bigint, best: [bigint, string] | null): [bigint, string] | null {
    const __xar_m = ck;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CkNode")) {
      const l = __xar_m.l;
      const k = __xar_m.k;
      const v = __xar_m.v;
      const r = __xar_m.r;
      if ((k === x)) {
        return cons(k, v);
      } else if ((k < x)) {
        return ckFloor(r, x, cons(k, v));
      } else {
        return ckFloor(l, x, best);
      }
    }
    return best;
  }

  /** Chunks starting in [lo, hi) as (start . data) in ascending start order, prepended to acc. */
  // local
  function ckRange(ck: ChunkTree, lo: bigint, hi: bigint, acc: readonly [bigint, string][]): readonly [bigint, string][] {
    const __xar_m = ck;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CkNode")) {
      const l = __xar_m.l;
      const k = __xar_m.k;
      const v = __xar_m.v;
      const r = __xar_m.r;
      const acc1 = ((al_wrap((k + 1n)) < hi) ? ckRange(r, lo, hi, acc) : acc);
      const acc2 = (((k >= lo) && (k < hi)) ? cons(cons(k, v), acc1) : acc1);
      if ((k > lo)) {
        return ckRange(l, lo, hi, acc2);
      } else {
        return acc2;
      }
    }
    return acc;
  }

  /** Total bytes buffered in a chunk tree. */
  export function ckBytes(ck: ChunkTree): bigint {
    const __xar_m = ck;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CkNode")) {
      const l = __xar_m.l;
      const v = __xar_m.v;
      const r = __xar_m.r;
      return al_wrap((al_len(v) + al_wrap((ckBytes(l) + ckBytes(r)))));
    }
    return 0n;
  }

  /**
   * Maximal sub-ranges of d (placed at off, ending at end) that the ascending buffered chunks cs leave
   * uncovered from a onward, prepended to acc.
   */
  // local
  function gapPieces(d: string, off: bigint, end: bigint, a: bigint, cs: readonly [bigint, string][], acc: readonly [bigint, string][]): readonly [bigint, string][] {
    if ((cs === null)) {
      if ((a < end)) {
        return cons(cons(a, al_sub(d, al_wrap((a - off)), al_wrap((end - off)))), acc);
      } else {
        return acc;
      }
    } else {
      const k = head(cs)[0];
      const acc1 = ((a < k) ? cons(cons(a, al_sub(d, al_wrap((a - off)), al_wrap((k - off)))), acc) : acc);
      return gapPieces(d, off, end, imax(a, al_wrap((k + al_len(head(cs)[1])))), tail(cs), acc1);
    }
  }

  /**
   * Pieces of d at off that no buffered chunk covers yet. Only the chunk starting at or below off and the
   * chunks starting inside the frame can overlap it, so this costs O(log n) plus the overlapped chunks.
   */
  // local
  function uncoveredPieces(ck: ChunkTree, off: bigint, d: string): readonly [bigint, string][] {
    const end = al_wrap((off + al_len(d)));
    const p = ckFloor(ck, off, null);
    const a = ((p === null) ? off : imax(off, al_wrap((head(p) + al_len(tail(p))))));
    return gapPieces(d, off, end, a, ckRange(ck, al_wrap((off + 1n)), end, null), null);
  }

  /** Store disjoint pieces in the chunk tree. */
  // local
  function putPieces(ck: ChunkTree, ps: readonly [bigint, string][]): ChunkTree {
    if ((ps === null)) {
      return ck;
    } else {
      return putPieces(ckPut(ck, head(ps)[0], head(ps)[1]), tail(ps));
    }
  }

  /**
   * Drop buffered chunks that start below end (newly covered by contiguous data), lowest first, returning
   * (chunks . tail) where tail is the part of the one chunk that may straddle end.
   */
  // local
  function absorb(ck: ChunkTree, end: bigint, tail_2: string): [ChunkTree, string] {
    const m = ckMin(ck);
    if ((m === null)) {
      return cons(ck, tail_2);
    } else {
      const k = head(m);
      const x = tail(m);
      if ((k >= end)) {
        return cons(ck, tail_2);
      } else {
        return absorb(ckDropMin(ck), end, ((al_wrap((k + al_len(x))) > end) ? al_sub(x, al_wrap((end - k)), al_len(x)) : tail_2));
      }
    }
  }

  /** Pull buffered chunks that start exactly at the contiguous offset rxo (chunks are disjoint and above rxo). */
  // local
  function reasmDrain(ck: ChunkTree, rxo: bigint, acc: readonly string[]): RxIns {
    const m = ckMin(ck);
    if ((m === null)) {
      return makeRxins(ck, rxo, reverse(acc), true);
    } else if ((!(head(m) === rxo))) {
      return makeRxins(ck, rxo, reverse(acc), true);
    } else {
      return reasmDrain(ckDropMin(ck), al_wrap((rxo + al_len(tail(m)))), cons(tail(m), acc));
    }
  }

  /**
   * Insert data at off into a reassembly buffer whose contiguous prefix ends at rxo. Overlaps are
   * trimmed on insert so buffered bytes never exceed the receive window, and at most cap chunks are
   * held (ok nil when an insert would exceed it or off + len(d) would wrap past 2^60-1); empty data
   * is a no-op so it never replaces a buffered chunk or spends the chunk cap. The ordered chunk tree
   * keeps every frame, duplicates included, at O(log n) plus the chunks it overlaps, never a pass
   * over every buffered chunk.
   */
  export function reasmInsert(chunks: ChunkTree, rxo: bigint, off: bigint, d: string, cap: bigint): RxIns {
    const dlen = al_len(d);
    if (((off < 0n) || (off > al_wrap((vlqCeiling() - dlen))))) {
      return makeRxins(chunks, rxo, null, null);
    } else {
      const end = al_wrap((off + dlen));
      if (((dlen === 0n) || (end <= rxo))) {
        return makeRxins(chunks, rxo, null, true);
      } else if ((off <= rxo)) {
        const head_2 = al_sub(d, al_wrap((rxo - off)), dlen);
        const ab = absorb(chunks, end, "");
        const first = ((al_len(ab[1]) === 0n) ? [head_2] : [ab[1], head_2]);
        return reasmDrain(ab[0], al_wrap((end + al_len(ab[1]))), first);
      } else {
        const ps = uncoveredPieces(chunks, off, d);
        if ((ps === null)) {
          return makeRxins(chunks, rxo, null, true);
        } else if ((al_wrap((ckCount(chunks) + al_len(ps))) > cap)) {
          return makeRxins(chunks, rxo, null, null);
        } else {
          return makeRxins(putPieces(chunks, ps), rxo, null, true);
        }
      }
    }
  }

  /** Total length of byte chunks. */
  export function chunksLen(xs: readonly string[], acc: bigint): bigint {
    if ((xs === null)) {
      return acc;
    } else {
      return chunksLen(tail(xs), al_wrap((acc + al_len(head(xs)))));
    }
  }

  /** Prepend xs onto acc in reverse (pushes in-order chunks onto a reversed queue). */
  export function revOnto(xs: readonly string[], acc: readonly string[]): readonly string[] {
    if ((xs === null)) {
      return acc;
    } else {
      return revOnto(tail(xs), cons(head(xs), acc));
    }
  }

  /** Encode one integer transport parameter. */
  export function tpInt(id: bigint, v: bigint): string {
    const e = vlq(v);
    return (vlq(id) + vlq(al_len(e)) + e);
  }

  /** Encode one byte-string transport parameter. */
  export function tpBytes(id: bigint, b: string): string {
    return (vlq(id) + vlq(al_len(b)) + b);
  }

  /** Decode transport parameters into id -> raw value, rejecting duplicates and truncation. */
  export function decodeTp(s: string, off: bigint, acc: ReadonlyMap<bigint, string>): ReadonlyMap<bigint, string> | null {
    if ((off >= al_len(s))) {
      return acc;
    } else if ((!(al_truthy(vlqOk(s, off, al_len(s)))))) {
      return null;
    } else {
      const id = vlqAt(s, off);
      const rs = decLenbytes(s, al_wrap((off + vlqSizeAt(s, off))), al_len(s));
      if (((rs === null) || acc.has(id))) {
        return null;
      } else {
        return decodeTp(s, tail(rs), mapPut(acc, id, head(rs)));
      }
    }
  }

  /** Integer transport parameter id, dflt when absent, or -1 when malformed. */
  // local
  function tpGet(m: ReadonlyMap<bigint, string>, id: bigint, dflt: bigint): bigint {
    if ((!m.has(id))) {
      return dflt;
    } else {
      const raw = (m.get(id) ?? null);
      const r = vlqDecode(raw, 0n);
      if (((!(r === null)) && (tail(r) === al_len(raw)))) {
        return head(r);
      } else {
        return -1n;
      }
    }
  }

  /**
   * Stream-count transport parameter (initial_max_streams_bidi/uni) clamped to max-stream-count, dflt when
   * absent, or -1 when malformed or above the RFC 9000 Section 18.2 maximum 2^60.
   */
  // local
  function tpStreamCount(m: ReadonlyMap<bigint, string>, id: bigint, dflt: bigint): bigint {
    if ((!m.has(id))) {
      return dflt;
    } else {
      const raw = (m.get(id) ?? null);
      const r = streamCountAt(raw, 0n, al_len(raw));
      if (((!(r === null)) && (tail(r) === al_len(raw)))) {
        return imin(head(r), maxStreamCount());
      } else {
        return -1n;
      }
    }
  }

  /**
   * Authenticate the peer's transport parameters (RFC 9000 Sections 7.3, 18.2) and fold its limits into fl,
   * or nil on any violation: a client must not send server-only parameters (0x00, 0x02, 0x0d, 0x10),
   * 0x02 (stateless_reset_token) must be 16 bytes, 0x0d (preferred_address) must be 41 + cid_len (cid_len <= 20),
   * and without Retry neither side sends 0x10.
   */
  export function peerTpFlow(m: ReadonlyMap<bigint, string>, fl: QFlow, client: boolean, dcid: string, odcid: string): QFlow | null {
    const idle = tpGet(m, 1n, 0n);
    const udp = tpGet(m, 3n, 65527n);
    const md = tpGet(m, 4n, 0n);
    const bl = tpGet(m, 5n, 0n);
    const br = tpGet(m, 6n, 0n);
    const uni = tpGet(m, 7n, 0n);
    const mb = tpStreamCount(m, 8n, 0n);
    const mu = tpStreamCount(m, 9n, 0n);
    const ade = tpGet(m, 10n, 3n);
    const mad = tpGet(m, 11n, 25n);
    const acl = tpGet(m, 14n, 2n);
    const migBad = (al_bool(m.has(12n)) && al_bool((!(al_len((m.get(12n) ?? null)) === 0n))));
    const srtBad = (al_bool(m.has(2n)) && al_bool((!(al_len((m.get(2n) ?? null)) === 16n))));
    const paBad = (
      m.has(13n)
        ? (() => {
          const pa = (m.get(13n) ?? null);
          return (
            (al_len(pa) < 41n)
              ? true
              : (() => {
                const cl = al_at(pa, 24n);
                return (al_bool((cl > 20n)) || al_bool((!(al_len(pa) === al_wrap((41n + cl))))));
              })()
          );
        })()
        : null
    );
    const cidOk = (al_bool(m.has(15n)) && al_equal((m.get(15n) ?? null), dcid));
    const odcidOk = (al_bool((!al_truthy(client))) || (al_bool(m.has(0n)) && al_equal((m.get(0n) ?? null), odcid)));
    const roleOk = (
      al_truthy(client)
        ? al_bool((!m.has(16n)))
        : al_bool((!(m.has(0n) || m.has(2n) || m.has(13n) || m.has(16n))))
    );
    const bad = (
      al_truthy(migBad)
        ? migBad
        : (
          al_truthy(srtBad)
            ? srtBad
            : (
              al_truthy(paBad)
                ? paBad
                : (
                  al_bool((idle < 0n)) ||
                  (
                    al_bool((udp < 1200n)) ||
                    (
                      al_bool((md < 0n)) ||
                      (
                        al_bool((bl < 0n)) ||
                        (
                          al_bool((br < 0n)) ||
                          (
                            al_bool((uni < 0n)) ||
                            (
                              al_bool((mb < 0n)) ||
                              (
                                al_bool((mu < 0n)) ||
                                (
                                  al_bool((ade < 0n)) ||
                                  (
                                    al_bool((ade > 20n)) ||
                                    (al_bool((mad < 0n)) || (al_bool((mad >= 16384n)) || al_bool((acl < 2n))))
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
                    )
                  )
                )
            )
        )
    );
    if ((al_truthy(bad) || (!al_truthy(cidOk)) || (!al_truthy(odcidOk)) || (!al_truthy(roleOk)))) {
      return null;
    } else {
      return qflowWithPeerMaxUdp(
        qflowWithPeerNoMig(
          qflowWithPeerAcl(
            qflowWithPeerMaxUni(
              qflowWithPeerMaxBidi(
                qflowWithPeerSdUni(qflowWithPeerSdBr(qflowWithPeerSdBl(qflowWithPeerMaxData(fl, md), bl), br), uni),
                mb
              ),
              mu
            ),
            acl
          ),
          al_bool(m.has(12n))
        ),
        imin(1452n, udp)
      );
    }
  }

  /** Frame one handshake message as type, 24-bit length and body. */
  export function hsWrap(mt: bigint, body: string): string {
    return (b1(mt) + be24(al_len(body)) + body);
  }

  /**
   * TLS 1.3 handshake secrets (hs-secret c-hs s-hs) from the (EC)DHE secret and hello transcript hash; a 48-byte
   * hash selects the TLS_AES_256_GCM_SHA384 schedule (HKDF-SHA384, 48-byte secrets), any other SHA-256.
   */
  export function hsSecrets(shared: string, th: string): readonly string[] {
    const hl = ((al_len(th) === 48n) ? 48n : 32n);
    const z = zeros(hl);
    const early = tc.hkdfExtractH(hl, z, z);
    const hs = tc.hkdfExtractH(hl, tc.deriveSecretH(hl, early, "derived", ""), shared);
    return [
      hs,
      tc.hkdfExpandLabelH(hl, hs, "c hs traffic", th, hl),
      tc.hkdfExpandLabelH(hl, hs, "s hs traffic", th, hl)
    ];
  }

  /**
   * TLS 1.3 application secrets (c-ap . s-ap) from the handshake secret and full transcript hash (SHA-384 when the
   * hash is 48 bytes).
   */
  export function apSecrets(hs: string, th: string): [string, string] {
    const hl = ((al_len(th) === 48n) ? 48n : 32n);
    const master = tc.hkdfExtractH(hl, tc.deriveSecretH(hl, hs, "derived", ""), zeros(hl));
    return cons(
      tc.hkdfExpandLabelH(hl, master, "c ap traffic", th, hl),
      tc.hkdfExpandLabelH(hl, master, "s ap traffic", th, hl)
    );
  }

  /**
   * Finished verify_data: HMAC of the transcript hash under the finished key of base (HMAC-SHA384 for a 48-byte
   * SHA-384 traffic secret, else HMAC-SHA256).
   */
  export function finishedMac(base: string, th: string): string {
    return tc.tls13FinishedVerify(base, th);
  }

  /** TLS 1.3 CertificateVerify signed content for the server. */
  export function cvContent(th: string): string {
    return (repLoop(64n, " ", null) + "TLS 1.3, server CertificateVerify" + b1(0n) + th);
  }

  /** Encode ALPN as a one-byte length prefix and the protocol name. */
  export function alpnBytes(alpn: string): string {
    return (b1(al_len(alpn)) + alpn);
  }

  /** Height of a sent-packet tree (0 when empty). */
  // local
  function snHeight<F>(st: SentTree<F>): bigint {
    const __xar_m = st;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
      const h = __xar_m.h;
      return h;
    }
    return 0n;
  }

  /** Number of in-flight packets in a sent-packet tree, cached in every node. */
  export function snCount<F>(st: SentTree<F>): bigint {
    const __xar_m = st;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
      const n = __xar_m.n;
      return n;
    }
    return 0n;
  }

  /** Latest send time in a sent-packet tree, cached in every node; never below -1, the empty tree's value. */
  export function snTmax<F>(st: SentTree<F>): bigint {
    const __xar_m = st;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
      const tm = __xar_m.tmax;
      return tm;
    }
    return -1n;
  }

  /**
   * Node over two subtrees with its cached height, packet count and latest send time (at least -1). Reads
   * each child's cached fields with one match instead of six accessor calls: this is the SentTree hot path.
   */
  // local
  function snNode<F>(l: SentTree<F>, p: QSent<F>, r: SentTree<F>): SentTree<F> {
    const tp = qsentTime(p);
    const __xar_m = l;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
      const hl = __xar_m.h;
      const nl = __xar_m.n;
      const tl = __xar_m.tmax;
      const t1 = ((tp > tl) ? tp : tl);
      const __xar_m_2 = r;
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "SnNode")) {
        const hr = __xar_m_2.h;
        const nr = __xar_m_2.n;
        const tr = __xar_m_2.tmax;
        return SnNode(
          l,
          p,
          r,
          al_wrap((1n + ((hl > hr) ? hl : hr))),
          al_wrap((1n + al_wrap((nl + nr)))),
          ((t1 > tr) ? t1 : tr)
        );
      }
      return SnNode(l, p, r, al_wrap((1n + hl)), al_wrap((1n + nl)), t1);
    }
    const __xar_m_2 = r;
    if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "SnNode")) {
      const hr = __xar_m_2.h;
      const nr = __xar_m_2.n;
      const tr = __xar_m_2.tmax;
      return SnNode(l, p, r, al_wrap((1n + hr)), al_wrap((1n + nr)), ((tp > tr) ? tp : tr));
    }
    return SnNode(l, p, r, 1n, 1n, ((tp > -1n) ? tp : -1n));
  }

  /** Node over subtrees whose heights differ by at most 2, rotated back into AVL balance. */
  // local
  function snBalance<F>(l: SentTree<F>, p: QSent<F>, r: SentTree<F>): SentTree<F> {
    const hl = (() => {
      const __xar_m = l;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
        const h = __xar_m.h;
        return h;
      }
      return 0n;
    })();
    const hr = (() => {
      const __xar_m = r;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
        const h = __xar_m.h;
        return h;
      }
      return 0n;
    })();
    if ((hl > al_wrap((hr + 1n)))) {
      const __xar_m = l;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
        const ll = __xar_m.l;
        const lp = __xar_m.p;
        const lr = __xar_m.r;
        if ((snHeight(ll) >= snHeight(lr))) {
          return snNode(ll, lp, snNode(lr, p, r));
        } else {
          const __xar_m_2 = lr;
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "SnNode")) {
            const ml = __xar_m_2.l;
            const mp = __xar_m_2.p;
            const mr = __xar_m_2.r;
            return snNode(snNode(ll, lp, ml), mp, snNode(mr, p, r));
          }
          return snNode(l, p, r);
        }
      }
      return snNode(l, p, r);
    } else if ((hr > al_wrap((hl + 1n)))) {
      const __xar_m = r;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
        const rl = __xar_m.l;
        const rp = __xar_m.p;
        const rr = __xar_m.r;
        if ((snHeight(rr) >= snHeight(rl))) {
          return snNode(snNode(l, p, rl), rp, rr);
        } else {
          const __xar_m_2 = rl;
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "SnNode")) {
            const ml = __xar_m_2.l;
            const mp = __xar_m_2.p;
            const mr = __xar_m_2.r;
            return snNode(snNode(l, p, ml), mp, snNode(mr, rp, rr));
          }
          return snNode(l, p, r);
        }
      }
      return snNode(l, p, r);
    } else {
      return snNode(l, p, r);
    }
  }

  /** Insert packet p (replacing an entry with the same packet number). */
  export function snPut<F>(st: SentTree<F>, p: QSent<F>): SentTree<F> {
    const __xar_m = st;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
      const l = __xar_m.l;
      const q = __xar_m.p;
      const r = __xar_m.r;
      if ((qsentPn(p) < qsentPn(q))) {
        return snBalance(snPut(l, p), q, r);
      } else if ((qsentPn(p) > qsentPn(q))) {
        return snBalance(l, q, snPut(r, p));
      } else {
        return snNode(l, p, r);
      }
    }
    return snNode(SnTip(), p, SnTip());
  }

  /** In-flight packet pn, or nil. */
  export function snGet<F>(st: SentTree<F>, pn: bigint): QSent<F> | null {
    const __xar_m = st;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
      const l = __xar_m.l;
      const q = __xar_m.p;
      const r = __xar_m.r;
      if ((pn < qsentPn(q))) {
        return snGet(l, pn);
      } else if ((pn > qsentPn(q))) {
        return snGet(r, pn);
      } else {
        return q;
      }
    }
    return null;
  }

  /** Oldest (lowest numbered) in-flight packet, or nil when the tree is empty. */
  export function snMin<F>(st: SentTree<F>): QSent<F> | null {
    const __xar_m = st;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
      const l = __xar_m.l;
      const q = __xar_m.p;
      if ((snCount(l) === 0n)) {
        return q;
      } else {
        return snMin(l);
      }
    }
    return null;
  }

  /** Tree without its lowest numbered packet. */
  export function snDropMin<F>(st: SentTree<F>): SentTree<F> {
    const __xar_m = st;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
      const l = __xar_m.l;
      const q = __xar_m.p;
      const r = __xar_m.r;
      if ((snCount(l) === 0n)) {
        return r;
      } else {
        return snBalance(snDropMin(l), q, r);
      }
    }
    return st;
  }

  /** Tree without packet pn (unchanged when pn is not in flight). */
  export function snDel<F>(st: SentTree<F>, pn: bigint): SentTree<F> {
    const __xar_m = st;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
      const l = __xar_m.l;
      const q = __xar_m.p;
      const r = __xar_m.r;
      if ((pn < qsentPn(q))) {
        return snBalance(snDel(l, pn), q, r);
      } else if ((pn > qsentPn(q))) {
        return snBalance(l, q, snDel(r, pn));
      } else {
        const m = snMin(r);
        if ((m === null)) {
          return l;
        } else {
          return snBalance(l, m, snDropMin(r));
        }
      }
    }
    return st;
  }

  /**
   * Join l, p and r, where every packet of l is numbered below p and every packet of r above it, into one
   * AVL tree in O(|height l - height r|) by descending the taller side's inner spine.
   */
  // local
  function snJoin3<F>(l: SentTree<F>, p: QSent<F>, r: SentTree<F>): SentTree<F> {
    const hl = snHeight(l);
    const hr = snHeight(r);
    if ((hl > al_wrap((hr + 1n)))) {
      const __xar_m = l;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
        const ll = __xar_m.l;
        const lp = __xar_m.p;
        const lr = __xar_m.r;
        return snBalance(ll, lp, snJoin3(lr, p, r));
      }
      return snNode(l, p, r);
    } else if ((hr > al_wrap((hl + 1n)))) {
      const __xar_m = r;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
        const rl = __xar_m.l;
        const rp = __xar_m.p;
        const rr = __xar_m.r;
        return snBalance(snJoin3(l, p, rl), rp, rr);
      }
      return snNode(l, p, r);
    } else {
      return snNode(l, p, r);
    }
  }

  /**
   * Join two trees where every packet of l is numbered below every packet of r (r itself when l is empty, so the
   * right boundary of a cut stays O(log n)).
   */
  // local
  function snJoin2<F>(l: SentTree<F>, r: SentTree<F>): SentTree<F> {
    const __xar_m = l;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
      const m = snMin(r);
      if ((m === null)) {
        return l;
      } else {
        return snJoin3(l, m, snDropMin(r));
      }
    }
    return r;
  }

  /**
   * Tree without packets numbered in [lo, hi], where every packet of st is numbered in [a, b]: a subtree inside the
   * range drops whole, so a range costs O(log n) rebuilds however many packets it removes (st itself when none).
   */
  // local
  function snCut<F>(st: SentTree<F>, lo: bigint, hi: bigint, a: bigint, b: bigint): SentTree<F> {
    const __xar_m = st;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
      const l = __xar_m.l;
      const q = __xar_m.p;
      const r = __xar_m.r;
      const k = qsentPn(q);
      const lb = ((k > a) ? al_wrap((k - 1n)) : k);
      const rb = ((k < b) ? al_wrap((k + 1n)) : k);
      if (((a >= lo) && (b <= hi))) {
        return SnTip();
      } else if ((k < lo)) {
        const r2 = snCut(r, lo, hi, rb, b);
        if (al_eq(r2, r)) {
          return st;
        } else {
          return snJoin3(l, q, r2);
        }
      } else if ((k > hi)) {
        const l2 = snCut(l, lo, hi, a, lb);
        if (al_eq(l2, l)) {
          return st;
        } else {
          return snJoin3(l2, q, r);
        }
      } else {
        return snJoin2(snCut(l, lo, hi, a, lb), snCut(r, lo, hi, rb, b));
      }
    }
    return st;
  }

  /**
   * Tree without every packet that any (hi . lo) range of rs acknowledges: exactly the packets acked-packets
   * returns for rs, removed one range at a time instead of one O(log n) delete per acknowledged packet.
   */
  export function snDelAcked<F>(st: SentTree<F>, rs: readonly [bigint, bigint][]): SentTree<F> {
    if ((rs === null)) {
      return st;
    } else {
      return snDelAcked(snCut(st, head(rs)[1], head(rs)[0], -1152921504606846976n, 1152921504606846975n), tail(rs));
    }
  }

  /**
   * Packets numbered in [lo, hi] in descending packet number order, prepended to acc: O(log n) plus the
   * packets returned.
   */
  export function snRangeDesc<F>(st: SentTree<F>, lo: bigint, hi: bigint, acc: readonly QSent<F>[]): readonly QSent<F>[] {
    const __xar_m = st;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
      const l = __xar_m.l;
      const q = __xar_m.p;
      const r = __xar_m.r;
      const k = qsentPn(q);
      const acc1 = ((k > lo) ? snRangeDesc(l, lo, hi, acc) : acc);
      const acc2 = (((k >= lo) && (k <= hi)) ? cons(q, acc1) : acc1);
      if ((k < hi)) {
        return snRangeDesc(r, lo, hi, acc2);
      } else {
        return acc2;
      }
    }
    return acc;
  }

  /** Every in-flight packet in descending packet number order, prepended to acc. */
  export function snAll<F>(st: SentTree<F>, acc: readonly QSent<F>[]): readonly QSent<F>[] {
    const __xar_m = st;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "SnNode")) {
      const l = __xar_m.l;
      const q = __xar_m.p;
      const r = __xar_m.r;
      return snAll(r, cons(q, snAll(l, acc)));
    }
    return acc;
  }

  /** Time-threshold loss delay: 9/8 of the larger RTT estimate without 61-bit multiply or add wrap, at least 1 ms. */
  export function lossDelay(cc: QCong): bigint {
    const r = imax(0n, imax(qcongSrtt(cc), qcongLatest(cc)));
    return imax(1000000n, fxSatAdd(r, al_wrap(al_div(r, 8n))));
  }

  /** Probe timeout period for space i, before exponential backoff (saturating 61-bit ns math). */
  export function ptoPeriod(cc: QCong, i: bigint): bigint {
    return fxSatAdd(imax(0n, qcongSrtt(cc)), fxSatAdd(imax(fxSatMulPos(4n, imax(0n, qcongRttvar(cc))), 1000000n), ((i === 2n) ? 5000000n : 0n)));
  }

  /** Fold an RTT sample into the smoothed estimates (RFC 9002 Section 5.3) without 61-bit multiply wrap. */
  export function rttUpdate(cc: QCong, sample: bigint): QCong {
    const s = imax(sample, 1000n);
    if ((qcongLatest(cc) === 0n)) {
      return qcongWithLatest(qcongWithRttvar(qcongWithSrtt(cc, s), al_wrap(al_div(s, 2n))), s);
    } else {
      const srtt = qcongSrtt(cc);
      const rv = qcongRttvar(cc);
      const diff = ((srtt >= s) ? al_wrap((srtt - s)) : al_wrap((s - srtt)));
      const rv34 = al_wrap((al_wrap((al_wrap(al_div(rv, 4n)) * 3n)) + al_wrap(al_div(al_wrap(((rv & 3n) * 3n)), 4n))));
      const var_ = al_wrap((rv34 + al_wrap(al_div(diff, 4n))));
      const sr78 = al_wrap((al_wrap((al_wrap(al_div(srtt, 8n)) * 7n)) + al_wrap(al_div(al_wrap(((srtt & 7n) * 7n)), 8n))));
      return qcongWithLatest(
        qcongWithRttvar(qcongWithSrtt(cc, al_wrap((sr78 + al_wrap(al_div(s, 8n))))), var_),
        s
      );
    }
  }

  /** NewReno growth for one acknowledged packet: slow start below ssthresh, else congestion avoidance. */
  export function ccOnAck<F>(cc: QCong, p: QSent<F>): QCong {
    const sz = imax(0n, qsentSize(p));
    const cw = imax(1n, qcongCwnd(cc));
    const bif = qcongWithBif(cc, imax(0n, fxSatSub(qcongBif(cc), sz)));
    if ((qsentTime(p) <= qcongRecovery(cc))) {
      return bif;
    } else if ((qcongCwnd(cc) < qcongSsthresh(cc))) {
      return qcongWithCwnd(bif, fxSatAdd(cw, sz));
    } else {
      const inc = (
        (sz <= al_wrap(al_div(1152921504606846975n, 1200n)))
          ? al_wrap(al_div(al_wrap((1200n * sz)), cw))
          : fxSatMulPos(1200n, al_wrap(al_div(sz, cw)))
      );
      return qcongWithCwnd(bif, fxSatAdd(cw, imax(1n, inc)));
    }
  }

  /** NewReno congestion event: halve the window once per recovery period. */
  export function ccOnLoss(cc: QCong, sentTime: bigint, now: bigint): QCong {
    if ((sentTime <= qcongRecovery(cc))) {
      return cc;
    } else {
      const half = imax(2400n, al_wrap(al_div(qcongCwnd(cc), 2n)));
      return qcongWithCwnd(qcongWithSsthresh(qcongWithRecovery(cc, now), half), half);
    }
  }

  /**
   * True when every range of rs is non-empty and lies strictly below the range before it, as in every
   * decoded ACK frame, so no packet number falls in two ranges.
   */
  // local
  function rangesDescending(rs: readonly [bigint, bigint][]): boolean {
    if ((rs === null)) {
      return true;
    } else {
      return rangesDescLoop(tail(rs), head(rs));
    }
  }

  /** ranges-descending step: prev is the range before rs. */
  // local
  function rangesDescLoop(rs: readonly [bigint, bigint][], prev: [bigint, bigint]): boolean {
    if ((prev[1] > prev[0])) {
      return null;
    } else if ((rs === null)) {
      return true;
    } else if ((head(rs)[0] >= prev[1])) {
      return null;
    } else {
      return rangesDescLoop(tail(rs), head(rs));
    }
  }

  /** In-flight packets of ps (ascending) inside any range of rs, prepended to acc (so in descending order). */
  // local
  function ackedScan<F>(ps: readonly QSent<F>[], rs: readonly [bigint, bigint][], acc: readonly QSent<F>[]): readonly QSent<F>[] {
    if ((ps === null)) {
      return acc;
    } else {
      return ackedScan(tail(ps), rs, (al_truthy(inRanges(rs, qsentPn(head(ps)))) ? cons(head(ps), acc) : acc));
    }
  }

  /** In-flight packets of the ascending disjoint ranges rs, each range prepended to acc in descending order. */
  // local
  function ackedRangesLoop<F>(sent: SentTree<F>, rs: readonly [bigint, bigint][], acc: readonly QSent<F>[]): readonly QSent<F>[] {
    if ((rs === null)) {
      return acc;
    } else {
      return ackedRangesLoop(sent, tail(rs), snRangeDesc(sent, head(rs)[1], head(rs)[0], acc));
    }
  }

  /**
   * In-flight packets the ACK ranges cover, in descending packet number order. Decoded ranges are disjoint
   * and descending, so each costs one O(log n) range query plus the packets it acknowledges, never a pass
   * over every packet in flight; any other range list (built only by local callers) is scanned in full.
   */
  export function ackedPackets<F>(sent: SentTree<F>, rs: readonly [bigint, bigint][]): readonly QSent<F>[] {
    if (al_truthy(rangesDescending(rs))) {
      return ackedRangesLoop(sent, reverse(rs), null);
    } else {
      return ackedScan(reverse(snAll(sent, null)), rs, null);
    }
  }

  /**
   * Packets of ps (in flight, numbered below la, descending) that cross the packet or time threshold, in
   * the same order.
   */
  export function lostPackets<F>(ps: readonly QSent<F>[], la: bigint, cutoff: bigint, acc: readonly QSent<F>[]): readonly QSent<F>[] {
    if ((ps === null)) {
      return reverse(acc);
    } else {
      const p = head(ps);
      return lostPackets(tail(ps), la, cutoff, (((al_wrap((la - qsentPn(p))) >= 3n) || (qsentTime(p) <= cutoff)) ? cons(p, acc) : acc));
    }
  }

  /** Earliest non-negative deadline of ps (send time plus delay, saturating), else best. */
  export function lossDeadlineLoop<F>(ps: readonly QSent<F>[], delay: bigint, best: bigint): bigint {
    if ((ps === null)) {
      return best;
    } else {
      const dl = fxSatAdd(qsentTime(head(ps)), imax(0n, delay));
      return lossDeadlineLoop(tail(ps), delay, (((dl >= 0n) && ((best < 0n) || (dl < best))) ? dl : best));
    }
  }

  /** Minimum of two deadlines where -1 means none. */
  export function dlMin(a: bigint, b: bigint): bigint {
    if ((a < 0n)) {
      return b;
    } else if ((b < 0n)) {
      return a;
    } else if ((a < b)) {
      return a;
    } else {
      return b;
    }
  }

  /** True for unidirectional stream ids. */
  export function uniSid(sid: bigint): boolean {
    return al_bool(((sid & 2n) === 2n));
  }

  /** True when a stream has bytes or a FIN waiting to be sent. */
  export function streamSendable(st: QStream): boolean {
    return (
      (!al_truthy(qstreamTxReset(st)))
        ? (
          (qstreamTxUnsent(st) > 0n)
            ? true
            : (al_truthy(qstreamTxFin(st)) ? al_bool((!al_truthy(qstreamTxFinSent(st)))) : null)
        )
        : null
    );
  }

  /** True once every queued byte and the FIN have been sent (RFC 9000 Section 3.1 "Data Sent" or later). */
  export function streamTxDone(st: QStream): boolean {
    return (al_truthy(qstreamTxFinSent(st)) ? al_bool((qstreamTxUnsent(st) === 0n)) : null);
  }

  /**
   * Remove sid from a pending accept queue, so a collected stream never stays queued and the queue
   * stays bounded by the live stream map (itself bounded by MAX_STREAMS).
   */
  export function dropSid(xs: readonly bigint[], sid: bigint, acc: readonly bigint[]): readonly bigint[] {
    if ((xs === null)) {
      return reverse(acc);
    } else if ((head(xs) === sid)) {
      return dropSid(tail(xs), sid, acc);
    } else {
      return dropSid(tail(xs), sid, cons(head(xs), acc));
    }
  }

  /** Most PATH_RESPONSE frames queued at once; further PATH_CHALLENGEs are dropped until one is sent. */
  export function maxPathResps(): bigint {
    return 8n;
  }

  /** Sum of the packet numbers of ps. */
  export function pnSum<F>(ps: readonly QSent<F>[], acc: bigint): bigint {
    if ((ps === null)) {
      return acc;
    } else {
      return pnSum(tail(ps), al_wrap((acc + qsentPn(head(ps)))));
    }
  }

  /**
   * Largest protected packet the send path builds (padded Initial with a 20-byte DCID), used to keep
   * the anti-amplification check conservative.
   */
  export function maxPkt(): bigint {
    return 1300n;
  }

  /** Absolute deadline tmo milliseconds after now (saturates at 2^60 - 1 instead of wrapping). */
  export function deadlineAfter(now: bigint, tmo: bigint): bigint {
    return fxSatAdd(now, fxSatMulPos(imax(0n, tmo), 1000000n));
  }

  /** Most concurrently live server connections per listener. */
  export function maxServerConns(): bigint {
    return 512n;
  }

  /** Destination connection ID of a datagram's first packet, or "". */
  export function dgramDcid(d: string): string {
    if ((al_len(d) < 9n)) {
      return "";
    } else if (((al_at(d, 0n) & 128n) === 0n)) {
      return al_sub(d, 1n, 9n);
    } else if ((al_wrap((6n + al_at(d, 5n))) > al_len(d))) {
      return "";
    } else {
      return al_sub(d, 6n, al_wrap((6n + al_at(d, 5n))));
    }
  }

  /** Unique tag for correlating one call with its reply. */
  /** @caps !io */
  export function callTag(): bigint {
    return sysTimeNs();
  }

  /** Minimal encoded size of v in bytes (1, 2, 4 or 8). */
  export function vlqLen(v: bigint): bigint {
    if ((v < 64n)) {
      return 1n;
    } else if ((v < 16384n)) {
      return 2n;
    } else if ((v < 1073741824n)) {
      return 4n;
    } else {
      return 8n;
    }
  }

  /** Decode a minimally encoded varint at off as (value . next-offset), or nil. */
  export function vlqDecodeMin(s: string, off: bigint): [bigint, bigint] | null {
    if ((al_truthy(vlqOk(s, off, al_len(s))) && (vlqSizeAt(s, off) === vlqLen(vlqAt(s, off))))) {
      return cons(vlqAt(s, off), al_wrap((off + vlqSizeAt(s, off))));
    } else {
      return null;
    }
  }

  /** Bytes needed to encode pn so the peer can recover it given our largest acknowledged packet. */
  export function pnEncodeLen(pn: bigint, largestAcked: bigint): bigint {
    const num = ((largestAcked < 0n) ? fxSatAdd(imax(0n, pn), 1n) : imax(0n, fxSatSub(pn, largestAcked)));
    if ((num < 128n)) {
      return 1n;
    } else if ((num < 32768n)) {
      return 2n;
    } else if ((num < 8388608n)) {
      return 3n;
    } else {
      return 4n;
    }
  }

  /** Recover a full packet number from its truncated nbits encoding (RFC 9000 Appendix A.3). */
  export function pnDecode(largest: bigint, truncated: bigint, nbits: bigint): bigint {
    const expected = ((largest < 0n) ? 0n : ((largest >= vlqCeiling()) ? vlqCeiling() : al_wrap((largest + 1n))));
    const win = al_wrap((1n << (imax(1n, imin(32n, nbits)) & 63n)));
    const hwin = (win >> 1n);
    const mask = al_wrap((win - 1n));
    const cand = (al_wrap((expected - (expected & mask))) | (truncated & mask));
    if (((cand <= al_wrap((expected - hwin))) && (cand < al_wrap((vlqCeiling() - win))))) {
      return al_wrap((cand + win));
    } else if (((al_wrap((cand - hwin)) > expected) && (cand >= win))) {
      return al_wrap((cand - win));
    } else {
      return cand;
    }
  }

  /** Record pn in the received ranges (keeping the 32 most recent) and raise the replay floor past evicted ranges. */
  export function pnWindowAdd(rs: readonly [bigint, bigint][], floor: bigint, pn: bigint): [readonly [bigint, bigint][], bigint] {
    const all = rangesAddLoop(rs, pn, null);
    const gone = dropRanges(all, 32n);
    return cons(
      takeRanges(all, 32n, null),
      ((gone === null) ? floor : imax(floor, al_wrap((head(gone)[0] + 1n))))
    );
  }

  /** True when pn was already received or lies below the replay floor. */
  export function pnWindowDup(rs: readonly [bigint, bigint][], floor: bigint, pn: bigint): boolean {
    return ((pn < floor) ? true : rangesHas(rs, pn));
  }

  /** Parsed raw QUIC header fields before wrapping in QHdr. */
  export interface HdrRaw {
    readonly long: boolean;
    readonly ptype: bigint;
    readonly dcid: string;
    readonly scid: string;
    readonly token: string;
    readonly pnoff: bigint;
    readonly end: bigint;
  }

  /** Parse the invariant and version 1 header fields of the first packet in s. */
  export function parseHdrRaw(s: string, shortDcidLen: bigint): HdrRaw | null {
    const n = al_len(s);
    if ((n < 1n)) {
      return null;
    } else if (((al_at(s, 0n) & 64n) === 0n)) {
      return null;
    } else if (((al_at(s, 0n) & 128n) === 0n)) {
      if (((shortDcidLen < 0n) || (shortDcidLen > 20n) || (n < al_wrap((1n + shortDcidLen))))) {
        return null;
      } else {
        return makeHdrraw(
          null,
          3n,
          al_sub(s, 1n, al_wrap((1n + shortDcidLen))),
          "",
          "",
          al_wrap((1n + shortDcidLen)),
          n
        );
      }
    } else if (((n < 7n) || (!(rd32(s, 1n) === 1n)))) {
      return null;
    } else {
      const ptype = ((al_at(s, 0n) >> 4n) & 3n);
      const dl = al_at(s, 5n);
      const p1 = al_wrap((6n + dl));
      if (((dl > 20n) || (p1 >= n) || (ptype === 3n))) {
        return null;
      } else {
        const sl = al_at(s, p1);
        const p2 = al_wrap((al_wrap((p1 + 1n)) + sl));
        if (((sl > 20n) || (p2 > n))) {
          return null;
        } else {
          const tk = ((ptype === 0n) ? decLenbytes(s, p2, n) : cons("", p2));
          if (((tk === null) || (!(al_truthy(vlqOk(s, tail(tk), n)))))) {
            return null;
          } else {
            const plen = vlqAt(s, tail(tk));
            const pnoff = al_wrap((tail(tk) + vlqSizeAt(s, tail(tk))));
            if (((plen < 0n) || (plen > al_wrap((n - pnoff))))) {
              return null;
            } else {
              return makeHdrraw(
                true,
                ptype,
                al_sub(s, 6n, p1),
                al_sub(s, al_wrap((p1 + 1n)), p2),
                head(tk),
                pnoff,
                al_wrap((pnoff + plen))
              );
            }
          }
        }
      }
    }
  }

  /** Keys of map m whose value equals target. */
  export function mapKeysFor<V>(m: ReadonlyMap<string, V>, ks: readonly string[], target: V, acc: readonly string[]): readonly string[] {
    if ((ks === null)) {
      return acc;
    } else if (al_equal((m.get(head(ks)) ?? null), target)) {
      return mapKeysFor(m, tail(ks), target, cons(head(ks), acc));
    } else {
      return mapKeysFor(m, tail(ks), target, acc);
    }
  }

  /** Remove all entries equal to target from xs, preserving order. */
  export function listDropEq<V>(xs: readonly V[], target: V, acc: readonly V[]): readonly V[] {
    if ((xs === null)) {
      return reverse(acc);
    } else if (al_equal(head(xs), target)) {
      return listDropEq(tail(xs), target, acc);
    } else {
      return listDropEq(tail(xs), target, cons(head(xs), acc));
    }
  }

  /** Delete every key in ks from map m. */
  export function mapDelKeys<V>(m: ReadonlyMap<string, V>, ks: readonly string[]): ReadonlyMap<string, V> {
    if ((ks === null)) {
      return m;
    } else {
      return mapDelKeys((m.has(head(ks)) ? mapDel(m, head(ks)) : m), tail(ks));
    }
  }

  /** Associate every key in ks with val in map m. */
  export function mapPutVal<V>(m: ReadonlyMap<string, V>, ks: readonly string[], val: V): ReadonlyMap<string, V> {
    if ((ks === null)) {
      return m;
    } else {
      return mapPutVal(mapPut(m, head(ks), val), tail(ks), val);
    }
  }

  /** Decode an ACK frame body into ((delay . ranges) . next-offset), or nil. */
  export function decAckRaw(s: string, p: bigint, end: bigint, ecn: boolean): [[bigint, readonly [bigint, bigint][]], bigint] | null {
    const r = vlqs(s, p, end, 4n, null);
    if ((r === null)) {
      return null;
    } else {
      const vs = head(r);
      const largest = nth(0n, vs);
      const delay = nth(1n, vs);
      const cnt = nth(2n, vs);
      const first = nth(3n, vs);
      if (((first > largest) || (cnt > 256n))) {
        return null;
      } else {
        const rr = decAckRanges(s, tail(r), end, cnt, al_wrap((largest - first)), null);
        if ((rr === null)) {
          return null;
        } else {
          const after = (al_truthy(ecn) ? vlqs(s, tail(rr), end, 3n, null) : cons(null, tail(rr)));
          if ((after === null)) {
            return null;
          } else {
            return cons(cons(delay, cons(cons(largest, al_wrap((largest - first))), head(rr))), tail(after));
          }
        }
      }
    }
  }

  /** Decode a STREAM frame body into (((sid . off) . (data . fin)) . next-offset), or nil. */
  export function decStreamRaw(s: string, p: bigint, end: bigint, ft: bigint): [[[bigint, bigint], [string, boolean]], bigint] | null {
    if ((!(al_truthy(vlqOk(s, p, end))))) {
      return null;
    } else {
      const sid = vlqAt(s, p);
      const p1 = al_wrap((p + vlqSizeAt(s, p)));
      const hasOff = al_bool(((ft & 4n) === 4n));
      const hasLen = al_bool(((ft & 2n) === 2n));
      if ((al_truthy(hasOff) && (!(al_truthy(vlqOk(s, p1, end)))))) {
        return null;
      } else {
        const off = (al_truthy(hasOff) ? vlqAt(s, p1) : 0n);
        const p2 = (al_truthy(hasOff) ? al_wrap((p1 + vlqSizeAt(s, p1))) : p1);
        if ((al_truthy(hasLen) && (!(al_truthy(vlqOk(s, p2, end)))))) {
          return null;
        } else {
          const n = (al_truthy(hasLen) ? vlqAt(s, p2) : al_wrap((end - p2)));
          const p3 = (al_truthy(hasLen) ? al_wrap((p2 + vlqSizeAt(s, p2))) : p2);
          if (((n < 0n) || (n > al_wrap((end - p3))) || (off > al_wrap((vlqCeiling() - n))))) {
            return null;
          } else {
            return cons(
              cons(cons(sid, off), cons(al_sub(s, p3, al_wrap((p3 + n))), al_bool(((ft & 1n) === 1n)))),
              al_wrap((p3 + n))
            );
          }
        }
      }
    }
  }

  /** Decode a CONNECTION_CLOSE body into (((code . ftype) . reason) . next-offset), or nil. */
  export function decCloseRaw(s: string, p: bigint, end: bigint, app: boolean): [[[bigint, bigint], string], bigint] | null {
    const r = vlqs(s, p, end, (al_truthy(app) ? 1n : 2n), null);
    if ((r === null)) {
      return null;
    } else {
      const rs = decLenbytes(s, tail(r), end);
      if ((rs === null)) {
        return null;
      } else {
        return cons(cons(cons(nth(0n, head(r)), (al_truthy(app) ? 0n : nth(1n, head(r)))), head(rs)), tail(rs));
      }
    }
  }

  /**
   * Decode a NEW_CONNECTION_ID (0x18) frame body into ((seq . retire) . ((cid . token) . next)), or nil.
   * Enforces RFC 9000 Section 19.15: seq >= 1, 0 <= retire_prior_to <= seq, 1 <= cid_len <= 20, 16-byte token.
   */
  export function decNewCidRaw(s: string, p: bigint, end: bigint): [[bigint, bigint], [[string, string], bigint]] | null {
    const r = vlqs(s, p, end, 2n, null);
    if (((r === null) || (tail(r) >= end))) {
      return null;
    } else {
      const seq = nth(0n, head(r));
      const ret = nth(1n, head(r));
      const q = tail(r);
      const cl = al_at(s, q);
      const c0 = al_wrap((q + 1n));
      const c1 = al_wrap((c0 + cl));
      const nxt = al_wrap((c1 + 16n));
      if (((seq < 1n) || (ret < 0n) || (ret > seq) || (cl < 1n) || (cl > 20n) || (nxt > end))) {
        return null;
      } else {
        return cons(cons(seq, ret), cons(cons(al_sub(s, c0, c1), al_sub(s, c1, nxt)), nxt));
      }
    }
  }

  /** Sum (buffered-bytes chunk-count contiguous-offset) over streams in map m. */
  export function streamTotalsMap(m: ReadonlyMap<bigint, QStream>, ks: readonly bigint[], b: bigint, n: bigint, off: bigint): readonly bigint[] {
    if ((ks === null)) {
      return [b, n, off];
    } else {
      const st = (m.get(head(ks)) ?? null);
      const ch = qstreamRxChunks(st);
      return streamTotalsMap(m, tail(ks), al_wrap((b + ckBytes(ch))), al_wrap((n + ckCount(ch))), al_wrap((off + qstreamRxOff(st))));
    }
  }

  /** Receive limit consumed + w, capped at the varint ceiling 2^60-1 instead of wrapping past it. */
  export function windowEnd(consumed: bigint, w: bigint): bigint {
    const c = imax(0n, consumed);
    const win = imax(0n, w);
    if ((win > al_wrap((vlqCeiling() - c)))) {
      return vlqCeiling();
    } else {
      return al_wrap((c + win));
    }
  }

  /** Encode standard RFC 9000 Section 18 transport parameters (active_connection_id_limit = 4, optional 0x0c). */
  export function encodeTpRaw(client: boolean, odcid: string, scid: string, idleMs: bigint, maxData: bigint, msd: bigint, ms: bigint, noMig: boolean): string {
    return ((al_truthy(client) ? "" : tpBytes(0n, odcid)) + tpInt(1n, idleMs) + tpInt(3n, 1452n) + tpInt(4n, maxData) + tpInt(5n, msd) + tpInt(6n, msd) + tpInt(7n, msd) + tpInt(8n, ms) + tpInt(9n, ms) + tpInt(10n, 3n) + tpInt(11n, 25n) + (al_truthy(noMig) ? tpBytes(12n, "") : "") + tpInt(14n, 4n) + tpBytes(15n, scid));
  }

  /** Result of validating and reassembling one STREAM frame against a stream and flow state (err < 0 = ok). */
  export interface StreamRxRes {
    readonly err: bigint;
    readonly msg: string;
    readonly st: QStream;
    readonly fl: QFlow;
  }

  /** Apply one STREAM frame to an existing stream with flow-control, final-size and reassembly checks. */
  export function streamRxStep(st: QStream, fl: QFlow, off: bigint, d: string, fin: boolean): StreamRxRes {
    const sid = qstreamId(st);
    const rxfin = qstreamRxFin(st);
    const high = qstreamRxHigh(st);
    const end = (
      ((off < 0n) || (off > al_wrap((qstreamRxMax(st) - al_len(d)))))
        ? -1n
        : al_wrap((off + al_len(d)))
    );
    if ((off < 0n)) {
      return makeStreamrxres(7n, "negative STREAM offset", st, fl);
    } else if (((qstreamRxReset(st) >= 0n) && (off > al_wrap((rxfin - al_len(d)))))) {
      return makeStreamrxres(6n, "data beyond reset final size", st, fl);
    } else if (((qstreamRxReset(st) >= 0n) && al_truthy(fin) && (!(al_wrap((off + al_len(d))) === rxfin)))) {
      return makeStreamrxres(6n, "final size changed after reset", st, fl);
    } else if ((qstreamRxReset(st) >= 0n)) {
      return makeStreamrxres(-1n, "", st, fl);
    } else if ((end < 0n)) {
      return makeStreamrxres(3n, "stream flow control exceeded", st, fl);
    } else if (((rxfin >= 0n) && (end > rxfin))) {
      return makeStreamrxres(6n, "data beyond final size", st, fl);
    } else if ((al_truthy(fin) && (rxfin >= 0n) && (!(end === rxfin)))) {
      return makeStreamrxres(6n, "final size changed", st, fl);
    } else if ((al_truthy(fin) && (end < high))) {
      return makeStreamrxres(6n, "final size below received data", st, fl);
    } else {
      const delta = imax(0n, al_wrap((end - high)));
      if ((delta > al_wrap((qflowRxMaxData(fl) - qflowRxData(fl))))) {
        return makeStreamrxres(3n, "connection flow control exceeded", st, fl);
      } else {
        const rxo = qstreamRxOff(st);
        const ch = qstreamRxChunks(st);
        const dlen = al_len(d);
        if (((off === rxo) &&
          al_truthy((() => {
            const __xar_m = ch;
            if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "CkTip")) {
              return true;
            }
            return null;
          })()))) {
          const st2 = makeQstream(
            sid,
            qstreamTxHead(st),
            qstreamTxPos(st),
            qstreamTxQ(st),
            qstreamTxRq(st),
            qstreamTxUnsent(st),
            qstreamTxOff(st),
            qstreamTxFin(st),
            qstreamTxFinSent(st),
            qstreamTxMax(st),
            qstreamTxReset(st),
            ch,
            end,
            ((dlen > 0n) ? cons(d, qstreamRxReady(st)) : qstreamRxReady(st)),
            al_wrap((qstreamRxReadyLen(st) + dlen)),
            (al_truthy(fin) ? end : rxfin),
            imax(high, end),
            qstreamRxMax(st),
            qstreamRxRead(st),
            qstreamRxReset(st),
            qstreamFinDelivered(st)
          );
          return makeStreamrxres(
            -1n,
            "",
            st2,
            ((delta === 0n) ? fl : qflowWithRxData(fl, al_wrap((qflowRxData(fl) + delta))))
          );
        } else {
          const ins = reasmInsert(ch, rxo, off, d, streamChunkCap());
          if ((!al_truthy(rxinsOk(ins)))) {
            return makeStreamrxres(10n, "too many out-of-order stream fragments", st, fl);
          } else {
            const new_ = rxinsData(ins);
            const st2 = makeQstream(
              sid,
              qstreamTxHead(st),
              qstreamTxPos(st),
              qstreamTxQ(st),
              qstreamTxRq(st),
              qstreamTxUnsent(st),
              qstreamTxOff(st),
              qstreamTxFin(st),
              qstreamTxFinSent(st),
              qstreamTxMax(st),
              qstreamTxReset(st),
              rxinsChunks(ins),
              rxinsOff(ins),
              revOnto(new_, qstreamRxReady(st)),
              al_wrap((qstreamRxReadyLen(st) + chunksLen(new_, 0n))),
              (al_truthy(fin) ? end : rxfin),
              imax(high, end),
              qstreamRxMax(st),
              qstreamRxRead(st),
              qstreamRxReset(st),
              qstreamFinDelivered(st)
            );
            return makeStreamrxres(-1n, "", st2, qflowWithRxData(fl, al_wrap((qflowRxData(fl) + delta))));
          }
        }
      }
    }
  }

  /** Result of validating a peer RESET_STREAM against an existing stream (err < 0 = ok, credit = bytes to return). */
  export interface StreamResetRes {
    readonly err: bigint;
    readonly msg: string;
    readonly st: QStream;
    readonly fl: QFlow;
    readonly credit: bigint;
  }

  /** Validate and apply a peer RESET_STREAM to an existing stream, returning updated state and credit delta. */
  export function streamResetStep(st: QStream, fl: QFlow, code: bigint, final: bigint): StreamResetRes {
    const delta = imax(0n, al_wrap((final - qstreamRxHigh(st))));
    if ((qstreamRxReset(st) >= 0n)) {
      if ((final === qstreamRxFin(st))) {
        return makeStreamresetres(-1n, "", st, fl, -1n);
      } else {
        return makeStreamresetres(6n, "reset final size changed", st, fl, 0n);
      }
    } else if ((final < qstreamRxHigh(st))) {
      return makeStreamresetres(6n, "reset final size below received data", st, fl, 0n);
    } else if (((qstreamRxFin(st) >= 0n) && (!(final === qstreamRxFin(st))))) {
      return makeStreamresetres(6n, "reset final size changed", st, fl, 0n);
    } else if ((final > qstreamRxMax(st))) {
      return makeStreamresetres(3n, "reset final size exceeds stream flow control", st, fl, 0n);
    } else if ((delta > al_wrap((qflowRxMaxData(fl) - qflowRxData(fl))))) {
      return makeStreamresetres(3n, "reset final size exceeds connection flow control", st, fl, 0n);
    } else {
      const st2 = qstreamWithRxChunks(
        qstreamWithRxReadyLen(
          qstreamWithRxReady(qstreamWithRxFin(qstreamWithRxReset(st, code), final), null),
          0n
        ),
        CkTip()
      );
      return makeStreamresetres(
        -1n,
        "",
        st2,
        qflowWithRxData(fl, al_wrap((qflowRxData(fl) + delta))),
        imax(0n, al_wrap((final - qstreamRxRead(st))))
      );
    }
  }

  /**
   * Count a closed peer stream and compute any MAX_STREAMS update as (updated-flow . new-limit-or-0),
   * clamping at max-stream-count without 61-bit overflow.
   */
  export function flowCreditStreams(fl: QFlow, w: bigint, uni: boolean): [QFlow, bigint] {
    const closed = al_wrap((1n + (al_truthy(uni) ? qflowPeerUniClosed(fl) : qflowPeerBidiClosed(fl))));
    const lim = (al_truthy(uni) ? qflowOurMaxUni(fl) : qflowOurMaxBidi(fl));
    const fl1 = (al_truthy(uni) ? qflowWithPeerUniClosed(fl, closed) : qflowWithPeerBidiClosed(fl, closed));
    if ((al_wrap((lim - closed)) >= imax(1n, al_wrap(al_div(w, 2n))))) {
      return cons(fl1, 0n);
    } else {
      const cap = maxStreamCount();
      const wpos = imax(0n, w);
      const nl = (((closed >= cap) || (wpos > al_wrap((cap - closed)))) ? cap : al_wrap((closed + wpos)));
      if ((nl <= lim)) {
        return cons(fl1, 0n);
      } else {
        return cons((al_truthy(uni) ? qflowWithOurMaxUni(fl1, nl) : qflowWithOurMaxBidi(fl1, nl)), nl);
      }
    }
  }

  /** Open the next local stream in fl if within peer limits and max-stream-count, returning (updated-flow . new-stream) or nil. */
  export function flowOpenStream(fl: QFlow, client: boolean, bidi: boolean, rxMax: bigint): [QFlow, QStream] | null {
    const n = (al_truthy(bidi) ? qflowNextBidi(fl) : qflowNextUni(fl));
    const lim = (al_truthy(bidi) ? qflowPeerMaxBidi(fl) : qflowPeerMaxUni(fl));
    if (((n < 0n) || (n >= lim) || (n >= maxStreamCount()))) {
      return null;
    } else {
      const sid = al_wrap((al_wrap((n * 4n)) + al_wrap(((al_truthy(client) ? 0n : 1n) + (al_truthy(bidi) ? 0n : 2n)))));
      return cons(
        (
          al_truthy(bidi)
            ? qflowWithNextBidi(fl, al_wrap((n + 1n)))
            : qflowWithNextUni(fl, al_wrap((n + 1n)))
        ),
        newStream(sid, (al_truthy(bidi) ? qflowPeerSdBr(fl) : qflowPeerSdUni(fl)), (al_truthy(bidi) ? rxMax : 0n))
      );
    }
  }

  /** Result of advancing stream and connection receive windows after consuming n bytes (0 = no update). */
  export interface CreditRes {
    readonly st: QStream;
    readonly fl: QFlow;
    readonly smax: bigint;
    readonly cmax: bigint;
  }

  /** Advance stream and connection receive windows after consuming n bytes, returning updated state and new limits. */
  export function flowConsumeCredit(st: QStream, fl: QFlow, w: bigint, cw: bigint, n: bigint): CreditRes {
    const dn = imax(0n, n);
    const read = fxSatAdd(imax(0n, qstreamRxRead(st)), dn);
    const smax = windowEnd(read, w);
    const bump = (
      al_bool((qstreamRxFin(st) < 0n)) &&
      (
        al_bool((fxSatSub(qstreamRxMax(st), read) < imax(1n, al_wrap(al_div(imax(0n, w), 2n))))) &&
        al_bool((smax > qstreamRxMax(st)))
      )
    );
    const st2 = qstreamWithRxMax(qstreamWithRxRead(st, read), (al_truthy(bump) ? smax : qstreamRxMax(st)));
    const tot = fxSatAdd(imax(0n, qflowRxRead(fl)), dn);
    const cmax = windowEnd(tot, cw);
    const cbump = (
      al_bool((fxSatSub(qflowRxMaxData(fl), tot) < imax(1n, al_wrap(al_div(imax(0n, cw), 2n))))) &&
      al_bool((cmax > qflowRxMaxData(fl)))
    );
    const fl2 = qflowWithRxMaxData(qflowWithRxRead(fl, tot), (al_truthy(cbump) ? cmax : qflowRxMaxData(fl)));
    return makeCreditres(st2, fl2, (al_truthy(bump) ? smax : 0n), (al_truthy(cbump) ? cmax : 0n));
  }

}

