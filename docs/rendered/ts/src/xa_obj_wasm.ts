// [Alien pure view (ts) | 209 fns, 0 structs | 3 effectful]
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

/** Valtype byte for i32 values. */
export function xaObjWasmI32(): unknown {
  return 127n;
}

/** Valtype byte for i64 values. */
export function xaObjWasmI64(): unknown {
  return 126n;
}

/** Valtype byte for f32 values. */
export function xaObjWasmF32(): unknown {
  return 125n;
}

/** Valtype byte for f64 values. */
export function xaObjWasmF64(): unknown {
  return 124n;
}

/** Block type byte for an empty (void) structured block. */
export function xaObjWasmBtVoid(): unknown {
  return 64n;
}

/** Prepend one byte (masked to 0..255) onto a reversed accumulator. */
export function xaObjWasmB(x: unknown, acc: unknown): unknown {
  return cons((x & 255n), acc);
}

/** Prepend a list of literal bytes (in forward order) onto a reversed accumulator. */
export function xaObjWasmBs(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaObjWasmBs(tail(xs), cons(head(xs), acc));
  }
}

/** Prepend an unsigned LEB128 integer (any non-negative magnitude, BigInt-safe) onto a reversed accumulator. */
export function xaObjWasmUleb(v: unknown, acc: unknown): unknown {
  if ((v < 0n)) {
    throw new Error("xa-obj-wasm: negative unsigned LEB128 immediate");
  } else {
    return xaObjWasmUlebLoop(v, acc);
  }
}

/** Emit the remaining groups after checking the unsigned LEB128 input. */
export function xaObjWasmUlebLoop(v: unknown, acc: unknown): unknown {
  const byte = al_mod(v, 128n);
  const rest = al_div((v - byte), 128n);
  if ((rest === 0n)) {
    return cons(byte, acc);
  } else {
    return xaObjWasmUlebLoop(rest, cons((byte + 128n), acc));
  }
}

/** Prepend a signed LEB128 integer (BigInt-safe, floored arithmetic) onto a reversed accumulator. */
export function xaObjWasmSleb(v: unknown, acc: unknown): unknown {
  const byte = al_mod(v, 128n);
  const rest = al_div((v - byte), 128n);
  const sign = (byte & 64n);
  if ((((rest === 0n) && (sign === 0n)) || ((rest === -1n) && (sign === 64n)))) {
    return cons(byte, acc);
  } else {
    return xaObjWasmSleb(rest, cons((byte + 128n), acc));
  }
}

/** Normalize a raw 64-bit bit pattern for the signed LEB128 representation. */
export function xaObjWasmNormI64(v: unknown): unknown {
  if (((v >= -9223372036854775808n) && (v < 9223372036854775808n))) {
    return v;
  } else {
    const m = al_mod(v, 18446744073709551616n);
    if ((m >= 9223372036854775808n)) {
      return (m - 18446744073709551616n);
    } else {
      return m;
    }
  }
}

/** Normalize an integer into the signed 32-bit range. */
export function xaObjWasmNormI32(v: unknown): unknown {
  const m = al_mod(v, 4294967296n);
  if ((m >= 2147483648n)) {
    return (m - 4294967296n);
  } else {
    return m;
  }
}

/** Prepend a little-endian fixed-width unsigned integer of `n` bytes onto a reversed accumulator. */
export function xaObjWasmLe(v: unknown, n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    const byte = al_mod(v, 256n);
    return xaObjWasmLe(al_div((v - byte), 256n), al_wrap((n - 1n)), cons(byte, acc));
  }
}

/** Prepend the raw bytes of a string (length-prefixed as a wasm `name`) onto a reversed accumulator. */
export function xaObjWasmName(s: unknown, acc: unknown): unknown {
  return xaObjWasmStrBytes(s, 0n, al_len(s), xaObjWasmUleb(al_len(s), acc));
}

/** Prepend the bytes of `s[i..n)` onto a reversed accumulator. */
export function xaObjWasmStrBytes(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaObjWasmStrBytes(s, al_wrap((i + 1n)), n, cons(al_at(s, i), acc));
  }
}

/** Prepend a forward byte list onto a reversed accumulator (alias of xa-obj-wasm-bs for clarity at call sites). */
export function xaObjWasmFwd(xs: unknown, acc: unknown): unknown {
  return xaObjWasmBs(xs, acc);
}

/** Return the length of a list without Stage-0 recursion. */
export function xaObjWasmLen(xs: unknown): unknown {
  return xaObjWasmLenLoop(xs, 0n);
}

/** Tail-recursive list length counter. */
export function xaObjWasmLenLoop(xs: unknown, n: unknown): unknown {
  if ((xs === null)) {
    return n;
  } else {
    return xaObjWasmLenLoop(tail(xs), al_wrap((n + 1n)));
  }
}

/** Reverse a list (forward bytes from a reversed accumulator). */
export function xaObjWasmRev(xs: unknown): unknown {
  return reverse(xs);
}

/** Emit a one-byte opcode. */
export function xaObjWasmOp(code: unknown, acc: unknown): unknown {
  return cons(code, acc);
}

/** Emit an opcode followed by one unsigned LEB immediate (local/global/func/label indices). */
export function xaObjWasmOpU(code: unknown, x: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(x, cons(code, acc));
}

/** Emit an opcode followed by two unsigned LEB immediates (call_indirect, memarg). */
export function xaObjWasmOpUu(code: unknown, x: unknown, y: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(y, xaObjWasmUleb(x, cons(code, acc)));
}

/** Emit `i32.const v`. */
export function xaObjWasmI32Const(v: unknown, acc: unknown): unknown {
  return xaObjWasmSleb(xaObjWasmNormI32(v), cons(65n, acc));
}

/** Emit `i64.const v`. */
export function xaObjWasmI64Const(v: unknown, acc: unknown): unknown {
  return xaObjWasmSleb(xaObjWasmNormI64(v), cons(66n, acc));
}

/** Emit `f64.const` from a raw 64-bit IEEE bit pattern (any integer; normalized to u64 little-endian). */
export function xaObjWasmF64ConstBits(bits: unknown, acc: unknown): unknown {
  return xaObjWasmLe(al_mod(bits, 18446744073709551616n), 8n, cons(68n, acc));
}

/** Emit `f32.const` from a raw 32-bit IEEE bit pattern. */
export function xaObjWasmF32ConstBits(bits: unknown, acc: unknown): unknown {
  return xaObjWasmLe(al_mod(bits, 4294967296n), 4n, cons(67n, acc));
}

/** Emit `local.get i`. */
export function xaObjWasmLocalGet(i: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(i, cons(32n, acc));
}

/** Emit `local.set i`. */
export function xaObjWasmLocalSet(i: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(i, cons(33n, acc));
}

/** Emit `local.tee i`. */
export function xaObjWasmLocalTee(i: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(i, cons(34n, acc));
}

/** Emit `global.get i`. */
export function xaObjWasmGlobalGet(i: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(i, cons(35n, acc));
}

/** Emit `global.set i`. */
export function xaObjWasmGlobalSet(i: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(i, cons(36n, acc));
}

/** Emit `call f`. */
export function xaObjWasmCall(f: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(f, cons(16n, acc));
}

/** Emit `return_call f` (tail-call proposal). */
export function xaObjWasmReturnCall(f: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(f, cons(18n, acc));
}

/** Emit `call_indirect type table0`. */
export function xaObjWasmCallIndirect(ty: unknown, acc: unknown): unknown {
  return cons(0n, xaObjWasmUleb(ty, cons(17n, acc)));
}

/** Emit `return_call_indirect type table0` (tail-call proposal). */
export function xaObjWasmReturnCallIndirect(ty: unknown, acc: unknown): unknown {
  return cons(0n, xaObjWasmUleb(ty, cons(19n, acc)));
}

/** Emit `br depth`. */
export function xaObjWasmBr(d: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(d, cons(12n, acc));
}

/** Emit `br_if depth`. */
export function xaObjWasmBrIf(d: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(d, cons(13n, acc));
}

/** Emit `br_table` with a forward list of label depths and a default depth. */
export function xaObjWasmBrTable(depths: unknown, dflt: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(dflt, xaObjWasmBrTableLoop(depths, xaObjWasmUleb(xaObjWasmLen(depths), cons(14n, acc))));
}

/** Emit each br_table target depth. */
export function xaObjWasmBrTableLoop(ds: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return acc;
  } else {
    return xaObjWasmBrTableLoop(tail(ds), xaObjWasmUleb(head(ds), acc));
  }
}

/** Emit `block` with a block type byte (64 = void, or a valtype byte). */
export function xaObjWasmBlock(bt: unknown, acc: unknown): unknown {
  return cons(bt, cons(2n, acc));
}

/** Emit `loop` with a block type byte. */
export function xaObjWasmLoop(bt: unknown, acc: unknown): unknown {
  return cons(bt, cons(3n, acc));
}

/** Emit `if` with a block type byte. */
export function xaObjWasmIf(bt: unknown, acc: unknown): unknown {
  return cons(bt, cons(4n, acc));
}

/** Emit `else`. */
export function xaObjWasmElse(acc: unknown): unknown {
  return cons(5n, acc);
}

/** Emit `end`. */
export function xaObjWasmEnd(acc: unknown): unknown {
  return cons(11n, acc);
}

/** Emit `return`. */
export function xaObjWasmReturn(acc: unknown): unknown {
  return cons(15n, acc);
}

/** Emit `unreachable`. */
export function xaObjWasmUnreachable(acc: unknown): unknown {
  return cons(0n, acc);
}

/** Emit `drop`. */
export function xaObjWasmDrop(acc: unknown): unknown {
  return cons(26n, acc);
}

/** Emit `select` (numeric operands). */
export function xaObjWasmSelect(acc: unknown): unknown {
  return cons(27n, acc);
}

/** Emit a load/store opcode with memarg (align log2, offset). */
export function xaObjWasmMem(code: unknown, align: unknown, off: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(off, xaObjWasmUleb(align, cons(code, acc)));
}

/** Emit `memory.size 0`. */
export function xaObjWasmMemorySize(acc: unknown): unknown {
  return cons(0n, cons(63n, acc));
}

/** Emit `memory.grow 0`. */
export function xaObjWasmMemoryGrow(acc: unknown): unknown {
  return cons(0n, cons(64n, acc));
}

/** Emit a 0xFC-prefixed opcode (saturating truncation and bulk memory) with sub-opcode `sub`. */
export function xaObjWasmFc(sub: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(sub, cons(252n, acc));
}

/** Emit a 0xFD-prefixed SIMD128 opcode with sub-opcode `sub` (ULEB-encoded, so sub-opcodes >= 128 take two bytes). */
export function xaObjWasmSimd(sub: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(sub, cons(253n, acc));
}

/** Emit a SIMD128 lane instruction (`extract_lane` / `replace_lane`) with its one-byte lane index. */
export function xaObjWasmSimdLane(sub: unknown, lane: unknown, acc: unknown): unknown {
  return cons((lane & 255n), xaObjWasmSimd(sub, acc));
}

/** Emit `v128.const` (or `i8x16.shuffle` when sub is 13) followed by the 16 raw immediate bytes of list bs. */
export function xaObjWasmSimdBytes(sub: unknown, bs: unknown, acc: unknown): unknown {
  return xaObjWasmBs(bs, xaObjWasmSimd(sub, acc));
}

/** Emit `memory.copy 0 0`. */
export function xaObjWasmMemoryCopy(acc: unknown): unknown {
  return cons(0n, cons(0n, xaObjWasmFc(10n, acc)));
}

/** Emit `memory.fill 0`. */
export function xaObjWasmMemoryFill(acc: unknown): unknown {
  return cons(0n, xaObjWasmFc(11n, acc));
}

/** Emit legacy-EH `try` with a block type. */
export function xaObjWasmTry(bt: unknown, acc: unknown): unknown {
  return cons(bt, cons(6n, acc));
}

/** Emit legacy-EH `catch tag`. */
export function xaObjWasmCatch(tag: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(tag, cons(7n, acc));
}

/** Emit legacy-EH `catch_all`. */
export function xaObjWasmCatchAll(acc: unknown): unknown {
  return cons(25n, acc);
}

/** Emit legacy-EH `throw tag`. */
export function xaObjWasmThrow(tag: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(tag, cons(8n, acc));
}

/** Emit legacy-EH `rethrow depth`. */
export function xaObjWasmRethrow(d: unknown, acc: unknown): unknown {
  return xaObjWasmUleb(d, cons(9n, acc));
}

/** Fetch an alist entry value from a module spec, or nil. */
export function xaObjWasmSpecGet(spec: unknown, k: unknown): unknown {
  if ((spec === null)) {
    return null;
  } else if (al_eq(head(head(spec)), k)) {
    return tail(head(spec));
  } else {
    return xaObjWasmSpecGet(tail(spec), k);
  }
}

/** Prepend a vector of valtypes (length-prefixed) onto a reversed accumulator. */
export function xaObjWasmValtypes(vs: unknown, acc: unknown): unknown {
  return xaObjWasmBs(vs, xaObjWasmUleb(xaObjWasmLen(vs), acc));
}

/** Encode the type section entries. */
export function xaObjWasmEncTypes(ts: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    const t0 = head(ts);
    return xaObjWasmEncTypes(tail(ts), xaObjWasmValtypes(nth(1n, t0), xaObjWasmValtypes(nth(0n, t0), cons(96n, acc))));
  }
}

/** Encode function import entries. */
export function xaObjWasmEncImports(is: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return acc;
  } else {
    const i0 = head(is);
    return xaObjWasmEncImports(tail(is), xaObjWasmUleb(nth(2n, i0), cons(0n, xaObjWasmName(nth(1n, i0), xaObjWasmName(nth(0n, i0), acc)))));
  }
}

/** Validate non-shared linear memory limits (1 <= mn <= mx <= 65536). */
export function xaObjWasmCheckMemLimits(mn: unknown, mx: unknown): unknown {
  if (((!numberp(mn)) || (mn < 1n))) {
    throw new Error(("xa-obj-wasm: invalid memory min pages " + al_str(mn)));
  } else if (((!numberp(mx)) || (mx < mn) || (mx > 65536n))) {
    throw new Error(("xa-obj-wasm: invalid memory max pages " + al_str(mx) + " (min " + al_str(mn) + ")"));
  } else {
    return true;
  }
}

/** Encode one non-shared linear memory import `(module field min max)` (kind 0x02, limits flag 0x01 = min+max). */
export function xaObjWasmEncMemImport(mi: unknown, acc: unknown): unknown {
  const md = nth(0n, mi);
  const fl = nth(1n, mi);
  const mn = nth(2n, mi);
  const mx = nth(3n, mi);
  if (((!stringp(md)) || (al_len(md) === 0n))) {
    throw new Error("xa-obj-wasm: mem-import module must be a non-empty string");
  } else if (((!stringp(fl)) || (al_len(fl) === 0n))) {
    throw new Error("xa-obj-wasm: mem-import field must be a non-empty string");
  } else {
    xaObjWasmCheckMemLimits(mn, mx);
    return xaObjWasmLimits(mn, mx, cons(2n, xaObjWasmName(fl, xaObjWasmName(md, acc))));
  }
}

/** Encode the function section (type index per defined function). */
export function xaObjWasmEncFuncsec(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return acc;
  } else {
    return xaObjWasmEncFuncsec(tail(fs), xaObjWasmUleb(nth(0n, head(fs)), acc));
  }
}

/** Encode resizable limits (min, optional max). */
export function xaObjWasmLimits(mn: unknown, mx: unknown, acc: unknown): unknown {
  if ((mx === null)) {
    return xaObjWasmUleb(mn, cons(0n, acc));
  } else {
    return xaObjWasmUleb(mx, xaObjWasmUleb(mn, cons(1n, acc)));
  }
}

/** Encode global entries. */
export function xaObjWasmEncGlobals(gs: unknown, acc: unknown): unknown {
  if ((gs === null)) {
    return acc;
  } else {
    const g = head(gs);
    return xaObjWasmEncGlobals(tail(gs), cons(11n, xaObjWasmBs(nth(2n, g), cons((al_truthy(nth(1n, g)) ? 1n : 0n), cons(nth(0n, g), acc)))));
  }
}

/** Reject duplicate names across all export kinds before producing an invalid module. */
export function xaObjWasmCheckExports(es: unknown, seen: unknown): unknown {
  if ((es === null)) {
    return true;
  } else {
    const name = nth(0n, head(es));
    if (seen.has(name)) {
      throw new Error(("unsupported on wasm32: duplicate export name " + name));
    } else {
      return xaObjWasmCheckExports(tail(es), mapPut(seen, name, true));
    }
  }
}

/** Encode export entries. */
export function xaObjWasmEncExports(es: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return acc;
  } else {
    const e = head(es);
    return xaObjWasmEncExports(tail(es), xaObjWasmUleb(nth(2n, e), cons(nth(1n, e), xaObjWasmName(nth(0n, e), acc))));
  }
}

/** Encode a list of unsigned indices (length-prefixed). */
export function xaObjWasmIdxVec(xs: unknown, acc: unknown): unknown {
  return xaObjWasmIdxLoop(xs, xaObjWasmUleb(xaObjWasmLen(xs), acc));
}

/** Encode each index of an index vector. */
export function xaObjWasmIdxLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaObjWasmIdxLoop(tail(xs), xaObjWasmUleb(head(xs), acc));
  }
}

/** Encode active element segments for table 0 (flags 0, i32.const offset). */
export function xaObjWasmEncElems(es: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return acc;
  } else {
    const e = head(es);
    return xaObjWasmEncElems(tail(es), xaObjWasmIdxVec(nth(1n, e), cons(11n, xaObjWasmI32Const(nth(0n, e), cons(0n, acc)))));
  }
}

/** Encode active data segments for memory 0 (flags 0, i32.const offset). */
export function xaObjWasmEncDatas(ds: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return acc;
  } else {
    const d = head(ds);
    const bs = nth(1n, d);
    return xaObjWasmEncDatas(tail(ds), xaObjWasmBs(bs, xaObjWasmUleb(xaObjWasmLen(bs), cons(11n, xaObjWasmI32Const(nth(0n, d), cons(0n, acc))))));
  }
}

/** Compress a list of local valtypes into (count type) runs (reversed run list). */
export function xaObjWasmLocalRuns(ls: unknown, cur: unknown, cnt: unknown, acc: unknown): unknown {
  if ((ls === null)) {
    if ((cnt > 0n)) {
      return cons([cnt, cur], acc);
    } else {
      return acc;
    }
  } else if (((cnt > 0n) && al_equal(head(ls), cur))) {
    return xaObjWasmLocalRuns(tail(ls), cur, al_wrap((cnt + 1n)), acc);
  } else {
    return xaObjWasmLocalRuns(tail(ls), head(ls), 1n, ((cnt > 0n) ? cons([cnt, cur], acc) : acc));
  }
}

/** Encode local declaration runs (already in forward order). */
export function xaObjWasmEncLocalRuns(rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    return xaObjWasmEncLocalRuns(tail(rs), cons(nth(1n, head(rs)), xaObjWasmUleb(nth(0n, head(rs)), acc)));
  }
}

/** Encode one function body (locals + instructions + end) as a size-prefixed entry. */
export function xaObjWasmEncBody(f: unknown, acc: unknown): unknown {
  const runs = reverse(xaObjWasmLocalRuns(nth(1n, f), 0n, 0n, null));
  const hdr = xaObjWasmEncLocalRuns(runs, xaObjWasmUleb(xaObjWasmLen(runs), null));
  const body = nth(2n, f);
  const sz = al_wrap((al_wrap((xaObjWasmLen(hdr) + xaObjWasmLen(body))) + 1n));
  return cons(11n, xaObjWasmBs(body, xaObjWasmBs(reverse(hdr), xaObjWasmUleb(sz, acc))));
}

/** Encode all function bodies of the code section. */
export function xaObjWasmEncCode(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return acc;
  } else {
    return xaObjWasmEncCode(tail(fs), xaObjWasmEncBody(head(fs), acc));
  }
}

/** Compute exact Code-section-relative `(code-start . code-len)` byte spans for each function body in `fs`. */
export function xaObjWasmCodeSpansLoop(fs: unknown, off: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    const f = head(fs);
    const runs = reverse(xaObjWasmLocalRuns(nth(1n, f), 0n, 0n, null));
    const hdr = xaObjWasmEncLocalRuns(runs, xaObjWasmUleb(xaObjWasmLen(runs), null));
    const hlen = xaObjWasmLen(hdr);
    const blen = xaObjWasmLen(nth(2n, f));
    const sz = al_wrap((al_wrap((hlen + blen)) + 1n));
    const suleb = xaObjWasmLen(xaObjWasmUleb(sz, null));
    const cstart = al_wrap((al_wrap((off + suleb)) + hlen));
    const clen = al_wrap((blen + 1n));
    return xaObjWasmCodeSpansLoop(tail(fs), al_wrap((al_wrap((off + suleb)) + sz)), cons(cons(cstart, clen), acc));
  }
}

/** Return Code-section-relative `(code-start . code-len)` byte spans for all function bodies `fs` (WebAssembly DWARF PCs). */
export function xaObjWasmCodeSpans(fs: unknown): unknown {
  return xaObjWasmCodeSpansLoop(fs, xaObjWasmLen(xaObjWasmUleb(xaObjWasmLen(fs), null)), null);
}

/** Encode the function-name subsection entries (index, name); a nil name leaves that function unnamed. */
export function xaObjWasmEncFnames(ns: unknown, i: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return acc;
  } else if ((head(ns) === null)) {
    return xaObjWasmEncFnames(tail(ns), al_wrap((i + 1n)), acc);
  } else {
    return xaObjWasmEncFnames(tail(ns), al_wrap((i + 1n)), xaObjWasmName(head(ns), xaObjWasmUleb(i, acc)));
  }
}

/** Number of non-nil names in ns. */
export function xaObjWasmNamedCount(ns: unknown, n: unknown): unknown {
  if ((ns === null)) {
    return n;
  } else if ((head(ns) === null)) {
    return xaObjWasmNamedCount(tail(ns), n);
  } else {
    return xaObjWasmNamedCount(tail(ns), al_wrap((n + 1n)));
  }
}

/** Append a section `(id size content)` given its REVERSED content accumulator; skipped when `emit-p` is nil. */
export function xaObjWasmSection(id: unknown, contentRev: unknown, emitP: unknown, acc: unknown): unknown {
  if ((!al_truthy(emitP))) {
    return acc;
  } else {
    return xaObjWasmBs(reverse(contentRev), xaObjWasmUleb(xaObjWasmLen(contentRev), cons(id, acc)));
  }
}

/** Encode a module spec alist into the forward byte list of a binary .wasm module. */
export function xaObjWasmEmit(spec: unknown): unknown {
  const types = xaObjWasmSpecGet(spec, sym("types"));
  const imports = xaObjWasmSpecGet(spec, sym("imports"));
  const funcs = xaObjWasmSpecGet(spec, sym("funcs"));
  const table = xaObjWasmSpecGet(spec, sym("table"));
  const memory = xaObjWasmSpecGet(spec, sym("memory"));
  const memImport = xaObjWasmSpecGet(spec, sym("mem-import"));
  const _ = (
    ((!(memory === null)) && (!(memImport === null)))
      ? (() => { throw new Error("xa-obj-wasm: cannot both import and define linear memory"); })()
      : true
  );
  const __2 = ((memory === null) ? true : xaObjWasmCheckMemLimits(nth(0n, memory), nth(1n, memory)));
  const impCnt = al_wrap((xaObjWasmLen(imports) + ((memImport === null) ? 0n : 1n)));
  const impBody = (
    (impCnt === 0n)
      ? null
      : (() => {
        const b0 = xaObjWasmEncImports(imports, xaObjWasmUleb(impCnt, null));
        if ((memImport === null)) {
          return b0;
        } else {
          return xaObjWasmEncMemImport(memImport, b0);
        }
      })()
  );
  const tags = xaObjWasmSpecGet(spec, sym("tags"));
  const globals = xaObjWasmSpecGet(spec, sym("globals"));
  const exports = xaObjWasmSpecGet(spec, sym("exports"));
  const __3 = xaObjWasmCheckExports(exports, new Map());
  const start = xaObjWasmSpecGet(spec, sym("start"));
  const elems = xaObjWasmSpecGet(spec, sym("elems"));
  const datas = xaObjWasmSpecGet(spec, sym("datas"));
  const names = xaObjWasmSpecGet(spec, sym("names"));
  const __4 = (
    (xaObjWasmLen(names) > al_wrap((xaObjWasmLen(imports) + xaObjWasmLen(funcs))))
      ? (() => { throw new Error("wasm name section: function index out of range"); })()
      : true
  );
  const customs = xaObjWasmSpecGet(spec, sym("customs"));
  const a0 = xaObjWasmBs([0n, 97n, 115n, 109n, 1n, 0n, 0n, 0n], null);
  const a1 = xaObjWasmSection(1n, xaObjWasmEncTypes(types, xaObjWasmUleb(xaObjWasmLen(types), null)), al_bool((!(types === null))), a0);
  const a2 = xaObjWasmSection(2n, impBody, al_bool((impCnt > 0n)), a1);
  const a3 = xaObjWasmSection(3n, xaObjWasmEncFuncsec(funcs, xaObjWasmUleb(xaObjWasmLen(funcs), null)), al_bool((!(funcs === null))), a2);
  const a4 = xaObjWasmSection(4n, ((table === null) ? null : xaObjWasmLimits(nth(0n, table), nth(1n, table), [112n, 1n])), al_bool((!(table === null))), a3);
  const a5 = xaObjWasmSection(5n, ((memory === null) ? null : xaObjWasmLimits(nth(0n, memory), nth(1n, memory), [1n])), al_bool((!(memory === null))), a4);
  const a5t = xaObjWasmSection(13n, xaObjWasmEncTags(tags, xaObjWasmUleb(xaObjWasmLen(tags), null)), al_bool((!(tags === null))), a5);
  const a6 = xaObjWasmSection(6n, xaObjWasmEncGlobals(globals, xaObjWasmUleb(xaObjWasmLen(globals), null)), al_bool((!(globals === null))), a5t);
  const a7 = xaObjWasmSection(7n, xaObjWasmEncExports(exports, xaObjWasmUleb(xaObjWasmLen(exports), null)), al_bool((!(exports === null))), a6);
  const a8 = xaObjWasmSection(8n, ((start === null) ? null : xaObjWasmUleb(start, null)), al_bool((!(start === null))), a7);
  const a9 = xaObjWasmSection(9n, xaObjWasmEncElems(elems, xaObjWasmUleb(xaObjWasmLen(elems), null)), al_bool((!(elems === null))), a8);
  const a10 = xaObjWasmSection(10n, xaObjWasmEncCode(funcs, xaObjWasmUleb(xaObjWasmLen(funcs), null)), al_bool((!(funcs === null))), a9);
  const a11 = xaObjWasmSection(11n, xaObjWasmEncDatas(datas, xaObjWasmUleb(xaObjWasmLen(datas), null)), al_bool((!(datas === null))), a10);
  const __th_1 = (
    (names === null)
      ? a11
      : (() => {
        const sub = xaObjWasmEncFnames(names, 0n, xaObjWasmUleb(xaObjWasmNamedCount(names, 0n), null));
        const sub1 = xaObjWasmBs(reverse(sub), xaObjWasmUleb(xaObjWasmLen(sub), [1n]));
        const content = xaObjWasmName("name", null);
        return xaObjWasmSection(0n, xaObjWasmBs(reverse(sub1), content), true, a11);
      })()
  );
  const __th_2 = xaObjWasmEncCustoms(customs, __th_1);
  return reverse(__th_2);
}

/** Append custom sections (name, raw string payload). */
export function xaObjWasmEncCustoms(cs: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return acc;
  } else {
    const c = head(cs);
    return xaObjWasmEncCustoms(tail(cs), xaObjWasmSection(0n, xaObjWasmStrBytes(nth(1n, c), 0n, al_len(nth(1n, c)), xaObjWasmName(nth(0n, c), null)), true, acc));
  }
}

/** Encode exception tag entries (attribute 0 = exception, function type index). */
export function xaObjWasmEncTags(ts: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    return xaObjWasmEncTags(tail(ts), xaObjWasmUleb(head(ts), cons(0n, acc)));
  }
}

/**
 * Immediate shape of an opcode: 0 none, 1 one LEB, 2 two LEBs, 3 one raw byte, 4 and 8 raw bytes, 9 br_table,
 * 10 the 0xFC prefix, 11 the 0xFD prefix, -1 unknown.
 */
export function xaObjWasmPpShape(op: unknown): unknown {
  if (((op <= 1n) ||
    (op === 5n) ||
    (op === 11n) ||
    (op === 15n) ||
    (op === 25n) ||
    (op === 26n) ||
    (op === 27n))) {
    return 0n;
  } else if ((((op >= 2n) && (op <= 4n)) || (op === 6n))) {
    return 1n;
  } else if ((((op >= 7n) && (op <= 9n)) || (op === 12n) || (op === 13n) || (op === 16n) || (op === 18n))) {
    return 1n;
  } else if ((op === 14n)) {
    return 9n;
  } else if (((op === 17n) || (op === 19n))) {
    return 2n;
  } else if (((op >= 32n) && (op <= 38n))) {
    return 1n;
  } else if (((op >= 40n) && (op <= 62n))) {
    return 2n;
  } else if (((op === 63n) || (op === 64n))) {
    return 3n;
  } else if (((op === 65n) || (op === 66n))) {
    return 1n;
  } else if ((op === 67n)) {
    return 4n;
  } else if ((op === 68n)) {
    return 8n;
  } else if (((op >= 69n) && (op <= 196n))) {
    return 0n;
  } else if ((op === 208n)) {
    return 3n;
  } else if ((op === 209n)) {
    return 0n;
  } else if ((op === 210n)) {
    return 1n;
  } else if ((op === 252n)) {
    return 10n;
  } else if ((op === 253n)) {
    return 11n;
  } else {
    return -1n;
  }
}

/** Read one unsigned LEB128 from a forward byte list, returning (value . rest). */
export function xaObjWasmPpUleb(xs: unknown, v: unknown, sh: unknown): unknown {
  const b = head(xs);
  if (((b & 128n) === 0n)) {
    return cons((v + (b * sh)), tail(xs));
  } else {
    return xaObjWasmPpUleb(tail(xs), (v + ((b & 127n) * sh)), (sh * 128n));
  }
}

/** Copy one LEB128 (signed or unsigned) from xs onto the reversed accumulator, returning (rest . acc). */
export function xaObjWasmPpCopyLeb(xs: unknown, acc: unknown): unknown {
  if (((head(xs) & 128n) === 0n)) {
    return cons(tail(xs), cons(head(xs), acc));
  } else {
    return xaObjWasmPpCopyLeb(tail(xs), cons(head(xs), acc));
  }
}

/** Copy n raw bytes from xs onto the reversed accumulator, returning (rest . acc). */
export function xaObjWasmPpCopyN(xs: unknown, n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return cons(xs, acc);
  } else {
    return xaObjWasmPpCopyN(tail(xs), al_wrap((n - 1n)), cons(head(xs), acc));
  }
}

/** Copy k LEB128 values from xs onto the reversed accumulator, returning (rest . acc). */
export function xaObjWasmPpCopyLebs(xs: unknown, k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return cons(xs, acc);
  } else {
    const r = xaObjWasmPpCopyLeb(xs, acc);
    return xaObjWasmPpCopyLebs(head(r), al_wrap((k - 1n)), tail(r));
  }
}

/**
 * Copy the immediates after the sub-opcode of a 0xFD SIMD128 instruction: a memarg (2 LEBs) for the loads and
 * stores 0..11 and 92..93, a memarg plus a lane byte for the lane loads/stores 84..91, 16 raw bytes for `v128.const`
 * (12) and `i8x16.shuffle` (13), a lane byte for `extract_lane`/`replace_lane` (21..34), and none for the rest.
 */
export function xaObjWasmPpCopySimd(sub: unknown, xs: unknown, acc: unknown): unknown {
  if (((sub <= 11n) || (sub === 92n) || (sub === 93n))) {
    return xaObjWasmPpCopyLebs(xs, 2n, acc);
  } else if (((sub === 12n) || (sub === 13n))) {
    return xaObjWasmPpCopyN(xs, 16n, acc);
  } else if (((sub >= 21n) && (sub <= 34n))) {
    return xaObjWasmPpCopyN(xs, 1n, acc);
  } else if (((sub >= 84n) && (sub <= 91n))) {
    const r = xaObjWasmPpCopyLebs(xs, 2n, acc);
    return xaObjWasmPpCopyN(head(r), 1n, tail(r));
  } else if ((sub <= 255n)) {
    return cons(xs, acc);
  } else {
    throw new Error(("xa-obj-wasm: undecodable SIMD128 opcode " + al_str(sub)));
  }
}

/** Copy the immediates of a 0xFC (bulk memory, saturating truncation) or 0xFD (SIMD128) instruction. */
export function xaObjWasmPpCopyPrefixed(op: unknown, xs: unknown, acc: unknown): unknown {
  const sv = xaObjWasmPpUleb(xs, 0n, 1n);
  const sub = head(sv);
  const r = xaObjWasmPpCopyLeb(xs, acc);
  if (((op === 252n) && (sub <= 7n))) {
    return r;
  } else if (((op === 252n) && (sub === 8n))) {
    const r2 = xaObjWasmPpCopyLeb(head(r), tail(r));
    return xaObjWasmPpCopyN(head(r2), 1n, tail(r2));
  } else if (((op === 252n) && (sub === 9n))) {
    return xaObjWasmPpCopyLeb(head(r), tail(r));
  } else if (((op === 252n) && (sub === 10n))) {
    return xaObjWasmPpCopyN(head(r), 2n, tail(r));
  } else if (((op === 252n) && (sub === 11n))) {
    return xaObjWasmPpCopyN(head(r), 1n, tail(r));
  } else if ((op === 253n)) {
    return xaObjWasmPpCopySimd(sub, head(r), tail(r));
  } else {
    throw new Error(("xa-obj-wasm: undecodable prefixed opcode " + al_str(op) + " " + al_str(sub)));
  }
}

/** Copy the immediates of opcode op (already consumed) from xs onto acc by its shape, returning (rest . acc). */
export function xaObjWasmPpCopyImm(op: unknown, xs: unknown, acc: unknown): unknown {
  const sh = xaObjWasmPpShape(op);
  if ((sh === 0n)) {
    return cons(xs, acc);
  } else if ((sh === 1n)) {
    return xaObjWasmPpCopyLeb(xs, acc);
  } else if ((sh === 2n)) {
    return xaObjWasmPpCopyLebs(xs, 2n, acc);
  } else if ((sh === 3n)) {
    return xaObjWasmPpCopyN(xs, 1n, acc);
  } else if (((sh === 4n) || (sh === 8n))) {
    return xaObjWasmPpCopyN(xs, sh, acc);
  } else if ((sh === 9n)) {
    return xaObjWasmPpCopyLebs(xs, al_wrap((head(xaObjWasmPpUleb(xs, 0n, 1n)) + 2n)), acc);
  } else if ((sh >= 10n)) {
    return xaObjWasmPpCopyPrefixed(op, xs, acc);
  } else {
    throw new Error(("xa-obj-wasm: undecodable opcode " + al_str(op)));
  }
}

/** Increment the integer count of key k in map m. */
export function xaObjWasmPpInc(m: unknown, k: unknown): unknown {
  const c = (m.get(k) ?? null);
  return mapPut(m, k, ((c === null) ? 1n : al_wrap((c + 1n))));
}

/** True when body stream item `x` is a zero-width `(dbg src)` marker. */
export function xaObjWasmPpDbgP(x: unknown): unknown {
  return (pairp(x) && al_eq(head(x), sym("dbg")));
}

/** Strip leading `(dbg src)` markers from forward stream `xs` onto `acc`, returning `(rest . acc)`. */
export function xaObjWasmPpSkipDbg(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) && al_truthy(xaObjWasmPpDbgP(head(xs))))) {
    return xaObjWasmPpSkipDbg(tail(xs), cons(head(xs), acc));
  } else {
    return cons(xs, acc);
  }
}

/** Invert the top non-debug comparison opcode on reversed accumulator `acc`, preserving leading `(dbg src)` markers. */
export function xaObjWasmPpInvTop(acc: unknown): unknown {
  return xaObjWasmPpInvTopLoop(acc, null);
}

/** Inner loop of `xa-obj-wasm-pp-inv-top` collecting skipped `(dbg src)` markers in `ds`. */
export function xaObjWasmPpInvTopLoop(acc: unknown, ds: unknown): unknown {
  if ((pairp(acc) && al_truthy(xaObjWasmPpDbgP(head(acc))))) {
    return xaObjWasmPpInvTopLoop(tail(acc), cons(head(acc), ds));
  } else {
    return xaObjWasmPpRevcat(ds, cons(xaObjWasmPpInvCmp(head(acc)), tail(acc)));
  }
}

/** Drop the top non-debug opcode on reversed accumulator `acc`, preserving leading `(dbg src)` markers. */
export function xaObjWasmPpDropTop(acc: unknown): unknown {
  return xaObjWasmPpDropTopLoop(acc, null);
}

/** Inner loop of `xa-obj-wasm-pp-drop-top` collecting skipped `(dbg src)` markers in `ds`. */
export function xaObjWasmPpDropTopLoop(acc: unknown, ds: unknown): unknown {
  if ((pairp(acc) && al_truthy(xaObjWasmPpDbgP(head(acc))))) {
    return xaObjWasmPpDropTopLoop(tail(acc), cons(head(acc), ds));
  } else {
    return xaObjWasmPpRevcat(ds, tail(acc));
  }
}

/** Scan local reads and writes, trap branches, and the last opcode before rewriting a forward body. */
export function xaObjWasmPpScan(xs: unknown, gets: unknown, writes: unknown, ntbr: unknown, last: unknown): unknown {
  if ((xs === null)) {
    return [gets, writes, ntbr, last];
  } else if (pairp(head(xs))) {
    if (al_eq(head(head(xs)), sym("tbr"))) {
      return xaObjWasmPpScan(tail(xs), gets, writes, al_wrap((ntbr + 1n)), -1n);
    } else if (al_eq(head(head(xs)), sym("dbg"))) {
      return xaObjWasmPpScan(tail(xs), gets, writes, ntbr, last);
    } else {
      throw new Error(("xa-obj-wasm: unexpected body placeholder " + al_str(head(xs))));
    }
  } else if (((head(xs) >= 32n) && (head(xs) <= 34n))) {
    const r = xaObjWasmPpUleb(tail(xs), 0n, 1n);
    if ((head(xs) === 32n)) {
      return xaObjWasmPpScan(tail(r), xaObjWasmPpInc(gets, head(r)), writes, ntbr, 32n);
    } else {
      return xaObjWasmPpScan(tail(r), gets, xaObjWasmPpInc(writes, head(r)), ntbr, head(xs));
    }
  } else {
    return xaObjWasmPpScan(head(xaObjWasmPpCopyImm(head(xs), tail(xs), null)), gets, writes, ntbr, head(xs));
  }
}

/** End of a straight-line region. Trap placeholders only side-exit; they cannot enter another region in this body. */
export function xaObjWasmPpCopyBarrierP(op: unknown): unknown {
  return (
    al_bool((op === 0n)) ||
    (
      (al_bool((op >= 2n)) && al_bool((op <= 15n))) ||
      (al_bool((op === 18n)) || (al_bool((op === 19n)) || al_bool((op === 25n))))
    )
  );
}

/** Recognize the second instruction of a local copy (skipping `(dbg src)` markers), keeping immediates out of the stream. */
export function xaObjWasmPpCopyDst(xs: unknown): unknown {
  const s = head(xaObjWasmPpSkipDbg(xs, null));
  if ((pairp(s) && (!pairp(head(s))) && (head(s) === 33n))) {
    return xaObjWasmPpUleb(tail(s), 0n, 1n);
  } else {
    return null;
  }
}

/**
 * Find single-read, single-write copies whose use is in the same region and sees the original source version.
 * A write token changes even for a GC reload. This deliberately does not coalesce overlapping copy chains.
 */
export function xaObjWasmPpCopies(xs: unknown, np: unknown, gets: unknown, writes: unknown, versions: unknown, pending: unknown, copies: unknown): unknown {
  if ((xs === null)) {
    return copies;
  } else if (pairp(head(xs))) {
    return xaObjWasmPpCopies(tail(xs), np, gets, writes, versions, pending, copies);
  } else if ((head(xs) === 32n)) {
    const r = xaObjWasmPpUleb(tail(xs), 0n, 1n);
    const v = head(r);
    const p = (pending.get(v) ?? null);
    const dst = ((p === null) ? xaObjWasmPpCopyDst(tail(r)) : null);
    if (((!(p === null)) && al_eq(tail(p), (versions.get(head(p)) ?? null)))) {
      return xaObjWasmPpCopies(tail(r), np, gets, writes, versions, pending, mapPut(copies, v, head(p)));
    } else if (((!(dst === null)) &&
      (head(dst) >= np) &&
      (!(v === head(dst))) &&
      al_eq((gets.get(head(dst)) ?? null), 1n) &&
      al_eq((writes.get(head(dst)) ?? null), 1n))) {
      return xaObjWasmPpCopies(tail(dst), np, gets, writes, xaObjWasmPpInc(versions, head(dst)), mapPut(pending, head(dst), cons(v, (versions.get(v) ?? null))), copies);
    } else {
      return xaObjWasmPpCopies(tail(r), np, gets, writes, versions, pending, copies);
    }
  } else if (((head(xs) === 33n) || (head(xs) === 34n))) {
    const r = xaObjWasmPpUleb(tail(xs), 0n, 1n);
    return xaObjWasmPpCopies(tail(r), np, gets, writes, xaObjWasmPpInc(versions, head(r)), pending, copies);
  } else {
    const rest = head(xaObjWasmPpCopyImm(head(xs), tail(xs), null));
    if (al_truthy(xaObjWasmPpCopyBarrierP(head(xs)))) {
      return xaObjWasmPpCopies(rest, np, gets, writes, new Map(), new Map(), copies);
    } else {
      return xaObjWasmPpCopies(rest, np, gets, writes, versions, pending, copies);
    }
  }
}

/** Emit a pending `local.set` (pend >= 0) onto the reversed accumulator. */
export function xaObjWasmPpFlush(pend: unknown, acc: unknown): unknown {
  if ((pend < 0n)) {
    return acc;
  } else {
    return xaObjWasmPpLop(33n, pend, acc);
  }
}

/** Push a local.get/set/tee (op 32/33/34) of local v as a (loc op v) placeholder, renumbered by xa-obj-wasm-pp-fix. */
export function xaObjWasmPpLop(op: unknown, v: unknown, acc: unknown): unknown {
  return cons([sym("loc"), op, v], acc);
}

/** Shift a branch label that leaves the body (label >= depth d) past the w wrapper blocks. */
export function xaObjWasmPpLbl(v: unknown, d: unknown, w: unknown): unknown {
  if ((v >= d)) {
    return al_wrap((v + w));
  } else {
    return v;
  }
}

/** Copy br_table's k remaining labels, shifted by xa-obj-wasm-pp-lbl, returning (rest . acc). */
export function xaObjWasmPpBrt(xs: unknown, k: unknown, d: unknown, w: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return cons(xs, acc);
  } else {
    const r = xaObjWasmPpUleb(xs, 0n, 1n);
    return xaObjWasmPpBrt(tail(r), al_wrap((k - 1n)), d, w, xaObjWasmUleb(xaObjWasmPpLbl(head(r), d, w), acc));
  }
}

/** Inverse of an integer comparison opcode (i32 and i64 eq/ne/lt/gt/le/ge, signed and unsigned), or -1. */
export function xaObjWasmPpInvCmp(op: unknown): unknown {
  if (((op === 70n) || (op === 81n))) {
    return al_wrap((op + 1n));
  } else if (((op === 71n) || (op === 82n))) {
    return al_wrap((op - 1n));
  } else if ((((op >= 72n) && (op <= 75n)) || ((op >= 83n) && (op <= 86n)))) {
    return xaObjWasmPpInvCmpLo(op);
  } else if ((((op >= 76n) && (op <= 79n)) || ((op >= 87n) && (op <= 90n)))) {
    return xaObjWasmPpInvCmpHi(op);
  } else {
    return -1n;
  }
}

/** lt_s lt_u gt_s gt_u -> ge_s ge_u le_s le_u (i32 72..75 -> 78 79 76 77, i64 83..86 -> 89 90 87 88). */
export function xaObjWasmPpInvCmpLo(op: unknown): unknown {
  const k = ((op < 80n) ? al_wrap((op - 72n)) : al_wrap((op - 83n)));
  const base = ((op < 80n) ? 76n : 87n);
  return al_wrap((base + ((k === 0n) ? 2n : ((k === 1n) ? 3n : ((k === 2n) ? 0n : 1n)))));
}

/** le_s le_u ge_s ge_u -> gt_s gt_u lt_s lt_u (i32 76..79 -> 74 75 72 73, i64 87..90 -> 85 86 83 84). */
export function xaObjWasmPpInvCmpHi(op: unknown): unknown {
  const k = ((op < 80n) ? al_wrap((op - 76n)) : al_wrap((op - 87n)));
  const base = ((op < 80n) ? 72n : 83n);
  return al_wrap((base + ((k === 0n) ? 2n : ((k === 1n) ? 3n : ((k === 2n) ? 0n : 1n)))));
}

/** Swapped-operand equivalent of a commutative or flippable integer binary opcode (`op(b, a) == swap(op)(a, b)`), or -1. */
export function xaObjWasmPpSwapBinop(op: unknown): unknown {
  if (((op === 70n) ||
    (op === 71n) ||
    (op === 81n) ||
    (op === 82n) ||
    (op === 106n) ||
    (op === 108n) ||
    (op === 113n) ||
    (op === 114n) ||
    (op === 115n) ||
    (op === 124n) ||
    (op === 126n) ||
    (op === 131n) ||
    (op === 132n) ||
    (op === 133n))) {
    return op;
  } else if (((op === 72n) ||
    (op === 73n) ||
    (op === 76n) ||
    (op === 77n) ||
    (op === 83n) ||
    (op === 84n) ||
    (op === 87n) ||
    (op === 88n))) {
    return al_wrap((op + 2n));
  } else if (((op === 74n) ||
    (op === 75n) ||
    (op === 78n) ||
    (op === 79n) ||
    (op === 85n) ||
    (op === 86n) ||
    (op === 89n) ||
    (op === 90n))) {
    return al_wrap((op - 2n));
  } else {
    return -1n;
  }
}

/** Collect the set of copy-source locals that have at least one copy alias in `copies`. */
export function xaObjWasmPpAliasedSrcs(ks: unknown, copies: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    return xaObjWasmPpAliasedSrcs(tail(ks), copies, mapPut(m, (copies.get(head(ks)) ?? null), true));
  }
}

/**
 * Parse one pure push instruction (`i32.const`, `i64.const`, `global.get`, or `local.get != pend`) for set-push-get fusion.
 * Returns `(rest-after-push . emitted-rev-bytes)` or nil.
 */
export function xaObjWasmPpSimplePush(xs: unknown, pend: unknown, lp: unknown): unknown {
  if (((xs === null) || pairp(head(xs)))) {
    return null;
  } else {
    const op = head(xs);
    if (((op === 65n) || (op === 66n) || (op === 35n))) {
      const r = xaObjWasmPpCopyImm(op, tail(xs), cons(op, null));
      return cons(head(r), tail(r));
    } else if ((op === 32n)) {
      const r = xaObjWasmPpUleb(tail(xs), 0n, 1n);
      const src = ((nth(1n, lp)).get(head(r)) ?? null);
      const u = ((src === null) ? head(r) : src);
      if (((head(r) === pend) || (u === pend) || (!(xaObjWasmPpCopyDst(tail(r)) === null)))) {
        return null;
      } else {
        return cons(tail(r), xaObjWasmPpLop(32n, u, null));
      }
    } else {
      return null;
    }
  }
}

/**
 * Match `pend` (unaliased 1-use `local.set pend`) followed by `simple-push; local.get pend; comm/flip-binop`.
 * Rejects any `pend` with copy aliases (`nth 2 lp`) so eliding `local.set pend` can never break alias reads.
 */
export function xaObjWasmPpMatchSpg(xs: unknown, pend: unknown, lp: unknown): unknown {
  if (((pend < 0n) ||
    (!(al_eq(((nth(0n, lp)).get(pend) ?? null), 1n))) ||
    (!(((nth(2n, lp)).get(pend) ?? null) === null)))) {
    return null;
  } else {
    const p = xaObjWasmPpSimplePush(xs, pend, lp);
    if ((p === null)) {
      return null;
    } else {
      const sk1 = xaObjWasmPpSkipDbg(head(p), null);
      const r1 = head(sk1);
      if ((pairp(r1) && (!pairp(head(r1))) && (head(r1) === 32n))) {
        const g = xaObjWasmPpUleb(tail(r1), 0n, 1n);
        const sk2 = xaObjWasmPpSkipDbg(tail(g), tail(sk1));
        const r2 = head(sk2);
        if (((head(g) === pend) && pairp(r2) && (!pairp(head(r2))))) {
          const sw = xaObjWasmPpSwapBinop(head(r2));
          if ((sw >= 0n)) {
            return [tail(r2), sw, xaObjWasmPpRevcat(reverse(tail(sk2)), tail(p))];
          } else {
            return null;
          }
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/**
 * Rewrite a forward body into (body-rev . call-targets). `lp` holds `(gets copies aliased-srcs)`;
 * `lc` is 0 (none), 1 (last op was an invertible comparison), or 2 (last op was i64.extend_i32_{s,u}).
 */
export function xaObjWasmPpRw(xs: unknown, lp: unknown, d: unknown, w: unknown, pend: unknown, lc: unknown, cs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(xaObjWasmPpFlush(pend, acc), cs);
  } else if (pairp(head(xs))) {
    if (al_eq(head(head(xs)), sym("dbg"))) {
      return xaObjWasmPpRw(tail(xs), lp, d, w, pend, lc, cs, cons(head(xs), acc));
    } else {
      return xaObjWasmPpRw(tail(xs), lp, d, w, -1n, 0n, cs, xaObjWasmBrIf(al_wrap((d + al_wrap((w - 1n)))), xaObjWasmPpFlush(pend, acc)));
    }
  } else {
    const spg = xaObjWasmPpMatchSpg(xs, pend, lp);
    if ((!(spg === null))) {
      const sw = nth(1n, spg);
      return xaObjWasmPpRw(nth(0n, spg), lp, d, w, -1n, ((xaObjWasmPpInvCmp(sw) >= 0n) ? 1n : 0n), cs, cons(sw, xaObjWasmPpRevcat(reverse(nth(2n, spg)), acc)));
    } else {
      const op = head(xs);
      if ((op === 32n)) {
        const r = xaObjWasmPpUleb(tail(xs), 0n, 1n);
        const dst = xaObjWasmPpCopyDst(tail(r));
        const src = ((nth(1n, lp)).get(head(r)) ?? null);
        if (((!(dst === null)) && al_eq(((nth(1n, lp)).get(head(dst)) ?? null), head(r)))) {
          return xaObjWasmPpRw(tail(dst), lp, d, w, pend, lc, cs, tail(xaObjWasmPpSkipDbg(tail(r), acc)));
        } else {
          return xaObjWasmPpRwGet(tail(r), ((src === null) ? head(r) : src), lp, d, w, pend, lc, cs, acc);
        }
      } else if (((op === 33n) || (op === 34n))) {
        return xaObjWasmPpRwSet(op, xaObjWasmPpUleb(tail(xs), 0n, 1n), lp, d, w, pend, lc, cs, acc);
      } else if (((op === 69n) && (lc === 1n) && (pend < 0n))) {
        return xaObjWasmPpRw(tail(xs), lp, d, w, -1n, 0n, cs, xaObjWasmPpInvTop(acc));
      } else if (((op === 167n) && (lc === 2n) && (pend < 0n))) {
        return xaObjWasmPpRw(tail(xs), lp, d, w, -1n, 0n, cs, xaObjWasmPpDropTop(acc));
      } else {
        return xaObjWasmPpRwOp(op, tail(xs), lp, d, w, cs, xaObjWasmPpFlush(pend, acc));
      }
    }
  }
}

/** Elide write-only locals while preserving the producer and its stack effect. */
export function xaObjWasmPpRwSet(op: unknown, r: unknown, lp: unknown, d: unknown, w: unknown, pend: unknown, lc: unknown, cs: unknown, acc: unknown): unknown {
  const v = head(r);
  const a = xaObjWasmPpFlush(pend, acc);
  if (((((nth(0n, lp)).get(v) ?? null) === null) && (((nth(2n, lp)).get(v) ?? null) === null))) {
    return xaObjWasmPpRw(tail(r), lp, d, w, -1n, 0n, cs, ((op === 33n) ? xaObjWasmDrop(a) : a));
  } else if ((op === 33n)) {
    return xaObjWasmPpRw(tail(r), lp, d, w, v, ((pend < 0n) ? lc : 0n), cs, a);
  } else {
    return xaObjWasmPpRw(tail(r), lp, d, w, -1n, 0n, cs, xaObjWasmPpLop(34n, v, a));
  }
}

/** Fuse adjacent set/get of the same local, or elide both when no other read (direct or alias) can observe the store. */
export function xaObjWasmPpRwGet(xs: unknown, v: unknown, lp: unknown, d: unknown, w: unknown, pend: unknown, lc: unknown, cs: unknown, acc: unknown): unknown {
  if ((!(v === pend))) {
    return xaObjWasmPpRw(xs, lp, d, w, -1n, 0n, cs, xaObjWasmPpLop(32n, v, xaObjWasmPpFlush(pend, acc)));
  } else if ((al_eq(((nth(0n, lp)).get(v) ?? null), 1n) && (((nth(2n, lp)).get(v) ?? null) === null))) {
    return xaObjWasmPpRw(xs, lp, d, w, -1n, lc, cs, acc);
  } else {
    return xaObjWasmPpRw(xs, lp, d, w, -1n, 0n, cs, xaObjWasmPpLop(34n, v, acc));
  }
}

/** Rewrite one non-local instruction op (immediates in xs) for xa-obj-wasm-pp-rw. */
export function xaObjWasmPpRwOp(op: unknown, xs: unknown, lp: unknown, d: unknown, w: unknown, cs: unknown, acc: unknown): unknown {
  if (((op === 12n) || (op === 13n))) {
    const r = xaObjWasmPpUleb(xs, 0n, 1n);
    return xaObjWasmPpRw(tail(r), lp, d, w, -1n, 0n, cs, xaObjWasmUleb(xaObjWasmPpLbl(head(r), d, w), cons(op, acc)));
  } else if ((op === 14n)) {
    const r = xaObjWasmPpUleb(xs, 0n, 1n);
    const b = xaObjWasmPpBrt(tail(r), al_wrap((head(r) + 1n)), d, w, xaObjWasmUleb(head(r), cons(op, acc)));
    return xaObjWasmPpRw(head(b), lp, d, w, -1n, 0n, cs, tail(b));
  } else if (((op === 16n) || (op === 18n) || (op === 210n))) {
    const r = xaObjWasmPpUleb(xs, 0n, 1n);
    return xaObjWasmPpRw(tail(r), lp, d, w, -1n, 0n, cons(head(r), cs), cons([sym("call"), op, head(r)], acc));
  } else {
    const r = xaObjWasmPpCopyImm(op, xs, cons(op, acc));
    const d2 = ((((op >= 2n) && (op <= 4n)) || (op === 6n)) ? al_wrap((d + 1n)) : ((op === 11n) ? al_wrap((d - 1n)) : d));
    const lc2 = ((xaObjWasmPpInvCmp(op) >= 0n) ? 1n : (((op === 172n) || (op === 173n)) ? 2n : 0n));
    return xaObjWasmPpRw(head(r), lp, d2, w, -1n, lc2, cs, tail(r));
  }
}

/** Opcodes after which the operand stack is polymorphic (unreachable, br, br_table, return, the tail calls, throw). */
export function xaObjWasmPpNoreturnP(op: unknown): unknown {
  return (
    al_bool((op === 0n)) ||
    (
      al_bool((op === 8n)) ||
      (
        al_bool((op === 9n)) ||
        (
          al_bool((op === 12n)) ||
          (
            al_bool((op === 14n)) ||
            (al_bool((op === 15n)) || (al_bool((op === 18n)) || al_bool((op === 19n))))
          )
        )
      )
    )
  );
}

/**
 * Post-process one forward body of a function with np parameters, declared locals (valtypes of indices np, np+1,
 * ...), result valtypes rv and trap function index trap-fn. Returns (list body-rev call-targets locals local-remap):
 * unused locals are dropped and the most used ones take the indices below 128 (one-byte LEB). A body that ends
 * reachable gets an inner result block plus `return` inside the trap block.
 */
export function xaObjWasmPpBody(body: unknown, np: unknown, locals: unknown, rv: unknown, trapFn: unknown): unknown {
  const r = xaObjWasmPpBodyRw(body, np, locals, rv, trapFn);
  const lr = xaObjWasmPpRelocal(head(r), np, locals);
  return [head(r), tail(r), head(lr), tail(lr)];
}

/** Rewrite pass plus trap block wrapper of xa-obj-wasm-pp-body, returning (body-rev . call-targets). */
export function xaObjWasmPpBodyRw(body: unknown, np: unknown, locals: unknown, rv: unknown, trapFn: unknown): unknown {
  const sc = xaObjWasmPpScan(body, new Map(), new Map(), 0n, -1n);
  const copies = (
    (locals === null)
      ? new Map()
      : xaObjWasmPpCopies(body, np, nth(0n, sc), nth(1n, sc), new Map(), new Map(), new Map())
  );
  const ntbr = nth(2n, sc);
  const w = ((ntbr === 0n) ? 0n : (al_truthy(xaObjWasmPpNoreturnP(nth(3n, sc))) ? 1n : 2n));
  const mvChk = (
    ((w === 2n) && (!(rv === null)) && (!(tail(rv) === null)))
      ? (() => { throw new Error("wasm-pp: multi-value return unsupported in trap wrapper"); })()
      : true
  );
  const pre = ((w === 0n) ? null : ((w === 1n) ? xaObjWasmBlock(64n, null) : xaObjWasmBlock(((rv === null) ? 64n : head(rv)), xaObjWasmBlock(64n, null))));
  const aliased = xaObjWasmPpAliasedSrcs(mapKeys(copies), copies, new Map());
  const r = xaObjWasmPpRw(body, [nth(0n, sc), copies, aliased], 0n, w, -1n, 0n, null, pre);
  if ((w === 0n)) {
    return r;
  } else {
    const tail_2 = ((w === 2n) ? xaObjWasmEnd(xaObjWasmReturn(xaObjWasmEnd(head(r)))) : xaObjWasmEnd(head(r)));
    return cons(xaObjWasmUnreachable(cons([sym("call"), 16n, trapFn], tail_2)), cons(trapFn, tail(r)));
  }
}

/** Use counts of the (loc op v) placeholders of a reversed body. */
export function xaObjWasmPpLcount(rev: unknown, m: unknown): unknown {
  if ((rev === null)) {
    return m;
  } else if ((pairp(head(rev)) && al_eq(head(head(rev)), sym("loc")))) {
    return xaObjWasmPpLcount(tail(rev), xaObjWasmPpInc(m, nth(2n, head(rev))));
  } else {
    return xaObjWasmPpLcount(tail(rev), m);
  }
}

/** Sort entries (negated-count index valtype) of the used declared locals from index i. */
export function xaObjWasmPpLents(ls: unknown, i: unknown, cnt: unknown, acc: unknown): unknown {
  if ((ls === null)) {
    return reverse(acc);
  } else {
    const c = (cnt.get(i) ?? null);
    return xaObjWasmPpLents(tail(ls), al_wrap((i + 1n)), cnt, ((c === null) ? acc : cons([al_wrap((0n - c)), i, head(ls)], acc)));
  }
}

/** Re-key entries (k index valtype) by valtype for grouping same-typed locals into one declaration run. */
export function xaObjWasmPpBytype(es: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return reverse(acc);
  } else {
    return xaObjWasmPpBytype(tail(es), cons(cons(nth(2n, head(es)), head(es)), acc));
  }
}

/** Split a list after its first n elements: (prefix . rest). */
export function xaObjWasmPpSplit(xs: unknown, n: unknown, acc: unknown): unknown {
  if (((xs === null) || (n <= 0n))) {
    return cons(reverse(acc), xs);
  } else {
    return xaObjWasmPpSplit(tail(xs), al_wrap((n - 1n)), cons(head(xs), acc));
  }
}

/** Assign indices from next to (type . (k index valtype)) entries: (locals-rev . remap). */
export function xaObjWasmPpLassign(es: unknown, next: unknown, lacc: unknown, m: unknown): unknown {
  if ((es === null)) {
    return cons(lacc, m);
  } else {
    const e = tail(head(es));
    return xaObjWasmPpLassign(tail(es), al_wrap((next + 1n)), cons(nth(2n, e), lacc), mapPut(m, nth(1n, e), next));
  }
}

/**
 * New local declarations and old -> new local index map: used locals only, the (128 - np) most used first (each
 * group sorted by valtype so declarations stay a few runs), parameters unchanged.
 */
export function xaObjWasmPpRelocal(rev: unknown, np: unknown, locals: unknown): unknown {
  const es = xaAirRaSortCar(xaObjWasmPpLents(locals, np, xaObjWasmPpLcount(rev, new Map()), null));
  const sp = xaObjWasmPpSplit(es, al_wrap((128n - np)), null);
  const hot = xaAirRaSortCar(xaObjWasmPpBytype(head(sp), null));
  const cold = xaAirRaSortCar(xaObjWasmPpBytype(tail(sp), null));
  const a1 = xaObjWasmPpLassign(hot, np, null, new Map());
  const a2 = xaObjWasmPpLassign(cold, al_wrap((np + xaObjWasmLen(hot))), head(a1), tail(a1));
  return cons(reverse(head(a2)), tail(a2));
}

/**
 * Turn a post-processed reversed body into forward bytes, renumbering (call op idx) placeholders through remap and
 * (loc op idx) placeholders through the local map lmap (indices it does not hold, the parameters, stay).
 */
export function xaObjWasmPpFix(rev: unknown, remap: unknown, lmap: unknown, out: unknown): unknown {
  if ((rev === null)) {
    return out;
  } else if (pairp(head(rev))) {
    const x = head(rev);
    if (al_eq(head(x), sym("dbg"))) {
      return xaObjWasmPpFix(tail(rev), remap, lmap, out);
    } else {
      const v = nth(2n, x);
      const n = (
        al_eq(head(x), sym("loc"))
          ? (() => {
            const l = (lmap.get(v) ?? null);
            if ((l === null)) {
              return v;
            } else {
              return l;
            }
          })()
          : (remap.get(v) ?? null)
      );
      return xaObjWasmPpFix(tail(rev), remap, lmap, cons(nth(1n, x), xaObjWasmPpRevcat(xaObjWasmUleb(n, null), out)));
    }
  } else {
    return xaObjWasmPpFix(tail(rev), remap, lmap, cons(head(rev), out));
  }
}

/** Convert `(tail-len . src)` markers recorded from end-of-body into exact forward `(rel-off . src)` offsets. */
export function xaObjWasmPpDbgOffs(ds: unknown, total: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return reverse(acc);
  } else {
    return xaObjWasmPpDbgOffs(tail(ds), total, cons(cons(al_wrap((total - head(head(ds)))), tail(head(ds))), acc));
  }
}

/**
 * Like `xa-obj-wasm-pp-fix`, returning `(list forward-bytes exact-dbg-rows (cons total-bytes local-uses-map))`
 * with zero `(dbg src)` markers left in bytes and exact `(op tlen-start tlen-end)` access spans per final local.
 */
export function xaObjWasmPpFixDbg(rev: unknown, remap: unknown, lmap: unknown, out: unknown, tlen: unknown, ds: unknown, luse: unknown): unknown {
  if ((rev === null)) {
    return [out, xaObjWasmPpDbgOffs(ds, tlen, null), cons(tlen, luse)];
  } else if (pairp(head(rev))) {
    const x = head(rev);
    if (al_eq(head(x), sym("dbg"))) {
      return xaObjWasmPpFixDbg(tail(rev), remap, lmap, out, tlen, cons(cons(tlen, nth(1n, x)), ds), luse);
    } else {
      const isLoc = al_eq(head(x), sym("loc"));
      const v = nth(2n, x);
      const n = (
        al_truthy(isLoc)
          ? (() => {
            const l = (lmap.get(v) ?? null);
            if ((l === null)) {
              return v;
            } else {
              return l;
            }
          })()
          : (remap.get(v) ?? null)
      );
      const ub = xaObjWasmUleb(n, null);
      const tlen1 = al_wrap((tlen + al_wrap((1n + xaObjWasmLen(ub)))));
      const luse1 = (
        al_truthy(isLoc)
          ? mapPut(luse, n, cons([nth(1n, x), tlen1, tlen], (luse.get(n) ?? null)))
          : luse
      );
      return xaObjWasmPpFixDbg(tail(rev), remap, lmap, cons(nth(1n, x), xaObjWasmPpRevcat(ub, out)), tlen1, ds, luse1);
    }
  } else {
    return xaObjWasmPpFixDbg(tail(rev), remap, lmap, cons(head(rev), out), al_wrap((tlen + 1n)), ds, luse);
  }
}

/** Prepend the reverse of xs onto acc. */
export function xaObjWasmPpRevcat(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaObjWasmPpRevcat(tail(xs), cons(head(xs), acc));
  }
}

/** Map function index -> call targets of post-processed funcs (typeidx locals body-rev targets) starting at nimp. */
export function xaObjWasmPpCallmap(fs: unknown, i: unknown, m: unknown): unknown {
  if ((fs === null)) {
    return m;
  } else {
    return xaObjWasmPpCallmap(tail(fs), al_wrap((i + 1n)), mapPut(m, i, nth(3n, head(fs))));
  }
}

/** Mark every function index reachable from the worklist through the call map. */
export function xaObjWasmPpReach(work: unknown, cm: unknown, seen: unknown): unknown {
  if ((work === null)) {
    return seen;
  } else if ((!((seen.get(head(work)) ?? null) === null))) {
    return xaObjWasmPpReach(tail(work), cm, seen);
  } else {
    return xaObjWasmPpReach(xaAppendFast((cm.get(head(work)) ?? null), tail(work)), cm, mapPut(seen, head(work), true));
  }
}

/** Identity index map for the nimp imported functions. */
export function xaObjWasmPpImpMap(i: unknown, n: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaObjWasmPpImpMap(al_wrap((i + 1n)), n, mapPut(m, i, i));
  }
}

/** Assign consecutive new indices (from next) to the reachable functions, returning the old -> new map. */
export function xaObjWasmPpRenum(fs: unknown, i: unknown, next: unknown, seen: unknown, m: unknown): unknown {
  if ((fs === null)) {
    return m;
  } else if (((seen.get(i) ?? null) === null)) {
    return xaObjWasmPpRenum(tail(fs), al_wrap((i + 1n)), next, seen, m);
  } else {
    return xaObjWasmPpRenum(tail(fs), al_wrap((i + 1n)), al_wrap((next + 1n)), seen, mapPut(m, i, next));
  }
}

/**
 * Final encoder funcs (typeidx locals body) of the reachable functions (typeidx locals body-rev targets local-map),
 * in index order.
 */
export function xaObjWasmPpKeep(fs: unknown, i: unknown, seen: unknown, remap: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else if (((seen.get(i) ?? null) === null)) {
    return xaObjWasmPpKeep(tail(fs), al_wrap((i + 1n)), seen, remap, acc);
  } else {
    const f = head(fs);
    return xaObjWasmPpKeep(tail(fs), al_wrap((i + 1n)), seen, remap, cons([nth(0n, f), nth(1n, f), xaObjWasmPpFix(nth(2n, f), remap, nth(4n, f), null)], acc));
  }
}

/** Accumulate call-site counts of targets `ts` into `m`. */
export function xaObjWasmPpAddCalls(ts: unknown, m: unknown): unknown {
  if ((ts === null)) {
    return m;
  } else {
    return xaObjWasmPpAddCalls(tail(ts), xaObjWasmPpInc(m, head(ts)));
  }
}

/** Count total call occurrences to every function across all reachable bodies in `fs`. */
export function xaObjWasmPpCallCounts(fs: unknown, i: unknown, seen: unknown, m: unknown): unknown {
  if ((fs === null)) {
    return m;
  } else if (((seen.get(i) ?? null) === null)) {
    return xaObjWasmPpCallCounts(tail(fs), al_wrap((i + 1n)), seen, m);
  } else {
    return xaObjWasmPpCallCounts(tail(fs), al_wrap((i + 1n)), seen, xaObjWasmPpAddCalls(nth(3n, head(fs)), m));
  }
}

/** Collect `(neg-call-count . (old-idx . fn-rec))` pairs for reachable functions so hot callees get 1-byte indices. */
export function xaObjWasmPpHotEnts(fs: unknown, i: unknown, seen: unknown, cnts: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else if (((seen.get(i) ?? null) === null)) {
    return xaObjWasmPpHotEnts(tail(fs), al_wrap((i + 1n)), seen, cnts, acc);
  } else {
    const c = (() => {
      const v = (cnts.get(i) ?? null);
      if ((v === null)) {
        return 0n;
      } else {
        return v;
      }
    })();
    return xaObjWasmPpHotEnts(tail(fs), al_wrap((i + 1n)), seen, cnts, cons(cons(al_wrap((0n - c)), cons(i, head(fs))), acc));
  }
}

/** Assign consecutive new indices from `next` to sorted `(neg-cnt . (old-idx . fn-rec))` entries. */
export function xaObjWasmPpHotRenum(es: unknown, next: unknown, m: unknown): unknown {
  if ((es === null)) {
    return m;
  } else {
    return xaObjWasmPpHotRenum(tail(es), al_wrap((next + 1n)), mapPut(m, head(tail(head(es))), next));
  }
}

/** Materialize sorted surviving functions in their final index order, renumbering calls and locals. */
export function xaObjWasmPpHotKeep(es: unknown, remap: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return reverse(acc);
  } else {
    const f = tail(tail(head(es)));
    return xaObjWasmPpHotKeep(tail(es), remap, cons([nth(0n, f), nth(1n, f), xaObjWasmPpFix(nth(2n, f), remap, nth(4n, f), null)], acc));
  }
}

/** Compare two `(neg-cnt . (old-idx . fn-rec))` entries deterministically by `(neg-cnt, old-idx)` ascending. */
export function xaObjWasmPpHotLt(a: unknown, b: unknown): unknown {
  return (
    al_bool((head(a) < head(b))) ||
    (al_bool((head(a) === head(b))) && al_bool((head(tail(a)) < head(tail(b)))))
  );
}

/** Merge two sorted hot-entry lists preserving `(neg-cnt, old-idx)` order. */
export function xaObjWasmPpHotMerge(a: unknown, b: unknown, acc: unknown): unknown {
  if ((a === null)) {
    return xaObjWasmPpRevcat(b, acc);
  } else if ((b === null)) {
    return xaObjWasmPpRevcat(a, acc);
  } else if (al_truthy(xaObjWasmPpHotLt(head(a), head(b)))) {
    return xaObjWasmPpHotMerge(tail(a), b, cons(head(a), acc));
  } else {
    return xaObjWasmPpHotMerge(a, tail(b), cons(head(b), acc));
  }
}

/** Wrap each entry as a 1-element sorted run for tail-recursive bottom-up merge sort. */
export function xaObjWasmPpHotRuns(es: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return acc;
  } else {
    return xaObjWasmPpHotRuns(tail(es), cons([head(es)], acc));
  }
}

/** Merge adjacent sorted run pairs in one tail-recursive pass. */
export function xaObjWasmPpHotPass(runs: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return acc;
  } else if ((tail(runs) === null)) {
    return cons(head(runs), acc);
  } else {
    return xaObjWasmPpHotPass(tail(tail(runs)), cons(reverse(xaObjWasmPpHotMerge(head(runs), head(tail(runs)), null)), acc));
  }
}

/** Repeatedly merge sorted runs until one sorted list remains (100% tail-recursive, Stage-0 safe). */
export function xaObjWasmPpHotFold(runs: unknown): unknown {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xaObjWasmPpHotFold(xaObjWasmPpHotPass(runs, null));
  }
}

/** Deterministic tail-recursive merge sort of `(neg-cnt . (old-idx . fn-rec))` by `(neg-cnt, old-idx)` ascending. */
export function xaObjWasmPpSortHot(es: unknown): unknown {
  return xaObjWasmPpHotFold(xaObjWasmPpHotRuns(es, null));
}

/**
 * Drop every defined function that the roots (exported, table and start function indices) cannot reach. Returns
 * (funcs . remap): encoder funcs plus the old -> new function index map (imports keep their indices). When more
 * than 128 functions survive, sort by `(neg-call-count, old-index)` so hot callees take 1-byte LEB indices.
 */
export function xaObjWasmPpShake(fs: unknown, nimp: unknown, roots: unknown): unknown {
  const seen = xaObjWasmPpReach(roots, xaObjWasmPpCallmap(fs, nimp, new Map()), new Map());
  const impM = xaObjWasmPpImpMap(0n, nimp, new Map());
  if ((al_wrap((nimp + al_len(seen))) <= 128n)) {
    const remap = xaObjWasmPpRenum(fs, nimp, nimp, seen, impM);
    return cons(xaObjWasmPpKeep(fs, nimp, seen, remap, null), remap);
  } else {
    const cnts = xaObjWasmPpCallCounts(fs, nimp, seen, new Map());
    const sorted = xaObjWasmPpSortHot(xaObjWasmPpHotEnts(fs, nimp, seen, cnts, null));
    const remap = xaObjWasmPpHotRenum(sorted, nimp, impM);
    return cons(xaObjWasmPpHotKeep(sorted, remap, null), remap);
  }
}

/** Like `xa-obj-wasm-pp-keep`, returning `(list funcs-fwd exact-dbg-rows-fwd lmaps-fwd)`. */
export function xaObjWasmPpKeepDbg(fs: unknown, i: unknown, seen: unknown, remap: unknown, acc: unknown, dacc: unknown, lacc: unknown): unknown {
  if ((fs === null)) {
    return [reverse(acc), reverse(dacc), reverse(lacc)];
  } else if (((seen.get(i) ?? null) === null)) {
    return xaObjWasmPpKeepDbg(tail(fs), al_wrap((i + 1n)), seen, remap, acc, dacc, lacc);
  } else {
    const f = head(fs);
    const fxr = xaObjWasmPpFixDbg(nth(2n, f), remap, nth(4n, f), null, 0n, null, new Map());
    return xaObjWasmPpKeepDbg(tail(fs), al_wrap((i + 1n)), seen, remap, cons([nth(0n, f), nth(1n, f), nth(0n, fxr)], acc), cons(nth(1n, fxr), dacc), cons(cons(nth(4n, f), nth(2n, fxr)), lacc));
  }
}

/** Like `xa-obj-wasm-pp-hot-keep`, returning `(list funcs-fwd exact-dbg-rows-fwd lmaps-fwd)`. */
export function xaObjWasmPpHotKeepDbg(es: unknown, remap: unknown, acc: unknown, dacc: unknown, lacc: unknown): unknown {
  if ((es === null)) {
    return [reverse(acc), reverse(dacc), reverse(lacc)];
  } else {
    const f = tail(tail(head(es)));
    const fxr = xaObjWasmPpFixDbg(nth(2n, f), remap, nth(4n, f), null, 0n, null, new Map());
    return xaObjWasmPpHotKeepDbg(tail(es), remap, cons([nth(0n, f), nth(1n, f), nth(0n, fxr)], acc), cons(nth(1n, fxr), dacc), cons(cons(nth(4n, f), nth(2n, fxr)), lacc));
  }
}

/** Like `xa-obj-wasm-pp-shake`, returning `(list funcs remap exact-dbg-rows lmaps)` with exact post-shake byte offsets. */
export function xaObjWasmPpShakeDbg(fs: unknown, nimp: unknown, roots: unknown): unknown {
  const seen = xaObjWasmPpReach(roots, xaObjWasmPpCallmap(fs, nimp, new Map()), new Map());
  const impM = xaObjWasmPpImpMap(0n, nimp, new Map());
  if ((al_wrap((nimp + al_len(seen))) <= 128n)) {
    const remap = xaObjWasmPpRenum(fs, nimp, nimp, seen, impM);
    const kr = xaObjWasmPpKeepDbg(fs, nimp, seen, remap, null, null, null);
    return [nth(0n, kr), remap, nth(1n, kr), nth(2n, kr)];
  } else {
    const cnts = xaObjWasmPpCallCounts(fs, nimp, seen, new Map());
    const sorted = xaObjWasmPpSortHot(xaObjWasmPpHotEnts(fs, nimp, seen, cnts, null));
    const remap = xaObjWasmPpHotRenum(sorted, nimp, impM);
    const kr = xaObjWasmPpHotKeepDbg(sorted, remap, null, null, null);
    return [nth(0n, kr), remap, nth(1n, kr), nth(2n, kr)];
  }
}

/** Record per-user-function Wasm local map, local types, param types, `dbg-locals`, and `ipa-owner` on `mc` under `-g`. */
export function xaObjWasmRecDbgVmap(mc: unknown, rtP: unknown, nm: unknown, fn: unknown, fx_2: unknown, pv: unknown): unknown {
  if ((al_truthy(rtP) || (xaBeWasmO(mc, "dbg") === null))) {
    return mc;
  } else {
    const vm0 = (mc.get("dbg-vmaps") ?? null);
    const attrs = xaAirFnAttrs(fn);
    const dl = xaAirVGetAttr(attrs, "dbg-locals");
    const ioa = xaAirVGetAttr(attrs, "ipa-owner");
    const __th_1 = ((pairp(ioa) && stringp(tail(ioa))) ? tail(ioa) : null);
    const __th_2 = [(fx_2.get("loc") ?? null), (fx_2.get("lvt") ?? null), pv, (pairp(dl) ? tail(dl) : null), __th_1];
    const __th_3 = mapPut((mapp(vm0) ? vm0 : new Map()), al_str(nm), __th_2);
    return mapPut(mc, "dbg-vmaps", __th_3);
  }
}

/** Map final user function index -> t for original user range `[i, end)` through `remap`. */
// local
function xaObjWasmDwUserSet(i: unknown, end: unknown, remap: unknown, m: unknown): unknown {
  if ((i >= end)) {
    return m;
  } else {
    const ni = (remap.get(i) ?? null);
    return xaObjWasmDwUserSet(al_wrap((i + 1n)), end, remap, ((ni === null) ? m : mapPut(m, ni, true)));
  }
}

/** Look up `(file . line)` for Wasm debug function name `nm` in source scan `lmap`. */
// local
function xaObjWasmDwFl(nm: unknown, lmap: unknown): unknown {
  const k = xaDwLineKey(nm);
  const h = (lmap.get(nm) ?? null);
  if ((h === null)) {
    return (lmap.get(k) ?? null);
  } else {
    return h;
  }
}

/** Build DWARF subprogram records `(list name file line low sz stmts lmap luse disp-name)` for resolved user functions. */
// local
function xaObjWasmDwSubs(spans: unknown, names: unknown, drows: unknown, lmaps: unknown, userSet: unknown, lmap: unknown, dbgVmaps: unknown, idx: unknown, acc: unknown): unknown {
  if ((spans === null)) {
    return reverse(acc);
  } else {
    const sp = head(spans);
    const low = head(sp);
    const sz = tail(sp);
    const nm = (pairp(names) ? head(names) : null);
    const stmts = (pairp(drows) ? head(drows) : null);
    const lmRec = (pairp(lmaps) ? head(lmaps) : null);
    const lm = (pairp(lmRec) ? head(lmRec) : null);
    const luse = (pairp(lmRec) ? tail(lmRec) : null);
    const vmr = ((stringp(nm) && mapp(dbgVmaps)) ? (dbgVmaps.get(nm) ?? null) : null);
    const own = ((vecp(vmr) && (al_len(vmr) > 4n) && stringp(al_at(vmr, 4n))) ? al_at(vmr, 4n) : null);
    const dnm = (stringp(own) ? own : (stringp(nm) ? xaDwStripTwin(nm) : nm));
    const fl = (
      ((!((userSet.get(idx) ?? null) === null)) && stringp(dnm) && (sz > 0n))
        ? xaObjWasmDwFl(dnm, lmap)
        : null
    );
    return xaObjWasmDwSubs(tail(spans), (pairp(names) ? tail(names) : null), (pairp(drows) ? tail(drows) : null), (pairp(lmaps) ? tail(lmaps) : null), userSet, lmap, dbgVmaps, al_wrap((idx + 1n)), ((fl === null) ? acc : cons([nm, head(fl), tail(fl), low, sz, stmts, lm, luse, dnm], acc)));
  }
}

/** Compute `(cons min-low max-end)` across subprogram records `subs`. */
// local
function xaObjWasmDwBounds(subs: unknown, lo: unknown, hi: unknown): unknown {
  if ((subs === null)) {
    return cons(lo, hi);
  } else {
    const s = head(subs);
    const a = nth(3n, s);
    const b = al_wrap((a + nth(4n, s)));
    return xaObjWasmDwBounds(tail(subs), ((a < lo) ? a : lo), ((b > hi) ? b : hi));
  }
}

/** DWARF v4 `.debug_abbrev` for WebAssembly (`addr_size = 4`, params/locals via `DW_OP_WASM_location`, inlines, structs). */
// local
function xaObjWasmDwAbbrev(): unknown {
  return xaDwcBytes(
    reverse(
      [
        1n,
        17n,
        1n,
        37n,
        14n,
        19n,
        5n,
        3n,
        14n,
        27n,
        14n,
        16n,
        23n,
        17n,
        1n,
        18n,
        6n,
        0n,
        0n,
        2n,
        46n,
        0n,
        3n,
        14n,
        58n,
        6n,
        59n,
        6n,
        17n,
        1n,
        18n,
        6n,
        0n,
        0n,
        3n,
        46n,
        1n,
        3n,
        14n,
        58n,
        6n,
        59n,
        6n,
        17n,
        1n,
        18n,
        6n,
        0n,
        0n,
        4n,
        36n,
        0n,
        3n,
        14n,
        62n,
        11n,
        11n,
        11n,
        0n,
        0n,
        5n,
        5n,
        0n,
        3n,
        14n,
        73n,
        19n,
        2n,
        24n,
        0n,
        0n,
        6n,
        52n,
        0n,
        3n,
        14n,
        58n,
        15n,
        59n,
        15n,
        73n,
        19n,
        2n,
        24n,
        0n,
        0n,
        7n,
        46n,
        0n,
        3n,
        14n,
        58n,
        15n,
        59n,
        15n,
        32n,
        11n,
        0n,
        0n,
        8n,
        29n,
        0n,
        49n,
        19n,
        17n,
        1n,
        18n,
        6n,
        88n,
        15n,
        89n,
        15n,
        0n,
        0n,
        9n,
        29n,
        1n,
        49n,
        19n,
        17n,
        1n,
        18n,
        6n,
        88n,
        15n,
        89n,
        15n,
        0n,
        0n,
        10n,
        19n,
        1n,
        3n,
        14n,
        11n,
        15n,
        0n,
        0n,
        11n,
        13n,
        0n,
        3n,
        14n,
        73n,
        19n,
        56n,
        15n,
        0n,
        0n,
        12n,
        15n,
        0n,
        11n,
        11n,
        73n,
        19n,
        0n,
        0n,
        13n,
        11n,
        1n,
        17n,
        1n,
        18n,
        6n,
        0n,
        0n,
        0n
      ]
    )
  );
}

/** Encode `DW_OP_WASM_location 0x00 <uleb128 idx>, DW_OP_stack_value` as a `DW_FORM_exprloc` byte string. */
// local
function xaObjWasmDwLocExpr(idx: unknown): unknown {
  const e = xaDwJoin([xaDwU8(237n), xaDwU8(0n), xaDwUleb(idx), xaDwU8(159n)]);
  return (xaDwUleb(al_len(e)) + e);
}

/** Emit one Wasm DWARF base type (abbrev 4) into `st`, returning `(bytes . st1)`. */
// local
function xaObjWasmDwOneBt(name: unknown, enc: unknown, sz: unknown, st: unknown): unknown {
  const sr = xaDwStrtabAdd(name, st);
  return cons(xaDwJoin([xaDwU8(4n), xaDwU32(head(sr)), xaDwU8(enc), xaDwU8(sz)]), tail(sr));
}

/** Emit the four Wasm base types (`aln_value`, `i64`, `f64`, `b1`) from CU offset `off`: `#(bytes ty-map st1)`. */
// local
function xaObjWasmDwBaseTypes(off: unknown, st: unknown): unknown {
  const r0 = xaObjWasmDwOneBt("aln_value", 5n, 8n, st);
  const o1 = al_wrap((off + 7n));
  const r1 = xaObjWasmDwOneBt("i64", 5n, 8n, tail(r0));
  const o2 = al_wrap((o1 + 7n));
  const r2 = xaObjWasmDwOneBt("f64", 4n, 8n, tail(r1));
  const o3 = al_wrap((o2 + 7n));
  const r3 = xaObjWasmDwOneBt("b1", 2n, 1n, tail(r2));
  const tm = mapPut(mapPut(mapPut(mapPut(new Map(), "val", off), "i64", o1), "f64", o2), "b1", o3);
  return [xaDwJoin([head(r0), head(r1), head(r2), head(r3)]), tm, tail(r3)];
}

/** Emit Wasm `DW_TAG_member` DIEs (abbrev 11) for struct fields `fs`: `(bytes . st1)`. */
// local
function xaObjWasmDwMembers(fs: unknown, tyMap: unknown, st: unknown, parts: unknown): unknown {
  if ((fs === null)) {
    return cons(xaDwJoin(reverse(parts)), st);
  } else {
    const f = head(fs);
    const sr = xaDwStrtabAdd(al_at(f, 0n), st);
    const t0 = (tyMap.get(al_at(f, 1n)) ?? null);
    const ty = (numberp(t0) ? t0 : (tyMap.get("val") ?? null));
    const die = xaDwJoin([xaDwU8(11n), xaDwU32(head(sr)), xaDwU32(ty), xaDwUleb(al_at(f, 2n))]);
    return xaObjWasmDwMembers(tail(fs), tyMap, tail(sr), cons(die, parts));
  }
}

/** Emit Wasm `DW_TAG_structure_type` + `DW_TAG_member` + `DW_TAG_pointer_type` DIEs: `#(bytes ty-map1 st1)`. */
// local
function xaObjWasmDwStructs(specs: unknown, tyMap: unknown, off: unknown, st: unknown, parts: unknown): unknown {
  if ((specs === null)) {
    return [xaDwJoin(reverse(parts)), tyMap, st];
  } else {
    const sp = head(specs);
    const sr = xaDwStrtabAdd(al_at(sp, 0n), st);
    const head_2 = xaDwJoin([xaDwU8(10n), xaDwU32(head(sr)), xaDwUleb(al_at(sp, 2n))]);
    const mr = xaObjWasmDwMembers(al_at(sp, 3n), tyMap, tail(sr), null);
    const sdie = xaDwJoin([head_2, head(mr), xaDwU8(0n)]);
    const slen = al_len(sdie);
    const poff = al_wrap((off + slen));
    const pdie = xaDwJoin([xaDwU8(12n), xaDwU8(4n), xaDwU32(off)]);
    const tlen = al_wrap((slen + al_len(pdie)));
    return xaObjWasmDwStructs(tail(specs), mapPut(tyMap, al_at(sp, 1n), poff), al_wrap((off + tlen)), tail(mr), cons(pdie, cons(sdie, parts)));
  }
}

/** Emit Wasm abstract `DW_TAG_subprogram` DIEs (abbrev 7) for inlined `callees`: `#(bytes abs-map st1)`. */
// local
function xaObjWasmDwAbsSubs(callees: unknown, lmap: unknown, off: unknown, st: unknown, parts: unknown, m: unknown): unknown {
  if ((callees === null)) {
    return [xaDwJoin(reverse(parts)), m, st];
  } else {
    const nm = head(callees);
    const fl = (mapp(lmap) ? xaDwGet2(lmap, nm, xaDwLineKey(nm)) : null);
    const file = (pairp(fl) ? head(fl) : 1n);
    const line = (pairp(fl) ? tail(fl) : 1n);
    const sr = xaDwStrtabAdd(nm, st);
    const die = xaDwJoin([xaDwU8(7n), xaDwU32(head(sr)), xaDwUleb(file), xaDwUleb(line), xaDwU8(1n)]);
    return xaObjWasmDwAbsSubs(tail(callees), lmap, al_wrap((off + al_len(die))), tail(sr), cons(die, parts), mapPut(m, nm, off));
  }
}

/** Build `#(abs-lo abs-hi chain)` segments for inline tree construction from one Wasm function's `(rel-off . src)` rows. */
// local
function xaObjWasmDwInlSegs(stmts: unknown, low: unknown, sz: unknown, acc: unknown): unknown {
  if ((stmts === null)) {
    return reverse(acc);
  } else {
    const r = head(stmts);
    const rest = tail(stmts);
    const ro = head(r);
    const ch = xaDwsSrcChain(tail(r));
    const nxt = ((pairp(rest) && (head(head(rest)) < sz)) ? head(head(rest)) : sz);
    return xaObjWasmDwInlSegs(rest, low, sz, (((ro >= 0n) && (ro < nxt)) ? cons([al_wrap((low + ro)), al_wrap((low + nxt)), ch], acc) : acc));
  }
}

/** Build map `sub-low -> inline-tree-nodes` across all Wasm user subprograms `subs`. */
// local
function xaObjWasmDwInlm(subs: unknown, m: unknown): unknown {
  if ((subs === null)) {
    return m;
  } else {
    const s = head(subs);
    const low = nth(3n, s);
    const segs = xaObjWasmDwInlSegs(nth(5n, s), low, nth(4n, s), null);
    const nodes = ((segs === null) ? null : xaDwsInlBuildLevel(segs, 0n, null));
    return xaObjWasmDwInlm(tail(subs), ((nodes === null) ? m : mapPut(m, low, nodes)));
  }
}

/** Mutual helper for nested Wasm `DW_TAG_inlined_subroutine` DIEs (32-bit `low_pc` / `high_pc`). */
// local
function xaObjWasmDwInlDiesKids(kids: unknown, absMap: unknown): unknown {
  return xaObjWasmDwInlDies(kids, absMap, null);
}

/** Encode Wasm `DW_TAG_inlined_subroutine` DIEs (abbrevs 8/9, 32-bit PCs) for inline tree `nodes`. */
// local
function xaObjWasmDwInlDies(nodes: unknown, absMap: unknown, acc: unknown): unknown {
  if ((nodes === null)) {
    return xaDwJoin(reverse(acc));
  } else {
    const nd = head(nodes);
    const aoff = (absMap.get(al_at(nd, 0n)) ?? null);
    const kids = al_at(nd, 5n);
    const cf = ((al_at(nd, 1n) > 0n) ? al_at(nd, 1n) : 1n);
    const cl = ((al_at(nd, 2n) > 0n) ? al_at(nd, 2n) : 1n);
    const lo = al_at(nd, 3n);
    const hi = al_at(nd, 4n);
    if (((!numberp(aoff)) || (lo >= hi))) {
      return xaObjWasmDwInlDies(tail(nodes), absMap, acc);
    } else {
      return xaObjWasmDwInlDies(tail(nodes), absMap, cons(
        (
          (kids === null)
            ? xaDwJoin([xaDwU8(8n), xaDwU32(aoff), xaDwU32(lo), xaDwU32(al_wrap((hi - lo))), xaDwUleb(cf), xaDwUleb(cl)])
            : xaDwJoin(
              [
                xaDwU8(9n),
                xaDwU32(aoff),
                xaDwU32(lo),
                xaDwU32(al_wrap((hi - lo))),
                xaDwUleb(cf),
                xaDwUleb(cl),
                xaObjWasmDwInlDiesKids(kids, absMap),
                xaDwU8(0n)
              ]
            )
        ),
        acc
      ));
    }
  }
}

/**
 * Emit Wasm `DW_TAG_formal_parameter` DIEs (abbrev 5) for parameter names `pnames` at Wasm locals `k..`: `(bytes . st1)`.
 * Wasm32 Alien values are 64-bit tagged `i64` words (or unboxed `f64`), so parameters stay typed `aln_value`/`f64`
 * to match the Wasm local's exact width while compound `DW_TAG_structure_type` DIEs live in the CU.
 */
// local
function xaObjWasmDwParamDies(pnames: unknown, pv: unknown, k: unknown, tyMap: unknown, st: unknown, acc: unknown): unknown {
  if (((pnames === null) || (pv === null))) {
    return cons(xaDwJoin(reverse(acc)), st);
  } else {
    const sr = xaDwStrtabAdd(head(pnames), st);
    const tk = ((head(pv) === 124n) ? "f64" : "val");
    const t0 = (tyMap.get(tk) ?? null);
    const ty = (numberp(t0) ? t0 : (tyMap.get("val") ?? null));
    const die = xaDwJoin([xaDwU8(5n), xaDwU32(head(sr)), xaDwU32(ty), xaObjWasmDwLocExpr(k)]);
    return xaObjWasmDwParamDies(tail(pnames), tail(pv), al_wrap((k + 1n)), tyMap, tail(sr), cons(die, acc));
  }
}

/** Map AIR/Wasm local type `vty` and Wasm value type `lvt` to a DWARF type-map key. */
// local
function xaObjWasmDwVty(vty: unknown, lvt: unknown): unknown {
  if ((al_equal(vty, "f64") || al_equal(lvt, "f64"))) {
    return "f64";
  } else if ((al_equal(vty, "i64") || al_equal(lvt, "i64"))) {
    return "i64";
  } else if ((al_equal(vty, "b1") || al_equal(lvt, "b1"))) {
    return "b1";
  } else {
    return "val";
  }
}

/** Earliest statement relative offset `ro` in `stmts` matching `(f . l)` within `[0, sz)`, or nil. */
// local
function xaObjWasmDwDeclRel(stmts: unknown, f: unknown, l: unknown, sz: unknown): unknown {
  if ((stmts === null)) {
    return null;
  } else {
    const r = head(stmts);
    const ro = head(r);
    const src = tail(r);
    if (((ro >= 0n) && (ro < sz) && (xaDwsSrcFile(src) === f) && (xaDwsSrcLine(src) === l))) {
      return ro;
    } else {
      return xaObjWasmDwDeclRel(tail(stmts), f, l, sz);
    }
  }
}

/** Count defining `local.set` (33) / `local.tee` (34) records in `recs`. */
// local
function xaObjWasmDwDefCount(recs: unknown, cnt: unknown): unknown {
  if ((recs === null)) {
    return cnt;
  } else {
    const op = nth(0n, head(recs));
    return xaObjWasmDwDefCount(tail(recs), (((op === 33n) || (op === 34n)) ? al_wrap((cnt + 1n)) : cnt));
  }
}

/**
 * Extract `(list def-end last-end next-redef-start-or-nil)` for the first definition of a Wasm local at/after
 * `min-rel` in ascending `(op tlen1 tlen)` records `recs`, stopping before any subsequent redefinition (slot reuse).
 */
// local
function xaObjWasmDwLspanFrom(recs: unknown, total: unknown, minRel: unknown, defEnd: unknown, lastEnd: unknown): unknown {
  if ((recs === null)) {
    if (numberp(defEnd)) {
      return [defEnd, lastEnd, null];
    } else {
      return null;
    }
  } else {
    const r = head(recs);
    const op = nth(0n, r);
    const ost = al_wrap((total - nth(1n, r)));
    const oend = al_wrap((total - nth(2n, r)));
    const isDef = (al_bool((op === 33n)) || al_bool((op === 34n)));
    if ((defEnd === null)) {
      if ((al_truthy(isDef) && (ost >= minRel))) {
        return xaObjWasmDwLspanFrom(tail(recs), total, minRel, oend, oend);
      } else {
        return xaObjWasmDwLspanFrom(tail(recs), total, minRel, null, null);
      }
    } else if (al_truthy(isDef)) {
      return [defEnd, lastEnd, ost];
    } else {
      return xaObjWasmDwLspanFrom(tail(recs), total, minRel, defEnd, oend);
    }
  }
}

/** Earliest statement offset `ro` in `stmts` at/after `bound` (strictly after when `strict`) within `sz`, else `sz`. */
// local
function xaObjWasmDwNextStmt(stmts: unknown, bound: unknown, strict: unknown, sz: unknown): unknown {
  if ((stmts === null)) {
    return sz;
  } else {
    const ro = head(head(stmts));
    if (((ro <= sz) && al_truthy((al_truthy(strict) ? al_bool((ro > bound)) : al_bool((ro >= bound)))))) {
      return ro;
    } else {
      return xaObjWasmDwNextStmt(tail(stmts), bound, strict, sz);
    }
  }
}

/** Clamp upper relative bound `hi` before any instruction in `recs` starting at/after `bound`. */
// local
function xaObjWasmDwClampRecs(recs: unknown, total: unknown, bound: unknown, strict: unknown, hi: unknown): unknown {
  if ((recs === null)) {
    return hi;
  } else {
    const ost = al_wrap((total - nth(1n, head(recs))));
    if (((ost < hi) &&
      al_truthy((al_truthy(strict) ? al_bool((ost > bound)) : al_bool((ost >= bound)))))) {
      return xaObjWasmDwClampRecs(tail(recs), total, bound, strict, ost);
    } else {
      return xaObjWasmDwClampRecs(tail(recs), total, bound, strict, hi);
    }
  }
}

/** Clamp `hi` before any post-inner access to another local (outer or sibling) sharing the same source name. */
// local
function xaObjWasmDwClampOthers(fins: unknown, fin: unknown, luseM: unknown, total: unknown, bound: unknown, strict: unknown, hi: unknown): unknown {
  if ((fins === null)) {
    return hi;
  } else {
    const ofin = head(fins);
    const hi1 = (
      (ofin === fin)
        ? hi
        : xaObjWasmDwClampRecs((luseM.get(ofin) ?? null), total, bound, strict, hi)
    );
    return xaObjWasmDwClampOthers(tail(fins), fin, luseM, total, bound, strict, hi1);
  }
}

/**
 * Compute exact non-overlapping `[lo-rel, hi-rel)` lexical-block span for shadowed local `fin` declared at `(f . l)`,
 * handling Wasm local-slot reuse across siblings and failing closed (nil) when unanchorable.
 */
// local
function xaObjWasmDwShadowSpan(fin: unknown, f: unknown, l: unknown, sameFins: unknown, luse: unknown, stmts: unknown, sz: unknown): unknown {
  if (((!pairp(luse)) || (!mapp(tail(luse))))) {
    return null;
  } else {
    const total = head(luse);
    const luseM = tail(luse);
    const recs = (luseM.get(fin) ?? null);
    const drel = xaObjWasmDwDeclRel(stmts, f, l, sz);
    const minRel = (numberp(drel) ? drel : ((xaObjWasmDwDefCount(recs, 0n) === 1n) ? 0n : -1n));
    if ((minRel < 0n)) {
      return null;
    } else {
      const sp = xaObjWasmDwLspanFrom(recs, total, minRel, null, null);
      if ((sp === null)) {
        return null;
      } else {
        const defEnd = nth(0n, sp);
        const lastEnd = nth(1n, sp);
        const redef = nth(2n, sp);
        const strict = al_bool((lastEnd === defEnd));
        const hi0 = xaObjWasmDwNextStmt(stmts, lastEnd, strict, sz);
        const hi1 = ((numberp(redef) && (redef < hi0)) ? redef : hi0);
        const hi = xaObjWasmDwClampOthers(sameFins, fin, luseM, total, lastEnd, strict, hi1);
        if (((defEnd >= 0n) && (hi > defEnd) && (hi <= sz))) {
          return cons(defEnd, hi);
        } else {
          return null;
        }
      }
    }
  }
}

/** Look up final Wasm local index for `dbg-locals` entry `d`, falling back to its slot-4 unboxed/alias SSA var. */
// local
function xaObjWasmDwResolveFin(d: unknown, vmap: unknown, lmap: unknown, np: unknown): unknown {
  const s0 = al_at(d, 2n);
  const p0 = (mapp(vmap) ? (vmap.get(s0) ?? null) : null);
  const f0 = ((!numberp(p0)) ? null : ((p0 < np) ? p0 : (mapp(lmap) ? (lmap.get(p0) ?? null) : null)));
  if ((!(f0 === null))) {
    return cons(f0, s0);
  } else if ((al_len(d) > 4n)) {
    const s1 = al_at(d, 4n);
    const p1 = ((stringp(s1) && mapp(vmap)) ? (vmap.get(s1) ?? null) : null);
    const f1 = ((!numberp(p1)) ? null : ((p1 < np) ? p1 : (mapp(lmap) ? (lmap.get(p1) ?? null) : null)));
    if ((f1 === null)) {
      return null;
    } else {
      return cons(f1, s1);
    }
  } else {
    return null;
  }
}

/** Collect `var-name -> list-of-final-local-indices` across all live entries of `dlocs`. */
// local
function xaObjWasmDwNameFins(dlocs: unknown, vmap: unknown, lmap: unknown, np: unknown, m: unknown): unknown {
  if ((dlocs === null)) {
    return m;
  } else {
    const d = head(dlocs);
    const vnm = al_at(d, 0n);
    const rf = xaObjWasmDwResolveFin(d, vmap, lmap, np);
    return xaObjWasmDwNameFins(tail(dlocs), vmap, lmap, np, ((rf === null) ? m : mapPut(m, vnm, cons(head(rf), (m.get(vnm) ?? null)))));
  }
}

/** Collect `(lo . hi)` PC ranges of all emitted top-level `DW_TAG_inlined_subroutine` sibling DIEs in `nodes`. */
// local
function xaObjWasmDwInlRanges(nodes: unknown, absMap: unknown, acc: unknown): unknown {
  if ((nodes === null)) {
    return acc;
  } else {
    const nd = head(nodes);
    const aoff = (absMap.get(al_at(nd, 0n)) ?? null);
    const lo = al_at(nd, 3n);
    const hi = al_at(nd, 4n);
    return xaObjWasmDwInlRanges(tail(nodes), absMap, ((numberp(aoff) && (lo < hi)) ? cons(cons(lo, hi), acc) : acc));
  }
}

/** True when `[lo, hi)` overlaps any `(rlo . rhi)` interval in `ranges`. */
// local
function xaObjWasmDwOverlapsP(lo: unknown, hi: unknown, ranges: unknown): unknown {
  if ((ranges === null)) {
    return null;
  } else if (((lo < tail(head(ranges))) && (head(head(ranges)) < hi))) {
    return true;
  } else {
    return xaObjWasmDwOverlapsP(lo, hi, tail(ranges));
  }
}

/**
 * Insert `(lo hi vdie)` into lexical-block groups `blks` (list of `(lo hi . rev-vdies)`): merge on exact `(lo, hi)`
 * match, fail closed (drop) if `[lo, hi)` overlaps `inl-ranges` or any distinct group in `blks`.
 */
// local
function xaObjWasmDwBlkAddEq(lo: unknown, hi: unknown, vdie: unknown, blks: unknown, acc: unknown): unknown {
  if ((blks === null)) {
    return null;
  } else if (((nth(0n, head(blks)) === lo) && (nth(1n, head(blks)) === hi))) {
    return xaRevPrepend(acc, cons(cons(lo, cons(hi, cons(vdie, tail(tail(head(blks)))))), tail(blks)));
  } else {
    return xaObjWasmDwBlkAddEq(lo, hi, vdie, tail(blks), cons(head(blks), acc));
  }
}

/** True when `[lo, hi)` overlaps any group `(glo ghi . _)` in `blks`. */
// local
function xaObjWasmDwBlkOverlapsP(lo: unknown, hi: unknown, blks: unknown): unknown {
  if ((blks === null)) {
    return null;
  } else if (((lo < nth(1n, head(blks))) && (nth(0n, head(blks)) < hi))) {
    return true;
  } else {
    return xaObjWasmDwBlkOverlapsP(lo, hi, tail(blks));
  }
}

/** Encode grouped `DW_TAG_lexical_block` DIEs (abbrev 13) in `blks` into bytes. */
// local
function xaObjWasmDwEmitBlks(blks: unknown, acc: unknown): unknown {
  if ((blks === null)) {
    return xaDwJoin(reverse(acc));
  } else {
    const b = head(blks);
    const lo = nth(0n, b);
    const hi = nth(1n, b);
    const vs = xaDwJoin(reverse(tail(tail(b))));
    return xaObjWasmDwEmitBlks(tail(blks), cons(xaDwJoin([xaDwU8(13n), xaDwU32(lo), xaDwU32(al_wrap((hi - lo))), vs, xaDwU8(0n)]), acc));
  }
}

/**
 * Emit Wasm `DW_TAG_variable` DIEs (abbrev 6) for live `dbg-locals` entries `dlocs`, grouping shadowed inner
 * bindings into disjoint PC-scoped `DW_TAG_lexical_block` DIEs (abbrev 13) that never overlap sibling blocks
 * or `DW_TAG_inlined_subroutine` ranges `inl-ranges`: `(bytes . st1)`.
 */
// local
function xaObjWasmDwVarDies(dlocs: unknown, vmap: unknown, lvt: unknown, lmap: unknown, luse: unknown, np: unknown, tyMap: unknown, stmts: unknown, low: unknown, sz: unknown, nameFins: unknown, inlRanges: unknown, seen: unknown, st: unknown, acc: unknown, blks: unknown): unknown {
  if ((dlocs === null)) {
    return cons(xaDwJoin([xaDwJoin(reverse(acc)), xaObjWasmDwEmitBlks(reverse(blks), null)]), st);
  } else {
    const d = head(dlocs);
    const vnm = al_at(d, 0n);
    const dsrc = al_at(d, 1n);
    const rf = xaObjWasmDwResolveFin(d, vmap, lmap, np);
    const fin = ((rf === null) ? null : head(rf));
    const ssa = ((rf === null) ? al_at(d, 2n) : tail(rf));
    const vty = (
      ((!(rf === null)) && (!(al_equal(ssa, al_at(d, 2n)))) && (al_len(d) > 5n))
        ? al_at(d, 5n)
        : al_at(d, 3n)
    );
    if ((fin === null)) {
      return xaObjWasmDwVarDies(tail(dlocs), vmap, lvt, lmap, luse, np, tyMap, stmts, low, sz, nameFins, inlRanges, seen, st, acc, blks);
    } else {
      const f0 = (numberp(dsrc) ? xaDwsSrcFile(dsrc) : 1n);
      const l0 = (numberp(dsrc) ? xaDwsSrcLine(dsrc) : 1n);
      const f = ((f0 > 0n) ? f0 : 1n);
      const l = ((l0 > 0n) ? l0 : 1n);
      const shadP = al_bool(seen.has(vnm));
      const sp = (
        (al_truthy(shadP) && (sz > 0n))
          ? xaObjWasmDwShadowSpan(fin, f, l, (nameFins.get(vnm) ?? null), luse, stmts, sz)
          : null
      );
      const absLo = ((sp === null) ? 0n : al_wrap((low + head(sp))));
      const absHi = ((sp === null) ? 0n : al_wrap((low + tail(sp))));
      if ((al_truthy(shadP) &&
        ((sp === null) || al_truthy(xaObjWasmDwOverlapsP(absLo, absHi, inlRanges))))) {
        return xaObjWasmDwVarDies(tail(dlocs), vmap, lvt, lmap, luse, np, tyMap, stmts, low, sz, nameFins, inlRanges, seen, st, acc, blks);
      } else {
        const sr = xaDwStrtabAdd(vnm, st);
        const tk = xaObjWasmDwVty(vty, (mapp(lvt) ? (lvt.get(ssa) ?? null) : null));
        const t0 = (tyMap.get(tk) ?? null);
        const ty = (numberp(t0) ? t0 : (tyMap.get("val") ?? null));
        const vdie = xaDwJoin([xaDwU8(6n), xaDwU32(head(sr)), xaDwUleb(f), xaDwUleb(l), xaDwU32(ty), xaObjWasmDwLocExpr(fin)]);
        if ((!al_truthy(shadP))) {
          return xaObjWasmDwVarDies(tail(dlocs), vmap, lvt, lmap, luse, np, tyMap, stmts, low, sz, nameFins, inlRanges, mapPut(seen, vnm, true), tail(sr), cons(vdie, acc), blks);
        } else {
          const merged = xaObjWasmDwBlkAddEq(absLo, absHi, vdie, blks, null);
          if ((!(merged === null))) {
            return xaObjWasmDwVarDies(tail(dlocs), vmap, lvt, lmap, luse, np, tyMap, stmts, low, sz, nameFins, inlRanges, seen, tail(sr), acc, merged);
          } else if (al_truthy(xaObjWasmDwBlkOverlapsP(absLo, absHi, blks))) {
            return xaObjWasmDwVarDies(tail(dlocs), vmap, lvt, lmap, luse, np, tyMap, stmts, low, sz, nameFins, inlRanges, seen, st, acc, blks);
          } else {
            return xaObjWasmDwVarDies(tail(dlocs), vmap, lvt, lmap, luse, np, tyMap, stmts, low, sz, nameFins, inlRanges, seen, tail(sr), acc, cons([absLo, absHi, vdie], blks));
          }
        }
      }
    }
  }
}

/** Encode all Wasm `DW_TAG_subprogram` DIEs (with params, locals and inlined children): `(bytes-list . st1)`. */
// local
function xaObjWasmDwSubDies(subs: unknown, funs: unknown, ftypes: unknown, dbgVmaps: unknown, inlm: unknown, tyMap: unknown, absMap: unknown, st: unknown, acc: unknown): unknown {
  if ((subs === null)) {
    return cons(reverse(acc), st);
  } else {
    const s = head(subs);
    const nm = nth(0n, s);
    const low = nth(3n, s);
    const sz = nth(4n, s);
    const stmts = nth(5n, s);
    const lmap = nth(6n, s);
    const luse = nth(7n, s);
    const dnm = (stringp(nth(8n, s)) ? nth(8n, s) : nm);
    const sr = xaDwStrtabAdd(dnm, st);
    const vmr = (mapp(dbgVmaps) ? (dbgVmaps.get(nm) ?? null) : null);
    const pv = (vecp(vmr) ? al_at(vmr, 2n) : null);
    const np = xaListLen(pv);
    const pnames = (((!(funs === null)) && (np > 0n)) ? xaDwlParams(xaSbGetVal(dnm, funs)) : null);
    const pr = (
      (pnames === null)
        ? cons("", tail(sr))
        : xaObjWasmDwParamDies(pnames, pv, 0n, tyMap, tail(sr), null)
    );
    const inls = (mapp(inlm) ? (inlm.get(low) ?? null) : null);
    const inlRanges = ((inls === null) ? null : xaObjWasmDwInlRanges(inls, absMap, null));
    const dlocs = ((vecp(vmr) && (al_len(vmr) > 3n)) ? al_at(vmr, 3n) : null);
    const nfins = ((dlocs === null) ? null : xaObjWasmDwNameFins(dlocs, al_at(vmr, 0n), lmap, np, new Map()));
    const vr = (
      (dlocs === null)
        ? cons("", tail(pr))
        : xaObjWasmDwVarDies(dlocs, al_at(vmr, 0n), al_at(vmr, 1n), lmap, luse, np, tyMap, stmts, low, sz, nfins, inlRanges, new Map(), tail(pr), null, null)
    );
    const ib = ((inls === null) ? "" : xaObjWasmDwInlDies(inls, absMap, null));
    const kids = xaDwJoin([head(pr), head(vr), ib]);
    const hasKids = al_bool((al_len(kids) > 0n));
    const die = (
      al_truthy(hasKids)
        ? xaDwJoin(
          [
            xaDwU8(3n),
            xaDwU32(head(sr)),
            xaDwU32(nth(1n, s)),
            xaDwU32(nth(2n, s)),
            xaDwU32(low),
            xaDwU32(sz),
            kids,
            xaDwU8(0n)
          ]
        )
        : xaDwJoin([xaDwU8(2n), xaDwU32(head(sr)), xaDwU32(nth(1n, s)), xaDwU32(nth(2n, s)), xaDwU32(low), xaDwU32(sz)])
    );
    return xaObjWasmDwSubDies(tail(subs), funs, ftypes, dbgVmaps, inlm, tyMap, absMap, tail(vr), cons(die, acc));
  }
}

/** Emit statement-level `.debug_line` opcodes for one Wasm subprogram's exact `(rel-off . src)` list. */
// local
function xaObjWasmDwLineStmts(stmts: unknown, sz: unknown, curRel: unknown, curFile: unknown, curLine: unknown, acc: unknown): unknown {
  if ((stmts === null)) {
    return cons(curRel, acc);
  } else {
    const r = head(stmts);
    const ro = head(r);
    const src = tail(r);
    const f = xaDwsSrcFile(src);
    const l = xaDwsSrcLine(src);
    if (((ro <= curRel) || (ro >= sz) || (f <= 0n) || (l <= 0n) || ((f === curFile) && (l === curLine)))) {
      return xaObjWasmDwLineStmts(tail(stmts), sz, curRel, curFile, curLine, acc);
    } else {
      const a1 = ((f === curFile) ? acc : cons(xaDwUleb(f), cons(xaDwU8(4n), acc)));
      const a2 = ((l === curLine) ? a1 : cons(xaDwSleb(al_wrap((l - curLine))), cons(xaDwU8(3n), a1)));
      const a3 = cons(xaDwU8(1n), cons(xaDwUleb(al_wrap((ro - curRel))), cons(xaDwU8(2n), a2)));
      return xaObjWasmDwLineStmts(tail(stmts), sz, ro, f, l, a3);
    }
  }
}

/** Emit `.debug_line` sequences for all Wasm user subprograms `subs` (`addr_size = 4`, Code-section-relative PCs). */
// local
function xaObjWasmDwLineSeqs(subs: unknown, acc: unknown): unknown {
  if ((subs === null)) {
    return xaDwJoin(reverse(acc));
  } else {
    const s = head(subs);
    const f = nth(1n, s);
    const l = nth(2n, s);
    const low = nth(3n, s);
    const sz = nth(4n, s);
    const stmts = nth(5n, s);
    const a0 = cons(
      xaDwU8(1n),
      cons(
        xaDwSleb(al_wrap((l - 1n))),
        cons(
          xaDwU8(3n),
          cons(
            xaDwUleb(f),
            cons(xaDwU8(4n), cons(xaDwU32(low), cons(xaDwU8(2n), cons(xaDwU8(5n), cons(xaDwU8(0n), acc)))))
          )
        )
      )
    );
    const sr = xaObjWasmDwLineStmts(stmts, sz, 0n, f, l, a0);
    const a1 = cons(
      xaDwU8(1n),
      cons(
        xaDwU8(1n),
        cons(xaDwU8(0n), cons(xaDwUleb(al_wrap((sz - head(sr)))), cons(xaDwU8(2n), tail(sr))))
      )
    );
    return xaObjWasmDwLineSeqs(tail(subs), a1);
  }
}

/** Build DWARF v4 `.debug_line` payload for Wasm user subprograms `subs` and source file list `usrcs`. */
// local
function xaObjWasmDwLine(subs: unknown, usrcs: unknown): unknown {
  const files = ((usrcs === null) ? ["<alien>"] : usrcs);
  const pro = xaDwJoin(
    [
      xaDwU8(1n),
      xaDwU8(1n),
      xaDwU8(1n),
      xaDwU8(251n),
      xaDwU8(14n),
      xaDwU8(13n),
      xaDwU8(0n),
      xaDwU8(1n),
      xaDwU8(1n),
      xaDwU8(1n),
      xaDwU8(1n),
      xaDwU8(0n),
      xaDwU8(0n),
      xaDwU8(0n),
      xaDwU8(1n),
      xaDwU8(0n),
      xaDwU8(0n),
      xaDwU8(1n),
      xaDwU8(0n),
      xaDwLineFiles(files, null)
    ]
  );
  const prog = xaObjWasmDwLineSeqs(subs, null);
  const ulen = al_wrap((al_wrap((6n + al_len(pro))) + al_len(prog)));
  return xaDwJoin([xaDwU32(ulen), xaDwU16(4n), xaDwU32(al_len(pro)), pro, prog]);
}

/**
 * Build WebAssembly DWARF v4 custom sections (`.debug_abbrev`, `.debug_info`, `.debug_line`, `.debug_str`)
 * with formal parameters, locals (`DW_OP_WASM_location`), inlined subroutines, and struct/ADT DIEs.
 */
/** @caps (!fs-ro !try) */
export function xaObjWasmDwarfCustoms(funcs: unknown, allNames: unknown, dbgRows: unknown, dbgLmaps: unknown, nimp: unknown, uStart: unknown, uEnd: unknown, remap: unknown, dbg: unknown, cmod: unknown, dbgVmaps: unknown): unknown {
  if ((dbg === null)) {
    return null;
  } else {
    const disp = xaDwDisplay(dbg);
    const cdir = al_at(disp, 0n);
    const usrcs = al_at(disp, 1n);
    const scan = xaDwScanSources(nth(1n, dbg));
    const lmap = al_at(scan, 0n);
    const structs = xaDwScanStructs(nth(1n, dbg));
    const spans = xaObjWasmCodeSpans(funcs);
    const kept = xaBeWasmKeepNames(allNames, 0n, remap, null);
    const fnames = xaBeWasmDropN(kept, nimp);
    const uset = xaObjWasmDwUserSet(uStart, uEnd, remap, new Map());
    const subs = xaObjWasmDwSubs(spans, fnames, dbgRows, dbgLmaps, uset, lmap, dbgVmaps, nimp, null);
    const bnds = ((subs === null) ? cons(0n, 0n) : xaObjWasmDwBounds(subs, nth(3n, head(subs)), 0n));
    const cuLo = head(bnds);
    const cuSz = al_wrap((tail(bnds) - cuLo));
    const p0 = xaDwStrtabAdd(xaDwProducer(), xaDwStrtabNew());
    const p1 = xaDwStrtabAdd((pairp(usrcs) ? head(usrcs) : "<alien>"), tail(p0));
    const p2 = xaDwStrtabAdd(cdir, tail(p1));
    const cuDie = xaDwJoin(
      [
        xaDwU8(1n),
        xaDwU32(head(p0)),
        xaDwU16(xaDwLang()),
        xaDwU32(head(p1)),
        xaDwU32(head(p2)),
        xaDwU32(0n),
        xaDwU32(cuLo),
        xaDwU32(cuSz)
      ]
    );
    const off0 = al_wrap((11n + al_len(cuDie)));
    const bt = xaObjWasmDwBaseTypes(off0, tail(p2));
    const off1 = al_wrap((off0 + al_len(al_at(bt, 0n))));
    const stTy = (
      (structs === null)
        ? ["", al_at(bt, 1n), al_at(bt, 2n)]
        : xaObjWasmDwStructs(structs, al_at(bt, 1n), off1, al_at(bt, 2n), null)
    );
    const off2 = al_wrap((off1 + al_len(al_at(stTy, 0n))));
    const inlm = xaObjWasmDwInlm(subs, new Map());
    const callees = (
      (al_len(inlm) > 0n)
        ? xaDwAllInlCallees(xaDwcIsort(mapKeys(inlm)), inlm, new Map(), null)
        : null
    );
    const ab = (
      (callees === null)
        ? ["", new Map(), al_at(stTy, 2n)]
        : xaObjWasmDwAbsSubs(callees, lmap, off2, al_at(stTy, 2n), null, new Map())
    );
    const funs = ((cmod === null) ? null : xaCmodXcmfuns(cmod));
    const tt = ((cmod === null) ? null : xaCmodTyptbl(cmod));
    const ftypes = (pairp(tt) ? head(tt) : null);
    const sd = xaObjWasmDwSubDies(subs, funs, ftypes, dbgVmaps, inlm, al_at(stTy, 1n), al_at(ab, 1n), al_at(ab, 2n), null);
    const body = xaDwJoin(
      cons(
        cuDie,
        cons(
          al_at(bt, 0n),
          cons(al_at(stTy, 0n), cons(al_at(ab, 0n), xaAppendFast(head(sd), [xaDwU8(0n)])))
        )
      )
    );
    const info = xaDwJoin([xaDwU32(al_wrap((7n + al_len(body)))), xaDwU16(4n), xaDwU32(0n), xaDwU8(4n), body]);
    const abbrev = xaObjWasmDwAbbrev();
    const line = xaObjWasmDwLine(subs, usrcs);
    const dstr = xaDwStrtabBytes(tail(sd));
    return [[".debug_abbrev", abbrev], [".debug_info", info], [".debug_line", line], [".debug_str", dstr]];
  }
}

/** Mark signature indices referenced by surviving functions or imports. */
export function xaObjWasmPpTypeUses(recs: unknown, col: unknown, m: unknown): unknown {
  if ((recs === null)) {
    return m;
  } else {
    return xaObjWasmPpTypeUses(tail(recs), col, mapPut(m, nth(col, head(recs)), true));
  }
}

/** Retain live signatures, recording the old-to-new index map in declaration order. */
export function xaObjWasmPpTypePlan(types: unknown, uses: unknown, i: unknown, j: unknown, m: unknown, acc: unknown): unknown {
  if ((types === null)) {
    return cons(reverse(acc), m);
  } else if ((!uses.has(i))) {
    return xaObjWasmPpTypePlan(tail(types), uses, al_wrap((i + 1n)), j, m, acc);
  } else {
    return xaObjWasmPpTypePlan(tail(types), uses, al_wrap((i + 1n)), al_wrap((j + 1n)), mapPut(m, i, j), cons(head(types), acc));
  }
}

/** Rewrite imports or defined functions, preserving all non-signature fields. */
export function xaObjWasmPpTypeRecs(recs: unknown, importsP: unknown, m: unknown, acc: unknown): unknown {
  if ((recs === null)) {
    return reverse(acc);
  } else {
    const r = head(recs);
    return xaObjWasmPpTypeRecs(tail(recs), importsP, m, cons(
      (
        al_truthy(importsP)
          ? [head(r), nth(1n, r), (m.get(nth(2n, r)) ?? null)]
          : cons((m.get(head(r)) ?? null), tail(r))
      ),
      acc
    ));
  }
}

/** Compact backend signatures after shaking; call_indirect and tags reserve indices 0 and 1. */
export function xaObjWasmPpTypes(types: unknown, imports: unknown, funcs: unknown): unknown {
  const uses = xaObjWasmPpTypeUses(imports, 2n, xaObjWasmPpTypeUses(funcs, 0n, mapPut(mapPut(new Map(), 0n, true), 1n, true)));
  const plan = xaObjWasmPpTypePlan(types, uses, 0n, 0n, new Map(), null);
  return [
    head(plan),
    xaObjWasmPpTypeRecs(imports, true, tail(plan), null),
    xaObjWasmPpTypeRecs(funcs, null, tail(plan), null)
  ];
}

/** Forward bytes of one post-processed body (all locals parameters) with identity call numbering (trap function 7). */
export function xaObjWasmPpRun(body: unknown, rv: unknown): unknown {
  const r = xaObjWasmPpBody(body, 64n, null, rv, 7n);
  return xaObjWasmPpFix(nth(0n, r), xaObjWasmPpImpMap(0n, 16n, new Map()), nth(3n, r), null);
}

/** Post-processed (typeidx locals body-rev targets local-map) record of a parameterless body for the shake cases. */
export function xaObjWasmPpRec(body: unknown): unknown {
  const r = xaObjWasmPpBody(body, 0n, null, null, 0n);
  return [0n, null, nth(0n, r), nth(1n, r), nth(3n, r)];
}

/** Name of each failing post-pass case among (name got want) triples. */
export function xaObjWasmPpCheck(cases: unknown, acc: unknown): unknown {
  if ((cases === null)) {
    return reverse(acc);
  } else if (al_equal(nth(1n, head(cases)), nth(2n, head(cases)))) {
    return xaObjWasmPpCheck(tail(cases), acc);
  } else {
    return xaObjWasmPpCheck(tail(cases), cons(nth(0n, head(cases)), acc));
  }
}

/**
 * Post-pass regression cases: tee/elision, immediates that look like local ops, compare inversion, trap branch
 * depths with label shifting (one and two wrapper blocks) and dead-function shaking with call renumbering.
 */
export function xaObjWasmPpSelftest(): unknown {
  const tbr = [sym("tbr")];
  const sh = xaObjWasmPpShake([xaObjWasmPpRec([16n, 3n]), xaObjWasmPpRec([16n, 1n]), xaObjWasmPpRec([16n, 0n])], 1n, [1n]);
  const rl = xaObjWasmPpBody([32n, 3n, 32n, 3n, 124n, 32n, 2n, 26n, 34n, 0n, 26n], 1n, [126n, 127n, 126n, 126n], null, 0n);
  const ts = xaObjWasmPpTypes([sym("closure"), sym("tag"), sym("dead"), sym("live")], [["env", "f", 3n]], [[3n, null, null]]);
  return xaObjWasmPpCheck([
    [
      "tee-and-elide",
      xaObjWasmPpRun([32n, 0n, 33n, 1n, 32n, 1n, 32n, 1n, 124n, 33n, 2n, 32n, 2n, 26n], null),
      [32n, 0n, 34n, 1n, 32n, 1n, 124n, 26n]
    ],
    [
      "immediates",
      xaObjWasmPpRun([66n, 33n, 32n, 33n, 33n, 33n, 32n, 5n, 65n, 161n, 33n, 26n], null),
      [66n, 33n, 32n, 33n, 33n, 33n, 32n, 5n, 65n, 161n, 33n, 26n]
    ],
    [
      "cmp-invert",
      xaObjWasmPpRun([32n, 0n, 32n, 1n, 81n, 33n, 2n, 32n, 2n, 69n, 13n, 0n], null),
      [32n, 0n, 32n, 1n, 82n, 13n, 0n]
    ],
    [
      "cmp-keep",
      xaObjWasmPpRun([32n, 0n, 32n, 1n, 81n, 33n, 2n, 32n, 2n, 69n, 32n, 2n, 26n], null),
      [32n, 0n, 32n, 1n, 81n, 34n, 2n, 69n, 32n, 2n, 26n]
    ],
    [
      "trap-depth",
      xaObjWasmPpRun([2n, 64n, 65n, 1n, tbr, 12n, 1n, 65n, 0n, 14n, 1n, 0n, 1n, 11n, 0n], null),
      [2n, 64n, 2n, 64n, 65n, 1n, 13n, 1n, 12n, 2n, 65n, 0n, 14n, 1n, 0n, 2n, 11n, 0n, 11n, 16n, 7n, 0n]
    ],
    [
      "trap-result",
      xaObjWasmPpRun([65n, 1n, tbr, 66n, 5n], [126n]),
      [2n, 64n, 2n, 126n, 65n, 1n, 13n, 1n, 66n, 5n, 11n, 15n, 11n, 16n, 7n, 0n]
    ],
    ["shake-funcs", xaListLen(head(sh)), 2n],
    ["shake-calls", nth(2n, head(head(sh))), [16n, 2n]],
    ["shake-import", nth(2n, nth(1n, head(sh))), [16n, 0n]],
    ["shake-dead", (tail(sh).get(2n) ?? null), null],
    [
      "compact-types-keeps-implicit-indices",
      ts,
      [[sym("closure"), sym("tag"), sym("live")], [["env", "f", 2n]], [[2n, null, null]]]
    ],
    ["relocal-decls", nth(2n, rl), [126n, 127n]],
    [
      "relocal-body",
      xaObjWasmPpFix(nth(0n, rl), new Map(), nth(3n, rl), null),
      [32n, 1n, 32n, 1n, 124n, 32n, 2n, 26n, 26n]
    ],
    [
      "spg-add",
      xaObjWasmPpRun([32n, 0n, 33n, 1n, 66n, 5n, 32n, 1n, 124n, 26n], null),
      [32n, 0n, 66n, 5n, 124n, 26n]
    ],
    [
      "spg-lt-flip",
      xaObjWasmPpRun([32n, 0n, 33n, 1n, 32n, 2n, 32n, 1n, 83n, 69n, 26n], null),
      [32n, 0n, 32n, 2n, 87n, 26n]
    ],
    [
      "spg-i32-add",
      xaObjWasmPpRun([32n, 0n, 33n, 1n, 65n, 5n, 32n, 1n, 106n, 26n], null),
      [32n, 0n, 65n, 5n, 106n, 26n]
    ],
    [
      "spg-i32-lt-flip",
      xaObjWasmPpRun([32n, 0n, 33n, 1n, 32n, 2n, 32n, 1n, 72n, 69n, 26n], null),
      [32n, 0n, 32n, 2n, 76n, 26n]
    ],
    [
      "spg-neg-two-reads",
      xaObjWasmPpRun([32n, 0n, 33n, 1n, 66n, 5n, 32n, 1n, 124n, 32n, 1n, 124n, 26n], null),
      [32n, 0n, 33n, 1n, 66n, 5n, 32n, 1n, 124n, 32n, 1n, 124n, 26n]
    ],
    [
      "spg-neg-push-pend",
      xaObjWasmPpRun([32n, 0n, 33n, 1n, 32n, 1n, 32n, 1n, 124n, 26n], null),
      [32n, 0n, 34n, 1n, 32n, 1n, 124n, 26n]
    ],
    [
      "spg-neg-sub",
      xaObjWasmPpRun([32n, 0n, 33n, 1n, 66n, 5n, 32n, 1n, 125n, 26n], null),
      [32n, 0n, 33n, 1n, 66n, 5n, 32n, 1n, 125n, 26n]
    ],
    [
      "spg-neg-tee",
      xaObjWasmPpRun([32n, 0n, 33n, 1n, 66n, 5n, 34n, 2n, 32n, 1n, 124n, 32n, 2n, 124n, 26n], null),
      [32n, 0n, 33n, 1n, 66n, 5n, 34n, 2n, 32n, 1n, 124n, 32n, 2n, 124n, 26n]
    ],
    [
      "simd-const",
      xaObjWasmPpRun([253n, 12n, 33n, 0n, 32n, 0n, 34n, 1n, 33n, 1n, 32n, 1n, 33n, 2n, 32n, 2n, 34n, 3n, 26n], null),
      [253n, 12n, 33n, 0n, 32n, 0n, 34n, 1n, 33n, 1n, 32n, 1n, 33n, 2n, 32n, 2n, 34n, 3n, 26n]
    ],
    [
      "simd-lane",
      xaObjWasmPpRun([32n, 0n, 253n, 27n, 32n, 33n, 1n, 32n, 1n, 26n], null),
      [32n, 0n, 253n, 27n, 32n, 26n]
    ],
    [
      "simd-wide-sub",
      xaObjWasmPpRun([32n, 0n, 32n, 1n, 253n, 174n, 1n, 33n, 2n, 32n, 2n, 26n], null),
      [32n, 0n, 32n, 1n, 253n, 174n, 1n, 26n]
    ],
    [
      "simd-memarg",
      xaObjWasmPpRun([32n, 0n, 253n, 0n, 4n, 33n, 33n, 1n, 32n, 1n, 26n], null),
      [32n, 0n, 253n, 0n, 4n, 33n, 26n]
    ],
    [
      "simd-load-lane",
      xaObjWasmPpRun([32n, 0n, 32n, 1n, 253n, 84n, 0n, 0n, 32n, 33n, 2n, 32n, 2n, 26n], null),
      [32n, 0n, 32n, 1n, 253n, 84n, 0n, 0n, 32n, 26n]
    ],
    [
      "shake-ref-func",
      nth(
        2n,
        head(head(xaObjWasmPpShake([xaObjWasmPpRec([210n, 3n, 26n]), xaObjWasmPpRec([16n, 1n]), xaObjWasmPpRec([16n, 0n])], 1n, [1n])))
      ),
      [210n, 2n, 26n]
    ]
  ], null);
}

/** Inspect copy rewrites before local renumbering so test bodies can refer to stable local indices. */
export function xaObjWasmPpCopyTest(body: unknown): unknown {
  const r = xaObjWasmPpBodyRw(body, 1n, [126n, 126n], null, 7n);
  return xaObjWasmPpFix(head(r), xaObjWasmPpImpMap(0n, 16n, new Map()), new Map(), null);
}

/** Pin the single-use optimization and its guards against changed sources, branch joins, GC reloads and chains. */
export function xaObjWasmPpCopySelftest(): unknown {
  const modified = [32n, 0n, 33n, 1n, 66n, 5n, 34n, 0n, 26n, 32n, 1n, 26n];
  const branch = [32n, 0n, 33n, 1n, 65n, 1n, 4n, 64n, 66n, 5n, 33n, 0n, 11n, 32n, 1n, 26n];
  const reload = [32n, 0n, 33n, 1n, 16n, 3n, 65n, 0n, 41n, 3n, 0n, 33n, 1n, 32n, 1n, 26n];
  const twice = [32n, 0n, 33n, 1n, 1n, 32n, 1n, 32n, 1n, 124n, 26n];
  const spgAlias = [32n, 0n, 66n, 1n, 124n, 33n, 1n, 32n, 1n, 33n, 2n, 66n, 5n, 32n, 2n, 124n, 26n];
  const spgAlias2 = [32n, 0n, 66n, 1n, 124n, 33n, 1n, 32n, 1n, 33n, 2n, 66n, 5n, 32n, 2n, 124n, 32n, 1n, 124n, 26n];
  return xaObjWasmPpCheck([
    ["copy-single", xaObjWasmPpCopyTest([32n, 0n, 33n, 1n, 1n, 32n, 1n, 26n]), [1n, 32n, 0n, 26n]],
    ["copy-tee-modified", xaObjWasmPpCopyTest(modified), modified],
    ["copy-branch-boundary", xaObjWasmPpCopyTest(branch), branch],
    [
      "copy-gc-reload",
      xaObjWasmPpCopyTest(reload),
      [32n, 0n, 33n, 1n, 16n, 3n, 65n, 0n, 41n, 3n, 0n, 26n]
    ],
    ["copy-two-reads", xaObjWasmPpCopyTest(twice), twice],
    [
      "copy-chain",
      xaObjWasmPpCopyTest([32n, 0n, 33n, 1n, 1n, 32n, 1n, 33n, 2n, 1n, 66n, 5n, 33n, 0n, 32n, 2n, 26n]),
      [1n, 32n, 0n, 33n, 2n, 1n, 66n, 5n, 33n, 0n, 32n, 2n, 26n]
    ],
    [
      "spg-neg-aliased",
      xaObjWasmPpCopyTest(spgAlias),
      [32n, 0n, 66n, 1n, 124n, 33n, 1n, 66n, 5n, 32n, 1n, 124n, 26n]
    ],
    [
      "spg-neg-aliased-extra",
      xaObjWasmPpCopyTest(spgAlias2),
      [32n, 0n, 66n, 1n, 124n, 33n, 1n, 66n, 5n, 32n, 1n, 124n, 32n, 1n, 124n, 26n]
    ]
  ], null);
}

/** Verify memory-import binary encoding (alone, alongside function imports, and >256 MiB max pages). */
export function xaObjWasmMemImportSelftest(): unknown {
  const onlyMem = xaObjWasmEmit([cons(sym("mem-import"), ["env", "memory", 16n, 4096n])]);
  const withFn = xaObjWasmEmit([
    cons(sym("types"), [[null, null]]),
    cons(sym("imports"), [["env", "p", 0n]]),
    cons(sym("mem-import"), ["env", "memory", 64n, 32768n])
  ]);
  const bigDef = xaObjWasmEmit([cons(sym("memory"), [16n, 65536n])]);
  return xaObjWasmPpCheck([
    [
      "mem-import-only",
      onlyMem,
      [
        0n,
        97n,
        115n,
        109n,
        1n,
        0n,
        0n,
        0n,
        2n,
        17n,
        1n,
        3n,
        101n,
        110n,
        118n,
        6n,
        109n,
        101n,
        109n,
        111n,
        114n,
        121n,
        2n,
        1n,
        16n,
        128n,
        32n
      ]
    ],
    [
      "mem-import-with-fn",
      withFn,
      [
        0n,
        97n,
        115n,
        109n,
        1n,
        0n,
        0n,
        0n,
        1n,
        4n,
        1n,
        96n,
        0n,
        0n,
        2n,
        26n,
        2n,
        3n,
        101n,
        110n,
        118n,
        1n,
        112n,
        0n,
        0n,
        3n,
        101n,
        110n,
        118n,
        6n,
        109n,
        101n,
        109n,
        111n,
        114n,
        121n,
        2n,
        1n,
        64n,
        128n,
        128n,
        2n
      ]
    ],
    [
      "mem-def-65536",
      bigDef,
      [0n, 97n, 115n, 109n, 1n, 0n, 0n, 0n, 5n, 6n, 1n, 1n, 16n, 128n, 128n, 4n]
    ]
  ], null);
}

/** CLI entry (`alien-compiler --call xa-obj-wasm-pp-selftest-cli`) failing unless every post-pass case passes. */
/** @caps !io */
export function xaObjWasmPpSelftestCli(): unknown {
  const bad = xaAppendFast(
    xaObjWasmPpSelftest(),
    xaAppendFast(xaObjWasmPpCopySelftest(), xaObjWasmMemImportSelftest())
  );
  if ((bad === null)) {
    print("[PASS] wasm body post-pass self-test (38 cases)");
    return 0n;
  } else {
    throw new Error(("wasm body post-pass self-test failed: " + formatSexp(bad)));
  }
}

/** Build a small module exercising every section and the tail-call, br_table, memory and EH encoders. */
export function xaObjWasmSelftestSpec(): unknown {
  const i64_2 = xaObjWasmI64();
  const i32 = xaObjWasmI32();
  const b0 = (() => {
    const __th_1 = null;
    const __th_2 = xaObjWasmI64Const(0n, __th_1);
    const __th_3 = xaObjWasmLocalSet(1n, __th_2);
    const __th_4 = xaObjWasmBlock(64n, __th_3);
    const __th_5 = xaObjWasmLoop(64n, __th_4);
    const __th_6 = xaObjWasmLocalGet(0n, __th_5);
    const __th_7 = xaObjWasmOp(80n, __th_6);
    const __th_8 = xaObjWasmBrIf(1n, __th_7);
    const __th_9 = xaObjWasmBlock(64n, __th_8);
    const __th_10 = xaObjWasmI32Const(0n, __th_9);
    const __th_11 = xaObjWasmBrTable([0n, 0n], 0n, __th_10);
    const __th_12 = xaObjWasmEnd(__th_11);
    const __th_13 = xaObjWasmLocalGet(1n, __th_12);
    const __th_14 = xaObjWasmLocalGet(0n, __th_13);
    const __th_15 = xaObjWasmOp(124n, __th_14);
    const __th_16 = xaObjWasmLocalSet(1n, __th_15);
    const __th_17 = xaObjWasmLocalGet(0n, __th_16);
    const __th_18 = xaObjWasmI64Const(1n, __th_17);
    const __th_19 = xaObjWasmOp(125n, __th_18);
    const __th_20 = xaObjWasmLocalSet(0n, __th_19);
    const __th_21 = xaObjWasmBr(0n, __th_20);
    const __th_22 = xaObjWasmEnd(__th_21);
    const __th_23 = xaObjWasmEnd(__th_22);
    const __th_24 = xaObjWasmLocalGet(1n, __th_23);
    return xaObjWasmReturnCall(2n, __th_24);
  })();
  const b1 = (() => {
    const __th_1 = null;
    const __th_2 = xaObjWasmI32Const(4096n, __th_1);
    const __th_3 = xaObjWasmLocalGet(0n, __th_2);
    const __th_4 = xaObjWasmMem(55n, 3n, 0n, __th_3);
    const __th_5 = xaObjWasmI32Const(4096n, __th_4);
    const __th_6 = xaObjWasmMem(41n, 3n, 0n, __th_5);
    const __th_7 = xaObjWasmMemorySize(__th_6);
    return xaObjWasmDrop(__th_7);
  })();
  const b2 = (() => {
    const __th_1 = null;
    const __th_2 = xaObjWasmTry(64n, __th_1);
    const __th_3 = xaObjWasmThrow(0n, __th_2);
    const __th_4 = xaObjWasmCatch(0n, __th_3);
    const __th_5 = xaObjWasmEnd(__th_4);
    const __th_6 = xaObjWasmI64Const(-7046029254386353131n, __th_5);
    const __th_7 = xaObjWasmDrop(__th_6);
    const __th_8 = xaObjWasmI64Const(5n, __th_7);
    const __th_9 = xaObjWasmI32Const(0n, __th_8);
    return xaObjWasmReturnCallIndirect(0n, __th_9);
  })();
  const b3 = (() => {
    const __th_1 = null;
    const __th_2 = xaObjWasmCall(0n, __th_1);
    const __th_3 = xaObjWasmI64Const(9223372036854775808n, __th_2);
    const __th_4 = xaObjWasmOp(133n, __th_3);
    const __th_5 = xaObjWasmGlobalSet(0n, __th_4);
    const __th_6 = xaObjWasmI32Const(1n, __th_5);
    const __th_7 = xaObjWasmMemoryGrow(__th_6);
    return xaObjWasmDrop(__th_7);
  })();
  return [
    cons(sym("types"), [[[i64_2], [i64_2]], [null, [i64_2]], [null, null]]),
    cons(sym("imports"), [["fixture", "init", 1n]]),
    cons(
      sym("funcs"),
      [
        [0n, [i64_2], reverse(b0)],
        [0n, null, reverse(b1)],
        [1n, null, reverse(b2)],
        [2n, null, reverse(b3)]
      ]
    ),
    cons(sym("table"), [1n, 1n]),
    cons(sym("memory"), [1n, 16n]),
    cons(sym("tags"), [2n]),
    cons(sym("globals"), [[i64_2, true, reverse(xaObjWasmI64Const(0n, null))]]),
    cons(sym("exports"), [["sum", 0n, 1n], ["eh", 0n, 3n], ["memory", 2n, 0n], ["g0", 3n, 0n]]),
    cons(sym("start"), 4n),
    cons(sym("elems"), [[0n, [2n]]]),
    cons(sym("datas"), [[8192n, [104n, 105n]]]),
    cons(sym("names"), ["fixture_init", "sum", "mem_rt", "eh", "fixture_start"]),
    cons(sym("customs"), [["alien.fixture", "encoder"]])
  ];
}

/** Encode the self-test module (validated live by tests/multi_target/wasm32_e2e_test.aln under node/bun). */
export function xaObjWasmSelftestBytes(): unknown {
  return xaObjWasmEmit(xaObjWasmSelftestSpec());
}

/** CLI entry (`alien-compiler --call xa-obj-wasm-selftest-cli -- <out.wasm>`) writing the encoder self-test module. */
/** @caps (!io !fs) */
export function xaObjWasmSelftestCli(): unknown {
  const av = xaObjCliAfterDd(sysArgv());
  const out = (pairp(av) ? head(av) : "selftest.wasm");
  xaObjWriteFile(out, xaObjWasmSelftestBytes());
  return 0n;
}

