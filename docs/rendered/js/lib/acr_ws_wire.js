// [Alien pure view (js) | 52 fns, 0 structs | 2 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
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
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

// module acr_ws_wire

// export: u16-be-at, u32-be-at, acr-ws-sha1, acr-ws-base64-encode, acr-ws-accept-key, ws-valid-client-key-p, bytes-ct-eq, acr-ws-rand-bytes, trim-ows, wire-atom-p, header-has-token-ci, head-framing-ok-p, parse-headers-loop, ws-xor-mask-chunks, ws-unmask, encode-ws-frame, ws-valid-utf8-p, encode-close-payload, ws-valid-opcode-p, ws-valid-close-code-p, ws-fast-plen

/** Encode an unsigned 32-bit word as 4 big-endian bytes. */
// local
/** @param {bigint} v @returns {string} */
function acr_ws_wire__bytesU32Be(v) {
  return (bytesByte(((v >> 24n) & 255n)) + bytesByte(((v >> 16n) & 255n)) + bytesByte(((v >> 8n) & 255n)) + bytesByte((v & 255n)));
}

/** Encode an unsigned 16-bit word as 2 big-endian bytes. */
// local
/** @param {bigint} v @returns {string} */
function acr_ws_wire__bytesU16Be(v) {
  return (bytesByte(((v >> 8n) & 255n)) + bytesByte((v & 255n)));
}

/** Read an unsigned 16-bit big-endian integer from s at byte offset i. */
/** @param {string} s @param {bigint} i @returns {bigint} */
function acr_ws_wire__u16BeAt(s, i) {
  return (al_wrap((al_at(s, i) << 8n)) | al_at(s, al_wrap((i + 1n))));
}

/** Read an unsigned 32-bit big-endian integer from s at byte offset i. */
/** @param {string} s @param {bigint} i @returns {bigint} */
function acr_ws_wire__u32BeAt(s, i) {
  return (al_wrap((acr_ws_wire__u16BeAt(s, i) << 16n)) | acr_ws_wire__u16BeAt(s, al_wrap((i + 2n))));
}

/** Compute the raw 20-byte SHA-1 digest of msg for RFC 6455 Sec-WebSocket-Accept. */
/** @param {string} msg @returns {string} */
function acr_ws_wire__acrWsSha1(msg) {
  return bytesSha1(msg);
}

/** Map a 6-bit index 0..63 to its RFC 4648 standard Base64 character byte. */
// local
/** @param {bigint} idx @returns {string} */
function acr_ws_wire__b64CharByte(idx) {
  return bytesByte(((idx < 26n) ? al_wrap((65n + idx)) : ((idx < 52n) ? al_wrap((71n + idx)) : ((idx < 62n) ? al_wrap((idx - 4n)) : ((idx === 62n) ? 43n : 47n)))));
}

/** Encode 3-byte triplets from data[i..n) into reversed 4-char chunks. */
// local
/** @param {string} data @param {bigint} i @param {bigint} n @param {readonly string[]} acc @returns {string} */
function acr_ws_wire__b64EncLoop(data, i, n, acc) {
  const rem = al_wrap((n - i));
  if ((rem <= 0n)) {
    return bytesConcat(reverse(acc));
  } else if ((rem >= 3n)) {
    const b0 = al_at(data, i);
    const b1 = al_at(data, al_wrap((i + 1n)));
    const b2 = al_at(data, al_wrap((i + 2n)));
    const c0 = acr_ws_wire__b64CharByte((b0 >> 2n));
    const c1 = acr_ws_wire__b64CharByte((al_wrap(((b0 & 3n) << 4n)) | (b1 >> 4n)));
    const c2 = acr_ws_wire__b64CharByte((al_wrap(((b1 & 15n) << 2n)) | (b2 >> 6n)));
    const c3 = acr_ws_wire__b64CharByte((b2 & 63n));
    return acr_ws_wire__b64EncLoop(data, al_wrap((i + 3n)), n, cons((c0 + c1 + c2 + c3), acc));
  } else if ((rem === 2n)) {
    const b0 = al_at(data, i);
    const b1 = al_at(data, al_wrap((i + 1n)));
    const c0 = acr_ws_wire__b64CharByte((b0 >> 2n));
    const c1 = acr_ws_wire__b64CharByte((al_wrap(((b0 & 3n) << 4n)) | (b1 >> 4n)));
    const c2 = acr_ws_wire__b64CharByte(al_wrap(((b1 & 15n) << 2n)));
    return bytesConcat(reverse(cons((c0 + c1 + c2 + "="), acc)));
  } else {
    const b0 = al_at(data, i);
    const c0 = acr_ws_wire__b64CharByte((b0 >> 2n));
    const c1 = acr_ws_wire__b64CharByte(al_wrap(((b0 & 3n) << 4n)));
    return bytesConcat(reverse(cons((c0 + c1 + "=="), acc)));
  }
}

/** Encode raw byte string data using standard RFC 4648 Base64 with '=' padding. */
/** @param {string} data @returns {string} */
function acr_ws_wire__acrWsBase64Encode(data) {
  return acr_ws_wire__b64EncLoop(data, 0n, al_len(data), null);
}

/** Compute RFC 6455 Sec-WebSocket-Accept = Base64(SHA-1(key + GUID)). */
/** @param {string} clientKey @returns {string} */
function acr_ws_wire__acrWsAcceptKey(clientKey) {
  return acr_ws_wire__acrWsBase64Encode(acr_ws_wire__acrWsSha1((clientKey + "258EAFA5-E914-47DA-95CA-C5AB0DC85B11")));
}

/** Return t if c is a valid RFC 4648 Base64 data character (A-Z, a-z, 0-9, +, /). */
// local
/** @param {bigint} c @returns {boolean} */
function acr_ws_wire__b64DataCharP(c) {
  return (
    (al_bool((c >= 65n)) && al_bool((c <= 90n))) ||
    (
      (al_bool((c >= 97n)) && al_bool((c <= 122n))) ||
      ((al_bool((c >= 48n)) && al_bool((c <= 57n))) || (al_bool((c === 43n)) || al_bool((c === 47n))))
    )
  );
}

/** Validate that s[i..end) contains only Base64 data characters. */
// local
/** @param {string} s @param {bigint} i @param {bigint} end @returns {boolean} */
function acr_ws_wire__b64CharsOkLoop(s, i, end) {
  if ((i >= end)) {
    return true;
  } else if (al_truthy(acr_ws_wire__b64DataCharP(al_at(s, i)))) {
    return acr_ws_wire__b64CharsOkLoop(s, al_wrap((i + 1n)), end);
  } else {
    return null;
  }
}

/** Return t if c is a valid final Base64 character for 16 bytes (zero low 4 pad bits: A, Q, g, w). */
// local
/** @param {bigint} c @returns {boolean} */
function acr_ws_wire__b64Pad4CharP(c) {
  return (
    al_bool((c === 65n)) ||
    (al_bool((c === 81n)) || (al_bool((c === 103n)) || al_bool((c === 119n))))
  );
}

/** Validate an RFC 6455 Sec-WebSocket-Key: canonical Base64 of 16 bytes (24 chars ending in "[AQgw]=="). */
/** @param {string} key @returns {boolean} */
function acr_ws_wire__wsValidClientKeyP(key) {
  return (
    (al_len(key) === 24n)
      ? (
        (al_at(key, 22n) === 61n)
          ? (
            (al_at(key, 23n) === 61n)
              ? (
                al_truthy(acr_ws_wire__b64Pad4CharP(al_at(key, 21n)))
                  ? acr_ws_wire__b64CharsOkLoop(key, 0n, 21n)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Constant-time byte-string equality check for Sec-WebSocket-Accept verification. */
/** @param {string} a @param {string} b @param {bigint} i @param {bigint} n @param {bigint} diff @returns {boolean} */
function acr_ws_wire__bytesCtEqLoop(a, b, i, n, diff) {
  if ((i >= n)) {
    return al_bool((diff === 0n));
  } else {
    return acr_ws_wire__bytesCtEqLoop(a, b, al_wrap((i + 1n)), n, (diff | (al_at(a, i) ^ al_at(b, i))));
  }
}

/** Constant-time equality comparison for two byte strings. */
/** @param {string} a @param {string} b @returns {boolean} */
function acr_ws_wire__bytesCtEq(a, b) {
  const na = al_len(a);
  const nb = al_len(b);
  if ((!(na === nb))) {
    return null;
  } else {
    return acr_ws_wire__bytesCtEqLoop(a, b, 0n, na, 0n);
  }
}

/** Accumulate rem OS CSPRNG bytes in chunks of at most 256 (the sys-random-bytes limit); fails closed on error. */
// local
/** @param {bigint} rem @param {readonly string[]} acc @caps !fs-ro @returns {string} */
function acr_ws_wire__randBytesLoop(rem, acc) {
  if ((rem <= 0n)) {
    return bytesConcat(reverse(acc));
  } else {
    const k = ((rem > 256n) ? 256n : rem);
    return acr_ws_wire__randBytesLoop(al_wrap((rem - k)), cons(sysRandomBytes(k), acc));
  }
}

/** Generate n cryptographic random bytes from the OS CSPRNG (0 <= n <= 1048576). */
/** @param {bigint} n @caps !fs-ro @returns {string} */
function acr_ws_wire__acrWsRandBytes(n) {
  if ((n <= 0n)) {
    return "";
  } else if ((n > 1048576n)) {
    throw new Error("acr_ws: acr-ws-rand-bytes n exceeds maximum");
  } else {
    return acr_ws_wire__randBytesLoop(n, null);
  }
}

/** Return t if byte b is HTTP optional whitespace (SP or HTAB). */
// local
/** @param {bigint} b @returns {boolean} */
function acr_ws_wire__owsByteP(b) {
  return (al_bool((b === 32n)) || al_bool((b === 9n)));
}

/** Advance index past leading HTTP optional whitespace. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function acr_ws_wire__trimLeft(s, i, n) {
  if (((i >= n) || (!(al_truthy(acr_ws_wire__owsByteP(al_at(s, i))))))) {
    return i;
  } else {
    return acr_ws_wire__trimLeft(s, al_wrap((i + 1n)), n);
  }
}

/** Retreat index past trailing HTTP optional whitespace. */
// local
/** @param {string} s @param {bigint} lo @param {bigint} hi @returns {bigint} */
function acr_ws_wire__trimRight(s, lo, hi) {
  if (((hi <= lo) || (!(al_truthy(acr_ws_wire__owsByteP(al_at(s, al_wrap((hi - 1n))))))))) {
    return hi;
  } else {
    return acr_ws_wire__trimRight(s, lo, al_wrap((hi - 1n)));
  }
}

/** Trim leading and trailing HTTP optional whitespace from s. */
/** @param {string} s @returns {string} */
function acr_ws_wire__trimOws(s) {
  const n = al_len(s);
  const lo = acr_ws_wire__trimLeft(s, 0n, n);
  const hi = acr_ws_wire__trimRight(s, lo, n);
  if (((lo === 0n) && (hi === n))) {
    return s;
  } else {
    return al_sub(s, lo, hi);
  }
}

/** Return t if byte b is an uppercase ASCII letter. */
// local
/** @param {bigint} b @returns {boolean} */
function acr_ws_wire__asciiUpperP(b) {
  return (al_bool((b >= 65n)) && al_bool((b <= 90n)));
}

/** Convert ASCII uppercase letters in s[i..n) to lowercase. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {readonly string[]} acc @returns {string} */
function acr_ws_wire__asciiLowerLoop(s, i, n, acc) {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const b = al_at(s, i);
    return acr_ws_wire__asciiLowerLoop(s, al_wrap((i + 1n)), n, cons(bytesByte((al_truthy(acr_ws_wire__asciiUpperP(b)) ? al_wrap((b + 32n)) : b)), acc));
  }
}

/** Convert s to ASCII lowercase. */
// local
/** @param {string} s @returns {string} */
function acr_ws_wire__asciiLower(s) {
  return acr_ws_wire__asciiLowerLoop(s, 0n, al_len(s), null);
}

/** Return t if s contains no SP, HTAB, CTL, or DEL bytes (safe in request-target / Host). */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_ws_wire__wireAtomLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else if (al_truthy((() => {
    const b = al_at(s, i);
    return (al_bool((b <= 32n)) || al_bool((b === 127n)));
  })())) {
    return null;
  } else {
    return acr_ws_wire__wireAtomLoop(s, al_wrap((i + 1n)), n);
  }
}

/** Validate that s is non-empty and contains no whitespace or control bytes. */
/** @param {string} s @returns {boolean} */
function acr_ws_wire__wireAtomP(s) {
  return ((al_len(s) > 0n) ? acr_ws_wire__wireAtomLoop(s, 0n, al_len(s)) : null);
}

/** Check whether comma-separated token list val contains token needle-lc (case-insensitive). */
// local
/** @param {string} s @param {bigint} pos @param {bigint} n @param {string} needleLc @returns {boolean} */
function acr_ws_wire__hasTokenCiLoop(s, pos, n, needleLc) {
  if ((pos >= n)) {
    return null;
  } else {
    const comma = bytesFindByte(s, pos, 44n);
    const end = ((comma < 0n) ? n : comma);
    const tok = acr_ws_wire__asciiLower(acr_ws_wire__trimOws(al_sub(s, pos, end)));
    if (al_equal(tok, needleLc)) {
      return true;
    } else if ((comma < 0n)) {
      return null;
    } else {
      return acr_ws_wire__hasTokenCiLoop(s, al_wrap((comma + 1n)), n, needleLc);
    }
  }
}

/** Return t if comma-separated header value val contains token needle-lc. */
/** @param {string} val @param {string} needleLc @returns {boolean} */
function acr_ws_wire__headerHasTokenCi(val, needleLc) {
  return acr_ws_wire__hasTokenCiLoop(val, 0n, al_len(val), needleLc);
}

/** Return t if byte b is a control byte other than HTAB. */
// local
/** @param {bigint} b @returns {boolean} */
function acr_ws_wire__ctlByteP(b) {
  return ((al_bool((b < 32n)) && al_bool((!(b === 9n)))) || al_bool((b === 127n)));
}

/** Return t if s[i..n) contains no control bytes other than HTAB. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_ws_wire__noCtlLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(acr_ws_wire__ctlByteP(al_at(s, i)))) {
    return null;
  } else {
    return acr_ws_wire__noCtlLoop(s, al_wrap((i + 1n)), n);
  }
}

/** Return t if every LF in s from pos onward is preceded by CR. */
// local
/** @param {string} s @param {bigint} pos @returns {boolean} */
function acr_ws_wire__lfPairedLoop(s, pos) {
  const i = bytesFindByte(s, pos, 10n);
  if ((i < 0n)) {
    return true;
  } else if (((i === 0n) || (!(al_at(s, al_wrap((i - 1n))) === 13n)))) {
    return null;
  } else {
    return acr_ws_wire__lfPairedLoop(s, al_wrap((i + 1n)));
  }
}

/** Return t if every CR in s[pos..n) is followed by LF. */
// local
/** @param {string} s @param {bigint} pos @param {bigint} n @returns {boolean} */
function acr_ws_wire__crPairedLoop(s, pos, n) {
  const i = bytesFindByte(s, pos, 13n);
  if ((i < 0n)) {
    return true;
  } else if (((al_wrap((i + 1n)) >= n) || (!(al_at(s, al_wrap((i + 1n))) === 10n)))) {
    return null;
  } else {
    return acr_ws_wire__crPairedLoop(s, al_wrap((i + 1n)), n);
  }
}

/** Return t if an HTTP Upgrade header block has no NUL byte and no bare CR or bare LF. */
/** @param {string} blk @returns {boolean} */
function acr_ws_wire__headFramingOkP(blk) {
  return (
    (bytesFindByte(blk, 0n, 0n) < 0n)
      ? (
        al_truthy(acr_ws_wire__crPairedLoop(blk, 0n, al_len(blk)))
          ? acr_ws_wire__lfPairedLoop(blk, 0n)
          : null
      )
      : null
  );
}

/** Validate the field-name token directly in the source. No whitespace is allowed before the colon. */
// local
/** @param {string} s @param {bigint} i @param {bigint} end @returns {boolean} */
function acr_ws_wire__headerNameLoop(s, i, end) {
  if ((i === end)) {
    return true;
  } else {
    const b = al_at(s, i);
    return (
      al_truthy((
        ((b >= 48n) && (b <= 57n))
          ? true
          : al_or(
            acr_ws_wire__asciiUpperP(b),
            () => (
              (al_bool((b >= 97n)) && al_bool((b <= 122n))) ||
              (
                al_bool((b === 33n)) ||
                (
                  (al_bool((b >= 35n)) && al_bool((b <= 39n))) ||
                  (
                    al_bool((b === 42n)) ||
                    (
                      al_bool((b === 43n)) ||
                      (
                        al_bool((b === 45n)) ||
                        (
                          al_bool((b === 46n)) ||
                          (
                            al_bool((b === 94n)) ||
                            (
                              al_bool((b === 95n)) ||
                              (al_bool((b === 96n)) || (al_bool((b === 124n)) || al_bool((b === 126n))))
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
      ))
        ? acr_ws_wire__headerNameLoop(s, al_wrap((i + 1n)), end)
        : null
    );
  }
}

/** Join collected per-header value fragments in wire order into acc in O(N) total time. */
// local
/** @param {ReadonlyMap<string, readonly string[]>} frags @param {readonly string[]} ks @param {ReadonlyMap<string, string>} acc @returns {ReadonlyMap<string, string>} */
function acr_ws_wire__joinHeaderFrags(frags, ks, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const vals = (frags.get(k) ?? null);
    const joined = ((tail(vals) === null) ? head(vals) : stringJoin(reverse(vals), ", "));
    const v1 = (acc.has(k) ? ((acc.get(k) ?? null) + ", " + joined) : joined);
    return acr_ws_wire__joinHeaderFrags(frags, tail(ks), mapPut(acc, k, v1));
  }
}

/** Scan header lines within raw[pos..n) into reversed per-key value lists without crossing bound n. */
// local
/** @param {string} raw @param {bigint} pos @param {bigint} n @param {ReadonlyMap<string, readonly string[]>} frags @returns {(ReadonlyMap<string, readonly string[]> | null)} */
function acr_ws_wire__parseHeadersFrags(raw, pos, n, frags) {
  if ((pos >= n)) {
    return frags;
  } else {
    const crlf0 = stringFind(raw, "\r\n", pos);
    const hasCrlf = (al_bool((crlf0 >= 0n)) && al_bool((crlf0 < n)));
    const eol = (al_truthy(hasCrlf) ? crlf0 : n);
    const nextPos = (al_truthy(hasCrlf) ? al_wrap((crlf0 + 2n)) : n);
    const colon = bytesFindByteIn(raw, pos, eol, 58n);
    if (((colon <= pos) ||
      (colon >= eol) ||
      (!(al_truthy(acr_ws_wire__headerNameLoop(raw, pos, colon)))) ||
      (!(al_truthy(acr_ws_wire__noCtlLoop(raw, al_wrap((colon + 1n)), eol)))))) {
      return null;
    } else {
      const k = acr_ws_wire__asciiLower(al_sub(raw, pos, colon));
      const v = acr_ws_wire__trimOws(al_sub(raw, al_wrap((colon + 1n)), eol));
      const prev = (frags.has(k) ? (frags.get(k) ?? null) : null);
      return acr_ws_wire__parseHeadersFrags(raw, nextPos, n, mapPut(frags, k, cons(v, prev)));
    }
  }
}

/**
 * Parse HTTP header lines from raw[pos..n) into a lowercase-keyed map (joining duplicates with ", ").
 * Reject obs-fold, invalid field names, and control bytes in values without reading past n.
 */
/** @param {string} raw @param {bigint} pos @param {bigint} n @param {ReadonlyMap<string, string>} acc @returns {(ReadonlyMap<string, string> | null)} */
function acr_ws_wire__parseHeadersLoop(raw, pos, n, acc) {
  const lim = (() => {
    const rlen = al_len(raw);
    if ((n < rlen)) {
      return n;
    } else {
      return rlen;
    }
  })();
  const frags = acr_ws_wire__parseHeadersFrags(raw, pos, lim, new Map());
  if ((frags === null)) {
    return null;
  } else {
    return acr_ws_wire__joinHeaderFrags(frags, mapKeys(frags), acc);
  }
}

/** Prepend the last few non-word-aligned payload bytes (payload byte i at data[base + i]) in wire order. */
// local
/** @param {string} data @param {bigint} base @param {bigint} end @param {bigint} stop @param {bigint} maskU32 @param {readonly string[]} acc @returns {readonly string[]} */
function acr_ws_wire__xorMaskTail(data, base, end, stop, maskU32, acc) {
  if ((end === stop)) {
    return acc;
  } else {
    const i = al_wrap((end - 1n));
    const k = ((maskU32 >> (al_wrap(((i & 3n) << 3n)) & 63n)) & 255n);
    return acr_ws_wire__xorMaskTail(data, base, i, stop, maskU32, cons(bytesByte((al_at(data, al_wrap((base + i))) ^ k)), acc));
  }
}

/**
 * XOR eight payload bytes per iteration using two fixnum-safe words, prepending the chunks in wire order
 * without a reversal; returns the chunk list.
 */
// local
/** @param {string} data @param {bigint} base @param {bigint} end @param {bigint} maskU32 @param {readonly string[]} acc @returns {readonly string[]} */
function acr_ws_wire__xorMaskWords(data, base, end, maskU32, acc) {
  if ((end === 0n)) {
    return acc;
  } else {
    const i = al_wrap((end - 8n));
    const lo = bytesU32((bytesU32At(data, al_wrap((base + i))) ^ maskU32));
    const hi = bytesU32((bytesU32At(data, al_wrap((base + al_wrap((i + 4n))))) ^ maskU32));
    return acr_ws_wire__xorMaskWords(data, base, i, maskU32, cons(lo, cons(hi, acc)));
  }
}

/**
 * RFC 6455 XOR masking/unmasking of the n bytes data[base..base+n) with a 4-byte key, as a wire-order chunk
 * list (masking is relative to the payload start, so base only selects where the payload lies).
 */
/** @param {string} data @param {bigint} base @param {bigint} n @param {bigint} maskU32 @returns {readonly string[]} */
function acr_ws_wire__wsXorMaskChunks(data, base, n, maskU32) {
  const dlen = al_len(data);
  if (((n <= 0n) || (base < 0n) || (base > dlen) || (n > al_wrap((dlen - base))))) {
    return null;
  } else {
    const aligned = (n & -8n);
    return acr_ws_wire__xorMaskWords(data, base, aligned, maskU32, acr_ws_wire__xorMaskTail(data, base, n, aligned, maskU32, null));
  }
}

/** Unmask the payload directly from its enclosing buffer, with the key at mask-off. */
/** @param {string} buf @param {bigint} base @param {bigint} n @param {bigint} maskOff @returns {string} */
function acr_ws_wire__wsUnmask(buf, base, n, maskOff) {
  const blen = al_len(buf);
  if (((n <= 0n) ||
    (base < 0n) ||
    (base > blen) ||
    (n > al_wrap((blen - base))) ||
    (maskOff < 0n) ||
    (maskOff > al_wrap((blen - 4n))))) {
    return "";
  } else {
    return bytesConcat(acr_ws_wire__wsXorMaskChunks(buf, base, n, bytesU32At(buf, maskOff)));
  }
}

/** Encode the RFC 6455 payload-length field (7-bit, 16-bit or 64-bit form) with the mask bit mbit. */
// local
/** @param {bigint} plen @param {bigint} mbit @returns {string} */
function acr_ws_wire__wsLenHdr(plen, mbit) {
  if ((plen <= 125n)) {
    return bytesByte((mbit | plen));
  } else if ((plen <= 65535n)) {
    return (bytesByte((mbit | 126n)) + acr_ws_wire__bytesU16Be(plen));
  } else {
    return (bytesByte((mbit | 127n)) + acr_ws_wire__bytesU32Be((plen >> 32n)) + acr_ws_wire__bytesU32Be((plen & 4294967295n)));
  }
}

/**
 * Encode one complete RFC 6455 frame (masked with 4-byte mask4 iff masked-p is true); a masked frame is
 * assembled in one concatenation of the header and the masked payload chunks.
 */
/** @param {bigint} opcode @param {boolean} fin @param {boolean} maskedP @param {string} mask4 @param {string} payload @returns {string} */
function acr_ws_wire__encodeWsFrame(opcode, fin, maskedP, mask4, payload) {
  const b0 = ((al_truthy(fin) ? 128n : 0n) | (opcode & 15n));
  const plen = al_len(payload);
  if (al_truthy(maskedP)) {
    const m4 = ((al_len(mask4) === 4n) ? mask4 : ((al_len(mask4) > 4n) ? al_sub(mask4, 0n, 4n) : bytesU32(0n)));
    return bytesConcat(
      cons(
        bytesByte(b0),
        cons(
          acr_ws_wire__wsLenHdr(plen, 128n),
          cons(m4, acr_ws_wire__wsXorMaskChunks(payload, 0n, plen, bytesU32At(m4, 0n)))
        )
      )
    );
  } else {
    return (bytesByte(b0) + acr_ws_wire__wsLenHdr(plen, 0n) + payload);
  }
}

/** Return t if byte b is a valid RFC 3629 UTF-8 continuation byte (0x80..0xBF). */
// local
/** @param {bigint} b @returns {boolean} */
function acr_ws_wire__utf8ContP(b) {
  return (al_bool((b >= 128n)) && al_bool((b <= 191n)));
}

/** Strictly validate s[i..n) as RFC 3629 UTF-8 (rejects invalid leads, truncations, overlongs, surrogates, >U+10FFFF). */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_ws_wire__wsValidUtf8Loop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else if (((al_wrap((n - i)) >= 4n) && ((bytesU32At(s, i) & 2155905152n) === 0n))) {
    return acr_ws_wire__wsValidUtf8Loop(s, al_wrap((i + 4n)), n);
  } else {
    const b0 = al_at(s, i);
    if ((b0 <= 127n)) {
      return acr_ws_wire__wsValidUtf8Loop(s, al_wrap((i + 1n)), n);
    } else if (((b0 >= 194n) && (b0 <= 223n))) {
      if (((al_wrap((i + 1n)) < n) && al_truthy(acr_ws_wire__utf8ContP(al_at(s, al_wrap((i + 1n))))))) {
        return acr_ws_wire__wsValidUtf8Loop(s, al_wrap((i + 2n)), n);
      } else {
        return null;
      }
    } else if ((b0 === 224n)) {
      if (((al_wrap((i + 2n)) < n) &&
        al_truthy((() => {
          const b1 = al_at(s, al_wrap((i + 1n)));
          return (al_bool((b1 >= 160n)) && al_bool((b1 <= 191n)));
        })()) &&
        al_truthy(acr_ws_wire__utf8ContP(al_at(s, al_wrap((i + 2n))))))) {
        return acr_ws_wire__wsValidUtf8Loop(s, al_wrap((i + 3n)), n);
      } else {
        return null;
      }
    } else if ((((b0 >= 225n) && (b0 <= 236n)) || ((b0 >= 238n) && (b0 <= 239n)))) {
      if (((al_wrap((i + 2n)) < n) &&
        al_truthy(acr_ws_wire__utf8ContP(al_at(s, al_wrap((i + 1n))))) &&
        al_truthy(acr_ws_wire__utf8ContP(al_at(s, al_wrap((i + 2n))))))) {
        return acr_ws_wire__wsValidUtf8Loop(s, al_wrap((i + 3n)), n);
      } else {
        return null;
      }
    } else if ((b0 === 237n)) {
      if (((al_wrap((i + 2n)) < n) &&
        al_truthy((() => {
          const b1 = al_at(s, al_wrap((i + 1n)));
          return (al_bool((b1 >= 128n)) && al_bool((b1 <= 159n)));
        })()) &&
        al_truthy(acr_ws_wire__utf8ContP(al_at(s, al_wrap((i + 2n))))))) {
        return acr_ws_wire__wsValidUtf8Loop(s, al_wrap((i + 3n)), n);
      } else {
        return null;
      }
    } else if ((b0 === 240n)) {
      if (((al_wrap((i + 3n)) < n) &&
        al_truthy((() => {
          const b1 = al_at(s, al_wrap((i + 1n)));
          return (al_bool((b1 >= 144n)) && al_bool((b1 <= 191n)));
        })()) &&
        al_truthy(acr_ws_wire__utf8ContP(al_at(s, al_wrap((i + 2n))))) &&
        al_truthy(acr_ws_wire__utf8ContP(al_at(s, al_wrap((i + 3n))))))) {
        return acr_ws_wire__wsValidUtf8Loop(s, al_wrap((i + 4n)), n);
      } else {
        return null;
      }
    } else if (((b0 >= 241n) && (b0 <= 243n))) {
      if (((al_wrap((i + 3n)) < n) &&
        al_truthy(acr_ws_wire__utf8ContP(al_at(s, al_wrap((i + 1n))))) &&
        al_truthy(acr_ws_wire__utf8ContP(al_at(s, al_wrap((i + 2n))))) &&
        al_truthy(acr_ws_wire__utf8ContP(al_at(s, al_wrap((i + 3n))))))) {
        return acr_ws_wire__wsValidUtf8Loop(s, al_wrap((i + 4n)), n);
      } else {
        return null;
      }
    } else if ((b0 === 244n)) {
      if (((al_wrap((i + 3n)) < n) &&
        al_truthy((() => {
          const b1 = al_at(s, al_wrap((i + 1n)));
          return (al_bool((b1 >= 128n)) && al_bool((b1 <= 143n)));
        })()) &&
        al_truthy(acr_ws_wire__utf8ContP(al_at(s, al_wrap((i + 2n))))) &&
        al_truthy(acr_ws_wire__utf8ContP(al_at(s, al_wrap((i + 3n))))))) {
        return acr_ws_wire__wsValidUtf8Loop(s, al_wrap((i + 4n)), n);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Return t iff byte string s is valid RFC 3629 UTF-8. */
/** @param {string} s @returns {boolean} */
function acr_ws_wire__wsValidUtf8P(s) {
  return acr_ws_wire__wsValidUtf8Loop(s, 0n, al_len(s));
}

/** Retreat cut index past any trailing UTF-8 continuation bytes so s[0..cut) stays valid UTF-8. */
// local
/** @param {string} s @param {bigint} cut @returns {bigint} */
function acr_ws_wire__utf8TruncateLoop(s, cut) {
  if ((cut <= 0n)) {
    return 0n;
  } else if (al_truthy(acr_ws_wire__utf8ContP(al_at(s, cut)))) {
    return acr_ws_wire__utf8TruncateLoop(s, al_wrap((cut - 1n)));
  } else {
    return cut;
  }
}

/** Truncate valid UTF-8 string s to at most max-bytes on a UTF-8 code-point boundary. */
// local
/** @param {string} s @param {bigint} maxBytes @returns {string} */
function acr_ws_wire__utf8Truncate(s, maxBytes) {
  if ((al_len(s) <= maxBytes)) {
    return s;
  } else {
    return al_sub(s, 0n, acr_ws_wire__utf8TruncateLoop(s, maxBytes));
  }
}

/** Encode a Close frame payload (2-byte big-endian code + UTF-8 reason truncated safely to <= 123 bytes). */
/** @param {bigint} code @param {string} reason @returns {string} */
function acr_ws_wire__encodeClosePayload(code, reason) {
  if ((code <= 0n)) {
    return "";
  } else {
    return (acr_ws_wire__bytesU16Be(code) + acr_ws_wire__utf8Truncate(reason, 123n));
  }
}

/** Return t iff opcode is a valid RFC 6455 opcode (0, 1, 2, 8, 9, 10). */
/** @param {bigint} op @returns {boolean} */
function acr_ws_wire__wsValidOpcodeP(op) {
  return (
    al_bool((op === 0n)) ||
    (
      al_bool((op === 1n)) ||
      (
        al_bool((op === 2n)) ||
        (al_bool((op === 8n)) || (al_bool((op === 9n)) || al_bool((op === 10n))))
      )
    )
  );
}

/**
 * Return t iff code is a legal RFC 6455 Section 7.4.1/7.4.2 on-the-wire close status code under the IANA
 * WebSocket Close Code registry: 1000-1003, 1007-1014 (assigned), and 3000-4999 (registered/private use).
 * Rejects 0-999, 1004-1006 and 1015 (reserved, MUST NOT appear on the wire), unassigned 1016-2999, and 5000+.
 */
/** @param {bigint} code @returns {boolean} */
function acr_ws_wire__wsValidCloseCodeP(code) {
  return (
    (al_bool((code >= 1000n)) && al_bool((code <= 1003n))) ||
    (
      (al_bool((code >= 1007n)) && al_bool((code <= 1014n))) ||
      (al_bool((code >= 3000n)) && al_bool((code <= 4999n)))
    )
  );
}

/**
 * Payload length of a frame whose header starts buf when it passes every check read-one-frame applies (the
 * 7/16/64-bit forms, minimal encoding, 64-bit MSB clear, max-frame-bytes), else -1; ext is the extended-length
 * byte count (0, 2 or 8) and buf holds at least 2 + ext bytes.
 */
/** @param {string} buf @param {bigint} len7 @param {bigint} ext @param {bigint} maxFrameBytes @returns {bigint} */
function acr_ws_wire__wsFastPlen(buf, len7, ext, maxFrameBytes) {
  if ((maxFrameBytes < 0n)) {
    return -1n;
  } else if ((ext === 0n)) {
    if (((len7 < 0n) || (len7 > maxFrameBytes))) {
      return -1n;
    } else {
      return len7;
    }
  } else if ((ext === 2n)) {
    if ((al_len(buf) < 4n)) {
      return -1n;
    } else {
      const plen = acr_ws_wire__u16BeAt(buf, 2n);
      if (((plen < 126n) || (plen > maxFrameBytes))) {
        return -1n;
      } else {
        return plen;
      }
    }
  } else if ((ext === 8n)) {
    if ((al_len(buf) < 10n)) {
      return -1n;
    } else {
      const hi = acr_ws_wire__u32BeAt(buf, 2n);
      const lo = acr_ws_wire__u32BeAt(buf, 6n);
      const maxHi = (maxFrameBytes >> 32n);
      const maxLo = (maxFrameBytes & 4294967295n);
      if (((!((hi & 2147483648n) === 0n)) ||
        ((hi === 0n) && (lo < 65536n)) ||
        (hi > maxHi) ||
        ((hi === maxHi) && (lo > maxLo)))) {
        return -1n;
      } else {
        return (al_wrap((hi << 32n)) | lo);
      }
    }
  } else {
    return -1n;
  }
}

