// [Alien pure view (ts) | 94 fns, 7 structs | 16 effectful]
// effects: spawn=1
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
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

import * as ref from "./acr_ref";

import * as result from "./result";

export namespace acr_pg {
  // export: pg-protocol-v3, pg-max-msg-len, pg-max-cols, pg-max-rows, pg-max-result-bytes, pg-max-startup-msgs, pg-max-query-msgs, pg-max-startup-len, pg-max-err-fields, pg-max-timeout-ms, pgcoldesc, make-pgcoldesc, pgcoldesc-p, pgcoldesc-name, pgcoldesc-table-oid, pgcoldesc-attr-num, pgcoldesc-type-oid, pgcoldesc-type-size, pgcoldesc-type-mod, pgcoldesc-fmt-code, pgmsg, pgauthok, pgauthcleartext, pgauthmd5, pgauthunsupported, pgparamstatus, pgbackendkey, pgreadyforquery, pgrowdesc, pgdatarow, pgcmdcomplete, pgemptyquery, pgerrorresp, pgnoticeresp, pgunknown, pgqueryresult, make-pgqueryresult, pgqueryresult-p, pgqueryresult-cols, pgqueryresult-rows, pgqueryresult-command-tag, pgconn, make-pgconn, pgconn-p, pgconn-actor, pgconn-backend-pid, pgconn-backend-secret, pgconn-params, pgconn-timeout-ms, pgconnmsg, pgreqquery, pgreqclose, pgconnreply, pgqueryreply, pgclosereply, pg-md5-hex, pg-md5-password, pg-error-message, pg-encode-startup, pg-encode-password, pg-encode-query, pg-encode-terminate, pg-encode-copy-fail, pg-encode-auth-ok, pg-encode-auth-cleartext, pg-encode-auth-md5, pg-encode-param-status, pg-encode-backend-key, pg-encode-ready, pg-encode-row-desc, pg-encode-data-row, pg-encode-cmd-complete, pg-encode-error, pg-decode-msg-at, pg-decode-msg, pg-connect, pg-query, pg-close

  /** PostgreSQL v3.0 protocol version number (3 << 16 = 196608). */
  export function pgProtocolV3(): bigint {
    return 196608n;
  }

  /** Maximum wire message length accepted (16 MiB, including the 4-byte length field). */
  export function pgMaxMsgLen(): bigint {
    return 16777216n;
  }

  /** Maximum number of columns accepted in RowDescription or DataRow. */
  export function pgMaxCols(): bigint {
    return 4096n;
  }

  /** Maximum number of rows buffered in a single simple-query result. */
  export function pgMaxRows(): bigint {
    return 100000n;
  }

  /** Maximum DataRow payload bytes buffered in a single simple-query result (64 MiB). */
  export function pgMaxResultBytes(): bigint {
    return 67108864n;
  }

  /** Maximum backend messages accepted during startup before ReadyForQuery. */
  export function pgMaxStartupMsgs(): bigint {
    return 4096n;
  }

  /** Maximum non-DataRow backend messages accepted while one simple query awaits ReadyForQuery. */
  export function pgMaxQueryMsgs(): bigint {
    return 65536n;
  }

  /** Maximum StartupMessage length (the PostgreSQL server's own MAX_STARTUP_PACKET_LENGTH). */
  export function pgMaxStartupLen(): bigint {
    return 10000n;
  }

  /** Maximum field pairs accepted in a single ErrorResponse or NoticeResponse message. */
  export function pgMaxErrFields(): bigint {
    return 256n;
  }

  /** Largest accepted per-request timeout-ms for PostgreSQL connections (1 hour); timeouts must be >= 1. */
  export function pgMaxTimeoutMs(): bigint {
    return 3600000n;
  }

  /** Metadata describing one column from a PostgreSQL RowDescription message. */
  export interface PgColDesc {
    readonly name: string;
    readonly tableOid: bigint;
    readonly attrNum: bigint;
    readonly typeOid: bigint;
    readonly typeSize: bigint;
    readonly typeMod: bigint;
    readonly fmtCode: bigint;
  }

  /** Decoded PostgreSQL v3.0 backend wire message. */
  export type PgMsg = { _tag: "PgAuthOk" } | { _tag: "PgAuthCleartext" } | { _tag: "PgAuthMD5"; salt: string } | { _tag: "PgAuthUnsupported"; code: bigint } | { _tag: "PgParamStatus"; name: string; val: string } | { _tag: "PgBackendKey"; pid: bigint; secret: bigint } | { _tag: "PgReadyForQuery"; status: bigint } | { _tag: "PgRowDesc"; cols: readonly PgColDesc[] } | { _tag: "PgDataRow"; fields: readonly (string | null)[] } | { _tag: "PgCmdComplete"; tag: string } | { _tag: "PgEmptyQuery" } | { _tag: "PgErrorResp"; fields: readonly [bigint, string][] } | { _tag: "PgNoticeResp"; fields: readonly [bigint, string][] } | { _tag: "PgUnknown"; tag: bigint; body: string };
  export function PgAuthOk(): PgMsg { return { _tag: "PgAuthOk" }; }
  export function PgAuthCleartext(): PgMsg { return { _tag: "PgAuthCleartext" }; }
  export function PgAuthMD5(salt: string): PgMsg { return { _tag: "PgAuthMD5", salt }; }
  export function PgAuthUnsupported(code: bigint): PgMsg { return { _tag: "PgAuthUnsupported", code }; }
  export function PgParamStatus(name: string, val: string): PgMsg { return { _tag: "PgParamStatus", name, val }; }
  export function PgBackendKey(pid: bigint, secret: bigint): PgMsg { return { _tag: "PgBackendKey", pid, secret }; }
  export function PgReadyForQuery(status: bigint): PgMsg { return { _tag: "PgReadyForQuery", status }; }
  export function PgRowDesc(cols: readonly PgColDesc[]): PgMsg { return { _tag: "PgRowDesc", cols }; }
  export function PgDataRow(fields: readonly (string | null)[]): PgMsg { return { _tag: "PgDataRow", fields }; }
  export function PgCmdComplete(tag: string): PgMsg { return { _tag: "PgCmdComplete", tag }; }
  export function PgEmptyQuery(): PgMsg { return { _tag: "PgEmptyQuery" }; }
  export function PgErrorResp(fields: readonly [bigint, string][]): PgMsg { return { _tag: "PgErrorResp", fields }; }
  export function PgNoticeResp(fields: readonly [bigint, string][]): PgMsg { return { _tag: "PgNoticeResp", fields }; }
  export function PgUnknown(tag: bigint, body: string): PgMsg { return { _tag: "PgUnknown", tag, body }; }

  /** Result of a PostgreSQL simple query containing columns, rows (nil = SQL NULL), and command tag. */
  export interface PgQueryResult {
    readonly cols: readonly PgColDesc[];
    readonly rows: readonly (readonly (string | null)[])[];
    readonly commandTag: string;
  }

  /** Typed request protocol sent to a PostgreSQL connection actor. */
  export type PgConnMsg = { tag: "PgReqQuery"; reply: Pid<PgConnReply>; ref: bigint; sql: string } | { tag: "PgReqClose"; reply: Pid<PgConnReply>; ref: bigint };
  export function PgReqQuery(reply: Pid<PgConnReply>, ref: bigint, sql: string): PgConnMsg { return { tag: "PgReqQuery", reply, ref, sql }; }
  export function PgReqClose(reply: Pid<PgConnReply>, ref: bigint): PgConnMsg { return { tag: "PgReqClose", reply, ref }; }

  /** Typed response protocol returned by a PostgreSQL connection actor. */
  export type PgConnReply = { tag: "PgQueryReply"; ref: bigint; res: Result<PgQueryResult, string> } | { tag: "PgCloseReply"; ref: bigint; ok: boolean };
  export function PgQueryReply(ref: bigint, res: Result<PgQueryResult, string>): PgConnReply { return { tag: "PgQueryReply", ref, res }; }
  export function PgCloseReply(ref: bigint, ok: boolean): PgConnReply { return { tag: "PgCloseReply", ref, ok }; }

  /**
   * Live PostgreSQL connection handle wrapping its typed actor, startup session metadata, and the
   * per-request timeout bounding each query end to end.
   */
  export interface PgConn {
    readonly actor: Pid<PgConnMsg>;
    readonly backendPid: bigint;
    readonly backendSecret: bigint;
    readonly params: readonly [string, string][];
    readonly timeoutMs: bigint;
  }

  /** Internal startup state accumulated between authentication and ReadyForQuery. */
  export interface PgStartupState {
    readonly pid: bigint;
    readonly secret: bigint;
    readonly params: readonly [string, string][];
    readonly buf: string;
  }

  /** Mask an integer to unsigned 32-bit range (0 .. 4294967295). */
  // local
  function u32(x: bigint): bigint {
    return (x & 4294967295n);
  }

  /** Wrapping unsigned 32-bit addition. */
  // local
  function u32Plus(a: bigint, b: bigint): bigint {
    return u32(al_wrap((a + b)));
  }

  /** Unsigned 32-bit left rotation by n bits (1 <= n <= 31). */
  // local
  function u32Rotl(v: bigint, n: bigint): bigint {
    return u32((al_wrap((v << (n & 63n))) | (u32(v) >> (al_wrap((32n - n)) & 63n))));
  }

  /** Encode an integer as 2 big-endian bytes via a single bytes-u32 slice. */
  // local
  function encodeI16Be(v: bigint): string {
    return al_sub((bytesU32((((v >> 8n) & 255n) | al_wrap(((v & 255n) << 8n))))), 0n, 2n);
  }

  /** Encode an integer as 4 big-endian bytes in one allocation via bytes-u32. */
  // local
  function encodeI32Be(v: bigint): string {
    return bytesU32((((v >> 24n) & 255n) | (al_wrap((((v >> 16n) & 255n) << 8n)) | (al_wrap((((v >> 8n) & 255n) << 16n)) | al_wrap(((v & 255n) << 24n))))));
  }

  /** Encode the 5-byte PostgreSQL message header (tag byte + 4-byte BE length) via bytes-u64. */
  // local
  function encodeMsgHdr(tag: bigint, mlen: bigint): string {
    return al_sub((bytesU64(((tag & 255n) | (al_wrap((((mlen >> 24n) & 255n) << 8n)) | (al_wrap((((mlen >> 16n) & 255n) << 16n)) | (al_wrap((((mlen >> 8n) & 255n) << 24n)) | al_wrap(((mlen & 255n) << 32n)))))))), 0n, 5n);
  }

  /** Decode an unsigned 16-bit big-endian integer at pos. */
  // local
  function decodeU16Be(s: string, pos: bigint): bigint {
    return (al_wrap((al_at(s, pos) << 8n)) | al_at(s, al_wrap((pos + 1n))));
  }

  /** Decode a signed 16-bit big-endian integer at pos. */
  // local
  function decodeI16Be(s: string, pos: bigint): bigint {
    const u = decodeU16Be(s, pos);
    if ((u >= 32768n)) {
      return al_wrap((u - 65536n));
    } else {
      return u;
    }
  }

  /** Decode an unsigned 32-bit big-endian integer at pos. */
  // local
  function decodeU32Be(s: string, pos: bigint): bigint {
    return (al_wrap((al_at(s, pos) << 24n)) | (al_wrap((al_at(s, al_wrap((pos + 1n))) << 16n)) | (al_wrap((al_at(s, al_wrap((pos + 2n))) << 8n)) | al_at(s, al_wrap((pos + 3n))))));
  }

  /** Decode a signed 32-bit big-endian integer at pos. */
  // local
  function decodeI32Be(s: string, pos: bigint): bigint {
    const u = decodeU32Be(s, pos);
    if ((u >= 2147483648n)) {
      return al_wrap((u - 4294967296n));
    } else {
      return u;
    }
  }

  /** Decode an unsigned 32-bit little-endian integer at pos. */
  // local
  function decodeU32Le(s: string, pos: bigint): bigint {
    return (al_at(s, pos) | (al_wrap((al_at(s, al_wrap((pos + 1n))) << 8n)) | (al_wrap((al_at(s, al_wrap((pos + 2n))) << 16n)) | al_wrap((al_at(s, al_wrap((pos + 3n))) << 24n)))));
  }

  /** Return the 64-entry RFC 1321 MD5 sine constant table. */
  // local
  function md5KTable(): readonly bigint[] {
    return [
      3614090360n,
      3905402710n,
      606105819n,
      3250441966n,
      4118548399n,
      1200080426n,
      2821735955n,
      4249261313n,
      1770035416n,
      2336552879n,
      4294925233n,
      2304563134n,
      1804603682n,
      4254626195n,
      2792965006n,
      1236535329n,
      4129170786n,
      3225465664n,
      643717713n,
      3921069994n,
      3593408605n,
      38016083n,
      3634488961n,
      3889429448n,
      568446438n,
      3275163606n,
      4107603335n,
      1163531501n,
      2850285829n,
      4243563512n,
      1735328473n,
      2368359562n,
      4294588738n,
      2272392833n,
      1839030562n,
      4259657740n,
      2763975236n,
      1272893353n,
      4139469664n,
      3200236656n,
      681279174n,
      3936430074n,
      3572445317n,
      76029189n,
      3654602809n,
      3873151461n,
      530742520n,
      3299628645n,
      4096336452n,
      1126891415n,
      2878612391n,
      4237533241n,
      1700485571n,
      2399980690n,
      4293915773n,
      2240044497n,
      1873313359n,
      4264355552n,
      2734768916n,
      1309151649n,
      4149444226n,
      3174756917n,
      718787259n,
      3951481745n
    ];
  }

  /** Return the 64-entry RFC 1321 MD5 per-round rotation shift counts. */
  // local
  function md5STable(): readonly bigint[] {
    return [
      7n,
      12n,
      17n,
      22n,
      7n,
      12n,
      17n,
      22n,
      7n,
      12n,
      17n,
      22n,
      7n,
      12n,
      17n,
      22n,
      5n,
      9n,
      14n,
      20n,
      5n,
      9n,
      14n,
      20n,
      5n,
      9n,
      14n,
      20n,
      5n,
      9n,
      14n,
      20n,
      4n,
      11n,
      16n,
      23n,
      4n,
      11n,
      16n,
      23n,
      4n,
      11n,
      16n,
      23n,
      4n,
      11n,
      16n,
      23n,
      6n,
      10n,
      15n,
      21n,
      6n,
      10n,
      15n,
      21n,
      6n,
      10n,
      15n,
      21n,
      6n,
      10n,
      15n,
      21n
    ];
  }

  /** Produce a string of count zero bytes. */
  // local
  function zeroBytes(count: bigint, acc: readonly string[]): string {
    if ((count <= 0n)) {
      return bytesConcat(acc);
    } else {
      return zeroBytes(al_wrap((count - 1n)), cons(bytesByte(0n), acc));
    }
  }

  /** Pad input bytes per RFC 1321 (0x80 + zeros to 56 mod 64 + 64-bit LE bit length). */
  // local
  function md5Pad(msg: string): string {
    const n = al_len(msg);
    const rem = al_mod(al_wrap((n + 1n)), 64n);
    const padZeros = ((rem <= 56n) ? al_wrap((56n - rem)) : al_wrap((120n - rem)));
    const bitLo = u32(al_wrap((n << 3n)));
    const bitHi = u32((n >> 29n));
    return bytesConcat([msg, bytesByte(128n), zeroBytes(padZeros, null), bytesU32(bitLo), bytesU32(bitHi)]);
  }

  /** Execute the 64 MD5 compression rounds on one 64-byte block at block-off. */
  // local
  function md5Rounds(blk: string, off: bigint, ktab: readonly bigint[], stab: readonly bigint[], i: bigint, a: bigint, b: bigint, c: bigint, d: bigint): [bigint, bigint, bigint, bigint] {
    if ((i === 64n)) {
      return [a, b, c, d];
    } else {
      const f = ((i < 16n) ? u32(((b & c) | ((b ^ 4294967295n) & d))) : ((i < 32n) ? u32(((d & b) | ((d ^ 4294967295n) & c))) : ((i < 48n) ? u32((b ^ (c ^ d))) : u32((c ^ (b | (d ^ 4294967295n)))))));
      const g = ((i < 16n) ? i : ((i < 32n) ? al_mod(al_wrap((al_wrap((5n * i)) + 1n)), 16n) : ((i < 48n) ? al_mod(al_wrap((al_wrap((3n * i)) + 5n)), 16n) : al_mod(al_wrap((7n * i)), 16n))));
      const mg = decodeU32Le(blk, al_wrap((off + al_wrap((g * 4n)))));
      const ki = al_vec_ref(ktab, i);
      const si = al_vec_ref(stab, i);
      const tmp = u32Plus(a, u32Plus(f, u32Plus(ki, mg)));
      const nb = u32Plus(b, u32Rotl(tmp, si));
      return md5Rounds(blk, off, ktab, stab, al_wrap((i + 1n)), d, nb, b, c);
    }
  }

  /** Process all 64-byte blocks of the padded message sequentially. */
  // local
  function md5Blocks(padded: string, n: bigint, off: bigint, ktab: readonly bigint[], stab: readonly bigint[], a: bigint, b: bigint, c: bigint, d: bigint): [bigint, bigint, bigint, bigint] {
    if ((off >= n)) {
      return [a, b, c, d];
    } else {
      const r = md5Rounds(padded, off, ktab, stab, 0n, a, b, c, d);
      const na = u32Plus(a, al_at(r, 0n));
      const nb = u32Plus(b, al_at(r, 1n));
      const nc = u32Plus(c, al_at(r, 2n));
      const nd = u32Plus(d, al_at(r, 3n));
      return md5Blocks(padded, n, al_wrap((off + 64n)), ktab, stab, na, nb, nc, nd);
    }
  }

  /** Convert a 4-bit nibble (0..15) to its lowercase ASCII hex character. */
  // local
  function hexNibble(v: bigint): string {
    return bytesByte(((v < 10n) ? al_wrap((48n + v)) : al_wrap((87n + v))));
  }

  /** Convert a byte string to lowercase hexadecimal. */
  // local
  function bytesToHexLoop(s: string, n: bigint, i: bigint, acc: readonly string[]): string {
    if ((i === n)) {
      return bytesConcat(reverse(acc));
    } else {
      const b = al_at(s, i);
      return bytesToHexLoop(s, n, al_wrap((i + 1n)), cons(hexNibble((b & 15n)), cons(hexNibble((b >> 4n)), acc)));
    }
  }

  /** Compute the lowercase 32-character RFC 1321 MD5 hex digest of msg. */
  export function pgMd5Hex(msg: string): string {
    const padded = md5Pad(msg);
    const st = md5Blocks(padded, al_len(padded), 0n, md5KTable(), md5STable(), 1732584193n, 4023233417n, 2562383102n, 271733878n);
    const raw = bytesConcat([bytesU32(al_at(st, 0n)), bytesU32(al_at(st, 1n)), bytesU32(al_at(st, 2n)), bytesU32(al_at(st, 3n))]);
    return bytesToHexLoop(raw, 16n, 0n, null);
  }

  /** Compute the PostgreSQL MD5 authentication password string: "md5" + md5(md5(pw + user) + salt). */
  export function pgMd5Password(user: string, password: string, salt: string): string {
    const inner = pgMd5Hex((password + user));
    return ("md5" + pgMd5Hex((inner + salt)));
  }

  /** Return t iff s contains a NUL byte (which would truncate or inject C-string wire fields). */
  // local
  function hasNul(s: string): boolean {
    return al_bool((bytesFindByte(s, 0n, 0n) >= 0n));
  }

  /** Return t iff v fits a signed 16-bit wire field. */
  // local
  function i16P(v: bigint): boolean {
    return (al_bool((v >= -32768n)) && al_bool((v <= 32767n)));
  }

  /** Return t iff v fits a signed 32-bit wire field. */
  // local
  function i32P(v: bigint): boolean {
    return (al_bool((v >= -2147483648n)) && al_bool((v <= 2147483647n)));
  }

  /** Return t iff v fits an unsigned 32-bit wire field (PostgreSQL OIDs). */
  // local
  function u32P(v: bigint): boolean {
    return (al_bool((v >= 0n)) && al_bool((v <= 4294967295n)));
  }

  /** Validate extra startup parameters: reject empty keys, NUL bytes, and keys overriding user/database. */
  // local
  function extraStartupParamsOkP(ps: readonly [string, string][], hasDb: boolean): boolean {
    if ((ps === null)) {
      return true;
    } else {
      const k = head(ps)[0];
      const v = head(ps)[1];
      if (((al_len(k) === 0n) || al_truthy(hasNul(k)) || al_truthy(hasNul(v)))) {
        return null;
      } else if (al_equal(k, "user")) {
        return null;
      } else if ((al_truthy(hasDb) && al_equal(k, "database"))) {
        return null;
      } else {
        return extraStartupParamsOkP(tail(ps), hasDb);
      }
    }
  }

  /** Compute exact wire size of startup parameters, stopping early once acc exceeds limit. */
  // local
  function startupParamsSize(ps: readonly [string, string][], acc: bigint, limit: bigint): bigint {
    if ((acc > limit)) {
      return acc;
    } else if ((ps === null)) {
      return acc;
    } else {
      const kv = head(ps);
      const klen = al_len(kv[0]);
      const vlen = al_len(kv[1]);
      if (((klen > limit) || (vlen > limit))) {
        return al_wrap((limit + 1n));
      } else {
        return startupParamsSize(tail(ps), al_wrap((al_wrap((al_wrap((acc + klen)) + vlen)) + 2n)), limit);
      }
    }
  }

  /** Encode a list of (key . val) startup parameter pairs as NUL-terminated C-strings. */
  // local
  function encodeStartupParams(ps: readonly [string, string][], acc: readonly string[]): string {
    if ((ps === null)) {
      return bytesConcat(reverse(acc));
    } else {
      const kv = head(ps);
      return encodeStartupParams(tail(ps), cons(bytesByte(0n), cons(kv[1], cons(bytesByte(0n), cons(kv[0], acc)))));
    }
  }

  /**
   * Encode a PostgreSQL v3.0 StartupMessage frame (int32 len + int32 version + params + NUL), failing
   * closed on an empty user, NUL bytes, empty/override parameter keys, or frames above PG-MAX-STARTUP-LEN.
   */
  export function pgEncodeStartup(user: string, database: string, params: readonly [string, string][]): Result<string, string> {
    const hasDb = al_bool((al_len(database) > 0n));
    if ((al_len(user) === 0n)) {
      return err("protocol: empty Postgres user");
    } else if ((al_truthy(hasNul(user)) || al_truthy(hasNul(database)))) {
      return err("protocol: NUL byte in Postgres user or database");
    } else if ((!(al_truthy(extraStartupParamsOkP(params, hasDb))))) {
      return err("protocol: invalid, NUL, or reserved key in Postgres startup parameters");
    } else {
      const base = cons(cons("user", user), (al_truthy(hasDb) ? cons(cons("database", database), params) : params));
      const total = startupParamsSize(base, 9n, 10000n);
      if ((total > 10000n)) {
        return err("limit: Postgres StartupMessage exceeds 10000 bytes");
      } else {
        const pbytes = (encodeStartupParams(base, null) + bytesByte(0n));
        return ok(bytesConcat([encodeI32Be(total), encodeI32Be(196608n), pbytes]));
      }
    }
  }

  /**
   * Encode a typed PostgreSQL message: tag(1) + int32(4 + len(body)) + body, failing closed when the
   * frame would exceed PG-MAX-MSG-LEN (so the 32-bit length can never wrap).
   */
  // local
  function encodeTaggedMsg(tag: bigint, body: string): Result<string, string> {
    const blen = al_len(body);
    if ((blen > 16777212n)) {
      return err("limit: Postgres message body exceeds 16 MiB");
    } else {
      return ok((encodeMsgHdr(tag, al_wrap((4n + blen))) + body));
    }
  }

  /** Encode a tagged message whose body is one NUL-terminated C-string in a single copy, rejecting embedded NULs. */
  // local
  function encodeCstrMsg(tag: bigint, s: string, what: string): Result<string, string> {
    const slen = al_len(s);
    if (al_truthy(hasNul(s))) {
      return err(("protocol: NUL byte in Postgres " + what));
    } else if ((slen > 16777211n)) {
      return err("limit: Postgres message body exceeds 16 MiB");
    } else {
      return ok((encodeMsgHdr(tag, al_wrap((5n + slen))) + s + bytesByte(0n)));
    }
  }

  /** Encode a PostgreSQL PasswordMessage ('p') with NUL-terminated secret. */
  export function pgEncodePassword(secret: string): Result<string, string> {
    return encodeCstrMsg(112n, secret, "password");
  }

  /** Encode a PostgreSQL simple Query ('Q') message with NUL-terminated SQL string. */
  export function pgEncodeQuery(sql: string): Result<string, string> {
    return encodeCstrMsg(81n, sql, "simple-query SQL");
  }

  /** Encode a PostgreSQL Terminate ('X') message. */
  export function pgEncodeTerminate(): string {
    return encodeMsgHdr(88n, 4n);
  }

  /** Encode a frontend CopyFail ('f') message refusing a server CopyIn/CopyBoth request. */
  export function pgEncodeCopyFail(reason: string): Result<string, string> {
    return encodeCstrMsg(102n, reason, "CopyFail reason");
  }

  /** Encode a backend AuthenticationOk ('R', code=0) message. */
  export function pgEncodeAuthOk(): string {
    return (encodeMsgHdr(82n, 8n) + bytesU32(0n));
  }

  /** Encode a backend AuthenticationCleartextPassword ('R', code=3) message. */
  export function pgEncodeAuthCleartext(): string {
    return (encodeMsgHdr(82n, 8n) + encodeI32Be(3n));
  }

  /** Encode a backend AuthenticationMD5Password ('R', code=5) message; salt must be exactly 4 bytes. */
  export function pgEncodeAuthMd5(salt: string): Result<string, string> {
    if ((!(al_len(salt) === 4n))) {
      return err("protocol: AuthenticationMD5Password salt must be 4 bytes");
    } else {
      return ok((encodeMsgHdr(82n, 12n) + encodeI32Be(5n) + salt));
    }
  }

  /** Encode a backend ParameterStatus ('S') message, rejecting NULs in name or value. */
  export function pgEncodeParamStatus(name: string, val: string): Result<string, string> {
    const blen = al_wrap((al_wrap((al_len(name) + al_len(val))) + 2n));
    if ((al_truthy(hasNul(name)) || al_truthy(hasNul(val)))) {
      return err("protocol: NUL byte in Postgres ParameterStatus");
    } else if ((blen > 16777212n)) {
      return err("limit: Postgres message body exceeds 16 MiB");
    } else {
      return ok((encodeMsgHdr(83n, al_wrap((4n + blen))) + name + bytesByte(0n) + val + bytesByte(0n)));
    }
  }

  /** Encode a backend BackendKeyData ('K') message; pid and secret must fit signed 32 bits. */
  export function pgEncodeBackendKey(pid: bigint, secret: bigint): Result<string, string> {
    if ((al_truthy(i32P(pid)) && al_truthy(i32P(secret)))) {
      return ok((encodeMsgHdr(75n, 12n) + encodeI32Be(pid) + encodeI32Be(secret)));
    } else {
      return err("protocol: BackendKeyData pid/secret outside signed 32-bit range");
    }
  }

  /** Encode a backend ReadyForQuery ('Z') message; status must be 73 ('I'), 84 ('T'), or 69 ('E'). */
  export function pgEncodeReady(status: bigint): Result<string, string> {
    if (((status === 73n) || (status === 84n) || (status === 69n))) {
      return ok(al_sub((bytesU64((90n | (al_wrap((5n << 32n)) | al_wrap((status << 40n)))))), 0n, 6n));
    } else {
      return err("protocol: ReadyForQuery status must be I, T, or E");
    }
  }

  /** Validate all column descriptors and compute total RowDescription body bytes (-1 on invalid column, -2 on > 4096 cols). */
  // local
  function colDescsMeasure(cols: readonly PgColDesc[], cnt: bigint, blen: bigint): [bigint, bigint] {
    if ((cnt > 4096n)) {
      return cons(-2n, 0n);
    } else if ((cols === null)) {
      return cons(cnt, blen);
    } else {
      const c = head(cols);
      if (((!al_truthy(hasNul(pgcoldescName(c)))) &&
        al_truthy(u32P(pgcoldescTableOid(c))) &&
        al_truthy(i16P(pgcoldescAttrNum(c))) &&
        al_truthy(u32P(pgcoldescTypeOid(c))) &&
        al_truthy(i16P(pgcoldescTypeSize(c))) &&
        al_truthy(i32P(pgcoldescTypeMod(c))) &&
        al_truthy(i16P(pgcoldescFmtCode(c))))) {
        const nlen = al_len(pgcoldescName(c));
        return colDescsMeasure(tail(cols), al_wrap((cnt + 1n)), (
          ((blen > 16777212n) || (nlen > 16777212n))
            ? 16777213n
            : al_wrap((blen + al_wrap((nlen + 19n))))
        ));
      } else {
        return cons(-1n, 0n);
      }
    }
  }

  /** Push all PgColDesc wire chunks onto reversed list acc for a single-pass bytes-concat. */
  // local
  function pushColDescs(cols: readonly PgColDesc[], acc: readonly string[]): readonly string[] {
    if ((cols === null)) {
      return acc;
    } else {
      const c = head(cols);
      const toid = pgcoldescTableOid(c);
      const anum = pgcoldescAttrNum(c);
      const tyoid = pgcoldescTypeOid(c);
      const tsize = pgcoldescTypeSize(c);
      const tmod = pgcoldescTypeMod(c);
      const fcode = pgcoldescFmtCode(c);
      const nulB = bytesByte(0n);
      return pushColDescs(tail(cols), cons(
        encodeI16Be(fcode),
        cons(
          encodeI32Be(tmod),
          cons(
            encodeI16Be(tsize),
            cons(
              encodeI32Be(tyoid),
              cons(encodeI16Be(anum), cons(encodeI32Be(toid), cons(nulB, cons(pgcoldescName(c), acc))))
            )
          )
        )
      ));
    }
  }

  /** Encode a backend RowDescription ('T') message with at most PG-MAX-COLS validated columns in one copy. */
  export function pgEncodeRowDesc(cols: readonly PgColDesc[]): Result<string, string> {
    const m = colDescsMeasure(cols, 0n, 2n);
    const cnt = m[0];
    const blen = m[1];
    if ((cnt === -2n)) {
      return err("limit: RowDescription exceeds 4096 columns");
    } else if ((cnt === -1n)) {
      return err("protocol: invalid RowDescription column descriptor");
    } else if ((blen > 16777212n)) {
      return err("limit: Postgres message body exceeds 16 MiB");
    } else {
      return ok(bytesConcat(reverse(pushColDescs(cols, cons(encodeI16Be(cnt), [encodeMsgHdr(84n, al_wrap((4n + blen)))])))));
    }
  }

  /** Count DataRow fields and compute total body byte length in one pass. */
  // local
  function dataRowMeasure(fields: readonly (string | null)[], cnt: bigint, blen: bigint): [bigint, bigint] {
    if ((cnt > 4096n)) {
      return cons(-2n, 0n);
    } else if ((fields === null)) {
      return cons(cnt, blen);
    } else {
      const f = head(fields);
      const flen = ((f === null) ? 0n : al_len(f));
      return dataRowMeasure(tail(fields), al_wrap((cnt + 1n)), (
        ((blen > 16777212n) || (flen > 16777212n))
          ? 16777213n
          : al_wrap((blen + al_wrap((4n + flen))))
      ));
    }
  }

  /** Push all DataRow field chunks onto reversed list acc for a single-pass bytes-concat. */
  // local
  function pushRowFields(fields: readonly (string | null)[], acc: readonly string[]): readonly string[] {
    if ((fields === null)) {
      return acc;
    } else {
      const f = head(fields);
      if ((f === null)) {
        return pushRowFields(tail(fields), cons(bytesU32(4294967295n), acc));
      } else {
        return pushRowFields(tail(fields), cons(f, cons(encodeI32Be(al_len(f)), acc)));
      }
    }
  }

  /** Encode a backend DataRow ('D') message with at most PG-MAX-COLS fields in a single copy. */
  export function pgEncodeDataRow(fields: readonly (string | null)[]): Result<string, string> {
    const m = dataRowMeasure(fields, 0n, 2n);
    const cnt = m[0];
    const blen = m[1];
    if ((cnt === -2n)) {
      return err("limit: DataRow exceeds 4096 fields");
    } else if ((blen > 16777212n)) {
      return err("limit: Postgres message body exceeds 16 MiB");
    } else {
      return ok(bytesConcat(reverse(pushRowFields(fields, cons(encodeI16Be(cnt), [encodeMsgHdr(68n, al_wrap((4n + blen)))])))));
    }
  }

  /** Encode a backend CommandComplete ('C') message. */
  export function pgEncodeCmdComplete(tag: string): Result<string, string> {
    return encodeCstrMsg(67n, tag, "CommandComplete tag");
  }

  /** Return t iff every error field has a non-zero code byte and a NUL-free value. */
  // local
  function errFieldsOkP(fields: readonly [bigint, string][]): boolean {
    if ((fields === null)) {
      return true;
    } else if (((head(fields)[0] < 1n) || (head(fields)[0] > 255n) || al_truthy(hasNul(head(fields)[1])))) {
      return null;
    } else {
      return errFieldsOkP(tail(fields));
    }
  }

  /** Compute exact ErrorResponse body byte length, stopping early once acc exceeds limit. */
  // local
  function errFieldsBodySize(fields: readonly [bigint, string][], acc: bigint, limit: bigint): bigint {
    if ((acc > limit)) {
      return acc;
    } else if ((fields === null)) {
      return acc;
    } else {
      const vlen = al_len(head(fields)[1]);
      if ((vlen > limit)) {
        return al_wrap((limit + 1n));
      } else {
        return errFieldsBodySize(tail(fields), al_wrap((al_wrap((acc + 2n)) + vlen)), limit);
      }
    }
  }

  /** Encode error/notice field pairs followed by a terminating NUL byte. */
  // local
  function encodeErrFields(fields: readonly [bigint, string][], acc: readonly string[]): string {
    if ((fields === null)) {
      return bytesConcat(reverse(cons(bytesByte(0n), acc)));
    } else {
      const kv = head(fields);
      return encodeErrFields(tail(fields), cons(bytesByte(0n), cons(kv[1], cons(bytesByte(kv[0]), acc))));
    }
  }

  /** Encode a backend ErrorResponse ('E') message from at most PG-MAX-ERR-FIELDS (code . text) pairs. */
  export function pgEncodeError(fields: readonly [bigint, string][]): Result<string, string> {
    if ((al_len(fields) > 256n)) {
      return err("limit: ErrorResponse exceeds 256 fields");
    } else if ((!al_truthy(errFieldsOkP(fields)))) {
      return err("protocol: invalid ErrorResponse field code or NUL in text");
    } else if ((errFieldsBodySize(fields, 1n, 16777212n) > 16777212n)) {
      return err("limit: Postgres message body exceeds 16 MiB");
    } else {
      return encodeTaggedMsg(69n, encodeErrFields(fields, null));
    }
  }

  /** Unwrap Result bindings sequentially, short-circuiting immediately on Err. */
  // macro
  export function letOk(bnds: unknown, ...body: readonly unknown[]): unknown {
    const go = ((self, bs) => {
      if ((bs === null)) {
        if ((tail(body) === null)) {
          return head(body);
        } else {
          return cons(sym("progn"), body);
        }
      } else {
        const v = head(head(bs));
        const expr = head(tail(head(bs)));
        return [
          sym("match"),
          expr,
          [[sym("err"), sym("__e")], [sym("err"), sym("__e")]],
          [[sym("ok"), v], self(self, tail(bs))]
        ];
      }
    });
    return go(go, bnds);
  }

  /** Decode a 2-byte-counted Postgres table payload (RowDescription or DataRow) with 0..4096 bounds. */
  // macro
  export function decodePgCounted(blen: unknown, buf: unknown, bstart: unknown, bend: unknown, label: unknown, decFn: unknown, ctor: unknown): unknown {
    return [
      sym("if"),
      [sym("fx<"), blen, 2n],
      [sym("err"), ("protocol: truncated " + label + " header")],
      [
        sym("let"),
        [[sym("ncols"), [sym("decode-i16-be"), buf, bstart]]],
        [
          sym("if"),
          [sym("or"), [sym("fx<"), sym("ncols"), 0n], [sym("fx>"), sym("ncols"), 4096n]],
          [sym("err"), ("limit: " + label + " column count out of bounds")],
          [
            sym("let-ok"),
            [[sym("items"), [decFn, buf, [sym("fx+"), bstart, 2n], bend, sym("ncols"), null]]],
            [sym("ok"), [ctor, sym("items")]]
          ]
        ]
      ]
    ];
  }

  /**
   * Emit a synchronous connection-actor RPC: fast-fail if dead, drain stale replies, send req, await matching ref
   * via sliced liveness probing (zero leaked monitors) so a mid-RPC actor exit unblocks within 25 ms.
   */
  // macro
  export function pgConnRpc(conn: unknown, reqCtor: unknown, reqArgs: unknown, awaitFn: unknown, deadVal: unknown, timeoutVal: unknown): unknown {
    return [
      sym("let"),
      [[sym("actor"), [sym("pgconn-actor"), conn]]],
      [
        sym("if"),
        [sym("not"), [sym("__acr_rt_pid_alive"), sym("actor")]],
        deadVal,
        [
          sym("progn"),
          [sym("drain-pg-replies")],
          [
            sym("let"),
            [[sym("ref"), [sym("fresh-ref")]], [sym("wait"), [sym("reply-wait-ms"), conn]]],
            [sym("send"), sym("actor"), cons(reqCtor, cons([sym("self")], cons(sym("ref"), reqArgs)))],
            [awaitFn, sym("actor"), sym("ref"), 25n, sym("wait"), deadVal, timeoutVal]
          ]
        ]
      ]
    ];
  }

  /** Read a NUL-terminated C-string starting at pos within [pos, end), returning (Ok (cons str next-pos)). */
  // local
  function readCstr(buf: string, pos: bigint, end: bigint): Result<[string, bigint], string> {
    if ((pos >= end)) {
      return err("protocol: missing NUL terminator in Postgres string");
    } else {
      const nul = bytesFindByte(buf, pos, 0n);
      if (((nul < 0n) || (nul >= end))) {
        return err("protocol: unterminated C-string in Postgres message");
      } else {
        return ok(cons(al_sub(buf, pos, nul), al_wrap((nul + 1n))));
      }
    }
  }

  /** Decode rem column descriptors from a RowDescription body that must end exactly at end. */
  // local
  function decodeRowDescCols(buf: string, pos: bigint, end: bigint, rem: bigint, acc: readonly PgColDesc[]): Result<readonly PgColDesc[], string> {
    if ((rem === 0n)) {
      if ((pos === end)) {
        return ok(reverse(acc));
      } else {
        return err("protocol: trailing bytes in RowDescription");
      }
    } else if ((pos >= end)) {
      return err("protocol: missing NUL terminator in Postgres string");
    } else {
      const nul = bytesFindByte(buf, pos, 0n);
      if (((nul < 0n) || (nul >= end))) {
        return err("protocol: unterminated C-string in Postgres message");
      } else {
        const p = al_wrap((nul + 1n));
        if ((al_wrap((p + 18n)) > end)) {
          return err("protocol: truncated RowDescription column metadata");
        } else {
          const col = makePgcoldesc(
            al_sub(buf, pos, nul),
            decodeU32Be(buf, p),
            decodeI16Be(buf, al_wrap((p + 4n))),
            decodeU32Be(buf, al_wrap((p + 6n))),
            decodeI16Be(buf, al_wrap((p + 10n))),
            decodeI32Be(buf, al_wrap((p + 12n))),
            decodeI16Be(buf, al_wrap((p + 16n)))
          );
          return decodeRowDescCols(buf, al_wrap((p + 18n)), end, al_wrap((rem - 1n)), cons(col, acc));
        }
      }
    }
  }

  /** Decode rem column values from a DataRow body that must end exactly at end. */
  // local
  function decodeDataRowFields(buf: string, pos: bigint, end: bigint, rem: bigint, acc: readonly (string | null)[]): Result<readonly (string | null)[], string> {
    if ((rem === 0n)) {
      if ((pos === end)) {
        return ok(reverse(acc));
      } else {
        return err("protocol: trailing bytes in DataRow");
      }
    } else if ((al_wrap((pos + 4n)) > end)) {
      return err("protocol: truncated DataRow column length");
    } else {
      const flen = decodeI32Be(buf, pos);
      const vstart = al_wrap((pos + 4n));
      if ((flen === -1n)) {
        return decodeDataRowFields(buf, vstart, end, al_wrap((rem - 1n)), cons(null, acc));
      } else if ((flen < -1n)) {
        return err("protocol: invalid negative DataRow field length");
      } else if ((flen > al_wrap((end - vstart)))) {
        return err("protocol: DataRow field length exceeds message body");
      } else {
        return decodeDataRowFields(buf, al_wrap((vstart + flen)), end, al_wrap((rem - 1n)), cons(al_sub(buf, vstart, al_wrap((vstart + flen))), acc));
      }
    }
  }

  /** Decode at most PG-MAX-ERR-FIELDS (code . text) pairs from an ErrorResponse or NoticeResponse body. */
  // local
  function decodeErrFields(buf: string, pos: bigint, end: bigint, count: bigint, acc: readonly [bigint, string][]): Result<readonly [bigint, string][], string> {
    if ((pos >= end)) {
      return err("protocol: ErrorResponse missing terminating NUL byte");
    } else {
      const code = al_at(buf, pos);
      if ((code === 0n)) {
        if ((al_wrap((pos + 1n)) === end)) {
          return ok(reverse(acc));
        } else {
          return err("protocol: trailing bytes in ErrorResponse");
        }
      } else if ((count >= 256n)) {
        return err("limit: ErrorResponse exceeds 256 fields");
      } else {
        return letOk((sp(readCstr(buf, al_wrap((pos + 1n)), end)))(), decodeErrFields(buf, tail(sp), end, al_wrap((count + 1n)), cons(cons(code, head(sp)), acc)));
      }
    }
  }

  /**
   * Decode a framed backend message body given its tag byte and body bounds [bstart, bend), requiring
   * every known message to consume its body exactly.
   */
  // local
  function decodePgBody(tag: bigint, buf: string, bstart: bigint, bend: bigint): Result<PgMsg, string> {
    const blen = al_wrap((bend - bstart));
    if ((tag === 82n)) {
      if ((blen < 4n)) {
        return err("protocol: truncated Authentication message");
      } else {
        const code = decodeI32Be(buf, bstart);
        if ((code === 0n)) {
          if ((blen === 4n)) {
            return ok(PgAuthOk());
          } else {
            return err("protocol: AuthenticationOk must be 4 bytes");
          }
        } else if ((code === 3n)) {
          if ((blen === 4n)) {
            return ok(PgAuthCleartext());
          } else {
            return err("protocol: AuthenticationCleartextPassword must be 4 bytes");
          }
        } else if ((code === 5n)) {
          if ((!(blen === 8n))) {
            return err("protocol: AuthenticationMD5Password requires 4-byte salt");
          } else {
            return ok(PgAuthMD5(al_sub(buf, al_wrap((bstart + 4n)), bend)));
          }
        } else {
          return ok(PgAuthUnsupported(code));
        }
      }
    } else if ((tag === 83n)) {
      return letOk((np(readCstr(buf, bstart, bend)))(vp(readCstr(buf, tail(np), bend))), (
        (tail(vp) === bend)
          ? ok(PgParamStatus(head(np), head(vp)))
          : err("protocol: trailing bytes in ParameterStatus")
      ));
    } else if ((tag === 75n)) {
      if ((!(blen === 8n))) {
        return err("protocol: BackendKeyData must be 8 bytes");
      } else {
        return ok(PgBackendKey(decodeI32Be(buf, bstart), decodeI32Be(buf, al_wrap((bstart + 4n)))));
      }
    } else if ((tag === 90n)) {
      if ((!(blen === 1n))) {
        return err("protocol: ReadyForQuery must be 1 byte");
      } else {
        const st = al_at(buf, bstart);
        if (((st === 73n) || (st === 84n) || (st === 69n))) {
          return ok(PgReadyForQuery(st));
        } else {
          return err("protocol: invalid ReadyForQuery transaction status");
        }
      }
    } else if ((tag === 84n)) {
      return decodePgCounted(blen, buf, bstart, bend, "RowDescription", decodeRowDescCols, pgrowdesc);
    } else if ((tag === 68n)) {
      return decodePgCounted(blen, buf, bstart, bend, "DataRow", decodeDataRowFields, pgdatarow);
    } else if ((tag === 67n)) {
      if ((bstart >= bend)) {
        return err("protocol: missing NUL terminator in Postgres string");
      } else {
        const nul = bytesFindByte(buf, bstart, 0n);
        if (((nul < 0n) || (nul >= bend))) {
          return err("protocol: unterminated C-string in Postgres message");
        } else if ((al_wrap((nul + 1n)) === bend)) {
          return ok(PgCmdComplete(al_sub(buf, bstart, nul)));
        } else {
          return err("protocol: trailing bytes in CommandComplete");
        }
      }
    } else if ((tag === 73n)) {
      if ((blen === 0n)) {
        return ok(PgEmptyQuery());
      } else {
        return err("protocol: EmptyQueryResponse must be empty");
      }
    } else if ((tag === 69n)) {
      return letOk((fs(decodeErrFields(buf, bstart, bend, 0n, null)))(), ok(PgErrorResp(fs)));
    } else if ((tag === 78n)) {
      return letOk((fs(decodeErrFields(buf, bstart, bend, 0n, null)))(), ok(PgNoticeResp(fs)));
    } else {
      return ok(PgUnknown(tag, al_sub(buf, bstart, bend)));
    }
  }

  /**
   * Decode one PostgreSQL backend wire frame starting at pos, enforcing the 16 MiB message bound.
   * Bounds are written as `pos > n - k` so an extreme pos can never wrap the 61-bit fixnum sum.
   */
  export function pgDecodeMsgAt(buf: string, pos: bigint): Result<[PgMsg, bigint], string> {
    const n = al_len(buf);
    if ((pos < 0n)) {
      return err("protocol: negative decode offset");
    } else if ((pos > al_wrap((n - 5n)))) {
      return err("incomplete: awaiting 5-byte Postgres header");
    } else {
      const tag = al_at(buf, pos);
      const mlen = decodeI32Be(buf, al_wrap((pos + 1n)));
      if ((mlen < 4n)) {
        return err("limit: Postgres message length < 4");
      } else if ((mlen > 16777216n)) {
        return err("limit: Postgres message length exceeds 16 MiB");
      } else if ((mlen > al_wrap((n - al_wrap((pos + 1n)))))) {
        return err("incomplete: awaiting Postgres message payload");
      } else {
        const bstart = al_wrap((pos + 5n));
        const bend = al_wrap((al_wrap((pos + 1n)) + mlen));
        return letOk((msg(decodePgBody(tag, buf, bstart, bend)))(), ok(cons(msg, bend)));
      }
    }
  }

  /** Decode a single PostgreSQL backend wire message starting at offset 0. */
  export function pgDecodeMsg(buf: string): Result<PgMsg, string> {
    return letOk((p(pgDecodeMsgAt(buf, 0n)))(), ok(head(p)));
  }

  /** Find the first field value matching byte code in an ErrorResponse field list. */
  // local
  function findErrField(fields: readonly [bigint, string][], code: bigint): string | null {
    if ((fields === null)) {
      return null;
    } else {
      const kv = head(fields);
      if ((kv[0] === code)) {
        return kv[1];
      } else {
        return findErrField(tail(fields), code);
      }
    }
  }

  /**
   * Format a PostgreSQL ErrorResponse field list into a human-readable diagnostic string, falling back
   * to the non-localized 'V' severity field when localized 'S' is absent.
   */
  export function pgErrorMessage(fields: readonly [bigint, string][]): string {
    const sevS = findErrField(fields, 83n);
    const sev = ((sevS === null) ? findErrField(fields, 86n) : sevS);
    const sqlstate = findErrField(fields, 67n);
    const msg = findErrField(fields, 77n);
    return (((sev === null) ? "ERROR" : sev) + ((sqlstate === null) ? "" : (" [" + sqlstate + "]")) + ": " + ((msg === null) ? "unknown Postgres error" : msg));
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

  /** Process-wide unique correlation ref via acr-make-ref (falling back to monotonic clock on stock runtime). */
  // local
  /** @caps (!io !actors) */
  function freshRef(): bigint {
    const r = ref.acrMakeRef();
    if ((r === null)) {
      return sysTimeNs();
    } else {
      return r;
    }
  }

  /** Return t iff err starts with "incomplete:" (indicating more socket bytes are needed). */
  // local
  function errIncompleteP(err: string): boolean {
    return stringEqAt(err, 0n, "incomplete:");
  }

  /** Monotonic deadline in nanoseconds timeout-ms from now. */
  // local
  /** @caps !io */
  function deadlineAfter(timeoutMs: bigint): bigint {
    return al_wrap((sysTimeNs() + al_wrap((timeoutMs * 1000000n))));
  }

  /** Milliseconds left before deadline (rounded up), or 0 once it has passed. */
  // local
  /** @caps !io */
  function remainingMs(deadline: bigint): bigint {
    const left = al_wrap((deadline - sysTimeNs()));
    if ((left <= 0n)) {
      return 0n;
    } else {
      return al_wrap((al_wrap(al_div(left, 1000000n)) + 1n));
    }
  }

  /** Write all bytes of data to fd before deadline. */
  // local
  /** @caps !io */
  function tcpWriteAll(fd: bigint, data: string, deadline: bigint): boolean {
    const tmo = remainingMs(deadline);
    if ((tmo <= 0n)) {
      return null;
    } else {
      const w = net.acrTcpWriteOpt(fd, data, tmo);
      return (al_bool((!(w === null))) && al_bool((w === al_len(data))));
    }
  }

  /** Encode a fallible frontend message and write it before deadline, returning nil on any failure. */
  // local
  /** @caps !io */
  function writeMsg(fd: bigint, msg: Result<string, string>, deadline: bigint): boolean {
    const __xar_m = msg;
    if (false) {
      return null;
    }
    if (false) {
      return tcpWriteAll(fd, wire, deadline);
    }
    return null;
  }

  /** Join a newest-first chunk list into one buffer with a single copy. */
  // local
  function joinChunks(chunks: readonly string[]): string {
    if ((tail(chunks) === null)) {
      return head(chunks);
    } else {
      return bytesConcat(reverse(chunks));
    }
  }

  /**
   * Total bytes buf must reach before its leading frame can decode: the 5-byte header, then the exact
   * frame size the header declares.
   */
  // local
  function pgNeed(buf: string): bigint {
    const n = al_len(buf);
    if ((n < 5n)) {
      return 5n;
    } else {
      const mlen = decodeI32Be(buf, 1n);
      if (((mlen < 4n) || (mlen > 16777216n))) {
        return al_wrap((n + 1n));
      } else {
        return al_wrap((1n + mlen));
      }
    }
  }

  /** Accumulate socket chunks without re-copying until total reaches need, then join once and decode. */
  // local
  /** @caps !io */
  function pgFill(fd: bigint, chunks: readonly string[], total: bigint, need: bigint, deadline: bigint): Result<[PgMsg, [string, bigint]], string> {
    if ((total >= need)) {
      return readOnePgMsg(fd, cons(joinChunks(chunks), 0n), deadline);
    } else {
      const tmo = remainingMs(deadline);
      if ((tmo <= 0n)) {
        return err("io: Postgres request deadline exceeded");
      } else {
        const chunk = net.acrTcpReadOpt(fd, 65536n, tmo);
        if ((chunk === null)) {
          return err("io: TCP read timeout or error");
        } else if ((al_len(chunk) === 0n)) {
          return err("io: unexpected EOF from Postgres server");
        } else {
          return pgFill(fd, cons(chunk, chunks), al_wrap((total + al_len(chunk))), need, deadline);
        }
      }
    }
  }

  /**
   * Read one complete PostgreSQL backend message at cursor cur (buffer . offset). Buffered messages
   * decode in place without copying; otherwise the unread tail is compacted once and more is read.
   */
  // local
  /** @caps !io */
  function readOnePgMsg(fd: bigint, cur: [string, bigint], deadline: bigint): Result<[PgMsg, [string, bigint]], string> {
    const buf = cur[0];
    const pos = cur[1];
    const __xar_m = pgDecodeMsgAt(buf, pos);
    if (false) {
      return ok(cons(head(p), cons(buf, tail(p))));
    }
    if (false) {
      if (al_truthy(errIncompleteP(e))) {
        const rest = ((pos === 0n) ? buf : al_sub(buf, pos, al_len(buf)));
        return pgFill(fd, [rest], al_len(rest), pgNeed(rest), deadline);
      } else {
        return err(e);
      }
    }
    return null;
  }

  /** Compact a cursor to its unread tail, copying at most once per request. */
  // local
  function curRest(cur: [string, bigint]): string {
    const buf = cur[0];
    const pos = cur[1];
    if ((pos === 0n)) {
      return buf;
    } else if ((pos >= al_len(buf))) {
      return "";
    } else {
      return al_sub(buf, pos, al_len(buf));
    }
  }

  /**
   * Drive the PostgreSQL v3.0 startup and authentication loop until ReadyForQuery. auth-st is 0 before
   * any challenge, 1 after answering the single permitted challenge, and 2 after AuthenticationOk;
   * ReadyForQuery, ParameterStatus, and BackendKeyData are accepted only once authenticated, and the
   * loop fails closed after PG-MAX-STARTUP-MSGS messages.
   */
  // local
  /** @caps !io */
  function pgStartupLoop(fd: bigint, cur: [string, bigint], user: string, password: string, deadline: bigint, bpid: bigint, bsec: bigint, params: readonly [string, string][], steps: bigint, authSt: bigint): Result<PgStartupState, string> {
    const __xar_m = (
    (steps >= 4096n)
      ? err("limit: Postgres startup exceeded 4096 messages")
      : readOnePgMsg(fd, cur, deadline)
  );
    if (false) {
      return err(e);
    }
    if (false) {
      const msg = head(p);
      const nbuf = tail(p);
      const next = al_wrap((steps + 1n));
      const __xar_m_2 = msg;
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2._tag === "PgAuthOk")) {
        if ((authSt === 2n)) {
          return err("protocol: duplicate AuthenticationOk");
        } else {
          return pgStartupLoop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, 2n);
        }
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2._tag === "PgAuthCleartext")) {
        if ((!(authSt === 0n))) {
          return err("auth: repeated or post-authentication challenge rejected");
        } else if ((!(al_truthy(writeMsg(fd, pgEncodePassword(password), deadline))))) {
          return err("io: failed sending cleartext PasswordMessage");
        } else {
          return pgStartupLoop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, 1n);
        }
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2._tag === "PgAuthMD5")) {
        const salt = __xar_m_2.salt;
        if ((!(authSt === 0n))) {
          return err("auth: repeated or post-authentication challenge rejected");
        } else if ((!(al_truthy(writeMsg(fd, pgEncodePassword(pgMd5Password(user, password, salt)), deadline))))) {
          return err("io: failed sending MD5 PasswordMessage");
        } else {
          return pgStartupLoop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, 1n);
        }
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2._tag === "PgAuthUnsupported")) {
        const code = __xar_m_2.code;
        return err(("auth: unsupported Postgres auth method " + al_str(code)));
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2._tag === "PgParamStatus")) {
        const k = __xar_m_2.name;
        const v = __xar_m_2.val;
        if ((authSt === 2n)) {
          return pgStartupLoop(fd, nbuf, user, password, deadline, bpid, bsec, cons(cons(k, v), params), next, authSt);
        } else {
          return err("protocol: ParameterStatus before AuthenticationOk");
        }
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2._tag === "PgBackendKey")) {
        const pid = __xar_m_2.pid;
        const sec = __xar_m_2.secret;
        if ((authSt === 2n)) {
          return pgStartupLoop(fd, nbuf, user, password, deadline, pid, sec, params, next, authSt);
        } else {
          return err("protocol: BackendKeyData before AuthenticationOk");
        }
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2._tag === "PgErrorResp")) {
        const fs = __xar_m_2.fields;
        return err(pgErrorMessage(fs));
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2._tag === "PgNoticeResp")) {
        return pgStartupLoop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, authSt);
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2._tag === "PgReadyForQuery")) {
        if ((authSt === 2n)) {
          return ok(makePgstartupstate(bpid, bsec, reverse(params), curRest(nbuf)));
        } else {
          return err("auth: ReadyForQuery before AuthenticationOk");
        }
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2._tag === "PgUnknown")) {
        const utag = __xar_m_2.tag;
        if ((utag === 118n)) {
          return pgStartupLoop(fd, nbuf, user, password, deadline, bpid, bsec, params, next, authSt);
        } else {
          return err("protocol: unexpected backend message during Postgres startup");
        }
      }
      return err("protocol: unexpected backend message during Postgres startup");
    }
    return null;
  }

  /** Sum the payload bytes of one DataRow (SQL NULL counts as 0) plus 16 bytes per-field overhead. */
  // local
  function rowBytes(fs: readonly (string | null)[], acc: bigint): bigint {
    if ((fs === null)) {
      return acc;
    } else {
      const f = head(fs);
      return rowBytes(tail(fs), al_wrap((acc + al_wrap((16n + ((f === null) ? 0n : al_len(f)))))));
    }
  }

  /**
   * Collect RowDescription, DataRow*, CommandComplete, and ErrorResponse until ReadyForQuery.
   * Rows of a multi-statement query are concatenated (cols and tag come from the last statement).
   * Each DataRow must match the active RowDescription column count. Results are bounded by PG-MAX-ROWS,
   * PG-MAX-RESULT-BYTES, and PG-MAX-QUERY-MSGS. One CopyIn/CopyBoth request is refused with CopyFail;
   * CopyOut, stray CopyData/CopyDone, or repeated CopyIn fail closed.
   */
  // local
  /** @caps !io */
  function pgQueryLoop(fd: bigint, cur: [string, bigint], deadline: bigint, cols: readonly PgColDesc[], hasRd: boolean, ncols: bigint, rows: readonly (readonly (string | null)[])[], nrows: bigint, nbytes: bigint, tag: string, errMsg: string | null, steps: bigint, copyFailed: boolean): Result<[Result<PgQueryResult, string>, [string, bigint]], string> {
    const __xar_m = (
    (steps >= 65536n)
      ? err("limit: Postgres query exceeded 65536 non-DataRow messages")
      : readOnePgMsg(fd, cur, deadline)
  );
    if (false) {
      if ((errMsg === null)) {
        return err(e);
      } else {
        return err((errMsg + " (connection lost: " + e + ")"));
      }
    }
    if (false) {
      const msg = head(p);
      const nbuf = tail(p);
      const next = al_wrap((steps + 1n));
      const __xar_m_2 = msg;
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2._tag === "PgRowDesc")) {
        const cs = __xar_m_2.cols;
        return pgQueryLoop(fd, nbuf, deadline, cs, true, al_len(cs), rows, nrows, nbytes, tag, errMsg, next, copyFailed);
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2._tag === "PgDataRow")) {
        const fs = __xar_m_2.fields;
        const nb = rowBytes(fs, nbytes);
        if (((!al_truthy(hasRd)) || (!(al_len(fs) === ncols)))) {
          return err("protocol: DataRow column count does not match RowDescription");
        } else if ((nrows >= 100000n)) {
          return err("limit: Postgres query result exceeded 100000 rows");
        } else if ((nb > 67108864n)) {
          return err("limit: Postgres query result exceeded 64 MiB");
        } else {
          return pgQueryLoop(fd, nbuf, deadline, cols, hasRd, ncols, cons(fs, rows), al_wrap((nrows + 1n)), nb, tag, errMsg, steps, copyFailed);
        }
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2._tag === "PgCmdComplete")) {
        const ctag = __xar_m_2.tag;
        return pgQueryLoop(fd, nbuf, deadline, cols, null, 0n, rows, nrows, nbytes, ctag, errMsg, next, copyFailed);
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2._tag === "PgEmptyQuery")) {
        return pgQueryLoop(fd, nbuf, deadline, cols, null, 0n, rows, nrows, nbytes, "", errMsg, next, copyFailed);
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2._tag === "PgErrorResp")) {
        const fs = __xar_m_2.fields;
        const firstErr = ((errMsg === null) ? pgErrorMessage(fs) : errMsg);
        return pgQueryLoop(fd, nbuf, deadline, cols, null, 0n, rows, nrows, nbytes, tag, firstErr, next, copyFailed);
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2._tag === "PgReadyForQuery")) {
        if ((!(errMsg === null))) {
          return ok(cons(err(errMsg), nbuf));
        } else {
          return ok(cons(ok(makePgqueryresult(cols, reverse(rows), tag)), nbuf));
        }
      }
      if ((__xar_m_2 !== null && typeof __xar_m_2 === "object" && __xar_m_2._tag === "PgUnknown")) {
        const utag = __xar_m_2.tag;
        if (((utag === 71n) || (utag === 87n))) {
          if (al_truthy(copyFailed)) {
            return err("protocol: repeated CopyInResponse after CopyFail");
          } else if (al_truthy(writeMsg(fd, pgEncodeCopyFail("COPY is not supported by acr_pg"), deadline))) {
            return pgQueryLoop(fd, nbuf, deadline, cols, hasRd, ncols, rows, nrows, nbytes, tag, errMsg, next, true);
          } else {
            return err("io: failed sending CopyFail");
          }
        } else if ((utag === 72n)) {
          return err("protocol: COPY TO STDOUT (CopyOutResponse) is not supported by acr_pg");
        } else if (((utag === 100n) || (utag === 99n))) {
          return err("protocol: unexpected CopyData/CopyDone outside COPY");
        } else {
          return pgQueryLoop(fd, nbuf, deadline, cols, hasRd, ncols, rows, nrows, nbytes, tag, errMsg, next, copyFailed);
        }
      }
      return pgQueryLoop(fd, nbuf, deadline, cols, hasRd, ncols, rows, nrows, nbytes, tag, errMsg, next, copyFailed);
    }
    return null;
  }

  /**
   * Tail-recursive Wave-T9A connection actor serializing PostgreSQL queries and socket lifetime.
   * Each query runs against one monotonic deadline of timeout-ms covering its write and all reads.
   */
  // local
  /** @caps (!io !actors) */
  function pgConnLoop(fd: bigint, buf: string, timeoutMs: bigint, closed: boolean): string {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "PgReqQuery")) {
      const reply = __xar_msg.reply;
      const ref_2 = __xar_msg.ref;
      const sql = __xar_msg.sql;
      if (al_truthy(closed)) {
        send(reply, PgQueryReply(ref_2, err("io: Postgres connection closed")));
        return pgConnLoop(fd, buf, timeoutMs, true);
      } else {
        const __xar_m = pgEncodeQuery(sql);
        if (false) {
          send(reply, PgQueryReply(ref_2, err(e)));
          return pgConnLoop(fd, buf, timeoutMs, null);
        }
        if (false) {
          const deadline = deadlineAfter(timeoutMs);
          if ((!(al_truthy(tcpWriteAll(fd, wbytes, deadline))))) {
            net.acrTcpClose(fd);
            send(reply, PgQueryReply(ref_2, err("io: failed writing Query message")));
            return pgConnLoop(fd, "", timeoutMs, true);
          } else {
            const __xar_m_2 = pgQueryLoop(fd, cons(buf, 0n), deadline, null, null, 0n, null, 0n, 0n, "", null, 0n, null);
            if (false) {
              send(reply, PgQueryReply(ref_2, head(p)));
              return pgConnLoop(fd, curRest(tail(p)), timeoutMs, null);
            }
            if (false) {
              net.acrTcpClose(fd);
              send(reply, PgQueryReply(ref_2, err(e)));
              return pgConnLoop(fd, "", timeoutMs, true);
            }
            return null;
          }
        }
        return null;
      }
    }
    if ((__xar_msg !== null && typeof __xar_msg === "object" && __xar_msg.tag === "PgReqClose")) {
      const reply = __xar_msg.reply;
      const ref_2 = __xar_msg.ref;
      if ((!al_truthy(closed))) {
        tcpWriteAll(fd, pgEncodeTerminate(), deadlineAfter(timeoutMs));
        net.acrTcpClose(fd);
      }
      send(reply, PgCloseReply(ref_2, true));
      return sym("closed");
    }
    return null;
  }

  /** Return t iff res is an Err. */
  // local
  function isErrP(res: Result<string, string>): boolean {
    const __xar_m = res;
    if (false) {
      return true;
    }
    if (false) {
      return null;
    }
    return null;
  }

  /**
   * Connect to a PostgreSQL v3.0 server, complete authentication, and spawn a connection actor.
   * timeout-ms (1..PG-MAX-TIMEOUT-MS) bounds the whole handshake and later each query end to end.
   */
  /** @caps (!io !actors) */
  export function pgConnect(host: string, port: bigint, user: string, password: string, database: string, timeoutMs: bigint): Result<PgConn, string> {
    const startup = pgEncodeStartup(user, database, null);
    if (((timeoutMs < 1n) || (timeoutMs > 3600000n))) {
      return err("io: Postgres timeout-ms must be in 1..3600000");
    } else if (al_truthy(hasNul(password))) {
      return err("protocol: NUL byte in Postgres password");
    } else if (al_truthy(isErrP(startup))) {
      const __xar_m = startup;
      if (false) {
        return err(e);
      }
      if (false) {
        return err("protocol: invalid StartupMessage");
      }
      return null;
    } else {
      const deadline = deadlineAfter(timeoutMs);
      const fd = net.acrTcpConnectOpt(host, port, timeoutMs);
      if ((fd === null)) {
        return err("io: failed to connect to Postgres server");
      } else if ((!(al_truthy(writeMsg(fd, startup, deadline))))) {
        net.acrTcpClose(fd);
        return err("io: failed sending Postgres StartupMessage");
      } else {
        const __xar_m = pgStartupLoop(fd, cons("", 0n), user, password, deadline, 0n, 0n, null, 0n, 0n);
        if (false) {
          net.acrTcpClose(fd);
          return err(e);
        }
        if (false) {
          const actor = spawn(
            (() => {
              return pgConnLoop(fd, pgstartupstateBuf(st), timeoutMs, null);
            }),
            null
          );
          return ok(
            makePgconn(
              actor,
              pgstartupstatePid(st),
              pgstartupstateSecret(st),
              pgstartupstateParams(st),
              timeoutMs
            )
          );
        }
        return null;
      }
    }
  }

  /** Caller-side reply wait: the actor's own request deadline plus queueing and scheduling slack. */
  // local
  function replyWaitMs(conn: PgConn): bigint {
    return al_wrap((al_wrap((2n * pgconnTimeoutMs(conn))) + 1000n));
  }

  /** Discard stale connection replies left by earlier timed-out requests of this (synchronous) caller. */
  // local
  /** @caps !actors */
  function drainPgReplies(): boolean {
    const got = (() => {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PgQueryReply")) {
          return true;
        }
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PgCloseReply")) {
          return true;
        }
        return null;
      }
    })();
    if (al_truthy(got)) {
      return drainPgReplies();
    } else {
      return true;
    }
  }

  /**
   * Await PgQueryReply matching ref from actor up to rem ms, probing actor liveness on exponential slices
   * (25..250 ms) so a dead connection actor never hangs callers until 2 * timeout-ms + 1000.
   */
  // local
  /** @caps !actors */
  function awaitPgQuery(actor: Pid<PgConnMsg>, ref: bigint, slice: bigint, rem: bigint, deadVal: Result<PgQueryResult, string>, timeoutVal: Result<PgQueryResult, string>): Result<PgQueryResult, string> {
    const w = ((rem <= 0n) ? 0n : ((rem < slice) ? rem : slice));
    const got = (() => {
      const __xar_msg = recvTimeout(w); // recv-match
      if (__xar_msg === null) {
        return cons(null, timeoutVal);
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PgQueryReply")) {
          const r = __xar_m.ref;
          const val = __xar_m.res;
          if ((r === ref)) {
            return cons(true, val);
          }
        }
        return null;
      }
    })();
    if (al_truthy(head(got))) {
      return tail(got);
    } else if ((al_wrap((rem - w)) <= 0n)) {
      return timeoutVal;
    } else if (al_truthy(__acr_rt_pid_alive(actor))) {
      return awaitPgQuery(actor, ref, ((slice < 250n) ? al_wrap((slice * 2n)) : 250n), al_wrap((rem - w)), deadVal, timeoutVal);
    } else {
      const __xar_msg = recvTimeout(0n); // recv-match
      if (__xar_msg === null) {
        return deadVal;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PgQueryReply")) {
          const r = __xar_m.ref;
          const val = __xar_m.res;
          if ((r === ref)) {
            return val;
          }
        }
        return null;
      }
    }
  }

  /** Execute a simple SQL query on conn and return (Ok PgQueryResult) or (Err message). */
  /** @caps (!io !actors) */
  export function pgQuery(conn: PgConn, sql: string): Result<PgQueryResult, string> {
    if (al_truthy(hasNul(sql))) {
      return err("protocol: NUL byte in Postgres simple-query SQL");
    } else if ((al_len(sql) > 16777211n)) {
      return err("limit: Postgres message body exceeds 16 MiB");
    } else {
      return pgConnRpc(conn, pgreqquery, sql(), awaitPgQuery, err("io: Postgres connection closed"), err("io: pg-query actor reply timeout"));
    }
  }

  /**
   * Send PostgreSQL Terminate ('X'), close the TCP socket, stop the connection actor, and consume
   * its DOWN so subsequent operations observe the closed actor immediately with zero stale mail.
   */
  /** @caps (!io !actors) */
  export function pgClose(conn: PgConn): boolean {
    const actor = pgconnActor(conn);
    if ((!al_truthy(__acr_rt_pid_alive(actor)))) {
      return null;
    } else {
      drainPgReplies();
      const ref_2 = freshRef();
      const wait = replyWaitMs(conn);
      monitor(actor);
      send(actor, PgReqClose(self(), ref_2));
      const __xar_msg = recvTimeout(wait); // recv-match
      if (__xar_msg === null) {
        return null;
      } else {
        const __xar_m = __xar_msg[1];
        if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "PgCloseReply")) {
          const r = __xar_m.ref;
          const ok = __xar_m.ok;
          if ((r === ref_2)) {
            {
              const __xar_msg_2 = recvTimeout(2000n); // recv-match
              if (__xar_msg_2 === null) {
                null;
              } else {
                const __xar_m_2 = __xar_msg_2[1];
                if (((isPair(__xar_m_2) && (head(__xar_m_2) === sym("down")) && (isPair(tail(__xar_m_2)) && true && (isPair(tail(tail(__xar_m_2))) && true && (tail(tail(tail(__xar_m_2))) === null)))) &&
                  ((p) => al_equal(p, actor))(head(tail(__xar_m_2))))) {
                  const p = head(tail(__xar_m_2));
                  true;
                }
              }
            }
            return ok;
          }
        }
        if ((isPair(__xar_m) && (head(__xar_m) === sym("down")) && (isPair(tail(__xar_m)) && true && (isPair(tail(tail(__xar_m))) && true && (tail(tail(tail(__xar_m))) === null))))) {
          const p = head(tail(__xar_m));
          if (al_equal(p, actor)) {
            return null;
          }
        }
        return null;
      }
    }
  }

}

