// [Alien pure view (js) | 169 fns, 16 structs | 63 effectful]
// effects: spawn=9
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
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
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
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

// module acr_h3

// export: h3frame, h3data, h3headers, h3settings, h3goaway, h3cancelpush, h3maxpushid, h3unknown, h3request, h3response, h3server, h3client, make-h3request, h3request-method, h3request-path, h3request-authority, h3request-headers, h3request-body, make-h3response, h3response-status, h3response-headers, h3response-body, h3client-conn, qpack-static-count, qpack-static-entry, qpack-encode-int, qpack-decode-int, qpack-encode-field-section, qpack-decode-field-section, h3-encode-frame, h3-encode-frames, h3-decode-frames, h3-header-get, h3-parse-request, h3-parse-response, h3-parse-response-with, h3-control-check, h3-control-check-client, h3-request-frame-check, h3-uni-check, h3-scan-data-bytes, h3-qpack-enc-check, h3-qpack-parse-probe, acr-h3-start, acr-h3-start-opts, acr-h3-start-qpack, acr-h3-port, acr-h3-stop, acr-h3-stop-deadline, acr-h3-connect, acr-h3-connect-qpack, acr-h3-qpack-stats, acr-h3-client-with-authority, acr-h3-request, acr-h3-request-cap, acr-h3-request-cap-result, acr-h3-goaway, acr-h3-client-polling, acr-h3-close

// import acr_net as net

// import acr_supervisor as sup

// import acr_quic as q

// import acr_quic_wire as qw

// import acr_h3_qpack as qp

// import http1_lex as h1x

// import result as res

/** Encode v with an n-bit prefix; flags supplies the bits above the prefix in the first byte. */
/** @param {bigint} flags @param {bigint} n @param {bigint} v @returns {string} */
function acr_h3__qpackEncodeInt(flags, n, v) {
  return qp.qpackEncodeInt(flags, n, v);
}

/** Decode an n-bit prefix integer at off as (value . next-offset), or nil when truncated/oversized. */
/** @param {string} s @param {bigint} off @param {bigint} n @returns {([bigint, bigint] | null)} */
function acr_h3__qpackDecodeInt(s, off, n) {
  return qp.qpackDecodeInt(s, off, n);
}

/** Number of static table entries (99). */
/** @returns {bigint} */
function acr_h3__qpackStaticCount() {
  return qp.qpackStaticCount();
}

/** Static table entry i as (name . value); i must be 0..98. */
/** @param {bigint} i @returns {[string, string]} */
function acr_h3__qpackStaticEntry(i) {
  return qp.qpackStaticEntry(i);
}

/** Encode a static-only field section (Required Insert Count = 0, Delta Base = 0). */
/** @param {readonly [string, string][]} fields @returns {string} */
function acr_h3__qpackEncodeFieldSection(fields) {
  return qp.qpackEncodeFieldSectionStatic(fields);
}

/** Decode a static-only field section (rejecting dynamic references and Huffman literals). */
/** @param {string} s @returns {(readonly [string, string][] | null)} */
function acr_h3__qpackDecodeFieldSection(s) {
  return qp.qpackDecodeFieldSectionStatic(s);
}

/** Value of the first field named name, or "". */
/** @param {readonly [string, string][]} fs @param {string} name @returns {string} */
function acr_h3__h3HeaderGet(fs, name) {
  if ((fs === null)) {
    return "";
  } else if (al_equal(head(head(fs)), name)) {
    return tail(head(fs));
  } else {
    return acr_h3__h3HeaderGet(tail(fs), name);
  }
}

/** HTTP/3 frames; H3Unknown keeps reserved/unknown frame types so receivers can skip them. */
/** @typedef {{ tag: "AcrH3__H3Data", data: string } | { tag: "AcrH3__H3Headers", block: string } | { tag: "AcrH3__H3Settings", pairs: readonly [bigint, bigint][] } | { tag: "AcrH3__H3Goaway", id: bigint } | { tag: "AcrH3__H3CancelPush", id: bigint } | { tag: "AcrH3__H3MaxPushId", id: bigint } | { tag: "AcrH3__H3Unknown", ftype: bigint, payload: string }} AcrH3__H3Frame */
/** @param {string} data @returns {AcrH3__H3Frame} */
function AcrH3__H3Data(data) { return { tag: "AcrH3__H3Data", data }; }
/** @param {string} block @returns {AcrH3__H3Frame} */
function AcrH3__H3Headers(block) { return { tag: "AcrH3__H3Headers", block }; }
/** @param {readonly [bigint, bigint][]} pairs @returns {AcrH3__H3Frame} */
function AcrH3__H3Settings(pairs) { return { tag: "AcrH3__H3Settings", pairs }; }
/** @param {bigint} id @returns {AcrH3__H3Frame} */
function AcrH3__H3Goaway(id) { return { tag: "AcrH3__H3Goaway", id }; }
/** @param {bigint} id @returns {AcrH3__H3Frame} */
function AcrH3__H3CancelPush(id) { return { tag: "AcrH3__H3CancelPush", id }; }
/** @param {bigint} id @returns {AcrH3__H3Frame} */
function AcrH3__H3MaxPushId(id) { return { tag: "AcrH3__H3MaxPushId", id }; }
/** @param {bigint} ftype @param {string} payload @returns {AcrH3__H3Frame} */
function AcrH3__H3Unknown(ftype, payload) { return { tag: "AcrH3__H3Unknown", ftype, payload }; }

/** Encode a varint the library produced itself; an out-of-range value is a bug. */
// local
/** @param {bigint} v @returns {string} */
function acr_h3__vlq(v) {
  const e = q.quicVlqEncode(v);
  if ((e === null)) {
    throw new Error("acr_h3: varint out of range");
  } else {
    return e;
  }
}

/** Encode SETTINGS identifier/value pairs. */
// local
/** @param {readonly [bigint, bigint][]} ps @param {readonly string[]} acc @returns {string} */
function acr_h3__encSettings(ps, acc) {
  if ((ps === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return acr_h3__encSettings(tail(ps), cons((acr_h3__vlq(head(head(ps))) + acr_h3__vlq(tail(head(ps)))), acc));
  }
}

/** Frame type and payload of a frame. */
// local
/** @param {AcrH3__H3Frame} f @returns {[bigint, string]} */
function acr_h3__frameParts(f) {
  const __xar_m = f;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH3__H3Data")) {
    const d = __xar_m.data;
    return cons(0n, d);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH3__H3Headers")) {
    const b = __xar_m.block;
    return cons(1n, b);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH3__H3Settings")) {
    const ps = __xar_m.pairs;
    return cons(4n, acr_h3__encSettings(ps, null));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH3__H3Goaway")) {
    const id = __xar_m.id;
    return cons(7n, acr_h3__vlq(id));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH3__H3CancelPush")) {
    const id = __xar_m.id;
    return cons(3n, acr_h3__vlq(id));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH3__H3MaxPushId")) {
    const id = __xar_m.id;
    return cons(13n, acr_h3__vlq(id));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH3__H3Unknown")) {
    const ft = __xar_m.ftype;
    const p = __xar_m.payload;
    return cons(ft, p);
  }
  return null;
}

/** Wire encoding: type varint, length varint, payload. */
/** @param {AcrH3__H3Frame} f @returns {string} */
function acr_h3__h3EncodeFrame(f) {
  const p = acr_h3__frameParts(f);
  return (acr_h3__vlq(head(p)) + acr_h3__vlq(al_len(tail(p))) + tail(p));
}

/** Append type varint, length varint, and payload of each frame into a single reversed chunk list. */
// local
/** @param {readonly AcrH3__H3Frame[]} fs @param {readonly string[]} acc @returns {readonly string[]} */
function acr_h3__h3EncParts(fs, acc) {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    const p = acr_h3__frameParts(head(fs));
    return acr_h3__h3EncParts(tail(fs), cons(tail(p), cons(acr_h3__vlq(al_len(tail(p))), cons(acr_h3__vlq(head(p)), acc))));
  }
}

/** Concatenated wire encoding of several frames in a single bytes-concat allocation. */
/** @param {readonly AcrH3__H3Frame[]} fs @returns {string} */
function acr_h3__h3EncodeFrames(fs) {
  if ((fs === null)) {
    return "";
  } else {
    return bytesConcat(acr_h3__h3EncParts(fs, null));
  }
}

/** True for identifiers reserved for greasing (0x1f * N + 0x21). */
// local
/** @param {bigint} v @returns {boolean} */
function acr_h3__reservedId(v) {
  return (al_bool((v >= 33n)) && al_bool((al_mod(al_wrap((v - 33n)), 31n) === 0n)));
}

/**
 * True when a SETTINGS payload is a complete list of pairs with no duplicate and no HTTP/2-only ids;
 * seen ids live in a map so the duplicate check stays linear.
 */
// local
/** @param {string} s @param {bigint} off @param {ReadonlyMap<bigint, boolean>} seen @returns {boolean} */
function acr_h3__settingsValid(s, off, seen) {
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
        return acr_h3__settingsValid(s, tail(v), mapPut(seen, head(k), true));
      }
    }
  }
}

/** Bind adjacent QUIC varint results without attempting the second read when the first fails. */
// macro
function acr_h3__withVlqPair(names, s, off, ...body) {
  const fst = head(names);
  const snd = head(tail(names));
  return [sym("let*"), [[fst, [sym("q/quic-vlq-decode"), s, off]], [snd, [sym("if"), [sym("null"), fst], null, [sym("q/quic-vlq-decode"), s, [sym("cdr"), fst]]]]], ...body];
}

/** Decode the pairs of a validated SETTINGS payload. */
// local
/** @param {string} s @param {bigint} off @param {readonly [bigint, bigint][]} acc @returns {readonly [bigint, bigint][]} */
function acr_h3__decSettings(s, off, acc) {
  return acr_h3__withVlqPair(k(v), s, off, (
    ((k === null) || (v === null))
      ? reverse(acc)
      : acr_h3__decSettings(s, tail(v), cons(cons(head(k), head(v)), acc))
  ));
}

/** Decode a payload that must be exactly one varint. */
// local
/** @param {string} p @returns {bigint} */
function acr_h3__decOne(p) {
  const r = q.quicVlqDecode(p, 0n);
  if (((!(r === null)) && (tail(r) === al_len(p)))) {
    return head(r);
  } else {
    return -1n;
  }
}

/** Build a frame of type ft from its payload; nil for malformed payloads, PUSH_PROMISE and HTTP/2 types. */
// local
/** @param {bigint} ft @param {string} p @returns {(AcrH3__H3Frame | null)} */
function acr_h3__makeFrame(ft, p) {
  if ((ft === 0n)) {
    return AcrH3__H3Data(p);
  } else if ((ft === 1n)) {
    return AcrH3__H3Headers(p);
  } else if ((ft === 4n)) {
    if (al_truthy(acr_h3__settingsValid(p, 0n, new Map()))) {
      return AcrH3__H3Settings(acr_h3__decSettings(p, 0n, null));
    } else {
      return null;
    }
  } else if (((ft === 3n) || (ft === 7n) || (ft === 13n))) {
    const v = acr_h3__decOne(p);
    if ((v < 0n)) {
      return null;
    } else if ((ft === 3n)) {
      return AcrH3__H3CancelPush(v);
    } else if ((ft === 7n)) {
      return AcrH3__H3Goaway(v);
    } else {
      return AcrH3__H3MaxPushId(v);
    }
  } else if (((ft === 2n) || (ft === 5n) || (ft === 6n) || (ft === 8n) || (ft === 9n))) {
    return null;
  } else {
    return AcrH3__H3Unknown(ft, p);
  }
}

/**
 * Status of the frame at off: 1 complete, 0 incomplete, -1 malformed (a varint that does not decode
 * although 8 bytes are present); bounds use subtraction so a huge length cannot wrap.
 */
// local
/** @param {string} s @param {bigint} off @returns {bigint} */
function acr_h3__frameStatus(s, off) {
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
/** @param {string} s @param {bigint} off @returns {([AcrH3__H3Frame, bigint] | null)} */
function acr_h3__frameAt(s, off) {
  return acr_h3__withVlqPair(t1(l1), s, off, (
    ((t1 === null) || (l1 === null))
      ? null
      : (() => {
        const p0 = tail(l1);
        const n = head(l1);
        const f = (
          ((n < 0n) || (n > al_wrap((al_len(s) - p0))))
            ? null
            : acr_h3__makeFrame(head(t1), al_sub(s, p0, al_wrap((p0 + n))))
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
/** @param {string} s @param {bigint} off @param {readonly AcrH3__H3Frame[]} acc @returns {(readonly AcrH3__H3Frame[] | null)} */
function acr_h3__decFrames(s, off, acc) {
  if ((off >= al_len(s))) {
    return reverse(acc);
  } else {
    const r = acr_h3__frameAt(s, off);
    if ((r === null)) {
      return null;
    } else {
      return acr_h3__decFrames(s, tail(r), cons(head(r), acc));
    }
  }
}

/** Decode a complete sequence of frames (a finished request or response stream), or nil. */
/** @param {string} s @returns {(readonly AcrH3__H3Frame[] | null)} */
function acr_h3__h3DecodeFrames(s) {
  return acr_h3__decFrames(s, 0n, null);
}

/** An HTTP/3 request as seen by handlers (headers exclude pseudo-header fields). */
class AcrH3__H3Request {
  constructor(method, path, authority, headers, body) {
    this.method = method;
    this.path = path;
    this.authority = authority;
    this.headers = headers;
    this.body = body;
    Object.freeze(this);
  }
}

/** An HTTP/3 response (headers exclude :status). */
class AcrH3__H3Response {
  constructor(status, headers, body) {
    this.status = status;
    this.headers = headers;
    this.body = body;
    Object.freeze(this);
  }
}

/** Command protocol for pooled per-connection HTTP/3 request worker actors. */
/** @typedef {{ tag: "AcrH3__H3WkRun", sid: bigint, qon: boolean, init: string, initFin: boolean } | { tag: "AcrH3__H3WkPooled" } | { tag: "AcrH3__H3WkStop" }} AcrH3__H3WkCmd */
/** @param {bigint} sid @param {boolean} qon @param {string} init @param {boolean} initFin @returns {AcrH3__H3WkCmd} */
function AcrH3__H3WkRun(sid, qon, init, initFin) { return { tag: "AcrH3__H3WkRun", sid, qon, init, initFin }; }
/** @returns {AcrH3__H3WkCmd} */
function AcrH3__H3WkPooled() { return { tag: "AcrH3__H3WkPooled" }; }
/** @returns {AcrH3__H3WkCmd} */
function AcrH3__H3WkStop() { return { tag: "AcrH3__H3WkStop" }; }

/**
 * Control protocol of HTTP/3 server and client helper actors. H3Charge asks a server connection
 * actor to reserve n buffered request-body bytes for the sending stream (n <= 0 releases, unanswered).
 */
/** @typedef {{ _tag: "AcrH3__H3Stop", reply: Pid<AcrH3__H3Ack>, tag: bigint } | { _tag: "AcrH3__H3StopDeadline", reply: Pid<AcrH3__H3Ack>, tag: bigint, dlNs: bigint } | { _tag: "AcrH3__H3GoawaySeen", id: bigint } | { _tag: "AcrH3__H3PeerSettings", qcap: bigint, qblocked: bigint } | { _tag: "AcrH3__H3QpackEncBytes", data: string } | { _tag: "AcrH3__H3QpackDecBytes", data: string } | { _tag: "AcrH3__H3QpackEncReq", reply: Pid<AcrH3__H3Ack>, tag: bigint, sid: bigint, fields: readonly [string, string][] } | { _tag: "AcrH3__H3QpackDecReq", reply: Pid<AcrH3__H3Ack>, tag: bigint, sid: bigint, blk: string } | { _tag: "AcrH3__H3QpackCancel", sid: bigint } | { _tag: "AcrH3__H3QpackStats", reply: Pid<AcrH3__H3Ack>, tag: bigint } | { _tag: "AcrH3__H3Query", reply: Pid<AcrH3__H3Ack>, tag: bigint } | { _tag: "AcrH3__H3Polling", reply: Pid<AcrH3__H3Ack>, tag: bigint } | { _tag: "AcrH3__H3Claim", reply: Pid<AcrH3__H3Ack>, tag: bigint, ty: bigint } | { _tag: "AcrH3__H3Charge", reply: Pid<AcrH3__H3Ack>, tag: bigint, n: bigint } | { _tag: "AcrH3__H3WkDone", w: Pid<AcrH3__H3WkCmd>, sid: bigint, reuse: boolean }} AcrH3__H3Ctl */
/** @param {Pid<AcrH3__H3Ack>} reply @param {bigint} tag @returns {AcrH3__H3Ctl} */
function AcrH3__H3Stop(reply, tag) { return { _tag: "AcrH3__H3Stop", reply, tag }; }
/** @param {Pid<AcrH3__H3Ack>} reply @param {bigint} tag @param {bigint} dlNs @returns {AcrH3__H3Ctl} */
function AcrH3__H3StopDeadline(reply, tag, dlNs) { return { _tag: "AcrH3__H3StopDeadline", reply, tag, dlNs }; }
/** @param {bigint} id @returns {AcrH3__H3Ctl} */
function AcrH3__H3GoawaySeen(id) { return { _tag: "AcrH3__H3GoawaySeen", id }; }
/** @param {bigint} qcap @param {bigint} qblocked @returns {AcrH3__H3Ctl} */
function AcrH3__H3PeerSettings(qcap, qblocked) { return { _tag: "AcrH3__H3PeerSettings", qcap, qblocked }; }
/** @param {string} data @returns {AcrH3__H3Ctl} */
function AcrH3__H3QpackEncBytes(data) { return { _tag: "AcrH3__H3QpackEncBytes", data }; }
/** @param {string} data @returns {AcrH3__H3Ctl} */
function AcrH3__H3QpackDecBytes(data) { return { _tag: "AcrH3__H3QpackDecBytes", data }; }
/** @param {Pid<AcrH3__H3Ack>} reply @param {bigint} tag @param {bigint} sid @param {readonly [string, string][]} fields @returns {AcrH3__H3Ctl} */
function AcrH3__H3QpackEncReq(reply, tag, sid, fields) { return { _tag: "AcrH3__H3QpackEncReq", reply, tag, sid, fields }; }
/** @param {Pid<AcrH3__H3Ack>} reply @param {bigint} tag @param {bigint} sid @param {string} blk @returns {AcrH3__H3Ctl} */
function AcrH3__H3QpackDecReq(reply, tag, sid, blk) { return { _tag: "AcrH3__H3QpackDecReq", reply, tag, sid, blk }; }
/** @param {bigint} sid @returns {AcrH3__H3Ctl} */
function AcrH3__H3QpackCancel(sid) { return { _tag: "AcrH3__H3QpackCancel", sid }; }
/** @param {Pid<AcrH3__H3Ack>} reply @param {bigint} tag @returns {AcrH3__H3Ctl} */
function AcrH3__H3QpackStats(reply, tag) { return { _tag: "AcrH3__H3QpackStats", reply, tag }; }
/** @param {Pid<AcrH3__H3Ack>} reply @param {bigint} tag @returns {AcrH3__H3Ctl} */
function AcrH3__H3Query(reply, tag) { return { _tag: "AcrH3__H3Query", reply, tag }; }
/** @param {Pid<AcrH3__H3Ack>} reply @param {bigint} tag @returns {AcrH3__H3Ctl} */
function AcrH3__H3Polling(reply, tag) { return { _tag: "AcrH3__H3Polling", reply, tag }; }
/** @param {Pid<AcrH3__H3Ack>} reply @param {bigint} tag @param {bigint} ty @returns {AcrH3__H3Ctl} */
function AcrH3__H3Claim(reply, tag, ty) { return { _tag: "AcrH3__H3Claim", reply, tag, ty }; }
/** @param {Pid<AcrH3__H3Ack>} reply @param {bigint} tag @param {bigint} n @returns {AcrH3__H3Ctl} */
function AcrH3__H3Charge(reply, tag, n) { return { _tag: "AcrH3__H3Charge", reply, tag, n }; }
/** @param {Pid<AcrH3__H3WkCmd>} w @param {bigint} sid @param {boolean} reuse @returns {AcrH3__H3Ctl} */
function AcrH3__H3WkDone(w, sid, reuse) { return { _tag: "AcrH3__H3WkDone", w, sid, reuse }; }

/** Replies to H3Ctl RPCs. */
/** @typedef {{ _tag: "AcrH3__H3Ok", tag: bigint, v: bigint } | { _tag: "AcrH3__H3EncReply", tag: bigint, blk: string } | { _tag: "AcrH3__H3DecReply", tag: bigint, fields: (readonly [string, string][] | null), err: bigint } | { _tag: "AcrH3__H3Pair", tag: bigint, a: bigint, b: bigint }} AcrH3__H3Ack */
/** @param {bigint} tag @param {bigint} v @returns {AcrH3__H3Ack} */
function AcrH3__H3Ok(tag, v) { return { _tag: "AcrH3__H3Ok", tag, v }; }
/** @param {bigint} tag @param {string} blk @returns {AcrH3__H3Ack} */
function AcrH3__H3EncReply(tag, blk) { return { _tag: "AcrH3__H3EncReply", tag, blk }; }
/** @param {bigint} tag @param {(readonly [string, string][] | null)} fields @param {bigint} err @returns {AcrH3__H3Ack} */
function AcrH3__H3DecReply(tag, fields, err) { return { _tag: "AcrH3__H3DecReply", tag, fields, err }; }
/** @param {bigint} tag @param {bigint} a @param {bigint} b @returns {AcrH3__H3Ack} */
function AcrH3__H3Pair(tag, a, b) { return { _tag: "AcrH3__H3Pair", tag, a, b }; }

/** Running HTTP/3 server handle. */
class AcrH3__H3Server {
  constructor(lst, pid, port) {
    this.lst = lst;
    this.pid = pid;
    this.port = port;
    Object.freeze(this);
  }
}

/** Connected HTTP/3 client handle: QUIC connection, control stream id, helper actor, authority, and QPACK flag. */
class AcrH3__H3Client {
  constructor(conn, ctlSid, ctl, host, qpack) {
    this.conn = conn;
    this.ctlSid = ctlSid;
    this.ctl = ctl;
    this.host = host;
    this.qpack = qpack;
    Object.freeze(this);
  }
}

/** Our SETTINGS: QPACK table capacity & blocked stream cap, 64 KiB field sections, plus one grease pair. */
// local
/** @param {bigint} qcap @param {bigint} qblocked @returns {AcrH3__H3Frame} */
function acr_h3__ourSettings(qcap, qblocked) {
  return AcrH3__H3Settings([cons(1n, qcap), cons(7n, qblocked), cons(6n, 65536n), cons(64n, 7n)]);
}

/** Control stream preface: stream type 0x00, SETTINGS, then a reserved frame receivers must skip. */
// local
/** @param {bigint} qcap @param {bigint} qblocked @returns {string} */
function acr_h3__controlPreface(qcap, qblocked) {
  return (bytesByte(0n) + acr_h3__h3EncodeFrame(acr_h3__ourSettings(qcap, qblocked)) + acr_h3__h3EncodeFrame(AcrH3__H3Unknown(33n, "grease")));
}

/** Lowercase ASCII header names (RFC 9114 Section 4.2 requires lowercase field names). */
// local
/** @param {string} s @param {bigint} i @param {readonly string[]} acc @returns {string} */
function acr_h3__lowerLoop(s, i, acc) {
  if ((i >= al_len(s))) {
    return bytesConcat(reverse(acc));
  } else {
    const c = al_at(s, i);
    return acr_h3__lowerLoop(s, al_wrap((i + 1n)), cons(bytesByte((((c >= 65n) && (c <= 90n)) ? al_wrap((c + 32n)) : c)), acc));
  }
}

/** Lowercase every header name. */
// local
/** @param {readonly [string, string][]} hs @param {readonly [string, string][]} acc @returns {readonly [string, string][]} */
function acr_h3__lowerHeaders(hs, acc) {
  if ((hs === null)) {
    return reverse(acc);
  } else {
    return acr_h3__lowerHeaders(tail(hs), cons(cons(acr_h3__lowerLoop(head(head(hs)), 0n, null), tail(head(hs))), acc));
  }
}

/**
 * True for an RFC 9110 tchar that may appear in an HTTP/3 field name: lowercase letters, digits and
 * !#$%&'*+-.^_`|~ (uppercase is malformed in HTTP/3, RFC 9114 Section 4.2).
 */
// local
/** @param {bigint} c @returns {boolean} */
function acr_h3__tcharLower(c) {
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
/** @param {string} s @param {bigint} i @returns {boolean} */
function acr_h3__tokenLower(s, i) {
  if ((i >= al_len(s))) {
    return al_bool((i > 0n));
  } else if (al_truthy(acr_h3__tcharLower(al_at(s, i)))) {
    return acr_h3__tokenLower(s, al_wrap((i + 1n)));
  } else {
    return null;
  }
}

/** True for any RFC 9110 tchar byte (including uppercase letters, used to validate :method). */
// local
/** @param {bigint} c @returns {boolean} */
function acr_h3__tchar(c) {
  return (((c >= 65n) && (c <= 90n)) ? true : acr_h3__tcharLower(c));
}

/** True when s[i..] is non-empty and made only of RFC 9110 tchar bytes. */
// local
/** @param {string} s @param {bigint} i @returns {boolean} */
function acr_h3__tokenOk(s, i) {
  if ((i >= al_len(s))) {
    return al_bool((i > 0n));
  } else if (al_truthy(acr_h3__tchar(al_at(s, i)))) {
    return acr_h3__tokenOk(s, al_wrap((i + 1n)));
  } else {
    return null;
  }
}

/** True for an ASCII letter (A-Z or a-z). */
// local
/** @param {bigint} c @returns {boolean} */
function acr_h3__alphaP(c) {
  return ((al_bool((c >= 65n)) && al_bool((c <= 90n))) || (al_bool((c >= 97n)) && al_bool((c <= 122n))));
}

/** True when s[i..] matches RFC 3986 Section 3.1 scheme tail characters (ALPHA / DIGIT / "+" / "-" / "."). */
// local
/** @param {string} s @param {bigint} i @returns {boolean} */
function acr_h3__schemeTail(s, i) {
  if ((i >= al_len(s))) {
    return true;
  } else {
    const c = al_at(s, i);
    if ((al_truthy(acr_h3__alphaP(c)) ||
      ((c >= 48n) && (c <= 57n)) ||
      (c === 43n) ||
      (c === 45n) ||
      (c === 46n))) {
      return acr_h3__schemeTail(s, al_wrap((i + 1n)));
    } else {
      return null;
    }
  }
}

/** True when s is a valid RFC 3986 URI scheme. */
// local
/** @param {string} s @returns {boolean} */
function acr_h3__schemeOk(s) {
  return (
    (al_len(s) > 0n)
      ? (al_truthy(acr_h3__alphaP(al_at(s, 0n))) ? acr_h3__schemeTail(s, 1n) : null)
      : null
  );
}

/** True when s contains ASCII space or horizontal tab. */
// local
/** @param {string} s @returns {boolean} */
function acr_h3__hasWs(s) {
  return (al_bool((bytesFindByte(s, 0n, 32n) >= 0n)) || al_bool((bytesFindByte(s, 0n, 9n) >= 0n)));
}

/** True when s is a well-formed RFC 9114 Section 4.3.1 :authority or host value (non-empty host[:port]). */
// local
/** @param {string} s @returns {boolean} */
function acr_h3__authorityOk(s) {
  return ((al_len(s) > 0n) ? h1x.validHostValueP(s) : null);
}

/** True when validated authority a carries an explicit ":port" suffix (RFC 9114 Section 4.4 CONNECT). */
// local
/** @param {string} a @returns {boolean} */
function acr_h3__hasPortP(a) {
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
/** @param {string} n @returns {boolean} */
function acr_h3__nameOk(n) {
  if (al_truthy(acr_h3__pseudoP(n))) {
    return ((al_len(n) > 1n) ? acr_h3__tokenLower(al_sub(n, 1n, al_len(n)), 0n) : null);
  } else {
    return acr_h3__tokenLower(n, 0n);
  }
}

/** True for a byte allowed in a field value: HTAB, SP, VCHAR or obs-text (RFC 9110 Section 5.5). */
// local
/** @param {bigint} b @returns {boolean} */
function acr_h3__valueByte(b) {
  return (al_bool((b === 9n)) || ((al_bool((b >= 32n)) && al_bool((b <= 126n))) || al_bool((b >= 128n))));
}

/** True when s[i..] holds only field value bytes. */
// local
/** @param {string} s @param {bigint} i @returns {boolean} */
function acr_h3__valueBytes(s, i) {
  if ((i >= al_len(s))) {
    return true;
  } else if (al_truthy(acr_h3__valueByte(al_at(s, i)))) {
    return acr_h3__valueBytes(s, al_wrap((i + 1n)));
  } else {
    return null;
  }
}

/** True when b is SP or HTAB. */
// local
/** @param {bigint} b @returns {boolean} */
function acr_h3__owsByte(b) {
  return (al_bool((b === 32n)) || al_bool((b === 9n)));
}

/**
 * True when s is not a valid field-content sequence: a control byte (NUL, CR, LF and other CTLs, DEL)
 * or leading/trailing SP/HTAB makes the field malformed (RFC 9114 Sections 4.2 and 10.3).
 */
// local
/** @param {string} s @returns {boolean} */
function acr_h3__hasCtl(s) {
  return (
    (!(al_truthy(acr_h3__valueBytes(s, 0n))))
      ? true
      : (
        (al_len(s) > 0n)
          ? al_or(acr_h3__owsByte(al_at(s, 0n)), () => acr_h3__owsByte(al_at(s, al_wrap((al_len(s) - 1n)))))
          : null
      )
  );
}

/**
 * True when field names are lowercase RFC 9110 tokens, every value is valid field-content and every
 * pseudo-header precedes the regular fields.
 */
// local
/** @param {readonly [string, string][]} fs @param {boolean} seenRegular @returns {boolean} */
function acr_h3__fieldsValid(fs, seenRegular) {
  if ((fs === null)) {
    return true;
  } else {
    const n = head(head(fs));
    const pseudo = acr_h3__pseudoP(n);
    if (((!al_truthy(acr_h3__nameOk(n))) || al_truthy(acr_h3__hasCtl(tail(head(fs)))))) {
      return null;
    } else if ((al_truthy(pseudo) && al_truthy(seenRegular))) {
      return null;
    } else {
      return acr_h3__fieldsValid(tail(fs), (al_truthy(seenRegular) ? seenRegular : al_bool((!al_truthy(pseudo)))));
    }
  }
}

/** True for a pseudo-header field name (leading colon). */
// local
/** @param {string} n @returns {boolean} */
function acr_h3__pseudoP(n) {
  return (al_bool((al_len(n) > 0n)) && al_bool((al_at(n, 0n) === 58n)));
}

/**
 * True for connection-specific fields that make an HTTP/3 message malformed (RFC 9114 Section 4.2);
 * te is allowed only with the value "trailers".
 */
// local
/** @param {string} n @param {string} v @returns {boolean} */
function acr_h3__connSpecific(n, v) {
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
/** @param {readonly [string, string][]} fs @param {readonly string[]} allowed @param {readonly string[]} seen @returns {boolean} */
function acr_h3__fieldsAllowed(fs, allowed, seen) {
  if ((fs === null)) {
    return true;
  } else {
    const n = head(head(fs));
    if (al_truthy(acr_h3__connSpecific(n, tail(head(fs))))) {
      return null;
    } else if (al_equal(n, "te")) {
      if ((!(member("te", seen) === null))) {
        return null;
      } else {
        return acr_h3__fieldsAllowed(tail(fs), allowed, cons("te", seen));
      }
    } else if (al_truthy(acr_h3__pseudoP(n))) {
      if (((member(n, allowed) === null) || (!(member(n, seen) === null)))) {
        return null;
      } else {
        return acr_h3__fieldsAllowed(tail(fs), allowed, cons(n, seen));
      }
    } else {
      return acr_h3__fieldsAllowed(tail(fs), allowed, seen);
    }
  }
}

/** Number of fields named name. */
// local
/** @param {readonly [string, string][]} fs @param {string} name @param {bigint} acc @returns {bigint} */
function acr_h3__countField(fs, name, acc) {
  if ((fs === null)) {
    return acc;
  } else {
    return acr_h3__countField(tail(fs), name, (al_equal(head(head(fs)), name) ? al_wrap((acc + 1n)) : acc));
  }
}

/** True when :authority and host headers (when present) are valid and consistent (RFC 9114 Section 4.3.1). */
// local
/** @param {readonly [string, string][]} fs @returns {boolean} */
function acr_h3__hostAuthorityOk(fs) {
  const ac = acr_h3__countField(fs, ":authority", 0n);
  const hc = acr_h3__countField(fs, "host", 0n);
  const au = acr_h3__h3HeaderGet(fs, ":authority");
  const ho = acr_h3__h3HeaderGet(fs, "host");
  return (
    (hc <= 1n)
      ? (
        al_truthy(((ac === 0n) ? true : acr_h3__authorityOk(au)))
          ? (
            (hc === 0n)
              ? true
              : (
                al_truthy(acr_h3__authorityOk(ho))
                  ? (
                    al_bool((ac === 0n)) ||
                    al_equal(acr_h3__lowerLoop(au, 0n, null), acr_h3__lowerLoop(ho, 0n, null))
                  )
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
/** @param {string} m @param {string} sc @param {string} p @returns {boolean} */
function acr_h3__pathOk(m, sc, p) {
  const sl = acr_h3__lowerLoop(sc, 0n, null);
  return (
    al_bool((al_len(p) > 0n)) &&
    (
      al_bool((!al_truthy(acr_h3__hasWs(p)))) &&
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
/** @param {readonly [string, string][]} fs @returns {boolean} */
function acr_h3__requestFieldsOk(fs) {
  const m = acr_h3__h3HeaderGet(fs, ":method");
  const sc = acr_h3__h3HeaderGet(fs, ":scheme");
  const p = acr_h3__h3HeaderGet(fs, ":path");
  return (
    al_truthy(acr_h3__fieldsValid(fs, null))
      ? (
        al_truthy(acr_h3__fieldsAllowed(fs, [":method", ":scheme", ":authority", ":path"], null))
          ? (
            al_truthy(acr_h3__tokenOk(m, 0n))
              ? (
                al_truthy(acr_h3__hostAuthorityOk(fs))
                  ? (
                    al_equal(m, "CONNECT")
                      ? (
                        (acr_h3__countField(fs, ":scheme", 0n) === 0n)
                          ? (
                            (acr_h3__countField(fs, ":path", 0n) === 0n)
                              ? (
                                (acr_h3__countField(fs, ":authority", 0n) === 1n)
                                  ? acr_h3__hasPortP(acr_h3__h3HeaderGet(fs, ":authority"))
                                  : null
                              )
                              : null
                          )
                          : null
                      )
                      : (al_truthy(acr_h3__schemeOk(sc)) ? acr_h3__pathOk(m, sc, p) : null)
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
/** @param {readonly [string, string][]} fs @returns {boolean} */
function acr_h3__responseFieldsOk(fs) {
  return (
    al_truthy(acr_h3__fieldsValid(fs, null))
      ? (
        al_truthy(acr_h3__fieldsAllowed(fs, [":status"], null))
          ? al_bool((acr_h3__countField(fs, ":status", 0n) === 1n))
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
/** @param {(readonly [string, string][] | null)} fs @returns {boolean} */
function acr_h3__trailersFieldsOk(fs) {
  return (
    (!(fs === null))
      ? (
        al_truthy(acr_h3__fieldsValid(fs, null))
          ? (
            al_truthy(acr_h3__fieldsAllowed(fs, null, null))
              ? (
                al_bool((acr_h3__countField(fs, "content-length", 0n) === 0n)) &&
                (
                  al_bool((acr_h3__countField(fs, "host", 0n) === 0n)) &&
                  al_bool((acr_h3__countField(fs, "te", 0n) === 0n))
                )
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
/** @param {readonly [string, string][]} fs @param {readonly [string, string][]} acc @returns {readonly [string, string][]} */
function acr_h3__regularFields(fs, acc) {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    return acr_h3__regularFields(tail(fs), (al_truthy(acr_h3__pseudoP(head(head(fs)))) ? acc : cons(head(fs), acc)));
  }
}

/** Split DATA bodies into frames of at most 16 KiB (zero-copy fast path for <= 16 KiB). */
// local
/** @param {string} body @param {bigint} off @param {readonly AcrH3__H3Frame[]} acc @returns {readonly AcrH3__H3Frame[]} */
function acr_h3__dataFrames(body, off, acc) {
  if (((off === 0n) && (al_len(body) === 0n))) {
    return null;
  } else if (((off === 0n) && (al_len(body) <= 16384n))) {
    return [AcrH3__H3Data(body)];
  } else if ((off >= al_len(body))) {
    return reverse(acc);
  } else {
    const e = ((al_wrap((off + 16384n)) < al_len(body)) ? al_wrap((off + 16384n)) : al_len(body));
    return acr_h3__dataFrames(body, e, cons(AcrH3__H3Data(al_sub(body, off, e)), acc));
  }
}

/** Parse a decimal string of 1..18 digits, or -1. */
// local
/** @param {string} s @param {bigint} i @param {bigint} acc @returns {bigint} */
function acr_h3__parseDec(s, i, acc) {
  if (((al_len(s) === 0n) || (al_len(s) > 18n))) {
    return -1n;
  } else if ((i >= al_len(s))) {
    return acc;
  } else if (((al_at(s, i) >= 48n) && (al_at(s, i) <= 57n))) {
    return acr_h3__parseDec(s, al_wrap((i + 1n)), al_wrap((al_wrap((acc * 10n)) + al_wrap((al_at(s, i) - 48n)))));
  } else {
    return -1n;
  }
}

/**
 * True when content-length appears at most once with a decimal value that (when check) equals the
 * received body length; duplicate, empty or non-numeric values are malformed.
 */
// local
/** @param {readonly [string, string][]} fields @param {bigint} n @param {boolean} check @returns {boolean} */
function acr_h3__lengthOk(fields, n, check) {
  const k = acr_h3__countField(fields, "content-length", 0n);
  if ((k === 0n)) {
    return true;
  } else if ((k > 1n)) {
    return null;
  } else {
    const v = acr_h3__parseDec(acr_h3__h3HeaderGet(fields, "content-length"), 0n, 0n);
    return (al_bool((v >= 0n)) && (al_bool((!al_truthy(check))) || al_bool((v === n))));
  }
}

/** Parse a three-digit :status value in 100..599, or -1. */
// local
/** @param {string} s @returns {bigint} */
function acr_h3__parseStatus(s) {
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
class AcrH3__H3Parsed {
  constructor(code, fields, status, body) {
    this.code = code;
    this.fields = fields;
    this.status = status;
    this.body = body;
    Object.freeze(this);
  }
}

/** Bound work on frames that make no progress on headers or body bytes. */
// local
/** @returns {bigint} */
function acr_h3__ignorableFrameLimit() {
  return 8192n;
}

/** Maximum interim 1xx HEADERS frames accepted on one response stream (matches HTTP/1.1). */
// local
/** @returns {bigint} */
function acr_h3__interimLimit() {
  return 8n;
}

/** Charge empty DATA and extensions only, after checking for forbidden frame types. */
// local
/** @param {bigint} ft @param {bigint} n @returns {boolean} */
function acr_h3__ignorableFrame(ft, n) {
  if ((ft === 0n)) {
    return al_bool((n === 0n));
  } else {
    return al_bool((!(ft === 1n)));
  }
}

/** Connection-level error for a prohibited type or truncated frame header/payload. */
// local
/** @param {bigint} ft @param {boolean} valid @param {boolean} response @returns {bigint} */
function acr_h3__messageFrameError(ft, valid, response) {
  if ((ft === 5n)) {
    if (al_truthy(response)) {
      return 264n;
    } else {
      return 261n;
    }
  } else if (al_truthy(acr_h3__reqForbidden(ft))) {
    return 261n;
  } else if ((!al_truthy(valid))) {
    return 262n;
  } else {
    return 0n;
  }
}

/** Verify initial headers. A valid interim response has status 1 until final headers arrive. */
// local
/** @param {readonly [string, string][]} fs @param {boolean} response @returns {bigint} */
function acr_h3__messageStatus(fs, response) {
  if ((fs === null)) {
    return -1n;
  } else if ((!al_truthy(response))) {
    if (al_truthy(acr_h3__requestFieldsOk(fs))) {
      return 0n;
    } else {
      return -1n;
    }
  } else if ((!al_truthy(acr_h3__responseFieldsOk(fs)))) {
    return -1n;
  } else {
    const st = acr_h3__parseStatus(acr_h3__h3HeaderGet(fs, ":status"));
    if (((st < 0n) || (st === 101n))) {
      return -1n;
    } else if ((st >= 200n)) {
      return st;
    } else if (((acr_h3__countField(fs, "content-length", 0n) > 0n) ||
      (acr_h3__countField(fs, "transfer-encoding", 0n) > 0n))) {
      return -1n;
    } else {
      return 1n;
    }
  }
}

/** Static QPACK field-section decoder adapter returning (fields . timed-out). */
// local
/** @param {string} blk @returns {[(readonly [string, string][] | null), boolean]} */
function acr_h3__decodeStatic(blk) {
  return cons(acr_h3__qpackDecodeFieldSection(blk), null);
}

/**
 * Assemble DATA in an affine, growing buffer, with no per-frame slices or retained list cells.
 * Negative status (-1 malformed, -2 QPACK timeout) still checks frame envelopes but stops collecting payloads.
 */
// local
/** @param {string} wire @param {bigint} off @param {bigint} left @param {bigint} interim @param {boolean} response @param {((a0: string) => [(readonly [string, string][] | null), boolean])} decode @param {readonly [string, string][]} fs @param {bigint} st @param {Strbuf} body @param {boolean} trailers @caps !e @unique body: !strbuf @returns {AcrH3__H3Parsed} */
function acr_h3__messageLoop(wire, off, left, interim, response, decode, fs, st, body, trailers) {
  if ((off === al_len(wire))) {
    return acr_h3__makeH3parsed(((st === -2n) ? -1n : 0n), fs, st, ((st < 0n) ? "" : strbufToStr(body)));
  } else {
    const size = al_len(wire);
    const typeOk = qw.vlqOk(wire, off, size);
    const ft = (al_truthy(typeOk) ? qw.vlqAt(wire, off) : -1n);
    const lo = (al_truthy(typeOk) ? al_wrap((off + qw.vlqSizeAt(wire, off))) : off);
    const lenOk = (al_truthy(typeOk) ? qw.vlqOk(wire, lo, size) : null);
    const p = (al_truthy(lenOk) ? al_wrap((lo + qw.vlqSizeAt(wire, lo))) : off);
    const n = (al_truthy(lenOk) ? qw.vlqAt(wire, lo) : 0n);
    const rem = (al_truthy(acr_h3__ignorableFrame(ft, n)) ? al_wrap((left - 1n)) : left);
    const err = acr_h3__messageFrameError(ft, (al_truthy(lenOk) ? al_bool((n <= al_wrap((size - p)))) : null), response);
    const end = ((err === 0n) ? al_wrap((p + n)) : p);
    if ((err > 0n)) {
      return acr_h3__makeH3parsed(err, null, -1n, "");
    } else if ((rem < 0n)) {
      return acr_h3__makeH3parsed(0n, null, -1n, "");
    } else if ((st < 0n)) {
      return acr_h3__messageLoop(wire, end, rem, interim, response, decode, null, st, body, null);
    } else if ((ft === 0n)) {
      if (((fs === null) || al_truthy(trailers))) {
        return acr_h3__messageLoop(wire, end, rem, interim, response, decode, null, -1n, body, null);
      } else if ((n === 0n)) {
        return acr_h3__messageLoop(wire, end, rem, interim, response, decode, fs, st, body, null);
      } else {
        return acr_h3__messageLoop(wire, end, rem, interim, response, decode, fs, st, strbufPushSliceBang(body, wire, p, end), null);
      }
    } else if ((ft === 1n)) {
      if ((fs === null)) {
        const dec = decode(al_sub(wire, p, end));
        const fields = head(dec);
        const status = (al_truthy(tail(dec)) ? -2n : acr_h3__messageStatus(fields, response));
        if (((status === 1n) && (interim >= acr_h3__interimLimit()))) {
          return acr_h3__makeH3parsed(0n, null, -1n, "");
        } else {
          return acr_h3__messageLoop(wire, end, rem, ((status === 1n) ? al_wrap((interim + 1n)) : interim), response, decode, (((status < 0n) || (status === 1n)) ? null : fields), status, body, null);
        }
      } else if ((!al_truthy(trailers))) {
        const dec = decode(al_sub(wire, p, end));
        if (al_truthy(tail(dec))) {
          return acr_h3__messageLoop(wire, end, rem, interim, response, decode, null, -2n, body, null);
        } else if (al_truthy(acr_h3__trailersFieldsOk(head(dec)))) {
          return acr_h3__messageLoop(wire, end, rem, interim, response, decode, fs, st, body, true);
        } else {
          return acr_h3__messageLoop(wire, end, rem, interim, response, decode, null, -1n, body, null);
        }
      } else {
        return acr_h3__messageLoop(wire, end, rem, interim, response, decode, null, -1n, body, null);
      }
    } else {
      return acr_h3__messageLoop(wire, end, rem, interim, response, decode, fs, st, body, trailers);
    }
  }
}

/** Build a validated request, checking content-length against the assembled DATA. */
// local
/** @param {AcrH3__H3Parsed} p @returns {(AcrH3__H3Request | null)} */
function acr_h3__parsedRequest(p) {
  const fs = acr_h3__h3parsedFields(p);
  const body = acr_h3__h3parsedBody(p);
  if (((fs === null) || (!(al_truthy(acr_h3__lengthOk(fs, al_len(body), true)))))) {
    return null;
  } else {
    return acr_h3__makeH3request(
      acr_h3__h3HeaderGet(fs, ":method"),
      acr_h3__h3HeaderGet(fs, ":path"),
      acr_h3__h3HeaderGet(fs, ":authority"),
      acr_h3__regularFields(fs, null),
      body
    );
  }
}

/** Build a final response; HEAD, 204 and 304 forbid content independently of content-length. */
// local
/** @param {AcrH3__H3Parsed} p @param {boolean} head_2 @returns {(AcrH3__H3Response | null)} */
function acr_h3__parsedResponse(p, head_2) {
  const fs = acr_h3__h3parsedFields(p);
  const body = acr_h3__h3parsedBody(p);
  const st = acr_h3__h3parsedStatus(p);
  const noContent = (al_truthy(head_2) ? head_2 : (al_bool((st === 204n)) || al_bool((st === 304n))));
  if (((fs === null) ||
    (al_truthy(noContent) && (al_len(body) > 0n)) ||
    (!(al_truthy(acr_h3__lengthOk(fs, al_len(body), al_bool((!al_truthy(noContent))))))))) {
    return null;
  } else {
    return acr_h3__makeH3response(st, acr_h3__regularFields(fs, null), body);
  }
}

/** Parse a complete request with static QPACK, or nil on malformed or excessive framing. */
/** @param {string} wire @returns {(AcrH3__H3Request | null)} */
function acr_h3__h3ParseRequest(wire) {
  return acr_h3__parsedRequest(acr_h3__messageLoop(wire, 0n, acr_h3__ignorableFrameLimit(), 0n, null, acr_h3__decodeStatic, null, 0n, strbufNew(0n), null));
}

/** Parse a complete response with static QPACK, skipping valid interim responses. */
/** @param {string} wire @param {boolean} head_2 @returns {(AcrH3__H3Response | null)} */
function acr_h3__h3ParseResponse(wire, head_2) {
  return acr_h3__parsedResponse(acr_h3__messageLoop(wire, 0n, acr_h3__ignorableFrameLimit(), 0n, true, acr_h3__decodeStatic, null, 0n, strbufNew(0n), null), head_2);
}

/** Parse a complete response with a caller-provided QPACK decoder for both headers and trailers. */
/** @param {string} wire @param {boolean} head_2 @param {((a0: string) => (readonly [string, string][] | null))} decode @caps !e @returns {(AcrH3__H3Response | null)} */
function acr_h3__h3ParseResponseWith(wire, head_2, decode) {
  return acr_h3__parsedResponse(acr_h3__messageLoop(wire, 0n, acr_h3__ignorableFrameLimit(), 0n, true, ((blk) => {
    return cons(decode(blk), null);
  }), null, 0n, strbufNew(0n), null), head_2);
}

/**
 * Drop pseudo-headers, content-length, connection-specific, and invalid/CTL-bearing fields so
 * the library-generated message stays well formed and immune to header injection.
 */
// local
/** @param {readonly [string, string][]} hs @param {readonly [string, string][]} acc @returns {readonly [string, string][]} */
function acr_h3__userHeaders(hs, acc) {
  if ((hs === null)) {
    return reverse(acc);
  } else {
    const n = head(head(hs));
    const v = tail(head(hs));
    return acr_h3__userHeaders(tail(hs), (
      (al_truthy(acr_h3__pseudoP(n)) ||
        (!al_truthy(acr_h3__nameOk(n))) ||
        al_truthy(acr_h3__hasCtl(v)) ||
        al_equal(n, "content-length") ||
        al_equal(n, "te") ||
        al_truthy(acr_h3__connSpecific(n, v)))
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
/** @param {AcrH3__H3Response} r @param {boolean} head_2 @returns {readonly [string, string][]} */
function acr_h3__responseFields(r, head_2) {
  const body = acr_h3__h3responseBody(r);
  const st = acr_h3__h3responseStatus(r);
  const bare = (al_bool((st === 204n)) || al_bool((st === 304n)));
  const uhs = acr_h3__h3responseHeaders(r);
  const hcl = (
    al_truthy(head_2)
      ? acr_h3__parseDec(acr_h3__h3HeaderGet(acr_h3__lowerHeaders(uhs, null), "content-length"), 0n, 0n)
      : -1n
  );
  const cl = (al_truthy(bare) ? null : ((hcl >= 0n) ? [cons("content-length", al_str(hcl))] : ((al_truthy(head_2) && (al_len(body) === 0n)) ? null : [cons("content-length", al_str(al_len(body)))])));
  if ((uhs === null)) {
    return cons(cons(":status", al_str(st)), cl);
  } else {
    return append(
      [cons(":status", al_str(st))],
      acr_h3__userHeaders(acr_h3__lowerHeaders(uhs, null), null),
      cl
    );
  }
}

/** Wire form of a response using a pre-encoded QPACK header block blk. */
// local
/** @param {AcrH3__H3Response} r @param {boolean} head_2 @param {string} blk @returns {string} */
function acr_h3__responseWireBlk(r, head_2, blk) {
  const st = acr_h3__h3responseStatus(r);
  return acr_h3__h3EncodeFrames(cons(
    AcrH3__H3Headers(blk),
    (
      (al_truthy(head_2) || (st === 204n) || (st === 304n))
        ? null
        : acr_h3__dataFrames(acr_h3__h3responseBody(r), 0n, null)
    )
  ));
}

/** Wire form of a response using static-only QPACK encoding. */
// local
/** @param {AcrH3__H3Response} r @param {boolean} head_2 @returns {string} */
function acr_h3__responseWire(r, head_2) {
  return acr_h3__responseWireBlk(r, head_2, acr_h3__qpackEncodeFieldSection(acr_h3__responseFields(r, head_2)));
}

/**
 * H3 connection error for the first frame that may not appear on a request stream (RFC 9114 Sections
 * 7.1, 7.2): HTTP/2-only types (0x02, 0x06, 0x08, 0x09) and control-only frames (CANCEL_PUSH,
 * SETTINGS, GOAWAY, MAX_PUSH_ID) are H3_FRAME_UNEXPECTED (261), as is a client's PUSH_PROMISE; a
 * server's PUSH_PROMISE is H3_ID_ERROR (264) since push is never enabled, and a frame truncated by the
 * end of the stream is H3_FRAME_ERROR (262). Budget exhaustion is stream-local, so returns 0.
 */
// local
/** @param {string} s @param {bigint} off @param {boolean} fromServer @param {bigint} left @returns {bigint} */
function acr_h3__requestFrameCode(s, off, fromServer, left) {
  if ((off === al_len(s))) {
    return 0n;
  } else {
    return acr_h3__withVlqPair(t1(l1), s, off, (() => {
      const ft = ((t1 === null) ? -1n : head(t1));
      const err = acr_h3__messageFrameError(ft, (al_bool((!(l1 === null))) && al_bool((head(l1) <= al_wrap((al_len(s) - tail(l1)))))), fromServer);
      if (((err > 0n) || (l1 === null))) {
        return err;
      } else if ((!(al_truthy(acr_h3__ignorableFrame(ft, head(l1)))))) {
        return acr_h3__requestFrameCode(s, al_wrap((tail(l1) + head(l1))), fromServer, left);
      } else if ((left === 0n)) {
        return 0n;
      } else {
        return acr_h3__requestFrameCode(s, al_wrap((tail(l1) + head(l1))), fromServer, al_wrap((left - 1n)));
      }
    })());
  }
}

/**
 * Frame types never allowed on a request stream (RFC 9114 Section 7.2): reserved HTTP/2 types, SETTINGS,
 * PUSH_PROMISE, GOAWAY and MAX_PUSH_ID.
 */
// local
/** @param {bigint} ft @returns {boolean} */
function acr_h3__reqForbidden(ft) {
  return ((al_bool((ft >= 2n)) && al_bool((ft <= 9n))) || al_bool((ft === 13n)));
}

/** Test hook: the H3 connection error for a complete request (from-server nil) or response stream, or 0. */
/** @param {string} wire @param {boolean} fromServer @returns {bigint} */
function acr_h3__h3RequestFrameCheck(wire, fromServer) {
  return acr_h3__requestFrameCode(wire, 0n, fromServer, acr_h3__ignorableFrameLimit());
}

/**
 * Incremental response scan for the wire/body caps. Negative ft marks start (-1), a framing error (-2),
 * or an exhausted frame budget (-3). hb holds a split header; left counts ignorable frame slots; hdrs
 * counts HEADERS frames and phase tracks DATA/trailers (0 before DATA, 1 after DATA, 2 after trailers).
 */
class AcrH3__H3Scan {
  constructor(ft, rem, data, hb, left, hdrs, phase) {
    this.ft = ft;
    this.rem = rem;
    this.data = data;
    this.hb = hb;
    this.left = left;
    this.hdrs = hdrs;
    this.phase = phase;
    Object.freeze(this);
  }
}

/** Advance the response byte counter without per-frame allocations. Only a split header needs copying. */
// local
/** @param {string} s @param {bigint} i @param {bigint} ft @param {bigint} rem @param {bigint} n @param {string} hb @param {bigint} left @param {bigint} hdrs @param {bigint} phase @returns {AcrH3__H3Scan} */
function acr_h3__scanChunkLoop(s, i, ft, rem, n, hb, left, hdrs, phase) {
  if (((i >= al_len(s)) || (ft <= -2n))) {
    return acr_h3__makeH3scan(ft, rem, n, hb, left, hdrs, phase);
  } else if ((rem > 0n)) {
    const k = ((rem < al_wrap((al_len(s) - i))) ? rem : al_wrap((al_len(s) - i)));
    return acr_h3__scanChunkLoop(s, al_wrap((i + k)), ft, al_wrap((rem - k)), ((ft === 0n) ? al_wrap((n + k)) : n), "", left, hdrs, phase);
  } else {
    const carry = al_len(hb);
    const start = ((carry === 0n) ? i : 0n);
    const end = ((al_wrap((i + 16n)) < al_len(s)) ? al_wrap((i + 16n)) : al_len(s));
    const b = ((carry === 0n) ? s : (hb + al_sub(s, i, end)));
    const typeOk = qw.vlqOk(b, start, al_len(b));
    const ty = (al_truthy(typeOk) ? qw.vlqAt(b, start) : -1n);
    const lo = (al_truthy(typeOk) ? al_wrap((start + qw.vlqSizeAt(b, start))) : start);
    const lenOk = (al_truthy(typeOk) ? qw.vlqOk(b, lo, al_len(b)) : null);
    if ((al_truthy(acr_h3__reqForbidden(ty)) ||
      ((!al_truthy(lenOk)) && (al_wrap((al_len(b) - lo)) >= 8n)))) {
      return acr_h3__makeH3scan(-2n, 0n, n, "", left, hdrs, phase);
    } else if (al_truthy(lenOk)) {
      const next = al_wrap((lo + qw.vlqSizeAt(b, lo)));
      const size = qw.vlqAt(b, lo);
      const slots = (al_truthy(acr_h3__ignorableFrame(ty, size)) ? al_wrap((left - 1n)) : left);
      const hdrOver = ((ty === 1n) ? ((phase === 0n) ? al_bool((hdrs >= al_wrap((acr_h3__interimLimit() + 2n)))) : ((phase === 1n) ? null : true)) : (((ty === 0n) && (phase === 0n)) ? al_bool((hdrs > al_wrap((acr_h3__interimLimit() + 1n)))) : null));
      const nhdrs = ((ty === 1n) ? al_wrap((hdrs + 1n)) : hdrs);
      const nphase = (((ty === 1n) && (phase === 1n)) ? 2n : (((ty === 0n) && (phase === 0n) && (hdrs > 0n)) ? 1n : phase));
      if (((slots < 0n) || al_truthy(hdrOver))) {
        return acr_h3__makeH3scan(-3n, 0n, n, "", 0n, nhdrs, nphase);
      } else {
        return acr_h3__scanChunkLoop(s, ((carry === 0n) ? next : al_wrap((i + al_wrap((next - carry))))), ty, size, n, "", slots, nhdrs, nphase);
      }
    } else {
      return acr_h3__makeH3scan(ft, 0n, n, (hb + al_sub(s, i, al_len(s))), left, hdrs, phase);
    }
  }
}

/** Count DATA while receiving, so over-cap responses can be refused before FIN. */
// local
/** @param {AcrH3__H3Scan} sc @param {string} s @param {bigint} i @returns {AcrH3__H3Scan} */
function acr_h3__scanChunk(sc, s, i) {
  return acr_h3__scanChunkLoop(s, i, acr_h3__h3scanFt(sc), acr_h3__h3scanRem(sc), acr_h3__h3scanData(sc), acr_h3__h3scanHb(sc), acr_h3__h3scanLeft(sc), acr_h3__h3scanHdrs(sc), acr_h3__h3scanPhase(sc));
}

/** Test hook: DATA bytes counted across chunks, -1 for a bad header, or -2 for frame-budget exhaustion. */
/** @param {readonly string[]} chunks @returns {bigint} */
function acr_h3__h3ScanDataBytes(chunks) {
  const sc = acr_h3__scanAll(acr_h3__makeH3scan(-1n, 0n, 0n, "", acr_h3__ignorableFrameLimit(), 0n, 0n), chunks);
  const ft = acr_h3__h3scanFt(sc);
  if ((ft === -3n)) {
    return -2n;
  } else if ((ft === -2n)) {
    return -1n;
  } else {
    return acr_h3__h3scanData(sc);
  }
}

/** Scan every chunk in order. */
// local
/** @param {AcrH3__H3Scan} sc @param {readonly string[]} cs @returns {AcrH3__H3Scan} */
function acr_h3__scanAll(sc, cs) {
  if ((cs === null)) {
    return sc;
  } else {
    return acr_h3__scanAll(acr_h3__scanChunk(sc, head(cs), 0n), tail(cs));
  }
}

/**
 * Scan a response stream as chunks arrive. Pass FIN or bad framing to the final parser but report the
 * ignorable-frame budget, byte caps (64 MiB raw or cap + 128 KiB) and deadline separately.
 */
// local
/** @param {q.Quicconn} c @param {bigint} sid @param {readonly string[]} acc @param {bigint} total @param {AcrH3__H3Scan} sc @param {boolean} fin @param {bigint} cap @param {bigint} deadline @caps (!io !actors) @returns {[string, string]} */
function acr_h3__readResponse(c, sid, acc, total, sc, fin, cap, deadline) {
  const left = al_wrap(al_div(al_wrap((deadline - sysTimeNs())), 1000000n));
  const raw = (((cap >= 0n) && (cap < al_wrap((67108864n - 131072n)))) ? al_wrap((cap + 131072n)) : 67108864n);
  if ((acr_h3__h3scanFt(sc) === -3n)) {
    return cons(sym("frame-budget"), "");
  } else if (((!(acr_h3__h3scanFt(sc) === -2n)) &&
    ((total > raw) || ((cap >= 0n) && (acr_h3__h3scanData(sc) > cap))))) {
    return cons(sym("too-large"), "");
  } else if ((al_truthy(fin) || (acr_h3__h3scanFt(sc) === -2n))) {
    return cons(sym("ok"), ((tail(acc) === null) ? head(acc) : bytesConcat(reverse(acc))));
  } else if ((left <= 0n)) {
    return cons(sym("timeout"), "");
  } else {
    const r = q.quicStreamRecv(c, sid, ((left < 5000n) ? left : 5000n));
    if ((r === null)) {
      return cons(sym("transport"), "");
    } else {
      return acr_h3__readResponse(c, sid, cons(head(r), acc), al_wrap((total + al_len(head(r)))), acr_h3__scanChunk(sc, head(r), 0n), tail(r), cap, deadline);
    }
  }
}

/** Abort only this stream, then drain for up to 10 s to return connection credit and collect the stream state. */
// local
/** @param {q.Quicconn} c @param {bigint} sid @param {bigint} code @caps (!io !actors) @returns {boolean} */
function acr_h3__cancelStream(c, sid, code) {
  q.quicStreamAbort(c, sid, code);
  spawn(
    (() => {
      return acr_h3__drainUntil(c, sid, al_wrap((sysTimeNs() + 10000000000n)));
    }),
    null
  );
  return true;
}

/** Look up setting identifier k in decoded SETTINGS pairs, returning defval when absent. */
// local
/** @param {readonly [bigint, bigint][]} ps @param {bigint} k @param {bigint} defval @returns {bigint} */
function acr_h3__settingVal(ps, k, defval) {
  if ((ps === null)) {
    return defval;
  } else if ((head(head(ps)) === k)) {
    return tail(head(ps));
  } else {
    return acr_h3__settingVal(tail(ps), k, defval);
  }
}

/**
 * Outcome of examining a frame at off in a control stream buffer: code 0 means more data is needed, 1
 * means one frame was consumed (next offset, GOAWAY id or -1, SETTINGS flag, peer QPACK cap & blocked),
 * and any code >= 256 is the H3 error to close the connection with.
 */
class AcrH3__H3CtlStep {
  constructor(code, next, goaway, settings, qcap, qblk) {
    this.code = code;
    this.next = next;
    this.goaway = goaway;
    this.settings = settings;
    this.qcap = qcap;
    this.qblk = qblk;
    Object.freeze(this);
  }
}

/** Largest control stream buffer kept while waiting for a frame to complete (64 KiB). */
// local
/** @returns {bigint} */
function acr_h3__ctlBufMax() {
  return 65536n;
}

/**
 * H3 error for a complete control frame at off that failed to decode: malformed SETTINGS is
 * H3_SETTINGS_ERROR, other malformed known frames H3_FRAME_ERROR and reserved HTTP/2 or
 * PUSH_PROMISE types H3_FRAME_UNEXPECTED, all preceded by the SETTINGS-first rule.
 */
// local
/** @param {string} buf @param {bigint} off @param {boolean} got @returns {bigint} */
function acr_h3__badCtlCode(buf, off, got) {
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
/** @param {string} buf @param {bigint} off @returns {bigint} */
function acr_h3__declaredLen(buf, off) {
  return acr_h3__withVlqPair(t1(l1), buf, off, ((l1 === null) ? -1n : head(l1)));
}

/** Apply the control stream rules (RFC 9114 Sections 5.2, 6.2.1, 7.2, 9) to the frame at off in buf. */
// local
/** @param {string} buf @param {bigint} off @param {boolean} got @param {boolean} client @param {bigint} last @returns {AcrH3__H3CtlStep} */
function acr_h3__controlNext(buf, off, got, client, last) {
  const st = acr_h3__frameStatus(buf, off);
  if ((st < 0n)) {
    return acr_h3__makeH3ctlstep(262n, 0n, -1n, null, 0n, 0n);
  } else if ((acr_h3__declaredLen(buf, off) > acr_h3__ctlBufMax())) {
    return acr_h3__makeH3ctlstep(263n, 0n, -1n, null, 0n, 0n);
  } else if ((st === 0n)) {
    if ((al_wrap((al_len(buf) - off)) > al_wrap((acr_h3__ctlBufMax() + 16n)))) {
      return acr_h3__makeH3ctlstep(263n, 0n, -1n, null, 0n, 0n);
    } else {
      return acr_h3__makeH3ctlstep(0n, 0n, -1n, null, 0n, 0n);
    }
  } else {
    const r = acr_h3__frameAt(buf, off);
    if ((r === null)) {
      return acr_h3__makeH3ctlstep(acr_h3__badCtlCode(buf, off, got), 0n, -1n, null, 0n, 0n);
    } else {
      const nx = tail(r);
      const __xar_m = head(r);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH3__H3Settings")) {
        const ps = __xar_m.pairs;
        if (al_truthy(got)) {
          return acr_h3__makeH3ctlstep(261n, 0n, -1n, null, 0n, 0n);
        } else {
          return acr_h3__makeH3ctlstep(
            1n,
            nx,
            -1n,
            true,
            acr_h3__settingVal(ps, 1n, 0n),
            acr_h3__settingVal(ps, 7n, 0n)
          );
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH3__H3Goaway")) {
        const id = __xar_m.id;
        if ((!al_truthy(got))) {
          return acr_h3__makeH3ctlstep(266n, 0n, -1n, null, 0n, 0n);
        } else if (((al_truthy(client) && (!((id & 3n) === 0n))) || ((last >= 0n) && (id > last)))) {
          return acr_h3__makeH3ctlstep(264n, 0n, -1n, null, 0n, 0n);
        } else {
          return acr_h3__makeH3ctlstep(1n, nx, id, null, 0n, 0n);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH3__H3Unknown")) {
        if (al_truthy(got)) {
          return acr_h3__makeH3ctlstep(1n, nx, -1n, null, 0n, 0n);
        } else {
          return acr_h3__makeH3ctlstep(266n, 0n, -1n, null, 0n, 0n);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH3__H3MaxPushId")) {
        if ((!al_truthy(got))) {
          return acr_h3__makeH3ctlstep(266n, 0n, -1n, null, 0n, 0n);
        } else if (al_truthy(client)) {
          return acr_h3__makeH3ctlstep(261n, 0n, -1n, null, 0n, 0n);
        } else {
          return acr_h3__makeH3ctlstep(1n, nx, -1n, null, 0n, 0n);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH3__H3CancelPush")) {
        if (al_truthy(got)) {
          return acr_h3__makeH3ctlstep(1n, nx, -1n, null, 0n, 0n);
        } else {
          return acr_h3__makeH3ctlstep(266n, 0n, -1n, null, 0n, 0n);
        }
      }
      return acr_h3__makeH3ctlstep((al_truthy(got) ? 261n : 266n), 0n, -1n, null, 0n, 0n);
    }
  }
}

/** Fold control-next over buf by offset (zero per-frame copies), returning the first H3 error code or 0. */
// local
/** @param {string} buf @param {bigint} off @param {boolean} got @param {boolean} client @param {bigint} last @returns {bigint} */
function acr_h3__ctlCheck(buf, off, got, client, last) {
  const s = acr_h3__controlNext(buf, off, got, client, last);
  if ((acr_h3__h3ctlstepCode(s) === 1n)) {
    return acr_h3__ctlCheck(buf, acr_h3__h3ctlstepNext(s), (al_truthy(got) ? got : acr_h3__h3ctlstepSettings(s)), client, ((acr_h3__h3ctlstepGoaway(s) >= 0n) ? acr_h3__h3ctlstepGoaway(s) : last));
  } else {
    return acr_h3__h3ctlstepCode(s);
  }
}

/**
 * Test hook: run the control stream rules a server applies to a client's control stream bytes
 * (after the stream type); returns the H3 error code the connection would close with, or 0.
 */
/** @param {string} buf @returns {bigint} */
function acr_h3__h3ControlCheck(buf) {
  return acr_h3__ctlCheck(buf, 0n, null, null, -1n);
}

/** Test hook: the control stream rules a client applies to a server's control stream bytes. */
/** @param {string} buf @returns {bigint} */
function acr_h3__h3ControlCheckClient(buf) {
  return acr_h3__ctlCheck(buf, 0n, null, true, -1n);
}

/**
 * H3 error for a new peer unidirectional stream of type ty given the critical types already seen:
 * push streams and duplicate control/QPACK streams are H3_STREAM_CREATION_ERROR (259), else 0.
 */
/** @param {readonly bigint[]} claimed @param {bigint} ty @returns {bigint} */
function acr_h3__h3UniCheck(claimed, ty) {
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
/** @param {q.Quicconn} c @caps (!io !actors) @returns {boolean} */
function acr_h3__connOpen(c) {
  const st = q.quicStats(c);
  return (al_bool((!(st === null))) && al_bool((q.quicstatsState(st) < 2n)));
}

/** A critical stream ended: close with H3_CLOSED_CRITICAL_STREAM unless the connection is already closing. */
// local
/** @param {q.Quicconn} c @caps (!io !actors) @returns {string} */
function acr_h3__criticalClosed(c) {
  if (al_truthy(acr_h3__connOpen(c))) {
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
/** @param {string} buf @returns {bigint} */
function acr_h3__ctlFrameNeed(buf) {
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
          if ((plen > acr_h3__ctlBufMax())) {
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
/** @param {q.Quicconn} c @param {bigint} sid @param {readonly string[]} chunks @param {bigint} have @param {bigint} need @param {boolean} gotSettings @param {Pid<AcrH3__H3Ctl>} owner @param {boolean} client @param {bigint} last @caps (!io !actors) @returns {string} */
function acr_h3__controlFill(c, sid, chunks, have, need, gotSettings, owner, client, last) {
  if ((have >= need)) {
    const joined = ((chunks === null) ? "" : ((tail(chunks) === null) ? head(chunks) : bytesConcat(reverse(chunks))));
    const need2 = acr_h3__ctlFrameNeed(joined);
    if ((need2 === -2n)) {
      q.quicClose(c, 263n, "control stream error");
      return sym("error");
    } else if (((need2 < 0n) || (have >= need2))) {
      return acr_h3__controlLoop(c, sid, joined, 0n, gotSettings, owner, client, last);
    } else {
      return acr_h3__controlFill(c, sid, [joined], have, need2, gotSettings, owner, client, last);
    }
  } else {
    const r = q.quicStreamRecv(c, sid, 30000n);
    if (((r === null) || al_truthy(tail(r)))) {
      return acr_h3__criticalClosed(c);
    } else if ((al_len(head(r)) === 0n)) {
      return acr_h3__controlFill(c, sid, chunks, have, need, gotSettings, owner, client, last);
    } else {
      const ch = head(r);
      return acr_h3__controlFill(c, sid, cons(ch, chunks), al_wrap((have + al_len(ch))), need, gotSettings, owner, client, last);
    }
  }
}

/**
 * Read and act on a peer control stream: SETTINGS first, GOAWAY reported to owner; walks buf by offset
 * and accumulates trickled frames in a chunk list (O(N) copies). Violations close with the H3 error;
 * stream EOF closes with 260.
 */
// local
/** @param {q.Quicconn} c @param {bigint} sid @param {string} buf @param {bigint} off @param {boolean} gotSettings @param {Pid<AcrH3__H3Ctl>} owner @param {boolean} client @param {bigint} last @caps (!io !actors) @returns {string} */
function acr_h3__controlLoop(c, sid, buf, off, gotSettings, owner, client, last) {
  const s = acr_h3__controlNext(buf, off, gotSettings, client, last);
  const code = acr_h3__h3ctlstepCode(s);
  if ((code >= 256n)) {
    q.quicClose(c, code, "control stream error");
    return sym("error");
  } else if ((code === 1n)) {
    if (al_truthy(acr_h3__h3ctlstepSettings(s))) {
      send(owner, AcrH3__H3PeerSettings(acr_h3__h3ctlstepQcap(s), acr_h3__h3ctlstepQblk(s)));
    }
    if ((acr_h3__h3ctlstepGoaway(s) >= 0n)) {
      send(owner, AcrH3__H3GoawaySeen(acr_h3__h3ctlstepGoaway(s)));
    }
    return acr_h3__controlLoop(c, sid, buf, acr_h3__h3ctlstepNext(s), (al_truthy(gotSettings) ? gotSettings : acr_h3__h3ctlstepSettings(s)), owner, client, ((acr_h3__h3ctlstepGoaway(s) >= 0n) ? acr_h3__h3ctlstepGoaway(s) : last));
  } else {
    const rem = ((off === 0n) ? buf : ((off >= al_len(buf)) ? "" : al_sub(buf, off, al_len(buf))));
    const rlen = al_len(rem);
    const nd0 = acr_h3__ctlFrameNeed(rem);
    if ((nd0 === -2n)) {
      q.quicClose(c, 263n, "control stream error");
      return sym("error");
    } else {
      const need = ((nd0 > rlen) ? nd0 : al_wrap((rlen + 1n)));
      return acr_h3__controlFill(c, sid, ((rlen === 0n) ? null : [rem]), rlen, need, gotSettings, owner, client, last);
    }
  }
}

/** Discard the rest of an unknown unidirectional stream. */
// local
/** @param {q.Quicconn} c @param {bigint} sid @caps (!io !actors) @returns {string} */
function acr_h3__drainLoop(c, sid) {
  const r = q.quicStreamRecv(c, sid, 30000n);
  if (((r === null) || al_truthy(tail(r)))) {
    return sym("done");
  } else {
    return acr_h3__drainLoop(c, sid);
  }
}

/** Forward QPACK encoder (0x02) or decoder (0x03) stream bytes to owner; closing is H3_CLOSED_CRITICAL_STREAM. */
// local
/** @param {q.Quicconn} c @param {bigint} sid @param {Pid<AcrH3__H3Ctl>} owner @param {boolean} isEnc @param {string} init @caps (!io !actors) @returns {string} */
function acr_h3__qpackUniLoop(c, sid, owner, isEnc, init) {
  if ((al_len(init) > 0n)) {
    send(owner, (al_truthy(isEnc) ? AcrH3__H3QpackEncBytes(init) : AcrH3__H3QpackDecBytes(init)));
  }
  const r = q.quicStreamRecv(c, sid, 30000n);
  if (((r === null) || al_truthy(tail(r)))) {
    return acr_h3__criticalClosed(c);
  } else {
    return acr_h3__qpackUniLoop(c, sid, owner, isEnc, head(r));
  }
}

/**
 * Ask the connection owner to register a critical stream type; returns the H3 error code (0 = ok,
 * -1 when the owner did not answer).
 */
// local
/** @param {Pid<AcrH3__H3Ctl>} owner @param {bigint} ty @caps (!io !actors) @returns {bigint} */
function acr_h3__claimType(owner, ty) {
  const tag = sysTimeNs();
  send(owner, AcrH3__H3Claim(self(), tag, ty));
  const __xar_msg = recvTimeout(5000n); // recv-match
  if (__xar_msg === null) {
    return -1n;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Ok")) {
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
/** @param {q.Quicconn} c @param {bigint} sid @param {Pid<AcrH3__H3Ctl>} owner @param {string} buf @param {boolean} client @caps (!io !actors) @returns {string} */
function acr_h3__uniStream(c, sid, owner, buf, client) {
  const ty = q.quicVlqDecode(buf, 0n);
  if (((ty === null) && (al_len(buf) >= 8n))) {
    return acr_h3__drainLoop(c, sid);
  } else if ((ty === null)) {
    const r = q.quicStreamRecv(c, sid, 30000n);
    if (((r === null) || (al_truthy(tail(r)) && (al_len(head(r)) === 0n)))) {
      return sym("closed");
    } else {
      return acr_h3__uniStream(c, sid, owner, (buf + head(r)), client);
    }
  } else if ((head(ty) > 3n)) {
    return acr_h3__drainLoop(c, sid);
  } else {
    const code = acr_h3__claimType(owner, head(ty));
    const rest = al_sub(buf, tail(ty), al_len(buf));
    if ((code < 0n)) {
      return sym("closed");
    } else if ((code > 0n)) {
      q.quicClose(c, code, "unidirectional stream not allowed");
      return sym("error");
    } else if ((head(ty) === 0n)) {
      return acr_h3__controlLoop(c, sid, rest, 0n, null, owner, client, -1n);
    } else if ((head(ty) === 2n)) {
      return acr_h3__qpackUniLoop(c, sid, owner, true, rest);
    } else {
      return acr_h3__qpackUniLoop(c, sid, owner, null, rest);
    }
  }
}

/** One stream blocked awaiting Required Insert Count <= decoder insert-count. */
class AcrH3__H3QpackBlk {
  constructor(reply, tag, sid, blk, ric) {
    this.reply = reply;
    this.tag = tag;
    this.sid = sid;
    this.blk = blk;
    this.ric = ric;
    Object.freeze(this);
  }
}

/**
 * Linear chunk-list accumulator for peer QPACK encoder stream bytes: buffers incomplete chunks in O(1)
 * per arrival and flattens only once enough bytes arrive to decode or validate the next instruction.
 */
class AcrH3__H3QpackEncState {
  constructor(tbl, chunks, bytes, need, err) {
    this.tbl = tbl;
    this.chunks = chunks;
    this.bytes = bytes;
    this.need = need;
    this.err = err;
    Object.freeze(this);
  }
}

/** Per-connection QPACK state owned by server-conn or client-ctl. */
class AcrH3__H3QpackCtx {
  constructor(localCap, localBlk, encSid, decSid, decAcked, encTbl, decTbl, encChunks, encBytes, encNeed, decBuf, blocked) {
    this.localCap = localCap;
    this.localBlk = localBlk;
    this.encSid = encSid;
    this.decSid = decSid;
    this.decAcked = decAcked;
    this.encTbl = encTbl;
    this.decTbl = decTbl;
    this.encChunks = encChunks;
    this.encBytes = encBytes;
    this.encNeed = encNeed;
    this.decBuf = decBuf;
    this.blocked = blocked;
    Object.freeze(this);
  }
}

/** Build initial QPACK connection context (enc-tbl stays cap=0 until peer SETTINGS advertises > 0). */
// local
/** @param {bigint} localCap @param {bigint} localBlk @param {bigint} encSid @param {bigint} decSid @returns {AcrH3__H3QpackCtx} */
function acr_h3__h3QpackNew(localCap, localBlk, encSid, decSid) {
  return acr_h3__makeH3qpackctx(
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
/** @param {q.Quicconn} c @param {bigint} localCap @caps (!io !actors) @returns {[bigint, bigint]} */
function acr_h3__openQpackStreams(c, localCap) {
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
/** @param {q.Quicconn} c @param {AcrH3__H3QpackCtx} qctx @param {bigint} pcap @param {bigint} pblk @caps (!io !actors) @returns {AcrH3__H3QpackCtx} */
function acr_h3__h3QpackOnSettings(c, qctx, pcap, pblk) {
  const lcap = acr_h3__h3qpackctxLocalCap(qctx);
  const eff = (((lcap <= 0n) || (pcap <= 0n)) ? 0n : ((lcap < pcap) ? lcap : pcap));
  const es = acr_h3__h3qpackctxEncSid(qctx);
  if (((eff <= 0n) || (es < 0n))) {
    return qctx;
  } else {
    const t1 = qp.qpackTableNewEncoder(pcap, eff, pblk);
    if ((t1 === null)) {
      return qctx;
    } else {
      q.quicStreamSend(c, es, qp.qpackEncSetCap(eff), null);
      return acr_h3__h3qpackctxWithEncTbl(qctx, t1);
    }
  }
}

/** Retry blocked QPACK decode waiters after dec-tbl insert-count advances; returns (kept . dec-acked). */
// local
/** @param {q.Quicconn} c @param {bigint} decSid @param {qp.Qpacktable} dt @param {readonly AcrH3__H3QpackBlk[]} ws @param {readonly AcrH3__H3QpackBlk[]} keep @param {bigint} dack @caps (!io !actors) @returns {[readonly AcrH3__H3QpackBlk[], bigint]} */
function acr_h3__h3QpackUnblock(c, decSid, dt, ws, keep, dack) {
  if ((ws === null)) {
    return cons(reverse(keep), dack);
  } else {
    const w = head(ws);
    if ((acr_h3__h3qpackblkRic(w) > qp.qpacktableInsertCount(dt))) {
      return acr_h3__h3QpackUnblock(c, decSid, dt, tail(ws), cons(w, keep), dack);
    } else {
      const r = qp.qpackDecodeSectionDyn(dt, acr_h3__h3qpackblkBlk(w));
      if ((qp.qpackdecresStatus(r) === 0n)) {
        const ric = qp.qpackdecresRic(r);
        const ndack = (
          ((ric > 0n) && (decSid >= 0n))
            ? (() => {
              q.quicStreamSend(c, decSid, qp.qpackEncSectionAck(acr_h3__h3qpackblkSid(w)), null);
              if ((ric > dack)) {
                return ric;
              } else {
                return dack;
              }
            })()
            : dack
        );
        send(
          acr_h3__h3qpackblkReply(w),
          AcrH3__H3DecReply(acr_h3__h3qpackblkTag(w), qp.qpackdecresFields(r), 0n)
        );
        return acr_h3__h3QpackUnblock(c, decSid, dt, tail(ws), keep, ndack);
      } else {
        q.quicClose(c, 512n, "QPACK decompression failed");
        send(acr_h3__h3qpackblkReply(w), AcrH3__H3DecReply(acr_h3__h3qpackblkTag(w), null, 512n));
        return acr_h3__h3QpackUnblock(c, decSid, dt, tail(ws), keep, dack);
      }
    }
  }
}

/** Maximum bytes buffered for one incomplete QPACK encoder stream instruction (active cap + header overhead). */
// local
/** @param {qp.Qpacktable} dt @returns {bigint} */
function acr_h3__h3QpackEncCap(dt) {
  return al_wrap((qp.qpacktableCap(dt) + 32n));
}

/** Store residual encoder stream bytes into an H3QpackEncState, computing the next byte target or error 513. */
// local
/** @param {qp.Qpacktable} dt @param {string} rest @returns {AcrH3__H3QpackEncState} */
function acr_h3__h3QpackEncStore(dt, rest) {
  const rlen = al_len(rest);
  if ((rlen === 0n)) {
    return acr_h3__makeH3qpackencstate(dt, null, 0n, 0n, 0n);
  } else {
    const need = qp.qpackEncStreamNeed(dt, rest);
    if (((need < 0n) || (rlen > acr_h3__h3QpackEncCap(dt)))) {
      return acr_h3__makeH3qpackencstate(dt, null, 0n, 0n, 513n);
    } else {
      return acr_h3__makeH3qpackencstate(dt, [rest], rlen, need, 0n);
    }
  }
}

/** Advance the encoder stream chunk accumulator by one incoming chunk without quadratic copying. */
// local
/** @param {AcrH3__H3QpackEncState} st @param {string} chunk @returns {AcrH3__H3QpackEncState} */
function acr_h3__h3QpackEncStep(st, chunk) {
  const clen = al_len(chunk);
  if ((acr_h3__h3qpackencstateErr(st) > 0n)) {
    return st;
  } else if ((clen === 0n)) {
    return st;
  } else {
    const dt0 = acr_h3__h3qpackencstateTbl(st);
    const prev = acr_h3__h3qpackencstateChunks(st);
    const chunks1 = cons(chunk, prev);
    const nbytes = al_wrap((acr_h3__h3qpackencstateBytes(st) + clen));
    const need = acr_h3__h3qpackencstateNeed(st);
    if (((need > 0n) && (nbytes < need))) {
      if ((nbytes > acr_h3__h3QpackEncCap(dt0))) {
        return acr_h3__makeH3qpackencstate(dt0, null, 0n, 0n, 513n);
      } else {
        return acr_h3__makeH3qpackencstate(dt0, chunks1, nbytes, need, 0n);
      }
    } else {
      const buf = ((prev === null) ? chunk : bytesConcat(reverse(chunks1)));
      const r = qp.qpackApplyEncoderStream(dt0, buf);
      if ((qp.qpackstreamresErr(r) > 0n)) {
        return acr_h3__makeH3qpackencstate(dt0, null, 0n, 0n, qp.qpackstreamresErr(r));
      } else {
        return acr_h3__h3QpackEncStore(qp.qpackstreamresTbl(r), qp.qpackstreamresRest(r));
      }
    }
  }
}

/** Fold chunks through h3-qpack-enc-step, returning (err . (insert-count . chunks-consumed)). */
// local
/** @param {AcrH3__H3QpackEncState} st @param {readonly string[]} chunks @param {bigint} n @returns {[bigint, [bigint, bigint]]} */
function acr_h3__h3QpackEncCheckLoop(st, chunks, n) {
  if ((acr_h3__h3qpackencstateErr(st) > 0n)) {
    return cons(
      acr_h3__h3qpackencstateErr(st),
      cons(qp.qpacktableInsertCount(acr_h3__h3qpackencstateTbl(st)), n)
    );
  } else if ((chunks === null)) {
    return cons(0n, cons(qp.qpacktableInsertCount(acr_h3__h3qpackencstateTbl(st)), n));
  } else {
    return acr_h3__h3QpackEncCheckLoop(acr_h3__h3QpackEncStep(st, head(chunks)), tail(chunks), al_wrap((n + 1n)));
  }
}

/**
 * Test hook: feed peer QPACK encoder stream chunks through the linear accumulator with decoder max-cap;
 * returns (err . (insert-count . chunks-consumed)) stopping immediately on error 513.
 */
/** @param {bigint} maxCap @param {readonly string[]} chunks @returns {[bigint, [bigint, bigint]]} */
function acr_h3__h3QpackEncCheck(maxCap, chunks) {
  return acr_h3__h3QpackEncCheckLoop(acr_h3__makeH3qpackencstate(qp.qpackTableNew(maxCap, 16n), null, 0n, 0n, 0n), chunks, 0n);
}

/**
 * Apply incoming peer QPACK encoder stream bytes (0x02), buffering incomplete chunks linearly in a list,
 * waking unblocked streams, and emitting Insert Count Increment for inserts not covered by Section Ack.
 */
// local
/** @param {q.Quicconn} c @param {AcrH3__H3QpackCtx} qctx @param {string} chunk @caps (!io !actors) @returns {AcrH3__H3QpackCtx} */
function acr_h3__h3QpackOnEnc(c, qctx, chunk) {
  const dt0 = acr_h3__h3qpackctxDecTbl(qctx);
  const st0 = acr_h3__makeH3qpackencstate(
    dt0,
    acr_h3__h3qpackctxEncChunks(qctx),
    acr_h3__h3qpackctxEncBytes(qctx),
    acr_h3__h3qpackctxEncNeed(qctx),
    0n
  );
  const st1 = acr_h3__h3QpackEncStep(st0, chunk);
  if ((acr_h3__h3qpackencstateErr(st1) > 0n)) {
    q.quicClose(c, acr_h3__h3qpackencstateErr(st1), "QPACK encoder stream error");
    return acr_h3__h3qpackctxWithEncNeed(
      acr_h3__h3qpackctxWithEncBytes(acr_h3__h3qpackctxWithEncChunks(qctx, null), 0n),
      0n
    );
  } else {
    const dt2 = acr_h3__h3qpackencstateTbl(st1);
    const ds = acr_h3__h3qpackctxDecSid(qctx);
    const dack0 = acr_h3__h3qpackctxDecAcked(qctx);
    const nic = qp.qpacktableInsertCount(dt2);
    const ub = (
      ((acr_h3__h3qpackctxBlocked(qctx) === null) || (nic === qp.qpacktableInsertCount(dt0)))
        ? cons(acr_h3__h3qpackctxBlocked(qctx), dack0)
        : acr_h3__h3QpackUnblock(c, ds, dt2, acr_h3__h3qpackctxBlocked(qctx), null, dack0)
    );
    const rem = head(ub);
    const dack1 = tail(ub);
    const dack2 = (
      ((nic > dack1) && (ds >= 0n))
        ? (() => {
          q.quicStreamSend(c, ds, qp.qpackEncIcInc(al_wrap((nic - dack1))), null);
          return nic;
        })()
        : dack1
    );
    return acr_h3__h3qpackctxWithDecAcked(
      acr_h3__h3qpackctxWithBlocked(
        acr_h3__h3qpackctxWithEncNeed(
          acr_h3__h3qpackctxWithEncBytes(
            acr_h3__h3qpackctxWithEncChunks(
              acr_h3__h3qpackctxWithDecTbl(qctx, dt2),
              acr_h3__h3qpackencstateChunks(st1)
            ),
            acr_h3__h3qpackencstateBytes(st1)
          ),
          acr_h3__h3qpackencstateNeed(st1)
        ),
        rem
      ),
      dack2
    );
  }
}

/** Apply incoming peer QPACK decoder stream bytes (0x03). */
// local
/** @param {q.Quicconn} c @param {AcrH3__H3QpackCtx} qctx @param {string} chunk @caps (!io !actors) @returns {AcrH3__H3QpackCtx} */
function acr_h3__h3QpackOnDec(c, qctx, chunk) {
  const buf = (
    (al_len(acr_h3__h3qpackctxDecBuf(qctx)) === 0n)
      ? chunk
      : (acr_h3__h3qpackctxDecBuf(qctx) + chunk)
  );
  const r = qp.qpackApplyDecoderStream(acr_h3__h3qpackctxEncTbl(qctx), buf);
  if ((qp.qpackstreamresErr(r) > 0n)) {
    q.quicClose(c, qp.qpackstreamresErr(r), "QPACK decoder stream error");
    return qctx;
  } else {
    return acr_h3__h3qpackctxWithDecBuf(
      acr_h3__h3qpackctxWithEncTbl(qctx, qp.qpackstreamresTbl(r)),
      qp.qpackstreamresRest(r)
    );
  }
}

/** Partition blocked waiters removing entries for sid; returns (kept . removed-any). */
// local
/** @param {readonly AcrH3__H3QpackBlk[]} ws @param {bigint} sid @param {readonly AcrH3__H3QpackBlk[]} keep @param {boolean} hit @returns {[readonly AcrH3__H3QpackBlk[], boolean]} */
function acr_h3__dropBlockedSid(ws, sid, keep, hit) {
  if ((ws === null)) {
    return cons(reverse(keep), hit);
  } else if ((acr_h3__h3qpackblkSid(head(ws)) === sid)) {
    return acr_h3__dropBlockedSid(tail(ws), sid, keep, true);
  } else {
    return acr_h3__dropBlockedSid(tail(ws), sid, cons(head(ws), keep), hit);
  }
}

/**
 * Release any blocked QPACK decoder entry for stream sid and emit RFC 9204 Section 4.4.2
 * Stream Cancellation whenever QPACK dynamic table decoding is active.
 */
// local
/** @param {q.Quicconn} c @param {AcrH3__H3QpackCtx} qctx @param {bigint} sid @caps (!io !actors) @returns {AcrH3__H3QpackCtx} */
function acr_h3__h3QpackCancelSid(c, qctx, sid) {
  const ds = acr_h3__h3qpackctxDecSid(qctx);
  const active = (
    al_bool((sid >= 0n)) &&
    (al_bool((ds >= 0n)) && al_bool((qp.qpacktableMaxCap(acr_h3__h3qpackctxDecTbl(qctx)) > 0n)))
  );
  const r = (
    (acr_h3__h3qpackctxBlocked(qctx) === null)
      ? cons(null, null)
      : acr_h3__dropBlockedSid(acr_h3__h3qpackctxBlocked(qctx), sid, null, null)
  );
  if (al_truthy(active)) {
    q.quicStreamSend(c, ds, qp.qpackEncStreamCancel(sid), null);
  }
  if (al_truthy(tail(r))) {
    return acr_h3__h3qpackctxWithBlocked(qctx, head(r));
  } else {
    return qctx;
  }
}

/** Encode outbound fields for stream sid via dynamic table, transmitting encoder stream instructions first. */
// local
/** @param {q.Quicconn} c @param {AcrH3__H3QpackCtx} qctx @param {Pid<AcrH3__H3Ack>} reply @param {bigint} tag @param {bigint} sid @param {readonly [string, string][]} fields @caps (!io !actors) @returns {AcrH3__H3QpackCtx} */
function acr_h3__h3QpackDoEnc(c, qctx, reply, tag, sid, fields) {
  const r = qp.qpackEncodeSectionStream(acr_h3__h3qpackctxEncTbl(qctx), sid, fields, true);
  const insts = qp.qpackencresEncInsts(r);
  if (((al_len(insts) > 0n) && (acr_h3__h3qpackctxEncSid(qctx) >= 0n))) {
    q.quicStreamSend(c, acr_h3__h3qpackctxEncSid(qctx), insts, null);
  }
  send(reply, AcrH3__H3EncReply(tag, qp.qpackencresBlock(r)));
  return acr_h3__h3qpackctxWithEncTbl(qctx, qp.qpackencresTbl(r));
}

/** Decode an inbound HEADERS block via dynamic table, enforcing 64 KiB blocked cap & SETTINGS_QPACK_BLOCKED_STREAMS. */
// local
/** @param {q.Quicconn} c @param {AcrH3__H3QpackCtx} qctx @param {Pid<AcrH3__H3Ack>} reply @param {bigint} tag @param {bigint} sid @param {string} blk @caps (!io !actors) @returns {AcrH3__H3QpackCtx} */
function acr_h3__h3QpackDoDec(c, qctx, reply, tag, sid, blk) {
  if ((al_len(blk) > 65536n)) {
    q.quicClose(c, 512n, "QPACK field section exceeds 64 KiB cap");
    send(reply, AcrH3__H3DecReply(tag, null, 512n));
    return qctx;
  } else {
    const r = qp.qpackDecodeSectionDyn(acr_h3__h3qpackctxDecTbl(qctx), blk);
    if ((qp.qpackdecresStatus(r) === 0n)) {
      const ric = qp.qpackdecresRic(r);
      const ds = acr_h3__h3qpackctxDecSid(qctx);
      const dack = acr_h3__h3qpackctxDecAcked(qctx);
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
      send(reply, AcrH3__H3DecReply(tag, qp.qpackdecresFields(r), 0n));
      if ((ndack === dack)) {
        return qctx;
      } else {
        return acr_h3__h3qpackctxWithDecAcked(qctx, ndack);
      }
    } else if ((qp.qpackdecresStatus(r) === 1n)) {
      if ((al_len(acr_h3__h3qpackctxBlocked(qctx)) >= acr_h3__h3qpackctxLocalBlk(qctx))) {
        q.quicClose(c, 512n, "QPACK blocked streams exceeded");
        send(reply, AcrH3__H3DecReply(tag, null, 512n));
        return qctx;
      } else {
        return acr_h3__h3qpackctxWithBlocked(
          qctx,
          append(
            acr_h3__h3qpackctxBlocked(qctx),
            [acr_h3__makeH3qpackblk(reply, tag, sid, blk, qp.qpackdecresRic(r))]
          )
        );
      }
    } else {
      q.quicClose(c, 512n, "QPACK decompression failed");
      send(reply, AcrH3__H3DecReply(tag, null, 512n));
      return qctx;
    }
  }
}

/** RPC helper: encode fields for stream sid via owner's QPACK encoder stream; returns nil on 5 s timeout. */
// local
/** @param {Pid<AcrH3__H3Ctl>} owner @param {bigint} sid @param {readonly [string, string][]} fields @caps (!io !actors) @returns {(string | null)} */
function acr_h3__qpackRpcEncOpt(owner, sid, fields) {
  const tag = sysTimeNs();
  send(owner, AcrH3__H3QpackEncReq(self(), tag, sid, fields));
  const __xar_msg = recvTimeout(5000n); // recv-match
  if (__xar_msg === null) {
    return null;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3EncReply")) {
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
/** @param {Pid<AcrH3__H3Ctl>} owner @param {bigint} sid @param {readonly [string, string][]} fields @caps (!io !actors) @returns {string} */
function acr_h3__qpackRpcEnc(owner, sid, fields) {
  const blk = acr_h3__qpackRpcEncOpt(owner, sid, fields);
  if ((blk === null)) {
    return acr_h3__qpackEncodeFieldSection(fields);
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
/** @param {Pid<AcrH3__H3Ctl>} owner @param {bigint} sid @param {string} blk @param {bigint} dl @caps (!io !actors) @returns {[(readonly [string, string][] | null), boolean]} */
function acr_h3__qpackRpcDec(owner, sid, blk, dl) {
  const tag = sysTimeNs();
  const remNs = ((dl <= 0n) ? 5000000000n : al_wrap((dl - tag)));
  const wait = ((remNs <= 0n) ? 0n : ((remNs >= 5000000000n) ? 5000n : al_wrap(al_div(al_wrap((remNs + 999999n)), 1000000n))));
  if ((wait <= 0n)) {
    return cons(null, true);
  } else {
    send(owner, AcrH3__H3QpackDecReq(self(), tag, sid, blk));
    const __xar_msg = recvTimeout(wait); // recv-match
    if (__xar_msg === null) {
      send(owner, AcrH3__H3QpackCancel(sid));
      return cons(null, true);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3DecReply")) {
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
/** @returns {bigint} */
function acr_h3__maxRequestBytes() {
  return 16777216n;
}

/**
 * Default request-body bytes one server connection may buffer across all of its unfinished request
 * streams (16 MiB, the acr_h2 per-connection cap; acr-h3-start-opts sets another); without it a single peer
 * could pin up to 100 streams x 16 MiB, since QUIC keeps granting credit while each stream's reader consumes.
 */
// local
/** @returns {bigint} */
function acr_h3__connBodyBudget() {
  return 16777216n;
}

/**
 * Bytes each request stream buffers before charging the connection budget, and the reservation step
 * after that, so requests up to 64 KiB never message the connection actor.
 */
// local
/** @returns {bigint} */
function acr_h3__bodyQuantum() {
  return 65536n;
}

/**
 * Ask the connection actor to reserve n more buffered request bytes for this stream; nil when the
 * connection budget is exhausted or the actor does not answer.
 */
// local
/** @param {Pid<AcrH3__H3Ctl>} owner @param {bigint} n @caps (!io !actors) @returns {boolean} */
function acr_h3__reserve(owner, n) {
  const tag = sysTimeNs();
  send(owner, AcrH3__H3Charge(self(), tag, n));
  const __xar_msg = recvTimeout(5000n); // recv-match
  if (__xar_msg === null) {
    return null;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Ok")) {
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
class AcrH3__H3Body {
  constructor(wire, held, refused) {
    this.wire = wire;
    this.held = held;
    this.refused = refused;
    Object.freeze(this);
  }
}

/**
 * Server read-to-fin: past the free first quantum, buffered bytes are reserved from the connection
 * budget one quantum at a time, and a refusal stops buffering at once.
 */
// local
/** @param {q.Quicconn} c @param {bigint} sid @param {Pid<AcrH3__H3Ctl>} owner @param {readonly string[]} acc @param {bigint} total @param {bigint} held @param {bigint} deadline @caps (!io !actors) @returns {AcrH3__H3Body} */
function acr_h3__readRequest(c, sid, owner, acc, total, held, deadline) {
  const left = al_wrap(al_div(al_wrap((deadline - sysTimeNs())), 1000000n));
  if ((left <= 0n)) {
    return acr_h3__makeH3body(null, held, null);
  } else {
    const r = q.quicStreamRecv(c, sid, ((left < 5000n) ? left : 5000n));
    if ((r === null)) {
      return acr_h3__makeH3body(null, held, null);
    } else {
      const n = al_wrap((total + al_len(head(r))));
      const need = al_wrap((n - al_wrap((acr_h3__bodyQuantum() + held))));
      const grant = (
        (need <= 0n)
          ? 0n
          : al_wrap((acr_h3__bodyQuantum() * al_wrap(al_div(al_wrap((need + al_wrap((acr_h3__bodyQuantum() - 1n)))), acr_h3__bodyQuantum()))))
      );
      if ((n > acr_h3__maxRequestBytes())) {
        return acr_h3__makeH3body(null, held, null);
      } else if (((grant > 0n) && (!(al_truthy(acr_h3__reserve(owner, grant)))))) {
        return acr_h3__makeH3body(null, held, true);
      } else if (al_truthy(tail(r))) {
        return acr_h3__makeH3body(
          ((acc === null) ? head(r) : bytesConcat(reverse(cons(head(r), acc)))),
          al_wrap((held + grant)),
          null
        );
      } else {
        return acr_h3__readRequest(c, sid, owner, cons(head(r), acc), n, al_wrap((held + grant)), deadline);
      }
    }
  }
}

/**
 * Discard the rest of a refused request stream until FIN, reset or the deadline: without
 * STOP_SENDING the peer keeps sending, and only reading returns that flow-control credit.
 */
// local
/** @param {q.Quicconn} c @param {bigint} sid @param {bigint} deadline @caps (!io !actors) @returns {string} */
function acr_h3__drainUntil(c, sid, deadline) {
  const left = al_wrap(al_div(al_wrap((deadline - sysTimeNs())), 1000000n));
  if ((left <= 0n)) {
    return sym("drained");
  } else {
    const r = q.quicStreamRecv(c, sid, ((left < 5000n) ? left : 5000n));
    if (((r === null) || al_truthy(tail(r)))) {
      return sym("drained");
    } else {
      return acr_h3__drainUntil(c, sid, deadline);
    }
  }
}

/**
 * Parse a stream with optional dynamic QPACK, using the same bounded frame walk in both modes. Dynamic decodes
 * (each interim response, the final response and its trailers) share the deadline dl (absolute sys-time-ns, 0 for none).
 */
// local
/** @param {string} wire @param {bigint} sid @param {Pid<AcrH3__H3Ctl>} owner @param {boolean} response @param {boolean} qpackOn @param {bigint} dl @caps (!io !actors) @returns {AcrH3__H3Parsed} */
function acr_h3__parseMessageOpt(wire, sid, owner, response, qpackOn, dl) {
  if (al_truthy(qpackOn)) {
    return acr_h3__messageLoop(wire, 0n, acr_h3__ignorableFrameLimit(), 0n, response, ((blk) => {
      return acr_h3__qpackRpcDec(owner, sid, blk, dl);
    }), null, 0n, strbufNew(0n), null);
  } else {
    return acr_h3__messageLoop(wire, 0n, acr_h3__ignorableFrameLimit(), 0n, response, acr_h3__decodeStatic, null, 0n, strbufNew(0n), null);
  }
}

/**
 * Stand-in QPACK owner for h3-qpack-parse-probe: answers each decode request with the static decoding after
 * delay-ms, and answers H3QpackStats with the number of decode requests it answered, then exits.
 */
// local
/** @param {bigint} delayMs @param {bigint} n @caps (!actors) @returns {boolean} */
function acr_h3__probeOwnerLoop(delayMs, n) {
  const __xar_msg = recvTimeout(30000n); // recv-match
  if (__xar_msg === null) {
    return true;
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackDecReq")) {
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
      send(r, AcrH3__H3DecReply(tag, acr_h3__qpackDecodeFieldSection(blk), 0n));
      return acr_h3__probeOwnerLoop(delayMs, al_wrap((n + 1n)));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackStats")) {
      const r = __xar_m.reply;
      const tag = __xar_m.tag;
      send(r, AcrH3__H3Pair(tag, n, 0n));
      return true;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackCancel")) {
      return acr_h3__probeOwnerLoop(delayMs, n);
    }
    return null;
  }
}

/** Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p). */
// local
/** @template M @param {Pid<M>} p @caps !actors @returns {boolean} */
function acr_h3____acr_rt_pid_alive(p) {
  const _s = self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return pidp(p);
  }
}

/** Clamp a non-negative timeout in ms to [0, 86400000] so ms->ns conversion never overflows 61-bit fixnums. */
// local
/** @param {bigint} ms @returns {bigint} */
function acr_h3__h3ClampMs(ms) {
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
/** @param {bigint} us @returns {bigint} */
function acr_h3__h3ClampUs(us) {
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
/** @param {string} wire @param {bigint} delayMs @param {bigint} dlUs @caps (!io !actors) @returns {[res.Result<AcrH3__H3Response, string>, bigint]} */
function acr_h3__h3QpackParseProbe(wire, delayMs, dlUs) {
  const owner = spawn(
    (() => {
      return acr_h3__probeOwnerLoop(delayMs, 0n);
    }),
    null
  );
  const dl = ((dlUs <= 0n) ? 0n : al_wrap((sysTimeNs() + al_wrap((acr_h3__h3ClampUs(dlUs) * 1000n)))));
  const parsed = acr_h3__parseMessageOpt(wire, 0n, owner, true, true, dl);
  const code = acr_h3__h3parsedCode(parsed);
  const pr = acr_h3__parsedResponse(parsed, null);
  const res_2 = ((code > 0n) ? res.err(sym("invalid-response")) : ((!(pr === null)) ? res.ok(pr) : ((code < 0n) ? res.err(sym("timeout")) : res.err(sym("invalid-response")))));
  const tag = sysTimeNs();
  send(owner, AcrH3__H3QpackStats(self(), tag));
  return cons(
    res_2,
    (() => {
      const __xar_msg = recvTimeout(30000n); // recv-match
      if (__xar_msg === null) {
        return -1n;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Pair")) {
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
/** @param {q.Quicconn} c @param {bigint} sid @param {Pid<AcrH3__H3Ctl>} owner @param {((a0: AcrH3__H3Request) => AcrH3__H3Response)} handler @param {boolean} qpackOn @param {string} init @param {boolean} initFin @caps (!io !actors !e) @returns {boolean} */
function acr_h3__requestActor(c, sid, owner, handler, qpackOn, init, initFin) {
  const ilen = al_len(init);
  const fast = (al_truthy(initFin) ? al_bool((ilen <= acr_h3__bodyQuantum())) : null);
  const deadline = (al_truthy(fast) ? 0n : al_wrap((sysTimeNs() + 30000000000n)));
  const rd = (al_truthy(fast) ? acr_h3__makeH3body(init, 0n, null) : ((ilen > 0n) ? (() => {
    const need = al_wrap((ilen - acr_h3__bodyQuantum()));
    const grant = (
      (need <= 0n)
        ? 0n
        : al_wrap((acr_h3__bodyQuantum() * al_wrap(al_div(al_wrap((need + al_wrap((acr_h3__bodyQuantum() - 1n)))), acr_h3__bodyQuantum()))))
    );
    if ((ilen > acr_h3__maxRequestBytes())) {
      return acr_h3__makeH3body(null, 0n, null);
    } else if (((grant > 0n) && (!(al_truthy(acr_h3__reserve(owner, grant)))))) {
      return acr_h3__makeH3body(null, 0n, true);
    } else if (al_truthy(initFin)) {
      return acr_h3__makeH3body(init, grant, null);
    } else {
      return acr_h3__readRequest(c, sid, owner, [init], ilen, grant, deadline);
    }
  })() : acr_h3__readRequest(c, sid, owner, null, 0n, 0n, deadline)));
  const wire = acr_h3__h3bodyWire(rd);
  const parsed = (
    (wire === null)
      ? acr_h3__makeH3parsed(0n, null, -1n, "")
      : acr_h3__parseMessageOpt(wire, sid, owner, null, qpackOn, deadline)
  );
  const code = acr_h3__h3parsedCode(parsed);
  const req = acr_h3__parsedRequest(parsed);
  const _rel = (
    (acr_h3__h3bodyHeld(rd) > 0n)
      ? send(owner, AcrH3__H3Charge(self(), 0n, al_wrap((0n - acr_h3__h3bodyHeld(rd)))))
      : null
  );
  if ((code > 0n)) {
    q.quicClose(c, code, "frame not allowed on request stream");
    return null;
  } else if ((req === null)) {
    if (al_truthy(qpackOn)) {
      send(owner, AcrH3__H3QpackCancel(sid));
    }
    q.quicStreamReset(c, sid, (al_truthy(acr_h3__h3bodyRefused(rd)) ? 263n : 270n));
    if ((wire === null)) {
      acr_h3__drainUntil(c, sid, ((deadline === 0n) ? al_wrap((sysTimeNs() + 30000000000n)) : deadline));
    }
    return null;
  } else {
    const resp = handler(req);
    const head_2 = al_equal(acr_h3__h3requestMethod(req), "HEAD");
    const encBlk = (
      al_truthy(qpackOn)
        ? acr_h3__qpackRpcEncOpt(owner, sid, acr_h3__responseFields(resp, head_2))
        : null
    );
    const encOk = (al_bool((!al_truthy(qpackOn))) || al_bool((!(encBlk === null))));
    const out = (
      al_truthy(qpackOn)
        ? acr_h3__responseWireBlk(resp, head_2, (
          (encBlk === null)
            ? acr_h3__qpackEncodeFieldSection(acr_h3__responseFields(resp, head_2))
            : encBlk
        ))
        : acr_h3__responseWire(resp, head_2)
    );
    q.quicStreamSendAsync(c, sid, out, true);
    return (
      al_truthy(fast)
        ? (
          al_truthy(encOk)
            ? (al_bool((acr_h3__h3responseStatus(resp) < 500n)) && al_bool((al_len(out) <= 16384n)))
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
/** @param {Pid<AcrH3__H3Ctl>} owner @param {bigint} deadlineNs @param {bigint} remMs @caps (!io !actors) @returns {boolean} */
function acr_h3__workerVerdict(owner, deadlineNs, remMs) {
  if ((remMs <= 0n)) {
    return null;
  } else {
    const __xar_msg = recvTimeout(remMs); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH3__H3WkPooled")) {
        return true;
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH3__H3WkStop")) {
        return null;
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        if (al_equal(p, owner)) {
          return null;
        }
      }
      return acr_h3__workerVerdict(owner, deadlineNs, al_wrap(al_div(al_wrap((deadlineNs - sysTimeNs())), 1000000n)));
    }
  }
}

/**
 * Pooled per-connection HTTP/3 request worker: serves small requests repeatedly without per-stream spawn/monitor.
 * Waits for the owner's pool verdict after each reusable request to drain stray mailbox messages before reuse.
 */
// local
/** @param {q.Quicconn} c @param {Pid<AcrH3__H3Ctl>} owner @param {((a0: AcrH3__H3Request) => AcrH3__H3Response)} handler @caps (!io !actors !e) @returns {string} */
function acr_h3__requestWorkerLoop(c, owner, handler) {
  const __xar_msg = recv(); // recv-match
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrH3__H3WkRun")) {
    const sid = __xar_msg.sid;
    const qon = __xar_msg.qon;
    const init = __xar_msg.init;
    const fin = __xar_msg.initFin;
    const reuse = acr_h3__requestActor(c, sid, owner, handler, qon, init, fin);
    const me = self();
    send(owner, AcrH3__H3WkDone(me, sid, reuse));
    if ((al_truthy(reuse) &&
      al_truthy(acr_h3__workerVerdict(owner, al_wrap((sysTimeNs() + 10000000000n)), 10000n)))) {
      return acr_h3__requestWorkerLoop(c, owner, handler);
    } else {
      return sym("retired");
    }
  }
  if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "AcrH3__H3WkStop")) {
    return sym("stopped");
  }
  if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
    const p = head(tail(__xar_msg));
    if (al_equal(p, owner)) {
      return sym("orphaned");
    }
  }
  return acr_h3__requestWorkerLoop(c, owner, handler);
}

/** Send H3WkStop to every idle worker in ws. */
// local
/** @param {readonly Pid<AcrH3__H3WkCmd>[]} ws @caps !actors @returns {boolean} */
function acr_h3__stopIdleWorkers(ws) {
  if ((ws === null)) {
    return true;
  } else {
    send(head(ws), AcrH3__H3WkStop());
    return acr_h3__stopIdleWorkers(tail(ws));
  }
}

/** Remove worker p from an idle worker list. */
// local
/** @param {readonly Pid<AcrH3__H3WkCmd>[]} ws @param {Pid<AcrH3__H3WkCmd>} p @param {readonly Pid<AcrH3__H3WkCmd>[]} acc @returns {readonly Pid<AcrH3__H3WkCmd>[]} */
function acr_h3__dropIdleWorker(ws, p, acc) {
  if ((ws === null)) {
    return reverse(acc);
  } else if (al_equal(head(ws), p)) {
    return acr_h3__dropIdleWorker(tail(ws), p, acc);
  } else {
    return acr_h3__dropIdleWorker(tail(ws), p, cons(head(ws), acc));
  }
}

/**
 * Per-connection request-body accounting: the byte cap, the bytes currently reserved and each request
 * actor's share (released when its body is complete or the actor exits).
 */
class AcrH3__H3Budget {
  constructor(cap, held, charged) {
    this.cap = cap;
    this.held = held;
    this.charged = charged;
    Object.freeze(this);
  }
}

/**
 * Apply one H3Charge of n bytes from requester r (n <= 0 releases at most what r holds): returns
 * (reply . budget), reply 1 when granted and 0 when the cap would be exceeded.
 */
// local
/** @param {AcrH3__H3Budget} b @param {Pid<AcrH3__H3Ack>} r @param {bigint} n @returns {[bigint, AcrH3__H3Budget]} */
function acr_h3__budgetStep(b, r, n) {
  const charged = acr_h3__h3budgetCharged(b);
  const held = acr_h3__h3budgetHeld(b);
  const cap = acr_h3__h3budgetCap(b);
  const have = al_map_get_or(charged, r, 0n);
  const d = ((n > 0n) ? (((held <= cap) && (n <= al_wrap((cap - held)))) ? n : 0n) : ((n < al_wrap((0n - have))) ? al_wrap((0n - have)) : n));
  const left = al_wrap((have + d));
  return cons(
    (((n <= 0n) || (d > 0n)) ? 1n : 0n),
    acr_h3__makeH3budget(
      cap,
      al_wrap((held + d)),
      ((left > 0n) ? mapPut(charged, r, left) : (charged.has(r) ? mapDel(charged, r) : charged))
    )
  );
}

/** Release whatever an exited request actor p still held. */
// local
/** @param {AcrH3__H3Budget} b @param {Pid<AcrH3__H3Ack>} p @returns {AcrH3__H3Budget} */
function acr_h3__budgetDrop(b, p) {
  const charged = acr_h3__h3budgetCharged(b);
  if (charged.has(p)) {
    return acr_h3__makeH3budget(
      acr_h3__h3budgetCap(b),
      al_wrap((acr_h3__h3budgetHeld(b) - (charged.get(p) ?? null))),
      mapDel(charged, p)
    );
  } else {
    return b;
  }
}

/** Remove one entry from a request tracking map if present. */
// local
/** @param {ReadonlyMap<Pid<AcrH3__H3WkCmd>, bigint>} active @param {Pid<AcrH3__H3WkCmd>} p @returns {ReadonlyMap<Pid<AcrH3__H3WkCmd>, bigint>} */
function acr_h3__untrack(active, p) {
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
/** @param {q.Quicconn} c @param {ReadonlyMap<Pid<AcrH3__H3WkCmd>, bigint>} active @param {bigint} deadline @param {AcrH3__H3Budget} bud @caps (!io !actors) @returns {boolean} */
function acr_h3__connDrain(c, active, deadline, bud) {
  if (((al_len(mapKeys(active)) === 0n) || (sysTimeNs() >= deadline))) {
    return q.quicClose(c, 256n, "server shutdown");
  } else {
    const __xar_msg = recvTimeout(50n); // recv-match
    if (__xar_msg === null) {
      return acr_h3__connDrain(c, active, deadline, bud);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3WkDone")) {
        const w = __xar_m.w;
        const reuse = __xar_m.reuse;
        if (al_truthy(reuse)) {
          send(w, AcrH3__H3WkStop());
        }
        return acr_h3__connDrain(c, acr_h3__untrack(active, w), deadline, bud);
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        return acr_h3__connDrain(c, acr_h3__untrack(active, p), deadline, acr_h3__budgetDrop(bud, p));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Charge")) {
        const reply = __xar_m.reply;
        const rtag = __xar_m.tag;
        const n = __xar_m.n;
        const r = acr_h3__budgetStep(bud, reply, n);
        if ((n > 0n)) {
          send(reply, AcrH3__H3Ok(rtag, head(r)));
        }
        return acr_h3__connDrain(c, active, deadline, tail(r));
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
/** @param {q.Quicconn} c @param {((a0: AcrH3__H3Request) => AcrH3__H3Response)} handler @param {bigint} ctlSid @param {bigint} tag @param {ReadonlyMap<Pid<AcrH3__H3WkCmd>, bigint>} active @param {readonly Pid<AcrH3__H3WkCmd>[]} idle @param {bigint} maxBidi @param {readonly bigint[]} claimed @param {AcrH3__H3Budget} bud @param {AcrH3__H3QpackCtx} qctx @caps (!io !actors !e) @returns {string} */
function acr_h3__serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, qctx) {
  const __xar_msg = recvTimeout(60000n); // recv-match
  if (__xar_msg === null) {
    return acr_h3__serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, qctx);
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
                return acr_h3__uniStream(c, sid, me, "", null);
              }),
              null
            );
            monitor(up);
            return acr_h3__serverConn(c, handler, ctlSid, ntag, active, idle, maxBidi, claimed, bud, qctx);
          } else {
            const qon = al_bool((acr_h3__h3qpackctxLocalCap(qctx) > 0n));
            const haveIdle = al_bool((!(idle === null)));
            const w = (
              al_truthy(haveIdle)
                ? head(idle)
                : (() => {
                  const nw = spawn(
                    (() => {
                      monitor(me);
                      return acr_h3__requestWorkerLoop(c, me, handler);
                    }),
                    null
                  );
                  monitor(nw);
                  return nw;
                })()
            );
            const idle1 = (al_truthy(haveIdle) ? tail(idle) : idle);
            send(w, AcrH3__H3WkRun(sid, qon, init, fin));
            return acr_h3__serverConn(c, handler, ctlSid, ntag, mapPut(active, w, sid), idle1, ((sid > maxBidi) ? sid : maxBidi), claimed, bud, qctx);
          }
        } else {
          if ((!al_truthy(acr_h3__connOpen(c)))) {
            acr_h3__stopIdleWorkers(idle);
            return sym("closed");
          } else {
            const ntag = al_wrap((tag + 1n));
            q.quicAcceptStreamDataAsync(c, ntag, 1000n);
            return acr_h3__serverConn(c, handler, ctlSid, ntag, active, idle, maxBidi, claimed, bud, qctx);
          }
        }
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3WkDone")) {
      const w = __xar_m.w;
      const sid = __xar_m.sid;
      const reuse = __xar_m.reuse;
      const qctx2 = (
        (acr_h3__h3qpackctxBlocked(qctx) === null)
          ? qctx
          : (() => {
            const r = acr_h3__dropBlockedSid(acr_h3__h3qpackctxBlocked(qctx), sid, null, null);
            if (al_truthy(tail(r))) {
              return acr_h3__h3QpackCancelSid(c, qctx, sid);
            } else {
              return qctx;
            }
          })()
      );
      const poolOk = (al_truthy(reuse) ? al_bool((al_len(idle) < 32n)) : null);
      const idle1 = (al_truthy(poolOk) ? cons(w, idle) : idle);
      if (al_truthy(reuse)) {
        send(w, (al_truthy(poolOk) ? AcrH3__H3WkPooled() : AcrH3__H3WkStop()));
      }
      return acr_h3__serverConn(c, handler, ctlSid, tag, acr_h3__untrack(active, w), idle1, maxBidi, claimed, bud, qctx2);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Claim")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      const ty = __xar_m.ty;
      const code = acr_h3__h3UniCheck(claimed, ty);
      send(reply, AcrH3__H3Ok(rtag, code));
      return acr_h3__serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, ((code === 0n) ? cons(ty, claimed) : claimed), bud, qctx);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3PeerSettings")) {
      const pcap = __xar_m.qcap;
      const pblk = __xar_m.qblocked;
      return acr_h3__serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, acr_h3__h3QpackOnSettings(c, qctx, pcap, pblk));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackEncBytes")) {
      const chunk = __xar_m.data;
      return acr_h3__serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, acr_h3__h3QpackOnEnc(c, qctx, chunk));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackDecBytes")) {
      const chunk = __xar_m.data;
      return acr_h3__serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, acr_h3__h3QpackOnDec(c, qctx, chunk));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackEncReq")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      const sid = __xar_m.sid;
      const fields = __xar_m.fields;
      return acr_h3__serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, acr_h3__h3QpackDoEnc(c, qctx, reply, rtag, sid, fields));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackDecReq")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      const sid = __xar_m.sid;
      const blk = __xar_m.blk;
      return acr_h3__serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, acr_h3__h3QpackDoDec(c, qctx, reply, rtag, sid, blk));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackCancel")) {
      const sid = __xar_m.sid;
      return acr_h3__serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, acr_h3__h3QpackCancelSid(c, qctx, sid));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Charge")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      const n = __xar_m.n;
      const r = acr_h3__budgetStep(bud, reply, n);
      if ((n > 0n)) {
        send(reply, AcrH3__H3Ok(rtag, head(r)));
      }
      return acr_h3__serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, tail(r), qctx);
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
              return acr_h3__h3QpackCancelSid(c, qctx, asid);
            } else if ((acr_h3__h3qpackctxBlocked(qctx) === null)) {
              return qctx;
            } else {
              const r = acr_h3__dropBlockedSid(acr_h3__h3qpackctxBlocked(qctx), asid, null, null);
              if (al_truthy(tail(r))) {
                return acr_h3__h3QpackCancelSid(c, qctx, asid);
              } else {
                return qctx;
              }
            }
          })()
          : qctx
      );
      return acr_h3__serverConn(c, handler, ctlSid, tag, acr_h3__untrack(active, p), acr_h3__dropIdleWorker(idle, p, null), maxBidi, claimed, acr_h3__budgetDrop(bud, p), qctx2);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Stop")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      const goaway = ((maxBidi < 0n) ? 0n : ((maxBidi > al_wrap((qw.vlqCeiling() - 4n))) ? qw.vlqCeiling() : al_wrap((maxBidi + 4n))));
      acr_h3__stopIdleWorkers(idle);
      q.quicStreamSend(c, ctlSid, acr_h3__h3EncodeFrame(AcrH3__H3Goaway(goaway)), null);
      acr_h3__connDrain(c, active, al_wrap((sysTimeNs() + 5000000000n)), bud);
      send(reply, AcrH3__H3Ok(rtag, goaway));
      return sym("stopped");
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3StopDeadline")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      const dlNs = __xar_m.dlNs;
      const goaway = ((maxBidi < 0n) ? 0n : ((maxBidi > al_wrap((qw.vlqCeiling() - 4n))) ? qw.vlqCeiling() : al_wrap((maxBidi + 4n))));
      const rem = al_wrap((dlNs - net.acrMonotonicNs()));
      const span = ((rem <= 0n) ? 0n : ((rem < 5000000000n) ? rem : 5000000000n));
      acr_h3__stopIdleWorkers(idle);
      q.quicStreamSend(c, ctlSid, acr_h3__h3EncodeFrame(AcrH3__H3Goaway(goaway)), null);
      acr_h3__connDrain(c, active, al_wrap((sysTimeNs() + span)), bud);
      send(reply, AcrH3__H3Ok(rtag, goaway));
      return sym("stopped");
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3GoawaySeen")) {
      return acr_h3__serverConn(c, handler, ctlSid, tag, active, idle, maxBidi, claimed, bud, qctx);
    }
    return null;
  }
}

/** Per-connection actor entry: open the control stream (and QPACK uni streams if enabled), then serve. */
// local
/** @param {q.Quicconn} c @param {((a0: AcrH3__H3Request) => AcrH3__H3Response)} handler @param {bigint} cap @param {bigint} qcap @param {bigint} qblk @caps (!io !actors !e) @returns {string} */
function acr_h3__serverConnStart(c, handler, cap, qcap, qblk) {
  const ctl = q.quicOpenStream(c, null);
  const tag = 1n;
  if ((ctl < 0n)) {
    q.quicClose(c, 259n, "cannot open control stream");
    return sym("error");
  } else {
    const qs = acr_h3__openQpackStreams(c, qcap);
    q.quicStreamSend(c, ctl, acr_h3__controlPreface(qcap, qblk), null);
    q.quicAcceptStreamDataAsync(c, tag, 1000n);
    return acr_h3__serverConn(c, handler, ctl, tag, new Map(), null, -1n, null, acr_h3__makeH3budget(cap, 0n, new Map()), acr_h3__h3QpackNew(qcap, qblk, head(qs), tail(qs)));
  }
}

/** Ask every connection actor to shut down gracefully, all at once. */
// local
/** @param {readonly Pid<AcrH3__H3Ctl>[]} ps @param {bigint} tag @caps !actors @returns {boolean} */
function acr_h3__sendStops(ps, tag) {
  if ((ps === null)) {
    return true;
  } else {
    send(head(ps), AcrH3__H3Stop(self(), tag));
    return acr_h3__sendStops(tail(ps), tag);
  }
}

/** Ask every connection actor to shut down within dl-ns, all at once. */
// local
/** @param {readonly Pid<AcrH3__H3Ctl>[]} ps @param {bigint} tag @param {bigint} dlNs @caps !actors @returns {boolean} */
function acr_h3__sendStopsDl(ps, tag, dlNs) {
  if ((ps === null)) {
    return true;
  } else {
    send(head(ps), AcrH3__H3StopDeadline(self(), tag, dlNs));
    return acr_h3__sendStopsDl(tail(ps), tag, dlNs);
  }
}

/**
 * Run live acr_quic's 60 s quic-listener-close inside a spawned bounded-wait helper clipped to dl-ns.
 * Kills the wait helper on timeout and returns nil so callers report ShutdownDeadlineExpired.
 */
// local
/** @param {q.Quiclistener} l @param {bigint} dlNs @caps (!io !actors) @returns {boolean} */
function acr_h3__closeQuicListenerBounded(l, dlNs) {
  const tag = net.acrMonotonicNs();
  const me = self();
  const helper = spawn(
    (() => {
      const ok = q.quicListenerClose(l);
      send(me, AcrH3__H3Ok(tag, (al_truthy(ok) ? 1n : 0n)));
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
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Ok")) {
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
/** @param {readonly Pid<AcrH3__H3Ctl>[]} ps @param {bigint} tag @param {bigint} deadline @caps (!io !actors) @returns {boolean} */
function acr_h3__awaitStops(ps, tag, deadline) {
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
        return acr_h3__awaitStops(acr_h3__removePid(ps, p, null), tag, deadline);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Ok")) {
        const tg = __xar_m.tag;
        if ((tg === tag)) {
          return acr_h3__awaitStops(ps, tag, deadline);
        }
      }
      return null;
    }
  }
}

/** Force-kill surviving H3 connection actors after deadline expiry so none are orphaned. */
// local
/** @param {readonly Pid<AcrH3__H3Ctl>[]} ps @caps !actors @returns {boolean} */
function acr_h3__killH3Conns(ps) {
  if ((ps === null)) {
    return null;
  } else {
    sup.exitActor(head(ps), sym("kill"));
    return acr_h3__killH3Conns(tail(ps));
  }
}

/** Wait (bounded by deadline) until every connection actor exits; kills survivors on expiry. */
// local
/** @param {readonly Pid<AcrH3__H3Ctl>[]} ps @param {bigint} tag @param {bigint} deadline @caps (!io !actors) @returns {boolean} */
function acr_h3__awaitStopsKill(ps, tag, deadline) {
  const left = al_wrap(al_div(al_wrap((deadline - sysTimeNs())), 1000000n));
  if ((ps === null)) {
    return true;
  } else if ((left <= 0n)) {
    return acr_h3__killH3Conns(ps);
  } else {
    const __xar_msg = recvTimeout(left); // recv-match
    if (__xar_msg === null) {
      return acr_h3__killH3Conns(ps);
    } else {
      const __xar_m = __xar_msg[1];
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        return acr_h3__awaitStopsKill(acr_h3__removePid(ps, p, null), tag, deadline);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Ok")) {
        const tg = __xar_m.tag;
        if ((tg === tag)) {
          return acr_h3__awaitStopsKill(ps, tag, deadline);
        }
      }
      return null;
    }
  }
}

/** Remove a pid from a list. */
// local
/** @param {readonly Pid<AcrH3__H3Ctl>[]} ps @param {Pid<AcrH3__H3Ctl>} p @param {readonly Pid<AcrH3__H3Ctl>[]} acc @returns {readonly Pid<AcrH3__H3Ctl>[]} */
function acr_h3__removePid(ps, p, acc) {
  if ((ps === null)) {
    return reverse(acc);
  } else if (al_equal(head(ps), p)) {
    return acr_h3__removePid(tail(ps), p, acc);
  } else {
    return acr_h3__removePid(tail(ps), p, cons(head(ps), acc));
  }
}

/** Acceptor actor: accept QUIC connections and spawn a server actor for each until stopped. */
// local
/** @param {q.Quiclistener} l @param {((a0: AcrH3__H3Request) => AcrH3__H3Response)} handler @param {bigint} tag @param {readonly Pid<AcrH3__H3Ctl>[]} conns @param {bigint} cap @param {bigint} qcap @param {bigint} qblk @caps (!io !actors !e) @returns {string} */
function acr_h3__acceptor(l, handler, tag, conns, cap, qcap, qblk) {
  const __xar_msg = recvTimeout(60000n); // recv-match
  if (__xar_msg === null) {
    return acr_h3__acceptor(l, handler, tag, conns, cap, qcap, qblk);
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
              return acr_h3__serverConnStart(qc, handler, cap, qcap, qblk);
            }),
            null
          );
          monitor(cp);
          return acr_h3__acceptor(l, handler, ntag, cons(cp, conns), cap, qcap, qblk);
        } else {
          return acr_h3__acceptor(l, handler, ntag, conns, cap, qcap, qblk);
        }
      }
    }
    if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
      const p = head(tail(__xar_m));
      return acr_h3__acceptor(l, handler, tag, acr_h3__removePid(conns, p, null), cap, qcap, qblk);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Stop")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      {
        const tag2 = sysTimeNs();
        acr_h3__sendStops(conns, tag2);
        acr_h3__awaitStops(conns, tag2, al_wrap((sysTimeNs() + 20000000000n)));
      }
      q.quicListenerClose(l);
      send(reply, AcrH3__H3Ok(rtag, al_len(conns)));
      return sym("stopped");
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3StopDeadline")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      const dlNs = __xar_m.dlNs;
      const tag2 = sysTimeNs();
      const rem = al_wrap((dlNs - net.acrMonotonicNs()));
      const cdl = al_wrap((sysTimeNs() + ((rem > 0n) ? rem : 0n)));
      acr_h3__sendStopsDl(conns, tag2, dlNs);
      const connsOk = acr_h3__awaitStopsKill(conns, tag2, cdl);
      const qOk = acr_h3__closeQuicListenerBounded(l, dlNs);
      send(reply, AcrH3__H3Ok(rtag, ((al_truthy(connsOk) && al_truthy(qOk)) ? 1n : 0n)));
      return sym("stopped");
    }
    return null;
  }
}

/** Start an HTTP/3 server with explicit request-body budget and RFC 9204 QPACK dynamic table limits. */
/** @param {string} host @param {bigint} port @param {q.Quicconfig} cfg @param {((a0: AcrH3__H3Request) => AcrH3__H3Response)} handler @param {bigint} maxBuffered @param {bigint} qpackCap @param {bigint} qpackBlocked @caps (!io !actors !fs-ro !e) @returns {(AcrH3__H3Server | null)} */
function acr_h3__acrH3StartQpack(host, port, cfg, handler, maxBuffered, qpackCap, qpackBlocked) {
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
        return acr_h3__acceptor(l, handler, tag, null, cap, qc, qb);
      }),
      null
    );
    return acr_h3__makeH3server(l, p, q.quicListenerPort(l));
  }
}

/** Start an HTTP/3 server on host:port with max-buffered request-body budget and static QPACK (cap=0). */
/** @param {string} host @param {bigint} port @param {q.Quicconfig} cfg @param {((a0: AcrH3__H3Request) => AcrH3__H3Response)} handler @param {bigint} maxBuffered @caps (!io !actors !fs-ro !e) @returns {(AcrH3__H3Server | null)} */
function acr_h3__acrH3StartOpts(host, port, cfg, handler, maxBuffered) {
  return acr_h3__acrH3StartQpack(host, port, cfg, handler, maxBuffered, 0n, 0n);
}

/** Start an HTTP/3 server with the default 16 MiB per-connection request-body budget. */
/** @param {string} host @param {bigint} port @param {q.Quicconfig} cfg @param {((a0: AcrH3__H3Request) => AcrH3__H3Response)} handler @caps (!io !actors !fs-ro !e) @returns {(AcrH3__H3Server | null)} */
function acr_h3__acrH3Start(host, port, cfg, handler) {
  return acr_h3__acrH3StartOpts(host, port, cfg, handler, acr_h3__connBodyBudget());
}

/** Bound UDP port of a server. */
/** @param {AcrH3__H3Server} s @returns {bigint} */
function acr_h3__acrH3Port(s) {
  return acr_h3__h3serverPort(s);
}

/**
 * Gracefully stop: GOAWAY on every connection, drain in-flight requests, CONNECTION_CLOSE
 * with H3_NO_ERROR, then close the listener. Fast-fails if the acceptor is already gone and
 * consumes its DOWN notice so zero stale mail leaks.
 */
/** @param {AcrH3__H3Server} s @caps (!io !actors) @returns {boolean} */
function acr_h3__acrH3Stop(s) {
  const ap = acr_h3__h3serverPid(s);
  if ((!al_truthy(acr_h3____acr_rt_pid_alive(ap)))) {
    return null;
  } else {
    const tag = sysTimeNs();
    monitor(ap);
    send(ap, AcrH3__H3Stop(self(), tag));
    const __xar_msg = recvTimeout(30000n); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Ok")) {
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
/** @param {AcrH3__H3Server} s @param {bigint} dlNs @caps (!io !actors) @returns {boolean} */
function acr_h3__acrH3StopDeadline(s, dlNs) {
  const ap = acr_h3__h3serverPid(s);
  if ((!al_truthy(acr_h3____acr_rt_pid_alive(ap)))) {
    return null;
  } else {
    const now = net.acrMonotonicNs();
    const inner0 = al_wrap((dlNs - 250000000n));
    const innerDl = ((inner0 > now) ? inner0 : now);
    const tag = now;
    const me = self();
    const remMs = al_wrap(al_div(al_wrap((dlNs - now)), 1000000n));
    const waitMs = ((remMs > 0n) ? remMs : 0n);
    monitor(ap);
    send(ap, AcrH3__H3StopDeadline(me, tag, innerDl));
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
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Ok")) {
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
/** @param {q.Quicconn} c @param {bigint} tag @param {bigint} goaway @param {readonly bigint[]} claimed @param {AcrH3__H3QpackCtx} qctx @caps (!io !actors) @returns {string} */
function acr_h3__clientCtl(c, tag, goaway, claimed, qctx) {
  const __xar_msg = recvTimeout(60000n); // recv-match
  if (__xar_msg === null) {
    if (al_truthy(acr_h3__connOpen(c))) {
      return acr_h3__clientCtl(c, tag, goaway, claimed, qctx);
    } else {
      return acr_h3__clientCtlClosed(goaway);
    }
  } else {
    const __xar_m = __xar_msg[1];
    if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
      const p = head(tail(__xar_m));
      if (al_equal(p, q.quicconnPid(c))) {
        return acr_h3__clientCtlClosed(goaway);
      }
    }
    if (false) {
      if ((tg === tag)) {
        if (((sid < 0n) && (!al_truthy(acr_h3__connOpen(c))))) {
          return acr_h3__clientCtlClosed(goaway);
        } else if (((sid >= 0n) && ((sid & 2n) === 0n))) {
          q.quicClose(c, 259n, "server-initiated bidirectional stream");
          return acr_h3__clientCtlClosed(goaway);
        } else {
          const ntag = sysTimeNs();
          const me = self();
          if ((sid >= 0n)) {
            spawn(
              (() => {
                return acr_h3__uniStream(c, sid, me, "", true);
              }),
              null
            );
          }
          q.quicAcceptStreamAsync(c, ntag, 1000n);
          return acr_h3__clientCtl(c, ntag, goaway, claimed, qctx);
        }
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Claim")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      const ty = __xar_m.ty;
      const code = acr_h3__h3UniCheck(claimed, ty);
      send(reply, AcrH3__H3Ok(rtag, code));
      return acr_h3__clientCtl(c, tag, goaway, ((code === 0n) ? cons(ty, claimed) : claimed), qctx);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3PeerSettings")) {
      const pcap = __xar_m.qcap;
      const pblk = __xar_m.qblocked;
      return acr_h3__clientCtl(c, tag, goaway, claimed, acr_h3__h3QpackOnSettings(c, qctx, pcap, pblk));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackEncBytes")) {
      const chunk = __xar_m.data;
      return acr_h3__clientCtl(c, tag, goaway, claimed, acr_h3__h3QpackOnEnc(c, qctx, chunk));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackDecBytes")) {
      const chunk = __xar_m.data;
      return acr_h3__clientCtl(c, tag, goaway, claimed, acr_h3__h3QpackOnDec(c, qctx, chunk));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackEncReq")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      const sid = __xar_m.sid;
      const fields = __xar_m.fields;
      return acr_h3__clientCtl(c, tag, goaway, claimed, acr_h3__h3QpackDoEnc(c, qctx, reply, rtag, sid, fields));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackDecReq")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      const sid = __xar_m.sid;
      const blk = __xar_m.blk;
      return acr_h3__clientCtl(c, tag, goaway, claimed, acr_h3__h3QpackDoDec(c, qctx, reply, rtag, sid, blk));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackCancel")) {
      const sid = __xar_m.sid;
      return acr_h3__clientCtl(c, tag, goaway, claimed, acr_h3__h3QpackCancelSid(c, qctx, sid));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackStats")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      send(
        reply,
        AcrH3__H3Pair(
          rtag,
          qp.qpacktableInsertCount(acr_h3__h3qpackctxEncTbl(qctx)),
          qp.qpacktableInsertCount(acr_h3__h3qpackctxDecTbl(qctx))
        )
      );
      return acr_h3__clientCtl(c, tag, goaway, claimed, qctx);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3GoawaySeen")) {
      const id = __xar_m.id;
      if (((goaway >= 0n) && (id > goaway))) {
        q.quicClose(c, 264n, "GOAWAY id increased");
        return acr_h3__clientCtl(c, tag, goaway, claimed, qctx);
      } else {
        q.quicSetGoaway(c, id);
        return acr_h3__clientCtl(c, tag, id, claimed, qctx);
      }
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Query")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      send(reply, AcrH3__H3Ok(rtag, goaway));
      return acr_h3__clientCtl(c, tag, goaway, claimed, qctx);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Polling")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      send(reply, AcrH3__H3Ok(rtag, 1n));
      return acr_h3__clientCtl(c, tag, goaway, claimed, qctx);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Stop")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      send(reply, AcrH3__H3Ok(rtag, goaway));
      return sym("stopped");
    }
    return null;
  }
}

/** Client helper after the QUIC connection closed: answer queries without polling the connection. */
// local
/** @param {bigint} goaway @caps !actors @returns {string} */
function acr_h3__clientCtlClosed(goaway) {
  const __xar_msg = recvTimeout(60000n); // recv-match
  if (__xar_msg === null) {
    return sym("closed");
  } else {
    const __xar_m = __xar_msg[1];
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3GoawaySeen")) {
      const id = __xar_m.id;
      return acr_h3__clientCtlClosed(((goaway < 0n) ? id : goaway));
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Claim")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      send(reply, AcrH3__H3Ok(rtag, 0n));
      return acr_h3__clientCtlClosed(goaway);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Query")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      send(reply, AcrH3__H3Ok(rtag, goaway));
      return acr_h3__clientCtlClosed(goaway);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Polling")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      send(reply, AcrH3__H3Ok(rtag, 0n));
      return acr_h3__clientCtlClosed(goaway);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackStats")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      send(reply, AcrH3__H3Pair(rtag, 0n, 0n));
      return acr_h3__clientCtlClosed(goaway);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackDecReq")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      send(reply, AcrH3__H3DecReply(rtag, null, 512n));
      return acr_h3__clientCtlClosed(goaway);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackEncReq")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      const fields = __xar_m.fields;
      send(reply, AcrH3__H3EncReply(rtag, acr_h3__qpackEncodeFieldSection(fields)));
      return acr_h3__clientCtlClosed(goaway);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3QpackCancel")) {
      return acr_h3__clientCtlClosed(goaway);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Stop")) {
      const reply = __xar_m.reply;
      const rtag = __xar_m.tag;
      send(reply, AcrH3__H3Ok(rtag, goaway));
      return sym("closed");
    }
    return null;
  }
}

/** Connect to an HTTP/3 server with explicit RFC 9204 QPACK dynamic table capacity and blocked-stream cap. */
/** @param {string} host @param {bigint} port @param {q.Quicconfig} cfg @param {bigint} tmo @param {bigint} qpackCap @param {bigint} qpackBlocked @caps (!io !actors !fs-ro) @returns {(AcrH3__H3Client | null)} */
function acr_h3__acrH3ConnectQpack(host, port, cfg, tmo, qpackCap, qpackBlocked) {
  const c = q.quicConnect(host, port, cfg, tmo);
  const qc = ((qpackCap < 0n) ? 0n : ((qpackCap > 65536n) ? 65536n : qpackCap));
  const qb = ((qpackBlocked < 0n) ? 0n : ((qpackBlocked > 1024n) ? 1024n : qpackBlocked));
  if ((c === null)) {
    return null;
  } else {
    const ctl = q.quicOpenStream(c, null);
    if (((ctl < 0n) || (!(al_truthy(q.quicStreamSend(c, ctl, acr_h3__controlPreface(qc, qb), null)))))) {
      q.quicClose(c, 258n, "control stream");
      return null;
    } else {
      const qs = acr_h3__openQpackStreams(c, qc);
      const qctx = acr_h3__h3QpackNew(qc, qb, head(qs), tail(qs));
      const p = spawn(
        (() => {
          const tag = sysTimeNs();
          monitor(q.quicconnPid(c));
          q.quicAcceptStreamAsync(c, tag, 1000n);
          return acr_h3__clientCtl(c, tag, -1n, null, qctx);
        }),
        null
      );
      return acr_h3__makeH3client(c, ctl, p, host, al_bool((qc > 0n)));
    }
  }
}

/** Connect to an HTTP/3 server with static QPACK (SETTINGS_QPACK_MAX_TABLE_CAPACITY = 0). */
/** @param {string} host @param {bigint} port @param {q.Quicconfig} cfg @param {bigint} tmo @caps (!io !actors !fs-ro) @returns {(AcrH3__H3Client | null)} */
function acr_h3__acrH3Connect(host, port, cfg, tmo) {
  return acr_h3__acrH3ConnectQpack(host, port, cfg, tmo, 0n, 0n);
}

/** Return a copy of cl sending explicit RFC 9114 :authority (e.g. "host:port") on requests. */
/** @param {AcrH3__H3Client} cl @param {string} authority @returns {AcrH3__H3Client} */
function acr_h3__acrH3ClientWithAuthority(cl, authority) {
  return acr_h3__h3clientWithHost(cl, authority);
}

/** Wait up to rem-ms for H3Pair(tag) from ctl, fast-failing if ctl exits (zero leaked monitors). */
// local
/** @param {Pid<AcrH3__H3Ctl>} ctl @param {bigint} tag @param {bigint} slice @param {bigint} rem @caps !actors @returns {[bigint, bigint]} */
function acr_h3__h3AwaitPair(ctl, tag, slice, rem) {
  const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
  const got = (() => {
    const __xar_msg = recvTimeout(w); // recv-match
    if (__xar_msg === null) {
      return cons(null, cons(0n, 0n));
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Pair")) {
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
  } else if (al_truthy(acr_h3____acr_rt_pid_alive(ctl))) {
    return acr_h3__h3AwaitPair(ctl, tag, ((slice < 250n) ? al_wrap((slice * 2n)) : 500n), al_wrap((rem - w)));
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return cons(0n, 0n);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Pair")) {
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
/** @param {Pid<AcrH3__H3Ctl>} ctl @param {bigint} tag @param {bigint} slice @param {bigint} rem @caps !actors @returns {bigint} */
function acr_h3__h3AwaitOk(ctl, tag, slice, rem) {
  const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
  const got = (() => {
    const __xar_msg = recvTimeout(w); // recv-match
    if (__xar_msg === null) {
      return cons(null, -1n);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Ok")) {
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
  } else if (al_truthy(acr_h3____acr_rt_pid_alive(ctl))) {
    return acr_h3__h3AwaitOk(ctl, tag, ((slice < 250n) ? al_wrap((slice * 2n)) : 500n), al_wrap((rem - w)));
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return -1n;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Ok")) {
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
/** @param {AcrH3__H3Client} cl @caps (!io !actors) @returns {[bigint, bigint]} */
function acr_h3__acrH3QpackStats(cl) {
  const ctl = acr_h3__h3clientCtl(cl);
  if ((!al_truthy(acr_h3____acr_rt_pid_alive(ctl)))) {
    return cons(0n, 0n);
  } else {
    const tag = sysTimeNs();
    send(ctl, AcrH3__H3QpackStats(self(), tag));
    return acr_h3__h3AwaitPair(ctl, tag, 25n, 5000n);
  }
}

/** GOAWAY stream id received from the server, or -1 when none arrived yet or the client is closed. */
/** @param {AcrH3__H3Client} cl @caps (!io !actors) @returns {bigint} */
function acr_h3__acrH3Goaway(cl) {
  const ctl = acr_h3__h3clientCtl(cl);
  if ((!al_truthy(acr_h3____acr_rt_pid_alive(ctl)))) {
    return -1n;
  } else {
    const tag = sysTimeNs();
    send(ctl, AcrH3__H3Query(self(), tag));
    return acr_h3__h3AwaitOk(ctl, tag, 25n, 5000n);
  }
}

/**
 * Diagnostic hook: 1 while the client helper still polls the QUIC connection for peer streams, 0
 * once it noticed the connection is gone, -1 when the helper does not answer or is closed.
 */
/** @param {AcrH3__H3Client} cl @caps (!io !actors) @returns {bigint} */
function acr_h3__acrH3ClientPolling(cl) {
  const ctl = acr_h3__h3clientCtl(cl);
  if ((!al_truthy(acr_h3____acr_rt_pid_alive(ctl)))) {
    return -1n;
  } else {
    const tag = sysTimeNs();
    send(ctl, AcrH3__H3Polling(self(), tag));
    return acr_h3__h3AwaitOk(ctl, tag, 25n, 5000n);
  }
}

/**
 * Send one request on a new bidirectional stream (single-RPC quic-stream-rpc when static, or explicit
 * stream open + stream-scoped QPACK dynamic encoding when QPACK is enabled) and wait up to tmo ms.
 */
/** @param {AcrH3__H3Client} cl @param {string} method @param {string} path @param {readonly [string, string][]} headers @param {string} body @param {bigint} tmo @caps (!io !actors) @returns {(AcrH3__H3Response | null)} */
function acr_h3__acrH3Request(cl, method, path, headers, body, tmo) {
  return acr_h3__acrH3RequestCap(cl, method, path, headers, body, tmo, -1n);
}

/**
 * As acr-h3-request, but with max-bytes >= 0 a response whose DATA payload exceeds max-bytes is refused while
 * it streams in: only its stream is cancelled (H3_REQUEST_CANCELLED) and nil is returned, so the shared QUIC
 * connection keeps serving concurrent and later requests. A timed-out request is cancelled the same way.
 */
/** @param {AcrH3__H3Client} cl @param {string} method @param {string} path @param {readonly [string, string][]} headers @param {string} body @param {bigint} tmo @param {bigint} maxBytes @caps (!io !actors) @returns {(AcrH3__H3Response | null)} */
function acr_h3__acrH3RequestCap(cl, method, path, headers, body, tmo, maxBytes) {
  const __xar_m = acr_h3__acrH3RequestCapResult(cl, method, path, headers, body, tmo, maxBytes);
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
/** @param {AcrH3__H3Client} cl @param {string} method @param {string} path @param {readonly [string, string][]} headers @param {string} body @param {bigint} tmo @param {bigint} maxBytes @caps (!io !actors) @returns {res.Result<AcrH3__H3Response, string>} */
function acr_h3__acrH3RequestCapResult(cl, method, path, headers, body, tmo, maxBytes) {
  const c = acr_h3__h3clientConn(cl);
  const qon = acr_h3__h3clientQpack(cl);
  const base = [
    cons(":method", method),
    cons(":scheme", "https"),
    cons(":authority", acr_h3__h3clientHost(cl)),
    cons(":path", path)
  ];
  const tail_2 = ((al_len(body) > 0n) ? [cons("content-length", al_str(al_len(body)))] : null);
  const fields = (
    (headers === null)
      ? ((tail_2 === null) ? base : append(base, tail_2))
      : append(base, acr_h3__userHeaders(acr_h3__lowerHeaders(headers, null), null), tail_2)
  );
  const tmoC = acr_h3__h3ClampMs(tmo);
  const deadline = al_wrap((sysTimeNs() + al_wrap((tmoC * 1000000n))));
  const sc0 = acr_h3__makeH3scan(-1n, 0n, 0n, "", acr_h3__ignorableFrameLimit(), 0n, 0n);
  if ((!al_truthy(qon))) {
    const wire = acr_h3__h3EncodeFrames(cons(AcrH3__H3Headers(acr_h3__qpackEncodeFieldSection(fields)), acr_h3__dataFrames(body, 0n, null)));
    const r0 = q.quicStreamRpc(c, wire, tmoC);
    if ((r0 === null)) {
      return res.err(sym("transport"));
    } else {
      const sid = head(r0);
      const first = head(tail(r0));
      return acr_h3__finishResponse(cl, sid, acr_h3__readResponse(c, sid, [first], al_len(first), acr_h3__scanChunk(sc0, first, 0n), tail(tail(r0)), maxBytes, deadline), al_equal(method, "HEAD"), deadline);
    }
  } else if ((acr_h3__acrH3Goaway(cl) >= 0n)) {
    return res.err(sym("transport"));
  } else {
    const sid = q.quicOpenStream(c, true);
    if ((sid < 0n)) {
      return res.err(sym("transport"));
    } else {
      const hblk = acr_h3__qpackRpcEnc(acr_h3__h3clientCtl(cl), sid, fields);
      const wire = acr_h3__h3EncodeFrames(cons(AcrH3__H3Headers(hblk), acr_h3__dataFrames(body, 0n, null)));
      const _s = q.quicStreamSendAsync(c, sid, wire, true);
      return acr_h3__finishResponse(cl, sid, acr_h3__readResponse(c, sid, [""], 0n, sc0, null, maxBytes, deadline), al_equal(method, "HEAD"), deadline);
    }
  }
}

/**
 * Parse the response or return a stream-local error. Only framing violations close the connection. Dynamic-QPACK
 * decodes share the request deadline, and a parse cut short by it reports 'timeout.
 */
// local
/** @param {AcrH3__H3Client} cl @param {bigint} sid @param {[string, string]} rr @param {boolean} head_2 @param {bigint} deadline @caps (!io !actors) @returns {res.Result<AcrH3__H3Response, string>} */
function acr_h3__finishResponse(cl, sid, rr, head_2, deadline) {
  const c = acr_h3__h3clientConn(cl);
  const qon = acr_h3__h3clientQpack(cl);
  const tag = rr[0];
  const parsed = (
    al_eq(tag, sym("ok"))
      ? acr_h3__parseMessageOpt(rr[1], sid, acr_h3__h3clientCtl(cl), true, qon, deadline)
      : acr_h3__makeH3parsed(0n, null, -1n, "")
  );
  const code = acr_h3__h3parsedCode(parsed);
  const pr = acr_h3__parsedResponse(parsed, head_2);
  if ((code > 0n)) {
    q.quicClose(c, code, "frame not allowed on request stream");
    return res.err(sym("invalid-response"));
  } else if ((!(pr === null))) {
    return res.ok(pr);
  } else {
    if (al_truthy(qon)) {
      send(acr_h3__h3clientCtl(cl), AcrH3__H3QpackCancel(sid));
    }
    if (al_eq(tag, sym("frame-budget"))) {
      acr_h3__cancelStream(c, sid, 263n);
    } else if ((al_eq(tag, sym("too-large")) || al_eq(tag, sym("timeout")))) {
      acr_h3__cancelStream(c, sid, 268n);
    } else {
      null;
    }
    return res.err(((!(al_eq(tag, sym("ok")))) ? tag : ((code < 0n) ? sym("timeout") : sym("invalid-response"))));
  }
}

/** Close the client: GOAWAY on the control stream, stop the helper (consuming its DOWN), then close QUIC. */
/** @param {AcrH3__H3Client} cl @caps (!io !actors) @returns {boolean} */
function acr_h3__acrH3Close(cl) {
  const c = acr_h3__h3clientConn(cl);
  const ctl = acr_h3__h3clientCtl(cl);
  if (al_truthy(acr_h3____acr_rt_pid_alive(ctl))) {
    const tag = sysTimeNs();
    q.quicStreamSend(c, acr_h3__h3clientCtlSid(cl), acr_h3__h3EncodeFrame(AcrH3__H3Goaway(0n)), null);
    monitor(ctl);
    send(ctl, AcrH3__H3Stop(self(), tag));
    const __xar_msg = recvTimeout(2000n); // recv-match
    if (__xar_msg === null) {
      null;
    } else {
      const __xar_m = __xar_msg[1];
      if (((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrH3__H3Ok") &&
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

