// [Alien pure view (ts) | 79 fns, 6 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

import * as huff from "./acr_huff";

import * as res from "./result";

export namespace acr_h3_qpack {
  // export: qpackentry, make-qpackentry, qpackentry-abs-idx, qpackentry-name, qpackentry-value, qpackentry-size, qpacksecref, make-qpacksecref, qpacksecref-ric, qpacksecref-min-ref, qpacktable, make-qpacktable, qpacktable-max-cap, qpacktable-peer-max-cap, qpacktable-cap, qpacktable-size, qpacktable-insert-count, qpacktable-dropped-count, qpacktable-known-received, qpacktable-max-blocked, qpacktable-entries, qpacktable-unacked, qpacktable-unacked-count, qpacktable-huff, qpackstreamres, qpackstreamres-tbl, qpackstreamres-rest, qpackstreamres-err, qpackencres, qpackencres-tbl, qpackencres-enc-insts, qpackencres-block, qpackencres-ric, qpackdecres, qpackdecres-status, qpackdecres-fields, qpackdecres-ric, qpackdecres-err, qpack-static-count, qpack-static-name, qpack-static-val, qpack-static-entry, qpack-static-find, qpack-encode-int, qpack-decode-int, qpack-encode-str, qpack-decode-str, qpack-entry-size, qpack-table-new, qpack-table-new-encoder, qpack-table-set-cap, qpack-table-insert, qpack-table-get-abs, qpack-table-find, qpack-table-blocked-count, qpack-encode-ric, qpack-decode-ric, qpack-enc-set-cap, qpack-enc-insert-name-ref, qpack-enc-insert-literal, qpack-enc-duplicate, qpack-enc-section-ack, qpack-enc-stream-cancel, qpack-enc-ic-inc, qpack-enc-stream-need, qpack-apply-encoder-stream, qpack-apply-decoder-stream, qpack-encode-field-section-static, qpack-decode-field-section-static, qpack-encode-section-dyn, qpack-encode-section-stream, qpack-decode-section-dyn

  /** Largest prefix integer accepted (2^53 - 1) so arithmetic never overflows 61-bit fixnums. */
  // local
  function qintMax(): bigint {
    return 9007199254740991n;
  }

  /** Maximum uncompressed field section size (RFC 9114 Section 4.2.2) and field line count. */
  // local
  function maxFieldSectionSize(): bigint {
    return 65536n;
  }

  // local
  function maxFieldLines(): bigint {
    return 1024n;
  }

  /** Hard ceiling on dynamic table capacity to prevent unbounded memory claims. */
  // local
  function hardMaxTableCap(): bigint {
    return 65536n;
  }

  /** Maximum tracked unacknowledged dynamic field sections per connection (RFC 9204 DoS bound). */
  // local
  function maxUnackedSections(): bigint {
    return 256n;
  }

  /** Emit the continuation bytes of a prefix integer, 7 bits at a time. */
  // local
  function qintTail(v: bigint, acc: readonly string[]): string {
    if ((v < 128n)) {
      return bytesConcat(reverse(cons(bytesByte(v), acc)));
    } else {
      return qintTail((v >> 7n), cons(bytesByte((128n | (v & 127n))), acc));
    }
  }

  /** Encode v with an n-bit prefix (clamped to 1..8, v >= 0); flags supplies the bits above the prefix. */
  export function qpackEncodeInt(flags: bigint, n: bigint, v: bigint): string {
    const nb = ((n < 1n) ? 1n : ((n > 8n) ? 8n : n));
    const val = ((v < 0n) ? 0n : v);
    const maxp = al_wrap((al_wrap((1n << (nb & 63n))) - 1n));
    const fmask = (flags & (255n ^ maxp));
    if ((val < maxp)) {
      return bytesByte((fmask | val));
    } else {
      return (bytesByte((fmask | maxp)) + qintTail(al_wrap((val - maxp)), null));
    }
  }

  /** Fold continuation bytes, rejecting shifts beyond 49 bits and values above qint-max. */
  // local
  function qintLoop(s: string, off: bigint, acc: bigint, shift: bigint): [bigint, bigint] | null {
    if (((off >= al_len(s)) || (shift > 49n))) {
      return null;
    } else if ((al_at(s, off) < 128n)) {
      const v = al_wrap((acc + al_wrap((al_at(s, off) << (shift & 63n)))));
      if (((v < 0n) || (v > qintMax()))) {
        return null;
      } else {
        return cons(v, al_wrap((off + 1n)));
      }
    } else {
      return qintLoop(s, al_wrap((off + 1n)), al_wrap((acc + al_wrap(((al_at(s, off) & 127n) << (shift & 63n))))), al_wrap((shift + 7n)));
    }
  }

  /** Decode an n-bit prefix integer at off as (value . next-offset), or nil when truncated/oversized. */
  export function qpackDecodeInt(s: string, off: bigint, n: bigint): [bigint, bigint] | null {
    if (((off < 0n) || (off >= al_len(s)) || (n < 1n) || (n > 8n))) {
      return null;
    } else {
      const maxp = al_wrap((al_wrap((1n << (n & 63n))) - 1n));
      const v = (al_at(s, off) & maxp);
      if ((v < maxp)) {
        return cons(v, al_wrap((off + 1n)));
      } else {
        return qintLoop(s, al_wrap((off + 1n)), maxp, 0n);
      }
    }
  }

  /**
   * Encode a string literal with an n-bit length prefix under flags, optionally using Huffman coding
   * when use-huff is set and the Huffman form is strictly shorter than raw bytes.
   */
  export function qpackEncodeStr(flags: bigint, n: bigint, s: string, useHuff: boolean, ht: huff.Hufftable | null): string {
    if ((al_truthy(useHuff) && (!(ht === null)) && (al_len(s) > 0n))) {
      const hs = huff.acrHuffEncodeWith(ht, s);
      if ((al_len(hs) < al_len(s))) {
        return (qpackEncodeInt((flags | al_wrap((1n << (n & 63n)))), n, al_len(hs)) + hs);
      } else {
        return (qpackEncodeInt(flags, n, al_len(s)) + s);
      }
    } else {
      return (qpackEncodeInt(flags, n, al_len(s)) + s);
    }
  }

  /**
   * Decode a string literal whose H bit is bit n of the first byte, enforcing max-out decoded bytes.
   * Rejects Huffman strings when allow-huff is nil, and rejects invalid RFC 7541 padding/EOS when t.
   */
  export function qpackDecodeStr(s: string, off: bigint, n: bigint, allowHuff: boolean, ht: huff.Hufftable | null, maxOut: bigint): [string, bigint] | null {
    if (((off < 0n) || (off >= al_len(s)) || (n < 1n) || (n > 7n))) {
      return null;
    } else {
      const hbit = al_bool((!((al_at(s, off) & al_wrap((1n << (n & 63n)))) === 0n)));
      if ((al_truthy(hbit) && (!al_truthy(allowHuff)))) {
        return null;
      } else {
        const r = qpackDecodeInt(s, off, n);
        if (((r === null) || (head(r) < 0n) || (head(r) > al_wrap((al_len(s) - tail(r)))))) {
          return null;
        } else {
          const start = tail(r);
          const end = al_wrap((start + head(r)));
          if ((!al_truthy(hbit))) {
            if ((head(r) > maxOut)) {
              return null;
            } else {
              return cons(al_sub(s, start, end), end);
            }
          } else {
            const tbl = ((ht === null) ? huff.acrHuffBuildTable() : ht);
            const __xar_m = huff.acrHuffDecodeRangeWith(tbl, s, start, end, maxOut);
            if (false) {
              return cons(v, end);
            }
            if (false) {
              return null;
            }
            return null;
          }
        }
      }
    }
  }

  /** Number of RFC 9204 static table entries. */
  export function qpackStaticCount(): bigint {
    return 99n;
  }

  /** Zero-allocation O(1) lookup of static table field name for indices 0..49. */
  // local
  function stNameLo(i: bigint): string {
    switch (i) {
      case 0n:
      {
        return ":authority";
      }
      case 1n:
      {
        return ":path";
      }
      case 2n:
      {
        return "age";
      }
      case 3n:
      {
        return "content-disposition";
      }
      case 4n:
      {
        return "content-length";
      }
      case 5n:
      {
        return "cookie";
      }
      case 6n:
      {
        return "date";
      }
      case 7n:
      {
        return "etag";
      }
      case 8n:
      {
        return "if-modified-since";
      }
      case 9n:
      {
        return "if-none-match";
      }
      case 10n:
      {
        return "last-modified";
      }
      case 11n:
      {
        return "link";
      }
      case 12n:
      {
        return "location";
      }
      case 13n:
      {
        return "referer";
      }
      case 14n:
      {
        return "set-cookie";
      }
      case 15n:
      {
        return ":method";
      }
      case 16n:
      {
        return ":method";
      }
      case 17n:
      {
        return ":method";
      }
      case 18n:
      {
        return ":method";
      }
      case 19n:
      {
        return ":method";
      }
      case 20n:
      {
        return ":method";
      }
      case 21n:
      {
        return ":method";
      }
      case 22n:
      {
        return ":scheme";
      }
      case 23n:
      {
        return ":scheme";
      }
      case 24n:
      {
        return ":status";
      }
      case 25n:
      {
        return ":status";
      }
      case 26n:
      {
        return ":status";
      }
      case 27n:
      {
        return ":status";
      }
      case 28n:
      {
        return ":status";
      }
      case 29n:
      {
        return "accept";
      }
      case 30n:
      {
        return "accept";
      }
      case 31n:
      {
        return "accept-encoding";
      }
      case 32n:
      {
        return "accept-ranges";
      }
      case 33n:
      {
        return "access-control-allow-headers";
      }
      case 34n:
      {
        return "access-control-allow-headers";
      }
      case 35n:
      {
        return "access-control-allow-origin";
      }
      case 36n:
      {
        return "cache-control";
      }
      case 37n:
      {
        return "cache-control";
      }
      case 38n:
      {
        return "cache-control";
      }
      case 39n:
      {
        return "cache-control";
      }
      case 40n:
      {
        return "cache-control";
      }
      case 41n:
      {
        return "cache-control";
      }
      case 42n:
      {
        return "content-encoding";
      }
      case 43n:
      {
        return "content-encoding";
      }
      case 44n:
      {
        return "content-type";
      }
      case 45n:
      {
        return "content-type";
      }
      case 46n:
      {
        return "content-type";
      }
      case 47n:
      {
        return "content-type";
      }
      case 48n:
      {
        return "content-type";
      }
      case 49n:
      {
        return "content-type";
      }
      default:
      {
        return "";
      }
    }
  }

  /** Zero-allocation O(1) lookup of static table field name for indices 50..98. */
  // local
  function stNameHi(i: bigint): string {
    switch (i) {
      case 50n:
      {
        return "content-type";
      }
      case 51n:
      {
        return "content-type";
      }
      case 52n:
      {
        return "content-type";
      }
      case 53n:
      {
        return "content-type";
      }
      case 54n:
      {
        return "content-type";
      }
      case 55n:
      {
        return "range";
      }
      case 56n:
      {
        return "strict-transport-security";
      }
      case 57n:
      {
        return "strict-transport-security";
      }
      case 58n:
      {
        return "strict-transport-security";
      }
      case 59n:
      {
        return "vary";
      }
      case 60n:
      {
        return "vary";
      }
      case 61n:
      {
        return "x-content-type-options";
      }
      case 62n:
      {
        return "x-xss-protection";
      }
      case 63n:
      {
        return ":status";
      }
      case 64n:
      {
        return ":status";
      }
      case 65n:
      {
        return ":status";
      }
      case 66n:
      {
        return ":status";
      }
      case 67n:
      {
        return ":status";
      }
      case 68n:
      {
        return ":status";
      }
      case 69n:
      {
        return ":status";
      }
      case 70n:
      {
        return ":status";
      }
      case 71n:
      {
        return ":status";
      }
      case 72n:
      {
        return "accept-language";
      }
      case 73n:
      {
        return "access-control-allow-credentials";
      }
      case 74n:
      {
        return "access-control-allow-credentials";
      }
      case 75n:
      {
        return "access-control-allow-headers";
      }
      case 76n:
      {
        return "access-control-allow-methods";
      }
      case 77n:
      {
        return "access-control-allow-methods";
      }
      case 78n:
      {
        return "access-control-allow-methods";
      }
      case 79n:
      {
        return "access-control-expose-headers";
      }
      case 80n:
      {
        return "access-control-request-headers";
      }
      case 81n:
      {
        return "access-control-request-method";
      }
      case 82n:
      {
        return "access-control-request-method";
      }
      case 83n:
      {
        return "alt-svc";
      }
      case 84n:
      {
        return "authorization";
      }
      case 85n:
      {
        return "content-security-policy";
      }
      case 86n:
      {
        return "early-data";
      }
      case 87n:
      {
        return "expect-ct";
      }
      case 88n:
      {
        return "forwarded";
      }
      case 89n:
      {
        return "if-range";
      }
      case 90n:
      {
        return "origin";
      }
      case 91n:
      {
        return "purpose";
      }
      case 92n:
      {
        return "server";
      }
      case 93n:
      {
        return "timing-allow-origin";
      }
      case 94n:
      {
        return "upgrade-insecure-requests";
      }
      case 95n:
      {
        return "user-agent";
      }
      case 96n:
      {
        return "x-forwarded-for";
      }
      case 97n:
      {
        return "x-frame-options";
      }
      case 98n:
      {
        return "x-frame-options";
      }
      default:
      {
        return "";
      }
    }
  }

  /** Zero-allocation O(1) lookup of static table field value for indices 0..49. */
  // local
  function stValLo(i: bigint): string {
    switch (i) {
      case 1n:
      {
        return "/";
      }
      case 2n:
      {
        return "0";
      }
      case 4n:
      {
        return "0";
      }
      case 15n:
      {
        return "CONNECT";
      }
      case 16n:
      {
        return "DELETE";
      }
      case 17n:
      {
        return "GET";
      }
      case 18n:
      {
        return "HEAD";
      }
      case 19n:
      {
        return "OPTIONS";
      }
      case 20n:
      {
        return "POST";
      }
      case 21n:
      {
        return "PUT";
      }
      case 22n:
      {
        return "http";
      }
      case 23n:
      {
        return "https";
      }
      case 24n:
      {
        return "103";
      }
      case 25n:
      {
        return "200";
      }
      case 26n:
      {
        return "304";
      }
      case 27n:
      {
        return "404";
      }
      case 28n:
      {
        return "503";
      }
      case 29n:
      {
        return "*/*";
      }
      case 30n:
      {
        return "application/dns-message";
      }
      case 31n:
      {
        return "gzip, deflate, br";
      }
      case 32n:
      {
        return "bytes";
      }
      case 33n:
      {
        return "cache-control";
      }
      case 34n:
      {
        return "content-type";
      }
      case 35n:
      {
        return "*";
      }
      case 36n:
      {
        return "max-age=0";
      }
      case 37n:
      {
        return "max-age=2592000";
      }
      case 38n:
      {
        return "max-age=604800";
      }
      case 39n:
      {
        return "no-cache";
      }
      case 40n:
      {
        return "no-store";
      }
      case 41n:
      {
        return "public, max-age=31536000";
      }
      case 42n:
      {
        return "br";
      }
      case 43n:
      {
        return "gzip";
      }
      case 44n:
      {
        return "application/dns-message";
      }
      case 45n:
      {
        return "application/javascript";
      }
      case 46n:
      {
        return "application/json";
      }
      case 47n:
      {
        return "application/x-www-form-urlencoded";
      }
      case 48n:
      {
        return "image/gif";
      }
      case 49n:
      {
        return "image/jpeg";
      }
      default:
      {
        return "";
      }
    }
  }

  /** Zero-allocation O(1) lookup of static table field value for indices 50..98. */
  // local
  function stValHi(i: bigint): string {
    switch (i) {
      case 50n:
      {
        return "image/png";
      }
      case 51n:
      {
        return "text/css";
      }
      case 52n:
      {
        return "text/html; charset=utf-8";
      }
      case 53n:
      {
        return "text/plain";
      }
      case 54n:
      {
        return "text/plain;charset=utf-8";
      }
      case 55n:
      {
        return "bytes=0-";
      }
      case 56n:
      {
        return "max-age=31536000";
      }
      case 57n:
      {
        return "max-age=31536000; includesubdomains";
      }
      case 58n:
      {
        return "max-age=31536000; includesubdomains; preload";
      }
      case 59n:
      {
        return "accept-encoding";
      }
      case 60n:
      {
        return "origin";
      }
      case 61n:
      {
        return "nosniff";
      }
      case 62n:
      {
        return "1; mode=block";
      }
      case 63n:
      {
        return "100";
      }
      case 64n:
      {
        return "204";
      }
      case 65n:
      {
        return "206";
      }
      case 66n:
      {
        return "302";
      }
      case 67n:
      {
        return "400";
      }
      case 68n:
      {
        return "403";
      }
      case 69n:
      {
        return "421";
      }
      case 70n:
      {
        return "425";
      }
      case 71n:
      {
        return "500";
      }
      case 73n:
      {
        return "FALSE";
      }
      case 74n:
      {
        return "TRUE";
      }
      case 75n:
      {
        return "*";
      }
      case 76n:
      {
        return "get";
      }
      case 77n:
      {
        return "get, post, options";
      }
      case 78n:
      {
        return "options";
      }
      case 79n:
      {
        return "content-length";
      }
      case 80n:
      {
        return "content-type";
      }
      case 81n:
      {
        return "get";
      }
      case 82n:
      {
        return "post";
      }
      case 83n:
      {
        return "clear";
      }
      case 85n:
      {
        return "script-src 'none'; object-src 'none'; base-uri 'none'";
      }
      case 86n:
      {
        return "1";
      }
      case 91n:
      {
        return "prefetch";
      }
      case 93n:
      {
        return "*";
      }
      case 94n:
      {
        return "1";
      }
      case 97n:
      {
        return "deny";
      }
      case 98n:
      {
        return "sameorigin";
      }
      default:
      {
        return "";
      }
    }
  }

  /** Static table field name for index i (0..98). */
  export function qpackStaticName(i: bigint): string {
    if ((i < 50n)) {
      return stNameLo(i);
    } else {
      return stNameHi(i);
    }
  }

  /** Static table field value for index i (0..98). */
  export function qpackStaticVal(i: bigint): string {
    if ((i < 50n)) {
      return stValLo(i);
    } else {
      return stValHi(i);
    }
  }

  /** Static table entry i (0..98) as (name . value). */
  export function qpackStaticEntry(i: bigint): [string, string] {
    return cons(qpackStaticName(i), qpackStaticVal(i));
  }

  /** Linear scan of static table entries from i..98; returns matching index or -1. */
  // local
  function stFindLoop(name: string, value: string, wantValue: boolean, i: bigint): bigint {
    if ((i >= 99n)) {
      return -1n;
    } else if ((al_equal(qpackStaticName(i), name) &&
      ((!al_truthy(wantValue)) || al_equal(qpackStaticVal(i), value)))) {
      return i;
    } else {
      return stFindLoop(name, value, wantValue, al_wrap((i + 1n)));
    }
  }

  /** Find first static table entry matching name (and value when want-value), or -1. */
  export function qpackStaticFind(name: string, value: string, wantValue: boolean): bigint {
    return stFindLoop(name, value, wantValue, 0n);
  }

  /** One entry stored in the QPACK dynamic table with its RFC 9204 Section 3.2.1 byte size. */
  export interface QpackEntry {
    readonly absIdx: bigint;
    readonly name: string;
    readonly value: string;
    readonly size: bigint;
  }

  /**
   * One unacknowledged field section sent on a stream: its Required Insert Count (> 0) and lowest
   * referenced absolute dynamic entry index (>= 0, < ric).
   */
  export interface QpackSecRef {
    readonly ric: bigint;
    readonly minRef: bigint;
  }

  /**
   * QPACK dynamic table state: FIFO ring indexed by absolute insert count, peer's advertised
   * SETTINGS_QPACK_MAX_TABLE_CAPACITY (for MaxEntries), per-stream unacknowledged refs with a running
   * section count, and Huffman table.
   */
  export interface QpackTable {
    readonly maxCap: bigint;
    readonly peerMaxCap: bigint;
    readonly cap: bigint;
    readonly size: bigint;
    readonly insertCount: bigint;
    readonly droppedCount: bigint;
    readonly knownReceived: bigint;
    readonly maxBlocked: bigint;
    readonly entries: ReadonlyMap<bigint, QpackEntry>;
    readonly unacked: ReadonlyMap<bigint, readonly QpackSecRef[]>;
    readonly unackedCount: bigint;
    readonly huff: huff.Hufftable;
  }

  /** Result of applying an encoder or decoder unidirectional stream buffer. */
  export interface QpackStreamRes {
    readonly tbl: QpackTable;
    readonly rest: string;
    readonly err: bigint;
  }

  /** Result of dynamic QPACK field section encoding: updated table, encoder stream bytes, block, and RIC. */
  export interface QpackEncRes {
    readonly tbl: QpackTable;
    readonly encInsts: string;
    readonly block: string;
    readonly ric: bigint;
  }

  /** Result of dynamic QPACK field section decoding: status 0 ok, 1 blocked (needs ric), 2 error (512). */
  export interface QpackDecRes {
    readonly status: bigint;
    readonly fields: readonly [string, string][];
    readonly ric: bigint;
    readonly err: bigint;
  }

  /** RFC 9204 Section 3.2.1 entry size: len(name) + len(value) + 32. */
  export function qpackEntrySize(name: string, value: string): bigint {
    return al_wrap((32n + al_wrap((al_len(name) + al_len(value)))));
  }

  /** Construct an empty QPACK dynamic table bounded by max-cap and max-blocked streams. */
  export function qpackTableNew(maxCap: bigint, maxBlocked: bigint): QpackTable {
    const mc = ((maxCap < 0n) ? 0n : ((maxCap > hardMaxTableCap()) ? hardMaxTableCap() : maxCap));
    const mb = ((maxBlocked < 0n) ? 0n : ((maxBlocked > 1024n) ? 1024n : maxBlocked));
    return makeQpacktable(mc, mc, 0n, 0n, 0n, 0n, 0n, mb, new Map(), new Map(), 0n, huff.acrHuffBuildTable());
  }

  /**
   * Construct an encoder QPACK dynamic table storing peer's advertised SETTINGS_QPACK_MAX_TABLE_CAPACITY
   * separately from the active capacity eff-cap (RFC 9204 Section 3.2.3 & Section 4.5.1.1).
   */
  export function qpackTableNewEncoder(peerMaxCap: bigint, effCap: bigint, maxBlocked: bigint): QpackTable | null {
    if (((peerMaxCap < 0n) || (effCap < 0n))) {
      return null;
    } else {
      const pmc = ((peerMaxCap > qintMax()) ? qintMax() : peerMaxCap);
      const lim = ((pmc < hardMaxTableCap()) ? pmc : hardMaxTableCap());
      const ec = ((effCap > lim) ? lim : effCap);
      const mb = ((maxBlocked < 0n) ? 0n : ((maxBlocked > 1024n) ? 1024n : maxBlocked));
      return makeQpacktable(ec, pmc, ec, 0n, 0n, 0n, 0n, mb, new Map(), new Map(), 0n, huff.acrHuffBuildTable());
    }
  }

  /** True when a QpackTable's counters, caps, and entry map length are structurally consistent. */
  // local
  function tableConsistentP(t: QpackTable): boolean {
    const mc = qpacktableMaxCap(t);
    const cap = qpacktableCap(t);
    const sz = qpacktableSize(t);
    const ic = qpacktableInsertCount(t);
    const dr = qpacktableDroppedCount(t);
    return (
      al_bool((mc >= 0n)) &&
      (
        al_bool((mc <= hardMaxTableCap())) &&
        (
          al_bool((cap >= 0n)) &&
          (
            al_bool((cap <= mc)) &&
            (
              al_bool((sz >= 0n)) &&
              (
                al_bool((dr >= 0n)) &&
                (al_bool((ic >= dr)) && al_bool((al_len(qpacktableEntries(t)) === al_wrap((ic - dr)))))
              )
            )
          )
        )
      )
    );
  }

  /** Evict oldest entries (lowest absolute indices) until current size <= target-size. */
  // local
  function evictLoop(entries: ReadonlyMap<bigint, QpackEntry>, size: bigint, dropped: bigint, ic: bigint, target: bigint): [ReadonlyMap<bigint, QpackEntry>, [bigint, bigint]] {
    if (((size <= target) || (dropped >= ic))) {
      return cons(entries, cons(((size < 0n) ? 0n : size), dropped));
    } else if ((!entries.has(dropped))) {
      return cons(entries, cons(0n, ic));
    } else {
      const e = (entries.get(dropped) ?? null);
      const ns = al_wrap((size - qpackentrySize(e)));
      return evictLoop(mapDel(entries, dropped), ((ns < 0n) ? 0n : ns), al_wrap((dropped + 1n)), ic, target);
    }
  }

  /** Set active dynamic table capacity (0 <= new-cap <= max-cap), evicting oldest entries as needed. */
  export function qpackTableSetCap(t: QpackTable, newCap: bigint): QpackTable | null {
    if (((!al_truthy(tableConsistentP(t))) || (newCap < 0n) || (newCap > qpacktableMaxCap(t)))) {
      return null;
    } else {
      const ev = evictLoop(qpacktableEntries(t), qpacktableSize(t), qpacktableDroppedCount(t), qpacktableInsertCount(t), newCap);
      return makeQpacktable(
        qpacktableMaxCap(t),
        qpacktablePeerMaxCap(t),
        newCap,
        ev[1][0],
        qpacktableInsertCount(t),
        ev[1][1],
        qpacktableKnownReceived(t),
        qpacktableMaxBlocked(t),
        ev[0],
        qpacktableUnacked(t),
        qpacktableUnackedCount(t),
        qpacktableHuff(t)
      );
    }
  }

  /** Insert (name, value) into the dynamic table; returns nil if entry size exceeds active capacity. */
  export function qpackTableInsert(t: QpackTable, name: string, value: string): QpackTable | null {
    if ((!al_truthy(tableConsistentP(t)))) {
      return null;
    } else {
      const esz = qpackEntrySize(name, value);
      const cap = qpacktableCap(t);
      if ((esz > cap)) {
        return null;
      } else {
        const ic = qpacktableInsertCount(t);
        const ev = evictLoop(qpacktableEntries(t), qpacktableSize(t), qpacktableDroppedCount(t), ic, al_wrap((cap - esz)));
        const ent = makeQpackentry(ic, name, value, esz);
        return makeQpacktable(
          qpacktableMaxCap(t),
          qpacktablePeerMaxCap(t),
          cap,
          al_wrap((ev[1][0] + esz)),
          al_wrap((ic + 1n)),
          ev[1][1],
          qpacktableKnownReceived(t),
          qpacktableMaxBlocked(t),
          mapPut(ev[0], ic, ent),
          qpacktableUnacked(t),
          qpacktableUnackedCount(t),
          qpacktableHuff(t)
        );
      }
    }
  }

  /** Look up a live dynamic table entry by absolute index, or nil if evicted or out of range. */
  export function qpackTableGetAbs(t: QpackTable, abs_2: bigint): QpackEntry | null {
    if (((abs_2 < qpacktableDroppedCount(t)) || (abs_2 >= qpacktableInsertCount(t)))) {
      return null;
    } else if (qpacktableEntries(t).has(abs_2)) {
      return (qpacktableEntries(t).get(abs_2) ?? null);
    } else {
      return null;
    }
  }

  /** Scan dynamic entries from newest (abs) down to dropped for exact or name-only match; -1 on miss. */
  // local
  function dynFindLoop(entries: ReadonlyMap<bigint, QpackEntry>, abs_2: bigint, dropped: bigint, name: string, value: string, wantValue: boolean): bigint {
    if (((abs_2 < dropped) || (!entries.has(abs_2)))) {
      return -1n;
    } else {
      const e = (entries.get(abs_2) ?? null);
      if ((al_equal(qpackentryName(e), name) &&
        ((!al_truthy(wantValue)) || al_equal(qpackentryValue(e), value)))) {
        return abs_2;
      } else {
        return dynFindLoop(entries, al_wrap((abs_2 - 1n)), dropped, name, value, wantValue);
      }
    }
  }

  /** Find the newest live dynamic table entry matching name (and value when want-value), or -1. */
  export function qpackTableFind(t: QpackTable, name: string, value: string, wantValue: boolean): bigint {
    if ((!al_truthy(tableConsistentP(t)))) {
      return -1n;
    } else {
      return dynFindLoop(qpacktableEntries(t), al_wrap((qpacktableInsertCount(t) - 1n)), qpacktableDroppedCount(t), name, value, wantValue);
    }
  }

  /** RFC 9204 Section 4.5.1.1 wire encoding of Required Insert Count. */
  export function qpackEncodeRic(maxCap: bigint, ric: bigint): bigint {
    const me = al_wrap(al_div(maxCap, 32n));
    if (((ric <= 0n) || (me <= 0n))) {
      return 0n;
    } else {
      return al_wrap((al_mod(ric, al_wrap((2n * me))) + 1n));
    }
  }

  /** RFC 9204 Section 4.5.1.1 wire decoding of Encoded Insert Count; returns decoded RIC >= 0, or -1 on error. */
  export function qpackDecodeRic(maxCap: bigint, totalInserts: bigint, encRic: bigint): bigint {
    if ((encRic === 0n)) {
      return 0n;
    } else if (((maxCap < 0n) || (totalInserts < 0n))) {
      return -1n;
    } else {
      const me = al_wrap(al_div(maxCap, 32n));
      if (((me <= 0n) || (totalInserts > al_wrap((1152921504606846975n - me))))) {
        return -1n;
      } else {
        const fr = al_wrap((2n * me));
        if (((encRic < 0n) || (encRic > fr))) {
          return -1n;
        } else {
          const maxv = al_wrap((totalInserts + me));
          const maxw = al_wrap((al_wrap(al_div(maxv, fr)) * fr));
          if ((al_wrap((encRic - 1n)) > al_wrap((1152921504606846975n - maxw)))) {
            return -1n;
          } else {
            const r0 = al_wrap((maxw + al_wrap((encRic - 1n))));
            if ((r0 <= maxv)) {
              if ((r0 === 0n)) {
                return -1n;
              } else {
                return r0;
              }
            } else if ((r0 <= fr)) {
              return -1n;
            } else {
              const r1 = al_wrap((r0 - fr));
              if ((r1 <= 0n)) {
                return -1n;
              } else {
                return r1;
              }
            }
          }
        }
      }
    }
  }

  /** Encode Set Dynamic Table Capacity (001xxxxx, 5-bit prefix). */
  export function qpackEncSetCap(cap: bigint): string {
    return qpackEncodeInt(32n, 5n, cap);
  }

  /** Encode Insert With Name Reference (1Txxxxxx, 6-bit prefix + value string literal). */
  export function qpackEncInsertNameRef(static_: boolean, idx: bigint, val: string, useHuff: boolean, ht: huff.Hufftable): string {
    return (qpackEncodeInt((al_truthy(static_) ? 192n : 128n), 6n, idx) + qpackEncodeStr(0n, 7n, val, useHuff, ht));
  }

  /** Encode Insert With Literal Name (01Hxxxxx, 5-bit prefix name + 7-bit prefix value). */
  export function qpackEncInsertLiteral(name: string, val: string, useHuff: boolean, ht: huff.Hufftable): string {
    return (qpackEncodeStr(64n, 5n, name, useHuff, ht) + qpackEncodeStr(0n, 7n, val, useHuff, ht));
  }

  /** Encode Duplicate (000xxxxx, 5-bit prefix relative dynamic index). */
  export function qpackEncDuplicate(relIdx: bigint): string {
    return qpackEncodeInt(0n, 5n, relIdx);
  }

  /** Encode Section Acknowledgment (1xxxxxxx, 7-bit prefix stream id). */
  export function qpackEncSectionAck(sid: bigint): string {
    return qpackEncodeInt(128n, 7n, sid);
  }

  /** Encode Stream Cancellation (01xxxxxx, 6-bit prefix stream id). */
  export function qpackEncStreamCancel(sid: bigint): string {
    return qpackEncodeInt(64n, 6n, sid);
  }

  /** Encode Insert Count Increment (00xxxxxx, 6-bit prefix increment > 0). */
  export function qpackEncIcInc(inc: bigint): string {
    return qpackEncodeInt(0n, 6n, inc);
  }

  /** Walk continuation bytes to distinguish truncation from shift overflow or value > max-val. */
  // local
  function intTruncLoop(s: string, off: bigint, acc: bigint, shift: bigint, maxVal: bigint): boolean {
    if (((shift > 49n) || (acc > maxVal))) {
      return null;
    } else if ((off >= al_len(s))) {
      return true;
    } else if ((al_at(s, off) < 128n)) {
      return null;
    } else {
      const nextAcc = al_wrap((acc + al_wrap(((al_at(s, off) & 127n) << (shift & 63n)))));
      if (((nextAcc < 0n) || (nextAcc > maxVal))) {
        return null;
      } else {
        return intTruncLoop(s, al_wrap((off + 1n)), nextAcc, al_wrap((shift + 7n)), maxVal);
      }
    }
  }

  /** True when a prefix integer starting at off is truncated and can still decode <= max-val. */
  // local
  function intTruncatedBoundedP(s: string, off: bigint, n: bigint, maxVal: bigint): boolean {
    const lim = al_len(s);
    if ((maxVal < 0n)) {
      return null;
    } else if ((off >= lim)) {
      return true;
    } else {
      const maxp = al_wrap((al_wrap((1n << (n & 63n))) - 1n));
      if ((((al_at(s, off) & maxp) < maxp) || (maxp > maxVal))) {
        return null;
      } else {
        return intTruncLoop(s, al_wrap((off + 1n)), maxp, 0n, maxVal);
      }
    }
  }

  /** True when a prefix integer starting at off is merely truncated (more stream bytes may complete it). */
  // local
  function intTruncatedP(s: string, off: bigint, n: bigint): boolean {
    return intTruncatedBoundedP(s, off, n, qintMax());
  }

  /**
   * Maximum wire bytes for a string literal of at most max-len decoded bytes.
   * When the Huffman H bit (bit n) is set, RFC 7541 Appendix B codes use up to 30 bits/byte + 7 pad bits.
   */
  // local
  function strWireMax(s: string, off: bigint, n: bigint, maxLen: bigint): bigint {
    if (((off >= 0n) && (off < al_len(s)) && (!((al_at(s, off) & al_wrap((1n << (n & 63n)))) === 0n)))) {
      return al_wrap(al_div(al_wrap((al_wrap((maxLen * 30n)) + 7n)), 8n));
    } else {
      return maxLen;
    }
  }

  /** True when a string literal starting at off is truncated and its declared wire length fits in str-wire-max. */
  // local
  function strTruncatedP(s: string, off: bigint, n: bigint, maxLen: bigint): boolean {
    if ((maxLen < 0n)) {
      return null;
    } else if ((off >= al_len(s))) {
      return true;
    } else {
      const wmax = strWireMax(s, off, n, maxLen);
      const r = qpackDecodeInt(s, off, n);
      if ((r === null)) {
        return intTruncatedBoundedP(s, off, n, wmax);
      } else {
        return (
          al_bool((head(r) >= 0n)) &&
          (al_bool((head(r) <= wmax)) && al_bool((head(r) > al_wrap((al_len(s) - tail(r))))))
        );
      }
    }
  }

  /** Resolve a QPACK encoder name reference: fixed table when is-st, else relative dynamic index; nil if invalid. */
  // local
  function encRefName(tbl: QpackTable, isSt: boolean, idx: bigint): string | null {
    if (al_truthy(isSt)) {
      if (((idx < 0n) || (idx >= 99n))) {
        return null;
      } else {
        return qpackStaticName(idx);
      }
    } else {
      const e = qpackTableGetAbs(tbl, al_wrap((al_wrap((qpacktableInsertCount(tbl) - 1n)) - idx)));
      if ((e === null)) {
        return null;
      } else {
        return qpackentryName(e);
      }
    }
  }

  /**
   * Minimum total buffer length needed for a string literal at off (plus tail following bytes),
   * 0 when all bytes are already present, or -1 if invalid/oversized for str-wire-max.
   */
  // local
  function strNeedBytes(s: string, off: bigint, n: bigint, maxLen: bigint, tail_2: bigint): bigint {
    const slen = al_len(s);
    if ((maxLen < 0n)) {
      return -1n;
    } else if ((off >= slen)) {
      return al_wrap((off + al_wrap((1n + tail_2))));
    } else {
      const wmax = strWireMax(s, off, n, maxLen);
      const r = qpackDecodeInt(s, off, n);
      if ((r === null)) {
        if (al_truthy(intTruncatedBoundedP(s, off, n, wmax))) {
          return al_wrap((slen + 1n));
        } else {
          return -1n;
        }
      } else {
        const dlen = head(r);
        const start = tail(r);
        if (((dlen < 0n) || (dlen > wmax))) {
          return -1n;
        } else {
          const need = al_wrap((al_wrap((start + dlen)) + tail_2));
          if ((need > slen)) {
            return need;
          } else {
            return 0n;
          }
        }
      }
    }
  }

  /**
   * Minimum total bytes required before the pending encoder stream instruction at offset 0 of buf
   * can complete: returns > len(buf) when more bytes are needed, 0 when ready to decode, or -1 on error 513.
   */
  export function qpackEncStreamNeed(tbl: QpackTable, buf: string): bigint {
    const slen = al_len(buf);
    if ((slen === 0n)) {
      return 0n;
    } else {
      const b = al_at(buf, 0n);
      const cap = qpacktableCap(tbl);
      if (((b & 128n) === 128n)) {
        if ((cap < 32n)) {
          return -1n;
        } else {
          const isSt = al_bool(((b & 64n) === 64n));
          const ri = qpackDecodeInt(buf, 0n, 6n);
          if ((ri === null)) {
            if (al_truthy(intTruncatedBoundedP(buf, 0n, 6n, (al_truthy(isSt) ? 98n : al_wrap((qpacktableInsertCount(tbl) - 1n)))))) {
              return al_wrap((slen + 1n));
            } else {
              return -1n;
            }
          } else {
            const nm = encRefName(tbl, isSt, head(ri));
            if ((nm === null)) {
              return -1n;
            } else {
              return strNeedBytes(buf, tail(ri), 7n, al_wrap((al_wrap((cap - 32n)) - al_len(nm))), 0n);
            }
          }
        }
      } else if (((b & 192n) === 64n)) {
        const nameMax = al_wrap((cap - 32n));
        const nn = strNeedBytes(buf, 0n, 5n, nameMax, 1n);
        if ((!(nn === 0n))) {
          return nn;
        } else {
          const rn = qpackDecodeStr(buf, 0n, 5n, true, qpacktableHuff(tbl), nameMax);
          if ((rn === null)) {
            return -1n;
          } else {
            return strNeedBytes(buf, tail(rn), 7n, al_wrap((nameMax - al_len(head(rn)))), 0n);
          }
        }
      } else if (((b & 224n) === 32n)) {
        const rc = qpackDecodeInt(buf, 0n, 5n);
        if ((rc === null)) {
          if (al_truthy(intTruncatedBoundedP(buf, 0n, 5n, qpacktableMaxCap(tbl)))) {
            return al_wrap((slen + 1n));
          } else {
            return -1n;
          }
        } else if (((head(rc) < 0n) || (head(rc) > qpacktableMaxCap(tbl)))) {
          return -1n;
        } else {
          return 0n;
        }
      } else {
        const rd = qpackDecodeInt(buf, 0n, 5n);
        if ((rd === null)) {
          if (al_truthy(intTruncatedBoundedP(buf, 0n, 5n, al_wrap((qpacktableInsertCount(tbl) - 1n))))) {
            return al_wrap((slen + 1n));
          } else {
            return -1n;
          }
        } else {
          return 0n;
        }
      }
    }
  }

  /** Apply Insert With Name Reference (1Txxxxxx) at off; status 0=ok, 1=need-more, 2=error 513. */
  // local
  function encInstNameRef(tbl: QpackTable, s: string, off: bigint, isSt: boolean): [bigint, [QpackTable, bigint]] {
    const cap = qpacktableCap(tbl);
    const ht = qpacktableHuff(tbl);
    if ((cap < 32n)) {
      return cons(2n, cons(tbl, off));
    } else {
      const ri = qpackDecodeInt(s, off, 6n);
      if ((ri === null)) {
        return cons(
          (
            al_truthy(intTruncatedBoundedP(s, off, 6n, (al_truthy(isSt) ? 98n : al_wrap((qpacktableInsertCount(tbl) - 1n)))))
              ? 1n
              : 2n
          ),
          cons(tbl, off)
        );
      } else {
        const nm = encRefName(tbl, isSt, head(ri));
        if ((nm === null)) {
          return cons(2n, cons(tbl, off));
        } else {
          const valMax = al_wrap((al_wrap((cap - 32n)) - al_len(nm)));
          if ((valMax < 0n)) {
            return cons(2n, cons(tbl, off));
          } else {
            const rv = qpackDecodeStr(s, tail(ri), 7n, true, ht, valMax);
            if ((rv === null)) {
              return cons((al_truthy(strTruncatedP(s, tail(ri), 7n, valMax)) ? 1n : 2n), cons(tbl, off));
            } else {
              const t2 = qpackTableInsert(tbl, nm, head(rv));
              if ((t2 === null)) {
                return cons(2n, cons(tbl, off));
              } else {
                return cons(0n, cons(t2, tail(rv)));
              }
            }
          }
        }
      }
    }
  }

  /** Apply Insert With Literal Name (01Hxxxxx) at off; status 0=ok, 1=need-more, 2=error 513. */
  // local
  function encInstLitName(tbl: QpackTable, s: string, off: bigint): [bigint, [QpackTable, bigint]] {
    const nameMax = al_wrap((qpacktableCap(tbl) - 32n));
    const ht = qpacktableHuff(tbl);
    if ((nameMax < 0n)) {
      return cons(2n, cons(tbl, off));
    } else {
      const rn = qpackDecodeStr(s, off, 5n, true, ht, nameMax);
      if ((rn === null)) {
        return cons((al_truthy(strTruncatedP(s, off, 5n, nameMax)) ? 1n : 2n), cons(tbl, off));
      } else {
        const valMax = al_wrap((nameMax - al_len(head(rn))));
        if ((valMax < 0n)) {
          return cons(2n, cons(tbl, off));
        } else {
          const rv = qpackDecodeStr(s, tail(rn), 7n, true, ht, valMax);
          if ((rv === null)) {
            return cons((al_truthy(strTruncatedP(s, tail(rn), 7n, valMax)) ? 1n : 2n), cons(tbl, off));
          } else {
            const t2 = qpackTableInsert(tbl, head(rn), head(rv));
            if ((t2 === null)) {
              return cons(2n, cons(tbl, off));
            } else {
              return cons(0n, cons(t2, tail(rv)));
            }
          }
        }
      }
    }
  }

  /**
   * Apply one QPACK encoder stream instruction at off; returns (status . (tbl . next-off)) where
   * status 0 = consumed, 1 = need more bytes, 2 = QPACK_ENCODER_STREAM_ERROR (513).
   */
  // local
  function encInstStep(tbl: QpackTable, s: string, off: bigint): [bigint, [QpackTable, bigint]] {
    const b = al_at(s, off);
    if (((b & 128n) === 128n)) {
      return encInstNameRef(tbl, s, off, al_bool(((b & 64n) === 64n)));
    } else if (((b & 192n) === 64n)) {
      return encInstLitName(tbl, s, off);
    } else if (((b & 224n) === 32n)) {
      const rc = qpackDecodeInt(s, off, 5n);
      if ((rc === null)) {
        return cons((al_truthy(intTruncatedBoundedP(s, off, 5n, qpacktableMaxCap(tbl))) ? 1n : 2n), cons(tbl, off));
      } else {
        const t2 = qpackTableSetCap(tbl, head(rc));
        if ((t2 === null)) {
          return cons(2n, cons(tbl, off));
        } else {
          return cons(0n, cons(t2, tail(rc)));
        }
      }
    } else {
      const rd = qpackDecodeInt(s, off, 5n);
      if ((rd === null)) {
        return cons(
          (
            al_truthy(intTruncatedBoundedP(s, off, 5n, al_wrap((qpacktableInsertCount(tbl) - 1n))))
              ? 1n
              : 2n
          ),
          cons(tbl, off)
        );
      } else {
        const e = qpackTableGetAbs(tbl, al_wrap((al_wrap((qpacktableInsertCount(tbl) - 1n)) - head(rd))));
        if ((e === null)) {
          return cons(2n, cons(tbl, off));
        } else {
          const t2 = qpackTableInsert(tbl, qpackentryName(e), qpackentryValue(e));
          if ((t2 === null)) {
            return cons(2n, cons(tbl, off));
          } else {
            return cons(0n, cons(t2, tail(rd)));
          }
        }
      }
    }
  }

  /** Fold encoder stream instructions over buf[off..len(buf)). */
  // local
  function encStreamLoop(tbl: QpackTable, buf: string, off: bigint): QpackStreamRes {
    if ((off >= al_len(buf))) {
      return makeQpackstreamres(tbl, "", 0n);
    } else {
      const r = encInstStep(tbl, buf, off);
      if ((r[0] === 0n)) {
        return encStreamLoop(r[1][0], buf, r[1][1]);
      } else if ((r[0] === 1n)) {
        return makeQpackstreamres(tbl, al_sub(buf, off, al_len(buf)), 0n);
      } else {
        return makeQpackstreamres(tbl, "", 513n);
      }
    }
  }

  /** Apply incoming bytes from the peer's QPACK encoder stream (0x02); err=513 on protocol violation. */
  export function qpackApplyEncoderStream(tbl: QpackTable, buf: string): QpackStreamRes {
    return encStreamLoop(tbl, buf, 0n);
  }

  /** Fold decoder stream (0x03) instructions over buf[off..len(buf)); err=514 on protocol violation. */
  // local
  function decStreamLoop(tbl: QpackTable, buf: string, off: bigint): QpackStreamRes {
    if ((off >= al_len(buf))) {
      return makeQpackstreamres(tbl, "", 0n);
    } else {
      const b = al_at(buf, off);
      if (((b & 128n) === 128n)) {
        const r = qpackDecodeInt(buf, off, 7n);
        if ((r === null)) {
          if (al_truthy(intTruncatedP(buf, off, 7n))) {
            return makeQpackstreamres(tbl, al_sub(buf, off, al_len(buf)), 0n);
          } else {
            return makeQpackstreamres(tbl, "", 514n);
          }
        } else if ((head(r) < 0n)) {
          return makeQpackstreamres(tbl, "", 514n);
        } else {
          const sid = head(r);
          const ua = qpacktableUnacked(tbl);
          if (((!ua.has(sid)) || ((ua.get(sid) ?? null) === null))) {
            return makeQpackstreamres(tbl, "", 514n);
          } else {
            const refs = (ua.get(sid) ?? null);
            const ref = head(refs);
            const restRefs = tail(refs);
            const ua2 = ((restRefs === null) ? mapDel(ua, sid) : mapPut(ua, sid, restRefs));
            const uc2 = (() => {
              const n = al_wrap((qpacktableUnackedCount(tbl) - 1n));
              if ((n < 0n)) {
                return 0n;
              } else {
                return n;
              }
            })();
            const kr = qpacktableKnownReceived(tbl);
            const kr2 = ((qpacksecrefRic(ref) > kr) ? qpacksecrefRic(ref) : kr);
            const tbl2 = qpacktableWithUnackedCount(qpacktableWithKnownReceived(qpacktableWithUnacked(tbl, ua2), kr2), uc2);
            return decStreamLoop(tbl2, buf, tail(r));
          }
        }
      } else if (((b & 192n) === 64n)) {
        const r = qpackDecodeInt(buf, off, 6n);
        if ((r === null)) {
          if (al_truthy(intTruncatedP(buf, off, 6n))) {
            return makeQpackstreamres(tbl, al_sub(buf, off, al_len(buf)), 0n);
          } else {
            return makeQpackstreamres(tbl, "", 514n);
          }
        } else if ((head(r) < 0n)) {
          return makeQpackstreamres(tbl, "", 514n);
        } else {
          const sid = head(r);
          const ua = qpacktableUnacked(tbl);
          const tbl2 = (
            ua.has(sid)
              ? (() => {
                const dropN = al_len((ua.get(sid) ?? null));
                const uc2 = al_wrap((qpacktableUnackedCount(tbl) - dropN));
                return qpacktableWithUnackedCount(qpacktableWithUnacked(tbl, mapDel(ua, sid)), ((uc2 < 0n) ? 0n : uc2));
              })()
              : tbl
          );
          return decStreamLoop(tbl2, buf, tail(r));
        }
      } else {
        const r = qpackDecodeInt(buf, off, 6n);
        if ((r === null)) {
          if (al_truthy(intTruncatedP(buf, off, 6n))) {
            return makeQpackstreamres(tbl, al_sub(buf, off, al_len(buf)), 0n);
          } else {
            return makeQpackstreamres(tbl, "", 514n);
          }
        } else if (((head(r) <= 0n) ||
          (head(r) > al_wrap((qpacktableInsertCount(tbl) - qpacktableKnownReceived(tbl)))))) {
          return makeQpackstreamres(tbl, "", 514n);
        } else {
          return decStreamLoop(qpacktableWithKnownReceived(tbl, al_wrap((qpacktableKnownReceived(tbl) + head(r)))), buf, tail(r));
        }
      }
    }
  }

  /** Apply incoming bytes from the peer's QPACK decoder stream (0x03); err=514 on protocol violation. */
  export function qpackApplyDecoderStream(tbl: QpackTable, buf: string): QpackStreamRes {
    return decStreamLoop(tbl, buf, 0n);
  }

  /** Fast-path static QPACK encoding for common HTTP/3 headers (zero static-table linear scan). */
  // local
  function encFieldFast(name: string, value: string): string {
    if ((al_equal(name, ":method") && al_equal(value, "GET"))) {
      return bytesByte(209n);
    } else if ((al_equal(name, ":method") && al_equal(value, "POST"))) {
      return bytesByte(212n);
    } else if ((al_equal(name, ":scheme") && al_equal(value, "https"))) {
      return bytesByte(215n);
    } else if ((al_equal(name, ":status") && al_equal(value, "200"))) {
      return bytesByte(217n);
    } else if ((al_equal(name, ":path") && al_equal(value, "/"))) {
      return bytesByte(193n);
    } else if (al_equal(name, ":path")) {
      return (bytesByte(81n) + qpackEncodeStr(0n, 7n, value, null, null));
    } else if ((al_equal(name, ":authority") && (al_len(value) > 0n))) {
      return (bytesByte(80n) + qpackEncodeStr(0n, 7n, value, null, null));
    } else if (al_equal(name, "content-length")) {
      if (al_equal(value, "0")) {
        return bytesByte(196n);
      } else {
        return (bytesByte(84n) + qpackEncodeStr(0n, 7n, value, null, null));
      }
    } else if ((al_equal(name, "x-content-type-options") && al_equal(value, "nosniff"))) {
      return bytesByte(253n);
    } else if (al_equal(name, "content-type")) {
      if (al_equal(value, "application/json")) {
        return bytesByte(238n);
      } else if (al_equal(value, "text/html; charset=utf-8")) {
        return bytesByte(244n);
      } else if (al_equal(value, "text/plain")) {
        return bytesByte(245n);
      } else if ((al_equal(value, "application/json; charset=utf-8") ||
        al_equal(value, "text/plain; charset=utf-8"))) {
        return (bytesByte(95n) + bytesByte(29n) + qpackEncodeStr(0n, 7n, value, null, null));
      } else {
        return "";
      }
    } else {
      return "";
    }
  }

  /** Encode one field line using only the static table and raw literals. */
  // local
  function encFieldStatic(name: string, value: string): string {
    const fast = encFieldFast(name, value);
    if ((al_len(fast) > 0n)) {
      return fast;
    } else {
      const exact = qpackStaticFind(name, value, true);
      if ((exact >= 0n)) {
        return qpackEncodeInt(192n, 6n, exact);
      } else {
        const ni = qpackStaticFind(name, "", null);
        if ((ni >= 0n)) {
          return (qpackEncodeInt(80n, 4n, ni) + qpackEncodeStr(0n, 7n, value, null, null));
        } else {
          return (qpackEncodeStr(32n, 3n, name, null, null) + qpackEncodeStr(0n, 7n, value, null, null));
        }
      }
    }
  }

  /** Encode static-only field lines in order. */
  // local
  function encFieldsStatic(fs: readonly [string, string][], acc: readonly string[]): string {
    if ((fs === null)) {
      return bytesConcat(reverse(acc));
    } else {
      return encFieldsStatic(tail(fs), cons(encFieldStatic(head(fs)[0], head(fs)[1]), acc));
    }
  }

  /** Encode a static-only field section (Required Insert Count = 0, Delta Base = 0). */
  export function qpackEncodeFieldSectionStatic(fields: readonly [string, string][]): string {
    return (bytesByte(0n) + bytesByte(0n) + encFieldsStatic(fields, null));
  }

  /** Decode one static-only field line at off (rejecting dynamic refs and Huffman literals), bounded by rem bytes. */
  // local
  function decFieldStatic(s: string, off: bigint, rem: bigint): [[string, string], bigint] | null {
    if ((rem < 0n)) {
      return null;
    } else {
      const b = al_at(s, off);
      if (((b & 192n) === 192n)) {
        const r = qpackDecodeInt(s, off, 6n);
        if (((r === null) || (head(r) < 0n) || (head(r) >= 99n))) {
          return null;
        } else {
          return cons(cons(qpackStaticName(head(r)), qpackStaticVal(head(r))), tail(r));
        }
      } else if (((b & 208n) === 80n)) {
        const r = qpackDecodeInt(s, off, 4n);
        if (((r === null) || (head(r) < 0n) || (head(r) >= 99n))) {
          return null;
        } else {
          const nm = qpackStaticName(head(r));
          const vbud = al_wrap((rem - al_len(nm)));
          if ((vbud < 0n)) {
            return null;
          } else {
            const v = qpackDecodeStr(s, tail(r), 7n, null, null, vbud);
            if ((v === null)) {
              return null;
            } else {
              return cons(cons(nm, head(v)), tail(v));
            }
          }
        }
      } else if (((b & 224n) === 32n)) {
        const nm = qpackDecodeStr(s, off, 3n, null, null, rem);
        if ((nm === null)) {
          return null;
        } else {
          const vbud = al_wrap((rem - al_len(head(nm))));
          if ((vbud < 0n)) {
            return null;
          } else {
            const v = qpackDecodeStr(s, tail(nm), 7n, null, null, vbud);
            if ((v === null)) {
              return null;
            } else {
              return cons(cons(head(nm), head(v)), tail(v));
            }
          }
        }
      } else {
        return null;
      }
    }
  }

  /** Decode static-only field lines enforcing RFC 9114 field section size and line limits before allocating literals. */
  // local
  function decFieldsStatic(s: string, off: bigint, size: bigint, n: bigint, acc: readonly [string, string][]): readonly [string, string][] | null {
    if ((off >= al_len(s))) {
      return reverse(acc);
    } else if ((n >= maxFieldLines())) {
      return null;
    } else {
      const r = decFieldStatic(s, off, al_wrap((al_wrap((maxFieldSectionSize() - size)) - 32n)));
      if ((r === null)) {
        return null;
      } else {
        const sz = al_wrap((size + al_wrap((32n + al_wrap((al_len(head(head(r))) + al_len(tail(head(r)))))))));
        if ((sz > maxFieldSectionSize())) {
          return null;
        } else {
          return decFieldsStatic(s, tail(r), sz, al_wrap((n + 1n)), cons(head(r), acc));
        }
      }
    }
  }

  /** Decode a static-only field section (zero RIC, non-negative base, no dynamic refs or Huffman). */
  export function qpackDecodeFieldSectionStatic(s: string): readonly [string, string][] | null {
    const ric = qpackDecodeInt(s, 0n, 8n);
    if (((ric === null) ||
      (!(head(ric) === 0n)) ||
      (tail(ric) >= al_len(s)) ||
      ((al_at(s, tail(ric)) & 128n) === 128n))) {
      return null;
    } else {
      const base = qpackDecodeInt(s, tail(ric), 7n);
      if ((base === null)) {
        return null;
      } else {
        return decFieldsStatic(s, tail(base), 0n, 0n, null);
      }
    }
  }

  /** Minimum referenced absolute index across a stream's unacknowledged sections. */
  // local
  function refsMinAbs(rs: readonly QpackSecRef[], best: bigint): bigint {
    if ((rs === null)) {
      return best;
    } else {
      const m = qpacksecrefMinRef(head(rs));
      return refsMinAbs(tail(rs), ((m < best) ? m : best));
    }
  }

  /** Minimum referenced absolute index across all streams in unacked, bounded above by best. */
  // local
  function unackedMinAbs(ua: ReadonlyMap<bigint, readonly QpackSecRef[]>, ks: readonly bigint[], best: bigint): bigint {
    if ((ks === null)) {
      return best;
    } else {
      return unackedMinAbs(ua, tail(ks), refsMinAbs((ua.get(head(ks)) ?? null), best));
    }
  }

  /** Exclusive upper bound on absolute indices safe to evict (never evict unacked or >= known-received). */
  // local
  function safeEvictLimit(tbl: QpackTable, curMinAbs: bigint): bigint {
    const kr = qpacktableKnownReceived(tbl);
    const u = (
      (qpacktableUnackedCount(tbl) <= 0n)
        ? kr
        : unackedMinAbs(qpacktableUnacked(tbl), mapKeys(qpacktableUnacked(tbl)), kr)
    );
    if (((curMinAbs >= 0n) && (curMinAbs < u))) {
      return curMinAbs;
    } else {
      return u;
    }
  }

  /** True when evicting only entries strictly below lim suffices to bring table size <= target. */
  // local
  function canEvictTo(entries: ReadonlyMap<bigint, QpackEntry>, size: bigint, dropped: bigint, lim: bigint, target: bigint): boolean {
    if ((size <= target)) {
      return true;
    } else if (((dropped >= lim) || (!entries.has(dropped)))) {
      return null;
    } else {
      const ns = al_wrap((size - qpackentrySize((entries.get(dropped) ?? null))));
      return canEvictTo(entries, ((ns < 0n) ? 0n : ns), al_wrap((dropped + 1n)), lim, target);
    }
  }

  /** True when any unacknowledged section in rs has Required Insert Count > known-received. */
  // local
  function refsBlockingP(rs: readonly QpackSecRef[], kr: bigint): boolean {
    if ((rs === null)) {
      return null;
    } else if ((qpacksecrefRic(head(rs)) > kr)) {
      return true;
    } else {
      return refsBlockingP(tail(rs), kr);
    }
  }

  /** Count streams with at least one potentially blocking unacknowledged section. */
  // local
  function countBlockedLoop(ua: ReadonlyMap<bigint, readonly QpackSecRef[]>, ks: readonly bigint[], kr: bigint, acc: bigint): bigint {
    if ((ks === null)) {
      return acc;
    } else {
      return countBlockedLoop(ua, tail(ks), kr, (al_truthy(refsBlockingP((ua.get(head(ks)) ?? null), kr)) ? al_wrap((acc + 1n)) : acc));
    }
  }

  /** Number of currently potentially-blocking streams tracked by encoder table tbl (RFC 9204 Section 2.1.2). */
  export function qpackTableBlockedCount(tbl: QpackTable): bigint {
    if ((qpacktableUnackedCount(tbl) <= 0n)) {
      return 0n;
    } else {
      return countBlockedLoop(qpacktableUnacked(tbl), mapKeys(qpacktableUnacked(tbl)), qpacktableKnownReceived(tbl), 0n);
    }
  }

  /** True when stream sid is permitted to emit a blocking section (RIC > known-received) under max-blocked. */
  // local
  function canBlockStream(tbl: QpackTable, sid: bigint): boolean {
    const mb = qpacktableMaxBlocked(tbl);
    if ((mb <= 0n)) {
      return null;
    } else if (((sid >= 0n) &&
      qpacktableUnacked(tbl).has(sid) &&
      al_truthy(refsBlockingP((qpacktableUnacked(tbl).get(sid) ?? null), qpacktableKnownReceived(tbl))))) {
      return true;
    } else {
      return al_bool((qpackTableBlockedCount(tbl) < mb));
    }
  }

  /** Encode a literal field line with static name ref when available, else literal name. */
  // local
  function encLitField(sni: bigint, name: string, value: string, useHuff: boolean, ht: huff.Hufftable): string {
    if ((sni >= 0n)) {
      return (qpackEncodeInt(80n, 4n, sni) + qpackEncodeStr(0n, 7n, value, useHuff, ht));
    } else {
      return (qpackEncodeStr(32n, 3n, name, useHuff, ht) + qpackEncodeStr(0n, 7n, value, useHuff, ht));
    }
  }

  /**
   * Encode one field line with safe eviction and peer blocked-stream enforcement; tracks (max-abs . min-abs).
   * Returns (tbl . (inst-str . (field-line-str . (max-abs . min-abs)))).
   */
  // local
  function encFieldDyn(tbl: QpackTable, base: bigint, name: string, value: string, useHuff: boolean, canBlock: boolean, maxAbs: bigint, minAbs: bigint): [QpackTable, [string, [string, [bigint, bigint]]]] {
    const ht = qpacktableHuff(tbl);
    const fast = encFieldFast(name, value);
    const mm = cons(maxAbs, minAbs);
    if ((al_len(fast) > 0n)) {
      return cons(tbl, cons("", cons(fast, mm)));
    } else {
      const sexact = qpackStaticFind(name, value, true);
      if ((sexact >= 0n)) {
        return cons(tbl, cons("", cons(qpackEncodeInt(192n, 6n, sexact), mm)));
      } else {
        const maxRef = (
          al_truthy(canBlock)
            ? al_wrap((qpacktableInsertCount(tbl) - 1n))
            : al_wrap((qpacktableKnownReceived(tbl) - 1n))
        );
        const dexact = dynFindLoop(qpacktableEntries(tbl), maxRef, qpacktableDroppedCount(tbl), name, value, true);
        if ((dexact >= 0n)) {
          const line = (
            (dexact < base)
              ? qpackEncodeInt(128n, 6n, al_wrap((al_wrap((base - 1n)) - dexact)))
              : qpackEncodeInt(16n, 4n, al_wrap((dexact - base)))
          );
          const nmax = ((dexact > maxAbs) ? dexact : maxAbs);
          const nmin = (((minAbs < 0n) || (dexact < minAbs)) ? dexact : minAbs);
          return cons(tbl, cons("", cons(line, cons(nmax, nmin))));
        } else {
          const esz = qpackEntrySize(name, value);
          const cap = qpacktableCap(tbl);
          const sni = qpackStaticFind(name, "", null);
          const lit = encLitField(sni, name, value, useHuff, ht);
          const already = (al_bool((!al_truthy(canBlock))) && al_bool((qpackTableFind(tbl, name, value, true) >= 0n)));
          const evLim = safeEvictLimit(tbl, minAbs);
          const safeIns = (
            (!al_truthy(already))
              ? (
                (cap > 0n)
                  ? (
                    (esz <= cap)
                      ? canEvictTo(qpacktableEntries(tbl), qpacktableSize(tbl), qpacktableDroppedCount(tbl), evLim, al_wrap((cap - esz)))
                      : null
                  )
                  : null
              )
              : null
          );
          if ((!al_truthy(safeIns))) {
            return cons(tbl, cons("", cons(lit, mm)));
          } else {
            const dni = ((sni >= 0n) ? -1n : qpackTableFind(tbl, name, "", null));
            const inst = ((sni >= 0n) ? qpackEncInsertNameRef(true, sni, value, useHuff, ht) : ((dni >= 0n) ? qpackEncInsertNameRef(null, al_wrap((al_wrap((qpacktableInsertCount(tbl) - 1n)) - dni)), value, useHuff, ht) : qpackEncInsertLiteral(name, value, useHuff, ht)));
            const t2 = qpackTableInsert(tbl, name, value);
            if ((t2 === null)) {
              return cons(tbl, cons("", cons(lit, mm)));
            } else if ((!al_truthy(canBlock))) {
              return cons(t2, cons(inst, cons(lit, mm)));
            } else {
              const nabs = al_wrap((qpacktableInsertCount(t2) - 1n));
              const line = qpackEncodeInt(16n, 4n, al_wrap((nabs - base)));
              const nmax = ((nabs > maxAbs) ? nabs : maxAbs);
              const nmin = (((minAbs < 0n) || (nabs < minAbs)) ? nabs : minAbs);
              return cons(t2, cons(inst, cons(line, cons(nmax, nmin))));
            }
          }
        }
      }
    }
  }

  /** Fold dynamic field line encoding across fields with fixed Base = initial insert-count. */
  // local
  function encFieldsDynLoop(tbl: QpackTable, sid: bigint, base: bigint, fs: readonly [string, string][], useHuff: boolean, canBlock: boolean, insts: readonly string[], lines: readonly string[], maxAbs: bigint, minAbs: bigint): QpackEncRes {
    if ((fs === null)) {
      const ric = ((maxAbs < 0n) ? 0n : al_wrap((maxAbs + 1n)));
      const eric = qpackEncodeRic(qpacktablePeerMaxCap(tbl), ric);
      const prefix = ((ric === 0n) ? (bytesByte(0n) + bytesByte(0n)) : ((base >= ric) ? (qpackEncodeInt(0n, 8n, eric) + qpackEncodeInt(0n, 7n, al_wrap((base - ric)))) : (qpackEncodeInt(0n, 8n, eric) + qpackEncodeInt(128n, 7n, al_wrap((al_wrap((ric - base)) - 1n))))));
      const tbl2 = (
        (ric <= 0n)
          ? tbl
          : (() => {
            const ua = qpacktableUnacked(tbl);
            const prev = (ua.has(sid) ? (ua.get(sid) ?? null) : null);
            return qpacktableWithUnackedCount(
              qpacktableWithUnacked(tbl, mapPut(ua, sid, append(prev, [makeQpacksecref(ric, minAbs)]))),
              al_wrap((qpacktableUnackedCount(tbl) + 1n))
            );
          })()
      );
      return makeQpackencres(tbl2, bytesConcat(reverse(insts)), (prefix + bytesConcat(reverse(lines))), ric);
    } else {
      const f = head(fs);
      const r = encFieldDyn(tbl, base, f[0], f[1], useHuff, canBlock, maxAbs, minAbs);
      const t2 = r[0];
      const inst = r[1][0];
      const line = r[1][1][0];
      const mm = r[1][1][1];
      return encFieldsDynLoop(t2, sid, base, tail(fs), useHuff, canBlock, ((al_len(inst) > 0n) ? cons(inst, insts) : insts), cons(line, lines), mm[0], mm[1]);
    }
  }

  /**
   * Encode a field section for stream sid using QPACK dynamic table tbl (static-only when cap == 0
   * or when tracked unacknowledged sections reach max-unacked-sections).
   */
  export function qpackEncodeSectionStream(tbl: QpackTable, sid: bigint, fields: readonly [string, string][], useHuff: boolean): QpackEncRes {
    if (((qpacktableCap(tbl) <= 0n) || (qpacktableUnackedCount(tbl) >= maxUnackedSections()))) {
      return makeQpackencres(tbl, "", qpackEncodeFieldSectionStatic(fields), 0n);
    } else {
      return encFieldsDynLoop(tbl, sid, qpacktableInsertCount(tbl), fields, useHuff, canBlockStream(tbl, sid), null, null, -1n, -1n);
    }
  }

  /** Encode a field section using QPACK dynamic table tbl without an explicit stream id (sid = -1). */
  export function qpackEncodeSectionDyn(tbl: QpackTable, fields: readonly [string, string][], useHuff: boolean): QpackEncRes {
    return qpackEncodeSectionStream(tbl, -1n, fields, useHuff);
  }

  /** Look up a dynamic entry at abs-idx, verifying it is strictly below ric and not evicted. */
  // local
  function dynChecked(tbl: QpackTable, abs_2: bigint, ric: bigint): QpackEntry | null {
    if (((abs_2 < 0n) || (abs_2 >= ric))) {
      return null;
    } else {
      return qpackTableGetAbs(tbl, abs_2);
    }
  }

  /** Decode one dynamic-capable RFC 9204 Section 4.5 field line at off, validating indices and enforcing rem budget first. */
  // local
  function decFieldDyn(tbl: QpackTable, base: bigint, ric: bigint, s: string, off: bigint, rem: bigint): [[string, string], bigint] | null {
    if ((rem < 0n)) {
      return null;
    } else {
      const b = al_at(s, off);
      const ht = qpacktableHuff(tbl);
      if (((b & 128n) === 128n)) {
        const isSt = al_bool(((b & 64n) === 64n));
        const r = qpackDecodeInt(s, off, 6n);
        if ((r === null)) {
          return null;
        } else if (al_truthy(isSt)) {
          if (((head(r) < 0n) || (head(r) >= 99n))) {
            return null;
          } else {
            return cons(cons(qpackStaticName(head(r)), qpackStaticVal(head(r))), tail(r));
          }
        } else {
          const e = dynChecked(tbl, al_wrap((al_wrap((base - 1n)) - head(r))), ric);
          if ((e === null)) {
            return null;
          } else {
            return cons(cons(qpackentryName(e), qpackentryValue(e)), tail(r));
          }
        }
      } else if (((b & 240n) === 16n)) {
        const r = qpackDecodeInt(s, off, 4n);
        if ((r === null)) {
          return null;
        } else {
          const e = dynChecked(tbl, al_wrap((base + head(r))), ric);
          if ((e === null)) {
            return null;
          } else {
            return cons(cons(qpackentryName(e), qpackentryValue(e)), tail(r));
          }
        }
      } else if (((b & 192n) === 64n)) {
        const isSt = al_bool(((b & 16n) === 16n));
        const r = qpackDecodeInt(s, off, 4n);
        if ((r === null)) {
          return null;
        } else {
          const nm = (
            al_truthy(isSt)
              ? (((head(r) < 0n) || (head(r) >= 99n)) ? null : qpackStaticName(head(r)))
              : (() => {
                const e = dynChecked(tbl, al_wrap((al_wrap((base - 1n)) - head(r))), ric);
                if ((e === null)) {
                  return null;
                } else {
                  return qpackentryName(e);
                }
              })()
          );
          if ((nm === null)) {
            return null;
          } else {
            const vbud = al_wrap((rem - al_len(nm)));
            if ((vbud < 0n)) {
              return null;
            } else {
              const v = qpackDecodeStr(s, tail(r), 7n, true, ht, vbud);
              if ((v === null)) {
                return null;
              } else {
                return cons(cons(nm, head(v)), tail(v));
              }
            }
          }
        }
      } else if (((b & 224n) === 32n)) {
        const nm = qpackDecodeStr(s, off, 3n, true, ht, rem);
        if ((nm === null)) {
          return null;
        } else {
          const vbud = al_wrap((rem - al_len(head(nm))));
          if ((vbud < 0n)) {
            return null;
          } else {
            const v = qpackDecodeStr(s, tail(nm), 7n, true, ht, vbud);
            if ((v === null)) {
              return null;
            } else {
              return cons(cons(head(nm), head(v)), tail(v));
            }
          }
        }
      } else if (((b & 240n) === 0n)) {
        const r = qpackDecodeInt(s, off, 3n);
        if ((r === null)) {
          return null;
        } else {
          const e = dynChecked(tbl, al_wrap((base + head(r))), ric);
          if ((e === null)) {
            return null;
          } else {
            const vbud = al_wrap((rem - al_len(qpackentryName(e))));
            if ((vbud < 0n)) {
              return null;
            } else {
              const v = qpackDecodeStr(s, tail(r), 7n, true, ht, vbud);
              if ((v === null)) {
                return null;
              } else {
                return cons(cons(qpackentryName(e), head(v)), tail(v));
              }
            }
          }
        }
      } else {
        return null;
      }
    }
  }

  /** Decode dynamic field lines until end of section, enforcing size and line-count limits before decoding literals. */
  // local
  function decFieldsDynLoop(tbl: QpackTable, base: bigint, ric: bigint, s: string, off: bigint, size: bigint, n: bigint, acc: readonly [string, string][]): QpackDecRes {
    if ((off >= al_len(s))) {
      return makeQpackdecres(0n, reverse(acc), ric, 0n);
    } else if ((n >= maxFieldLines())) {
      return makeQpackdecres(2n, null, 0n, 512n);
    } else {
      const r = decFieldDyn(tbl, base, ric, s, off, al_wrap((al_wrap((maxFieldSectionSize() - size)) - 32n)));
      if ((r === null)) {
        return makeQpackdecres(2n, null, 0n, 512n);
      } else {
        const sz = al_wrap((size + al_wrap((32n + al_wrap((al_len(head(head(r))) + al_len(tail(head(r)))))))));
        if ((sz > maxFieldSectionSize())) {
          return makeQpackdecres(2n, null, 0n, 512n);
        } else {
          return decFieldsDynLoop(tbl, base, ric, s, tail(r), sz, al_wrap((n + 1n)), cons(head(r), acc));
        }
      }
    }
  }

  /**
   * Decode a QPACK field section against dynamic table tbl: returns status 0 (ok), 1 (blocked on ric),
   * or 2 (QPACK_DECOMPRESSION_FAILED = 512).
   */
  export function qpackDecodeSectionDyn(tbl: QpackTable, s: string): QpackDecRes {
    const eric = qpackDecodeInt(s, 0n, 8n);
    if (((eric === null) || (tail(eric) >= al_len(s)))) {
      return makeQpackdecres(2n, null, 0n, 512n);
    } else {
      const ric = qpackDecodeRic(qpacktableMaxCap(tbl), qpacktableInsertCount(tbl), head(eric));
      if ((ric < 0n)) {
        return makeQpackdecres(2n, null, 0n, 512n);
      } else if ((ric > qpacktableInsertCount(tbl))) {
        return makeQpackdecres(1n, null, ric, 0n);
      } else {
        const sb = al_at(s, tail(eric));
        const neg = al_bool(((sb & 128n) === 128n));
        const db = qpackDecodeInt(s, tail(eric), 7n);
        if ((db === null)) {
          return makeQpackdecres(2n, null, 0n, 512n);
        } else {
          const base = (al_truthy(neg) ? al_wrap((al_wrap((ric - head(db))) - 1n)) : al_wrap((ric + head(db))));
          if ((base < 0n)) {
            return makeQpackdecres(2n, null, 0n, 512n);
          } else {
            return decFieldsDynLoop(tbl, base, ric, s, tail(db), 0n, 0n, null);
          }
        }
      }
    }
  }

}

