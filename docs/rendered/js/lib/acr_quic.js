// [Alien pure view (js) | 218 fns, 16 structs | 73 effectful]
// effects: spawn=6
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

// module acr_quic

// export: quicconfig, quicidentity, quicconn, quiclistener, quicstats, qkeys, qhdr, qpacket, qframe, fpadding, fping, fack, fresetstream, fstopsending, fcrypto, fnewtoken, fstream, fmaxdata, fmaxstreamdata, fmaxstreams, fblocked, fnewconnid, fretireconnid, fpathchallenge, fpathresponse, fconnclose, fhandshakedone, qmsg, qreply, qrbool, qrint, qrdata, qrconn, qrinfo, qrpair, qrrpc, make-quicconfig, quicconfig-alpn, quicconfig-drop-every, quicconfig-pub, quicconfig-max-dgram, quicidentity-seed, quicidentity-pub, make-qkeys, qkeys-key, qkeys-iv, qkeys-hp, qhdr-long, qhdr-ptype, qhdr-dcid, qhdr-scid, qhdr-token, qhdr-pnoff, qhdr-end, qpacket-pn, qpacket-payload, make-quicconn, quicconn-pid, quicconn-client, quiclistener-port, quicstats-state, quicstats-cwnd, quicstats-ssthresh, quicstats-bif, quicstats-sent, quicstats-recv, quicstats-lost, quicstats-retx, quicstats-dropped, quicstats-srtt-us, quicstats-peer-code, quicstats-local-code, quicstats-streams, quicstats-dcid, quic-hex, quic-unhex, quic-vlq-len, quic-vlq-encode, quic-vlq-decode, quic-vlq-decode-min, quic-pn-encode-len, quic-pn-decode, quic-encode-frame, quic-encode-frames, quic-decode-frames, quic-parse-header, quic-unprotect, quic-protect-long, quic-protect-short, quic-initial-secrets, quic-derive-keys, quic-derive-aes128-keys, quic-derive-keys-for, quic-new-identity, quic-server-config, quic-client-config, quic-config-with-drop, quic-config-with-windows, quic-config-with-max-datagram, quic-listen, quic-listen-cipher, quic-listen-no-mig, quic-listener-port, quic-listener-conns, quic-accept, quic-accept-async, quic-listener-close, quic-pn-window-add, quic-pn-window-dup, quic-debug-frames, quic-debug-dgrams, quic-debug-acks, quic-debug-mig, quic-debug-ku, quic-debug-abort, quic-connect, quic-connect-cipher, quic-migrate, quic-open-stream, quic-stream-send, quic-stream-send-async, quic-open-send, quic-stream-rpc, quic-set-goaway, quic-stream-recv, quic-stream-reset, quic-stream-abort, quic-accept-stream, quic-accept-stream-async, quic-accept-stream-data-async, quic-close, quic-stats, quic-key-update, quic-key-phase, quic-gso-stats

// import acr_net

// import acr_tls as tls

// import acr_quic_wire

// import acr_quic_crypto as qc

// import acr_quic_cc as qcc

// import acr_quic_tx as qtx

/**
 * 1. Wire re-exports: hex, RFC 9000 Section 16 varints & Section 17.1 packet numbers
 * Lowercase hex encoding of a byte string, used by tests and diagnostics.
 */
/** @param {string} s @returns {string} */
function acr_quic__quicHex(s) {
  return hexLoop(s, al_wrap((al_len(s) - 1n)), null);
}

/** Decode a hex string to bytes, or nil for odd length or invalid digits. */
/** @param {string} s @returns {(string | null)} */
function acr_quic__quicUnhex(s) {
  return unhex(s);
}

/** Minimal encoded size of v in bytes (1, 2, 4 or 8). */
/** @param {bigint} v @returns {bigint} */
function acr_quic__quicVlqLen(v) {
  return vlqLen(v);
}

/** Minimal varint encoding of v, or nil when v is negative or above the fixnum ceiling. */
/** @param {bigint} v @returns {(string | null)} */
function acr_quic__quicVlqEncode(v) {
  return vlqEncode(v);
}

/** Decode a varint at off as (value . next-offset), or nil when truncated or overflowing. */
/** @param {string} s @param {bigint} off @returns {([bigint, bigint] | null)} */
function acr_quic__quicVlqDecode(s, off) {
  return vlqDecode(s, off);
}

/** Like quic-vlq-decode but also rejects non-minimal encodings (required for frame types). */
/** @param {string} s @param {bigint} off @returns {([bigint, bigint] | null)} */
function acr_quic__quicVlqDecodeMin(s, off) {
  return vlqDecodeMin(s, off);
}

/** Bytes needed to encode pn so the peer can recover it given our largest acknowledged packet. */
/** @param {bigint} pn @param {bigint} largestAcked @returns {bigint} */
function acr_quic__quicPnEncodeLen(pn, largestAcked) {
  return pnEncodeLen(pn, largestAcked);
}

/** Recover a full packet number from its truncated nbits encoding (RFC 9000 Appendix A.3). */
/** @param {bigint} largest @param {bigint} truncated @param {bigint} nbits @returns {bigint} */
function acr_quic__quicPnDecode(largest, truncated, nbits) {
  return pnDecode(largest, truncated, nbits);
}

/**
 * QUIC frames; FAck ranges are descending (largest . smallest) pairs, FBlocked kind is the
 * wire type 0x14..0x17 (DATA_BLOCKED, STREAM_DATA_BLOCKED, STREAMS_BLOCKED bidi/uni).
 */
/** @typedef {{ tag: "AcrQuic__FPadding", n: bigint } | { tag: "AcrQuic__FPing" } | { tag: "AcrQuic__FAck", delay: bigint, ranges: readonly [bigint, bigint][] } | { tag: "AcrQuic__FResetStream", sid: bigint, code: bigint, final: bigint } | { tag: "AcrQuic__FStopSending", sid: bigint, code: bigint } | { tag: "AcrQuic__FCrypto", off: bigint, data: string } | { tag: "AcrQuic__FNewToken", token: string } | { tag: "AcrQuic__FStream", sid: bigint, off: bigint, data: string, fin: boolean } | { tag: "AcrQuic__FMaxData", limit: bigint } | { tag: "AcrQuic__FMaxStreamData", sid: bigint, limit: bigint } | { tag: "AcrQuic__FMaxStreams", bidi: boolean, limit: bigint } | { tag: "AcrQuic__FBlocked", kind: bigint, sid: bigint, limit: bigint } | { tag: "AcrQuic__FNewConnId", seq: bigint, retire: bigint, cid: string, token: string } | { tag: "AcrQuic__FRetireConnId", seq: bigint } | { tag: "AcrQuic__FPathChallenge", data: string } | { tag: "AcrQuic__FPathResponse", data: string } | { tag: "AcrQuic__FConnClose", app: boolean, code: bigint, ftype: bigint, reason: string } | { tag: "AcrQuic__FHandshakeDone" }} AcrQuic__QFrame */
/** @param {bigint} n @returns {AcrQuic__QFrame} */
function AcrQuic__FPadding(n) { return { tag: "AcrQuic__FPadding", n }; }
/** @returns {AcrQuic__QFrame} */
function AcrQuic__FPing() { return { tag: "AcrQuic__FPing" }; }
/** @param {bigint} delay @param {readonly [bigint, bigint][]} ranges @returns {AcrQuic__QFrame} */
function AcrQuic__FAck(delay, ranges) { return { tag: "AcrQuic__FAck", delay, ranges }; }
/** @param {bigint} sid @param {bigint} code @param {bigint} final @returns {AcrQuic__QFrame} */
function AcrQuic__FResetStream(sid, code, final) { return { tag: "AcrQuic__FResetStream", sid, code, final }; }
/** @param {bigint} sid @param {bigint} code @returns {AcrQuic__QFrame} */
function AcrQuic__FStopSending(sid, code) { return { tag: "AcrQuic__FStopSending", sid, code }; }
/** @param {bigint} off @param {string} data @returns {AcrQuic__QFrame} */
function AcrQuic__FCrypto(off, data) { return { tag: "AcrQuic__FCrypto", off, data }; }
/** @param {string} token @returns {AcrQuic__QFrame} */
function AcrQuic__FNewToken(token) { return { tag: "AcrQuic__FNewToken", token }; }
/** @param {bigint} sid @param {bigint} off @param {string} data @param {boolean} fin @returns {AcrQuic__QFrame} */
function AcrQuic__FStream(sid, off, data, fin) { return { tag: "AcrQuic__FStream", sid, off, data, fin }; }
/** @param {bigint} limit @returns {AcrQuic__QFrame} */
function AcrQuic__FMaxData(limit) { return { tag: "AcrQuic__FMaxData", limit }; }
/** @param {bigint} sid @param {bigint} limit @returns {AcrQuic__QFrame} */
function AcrQuic__FMaxStreamData(sid, limit) { return { tag: "AcrQuic__FMaxStreamData", sid, limit }; }
/** @param {boolean} bidi @param {bigint} limit @returns {AcrQuic__QFrame} */
function AcrQuic__FMaxStreams(bidi, limit) { return { tag: "AcrQuic__FMaxStreams", bidi, limit }; }
/** @param {bigint} kind @param {bigint} sid @param {bigint} limit @returns {AcrQuic__QFrame} */
function AcrQuic__FBlocked(kind, sid, limit) { return { tag: "AcrQuic__FBlocked", kind, sid, limit }; }
/** @param {bigint} seq @param {bigint} retire @param {string} cid @param {string} token @returns {AcrQuic__QFrame} */
function AcrQuic__FNewConnId(seq, retire, cid, token) { return { tag: "AcrQuic__FNewConnId", seq, retire, cid, token }; }
/** @param {bigint} seq @returns {AcrQuic__QFrame} */
function AcrQuic__FRetireConnId(seq) { return { tag: "AcrQuic__FRetireConnId", seq }; }
/** @param {string} data @returns {AcrQuic__QFrame} */
function AcrQuic__FPathChallenge(data) { return { tag: "AcrQuic__FPathChallenge", data }; }
/** @param {string} data @returns {AcrQuic__QFrame} */
function AcrQuic__FPathResponse(data) { return { tag: "AcrQuic__FPathResponse", data }; }
/** @param {boolean} app @param {bigint} code @param {bigint} ftype @param {string} reason @returns {AcrQuic__QFrame} */
function AcrQuic__FConnClose(app, code, ftype, reason) { return { tag: "AcrQuic__FConnClose", app, code, ftype, reason }; }
/** @returns {AcrQuic__QFrame} */
function AcrQuic__FHandshakeDone() { return { tag: "AcrQuic__FHandshakeDone" }; }

/** STREAM frame header (type with OFF/LEN/FIN bits, stream id, optional offset, explicit length). */
// local
/** @param {bigint} sid @param {bigint} off @param {bigint} n @param {boolean} fin @returns {string} */
function acr_quic__streamHdr(sid, off, n, fin) {
  return (b1((10n | (((off > 0n) ? 4n : 0n) | (al_truthy(fin) ? 1n : 0n)))) + vlq(sid) + ((off > 0n) ? vlq(off) : "") + vlq(n));
}

/** Wire encoding of one frame; STREAM frames always carry an explicit length. */
/** @param {AcrQuic__QFrame} f @returns {string} */
function acr_quic__quicEncodeFrame(f) {
  const __xar_m = f;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FPadding")) {
    const n = __xar_m.n;
    return zeros(n);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FPing")) {
    return b1(1n);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FAck")) {
    const delay = __xar_m.delay;
    const rs = __xar_m.ranges;
    return encAck(delay, rs);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FResetStream")) {
    const sid = __xar_m.sid;
    const code = __xar_m.code;
    const fin = __xar_m.final;
    return (b1(4n) + vlq(sid) + vlq(code) + vlq(fin));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FStopSending")) {
    const sid = __xar_m.sid;
    const code = __xar_m.code;
    return (b1(5n) + vlq(sid) + vlq(code));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FCrypto")) {
    const off = __xar_m.off;
    const d = __xar_m.data;
    return (b1(6n) + vlq(off) + vlq(al_len(d)) + d);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FNewToken")) {
    const tk = __xar_m.token;
    return (b1(7n) + vlq(al_len(tk)) + tk);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FStream")) {
    const sid = __xar_m.sid;
    const off = __xar_m.off;
    const d = __xar_m.data;
    const fin = __xar_m.fin;
    return (acr_quic__streamHdr(sid, off, al_len(d), fin) + d);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FMaxData")) {
    const n = __xar_m.limit;
    return (b1(16n) + vlq(n));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FMaxStreamData")) {
    const sid = __xar_m.sid;
    const n = __xar_m.limit;
    return (b1(17n) + vlq(sid) + vlq(n));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FMaxStreams")) {
    const bidi = __xar_m.bidi;
    const n = __xar_m.limit;
    return (b1((al_truthy(bidi) ? 18n : 19n)) + vlq(n));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FBlocked")) {
    const kind = __xar_m.kind;
    const sid = __xar_m.sid;
    const n = __xar_m.limit;
    if ((kind === 21n)) {
      return (b1(21n) + vlq(sid) + vlq(n));
    } else {
      return (b1(kind) + vlq(n));
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FNewConnId")) {
    const seq = __xar_m.seq;
    const ret = __xar_m.retire;
    const cid = __xar_m.cid;
    const tok = __xar_m.token;
    return (b1(24n) + vlq(seq) + vlq(ret) + b1(al_len(cid)) + cid + tok);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FRetireConnId")) {
    const seq = __xar_m.seq;
    return (b1(25n) + vlq(seq));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FPathChallenge")) {
    const d = __xar_m.data;
    return (b1(26n) + d);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FPathResponse")) {
    const d = __xar_m.data;
    return (b1(27n) + d);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FConnClose")) {
    const app = __xar_m.app;
    const code = __xar_m.code;
    const ft = __xar_m.ftype;
    const reason = __xar_m.reason;
    return (b1((al_truthy(app) ? 29n : 28n)) + vlq(code) + (al_truthy(app) ? "" : vlq(ft)) + vlq(al_len(reason)) + reason);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FHandshakeDone")) {
    return b1(30n);
  }
  return null;
}

/** Encode frames into chunks, preserving order; STREAM payloads join the final concat uncopied. */
// local
/** @param {readonly AcrQuic__QFrame[]} fs @param {readonly string[]} acc @returns {string} */
function acr_quic__encFramesLoop(fs, acc) {
  if ((fs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return acr_quic__encFramesLoop(tail(fs), (() => {
      const __xar_m = head(fs);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FStream")) {
        const sid = __xar_m.sid;
        const off = __xar_m.off;
        const d = __xar_m.data;
        const fin = __xar_m.fin;
        return cons(d, cons(acr_quic__streamHdr(sid, off, al_len(d), fin), acc));
      }
      const f = __xar_m;
      return cons(acr_quic__quicEncodeFrame(f), acc);
    })());
  }
}

/** Concatenated wire encoding of a frame list (fast path for single-frame packets). */
/** @param {readonly AcrQuic__QFrame[]} fs @returns {string} */
function acr_quic__quicEncodeFrames(fs) {
  if ((fs === null)) {
    return "";
  } else if ((tail(fs) === null)) {
    return acr_quic__quicEncodeFrame(head(fs));
  } else {
    return acr_quic__encFramesLoop(fs, null);
  }
}

/** Decode an ACK frame body (ECN counts are parsed and discarded for type 0x03). */
// local
/** @param {string} s @param {bigint} p @param {bigint} end @param {boolean} ecn @returns {([AcrQuic__QFrame, bigint] | null)} */
function acr_quic__decAck(s, p, end, ecn) {
  const r = decAckRaw(s, p, end, ecn);
  if ((r === null)) {
    return null;
  } else {
    return cons(AcrQuic__FAck(head(head(r)), tail(head(r))), tail(r));
  }
}

/** Decode a STREAM frame body using the OFF/LEN/FIN bits of its type byte. */
// local
/** @param {string} s @param {bigint} p @param {bigint} end @param {bigint} ft @returns {([AcrQuic__QFrame, bigint] | null)} */
function acr_quic__decStream(s, p, end, ft) {
  const r = decStreamRaw(s, p, end, ft);
  if ((r === null)) {
    return null;
  } else {
    return cons(
      AcrQuic__FStream(head(head(head(r))), tail(head(head(r))), head(tail(head(r))), tail(tail(head(r)))),
      tail(r)
    );
  }
}

/** Decode a CONNECTION_CLOSE body (transport 0x1c carries the offending frame type). */
// local
/** @param {string} s @param {bigint} p @param {bigint} end @param {boolean} app @returns {([AcrQuic__QFrame, bigint] | null)} */
function acr_quic__decClose(s, p, end, app) {
  const r = decCloseRaw(s, p, end, app);
  if ((r === null)) {
    return null;
  } else {
    return cons(AcrQuic__FConnClose(app, head(head(head(r))), tail(head(head(r))), tail(head(r))), tail(r));
  }
}

/** Decode a frame whose body is n varints, building it with mk. */
// local
/** @param {string} s @param {bigint} p @param {bigint} end @param {bigint} n @param {((a0: readonly bigint[]) => AcrQuic__QFrame)} mk @returns {([AcrQuic__QFrame, bigint] | null)} */
function acr_quic__decInts(s, p, end, n, mk) {
  const r = vlqs(s, p, end, n, null);
  if ((r === null)) {
    return null;
  } else {
    return cons(mk(head(r)), tail(r));
  }
}

/** Decode the body of a non-PADDING frame of wire type ft starting at p. */
// local
/** @param {string} s @param {bigint} p @param {bigint} end @param {bigint} ft @returns {([AcrQuic__QFrame, bigint] | null)} */
function acr_quic__decFrame(s, p, end, ft) {
  if ((ft === 1n)) {
    return cons(AcrQuic__FPing(), p);
  } else if (((ft === 2n) || (ft === 3n))) {
    return acr_quic__decAck(s, p, end, al_bool((ft === 3n)));
  } else if ((ft === 4n)) {
    return acr_quic__decInts(s, p, end, 3n, ((v) => {
      return AcrQuic__FResetStream(nth(0n, v), nth(1n, v), nth(2n, v));
    }));
  } else if ((ft === 5n)) {
    return acr_quic__decInts(s, p, end, 2n, ((v) => {
      return AcrQuic__FStopSending(nth(0n, v), nth(1n, v));
    }));
  } else if ((ft === 6n)) {
    if ((!(al_truthy(vlqOk(s, p, end))))) {
      return null;
    } else {
      const rs = decLenbytes(s, al_wrap((p + vlqSizeAt(s, p))), end);
      if (((rs === null) || (vlqAt(s, p) > al_wrap((vlqCeiling() - al_len(head(rs))))))) {
        return null;
      } else {
        return cons(AcrQuic__FCrypto(vlqAt(s, p), head(rs)), tail(rs));
      }
    }
  } else if ((ft === 7n)) {
    const rs = decLenbytes(s, p, end);
    if (((rs === null) || (al_len(head(rs)) === 0n))) {
      return null;
    } else {
      return cons(AcrQuic__FNewToken(head(rs)), tail(rs));
    }
  } else if (((ft >= 8n) && (ft <= 15n))) {
    return acr_quic__decStream(s, p, end, ft);
  } else if ((ft === 16n)) {
    return acr_quic__decInts(s, p, end, 1n, ((v) => {
      return AcrQuic__FMaxData(nth(0n, v));
    }));
  } else if ((ft === 17n)) {
    return acr_quic__decInts(s, p, end, 2n, ((v) => {
      return AcrQuic__FMaxStreamData(nth(0n, v), nth(1n, v));
    }));
  } else if (((ft === 18n) || (ft === 19n))) {
    const r = streamCountAt(s, p, end);
    if ((r === null)) {
      return null;
    } else {
      return cons(AcrQuic__FMaxStreams(al_bool((ft === 18n)), head(r)), tail(r));
    }
  } else if ((ft === 21n)) {
    return acr_quic__decInts(s, p, end, 2n, ((v) => {
      return AcrQuic__FBlocked(21n, nth(0n, v), nth(1n, v));
    }));
  } else if ((ft === 20n)) {
    return acr_quic__decInts(s, p, end, 1n, ((v) => {
      return AcrQuic__FBlocked(20n, 0n, nth(0n, v));
    }));
  } else if (((ft === 22n) || (ft === 23n))) {
    const r = streamCountAt(s, p, end);
    if ((r === null)) {
      return null;
    } else {
      return cons(AcrQuic__FBlocked(ft, 0n, head(r)), tail(r));
    }
  } else if ((ft === 24n)) {
    const r = decNewCidRaw(s, p, end);
    if ((r === null)) {
      return null;
    } else {
      return cons(
        AcrQuic__FNewConnId(head(head(r)), tail(head(r)), head(head(tail(r))), tail(head(tail(r)))),
        tail(tail(r))
      );
    }
  } else if ((ft === 25n)) {
    if ((!(al_truthy(vlqOk(s, p, end))))) {
      return null;
    } else {
      return cons(AcrQuic__FRetireConnId(vlqAt(s, p)), al_wrap((p + vlqSizeAt(s, p))));
    }
  } else if (((ft === 26n) || (ft === 27n))) {
    if ((al_wrap((p + 8n)) > end)) {
      return null;
    } else {
      return cons(
        (
          (ft === 26n)
            ? AcrQuic__FPathChallenge(al_sub(s, p, al_wrap((p + 8n))))
            : AcrQuic__FPathResponse(al_sub(s, p, al_wrap((p + 8n))))
        ),
        al_wrap((p + 8n))
      );
    }
  } else if (((ft === 28n) || (ft === 29n))) {
    return acr_quic__decClose(s, p, end, al_bool((ft === 29n)));
  } else if ((ft === 30n)) {
    return cons(AcrQuic__FHandshakeDone(), p);
  } else {
    return null;
  }
}

/** Decode frames until end; frame types must be minimally encoded and fully present. */
// local
/** @param {string} s @param {bigint} off @param {bigint} end @param {readonly AcrQuic__QFrame[]} acc @returns {(readonly AcrQuic__QFrame[] | null)} */
function acr_quic__decFramesLoop(s, off, end, acc) {
  if ((off >= end)) {
    return reverse(acc);
  } else if ((!(al_truthy(vlqOk(s, off, end))))) {
    return null;
  } else {
    const ft = vlqAt(s, off);
    const sz = vlqSizeAt(s, off);
    if ((!(sz === acr_quic__quicVlqLen(ft)))) {
      return null;
    } else if ((ft === 0n)) {
      const stop = zeroRun(s, off, end);
      return acr_quic__decFramesLoop(s, stop, end, cons(AcrQuic__FPadding(al_wrap((stop - off))), acc));
    } else {
      const r = acr_quic__decFrame(s, al_wrap((off + sz)), end, ft);
      if ((r === null)) {
        return null;
      } else {
        return acr_quic__decFramesLoop(s, tail(r), end, cons(head(r), acc));
      }
    }
  }
}

/** Decode a packet payload into frames, or nil when empty or malformed (FRAME_ENCODING_ERROR). */
/** @param {string} payload @returns {(readonly AcrQuic__QFrame[] | null)} */
function acr_quic__quicDecodeFrames(payload) {
  if ((al_len(payload) === 0n)) {
    return null;
  } else {
    return acr_quic__decFramesLoop(payload, 0n, al_len(payload), null);
  }
}

/** True when a frame obliges the peer to acknowledge its packet. */
// local
/** @param {AcrQuic__QFrame} f @returns {boolean} */
function acr_quic__frameEliciting(f) {
  const __xar_m = f;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FPadding")) {
    return null;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FAck")) {
    return null;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FConnClose")) {
    return null;
  }
  return true;
}

/** True when any frame in fs is ack-eliciting. */
// local
/** @param {readonly AcrQuic__QFrame[]} fs @returns {boolean} */
function acr_quic__framesEliciting(fs) {
  if ((fs === null)) {
    return null;
  } else if (al_truthy(acr_quic__frameEliciting(head(fs)))) {
    return true;
  } else {
    return acr_quic__framesEliciting(tail(fs));
  }
}

/** Packet protection material for one direction of one packet number space ("" key = absent). */
class AcrQuic__QKeys {
  constructor(key, iv, hp) {
    this.key = key;
    this.iv = iv;
    this.hp = hp;
    Object.freeze(this);
  }
}

/** Parsed but still protected packet header; pnoff and end are offsets into the packet bytes. */
class AcrQuic__QHdr {
  constructor(long, ptype, dcid, scid, token, pnoff, end) {
    this.long = long;
    this.ptype = ptype;
    this.dcid = dcid;
    this.scid = scid;
    this.token = token;
    this.pnoff = pnoff;
    this.end = end;
    Object.freeze(this);
  }
}

/** Successfully authenticated packet: full packet number, plaintext payload, unmasked first byte. */
class AcrQuic__QPacket {
  constructor(pn, payload, first) {
    this.pn = pn;
    this.payload = payload;
    this.first = first;
    Object.freeze(this);
  }
}

/** Absent key material for spaces whose keys are not yet derived or already discarded. */
// local
/** @returns {AcrQuic__QKeys} */
function acr_quic__noKeys() {
  return acr_quic__makeQkeys("", "", "");
}

/** True when the keys can protect packets (16 B AES-128-GCM or 32 B ChaCha20-Poly1305). */
// local
/** @param {AcrQuic__QKeys} k @returns {boolean} */
function acr_quic__keysOk(k) {
  return (
    al_bool((al_len(acr_quic__qkeysKey(k)) === 16n)) ||
    al_bool((al_len(acr_quic__qkeysKey(k)) === 32n))
  );
}

/** Derive ChaCha20-Poly1305 packet keys from a traffic secret with the RFC 9001 labels. */
/** @param {string} secret @returns {AcrQuic__QKeys} */
function acr_quic__quicDeriveKeys(secret) {
  return acr_quic__quicDeriveKeysFor(qc.cipherChacha20Poly1305(), secret);
}

/** Derive RFC 9001 AES-128-GCM packet keys (16-byte key/hp, 12-byte iv) for Initial and TLS_AES_128_GCM_SHA256. */
/** @param {string} secret @returns {AcrQuic__QKeys} */
function acr_quic__quicDeriveAes128Keys(secret) {
  return acr_quic__quicDeriveKeysFor(qc.cipherAes128Gcm(), secret);
}

/** Derive packet keys matching the negotiated TLS 1.3 cipher suite (0x1301 AES-128-GCM or 0x1303 ChaCha20). */
/** @param {bigint} cipher @param {string} secret @returns {AcrQuic__QKeys} */
function acr_quic__quicDeriveKeysFor(cipher, secret) {
  const ks = qc.quicPacketKeys(cipher, secret);
  return acr_quic__makeQkeys(nth(0n, ks), nth(1n, ks), nth(2n, ks));
}

/** RFC 9001 Section 5.2 Initial secrets (client . server) for the client's original DCID. */
/** @param {string} odcid @returns {[string, string]} */
function acr_quic__quicInitialSecrets(odcid) {
  return qtx.initialSecretsRaw(odcid);
}

/** Build a protected 1-RTT short header packet (spin and key phase bits zero). */
/** @param {string} dcid @param {bigint} pn @param {bigint} largestAcked @param {string} payload @param {AcrQuic__QKeys} k @returns {string} */
function acr_quic__quicProtectShort(dcid, pn, largestAcked, payload, k) {
  return qc.protectShortRaw(
    dcid,
    pn,
    largestAcked,
    payload,
    acr_quic__qkeysKey(k),
    acr_quic__qkeysIv(k),
    acr_quic__qkeysHp(k)
  );
}

/** Build a protected long header packet; ptype 0 is Initial (with token) and 2 is Handshake. */
/** @param {bigint} ptype @param {string} dcid @param {string} scid @param {string} token @param {bigint} pn @param {bigint} largestAcked @param {string} payload @param {AcrQuic__QKeys} k @returns {string} */
function acr_quic__quicProtectLong(ptype, dcid, scid, token, pn, largestAcked, payload, k) {
  return qc.protectLongRaw(
    ptype,
    dcid,
    scid,
    token,
    pn,
    largestAcked,
    payload,
    acr_quic__qkeysKey(k),
    acr_quic__qkeysIv(k),
    acr_quic__qkeysHp(k)
  );
}

/**
 * Parse the invariant and version 1 header fields of the first packet in s; short headers use
 * short-dcid-len. Returns nil for malformed, Retry, 0-RTT-less version mismatches and truncation.
 */
/** @param {string} s @param {bigint} shortDcidLen @returns {(AcrQuic__QHdr | null)} */
function acr_quic__quicParseHeader(s, shortDcidLen) {
  const r = parseHdrRaw(s, shortDcidLen);
  if ((r === null)) {
    return null;
  } else {
    return acr_quic__makeQhdr(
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
/** @param {string} pkt @param {AcrQuic__QHdr} h @param {AcrQuic__QKeys} k @param {bigint} largest @returns {(AcrQuic__QPacket | null)} */
function acr_quic__quicUnprotect(pkt, h, k, largest) {
  const r = qc.unprotectRaw(
    pkt,
    acr_quic__qhdrPnoff(h),
    acr_quic__qhdrEnd(h),
    acr_quic__qhdrLong(h),
    acr_quic__qkeysKey(k),
    acr_quic__qkeysIv(k),
    acr_quic__qkeysHp(k),
    largest
  );
  if ((r === null)) {
    return null;
  } else {
    return acr_quic__makeQpacket(head(r), head(tail(r)), tail(tail(r)));
  }
}

/** Header protection removal and AEAD authentication under negotiated suite cs, leaving reserved bits to the caller. */
// local
/** @param {bigint} cs @param {string} pkt @param {AcrQuic__QHdr} h @param {AcrQuic__QKeys} k @param {bigint} largest @returns {(AcrQuic__QPacket | null)} */
function acr_quic__unprotectAny(cs, pkt, h, k, largest) {
  const r = qc.unprotectRawAnyFor(
    cs,
    pkt,
    acr_quic__qhdrPnoff(h),
    acr_quic__qhdrEnd(h),
    acr_quic__qhdrLong(h),
    acr_quic__qkeysKey(k),
    acr_quic__qkeysIv(k),
    acr_quic__qkeysHp(k),
    largest
  );
  if ((r === null)) {
    return null;
  } else {
    return acr_quic__makeQpacket(head(r), head(tail(r)), tail(tail(r)));
  }
}

/**
 * Endpoint configuration: Ed25519 seed (server), server public key (server) or pinned key (client,
 * "" accepts any key that proves possession), ALPN, simulated loss, idle timeout, flow control
 * windows and peer stream limit (high bits 30..40 of max-streams store optional max-dgram 1200..1452).
 */
class AcrQuic__QuicConfig {
  constructor(seed, pub, alpn, dropEvery, idleMs, maxData, maxStreamData, maxStreams) {
    this.seed = seed;
    this.pub = pub;
    this.alpn = alpn;
    this.dropEvery = dropEvery;
    this.idleMs = idleMs;
    this.maxData = maxData;
    this.maxStreamData = maxStreamData;
    this.maxStreams = maxStreams;
    Object.freeze(this);
  }
}

/** Unpacked peer stream limit from QuicConfig, clamped safely below 2^30 (0..1073741823). */
// local
/** @param {AcrQuic__QuicConfig} c @returns {bigint} */
function acr_quic__cfgMaxStreams(c) {
  const v = acr_quic__quicconfigMaxStreams(c);
  if ((v >= 0n)) {
    return imin(1073741823n, v);
  } else if (((v <= -1288490188800n) && (v >= -1560146870271n))) {
    return (al_wrap((0n - v)) & 1073741823n);
  } else {
    return 0n;
  }
}

/** Configured maximum 1-RTT UDP datagram size (1200..1452 bytes; defaults to RFC 9000 Section 14 safe 1200). */
/** @param {AcrQuic__QuicConfig} c @returns {bigint} */
function acr_quic__quicconfigMaxDgram(c) {
  const v = acr_quic__quicconfigMaxStreams(c);
  if (((v <= -1288490188800n) && (v >= -1560146870271n))) {
    return (al_wrap((0n - v)) >> 30n);
  } else {
    return 1200n;
  }
}

/** Server Ed25519 identity: 32-byte private seed and raw public key. */
class AcrQuic__QuicIdentity {
  constructor(seed, pub) {
    this.seed = seed;
    this.pub = pub;
    Object.freeze(this);
  }
}

/**
 * Snapshot of connection state: state 0 handshake, 1 established, 2 closing, 3 draining/closed;
 * close codes are -1 until a CONNECTION_CLOSE is received (peer) or sent (local).
 */
class AcrQuic__QuicStats {
  constructor(state, cwnd, ssthresh, bif, sent, recv, lost, retx, dropped, srttUs, peerCode, localCode, streams, dcid) {
    this.state = state;
    this.cwnd = cwnd;
    this.ssthresh = ssthresh;
    this.bif = bif;
    this.sent = sent;
    this.recv = recv;
    this.lost = lost;
    this.retx = retx;
    this.dropped = dropped;
    this.srttUs = srttUs;
    this.peerCode = peerCode;
    this.localCode = localCode;
    this.streams = streams;
    this.dcid = dcid;
    Object.freeze(this);
  }
}

/** Mailbox protocol of the QUIC endpoint (listener) and connection actors. */
/** @typedef {{ _tag: "AcrQuic__QDgram", data: string, ip: string, port: bigint } | { _tag: "AcrQuic__QDgrams", items: readonly [string, [string, readonly bigint[]]][] } | { _tag: "AcrQuic__QOpen", reply: Pid<AcrQuic__QReply>, tag: bigint, bidi: boolean } | { _tag: "AcrQuic__QSend", reply: Pid<AcrQuic__QReply>, tag: bigint, sid: bigint, data: string, fin: boolean } | { _tag: "AcrQuic__QSendAsync", sid: bigint, data: string, fin: boolean } | { _tag: "AcrQuic__QSendPart", sid: bigint, data: string } | { _tag: "AcrQuic__QOpenSend", reply: Pid<AcrQuic__QReply>, tag: bigint, bidi: boolean, data: string, fin: boolean } | { _tag: "AcrQuic__QOpenBuf", reply: Pid<AcrQuic__QReply>, tag: bigint, data: string } | { _tag: "AcrQuic__QSendRecv", reply: Pid<AcrQuic__QReply>, tag: bigint, sid: bigint, data: string, tmo: bigint } | { _tag: "AcrQuic__QOpenSendRecv", reply: Pid<AcrQuic__QReply>, tag: bigint, data: string, tmo: bigint } | { _tag: "AcrQuic__QSetGoaway", reply: Pid<AcrQuic__QReply>, tag: bigint, id: bigint } | { _tag: "AcrQuic__QRecv", reply: Pid<AcrQuic__QReply>, tag: bigint, sid: bigint, tmo: bigint } | { _tag: "AcrQuic__QReset", reply: Pid<AcrQuic__QReply>, tag: bigint, sid: bigint, code: bigint } | { _tag: "AcrQuic__QAbort", sid: bigint, code: bigint } | { _tag: "AcrQuic__QAcceptStream", reply: Pid<AcrQuic__QReply>, tag: bigint, tmo: bigint } | { _tag: "AcrQuic__QAcceptStreamData", reply: Pid<AcrQuic__QReply>, tag: bigint, tmo: bigint } | { _tag: "AcrQuic__QWaitReady", reply: Pid<AcrQuic__QReply>, tag: bigint, tmo: bigint } | { _tag: "AcrQuic__QClose", reply: Pid<AcrQuic__QReply>, tag: bigint, code: bigint, reason: string } | { _tag: "AcrQuic__QMigrate", reply: Pid<AcrQuic__QReply>, tag: bigint } | { _tag: "AcrQuic__QKeyUpdate", reply: Pid<AcrQuic__QReply>, tag: bigint } | { _tag: "AcrQuic__QKuInfo", reply: Pid<AcrQuic__QReply>, tag: bigint } | { _tag: "AcrQuic__QGsoInfo", reply: Pid<AcrQuic__QReply>, tag: bigint } | { _tag: "AcrQuic__QInfo", reply: Pid<AcrQuic__QReply>, tag: bigint } | { _tag: "AcrQuic__QConnUp", conn: Pid<AcrQuic__QMsg> } | { _tag: "AcrQuic__QConnDown", cids: readonly string[] } | { _tag: "AcrQuic__QRegCids", conn: Pid<AcrQuic__QMsg>, cids: readonly string[] } | { _tag: "AcrQuic__QAccept", reply: Pid<AcrQuic__QReply>, tag: bigint, tmo: bigint } | { _tag: "AcrQuic__QStop", reply: Pid<AcrQuic__QReply>, tag: bigint }} AcrQuic__QMsg */
/** @param {string} data @param {string} ip @param {bigint} port @returns {AcrQuic__QMsg} */
function AcrQuic__QDgram(data, ip, port) { return { _tag: "AcrQuic__QDgram", data, ip, port }; }
/** @param {readonly [string, [string, readonly bigint[]]][]} items @returns {AcrQuic__QMsg} */
function AcrQuic__QDgrams(items) { return { _tag: "AcrQuic__QDgrams", items }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {boolean} bidi @returns {AcrQuic__QMsg} */
function AcrQuic__QOpen(reply, tag, bidi) { return { _tag: "AcrQuic__QOpen", reply, tag, bidi }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {bigint} sid @param {string} data @param {boolean} fin @returns {AcrQuic__QMsg} */
function AcrQuic__QSend(reply, tag, sid, data, fin) { return { _tag: "AcrQuic__QSend", reply, tag, sid, data, fin }; }
/** @param {bigint} sid @param {string} data @param {boolean} fin @returns {AcrQuic__QMsg} */
function AcrQuic__QSendAsync(sid, data, fin) { return { _tag: "AcrQuic__QSendAsync", sid, data, fin }; }
/** @param {bigint} sid @param {string} data @returns {AcrQuic__QMsg} */
function AcrQuic__QSendPart(sid, data) { return { _tag: "AcrQuic__QSendPart", sid, data }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {boolean} bidi @param {string} data @param {boolean} fin @returns {AcrQuic__QMsg} */
function AcrQuic__QOpenSend(reply, tag, bidi, data, fin) { return { _tag: "AcrQuic__QOpenSend", reply, tag, bidi, data, fin }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {string} data @returns {AcrQuic__QMsg} */
function AcrQuic__QOpenBuf(reply, tag, data) { return { _tag: "AcrQuic__QOpenBuf", reply, tag, data }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {bigint} sid @param {string} data @param {bigint} tmo @returns {AcrQuic__QMsg} */
function AcrQuic__QSendRecv(reply, tag, sid, data, tmo) { return { _tag: "AcrQuic__QSendRecv", reply, tag, sid, data, tmo }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {string} data @param {bigint} tmo @returns {AcrQuic__QMsg} */
function AcrQuic__QOpenSendRecv(reply, tag, data, tmo) { return { _tag: "AcrQuic__QOpenSendRecv", reply, tag, data, tmo }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {bigint} id @returns {AcrQuic__QMsg} */
function AcrQuic__QSetGoaway(reply, tag, id) { return { _tag: "AcrQuic__QSetGoaway", reply, tag, id }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {bigint} sid @param {bigint} tmo @returns {AcrQuic__QMsg} */
function AcrQuic__QRecv(reply, tag, sid, tmo) { return { _tag: "AcrQuic__QRecv", reply, tag, sid, tmo }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {bigint} sid @param {bigint} code @returns {AcrQuic__QMsg} */
function AcrQuic__QReset(reply, tag, sid, code) { return { _tag: "AcrQuic__QReset", reply, tag, sid, code }; }
/** @param {bigint} sid @param {bigint} code @returns {AcrQuic__QMsg} */
function AcrQuic__QAbort(sid, code) { return { _tag: "AcrQuic__QAbort", sid, code }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {bigint} tmo @returns {AcrQuic__QMsg} */
function AcrQuic__QAcceptStream(reply, tag, tmo) { return { _tag: "AcrQuic__QAcceptStream", reply, tag, tmo }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {bigint} tmo @returns {AcrQuic__QMsg} */
function AcrQuic__QAcceptStreamData(reply, tag, tmo) { return { _tag: "AcrQuic__QAcceptStreamData", reply, tag, tmo }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {bigint} tmo @returns {AcrQuic__QMsg} */
function AcrQuic__QWaitReady(reply, tag, tmo) { return { _tag: "AcrQuic__QWaitReady", reply, tag, tmo }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {bigint} code @param {string} reason @returns {AcrQuic__QMsg} */
function AcrQuic__QClose(reply, tag, code, reason) { return { _tag: "AcrQuic__QClose", reply, tag, code, reason }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @returns {AcrQuic__QMsg} */
function AcrQuic__QMigrate(reply, tag) { return { _tag: "AcrQuic__QMigrate", reply, tag }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @returns {AcrQuic__QMsg} */
function AcrQuic__QKeyUpdate(reply, tag) { return { _tag: "AcrQuic__QKeyUpdate", reply, tag }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @returns {AcrQuic__QMsg} */
function AcrQuic__QKuInfo(reply, tag) { return { _tag: "AcrQuic__QKuInfo", reply, tag }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @returns {AcrQuic__QMsg} */
function AcrQuic__QGsoInfo(reply, tag) { return { _tag: "AcrQuic__QGsoInfo", reply, tag }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @returns {AcrQuic__QMsg} */
function AcrQuic__QInfo(reply, tag) { return { _tag: "AcrQuic__QInfo", reply, tag }; }
/** @param {Pid<AcrQuic__QMsg>} conn @returns {AcrQuic__QMsg} */
function AcrQuic__QConnUp(conn) { return { _tag: "AcrQuic__QConnUp", conn }; }
/** @param {readonly string[]} cids @returns {AcrQuic__QMsg} */
function AcrQuic__QConnDown(cids) { return { _tag: "AcrQuic__QConnDown", cids }; }
/** @param {Pid<AcrQuic__QMsg>} conn @param {readonly string[]} cids @returns {AcrQuic__QMsg} */
function AcrQuic__QRegCids(conn, cids) { return { _tag: "AcrQuic__QRegCids", conn, cids }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {bigint} tmo @returns {AcrQuic__QMsg} */
function AcrQuic__QAccept(reply, tag, tmo) { return { _tag: "AcrQuic__QAccept", reply, tag, tmo }; }
/** @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @returns {AcrQuic__QMsg} */
function AcrQuic__QStop(reply, tag) { return { _tag: "AcrQuic__QStop", reply, tag }; }

/**
 * Replies to API callers, correlated by the caller's tag. QRData: ok nil means error/reset/closed,
 * ok t with empty data and fin nil means the receive timed out.
 */
/** @typedef {{ _tag: "AcrQuic__QRBool", tag: bigint, ok: boolean } | { _tag: "AcrQuic__QRInt", tag: bigint, v: bigint } | { _tag: "AcrQuic__QRData", tag: bigint, data: string, fin: boolean, ok: boolean } | { _tag: "AcrQuic__QRConn", tag: bigint, conn: (Pid<AcrQuic__QMsg> | null) } | { _tag: "AcrQuic__QRInfo", tag: bigint, info: AcrQuic__QuicStats } | { _tag: "AcrQuic__QRPair", tag: bigint, a: bigint, b: bigint } | { _tag: "AcrQuic__QRRpc", tag: bigint, sid: bigint, data: string, fin: boolean, ok: boolean }} AcrQuic__QReply */
/** @param {bigint} tag @param {boolean} ok @returns {AcrQuic__QReply} */
function AcrQuic__QRBool(tag, ok) { return { _tag: "AcrQuic__QRBool", tag, ok }; }
/** @param {bigint} tag @param {bigint} v @returns {AcrQuic__QReply} */
function AcrQuic__QRInt(tag, v) { return { _tag: "AcrQuic__QRInt", tag, v }; }
/** @param {bigint} tag @param {string} data @param {boolean} fin @param {boolean} ok @returns {AcrQuic__QReply} */
function AcrQuic__QRData(tag, data, fin, ok) { return { _tag: "AcrQuic__QRData", tag, data, fin, ok }; }
/** @param {bigint} tag @param {(Pid<AcrQuic__QMsg> | null)} conn @returns {AcrQuic__QReply} */
function AcrQuic__QRConn(tag, conn) { return { _tag: "AcrQuic__QRConn", tag, conn }; }
/** @param {bigint} tag @param {AcrQuic__QuicStats} info @returns {AcrQuic__QReply} */
function AcrQuic__QRInfo(tag, info) { return { _tag: "AcrQuic__QRInfo", tag, info }; }
/** @param {bigint} tag @param {bigint} a @param {bigint} b @returns {AcrQuic__QReply} */
function AcrQuic__QRPair(tag, a, b) { return { _tag: "AcrQuic__QRPair", tag, a, b }; }
/** @param {bigint} tag @param {bigint} sid @param {string} data @param {boolean} fin @param {boolean} ok @returns {AcrQuic__QReply} */
function AcrQuic__QRRpc(tag, sid, data, fin, ok) { return { _tag: "AcrQuic__QRRpc", tag, sid, data, fin, ok }; }

/** Handle to a QUIC connection actor. */
class AcrQuic__QuicConn {
  constructor(pid, client) {
    this.pid = pid;
    this.client = client;
    Object.freeze(this);
  }
}

/** Handle to a QUIC listener (endpoint actor, bound port and UDP socket handle). */
class AcrQuic__QuicListener {
  constructor(pid, port, fd) {
    this.pid = pid;
    this.port = port;
    this.fd = fd;
    Object.freeze(this);
  }
}

/** Create a fresh server identity from the kernel CSPRNG. */
/** @caps !fs-ro @returns {AcrQuic__QuicIdentity} */
function acr_quic__quicNewIdentity() {
  const cert = tls.acrTlsSelfSignedCert();
  const pub = tls.acrTlsCertPubkey(head(cert));
  if ((pub === null)) {
    throw new Error("acr_quic: identity generation failed");
  } else {
    return acr_quic__makeQuicidentity(tail(cert), pub);
  }
}

/** Server configuration with defaults (30 s idle, 1 MiB connection / 256 KiB stream windows). */
/** @param {AcrQuic__QuicIdentity} id @param {string} alpn @returns {AcrQuic__QuicConfig} */
function acr_quic__quicServerConfig(id, alpn) {
  return acr_quic__makeQuicconfig(
    acr_quic__quicidentitySeed(id),
    acr_quic__quicidentityPub(id),
    alpn,
    0n,
    30000n,
    1048576n,
    262144n,
    100n
  );
}

/** Client configuration pinning the server Ed25519 key (pin "" accepts any authenticated key). */
/** @param {string} pin @param {string} alpn @returns {AcrQuic__QuicConfig} */
function acr_quic__quicClientConfig(pin, alpn) {
  return acr_quic__makeQuicconfig("", pin, alpn, 0n, 30000n, 1048576n, 262144n, 100n);
}

/** Enable deterministic simulated loss of every nth outbound 1-RTT ack-eliciting packet. */
/** @param {AcrQuic__QuicConfig} c @param {bigint} n @returns {AcrQuic__QuicConfig} */
function acr_quic__quicConfigWithDrop(c, n) {
  return acr_quic__quicconfigWithDropEvery(c, n);
}

/** Override the advertised connection and per-stream receive windows. */
/** @param {AcrQuic__QuicConfig} c @param {bigint} maxData @param {bigint} maxStreamData @returns {AcrQuic__QuicConfig} */
function acr_quic__quicConfigWithWindows(c, maxData, maxStreamData) {
  return acr_quic__quicconfigWithMaxStreamData(acr_quic__quicconfigWithMaxData(c, maxData), maxStreamData);
}

/** Opt into a larger validated 1-RTT datagram size (clamped to 1200..1452 bytes). */
/** @param {AcrQuic__QuicConfig} c @param {bigint} n @returns {AcrQuic__QuicConfig} */
function acr_quic__quicConfigWithMaxDatagram(c, n) {
  return acr_quic__quicconfigWithMaxStreams(
    c,
    al_wrap((0n - (acr_quic__cfgMaxStreams(c) | al_wrap((imax(1200n, imin(1452n, n)) << 30n)))))
  );
}

/**
 * One packet number space: numbering, received ranges and replay floor, sent packets, queued frames, CRYPTO
 * stream state (reassembly chunks, contiguous offset, unparsed handshake bytes) and keys.
 */
class AcrQuic__QSpace {
  constructor(nextPn, largestRx, rxRanges, rxFloor, ackPending, largestAcked, sent, pending, cryptoTx, cryptoRx, cryptoRxOff, cryptoBuf, tx, rx) {
    this.nextPn = nextPn;
    this.largestRx = largestRx;
    this.rxRanges = rxRanges;
    this.rxFloor = rxFloor;
    this.ackPending = ackPending;
    this.largestAcked = largestAcked;
    this.sent = sent;
    this.pending = pending;
    this.cryptoTx = cryptoTx;
    this.cryptoRx = cryptoRx;
    this.cryptoRxOff = cryptoRxOff;
    this.cryptoBuf = cryptoBuf;
    this.tx = tx;
    this.rx = rx;
    Object.freeze(this);
  }
}

/** A blocked API call waiting for data (rpc t sends QRRpc with sid), a peer stream or handshake completion. */
class AcrQuic__QPend {
  constructor(reply, tag, sid, deadline, rpc) {
    this.reply = reply;
    this.tag = tag;
    this.sid = sid;
    this.deadline = deadline;
    this.rpc = rpc;
    Object.freeze(this);
  }
}

/**
 * Complete connection actor state; born, rx-bytes, tx-bytes and validated drive the server
 * handshake timeout and the RFC 9000 Section 8.1 anti-amplification limit, and path-resps counts
 * queued PATH_RESPONSE frames so a PATH_CHALLENGE flood cannot grow the send queue.
 */
class AcrQuic__QConn {
  constructor(client, fd, ip, port, dcid, scid, odcid, cfg, state, sp0, sp1, sp2, streams, sendq, newStreams, flow, cc, cnt, hs, reads, accepts, readys, endpoint, early, lastRx, errCode, errReason, peerCode, localCode, closeReq, closeCode, closeReason, closeDgram, closeResends, closeDue, linger, discard, announced, born, rxBytes, txBytes, validated, pathResps, path, cids, rd, ku, kuPrevExp, gso, appGoaway) {
    this.client = client;
    this.fd = fd;
    this.ip = ip;
    this.port = port;
    this.dcid = dcid;
    this.scid = scid;
    this.odcid = odcid;
    this.cfg = cfg;
    this.state = state;
    this.sp0 = sp0;
    this.sp1 = sp1;
    this.sp2 = sp2;
    this.streams = streams;
    this.sendq = sendq;
    this.newStreams = newStreams;
    this.flow = flow;
    this.cc = cc;
    this.cnt = cnt;
    this.hs = hs;
    this.reads = reads;
    this.accepts = accepts;
    this.readys = readys;
    this.endpoint = endpoint;
    this.early = early;
    this.lastRx = lastRx;
    this.errCode = errCode;
    this.errReason = errReason;
    this.peerCode = peerCode;
    this.localCode = localCode;
    this.closeReq = closeReq;
    this.closeCode = closeCode;
    this.closeReason = closeReason;
    this.closeDgram = closeDgram;
    this.closeResends = closeResends;
    this.closeDue = closeDue;
    this.linger = linger;
    this.discard = discard;
    this.announced = announced;
    this.born = born;
    this.rxBytes = rxBytes;
    this.txBytes = txBytes;
    this.validated = validated;
    this.pathResps = pathResps;
    this.path = path;
    this.cids = cids;
    this.rd = rd;
    this.ku = ku;
    this.kuPrevExp = kuPrevExp;
    this.gso = gso;
    this.appGoaway = appGoaway;
    Object.freeze(this);
  }
}

/** True when space i has active send keys (1-RTT reads live SecretSlots from qconn-ku). */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @returns {boolean} */
function acr_quic__spaceTxOk(c, i) {
  if ((i === 2n)) {
    return qtx.skuLiveP(acr_quic__qconnKu(c));
  } else {
    return acr_quic__keysOk(acr_quic__qspaceTx(acr_quic__cspace(c, i)));
  }
}

/** Fresh packet number space with the given keys. */
// local
/** @param {AcrQuic__QKeys} tx @param {AcrQuic__QKeys} rx @returns {AcrQuic__QSpace} */
function acr_quic__newSpace(tx, rx) {
  return acr_quic__makeQspace(0n, -1n, null, 0n, null, -1n, sntip(), null, 0n, cktip(), 0n, "", tx, rx);
}

/** Build connection state; RFC 9001 Initial keys (AES-128-GCM) come from the client's original DCID. */
// local
/** @param {boolean} client @param {bigint} fd @param {string} ip @param {bigint} port @param {string} dcid @param {string} scid @param {string} odcid @param {AcrQuic__QuicConfig} cfg @param {string} seed @param {bigint} now @param {(Pid<AcrQuic__QMsg> | null)} endpoint @param {bigint} cipherPref @param {boolean} noMig @param {(Pid<AcrQuic__QMsg> | null)} rd @returns {AcrQuic__QConn} */
function acr_quic__newConn(client, fd, ip, port, dcid, scid, odcid, cfg, seed, now, endpoint, cipherPref, noMig, rd) {
  const secs = acr_quic__quicInitialSecrets(odcid);
  const ck = acr_quic__quicDeriveAes128Keys(head(secs));
  const sk = acr_quic__quicDeriveAes128Keys(tail(secs));
  const priv = seedBytes(seed, "x25519");
  const ms = acr_quic__cfgMaxStreams(cfg);
  const flow = makeQflow(
    0n,
    0n,
    acr_quic__quicconfigMaxData(cfg),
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
  return acr_quic__makeQconn(
    client,
    fd,
    ip,
    port,
    dcid,
    scid,
    odcid,
    cfg,
    0n,
    (al_truthy(client) ? acr_quic__newSpace(ck, sk) : acr_quic__newSpace(sk, ck)),
    acr_quic__newSpace(acr_quic__noKeys(), acr_quic__noKeys()),
    acr_quic__newSpace(acr_quic__noKeys(), acr_quic__noKeys()),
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
/** @param {AcrQuic__QConn} c @param {bigint} i @returns {AcrQuic__QSpace} */
function acr_quic__cspace(c, i) {
  if ((i === 0n)) {
    return acr_quic__qconnSp0(c);
  } else if ((i === 1n)) {
    return acr_quic__qconnSp1(c);
  } else {
    return acr_quic__qconnSp2(c);
  }
}

/** Replace space i. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @param {AcrQuic__QSpace} sp @returns {AcrQuic__QConn} */
function acr_quic__cset(c, i, sp) {
  if ((i === 0n)) {
    return acr_quic__qconnWithSp0(c, sp);
  } else if ((i === 1n)) {
    return acr_quic__qconnWithSp1(c, sp);
  } else {
    return acr_quic__qconnWithSp2(c, sp);
  }
}

/** Record the first fatal error; the connection step closes with this transport error code. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} code @param {string} reason @returns {AcrQuic__QConn} */
function acr_quic__fail(c, code, reason) {
  if ((acr_quic__qconnErrCode(c) >= 0n)) {
    return c;
  } else {
    return acr_quic__qconnWithErrReason(acr_quic__qconnWithErrCode(c, code), reason);
  }
}

/** True once the connection stopped processing packets. */
// local
/** @param {AcrQuic__QConn} c @returns {boolean} */
function acr_quic__connDone(c) {
  return (al_bool((acr_quic__qconnErrCode(c) >= 0n)) || al_bool((acr_quic__qconnState(c) >= 2n)));
}

/**
 * True when n more bytes may be sent: a server whose client address is not yet validated may send
 * at most three times the bytes it received (RFC 9000 Section 8.1).
 */
// local
/** @param {AcrQuic__QConn} c @param {bigint} n @returns {boolean} */
function acr_quic__ampOk(c, n) {
  return al_or(
    acr_quic__qconnValidated(c),
    () => (
      al_bool((n >= 0n)) &&
      al_bool((fxSatAdd(imax(0n, acr_quic__qconnTxBytes(c)), n) <= fxSatMulPos(3n, imax(0n, acr_quic__qconnRxBytes(c)))))
    )
  );
}

/** Account n transmitted bytes against the anti-amplification budget (no-op once address is validated). */
// local
/** @param {AcrQuic__QConn} c @param {bigint} n @returns {AcrQuic__QConn} */
function acr_quic__addTx(c, n) {
  if (al_truthy(acr_quic__qconnValidated(c))) {
    return c;
  } else {
    return acr_quic__qconnWithTxBytes(c, fxSatAdd(imax(0n, acr_quic__qconnTxBytes(c)), imax(0n, n)));
  }
}

/**
 * Server handshake deadline: an unestablished server connection is dropped after 5 s (or the idle
 * timeout when shorter) so unauthenticated Initials cannot pin connection slots.
 */
// local
/** @param {AcrQuic__QConn} c @returns {bigint} */
function acr_quic__hsTimeoutNs(c) {
  return al_wrap((imin(5000n, imax(0n, acr_quic__quicconfigIdleMs(acr_quic__qconnCfg(c)))) * 1000000n));
}

/** Append a control frame to space i. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @param {AcrQuic__QFrame} f @returns {AcrQuic__QConn} */
function acr_quic__queueFrame(c, i, f) {
  const sp = acr_quic__cspace(c, i);
  return acr_quic__cset(c, i, acr_quic__qspaceWithPending(sp, append(acr_quic__qspacePending(sp), [f])));
}

/** Split handshake bytes into CRYPTO frames of at most 900 bytes. */
// local
/** @param {string} data @param {bigint} off @param {bigint} pos @param {readonly AcrQuic__QFrame[]} acc @returns {readonly AcrQuic__QFrame[]} */
function acr_quic__cryptoFrames(data, off, pos, acc) {
  if ((pos >= al_len(data))) {
    return reverse(acc);
  } else {
    const n = imin(900n, al_wrap((al_len(data) - pos)));
    return acr_quic__cryptoFrames(data, off, al_wrap((pos + n)), cons(AcrQuic__FCrypto(al_wrap((off + pos)), al_sub(data, pos, al_wrap((pos + n)))), acc));
  }
}

/** Queue handshake bytes on the CRYPTO stream of space i. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @param {string} data @returns {AcrQuic__QConn} */
function acr_quic__queueCrypto(c, i, data) {
  const sp = acr_quic__cspace(c, i);
  const fs = acr_quic__cryptoFrames(data, acr_quic__qspaceCryptoTx(sp), 0n, null);
  return acr_quic__cset(c, i, acr_quic__qspaceWithCryptoTx(
    acr_quic__qspaceWithPending(sp, append(acr_quic__qspacePending(sp), fs)),
    al_wrap((acr_quic__qspaceCryptoTx(sp) + al_len(data)))
  ));
}

/** Install traffic keys for space i. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @param {AcrQuic__QKeys} tx @param {AcrQuic__QKeys} rx @returns {AcrQuic__QConn} */
function acr_quic__installKeys(c, i, tx, rx) {
  return acr_quic__cset(c, i, acr_quic__qspaceWithRx(acr_quic__qspaceWithTx(acr_quic__cspace(c, i), tx), rx));
}

/** Discard space i (RFC 9001 Section 4.9): drop keys, queued frames and in-flight accounting. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @returns {AcrQuic__QConn} */
function acr_quic__discardSpace(c, i) {
  const sp = acr_quic__cspace(c, i);
  const sent = acr_quic__qspaceSent(sp);
  const cc = acr_quic__qconnCc(c);
  const freed = sentBytes(snAll(sent, null), 0n);
  return acr_quic__qconnWithCc(
    acr_quic__cset(c, i, acr_quic__qspaceWithAckPending(
      acr_quic__qspaceWithPending(
        acr_quic__qspaceWithSent(
          acr_quic__qspaceWithRx(acr_quic__qspaceWithTx(sp, acr_quic__noKeys()), acr_quic__noKeys()),
          sntip()
        ),
        null
      ),
      null
    )),
    qcongWithBif(cc, imax(0n, al_wrap((qcongBif(cc) - freed))))
  );
}

/** Record pn in the received ranges (keeping the 32 most recent) and raise the replay floor past evicted ranges. */
/** @param {readonly [bigint, bigint][]} rs @param {bigint} floor @param {bigint} pn @returns {[readonly [bigint, bigint][], bigint]} */
function acr_quic__quicPnWindowAdd(rs, floor, pn) {
  return pnWindowAdd(rs, floor, pn);
}

/** True when pn must be ignored: already received or below the replay floor (RFC 9000 Section 12.3). */
/** @param {readonly [bigint, bigint][]} rs @param {bigint} floor @param {bigint} pn @returns {boolean} */
function acr_quic__quicPnWindowDup(rs, floor, pn) {
  return pnWindowDup(rs, floor, pn);
}

/** Our RFC 9000 Section 18 transport parameters (the server also echoes original_destination_connection_id). */
// local
/** @param {AcrQuic__QConn} c @returns {string} */
function acr_quic__encodeTp(c) {
  const cfg = acr_quic__qconnCfg(c);
  return encodeTpRaw(
    acr_quic__qconnClient(c),
    acr_quic__qconnOdcid(c),
    acr_quic__qconnScid(c),
    acr_quic__quicconfigIdleMs(cfg),
    acr_quic__quicconfigMaxData(cfg),
    acr_quic__quicconfigMaxStreamData(cfg),
    acr_quic__cfgMaxStreams(cfg),
    qflowLocalNoMig(acr_quic__qconnFlow(c))
  );
}

/** Start the client handshake by queueing a standard RFC 8446 TLS 1.3 ClientHello in the Initial space. */
// local
/** @param {AcrQuic__QConn} c @returns {AcrQuic__QConn} */
function acr_quic__clientStart(c) {
  const hs = acr_quic__qconnHs(c);
  const ch = qc.quicBuildCh(
    qhsRandom(hs),
    qhsPriv(hs),
    acr_quic__quicconfigAlpn(acr_quic__qconnCfg(c)),
    acr_quic__encodeTp(c),
    qhsCipherPref(hs)
  );
  return acr_quic__queueCrypto(acr_quic__qconnWithHs(c, qhsWithTranscript(hs, ch)), 0n, ch);
}

/** Queue NEW_CONNECTION_ID frames for newly minted local spare CIDs. */
// local
/** @param {AcrQuic__QConn} c @param {readonly [bigint, [string, string]][]} xs @returns {AcrQuic__QConn} */
function acr_quic__queueNewCids(c, xs) {
  if ((xs === null)) {
    return c;
  } else {
    const e = head(xs);
    return acr_quic__queueNewCids(acr_quic__queueFrame(c, 2n, AcrQuic__FNewConnId(head(e), 0n, head(tail(e)), tail(tail(e)))), tail(xs));
  }
}

/** Server: once client Finished passes, queue HANDSHAKE_DONE and spare NEW_CONNECTION_IDs. */
// local
/** @param {AcrQuic__QConn} c @returns {AcrQuic__QConn} */
function acr_quic__srvFinishEst(c) {
  const c1 = acr_quic__queueFrame(c, 2n, AcrQuic__FHandshakeDone());
  const n = imin(2n, imax(0n, al_wrap((qflowPeerAcl(acr_quic__qconnFlow(c1)) - 1n))));
  const r = qcc.cidsIssueLocal(acr_quic__qconnCids(c1), qcc.qpathSecret(acr_quic__qconnPath(c1)), n);
  return acr_quic__queueNewCids(acr_quic__qconnWithCids(c1, head(r)), tail(r));
}

/** Dispatch one complete handshake message via lib/acr_quic_tx.aln and apply its keys/crypto output. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @param {bigint} mt @param {string} body @param {string} raw @returns {AcrQuic__QConn} */
function acr_quic__hsMsg(c, i, mt, body, raw) {
  const cfg = acr_quic__qconnCfg(c);
  const r = qtx.hsStepMsg(
    acr_quic__qconnClient(c),
    i,
    mt,
    acr_quic__qconnHs(c),
    acr_quic__qconnFlow(c),
    acr_quic__quicconfigAlpn(cfg),
    acr_quic__quicconfigSeed(cfg),
    acr_quic__quicconfigPub(cfg),
    acr_quic__qconnDcid(c),
    acr_quic__qconnOdcid(c),
    acr_quic__encodeTp(c),
    body,
    raw
  );
  if ((qtx.hsstepresErr(r) >= 0n)) {
    return acr_quic__fail(c, qtx.hsstepresErr(r), qtx.hsstepresReason(r));
  } else {
    const hs2 = qtx.hsstepresHs(r);
    const cipher = qhsCipher(hs2);
    const c1 = acr_quic__qconnWithFlow(acr_quic__qconnWithHs(c, hs2), qtx.hsstepresFlow(r));
    const c2 = ((al_len(qtx.hsstepresC0(r)) > 0n) ? acr_quic__queueCrypto(c1, 0n, qtx.hsstepresC0(r)) : c1);
    const c3 = (
      (al_len(qtx.hsstepresHsTx(r)) > 0n)
        ? acr_quic__installKeys(c2, 1n, acr_quic__quicDeriveKeysFor(cipher, qtx.hsstepresHsTx(r)), acr_quic__quicDeriveKeysFor(cipher, qtx.hsstepresHsRx(r)))
        : c2
    );
    const c4 = ((al_len(qtx.hsstepresC1(r)) > 0n) ? acr_quic__queueCrypto(c3, 1n, qtx.hsstepresC1(r)) : c3);
    const c5 = (
      (al_len(qtx.hsstepresApTx(r)) > 0n)
        ? (() => {
          const _old = qtx.skuWipeBang(acr_quic__qconnKu(c4));
          return acr_quic__qconnWithKu(c4, qtx.skuInit(cipher, qtx.hsstepresApTx(r), qtx.hsstepresApRx(r)));
        })()
        : c4
    );
    const c6 = (
      (al_truthy(qtx.hsstepresEst(r)) && (!al_truthy(acr_quic__qconnClient(c5))))
        ? acr_quic__srvFinishEst(c5)
        : c5
    );
    const c7 = (al_truthy(qtx.hsstepresEst(r)) ? acr_quic__qconnWithState(c6, 1n) : c6);
    if ((qtx.hsstepresDiscard(r) > 0n)) {
      return acr_quic__qconnWithDiscard(c7, (acr_quic__qconnDiscard(c7) | qtx.hsstepresDiscard(r)));
    } else {
      return c7;
    }
  }
}

/** Parse and dispatch every complete handshake message buffered in space i. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @returns {AcrQuic__QConn} */
function acr_quic__hsDrive(c, i) {
  const sp = acr_quic__cspace(c, i);
  const buf = acr_quic__qspaceCryptoBuf(sp);
  if (((al_len(buf) < 4n) || al_truthy(acr_quic__connDone(c)))) {
    return c;
  } else {
    const mlen = rd24(buf, 1n);
    if ((mlen > 16384n)) {
      return acr_quic__fail(c, 306n, "handshake message too large");
    } else if ((al_wrap((4n + mlen)) > al_len(buf))) {
      return c;
    } else {
      const raw = al_sub(buf, 0n, al_wrap((4n + mlen)));
      const c1 = acr_quic__cset(c, i, acr_quic__qspaceWithCryptoBuf(sp, al_sub(buf, al_wrap((4n + mlen)), al_len(buf))));
      return acr_quic__hsDrive(acr_quic__hsMsg(c1, i, al_at(raw, 0n), al_sub(raw, 4n, al_len(raw)), raw), i);
    }
  }
}

/** Reassemble CRYPTO data in space i and run the handshake on any newly contiguous bytes. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @param {bigint} off @param {string} d @returns {AcrQuic__QConn} */
function acr_quic__onCrypto(c, i, off, d) {
  const sp = acr_quic__cspace(c, i);
  const rxo = acr_quic__qspaceCryptoRxOff(sp);
  if ((off < 0n)) {
    return acr_quic__fail(c, 7n, "negative CRYPTO offset");
  } else if ((off > al_wrap((al_wrap((rxo + 65536n)) - al_len(d))))) {
    return acr_quic__fail(c, 13n, "CRYPTO buffer exceeded");
  } else if ((off <= al_wrap((rxo - al_len(d))))) {
    return c;
  } else {
    const ins = reasmInsert(acr_quic__qspaceCryptoRx(sp), rxo, off, d, cryptoChunkCap());
    if ((!al_truthy(rxinsOk(ins)))) {
      return acr_quic__fail(c, 13n, "too many CRYPTO fragments");
    } else {
      const sp2 = acr_quic__qspaceWithCryptoBuf(
        acr_quic__qspaceWithCryptoRxOff(acr_quic__qspaceWithCryptoRx(sp, rxinsChunks(ins)), rxinsOff(ins)),
        bytesConcat(cons(acr_quic__qspaceCryptoBuf(sp), rxinsData(ins)))
      );
      return acr_quic__hsDrive(acr_quic__cset(c, i, sp2), i);
    }
  }
}

/** Keep only frames worth retransmitting (ACK, PADDING, CLOSE and PATH_RESPONSE are regenerated). */
// local
/** @param {readonly AcrQuic__QFrame[]} fs @param {readonly AcrQuic__QFrame[]} acc @returns {readonly AcrQuic__QFrame[]} */
function acr_quic__retxFrames(fs, acc) {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    return acr_quic__retxFrames(tail(fs), (() => {
      const __xar_m = head(fs);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FAck")) {
        return acc;
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FPadding")) {
        return acc;
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FConnClose")) {
        return acc;
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FPathResponse")) {
        return acc;
      }
      const f = __xar_m;
      return cons(f, acc);
    })());
  }
}

/** Drop retransmissions of STREAM data for streams that were reset or garbage collected after FIN. */
// local
/** @param {AcrQuic__QConn} c @param {readonly AcrQuic__QFrame[]} fs @param {readonly AcrQuic__QFrame[]} acc @returns {readonly AcrQuic__QFrame[]} */
function acr_quic__liveFrames(c, fs, acc) {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    const f = head(fs);
    const dead = (() => {
      const __xar_m = f;
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FStream")) {
        const sid = __xar_m.sid;
        return (
          acr_quic__qconnStreams(c).has(sid)
            ? qstreamTxReset((acr_quic__qconnStreams(c).get(sid) ?? null))
            : null
        );
      }
      return null;
    })();
    return acr_quic__liveFrames(c, tail(fs), (al_truthy(dead) ? acc : cons(f, acc)));
  }
}

/** Requeue the retransmittable frames of a lost packet ahead of other queued frames in space i. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @param {Qsent<AcrQuic__QFrame>} p @returns {AcrQuic__QConn} */
function acr_quic__requeue(c, i, p) {
  const fs = acr_quic__liveFrames(c, acr_quic__retxFrames(qsentFrames(p), null), null);
  const sp = acr_quic__cspace(c, i);
  const cnt = acr_quic__qconnCnt(c);
  return acr_quic__qconnWithCnt(
    acr_quic__cset(c, i, acr_quic__qspaceWithPending(sp, append(fs, acr_quic__qspacePending(sp)))),
    qcntWithRetx(cnt, al_wrap((qcntRetx(cnt) + al_len(fs))))
  );
}

/** Declare packets lost: release in-flight bytes, requeue their frames and react once to congestion. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @param {readonly Qsent<AcrQuic__QFrame>[]} ps @param {bigint} latest @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__declareLost(c, i, ps, latest, now) {
  if ((ps === null)) {
    return acr_quic__qconnWithCc(c, qcc.cubicOnLoss(acr_quic__qconnCc(c), latest, now));
  } else {
    const sp = acr_quic__cspace(c, i);
    const p = head(ps);
    const c1 = acr_quic__cset(c, i, acr_quic__qspaceWithSent(sp, snDel(acr_quic__qspaceSent(sp), qsentPn(p))));
    const cc = acr_quic__qconnCc(c1);
    const cnt = acr_quic__qconnCnt(c1);
    const c2 = acr_quic__qconnWithCnt(
      acr_quic__qconnWithCc(c1, qcongWithBif(cc, imax(0n, al_wrap((qcongBif(cc) - qsentSize(p)))))),
      qcntWithLost(cnt, al_wrap((qcntLost(cnt) + 1n)))
    );
    return acr_quic__declareLost(acr_quic__requeue(c2, i, p), i, tail(ps), imax(latest, qsentTime(p)), now);
  }
}

/** In-flight packets of space i numbered below its largest acknowledged packet, descending. */
// local
/** @param {AcrQuic__QSpace} sp @ensures al_truthy(qsent(acr_quic__qframe)) @returns {readonly unknown[]} */
function acr_quic__belowLargestAcked(sp) {
  return snRangeDesc(acr_quic__qspaceSent(sp), -1n, al_wrap((acr_quic__qspaceLargestAcked(sp) - 1n)), null);
}

/** Run packet- and time-threshold loss detection on space i. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__detectLoss(c, i, now) {
  const sp = acr_quic__cspace(c, i);
  const la = acr_quic__qspaceLargestAcked(sp);
  if ((la < 0n)) {
    return c;
  } else {
    const lost = lostPackets(
      acr_quic__belowLargestAcked(sp),
      la,
      al_wrap((now - lossDelay(acr_quic__qconnCc(c)))),
      null
    );
    if ((lost === null)) {
      return c;
    } else {
      return acr_quic__declareLost(c, i, lost, 0n, now);
    }
  }
}

/** Handle an ACK frame for space i: release acked packets in one pass, sample RTT, then detect losses. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @param {readonly [bigint, bigint][]} rs @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__onAck(c, i, rs, now) {
  if ((rs === null)) {
    return acr_quic__fail(c, 7n, "empty ACK ranges");
  } else {
    const sp = acr_quic__cspace(c, i);
    const largest = head(head(rs));
    if ((largest >= acr_quic__qspaceNextPn(sp))) {
      return acr_quic__fail(c, 10n, "ACK of unsent packet");
    } else {
      const sent = acr_quic__qspaceSent(sp);
      const acked = ackedPackets(sent, rs);
      if ((acked === null)) {
        return c;
      } else {
        const af = qtx.ackFold(sent, acr_quic__qconnCc(c), acked, rs, now);
        const lp = snGet(sent, largest);
        const cc1 = ((lp === null) ? tail(af) : qcc.cubicRttUpdate(tail(af), al_wrap((now - qsentTime(lp)))));
        const sp2 = acr_quic__qspaceWithLargestAcked(
          acr_quic__qspaceWithSent(sp, head(af)),
          imax(largest, acr_quic__qspaceLargestAcked(sp))
        );
        const c1 = acr_quic__qconnWithCc(acr_quic__cset(c, i, sp2), qcongWithPtoCount(cc1, 0n));
        return acr_quic__detectLoss(c1, i, now);
      }
    }
  }
}

/** Earliest time-threshold loss deadline for space i, or -1. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @returns {bigint} */
function acr_quic__lossDeadline(c, i) {
  return lossDeadlineLoop(
    acr_quic__belowLargestAcked(acr_quic__cspace(c, i)),
    lossDelay(acr_quic__qconnCc(c)),
    -1n
  );
}

/** PTO deadline for space i (backoff 2^pto-count), or -1 when nothing is in flight. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @returns {bigint} */
function acr_quic__ptoDeadline(c, i) {
  const sp = acr_quic__cspace(c, i);
  return qtx.ptoDeadlineVal(
    snTmax(acr_quic__qspaceSent(sp)),
    acr_quic__spaceTxOk(c, i),
    acr_quic__qconnCc(c),
    i
  );
}

/** Earliest PTO deadline across spaces. */
// local
/** @param {AcrQuic__QConn} c @returns {bigint} */
function acr_quic__ptoAny(c) {
  return dlMin(
    acr_quic__ptoDeadline(c, 0n),
    dlMin(acr_quic__ptoDeadline(c, 1n), acr_quic__ptoDeadline(c, 2n))
  );
}

/** Requeue the oldest in-flight packet of space i as a probe (counted as lost, without a cwnd cut). */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @returns {AcrQuic__QConn} */
function acr_quic__probeSpace(c, i) {
  const sp = acr_quic__cspace(c, i);
  const p = snMin(acr_quic__qspaceSent(sp));
  if (((p === null) || (!(al_truthy(acr_quic__spaceTxOk(c, i)))))) {
    return c;
  } else {
    const c1 = acr_quic__cset(c, i, acr_quic__qspaceWithSent(sp, snDropMin(acr_quic__qspaceSent(sp))));
    const cc = acr_quic__qconnCc(c1);
    return acr_quic__requeue(acr_quic__qconnWithCc(c1, qcongWithBif(cc, imax(0n, al_wrap((qcongBif(cc) - qsentSize(p)))))), i, p);
  }
}

/** PTO expiry: back off and send up to two probe packets that bypass the congestion window. */
// local
/** @param {AcrQuic__QConn} c @returns {AcrQuic__QConn} */
function acr_quic__onPto(c) {
  const c1 = acr_quic__probeSpace(acr_quic__probeSpace(acr_quic__probeSpace(c, 0n), 1n), 2n);
  const cc = acr_quic__qconnCc(c1);
  return acr_quic__qconnWithCc(
    c1,
    qcongWithProbes(qcongWithPtoCount(cc, al_wrap((qcongPtoCount(cc) + 1n))), 2n)
  );
}

/** True when sid was initiated by this endpoint. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} sid @returns {boolean} */
function acr_quic__localSid(c, sid) {
  return al_bool(((sid & 1n) === (al_truthy(acr_quic__qconnClient(c)) ? 0n : 1n)));
}

/** Replace stream sid. */
// local
/** @param {AcrQuic__QConn} c @param {Qstream} st @returns {AcrQuic__QConn} */
function acr_quic__putStream(c, st) {
  return acr_quic__qconnWithStreams(c, mapPut(acr_quic__qconnStreams(c), qstreamId(st), st));
}

/** Append sid to the round-robin send queue unless already present. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} sid @returns {AcrQuic__QConn} */
function acr_quic__enqueueSend(c, sid) {
  if (al_truthy(member(sid, acr_quic__qconnSendq(c)))) {
    return c;
  } else {
    return acr_quic__qconnWithSendq(c, append(acr_quic__qconnSendq(c), [sid]));
  }
}

/** Re-enqueue every stream with pending data (after a MAX_DATA credit increase). */
// local
/** @param {AcrQuic__QConn} c @param {readonly bigint[]} ks @returns {AcrQuic__QConn} */
function acr_quic__enqueueAll(c, ks) {
  if ((ks === null)) {
    return c;
  } else {
    return acr_quic__enqueueAll((
      al_truthy(streamSendable((acr_quic__qconnStreams(c).get(head(ks)) ?? null)))
        ? acr_quic__enqueueSend(c, head(ks))
        : c
    ), tail(ks));
  }
}

/** Validate a receive- or send-side stream frame and apply any implicitly opened peer streams. */
// local
/** @param {AcrQuic__QConn} c @param {boolean} sendSide @param {bigint} sid @param {string} what @returns {AcrQuic__QConn} */
function acr_quic__checkPartFrame(c, sendSide, sid, what) {
  const r = qtx.streamPartCheck(
    acr_quic__qconnClient(c),
    sendSide,
    sid,
    what,
    acr_quic__quicconfigMaxStreamData(acr_quic__qconnCfg(c)),
    acr_quic__qconnStreams(c),
    acr_quic__qconnNewStreams(c),
    acr_quic__qconnFlow(c)
  );
  if ((qtx.streampartresErr(r) >= 0n)) {
    return acr_quic__fail(c, qtx.streampartresErr(r), qtx.streampartresMsg(r));
  } else if ((al_eq(qtx.streampartresStreams(r), acr_quic__qconnStreams(c)) &&
    al_eq(qtx.streampartresFlow(r), acr_quic__qconnFlow(c)))) {
    return c;
  } else {
    return acr_quic__qconnWithFlow(
      acr_quic__qconnWithNewStreams(
        acr_quic__qconnWithStreams(c, qtx.streampartresStreams(r)),
        qtx.streampartresNew(r)
      ),
      qtx.streampartresFlow(r)
    );
  }
}

/** Garbage collect a stream once both directions are finished; peer streams return MAX_STREAMS credit. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} sid @returns {AcrQuic__QConn} */
function acr_quic__maybeGc(c, sid) {
  if ((!acr_quic__qconnStreams(c).has(sid))) {
    return c;
  } else {
    const local = acr_quic__localSid(c, sid);
    const uni = uniSid(sid);
    if ((!(al_truthy(qtx.streamGcReady((acr_quic__qconnStreams(c).get(sid) ?? null), local, uni))))) {
      return c;
    } else {
      const c1 = acr_quic__qconnWithNewStreams(
        acr_quic__qconnWithStreams(c, mapDel(acr_quic__qconnStreams(c), sid)),
        dropSid(acr_quic__qconnNewStreams(c), sid, null)
      );
      if (al_truthy(local)) {
        return c1;
      } else {
        return acr_quic__creditStreams(c1, uni);
      }
    }
  }
}

/** Count a closed peer stream and raise MAX_STREAMS when half the window has been used. */
// local
/** @param {AcrQuic__QConn} c @param {boolean} uni @returns {AcrQuic__QConn} */
function acr_quic__creditStreams(c, uni) {
  const r = flowCreditStreams(acr_quic__qconnFlow(c), acr_quic__cfgMaxStreams(acr_quic__qconnCfg(c)), uni);
  const c1 = acr_quic__qconnWithFlow(c, head(r));
  if ((tail(r) > 0n)) {
    return acr_quic__queueFrame(c1, 2n, AcrQuic__FMaxStreams(al_bool((!al_truthy(uni))), tail(r)));
  } else {
    return c1;
  }
}

/** Accept STREAM data for an existing stream with flow control and final size checks. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} sid @param {bigint} off @param {string} d @param {boolean} fin @returns {AcrQuic__QConn} */
function acr_quic__streamRx(c, sid, off, d, fin) {
  const r = streamRxStep((acr_quic__qconnStreams(c).get(sid) ?? null), acr_quic__qconnFlow(c), off, d, fin);
  if ((streamrxresErr(r) >= 0n)) {
    return acr_quic__fail(c, streamrxresErr(r), streamrxresMsg(r));
  } else {
    return acr_quic__qconnWithFlow(acr_quic__putStream(c, streamrxresSt(r)), streamrxresFl(r));
  }
}

/**
 * RESET_STREAM from the peer: validate final size and flow limits (RFC 9000 Sections 4.5, 19.4),
 * drop buffered data, return credit and collect the stream once both directions are done.
 */
// local
/** @param {AcrQuic__QConn} c @param {bigint} sid @param {bigint} code @param {bigint} final @returns {AcrQuic__QConn} */
function acr_quic__onReset(c, sid, code, final) {
  const c1 = acr_quic__checkPartFrame(c, null, sid, "RESET_STREAM");
  if ((al_truthy(acr_quic__connDone(c1)) || (!acr_quic__qconnStreams(c1).has(sid)))) {
    return c1;
  } else {
    const r = streamResetStep((acr_quic__qconnStreams(c1).get(sid) ?? null), acr_quic__qconnFlow(c1), code, final);
    if ((streamresetresErr(r) >= 0n)) {
      return acr_quic__fail(c1, streamresetresErr(r), streamresetresMsg(r));
    } else if ((streamresetresCredit(r) < 0n)) {
      return c1;
    } else {
      const st2 = streamresetresSt(r);
      const c2 = acr_quic__qconnWithFlow(acr_quic__putStream(c1, st2), streamresetresFl(r));
      return acr_quic__maybeGc(acr_quic__consumeCredit(c2, st2, streamresetresCredit(r)), sid);
    }
  }
}

/** Abandon sending on a stream with RESET_STREAM carrying the bytes already sent as final size. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} sid @param {bigint} code @returns {AcrQuic__QConn} */
function acr_quic__resetLocal(c, sid, code) {
  if ((!acr_quic__qconnStreams(c).has(sid))) {
    return c;
  } else {
    const st = (acr_quic__qconnStreams(c).get(sid) ?? null);
    if ((al_truthy(qstreamTxReset(st)) ||
      (al_truthy(uniSid(sid)) && (!(al_truthy(acr_quic__localSid(c, sid))))))) {
      return c;
    } else {
      return acr_quic__maybeGc(acr_quic__queueFrame(acr_quic__putStream(c, qtx.streamResetTx(st)), 2n, AcrQuic__FResetStream(sid, code, qstreamTxOff(st))), sid);
    }
  }
}

/** Abandon sid (RFC 9000 Section 3.5): STOP_SENDING once (rx-reset -2 marks it), RESET_STREAM only while bytes or FIN are unsent. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} sid @param {bigint} code @returns {AcrQuic__QConn} */
function acr_quic__abortStream(c, sid, code) {
  if (((!(acr_quic__qconnState(c) === 1n)) || (!acr_quic__qconnStreams(c).has(sid)))) {
    return c;
  } else {
    const st = (acr_quic__qconnStreams(c).get(sid) ?? null);
    const c1 = (
      ((qstreamRxFin(st) >= 0n) ||
        (!(qstreamRxReset(st) === -1n)) ||
        (al_truthy(uniSid(sid)) && al_truthy(acr_quic__localSid(c, sid))))
        ? c
        : acr_quic__queueFrame(acr_quic__putStream(c, qstreamWithRxReset(st, -2n)), 2n, AcrQuic__FStopSending(sid, code))
    );
    if (al_truthy(streamTxDone(st))) {
      return c1;
    } else {
      return acr_quic__resetLocal(c1, sid, code);
    }
  }
}

/** Apply a MAX_STREAM_DATA credit and wake the stream's sender. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} sid @param {bigint} n @returns {AcrQuic__QConn} */
function acr_quic__onMaxStreamData(c, sid, n) {
  if ((!acr_quic__qconnStreams(c).has(sid))) {
    return c;
  } else {
    const st = (acr_quic__qconnStreams(c).get(sid) ?? null);
    if ((n <= qstreamTxMax(st))) {
      return c;
    } else {
      const c1 = acr_quic__putStream(c, qstreamWithTxMax(st, n));
      if (al_truthy(streamSendable(st))) {
        return acr_quic__enqueueSend(c1, sid);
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
/** @param {AcrQuic__QConn} c @param {string} d @returns {AcrQuic__QConn} */
function acr_quic__onPathChallenge(c, d) {
  if ((acr_quic__qconnPathResps(c) >= maxPathResps())) {
    return c;
  } else {
    const sp = acr_quic__cspace(c, 2n);
    return acr_quic__qconnWithPathResps(
      acr_quic__cset(c, 2n, acr_quic__qspaceWithPending(sp, cons(AcrQuic__FPathResponse(d), acr_quic__qspacePending(sp)))),
      al_wrap((acr_quic__qconnPathResps(c) + 1n))
    );
  }
}

/** Number of PATH_RESPONSE frames among fs. */
// local
/** @param {readonly AcrQuic__QFrame[]} fs @param {bigint} acc @returns {bigint} */
function acr_quic__countPathResps(fs, acc) {
  if ((fs === null)) {
    return acc;
  } else {
    return acr_quic__countPathResps(tail(fs), (() => {
      const __xar_m = head(fs);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FPathResponse")) {
        return al_wrap((acc + 1n));
      }
      return acc;
    })());
  }
}

/** Count queued RETIRE_CONNECTION_ID frames in pending space 2. */
// local
/** @param {readonly AcrQuic__QFrame[]} fs @param {bigint} acc @returns {bigint} */
function acr_quic__countRetires(fs, acc) {
  if ((fs === null)) {
    return acc;
  } else {
    return acr_quic__countRetires(tail(fs), (() => {
      const __xar_m = head(fs);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FRetireConnId")) {
        return al_wrap((acc + 1n));
      }
      return acc;
    })());
  }
}

/** Queue RETIRE_CONNECTION_ID frames for sequence numbers retired by retire_prior_to. */
// local
/** @param {AcrQuic__QConn} c @param {readonly bigint[]} seqs @returns {AcrQuic__QConn} */
function acr_quic__queueRetires(c, seqs) {
  if ((seqs === null)) {
    return c;
  } else {
    return acr_quic__queueRetires(acr_quic__queueFrame(c, 2n, AcrQuic__FRetireConnId(head(seqs))), tail(seqs));
  }
}

/** Validate and apply a peer NEW_CONNECTION_ID frame (RFC 9000 Section 19.15), capping queued retires at 8. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} seq @param {bigint} ret @param {string} cid @param {string} tok @returns {AcrQuic__QConn} */
function acr_quic__onNewConnId(c, seq, ret, cid, tok) {
  if (((seq < 1n) ||
    (ret < 0n) ||
    (ret > seq) ||
    (al_len(cid) < 1n) ||
    (al_len(cid) > 20n) ||
    (!(al_len(tok) === 16n)))) {
    return acr_quic__fail(c, 7n, "invalid NEW_CONNECTION_ID");
  } else {
    const r = qcc.cidsOnPeerNew(acr_quic__qconnCids(c), acr_quic__qconnDcid(c), seq, ret, cid, tok);
    const rseqs = tail(tail(r));
    const c1 = acr_quic__qconnWithDcid(acr_quic__qconnWithCids(c, head(r)), head(tail(r)));
    if ((al_wrap((acr_quic__countRetires(acr_quic__qspacePending(acr_quic__qconnSp2(c1)), 0n) + al_len(rseqs))) > 8n)) {
      return acr_quic__fail(c1, 9n, "CONNECTION_ID_LIMIT_ERROR");
    } else {
      return acr_quic__queueRetires(c1, rseqs);
    }
  }
}

/** Process an application-space-only frame. */
// local
/** @param {AcrQuic__QConn} c @param {AcrQuic__QFrame} f @returns {AcrQuic__QConn} */
function acr_quic__onAppFrame(c, f) {
  const __xar_m = f;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FStream")) {
    const sid = __xar_m.sid;
    const off = __xar_m.off;
    const d = __xar_m.data;
    const fin = __xar_m.fin;
    const c1 = acr_quic__checkPartFrame(c, null, sid, "STREAM");
    if ((al_truthy(acr_quic__connDone(c1)) || (!acr_quic__qconnStreams(c1).has(sid)))) {
      return c1;
    } else {
      return acr_quic__streamRx(c1, sid, off, d, fin);
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FResetStream")) {
    const sid = __xar_m.sid;
    const code = __xar_m.code;
    const final = __xar_m.final;
    return acr_quic__onReset(c, sid, code, final);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FStopSending")) {
    const sid = __xar_m.sid;
    const code = __xar_m.code;
    const c1 = acr_quic__checkPartFrame(c, true, sid, "STOP_SENDING");
    if (al_truthy(acr_quic__connDone(c1))) {
      return c1;
    } else {
      return acr_quic__resetLocal(c1, sid, code);
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FMaxData")) {
    const n = __xar_m.limit;
    const fl = acr_quic__qconnFlow(c);
    if ((n <= qflowPeerMaxData(fl))) {
      return c;
    } else {
      return acr_quic__enqueueAll(acr_quic__qconnWithFlow(c, qflowWithPeerMaxData(fl, n)), mapKeys(acr_quic__qconnStreams(c)));
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FMaxStreamData")) {
    const sid = __xar_m.sid;
    const n = __xar_m.limit;
    const c1 = acr_quic__checkPartFrame(c, true, sid, "MAX_STREAM_DATA");
    if (al_truthy(acr_quic__connDone(c1))) {
      return c1;
    } else {
      return acr_quic__onMaxStreamData(c1, sid, n);
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FMaxStreams")) {
    const bidi = __xar_m.bidi;
    const n = __xar_m.limit;
    const fl = acr_quic__qconnFlow(c);
    const lim = imin(n, maxStreamCount());
    return acr_quic__qconnWithFlow(
      c,
      (
        al_truthy(bidi)
          ? qflowWithPeerMaxBidi(fl, imax(lim, qflowPeerMaxBidi(fl)))
          : qflowWithPeerMaxUni(fl, imax(lim, qflowPeerMaxUni(fl)))
      )
    );
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FBlocked")) {
    const kind = __xar_m.kind;
    const sid = __xar_m.sid;
    if ((kind === 21n)) {
      return acr_quic__checkPartFrame(c, null, sid, "STREAM_DATA_BLOCKED");
    } else {
      return c;
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FNewConnId")) {
    const seq = __xar_m.seq;
    const ret = __xar_m.retire;
    const cid = __xar_m.cid;
    const tok = __xar_m.token;
    return acr_quic__onNewConnId(c, seq, ret, cid, tok);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FRetireConnId")) {
    const seq = __xar_m.seq;
    const r = qcc.cidsRetireLocal(acr_quic__qconnCids(c), seq);
    if ((!(tail(r) === 0n))) {
      return acr_quic__fail(c, 10n, "invalid RETIRE_CONNECTION_ID");
    } else {
      return acr_quic__qconnWithCids(c, head(r));
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FPathChallenge")) {
    const d = __xar_m.data;
    return acr_quic__onPathChallenge(c, d);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FPathResponse")) {
    const d = __xar_m.data;
    const ch = qcc.qpathChallenge(acr_quic__qconnPath(c));
    if (((al_len(ch) > 0n) && al_truthy(ctEq(d, ch)))) {
      return acr_quic__qconnWithPath(c, qcc.pathClear(acr_quic__qconnPath(c)));
    } else {
      return c;
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FNewToken")) {
    if (al_truthy(acr_quic__qconnClient(c))) {
      return c;
    } else {
      return acr_quic__fail(c, 10n, "NEW_TOKEN from client");
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FHandshakeDone")) {
    if (al_truthy(acr_quic__qconnClient(c))) {
      return acr_quic__qconnWithDiscard(c, (acr_quic__qconnDiscard(c) | 2n));
    } else {
      return acr_quic__fail(c, 10n, "HANDSHAKE_DONE from client");
    }
  }
  return c;
}

/** Process one frame from space i. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @param {AcrQuic__QFrame} f @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__onFrame(c, i, f, now) {
  const __xar_m = f;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FPadding")) {
    return c;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FPing")) {
    return c;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FAck")) {
    const rs = __xar_m.ranges;
    return acr_quic__onAck(c, i, rs, now);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FCrypto")) {
    const off = __xar_m.off;
    const d = __xar_m.data;
    return acr_quic__onCrypto(c, i, off, d);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FConnClose")) {
    const app = __xar_m.app;
    const code = __xar_m.code;
    if ((al_truthy(app) && (i < 2n))) {
      return acr_quic__fail(c, 10n, "application CONNECTION_CLOSE in handshake space");
    } else {
      return acr_quic__qconnWithPeerCode(acr_quic__qconnWithState(c, 3n), code);
    }
  }
  if ((i < 2n)) {
    return acr_quic__fail(c, 10n, "frame not permitted in handshake space");
  } else {
    return acr_quic__onAppFrame(c, f);
  }
}

/** Process frames in order until an error or close. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @param {readonly AcrQuic__QFrame[]} fs @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__framesLoop(c, i, fs, now) {
  if (((fs === null) || al_truthy(acr_quic__connDone(c)))) {
    return c;
  } else {
    return acr_quic__framesLoop(acr_quic__onFrame(c, i, head(fs), now), i, tail(fs), now);
  }
}

/**
 * Record an authenticated packet and process its frames; a server treats an authenticated Handshake
 * packet as client address validation (RFC 9000 Section 8.1). Set reserved bits are PROTOCOL_VIOLATION
 * and a duplicate is only re-acknowledged when it is ack-eliciting and not below the replay floor.
 */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @param {AcrQuic__QHdr} h @param {AcrQuic__QPacket} up @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__acceptPacket(c, i, h, up, now) {
  const sp = acr_quic__cspace(c, i);
  const pn = acr_quic__qpacketPn(up);
  const fs = acr_quic__quicDecodeFrames(acr_quic__qpacketPayload(up));
  if (al_truthy(reservedSet(acr_quic__qhdrLong(h), acr_quic__qpacketFirst(up)))) {
    return acr_quic__fail(c, 10n, "reserved header bits set");
  } else if (al_truthy(acr_quic__quicPnWindowDup(acr_quic__qspaceRxRanges(sp), acr_quic__qspaceRxFloor(sp), pn))) {
    if (((pn >= acr_quic__qspaceRxFloor(sp)) &&
      (!(fs === null)) &&
      al_truthy(acr_quic__framesEliciting(fs)))) {
      return acr_quic__cset(c, i, acr_quic__qspaceWithAckPending(sp, true));
    } else {
      return c;
    }
  } else if ((fs === null)) {
    return acr_quic__fail(c, 7n, "frame encoding error");
  } else {
    const win = acr_quic__quicPnWindowAdd(acr_quic__qspaceRxRanges(sp), acr_quic__qspaceRxFloor(sp), pn);
    const sp2 = acr_quic__qspaceWithAckPending(
      acr_quic__qspaceWithLargestRx(
        acr_quic__qspaceWithRxFloor(acr_quic__qspaceWithRxRanges(sp, head(win)), tail(win)),
        imax(pn, acr_quic__qspaceLargestRx(sp))
      ),
      al_or(acr_quic__qspaceAckPending(sp), () => acr_quic__framesEliciting(fs))
    );
    const c1 = acr_quic__cset(c, i, sp2);
    const c2 = (
      (al_truthy(acr_quic__qconnClient(c1)) &&
        (i < 2n) &&
        al_equal(acr_quic__qconnDcid(c1), acr_quic__qconnOdcid(c1)))
        ? acr_quic__qconnWithDcid(c1, acr_quic__qhdrScid(h))
        : c1
    );
    const cnt = acr_quic__qconnCnt(c2);
    const c3 = acr_quic__qconnWithLastRx(
      acr_quic__qconnWithCnt(c2, qcntWithRecv(cnt, al_wrap((qcntRecv(cnt) + 1n)))),
      now
    );
    const c3v = ((i === 1n) ? acr_quic__qconnWithValidated(c3, true) : c3);
    const c4 = acr_quic__framesLoop(c3v, i, fs, now);
    if (((!al_truthy(acr_quic__qconnClient(c4))) &&
      (i === 1n) &&
      al_truthy(acr_quic__keysOk(acr_quic__qspaceTx(acr_quic__qconnSp0(c4)))))) {
      return acr_quic__discardSpace(c4, 0n);
    } else {
      return c4;
    }
  }
}

/** Rotate local 1-RTT write SecretSlots to the next key phase, preserving the header protection key. */
// local
/** @param {AcrQuic__QConn} c @returns {AcrQuic__QConn} */
function acr_quic__rotateTxKeys(c) {
  return acr_quic__qconnWithKu(
    c,
    qtx.skuRotateTxBang(acr_quic__qconnKu(c), acr_quic__qspaceNextPn(acr_quic__qconnSp2(c)))
  );
}

/** Clear and wipe expired previous-phase 1-RTT receive SecretSlot once the 3-PTO window elapses (RFC 9001 Section 6.5). */
// local
/** @param {AcrQuic__QConn} c @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__expirePrevKu(c, now) {
  const exp = acr_quic__qconnKuPrevExp(c);
  if (((exp >= 0n) && (now >= exp))) {
    return acr_quic__qconnWithKuPrevExp(
      acr_quic__qconnWithKu(c, qtx.skuClearPrevBang(acr_quic__qconnKu(c))),
      -1n
    );
  } else {
    return c;
  }
}

/** Commit a verified 1-RTT SecretSlot Key Update result (status 1 or 2) after state, reserved-bit and dup-PN checks. */
// local
/** @param {AcrQuic__QConn} c @param {qtx.Skuopenres} res @param {bigint} st @param {qtx.Qslotku} ku2 @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__commit1rttKu(c, res, st, ku2, now) {
  if ((st === 1n)) {
    if ((qtx.qslotkuFirstRxPn(ku2) === qtx.qslotkuFirstRxPn(acr_quic__qconnKu(c)))) {
      return c;
    } else {
      return acr_quic__qconnWithKu(c, ku2);
    }
  } else {
    const exp = fxSatAdd(now, fxSatMulPos(3n, imax(0n, qtx.ptoDeadlineVal(0n, true, acr_quic__qconnCc(c), 2n))));
    return acr_quic__qconnWithKuPrevExp(
      acr_quic__qconnWithKu(
        c,
        qtx.skuCommitRxBang(
          ku2,
          qtx.skuopenresPn(res),
          qtx.skuopenresRotateTx(res),
          acr_quic__qspaceNextPn(acr_quic__qconnSp2(c))
        )
      ),
      exp
    );
  }
}

/** Count a 1-RTT authentication failure; reaching the integrity limit is AEAD_LIMIT_REACHED (RFC 9001 Section 6.6). */
// local
/** @param {AcrQuic__QConn} c @param {qtx.Qslotku} ku2 @returns {AcrQuic__QConn} */
function acr_quic__openFailed(c, ku2) {
  const c1 = acr_quic__qconnWithKu(c, ku2);
  if ((qtx.qslotkuRxFails(ku2) >= qtx.qslotkuIntegLimit(ku2))) {
    return acr_quic__fail(c1, 15n, "AEAD_LIMIT_REACHED");
  } else {
    return c1;
  }
}

/**
 * Unprotect a 1-RTT packet with SecretSlot RFC 9001 Section 6 Key Update, Section 6.4/6.5 bounded prev-phase keys,
 * and Section 6.6 AEAD integrity limit enforcement (AEAD_LIMIT_REACHED = 0x0f).
 */
// local
/** @param {AcrQuic__QConn} c0 @param {string} pkt @param {AcrQuic__QHdr} h @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__on1rttPacket(c0, pkt, h, now) {
  const c = acr_quic__expirePrevKu(c0, now);
  const sp = acr_quic__qconnSp2(c);
  const res = qtx.skuUnprotect1rtt(
    acr_quic__qconnKu(c),
    pkt,
    acr_quic__qhdrPnoff(h),
    acr_quic__qhdrEnd(h),
    acr_quic__qspaceLargestRx(sp)
  );
  const st = qtx.skuopenresStatus(res);
  const ku2 = qtx.skuopenresKu(res);
  if ((st === 0n)) {
    return acr_quic__openFailed(c, ku2);
  } else if (((st === 2n) && (!(acr_quic__qconnState(c) === 1n)))) {
    return acr_quic__fail(c, 14n, "KEY_UPDATE_ERROR");
  } else if (((st === 2n) && al_truthy(reservedSet(null, qtx.skuopenresB0(res))))) {
    return acr_quic__fail(c, 10n, "reserved header bits set");
  } else if (((st === 2n) &&
    al_truthy(acr_quic__quicPnWindowDup(acr_quic__qspaceRxRanges(sp), acr_quic__qspaceRxFloor(sp), qtx.skuopenresPn(res))))) {
    return c;
  } else {
    return acr_quic__acceptPacket(acr_quic__commit1rttKu(c, res, st, ku2, now), 2n, h, acr_quic__makeQpacket(qtx.skuopenresPn(res), qtx.skuopenresPayload(res), qtx.skuopenresB0(res)), now);
  }
}

/** Total bytes currently held in pre-authentication early 1-RTT packet buffer. */
// local
/** @param {readonly string[]} xs @param {bigint} acc @returns {bigint} */
function acr_quic__listByteSum(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return acr_quic__listByteSum(tail(xs), al_wrap((acc + al_len(head(xs)))));
  }
}

/**
 * Decrypt and process one packet (pkt starts at the packet; h parsed from it); a client drops server
 * Initials with a non-empty token (RFC 9000 Section 17.2.2).
 */
// local
/** @param {AcrQuic__QConn} c @param {string} pkt @param {AcrQuic__QHdr} h @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__onPacket(c, pkt, h, now) {
  const i = ((!al_truthy(acr_quic__qhdrLong(h))) ? 2n : ((acr_quic__qhdrPtype(h) === 0n) ? 0n : ((acr_quic__qhdrPtype(h) === 2n) ? 1n : -1n)));
  const dcid = acr_quic__qhdrDcid(h);
  const dcidOk = al_or(
    qcc.cidsHasLocal(acr_quic__qconnCids(c), dcid),
    () => (
      al_bool((!al_truthy(acr_quic__qconnClient(c)))) &&
      (al_bool((i < 2n)) && al_equal(dcid, acr_quic__qconnOdcid(c)))
    )
  );
  if (((i < 0n) ||
    (!al_truthy(dcidOk)) ||
    (al_truthy(acr_quic__qconnClient(c)) && (i === 0n) && (al_len(acr_quic__qhdrToken(h)) > 0n)))) {
    return c;
  } else {
    const sp = acr_quic__cspace(c, i);
    if (((i === 2n) && (!al_truthy(acr_quic__qconnClient(c))) && (acr_quic__qconnState(c) === 0n))) {
      if (((al_len(acr_quic__qconnEarly(c)) < 16n) &&
        (al_len(pkt) <= 1500n) &&
        (al_wrap((acr_quic__listByteSum(acr_quic__qconnEarly(c), 0n) + al_len(pkt))) <= 16384n))) {
        return acr_quic__qconnWithEarly(c, append(acr_quic__qconnEarly(c), [pkt]));
      } else {
        return c;
      }
    } else if (((i === 2n) && al_truthy(qtx.skuLiveP(acr_quic__qconnKu(c))))) {
      return acr_quic__on1rttPacket(c, pkt, h, now);
    } else if (al_truthy(acr_quic__keysOk(acr_quic__qspaceRx(sp)))) {
      const up = acr_quic__unprotectAny(qhsCipher(acr_quic__qconnHs(c)), pkt, h, acr_quic__qspaceRx(sp), acr_quic__qspaceLargestRx(sp));
      if ((up === null)) {
        return c;
      } else {
        return acr_quic__acceptPacket(c, i, h, up, now);
      }
    } else {
      return c;
    }
  }
}

/** Server: 1-RTT packets that arrived before the handshake completed. */
// local
/** @param {AcrQuic__QConn} c @param {readonly string[]} xs @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__replayEarly(c, xs, now) {
  if (((xs === null) || al_truthy(acr_quic__connDone(c)))) {
    return c;
  } else {
    const h = acr_quic__quicParseHeader(head(xs), 8n);
    return acr_quic__replayEarly(((h === null) ? c : acr_quic__onPacket(c, head(xs), h, now)), tail(xs), now);
  }
}

/**
 * Process every coalesced packet in a datagram; a packet that would not advance strictly past its
 * packet number offset (or past the datagram) ends processing, so the loop always terminates.
 */
// local
/** @param {AcrQuic__QConn} c @param {string} d @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__pktLoop(c, d, now) {
  if (((al_len(d) === 0n) || al_truthy(acr_quic__connDone(c)))) {
    return c;
  } else {
    const h = acr_quic__quicParseHeader(d, 8n);
    if ((h === null)) {
      return c;
    } else {
      const end = acr_quic__qhdrEnd(h);
      if (((end <= acr_quic__qhdrPnoff(h)) || (end <= 0n) || (end > al_len(d)))) {
        return c;
      } else {
        return acr_quic__pktLoop(acr_quic__onPacket(c, al_sub(d, 0n, end), h, now), al_sub(d, end, al_len(d)), now);
      }
    }
  }
}

/** Find a PATH_RESPONSE matching want in fs. */
// local
/** @param {readonly AcrQuic__QFrame[]} fs @param {string} want @returns {boolean} */
function acr_quic__hasPathResp(fs, want) {
  return (
    (!(fs === null))
      ? al_or(
        (() => {
          const __xar_m = head(fs);
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FPathResponse")) {
            const d = __xar_m.data;
            return ctEq(d, want);
          }
          return null;
        })(),
        () => acr_quic__hasPathResp(tail(fs), want)
      )
      : null
  );
}

/** Extract the first PATH_CHALLENGE token in fs, or "". */
// local
/** @param {readonly AcrQuic__QFrame[]} fs @returns {string} */
function acr_quic__firstPathChal(fs) {
  if ((fs === null)) {
    return "";
  } else {
    const __xar_m = head(fs);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FPathChallenge")) {
      const d = __xar_m.data;
      return d;
    }
    return acr_quic__firstPathChal(tail(fs));
  }
}

/**
 * Handle an authenticated 1-RTT datagram from a new peer address (RFC 9000 Section 9):
 * drop unauthenticated or replayed (duplicate PN) packets before touching candidate state, promote on
 * matching PATH_RESPONSE (resetting CC/RTT on IP change per Section 9.4), else probe padded to 1200 B
 * when the 3x anti-amplification budget allows (RFC 9000 Section 8.2.1).
 */
// local
/** @param {AcrQuic__QConn} c @param {string} d @param {string} ip @param {bigint} port @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__onMigDgram(c, d, ip, port, now) {
  if ((!(acr_quic__qconnState(c) === 1n))) {
    return c;
  } else {
    const h = acr_quic__quicParseHeader(d, 8n);
    if (((h === null) ||
      al_truthy(acr_quic__qhdrLong(h)) ||
      (!(al_truthy(qcc.cidsHasLocal(acr_quic__qconnCids(c), acr_quic__qhdrDcid(h))))) ||
      (!al_truthy(qtx.skuLiveP(acr_quic__qconnKu(c)))))) {
      return c;
    } else {
      const cEx = acr_quic__expirePrevKu(c, now);
      const sp2 = acr_quic__qconnSp2(cEx);
      const res = qtx.skuUnprotect1rtt(
        acr_quic__qconnKu(cEx),
        d,
        acr_quic__qhdrPnoff(h),
        acr_quic__qhdrEnd(h),
        acr_quic__qspaceLargestRx(sp2)
      );
      const st = qtx.skuopenresStatus(res);
      const ku2 = qtx.skuopenresKu(res);
      if ((st === 0n)) {
        return acr_quic__openFailed(cEx, ku2);
      } else if (al_truthy(reservedSet(null, qtx.skuopenresB0(res)))) {
        return acr_quic__fail(cEx, 10n, "reserved header bits set");
      } else if (al_truthy(acr_quic__quicPnWindowDup(acr_quic__qspaceRxRanges(sp2), acr_quic__qspaceRxFloor(sp2), qtx.skuopenresPn(res)))) {
        return cEx;
      } else {
        const up = acr_quic__makeQpacket(qtx.skuopenresPn(res), qtx.skuopenresPayload(res), qtx.skuopenresB0(res));
        const fs = acr_quic__quicDecodeFrames(acr_quic__qpacketPayload(up));
        if ((fs === null)) {
          return acr_quic__fail(cEx, 7n, "frame encoding error");
        } else {
          const c0 = acr_quic__commit1rttKu(cEx, res, st, ku2, now);
          const sp2b = acr_quic__qconnSp2(c0);
          const p0 = acr_quic__qconnPath(c0);
          if ((al_equal(ip, qcc.qpathIp(p0)) &&
            (port === qcc.qpathPort(p0)) &&
            (al_len(qcc.qpathChallenge(p0)) > 0n) &&
            al_truthy(acr_quic__hasPathResp(fs, qcc.qpathChallenge(p0))))) {
            const c1 = acr_quic__qconnWithCc(c0, qcc.cubicOnPathChange(acr_quic__qconnCc(c0), acr_quic__qconnIp(c0), ip));
            return acr_quic__acceptPacket(acr_quic__qconnWithPath(
              acr_quic__qconnWithPort(acr_quic__qconnWithIp(c1, ip), port),
              qcc.pathClear(p0)
            ), 2n, h, up, now);
          } else {
            const p1 = qcc.pathStartProbe(p0, ip, port, al_len(d), now);
            const rchal = acr_quic__firstPathChal(fs);
            const pfs = (
              (al_len(rchal) > 0n)
                ? [AcrQuic__FPathResponse(rchal), AcrQuic__FPathChallenge(qcc.qpathChallenge(p1))]
                : [AcrQuic__FPathChallenge(qcc.qpathChallenge(p1))]
            );
            const kuM = acr_quic__qconnKu(c0);
            const canSeal = al_bool((qtx.qslotkuTxPkts(kuM) < al_wrap((qtx.qslotkuConfLimit(kuM) - 1n))));
            const pn = acr_quic__qspaceNextPn(sp2b);
            const pr = (
              al_truthy(canSeal)
                ? qtx.skuMigFinishProbe(
                  p1,
                  kuM,
                  acr_quic__qconnDcid(c0),
                  pn,
                  acr_quic__qspaceLargestAcked(sp2b),
                  acr_quic__quicEncodeFrames(pfs)
                )
                : cons(p1, null)
            );
            const c1 = (
              al_truthy(tail(pr))
                ? acr_quic__qconnWithKu(
                  acr_quic__cset(c0, 2n, acr_quic__qspaceWithNextPn(sp2b, al_wrap((pn + 1n)))),
                  qtx.skuIncTxPkts(kuM)
                )
                : c0
            );
            return acr_quic__acceptPacket(acr_quic__qconnWithPath(c1, head(pr)), 2n, h, up, now);
          }
        }
      }
    }
  }
}

/** Entry point for a datagram from the network; closing connections answer with CONNECTION_CLOSE. */
// local
/** @param {AcrQuic__QConn} c @param {string} d @param {string} ip @param {bigint} port @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__onDgram(c, d, ip, port, now) {
  if ((!(al_equal(ip, acr_quic__qconnIp(c)) && (port === acr_quic__qconnPort(c))))) {
    return acr_quic__onMigDgram(c, d, ip, port, now);
  } else if ((acr_quic__qconnState(c) === 2n)) {
    const c1 = acr_quic__qconnWithRxBytes(c, al_wrap((acr_quic__qconnRxBytes(c) + al_len(d))));
    if ((acr_quic__qconnCloseResends(c1) < 3n)) {
      return acr_quic__qconnWithCloseDue(c1, true);
    } else {
      return c1;
    }
  } else if ((acr_quic__qconnState(c) === 3n)) {
    return c;
  } else {
    const c0 = (
      al_truthy(acr_quic__qconnValidated(c))
        ? c
        : acr_quic__qconnWithRxBytes(c, al_wrap((acr_quic__qconnRxBytes(c) + al_len(d))))
    );
    const c1 = acr_quic__pktLoop(c0, d, now);
    if (((acr_quic__qconnState(c1) === 1n) &&
      (!al_truthy(acr_quic__qconnClient(c1))) &&
      (!(acr_quic__qconnEarly(c1) === null)))) {
      return acr_quic__replayEarly(acr_quic__qconnWithEarly(c1, null), acr_quic__qconnEarly(c1), now);
    } else {
      return c1;
    }
  }
}

/** Process a batch of datagrams returned by udp-recv-batch. */
// local
/** @param {AcrQuic__QConn} c @param {readonly [string, [string, readonly bigint[]]][]} ds @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__onDgrams(c, ds, now) {
  if ((ds === null)) {
    return c;
  } else {
    const it = head(ds);
    return acr_quic__onDgrams(acr_quic__onDgram(c, head(it), head(tail(it)), head(tail(tail(it))), now), tail(ds), now);
  }
}

/** Build a fresh offline connection for deterministic quic-debug-* test hooks. */
// local
/** @param {boolean} client @param {string} ip @param {bigint} port @param {AcrQuic__QuicConfig} cfg @param {string} seed @returns {AcrQuic__QConn} */
function acr_quic__debugConn(client, ip, port, cfg, seed) {
  return acr_quic__newConn(client, -1n, ip, port, "peerscid", "ourscid1", "origdcid", cfg, seed, 0n, null, 0n, null, null);
}

/**
 * Test hook: process frames as the payload of one packet in space i of a fresh connection (space 2
 * starts established) and report (err-code close-space streams rx-data buffered-bytes chunks
 * contiguous-offset accept-queue app-pending rx-max-data).
 */
/** @param {AcrQuic__QuicConfig} cfg @param {boolean} client @param {bigint} i @param {readonly AcrQuic__QFrame[]} fs @returns {readonly bigint[]} */
function acr_quic__quicDebugFrames(cfg, client, i, fs) {
  const c0 = acr_quic__debugConn(client, "", 0n, cfg, sha256("acr_quic debug"));
  const c = acr_quic__framesLoop(((i === 2n) ? acr_quic__qconnWithState(c0, 1n) : c0), i, fs, 0n);
  const sp = acr_quic__cspace(c, i);
  const cr = acr_quic__qspaceCryptoRx(sp);
  const tot = streamTotalsMap(acr_quic__qconnStreams(c), mapKeys(acr_quic__qconnStreams(c)), 0n, 0n, 0n);
  return [
    acr_quic__qconnErrCode(c),
    acr_quic__closeSpace(c),
    al_len(acr_quic__qconnStreams(c)),
    qflowRxData(acr_quic__qconnFlow(c)),
    al_wrap((nth(0n, tot) + ckBytes(cr))),
    al_wrap((nth(1n, tot) + ckCount(cr))),
    al_wrap((nth(2n, tot) + acr_quic__qspaceCryptoRxOff(sp))),
    al_len(acr_quic__qconnNewStreams(c)),
    al_len(acr_quic__qspacePending(acr_quic__qconnSp2(c))),
    qflowRxMaxData(acr_quic__qconnFlow(c))
  ];
}

/**
 * Test hook: abort (twice when abort, taking in-order then out-of-order STREAM data in between) bidi stream 0 of a fresh
 * client, its "GET" request buffered or sent with FIN (sent), then consume n bytes; return the frames queued for 1-RTT.
 */
/** @param {AcrQuic__QuicConfig} cfg @param {boolean} sent @param {boolean} abort @param {bigint} n @returns {readonly AcrQuic__QFrame[]} */
function acr_quic__quicDebugAbort(cfg, sent, abort, n) {
  const st = qstreamWithTxFin(newStream(0n, 65536n, 65536n), true);
  const c0 = acr_quic__putStream(acr_quic__qconnWithState(acr_quic__debugConn(true, "", 0n, cfg, sha256("acr_quic debug")), 1n), (
    al_truthy(sent)
      ? qstreamWithTxFinSent(qstreamWithTxOff(st, 3n), true)
      : qtx.streamAppendTx(st, "GET", true)
  ));
  const c1 = (
    al_truthy(abort)
      ? acr_quic__abortStream(acr_quic__streamRx(acr_quic__streamRx(acr_quic__abortStream(c0, 0n, 268n), 0n, 0n, "ab", null), 0n, 10n, "xy", null), 0n, 268n)
      : c0
  );
  return acr_quic__qspacePending(
    acr_quic__qconnSp2(
      (
        acr_quic__qconnStreams(c1).has(0n)
          ? acr_quic__consumeCredit(c1, (acr_quic__qconnStreams(c1).get(0n) ?? null), n)
          : c1
      )
    )
  );
}

/**
 * Feed datagrams into conn (from its peer address) one at a time, recording (err-code ack-pending recv)
 * after each and clearing ack-pending as a flush would.
 */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @param {readonly string[]} ds @param {readonly (readonly bigint[])[]} acc @returns {readonly (readonly bigint[])[]} */
function acr_quic__debugDgramsLoop(c, i, ds, acc) {
  if ((ds === null)) {
    return reverse(acc);
  } else {
    const c1 = acr_quic__onDgram(c, head(ds), acr_quic__qconnIp(c), acr_quic__qconnPort(c), 0n);
    const sp = acr_quic__cspace(c1, i);
    return acr_quic__debugDgramsLoop(acr_quic__cset(c1, i, acr_quic__qspaceWithAckPending(sp, null)), i, tail(ds), cons(
      [
        acr_quic__qconnErrCode(c1),
        (al_truthy(acr_quic__qspaceAckPending(sp)) ? 1n : 0n),
        qcntRecv(acr_quic__qconnCnt(c1))
      ],
      acc
    ));
  }
}

/**
 * Test hook: run raw datagrams through the receive path of a fresh connection (scid "ourscid1",
 * original DCID "origdcid", Initial keys only) and report (err-code ack-pending recv-count) of space i
 * after each datagram.
 */
/** @param {AcrQuic__QuicConfig} cfg @param {boolean} client @param {bigint} i @param {readonly string[]} ds @returns {readonly (readonly bigint[])[]} */
function acr_quic__quicDebugDgrams(cfg, client, i, ds) {
  return acr_quic__debugDgramsLoop(acr_quic__debugConn(client, "", 0n, cfg, sha256("acr_quic debug")), i, ds, null);
}

/**
 * Packets pn, pn+step, ... below hi added to st: packet pn has 1000 + 50 * (pn mod 5) bytes, was sent at
 * time 10 + pn and carries MAX_DATA pn.
 */
// local
/** @param {bigint} pn @param {bigint} hi @param {bigint} step @param {Senttree<AcrQuic__QFrame>} st @returns {Senttree<AcrQuic__QFrame>} */
function acr_quic__debugSent(pn, hi, step, st) {
  if ((pn >= hi)) {
    return st;
  } else {
    return acr_quic__debugSent(al_wrap((pn + step)), hi, step, snPut(
      st,
      makeQsent(
        pn,
        al_wrap((10n + pn)),
        al_wrap((1000n + al_wrap((50n * al_mod(pn, 5n))))),
        [AcrQuic__FMaxData(pn)]
      )
    ));
  }
}

/** Order-sensitive digest of queued MAX_DATA frames: the sum of (position + 1) * limit. */
// local
/** @param {readonly AcrQuic__QFrame[]} fs @param {bigint} i @param {bigint} acc @returns {bigint} */
function acr_quic__pendingDigest(fs, i, acc) {
  if ((fs === null)) {
    return acc;
  } else {
    return acr_quic__pendingDigest(tail(fs), al_wrap((i + 1n)), (() => {
      const __xar_m = head(fs);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FMaxData")) {
        const v = __xar_m.limit;
        return al_wrap((acc + al_wrap((al_wrap((i + 1n)) * v))));
      }
      return acc;
    })());
  }
}

/** Run k PTO expiries. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} k @returns {AcrQuic__QConn} */
function acr_quic__debugPtos(c, k) {
  if ((k <= 0n)) {
    return c;
  } else {
    return acr_quic__debugPtos(acr_quic__onPto(c), al_wrap((k - 1n)));
  }
}

/** Test hook: feed an ACK into an established connection with n/step packets in flight, then run PTOs. */
/** @param {AcrQuic__QuicConfig} cfg @param {bigint} n @param {bigint} step @param {readonly AcrQuic__QFrame[]} fs @param {bigint} now @param {bigint} ptos @returns {readonly bigint[]} */
function acr_quic__quicDebugAcks(cfg, n, step, fs, now, ptos) {
  const sec = sha256("acr_quic debug acks");
  const c0 = acr_quic__qconnWithKu(
    acr_quic__qconnWithState(acr_quic__debugConn(null, "", 0n, cfg, sha256("acr_quic debug")), 1n),
    qtx.skuInit(qc.cipherChacha20Poly1305(), sec, sec)
  );
  const sp = acr_quic__cspace(c0, 2n);
  const sent = acr_quic__debugSent(0n, n, imax(step, 1n), sntip());
  const c1 = acr_quic__qconnWithCc(
    acr_quic__cset(c0, 2n, acr_quic__qspaceWithNextPn(acr_quic__qspaceWithSent(sp, sent), n)),
    qcongWithBif(acr_quic__qconnCc(c0), sentBytes(snAll(sent, null), 0n))
  );
  const c = acr_quic__debugPtos(acr_quic__framesLoop(c1, 2n, fs, now), ptos);
  const sp2 = acr_quic__cspace(c, 2n);
  const left = snAll(acr_quic__qspaceSent(sp2), null);
  const ptoDl = acr_quic__ptoDeadline(c, 2n);
  const _w = qtx.skuWipeBang(acr_quic__qconnKu(c));
  return [
    acr_quic__qconnErrCode(c),
    al_len(left),
    qcongBif(acr_quic__qconnCc(c)),
    acr_quic__qspaceLargestAcked(sp2),
    qcongCwnd(acr_quic__qconnCc(c)),
    qcntLost(acr_quic__qconnCnt(c)),
    al_len(acr_quic__qspacePending(sp2)),
    pnSum(left, 0n),
    acr_quic__lossDeadline(c, 2n),
    ptoDl,
    acr_quic__pendingDigest(acr_quic__qspacePending(sp2), 0n, 0n)
  ];
}

/** Feed (dgram . (ip . port)) migration test datagrams into c. */
// local
/** @param {AcrQuic__QConn} c @param {readonly [string, [string, bigint]][]} ds @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__debugMigLoop(c, ds, now) {
  if ((ds === null)) {
    return c;
  } else {
    const x = head(ds);
    return acr_quic__debugMigLoop(acr_quic__onDgram(c, head(x), head(tail(x)), tail(tail(x)), now), tail(ds), al_wrap((now + 1000n)));
  }
}

/** Test hook: run 1-RTT migration on a seeded path; return (ip port cwnd srtt challenge probe-len). */
/** @param {AcrQuic__QuicConfig} cfg @param {string} seed @param {readonly [string, [string, bigint]][]} ds @returns {readonly string[]} */
function acr_quic__quicDebugMig(cfg, seed, ds) {
  const sec = sha256("acr_quic debug mig");
  const cc0 = qcongWithSrtt(qcongWithCwnd(qcc.cubicNewCong(), 60000n), 20000000n);
  const c00 = acr_quic__debugConn(null, "10.0.0.1", 4433n, cfg, seed);
  const c0 = acr_quic__qconnWithHs(
    acr_quic__qconnWithCc(
      acr_quic__qconnWithKu(
        acr_quic__qconnWithState(c00, 1n),
        qtx.skuInit(qc.cipherChacha20Poly1305(), sec, sec)
      ),
      cc0
    ),
    qhsWithCipher(acr_quic__qconnHs(c00), qc.cipherChacha20Poly1305())
  );
  const c = acr_quic__debugMigLoop(c0, ds, 1000n);
  const _w = qtx.skuWipeBang(acr_quic__qconnKu(c));
  return [
    acr_quic__qconnIp(c),
    al_str(acr_quic__qconnPort(c)),
    al_str(qcongCwnd(acr_quic__qconnCc(c))),
    al_str(qcongSrtt(acr_quic__qconnCc(c))),
    qcc.qpathChallenge(acr_quic__qconnPath(c)),
    al_str(al_len(qcc.qpathProbe(acr_quic__qconnPath(c))))
  ];
}

/** Test hook: exercise 1-RTT Key Update, migration AEAD limits, build-packet short-circuit, and MTU cap. */
/** @param {AcrQuic__QuicConfig} cfg @param {bigint} cipher @param {string} txSec @param {string} rxSec @param {bigint} st0 @param {bigint} integLim @param {bigint} confLim @param {bigint} mode @param {readonly [string, [string, bigint]][]} ds @returns {readonly bigint[]} */
function acr_quic__quicDebugKu(cfg, cipher, txSec, rxSec, st0, integLim, confLim, mode, ds) {
  const ku0 = qtx.qslotkuWithConfLimit(
    qtx.qslotkuWithIntegLimit(qtx.skuInit(cipher, txSec, rxSec), integLim),
    confLim
  );
  const c00 = acr_quic__debugConn(al_bool((st0 === 0n)), "10.0.0.1", 4433n, cfg, sha256("debug-ku"));
  const c0 = acr_quic__qconnWithFlow(
    acr_quic__qconnWithKu(
      acr_quic__qconnWithHs(
        acr_quic__qconnWithState(c00, st0),
        qhsWithCipher(acr_quic__qconnHs(c00), cipher)
      ),
      ku0
    ),
    qflowWithPeerMaxUdp(qflowWithPeerMaxData(acr_quic__qconnFlow(c00), 65536n), 65527n)
  );
  const res = ((mode === 0n) ? cons(acr_quic__debugMigLoop(c0, ds, 1000n), "") : ((mode === 1n) ? acr_quic__buildPacket(acr_quic__qconnWithKu(c0, qtx.qslotkuWithTxPkts(ku0, confLim)), 2n, [AcrQuic__FPing()], 1000n) : (() => {
    const c1 = acr_quic__qconnWithSendq(
      acr_quic__putStream(c0, qtx.streamAppendTx(newStream(1n, 65536n, 65536n), zeros(2000n), null)),
      [1n]
    );
    const np = acr_quic__nextPacket(c1, 2n);
    return acr_quic__buildPacket(head(np), 2n, tail(np), 1000n);
  })()));
  const ku = acr_quic__qconnKu(head(res));
  const out = [
    acr_quic__qconnErrCode(head(res)),
    qtx.qslotkuRxPhase(ku),
    qtx.qslotkuTxPhase(ku),
    qtx.qslotkuUpdates(ku),
    qtx.qslotkuRxFails(ku),
    qtx.qslotkuTxPkts(ku),
    acr_quic__qspaceNextPn(acr_quic__qconnSp2(head(res))),
    al_len(tail(res))
  ];
  const _w = qtx.skuWipeBang(ku);
  return out;
}

/** ACK frame for the received ranges of a space. */
// local
/** @param {AcrQuic__QSpace} sp @returns {AcrQuic__QFrame} */
function acr_quic__makeAck(sp) {
  return AcrQuic__FAck(0n, takeRanges(acr_quic__qspaceRxRanges(sp), 16n, null));
}

/** Take queued frames in order while they fit in room bytes; returns (taken-reversed . rest). */
// local
/** @param {readonly AcrQuic__QFrame[]} fs @param {bigint} room @param {readonly AcrQuic__QFrame[]} acc @returns {[readonly AcrQuic__QFrame[], readonly AcrQuic__QFrame[]]} */
function acr_quic__takePending(fs, room, acc) {
  if ((fs === null)) {
    return cons(acc, null);
  } else {
    const n = al_len(acr_quic__quicEncodeFrame(head(fs)));
    if ((n > room)) {
      return cons(acc, fs);
    } else {
      return acr_quic__takePending(tail(fs), al_wrap((room - n)), cons(head(fs), acc));
    }
  }
}

/** Pack STREAM frames round-robin; blocked streams rejoin on MAX_DATA or MAX_STREAM_DATA. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} room @param {readonly AcrQuic__QFrame[]} acc @param {bigint} tries @returns {[AcrQuic__QConn, readonly AcrQuic__QFrame[]]} */
function acr_quic__fillStreams(c, room, acc, tries) {
  const q = acr_quic__qconnSendq(c);
  if (((q === null) || (room < 48n) || (tries > 64n))) {
    return cons(c, acc);
  } else {
    const sid = head(q);
    const rest = tail(q);
    if ((!acr_quic__qconnStreams(c).has(sid))) {
      return acr_quic__fillStreams(acr_quic__qconnWithSendq(c, rest), room, acc, tries);
    } else {
      const fs = qtx.fillOneStream((acr_quic__qconnStreams(c).get(sid) ?? null), acr_quic__qconnFlow(c), sid, room);
      if ((!al_truthy(qtx.fillstepOk(fs)))) {
        return acr_quic__fillStreams(acr_quic__qconnWithSendq(c, rest), room, acc, al_wrap((tries + 1n)));
      } else {
        const nq = (al_truthy(qtx.fillstepMore(fs)) ? append(rest, [sid]) : rest);
        const c1 = acr_quic__qconnWithFlow(
          acr_quic__qconnWithSendq(acr_quic__putStream(c, qtx.fillstepSt(fs)), nq),
          qtx.fillstepFl(fs)
        );
        const c2 = (al_truthy(qtx.fillstepFin(fs)) ? acr_quic__maybeGc(c1, sid) : c1);
        return acr_quic__fillStreams(c2, al_wrap((room - qtx.fillstepUsed(fs))), cons(AcrQuic__FStream(sid, qtx.fillstepOff(fs), qtx.fillstepData(fs), qtx.fillstepFin(fs)), acc), tries);
      }
    }
  }
}

/**
 * Choose the frames of the next packet in space i: ACK first, then queued frames, then stream data,
 * with ack-eliciting content limited by the congestion window unless PTO probes are owed.
 */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @returns {[AcrQuic__QConn, readonly AcrQuic__QFrame[]]} */
function acr_quic__nextPacket(c, i) {
  const sp = acr_quic__cspace(c, i);
  const cc = acr_quic__qconnCc(c);
  const ack = (al_truthy(acr_quic__qspaceAckPending(sp)) ? [acr_quic__makeAck(sp)] : null);
  const baseRoom = (
    (i === 2n)
      ? qtx.appFrameRoom(
        acr_quic__quicconfigMaxDgram(acr_quic__qconnCfg(c)),
        qflowPeerMaxUdp(acr_quic__qconnFlow(c))
      )
      : 1080n
  );
  const room = al_wrap((baseRoom - ((ack === null) ? 0n : al_len(acr_quic__quicEncodeFrame(head(ack))))));
  const can = (al_bool((qcongProbes(cc) > 0n)) || al_bool((al_wrap((qcongBif(cc) + 1200n)) <= qcongCwnd(cc))));
  const tp = (
    ((!al_truthy(can)) || (acr_quic__qspacePending(sp) === null))
      ? cons(null, acr_quic__qspacePending(sp))
      : acr_quic__takePending(acr_quic__qspacePending(sp), room, null)
  );
  const taken = head(tp);
  const c0 = (
    ((ack === null) && (taken === null))
      ? c
      : acr_quic__cset(c, i, acr_quic__qspaceWithPending(acr_quic__qspaceWithAckPending(sp, null), tail(tp)))
  );
  const dpr = acr_quic__countPathResps(taken, 0n);
  const c1 = (
    (dpr > 0n)
      ? acr_quic__qconnWithPathResps(c0, imax(0n, al_wrap((acr_quic__qconnPathResps(c0) - dpr))))
      : c0
  );
  const fr = (
    (al_truthy(can) &&
      (i === 2n) &&
      (acr_quic__qconnState(c) === 1n) &&
      (!(acr_quic__qconnSendq(c1) === null)))
      ? acr_quic__fillStreams(c1, al_wrap((room - ((taken === null) ? 0n : al_len(acr_quic__quicEncodeFrames(taken))))), null, 0n)
      : cons(c1, null)
  );
  return cons(head(fr), append(ack, reverse(taken), reverse(tail(fr))));
}

/** True when fs contains PATH_CHALLENGE or PATH_RESPONSE (must be padded to 1200 B per RFC 9000 Section 8.2.1). */
// local
/** @param {readonly AcrQuic__QFrame[]} fs @returns {boolean} */
function acr_quic__hasPathFrame(fs) {
  if ((fs === null)) {
    return null;
  } else {
    const __xar_m = head(fs);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FPathChallenge")) {
      return true;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FPathResponse")) {
      return true;
    }
    return acr_quic__hasPathFrame(tail(fs));
  }
}

/**
 * Protect frames as the next packet of space i (reserving 1 packet for terminal close at conf-limit - 1)
 * and flag client Initial discard upon sending the first Handshake packet (RFC 9001 Section 4.9.1).
 */
// local
/** @param {AcrQuic__QConn} c0 @param {bigint} i @param {readonly AcrQuic__QFrame[]} fs @param {bigint} now @returns {[AcrQuic__QConn, string]} */
function acr_quic__buildPacket(c0, i, fs, now) {
  const ku0 = acr_quic__qconnKu(c0);
  const c = (
    ((i === 2n) && (qtx.qslotkuTxPkts(ku0) >= al_wrap((qtx.qslotkuConfLimit(ku0) - 1n))))
      ? (
        al_truthy(qtx.skuCanInitiate(ku0, acr_quic__qspaceLargestAcked(acr_quic__qconnSp2(c0))))
          ? acr_quic__rotateTxKeys(c0)
          : acr_quic__fail(c0, 15n, "AEAD_LIMIT_REACHED")
      )
      : c0
  );
  if (al_truthy(acr_quic__connDone(c))) {
    return cons(c, "");
  } else {
    const sp = acr_quic__cspace(c, i);
    const pn = acr_quic__qspaceNextPn(sp);
    const elic = acr_quic__framesEliciting(fs);
    const tx = acr_quic__qspaceTx(sp);
    const rawFs = acr_quic__quicEncodeFrames(fs);
    const pkt = (
      (i === 2n)
        ? qtx.skuProtect1rtt(
          acr_quic__qconnKu(c),
          acr_quic__qconnDcid(c),
          pn,
          acr_quic__qspaceLargestAcked(sp),
          rawFs,
          (al_truthy(acr_quic__hasPathFrame(fs)) ? acr_quic__ampOk(c, 1200n) : null)
        )
        : qtx.protectSpacePkt(
          i,
          qhsCipher(acr_quic__qconnHs(c)),
          0n,
          acr_quic__qconnDcid(c),
          acr_quic__qconnScid(c),
          pn,
          acr_quic__qspaceLargestAcked(sp),
          rawFs,
          acr_quic__qkeysKey(tx),
          acr_quic__qkeysIv(tx),
          acr_quic__qkeysHp(tx),
          null
        )
    );
    const cnt = acr_quic__qconnCnt(c);
    const app = ((i === 2n) ? elic : null);
    const every = acr_quic__quicconfigDropEvery(acr_quic__qconnCfg(c));
    const drop = (
      al_truthy(app)
        ? (al_bool((every > 0n)) && al_bool((al_mod(qcntAppElic(cnt), every) === al_wrap((every - 1n)))))
        : null
    );
    const cc = acr_quic__qconnCc(c);
    const sp2 = acr_quic__qspaceWithNextPn(
      (
        al_truthy(elic)
          ? acr_quic__qspaceWithSent(sp, snPut(acr_quic__qspaceSent(sp), makeQsent(pn, now, al_len(pkt), fs)))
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
    const c1 = ((i === 2n) ? acr_quic__qconnWithKu(c, qtx.skuIncTxPkts(acr_quic__qconnKu(c))) : c);
    const c2 = (
      (al_truthy(acr_quic__qconnClient(c1)) &&
        (i === 1n) &&
        al_truthy(acr_quic__keysOk(acr_quic__qspaceTx(acr_quic__qconnSp0(c1)))))
        ? acr_quic__qconnWithDiscard(c1, (acr_quic__qconnDiscard(c1) | 1n))
        : c1
    );
    return cons(
      acr_quic__addTx(acr_quic__qconnWithCnt(acr_quic__qconnWithCc(acr_quic__cset(c2, i, sp2), cc2), cnt2), al_len(pkt)),
      (al_truthy(drop) ? "" : pkt)
    );
  }
}

/** Transmit accumulated burst acc via GSO/sendmmsg and update QGso only when telemetry changed. */
// local
/** @param {AcrQuic__QConn} c @param {readonly string[]} acc @caps !io @returns {AcrQuic__QConn} */
function acr_quic__flushGso(c, acc) {
  if ((acc === null)) {
    return c;
  } else {
    const g0 = acr_quic__qconnGso(c);
    const g1 = qtx.txGsoSend(acr_quic__qconnFd(c), acr_quic__qconnIp(c), acr_quic__qconnPort(c), acc, g0);
    if ((al_eq(qtx.qgsoOk(g0), qtx.qgsoOk(g1)) && (qtx.qgsoBursts(g0) === qtx.qgsoBursts(g1)))) {
      return c;
    } else {
      return acr_quic__qconnWithGso(c, g1);
    }
  }
}

/** Collect packets for space i up to burst cap and transmit via UDP_SEGMENT GSO with sendmmsg fallback. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @param {bigint} now @param {bigint} n @param {bigint} lim @param {readonly string[]} acc @caps !io @returns {AcrQuic__QConn} */
function acr_quic__flushBatch(c, i, now, n, lim, acc) {
  if (((n >= lim) ||
    al_truthy(acr_quic__connDone(c)) ||
    (!(al_truthy(acr_quic__spaceTxOk(c, i)))) ||
    (!(al_truthy(acr_quic__ampOk(c, maxPkt())))))) {
    return acr_quic__flushGso(c, acc);
  } else {
    const r = acr_quic__nextPacket(c, i);
    const fs = tail(r);
    if ((fs === null)) {
      return acr_quic__flushGso(head(r), acc);
    } else {
      const bp = acr_quic__buildPacket(head(r), i, fs, now);
      return acr_quic__flushBatch(head(bp), i, now, al_wrap((n + 1n)), lim, ((al_len(tail(bp)) > 0n) ? cons(tail(bp), acc) : acc));
    }
  }
}

/** Send packets in space i honouring CUBIC paced burst cap and anti-amplification budget. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} i @param {bigint} now @param {bigint} n @caps !io @returns {AcrQuic__QConn} */
function acr_quic__flushSpace(c, i, now, n) {
  if ((!(al_truthy(acr_quic__spaceTxOk(c, i))))) {
    return c;
  } else {
    return acr_quic__flushBatch(c, i, now, n, ((i === 2n) ? qcc.cubicBurstCap(acr_quic__qconnCc(c)) : 16n), null);
  }
}

/** Send any pending migration PATH_CHALLENGE/PATH_RESPONSE probe to the candidate peer address. */
// local
/** @param {AcrQuic__QConn} c @caps !io @returns {AcrQuic__QConn} */
function acr_quic__flushMigProbe(c) {
  const p = acr_quic__qconnPath(c);
  const pkt = qcc.qpathProbe(p);
  if ((al_len(pkt) === 0n)) {
    return c;
  } else {
    acr_net.acrUdpSendToOpt(acr_quic__qconnFd(c), qcc.qpathIp(p), qcc.qpathPort(p), pkt, 0n);
    return acr_quic__qconnWithPath(c, qcc.qpathWithProbe(p, ""));
  }
}

/** Discard the spaces flagged by the handshake once their final ACKs went out (no copy when none is flagged). */
// local
/** @param {AcrQuic__QConn} c @returns {AcrQuic__QConn} */
function acr_quic__applyDiscards(c) {
  const d = acr_quic__qconnDiscard(c);
  const c1 = (((d & 1n) === 1n) ? acr_quic__discardSpace(c, 0n) : c);
  const c2 = (((d & 2n) === 2n) ? acr_quic__discardSpace(c1, 1n) : c1);
  if ((d === 0n)) {
    return c;
  } else {
    return acr_quic__qconnWithDiscard(c2, 0n);
  }
}

/** Transmit everything that is ready in all spaces; closing connections only repeat their close. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} now @caps !io @returns {AcrQuic__QConn} */
function acr_quic__flush(c, now) {
  if ((acr_quic__qconnState(c) === 3n)) {
    return c;
  } else if ((acr_quic__qconnState(c) === 2n)) {
    if ((!al_truthy(acr_quic__qconnCloseDue(c)))) {
      return c;
    } else if ((!(al_truthy(acr_quic__ampOk(c, al_len(acr_quic__qconnCloseDgram(c))))))) {
      return acr_quic__qconnWithCloseDue(c, null);
    } else {
      acr_net.acrUdpSendToOpt(
        acr_quic__qconnFd(c),
        acr_quic__qconnIp(c),
        acr_quic__qconnPort(c),
        acr_quic__qconnCloseDgram(c),
        0n
      );
      return acr_quic__addTx(acr_quic__qconnWithCloseResends(
        acr_quic__qconnWithCloseDue(c, null),
        al_wrap((acr_quic__qconnCloseResends(c) + 1n))
      ), al_len(acr_quic__qconnCloseDgram(c)));
    }
  } else {
    return acr_quic__applyDiscards(acr_quic__flushSpace(acr_quic__flushSpace(acr_quic__flushSpace(acr_quic__flushMigProbe(c), 0n, now, 0n), 1n, now, 0n), 2n, now, 0n));
  }
}

/** Highest space with send keys, preferring 1-RTT for application closes. */
// local
/** @param {AcrQuic__QConn} c @returns {bigint} */
function acr_quic__closeSpace(c) {
  return qtx.closeSpaceIdx(
    acr_quic__keysOk(acr_quic__qspaceTx(acr_quic__qconnSp0(c))),
    acr_quic__keysOk(acr_quic__qspaceTx(acr_quic__qconnSp1(c))),
    qtx.skuLiveP(acr_quic__qconnKu(c)),
    acr_quic__qconnState(c)
  );
}

/** Send CONNECTION_CLOSE immediately and enter the closing state, enforcing the 1-RTT AEAD send budget. */
// local
/** @param {AcrQuic__QConn} c @param {boolean} app @param {bigint} code @param {string} reason @param {bigint} now @caps !io @returns {AcrQuic__QConn} */
function acr_quic__localClose(c, app, code, reason, now) {
  const i = acr_quic__closeSpace(c);
  const f = (
    (al_truthy(app) && (i === 2n))
      ? AcrQuic__FConnClose(true, code, 0n, reason)
      : AcrQuic__FConnClose(null, (al_truthy(app) ? 12n : code), 0n, reason)
  );
  const sp = ((i < 0n) ? acr_quic__cspace(c, 0n) : acr_quic__cspace(c, i));
  const tx = acr_quic__qspaceTx(sp);
  const ku = acr_quic__qconnKu(c);
  const inBudget = (al_bool((!(i === 2n))) || al_bool((qtx.qslotkuTxPkts(ku) < qtx.qslotkuConfLimit(ku))));
  const pkt = (
    al_truthy(inBudget)
      ? (
        (i === 2n)
          ? qtx.skuProtect1rtt(
            ku,
            acr_quic__qconnDcid(c),
            acr_quic__qspaceNextPn(sp),
            acr_quic__qspaceLargestAcked(sp),
            acr_quic__quicEncodeFrame(f),
            null
          )
          : qtx.protectSpacePkt(
            i,
            qhsCipher(acr_quic__qconnHs(c)),
            0n,
            acr_quic__qconnDcid(c),
            acr_quic__qconnScid(c),
            acr_quic__qspaceNextPn(sp),
            acr_quic__qspaceLargestAcked(sp),
            acr_quic__quicEncodeFrame(f),
            acr_quic__qkeysKey(tx),
            acr_quic__qkeysIv(tx),
            acr_quic__qkeysHp(tx),
            null
          )
      )
      : ""
  );
  const sendable = ((al_len(pkt) > 0n) ? acr_quic__ampOk(c, al_len(pkt)) : null);
  const _s = (
    al_truthy(sendable)
      ? acr_net.acrUdpSendToOpt(acr_quic__qconnFd(c), acr_quic__qconnIp(c), acr_quic__qconnPort(c), pkt, 0n)
      : null
  );
  const c1 = (((i === 2n) && (al_len(pkt) > 0n)) ? acr_quic__qconnWithKu(c, qtx.skuIncTxPkts(ku)) : c);
  return acr_quic__addTx(acr_quic__qconnWithLocalCode(
    acr_quic__qconnWithCloseDgram(acr_quic__qconnWithState(c1, 2n), pkt),
    code
  ), (al_truthy(sendable) ? al_len(pkt) : 0n));
}

/** Result of a read attempt: status 0 nothing yet, 1 data/FIN delivered, 2 error. */
class AcrQuic__RdRes {
  constructor(c, status, data, fin) {
    this.c = c;
    this.status = status;
    this.data = data;
    this.fin = fin;
    Object.freeze(this);
  }
}

/** Raise the receive windows after the application consumed n bytes; a stopped or reset stream gets only MAX_DATA. */
// local
/** @param {AcrQuic__QConn} c @param {Qstream} st @param {bigint} n @returns {AcrQuic__QConn} */
function acr_quic__consumeCredit(c, st, n) {
  const cfg = acr_quic__qconnCfg(c);
  const w = ((qstreamRxReset(st) === -1n) ? acr_quic__quicconfigMaxStreamData(cfg) : 0n);
  const r = flowConsumeCredit(st, acr_quic__qconnFlow(c), w, acr_quic__quicconfigMaxData(cfg), n);
  const c1 = acr_quic__qconnWithFlow(acr_quic__putStream(c, creditresSt(r)), creditresFl(r));
  const c2 = (
    (creditresSmax(r) > 0n)
      ? acr_quic__queueFrame(c1, 2n, AcrQuic__FMaxStreamData(qstreamId(st), creditresSmax(r)))
      : c1
  );
  if ((creditresCmax(r) > 0n)) {
    return acr_quic__queueFrame(c2, 2n, AcrQuic__FMaxData(creditresCmax(r)));
  } else {
    return c2;
  }
}

/** Deliver everything readable on stream sid. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} sid @returns {AcrQuic__RdRes} */
function acr_quic__readReady(c, sid) {
  if ((!acr_quic__qconnStreams(c).has(sid))) {
    return acr_quic__makeRdres(c, 2n, "", null);
  } else {
    const st = (acr_quic__qconnStreams(c).get(sid) ?? null);
    const fin = (al_bool((qstreamRxFin(st) >= 0n)) && al_bool((qstreamRxOff(st) === qstreamRxFin(st))));
    if ((qstreamRxReset(st) >= 0n)) {
      return acr_quic__makeRdres(c, 2n, "", null);
    } else if ((qstreamRxReadyLen(st) > 0n)) {
      const p = qtx.pullRxChunks(qstreamRxReady(st), qstreamRxReadyLen(st), fin, 3600n);
      const data = qtx.rxpullData(p);
      const pfin = qtx.rxpullFin(p);
      const st2 = qstreamWithFinDelivered(
        qstreamWithRxReadyLen(qstreamWithRxReady(st, qtx.rxpullRest(p)), qtx.rxpullRestLen(p)),
        pfin
      );
      const c1 = acr_quic__consumeCredit(c, st2, al_len(data));
      return acr_quic__makeRdres((al_truthy(pfin) ? acr_quic__maybeGc(c1, sid) : c1), 1n, data, pfin);
    } else if (al_truthy(fin)) {
      return acr_quic__makeRdres(
        acr_quic__maybeGc(acr_quic__putStream(c, qstreamWithFinDelivered(st, true)), sid),
        1n,
        "",
        true
      );
    } else if ((acr_quic__qconnState(c) >= 2n)) {
      return acr_quic__makeRdres(c, 2n, "", null);
    } else if ((al_truthy(acr_quic__localSid(c, sid)) && al_truthy(uniSid(sid)))) {
      return acr_quic__makeRdres(c, 2n, "", null);
    } else {
      return acr_quic__makeRdres(c, 0n, "", null);
    }
  }
}

/** Send a read reply in either QRRpc (for combined open+send+recv) or QRData shape. */
// local
/** @param {AcrQuic__QPend} p @param {string} data @param {boolean} fin @param {boolean} ok @caps !actors @returns {boolean} */
function acr_quic__replyRead(p, data, fin, ok) {
  return send(
    acr_quic__qpendReply(p),
    (
      al_truthy(acr_quic__qpendRpc(p))
        ? AcrQuic__QRRpc(acr_quic__qpendTag(p), acr_quic__qpendSid(p), data, fin, ok)
        : AcrQuic__QRData(acr_quic__qpendTag(p), data, fin, ok)
    )
  );
}

/** Answer or keep pending stream reads (c is returned as is when every waiter keeps waiting). */
// local
/** @param {AcrQuic__QConn} c @param {readonly AcrQuic__QPend[]} ps @param {readonly AcrQuic__QPend[]} keep @param {bigint} now @caps !actors @returns {AcrQuic__QConn} */
function acr_quic__serviceReads(c, ps, keep, now) {
  if ((ps === null)) {
    if ((al_len(keep) === al_len(acr_quic__qconnReads(c)))) {
      return c;
    } else {
      return acr_quic__qconnWithReads(c, reverse(keep));
    }
  } else {
    const p = head(ps);
    const r = acr_quic__readReady(c, acr_quic__qpendSid(p));
    const st = acr_quic__rdresStatus(r);
    if ((st === 1n)) {
      acr_quic__replyRead(p, acr_quic__rdresData(r), acr_quic__rdresFin(r), true);
      return acr_quic__serviceReads(acr_quic__rdresC(r), tail(ps), keep, now);
    } else if ((st === 2n)) {
      acr_quic__replyRead(p, "", null, null);
      return acr_quic__serviceReads(acr_quic__rdresC(r), tail(ps), keep, now);
    } else if ((acr_quic__qpendDeadline(p) <= now)) {
      acr_quic__replyRead(p, "", null, true);
      return acr_quic__serviceReads(acr_quic__rdresC(r), tail(ps), keep, now);
    } else {
      return acr_quic__serviceReads(acr_quic__rdresC(r), tail(ps), cons(p, keep), now);
    }
  }
}

/** Reply to an accept-stream waiter, optionally bundling ready bidi request bytes + FIN (rpc = t). */
// local
/** @param {AcrQuic__QConn} c @param {AcrQuic__QPend} p @param {bigint} sid @caps !actors @returns {AcrQuic__QConn} */
function acr_quic__deliverAccept(c, p, sid) {
  if ((!al_truthy(acr_quic__qpendRpc(p)))) {
    send(acr_quic__qpendReply(p), AcrQuic__QRInt(acr_quic__qpendTag(p), sid));
    return c;
  } else {
    const r = (al_truthy(uniSid(sid)) ? acr_quic__makeRdres(c, 0n, "", null) : acr_quic__readReady(c, sid));
    if ((acr_quic__rdresStatus(r) === 1n)) {
      send(
        acr_quic__qpendReply(p),
        AcrQuic__QRRpc(acr_quic__qpendTag(p), sid, acr_quic__rdresData(r), acr_quic__rdresFin(r), true)
      );
      return acr_quic__rdresC(r);
    } else {
      send(acr_quic__qpendReply(p), AcrQuic__QRRpc(acr_quic__qpendTag(p), sid, "", null, true));
      return c;
    }
  }
}

/** Hand newly opened peer streams to waiting accept-stream calls. */
// local
/** @param {AcrQuic__QConn} c @param {readonly AcrQuic__QPend[]} ps @param {readonly AcrQuic__QPend[]} keep @param {bigint} now @caps !actors @returns {AcrQuic__QConn} */
function acr_quic__serviceAccepts(c, ps, keep, now) {
  if ((ps === null)) {
    if ((al_len(keep) === al_len(acr_quic__qconnAccepts(c)))) {
      return c;
    } else {
      return acr_quic__qconnWithAccepts(c, reverse(keep));
    }
  } else {
    const p = head(ps);
    const ns = acr_quic__qconnNewStreams(c);
    if ((!(ns === null))) {
      return acr_quic__serviceAccepts(acr_quic__deliverAccept(acr_quic__qconnWithNewStreams(c, tail(ns)), p, head(ns)), tail(ps), keep, now);
    } else if (((acr_quic__qconnState(c) >= 2n) || (acr_quic__qpendDeadline(p) <= now))) {
      send(
        acr_quic__qpendReply(p),
        (
          al_truthy(acr_quic__qpendRpc(p))
            ? AcrQuic__QRRpc(acr_quic__qpendTag(p), -1n, "", null, null)
            : AcrQuic__QRInt(acr_quic__qpendTag(p), -1n)
        )
      );
      return acr_quic__serviceAccepts(c, tail(ps), keep, now);
    } else {
      return acr_quic__serviceAccepts(c, tail(ps), cons(p, keep), now);
    }
  }
}

/** Answer handshake completion waiters. */
// local
/** @param {AcrQuic__QConn} c @param {readonly AcrQuic__QPend[]} ps @param {readonly AcrQuic__QPend[]} keep @param {bigint} now @caps !actors @returns {AcrQuic__QConn} */
function acr_quic__serviceReadys(c, ps, keep, now) {
  if ((ps === null)) {
    if ((al_len(keep) === al_len(acr_quic__qconnReadys(c)))) {
      return c;
    } else {
      return acr_quic__qconnWithReadys(c, reverse(keep));
    }
  } else {
    const p = head(ps);
    if (((acr_quic__qconnState(c) >= 1n) || (acr_quic__qpendDeadline(p) <= now))) {
      send(
        acr_quic__qpendReply(p),
        AcrQuic__QRBool(acr_quic__qpendTag(p), al_bool((acr_quic__qconnState(c) === 1n)))
      );
      return acr_quic__serviceReadys(c, tail(ps), keep, now);
    } else {
      return acr_quic__serviceReadys(c, tail(ps), cons(p, keep), now);
    }
  }
}

/** Answer every kind of pending call (skipping empty waiter lists to avoid redundant QConn copies). */
// local
/** @param {AcrQuic__QConn} c @param {bigint} now @caps !actors @returns {AcrQuic__QConn} */
function acr_quic__service(c, now) {
  const c1 = (
    (acr_quic__qconnReads(c) === null)
      ? c
      : acr_quic__serviceReads(c, acr_quic__qconnReads(c), null, now)
  );
  const c2 = (
    (acr_quic__qconnAccepts(c1) === null)
      ? c1
      : acr_quic__serviceAccepts(c1, acr_quic__qconnAccepts(c1), null, now)
  );
  if ((acr_quic__qconnReadys(c2) === null)) {
    return c2;
  } else {
    return acr_quic__serviceReadys(c2, acr_quic__qconnReadys(c2), null, now);
  }
}

/** Snapshot connection statistics. */
// local
/** @param {AcrQuic__QConn} c @returns {AcrQuic__QuicStats} */
function acr_quic__statsOf(c) {
  const cc = acr_quic__qconnCc(c);
  const cnt = acr_quic__qconnCnt(c);
  return acr_quic__makeQuicstats(
    acr_quic__qconnState(c),
    qcongCwnd(cc),
    imin(qcongSsthresh(cc), 1000000000n),
    qcongBif(cc),
    qcntSent(cnt),
    qcntRecv(cnt),
    qcntLost(cnt),
    qcntRetx(cnt),
    qcntDropped(cnt),
    al_wrap(al_div(qcongSrtt(cc), 1000n)),
    acr_quic__qconnPeerCode(c),
    acr_quic__qconnLocalCode(c),
    al_len(acr_quic__qconnStreams(c)),
    acr_quic__qconnDcid(c)
  );
}

/** Open a local stream if the peer's stream limit allows; returns (conn . sid or -1). */
// local
/** @param {AcrQuic__QConn} c @param {boolean} bidi @returns {[AcrQuic__QConn, bigint]} */
function acr_quic__apiOpen(c, bidi) {
  if ((!(acr_quic__qconnState(c) === 1n))) {
    return cons(c, -1n);
  } else {
    const r = flowOpenStream(
      acr_quic__qconnFlow(c),
      acr_quic__qconnClient(c),
      bidi,
      acr_quic__quicconfigMaxStreamData(acr_quic__qconnCfg(c))
    );
    if ((r === null)) {
      return cons(c, -1n);
    } else {
      return cons(acr_quic__qconnWithFlow(acr_quic__putStream(c, tail(r)), head(r)), qstreamId(tail(r)));
    }
  }
}

/** Buffer application data (and FIN) on a stream we may send on. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} sid @param {string} data @param {boolean} fin @returns {[AcrQuic__QConn, boolean]} */
function acr_quic__apiSend(c, sid, data, fin) {
  if (((!acr_quic__qconnStreams(c).has(sid)) || (!(acr_quic__qconnState(c) === 1n)))) {
    return cons(c, null);
  } else {
    const st = (acr_quic__qconnStreams(c).get(sid) ?? null);
    if ((al_truthy(qstreamTxFin(st)) ||
      al_truthy(qstreamTxReset(st)) ||
      (al_truthy(uniSid(sid)) && (!(al_truthy(acr_quic__localSid(c, sid))))))) {
      return cons(c, null);
    } else {
      return cons(acr_quic__enqueueSend(acr_quic__putStream(c, qtx.streamAppendTx(st, data, fin)), sid), true);
    }
  }
}

/** Earliest pending-call deadline. */
// local
/** @param {readonly AcrQuic__QPend[]} ps @param {bigint} best @returns {bigint} */
function acr_quic__pendDeadline(ps, best) {
  if ((ps === null)) {
    return best;
  } else {
    return acr_quic__pendDeadline(tail(ps), dlMin(best, acr_quic__qpendDeadline(head(ps))));
  }
}

/** Next timer deadline: loss, PTO, call deadlines, idle and handshake timeouts, close drain and linger. */
// local
/** @param {AcrQuic__QConn} c @returns {bigint} */
function acr_quic__nextDeadline(c) {
  const calls = acr_quic__pendDeadline(acr_quic__qconnReads(c), acr_quic__pendDeadline(acr_quic__qconnAccepts(c), acr_quic__pendDeadline(acr_quic__qconnReadys(c), -1n)));
  const cr = acr_quic__qconnCloseReq(c);
  return qtx.kuNextDeadline(
    acr_quic__qconnState(c),
    acr_quic__qconnClient(c),
    calls,
    ((cr === null) ? -1n : acr_quic__qpendDeadline(cr)),
    acr_quic__qconnLinger(c),
    acr_quic__qconnBorn(c),
    acr_quic__hsTimeoutNs(c),
    acr_quic__qconnLastRx(c),
    acr_quic__quicconfigIdleMs(acr_quic__qconnCfg(c)),
    acr_quic__ptoAny(c),
    acr_quic__lossDeadline(c, 0n),
    acr_quic__lossDeadline(c, 1n),
    acr_quic__lossDeadline(c, 2n)
  );
}

/** Timer expiry: time-threshold losses, PTO probes, prev-phase key expiry, idle and server handshake timeouts. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__onTimer(c, now) {
  if ((acr_quic__qconnState(c) >= 2n)) {
    return c;
  } else {
    const c0 = acr_quic__expirePrevKu(c, now);
    const c1 = acr_quic__detectLoss(acr_quic__detectLoss(acr_quic__detectLoss(c0, 0n, now), 1n, now), 2n, now);
    const pto = acr_quic__ptoAny(c1);
    const c2 = (((pto >= 0n) && (pto <= now)) ? acr_quic__onPto(c1) : c1);
    if (al_truthy(qtx.connIdleExpired(
      now,
      acr_quic__qconnLastRx(c2),
      acr_quic__quicconfigIdleMs(acr_quic__qconnCfg(c2)),
      acr_quic__qconnClient(c2),
      acr_quic__qconnState(c2),
      acr_quic__qconnBorn(c2),
      acr_quic__hsTimeoutNs(c2)
    ))) {
      return acr_quic__qconnWithState(c2, 3n);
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
/** @param {AcrQuic__QConn} c @param {bigint} now @caps (!io !actors) @returns {AcrQuic__QConn} */
function acr_quic__checkClose(c, now) {
  const cr = acr_quic__qconnCloseReq(c);
  const doneAll = (
    al_bool((acr_quic__qconnSendq(c) === null)) &&
    (
      al_bool((acr_quic__qspacePending(acr_quic__qconnSp2(c)) === null)) &&
      al_bool((snCount(acr_quic__qspaceSent(acr_quic__qconnSp2(c))) === 0n))
    )
  );
  const c1 = (((acr_quic__qconnErrCode(c) >= 0n) && (acr_quic__qconnState(c) < 2n)) ? acr_quic__localClose(c, null, acr_quic__qconnErrCode(c), acr_quic__qconnErrReason(c), now) : (((!(cr === null)) &&
    (acr_quic__qconnState(c) < 2n) &&
    ((acr_quic__qconnState(c) === 0n) || al_truthy(doneAll) || (acr_quic__qpendDeadline(cr) <= now))) ? acr_quic__localClose(c, true, acr_quic__qconnCloseCode(c), acr_quic__qconnCloseReason(c), now) : c));
  const done = al_bool((acr_quic__qconnState(c1) >= 2n));
  const cr1 = acr_quic__qconnCloseReq(c1);
  const c2 = (
    ((!al_truthy(done)) || (cr1 === null))
      ? c1
      : (() => {
        send(acr_quic__qpendReply(cr1), AcrQuic__QRBool(acr_quic__qpendTag(cr1), true));
        return acr_quic__qconnWithCloseReq(c1, null);
      })()
  );
  const ep = acr_quic__qconnEndpoint(c2);
  if ((al_truthy(done) && (acr_quic__qconnLinger(c2) === 0n))) {
    if ((ep === null)) {
      null;
    } else {
      send(
        ep,
        AcrQuic__QConnDown(
          (
            (acr_quic__qconnState(c2) === 2n)
              ? [acr_quic__qconnOdcid(c2)]
              : cons(acr_quic__qconnOdcid(c2), qcc.cidsLocalList(acr_quic__qconnCids(c2)))
          )
        )
      );
    }
    return acr_quic__qconnWithLinger(
      c2,
      al_wrap((now + (al_truthy(acr_quic__qconnClient(c2)) ? 3000000000n : 1000000000n)))
    );
  } else {
    return c2;
  }
}

/** Tell the endpoint a server connection is ready to be accepted (once). */
// local
/** @param {AcrQuic__QConn} c @caps !actors @returns {AcrQuic__QConn} */
function acr_quic__announce(c) {
  const ep = acr_quic__qconnEndpoint(c);
  if ((al_truthy(acr_quic__qconnAnnounced(c)) || (!(acr_quic__qconnState(c) === 1n)) || (ep === null))) {
    return c;
  } else {
    send(ep, AcrQuic__QConnUp(self()));
    return acr_quic__qconnWithAnnounced(c, true);
  }
}

/** Absorb further queued datagrams before flushing so one flush acknowledges a burst. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} n @caps (!io !actors) @returns {AcrQuic__QConn} */
function acr_quic__drainDgrams(c, n) {
  if ((n >= 32n)) {
    return c;
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return c;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QDgram")) {
        const d = __xar_m.data;
        const ip = __xar_m.ip;
        const port = __xar_m.port;
        return acr_quic__drainDgrams(acr_quic__onDgram(c, d, ip, port, sysTimeNs()), al_wrap((n + 1n)));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QDgrams")) {
        const ds = __xar_m.items;
        return acr_quic__drainDgrams(acr_quic__onDgrams(c, ds, sysTimeNs()), al_wrap((n + al_len(ds))));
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
/** @param {AcrQuic__QConn} c @caps (!io !actors) @returns {[AcrQuic__QConn, boolean]} */
function acr_quic__apiMigrate(c) {
  const ok = (
    al_truthy(acr_quic__qconnClient(c))
      ? (
        al_bool((acr_quic__qconnState(c) === 1n)) &&
        al_bool((!al_truthy(qflowPeerNoMig(acr_quic__qconnFlow(c)))))
      )
      : null
  );
  const popped = (al_truthy(ok) ? qcc.cidsPopPeer(acr_quic__qconnCids(c)) : null);
  const b = ((popped === null) ? null : qtx.bindAnyUdp(acr_quic__qconnIp(c)));
  if (((popped === null) || (b === null))) {
    return cons(c, null);
  } else {
    const nfd = head(b);
    const me = self();
    const nrd = spawn(
      (() => {
        return acr_quic__readerStart(nfd, me);
      }),
      null
    );
    const _m = monitor(nrd);
    const oldRd = acr_quic__qconnRd(c);
    const _cl = ((oldRd === null) ? true : qtx.closeAfterReaderGeneric(oldRd, acr_quic__qconnFd(c)));
    const nt = qcc.pathNextToken(acr_quic__qconnPath(c), acr_quic__qconnIp(c), acr_quic__qconnPort(c));
    const p1 = qcc.pathRecordClientChal(head(nt), tail(nt), sysTimeNs());
    const c1 = acr_quic__qconnWithDcid(
      acr_quic__qconnWithCids(
        acr_quic__qconnWithPath(acr_quic__qconnWithRd(acr_quic__qconnWithFd(c, nfd), nrd), p1),
        head(popped)
      ),
      tail(tail(popped))
    );
    const c2 = acr_quic__queueFrame(acr_quic__queueFrame(c1, 2n, AcrQuic__FPathChallenge(tail(nt))), 2n, AcrQuic__FRetireConnId(head(tail(popped))));
    return cons(c2, true);
  }
}

/** Synchronize newly issued or retired local CIDs with the endpoint's routing table before flushing. */
// local
/** @param {AcrQuic__QConn} c @caps !actors @returns {AcrQuic__QConn} */
function acr_quic__syncEpCids(c) {
  const ep = acr_quic__qconnEndpoint(c);
  const cs = acr_quic__qconnCids(c);
  if (((ep === null) || ((qcc.qcidsEpReg(cs) === null) && (qcc.qcidsEpUnreg(cs) === null)))) {
    return c;
  } else {
    if ((qcc.qcidsEpReg(cs) === null)) {
      null;
    } else {
      send(ep, AcrQuic__QRegCids(self(), qcc.qcidsEpReg(cs)));
    }
    if ((qcc.qcidsEpUnreg(cs) === null)) {
      null;
    } else {
      send(ep, AcrQuic__QConnDown(qcc.qcidsEpUnreg(cs)));
    }
    return acr_quic__qconnWithCids(c, qcc.cidsClearEp(cs));
  }
}

/**
 * Answer every pending call before the connection actor exits, deterministically wipe all 1-RTT SecretSlots,
 * and close client reader/socket if owned.
 */
// local
/** @param {AcrQuic__QConn} c @caps (!io !actors) @returns {string} */
function acr_quic__connExit(c) {
  qtx.skuWipeBang(acr_quic__qconnKu(c));
  acr_quic__service(c, al_wrap((sysTimeNs() + 1000000000000000n)));
  {
    const rd = acr_quic__qconnRd(c);
    if ((al_truthy(acr_quic__qconnClient(c)) && (!(rd === null)))) {
      qtx.closeAfterReaderGeneric(rd, acr_quic__qconnFd(c));
    }
  }
  return sym("closed");
}

/** Advance transmission and timers before handling a message already dequeued by the send batcher. */
// local
/** @param {AcrQuic__QConn} c @param {(AcrQuic__QMsg | null)} next @caps (!io !actors) @returns {string} */
function acr_quic__connStepNext(c, next) {
  const now = sysTimeNs();
  const c1 = acr_quic__syncEpCids(acr_quic__checkClose(c, now));
  const c2 = acr_quic__announce(acr_quic__flush(c1, now));
  const c3 = acr_quic__service(c2, now);
  if (((acr_quic__qconnState(c3) >= 2n) &&
    (acr_quic__qconnLinger(c3) > 0n) &&
    (now >= acr_quic__qconnLinger(c3)))) {
    return acr_quic__connExit(c3);
  } else if ((next === null)) {
    return acr_quic__connLoop(c3);
  } else {
    return acr_quic__connOnMsg(c3, next);
  }
}

/** Run the normal connection progress step when no message has yet been dequeued. */
// local
/** @param {AcrQuic__QConn} c @caps (!io !actors) @returns {string} */
function acr_quic__connStep(c) {
  return acr_quic__connStepNext(c, null);
}

/** Initiate an RFC 9001 Section 6.2 self-initiated Key Update when allowed; returns (conn . ok). */
// local
/** @param {AcrQuic__QConn} c @returns {[AcrQuic__QConn, boolean]} */
function acr_quic__apiKeyUpdate(c) {
  if (((acr_quic__qconnState(c) === 1n) &&
    al_truthy(qtx.skuCanInitiate(acr_quic__qconnKu(c), acr_quic__qspaceLargestAcked(acr_quic__qconnSp2(c)))))) {
    return cons(acr_quic__queueFrame(acr_quic__rotateTxKeys(c), 2n, AcrQuic__FPing()), true);
  } else {
    return cons(c, null);
  }
}

/** Append a waiter for reply/tag on sid that expires tmo ms from now (rpc t answers with QRRpc). */
// local
/** @param {readonly AcrQuic__QPend[]} ps @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {bigint} sid @param {bigint} tmo @param {boolean} rpc @caps !io @returns {readonly AcrQuic__QPend[]} */
function acr_quic__park(ps, reply, tag, sid, tmo, rpc) {
  return append(ps, [acr_quic__makeQpend(reply, tag, sid, deadlineAfter(sysTimeNs(), tmo), rpc)]);
}

/** Handle QRecv on the fast path: reply immediately if data/EOF/error is already buffered, else park. */
// local
/** @param {AcrQuic__QConn} c @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {bigint} sid @param {bigint} tmo @caps (!io !actors) @returns {string} */
function acr_quic__handleRecv(c, reply, tag, sid, tmo) {
  const r = acr_quic__readReady(c, sid);
  const st = acr_quic__rdresStatus(r);
  if ((st === 1n)) {
    send(reply, AcrQuic__QRData(tag, acr_quic__rdresData(r), acr_quic__rdresFin(r), true));
    const c1 = acr_quic__rdresC(r);
    if ((acr_quic__qspacePending(acr_quic__qconnSp2(c1)) === null)) {
      return acr_quic__connLoop(c1);
    } else {
      return acr_quic__connStep(c1);
    }
  } else if ((st === 2n)) {
    send(reply, AcrQuic__QRData(tag, "", null, null));
    return acr_quic__connLoop(c);
  } else if ((tmo <= 0n)) {
    send(reply, AcrQuic__QRData(tag, "", null, true));
    return acr_quic__connLoop(c);
  } else {
    return acr_quic__connLoop(acr_quic__qconnWithReads(c, acr_quic__park(acr_quic__qconnReads(c), reply, tag, sid, tmo, null)));
  }
}

/** Queue an RPC's final write and park its reader, or report that the stream cannot send. */
// local
/** @param {AcrQuic__QConn} c @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {bigint} sid @param {string} data @param {bigint} tmo @caps (!io !actors) @returns {AcrQuic__QConn} */
function acr_quic__queueRpc(c, reply, tag, sid, data, tmo) {
  const r = ((sid < 0n) ? cons(c, null) : acr_quic__apiSend(c, sid, data, true));
  const c1 = head(r);
  if (al_truthy(tail(r))) {
    return acr_quic__qconnWithReads(c1, acr_quic__park(acr_quic__qconnReads(c1), reply, tag, sid, tmo, true));
  } else {
    send(reply, AcrQuic__QRRpc(tag, sid, "", null, null));
    return c1;
  }
}

/** Open a stream unless gated and GOAWAY has frozen opens; returns (conn . sid or -1). */
// local
/** @param {AcrQuic__QConn} c @param {boolean} bidi @param {boolean} gated @returns {[AcrQuic__QConn, bigint]} */
function acr_quic__gatedOpen(c, bidi, gated) {
  if ((al_truthy(gated) && (acr_quic__qconnAppGoaway(c) >= 0n))) {
    return cons(c, -1n);
  } else {
    return acr_quic__apiOpen(c, bidi);
  }
}

/** Open a stream and buffer data (and FIN) on it, replying with its id or -1. */
// local
/** @param {AcrQuic__QConn} c @param {Pid<AcrQuic__QReply>} reply @param {bigint} tag @param {boolean} bidi @param {string} data @param {boolean} fin @param {boolean} gated @caps !actors @returns {AcrQuic__QConn} */
function acr_quic__openSend(c, reply, tag, bidi, data, fin, gated) {
  const ro = acr_quic__gatedOpen(c, bidi, gated);
  const rs = ((tail(ro) < 0n) ? cons(head(ro), null) : acr_quic__apiSend(head(ro), tail(ro), data, fin));
  send(reply, AcrQuic__QRInt(tag, (al_truthy(tail(rs)) ? tail(ro) : -1n)));
  return head(rs);
}

/**
 * Apply a stream write command as (conn . bytes written), or nil for any other message; a multiplexed RPC
 * allocates its bidirectional stream unless GOAWAY has frozen opens.
 */
// local
/** @param {AcrQuic__QConn} c @param {AcrQuic__QMsg} msg @caps (!io !actors) @returns {([AcrQuic__QConn, bigint] | null)} */
function acr_quic__writeMsg(c, msg) {
  const __xar_m = msg;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QSendAsync")) {
    const sid = __xar_m.sid;
    const data = __xar_m.data;
    const fin = __xar_m.fin;
    return cons(head(acr_quic__apiSend(c, sid, data, fin)), al_len(data));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QSendPart")) {
    const sid = __xar_m.sid;
    const data = __xar_m.data;
    return cons(head(acr_quic__apiSend(c, sid, data, null)), al_len(data));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QOpenSendRecv")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    const data = __xar_m.data;
    const tmo = __xar_m.tmo;
    const r = acr_quic__gatedOpen(c, true, true);
    return cons(acr_quic__queueRpc(head(r), reply, tag, tail(r), data, tmo), al_len(data));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QSendRecv")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    const sid = __xar_m.sid;
    const data = __xar_m.data;
    const tmo = __xar_m.tmo;
    return cons(acr_quic__queueRpc(c, reply, tag, sid, data, tmo), al_len(data));
  }
  return null;
}

/**
 * Gather at most 16 slab-sized writes without waiting (a larger write ends the burst). Process received
 * datagrams before servicing readers, so DATA already dequeued can satisfy a read whose deadline fell during the burst.
 */
// local
/** @param {AcrQuic__QConn} c @param {bigint} left @caps (!io !actors) @returns {string} */
function acr_quic__connSendBurst(c, left) {
  if ((left <= 0n)) {
    return acr_quic__connStep(c);
  } else {
    const __xar_msg = recvTimeout(0n); // recv-match
    if (__xar_msg === null) {
      return acr_quic__connStep(c);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QDgram")) {
        const d = __xar_m.data;
        const ip = __xar_m.ip;
        const port = __xar_m.port;
        return acr_quic__connStep(acr_quic__drainDgrams(acr_quic__onDgram(c, d, ip, port, sysTimeNs()), 0n));
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QDgrams")) {
        const ds = __xar_m.items;
        return acr_quic__connStep(acr_quic__drainDgrams(acr_quic__onDgrams(c, ds, sysTimeNs()), 0n));
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        return acr_quic__connStep(c);
      }
      const next = __xar_m;
      const w = acr_quic__writeMsg(c, next);
      if ((w === null)) {
        return acr_quic__connStepNext(c, next);
      } else {
        return acr_quic__connSendBurst(head(w), ((tail(w) > 3600n) ? 0n : al_wrap((left - 1n))));
      }
    }
  }
}

/** Wait for the first message or timer before starting another connection turn. */
// local
/** @param {AcrQuic__QConn} c @caps (!io !actors) @returns {string} */
function acr_quic__connLoop(c) {
  const dl = acr_quic__nextDeadline(c);
  const ms = (
    (dl < 0n)
      ? 60000n
      : imax(0n, imin(60000n, al_wrap(al_div(al_wrap((al_wrap((dl - sysTimeNs())) + 999999n)), 1000000n))))
  );
  const __xar_msg = recvTimeout(ms); // recv-match
  if (__xar_msg === null) {
    return acr_quic__connStep(acr_quic__onTimer(c, sysTimeNs()));
  } else {
    const __xar_m = __xar_msg[1];
    if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
      return acr_quic__connLoop(c);
    }
    const msg = __xar_m;
    return acr_quic__connOnMsg(c, msg);
  }
}

/** Enforce absolute handshake deadline even during continuous datagram traffic. */
// local
/** @param {AcrQuic__QConn} c @param {bigint} now @returns {AcrQuic__QConn} */
function acr_quic__checkHsDeadline(c, now) {
  if (((!al_truthy(acr_quic__qconnClient(c))) &&
    (acr_quic__qconnState(c) === 0n) &&
    al_truthy(qtx.connIdleExpired(
      now,
      acr_quic__qconnLastRx(c),
      acr_quic__quicconfigIdleMs(acr_quic__qconnCfg(c)),
      null,
      0n,
      acr_quic__qconnBorn(c),
      acr_quic__hsTimeoutNs(c)
    )))) {
    return acr_quic__qconnWithState(c, 3n);
  } else {
    return c;
  }
}

/** Dispatch one connection command or network datagram, preserving the per-stream send order. */
// local
/** @param {AcrQuic__QConn} c @param {AcrQuic__QMsg} msg @caps (!io !actors) @returns {string} */
function acr_quic__connOnMsg(c, msg) {
  const __xar_m = msg;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QDgram")) {
    const d = __xar_m.data;
    const ip = __xar_m.ip;
    const port = __xar_m.port;
    const now = sysTimeNs();
    return acr_quic__connStep(acr_quic__checkHsDeadline(acr_quic__drainDgrams(acr_quic__onDgram(c, d, ip, port, now), 0n), now));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QDgrams")) {
    const ds = __xar_m.items;
    const now = sysTimeNs();
    return acr_quic__connStep(acr_quic__checkHsDeadline(acr_quic__drainDgrams(acr_quic__onDgrams(c, ds, now), 0n), now));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QOpen")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    const bidi = __xar_m.bidi;
    const r = acr_quic__apiOpen(c, bidi);
    send(reply, AcrQuic__QRInt(tag, tail(r)));
    return acr_quic__connLoop(head(r));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QSend")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    const sid = __xar_m.sid;
    const data = __xar_m.data;
    const fin = __xar_m.fin;
    const r = acr_quic__apiSend(c, sid, data, fin);
    send(reply, AcrQuic__QRBool(tag, tail(r)));
    return acr_quic__connStep(head(r));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QSendPart")) {
    const sid = __xar_m.sid;
    const data = __xar_m.data;
    return acr_quic__connLoop(head(acr_quic__apiSend(c, sid, data, null)));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QOpenSend")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    const bidi = __xar_m.bidi;
    const data = __xar_m.data;
    const fin = __xar_m.fin;
    return acr_quic__connStep(acr_quic__openSend(c, reply, tag, bidi, data, fin, null));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QOpenBuf")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    const data = __xar_m.data;
    return acr_quic__connLoop(acr_quic__openSend(c, reply, tag, true, data, null, true));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QSetGoaway")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    const id = __xar_m.id;
    send(reply, AcrQuic__QRBool(tag, true));
    return acr_quic__connLoop(acr_quic__qconnWithAppGoaway(c, id));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QRecv")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    const sid = __xar_m.sid;
    const tmo = __xar_m.tmo;
    return acr_quic__handleRecv(c, reply, tag, sid, tmo);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QReset")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    const sid = __xar_m.sid;
    const code = __xar_m.code;
    const ok = (
      al_bool((acr_quic__qconnState(c) === 1n)) &&
      (
        al_bool(acr_quic__qconnStreams(c).has(sid)) &&
        al_bool((!(al_truthy(uniSid(sid)) && (!(al_truthy(acr_quic__localSid(c, sid)))))))
      )
    );
    send(reply, AcrQuic__QRBool(tag, ok));
    return acr_quic__connStep((al_truthy(ok) ? acr_quic__resetLocal(c, sid, code) : c));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QAbort")) {
    const sid = __xar_m.sid;
    const code = __xar_m.code;
    return acr_quic__connStep(acr_quic__abortStream(c, sid, code));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QAcceptStream")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    const tmo = __xar_m.tmo;
    const ns = acr_quic__qconnNewStreams(c);
    if ((!(ns === null))) {
      send(reply, AcrQuic__QRInt(tag, head(ns)));
      return acr_quic__connLoop(acr_quic__qconnWithNewStreams(c, tail(ns)));
    } else {
      return acr_quic__connStep(acr_quic__qconnWithAccepts(c, acr_quic__park(acr_quic__qconnAccepts(c), reply, tag, -1n, tmo, null)));
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QAcceptStreamData")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    const tmo = __xar_m.tmo;
    const ns = acr_quic__qconnNewStreams(c);
    if ((!(ns === null))) {
      const c1 = acr_quic__deliverAccept(acr_quic__qconnWithNewStreams(c, tail(ns)), acr_quic__makeQpend(reply, tag, -1n, 0n, true), head(ns));
      if ((acr_quic__qspacePending(acr_quic__qconnSp2(c1)) === null)) {
        return acr_quic__connLoop(c1);
      } else {
        return acr_quic__connStep(c1);
      }
    } else {
      return acr_quic__connLoop(acr_quic__qconnWithAccepts(c, acr_quic__park(acr_quic__qconnAccepts(c), reply, tag, -1n, tmo, true)));
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QWaitReady")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    const tmo = __xar_m.tmo;
    return acr_quic__connStep(acr_quic__qconnWithReadys(c, acr_quic__park(acr_quic__qconnReadys(c), reply, tag, -1n, tmo, null)));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QClose")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    const code = __xar_m.code;
    const reason = __xar_m.reason;
    if (((acr_quic__qconnState(c) >= 2n) || (!(acr_quic__qconnCloseReq(c) === null)))) {
      send(reply, AcrQuic__QRBool(tag, true));
      return acr_quic__connStep(c);
    } else {
      return acr_quic__connStep(acr_quic__qconnWithCloseReason(
        acr_quic__qconnWithCloseCode(
          acr_quic__qconnWithCloseReq(
            c,
            acr_quic__makeQpend(reply, tag, -1n, deadlineAfter(sysTimeNs(), 2000n), null)
          ),
          code
        ),
        reason
      ));
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QMigrate")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    const r = acr_quic__apiMigrate(c);
    send(reply, AcrQuic__QRBool(tag, tail(r)));
    return acr_quic__connStep(head(r));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QKeyUpdate")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    const r = acr_quic__apiKeyUpdate(c);
    send(reply, AcrQuic__QRBool(tag, tail(r)));
    return acr_quic__connStep(head(r));
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QKuInfo")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    const ku = acr_quic__qconnKu(c);
    send(reply, AcrQuic__QRPair(tag, qtx.qslotkuTxPhase(ku), qtx.qslotkuUpdates(ku)));
    return acr_quic__connLoop(c);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QGsoInfo")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    const g = acr_quic__qconnGso(c);
    send(reply, AcrQuic__QRPair(tag, qtx.qgsoBursts(g), qtx.qgsoPkts(g)));
    return acr_quic__connLoop(c);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QInfo")) {
    const reply = __xar_m.reply;
    const tag = __xar_m.tag;
    send(reply, AcrQuic__QRInfo(tag, acr_quic__statsOf(c)));
    return acr_quic__connLoop(c);
  }
  const w = acr_quic__writeMsg(c, msg);
  if ((w === null)) {
    return acr_quic__connLoop(c);
  } else {
    return acr_quic__connSendBurst(head(w), ((tail(w) > 3600n) ? 0n : 15n));
  }
}

/** Send pre-chunked datagram sublists to target as QDgram / QDgrams messages. */
// local
/** @param {Pid<AcrQuic__QMsg>} target @param {readonly (readonly [string, [string, readonly bigint[]]][])[]} cs @caps !actors @returns {boolean} */
function acr_quic__sendChunkList(target, cs) {
  if ((cs === null)) {
    return true;
  } else {
    const g = head(cs);
    if ((tail(g) === null)) {
      const x = head(g);
      send(target, AcrQuic__QDgram(head(x), head(tail(x)), head(tail(tail(x)))));
    } else {
      send(target, AcrQuic__QDgrams(g));
    }
    return acr_quic__sendChunkList(target, tail(cs));
  }
}

/** Forward batched datagrams from the UDP socket via UDP_GRO or recvmmsg(2) until owner exits. */
// local
/** @param {bigint} fd @param {Pid<AcrQuic__QMsg>} target @param {boolean} gro @caps (!io !actors) @returns {string} */
function acr_quic__readerLoop(fd, target, gro) {
  const batch = qtx.recvDgramBatch(fd, gro);
  if ((batch === null)) {
    null;
  } else {
    acr_quic__sendChunkList(target, qtx.chunkDgrams(batch));
  }
  const __xar_msg = recvTimeout(0n); // recv-match
  if (__xar_msg === null) {
    return acr_quic__readerLoop(fd, target, gro);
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
/** @param {bigint} fd @param {Pid<AcrQuic__QMsg>} target @caps (!io !actors) @returns {string} */
function acr_quic__readerStart(fd, target) {
  const gro = acr_net.acrUdpSetGro(fd, true);
  monitor(target);
  return acr_quic__readerLoop(fd, target, gro);
}

/** Client connection actor: own the UDP socket and reader, run the connection (conn-exit closes socket/reader). */
// local
/** @param {bigint} fd @param {string} ip @param {bigint} port @param {AcrQuic__QuicConfig} cfg @param {string} seed @param {bigint} cipherPref @caps (!io !actors) @returns {string} */
function acr_quic__clientActor(fd, ip, port, cfg, seed, cipherPref) {
  const me = self();
  const rd = spawn(
    (() => {
      return acr_quic__readerStart(fd, me);
    }),
    null
  );
  const _m = monitor(rd);
  const dcid = al_sub((seedBytes(seed, "dcid")), 0n, 8n);
  const scid = al_sub((seedBytes(seed, "scid")), 0n, 8n);
  const c = acr_quic__newConn(true, fd, ip, port, dcid, scid, dcid, cfg, seed, sysTimeNs(), null, cipherPref, null, rd);
  return acr_quic__connStep(acr_quic__clientStart(c));
}

/** Server connection actor: created by the endpoint for a new client Initial. */
// local
/** @param {bigint} fd @param {string} ip @param {bigint} port @param {string} peerScid @param {string} odcid @param {string} scid @param {AcrQuic__QuicConfig} cfg @param {string} seed @param {Pid<AcrQuic__QMsg>} ep @param {bigint} cipherPref @param {boolean} noMig @caps (!io !actors) @returns {string} */
function acr_quic__serverActor(fd, ip, port, peerScid, odcid, scid, cfg, seed, ep, cipherPref, noMig) {
  return acr_quic__connLoop(acr_quic__newConn(null, fd, ip, port, peerScid, scid, odcid, cfg, seed, sysTimeNs(), ep, cipherPref, noMig, null));
}

/**
 * Listener state: socket, routing table DCID -> connection, monitored live server connection actors,
 * accept queue, waiters, optional TLS 1.3 cipher preference and disable_active_migration flag.
 */
class AcrQuic__QEp {
  constructor(fd, port, cfg, conns, live, ready, waiters, stopping, kills, cipherPref, noMig) {
    this.fd = fd;
    this.port = port;
    this.cfg = cfg;
    this.conns = conns;
    this.live = live;
    this.ready = ready;
    this.waiters = waiters;
    this.stopping = stopping;
    this.kills = kills;
    this.cipherPref = cipherPref;
    this.noMig = noMig;
    Object.freeze(this);
  }
}

/** True when any frame is a non-empty CRYPTO frame. */
// local
/** @param {readonly AcrQuic__QFrame[]} fs @returns {boolean} */
function acr_quic__hasCrypto(fs) {
  if ((fs === null)) {
    return null;
  } else {
    const __xar_m = head(fs);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrQuic__FCrypto")) {
      const d = __xar_m.data;
      if ((al_len(d) > 0n)) {
        return true;
      } else {
        return acr_quic__hasCrypto(tail(fs));
      }
    }
    return acr_quic__hasCrypto(tail(fs));
  }
}

/**
 * True when a new connection's first packet authenticates under RFC 9001 AES-128-GCM Initial keys
 * of its DCID and carries CRYPTO data; checked before any actor or routing entry exists.
 */
// local
/** @param {string} d @param {AcrQuic__QHdr} h @returns {boolean} */
function acr_quic__initialOk(d, h) {
  const k = acr_quic__quicDeriveAes128Keys(head(acr_quic__quicInitialSecrets(acr_quic__qhdrDcid(h))));
  const up = acr_quic__quicUnprotect(d, h, k, -1n);
  const fs = ((up === null) ? null : acr_quic__quicDecodeFrames(acr_quic__qpacketPayload(up)));
  return ((!(fs === null)) ? acr_quic__hasCrypto(fs) : null);
}

/**
 * Route a datagram to its connection, or create a server connection for a new Initial only after
 * the packet authenticated (junk never allocates an actor or a routing entry).
 */
// local
/** @param {AcrQuic__QEp} ep @param {string} d @param {string} ip @param {bigint} port @caps (!io !actors !fs-ro) @returns {AcrQuic__QEp} */
function acr_quic__epRoute(ep, d, ip, port) {
  const dcid = dgramDcid(d);
  const conns = acr_quic__qepConns(ep);
  if (conns.has(dcid)) {
    send((conns.get(dcid) ?? null), AcrQuic__QDgram(d, ip, port));
    return ep;
  } else if (((!(acr_quic__qepStopping(ep) === null)) ||
    (al_len(d) < 1200n) ||
    (al_len(acr_quic__qepLive(ep)) >= maxServerConns()))) {
    return ep;
  } else {
    const h = acr_quic__quicParseHeader(d, 8n);
    if (((h === null) ||
      (!al_truthy(acr_quic__qhdrLong(h))) ||
      (!(acr_quic__qhdrPtype(h) === 0n)) ||
      (al_len(acr_quic__qhdrDcid(h)) < 8n) ||
      (!(al_truthy(acr_quic__initialOk(d, h)))))) {
      return ep;
    } else {
      const seed = randomSeed();
      const scid = al_sub((seedBytes(seed, "scid")), 0n, 8n);
      const me = self();
      const fd = acr_quic__qepFd(ep);
      const cfg = acr_quic__qepCfg(ep);
      const cp = acr_quic__qepCipherPref(ep);
      const nm = acr_quic__qepNoMig(ep);
      const pscid = acr_quic__qhdrScid(h);
      const pid = spawn(
        (() => {
          return acr_quic__serverActor(fd, ip, port, pscid, dcid, scid, cfg, seed, me, cp, nm);
        }),
        null
      );
      monitor(pid);
      send(pid, AcrQuic__QDgram(d, ip, port));
      return acr_quic__qepWithLive(
        acr_quic__qepWithConns(ep, mapPut(mapPut(conns, dcid, pid), scid, pid)),
        mapPut(acr_quic__qepLive(ep), pid, 1n)
      );
    }
  }
}

/** Send the datagrams gathered for connection cur (if any) as 4 KiB-slab-friendly QDgrams messages. */
// local
/** @param {(Pid<AcrQuic__QMsg> | null)} cur @param {readonly [string, [string, readonly bigint[]]][]} acc @caps !actors @returns {boolean} */
function acr_quic__routeFlush(cur, acc) {
  if ((cur === null)) {
    return null;
  } else {
    return acr_quic__sendChunkList(cur, qtx.chunkDgrams(reverse(acc)));
  }
}

/**
 * Route a batch of datagrams returned by udp-recv-batch/acr-udp-recv-gro, coalescing consecutive
 * datagrams targeting the same connection pid.
 */
// local
/** @param {AcrQuic__QEp} ep @param {readonly [string, [string, readonly bigint[]]][]} ds @param {(Pid<AcrQuic__QMsg> | null)} cur @param {readonly [string, [string, readonly bigint[]]][]} acc @caps (!io !actors !fs-ro) @returns {AcrQuic__QEp} */
function acr_quic__epRouteRun(ep, ds, cur, acc) {
  if ((ds === null)) {
    acr_quic__routeFlush(cur, acc);
    return ep;
  } else {
    const it = head(ds);
    const conns = acr_quic__qepConns(ep);
    const p = al_map_get_or(conns, dgramDcid(head(it)), null);
    if (((!(p === null)) && al_equal(p, cur))) {
      return acr_quic__epRouteRun(ep, tail(ds), cur, cons(it, acc));
    } else if ((!(p === null))) {
      acr_quic__routeFlush(cur, acc);
      return acr_quic__epRouteRun(ep, tail(ds), p, [it]);
    } else {
      acr_quic__routeFlush(cur, acc);
      return acr_quic__epRouteRun(acr_quic__epRoute(ep, head(it), head(tail(it)), head(tail(tail(it)))), tail(ds), null, null);
    }
  }
}

/** A server connection actor exited: forget it, remove it from the ready queue and drop its routing keys. */
// local
/** @param {AcrQuic__QEp} ep @param {Pid<AcrQuic__QMsg>} p @returns {AcrQuic__QEp} */
function acr_quic__epDown(ep, p) {
  const conns = acr_quic__qepConns(ep);
  const live = acr_quic__qepLive(ep);
  return acr_quic__qepWithReady(
    acr_quic__qepWithLive(
      acr_quic__qepWithConns(ep, mapDelKeys(conns, mapKeysFor(conns, mapKeys(conns), p, null))),
      (live.has(p) ? mapDel(live, p) : live)
    ),
    listDropEq(acr_quic__qepReady(ep), p, null)
  );
}

/** Match ready connections with accept waiters and expire waiters. */
// local
/** @param {AcrQuic__QEp} ep @param {readonly AcrQuic__QPend[]} ws @param {readonly AcrQuic__QPend[]} keep @param {bigint} now @caps !actors @returns {AcrQuic__QEp} */
function acr_quic__epService(ep, ws, keep, now) {
  if ((ws === null)) {
    return acr_quic__qepWithWaiters(ep, reverse(keep));
  } else {
    const w = head(ws);
    const rd = acr_quic__qepReady(ep);
    if (((!(rd === null)) || (acr_quic__qpendDeadline(w) <= now))) {
      send(
        acr_quic__qpendReply(w),
        AcrQuic__QRConn(acr_quic__qpendTag(w), ((rd === null) ? null : head(rd)))
      );
      return acr_quic__epService(((rd === null) ? ep : acr_quic__qepWithReady(ep, tail(rd))), tail(ws), keep, now);
    } else {
      return acr_quic__epService(ep, tail(ws), cons(w, keep), now);
    }
  }
}

/**
 * Endpoint event loop (message arms re-read the clock after waking); after QStop it waits for every server connection actor to exit, force-killing
 * lingering ones at each soft deadline (up to 10 rounds of 2 s), and closes the shared socket only
 * once every connection actor and the reader confirmed their exit with :DOWN.
 */
// local
/** @param {AcrQuic__QEp} ep @param {Pid<AcrQuic__QMsg>} rd @caps (!io !actors !fs-ro) @returns {string} */
function acr_quic__epLoop(ep, rd) {
  const now = sysTimeNs();
  const st = acr_quic__qepStopping(ep);
  const dl = dlMin(
    acr_quic__pendDeadline(acr_quic__qepWaiters(ep), -1n),
    ((st === null) ? -1n : acr_quic__qpendDeadline(st))
  );
  const ms = (
    (dl < 0n)
      ? 60000n
      : imax(0n, imin(60000n, al_wrap(al_div(al_wrap((al_wrap((dl - now)) + 999999n)), 1000000n))))
  );
  if (((!(st === null)) &&
    ((al_len(acr_quic__qepLive(ep)) === 0n) ||
      ((acr_quic__qpendDeadline(st) <= now) && (acr_quic__qepKills(ep) >= 10n))))) {
    const clean = ((al_len(acr_quic__qepLive(ep)) === 0n) ? qtx.stopReaderGeneric(rd, 10n) : null);
    if (al_truthy(clean)) {
      acr_net.acrUdpClose(acr_quic__qepFd(ep));
    }
    acr_quic__epService(acr_quic__qepWithReady(ep, null), acr_quic__qepWaiters(ep), null, al_wrap((now + 1000000000000000n)));
    send(acr_quic__qpendReply(st), AcrQuic__QRBool(acr_quic__qpendTag(st), clean));
    return sym("stopped");
  } else if (((!(st === null)) && (acr_quic__qpendDeadline(st) <= now))) {
    qtx.killAllGeneric(mapKeys(acr_quic__qepLive(ep)));
    return acr_quic__epLoop(acr_quic__qepWithKills(
      acr_quic__qepWithStopping(
        ep,
        acr_quic__makeQpend(
          acr_quic__qpendReply(st),
          acr_quic__qpendTag(st),
          -1n,
          deadlineAfter(now, 2000n),
          null
        )
      ),
      al_wrap((acr_quic__qepKills(ep) + 1n))
    ), rd);
  } else {
    const __xar_msg = recvTimeout(ms); // recv-match
    if (__xar_msg === null) {
      return acr_quic__epLoop(acr_quic__epService(ep, acr_quic__qepWaiters(ep), null, sysTimeNs()), rd);
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QDgram")) {
        const d = __xar_m.data;
        const ip = __xar_m.ip;
        const port = __xar_m.port;
        return acr_quic__epLoop(acr_quic__epRoute(ep, d, ip, port), rd);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QDgrams")) {
        const ds = __xar_m.items;
        return acr_quic__epLoop(acr_quic__epRouteRun(ep, ds, null, null), rd);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QConnUp")) {
        const p = __xar_m.conn;
        return acr_quic__epLoop(acr_quic__epService(acr_quic__qepWithReady(ep, append(acr_quic__qepReady(ep), [p])), acr_quic__qepWaiters(ep), null, sysTimeNs()), rd);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QConnDown")) {
        const cids = __xar_m.cids;
        return acr_quic__epLoop(acr_quic__qepWithConns(ep, mapDelKeys(acr_quic__qepConns(ep), cids)), rd);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QRegCids")) {
        const p = __xar_m.conn;
        const cids = __xar_m.cids;
        return acr_quic__epLoop((
          acr_quic__qepLive(ep).has(p)
            ? acr_quic__qepWithConns(ep, mapPutVal(acr_quic__qepConns(ep), cids, p))
            : ep
        ), rd);
      }
      if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
        const p = head(tail(__xar_m));
        return acr_quic__epLoop(acr_quic__epDown(ep, p), rd);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QInfo")) {
        const reply = __xar_m.reply;
        const tag = __xar_m.tag;
        send(reply, AcrQuic__QRInt(tag, al_len(acr_quic__qepLive(ep))));
        return acr_quic__epLoop(ep, rd);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QAccept")) {
        const reply = __xar_m.reply;
        const tag = __xar_m.tag;
        const tmo = __xar_m.tmo;
        return acr_quic__epLoop(acr_quic__epService(ep, acr_quic__park(acr_quic__qepWaiters(ep), reply, tag, -1n, tmo, null), null, sysTimeNs()), rd);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QStop")) {
        const reply = __xar_m.reply;
        const tag = __xar_m.tag;
        if ((!(acr_quic__qepStopping(ep) === null))) {
          send(reply, AcrQuic__QRBool(tag, null));
          return acr_quic__epLoop(ep, rd);
        } else {
          qtx.closeAllGeneric(
            mapKeys(acr_quic__qepLive(ep)),
            null,
            AcrQuic__QClose(self(), 0n, 0n, "listener closed")
          );
          return acr_quic__epLoop(acr_quic__qepWithStopping(
            ep,
            acr_quic__makeQpend(reply, tag, -1n, deadlineAfter(sysTimeNs(), 3000n), null)
          ), rd);
        }
      }
      return acr_quic__epLoop(ep, rd);
    }
  }
}

/** Endpoint actor entry: spawn the socket reader, then serve. */
// local
/** @param {bigint} fd @param {bigint} port @param {AcrQuic__QuicConfig} cfg @param {bigint} cipherPref @param {boolean} noMig @caps (!io !actors !fs-ro) @returns {string} */
function acr_quic__epStart(fd, port, cfg, cipherPref, noMig) {
  const me = self();
  const rd = spawn(
    (() => {
      return acr_quic__readerStart(fd, me);
    }),
    null
  );
  monitor(rd);
  return acr_quic__epLoop(acr_quic__makeQep(fd, port, cfg, new Map(), new Map(), null, null, null, 0n, cipherPref, noMig), rd);
}

/** Bind a UDP socket on host:port and start a QUIC listener with optional cipher preference and disable_active_migration. */
// local
/** @param {string} host @param {bigint} port @param {AcrQuic__QuicConfig} cfg @param {bigint} cipherPref @param {boolean} noMig @caps (!io !actors !fs-ro) @returns {(AcrQuic__QuicListener | null)} */
function acr_quic__listenOpts(host, port, cfg, cipherPref, noMig) {
  const b = acr_net.acrUdpBindOpt(host, port);
  if ((b === null)) {
    return null;
  } else {
    const fd = head(b);
    const p = tail(b);
    const pid = spawn(
      (() => {
        return acr_quic__epStart(fd, p, cfg, cipherPref, noMig);
      }),
      null
    );
    return acr_quic__makeQuiclistener(pid, p, fd);
  }
}

/** Bind a UDP socket on host:port and start a QUIC listener with an optional cipher preference OR qc/kex-* bits. */
/** @param {string} host @param {bigint} port @param {AcrQuic__QuicConfig} cfg @param {bigint} cipherPref @caps (!io !actors !fs-ro) @returns {(AcrQuic__QuicListener | null)} */
function acr_quic__quicListenCipher(host, port, cfg, cipherPref) {
  return acr_quic__listenOpts(host, port, cfg, cipherPref, null);
}

/** Bind a UDP socket on host:port and start a QUIC listener advertising disable_active_migration (0x0c). */
/** @param {string} host @param {bigint} port @param {AcrQuic__QuicConfig} cfg @caps (!io !actors !fs-ro) @returns {(AcrQuic__QuicListener | null)} */
function acr_quic__quicListenNoMig(host, port, cfg) {
  return acr_quic__listenOpts(host, port, cfg, 0n, true);
}

/** Bind a UDP socket on host:port (port 0 picks an ephemeral port) and start a QUIC listener. */
/** @param {string} host @param {bigint} port @param {AcrQuic__QuicConfig} cfg @caps (!io !actors !fs-ro) @returns {(AcrQuic__QuicListener | null)} */
function acr_quic__quicListen(host, port, cfg) {
  return acr_quic__quicListenCipher(host, port, cfg, 0n);
}

/** Bound UDP port of a listener. */
/** @param {AcrQuic__QuicListener} l @returns {bigint} */
function acr_quic__quicListenerPort(l) {
  return acr_quic__quiclistenerPort(l);
}

/** Ask the listener for the next established connection; the reply is (QRConn tag conn-or-nil). */
/** @param {AcrQuic__QuicListener} l @param {bigint} tag @param {bigint} tmo @caps !actors @returns {boolean} */
function acr_quic__quicAcceptAsync(l, tag, tmo) {
  return send(acr_quic__quiclistenerPid(l), AcrQuic__QAccept(self(), tag, tmo));
}

/** Await any QReply matching tag from peer up to rem ms, fast-failing if peer exits (zero leaked monitors). */
// local
/** @param {Pid<AcrQuic__QMsg>} peer @param {bigint} tag @param {bigint} slice @param {bigint} rem @caps !actors @returns {(AcrQuic__QReply | null)} */
function acr_quic__awaitQreply(peer, tag, slice, rem) {
  const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
  const got = (() => {
    const __xar_msg = recvTimeout(w); // recv-match
    if (__xar_msg === null) {
      return null;
    } else {
      const __xar_m = __xar_msg[1];
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QRBool")) {
        const tg = __xar_m.tag;
        const v = __xar_m.ok;
        if ((tg === tag)) {
          return AcrQuic__QRBool(tg, v);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QRInt")) {
        const tg = __xar_m.tag;
        const v = __xar_m.v;
        if ((tg === tag)) {
          return AcrQuic__QRInt(tg, v);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QRData")) {
        const tg = __xar_m.tag;
        const d = __xar_m.data;
        const f = __xar_m.fin;
        const ok = __xar_m.ok;
        if ((tg === tag)) {
          return AcrQuic__QRData(tg, d, f, ok);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QRConn")) {
        const tg = __xar_m.tag;
        const p = __xar_m.conn;
        if ((tg === tag)) {
          return AcrQuic__QRConn(tg, p);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QRInfo")) {
        const tg = __xar_m.tag;
        const info = __xar_m.info;
        if ((tg === tag)) {
          return AcrQuic__QRInfo(tg, info);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QRPair")) {
        const tg = __xar_m.tag;
        const a = __xar_m.a;
        const b = __xar_m.b;
        if ((tg === tag)) {
          return AcrQuic__QRPair(tg, a, b);
        }
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrQuic__QRRpc")) {
        const tg = __xar_m.tag;
        const s = __xar_m.sid;
        const d = __xar_m.data;
        const f = __xar_m.fin;
        const ok = __xar_m.ok;
        if ((tg === tag)) {
          return AcrQuic__QRRpc(tg, s, d, f, ok);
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
    return acr_quic__awaitQreply(peer, tag, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)));
  } else {
    return acr_quic__awaitQreply(peer, tag, 0n, 0n);
  }
}

/** Wait for a reply whose first field matches tag from peer, fast-failing if peer exits. */
// macro
function acr_quic__quicAwait(peer, tag, wait, reply, result, timedOut) {
  return [sym("match"), [sym("await-qreply"), peer, tag, 25n, wait], [reply, result], [sym("_"), timedOut]];
}

/** Wait up to tmo ms for the next established server connection. */
/** @param {AcrQuic__QuicListener} l @param {bigint} tmo @caps (!io !actors) @returns {(AcrQuic__QuicConn | null)} */
function acr_quic__quicAccept(l, tmo) {
  const p = acr_quic__quiclistenerPid(l);
  if ((!al_truthy(qtx.pidAliveP(p)))) {
    return null;
  } else {
    const tag = callTag();
    acr_quic__quicAcceptAsync(l, tag, tmo);
    return acr_quic__quicAwait(p, tag, fxSatAdd(imax(0n, tmo), 5000n), AcrQuic__QRConn(tg, c), (al_truthy(pidp(c)) ? acr_quic__makeQuicconn(c, null) : null), null);
  }
}

/**
 * Number of live server connection actors of a listener (handshaking, established or lingering),
 * or -1 when the listener does not answer.
 */
/** @param {AcrQuic__QuicListener} l @caps (!io !actors) @returns {bigint} */
function acr_quic__quicListenerConns(l) {
  const p = acr_quic__quiclistenerPid(l);
  if ((!al_truthy(qtx.pidAliveP(p)))) {
    return -1n;
  } else {
    const tag = callTag();
    send(p, AcrQuic__QInfo(self(), tag));
    return acr_quic__quicAwait(p, tag, 5000n, AcrQuic__QRInt(tg, v), v, -1n);
  }
}

/**
 * Close every connection of the listener, stop it and release its socket; true only when every
 * connection actor and the reader confirmed their exit before the socket was closed.
 */
/** @param {AcrQuic__QuicListener} l @caps (!io !actors) @returns {boolean} */
function acr_quic__quicListenerClose(l) {
  const p = acr_quic__quiclistenerPid(l);
  if ((!al_truthy(qtx.pidAliveP(p)))) {
    return null;
  } else {
    const tag = callTag();
    send(p, AcrQuic__QStop(self(), tag));
    return acr_quic__quicAwait(p, tag, 60000n, AcrQuic__QRBool(tg, ok), ok, null);
  }
}

/** Connect to host:port with an optional TLS 1.3 cipher preference (0, 0x1301, 0x1302 or 0x1303) OR qc/kex-* bits. */
/** @param {string} host @param {bigint} port @param {AcrQuic__QuicConfig} cfg @param {bigint} tmo @param {bigint} cipherPref @caps (!io !actors !fs-ro) @returns {(AcrQuic__QuicConn | null)} */
function acr_quic__quicConnectCipher(host, port, cfg, tmo, cipherPref) {
  const ip = (al_equal(host, "localhost") ? "127.0.0.1" : host);
  const b = qtx.bindAnyUdp(ip);
  if ((b === null)) {
    return null;
  } else {
    const fd = head(b);
    const seed = randomSeed();
    const pid = spawn(
      (() => {
        return acr_quic__clientActor(fd, ip, port, cfg, seed, cipherPref);
      }),
      null
    );
    const tag = callTag();
    send(pid, AcrQuic__QWaitReady(self(), tag, tmo));
    const ok = acr_quic__quicAwait(pid, tag, fxSatAdd(imax(0n, tmo), 5000n), AcrQuic__QRBool(tg, ok), ok, null);
    if (al_truthy(ok)) {
      return acr_quic__makeQuicconn(pid, true);
    } else {
      const ctag = callTag();
      acr_quic__callBool(acr_quic__makeQuicconn(pid, true), AcrQuic__QClose(self(), ctag, 0n, "connect failed"), ctag, 3000n);
      return null;
    }
  }
}

/** Connect to host:port (IP literal or "localhost") and complete the authenticated handshake. */
/** @param {string} host @param {bigint} port @param {AcrQuic__QuicConfig} cfg @param {bigint} tmo @caps (!io !actors !fs-ro) @returns {(AcrQuic__QuicConn | null)} */
function acr_quic__quicConnect(host, port, cfg, tmo) {
  return acr_quic__quicConnectCipher(host, port, cfg, tmo, 0n);
}

/** Trigger RFC 9000 Section 9 active connection migration on a client connection (rebind UDP socket + PATH_CHALLENGE). */
/** @param {AcrQuic__QuicConn} c @caps (!io !actors) @returns {boolean} */
function acr_quic__quicMigrate(c) {
  const tag = callTag();
  return acr_quic__callBool(c, AcrQuic__QMigrate(self(), tag), tag, 10000n);
}

/** Send a request and wait for its QRInt reply, fast-failing if the connection actor is gone. */
// local
/** @param {AcrQuic__QuicConn} c @param {AcrQuic__QMsg} msg @param {bigint} tag @param {bigint} wait @caps (!io !actors) @returns {bigint} */
function acr_quic__callInt(c, msg, tag, wait) {
  const p = acr_quic__quicconnPid(c);
  if ((!al_truthy(qtx.pidAliveP(p)))) {
    return -1n;
  } else {
    send(p, msg);
    return acr_quic__quicAwait(p, tag, wait, AcrQuic__QRInt(tg, v), v, -1n);
  }
}

/** Send a request and wait for its QRBool reply, fast-failing if the connection actor is gone. */
// local
/** @param {AcrQuic__QuicConn} c @param {AcrQuic__QMsg} msg @param {bigint} tag @param {bigint} wait @caps (!io !actors) @returns {boolean} */
function acr_quic__callBool(c, msg, tag, wait) {
  const p = acr_quic__quicconnPid(c);
  if ((!al_truthy(qtx.pidAliveP(p)))) {
    return null;
  } else {
    send(p, msg);
    return acr_quic__quicAwait(p, tag, wait, AcrQuic__QRBool(tg, v), v, null);
  }
}

/** Open a bidirectional (bidi t) or unidirectional stream; returns its id or -1. */
/** @param {AcrQuic__QuicConn} c @param {boolean} bidi @caps (!io !actors) @returns {bigint} */
function acr_quic__quicOpenStream(c, bidi) {
  const tag = callTag();
  return acr_quic__callInt(c, AcrQuic__QOpen(self(), tag, bidi), tag, 10000n);
}

/** Queue data (and optionally FIN) on a stream; returns nil if the stream cannot send. */
/** @param {AcrQuic__QuicConn} c @param {bigint} sid @param {string} data @param {boolean} fin @caps (!io !actors) @returns {boolean} */
function acr_quic__quicStreamSend(c, sid, data, fin) {
  const tag = callTag();
  return acr_quic__callBool(c, AcrQuic__QSend(self(), tag, sid, data, fin), tag, 10000n);
}

/** Send every chunk of a non-empty list but the last as QSendPart and return the last one. */
// local
/** @param {Pid<AcrQuic__QMsg>} p @param {bigint} sid @param {readonly string[]} cs @caps !actors @returns {string} */
function acr_quic__sendParts(p, sid, cs) {
  if ((tail(cs) === null)) {
    return head(cs);
  } else {
    send(p, AcrQuic__QSendPart(sid, head(cs)));
    return acr_quic__sendParts(p, sid, tail(cs));
  }
}

/** Queue data (and optionally FIN) on a stream asynchronously in <= 3600 B slab-friendly chunks. */
/** @param {AcrQuic__QuicConn} c @param {bigint} sid @param {string} data @param {boolean} fin @caps !actors @returns {boolean} */
function acr_quic__quicStreamSendAsync(c, sid, data, fin) {
  const p = acr_quic__quicconnPid(c);
  return send(
    p,
    AcrQuic__QSendAsync(sid, acr_quic__sendParts(p, sid, qtx.splitSendChunks(data, 3600n)), fin)
  );
}

/** Open a stream and queue data (and optionally FIN) in one actor message; returns stream id or -1. */
/** @param {AcrQuic__QuicConn} c @param {boolean} bidi @param {string} data @param {boolean} fin @caps (!io !actors) @returns {bigint} */
function acr_quic__quicOpenSend(c, bidi, data, fin) {
  const tag = callTag();
  return acr_quic__callInt(c, AcrQuic__QOpenSend(self(), tag, bidi, data, fin), tag, 10000n);
}

/**
 * Open a bidi stream, send data+FIN in <= 3600 B slab-friendly chunks, and wait up to tmo ms for the
 * first response chunk as (sid . (data . fin)), or nil (also nil once quic-set-goaway was set).
 */
/** @param {AcrQuic__QuicConn} c @param {string} data @param {bigint} tmo @caps (!io !actors) @returns {([bigint, [string, boolean]] | null)} */
function acr_quic__quicStreamRpc(c, data, tmo) {
  const p = acr_quic__quicconnPid(c);
  if ((!al_truthy(qtx.pidAliveP(p)))) {
    return null;
  } else {
    const tag = callTag();
    const big = al_bool((al_len(data) > 3600n));
    const cs = (al_truthy(big) ? qtx.splitSendChunks(data, 3600n) : null);
    const sid = (
      al_truthy(big)
        ? acr_quic__callInt(c, AcrQuic__QOpenBuf(self(), tag, head(cs)), tag, 10000n)
        : 0n
    );
    const rtag = (al_truthy(big) ? callTag() : tag);
    if ((sid < 0n)) {
      return null;
    } else {
      send(
        p,
        (
          al_truthy(big)
            ? AcrQuic__QSendRecv(self(), rtag, sid, acr_quic__sendParts(p, sid, tail(cs)), tmo)
            : AcrQuic__QOpenSendRecv(self(), tag, data, tmo)
        )
      );
      return acr_quic__quicAwait(p, rtag, fxSatAdd(imax(0n, tmo), 5000n), AcrQuic__QRRpc(tg, s2, d, fin, ok), (al_truthy(ok) ? cons(s2, cons(d, fin)) : null), null);
    }
  }
}

/** Record an application-level GOAWAY id on the QUIC connection so quic-stream-rpc fails fast without an extra RPC. */
/** @param {AcrQuic__QuicConn} c @param {bigint} id @caps (!io !actors) @returns {boolean} */
function acr_quic__quicSetGoaway(c, id) {
  const tag = callTag();
  return acr_quic__callBool(c, AcrQuic__QSetGoaway(self(), tag, id), tag, 5000n);
}

/** Initiate an RFC 9001 Section 6.2 self-initiated 1-RTT Key Update; returns nil if not yet permitted. */
/** @param {AcrQuic__QuicConn} c @caps (!io !actors) @returns {boolean} */
function acr_quic__quicKeyUpdate(c) {
  const tag = callTag();
  return acr_quic__callBool(c, AcrQuic__QKeyUpdate(self(), tag), tag, 10000n);
}

/** Send a request and wait for its QRPair reply, returning defval on timeout or dead connection. */
// local
/** @param {AcrQuic__QuicConn} c @param {AcrQuic__QMsg} msg @param {bigint} tag @param {[bigint, bigint]} defval @caps (!io !actors) @returns {[bigint, bigint]} */
function acr_quic__callPair(c, msg, tag, defval) {
  const p = acr_quic__quicconnPid(c);
  if ((!al_truthy(qtx.pidAliveP(p)))) {
    return defval;
  } else {
    send(p, msg);
    return acr_quic__quicAwait(p, tag, 5000n, AcrQuic__QRPair(tg, a, b), cons(a, b), defval);
  }
}

/** Return (tx-key-phase . completed-key-updates) for a connection, or (-1 . -1) if closed. */
/** @param {AcrQuic__QuicConn} c @caps (!io !actors) @returns {[bigint, bigint]} */
function acr_quic__quicKeyPhase(c) {
  const tag = callTag();
  return acr_quic__callPair(c, AcrQuic__QKuInfo(self(), tag), tag, cons(-1n, -1n));
}

/** Return (gso-bursts . gso-packets) transmitted on this connection, or (0 . 0) if closed. */
/** @param {AcrQuic__QuicConn} c @caps (!io !actors) @returns {[bigint, bigint]} */
function acr_quic__quicGsoStats(c) {
  const tag = callTag();
  return acr_quic__callPair(c, AcrQuic__QGsoInfo(self(), tag), tag, cons(0n, 0n));
}

/** Receive available stream data: (data . fin), ("" . nil) on timeout, nil on reset/close/error. */
/** @param {AcrQuic__QuicConn} c @param {bigint} sid @param {bigint} tmo @caps (!io !actors) @returns {([string, boolean] | null)} */
function acr_quic__quicStreamRecv(c, sid, tmo) {
  const p = acr_quic__quicconnPid(c);
  if ((!al_truthy(qtx.pidAliveP(p)))) {
    return null;
  } else {
    const tag = callTag();
    send(p, AcrQuic__QRecv(self(), tag, sid, tmo));
    return acr_quic__quicAwait(p, tag, fxSatAdd(imax(0n, tmo), 5000n), AcrQuic__QRData(tg, d, fin, ok), (al_truthy(ok) ? cons(d, fin) : null), null);
  }
}

/** Abort sending on a stream with RESET_STREAM and an application error code. */
/** @param {AcrQuic__QuicConn} c @param {bigint} sid @param {bigint} code @caps (!io !actors) @returns {boolean} */
function acr_quic__quicStreamReset(c, sid, code) {
  const tag = callTag();
  return acr_quic__callBool(c, AcrQuic__QReset(self(), tag, sid, code), tag, 10000n);
}

/**
 * Fire-and-forget cancel of both directions of a stream with one application error code: STOP_SENDING unless
 * the peer finished or the stream is our unidirectional one, RESET_STREAM unless it is the peer's; other streams go on.
 */
/** @param {AcrQuic__QuicConn} c @param {bigint} sid @param {bigint} code @caps !actors @returns {boolean} */
function acr_quic__quicStreamAbort(c, sid, code) {
  return send(acr_quic__quicconnPid(c), AcrQuic__QAbort(sid, code));
}

/** Ask for the next peer-initiated stream; the reply is (QRInt tag sid-or--1). */
/** @param {AcrQuic__QuicConn} c @param {bigint} tag @param {bigint} tmo @caps !actors @returns {boolean} */
function acr_quic__quicAcceptStreamAsync(c, tag, tmo) {
  return send(acr_quic__quicconnPid(c), AcrQuic__QAcceptStream(self(), tag, tmo));
}

/** Ask for the next peer-initiated stream plus any already-buffered bidi data; reply is (QRRpc tag sid data fin ok). */
/** @param {AcrQuic__QuicConn} c @param {bigint} tag @param {bigint} tmo @caps !actors @returns {boolean} */
function acr_quic__quicAcceptStreamDataAsync(c, tag, tmo) {
  return send(acr_quic__quicconnPid(c), AcrQuic__QAcceptStreamData(self(), tag, tmo));
}

/** Wait up to tmo ms for the next peer-initiated stream id, or -1. */
/** @param {AcrQuic__QuicConn} c @param {bigint} tmo @caps (!io !actors) @returns {bigint} */
function acr_quic__quicAcceptStream(c, tmo) {
  const tag = callTag();
  return acr_quic__callInt(c, AcrQuic__QAcceptStream(self(), tag, tmo), tag, fxSatAdd(imax(0n, tmo), 5000n));
}

/**
 * Gracefully close: wait (up to 2 s) for queued stream data to be acknowledged, then send an
 * application CONNECTION_CLOSE with code and reason.
 */
/** @param {AcrQuic__QuicConn} c @param {bigint} code @param {string} reason @caps (!io !actors) @returns {boolean} */
function acr_quic__quicClose(c, code, reason) {
  const tag = callTag();
  return acr_quic__callBool(c, AcrQuic__QClose(self(), tag, code, reason), tag, 10000n);
}

/** Snapshot of congestion, loss and close statistics, or nil if the connection actor is gone. */
/** @param {AcrQuic__QuicConn} c @caps (!io !actors) @returns {(AcrQuic__QuicStats | null)} */
function acr_quic__quicStats(c) {
  const p = acr_quic__quicconnPid(c);
  if ((!al_truthy(qtx.pidAliveP(p)))) {
    return null;
  } else {
    const tag = callTag();
    send(p, AcrQuic__QInfo(self(), tag));
    return acr_quic__quicAwait(p, tag, 5000n, AcrQuic__QRInfo(tg, info), info, null);
  }
}

