// [Alien pure view (js) | 150 fns, 4 structs | 39 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m, k, v) { const out = new Map(m); out.set(k, v); return out; }
function mapDel(m, k) { const out = new Map(m); out.delete(k); return out; }
function cons(a, b) { return [a, b]; }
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

// module acr_http_parse

// export: httpheaders, httpcfg, httpparsereq, tcpreq, rdres, statusline, hdrstate, tlshdrres, tlshdrok, tlshdrerr, tlsbufres, tlsbufok, tlsbuftoolarge, tlsbuferr, format-status-line, int-to-hex, starts-with-p, wire-atom-p, sanitize-hdr-str, format-headers-tracked, parse-status-line, read-header-block, read-until-eof-loop, tls-read-header-block, tls-read-exact-body, tls-read-chunked-loop, tls-read-until-eof-loop, read-http-request, read-http-request-from, repeat-http-request, deltamemo, http-intern-method, http-no-ctl-p, http-trim-left, http-trim-right, http-common-prefix-len, try-delta-step, make-prev-req, no-prev-req, tls-read-http-request, http-ascii-lower, http-trim-ows, http-parse-nonneg-int, http-eq-ci-slice-p, http-token-range-p, http-header-has-token-ci-p, http-should-keep-alive-p, http-head-framing-ok-p, http-parse-headers, http-read-exact-body, http-read-chunked, dlsrc, dlfd, dltls, dlres, make-dlres, dlres-tag, dlres-data, dlres-rest, dlres-src, dl-left-ms, read-header-range-dl, read-exact-loop-dl, read-line-crlf-dl, read-chunked-loop-dl, read-chunked-trailers-dl, read-until-eof-dl, httprespheaders, status-no-body-p, status-interim-p, valid-http-status, headers-closes-conn-p, hdrs-closes-conn-p, canonical-content-type-line, format-simple-response, format-http-response-parts, stream-head-wire, strip-framing-loop, copy-str-headers

// import acr_net as net

// import acr_tls as tls

// import acr_http_tls_buf

/** Parsed HTTP/1.1 header map: lowercase field names mapped to a string or (for repeated Set-Cookie) a list. */
/** @typedef {ReadonlyMap<string, (string | readonly string[])>} AcrHttpParse__HttpHeaders */

/** Per-server HTTP/1.1 connection and framing configuration. */
/** @typedef {Map<symbol, *>} AcrHttpParse__HttpCfg */

/** Parsed HTTP/1.1 server request produced by plain TCP and TLS 1.3 request readers. */
/** @typedef {Map<symbol, *>} AcrHttpParse__HttpParseReq */

/**
 * Reader result #(tag value rest): tag is 'ok or an error tag, value the bytes read (or the error
 * detail), and rest the bytes already buffered past them.
 */
/** @typedef {[string, string, string]} AcrHttpParse__RdRes */

/** Parsed request line #(tag method path query version); an 'err result carries its detail as method. */
/** @typedef {[string, string, string, string, string]} AcrHttpParse__ReqLine */

/** Parsed status line #(tag version status reason); an 'err result carries its detail as version. */
/** @typedef {[string, string, bigint, string]} AcrHttpParse__StatusLine */

/** Header serialization state #(reversed-chunks has-content-length has-connection has-te has-host). */
/** @typedef {[readonly string[], boolean, boolean, boolean, boolean]} AcrHttpParse__HdrState */

/** Result of reading an HTTP header block over TLS 1.3 (threading latest TLSConnection). */
/** @typedef {{ _tag: "AcrHttpParse__TlsHdrOk", conn: tls.Tlsconnection, block: string, rest: string } | { _tag: "AcrHttpParse__TlsHdrErr", conn: tls.Tlsconnection, tag: string, detail: string }} AcrHttpParse__TlsHdrRes */
/** @param {tls.Tlsconnection} conn @param {string} block @param {string} rest @returns {AcrHttpParse__TlsHdrRes} */
function AcrHttpParse__TlsHdrOk(conn, block, rest) { return { _tag: "AcrHttpParse__TlsHdrOk", conn, block, rest }; }
/** @param {tls.Tlsconnection} conn @param {string} tag @param {string} detail @returns {AcrHttpParse__TlsHdrRes} */
function AcrHttpParse__TlsHdrErr(conn, tag, detail) { return { _tag: "AcrHttpParse__TlsHdrErr", conn, tag, detail }; }

/** Result of reading a body/chunked body/line over TLS 1.3 (threading latest TLSConnection). */
/** @typedef {{ tag: "AcrHttpParse__TlsBufOk", conn: tls.Tlsconnection, data: string, rest: string } | { tag: "AcrHttpParse__TlsBufTooLarge", conn: tls.Tlsconnection, detail: string } | { tag: "AcrHttpParse__TlsBufErr", conn: tls.Tlsconnection, detail: string }} AcrHttpParse__TlsBufRes */
/** @param {tls.Tlsconnection} conn @param {string} data @param {string} rest @returns {AcrHttpParse__TlsBufRes} */
function AcrHttpParse__TlsBufOk(conn, data, rest) { return { tag: "AcrHttpParse__TlsBufOk", conn, data, rest }; }
/** @param {tls.Tlsconnection} conn @param {string} detail @returns {AcrHttpParse__TlsBufRes} */
function AcrHttpParse__TlsBufTooLarge(conn, detail) { return { tag: "AcrHttpParse__TlsBufTooLarge", conn, detail }; }
/** @param {tls.Tlsconnection} conn @param {string} detail @returns {AcrHttpParse__TlsBufRes} */
function AcrHttpParse__TlsBufErr(conn, detail) { return { tag: "AcrHttpParse__TlsBufErr", conn, detail }; }

/** Lowercase field bytes without building and concatenating intermediate lists of chunks. */
// local
/** @param {string} s @returns {string} */
function acr_http_parse__asciiLower(s) {
  return bytesAsciiDowncase(s);
}

/** Advances index i past leading HTTP optional whitespace (SP, HTAB, CR, LF; any byte above SP stops at once). */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function acr_http_parse__trimLeftIdx(s, i, n) {
  if (((i >= n) ||
    al_truthy((() => {
      const b = al_at(s, i);
      return (al_bool((b > 32n)) || al_bool((!((b === 32n) || (b === 9n) || (b === 13n) || (b === 10n)))));
    })()))) {
    return i;
  } else {
    return acr_http_parse__trimLeftIdx(s, al_wrap((i + 1n)), n);
  }
}

/** Retreats index hi past trailing HTTP optional whitespace, the bytes trim-left-idx skips. */
// local
/** @param {string} s @param {bigint} lo @param {bigint} hi @returns {bigint} */
function acr_http_parse__trimRightIdx(s, lo, hi) {
  if (((hi <= lo) ||
    al_truthy((() => {
      const b = al_at(s, al_wrap((hi - 1n)));
      return (al_bool((b > 32n)) || al_bool((!((b === 32n) || (b === 9n) || (b === 13n) || (b === 10n)))));
    })()))) {
    return hi;
  } else {
    return acr_http_parse__trimRightIdx(s, lo, al_wrap((hi - 1n)));
  }
}

/** Trims leading and trailing HTTP optional whitespace from s. */
// local
/** @param {string} s @returns {string} */
function acr_http_parse__trimOws(s) {
  const n = al_len(s);
  const lo = acr_http_parse__trimLeftIdx(s, 0n, n);
  const hi = acr_http_parse__trimRightIdx(s, lo, n);
  if (((lo === 0n) && (hi === n))) {
    return s;
  } else {
    return al_sub(s, lo, hi);
  }
}

/**
 * Parses non-empty ASCII decimal digits into a non-negative i64, or returns -1 on error.
 * Rejects any value above the 61-bit fixnum maximum 1152921504606846975 instead of wrapping.
 */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} acc @returns {bigint} */
function acr_http_parse__parseUintLoop(s, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const b = al_at(s, i);
    if (((b < 48n) || (b > 57n))) {
      return -1n;
    } else {
      const d = al_wrap((b - 48n));
      if (((acc > 115292150460684697n) || ((acc === 115292150460684697n) && (d > 5n)))) {
        return -1n;
      } else {
        return acr_http_parse__parseUintLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + d)));
      }
    }
  }
}

/** Parses a trimmed non-negative decimal integer string, returning -1 on invalid input. */
// local
/** @param {string} raw @returns {bigint} */
function acr_http_parse__parseNonnegInt(raw) {
  const s = acr_http_parse__trimOws(raw);
  const n = al_len(s);
  if ((n === 0n)) {
    return -1n;
  } else {
    return acr_http_parse__parseUintLoop(s, 0n, n, 0n);
  }
}

/** Converts an ASCII hex digit byte to 0..15, or returns -1 if not a hex digit. */
// local
/** @param {bigint} b @returns {bigint} */
function acr_http_parse__hexDigitVal(b) {
  if (((b >= 48n) && (b <= 57n))) {
    return al_wrap((b - 48n));
  } else if (((b >= 97n) && (b <= 102n))) {
    return al_wrap((b - 87n));
  } else if (((b >= 65n) && (b <= 70n))) {
    return al_wrap((b - 55n));
  } else {
    return -1n;
  }
}

/** Returns t if byte b is a control byte other than HTAB (never valid in field values or chunk extensions). */
// local
/** @param {bigint} b @returns {boolean} */
function acr_http_parse__ctlByteP(b) {
  return ((al_bool((b < 32n)) && al_bool((!(b === 9n)))) || al_bool((b === 127n)));
}

/**
 * Fast-path seven visible ASCII bytes at once (a bytes-u56-at word); anything else goes through the exact CTL
 * check. With all input high bits clear, neither subtracting 0x20 after setting the high bits nor adding 1 can
 * carry between byte lanes. The two tests require each lane to be in [32, 126].
 */
// local
/** @param {bigint} w @returns {boolean} */
function acr_http_parse__visibleAsciiWordP(w) {
  const high = 36170086419038336n;
  return (
    al_bool(((w & high) === 0n)) &&
    (
      al_bool(((al_wrap(((w | high) - 9042521604759584n)) & high) === high)) &&
      al_bool(((al_wrap((w + 282578800148737n)) & high) === 0n))
    )
  );
}

/**
 * Returns t if s[i..n) holds no control bytes other than HTAB (obs-text remains valid). Fewer than seven bytes
 * left are first tested with the visible word ending at n: it may overlap bytes before i, but when it passes,
 * every byte left is visible, and when it fails the exact byte test decides.
 */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_http_parse__noCtlLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else if ((al_wrap((i + 7n)) <= n)) {
    const w = bytesU56At(s, i);
    const high = 36170086419038336n;
    if ((((w & high) === 0n) &&
      ((al_wrap(((w | high) - 9042521604759584n)) & high) === high) &&
      ((al_wrap((w + 282578800148737n)) & high) === 0n))) {
      return acr_http_parse__noCtlLoop(s, al_wrap((i + 7n)), n);
    } else {
      return (
        (!(al_truthy(acr_http_parse__ctlByteP(al_at(s, i)))))
          ? acr_http_parse__noCtlLoop(s, al_wrap((i + 1n)), n)
          : null
      );
    }
  } else if (((n >= 7n) && al_truthy(acr_http_parse__visibleAsciiWordP(bytesU56At(s, al_wrap((n - 7n))))))) {
    return true;
  } else if (al_truthy(acr_http_parse__ctlByteP(al_at(s, i)))) {
    return null;
  } else {
    return acr_http_parse__noCtlLoop(s, al_wrap((i + 1n)), n);
  }
}

/** Fast OWS left trim: skips the common single SP followed by a non-OWS byte without entering the loop. */
// local
/** @param {string} s @param {bigint} lo @param {bigint} hi @returns {bigint} */
function acr_http_parse__fastTrimLeft(s, lo, hi) {
  const lo1 = (((lo < hi) && (al_at(s, lo) === 32n)) ? al_wrap((lo + 1n)) : lo);
  if (((lo1 < hi) && (al_at(s, lo1) <= 32n))) {
    return acr_http_parse__trimLeftIdx(s, lo1, hi);
  } else {
    return lo1;
  }
}

/** Fast OWS right trim: checks the last byte before entering the loop. */
// local
/** @param {string} s @param {bigint} lo @param {bigint} hi @returns {bigint} */
function acr_http_parse__fastTrimRight(s, lo, hi) {
  if (((hi > lo) && (al_at(s, al_wrap((hi - 1n))) <= 32n))) {
    return acr_http_parse__trimRightIdx(s, lo, hi);
  } else {
    return hi;
  }
}

/**
 * Fast zero-loop RFC 9112 field-value CTL check over s[lo..hi): 1-2 SWAR 7-byte visible-ASCII tests cover
 * lengths 0..14 inline (falling back to no-ctl-loop for HTAB, obs-text, CTLs, or longer values).
 */
// local
/** @param {string} s @param {bigint} lo @param {bigint} hi @returns {boolean} */
function acr_http_parse__fastNoCtlP(s, lo, hi) {
  const vlen = al_wrap((hi - lo));
  if ((vlen <= 0n)) {
    return true;
  } else if ((vlen <= 7n)) {
    if (((hi >= 7n) && al_truthy(acr_http_parse__visibleAsciiWordP(bytesU56At(s, al_wrap((hi - 7n))))))) {
      return true;
    } else {
      return acr_http_parse__noCtlLoop(s, lo, hi);
    }
  } else if ((vlen <= 14n)) {
    if ((al_truthy(acr_http_parse__visibleAsciiWordP(bytesU56At(s, lo))) &&
      al_truthy(acr_http_parse__visibleAsciiWordP(bytesU56At(s, al_wrap((hi - 7n))))))) {
      return true;
    } else {
      return acr_http_parse__noCtlLoop(s, lo, hi);
    }
  } else {
    return acr_http_parse__noCtlLoop(s, lo, hi);
  }
}

/**
 * Validates the text after chunk-size digits: end of line, or optional SP/HTAB then a ';' extension.
 * Trailing whitespace without an extension and any junk byte are rejected (RFC 9112 7.1).
 */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {boolean} sawWs @returns {boolean} */
function acr_http_parse__chunkExtOkP(s, i, n, sawWs) {
  if ((i >= n)) {
    return al_bool((!al_truthy(sawWs)));
  } else {
    const b = al_at(s, i);
    if (((b === 32n) || (b === 9n))) {
      return acr_http_parse__chunkExtOkP(s, al_wrap((i + 1n)), n, true);
    } else if ((b === 59n)) {
      return acr_http_parse__noCtlLoop(s, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/**
 * Parses leading ASCII hex digits of a chunk-size line, returning (values size ext-bytes) or (values -1 0) on error.
 * Rejects sizes above 2^60-1 so a lenient front end and this parser can never disagree on chunk boundaries.
 */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} acc @param {bigint} digits @returns {[bigint, bigint]} */
function acr_http_parse__parseHexLoop(s, i, n, acc, digits) {
  if ((i >= n)) {
    if ((digits > 0n)) {
      return [acc, 0n];
    } else {
      return [-1n, 0n];
    }
  } else {
    const v = acr_http_parse__hexDigitVal(al_at(s, i));
    if ((v >= 0n)) {
      if ((acc > 72057594037927935n)) {
        return [-1n, 0n];
      } else {
        return acr_http_parse__parseHexLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 16n)) + v)), al_wrap((digits + 1n)));
      }
    } else if (((digits > 0n) && al_truthy(acr_http_parse__chunkExtOkP(s, i, n, null)))) {
      return [acc, al_wrap((n - i))];
    } else {
      return [-1n, 0n];
    }
  }
}

/** Parses an HTTP/1.1 chunk-size line directly from s[lo..hi) without slicing. */
// local
/** @param {string} s @param {bigint} lo @param {bigint} hi @returns {[bigint, bigint]} */
function acr_http_parse__parseHexIntExtRange(s, lo, hi) {
  if ((lo >= hi)) {
    return [-1n, 0n];
  } else {
    return acr_http_parse__parseHexLoop(s, lo, hi, 0n, 0n);
  }
}

/** Parses an HTTP/1.1 chunk-size line strictly (1*HEXDIG with an optional ';ext'), returning (values size ext-bytes). */
// local
/** @param {string} s @returns {[bigint, bigint]} */
function acr_http_parse__parseHexIntExt(s) {
  return acr_http_parse__parseHexIntExtRange(s, 0n, al_len(s));
}

/** Encodes a single 0..15 nibble into its lowercase ASCII hex byte string. */
// local
/** @param {bigint} d @returns {string} */
function acr_http_parse__nibbleToHex(d) {
  return bytesByte(((d < 10n) ? al_wrap((48n + d)) : al_wrap((87n + d))));
}

/** Builds reversed lowercase hex digit chunks for positive integer n. */
// local
/** @param {bigint} n @param {readonly string[]} acc @returns {string} */
function acr_http_parse__intToHexLoop(n, acc) {
  if ((n === 0n)) {
    return bytesConcat(acc);
  } else {
    return acr_http_parse__intToHexLoop(al_div(n, 16n), cons(acr_http_parse__nibbleToHex(al_mod(n, 16n)), acc));
  }
}

/** Formats a non-negative integer as a lowercase hexadecimal string. */
/** @param {bigint} n @returns {string} */
function acr_http_parse__intToHex(n) {
  if ((n <= 0n)) {
    return "0";
  } else {
    return acr_http_parse__intToHexLoop(n, null);
  }
}

/** Returns t if string s begins with prefix. */
/** @param {string} s @param {string} prefix @returns {boolean} */
function acr_http_parse__startsWithP(s, prefix) {
  const ns = al_len(s);
  const np = al_len(prefix);
  return ((np <= ns) ? stringEqAt(s, 0n, prefix) : null);
}

/** Returns the standard HTTP/1.1 reason phrase for status code. */
// local
/** @param {bigint} code @returns {string} */
function acr_http_parse__statusReason(code) {
  switch (code) {
    case 200n:
    {
      return "OK";
    }
    case 201n:
    {
      return "Created";
    }
    case 202n:
    {
      return "Accepted";
    }
    case 204n:
    {
      return "No Content";
    }
    case 301n:
    {
      return "Moved Permanently";
    }
    case 302n:
    {
      return "Found";
    }
    case 304n:
    {
      return "Not Modified";
    }
    case 307n:
    {
      return "Temporary Redirect";
    }
    case 308n:
    {
      return "Permanent Redirect";
    }
    case 400n:
    {
      return "Bad Request";
    }
    case 401n:
    {
      return "Unauthorized";
    }
    case 403n:
    {
      return "Forbidden";
    }
    case 404n:
    {
      return "Not Found";
    }
    case 405n:
    {
      return "Method Not Allowed";
    }
    case 408n:
    {
      return "Request Timeout";
    }
    case 409n:
    {
      return "Conflict";
    }
    case 413n:
    {
      return "Content Too Large";
    }
    case 422n:
    {
      return "Unprocessable Content";
    }
    case 429n:
    {
      return "Too Many Requests";
    }
    case 431n:
    {
      return "Request Header Fields Too Large";
    }
    case 500n:
    {
      return "Internal Server Error";
    }
    case 501n:
    {
      return "Not Implemented";
    }
    case 502n:
    {
      return "Bad Gateway";
    }
    case 503n:
    {
      return "Service Unavailable";
    }
    case 504n:
    {
      return "Gateway Timeout";
    }
    default:
    {
      return "OK";
    }
  }
}

/** Returns a pre-formatted HTTP/1.1 status line for common status codes, or formats one on demand. */
/** @param {bigint} code @returns {string} */
function acr_http_parse__formatStatusLine(code) {
  switch (code) {
    case 200n:
    {
      return "HTTP/1.1 200 OK\r\n";
    }
    case 201n:
    {
      return "HTTP/1.1 201 Created\r\n";
    }
    case 202n:
    {
      return "HTTP/1.1 202 Accepted\r\n";
    }
    case 204n:
    {
      return "HTTP/1.1 204 No Content\r\n";
    }
    case 301n:
    {
      return "HTTP/1.1 301 Moved Permanently\r\n";
    }
    case 302n:
    {
      return "HTTP/1.1 302 Found\r\n";
    }
    case 304n:
    {
      return "HTTP/1.1 304 Not Modified\r\n";
    }
    case 400n:
    {
      return "HTTP/1.1 400 Bad Request\r\n";
    }
    case 401n:
    {
      return "HTTP/1.1 401 Unauthorized\r\n";
    }
    case 403n:
    {
      return "HTTP/1.1 403 Forbidden\r\n";
    }
    case 404n:
    {
      return "HTTP/1.1 404 Not Found\r\n";
    }
    case 405n:
    {
      return "HTTP/1.1 405 Method Not Allowed\r\n";
    }
    case 413n:
    {
      return "HTTP/1.1 413 Content Too Large\r\n";
    }
    case 431n:
    {
      return "HTTP/1.1 431 Request Header Fields Too Large\r\n";
    }
    case 500n:
    {
      return "HTTP/1.1 500 Internal Server Error\r\n";
    }
    case 503n:
    {
      return "HTTP/1.1 503 Service Unavailable\r\n";
    }
    default:
    {
      const c = (((code >= 100n) && (code <= 999n)) ? code : 200n);
      return ("HTTP/1.1 " + al_str(c) + " " + acr_http_parse__statusReason(c) + "\r\n");
    }
  }
}

/**
 * Folds A-Z onto a-z in every lane of w, a 7-byte word of ASCII bytes (high bits clear): adding 0x3F sets a
 * lane's high bit exactly when it is at least 0x41 and adding 0x25 exactly when it is above 0x5A, and no lane
 * carries into the next, so the lanes that differ there are the uppercase letters, which gain 0x20.
 */
// local
/** @param {bigint} w @returns {bigint} */
function acr_http_parse__asciiLowerWord(w) {
  return (w | (((al_wrap((w + 17802464409370431n)) ^ al_wrap((w + 10455415605503269n))) & 36170086419038336n) >> 2n));
}

/**
 * Case-insensitive ASCII equality check of raw[lo..hi) against lowercase literal target, 7 bytes at a time while
 * the raw bytes are ASCII (only A-Z fold, as in the byte step).
 */
// local
/** @param {string} raw @param {bigint} lo @param {string} target @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_http_parse__eqCiSliceLoop(raw, lo, target, i, n) {
  if ((i >= n)) {
    return true;
  } else if (((al_wrap((i + 7n)) <= n) && ((bytesU56At(raw, al_wrap((lo + i))) & 36170086419038336n) === 0n))) {
    return (
      (acr_http_parse__asciiLowerWord(bytesU56At(raw, al_wrap((lo + i)))) === bytesU56At(target, i))
        ? acr_http_parse__eqCiSliceLoop(raw, lo, target, al_wrap((i + 7n)), n)
        : null
    );
  } else {
    const b0 = al_at(raw, al_wrap((lo + i)));
    const b = (((b0 >= 65n) && (b0 <= 90n)) ? al_wrap((b0 + 32n)) : b0);
    return (
      (b === al_at(target, i))
        ? acr_http_parse__eqCiSliceLoop(raw, lo, target, al_wrap((i + 1n)), n)
        : null
    );
  }
}

/** Returns t if raw[lo..hi) equals lowercase ASCII string target case-insensitively. */
// local
/** @param {string} raw @param {bigint} lo @param {bigint} hi @param {string} target @returns {boolean} */
function acr_http_parse__eqCiSliceP(raw, lo, hi, target) {
  const n = al_len(target);
  return (
    (al_wrap((hi - lo)) === n)
      ? al_or(stringEqAt(raw, lo, target), () => acr_http_parse__eqCiSliceLoop(raw, lo, target, 0n, n))
      : null
  );
}

/**
 * Case-insensitive match of field-name bytes raw[lo..lo+n) against target, a lowercase name of letters and '-' of
 * length n. OR-ing 0x20 folds an ASCII letter onto its lowercase form and keeps '-'; the only other byte that
 * folds onto either is CR (onto '-'), and a field name never holds one, so folded 4-byte words compare exactly.
 */
// local
/** @param {string} raw @param {bigint} lo @param {string} target @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_http_parse__ciNameEqLoop(raw, lo, target, i, n) {
  if ((al_wrap((i + 4n)) <= n)) {
    return (
      ((bytesU32At(raw, al_wrap((lo + i))) | 538976288n) === bytesU32At(target, i))
        ? acr_http_parse__ciNameEqLoop(raw, lo, target, al_wrap((i + 4n)), n)
        : null
    );
  } else if ((i < n)) {
    return (
      ((al_at(raw, al_wrap((lo + i))) | 32n) === al_at(target, i))
        ? acr_http_parse__ciNameEqLoop(raw, lo, target, al_wrap((i + 1n)), n)
        : null
    );
  } else {
    return true;
  }
}

/** Returns target when field name raw[lo..lo+len(target)) equals it case-insensitively (see ci-name-eq-loop). */
// local
/** @param {string} raw @param {bigint} lo @param {string} target @returns {(string | null)} */
function acr_http_parse__ciNameMatch(raw, lo, target) {
  if (al_truthy(acr_http_parse__ciNameEqLoop(raw, lo, target, 0n, al_len(target)))) {
    return target;
  } else {
    return null;
  }
}

/**
 * Recognizes common field-name tokens in place, avoiding a token scan or a lowercase copy. The caller passes a
 * name range with no CR, as ci-name-eq-loop requires; a matched name proves token syntax.
 */
// local
/** @param {string} raw @param {bigint} lo @param {bigint} hi @returns {(string | null)} */
function acr_http_parse__commonHeaderName(raw, lo, hi) {
  switch (al_wrap((hi - lo))) {
    case 4n:
    {
      return acr_http_parse__ciNameMatch(raw, lo, "host");
    }
    case 6n:
    {
      const b = (al_at(raw, lo) | 32n);
      if ((b === 97n)) {
        return acr_http_parse__ciNameMatch(raw, lo, "accept");
      } else if ((b === 99n)) {
        return acr_http_parse__ciNameMatch(raw, lo, "cookie");
      } else if ((b === 111n)) {
        return acr_http_parse__ciNameMatch(raw, lo, "origin");
      } else {
        return null;
      }
    }
    case 7n:
    {
      const b = (al_at(raw, lo) | 32n);
      if ((b === 114n)) {
        return acr_http_parse__ciNameMatch(raw, lo, "referer");
      } else if ((b === 117n)) {
        return acr_http_parse__ciNameMatch(raw, lo, "upgrade");
      } else {
        return null;
      }
    }
    case 10n:
    {
      const b = (al_at(raw, lo) | 32n);
      if ((b === 99n)) {
        return acr_http_parse__ciNameMatch(raw, lo, "connection");
      } else if ((b === 117n)) {
        return acr_http_parse__ciNameMatch(raw, lo, "user-agent");
      } else if ((b === 115n)) {
        return acr_http_parse__ciNameMatch(raw, lo, "set-cookie");
      } else {
        return null;
      }
    }
    case 12n:
    {
      const b = (al_at(raw, lo) | 32n);
      if ((b === 99n)) {
        return acr_http_parse__ciNameMatch(raw, lo, "content-type");
      } else if ((b === 120n)) {
        return acr_http_parse__ciNameMatch(raw, lo, "x-request-id");
      } else {
        return null;
      }
    }
    case 13n:
    {
      const b = (al_at(raw, lo) | 32n);
      if ((b === 97n)) {
        return acr_http_parse__ciNameMatch(raw, lo, "authorization");
      } else if ((b === 99n)) {
        return acr_http_parse__ciNameMatch(raw, lo, "cache-control");
      } else {
        return null;
      }
    }
    case 14n:
    {
      return acr_http_parse__ciNameMatch(raw, lo, "content-length");
    }
    case 15n:
    {
      const b = (al_at(raw, lo) | 32n);
      if ((b === 97n)) {
        return acr_http_parse__ciNameMatch(raw, lo, "accept-encoding");
      } else if ((b === 120n)) {
        return acr_http_parse__ciNameMatch(raw, lo, "x-forwarded-for");
      } else {
        return null;
      }
    }
    case 17n:
    {
      return acr_http_parse__ciNameMatch(raw, lo, "transfer-encoding");
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Returns t if byte b is an RFC 9110 tchar (field-name and method token constituent): ALPHA, DIGIT and
 * !#$%&'*+-.^_`|~, tested by byte range so a letter costs two or three compares.
 */
// local
/** @param {bigint} b @returns {boolean} */
function acr_http_parse__tcharP(b) {
  if ((b >= 97n)) {
    return (al_bool((b <= 122n)) || (al_bool((b === 124n)) || al_bool((b === 126n))));
  } else if ((b >= 65n)) {
    return (
      al_bool((b <= 90n)) ||
      (al_bool((b === 94n)) || (al_bool((b === 95n)) || al_bool((b === 96n))))
    );
  } else if ((b >= 48n)) {
    return al_bool((b <= 57n));
  } else {
    return (
      al_bool((b === 45n)) ||
      (
        al_bool((b === 46n)) ||
        (
          al_bool((b === 33n)) ||
          (
            al_bool((b === 35n)) ||
            (
              al_bool((b === 36n)) ||
              (
                al_bool((b === 37n)) ||
                (
                  al_bool((b === 38n)) ||
                  (al_bool((b === 39n)) || (al_bool((b === 42n)) || al_bool((b === 43n))))
                )
              )
            )
          )
        )
      )
    );
  }
}

/**
 * Returns t if every byte of s[i..n) is a tchar. Letters (OR-ing 0x20 folds exactly A-Z onto a-z) and '-',
 * nearly every field-name byte, are tested inline before the full tchar-p class test.
 */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_http_parse__tokenLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    const b = al_at(s, i);
    const f = (b | 32n);
    return (
      al_truthy((((f >= 97n) && (f <= 122n)) ? true : ((b === 45n) ? true : acr_http_parse__tcharP(b))))
        ? acr_http_parse__tokenLoop(s, al_wrap((i + 1n)), n)
        : null
    );
  }
}

/** Returns t if s[lo..hi) is a non-empty RFC 9110 token. */
// local
/** @param {string} s @param {bigint} lo @param {bigint} hi @returns {boolean} */
function acr_http_parse__tokenRangeP(s, lo, hi) {
  return ((lo < hi) ? acr_http_parse__tokenLoop(s, lo, hi) : null);
}

/** Validate unknown field names before normalizing; a known name already proves token syntax. */
// local
/** @param {string} raw @param {bigint} lo @param {bigint} hi @returns {(string | null)} */
function acr_http_parse__parseHeaderName(raw, lo, hi) {
  const known = acr_http_parse__commonHeaderName(raw, lo, hi);
  if (al_truthy(known)) {
    return known;
  } else if (al_truthy(acr_http_parse__tokenRangeP(raw, lo, hi))) {
    return acr_http_parse__asciiLower(al_sub(raw, lo, hi));
  } else {
    return null;
  }
}

/** Returns t if s[i..n) has no byte that could split a request line (SP, HTAB, CTL, or DEL). */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_http_parse__atomLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else if (al_truthy((() => {
    const b = al_at(s, i);
    return (al_bool((b <= 32n)) || al_bool((b === 127n)));
  })())) {
    return null;
  } else {
    return acr_http_parse__atomLoop(s, al_wrap((i + 1n)), n);
  }
}

/** Returns t if s is non-empty and safe to place between spaces of an HTTP request line or in Host. */
/** @param {string} s @returns {boolean} */
function acr_http_parse__wireAtomP(s) {
  return (stringp(s) ? ((al_len(s) > 0n) ? acr_http_parse__atomLoop(s, 0n, al_len(s)) : null) : null);
}

/** Returns t if every LF found in s at or after pos is directly preceded by CR. */
// local
/** @param {string} s @param {bigint} pos @returns {boolean} */
function acr_http_parse__lfPairedLoop(s, pos) {
  const i = bytesFindByte(s, pos, 10n);
  if ((i < 0n)) {
    return true;
  } else if (((i === 0n) || (!(al_at(s, al_wrap((i - 1n))) === 13n)))) {
    return null;
  } else {
    return acr_http_parse__lfPairedLoop(s, al_wrap((i + 1n)));
  }
}

/** Returns t if every CR found in s[pos..n) is directly followed by LF. */
// local
/** @param {string} s @param {bigint} pos @param {bigint} n @returns {boolean} */
function acr_http_parse__crPairedLoop(s, pos, n) {
  const i = bytesFindByte(s, pos, 13n);
  if ((i < 0n)) {
    return true;
  } else if (((al_wrap((i + 1n)) >= n) || (!(al_at(s, al_wrap((i + 1n))) === 10n)))) {
    return null;
  } else {
    return acr_http_parse__crPairedLoop(s, al_wrap((i + 1n)), n);
  }
}

/**
 * Returns t if a request head has no NUL byte and no bare CR or bare LF, so every recipient that
 * honors bare LF line ends or NUL truncation sees exactly the same field lines as this parser.
 */
// local
/** @param {string} blk @returns {boolean} */
function acr_http_parse__headFramingOkP(blk) {
  return (
    (bytesFindByte(blk, 0n, 0n) < 0n)
      ? (
        al_truthy(acr_http_parse__crPairedLoop(blk, 0n, al_len(blk)))
          ? acr_http_parse__lfPairedLoop(blk, 0n)
          : null
      )
      : null
  );
}

/** Prefixes ", " separators onto duplicate field values given newest-first, yielding arrival order. */
// local
/** @param {readonly string[]} revExtras @param {readonly string[]} acc @returns {readonly string[]} */
function acr_http_parse__dupChunksLoop(revExtras, acc) {
  if ((revExtras === null)) {
    return acc;
  } else {
    return acr_http_parse__dupChunksLoop(tail(revExtras), cons(", ", cons(head(revExtras), acc)));
  }
}

/**
 * Rewrites each duplicated field in acc to its values joined by ", " in arrival order; Set-Cookie becomes
 * a list instead, since a cookie's Expires attribute holds a comma (RFC 9110 5.3).
 */
// local
/** @param {AcrHttpParse__HttpHeaders} acc @param {ReadonlyMap<string, readonly string[]>} dups @param {readonly string[]} keys @returns {AcrHttpParse__HttpHeaders} */
function acr_http_parse__mergeDupsLoop(acc, dups, keys) {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    const cur = (acc.get(k) ?? null);
    const first = (stringp(cur) ? cur : "");
    const nv = (
      al_equal(k, "set-cookie")
        ? cons(first, reverse((dups.get(k) ?? null)))
        : bytesConcat(cons(first, acr_http_parse__dupChunksLoop((dups.get(k) ?? null), null)))
    );
    return acr_http_parse__mergeDupsLoop(mapPut(acc, k, nv), dups, tail(keys));
  }
}

/**
 * Parses header lines from raw[pos..n) into a map keyed by interned lowercase names, joining repeated
 * fields as merge-dups-loop does. Allocate the duplicate buffer only when a field repeats.
 * The first CR must be followed by LF within the range; token and value checks reject bare LF and
 * obs-fold. The final field line ends at n because the caller has already found the head delimiter.
 */
// local
/** @param {string} raw @param {bigint} pos @param {bigint} n @param {AcrHttpParse__HttpHeaders} acc @param {(ReadonlyMap<string, readonly string[]> | null)} dups @param {boolean} rejectDupHost @returns {(AcrHttpParse__HttpHeaders | null)} */
function acr_http_parse__parseHeadersLoop(raw, pos, n, acc, dups, rejectDupHost) {
  if ((pos >= n)) {
    if ((dups === null)) {
      return acc;
    } else {
      return acr_http_parse__mergeDupsLoop(acc, dups, mapKeys(dups));
    }
  } else {
    const cr = bytesFindByte(raw, pos, 13n);
    const eol = (((cr >= 0n) && (cr < n)) ? cr : n);
    const nextPos = al_wrap((eol + 2n));
    if (((eol < n) && ((al_wrap((eol + 1n)) >= n) || (!(al_at(raw, al_wrap((eol + 1n))) === 10n))))) {
      return null;
    } else if ((eol === pos)) {
      return acr_http_parse__parseHeadersLoop(raw, nextPos, n, acc, dups, rejectDupHost);
    } else {
      const colon = bytesFindByte(raw, pos, 58n);
      const k = (((colon > pos) && (colon < eol)) ? acr_http_parse__parseHeaderName(raw, pos, colon) : null);
      if (((k === null) || (!(al_truthy(acr_http_parse__fastNoCtlP(raw, al_wrap((colon + 1n)), eol)))))) {
        return null;
      } else {
        const vlo = acr_http_parse__fastTrimLeft(raw, al_wrap((colon + 1n)), eol);
        const vhi = acr_http_parse__fastTrimRight(raw, vlo, eol);
        const v = ((vlo >= vhi) ? "" : ((al_equal(k, "connection") &&
          (al_wrap((vhi - vlo)) === 10n) &&
          al_truthy(stringEqAt(raw, vlo, "keep-alive"))) ? "keep-alive" : ((al_equal(k, "connection") &&
          (al_wrap((vhi - vlo)) === 5n) &&
          al_truthy(stringEqAt(raw, vlo, "close"))) ? "close" : al_sub(raw, vlo, vhi))));
        if (((acc.get(k) ?? null) === null)) {
          return acr_http_parse__parseHeadersLoop(raw, nextPos, n, mapPut(acc, k, v), dups, rejectDupHost);
        } else if ((al_truthy(rejectDupHost) && al_equal(k, "host"))) {
          return null;
        } else {
          const extras = ((dups === null) ? new Map() : dups);
          return acr_http_parse__parseHeadersLoop(raw, nextPos, n, acc, mapPut(extras, k, cons(v, (extras.get(k) ?? null))), rejectDupHost);
        }
      }
    }
  }
}

/** Returns a canonical static method string when raw[lo..hi) matches a common HTTP method. */
// local
/** @param {string} raw @param {bigint} lo @param {bigint} hi @returns {string} */
function acr_http_parse__internMethod(raw, lo, hi) {
  const n = al_wrap((hi - lo));
  if (((n === 3n) && al_truthy(stringEqAt(raw, lo, "GET")))) {
    return "GET";
  } else if (((n === 4n) && al_truthy(stringEqAt(raw, lo, "POST")))) {
    return "POST";
  } else if (((n === 4n) && al_truthy(stringEqAt(raw, lo, "HEAD")))) {
    return "HEAD";
  } else if (((n === 3n) && al_truthy(stringEqAt(raw, lo, "PUT")))) {
    return "PUT";
  } else if (((n === 6n) && al_truthy(stringEqAt(raw, lo, "DELETE")))) {
    return "DELETE";
  } else {
    return al_sub(raw, lo, hi);
  }
}

/** Returns the canonical static string for common HTTP methods so router dispatch matches by pointer identity. */
/** @param {string} m @returns {string} */
function acr_http_parse__httpInternMethod(m) {
  if (al_equal(m, "GET")) {
    return "GET";
  } else if (al_equal(m, "POST")) {
    return "POST";
  } else if (al_equal(m, "HEAD")) {
    return "HEAD";
  } else if (al_equal(m, "PUT")) {
    return "PUT";
  } else if (al_equal(m, "DELETE")) {
    return "DELETE";
  } else {
    return m;
  }
}

/** Exported exact RFC 9112 CTL check over s[lo..hi) (cold fallback when inline SWAR check sees non-visible bytes). */
/** @param {string} s @param {bigint} lo @param {bigint} hi @returns {boolean} */
function acr_http_parse__httpNoCtlP(s, lo, hi) {
  return acr_http_parse__noCtlLoop(s, lo, hi);
}

/** Exported OWS left trim over s[lo..hi) (cold fallback for multi-space or HTAB values). */
/** @param {string} s @param {bigint} lo @param {bigint} hi @returns {bigint} */
function acr_http_parse__httpTrimLeft(s, lo, hi) {
  return acr_http_parse__trimLeftIdx(s, lo, hi);
}

/** Exported OWS right trim over s[lo..hi) (cold fallback for trailing OWS values). */
/** @param {string} s @param {bigint} lo @param {bigint} hi @returns {bigint} */
function acr_http_parse__httpTrimRight(s, lo, hi) {
  return acr_http_parse__trimRightIdx(s, lo, hi);
}

/** Exported common prefix length over a[i..n) and b[i..n) (cold fallback when last byte of varied value matches). */
/** @param {string} a @param {string} b @param {bigint} i @param {bigint} n @returns {bigint} */
function acr_http_parse__httpCommonPrefixLen(a, b, i, n) {
  return acr_http_parse__commonPrefixLen(a, b, i, n);
}

/** Returns a canonical static HTTP version string when raw[lo..hi) matches HTTP/1.1 or HTTP/1.0. */
// local
/** @param {string} raw @param {bigint} lo @param {bigint} hi @returns {string} */
function acr_http_parse__internVersion(raw, lo, hi) {
  const n = al_wrap((hi - lo));
  if (((n === 8n) && al_truthy(stringEqAt(raw, lo, "HTTP/1.1")))) {
    return "HTTP/1.1";
  } else if (((n === 8n) && al_truthy(stringEqAt(raw, lo, "HTTP/1.0")))) {
    return "HTTP/1.0";
  } else {
    return al_sub(raw, lo, hi);
  }
}

/** Returns t if raw[lo..hi) is "HTTP/1." followed by a single minor-version digit. */
// local
/** @param {string} raw @param {bigint} lo @param {bigint} hi @returns {boolean} */
function acr_http_parse__http1VersionRangeP(raw, lo, hi) {
  return (
    (al_wrap((hi - lo)) === 8n)
      ? (
        al_truthy(stringEqAt(raw, lo, "HTTP/1."))
          ? (() => {
            const d = al_at(raw, al_wrap((lo + 7n)));
            return (al_bool((d >= 48n)) && al_bool((d <= 57n)));
          })()
          : null
      )
      : null
  );
}

/** Validate the bounded request target while finding its first '?'. Return end when there is no query. */
// local
/** @param {string} raw @param {bigint} pos @param {bigint} end @returns {bigint} */
function acr_http_parse__requestQueryOffset(raw, pos, end) {
  if ((pos >= end)) {
    return end;
  } else {
    const b = al_at(raw, pos);
    if (((b <= 32n) || (b === 127n))) {
      return -1n;
    } else if ((b === 63n)) {
      if (al_truthy(acr_http_parse__atomLoop(raw, al_wrap((pos + 1n)), end))) {
        return pos;
      } else {
        return -1n;
      }
    } else {
      return acr_http_parse__requestQueryOffset(raw, al_wrap((pos + 1n)), end);
    }
  }
}

/**
 * Returns old when raw[lo..hi) repeats its bytes, else a fresh copy of that range, so a request target that
 * repeats the previous one on the connection shares its string and needs no record update.
 */
// local
/** @param {string} raw @param {bigint} lo @param {bigint} hi @param {string} old @returns {string} */
function acr_http_parse__reuseRange(raw, lo, hi, old) {
  if (((al_len(old) === al_wrap((hi - lo))) && al_truthy(stringEqAt(raw, lo, old)))) {
    return old;
  } else {
    return al_sub(raw, lo, hi);
  }
}

/**
 * The fixed-width HTTP version places the second space without scanning the target twice.
 * Common methods prove their token by matching the literal; other methods still need validation.
 * old-path and old-query are the previous request's target parts ("" when none), reused when repeated.
 */
// local
/** @param {string} raw @param {bigint} start @param {bigint} n @param {string} oldPath @param {string} oldQuery @returns {AcrHttpParse__ReqLine} */
function acr_http_parse__parseRequestLineRange(raw, start, n, oldPath, oldQuery) {
  const known = (al_truthy(stringEqAt(raw, start, "GET ")) ? "GET" : (al_truthy(stringEqAt(raw, start, "POST ")) ? "POST" : (al_truthy(stringEqAt(raw, start, "HEAD ")) ? "HEAD" : (al_truthy(stringEqAt(raw, start, "PUT ")) ? "PUT" : null))));
  const sp1 = ((known === null) ? bytesFindByte(raw, start, 32n) : al_wrap((start + al_len(known))));
  const tlo = al_wrap((sp1 + 1n));
  const sp2 = al_wrap((n - 9n));
  if ((!((sp1 > start) &&
    (tlo < sp2) &&
    (al_at(raw, sp2) === 32n) &&
    (al_truthy(known) || al_truthy(acr_http_parse__tokenRangeP(raw, start, sp1))) &&
    al_truthy(acr_http_parse__http1VersionRangeP(raw, al_wrap((sp2 + 1n)), n))))) {
    return [sym("err"), "bad request line", "", "", ""];
  } else {
    const qidx = acr_http_parse__requestQueryOffset(raw, tlo, sp2);
    if ((qidx < 0n)) {
      return [sym("err"), "bad request line", "", "", ""];
    } else {
      return [
        sym("ok"),
        ((known === null) ? acr_http_parse__internMethod(raw, start, sp1) : known),
        acr_http_parse__reuseRange(raw, tlo, qidx, oldPath),
        ((qidx === sp2) ? "" : acr_http_parse__reuseRange(raw, al_wrap((qidx + 1n)), sp2, oldQuery)),
        (() => {
          switch (al_at(raw, al_wrap((n - 1n)))) {
            case 49n:
            {
              return "HTTP/1.1";
            }
            case 48n:
            {
              return "HTTP/1.0";
            }
            default:
            {
              return al_sub(raw, al_wrap((sp2 + 1n)), n);
            }
          }
        })()
      ];
    }
  }
}

/** Returns t if s[lo..hi) is an exact 3-digit HTTP status code in 100..999. */
// local
/** @param {string} s @param {bigint} lo @param {bigint} hi @returns {boolean} */
function acr_http_parse__statusCodeDigitsP(s, lo, hi) {
  return (
    (al_wrap((hi - lo)) === 3n)
      ? (() => {
        const d0 = al_at(s, lo);
        const d1 = al_at(s, al_wrap((lo + 1n)));
        const d2 = al_at(s, al_wrap((lo + 2n)));
        return (
          al_bool((d0 >= 49n)) &&
          (
            al_bool((d0 <= 57n)) &&
            (
              al_bool((d1 >= 48n)) &&
              (al_bool((d1 <= 57n)) && (al_bool((d2 >= 48n)) && al_bool((d2 <= 57n))))
            )
          )
        );
      })()
      : null
  );
}

/** Parses an HTTP/1.x status line strictly into #('ok version status reason) or #('err detail 0 ""). */
/** @param {string} line @returns {AcrHttpParse__StatusLine} */
function acr_http_parse__parseStatusLine(line) {
  const n = al_len(line);
  const sp1 = bytesFindByte(line, 0n, 32n);
  if (((sp1 <= 0n) || (!(al_truthy(acr_http_parse__http1VersionRangeP(line, 0n, sp1)))))) {
    return [sym("err"), "bad status line", 0n, ""];
  } else {
    const sp2 = bytesFindByte(line, al_wrap((sp1 + 1n)), 32n);
    const codeLo = al_wrap((sp1 + 1n));
    const codeHi = ((sp2 >= 0n) ? sp2 : n);
    const rlo = ((sp2 >= 0n) ? al_wrap((sp2 + 1n)) : n);
    if (((!(al_truthy(acr_http_parse__statusCodeDigitsP(line, codeLo, codeHi)))) ||
      (!(al_truthy(acr_http_parse__noCtlLoop(line, rlo, n)))))) {
      return [sym("err"), "invalid status code", 0n, ""];
    } else {
      const code = al_wrap((al_wrap((al_wrap((al_at(line, codeLo) - 48n)) * 100n)) + al_wrap((al_wrap((al_wrap((al_at(line, al_wrap((codeLo + 1n))) - 48n)) * 10n)) + al_wrap((al_at(line, al_wrap((codeLo + 2n))) - 48n))))));
      return [
        sym("ok"),
        acr_http_parse__internVersion(line, 0n, sp1),
        code,
        ((rlo < n) ? al_sub(line, rlo, n) : "")
      ];
    }
  }
}

/** Scans comma-separated HTTP header tokens in val[pos..n) for an exact case-insensitive match to target-lower. */
// local
/** @param {string} val @param {bigint} pos @param {bigint} n @param {string} targetLower @returns {boolean} */
function acr_http_parse__headerHasTokenCiLoop(val, pos, n, targetLower) {
  if ((pos >= n)) {
    return null;
  } else {
    const comma = bytesFindByte(val, pos, 44n);
    const segEnd = ((comma >= 0n) ? comma : n);
    const lo = acr_http_parse__trimLeftIdx(val, pos, segEnd);
    const hi = acr_http_parse__trimRightIdx(val, lo, segEnd);
    if (al_truthy(acr_http_parse__eqCiSliceP(val, lo, hi, targetLower))) {
      return true;
    } else if ((comma < 0n)) {
      return null;
    } else {
      return acr_http_parse__headerHasTokenCiLoop(val, al_wrap((comma + 1n)), n, targetLower);
    }
  }
}

/** Returns t if comma-separated HTTP header value val contains exact token target-lower (case-insensitive). */
// local
/** @param {string} val @param {string} targetLower @returns {boolean} */
function acr_http_parse__headerHasTokenCiP(val, targetLower) {
  return acr_http_parse__headerHasTokenCiLoop(val, 0n, al_len(val), targetLower);
}

/** Determines whether an HTTP connection should be kept alive given version and lowercased headers. */
// local
/** @param {string} version @param {AcrHttpParse__HttpHeaders} headers @returns {boolean} */
function acr_http_parse__shouldKeepAliveP(version, headers) {
  const conn0 = (headers.get("connection") ?? null);
  const conn = (stringp(conn0) ? conn0 : "");
  if (((conn === null) || (al_len(conn) === 0n))) {
    return al_bool((!(al_equal(version, "HTTP/1.0"))));
  } else if ((al_equal(conn, "keep-alive") || al_equal(conn, "Keep-Alive"))) {
    return true;
  } else if ((al_equal(conn, "close") || al_equal(conn, "Close"))) {
    return null;
  } else if (al_truthy(acr_http_parse__headerHasTokenCiP(conn, "close"))) {
    return null;
  } else if (al_equal(version, "HTTP/1.0")) {
    return acr_http_parse__headerHasTokenCiP(conn, "keep-alive");
  } else {
    return true;
  }
}

/**
 * Accepts URI unreserved and sub-delimiter bytes (ALPHA, DIGIT, -._~ and !$&'()*+,;=), tested by byte range;
 * duplicate Host lines are rejected separately.
 */
// local
/** @param {bigint} b @returns {boolean} */
function acr_http_parse__hostNameByteP(b) {
  if ((b >= 97n)) {
    return (al_bool((b <= 122n)) || al_bool((b === 126n)));
  } else if ((b >= 65n)) {
    return (al_bool((b <= 90n)) || al_bool((b === 95n)));
  } else if ((b >= 48n)) {
    return (al_bool((b <= 57n)) || (al_bool((b === 59n)) || al_bool((b === 61n))));
  } else {
    return (
      al_bool((b === 45n)) ||
      (
        al_bool((b === 46n)) ||
        (al_bool((b === 33n)) || (al_bool((b === 36n)) || (al_bool((b >= 38n)) && al_bool((b <= 44n)))))
      )
    );
  }
}

/** Validates a URI registered name in place, including well-formed percent escapes. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_http_parse__hostNameLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    const b = al_at(s, i);
    if (al_truthy(acr_http_parse__hostNameByteP(b))) {
      return acr_http_parse__hostNameLoop(s, al_wrap((i + 1n)), n);
    } else if ((b === 37n)) {
      return (
        (al_wrap((i + 2n)) < n)
          ? (
            (acr_http_parse__hexDigitVal(al_at(s, al_wrap((i + 1n)))) >= 0n)
              ? (
                (acr_http_parse__hexDigitVal(al_at(s, al_wrap((i + 2n)))) >= 0n)
                  ? acr_http_parse__hostNameLoop(s, al_wrap((i + 3n)), n)
                  : null
              )
              : null
          )
          : null
      );
    } else {
      return null;
    }
  }
}

/** Checks a URI port's decimal syntax without imposing a machine-integer limit on the grammar. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_http_parse__hostPortLoop(s, i, n) {
  return (
    (i >= n)
      ? true
      : (() => {
        const b = al_at(s, i);
        return (
          (b >= 48n)
            ? ((b <= 57n) ? acr_http_parse__hostPortLoop(s, al_wrap((i + 1n)), n) : null)
            : null
        );
      })()
  );
}

/** Checks the nonempty address suffix of an IPvFuture literal. */
// local
/** @param {string} s @param {bigint} i @param {bigint} end @returns {boolean} */
function acr_http_parse__hostFutureAddressLoop(s, i, end) {
  return (
    (i >= end)
      ? true
      : (() => {
        const b = al_at(s, i);
        return (
          al_truthy(al_or(acr_http_parse__hostNameByteP(b), () => al_bool((b === 58n))))
            ? acr_http_parse__hostFutureAddressLoop(s, al_wrap((i + 1n)), end)
            : null
        );
      })()
  );
}

/** Checks the hex version before the separating dot in a bracketed IPvFuture literal. */
// local
/** @param {string} s @param {bigint} i @param {bigint} end @returns {boolean} */
function acr_http_parse__hostFutureVersionLoop(s, i, end) {
  return (
    (i < end)
      ? (() => {
        const b = al_at(s, i);
        if ((acr_http_parse__hexDigitVal(b) >= 0n)) {
          return acr_http_parse__hostFutureVersionLoop(s, al_wrap((i + 1n)), end);
        } else if ((b === 46n)) {
          return (
            (i > 2n)
              ? (
                (al_wrap((i + 1n)) < end)
                  ? acr_http_parse__hostFutureAddressLoop(s, al_wrap((i + 1n)), end)
                  : null
              )
              : null
          );
        } else {
          return null;
        }
      })()
      : null
  );
}

/** Reuses TLS's IPv6 parser via exact IP identity matching rather than accepting malformed literals. */
// local
/** @param {string} s @param {bigint} end @returns {boolean} */
function acr_http_parse__hostIpLiteralP(s, end) {
  const first = al_at(s, 1n);
  if (((first === 86n) || (first === 118n))) {
    return acr_http_parse__hostFutureVersionLoop(s, 2n, end);
  } else {
    const literal = al_sub(s, 0n, al_wrap((end + 1n)));
    return (
      (bytesFindByte(literal, 1n, 58n) >= 0n)
        ? tls.acrTlsHostnameMatch(literal, [literal], "", true)
        : null
    );
  }
}

/** Detects an explicit target authority, for which an empty Host field is not valid. */
// local
/** @param {string} method @param {string} path @returns {boolean} */
function acr_http_parse__targetAuthorityP(method, path) {
  return (
    al_equal(method, "CONNECT")
      ? true
      : (
        (!(al_truthy(acr_http_parse__startsWithP(path, "/"))))
          ? (() => {
            const colon = bytesFindByte(path, 0n, 58n);
            const first = al_wrap((colon + 3n));
            return (
              (colon > 0n)
                ? (
                  al_truthy(stringEqAt(path, colon, "://"))
                    ? (al_bool((first < al_len(path))) && al_bool((!(al_at(path, first) === 47n))))
                    : null
                )
                : null
            );
          })()
          : null
      )
  );
}

/**
 * t when this request's Host value is nonempty and equals the one of pr, the previous request accepted on the
 * connection: request-host-ok-p already validated those bytes, and a nonempty value's validity depends on
 * them alone, so a client repeating its Host is not validated again on every request.
 */
// local
/** @param {(AcrHttpParse__HttpParseReq | null)} pr @param {AcrHttpParse__HttpHeaders} headers @returns {boolean} */
function acr_http_parse__hostRepeatsP(pr, headers) {
  if ((pr === null)) {
    return null;
  } else {
    const h = (headers.get("host") ?? null);
    const ph = ((pr.get(sym(":headers")) ?? null).get("host") ?? null);
    return (stringp(h) && (stringp(ph) && (al_bool((al_len(h) > 0n)) && al_equal(h, ph))));
  }
}

/**
 * Validates the single Host field. HTTP/1.0 may omit it, and a target with no authority
 * may carry an explicitly empty value. The header parser has already removed outer OWS.
 */
// local
/** @param {string} version @param {string} method @param {string} path @param {AcrHttpParse__HttpHeaders} headers @returns {boolean} */
function acr_http_parse__requestHostOkP(version, method, path, headers) {
  const host = (headers.get("host") ?? null);
  if ((!stringp(host))) {
    if ((host === null)) {
      return al_equal(version, "HTTP/1.0");
    } else {
      return null;
    }
  } else {
    const n = al_len(host);
    if ((n === 0n)) {
      return al_bool((!(al_truthy(acr_http_parse__targetAuthorityP(method, path)))));
    } else if ((al_at(host, 0n) === 91n)) {
      const end = bytesFindByte(host, 1n, 93n);
      const after = al_wrap((end + 1n));
      return (
        (end > 1n)
          ? (
            al_truthy(acr_http_parse__hostIpLiteralP(host, end))
              ? (
                (after === n)
                  ? true
                  : (
                    (al_at(host, after) === 58n)
                      ? acr_http_parse__hostPortLoop(host, al_wrap((after + 1n)), n)
                      : null
                  )
              )
              : null
          )
          : null
      );
    } else {
      const colon = bytesFindByte(host, 0n, 58n);
      const end = ((colon < 0n) ? n : colon);
      return (
        (end > 0n)
          ? (
            al_truthy(acr_http_parse__hostNameLoop(host, 0n, end))
              ? ((end === n) ? true : acr_http_parse__hostPortLoop(host, al_wrap((end + 1n)), n))
              : null
          )
          : null
      );
    }
  }
}

/** Gather loop for read-header-range: accumulates chunks in O(N) and probes only (tail + chunk) for "\r\n\r\n". */
// local
/** @param {bigint} fd @param {readonly string[]} parts @param {bigint} pending @param {string} tail_2 @param {bigint} maxBytes @param {bigint} timeoutMs @caps !io @returns {[string, string, bigint, bigint]} */
function acr_http_parse__readHeaderRangeGather(fd, parts, pending, tail_2, maxBytes, timeoutMs) {
  if ((pending >= al_wrap((maxBytes + 4n)))) {
    return [sym("too-large"), "header too large", 0n, 0n];
  } else {
    const rem = al_wrap((al_wrap((maxBytes + 4n)) - pending));
    const want = ((rem < 4096n) ? rem : 4096n);
    const chunk = net.acrTcpReadOpt(fd, want, timeoutMs);
    if ((chunk === null)) {
      return [sym("timeout"), "header read timeout", 0n, 0n];
    } else if ((al_len(chunk) === 0n)) {
      if ((pending === 0n)) {
        return [sym("eof"), "clean eof", 0n, 0n];
      } else {
        return [sym("eof-partial"), "unexpected eof in headers", 0n, 0n];
      }
    } else {
      const probe = ((al_len(tail_2) === 0n) ? chunk : (tail_2 + chunk));
      const k = stringFind(probe, "\r\n\r\n", 0n);
      const nextParts = cons(chunk, parts);
      const nextPending = al_wrap((pending + al_len(chunk)));
      if ((k >= 0n)) {
        const idx = al_wrap((al_wrap((pending - al_len(tail_2))) + k));
        if ((idx > maxBytes)) {
          return [sym("too-large"), "header too large", 0n, 0n];
        } else {
          return [sym("ok"), acr_http_parse__dlJoin(nextParts), idx, 0n];
        }
      } else {
        return acr_http_parse__readHeaderRangeGather(fd, nextParts, nextPending, tlsTail(probe, 3n), maxBytes, timeoutMs);
      }
    }
  }
}

/**
 * Finds the delimiter from a pipeline cursor without copying the head. Multi-chunk reads accumulate
 * linearly via chunk lists and join once when "\r\n\r\n" arrives.
 */
// local
/** @param {bigint} fd @param {string} buf @param {bigint} start @param {bigint} maxBytes @param {bigint} timeoutMs @param {bigint} scanFrom @caps !io @returns {[string, string, bigint, bigint]} */
function acr_http_parse__readHeaderRange(fd, buf, start, maxBytes, timeoutMs, scanFrom) {
  const blen = al_len(buf);
  const pending = al_wrap((blen - start));
  const idx = ((pending === 0n) ? -1n : stringFind(buf, "\r\n\r\n", scanFrom));
  if ((idx >= 0n)) {
    if ((al_wrap((idx - start)) > maxBytes)) {
      return [sym("too-large"), "header too large", 0n, 0n];
    } else {
      return [sym("ok"), buf, idx, start];
    }
  } else if ((pending >= al_wrap((maxBytes + 4n)))) {
    return [sym("too-large"), "header too large", 0n, 0n];
  } else if ((pending === 0n)) {
    return acr_http_parse__readHeaderRangeGather(fd, null, 0n, "", maxBytes, timeoutMs);
  } else {
    const head_2 = ((start === 0n) ? buf : al_sub(buf, start, blen));
    return acr_http_parse__readHeaderRangeGather(fd, [head_2], pending, tlsTail(head_2, 3n), maxBytes, timeoutMs);
  }
}

/** Extracts the body or pipeline bytes after the delimiter, sharing the empty string when possible. */
// local
/** @param {string} buf @param {bigint} idx @returns {string} */
function acr_http_parse__afterHeader(buf, idx) {
  const start = al_wrap((idx + 4n));
  const n = al_len(buf);
  if ((start === n)) {
    return "";
  } else {
    return al_sub(buf, start, n);
  }
}

/** Materializes both parts for consumers that need an independent header string. */
/** @param {bigint} fd @param {string} buf @param {bigint} maxBytes @param {bigint} timeoutMs @param {bigint} scanFrom @caps !io @returns {AcrHttpParse__RdRes} */
function acr_http_parse__readHeaderBlock(fd, buf, maxBytes, timeoutMs, scanFrom) {
  const hr = acr_http_parse__readHeaderRange(fd, buf, 0n, maxBytes, timeoutMs, scanFrom);
  if (al_eq(al_at(hr, 0n), sym("ok"))) {
    return [
      sym("ok"),
      al_sub((al_at(hr, 1n)), 0n, al_at(hr, 2n)),
      acr_http_parse__afterHeader(al_at(hr, 1n), al_at(hr, 2n))
    ];
  } else {
    return [al_at(hr, 0n), al_at(hr, 1n), ""];
  }
}

/** Reads remaining bytes into reversed chunk list until exactly want bytes are collected. */
// local
/** @param {bigint} fd @param {bigint} want @param {bigint} got @param {bigint} timeoutMs @param {readonly string[]} chunks @caps !io @returns {AcrHttpParse__RdRes} */
function acr_http_parse__readExactLoop(fd, want, got, timeoutMs, chunks) {
  if ((got >= want)) {
    return [sym("ok"), bytesConcat(reverse(chunks)), ""];
  } else {
    const rem = al_wrap((want - got));
    const ask = ((rem < 16384n) ? rem : 16384n);
    const chunk = net.acrTcpReadOpt(fd, ask, timeoutMs);
    if (((chunk === null) || (al_len(chunk) === 0n))) {
      return [sym("err"), "unexpected eof or timeout reading body", ""];
    } else {
      return acr_http_parse__readExactLoop(fd, want, al_wrap((got + al_len(chunk))), timeoutMs, cons(chunk, chunks));
    }
  }
}

/** Reads exactly want bytes starting from buf then fd, returning #('ok body rest-buf) or #('err detail ""). */
// local
/** @param {bigint} fd @param {string} buf @param {bigint} want @param {bigint} timeoutMs @caps !io @returns {AcrHttpParse__RdRes} */
function acr_http_parse__readExactBody(fd, buf, want, timeoutMs) {
  const blen = al_len(buf);
  if ((want <= 0n)) {
    return [sym("ok"), "", buf];
  } else if ((blen >= want)) {
    return [sym("ok"), al_sub(buf, 0n, want), al_sub(buf, want, blen)];
  } else if ((blen === 0n)) {
    return acr_http_parse__readExactLoop(fd, want, 0n, timeoutMs, null);
  } else {
    return acr_http_parse__readExactLoop(fd, want, blen, timeoutMs, [buf]);
  }
}

/** Gather loop for read-line-crlf: accumulates chunks in O(N) and probes only (tail + chunk) for "\r\n". */
// local
/** @param {bigint} fd @param {readonly string[]} parts @param {bigint} total @param {string} tail_2 @param {bigint} maxLine @param {bigint} timeoutMs @caps !io @returns {AcrHttpParse__RdRes} */
function acr_http_parse__readLineCrlfGather(fd, parts, total, tail_2, maxLine, timeoutMs) {
  if ((total >= al_wrap((maxLine + 2n)))) {
    return [sym("err"), "line too long", ""];
  } else {
    const rem = al_wrap((al_wrap((maxLine + 2n)) - total));
    const want = ((rem < 1024n) ? rem : 1024n);
    const chunk = net.acrTcpReadOpt(fd, want, timeoutMs);
    if (((chunk === null) || (al_len(chunk) === 0n))) {
      return [sym("err"), "unexpected eof or timeout reading line", ""];
    } else {
      const probe = ((al_len(tail_2) === 0n) ? chunk : (tail_2 + chunk));
      const k = stringFind(probe, "\r\n", 0n);
      const nextParts = cons(chunk, parts);
      const nextTotal = al_wrap((total + al_len(chunk)));
      if ((k >= 0n)) {
        const idx = al_wrap((al_wrap((total - al_len(tail_2))) + k));
        if ((idx > maxLine)) {
          return [sym("err"), "line too long", ""];
        } else {
          const joined = acr_http_parse__dlJoin(nextParts);
          return [sym("ok"), al_sub(joined, 0n, idx), al_sub(joined, al_wrap((idx + 2n)), al_len(joined))];
        }
      } else {
        return acr_http_parse__readLineCrlfGather(fd, nextParts, nextTotal, tlsTail(probe, 1n), maxLine, timeoutMs);
      }
    }
  }
}

/** Reads bytes until "\r\n" (bounded by max-line), returning #('ok line rest-buf) or #('err detail ""). */
// local
/** @param {bigint} fd @param {string} buf @param {bigint} maxLine @param {bigint} timeoutMs @param {bigint} scanFrom @caps !io @returns {AcrHttpParse__RdRes} */
function acr_http_parse__readLineCrlf(fd, buf, maxLine, timeoutMs, scanFrom) {
  const idx = stringFind(buf, "\r\n", scanFrom);
  if ((idx >= 0n)) {
    if ((idx > maxLine)) {
      return [sym("err"), "line too long", ""];
    } else {
      return [sym("ok"), al_sub(buf, 0n, idx), al_sub(buf, al_wrap((idx + 2n)), al_len(buf))];
    }
  } else {
    const blen = al_len(buf);
    if ((blen >= al_wrap((maxLine + 2n)))) {
      return [sym("err"), "line too long", ""];
    } else if ((blen === 0n)) {
      return acr_http_parse__readLineCrlfGather(fd, null, 0n, "", maxLine, timeoutMs);
    } else {
      return acr_http_parse__readLineCrlfGather(fd, [buf], blen, tlsTail(buf, 1n), maxLine, timeoutMs);
    }
  }
}

/**
 * Validates one non-empty chunked trailer line (RFC 9112 7.1.2): token name before ':',
 * no CTL bytes in value, and no forbidden framing/routing fields (Content-Length, Transfer-Encoding, Host).
 */
// local
/** @param {string} line @returns {boolean} */
function acr_http_parse__trailerLineOkP(line) {
  const n = al_len(line);
  const colon = bytesFindByte(line, 0n, 58n);
  return (
    (colon > 0n)
      ? (
        al_truthy(acr_http_parse__tokenRangeP(line, 0n, colon))
          ? (
            al_truthy(acr_http_parse__noCtlLoop(line, al_wrap((colon + 1n)), n))
              ? (
                al_bool((!(al_truthy(acr_http_parse__eqCiSliceP(line, 0n, colon, "content-length"))))) &&
                (
                  al_bool((!(al_truthy(acr_http_parse__eqCiSliceP(line, 0n, colon, "transfer-encoding"))))) &&
                  al_bool((!(al_truthy(acr_http_parse__eqCiSliceP(line, 0n, colon, "host")))))
                )
              )
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Consumes trailing chunked headers until an empty CRLF line, returning #('ok "" rest-buf) or #('err detail "").
 * Rejects non-header, obs-fold, CTL-bearing, or forbidden framing trailer lines.
 */
// local
/** @param {bigint} fd @param {string} buf @param {bigint} timeoutMs @param {bigint} maxLines @caps !io @returns {AcrHttpParse__RdRes} */
function acr_http_parse__consumeTrailers(fd, buf, timeoutMs, maxLines) {
  if ((maxLines <= 0n)) {
    return [sym("err"), "too many trailer lines", ""];
  } else {
    const lr = acr_http_parse__readLineCrlf(fd, buf, 8192n, timeoutMs, 0n);
    if ((!(al_eq(al_at(lr, 0n), sym("ok"))))) {
      return lr;
    } else {
      const line = al_at(lr, 1n);
      const rest = al_at(lr, 2n);
      if ((al_len(line) === 0n)) {
        return [sym("ok"), "", rest];
      } else if ((!al_truthy(acr_http_parse__trailerLineOkP(line)))) {
        return [sym("err"), "invalid trailer line", ""];
      } else {
        return acr_http_parse__consumeTrailers(fd, rest, timeoutMs, al_wrap((maxLines - 1n)));
      }
    }
  }
}

/** Packed initial chunked amplification budget: (65536 chunks << 20) | 65536 cumulative extension bytes. */
// local
/** @returns {bigint} */
function acr_http_parse__chunkBudgetInit() {
  return 68719542272n;
}

/**
 * Reads HTTP/1.1 chunked body from buf[pos..) and fd in O(wire) time with packed chunk-count (<= 65536) and
 * cumulative extension-byte (<= 64 KiB) bounds; advances cursor pos in place without copying the unread remainder.
 */
// local
/** @param {bigint} fd @param {string} buf @param {bigint} pos @param {bigint} maxBody @param {bigint} timeoutMs @param {bigint} total @param {bigint} budget @param {readonly string[]} parts @caps !io @returns {AcrHttpParse__RdRes} */
function acr_http_parse__readChunkedBounded(fd, buf, pos, maxBody, timeoutMs, total, budget, parts) {
  const blen = al_len(buf);
  const eol = stringFind(buf, "\r\n", pos);
  if ((eol < 0n)) {
    const lr = acr_http_parse__readLineCrlf(fd, ((pos === 0n) ? buf : al_sub(buf, pos, blen)), 1024n, timeoutMs, 0n);
    if ((!(al_eq(al_at(lr, 0n), sym("ok"))))) {
      return lr;
    } else {
      return acr_http_parse__readChunkedBounded(fd, (al_at(lr, 1n) + "\r\n" + al_at(lr, 2n)), 0n, maxBody, timeoutMs, total, budget, parts);
    }
  } else if ((al_wrap((eol - pos)) > 1024n)) {
    return [sym("err"), "line too long", ""];
  } else {
    const pos1 = al_wrap((eol + 2n));
    const chunksLeft = (budget >> 20n);
    const extLeft = (budget & 1048575n);
    const [sz, elen] = acr_http_parse__parseHexIntExtRange(buf, pos, eol);
    if ((sz < 0n)) {
      return [sym("err"), "invalid chunk size", ""];
    } else if ((elen > extLeft)) {
      return [sym("err"), "chunk extensions too large", ""];
    } else if ((sz === 0n)) {
      const tr = acr_http_parse__consumeTrailers(fd, ((pos1 === blen) ? "" : al_sub(buf, pos1, blen)), timeoutMs, 64n);
      if ((!(al_eq(al_at(tr, 0n), sym("ok"))))) {
        return tr;
      } else {
        return [sym("ok"), bytesConcat(reverse(parts)), al_at(tr, 2n)];
      }
    } else if ((chunksLeft <= 0n)) {
      return [sym("err"), "too many chunks", ""];
    } else if ((sz > al_wrap((1152921504606846973n - total)))) {
      return [sym("err"), "chunk size overflow", ""];
    } else if ((sz > al_wrap((maxBody - total)))) {
      return [sym("body-too-large"), "chunked body too large", ""];
    } else if (((al_wrap((blen - pos1)) >= 2n) && (sz <= al_wrap((al_wrap((blen - pos1)) - 2n))))) {
      const dend = al_wrap((pos1 + sz));
      if (((al_at(buf, dend) === 13n) && (al_at(buf, al_wrap((dend + 1n))) === 10n))) {
        return acr_http_parse__readChunkedBounded(fd, buf, al_wrap((dend + 2n)), maxBody, timeoutMs, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576n)) - elen)), cons(al_sub(buf, pos1, dend), parts));
      } else {
        return [sym("err"), "missing chunk CRLF", ""];
      }
    } else {
      const br = acr_http_parse__readExactBody(fd, ((pos1 === blen) ? "" : al_sub(buf, pos1, blen)), al_wrap((sz + 2n)), timeoutMs);
      if ((!(al_eq(al_at(br, 0n), sym("ok"))))) {
        return br;
      } else {
        const chunkWire = al_at(br, 1n);
        if ((!(al_truthy(stringEqAt(chunkWire, sz, "\r\n"))))) {
          return [sym("err"), "missing chunk CRLF", ""];
        } else {
          return acr_http_parse__readChunkedBounded(fd, al_at(br, 2n), 0n, maxBody, timeoutMs, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576n)) - elen)), cons(al_sub(chunkWire, 0n, sz), parts));
        }
      }
    }
  }
}

/**
 * Reads HTTP/1.1 chunked transfer-encoded body chunks, returning #('ok body rest-buf),
 * #('body-too-large detail ""), or #('err detail ""). Checks 61-bit sum wrap before max-body - total.
 */
// local
/** @param {bigint} fd @param {string} buf @param {bigint} maxBody @param {bigint} timeoutMs @param {bigint} total @param {readonly string[]} parts @caps !io @returns {AcrHttpParse__RdRes} */
function acr_http_parse__readChunkedLoop(fd, buf, maxBody, timeoutMs, total, parts) {
  return acr_http_parse__readChunkedBounded(fd, buf, 0n, maxBody, timeoutMs, total, acr_http_parse__chunkBudgetInit(), parts);
}

/** Reads all remaining bytes from fd until clean EOF, allowing up to max-body bytes inclusively. */
/** @param {bigint} fd @param {bigint} maxBody @param {bigint} timeoutMs @param {bigint} total @param {readonly string[]} chunks @caps !io @returns {AcrHttpParse__RdRes} */
function acr_http_parse__readUntilEofLoop(fd, maxBody, timeoutMs, total, chunks) {
  if ((total > maxBody)) {
    return [sym("err"), "body too large", ""];
  } else {
    const rem = al_wrap((maxBody - total));
    const ask = ((rem < 16383n) ? al_wrap((rem + 1n)) : 16384n);
    const chunk = net.acrTcpReadOpt(fd, ask, timeoutMs);
    if ((chunk === null)) {
      return [sym("err"), "timeout reading body", ""];
    } else if ((al_len(chunk) === 0n)) {
      return [sym("ok"), bytesConcat(reverse(chunks)), ""];
    } else if ((al_len(chunk) > rem)) {
      return [sym("err"), "body too large", ""];
    } else {
      return acr_http_parse__readUntilEofLoop(fd, maxBody, timeoutMs, al_wrap((total + al_len(chunk))), cons(chunk, chunks));
    }
  }
}

/** Splits buf at the header delimiter offset idx, refusing a header block longer than max-bytes. */
// local
/** @param {tls.Tlsconnection} conn @param {string} buf @param {bigint} idx @param {bigint} maxBytes @returns {AcrHttpParse__TlsHdrRes} */
function acr_http_parse__tlsHeaderSplit(conn, buf, idx, maxBytes) {
  if ((idx > maxBytes)) {
    return AcrHttpParse__TlsHdrErr(conn, sym("too-large"), "header too large");
  } else {
    const after = al_wrap((idx + 4n));
    const blen = al_len(buf);
    return AcrHttpParse__TlsHdrOk(
      conn,
      al_sub(buf, 0n, idx),
      ((after === blen) ? "" : al_sub(buf, after, blen))
    );
  }
}

/** Reads bytes over TLS until "\r\n\r\n" is found (bounded by max-bytes), returning TlsHdrRes. */
/** @param {tls.Tlsconnection} conn @param {string} buf @param {bigint} maxBytes @param {bigint} timeoutMs @param {bigint} scanFrom @caps !io @returns {AcrHttpParse__TlsHdrRes} */
function acr_http_parse__tlsReadHeaderBlock(conn, buf, maxBytes, timeoutMs, scanFrom) {
  const blen = al_len(buf);
  const idx = ((blen === 0n) ? -1n : stringFind(buf, "\r\n\r\n", scanFrom));
  if ((idx >= 0n)) {
    return acr_http_parse__tlsHeaderSplit(conn, buf, idx, maxBytes);
  } else if ((blen >= al_wrap((maxBytes + 4n)))) {
    return AcrHttpParse__TlsHdrErr(conn, sym("too-large"), "header too large");
  } else {
    const g = tlsGatherDelim(
      conn,
      ((blen === 0n) ? null : [buf]),
      blen,
      tlsTail(buf, 3n),
      "\r\n\r\n",
      al_wrap((maxBytes + 4n)),
      timeoutMs
    );
    const tag = al_at(g, 0n);
    const c1 = al_at(g, 1n);
    if (al_eq(tag, sym("ok"))) {
      return acr_http_parse__tlsHeaderSplit(c1, al_at(g, 2n), al_at(g, 3n), maxBytes);
    } else if (al_eq(tag, sym("cap"))) {
      return AcrHttpParse__TlsHdrErr(c1, sym("too-large"), "header too large");
    } else if (al_eq(tag, sym("timeout"))) {
      return AcrHttpParse__TlsHdrErr(c1, sym("timeout"), "header read timeout");
    } else if ((al_at(g, 3n) === 0n)) {
      return AcrHttpParse__TlsHdrErr(c1, sym("eof"), "clean eof");
    } else {
      return AcrHttpParse__TlsHdrErr(c1, sym("eof-partial"), "unexpected eof in headers");
    }
  }
}

/** Reads remaining TLS bytes into reversed chunk list until at least want bytes are collected. */
// local
/** @param {tls.Tlsconnection} conn @param {bigint} want @param {bigint} got @param {bigint} timeoutMs @param {readonly string[]} chunks @caps !io @returns {AcrHttpParse__TlsBufRes} */
function acr_http_parse__tlsReadExactLoop(conn, want, got, timeoutMs, chunks) {
  if ((got >= want)) {
    const joined = bytesConcat(reverse(chunks));
    const jlen = al_len(joined);
    return AcrHttpParse__TlsBufOk(
      conn,
      al_sub(joined, 0n, want),
      ((jlen === want) ? "" : al_sub(joined, want, jlen))
    );
  } else {
    const rd = tlsReadChunk(conn, timeoutMs);
    if ((rd === null)) {
      return AcrHttpParse__TlsBufErr(conn, "unexpected eof or timeout reading body");
    } else if ((al_len(tail(rd)) === 0n)) {
      return AcrHttpParse__TlsBufErr(head(rd), "unexpected eof reading body");
    } else {
      return acr_http_parse__tlsReadExactLoop(head(rd), want, al_wrap((got + al_len(tail(rd)))), timeoutMs, cons(tail(rd), chunks));
    }
  }
}

/** Reads exactly want bytes starting from buf then TLS connection conn, preserving excess bytes. */
/** @param {tls.Tlsconnection} conn @param {string} buf @param {bigint} want @param {bigint} timeoutMs @caps !io @returns {AcrHttpParse__TlsBufRes} */
function acr_http_parse__tlsReadExactBody(conn, buf, want, timeoutMs) {
  const blen = al_len(buf);
  if ((want <= 0n)) {
    return AcrHttpParse__TlsBufOk(conn, "", buf);
  } else if ((blen >= want)) {
    return AcrHttpParse__TlsBufOk(conn, al_sub(buf, 0n, want), al_sub(buf, want, blen));
  } else if ((blen === 0n)) {
    return acr_http_parse__tlsReadExactLoop(conn, want, 0n, timeoutMs, null);
  } else {
    return acr_http_parse__tlsReadExactLoop(conn, want, blen, timeoutMs, [buf]);
  }
}

/** Splits buf at the CRLF offset idx, refusing a line longer than max-line. */
// local
/** @param {tls.Tlsconnection} conn @param {string} buf @param {bigint} idx @param {bigint} maxLine @returns {AcrHttpParse__TlsBufRes} */
function acr_http_parse__tlsLineSplit(conn, buf, idx, maxLine) {
  if ((idx > maxLine)) {
    return AcrHttpParse__TlsBufErr(conn, "line too long");
  } else {
    return AcrHttpParse__TlsBufOk(conn, al_sub(buf, 0n, idx), al_sub(buf, al_wrap((idx + 2n)), al_len(buf)));
  }
}

/** Reads bytes over TLS until "\r\n" (bounded by max-line), returning TlsBufRes. */
// local
/** @param {tls.Tlsconnection} conn @param {string} buf @param {bigint} maxLine @param {bigint} timeoutMs @param {bigint} scanFrom @caps !io @returns {AcrHttpParse__TlsBufRes} */
function acr_http_parse__tlsReadLineCrlf(conn, buf, maxLine, timeoutMs, scanFrom) {
  const idx = stringFind(buf, "\r\n", scanFrom);
  const blen = al_len(buf);
  if ((idx >= 0n)) {
    return acr_http_parse__tlsLineSplit(conn, buf, idx, maxLine);
  } else if ((blen >= al_wrap((maxLine + 2n)))) {
    return AcrHttpParse__TlsBufErr(conn, "line too long");
  } else {
    const g = tlsGatherDelim(
      conn,
      ((blen === 0n) ? null : [buf]),
      blen,
      tlsTail(buf, 1n),
      "\r\n",
      al_wrap((maxLine + 2n)),
      timeoutMs
    );
    const tag = al_at(g, 0n);
    const c1 = al_at(g, 1n);
    if (al_eq(tag, sym("ok"))) {
      return acr_http_parse__tlsLineSplit(c1, al_at(g, 2n), al_at(g, 3n), maxLine);
    } else if (al_eq(tag, sym("cap"))) {
      return AcrHttpParse__TlsBufErr(c1, "line too long");
    } else if (al_eq(tag, sym("timeout"))) {
      return AcrHttpParse__TlsBufErr(c1, "unexpected eof or timeout reading line");
    } else {
      return AcrHttpParse__TlsBufErr(c1, "unexpected eof reading line");
    }
  }
}

/** Consumes trailing chunked headers over TLS until an empty CRLF line. */
// local
/** @param {tls.Tlsconnection} conn @param {string} buf @param {bigint} timeoutMs @param {bigint} maxLines @caps !io @returns {AcrHttpParse__TlsBufRes} */
function acr_http_parse__tlsConsumeTrailers(conn, buf, timeoutMs, maxLines) {
  if ((maxLines <= 0n)) {
    return AcrHttpParse__TlsBufErr(conn, "too many trailer lines");
  } else {
    const __xar_m = acr_http_parse__tlsReadLineCrlf(conn, buf, 8192n, timeoutMs, 0n);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpParse__TlsBufErr")) {
      const c1 = __xar_m.conn;
      const msg = __xar_m.detail;
      return AcrHttpParse__TlsBufErr(c1, msg);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpParse__TlsBufTooLarge")) {
      const c1 = __xar_m.conn;
      const msg = __xar_m.detail;
      return AcrHttpParse__TlsBufTooLarge(c1, msg);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpParse__TlsBufOk")) {
      const c1 = __xar_m.conn;
      const line = __xar_m.data;
      const rest = __xar_m.rest;
      if ((al_len(line) === 0n)) {
        return AcrHttpParse__TlsBufOk(c1, "", rest);
      } else if ((!al_truthy(acr_http_parse__trailerLineOkP(line)))) {
        return AcrHttpParse__TlsBufErr(c1, "invalid trailer line");
      } else {
        return acr_http_parse__tlsConsumeTrailers(c1, rest, timeoutMs, al_wrap((maxLines - 1n)));
      }
    }
    return null;
  }
}

/**
 * Reads HTTP/1.1 chunked body over TLS 1.3 from buf[pos..) in O(wire) time with packed chunk-count and
 * cumulative extension-byte bounds; advances cursor pos in place without copying the unread remainder.
 */
// local
/** @param {tls.Tlsconnection} conn @param {string} buf @param {bigint} pos @param {bigint} maxBody @param {bigint} timeoutMs @param {bigint} total @param {bigint} budget @param {readonly string[]} parts @caps !io @returns {AcrHttpParse__TlsBufRes} */
function acr_http_parse__tlsReadChunkedBounded(conn, buf, pos, maxBody, timeoutMs, total, budget, parts) {
  const blen = al_len(buf);
  const eol = stringFind(buf, "\r\n", pos);
  if ((eol < 0n)) {
    const __xar_m = acr_http_parse__tlsReadLineCrlf(conn, ((pos === 0n) ? buf : al_sub(buf, pos, blen)), 1024n, timeoutMs, 0n);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpParse__TlsBufErr")) {
      const c1 = __xar_m.conn;
      const msg = __xar_m.detail;
      return AcrHttpParse__TlsBufErr(c1, msg);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpParse__TlsBufTooLarge")) {
      const c1 = __xar_m.conn;
      const msg = __xar_m.detail;
      return AcrHttpParse__TlsBufTooLarge(c1, msg);
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpParse__TlsBufOk")) {
      const c1 = __xar_m.conn;
      const szLine = __xar_m.data;
      const buf1 = __xar_m.rest;
      return acr_http_parse__tlsReadChunkedBounded(c1, (szLine + "\r\n" + buf1), 0n, maxBody, timeoutMs, total, budget, parts);
    }
    return null;
  } else if ((al_wrap((eol - pos)) > 1024n)) {
    return AcrHttpParse__TlsBufErr(conn, "line too long");
  } else {
    const pos1 = al_wrap((eol + 2n));
    const chunksLeft = (budget >> 20n);
    const extLeft = (budget & 1048575n);
    const [sz, elen] = acr_http_parse__parseHexIntExtRange(buf, pos, eol);
    if ((sz < 0n)) {
      return AcrHttpParse__TlsBufErr(conn, "invalid chunk size");
    } else if ((elen > extLeft)) {
      return AcrHttpParse__TlsBufErr(conn, "chunk extensions too large");
    } else if ((sz === 0n)) {
      const __xar_m = acr_http_parse__tlsConsumeTrailers(conn, ((pos1 === blen) ? "" : al_sub(buf, pos1, blen)), timeoutMs, 64n);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpParse__TlsBufErr")) {
        const c2 = __xar_m.conn;
        const msg = __xar_m.detail;
        return AcrHttpParse__TlsBufErr(c2, msg);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpParse__TlsBufTooLarge")) {
        const c2 = __xar_m.conn;
        const msg = __xar_m.detail;
        return AcrHttpParse__TlsBufTooLarge(c2, msg);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpParse__TlsBufOk")) {
        const c2 = __xar_m.conn;
        const rest = __xar_m.rest;
        return AcrHttpParse__TlsBufOk(c2, bytesConcat(reverse(parts)), rest);
      }
      return null;
    } else if ((chunksLeft <= 0n)) {
      return AcrHttpParse__TlsBufErr(conn, "too many chunks");
    } else if ((sz > al_wrap((1152921504606846973n - total)))) {
      return AcrHttpParse__TlsBufErr(conn, "chunk size overflow");
    } else if ((sz > al_wrap((maxBody - total)))) {
      return AcrHttpParse__TlsBufTooLarge(conn, "chunked body too large");
    } else if (((al_wrap((blen - pos1)) >= 2n) && (sz <= al_wrap((al_wrap((blen - pos1)) - 2n))))) {
      const dend = al_wrap((pos1 + sz));
      if (((al_at(buf, dend) === 13n) && (al_at(buf, al_wrap((dend + 1n))) === 10n))) {
        return acr_http_parse__tlsReadChunkedBounded(conn, buf, al_wrap((dend + 2n)), maxBody, timeoutMs, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576n)) - elen)), cons(al_sub(buf, pos1, dend), parts));
      } else {
        return AcrHttpParse__TlsBufErr(conn, "missing chunk CRLF");
      }
    } else {
      const __xar_m = acr_http_parse__tlsReadExactBody(conn, ((pos1 === blen) ? "" : al_sub(buf, pos1, blen)), al_wrap((sz + 2n)), timeoutMs);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpParse__TlsBufErr")) {
        const c2 = __xar_m.conn;
        const msg = __xar_m.detail;
        return AcrHttpParse__TlsBufErr(c2, msg);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpParse__TlsBufTooLarge")) {
        const c2 = __xar_m.conn;
        const msg = __xar_m.detail;
        return AcrHttpParse__TlsBufTooLarge(c2, msg);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpParse__TlsBufOk")) {
        const c2 = __xar_m.conn;
        const chunkWire = __xar_m.data;
        const buf2 = __xar_m.rest;
        if ((!(al_truthy(stringEqAt(chunkWire, sz, "\r\n"))))) {
          return AcrHttpParse__TlsBufErr(c2, "missing chunk CRLF");
        } else {
          return acr_http_parse__tlsReadChunkedBounded(c2, buf2, 0n, maxBody, timeoutMs, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576n)) - elen)), cons(al_sub(chunkWire, 0n, sz), parts));
        }
      }
      return null;
    }
  }
}

/**
 * Reads HTTP/1.1 chunked transfer-encoded body chunks over TLS 1.3.
 * Checks 61-bit sum wrap before max-body - total and distinguishes body-too-large (413) from parse errors.
 */
/** @param {tls.Tlsconnection} conn @param {string} buf @param {bigint} maxBody @param {bigint} timeoutMs @param {bigint} total @param {readonly string[]} parts @caps !io @returns {AcrHttpParse__TlsBufRes} */
function acr_http_parse__tlsReadChunkedLoop(conn, buf, maxBody, timeoutMs, total, parts) {
  return acr_http_parse__tlsReadChunkedBounded(conn, buf, 0n, maxBody, timeoutMs, total, acr_http_parse__chunkBudgetInit(), parts);
}

/** Reads all remaining TLS application data until authenticated close_notify EOF, allowing up to max-body bytes inclusively. */
/** @param {tls.Tlsconnection} conn @param {bigint} maxBody @param {bigint} timeoutMs @param {bigint} total @param {readonly string[]} chunks @caps !io @returns {AcrHttpParse__TlsBufRes} */
function acr_http_parse__tlsReadUntilEofLoop(conn, maxBody, timeoutMs, total, chunks) {
  if ((total > maxBody)) {
    return AcrHttpParse__TlsBufTooLarge(conn, "body too large");
  } else {
    const rd = tlsReadChunk(conn, timeoutMs);
    if ((rd === null)) {
      return AcrHttpParse__TlsBufErr(conn, "timeout reading body");
    } else if ((al_len(tail(rd)) === 0n)) {
      return AcrHttpParse__TlsBufOk(head(rd), bytesConcat(reverse(chunks)), "");
    } else {
      const c1 = head(rd);
      const d1 = tail(rd);
      if ((al_len(d1) > al_wrap((maxBody - total)))) {
        return AcrHttpParse__TlsBufTooLarge(c1, "body too large");
      } else {
        return acr_http_parse__tlsReadUntilEofLoop(c1, maxBody, timeoutMs, al_wrap((total + al_len(d1))), cons(d1, chunks));
      }
    }
  }
}

/** A byte source of the -dl readers: a plain TCP fd, or a TLS 1.3 connection threaded through every read. */
/** @typedef {{ tag: "AcrHttpParse__DlFd", fd: bigint } | { tag: "AcrHttpParse__DlTls", conn: tls.Tlsconnection }} AcrHttpParse__DlSrc */
/** @param {bigint} fd @returns {AcrHttpParse__DlSrc} */
function AcrHttpParse__DlFd(fd) { return { tag: "AcrHttpParse__DlFd", fd }; }
/** @param {tls.Tlsconnection} conn @returns {AcrHttpParse__DlSrc} */
function AcrHttpParse__DlTls(conn) { return { tag: "AcrHttpParse__DlTls", conn }; }

/**
 * -dl reader result: tag 'ok, 'timeout, 'too-large, 'eof / 'err (nothing read), 'eof-partial / 'err-partial, or
 * 'bad (malformed framing); the bytes read (or a detail), the bytes buffered past them, and the latest source.
 */
class AcrHttpParse__DlRes {
  constructor(tag, data, rest, src) {
    this.tag = tag;
    this.data = data;
    this.rest = rest;
    this.src = src;
    Object.freeze(this);
  }
}

/** Milliseconds left before the monotonic deadline dl-ns (0 once it passed). */
/** @param {bigint} dlNs @caps !io @returns {bigint} */
function acr_http_parse__dlLeftMs(dlNs) {
  const rem = al_wrap((dlNs - net.acrMonotonicNs()));
  if ((rem <= 0n)) {
    return 0n;
  } else {
    return al_wrap(al_div(al_wrap((rem + 999999n)), 1000000n));
  }
}

/** Plain socket reads may resume after a one-second slice, but early failures are terminal. */
// local
/** @param {AcrHttpParse__DlSrc} s @param {bigint} fd @param {bigint} want @param {bigint} dl @caps !io @returns {[string, AcrHttpParse__DlSrc, string]} */
function acr_http_parse__dlReadFd(s, fd, want, dl) {
  const left = acr_http_parse__dlLeftMs(dl);
  const w = ((left > 1000n) ? 1000n : left);
  const slack = ((w < 40n) ? al_wrap(al_div(al_wrap((w + 1n)), 2n)) : 20n);
  const t0 = net.acrMonotonicNs();
  const r = ((left <= 0n) ? null : net.acrTcpReadOpt(fd, want, w));
  if ((!(r === null))) {
    return [sym("ok"), s, r];
  } else if ((left <= 0n)) {
    return [sym("timeout"), s, ""];
  } else if ((al_wrap((net.acrMonotonicNs() - t0)) < al_wrap((al_wrap((w - slack)) * 1000000n)))) {
    return [sym("err"), s, ""];
  } else if ((acr_http_parse__dlLeftMs(dl) <= 0n)) {
    return [sym("timeout"), s, ""];
  } else {
    return acr_http_parse__dlReadFd(s, fd, want, dl);
  }
}

/** A TLS read claims its state and closes on failure, so it gets the full remaining deadline exactly once. */
// local
/** @param {AcrHttpParse__DlSrc} s @param {bigint} want @param {bigint} dl @caps !io @returns {[string, AcrHttpParse__DlSrc, string]} */
function acr_http_parse__dlRead(s, want, dl) {
  const __xar_m = s;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpParse__DlFd")) {
    const fd = __xar_m.fd;
    return acr_http_parse__dlReadFd(s, fd, want, dl);
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "AcrHttpParse__DlTls")) {
    const c = __xar_m.conn;
    const r = tlsReadChunkDl(c, dl);
    return [al_at(r, 0n), AcrHttpParse__DlTls(al_at(r, 1n)), al_at(r, 2n)];
  }
  return null;
}

/** DlRes for a failed dl-read: 'timeout, or err-tag for any other failure. */
// local
/** @param {[string, AcrHttpParse__DlSrc, string]} rd @param {string} errTag @returns {AcrHttpParse__DlRes} */
function acr_http_parse__dlFail(rd, errTag) {
  return acr_http_parse__makeDlres(
    (al_eq(al_at(rd, 0n), sym("timeout")) ? sym("timeout") : errTag),
    "read failed",
    "",
    al_at(rd, 1n)
  );
}

/** Joined reversed pieces. */
// local
/** @param {readonly string[]} parts @returns {string} */
function acr_http_parse__dlJoin(parts) {
  if ((tail(parts) === null)) {
    if ((parts === null)) {
      return "";
    } else {
      return head(parts);
    }
  } else {
    return bytesConcat(reverse(parts));
  }
}

/**
 * Bytes from buf then s until delim, the cap checked as bytes arrive: 'ok with the bytes before delim and the rest,
 * 'too-large once cap bytes hold no delimiter or it starts beyond cap (no byte after it is ever parsed).
 */
/** @param {AcrHttpParse__DlSrc} s @param {string} buf @param {string} delim @param {bigint} cap @param {bigint} dl @caps !io @returns {AcrHttpParse__DlRes} */
function acr_http_parse__readHeaderRangeDl(s, buf, delim, cap, dl) {
  const k = stringFind(buf, delim, 0n);
  if ((k > cap)) {
    return acr_http_parse__makeDlres(sym("too-large"), "head too large", "", s);
  } else if ((k >= 0n)) {
    return acr_http_parse__makeDlres(
      sym("ok"),
      al_sub(buf, 0n, k),
      al_sub(buf, al_wrap((k + al_len(delim))), al_len(buf)),
      s
    );
  } else if ((al_len(buf) >= al_wrap((cap + al_len(delim))))) {
    return acr_http_parse__makeDlres(sym("too-large"), "head too large", "", s);
  } else {
    return acr_http_parse__delimDlLoop(s, (al_equal(buf, "") ? null : [buf]), al_len(buf), tlsTail(buf, al_wrap((al_len(delim) - 1n))), delim, cap, dl);
  }
}

/** Gather loop of read-header-range-dl: searches only each new read and the tail before it. */
// local
/** @param {AcrHttpParse__DlSrc} s @param {readonly string[]} parts @param {bigint} total @param {string} tail_2 @param {string} delim @param {bigint} cap @param {bigint} dl @caps !io @returns {AcrHttpParse__DlRes} */
function acr_http_parse__delimDlLoop(s, parts, total, tail_2, delim, cap, dl) {
  const rd = acr_http_parse__dlRead(s, 4096n, dl);
  if ((!(al_eq(al_at(rd, 0n), sym("ok"))))) {
    return acr_http_parse__dlFail(rd, ((total === 0n) ? sym("err") : sym("err-partial")));
  } else if ((al_len(al_at(rd, 2n)) === 0n)) {
    return acr_http_parse__makeDlres(
      ((total === 0n) ? sym("eof") : sym("eof-partial")),
      "eof",
      "",
      al_at(rd, 1n)
    );
  } else {
    const d = al_at(rd, 2n);
    const probe = (tail_2 + d);
    const k = stringFind(probe, delim, 0n);
    const n = al_wrap((total + al_len(d)));
    if ((k >= 0n)) {
      return acr_http_parse__readHeaderRangeDl(al_at(rd, 1n), acr_http_parse__dlJoin(cons(d, parts)), delim, cap, dl);
    } else if ((n >= al_wrap((cap + al_len(delim))))) {
      return acr_http_parse__makeDlres(sym("too-large"), "head too large", "", al_at(rd, 1n));
    } else {
      return acr_http_parse__delimDlLoop(al_at(rd, 1n), cons(d, parts), n, tlsTail(probe, al_wrap((al_len(delim) - 1n))), delim, cap, dl);
    }
  }
}

/** Exactly want bytes from buf then s before dl: 'ok bytes rest, or 'timeout / 'err-partial / 'eof-partial. */
/** @param {AcrHttpParse__DlSrc} s @param {string} buf @param {bigint} want @param {bigint} dl @caps !io @returns {AcrHttpParse__DlRes} */
function acr_http_parse__readExactLoopDl(s, buf, want, dl) {
  if ((al_len(buf) >= want)) {
    return acr_http_parse__makeDlres(sym("ok"), al_sub(buf, 0n, want), al_sub(buf, want, al_len(buf)), s);
  } else {
    return acr_http_parse__exactDlLoop(s, [buf], al_len(buf), want, dl);
  }
}

/** Read loop of read-exact-loop-dl over reversed pieces (no quadratic copying). */
// local
/** @param {AcrHttpParse__DlSrc} s @param {readonly string[]} parts @param {bigint} got @param {bigint} want @param {bigint} dl @caps !io @returns {AcrHttpParse__DlRes} */
function acr_http_parse__exactDlLoop(s, parts, got, want, dl) {
  if ((got >= want)) {
    return acr_http_parse__readExactLoopDl(s, acr_http_parse__dlJoin(parts), want, dl);
  } else {
    const rd = acr_http_parse__dlRead(s, ((al_wrap((want - got)) < 16384n) ? al_wrap((want - got)) : 16384n), dl);
    if ((!(al_eq(al_at(rd, 0n), sym("ok"))))) {
      return acr_http_parse__dlFail(rd, sym("err-partial"));
    } else if ((al_len(al_at(rd, 2n)) === 0n)) {
      return acr_http_parse__makeDlres(sym("eof-partial"), "eof in body", "", al_at(rd, 1n));
    } else {
      return acr_http_parse__exactDlLoop(al_at(rd, 1n), cons(al_at(rd, 2n), parts), al_wrap((got + al_len(al_at(rd, 2n)))), want, dl);
    }
  }
}

/** One CRLF-terminated line of at most max-line bytes before dl. */
/** @param {AcrHttpParse__DlSrc} s @param {string} buf @param {bigint} maxLine @param {bigint} dl @caps !io @returns {AcrHttpParse__DlRes} */
function acr_http_parse__readLineCrlfDl(s, buf, maxLine, dl) {
  const r = acr_http_parse__readHeaderRangeDl(s, buf, "\r\n", maxLine, dl);
  if (al_eq(acr_http_parse__dlresTag(r), sym("too-large"))) {
    return acr_http_parse__makeDlres(sym("bad"), "line too long", "", acr_http_parse__dlresSrc(r));
  } else {
    return r;
  }
}

/** Chunked trailer lines until the empty line (each checked by trailer-line-ok-p, at most n lines). */
// local
/** @param {AcrHttpParse__DlSrc} s @param {string} buf @param {bigint} dl @param {bigint} n @caps !io @returns {AcrHttpParse__DlRes} */
function acr_http_parse__trailersDl(s, buf, dl, n) {
  const lr = acr_http_parse__readLineCrlfDl(s, buf, 8192n, dl);
  if ((!(al_eq(acr_http_parse__dlresTag(lr), sym("ok"))))) {
    return lr;
  } else if ((al_len(acr_http_parse__dlresData(lr)) === 0n)) {
    return acr_http_parse__makeDlres(
      sym("ok"),
      "",
      acr_http_parse__dlresRest(lr),
      acr_http_parse__dlresSrc(lr)
    );
  } else if (((n <= 0n) || (!al_truthy(acr_http_parse__trailerLineOkP(acr_http_parse__dlresData(lr)))))) {
    return acr_http_parse__makeDlres(sym("bad"), "invalid trailer line", "", acr_http_parse__dlresSrc(lr));
  } else {
    return acr_http_parse__trailersDl(acr_http_parse__dlresSrc(lr), acr_http_parse__dlresRest(lr), dl, al_wrap((n - 1n)));
  }
}

/** Discard up to 64 well-formed HTTP/1.1 trailers, requiring a final empty line before reporting success. */
/** @param {AcrHttpParse__DlSrc} s @param {string} buf @param {bigint} dl @caps !io @returns {AcrHttpParse__DlRes} */
function acr_http_parse__readChunkedTrailersDl(s, buf, dl) {
  return acr_http_parse__trailersDl(s, buf, dl, 64n);
}

/**
 * Deadline-bounded chunked body loop from buf[pos..) in O(wire) time with packed chunk-count and
 * cumulative extension-byte bounds; advances cursor pos in place without copying the unread remainder.
 */
// local
/** @param {AcrHttpParse__DlSrc} s @param {string} buf @param {bigint} pos @param {bigint} maxBody @param {bigint} dl @param {bigint} total @param {bigint} budget @param {readonly string[]} parts @caps !io @returns {AcrHttpParse__DlRes} */
function acr_http_parse__readChunkedDlBounded(s, buf, pos, maxBody, dl, total, budget, parts) {
  const blen = al_len(buf);
  const eol = stringFind(buf, "\r\n", pos);
  if ((eol < 0n)) {
    const lr = acr_http_parse__readLineCrlfDl(s, ((pos === 0n) ? buf : al_sub(buf, pos, blen)), 1024n, dl);
    if ((!(al_eq(acr_http_parse__dlresTag(lr), sym("ok"))))) {
      return lr;
    } else {
      return acr_http_parse__readChunkedDlBounded(acr_http_parse__dlresSrc(lr), (acr_http_parse__dlresData(lr) + "\r\n" + acr_http_parse__dlresRest(lr)), 0n, maxBody, dl, total, budget, parts);
    }
  } else if ((al_wrap((eol - pos)) > 1024n)) {
    return acr_http_parse__makeDlres(sym("bad"), "line too long", "", s);
  } else {
    const pos1 = al_wrap((eol + 2n));
    const chunksLeft = (budget >> 20n);
    const extLeft = (budget & 1048575n);
    const [sz, elen] = acr_http_parse__parseHexIntExtRange(buf, pos, eol);
    if ((sz < 0n)) {
      return acr_http_parse__makeDlres(sym("bad"), "invalid chunk size", "", s);
    } else if ((elen > extLeft)) {
      return acr_http_parse__makeDlres(sym("bad"), "chunk extensions too large", "", s);
    } else if ((sz === 0n)) {
      const tr = acr_http_parse__readChunkedTrailersDl(s, ((pos1 === blen) ? "" : al_sub(buf, pos1, blen)), dl);
      if (al_eq(acr_http_parse__dlresTag(tr), sym("ok"))) {
        return acr_http_parse__makeDlres(
          sym("ok"),
          acr_http_parse__dlJoin(parts),
          acr_http_parse__dlresRest(tr),
          acr_http_parse__dlresSrc(tr)
        );
      } else {
        return tr;
      }
    } else if ((chunksLeft <= 0n)) {
      return acr_http_parse__makeDlres(sym("bad"), "too many chunks", "", s);
    } else if ((sz > al_wrap((1152921504606846973n - total)))) {
      return acr_http_parse__makeDlres(sym("bad"), "chunk size overflow", "", s);
    } else if ((sz > al_wrap((maxBody - total)))) {
      return acr_http_parse__makeDlres(sym("too-large"), "chunked body too large", "", s);
    } else if (((al_wrap((blen - pos1)) >= 2n) && (sz <= al_wrap((al_wrap((blen - pos1)) - 2n))))) {
      const dend = al_wrap((pos1 + sz));
      if (((al_at(buf, dend) === 13n) && (al_at(buf, al_wrap((dend + 1n))) === 10n))) {
        return acr_http_parse__readChunkedDlBounded(s, buf, al_wrap((dend + 2n)), maxBody, dl, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576n)) - elen)), cons(al_sub(buf, pos1, dend), parts));
      } else {
        return acr_http_parse__makeDlres(sym("bad"), "missing chunk CRLF", "", s);
      }
    } else {
      const br = acr_http_parse__readExactLoopDl(s, ((pos1 === blen) ? "" : al_sub(buf, pos1, blen)), al_wrap((sz + 2n)), dl);
      if ((!(al_eq(acr_http_parse__dlresTag(br), sym("ok"))))) {
        return br;
      } else if ((!(al_truthy(stringEqAt(acr_http_parse__dlresData(br), sz, "\r\n"))))) {
        return acr_http_parse__makeDlres(sym("bad"), "missing chunk CRLF", "", acr_http_parse__dlresSrc(br));
      } else {
        return acr_http_parse__readChunkedDlBounded(acr_http_parse__dlresSrc(br), acr_http_parse__dlresRest(br), 0n, maxBody, dl, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576n)) - elen)), cons(al_sub(acr_http_parse__dlresData(br), 0n, sz), parts));
      }
    }
  }
}

/** Chunked body of at most max-body bytes before dl ('too-large past max-body, 'bad on malformed framing). */
/** @param {AcrHttpParse__DlSrc} s @param {string} buf @param {bigint} maxBody @param {bigint} dl @param {bigint} total @param {readonly string[]} parts @caps !io @returns {AcrHttpParse__DlRes} */
function acr_http_parse__readChunkedLoopDl(s, buf, maxBody, dl, total, parts) {
  return acr_http_parse__readChunkedDlBounded(s, buf, 0n, maxBody, dl, total, acr_http_parse__chunkBudgetInit(), parts);
}

/** Body delimited by connection close: every byte until EOF, at most max-body bytes, before dl. */
/** @param {AcrHttpParse__DlSrc} s @param {readonly string[]} parts @param {bigint} total @param {bigint} maxBody @param {bigint} dl @caps !io @returns {AcrHttpParse__DlRes} */
function acr_http_parse__readUntilEofDl(s, parts, total, maxBody, dl) {
  if ((total > maxBody)) {
    return acr_http_parse__makeDlres(sym("too-large"), "body too large", "", s);
  } else {
    const rd = acr_http_parse__dlRead(s, 16384n, dl);
    if ((!(al_eq(al_at(rd, 0n), sym("ok"))))) {
      return acr_http_parse__dlFail(rd, sym("err-partial"));
    } else if ((al_len(al_at(rd, 2n)) === 0n)) {
      return acr_http_parse__makeDlres(sym("ok"), acr_http_parse__dlJoin(parts), "", al_at(rd, 1n));
    } else {
      return acr_http_parse__readUntilEofDl(al_at(rd, 1n), cons(al_at(rd, 2n), parts), al_wrap((total + al_len(al_at(rd, 2n)))), maxBody, dl);
    }
  }
}

/** Accumulates s[i..n) into sb omitting all RFC 9110 forbidden control bytes (0x00..0x08, 0x0A..0x1F, 0x7F). */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {Strbuf} sb @unique sb: !strbuf @returns {string} */
function acr_http_parse__stripCtlLoop(s, i, n, sb) {
  if ((i >= n)) {
    return strbufToStr(sb);
  } else {
    const c = al_at(s, i);
    if (al_truthy(acr_http_parse__ctlByteP(c))) {
      return acr_http_parse__stripCtlLoop(s, al_wrap((i + 1n)), n, sb);
    } else {
      return acr_http_parse__stripCtlLoop(s, al_wrap((i + 1n)), n, strbufPushByteBang(sb, c));
    }
  }
}

/**
 * Sanitize a header value string by removing all RFC 9110/9112 forbidden CTL bytes (CR, LF, NUL, 0x01..0x08,
 * 0x0B..0x1F, 0x7F), preserving HTAB (0x09) and obs-text (>= 0x80); zero-copy when clean.
 */
/** @param {string} s @returns {string} */
function acr_http_parse__sanitizeHdrStr(s) {
  const n = al_len(s);
  if (al_truthy(acr_http_parse__fastNoCtlP(s, 0n, n))) {
    return s;
  } else {
    return acr_http_parse__stripCtlLoop(s, 0n, n, strbufNew(n));
  }
}

/**
 * Serializes one reversed "Name: cookie" line per element of cookies (none for an empty list), because a
 * cookie's Expires attribute holds a comma and repeated Set-Cookie fields cannot be joined.
 */
// local
/** @template C @param {string} ks @param {C} cookies0 @param {readonly string[]} acc @returns {readonly string[]} */
function acr_http_parse__formatCookiesLoop(ks, cookies0, acc) {
  const cookies = ((0n === 1n) ? sym("cs") : cookies0);
  if (pairp(cookies)) {
    return acr_http_parse__formatCookiesLoop(ks, tail(cookies), cons((ks + ": " + acr_http_parse__sanitizeHdrStr(al_str(head(cookies))) + "\r\n"), acc));
  } else {
    return acc;
  }
}

/**
 * Emit only valid field names, and use the same OWS-trimmed spelling for wire output and framing.
 * Return #(chunks has-cl has-conn has-te has-host), with at most one caller-supplied Content-Length.
 */
/** @template K, U @param {ReadonlyMap<K, U>} hdrs @param {readonly K[]} keys @param {readonly string[]} acc @param {boolean} hasCl @param {boolean} hasConn @param {boolean} hasTe @param {boolean} hasHost @param {boolean} dropCl @param {boolean} dropTe @returns {AcrHttpParse__HdrState} */
function acr_http_parse__formatHeadersTracked(hdrs, keys, acc, hasCl, hasConn, hasTe, hasHost, dropCl, dropTe) {
  if ((keys === null)) {
    return [acc, hasCl, hasConn, hasTe, hasHost];
  } else {
    const k0 = head(keys);
    const name = acr_http_parse__trimOws(al_str(k0));
    const n = al_len(name);
    const cl = ((n === 14n) ? acr_http_parse__eqCiSliceP(name, 0n, 14n, "content-length") : null);
    const te = ((n === 17n) ? acr_http_parse__eqCiSliceP(name, 0n, 17n, "transfer-encoding") : null);
    if (((al_truthy(cl) && (al_truthy(dropCl) || al_truthy(hasCl))) ||
      (al_truthy(te) && al_truthy(dropTe)) ||
      (!(al_truthy(acr_http_parse__tokenRangeP(name, 0n, n)))))) {
      return acr_http_parse__formatHeadersTracked(hdrs, tail(keys), acc, hasCl, hasConn, hasTe, hasHost, dropCl, dropTe);
    } else {
      const v = ((0n === 1n) ? sym("v") : (hdrs.get(k0) ?? null));
      const lines = (
        ((n === 10n) &&
          al_truthy(acr_http_parse__eqCiSliceP(name, 0n, 10n, "set-cookie")) &&
          ((v === null) || pairp(v)))
          ? acr_http_parse__formatCookiesLoop(name, v, acc)
          : cons((name + ": " + acr_http_parse__sanitizeHdrStr(al_str(v)) + "\r\n"), acc)
      );
      return acr_http_parse__formatHeadersTracked(hdrs, tail(keys), lines, (al_truthy(hasCl) ? hasCl : cl), (
        al_truthy(hasConn)
          ? hasConn
          : ((n === 10n) ? acr_http_parse__eqCiSliceP(name, 0n, 10n, "connection") : null)
      ), (al_truthy(hasTe) ? hasTe : te), (
        al_truthy(hasHost)
          ? hasHost
          : ((n === 4n) ? acr_http_parse__eqCiSliceP(name, 0n, 4n, "host") : null)
      ), dropCl, dropTe);
    }
  }
}

/** Lowercases ASCII letters of s (exported ascii-lower). */
/** @param {string} s @returns {string} */
function acr_http_parse__httpAsciiLower(s) {
  return acr_http_parse__asciiLower(s);
}

/** Trims HTTP optional whitespace from both ends of s (exported trim-ows). */
/** @param {string} s @returns {string} */
function acr_http_parse__httpTrimOws(s) {
  return acr_http_parse__trimOws(s);
}

/** Parses an OWS-trimmed non-negative decimal integer, returning -1 on invalid input (exported parse-nonneg-int). */
/** @param {string} raw @returns {bigint} */
function acr_http_parse__httpParseNonnegInt(raw) {
  return acr_http_parse__parseNonnegInt(raw);
}

/** Case-insensitive ASCII equality of raw[lo..hi) and lowercase target (exported eq-ci-slice-p). */
/** @param {string} raw @param {bigint} lo @param {bigint} hi @param {string} target @returns {boolean} */
function acr_http_parse__httpEqCiSliceP(raw, lo, hi, target) {
  return acr_http_parse__eqCiSliceP(raw, lo, hi, target);
}

/** True when s[lo..hi) is a non-empty RFC 9110 token (exported token-range-p). */
/** @param {string} s @param {bigint} lo @param {bigint} hi @returns {boolean} */
function acr_http_parse__httpTokenRangeP(s, lo, hi) {
  return acr_http_parse__tokenRangeP(s, lo, hi);
}

/** True when comma-separated header value val lists target-lower case-insensitively (exported header-has-token-ci-p). */
/** @param {string} val @param {string} targetLower @returns {boolean} */
function acr_http_parse__httpHeaderHasTokenCiP(val, targetLower) {
  return acr_http_parse__headerHasTokenCiP(val, targetLower);
}

/** Keep-alive decision for an HTTP version and parsed headers (exported should-keep-alive-p). */
/** @param {string} version @param {AcrHttpParse__HttpHeaders} headers @returns {boolean} */
function acr_http_parse__httpShouldKeepAliveP(version, headers) {
  return acr_http_parse__shouldKeepAliveP(version, headers);
}

/** True when an HTTP head block has no NUL byte and no bare CR or bare LF (exported head-framing-ok-p). */
/** @param {string} blk @returns {boolean} */
function acr_http_parse__httpHeadFramingOkP(blk) {
  return acr_http_parse__headFramingOkP(blk);
}

/** Parses the response header fields of raw[pos..n) with strict RFC 9112 5.1 syntax, returning nil on malformed headers. */
/** @param {string} raw @param {bigint} pos @param {bigint} n @returns {(AcrHttpParse__HttpHeaders | null)} */
function acr_http_parse__httpParseHeaders(raw, pos, n) {
  return acr_http_parse__parseHeadersLoop(raw, pos, n, new Map(), null, null);
}

/** Reads exactly want body bytes starting from buf then fd (exported read-exact-body). */
/** @param {bigint} fd @param {string} buf @param {bigint} want @param {bigint} timeoutMs @caps !io @returns {AcrHttpParse__RdRes} */
function acr_http_parse__httpReadExactBody(fd, buf, want, timeoutMs) {
  return acr_http_parse__readExactBody(fd, buf, want, timeoutMs);
}

/** Reads a chunked body of at most max-body bytes from buf then fd (exported read-chunked-loop from a fresh total). */
/** @param {bigint} fd @param {string} buf @param {bigint} maxBody @param {bigint} timeoutMs @caps !io @returns {AcrHttpParse__RdRes} */
function acr_http_parse__httpReadChunked(fd, buf, maxBody, timeoutMs) {
  return acr_http_parse__readChunkedLoop(fd, buf, maxBody, timeoutMs, 0n, null);
}

/**
 * Request result #(tag detail req buf cursor reusable memo): a cursor into the unread buffer and whether the
 * complete head can be reused. A head delta result (delta-tcp-request) names in detail the field it changed and
 * keeps in memo the bytes of buf around that field's value: everything through its colon, and everything from the
 * CR ending its line (nil otherwise).
 */
/** @typedef {[string, string, (AcrHttpParse__HttpParseReq | null), string, bigint, boolean, ([string, string] | null)]} AcrHttpParse__TcpReq */

/** Reports a framing failure without retaining the rejected input. */
// local
/** @param {string} tag @param {string} detail @returns {AcrHttpParse__TcpReq} */
function acr_http_parse__tcpReqError(tag, detail) {
  return [tag, detail, null, "", 0n, null, null];
}

/** Resolves framing before reading a request body. An empty field still counts as present. */
// local
/** @param {bigint} fd @param {string} rest @param {(string | null)} te @param {(string | null)} cl @param {bigint} maxBody @param {bigint} timeoutMs @caps !io @returns {AcrHttpParse__RdRes} */
function acr_http_parse__readTcpRequestBody(fd, rest, te, cl, maxBody, timeoutMs) {
  if (((!(te === null)) && (!(cl === null)))) {
    return [sym("bad-request"), "conflicting transfer-encoding and content-length", ""];
  } else if ((!(te === null))) {
    if (al_equal(acr_http_parse__asciiLower(acr_http_parse__trimOws(te)), "chunked")) {
      return acr_http_parse__readChunkedLoop(fd, rest, maxBody, timeoutMs, 0n, null);
    } else {
      return [sym("bad-request"), "unsupported transfer-encoding", ""];
    }
  } else if ((!(cl === null))) {
    const size = acr_http_parse__parseNonnegInt(cl);
    if ((size < 0n)) {
      return [sym("bad-request"), "invalid content-length", ""];
    } else if ((size > maxBody)) {
      return [sym("body-too-large"), "body too large", ""];
    } else {
      return acr_http_parse__readExactBody(fd, rest, size, timeoutMs);
    }
  } else {
    return [sym("ok"), "", rest];
  }
}

/**
 * The request record of one parse. prev is the previous result on the same connection: when its request holds
 * exactly the nine plain fields it is the template, and only the fields whose values differ are put, which is
 * much cheaper than building a fresh nine-field record; otherwise a fresh record is built.
 */
// local
/** @param {AcrHttpParse__TcpReq} prev @param {string} method @param {string} path @param {string} query @param {string} version @param {AcrHttpParse__HttpHeaders} headers @param {string} body @param {bigint} fd @param {boolean} ka @param {bigint} wrTmo @returns {AcrHttpParse__HttpParseReq} */
function acr_http_parse__buildTcpReq(prev, method, path, query, version, headers, body, fd, ka, wrTmo) {
  const pr = al_at(prev, 2n);
  if (((pr === null) || (!(al_len(pr) === 9n)))) {
    return new Map([
      [sym(":method"), method],
      [sym(":path"), path],
      [sym(":query"), query],
      [sym(":version"), version],
      [sym(":headers"), headers],
      [sym(":body"), body],
      [sym(":fd"), fd],
      [sym(":keep-alive"), ka],
      [sym(":write-timeout-ms"), wrTmo]
    ]);
  } else {
    const r0 = (al_eq((pr.get(sym(":method")) ?? null), method) ? pr : mapPut(pr, sym(":method"), method));
    const r1 = (al_eq((r0.get(sym(":path")) ?? null), path) ? r0 : mapPut(r0, sym(":path"), path));
    const r2 = (al_eq((r1.get(sym(":query")) ?? null), query) ? r1 : mapPut(r1, sym(":query"), query));
    const r3 = (al_eq((r2.get(sym(":version")) ?? null), version) ? r2 : mapPut(r2, sym(":version"), version));
    const r4 = (al_eq((r3.get(sym(":headers")) ?? null), headers) ? r3 : mapPut(r3, sym(":headers"), headers));
    const r5 = (al_eq((r4.get(sym(":body")) ?? null), body) ? r4 : mapPut(r4, sym(":body"), body));
    const r6 = (((r5.get(sym(":fd")) ?? null) === fd) ? r5 : mapPut(r5, sym(":fd"), fd));
    const r7 = (al_eq((r6.get(sym(":keep-alive")) ?? null), ka) ? r6 : mapPut(r6, sym(":keep-alive"), ka));
    if (((r7.get(sym(":write-timeout-ms")) ?? null) === wrTmo)) {
      return r7;
    } else {
      return mapPut(r7, sym(":write-timeout-ms"), wrTmo);
    }
  }
}

/**
 * Validates a delimited head and copies the unread suffix only for a framed body. prev is the previous result on
 * the connection (see build-tcp-req), whose target strings are reused when the new request repeats them.
 */
// local
/** @param {bigint} fd @param {string} raw @param {bigint} base @param {bigint} end @param {bigint} rdTmo @param {bigint} maxBody @param {bigint} wrTmo @param {AcrHttpParse__TcpReq} prev @caps !io @returns {AcrHttpParse__TcpReq} */
function acr_http_parse__parseTcpRequest(fd, raw, base, end, rdTmo, maxBody, wrTmo, prev) {
  const pr = al_at(prev, 2n);
  const rlineEnd = stringFind(raw, "\r\n", base);
  const rl = acr_http_parse__parseRequestLineRange(raw, base, rlineEnd, ((pr === null) ? "" : (pr.get(sym(":path")) ?? null)), ((pr === null) ? "" : (pr.get(sym(":query")) ?? null)));
  const headers = (
    al_eq(al_at(rl, 0n), sym("ok"))
      ? acr_http_parse__parseHeadersLoop(raw, al_wrap((rlineEnd + 2n)), end, new Map(), null, true)
      : null
  );
  if ((!(al_eq(al_at(rl, 0n), sym("ok"))))) {
    return acr_http_parse__tcpReqError(sym("bad-request"), al_at(rl, 1n));
  } else if ((headers === null)) {
    return acr_http_parse__tcpReqError(sym("bad-request"), "invalid header field");
  } else if ((!(al_truthy(acr_http_parse__hostRepeatsP(pr, headers)) ||
    al_truthy(acr_http_parse__requestHostOkP(al_at(rl, 4n), al_at(rl, 1n), al_at(rl, 2n), headers))))) {
    return acr_http_parse__tcpReqError(sym("bad-request"), "missing or invalid Host");
  } else {
    const method = al_at(rl, 1n);
    const version = al_at(rl, 4n);
    const te0 = (headers.get("transfer-encoding") ?? null);
    const te = (stringp(te0) ? te0 : null);
    const hasTe = al_bool((!(te === null)));
    const ka = (
      (al_truthy(hasTe) && al_equal(version, "HTTP/1.0"))
        ? null
        : acr_http_parse__shouldKeepAliveP(version, headers)
    );
    const cl0 = (headers.get("content-length") ?? null);
    const cl = (stringp(cl0) ? cl0 : null);
    const framed = (al_truthy(hasTe) ? hasTe : al_bool((!(cl === null))));
    const next = al_wrap((end + 4n));
    const br = (
      al_truthy(framed)
        ? acr_http_parse__readTcpRequestBody(fd, acr_http_parse__afterHeader(raw, end), te, cl, maxBody, rdTmo)
        : null
    );
    if (((!(br === null)) && (!(al_eq(al_at(br, 0n), sym("ok")))))) {
      return acr_http_parse__tcpReqError((al_eq(al_at(br, 0n), sym("body-too-large")) ? sym("body-too-large") : sym("bad-request")), al_at(br, 1n));
    } else {
      return [
        sym("ok"),
        "",
        acr_http_parse__buildTcpReq(prev, method, al_at(rl, 2n), al_at(rl, 3n), version, headers, ((br === null) ? "" : al_at(br, 1n)), fd, ka, wrTmo),
        ((br === null) ? raw : al_at(br, 2n)),
        ((br === null) ? next : 0n),
        (
          (!al_truthy(framed))
            ? (
              al_truthy(ka)
                ? (
                  al_bool((base === 0n)) &&
                  (
                    al_bool((next <= 256n)) &&
                    (
                      al_bool((next === al_len(raw))) &&
                      (al_equal(version, "HTTP/1.1") && (al_equal(method, "GET") || al_equal(method, "HEAD")))
                    )
                  )
                )
                : null
            )
            : null
        ),
        null
      ];
    }
  }
}

/** Cached framing #(pre suf pre-len suf-len key) around one varying non-framing field value on a keep-alive connection. */
/** @typedef {[string, string, bigint, bigint, string]} AcrHttpParse__DeltaMemo */

/** Length of the common prefix of a and b, scanning from i up to n (at most both lengths), 7 bytes at a time. */
// local
/** @param {string} a @param {string} b @param {bigint} i @param {bigint} n @returns {bigint} */
function acr_http_parse__commonPrefixLen(a, b, i, n) {
  if (((al_wrap((i + 7n)) <= n) && (bytesU56At(a, i) === bytesU56At(b, i)))) {
    return acr_http_parse__commonPrefixLen(a, b, al_wrap((i + 7n)), n);
  } else if (((i < n) && (al_at(a, i) === al_at(b, i)))) {
    return acr_http_parse__commonPrefixLen(a, b, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** Length of the common suffix of a[..ae) and b[..be), counting from j matched bytes up to m, 7 bytes at a time. */
// local
/** @param {string} a @param {bigint} ae @param {string} b @param {bigint} be @param {bigint} j @param {bigint} m @returns {bigint} */
function acr_http_parse__commonSuffixLen(a, ae, b, be, j, m) {
  if (((al_wrap((j + 7n)) <= m) &&
    (bytesU56At(a, al_wrap((ae - al_wrap((j + 7n))))) === bytesU56At(b, al_wrap((be - al_wrap((j + 7n)))))))) {
    return acr_http_parse__commonSuffixLen(a, ae, b, be, al_wrap((j + 7n)), m);
  } else if (((j < m) &&
    (al_at(a, al_wrap((ae - al_wrap((j + 1n))))) === al_at(b, al_wrap((be - al_wrap((j + 1n)))))))) {
    return acr_http_parse__commonSuffixLen(a, ae, b, be, al_wrap((j + 1n)), m);
  } else {
    return j;
  }
}

/** Start of the CRLF-terminated line of w that holds offset p, walking lines from pos. */
// local
/** @param {string} w @param {bigint} pos @param {bigint} p @returns {bigint} */
function acr_http_parse__fieldLineStart(w, pos, p) {
  const cr = bytesFindByte(w, pos, 13n);
  if (((cr < 0n) || (cr >= p))) {
    return pos;
  } else {
    return acr_http_parse__fieldLineStart(w, al_wrap((cr + 2n)), p);
  }
}

/**
 * Field names whose values drive Host validation, body framing or connection reuse: a head that changes one
 * of them always takes the full parse.
 */
// local
/** @param {string} k @returns {boolean} */
function acr_http_parse__framingFieldP(k) {
  switch (al_len(k)) {
    case 4n:
    {
      return al_equal(k, "host");
    }
    case 10n:
    {
      return al_equal(k, "connection");
    }
    case 14n:
    {
      return al_equal(k, "content-length");
    }
    case 17n:
    {
      return al_equal(k, "transfer-encoding");
    }
    default:
    {
      return null;
    }
  }
}

/**
 * The lowercase name of field raw[lo..hi): memo, the name the previous delta changed, when it matches (the match
 * folds only A-Z onto memo's lowercase token bytes, so it proves token syntax), else the parsed name.
 */
// local
/** @param {string} raw @param {bigint} lo @param {bigint} hi @param {string} memo @returns {(string | null)} */
function acr_http_parse__deltaFieldName(raw, lo, hi, memo) {
  if (((al_len(memo) > 0n) && al_truthy(acr_http_parse__eqCiSliceP(raw, lo, hi, memo)))) {
    return memo;
  } else {
    return acr_http_parse__parseHeaderName(raw, lo, hi);
  }
}

/**
 * The previous field value of k when head w holds it on exactly one line, whose trimmed value is w[lo..hi): a
 * repeated field has a merged value longer than any one line's, and a Set-Cookie list is not a string.
 */
// local
/** @param {AcrHttpParse__HttpHeaders} hdrs @param {string} k @param {string} w @param {bigint} lo @param {bigint} hi @returns {(string | null)} */
function acr_http_parse__singleFieldValue(hdrs, k, w, lo, hi) {
  const pv = (hdrs.get(k) ?? null);
  if ((stringp(pv) && (al_len(pv) === al_wrap((hi - lo))) && al_truthy(stringEqAt(w, lo, pv)))) {
    return pv;
  } else {
    return null;
  }
}

/**
 * Attempts a single non-framing field delta from w to chunk, returning (values status next-req next-hdrs next-memo).
 * status 2 = delta matched and memoized, 0 = fall back to full strict parse.
 */
/** @template V @param {string} chunk @param {string} w @param {ReadonlyMap<string, V>} req @param {AcrHttpParse__HttpHeaders} hdrs @param {string} lastKey @returns {[bigint, ReadonlyMap<string, V>, AcrHttpParse__HttpHeaders, (AcrHttpParse__DeltaMemo | null)]} */
function acr_http_parse__tryDeltaStep(chunk, w, req, hdrs, lastKey) {
  const cn = al_len(chunk);
  const wn = al_len(w);
  const p = acr_http_parse__commonPrefixLen(chunk, w, 0n, ((cn < wn) ? cn : wn));
  const s = acr_http_parse__commonSuffixLen(w, wn, chunk, cn, 0n, al_wrap((((cn < wn) ? cn : wn) - p)));
  const rlEnd = stringFind(w, "\r\n", 0n);
  const pos = acr_http_parse__fieldLineStart(w, al_wrap((rlEnd + 2n)), p);
  const eol = bytesFindByte(w, pos, 13n);
  const colon = ((eol > pos) ? bytesFindByteIn(w, pos, eol, 58n) : -1n);
  const nel = al_wrap((eol + al_wrap((cn - wn))));
  if ((!((cn <= 256n) &&
    (rlEnd >= 0n) &&
    (colon > pos) &&
    (colon < p) &&
    (al_wrap((wn - s)) <= eol) &&
    al_truthy(acr_http_parse__fastNoCtlP(chunk, al_wrap((colon + 1n)), nel))))) {
    return [0n, req, hdrs, null];
  } else {
    const k = acr_http_parse__deltaFieldName(chunk, pos, colon, lastKey);
    if (((k === null) || al_truthy(acr_http_parse__framingFieldP(k)))) {
      return [0n, req, hdrs, null];
    } else {
      const ovlo = acr_http_parse__fastTrimLeft(w, al_wrap((colon + 1n)), eol);
      if ((acr_http_parse__singleFieldValue(hdrs, k, w, ovlo, acr_http_parse__fastTrimRight(w, ovlo, eol)) === null)) {
        return [0n, req, hdrs, null];
      } else {
        const vlo0 = al_wrap((colon + 1n));
        const hasSp = (al_bool((vlo0 < nel)) && al_bool((al_at(chunk, vlo0) === 32n)));
        const preEnd = (al_truthy(hasSp) ? al_wrap((vlo0 + 1n)) : vlo0);
        const vlo = acr_http_parse__fastTrimLeft(chunk, preEnd, nel);
        const vhi = acr_http_parse__fastTrimRight(chunk, vlo, nel);
        const val = ((vlo < vhi) ? al_sub(chunk, vlo, vhi) : "");
        const nhdrs = mapPut(hdrs, k, val);
        const nreq = mapPut(req, sym(":headers"), ((0n === 1n) ? (req.get(sym(":headers")) ?? null) : nhdrs));
        const pre = al_sub(chunk, 0n, preEnd);
        const suf = al_sub(chunk, nel, cn);
        const nmemo = [pre, suf, preEnd, al_wrap((cn - nel)), k];
        return [2n, nreq, nhdrs, nmemo];
      }
    }
  }
}

/**
 * Exported legacy compatibility wrapper over try-delta-step: reuses rr on exact repeat or derives a TcpReq
 * for a single non-framing field-value delta, returning nil for any other head.
 */
/** @param {string} chunk @param {string} w @param {AcrHttpParse__TcpReq} rr @returns {(AcrHttpParse__TcpReq | null)} */
function acr_http_parse__repeatHttpRequest(chunk, w, rr) {
  const req = al_at(rr, 2n);
  if (((!(al_truthy(al_at(rr, 5n)))) || (req === null))) {
    return null;
  } else if (((al_len(chunk) === al_len(w)) && al_truthy(stringEqAt(chunk, 0n, w)))) {
    return rr;
  } else {
    const hdrs = (req.get(sym(":headers")) ?? null);
    const [st, _r, nhdrs, nmemo] = acr_http_parse__tryDeltaStep(chunk, w, new Map([[sym(":headers"), hdrs]]), hdrs, al_at(rr, 1n));
    if ((st === 2n)) {
      const m = ((nmemo === null) ? null : cons(al_at(nmemo, 0n), al_at(nmemo, 1n)));
      const k = ((nmemo === null) ? "" : al_at(nmemo, 4n));
      return [sym("ok"), k, mapPut(req, sym(":headers"), nhdrs), chunk, al_len(chunk), true, m];
    } else {
      return null;
    }
  }
}

/** Wraps an existing request record as a prev TcpReq template for fallback to read-http-request-from. */
/** @param {AcrHttpParse__HttpParseReq} req @param {string} wire @returns {AcrHttpParse__TcpReq} */
function acr_http_parse__makePrevReq(req, wire) {
  return [sym("ok"), "", req, wire, al_len(wire), true, null];
}

/** A placeholder previous result for a connection's first request: no template request. */
/** @returns {AcrHttpParse__TcpReq} */
function acr_http_parse__noPrevReq() {
  return [sym("none"), "", null, "", 0n, null, null];
}

/**
 * read-http-request with the connection limits passed directly (no record to check per request) and prev, the
 * previous result this function returned on the same connection (no-prev-req for the first): the new record
 * is built from its request (see build-tcp-req), and a repeated Host value is not validated again.
 */
/** @param {bigint} fd @param {string} buf @param {bigint} start @param {bigint} rdTmo @param {bigint} maxHdr @param {bigint} maxBody @param {bigint} wrTmo @param {AcrHttpParse__TcpReq} prev @caps !io @returns {AcrHttpParse__TcpReq} */
function acr_http_parse__readHttpRequestFrom(fd, buf, start, rdTmo, maxHdr, maxBody, wrTmo, prev) {
  const hr = acr_http_parse__readHeaderRange(fd, buf, start, maxHdr, rdTmo, start);
  if (al_eq(al_at(hr, 0n), sym("ok"))) {
    return acr_http_parse__parseTcpRequest(fd, al_at(hr, 1n), al_at(hr, 3n), al_at(hr, 2n), rdTmo, maxBody, wrTmo, prev);
  } else {
    return acr_http_parse__tcpReqError(al_at(hr, 0n), al_at(hr, 1n));
  }
}

/** Delimits the current request and dispatches it to the strict parser without copying the head. */
/** @param {bigint} fd @param {string} buf @param {bigint} start @param {AcrHttpParse__HttpCfg} cfg @caps !io @returns {AcrHttpParse__TcpReq} */
function acr_http_parse__readHttpRequest(fd, buf, start, cfg) {
  return acr_http_parse__readHttpRequestFrom(fd, buf, start, (cfg.get(sym(":read-timeout-ms")) ?? null), (cfg.get(sym(":max-header-bytes")) ?? null), (cfg.get(sym(":max-body-bytes")) ?? null), (cfg.get(sym(":write-timeout-ms")) ?? null), acr_http_parse__noPrevReq());
}

/**
 * Parses one complete HTTP/1.1 request over TLS 1.3, returning #('ok "" req next-buf conn1)
 * or #(err-tag detail nil "" conn1). Enforces identical strict RFC 9112 validation as plain HTTP.
 */
/** @param {tls.Tlsconnection} conn @param {string} buf @param {AcrHttpParse__HttpCfg} cfg @caps !io @returns {[string, string, (AcrHttpParse__HttpParseReq | null), string, tls.Tlsconnection]} */
function acr_http_parse__tlsReadHttpRequest(conn, buf, cfg) {
  const maxHdr = (cfg.get(sym(":max-header-bytes")) ?? null);
  const maxBody = (cfg.get(sym(":max-body-bytes")) ?? null);
  const rdTmo = (cfg.get(sym(":read-timeout-ms")) ?? null);
  const wrTmo = (cfg.get(sym(":write-timeout-ms")) ?? null);
  const __xar_m = acr_http_parse__tlsReadHeaderBlock(conn, buf, maxHdr, rdTmo, 0n);
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrHttpParse__TlsHdrErr")) {
    const c1 = __xar_m.conn;
    const tag = __xar_m.tag;
    const detail = __xar_m.detail;
    return [tag, detail, null, "", c1];
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m._tag === "AcrHttpParse__TlsHdrOk")) {
    const c1 = __xar_m.conn;
    const hdrBlock = __xar_m.block;
    const rest0 = __xar_m.rest;
    const hblen = al_len(hdrBlock);
    const firstCrlf = stringFind(hdrBlock, "\r\n", 0n);
    const rlineEnd = ((firstCrlf >= 0n) ? firstCrlf : hblen);
    const hdrStart = ((firstCrlf >= 0n) ? al_wrap((firstCrlf + 2n)) : hblen);
    const rl = (
      al_truthy(acr_http_parse__headFramingOkP(hdrBlock))
        ? acr_http_parse__parseRequestLineRange(hdrBlock, 0n, rlineEnd, "", "")
        : [sym("err"), "invalid header framing", "", "", ""]
    );
    const headers = (
      al_eq(al_at(rl, 0n), sym("ok"))
        ? acr_http_parse__parseHeadersLoop(hdrBlock, hdrStart, hblen, new Map(), null, true)
        : null
    );
    if ((!(al_eq(al_at(rl, 0n), sym("ok"))))) {
      return [sym("bad-request"), al_at(rl, 1n), null, "", c1];
    } else if ((headers === null)) {
      return [sym("bad-request"), "invalid header field", null, "", c1];
    } else if ((!(al_truthy(acr_http_parse__requestHostOkP(al_at(rl, 4n), al_at(rl, 1n), al_at(rl, 2n), headers))))) {
      return [sym("bad-request"), "missing or invalid Host", null, "", c1];
    } else {
      const method = al_at(rl, 1n);
      const path = al_at(rl, 2n);
      const query = al_at(rl, 3n);
      const version = al_at(rl, 4n);
      const hasTe = al_bool(headers.has("transfer-encoding"));
      const ka = (
        (al_truthy(hasTe) && al_equal(version, "HTTP/1.0"))
          ? null
          : acr_http_parse__shouldKeepAliveP(version, headers)
      );
      const te0 = (al_truthy(hasTe) ? (headers.get("transfer-encoding") ?? null) : "");
      const te = (stringp(te0) ? te0 : "");
      const hasCl = al_bool(headers.has("content-length"));
      if ((al_truthy(hasTe) && al_truthy(hasCl))) {
        return [sym("bad-request"), "conflicting transfer-encoding and content-length", null, "", c1];
      } else if (al_truthy(hasTe)) {
        if ((!(al_equal(acr_http_parse__asciiLower(acr_http_parse__trimOws(te)), "chunked")))) {
          return [sym("bad-request"), "unsupported transfer-encoding", null, "", c1];
        } else {
          const __xar_m_2 = acr_http_parse__tlsReadChunkedLoop(c1, rest0, maxBody, rdTmo, 0n, null);
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrHttpParse__TlsBufTooLarge")) {
            const c2 = __xar_m_2.conn;
            const msg = __xar_m_2.detail;
            return [sym("body-too-large"), msg, null, "", c2];
          }
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrHttpParse__TlsBufErr")) {
            const c2 = __xar_m_2.conn;
            const msg = __xar_m_2.detail;
            return [sym("bad-request"), msg, null, "", c2];
          }
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrHttpParse__TlsBufOk")) {
            const c2 = __xar_m_2.conn;
            const body = __xar_m_2.data;
            const rest1 = __xar_m_2.rest;
            return [
              sym("ok"),
              "",
              new Map([
                [sym(":method"), method],
                [sym(":path"), path],
                [sym(":query"), query],
                [sym(":version"), version],
                [sym(":headers"), headers],
                [sym(":body"), body],
                [sym(":fd"), -1n],
                [sym(":tls-conn"), c2],
                [sym(":keep-alive"), ka],
                [sym(":write-timeout-ms"), wrTmo]
              ]),
              rest1,
              c2
            ];
          }
          return null;
        }
      } else if (al_truthy(hasCl)) {
        const cl0 = (headers.get("content-length") ?? null);
        const cl = (stringp(cl0) ? acr_http_parse__parseNonnegInt(cl0) : -1n);
        if ((cl < 0n)) {
          return [sym("bad-request"), "invalid content-length", null, "", c1];
        } else if ((cl > maxBody)) {
          return [sym("body-too-large"), "body too large", null, "", c1];
        } else {
          const __xar_m_2 = acr_http_parse__tlsReadExactBody(c1, rest0, cl, rdTmo);
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrHttpParse__TlsBufTooLarge")) {
            const c2 = __xar_m_2.conn;
            const msg = __xar_m_2.detail;
            return [sym("body-too-large"), msg, null, "", c2];
          }
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrHttpParse__TlsBufErr")) {
            const c2 = __xar_m_2.conn;
            const msg = __xar_m_2.detail;
            return [sym("bad-request"), msg, null, "", c2];
          }
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "AcrHttpParse__TlsBufOk")) {
            const c2 = __xar_m_2.conn;
            const body = __xar_m_2.data;
            const rest1 = __xar_m_2.rest;
            return [
              sym("ok"),
              "",
              new Map([
                [sym(":method"), method],
                [sym(":path"), path],
                [sym(":query"), query],
                [sym(":version"), version],
                [sym(":headers"), headers],
                [sym(":body"), body],
                [sym(":fd"), -1n],
                [sym(":tls-conn"), c2],
                [sym(":keep-alive"), ka],
                [sym(":write-timeout-ms"), wrTmo]
              ]),
              rest1,
              c2
            ];
          }
          return null;
        }
      } else {
        return [
          sym("ok"),
          "",
          new Map([
            [sym(":method"), method],
            [sym(":path"), path],
            [sym(":query"), query],
            [sym(":version"), version],
            [sym(":headers"), headers],
            [sym(":body"), ""],
            [sym(":fd"), -1n],
            [sym(":tls-conn"), c1],
            [sym(":keep-alive"), ka],
            [sym(":write-timeout-ms"), wrTmo]
          ]),
          rest0,
          c1
        ];
      }
    }
  }
  return null;
}

/** Response header map accepted by acr-http-response (nil value represents an empty repeated header list). */
/** @typedef {ReadonlyMap<string, ((string | readonly string[]) | null)>} AcrHttpParse__HttpRespHeaders */

/** Returns t if status forbids a response body and an implied Content-Length (1xx, 204, 304). */
/** @param {bigint} status @returns {boolean} */
function acr_http_parse__statusNoBodyP(status) {
  return (
    (al_bool((status >= 100n)) && al_bool((status < 200n))) ||
    (al_bool((status === 204n)) || al_bool((status === 304n)))
  );
}

/** Returns t if status is informational (1xx), which a client never takes as the final response to a request. */
/** @param {bigint} status @returns {boolean} */
function acr_http_parse__statusInterimP(status) {
  return (al_bool((status >= 100n)) && al_bool((status < 200n)));
}

/** Normalizes an HTTP status code to an RFC 9110 3-digit code (100..999), defaulting invalid values to 200. */
/** @param {bigint} status @returns {bigint} */
function acr_http_parse__validHttpStatus(status) {
  if (((status >= 100n) && (status <= 999n))) {
    return status;
  } else {
    return 200n;
  }
}

/** Returns t if any header entry in hdrs specifies Connection containing exact token "close". */
// local
/** @template K, U @param {ReadonlyMap<K, U>} hdrs @param {readonly K[]} keys @returns {boolean} */
function acr_http_parse__headersCloseLoop(hdrs, keys) {
  if ((keys === null)) {
    return null;
  } else {
    const k0 = head(keys);
    const name = acr_http_parse__trimOws(al_str(k0));
    if (((al_len(name) === 10n) &&
      al_truthy(acr_http_parse__eqCiSliceP(name, 0n, 10n, "connection")) &&
      al_truthy(acr_http_parse__headerHasTokenCiP(acr_http_parse__sanitizeHdrStr(al_str((hdrs.get(k0) ?? null))), "close")))) {
      return true;
    } else {
      return acr_http_parse__headersCloseLoop(hdrs, tail(keys));
    }
  }
}

/** Returns t if headers map hdrs explicitly sets a Connection header with exact token "close". */
/** @template K, U @param {ReadonlyMap<K, U>} hdrs @returns {boolean} */
function acr_http_parse__headersClosesConnP(hdrs) {
  return acr_http_parse__headersCloseLoop(hdrs, mapKeys(hdrs));
}

/** Returns t if header map hdrs explicitly sets a Connection header with exact token "close". */
/** @param {AcrHttpParse__HttpRespHeaders} hdrs @returns {boolean} */
function acr_http_parse__hdrsClosesConnP(hdrs) {
  return (
    (al_len(hdrs) > 0n)
      ? (
        (!((al_len(hdrs) === 1n) && hdrs.has("content-type")))
          ? acr_http_parse__headersClosesConnP(hdrs)
          : null
      )
      : null
  );
}

/** Returns a complete wire line for either built-in media type without converting or sanitizing it. */
/** @template U @param {U} ct @returns {(string | null)} */
function acr_http_parse__canonicalContentTypeLine(ct) {
  if (al_equal(ct, "application/json; charset=utf-8")) {
    return "content-type: application/json; charset=utf-8\r\n";
  } else if (al_equal(ct, "text/plain; charset=utf-8")) {
    return "content-type: text/plain; charset=utf-8\r\n";
  } else {
    return null;
  }
}

/** Small responses can reuse decimal length strings instead of allocating a conversion per write. */
// local
/** @param {bigint} size @returns {string} */
function acr_http_parse__bodyLengthText(size) {
  if ((size < 100n)) {
    return al_at(["0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24", "25", "26", "27", "28", "29", "30", "31", "32", "33", "34", "35", "36", "37", "38", "39", "40", "41", "42", "43", "44", "45", "46", "47", "48", "49", "50", "51", "52", "53", "54", "55", "56", "57", "58", "59", "60", "61", "62", "63", "64", "65", "66", "67", "68", "69", "70", "71", "72", "73", "74", "75", "76", "77", "78", "79", "80", "81", "82", "83", "84", "85", "86", "87", "88", "89", "90", "91", "92", "93", "94", "95", "96", "97", "98", "99"], size);
  } else {
    return al_str(size);
  }
}

/** Emits default framing and a canonical Content-Type (or no type) directly into one buffer. */
/** @param {string} statusLine @param {string} typeLine @param {string} connLine @param {string} body @param {bigint} bodySize @param {boolean} noBody @returns {string} */
function acr_http_parse__formatSimpleResponse(statusLine, typeLine, connLine, body, bodySize, noBody) {
  if (al_truthy(noBody)) {
    return (statusLine + typeLine + connLine);
  } else {
    return (statusLine + typeLine + "content-length: " + acr_http_parse__bodyLengthText(bodySize) + "\r\n" + connLine + body);
  }
}

/** Serializes a complete non-chunked HTTP/1.1 response into a single wire string. */
/** @param {bigint} status0 @param {AcrHttpParse__HttpRespHeaders} hdrs @param {string} body0 @param {boolean} keepAlive @param {boolean} headP @returns {string} */
function acr_http_parse__formatHttpResponseParts(status0, hdrs, body0, keepAlive, headP) {
  const status = acr_http_parse__validHttpStatus(status0);
  const noBody = acr_http_parse__statusNoBodyP(status);
  const body = ((al_truthy(headP) || al_truthy(noBody)) ? "" : body0);
  const statusLine = acr_http_parse__formatStatusLine(status);
  const hlen = al_len(hdrs);
  const connHdr = (al_truthy(keepAlive) ? "connection: keep-alive\r\n\r\n" : "connection: close\r\n\r\n");
  if ((hlen === 0n)) {
    return acr_http_parse__formatSimpleResponse(statusLine, "", connHdr, body, al_len(body0), noBody);
  } else if (((hlen === 1n) && hdrs.has("content-type"))) {
    const ct = (hdrs.get("content-type") ?? null);
    return acr_http_parse__formatSimpleResponse(statusLine, (() => {
      const __xar_t18_tmp536 = acr_http_parse__canonicalContentTypeLine(ct);
      if ((__xar_t18_tmp536 === null)) {
        return ("content-type: " + acr_http_parse__sanitizeHdrStr(al_str(ct)) + "\r\n");
      } else {
        const line = __xar_t18_tmp536;
        return line;
      }
    })(), connHdr, body, al_len(body0), noBody);
  } else {
    const keepCl = al_or(
      (al_truthy(headP) ? al_bool((!al_truthy(noBody))) : null),
      () => al_bool((status === 304n))
    );
    const ft = acr_http_parse__formatHeadersTracked(hdrs, mapKeys(hdrs), [statusLine], null, null, null, null, al_bool((!al_truthy(keepCl))), true);
    const h1 = al_at(ft, 0n);
    const hasCl = al_at(ft, 1n);
    const hasConn = al_at(ft, 2n);
    const hasTe = al_at(ft, 3n);
    const h2 = (
      (al_truthy(noBody) || al_truthy(hasCl) || al_truthy(hasTe))
        ? h1
        : cons(("content-length: " + al_str(al_len(body0)) + "\r\n"), h1)
    );
    const h3 = (
      al_truthy(hasConn)
        ? h2
        : cons((al_truthy(keepAlive) ? "connection: keep-alive\r\n" : "connection: close\r\n"), h2)
    );
    const parts = ((al_len(body) > 0n) ? cons(body, cons("\r\n", h3)) : cons("\r\n", h3));
    return bytesConcat(reverse(parts));
  }
}

/** Drops Content-Length, Transfer-Encoding and every Connection header variant from handler headers. */
/** @template K, U @param {ReadonlyMap<K, U>} hdrs @param {readonly K[]} keys @returns {ReadonlyMap<K, U>} */
function acr_http_parse__stripFramingLoop(hdrs, keys) {
  if ((keys === null)) {
    return hdrs;
  } else {
    const k0 = head(keys);
    const name = acr_http_parse__trimOws(al_str(k0));
    const n = al_len(name);
    const drop = al_or(
      ((n === 14n) ? acr_http_parse__eqCiSliceP(name, 0n, 14n, "content-length") : null),
      () => al_or(
        ((n === 17n) ? acr_http_parse__eqCiSliceP(name, 0n, 17n, "transfer-encoding") : null),
        () => ((n === 10n) ? acr_http_parse__eqCiSliceP(name, 0n, 10n, "connection") : null)
      )
    );
    return acr_http_parse__stripFramingLoop((al_truthy(drop) ? mapDel(hdrs, k0) : hdrs), tail(keys));
  }
}

/** Copy headers into a canonical (map str str) so HTTPS fallback can attach canonical framing headers. */
/** @template K, U @param {ReadonlyMap<K, U>} hdrs @param {readonly K[]} keys @param {ReadonlyMap<string, string>} acc @returns {ReadonlyMap<string, string>} */
function acr_http_parse__copyStrHeaders(hdrs, keys, acc) {
  if ((keys === null)) {
    return acc;
  } else {
    const k0 = head(keys);
    return acr_http_parse__copyStrHeaders(hdrs, tail(keys), mapPut(acc, al_str(k0), al_str((hdrs.get(k0) ?? null))));
  }
}

/** Format the initial wire head for a chunked, raw HTTP/1.0, or header-only stream response. */
/** @template K, U @param {bigint} status @param {ReadonlyMap<K, U>} hdrs @param {boolean} noBody @param {boolean} raw @param {boolean} kaEff @returns {string} */
function acr_http_parse__streamHeadWire(status, hdrs, noBody, raw, kaEff) {
  const statusLine = acr_http_parse__formatStatusLine(status);
  const hdrsOut = (al_truthy(raw) ? acr_http_parse__stripFramingLoop(hdrs, mapKeys(hdrs)) : hdrs);
  const ft = acr_http_parse__formatHeadersTracked(hdrsOut, mapKeys(hdrsOut), [statusLine], null, null, null, null, true, true);
  const h1 = al_at(ft, 0n);
  const hasConn = al_at(ft, 2n);
  const h2 = ((al_truthy(noBody) || al_truthy(raw)) ? h1 : cons("transfer-encoding: chunked\r\n", h1));
  const h3 = (
    al_truthy(hasConn)
      ? h2
      : cons((al_truthy(kaEff) ? "connection: keep-alive\r\n" : "connection: close\r\n"), h2)
  );
  return bytesConcat(reverse(cons("\r\n", h3)));
}

