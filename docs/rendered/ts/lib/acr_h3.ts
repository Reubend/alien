// [Alien pure view (ts) | 169 fns, 16 structs | 63 effectful]
// effects: spawn=9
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

import * as net from "./acr_net";

import * as sup from "./acr_supervisor";

import * as q from "./acr_quic";

import * as qw from "./acr_quic_wire";

import * as qp from "./acr_h3_qpack";

import * as h1x from "./http1_lex";

import * as res from "./result";

export namespace acr_h3 {
  // export: h3frame, h3data, h3headers, h3settings, h3goaway, h3cancelpush, h3maxpushid, h3unknown, h3request, h3response, h3server, h3client, make-h3request, h3request-method, h3request-path, h3request-authority, h3request-headers, h3request-body, make-h3response, h3response-status, h3response-headers, h3response-body, h3client-conn, qpack-static-count, qpack-static-entry, qpack-encode-int, qpack-decode-int, qpack-encode-field-section, qpack-decode-field-section, h3-encode-frame, h3-encode-frames, h3-decode-frames, h3-header-get, h3-parse-request, h3-parse-response, h3-parse-response-with, h3-control-check, h3-control-check-client, h3-request-frame-check, h3-uni-check, h3-scan-data-bytes, h3-qpack-enc-check, h3-qpack-parse-probe, acr-h3-start, acr-h3-start-opts, acr-h3-start-qpack, acr-h3-port, acr-h3-stop, acr-h3-stop-deadline, acr-h3-connect, acr-h3-connect-qpack, acr-h3-qpack-stats, acr-h3-client-with-authority, acr-h3-request, acr-h3-request-cap, acr-h3-request-cap-result, acr-h3-goaway, acr-h3-client-polling, acr-h3-close

  /** Encode v with an n-bit prefix; flags supplies the bits above the prefix in the first byte. */
  export function qpackEncodeInt(flags: bigint, n: bigint, v: bigint): string {
    return qp.qpackEncodeInt(flags, n, v);
  }

  /** Decode an n-bit prefix integer at off as (value . next-offset), or nil when truncated/oversized. */
  export function qpackDecodeInt(s: string, off: bigint, n: bigint): [bigint, bigint] | null {
    return qp.qpackDecodeInt(s, off, n);
  }

  /** Number of static table entries (99). */
  export function qpackStaticCount(): bigint {
    return qp.qpackStaticCount();
  }

  /** Static table entry i as (name . value); i must be 0..98. */
  export function qpackStaticEntry(i: bigint): [string, string] {
    return qp.qpackStaticEntry(i);
  }

  /** Encode a static-only field section (Required Insert Count = 0, Delta Base = 0). */
  export function qpackEncodeFieldSection(fields: readonly [string, string][]): string {
    return qp.qpackEncodeFieldSectionStatic(fields);
  }

  /** Decode a static-only field section (rejecting dynamic references and Huffman literals). */
  export function qpackDecodeFieldSection(s: string): readonly [string, string][] | null {
    return qp.qpackDecodeFieldSectionStatic(s);
  }

  /** Value of the first field named name, or "". */
  export function h3HeaderGet(fs: readonly [string, string][], name: string): string {
    if ((fs === null)) {
      return "";
    } else if (al_equal(head(fs)[0], name)) {
      return head(fs)[1];
    } else {
      return h3HeaderGet(tail(fs), name);
    }
  }

  /** HTTP/3 frames; H3Unknown keeps reserved/unknown frame types so receivers can skip them. */
  export type H3Frame = { tag: "H3Data"; data: string } | { tag: "H3Headers"; block: string } | { tag: "H3Settings"; pairs: readonly [bigint, bigint][] } | { tag: "H3Goaway"; id: bigint } | { tag: "H3CancelPush"; id: bigint } | { tag: "H3MaxPushId"; id: bigint } | { tag: "H3Unknown"; ftype: bigint; payload: string };
  export function H3Data(data: string): H3Frame { return { tag: "H3Data", data }; }
  export function H3Headers(block: string): H3Frame { return { tag: "H3Headers", block }; }
  export function H3Settings(pairs: readonly [bigint, bigint][]): H3Frame { return { tag: "H3Settings", pairs }; }
  export function H3Goaway(id: bigint): H3Frame { return { tag: "H3Goaway", id }; }
  export function H3CancelPush(id: bigint): H3Frame { return { tag: "H3CancelPush", id }; }
  export function H3MaxPushId(id: bigint): H3Frame { return { tag: "H3MaxPushId", id }; }
  export function H3Unknown(ftype: bigint, payload: string): H3Frame { return { tag: "H3Unknown", ftype, payload }; }

  /** Encode a varint the library produced itself; an out-of-range value is a bug. */
  // local
  function vlq(v: bigint): string {
    const e = q.quicVlqEncode(v);
    if ((e === null)) {
      throw new Error("acr_h3: varint out of range");
    } else {
      return e;
    }
  }

  /** Encode SETTINGS identifier/value pairs. */
  // local
  function encSettings(ps: readonly [bigint, bigint][], acc: readonly string[]): string {
    if ((ps === null)) {
      return bytesConcat(reverse(acc));
    } else {
      return encSettings(tail(ps), cons((vlq(head(ps)[0]) + vlq(head(ps)[1])), acc));
    }
  }

  /** Frame type and payload of a frame. */
  // local
  function frameParts(f: H3Frame): [bigint, string] {
    const __xar_m = f;
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H3Data")) {
      const d = __xar_m.data;
      return cons(0n, d);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H3Headers")) {
      const b = __xar_m.block;
      return cons(1n, b);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H3Settings")) {
      const ps = __xar_m.pairs;
      return cons(4n, encSettings(ps, null));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H3Goaway")) {
      const id = __xar_m.id;
      return cons(7n, vlq(id));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H3CancelPush")) {
      const id = __xar_m.id;
      return cons(3n, vlq(id));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H3MaxPushId")) {
      const id = __xar_m.id;
      return cons(13n, vlq(id));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H3Unknown")) {
      const ft = __xar_m.ftype;
      const p = __xar_m.payload;
      return cons(ft, p);
    }
    return null;
  }

  /** Wire encoding: type varint, length varint, payload. */
  export function h3EncodeFrame(f: H3Frame): string {
    const p = frameParts(f);
    return (vlq(p[0]) + vlq(al_len(p[1])) + p[1]);
  }

  /** Append type varint, length varint, and payload of each frame into a single reversed chunk list. */
  // local
  function h3EncParts(fs: readonly H3Frame[], acc: readonly string[]): readonly string[] {
    if ((fs === null)) {
      return reverse(acc);
    } else {
      const p = frameParts(head(fs));
      return h3EncParts(tail(fs), cons(p[1], cons(vlq(al_len(p[1])), cons(vlq(p[0]), acc))));
    }
  }

  /** Concatenated wire encoding of several frames in a single bytes-concat allocation. */
  export function h3EncodeFrames(fs: readonly H3Frame[]): string {
    if ((fs === null)) {
      return "";
    } else {
      return bytesConcat(h3EncParts(fs, null));
    }
  }

  /** True for identifiers reserved for greasing (0x1f * N + 0x21). */
  // local
  function reservedId(v: bigint): boolean {
    return (al_bool((v >= 33n)) && al_bool((al_mod(al_wrap((v - 33n)), 31n) === 0n)));
  }

  /**
   * True when a SETTINGS payload is a complete list of pairs with no duplicate and no HTTP/2-only ids;
   * seen ids live in a map so the duplicate check stays linear.
   */
  // local
  function settingsValid(s: string, off: bigint, seen: ReadonlyMap<bigint, boolean>): boolean {
    if ((off >= al_len(s))) {
      return true;
    } else {
      const k = q.quicVlqDecode(s, off);
      if ((k === null)) {
        return null;
      } else {
        const v = q.quicVlqDecode(s, tail(k));
        if ((v === null)) {
          return null;
        } else if (((head(k) === 0n) || ((head(k) >= 2n) && (head(k) <= 5n)))) {
          return null;
        } else if (seen.has(head(k))) {
          return null;
        } else {
          return settingsValid(s, tail(v), mapPut(seen, head(k), true));
        }
      }
    }
  }

  /** Bind adjacent QUIC varint results without attempting the second read when the first fails. */
  // macro
  export function withVlqPair(names: unknown, s: unknown, off: unknown, ...body: readonly unknown[]): unknown {
    const fst = head(names);
    const snd = head(tail(names));
    return [sym("let*"), [[fst, [sym("q/quic-vlq-decode"), s, off]], [snd, [sym("if"), [sym("null"), fst], null, [sym("q/quic-vlq-decode"), s, [sym("cdr"), fst]]]]], ...body];
  }

  /** Decode the pairs of a validated SETTINGS payload. */
  // local
  function decSettings(s: string, off: bigint, acc: readonly [bigint, bigint][]): readonly [bigint, bigint][] {
    return withVlqPair(k(v), s, off, (
      ((k === null) || (v === null))
        ? reverse(acc)
        : decSettings(s, tail(v), cons(cons(head(k), head(v)), acc))
    ));
  }

  /** Decode a payload that must be exactly one varint. */
  // local
  function decOne(p: string): bigint {
    const r = q.quicVlqDecode(p, 0n);
    if (((!(r === null)) && (tail(r) === al_len(p)))) {
      return head(r);
    } else {
      return -1n;
    }
  }

  /** Build a frame of type ft from its payload; nil for malformed payloads, PUSH_PROMISE and HTTP/2 types. */
  // local
  function makeFrame(ft: bigint, p: string): H3Frame | null {
    if ((ft === 0n)) {
      return H3Data(p);
    } else if ((ft === 1n)) {
      return H3Headers(p);
    } else if ((ft === 4n)) {
      if (al_truthy(settingsValid(p, 0n, new Map()))) {
        return H3Settings(decSettings(p, 0n, null));
      } else {
        return null;
      }
    } else if (((ft === 3n) || (ft === 7n) || (ft === 13n))) {
      const v = decOne(p);
      if ((v < 0n)) {
        return null;
      } else if ((ft === 3n)) {
        return H3CancelPush(v);
      } else if ((ft === 7n)) {
        return H3Goaway(v);
      } else {
        return H3MaxPushId(v);
      }
    } else if (((ft === 2n) || (ft === 5n) || (ft === 6n) || (ft === 8n) || (ft === 9n))) {
      return null;
    } else {
      return H3Unknown(ft, p);
    }
  }

  /**
   * Status of the frame at off: 1 complete, 0 incomplete, -1 malformed (a varint that does not decode
   * although 8 bytes are present); bounds use subtraction so a huge length cannot wrap.
   */
  // local
  function frameStatus(s: string, off: bigint): bigint {
    const t1 = q.quicVlqDecode(s, off);
    if ((t1 === null)) {
      if ((8n <= al_wrap((al_len(s) - off)))) {
        return -1n;
      } else {
        return 0n;
      }
    } else {
      const l1 = q.quicVlqDecode(s, tail(t1));
      if ((l1 === null)) {
        if ((8n <= al_wrap((al_len(s) - tail(t1))))) {
          return -1n;
        } else {
          return 0n;
        }
      } else if (((head(l1) < 0n) || (head(l1) > al_wrap((al_len(s) - tail(l1)))))) {
        return 0n;
      } else {
        return 1n;
      }
    }
  }

  /** Decode the complete frame at off as (frame . next). */
  // local
  function frameAt(s: string, off: bigint): [H3Frame, bigint] | null {
    return withVlqPair(t1(l1), s, off, (
      ((t1 === null) || (l1 === null))
        ? null
        : (() => {
          const p0 = tail(l1);
          const n = head(l1);
          const f = (
            ((n < 0n) || (n > al_wrap((al_len(s) - p0))))
              ? null
              : makeFrame(head(t1), al_sub(s, p0, al_wrap((p0 + n))))
          );
          if ((f === null)) {
            return null;
          } else {
            return cons(f, al_wrap((p0 + n)));
          }
        })()
    ));
  }

  /** Decode every frame in a complete buffer. */
  // local
  function decFrames(s: string, off: bigint, acc: readonly H3Frame[]): readonly H3Frame[] | null {
    if ((off >= al_len(s))) {
      return reverse(acc);
    } else {
      const r = frameAt(s, off);
      if ((r === null)) {
        return null;
      } else {
        return decFrames(s, tail(r), cons(head(r), acc));
      }
    }
  }

  /** Decode a complete sequence of frames (a finished request or response stream), or nil. */
  export function h3DecodeFrames(s: string): readonly H3Frame[] | null {
    return decFrames(s, 0n, null);
  }

  /** An HTTP/3 request as seen by handlers (headers exclude pseudo-header fields). */
  export interface H3Request {
    readonly method: string;
    readonly path: string;
    readonly authority: string;
    readonly headers: readonly [string, string][];
    readonly body: string;
  }

  /** An HTTP/3 response (headers exclude :status). */
  export interface H3Response {
    readonly status: bigint;
    readonly headers: readonly [string, string][];
    readonly body: string;
  }

  /** Command protocol for pooled per-connection HTTP/3 request worker actors. */
  export type H3WkCmd = { tag: "H3WkRun"; sid: bigint; qon: boolean; init: string; initFin: boolean } | { tag: "H3WkPooled" } | { tag: "H3WkStop" };
  export function H3WkRun(sid: bigint, qon: boolean, init: string, initFin: boolean): H3WkCmd { return { tag: "H3WkRun", sid, qon, init, initFin }; }
  export function H3WkPooled(): H3WkCmd { return { tag: "H3WkPooled" }; }
  export function H3WkStop(): H3WkCmd { return { tag: "H3WkStop" }; }

  /**
   * Control protocol of HTTP/3 server and client helper actors. H3Charge asks a server connection
   * actor to reserve n buffered request-body bytes for the sending stream (n <= 0 releases, unanswered).
   */
  export type H3Ctl = { _tag: "H3Stop"; reply: Pid<H3Ack>; tag: bigint } | { _tag: "H3StopDeadline"; reply: Pid<H3Ack>; tag: bigint; dlNs: bigint } | { _tag: "H3GoawaySeen"; id: bigint } | { _tag: "H3PeerSettings"; qcap: bigint; qblocked: bigint } | { _tag: "H3QpackEncBytes"; data: string } | { _tag: "H3QpackDecBytes"; data: string } | { _tag: "H3QpackEncReq"; reply: Pid<H3Ack>; tag: bigint; sid: bigint; fields: readonly [string, string][] } | { _tag: "H3QpackDecReq"; reply: Pid<H3Ack>; tag: bigint; sid: bigint; blk: string } | { _tag: "H3QpackCancel"; sid: bigint } | { _tag: "H3QpackStats"; reply: Pid<H3Ack>; tag: bigint } | { _tag: "H3Query"; reply: Pid<H3Ack>; tag: bigint } | { _tag: "H3Polling"; reply: Pid<H3Ack>; tag: bigint } | { _tag: "H3Claim"; reply: Pid<H3Ack>; tag: bigint; ty: bigint } | { _tag: "H3Charge"; reply: Pid<H3Ack>; tag: bigint; n: bigint } | { _tag: "H3WkDone"; w: Pid<H3WkCmd>; sid: bigint; reuse: boolean };
  export function H3Stop(reply: Pid<H3Ack>, tag: bigint): H3Ctl { return { _tag: "H3Stop", reply, tag }; }
  export function H3StopDeadline(reply: Pid<H3Ack>, tag: bigint, dlNs: bigint): H3Ctl { return { _tag: "H3StopDeadline", reply, tag, dlNs }; }
  export function H3GoawaySeen(id: bigint): H3Ctl { return { _tag: "H3GoawaySeen", id }; }
  export function H3PeerSettings(qcap: bigint, qblocked: bigint): H3Ctl { return { _tag: "H3PeerSettings", qcap, qblocked }; }
  export function H3QpackEncBytes(data: string): H3Ctl { return { _tag: "H3QpackEncBytes", data }; }
  export function H3QpackDecBytes(data: string): H3Ctl { return { _tag: "H3QpackDecBytes", data }; }
  export function H3QpackEncReq(reply: Pid<H3Ack>, tag: bigint, sid: bigint, fields: readonly [string, string][]): H3Ctl { return { _tag: "H3QpackEncReq", reply, tag, sid, fields }; }
  export function H3QpackDecReq(reply: Pid<H3Ack>, tag: bigint, sid: bigint, blk: string): H3Ctl { return { _tag: "H3QpackDecReq", reply, tag, sid, blk }; }
  export function H3QpackCancel(sid: bigint): H3Ctl { return { _tag: "H3QpackCancel", sid }; }
  export function H3QpackStats(reply: Pid<H3Ack>, tag: bigint): H3Ctl { return { _tag: "H3QpackStats", reply, tag }; }
  export function H3Query(reply: Pid<H3Ack>, tag: bigint): H3Ctl { return { _tag: "H3Query", reply, tag }; }
  export function H3Polling(reply: Pid<H3Ack>, tag: bigint): H3Ctl { return { _tag: "H3Polling", reply, tag }; }
  export function H3Claim(reply: Pid<H3Ack>, tag: bigint, ty: bigint): H3Ctl { return { _tag: "H3Claim", reply, tag, ty }; }
  export function H3Charge(reply: Pid<H3Ack>, tag: bigint, n: bigint): H3Ctl { return { _tag: "H3Charge", reply, tag, n }; }
  export function H3WkDone(w: Pid<H3WkCmd>, sid: bigint, reuse: boolean): H3Ctl { return { _tag: "H3WkDone", w, sid, reuse }; }

  /** Replies to H3Ctl RPCs. */
  export type H3Ack = { _tag: "H3Ok"; tag: bigint; v: bigint } | { _tag: "H3EncReply"; tag: bigint; blk: string } | { _tag: "H3DecReply"; tag: bigint; fields: readonly [string, string][] | null; err: bigint } | { _tag: "H3Pair"; tag: bigint; a: bigint; b: bigint };
  export function H3Ok(tag: bigint, v: bigint): H3Ack { return { _tag: "H3Ok", tag, v }; }
  export function H3EncReply(tag: bigint, blk: string): H3Ack { return { _tag: "H3EncReply", tag, blk }; }
  export function H3DecReply(tag: bigint, fields: readonly [string, string][] | null, err: bigint): H3Ack { return { _tag: "H3DecReply", tag, fields, err }; }
  export function H3Pair(tag: bigint, a: bigint, b: bigint): H3Ack { return { _tag: "H3Pair", tag, a, b }; }

  /** Running HTTP/3 server handle. */
  export interface H3Server {
    readonly lst: q.Quiclistener;
    readonly pid: Pid<H3Ctl>;
    readonly port: bigint;
  }

  /** Connected HTTP/3 client handle: QUIC connection, control stream id, helper actor, authority, and QPACK flag. */
  export interface H3Client {
    readonly conn: q.Quicconn;
    readonly ctlSid: bigint;
    readonly ctl: Pid<H3Ctl>;
    readonly host: string;
    readonly qpack: boolean;
  }

  /** Our SETTINGS: QPACK table capacity & blocked stream cap, 64 KiB field sections, plus one grease pair. */
  // local
  function ourSettings(qcap: bigint, qblocked: bigint): H3Frame {
    return H3Settings([cons(1n, qcap), cons(7n, qblocked), cons(6n, 65536n), cons(64n, 7n)]);
  }

  /** Control stream preface: stream type 0x00, SETTINGS, then a reserved frame receivers must skip. */
  // local
  function controlPreface(qcap: bigint, qblocked: bigint): string {
    return (bytesByte(0n) + h3EncodeFrame(ourSettings(qcap, qblocked)) + h3EncodeFrame(H3Unknown(33n, "grease")));
  }

  /** Lowercase ASCII header names (RFC 9114 Section 4.2 requires lowercase field names). */
  // local
  function lowerLoop(s: string, i: bigint, acc: readonly string[]): string {
    if ((i >= al_len(s))) {
      return bytesConcat(reverse(acc));
    } else {
      const c = al_at(s, i);
      return lowerLoop(s, al_wrap((i + 1n)), cons(bytesByte((((c >= 65n) && (c <= 90n)) ? al_wrap((c + 32n)) : c)), acc));
    }
  }

  /** Lowercase every header name. */
  // local
  function lowerHeaders(hs: readonly [string, string][], acc: readonly [string, string][]): readonly [string, string][] {
    if ((hs === null)) {
      return reverse(acc);
    } else {
      return lowerHeaders(tail(hs), cons(cons(lowerLoop(head(hs)[0], 0n, null), head(hs)[1]), acc));
    }
  }

  /**
   * True for an RFC 9110 tchar that may appear in an HTTP/3 field name: lowercase letters, digits and
   * !#$%&'*+-.^_`|~ (uppercase is malformed in HTTP/3, RFC 9114 Section 4.2).
   */
  // local
  function tcharLower(c: bigint): boolean {
    return (
      (al_bool((c >= 97n)) && al_bool((c <= 122n))) ||
      (
        (al_bool((c >= 48n)) && al_bool((c <= 57n))) ||
        (
          al_bool((c === 33n)) ||
          (
            al_bool((c === 35n)) ||
            (
              al_bool((c === 36n)) ||
              (
                al_bool((c === 37n)) ||
                (
                  al_bool((c === 38n)) ||
                  (
                    al_bool((c === 39n)) ||
                    (
                      al_bool((c === 42n)) ||
                      (
                        al_bool((c === 43n)) ||
                        (
                          al_bool((c === 45n)) ||
                          (
                            al_bool((c === 46n)) ||
                            (
                              al_bool((c === 94n)) ||
                              (
                                al_bool((c === 95n)) ||
                                (al_bool((c === 96n)) || (al_bool((c === 124n)) || al_bool((c === 126n))))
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
      )
    );
  }

  /** True when s[i..] is non-empty and made only of lowercase tchar bytes (an RFC 9110 token). */
  // local
  function tokenLower(s: string, i: bigint): boolean {
    if ((i >= al_len(s))) {
      return al_bool((i > 0n));
    } else if (al_truthy(tcharLower(al_at(s, i)))) {
      return tokenLower(s, al_wrap((i + 1n)));
    } else {
      return null;
    }
  }

  /** True for any RFC 9110 tchar byte (including uppercase letters, used to validate :method). */
  // local
  function tchar(c: bigint): boolean {
    return (((c >= 65n) && (c <= 90n)) ? true : tcharLower(c));
  }

  /** True when s[i..] is non-empty and made only of RFC 9110 tchar bytes. */
  // local
  function tokenOk(s: string, i: bigint): boolean {
    if ((i >= al_len(s))) {
      return al_bool((i > 0n));
    } else if (al_truthy(tchar(al_at(s, i)))) {
      return tokenOk(s, al_wrap((i + 1n)));
    } else {
      return null;
    }
  }

  /** True for an ASCII letter (A-Z or a-z). */
  // local
  function alphaP(c: bigint): boolean {
    return ((al_bool((c >= 65n)) && al_bool((c <= 90n))) || (al_bool((c >= 97n)) && al_bool((c <= 122n))));
  }

  /** True when s[i..] matches RFC 3986 Section 3.1 scheme tail characters (ALPHA / DIGIT / "+" / "-" / "."). */
  // local
  function schemeTail(s: string, i: bigint): boolean {
    if ((i >= al_len(s))) {
      return true;
    } else {
      const c = al_at(s, i);
      if ((al_truthy(alphaP(c)) ||
        ((c >= 48n) && (c <= 57n)) ||
        (c === 43n) ||
        (c === 45n) ||
        (c === 46n))) {
        return schemeTail(s, al_wrap((i + 1n)));
      } else {
        return null;
      }
    }
  }

  /** True when s is a valid RFC 3986 URI scheme. */
  // local
  function schemeOk(s: string): boolean {
    return ((al_len(s) > 0n) ? (al_truthy(alphaP(al_at(s, 0n))) ? schemeTail(s, 1n) : null) : null);
  }

  /** True when s contains ASCII space or horizontal tab. */
  // local
  function hasWs(s: string): boolean {
    return (al_bool((bytesFindByte(s, 0n, 32n) >= 0n)) || al_bool((bytesFindByte(s, 0n, 9n) >= 0n)));
  }

  /** True when s is a well-formed RFC 9114 Section 4.3.1 :authority or host value (non-empty host[:port]). */
  // local
  function authorityOk(s: string): boolean {
    return ((al_len(s) > 0n) ? h1x.validHostValueP(s) : null);
  }

  /** True when validated authority a carries an explicit ":port" suffix (RFC 9114 Section 4.4 CONNECT). */
  // local
  function hasPortP(a: string): boolean {
    const n = al_len(a);
    if ((n === 0n)) {
      return null;
    } else if ((al_at(a, 0n) === 91n)) {
      const rb = bytesFindByte(a, 1n, 93n);
      return (
        al_bool((rb > 1n)) &&
        (al_bool((al_wrap((rb + 2n)) < n)) && al_bool((al_at(a, al_wrap((rb + 1n))) === 58n)))
      );
    } else {
      return al_bool((bytesFindByte(a, 0n, 58n) > 0n));
    }
  }

  /** True when n is a valid field name: a lowercase token, or ':' followed by one for pseudo-headers. */
  // local
  function nameOk(n: string): boolean {
    if (al_truthy(pseudoP(n))) {
      return ((al_len(n) > 1n) ? tokenLower(al_sub(n, 1n, al_len(n)), 0n) : null);
    } else {
      return tokenLower(n, 0n);
    }
  }

  /** True for a byte allowed in a field value: HTAB, SP, VCHAR or obs-text (RFC 9110 Section 5.5). */
  // local
  function valueByte(b: bigint): boolean {
    return (al_bool((b === 9n)) || ((al_bool((b >= 32n)) && al_bool((b <= 126n))) || al_bool((b >= 128n))));
  }

  /** True when s[i..] holds only field value bytes. */
  // local
  function valueBytes(s: string, i: bigint): boolean {
    if ((i >= al_len(s))) {
      return true;
    } else if (al_truthy(valueByte(al_at(s, i)))) {
      return valueBytes(s, al_wrap((i + 1n)));
    } else {
      return null;
    }
  }

  /** True when b is SP or HTAB. */
  // local
  function owsByte(b: bigint): boolean {
    return (al_bool((b === 32n)) || al_bool((b === 9n)));
  }

  /**
   * True when s is not a valid field-content sequence: a control byte (NUL, CR, LF and other CTLs, DEL)
   * or leading/trailing SP/HTAB makes the field malformed (RFC 9114 Sections 4.2 and 10.3).
   */
  // local
  function hasCtl(s: string): boolean {
    return (
      (!(al_truthy(valueBytes(s, 0n))))
        ? true
        : (
          (al_len(s) > 0n)
            ? al_or(owsByte(al_at(s, 0n)), () => owsByte(al_at(s, al_wrap((al_len(s) - 1n)))))
            : null
        )
    );
  }

  /**
   * True when field names are lowercase RFC 9110 tokens, every value is valid field-content and every
   * pseudo-header precedes the regular fields.
   */
  // local
  function fieldsValid(fs: readonly [string, string][], seenRegular: boolean): boolean {
    if ((fs === null)) {
      return true;
    } else {
      const n = head(fs)[0];
      const pseudo = pseudoP(n);
      if (((!al_truthy(nameOk(n))) || al_truthy(hasCtl(head(fs)[1])))) {
        return null;
      } else if ((al_truthy(pseudo) && al_truthy(seenRegular))) {
        return null;
      } else {
        return fieldsValid(tail(fs), (al_truthy(seenRegular) ? seenRegular : al_bool((!al_truthy(pseudo)))));
      }
    }
  }

  /** True for a pseudo-header field name (leading colon). */
  // local
  function pseudoP(n: string): boolean {
    return (al_bool((al_len(n) > 0n)) && al_bool((al_at(n, 0n) === 58n)));
  }

  /**
   * True for connection-specific fields that make an HTTP/3 message malformed (RFC 9114 Section 4.2);
   * te is allowed only with the value "trailers".
   */
  // local
  function connSpecific(n: string, v: string): boolean {
    return (
      al_equal(n, "connection") ||
      (
        al_equal(n, "keep-alive") ||
        (
          al_equal(n, "proxy-connection") ||
          (
            al_equal(n, "transfer-encoding") ||
            (al_equal(n, "upgrade") || (al_equal(n, "te") && al_bool((!(al_equal(v, "trailers"))))))
          )
        )
      )
    );
  }

  /**
   * True when every pseudo-header is one of allowed and appears once, no connection-specific field is present,
   * and te: trailers appears at most once (RFC 9114 Sections 4.2 and 4.3).
   */
  // local
  function fieldsAllowed(fs: readonly [string, string][], allowed: readonly string[], seen: readonly string[]): boolean {
    if ((fs === null)) {
      return true;
    } else {
      const n = head(fs)[0];
      if (al_truthy(connSpecific(n, head(fs)[1]))) {
        return null;
      } else if (al_equal(n, "te")) {
        if ((!(member("te", seen) === null))) {
          return null;
        } else {
          return fieldsAllowed(tail(fs), allowed, cons("te", seen));
        }
      } else if (al_truthy(pseudoP(n))) {
        if (((member(n, allowed) === null) || (!(member(n, seen) === null)))) {
          return null;
        } else {
          return fieldsAllowed(tail(fs), allowed, cons(n, seen));
        }
      } else {
        return fieldsAllowed(tail(fs), allowed, seen);
      }
    }
  }

  /** Number of fields named name. */
  // local
  function countField(fs: readonly [string, string][], name: string, acc: bigint): bigint {
    if ((fs === null)) {
      return acc;
    } else {
      return countField(tail(fs), name, (al_equal(head(fs)[0], name) ? al_wrap((acc + 1n)) : acc));
    }
  }

  /** True when :authority and host headers (when present) are valid and consistent (RFC 9114 Section 4.3.1). */
  // local
  function hostAuthorityOk(fs: readonly [string, string][]): boolean {
    const ac = countField(fs, ":authority", 0n);
    const hc = countField(fs, "host", 0n);
    const au = h3HeaderGet(fs, ":authority");
    const ho = h3HeaderGet(fs, "host");
    return (
      (hc <= 1n)
        ? (
          al_truthy(((ac === 0n) ? true : authorityOk(au)))
            ? (
              (hc === 0n)
                ? true
                : (
                  al_truthy(authorityOk(ho))
                    ? (al_bool((ac === 0n)) || al_equal(lowerLoop(au, 0n, null), lowerLoop(ho, 0n, null)))
                    : null
                )
            )
            : null
        )
        : null
    );
  }

  /** True when :path is valid for the request scheme and method (RFC 9114 Section 4.3.1). */
  // local
  function pathOk(m: string, sc: string, p: string): boolean {
    const sl = lowerLoop(sc, 0n, null);
    return (
      al_bool((al_len(p) > 0n)) &&
      (
        al_bool((!al_truthy(hasWs(p)))) &&
        (
          al_bool((!(al_equal(sl, "http") || al_equal(sl, "https")))) ||
          (al_bool((al_at(p, 0n) === 47n)) || (al_equal(m, "OPTIONS") && al_equal(p, "*")))
        )
      )
    );
  }

  /**
   * True for a well-formed request header section: valid names/values, only request pseudo-headers, each at
   * most once, valid :method token, consistent :authority/host, and :scheme plus :path for every method but CONNECT.
   */
  // local
  function requestFieldsOk(fs: readonly [string, string][]): boolean {
    const m = h3HeaderGet(fs, ":method");
    const sc = h3HeaderGet(fs, ":scheme");
    const p = h3HeaderGet(fs, ":path");
    return (
      al_truthy(fieldsValid(fs, null))
        ? (
          al_truthy(fieldsAllowed(fs, [":method", ":scheme", ":authority", ":path"], null))
            ? (
              al_truthy(tokenOk(m, 0n))
                ? (
                  al_truthy(hostAuthorityOk(fs))
                    ? (
                      al_equal(m, "CONNECT")
                        ? (
                          (countField(fs, ":scheme", 0n) === 0n)
                            ? (
                              (countField(fs, ":path", 0n) === 0n)
                                ? ((countField(fs, ":authority", 0n) === 1n) ? hasPortP(h3HeaderGet(fs, ":authority")) : null)
                                : null
                            )
                            : null
                        )
                        : (al_truthy(schemeOk(sc)) ? pathOk(m, sc, p) : null)
                    )
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  }

  /** True for a well-formed response header section: valid names and exactly one :status pseudo-header. */
  // local
  function responseFieldsOk(fs: readonly [string, string][]): boolean {
    return (
      al_truthy(fieldsValid(fs, null))
        ? (
          al_truthy(fieldsAllowed(fs, [":status"], null))
            ? al_bool((countField(fs, ":status", 0n) === 1n))
            : null
        )
        : null
    );
  }

  /**
   * True when a decoded trailer section is well formed: valid names, no pseudo-headers, no
   * connection-specific fields, and no forbidden framing/routing trailers (RFC 9114 Section 4.1, RFC 9110 Section 6.5.1).
   */
  // local
  function trailersFieldsOk(fs: readonly [string, string][] | null): boolean {
    return (
      (!(fs === null))
        ? (
          al_truthy(fieldsValid(fs, null))
            ? (
              al_truthy(fieldsAllowed(fs, null, null))
                ? (
                  al_bool((countField(fs, "content-length", 0n) === 0n)) &&
                  (al_bool((countField(fs, "host", 0n) === 0n)) && al_bool((countField(fs, "te", 0n) === 0n)))
                )
                : null
            )
            : null
        )
        : null
    );
  }

  /** Regular (non-pseudo) fields in order. */
  // local
  function regularFields(fs: readonly [string, string][], acc: readonly [string, string][]): readonly [string, string][] {
    if ((fs === null)) {
      return reverse(acc);
    } else {
      return regularFields(tail(fs), (al_truthy(pseudoP(head(fs)[0])) ? acc : cons(head(fs), acc)));
    }
  }

  /** Split DATA bodies into frames of at most 16 KiB (zero-copy fast path for <= 16 KiB). */
  // local
  function dataFrames(body: string, off: bigint, acc: readonly H3Frame[]): readonly H3Frame[] {
    if (((off === 0n) && (al_len(body) === 0n))) {
      return null;
    } else if (((off === 0n) && (al_len(body) <= 16384n))) {
      return [H3Data(body)];
    } else if ((off >= al_len(body))) {
      return reverse(acc);
    } else {
      const e = ((al_wrap((off + 16384n)) < al_len(body)) ? al_wrap((off + 16384n)) : al_len(body));
      return dataFrames(body, e, cons(H3Data(al_sub(body, off, e)), acc));
    }
  }

  /** Parse a decimal string of 1..18 digits, or -1. */
  // local
  function parseDec(s: string, i: bigint, acc: bigint): bigint {
    if (((al_len(s) === 0n) || (al_len(s) > 18n))) {
      return -1n;
    } else if ((i >= al_len(s))) {
      return acc;
    } else if (((al_at(s, i) >= 48n) && (al_at(s, i) <= 57n))) {
      return parseDec(s, al_wrap((i + 1n)), al_wrap((al_wrap((acc * 10n)) + al_wrap((al_at(s, i) - 48n)))));
    } else {
      return -1n;
    }
  }

  /**
   * True when content-length appears at most once with a decimal value that (when check) equals the
   * received body length; duplicate, empty or non-numeric values are malformed.
   */
  // local
  function lengthOk(fields: readonly [string, string][], n: bigint, check: boolean): boolean {
    const k = countField(fields, "content-length", 0n);
    if ((k === 0n)) {
      return true;
    } else if ((k > 1n)) {
      return null;
    } else {
      const v = parseDec(h3HeaderGet(fields, "content-length"), 0n, 0n);
      return (al_bool((v >= 0n)) && (al_bool((!al_truthy(check))) || al_bool((v === n))));
    }
  }

  /** Parse a three-digit :status value in 100..599, or -1. */
  // local
  function parseStatus(s: string): bigint {
    if ((!(al_len(s) === 3n))) {
      return -1n;
    } else {
      const a = al_wrap((al_at(s, 0n) - 48n));
      const b = al_wrap((al_at(s, 1n) - 48n));
      const c = al_wrap((al_at(s, 2n) - 48n));
      if (((a < 1n) || (a > 5n) || (b < 0n) || (b > 9n) || (c < 0n) || (c > 9n))) {
        return -1n;
      } else {
        return al_wrap((al_wrap((a * 100n)) + al_wrap((al_wrap((b * 10n)) + c))));
      }
    }
  }

  /** Preserve connection-level framing errors without allocating a frame list. */
  export interface H3Parsed {
    readonly code: bigint;
    readonly fields: readonly [string, string][];
    readonly status: bigint;
    readonly body: string;
  }

  /** Bound work on frames that make no progress on headers or body bytes. */
  // local
  function ignorableFrameLimit(): bigint {
    return 8192n;
  }

  /** Maximum interim 1xx HEADERS frames accepted on one response stream (matches HTTP/1.1). */
  // local
  function interimLimit(): bigint {
    return 8n;
  }

  /** Charge empty DATA and extensions only, after checking for forbidden frame types. */
  // local
  function ignorableFrame(ft: bigint, n: bigint): boolean {
    if ((ft === 0n)) {
      return al_bool((n === 0n));
    } else {
      return al_bool((!(ft === 1n)));
    }
  }

  /** Connection-level error for a prohibited type or truncated frame header/payload. */
  // local
  function messageFrameError(ft: bigint, valid: boolean, response: boolean): bigint {
    if ((ft === 5n)) {
      if (al_truthy(response)) {
        return 264n;
      } else {
        return 261n;
      }
    } else if (al_truthy(reqForbidden(ft))) {
      return 261n;
    } else if ((!al_truthy(valid))) {
      return 262n;
    } else {
      return 0n;
    }
  }

  /** Verify initial headers. A valid interim response has status 1 until final headers arrive. */
  // local
  function messageStatus(fs: readonly [string, string][], response: boolean): bigint {
    if ((fs === null)) {
      return -1n;
    } else if ((!al_truthy(response))) {
      if (al_truthy(requestFieldsOk(fs))) {
        return 0n;
      } else {
        return -1n;
      }
    } else if ((!al_truthy(responseFieldsOk(fs)))) {
      return -1n;
    } else {
      const st = parseStatus(h3HeaderGet(fs, ":status"));
      if (((st < 0n) || (st === 101n))) {
        return -1n;
      } else if ((st >= 200n)) {
        return st;
      } else if (((countField(fs, "content-length", 0n) > 0n) || (countField(fs, "transfer-encoding", 0n) > 0n))) {
        return -1n;
      } else {
        return 1n;
      }
    }
  }

  /** Static QPACK field-section decoder adapter returning (fields . timed-out). */
  // local
  function decodeStatic(blk: string): [readonly [string, string][] | null, boolean] {
    return cons(qpackDecodeFieldSection(blk), null);
  }

  /**
   * Assemble DATA in an affine, growing buffer, with no per-frame slices or retained list cells.
   * Negative status (-1 malformed, -2 QPACK timeout) still checks frame envelopes but stops collecting payloads.
   */
  // local
  /** @caps !e @unique body: !strbuf */
  function messageLoop(wire: string, off: bigint, left: bigint, interim: bigint, response: boolean, decode: ((a0: string) => [readonly [string, string][] | null, boolean]), fs: readonly [string, string][], st: bigint, body: Strbuf, trailers: boolean): H3Parsed {
    if ((off === al_len(wire))) {
      return makeH3parsed(((st === -2n) ? -1n : 0n), fs, st, ((st < 0n) ? "" : strbufToStr(body)));
    } else {
      const size = al_len(wire);
      const typeOk = qw.vlqOk(wire, off, size);
      const ft = (al_truthy(typeOk) ? qw.vlqAt(wire, off) : -1n);
      const lo = (al_truthy(typeOk) ? al_wrap((off + qw.vlqSizeAt(wire, off))) : off);
      const lenOk = (al_truthy(typeOk) ? qw.vlqOk(wire, lo, size) : null);
      const p = (al_truthy(lenOk) ? al_wrap((lo + qw.vlqSizeAt(wire, lo))) : off);
      const n = (al_truthy(lenOk) ? qw.vlqAt(wire, lo) : 0n);
      const rem = (al_truthy(ignorableFrame(ft, n)) ? al_wrap((left - 1n)) : left);
      const err = messageFrameError(ft, (al_truthy(lenOk) ? al_bool((n <= al_wrap((size - p)))) : null), response);
      const end = ((err === 0n) ? al_wrap((p + n)) : p);
      if ((err > 0n)) {
        return makeH3parsed(err, null, -1n, "");
      } else if ((rem < 0n)) {
        return makeH3parsed(0n, null, -1n, "");
      } else if ((st < 0n)) {
        return messageLoop(wire, end, rem, interim, response, decode, null, st, body, null);
      } else if ((ft === 0n)) {
        if (((fs === null) || al_truthy(trailers))) {
          return messageLoop(wire, end, rem, interim, response, decode, null, -1n, body, null);
        } else if ((n === 0n)) {
          return messageLoop(wire, end, rem, interim, response, decode, fs, st, body, null);
        } else {
          return messageLoop(wire, end, rem, interim, response, decode, fs, st, strbufPushSliceBang(body, wire, p, end), null);
        }
      } else if ((ft === 1n)) {
        if ((fs === null)) {
          const dec = decode(al_sub(wire, p, end));
          const fields = head(dec);
          const status = (al_truthy(tail(dec)) ? -2n : messageStatus(fields, response));
          if (((status === 1n) && (interim >= interimLimit()))) {
            return makeH3parsed(0n, null, -1n, "");
          } else {
            return messageLoop(wire, end, rem, ((status === 1n) ? al_wrap((interim + 1n)) : interim), response, decode, (((status < 0n) || (status === 1n)) ? null : fields), status, body, null);
          }
        } else if ((!al_truthy(trailers))) {
          const dec = decode(al_sub(wire, p, end));
          if (al_truthy(tail(dec))) {
            return messageLoop(wire, end, rem, interim, response, decode, null, -2n, body, null);
          } else if (al_truthy(trailersFieldsOk(head(dec)))) {
            return messageLoop(wire, end, rem, interim, response, decode, fs, st, body, true);
          } else {
            return messageLoop(wire, end, rem, interim, response, decode, null, -1n, body, null);
          }
        } else {
          return messageLoop(wire, end, rem, interim, response, decode, null, -1n, body, null);
        }
      } else {
        return messageLoop(wire, end, rem, interim, response, decode, fs, st, body, trailers);
      }
    }
  }

  /** Build a validated request, checking content-length against the assembled DATA. */
  // local
  function parsedRequest(p: H3Parsed): H3Request | null {
    const fs = h3parsedFields(p);
    const body = h3parsedBody(p);
    if (((fs === null) || (!(al_truthy(lengthOk(fs, al_len(body), true)))))) {
      return null;
    } else {
      return makeH3request(
        h3HeaderGet(fs, ":method"),
        h3HeaderGet(fs, ":path"),
        h3HeaderGet(fs, ":authority"),
        regularFields(fs, null),
        body
      );
    }
  }

  /** Build a final response; HEAD, 204 and 304 forbid content independently of content-length. */
  // local
  function parsedResponse(p: H3Parsed, head_2: boolean): H3Response | null {
    const fs = h3parsedFields(p);
    const body = h3parsedBody(p);
    const st = h3parsedStatus(p);
    const noContent = (al_truthy(head_2) ? head_2 : (al_bool((st === 204n)) || al_bool((st === 304n))));
    if (((fs === null) ||
      (al_truthy(noContent) && (al_len(body) > 0n)) ||
      (!(al_truthy(lengthOk(fs, al_len(body), al_bool((!al_truthy(noContent))))))))) {
      return null;
    } else {
      return makeH3response(st, regularFields(fs, null), body);
    }
  }

  /** Parse a complete request with static QPACK, or nil on malformed or excessive framing. */
  export function h3ParseRequest(wire: string): H3Request | null {
    return parsedRequest(messageLoop(wire, 0n, ignorableFrameLimit(), 0n, null, decodeStatic, null, 0n, strbufNew(0n), null));
  }

  /** Parse a complete response with static QPACK, skipping valid interim responses. */
  export function h3ParseResponse(wire: string, head_2: boolean): H3Response | null {
    return parsedResponse(messageLoop(wire, 0n, ignorableFrameLimit(), 0n, true, decodeStatic, null, 0n, strbufNew(0n), null), head_2);
  }

  /** Parse a complete response with a caller-provided QPACK decoder for both headers and trailers. */
  /** @caps !e */
  export function h3ParseResponseWith(wire: string, head_2: boolean, decode: ((a0: string) => readonly [string, string][] | null)): H3Response | null {
    return parsedResponse(messageLoop(wire, 0n, ignorableFrameLimit(), 0n, true, ((blk: string) => {
      return cons(decode(blk), null);
    }), null, 0n, strbufNew(0n), null), head_2);
  }

  /**
   * Drop pseudo-headers, content-length, connection-specific, and invalid/CTL-bearing fields so
   * the library-generated message stays well formed and immune to header injection.
   */
  // local
  function userHeaders(hs: readonly [string, string][], acc: readonly [string, string][]): readonly [string, string][] {
    if ((hs === null)) {
      return reverse(acc);
    } else {
      const n = head(hs)[0];
      const v = head(hs)[1];
      return userHeaders(tail(hs), (
        (al_truthy(pseudoP(n)) ||
          (!al_truthy(nameOk(n))) ||
          al_truthy(hasCtl(v)) ||
          al_equal(n, "content-length") ||
          al_equal(n, "te") ||
          al_truthy(connSpecific(n, v)))
          ? acc
          : cons(head(hs), acc)
      ));
    }
  }

  /**
   * Response header fields for r. A HEAD response sends no content (RFC 9110 8.6): a strict decimal content-length
   * supplied by the handler is the GET length it reports; without one the body length is used when a body was
   * supplied, and content-length is omitted for an empty body.
   */
  // local
  function responseFields(r: H3Response, head_2: boolean): readonly [string, string][] {
    const body = h3responseBody(r);
    const st = h3responseStatus(r);
    const bare = (al_bool((st === 204n)) || al_bool((st === 304n)));
    const uhs = h3responseHeaders(r);
    const hcl = (
      al_truthy(head_2)
        ? parseDec(h3HeaderGet(lowerHeaders(uhs, null), "content-length"), 0n, 0n)
        : -1n
    );
    const cl = (al_truthy(bare) ? null : ((hcl >= 0n) ? [cons("content-length", al_str(hcl))] : ((al_truthy(head_2) && (al_len(body) === 0n)) ? null : [cons("content-length", al_str(al_len(body)))])));
    if ((uhs === null)) {
      return cons(cons(":status", al_str(st)), cl);
    } else {
      return append([cons(":status", al_str(st))], userHeaders(lowerHeaders(uhs, null), null), cl);
    }
  }

  /** Wire form of a response using a pre-encoded QPACK header block blk. */
  // local
  function responseWireBlk(r: H3Response, head_2: boolean, blk: string): string {
    const st = h3responseStatus(r);
    return h3EncodeFrames(cons(
      H3Headers(blk),
      (
        (al_truthy(head_2) || (st === 204n) || (st === 304n))
          ? null
          : dataFrames(h3responseBody(r), 0n, null)
      )
    ));
  }

  /** Wire form of a response using static-only QPACK encoding. */
  // local
  function responseWire(r: H3Response, head_2: boolean): string {
    return responseWireBlk(r, head_2, qpackEncodeFieldSection(responseFields(r, head_2)));
  }

  /**
   * H3 connection error for the first frame that may not appear on a request stream (RFC 9114 Sections
   * 7.1, 7.2): HTTP/2-only types (0x02, 0x06, 0x08, 0x09) and control-only frames (CANCEL_PUSH,
   * SETTINGS, GOAWAY, MAX_PUSH_ID) are H3_FRAME_UNEXPECTED (261), as is a client's PUSH_PROMISE; a
   * server's PUSH_PROMISE is H3_ID_ERROR (264) since push is never enabled, and a frame truncated by the
   * end of the stream is H3_FRAME_ERROR (262). Budget exhaustion is stream-local, so returns 0.
   */
  // local
  function requestFrameCode(s: string, off: bigint, fromServer: boolean, left: bigint): bigint {
    if ((off === al_len(s))) {
      return 0n;
    } else {
      return withVlqPair(t1(l1), s, off, (() => {
        const ft = ((t1 === null) ? -1n : head(t1));
        const err = messageFrameError(ft, (al_bool((!(l1 === null))) && al_bool((head(l1) <= al_wrap((al_len(s) - tail(l1)))))), fromServer);
        if (((err > 0n) || (l1 === null))) {
          return err;
        } else if ((!(al_truthy(ignorableFrame(ft, head(l1)))))) {
          return requestFrameCode(s, al_wrap((tail(l1) + head(l1))), fromServer, left);
        } else if ((left === 0n)) {
          return 0n;
        } else {
          return requestFrameCode(s, al_wrap((tail(l1) + head(l1))), fromServer, al_wrap((left - 1n)));
        }
      })());
    }
  }

  /**
   * Frame types never allowed on a request stream (RFC 9114 Section 7.2): reserved HTTP/2 types, SETTINGS,
   * PUSH_PROMISE, GOAWAY and MAX_PUSH_ID.
   */
  // local
  function reqForbidden(ft: bigint): boolean {
    return ((al_bool((ft >= 2n)) && al_bool((ft <= 9n))) || al_bool((ft === 13n)));
  }

  /** Test hook: the H3 connection error for a complete request (from-server nil) or response stream, or 0. */
  export function h3RequestFrameCheck(wire: string, fromServer: boolean): bigint {
    return requestFrameCode(wire, 0n, fromServer, ignorableFrameLimit());
  }

  /**
   * Incremental response scan for the wire/body caps. Negative ft marks start (-1), a framing error (-2),
   * or an exhausted frame budget (-3). hb holds a split header; left counts ignorable frame slots; hdrs
   * counts HEADERS frames and phase tracks DATA/trailers (0 before DATA, 1 after DATA, 2 after trailers).
   */
  export interface H3Scan {
    readonly ft: bigint;
    readonly rem: bigint;
    readonly data: bigint;
    readonly hb: string;
    readonly left: bigint;
    readonly hdrs: bigint;
    readonly phase: bigint;
  }

  /** Advance the response byte counter without per-frame allocations. Only a split header needs copying. */
  // local
  function scanChunkLoop(s: string, i: bigint, ft: bigint, rem: bigint, n: bigint, hb: string, left: bigint, hdrs: bigint, phase: bigint): H3Scan {
    if (((i >= al_len(s)) || (ft <= -2n))) {
      return makeH3scan(ft, rem, n, hb, left, hdrs, phase);
    } else if ((rem > 0n)) {
      const k = ((rem < al_wrap((al_len(s) - i))) ? rem : al_wrap((al_len(s) - i)));
      return scanChunkLoop(s, al_wrap((i + k)), ft, al_wrap((rem - k)), ((ft === 0n) ? al_wrap((n + k)) : n), "", left, hdrs, phase);
    } else {
      const carry = al_len(hb);
      const start = ((carry === 0n) ? i : 0n);
      const end = ((al_wrap((i + 16n)) < al_len(s)) ? al_wrap((i + 16n)) : al_len(s));
      const b = ((carry === 0n) ? s : (hb + al_sub(s, i, end)));
      const typeOk = qw.vlqOk(b, start, al_len(b));
      const ty = (al_truthy(typeOk) ? qw.vlqAt(b, start) : -1n);
      const lo = (al_truthy(typeOk) ? al_wrap((start + qw.vlqSizeAt(b, start))) : start);
      const lenOk = (al_truthy(typeOk) ? qw.vlqOk(b, lo, al_len(b)) : null);
      if ((al_truthy(reqForbidden(ty)) || ((!al_truthy(lenOk)) && (al_wrap((al_len(b) - lo)) >= 8n)))) {
        return makeH3scan(-2n, 0n, n, "", left, hdrs, phase);
      } else if (al_truthy(lenOk)) {
        const next = al_wrap((lo + qw.vlqSizeAt(b, lo)));
        const size = qw.vlqAt(b, lo);
        const slots = (al_truthy(ignorableFrame(ty, size)) ? al_wrap((left - 1n)) : left);
        const hdrOver = ((ty === 1n) ? ((phase === 0n) ? al_bool((hdrs >= al_wrap((interimLimit() + 2n)))) : ((phase === 1n) ? null : true)) : (((ty === 0n) && (phase === 0n)) ? al_bool((hdrs > al_wrap((interimLimit() + 1n)))) : null));
        const nhdrs = ((ty === 1n) ? al_wrap((hdrs + 1n)) : hdrs);
        const nphase = (((ty === 1n) && (phase === 1n)) ? 2n : (((ty === 0n) && (phase === 0n) && (hdrs > 0n)) ? 1n : phase));
        if (((slots < 0n) || al_truthy(hdrOver))) {
          return makeH3scan(-3n, 0n, n, "", 0n, nhdrs, nphase);
        } else {
          return scanChunkLoop(s, ((carry === 0n) ? next : al_wrap((i + al_wrap((next - carry))))), ty, size, n, "", slots, nhdrs, nphase);
        }
      } else {
        return makeH3scan(ft, 0n, n, (hb + al_sub(s, i, al_len(s))), left, hdrs, phase);
      }
    }
  }

  /** Count DATA while receiving, so over-cap responses can be refused before FIN. */
  // local
  function scanChunk(sc: H3Scan, s: string, i: bigint): H3Scan {
    return scanChunkLoop(s, i, h3scanFt(sc), h3scanRem(sc), h3scanData(sc), h3scanHb(sc), h3scanLeft(sc), h3scanHdrs(sc), h3scanPhase(sc));
  }

  /** Test hook: DATA bytes counted across chunks, -1 for a bad header, or -2 for frame-budget exhaustion. */
  export function h3ScanDataBytes(chunks: readonly string[]): bigint {
    const sc = scanAll(makeH3scan(-1n, 0n, 0n, "", ignorableFrameLimit(), 0n, 0n), chunks);
    const ft = h3scanFt(sc);
    if ((ft === -3n)) {
      return -2n;
    } else if ((ft === -2n)) {
      return -1n;
    } else {
      return h3scanData(sc);
    }
  }

  /** Scan every chunk in order. */
  // local
  function scanAll(sc: H3Scan, cs: readonly string[]): H3Scan {
    if ((cs === null)) {
      return sc;
    } else {
      return scanAll(scanChunk(sc, head(cs), 0n), tail(cs));
    }
  }

  /**
   * Scan a response stream as chunks arrive. Pass FIN or bad framing to the final parser but report the
   * ignorable-frame budget, byte caps (64 MiB raw or cap + 128 KiB) and deadline separately.
   */
  // local
  /** @caps (!io !actors) */
  function readResponse(c: q.Quicconn, sid: bigint, acc: readonly string[], total: bigint, sc: H3Scan, fin: boolean, cap: bigint, deadline: bigint): [string, string] {
    const left = al_wrap(al_div(al_wrap((deadline - sysTimeNs())), 1000000n));
    const raw = (((cap >= 0n) && (cap < al_wrap((67108864n - 131072n)))) ? al_wrap((cap + 131072n)) : 67108864n);
    if ((h3scanFt(sc) === -3n)) {
      return cons(sym("frame-budget"), "");
    } else if (((!(h3scanFt(sc) === -2n)) && ((total > raw) || ((cap >= 0n) && (h3scanData(sc) > cap))))) {
      return cons(sym("too-large"), "");
    } else if ((al_truthy(fin) || (h3scanFt(sc) === -2n))) {
      return cons(sym("ok"), ((tail(acc) === null) ? head(acc) : bytesConcat(reverse(acc))));
    } else if ((left <= 0n)) {
      return cons(sym("timeout"), "");
    } else {
      const r = q.quicStreamRecv(c, sid, ((left < 5000n) ? left : 5000n));
      if ((r === null)) {
        return cons(sym("transport"), "");
      } else {
        return readResponse(c, sid, cons(head(r), acc), al_wrap((total + al_len(head(r)))), scanChunk(sc, head(r), 0n), tail(r), cap, deadline);
      }
    }
  }

  /** Abort only this stream, then drain for up to 10 s to return connection credit and collect the stream state. */
  // local
  /** @caps (!io !actors) */
  function cancelStream(c: q.Quicconn, sid: bigint, code: bigint): boolean {
    q.quicStreamAbort(c, sid, code);
    spawn(
      (() => {
        return drainUntil(c, sid, al_wrap((sysTimeNs() + 10000000000n)));
      }),
      null
    );
    return true;
  }

  /** Look up setting identifier k in decoded SETTINGS pairs, returning defval when absent. */
  // local
  function settingVal(ps: readonly [bigint, bigint][], k: bigint, defval: bigint): bigint {
    if ((ps === null)) {
      return defval;
    } else if ((head(ps)[0] === k)) {
      return head(ps)[1];
    } else {
      return settingVal(tail(ps), k, defval);
    }
  }

  /**
   * Outcome of examining a frame at off in a control stream buffer: code 0 means more data is needed, 1
   * means one frame was consumed (next offset, GOAWAY id or -1, SETTINGS flag, peer QPACK cap & blocked),
   * and any code >= 256 is the H3 error to close the connection with.
   */
  export interface H3CtlStep {
    readonly code: bigint;
    readonly next: bigint;
    readonly goaway: bigint;
    readonly settings: boolean;
    readonly qcap: bigint;
    readonly qblk: bigint;
  }

  /** Largest control stream buffer kept while waiting for a frame to complete (64 KiB). */
  // local
  function ctlBufMax(): bigint {
    return 65536n;
  }

  /**
   * H3 error for a complete control frame at off that failed to decode: malformed SETTINGS is
   * H3_SETTINGS_ERROR, other malformed known frames H3_FRAME_ERROR and reserved HTTP/2 or
   * PUSH_PROMISE types H3_FRAME_UNEXPECTED, all preceded by the SETTINGS-first rule.
   */
  // local
  function badCtlCode(buf: string, off: bigint, got: boolean): bigint {
    const t1 = q.quicVlqDecode(buf, off);
    const ft = ((t1 === null) ? -1n : head(t1));
    if ((ft === 4n)) {
      if (al_truthy(got)) {
        return 261n;
      } else {
        return 265n;
      }
    } else if ((!al_truthy(got))) {
      return 266n;
    } else if (((ft === 3n) || (ft === 7n) || (ft === 13n))) {
      return 262n;
    } else {
      return 261n;
    }
  }

  /** Declared payload length of the frame at off in buf, or -1 while its header is incomplete. */
  // local
  function declaredLen(buf: string, off: bigint): bigint {
    return withVlqPair(t1(l1), buf, off, ((l1 === null) ? -1n : head(l1)));
  }

  /** Apply the control stream rules (RFC 9114 Sections 5.2, 6.2.1, 7.2, 9) to the frame at off in buf. */
  // local
  function controlNext(buf: string, off: bigint, got: boolean, client: boolean, last: bigint): H3CtlStep {
    const st = frameStatus(buf, off);
    if ((st < 0n)) {
      return makeH3ctlstep(262n, 0n, -1n, null, 0n, 0n);
    } else if ((declaredLen(buf, off) > ctlBufMax())) {
      return makeH3ctlstep(263n, 0n, -1n, null, 0n, 0n);
    } else if ((st === 0n)) {
      if ((al_wrap((al_len(buf) - off)) > al_wrap((ctlBufMax() + 16n)))) {
        return makeH3ctlstep(263n, 0n, -1n, null, 0n, 0n);
      } else {
        return makeH3ctlstep(0n, 0n, -1n, null, 0n, 0n);
      }
    } else {
      const r = frameAt(buf, off);
      if ((r === null)) {
        return makeH3ctlstep(badCtlCode(buf, off, got), 0n, -1n, null, 0n, 0n);
      } else {
        const nx = tail(r);
        const __xar_m = head(r);
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H3Settings")) {
          const ps = __xar_m.pairs;
          if (al_truthy(got)) {
            return makeH3ctlstep(261n, 0n, -1n, null, 0n, 0n);
          } else {
            return makeH3ctlstep(1n, nx, -1n, true, settingVal(ps, 1n, 0n), settingVal(ps, 7n, 0n));
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H3Goaway")) {
          const id = __xar_m.id;
          if ((!al_truthy(got))) {
            return makeH3ctlstep(266n, 0n, -1n, null, 0n, 0n);
          } else if (((al_truthy(client) && (!((id & 3n) === 0n))) || ((last >= 0n) && (id > last)))) {
            return makeH3ctlstep(264n, 0n, -1n, null, 0n, 0n);
          } else {
            return makeH3ctlstep(1n, nx, id, null, 0n, 0n);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H3Unknown")) {
          if (al_truthy(got)) {
            return makeH3ctlstep(1n, nx, -1n, null, 0n, 0n);
          } else {
            return makeH3ctlstep(266n, 0n, -1n, null, 0n, 0n);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H3MaxPushId")) {
          if ((!al_truthy(got))) {
            return makeH3ctlstep(266n, 0n, -1n, null, 0n, 0n);
          } else if (al_truthy(client)) {
            return makeH3ctlstep(261n, 0n, -1n, null, 0n, 0n);
          } else {
            return makeH3ctlstep(1n, nx, -1n, null, 0n, 0n);
          }
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H3CancelPush")) {
          if (al_truthy(got)) {
            return makeH3ctlstep(1n, nx, -1n, null, 0n, 0n);
          } else {
            return makeH3ctlstep(266n, 0n, -1n, null, 0n, 0n);
          }
        }
        return makeH3ctlstep((al_truthy(got) ? 261n : 266n), 0n, -1n, null, 0n, 0n);
      }
    }
  }

  /** Fold control-next over buf by offset (zero per-frame copies), returning the first H3 error code or 0. */
  // local
  function ctlCheck(buf: string, off: bigint, got: boolean, client: boolean, last: bigint): bigint {
    const s = controlNext(buf, off, got, client, last);
    if ((h3ctlstepCode(s) === 1n)) {
      return ctlCheck(buf, h3ctlstepNext(s), (al_truthy(got) ? got : h3ctlstepSettings(s)), client, ((h3ctlstepGoaway(s) >= 0n) ? h3ctlstepGoaway(s) : last));
    } else {
      return h3ctlstepCode(s);
    }
  }

  /**
   * Test hook: run the control stream rules a server applies to a client's control stream bytes
   * (after the stream type); returns the H3 error code the connection would close with, or 0.
   */
  export function h3ControlCheck(buf: string): bigint {
    return ctlCheck(buf, 0n, null, null, -1n);
  }

  /** Test hook: the control stream rules a client applies to a server's control stream bytes. */
  export function h3ControlCheckClient(buf: string): bigint {
    return ctlCheck(buf, 0n, null, true, -1n);
  }

  /**
   * H3 error for a new peer unidirectional stream of type ty given the critical types already seen:
   * push streams and duplicate control/QPACK streams are H3_STREAM_CREATION_ERROR (259), else 0.
   */
  export function h3UniCheck(claimed: readonly bigint[], ty: bigint): bigint {
    if ((ty === 1n)) {
      return 259n;
    } else if ((((ty === 0n) || (ty === 2n) || (ty === 3n)) && (!(member(ty, claimed) === null)))) {
      return 259n;
    } else {
      return 0n;
    }
  }

  /** True while the QUIC connection is still open (a closed or vanished connection ends reads quietly). */
  // local
  /** @caps (!io !actors) */
  function connOpen(c: q.Quicconn): boolean {
    const st = q.quicStats(c);
    return (al_bool((!(st === null))) && al_bool((q.quicstatsState(st) < 2n)));
  }

  /** A critical stream ended: close with H3_CLOSED_CRITICAL_STREAM unless the connection is already closing. */
  // local
  /** @caps (!io !actors) */
  function criticalClosed(c: q.Quicconn): string {
    if (al_truthy(connOpen(c))) {
      q.quicClose(c, 260n, "critical stream closed");
      return sym("error");
    } else {
      return sym("closed");
    }
  }

  /**
   * Bytes required before the leading control frame in buf can decode: exact header + payload length
   * once both QUIC varints arrive, -2 if declared length exceeds ctl-buf-max, or -1 on invalid varint.
   */
  // local
  function ctlFrameNeed(buf: string): bigint {
    const n = al_len(buf);
    if ((n === 0n)) {
      return 2n;
    } else {
      const t1 = q.quicVlqDecode(buf, 0n);
      if ((t1 === null)) {
        const ts = al_wrap((1n << ((al_at(buf, 0n) >> 6n) & 63n)));
        if ((ts > n)) {
          return al_wrap((ts + 1n));
        } else {
          return -1n;
        }
      } else {
        const p1 = tail(t1);
        if ((p1 >= n)) {
          return al_wrap((p1 + 1n));
        } else {
          const l1 = q.quicVlqDecode(buf, p1);
          if ((l1 === null)) {
            const ls = al_wrap((1n << ((al_at(buf, p1) >> 6n) & 63n)));
            if ((al_wrap((p1 + ls)) > n)) {
              return al_wrap((p1 + ls));
            } else {
              return -1n;
            }
          } else {
            const plen = head(l1);
            if ((plen > ctlBufMax())) {
              return -2n;
            } else {
              return al_wrap((tail(l1) + plen));
            }
          }
        }
      }
    }
  }

  /**
   * Accumulate trickled control-stream chunks in O(1) per arrival without copying until have >= need,
   * then join once and hand the complete frame buffer back to control-loop (prevents O(N^2) buffer copy DoS).
   */
  // local
  /** @caps (!io !actors) */
  function controlFill(c: q.Quicconn, sid: bigint, chunks: readonly string[], have: bigint, need: bigint, gotSettings: boolean, owner: Pid<H3Ctl>, client: boolean, last: bigint): string {
    if ((have >= need)) {
      const joined = ((chunks === null) ? "" : ((tail(chunks) === null) ? head(chunks) : bytesConcat(reverse(chunks))));
      const need2 = ctlFrameNeed(joined);
      if ((need2 === -2n)) {
        q.quicClose(c, 263n, "control stream error");
        return sym("error");
      } else if (((need2 < 0n) || (have >= need2))) {
        return controlLoop(c, sid, joined, 0n, gotSettings, owner, client, last);
      } else {
        return controlFill(c, sid, [joined], have, need2, gotSettings, owner, client, last);
      }
    } else {
      const r = q.quicStreamRecv(c, sid, 30000n);
      if (((r === null) || al_truthy(tail(r)))) {
        return criticalClosed(c);
      } else if ((al_len(head(r)) === 0n)) {
        return controlFill(c, sid, chunks, have, need, gotSettings, owner, client, last);
      } else {
        const ch = head(r);
        return controlFill(c, sid, cons(ch, chunks), al_wrap((have + al_len(ch))), need, gotSettings, owner, client, last);
      }
    }
  }

  /**
   * Read and act on a peer control stream: SETTINGS first, GOAWAY reported to owner; walks buf by offset
   * and accumulates trickled frames in a chunk list (O(N) copies). Violations close with the H3 error;
   * stream EOF closes with 260.
   */
  // local
  /** @caps (!io !actors) */
  function controlLoop(c: q.Quicconn, sid: bigint, buf: string, off: bigint, gotSettings: boolean, owner: Pid<H3Ctl>, client: boolean, last: bigint): string {
    const s = controlNext(buf, off, gotSettings, client, last);
    const code = h3ctlstepCode(s);
    if ((code >= 256n)) {
      q.quicClose(c, code, "control stream error");
      return sym("error");
    } else if ((code === 1n)) {
      if (al_truthy(h3ctlstepSettings(s))) {
        send(owner, H3PeerSettings(h3ctlstepQcap(s), h3ctlstepQblk(s)));
      }
      if ((h3ctlstepGoaway(s) >= 0n)) {
        send(owner, H3GoawaySeen(h3ctlstepGoaway(s)));
      }
      return controlLoop(c, sid, buf, h3ctlstepNext(s), (al_truthy(gotSettings) ? gotSettings : h3ctlstepSettings(s)), owner, client, ((h3ctlstepGoaway(s) >= 0n) ? h3ctlstepGoaway(s) : last));
    } else {
      const rem = ((off === 0n) ? buf : ((off >= al_len(buf)) ? "" : al_sub(buf, off, al_len(buf))));
      const rlen = al_len(rem);
      const nd0 = ctlFrameNeed(rem);
      if ((nd0 === -2n)) {
        q.quicClose(c, 263n, "control stream error");
        return sym("error");
      } else {
        const need = ((nd0 > rlen) ? nd0 : al_wrap((rlen + 1n)));
        return controlFill(c, sid, ((rlen === 0n) ? null : [rem]), rlen, need, gotSettings, owner, client, last);
      }
    }
  }

  /** Discard the rest of an unknown unidirectional stream. */
  // local
  /** @caps (!io !actors) */
  function drainLoop(c: q.Quicconn, sid: bigint): string {
    const r = q.quicStreamRecv(c, sid, 30000n);
    if (((r === null) || al_truthy(tail(r)))) {
      return sym("done");
    } else {
      return drainLoop(c, sid);
    }
  }

  /** Forward QPACK encoder (0x02) or decoder (0x03) stream bytes to owner; closing is H3_CLOSED_CRITICAL_STREAM. */
  // local
  /** @caps (!io !actors) */
  function qpackUniLoop(c: q.Quicconn, sid: bigint, owner: Pid<H3Ctl>, isEnc: boolean, init: string): string {
    if ((al_len(init) > 0n)) {
      send(owner, (al_truthy(isEnc) ? H3QpackEncBytes(init) : H3QpackDecBytes(init)));
    }
    const r = q.quicStreamRecv(c, sid, 30000n);
    if (((r === null) || al_truthy(tail(r)))) {
      return criticalClosed(c);
    } else {
      return qpackUniLoop(c, sid, owner, isEnc, head(r));
    }
  }

  /**
   * Ask the connection owner to register a critical stream type; returns the H3 error code (0 = ok,
   * -1 when the owner did not answer).
   */
  // local
  /** @caps (!io !actors) */
  function claimType(owner: Pid<H3Ctl>, ty: bigint): bigint {
    const tag = sysTimeNs();
    send(owner, H3Claim(self(), tag, ty));
    const __xar_msg = recvTimeout(5000n); // recv-match
    if (__xar_msg === null) {
      return -1n;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Ok")) {
        const tg = __xar_m.tag;
        const v = __xar_m.v;
        if ((tg === tag)) {
          return v;
        }
      }
      return null;
    }
  }

  /**
   * Peer unidirectional stream: dispatch on the stream type varint (at most 8 bytes; larger types
   * are unknown and drained); control and QPACK streams are registered with the owner first.
   */
  // local
  /** @caps (!io !actors) */
  function uniStream(c: q.Quicconn, sid: bigint, owner: Pid<H3Ctl>, buf: string, client: boolean): string {
    const ty = q.quicVlqDecode(buf, 0n);
    if (((ty === null) && (al_len(buf) >= 8n))) {
      return drainLoop(c, sid);
    } else if ((ty === null)) {
      const r = q.quicStreamRecv(c, sid, 30000n);
      if (((r === null) || (al_truthy(tail(r)) && (al_len(head(r)) === 0n)))) {
        return sym("closed");
      } else {
        return uniStream(c, sid, owner, (buf + head(r)), client);
      }
    } else if ((head(ty) > 3n)) {
      return drainLoop(c, sid);
    } else {
      const code = claimType(owner, head(ty));
      const rest = al_sub(buf, tail(ty), al_len(buf));
      if ((code < 0n)) {
        return sym("closed");
      } else if ((code > 0n)) {
        q.quicClose(c, code, "unidirectional stream not allowed");
        return sym("error");
      } else if ((head(ty) === 0n)) {
        return controlLoop(c, sid, rest, 0n, null, owner, client, -1n);
      } else if ((head(ty) === 2n)) {
        return qpackUniLoop(c, sid, owner, true, rest);
      } else {
        return qpackUniLoop(c, sid, owner, null, rest);
      }
    }
  }

  /** One stream blocked awaiting Required Insert Count <= decoder insert-count. */
  export interface H3QpackBlk {
    readonly reply: Pid<H3Ack>;
    readonly tag: bigint;
    readonly sid: bigint;
    readonly blk: string;
    readonly ric: bigint;
  }

  /**
   * Linear chunk-list accumulator for peer QPACK encoder stream bytes: buffers incomplete chunks in O(1)
   * per arrival and flattens only once enough bytes arrive to decode or validate the next instruction.
   */
  export interface H3QpackEncState {
    readonly tbl: qp.Qpacktable;
    readonly chunks: readonly string[];
    readonly bytes: bigint;
    readonly need: bigint;
    readonly err: bigint;
  }

  /** Per-connection QPACK state owned by server-conn or client-ctl. */
  export interface H3QpackCtx {
    readonly localCap: bigint;
    readonly localBlk: bigint;
    readonly encSid: bigint;
    readonly decSid: bigint;
    readonly decAcked: bigint;
    readonly encTbl: qp.Qpacktable;
    readonly decTbl: qp.Qpacktable;
    readonly encChunks: readonly string[];
    readonly encBytes: bigint;
    readonly encNeed: bigint;
    readonly decBuf: string;
    readonly blocked: readonly H3QpackBlk[];
  }

  /** Build initial QPACK connection context (enc-tbl stays cap=0 until peer SETTINGS advertises > 0). */
  // local
  function h3QpackNew(localCap: bigint, localBlk: bigint, encSid: bigint, decSid: bigint): H3QpackCtx {
    return makeH3qpackctx(
      localCap,
      localBlk,
      encSid,
      decSid,
      0n,
      qp.qpackTableNew(0n, 0n),
      qp.qpackTableNew(localCap, localBlk),
      null,
      0n,
      0n,
      "",
      null
    );
  }

  /** Open local QPACK encoder (0x02) and decoder (0x03) uni streams when local-cap > 0; returns (enc . dec). */
  // local
  /** @caps (!io !actors) */
  function openQpackStreams(c: q.Quicconn, localCap: bigint): [bigint, bigint] {
    if ((localCap <= 0n)) {
      return cons(-1n, -1n);
    } else {
      const es = q.quicOpenStream(c, null);
      const ds = q.quicOpenStream(c, null);
      if ((es >= 0n)) {
        q.quicStreamSend(c, es, bytesByte(2n), null);
      }
      if ((ds >= 0n)) {
        q.quicStreamSend(c, ds, bytesByte(3n), null);
      }
      return cons(es, ds);
    }
  }

  /**
   * Apply peer's advertised SETTINGS_QPACK_MAX_TABLE_CAPACITY and SETTINGS_QPACK_BLOCKED_STREAMS,
   * preserving peer-max-cap separately from active eff-cap for RFC 9204 Section 3.2.3 MaxEntries.
   */
  // local
  /** @caps (!io !actors) */
  function h3QpackOnSettings(c: q.Quicconn, qctx: H3QpackCtx, pcap: bigint, pblk: bigint): H3QpackCtx {
    const lcap = h3qpackctxLocalCap(qctx);
    const eff = (((lcap <= 0n) || (pcap <= 0n)) ? 0n : ((lcap < pcap) ? lcap : pcap));
    const es = h3qpackctxEncSid(qctx);
    if (((eff <= 0n) || (es < 0n))) {
      return qctx;
    } else {
      const t1 = qp.qpackTableNewEncoder(pcap, eff, pblk);
      if ((t1 === null)) {
        return qctx;
      } else {
        q.quicStreamSend(c, es, qp.qpackEncSetCap(eff), null);
        return h3qpackctxWithEncTbl(qctx, t1);
      }
    }
  }

  /** Retry blocked QPACK decode waiters after dec-tbl insert-count advances; returns (kept . dec-acked). */
  // local
  /** @caps (!io !actors) */
  function h3QpackUnblock(c: q.Quicconn, decSid: bigint, dt: qp.Qpacktable, ws: readonly H3QpackBlk[], keep: readonly H3QpackBlk[], dack: bigint): [readonly H3QpackBlk[], bigint] {
    if ((ws === null)) {
      return cons(reverse(keep), dack);
    } else {
      const w = head(ws);
      if ((h3qpackblkRic(w) > qp.qpacktableInsertCount(dt))) {
        return h3QpackUnblock(c, decSid, dt, tail(ws), cons(w, keep), dack);
      } else {
        const r = qp.qpackDecodeSectionDyn(dt, h3qpackblkBlk(w));
        if ((qp.qpackdecresStatus(r) === 0n)) {
          const ric = qp.qpackdecresRic(r);
          const ndack = (
            ((ric > 0n) && (decSid >= 0n))
              ? (() => {
                q.quicStreamSend(c, decSid, qp.qpackEncSectionAck(h3qpackblkSid(w)), null);
                if ((ric > dack)) {
                  return ric;
                } else {
                  return dack;
                }
              })()
              : dack
          );
          send(h3qpackblkReply(w), H3DecReply(h3qpackblkTag(w), qp.qpackdecresFields(r), 0n));
          return h3QpackUnblock(c, decSid, dt, tail(ws), keep, ndack);
        } else {
          q.quicClose(c, 512n, "QPACK decompression failed");
          send(h3qpackblkReply(w), H3DecReply(h3qpackblkTag(w), null, 512n));
          return h3QpackUnblock(c, decSid, dt, tail(ws), keep, dack);
        }
      }
    }
  }

  /** Maximum bytes buffered for one incomplete QPACK encoder stream instruction (active cap + header overhead). */
  // local
  function h3QpackEncCap(dt: qp.Qpacktable): bigint {
    return al_wrap((qp.qpacktableCap(dt) + 32n));
  }

  /** Store residual encoder stream bytes into an H3QpackEncState, computing the next byte target or error 513. */
  // local
  function h3QpackEncStore(dt: qp.Qpacktable, rest: string): H3QpackEncState {
    const rlen = al_len(rest);
    if ((rlen === 0n)) {
      return makeH3qpackencstate(dt, null, 0n, 0n, 0n);
    } else {
      const need = qp.qpackEncStreamNeed(dt, rest);
      if (((need < 0n) || (rlen > h3QpackEncCap(dt)))) {
        return makeH3qpackencstate(dt, null, 0n, 0n, 513n);
      } else {
        return makeH3qpackencstate(dt, [rest], rlen, need, 0n);
      }
    }
  }

  /** Advance the encoder stream chunk accumulator by one incoming chunk without quadratic copying. */
  // local
  function h3QpackEncStep(st: H3QpackEncState, chunk: string): H3QpackEncState {
    const clen = al_len(chunk);
    if ((h3qpackencstateErr(st) > 0n)) {
      return st;
    } else if ((clen === 0n)) {
      return st;
    } else {
      const dt0 = h3qpackencstateTbl(st);
      const prev = h3qpackencstateChunks(st);
      const chunks1 = cons(chunk, prev);
      const nbytes = al_wrap((h3qpackencstateBytes(st) + clen));
      const need = h3qpackencstateNeed(st);
      if (((need > 0n) && (nbytes < need))) {
        if ((nbytes > h3QpackEncCap(dt0))) {
          return makeH3qpackencstate(dt0, null, 0n, 0n, 513n);
        } else {
          return makeH3qpackencstate(dt0, chunks1, nbytes, need, 0n);
        }
      } else {
        const buf = ((prev === null) ? chunk : bytesConcat(reverse(chunks1)));
        const r = qp.qpackApplyEncoderStream(dt0, buf);
        if ((qp.qpackstreamresErr(r) > 0n)) {
          return makeH3qpackencstate(dt0, null, 0n, 0n, qp.qpackstreamresErr(r));
        } else {
          return h3QpackEncStore(qp.qpackstreamresTbl(r), qp.qpackstreamresRest(r));
        }
      }
    }
  }

  /** Fold chunks through h3-qpack-enc-step, returning (err . (insert-count . chunks-consumed)). */
  // local
  function h3QpackEncCheckLoop(st: H3QpackEncState, chunks: readonly string[], n: bigint): [bigint, [bigint, bigint]] {
    if ((h3qpackencstateErr(st) > 0n)) {
      return cons(h3qpackencstateErr(st), cons(qp.qpacktableInsertCount(h3qpackencstateTbl(st)), n));
    } else if ((chunks === null)) {
      return cons(0n, cons(qp.qpacktableInsertCount(h3qpackencstateTbl(st)), n));
    } else {
      return h3QpackEncCheckLoop(h3QpackEncStep(st, head(chunks)), tail(chunks), al_wrap((n + 1n)));
    }
  }

  /**
   * Test hook: feed peer QPACK encoder stream chunks through the linear accumulator with decoder max-cap;
   * returns (err . (insert-count . chunks-consumed)) stopping immediately on error 513.
   */
  export function h3QpackEncCheck(maxCap: bigint, chunks: readonly string[]): [bigint, [bigint, bigint]] {
    return h3QpackEncCheckLoop(makeH3qpackencstate(qp.qpackTableNew(maxCap, 16n), null, 0n, 0n, 0n), chunks, 0n);
  }

  /**
   * Apply incoming peer QPACK encoder stream bytes (0x02), buffering incomplete chunks linearly in a list,
   * waking unblocked streams, and emitting Insert Count Increment for inserts not covered by Section Ack.
   */
  // local
  /** @caps (!io !actors) */
  function h3QpackOnEnc(c: q.Quicconn, qctx: H3QpackCtx, chunk: string): H3QpackCtx {
    const dt0 = h3qpackctxDecTbl(qctx);
    const st0 = makeH3qpackencstate(
      dt0,
      h3qpackctxEncChunks(qctx),
      h3qpackctxEncBytes(qctx),
      h3qpackctxEncNeed(qctx),
      0n
    );
    const st1 = h3QpackEncStep(st0, chunk);
    if ((h3qpackencstateErr(st1) > 0n)) {
      q.quicClose(c, h3qpackencstateErr(st1), "QPACK encoder stream error");
      return h3qpackctxWithEncNeed(h3qpackctxWithEncBytes(h3qpackctxWithEncChunks(qctx, null), 0n), 0n);
    } else {
      const dt2 = h3qpackencstateTbl(st1);
      const ds = h3qpackctxDecSid(qctx);
      const dack0 = h3qpackctxDecAcked(qctx);
      const nic = qp.qpacktableInsertCount(dt2);
      const ub = (
        ((h3qpackctxBlocked(qctx) === null) || (nic === qp.qpacktableInsertCount(dt0)))
          ? cons(h3qpackctxBlocked(qctx), dack0)
          : h3QpackUnblock(c, ds, dt2, h3qpackctxBlocked(qctx), null, dack0)
      );
      const rem = ub[0];
      const dack1 = ub[1];
      const dack2 = (
        ((nic > dack1) && (ds >= 0n))
          ? (() => {
            q.quicStreamSend(c, ds, qp.qpackEncIcInc(al_wrap((nic - dack1))), null);
            return nic;
          })()
          : dack1
      );
      return h3qpackctxWithDecAcked(
        h3qpackctxWithBlocked(
          h3qpackctxWithEncNeed(
            h3qpackctxWithEncBytes(
              h3qpackctxWithEncChunks(h3qpackctxWithDecTbl(qctx, dt2), h3qpackencstateChunks(st1)),
              h3qpackencstateBytes(st1)
            ),
            h3qpackencstateNeed(st1)
          ),
          rem
        ),
        dack2
      );
    }
  }

  /** Apply incoming peer QPACK decoder stream bytes (0x03). */
  // local
  /** @caps (!io !actors) */
  function h3QpackOnDec(c: q.Quicconn, qctx: H3QpackCtx, chunk: string): H3QpackCtx {
    const buf = ((al_len(h3qpackctxDecBuf(qctx)) === 0n) ? chunk : (h3qpackctxDecBuf(qctx) + chunk));
    const r = qp.qpackApplyDecoderStream(h3qpackctxEncTbl(qctx), buf);
    if ((qp.qpackstreamresErr(r) > 0n)) {
      q.quicClose(c, qp.qpackstreamresErr(r), "QPACK decoder stream error");
      return qctx;
    } else {
      return h3qpackctxWithDecBuf(h3qpackctxWithEncTbl(qctx, qp.qpackstreamresTbl(r)), qp.qpackstreamresRest(r));
    }
  }

  /** Partition blocked waiters removing entries for sid; returns (kept . removed-any). */
  // local
  function dropBlockedSid(ws: readonly H3QpackBlk[], sid: bigint, keep: readonly H3QpackBlk[], hit: boolean): [readonly H3QpackBlk[], boolean] {
    if ((ws === null)) {
      return cons(reverse(keep), hit);
    } else if ((h3qpackblkSid(head(ws)) === sid)) {
      return dropBlockedSid(tail(ws), sid, keep, true);
    } else {
      return dropBlockedSid(tail(ws), sid, cons(head(ws), keep), hit);
    }
  }

  /**
   * Release any blocked QPACK decoder entry for stream sid and emit RFC 9204 Section 4.4.2
   * Stream Cancellation whenever QPACK dynamic table decoding is active.
   */
  // local
  /** @caps (!io !actors) */
  function h3QpackCancelSid(c: q.Quicconn, qctx: H3QpackCtx, sid: bigint): H3QpackCtx {
    const ds = h3qpackctxDecSid(qctx);
    const active = (
      al_bool((sid >= 0n)) &&
      (al_bool((ds >= 0n)) && al_bool((qp.qpacktableMaxCap(h3qpackctxDecTbl(qctx)) > 0n)))
    );
    const r = (
      (h3qpackctxBlocked(qctx) === null)
        ? cons(null, null)
        : dropBlockedSid(h3qpackctxBlocked(qctx), sid, null, null)
    );
    if (al_truthy(active)) {
      q.quicStreamSend(c, ds, qp.qpackEncStreamCancel(sid), null);
    }
    if (al_truthy(r[1])) {
      return h3qpackctxWithBlocked(qctx, r[0]);
    } else {
      return qctx;
    }
  }

  /** Encode outbound fields for stream sid via dynamic table, transmitting encoder stream instructions first. */
  // local
  /** @caps (!io !actors) */
  function h3QpackDoEnc(c: q.Quicconn, qctx: H3QpackCtx, reply: Pid<H3Ack>, tag: bigint, sid: bigint, fields: readonly [string, string][]): H3QpackCtx {
    const r = qp.qpackEncodeSectionStream(h3qpackctxEncTbl(qctx), sid, fields, true);
    const insts = qp.qpackencresEncInsts(r);
    if (((al_len(insts) > 0n) && (h3qpackctxEncSid(qctx) >= 0n))) {
      q.quicStreamSend(c, h3qpackctxEncSid(qctx), insts, null);
    }
    send(reply, H3EncReply(tag, qp.qpackencresBlock(r)));
    return h3qpackctxWithEncTbl(qctx, qp.qpackencresTbl(r));
  }

  /** Decode an inbound HEADERS block via dynamic table, enforcing 64 KiB blocked cap & SETTINGS_QPACK_BLOCKED_STREAMS. */
  // local
  /** @caps (!io !actors) */
  function h3QpackDoDec(c: q.Quicconn, qctx: H3QpackCtx, reply: Pid<H3Ack>, tag: bigint, sid: bigint, blk: string): H3QpackCtx {
    if ((al_len(blk) > 65536n)) {
      q.quicClose(c, 512n, "QPACK field section exceeds 64 KiB cap");
      send(reply, H3DecReply(tag, null, 512n));
      return qctx;
    } else {
      const r = qp.qpackDecodeSectionDyn(h3qpackctxDecTbl(qctx), blk);
      if ((qp.qpackdecresStatus(r) === 0n)) {
        const ric = qp.qpackdecresRic(r);
        const ds = h3qpackctxDecSid(qctx);
        const dack = h3qpackctxDecAcked(qctx);
        const ndack = (
          ((ric > 0n) && (ds >= 0n))
            ? (() => {
              q.quicStreamSend(c, ds, qp.qpackEncSectionAck(sid), null);
              if ((ric > dack)) {
                return ric;
              } else {
                return dack;
              }
            })()
            : dack
        );
        send(reply, H3DecReply(tag, qp.qpackdecresFields(r), 0n));
        if ((ndack === dack)) {
          return qctx;
        } else {
          return h3qpackctxWithDecAcked(qctx, ndack);
        }
      } else if ((qp.qpackdecresStatus(r) === 1n)) {
        if ((al_len(h3qpackctxBlocked(qctx)) >= h3qpackctxLocalBlk(qctx))) {
          q.quicClose(c, 512n, "QPACK blocked streams exceeded");
          send(reply, H3DecReply(tag, null, 512n));
          return qctx;
        } else {
          return h3qpackctxWithBlocked(
            qctx,
            append(h3qpackctxBlocked(qctx), [makeH3qpackblk(reply, tag, sid, blk, qp.qpackdecresRic(r))])
          );
        }
      } else {
        q.quicClose(c, 512n, "QPACK decompression failed");
        send(reply, H3DecReply(tag, null, 512n));
        return qctx;
      }
    }
  }

  /** RPC helper: encode fields for stream sid via owner's QPACK encoder stream; returns nil on 5 s timeout. */
  // local
  /** @caps (!io !actors) */
  function qpackRpcEncOpt(owner: Pid<H3Ctl>, sid: bigint, fields: readonly [string, string][]): string | null {
    const tag = sysTimeNs();
    send(owner, H3QpackEncReq(self(), tag, sid, fields));
    const __xar_msg = recvTimeout(5000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3EncReply")) {
        const tg = __xar_m.tag;
        const blk = __xar_m.blk;
        if ((tg === tag)) {
          return blk;
        }
      }
      return null;
    }
  }

  /** RPC helper: encode fields for stream sid via owner's QPACK encoder stream, falling back to static encoding on timeout. */
  // local
  /** @caps (!io !actors) */
  function qpackRpcEnc(owner: Pid<H3Ctl>, sid: bigint, fields: readonly [string, string][]): string {
    const blk = qpackRpcEncOpt(owner, sid, fields);
    if ((blk === null)) {
      return qpackEncodeFieldSection(fields);
    } else {
      return blk;
    }
  }

  /**
   * RPC helper: decode HEADERS block via owner's QPACK decoder table, canceling blocked slot on timeout. Returns
   * (fields . timed-out); waits at most 5 s and uses ceiling ms up to dl (absolute sys-time-ns, 0 for none) so a
   * sub-millisecond remaining window never truncates to 0 and deadline aborts are always classified as 'timeout.
   */
  // local
  /** @caps (!io !actors) */
  function qpackRpcDec(owner: Pid<H3Ctl>, sid: bigint, blk: string, dl: bigint): [readonly [string, string][] | null, boolean] {
    const tag = sysTimeNs();
    const remNs = ((dl <= 0n) ? 5000000000n : al_wrap((dl - tag)));
    const wait = ((remNs <= 0n) ? 0n : ((remNs >= 5000000000n) ? 5000n : al_wrap(al_div(al_wrap((remNs + 999999n)), 1000000n))));
    if ((wait <= 0n)) {
      return cons(null, true);
    } else {
      send(owner, H3QpackDecReq(self(), tag, sid, blk));
      const __xar_msg = recvTimeout(wait); // recv-match
      if (__xar_msg === null) {
        send(owner, H3QpackCancel(sid));
        return cons(null, true);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3DecReply")) {
          const tg = __xar_m.tag;
          const fs = __xar_m.fields;
          if ((tg === tag)) {
            return cons(fs, null);
          }
        }
        return null;
      }
    }
  }

  /** Largest request (frames as received) one stream may buffer before it is refused (16 MiB). */
  // local
  function maxRequestBytes(): bigint {
    return 16777216n;
  }

  /**
   * Default request-body bytes one server connection may buffer across all of its unfinished request
   * streams (16 MiB, the acr_h2 per-connection cap; acr-h3-start-opts sets another); without it a single peer
   * could pin up to 100 streams x 16 MiB, since QUIC keeps granting credit while each stream's reader consumes.
   */
  // local
  function connBodyBudget(): bigint {
    return 16777216n;
  }

  /**
   * Bytes each request stream buffers before charging the connection budget, and the reservation step
   * after that, so requests up to 64 KiB never message the connection actor.
   */
  // local
  function bodyQuantum(): bigint {
    return 65536n;
  }

  /**
   * Ask the connection actor to reserve n more buffered request bytes for this stream; nil when the
   * connection budget is exhausted or the actor does not answer.
   */
  // local
  /** @caps (!io !actors) */
  function reserve(owner: Pid<H3Ctl>, n: bigint): boolean {
    const tag = sysTimeNs();
    send(owner, H3Charge(self(), tag, n));
    const __xar_msg = recvTimeout(5000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Ok")) {
        const tg = __xar_m.tag;
        const v = __xar_m.v;
        if ((tg === tag)) {
          return al_bool((v === 1n));
        }
      }
      return null;
    }
  }

  /**
   * Outcome of reading one request stream: the frames (nil on error, timeout, size limit or refusal),
   * the bytes reserved from the connection budget (to release) and whether the budget refused it.
   */
  export interface H3Body {
    readonly wire: string | null;
    readonly held: bigint;
    readonly refused: boolean;
  }

  /**
   * Server read-to-fin: past the free first quantum, buffered bytes are reserved from the connection
   * budget one quantum at a time, and a refusal stops buffering at once.
   */
  // local
  /** @caps (!io !actors) */
  function readRequest(c: q.Quicconn, sid: bigint, owner: Pid<H3Ctl>, acc: readonly string[], total: bigint, held: bigint, deadline: bigint): H3Body {
    const left = al_wrap(al_div(al_wrap((deadline - sysTimeNs())), 1000000n));
    if ((left <= 0n)) {
      return makeH3body(null, held, null);
    } else {
      const r = q.quicStreamRecv(c, sid, ((left < 5000n) ? left : 5000n));
      if ((r === null)) {
        return makeH3body(null, held, null);
      } else {
        const n = al_wrap((total + al_len(head(r))));
        const need = al_wrap((n - al_wrap((bodyQuantum() + held))));
        const grant = (
          (need <= 0n)
            ? 0n
            : al_wrap((bodyQuantum() * al_wrap(al_div(al_wrap((need + al_wrap((bodyQuantum() - 1n)))), bodyQuantum()))))
        );
        if ((n > maxRequestBytes())) {
          return makeH3body(null, held, null);
        } else if (((grant > 0n) && (!(al_truthy(reserve(owner, grant)))))) {
          return makeH3body(null, held, true);
        } else if (al_truthy(tail(r))) {
          return makeH3body(
            ((acc === null) ? head(r) : bytesConcat(reverse(cons(head(r), acc)))),
            al_wrap((held + grant)),
            null
          );
        } else {
          return readRequest(c, sid, owner, cons(head(r), acc), n, al_wrap((held + grant)), deadline);
        }
      }
    }
  }

  /**
   * Discard the rest of a refused request stream until FIN, reset or the deadline: without
   * STOP_SENDING the peer keeps sending, and only reading returns that flow-control credit.
   */
  // local
  /** @caps (!io !actors) */
  function drainUntil(c: q.Quicconn, sid: bigint, deadline: bigint): string {
    const left = al_wrap(al_div(al_wrap((deadline - sysTimeNs())), 1000000n));
    if ((left <= 0n)) {
      return sym("drained");
    } else {
      const r = q.quicStreamRecv(c, sid, ((left < 5000n) ? left : 5000n));
      if (((r === null) || al_truthy(tail(r)))) {
        return sym("drained");
      } else {
        return drainUntil(c, sid, deadline);
      }
    }
  }

  /**
   * Parse a stream with optional dynamic QPACK, using the same bounded frame walk in both modes. Dynamic decodes
   * (each interim response, the final response and its trailers) share the deadline dl (absolute sys-time-ns, 0 for none).
   */
  // local
  /** @caps (!io !actors) */
  function parseMessageOpt(wire: string, sid: bigint, owner: Pid<H3Ctl>, response: boolean, qpackOn: boolean, dl: bigint): H3Parsed {
    if (al_truthy(qpackOn)) {
      return messageLoop(wire, 0n, ignorableFrameLimit(), 0n, response, ((blk: string) => {
        return qpackRpcDec(owner, sid, blk, dl);
      }), null, 0n, strbufNew(0n), null);
    } else {
      return messageLoop(wire, 0n, ignorableFrameLimit(), 0n, response, decodeStatic, null, 0n, strbufNew(0n), null);
    }
  }

  /**
   * Stand-in QPACK owner for h3-qpack-parse-probe: answers each decode request with the static decoding after
   * delay-ms, and answers H3QpackStats with the number of decode requests it answered, then exits.
   */
  // local
  /** @caps (!actors) */
  function probeOwnerLoop(delayMs: bigint, n: bigint): boolean {
    const __xar_msg = recvTimeout(30000n); // recv-match
    if (__xar_msg === null) {
      return true;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackDecReq")) {
        const r = __xar_m.reply;
        const tag = __xar_m.tag;
        const blk = __xar_m.blk;
        {
          const __xar_msg_2 = recvTimeout(delayMs); // recv-match
          if (__xar_msg_2 === null) {
            null;
          } else {
          }
        }
        send(r, H3DecReply(tag, qpackDecodeFieldSection(blk), 0n));
        return probeOwnerLoop(delayMs, al_wrap((n + 1n)));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackStats")) {
        const r = __xar_m.reply;
        const tag = __xar_m.tag;
        send(r, H3Pair(tag, n, 0n));
        return true;
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackCancel")) {
        return probeOwnerLoop(delayMs, n);
      }
      return null;
    }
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

  /** Clamp a non-negative timeout in ms to [0, 86400000] so ms->ns conversion never overflows 61-bit fixnums. */
  // local
  function h3ClampMs(ms: bigint): bigint {
    if ((ms <= 0n)) {
      return 0n;
    } else if ((ms > 86400000n)) {
      return 86400000n;
    } else {
      return ms;
    }
  }

  /** Clamp a positive microsecond deadline to [1, 86400000000] so us->ns conversion never overflows 61-bit fixnums. */
  // local
  function h3ClampUs(us: bigint): bigint {
    if ((us > 86400000000n)) {
      return 86400000000n;
    } else {
      return us;
    }
  }

  /**
   * Test hook: parse a response stream through the dynamic-QPACK decode path against a stand-in owner that answers
   * every field section after delay-ms, under a deadline dl-us microseconds from now (0 for none); returns
   * (Result H3Response sym . decodes answered), matching finish-response's 'timeout vs 'invalid-response classification.
   */
  /** @caps (!io !actors) */
  export function h3QpackParseProbe(wire: string, delayMs: bigint, dlUs: bigint): [res.Result<H3Response, string>, bigint] {
    const owner: Pid<H3Ctl> = spawn(
      (() => {
        return probeOwnerLoop(delayMs, 0n);
      }),
      null
    );
    const dl = ((dlUs <= 0n) ? 0n : al_wrap((sysTimeNs() + al_wrap((h3ClampUs(dlUs) * 1000n)))));
    const parsed = parseMessageOpt(wire, 0n, owner, true, true, dl);
    const code = h3parsedCode(parsed);
    const pr = parsedResponse(parsed, null);
    const res_2 = ((code > 0n) ? res.err(sym("invalid-response")) : ((!(pr === null)) ? res.ok(pr) : ((code < 0n) ? res.err(sym("timeout")) : res.err(sym("invalid-response")))));
    const tag = sysTimeNs();
    send(owner, H3QpackStats(self(), tag));
    return cons(
      res_2,
      (() => {
        const __xar_msg = recvTimeout(30000n); // recv-match
        if (__xar_msg === null) {
          return -1n;
        } else {
          const __xar_m = __xar_msg[1];
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Pair")) {
            const tg = __xar_m.tag;
            const n = __xar_m.a;
            if ((tg === tag)) {
              return n;
            }
          }
          return null;
        }
      })()
    );
  }

  /**
   * Serve one HTTP/3 request stream: consume pre-delivered bytes (or read within the connection budget),
   * release any reservation, run the handler and write the response with FIN asynchronously.
   * Skips the deadline clock read on the fast path where the complete request arrived in init.
   */
  // local
  /** @caps (!io !actors !e) */
  function requestActor(c: q.Quicconn, sid: bigint, owner: Pid<H3Ctl>, handler: ((a0: H3Request) => H3Response), qpackOn: boolean, init: string, initFin: boolean): boolean {
    const ilen = al_len(init);
    const fast = (al_truthy(initFin) ? al_bool((ilen <= bodyQuantum())) : null);
    const deadline = (al_truthy(fast) ? 0n : al_wrap((sysTimeNs() + 30000000000n)));
    const rd = (al_truthy(fast) ? makeH3body(init, 0n, null) : ((ilen > 0n) ? (() => {
      const need = al_wrap((ilen - bodyQuantum()));
      const grant = (
        (need <= 0n)
          ? 0n
          : al_wrap((bodyQuantum() * al_wrap(al_div(al_wrap((need + al_wrap((bodyQuantum() - 1n)))), bodyQuantum()))))
      );
      if ((ilen > maxRequestBytes())) {
        return makeH3body(null, 0n, null);
      } else if (((grant > 0n) && (!(al_truthy(reserve(owner, grant)))))) {
        return makeH3body(null, 0n, true);
      } else if (al_truthy(initFin)) {
        return makeH3body(init, grant, null);
      } else {
        return readRequest(c, sid, owner, [init], ilen, grant, deadline);
      }
    })() : readRequest(c, sid, owner, null, 0n, 0n, deadline)));
    const wire = h3bodyWire(rd);
    const parsed = (
      (wire === null)
        ? makeH3parsed(0n, null, -1n, "")
        : parseMessageOpt(wire, sid, owner, null, qpackOn, deadline)
    );
    const code = h3parsedCode(parsed);
    const req = parsedRequest(parsed);
    const _rel = (
      (h3bodyHeld(rd) > 0n)
        ? send(owner, H3Charge(self(), 0n, al_wrap((0n - h3bodyHeld(rd)))))
        : null
    );
    if ((code > 0n)) {
      q.quicClose(c, code, "frame not allowed on request stream");
      return null;
    } else if ((req === null)) {
      if (al_truthy(qpackOn)) {
        send(owner, H3QpackCancel(sid));
      }
      q.quicStreamReset(c, sid, (al_truthy(h3bodyRefused(rd)) ? 263n : 270n));
      if ((wire === null)) {
        drainUntil(c, sid, ((deadline === 0n) ? al_wrap((sysTimeNs() + 30000000000n)) : deadline));
      }
      return null;
    } else {
      const resp = handler(req);
      const head_2 = al_equal(h3requestMethod(req), "HEAD");
      const encBlk = (al_truthy(qpackOn) ? qpackRpcEncOpt(owner, sid, responseFields(resp, head_2)) : null);
      const encOk = (al_bool((!al_truthy(qpackOn))) || al_bool((!(encBlk === null))));
      const out = (
        al_truthy(qpackOn)
          ? responseWireBlk(resp, head_2, ((encBlk === null) ? qpackEncodeFieldSection(responseFields(resp, head_2)) : encBlk))
          : responseWire(resp, head_2)
      );
      q.quicStreamSendAsync(c, sid, out, true);
      return (
        al_truthy(fast)
          ? (
            al_truthy(encOk)
              ? (al_bool((h3responseStatus(resp) < 500n)) && al_bool((al_len(out) <= 16384n)))
              : null
          )
          : null
      );
    }
  }

  /**
   * Wait for the connection actor's pool verdict after H3WkDone, draining any stray messages left
   * behind by the handler or late RPC replies so the next request sees a clean mailbox.
   */
  // local
  /** @caps (!io !actors) */
  function workerVerdict(owner: Pid<H3Ctl>, deadlineNs: bigint, remMs: bigint): boolean {
    if ((remMs <= 0n)) {
      return null;
    } else {
      const __xar_msg = recvTimeout(remMs); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H3WkPooled")) {
          return true;
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "H3WkStop")) {
          return null;
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (al_equal(p, owner)) {
            return null;
          }
        }
        return workerVerdict(owner, deadlineNs, al_wrap(al_div(al_wrap((deadlineNs - sysTimeNs())), 1000000n)));
      }
    }
  }

  /**
   * Pooled per-connection HTTP/3 request worker: serves small requests repeatedly without per-stream spawn/monitor.
   * Waits for the owner's pool verdict after each reusable request to drain stray mailbox messages before reuse.
   */
  // local
  /** @caps (!io !actors !e) */
  function requestWorkerLoop(c: q.Quicconn, owner: Pid<H3Ctl>, handler: ((a0: H3Request) => H3Response)): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "H3WkRun")) {
      const sid = __xar_msg.sid;
      const qon = __xar_msg.qon;
      const init = __xar_msg.init;
      const fin = __xar_msg.initFin;
      const reuse = requestActor(c, sid, owner, handler, qon, init, fin);
      const me: Pid<H3WkCmd> = self();
      send(owner, H3WkDone(me, sid, reuse));
      if ((al_truthy(reuse) &&
        al_truthy(workerVerdict(owner, al_wrap((sysTimeNs() + 10000000000n)), 10000n)))) {
        return requestWorkerLoop(c, owner, handler);
      } else {
        return sym("retired");
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "H3WkStop")) {
      return sym("stopped");
    }
    if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
      const p = head(tail(__xar_msg));
      if (al_equal(p, owner)) {
        return sym("orphaned");
      }
    }
    return requestWorkerLoop(c, owner, handler);
  }

  /** Send H3WkStop to every idle worker in ws. */
  // local
  /** @caps !actors */
  function stopIdleWorkers(ws: readonly Pid<H3WkCmd>[]): boolean {
    if ((ws === null)) {
      return true;
    } else {
      send(head(ws), H3WkStop());
      return stopIdleWorkers(tail(ws));
    }
  }

  /** Remove worker p from an idle worker list. */
  // local
  function dropIdleWorker(ws: readonly Pid<H3WkCmd>[], p: Pid<H3WkCmd>, acc: readonly Pid<H3WkCmd>[]): readonly Pid<H3WkCmd>[] {
    if ((ws === null)) {
      return reverse(acc);
    } else if (al_equal(head(ws), p)) {
      return dropIdleWorker(tail(ws), p, acc);
    } else {
      return dropIdleWorker(tail(ws), p, cons(head(ws), acc));
    }
  }

  /**
   * Per-connection request-body accounting: the byte cap, the bytes currently reserved and each request
   * actor's share (released when its body is complete or the actor exits).
   */
  export interface H3Budget {
    readonly cap: bigint;
    readonly held: bigint;
    readonly charged: ReadonlyMap<Pid<H3Ack>, bigint>;
  }

  /**
   * Apply one H3Charge of n bytes from requester r (n <= 0 releases at most what r holds): returns
   * (reply . budget), reply 1 when granted and 0 when the cap would be exceeded.
   */
  // local
  function budgetStep(b: H3Budget, r: Pid<H3Ack>, n: bigint): [bigint, H3Budget] {
    const charged = h3budgetCharged(b);
    const held = h3budgetHeld(b);
    const cap = h3budgetCap(b);
    const have = al_map_get_or(charged, r, 0n);
    const d = ((n > 0n) ? (((held <= cap) && (n <= al_wrap((cap - held)))) ? n : 0n) : ((n < al_wrap((0n - have))) ? al_wrap((0n - have)) : n));
    const left = al_wrap((have + d));
    return cons(
      (((n <= 0n) || (d > 0n)) ? 1n : 0n),
      makeH3budget(
        cap,
        al_wrap((held + d)),
        ((left > 0n) ? mapPut(charged, r, left) : (charged.has(r) ? mapDel(charged, r) : charged))
      )
    );
  }

  /** Release whatever an exited request actor p still held. */
  // local
  function budgetDrop(b: H3Budget, p: Pid<H3Ack>): H3Budget {
    const charged = h3budgetCharged(b);
    if (charged.has(p)) {
      return makeH3budget(
        h3budgetCap(b),
        al_wrap((h3budgetHeld(b) - (charged.get(p) ?? null))),
        mapDel(charged, p)
      );
    } else {
      return b;
    }
  }

  /** Remove one entry from a request tracking map if present. */
  // local
  function untrack(active: ReadonlyMap<Pid<H3WkCmd>, bigint>, p: Pid<H3WkCmd>): ReadonlyMap<Pid<H3WkCmd>, bigint> {
    if (active.has(p)) {
      return mapDel(active, p);
    } else {
      return active;
    }
  }

  /**
   * Wait for in-flight requests to finish (bounded), then close with H3_NO_ERROR. Budget requests keep
   * being answered so uploads already in flight can complete during the drain.
   */
  // local
  /** @caps (!io !actors) */
  function connDrain(c: q.Quicconn, active: ReadonlyMap<Pid<H3WkCmd>, bigint>, deadline: bigint, bud: H3Budget): boolean {
    if (((al_len(mapKeys(active)) === 0n) || (sysTimeNs() >= deadline))) {
      return q.quicClose(c, 256n, "server shutdown");
    } else {
      const __xar_msg = recvTimeout(50n); // recv-match
      if (__xar_msg === null) {
        return connDrain(c, active, deadline, bud);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3WkDone")) {
          const w = __xar_m.w;
          const reuse = __xar_m.reuse;
          if (al_truthy(reuse)) {
            send(w, H3WkStop());
          }
          return connDrain(c, untrack(active, w), deadline, bud);
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          return connDrain(c, untrack(active, p), deadline, budgetDrop(bud, p));
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Charge")) {
          const reply = __xar_m.reply;
          const rtag = __xar_m.tag;
          const n = __xar_m.n;
          const r = budgetStep(bud, reply, n);
          if ((n > 0n)) {
            send(reply, H3Ok(rtag, r[0]));
          }
          return connDrain(c, active, deadline, r[1]);
        }
        return null;
      }
    }
  }

  /**
   * Per-connection server actor: control stream, pooled request worker dispatch, critical unidirectional stream
   * registration, QPACK dynamic table encoder/decoder streams, request-body budget, and graceful GOAWAY.
   */
  // local
  /** @caps (!io !actors !e) */
  function serverConn(c: q.Quicconn, handler: ((a0: H3Request) => H3Response), ctlSid: bigint, tag: bigint, active: ReadonlyMap<Pid<H3WkCmd>, bigint>, idle: readonly Pid<H3WkCmd>[], maxBidi: bigint, claimed: readonly bigint[], bud: H3Budget, qctx: H3QpackCtx): string {
    const __xar_msg = recvTimeout(60000n); // recv-match
    if (__xar_msg === null) {
      return serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, qctx);
    } else {
      const __xar_m = __xar_msg[1];
      if (false) {
        if ((tg === tag)) {
          if ((sid >= 0n)) {
            const me = self();
            const ntag = al_wrap((tag + 1n));
            const _acc = q.quicAcceptStreamDataAsync(c, ntag, 1000n);
            if (((sid & 2n) === 2n)) {
              const up = spawn(
                (() => {
                  return uniStream(c, sid, me, "", null);
                }),
                null
              );
              monitor(up);
              return serverConn(c, handler, ctlSid, ntag, active, idle, maxBidi, claimed, bud, qctx);
            } else {
              const qon = al_bool((h3qpackctxLocalCap(qctx) > 0n));
              const haveIdle = al_bool((!(idle === null)));
              const w: Pid<H3WkCmd> = (
                al_truthy(haveIdle)
                  ? head(idle)
                  : (() => {
                    const nw: Pid<H3WkCmd> = spawn(
                      (() => {
                        monitor(me);
                        return requestWorkerLoop(c, me, handler);
                      }),
                      null
                    );
                    monitor(nw);
                    return nw;
                  })()
              );
              const idle1 = (al_truthy(haveIdle) ? tail(idle) : idle);
              send(w, H3WkRun(sid, qon, init, fin));
              return serverConn(c, handler, ctlSid, ntag, mapPut(active, w, sid), idle1, ((sid > maxBidi) ? sid : maxBidi), claimed, bud, qctx);
            }
          } else {
            if ((!al_truthy(connOpen(c)))) {
              stopIdleWorkers(idle);
              return sym("closed");
            } else {
              const ntag = al_wrap((tag + 1n));
              q.quicAcceptStreamDataAsync(c, ntag, 1000n);
              return serverConn(c, handler, ctlSid, ntag, active, idle, maxBidi, claimed, bud, qctx);
            }
          }
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3WkDone")) {
        const w = __xar_m.w;
        const sid = __xar_m.sid;
        const reuse = __xar_m.reuse;
        const qctx2 = (
          (h3qpackctxBlocked(qctx) === null)
            ? qctx
            : (() => {
              const r = dropBlockedSid(h3qpackctxBlocked(qctx), sid, null, null);
              if (al_truthy(r[1])) {
                return h3QpackCancelSid(c, qctx, sid);
              } else {
                return qctx;
              }
            })()
        );
        const poolOk = (al_truthy(reuse) ? al_bool((al_len(idle) < 32n)) : null);
        const idle1 = (al_truthy(poolOk) ? cons(w, idle) : idle);
        if (al_truthy(reuse)) {
          send(w, (al_truthy(poolOk) ? H3WkPooled() : H3WkStop()));
        }
        return serverConn(c, handler, ctlSid, tag, untrack(active, w), idle1, maxBidi, claimed, bud, qctx2);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Claim")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        const ty = __xar_m.ty;
        const code = h3UniCheck(claimed, ty);
        send(reply, H3Ok(rtag, code));
        return serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, ((code === 0n) ? cons(ty, claimed) : claimed), bud, qctx);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3PeerSettings")) {
        const pcap = __xar_m.qcap;
        const pblk = __xar_m.qblocked;
        return serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, h3QpackOnSettings(c, qctx, pcap, pblk));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackEncBytes")) {
        const chunk = __xar_m.data;
        return serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, h3QpackOnEnc(c, qctx, chunk));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackDecBytes")) {
        const chunk = __xar_m.data;
        return serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, h3QpackOnDec(c, qctx, chunk));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackEncReq")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        const sid = __xar_m.sid;
        const fields = __xar_m.fields;
        return serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, h3QpackDoEnc(c, qctx, reply, rtag, sid, fields));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackDecReq")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        const sid = __xar_m.sid;
        const blk = __xar_m.blk;
        return serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, h3QpackDoDec(c, qctx, reply, rtag, sid, blk));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackCancel")) {
        const sid = __xar_m.sid;
        return serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, h3QpackCancelSid(c, qctx, sid));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Charge")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        const n = __xar_m.n;
        const r = budgetStep(bud, reply, n);
        if ((n > 0n)) {
          send(reply, H3Ok(rtag, r[0]));
        }
        return serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, r[1], qctx);
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        const reason = head(tail(tail(__xar_m)));
        const qctx2 = (
          active.has(p)
            ? (() => {
              const asid = (active.get(p) ?? null);
              if ((!(al_eq(reason, sym("normal"))))) {
                q.quicStreamReset(c, asid, 258n);
                return h3QpackCancelSid(c, qctx, asid);
              } else if ((h3qpackctxBlocked(qctx) === null)) {
                return qctx;
              } else {
                const r = dropBlockedSid(h3qpackctxBlocked(qctx), asid, null, null);
                if (al_truthy(r[1])) {
                  return h3QpackCancelSid(c, qctx, asid);
                } else {
                  return qctx;
                }
              }
            })()
            : qctx
        );
        return serverConn(c, handler, ctlSid, tag, untrack(active, p), dropIdleWorker(idle, p, null), maxBidi, claimed, budgetDrop(bud, p), qctx2);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Stop")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        const goaway = ((maxBidi < 0n) ? 0n : ((maxBidi > al_wrap((qw.vlqCeiling() - 4n))) ? qw.vlqCeiling() : al_wrap((maxBidi + 4n))));
        stopIdleWorkers(idle);
        q.quicStreamSend(c, ctlSid, h3EncodeFrame(H3Goaway(goaway)), null);
        connDrain(c, active, al_wrap((sysTimeNs() + 5000000000n)), bud);
        send(reply, H3Ok(rtag, goaway));
        return sym("stopped");
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3StopDeadline")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        const dlNs = __xar_m.dlNs;
        const goaway = ((maxBidi < 0n) ? 0n : ((maxBidi > al_wrap((qw.vlqCeiling() - 4n))) ? qw.vlqCeiling() : al_wrap((maxBidi + 4n))));
        const rem = al_wrap((dlNs - net.acrMonotonicNs()));
        const span = ((rem <= 0n) ? 0n : ((rem < 5000000000n) ? rem : 5000000000n));
        stopIdleWorkers(idle);
        q.quicStreamSend(c, ctlSid, h3EncodeFrame(H3Goaway(goaway)), null);
        connDrain(c, active, al_wrap((sysTimeNs() + span)), bud);
        send(reply, H3Ok(rtag, goaway));
        return sym("stopped");
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3GoawaySeen")) {
        return serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, qctx);
      }
      return null;
    }
  }

  /** Per-connection actor entry: open the control stream (and QPACK uni streams if enabled), then serve. */
  // local
  /** @caps (!io !actors !e) */
  function serverConnStart(c: q.Quicconn, handler: ((a0: H3Request) => H3Response), cap: bigint, qcap: bigint, qblk: bigint): string {
    const ctl = q.quicOpenStream(c, null);
    const tag = 1n;
    if ((ctl < 0n)) {
      q.quicClose(c, 259n, "cannot open control stream");
      return sym("error");
    } else {
      const qs = openQpackStreams(c, qcap);
      q.quicStreamSend(c, ctl, controlPreface(qcap, qblk), null);
      q.quicAcceptStreamDataAsync(c, tag, 1000n);
      return serverConn(c, handler, ctl, tag, new Map(), null, -1n, null, makeH3budget(cap, 0n, new Map()), h3QpackNew(qcap, qblk, qs[0], qs[1]));
    }
  }

  /** Ask every connection actor to shut down gracefully, all at once. */
  // local
  /** @caps !actors */
  function sendStops(ps: readonly Pid<H3Ctl>[], tag: bigint): boolean {
    if ((ps === null)) {
      return true;
    } else {
      send(head(ps), H3Stop(self(), tag));
      return sendStops(tail(ps), tag);
    }
  }

  /** Ask every connection actor to shut down within dl-ns, all at once. */
  // local
  /** @caps !actors */
  function sendStopsDl(ps: readonly Pid<H3Ctl>[], tag: bigint, dlNs: bigint): boolean {
    if ((ps === null)) {
      return true;
    } else {
      send(head(ps), H3StopDeadline(self(), tag, dlNs));
      return sendStopsDl(tail(ps), tag, dlNs);
    }
  }

  /**
   * Run live acr_quic's 60 s quic-listener-close inside a spawned bounded-wait helper clipped to dl-ns.
   * Kills the wait helper on timeout and returns nil so callers report ShutdownDeadlineExpired.
   */
  // local
  /** @caps (!io !actors) */
  function closeQuicListenerBounded(l: q.Quiclistener, dlNs: bigint): boolean {
    const tag = net.acrMonotonicNs();
    const me: Pid<H3Ack> = self();
    const helper = spawn(
      ((): boolean => {
        const ok = q.quicListenerClose(l);
        send(me, H3Ok(tag, (al_truthy(ok) ? 1n : 0n)));
        return ok;
      }),
      null
    );
    const remMs = al_wrap(al_div(al_wrap((dlNs - net.acrMonotonicNs())), 1000000n));
    const waitMs = ((remMs > 0n) ? remMs : 0n);
    const __xar_msg = recvTimeout(waitMs); // recv-match
    if (__xar_msg === null) {
      sup.exitActor(helper, sym("kill"));
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Ok")) {
        const tg = __xar_m.tag;
        const v = __xar_m.v;
        if ((tg === tag)) {
          return al_bool((v === 1n));
        }
      }
      return null;
    }
  }

  /** Wait (bounded by deadline) until every connection actor acknowledged or exited. */
  // local
  /** @caps (!io !actors) */
  function awaitStops(ps: readonly Pid<H3Ctl>[], tag: bigint, deadline: bigint): boolean {
    const left = al_wrap(al_div(al_wrap((deadline - sysTimeNs())), 1000000n));
    if (((ps === null) || (left <= 0n))) {
      return al_bool((ps === null));
    } else {
      const __xar_msg = recvTimeout(left); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          return awaitStops(removePid(ps, p, null), tag, deadline);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Ok")) {
          const tg = __xar_m.tag;
          if ((tg === tag)) {
            return awaitStops(ps, tag, deadline);
          }
        }
        return null;
      }
    }
  }

  /** Force-kill surviving H3 connection actors after deadline expiry so none are orphaned. */
  // local
  /** @caps !actors */
  function killH3Conns(ps: readonly Pid<H3Ctl>[]): boolean {
    if ((ps === null)) {
      return null;
    } else {
      sup.exitActor(head(ps), sym("kill"));
      return killH3Conns(tail(ps));
    }
  }

  /** Wait (bounded by deadline) until every connection actor exits; kills survivors on expiry. */
  // local
  /** @caps (!io !actors) */
  function awaitStopsKill(ps: readonly Pid<H3Ctl>[], tag: bigint, deadline: bigint): boolean {
    const left = al_wrap(al_div(al_wrap((deadline - sysTimeNs())), 1000000n));
    if ((ps === null)) {
      return true;
    } else if ((left <= 0n)) {
      return killH3Conns(ps);
    } else {
      const __xar_msg = recvTimeout(left); // recv-match
      if (__xar_msg === null) {
        return killH3Conns(ps);
      } else {
        const __xar_m = __xar_msg[1];
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          return awaitStopsKill(removePid(ps, p, null), tag, deadline);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Ok")) {
          const tg = __xar_m.tag;
          if ((tg === tag)) {
            return awaitStopsKill(ps, tag, deadline);
          }
        }
        return null;
      }
    }
  }

  /** Remove a pid from a list. */
  // local
  function removePid(ps: readonly Pid<H3Ctl>[], p: Pid<H3Ctl>, acc: readonly Pid<H3Ctl>[]): readonly Pid<H3Ctl>[] {
    if ((ps === null)) {
      return reverse(acc);
    } else if (al_equal(head(ps), p)) {
      return removePid(tail(ps), p, acc);
    } else {
      return removePid(tail(ps), p, cons(head(ps), acc));
    }
  }

  /** Acceptor actor: accept QUIC connections and spawn a server actor for each until stopped. */
  // local
  /** @caps (!io !actors !e) */
  function acceptor(l: q.Quiclistener, handler: ((a0: H3Request) => H3Response), tag: bigint, conns: readonly Pid<H3Ctl>[], cap: bigint, qcap: bigint, qblk: bigint): string {
    const __xar_msg = recvTimeout(60000n); // recv-match
    if (__xar_msg === null) {
      return acceptor(l, handler, tag, conns, cap, qcap, qblk);
    } else {
      const __xar_m = __xar_msg[1];
      if (false) {
        if ((tg === tag)) {
          const ntag = sysTimeNs();
          q.quicAcceptAsync(l, ntag, 1000n);
          if (al_truthy(pidp(p))) {
            const qc = q.makeQuicconn(p, null);
            const cp = spawn(
              (() => {
                return serverConnStart(qc, handler, cap, qcap, qblk);
              }),
              null
            );
            monitor(cp);
            return acceptor(l, handler, ntag, cons(cp, conns), cap, qcap, qblk);
          } else {
            return acceptor(l, handler, ntag, conns, cap, qcap, qblk);
          }
        }
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        return acceptor(l, handler, tag, removePid(conns, p, null), cap, qcap, qblk);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Stop")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        {
          const tag2 = sysTimeNs();
          sendStops(conns, tag2);
          awaitStops(conns, tag2, al_wrap((sysTimeNs() + 20000000000n)));
        }
        q.quicListenerClose(l);
        send(reply, H3Ok(rtag, al_len(conns)));
        return sym("stopped");
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3StopDeadline")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        const dlNs = __xar_m.dlNs;
        const tag2 = sysTimeNs();
        const rem = al_wrap((dlNs - net.acrMonotonicNs()));
        const cdl = al_wrap((sysTimeNs() + ((rem > 0n) ? rem : 0n)));
        sendStopsDl(conns, tag2, dlNs);
        const connsOk = awaitStopsKill(conns, tag2, cdl);
        const qOk = closeQuicListenerBounded(l, dlNs);
        send(reply, H3Ok(rtag, ((al_truthy(connsOk) && al_truthy(qOk)) ? 1n : 0n)));
        return sym("stopped");
      }
      return null;
    }
  }

  /** Start an HTTP/3 server with explicit request-body budget and RFC 9204 QPACK dynamic table limits. */
  /** @caps (!io !actors !fs-ro !e) */
  export function acrH3StartQpack(host: string, port: bigint, cfg: q.Quicconfig, handler: ((a0: H3Request) => H3Response), maxBuffered: bigint, qpackCap: bigint, qpackBlocked: bigint): H3Server | null {
    const l = q.quicListen(host, port, cfg);
    const cap = ((maxBuffered < 0n) ? 0n : maxBuffered);
    const qc = ((qpackCap < 0n) ? 0n : ((qpackCap > 65536n) ? 65536n : qpackCap));
    const qb = ((qpackBlocked < 0n) ? 0n : ((qpackBlocked > 1024n) ? 1024n : qpackBlocked));
    if ((l === null)) {
      return null;
    } else {
      const p = spawn(
        (() => {
          const tag = sysTimeNs();
          q.quicAcceptAsync(l, tag, 1000n);
          return acceptor(l, handler, tag, null, cap, qc, qb);
        }),
        null
      );
      return makeH3server(l, p, q.quicListenerPort(l));
    }
  }

  /** Start an HTTP/3 server on host:port with max-buffered request-body budget and static QPACK (cap=0). */
  /** @caps (!io !actors !fs-ro !e) */
  export function acrH3StartOpts(host: string, port: bigint, cfg: q.Quicconfig, handler: ((a0: H3Request) => H3Response), maxBuffered: bigint): H3Server | null {
    return acrH3StartQpack(host, port, cfg, handler, maxBuffered, 0n, 0n);
  }

  /** Start an HTTP/3 server with the default 16 MiB per-connection request-body budget. */
  /** @caps (!io !actors !fs-ro !e) */
  export function acrH3Start(host: string, port: bigint, cfg: q.Quicconfig, handler: ((a0: H3Request) => H3Response)): H3Server | null {
    return acrH3StartOpts(host, port, cfg, handler, connBodyBudget());
  }

  /** Bound UDP port of a server. */
  export function acrH3Port(s: H3Server): bigint {
    return h3serverPort(s);
  }

  /**
   * Gracefully stop: GOAWAY on every connection, drain in-flight requests, CONNECTION_CLOSE
   * with H3_NO_ERROR, then close the listener. Fast-fails if the acceptor is already gone and
   * consumes its DOWN notice so zero stale mail leaks.
   */
  /** @caps (!io !actors) */
  export function acrH3Stop(s: H3Server): boolean {
    const ap = h3serverPid(s);
    if ((!al_truthy(__acr_rt_pid_alive(ap)))) {
      return null;
    } else {
      const tag = sysTimeNs();
      monitor(ap);
      send(ap, H3Stop(self(), tag));
      const __xar_msg = recvTimeout(30000n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Ok")) {
          const tg = __xar_m.tag;
          if ((tg === tag)) {
            {
              const __xar_msg_2 = recvTimeout(2000n); // recv-match
              if (__xar_msg_2 === null) {
                null;
              } else {
                const __xar_m_2 = __xar_msg_2[1];
                if (((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null)))) &&
                  ((p) => al_equal(p, ap))(head(tail(__xar_m_2))))) {
                  const p = head(tail(__xar_m_2));
                  true;
                }
              }
            }
            return true;
          }
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (al_equal(p, ap)) {
            return null;
          }
        }
        return null;
      }
    }
  }

  /**
   * Bounded deadline stop: bounds connection drain and quic-listener-close to monotonic dl-ns
   * with a 250 ms inner margin so the acceptor completes force-kill cleanup before the caller times out.
   */
  /** @caps (!io !actors) */
  export function acrH3StopDeadline(s: H3Server, dlNs: bigint): boolean {
    const ap = h3serverPid(s);
    if ((!al_truthy(__acr_rt_pid_alive(ap)))) {
      return null;
    } else {
      const now = net.acrMonotonicNs();
      const inner0 = al_wrap((dlNs - 250000000n));
      const innerDl = ((inner0 > now) ? inner0 : now);
      const tag = now;
      const me: Pid<H3Ack> = self();
      const remMs = al_wrap(al_div(al_wrap((dlNs - now)), 1000000n));
      const waitMs = ((remMs > 0n) ? remMs : 0n);
      monitor(ap);
      send(ap, H3StopDeadline(me, tag, innerDl));
      const __xar_msg = recvTimeout(waitMs); // recv-match
      if (__xar_msg === null) {
        sup.exitActor(ap, sym("kill"));
        {
          const __xar_msg_2 = recvTimeout(500n); // recv-match
          if (__xar_msg_2 === null) {
            null;
          } else {
            const __xar_m = __xar_msg_2[1];
            if (((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null)))) &&
              ((p) => al_equal(p, ap))(head(tail(__xar_m))))) {
              const p = head(tail(__xar_m));
              true;
            }
          }
        }
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Ok")) {
          const tg = __xar_m.tag;
          const v = __xar_m.v;
          if ((tg === tag)) {
            {
              const __xar_msg_2 = recvTimeout(2000n); // recv-match
              if (__xar_msg_2 === null) {
                null;
              } else {
                const __xar_m_2 = __xar_msg_2[1];
                if (((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null)))) &&
                  ((p) => al_equal(p, ap))(head(tail(__xar_m_2))))) {
                  const p = head(tail(__xar_m_2));
                  true;
                }
              }
            }
            return al_bool((v === 1n));
          }
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (al_equal(p, ap)) {
            return null;
          }
        }
        return null;
      }
    }
  }

  /**
   * Client helper actor: read server unidirectional streams, enforce critical stream uniqueness,
   * drive RFC 9204 QPACK dynamic table streams, and track GOAWAY until the QUIC connection closes.
   */
  // local
  /** @caps (!io !actors) */
  function clientCtl(c: q.Quicconn, tag: bigint, goaway: bigint, claimed: readonly bigint[], qctx: H3QpackCtx): string {
    const __xar_msg = recvTimeout(60000n); // recv-match
    if (__xar_msg === null) {
      if (al_truthy(connOpen(c))) {
        return clientCtl(c, tag, goaway, claimed, qctx);
      } else {
        return clientCtlClosed(goaway);
      }
    } else {
      const __xar_m = __xar_msg[1];
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        if (al_equal(p, q.quicconnPid(c))) {
          return clientCtlClosed(goaway);
        }
      }
      if (false) {
        if ((tg === tag)) {
          if (((sid < 0n) && (!al_truthy(connOpen(c))))) {
            return clientCtlClosed(goaway);
          } else if (((sid >= 0n) && ((sid & 2n) === 0n))) {
            q.quicClose(c, 259n, "server-initiated bidirectional stream");
            return clientCtlClosed(goaway);
          } else {
            const ntag = sysTimeNs();
            const me = self();
            if ((sid >= 0n)) {
              spawn(
                (() => {
                  return uniStream(c, sid, me, "", true);
                }),
                null
              );
            }
            q.quicAcceptStreamAsync(c, ntag, 1000n);
            return clientCtl(c, ntag, goaway, claimed, qctx);
          }
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Claim")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        const ty = __xar_m.ty;
        const code = h3UniCheck(claimed, ty);
        send(reply, H3Ok(rtag, code));
        return clientCtl(c, tag, goaway, ((code === 0n) ? cons(ty, claimed) : claimed), qctx);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3PeerSettings")) {
        const pcap = __xar_m.qcap;
        const pblk = __xar_m.qblocked;
        return clientCtl(c, tag, goaway, claimed, h3QpackOnSettings(c, qctx, pcap, pblk));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackEncBytes")) {
        const chunk = __xar_m.data;
        return clientCtl(c, tag, goaway, claimed, h3QpackOnEnc(c, qctx, chunk));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackDecBytes")) {
        const chunk = __xar_m.data;
        return clientCtl(c, tag, goaway, claimed, h3QpackOnDec(c, qctx, chunk));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackEncReq")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        const sid = __xar_m.sid;
        const fields = __xar_m.fields;
        return clientCtl(c, tag, goaway, claimed, h3QpackDoEnc(c, qctx, reply, rtag, sid, fields));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackDecReq")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        const sid = __xar_m.sid;
        const blk = __xar_m.blk;
        return clientCtl(c, tag, goaway, claimed, h3QpackDoDec(c, qctx, reply, rtag, sid, blk));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackCancel")) {
        const sid = __xar_m.sid;
        return clientCtl(c, tag, goaway, claimed, h3QpackCancelSid(c, qctx, sid));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackStats")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        send(
          reply,
          H3Pair(
            rtag,
            qp.qpacktableInsertCount(h3qpackctxEncTbl(qctx)),
            qp.qpacktableInsertCount(h3qpackctxDecTbl(qctx))
          )
        );
        return clientCtl(c, tag, goaway, claimed, qctx);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3GoawaySeen")) {
        const id = __xar_m.id;
        if (((goaway >= 0n) && (id > goaway))) {
          q.quicClose(c, 264n, "GOAWAY id increased");
          return clientCtl(c, tag, goaway, claimed, qctx);
        } else {
          q.quicSetGoaway(c, id);
          return clientCtl(c, tag, id, claimed, qctx);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Query")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        send(reply, H3Ok(rtag, goaway));
        return clientCtl(c, tag, goaway, claimed, qctx);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Polling")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        send(reply, H3Ok(rtag, 1n));
        return clientCtl(c, tag, goaway, claimed, qctx);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Stop")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        send(reply, H3Ok(rtag, goaway));
        return sym("stopped");
      }
      return null;
    }
  }

  /** Client helper after the QUIC connection closed: answer queries without polling the connection. */
  // local
  /** @caps !actors */
  function clientCtlClosed(goaway: bigint): string {
    const __xar_msg = recvTimeout(60000n); // recv-match
    if (__xar_msg === null) {
      return sym("closed");
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3GoawaySeen")) {
        const id = __xar_m.id;
        return clientCtlClosed(((goaway < 0n) ? id : goaway));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Claim")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        send(reply, H3Ok(rtag, 0n));
        return clientCtlClosed(goaway);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Query")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        send(reply, H3Ok(rtag, goaway));
        return clientCtlClosed(goaway);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Polling")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        send(reply, H3Ok(rtag, 0n));
        return clientCtlClosed(goaway);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackStats")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        send(reply, H3Pair(rtag, 0n, 0n));
        return clientCtlClosed(goaway);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackDecReq")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        send(reply, H3DecReply(rtag, null, 512n));
        return clientCtlClosed(goaway);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackEncReq")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        const fields = __xar_m.fields;
        send(reply, H3EncReply(rtag, qpackEncodeFieldSection(fields)));
        return clientCtlClosed(goaway);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3QpackCancel")) {
        return clientCtlClosed(goaway);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Stop")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        send(reply, H3Ok(rtag, goaway));
        return sym("closed");
      }
      return null;
    }
  }

  /** Connect to an HTTP/3 server with explicit RFC 9204 QPACK dynamic table capacity and blocked-stream cap. */
  /** @caps (!io !actors !fs-ro) */
  export function acrH3ConnectQpack(host: string, port: bigint, cfg: q.Quicconfig, tmo: bigint, qpackCap: bigint, qpackBlocked: bigint): H3Client | null {
    const c = q.quicConnect(host, port, cfg, tmo);
    const qc = ((qpackCap < 0n) ? 0n : ((qpackCap > 65536n) ? 65536n : qpackCap));
    const qb = ((qpackBlocked < 0n) ? 0n : ((qpackBlocked > 1024n) ? 1024n : qpackBlocked));
    if ((c === null)) {
      return null;
    } else {
      const ctl = q.quicOpenStream(c, null);
      if (((ctl < 0n) || (!(al_truthy(q.quicStreamSend(c, ctl, controlPreface(qc, qb), null)))))) {
        q.quicClose(c, 258n, "control stream");
        return null;
      } else {
        const qs = openQpackStreams(c, qc);
        const qctx = h3QpackNew(qc, qb, qs[0], qs[1]);
        const p = spawn(
          (() => {
            const tag = sysTimeNs();
            monitor(q.quicconnPid(c));
            q.quicAcceptStreamAsync(c, tag, 1000n);
            return clientCtl(c, tag, -1n, null, qctx);
          }),
          null
        );
        return makeH3client(c, ctl, p, host, al_bool((qc > 0n)));
      }
    }
  }

  /** Connect to an HTTP/3 server with static QPACK (SETTINGS_QPACK_MAX_TABLE_CAPACITY = 0). */
  /** @caps (!io !actors !fs-ro) */
  export function acrH3Connect(host: string, port: bigint, cfg: q.Quicconfig, tmo: bigint): H3Client | null {
    return acrH3ConnectQpack(host, port, cfg, tmo, 0n, 0n);
  }

  /** Return a copy of cl sending explicit RFC 9114 :authority (e.g. "host:port") on requests. */
  export function acrH3ClientWithAuthority(cl: H3Client, authority: string): H3Client {
    return h3clientWithHost(cl, authority);
  }

  /** Wait up to rem-ms for H3Pair(tag) from ctl, fast-failing if ctl exits (zero leaked monitors). */
  // local
  /** @caps !actors */
  function h3AwaitPair(ctl: Pid<H3Ctl>, tag: bigint, slice: bigint, rem: bigint): [bigint, bigint] {
    const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return cons(null, cons(0n, 0n));
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Pair")) {
          const tg = __xar_m.tag;
          const a = __xar_m.a;
          const b = __xar_m.b;
          if ((tg === tag)) {
            return cons(true, cons(a, b));
          }
        }
        return null;
      }
    })();
    if (al_truthy(head(got))) {
      return tail(got);
    } else if ((al_wrap((rem - w)) <= 0n)) {
      return cons(0n, 0n);
    } else if (al_truthy(__acr_rt_pid_alive(ctl))) {
      return h3AwaitPair(ctl, tag, ((slice < 250n) ? al_wrap((slice * 2n)) : 500n), al_wrap((rem - w)));
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return cons(0n, 0n);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Pair")) {
          const tg = __xar_m.tag;
          const a = __xar_m.a;
          const b = __xar_m.b;
          if ((tg === tag)) {
            return cons(a, b);
          }
        }
        return null;
      }
    }
  }

  /** Wait up to rem-ms for H3Ok(tag) from ctl, fast-failing if ctl exits (zero leaked monitors). */
  // local
  /** @caps !actors */
  function h3AwaitOk(ctl: Pid<H3Ctl>, tag: bigint, slice: bigint, rem: bigint): bigint {
    const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return cons(null, -1n);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Ok")) {
          const tg = __xar_m.tag;
          const v = __xar_m.v;
          if ((tg === tag)) {
            return cons(true, v);
          }
        }
        return null;
      }
    })();
    if (al_truthy(head(got))) {
      return tail(got);
    } else if ((al_wrap((rem - w)) <= 0n)) {
      return -1n;
    } else if (al_truthy(__acr_rt_pid_alive(ctl))) {
      return h3AwaitOk(ctl, tag, ((slice < 250n) ? al_wrap((slice * 2n)) : 500n), al_wrap((rem - w)));
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return -1n;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Ok")) {
          const tg = __xar_m.tag;
          const v = __xar_m.v;
          if ((tg === tag)) {
            return v;
          }
        }
        return null;
      }
    }
  }

  /** Return (encoder-insert-count . decoder-insert-count) for an HTTP/3 client connection (fast-fails if closed). */
  /** @caps (!io !actors) */
  export function acrH3QpackStats(cl: H3Client): [bigint, bigint] {
    const ctl = h3clientCtl(cl);
    if ((!al_truthy(__acr_rt_pid_alive(ctl)))) {
      return cons(0n, 0n);
    } else {
      const tag = sysTimeNs();
      send(ctl, H3QpackStats(self(), tag));
      return h3AwaitPair(ctl, tag, 25n, 5000n);
    }
  }

  /** GOAWAY stream id received from the server, or -1 when none arrived yet or the client is closed. */
  /** @caps (!io !actors) */
  export function acrH3Goaway(cl: H3Client): bigint {
    const ctl = h3clientCtl(cl);
    if ((!al_truthy(__acr_rt_pid_alive(ctl)))) {
      return -1n;
    } else {
      const tag = sysTimeNs();
      send(ctl, H3Query(self(), tag));
      return h3AwaitOk(ctl, tag, 25n, 5000n);
    }
  }

  /**
   * Diagnostic hook: 1 while the client helper still polls the QUIC connection for peer streams, 0
   * once it noticed the connection is gone, -1 when the helper does not answer or is closed.
   */
  /** @caps (!io !actors) */
  export function acrH3ClientPolling(cl: H3Client): bigint {
    const ctl = h3clientCtl(cl);
    if ((!al_truthy(__acr_rt_pid_alive(ctl)))) {
      return -1n;
    } else {
      const tag = sysTimeNs();
      send(ctl, H3Polling(self(), tag));
      return h3AwaitOk(ctl, tag, 25n, 5000n);
    }
  }

  /**
   * Send one request on a new bidirectional stream (single-RPC quic-stream-rpc when static, or explicit
   * stream open + stream-scoped QPACK dynamic encoding when QPACK is enabled) and wait up to tmo ms.
   */
  /** @caps (!io !actors) */
  export function acrH3Request(cl: H3Client, method: string, path: string, headers: readonly [string, string][], body: string, tmo: bigint): H3Response | null {
    return acrH3RequestCap(cl, method, path, headers, body, tmo, -1n);
  }

  /**
   * As acr-h3-request, but with max-bytes >= 0 a response whose DATA payload exceeds max-bytes is refused while
   * it streams in: only its stream is cancelled (H3_REQUEST_CANCELLED) and nil is returned, so the shared QUIC
   * connection keeps serving concurrent and later requests. A timed-out request is cancelled the same way.
   */
  /** @caps (!io !actors) */
  export function acrH3RequestCap(cl: H3Client, method: string, path: string, headers: readonly [string, string][], body: string, tmo: bigint, maxBytes: bigint): H3Response | null {
    const __xar_m = acrH3RequestCapResult(cl, method, path, headers, body, tmo, maxBytes);
    if (false) {
      return r;
    }
    if (false) {
      return null;
    }
    return null;
  }

  /**
   * Capped request with a diagnostic result. 'frame-budget means too many empty DATA or extension frames;
   * 'too-large, 'timeout, 'transport and 'invalid-response distinguish other known failures.
   */
  /** @caps (!io !actors) */
  export function acrH3RequestCapResult(cl: H3Client, method: string, path: string, headers: readonly [string, string][], body: string, tmo: bigint, maxBytes: bigint): res.Result<H3Response, string> {
    const c = h3clientConn(cl);
    const qon = h3clientQpack(cl);
    const base = [
      cons(":method", method),
      cons(":scheme", "https"),
      cons(":authority", h3clientHost(cl)),
      cons(":path", path)
    ];
    const tail_2 = ((al_len(body) > 0n) ? [cons("content-length", al_str(al_len(body)))] : null);
    const fields = (
      (headers === null)
        ? ((tail_2 === null) ? base : append(base, tail_2))
        : append(base, userHeaders(lowerHeaders(headers, null), null), tail_2)
    );
    const tmoC = h3ClampMs(tmo);
    const deadline = al_wrap((sysTimeNs() + al_wrap((tmoC * 1000000n))));
    const sc0 = makeH3scan(-1n, 0n, 0n, "", ignorableFrameLimit(), 0n, 0n);
    if ((!al_truthy(qon))) {
      const wire = h3EncodeFrames(cons(H3Headers(qpackEncodeFieldSection(fields)), dataFrames(body, 0n, null)));
      const r0 = q.quicStreamRpc(c, wire, tmoC);
      if ((r0 === null)) {
        return res.err(sym("transport"));
      } else {
        const sid = head(r0);
        const first = head(tail(r0));
        return finishResponse(cl, sid, readResponse(c, sid, [first], al_len(first), scanChunk(sc0, first, 0n), tail(tail(r0)), maxBytes, deadline), al_equal(method, "HEAD"), deadline);
      }
    } else if ((acrH3Goaway(cl) >= 0n)) {
      return res.err(sym("transport"));
    } else {
      const sid = q.quicOpenStream(c, true);
      if ((sid < 0n)) {
        return res.err(sym("transport"));
      } else {
        const hblk = qpackRpcEnc(h3clientCtl(cl), sid, fields);
        const wire = h3EncodeFrames(cons(H3Headers(hblk), dataFrames(body, 0n, null)));
        const _s = q.quicStreamSendAsync(c, sid, wire, true);
        return finishResponse(cl, sid, readResponse(c, sid, [""], 0n, sc0, null, maxBytes, deadline), al_equal(method, "HEAD"), deadline);
      }
    }
  }

  /**
   * Parse the response or return a stream-local error. Only framing violations close the connection. Dynamic-QPACK
   * decodes share the request deadline, and a parse cut short by it reports 'timeout.
   */
  // local
  /** @caps (!io !actors) */
  function finishResponse(cl: H3Client, sid: bigint, rr: [string, string], head_2: boolean, deadline: bigint): res.Result<H3Response, string> {
    const c = h3clientConn(cl);
    const qon = h3clientQpack(cl);
    const tag = rr[0];
    const parsed = (
      al_eq(tag, sym("ok"))
        ? parseMessageOpt(rr[1], sid, h3clientCtl(cl), true, qon, deadline)
        : makeH3parsed(0n, null, -1n, "")
    );
    const code = h3parsedCode(parsed);
    const pr = parsedResponse(parsed, head_2);
    if ((code > 0n)) {
      q.quicClose(c, code, "frame not allowed on request stream");
      return res.err(sym("invalid-response"));
    } else if ((!(pr === null))) {
      return res.ok(pr);
    } else {
      if (al_truthy(qon)) {
        send(h3clientCtl(cl), H3QpackCancel(sid));
      }
      if (al_eq(tag, sym("frame-budget"))) {
        cancelStream(c, sid, 263n);
      } else if ((al_eq(tag, sym("too-large")) || al_eq(tag, sym("timeout")))) {
        cancelStream(c, sid, 268n);
      } else {
        null;
      }
      return res.err(((!(al_eq(tag, sym("ok")))) ? tag : ((code < 0n) ? sym("timeout") : sym("invalid-response"))));
    }
  }

  /** Close the client: GOAWAY on the control stream, stop the helper (consuming its DOWN), then close QUIC. */
  /** @caps (!io !actors) */
  export function acrH3Close(cl: H3Client): boolean {
    const c = h3clientConn(cl);
    const ctl = h3clientCtl(cl);
    if (al_truthy(__acr_rt_pid_alive(ctl))) {
      const tag = sysTimeNs();
      q.quicStreamSend(c, h3clientCtlSid(cl), h3EncodeFrame(H3Goaway(0n)), null);
      monitor(ctl);
      send(ctl, H3Stop(self(), tag));
      const __xar_msg = recvTimeout(2000n); // recv-match
      if (__xar_msg === null) {
        null;
      } else {
        const __xar_m = __xar_msg[1];
        if (((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "H3Ok") &&
          ((tg) => (tg === tag))(__xar_m.tag))) {
          const tg = __xar_m.tag;
          {
            const __xar_msg_2 = recvTimeout(2000n); // recv-match
            if (__xar_msg_2 === null) {
              null;
            } else {
              const __xar_m_2 = __xar_msg_2[1];
              if (((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null)))) &&
                ((p) => al_equal(p, ctl))(head(tail(__xar_m_2))))) {
                const p = head(tail(__xar_m_2));
                true;
              }
            }
          }
          true;
        } else if (((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null)))) &&
          ((p) => al_equal(p, ctl))(head(tail(__xar_m))))) {
          const p = head(tail(__xar_m));
          true;
        }
      }
    }
    return q.quicClose(c, 256n, "client done");
  }

}

