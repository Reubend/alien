// [Alien pure view (ts) | 91 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a: any, b: any) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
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

/** Classifies a value into one of the six vector families (excluding raw structs and nan-maps), or nil. */
// local
function xaeT21VecxFam(v: unknown): string | null {
  if (al_truthy(xaePlainVecP(v))) {
    return sym("vec");
  } else if (Array.isArray(v)) {
    return sym("i64");
  } else if ((v instanceof Float64Array)) {
    return sym("f64");
  } else if ((v instanceof Float32Array)) {
    return sym("f32");
  } else if ((v instanceof Int32Array)) {
    return sym("i32");
  } else if ((v instanceof Uint8Array)) {
    return sym("u8");
  } else {
    return null;
  }
}

/** Returns the element count of a classified vector value. */
// local
function xaeT21VecxLen(fam: string, v: unknown): bigint {
  switch (fam) {
    case sym("vec"):
    {
      return al_len(v);
    }
    case sym("i64"):
    {
      return al_len(v);
    }
    case sym("f64"):
    {
      return al_len(v);
    }
    case sym("f32"):
    {
      return al_len(v);
    }
    case sym("i32"):
    {
      return al_len(v);
    }
    default:
    {
      return al_len(v);
    }
  }
}

/** Returns the runtime maximum element count enforced for a vector family. */
// local
function xaeT21VecxMax(fam: string): bigint {
  switch (fam) {
    case sym("vec"):
    case sym("i64"):
    case sym("f64"):
    {
      return 33554432n;
    }
    case sym("f32"):
    case sym("i32"):
    {
      return 134217724n;
    }
    default:
    {
      return 268435456n;
    }
  }
}

/** Tail-recursively copies `cnt` boxed vector slots from `src[s-off..]` into unique `dst[d-off..]`. */
// local
/** @unique dst: !vec, -> !vec */
function xaeT21CopyVec(dst: readonly unknown[], src: readonly unknown[], sOff: bigint, dOff: bigint, cnt: bigint): readonly unknown[] {
  if ((cnt <= 0n)) {
    return dst;
  } else {
    return xaeT21CopyVec(vecSet(dst, dOff, al_vec_ref(src, sOff)), src, al_wrap((sOff + 1n)), al_wrap((dOff + 1n)), al_wrap((cnt - 1n)));
  }
}

/** Tail-recursively copies `cnt` i64-vec lanes from `src[s-off..]` into unique `dst[d-off..]`. */
// local
/** @unique dst: !i64-vec, -> !i64-vec */
function xaeT21CopyI64(dst: bigint[], src: bigint[], sOff: bigint, dOff: bigint, cnt: bigint): bigint[] {
  if ((cnt <= 0n)) {
    return dst;
  } else {
    return xaeT21CopyI64(i64VecSet(dst, dOff, al_vec_ref(src, sOff)), src, al_wrap((sOff + 1n)), al_wrap((dOff + 1n)), al_wrap((cnt - 1n)));
  }
}

/** Tail-recursively copies `cnt` f64-vec lanes from `src[s-off..]` into unique `dst[d-off..]`. */
// local
/** @unique dst: !f64-vec, -> !f64-vec */
function xaeT21CopyF64(dst: Float64Array, src: Float64Array, sOff: bigint, dOff: bigint, cnt: bigint): Float64Array {
  if ((cnt <= 0n)) {
    return dst;
  } else {
    return xaeT21CopyF64(f64VecSet(dst, dOff, al_vec_ref(src, sOff)), src, al_wrap((sOff + 1n)), al_wrap((dOff + 1n)), al_wrap((cnt - 1n)));
  }
}

/** Tail-recursively copies `cnt` f32-vec lanes from `src[s-off..]` into unique `dst[d-off..]`. */
// local
/** @unique dst: !f32-vec, -> !f32-vec */
function xaeT21CopyF32(dst: Float32Array, src: Float32Array, sOff: bigint, dOff: bigint, cnt: bigint): Float32Array {
  if ((cnt <= 0n)) {
    return dst;
  } else {
    return xaeT21CopyF32(f32VecSet(dst, dOff, al_vec_ref(src, sOff)), src, al_wrap((sOff + 1n)), al_wrap((dOff + 1n)), al_wrap((cnt - 1n)));
  }
}

/** Tail-recursively copies `cnt` i32-vec lanes from `src[s-off..]` into unique `dst[d-off..]`. */
// local
/** @unique dst: !i32-vec, -> !i32-vec */
function xaeT21CopyI32(dst: Int32Array, src: Int32Array, sOff: bigint, dOff: bigint, cnt: bigint): Int32Array {
  if ((cnt <= 0n)) {
    return dst;
  } else {
    return xaeT21CopyI32(i32VecSet(dst, dOff, al_vec_ref(src, sOff)), src, al_wrap((sOff + 1n)), al_wrap((dOff + 1n)), al_wrap((cnt - 1n)));
  }
}

/** Tail-recursively copies `cnt` u8-vec lanes from `src[s-off..]` into unique `dst[d-off..]`. */
// local
/** @unique dst: !u8-vec, -> !u8-vec */
function xaeT21CopyU8(dst: Uint8Array, src: Uint8Array, sOff: bigint, dOff: bigint, cnt: bigint): Uint8Array {
  if ((cnt <= 0n)) {
    return dst;
  } else {
    return xaeT21CopyU8(u8VecSet(dst, dOff, al_vec_ref(src, sOff)), src, al_wrap((sOff + 1n)), al_wrap((dOff + 1n)), al_wrap((cnt - 1n)));
  }
}

/** Allocates a fresh vector of `fam` containing `a[0..na)` followed by `b[0..nb)`. */
// local
function xaeT21AppendFam(fam: string, a: unknown, b: unknown, na: bigint, nb: bigint): unknown {
  const tot = al_wrap((na + nb));
  switch (fam) {
    case sym("vec"):
    {
      return xaeT21CopyVec(xaeT21CopyVec(new Array(al_idx(tot)).fill(null), a, 0n, 0n, na), b, 0n, na, nb);
    }
    case sym("i64"):
    {
      return xaeT21CopyI64(xaeT21CopyI64(new Array(al_idx(tot)).fill(0n), a, 0n, 0n, na), b, 0n, na, nb);
    }
    case sym("f64"):
    {
      return xaeT21CopyF64(xaeT21CopyF64(new Float64Array(al_idx(tot)).fill(Number(0.0)), a, 0n, 0n, na), b, 0n, na, nb);
    }
    case sym("f32"):
    {
      return xaeT21CopyF32(xaeT21CopyF32(new Float32Array(al_idx(tot)).fill(0.0), a, 0n, 0n, na), b, 0n, na, nb);
    }
    case sym("i32"):
    {
      return xaeT21CopyI32(xaeT21CopyI32(new Int32Array(al_idx(tot)).fill(Number(0n)), a, 0n, 0n, na), b, 0n, na, nb);
    }
    default:
    {
      return xaeT21CopyU8(xaeT21CopyU8(new Uint8Array(al_idx(tot)).fill(Number(0n)), a, 0n, 0n, na), b, 0n, na, nb);
    }
  }
}

/** Allocates a fresh vector of `fam` containing `v[0..n)` followed by validated element `x`. */
// local
function xaeT21PushFam(fam: string, v: unknown, n: bigint, x: unknown): unknown {
  const tot = al_wrap((n + 1n));
  switch (fam) {
    case sym("vec"):
    {
      return vecSet(xaeT21CopyVec(new Array(al_idx(tot)).fill(null), v, 0n, 0n, n), n, x);
    }
    case sym("i64"):
    {
      return i64VecSet(xaeT21CopyI64(new Array(al_idx(tot)).fill(0n), v, 0n, 0n, n), n, x);
    }
    case sym("f64"):
    {
      return f64VecSet(xaeT21CopyF64(new Float64Array(al_idx(tot)).fill(Number(0.0)), v, 0n, 0n, n), n, x);
    }
    case sym("f32"):
    {
      return f32VecSet(xaeT21CopyF32(new Float32Array(al_idx(tot)).fill(0.0), v, 0n, 0n, n), n, x);
    }
    case sym("i32"):
    {
      return i32VecSet(xaeT21CopyI32(new Int32Array(al_idx(tot)).fill(Number(0n)), v, 0n, 0n, n), n, x);
    }
    default:
    {
      return u8VecSet(xaeT21CopyU8(new Uint8Array(al_idx(tot)).fill(Number(0n)), v, 0n, 0n, n), n, x);
    }
  }
}

/** Allocates a fresh vector of `fam` containing `v[lo..lo+cnt)`. */
// local
function xaeT21SubFam(fam: string, v: unknown, lo: bigint, cnt: bigint): unknown {
  switch (fam) {
    case sym("vec"):
    {
      return xaeT21CopyVec(new Array(al_idx(cnt)).fill(null), v, lo, 0n, cnt);
    }
    case sym("i64"):
    {
      return xaeT21CopyI64(new Array(al_idx(cnt)).fill(0n), v, lo, 0n, cnt);
    }
    case sym("f64"):
    {
      return xaeT21CopyF64(new Float64Array(al_idx(cnt)).fill(Number(0.0)), v, lo, 0n, cnt);
    }
    case sym("f32"):
    {
      return xaeT21CopyF32(new Float32Array(al_idx(cnt)).fill(0.0), v, lo, 0n, cnt);
    }
    case sym("i32"):
    {
      return xaeT21CopyI32(new Int32Array(al_idx(cnt)).fill(Number(0n)), v, lo, 0n, cnt);
    }
    default:
    {
      return xaeT21CopyU8(new Uint8Array(al_idx(cnt)).fill(Number(0n)), v, lo, 0n, cnt);
    }
  }
}

/** Validates an element for `vec-push` with exact compiled `<k>-set` error wording and signed 64-bit i64 lanes. */
// local
function xaeT21ChkElem(fam: string, x: unknown): unknown {
  switch (fam) {
    case sym("vec"):
    {
      return x;
    }
    case sym("i64"):
    {
      if (al_truthy(xaeFix64p(x))) {
        return x;
      } else {
        return xaeRaise("Expected integer");
      }
    }
    case sym("f64"):
    {
      if ((f64p(x) || numberp(x))) {
        return x;
      } else {
        return xaeRaise(("expected an f64 value, got " + xaeTypeName(x)));
      }
    }
    case sym("f32"):
    {
      if ((f64p(x) || numberp(x))) {
        return x;
      } else {
        return xaeRaise("Expected integer");
      }
    }
    case sym("i32"):
    {
      if (((!numberp(x)) || f64p(x))) {
        return xaeRaise("Expected integer");
      } else if (((x < -2147483648n) || (x > 2147483647n))) {
        return xaeRaise("i32 element out of range (expected -2147483648..2147483647)");
      } else {
        return x;
      }
    }
    default:
    {
      if (((!numberp(x)) || f64p(x))) {
        return xaeRaise("Expected integer");
      } else if (((x < 0n) || (x > 255n))) {
        return xaeRaise("u8 element out of range (expected 0..255)");
      } else {
        return x;
      }
    }
  }
}

/** Requires a 61-bit fixnum index for slicing forms, raising Runtime type error (precedence level 2) otherwise. */
// local
function xaeT21ReqFx(v: unknown): bigint {
  if ((numberp(v) && (!f64p(v)) && al_truthy(xaeFix61p(v)))) {
    return v;
  } else {
    return xaeRaise("Runtime type error");
  }
}

/** Builtin handler for `vec-append`: checks arg0 kind, arg1 matching family, and family size cap before copying. */
// local
function xaeBVecAppend(args: unknown): unknown {
  xaeArity2(args, "vec-append");
  const a = head(args);
  const b = head(tail(args));
  const fa = xaeT21VecxFam(a);
  if ((fa === null)) {
    return xaeRaise("Runtime type error");
  } else {
    const fb = xaeT21VecxFam(b);
    if ((!(al_eq(fa, fb)))) {
      return xaeRaise("Runtime type error");
    } else {
      const na = xaeT21VecxLen(fa, a);
      const nb = xaeT21VecxLen(fa, b);
      if (((na + nb) > xaeT21VecxMax(fa))) {
        return xaeRaise("Index out of bounds");
      } else {
        return xaeT21AppendFam(fa, a, b, na, nb);
      }
    }
  }
}

/** Builtin handler for `vec-push`: checks arg0 kind, element conversion, and family size cap before copying. */
// local
function xaeBVecPush(args: unknown): unknown {
  xaeArity2(args, "vec-push");
  const v = head(args);
  const fam = xaeT21VecxFam(v);
  if ((fam === null)) {
    return xaeRaise("Runtime type error");
  } else {
    const x = xaeT21ChkElem(fam, head(tail(args)));
    const n = xaeT21VecxLen(fam, v);
    if (((n + 1n) > xaeT21VecxMax(fam))) {
      return xaeRaise("Index out of bounds");
    } else {
      return xaeT21PushFam(fam, v, n, x);
    }
  }
}

/** Builtin handler for `vec-sub`: checks arg0 kind, fixnum lo/hi, and 0 <= lo <= hi <= len before copying. */
// local
function xaeBVecSub(args: unknown): unknown {
  xaeArity3(args, "vec-sub");
  const v = head(args);
  const fam = xaeT21VecxFam(v);
  if ((fam === null)) {
    return xaeRaise("Runtime type error");
  } else {
    const lo = xaeT21ReqFx(head(tail(args)));
    const hi = xaeT21ReqFx(nth(2n, args));
    const n = xaeT21VecxLen(fam, v);
    if (((lo < 0n) || (hi < lo) || (hi > n))) {
      return xaeRaise("Index out of bounds");
    } else {
      return xaeT21SubFam(fam, v, lo, al_wrap((hi - lo)));
    }
  }
}

/** Builtin handler for `vec-take` and `vec-drop`: checks arg0 kind, fixnum k, and 0 <= k <= len before slicing. */
// local
function xaeBVecTakeDrop(isTake: boolean, bname: string, args: unknown): unknown {
  xaeArity2(args, bname);
  const v = head(args);
  const fam = xaeT21VecxFam(v);
  if ((fam === null)) {
    return xaeRaise("Runtime type error");
  } else {
    const k = xaeT21ReqFx(head(tail(args)));
    const n = xaeT21VecxLen(fam, v);
    if (((k < 0n) || (k > n))) {
      return xaeRaise("Index out of bounds");
    } else {
      return xaeT21SubFam(fam, v, (al_truthy(isTake) ? 0n : k), (al_truthy(isTake) ? k : al_wrap((n - k))));
    }
  }
}

/** Builtin handler for `vec-tail`: checks arg0 kind and 1 <= len before returning slice [1, len). */
// local
function xaeBVecTail(args: unknown): unknown {
  const v = xaeArity1(args, "vec-tail");
  const fam = xaeT21VecxFam(v);
  if ((fam === null)) {
    return xaeRaise("Runtime type error");
  } else {
    const n = xaeT21VecxLen(fam, v);
    if ((n < 1n)) {
      return xaeRaise("Index out of bounds");
    } else {
      return xaeT21SubFam(fam, v, 1n, al_wrap((n - 1n)));
    }
  }
}

/** Registers the six Wave-T21 Pillar C vector builtins in the global evaluator binding map. */
export function xaeT21RegBuiltins(m: XaeSymMap): XaeSymMap {
  return xaeRegBuiltins(
    m,
    [
      sym("vec-append"),
      sym("vec-push"),
      sym("vec-sub"),
      sym("vec-take"),
      sym("vec-drop"),
      sym("vec-tail")
    ]
  );
}

/** Dispatches the six Wave-T21 Pillar C vector builtins from `xae-dispatch-pure-tail`. */
export function xaeT21Dispatch(bname: unknown, argVals: unknown, genv: unknown): unknown {
  switch (bname) {
    case sym("vec-append"):
    {
      return xaeBVecAppend(argVals);
    }
    case sym("vec-push"):
    {
      return xaeBVecPush(argVals);
    }
    case sym("vec-sub"):
    {
      return xaeBVecSub(argVals);
    }
    case sym("vec-take"):
    {
      return xaeBVecTakeDrop(true, "vec-take", argVals);
    }
    case sym("vec-drop"):
    {
      return xaeBVecTakeDrop(null, "vec-drop", argVals);
    }
    default:
    {
      return xaeBVecTail(argVals);
    }
  }
}

/** Recognizes a canonical compound linear length slot `("lin" c0 ((v1 . c1) ...))`. */
export function xaeT21VlinP(x: unknown): boolean {
  return (pairp(x) && al_equal(head(x), "lin"));
}

/** Recognizes a reader/normalizer float literal (`4.0` or `(quote 4.0)` after `xae-norm-f64-lits`). */
export function xaeT21F64LitP(x: unknown): boolean {
  return (
    f64p(x) ||
    (
      pairp(x) &&
      (
        al_eq(head(x), sym("quote")) &&
        (pairp(tail(x)) && (al_bool((tail(tail(x)) === null)) && f64p(head(tail(x)))))
      )
    )
  );
}

/** Tests whether `x` is an integer literal (fixnum or BigInt, not float). */
// local
function xaeT21IntLitP(x: unknown): boolean {
  return (numberp(x) && al_bool((!f64p(x))));
}

/** Checks whether integer `x` lies within the signed bound `[-lim, lim]`. */
// local
function xaeT21InBoundP(x: unknown, lim: bigint): boolean {
  return (al_truthy(xaeT21IntLitP(x)) ? (al_bool((x >= (0n - lim))) && al_bool((x <= lim))) : null);
}

/** Compares two strings lexicographically by byte value, returning -1, 0, or 1. */
// local
function xaeT21StrCmpLoop(a: string, b: string, i: bigint, na: bigint, nb: bigint): bigint {
  if (((i >= na) && (i >= nb))) {
    return 0n;
  } else if ((i >= na)) {
    return -1n;
  } else if ((i >= nb)) {
    return 1n;
  } else {
    const ca = al_at(a, i);
    const cb = al_at(b, i);
    if ((ca < cb)) {
      return -1n;
    } else if ((ca > cb)) {
      return 1n;
    } else {
      return xaeT21StrCmpLoop(a, b, al_wrap((i + 1n)), na, nb);
    }
  }
}

/** Lexicographic string comparator for sorting canonical linear length variables by lowercase name. */
// local
function xaeT21StrCmp(a: string, b: string): bigint {
  return xaeT21StrCmpLoop(a, b, 0n, al_len(a), al_len(b));
}

/** Expands a canonical slot (integer, variable string, or `("lin" c ts)`) into `(c ts)`. */
// local
function xaeT21Parts(x: unknown): unknown {
  if (al_truthy(xaeT21VlinP(x))) {
    return tail(x);
  } else if (al_truthy(xaeT21IntLitP(x))) {
    return [x, null];
  } else if (stringp(x)) {
    return [0n, [cons(x, 1n)]];
  } else {
    return null;
  }
}

/** Inserts signed term `(v . c)` into sorted alist `ts`, merging equal keys and dropping zero terms. */
// local
function xaeT21Insert(v: string, c: bigint, ts: unknown, acc: unknown): unknown {
  if ((c === 0n)) {
    return cons(true, append(reverse(acc), ts));
  } else if ((ts === null)) {
    return cons(true, reverse(cons(cons(v, c), acc)));
  } else {
    const e = head(ts);
    const cmp = xaeT21StrCmp(v, head(e));
    if ((cmp < 0n)) {
      return cons(true, append(reverse(cons(cons(v, c), acc)), ts));
    } else if ((cmp > 0n)) {
      return xaeT21Insert(v, c, tail(ts), cons(e, acc));
    } else {
      const n = (c + tail(e));
      if ((!(al_truthy(xaeT21InBoundP(n, 1073741824n))))) {
        return null;
      } else if ((n === 0n)) {
        return cons(true, append(reverse(acc), tail(ts)));
      } else {
        return cons(true, append(reverse(cons(cons(v, n), acc)), tail(ts)));
      }
    }
  }
}

/** Merges all `(v . c)` terms in `xs` into sorted alist `ts`, returning nil on intermediate overflow. */
// local
function xaeT21InsertAll(xs: unknown, ts: unknown): unknown {
  if ((xs === null)) {
    return cons(true, ts);
  } else {
    const it = head(xs);
    const c = tail(it);
    const r = (al_truthy(xaeT21InBoundP(c, 1073741824n)) ? xaeT21Insert(head(it), c, ts, null) : null);
    if ((r === null)) {
      return null;
    } else {
      return xaeT21InsertAll(tail(xs), tail(r));
    }
  }
}

/** Checks that every term coefficient in `ts` stays within `[-lim, lim]`. */
// local
function xaeT21CoeffsInBoundP(ts: unknown, lim: bigint): boolean {
  if ((ts === null)) {
    return true;
  } else if (al_truthy(xaeT21InBoundP(tail(head(ts)), lim))) {
    return xaeT21CoeffsInBoundP(tail(ts), lim);
  } else {
    return null;
  }
}

/** Collapses a canonical `(c ts)` pair to an integer or atomic variable string when possible. */
// local
function xaeT21Collapse(c: unknown, ts: unknown): unknown {
  if ((ts === null)) {
    return c;
  } else if (((c === 0n) && (tail(ts) === null) && (tail(head(ts)) === 1n))) {
    return head(head(ts));
  } else {
    return ["lin", c, ts];
  }
}

/** Scales every coefficient in work term list `ts` by `k` under the 2^30 intermediate limit. */
// local
function xaeT21ScaleTerms(ts: unknown, k: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return cons(true, reverse(acc));
  } else {
    const n = (k * tail(head(ts)));
    if (al_truthy(xaeT21InBoundP(n, 1073741824n))) {
      return xaeT21ScaleTerms(tail(ts), k, ((n === 0n) ? acc : cons(cons(head(head(ts)), n), acc)));
    } else {
      return null;
    }
  }
}

/** Adds two bounded work forms `(c ts)` under the 2^30 intermediate limit and 16-term cap. */
// local
function xaeT21WorkAdd(a: unknown, b: unknown): unknown {
  if ((al_truthy(a) && al_truthy(b))) {
    const c = (head(a) + head(b));
    const r = xaeT21InsertAll(head(tail(b)), head(tail(a)));
    if ((al_truthy(r) &&
      al_truthy(xaeT21InBoundP(c, 1073741824n)) &&
      (xaeProperListLenLoop(tail(r), 0n) <= 16n))) {
      return [c, tail(r)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Scales a bounded work form `(c ts)` by `k` under the 2^30 intermediate limit. */
// local
function xaeT21WorkScale(a: unknown, k: unknown): unknown {
  if ((al_truthy(a) && al_truthy(xaeT21InBoundP(k, 1073741824n)))) {
    const c = (head(a) * k);
    const r = xaeT21ScaleTerms(head(tail(a)), k, null);
    if ((al_truthy(r) && al_truthy(xaeT21InBoundP(c, 1073741824n)))) {
      return [c, tail(r)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Finalizes a work form into a canonical slot only when constant and coefficients lie within [-1048576, 1048576]. */
// local
function xaeT21WorkSlot(w: unknown): unknown {
  if ((al_truthy(w) &&
    al_truthy(xaeT21InBoundP(head(w), 1048576n)) &&
    al_truthy(xaeT21CoeffsInBoundP(head(tail(w)), 1048576n)))) {
    return xaeT21Collapse(head(w), head(tail(w)));
  } else {
    return null;
  }
}

/** Raises C7 when a declared length expression exceeds parse, variable, or canonicalization budgets. */
// local
function xaeT21BudgetError(expr: unknown): unknown {
  return xaeRaise(("Type error: length " + xaeFormatSexp(expr) + " exceeds the length budget"));
}

/** Raises C1 when a declared length literal or folded constant is negative. */
// local
function xaeT21NegativeError(n: unknown): unknown {
  return xaeRaise(("Type error: length " + al_str(n) + " is negative"));
}

/** Pushes operand nodes onto the bounded parser scan worklist with incremented depth. */
// local
function xaeT21PushNodes(xs: unknown, depth: bigint, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaeT21PushNodes(tail(xs), depth, cons(cons(head(xs), depth), acc));
  }
}

/** Scans a length expression for the 32-node, depth-8, and 8-distinct-variable budgets, collecting all source names. */
// local
function xaeT21Scan(pending: unknown, count: bigint, names: unknown, expr: unknown, signed: boolean): unknown {
  if ((pending === null)) {
    const ks = mapKeys(names);
    if ((xaeProperListLenLoop(ks, 0n) > 8n)) {
      return xaeT21BudgetError(expr);
    } else {
      return ks;
    }
  } else if (((count >= 32n) || (tail(head(pending)) > 8n))) {
    return xaeT21BudgetError(expr);
  } else {
    const node = head(head(pending));
    const depth = tail(head(pending));
    const rem = tail(pending);
    const nm = (al_truthy(xaeT12LenSymP(node)) ? stringDowncase(al_str(node)) : null);
    if (al_truthy(xaeT21F64LitP(node))) {
      return xaeT21BudgetError(expr);
    } else if ((pairp(node) && al_truthy(xaeCaseProperP(node)))) {
      return xaeT21Scan(xaeT21PushNodes(tail(node), al_wrap((depth + 1n)), rem), al_wrap((count + 1n)), names, expr, signed);
    } else if ((al_truthy(xaeT21IntLitP(node)) && (!al_truthy(signed)) && (node < 0n))) {
      return xaeT21NegativeError(node);
    } else {
      return xaeT21Scan(rem, al_wrap((count + 1n)), ((nm === null) ? names : mapPut(names, nm, true)), expr, signed);
    }
  }
}

/** Reduces a variadic `+` sum of length subexpressions into a bounded work form. */
// local
function xaeT21ParseSum(xs: unknown, w: unknown, expr: unknown, signed: boolean): unknown {
  if (((xs === null) || (w === null))) {
    return w;
  } else {
    return xaeT21ParseSum(tail(xs), xaeT21WorkAdd(w, xaeT21ParseWork(head(xs), expr, signed)), expr, signed);
  }
}

/** Normalizes one compound length operator (`+`, `-`, `*`), raising exact C2/C7/C8 diagnostics on invalid forms. */
// local
function xaeT21ParseOp(x: unknown, expr: unknown, signed: boolean): unknown {
  const op = (
    (symbolp(head(x)) && (!(head(x) === null)))
      ? stringDowncase(al_str(head(x)))
      : xaeFormatSexp(head(x))
  );
  const xs = tail(x);
  const n = xaeProperListLenLoop(xs, 0n);
  if (al_equal(op, "+")) {
    if (((n >= 2n) && (n <= 8n))) {
      return xaeT21ParseSum(xs, [0n, null], expr, signed);
    } else {
      return xaeT21BudgetError(expr);
    }
  } else if (al_equal(op, "-")) {
    if ((n === 2n)) {
      return xaeT21WorkAdd(xaeT21ParseWork(head(xs), expr, signed), xaeT21WorkScale(xaeT21ParseWork(head(tail(xs)), expr, signed), -1n));
    } else {
      return xaeT21BudgetError(expr);
    }
  } else if (al_equal(op, "*")) {
    if ((!(n === 2n))) {
      return xaeT21BudgetError(expr);
    } else if (al_truthy(xaeT21InBoundP(head(xs), 1048576n))) {
      return xaeT21WorkScale(xaeT21ParseWork(head(tail(xs)), expr, signed), head(xs));
    } else if (al_truthy(xaeT21InBoundP(head(tail(xs)), 1048576n))) {
      return xaeT21WorkScale(xaeT21ParseWork(head(xs), expr, signed), head(tail(xs)));
    } else if ((al_truthy(xaeT21IntLitP(head(xs))) || al_truthy(xaeT21IntLitP(head(tail(xs)))))) {
      return xaeT21BudgetError(expr);
    } else {
      return xaeRaise(("Type error: nonlinear length " + xaeFormatSexp(x) + ": a length may multiply a variable only by a non-negative integer literal"));
    }
  } else {
    return xaeRaise(("Type error: " + op + " is not a length operator; lengths use +, - and * by an integer literal"));
  }
}

/** Parses a length subexpression into a bounded work form `(c ts)`. */
// local
function xaeT21ParseWork(x: unknown, expr: unknown, signed: boolean): unknown {
  const nm = (al_truthy(xaeT12LenSymP(x)) ? stringDowncase(al_str(x)) : null);
  if (al_truthy(xaeT21F64LitP(x))) {
    return xaeT21BudgetError(expr);
  } else if (al_truthy(xaeT21InBoundP(x, 1048576n))) {
    return [x, null];
  } else if (al_truthy(xaeT21IntLitP(x))) {
    return xaeT21BudgetError(expr);
  } else if ((!(nm === null))) {
    return [0n, [cons(nm, 1n)]];
  } else if ((pairp(x) && al_truthy(xaeCaseProperP(x)))) {
    return xaeT21ParseOp(x, expr, signed);
  } else {
    return xaeRaise(("Type error: " + xaeFormatSexp(x) + " is not a length operator; lengths use +, - and * by an integer literal"));
  }
}

/** Parses and canonicalizes a length expression, returning `(slot source-names)` or raising exact C1/C2/C7/C8. */
export function xaeT21ParseData(expr: unknown, signed: boolean): unknown {
  const names = xaeT21Scan([cons(expr, 1n)], 0n, new Map(), expr, signed);
  const slot = xaeT21WorkSlot(xaeT21ParseWork(expr, expr, signed));
  if ((slot === null)) {
    return xaeT21BudgetError(expr);
  } else if (((!al_truthy(signed)) && al_truthy(xaeT21IntLitP(slot)) && (slot < 0n))) {
    return xaeT21NegativeError(slot);
  } else {
    return [slot, names];
  }
}

/** Non-raising shape check recognizing compound linear length expressions (`+`, `-`, `*`) for type disambiguation. */
export function xaeT21LenShapeP(x: unknown): boolean {
  return (
    pairp(x)
      ? (
        al_truthy(xaeCaseProperP(x))
          ? (
            symbolp(head(x))
              ? (
                (!(head(x) === null))
                  ? (() => {
                    const op = stringDowncase(al_str(head(x)));
                    return (al_equal(op, "+") || (al_equal(op, "-") || al_equal(op, "*")));
                  })()
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Chunks sums with more than eight terms into deterministic right-associated seven-term groups. */
// local
function xaeT21SumTail(xs: unknown, n: bigint): unknown {
  if ((xs === null)) {
    return null;
  } else if (((n === 0n) && pairp(tail(xs)))) {
    return [cons(sym("+"), xaeT21SumTail(xs, 7n))];
  } else {
    return cons(head(xs), xaeT21SumTail(tail(xs), al_wrap((n - 1n))));
  }
}

/** Formats a list of summands into an atomic expression or a bounded `+` S-expression. */
// local
function xaeT21SumTree(xs: unknown): unknown {
  if ((xs === null)) {
    return 0n;
  } else if ((tail(xs) === null)) {
    return head(xs);
  } else if ((xaeProperListLenLoop(xs, 0n) <= 8n)) {
    return cons(sym("+"), xs);
  } else {
    return cons(sym("+"), xaeT21SumTail(xs, 7n));
  }
}

/** Collects printed terms matching `sign` (0: all signed, 1: positive, -1: negated negative). */
// local
function xaeT21PrintTerms(ts: unknown, sign: bigint, acc: unknown): unknown {
  if ((ts === null)) {
    return reverse(acc);
  } else {
    const it = head(ts);
    const c = tail(it);
    const v = stringToSymbol(head(it));
    const k = ((sign === -1n) ? (0n - c) : c);
    return xaeT21PrintTerms(tail(ts), sign, (((sign === 0n) || (k > 0n)) ? cons(((k === 1n) ? v : [sym("*"), k, v]), acc) : acc));
  }
}

/** Formats a canonical length slot into grammar-valid user-facing text without negative literals. */
export function xaeT21FmtUser(x: unknown): string {
  const w = xaeT21Parts(x);
  const c = head(w);
  const ts = head(tail(w));
  const ps = xaeT21PrintTerms(ts, 1n, ((c > 0n) ? [c] : null));
  const ns = xaeT21PrintTerms(ts, -1n, ((c < 0n) ? [(0n - c)] : null));
  return xaeFormatSexp(((ns === null) ? xaeT21SumTree(ps) : [sym("-"), xaeT21SumTree(ps), xaeT21SumTree(ns)]));
}

/** Encodes a compound canonical slot using the uppercase `#L:` prefix unreachable by lowercased variable names. */
export function xaeT21DescSuffix(lin: unknown): string {
  const c = head(tail(lin));
  const ts = nth(2n, lin);
  const xs = xaeT21PrintTerms(ts, 0n, ((c === 0n) ? null : [c]));
  return ("#L:" + xaeFormatSexp(xaeT21SumTree(xs)));
}

/** Parses a `#L:...` descriptor suffix back into its canonical compound length slot, or nil. */
export function xaeT21DescParse(suf: string): unknown {
  if (((al_len(suf) >= 3n) && al_truthy(stringEqAt(suf, 0n, "#L:")))) {
    return head(xaeT21ParseData(head(parseLisp(al_sub(suf, 3n, al_len(suf)))), true));
  } else {
    return null;
  }
}

/** Normalizes a compound length argument of `(vec T L)` or `(<fam> L)` into its runtime descriptor. */
export function xaeT21NormVecLen(kind: string, expr: unknown): string {
  const slot = head(xaeT21ParseData(expr, null));
  if (al_truthy(xaeT21VlinP(slot))) {
    return (xaeT12LenPfx(kind) + xaeT21DescSuffix(slot));
  } else if (stringp(slot)) {
    return xaeT12LenvarPt(kind, stringToSymbol(slot));
  } else {
    return (xaeT12LenPfx(kind) + al_str(slot));
  }
}

/** Validates that every source variable in a compound length (including cancelled ones) is declared in `tpset`. */
// local
function xaeT21ChkNames(ns: unknown, tpset: unknown, texpr: unknown): unknown {
  if ((ns === null)) {
    return true;
  } else if (al_truthy(xaeLrTpP(tpset, head(ns)))) {
    return xaeT21ChkNames(tail(ns), tpset, texpr);
  } else {
    return xaeRaise(("Type error: undeclared length variable " + head(ns) + " in " + xaeFormatSexp(texpr)));
  }
}

/** Validates variable scoping for an atomic or compound length slot against the enclosing header's `tpset`. */
export function xaeT21ChkLenScope(x: unknown, tpset: unknown, texpr: unknown): unknown {
  if (pairp(x)) {
    return xaeT21ChkNames(head(tail(xaeT21ParseData(x, null))), tpset, texpr);
  } else {
    return xaeT12ChkLenvarScope(x, tpset, texpr);
  }
}

/** Extracts the base vector family head from a length-indexed descriptor prefix, or nil. */
// local
function xaeT21PfxKind(pt: string): string | null {
  if (al_truthy(xaeStrPfxP(pt, "vecn:"))) {
    return "vec";
  } else if (al_truthy(xaeStrPfxP(pt, "f64vn:"))) {
    return "f64-vec";
  } else if (al_truthy(xaeStrPfxP(pt, "i64vn:"))) {
    return "i64-vec";
  } else if (al_truthy(xaeStrPfxP(pt, "f32vn:"))) {
    return "f32-vec";
  } else if (al_truthy(xaeStrPfxP(pt, "i32vn:"))) {
    return "i32-vec";
  } else if (al_truthy(xaeStrPfxP(pt, "u8vn:"))) {
    return "u8-vec";
  } else {
    return null;
  }
}

/** Extracts the suffix after the first colon in a length-indexed vector descriptor. */
// local
function xaeT21PtSuffix(pt: string): string {
  const ci = stringFind(pt, ":", 0n);
  if ((ci >= 0n)) {
    return al_sub(pt, al_wrap((ci + 1n)), al_len(pt));
  } else {
    return "";
  }
}

/** Recognizes a non-optional compound-length vector descriptor (`vecn:#L:...`, `f64vn:#L:...`, etc.). */
export function xaeT21VlinPtP(pt: unknown): boolean {
  return (
    stringp(pt)
      ? (
        (!(xaeT21PfxKind(pt) === null))
          ? (() => {
            const suf = xaeT21PtSuffix(pt);
            return ((al_len(suf) >= 3n) ? stringEqAt(suf, 0n, "#L:") : null);
          })()
          : null
      )
      : null
  );
}

/** Returns the vector family head of a plain or optional compound-length descriptor, or nil. */
export function xaeT21VlinPtKind(pt: unknown): string | null {
  if ((!stringp(pt))) {
    return null;
  } else {
    const inner = (al_truthy(xaeStrPfxP(pt, "opt:")) ? al_sub(pt, 4n, al_len(pt)) : pt);
    if (al_truthy(xaeT21VlinPtP(inner))) {
      return xaeT21PfxKind(inner);
    } else {
      return null;
    }
  }
}

/** Recovers the canonical compound length slot from a plain or optional descriptor, or nil. */
export function xaeT21VlinPtLin(pt: unknown): unknown {
  if ((!stringp(pt))) {
    return null;
  } else {
    const inner = (al_truthy(xaeStrPfxP(pt, "opt:")) ? al_sub(pt, 4n, al_len(pt)) : pt);
    if (al_truthy(xaeT21VlinPtP(inner))) {
      return xaeT21DescParse(xaeT21PtSuffix(inner));
    } else {
      return null;
    }
  }
}

/** Checks the runtime vector family kind for a compound-length descriptor. */
export function xaeT21VlinKindOkP(pt: string, v: unknown): boolean {
  const k = xaeT21PfxKind(pt);
  if (al_equal(k, "vec")) {
    return xaePlainVecP(v);
  } else if (al_equal(k, "f64-vec")) {
    return al_bool((v instanceof Float64Array));
  } else if (al_equal(k, "i64-vec")) {
    return al_bool(Array.isArray(v));
  } else if (al_equal(k, "f32-vec")) {
    return al_bool((v instanceof Float32Array));
  } else if (al_equal(k, "i32-vec")) {
    return al_bool((v instanceof Int32Array));
  } else if (al_equal(k, "u8-vec")) {
    return al_bool((v instanceof Uint8Array));
  } else {
    return null;
  }
}

/** Formats a compound-length descriptor into readable user-facing type text for diagnostics. */
export function xaeT21VlinPtName(pt: string): string {
  const k = xaeT21PfxKind(pt);
  const lin = xaeT21DescParse(xaeT21PtSuffix(pt));
  const ls = xaeT21FmtUser(lin);
  if ((k === null)) {
    return pt;
  } else if (al_equal(k, "vec")) {
    return ("(vec _ " + ls + ")");
  } else {
    return ("(" + k + " " + ls + ")");
  }
}

/** Rejects any compound length expression nested inside a record field type with exact C9 wording. */
export function xaeT21ChkRecFieldNoLin(ft: unknown): boolean {
  return xaeT21ChkRecFieldLoop([ft]);
}

/** Iterative worklist enforcing atomic-only vector lengths inside record fields. */
// local
function xaeT21ChkRecFieldLoop(stk: unknown): boolean {
  if ((stk === null)) {
    return true;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (((!pairp(x)) || al_truthy(xaeT12QuoteTypeP(x)))) {
      return xaeT21ChkRecFieldLoop(rem);
    } else if ((symbolp(head(x)) && (!(head(x) === null)) && al_truthy(xaeCaseProperP(x)))) {
      const hs = xaeUnbangTypeStr(head(x));
      const args = tail(x);
      const n = xaeProperListLenLoop(args, 0n);
      if ((al_equal(hs, "vec") && (n === 2n) && pairp(head(tail(args))))) {
        return xaeRaise(("Type error: record field length " + xaeFormatSexp(head(tail(args))) + " must be a length variable or a literal"));
      } else if ((al_truthy(xaeTypedVecHeadP(hs)) && (n === 1n) && pairp(head(args)))) {
        return xaeRaise(("Type error: record field length " + xaeFormatSexp(head(args)) + " must be a length variable or a literal"));
      } else {
        return xaeT21ChkRecFieldLoop(append(args, rem));
      }
    } else {
      return xaeT21ChkRecFieldLoop(cons(head(x), cons(tail(x), rem)));
    }
  }
}

/** Converts an atomic `xlen:<hd>:<var>` descriptor back into a printable type sexp for `"rec:..."` encoding. */
export function xaeT21LenvarToSexp(pt: string): unknown {
  const hd = xaeT12LenvarHead(pt);
  const vs = stringToSymbol(xaeT12LenvarVar(pt));
  if (al_equal(hd, "vec")) {
    return [sym("vec"), sym("any"), vs];
  } else {
    return [stringToSymbol(hd), vs];
  }
}

/** Non-raising walk pushing every plausible length variable in compound `l` onto the role-check worklist. */
export function xaeT21RolesPushLen(l: unknown, rem: unknown): unknown {
  return xaeT21RolesLenLoop([l], rem);
}

/** Iterative leaf collector for compound length role checks in `xa_eval_t12s.aln`. */
// local
function xaeT21RolesLenLoop(stk: unknown, rem: unknown): unknown {
  if ((stk === null)) {
    return rem;
  } else {
    const x = head(stk);
    const r = tail(stk);
    if ((pairp(x) && al_truthy(xaeCaseProperP(x)))) {
      return xaeT21RolesLenLoop(append(tail(x), r), rem);
    } else if (al_truthy(xaeT12LenSymP(x))) {
      return xaeT21RolesLenLoop(r, cons(cons(x, true), rem));
    } else {
      return xaeT21RolesLenLoop(r, rem);
    }
  }
}

/** Recognizes expressions that could denote a Wave-T21 length expression for `xae-t12s-packed-sty` `<k>-make`. */
export function xaeT21MaybeLenExprP(x: unknown): boolean {
  if ((symbolp(x) && (!(x === null)))) {
    return true;
  } else if ((pairp(x) && symbolp(head(x)) && (!(head(x) === null)))) {
    const h = stringDowncase(al_str(head(x)));
    return (
      al_equal(h, "+") ||
      (
        al_equal(h, "-") ||
        (
          al_equal(h, "*") ||
          (
            al_equal(h, "len") ||
            (
              al_equal(h, "vec-len") ||
              (
                al_equal(h, "f64-vec-len") ||
                (
                  al_equal(h, "i64-vec-len") ||
                  (al_equal(h, "f32-vec-len") || (al_equal(h, "i32-vec-len") || al_equal(h, "u8-vec-len")))
                )
              )
            )
          )
        )
      )
    );
  } else {
    return null;
  }
}

/** True when every coefficient and the constant of a canonical linear slot are non-negative. */
// local
function xaeT21TermsNonnegP(ts: unknown): boolean {
  if ((ts === null)) {
    return true;
  } else if ((tail(head(ts)) > 0n)) {
    return xaeT21TermsNonnegP(tail(ts));
  } else {
    return null;
  }
}

/** Tests syntactic non-negativity (`c0 >= 0` and every `ci > 0`) of a canonical compound length slot. */
export function xaeT21NonnegSynP(lin: unknown): boolean {
  const w = xaeT21Parts(lin);
  return ((!(w === null)) ? ((head(w) >= 0n) ? xaeT21TermsNonnegP(head(tail(w))) : null) : null);
}

/** True when any parameter descriptor or the return descriptor carries a compound linear length. */
export function xaeT21SigHasLinP(pts: unknown, rt: unknown): boolean {
  return ((!(xaeT21VlinPtLin(rt) === null)) ? true : xaeT21PtsHasLinP(pts));
}

/** Checks whether any descriptor in parameter list `pts` carries a compound linear length. */
// local
function xaeT21PtsHasLinP(pts: unknown): boolean {
  return (
    pairp(pts)
      ? ((!(xaeT21VlinPtLin(head(pts)) === null)) ? true : xaeT21PtsHasLinP(tail(pts)))
      : null
  );
}

/** Extracts direct required atomic length-variable field occurrences from a non-nullable `"rec:..."` descriptor. */
// local
function xaeT21RecFieldOccs(idx: bigint, fields: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    const f = head(fields);
    const ksym = stringToSymbol(al_at(f, 0n));
    const optp = al_at(f, 1n);
    const ft = al_at(f, 2n);
    const vn = (al_truthy(optp) ? null : ((pairp(ft) && symbolp(head(ft)) && (!(head(ft) === null)) && al_truthy(xaeCaseProperP(ft))) ? (() => {
      const hs = stringDowncase(al_str(head(ft)));
      const as = tail(ft);
      const n = xaeProperListLenLoop(as, 0n);
      if ((al_equal(hs, "vec") && (n === 2n) && al_truthy(xaeT12LenSymP(head(tail(as)))))) {
        return stringDowncase(al_str(head(tail(as))));
      } else if ((al_truthy(xaeTypedVecHeadP(hs)) && (n === 1n) && al_truthy(xaeT12LenSymP(head(as))))) {
        return stringDowncase(al_str(head(as)));
      } else {
        return null;
      }
    })() : null));
    return xaeT21RecFieldOccs(idx, tail(fields), ((vn === null) ? acc : cons([idx, ksym, vn, null], acc)));
  }
}

/** Extracts length occurrences `#(param-idx field-ksym slot optp)` for one normalized parameter descriptor. */
// local
function xaeT21PtOccs(idx: bigint, pt: unknown): unknown {
  if ((!stringp(pt))) {
    return null;
  } else {
    const optp = xaeStrPfxP(pt, "opt:");
    const inn = (al_truthy(optp) ? al_sub(pt, 4n, al_len(pt)) : pt);
    const lin = xaeT21VlinPtLin(pt);
    if ((!(lin === null))) {
      return [[idx, null, lin, optp]];
    } else if (al_truthy(xaeT12LenvarPtP(inn))) {
      return [[idx, null, xaeT12LenvarVar(inn), optp]];
    } else if (((!al_truthy(optp)) && al_truthy(xaeStrPfxP(pt, "rec:")))) {
      const parsed = parseLisp(al_sub(pt, 4n, al_len(pt)));
      if ((pairp(parsed) && al_truthy(xaeT15RecordFormP(head(parsed))))) {
        return xaeT21RecFieldOccs(idx, al_at(xaeT15ParseRecord(head(parsed)), 1n), null);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Collects all parameter length occurrences in source order across `pts`. */
// local
function xaeT21CollectOccs(pts: unknown, idx: bigint, acc: unknown): unknown {
  if ((pts === null)) {
    return acc;
  } else {
    return xaeT21CollectOccs(tail(pts), al_wrap((idx + 1n)), append(acc, xaeT21PtOccs(idx, head(pts))));
  }
}

/** True when variable name `v` appears in any occurrence in `occs` (atomic or compound). */
// local
function xaeT21MentionedP(v: string, occs: unknown): boolean {
  if ((occs === null)) {
    return null;
  } else {
    const slot = al_at(head(occs), 2n);
    return (
      (stringp(slot) && al_equal(v, slot))
        ? true
        : al_or(
          (al_truthy(xaeT21VlinP(slot)) ? al_bool((!(assoc(v, nth(2n, slot)) === null))) : null),
          () => xaeT21MentionedP(v, tail(occs))
        )
    );
  }
}

/** Pass 1 of anchor discovery: records the leftmost non-nullable atomic anchor for each variable. */
// local
function xaeT21AnchorAtoms(occs: unknown, amap: unknown): unknown {
  if ((occs === null)) {
    return amap;
  } else {
    const o = head(occs);
    const slot = al_at(o, 2n);
    const optp = al_at(o, 3n);
    return xaeT21AnchorAtoms(tail(occs), (
      (stringp(slot) && (!al_truthy(optp)) && (!amap.has(slot)))
        ? mapPut(amap, slot, [sym("atom"), al_at(o, 0n), al_at(o, 1n)])
        : amap
    ));
  }
}

/** Pass 2 of anchor discovery: installs self-anchors `c0 + k*v` (k >= 1, sole occurrence, non-nullable). */
// local
function xaeT21AnchorSelves(occs: unknown, before: unknown, amap: unknown): unknown {
  if ((occs === null)) {
    return amap;
  } else {
    const o = head(occs);
    const slot = al_at(o, 2n);
    const optp = al_at(o, 3n);
    const ts = (al_truthy(xaeT21VlinP(slot)) ? nth(2n, slot) : null);
    const others = append(before, tail(occs));
    const amap1 = (
      ((!al_truthy(optp)) &&
        pairp(ts) &&
        (tail(ts) === null) &&
        (tail(head(ts)) > 0n) &&
        (!amap.has(head(head(ts)))) &&
        (!(al_truthy(xaeT21MentionedP(head(head(ts)), others)))))
        ? mapPut(amap, head(head(ts)), [sym("self"), al_at(o, 0n), head(tail(slot)), tail(head(ts))])
        : amap
    );
    return xaeT21AnchorSelves(tail(occs), cons(o, before), amap1);
  }
}

/** Builds the anchor map `var -> #(atom idx ksym) | #(self idx c0 k)` for a signature's occurrences. */
// local
function xaeT21AnchorMap(occs: unknown): unknown {
  return xaeT21AnchorSelves(occs, null, xaeT21AnchorAtoms(occs, new Map()));
}

/** Verifies every variable in compound slot `lin` has an anchor in `amap`, raising exact C3 otherwise. */
// local
function xaeT21ChkTermsAnchored(ts: unknown, lin: unknown, amap: unknown): boolean {
  if ((ts === null)) {
    return true;
  } else {
    const v = head(head(ts));
    if (amap.has(v)) {
      return xaeT21ChkTermsAnchored(tail(ts), lin, amap);
    } else {
      return xaeRaise(("Type error: length parameter " + v + " in " + xaeT21FmtUser(lin) + " has no guaranteed-present anchor; give some non-nullable parameter the length " + v));
    }
  }
}

/** Verifies anchoring for every compound parameter occurrence in `occs`. */
// local
function xaeT21ChkOccsAnchored(occs: unknown, amap: unknown): boolean {
  if ((occs === null)) {
    return true;
  } else {
    const slot = al_at(head(occs), 2n);
    if (al_truthy(xaeT21VlinP(slot))) {
      xaeT21ChkTermsAnchored(nth(2n, slot), slot, amap);
    } else {
      true;
    }
    return xaeT21ChkOccsAnchored(tail(occs), amap);
  }
}

/** Validates at definition time that every compound length variable in `pts` or `rt` has a guaranteed anchor (C3). */
export function xaeT21ChkSigAnchors(pts: unknown, rt: unknown): boolean {
  if ((!(al_truthy(xaeT21SigHasLinP(pts, rt))))) {
    return true;
  } else {
    const occs = xaeT21CollectOccs(pts, 0n, null);
    const amap = xaeT21AnchorMap(occs);
    const rlin = xaeT21VlinPtLin(rt);
    xaeT21ChkOccsAnchored(occs, amap);
    if ((!(rlin === null))) {
      return xaeT21ChkTermsAnchored(nth(2n, rlin), rlin, amap);
    } else {
      return true;
    }
  }
}

/** Evaluates Phase 2 anchors (`atom` reads and `self` prerequisite checks) into exact integer bindings. */
// local
function xaeT21EvalAnchorsLoop(ks: unknown, amap: unknown, vals: unknown, vmap: unknown): unknown {
  if ((ks === null)) {
    return vmap;
  } else {
    const v = head(ks);
    const ent = (amap.get(v) ?? null);
    const tag = al_at(ent, 0n);
    const idx = al_at(ent, 1n);
    if (al_eq(tag, sym("atom"))) {
      const ksym = al_at(ent, 2n);
      const raw = nth(idx, vals);
      const tgt = ((ksym === null) ? raw : (raw.get(ksym) ?? null));
      const l = xaeT12ValLen(tgt);
      if ((l < 0n)) {
        return xaeRaise("Runtime type error");
      } else {
        return xaeT21EvalAnchorsLoop(tail(ks), amap, vals, mapPut(vmap, v, l));
      }
    } else {
      const c0 = al_at(ent, 2n);
      const k = al_at(ent, 3n);
      const l = xaeT12ValLen(nth(idx, vals));
      if (((l < 0n) || (l < c0) || ((k > 1n) && (!(al_mod((l - c0), k) === 0n))))) {
        return xaeRaise("Runtime type error");
      } else {
        return xaeT21EvalAnchorsLoop(tail(ks), amap, vals, mapPut(vmap, v, al_div((l - c0), k)));
      }
    }
  }
}

/** Evaluates a canonical compound length `lin` against exact integer anchor bindings `vmap` without wrapping. */
// local
function xaeT21EvalLinTerms(ts: unknown, vmap: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    const it = head(ts);
    const av = (vmap.get(head(it)) ?? null);
    return xaeT21EvalLinTerms(tail(ts), vmap, (acc + (tail(it) * av)));
  }
}

/** Evaluates `c0 + sum(ci * vmap[vi])` using arbitrary-precision integer arithmetic. */
// local
function xaeT21EvalLin(lin: unknown, vmap: unknown): unknown {
  return xaeT21EvalLinTerms(nth(2n, lin), vmap, head(tail(lin)));
}

/** True when compound occurrence `(idx, lin)` is the self-anchor of its sole variable in `amap`. */
// local
function xaeT21IsSelfOccP(idx: bigint, lin: unknown, amap: unknown): boolean {
  const ts = nth(2n, lin);
  if ((pairp(ts) && (tail(ts) === null))) {
    const ent = (amap.get(head(head(ts))) ?? null);
    return (
      al_bool((!(ent === null))) &&
      (al_eq(al_at(ent, 0n), sym("self")) && al_bool((al_at(ent, 1n) === idx)))
    );
  } else {
    return null;
  }
}

/** Phase 3a: verifies every atomic length occurrence agrees with its anchor or earlier nullable peer. */
// local
function xaeT21ChkAtomicOccs(occs: unknown, vals: unknown, vmap: unknown, seen: unknown): unknown {
  if ((occs === null)) {
    return true;
  } else {
    const o = head(occs);
    const slot = al_at(o, 2n);
    if ((!stringp(slot))) {
      return xaeT21ChkAtomicOccs(tail(occs), vals, vmap, seen);
    } else {
      const idx = al_at(o, 0n);
      const ksym = al_at(o, 1n);
      const optp = al_at(o, 3n);
      const raw = nth(idx, vals);
      if ((al_truthy(optp) && (raw === null))) {
        return xaeT21ChkAtomicOccs(tail(occs), vals, vmap, seen);
      } else {
        const tgt = ((ksym === null) ? raw : (raw.get(ksym) ?? null));
        const l = xaeT12ValLen(tgt);
        if (vmap.has(slot)) {
          if ((l === (vmap.get(slot) ?? null))) {
            return xaeT21ChkAtomicOccs(tail(occs), vals, vmap, seen);
          } else {
            return xaeRaise("Runtime type error");
          }
        } else if (seen.has(slot)) {
          if ((l === (seen.get(slot) ?? null))) {
            return xaeT21ChkAtomicOccs(tail(occs), vals, vmap, seen);
          } else {
            return xaeRaise("Runtime type error");
          }
        } else {
          return xaeT21ChkAtomicOccs(tail(occs), vals, vmap, mapPut(seen, slot, l));
        }
      }
    }
  }
}

/** Phase 3b: verifies non-negativity for every compound parameter (even when nullable nil) and equality when present. */
// local
function xaeT21ChkLinOccs(occs: unknown, vals: unknown, amap: unknown, vmap: unknown): unknown {
  if ((occs === null)) {
    return true;
  } else {
    const o = head(occs);
    const slot = al_at(o, 2n);
    if (((!al_truthy(xaeT21VlinP(slot))) || al_truthy(xaeT21IsSelfOccP(al_at(o, 0n), slot, amap)))) {
      return xaeT21ChkLinOccs(tail(occs), vals, amap, vmap);
    } else {
      const raw = nth(al_at(o, 0n), vals);
      const optp = al_at(o, 3n);
      const exp = xaeT21EvalLin(slot, vmap);
      if (((!al_truthy(xaeT21NonnegSynP(slot))) && (exp < 0n))) {
        return xaeRaise("Runtime type error");
      } else if ((al_truthy(optp) && (raw === null))) {
        return xaeT21ChkLinOccs(tail(occs), vals, amap, vmap);
      } else if ((!(xaeT12ValLen(raw) === exp))) {
        return xaeRaise("Runtime type error");
      } else {
        return xaeT21ChkLinOccs(tail(occs), vals, amap, vmap);
      }
    }
  }
}

/** Runs Phase 2 and Phase 3 entry length guards (after Phase 1 kinds/presence), including return nonneg before body. */
export function xaeT21CheckEntryGuards(pts: unknown, rt: unknown, vals: unknown, cname: string): unknown {
  if ((!(al_truthy(xaeT21SigHasLinP(pts, rt))))) {
    return xaeT12CheckLenvars(pts, vals, cname);
  } else {
    const occs = xaeT21CollectOccs(pts, 0n, null);
    const amap = xaeT21AnchorMap(occs);
    const vmap = xaeT21EvalAnchorsLoop(mapKeys(amap), amap, vals, new Map());
    const rlin = xaeT21VlinPtLin(rt);
    xaeT21ChkAtomicOccs(occs, vals, vmap, new Map());
    xaeT21ChkLinOccs(occs, vals, amap, vmap);
    if (((!(rlin === null)) && (!al_truthy(xaeT21NonnegSynP(rlin))) && (xaeT21EvalLin(rlin, vmap) < 0n))) {
      return xaeRaise("Runtime type error");
    } else {
      return true;
    }
  }
}

/** Recognizes a resolved Wave-T21 runtime return-length guard descriptor `#(xae-vlin-ret kind expected optp)`. */
export function xaeT21RetPtP(pt: unknown): boolean {
  return (vecp(pt) && (al_bool((al_len(pt) === 4n)) && al_eq(al_at(pt, 0n), sym("xae-vlin-ret"))));
}

/** Checks a returned value against a resolved `#(xae-vlin-ret kind expected optp)` exact-length descriptor. */
export function xaeT21RetOkP(pt: readonly unknown[], v: unknown): boolean {
  const kind = al_at(pt, 1n);
  const exp = al_at(pt, 2n);
  const optp = al_at(pt, 3n);
  if ((al_truthy(optp) && (v === null))) {
    return true;
  } else {
    const kOk = (al_equal(kind, "vec") ? xaePlainVecP(v) : (al_equal(kind, "f64-vec") ? al_bool((v instanceof Float64Array)) : (al_equal(kind, "i64-vec") ? al_bool(Array.isArray(v)) : (al_equal(kind, "f32-vec") ? al_bool((v instanceof Float32Array)) : (al_equal(kind, "i32-vec") ? al_bool((v instanceof Int32Array)) : (al_equal(kind, "u8-vec") ? al_bool((v instanceof Uint8Array)) : null))))));
    return (al_truthy(kOk) ? al_bool((xaeT12ValLen(v) === exp)) : null);
  }
}

/** Resolves a compound or self/record-anchored atomic return length against entry arguments before body runs. */
export function xaeT21RtLenvar(rt: unknown, pts: unknown, vals: unknown): unknown {
  if ((!(al_truthy(xaeT21SigHasLinP(pts, rt))))) {
    return xaeT12RtLenvar(rt, pts, vals);
  } else {
    const occs = xaeT21CollectOccs(pts, 0n, null);
    const amap = xaeT21AnchorMap(occs);
    const vmap = xaeT21EvalAnchorsLoop(mapKeys(amap), amap, vals, new Map());
    const rlin = xaeT21VlinPtLin(rt);
    if ((!(rlin === null))) {
      return [sym("xae-vlin-ret"), xaeT21VlinPtKind(rt), xaeT21EvalLin(rlin, vmap), xaeStrPfxP(rt, "opt:")];
    } else if ((stringp(rt) &&
      al_truthy((() => {
        const inn = (al_truthy(xaeStrPfxP(rt, "opt:")) ? al_sub(rt, 4n, al_len(rt)) : rt);
        return xaeT12LenvarPtP(inn);
      })()))) {
      const optp = xaeStrPfxP(rt, "opt:");
      const inn = (al_truthy(optp) ? al_sub(rt, 4n, al_len(rt)) : rt);
      const hd = xaeT12LenvarHead(inn);
      const v = xaeT12LenvarVar(inn);
      if (vmap.has(v)) {
        return [sym("xae-vlin-ret"), hd, (vmap.get(v) ?? null), optp];
      } else {
        return xaeT12RtLenvar(rt, pts, vals);
      }
    } else {
      return rt;
    }
  }
}

