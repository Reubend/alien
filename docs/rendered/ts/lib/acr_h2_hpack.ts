// [Alien pure view (ts) | 75 fns, 8 structs | 0 effectful]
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

export namespace acr_h2_hpack {
  // export: h2frame, make-h2frame, h2frame-ftype, h2frame-flags, h2frame-stream-id, h2frame-payload, hpintok, hpinterr, hpackctx, hpdecok, hpdecerr, h2settingsvals, make-h2settingsvals, h2settingsvals-ok, h2settingsvals-err-code, h2settingsvals-hdr-tbl, h2settingsvals-init-win, h2settingsvals-max-frame, h2settingsvals-max-streams, h2settingsvals-min-hdr-tbl, h2settingsvals-peak-init-win, acr-h2-preface, read-u24-be, read-u32-be, read-u31-be, parse-dec, fx-min, fx-max, acr-h2-encode-frame, validate-h2-frame, acr-h2-frame-settings, acr-h2-frame-settings-ack, acr-h2-frame-ping, acr-h2-frame-goaway, acr-h2-frame-rst-stream, acr-h2-frame-window-update, strip-data-padding, strip-headers-envelope, parse-settings-loop, parse-settings-for-role, acr-h2-hpack-int-encode, hpack-int-decode, acr-h2-huffman-encode, acr-h2-huffman-decode, acr-h2-hpack-new, acr-h2-hpack-set-max-size, acr-h2-hpack-set-proto-max, acr-h2-hpack-encode, acr-h2-max-header-list, hpack-decode-block, acr-h2-default-max-body, acr-h2-max-conn-buffer, acr-h2-max-pending-ctl, acr-h2-max-ctl-frames, acr-h2-reader-window, hpackctx-entries, hpackctx-size, hpackctx-max-size, hpintres, hpackstrres, hpdecres, h2hufftable, hufftrieacc

  /** Decoded RFC 9113 HTTP/2 frame header and payload bytes. */
  export interface H2Frame {
    readonly ftype: bigint;
    readonly flags: bigint;
    readonly streamId: bigint;
    readonly payload: string;
  }

  /** Internal result of decoding an HPACK prefix-coded integer (mirrors HpackIntRes). */
  export type HpIntRes = { tag: "HpIntOk"; val: bigint; nextPos: bigint } | { tag: "HpIntErr"; detail: string };
  export function HpIntOk(val: bigint, nextPos: bigint): HpIntRes { return { tag: "HpIntOk", val, nextPos }; }
  export function HpIntErr(detail: string): HpIntRes { return { tag: "HpIntErr", detail }; }

  /** Result of decoding an HPACK string literal (value and next byte offset). */
  export type HpackStrRes = { tag: "HpackStrOk"; val: string; nextPos: bigint } | { tag: "HpackStrErr"; detail: string };
  export function HpackStrOk(val: string, nextPos: bigint): HpackStrRes { return { tag: "HpackStrOk", val, nextPos }; }
  export function HpackStrErr(detail: string): HpackStrRes { return { tag: "HpackStrErr", detail }; }

  /** RFC 7541 HPACK dynamic table state stored as an O(1)-indexed sequence map [tail..head) (head - 1 is newest). */
  export interface HpackCtx {
    readonly table: ReadonlyMap<bigint, [string, string]>;
    readonly tail: bigint;
    readonly head: bigint;
    readonly size: bigint;
    readonly maxSize: bigint;
    readonly protoMaxSize: bigint;
    readonly huff: H2HuffTable;
    readonly pendingUpd: bigint;
    readonly staticNames: ReadonlyMap<string, bigint>;
  }

  /** Internal result of decoding an HPACK header block (mirrors HpackDecodeRes). */
  export type HpDecRes = { tag: "HpDecOk"; headers: readonly [string, string][]; ctx: HpackCtx } | { tag: "HpDecErr"; detail: string };
  export function HpDecOk(headers: readonly [string, string][], ctx: HpackCtx): HpDecRes { return { tag: "HpDecOk", headers, ctx }; }
  export function HpDecErr(detail: string): HpDecRes { return { tag: "HpDecErr", detail }; }

  /**
   * Parsed SETTINGS frame values threaded across updates, tracking minimum HEADER_TABLE_SIZE and
   * peak INITIAL_WINDOW_SIZE across duplicate entries in one frame (RFC 9113 Section 6.5.3).
   */
  export interface H2SettingsVals {
    readonly ok: boolean;
    readonly errCode: bigint;
    readonly hdrTbl: bigint;
    readonly initWin: bigint;
    readonly maxFrame: bigint;
    readonly maxStreams: bigint;
    readonly minHdrTbl: bigint;
    readonly peakInitWin: bigint;
  }

  /** Precomputed RFC 7541 Appendix B Huffman encode/decode tables. */
  export interface H2HuffTable {
    readonly codes: bigint[];
    readonly lens: readonly bigint[];
    readonly trieLeft: bigint[];
    readonly trieRight: bigint[];
    readonly trieSym: bigint[];
  }

  /** State threaded while inserting symbols into the Huffman binary decode trie. */
  export interface HuffTrieAcc {
    readonly left: bigint[];
    readonly right: bigint[];
    readonly syms: bigint[];
    readonly alloc: bigint;
  }

  /** Return the 24-byte RFC 9113 client connection preface. */
  export function acrH2Preface(): string {
    return "PRI * HTTP/2.0\r\n\r\nSM\r\n\r\n";
  }

  /** Encode an unsigned 16-bit integer as 2 big-endian bytes. */
  // local
  function u16Be(v: bigint): string {
    return bytesConcat([bytesByte(((v >> 8n) & 255n)), bytesByte((v & 255n))]);
  }

  /** Reverse an unsigned 32-bit word for network-order reads and writes. */
  // local
  function swapU32(v: bigint): bigint {
    return (al_wrap(((v & 255n) << 24n)) | (al_wrap(((v & 65280n) << 8n)) | (((v >> 8n) & 65280n) | ((v >> 24n) & 255n))));
  }

  /** Encode an unsigned 32-bit integer as 4 big-endian bytes. */
  // local
  function u32Be(v: bigint): string {
    return bytesU32(swapU32(v));
  }

  /** Read an unsigned 16-bit big-endian integer from s at offset off. */
  // local
  function readU16Be(s: string, off: bigint): bigint {
    return (al_wrap((al_at(s, off) << 8n)) | al_at(s, al_wrap((off + 1n))));
  }

  /** Read an unsigned 24-bit big-endian integer from s at offset off. */
  export function readU24Be(s: string, off: bigint): bigint {
    return (al_wrap((al_at(s, off) << 16n)) | (al_wrap((al_at(s, al_wrap((off + 1n))) << 8n)) | al_at(s, al_wrap((off + 2n)))));
  }

  /** Read an unsigned 32-bit big-endian integer from s at offset off. */
  export function readU32Be(s: string, off: bigint): bigint {
    return swapU32(bytesU32At(s, off));
  }

  /** Read a 31-bit big-endian integer (masking the reserved MSB) from s at offset off. */
  export function readU31Be(s: string, off: bigint): bigint {
    return (readU32Be(s, off) & 2147483647n);
  }

  /** Parse a non-negative ASCII decimal integer string, returning -1 on invalid input. */
  // local
  function parseDecLoop(s: string, i: bigint, n: bigint, acc: bigint): bigint {
    if ((i >= n)) {
      return acc;
    } else {
      const c = al_at(s, i);
      if (((c < 48n) || (c > 57n))) {
        return -1n;
      } else {
        return parseDecLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + al_wrap((c - 48n)))));
      }
    }
  }

  /** Parse a non-empty ASCII decimal string into an integer, or -1 if malformed. */
  export function parseDec(s: string): bigint {
    const n = al_len(s);
    if (((n <= 0n) || (n > 12n))) {
      return -1n;
    } else {
      return parseDecLoop(s, 0n, n, 0n);
    }
  }

  /** Return the smaller of two fixnums. */
  export function fxMin(a: bigint, b: bigint): bigint {
    if ((a < b)) {
      return a;
    } else {
      return b;
    }
  }

  /** Return the larger of two fixnums. */
  export function fxMax(a: bigint, b: bigint): bigint {
    if ((a > b)) {
      return a;
    } else {
      return b;
    }
  }

  /** Encode one RFC 9113 frame with 9-byte header (24-bit len, 8-bit type, 8-bit flags, 31-bit stream ID). */
  export function acrH2EncodeFrame(ftype: bigint, flags: bigint, streamId: bigint, payload: string): string {
    const plen = al_len(payload);
    const sid = (streamId & 2147483647n);
    return (u32Be((al_wrap(((plen & 16777215n) << 8n)) | (ftype & 255n))) + bytesByte((flags & 255n)) + u32Be(sid) + payload);
  }

  /** Validate padding length inside a PADDED DATA or HEADERS payload, returning t if valid. */
  // local
  function validatePaddedPayload(ftype: bigint, flags: bigint, payload: string): boolean {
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
  export function validateH2Frame(frame: H2Frame): [bigint, string] | null {
    const ftype = h2frameFtype(frame);
    const flags = h2frameFlags(frame);
    const sid = h2frameStreamId(frame);
    const payload = h2framePayload(frame);
    const plen = al_len(h2framePayload(frame));
    if ((ftype === 0n)) {
      if ((sid === 0n)) {
        return cons(1n, "DATA frame on stream 0");
      } else if ((!(al_truthy(validatePaddedPayload(0n, flags, payload))))) {
        return cons(1n, "DATA pad length exceeds payload");
      } else {
        return null;
      }
    } else if ((ftype === 1n)) {
      if ((sid === 0n)) {
        return cons(1n, "HEADERS frame on stream 0");
      } else if ((!(al_truthy(validatePaddedPayload(1n, flags, payload))))) {
        return cons(1n, "HEADERS pad/priority exceeds payload");
      } else if (((!((flags & 32n) === 0n)) &&
        (readU31Be(payload, ((!((flags & 8n) === 0n)) ? 1n : 0n)) === sid))) {
        return cons(1n, "HEADERS stream cannot depend on itself");
      } else {
        return null;
      }
    } else if ((ftype === 2n)) {
      if ((sid === 0n)) {
        return cons(1n, "PRIORITY frame on stream 0");
      } else if ((!(plen === 5n))) {
        return cons(6n, "PRIORITY frame length must be 5");
      } else if ((readU31Be(payload, 0n) === sid)) {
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
      } else if ((readU31Be(payload, (al_truthy(padded) ? 1n : 0n)) === 0n)) {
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
      } else if ((readU31Be(payload, 0n) === 0n)) {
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
  function encodeSettingsLoop(pairs: readonly [bigint, bigint][], acc: readonly string[]): string {
    if ((pairs === null)) {
      return bytesConcat(reverse(acc));
    } else {
      const p = head(pairs);
      const chunk = (u16Be(p[0]) + u32Be(p[1]));
      return encodeSettingsLoop(tail(pairs), cons(chunk, acc));
    }
  }

  /** Build a SETTINGS frame from a list of (setting-id . value) pairs. */
  export function acrH2FrameSettings(pairs: readonly [bigint, bigint][]): string {
    return acrH2EncodeFrame(4n, 0n, 0n, encodeSettingsLoop(pairs, null));
  }

  /** Build an empty SETTINGS ACK frame. */
  export function acrH2FrameSettingsAck(): string {
    return acrH2EncodeFrame(4n, 1n, 0n, "");
  }

  /** Build a PING (ack=nil) or PING ACK (ack=t) frame with an 8-byte opaque payload. */
  export function acrH2FramePing(opaque8: string, ack: boolean): string {
    const n = al_len(opaque8);
    const p8 = ((n === 8n) ? opaque8 : ((n > 8n) ? al_sub(opaque8, 0n, 8n) : (opaque8 + al_sub((bytesU32(0n) + bytesU32(0n)), 0n, al_wrap((8n - n))))));
    return acrH2EncodeFrame(6n, (al_truthy(ack) ? 1n : 0n), 0n, p8);
  }

  /** Build a GOAWAY frame carrying last-stream-id, error-code, and optional debug bytes. */
  export function acrH2FrameGoaway(lastSid: bigint, errCode: bigint, debug: string): string {
    const payload = (u32Be((lastSid & 2147483647n)) + u32Be(errCode) + debug);
    return acrH2EncodeFrame(7n, 0n, 0n, payload);
  }

  /** Build a RST_STREAM frame for stream-id with a 32-bit error code. */
  export function acrH2FrameRstStream(sid: bigint, errCode: bigint): string {
    return acrH2EncodeFrame(3n, 0n, sid, u32Be(errCode));
  }

  /** Build a WINDOW_UPDATE frame for stream-id (0 for connection) with a 31-bit increment. */
  export function acrH2FrameWindowUpdate(sid: bigint, inc: bigint): string {
    return acrH2EncodeFrame(8n, 0n, sid, u32Be((inc & 2147483647n)));
  }

  /** Strip optional PADDED bytes from a DATA frame payload, failing closed to "" on malformed bounds. */
  export function stripDataPadding(flags: bigint, payload: string): string {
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
  export function stripHeadersEnvelope(flags: bigint, payload: string): string {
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
  function parseSettingsForRoleLoop(payload: string, off: bigint, plen: bigint, st: H2SettingsVals, fromServer: boolean): H2SettingsVals {
    if ((off >= plen)) {
      return st;
    } else {
      const id = readU16Be(payload, off);
      const val = readU32Be(payload, al_wrap((off + 2n)));
      const next = al_wrap((off + 6n));
      if ((id === 1n)) {
        return parseSettingsForRoleLoop(payload, next, plen, h2settingsvalsWithMinHdrTbl(
          h2settingsvalsWithHdrTbl(st, val),
          fxMin(h2settingsvalsMinHdrTbl(st), val)
        ), fromServer);
      } else if ((id === 2n)) {
        if (((val === 0n) || ((!al_truthy(fromServer)) && (val === 1n)))) {
          return parseSettingsForRoleLoop(payload, next, plen, st, fromServer);
        } else {
          return makeH2settingsvals(null, 1n, 0n, 0n, 0n, 0n, 0n, 0n);
        }
      } else if ((id === 3n)) {
        return parseSettingsForRoleLoop(payload, next, plen, h2settingsvalsWithMaxStreams(st, val), fromServer);
      } else if ((id === 4n)) {
        if ((val > 2147483647n)) {
          return makeH2settingsvals(null, 3n, 0n, 0n, 0n, 0n, 0n, 0n);
        } else {
          return parseSettingsForRoleLoop(payload, next, plen, h2settingsvalsWithPeakInitWin(
            h2settingsvalsWithInitWin(st, val),
            fxMax(h2settingsvalsPeakInitWin(st), val)
          ), fromServer);
        }
      } else if ((id === 5n)) {
        if (((val < 16384n) || (val > 16777215n))) {
          return makeH2settingsvals(null, 1n, 0n, 0n, 0n, 0n, 0n, 0n);
        } else {
          return parseSettingsForRoleLoop(payload, next, plen, h2settingsvalsWithMaxFrame(st, val), fromServer);
        }
      } else {
        return parseSettingsForRoleLoop(payload, next, plen, st, fromServer);
      }
    }
  }

  /**
   * Parse and validate a SETTINGS payload into H2SettingsVals (RFC 9113 Section 6.5.2 and 6.5.3).
   * When from-server is t, SETTINGS_ENABLE_PUSH must be 0 per Section 6.5.2.
   */
  export function parseSettingsForRole(payload: string, off: bigint, plen: bigint, st: H2SettingsVals, fromServer: boolean): H2SettingsVals {
    if (((off < 0n) ||
      (plen < off) ||
      (plen > al_len(payload)) ||
      (!(al_mod(al_wrap((plen - off)), 6n) === 0n)))) {
      return makeH2settingsvals(null, 6n, 0n, 0n, 0n, 0n, 0n, 0n);
    } else {
      return parseSettingsForRoleLoop(payload, off, plen, st, fromServer);
    }
  }

  /** Parse and validate a client SETTINGS payload into H2SettingsVals (RFC 9113 Section 6.5.2). */
  export function parseSettingsLoop(payload: string, off: bigint, plen: bigint, st: H2SettingsVals): H2SettingsVals {
    return parseSettingsForRole(payload, off, plen, st, null);
  }

  /** Encode continuation octets of a multi-byte HPACK integer after the prefix byte. */
  // local
  function hpackIntContLoop(rem: bigint, acc: readonly string[]): string {
    if ((rem < 128n)) {
      return bytesConcat(reverse(cons(bytesByte(rem), acc)));
    } else {
      return hpackIntContLoop((rem >> 7n), cons(bytesByte(((rem & 127n) | 128n)), acc));
    }
  }

  /** Encode non-negative integer val using RFC 7541 N-bit prefix coding ORed with prefix-bits. */
  export function acrH2HpackIntEncode(val: bigint, prefixBits: bigint, n: bigint): string {
    const v = ((val < 0n) ? 0n : val);
    const nb = ((n < 1n) ? 1n : ((n > 8n) ? 8n : n));
    const maxP = al_wrap((al_wrap((1n << (nb & 63n))) - 1n));
    if ((v < maxP)) {
      return bytesByte((prefixBits | v));
    } else {
      return hpackIntContLoop(al_wrap((v - maxP)), [bytesByte((prefixBits | maxP))]);
    }
  }

  /** Decode continuation octets of a multi-byte HPACK integer with 31-bit overflow protection. */
  // local
  function hpackIntDecLoop(s: string, pos: bigint, end: bigint, acc: bigint, shift: bigint): HpIntRes {
    if ((pos >= end)) {
      return HpIntErr("truncated HPACK integer");
    } else {
      const b = al_at(s, pos);
      const low7 = (b & 127n);
      if (((shift > 28n) || ((shift === 28n) && (low7 > 7n)))) {
        return HpIntErr("HPACK integer overflow");
      } else {
        const nacc = al_wrap((acc + al_wrap((low7 << (shift & 63n)))));
        if ((nacc > 2147483647n)) {
          return HpIntErr("HPACK integer exceeds 31-bit limit");
        } else if (((b & 128n) === 0n)) {
          return HpIntOk(nacc, al_wrap((pos + 1n)));
        } else {
          return hpackIntDecLoop(s, al_wrap((pos + 1n)), end, nacc, al_wrap((shift + 7n)));
        }
      }
    }
  }

  /** Decode an RFC 7541 N-bit prefix-coded integer from s starting at pos (1 <= n <= 8, 0 <= pos < len s). */
  export function hpackIntDecode(s: string, pos: bigint, n: bigint): HpIntRes {
    const end = al_len(s);
    if (((pos < 0n) || (pos >= end))) {
      return HpIntErr("empty input for HPACK integer");
    } else if (((n < 1n) || (n > 8n))) {
      return HpIntErr("invalid HPACK integer prefix bits");
    } else {
      const maxP = al_wrap((al_wrap((1n << (n & 63n))) - 1n));
      const val = (al_at(s, pos) & maxP);
      if ((val < maxP)) {
        return HpIntOk(val, al_wrap((pos + 1n)));
      } else {
        return hpackIntDecLoop(s, al_wrap((pos + 1n)), end, val, 0n);
      }
    }
  }

  /** Return the 257-element RFC 7541 Appendix B Huffman code bit-length vector (0..255 + EOS=256). */
  // local
  function huffBitlensVec(): readonly bigint[] {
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
  function huffCountLens(lens: readonly bigint[], i: bigint, counts: bigint[]): bigint[] {
    if ((i >= 257n)) {
      return counts;
    } else {
      const bl = al_at(lens, i);
      const c1 = i64VecSet(counts, bl, al_wrap((al_vec_ref(counts, bl) + 1n)));
      return huffCountLens(lens, al_wrap((i + 1n)), c1);
    }
  }

  /** Compute the starting canonical Huffman code for each bit length 1..30. */
  // local
  function huffNextCodes(counts: bigint[], bl: bigint, code: bigint, nextC: bigint[]): bigint[] {
    if ((bl > 30n)) {
      return nextC;
    } else {
      const nc = al_wrap((al_wrap((code + al_vec_ref(counts, al_wrap((bl - 1n))))) << 1n));
      const nextC1 = i64VecSet(nextC, bl, nc);
      return huffNextCodes(counts, al_wrap((bl + 1n)), nc, nextC1);
    }
  }

  /** Assign canonical Huffman codewords for symbols 0..256 in ascending symbol order. */
  // local
  function huffAssignCodes(lens: readonly bigint[], nextC: bigint[], i: bigint, codes: bigint[]): bigint[] {
    if ((i >= 257n)) {
      return codes;
    } else {
      const bl = al_at(lens, i);
      const c = al_vec_ref(nextC, bl);
      const codes1 = i64VecSet(codes, i, c);
      const nextC1 = i64VecSet(nextC, bl, al_wrap((c + 1n)));
      return huffAssignCodes(lens, nextC1, al_wrap((i + 1n)), codes1);
    }
  }

  /** Insert one Huffman symbol codeword into the binary decode trie, returning updated HuffTrieAcc. */
  // local
  function huffTrieInsertBits(left: bigint[], right: bigint[], syms: bigint[], node: bigint, code: bigint, bitIdx: bigint, sym_2: bigint, alloc: bigint): HuffTrieAcc {
    if ((bitIdx < 0n)) {
      return makeHufftrieacc(left, right, i64VecSet(syms, node, sym_2), alloc);
    } else {
      const b = ((code >> (bitIdx & 63n)) & 1n);
      const child = ((b === 0n) ? al_vec_ref(left, node) : al_vec_ref(right, node));
      if ((child >= 0n)) {
        return huffTrieInsertBits(left, right, syms, child, code, al_wrap((bitIdx - 1n)), sym_2, alloc);
      } else {
        const nn = alloc;
        if ((b === 0n)) {
          return huffTrieInsertBits(i64VecSet(left, node, nn), right, syms, nn, code, al_wrap((bitIdx - 1n)), sym_2, al_wrap((alloc + 1n)));
        } else {
          return huffTrieInsertBits(left, i64VecSet(right, node, nn), syms, nn, code, al_wrap((bitIdx - 1n)), sym_2, al_wrap((alloc + 1n)));
        }
      }
    }
  }

  /** Populate the Huffman decode trie for all 257 symbols (0..255 + EOS=256). */
  // local
  function huffTrieBuild(codes: bigint[], lens: readonly bigint[], left: bigint[], right: bigint[], syms: bigint[], i: bigint, alloc: bigint): HuffTrieAcc {
    if ((i >= 257n)) {
      return makeHufftrieacc(left, right, syms, alloc);
    } else {
      const acc1 = huffTrieInsertBits(left, right, syms, 0n, al_vec_ref(codes, i), al_wrap((al_at(lens, i) - 1n)), i, alloc);
      return huffTrieBuild(codes, lens, hufftrieaccLeft(acc1), hufftrieaccRight(acc1), hufftrieaccSyms(acc1), al_wrap((i + 1n)), hufftrieaccAlloc(acc1));
    }
  }

  /** Construct the complete RFC 7541 Appendix B Huffman encode and decode tables. */
  // local
  function buildHuffTable(): H2HuffTable {
    const lens = huffBitlensVec();
    const counts = huffCountLens(lens, 0n, new Array(al_idx(32n)).fill(0n));
    const nextC = huffNextCodes(counts, 1n, 0n, new Array(al_idx(32n)).fill(0n));
    const codes = huffAssignCodes(lens, nextC, 0n, new Array(al_idx(257n)).fill(0n));
    const tacc = huffTrieBuild(codes, lens, new Array(al_idx(520n)).fill(-1n), new Array(al_idx(520n)).fill(-1n), new Array(al_idx(520n)).fill(-1n), 0n, 1n);
    return makeH2hufftable(codes, lens, hufftrieaccLeft(tacc), hufftrieaccRight(tacc), hufftrieaccSyms(tacc));
  }

  /** Drain the up-to-four trailing bytes (lowest byte first) and join output once. */
  // local
  function huffFinish(word: bigint, n: bigint, out: readonly string[]): string {
    if ((n === 0n)) {
      return bytesConcat(reverse(out));
    } else {
      return huffFinish((word >> 8n), al_wrap((n - 1n)), cons(bytesByte(word), out));
    }
  }

  /** Encode full words without a temporary per input byte; keeps nbits <= 23 so nb1 <= 53 << 60 (never touches bit 60). */
  // local
  function huffEncodeLoop(s: string, i: bigint, n: bigint, codes: bigint[], lens: readonly bigint[], acc: bigint, nbits: bigint, out: readonly string[]): string {
    if ((i >= n)) {
      const pad = (al_wrap((0n - nbits)) & 7n);
      const tail_2 = (al_wrap((acc << (pad & 63n))) | al_wrap((al_wrap((1n << (pad & 63n))) - 1n)));
      const bits = al_wrap((nbits + pad));
      if ((bits === 0n)) {
        return huffFinish(0n, 0n, out);
      } else {
        return huffFinish(swapU32(al_wrap((tail_2 << (al_wrap((32n - bits)) & 63n)))), (bits >> 3n), out);
      }
    } else {
      const b = al_at(s, i);
      const bl = al_at(lens, b);
      const acc1 = (al_wrap((acc << (bl & 63n))) | al_vec_ref(codes, b));
      const nb1 = al_wrap((nbits + bl));
      if ((nb1 >= 32n)) {
        const rem = al_wrap((nb1 - 32n));
        const word = ((acc1 >> (rem & 63n)) & 4294967295n);
        return huffEncodeLoop(s, al_wrap((i + 1n)), n, codes, lens, ((rem === 0n) ? 0n : (acc1 & al_wrap((al_wrap((1n << (rem & 63n))) - 1n)))), rem, cons(u32Be(word), out));
      } else if ((nb1 >= 24n)) {
        const rem = al_wrap((nb1 - 16n));
        const w16 = ((acc1 >> (rem & 63n)) & 65535n);
        return huffEncodeLoop(s, al_wrap((i + 1n)), n, codes, lens, (acc1 & al_wrap((al_wrap((1n << (rem & 63n))) - 1n))), rem, cons((bytesByte((w16 >> 8n)) + bytesByte((w16 & 255n))), out));
      } else {
        return huffEncodeLoop(s, al_wrap((i + 1n)), n, codes, lens, acc1, nb1, out);
      }
    }
  }

  /** Encode s using a prebuilt RFC 7541 Appendix B Huffman table. */
  // local
  function huffEncodeWithTable(ht: H2HuffTable, s: string): string {
    return huffEncodeLoop(s, 0n, al_len(s), h2hufftableCodes(ht), h2hufftableLens(ht), 0n, 0n, null);
  }

  /** Encode s using RFC 7541 Appendix B Huffman coding. */
  export function acrH2HuffmanEncode(s: string): string {
    return huffEncodeWithTable(buildHuffTable(), s);
  }

  /**
   * Traverse the trie within each input byte, carrying scalar state across byte boundaries.
   * Check the output limit before accepting each symbol, even when the word is not yet flushed.
   */
  // local
  function huffDecodeLoop(s: string, i: bigint, n: bigint, oct: bigint, bitIdx: bigint, node: bigint, bitsInSym: bigint, allOnes: boolean, left: bigint[], right: bigint[], syms: bigint[], word: bigint, out: readonly string[], count: bigint, limit: bigint): HpackStrRes {
    if ((bitIdx < 0n)) {
      if ((i >= n)) {
        if (((bitsInSym <= 7n) && ((bitsInSym === 0n) || al_truthy(allOnes)))) {
          return HpackStrOk(huffFinish(word, (count & 3n), out), n);
        } else {
          return HpackStrErr("invalid HPACK Huffman string");
        }
      } else {
        return huffDecodeLoop(s, al_wrap((i + 1n)), n, al_at(s, i), 7n, node, bitsInSym, allOnes, left, right, syms, word, out, count, limit);
      }
    } else {
      const b = ((oct >> (bitIdx & 63n)) & 1n);
      const next = ((b === 0n) ? al_vec_ref(left, node) : al_vec_ref(right, node));
      const bit1 = al_wrap((bitIdx - 1n));
      if ((next < 0n)) {
        return HpackStrErr("invalid HPACK Huffman string");
      } else {
        const symbol = al_vec_ref(syms, next);
        if ((symbol === 256n)) {
          return HpackStrErr("invalid HPACK Huffman string");
        } else if ((symbol < 0n)) {
          return huffDecodeLoop(s, i, n, oct, bit1, next, al_wrap((bitsInSym + 1n)), (al_truthy(allOnes) ? al_bool((b === 1n)) : null), left, right, syms, word, out, count, limit);
        } else if ((count >= limit)) {
          return HpackStrErr(hpackListErr());
        } else {
          const slot = (count & 3n);
          const word1 = (word | al_wrap((symbol << (al_wrap((slot << 3n)) & 63n))));
          if ((slot === 3n)) {
            return huffDecodeLoop(s, i, n, oct, bit1, 0n, 0n, true, left, right, syms, 0n, cons(bytesU32(word1), out), al_wrap((count + 1n)), limit);
          } else {
            return huffDecodeLoop(s, i, n, oct, bit1, 0n, 0n, true, left, right, syms, word1, out, al_wrap((count + 1n)), limit);
          }
        }
      }
    }
  }

  /** Decode directly from a checked input range, allowing at most limit decoded bytes. */
  // local
  function huffDecodeBounded(ht: H2HuffTable, s: string, start: bigint, end: bigint, limit: bigint): HpackStrRes {
    return huffDecodeLoop(s, start, end, 0n, -1n, 0n, 0n, true, h2hufftableTrieLeft(ht), h2hufftableTrieRight(ht), h2hufftableTrieSym(ht), 0n, null, 0n, limit);
  }

  /** Decode a Huffman-encoded string using a prebuilt RFC 7541 Appendix B Huffman table. */
  // local
  function huffDecodeWithTable(ht: H2HuffTable, s: string): string | null {
    const __xar_m = huffDecodeBounded(ht, s, 0n, al_len(s), al_wrap((al_len(s) * 2n)));
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HpackStrOk")) {
      const v = __xar_m.val;
      const np = __xar_m.nextPos;
      return v;
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HpackStrErr")) {
      const detail = __xar_m.detail;
      return null;
    }
    return null;
  }

  /** Decode an RFC 7541 Appendix B Huffman-encoded byte string, returning nil on invalid code or padding. */
  export function acrH2HuffmanDecode(s: string): string | null {
    return huffDecodeWithTable(buildHuffTable(), s);
  }

  /** RFC 7541 Appendix A in wire-index order; slot zero is not a valid index. */
  // local
  function hpackStaticEntries(): readonly [string, string][] {
    return [""(""), ":authority"(""), ":method"("GET"), ":method"("POST"), ":path"("/"), ":path"("/index.html"), ":scheme"("http"), ":scheme"("https"), ":status"("200"), ":status"("204"), ":status"("206"), ":status"("304"), ":status"("400"), ":status"("404"), ":status"("500"), "accept-charset"(""), "accept-encoding"("gzip, deflate"), "accept-language"(""), "accept-ranges"(""), "accept"(""), "access-control-allow-origin"(""), "age"(""), "allow"(""), "authorization"(""), "cache-control"(""), "content-disposition"(""), "content-encoding"(""), "content-language"(""), "content-length"(""), "content-location"(""), "content-range"(""), "content-type"(""), "cookie"(""), "date"(""), "etag"(""), "expect"(""), "expires"(""), "from"(""), "host"(""), "if-match"(""), "if-modified-since"(""), "if-none-match"(""), "if-range"(""), "if-unmodified-since"(""), "last-modified"(""), "link"(""), "location"(""), "max-forwards"(""), "proxy-authenticate"(""), "proxy-authorization"(""), "range"(""), "referer"(""), "refresh"(""), "retry-after"(""), "server"(""), "set-cookie"(""), "strict-transport-security"(""), "transfer-encoding"(""), "user-agent"(""), "vary"(""), "via"(""), "www-authenticate"("")];
  }

  /** Build the name-to-first-index lookup once when creating a context, from the wire table. */
  // local
  function hpackIndexNames(idx: bigint, names: ReadonlyMap<string, bigint>): ReadonlyMap<string, bigint> {
    if ((idx === 0n)) {
      return names;
    } else {
      return hpackIndexNames(al_wrap((idx - 1n)), mapPut(names, head(al_at(hpackStaticEntries(), idx)), idx));
    }
  }

  /** Compute the RFC 7541 Section 4.1 size of a dynamic table entry (name + value + 32). */
  // local
  function hpackEntrySize(name: string, val: string): bigint {
    return al_wrap((al_wrap((al_len(name) + al_len(val))) + 32n));
  }

  /** Collect dynamic table entries from seq up to head - 1 into newest-first list acc. */
  // local
  function hpackEntriesLoop(tbl: ReadonlyMap<bigint, [string, string]>, seq: bigint, head_2: bigint, acc: readonly [string, string][]): readonly [string, string][] {
    if ((seq >= head_2)) {
      return acc;
    } else {
      return hpackEntriesLoop(tbl, al_wrap((seq + 1n)), head_2, cons((tbl.get(seq) ?? null), acc));
    }
  }

  /** Return dynamic table entries in newest-first RFC 7541 order. */
  export function hpackctxEntries(ctx: HpackCtx): readonly [string, string][] {
    return hpackEntriesLoop(hpackctxTable(ctx), hpackctxTail(ctx), hpackctxHead(ctx), null);
  }

  /** Construct a fresh HPACK context with the given initial and protocol max dynamic table size (clamped >= 0). */
  export function acrH2HpackNew(maxTableSize: bigint): HpackCtx {
    const msz = ((maxTableSize < 0n) ? 0n : maxTableSize);
    return makeHpackctx(
      new Map(),
      0n,
      0n,
      0n,
      msz,
      msz,
      buildHuffTable(),
      -1n,
      hpackIndexNames(61n, new Map())
    );
  }

  /**
   * Evict oldest entries in O(1) per evicted entry until dynamic table size fits within target-max;
   * emptying the table resets sequence indices to 0 in O(1) to prevent O(N^2) churn and 61-bit growth.
   */
  // local
  function hpackEvict(tbl: ReadonlyMap<bigint, [string, string]>, tail_2: bigint, head_2: bigint, sz: bigint, targetMax: bigint): [ReadonlyMap<bigint, [string, string]>, bigint, bigint, bigint] {
    if (((targetMax <= 0n) || (tail_2 >= head_2))) {
      return [new Map(), 0n, 0n, 0n];
    } else if ((sz <= targetMax)) {
      return [tbl, tail_2, head_2, sz];
    } else {
      const old = (tbl.get(tail_2) ?? null);
      const esz = hpackEntrySize(head(old), tail(old));
      const ntail = al_wrap((tail_2 + 1n));
      if ((ntail >= head_2)) {
        return [new Map(), 0n, 0n, 0n];
      } else {
        return hpackEvict(mapDel(tbl, tail_2), ntail, head_2, al_wrap((sz - esz)), targetMax);
      }
    }
  }

  /** Update the HPACK context's active max dynamic table size (clamped >= 0), evicting entries as needed. */
  export function acrH2HpackSetMaxSize(ctx: HpackCtx, newMax: bigint): HpackCtx {
    const nm = ((newMax < 0n) ? 0n : newMax);
    const [tbl, tail_2, head_2, sz]: [ReadonlyMap<bigint, [string, string]>, bigint, bigint, bigint] = hpackEvict(hpackctxTable(ctx), hpackctxTail(ctx), hpackctxHead(ctx), hpackctxSize(ctx), nm);
    return makeHpackctx(
      tbl,
      tail_2,
      head_2,
      sz,
      nm,
      hpackctxProtoMaxSize(ctx),
      hpackctxHuff(ctx),
      hpackctxPendingUpd(ctx),
      hpackctxStaticNames(ctx)
    );
  }

  /**
   * Apply a peer SETTINGS_HEADER_TABLE_SIZE to an encoder context (clamped >= 0); a shrink evicts entries and
   * queues the RFC 7541 Section 4.2 dynamic table size update for the next header block.
   */
  export function acrH2HpackSetProtoMax(ctx: HpackCtx, protoMax: bigint): HpackCtx {
    const pm = ((protoMax < 0n) ? 0n : protoMax);
    const oldMax = hpackctxMaxSize(ctx);
    const effMax = fxMin(oldMax, pm);
    const pend = ((effMax === oldMax) ? hpackctxPendingUpd(ctx) : effMax);
    const [tbl, tail_2, head_2, sz]: [ReadonlyMap<bigint, [string, string]>, bigint, bigint, bigint] = hpackEvict(hpackctxTable(ctx), hpackctxTail(ctx), hpackctxHead(ctx), hpackctxSize(ctx), effMax);
    return makeHpackctx(tbl, tail_2, head_2, sz, effMax, pm, hpackctxHuff(ctx), pend, hpackctxStaticNames(ctx));
  }

  /** Insert (name . val) at the front of the HPACK dynamic table per RFC 7541 Section 4.4 in amortized O(1). */
  // local
  function hpackInsert(ctx: HpackCtx, name: string, val: string): HpackCtx {
    const esz = hpackEntrySize(name, val);
    const msz = hpackctxMaxSize(ctx);
    const pmsz = hpackctxProtoMaxSize(ctx);
    const ht = hpackctxHuff(ctx);
    if ((esz > msz)) {
      return makeHpackctx(
        new Map(),
        0n,
        0n,
        0n,
        msz,
        pmsz,
        ht,
        hpackctxPendingUpd(ctx),
        hpackctxStaticNames(ctx)
      );
    } else {
      const [tbl, tail_2, head_2, sz]: [ReadonlyMap<bigint, [string, string]>, bigint, bigint, bigint] = hpackEvict(hpackctxTable(ctx), hpackctxTail(ctx), hpackctxHead(ctx), hpackctxSize(ctx), al_wrap((msz - esz)));
      return makeHpackctx(
        mapPut(tbl, head_2, cons(name, val)),
        tail_2,
        al_wrap((head_2 + 1n)),
        al_wrap((sz + esz)),
        msz,
        pmsz,
        ht,
        hpackctxPendingUpd(ctx),
        hpackctxStaticNames(ctx)
      );
    }
  }

  /** Look up 1-based HPACK index across static (1..61) and dynamic (62..) tables in O(1). */
  // local
  function hpackTableGet(ctx: HpackCtx, idx: bigint): [string, string] | null {
    if ((idx <= 0n)) {
      return null;
    } else if ((idx <= 61n)) {
      return al_at(hpackStaticEntries(), idx);
    } else {
      const rel = al_wrap((idx - 62n));
      const head_2 = hpackctxHead(ctx);
      const tail_2 = hpackctxTail(ctx);
      if ((rel >= al_wrap((head_2 - tail_2)))) {
        return null;
      } else {
        return (hpackctxTable(ctx).get(al_wrap((al_wrap((head_2 - 1n)) - rel))) ?? null);
      }
    }
  }

  /** Check only the selected name's contiguous entries (at most seven, for :status). */
  // local
  function hpackStaticExact(name: string, val: string, idx: bigint): bigint {
    if ((idx > 61n)) {
      return 0n;
    } else {
      const entry = al_at(hpackStaticEntries(), idx);
      if ((!(al_equal(head(entry), name)))) {
        return 0n;
      } else if (al_equal(tail(entry), val)) {
        return idx;
      } else {
        return hpackStaticExact(name, val, al_wrap((idx + 1n)));
      }
    }
  }

  /** Search dynamic table entries from seq down to tail (newest first) for exact or name-only match. */
  // local
  function hpackFindDynamic(tbl: ReadonlyMap<bigint, [string, string]>, seq: bigint, tail_2: bigint, name: string, val: string, idx: bigint, nameIdx: bigint): [bigint, boolean] {
    if ((seq < tail_2)) {
      return cons(nameIdx, null);
    } else {
      const e = (tbl.get(seq) ?? null);
      if (al_equal(head(e), name)) {
        if (al_equal(tail(e), val)) {
          return cons(idx, true);
        } else {
          return hpackFindDynamic(tbl, al_wrap((seq - 1n)), tail_2, name, val, al_wrap((idx + 1n)), ((nameIdx === 0n) ? idx : nameIdx));
        }
      } else {
        return hpackFindDynamic(tbl, al_wrap((seq - 1n)), tail_2, name, val, al_wrap((idx + 1n)), nameIdx);
      }
    }
  }

  /** Search static then dynamic table for (name . val), returning (cons index exact-match-p). */
  // local
  function hpackFind(ctx: HpackCtx, name: string, val: string): [bigint, boolean] {
    const first = al_map_get_or(hpackctxStaticNames(ctx), name, 0n);
    const exact = ((first === 0n) ? 0n : hpackStaticExact(name, val, first));
    if ((exact > 0n)) {
      return cons(exact, true);
    } else {
      return hpackFindDynamic(hpackctxTable(ctx), al_wrap((hpackctxHead(ctx) - 1n)), hpackctxTail(ctx), name, val, 62n, first);
    }
  }

  /** Add the HPACK literal's prefix and body to the reverse wire list without copying the body. */
  // local
  function hpackEncodeStr(ht: H2HuffTable, s: string, useHuffman: boolean, acc: readonly string[]): readonly string[] {
    const hs = (al_truthy(useHuffman) ? huffEncodeWithTable(ht, s) : s);
    if ((al_len(hs) < al_len(s))) {
      return cons(hs, cons(acrH2HpackIntEncode(al_len(hs), 128n, 7n), acc));
    } else {
      return cons(s, cons(acrH2HpackIntEncode(al_len(s), 0n, 7n), acc));
    }
  }

  /** Encode header list sequentially, threading updated HpackCtx. */
  // local
  function hpackEncodeLoop(ctx: HpackCtx, hdrs: readonly [string, string][], useHuffman: boolean, acc: readonly string[]): [string, HpackCtx] {
    if ((hdrs === null)) {
      return cons(bytesConcat(reverse(acc)), ctx);
    } else {
      const h = head(hdrs);
      const name = h[0];
      const val = h[1];
      const found = hpackFind(ctx, name, val);
      const idx = found[0];
      const exact = found[1];
      const ht = hpackctxHuff(ctx);
      if (al_truthy(exact)) {
        const wire = acrH2HpackIntEncode(idx, 128n, 7n);
        return hpackEncodeLoop(ctx, tail(hdrs), useHuffman, cons(wire, acc));
      } else if ((idx > 0n)) {
        const chunks = hpackEncodeStr(ht, val, useHuffman, cons(acrH2HpackIntEncode(idx, 64n, 6n), acc));
        const ctx1 = hpackInsert(ctx, name, val);
        return hpackEncodeLoop(ctx1, tail(hdrs), useHuffman, chunks);
      } else {
        const nameChunks = hpackEncodeStr(ht, name, useHuffman, cons(bytesByte(64n), acc));
        const chunks = hpackEncodeStr(ht, val, useHuffman, nameChunks);
        const ctx1 = hpackInsert(ctx, name, val);
        return hpackEncodeLoop(ctx1, tail(hdrs), useHuffman, chunks);
      }
    }
  }

  /** Encode a list of (name . value) header pairs into an HPACK header block, returning (cons wire ctx). */
  export function acrH2HpackEncode(ctx: HpackCtx, headers: readonly [string, string][], useHuffman: boolean): [string, HpackCtx] {
    const pend = hpackctxPendingUpd(ctx);
    if ((pend < 0n)) {
      return hpackEncodeLoop(ctx, headers, useHuffman, null);
    } else {
      const ctx1 = makeHpackctx(
        hpackctxTable(ctx),
        hpackctxTail(ctx),
        hpackctxHead(ctx),
        hpackctxSize(ctx),
        hpackctxMaxSize(ctx),
        hpackctxProtoMaxSize(ctx),
        hpackctxHuff(ctx),
        -1n,
        hpackctxStaticNames(ctx)
      );
      return hpackEncodeLoop(ctx1, headers, useHuffman, [acrH2HpackIntEncode(pend, 32n, 5n)]);
    }
  }

  /** Error detail for a decoded header list past acr-h2-max-header-list. */
  // local
  function hpackListErr(): string {
    return "HPACK decoded header list exceeds acr-h2-max-header-list";
  }

  /**
   * Decode an HPACK string literal (raw or Huffman-coded) starting at pos in block, failing closed
   * before slicing or decoding once its decoded length would exceed budget bytes.
   */
  // local
  function hpackDecodeStr(ht: H2HuffTable, block: string, pos: bigint, budget: bigint): HpackStrRes {
    const blen = al_len(block);
    if ((pos >= blen)) {
      return HpackStrErr("truncated HPACK string");
    } else if ((budget < 0n)) {
      return HpackStrErr(hpackListErr());
    } else {
      const isHuff = al_bool((!((al_at(block, pos) & 128n) === 0n)));
      const __xar_m = hpackIntDecode(block, pos, 7n);
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HpIntErr")) {
        const detail = __xar_m.detail;
        return HpackStrErr(detail);
      }
      if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HpIntOk")) {
        const slen = __xar_m.val;
        const p1 = __xar_m.nextPos;
        if ((al_wrap((p1 + slen)) > blen)) {
          return HpackStrErr("HPACK string exceeds header block");
        } else if ((!al_truthy(isHuff))) {
          if ((slen > budget)) {
            return HpackStrErr(hpackListErr());
          } else {
            return HpackStrOk(al_sub(block, p1, al_wrap((p1 + slen))), al_wrap((p1 + slen)));
          }
        } else if ((al_wrap((slen * 8n)) > al_wrap((al_wrap((budget * 30n)) + 7n)))) {
          return HpackStrErr(hpackListErr());
        } else {
          return huffDecodeBounded(ht, block, p1, al_wrap((p1 + slen)), budget);
        }
      }
      return null;
    }
  }

  /** Remaining decoded bytes available to the next field's name and value under the list bound. */
  // local
  function hpackFieldBudget(used: bigint): bigint {
    return al_wrap((al_wrap((acrH2MaxHeaderList() - used)) - 32n));
  }

  /**
   * Decode one literal header field name+value step without recursing back into hpack-decode-loop.
   * Returns (values err-or-nil name val next-pos).
   */
  // local
  function hpackDecodeLiteralStep(ctx: HpackCtx, block: string, pos: bigint, prefixBits: bigint, used: bigint): [string | null, string, string, bigint] {
    const ht = hpackctxHuff(ctx);
    const __xar_m = hpackIntDecode(block, pos, prefixBits);
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HpIntErr")) {
      const detail = __xar_m.detail;
      return [detail, "", "", pos];
    }
    if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HpIntOk")) {
      const nameIdx = __xar_m.val;
      const p1 = __xar_m.nextPos;
      if ((nameIdx > 0n)) {
        const entry = hpackTableGet(ctx, nameIdx);
        if ((entry === null)) {
          return ["HPACK literal name index out of bounds", "", "", p1];
        } else {
          const __xar_m_2 = hpackDecodeStr(ht, block, p1, al_wrap((hpackFieldBudget(used) - al_len(head(entry)))));
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "HpackStrErr")) {
            const detail = __xar_m_2.detail;
            return [detail, "", "", p1];
          }
          if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "HpackStrOk")) {
            const val = __xar_m_2.val;
            const p2 = __xar_m_2.nextPos;
            return [null, head(entry), val, p2];
          }
          return null;
        }
      } else {
        const __xar_m_2 = hpackDecodeStr(ht, block, p1, hpackFieldBudget(used));
        if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "HpackStrErr")) {
          const detail = __xar_m_2.detail;
          return [detail, "", "", p1];
        }
        if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2.tag === "HpackStrOk")) {
          const name = __xar_m_2.val;
          const p2 = __xar_m_2.nextPos;
          const __xar_m_3 = hpackDecodeStr(ht, block, p2, al_wrap((hpackFieldBudget(used) - al_len(name))));
          if ((__xar_m_3 !== null && typeof __xar_m_3 === "object" && __xar_m_3.tag === "HpackStrErr")) {
            const detail = __xar_m_3.detail;
            return [detail, "", "", p2];
          }
          if ((__xar_m_3 !== null && typeof __xar_m_3 === "object" && __xar_m_3.tag === "HpackStrOk")) {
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
  export function acrH2MaxHeaderList(): bigint {
    return 65536n;
  }

  /**
   * Decode an HPACK header block byte-by-byte in a single self-tail-recursive loop (O(1) Wasm32 stack), enforcing
   * RFC 7541 rules, size update placement, a bound on consecutive leading dynamic table size updates (upds-left: -1
   * after any field), and the acr-h2-max-header-list budget (used) that bounds dynamic-table bombs before they allocate.
   */
  // local
  function hpackDecodeLoop(ctx: HpackCtx, block: string, pos: bigint, blen: bigint, updsLeft: bigint, acc: readonly [string, string][], used: bigint): HpDecRes {
    if ((pos >= blen)) {
      return HpDecOk(reverse(acc), ctx);
    } else {
      const b = al_at(block, pos);
      if ((!((b & 128n) === 0n))) {
        const __xar_m = hpackIntDecode(block, pos, 7n);
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HpIntErr")) {
          const detail = __xar_m.detail;
          return HpDecErr(detail);
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HpIntOk")) {
          const idx = __xar_m.val;
          const p1 = __xar_m.nextPos;
          const entry = hpackTableGet(ctx, idx);
          if ((entry === null)) {
            return HpDecErr("HPACK indexed field out of bounds");
          } else {
            const used1 = al_wrap((used + hpackEntrySize(head(entry), tail(entry))));
            if ((used1 > acrH2MaxHeaderList())) {
              return HpDecErr(hpackListErr());
            } else {
              return hpackDecodeLoop(ctx, block, p1, blen, -1n, cons(entry, acc), used1);
            }
          }
        }
        return null;
      } else if ((((b & 64n) === 0n) && (!((b & 32n) === 0n)))) {
        if ((updsLeft < 0n)) {
          return HpDecErr("HPACK dynamic table size update after header field");
        } else if ((updsLeft === 0n)) {
          return HpDecErr("too many HPACK dynamic table size updates");
        } else {
          const __xar_m = hpackIntDecode(block, pos, 5n);
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HpIntErr")) {
            const detail = __xar_m.detail;
            return HpDecErr(detail);
          }
          if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "HpIntOk")) {
            const nsz = __xar_m.val;
            const p1 = __xar_m.nextPos;
            if ((nsz > hpackctxProtoMaxSize(ctx))) {
              return HpDecErr("HPACK dynamic table size update exceeds protocol max");
            } else {
              return hpackDecodeLoop(acrH2HpackSetMaxSize(ctx, nsz), block, p1, blen, al_wrap((updsLeft - 1n)), acc, used);
            }
          }
          return null;
        }
      } else {
        const doIndex = al_bool((!((b & 64n) === 0n)));
        const pbits = ((!((b & 64n) === 0n)) ? 6n : 4n);
        const [err, name, val, p2]: [string | null, string, string, bigint] = hpackDecodeLiteralStep(ctx, block, pos, pbits, used);
        if ((!(err === null))) {
          return HpDecErr(err);
        } else {
          const used1 = al_wrap((used + hpackEntrySize(name, val)));
          if ((used1 > acrH2MaxHeaderList())) {
            return HpDecErr(hpackListErr());
          } else {
            return hpackDecodeLoop((al_truthy(doIndex) ? hpackInsert(ctx, name, val) : ctx), block, p2, blen, -1n, cons(cons(name, val), acc), used1);
          }
        }
      }
    }
  }

  /** Decode an HPACK header block with the internal result type used by the decoder loop. */
  export function hpackDecodeBlock(ctx: HpackCtx, block: string): HpDecRes {
    return hpackDecodeLoop(ctx, block, 0n, al_len(block), 32n, null, 0n);
  }

  /** Return the default receive body bound (16 MiB) applied by servers and clients. */
  export function acrH2DefaultMaxBody(): bigint {
    return 16777216n;
  }

  /**
   * Aggregate request-body bytes one connection may buffer across all of its streams before the server
   * withholds connection-level WINDOW_UPDATE credit (16 MiB), so unread uploads cannot grow unbounded.
   */
  export function acrH2MaxConnBuffer(): bigint {
    return 16777216n;
  }

  /**
   * Control replies (PING ACK / SETTINGS ACK) a coordinator may hand to its writer before the writer
   * has flushed them. Past this the peer is flooding faster than the socket drains: GOAWAY
   * ENHANCE_YOUR_CALM (0x0b) and close instead of queueing without bound.
   */
  export function acrH2MaxPendingCtl(): bigint {
    return 128n;
  }

  /**
   * PING and SETTINGS frames one connection may send in total; a keep-alive peer needs a handful, so a
   * flood past this earns GOAWAY ENHANCE_YOUR_CALM even when it drains every answer.
   */
  export function acrH2MaxCtlFrames(): bigint {
    return 1024n;
  }

  /**
   * Frames a reader actor may push to its coordinator before waiting for credit, and the batch size the
   * coordinator refills after consuming. The window bounds the coordinator's mailbox under any flood.
   */
  export function acrH2ReaderWindow(): bigint {
    return 64n;
  }

}

