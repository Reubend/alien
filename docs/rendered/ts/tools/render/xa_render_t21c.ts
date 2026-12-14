// [Alien pure view (ts) | 59 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function _alVecMax(v: any): number {
  if (Array.isArray(v) || v instanceof Float64Array) return 33554432;
  if (v instanceof Float32Array || v instanceof Int32Array) return 134217724;
  if (v instanceof Uint8Array) return 268435456;
  return -1;
}
function alVecAppend(a: Readonly<Float64Array>, b: Readonly<Float64Array>): Float64Array;
function alVecAppend(a: Readonly<Float32Array>, b: Readonly<Float32Array>): Float32Array;
function alVecAppend(a: Readonly<Int32Array>, b: Readonly<Int32Array>): Int32Array;
function alVecAppend(a: Readonly<Uint8Array>, b: Readonly<Uint8Array>): Uint8Array;
function alVecAppend<T>(a: readonly T[], b: readonly T[]): T[];
function alVecAppend(a: any, b: any): any {
  const maxLen = _alVecMax(a);
  if (maxLen < 0) throw new TypeError("vec-append: expected vector");
  if (_alVecMax(b) < 0 || a.constructor !== b.constructor) throw new TypeError("vec-append: vector family mismatch");
  if (a.length + b.length > maxLen) throw new RangeError("vector size limit exceeded");
  if (Array.isArray(a)) return [...a, ...b];
  const out = new a.constructor(a.length + b.length);
  out.set(a, 0); out.set(b, a.length); return out;
}
function alVecPush(v: Readonly<Float64Array>, x: number | bigint): Float64Array;
function alVecPush(v: Readonly<Float32Array>, x: number | bigint): Float32Array;
function alVecPush(v: Readonly<Int32Array>, x: bigint): Int32Array;
function alVecPush(v: Readonly<Uint8Array>, x: bigint): Uint8Array;
function alVecPush<T>(v: readonly T[], x: T): T[];
function alVecPush(v: any, x: any): any {
  const maxLen = _alVecMax(v);
  if (maxLen < 0) throw new TypeError("vec-push: expected vector");
  if (Array.isArray(v)) {
    if (v.length >= maxLen) throw new RangeError("vector size limit exceeded");
    return [...v, x];
  }
  let elem: number;
  if (v instanceof Float64Array) {
    if (typeof x !== "number" && typeof x !== "bigint") throw new TypeError("f64-vec: expected number");
    elem = Number(x);
  } else if (v instanceof Float32Array) {
    if (typeof x !== "number" && typeof x !== "bigint") throw new TypeError("f32-vec: expected number");
    elem = Math.fround(Number(x));
  } else if (v instanceof Int32Array) {
    if (typeof x !== "bigint" || x < -2147483648n || x > 2147483647n) throw new RangeError("i32 out of range");
    elem = Number(x);
  } else {
    if (typeof x !== "bigint" || x < 0n || x > 255n) throw new RangeError("u8 out of range");
    elem = Number(x);
  }
  if (v.length >= maxLen) throw new RangeError("vector size limit exceeded");
  const out = new v.constructor(v.length + 1);
  out.set(v, 0); out[v.length] = elem; return out;
}
function alVecPushI64(v: readonly bigint[], x: bigint): bigint[] {
  if (!Array.isArray(v)) throw new TypeError("vec-push: expected i64-vec");
  if (typeof x !== "bigint" || x < -9223372036854775808n || x > 9223372036854775807n) throw new RangeError("i64 out of range");
  if (v.length >= 33554432) throw new RangeError("vector size limit exceeded");
  return [...v, x];
}
function alVecSub(v: Readonly<Float64Array>, lo: bigint, hi: bigint): Float64Array;
function alVecSub(v: Readonly<Float32Array>, lo: bigint, hi: bigint): Float32Array;
function alVecSub(v: Readonly<Int32Array>, lo: bigint, hi: bigint): Int32Array;
function alVecSub(v: Readonly<Uint8Array>, lo: bigint, hi: bigint): Uint8Array;
function alVecSub<T>(v: readonly T[], lo: bigint, hi: bigint): T[];
function alVecSub(v: any, lo: any, hi: any): any {
  if (_alVecMax(v) < 0) throw new TypeError("vec-sub: expected vector");
  if (typeof lo !== "bigint" || typeof hi !== "bigint") throw new TypeError("index must be an integer");
  const i = Number(lo), j = Number(hi);
  if (i < 0 || j < i || j > v.length) throw new RangeError("Index out of bounds");
  return Array.isArray(v) ? v.slice(i, j) : new v.constructor(v.subarray(i, j));
}
function alVecTake(v: Readonly<Float64Array>, k: bigint): Float64Array;
function alVecTake(v: Readonly<Float32Array>, k: bigint): Float32Array;
function alVecTake(v: Readonly<Int32Array>, k: bigint): Int32Array;
function alVecTake(v: Readonly<Uint8Array>, k: bigint): Uint8Array;
function alVecTake<T>(v: readonly T[], k: bigint): T[];
function alVecTake(v: any, k: any): any { return alVecSub(v, 0n, k); }
function alVecDrop(v: Readonly<Float64Array>, k: bigint): Float64Array;
function alVecDrop(v: Readonly<Float32Array>, k: bigint): Float32Array;
function alVecDrop(v: Readonly<Int32Array>, k: bigint): Int32Array;
function alVecDrop(v: Readonly<Uint8Array>, k: bigint): Uint8Array;
function alVecDrop<T>(v: readonly T[], k: bigint): T[];
function alVecDrop(v: any, k: any): any {
  if (_alVecMax(v) < 0) throw new TypeError("vec-drop: expected vector");
  return alVecSub(v, k, BigInt(v.length));
}
function alVecTail(v: Readonly<Float64Array>): Float64Array;
function alVecTail(v: Readonly<Float32Array>): Float32Array;
function alVecTail(v: Readonly<Int32Array>): Int32Array;
function alVecTail(v: Readonly<Uint8Array>): Uint8Array;
function alVecTail<T>(v: readonly T[]): T[];
function alVecTail(v: any): any {
  if (_alVecMax(v) < 0) throw new TypeError("vec-tail: expected vector");
  return alVecSub(v, 1n, BigInt(v.length));
}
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Recognize an exact non-negative surface length integer literal in 0..1048576. */
// local
function xarT21LenLitP(x: unknown): boolean {
  return (numberp(x) && (al_bool((!f64p(x))) && (al_bool((x >= 0n)) && al_bool((x <= 1048576n)))));
}

/** Recognize a linear length arithmetic operator head (`+`, `-`, or `*`). */
// local
function xarT21LenOpP(x: unknown): boolean {
  return (
    symbolp(x)
      ? (
        (!(x === null))
          ? (
            (!(al_eq(x, true)))
              ? (() => {
                const s = stringDowncase(al_str(x));
                return (al_equal(s, "+") || (al_equal(s, "-") || al_equal(s, "*")));
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** Syntactic shape check for a compound length slot (`(+ ...)`, `(- ...)`, or `(* ...)`), used during header pre-scan. */
export function xarT21LenShapeP(x: unknown): boolean {
  return (
    pairp(x)
      ? (
        al_truthy(xarProperListP(x))
          ? (al_truthy(xarT21LenOpP(head(x))) ? (pairp(tail(x)) && pairp(tail(tail(x)))) : null)
          : null
      )
      : null
  );
}

/** Collect every symbol inside a compound length expression into the length-parameter set `lens`. */
export function xarT21CollectLenVars(x: unknown, lens: unknown): unknown {
  return xarT21CollectLenVarsLoop([x], lens, 64n);
}

/** Explicit-stack walk recording every variable symbol occurring inside a compound length slot into `lens`. */
// local
function xarT21CollectLenVarsLoop(stk: unknown, lens: unknown, fuel: bigint): unknown {
  if (((stk === null) || (fuel <= 0n))) {
    return lens;
  } else {
    const cur = head(stk);
    const rem = tail(stk);
    if ((symbolp(cur) && (!(cur === null)) && (!(al_eq(cur, true))))) {
      return xarT21CollectLenVarsLoop(rem, mapPut(lens, stringDowncase(al_str(cur)), true), al_wrap((fuel - 1n)));
    } else if ((pairp(cur) && al_truthy(xarProperListP(cur)) && al_truthy(xarT21LenOpP(head(cur))))) {
      return xarT21CollectLenVarsLoop(xarPushListRev(tail(cur), rem), lens, al_wrap((fuel - 1n)));
    } else {
      return xarT21CollectLenVarsLoop(rem, lens, al_wrap((fuel - 1n)));
    }
  }
}

/** Validate a list of operands of a `(+ ...)` compound length expression within depth/node budgets. */
// local
function xarT21LenArgsOkP(xs: unknown, stbl: unknown, tpset: unknown, depth: bigint, budget: bigint): [boolean, bigint] {
  if ((xs === null)) {
    return cons(true, budget);
  } else {
    const r = xarT21LenNodeOkP(head(xs), stbl, tpset, depth, budget);
    if ((r[0] === null)) {
      return r;
    } else {
      return xarT21LenArgsOkP(tail(xs), stbl, tpset, depth, r[1]);
    }
  }
}

/** Validate one length AST node against Section 4.1 grammar (`n`, `N`, `(+ ...)`, `(- l1 l2)`, `(* k l)` / `(* l k)`). */
// local
function xarT21LenNodeOkP(x: unknown, stbl: unknown, tpset: unknown, depth: bigint, budget: bigint): [boolean, bigint] {
  const b1 = al_wrap((budget - 1n));
  if (((depth > 8n) || (b1 < 0n))) {
    return cons(null, b1);
  } else if (al_truthy(xarT21LenLitP(x))) {
    return cons(true, b1);
  } else if (al_truthy(xarT12LenVarP(x, stbl, tpset))) {
    return cons(true, b1);
  } else if ((pairp(x) && al_truthy(xarProperListP(x)) && al_truthy(xarT21LenOpP(head(x))))) {
    const op = stringDowncase(al_str(head(x)));
    const args = tail(x);
    const n = xarProperListLen(args);
    const d1 = al_wrap((depth + 1n));
    if ((al_equal(op, "+") && (n >= 2n) && (n <= 8n))) {
      return xarT21LenArgsOkP(args, stbl, tpset, d1, b1);
    } else if ((al_equal(op, "-") && (n === 2n))) {
      return xarT21LenArgsOkP(args, stbl, tpset, d1, b1);
    } else if ((al_equal(op, "*") && (n === 2n))) {
      const a = head(args);
      const b = head(tail(args));
      if (al_truthy(xarT21LenLitP(a))) {
        return xarT21LenNodeOkP(b, stbl, tpset, d1, al_wrap((b1 - 1n)));
      } else if (al_truthy(xarT21LenLitP(b))) {
        return xarT21LenNodeOkP(a, stbl, tpset, d1, al_wrap((b1 - 1n)));
      } else {
        return cons(null, b1);
      }
    } else {
      return cons(null, b1);
    }
  } else {
    return cons(null, b1);
  }
}

/** Return true when `x` is a compound linear length expression (`+`/`-`/`*`) valid under `stbl`/`tpset`. */
export function xarT21CompoundLenP(x: unknown, stbl: unknown, tpset: unknown): boolean {
  return (al_truthy(xarT21LenShapeP(x)) ? head(xarT21LenNodeOkP(x, stbl, tpset, 0n, 32n)) : null);
}

/** Print a compound length expression in lowercase canonical S-exp form (`(+ m n)`) for `xar-t12-len-ident`. */
export function xarT21LenRawStr(x: unknown): string {
  if (al_truthy(xarT21LenLitP(x))) {
    return al_str(x);
  } else if ((symbolp(x) && (!(x === null)) && (!(al_eq(x, true))))) {
    return stringDowncase(al_str(x));
  } else if ((pairp(x) && al_truthy(xarProperListP(x)))) {
    return ("(" + stringDowncase(al_str(head(x))) + " " + stringJoin(xarMapList(tail(x), xarT21LenRawStr), " ") + ")");
  } else {
    return "";
  }
}

/** Check whether byte `b` is an ASCII identifier character inside a printed compound length string. */
// local
function xarT21IdentByteP(b: bigint): boolean {
  return (
    (al_bool((b >= 97n)) && al_bool((b <= 122n))) ||
    (
      (al_bool((b >= 65n)) && al_bool((b <= 90n))) ||
      ((al_bool((b >= 48n)) && al_bool((b <= 57n))) || (al_bool((b === 95n)) || al_bool((b === 45n))))
    )
  );
}

/** Advance past one identifier token inside a printed compound length string. */
// local
function xarT21ScanIdentEnd(s: string, i: bigint, n: bigint): bigint {
  if (((i < n) && al_truthy(xarT21IdentByteP(al_at(s, i))))) {
    return xarT21ScanIdentEnd(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** Pascal-case every variable identifier token inside a printed compound length string `(+ m n)` -> `(+ M N)`. */
// local
function xarT21LenIdentLoop(s: string, i: bigint, n: bigint, kw: unknown, acc: readonly string[]): string {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const b = al_at(s, i);
    if ((((b >= 97n) && (b <= 122n)) || ((b >= 65n) && (b <= 90n)) || (b === 95n))) {
      const j = xarT21ScanIdentEnd(s, i, n);
      const tok = al_sub(s, i, j);
      return xarT21LenIdentLoop(s, j, n, kw, cons(xarPascalIdent(tok, kw), acc));
    } else {
      return xarT21LenIdentLoop(s, al_wrap((i + 1n)), n, kw, cons(al_sub(s, i, al_wrap((i + 1n))), acc));
    }
  }
}

/** Format a symbolic or compound length string for target provenance comments, keeping compound structure intact. */
export function xarT21LenIdent(s: string, kw: unknown): string {
  if (((al_len(s) > 0n) && (al_at(s, 0n) === 40n))) {
    return xarT21LenIdentLoop(s, 0n, al_len(s), kw, null);
  } else if ((al_len(s) === 0n)) {
    return s;
  } else {
    return xarPascalIdent(s, kw);
  }
}

/** Recognize the six Pillar C vector builtins and return their fixed arity, or -1 for any other head. */
// local
function xarT21VecopArity(hn: string): bigint {
  if ((al_equal(hn, "vec-append") ||
    al_equal(hn, "vec-push") ||
    al_equal(hn, "vec-take") ||
    al_equal(hn, "vec-drop"))) {
    return 2n;
  } else if (al_equal(hn, "vec-sub")) {
    return 3n;
  } else if (al_equal(hn, "vec-tail")) {
    return 1n;
  } else {
    return -1n;
  }
}

/** Fast O(N) scan checking whether `forms` mentions any of the six Pillar C vector builtins outside quotes. */
// local
function xarT21FormsHasVecopP(stk: unknown): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const cur = head(stk);
    const rem = tail(stk);
    if ((symbolp(cur) && (!(cur === null)) && (!(al_eq(cur, true))))) {
      if ((xarT21VecopArity(stringDowncase(al_str(cur))) > 0n)) {
        return true;
      } else {
        return xarT21FormsHasVecopP(rem);
      }
    } else if (pairp(cur)) {
      if ((symbolp(head(cur)) &&
        (!(head(cur) === null)) &&
        (al_equal(stringDowncase(al_str(head(cur))), "quote") ||
          al_equal(stringDowncase(al_str(head(cur))), "quasiquote")))) {
        return xarT21FormsHasVecopP(rem);
      } else {
        return xarT21FormsHasVecopP(cons(head(cur), cons(tail(cur), rem)));
      }
    } else {
      return xarT21FormsHasVecopP(rem);
    }
  }
}

/** Qualify a lowercased declaration name with the enclosing module scope when inside a `(module ...)` body. */
// local
function xarT21ScopeKey(scope: string, nm: string): string {
  if (al_equal(scope, "")) {
    return nm;
  } else {
    return (scope + "/" + nm);
  }
}

/** Look up an indexed key (`"alias/"`, `"ret/"`, `"def/"`) in current module scope first, then top level. */
// local
function xarT21IdxGet(idx: unknown, pfx: string, nm: string, scope: string): unknown {
  const hit = (
    (al_equal(scope, "") || (bytesFindByte(nm, 0n, 47n) >= 0n))
      ? null
      : (idx.get((pfx + scope + "/" + nm)) ?? null)
  );
  if ((!(hit === null))) {
    return hit;
  } else {
    return (idx.get((pfx + nm)) ?? null);
  }
}

/** Register struct field accessors (`<skey>-<field> -> fty`) in `idx` for family inference on field reads. */
// local
function xarT21IndexStructFields(fields: unknown, skey: string, idx: unknown): unknown {
  if ((!pairp(fields))) {
    return idx;
  } else {
    const [fsym, hasTy, ty] = xarSplitTypedItem(head(fields));
    const fl = stringDowncase(al_str(fsym));
    const i1 = (al_truthy(hasTy) ? mapPut(idx, ("ret/" + skey + "-" + fl), ty) : idx);
    return xarT21IndexStructFields(tail(fields), skey, i1);
  }
}

/** Index top-level and module declarations (`type` aliases, `def` return types & shadow defs, `struct` fields, `trait` methods). */
// local
function xarT21BuildIdx(forms: unknown, scope: string, idx: unknown): unknown {
  if ((!pairp(forms))) {
    return idx;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((!(pairp(f) && symbolp(head(f)) && (!(head(f) === null))))) {
      return xarT21BuildIdx(rem, scope, idx);
    } else {
      const hn = stringDowncase(al_str(head(f)));
      const flen = xarProperListLen(f);
      if ((al_equal(hn, "module") && (flen >= 2n) && symbolp(head(tail(f))))) {
        return xarT21BuildIdx(rem, scope, xarT21BuildIdx(tail(tail(f)), stringDowncase(al_str(head(tail(f)))), idx));
      } else if ((al_equal(hn, "type") && (flen === 3n))) {
        const [_ts, traw, _tps] = xarSplitTypeHdr(head(tail(f)));
        return xarT21BuildIdx(rem, scope, mapPut(idx, ("alias/" + xarT21ScopeKey(scope, stringDowncase(traw))), nth(2n, f)));
      } else if (((flen >= 3n) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "defun-local")) &&
        al_truthy(xarFnHdrP(head(tail(f)))))) {
        const [_fs, fraw, _tps] = xarSplitFnHdr(head(tail(f)));
        const [hasRet, rawRet, _hc, _cs, _rq, _en, _dc, _bd] = xarSplitDefunPartsEv(tail(tail(tail(f))), null);
        const fk = xarT21ScopeKey(scope, stringDowncase(fraw));
        const i1 = mapPut(idx, ("def/" + fk), true);
        const i2 = (al_truthy(hasRet) ? mapPut(i1, ("ret/" + fk), rawRet) : i1);
        return xarT21BuildIdx(rem, scope, i2);
      } else if (((al_equal(hn, "struct") || al_equal(hn, "defstruct")) &&
        (flen >= 2n) &&
        (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
        const [_ss, sraw, _tps] = xarSplitTypeHdr(head(tail(f)));
        const sk = xarT21ScopeKey(scope, stringDowncase(sraw));
        return xarT21BuildIdx(rem, scope, xarT21IndexStructFields(tail(tail(f)), sk, idx));
      } else if (al_truthy(xarImplFormP(f))) {
        return xarT21BuildIdx(rem, scope, xarT21BuildIdx(xarImplMembers(f), scope, idx));
      } else {
        return xarT21BuildIdx(rem, scope, idx);
      }
    }
  }
}

/** Strip a leading `!` or `&` qualifier sigil from a lowercased type name. */
// local
function xarT21StripSigil(s: string): string {
  if (((al_len(s) > 1n) && ((al_at(s, 0n) === 33n) || (al_at(s, 0n) === 38n)))) {
    return al_sub(s, 1n, al_len(s));
  } else {
    return s;
  }
}

/** Map a bare lowercased type head (after stripping `!`/`&`) to one of the six vector family names, or nil. */
// local
function xarT21HeadToFamily(nm: string): unknown {
  if ((al_equal(nm, "vec") || al_equal(nm, "vector"))) {
    return "vec";
  } else if ((al_equal(nm, "i64-vec") ||
    al_equal(nm, "f64-vec") ||
    al_equal(nm, "f32-vec") ||
    al_equal(nm, "i32-vec") ||
    al_equal(nm, "u8-vec"))) {
    return nm;
  } else {
    return null;
  }
}

/** Resolve a raw Alien type expression (following aliases and unwrapping refinements) to one of the six vector families, or nil. */
// local
function xarT21TypeFamily(ty: unknown, idx: unknown, scope: string, depth: bigint): unknown {
  if (((ty === null) || (depth >= 8n))) {
    return null;
  } else if ((symbolp(ty) && (!(al_eq(ty, true))))) {
    const low = xarT21StripSigil(stringDowncase(al_str(ty)));
    const fam = xarT21HeadToFamily(low);
    if ((!(fam === null))) {
      return fam;
    } else {
      const al = xarT21IdxGet(idx, "alias/", low, scope);
      if ((!(al === null))) {
        return xarT21TypeFamily(al, idx, scope, al_wrap((depth + 1n)));
      } else {
        return null;
      }
    }
  } else if ((pairp(ty) && symbolp(head(ty)) && (!(head(ty) === null)))) {
    const low = xarT21StripSigil(stringDowncase(al_str(head(ty))));
    const fam = xarT21HeadToFamily(low);
    if ((!(fam === null))) {
      return fam;
    } else {
      const al = xarT21IdxGet(idx, "alias/", low, scope);
      if ((!(al === null))) {
        return xarT21TypeFamily(al, idx, scope, al_wrap((depth + 1n)));
      } else if ((pairp(tail(ty)) &&
        pairp(tail(tail(ty))) &&
        symbolp(head(tail(ty))) &&
        pairp(head(tail(tail(ty)))))) {
        return xarT21TypeFamily(head(ty), idx, scope, al_wrap((depth + 1n)));
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/** Human-readable label for a non-vector or unknown operand type in fail-closed diagnostics. */
// local
function xarT21NonvecLabel(ty: unknown, idx: unknown, scope: string, depth: bigint): string {
  if (((ty === null) || (depth >= 8n))) {
    return "unknown";
  } else if ((symbolp(ty) && (!(al_eq(ty, true))))) {
    const low = stringDowncase(al_str(ty));
    if ((al_equal(low, "any") || al_equal(low, "val"))) {
      return "unknown";
    } else {
      const al = xarT21IdxGet(idx, "alias/", xarT21StripSigil(low), scope);
      if ((!(al === null))) {
        return xarT21NonvecLabel(al, idx, scope, al_wrap((depth + 1n)));
      } else {
        return low;
      }
    }
  } else if ((pairp(ty) && symbolp(head(ty)) && (!(head(ty) === null)))) {
    return stringDowncase(al_str(head(ty)));
  } else {
    return "unknown";
  }
}

/** Infer the vector family produced by a built-in vector constructor or vector-preserving builtin head, or nil. */
// local
function xarT21BuiltinRetTy(hn: string): unknown {
  if ((al_equal(hn, "vec") ||
    al_equal(hn, "__xa_vec_lit") ||
    al_equal(hn, "vec-make") ||
    al_equal(hn, "vec-set") ||
    al_equal(hn, "list->vec") ||
    al_equal(hn, "list-to-vec"))) {
    return sym("vec");
  } else if ((al_equal(hn, "i64-vec-make") ||
    al_equal(hn, "i64-vec-from-list") ||
    al_equal(hn, "i64-vec-set"))) {
    return sym("i64-vec");
  } else if ((al_equal(hn, "f64-vec-make") ||
    al_equal(hn, "f64-vec-from-list") ||
    al_equal(hn, "f64-vec-set") ||
    al_equal(hn, "f64-vec-add") ||
    al_equal(hn, "f64-vec-mul") ||
    al_equal(hn, "f64-vec-scale") ||
    al_equal(hn, "f64-vec-axpy"))) {
    return sym("f64-vec");
  } else if ((al_equal(hn, "f32-vec-make") ||
    al_equal(hn, "f32-vec-from-list") ||
    al_equal(hn, "f32-vec-set") ||
    al_equal(hn, "f32-vec-add") ||
    al_equal(hn, "f32-vec-scale"))) {
    return sym("f32-vec");
  } else if ((al_equal(hn, "i32-vec-make") ||
    al_equal(hn, "i32-vec-from-list") ||
    al_equal(hn, "i32-vec-set") ||
    al_equal(hn, "i32-vec-add"))) {
    return sym("i32-vec");
  } else if ((al_equal(hn, "u8-vec-make") || al_equal(hn, "u8-vec-from-list") || al_equal(hn, "u8-vec-set"))) {
    return sym("u8-vec");
  } else {
    return null;
  }
}

/** Bind a list of `bind`/`mv-let` variables (possibly typed) into `vmap`. */
// local
function xarT21BindVars(vs: unknown, vmap: unknown): unknown {
  if ((!pairp(vs))) {
    return vmap;
  } else {
    const [sym_2, ht, ty] = xarSplitLetLhs(head(vs));
    return xarT21BindVars(tail(vs), mapPut(vmap, stringDowncase(al_str(sym_2)), (al_truthy(ht) ? ty : null)));
  }
}

/** Clear pattern-bound symbols from `vmap` (setting them to nil so they shadow outer names cleanly). */
// local
function xarT21ShadowPat(pat: unknown, vmap: unknown): unknown {
  if ((symbolp(pat) && (!(pat === null)) && (!(al_eq(pat, true))))) {
    const s = stringDowncase(al_str(pat));
    if ((al_equal(s, "_") || al_equal(s, "else") || (al_at(s, 0n) === 58n))) {
      return vmap;
    } else {
      return mapPut(vmap, s, null);
    }
  } else if (pairp(pat)) {
    if ((symbolp(head(pat)) &&
      (!(head(pat) === null)) &&
      al_equal(stringDowncase(al_str(head(pat))), "quote"))) {
      return vmap;
    } else {
      return xarT21ShadowPatList(tail(pat), vmap);
    }
  } else {
    return vmap;
  }
}

/** Shadow every pattern variable across a sub-pattern list. */
// local
function xarT21ShadowPatList(ps: unknown, vmap: unknown): unknown {
  if ((!pairp(ps))) {
    return vmap;
  } else {
    return xarT21ShadowPatList(tail(ps), xarT21ShadowPat(head(ps), vmap));
  }
}

/** Walk a list of expressions under `vmap`, returning `(values new-exprs inferred-types)`. */
// local
function xarT21WalkExprs(xs: unknown, vmap: unknown, idx: unknown, scope: string, lang: string, accE: unknown, accT: unknown): unknown {
  if ((!pairp(xs))) {
    return [reverse(accE), reverse(accT)];
  } else {
    const [e, ty] = xarT21WalkExpr(head(xs), vmap, idx, scope, lang);
    return xarT21WalkExprs(tail(xs), vmap, idx, scope, lang, cons(e, accE), cons(ty, accT));
  }
}

/** Walk `let` / `let*` / `par-let` bindings, propagating declared or inferred RHS types into `inner`. */
// local
function xarT21WalkLet(bs: unknown, outer: unknown, inner: unknown, star: boolean, idx: unknown, scope: string, lang: string, acc: unknown): unknown {
  if ((!pairp(bs))) {
    return [reverse(acc), inner];
  } else {
    const b = head(bs);
    if ((!(pairp(b) && pairp(tail(b))))) {
      return xarT21WalkLet(tail(bs), outer, inner, star, idx, scope, lang, cons(b, acc));
    } else {
      const [sym_2, ht, dty] = xarSplitLetLhs(head(b));
      const [e, ity] = xarT21WalkExpr(head(tail(b)), (al_truthy(star) ? inner : outer), idx, scope, lang);
      const ty = (al_truthy(ht) ? dty : ity);
      return xarT21WalkLet(tail(bs), outer, mapPut(inner, stringDowncase(al_str(sym_2)), ty), star, idx, scope, lang, cons(cons(head(b), cons(e, tail(tail(b)))), acc));
    }
  }
}

/** Walk `cond`, `case`, or `match` clauses, respecting pattern binder shadowing in `match`. */
// local
function xarT21WalkClauses(cls: unknown, mode: string, vmap: unknown, idx: unknown, scope: string, lang: string, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return reverse(acc);
  } else {
    const c = head(cls);
    if ((!pairp(c))) {
      return xarT21WalkClauses(tail(cls), mode, vmap, idx, scope, lang, cons(c, acc));
    } else {
      const vm1 = (al_equal(mode, "match") ? xarT21ShadowPat(head(c), vmap) : vmap);
      const [hd, _ht] = (al_equal(mode, "cond") ? xarT21WalkExpr(head(c), vmap, idx, scope, lang) : [head(c), null]);
      const [bs, _ts] = xarT21WalkExprs(tail(c), vm1, idx, scope, lang, null, null);
      return xarT21WalkClauses(tail(cls), mode, vmap, idx, scope, lang, cons(cons(hd, bs), acc));
    }
  }
}

/** Unwrap a nullable `(? T)` type when passing through `__xar_t18_nonnil`. */
// local
function xarT21UnwrapOpt(ty: unknown): unknown {
  if ((pairp(ty) &&
    symbolp(head(ty)) &&
    al_equal(stringDowncase(al_str(head(ty))), "?") &&
    pairp(tail(ty)))) {
    return head(tail(ty));
  } else {
    return ty;
  }
}

/** Lower an unshadowed Pillar C vector builtin call into `(__xar_t21_vecop op fam args...)`, failing closed when unknown or mismatched. */
// local
function xarT21LowerVecop(hn: string, es: unknown, ts: unknown, idx: unknown, scope: string, lang: string): unknown {
  const want = xarT21VecopArity(hn);
  const got = xarProperListLen(es);
  if ((!(got === want))) {
    throw new Error(("render: " + hn + " arity mismatch is not supported in " + lang));
  } else {
    const t0 = (pairp(ts) ? head(ts) : null);
    const fam0 = xarT21TypeFamily(t0, idx, scope, 0n);
    if ((fam0 === null)) {
      throw new Error(("render: " + hn + " on " + xarT21NonvecLabel(t0, idx, scope, 0n) + " is not supported in " + lang));
    } else if (al_equal(hn, "vec-append")) {
      const t1 = head(tail(ts));
      const fam1 = xarT21TypeFamily(t1, idx, scope, 0n);
      if ((fam1 === null)) {
        throw new Error(("render: vec-append on " + xarT21NonvecLabel(t1, idx, scope, 0n) + " is not supported in " + lang));
      } else if ((!(al_equal(fam0, fam1)))) {
        throw new Error(("render: vec-append on " + fam0 + " and " + fam1 + " is not supported in " + lang));
      } else {
        return [cons(sym("__xar_t21_vecop"), cons(hn, cons(fam0, es))), t0];
      }
    } else {
      return [cons(sym("__xar_t21_vecop"), cons(hn, cons(fam0, es))), t0];
    }
  }
}

/** Walk one expression for Pillar C vector builtins, preserving all metadata slots of T15/T18/T18B markers. */
// local
function xarT21WalkExpr(x: unknown, vmap: unknown, idx: unknown, scope: string, lang: string): unknown {
  if ((x === null)) {
    return [null, null];
  } else if (al_eq(x, true)) {
    return [true, sym("bool")];
  } else if (numberp(x)) {
    return [x, (f64p(x) ? sym("f64") : sym("i64"))];
  } else if (stringp(x)) {
    return [x, sym("str")];
  } else if (symbolp(x)) {
    return [x, (vmap.get(stringDowncase(al_str(x))) ?? null)];
  } else if ((!(pairp(x) && al_truthy(xarProperListP(x)) && symbolp(head(x)) && (!(head(x) === null))))) {
    if (pairp(x)) {
      const [es, _ts] = xarT21WalkExprs(x, vmap, idx, scope, lang, null, null);
      return [es, null];
    } else {
      return [x, null];
    }
  } else {
    const hd = head(x);
    const hn = stringDowncase(al_str(head(x)));
    if ((al_equal(hn, "quote") || al_equal(hn, "quasiquote"))) {
      return [x, null];
    } else if ((al_equal(hn, "->>") && (!vmap.has("->>")) && al_truthy(xarT21FormsHasVecopP([tail(x)])))) {
      return xarT21WalkExpr(xarDesugarThread(tail(x), null), vmap, idx, scope, lang);
    } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) && pairp(tail(x)))) {
      const [bs, vm2] = xarT21WalkLet(head(tail(x)), vmap, vmap, al_equal(hn, "let*"), idx, scope, lang, null);
      const [es, ts] = xarT21WalkExprs(tail(tail(x)), vm2, idx, scope, lang, null, null);
      return [cons(hd, cons(bs, es)), ((ts === null) ? null : head(reverse(ts)))];
    } else if (((al_equal(hn, "bind") || al_equal(hn, "mv-let")) && pairp(tail(x)) && pairp(tail(tail(x))))) {
      const [rhs, _rt] = xarT21WalkExpr(nth(2n, x), vmap, idx, scope, lang);
      const vm2 = xarT21BindVars(head(tail(x)), vmap);
      const [es, ts] = xarT21WalkExprs(tail(tail(tail(x))), vm2, idx, scope, lang, null, null);
      return [cons(hd, cons(head(tail(x)), cons(rhs, es))), ((ts === null) ? null : head(reverse(ts)))];
    } else if ((al_equal(hn, "lambda") && pairp(tail(x)))) {
      const vm2 = xarT18bBindParams(head(tail(x)), vmap);
      const [es, _ts] = xarT21WalkExprs(tail(tail(x)), vm2, idx, scope, lang, null, null);
      return [cons(hd, cons(head(tail(x)), es)), null];
    } else if ((al_equal(hn, "if") && (xarProperListLen(x) >= 3n))) {
      const [es, ts] = xarT21WalkExprs(tail(x), vmap, idx, scope, lang, null, null);
      const ft = (pairp(tail(ts)) ? xarT21TypeFamily(head(tail(ts)), idx, scope, 0n) : null);
      const fe = (pairp(tail(tail(ts))) ? xarT21TypeFamily(nth(2n, ts), idx, scope, 0n) : null);
      const rt = (((!(ft === null)) && al_equal(ft, fe)) ? head(tail(ts)) : null);
      return [cons(hd, es), rt];
    } else if ((al_equal(hn, "progn") || al_equal(hn, "with-arena"))) {
      const [es, ts] = xarT21WalkExprs(tail(x), vmap, idx, scope, lang, null, null);
      return [cons(hd, es), ((ts === null) ? null : head(reverse(ts)))];
    } else if (al_equal(hn, "cond")) {
      return [cons(hd, xarT21WalkClauses(tail(x), "cond", vmap, idx, scope, lang, null)), null];
    } else if (((al_equal(hn, "case") || al_equal(hn, "match")) && pairp(tail(x)))) {
      const [sc, _st] = xarT21WalkExpr(head(tail(x)), vmap, idx, scope, lang);
      return [cons(hd, cons(sc, xarT21WalkClauses(tail(tail(x)), hn, vmap, idx, scope, lang, null))), null];
    } else if ((al_equal(hn, "__xar_t18_nonnil") && pairp(tail(x)))) {
      const [e2, t2] = xarT21WalkExpr(head(tail(x)), vmap, idx, scope, lang);
      return [[hd, e2], xarT21UnwrapOpt(t2)];
    } else if ((al_equal(hn, "__xar_t18_as") && pairp(tail(x)) && pairp(tail(tail(x))))) {
      const [e2, _t2] = xarT21WalkExpr(nth(2n, x), vmap, idx, scope, lang);
      return [[hd, head(tail(x)), e2], head(tail(x))];
    } else if ((al_equal(hn, "__xar_t18b_dyn_pack") ||
      al_equal(hn, "__xar_t18b_dyn_call") ||
      al_equal(hn, "__xar_t15_call") ||
      al_equal(hn, "__xar_t15_generic") ||
      al_equal(hn, "__xar_t18_kind") ||
      al_equal(hn, "__xar_t18_nominal"))) {
      if (pairp(tail(x))) {
        const [es, _ts] = xarT21WalkExprs(tail(tail(x)), vmap, idx, scope, lang, null, null);
        return [cons(hd, cons(head(tail(x)), es)), null];
      } else {
        return [x, null];
      }
    } else if ((al_equal(hn, "__xar_t18_field") && (xarProperListLen(x) === 4n))) {
      const [e2, _t2] = xarT21WalkExpr(nth(2n, x), vmap, idx, scope, lang);
      return [[hd, head(tail(x)), e2, nth(3n, x)], null];
    } else {
      const [es, ts] = xarT21WalkExprs(tail(x), vmap, idx, scope, lang, null, null);
      const isVecop = (
        al_bool((xarT21VecopArity(hn) > 0n)) &&
        (al_bool((!vmap.has(hn))) && al_bool((xarT21IdxGet(idx, "def/", hn, scope) === null)))
      );
      if (al_truthy(isVecop)) {
        return xarT21LowerVecop(hn, es, ts, idx, scope, lang);
      } else {
        const bty = (vmap.has(hn) ? null : xarT21BuiltinRetTy(hn));
        return [cons(hd, es), ((!(bty === null)) ? bty : (vmap.has(hn) ? null : xarT21IdxGet(idx, "ret/", hn, scope)))];
      }
    }
  }
}

/** Split a `def` tail past optional `-> ret`, `!caps`, and `requires`/`ensures`/`decreases` clauses into `(values pre body)`. */
// local
function xarT21SplitDefPrefix(rest: unknown, acc: unknown): unknown {
  if ((!pairp(rest))) {
    return [reverse(acc), null];
  } else if ((symbolp(head(rest)) &&
    al_eq(head(rest), sym("->")) &&
    pairp(tail(rest)) &&
    pairp(tail(tail(rest))))) {
    return xarT21SplitDefPrefix(tail(tail(rest)), cons(head(tail(rest)), cons(head(rest), acc)));
  } else if ((pairp(tail(rest)) &&
    ((symbolp(head(rest)) &&
        (!(head(rest) === null)) &&
        (al_len(al_str(head(rest))) > 1n) &&
        (al_at(al_str(head(rest)), 0n) === 33n)) ||
      (pairp(head(rest)) &&
        symbolp(head(head(rest))) &&
        (!(head(head(rest)) === null)) &&
        (al_len(al_str(head(head(rest)))) > 1n) &&
        (al_at(al_str(head(head(rest))), 0n) === 33n))))) {
    return xarT21SplitDefPrefix(tail(rest), cons(head(rest), acc));
  } else if ((pairp(tail(rest)) &&
    pairp(head(rest)) &&
    symbolp(head(head(rest))) &&
    (!(head(head(rest)) === null)) &&
    al_truthy((() => {
      const ch = stringDowncase(al_str(head(head(rest))));
      return (al_equal(ch, "requires") || (al_equal(ch, "ensures") || al_equal(ch, "decreases")));
    })()))) {
    return xarT21SplitDefPrefix(tail(rest), cons(head(rest), acc));
  } else {
    return [reverse(acc), rest];
  }
}

/** Walk a `def`/`def-`/`defun`/`defun-local` body under its declared parameter types. */
// local
function xarT21WalkDef(f: unknown, idx: unknown, scope: string, lang: string): unknown {
  const params = nth(2n, f);
  const vmap = xarT18bBindParams(params, new Map());
  const rest = tail(tail(tail(f)));
  const [pre, body] = xarT21SplitDefPrefix(rest, null);
  const [b2, _ts] = xarT21WalkExprs(body, vmap, idx, scope, lang, null, null);
  return cons(head(f), cons(head(tail(f)), cons(params, xarAppendFast(pre, b2))));
}

/** Walk top-level and inline-module forms for Pillar C vector builtins. */
// local
function xarT21WalkForms(forms: unknown, idx: unknown, scope: string, lang: string, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return reverse(acc);
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((!(pairp(f) && symbolp(head(f)) && (!(head(f) === null))))) {
      const [e2, _t] = xarT21WalkExpr(f, new Map(), idx, scope, lang);
      return xarT21WalkForms(rem, idx, scope, lang, cons(e2, acc));
    } else {
      const hn = stringDowncase(al_str(head(f)));
      const flen = xarProperListLen(f);
      if ((al_equal(hn, "module") && (flen >= 2n) && symbolp(head(tail(f))))) {
        const body2 = xarT21WalkForms(tail(tail(f)), idx, stringDowncase(al_str(head(tail(f)))), lang, null);
        return xarT21WalkForms(rem, idx, scope, lang, cons(cons(head(f), cons(head(tail(f)), body2)), acc));
      } else if (((flen >= 3n) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "defun-local")) &&
        al_truthy(xarFnHdrP(head(tail(f)))))) {
        return xarT21WalkForms(rem, idx, scope, lang, cons(xarT21WalkDef(f, idx, scope, lang), acc));
      } else if (al_truthy(xarImplFormP(f))) {
        const mems = xarImplMembers(f);
        const mems2 = xarT21WalkForms(mems, idx, scope, lang, null);
        const nf = (
          al_eq(tail(tail(f)), mems)
            ? cons(head(f), cons(head(tail(f)), mems2))
            : cons(head(f), cons(head(tail(f)), cons(nth(2n, f), mems2)))
        );
        return xarT21WalkForms(rem, idx, scope, lang, cons(nf, acc));
      } else if ((al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type") ||
        al_equal(hn, "trait") ||
        al_equal(hn, "import") ||
        al_equal(hn, "export") ||
        al_equal(hn, "defmacro"))) {
        return xarT21WalkForms(rem, idx, scope, lang, cons(f, acc));
      } else {
        const [e2, _t] = xarT21WalkExpr(f, new Map(), idx, scope, lang);
        return xarT21WalkForms(rem, idx, scope, lang, cons(e2, acc));
      }
    }
  }
}

/** Entry point called by `xar-t11-prepare`: lower Pillar C vector builtins with six-family checking and fail-closed diagnostics. */
export function xarT21PrepareVecops(forms: unknown, lang: string): unknown {
  if ((!al_truthy(xarT21FormsHasVecopP([forms])))) {
    return forms;
  } else {
    const idx = xarT21BuildIdx(forms, "", new Map());
    return xarT21WalkForms(forms, idx, "", lang, null);
  }
}

/** Map `(op, fam)` to the checked Python or Erlang helper function name. */
// local
function xarT21SnakeHelper(op: string, fam: string, isErl: boolean): string {
  if (al_equal(op, "vec-append")) {
    if (al_truthy(isErl)) {
      if (al_equal(fam, "u8-vec")) {
        return "al_vec_append_u8";
      } else if ((al_equal(fam, "i32-vec") || al_equal(fam, "f32-vec"))) {
        return "al_vec_append32";
      } else {
        return "al_vec_append";
      }
    } else if (al_equal(fam, "i64-vec")) {
      return "al_i64_vec_append";
    } else if (al_equal(fam, "f64-vec")) {
      return "al_f64_vec_append";
    } else if (al_equal(fam, "f32-vec")) {
      return "al_f32_vec_append";
    } else if (al_equal(fam, "i32-vec")) {
      return "al_i32_vec_append";
    } else if (al_equal(fam, "u8-vec")) {
      return "al_u8_vec_append";
    } else {
      return "al_vec_append";
    }
  } else if (al_equal(op, "vec-push")) {
    if (al_equal(fam, "i64-vec")) {
      return "al_i64_vec_push";
    } else if (al_equal(fam, "f64-vec")) {
      return "al_f64_vec_push";
    } else if (al_equal(fam, "f32-vec")) {
      return "al_f32_vec_push";
    } else if (al_equal(fam, "i32-vec")) {
      return "al_i32_vec_push";
    } else if (al_equal(fam, "u8-vec")) {
      return "al_u8_vec_push";
    } else {
      return "al_vec_push";
    }
  } else if (al_equal(op, "vec-sub")) {
    return "al_vec_sub";
  } else if (al_equal(op, "vec-take")) {
    return "al_vec_take";
  } else if (al_equal(op, "vec-drop")) {
    return "al_vec_drop";
  } else {
    return "al_vec_tail";
  }
}

/** Map `(op, fam)` to the checked Rust helper function name. */
// local
function xarT21RustHelper(op: string, fam: string): string {
  if (al_equal(op, "vec-append")) {
    if (al_equal(fam, "u8-vec")) {
      return "al_vec_append_u8";
    } else if ((al_equal(fam, "i32-vec") || al_equal(fam, "f32-vec"))) {
      return "al_vec_append_32";
    } else {
      return "al_vec_append";
    }
  } else if (al_equal(op, "vec-push")) {
    if (al_equal(fam, "i32-vec")) {
      return "al_vec_push_i32";
    } else if (al_equal(fam, "u8-vec")) {
      return "al_vec_push_u8";
    } else if (al_equal(fam, "f32-vec")) {
      return "al_vec_push_f32";
    } else {
      return "al_vec_push";
    }
  } else if (al_equal(op, "vec-sub")) {
    return "al_vec_sub";
  } else if (al_equal(op, "vec-take")) {
    return "al_vec_take";
  } else if (al_equal(op, "vec-drop")) {
    return "al_vec_drop";
  } else {
    return "al_vec_tail";
  }
}

/** Map `(op, fam)` to the checked camelCase helper name for JS/TS, Go, Swift, or Kotlin. */
// local
function xarT21CamelHelper(op: string, fam: string, lang: string): string {
  if (al_equal(op, "vec-append")) {
    return "alVecAppend";
  } else if (al_equal(op, "vec-push")) {
    if (((al_equal(lang, "js") || al_equal(lang, "ts")) && al_equal(fam, "i64-vec"))) {
      return "alVecPushI64";
    } else if (((al_equal(lang, "go") || al_equal(lang, "swift")) && al_equal(fam, "i32-vec"))) {
      return "alVecPushI32";
    } else if (((al_equal(lang, "go") || al_equal(lang, "swift")) && al_equal(fam, "u8-vec"))) {
      return "alVecPushU8";
    } else if (((al_equal(lang, "go") || al_equal(lang, "swift")) && al_equal(fam, "f32-vec"))) {
      return "alVecPushF32";
    } else {
      return "alVecPush";
    }
  } else if (al_equal(op, "vec-sub")) {
    return "alVecSub";
  } else if (al_equal(op, "vec-take")) {
    return "alVecTake";
  } else if (al_equal(op, "vec-drop")) {
    return "alVecDrop";
  } else {
    return "alVecTail";
  }
}

/** Render `(__xar_t21_vecop op fam args...)` for Python, JavaScript, TypeScript, and Rust. */
export function xarT21RenderPjtr(args: unknown, env: unknown, stbl: unknown, lang: string): string {
  const op = head(args);
  const fam = head(tail(args));
  const vals = xarRenderExprList(tail(tail(args)), env, stbl, lang, null);
  if (al_equal(lang, "py")) {
    return (xarT21SnakeHelper(op, fam, null) + "(" + stringJoin(vals, ", ") + ")");
  } else if ((al_equal(lang, "js") || al_equal(lang, "ts"))) {
    return (xarT21CamelHelper(op, fam, lang) + "(" + stringJoin(vals, ", ") + ")");
  } else {
    const fn = xarT21RustHelper(op, fam);
    const raws = tail(tail(args));
    const a0 = (al_truthy(xarT21RustIsBorVarP(head(raws), stbl)) ? head(vals) : ("&(" + head(vals) + ")"));
    if (al_equal(op, "vec-append")) {
      const a1 = (
        al_truthy(xarT21RustIsBorVarP(head(tail(raws)), stbl))
          ? head(tail(vals))
          : ("&(" + head(tail(vals)) + ")")
      );
      return (fn + "(" + a0 + ", " + a1 + ")");
    } else if (al_equal(op, "vec-tail")) {
      return (fn + "(" + a0 + ")");
    } else {
      return (fn + "(" + a0 + ", " + stringJoin(tail(vals), ", ") + ")");
    }
  }
}

/** Render `(__xar_t21_vecop op fam args...)` for Go. */
export function xarT21RenderGo(args: unknown, env: unknown, stbl: unknown): string {
  const op = head(args);
  const fam = head(tail(args));
  const vals = xarGoRenderExprList(tail(tail(args)), env, stbl, null);
  return (xarT21CamelHelper(op, fam, "go") + "(" + stringJoin(vals, ", ") + ")");
}

/** Render `(__xar_t21_vecop op fam args...)` for C++20. */
export function xarT21RenderCpp(args: unknown, env: unknown, stbl: unknown): string {
  const op = head(args);
  const vals = xarCppRenderExprList(tail(tail(args)), env, stbl, null);
  const fn = (al_equal(op, "vec-append") ? "al_vec_append" : (al_equal(op, "vec-push") ? "al_vec_push" : (al_equal(op, "vec-sub") ? "al_vec_sub" : (al_equal(op, "vec-take") ? "al_vec_take" : (al_equal(op, "vec-drop") ? "al_vec_drop" : "al_vec_tail")))));
  return (fn + "(" + stringJoin(vals, ", ") + ")");
}

/** Render `(__xar_t21_vecop op fam args...)` for Erlang, returning `(values code used)`. */
export function xarT21RenderErl(args: unknown, env: unknown, stbl: unknown): unknown {
  const op = head(args);
  const fam = head(tail(args));
  const [vals, u1] = xarErlExprList(tail(tail(args)), env, stbl, null);
  return [(xarT21SnakeHelper(op, fam, true) + "(" + stringJoin(vals, ", ") + ")"), u1];
}

/** Render `(__xar_t21_vecop op fam args...)` for Swift. */
export function xarT21RenderSwift(args: unknown, env: unknown, stbl: unknown): string {
  const op = head(args);
  const fam = head(tail(args));
  const vals = xarSwRenderExprList(tail(tail(args)), env, stbl, null);
  return (xarT21CamelHelper(op, fam, "swift") + "(" + stringJoin(vals, ", ") + ")");
}

/** Render `(__xar_t21_vecop op fam args...)` for Kotlin. */
export function xarT21RenderKotlin(args: unknown, env: unknown, stbl: unknown): string {
  const op = head(args);
  const fam = head(tail(args));
  const vals = xarKtRenderExprList(tail(tail(args)), env, stbl, null);
  return (xarT21CamelHelper(op, fam, "kotlin") + "(" + stringJoin(vals, ", ") + ")");
}

/** Test whether `body` calls helper `name(` so preludes emit only referenced helpers. */
// local
function xarT21UsesP(body: string, name: string): boolean {
  return xarStrContainsP(body, (name + "("));
}

/** Emit checked Python prelude helpers for all six vector families used in `body`. */
// local
function xarT21PyPrelude(body: string): string {
  const uApp = xarT21UsesP(body, "al_vec_append");
  const uAi64 = xarT21UsesP(body, "al_i64_vec_append");
  const uAf64 = xarT21UsesP(body, "al_f64_vec_append");
  const uAf32 = xarT21UsesP(body, "al_f32_vec_append");
  const uAi32 = xarT21UsesP(body, "al_i32_vec_append");
  const uAu8 = xarT21UsesP(body, "al_u8_vec_append");
  const uP = xarT21UsesP(body, "al_vec_push");
  const uPi64 = xarT21UsesP(body, "al_i64_vec_push");
  const uPf64 = xarT21UsesP(body, "al_f64_vec_push");
  const uPf32 = xarT21UsesP(body, "al_f32_vec_push");
  const uPi32 = xarT21UsesP(body, "al_i32_vec_push");
  const uPu8 = xarT21UsesP(body, "al_u8_vec_push");
  const uTk = xarT21UsesP(body, "al_vec_take");
  const uDr = xarT21UsesP(body, "al_vec_drop");
  const uTl = xarT21UsesP(body, "al_vec_tail");
  const uSub = al_or(
    xarT21UsesP(body, "al_vec_sub"),
    () => (al_truthy(uTk) ? uTk : (al_truthy(uDr) ? uDr : uTl))
  );
  const uAnyApp = (
    al_truthy(uApp)
      ? uApp
      : (
        al_truthy(uAi64)
          ? uAi64
          : (al_truthy(uAf64) ? uAf64 : (al_truthy(uAf32) ? uAf32 : (al_truthy(uAi32) ? uAi32 : uAu8)))
      )
  );
  return ((
    al_truthy(uAnyApp)
      ? ("def _al_vec_append_max(a, b, max_len):\n" + "    if not isinstance(a, list) or not isinstance(b, list): raise TypeError(\"vec-append: expected vector\")\n" + "    if len(a) + len(b) > max_len: raise IndexError(\"vector size limit exceeded\")\n" + "    return [*a, *b]\n")
      : ""
  ) + (al_truthy(uApp) ? "def al_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n" : "") + (
    al_truthy(uAi64)
      ? "def al_i64_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n"
      : ""
  ) + (
    al_truthy(uAf64)
      ? "def al_f64_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n"
      : ""
  ) + (
    al_truthy(uAf32)
      ? "def al_f32_vec_append(a, b): return _al_vec_append_max(a, b, 134217724)\n"
      : ""
  ) + (
    al_truthy(uAi32)
      ? "def al_i32_vec_append(a, b): return _al_vec_append_max(a, b, 134217724)\n"
      : ""
  ) + (
    al_truthy(uAu8)
      ? "def al_u8_vec_append(a, b): return _al_vec_append_max(a, b, 268435456)\n"
      : ""
  ) + (
    al_truthy(uP)
      ? ("def al_vec_push(v, x):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-push: expected vector\")\n" + "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n" + "    return [*v, x]\n")
      : ""
  ) + (
    al_truthy(uPi64)
      ? ("def al_i64_vec_push(v, x):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-push: expected i64-vec\")\n" + "    if type(x) is not int or x < -(1 << 63) or x > (1 << 63) - 1: raise ValueError(\"i64 out of range\")\n" + "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n" + "    return [*v, x]\n")
      : ""
  ) + (
    al_truthy(uPf64)
      ? ("def al_f64_vec_push(v, x):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-push: expected f64-vec\")\n" + "    if type(x) not in (int, float): raise TypeError(\"f64-vec: expected number\")\n" + "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n" + "    return [*v, float(x)]\n")
      : ""
  ) + (
    al_truthy(uPf32)
      ? ("def al_f32_vec_push(v, x):\n" + "    import math, struct\n" + "    if not isinstance(v, list): raise TypeError(\"vec-push: expected f32-vec\")\n" + "    if type(x) not in (int, float): raise TypeError(\"f32-vec: expected number\")\n" + "    fx = float(x)\n" + "    try: fx = struct.unpack(\"f\", struct.pack(\"f\", fx))[0]\n" + "    except OverflowError: fx = math.copysign(float(\"inf\"), fx)\n" + "    if len(v) >= 134217724: raise IndexError(\"vector size limit exceeded\")\n" + "    return [*v, fx]\n")
      : ""
  ) + (
    al_truthy(uPi32)
      ? ("def al_i32_vec_push(v, x):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-push: expected i32-vec\")\n" + "    if type(x) is not int or x < -2147483648 or x > 2147483647: raise ValueError(\"i32 out of range\")\n" + "    if len(v) >= 134217724: raise IndexError(\"vector size limit exceeded\")\n" + "    return [*v, x]\n")
      : ""
  ) + (
    al_truthy(uPu8)
      ? ("def al_u8_vec_push(v, x):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-push: expected u8-vec\")\n" + "    if type(x) is not int or x < 0 or x > 255: raise ValueError(\"u8 out of range\")\n" + "    if len(v) >= 268435456: raise IndexError(\"vector size limit exceeded\")\n" + "    return [*v, x]\n")
      : ""
  ) + (
    al_truthy(uSub)
      ? ("def al_vec_sub(v, lo, hi):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-sub: expected vector\")\n" + "    if type(lo) is not int or type(hi) is not int: raise TypeError(\"vec-sub: expected integer bounds\")\n" + "    if lo < 0 or hi < lo or hi > len(v): raise IndexError(\"Index out of bounds\")\n" + "    return v[lo:hi]\n")
      : ""
  ) + (
    al_truthy(uTk)
      ? ("def al_vec_take(v, k):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-take: expected vector\")\n" + "    if type(k) is not int: raise TypeError(\"vec-take: expected integer\")\n" + "    return al_vec_sub(v, 0, k)\n")
      : ""
  ) + (
    al_truthy(uDr)
      ? ("def al_vec_drop(v, k):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-drop: expected vector\")\n" + "    if type(k) is not int: raise TypeError(\"vec-drop: expected integer\")\n" + "    return al_vec_sub(v, k, len(v))\n")
      : ""
  ) + (
    al_truthy(uTl)
      ? ("def al_vec_tail(v):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-tail: expected vector\")\n" + "    return al_vec_sub(v, 1, len(v))\n")
      : ""
  ));
}

/** Emit checked family-preserving JavaScript or TypeScript prelude helpers for `alVecAppend` / `alVecPush*` / `alVecSub*`. */
// local
function xarT21JstsPrelude(body: string, ts: boolean): string {
  const uApp = xarT21UsesP(body, "alVecAppend");
  const uP = xarT21UsesP(body, "alVecPush");
  const uPi64 = xarT21UsesP(body, "alVecPushI64");
  const uTk = xarT21UsesP(body, "alVecTake");
  const uDr = xarT21UsesP(body, "alVecDrop");
  const uTl = xarT21UsesP(body, "alVecTail");
  const uSub = al_or(
    xarT21UsesP(body, "alVecSub"),
    () => (al_truthy(uTk) ? uTk : (al_truthy(uDr) ? uDr : uTl))
  );
  const uMax = (al_truthy(uApp) ? uApp : (al_truthy(uP) ? uP : uSub));
  const a = (al_truthy(ts) ? ": any" : "");
  const r = (al_truthy(ts) ? ": any" : "");
  return ((
    al_truthy(uMax)
      ? ("function _alVecMax(v" + a + ")" + (al_truthy(ts) ? ": number" : "") + " {\n" + "  if (Array.isArray(v) || v instanceof Float64Array) return 33554432;\n" + "  if (v instanceof Float32Array || v instanceof Int32Array) return 134217724;\n" + "  if (v instanceof Uint8Array) return 268435456;\n" + "  return -1;\n" + "}\n")
      : ""
  ) + (
    al_truthy(uApp)
      ? ((
        al_truthy(ts)
          ? ("function alVecAppend(a: Readonly<Float64Array>, b: Readonly<Float64Array>): Float64Array;\n" + "function alVecAppend(a: Readonly<Float32Array>, b: Readonly<Float32Array>): Float32Array;\n" + "function alVecAppend(a: Readonly<Int32Array>, b: Readonly<Int32Array>): Int32Array;\n" + "function alVecAppend(a: Readonly<Uint8Array>, b: Readonly<Uint8Array>): Uint8Array;\n" + "function alVecAppend<T>(a: readonly T[], b: readonly T[]): T[];\n")
          : ""
      ) + "function alVecAppend(a" + a + ", b" + a + ")" + r + " {\n" + "  const maxLen = _alVecMax(a);\n" + "  if (maxLen < 0) throw new TypeError(\"vec-append: expected vector\");\n" + "  if (_alVecMax(b) < 0 || a.constructor !== b.constructor) throw new TypeError(\"vec-append: vector family mismatch\");\n" + "  if (a.length + b.length > maxLen) throw new RangeError(\"vector size limit exceeded\");\n" + "  if (Array.isArray(a)) return [...a, ...b];\n" + "  const out = new a.constructor(a.length + b.length);\n" + "  out.set(a, 0); out.set(b, a.length); return out;\n" + "}\n")
      : ""
  ) + (
    al_truthy(uP)
      ? ((
        al_truthy(ts)
          ? ("function alVecPush(v: Readonly<Float64Array>, x: number | bigint): Float64Array;\n" + "function alVecPush(v: Readonly<Float32Array>, x: number | bigint): Float32Array;\n" + "function alVecPush(v: Readonly<Int32Array>, x: bigint): Int32Array;\n" + "function alVecPush(v: Readonly<Uint8Array>, x: bigint): Uint8Array;\n" + "function alVecPush<T>(v: readonly T[], x: T): T[];\n")
          : ""
      ) + "function alVecPush(v" + a + ", x" + a + ")" + r + " {\n" + "  const maxLen = _alVecMax(v);\n" + "  if (maxLen < 0) throw new TypeError(\"vec-push: expected vector\");\n" + "  if (Array.isArray(v)) {\n" + "    if (v.length >= maxLen) throw new RangeError(\"vector size limit exceeded\");\n" + "    return [...v, x];\n" + "  }\n" + "  let elem" + (al_truthy(ts) ? ": number" : "") + ";\n" + "  if (v instanceof Float64Array) {\n" + "    if (typeof x !== \"number\" && typeof x !== \"bigint\") throw new TypeError(\"f64-vec: expected number\");\n" + "    elem = Number(x);\n" + "  } else if (v instanceof Float32Array) {\n" + "    if (typeof x !== \"number\" && typeof x !== \"bigint\") throw new TypeError(\"f32-vec: expected number\");\n" + "    elem = Math.fround(Number(x));\n" + "  } else if (v instanceof Int32Array) {\n" + "    if (typeof x !== \"bigint\" || x < -2147483648n || x > 2147483647n) throw new RangeError(\"i32 out of range\");\n" + "    elem = Number(x);\n" + "  } else {\n" + "    if (typeof x !== \"bigint\" || x < 0n || x > 255n) throw new RangeError(\"u8 out of range\");\n" + "    elem = Number(x);\n" + "  }\n" + "  if (v.length >= maxLen) throw new RangeError(\"vector size limit exceeded\");\n" + "  const out = new v.constructor(v.length + 1);\n" + "  out.set(v, 0); out[v.length] = elem; return out;\n" + "}\n")
      : ""
  ) + (
    al_truthy(uPi64)
      ? ("function alVecPushI64(v" + (al_truthy(ts) ? ": readonly bigint[]" : "") + ", x" + (al_truthy(ts) ? ": bigint" : "") + ")" + (al_truthy(ts) ? ": bigint[]" : "") + " {\n" + "  if (!Array.isArray(v)) throw new TypeError(\"vec-push: expected i64-vec\");\n" + "  if (typeof x !== \"bigint\" || x < -9223372036854775808n || x > 9223372036854775807n) throw new RangeError(\"i64 out of range\");\n" + "  if (v.length >= 33554432) throw new RangeError(\"vector size limit exceeded\");\n" + "  return [...v, x];\n" + "}\n")
      : ""
  ) + (
    al_truthy(uSub)
      ? ((
        al_truthy(ts)
          ? ("function alVecSub(v: Readonly<Float64Array>, lo: bigint, hi: bigint): Float64Array;\n" + "function alVecSub(v: Readonly<Float32Array>, lo: bigint, hi: bigint): Float32Array;\n" + "function alVecSub(v: Readonly<Int32Array>, lo: bigint, hi: bigint): Int32Array;\n" + "function alVecSub(v: Readonly<Uint8Array>, lo: bigint, hi: bigint): Uint8Array;\n" + "function alVecSub<T>(v: readonly T[], lo: bigint, hi: bigint): T[];\n")
          : ""
      ) + "function alVecSub(v" + a + ", lo" + a + ", hi" + a + ")" + r + " {\n" + "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-sub: expected vector\");\n" + "  if (typeof lo !== \"bigint\" || typeof hi !== \"bigint\") throw new TypeError(\"index must be an integer\");\n" + "  const i = Number(lo), j = Number(hi);\n" + "  if (i < 0 || j < i || j > v.length) throw new RangeError(\"Index out of bounds\");\n" + "  return Array.isArray(v) ? v.slice(i, j) : new v.constructor(v.subarray(i, j));\n" + "}\n")
      : ""
  ) + (
    al_truthy(uTk)
      ? ((
        al_truthy(ts)
          ? ("function alVecTake(v: Readonly<Float64Array>, k: bigint): Float64Array;\n" + "function alVecTake(v: Readonly<Float32Array>, k: bigint): Float32Array;\n" + "function alVecTake(v: Readonly<Int32Array>, k: bigint): Int32Array;\n" + "function alVecTake(v: Readonly<Uint8Array>, k: bigint): Uint8Array;\n" + "function alVecTake<T>(v: readonly T[], k: bigint): T[];\n")
          : ""
      ) + "function alVecTake(v" + a + ", k" + a + ")" + r + " { return alVecSub(v, 0n, k); }\n")
      : ""
  ) + (
    al_truthy(uDr)
      ? ((
        al_truthy(ts)
          ? ("function alVecDrop(v: Readonly<Float64Array>, k: bigint): Float64Array;\n" + "function alVecDrop(v: Readonly<Float32Array>, k: bigint): Float32Array;\n" + "function alVecDrop(v: Readonly<Int32Array>, k: bigint): Int32Array;\n" + "function alVecDrop(v: Readonly<Uint8Array>, k: bigint): Uint8Array;\n" + "function alVecDrop<T>(v: readonly T[], k: bigint): T[];\n")
          : ""
      ) + "function alVecDrop(v" + a + ", k" + a + ")" + r + " {\n" + "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-drop: expected vector\");\n" + "  return alVecSub(v, k, BigInt(v.length));\n" + "}\n")
      : ""
  ) + (
    al_truthy(uTl)
      ? ((
        al_truthy(ts)
          ? ("function alVecTail(v: Readonly<Float64Array>): Float64Array;\n" + "function alVecTail(v: Readonly<Float32Array>): Float32Array;\n" + "function alVecTail(v: Readonly<Int32Array>): Int32Array;\n" + "function alVecTail(v: Readonly<Uint8Array>): Uint8Array;\n" + "function alVecTail<T>(v: readonly T[]): T[];\n")
          : ""
      ) + "function alVecTail(v" + a + ")" + r + " {\n" + "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-tail: expected vector\");\n" + "  return alVecSub(v, 1n, BigInt(v.length));\n" + "}\n")
      : ""
  ));
}

/** Emit checked family-preserving Rust prelude helpers for `al_vec_*` used in `body`. */
// local
function xarT21RustPrelude(body: string): string {
  const uA = xarT21UsesP(body, "al_vec_append");
  const uA32 = xarT21UsesP(body, "al_vec_append_32");
  const uAu8 = xarT21UsesP(body, "al_vec_append_u8");
  const uP = xarT21UsesP(body, "al_vec_push");
  const uPi32 = xarT21UsesP(body, "al_vec_push_i32");
  const uPu8 = xarT21UsesP(body, "al_vec_push_u8");
  const uPf32 = xarT21UsesP(body, "al_vec_push_f32");
  const uTk = xarT21UsesP(body, "al_vec_take");
  const uDr = xarT21UsesP(body, "al_vec_drop");
  const uTl = xarT21UsesP(body, "al_vec_tail");
  const uSub = al_or(
    xarT21UsesP(body, "al_vec_sub"),
    () => (al_truthy(uTk) ? uTk : (al_truthy(uDr) ? uDr : uTl))
  );
  return ((
    (al_truthy(uA) || al_truthy(uA32) || al_truthy(uAu8))
      ? "fn _al_vec_append_max<T: Clone>(a: &[T], b: &[T], max_len: usize) -> Vec<T> { if a.len().checked_add(b.len()).map_or(true, |n| n > max_len) { panic!(\"vector size limit exceeded\"); } [a, b].concat() }\n"
      : ""
  ) + (
    al_truthy(uA)
      ? "fn al_vec_append<T: Clone>(a: &[T], b: &[T]) -> Vec<T> { _al_vec_append_max(a, b, 33554432) }\n"
      : ""
  ) + (
    al_truthy(uA32)
      ? "fn al_vec_append_32<T: Clone>(a: &[T], b: &[T]) -> Vec<T> { _al_vec_append_max(a, b, 134217724) }\n"
      : ""
  ) + (
    al_truthy(uAu8)
      ? "fn al_vec_append_u8(a: &[u8], b: &[u8]) -> Vec<u8> { _al_vec_append_max(a, b, 268435456) }\n"
      : ""
  ) + (
    al_truthy(uP)
      ? "fn al_vec_push<T: Clone>(v: &[T], x: T) -> Vec<T> { if v.len() >= 33554432 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(x); out }\n"
      : ""
  ) + (
    al_truthy(uPi32)
      ? "fn al_vec_push_i32(v: &[i32], x: i64) -> Vec<i32> { let e = i32::try_from(x).expect(\"i32 out of range\"); if v.len() >= 134217724 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(e); out }\n"
      : ""
  ) + (
    al_truthy(uPu8)
      ? "fn al_vec_push_u8(v: &[u8], x: i64) -> Vec<u8> { let e = u8::try_from(x).expect(\"u8 out of range\"); if v.len() >= 268435456 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(e); out }\n"
      : ""
  ) + (
    al_truthy(uPf32)
      ? "fn al_vec_push_f32(v: &[f32], x: f64) -> Vec<f32> { if v.len() >= 134217724 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(x as f32); out }\n"
      : ""
  ) + (
    al_truthy(uSub)
      ? "fn al_vec_sub<T: Clone>(v: &[T], lo: i64, hi: i64) -> Vec<T> { if lo < 0 || hi < lo || (hi as usize) > v.len() { panic!(\"Index out of bounds\"); } v[lo as usize..hi as usize].to_vec() }\n"
      : ""
  ) + (
    al_truthy(uTk)
      ? "fn al_vec_take<T: Clone>(v: &[T], k: i64) -> Vec<T> { al_vec_sub(v, 0, k) }\n"
      : ""
  ) + (
    al_truthy(uDr)
      ? "fn al_vec_drop<T: Clone>(v: &[T], k: i64) -> Vec<T> { al_vec_sub(v, k, v.len() as i64) }\n"
      : ""
  ) + (
    al_truthy(uTl)
      ? "fn al_vec_tail<T: Clone>(v: &[T]) -> Vec<T> { al_vec_sub(v, 1, v.len() as i64) }\n"
      : ""
  ));
}

/** Dispatch Pillar C prelude emission for Python, JavaScript, TypeScript, and Rust. */
export function xarT21PjtrPrelude(body: string, lang: string): string {
  if (al_equal(lang, "py")) {
    return xarT21PyPrelude(body);
  } else if (al_equal(lang, "js")) {
    return xarT21JstsPrelude(body, null);
  } else if (al_equal(lang, "ts")) {
    return xarT21JstsPrelude(body, true);
  } else {
    return xarT21RustPrelude(body);
  }
}

/** Emit checked family-preserving Go prelude helpers for `alVecAppend`, `alVecPush*`, and `alVecSub*`. */
export function xarT21GoPrelude(body: string): string {
  const uApp = xarT21UsesP(body, "alVecAppend");
  const uP = xarT21UsesP(body, "alVecPush");
  const uPi32 = xarT21UsesP(body, "alVecPushI32");
  const uPu8 = xarT21UsesP(body, "alVecPushU8");
  const uPf32 = xarT21UsesP(body, "alVecPushF32");
  const uTk = xarT21UsesP(body, "alVecTake");
  const uDr = xarT21UsesP(body, "alVecDrop");
  const uTl = xarT21UsesP(body, "alVecTail");
  const uSub = al_or(
    xarT21UsesP(body, "alVecSub"),
    () => (al_truthy(uTk) ? uTk : (al_truthy(uDr) ? uDr : uTl))
  );
  return ((
    al_truthy(uApp)
      ? ("func alVecMaxLen[T any](v []T) int {\n" + "\tswitch any(v).(type) {\n" + "\tcase []uint8:\n\t\treturn 268435456\n" + "\tcase []int32, []float32:\n\t\treturn 134217724\n" + "\tdefault:\n\t\treturn 33554432\n" + "\t}\n}\n" + "func alVecAppend[T any](a, b []T) []T {\n" + "\tif len(a)+len(b) > alVecMaxLen(a) {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n" + "\tout := make([]T, len(a)+len(b))\n" + "\tcopy(out, a)\n\tcopy(out[len(a):], b)\n\treturn out\n}\n")
      : ""
  ) + (
    al_truthy(uP)
      ? ("func alVecPush[T any](v []T, x T) []T {\n" + "\tif len(v) >= 33554432 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n" + "\tout := make([]T, len(v)+1)\n" + "\tcopy(out, v)\n\tout[len(v)] = x\n\treturn out\n}\n")
      : ""
  ) + (
    al_truthy(uPi32)
      ? ("func alVecPushI32(v []int32, x int64) []int32 {\n" + "\tif x < -2147483648 || x > 2147483647 {\n\t\tpanic(\"i32 out of range\")\n\t}\n" + "\tif len(v) >= 134217724 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n" + "\tout := make([]int32, len(v)+1)\n" + "\tcopy(out, v)\n\tout[len(v)] = int32(x)\n\treturn out\n}\n")
      : ""
  ) + (
    al_truthy(uPu8)
      ? ("func alVecPushU8(v []uint8, x int64) []uint8 {\n" + "\tif x < 0 || x > 255 {\n\t\tpanic(\"u8 out of range\")\n\t}\n" + "\tif len(v) >= 268435456 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n" + "\tout := make([]uint8, len(v)+1)\n" + "\tcopy(out, v)\n\tout[len(v)] = uint8(x)\n\treturn out\n}\n")
      : ""
  ) + (
    al_truthy(uPf32)
      ? ("func alVecPushF32(v []float32, x float64) []float32 {\n" + "\tif len(v) >= 134217724 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n" + "\tout := make([]float32, len(v)+1)\n" + "\tcopy(out, v)\n\tout[len(v)] = float32(x)\n\treturn out\n}\n")
      : ""
  ) + (
    al_truthy(uSub)
      ? ("func alVecSub[T any](v []T, lo, hi int64) []T {\n" + "\tif lo < 0 || hi < lo || hi > int64(len(v)) {\n\t\tpanic(\"Index out of bounds\")\n\t}\n" + "\tout := make([]T, hi-lo)\n" + "\tcopy(out, v[lo:hi])\n\treturn out\n}\n")
      : ""
  ) + (
    al_truthy(uTk)
      ? "func alVecTake[T any](v []T, k int64) []T { return alVecSub(v, 0, k) }\n"
      : ""
  ) + (
    al_truthy(uDr)
      ? "func alVecDrop[T any](v []T, k int64) []T { return alVecSub(v, k, int64(len(v))) }\n"
      : ""
  ) + (
    al_truthy(uTl)
      ? "func alVecTail[T any](v []T) []T { return alVecSub(v, 1, int64(len(v))) }\n"
      : ""
  ));
}

/** Checked C++20 `al_vec_push` definition validating six-family lane conversions, types, and max sizes. */
export function xarT21CppVecPushDef(): string {
  return ("template <typename C, typename V> inline C al_vec_push(C c, const V& v) {\n" + "  using DC = std::decay_t<C>;\n" + "  if constexpr (requires { typename DC::value_type; c.size(); c.push_back(std::declval<typename DC::value_type>()); } && !std::is_same_v<DC, std::string>) {\n" + "    using E = typename DC::value_type;\n" + "    using DV = std::decay_t<V>;\n" + "    constexpr std::size_t max_len = std::is_same_v<E, uint8_t> ? 268435456u : ((std::is_same_v<E, int32_t> || std::is_same_v<E, float>) ? 134217724u : 33554432u);\n" + "    if constexpr (std::is_same_v<E, uint8_t>) {\n" + "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"u8-vec: expected integer\");\n" + "      const int64_t iv = static_cast<int64_t>(v);\n" + "      if (iv < 0 || iv > 255) throw std::runtime_error(\"u8 out of range\");\n" + "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n" + "      c.push_back(static_cast<uint8_t>(iv));\n" + "    } else if constexpr (std::is_same_v<E, int32_t>) {\n" + "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"i32-vec: expected integer\");\n" + "      const int64_t iv = static_cast<int64_t>(v);\n" + "      if (iv < -2147483648LL || iv > 2147483647LL) throw std::runtime_error(\"i32 out of range\");\n" + "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n" + "      c.push_back(static_cast<int32_t>(iv));\n" + "    } else if constexpr (std::is_same_v<E, int64_t>) {\n" + "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"i64-vec: expected integer\");\n" + "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n" + "      c.push_back(static_cast<int64_t>(v));\n" + "    } else if constexpr (std::is_same_v<E, float> || std::is_same_v<E, double>) {\n" + "      if constexpr (!std::is_arithmetic_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"float-vec: expected number\");\n" + "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n" + "      c.push_back(static_cast<E>(v));\n" + "    } else {\n" + "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n" + "      c.push_back(static_cast<E>(v));\n" + "    }\n" + "    return c;\n" + "  } else { (void)v; throw std::runtime_error(\"vec-push: expected vector\"); }\n" + "}\n");
}

/** Emit checked C++20 prelude helpers for `al_vec_append`, `al_vec_sub`, `al_vec_take`, `al_vec_drop`, and `al_vec_tail`. */
export function xarT21CppPrelude(body: string): string {
  const uApp = xarT21UsesP(body, "al_vec_append");
  const uTk = xarT21UsesP(body, "al_vec_take");
  const uDr = xarT21UsesP(body, "al_vec_drop");
  const uTl = xarT21UsesP(body, "al_vec_tail");
  const uSub = al_or(
    xarT21UsesP(body, "al_vec_sub"),
    () => (al_truthy(uTk) ? uTk : (al_truthy(uDr) ? uDr : uTl))
  );
  return ((
    al_truthy(uApp)
      ? ("template <typename E> inline std::vector<E> al_vec_append(const std::vector<E>& a, const std::vector<E>& b) {\n" + "  constexpr std::size_t max_len = std::is_same_v<E, uint8_t> ? 268435456u : ((std::is_same_v<E, int32_t> || std::is_same_v<E, float>) ? 134217724u : 33554432u);\n" + "  if (a.size() > max_len || b.size() > max_len - a.size()) throw std::out_of_range(\"vector size limit exceeded\");\n" + "  std::vector<E> out; out.reserve(a.size() + b.size());\n" + "  out.insert(out.end(), a.begin(), a.end());\n" + "  out.insert(out.end(), b.begin(), b.end());\n" + "  return out;\n" + "}\n")
      : ""
  ) + (
    al_truthy(uSub)
      ? ("template <typename E> inline std::vector<E> al_vec_sub(const std::vector<E>& v, int64_t lo, int64_t hi) {\n" + "  if (lo < 0 || hi < lo || static_cast<std::size_t>(hi) > v.size()) throw std::out_of_range(\"Index out of bounds\");\n" + "  return std::vector<E>(v.begin() + lo, v.begin() + hi);\n" + "}\n")
      : ""
  ) + (
    al_truthy(uTk)
      ? "template <typename E> inline std::vector<E> al_vec_take(const std::vector<E>& v, int64_t k) { return al_vec_sub(v, 0, k); }\n"
      : ""
  ) + (
    al_truthy(uDr)
      ? "template <typename E> inline std::vector<E> al_vec_drop(const std::vector<E>& v, int64_t k) { return al_vec_sub(v, k, static_cast<int64_t>(v.size())); }\n"
      : ""
  ) + (
    al_truthy(uTl)
      ? "template <typename E> inline std::vector<E> al_vec_tail(const std::vector<E>& v) { return al_vec_sub(v, 1, static_cast<int64_t>(v.size())); }\n"
      : ""
  ));
}

/** Emit checked Erlang prelude helpers for all six vector families used in `body`. */
export function xarT21ErlPrelude(body: string): string {
  const uA = xarT21UsesP(body, "al_vec_append");
  const uA32 = xarT21UsesP(body, "al_vec_append32");
  const uAu8 = xarT21UsesP(body, "al_vec_append_u8");
  const uP = xarT21UsesP(body, "al_vec_push");
  const uPi64 = xarT21UsesP(body, "al_i64_vec_push");
  const uPi32 = xarT21UsesP(body, "al_i32_vec_push");
  const uPu8 = xarT21UsesP(body, "al_u8_vec_push");
  const uPf64 = xarT21UsesP(body, "al_f64_vec_push");
  const uPf32 = xarT21UsesP(body, "al_f32_vec_push");
  const uTk = xarT21UsesP(body, "al_vec_take");
  const uDr = xarT21UsesP(body, "al_vec_drop");
  const uTl = xarT21UsesP(body, "al_vec_tail");
  const uSub = al_or(
    xarT21UsesP(body, "al_vec_sub"),
    () => (al_truthy(uTk) ? uTk : (al_truthy(uDr) ? uDr : uTl))
  );
  return ((
    (al_truthy(uA) || al_truthy(uA32) || al_truthy(uAu8))
      ? ("al_vec_append_max({al_vec, A}, {al_vec, B}, Max) when is_list(A), is_list(B) ->\n" + "    case length(A) + length(B) =< Max of true -> {al_vec, A ++ B}; false -> erlang:error(badarg) end;\n" + "al_vec_append_max(_, _, _) -> erlang:error(badarg).\n\n")
      : ""
  ) + (al_truthy(uA) ? "al_vec_append(A, B) -> al_vec_append_max(A, B, 33554432).\n\n" : "") + (al_truthy(uA32) ? "al_vec_append32(A, B) -> al_vec_append_max(A, B, 134217724).\n\n" : "") + (al_truthy(uAu8) ? "al_vec_append_u8(A, B) -> al_vec_append_max(A, B, 268435456).\n\n" : "") + (
    al_truthy(uP)
      ? ("al_vec_push({al_vec, V}, X) when is_list(V) ->\n" + "    case length(V) < 33554432 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n" + "al_vec_push(_, _) -> erlang:error(badarg).\n\n")
      : ""
  ) + (
    al_truthy(uPi64)
      ? ("al_i64_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= -9223372036854775808, X =< 9223372036854775807 ->\n" + "    case length(V) < 33554432 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n" + "al_i64_vec_push(_, _) -> erlang:error(badarg).\n\n")
      : ""
  ) + (
    al_truthy(uPi32)
      ? ("al_i32_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= -2147483648, X =< 2147483647 ->\n" + "    case length(V) < 134217724 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n" + "al_i32_vec_push(_, _) -> erlang:error(badarg).\n\n")
      : ""
  ) + (
    al_truthy(uPu8)
      ? ("al_u8_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= 0, X =< 255 ->\n" + "    case length(V) < 268435456 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n" + "al_u8_vec_push(_, _) -> erlang:error(badarg).\n\n")
      : ""
  ) + (
    al_truthy(uPf64)
      ? ("al_f64_vec_push({al_vec, V}, X) when is_list(V), is_number(X) ->\n" + "    case length(V) < 33554432 of true -> {al_vec, V ++ [float(X)]}; false -> erlang:error(badarg) end;\n" + "al_f64_vec_push(_, _) -> erlang:error(badarg).\n\n")
      : ""
  ) + (
    al_truthy(uPf32)
      ? ("al_f32_vec_push({al_vec, V}, X) when is_list(V), is_number(X) ->\n" + "    <<F:32/float>> = <<(float(X)):32/float>>,\n" + "    case length(V) < 134217724 of true -> {al_vec, V ++ [F]}; false -> erlang:error(badarg) end;\n" + "al_f32_vec_push(_, _) -> erlang:error(badarg).\n\n")
      : ""
  ) + (
    al_truthy(uSub)
      ? ("al_vec_sub({al_vec, V}, Lo, Hi) when is_list(V), is_integer(Lo), is_integer(Hi), Lo >= 0, Lo =< Hi ->\n" + "    case Hi =< length(V) of true -> {al_vec, lists:sublist(V, Lo + 1, Hi - Lo)}; false -> erlang:error(badarg) end;\n" + "al_vec_sub(_, _, _) -> erlang:error(badarg).\n\n")
      : ""
  ) + (
    al_truthy(uTk)
      ? ("al_vec_take({al_vec, V}, K) when is_list(V), is_integer(K) -> al_vec_sub({al_vec, V}, 0, K);\n" + "al_vec_take(_, _) -> erlang:error(badarg).\n\n")
      : ""
  ) + (
    al_truthy(uDr)
      ? ("al_vec_drop({al_vec, V}, K) when is_list(V), is_integer(K) -> al_vec_sub({al_vec, V}, K, length(V));\n" + "al_vec_drop(_, _) -> erlang:error(badarg).\n\n")
      : ""
  ) + (
    al_truthy(uTl)
      ? ("al_vec_tail({al_vec, V}) when is_list(V) -> al_vec_sub({al_vec, V}, 1, length(V));\n" + "al_vec_tail(_) -> erlang:error(badarg).\n\n")
      : ""
  ));
}

/** Emit checked family-preserving Swift prelude helpers for `alVecAppend`, `alVecPush*`, and `alVecSub*`. */
export function xarT21SwiftPrelude(body: string): string {
  const uApp = xarT21UsesP(body, "alVecAppend");
  const uP = xarT21UsesP(body, "alVecPush");
  const uPi32 = xarT21UsesP(body, "alVecPushI32");
  const uPu8 = xarT21UsesP(body, "alVecPushU8");
  const uPf32 = xarT21UsesP(body, "alVecPushF32");
  const uTk = xarT21UsesP(body, "alVecTake");
  const uDr = xarT21UsesP(body, "alVecDrop");
  const uTl = xarT21UsesP(body, "alVecTail");
  const uSub = al_or(
    xarT21UsesP(body, "alVecSub"),
    () => (al_truthy(uTk) ? uTk : (al_truthy(uDr) ? uDr : uTl))
  );
  const code = ((
    al_truthy(uApp)
      ? ("private func alVecAppend<T>(_ a: [T], _ b: [T]) -> [T] {\n" + "    let maxLen = T.self == UInt8.self ? 268435456 : ((T.self == Int32.self || T.self == Float.self) ? 134217724 : 33554432)\n" + "    if a.count + b.count > maxLen { fatalError(\"vector size limit exceeded\") }\n" + "    return a + b\n}\n")
      : ""
  ) + (
    al_truthy(uP)
      ? ("private func alVecPush<T>(_ v: [T], _ x: T) -> [T] {\n" + "    if v.count >= 33554432 { fatalError(\"vector size limit exceeded\") }\n" + "    return v + [x]\n}\n")
      : ""
  ) + (
    al_truthy(uPi32)
      ? ("private func alVecPushI32(_ v: [Int32], _ x: Int64) -> [Int32] {\n" + "    guard let e = Int32(exactly: x) else { fatalError(\"i32 out of range\") }\n" + "    if v.count >= 134217724 { fatalError(\"vector size limit exceeded\") }\n" + "    return v + [e]\n}\n")
      : ""
  ) + (
    al_truthy(uPu8)
      ? ("private func alVecPushU8(_ v: [UInt8], _ x: Int64) -> [UInt8] {\n" + "    guard let e = UInt8(exactly: x) else { fatalError(\"u8 out of range\") }\n" + "    if v.count >= 268435456 { fatalError(\"vector size limit exceeded\") }\n" + "    return v + [e]\n}\n")
      : ""
  ) + (
    al_truthy(uPf32)
      ? ("private func alVecPushF32(_ v: [Float], _ x: Double) -> [Float] {\n" + "    if v.count >= 134217724 { fatalError(\"vector size limit exceeded\") }\n" + "    return v + [Float(x)]\n}\n")
      : ""
  ) + (
    al_truthy(uSub)
      ? ("private func alVecSub<T>(_ v: [T], _ lo: Int64, _ hi: Int64) -> [T] {\n" + "    if lo < 0 || hi < lo || hi > Int64(v.count) { fatalError(\"Index out of bounds\") }\n" + "    return Array(v[Int(lo)..<Int(hi)])\n}\n")
      : ""
  ) + (
    al_truthy(uTk)
      ? "private func alVecTake<T>(_ v: [T], _ k: Int64) -> [T] { alVecSub(v, 0, k) }\n"
      : ""
  ) + (
    al_truthy(uDr)
      ? "private func alVecDrop<T>(_ v: [T], _ k: Int64) -> [T] { alVecSub(v, k, Int64(v.count)) }\n"
      : ""
  ) + (
    al_truthy(uTl)
      ? "private func alVecTail<T>(_ v: [T]) -> [T] { alVecSub(v, 1, Int64(v.count)) }\n"
      : ""
  ));
  if ((al_len(code) === 0n)) {
    return "";
  } else {
    return (code + "\n");
  }
}

/** Emit Kotlin six-family overloads for `alVecAppend` and `alVecPush`. */
// local
function xarT21KotlinPreludeAp(uApp: boolean, uP: boolean): string {
  return ((
    al_truthy(uApp)
      ? ("private fun <T> alVecAppend(a: List<T>, b: List<T>): List<T> { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n" + "private fun alVecAppend(a: LongArray, b: LongArray): LongArray { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n" + "private fun alVecAppend(a: DoubleArray, b: DoubleArray): DoubleArray { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n" + "private fun alVecAppend(a: FloatArray, b: FloatArray): FloatArray { if (a.size + b.size > 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n" + "private fun alVecAppend(a: IntArray, b: IntArray): IntArray { if (a.size + b.size > 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n" + "private fun alVecAppend(a: ByteArray, b: ByteArray): ByteArray { if (a.size + b.size > 268435456) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n")
      : ""
  ) + (
    al_truthy(uP)
      ? ("private fun <T> alVecPush(v: List<T>, x: T): List<T> { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n" + "private fun alVecPush(v: LongArray, x: Long): LongArray { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n" + "private fun alVecPush(v: DoubleArray, x: Double): DoubleArray { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n" + "private fun alVecPush(v: FloatArray, x: Double): FloatArray { if (v.size >= 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toFloat() }\n" + "private fun alVecPush(v: IntArray, x: Long): IntArray { if (x < Int.MIN_VALUE || x > Int.MAX_VALUE) throw IllegalArgumentException(\"i32 out of range\"); if (v.size >= 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toInt() }\n" + "private fun alVecPush(v: ByteArray, x: Long): ByteArray { if (x < 0L || x > 255L) throw IllegalArgumentException(\"u8 out of range\"); if (v.size >= 268435456) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toByte() }\n")
      : ""
  ));
}

/** Emit Kotlin six-family overloads for `alVecSub`, `alVecTake`, `alVecDrop`, and `alVecTail`. */
// local
function xarT21KotlinPreludeSlice(uSub: boolean, uTk: boolean, uDr: boolean, uTl: boolean): string {
  return ((
    al_truthy(uSub)
      ? ("private fun <T> alVecSub(v: List<T>, lo: Long, hi: Long): List<T> { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.subList(lo.toInt(), hi.toInt()).toList() }\n" + "private fun alVecSub(v: LongArray, lo: Long, hi: Long): LongArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n" + "private fun alVecSub(v: DoubleArray, lo: Long, hi: Long): DoubleArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n" + "private fun alVecSub(v: FloatArray, lo: Long, hi: Long): FloatArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n" + "private fun alVecSub(v: IntArray, lo: Long, hi: Long): IntArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n" + "private fun alVecSub(v: ByteArray, lo: Long, hi: Long): ByteArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n")
      : ""
  ) + (
    al_truthy(uTk)
      ? ("private fun <T> alVecTake(v: List<T>, k: Long): List<T> = alVecSub(v, 0L, k)\n" + "private fun alVecTake(v: LongArray, k: Long): LongArray = alVecSub(v, 0L, k)\n" + "private fun alVecTake(v: DoubleArray, k: Long): DoubleArray = alVecSub(v, 0L, k)\n" + "private fun alVecTake(v: FloatArray, k: Long): FloatArray = alVecSub(v, 0L, k)\n" + "private fun alVecTake(v: IntArray, k: Long): IntArray = alVecSub(v, 0L, k)\n" + "private fun alVecTake(v: ByteArray, k: Long): ByteArray = alVecSub(v, 0L, k)\n")
      : ""
  ) + (
    al_truthy(uDr)
      ? ("private fun <T> alVecDrop(v: List<T>, k: Long): List<T> = alVecSub(v, k, v.size.toLong())\n" + "private fun alVecDrop(v: LongArray, k: Long): LongArray = alVecSub(v, k, v.size.toLong())\n" + "private fun alVecDrop(v: DoubleArray, k: Long): DoubleArray = alVecSub(v, k, v.size.toLong())\n" + "private fun alVecDrop(v: FloatArray, k: Long): FloatArray = alVecSub(v, k, v.size.toLong())\n" + "private fun alVecDrop(v: IntArray, k: Long): IntArray = alVecSub(v, k, v.size.toLong())\n" + "private fun alVecDrop(v: ByteArray, k: Long): ByteArray = alVecSub(v, k, v.size.toLong())\n")
      : ""
  ) + (
    al_truthy(uTl)
      ? ("private fun <T> alVecTail(v: List<T>): List<T> = alVecSub(v, 1L, v.size.toLong())\n" + "private fun alVecTail(v: LongArray): LongArray = alVecSub(v, 1L, v.size.toLong())\n" + "private fun alVecTail(v: DoubleArray): DoubleArray = alVecSub(v, 1L, v.size.toLong())\n" + "private fun alVecTail(v: FloatArray): FloatArray = alVecSub(v, 1L, v.size.toLong())\n" + "private fun alVecTail(v: IntArray): IntArray = alVecSub(v, 1L, v.size.toLong())\n" + "private fun alVecTail(v: ByteArray): ByteArray = alVecSub(v, 1L, v.size.toLong())\n")
      : ""
  ));
}

/** Emit checked six-family Kotlin prelude helpers referenced by `body`. */
export function xarT21KotlinPrelude(body: string): string {
  const uApp = xarT21UsesP(body, "alVecAppend");
  const uP = xarT21UsesP(body, "alVecPush");
  const uTk = xarT21UsesP(body, "alVecTake");
  const uDr = xarT21UsesP(body, "alVecDrop");
  const uTl = xarT21UsesP(body, "alVecTail");
  const uSub = al_or(
    xarT21UsesP(body, "alVecSub"),
    () => (al_truthy(uTk) ? uTk : (al_truthy(uDr) ? uDr : uTl))
  );
  const code = (xarT21KotlinPreludeAp(uApp, uP) + xarT21KotlinPreludeSlice(uSub, uTk, uDr, uTl));
  if ((al_len(code) === 0n)) {
    return "";
  } else {
    return (code + "\n");
  }
}

