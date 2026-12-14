// [Alien pure view (js) | 75 fns, 8 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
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
function al_vec_ref(v, i) { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

// module acr_h2_hpack

// export: h2frame, make-h2frame, h2frame-ftype, h2frame-flags, h2frame-stream-id, h2frame-payload, hpintok, hpinterr, hpackctx, hpdecok, hpdecerr, h2settingsvals, make-h2settingsvals, h2settingsvals-ok, h2settingsvals-err-code, h2settingsvals-hdr-tbl, h2settingsvals-init-win, h2settingsvals-max-frame, h2settingsvals-max-streams, h2settingsvals-min-hdr-tbl, h2settingsvals-peak-init-win, acr-h2-preface, read-u24-be, read-u32-be, read-u31-be, parse-dec, fx-min, fx-max, acr-h2-encode-frame, validate-h2-frame, acr-h2-frame-settings, acr-h2-frame-settings-ack, acr-h2-frame-ping, acr-h2-frame-goaway, acr-h2-frame-rst-stream, acr-h2-frame-window-update, strip-data-padding, strip-headers-envelope, parse-settings-loop, parse-settings-for-role, acr-h2-hpack-int-encode, hpack-int-decode, acr-h2-huffman-encode, acr-h2-huffman-decode, acr-h2-hpack-new, acr-h2-hpack-set-max-size, acr-h2-hpack-set-proto-max, acr-h2-hpack-encode, acr-h2-max-header-list, hpack-decode-block, acr-h2-default-max-body, acr-h2-max-conn-buffer, acr-h2-max-pending-ctl, acr-h2-max-ctl-frames, acr-h2-reader-window, hpackctx-entries, hpackctx-size, hpackctx-max-size, hpintres, hpackstrres, hpdecres, h2hufftable, hufftrieacc

/** Decoded RFC 9113 HTTP/2 frame header and payload bytes. */
class AcrH2Hpack__H2Frame {
  constructor(ftype, flags, streamId, payload) {
    this.ftype = ftype;
    this.flags = flags;
    this.streamId = streamId;
    this.payload = payload;
    Object.freeze(this);
  }
}

/** Internal result of decoding an HPACK prefix-coded integer (mirrors HpackIntRes). */
/** @typedef {{ tag: "AcrH2Hpack__HpIntOk", val: bigint, nextPos: bigint } | { tag: "AcrH2Hpack__HpIntErr", detail: string }} AcrH2Hpack__HpIntRes */
/** @param {bigint} val @param {bigint} nextPos @returns {AcrH2Hpack__HpIntRes} */
function AcrH2Hpack__HpIntOk(val, nextPos) { return { tag: "AcrH2Hpack__HpIntOk", val, nextPos }; }
/** @param {string} detail @returns {AcrH2Hpack__HpIntRes} */
function AcrH2Hpack__HpIntErr(detail) { return { tag: "AcrH2Hpack__HpIntErr", detail }; }

/** Result of decoding an HPACK string literal (value and next byte offset). */
/** @typedef {{ tag: "AcrH2Hpack__HpackStrOk", val: string, nextPos: bigint } | { tag: "AcrH2Hpack__HpackStrErr", detail: string }} AcrH2Hpack__HpackStrRes */
/** @param {string} val @param {bigint} nextPos @returns {AcrH2Hpack__HpackStrRes} */
function AcrH2Hpack__HpackStrOk(val, nextPos) { return { tag: "AcrH2Hpack__HpackStrOk", val, nextPos }; }
/** @param {string} detail @returns {AcrH2Hpack__HpackStrRes} */
function AcrH2Hpack__HpackStrErr(detail) { return { tag: "AcrH2Hpack__HpackStrErr", detail }; }

/** RFC 7541 HPACK dynamic table state stored as an O(1)-indexed sequence map [tail..head) (head - 1 is newest). */
class AcrH2Hpack__HpackCtx {
  constructor(table, tail, head, size, maxSize, protoMaxSize, huff, pendingUpd, staticNames) {
    this.table = table;
    this.tail = tail;
    this.head = head;
    this.size = size;
    this.maxSize = maxSize;
    this.protoMaxSize = protoMaxSize;
    this.huff = huff;
    this.pendingUpd = pendingUpd;
    this.staticNames = staticNames;
    Object.freeze(this);
  }
}

/** Internal result of decoding an HPACK header block (mirrors HpackDecodeRes). */
/** @typedef {{ tag: "AcrH2Hpack__HpDecOk", headers: readonly [string, string][], ctx: AcrH2Hpack__HpackCtx } | { tag: "AcrH2Hpack__HpDecErr", detail: string }} AcrH2Hpack__HpDecRes */
/** @param {readonly [string, string][]} headers @param {AcrH2Hpack__HpackCtx} ctx @returns {AcrH2Hpack__HpDecRes} */
function AcrH2Hpack__HpDecOk(headers, ctx) { return { tag: "AcrH2Hpack__HpDecOk", headers, ctx }; }
/** @param {string} detail @returns {AcrH2Hpack__HpDecRes} */
function AcrH2Hpack__HpDecErr(detail) { return { tag: "AcrH2Hpack__HpDecErr", detail }; }

/**
 * Parsed SETTINGS frame values threaded across updates, tracking minimum HEADER_TABLE_SIZE and
 * peak INITIAL_WINDOW_SIZE across duplicate entries in one frame (RFC 9113 Section 6.5.3).
 */
class AcrH2Hpack__H2SettingsVals {
  constructor(ok, errCode, hdrTbl, initWin, maxFrame, maxStreams, minHdrTbl, peakInitWin) {
    this.ok = ok;
    this.errCode = errCode;
    this.hdrTbl = hdrTbl;
    this.initWin = initWin;
    this.maxFrame = maxFrame;
    this.maxStreams = maxStreams;
    this.minHdrTbl = minHdrTbl;
    this.peakInitWin = peakInitWin;
    Object.freeze(this);
  }
}

/** Precomputed RFC 7541 Appendix B Huffman encode/decode tables. */
class AcrH2Hpack__H2HuffTable {
  constructor(codes, lens, trieLeft, trieRight, trieSym) {
    this.codes = codes;
    this.lens = lens;
    this.trieLeft = trieLeft;
    this.trieRight = trieRight;
    this.trieSym = trieSym;
    Object.freeze(this);
  }
}

/** State threaded while inserting symbols into the Huffman binary decode trie. */
class AcrH2Hpack__HuffTrieAcc {
  constructor(left, right, syms, alloc) {
    this.left = left;
    this.right = right;
    this.syms = syms;
    this.alloc = alloc;
    Object.freeze(this);
  }
}

/** Return the 24-byte RFC 9113 client connection preface. */
/** @returns {string} */
function acr_h2_hpack__acrH2Preface() {
  return "PRI * HTTP/2.0\r\n\r\nSM\r\n\r\n";
}

/** Encode an unsigned 16-bit integer as 2 big-endian bytes. */
// local
/** @param {bigint} v @returns {string} */
function acr_h2_hpack__u16Be(v) {
  return bytesConcat([bytesByte(((v >> 8n) & 255n)), bytesByte((v & 255n))]);
}

/** Reverse an unsigned 32-bit word for network-order reads and writes. */
// local
/** @param {bigint} v @returns {bigint} */
function acr_h2_hpack__swapU32(v) {
  return (al_wrap(((v & 255n) << 24n)) | (al_wrap(((v & 65280n) << 8n)) | (((v >> 8n) & 65280n) | ((v >> 24n) & 255n))));
}

/** Encode an unsigned 32-bit integer as 4 big-endian bytes. */
// local
/** @param {bigint} v @returns {string} */
function acr_h2_hpack__u32Be(v) {
  return bytesU32(acr_h2_hpack__swapU32(v));
}

/** Read an unsigned 16-bit big-endian integer from s at offset off. */
// local
/** @param {string} s @param {bigint} off @returns {bigint} */
function acr_h2_hpack__readU16Be(s, off) {
  return (al_wrap((al_at(s, off) << 8n)) | al_at(s, al_wrap((off + 1n))));
}

/** Read an unsigned 24-bit big-endian integer from s at offset off. */
/** @param {string} s @param {bigint} off @returns {bigint} */
function acr_h2_hpack__readU24Be(s, off) {
  return (al_wrap((al_at(s, off) << 16n)) | (al_wrap((al_at(s, al_wrap((off + 1n))) << 8n)) | al_at(s, al_wrap((off + 2n)))));
}

/** Read an unsigned 32-bit big-endian integer from s at offset off. */
/** @param {string} s @param {bigint} off @returns {bigint} */
function acr_h2_hpack__readU32Be(s, off) {
  return acr_h2_hpack__swapU32(bytesU32At(s, off));
}

/** Read a 31-bit big-endian integer (masking the reserved MSB) from s at offset off. */
/** @param {string} s @param {bigint} off @returns {bigint} */
function acr_h2_hpack__readU31Be(s, off) {
  return (acr_h2_hpack__readU32Be(s, off) & 2147483647n);
}

/** Parse a non-negative ASCII decimal integer string, returning -1 on invalid input. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} acc @returns {bigint} */
function acr_h2_hpack__parseDecLoop(s, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    if (((c < 48n) || (c > 57n))) {
      return -1n;
    } else {
      return acr_h2_hpack__parseDecLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + al_wrap((c - 48n)))));
    }
  }
}

/** Parse a non-empty ASCII decimal string into an integer, or -1 if malformed. */
/** @param {string} s @returns {bigint} */
function acr_h2_hpack__parseDec(s) {
  const n = al_len(s);
  if (((n <= 0n) || (n > 12n))) {
    return -1n;
  } else {
    return acr_h2_hpack__parseDecLoop(s, 0n, n, 0n);
  }
}

/** Return the smaller of two fixnums. */
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function acr_h2_hpack__fxMin(a, b) {
  if ((a < b)) {
    return a;
  } else {
    return b;
  }
}

/** Return the larger of two fixnums. */
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function acr_h2_hpack__fxMax(a, b) {
  if ((a > b)) {
    return a;
  } else {
    return b;
  }
}

/** Encode one RFC 9113 frame with 9-byte header (24-bit len, 8-bit type, 8-bit flags, 31-bit stream ID). */
/** @param {bigint} ftype @param {bigint} flags @param {bigint} streamId @param {string} payload @returns {string} */
function acr_h2_hpack__acrH2EncodeFrame(ftype, flags, streamId, payload) {
  const plen = al_len(payload);
  const sid = (streamId & 2147483647n);
  return (acr_h2_hpack__u32Be((al_wrap(((plen & 16777215n) << 8n)) | (ftype & 255n))) + bytesByte((flags & 255n)) + acr_h2_hpack__u32Be(sid) + payload);
}

/** Validate padding length inside a PADDED DATA or HEADERS payload, returning t if valid. */
// local
/** @param {bigint} ftype @param {bigint} flags @param {string} payload @returns {boolean} */
function acr_h2_hpack__validatePaddedPayload(ftype, flags, payload) {
  const plen = al_len(payload);
  const isPadded = al_bool((!((flags & 8n) === 0n)));
  const isPrio = (al_bool((ftype === 1n)) && al_bool((!((flags & 32n) === 0n))));
  const prioBytes = (al_truthy(isPrio) ? 5n : 0n);
  if ((!al_truthy(isPadded))) {
    return al_bool((plen >= prioBytes));
  } else if ((plen < al_wrap((1n + prioBytes)))) {
    return null;
  } else {
    const padLen = al_at(payload, 0n);
    return al_bool((al_wrap((1n + al_wrap((prioBytes + padLen)))) <= plen));
  }
}

/** Validate RFC 9113 stream ID, length, and flag constraints for one decoded frame. */
/** @param {AcrH2Hpack__H2Frame} frame @returns {([bigint, string] | null)} */
function acr_h2_hpack__validateH2Frame(frame) {
  const ftype = acr_h2_hpack__h2frameFtype(frame);
  const flags = acr_h2_hpack__h2frameFlags(frame);
  const sid = acr_h2_hpack__h2frameStreamId(frame);
  const payload = acr_h2_hpack__h2framePayload(frame);
  const plen = al_len(acr_h2_hpack__h2framePayload(frame));
  if ((ftype === 0n)) {
    if ((sid === 0n)) {
      return cons(1n, "DATA frame on stream 0");
    } else if ((!(al_truthy(acr_h2_hpack__validatePaddedPayload(0n, flags, payload))))) {
      return cons(1n, "DATA pad length exceeds payload");
    } else {
      return null;
    }
  } else if ((ftype === 1n)) {
    if ((sid === 0n)) {
      return cons(1n, "HEADERS frame on stream 0");
    } else if ((!(al_truthy(acr_h2_hpack__validatePaddedPayload(1n, flags, payload))))) {
      return cons(1n, "HEADERS pad/priority exceeds payload");
    } else if (((!((flags & 32n) === 0n)) &&
      (acr_h2_hpack__readU31Be(payload, ((!((flags & 8n) === 0n)) ? 1n : 0n)) === sid))) {
      return cons(1n, "HEADERS stream cannot depend on itself");
    } else {
      return null;
    }
  } else if ((ftype === 2n)) {
    if ((sid === 0n)) {
      return cons(1n, "PRIORITY frame on stream 0");
    } else if ((!(plen === 5n))) {
      return cons(6n, "PRIORITY frame length must be 5");
    } else if ((acr_h2_hpack__readU31Be(payload, 0n) === sid)) {
      return cons(1n, "PRIORITY stream cannot depend on itself");
    } else {
      return null;
    }
  } else if ((ftype === 3n)) {
    if ((sid === 0n)) {
      return cons(1n, "RST_STREAM frame on stream 0");
    } else if ((!(plen === 4n))) {
      return cons(6n, "RST_STREAM frame length must be 4");
    } else {
      return null;
    }
  } else if ((ftype === 4n)) {
    const ack = al_bool((!((flags & 1n) === 0n)));
    if ((!(sid === 0n))) {
      return cons(1n, "SETTINGS frame on non-zero stream");
    } else if ((al_truthy(ack) && (!(plen === 0n)))) {
      return cons(6n, "SETTINGS ACK must have zero length");
    } else if ((!(al_mod(plen, 6n) === 0n))) {
      return cons(6n, "SETTINGS length must be a multiple of 6");
    } else {
      return null;
    }
  } else if ((ftype === 5n)) {
    const padded = al_bool((!((flags & 8n) === 0n)));
    const hdr = (al_truthy(padded) ? 5n : 4n);
    if ((sid === 0n)) {
      return cons(1n, "PUSH_PROMISE frame on stream 0");
    } else if ((plen < hdr)) {
      return cons(6n, "PUSH_PROMISE frame too short");
    } else if ((al_truthy(padded) && (al_wrap((hdr + al_at(payload, 0n))) > plen))) {
      return cons(1n, "PUSH_PROMISE padding exceeds payload");
    } else if ((acr_h2_hpack__readU31Be(payload, (al_truthy(padded) ? 1n : 0n)) === 0n)) {
      return cons(1n, "PUSH_PROMISE promised stream ID is 0");
    } else {
      return null;
    }
  } else if ((ftype === 6n)) {
    if ((!(sid === 0n))) {
      return cons(1n, "PING frame on non-zero stream");
    } else if ((!(plen === 8n))) {
      return cons(6n, "PING frame length must be 8");
    } else {
      return null;
    }
  } else if ((ftype === 7n)) {
    if ((!(sid === 0n))) {
      return cons(1n, "GOAWAY frame on non-zero stream");
    } else if ((plen < 8n)) {
      return cons(6n, "GOAWAY frame length must be >= 8");
    } else {
      return null;
    }
  } else if ((ftype === 8n)) {
    if ((!(plen === 4n))) {
      return cons(6n, "WINDOW_UPDATE frame length must be 4");
    } else if ((acr_h2_hpack__readU31Be(payload, 0n) === 0n)) {
      return cons(1n, "WINDOW_UPDATE increment must be > 0");
    } else {
      return null;
    }
  } else if ((ftype === 9n)) {
    if ((sid === 0n)) {
      return cons(1n, "CONTINUATION frame on stream 0");
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Encode a list of (id . value) settings pairs into a SETTINGS frame payload. */
// local
/** @param {readonly [bigint, bigint][]} pairs @param {readonly string[]} acc @returns {string} */
function acr_h2_hpack__encodeSettingsLoop(pairs, acc) {
  if ((pairs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const p = head(pairs);
    const chunk = (acr_h2_hpack__u16Be(head(p)) + acr_h2_hpack__u32Be(tail(p)));
    return acr_h2_hpack__encodeSettingsLoop(tail(pairs), cons(chunk, acc));
  }
}

/** Build a SETTINGS frame from a list of (setting-id . value) pairs. */
/** @param {readonly [bigint, bigint][]} pairs @returns {string} */
function acr_h2_hpack__acrH2FrameSettings(pairs) {
  return acr_h2_hpack__acrH2EncodeFrame(4n, 0n, 0n, acr_h2_hpack__encodeSettingsLoop(pairs, null));
}

/** Build an empty SETTINGS ACK frame. */
/** @returns {string} */
function acr_h2_hpack__acrH2FrameSettingsAck() {
  return acr_h2_hpack__acrH2EncodeFrame(4n, 1n, 0n, "");
}

/** Build a PING (ack=nil) or PING ACK (ack=t) frame with an 8-byte opaque payload. */
/** @param {string} opaque8 @param {boolean} ack @returns {string} */
function acr_h2_hpack__acrH2FramePing(opaque8, ack) {
  const n = al_len(opaque8);
  const p8 = ((n === 8n) ? opaque8 : ((n > 8n) ? al_sub(opaque8, 0n, 8n) : (opaque8 + al_sub((bytesU32(0n) + bytesU32(0n)), 0n, al_wrap((8n - n))))));
  return acr_h2_hpack__acrH2EncodeFrame(6n, (al_truthy(ack) ? 1n : 0n), 0n, p8);
}

/** Build a GOAWAY frame carrying last-stream-id, error-code, and optional debug bytes. */
/** @param {bigint} lastSid @param {bigint} errCode @param {string} debug @returns {string} */
function acr_h2_hpack__acrH2FrameGoaway(lastSid, errCode, debug) {
  const payload = (acr_h2_hpack__u32Be((lastSid & 2147483647n)) + acr_h2_hpack__u32Be(errCode) + debug);
  return acr_h2_hpack__acrH2EncodeFrame(7n, 0n, 0n, payload);
}

/** Build a RST_STREAM frame for stream-id with a 32-bit error code. */
/** @param {bigint} sid @param {bigint} errCode @returns {string} */
function acr_h2_hpack__acrH2FrameRstStream(sid, errCode) {
  return acr_h2_hpack__acrH2EncodeFrame(3n, 0n, sid, acr_h2_hpack__u32Be(errCode));
}

/** Build a WINDOW_UPDATE frame for stream-id (0 for connection) with a 31-bit increment. */
/** @param {bigint} sid @param {bigint} inc @returns {string} */
function acr_h2_hpack__acrH2FrameWindowUpdate(sid, inc) {
  return acr_h2_hpack__acrH2EncodeFrame(8n, 0n, sid, acr_h2_hpack__u32Be((inc & 2147483647n)));
}

/** Strip optional PADDED bytes from a DATA frame payload, failing closed to "" on malformed bounds. */
/** @param {bigint} flags @param {string} payload @returns {string} */
function acr_h2_hpack__stripDataPadding(flags, payload) {
  if (((flags & 8n) === 0n)) {
    return payload;
  } else {
    const plen = al_len(payload);
    if ((plen < 1n)) {
      return "";
    } else {
      const end = al_wrap((plen - al_at(payload, 0n)));
      if ((end <= 1n)) {
        return "";
      } else {
        return al_sub(payload, 1n, end);
      }
    }
  }
}

/** Strip optional PADDED and PRIORITY fields from a HEADERS frame payload, failing closed to "" on bad bounds. */
/** @param {bigint} flags @param {string} payload @returns {string} */
function acr_h2_hpack__stripHeadersEnvelope(flags, payload) {
  const plen = al_len(payload);
  const isPadded = al_bool((!((flags & 8n) === 0n)));
  const isPrio = al_bool((!((flags & 32n) === 0n)));
  const start = al_wrap(((al_truthy(isPadded) ? 1n : 0n) + (al_truthy(isPrio) ? 5n : 0n)));
  if ((plen < start)) {
    return "";
  } else {
    const end = al_wrap((plen - (al_truthy(isPadded) ? al_at(payload, 0n) : 0n)));
    if ((end <= start)) {
      return "";
    } else {
      return al_sub(payload, start, end);
    }
  }
}

/** Inner loop parsing validated 6-byte SETTINGS entries from payload[off..plen). */
// local
/** @param {string} payload @param {bigint} off @param {bigint} plen @param {AcrH2Hpack__H2SettingsVals} st @param {boolean} fromServer @returns {AcrH2Hpack__H2SettingsVals} */
function acr_h2_hpack__parseSettingsForRoleLoop(payload, off, plen, st, fromServer) {
  if ((off >= plen)) {
    return st;
  } else {
    const id = acr_h2_hpack__readU16Be(payload, off);
    const val = acr_h2_hpack__readU32Be(payload, al_wrap((off + 2n)));
    const next = al_wrap((off + 6n));
    if ((id === 1n)) {
      return acr_h2_hpack__parseSettingsForRoleLoop(payload, next, plen, acr_h2_hpack__h2settingsvalsWithMinHdrTbl(
        acr_h2_hpack__h2settingsvalsWithHdrTbl(st, val),
        acr_h2_hpack__fxMin(acr_h2_hpack__h2settingsvalsMinHdrTbl(st), val)
      ), fromServer);
    } else if ((id === 2n)) {
      if (((val === 0n) || ((!al_truthy(fromServer)) && (val === 1n)))) {
        return acr_h2_hpack__parseSettingsForRoleLoop(payload, next, plen, st, fromServer);
      } else {
        return acr_h2_hpack__makeH2settingsvals(null, 1n, 0n, 0n, 0n, 0n, 0n, 0n);
      }
    } else if ((id === 3n)) {
      return acr_h2_hpack__parseSettingsForRoleLoop(payload, next, plen, acr_h2_hpack__h2settingsvalsWithMaxStreams(st, val), fromServer);
    } else if ((id === 4n)) {
      if ((val > 2147483647n)) {
        return acr_h2_hpack__makeH2settingsvals(null, 3n, 0n, 0n, 0n, 0n, 0n, 0n);
      } else {
        return acr_h2_hpack__parseSettingsForRoleLoop(payload, next, plen, acr_h2_hpack__h2settingsvalsWithPeakInitWin(
          acr_h2_hpack__h2settingsvalsWithInitWin(st, val),
          acr_h2_hpack__fxMax(acr_h2_hpack__h2settingsvalsPeakInitWin(st), val)
        ), fromServer);
      }
    } else if ((id === 5n)) {
      if (((val < 16384n) || (val > 16777215n))) {
        return acr_h2_hpack__makeH2settingsvals(null, 1n, 0n, 0n, 0n, 0n, 0n, 0n);
      } else {
        return acr_h2_hpack__parseSettingsForRoleLoop(payload, next, plen, acr_h2_hpack__h2settingsvalsWithMaxFrame(st, val), fromServer);
      }
    } else {
      return acr_h2_hpack__parseSettingsForRoleLoop(payload, next, plen, st, fromServer);
    }
  }
}

/**
 * Parse and validate a SETTINGS payload into H2SettingsVals (RFC 9113 Section 6.5.2 and 6.5.3).
 * When from-server is t, SETTINGS_ENABLE_PUSH must be 0 per Section 6.5.2.
 */
/** @param {string} payload @param {bigint} off @param {bigint} plen @param {AcrH2Hpack__H2SettingsVals} st @param {boolean} fromServer @returns {AcrH2Hpack__H2SettingsVals} */
function acr_h2_hpack__parseSettingsForRole(payload, off, plen, st, fromServer) {
  if (((off < 0n) ||
    (plen < off) ||
    (plen > al_len(payload)) ||
    (!(al_mod(al_wrap((plen - off)), 6n) === 0n)))) {
    return acr_h2_hpack__makeH2settingsvals(null, 6n, 0n, 0n, 0n, 0n, 0n, 0n);
  } else {
    return acr_h2_hpack__parseSettingsForRoleLoop(payload, off, plen, st, fromServer);
  }
}

/** Parse and validate a client SETTINGS payload into H2SettingsVals (RFC 9113 Section 6.5.2). */
/** @param {string} payload @param {bigint} off @param {bigint} plen @param {AcrH2Hpack__H2SettingsVals} st @returns {AcrH2Hpack__H2SettingsVals} */
function acr_h2_hpack__parseSettingsLoop(payload, off, plen, st) {
  return acr_h2_hpack__parseSettingsForRole(payload, off, plen, st, null);
}

/** Encode continuation octets of a multi-byte HPACK integer after the prefix byte. */
// local
/** @param {bigint} rem @param {readonly string[]} acc @returns {string} */
function acr_h2_hpack__hpackIntContLoop(rem, acc) {
  if ((rem < 128n)) {
    return bytesConcat(reverse(cons(bytesByte(rem), acc)));
  } else {
    return acr_h2_hpack__hpackIntContLoop((rem >> 7n), cons(bytesByte(((rem & 127n) | 128n)), acc));
  }
}

/** Encode non-negative integer val using RFC 7541 N-bit prefix coding ORed with prefix-bits. */
/** @param {bigint} val @param {bigint} prefixBits @param {bigint} n @returns {string} */
function acr_h2_hpack__acrH2HpackIntEncode(val, prefixBits, n) {
  const v = ((val < 0n) ? 0n : val);
  const nb = ((n < 1n) ? 1n : ((n > 8n) ? 8n : n));
  const maxP = al_wrap((al_wrap((1n << (nb & 63n))) - 1n));
  if ((v < maxP)) {
    return bytesByte((prefixBits | v));
  } else {
    return acr_h2_hpack__hpackIntContLoop(al_wrap((v - maxP)), [bytesByte((prefixBits | maxP))]);
  }
}

/** Decode continuation octets of a multi-byte HPACK integer with 31-bit overflow protection. */
// local
/** @param {string} s @param {bigint} pos @param {bigint} end @param {bigint} acc @param {bigint} shift @returns {AcrH2Hpack__HpIntRes} */
function acr_h2_hpack__hpackIntDecLoop(s, pos, end, acc, shift) {
  if ((pos >= end)) {
    return AcrH2Hpack__HpIntErr("truncated HPACK integer");
  } else {
    const b = al_at(s, pos);
    const low7 = (b & 127n);
    if (((shift > 28n) || ((shift === 28n) && (low7 > 7n)))) {
      return AcrH2Hpack__HpIntErr("HPACK integer overflow");
    } else {
      const nacc = al_wrap((acc + al_wrap((low7 << (shift & 63n)))));
      if ((nacc > 2147483647n)) {
        return AcrH2Hpack__HpIntErr("HPACK integer exceeds 31-bit limit");
      } else if (((b & 128n) === 0n)) {
        return AcrH2Hpack__HpIntOk(nacc, al_wrap((pos + 1n)));
      } else {
        return acr_h2_hpack__hpackIntDecLoop(s, al_wrap((pos + 1n)), end, nacc, al_wrap((shift + 7n)));
      }
    }
  }
}

/** Decode an RFC 7541 N-bit prefix-coded integer from s starting at pos (1 <= n <= 8, 0 <= pos < len s). */
/** @param {string} s @param {bigint} pos @param {bigint} n @returns {AcrH2Hpack__HpIntRes} */
function acr_h2_hpack__hpackIntDecode(s, pos, n) {
  const end = al_len(s);
  if (((pos < 0n) || (pos >= end))) {
    return AcrH2Hpack__HpIntErr("empty input for HPACK integer");
  } else if (((n < 1n) || (n > 8n))) {
    return AcrH2Hpack__HpIntErr("invalid HPACK integer prefix bits");
  } else {
    const maxP = al_wrap((al_wrap((1n << (n & 63n))) - 1n));
    const val = (al_at(s, pos) & maxP);
    if ((val < maxP)) {
      return AcrH2Hpack__HpIntOk(val, al_wrap((pos + 1n)));
    } else {
      return acr_h2_hpack__hpackIntDecLoop(s, al_wrap((pos + 1n)), end, val, 0n);
    }
  }
}

/** Return the 257-element RFC 7541 Appendix B Huffman code bit-length vector (0..255 + EOS=256). */
// local
/** @returns {readonly bigint[]} */
function acr_h2_hpack__huffBitlensVec() {
  return [
    13n,
    23n,
    28n,
    28n,
    28n,
    28n,
    28n,
    28n,
    28n,
    24n,
    30n,
    28n,
    28n,
    30n,
    28n,
    28n,
    28n,
    28n,
    28n,
    28n,
    28n,
    28n,
    30n,
    28n,
    28n,
    28n,
    28n,
    28n,
    28n,
    28n,
    28n,
    28n,
    6n,
    10n,
    10n,
    12n,
    13n,
    6n,
    8n,
    11n,
    10n,
    10n,
    8n,
    11n,
    8n,
    6n,
    6n,
    6n,
    5n,
    5n,
    5n,
    6n,
    6n,
    6n,
    6n,
    6n,
    6n,
    6n,
    7n,
    8n,
    15n,
    6n,
    12n,
    10n,
    13n,
    6n,
    7n,
    7n,
    7n,
    7n,
    7n,
    7n,
    7n,
    7n,
    7n,
    7n,
    7n,
    7n,
    7n,
    7n,
    7n,
    7n,
    7n,
    7n,
    7n,
    7n,
    7n,
    7n,
    8n,
    7n,
    8n,
    13n,
    19n,
    13n,
    14n,
    6n,
    15n,
    5n,
    6n,
    5n,
    6n,
    5n,
    6n,
    6n,
    6n,
    5n,
    7n,
    7n,
    6n,
    6n,
    6n,
    5n,
    6n,
    7n,
    6n,
    5n,
    5n,
    6n,
    7n,
    7n,
    7n,
    7n,
    7n,
    15n,
    11n,
    14n,
    13n,
    28n,
    20n,
    22n,
    20n,
    20n,
    22n,
    22n,
    22n,
    23n,
    22n,
    23n,
    23n,
    23n,
    23n,
    23n,
    24n,
    23n,
    24n,
    24n,
    22n,
    23n,
    24n,
    23n,
    23n,
    23n,
    23n,
    21n,
    22n,
    23n,
    22n,
    23n,
    23n,
    24n,
    22n,
    21n,
    20n,
    22n,
    22n,
    23n,
    23n,
    21n,
    23n,
    22n,
    22n,
    24n,
    21n,
    22n,
    23n,
    23n,
    21n,
    21n,
    22n,
    21n,
    23n,
    22n,
    23n,
    23n,
    20n,
    22n,
    22n,
    22n,
    23n,
    22n,
    22n,
    23n,
    26n,
    26n,
    20n,
    19n,
    22n,
    23n,
    22n,
    25n,
    26n,
    26n,
    26n,
    27n,
    27n,
    26n,
    24n,
    25n,
    19n,
    21n,
    26n,
    27n,
    27n,
    26n,
    27n,
    24n,
    21n,
    21n,
    26n,
    26n,
    28n,
    27n,
    27n,
    27n,
    20n,
    24n,
    20n,
    21n,
    22n,
    21n,
    21n,
    23n,
    22n,
    22n,
    25n,
    25n,
    24n,
    24n,
    26n,
    23n,
    26n,
    27n,
    26n,
    26n,
    27n,
    27n,
    27n,
    27n,
    27n,
    28n,
    27n,
    27n,
    27n,
    27n,
    27n,
    26n,
    30n
  ];
}

/** Count how many Huffman symbols have each bit length 1..30. */
// local
/** @param {readonly bigint[]} lens @param {bigint} i @param {bigint[]} counts @returns {bigint[]} */
function acr_h2_hpack__huffCountLens(lens, i, counts) {
  if ((i >= 257n)) {
    return counts;
  } else {
    const bl = al_at(lens, i);
    const c1 = i64VecSet(counts, bl, al_wrap((al_vec_ref(counts, bl) + 1n)));
    return acr_h2_hpack__huffCountLens(lens, al_wrap((i + 1n)), c1);
  }
}

/** Compute the starting canonical Huffman code for each bit length 1..30. */
// local
/** @param {bigint[]} counts @param {bigint} bl @param {bigint} code @param {bigint[]} nextC @returns {bigint[]} */
function acr_h2_hpack__huffNextCodes(counts, bl, code, nextC) {
  if ((bl > 30n)) {
    return nextC;
  } else {
    const nc = al_wrap((al_wrap((code + al_vec_ref(counts, al_wrap((bl - 1n))))) << 1n));
    const nextC1 = i64VecSet(nextC, bl, nc);
    return acr_h2_hpack__huffNextCodes(counts, al_wrap((bl + 1n)), nc, nextC1);
  }
}

/** Assign canonical Huffman codewords for symbols 0..256 in ascending symbol order. */
// local
/** @param {readonly bigint[]} lens @param {bigint[]} nextC @param {bigint} i @param {bigint[]} codes @returns {bigint[]} */
function acr_h2_hpack__huffAssignCodes(lens, nextC, i, codes) {
  if ((i >= 257n)) {
    return codes;
  } else {
    const bl = al_at(lens, i);
    const c = al_vec_ref(nextC, bl);
    const codes1 = i64VecSet(codes, i, c);
    const nextC1 = i64VecSet(nextC, bl, al_wrap((c + 1n)));
    return acr_h2_hpack__huffAssignCodes(lens, nextC1, al_wrap((i + 1n)), codes1);
  }
}

/** Insert one Huffman symbol codeword into the binary decode trie, returning updated HuffTrieAcc. */
// local
/** @param {bigint[]} left @param {bigint[]} right @param {bigint[]} syms @param {bigint} node @param {bigint} code @param {bigint} bitIdx @param {bigint} sym_2 @param {bigint} alloc @returns {AcrH2Hpack__HuffTrieAcc} */
function acr_h2_hpack__huffTrieInsertBits(left, right, syms, node, code, bitIdx, sym_2, alloc) {
  if ((bitIdx < 0n)) {
    return acr_h2_hpack__makeHufftrieacc(left, right, i64VecSet(syms, node, sym_2), alloc);
  } else {
    const b = ((code >> (bitIdx & 63n)) & 1n);
    const child = ((b === 0n) ? al_vec_ref(left, node) : al_vec_ref(right, node));
    if ((child >= 0n)) {
      return acr_h2_hpack__huffTrieInsertBits(left, right, syms, child, code, al_wrap((bitIdx - 1n)), sym_2, alloc);
    } else {
      const nn = alloc;
      if ((b === 0n)) {
        return acr_h2_hpack__huffTrieInsertBits(i64VecSet(left, node, nn), right, syms, nn, code, al_wrap((bitIdx - 1n)), sym_2, al_wrap((alloc + 1n)));
      } else {
        return acr_h2_hpack__huffTrieInsertBits(left, i64VecSet(right, node, nn), syms, nn, code, al_wrap((bitIdx - 1n)), sym_2, al_wrap((alloc + 1n)));
      }
    }
  }
}

/** Populate the Huffman decode trie for all 257 symbols (0..255 + EOS=256). */
// local
/** @param {bigint[]} codes @param {readonly bigint[]} lens @param {bigint[]} left @param {bigint[]} right @param {bigint[]} syms @param {bigint} i @param {bigint} alloc @returns {AcrH2Hpack__HuffTrieAcc} */
function acr_h2_hpack__huffTrieBuild(codes, lens, left, right, syms, i, alloc) {
  if ((i >= 257n)) {
    return acr_h2_hpack__makeHufftrieacc(left, right, syms, alloc);
  } else {
    const acc1 = acr_h2_hpack__huffTrieInsertBits(left, right, syms, 0n, al_vec_ref(codes, i), al_wrap((al_at(lens, i) - 1n)), i, alloc);
    return acr_h2_hpack__huffTrieBuild(codes, lens, acr_h2_hpack__hufftrieaccLeft(acc1), acr_h2_hpack__hufftrieaccRight(acc1), acr_h2_hpack__hufftrieaccSyms(acc1), al_wrap((i + 1n)), acr_h2_hpack__hufftrieaccAlloc(acc1));
  }
}

/** Construct the complete RFC 7541 Appendix B Huffman encode and decode tables. */
// local
/** @returns {AcrH2Hpack__H2HuffTable} */
function acr_h2_hpack__buildHuffTable() {
  const lens = acr_h2_hpack__huffBitlensVec();
  const counts = acr_h2_hpack__huffCountLens(lens, 0n, new Array(al_idx(32n)).fill(0n));
  const nextC = acr_h2_hpack__huffNextCodes(counts, 1n, 0n, new Array(al_idx(32n)).fill(0n));
  const codes = acr_h2_hpack__huffAssignCodes(lens, nextC, 0n, new Array(al_idx(257n)).fill(0n));
  const tacc = acr_h2_hpack__huffTrieBuild(codes, lens, new Array(al_idx(520n)).fill(-1n), new Array(al_idx(520n)).fill(-1n), new Array(al_idx(520n)).fill(-1n), 0n, 1n);
  return acr_h2_hpack__makeH2hufftable(
    codes,
    lens,
    acr_h2_hpack__hufftrieaccLeft(tacc),
    acr_h2_hpack__hufftrieaccRight(tacc),
    acr_h2_hpack__hufftrieaccSyms(tacc)
  );
}

/** Drain the up-to-four trailing bytes (lowest byte first) and join output once. */
// local
/** @param {bigint} word @param {bigint} n @param {readonly string[]} out @returns {string} */
function acr_h2_hpack__huffFinish(word, n, out) {
  if ((n === 0n)) {
    return bytesConcat(reverse(out));
  } else {
    return acr_h2_hpack__huffFinish((word >> 8n), al_wrap((n - 1n)), cons(bytesByte(word), out));
  }
}

/** Encode full words without a temporary per input byte; keeps nbits <= 23 so nb1 <= 53 << 60 (never touches bit 60). */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint[]} codes @param {readonly bigint[]} lens @param {bigint} acc @param {bigint} nbits @param {readonly string[]} out @returns {string} */
function acr_h2_hpack__huffEncodeLoop(s, i, n, codes, lens, acc, nbits, out) {
  if ((i >= n)) {
    const pad = (al_wrap((0n - nbits)) & 7n);
    const tail_2 = (al_wrap((acc << (pad & 63n))) | al_wrap((al_wrap((1n << (pad & 63n))) - 1n)));
    const bits = al_wrap((nbits + pad));
    if ((bits === 0n)) {
      return acr_h2_hpack__huffFinish(0n, 0n, out);
    } else {
      return acr_h2_hpack__huffFinish(acr_h2_hpack__swapU32(al_wrap((tail_2 << (al_wrap((32n - bits)) & 63n)))), (bits >> 3n), out);
    }
  } else {
    const b = al_at(s, i);
    const bl = al_at(lens, b);
    const acc1 = (al_wrap((acc << (bl & 63n))) | al_vec_ref(codes, b));
    const nb1 = al_wrap((nbits + bl));
    if ((nb1 >= 32n)) {
      const rem = al_wrap((nb1 - 32n));
      const word = ((acc1 >> (rem & 63n)) & 4294967295n);
      return acr_h2_hpack__huffEncodeLoop(s, al_wrap((i + 1n)), n, codes, lens, ((rem === 0n) ? 0n : (acc1 & al_wrap((al_wrap((1n << (rem & 63n))) - 1n)))), rem, cons(acr_h2_hpack__u32Be(word), out));
    } else if ((nb1 >= 24n)) {
      const rem = al_wrap((nb1 - 16n));
      const w16 = ((acc1 >> (rem & 63n)) & 65535n);
      return acr_h2_hpack__huffEncodeLoop(s, al_wrap((i + 1n)), n, codes, lens, (acc1 & al_wrap((al_wrap((1n << (rem & 63n))) - 1n))), rem, cons((bytesByte((w16 >> 8n)) + bytesByte((w16 & 255n))), out));
    } else {
      return acr_h2_hpack__huffEncodeLoop(s, al_wrap((i + 1n)), n, codes, lens, acc1, nb1, out);
    }
  }
}

/** Encode s using a prebuilt RFC 7541 Appendix B Huffman table. */
// local
/** @param {AcrH2Hpack__H2HuffTable} ht @param {string} s @returns {string} */
function acr_h2_hpack__huffEncodeWithTable(ht, s) {
  return acr_h2_hpack__huffEncodeLoop(s, 0n, al_len(s), acr_h2_hpack__h2hufftableCodes(ht), acr_h2_hpack__h2hufftableLens(ht), 0n, 0n, null);
}

/** Encode s using RFC 7541 Appendix B Huffman coding. */
/** @param {string} s @returns {string} */
function acr_h2_hpack__acrH2HuffmanEncode(s) {
  return acr_h2_hpack__huffEncodeWithTable(acr_h2_hpack__buildHuffTable(), s);
}

/**
 * Traverse the trie within each input byte, carrying scalar state across byte boundaries.
 * Check the output limit before accepting each symbol, even when the word is not yet flushed.
 */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} oct @param {bigint} bitIdx @param {bigint} node @param {bigint} bitsInSym @param {boolean} allOnes @param {bigint[]} left @param {bigint[]} right @param {bigint[]} syms @param {bigint} word @param {readonly string[]} out @param {bigint} count @param {bigint} limit @returns {AcrH2Hpack__HpackStrRes} */
function acr_h2_hpack__huffDecodeLoop(s, i, n, oct, bitIdx, node, bitsInSym, allOnes, left, right, syms, word, out, count, limit) {
  if ((bitIdx < 0n)) {
    if ((i >= n)) {
      if (((bitsInSym <= 7n) && ((bitsInSym === 0n) || al_truthy(allOnes)))) {
        return AcrH2Hpack__HpackStrOk(acr_h2_hpack__huffFinish(word, (count & 3n), out), n);
      } else {
        return AcrH2Hpack__HpackStrErr("invalid HPACK Huffman string");
      }
    } else {
      return acr_h2_hpack__huffDecodeLoop(s, al_wrap((i + 1n)), n, al_at(s, i), 7n, node, bitsInSym, allOnes, left, right, syms, word, out, count, limit);
    }
  } else {
    const b = ((oct >> (bitIdx & 63n)) & 1n);
    const next = ((b === 0n) ? al_vec_ref(left, node) : al_vec_ref(right, node));
    const bit1 = al_wrap((bitIdx - 1n));
    if ((next < 0n)) {
      return AcrH2Hpack__HpackStrErr("invalid HPACK Huffman string");
    } else {
      const symbol = al_vec_ref(syms, next);
      if ((symbol === 256n)) {
        return AcrH2Hpack__HpackStrErr("invalid HPACK Huffman string");
      } else if ((symbol < 0n)) {
        return acr_h2_hpack__huffDecodeLoop(s, i, n, oct, bit1, next, al_wrap((bitsInSym + 1n)), (al_truthy(allOnes) ? al_bool((b === 1n)) : null), left, right, syms, word, out, count, limit);
      } else if ((count >= limit)) {
        return AcrH2Hpack__HpackStrErr(acr_h2_hpack__hpackListErr());
      } else {
        const slot = (count & 3n);
        const word1 = (word | al_wrap((symbol << (al_wrap((slot << 3n)) & 63n))));
        if ((slot === 3n)) {
          return acr_h2_hpack__huffDecodeLoop(s, i, n, oct, bit1, 0n, 0n, true, left, right, syms, 0n, cons(bytesU32(word1), out), al_wrap((count + 1n)), limit);
        } else {
          return acr_h2_hpack__huffDecodeLoop(s, i, n, oct, bit1, 0n, 0n, true, left, right, syms, word1, out, al_wrap((count + 1n)), limit);
        }
      }
    }
  }
}

/** Decode directly from a checked input range, allowing at most limit decoded bytes. */
// local
/** @param {AcrH2Hpack__H2HuffTable} ht @param {string} s @param {bigint} start @param {bigint} end @param {bigint} limit @returns {AcrH2Hpack__HpackStrRes} */
function acr_h2_hpack__huffDecodeBounded(ht, s, start, end, limit) {
  return acr_h2_hpack__huffDecodeLoop(s, start, end, 0n, -1n, 0n, 0n, true, acr_h2_hpack__h2hufftableTrieLeft(ht), acr_h2_hpack__h2hufftableTrieRight(ht), acr_h2_hpack__h2hufftableTrieSym(ht), 0n, null, 0n, limit);
}

/** Decode a Huffman-encoded string using a prebuilt RFC 7541 Appendix B Huffman table. */
// local
/** @param {AcrH2Hpack__H2HuffTable} ht @param {string} s @returns {(string | null)} */
function acr_h2_hpack__huffDecodeWithTable(ht, s) {
  const __xar_m = acr_h2_hpack__huffDecodeBounded(ht, s, 0n, al_len(s), al_wrap((al_len(s) * 2n)));
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Hpack__HpackStrOk")) {
    const v = __xar_m.val;
    const np = __xar_m.nextPos;
    return v;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Hpack__HpackStrErr")) {
    const detail = __xar_m.detail;
    return null;
  }
  return null;
}

/** Decode an RFC 7541 Appendix B Huffman-encoded byte string, returning nil on invalid code or padding. */
/** @param {string} s @returns {(string | null)} */
function acr_h2_hpack__acrH2HuffmanDecode(s) {
  return acr_h2_hpack__huffDecodeWithTable(acr_h2_hpack__buildHuffTable(), s);
}

/** RFC 7541 Appendix A in wire-index order; slot zero is not a valid index. */
// local
/** @returns {readonly [string, string][]} */
function acr_h2_hpack__hpackStaticEntries() {
  return [""(""), ":authority"(""), ":method"("GET"), ":method"("POST"), ":path"("/"), ":path"("/index.html"), ":scheme"("http"), ":scheme"("https"), ":status"("200"), ":status"("204"), ":status"("206"), ":status"("304"), ":status"("400"), ":status"("404"), ":status"("500"), "accept-charset"(""), "accept-encoding"("gzip, deflate"), "accept-language"(""), "accept-ranges"(""), "accept"(""), "access-control-allow-origin"(""), "age"(""), "allow"(""), "authorization"(""), "cache-control"(""), "content-disposition"(""), "content-encoding"(""), "content-language"(""), "content-length"(""), "content-location"(""), "content-range"(""), "content-type"(""), "cookie"(""), "date"(""), "etag"(""), "expect"(""), "expires"(""), "from"(""), "host"(""), "if-match"(""), "if-modified-since"(""), "if-none-match"(""), "if-range"(""), "if-unmodified-since"(""), "last-modified"(""), "link"(""), "location"(""), "max-forwards"(""), "proxy-authenticate"(""), "proxy-authorization"(""), "range"(""), "referer"(""), "refresh"(""), "retry-after"(""), "server"(""), "set-cookie"(""), "strict-transport-security"(""), "transfer-encoding"(""), "user-agent"(""), "vary"(""), "via"(""), "www-authenticate"("")];
}

/** Build the name-to-first-index lookup once when creating a context, from the wire table. */
// local
/** @param {bigint} idx @param {ReadonlyMap<string, bigint>} names @returns {ReadonlyMap<string, bigint>} */
function acr_h2_hpack__hpackIndexNames(idx, names) {
  if ((idx === 0n)) {
    return names;
  } else {
    return acr_h2_hpack__hpackIndexNames(al_wrap((idx - 1n)), mapPut(names, head(al_at(acr_h2_hpack__hpackStaticEntries(), idx)), idx));
  }
}

/** Compute the RFC 7541 Section 4.1 size of a dynamic table entry (name + value + 32). */
// local
/** @param {string} name @param {string} val @returns {bigint} */
function acr_h2_hpack__hpackEntrySize(name, val) {
  return al_wrap((al_wrap((al_len(name) + al_len(val))) + 32n));
}

/** Collect dynamic table entries from seq up to head - 1 into newest-first list acc. */
// local
/** @param {ReadonlyMap<bigint, [string, string]>} tbl @param {bigint} seq @param {bigint} head_2 @param {readonly [string, string][]} acc @returns {readonly [string, string][]} */
function acr_h2_hpack__hpackEntriesLoop(tbl, seq, head_2, acc) {
  if ((seq >= head_2)) {
    return acc;
  } else {
    return acr_h2_hpack__hpackEntriesLoop(tbl, al_wrap((seq + 1n)), head_2, cons((tbl.get(seq) ?? null), acc));
  }
}

/** Return dynamic table entries in newest-first RFC 7541 order. */
/** @param {AcrH2Hpack__HpackCtx} ctx @returns {readonly [string, string][]} */
function acr_h2_hpack__hpackctxEntries(ctx) {
  return acr_h2_hpack__hpackEntriesLoop(acr_h2_hpack__hpackctxTable(ctx), acr_h2_hpack__hpackctxTail(ctx), acr_h2_hpack__hpackctxHead(ctx), null);
}

/** Construct a fresh HPACK context with the given initial and protocol max dynamic table size (clamped >= 0). */
/** @param {bigint} maxTableSize @returns {AcrH2Hpack__HpackCtx} */
function acr_h2_hpack__acrH2HpackNew(maxTableSize) {
  const msz = ((maxTableSize < 0n) ? 0n : maxTableSize);
  return acr_h2_hpack__makeHpackctx(
    new Map(),
    0n,
    0n,
    0n,
    msz,
    msz,
    acr_h2_hpack__buildHuffTable(),
    -1n,
    acr_h2_hpack__hpackIndexNames(61n, new Map())
  );
}

/**
 * Evict oldest entries in O(1) per evicted entry until dynamic table size fits within target-max;
 * emptying the table resets sequence indices to 0 in O(1) to prevent O(N^2) churn and 61-bit growth.
 */
// local
/** @param {ReadonlyMap<bigint, [string, string]>} tbl @param {bigint} tail_2 @param {bigint} head_2 @param {bigint} sz @param {bigint} targetMax @returns {[ReadonlyMap<bigint, [string, string]>, bigint, bigint, bigint]} */
function acr_h2_hpack__hpackEvict(tbl, tail_2, head_2, sz, targetMax) {
  if (((targetMax <= 0n) || (tail_2 >= head_2))) {
    return [new Map(), 0n, 0n, 0n];
  } else if ((sz <= targetMax)) {
    return [tbl, tail_2, head_2, sz];
  } else {
    const old = (tbl.get(tail_2) ?? null);
    const esz = acr_h2_hpack__hpackEntrySize(head(old), tail(old));
    const ntail = al_wrap((tail_2 + 1n));
    if ((ntail >= head_2)) {
      return [new Map(), 0n, 0n, 0n];
    } else {
      return acr_h2_hpack__hpackEvict(mapDel(tbl, tail_2), ntail, head_2, al_wrap((sz - esz)), targetMax);
    }
  }
}

/** Update the HPACK context's active max dynamic table size (clamped >= 0), evicting entries as needed. */
/** @param {AcrH2Hpack__HpackCtx} ctx @param {bigint} newMax @returns {AcrH2Hpack__HpackCtx} */
function acr_h2_hpack__acrH2HpackSetMaxSize(ctx, newMax) {
  const nm = ((newMax < 0n) ? 0n : newMax);
  const [tbl, tail_2, head_2, sz] = acr_h2_hpack__hpackEvict(acr_h2_hpack__hpackctxTable(ctx), acr_h2_hpack__hpackctxTail(ctx), acr_h2_hpack__hpackctxHead(ctx), acr_h2_hpack__hpackctxSize(ctx), nm);
  return acr_h2_hpack__makeHpackctx(
    tbl,
    tail_2,
    head_2,
    sz,
    nm,
    acr_h2_hpack__hpackctxProtoMaxSize(ctx),
    acr_h2_hpack__hpackctxHuff(ctx),
    acr_h2_hpack__hpackctxPendingUpd(ctx),
    acr_h2_hpack__hpackctxStaticNames(ctx)
  );
}

/**
 * Apply a peer SETTINGS_HEADER_TABLE_SIZE to an encoder context (clamped >= 0); a shrink evicts entries and
 * queues the RFC 7541 Section 4.2 dynamic table size update for the next header block.
 */
/** @param {AcrH2Hpack__HpackCtx} ctx @param {bigint} protoMax @returns {AcrH2Hpack__HpackCtx} */
function acr_h2_hpack__acrH2HpackSetProtoMax(ctx, protoMax) {
  const pm = ((protoMax < 0n) ? 0n : protoMax);
  const oldMax = acr_h2_hpack__hpackctxMaxSize(ctx);
  const effMax = acr_h2_hpack__fxMin(oldMax, pm);
  const pend = ((effMax === oldMax) ? acr_h2_hpack__hpackctxPendingUpd(ctx) : effMax);
  const [tbl, tail_2, head_2, sz] = acr_h2_hpack__hpackEvict(acr_h2_hpack__hpackctxTable(ctx), acr_h2_hpack__hpackctxTail(ctx), acr_h2_hpack__hpackctxHead(ctx), acr_h2_hpack__hpackctxSize(ctx), effMax);
  return acr_h2_hpack__makeHpackctx(
    tbl,
    tail_2,
    head_2,
    sz,
    effMax,
    pm,
    acr_h2_hpack__hpackctxHuff(ctx),
    pend,
    acr_h2_hpack__hpackctxStaticNames(ctx)
  );
}

/** Insert (name . val) at the front of the HPACK dynamic table per RFC 7541 Section 4.4 in amortized O(1). */
// local
/** @param {AcrH2Hpack__HpackCtx} ctx @param {string} name @param {string} val @returns {AcrH2Hpack__HpackCtx} */
function acr_h2_hpack__hpackInsert(ctx, name, val) {
  const esz = acr_h2_hpack__hpackEntrySize(name, val);
  const msz = acr_h2_hpack__hpackctxMaxSize(ctx);
  const pmsz = acr_h2_hpack__hpackctxProtoMaxSize(ctx);
  const ht = acr_h2_hpack__hpackctxHuff(ctx);
  if ((esz > msz)) {
    return acr_h2_hpack__makeHpackctx(
      new Map(),
      0n,
      0n,
      0n,
      msz,
      pmsz,
      ht,
      acr_h2_hpack__hpackctxPendingUpd(ctx),
      acr_h2_hpack__hpackctxStaticNames(ctx)
    );
  } else {
    const [tbl, tail_2, head_2, sz] = acr_h2_hpack__hpackEvict(acr_h2_hpack__hpackctxTable(ctx), acr_h2_hpack__hpackctxTail(ctx), acr_h2_hpack__hpackctxHead(ctx), acr_h2_hpack__hpackctxSize(ctx), al_wrap((msz - esz)));
    return acr_h2_hpack__makeHpackctx(
      mapPut(tbl, head_2, cons(name, val)),
      tail_2,
      al_wrap((head_2 + 1n)),
      al_wrap((sz + esz)),
      msz,
      pmsz,
      ht,
      acr_h2_hpack__hpackctxPendingUpd(ctx),
      acr_h2_hpack__hpackctxStaticNames(ctx)
    );
  }
}

/** Look up 1-based HPACK index across static (1..61) and dynamic (62..) tables in O(1). */
// local
/** @param {AcrH2Hpack__HpackCtx} ctx @param {bigint} idx @returns {([string, string] | null)} */
function acr_h2_hpack__hpackTableGet(ctx, idx) {
  if ((idx <= 0n)) {
    return null;
  } else if ((idx <= 61n)) {
    return al_at(acr_h2_hpack__hpackStaticEntries(), idx);
  } else {
    const rel = al_wrap((idx - 62n));
    const head_2 = acr_h2_hpack__hpackctxHead(ctx);
    const tail_2 = acr_h2_hpack__hpackctxTail(ctx);
    if ((rel >= al_wrap((head_2 - tail_2)))) {
      return null;
    } else {
      return (acr_h2_hpack__hpackctxTable(ctx).get(al_wrap((al_wrap((head_2 - 1n)) - rel))) ?? null);
    }
  }
}

/** Check only the selected name's contiguous entries (at most seven, for :status). */
// local
/** @param {string} name @param {string} val @param {bigint} idx @returns {bigint} */
function acr_h2_hpack__hpackStaticExact(name, val, idx) {
  if ((idx > 61n)) {
    return 0n;
  } else {
    const entry = al_at(acr_h2_hpack__hpackStaticEntries(), idx);
    if ((!(al_equal(head(entry), name)))) {
      return 0n;
    } else if (al_equal(tail(entry), val)) {
      return idx;
    } else {
      return acr_h2_hpack__hpackStaticExact(name, val, al_wrap((idx + 1n)));
    }
  }
}

/** Search dynamic table entries from seq down to tail (newest first) for exact or name-only match. */
// local
/** @param {ReadonlyMap<bigint, [string, string]>} tbl @param {bigint} seq @param {bigint} tail_2 @param {string} name @param {string} val @param {bigint} idx @param {bigint} nameIdx @returns {[bigint, boolean]} */
function acr_h2_hpack__hpackFindDynamic(tbl, seq, tail_2, name, val, idx, nameIdx) {
  if ((seq < tail_2)) {
    return cons(nameIdx, null);
  } else {
    const e = (tbl.get(seq) ?? null);
    if (al_equal(head(e), name)) {
      if (al_equal(tail(e), val)) {
        return cons(idx, true);
      } else {
        return acr_h2_hpack__hpackFindDynamic(tbl, al_wrap((seq - 1n)), tail_2, name, val, al_wrap((idx + 1n)), ((nameIdx === 0n) ? idx : nameIdx));
      }
    } else {
      return acr_h2_hpack__hpackFindDynamic(tbl, al_wrap((seq - 1n)), tail_2, name, val, al_wrap((idx + 1n)), nameIdx);
    }
  }
}

/** Search static then dynamic table for (name . val), returning (cons index exact-match-p). */
// local
/** @param {AcrH2Hpack__HpackCtx} ctx @param {string} name @param {string} val @returns {[bigint, boolean]} */
function acr_h2_hpack__hpackFind(ctx, name, val) {
  const first = al_map_get_or(acr_h2_hpack__hpackctxStaticNames(ctx), name, 0n);
  const exact = ((first === 0n) ? 0n : acr_h2_hpack__hpackStaticExact(name, val, first));
  if ((exact > 0n)) {
    return cons(exact, true);
  } else {
    return acr_h2_hpack__hpackFindDynamic(acr_h2_hpack__hpackctxTable(ctx), al_wrap((acr_h2_hpack__hpackctxHead(ctx) - 1n)), acr_h2_hpack__hpackctxTail(ctx), name, val, 62n, first);
  }
}

/** Add the HPACK literal's prefix and body to the reverse wire list without copying the body. */
// local
/** @param {AcrH2Hpack__H2HuffTable} ht @param {string} s @param {boolean} useHuffman @param {readonly string[]} acc @returns {readonly string[]} */
function acr_h2_hpack__hpackEncodeStr(ht, s, useHuffman, acc) {
  const hs = (al_truthy(useHuffman) ? acr_h2_hpack__huffEncodeWithTable(ht, s) : s);
  if ((al_len(hs) < al_len(s))) {
    return cons(hs, cons(acr_h2_hpack__acrH2HpackIntEncode(al_len(hs), 128n, 7n), acc));
  } else {
    return cons(s, cons(acr_h2_hpack__acrH2HpackIntEncode(al_len(s), 0n, 7n), acc));
  }
}

/** Encode header list sequentially, threading updated HpackCtx. */
// local
/** @param {AcrH2Hpack__HpackCtx} ctx @param {readonly [string, string][]} hdrs @param {boolean} useHuffman @param {readonly string[]} acc @returns {[string, AcrH2Hpack__HpackCtx]} */
function acr_h2_hpack__hpackEncodeLoop(ctx, hdrs, useHuffman, acc) {
  if ((hdrs === null)) {
    return cons(bytesConcat(reverse(acc)), ctx);
  } else {
    const h = head(hdrs);
    const name = head(h);
    const val = tail(h);
    const found = acr_h2_hpack__hpackFind(ctx, name, val);
    const idx = head(found);
    const exact = tail(found);
    const ht = acr_h2_hpack__hpackctxHuff(ctx);
    if (al_truthy(exact)) {
      const wire = acr_h2_hpack__acrH2HpackIntEncode(idx, 128n, 7n);
      return acr_h2_hpack__hpackEncodeLoop(ctx, tail(hdrs), useHuffman, cons(wire, acc));
    } else if ((idx > 0n)) {
      const chunks = acr_h2_hpack__hpackEncodeStr(ht, val, useHuffman, cons(acr_h2_hpack__acrH2HpackIntEncode(idx, 64n, 6n), acc));
      const ctx1 = acr_h2_hpack__hpackInsert(ctx, name, val);
      return acr_h2_hpack__hpackEncodeLoop(ctx1, tail(hdrs), useHuffman, chunks);
    } else {
      const nameChunks = acr_h2_hpack__hpackEncodeStr(ht, name, useHuffman, cons(bytesByte(64n), acc));
      const chunks = acr_h2_hpack__hpackEncodeStr(ht, val, useHuffman, nameChunks);
      const ctx1 = acr_h2_hpack__hpackInsert(ctx, name, val);
      return acr_h2_hpack__hpackEncodeLoop(ctx1, tail(hdrs), useHuffman, chunks);
    }
  }
}

/** Encode a list of (name . value) header pairs into an HPACK header block, returning (cons wire ctx). */
/** @param {AcrH2Hpack__HpackCtx} ctx @param {readonly [string, string][]} headers @param {boolean} useHuffman @returns {[string, AcrH2Hpack__HpackCtx]} */
function acr_h2_hpack__acrH2HpackEncode(ctx, headers, useHuffman) {
  const pend = acr_h2_hpack__hpackctxPendingUpd(ctx);
  if ((pend < 0n)) {
    return acr_h2_hpack__hpackEncodeLoop(ctx, headers, useHuffman, null);
  } else {
    const ctx1 = acr_h2_hpack__makeHpackctx(
      acr_h2_hpack__hpackctxTable(ctx),
      acr_h2_hpack__hpackctxTail(ctx),
      acr_h2_hpack__hpackctxHead(ctx),
      acr_h2_hpack__hpackctxSize(ctx),
      acr_h2_hpack__hpackctxMaxSize(ctx),
      acr_h2_hpack__hpackctxProtoMaxSize(ctx),
      acr_h2_hpack__hpackctxHuff(ctx),
      -1n,
      acr_h2_hpack__hpackctxStaticNames(ctx)
    );
    return acr_h2_hpack__hpackEncodeLoop(ctx1, headers, useHuffman, [acr_h2_hpack__acrH2HpackIntEncode(pend, 32n, 5n)]);
  }
}

/** Error detail for a decoded header list past acr-h2-max-header-list. */
// local
/** @returns {string} */
function acr_h2_hpack__hpackListErr() {
  return "HPACK decoded header list exceeds acr-h2-max-header-list";
}

/**
 * Decode an HPACK string literal (raw or Huffman-coded) starting at pos in block, failing closed
 * before slicing or decoding once its decoded length would exceed budget bytes.
 */
// local
/** @param {AcrH2Hpack__H2HuffTable} ht @param {string} block @param {bigint} pos @param {bigint} budget @returns {AcrH2Hpack__HpackStrRes} */
function acr_h2_hpack__hpackDecodeStr(ht, block, pos, budget) {
  const blen = al_len(block);
  if ((pos >= blen)) {
    return AcrH2Hpack__HpackStrErr("truncated HPACK string");
  } else if ((budget < 0n)) {
    return AcrH2Hpack__HpackStrErr(acr_h2_hpack__hpackListErr());
  } else {
    const isHuff = al_bool((!((al_at(block, pos) & 128n) === 0n)));
    const __xar_m = acr_h2_hpack__hpackIntDecode(block, pos, 7n);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Hpack__HpIntErr")) {
      const detail = __xar_m.detail;
      return AcrH2Hpack__HpackStrErr(detail);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Hpack__HpIntOk")) {
      const slen = __xar_m.val;
      const p1 = __xar_m.nextPos;
      if ((al_wrap((p1 + slen)) > blen)) {
        return AcrH2Hpack__HpackStrErr("HPACK string exceeds header block");
      } else if ((!al_truthy(isHuff))) {
        if ((slen > budget)) {
          return AcrH2Hpack__HpackStrErr(acr_h2_hpack__hpackListErr());
        } else {
          return AcrH2Hpack__HpackStrOk(al_sub(block, p1, al_wrap((p1 + slen))), al_wrap((p1 + slen)));
        }
      } else if ((al_wrap((slen * 8n)) > al_wrap((al_wrap((budget * 30n)) + 7n)))) {
        return AcrH2Hpack__HpackStrErr(acr_h2_hpack__hpackListErr());
      } else {
        return acr_h2_hpack__huffDecodeBounded(ht, block, p1, al_wrap((p1 + slen)), budget);
      }
    }
    return null;
  }
}

/** Remaining decoded bytes available to the next field's name and value under the list bound. */
// local
/** @param {bigint} used @returns {bigint} */
function acr_h2_hpack__hpackFieldBudget(used) {
  return al_wrap((al_wrap((acr_h2_hpack__acrH2MaxHeaderList() - used)) - 32n));
}

/**
 * Decode one literal header field name+value step without recursing back into hpack-decode-loop.
 * Returns (values err-or-nil name val next-pos).
 */
// local
/** @param {AcrH2Hpack__HpackCtx} ctx @param {string} block @param {bigint} pos @param {bigint} prefixBits @param {bigint} used @returns {[(string | null), string, string, bigint]} */
function acr_h2_hpack__hpackDecodeLiteralStep(ctx, block, pos, prefixBits, used) {
  const ht = acr_h2_hpack__hpackctxHuff(ctx);
  const __xar_m = acr_h2_hpack__hpackIntDecode(block, pos, prefixBits);
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Hpack__HpIntErr")) {
    const detail = __xar_m.detail;
    return [detail, "", "", pos];
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Hpack__HpIntOk")) {
    const nameIdx = __xar_m.val;
    const p1 = __xar_m.nextPos;
    if ((nameIdx > 0n)) {
      const entry = acr_h2_hpack__hpackTableGet(ctx, nameIdx);
      if ((entry === null)) {
        return ["HPACK literal name index out of bounds", "", "", p1];
      } else {
        const __xar_m_2 = acr_h2_hpack__hpackDecodeStr(ht, block, p1, al_wrap((acr_h2_hpack__hpackFieldBudget(used) - al_len(head(entry)))));
        if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrH2Hpack__HpackStrErr")) {
          const detail = __xar_m_2.detail;
          return [detail, "", "", p1];
        }
        if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrH2Hpack__HpackStrOk")) {
          const val = __xar_m_2.val;
          const p2 = __xar_m_2.nextPos;
          return [null, head(entry), val, p2];
        }
        return null;
      }
    } else {
      const __xar_m_2 = acr_h2_hpack__hpackDecodeStr(ht, block, p1, acr_h2_hpack__hpackFieldBudget(used));
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrH2Hpack__HpackStrErr")) {
        const detail = __xar_m_2.detail;
        return [detail, "", "", p1];
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrH2Hpack__HpackStrOk")) {
        const name = __xar_m_2.val;
        const p2 = __xar_m_2.nextPos;
        const __xar_m_3 = acr_h2_hpack__hpackDecodeStr(ht, block, p2, al_wrap((acr_h2_hpack__hpackFieldBudget(used) - al_len(name))));
        if ((__xar_m_3 !== null && typeof __xar_m_3 === "object" && __xar_m_3.tag === "AcrH2Hpack__HpackStrErr")) {
          const detail = __xar_m_3.detail;
          return [detail, "", "", p2];
        }
        if ((__xar_m_3 !== null && typeof __xar_m_3 === "object" && __xar_m_3.tag === "AcrH2Hpack__HpackStrOk")) {
          const val = __xar_m_3.val;
          const p3 = __xar_m_3.nextPos;
          return [null, name, val, p3];
        }
        return null;
      }
      return null;
    }
  }
  return null;
}

/**
 * Decoded header list bound (RFC 7541 Section 4.1 sizes: name + value + 32 per field). Indexed
 * references to one large dynamic entry would otherwise expand a 256 KiB block into gigabytes of
 * repeated fields (an HPACK bomb), so decoding fails closed past this many bytes.
 */
/** @returns {bigint} */
function acr_h2_hpack__acrH2MaxHeaderList() {
  return 65536n;
}

/**
 * Decode an HPACK header block byte-by-byte in a single self-tail-recursive loop (O(1) Wasm32 stack), enforcing
 * RFC 7541 rules, size update placement, a bound on consecutive leading dynamic table size updates (upds-left: -1
 * after any field), and the acr-h2-max-header-list budget (used) that bounds dynamic-table bombs before they allocate.
 */
// local
/** @param {AcrH2Hpack__HpackCtx} ctx @param {string} block @param {bigint} pos @param {bigint} blen @param {bigint} updsLeft @param {readonly [string, string][]} acc @param {bigint} used @returns {AcrH2Hpack__HpDecRes} */
function acr_h2_hpack__hpackDecodeLoop(ctx, block, pos, blen, updsLeft, acc, used) {
  if ((pos >= blen)) {
    return AcrH2Hpack__HpDecOk(reverse(acc), ctx);
  } else {
    const b = al_at(block, pos);
    if ((!((b & 128n) === 0n))) {
      const __xar_m = acr_h2_hpack__hpackIntDecode(block, pos, 7n);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Hpack__HpIntErr")) {
        const detail = __xar_m.detail;
        return AcrH2Hpack__HpDecErr(detail);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Hpack__HpIntOk")) {
        const idx = __xar_m.val;
        const p1 = __xar_m.nextPos;
        const entry = acr_h2_hpack__hpackTableGet(ctx, idx);
        if ((entry === null)) {
          return AcrH2Hpack__HpDecErr("HPACK indexed field out of bounds");
        } else {
          const used1 = al_wrap((used + acr_h2_hpack__hpackEntrySize(head(entry), tail(entry))));
          if ((used1 > acr_h2_hpack__acrH2MaxHeaderList())) {
            return AcrH2Hpack__HpDecErr(acr_h2_hpack__hpackListErr());
          } else {
            return acr_h2_hpack__hpackDecodeLoop(ctx, block, p1, blen, -1n, cons(entry, acc), used1);
          }
        }
      }
      return null;
    } else if ((((b & 64n) === 0n) && (!((b & 32n) === 0n)))) {
      if ((updsLeft < 0n)) {
        return AcrH2Hpack__HpDecErr("HPACK dynamic table size update after header field");
      } else if ((updsLeft === 0n)) {
        return AcrH2Hpack__HpDecErr("too many HPACK dynamic table size updates");
      } else {
        const __xar_m = acr_h2_hpack__hpackIntDecode(block, pos, 5n);
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Hpack__HpIntErr")) {
          const detail = __xar_m.detail;
          return AcrH2Hpack__HpDecErr(detail);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrH2Hpack__HpIntOk")) {
          const nsz = __xar_m.val;
          const p1 = __xar_m.nextPos;
          if ((nsz > acr_h2_hpack__hpackctxProtoMaxSize(ctx))) {
            return AcrH2Hpack__HpDecErr("HPACK dynamic table size update exceeds protocol max");
          } else {
            return acr_h2_hpack__hpackDecodeLoop(acr_h2_hpack__acrH2HpackSetMaxSize(ctx, nsz), block, p1, blen, al_wrap((updsLeft - 1n)), acc, used);
          }
        }
        return null;
      }
    } else {
      const doIndex = al_bool((!((b & 64n) === 0n)));
      const pbits = ((!((b & 64n) === 0n)) ? 6n : 4n);
      const [err, name, val, p2] = acr_h2_hpack__hpackDecodeLiteralStep(ctx, block, pos, pbits, used);
      if ((!(err === null))) {
        return AcrH2Hpack__HpDecErr(err);
      } else {
        const used1 = al_wrap((used + acr_h2_hpack__hpackEntrySize(name, val)));
        if ((used1 > acr_h2_hpack__acrH2MaxHeaderList())) {
          return AcrH2Hpack__HpDecErr(acr_h2_hpack__hpackListErr());
        } else {
          return acr_h2_hpack__hpackDecodeLoop((al_truthy(doIndex) ? acr_h2_hpack__hpackInsert(ctx, name, val) : ctx), block, p2, blen, -1n, cons(cons(name, val), acc), used1);
        }
      }
    }
  }
}

/** Decode an HPACK header block with the internal result type used by the decoder loop. */
/** @param {AcrH2Hpack__HpackCtx} ctx @param {string} block @returns {AcrH2Hpack__HpDecRes} */
function acr_h2_hpack__hpackDecodeBlock(ctx, block) {
  return acr_h2_hpack__hpackDecodeLoop(ctx, block, 0n, al_len(block), 32n, null, 0n);
}

/** Return the default receive body bound (16 MiB) applied by servers and clients. */
/** @returns {bigint} */
function acr_h2_hpack__acrH2DefaultMaxBody() {
  return 16777216n;
}

/**
 * Aggregate request-body bytes one connection may buffer across all of its streams before the server
 * withholds connection-level WINDOW_UPDATE credit (16 MiB), so unread uploads cannot grow unbounded.
 */
/** @returns {bigint} */
function acr_h2_hpack__acrH2MaxConnBuffer() {
  return 16777216n;
}

/**
 * Control replies (PING ACK / SETTINGS ACK) a coordinator may hand to its writer before the writer
 * has flushed them. Past this the peer is flooding faster than the socket drains: GOAWAY
 * ENHANCE_YOUR_CALM (0x0b) and close instead of queueing without bound.
 */
/** @returns {bigint} */
function acr_h2_hpack__acrH2MaxPendingCtl() {
  return 128n;
}

/**
 * PING and SETTINGS frames one connection may send in total; a keep-alive peer needs a handful, so a
 * flood past this earns GOAWAY ENHANCE_YOUR_CALM even when it drains every answer.
 */
/** @returns {bigint} */
function acr_h2_hpack__acrH2MaxCtlFrames() {
  return 1024n;
}

/**
 * Frames a reader actor may push to its coordinator before waiting for credit, and the batch size the
 * coordinator refills after consuming. The window bounds the coordinator's mailbox under any flood.
 */
/** @returns {bigint} */
function acr_h2_hpack__acrH2ReaderWindow() {
  return 64n;
}

