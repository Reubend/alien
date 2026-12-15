// [Alien pure view (ts) | 218 fns, 16 structs | 73 effectful]
// effects: spawn=6
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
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

import * as acr_net from "./acr_net";

import * as tls from "./acr_tls";

import * as acr_quic_wire from "./acr_quic_wire";

import * as qc from "./acr_quic_crypto";

import * as qcc from "./acr_quic_cc";

import * as qtx from "./acr_quic_tx";

export namespace acr_quic {
  // export: quicconfig, quicidentity, quicconn, quiclistener, quicstats, qkeys, qhdr, qpacket, qframe, fpadding, fping, fack, fresetstream, fstopsending, fcrypto, fnewtoken, fstream, fmaxdata, fmaxstreamdata, fmaxstreams, fblocked, fnewconnid, fretireconnid, fpathchallenge, fpathresponse, fconnclose, fhandshakedone, qmsg, qreply, qrbool, qrint, qrdata, qrconn, qrinfo, qrpair, qrrpc, make-quicconfig, quicconfig-alpn, quicconfig-drop-every, quicconfig-pub, quicconfig-max-dgram, quicidentity-seed, quicidentity-pub, make-qkeys, qkeys-key, qkeys-iv, qkeys-hp, qhdr-long, qhdr-ptype, qhdr-dcid, qhdr-scid, qhdr-token, qhdr-pnoff, qhdr-end, qpacket-pn, qpacket-payload, make-quicconn, quicconn-pid, quicconn-client, quiclistener-port, quicstats-state, quicstats-cwnd, quicstats-ssthresh, quicstats-bif, quicstats-sent, quicstats-recv, quicstats-lost, quicstats-retx, quicstats-dropped, quicstats-srtt-us, quicstats-peer-code, quicstats-local-code, quicstats-streams, quicstats-dcid, quic-hex, quic-unhex, quic-vlq-len, quic-vlq-encode, quic-vlq-decode, quic-vlq-decode-min, quic-pn-encode-len, quic-pn-decode, quic-encode-frame, quic-encode-frames, quic-decode-frames, quic-parse-header, quic-unprotect, quic-protect-long, quic-protect-short, quic-initial-secrets, quic-derive-keys, quic-derive-aes128-keys, quic-derive-keys-for, quic-new-identity, quic-server-config, quic-client-config, quic-config-with-drop, quic-config-with-windows, quic-config-with-max-datagram, quic-listen, quic-listen-cipher, quic-listen-no-mig, quic-listener-port, quic-listener-conns, quic-accept, quic-accept-async, quic-listener-close, quic-pn-window-add, quic-pn-window-dup, quic-debug-frames, quic-debug-dgrams, quic-debug-acks, quic-debug-mig, quic-debug-ku, quic-debug-abort, quic-connect, quic-connect-cipher, quic-migrate, quic-open-stream, quic-stream-send, quic-stream-send-async, quic-open-send, quic-stream-rpc, quic-set-goaway, quic-stream-recv, quic-stream-reset, quic-stream-abort, quic-accept-stream, quic-accept-stream-async, quic-accept-stream-data-async, quic-close, quic-stats, quic-key-update, quic-key-phase, quic-gso-stats

  /**
   * 1. Wire re-exports: hex, RFC 9000 Section 16 varints & Section 17.1 packet numbers
   * Lowercase hex encoding of a byte string, used by tests and diagnostics.
   */
  export function quicHex(s: string): string {
    return hexLoop(s, al_wrap((al_len(s) - 1n)), null);
  }

  /** Decode a hex string to bytes, or nil for odd length or invalid digits. */
  export function quicUnhex(s: string): string | null {
    return unhex(s);
  }

  /** Minimal encoded size of v in bytes (1, 2, 4 or 8). */
  export function quicVlqLen(v: bigint): bigint {
    return vlqLen(v);
  }

  /** Minimal varint encoding of v, or nil when v is negative or above the fixnum ceiling. */
  export function quicVlqEncode(v: bigint): string | null {
    return vlqEncode(v);
  }

  /** Decode a varint at off as (value . next-offset), or nil when truncated or overflowing. */
  export function quicVlqDecode(s: string, off: bigint): [bigint, bigint] | null {
    return vlqDecode(s, off);
  }

  /** Like quic-vlq-decode but also rejects non-minimal encodings (required for frame types). */
  export function quicVlqDecodeMin(s: string, off: bigint): [bigint, bigint] | null {
    return vlqDecodeMin(s, off);
  }

  /** Bytes needed to encode pn so the peer can recover it given our largest acknowledged packet. */
  export function quicPnEncodeLen(pn: bigint, largestAcked: bigint): bigint {
    return pnEncodeLen(pn, largestAcked);
  }

  /** Recover a full packet number from its truncated nbits encoding (RFC 9000 Appendix A.3). */
  export function quicPnDecode(largest: bigint, truncated: bigint, nbits: bigint): bigint {
    return pnDecode(largest, truncated, nbits);
  }

  /**
   * QUIC frames; FAck ranges are descending (largest . smallest) pairs, FBlocked kind is the
   * wire type 0x14..0x17 (DATA_BLOCKED, STREAM_DATA_BLOCKED, STREAMS_BLOCKED bidi/uni).
   */
  export type QFrame = { tag: "FPadding"; n: bigint } | { tag: "FPing" } | { tag: "FAck"; delay: bigint; ranges: readonly [bigint, bigint][] } | { tag: "FResetStream"; sid: bigint; code: bigint; final: bigint } | { tag: "FStopSending"; sid: bigint; code: bigint } | { tag: "FCrypto"; off: bigint; data: string } | { tag: "FNewToken"; token: string } | { tag: "FStream"; sid: bigint; off: bigint; data: string; fin: boolean } | { tag: "FMaxData"; limit: bigint } | { tag: "FMaxStreamData"; sid: bigint; limit: bigint } | { tag: "FMaxStreams"; bidi: boolean; limit: bigint } | { tag: "FBlocked"; kind: bigint; sid: bigint; limit: bigint } | { tag: "FNewConnId"; seq: bigint; retire: bigint; cid: string; token: string } | { tag: "FRetireConnId"; seq: bigint } | { tag: "FPathChallenge"; data: string } | { tag: "FPathResponse"; data: string } | { tag: "FConnClose"; app: boolean; code: bigint; ftype: bigint; reason: string } | { tag: "FHandshakeDone" };
  export function FPadding(n: bigint): QFrame { return { tag: "FPadding", n }; }
  export function FPing(): QFrame { return { tag: "FPing" }; }
  export function FAck(delay: bigint, ranges: readonly [bigint, bigint][]): QFrame { return { tag: "FAck", delay, ranges }; }
  export function FResetStream(sid: bigint, code: bigint, final: bigint): QFrame { return { tag: "FResetStream", sid, code, final }; }
  export function FStopSending(sid: bigint, code: bigint): QFrame { return { tag: "FStopSending", sid, code }; }
  export function FCrypto(off: bigint, data: string): QFrame { return { tag: "FCrypto", off, data }; }
  export function FNewToken(token: string): QFrame { return { tag: "FNewToken", token }; }
  export function FStream(sid: bigint, off: bigint, data: string, fin: boolean): QFrame { return { tag: "FStream", sid, off, data, fin }; }
  export function FMaxData(limit: bigint): QFrame { return { tag: "FMaxData", limit }; }
  export function FMaxStreamData(sid: bigint, limit: bigint): QFrame { return { tag: "FMaxStreamData", sid, limit }; }
  export function FMaxStreams(bidi: boolean, limit: bigint): QFrame { return { tag: "FMaxStreams", bidi, limit }; }
  export function FBlocked(kind: bigint, sid: bigint, limit: bigint): QFrame { return { tag: "FBlocked", kind, sid, limit }; }
  export function FNewConnId(seq: bigint, retire: bigint, cid: string, token: string): QFrame { return { tag: "FNewConnId", seq, retire, cid, token }; }
  export function FRetireConnId(seq: bigint): QFrame { return { tag: "FRetireConnId", seq }; }
  export function FPathChallenge(data: string): QFrame { return { tag: "FPathChallenge", data }; }
  export function FPathResponse(data: string): QFrame { return { tag: "FPathResponse", data }; }
  export function FConnClose(app: boolean, code: bigint, ftype: bigint, reason: string): QFrame { return { tag: "FConnClose", app, code, ftype, reason }; }
  export function FHandshakeDone(): QFrame { return { tag: "FHandshakeDone" }; }

  /** STREAM frame header (type with OFF/LEN/FIN bits, stream id, optional offset, explicit length). */
  // local
  function streamHdr(sid: bigint, off: bigint, n: bigint, fin: boolean): string {
    return (b1((10n | (((off > 0n) ? 4n : 0n) | (al_truthy(fin) ? 1n : 0n)))) + vlq(sid) + ((off > 0n) ? vlq(off) : "") + vlq(n));
  }

  /** Wire encoding of one frame; STREAM frames always carry an explicit length. */
  export function quicEncodeFrame(f: QFrame): string {
    const __xar_m = f;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FPadding")) {
      const n = __xar_m.n;
      return zeros(n);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FPing")) {
      return b1(1n);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FAck")) {
      const delay = __xar_m.delay;
      const rs = __xar_m.ranges;
      return encAck(delay, rs);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FResetStream")) {
      const sid = __xar_m.sid;
      const code = __xar_m.code;
      const fin = __xar_m.final;
      return (b1(4n) + vlq(sid) + vlq(code) + vlq(fin));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FStopSending")) {
      const sid = __xar_m.sid;
      const code = __xar_m.code;
      return (b1(5n) + vlq(sid) + vlq(code));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FCrypto")) {
      const off = __xar_m.off;
      const d = __xar_m.data;
      return (b1(6n) + vlq(off) + vlq(al_len(d)) + d);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FNewToken")) {
      const tk = __xar_m.token;
      return (b1(7n) + vlq(al_len(tk)) + tk);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FStream")) {
      const sid = __xar_m.sid;
      const off = __xar_m.off;
      const d = __xar_m.data;
      const fin = __xar_m.fin;
      return (streamHdr(sid, off, al_len(d), fin) + d);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FMaxData")) {
      const n = __xar_m.limit;
      return (b1(16n) + vlq(n));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FMaxStreamData")) {
      const sid = __xar_m.sid;
      const n = __xar_m.limit;
      return (b1(17n) + vlq(sid) + vlq(n));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FMaxStreams")) {
      const bidi = __xar_m.bidi;
      const n = __xar_m.limit;
      return (b1((al_truthy(bidi) ? 18n : 19n)) + vlq(n));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FBlocked")) {
      const kind = __xar_m.kind;
      const sid = __xar_m.sid;
      const n = __xar_m.limit;
      if ((kind === 21n)) {
        return (b1(21n) + vlq(sid) + vlq(n));
      } else {
        return (b1(kind) + vlq(n));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FNewConnId")) {
      const seq = __xar_m.seq;
      const ret = __xar_m.retire;
      const cid = __xar_m.cid;
      const tok = __xar_m.token;
      return (b1(24n) + vlq(seq) + vlq(ret) + b1(al_len(cid)) + cid + tok);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FRetireConnId")) {
      const seq = __xar_m.seq;
      return (b1(25n) + vlq(seq));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FPathChallenge")) {
      const d = __xar_m.data;
      return (b1(26n) + d);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FPathResponse")) {
      const d = __xar_m.data;
      return (b1(27n) + d);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FConnClose")) {
      const app = __xar_m.app;
      const code = __xar_m.code;
      const ft = __xar_m.ftype;
      const reason = __xar_m.reason;
      return (b1((al_truthy(app) ? 29n : 28n)) + vlq(code) + (al_truthy(app) ? "" : vlq(ft)) + vlq(al_len(reason)) + reason);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FHandshakeDone")) {
      return b1(30n);
    }
    return null;
  }

  /** Encode frames into chunks, preserving order; STREAM payloads join the final concat uncopied. */
  // local
  function encFramesLoop(fs: readonly QFrame[], acc: readonly string[]): string {
    if ((fs === null)) {
      return bytesConcat(reverse(acc));
    } else {
      return encFramesLoop(tail(fs), (() => {
        const __xar_m = head(fs);
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FStream")) {
          const sid = __xar_m.sid;
          const off = __xar_m.off;
          const d = __xar_m.data;
          const fin = __xar_m.fin;
          return cons(d, cons(streamHdr(sid, off, al_len(d), fin), acc));
        }
        const f = __xar_m;
        return cons(quicEncodeFrame(f), acc);
      })());
    }
  }

  /** Concatenated wire encoding of a frame list (fast path for single-frame packets). */
  export function quicEncodeFrames(fs: readonly QFrame[]): string {
    if ((fs === null)) {
      return "";
    } else if ((tail(fs) === null)) {
      return quicEncodeFrame(head(fs));
    } else {
      return encFramesLoop(fs, null);
    }
  }

  /** Decode an ACK frame body (ECN counts are parsed and discarded for type 0x03). */
  // local
  function decAck(s: string, p: bigint, end: bigint, ecn: boolean): [QFrame, bigint] | null {
    const r = decAckRaw(s, p, end, ecn);
    if ((r === null)) {
      return null;
    } else {
      return cons(FAck(head(head(r)), tail(head(r))), tail(r));
    }
  }

  /** Decode a STREAM frame body using the OFF/LEN/FIN bits of its type byte. */
  // local
  function decStream(s: string, p: bigint, end: bigint, ft: bigint): [QFrame, bigint] | null {
    const r = decStreamRaw(s, p, end, ft);
    if ((r === null)) {
      return null;
    } else {
      return cons(
        FStream(head(head(head(r))), tail(head(head(r))), head(tail(head(r))), tail(tail(head(r)))),
        tail(r)
      );
    }
  }

  /** Decode a CONNECTION_CLOSE body (transport 0x1c carries the offending frame type). */
  // local
  function decClose(s: string, p: bigint, end: bigint, app: boolean): [QFrame, bigint] | null {
    const r = decCloseRaw(s, p, end, app);
    if ((r === null)) {
      return null;
    } else {
      return cons(FConnClose(app, head(head(head(r))), tail(head(head(r))), tail(head(r))), tail(r));
    }
  }

  /** Decode a frame whose body is n varints, building it with mk. */
  // local
  function decInts(s: string, p: bigint, end: bigint, n: bigint, mk: ((a0: readonly bigint[]) => QFrame)): [QFrame, bigint] | null {
    const r = vlqs(s, p, end, n, null);
    if ((r === null)) {
      return null;
    } else {
      return cons(mk(head(r)), tail(r));
    }
  }

  /** Decode the body of a non-PADDING frame of wire type ft starting at p. */
  // local
  function decFrame(s: string, p: bigint, end: bigint, ft: bigint): [QFrame, bigint] | null {
    if ((ft === 1n)) {
      return cons(FPing(), p);
    } else if (((ft === 2n) || (ft === 3n))) {
      return decAck(s, p, end, al_bool((ft === 3n)));
    } else if ((ft === 4n)) {
      return decInts(s, p, end, 3n, ((v: readonly bigint[]): QFrame => {
        return FResetStream(nth(0n, v), nth(1n, v), nth(2n, v));
      }));
    } else if ((ft === 5n)) {
      return decInts(s, p, end, 2n, ((v: readonly bigint[]): QFrame => {
        return FStopSending(nth(0n, v), nth(1n, v));
      }));
    } else if ((ft === 6n)) {
      if ((!(al_truthy(vlqOk(s, p, end))))) {
        return null;
      } else {
        const rs = decLenbytes(s, al_wrap((p + vlqSizeAt(s, p))), end);
        if (((rs === null) || (vlqAt(s, p) > al_wrap((vlqCeiling() - al_len(head(rs))))))) {
          return null;
        } else {
          return cons(FCrypto(vlqAt(s, p), head(rs)), tail(rs));
        }
      }
    } else if ((ft === 7n)) {
      const rs = decLenbytes(s, p, end);
      if (((rs === null) || (al_len(head(rs)) === 0n))) {
        return null;
      } else {
        return cons(FNewToken(head(rs)), tail(rs));
      }
    } else if (((ft >= 8n) && (ft <= 15n))) {
      return decStream(s, p, end, ft);
    } else if ((ft === 16n)) {
      return decInts(s, p, end, 1n, ((v: readonly bigint[]): QFrame => {
        return FMaxData(nth(0n, v));
      }));
    } else if ((ft === 17n)) {
      return decInts(s, p, end, 2n, ((v: readonly bigint[]): QFrame => {
        return FMaxStreamData(nth(0n, v), nth(1n, v));
      }));
    } else if (((ft === 18n) || (ft === 19n))) {
      const r = streamCountAt(s, p, end);
      if ((r === null)) {
        return null;
      } else {
        return cons(FMaxStreams(al_bool((ft === 18n)), head(r)), tail(r));
      }
    } else if ((ft === 21n)) {
      return decInts(s, p, end, 2n, ((v: readonly bigint[]): QFrame => {
        return FBlocked(21n, nth(0n, v), nth(1n, v));
      }));
    } else if ((ft === 20n)) {
      return decInts(s, p, end, 1n, ((v: readonly bigint[]): QFrame => {
        return FBlocked(20n, 0n, nth(0n, v));
      }));
    } else if (((ft === 22n) || (ft === 23n))) {
      const r = streamCountAt(s, p, end);
      if ((r === null)) {
        return null;
      } else {
        return cons(FBlocked(ft, 0n, head(r)), tail(r));
      }
    } else if ((ft === 24n)) {
      const r = decNewCidRaw(s, p, end);
      if ((r === null)) {
        return null;
      } else {
        return cons(
          FNewConnId(head(head(r)), tail(head(r)), head(head(tail(r))), tail(head(tail(r)))),
          tail(tail(r))
        );
      }
    } else if ((ft === 25n)) {
      if ((!(al_truthy(vlqOk(s, p, end))))) {
        return null;
      } else {
        return cons(FRetireConnId(vlqAt(s, p)), al_wrap((p + vlqSizeAt(s, p))));
      }
    } else if (((ft === 26n) || (ft === 27n))) {
      if ((al_wrap((p + 8n)) > end)) {
        return null;
      } else {
        return cons(
          (
            (ft === 26n)
              ? FPathChallenge(al_sub(s, p, al_wrap((p + 8n))))
              : FPathResponse(al_sub(s, p, al_wrap((p + 8n))))
          ),
          al_wrap((p + 8n))
        );
      }
    } else if (((ft === 28n) || (ft === 29n))) {
      return decClose(s, p, end, al_bool((ft === 29n)));
    } else if ((ft === 30n)) {
      return cons(FHandshakeDone(), p);
    } else {
      return null;
    }
  }

  /** Decode frames until end; frame types must be minimally encoded and fully present. */
  // local
  function decFramesLoop(s: string, off: bigint, end: bigint, acc: readonly QFrame[]): readonly QFrame[] | null {
    if ((off >= end)) {
      return reverse(acc);
    } else if ((!(al_truthy(vlqOk(s, off, end))))) {
      return null;
    } else {
      const ft = vlqAt(s, off);
      const sz = vlqSizeAt(s, off);
      if ((!(sz === quicVlqLen(ft)))) {
        return null;
      } else if ((ft === 0n)) {
        const stop = zeroRun(s, off, end);
        return decFramesLoop(s, stop, end, cons(FPadding(al_wrap((stop - off))), acc));
      } else {
        const r = decFrame(s, al_wrap((off + sz)), end, ft);
        if ((r === null)) {
          return null;
        } else {
          return decFramesLoop(s, tail(r), end, cons(head(r), acc));
        }
      }
    }
  }

  /** Decode a packet payload into frames, or nil when empty or malformed (FRAME_ENCODING_ERROR). */
  export function quicDecodeFrames(payload: string): readonly QFrame[] | null {
    if ((al_len(payload) === 0n)) {
      return null;
    } else {
      return decFramesLoop(payload, 0n, al_len(payload), null);
    }
  }

  /** True when a frame obliges the peer to acknowledge its packet. */
  // local
  function frameEliciting(f: QFrame): boolean {
    const __xar_m = f;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FPadding")) {
      return null;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FAck")) {
      return null;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FConnClose")) {
      return null;
    }
    return true;
  }

  /** True when any frame in fs is ack-eliciting. */
  // local
  function framesEliciting(fs: readonly QFrame[]): boolean {
    if ((fs === null)) {
      return null;
    } else if (al_truthy(frameEliciting(head(fs)))) {
      return true;
    } else {
      return framesEliciting(tail(fs));
    }
  }

  /** Packet protection material for one direction of one packet number space ("" key = absent). */
  export interface QKeys {
    readonly key: string;
    readonly iv: string;
    readonly hp: string;
  }

  /** Parsed but still protected packet header; pnoff and end are offsets into the packet bytes. */
  export interface QHdr {
    readonly long: boolean;
    readonly ptype: bigint;
    readonly dcid: string;
    readonly scid: string;
    readonly token: string;
    readonly pnoff: bigint;
    readonly end: bigint;
  }

  /** Successfully authenticated packet: full packet number, plaintext payload, unmasked first byte. */
  export interface QPacket {
    readonly pn: bigint;
    readonly payload: string;
    readonly first: bigint;
  }

  /** Absent key material for spaces whose keys are not yet derived or already discarded. */
  // local
  function noKeys(): QKeys {
    return makeQkeys("", "", "");
  }

  /** True when the keys can protect packets (16 B AES-128-GCM or 32 B ChaCha20-Poly1305). */
  // local
  function keysOk(k: QKeys): boolean {
    return (al_bool((al_len(qkeysKey(k)) === 16n)) || al_bool((al_len(qkeysKey(k)) === 32n)));
  }

  /** Derive ChaCha20-Poly1305 packet keys from a traffic secret with the RFC 9001 labels. */
  export function quicDeriveKeys(secret: string): QKeys {
    return quicDeriveKeysFor(qc.cipherChacha20Poly1305(), secret);
  }

  /** Derive RFC 9001 AES-128-GCM packet keys (16-byte key/hp, 12-byte iv) for Initial and TLS_AES_128_GCM_SHA256. */
  export function quicDeriveAes128Keys(secret: string): QKeys {
    return quicDeriveKeysFor(qc.cipherAes128Gcm(), secret);
  }

  /** Derive packet keys matching the negotiated TLS 1.3 cipher suite (0x1301 AES-128-GCM or 0x1303 ChaCha20). */
  export function quicDeriveKeysFor(cipher: bigint, secret: string): QKeys {
    const ks = qc.quicPacketKeys(cipher, secret);
    return makeQkeys(nth(0n, ks), nth(1n, ks), nth(2n, ks));
  }

  /** RFC 9001 Section 5.2 Initial secrets (client . server) for the client's original DCID. */
  export function quicInitialSecrets(odcid: string): [string, string] {
    return qtx.initialSecretsRaw(odcid);
  }

  /** Build a protected 1-RTT short header packet (spin and key phase bits zero). */
  export function quicProtectShort(dcid: string, pn: bigint, largestAcked: bigint, payload: string, k: QKeys): string {
    return qc.protectShortRaw(dcid, pn, largestAcked, payload, qkeysKey(k), qkeysIv(k), qkeysHp(k));
  }

  /** Build a protected long header packet; ptype 0 is Initial (with token) and 2 is Handshake. */
  export function quicProtectLong(ptype: bigint, dcid: string, scid: string, token: string, pn: bigint, largestAcked: bigint, payload: string, k: QKeys): string {
    return qc.protectLongRaw(
      ptype,
      dcid,
      scid,
      token,
      pn,
      largestAcked,
      payload,
      qkeysKey(k),
      qkeysIv(k),
      qkeysHp(k)
    );
  }

  /**
   * Parse the invariant and version 1 header fields of the first packet in s; short headers use
   * short-dcid-len. Returns nil for malformed, Retry, 0-RTT-less version mismatches and truncation.
   */
  export function quicParseHeader(s: string, shortDcidLen: bigint): QHdr | null {
    const r = parseHdrRaw(s, shortDcidLen);
    if ((r === null)) {
      return null;
    } else {
      return makeQhdr(
        hdrrawLong(r),
        hdrrawPtype(r),
        hdrrawDcid(r),
        hdrrawScid(r),
        hdrrawToken(r),
        hdrrawPnoff(r),
        hdrrawEnd(r)
      );
    }
  }

  /**
   * Remove header protection and authenticate the packet; nil on any failure, including nonzero
   * reserved bits after unmasking and a short header Key Phase of 1 (key updates are not implemented).
   */
  export function quicUnprotect(pkt: string, h: QHdr, k: QKeys, largest: bigint): QPacket | null {
    const r = qc.unprotectRaw(
      pkt,
      qhdrPnoff(h),
      qhdrEnd(h),
      qhdrLong(h),
      qkeysKey(k),
      qkeysIv(k),
      qkeysHp(k),
      largest
    );
    if ((r === null)) {
      return null;
    } else {
      return makeQpacket(head(r), head(tail(r)), tail(tail(r)));
    }
  }

  /** Header protection removal and AEAD authentication under negotiated suite cs, leaving reserved bits to the caller. */
  // local
  function unprotectAny(cs: bigint, pkt: string, h: QHdr, k: QKeys, largest: bigint): QPacket | null {
    const r = qc.unprotectRawAnyFor(
      cs,
      pkt,
      qhdrPnoff(h),
      qhdrEnd(h),
      qhdrLong(h),
      qkeysKey(k),
      qkeysIv(k),
      qkeysHp(k),
      largest
    );
    if ((r === null)) {
      return null;
    } else {
      return makeQpacket(head(r), head(tail(r)), tail(tail(r)));
    }
  }

  /**
   * Endpoint configuration: Ed25519 seed (server), server public key (server) or pinned key (client,
   * "" accepts any key that proves possession), ALPN, simulated loss, idle timeout, flow control
   * windows and peer stream limit (high bits 30..40 of max-streams store optional max-dgram 1200..1452).
   */
  export interface QuicConfig {
    readonly seed: string;
    readonly pub: string;
    readonly alpn: string;
    readonly dropEvery: bigint;
    readonly idleMs: bigint;
    readonly maxData: bigint;
    readonly maxStreamData: bigint;
    readonly maxStreams: bigint;
  }

  /** Unpacked peer stream limit from QuicConfig, clamped safely below 2^30 (0..1073741823). */
  // local
  function cfgMaxStreams(c: QuicConfig): bigint {
    const v = quicconfigMaxStreams(c);
    if ((v >= 0n)) {
      return imin(1073741823n, v);
    } else if (((v <= -1288490188800n) && (v >= -1560146870271n))) {
      return (al_wrap((0n - v)) & 1073741823n);
    } else {
      return 0n;
    }
  }

  /** Configured maximum 1-RTT UDP datagram size (1200..1452 bytes; defaults to RFC 9000 Section 14 safe 1200). */
  export function quicconfigMaxDgram(c: QuicConfig): bigint {
    const v = quicconfigMaxStreams(c);
    if (((v <= -1288490188800n) && (v >= -1560146870271n))) {
      return (al_wrap((0n - v)) >> 30n);
    } else {
      return 1200n;
    }
  }

  /** Server Ed25519 identity: 32-byte private seed and raw public key. */
  export interface QuicIdentity {
    readonly seed: string;
    readonly pub: string;
  }

  /**
   * Snapshot of connection state: state 0 handshake, 1 established, 2 closing, 3 draining/closed;
   * close codes are -1 until a CONNECTION_CLOSE is received (peer) or sent (local).
   */
  export interface QuicStats {
    readonly state: bigint;
    readonly cwnd: bigint;
    readonly ssthresh: bigint;
    readonly bif: bigint;
    readonly sent: bigint;
    readonly recv: bigint;
    readonly lost: bigint;
    readonly retx: bigint;
    readonly dropped: bigint;
    readonly srttUs: bigint;
    readonly peerCode: bigint;
    readonly localCode: bigint;
    readonly streams: bigint;
    readonly dcid: string;
  }

  /** Mailbox protocol of the QUIC endpoint (listener) and connection actors. */
  export type QMsg = { _tag: "QDgram"; data: string; ip: string; port: bigint } | { _tag: "QDgrams"; items: readonly [string, [string, readonly bigint[]]][] } | { _tag: "QOpen"; reply: Pid<QReply>; tag: bigint; bidi: boolean } | { _tag: "QSend"; reply: Pid<QReply>; tag: bigint; sid: bigint; data: string; fin: boolean } | { _tag: "QSendAsync"; sid: bigint; data: string; fin: boolean } | { _tag: "QSendPart"; sid: bigint; data: string } | { _tag: "QOpenSend"; reply: Pid<QReply>; tag: bigint; bidi: boolean; data: string; fin: boolean } | { _tag: "QOpenBuf"; reply: Pid<QReply>; tag: bigint; data: string } | { _tag: "QSendRecv"; reply: Pid<QReply>; tag: bigint; sid: bigint; data: string; tmo: bigint } | { _tag: "QOpenSendRecv"; reply: Pid<QReply>; tag: bigint; data: string; tmo: bigint } | { _tag: "QSetGoaway"; reply: Pid<QReply>; tag: bigint; id: bigint } | { _tag: "QRecv"; reply: Pid<QReply>; tag: bigint; sid: bigint; tmo: bigint } | { _tag: "QReset"; reply: Pid<QReply>; tag: bigint; sid: bigint; code: bigint } | { _tag: "QAbort"; sid: bigint; code: bigint } | { _tag: "QAcceptStream"; reply: Pid<QReply>; tag: bigint; tmo: bigint } | { _tag: "QAcceptStreamData"; reply: Pid<QReply>; tag: bigint; tmo: bigint } | { _tag: "QWaitReady"; reply: Pid<QReply>; tag: bigint; tmo: bigint } | { _tag: "QClose"; reply: Pid<QReply>; tag: bigint; code: bigint; reason: string } | { _tag: "QMigrate"; reply: Pid<QReply>; tag: bigint } | { _tag: "QKeyUpdate"; reply: Pid<QReply>; tag: bigint } | { _tag: "QKuInfo"; reply: Pid<QReply>; tag: bigint } | { _tag: "QGsoInfo"; reply: Pid<QReply>; tag: bigint } | { _tag: "QInfo"; reply: Pid<QReply>; tag: bigint } | { _tag: "QConnUp"; conn: Pid<QMsg> } | { _tag: "QConnDown"; cids: readonly string[] } | { _tag: "QRegCids"; conn: Pid<QMsg>; cids: readonly string[] } | { _tag: "QAccept"; reply: Pid<QReply>; tag: bigint; tmo: bigint } | { _tag: "QStop"; reply: Pid<QReply>; tag: bigint };
  export function QDgram(data: string, ip: string, port: bigint): QMsg { return { _tag: "QDgram", data, ip, port }; }
  export function QDgrams(items: readonly [string, [string, readonly bigint[]]][]): QMsg { return { _tag: "QDgrams", items }; }
  export function QOpen(reply: Pid<QReply>, tag: bigint, bidi: boolean): QMsg { return { _tag: "QOpen", reply, tag, bidi }; }
  export function QSend(reply: Pid<QReply>, tag: bigint, sid: bigint, data: string, fin: boolean): QMsg { return { _tag: "QSend", reply, tag, sid, data, fin }; }
  export function QSendAsync(sid: bigint, data: string, fin: boolean): QMsg { return { _tag: "QSendAsync", sid, data, fin }; }
  export function QSendPart(sid: bigint, data: string): QMsg { return { _tag: "QSendPart", sid, data }; }
  export function QOpenSend(reply: Pid<QReply>, tag: bigint, bidi: boolean, data: string, fin: boolean): QMsg { return { _tag: "QOpenSend", reply, tag, bidi, data, fin }; }
  export function QOpenBuf(reply: Pid<QReply>, tag: bigint, data: string): QMsg { return { _tag: "QOpenBuf", reply, tag, data }; }
  export function QSendRecv(reply: Pid<QReply>, tag: bigint, sid: bigint, data: string, tmo: bigint): QMsg { return { _tag: "QSendRecv", reply, tag, sid, data, tmo }; }
  export function QOpenSendRecv(reply: Pid<QReply>, tag: bigint, data: string, tmo: bigint): QMsg { return { _tag: "QOpenSendRecv", reply, tag, data, tmo }; }
  export function QSetGoaway(reply: Pid<QReply>, tag: bigint, id: bigint): QMsg { return { _tag: "QSetGoaway", reply, tag, id }; }
  export function QRecv(reply: Pid<QReply>, tag: bigint, sid: bigint, tmo: bigint): QMsg { return { _tag: "QRecv", reply, tag, sid, tmo }; }
  export function QReset(reply: Pid<QReply>, tag: bigint, sid: bigint, code: bigint): QMsg { return { _tag: "QReset", reply, tag, sid, code }; }
  export function QAbort(sid: bigint, code: bigint): QMsg { return { _tag: "QAbort", sid, code }; }
  export function QAcceptStream(reply: Pid<QReply>, tag: bigint, tmo: bigint): QMsg { return { _tag: "QAcceptStream", reply, tag, tmo }; }
  export function QAcceptStreamData(reply: Pid<QReply>, tag: bigint, tmo: bigint): QMsg { return { _tag: "QAcceptStreamData", reply, tag, tmo }; }
  export function QWaitReady(reply: Pid<QReply>, tag: bigint, tmo: bigint): QMsg { return { _tag: "QWaitReady", reply, tag, tmo }; }
  export function QClose(reply: Pid<QReply>, tag: bigint, code: bigint, reason: string): QMsg { return { _tag: "QClose", reply, tag, code, reason }; }
  export function QMigrate(reply: Pid<QReply>, tag: bigint): QMsg { return { _tag: "QMigrate", reply, tag }; }
  export function QKeyUpdate(reply: Pid<QReply>, tag: bigint): QMsg { return { _tag: "QKeyUpdate", reply, tag }; }
  export function QKuInfo(reply: Pid<QReply>, tag: bigint): QMsg { return { _tag: "QKuInfo", reply, tag }; }
  export function QGsoInfo(reply: Pid<QReply>, tag: bigint): QMsg { return { _tag: "QGsoInfo", reply, tag }; }
  export function QInfo(reply: Pid<QReply>, tag: bigint): QMsg { return { _tag: "QInfo", reply, tag }; }
  export function QConnUp(conn: Pid<QMsg>): QMsg { return { _tag: "QConnUp", conn }; }
  export function QConnDown(cids: readonly string[]): QMsg { return { _tag: "QConnDown", cids }; }
  export function QRegCids(conn: Pid<QMsg>, cids: readonly string[]): QMsg { return { _tag: "QRegCids", conn, cids }; }
  export function QAccept(reply: Pid<QReply>, tag: bigint, tmo: bigint): QMsg { return { _tag: "QAccept", reply, tag, tmo }; }
  export function QStop(reply: Pid<QReply>, tag: bigint): QMsg { return { _tag: "QStop", reply, tag }; }

  /**
   * Replies to API callers, correlated by the caller's tag. QRData: ok nil means error/reset/closed,
   * ok t with empty data and fin nil means the receive timed out.
   */
  export type QReply = { _tag: "QRBool"; tag: bigint; ok: boolean } | { _tag: "QRInt"; tag: bigint; v: bigint } | { _tag: "QRData"; tag: bigint; data: string; fin: boolean; ok: boolean } | { _tag: "QRConn"; tag: bigint; conn: Pid<QMsg> | null } | { _tag: "QRInfo"; tag: bigint; info: QuicStats } | { _tag: "QRPair"; tag: bigint; a: bigint; b: bigint } | { _tag: "QRRpc"; tag: bigint; sid: bigint; data: string; fin: boolean; ok: boolean };
  export function QRBool(tag: bigint, ok: boolean): QReply { return { _tag: "QRBool", tag, ok }; }
  export function QRInt(tag: bigint, v: bigint): QReply { return { _tag: "QRInt", tag, v }; }
  export function QRData(tag: bigint, data: string, fin: boolean, ok: boolean): QReply { return { _tag: "QRData", tag, data, fin, ok }; }
  export function QRConn(tag: bigint, conn: Pid<QMsg> | null): QReply { return { _tag: "QRConn", tag, conn }; }
  export function QRInfo(tag: bigint, info: QuicStats): QReply { return { _tag: "QRInfo", tag, info }; }
  export function QRPair(tag: bigint, a: bigint, b: bigint): QReply { return { _tag: "QRPair", tag, a, b }; }
  export function QRRpc(tag: bigint, sid: bigint, data: string, fin: boolean, ok: boolean): QReply { return { _tag: "QRRpc", tag, sid, data, fin, ok }; }

  /** Handle to a QUIC connection actor. */
  export interface QuicConn {
    readonly pid: Pid<QMsg>;
    readonly client: boolean;
  }

  /** Handle to a QUIC listener (endpoint actor, bound port and UDP socket handle). */
  export interface QuicListener {
    readonly pid: Pid<QMsg>;
    readonly port: bigint;
    readonly fd: bigint;
  }

  /** Create a fresh server identity from the kernel CSPRNG. */
  /** @caps !fs-ro */
  export function quicNewIdentity(): QuicIdentity {
    const cert = tls.acrTlsSelfSignedCert();
    const pub = tls.acrTlsCertPubkey(head(cert));
    if ((pub === null)) {
      throw new Error("acr_quic: identity generation failed");
    } else {
      return makeQuicidentity(tail(cert), pub);
    }
  }

  /** Server configuration with defaults (30 s idle, 1 MiB connection / 256 KiB stream windows). */
  export function quicServerConfig(id: QuicIdentity, alpn: string): QuicConfig {
    return makeQuicconfig(quicidentitySeed(id), quicidentityPub(id), alpn, 0n, 30000n, 1048576n, 262144n, 100n);
  }

  /** Client configuration pinning the server Ed25519 key (pin "" accepts any authenticated key). */
  export function quicClientConfig(pin: string, alpn: string): QuicConfig {
    return makeQuicconfig("", pin, alpn, 0n, 30000n, 1048576n, 262144n, 100n);
  }

  /** Enable deterministic simulated loss of every nth outbound 1-RTT ack-eliciting packet. */
  export function quicConfigWithDrop(c: QuicConfig, n: bigint): QuicConfig {
    return quicconfigWithDropEvery(c, n);
  }

  /** Override the advertised connection and per-stream receive windows. */
  export function quicConfigWithWindows(c: QuicConfig, maxData: bigint, maxStreamData: bigint): QuicConfig {
    return quicconfigWithMaxStreamData(quicconfigWithMaxData(c, maxData), maxStreamData);
  }

  /** Opt into a larger validated 1-RTT datagram size (clamped to 1200..1452 bytes). */
  export function quicConfigWithMaxDatagram(c: QuicConfig, n: bigint): QuicConfig {
    return quicconfigWithMaxStreams(
      c,
      al_wrap((0n - (cfgMaxStreams(c) | al_wrap((imax(1200n, imin(1452n, n)) << 30n)))))
    );
  }

  /**
   * One packet number space: numbering, received ranges and replay floor, sent packets, queued frames, CRYPTO
   * stream state (reassembly chunks, contiguous offset, unparsed handshake bytes) and keys.
   */
  export interface QSpace {
    readonly nextPn: bigint;
    readonly largestRx: bigint;
    readonly rxRanges: readonly [bigint, bigint][];
    readonly rxFloor: bigint;
    readonly ackPending: boolean;
    readonly largestAcked: bigint;
    readonly sent: Senttree<QFrame>;
    readonly pending: readonly QFrame[];
    readonly cryptoTx: bigint;
    readonly cryptoRx: Chunktree;
    readonly cryptoRxOff: bigint;
    readonly cryptoBuf: string;
    readonly tx: QKeys;
    readonly rx: QKeys;
  }

  /** A blocked API call waiting for data (rpc t sends QRRpc with sid), a peer stream or handshake completion. */
  export interface QPend {
    readonly reply: Pid<QReply>;
    readonly tag: bigint;
    readonly sid: bigint;
    readonly deadline: bigint;
    readonly rpc: boolean;
  }

  /**
   * Complete connection actor state; born, rx-bytes, tx-bytes and validated drive the server
   * handshake timeout and the RFC 9000 Section 8.1 anti-amplification limit, and path-resps counts
   * queued PATH_RESPONSE frames so a PATH_CHALLENGE flood cannot grow the send queue.
   */
  export interface QConn {
    readonly client: boolean;
    readonly fd: bigint;
    readonly ip: string;
    readonly port: bigint;
    readonly dcid: string;
    readonly scid: string;
    readonly odcid: string;
    readonly cfg: QuicConfig;
    readonly state: bigint;
    readonly sp0: QSpace;
    readonly sp1: QSpace;
    readonly sp2: QSpace;
    readonly streams: ReadonlyMap<bigint, Qstream>;
    readonly sendq: readonly bigint[];
    readonly newStreams: readonly bigint[];
    readonly flow: Qflow;
    readonly cc: Qcong;
    readonly cnt: Qcnt;
    readonly hs: Qhs;
    readonly reads: readonly QPend[];
    readonly accepts: readonly QPend[];
    readonly readys: readonly QPend[];
    readonly endpoint: Pid<QMsg> | null;
    readonly early: readonly string[];
    readonly lastRx: bigint;
    readonly errCode: bigint;
    readonly errReason: string;
    readonly peerCode: bigint;
    readonly localCode: bigint;
    readonly closeReq: QPend | null;
    readonly closeCode: bigint;
    readonly closeReason: string;
    readonly closeDgram: string;
    readonly closeResends: bigint;
    readonly closeDue: boolean;
    readonly linger: bigint;
    readonly discard: bigint;
    readonly announced: boolean;
    readonly born: bigint;
    readonly rxBytes: bigint;
    readonly txBytes: bigint;
    readonly validated: boolean;
    readonly pathResps: bigint;
    readonly path: qcc.Qpath;
    readonly cids: qcc.Qcids;
    readonly rd: Pid<QMsg> | null;
    readonly ku: qtx.Qslotku;
    readonly kuPrevExp: bigint;
    readonly gso: qtx.Qgso;
    readonly appGoaway: bigint;
  }

  /** True when space i has active send keys (1-RTT reads live SecretSlots from qconn-ku). */
  // local
  function spaceTxOk(c: QConn, i: bigint): boolean {
    if ((i === 2n)) {
      return qtx.skuLiveP(qconnKu(c));
    } else {
      return keysOk(qspaceTx(cspace(c, i)));
    }
  }

  /** Fresh packet number space with the given keys. */
  // local
  function newSpace(tx: QKeys, rx: QKeys): QSpace {
    return makeQspace(0n, -1n, null, 0n, null, -1n, sntip(), null, 0n, cktip(), 0n, "", tx, rx);
  }

  /** Build connection state; RFC 9001 Initial keys (AES-128-GCM) come from the client's original DCID. */
  // local
  function newConn(client: boolean, fd: bigint, ip: string, port: bigint, dcid: string, scid: string, odcid: string, cfg: QuicConfig, seed: string, now: bigint, endpoint: Pid<QMsg> | null, cipherPref: bigint, noMig: boolean, rd: Pid<QMsg> | null): QConn {
    const secs = quicInitialSecrets(odcid);
    const ck = quicDeriveAes128Keys(secs[0]);
    const sk = quicDeriveAes128Keys(secs[1]);
    const priv = seedBytes(seed, "x25519");
    const ms = cfgMaxStreams(cfg);
    const flow = makeQflow(
      0n,
      0n,
      quicconfigMaxData(cfg),
      0n,
      0n,
      0n,
      0n,
      0n,
      0n,
      0n,
      0n,
      0n,
      0n,
      0n,
      ms,
      ms,
      0n,
      0n,
      2n,
      null,
      noMig,
      1200n
    );
    const hs = makeQhs(
      priv,
      tls.x25519Base(priv),
      seedBytes(seed, "random"),
      "",
      "",
      "",
      "",
      "",
      (al_truthy(client) ? 0n : 10n),
      qc.cipherAes128Gcm(),
      cipherPref
    );
    return makeQconn(
      client,
      fd,
      ip,
      port,
      dcid,
      scid,
      odcid,
      cfg,
      0n,
      (al_truthy(client) ? newSpace(ck, sk) : newSpace(sk, ck)),
      newSpace(noKeys(), noKeys()),
      newSpace(noKeys(), noKeys()),
      new Map(),
      null,
      null,
      flow,
      qcc.cubicNewCong(),
      makeQcnt(0n, 0n, 0n, 0n, 0n, 0n),
      hs,
      null,
      null,
      null,
      endpoint,
      null,
      now,
      -1n,
      "",
      -1n,
      -1n,
      null,
      0n,
      "",
      "",
      0n,
      null,
      0n,
      0n,
      null,
      now,
      0n,
      0n,
      client,
      0n,
      qcc.emptyPath(seedBytes(seed, "path-secret")),
      qcc.cidsInit(scid),
      rd,
      qtx.skuEmpty(),
      -1n,
      qtx.makeQgso(true, null, 0n, 0n),
      -1n
    );
  }

  /** Space i of the connection (0 Initial, 1 Handshake, 2 application). */
  // local
  function cspace(c: QConn, i: bigint): QSpace {
    if ((i === 0n)) {
      return qconnSp0(c);
    } else if ((i === 1n)) {
      return qconnSp1(c);
    } else {
      return qconnSp2(c);
    }
  }

  /** Replace space i. */
  // local
  function cset(c: QConn, i: bigint, sp: QSpace): QConn {
    if ((i === 0n)) {
      return qconnWithSp0(c, sp);
    } else if ((i === 1n)) {
      return qconnWithSp1(c, sp);
    } else {
      return qconnWithSp2(c, sp);
    }
  }

  /** Record the first fatal error; the connection step closes with this transport error code. */
  // local
  function fail(c: QConn, code: bigint, reason: string): QConn {
    if ((qconnErrCode(c) >= 0n)) {
      return c;
    } else {
      return qconnWithErrReason(qconnWithErrCode(c, code), reason);
    }
  }

  /** True once the connection stopped processing packets. */
  // local
  function connDone(c: QConn): boolean {
    return (al_bool((qconnErrCode(c) >= 0n)) || al_bool((qconnState(c) >= 2n)));
  }

  /**
   * True when n more bytes may be sent: a server whose client address is not yet validated may send
   * at most three times the bytes it received (RFC 9000 Section 8.1).
   */
  // local
  function ampOk(c: QConn, n: bigint): boolean {
    return al_or(
      qconnValidated(c),
      () => (
        al_bool((n >= 0n)) &&
        al_bool((fxSatAdd(imax(0n, qconnTxBytes(c)), n) <= fxSatMulPos(3n, imax(0n, qconnRxBytes(c)))))
      )
    );
  }

  /** Account n transmitted bytes against the anti-amplification budget (no-op once address is validated). */
  // local
  function addTx(c: QConn, n: bigint): QConn {
    if (al_truthy(qconnValidated(c))) {
      return c;
    } else {
      return qconnWithTxBytes(c, fxSatAdd(imax(0n, qconnTxBytes(c)), imax(0n, n)));
    }
  }

  /**
   * Server handshake deadline: an unestablished server connection is dropped after 5 s (or the idle
   * timeout when shorter) so unauthenticated Initials cannot pin connection slots.
   */
  // local
  function hsTimeoutNs(c: QConn): bigint {
    return al_wrap((imin(5000n, imax(0n, quicconfigIdleMs(qconnCfg(c)))) * 1000000n));
  }

  /** Append a control frame to space i. */
  // local
  function queueFrame(c: QConn, i: bigint, f: QFrame): QConn {
    const sp = cspace(c, i);
    return cset(c, i, qspaceWithPending(sp, append(qspacePending(sp), [f])));
  }

  /** Split handshake bytes into CRYPTO frames of at most 900 bytes. */
  // local
  function cryptoFrames(data: string, off: bigint, pos: bigint, acc: readonly QFrame[]): readonly QFrame[] {
    if ((pos >= al_len(data))) {
      return reverse(acc);
    } else {
      const n = imin(900n, al_wrap((al_len(data) - pos)));
      return cryptoFrames(data, off, al_wrap((pos + n)), cons(FCrypto(al_wrap((off + pos)), al_sub(data, pos, al_wrap((pos + n)))), acc));
    }
  }

  /** Queue handshake bytes on the CRYPTO stream of space i. */
  // local
  function queueCrypto(c: QConn, i: bigint, data: string): QConn {
    const sp = cspace(c, i);
    const fs = cryptoFrames(data, qspaceCryptoTx(sp), 0n, null);
    return cset(c, i, qspaceWithCryptoTx(
      qspaceWithPending(sp, append(qspacePending(sp), fs)),
      al_wrap((qspaceCryptoTx(sp) + al_len(data)))
    ));
  }

  /** Install traffic keys for space i. */
  // local
  function installKeys(c: QConn, i: bigint, tx: QKeys, rx: QKeys): QConn {
    return cset(c, i, qspaceWithRx(qspaceWithTx(cspace(c, i), tx), rx));
  }

  /** Discard space i (RFC 9001 Section 4.9): drop keys, queued frames and in-flight accounting. */
  // local
  function discardSpace(c: QConn, i: bigint): QConn {
    const sp = cspace(c, i);
    const sent = qspaceSent(sp);
    const cc = qconnCc(c);
    const freed = sentBytes(snAll(sent, null), 0n);
    return qconnWithCc(
      cset(c, i, qspaceWithAckPending(
        qspaceWithPending(qspaceWithSent(qspaceWithRx(qspaceWithTx(sp, noKeys()), noKeys()), sntip()), null),
        null
      )),
      qcongWithBif(cc, imax(0n, al_wrap((qcongBif(cc) - freed))))
    );
  }

  /** Record pn in the received ranges (keeping the 32 most recent) and raise the replay floor past evicted ranges. */
  export function quicPnWindowAdd(rs: readonly [bigint, bigint][], floor: bigint, pn: bigint): [readonly [bigint, bigint][], bigint] {
    return pnWindowAdd(rs, floor, pn);
  }

  /** True when pn must be ignored: already received or below the replay floor (RFC 9000 Section 12.3). */
  export function quicPnWindowDup(rs: readonly [bigint, bigint][], floor: bigint, pn: bigint): boolean {
    return pnWindowDup(rs, floor, pn);
  }

  /** Our RFC 9000 Section 18 transport parameters (the server also echoes original_destination_connection_id). */
  // local
  function encodeTp(c: QConn): string {
    const cfg = qconnCfg(c);
    return encodeTpRaw(
      qconnClient(c),
      qconnOdcid(c),
      qconnScid(c),
      quicconfigIdleMs(cfg),
      quicconfigMaxData(cfg),
      quicconfigMaxStreamData(cfg),
      cfgMaxStreams(cfg),
      qflowLocalNoMig(qconnFlow(c))
    );
  }

  /** Start the client handshake by queueing a standard RFC 8446 TLS 1.3 ClientHello in the Initial space. */
  // local
  function clientStart(c: QConn): QConn {
    const hs = qconnHs(c);
    const ch = qc.quicBuildCh(
      qhsRandom(hs),
      qhsPriv(hs),
      quicconfigAlpn(qconnCfg(c)),
      encodeTp(c),
      qhsCipherPref(hs)
    );
    return queueCrypto(qconnWithHs(c, qhsWithTranscript(hs, ch)), 0n, ch);
  }

  /** Queue NEW_CONNECTION_ID frames for newly minted local spare CIDs. */
  // local
  function queueNewCids(c: QConn, xs: readonly [bigint, [string, string]][]): QConn {
    if ((xs === null)) {
      return c;
    } else {
      const e = head(xs);
      return queueNewCids(queueFrame(c, 2n, FNewConnId(e[0], 0n, e[1][0], e[1][1])), tail(xs));
    }
  }

  /** Server: once client Finished passes, queue HANDSHAKE_DONE and spare NEW_CONNECTION_IDs. */
  // local
  function srvFinishEst(c: QConn): QConn {
    const c1 = queueFrame(c, 2n, FHandshakeDone());
    const n = imin(2n, imax(0n, al_wrap((qflowPeerAcl(qconnFlow(c1)) - 1n))));
    const r = qcc.cidsIssueLocal(qconnCids(c1), qcc.qpathSecret(qconnPath(c1)), n);
    return queueNewCids(qconnWithCids(c1, head(r)), tail(r));
  }

  /** Dispatch one complete handshake message via lib/acr_quic_tx.aln and apply its keys/crypto output. */
  // local
  function hsMsg(c: QConn, i: bigint, mt: bigint, body: string, raw: string): QConn {
    const cfg = qconnCfg(c);
    const r = qtx.hsStepMsg(
      qconnClient(c),
      i,
      mt,
      qconnHs(c),
      qconnFlow(c),
      quicconfigAlpn(cfg),
      quicconfigSeed(cfg),
      quicconfigPub(cfg),
      qconnDcid(c),
      qconnOdcid(c),
      encodeTp(c),
      body,
      raw
    );
    if ((qtx.hsstepresErr(r) >= 0n)) {
      return fail(c, qtx.hsstepresErr(r), qtx.hsstepresReason(r));
    } else {
      const hs2 = qtx.hsstepresHs(r);
      const cipher = qhsCipher(hs2);
      const c1 = qconnWithFlow(qconnWithHs(c, hs2), qtx.hsstepresFlow(r));
      const c2 = ((al_len(qtx.hsstepresC0(r)) > 0n) ? queueCrypto(c1, 0n, qtx.hsstepresC0(r)) : c1);
      const c3 = (
        (al_len(qtx.hsstepresHsTx(r)) > 0n)
          ? installKeys(c2, 1n, quicDeriveKeysFor(cipher, qtx.hsstepresHsTx(r)), quicDeriveKeysFor(cipher, qtx.hsstepresHsRx(r)))
          : c2
      );
      const c4 = ((al_len(qtx.hsstepresC1(r)) > 0n) ? queueCrypto(c3, 1n, qtx.hsstepresC1(r)) : c3);
      const c5 = (
        (al_len(qtx.hsstepresApTx(r)) > 0n)
          ? (() => {
            const _old = qtx.skuWipeBang(qconnKu(c4));
            return qconnWithKu(c4, qtx.skuInit(cipher, qtx.hsstepresApTx(r), qtx.hsstepresApRx(r)));
          })()
          : c4
      );
      const c6 = ((al_truthy(qtx.hsstepresEst(r)) && (!al_truthy(qconnClient(c5)))) ? srvFinishEst(c5) : c5);
      const c7 = (al_truthy(qtx.hsstepresEst(r)) ? qconnWithState(c6, 1n) : c6);
      if ((qtx.hsstepresDiscard(r) > 0n)) {
        return qconnWithDiscard(c7, (qconnDiscard(c7) | qtx.hsstepresDiscard(r)));
      } else {
        return c7;
      }
    }
  }

  /** Parse and dispatch every complete handshake message buffered in space i. */
  // local
  function hsDrive(c: QConn, i: bigint): QConn {
    const sp = cspace(c, i);
    const buf = qspaceCryptoBuf(sp);
    if (((al_len(buf) < 4n) || al_truthy(connDone(c)))) {
      return c;
    } else {
      const mlen = rd24(buf, 1n);
      if ((mlen > 16384n)) {
        return fail(c, 306n, "handshake message too large");
      } else if ((al_wrap((4n + mlen)) > al_len(buf))) {
        return c;
      } else {
        const raw = al_sub(buf, 0n, al_wrap((4n + mlen)));
        const c1 = cset(c, i, qspaceWithCryptoBuf(sp, al_sub(buf, al_wrap((4n + mlen)), al_len(buf))));
        return hsDrive(hsMsg(c1, i, al_at(raw, 0n), al_sub(raw, 4n, al_len(raw)), raw), i);
      }
    }
  }

  /** Reassemble CRYPTO data in space i and run the handshake on any newly contiguous bytes. */
  // local
  function onCrypto(c: QConn, i: bigint, off: bigint, d: string): QConn {
    const sp = cspace(c, i);
    const rxo = qspaceCryptoRxOff(sp);
    if ((off < 0n)) {
      return fail(c, 7n, "negative CRYPTO offset");
    } else if ((off > al_wrap((al_wrap((rxo + 65536n)) - al_len(d))))) {
      return fail(c, 13n, "CRYPTO buffer exceeded");
    } else if ((off <= al_wrap((rxo - al_len(d))))) {
      return c;
    } else {
      const ins = reasmInsert(qspaceCryptoRx(sp), rxo, off, d, cryptoChunkCap());
      if ((!al_truthy(rxinsOk(ins)))) {
        return fail(c, 13n, "too many CRYPTO fragments");
      } else {
        const sp2 = qspaceWithCryptoBuf(
          qspaceWithCryptoRxOff(qspaceWithCryptoRx(sp, rxinsChunks(ins)), rxinsOff(ins)),
          bytesConcat(cons(qspaceCryptoBuf(sp), rxinsData(ins)))
        );
        return hsDrive(cset(c, i, sp2), i);
      }
    }
  }

  /** Keep only frames worth retransmitting (ACK, PADDING, CLOSE and PATH_RESPONSE are regenerated). */
  // local
  function retxFrames(fs: readonly QFrame[], acc: readonly QFrame[]): readonly QFrame[] {
    if ((fs === null)) {
      return reverse(acc);
    } else {
      return retxFrames(tail(fs), (() => {
        const __xar_m = head(fs);
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FAck")) {
          return acc;
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FPadding")) {
          return acc;
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FConnClose")) {
          return acc;
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FPathResponse")) {
          return acc;
        }
        const f = __xar_m;
        return cons(f, acc);
      })());
    }
  }

  /** Drop retransmissions of STREAM data for streams that were reset or garbage collected after FIN. */
  // local
  function liveFrames(c: QConn, fs: readonly QFrame[], acc: readonly QFrame[]): readonly QFrame[] {
    if ((fs === null)) {
      return reverse(acc);
    } else {
      const f = head(fs);
      const dead = (() => {
        const __xar_m = f;
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FStream")) {
          const sid = __xar_m.sid;
          return (qconnStreams(c).has(sid) ? qstreamTxReset((qconnStreams(c).get(sid) ?? null)) : null);
        }
        return null;
      })();
      return liveFrames(c, tail(fs), (al_truthy(dead) ? acc : cons(f, acc)));
    }
  }

  /** Requeue the retransmittable frames of a lost packet ahead of other queued frames in space i. */
  // local
  function requeue(c: QConn, i: bigint, p: Qsent<QFrame>): QConn {
    const fs = liveFrames(c, retxFrames(qsentFrames(p), null), null);
    const sp = cspace(c, i);
    const cnt = qconnCnt(c);
    return qconnWithCnt(
      cset(c, i, qspaceWithPending(sp, append(fs, qspacePending(sp)))),
      qcntWithRetx(cnt, al_wrap((qcntRetx(cnt) + al_len(fs))))
    );
  }

  /** Declare packets lost: release in-flight bytes, requeue their frames and react once to congestion. */
  // local
  function declareLost(c: QConn, i: bigint, ps: readonly Qsent<QFrame>[], latest: bigint, now: bigint): QConn {
    if ((ps === null)) {
      return qconnWithCc(c, qcc.cubicOnLoss(qconnCc(c), latest, now));
    } else {
      const sp = cspace(c, i);
      const p = head(ps);
      const c1 = cset(c, i, qspaceWithSent(sp, snDel(qspaceSent(sp), qsentPn(p))));
      const cc = qconnCc(c1);
      const cnt = qconnCnt(c1);
      const c2 = qconnWithCnt(
        qconnWithCc(c1, qcongWithBif(cc, imax(0n, al_wrap((qcongBif(cc) - qsentSize(p)))))),
        qcntWithLost(cnt, al_wrap((qcntLost(cnt) + 1n)))
      );
      return declareLost(requeue(c2, i, p), i, tail(ps), imax(latest, qsentTime(p)), now);
    }
  }

  /** In-flight packets of space i numbered below its largest acknowledged packet, descending. */
  // local
  /** @ensures al_truthy(qsent(qframe)) */
  function belowLargestAcked(sp: QSpace): readonly unknown[] {
    return snRangeDesc(qspaceSent(sp), -1n, al_wrap((qspaceLargestAcked(sp) - 1n)), null);
  }

  /** Run packet- and time-threshold loss detection on space i. */
  // local
  function detectLoss(c: QConn, i: bigint, now: bigint): QConn {
    const sp = cspace(c, i);
    const la = qspaceLargestAcked(sp);
    if ((la < 0n)) {
      return c;
    } else {
      const lost = lostPackets(belowLargestAcked(sp), la, al_wrap((now - lossDelay(qconnCc(c)))), null);
      if ((lost === null)) {
        return c;
      } else {
        return declareLost(c, i, lost, 0n, now);
      }
    }
  }

  /** Handle an ACK frame for space i: release acked packets in one pass, sample RTT, then detect losses. */
  // local
  function onAck(c: QConn, i: bigint, rs: readonly [bigint, bigint][], now: bigint): QConn {
    if ((rs === null)) {
      return fail(c, 7n, "empty ACK ranges");
    } else {
      const sp = cspace(c, i);
      const largest = head(rs)[0];
      if ((largest >= qspaceNextPn(sp))) {
        return fail(c, 10n, "ACK of unsent packet");
      } else {
        const sent = qspaceSent(sp);
        const acked = ackedPackets(sent, rs);
        if ((acked === null)) {
          return c;
        } else {
          const af = qtx.ackFold(sent, qconnCc(c), acked, rs, now);
          const lp = snGet(sent, largest);
          const cc1 = ((lp === null) ? tail(af) : qcc.cubicRttUpdate(tail(af), al_wrap((now - qsentTime(lp)))));
          const sp2 = qspaceWithLargestAcked(qspaceWithSent(sp, head(af)), imax(largest, qspaceLargestAcked(sp)));
          const c1 = qconnWithCc(cset(c, i, sp2), qcongWithPtoCount(cc1, 0n));
          return detectLoss(c1, i, now);
        }
      }
    }
  }

  /** Earliest time-threshold loss deadline for space i, or -1. */
  // local
  function lossDeadline(c: QConn, i: bigint): bigint {
    return lossDeadlineLoop(belowLargestAcked(cspace(c, i)), lossDelay(qconnCc(c)), -1n);
  }

  /** PTO deadline for space i (backoff 2^pto-count), or -1 when nothing is in flight. */
  // local
  function ptoDeadline(c: QConn, i: bigint): bigint {
    const sp = cspace(c, i);
    return qtx.ptoDeadlineVal(snTmax(qspaceSent(sp)), spaceTxOk(c, i), qconnCc(c), i);
  }

  /** Earliest PTO deadline across spaces. */
  // local
  function ptoAny(c: QConn): bigint {
    return dlMin(ptoDeadline(c, 0n), dlMin(ptoDeadline(c, 1n), ptoDeadline(c, 2n)));
  }

  /** Requeue the oldest in-flight packet of space i as a probe (counted as lost, without a cwnd cut). */
  // local
  function probeSpace(c: QConn, i: bigint): QConn {
    const sp = cspace(c, i);
    const p = snMin(qspaceSent(sp));
    if (((p === null) || (!(al_truthy(spaceTxOk(c, i)))))) {
      return c;
    } else {
      const c1 = cset(c, i, qspaceWithSent(sp, snDropMin(qspaceSent(sp))));
      const cc = qconnCc(c1);
      return requeue(qconnWithCc(c1, qcongWithBif(cc, imax(0n, al_wrap((qcongBif(cc) - qsentSize(p)))))), i, p);
    }
  }

  /** PTO expiry: back off and send up to two probe packets that bypass the congestion window. */
  // local
  function onPto(c: QConn): QConn {
    const c1 = probeSpace(probeSpace(probeSpace(c, 0n), 1n), 2n);
    const cc = qconnCc(c1);
    return qconnWithCc(c1, qcongWithProbes(qcongWithPtoCount(cc, al_wrap((qcongPtoCount(cc) + 1n))), 2n));
  }

  /** True when sid was initiated by this endpoint. */
  // local
  function localSid(c: QConn, sid: bigint): boolean {
    return al_bool(((sid & 1n) === (al_truthy(qconnClient(c)) ? 0n : 1n)));
  }

  /** Replace stream sid. */
  // local
  function putStream(c: QConn, st: Qstream): QConn {
    return qconnWithStreams(c, mapPut(qconnStreams(c), qstreamId(st), st));
  }

  /** Append sid to the round-robin send queue unless already present. */
  // local
  function enqueueSend(c: QConn, sid: bigint): QConn {
    if (al_truthy(member(sid, qconnSendq(c)))) {
      return c;
    } else {
      return qconnWithSendq(c, append(qconnSendq(c), [sid]));
    }
  }

  /** Re-enqueue every stream with pending data (after a MAX_DATA credit increase). */
  // local
  function enqueueAll(c: QConn, ks: readonly bigint[]): QConn {
    if ((ks === null)) {
      return c;
    } else {
      return enqueueAll((
        al_truthy(streamSendable((qconnStreams(c).get(head(ks)) ?? null)))
          ? enqueueSend(c, head(ks))
          : c
      ), tail(ks));
    }
  }

  /** Validate a receive- or send-side stream frame and apply any implicitly opened peer streams. */
  // local
  function checkPartFrame(c: QConn, sendSide: boolean, sid: bigint, what: string): QConn {
    const r = qtx.streamPartCheck(
      qconnClient(c),
      sendSide,
      sid,
      what,
      quicconfigMaxStreamData(qconnCfg(c)),
      qconnStreams(c),
      qconnNewStreams(c),
      qconnFlow(c)
    );
    if ((qtx.streampartresErr(r) >= 0n)) {
      return fail(c, qtx.streampartresErr(r), qtx.streampartresMsg(r));
    } else if ((al_eq(qtx.streampartresStreams(r), qconnStreams(c)) &&
      al_eq(qtx.streampartresFlow(r), qconnFlow(c)))) {
      return c;
    } else {
      return qconnWithFlow(
        qconnWithNewStreams(qconnWithStreams(c, qtx.streampartresStreams(r)), qtx.streampartresNew(r)),
        qtx.streampartresFlow(r)
      );
    }
  }

  /** Garbage collect a stream once both directions are finished; peer streams return MAX_STREAMS credit. */
  // local
  function maybeGc(c: QConn, sid: bigint): QConn {
    if ((!qconnStreams(c).has(sid))) {
      return c;
    } else {
      const local = localSid(c, sid);
      const uni = uniSid(sid);
      if ((!(al_truthy(qtx.streamGcReady((qconnStreams(c).get(sid) ?? null), local, uni))))) {
        return c;
      } else {
        const c1 = qconnWithNewStreams(
          qconnWithStreams(c, mapDel(qconnStreams(c), sid)),
          dropSid(qconnNewStreams(c), sid, null)
        );
        if (al_truthy(local)) {
          return c1;
        } else {
          return creditStreams(c1, uni);
        }
      }
    }
  }

  /** Count a closed peer stream and raise MAX_STREAMS when half the window has been used. */
  // local
  function creditStreams(c: QConn, uni: boolean): QConn {
    const r = flowCreditStreams(qconnFlow(c), cfgMaxStreams(qconnCfg(c)), uni);
    const c1 = qconnWithFlow(c, head(r));
    if ((tail(r) > 0n)) {
      return queueFrame(c1, 2n, FMaxStreams(al_bool((!al_truthy(uni))), tail(r)));
    } else {
      return c1;
    }
  }

  /** Accept STREAM data for an existing stream with flow control and final size checks. */
  // local
  function streamRx(c: QConn, sid: bigint, off: bigint, d: string, fin: boolean): QConn {
    const r = streamRxStep((qconnStreams(c).get(sid) ?? null), qconnFlow(c), off, d, fin);
    if ((streamrxresErr(r) >= 0n)) {
      return fail(c, streamrxresErr(r), streamrxresMsg(r));
    } else {
      return qconnWithFlow(putStream(c, streamrxresSt(r)), streamrxresFl(r));
    }
  }

  /**
   * RESET_STREAM from the peer: validate final size and flow limits (RFC 9000 Sections 4.5, 19.4),
   * drop buffered data, return credit and collect the stream once both directions are done.
   */
  // local
  function onReset(c: QConn, sid: bigint, code: bigint, final: bigint): QConn {
    const c1 = checkPartFrame(c, null, sid, "RESET_STREAM");
    if ((al_truthy(connDone(c1)) || (!qconnStreams(c1).has(sid)))) {
      return c1;
    } else {
      const r = streamResetStep((qconnStreams(c1).get(sid) ?? null), qconnFlow(c1), code, final);
      if ((streamresetresErr(r) >= 0n)) {
        return fail(c1, streamresetresErr(r), streamresetresMsg(r));
      } else if ((streamresetresCredit(r) < 0n)) {
        return c1;
      } else {
        const st2 = streamresetresSt(r);
        const c2 = qconnWithFlow(putStream(c1, st2), streamresetresFl(r));
        return maybeGc(consumeCredit(c2, st2, streamresetresCredit(r)), sid);
      }
    }
  }

  /** Abandon sending on a stream with RESET_STREAM carrying the bytes already sent as final size. */
  // local
  function resetLocal(c: QConn, sid: bigint, code: bigint): QConn {
    if ((!qconnStreams(c).has(sid))) {
      return c;
    } else {
      const st = (qconnStreams(c).get(sid) ?? null);
      if ((al_truthy(qstreamTxReset(st)) || (al_truthy(uniSid(sid)) && (!(al_truthy(localSid(c, sid))))))) {
        return c;
      } else {
        return maybeGc(queueFrame(putStream(c, qtx.streamResetTx(st)), 2n, FResetStream(sid, code, qstreamTxOff(st))), sid);
      }
    }
  }

  /** Abandon sid (RFC 9000 Section 3.5): STOP_SENDING once (rx-reset -2 marks it), RESET_STREAM only while bytes or FIN are unsent. */
  // local
  function abortStream(c: QConn, sid: bigint, code: bigint): QConn {
    if (((!(qconnState(c) === 1n)) || (!qconnStreams(c).has(sid)))) {
      return c;
    } else {
      const st = (qconnStreams(c).get(sid) ?? null);
      const c1 = (
        ((qstreamRxFin(st) >= 0n) ||
          (!(qstreamRxReset(st) === -1n)) ||
          (al_truthy(uniSid(sid)) && al_truthy(localSid(c, sid))))
          ? c
          : queueFrame(putStream(c, qstreamWithRxReset(st, -2n)), 2n, FStopSending(sid, code))
      );
      if (al_truthy(streamTxDone(st))) {
        return c1;
      } else {
        return resetLocal(c1, sid, code);
      }
    }
  }

  /** Apply a MAX_STREAM_DATA credit and wake the stream's sender. */
  // local
  function onMaxStreamData(c: QConn, sid: bigint, n: bigint): QConn {
    if ((!qconnStreams(c).has(sid))) {
      return c;
    } else {
      const st = (qconnStreams(c).get(sid) ?? null);
      if ((n <= qstreamTxMax(st))) {
        return c;
      } else {
        const c1 = putStream(c, qstreamWithTxMax(st, n));
        if (al_truthy(streamSendable(st))) {
          return enqueueSend(c1, sid);
        } else {
          return c1;
        }
      }
    }
  }

  /**
   * Answer a PATH_CHALLENGE by prepending its PATH_RESPONSE (O(1), sent first) while fewer than
   * max-path-resps responses are queued.
   */
  // local
  function onPathChallenge(c: QConn, d: string): QConn {
    if ((qconnPathResps(c) >= maxPathResps())) {
      return c;
    } else {
      const sp = cspace(c, 2n);
      return qconnWithPathResps(
        cset(c, 2n, qspaceWithPending(sp, cons(FPathResponse(d), qspacePending(sp)))),
        al_wrap((qconnPathResps(c) + 1n))
      );
    }
  }

  /** Number of PATH_RESPONSE frames among fs. */
  // local
  function countPathResps(fs: readonly QFrame[], acc: bigint): bigint {
    if ((fs === null)) {
      return acc;
    } else {
      return countPathResps(tail(fs), (() => {
        const __xar_m = head(fs);
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FPathResponse")) {
          return al_wrap((acc + 1n));
        }
        return acc;
      })());
    }
  }

  /** Count queued RETIRE_CONNECTION_ID frames in pending space 2. */
  // local
  function countRetires(fs: readonly QFrame[], acc: bigint): bigint {
    if ((fs === null)) {
      return acc;
    } else {
      return countRetires(tail(fs), (() => {
        const __xar_m = head(fs);
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FRetireConnId")) {
          return al_wrap((acc + 1n));
        }
        return acc;
      })());
    }
  }

  /** Queue RETIRE_CONNECTION_ID frames for sequence numbers retired by retire_prior_to. */
  // local
  function queueRetires(c: QConn, seqs: readonly bigint[]): QConn {
    if ((seqs === null)) {
      return c;
    } else {
      return queueRetires(queueFrame(c, 2n, FRetireConnId(head(seqs))), tail(seqs));
    }
  }

  /** Validate and apply a peer NEW_CONNECTION_ID frame (RFC 9000 Section 19.15), capping queued retires at 8. */
  // local
  function onNewConnId(c: QConn, seq: bigint, ret: bigint, cid: string, tok: string): QConn {
    if (((seq < 1n) ||
      (ret < 0n) ||
      (ret > seq) ||
      (al_len(cid) < 1n) ||
      (al_len(cid) > 20n) ||
      (!(al_len(tok) === 16n)))) {
      return fail(c, 7n, "invalid NEW_CONNECTION_ID");
    } else {
      const r = qcc.cidsOnPeerNew(qconnCids(c), qconnDcid(c), seq, ret, cid, tok);
      const rseqs = tail(tail(r));
      const c1 = qconnWithDcid(qconnWithCids(c, head(r)), head(tail(r)));
      if ((al_wrap((countRetires(qspacePending(qconnSp2(c1)), 0n) + al_len(rseqs))) > 8n)) {
        return fail(c1, 9n, "CONNECTION_ID_LIMIT_ERROR");
      } else {
        return queueRetires(c1, rseqs);
      }
    }
  }

  /** Process an application-space-only frame. */
  // local
  function onAppFrame(c: QConn, f: QFrame): QConn {
    const __xar_m = f;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FStream")) {
      const sid = __xar_m.sid;
      const off = __xar_m.off;
      const d = __xar_m.data;
      const fin = __xar_m.fin;
      const c1 = checkPartFrame(c, null, sid, "STREAM");
      if ((al_truthy(connDone(c1)) || (!qconnStreams(c1).has(sid)))) {
        return c1;
      } else {
        return streamRx(c1, sid, off, d, fin);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FResetStream")) {
      const sid = __xar_m.sid;
      const code = __xar_m.code;
      const final = __xar_m.final;
      return onReset(c, sid, code, final);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FStopSending")) {
      const sid = __xar_m.sid;
      const code = __xar_m.code;
      const c1 = checkPartFrame(c, true, sid, "STOP_SENDING");
      if (al_truthy(connDone(c1))) {
        return c1;
      } else {
        return resetLocal(c1, sid, code);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FMaxData")) {
      const n = __xar_m.limit;
      const fl = qconnFlow(c);
      if ((n <= qflowPeerMaxData(fl))) {
        return c;
      } else {
        return enqueueAll(qconnWithFlow(c, qflowWithPeerMaxData(fl, n)), mapKeys(qconnStreams(c)));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FMaxStreamData")) {
      const sid = __xar_m.sid;
      const n = __xar_m.limit;
      const c1 = checkPartFrame(c, true, sid, "MAX_STREAM_DATA");
      if (al_truthy(connDone(c1))) {
        return c1;
      } else {
        return onMaxStreamData(c1, sid, n);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FMaxStreams")) {
      const bidi = __xar_m.bidi;
      const n = __xar_m.limit;
      const fl = qconnFlow(c);
      const lim = imin(n, maxStreamCount());
      return qconnWithFlow(
        c,
        (
          al_truthy(bidi)
            ? qflowWithPeerMaxBidi(fl, imax(lim, qflowPeerMaxBidi(fl)))
            : qflowWithPeerMaxUni(fl, imax(lim, qflowPeerMaxUni(fl)))
        )
      );
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FBlocked")) {
      const kind = __xar_m.kind;
      const sid = __xar_m.sid;
      if ((kind === 21n)) {
        return checkPartFrame(c, null, sid, "STREAM_DATA_BLOCKED");
      } else {
        return c;
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FNewConnId")) {
      const seq = __xar_m.seq;
      const ret = __xar_m.retire;
      const cid = __xar_m.cid;
      const tok = __xar_m.token;
      return onNewConnId(c, seq, ret, cid, tok);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FRetireConnId")) {
      const seq = __xar_m.seq;
      const r = qcc.cidsRetireLocal(qconnCids(c), seq);
      if ((!(tail(r) === 0n))) {
        return fail(c, 10n, "invalid RETIRE_CONNECTION_ID");
      } else {
        return qconnWithCids(c, head(r));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FPathChallenge")) {
      const d = __xar_m.data;
      return onPathChallenge(c, d);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FPathResponse")) {
      const d = __xar_m.data;
      const ch = qcc.qpathChallenge(qconnPath(c));
      if (((al_len(ch) > 0n) && al_truthy(ctEq(d, ch)))) {
        return qconnWithPath(c, qcc.pathClear(qconnPath(c)));
      } else {
        return c;
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FNewToken")) {
      if (al_truthy(qconnClient(c))) {
        return c;
      } else {
        return fail(c, 10n, "NEW_TOKEN from client");
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FHandshakeDone")) {
      if (al_truthy(qconnClient(c))) {
        return qconnWithDiscard(c, (qconnDiscard(c) | 2n));
      } else {
        return fail(c, 10n, "HANDSHAKE_DONE from client");
      }
    }
    return c;
  }

  /** Process one frame from space i. */
  // local
  function onFrame(c: QConn, i: bigint, f: QFrame, now: bigint): QConn {
    const __xar_m = f;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FPadding")) {
      return c;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FPing")) {
      return c;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FAck")) {
      const rs = __xar_m.ranges;
      return onAck(c, i, rs, now);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FCrypto")) {
      const off = __xar_m.off;
      const d = __xar_m.data;
      return onCrypto(c, i, off, d);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FConnClose")) {
      const app = __xar_m.app;
      const code = __xar_m.code;
      if ((al_truthy(app) && (i < 2n))) {
        return fail(c, 10n, "application CONNECTION_CLOSE in handshake space");
      } else {
        return qconnWithPeerCode(qconnWithState(c, 3n), code);
      }
    }
    if ((i < 2n)) {
      return fail(c, 10n, "frame not permitted in handshake space");
    } else {
      return onAppFrame(c, f);
    }
  }

  /** Process frames in order until an error or close. */
  // local
  function framesLoop(c: QConn, i: bigint, fs: readonly QFrame[], now: bigint): QConn {
    if (((fs === null) || al_truthy(connDone(c)))) {
      return c;
    } else {
      return framesLoop(onFrame(c, i, head(fs), now), i, tail(fs), now);
    }
  }

  /**
   * Record an authenticated packet and process its frames; a server treats an authenticated Handshake
   * packet as client address validation (RFC 9000 Section 8.1). Set reserved bits are PROTOCOL_VIOLATION
   * and a duplicate is only re-acknowledged when it is ack-eliciting and not below the replay floor.
   */
  // local
  function acceptPacket(c: QConn, i: bigint, h: QHdr, up: QPacket, now: bigint): QConn {
    const sp = cspace(c, i);
    const pn = qpacketPn(up);
    const fs = quicDecodeFrames(qpacketPayload(up));
    if (al_truthy(reservedSet(qhdrLong(h), qpacketFirst(up)))) {
      return fail(c, 10n, "reserved header bits set");
    } else if (al_truthy(quicPnWindowDup(qspaceRxRanges(sp), qspaceRxFloor(sp), pn))) {
      if (((pn >= qspaceRxFloor(sp)) && (!(fs === null)) && al_truthy(framesEliciting(fs)))) {
        return cset(c, i, qspaceWithAckPending(sp, true));
      } else {
        return c;
      }
    } else if ((fs === null)) {
      return fail(c, 7n, "frame encoding error");
    } else {
      const win = quicPnWindowAdd(qspaceRxRanges(sp), qspaceRxFloor(sp), pn);
      const sp2 = qspaceWithAckPending(
        qspaceWithLargestRx(
          qspaceWithRxFloor(qspaceWithRxRanges(sp, win[0]), win[1]),
          imax(pn, qspaceLargestRx(sp))
        ),
        al_or(qspaceAckPending(sp), () => framesEliciting(fs))
      );
      const c1 = cset(c, i, sp2);
      const c2 = (
        (al_truthy(qconnClient(c1)) && (i < 2n) && al_equal(qconnDcid(c1), qconnOdcid(c1)))
          ? qconnWithDcid(c1, qhdrScid(h))
          : c1
      );
      const cnt = qconnCnt(c2);
      const c3 = qconnWithLastRx(qconnWithCnt(c2, qcntWithRecv(cnt, al_wrap((qcntRecv(cnt) + 1n)))), now);
      const c3v = ((i === 1n) ? qconnWithValidated(c3, true) : c3);
      const c4 = framesLoop(c3v, i, fs, now);
      if (((!al_truthy(qconnClient(c4))) && (i === 1n) && al_truthy(keysOk(qspaceTx(qconnSp0(c4)))))) {
        return discardSpace(c4, 0n);
      } else {
        return c4;
      }
    }
  }

  /** Rotate local 1-RTT write SecretSlots to the next key phase, preserving the header protection key. */
  // local
  function rotateTxKeys(c: QConn): QConn {
    return qconnWithKu(c, qtx.skuRotateTxBang(qconnKu(c), qspaceNextPn(qconnSp2(c))));
  }

  /** Clear and wipe expired previous-phase 1-RTT receive SecretSlot once the 3-PTO window elapses (RFC 9001 Section 6.5). */
  // local
  function expirePrevKu(c: QConn, now: bigint): QConn {
    const exp = qconnKuPrevExp(c);
    if (((exp >= 0n) && (now >= exp))) {
      return qconnWithKuPrevExp(qconnWithKu(c, qtx.skuClearPrevBang(qconnKu(c))), -1n);
    } else {
      return c;
    }
  }

  /** Commit a verified 1-RTT SecretSlot Key Update result (status 1 or 2) after state, reserved-bit and dup-PN checks. */
  // local
  function commit1rttKu(c: QConn, res: qtx.Skuopenres, st: bigint, ku2: qtx.Qslotku, now: bigint): QConn {
    if ((st === 1n)) {
      if ((qtx.qslotkuFirstRxPn(ku2) === qtx.qslotkuFirstRxPn(qconnKu(c)))) {
        return c;
      } else {
        return qconnWithKu(c, ku2);
      }
    } else {
      const exp = fxSatAdd(now, fxSatMulPos(3n, imax(0n, qtx.ptoDeadlineVal(0n, true, qconnCc(c), 2n))));
      return qconnWithKuPrevExp(
        qconnWithKu(
          c,
          qtx.skuCommitRxBang(
            ku2,
            qtx.skuopenresPn(res),
            qtx.skuopenresRotateTx(res),
            qspaceNextPn(qconnSp2(c))
          )
        ),
        exp
      );
    }
  }

  /** Count a 1-RTT authentication failure; reaching the integrity limit is AEAD_LIMIT_REACHED (RFC 9001 Section 6.6). */
  // local
  function openFailed(c: QConn, ku2: qtx.Qslotku): QConn {
    const c1 = qconnWithKu(c, ku2);
    if ((qtx.qslotkuRxFails(ku2) >= qtx.qslotkuIntegLimit(ku2))) {
      return fail(c1, 15n, "AEAD_LIMIT_REACHED");
    } else {
      return c1;
    }
  }

  /**
   * Unprotect a 1-RTT packet with SecretSlot RFC 9001 Section 6 Key Update, Section 6.4/6.5 bounded prev-phase keys,
   * and Section 6.6 AEAD integrity limit enforcement (AEAD_LIMIT_REACHED = 0x0f).
   */
  // local
  function on1rttPacket(c0: QConn, pkt: string, h: QHdr, now: bigint): QConn {
    const c = expirePrevKu(c0, now);
    const sp = qconnSp2(c);
    const res = qtx.skuUnprotect1rtt(qconnKu(c), pkt, qhdrPnoff(h), qhdrEnd(h), qspaceLargestRx(sp));
    const st = qtx.skuopenresStatus(res);
    const ku2 = qtx.skuopenresKu(res);
    if ((st === 0n)) {
      return openFailed(c, ku2);
    } else if (((st === 2n) && (!(qconnState(c) === 1n)))) {
      return fail(c, 14n, "KEY_UPDATE_ERROR");
    } else if (((st === 2n) && al_truthy(reservedSet(null, qtx.skuopenresB0(res))))) {
      return fail(c, 10n, "reserved header bits set");
    } else if (((st === 2n) &&
      al_truthy(quicPnWindowDup(qspaceRxRanges(sp), qspaceRxFloor(sp), qtx.skuopenresPn(res))))) {
      return c;
    } else {
      return acceptPacket(commit1rttKu(c, res, st, ku2, now), 2n, h, makeQpacket(qtx.skuopenresPn(res), qtx.skuopenresPayload(res), qtx.skuopenresB0(res)), now);
    }
  }

  /** Total bytes currently held in pre-authentication early 1-RTT packet buffer. */
  // local
  function listByteSum(xs: readonly string[], acc: bigint): bigint {
    if ((xs === null)) {
      return acc;
    } else {
      return listByteSum(tail(xs), al_wrap((acc + al_len(head(xs)))));
    }
  }

  /**
   * Decrypt and process one packet (pkt starts at the packet; h parsed from it); a client drops server
   * Initials with a non-empty token (RFC 9000 Section 17.2.2).
   */
  // local
  function onPacket(c: QConn, pkt: string, h: QHdr, now: bigint): QConn {
    const i = ((!al_truthy(qhdrLong(h))) ? 2n : ((qhdrPtype(h) === 0n) ? 0n : ((qhdrPtype(h) === 2n) ? 1n : -1n)));
    const dcid = qhdrDcid(h);
    const dcidOk = al_or(
      qcc.cidsHasLocal(qconnCids(c), dcid),
      () => (al_bool((!al_truthy(qconnClient(c)))) && (al_bool((i < 2n)) && al_equal(dcid, qconnOdcid(c))))
    );
    if (((i < 0n) ||
      (!al_truthy(dcidOk)) ||
      (al_truthy(qconnClient(c)) && (i === 0n) && (al_len(qhdrToken(h)) > 0n)))) {
      return c;
    } else {
      const sp = cspace(c, i);
      if (((i === 2n) && (!al_truthy(qconnClient(c))) && (qconnState(c) === 0n))) {
        if (((al_len(qconnEarly(c)) < 16n) &&
          (al_len(pkt) <= 1500n) &&
          (al_wrap((listByteSum(qconnEarly(c), 0n) + al_len(pkt))) <= 16384n))) {
          return qconnWithEarly(c, append(qconnEarly(c), [pkt]));
        } else {
          return c;
        }
      } else if (((i === 2n) && al_truthy(qtx.skuLiveP(qconnKu(c))))) {
        return on1rttPacket(c, pkt, h, now);
      } else if (al_truthy(keysOk(qspaceRx(sp)))) {
        const up = unprotectAny(qhsCipher(qconnHs(c)), pkt, h, qspaceRx(sp), qspaceLargestRx(sp));
        if ((up === null)) {
          return c;
        } else {
          return acceptPacket(c, i, h, up, now);
        }
      } else {
        return c;
      }
    }
  }

  /** Server: 1-RTT packets that arrived before the handshake completed. */
  // local
  function replayEarly(c: QConn, xs: readonly string[], now: bigint): QConn {
    if (((xs === null) || al_truthy(connDone(c)))) {
      return c;
    } else {
      const h = quicParseHeader(head(xs), 8n);
      return replayEarly(((h === null) ? c : onPacket(c, head(xs), h, now)), tail(xs), now);
    }
  }

  /**
   * Process every coalesced packet in a datagram; a packet that would not advance strictly past its
   * packet number offset (or past the datagram) ends processing, so the loop always terminates.
   */
  // local
  function pktLoop(c: QConn, d: string, now: bigint): QConn {
    if (((al_len(d) === 0n) || al_truthy(connDone(c)))) {
      return c;
    } else {
      const h = quicParseHeader(d, 8n);
      if ((h === null)) {
        return c;
      } else {
        const end = qhdrEnd(h);
        if (((end <= qhdrPnoff(h)) || (end <= 0n) || (end > al_len(d)))) {
          return c;
        } else {
          return pktLoop(onPacket(c, al_sub(d, 0n, end), h, now), al_sub(d, end, al_len(d)), now);
        }
      }
    }
  }

  /** Find a PATH_RESPONSE matching want in fs. */
  // local
  function hasPathResp(fs: readonly QFrame[], want: string): boolean {
    return (
      (!(fs === null))
        ? al_or(
          (() => {
            const __xar_m = head(fs);
            if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FPathResponse")) {
              const d = __xar_m.data;
              return ctEq(d, want);
            }
            return null;
          })(),
          () => hasPathResp(tail(fs), want)
        )
        : null
    );
  }

  /** Extract the first PATH_CHALLENGE token in fs, or "". */
  // local
  function firstPathChal(fs: readonly QFrame[]): string {
    if ((fs === null)) {
      return "";
    } else {
      const __xar_m = head(fs);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FPathChallenge")) {
        const d = __xar_m.data;
        return d;
      }
      return firstPathChal(tail(fs));
    }
  }

  /**
   * Handle an authenticated 1-RTT datagram from a new peer address (RFC 9000 Section 9):
   * drop unauthenticated or replayed (duplicate PN) packets before touching candidate state, promote on
   * matching PATH_RESPONSE (resetting CC/RTT on IP change per Section 9.4), else probe padded to 1200 B
   * when the 3x anti-amplification budget allows (RFC 9000 Section 8.2.1).
   */
  // local
  function onMigDgram(c: QConn, d: string, ip: string, port: bigint, now: bigint): QConn {
    if ((!(qconnState(c) === 1n))) {
      return c;
    } else {
      const h = quicParseHeader(d, 8n);
      if (((h === null) ||
        al_truthy(qhdrLong(h)) ||
        (!(al_truthy(qcc.cidsHasLocal(qconnCids(c), qhdrDcid(h))))) ||
        (!al_truthy(qtx.skuLiveP(qconnKu(c)))))) {
        return c;
      } else {
        const cEx = expirePrevKu(c, now);
        const sp2 = qconnSp2(cEx);
        const res = qtx.skuUnprotect1rtt(qconnKu(cEx), d, qhdrPnoff(h), qhdrEnd(h), qspaceLargestRx(sp2));
        const st = qtx.skuopenresStatus(res);
        const ku2 = qtx.skuopenresKu(res);
        if ((st === 0n)) {
          return openFailed(cEx, ku2);
        } else if (al_truthy(reservedSet(null, qtx.skuopenresB0(res)))) {
          return fail(cEx, 10n, "reserved header bits set");
        } else if (al_truthy(quicPnWindowDup(qspaceRxRanges(sp2), qspaceRxFloor(sp2), qtx.skuopenresPn(res)))) {
          return cEx;
        } else {
          const up = makeQpacket(qtx.skuopenresPn(res), qtx.skuopenresPayload(res), qtx.skuopenresB0(res));
          const fs = quicDecodeFrames(qpacketPayload(up));
          if ((fs === null)) {
            return fail(cEx, 7n, "frame encoding error");
          } else {
            const c0 = commit1rttKu(cEx, res, st, ku2, now);
            const sp2b = qconnSp2(c0);
            const p0 = qconnPath(c0);
            if ((al_equal(ip, qcc.qpathIp(p0)) &&
              (port === qcc.qpathPort(p0)) &&
              (al_len(qcc.qpathChallenge(p0)) > 0n) &&
              al_truthy(hasPathResp(fs, qcc.qpathChallenge(p0))))) {
              const c1 = qconnWithCc(c0, qcc.cubicOnPathChange(qconnCc(c0), qconnIp(c0), ip));
              return acceptPacket(qconnWithPath(qconnWithPort(qconnWithIp(c1, ip), port), qcc.pathClear(p0)), 2n, h, up, now);
            } else {
              const p1 = qcc.pathStartProbe(p0, ip, port, al_len(d), now);
              const rchal = firstPathChal(fs);
              const pfs = (
                (al_len(rchal) > 0n)
                  ? [FPathResponse(rchal), FPathChallenge(qcc.qpathChallenge(p1))]
                  : [FPathChallenge(qcc.qpathChallenge(p1))]
              );
              const kuM = qconnKu(c0);
              const canSeal = al_bool((qtx.qslotkuTxPkts(kuM) < al_wrap((qtx.qslotkuConfLimit(kuM) - 1n))));
              const pn = qspaceNextPn(sp2b);
              const pr = (
                al_truthy(canSeal)
                  ? qtx.skuMigFinishProbe(p1, kuM, qconnDcid(c0), pn, qspaceLargestAcked(sp2b), quicEncodeFrames(pfs))
                  : cons(p1, null)
              );
              const c1 = (
                al_truthy(tail(pr))
                  ? qconnWithKu(cset(c0, 2n, qspaceWithNextPn(sp2b, al_wrap((pn + 1n)))), qtx.skuIncTxPkts(kuM))
                  : c0
              );
              return acceptPacket(qconnWithPath(c1, head(pr)), 2n, h, up, now);
            }
          }
        }
      }
    }
  }

  /** Entry point for a datagram from the network; closing connections answer with CONNECTION_CLOSE. */
  // local
  function onDgram(c: QConn, d: string, ip: string, port: bigint, now: bigint): QConn {
    if ((!(al_equal(ip, qconnIp(c)) && (port === qconnPort(c))))) {
      return onMigDgram(c, d, ip, port, now);
    } else if ((qconnState(c) === 2n)) {
      const c1 = qconnWithRxBytes(c, al_wrap((qconnRxBytes(c) + al_len(d))));
      if ((qconnCloseResends(c1) < 3n)) {
        return qconnWithCloseDue(c1, true);
      } else {
        return c1;
      }
    } else if ((qconnState(c) === 3n)) {
      return c;
    } else {
      const c0 = (al_truthy(qconnValidated(c)) ? c : qconnWithRxBytes(c, al_wrap((qconnRxBytes(c) + al_len(d)))));
      const c1 = pktLoop(c0, d, now);
      if (((qconnState(c1) === 1n) && (!al_truthy(qconnClient(c1))) && (!(qconnEarly(c1) === null)))) {
        return replayEarly(qconnWithEarly(c1, null), qconnEarly(c1), now);
      } else {
        return c1;
      }
    }
  }

  /** Process a batch of datagrams returned by udp-recv-batch. */
  // local
  function onDgrams(c: QConn, ds: readonly [string, [string, readonly bigint[]]][], now: bigint): QConn {
    if ((ds === null)) {
      return c;
    } else {
      const it = head(ds);
      return onDgrams(onDgram(c, it[0], it[1][0], head(it[1][1]), now), tail(ds), now);
    }
  }

  /** Build a fresh offline connection for deterministic quic-debug-* test hooks. */
  // local
  function debugConn(client: boolean, ip: string, port: bigint, cfg: QuicConfig, seed: string): QConn {
    return newConn(client, -1n, ip, port, "peerscid", "ourscid1", "origdcid", cfg, seed, 0n, null, 0n, null, null);
  }

  /**
   * Test hook: process frames as the payload of one packet in space i of a fresh connection (space 2
   * starts established) and report (err-code close-space streams rx-data buffered-bytes chunks
   * contiguous-offset accept-queue app-pending rx-max-data).
   */
  export function quicDebugFrames(cfg: QuicConfig, client: boolean, i: bigint, fs: readonly QFrame[]): readonly bigint[] {
    const c0 = debugConn(client, "", 0n, cfg, sha256("acr_quic debug"));
    const c = framesLoop(((i === 2n) ? qconnWithState(c0, 1n) : c0), i, fs, 0n);
    const sp = cspace(c, i);
    const cr = qspaceCryptoRx(sp);
    const tot = streamTotalsMap(qconnStreams(c), mapKeys(qconnStreams(c)), 0n, 0n, 0n);
    return [
      qconnErrCode(c),
      closeSpace(c),
      al_len(qconnStreams(c)),
      qflowRxData(qconnFlow(c)),
      al_wrap((nth(0n, tot) + ckBytes(cr))),
      al_wrap((nth(1n, tot) + ckCount(cr))),
      al_wrap((nth(2n, tot) + qspaceCryptoRxOff(sp))),
      al_len(qconnNewStreams(c)),
      al_len(qspacePending(qconnSp2(c))),
      qflowRxMaxData(qconnFlow(c))
    ];
  }

  /**
   * Test hook: abort (twice when abort, taking in-order then out-of-order STREAM data in between) bidi stream 0 of a fresh
   * client, its "GET" request buffered or sent with FIN (sent), then consume n bytes; return the frames queued for 1-RTT.
   */
  export function quicDebugAbort(cfg: QuicConfig, sent: boolean, abort: boolean, n: bigint): readonly QFrame[] {
    const st = qstreamWithTxFin(newStream(0n, 65536n, 65536n), true);
    const c0 = putStream(qconnWithState(debugConn(true, "", 0n, cfg, sha256("acr_quic debug")), 1n), (
      al_truthy(sent)
        ? qstreamWithTxFinSent(qstreamWithTxOff(st, 3n), true)
        : qtx.streamAppendTx(st, "GET", true)
    ));
    const c1 = (
      al_truthy(abort)
        ? abortStream(streamRx(streamRx(abortStream(c0, 0n, 268n), 0n, 0n, "ab", null), 0n, 10n, "xy", null), 0n, 268n)
        : c0
    );
    return qspacePending(qconnSp2((qconnStreams(c1).has(0n) ? consumeCredit(c1, (qconnStreams(c1).get(0n) ?? null), n) : c1)));
  }

  /**
   * Feed datagrams into conn (from its peer address) one at a time, recording (err-code ack-pending recv)
   * after each and clearing ack-pending as a flush would.
   */
  // local
  function debugDgramsLoop(c: QConn, i: bigint, ds: readonly string[], acc: readonly (readonly bigint[])[]): readonly (readonly bigint[])[] {
    if ((ds === null)) {
      return reverse(acc);
    } else {
      const c1 = onDgram(c, head(ds), qconnIp(c), qconnPort(c), 0n);
      const sp = cspace(c1, i);
      return debugDgramsLoop(cset(c1, i, qspaceWithAckPending(sp, null)), i, tail(ds), cons([qconnErrCode(c1), (al_truthy(qspaceAckPending(sp)) ? 1n : 0n), qcntRecv(qconnCnt(c1))], acc));
    }
  }

  /**
   * Test hook: run raw datagrams through the receive path of a fresh connection (scid "ourscid1",
   * original DCID "origdcid", Initial keys only) and report (err-code ack-pending recv-count) of space i
   * after each datagram.
   */
  export function quicDebugDgrams(cfg: QuicConfig, client: boolean, i: bigint, ds: readonly string[]): readonly (readonly bigint[])[] {
    return debugDgramsLoop(debugConn(client, "", 0n, cfg, sha256("acr_quic debug")), i, ds, null);
  }

  /**
   * Packets pn, pn+step, ... below hi added to st: packet pn has 1000 + 50 * (pn mod 5) bytes, was sent at
   * time 10 + pn and carries MAX_DATA pn.
   */
  // local
  function debugSent(pn: bigint, hi: bigint, step: bigint, st: Senttree<QFrame>): Senttree<QFrame> {
    if ((pn >= hi)) {
      return st;
    } else {
      return debugSent(al_wrap((pn + step)), hi, step, snPut(
        st,
        makeQsent(
          pn,
          al_wrap((10n + pn)),
          al_wrap((1000n + al_wrap((50n * al_mod(pn, 5n))))),
          [FMaxData(pn)]
        )
      ));
    }
  }

  /** Order-sensitive digest of queued MAX_DATA frames: the sum of (position + 1) * limit. */
  // local
  function pendingDigest(fs: readonly QFrame[], i: bigint, acc: bigint): bigint {
    if ((fs === null)) {
      return acc;
    } else {
      return pendingDigest(tail(fs), al_wrap((i + 1n)), (() => {
        const __xar_m = head(fs);
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FMaxData")) {
          const v = __xar_m.limit;
          return al_wrap((acc + al_wrap((al_wrap((i + 1n)) * v))));
        }
        return acc;
      })());
    }
  }

  /** Run k PTO expiries. */
  // local
  function debugPtos(c: QConn, k: bigint): QConn {
    if ((k <= 0n)) {
      return c;
    } else {
      return debugPtos(onPto(c), al_wrap((k - 1n)));
    }
  }

  /** Test hook: feed an ACK into an established connection with n/step packets in flight, then run PTOs. */
  export function quicDebugAcks(cfg: QuicConfig, n: bigint, step: bigint, fs: readonly QFrame[], now: bigint, ptos: bigint): readonly bigint[] {
    const sec = sha256("acr_quic debug acks");
    const c0 = qconnWithKu(
      qconnWithState(debugConn(null, "", 0n, cfg, sha256("acr_quic debug")), 1n),
      qtx.skuInit(qc.cipherChacha20Poly1305(), sec, sec)
    );
    const sp = cspace(c0, 2n);
    const sent = debugSent(0n, n, imax(step, 1n), sntip());
    const c1 = qconnWithCc(
      cset(c0, 2n, qspaceWithNextPn(qspaceWithSent(sp, sent), n)),
      qcongWithBif(qconnCc(c0), sentBytes(snAll(sent, null), 0n))
    );
    const c = debugPtos(framesLoop(c1, 2n, fs, now), ptos);
    const sp2 = cspace(c, 2n);
    const left = snAll(qspaceSent(sp2), null);
    const ptoDl = ptoDeadline(c, 2n);
    const _w = qtx.skuWipeBang(qconnKu(c));
    return [
      qconnErrCode(c),
      al_len(left),
      qcongBif(qconnCc(c)),
      qspaceLargestAcked(sp2),
      qcongCwnd(qconnCc(c)),
      qcntLost(qconnCnt(c)),
      al_len(qspacePending(sp2)),
      pnSum(left, 0n),
      lossDeadline(c, 2n),
      ptoDl,
      pendingDigest(qspacePending(sp2), 0n, 0n)
    ];
  }

  /** Feed (dgram . (ip . port)) migration test datagrams into c. */
  // local
  function debugMigLoop(c: QConn, ds: readonly [string, [string, bigint]][], now: bigint): QConn {
    if ((ds === null)) {
      return c;
    } else {
      const x = head(ds);
      return debugMigLoop(onDgram(c, x[0], x[1][0], x[1][1], now), tail(ds), al_wrap((now + 1000n)));
    }
  }

  /** Test hook: run 1-RTT migration on a seeded path; return (ip port cwnd srtt challenge probe-len). */
  export function quicDebugMig(cfg: QuicConfig, seed: string, ds: readonly [string, [string, bigint]][]): readonly string[] {
    const sec = sha256("acr_quic debug mig");
    const cc0 = qcongWithSrtt(qcongWithCwnd(qcc.cubicNewCong(), 60000n), 20000000n);
    const c00 = debugConn(null, "10.0.0.1", 4433n, cfg, seed);
    const c0 = qconnWithHs(
      qconnWithCc(
        qconnWithKu(qconnWithState(c00, 1n), qtx.skuInit(qc.cipherChacha20Poly1305(), sec, sec)),
        cc0
      ),
      qhsWithCipher(qconnHs(c00), qc.cipherChacha20Poly1305())
    );
    const c = debugMigLoop(c0, ds, 1000n);
    const _w = qtx.skuWipeBang(qconnKu(c));
    return [
      qconnIp(c),
      al_str(qconnPort(c)),
      al_str(qcongCwnd(qconnCc(c))),
      al_str(qcongSrtt(qconnCc(c))),
      qcc.qpathChallenge(qconnPath(c)),
      al_str(al_len(qcc.qpathProbe(qconnPath(c))))
    ];
  }

  /** Test hook: exercise 1-RTT Key Update, migration AEAD limits, build-packet short-circuit, and MTU cap. */
  export function quicDebugKu(cfg: QuicConfig, cipher: bigint, txSec: string, rxSec: string, st0: bigint, integLim: bigint, confLim: bigint, mode: bigint, ds: readonly [string, [string, bigint]][]): readonly bigint[] {
    const ku0 = qtx.qslotkuWithConfLimit(
      qtx.qslotkuWithIntegLimit(qtx.skuInit(cipher, txSec, rxSec), integLim),
      confLim
    );
    const c00 = debugConn(al_bool((st0 === 0n)), "10.0.0.1", 4433n, cfg, sha256("debug-ku"));
    const c0 = qconnWithFlow(
      qconnWithKu(qconnWithHs(qconnWithState(c00, st0), qhsWithCipher(qconnHs(c00), cipher)), ku0),
      qflowWithPeerMaxUdp(qflowWithPeerMaxData(qconnFlow(c00), 65536n), 65527n)
    );
    const res = ((mode === 0n) ? cons(debugMigLoop(c0, ds, 1000n), "") : ((mode === 1n) ? buildPacket(qconnWithKu(c0, qtx.qslotkuWithTxPkts(ku0, confLim)), 2n, [FPing()], 1000n) : (() => {
      const c1 = qconnWithSendq(
        putStream(c0, qtx.streamAppendTx(newStream(1n, 65536n, 65536n), zeros(2000n), null)),
        [1n]
      );
      const np = nextPacket(c1, 2n);
      return buildPacket(np[0], 2n, np[1], 1000n);
    })()));
    const ku = qconnKu(head(res));
    const out = [
      qconnErrCode(head(res)),
      qtx.qslotkuRxPhase(ku),
      qtx.qslotkuTxPhase(ku),
      qtx.qslotkuUpdates(ku),
      qtx.qslotkuRxFails(ku),
      qtx.qslotkuTxPkts(ku),
      qspaceNextPn(qconnSp2(head(res))),
      al_len(tail(res))
    ];
    const _w = qtx.skuWipeBang(ku);
    return out;
  }

  /** ACK frame for the received ranges of a space. */
  // local
  function makeAck(sp: QSpace): QFrame {
    return FAck(0n, takeRanges(qspaceRxRanges(sp), 16n, null));
  }

  /** Take queued frames in order while they fit in room bytes; returns (taken-reversed . rest). */
  // local
  function takePending(fs: readonly QFrame[], room: bigint, acc: readonly QFrame[]): [readonly QFrame[], readonly QFrame[]] {
    if ((fs === null)) {
      return cons(acc, null);
    } else {
      const n = al_len(quicEncodeFrame(head(fs)));
      if ((n > room)) {
        return cons(acc, fs);
      } else {
        return takePending(tail(fs), al_wrap((room - n)), cons(head(fs), acc));
      }
    }
  }

  /** Pack STREAM frames round-robin; blocked streams rejoin on MAX_DATA or MAX_STREAM_DATA. */
  // local
  function fillStreams(c: QConn, room: bigint, acc: readonly QFrame[], tries: bigint): [QConn, readonly QFrame[]] {
    const q = qconnSendq(c);
    if (((q === null) || (room < 48n) || (tries > 64n))) {
      return cons(c, acc);
    } else {
      const sid = head(q);
      const rest = tail(q);
      if ((!qconnStreams(c).has(sid))) {
        return fillStreams(qconnWithSendq(c, rest), room, acc, tries);
      } else {
        const fs = qtx.fillOneStream((qconnStreams(c).get(sid) ?? null), qconnFlow(c), sid, room);
        if ((!al_truthy(qtx.fillstepOk(fs)))) {
          return fillStreams(qconnWithSendq(c, rest), room, acc, al_wrap((tries + 1n)));
        } else {
          const nq = (al_truthy(qtx.fillstepMore(fs)) ? append(rest, [sid]) : rest);
          const c1 = qconnWithFlow(qconnWithSendq(putStream(c, qtx.fillstepSt(fs)), nq), qtx.fillstepFl(fs));
          const c2 = (al_truthy(qtx.fillstepFin(fs)) ? maybeGc(c1, sid) : c1);
          return fillStreams(c2, al_wrap((room - qtx.fillstepUsed(fs))), cons(FStream(sid, qtx.fillstepOff(fs), qtx.fillstepData(fs), qtx.fillstepFin(fs)), acc), tries);
        }
      }
    }
  }

  /**
   * Choose the frames of the next packet in space i: ACK first, then queued frames, then stream data,
   * with ack-eliciting content limited by the congestion window unless PTO probes are owed.
   */
  // local
  function nextPacket(c: QConn, i: bigint): [QConn, readonly QFrame[]] {
    const sp = cspace(c, i);
    const cc = qconnCc(c);
    const ack = (al_truthy(qspaceAckPending(sp)) ? [makeAck(sp)] : null);
    const baseRoom = (
      (i === 2n)
        ? qtx.appFrameRoom(quicconfigMaxDgram(qconnCfg(c)), qflowPeerMaxUdp(qconnFlow(c)))
        : 1080n
    );
    const room = al_wrap((baseRoom - ((ack === null) ? 0n : al_len(quicEncodeFrame(head(ack))))));
    const can = (al_bool((qcongProbes(cc) > 0n)) || al_bool((al_wrap((qcongBif(cc) + 1200n)) <= qcongCwnd(cc))));
    const tp = (
      ((!al_truthy(can)) || (qspacePending(sp) === null))
        ? cons(null, qspacePending(sp))
        : takePending(qspacePending(sp), room, null)
    );
    const taken = tp[0];
    const c0 = (
      ((ack === null) && (taken === null))
        ? c
        : cset(c, i, qspaceWithPending(qspaceWithAckPending(sp, null), tp[1]))
    );
    const dpr = countPathResps(taken, 0n);
    const c1 = ((dpr > 0n) ? qconnWithPathResps(c0, imax(0n, al_wrap((qconnPathResps(c0) - dpr)))) : c0);
    const fr = (
      (al_truthy(can) && (i === 2n) && (qconnState(c) === 1n) && (!(qconnSendq(c1) === null)))
        ? fillStreams(c1, al_wrap((room - ((taken === null) ? 0n : al_len(quicEncodeFrames(taken))))), null, 0n)
        : cons(c1, null)
    );
    return cons(fr[0], append(ack, reverse(taken), reverse(fr[1])));
  }

  /** True when fs contains PATH_CHALLENGE or PATH_RESPONSE (must be padded to 1200 B per RFC 9000 Section 8.2.1). */
  // local
  function hasPathFrame(fs: readonly QFrame[]): boolean {
    if ((fs === null)) {
      return null;
    } else {
      const __xar_m = head(fs);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FPathChallenge")) {
        return true;
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FPathResponse")) {
        return true;
      }
      return hasPathFrame(tail(fs));
    }
  }

  /**
   * Protect frames as the next packet of space i (reserving 1 packet for terminal close at conf-limit - 1)
   * and flag client Initial discard upon sending the first Handshake packet (RFC 9001 Section 4.9.1).
   */
  // local
  function buildPacket(c0: QConn, i: bigint, fs: readonly QFrame[], now: bigint): [QConn, string] {
    const ku0 = qconnKu(c0);
    const c = (
      ((i === 2n) && (qtx.qslotkuTxPkts(ku0) >= al_wrap((qtx.qslotkuConfLimit(ku0) - 1n))))
        ? (
          al_truthy(qtx.skuCanInitiate(ku0, qspaceLargestAcked(qconnSp2(c0))))
            ? rotateTxKeys(c0)
            : fail(c0, 15n, "AEAD_LIMIT_REACHED")
        )
        : c0
    );
    if (al_truthy(connDone(c))) {
      return cons(c, "");
    } else {
      const sp = cspace(c, i);
      const pn = qspaceNextPn(sp);
      const elic = framesEliciting(fs);
      const tx = qspaceTx(sp);
      const rawFs = quicEncodeFrames(fs);
      const pkt = (
        (i === 2n)
          ? qtx.skuProtect1rtt(
            qconnKu(c),
            qconnDcid(c),
            pn,
            qspaceLargestAcked(sp),
            rawFs,
            (al_truthy(hasPathFrame(fs)) ? ampOk(c, 1200n) : null)
          )
          : qtx.protectSpacePkt(
            i,
            qhsCipher(qconnHs(c)),
            0n,
            qconnDcid(c),
            qconnScid(c),
            pn,
            qspaceLargestAcked(sp),
            rawFs,
            qkeysKey(tx),
            qkeysIv(tx),
            qkeysHp(tx),
            null
          )
      );
      const cnt = qconnCnt(c);
      const app = ((i === 2n) ? elic : null);
      const every = quicconfigDropEvery(qconnCfg(c));
      const drop = (
        al_truthy(app)
          ? (al_bool((every > 0n)) && al_bool((al_mod(qcntAppElic(cnt), every) === al_wrap((every - 1n)))))
          : null
      );
      const cc = qconnCc(c);
      const sp2 = qspaceWithNextPn(
        (
          al_truthy(elic)
            ? qspaceWithSent(sp, snPut(qspaceSent(sp), makeQsent(pn, now, al_len(pkt), fs)))
            : sp
        ),
        al_wrap((pn + 1n))
      );
      const cc2 = (
        al_truthy(elic)
          ? qcongWithProbes(
            qcongWithBif(cc, al_wrap((qcongBif(cc) + al_len(pkt)))),
            imax(0n, al_wrap((qcongProbes(cc) - 1n)))
          )
          : cc
      );
      const cnt2 = qcntWithDropped(
        qcntWithAppElic(
          qcntWithSent(cnt, al_wrap((qcntSent(cnt) + 1n))),
          al_wrap((qcntAppElic(cnt) + (al_truthy(app) ? 1n : 0n)))
        ),
        al_wrap((qcntDropped(cnt) + (al_truthy(drop) ? 1n : 0n)))
      );
      const c1 = ((i === 2n) ? qconnWithKu(c, qtx.skuIncTxPkts(qconnKu(c))) : c);
      const c2 = (
        (al_truthy(qconnClient(c1)) && (i === 1n) && al_truthy(keysOk(qspaceTx(qconnSp0(c1)))))
          ? qconnWithDiscard(c1, (qconnDiscard(c1) | 1n))
          : c1
      );
      return cons(
        addTx(qconnWithCnt(qconnWithCc(cset(c2, i, sp2), cc2), cnt2), al_len(pkt)),
        (al_truthy(drop) ? "" : pkt)
      );
    }
  }

  /** Transmit accumulated burst acc via GSO/sendmmsg and update QGso only when telemetry changed. */
  // local
  /** @caps !io */
  function flushGso(c: QConn, acc: readonly string[]): QConn {
    if ((acc === null)) {
      return c;
    } else {
      const g0 = qconnGso(c);
      const g1 = qtx.txGsoSend(qconnFd(c), qconnIp(c), qconnPort(c), acc, g0);
      if ((al_eq(qtx.qgsoOk(g0), qtx.qgsoOk(g1)) && (qtx.qgsoBursts(g0) === qtx.qgsoBursts(g1)))) {
        return c;
      } else {
        return qconnWithGso(c, g1);
      }
    }
  }

  /** Collect packets for space i up to burst cap and transmit via UDP_SEGMENT GSO with sendmmsg fallback. */
  // local
  /** @caps !io */
  function flushBatch(c: QConn, i: bigint, now: bigint, n: bigint, lim: bigint, acc: readonly string[]): QConn {
    if (((n >= lim) ||
      al_truthy(connDone(c)) ||
      (!(al_truthy(spaceTxOk(c, i)))) ||
      (!(al_truthy(ampOk(c, maxPkt())))))) {
      return flushGso(c, acc);
    } else {
      const r = nextPacket(c, i);
      const fs = r[1];
      if ((fs === null)) {
        return flushGso(r[0], acc);
      } else {
        const bp = buildPacket(r[0], i, fs, now);
        return flushBatch(bp[0], i, now, al_wrap((n + 1n)), lim, ((al_len(bp[1]) > 0n) ? cons(bp[1], acc) : acc));
      }
    }
  }

  /** Send packets in space i honouring CUBIC paced burst cap and anti-amplification budget. */
  // local
  /** @caps !io */
  function flushSpace(c: QConn, i: bigint, now: bigint, n: bigint): QConn {
    if ((!(al_truthy(spaceTxOk(c, i))))) {
      return c;
    } else {
      return flushBatch(c, i, now, n, ((i === 2n) ? qcc.cubicBurstCap(qconnCc(c)) : 16n), null);
    }
  }

  /** Send any pending migration PATH_CHALLENGE/PATH_RESPONSE probe to the candidate peer address. */
  // local
  /** @caps !io */
  function flushMigProbe(c: QConn): QConn {
    const p = qconnPath(c);
    const pkt = qcc.qpathProbe(p);
    if ((al_len(pkt) === 0n)) {
      return c;
    } else {
      acr_net.acrUdpSendToOpt(qconnFd(c), qcc.qpathIp(p), qcc.qpathPort(p), pkt, 0n);
      return qconnWithPath(c, qcc.qpathWithProbe(p, ""));
    }
  }

  /** Discard the spaces flagged by the handshake once their final ACKs went out (no copy when none is flagged). */
  // local
  function applyDiscards(c: QConn): QConn {
    const d = qconnDiscard(c);
    const c1 = (((d & 1n) === 1n) ? discardSpace(c, 0n) : c);
    const c2 = (((d & 2n) === 2n) ? discardSpace(c1, 1n) : c1);
    if ((d === 0n)) {
      return c;
    } else {
      return qconnWithDiscard(c2, 0n);
    }
  }

  /** Transmit everything that is ready in all spaces; closing connections only repeat their close. */
  // local
  /** @caps !io */
  function flush(c: QConn, now: bigint): QConn {
    if ((qconnState(c) === 3n)) {
      return c;
    } else if ((qconnState(c) === 2n)) {
      if ((!al_truthy(qconnCloseDue(c)))) {
        return c;
      } else if ((!(al_truthy(ampOk(c, al_len(qconnCloseDgram(c))))))) {
        return qconnWithCloseDue(c, null);
      } else {
        acr_net.acrUdpSendToOpt(qconnFd(c), qconnIp(c), qconnPort(c), qconnCloseDgram(c), 0n);
        return addTx(qconnWithCloseResends(qconnWithCloseDue(c, null), al_wrap((qconnCloseResends(c) + 1n))), al_len(qconnCloseDgram(c)));
      }
    } else {
      return applyDiscards(flushSpace(flushSpace(flushSpace(flushMigProbe(c), 0n, now, 0n), 1n, now, 0n), 2n, now, 0n));
    }
  }

  /** Highest space with send keys, preferring 1-RTT for application closes. */
  // local
  function closeSpace(c: QConn): bigint {
    return qtx.closeSpaceIdx(
      keysOk(qspaceTx(qconnSp0(c))),
      keysOk(qspaceTx(qconnSp1(c))),
      qtx.skuLiveP(qconnKu(c)),
      qconnState(c)
    );
  }

  /** Send CONNECTION_CLOSE immediately and enter the closing state, enforcing the 1-RTT AEAD send budget. */
  // local
  /** @caps !io */
  function localClose(c: QConn, app: boolean, code: bigint, reason: string, now: bigint): QConn {
    const i = closeSpace(c);
    const f = (
      (al_truthy(app) && (i === 2n))
        ? FConnClose(true, code, 0n, reason)
        : FConnClose(null, (al_truthy(app) ? 12n : code), 0n, reason)
    );
    const sp = ((i < 0n) ? cspace(c, 0n) : cspace(c, i));
    const tx = qspaceTx(sp);
    const ku = qconnKu(c);
    const inBudget = (al_bool((!(i === 2n))) || al_bool((qtx.qslotkuTxPkts(ku) < qtx.qslotkuConfLimit(ku))));
    const pkt = (
      al_truthy(inBudget)
        ? (
          (i === 2n)
            ? qtx.skuProtect1rtt(
              ku,
              qconnDcid(c),
              qspaceNextPn(sp),
              qspaceLargestAcked(sp),
              quicEncodeFrame(f),
              null
            )
            : qtx.protectSpacePkt(
              i,
              qhsCipher(qconnHs(c)),
              0n,
              qconnDcid(c),
              qconnScid(c),
              qspaceNextPn(sp),
              qspaceLargestAcked(sp),
              quicEncodeFrame(f),
              qkeysKey(tx),
              qkeysIv(tx),
              qkeysHp(tx),
              null
            )
        )
        : ""
    );
    const sendable = ((al_len(pkt) > 0n) ? ampOk(c, al_len(pkt)) : null);
    const _s = (
      al_truthy(sendable)
        ? acr_net.acrUdpSendToOpt(qconnFd(c), qconnIp(c), qconnPort(c), pkt, 0n)
        : null
    );
    const c1 = (((i === 2n) && (al_len(pkt) > 0n)) ? qconnWithKu(c, qtx.skuIncTxPkts(ku)) : c);
    return addTx(qconnWithLocalCode(qconnWithCloseDgram(qconnWithState(c1, 2n), pkt), code), (al_truthy(sendable) ? al_len(pkt) : 0n));
  }

  /** Result of a read attempt: status 0 nothing yet, 1 data/FIN delivered, 2 error. */
  export interface RdRes {
    readonly c: QConn;
    readonly status: bigint;
    readonly data: string;
    readonly fin: boolean;
  }

  /** Raise the receive windows after the application consumed n bytes; a stopped or reset stream gets only MAX_DATA. */
  // local
  function consumeCredit(c: QConn, st: Qstream, n: bigint): QConn {
    const cfg = qconnCfg(c);
    const w = ((qstreamRxReset(st) === -1n) ? quicconfigMaxStreamData(cfg) : 0n);
    const r = flowConsumeCredit(st, qconnFlow(c), w, quicconfigMaxData(cfg), n);
    const c1 = qconnWithFlow(putStream(c, creditresSt(r)), creditresFl(r));
    const c2 = (
      (creditresSmax(r) > 0n)
        ? queueFrame(c1, 2n, FMaxStreamData(qstreamId(st), creditresSmax(r)))
        : c1
    );
    if ((creditresCmax(r) > 0n)) {
      return queueFrame(c2, 2n, FMaxData(creditresCmax(r)));
    } else {
      return c2;
    }
  }

  /** Deliver everything readable on stream sid. */
  // local
  function readReady(c: QConn, sid: bigint): RdRes {
    if ((!qconnStreams(c).has(sid))) {
      return makeRdres(c, 2n, "", null);
    } else {
      const st = (qconnStreams(c).get(sid) ?? null);
      const fin = (al_bool((qstreamRxFin(st) >= 0n)) && al_bool((qstreamRxOff(st) === qstreamRxFin(st))));
      if ((qstreamRxReset(st) >= 0n)) {
        return makeRdres(c, 2n, "", null);
      } else if ((qstreamRxReadyLen(st) > 0n)) {
        const p = qtx.pullRxChunks(qstreamRxReady(st), qstreamRxReadyLen(st), fin, 3600n);
        const data = qtx.rxpullData(p);
        const pfin = qtx.rxpullFin(p);
        const st2 = qstreamWithFinDelivered(
          qstreamWithRxReadyLen(qstreamWithRxReady(st, qtx.rxpullRest(p)), qtx.rxpullRestLen(p)),
          pfin
        );
        const c1 = consumeCredit(c, st2, al_len(data));
        return makeRdres((al_truthy(pfin) ? maybeGc(c1, sid) : c1), 1n, data, pfin);
      } else if (al_truthy(fin)) {
        return makeRdres(maybeGc(putStream(c, qstreamWithFinDelivered(st, true)), sid), 1n, "", true);
      } else if ((qconnState(c) >= 2n)) {
        return makeRdres(c, 2n, "", null);
      } else if ((al_truthy(localSid(c, sid)) && al_truthy(uniSid(sid)))) {
        return makeRdres(c, 2n, "", null);
      } else {
        return makeRdres(c, 0n, "", null);
      }
    }
  }

  /** Send a read reply in either QRRpc (for combined open+send+recv) or QRData shape. */
  // local
  /** @caps !actors */
  function replyRead(p: QPend, data: string, fin: boolean, ok: boolean): boolean {
    return send(
      qpendReply(p),
      (
        al_truthy(qpendRpc(p))
          ? QRRpc(qpendTag(p), qpendSid(p), data, fin, ok)
          : QRData(qpendTag(p), data, fin, ok)
      )
    );
  }

  /** Answer or keep pending stream reads (c is returned as is when every waiter keeps waiting). */
  // local
  /** @caps !actors */
  function serviceReads(c: QConn, ps: readonly QPend[], keep: readonly QPend[], now: bigint): QConn {
    if ((ps === null)) {
      if ((al_len(keep) === al_len(qconnReads(c)))) {
        return c;
      } else {
        return qconnWithReads(c, reverse(keep));
      }
    } else {
      const p = head(ps);
      const r = readReady(c, qpendSid(p));
      const st = rdresStatus(r);
      if ((st === 1n)) {
        replyRead(p, rdresData(r), rdresFin(r), true);
        return serviceReads(rdresC(r), tail(ps), keep, now);
      } else if ((st === 2n)) {
        replyRead(p, "", null, null);
        return serviceReads(rdresC(r), tail(ps), keep, now);
      } else if ((qpendDeadline(p) <= now)) {
        replyRead(p, "", null, true);
        return serviceReads(rdresC(r), tail(ps), keep, now);
      } else {
        return serviceReads(rdresC(r), tail(ps), cons(p, keep), now);
      }
    }
  }

  /** Reply to an accept-stream waiter, optionally bundling ready bidi request bytes + FIN (rpc = t). */
  // local
  /** @caps !actors */
  function deliverAccept(c: QConn, p: QPend, sid: bigint): QConn {
    if ((!al_truthy(qpendRpc(p)))) {
      send(qpendReply(p), QRInt(qpendTag(p), sid));
      return c;
    } else {
      const r = (al_truthy(uniSid(sid)) ? makeRdres(c, 0n, "", null) : readReady(c, sid));
      if ((rdresStatus(r) === 1n)) {
        send(qpendReply(p), QRRpc(qpendTag(p), sid, rdresData(r), rdresFin(r), true));
        return rdresC(r);
      } else {
        send(qpendReply(p), QRRpc(qpendTag(p), sid, "", null, true));
        return c;
      }
    }
  }

  /** Hand newly opened peer streams to waiting accept-stream calls. */
  // local
  /** @caps !actors */
  function serviceAccepts(c: QConn, ps: readonly QPend[], keep: readonly QPend[], now: bigint): QConn {
    if ((ps === null)) {
      if ((al_len(keep) === al_len(qconnAccepts(c)))) {
        return c;
      } else {
        return qconnWithAccepts(c, reverse(keep));
      }
    } else {
      const p = head(ps);
      const ns = qconnNewStreams(c);
      if ((!(ns === null))) {
        return serviceAccepts(deliverAccept(qconnWithNewStreams(c, tail(ns)), p, head(ns)), tail(ps), keep, now);
      } else if (((qconnState(c) >= 2n) || (qpendDeadline(p) <= now))) {
        send(
          qpendReply(p),
          (al_truthy(qpendRpc(p)) ? QRRpc(qpendTag(p), -1n, "", null, null) : QRInt(qpendTag(p), -1n))
        );
        return serviceAccepts(c, tail(ps), keep, now);
      } else {
        return serviceAccepts(c, tail(ps), cons(p, keep), now);
      }
    }
  }

  /** Answer handshake completion waiters. */
  // local
  /** @caps !actors */
  function serviceReadys(c: QConn, ps: readonly QPend[], keep: readonly QPend[], now: bigint): QConn {
    if ((ps === null)) {
      if ((al_len(keep) === al_len(qconnReadys(c)))) {
        return c;
      } else {
        return qconnWithReadys(c, reverse(keep));
      }
    } else {
      const p = head(ps);
      if (((qconnState(c) >= 1n) || (qpendDeadline(p) <= now))) {
        send(qpendReply(p), QRBool(qpendTag(p), al_bool((qconnState(c) === 1n))));
        return serviceReadys(c, tail(ps), keep, now);
      } else {
        return serviceReadys(c, tail(ps), cons(p, keep), now);
      }
    }
  }

  /** Answer every kind of pending call (skipping empty waiter lists to avoid redundant QConn copies). */
  // local
  /** @caps !actors */
  function service(c: QConn, now: bigint): QConn {
    const c1 = ((qconnReads(c) === null) ? c : serviceReads(c, qconnReads(c), null, now));
    const c2 = ((qconnAccepts(c1) === null) ? c1 : serviceAccepts(c1, qconnAccepts(c1), null, now));
    if ((qconnReadys(c2) === null)) {
      return c2;
    } else {
      return serviceReadys(c2, qconnReadys(c2), null, now);
    }
  }

  /** Snapshot connection statistics. */
  // local
  function statsOf(c: QConn): QuicStats {
    const cc = qconnCc(c);
    const cnt = qconnCnt(c);
    return makeQuicstats(
      qconnState(c),
      qcongCwnd(cc),
      imin(qcongSsthresh(cc), 1000000000n),
      qcongBif(cc),
      qcntSent(cnt),
      qcntRecv(cnt),
      qcntLost(cnt),
      qcntRetx(cnt),
      qcntDropped(cnt),
      al_wrap(al_div(qcongSrtt(cc), 1000n)),
      qconnPeerCode(c),
      qconnLocalCode(c),
      al_len(qconnStreams(c)),
      qconnDcid(c)
    );
  }

  /** Open a local stream if the peer's stream limit allows; returns (conn . sid or -1). */
  // local
  function apiOpen(c: QConn, bidi: boolean): [QConn, bigint] {
    if ((!(qconnState(c) === 1n))) {
      return cons(c, -1n);
    } else {
      const r = flowOpenStream(qconnFlow(c), qconnClient(c), bidi, quicconfigMaxStreamData(qconnCfg(c)));
      if ((r === null)) {
        return cons(c, -1n);
      } else {
        return cons(qconnWithFlow(putStream(c, tail(r)), head(r)), qstreamId(tail(r)));
      }
    }
  }

  /** Buffer application data (and FIN) on a stream we may send on. */
  // local
  function apiSend(c: QConn, sid: bigint, data: string, fin: boolean): [QConn, boolean] {
    if (((!qconnStreams(c).has(sid)) || (!(qconnState(c) === 1n)))) {
      return cons(c, null);
    } else {
      const st = (qconnStreams(c).get(sid) ?? null);
      if ((al_truthy(qstreamTxFin(st)) ||
        al_truthy(qstreamTxReset(st)) ||
        (al_truthy(uniSid(sid)) && (!(al_truthy(localSid(c, sid))))))) {
        return cons(c, null);
      } else {
        return cons(enqueueSend(putStream(c, qtx.streamAppendTx(st, data, fin)), sid), true);
      }
    }
  }

  /** Earliest pending-call deadline. */
  // local
  function pendDeadline(ps: readonly QPend[], best: bigint): bigint {
    if ((ps === null)) {
      return best;
    } else {
      return pendDeadline(tail(ps), dlMin(best, qpendDeadline(head(ps))));
    }
  }

  /** Next timer deadline: loss, PTO, call deadlines, idle and handshake timeouts, close drain and linger. */
  // local
  function nextDeadline(c: QConn): bigint {
    const calls = pendDeadline(qconnReads(c), pendDeadline(qconnAccepts(c), pendDeadline(qconnReadys(c), -1n)));
    const cr = qconnCloseReq(c);
    return qtx.kuNextDeadline(
      qconnState(c),
      qconnClient(c),
      calls,
      ((cr === null) ? -1n : qpendDeadline(cr)),
      qconnLinger(c),
      qconnBorn(c),
      hsTimeoutNs(c),
      qconnLastRx(c),
      quicconfigIdleMs(qconnCfg(c)),
      ptoAny(c),
      lossDeadline(c, 0n),
      lossDeadline(c, 1n),
      lossDeadline(c, 2n)
    );
  }

  /** Timer expiry: time-threshold losses, PTO probes, prev-phase key expiry, idle and server handshake timeouts. */
  // local
  function onTimer(c: QConn, now: bigint): QConn {
    if ((qconnState(c) >= 2n)) {
      return c;
    } else {
      const c0 = expirePrevKu(c, now);
      const c1 = detectLoss(detectLoss(detectLoss(c0, 0n, now), 1n, now), 2n, now);
      const pto = ptoAny(c1);
      const c2 = (((pto >= 0n) && (pto <= now)) ? onPto(c1) : c1);
      if (al_truthy(qtx.connIdleExpired(
        now,
        qconnLastRx(c2),
        quicconfigIdleMs(qconnCfg(c2)),
        qconnClient(c2),
        qconnState(c2),
        qconnBorn(c2),
        hsTimeoutNs(c2)
      ))) {
        return qconnWithState(c2, 3n);
      } else {
        return c2;
      }
    }
  }

  /**
   * Apply fatal errors and graceful close requests, notify the endpoint and set the linger deadline
   * (1 s for server connections sharing the listener socket, 3 s for clients owning their socket).
   */
  // local
  /** @caps (!io !actors) */
  function checkClose(c: QConn, now: bigint): QConn {
    const cr = qconnCloseReq(c);
    const doneAll = (
      al_bool((qconnSendq(c) === null)) &&
      (
        al_bool((qspacePending(qconnSp2(c)) === null)) &&
        al_bool((snCount(qspaceSent(qconnSp2(c))) === 0n))
      )
    );
    const c1 = (((qconnErrCode(c) >= 0n) && (qconnState(c) < 2n)) ? localClose(c, null, qconnErrCode(c), qconnErrReason(c), now) : (((!(cr === null)) &&
      (qconnState(c) < 2n) &&
      ((qconnState(c) === 0n) || al_truthy(doneAll) || (qpendDeadline(cr) <= now))) ? localClose(c, true, qconnCloseCode(c), qconnCloseReason(c), now) : c));
    const done = al_bool((qconnState(c1) >= 2n));
    const cr1 = qconnCloseReq(c1);
    const c2 = (
      ((!al_truthy(done)) || (cr1 === null))
        ? c1
        : (() => {
          send(qpendReply(cr1), QRBool(qpendTag(cr1), true));
          return qconnWithCloseReq(c1, null);
        })()
    );
    const ep = qconnEndpoint(c2);
    if ((al_truthy(done) && (qconnLinger(c2) === 0n))) {
      if ((ep === null)) {
        null;
      } else {
        send(
          ep,
          QConnDown(
            (
              (qconnState(c2) === 2n)
                ? [qconnOdcid(c2)]
                : cons(qconnOdcid(c2), qcc.cidsLocalList(qconnCids(c2)))
            )
          )
        );
      }
      return qconnWithLinger(c2, al_wrap((now + (al_truthy(qconnClient(c2)) ? 3000000000n : 1000000000n))));
    } else {
      return c2;
    }
  }

  /** Tell the endpoint a server connection is ready to be accepted (once). */
  // local
  /** @caps !actors */
  function announce(c: QConn): QConn {
    const ep = qconnEndpoint(c);
    if ((al_truthy(qconnAnnounced(c)) || (!(qconnState(c) === 1n)) || (ep === null))) {
      return c;
    } else {
      send(ep, QConnUp(self()));
      return qconnWithAnnounced(c, true);
    }
  }

  /** Absorb further queued datagrams before flushing so one flush acknowledges a burst. */
  // local
  /** @caps (!io !actors) */
  function drainDgrams(c: QConn, n: bigint): QConn {
    if ((n >= 32n)) {
      return c;
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return c;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QDgram")) {
          const d = __xar_m.data;
          const ip = __xar_m.ip;
          const port = __xar_m.port;
          return drainDgrams(onDgram(c, d, ip, port, sysTimeNs()), al_wrap((n + 1n)));
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QDgrams")) {
          const ds = __xar_m.items;
          return drainDgrams(onDgrams(c, ds, sysTimeNs()), al_wrap((n + al_len(ds))));
        }
        return null;
      }
    }
  }

  /**
   * Rebind the client UDP socket to a fresh ephemeral port and initiate RFC 9000 Section 9 active
   * migration: refuse if peer sent disable_active_migration (0x0c) or no unused spare peer CID exists
   * (Section 9.5), rotate DCID, retire the old CID, and send a padded PATH_CHALLENGE awaiting response.
   */
  // local
  /** @caps (!io !actors) */
  function apiMigrate(c: QConn): [QConn, boolean] {
    const ok = (
      al_truthy(qconnClient(c))
        ? (al_bool((qconnState(c) === 1n)) && al_bool((!al_truthy(qflowPeerNoMig(qconnFlow(c))))))
        : null
    );
    const popped = (al_truthy(ok) ? qcc.cidsPopPeer(qconnCids(c)) : null);
    const b = ((popped === null) ? null : qtx.bindAnyUdp(qconnIp(c)));
    if (((popped === null) || (b === null))) {
      return cons(c, null);
    } else {
      const nfd = head(b);
      const me = self();
      const nrd = spawn(
        (() => {
          return readerStart(nfd, me);
        }),
        null
      );
      const _m = monitor(nrd);
      const oldRd = qconnRd(c);
      const _cl = ((oldRd === null) ? true : qtx.closeAfterReaderGeneric(oldRd, qconnFd(c)));
      const nt = qcc.pathNextToken(qconnPath(c), qconnIp(c), qconnPort(c));
      const p1 = qcc.pathRecordClientChal(head(nt), tail(nt), sysTimeNs());
      const c1 = qconnWithDcid(
        qconnWithCids(qconnWithPath(qconnWithRd(qconnWithFd(c, nfd), nrd), p1), head(popped)),
        tail(tail(popped))
      );
      const c2 = queueFrame(queueFrame(c1, 2n, FPathChallenge(tail(nt))), 2n, FRetireConnId(head(tail(popped))));
      return cons(c2, true);
    }
  }

  /** Synchronize newly issued or retired local CIDs with the endpoint's routing table before flushing. */
  // local
  /** @caps !actors */
  function syncEpCids(c: QConn): QConn {
    const ep = qconnEndpoint(c);
    const cs = qconnCids(c);
    if (((ep === null) || ((qcc.qcidsEpReg(cs) === null) && (qcc.qcidsEpUnreg(cs) === null)))) {
      return c;
    } else {
      if ((qcc.qcidsEpReg(cs) === null)) {
        null;
      } else {
        send(ep, QRegCids(self(), qcc.qcidsEpReg(cs)));
      }
      if ((qcc.qcidsEpUnreg(cs) === null)) {
        null;
      } else {
        send(ep, QConnDown(qcc.qcidsEpUnreg(cs)));
      }
      return qconnWithCids(c, qcc.cidsClearEp(cs));
    }
  }

  /**
   * Answer every pending call before the connection actor exits, deterministically wipe all 1-RTT SecretSlots,
   * and close client reader/socket if owned.
   */
  // local
  /** @caps (!io !actors) */
  function connExit(c: QConn): string {
    qtx.skuWipeBang(qconnKu(c));
    service(c, al_wrap((sysTimeNs() + 1000000000000000n)));
    {
      const rd = qconnRd(c);
      if ((al_truthy(qconnClient(c)) && (!(rd === null)))) {
        qtx.closeAfterReaderGeneric(rd, qconnFd(c));
      }
    }
    return sym("closed");
  }

  /** Advance transmission and timers before handling a message already dequeued by the send batcher. */
  // local
  /** @caps (!io !actors) */
  function connStepNext(c: QConn, next: QMsg | null): string {
    const now = sysTimeNs();
    const c1 = syncEpCids(checkClose(c, now));
    const c2 = announce(flush(c1, now));
    const c3 = service(c2, now);
    if (((qconnState(c3) >= 2n) && (qconnLinger(c3) > 0n) && (now >= qconnLinger(c3)))) {
      return connExit(c3);
    } else if ((next === null)) {
      return connLoop(c3);
    } else {
      return connOnMsg(c3, next);
    }
  }

  /** Run the normal connection progress step when no message has yet been dequeued. */
  // local
  /** @caps (!io !actors) */
  function connStep(c: QConn): string {
    return connStepNext(c, null);
  }

  /** Initiate an RFC 9001 Section 6.2 self-initiated Key Update when allowed; returns (conn . ok). */
  // local
  function apiKeyUpdate(c: QConn): [QConn, boolean] {
    if (((qconnState(c) === 1n) &&
      al_truthy(qtx.skuCanInitiate(qconnKu(c), qspaceLargestAcked(qconnSp2(c)))))) {
      return cons(queueFrame(rotateTxKeys(c), 2n, FPing()), true);
    } else {
      return cons(c, null);
    }
  }

  /** Append a waiter for reply/tag on sid that expires tmo ms from now (rpc t answers with QRRpc). */
  // local
  /** @caps !io */
  function park(ps: readonly QPend[], reply: Pid<QReply>, tag: bigint, sid: bigint, tmo: bigint, rpc: boolean): readonly QPend[] {
    return append(ps, [makeQpend(reply, tag, sid, deadlineAfter(sysTimeNs(), tmo), rpc)]);
  }

  /** Handle QRecv on the fast path: reply immediately if data/EOF/error is already buffered, else park. */
  // local
  /** @caps (!io !actors) */
  function handleRecv(c: QConn, reply: Pid<QReply>, tag: bigint, sid: bigint, tmo: bigint): string {
    const r = readReady(c, sid);
    const st = rdresStatus(r);
    if ((st === 1n)) {
      send(reply, QRData(tag, rdresData(r), rdresFin(r), true));
      const c1 = rdresC(r);
      if ((qspacePending(qconnSp2(c1)) === null)) {
        return connLoop(c1);
      } else {
        return connStep(c1);
      }
    } else if ((st === 2n)) {
      send(reply, QRData(tag, "", null, null));
      return connLoop(c);
    } else if ((tmo <= 0n)) {
      send(reply, QRData(tag, "", null, true));
      return connLoop(c);
    } else {
      return connLoop(qconnWithReads(c, park(qconnReads(c), reply, tag, sid, tmo, null)));
    }
  }

  /** Queue an RPC's final write and park its reader, or report that the stream cannot send. */
  // local
  /** @caps (!io !actors) */
  function queueRpc(c: QConn, reply: Pid<QReply>, tag: bigint, sid: bigint, data: string, tmo: bigint): QConn {
    const r = ((sid < 0n) ? cons(c, null) : apiSend(c, sid, data, true));
    const c1 = r[0];
    if (al_truthy(r[1])) {
      return qconnWithReads(c1, park(qconnReads(c1), reply, tag, sid, tmo, true));
    } else {
      send(reply, QRRpc(tag, sid, "", null, null));
      return c1;
    }
  }

  /** Open a stream unless gated and GOAWAY has frozen opens; returns (conn . sid or -1). */
  // local
  function gatedOpen(c: QConn, bidi: boolean, gated: boolean): [QConn, bigint] {
    if ((al_truthy(gated) && (qconnAppGoaway(c) >= 0n))) {
      return cons(c, -1n);
    } else {
      return apiOpen(c, bidi);
    }
  }

  /** Open a stream and buffer data (and FIN) on it, replying with its id or -1. */
  // local
  /** @caps !actors */
  function openSend(c: QConn, reply: Pid<QReply>, tag: bigint, bidi: boolean, data: string, fin: boolean, gated: boolean): QConn {
    const ro = gatedOpen(c, bidi, gated);
    const rs = ((ro[1] < 0n) ? cons(ro[0], null) : apiSend(ro[0], ro[1], data, fin));
    send(reply, QRInt(tag, (al_truthy(rs[1]) ? ro[1] : -1n)));
    return rs[0];
  }

  /**
   * Apply a stream write command as (conn . bytes written), or nil for any other message; a multiplexed RPC
   * allocates its bidirectional stream unless GOAWAY has frozen opens.
   */
  // local
  /** @caps (!io !actors) */
  function writeMsg(c: QConn, msg: QMsg): [QConn, bigint] | null {
    const __xar_m = msg;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QSendAsync")) {
      const sid = __xar_m.sid;
      const data = __xar_m.data;
      const fin = __xar_m.fin;
      return cons(head(apiSend(c, sid, data, fin)), al_len(data));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QSendPart")) {
      const sid = __xar_m.sid;
      const data = __xar_m.data;
      return cons(head(apiSend(c, sid, data, null)), al_len(data));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QOpenSendRecv")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      const data = __xar_m.data;
      const tmo = __xar_m.tmo;
      const r = gatedOpen(c, true, true);
      return cons(queueRpc(r[0], reply, tag, r[1], data, tmo), al_len(data));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QSendRecv")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      const sid = __xar_m.sid;
      const data = __xar_m.data;
      const tmo = __xar_m.tmo;
      return cons(queueRpc(c, reply, tag, sid, data, tmo), al_len(data));
    }
    return null;
  }

  /**
   * Gather at most 16 slab-sized writes without waiting (a larger write ends the burst). Process received
   * datagrams before servicing readers, so DATA already dequeued can satisfy a read whose deadline fell during the burst.
   */
  // local
  /** @caps (!io !actors) */
  function connSendBurst(c: QConn, left: bigint): string {
    if ((left <= 0n)) {
      return connStep(c);
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return connStep(c);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QDgram")) {
          const d = __xar_m.data;
          const ip = __xar_m.ip;
          const port = __xar_m.port;
          return connStep(drainDgrams(onDgram(c, d, ip, port, sysTimeNs()), 0n));
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QDgrams")) {
          const ds = __xar_m.items;
          return connStep(drainDgrams(onDgrams(c, ds, sysTimeNs()), 0n));
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          return connStep(c);
        }
        const next = __xar_m;
        const w = writeMsg(c, next);
        if ((w === null)) {
          return connStepNext(c, next);
        } else {
          return connSendBurst(head(w), ((tail(w) > 3600n) ? 0n : al_wrap((left - 1n))));
        }
      }
    }
  }

  /** Wait for the first message or timer before starting another connection turn. */
  // local
  /** @caps (!io !actors) */
  function connLoop(c: QConn): string {
    const dl = nextDeadline(c);
    const ms = (
      (dl < 0n)
        ? 60000n
        : imax(0n, imin(60000n, al_wrap(al_div(al_wrap((al_wrap((dl - sysTimeNs())) + 999999n)), 1000000n))))
    );
    const __xar_msg = recvTimeout(ms); // recv-match
    if (__xar_msg === null) {
      return connStep(onTimer(c, sysTimeNs()));
    } else {
      const __xar_m = __xar_msg[1];
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        return connLoop(c);
      }
      const msg = __xar_m;
      return connOnMsg(c, msg);
    }
  }

  /** Enforce absolute handshake deadline even during continuous datagram traffic. */
  // local
  function checkHsDeadline(c: QConn, now: bigint): QConn {
    if (((!al_truthy(qconnClient(c))) &&
      (qconnState(c) === 0n) &&
      al_truthy(qtx.connIdleExpired(
        now,
        qconnLastRx(c),
        quicconfigIdleMs(qconnCfg(c)),
        null,
        0n,
        qconnBorn(c),
        hsTimeoutNs(c)
      )))) {
      return qconnWithState(c, 3n);
    } else {
      return c;
    }
  }

  /** Dispatch one connection command or network datagram, preserving the per-stream send order. */
  // local
  /** @caps (!io !actors) */
  function connOnMsg(c: QConn, msg: QMsg): string {
    const __xar_m = msg;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QDgram")) {
      const d = __xar_m.data;
      const ip = __xar_m.ip;
      const port = __xar_m.port;
      const now = sysTimeNs();
      return connStep(checkHsDeadline(drainDgrams(onDgram(c, d, ip, port, now), 0n), now));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QDgrams")) {
      const ds = __xar_m.items;
      const now = sysTimeNs();
      return connStep(checkHsDeadline(drainDgrams(onDgrams(c, ds, now), 0n), now));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QOpen")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      const bidi = __xar_m.bidi;
      const r = apiOpen(c, bidi);
      send(reply, QRInt(tag, r[1]));
      return connLoop(r[0]);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QSend")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      const sid = __xar_m.sid;
      const data = __xar_m.data;
      const fin = __xar_m.fin;
      const r = apiSend(c, sid, data, fin);
      send(reply, QRBool(tag, r[1]));
      return connStep(r[0]);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QSendPart")) {
      const sid = __xar_m.sid;
      const data = __xar_m.data;
      return connLoop(head(apiSend(c, sid, data, null)));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QOpenSend")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      const bidi = __xar_m.bidi;
      const data = __xar_m.data;
      const fin = __xar_m.fin;
      return connStep(openSend(c, reply, tag, bidi, data, fin, null));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QOpenBuf")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      const data = __xar_m.data;
      return connLoop(openSend(c, reply, tag, true, data, null, true));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QSetGoaway")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      const id = __xar_m.id;
      send(reply, QRBool(tag, true));
      return connLoop(qconnWithAppGoaway(c, id));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QRecv")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      const sid = __xar_m.sid;
      const tmo = __xar_m.tmo;
      return handleRecv(c, reply, tag, sid, tmo);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QReset")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      const sid = __xar_m.sid;
      const code = __xar_m.code;
      const ok = (
        al_bool((qconnState(c) === 1n)) &&
        (
          al_bool(qconnStreams(c).has(sid)) &&
          al_bool((!(al_truthy(uniSid(sid)) && (!(al_truthy(localSid(c, sid)))))))
        )
      );
      send(reply, QRBool(tag, ok));
      return connStep((al_truthy(ok) ? resetLocal(c, sid, code) : c));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QAbort")) {
      const sid = __xar_m.sid;
      const code = __xar_m.code;
      return connStep(abortStream(c, sid, code));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QAcceptStream")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      const tmo = __xar_m.tmo;
      const ns = qconnNewStreams(c);
      if ((!(ns === null))) {
        send(reply, QRInt(tag, head(ns)));
        return connLoop(qconnWithNewStreams(c, tail(ns)));
      } else {
        return connStep(qconnWithAccepts(c, park(qconnAccepts(c), reply, tag, -1n, tmo, null)));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QAcceptStreamData")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      const tmo = __xar_m.tmo;
      const ns = qconnNewStreams(c);
      if ((!(ns === null))) {
        const c1 = deliverAccept(qconnWithNewStreams(c, tail(ns)), makeQpend(reply, tag, -1n, 0n, true), head(ns));
        if ((qspacePending(qconnSp2(c1)) === null)) {
          return connLoop(c1);
        } else {
          return connStep(c1);
        }
      } else {
        return connLoop(qconnWithAccepts(c, park(qconnAccepts(c), reply, tag, -1n, tmo, true)));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QWaitReady")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      const tmo = __xar_m.tmo;
      return connStep(qconnWithReadys(c, park(qconnReadys(c), reply, tag, -1n, tmo, null)));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QClose")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      const code = __xar_m.code;
      const reason = __xar_m.reason;
      if (((qconnState(c) >= 2n) || (!(qconnCloseReq(c) === null)))) {
        send(reply, QRBool(tag, true));
        return connStep(c);
      } else {
        return connStep(qconnWithCloseReason(
          qconnWithCloseCode(
            qconnWithCloseReq(c, makeQpend(reply, tag, -1n, deadlineAfter(sysTimeNs(), 2000n), null)),
            code
          ),
          reason
        ));
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QMigrate")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      const r = apiMigrate(c);
      send(reply, QRBool(tag, r[1]));
      return connStep(r[0]);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QKeyUpdate")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      const r = apiKeyUpdate(c);
      send(reply, QRBool(tag, r[1]));
      return connStep(r[0]);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QKuInfo")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      const ku = qconnKu(c);
      send(reply, QRPair(tag, qtx.qslotkuTxPhase(ku), qtx.qslotkuUpdates(ku)));
      return connLoop(c);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QGsoInfo")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      const g = qconnGso(c);
      send(reply, QRPair(tag, qtx.qgsoBursts(g), qtx.qgsoPkts(g)));
      return connLoop(c);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QInfo")) {
      const reply = __xar_m.reply;
      const tag = __xar_m.tag;
      send(reply, QRInfo(tag, statsOf(c)));
      return connLoop(c);
    }
    const w = writeMsg(c, msg);
    if ((w === null)) {
      return connLoop(c);
    } else {
      return connSendBurst(head(w), ((tail(w) > 3600n) ? 0n : 15n));
    }
  }

  /** Send pre-chunked datagram sublists to target as QDgram / QDgrams messages. */
  // local
  /** @caps !actors */
  function sendChunkList(target: Pid<QMsg>, cs: readonly (readonly [string, [string, readonly bigint[]]][])[]): boolean {
    if ((cs === null)) {
      return true;
    } else {
      const g = head(cs);
      if ((tail(g) === null)) {
        const x = head(g);
        send(target, QDgram(x[0], x[1][0], head(x[1][1])));
      } else {
        send(target, QDgrams(g));
      }
      return sendChunkList(target, tail(cs));
    }
  }

  /** Forward batched datagrams from the UDP socket via UDP_GRO or recvmmsg(2) until owner exits. */
  // local
  /** @caps (!io !actors) */
  function readerLoop(fd: bigint, target: Pid<QMsg>, gro: boolean): string {
    const batch = qtx.recvDgramBatch(fd, gro);
    if ((batch === null)) {
      null;
    } else {
      sendChunkList(target, qtx.chunkDgrams(batch));
    }
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return readerLoop(fd, target, gro);
    } else {
      const __xar_m = __xar_msg[1];
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        return sym("owner-down");
      }
      return null;
    }
  }

  /** Reader actor entry: monitor the owner and enable UDP_GRO when supported by the kernel. */
  // local
  /** @caps (!io !actors) */
  function readerStart(fd: bigint, target: Pid<QMsg>): string {
    const gro = acr_net.acrUdpSetGro(fd, true);
    monitor(target);
    return readerLoop(fd, target, gro);
  }

  /** Client connection actor: own the UDP socket and reader, run the connection (conn-exit closes socket/reader). */
  // local
  /** @caps (!io !actors) */
  function clientActor(fd: bigint, ip: string, port: bigint, cfg: QuicConfig, seed: string, cipherPref: bigint): string {
    const me = self();
    const rd = spawn(
      (() => {
        return readerStart(fd, me);
      }),
      null
    );
    const _m = monitor(rd);
    const dcid = al_sub((seedBytes(seed, "dcid")), 0n, 8n);
    const scid = al_sub((seedBytes(seed, "scid")), 0n, 8n);
    const c = newConn(true, fd, ip, port, dcid, scid, dcid, cfg, seed, sysTimeNs(), null, cipherPref, null, rd);
    return connStep(clientStart(c));
  }

  /** Server connection actor: created by the endpoint for a new client Initial. */
  // local
  /** @caps (!io !actors) */
  function serverActor(fd: bigint, ip: string, port: bigint, peerScid: string, odcid: string, scid: string, cfg: QuicConfig, seed: string, ep: Pid<QMsg>, cipherPref: bigint, noMig: boolean): string {
    return connLoop(newConn(null, fd, ip, port, peerScid, scid, odcid, cfg, seed, sysTimeNs(), ep, cipherPref, noMig, null));
  }

  /**
   * Listener state: socket, routing table DCID -> connection, monitored live server connection actors,
   * accept queue, waiters, optional TLS 1.3 cipher preference and disable_active_migration flag.
   */
  export interface QEp {
    readonly fd: bigint;
    readonly port: bigint;
    readonly cfg: QuicConfig;
    readonly conns: ReadonlyMap<string, Pid<QMsg>>;
    readonly live: ReadonlyMap<Pid<QMsg>, bigint>;
    readonly ready: readonly Pid<QMsg>[];
    readonly waiters: readonly QPend[];
    readonly stopping: QPend | null;
    readonly kills: bigint;
    readonly cipherPref: bigint;
    readonly noMig: boolean;
  }

  /** True when any frame is a non-empty CRYPTO frame. */
  // local
  function hasCrypto(fs: readonly QFrame[]): boolean {
    if ((fs === null)) {
      return null;
    } else {
      const __xar_m = head(fs);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "FCrypto")) {
        const d = __xar_m.data;
        if ((al_len(d) > 0n)) {
          return true;
        } else {
          return hasCrypto(tail(fs));
        }
      }
      return hasCrypto(tail(fs));
    }
  }

  /**
   * True when a new connection's first packet authenticates under RFC 9001 AES-128-GCM Initial keys
   * of its DCID and carries CRYPTO data; checked before any actor or routing entry exists.
   */
  // local
  function initialOk(d: string, h: QHdr): boolean {
    const k = quicDeriveAes128Keys(head(quicInitialSecrets(qhdrDcid(h))));
    const up = quicUnprotect(d, h, k, -1n);
    const fs = ((up === null) ? null : quicDecodeFrames(qpacketPayload(up)));
    return ((!(fs === null)) ? hasCrypto(fs) : null);
  }

  /**
   * Route a datagram to its connection, or create a server connection for a new Initial only after
   * the packet authenticated (junk never allocates an actor or a routing entry).
   */
  // local
  /** @caps (!io !actors !fs-ro) */
  function epRoute(ep: QEp, d: string, ip: string, port: bigint): QEp {
    const dcid = dgramDcid(d);
    const conns = qepConns(ep);
    if (conns.has(dcid)) {
      send((conns.get(dcid) ?? null), QDgram(d, ip, port));
      return ep;
    } else if (((!(qepStopping(ep) === null)) ||
      (al_len(d) < 1200n) ||
      (al_len(qepLive(ep)) >= maxServerConns()))) {
      return ep;
    } else {
      const h = quicParseHeader(d, 8n);
      if (((h === null) ||
        (!al_truthy(qhdrLong(h))) ||
        (!(qhdrPtype(h) === 0n)) ||
        (al_len(qhdrDcid(h)) < 8n) ||
        (!(al_truthy(initialOk(d, h)))))) {
        return ep;
      } else {
        const seed = randomSeed();
        const scid = al_sub((seedBytes(seed, "scid")), 0n, 8n);
        const me = self();
        const fd = qepFd(ep);
        const cfg = qepCfg(ep);
        const cp = qepCipherPref(ep);
        const nm = qepNoMig(ep);
        const pscid = qhdrScid(h);
        const pid = spawn(
          (() => {
            return serverActor(fd, ip, port, pscid, dcid, scid, cfg, seed, me, cp, nm);
          }),
          null
        );
        monitor(pid);
        send(pid, QDgram(d, ip, port));
        return qepWithLive(
          qepWithConns(ep, mapPut(mapPut(conns, dcid, pid), scid, pid)),
          mapPut(qepLive(ep), pid, 1n)
        );
      }
    }
  }

  /** Send the datagrams gathered for connection cur (if any) as 4 KiB-slab-friendly QDgrams messages. */
  // local
  /** @caps !actors */
  function routeFlush(cur: Pid<QMsg> | null, acc: readonly [string, [string, readonly bigint[]]][]): boolean {
    if ((cur === null)) {
      return null;
    } else {
      return sendChunkList(cur, qtx.chunkDgrams(reverse(acc)));
    }
  }

  /**
   * Route a batch of datagrams returned by udp-recv-batch/acr-udp-recv-gro, coalescing consecutive
   * datagrams targeting the same connection pid.
   */
  // local
  /** @caps (!io !actors !fs-ro) */
  function epRouteRun(ep: QEp, ds: readonly [string, [string, readonly bigint[]]][], cur: Pid<QMsg> | null, acc: readonly [string, [string, readonly bigint[]]][]): QEp {
    if ((ds === null)) {
      routeFlush(cur, acc);
      return ep;
    } else {
      const it = head(ds);
      const conns = qepConns(ep);
      const p = al_map_get_or(conns, dgramDcid(it[0]), null);
      if (((!(p === null)) && al_equal(p, cur))) {
        return epRouteRun(ep, tail(ds), cur, cons(it, acc));
      } else if ((!(p === null))) {
        routeFlush(cur, acc);
        return epRouteRun(ep, tail(ds), p, [it]);
      } else {
        routeFlush(cur, acc);
        return epRouteRun(epRoute(ep, it[0], it[1][0], head(it[1][1])), tail(ds), null, null);
      }
    }
  }

  /** A server connection actor exited: forget it, remove it from the ready queue and drop its routing keys. */
  // local
  function epDown(ep: QEp, p: Pid<QMsg>): QEp {
    const conns = qepConns(ep);
    const live = qepLive(ep);
    return qepWithReady(
      qepWithLive(
        qepWithConns(ep, mapDelKeys(conns, mapKeysFor(conns, mapKeys(conns), p, null))),
        (live.has(p) ? mapDel(live, p) : live)
      ),
      listDropEq(qepReady(ep), p, null)
    );
  }

  /** Match ready connections with accept waiters and expire waiters. */
  // local
  /** @caps !actors */
  function epService(ep: QEp, ws: readonly QPend[], keep: readonly QPend[], now: bigint): QEp {
    if ((ws === null)) {
      return qepWithWaiters(ep, reverse(keep));
    } else {
      const w = head(ws);
      const rd = qepReady(ep);
      if (((!(rd === null)) || (qpendDeadline(w) <= now))) {
        send(qpendReply(w), QRConn(qpendTag(w), ((rd === null) ? null : head(rd))));
        return epService(((rd === null) ? ep : qepWithReady(ep, tail(rd))), tail(ws), keep, now);
      } else {
        return epService(ep, tail(ws), cons(w, keep), now);
      }
    }
  }

  /**
   * Endpoint event loop (message arms re-read the clock after waking); after QStop it waits for every server connection actor to exit, force-killing
   * lingering ones at each soft deadline (up to 10 rounds of 2 s), and closes the shared socket only
   * once every connection actor and the reader confirmed their exit with :DOWN.
   */
  // local
  /** @caps (!io !actors !fs-ro) */
  function epLoop(ep: QEp, rd: Pid<QMsg>): string {
    const now = sysTimeNs();
    const st = qepStopping(ep);
    const dl = dlMin(pendDeadline(qepWaiters(ep), -1n), ((st === null) ? -1n : qpendDeadline(st)));
    const ms = (
      (dl < 0n)
        ? 60000n
        : imax(0n, imin(60000n, al_wrap(al_div(al_wrap((al_wrap((dl - now)) + 999999n)), 1000000n))))
    );
    if (((!(st === null)) &&
      ((al_len(qepLive(ep)) === 0n) || ((qpendDeadline(st) <= now) && (qepKills(ep) >= 10n))))) {
      const clean = ((al_len(qepLive(ep)) === 0n) ? qtx.stopReaderGeneric(rd, 10n) : null);
      if (al_truthy(clean)) {
        acr_net.acrUdpClose(qepFd(ep));
      }
      epService(qepWithReady(ep, null), qepWaiters(ep), null, al_wrap((now + 1000000000000000n)));
      send(qpendReply(st), QRBool(qpendTag(st), clean));
      return sym("stopped");
    } else if (((!(st === null)) && (qpendDeadline(st) <= now))) {
      qtx.killAllGeneric(mapKeys(qepLive(ep)));
      return epLoop(qepWithKills(
        qepWithStopping(ep, makeQpend(qpendReply(st), qpendTag(st), -1n, deadlineAfter(now, 2000n), null)),
        al_wrap((qepKills(ep) + 1n))
      ), rd);
    } else {
      const __xar_msg = recvTimeout(ms); // recv-match
      if (__xar_msg === null) {
        return epLoop(epService(ep, qepWaiters(ep), null, sysTimeNs()), rd);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QDgram")) {
          const d = __xar_m.data;
          const ip = __xar_m.ip;
          const port = __xar_m.port;
          return epLoop(epRoute(ep, d, ip, port), rd);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QDgrams")) {
          const ds = __xar_m.items;
          return epLoop(epRouteRun(ep, ds, null, null), rd);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QConnUp")) {
          const p = __xar_m.conn;
          return epLoop(epService(qepWithReady(ep, append(qepReady(ep), [p])), qepWaiters(ep), null, sysTimeNs()), rd);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QConnDown")) {
          const cids = __xar_m.cids;
          return epLoop(qepWithConns(ep, mapDelKeys(qepConns(ep), cids)), rd);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QRegCids")) {
          const p = __xar_m.conn;
          const cids = __xar_m.cids;
          return epLoop((qepLive(ep).has(p) ? qepWithConns(ep, mapPutVal(qepConns(ep), cids, p)) : ep), rd);
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          return epLoop(epDown(ep, p), rd);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QInfo")) {
          const reply = __xar_m.reply;
          const tag = __xar_m.tag;
          send(reply, QRInt(tag, al_len(qepLive(ep))));
          return epLoop(ep, rd);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QAccept")) {
          const reply = __xar_m.reply;
          const tag = __xar_m.tag;
          const tmo = __xar_m.tmo;
          return epLoop(epService(ep, park(qepWaiters(ep), reply, tag, -1n, tmo, null), null, sysTimeNs()), rd);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QStop")) {
          const reply = __xar_m.reply;
          const tag = __xar_m.tag;
          if ((!(qepStopping(ep) === null))) {
            send(reply, QRBool(tag, null));
            return epLoop(ep, rd);
          } else {
            qtx.closeAllGeneric(mapKeys(qepLive(ep)), null, QClose(self(), 0n, 0n, "listener closed"));
            return epLoop(qepWithStopping(ep, makeQpend(reply, tag, -1n, deadlineAfter(sysTimeNs(), 3000n), null)), rd);
          }
        }
        return epLoop(ep, rd);
      }
    }
  }

  /** Endpoint actor entry: spawn the socket reader, then serve. */
  // local
  /** @caps (!io !actors !fs-ro) */
  function epStart(fd: bigint, port: bigint, cfg: QuicConfig, cipherPref: bigint, noMig: boolean): string {
    const me = self();
    const rd = spawn(
      (() => {
        return readerStart(fd, me);
      }),
      null
    );
    monitor(rd);
    return epLoop(makeQep(fd, port, cfg, new Map(), new Map(), null, null, null, 0n, cipherPref, noMig), rd);
  }

  /** Bind a UDP socket on host:port and start a QUIC listener with optional cipher preference and disable_active_migration. */
  // local
  /** @caps (!io !actors !fs-ro) */
  function listenOpts(host: string, port: bigint, cfg: QuicConfig, cipherPref: bigint, noMig: boolean): QuicListener | null {
    const b = acr_net.acrUdpBindOpt(host, port);
    if ((b === null)) {
      return null;
    } else {
      const fd = head(b);
      const p = tail(b);
      const pid = spawn(
        (() => {
          return epStart(fd, p, cfg, cipherPref, noMig);
        }),
        null
      );
      return makeQuiclistener(pid, p, fd);
    }
  }

  /** Bind a UDP socket on host:port and start a QUIC listener with an optional cipher preference OR qc/kex-* bits. */
  /** @caps (!io !actors !fs-ro) */
  export function quicListenCipher(host: string, port: bigint, cfg: QuicConfig, cipherPref: bigint): QuicListener | null {
    return listenOpts(host, port, cfg, cipherPref, null);
  }

  /** Bind a UDP socket on host:port and start a QUIC listener advertising disable_active_migration (0x0c). */
  /** @caps (!io !actors !fs-ro) */
  export function quicListenNoMig(host: string, port: bigint, cfg: QuicConfig): QuicListener | null {
    return listenOpts(host, port, cfg, 0n, true);
  }

  /** Bind a UDP socket on host:port (port 0 picks an ephemeral port) and start a QUIC listener. */
  /** @caps (!io !actors !fs-ro) */
  export function quicListen(host: string, port: bigint, cfg: QuicConfig): QuicListener | null {
    return quicListenCipher(host, port, cfg, 0n);
  }

  /** Bound UDP port of a listener. */
  export function quicListenerPort(l: QuicListener): bigint {
    return quiclistenerPort(l);
  }

  /** Ask the listener for the next established connection; the reply is (QRConn tag conn-or-nil). */
  /** @caps !actors */
  export function quicAcceptAsync(l: QuicListener, tag: bigint, tmo: bigint): boolean {
    return send(quiclistenerPid(l), QAccept(self(), tag, tmo));
  }

  /** Await any QReply matching tag from peer up to rem ms, fast-failing if peer exits (zero leaked monitors). */
  // local
  /** @caps !actors */
  function awaitQreply(peer: Pid<QMsg>, tag: bigint, slice: bigint, rem: bigint): QReply | null {
    const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QRBool")) {
          const tg = __xar_m.tag;
          const v = __xar_m.ok;
          if ((tg === tag)) {
            return QRBool(tg, v);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QRInt")) {
          const tg = __xar_m.tag;
          const v = __xar_m.v;
          if ((tg === tag)) {
            return QRInt(tg, v);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QRData")) {
          const tg = __xar_m.tag;
          const d = __xar_m.data;
          const f = __xar_m.fin;
          const ok = __xar_m.ok;
          if ((tg === tag)) {
            return QRData(tg, d, f, ok);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QRConn")) {
          const tg = __xar_m.tag;
          const p = __xar_m.conn;
          if ((tg === tag)) {
            return QRConn(tg, p);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QRInfo")) {
          const tg = __xar_m.tag;
          const info = __xar_m.info;
          if ((tg === tag)) {
            return QRInfo(tg, info);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QRPair")) {
          const tg = __xar_m.tag;
          const a = __xar_m.a;
          const b = __xar_m.b;
          if ((tg === tag)) {
            return QRPair(tg, a, b);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "QRRpc")) {
          const tg = __xar_m.tag;
          const s = __xar_m.sid;
          const d = __xar_m.data;
          const f = __xar_m.fin;
          const ok = __xar_m.ok;
          if ((tg === tag)) {
            return QRRpc(tg, s, d, f, ok);
          }
        }
        return null;
      }
    })();
    if ((!(got === null))) {
      return got;
    } else if ((al_wrap((rem - w)) <= 0n)) {
      return null;
    } else if (al_truthy(qtx.pidAliveP(peer))) {
      return awaitQreply(peer, tag, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)));
    } else {
      return awaitQreply(peer, tag, 0n, 0n);
    }
  }

  /** Wait for a reply whose first field matches tag from peer, fast-failing if peer exits. */
  // macro
  export function quicAwait(peer: unknown, tag: unknown, wait: unknown, reply: unknown, result: unknown, timedOut: unknown): unknown {
    return [sym("match"), [sym("await-qreply"), peer, tag, 25n, wait], [reply, result], [sym("_"), timedOut]];
  }

  /** Wait up to tmo ms for the next established server connection. */
  /** @caps (!io !actors) */
  export function quicAccept(l: QuicListener, tmo: bigint): QuicConn | null {
    const p = quiclistenerPid(l);
    if ((!al_truthy(qtx.pidAliveP(p)))) {
      return null;
    } else {
      const tag = callTag();
      quicAcceptAsync(l, tag, tmo);
      return quicAwait(p, tag, fxSatAdd(imax(0n, tmo), 5000n), QRConn(tg, c), (al_truthy(pidp(c)) ? makeQuicconn(c, null) : null), null);
    }
  }

  /**
   * Number of live server connection actors of a listener (handshaking, established or lingering),
   * or -1 when the listener does not answer.
   */
  /** @caps (!io !actors) */
  export function quicListenerConns(l: QuicListener): bigint {
    const p = quiclistenerPid(l);
    if ((!al_truthy(qtx.pidAliveP(p)))) {
      return -1n;
    } else {
      const tag = callTag();
      send(p, QInfo(self(), tag));
      return quicAwait(p, tag, 5000n, QRInt(tg, v), v, -1n);
    }
  }

  /**
   * Close every connection of the listener, stop it and release its socket; true only when every
   * connection actor and the reader confirmed their exit before the socket was closed.
   */
  /** @caps (!io !actors) */
  export function quicListenerClose(l: QuicListener): boolean {
    const p = quiclistenerPid(l);
    if ((!al_truthy(qtx.pidAliveP(p)))) {
      return null;
    } else {
      const tag = callTag();
      send(p, QStop(self(), tag));
      return quicAwait(p, tag, 60000n, QRBool(tg, ok), ok, null);
    }
  }

  /** Connect to host:port with an optional TLS 1.3 cipher preference (0, 0x1301, 0x1302 or 0x1303) OR qc/kex-* bits. */
  /** @caps (!io !actors !fs-ro) */
  export function quicConnectCipher(host: string, port: bigint, cfg: QuicConfig, tmo: bigint, cipherPref: bigint): QuicConn | null {
    const ip = (al_equal(host, "localhost") ? "127.0.0.1" : host);
    const b = qtx.bindAnyUdp(ip);
    if ((b === null)) {
      return null;
    } else {
      const fd = head(b);
      const seed = randomSeed();
      const pid = spawn(
        (() => {
          return clientActor(fd, ip, port, cfg, seed, cipherPref);
        }),
        null
      );
      const tag = callTag();
      send(pid, QWaitReady(self(), tag, tmo));
      const ok = quicAwait(pid, tag, fxSatAdd(imax(0n, tmo), 5000n), QRBool(tg, ok), ok, null);
      if (al_truthy(ok)) {
        return makeQuicconn(pid, true);
      } else {
        const ctag = callTag();
        callBool(makeQuicconn(pid, true), QClose(self(), ctag, 0n, "connect failed"), ctag, 3000n);
        return null;
      }
    }
  }

  /** Connect to host:port (IP literal or "localhost") and complete the authenticated handshake. */
  /** @caps (!io !actors !fs-ro) */
  export function quicConnect(host: string, port: bigint, cfg: QuicConfig, tmo: bigint): QuicConn | null {
    return quicConnectCipher(host, port, cfg, tmo, 0n);
  }

  /** Trigger RFC 9000 Section 9 active connection migration on a client connection (rebind UDP socket + PATH_CHALLENGE). */
  /** @caps (!io !actors) */
  export function quicMigrate(c: QuicConn): boolean {
    const tag = callTag();
    return callBool(c, QMigrate(self(), tag), tag, 10000n);
  }

  /** Send a request and wait for its QRInt reply, fast-failing if the connection actor is gone. */
  // local
  /** @caps (!io !actors) */
  function callInt(c: QuicConn, msg: QMsg, tag: bigint, wait: bigint): bigint {
    const p = quicconnPid(c);
    if ((!al_truthy(qtx.pidAliveP(p)))) {
      return -1n;
    } else {
      send(p, msg);
      return quicAwait(p, tag, wait, QRInt(tg, v), v, -1n);
    }
  }

  /** Send a request and wait for its QRBool reply, fast-failing if the connection actor is gone. */
  // local
  /** @caps (!io !actors) */
  function callBool(c: QuicConn, msg: QMsg, tag: bigint, wait: bigint): boolean {
    const p = quicconnPid(c);
    if ((!al_truthy(qtx.pidAliveP(p)))) {
      return null;
    } else {
      send(p, msg);
      return quicAwait(p, tag, wait, QRBool(tg, v), v, null);
    }
  }

  /** Open a bidirectional (bidi t) or unidirectional stream; returns its id or -1. */
  /** @caps (!io !actors) */
  export function quicOpenStream(c: QuicConn, bidi: boolean): bigint {
    const tag = callTag();
    return callInt(c, QOpen(self(), tag, bidi), tag, 10000n);
  }

  /** Queue data (and optionally FIN) on a stream; returns nil if the stream cannot send. */
  /** @caps (!io !actors) */
  export function quicStreamSend(c: QuicConn, sid: bigint, data: string, fin: boolean): boolean {
    const tag = callTag();
    return callBool(c, QSend(self(), tag, sid, data, fin), tag, 10000n);
  }

  /** Send every chunk of a non-empty list but the last as QSendPart and return the last one. */
  // local
  /** @caps !actors */
  function sendParts(p: Pid<QMsg>, sid: bigint, cs: readonly string[]): string {
    if ((tail(cs) === null)) {
      return head(cs);
    } else {
      send(p, QSendPart(sid, head(cs)));
      return sendParts(p, sid, tail(cs));
    }
  }

  /** Queue data (and optionally FIN) on a stream asynchronously in <= 3600 B slab-friendly chunks. */
  /** @caps !actors */
  export function quicStreamSendAsync(c: QuicConn, sid: bigint, data: string, fin: boolean): boolean {
    const p = quicconnPid(c);
    return send(p, QSendAsync(sid, sendParts(p, sid, qtx.splitSendChunks(data, 3600n)), fin));
  }

  /** Open a stream and queue data (and optionally FIN) in one actor message; returns stream id or -1. */
  /** @caps (!io !actors) */
  export function quicOpenSend(c: QuicConn, bidi: boolean, data: string, fin: boolean): bigint {
    const tag = callTag();
    return callInt(c, QOpenSend(self(), tag, bidi, data, fin), tag, 10000n);
  }

  /**
   * Open a bidi stream, send data+FIN in <= 3600 B slab-friendly chunks, and wait up to tmo ms for the
   * first response chunk as (sid . (data . fin)), or nil (also nil once quic-set-goaway was set).
   */
  /** @caps (!io !actors) */
  export function quicStreamRpc(c: QuicConn, data: string, tmo: bigint): [bigint, [string, boolean]] | null {
    const p = quicconnPid(c);
    if ((!al_truthy(qtx.pidAliveP(p)))) {
      return null;
    } else {
      const tag = callTag();
      const big = al_bool((al_len(data) > 3600n));
      const cs = (al_truthy(big) ? qtx.splitSendChunks(data, 3600n) : null);
      const sid = (al_truthy(big) ? callInt(c, QOpenBuf(self(), tag, head(cs)), tag, 10000n) : 0n);
      const rtag = (al_truthy(big) ? callTag() : tag);
      if ((sid < 0n)) {
        return null;
      } else {
        send(
          p,
          (
            al_truthy(big)
              ? QSendRecv(self(), rtag, sid, sendParts(p, sid, tail(cs)), tmo)
              : QOpenSendRecv(self(), tag, data, tmo)
          )
        );
        return quicAwait(p, rtag, fxSatAdd(imax(0n, tmo), 5000n), QRRpc(tg, s2, d, fin, ok), (al_truthy(ok) ? cons(s2, cons(d, fin)) : null), null);
      }
    }
  }

  /** Record an application-level GOAWAY id on the QUIC connection so quic-stream-rpc fails fast without an extra RPC. */
  /** @caps (!io !actors) */
  export function quicSetGoaway(c: QuicConn, id: bigint): boolean {
    const tag = callTag();
    return callBool(c, QSetGoaway(self(), tag, id), tag, 5000n);
  }

  /** Initiate an RFC 9001 Section 6.2 self-initiated 1-RTT Key Update; returns nil if not yet permitted. */
  /** @caps (!io !actors) */
  export function quicKeyUpdate(c: QuicConn): boolean {
    const tag = callTag();
    return callBool(c, QKeyUpdate(self(), tag), tag, 10000n);
  }

  /** Send a request and wait for its QRPair reply, returning defval on timeout or dead connection. */
  // local
  /** @caps (!io !actors) */
  function callPair(c: QuicConn, msg: QMsg, tag: bigint, defval: [bigint, bigint]): [bigint, bigint] {
    const p = quicconnPid(c);
    if ((!al_truthy(qtx.pidAliveP(p)))) {
      return defval;
    } else {
      send(p, msg);
      return quicAwait(p, tag, 5000n, QRPair(tg, a, b), cons(a, b), defval);
    }
  }

  /** Return (tx-key-phase . completed-key-updates) for a connection, or (-1 . -1) if closed. */
  /** @caps (!io !actors) */
  export function quicKeyPhase(c: QuicConn): [bigint, bigint] {
    const tag = callTag();
    return callPair(c, QKuInfo(self(), tag), tag, cons(-1n, -1n));
  }

  /** Return (gso-bursts . gso-packets) transmitted on this connection, or (0 . 0) if closed. */
  /** @caps (!io !actors) */
  export function quicGsoStats(c: QuicConn): [bigint, bigint] {
    const tag = callTag();
    return callPair(c, QGsoInfo(self(), tag), tag, cons(0n, 0n));
  }

  /** Receive available stream data: (data . fin), ("" . nil) on timeout, nil on reset/close/error. */
  /** @caps (!io !actors) */
  export function quicStreamRecv(c: QuicConn, sid: bigint, tmo: bigint): [string, boolean] | null {
    const p = quicconnPid(c);
    if ((!al_truthy(qtx.pidAliveP(p)))) {
      return null;
    } else {
      const tag = callTag();
      send(p, QRecv(self(), tag, sid, tmo));
      return quicAwait(p, tag, fxSatAdd(imax(0n, tmo), 5000n), QRData(tg, d, fin, ok), (al_truthy(ok) ? cons(d, fin) : null), null);
    }
  }

  /** Abort sending on a stream with RESET_STREAM and an application error code. */
  /** @caps (!io !actors) */
  export function quicStreamReset(c: QuicConn, sid: bigint, code: bigint): boolean {
    const tag = callTag();
    return callBool(c, QReset(self(), tag, sid, code), tag, 10000n);
  }

  /**
   * Fire-and-forget cancel of both directions of a stream with one application error code: STOP_SENDING unless
   * the peer finished or the stream is our unidirectional one, RESET_STREAM unless it is the peer's; other streams go on.
   */
  /** @caps !actors */
  export function quicStreamAbort(c: QuicConn, sid: bigint, code: bigint): boolean {
    return send(quicconnPid(c), QAbort(sid, code));
  }

  /** Ask for the next peer-initiated stream; the reply is (QRInt tag sid-or--1). */
  /** @caps !actors */
  export function quicAcceptStreamAsync(c: QuicConn, tag: bigint, tmo: bigint): boolean {
    return send(quicconnPid(c), QAcceptStream(self(), tag, tmo));
  }

  /** Ask for the next peer-initiated stream plus any already-buffered bidi data; reply is (QRRpc tag sid data fin ok). */
  /** @caps !actors */
  export function quicAcceptStreamDataAsync(c: QuicConn, tag: bigint, tmo: bigint): boolean {
    return send(quicconnPid(c), QAcceptStreamData(self(), tag, tmo));
  }

  /** Wait up to tmo ms for the next peer-initiated stream id, or -1. */
  /** @caps (!io !actors) */
  export function quicAcceptStream(c: QuicConn, tmo: bigint): bigint {
    const tag = callTag();
    return callInt(c, QAcceptStream(self(), tag, tmo), tag, fxSatAdd(imax(0n, tmo), 5000n));
  }

  /**
   * Gracefully close: wait (up to 2 s) for queued stream data to be acknowledged, then send an
   * application CONNECTION_CLOSE with code and reason.
   */
  /** @caps (!io !actors) */
  export function quicClose(c: QuicConn, code: bigint, reason: string): boolean {
    const tag = callTag();
    return callBool(c, QClose(self(), tag, code, reason), tag, 10000n);
  }

  /** Snapshot of congestion, loss and close statistics, or nil if the connection actor is gone. */
  /** @caps (!io !actors) */
  export function quicStats(c: QuicConn): QuicStats | null {
    const p = quicconnPid(c);
    if ((!al_truthy(qtx.pidAliveP(p)))) {
      return null;
    } else {
      const tag = callTag();
      send(p, QInfo(self(), tag));
      return quicAwait(p, tag, 5000n, QRInfo(tg, info), info, null);
    }
  }

}

