// [Alien pure view (js) | 82 fns, 3 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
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

// module acr_grpc_codec

// export: imin, ms-until, u32-be, u16-be, rd-u16, rd-u32, starts-with, ends-with, grpc-pct-encode, grpc-pct-decode, grpc-base64-encode, grpc-base64-decode, grpc-binary-metadata-values, grpc-parse-timeout, grpc-format-timeout, grpc-http-status-to-code, parse-digits, md-to-wire, md-decode, pairs-to-map, grpc-content-type-p, gsreqhdrs, make-gsreqhdrs, gsreqhdrs-err, gsreqhdrs-pseudo, gsreqhdrs-headers, gsflood, gs-flood-new, gs-flood-ctl, gs-flood-open, gs-flood-reset, gs-parse-hdrs, gs-req-hdrs, gs-hdr-clen, gs-hpack-decode, strip-headers, strip-data, chunks-len, header-frames, status-pairs, resp-pairs, call-headers, parse-status, grpc-path-ok, grpcsettings, grpcsettings-err, grpcsettings-has-ht, grpcsettings-ht, grpcsettings-min-ht, grpcsettings-iw, grpcsettings-mf, grpcsettings-ms, grpc-settings-has-iws-p, grpc-parse-settings

// import acr_h2 as h2

// import http1_lex as h1x

/** Smaller of two integers. */
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function acr_grpc_codec__imin(a, b) {
  if ((a < b)) {
    return a;
  } else {
    return b;
  }
}

/** Convert a monotonic deadline to a receive timeout without expiring early or wrapping 61-bit fixnums. */
/** @param {bigint} deadline @param {bigint} now @returns {bigint} */
function acr_grpc_codec__msUntil(deadline, now) {
  if ((deadline <= now)) {
    return 0n;
  } else if (((deadline >= 0n) && (now < 0n))) {
    const d1 = al_wrap(al_div(deadline, 1000000n));
    const r1 = al_mod(deadline, 1000000n);
    const a2 = al_wrap((-1n - now));
    const q2 = al_wrap(al_div(a2, 1000000n));
    const r2 = al_wrap((al_mod(a2, 1000000n) + 1n));
    const rs = al_wrap((r1 + r2));
    return al_wrap((al_wrap((d1 + q2)) + ((rs === 0n) ? 0n : ((rs <= 1000000n) ? 1n : 2n))));
  } else {
    const diff = al_wrap((deadline - now));
    const q = al_wrap(al_div(diff, 1000000n));
    if ((al_mod(diff, 1000000n) === 0n)) {
      return q;
    } else {
      return al_wrap((q + 1n));
    }
  }
}

/** Encode v as 4 big-endian bytes. */
/** @param {bigint} v @returns {string} */
function acr_grpc_codec__u32Be(v) {
  return (bytesByte(((v >> 24n) & 255n)) + bytesByte(((v >> 16n) & 255n)) + bytesByte(((v >> 8n) & 255n)) + bytesByte((v & 255n)));
}

/** Encode v as 2 big-endian bytes. */
/** @param {bigint} v @returns {string} */
function acr_grpc_codec__u16Be(v) {
  return (bytesByte(((v >> 8n) & 255n)) + bytesByte((v & 255n)));
}

/** Read a big-endian 16-bit integer at off. */
/** @param {string} s @param {bigint} off @returns {bigint} */
function acr_grpc_codec__rdU16(s, off) {
  return (al_wrap((al_at(s, off) << 8n)) | al_at(s, al_wrap((off + 1n))));
}

/** Read a big-endian 32-bit integer at off. */
/** @param {string} s @param {bigint} off @returns {bigint} */
function acr_grpc_codec__rdU32(s, off) {
  return (al_wrap((al_at(s, off) << 24n)) | (al_wrap((al_at(s, al_wrap((off + 1n))) << 16n)) | (al_wrap((al_at(s, al_wrap((off + 2n))) << 8n)) | al_at(s, al_wrap((off + 3n))))));
}

/** True when s begins with prefix. */
/** @param {string} s @param {string} prefix @returns {boolean} */
function acr_grpc_codec__startsWith(s, prefix) {
  return (al_bool((al_len(s) >= al_len(prefix))) && al_equal(al_sub(s, 0n, al_len(prefix)), prefix));
}

/** True when s ends with suffix. */
/** @param {string} s @param {string} suffix @returns {boolean} */
function acr_grpc_codec__endsWith(s, suffix) {
  const n = al_len(s);
  const k = al_len(suffix);
  return (al_bool((n >= k)) && al_equal(al_sub(s, al_wrap((n - k)), n), suffix));
}

/** Upper-case hexadecimal digit for a nibble. */
// local
/** @param {bigint} n @returns {string} */
function acr_grpc_codec__hexChar(n) {
  return al_sub("0123456789ABCDEF", n, al_wrap((n + 1n)));
}

/** Value of an ASCII hexadecimal digit, or -1. */
// local
/** @param {bigint} c @returns {bigint} */
function acr_grpc_codec__hexVal(c) {
  if (((c >= 48n) && (c <= 57n))) {
    return al_wrap((c - 48n));
  } else if (((c >= 65n) && (c <= 70n))) {
    return al_wrap((c - 55n));
  } else if (((c >= 97n) && (c <= 102n))) {
    return al_wrap((c - 87n));
  } else {
    return -1n;
  }
}

/**
 * Percent-encode bytes outside printable ASCII and '%' (gRPC grpc-message encoding), plus a leading
 * or trailing space, which RFC 9113 Section 8.2.1 forbids at the edges of a field value.
 */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {readonly string[]} acc @returns {string} */
function acr_grpc_codec__pctEncLoop(s, i, n, acc) {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const c = al_at(s, i);
    return acr_grpc_codec__pctEncLoop(s, al_wrap((i + 1n)), n, cons(
      (
        ((c < 32n) ||
          (c > 126n) ||
          (c === 37n) ||
          ((c === 32n) && ((i === 0n) || (i === al_wrap((n - 1n))))))
          ? ("%" + acr_grpc_codec__hexChar((c >> 4n)) + acr_grpc_codec__hexChar((c & 15n)))
          : al_sub(s, i, al_wrap((i + 1n)))
      ),
      acc
    ));
  }
}

/** Percent-encode a status message for the grpc-message header. */
/** @param {string} s @returns {string} */
function acr_grpc_codec__grpcPctEncode(s) {
  return acr_grpc_codec__pctEncLoop(s, 0n, al_len(s), null);
}

/** Decode %XX escapes; malformed escapes are kept verbatim as the gRPC spec requires. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {readonly string[]} acc @returns {string} */
function acr_grpc_codec__pctDecLoop(s, i, n, acc) {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const c = al_at(s, i);
    if (((c === 37n) &&
      (al_wrap((i + 2n)) < n) &&
      (acr_grpc_codec__hexVal(al_at(s, al_wrap((i + 1n)))) >= 0n) &&
      (acr_grpc_codec__hexVal(al_at(s, al_wrap((i + 2n)))) >= 0n))) {
      return acr_grpc_codec__pctDecLoop(s, al_wrap((i + 3n)), n, cons(
        bytesByte((al_wrap((acr_grpc_codec__hexVal(al_at(s, al_wrap((i + 1n)))) << 4n)) | acr_grpc_codec__hexVal(al_at(s, al_wrap((i + 2n)))))),
        acc
      ));
    } else {
      return acr_grpc_codec__pctDecLoop(s, al_wrap((i + 1n)), n, cons(al_sub(s, i, al_wrap((i + 1n))), acc));
    }
  }
}

/** Decode a percent-encoded grpc-message value. */
/** @param {string} s @returns {string} */
function acr_grpc_codec__grpcPctDecode(s) {
  return acr_grpc_codec__pctDecLoop(s, 0n, al_len(s), null);
}

/** The standard Base64 alphabet. */
// local
/** @returns {string} */
function acr_grpc_codec__b64Alpha() {
  return "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
}

/** One Base64 output character for a 6-bit value. */
// local
/** @param {bigint} v @returns {string} */
function acr_grpc_codec__b64Char(v) {
  return al_sub(acr_grpc_codec__b64Alpha(), v, al_wrap((v + 1n)));
}

/** Padded Base64 encoding, three input bytes per step. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {readonly string[]} acc @returns {string} */
function acr_grpc_codec__b64EncLoop(s, i, n, acc) {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const r = al_wrap((n - i));
    const b0 = al_at(s, i);
    const b1 = ((r > 1n) ? al_at(s, al_wrap((i + 1n))) : 0n);
    const b2 = ((r > 2n) ? al_at(s, al_wrap((i + 2n))) : 0n);
    const chunk = (acr_grpc_codec__b64Char((b0 >> 2n)) + acr_grpc_codec__b64Char((al_wrap(((b0 & 3n) << 4n)) | (b1 >> 4n))) + ((r > 1n) ? acr_grpc_codec__b64Char((al_wrap(((b1 & 15n) << 2n)) | (b2 >> 6n))) : "=") + ((r > 2n) ? acr_grpc_codec__b64Char((b2 & 63n)) : "="));
    return acr_grpc_codec__b64EncLoop(s, al_wrap((i + 3n)), n, cons(chunk, acc));
  }
}

/** Base64-encode binary metadata ("-bin" header values). */
/** @param {string} s @returns {string} */
function acr_grpc_codec__grpcBase64Encode(s) {
  return acr_grpc_codec__b64EncLoop(s, 0n, al_len(s), null);
}

/** Value of a standard RFC 4648 Base64 character, or -1. */
// local
/** @param {bigint} c @returns {bigint} */
function acr_grpc_codec__b64Val(c) {
  if (((c >= 65n) && (c <= 90n))) {
    return al_wrap((c - 65n));
  } else if (((c >= 97n) && (c <= 122n))) {
    return al_wrap((c - 71n));
  } else if (((c >= 48n) && (c <= 57n))) {
    return al_wrap((c + 4n));
  } else if ((c === 43n)) {
    return 62n;
  } else if ((c === 47n)) {
    return 63n;
  } else {
    return -1n;
  }
}

/** Decode Base64 sextets from i, accumulating bits; nil on any invalid character. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} bits @param {bigint} nbits @param {readonly string[]} acc @returns {(string | null)} */
function acr_grpc_codec__b64DecLoop(s, i, n, bits, nbits, acc) {
  if ((i >= n)) {
    if (((nbits >= 6n) || (!((bits & al_wrap((al_wrap((1n << (nbits & 63n))) - 1n))) === 0n)))) {
      return null;
    } else {
      return bytesConcat(reverse(acc));
    }
  } else {
    const v = acr_grpc_codec__b64Val(al_at(s, i));
    if ((v < 0n)) {
      return null;
    } else {
      const b = ((al_wrap((bits << 6n)) | v) & 4095n);
      const nb = al_wrap((nbits + 6n));
      if ((nb >= 8n)) {
        return acr_grpc_codec__b64DecLoop(s, al_wrap((i + 1n)), n, b, al_wrap((nb - 8n)), cons(bytesByte(((b >> (al_wrap((nb - 8n)) & 63n)) & 255n)), acc));
      } else {
        return acr_grpc_codec__b64DecLoop(s, al_wrap((i + 1n)), n, b, nb, acc);
      }
    }
  }
}

/** Strip trailing '=' padding (at most two) before decoding. */
// local
/** @param {string} s @param {bigint} n @param {bigint} k @returns {bigint} */
function acr_grpc_codec__b64UnpaddedLen(s, n, k) {
  if (((n > 0n) && (k < 2n) && (al_at(s, al_wrap((n - 1n))) === 61n))) {
    return acr_grpc_codec__b64UnpaddedLen(s, al_wrap((n - 1n)), al_wrap((k + 1n)));
  } else {
    return n;
  }
}

/** Decode padded or unpadded Base64 (gRPC binary metadata); nil when malformed. */
/** @param {string} s @returns {(string | null)} */
function acr_grpc_codec__grpcBase64Decode(s) {
  const n = acr_grpc_codec__b64UnpaddedLen(s, al_len(s), 0n);
  const r = al_mod(n, 4n);
  const pad = al_wrap((al_len(s) - n));
  if (((r === 1n) || ((pad > 0n) && ((r < 2n) || (!(pad === al_wrap((4n - r)))))))) {
    return null;
  } else {
    return acr_grpc_codec__b64DecLoop(s, 0n, n, 0n, 0n, null);
  }
}

/** Parse decimal digits s[i..n) into a 61-bit fixnum; -1 on any non-digit or overflow. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} acc @returns {bigint} */
function acr_grpc_codec__parseDigits(s, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      const d = al_wrap((c - 48n));
      if (((acc > 115292150460684697n) || ((acc === 115292150460684697n) && (d > 5n)))) {
        return -1n;
      } else {
        return acr_grpc_codec__parseDigits(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + d)));
      }
    } else {
      return -1n;
    }
  }
}

/** Ceiling division for non-negative operands. */
// local
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function acr_grpc_codec__ceilDiv(a, b) {
  return al_wrap(al_div(al_wrap((a + al_wrap((b - 1n)))), b));
}

/**
 * Parse a grpc-timeout value (1..8 ASCII digits plus unit H, M, S, m, u or n) into milliseconds,
 * rounding sub-millisecond units up; -1 when malformed.
 */
/** @param {string} s @returns {bigint} */
function acr_grpc_codec__grpcParseTimeout(s) {
  const n = al_len(s);
  if (((n < 2n) || (n > 9n))) {
    return -1n;
  } else {
    const v = acr_grpc_codec__parseDigits(s, 0n, al_wrap((n - 1n)), 0n);
    const unit = al_at(s, al_wrap((n - 1n)));
    if ((v < 0n)) {
      return -1n;
    } else if ((unit === 72n)) {
      return al_wrap((v * 3600000n));
    } else if ((unit === 77n)) {
      return al_wrap((v * 60000n));
    } else if ((unit === 83n)) {
      return al_wrap((v * 1000n));
    } else if ((unit === 109n)) {
      return v;
    } else if ((unit === 117n)) {
      return acr_grpc_codec__ceilDiv(v, 1000n);
    } else if ((unit === 110n)) {
      return acr_grpc_codec__ceilDiv(v, 1000000n);
    } else {
      return -1n;
    }
  }
}

/**
 * Format a millisecond deadline as grpc-timeout ("250m", or whole seconds when too large); a non-positive
 * one is "0m" and seconds round up without overflowing, so the value is always 1..8 digits plus a unit.
 */
/** @param {bigint} ms @returns {string} */
function acr_grpc_codec__grpcFormatTimeout(ms) {
  if ((ms <= 0n)) {
    return "0m";
  } else if ((ms <= 99999999n)) {
    return (al_str(ms) + "m");
  } else {
    return (al_str(acr_grpc_codec__imin(al_wrap((al_wrap(al_div(ms, 1000n)) + ((al_mod(ms, 1000n) === 0n) ? 0n : 1n))), 99999999n)) + "S");
  }
}

/** Map a non-200 HTTP status to a gRPC code (gRPC HTTP-to-gRPC status mapping). */
/** @param {bigint} status @returns {bigint} */
function acr_grpc_codec__grpcHttpStatusToCode(status) {
  if ((status === 400n)) {
    return 13n;
  } else if ((status === 401n)) {
    return 16n;
  } else if ((status === 403n)) {
    return 7n;
  } else if ((status === 404n)) {
    return 12n;
  } else if (((status === 429n) || (status === 502n) || (status === 503n) || (status === 504n))) {
    return 14n;
  } else {
    return 2n;
  }
}

/** True for a valid lowercase metadata name byte: a-z, 0-9, '-', '_', '.'. */
// local
/** @param {bigint} c @returns {boolean} */
function acr_grpc_codec__mdNameByteOk(c) {
  return (
    (al_bool((c >= 97n)) && al_bool((c <= 122n))) ||
    (
      (al_bool((c >= 48n)) && al_bool((c <= 57n))) ||
      (al_bool((c === 45n)) || (al_bool((c === 95n)) || al_bool((c === 46n))))
    )
  );
}

/** Check every byte of a metadata name from i. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_grpc_codec__mdNameLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(acr_grpc_codec__mdNameByteOk(al_at(s, i)))) {
    return acr_grpc_codec__mdNameLoop(s, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** True for a non-empty, lowercase gRPC metadata name. */
// local
/** @param {string} s @returns {boolean} */
function acr_grpc_codec__mdNameOk(s) {
  return ((al_len(s) > 0n) ? acr_grpc_codec__mdNameLoop(s, 0n, al_len(s)) : null);
}

/** Check every byte of an ASCII metadata value from i (printable ASCII and space only). */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_grpc_codec__mdValueLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else if (((al_at(s, i) >= 32n) && (al_at(s, i) <= 126n))) {
    return acr_grpc_codec__mdValueLoop(s, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** True for a printable-ASCII metadata value. */
// local
/** @param {string} s @returns {boolean} */
function acr_grpc_codec__mdValueOk(s) {
  return acr_grpc_codec__mdValueLoop(s, 0n, al_len(s));
}

/** Names an application may never set as custom metadata (transport and gRPC-reserved headers). */
// local
/** @param {string} k @returns {boolean} */
function acr_grpc_codec__mdReserved(k) {
  return al_or(
    acr_grpc_codec__startsWith(k, "grpc-"),
    () => (
      al_equal(k, "content-type") ||
      (
        al_equal(k, "te") ||
        (
          al_equal(k, "user-agent") ||
          (
            al_equal(k, "host") ||
            (
              al_equal(k, "connection") ||
              (
                al_equal(k, "keep-alive") ||
                (
                  al_equal(k, "proxy-connection") ||
                  (al_equal(k, "transfer-encoding") || (al_equal(k, "upgrade") || al_equal(k, "content-length")))
                )
              )
            )
          )
        )
      )
    )
  );
}

/**
 * Encode custom metadata into wire header pairs: names are lowercased, reserved or invalid names
 * are dropped, "-bin" values are Base64-encoded, and other values have surrounding SP/HTAB trimmed
 * (RFC 9113 Section 8.2.1 forbids them on the wire) and must be printable ASCII.
 */
/** @param {ReadonlyMap<string, string>} md @param {readonly string[]} keys @param {readonly [string, string][]} acc @returns {readonly [string, string][]} */
function acr_grpc_codec__mdToWire(md, keys, acc) {
  if ((keys === null)) {
    return reverse(acc);
  } else {
    const k0 = head(keys);
    const k = stringDowncase(k0);
    const v0 = (md.get(k0) ?? null);
    const start = acr_grpc_codec__mdLeft(v0, 0n, al_len(v0));
    const v = (
      al_truthy(acr_grpc_codec__endsWith(k, "-bin"))
        ? v0
        : al_sub(v0, start, acr_grpc_codec__mdRight(v0, start, al_len(v0)))
    );
    if (((!al_truthy(acr_grpc_codec__mdNameOk(k))) || al_truthy(acr_grpc_codec__mdReserved(k)))) {
      return acr_grpc_codec__mdToWire(md, tail(keys), acc);
    } else if (al_truthy(acr_grpc_codec__endsWith(k, "-bin"))) {
      return acr_grpc_codec__mdToWire(md, tail(keys), cons(cons(k, acr_grpc_codec__grpcBase64Encode(v)), acc));
    } else if (al_truthy(acr_grpc_codec__mdValueOk(v))) {
      return acr_grpc_codec__mdToWire(md, tail(keys), cons(cons(k, v), acc));
    } else {
      return acr_grpc_codec__mdToWire(md, tail(keys), acc);
    }
  }
}

/** Trim HTTP optional whitespace from the left of one metadata value. */
// local
/** @param {string} s @param {bigint} i @param {bigint} end @returns {bigint} */
function acr_grpc_codec__mdLeft(s, i, end) {
  if (((i < end) && ((al_at(s, i) === 32n) || (al_at(s, i) === 9n)))) {
    return acr_grpc_codec__mdLeft(s, al_wrap((i + 1n)), end);
  } else {
    return i;
  }
}

/** Trim HTTP optional whitespace from the right of one metadata value. */
// local
/** @param {string} s @param {bigint} start @param {bigint} end @returns {bigint} */
function acr_grpc_codec__mdRight(s, start, end) {
  if (((start < end) &&
    ((al_at(s, al_wrap((end - 1n))) === 32n) || (al_at(s, al_wrap((end - 1n))) === 9n)))) {
    return acr_grpc_codec__mdRight(s, start, al_wrap((end - 1n)));
  } else {
    return end;
  }
}

/** Decode each comma-separated binary metadata occurrence; nil if any occurrence is malformed. */
// local
/** @param {string} s @param {bigint} i @param {readonly string[]} acc @returns {readonly string[]} */
function acr_grpc_codec__mdBinDecode(s, i, acc) {
  const comma = bytesFindByte(s, i, 44n);
  const end = ((comma < 0n) ? al_len(s) : comma);
  const start = acr_grpc_codec__mdLeft(s, i, end);
  const v = acr_grpc_codec__grpcBase64Decode(al_sub(s, start, acr_grpc_codec__mdRight(s, start, end)));
  if ((v === null)) {
    return null;
  } else if ((comma < 0n)) {
    return reverse(cons(v, acc));
  } else {
    return acr_grpc_codec__mdBinDecode(s, al_wrap((comma + 1n)), cons(v, acc));
  }
}

/** Use a key that cannot occur on the wire to retain repeated binary values alongside the first. */
// local
/** @param {string} k @returns {string} */
function acr_grpc_codec__mdBinKey(k) {
  return (":grpc-bin:" + k);
}

/**
 * Read all decoded occurrences of a binary metadata key, in wire order.
 * The ordinary metadata lookup still returns the first occurrence for compatibility.
 */
/** @param {ReadonlyMap<string, string>} md @param {string} k @returns {readonly string[]} */
function acr_grpc_codec__grpcBinaryMetadataValues(md, k) {
  const multi = acr_grpc_codec__mdBinKey(k);
  if (md.has(multi)) {
    return acr_grpc_codec__mdBinDecode((md.get(multi) ?? null), 0n, null);
  } else if ((al_truthy(acr_grpc_codec__endsWith(k, "-bin")) && md.has(k))) {
    return [(md.get(k) ?? null)];
  } else {
    return null;
  }
}

/** Decode binary metadata, retaining repeated occurrences and dropping malformed values. */
// local
/** @param {ReadonlyMap<string, string>} hdrs @param {readonly string[]} keys @param {ReadonlyMap<string, string>} acc @returns {ReadonlyMap<string, string>} */
function acr_grpc_codec__mdFromWire(hdrs, keys, acc) {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    const v = (hdrs.get(k) ?? null);
    if (al_truthy(acr_grpc_codec__endsWith(k, "-bin"))) {
      const ds = acr_grpc_codec__mdBinDecode(v, 0n, null);
      return acr_grpc_codec__mdFromWire(hdrs, tail(keys), ((ds === null) ? acc : ((tail(ds) === null) ? mapPut(acc, k, head(ds)) : mapPut(mapPut(acc, k, head(ds)), acr_grpc_codec__mdBinKey(k), v))));
    } else {
      return acr_grpc_codec__mdFromWire(hdrs, tail(keys), mapPut(acc, k, v));
    }
  }
}

/** Decode all "-bin" values of a header map. */
/** @param {ReadonlyMap<string, string>} hdrs @returns {ReadonlyMap<string, string>} */
function acr_grpc_codec__mdDecode(hdrs) {
  return acr_grpc_codec__mdFromWire(hdrs, mapKeys(hdrs), new Map());
}

/** Convert a list of header pairs into a map (later duplicates overwrite earlier ones). */
/** @param {readonly [string, string][]} ps @param {ReadonlyMap<string, string>} acc @returns {ReadonlyMap<string, string>} */
function acr_grpc_codec__pairsToMap(ps, acc) {
  if ((ps === null)) {
    return acc;
  } else {
    return acr_grpc_codec__pairsToMap(tail(ps), mapPut(acc, head(head(ps)), tail(head(ps))));
  }
}

/** True when a content-type names the gRPC protocol ("application/grpc", "+proto", ";params"). */
/** @param {string} ct @returns {boolean} */
function acr_grpc_codec__grpcContentTypeP(ct) {
  const c = stringDowncase(ct);
  return (
    al_equal(c, "application/grpc")
      ? true
      : al_or(
        acr_grpc_codec__startsWith(c, "application/grpc+"),
        () => acr_grpc_codec__startsWith(c, "application/grpc;")
      )
  );
}

/** Validated request header block: err is "" when well-formed. */
class AcrGrpcCodec__GsReqHdrs {
  constructor(err, pseudo, headers) {
    this.err = err;
    this.pseudo = pseudo;
    this.headers = headers;
    Object.freeze(this);
  }
}

/** Per-connection HTTP/2 control-frame and rapid-reset flood counters (CVE-2019-9512/9515, CVE-2023-44487). */
class AcrGrpcCodec__GsFlood {
  constructor(ctlFrames, opened, resets) {
    this.ctlFrames = ctlFrames;
    this.opened = opened;
    this.resets = resets;
    Object.freeze(this);
  }
}

/** Construct zeroed flood counters for a fresh gRPC HTTP/2 connection. */
/** @returns {AcrGrpcCodec__GsFlood} */
function acr_grpc_codec__gsFloodNew() {
  return acr_grpc_codec__makeGsflood(0n, 0n, 0n);
}

/** Count one non-ACK PING or SETTINGS control frame; returns nil once the 1024-frame flood cap is exceeded. */
/** @param {AcrGrpcCodec__GsFlood} fl @returns {(AcrGrpcCodec__GsFlood | null)} */
function acr_grpc_codec__gsFloodCtl(fl) {
  const n = al_wrap((acr_grpc_codec__gsfloodCtlFrames(fl) + 1n));
  if ((n > 1024n)) {
    return null;
  } else {
    return acr_grpc_codec__gsfloodWithCtlFrames(fl, n);
  }
}

/** Count one newly opened peer stream for rapid-reset ratio accounting. */
/** @param {AcrGrpcCodec__GsFlood} fl @returns {AcrGrpcCodec__GsFlood} */
function acr_grpc_codec__gsFloodOpen(fl) {
  return acr_grpc_codec__gsfloodWithOpened(fl, al_wrap((acr_grpc_codec__gsfloodOpened(fl) + 1n)));
}

/** Count one peer RST_STREAM; returns nil once resets exceed opened/2 + 100 (CVE-2023-44487 rapid-reset cap). */
/** @param {AcrGrpcCodec__GsFlood} fl @returns {(AcrGrpcCodec__GsFlood | null)} */
function acr_grpc_codec__gsFloodReset(fl) {
  const nr = al_wrap((acr_grpc_codec__gsfloodResets(fl) + 1n));
  if ((nr > al_wrap(((acr_grpc_codec__gsfloodOpened(fl) >> 1n) + 100n)))) {
    return null;
  } else {
    return acr_grpc_codec__gsfloodWithResets(fl, nr);
  }
}

/** Connection-specific header names forbidden in HTTP/2 (RFC 9113 Section 8.2.2). */
// local
/** @param {string} k @returns {boolean} */
function acr_grpc_codec__connSpecificP(k) {
  return (
    al_equal(k, "connection") ||
    (
      al_equal(k, "keep-alive") ||
      (
        al_equal(k, "proxy-connection") ||
        (al_equal(k, "transfer-encoding") || al_equal(k, "upgrade"))
      )
    )
  );
}

/** True when a header value holds only RFC 9110 field-content bytes (HTAB, SP, VCHAR, obs-text; no CTL/DEL). */
// local
/** @param {string} v @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_grpc_codec__hvOkLoop(v, i, n) {
  if ((i >= n)) {
    return true;
  } else if (al_truthy((() => {
    const c = al_at(v, i);
    return ((al_bool((c < 32n)) && al_bool((!(c === 9n)))) || al_bool((c === 127n)));
  })())) {
    return null;
  } else {
    return acr_grpc_codec__hvOkLoop(v, al_wrap((i + 1n)), n);
  }
}

/** True for ASCII SP or HTAB. */
// local
/** @param {bigint} c @returns {boolean} */
function acr_grpc_codec__wsByteP(c) {
  return (al_bool((c === 32n)) || al_bool((c === 9n)));
}

/** RFC 9113 Section 8.2.1 field value check: valid field-content bytes only and no leading or trailing SP/HTAB. */
// local
/** @param {string} v @returns {boolean} */
function acr_grpc_codec__hvOk(v) {
  const n = al_len(v);
  return (
    al_truthy(acr_grpc_codec__hvOkLoop(v, 0n, n))
      ? (
        al_bool((n === 0n)) ||
        al_bool((!(al_truthy(acr_grpc_codec__wsByteP(al_at(v, 0n))) ||
          al_truthy(acr_grpc_codec__wsByteP(al_at(v, al_wrap((n - 1n))))))))
      )
      : null
  );
}

/** True for a lowercase RFC 9110 tchar byte (RFC 9113 Section 8.2.1 regular field-name alphabet). */
// local
/** @param {bigint} c @returns {boolean} */
function acr_grpc_codec__hnTcharLowerP(c) {
  return (
    (al_bool((c >= 97n)) && al_bool((c <= 122n))) ||
    (
      (al_bool((c >= 48n)) && al_bool((c <= 57n))) ||
      (
        al_bool((c === 45n)) ||
        (
          al_bool((c === 95n)) ||
          (
            al_bool((c === 46n)) ||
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
                              al_bool((c === 94n)) ||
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

/** True when a header name consists strictly of lowercase RFC 9110 tchar bytes. */
// local
/** @param {string} k @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_grpc_codec__hnOkLoop(k, i, n) {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(acr_grpc_codec__hnTcharLowerP(al_at(k, i)))) {
    return acr_grpc_codec__hnOkLoop(k, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** True for a non-empty RFC 9110 token (tchar including A-Z, for :method). */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_grpc_codec__pseudoTokenLoop(s, i, n) {
  if ((i >= n)) {
    return al_bool((n > 0n));
  } else if (al_truthy((() => {
    const c = al_at(s, i);
    return (((c >= 65n) && (c <= 90n)) ? true : acr_grpc_codec__hnTcharLowerP(c));
  })())) {
    return acr_grpc_codec__pseudoTokenLoop(s, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** True for an ASCII letter (A-Z or a-z). */
// local
/** @param {bigint} c @returns {boolean} */
function acr_grpc_codec__asciiAlphaP(c) {
  return ((al_bool((c >= 65n)) && al_bool((c <= 90n))) || (al_bool((c >= 97n)) && al_bool((c <= 122n))));
}

/** True for an RFC 3986 Section 3.1 scheme tail: *(ALPHA / DIGIT / "+" / "-" / "."). */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_grpc_codec__pseudoSchemeLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else if (al_truthy((() => {
    const c = al_at(s, i);
    return al_or(
      acr_grpc_codec__asciiAlphaP(c),
      () => (
        (al_bool((c >= 48n)) && al_bool((c <= 57n))) ||
        (al_bool((c === 43n)) || (al_bool((c === 45n)) || al_bool((c === 46n))))
      )
    );
  })())) {
    return acr_grpc_codec__pseudoSchemeLoop(s, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** True for a valid RFC 3986 :scheme pseudo-header. */
// local
/** @param {string} s @returns {boolean} */
function acr_grpc_codec__pseudoSchemeOk(s) {
  return (
    (al_len(s) > 0n)
      ? (
        al_truthy(acr_grpc_codec__asciiAlphaP(al_at(s, 0n)))
          ? acr_grpc_codec__pseudoSchemeLoop(s, 1n, al_len(s))
          : null
      )
      : null
  );
}

/** True for a valid RFC 9113 Section 8.3.1 :authority or host value (non-empty host[:port]). */
// local
/** @param {string} a @returns {boolean} */
function acr_grpc_codec__pseudoAuthorityOk(a) {
  return ((al_len(a) > 0n) ? h1x.validHostValueP(a) : null);
}

/** True for message-framing/routing headers forbidden in trailers (RFC 9110 Section 6.5.1). */
// local
/** @param {string} k @returns {boolean} */
function acr_grpc_codec__gsForbiddenTrailerP(k) {
  return (al_equal(k, "content-length") || (al_equal(k, "host") || al_equal(k, "te")));
}

/** Parse a non-empty decimal content-length value, or -1 if malformed or overflowing. */
// local
/** @param {string} v @returns {bigint} */
function acr_grpc_codec__gsParseClen(v) {
  if ((al_len(v) === 0n)) {
    return -1n;
  } else {
    return acr_grpc_codec__parseDigits(v, 0n, al_len(v), 0n);
  }
}

/** Declared request content-length from validated headers, or -1 when absent. */
/** @param {ReadonlyMap<string, string>} hs @returns {bigint} */
function acr_grpc_codec__gsHdrClen(hs) {
  if (hs.has("content-length")) {
    return acr_grpc_codec__gsParseClen((hs.get("content-length") ?? null));
  } else {
    return -1n;
  }
}

/** True for a valid RFC 9113 Section 8.3.1 :path (visible non-space ASCII; starts with '/' or '*' for OPTIONS). */
// local
/** @param {string} method @param {string} scheme @param {string} path @returns {boolean} */
function acr_grpc_codec__pseudoPathOk(method, scheme, path) {
  const n = al_len(path);
  const sl = stringDowncase(scheme);
  return (
    (n > 0n)
      ? (
        al_truthy(acr_grpc_codec__pathOkLoop(path, 0n, n))
          ? (
            al_bool((!(al_equal(sl, "http") || al_equal(sl, "https")))) ||
            (al_bool((al_at(path, 0n) === 47n)) || (al_equal(method, "OPTIONS") && al_equal(path, "*")))
          )
          : null
      )
      : null
  );
}

/** A failed header validation result carrying detail d. */
/** @param {ReadonlyMap<string, string>} ps @param {ReadonlyMap<string, string>} hs @param {string} d @returns {AcrGrpcCodec__GsReqHdrs} */
function acr_grpc_codec__makeGsreqhdrsErr(ps, hs, d) {
  return acr_grpc_codec__makeGsreqhdrs(d, ps, hs);
}

/** Join each field once, in wire order, keeping cookies' distinct HTTP/2 separator. */
// local
/** @param {ReadonlyMap<string, readonly string[]>} frags @param {readonly string[]} ks @param {ReadonlyMap<string, string>} out @returns {ReadonlyMap<string, string>} */
function acr_grpc_codec__gsJoinHdrs(frags, ks, out) {
  if ((ks === null)) {
    return out;
  } else {
    const k = head(ks);
    const parts = (frags.get(k) ?? null);
    return acr_grpc_codec__gsJoinHdrs(frags, tail(ks), mapPut(out, k, bytesConcat(reverse(parts))));
  }
}

/** Validate decoded fields in wire order; hold duplicates as fragments until the entire list is valid. */
/** @param {readonly [string, string][]} pairs @param {boolean} trailersP @param {boolean} seenReg @param {AcrGrpcCodec__GsReqHdrs} r @param {ReadonlyMap<string, readonly string[]>} frags @returns {AcrGrpcCodec__GsReqHdrs} */
function acr_grpc_codec__gsParseHdrs(pairs, trailersP, seenReg, r, frags) {
  if ((pairs === null)) {
    return acr_grpc_codec__gsreqhdrsWithHeaders(
      r,
      (
        al_truthy(trailersP)
          ? new Map()
          : acr_grpc_codec__gsJoinHdrs(frags, mapKeys(frags), new Map())
      )
    );
  } else {
    const k = head(head(pairs));
    const v = tail(head(pairs));
    const ps = acr_grpc_codec__gsreqhdrsPseudo(r);
    const hs = acr_grpc_codec__gsreqhdrsHeaders(r);
    if ((al_len(k) === 0n)) {
      return acr_grpc_codec__makeGsreqhdrsErr(ps, hs, "empty header name");
    } else if ((!al_truthy(acr_grpc_codec__hvOk(v)))) {
      return acr_grpc_codec__makeGsreqhdrsErr(ps, hs, "invalid header value");
    } else if ((al_at(k, 0n) === 58n)) {
      if (al_truthy(trailersP)) {
        return acr_grpc_codec__makeGsreqhdrsErr(ps, hs, "pseudo-header in trailers");
      } else if (al_truthy(seenReg)) {
        return acr_grpc_codec__makeGsreqhdrsErr(ps, hs, "pseudo-header after regular header");
      } else if ((!(al_equal(k, ":method") ||
        al_equal(k, ":scheme") ||
        al_equal(k, ":path") ||
        al_equal(k, ":authority")))) {
        return acr_grpc_codec__makeGsreqhdrsErr(ps, hs, ("unknown pseudo-header " + k));
      } else if (ps.has(k)) {
        return acr_grpc_codec__makeGsreqhdrsErr(ps, hs, ("duplicate pseudo-header " + k));
      } else {
        return acr_grpc_codec__gsParseHdrs(tail(pairs), trailersP, null, acr_grpc_codec__gsreqhdrsWithPseudo(r, mapPut(ps, k, v)), frags);
      }
    } else if ((!(al_truthy(acr_grpc_codec__hnOkLoop(k, 0n, al_len(k)))))) {
      return acr_grpc_codec__makeGsreqhdrsErr(ps, hs, "invalid header name");
    } else if (al_truthy(acr_grpc_codec__connSpecificP(k))) {
      return acr_grpc_codec__makeGsreqhdrsErr(ps, hs, ("connection-specific header " + k));
    } else if ((al_truthy(trailersP) && al_truthy(acr_grpc_codec__gsForbiddenTrailerP(k)))) {
      return acr_grpc_codec__makeGsreqhdrsErr(ps, hs, ("forbidden trailer header " + k));
    } else if (al_equal(k, "te")) {
      if (((!(al_equal(v, "trailers"))) || frags.has("te"))) {
        return acr_grpc_codec__makeGsreqhdrsErr(ps, hs, "te other than single trailers");
      } else {
        return acr_grpc_codec__gsParseHdrs(tail(pairs), trailersP, true, r, mapPut(frags, k, [v]));
      }
    } else if (((!al_truthy(trailersP)) && al_equal(k, "host"))) {
      if ((frags.has("host") || (!al_truthy(acr_grpc_codec__pseudoAuthorityOk(v))))) {
        return acr_grpc_codec__makeGsreqhdrsErr(ps, hs, "duplicate or invalid host header");
      } else {
        return acr_grpc_codec__gsParseHdrs(tail(pairs), trailersP, true, r, mapPut(frags, k, [v]));
      }
    } else if (((!al_truthy(trailersP)) && al_equal(k, "content-length"))) {
      const n = acr_grpc_codec__gsParseClen(v);
      const prev = al_map_get_or(frags, "content-length", null);
      if ((n < 0n)) {
        return acr_grpc_codec__makeGsreqhdrsErr(ps, hs, "invalid content-length");
      } else if (((!(prev === null)) && (!(acr_grpc_codec__gsParseClen(head(prev)) === n)))) {
        return acr_grpc_codec__makeGsreqhdrsErr(ps, hs, "conflicting content-length");
      } else {
        return acr_grpc_codec__gsParseHdrs(tail(pairs), trailersP, true, r, ((prev === null) ? mapPut(frags, k, [v]) : frags));
      }
    } else {
      const prev = al_map_get_or(frags, k, null);
      const parts = ((prev === null) ? [v] : cons(v, cons((al_equal(k, "cookie") ? "; " : ", "), prev)));
      return acr_grpc_codec__gsParseHdrs(tail(pairs), trailersP, true, r, (al_truthy(trailersP) ? frags : mapPut(frags, k, parts)));
    }
  }
}

/** Check required request pseudo-headers and their syntax after parsing (RFC 9113 Section 8.3.1). */
/** @param {readonly [string, string][]} pairs @returns {AcrGrpcCodec__GsReqHdrs} */
function acr_grpc_codec__gsReqHdrs(pairs) {
  const r = acr_grpc_codec__gsParseHdrs(pairs, null, null, acr_grpc_codec__makeGsreqhdrs("", new Map(), new Map()), new Map());
  const ps = acr_grpc_codec__gsreqhdrsPseudo(r);
  const hs = acr_grpc_codec__gsreqhdrsHeaders(r);
  if ((!(al_equal(acr_grpc_codec__gsreqhdrsErr(r), "")))) {
    return r;
  } else if ((!(ps.has(":method") && ps.has(":scheme") && ps.has(":path")))) {
    return acr_grpc_codec__gsreqhdrsWithErr(r, "missing required pseudo-header");
  } else {
    const m = (ps.get(":method") ?? null);
    const sc = (ps.get(":scheme") ?? null);
    const p = (ps.get(":path") ?? null);
    if ((!(al_truthy(acr_grpc_codec__pseudoTokenLoop(m, 0n, al_len(m)))))) {
      return acr_grpc_codec__gsreqhdrsWithErr(r, "invalid :method pseudo-header");
    } else if ((!al_truthy(acr_grpc_codec__pseudoSchemeOk(sc)))) {
      return acr_grpc_codec__gsreqhdrsWithErr(r, "invalid :scheme pseudo-header");
    } else if ((!(al_truthy(acr_grpc_codec__pseudoPathOk(m, sc, p))))) {
      return acr_grpc_codec__gsreqhdrsWithErr(r, "invalid :path pseudo-header");
    } else if ((ps.has(":authority") &&
      (!(al_truthy(acr_grpc_codec__pseudoAuthorityOk((ps.get(":authority") ?? null))))))) {
      return acr_grpc_codec__gsreqhdrsWithErr(r, "invalid :authority pseudo-header");
    } else if ((ps.has(":authority") &&
      hs.has("host") &&
      (!(al_equal(stringDowncase((ps.get(":authority") ?? null)), stringDowncase((hs.get("host") ?? null))))))) {
      return acr_grpc_codec__gsreqhdrsWithErr(r, "conflicting :authority and host");
    } else {
      return r;
    }
  }
}

/** Skip a length-prefixed HPACK literal without decoding its string bytes. */
// local
/** @param {string} block @param {bigint} pos @returns {bigint} */
function acr_grpc_codec__gsHpackSkipStr(block, pos) {
  const __xar_m = h2.acrH2HpackIntDecode(block, pos, 7n);
  if (false) {
    return -1n;
  }
  if (false) {
    if ((size > al_wrap((al_len(block) - start)))) {
      return -1n;
    } else {
      return al_wrap((start + size));
    }
  }
  return null;
}

/** Locate the end of a literal field; indexed fields and size updates end at the prefix integer. */
// local
/** @param {string} block @param {bigint} pos @param {bigint} prefix @returns {bigint} */
function acr_grpc_codec__gsHpackFieldEnd(block, pos, prefix) {
  const __xar_m = h2.acrH2HpackIntDecode(block, pos, prefix);
  if (false) {
    return -1n;
  }
  if (false) {
    if (((prefix === 7n) || (prefix === 5n))) {
      return next;
    } else {
      const val = ((idx === 0n) ? acr_grpc_codec__gsHpackSkipStr(block, next) : next);
      if ((val < 0n)) {
        return -1n;
      } else {
        return acr_grpc_codec__gsHpackSkipStr(block, val);
      }
    }
  }
  return null;
}

/**
 * Decode one representation at a time, charging RFC 7541 field sizes and bounding leading dynamic
 * table size updates before retaining any pair. On overflow close the connection.
 */
/** @param {h2.Hpackctx} ctx @param {string} block @param {bigint} pos @param {bigint} size @param {bigint} count @param {bigint} upds @param {readonly [string, string][]} acc @returns {h2.Hpackdecoderes} */
function acr_grpc_codec__gsHpackDecode(ctx, block, pos, size, count, upds, acc) {
  if ((pos === al_len(block))) {
    return h2.hpackok(reverse(acc), ctx);
  } else {
    const b = al_at(block, pos);
    const prefix = ((b >= 128n) ? 7n : ((b >= 64n) ? 6n : ((b >= 32n) ? 5n : 4n)));
    const next = acr_grpc_codec__gsHpackFieldEnd(block, pos, prefix);
    if ((next < 0n)) {
      return h2.hpackerr("truncated HPACK representation");
    } else if (((prefix === 5n) && (count > 0n))) {
      return h2.hpackerr("HPACK size update after header field");
    } else if (((prefix === 5n) && (upds >= 32n))) {
      return h2.hpackerr("too many HPACK dynamic table size updates");
    } else if (((!(prefix === 5n)) && (count >= 128n))) {
      return h2.hpackerr("too many decoded header fields");
    } else {
      const __xar_m = h2.acrH2HpackDecode(ctx, al_sub(block, pos, next));
      if (false) {
        return h2.hpackerr(detail);
      }
      if (false) {
        if ((fields === null)) {
          return acr_grpc_codec__gsHpackDecode(ctx1, block, next, size, count, al_wrap((upds + 1n)), acc);
        } else {
          const p = head(fields);
          const total = al_wrap((size + al_wrap((32n + al_wrap((al_len(head(p)) + al_len(tail(p))))))));
          if ((total > 65536n)) {
            return h2.hpackerr("decoded header list exceeds 64 KiB");
          } else {
            return acr_grpc_codec__gsHpackDecode(ctx1, block, next, total, al_wrap((count + 1n)), upds, cons(p, acc));
          }
        }
      }
      return null;
    }
  }
}

/** Strip PADDED and PRIORITY fields from a HEADERS payload, failing closed to "" if truncated or over-padded. */
/** @param {bigint} flags @param {string} payload @returns {string} */
function acr_grpc_codec__stripHeaders(flags, payload) {
  const n = al_len(payload);
  const padded = al_bool((!((flags & 8n) === 0n)));
  const prio = al_bool((!((flags & 32n) === 0n)));
  const start = al_wrap(((al_truthy(padded) ? 1n : 0n) + (al_truthy(prio) ? 5n : 0n)));
  if ((start > n)) {
    return "";
  } else {
    const pad = (al_truthy(padded) ? al_at(payload, 0n) : 0n);
    const end = al_wrap((n - pad));
    if ((end <= start)) {
      return "";
    } else {
      return al_sub(payload, start, end);
    }
  }
}

/** Strip PADDED bytes from a DATA payload, failing closed to "" if empty or over-padded. */
/** @param {bigint} flags @param {string} payload @returns {string} */
function acr_grpc_codec__stripData(flags, payload) {
  if (((flags & 8n) === 0n)) {
    return payload;
  } else {
    const n = al_len(payload);
    if ((n <= 0n)) {
      return "";
    } else {
      const end = al_wrap((n - al_at(payload, 0n)));
      if ((end <= 1n)) {
        return "";
      } else {
        return al_sub(payload, 1n, end);
      }
    }
  }
}

/** Sum of fragment lengths. */
/** @param {readonly string[]} xs @param {bigint} acc @returns {bigint} */
function acr_grpc_codec__chunksLen(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return acr_grpc_codec__chunksLen(tail(xs), al_wrap((acc + al_len(head(xs)))));
  }
}

/** Split an HPACK block into HEADERS + CONTINUATION frames no larger than max-frame (clamped >= 1 to guarantee progress). */
/** @param {bigint} sid @param {string} block @param {bigint} off @param {bigint} maxFrame @param {boolean} es @param {boolean} first @param {readonly string[]} acc @returns {string} */
function acr_grpc_codec__headerFrames(sid, block, off, maxFrame, es, first, acc) {
  const n = al_len(block);
  const pos = ((off < 0n) ? 0n : ((off > n) ? n : off));
  const mf = ((maxFrame < 1n) ? 16384n : maxFrame);
  const take = acr_grpc_codec__imin(al_wrap((n - pos)), mf);
  const last = al_bool((al_wrap((pos + take)) >= n));
  const flags = (((al_truthy(first) && al_truthy(es)) ? 1n : 0n) | (al_truthy(last) ? 4n : 0n));
  const frame = h2.acrH2EncodeFrame(
    (al_truthy(first) ? 1n : 9n),
    flags,
    sid,
    al_sub(block, pos, al_wrap((pos + take)))
  );
  const acc1 = cons(frame, acc);
  if (al_truthy(last)) {
    return bytesConcat(reverse(acc1));
  } else {
    return acr_grpc_codec__headerFrames(sid, block, al_wrap((pos + take)), mf, es, null, acc1);
  }
}

/**
 * Trailer pairs carrying grpc-status, an optional percent-encoded grpc-message, and validated custom
 * metadata (the same rules as client metadata).
 */
/** @param {bigint} status @param {string} message @param {ReadonlyMap<string, string>} md @returns {readonly [string, string][]} */
function acr_grpc_codec__statusPairs(status, message, md) {
  const base = (
    (al_len(message) === 0n)
      ? [cons("grpc-status", al_str(status))]
      : [cons("grpc-status", al_str(status)), cons("grpc-message", acr_grpc_codec__grpcPctEncode(message))]
  );
  return append(base, acr_grpc_codec__mdToWire(md, mapKeys(md), null));
}

/** Initial response header pairs for a gRPC response. */
/** @returns {readonly [string, string][]} */
function acr_grpc_codec__respPairs() {
  return [
    cons(":status", "200"),
    cons("content-type", "application/grpc"),
    cons("grpc-accept-encoding", "identity")
  ];
}

/**
 * Request headers for a call: gRPC content-type, te: trailers, optional grpc-timeout, user agent,
 * and validated custom metadata.
 */
/** @param {ReadonlyMap<string, string>} md @param {bigint} timeoutMs @returns {ReadonlyMap<string, string>} */
function acr_grpc_codec__callHeaders(md, timeoutMs) {
  const base = new Map([
    ["content-type", "application/grpc"],
    ["te", "trailers"],
    ["user-agent", "alien-grpc/1.0"]
  ]);
  const b1 = (
    (timeoutMs > 0n)
      ? mapPut(base, "grpc-timeout", acr_grpc_codec__grpcFormatTimeout(timeoutMs))
      : base
  );
  return acr_grpc_codec__pairsToMap(acr_grpc_codec__mdToWire(md, mapKeys(md), null), b1);
}

/** Parse a grpc-status value: a decimal code, or -1 when malformed. */
/** @param {string} s @returns {bigint} */
function acr_grpc_codec__parseStatus(s) {
  if (((al_len(s) === 0n) || (al_len(s) > 2n))) {
    return -1n;
  } else {
    const v = acr_grpc_codec__parseDigits(s, 0n, al_len(s), 0n);
    if ((v > 16n)) {
      return -1n;
    } else {
      return v;
    }
  }
}

/** Check every byte of a request :path from i (visible non-space ASCII only, preventing header injection). */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function acr_grpc_codec__pathOkLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else if (al_truthy((() => {
    const c = al_at(s, i);
    return (al_bool((c >= 33n)) && al_bool((c <= 126n)));
  })())) {
    return acr_grpc_codec__pathOkLoop(s, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** True for a non-empty HTTP/2 :path beginning with '/' and holding only visible ASCII bytes. */
/** @param {string} path @returns {boolean} */
function acr_grpc_codec__grpcPathOk(path) {
  return (
    (al_len(path) > 0n)
      ? ((al_at(path, 0n) === 47n) ? acr_grpc_codec__pathOkLoop(path, 0n, al_len(path)) : null)
      : null
  );
}

/** Summary of one validated RFC 9113 SETTINGS frame applied in O(K + M) instead of O(K * M). */
class AcrGrpcCodec__GrpcSettings {
  constructor(err, hasHt, ht, minHt, iw, mf, ms) {
    this.err = err;
    this.hasHt = hasHt;
    this.ht = ht;
    this.minHt = minHt;
    this.iw = iw;
    this.mf = mf;
    this.ms = ms;
    Object.freeze(this);
  }
}

/** Return t iff SETTINGS payload p[off..n) contains any SETTINGS_INITIAL_WINDOW_SIZE (id 4) entry. */
/** @param {string} p @param {bigint} off @param {bigint} n @returns {boolean} */
function acr_grpc_codec__grpcSettingsHasIwsP(p, off, n) {
  if ((off >= n)) {
    return null;
  } else if ((acr_grpc_codec__rdU16(p, off) === 4n)) {
    return true;
  } else {
    return acr_grpc_codec__grpcSettingsHasIwsP(p, al_wrap((off + 6n)), n);
  }
}

/**
 * Single-pass RFC 9113 Section 6.5.2/6.5.3 SETTINGS validator checking in-order window overflow
 * against max-win and tracking min HEADER_TABLE_SIZE so callers adjust streams and HPACK once.
 */
// local
/** @param {string} p @param {bigint} off @param {bigint} n @param {bigint} oldIw @param {bigint} maxWin @param {boolean} fromServer @param {boolean} hasHt @param {bigint} ht @param {bigint} minHt @param {bigint} iw @param {bigint} mf @param {bigint} ms @returns {AcrGrpcCodec__GrpcSettings} */
function acr_grpc_codec__parseSettingsGo(p, off, n, oldIw, maxWin, fromServer, hasHt, ht, minHt, iw, mf, ms) {
  if ((off >= n)) {
    return acr_grpc_codec__makeGrpcsettings(0n, hasHt, ht, minHt, iw, mf, ms);
  } else {
    const id = acr_grpc_codec__rdU16(p, off);
    const v = acr_grpc_codec__rdU32(p, al_wrap((off + 2n)));
    const next = al_wrap((off + 6n));
    if ((id === 1n)) {
      return acr_grpc_codec__parseSettingsGo(p, next, n, oldIw, maxWin, fromServer, true, v, (al_truthy(hasHt) ? acr_grpc_codec__imin(minHt, v) : v), iw, mf, ms);
    } else if ((id === 2n)) {
      if (al_truthy((al_truthy(fromServer) ? al_bool((!(v === 0n))) : al_bool((v > 1n))))) {
        return acr_grpc_codec__makeGrpcsettings(1n, null, 0n, 0n, iw, mf, ms);
      } else {
        return acr_grpc_codec__parseSettingsGo(p, next, n, oldIw, maxWin, fromServer, hasHt, ht, minHt, iw, mf, ms);
      }
    } else if ((id === 3n)) {
      return acr_grpc_codec__parseSettingsGo(p, next, n, oldIw, maxWin, fromServer, hasHt, ht, minHt, iw, mf, v);
    } else if ((id === 4n)) {
      if (((v > 2147483647n) || (al_wrap((maxWin + al_wrap((v - oldIw)))) > 2147483647n))) {
        return acr_grpc_codec__makeGrpcsettings(3n, null, 0n, 0n, iw, mf, ms);
      } else {
        return acr_grpc_codec__parseSettingsGo(p, next, n, oldIw, maxWin, fromServer, hasHt, ht, minHt, v, mf, ms);
      }
    } else if ((id === 5n)) {
      if (((v < 16384n) || (v > 16777215n))) {
        return acr_grpc_codec__makeGrpcsettings(1n, null, 0n, 0n, iw, mf, ms);
      } else {
        return acr_grpc_codec__parseSettingsGo(p, next, n, oldIw, maxWin, fromServer, hasHt, ht, minHt, iw, v, ms);
      }
    } else {
      return acr_grpc_codec__parseSettingsGo(p, next, n, oldIw, maxWin, fromServer, hasHt, ht, minHt, iw, mf, ms);
    }
  }
}

/** Validate SETTINGS payload p in O(K), checking intermediate INITIAL_WINDOW_SIZE overflow against max-win. */
/** @param {string} p @param {bigint} oldIw @param {bigint} maxWin @param {bigint} oldMf @param {bigint} oldMs @param {boolean} fromServer @returns {AcrGrpcCodec__GrpcSettings} */
function acr_grpc_codec__grpcParseSettings(p, oldIw, maxWin, oldMf, oldMs, fromServer) {
  return acr_grpc_codec__parseSettingsGo(p, 0n, al_len(p), oldIw, maxWin, fromServer, null, 0n, 0n, oldIw, oldMf, oldMs);
}

