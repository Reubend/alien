// [Alien pure view (ts) | 235 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function mapDel(m: any, k: any): any { const out = new Map(m); out.delete(k); return out; }
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Test whether a string appears in a list of strings (used for reserved-name and capability-list checks). */
export function xaAirLCmodInStrListP(s: string, xs: XaAirLStrList): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_equal(s, head(xs))) {
    return true;
  } else {
    return xaAirLCmodInStrListP(s, tail(xs));
  }
}

/** Convert a compiler-module `struct:<name>` type string into its runtime tag symbol name `__struct_<name>`. */
export function xaAirLCmodTagSymName(pt: string): string {
  const low = stringDowncase(pt);
  if (((al_len(low) >= 7n) && al_equal(al_sub(low, 0n, 7n), "struct:"))) {
    return ("__struct_" + al_sub(low, 7n, al_len(low)));
  } else {
    return ("__struct_" + low);
  }
}

/** Collapse a function body expression list into a single expression (wrapping multi-form bodies in `progn`). */
export function xaAirLCmodBodyExpr(body: readonly unknown[]): unknown {
  if ((body === null)) {
    return null;
  } else if ((tail(body) === null)) {
    return head(body);
  } else {
    return cons(sym("progn"), body);
  }
}

/** Tail-recursively parse a non-empty unsigned decimal integer string, returning `nil` on invalid characters. */
export function xaAirLParseUintLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      return xaAirLParseUintLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + al_wrap((c - 48n)))));
    } else {
      return null;
    }
  }
}

/** Parse a non-empty unsigned decimal string into an integer, or `nil` if empty or non-decimal. */
export function xaAirLParseUint(s: unknown): unknown {
  if ((stringp(s) && (al_len(s) > 0n))) {
    return xaAirLParseUintLoop(s, 0n, al_len(s), 0n);
  } else {
    return null;
  }
}

/** Strip one or more leading `"opt:"` prefixes from a normalized optional runtime type string. */
export function xaAirLStripOptPfx(s: unknown): unknown {
  if ((stringp(s) && (al_len(s) >= 5n) && al_equal(al_sub(s, 0n, 4n), "opt:"))) {
    return xaAirLStripOptPfx(al_sub(s, 4n, al_len(s)));
  } else {
    return s;
  }
}

/** True when string `s` starts with prefix `p` and carries at least one byte after it. */
export function xaAirLVnPfxP(s: unknown, p: unknown): unknown {
  return (al_bool((al_len(s) > al_len(p))) && al_equal(al_sub(s, 0n, al_len(p)), p));
}

/**
 * Pair a length-indexed descriptor's AIR kind with the fixed length parsed from its `<N>` suffix, or nil
 * when the suffix is not a decimal count.
 */
export function xaAirLVnMk(kind: unknown, ns: unknown): unknown {
  if (al_truthy(xaVecnSymSuffixP(ns))) {
    return cons(kind, null);
  } else {
    const n = xaAirLParseUint(ns);
    if ((n === null)) {
      return null;
    } else {
      return cons(kind, n);
    }
  }
}

/**
 * Split a Wave-T9B length-indexed vector descriptor (`"vecn:4"`, `"f64vn:16"`, `"i64vn:15"`, `"f32vn:8"`,
 * `"i32vn:4"`, `"u8vn:16"`) into `(air-kind . N)`; nil for every other normalized type code. `"vecn:<N>"` is a
 * plain boxed vector (subtag 104) of exactly `N` elements, exactly the shape `"tup:<N>"` already describes.
 */
export function xaAirLVnSpec(pt: unknown): unknown {
  if ((!stringp(pt))) {
    return null;
  } else if (al_truthy(xaAirLVnPfxP(pt, "vecn:"))) {
    return xaAirLVnMk("vec", al_sub(pt, 5n, al_len(pt)));
  } else if (al_truthy(xaAirLVnPfxP(pt, "f64vn:"))) {
    return xaAirLVnMk("f64-vec", al_sub(pt, 6n, al_len(pt)));
  } else if (al_truthy(xaAirLVnPfxP(pt, "i64vn:"))) {
    return xaAirLVnMk("i64-vec", al_sub(pt, 6n, al_len(pt)));
  } else if (al_truthy(xaAirLVnPfxP(pt, "f32vn:"))) {
    return xaAirLVnMk("f32-vec", al_sub(pt, 6n, al_len(pt)));
  } else if (al_truthy(xaAirLVnPfxP(pt, "i32vn:"))) {
    return xaAirLVnMk("i32-vec", al_sub(pt, 6n, al_len(pt)));
  } else if (al_truthy(xaAirLVnPfxP(pt, "u8vn:"))) {
    return xaAirLVnMk("u8-vec", al_sub(pt, 5n, al_len(pt)));
  } else {
    return null;
  }
}

/** True for a typed (non plain-vector) length-indexed guard descriptor `(tvec <air-kind> N)`. */
export function xaAirLGkTvecP(gk: unknown): unknown {
  return (pairp(gk) && al_eq(head(gk), sym("tvec")));
}

/** Synthesize an inline primitive predicate expression for the inner type of an `"opt:<inner>"` guard. */
export function xaAirLCmodPrimGuardExpr(varSym: unknown, pt: unknown): unknown {
  if (al_equal(pt, "i64")) {
    return [sym("__xa_fixp"), varSym];
  } else if ((al_equal(pt, "int") || al_equal(pt, "integer"))) {
    return [sym("and"), [sym("__xa_b_numberp"), varSym], [sym("__xa_b_not"), [sym("__xa_b_f64p"), varSym]]];
  } else if ((al_equal(pt, "num") || al_equal(pt, "number"))) {
    return [sym("or"), [sym("__xa_b_numberp"), varSym], [sym("__xa_b_f64p"), varSym]];
  } else if (al_equal(pt, "f64")) {
    return [sym("__xa_b_f64p"), varSym];
  } else if (al_equal(pt, "str")) {
    return [sym("__xa_b_stringp"), varSym];
  } else if (al_equal(pt, "sym")) {
    return [sym("__xa_b_symbolp"), varSym];
  } else if (al_truthy(xaSymLitP(pt))) {
    return xaSymGuardAst(varSym, xaSymLitName(pt));
  } else if (al_equal(pt, "pair")) {
    return [sym("__xa_b_pairp"), varSym];
  } else if (al_equal(pt, "list")) {
    return [sym("or"), [sym("__xa_b_null"), varSym], [sym("__xa_b_pairp"), varSym]];
  } else if (al_equal(pt, "fn")) {
    return [sym("__xa_b_functionp"), varSym];
  } else if (al_equal(pt, "vec")) {
    return [sym("__xa_b_vecp"), varSym];
  } else if (al_equal(pt, "map")) {
    return [sym("__xa_b_mapp"), varSym];
  } else if (al_equal(pt, "slice")) {
    return [sym("__xa_b_slicep"), varSym];
  } else if (al_equal(pt, "strbuf")) {
    return [sym("__xa_b_strbufp"), varSym];
  } else if (al_equal(pt, "ext-bytes")) {
    return [sym("__xa_b_ext-bytes-p"), varSym];
  } else if (al_equal(pt, "mut-bytes")) {
    return [sym("__xa_b_mut-bytes-p"), varSym];
  } else if (al_equal(pt, "pid")) {
    return [sym("__xa_b_pidp"), varSym];
  } else if (al_equal(pt, "future")) {
    return [sym("__xa_b_futurep"), varSym];
  } else if (al_equal(pt, "i64-vec")) {
    return [sym("__xa_b_i64-vecp"), varSym];
  } else if (al_equal(pt, "f64-vec")) {
    return [sym("__xa_b_f64-vecp"), varSym];
  } else if (al_equal(pt, "f32-vec")) {
    return [sym("__xa_b_f32-vecp"), varSym];
  } else if (al_equal(pt, "i32-vec")) {
    return [sym("__xa_b_i32-vecp"), varSym];
  } else if (al_equal(pt, "u8-vec")) {
    return [sym("__xa_b_u8-vecp"), varSym];
  } else {
    return null;
  }
}

/**
 * Synthesize a source-level runtime guard expression for non-optional complex types (`pvec`, `tup:<N>`,
 * the Wave-T9B length-indexed vector descriptors, boxed/raw structs, and ADTs). `future` and `strbuf` use
 * scalar `h.check`, preserving the entry binding's ownership facts.
 */
export function xaAirLCmodStructGuardNonopt(varSym: unknown, pt: unknown, cmod: unknown): unknown {
  if ((!stringp(pt))) {
    return null;
  } else if (al_truthy(xaTypRecCodeP(pt))) {
    return xaRecPredCall(varSym, pt, cmod);
  } else if (al_truthy(xaSymLitP(pt))) {
    return xaSymGuardAst(varSym, xaSymLitName(pt));
  } else if ((!(xaAirLVnSpec(pt) === null))) {
    const sp = xaAirLVnSpec(pt);
    if (al_equal(head(sp), "vec")) {
      return xaVecnGuardAndLen([sym("__xa_plain_vec_p"), varSym], [sym("__xa_b_vec-len"), varSym], tail(sp));
    } else {
      return xaVecnGuardAndLen(xaAirLCmodPrimGuardExpr(varSym, head(sp)), [sym("__xa_b_len"), varSym], tail(sp));
    }
  } else if (((al_len(pt) >= 5n) && al_equal(al_sub(pt, 0n, 4n), "tup:"))) {
    const n = xaAirLParseUint(al_sub(pt, 4n, al_len(pt)));
    if ((n === null)) {
      return null;
    } else {
      return [
        sym("and"),
        [sym("__xa_plain_vec_p"), varSym],
        [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), varSym], n]
      ];
    }
  } else if (al_equal(pt, "pvec")) {
    return [
      sym("and"),
      [sym("__xa_plain_vec_p"), varSym],
      [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), varSym], 5n],
      [sym("__xa_b_eq"), [sym("__xa_b_vec-ref"), varSym, 0n], [sym("quote"), sym("__pvec")]],
      [
        sym("let"),
        [
          [sym("__air_pcnt"), [sym("__xa_b_vec-ref"), varSym, 1n]],
          [sym("__air_pshf"), [sym("__xa_b_vec-ref"), varSym, 2n]],
          [sym("__air_proot"), [sym("__xa_b_vec-ref"), varSym, 3n]],
          [sym("__air_ptail"), [sym("__xa_b_vec-ref"), varSym, 4n]]
        ],
        [
          sym("and"),
          [sym("__xa_fixp"), sym("__air_pcnt")],
          [sym("__xa_b_fx>="), sym("__air_pcnt"), 0n],
          [sym("__xa_b_fx<="), sym("__air_pcnt"), 1152921504606846975n],
          [sym("__xa_fixp"), sym("__air_pshf")],
          [sym("__xa_b_fx>="), sym("__air_pshf"), 5n],
          [sym("__xa_b_fx<="), sym("__air_pshf"), 60n],
          [
            sym("if"),
            [sym("__xa_b_fx="), sym("__air_pshf"), 60n],
            true,
            [
              sym("__xa_b_fx="),
              [sym("__xa_b_fxand"), [sym("__xa_b_fxshr"), 37191016277640224n, sym("__air_pshf")], 1n],
              1n
            ]
          ],
          [sym("__xa_b_vecp"), sym("__air_ptail")],
          [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), sym("__air_ptail")], 32n],
          [
            sym("or"),
            [sym("__xa_b_null"), sym("__air_proot")],
            [
              sym("and"),
              [sym("__xa_b_vecp"), sym("__air_proot")],
              [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), sym("__air_proot")], 32n]
            ]
          ]
        ]
      ]
    ];
  } else {
    const nf = xaTypStructNf(pt, cmod);
    if (numberp(nf)) {
      const tsym = stringToSymbol(xaAirLCmodTagSymName(pt));
      if ((al_truthy(xaTypStructAllF64P(pt, cmod)) && (nf >= 1n))) {
        return [sym("__xa_raw_f64_struct_p"), varSym, nf, [sym("quote"), tsym]];
      } else if ((al_truthy(xaTypStructAllI64P(pt, cmod)) && (nf >= 1n))) {
        return [sym("__xa_raw_i64_struct_p"), varSym, nf, [sym("quote"), tsym]];
      } else {
        return [
          sym("and"),
          [sym("__xa_plain_vec_p"), varSym],
          [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), varSym], (nf + 1n)],
          [sym("__xa_b_eq"), [sym("__xa_b_vec-ref"), varSym, 0n], [sym("quote"), tsym]]
        ];
      }
    } else if (((!(xaTypDataRec(pt, cmod) === null)) ||
      ((al_len(pt) >= 4n) && al_equal(al_sub(pt, 0n, 4n), "adt:")))) {
      const dpt = (
        ((al_len(pt) >= 4n) && al_equal(al_sub(pt, 0n, 4n), "adt:"))
          ? ("data:" + al_sub(pt, 4n, al_len(pt)))
          : pt
      );
      const drec = xaTypDataRec(dpt, cmod);
      if ((drec === null)) {
        return null;
      } else {
        const base = head(drec);
        const nvars = xaListLen(nth(1n, drec));
        return [
          sym("and"),
          [sym("__xa_plain_vec_p"), varSym],
          [sym("__xa_b_fx>="), [sym("__xa_b_vec-len"), varSym], 1n],
          [
            sym("let"),
            [[sym("__air_tag"), [sym("__xa_b_vec-ref"), varSym, 0n]]],
            [
              sym("or"),
              [
                sym("and"),
                [sym("__xa_fixp"), sym("__air_tag")],
                [sym("__xa_b_fx>="), sym("__air_tag"), base],
                [sym("__xa_b_fx<"), sym("__air_tag"), (base + nvars)]
              ],
              [
                sym("and"),
                [sym("__xa_b_numberp"), sym("__air_tag")],
                [sym("__xa_b_>="), sym("__air_tag"), base],
                [sym("__xa_b_<"), sym("__air_tag"), (base + nvars)]
              ]
            ]
          ]
        ];
      }
    } else {
      return null;
    }
  }
}

/** True for a normalized union type `(cons 'or members)`: a value satisfying any member satisfies the union. */
export function xaAirLTyOrP(pt: unknown): unknown {
  return (pairp(pt) && al_eq(head(pt), sym("or")));
}

/** True for a normalized nullable type `(cons 'opt inner)`. */
export function xaAirLTyOptP(pt: unknown): unknown {
  return (pairp(pt) && al_eq(head(pt), sym("opt")));
}

/**
 * Inner type of a normalized nullable type, accepting both the dotted `(cons 'opt inner)` spelling and the
 * `(list 'opt inner)` one.
 */
export function xaAirLTyOptInner(pt: unknown): unknown {
  const d = tail(pt);
  if ((!pairp(d))) {
    return d;
  } else if ((al_eq(head(d), sym("or")) || al_eq(head(d), sym("opt")))) {
    return d;
  } else if ((tail(d) === null)) {
    return head(d);
  } else {
    return d;
  }
}

/**
 * Worklist flattening of a normalized union or nullable type into `(nullable . member-types)`: nested
 * `(or ...)` members collapse into one list and every `(opt ...)` or `"opt:<inner>"` member contributes a
 * single `nil` short-circuit, so one guard chain covers the whole type.
 */
export function xaAirLTyFlattenLoop(stk: unknown, nullable: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return cons(nullable, reverse(acc));
  } else if (al_truthy(xaAirLTyOrP(head(stk)))) {
    const ms = tail(head(stk));
    if (al_truthy(xaAirProperListP(ms))) {
      return xaAirLTyFlattenLoop(xaAppendFast(ms, tail(stk)), nullable, acc);
    } else {
      return xaAirLTyFlattenLoop(tail(stk), nullable, cons(0n, acc));
    }
  } else if (al_truthy(xaAirLTyOptP(head(stk)))) {
    return xaAirLTyFlattenLoop(cons(xaAirLTyOptInner(head(stk)), tail(stk)), true, acc);
  } else if ((stringp(head(stk)) && (al_len(head(stk)) >= 5n) && al_equal(al_sub(head(stk), 0n, 4n), "opt:"))) {
    return xaAirLTyFlattenLoop(cons(xaAirLStripOptPfx(head(stk)), tail(stk)), true, acc);
  } else {
    return xaAirLTyFlattenLoop(tail(stk), nullable, cons(head(stk), acc));
  }
}

/** Flatten a normalized union or nullable type into `(nullable . member-types)`. */
export function xaAirLTyFlatten(pt: unknown): unknown {
  return xaAirLTyFlattenLoop([pt], null, null);
}

/**
 * Source-level guard expression for one flattened union member: `1` is a fixnum, a primitive type its own
 * predicate (a `!T` unique annotation guards as its base type), and anything else its struct, ADT, `pvec` or
 * tuple shape check (nil when it has no guard).
 */
export function xaAirLCmodMemberGuardExpr(varSym: unknown, m: unknown, cmod: unknown): unknown {
  if (al_equal(m, 1n)) {
    return [sym("__xa_fixp"), varSym];
  } else if ((!stringp(m))) {
    return null;
  } else {
    const b = (((al_len(m) > 1n) && (al_at(m, 0n) === 33n)) ? al_sub(m, 1n, al_len(m)) : m);
    return al_or(xaAirLCmodPrimGuardExpr(varSym, b), () => xaAirLCmodStructGuardNonopt(varSym, b, cmod));
  }
}

/**
 * Guard expressions of all union members in order, or nil as soon as one member has no synthesizable guard:
 * an unguardable member makes the union unconstrained, so no guard may be emitted for it at all.
 */
export function xaAirLCmodOrGuardLoop(varSym: unknown, ms: unknown, cmod: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    const g = xaAirLCmodMemberGuardExpr(varSym, head(ms), cmod);
    if ((g === null)) {
      return null;
    } else {
      return xaAirLCmodOrGuardLoop(varSym, tail(ms), cmod, cons(g, acc));
    }
  }
}

/**
 * Synthesize a source-level runtime guard expression for a normalized string type code (`opt:<inner>`,
 * `tup:<N>`, `pvec`, struct or ADT).
 */
export function xaAirLCmodStrGuardExpr(varSym: unknown, pt: unknown, cmod: unknown): unknown {
  if (((al_len(pt) >= 5n) && al_equal(al_sub(pt, 0n, 4n), "opt:"))) {
    const inner = xaAirLStripOptPfx(pt);
    const ig = al_or(
      xaAirLCmodPrimGuardExpr(varSym, inner),
      () => xaAirLCmodStructGuardNonopt(varSym, inner, cmod)
    );
    if ((ig === null)) {
      return null;
    } else {
      return [sym("or"), [sym("__xa_b_null"), varSym], ig];
    }
  } else {
    return xaAirLCmodStructGuardNonopt(varSym, pt, cmod);
  }
}

/**
 * Synthesize a source-level runtime guard expression validating a struct, ADT, `pvec`, `future`,
 * `tup:<N>`, `opt:<inner>`, `(or ...)` union, or `(opt ...)` nullable value.
 */
export function xaAirLCmodStructGuardExpr(varSym: unknown, pt: unknown, cmod: unknown): unknown {
  if (stringp(pt)) {
    return xaAirLCmodStrGuardExpr(varSym, pt, cmod);
  } else if ((al_truthy(xaAirLTyOrP(pt)) || al_truthy(xaAirLTyOptP(pt)))) {
    const fl = xaAirLTyFlatten(pt);
    const gs = xaAirLCmodOrGuardLoop(varSym, tail(fl), cmod, null);
    if ((gs === null)) {
      return null;
    } else if ((head(fl) === null)) {
      if ((tail(gs) === null)) {
        return head(gs);
      } else {
        return cons(sym("or"), gs);
      }
    } else {
      return cons(sym("or"), cons([sym("__xa_b_null"), varSym], gs));
    }
  } else {
    return null;
  }
}

/** Wrap a compiler-module function body in a `let` checking its struct/ADT return guard before returning. */
export function xaAirLCmodWrapRetGuard(body: unknown, rtype: unknown, cmod: unknown): unknown {
  const g = xaAirLCmodStructGuardExpr(sym("__air_ret"), rtype, cmod);
  if ((g === null)) {
    return body;
  } else {
    return [
      [
        sym("let"),
        [[sym("__air_ret"), xaAirLCmodBodyExpr(body)]],
        [sym("if"), g, sym("__air_ret"), [sym("__xa_b_error"), "Runtime type error\n"]]
      ]
    ];
  }
}

/**
 * Check whether any parameter in a compiler-module function signature requires a synthesized struct/ADT/union
 * runtime guard.
 */
export function xaAirLCmodHasStructParamP(ptypes: unknown, cmod: unknown): unknown {
  if ((ptypes === null)) {
    return null;
  } else {
    const pt = head(ptypes);
    if ((!(xaAirLCmodStructGuardExpr(sym("p"), pt, cmod) === null))) {
      return true;
    } else {
      return xaAirLCmodHasStructParamP(tail(ptypes), cmod);
    }
  }
}

/** Zip parameter symbols with their declared types in reverse order for inside-out guard wrapping. */
export function xaAirLCmodRevParamTypes(params: readonly unknown[], ptypes: readonly unknown[], pacc: readonly unknown[], tacc: readonly unknown[]): [readonly unknown[], readonly unknown[]] {
  if ((params === null)) {
    return cons(pacc, tacc);
  } else {
    const pt = (pairp(ptypes) ? head(ptypes) : 0n);
    const npt = (pairp(ptypes) ? tail(ptypes) : null);
    return xaAirLCmodRevParamTypes(tail(params), npt, cons(head(params), pacc), cons(pt, tacc));
  }
}

/** Wrap a function body in nested `if` runtime struct/ADT parameter guards preserving left-to-right check order. */
export function xaAirLCmodWrapParamGuardsRev(rparams: readonly unknown[], rptypes: readonly unknown[], body: readonly unknown[], cmod: unknown): readonly unknown[] {
  if (((rparams === null) || (rptypes === null))) {
    return body;
  } else {
    const p = head(rparams);
    const pt = head(rptypes);
    const g0 = xaRecParamGuardRefine(p, pt, xaAirLCmodStructGuardExpr(p, pt, cmod));
    const g = xaVecnJoinGuard(g0, xaVecnParamLenGuard(p, pt, tail(rparams), tail(rptypes)));
    const nbody = (
      (g === null)
        ? body
        : [[sym("if"), g, xaAirLCmodBodyExpr(body), [sym("__xa_b_error"), "Runtime type error\n"]]]
    );
    return xaAirLCmodWrapParamGuardsRev(tail(rparams), tail(rptypes), nbody, cmod);
  }
}

/**
 * The struct/ADT and linear-length guards are emitted as source calls to pure `__xa_b_*` aliases and special forms
 * (and bind `__air_ret`/`__air_tag`). A user parameter with one of these names would capture them, so such params
 * are alpha-renamed first; the self-tail guard bypass (`xa-air-l-s1-pure-p`) also reads this list as the pure set.
 */
export function xaAirLCmodGuardReservedNames(): XaAirLStrList {
  return [
    "__xa_b_vecp",
    "__xa_b_vec-len",
    "__xa_b_vec-ref",
    "__xa_b_eq",
    "__xa_b_fx=",
    "__xa_b_fx>=",
    "__xa_b_fx<=",
    "__xa_b_fx<",
    "__xa_fixp",
    "__xa_b_numberp",
    "__xa_b_>=",
    "__xa_b_<",
    "__xa_b_<=",
    "__xa_b_fxand",
    "__xa_b_fxshr",
    "__xa_b_null",
    "__xa_b_f64p",
    "__xa_b_stringp",
    "__xa_b_symbolp",
    "__xa_b_pairp",
    "__xa_b_not",
    "__xa_b_=",
    "__xa_b_+",
    "__xa_b_*",
    "__xa_b_fx-",
    "__xa_b_fxmod",
    "__xa_b_fx/",
    "__xa_b_functionp",
    "__xa_b_mapp",
    "__xa_b_slicep",
    "__xa_b_strbufp",
    "__xa_b_ext-bytes-p",
    "__xa_b_mut-bytes-p",
    "__xa_b_pidp",
    "__xa_b_futurep",
    "__xa_b_i64-vecp",
    "__xa_b_f64-vecp",
    "__xa_b_f32-vecp",
    "__xa_b_i32-vecp",
    "__xa_b_u8-vecp",
    "__xa_b_len",
    "__xa_b_map-has",
    "__xa_b_map-get",
    "__xa_b_map-len",
    "__xa_b_fx+",
    "__xa_b_error",
    "and",
    "or",
    "if",
    "let",
    "quote",
    "__air_ret",
    "__air_tag",
    "__air_rv",
    "__air_pcnt",
    "__air_pshf",
    "__air_proot",
    "__air_ptail",
    "__xa_plain_vec_p",
    "__xa_raw_f64_struct_p",
    "__xa_raw_i64_struct_p"
  ];
}

/**
 * Check whether any parameter name collides with the builtins/temporaries referenced by synthesized
 * struct/ADT guards.
 */
export function xaAirLCmodAnyReservedParamP(params: readonly unknown[]): boolean {
  if ((params === null)) {
    return null;
  } else if ((symbolp(head(params)) &&
    al_truthy(xaAirLCmodInStrListP(al_str(head(params)), xaAirLCmodGuardReservedNames())))) {
    return true;
  } else {
    return xaAirLCmodAnyReservedParamP(tail(params));
  }
}

/**
 * Generate fresh `__xa_gp<idx>` alpha-renamed parameter symbols so guard expressions cannot be shadowed
 * by user parameters.
 */
export function xaAirLCmodGuardFreshParams(params: readonly unknown[], idx: bigint, acc: XaAirLSymList): XaAirLSymList {
  if ((params === null)) {
    return reverse(acc);
  } else {
    return xaAirLCmodGuardFreshParams(tail(params), (idx + 1n), cons(stringToSymbol(("__xa_gp" + al_str(idx))), acc));
  }
}

/**
 * Recognize a genuine pre-`-O2` generated `__xa_raw_i64_ref` field accessor (whose i64 result can be a bignum,
 * skipping a fixnum-only return guard).
 */
export function xaAirLCmodRawI64RefP(fname: string, body: readonly unknown[], cmod: unknown): boolean {
  const tt = xaCmodTyptbl(cmod);
  const st = ((tt === null) ? null : head(tail(tt)));
  return xaTypStypesHasRi64RefP(fname, body, st);
}

/**
 * Recognize a genuine pre-`-O2` generated raw-i64-struct constructor or single-field `vec-set` updater whose `i64`
 * parameters accept bignums within 64-bit range.
 */
export function xaAirLCmodRawI64CtorP(fname: string, rtype: unknown, body: unknown, cmod: unknown): unknown {
  if ((xaTypStructAllI64P(rtype, cmod) === null)) {
    return null;
  } else {
    const tt = xaCmodTyptbl(cmod);
    const st = ((tt === null) ? null : head(tail(tt)));
    return xaTypStypesHasRi64CtorP(fname, body, st);
  }
}

/**
 * Map a compiler-module type code (`1` -> `i64`, primitive type string) to a scalar AIR guard name,
 * excluding `any`/`bool`/struct/ADT/`pvec`/`tup:`/`opt:`/length-indexed types (`future` uses scalar `h.check`).
 */
export function xaAirLCmodTypeSymName(tc: unknown, allowbig: unknown): unknown {
  if ((al_truthy(allowbig) && al_equal(tc, 1n))) {
    return null;
  } else if (((tc === null) || al_equal(tc, 0n) || al_equal(tc, "bool") || al_equal(tc, "pvec"))) {
    return null;
  } else if (al_equal(tc, 1n)) {
    return "i64";
  } else if ((!(xaAirLVnSpec(tc) === null))) {
    return null;
  } else if (al_truthy(xaSymLitP(tc))) {
    return null;
  } else if (stringp(tc)) {
    if ((((al_len(tc) >= 7n) && al_equal(al_sub(tc, 0n, 7n), "struct:")) ||
      al_truthy(xaTypRecCodeP(tc)) ||
      ((al_len(tc) >= 4n) && al_equal(al_sub(tc, 0n, 4n), "adt:")) ||
      ((al_len(tc) >= 5n) && al_equal(al_sub(tc, 0n, 4n), "tup:")) ||
      ((al_len(tc) >= 5n) && al_equal(al_sub(tc, 0n, 4n), "opt:")))) {
      return null;
    } else {
      return tc;
    }
  } else {
    return null;
  }
}

/** Map a type string (stripping any leading `!`) to its canonical AIR guard kind. */
export function xaAirLCmodGuardKindStr(s: unknown): unknown {
  if (((al_len(s) > 1n) && (al_at(s, 0n) === 33n))) {
    return xaAirLGuardKindSym(al_sub(s, 1n, al_len(s)));
  } else {
    return xaAirLGuardKindSym(s);
  }
}

/** Validate compiler-module function parameters and pair each name with its scalar AIR guard kind. */
export function xaAirLCmodCollectParams(ps: unknown, ptypes: unknown, allowbig: unknown, seen: unknown, rawsRev: unknown): unknown {
  if ((ps === null)) {
    return xaAirOk(cons(reverse(rawsRev), seen));
  } else {
    const p = head(ps);
    if ((!symbolp(p))) {
      return xaAirErr("air-lower: malformed parameter");
    } else {
      const nm = xaAirLVarSymStr(p);
      if ((nm === null)) {
        return xaAirErr("air-lower: invalid parameter name");
      } else if (al_truthy(xaSbHasP(nm, seen))) {
        return xaAirErr(("air-lower: duplicate parameter " + nm));
      } else {
        const pt = (pairp(ptypes) ? head(ptypes) : 0n);
        const npt = (pairp(ptypes) ? tail(ptypes) : null);
        const ts = xaAirLCmodTypeSymName(pt, allowbig);
        const gk = ((ts === null) ? null : xaAirLCmodGuardKindStr(ts));
        return xaAirLCmodCollectParams(tail(ps), npt, allowbig, xaSbPut(nm, true, seen), cons(cons(nm, gk), rawsRev));
      }
    }
  }
}

/** Convert a compiler-module function's list of declared capability strings into an AIR capability bitmask. */
export function xaAirLCmodCapsMask(dcaps: unknown, mask: unknown): unknown {
  if ((dcaps === null)) {
    return xaAirOk(mask);
  } else {
    const raw = head(dcaps);
    const low = stringDowncase(raw);
    const bit = xaAirCapBit(low);
    if (al_equal(low, "pure")) {
      return xaAirErr("air-lower: !pure is removed; functions are pure by default");
    } else if ((bit === 0n)) {
      return xaAirErr(("air-lower: unknown capability !" + raw));
    } else {
      return xaAirLCmodCapsMask(tail(dcaps), (mask | bit));
    }
  }
}

/**
 * Build a non-optional structured return-guard descriptor for structs, `pvec`, `future`, `tup:<N>`, the
 * Wave-T9B length-indexed vector descriptors, or ADTs.
 */
export function xaAirLCmodStructRetGuardNonopt(pt: unknown, cmod: unknown): unknown {
  if ((!stringp(pt))) {
    return null;
  } else if (al_truthy(xaSymLitP(pt))) {
    return [sym("symlit"), xaSymLitName(pt)];
  } else if (al_truthy(xaTypRecCodeP(pt))) {
    return [sym("rec"), xaRecCodeCanon(pt), xaRecPredName(pt, cmod)];
  } else if (al_equal(pt, "pvec")) {
    return [sym("pvec")];
  } else if (al_equal(pt, "future")) {
    return "future";
  } else if ((!(xaAirLVnSpec(pt) === null))) {
    const sp = xaAirLVnSpec(pt);
    if (al_equal(head(sp), "vec")) {
      return [sym("tup"), tail(sp)];
    } else if ((tail(sp) === null)) {
      return xaAirLCmodGuardKindStr(head(sp));
    } else {
      return [sym("tvec"), head(sp), tail(sp)];
    }
  } else if (((al_len(pt) >= 5n) && al_equal(al_sub(pt, 0n, 4n), "tup:"))) {
    const n = xaAirLParseUint(al_sub(pt, 4n, al_len(pt)));
    if ((n === null)) {
      return null;
    } else {
      return [sym("tup"), n];
    }
  } else {
    const nf = xaTypStructNf(pt, cmod);
    if (numberp(nf)) {
      const tsym = xaAirLCmodTagSymName(pt);
      if ((al_truthy(xaTypStructAllF64P(pt, cmod)) && (nf >= 1n))) {
        return [sym("raw-f64-struct"), nf, tsym];
      } else if ((al_truthy(xaTypStructAllI64P(pt, cmod)) && (nf >= 1n))) {
        return [sym("raw-i64-struct"), nf, tsym];
      } else {
        return [sym("struct"), nf, tsym];
      }
    } else if (((!(xaTypDataRec(pt, cmod) === null)) ||
      ((al_len(pt) >= 4n) && al_equal(al_sub(pt, 0n, 4n), "adt:")))) {
      const dpt = (
        ((al_len(pt) >= 4n) && al_equal(al_sub(pt, 0n, 4n), "adt:"))
          ? ("data:" + al_sub(pt, 4n, al_len(pt)))
          : pt
      );
      const drec = xaTypDataRec(dpt, cmod);
      if ((drec === null)) {
        return null;
      } else {
        return [sym("adt"), head(drec), xaListLen(nth(1n, drec))];
      }
    } else {
      return null;
    }
  }
}

/**
 * Structured guard descriptor for one flattened union member: a scalar AIR kind name, or the composite
 * descriptor of a struct, ADT, `pvec` or tuple member (nil when the member has no runtime guard).
 */
export function xaAirLCmodMemberRetGuard(m: unknown, cmod: unknown): unknown {
  if (al_equal(m, 1n)) {
    return "fix";
  } else if ((!stringp(m))) {
    return null;
  } else {
    return al_or(xaAirLCmodStructRetGuardNonopt(m, cmod), () => xaAirLCmodGuardKindStr(m));
  }
}

/**
 * Member descriptors of a union in order, or nil as soon as one member has no guard (which leaves the union
 * unconstrained, so no guard may be emitted for it).
 */
export function xaAirLCmodOrRetGuardLoop(ms: unknown, cmod: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    const d = xaAirLCmodMemberRetGuard(head(ms), cmod);
    if ((d === null)) {
      return null;
    } else {
      return xaAirLCmodOrRetGuardLoop(tail(ms), cmod, cons(d, acc));
    }
  }
}

/**
 * Build a structured return-guard descriptor for a struct, `pvec`, `future`, `tup:<N>`, `opt:<inner>`, ADT,
 * `(or ...)` union, or `(opt ...)` nullable return type.
 */
export function xaAirLCmodStructRetGuard(pt: unknown, cmod: unknown): unknown {
  if ((al_truthy(xaAirLTyOrP(pt)) || al_truthy(xaAirLTyOptP(pt)))) {
    const fl = xaAirLTyFlatten(pt);
    const ds = xaAirLCmodOrRetGuardLoop(tail(fl), cmod, null);
    if ((ds === null)) {
      return null;
    } else if ((head(fl) === null)) {
      if ((tail(ds) === null)) {
        return head(ds);
      } else {
        return cons(sym("or"), ds);
      }
    } else {
      return [sym("opt"), ((tail(ds) === null) ? head(ds) : cons(sym("or"), ds))];
    }
  } else if ((!stringp(pt))) {
    return null;
  } else if (((al_len(pt) >= 5n) && al_equal(al_sub(pt, 0n, 4n), "opt:"))) {
    const inner = xaAirLStripOptPfx(pt);
    const ig = al_or(xaAirLCmodStructRetGuardNonopt(inner, cmod), () => xaAirLGuardKindSym(inner));
    if ((ig === null)) {
      return null;
    } else {
      return [sym("opt"), ig];
    }
  } else {
    return xaAirLCmodStructRetGuardNonopt(pt, cmod);
  }
}

/**
 * Return type a definition's runtime return guard checks. An unannotated definition's type is only inferred, and
 * the checker infers a singleton symbol type (or a closed union of them) for a body returning symbol literals; its
 * guard widens to plain `sym` (`(? sym)` when nullable), the guard such a body got before Wave-T12, so a tail call
 * to a differently typed callee keeps its constant-space `rt_tail_guard` form. A declared return keeps its exact type.
 */
export function xaAirLCmodGuardRetType(fname: unknown, rtype: unknown, cmod: unknown): unknown {
  if ((!(xaCmodDeclaredRetcnt(fname, cmod) === null))) {
    return rtype;
  } else if (al_truthy(xaSymLitP(rtype))) {
    return "sym";
  } else if (al_truthy(xaTypRecCodeP(rtype))) {
    return "map";
  } else if ((stringp(rtype) && (al_len(rtype) >= 8n) && al_equal(al_sub(rtype, 0n, 8n), "opt:rec:"))) {
    return "opt:map";
  } else if ((al_truthy(xaAirLTyOrP(rtype)) ||
    al_truthy(xaAirLTyOptP(rtype)) ||
    (stringp(rtype) && (al_len(rtype) >= 5n) && al_equal(al_sub(rtype, 0n, 4n), "opt:")))) {
    const fl = xaAirLTyFlatten(rtype);
    if ((!al_truthy(xaSymAllLitP(tail(fl))))) {
      return rtype;
    } else if (al_truthy(head(fl))) {
      return "opt:sym";
    } else {
      return "sym";
    }
  } else {
    return rtype;
  }
}

/**
 * Convert one compiled-module (`cmod`) function record into an AIR-lowerable def record with struct/ADT
 * guards, tracing, and caps.
 */
export function xaAirLCmodBuildDef(fname: unknown, frec: unknown, cmod: unknown, ftypes: unknown, fncaps: unknown, tfn: unknown): unknown {
  if (al_equal(fname, "xa-std-lparen")) {
    return xaAirOk(["xa-std-lparen", null, 1n, 0n, [xaStdLparen()], null, null, null, null, null]);
  } else if (al_equal(fname, "xa-std-rparen")) {
    return xaAirOk(["xa-std-rparen", null, 1n, 0n, [xaStdRparen()], null, null, null, null, null]);
  } else {
    const oparams0 = nth(2n, frec);
    const body0 = nth(3n, frec);
    const obody1 = ((body0 === null) ? [null] : body0);
    const fthit = ((ftypes === null) ? null : xaSbGet(fname, ftypes));
    const ptypes = ((fthit === null) ? null : head(tail(fthit)));
    const rtype = ((fthit === null) ? 0n : xaAirLCmodGuardRetType(fname, tail(tail(fthit)), cmod));
    const sguard = xaAirLCmodStructRetGuard(rtype, cmod);
    const symret = ((sguard === null) ? xaAirLCmodStructGuardExpr(sym("__air_ret"), rtype, cmod) : null);
    const guardP = ((!(symret === null)) ? true : xaAirLCmodHasStructParamP(ptypes, cmod));
    const renameP = (al_truthy(guardP) ? xaAirLCmodAnyReservedParamP(oparams0) : null);
    const params0 = (al_truthy(renameP) ? xaAirLCmodGuardFreshParams(oparams0, 0n, null) : oparams0);
    const body1 = (
      al_truthy(renameP)
        ? [cons(sym("let"), cons(xaTraceParamBnds(oparams0, params0, null), obody1))]
        : obody1
    );
    const tracedP = ((!(tfn === null)) ? xaTraceMatchesP(tfn, fname) : null);
    const tr = (al_truthy(tracedP) ? xaMaybeTraceFn(fname, params0, body1, cmod) : cons(params0, body1));
    const useParams = head(tr);
    const body3 = tail(tr);
    const body3r = xaVecnWrapRetGuards(body3, rtype, symret, useParams, ptypes, cmod);
    const body4 = (
      (!al_truthy(guardP))
        ? body3r
        : (() => {
          const rp = xaAirLCmodRevParamTypes(useParams, ptypes, null, null);
          return xaVlinWrapParamGuards(rp[0], rp[1], body3r, cmod, rtype);
        })()
    );
    const body = xaAirLStripContracts(body4);
    const allowbig = xaAirLCmodRawI64CtorP(fname, rtype, obody1, cmod);
    const pr = xaAirLCmodCollectParams(useParams, ptypes, allowbig, new Map(), null);
    if (al_truthy(xaAirErrP(pr))) {
      return pr;
    } else if ((xaListLen(useParams) > 1030n)) {
      return xaAirErr(("air-lower: Too many function parameters (max 1030) in " + fname));
    } else if ((body === null)) {
      return xaAirErr(("air-lower: empty body in " + fname));
    } else {
      const chit = ((fncaps === null) ? null : xaSbGet(fname, fncaps));
      const cspec = (((chit === null) || (tail(chit) === null)) ? null : tail(chit));
      const dcaps0 = ((cspec === null) ? null : head(cspec));
      const needIo = (
        (!(tfn === null))
          ? (al_truthy(tracedP) ? tracedP : al_bool((!al_truthy(xaTraceStdHelperP(fname)))))
          : null
      );
      const dcaps = (
        (al_truthy(needIo) && (xaAirLCmodInStrListP("io", dcaps0) === null))
          ? cons("io", dcaps0)
          : dcaps0
      );
      const cr = ((dcaps === null) ? xaAirOk(0n) : xaAirLCmodCapsMask(dcaps, 0n));
      if (al_truthy(xaAirErrP(cr))) {
        return cr;
      } else {
        const pinfo = xaAirLFinalizeParamsLoop(head(tail(pr)), tail(tail(pr)), 0n, null, null, null);
        const rsymStr = ((!(sguard === null)) ? null : ((al_equal(rtype, 1n) && al_truthy(xaAirLCmodRawI64RefP(fname, obody1, cmod))) ? null : (((al_equal(rtype, 0n) ||
            al_equal(rtype, "bool") ||
            al_truthy(xaAirLTyOrP(rtype)) ||
            al_truthy(xaAirLTyOptP(rtype))) &&
          al_equal(xaCmodDeclaredRetcnt(fname, cmod), 1n)) ? "any" : xaAirLCmodTypeSymName(rtype, null))));
        const hasRet = (al_bool((!(sguard === null))) || al_bool((!(rsymStr === null))));
        const rgk = ((!(sguard === null)) ? sguard : (al_truthy(hasRet) ? xaAirLCmodGuardKindStr(rsymStr) : null));
        const rguards = ((rgk === null) ? null : [rgk]);
        const fbipPn = xaAirLCmodFbipSlot(fname, nth(2n, pinfo), cmod);
        const kst = xaAppendFast(
          (al_truthy(guardP) ? xaAirLCmodRawStructParams(useParams, ptypes, cmod, null) : null),
          xaAirLCmodUniqParams(fname, useParams, cmod)
        );
        const sgi = (
          (al_truthy(guardP) && (!al_truthy(tracedP)))
            ? [body3r, useParams, ptypes, xaAirLCmodParamDescs(useParams, ptypes, cmod, null), rtype]
            : null
        );
        return xaAirOk(
          xaDwsDefWithInfo(
            [
              fname,
              nth(0n, pinfo),
              1n,
              tail(cr),
              body,
              null,
              nth(1n, pinfo),
              rguards,
              hasRet,
              nth(2n, pinfo),
              fbipPn,
              kst,
              sgi
            ],
            fname,
            cmod
          )
        );
      }
    }
  }
}

/**
 * FBIP def slot `(rlin-names mlin-names [uret-tbl])`: the `-O2` linear-ownership parameter names, plus the module's
 * uniqueness table when any definition declares a `!T` signature, so a `!T`-returning call result updates in place.
 */
export function xaAirLCmodFbipSlot(fname: unknown, pnames: unknown, cmod: unknown): unknown {
  const pn = (al_truthy(xaCmodO2P(cmod)) ? xaAirLCmodFbipPnamesLoop(fname, pnames, cmod, null, null) : null);
  const ut = xaCmodUtbl(cmod);
  const uret = (((!(ut === null)) && al_truthy(xaSbHasP(" ?has_uniq", ut))) ? ut : null);
  if ((uret === null)) {
    return pn;
  } else if ((pn === null)) {
    return [null, null, uret];
  } else {
    return [nth(0n, pn), nth(1n, pn), uret];
  }
}

/**
 * Unique (`!T`) parameters `(pname uniq base)` of a definition from the uniqueness table (whose checker guarantees
 * affine use), for in-place updates (`xa-air-l-fbip-upd-lbl`).
 */
export function xaAirLCmodUniqParams(fname: unknown, params: unknown, cmod: unknown): unknown {
  const uhit = xaUqUtblGet(fname, xaCmodUtbl(cmod));
  if (((uhit === null) || (!pairp(tail(uhit))))) {
    return null;
  } else {
    return xaAirLCmodUniqParamsLoop(params, head(tail(uhit)), null);
  }
}

/** Zip parameter names with their unique container kinds. */
export function xaAirLCmodUniqParamsLoop(params: unknown, puniqs: unknown, acc: unknown): unknown {
  if (((params === null) || (!pairp(puniqs)))) {
    return reverse(acc);
  } else {
    const pn = (symbolp(head(params)) ? symbolToString(head(params)) : head(params));
    return xaAirLCmodUniqParamsLoop(tail(params), tail(puniqs), ((stringp(pn) && stringp(head(puniqs))) ? cons([pn, sym("uniq"), head(puniqs)], acc) : acc));
  }
}

/** Struct guard descriptor (`xa-air-l-cmod-struct-ret-guard`) of each parameter's type, nil for the unguarded ones. */
export function xaAirLCmodParamDescs(params: unknown, ptypes: unknown, cmod: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return reverse(acc);
  } else {
    return xaAirLCmodParamDescs(tail(params), (pairp(ptypes) ? tail(ptypes) : null), cmod, cons((pairp(ptypes) ? xaAirLCmodStructRetGuard(head(ptypes), cmod) : null), acc));
  }
}

/**
 * Struct parameters of a definition whose struct guard wraps the whole body: raw f64/i64 ones `(pname sub nf)`, whose
 * fields can be read unchecked inside it (see `xa-air-l-known-raw-struct-nf`), and boxed ones `(pname 'st (nf . tag))`,
 * whose -O2 inlined accessor calls skip the shape test (see `xa-air-l-sacc-proven-p`).
 */
export function xaAirLCmodRawStructParams(params: unknown, ptypes: unknown, cmod: unknown, acc: unknown): unknown {
  if (((params === null) || (!pairp(ptypes)))) {
    return reverse(acc);
  } else {
    const d = xaAirLCmodStructRetGuard(head(ptypes), cmod);
    const pn = (symbolp(head(params)) ? symbolToString(head(params)) : head(params));
    return xaAirLCmodRawStructParams(tail(params), tail(ptypes), cmod, ((!(pairp(d) && stringp(pn))) ? acc : (al_eq(head(d), sym("raw-f64-struct")) ? cons([pn, 120n, nth(1n, d)], acc) : (al_eq(head(d), sym("raw-i64-struct")) ? cons([pn, 152n, nth(1n, d)], acc) : (al_eq(head(d), sym("struct")) ? cons([pn, sym("st"), cons(nth(1n, d), nth(2n, d))], acc) : acc)))));
  }
}

/**
 * Iterate over a compiler module's ordered function names to build normalized AIR def records and
 * signature entries.
 */
export function xaAirLCmodScanDefsLoop(names: unknown, funs: unknown, cmod: unknown, ftypes: unknown, fncaps: unknown, tfn: unknown, fnSigs: unknown, defsRev: unknown): unknown {
  if ((names === null)) {
    return xaAirOk(cons(fnSigs, defsRev));
  } else {
    const fname = head(names);
    const fhit = xaSbGet(fname, funs);
    if ((fhit === null)) {
      return xaAirLCmodScanDefsLoop(tail(names), funs, cmod, ftypes, fncaps, tfn, fnSigs, defsRev);
    } else if (al_truthy(xaSbHasP(fname, fnSigs))) {
      return xaAirErr(("air-lower: duplicate function " + fname));
    } else {
      const dr = xaAirLCmodBuildDef(fname, tail(fhit), cmod, ftypes, fncaps, tfn);
      if (al_truthy(xaAirErrP(dr))) {
        return dr;
      } else {
        const d = tail(dr);
        const nsigs = xaSbPut(fname, [xaListLen(nth(1n, d)), nth(2n, d), nth(3n, d), nth(7n, d), null], fnSigs);
        return xaAirLCmodScanDefsLoop(tail(names), funs, cmod, ftypes, fncaps, tfn, nsigs, cons(d, defsRev));
      }
    }
  }
}

/** Parse keyword-style `cmod` lowering options (`mod-name`, `pure-clo`, `ext-sigs`) from a property list. */
export function xaAirLCmodParsePlist(xs: unknown, mn: unknown, pc: unknown, es: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return [mn, pc, es];
  } else {
    const k = stringDowncase(al_str(head(xs)));
    const v = head(tail(xs));
    if ((al_equal(k, "mod-name") || al_equal(k, ":mod-name"))) {
      return xaAirLCmodParsePlist(tail(tail(xs)), (stringp(v) ? v : mn), pc, es);
    } else if ((al_equal(k, "pure-clo") ||
      al_equal(k, ":pure-clo") ||
      al_equal(k, "pure-clo-verified") ||
      al_equal(k, ":pure-clo-verified"))) {
      return xaAirLCmodParsePlist(tail(tail(xs)), mn, v, es);
    } else if ((al_equal(k, "ext-sigs") || al_equal(k, ":ext-sigs"))) {
      return xaAirLCmodParsePlist(tail(tail(xs)), mn, pc, v);
    } else {
      return xaAirLCmodParsePlist(tail(tail(xs)), mn, pc, es);
    }
  }
}

/**
 * Normalize flexible `cmod` lowering options (nil, bool, map, plist, or positional list) into `(mod-name
 * pure-clo ext-sigs)`.
 */
export function xaAirLCmodParseOpts(opts: unknown): unknown {
  if ((opts === null)) {
    return ["module", null, null];
  } else if (al_eq(opts, true)) {
    return ["module", true, null];
  } else if (mapp(opts)) {
    const mn = (opts.get("mod-name") ?? null);
    return [(stringp(mn) ? mn : "module"), (opts.get("pure-clo") ?? null), (opts.get("ext-sigs") ?? null)];
  } else if (pairp(opts)) {
    if (symbolp(head(opts))) {
      return xaAirLCmodParsePlist(opts, "module", null, null);
    } else {
      const mn = nth(0n, opts);
      return [
        (stringp(mn) ? mn : "module"),
        (pairp(tail(opts)) ? nth(1n, opts) : null),
        ((pairp(tail(opts)) && pairp(tail(tail(opts)))) ? nth(2n, opts) : null)
      ];
    }
  } else {
    return ["module", al_bool((!(opts === null))), null];
  }
}

/** True for the kinds a `list` guard accepts (`pair`, `nil`, or the `list` union itself). */
export function xaAirLCwListKP(k: unknown): unknown {
  return (
    al_equal(k, "pair") ||
    (al_equal(k, "nil") || (al_equal(k, "list") || (al_equal(k, "plist") || al_equal(k, "ppair"))))
  );
}

export function xaAirLCwPlistKP(k: unknown): unknown {
  return (al_equal(k, "nil") || (al_equal(k, "plist") || al_equal(k, "ppair")));
}

/** True for the kinds a `number` guard accepts (fixnum, bigint, int union, boxed `f64`, or the `number` union itself). */
export function xaAirLCwNumKP(k: unknown): unknown {
  return (
    al_equal(k, "fix") ||
    (al_equal(k, "bigint") || (al_equal(k, "int") || (al_equal(k, "f64") || al_equal(k, "number"))))
  );
}

/**
 * True for a struct/tuple kind: `(S . desc)` for a value passing guard descriptor `desc` (`(raw-f64-struct nf tag)`,
 * `(raw-i64-struct nf tag)`, `(struct nf tag)`, `(adt base nvars)`, `(pvec)`, or `(tup n)`), or `(R lo hi [len])`
 * for a plain vector whose slot 0 is a fixnum ADT tag in `[lo, hi]` with optional exact length `len`.
 */
export function xaAirLCwStP(k: unknown): unknown {
  return (pairp(k) && (al_eq(head(k), sym("s")) || al_eq(head(k), sym("r"))));
}

/** True for an optional nullable kind `(O . inner)`. */
export function xaAirLCwOptP(k: unknown): unknown {
  return (pairp(k) && al_eq(head(k), sym("o")));
}

/** Exact plain boxed vector (subtag 104) length of a struct/tuple kind, or nil when unknown or raw-struct. */
export function xaAirLCwStPlainLen(k: unknown): unknown {
  if ((!al_truthy(xaAirLCwStP(k)))) {
    return null;
  } else if (al_eq(head(k), sym("s"))) {
    const t1 = nth(1n, k);
    if (al_eq(t1, sym("tup"))) {
      return nth(2n, k);
    } else if (al_eq(t1, sym("struct"))) {
      return al_wrap((nth(2n, k) + 1n));
    } else if (al_eq(t1, sym("pvec"))) {
      return 5n;
    } else {
      return null;
    }
  } else if ((xaListLen(k) > 3n)) {
    return nth(3n, k);
  } else {
    return null;
  }
}

/**
 * AIR kind every value of struct/tuple kind `k` has: raw structs and length-indexed typed vectors keep their
 * own subtag kind, the others are plain vectors.
 */
export function xaAirLCwStBase(k: unknown): unknown {
  if ((al_eq(head(k), sym("m")) || al_eq(head(k), sym("l")))) {
    return "map";
  } else if ((al_eq(head(k), sym("s")) && al_eq(nth(1n, k), sym("raw-f64-struct")))) {
    return "raw-f64-struct";
  } else if ((al_eq(head(k), sym("s")) && al_eq(nth(1n, k), sym("raw-i64-struct")))) {
    return "raw-i64-struct";
  } else if ((al_eq(head(k), sym("s")) && al_eq(nth(1n, k), sym("tvec")))) {
    return nth(2n, k);
  } else {
    return "vec";
  }
}

/**
 * Closed-world kind of a non-optional structured guard descriptor (`struct`, `raw-*`, `adt`, `pvec`, `tup`,
 * `tvec`), else `'none`. A `(or ...)` union admits values of several kinds at once, so it is deliberately
 * unknown here: no caller may read one concrete kind out of it, and no guard of it is ever proven redundant.
 */
export function xaAirLCwDescKindNonopt(d: unknown): unknown {
  if (stringp(d)) {
    return d;
  } else if (al_truthy(xaAirLGkOrP(d))) {
    return sym("none");
  } else if (al_truthy(xaAirLGkRecP(d))) {
    return [sym("m"), nth(1n, d)];
  } else if ((pairp(d) &&
    (al_eq(head(d), sym("raw-f64-struct")) ||
      al_eq(head(d), sym("raw-i64-struct")) ||
      al_eq(head(d), sym("struct")) ||
      al_eq(head(d), sym("adt")) ||
      al_eq(head(d), sym("pvec")) ||
      al_eq(head(d), sym("tup")) ||
      al_eq(head(d), sym("tvec"))))) {
    return cons(sym("s"), d);
  } else {
    return sym("none");
  }
}

/**
 * Closed-world kind of a structured guard descriptor (`struct`, `raw-*`, `adt`, `pvec`, `tup`, `tvec`, `opt`),
 * else `'none`.
 */
export function xaAirLCwDescKind(d: unknown): unknown {
  if ((pairp(d) && al_eq(head(d), sym("opt")))) {
    const ik = xaAirLCwDescKindNonopt(xaAirLGkOptInner(d));
    if ((al_eq(ik, sym("none")) || al_equal(ik, "nil"))) {
      return sym("none");
    } else {
      return cons(sym("o"), ik);
    }
  } else {
    return xaAirLCwDescKindNonopt(d);
  }
}

/**
 * True when every value of struct/tuple kind `k` passes the guard of struct/tuple kind `g`: equal kinds, an ADT tag
 * range inside `[base, base + nvars)`, or a plain-vec kind with exact length matching `(S tup n)`.
 */
export function xaAirLCwStSatP(k: unknown, g: unknown): unknown {
  if (al_equal(k, g)) {
    return true;
  } else if ((pairp(k) &&
    al_eq(head(k), sym("r")) &&
    al_eq(head(g), sym("s")) &&
    al_eq(nth(1n, g), sym("adt")))) {
    return (al_bool((nth(1n, k) >= nth(2n, g))) && al_bool((nth(2n, k) < (nth(2n, g) + nth(3n, g)))));
  } else if ((al_eq(head(g), sym("s")) && al_eq(nth(1n, g), sym("tup")))) {
    const kl = xaAirLCwStPlainLen(k);
    return (numberp(kl) && al_equal(kl, nth(2n, g)));
  } else {
    return null;
  }
}

/**
 * Join of two struct/tuple kinds: equal kind, hull of two ADT tag ranges (preserving equal length), ADT guard covering
 * a range, common exact plain-vec length `(S tup n)`, else join of their AIR kinds.
 */
export function xaAirLCwStJoin(a: unknown, b: unknown): unknown {
  if (al_equal(a, b)) {
    return a;
  } else if ((al_eq(head(a), sym("r")) && al_eq(head(b), sym("r")))) {
    const la = xaAirLCwStPlainLen(a);
    const lb = xaAirLCwStPlainLen(b);
    const lo = ((nth(1n, a) < nth(1n, b)) ? nth(1n, a) : nth(1n, b));
    const hi = ((nth(2n, a) > nth(2n, b)) ? nth(2n, a) : nth(2n, b));
    if ((numberp(la) && al_equal(la, lb))) {
      return [sym("r"), lo, hi, la];
    } else {
      return [sym("r"), lo, hi];
    }
  } else if ((al_eq(head(a), sym("r")) && al_eq(head(b), sym("s")) && al_truthy(xaAirLCwStSatP(a, b)))) {
    return b;
  } else if ((al_eq(head(b), sym("r")) && al_eq(head(a), sym("s")) && al_truthy(xaAirLCwStSatP(b, a)))) {
    return a;
  } else {
    const la = xaAirLCwStPlainLen(a);
    const lb = xaAirLCwStPlainLen(b);
    if ((numberp(la) && al_equal(la, lb))) {
      return [sym("s"), sym("tup"), la];
    } else {
      return xaAirLCwJoin(xaAirLCwStBase(a), xaAirLCwStBase(b));
    }
  }
}

/**
 * True for the members of the AIR `vec` family a `vec` guard accepts (plain vectors, raw f64/i64 structs and the
 * struct kinds). A length-indexed typed vector (`(S tvec "f64-vec" N)`) is NOT one: `f64-vec` .. `u8-vec` carry
 * their own header subtags and fail a plain `vec` check.
 */
export function xaAirLCwVecKP(k: unknown): unknown {
  return (
    al_equal(k, "vec")
      ? true
      : (
        al_equal(k, "raw-f64-struct")
          ? true
          : (
            al_equal(k, "raw-i64-struct")
              ? true
              : (
                al_truthy(xaAirLCwStP(k))
                  ? al_bool((!(al_eq(head(k), sym("s")) && al_eq(nth(1n, k), sym("tvec")))))
                  : null
              )
          )
      )
  );
}

/** True for a multiple-value kind `(mv k0 k1 ...)`. */
export function xaAirLCwMvP(k: unknown): unknown {
  return (pairp(k) && al_eq(head(k), sym("mv")));
}

/** Single-value view of a kind: slot 0 of a multiple-value kind (`nil` for zero values), else the kind itself. */
export function xaAirLCwK1(k: unknown): unknown {
  if ((!al_truthy(xaAirLCwMvP(k)))) {
    return k;
  } else if (pairp(tail(k))) {
    return nth(1n, k);
  } else {
    return "nil";
  }
}

/** Non-nil projection of a single-value kind (used for short-circuiting non-final `or` operands). */
export function xaAirLCwNonnil(k: unknown): unknown {
  const k1 = xaAirLCwK1(k);
  if (al_equal(k1, "nil")) {
    return sym("bot");
  } else if (al_truthy(xaAirLCwOptP(k1))) {
    return tail(k1);
  } else if (al_equal(k1, "list")) {
    return "pair";
  } else if (al_equal(k1, "plist")) {
    return "ppair";
  } else {
    return k1;
  }
}

/** Slotwise join of two multiple-value slot lists; a slot only one side has becomes `'none` (it may be padded). */
export function xaAirLCwJoinSlots(as: unknown, bs: unknown, acc: unknown): unknown {
  if (((as === null) && (bs === null))) {
    return cons(sym("mv"), reverse(acc));
  } else if (((as === null) || (bs === null))) {
    return xaAirLCwJoinSlots((pairp(as) ? tail(as) : null), (pairp(bs) ? tail(bs) : null), cons(sym("none"), acc));
  } else {
    return xaAirLCwJoinSlots(tail(as), tail(bs), cons(xaAirLCwJoin(head(as), head(bs)), acc));
  }
}

/** Wrap a non-nil joined kind into `(O . j)` unless it is already unknown, multi-value, `nil`, or `list`. */
export function xaAirLCwWrapOpt(j: unknown): unknown {
  if ((al_eq(j, sym("none")) || al_truthy(xaAirLCwMvP(j)))) {
    return sym("none");
  } else if (al_eq(j, sym("bot"))) {
    return "nil";
  } else if ((al_equal(j, "nil") ||
    al_equal(j, "list") ||
    al_equal(j, "plist") ||
    al_truthy(xaAirLCwOptP(j)))) {
    return j;
  } else if (al_equal(j, "ppair")) {
    return "plist";
  } else if (al_equal(j, "pair")) {
    return "list";
  } else {
    return cons(sym("o"), j);
  }
}

/** Least upper bound of two non-optional, non-nil, single-value closed-world kinds. */
export function xaAirLCwJoinNonopt(a: unknown, b: unknown): unknown {
  if (al_eq(a, sym("bot"))) {
    return b;
  } else if (al_eq(b, sym("bot"))) {
    return a;
  } else if ((al_eq(a, sym("none")) || al_eq(b, sym("none")))) {
    return sym("none");
  } else if (al_equal(a, b)) {
    return a;
  } else if ((al_truthy(xaRecCwKP(a)) || al_truthy(xaRecCwKP(b)))) {
    return xaRecCwJoinAny(a, b);
  } else if ((al_truthy(xaAirLCwStP(a)) && al_truthy(xaAirLCwStP(b)))) {
    return xaAirLCwStJoin(a, b);
  } else if (al_truthy(xaAirLCwStP(a))) {
    if (stringp(b)) {
      return xaAirLCwJoinNonopt(xaAirLCwStBase(a), b);
    } else {
      return sym("none");
    }
  } else if (al_truthy(xaAirLCwStP(b))) {
    if (stringp(a)) {
      return xaAirLCwJoinNonopt(a, xaAirLCwStBase(b));
    } else {
      return sym("none");
    }
  } else if (((!stringp(a)) || (!stringp(b)))) {
    return sym("none");
  } else if ((al_truthy(xaAirLCwPlistKP(a)) && al_truthy(xaAirLCwPlistKP(b)))) {
    return "plist";
  } else if ((al_truthy(xaAirLCwListKP(a)) && al_truthy(xaAirLCwListKP(b)))) {
    return "list";
  } else if ((al_truthy(xaAirLIntKindP(a)) && al_truthy(xaAirLIntKindP(b)))) {
    return "int";
  } else if ((al_truthy(xaAirLCwNumKP(a)) && al_truthy(xaAirLCwNumKP(b)))) {
    return "number";
  } else if ((al_truthy(xaAirLCwVecKP(a)) && al_truthy(xaAirLCwVecKP(b)))) {
    return "vec";
  } else {
    return sym("none");
  }
}

/**
 * Least upper bound of two closed-world kinds: `'bot` is the identity, `'none` absorbs, multiple-value kinds join
 * slotwise (a single value counting as one slot), `nil` joins with concrete kinds to `(O . k)` (or `list` for `pair`),
 * and mixed list, number or vec family kinds widen to their AIR union.
 */
export function xaAirLCwJoin(a: unknown, b: unknown): unknown {
  if (al_eq(a, sym("bot"))) {
    return b;
  } else if (al_eq(b, sym("bot"))) {
    return a;
  } else if ((al_eq(a, sym("none")) || al_eq(b, sym("none")))) {
    return sym("none");
  } else if ((al_truthy(xaAirLCwMvP(a)) || al_truthy(xaAirLCwMvP(b)))) {
    return xaAirLCwJoinSlots((al_truthy(xaAirLCwMvP(a)) ? tail(a) : [a]), (al_truthy(xaAirLCwMvP(b)) ? tail(b) : [b]), null);
  } else if (al_equal(a, b)) {
    return a;
  } else if (al_equal(a, "nil")) {
    return xaAirLCwWrapOpt(b);
  } else if (al_equal(b, "nil")) {
    return xaAirLCwWrapOpt(a);
  } else if ((al_truthy(xaAirLCwOptP(a)) && al_truthy(xaAirLCwOptP(b)))) {
    return xaAirLCwWrapOpt(xaAirLCwJoinNonopt(tail(a), tail(b)));
  } else if (al_truthy(xaAirLCwOptP(a))) {
    return xaAirLCwWrapOpt(xaAirLCwJoinNonopt(tail(a), b));
  } else if (al_truthy(xaAirLCwOptP(b))) {
    return xaAirLCwWrapOpt(xaAirLCwJoinNonopt(a, tail(b)));
  } else {
    return xaAirLCwJoinNonopt(a, b);
  }
}

/**
 * True when every value of kind `k` passes the runtime check of guard kind `g`: an `h.check` kind, a struct/tuple
 * guard kind, or an optional `(O . inner)` guard kind (`'bot` passes vacuously).
 */
export function xaAirLCwSatP(k: unknown, g: unknown): unknown {
  if (al_eq(k, sym("bot"))) {
    return true;
  } else if (al_truthy(xaAirLCwOptP(g))) {
    if (al_equal(k, "nil")) {
      return true;
    } else if (al_truthy(xaAirLCwOptP(k))) {
      return xaAirLCwSatP(tail(k), tail(g));
    } else {
      return xaAirLCwSatP(k, tail(g));
    }
  } else if (al_truthy(xaAirLCwOptP(k))) {
    return (al_equal(g, "list") ? xaAirLCwSatP(tail(k), "list") : null);
  } else if (al_truthy(xaRecCwKP(g))) {
    return xaRecCwSatP(k, g);
  } else if (al_truthy(xaRecCwKP(k))) {
    return xaAirLCwSatP("map", g);
  } else if (al_truthy(xaAirLCwStP(g))) {
    return xaAirLCwStSatP(k, g);
  } else if ((al_truthy(xaAirLCwStP(k)) && stringp(g))) {
    return xaAirLCwSatP(xaAirLCwStBase(k), g);
  } else if (((!stringp(k)) || (!stringp(g)))) {
    return null;
  } else if (al_equal(k, g)) {
    return true;
  } else if (al_equal(g, "plist")) {
    return xaAirLCwPlistKP(k);
  } else if (al_equal(g, "pair")) {
    return (al_equal(k, "pair") || al_equal(k, "ppair"));
  } else if (al_equal(g, "list")) {
    return xaAirLCwListKP(k);
  } else if (al_equal(g, "int")) {
    return xaAirLIntKindP(k);
  } else if (al_equal(g, "number")) {
    return xaAirLCwNumKP(k);
  } else if (al_equal(g, "vec")) {
    return xaAirLCwVecKP(k);
  } else {
    return null;
  }
}

/**
 * Runtime kind of a quoted or self-evaluating datum (quoted vectors are plain subtag-104 tuples of known length).
 * A quoted vector literal reaches the walk as the reader's `(__xa_vec_lit e ...)` marker list, never as a `vecp`,
 * so it must be classified as a tuple before the `pairp` arm (matching `xa-air-l-emit-quoted`); misreading it as
 * `"pair"` would elide a `pair` guard on a value that is really a boxed vector.
 */
export function xaAirLCwDatumKind(d: unknown): unknown {
  if ((d === null)) {
    return "nil";
  } else if (f64p(d)) {
    return "f64";
  } else if (numberp(d)) {
    if (al_truthy(xaAirLFixnumFits(d))) {
      return "fix";
    } else {
      return "bigint";
    }
  } else if (stringp(d)) {
    return "string";
  } else if (symbolp(d)) {
    return "symbol";
  } else if ((al_truthy(xaAirLVecLitHeadP(d)) && al_truthy(xaAirProperListP(d)))) {
    return [sym("s"), sym("tup"), xaListLen(tail(d))];
  } else if (pairp(d)) {
    return "pair";
  } else if (vecp(d)) {
    return [sym("s"), sym("tup"), al_len(d)];
  } else {
    return sym("none");
  }
}

/** Kind proven by an AIR result fact (`fix`, `(kind K)` or `(tag 7)`), else `'none`. */
export function xaAirLCwFactKind(f: unknown): unknown {
  if (al_equal(f, "fix")) {
    return "fix";
  } else if ((pairp(f) && al_equal(head(f), "kind") && pairp(tail(f)) && stringp(nth(1n, f)))) {
    return nth(1n, f);
  } else if ((pairp(f) && al_equal(head(f), "tag") && pairp(tail(f)) && al_equal(nth(1n, f), 7n))) {
    return "nil";
  } else {
    return sym("none");
  }
}

/**
 * Result kind of builtin `bn` applied to argument kinds `kinds` (`argc` of them): the AIR-H proven result fact of the
 * op or runtime routine `xa-air-l-plan-builtin-opts` lowers it to, refined for kind-preserving `put` and string `at`
 * (`'bot` for `error`, `'none` when unknown).
 */
export function xaAirLCwBiKind(bn: unknown, argc: unknown, kinds: unknown): unknown {
  const hop = ((!(xaAirLUnaryHOp(bn) === null)) ? xaAirLUnaryHOp(bn) : ((!(xaAirLBinaryHOp(bn) === null)) ? xaAirLBinaryHOp(bn) : ((!(xaAirLTernaryHOp(bn) === null)) ? xaAirLTernaryHOp(bn) : null)));
  if ((al_equal(bn, "error") || al_equal(bn, "__xa_contract_fail"))) {
    return sym("bot");
  } else if ((al_equal(bn, "not") ||
    al_equal(bn, "null") ||
    (!(xaAirLPredKind(bn) === null)) ||
    (!(xaAirLCmpOp(bn) === null)))) {
    return sym("none");
  } else if (al_equal(bn, "fx-")) {
    return "fix";
  } else if (al_equal(bn, "__xa_future")) {
    return "future";
  } else if (al_equal(bn, "vec-set")) {
    const k0 = (pairp(kinds) ? head(kinds) : sym("none"));
    const pl = xaAirLCwStPlainLen(k0);
    if (al_eq(k0, sym("bot"))) {
      return sym("bot");
    } else if (numberp(pl)) {
      return [sym("s"), sym("tup"), pl];
    } else {
      return "vec";
    }
  } else if (al_equal(bn, "cons")) {
    const k1 = ((pairp(kinds) && pairp(tail(kinds))) ? nth(1n, kinds) : sym("none"));
    if (al_eq(k1, sym("bot"))) {
      return sym("bot");
    } else if (al_truthy(xaAirLCwPlistKP(k1))) {
      return "ppair";
    } else {
      return "pair";
    }
  } else if (al_equal(bn, "cdr")) {
    const k0 = (pairp(kinds) ? head(kinds) : sym("none"));
    if (al_eq(k0, sym("bot"))) {
      return sym("bot");
    } else if (al_truthy(xaAirLCwPlistKP(k0))) {
      return "plist";
    } else {
      return sym("none");
    }
  } else if ((!(hop === null))) {
    return xaAirLCwFactKind(xaAirOptHDefProvenFact(hop, null));
  } else if (al_equal(bn, "list")) {
    if ((argc === 0n)) {
      return "nil";
    } else {
      return "ppair";
    }
  } else if (al_equal(bn, "vec")) {
    return [sym("s"), sym("tup"), argc];
  } else if ((al_equal(bn, "cat") || al_equal(bn, "string-append"))) {
    return "string";
  } else if (al_equal(bn, "map")) {
    return "map";
  } else if (al_equal(bn, "put")) {
    const k0 = (pairp(kinds) ? head(kinds) : sym("none"));
    if (al_eq(k0, sym("bot"))) {
      return sym("bot");
    } else if (al_truthy(xaRecCwKP(k0))) {
      return "map";
    } else if (numberp(xaAirLCwStPlainLen(k0))) {
      return [sym("s"), sym("tup"), xaAirLCwStPlainLen(k0)];
    } else if ((al_truthy(xaAirLCwStP(k0)) && al_eq(head(k0), sym("s")) && al_eq(nth(1n, k0), sym("tvec")))) {
      return k0;
    } else if (al_truthy(xaAirLCwVecKP(k0))) {
      return "vec";
    } else if ((al_equal(k0, "map") ||
      al_equal(k0, "i64-vec") ||
      al_equal(k0, "f64-vec") ||
      al_equal(k0, "f32-vec") ||
      al_equal(k0, "i32-vec") ||
      al_equal(k0, "u8-vec"))) {
      return k0;
    } else {
      return sym("none");
    }
  } else if (al_equal(bn, "at")) {
    if ((!pairp(kinds))) {
      return sym("none");
    } else if (al_eq(head(kinds), sym("bot"))) {
      return sym("bot");
    } else if (al_equal(head(kinds), "string")) {
      return "fix";
    } else {
      return sym("none");
    }
  } else {
    const bi = xaAirLRtBuiltin(bn);
    if ((bi === null)) {
      return sym("none");
    } else {
      return xaWordU64CwRtKind(nth(2n, bi));
    }
  }
}

/**
 * Result kind of a direct call to `nm`: the kind of a single-value scalar return guard (which the callee checks on
 * every value it returns), else the kind inferred for an unguarded body (`ret-kinds`), else unknown.
 */
export function xaAirLCwRetKind(nm: unknown, ctx: unknown): unknown {
  return xaAirLCwRetKindRk(xaSbGetVal(nm, al_vec_ref(ctx, 1n)), xaSbGetVal(nm, al_vec_ref(ctx, 4n)));
}

/**
 * Kind of a call's result when its callee checks return guard descriptor `d`: a singleton symbol guard, or a union
 * of them, proves `symbol`. `xa-air-l-cw-desc-kind` keeps both unknown, so no such guard is ever proven redundant
 * from a plain `symbol` body kind.
 */
export function xaAirLCwRetDescKind(d: unknown): unknown {
  if (al_truthy(xaAirLGkSymlitP(d))) {
    return "symbol";
  } else if ((al_truthy(xaAirLGkOrP(d)) && al_truthy(xaAirLCwAllSymlitP(tail(d))))) {
    return "symbol";
  } else {
    return xaAirLCwDescKind(d);
  }
}

/** True when every member of a non-empty union guard member list is a singleton symbol descriptor. */
export function xaAirLCwAllSymlitP(ms: unknown): unknown {
  if ((!pairp(ms))) {
    return null;
  } else if ((!al_truthy(xaAirLGkSymlitP(head(ms))))) {
    return null;
  } else if ((tail(ms) === null)) {
    return true;
  } else {
    return xaAirLCwAllSymlitP(tail(ms));
  }
}

/**
 * xa-air-l-cw-ret-kind for a callee whose signature `sig` and `ret-kinds` entry `rk` (nil when absent) the call site
 * already read. Signatures are lists and inferred kinds are never nil, so each read decides membership too.
 */
export function xaAirLCwRetKindRk(sig: unknown, rk: unknown): unknown {
  const rg = (
    (pairp(sig) && pairp(tail(sig)) && pairp(tail(tail(sig))) && pairp(tail(tail(tail(sig)))))
      ? head(tail(tail(tail(sig))))
      : null
  );
  if (pairp(rg)) {
    if ((!((tail(rg) === null) && al_equal(nth(1n, sig), 1n)))) {
      return sym("none");
    } else if (stringp(head(rg))) {
      if ((al_equal(head(rg), "list") && (al_eq(rk, sym("bot")) || al_truthy(xaAirLCwPlistKP(rk))))) {
        return rk;
      } else {
        return head(rg);
      }
    } else {
      return xaAirLCwRetDescKind(head(rg));
    }
  } else if ((rk === null)) {
    return sym("none");
  } else {
    return rk;
  }
}

/**
 * Replace slot `i` of the closed-world context `#(cands fn-sigs proofs escaped ret-kinds callers cur-fn log bi-kinds
 * rec-fields hyps hyp-track called)` (`rec-fields` memoizes `xa-rec-cw-fields` per canonical record text, `hyps` and
 * `hyp-track` are the parameter kind hypotheses of xa-cwh-solve, `called` holds the candidates with a recorded direct
 * call), where `log` is nil or, while a fixpoint walk records its escape and call events, `('log . events-newest-first)`,
 * and `bi-kinds` memoizes the builtin result kinds that depend on the builtin's name alone (xa-air-l-cw-bi-memo).
 */
export function xaAirLCwCtxSet(ctx: unknown, i: unknown, v: unknown): unknown {
  return [
    ((i === 0n) ? v : al_vec_ref(ctx, 0n)),
    ((i === 1n) ? v : al_vec_ref(ctx, 1n)),
    ((i === 2n) ? v : al_vec_ref(ctx, 2n)),
    ((i === 3n) ? v : al_vec_ref(ctx, 3n)),
    ((i === 4n) ? v : al_vec_ref(ctx, 4n)),
    ((i === 5n) ? v : al_vec_ref(ctx, 5n)),
    ((i === 6n) ? v : al_vec_ref(ctx, 6n)),
    ((i === 7n) ? v : al_vec_ref(ctx, 7n)),
    ((i === 8n) ? v : al_vec_ref(ctx, 8n)),
    ((i === 9n) ? v : al_vec_ref(ctx, 9n)),
    ((i === 10n) ? v : al_vec_ref(ctx, 10n)),
    ((i === 11n) ? v : al_vec_ref(ctx, 11n)),
    ((i === 12n) ? v : al_vec_ref(ctx, 12n))
  ];
}

/**
 * Replace slot `i` (2 or 3) of the closed-world context with `v`, appending event `ev` to its event log when one is
 * being recorded.
 */
export function xaAirLCwCtxSetLogged(ctx: unknown, i: unknown, v: unknown, ev: unknown): unknown {
  const lg = al_vec_ref(ctx, 7n);
  return [
    al_vec_ref(ctx, 0n),
    al_vec_ref(ctx, 1n),
    ((i === 2n) ? v : al_vec_ref(ctx, 2n)),
    ((i === 3n) ? v : al_vec_ref(ctx, 3n)),
    al_vec_ref(ctx, 4n),
    al_vec_ref(ctx, 5n),
    al_vec_ref(ctx, 6n),
    ((lg === null) ? null : cons(sym("log"), cons(ev, tail(lg)))),
    al_vec_ref(ctx, 8n),
    al_vec_ref(ctx, 9n),
    al_vec_ref(ctx, 10n),
    al_vec_ref(ctx, 11n),
    al_vec_ref(ctx, 12n)
  ];
}

/**
 * Mark candidate (or hypothesis-eligible helper) `nm` as escaped (used as a value, shadowed, or called with a
 * mismatched arity). While logging inside `xa-air-l-cw-fix`, only records the event since `ctx[3]` is discarded.
 */
export function xaAirLCwEscape(nm: unknown, ctx: unknown): unknown {
  if ((al_truthy(xaSbHasP(nm, al_vec_ref(ctx, 0n))) || al_truthy(xaCwhEligP(nm, ctx)))) {
    const lg = al_vec_ref(ctx, 7n);
    if ((!(lg === null))) {
      return xaAirLCwCtxSet(ctx, 7n, cons(sym("log"), cons(cons(sym("esc"), nm), tail(lg))));
    } else if (al_truthy(xaSbHasP(nm, al_vec_ref(ctx, 3n)))) {
      return ctx;
    } else {
      return xaAirLCwCtxSet(ctx, 3n, xaSbPut(nm, true, al_vec_ref(ctx, 3n)));
    }
  } else {
    return ctx;
  }
}

/**
 * While inferring return kinds (`cur-fn` set), remember that the current function calls `nm` so a change of `nm`'s
 * inferred kind re-queues it.
 */
export function xaAirLCwNoteCall(nm: unknown, ctx: unknown): unknown {
  return xaAirLCwNoteCallRk(nm, xaSbHasP(nm, al_vec_ref(ctx, 4n)), ctx);
}

/** xa-air-l-cw-note-call given whether `nm` has an inferred kind (`in-rk`). */
export function xaAirLCwNoteCallRk(nm: unknown, inRk: unknown, ctx: unknown): unknown {
  const cur = al_vec_ref(ctx, 6n);
  if (((!stringp(cur)) || (!al_truthy(inRk)))) {
    return ctx;
  } else {
    const cs = xaSbGetVal(nm, al_vec_ref(ctx, 5n));
    if (((!(cs === null)) && al_truthy(xaSbHasP(cur, cs)))) {
      return ctx;
    } else {
      return xaAirLCwCtxSet(ctx, 5n, xaSbPut(nm, xaSbPut(cur, true, ((cs === null) ? new Map() : cs)), al_vec_ref(ctx, 5n)));
    }
  }
}

/**
 * Bind `nm` to kind `k` in a symbol-keyed closed-world scope `(vars . setq-set)` (unknown when the scope reassigns it);
 * binding a candidate's name shadows the function, so the candidate is conservatively escaped. Returns `(env . ctx)`.
 */
export function xaAirLCwBind(nm: unknown, k: unknown, env: unknown, ctx: unknown): unknown {
  const sq = tail(env);
  const vm = head(env);
  return cons(
    cons(
      (
        al_truthy(xaBiAliasP(nm))
          ? vm
          : mapPut(vm, stringToSymbol(nm), (((!(sq === null)) && al_truthy(xaSbHasP(nm, sq))) ? sym("none") : xaAirLCwK1(k)))
      ),
      sq
    ),
    xaAirLCwEscape(nm, ctx)
  );
}

/** Bind a name list to a kind list in order (parallel `let`), returning `(env . ctx)`. */
export function xaAirLCwBindAll(names: unknown, kinds: unknown, env: unknown, ctx: unknown): unknown {
  if ((names === null)) {
    return cons(env, ctx);
  } else {
    const br = xaAirLCwBind(head(names), (pairp(kinds) ? head(kinds) : sym("none")), env, ctx);
    return xaAirLCwBindAll(tail(names), (pairp(kinds) ? tail(kinds) : null), head(br), tail(br));
  }
}

/** Bind `lambda` or `mv-let` names (bare symbols or typed `(x T)` forms) as unknown kinds, returning `(env . ctx)`. */
export function xaAirLCwBindUnknown(ps: unknown, env: unknown, ctx: unknown): unknown {
  if ((!pairp(ps))) {
    return cons(env, ctx);
  } else {
    const p = head(ps);
    const nm = (symbolp(p) ? symbolToString(p) : ((pairp(p) && symbolp(head(p))) ? symbolToString(head(p)) : null));
    if ((nm === null)) {
      return xaAirLCwBindUnknown(tail(ps), env, ctx);
    } else {
      const br = xaAirLCwBind(nm, sym("none"), env, ctx);
      return xaAirLCwBindUnknown(tail(ps), head(br), tail(br));
    }
  }
}

/**
 * Bind `mv-let`/`bind` names to the slots of producer kind `p`: per-slot kinds of a multiple-value kind, a single
 * value's kind for the first name, `'bot` for all when `p` yields nothing, and unknown otherwise. Returns `(env . ctx)`.
 */
export function xaAirLCwBindMv(vars: unknown, p: unknown, env: unknown, ctx: unknown): unknown {
  if ((!pairp(vars))) {
    return cons(env, ctx);
  } else {
    const v = head(vars);
    const nm = (symbolp(v) ? symbolToString(v) : null);
    const k = (al_eq(p, sym("bot")) ? sym("bot") : (al_truthy(xaAirLCwMvP(p)) ? (pairp(tail(p)) ? nth(1n, p) : sym("none")) : p));
    const np = (al_eq(p, sym("bot")) ? sym("bot") : (al_truthy(xaAirLCwMvP(p)) ? (pairp(tail(p)) ? cons(sym("mv"), tail(tail(p))) : sym("none")) : sym("none")));
    const br = ((nm === null) ? cons(env, ctx) : xaAirLCwBind(nm, k, env, ctx));
    return xaAirLCwBindMv(tail(vars), np, head(br), tail(br));
  }
}

/**
 * Make the bound names among `names` unknown (variables a `lambda` body reassigns; captures are by value, so every
 * other captured variable keeps its kind).
 */
export function xaAirLCwForget(names: unknown, vm: unknown): unknown {
  if ((names === null)) {
    return vm;
  } else {
    const sy = stringToSymbol(head(names));
    return xaAirLCwForget(tail(names), (vm.has(sy) ? mapPut(vm, sy, sym("none")) : vm));
  }
}

/**
 * Kind of a symbol reference resolved like `xa-air-l-eval`; a candidate used as a value escapes. Returns `(k . ctx)`.
 * Scope kinds are never nil, so one lookup both finds a bound name and reads its kind.
 */
export function xaAirLCwSymKind(e: unknown, env: unknown, ctx: unknown): unknown {
  const vk = (head(env).get(e) ?? null);
  if ((!(vk === null))) {
    return cons(vk, ctx);
  } else {
    const nm = symbolToString(e);
    const alias = xaBiAliasP(nm);
    if (al_truthy(alias)) {
      return cons("closure", ctx);
    } else if (al_eq(e, true)) {
      return cons("symbol", ctx);
    } else if ((al_truthy(xaSbHasP(nm, al_vec_ref(ctx, 0n))) || al_truthy(xaCwhEligP(nm, ctx)))) {
      return cons("closure", xaAirLCwEscape(nm, ctx));
    } else if (al_truthy(xaSbHasP(nm, al_vec_ref(ctx, 1n)))) {
      return cons("closure", ctx);
    } else if (al_equal(nm, "nil")) {
      return cons("nil", ctx);
    } else if (al_equal(nm, "t")) {
      return cons("symbol", ctx);
    } else {
      return cons(sym("none"), ctx);
    }
  }
}

/**
 * Prepend a lazy `(evs exprs . env)` frame evaluating `exprs` left to right (xa-air-l-cw-run evaluates the first and
 * re-queues the rest), leaving one kind per expression on the kind stack.
 */
export function xaAirLCwPushArgs(exprs: unknown, env: unknown, ks: unknown): unknown {
  if (pairp(exprs)) {
    return cons(cons(sym("evs"), cons(exprs, env)), ks);
  } else {
    return ks;
  }
}

/**
 * Prepend frames evaluating a body sequence (each non-final value popped) so only its last kind remains; an empty
 * body yields `nil`.
 */
export function xaAirLCwPushSeq(body: unknown, env: unknown, ks: unknown): unknown {
  if ((body === null)) {
    return cons([sym("push"), "nil"], ks);
  } else {
    return xaAirLCwPushSeqRev(reverse(body), env, ks, true);
  }
}

/** Prepend the frames of a reversed body sequence; `last-p` marks the final expression, whose kind is kept. */
export function xaAirLCwPushSeqRev(rbody: unknown, env: unknown, ks: unknown, lastP: unknown): unknown {
  if ((rbody === null)) {
    return ks;
  } else {
    return xaAirLCwPushSeqRev(tail(rbody), env, (
      al_truthy(lastP)
        ? cons([sym("ev"), head(rbody), env], ks)
        : cons([sym("ev"), head(rbody), env], cons([sym("pop")], ks))
    ), null);
  }
}

/** Pop `n` kinds, returning `(kinds-in-push-order . rest)`. */
export function xaAirLCwTake(vs: unknown, n: unknown, acc: unknown): unknown {
  if (((n <= 0n) || (vs === null))) {
    return cons(acc, vs);
  } else {
    return xaAirLCwTake(tail(vs), al_wrap((n - 1n)), cons(head(vs), acc));
  }
}

/** Drop `n` kinds from the kind stack. */
export function xaAirLCwDrop(vs: unknown, n: unknown): unknown {
  if (((n <= 0n) || (vs === null))) {
    return vs;
  } else {
    return xaAirLCwDrop(tail(vs), al_wrap((n - 1n)));
  }
}

/** Pop `n` kinds and push their join. */
export function xaAirLCwPopJoin(vs: unknown, n: unknown, acc: unknown): unknown {
  if (((n <= 0n) || (vs === null))) {
    return cons(acc, vs);
  } else {
    return xaAirLCwPopJoin(tail(vs), al_wrap((n - 1n)), xaAirLCwJoin(acc, head(vs)));
  }
}

/** Builtin a call head resolves to (an `__xa_b_` alias, else a name no local or user function shadows), or nil. */
export function xaAirLCwBiHead(hd: unknown, env: unknown, ctx: unknown): unknown {
  if (((hd === null) || (!symbolp(hd)))) {
    return null;
  } else if (head(env).has(hd)) {
    return null;
  } else {
    const hn = symbolToString(hd);
    if (al_truthy(xaBiAliasP(hn))) {
      return xaBiName(hn);
    } else if (al_truthy(xaSbHasP(hn, al_vec_ref(ctx, 1n)))) {
      return null;
    } else {
      return hn;
    }
  }
}

/**
 * Narrow variable `x` to kind `k` in a symbol-keyed branch scope, keeping an already more precise kind and leaving
 * reassigned (`__xa_setq`) or unbound names alone.
 */
export function xaAirLCwNarrow(x: unknown, k: unknown, env: unknown): unknown {
  const vm = head(env);
  const cur = (vm.get(x) ?? null);
  const sq = tail(env);
  if (((cur === null) ||
    ((!(sq === null)) && al_truthy(xaSbHasP(symbolToString(x), sq))) ||
    al_truthy(xaAirLCwSatP(cur, k)))) {
    return env;
  } else {
    return cons(mapPut(vm, x, k), sq);
  }
}

/**
 * Branch scopes `(then-env . else-env)` of an atomic test: a builtin type predicate applied to a variable, or a bare
 * `list`-kinded variable (non-nil means `pair`); any other test refines nothing.
 */
export function xaAirLCwRefineAtom(tst: unknown, env: unknown, ctx: unknown): unknown {
  if ((pairp(tst) &&
    (al_eq(head(tst), sym("__xa_raw_f64_struct_p")) ||
      al_eq(head(tst), sym("__xa_raw_i64_struct_p"))) &&
    al_truthy(xaAirProperListP(tst)) &&
    (xaListLen(tst) === 4n) &&
    symbolp(nth(1n, tst)) &&
    (!(nth(1n, tst) === null)) &&
    (!(al_eq(nth(1n, tst), true))) &&
    numberp(nth(2n, tst)) &&
    (!(f64p(nth(2n, tst)))) &&
    al_truthy(xaAirLFixnumFits(nth(2n, tst))) &&
    (nth(2n, tst) >= 1n) &&
    symbolp(xaAirLUnwrapTagSym(nth(3n, tst))) &&
    (!(xaAirLUnwrapTagSym(nth(3n, tst)) === null)))) {
    return cons(
      xaAirLCwNarrow(nth(1n, tst), [
        sym("s"),
        (al_eq(head(tst), sym("__xa_raw_f64_struct_p")) ? sym("raw-f64-struct") : sym("raw-i64-struct")),
        nth(2n, tst),
        symbolToString(xaAirLUnwrapTagSym(nth(3n, tst)))
      ], env),
      env
    );
  } else if ((pairp(tst) &&
    al_eq(head(tst), sym("__xa_plain_vec_p")) &&
    al_truthy(xaAirProperListP(tst)) &&
    (xaListLen(tst) === 2n) &&
    symbolp(nth(1n, tst)) &&
    (!(nth(1n, tst) === null)) &&
    (!(al_eq(nth(1n, tst), true))))) {
    return cons(xaAirLCwNarrow(nth(1n, tst), "vec", env), env);
  } else if ((symbolp(tst) && (!(tst === null)) && (!(al_eq(tst, true))))) {
    const vk = (head(env).get(tst) ?? null);
    if (al_equal(vk, "plist")) {
      return cons(xaAirLCwNarrow(tst, "ppair", env), xaAirLCwNarrow(tst, "nil", env));
    } else if (al_equal(vk, "list")) {
      return cons(xaAirLCwNarrow(tst, "pair", env), xaAirLCwNarrow(tst, "nil", env));
    } else if (al_truthy(xaAirLCwOptP(vk))) {
      return cons(xaAirLCwNarrow(tst, tail(vk), env), xaAirLCwNarrow(tst, "nil", env));
    } else {
      return cons(env, env);
    }
  } else if ((pairp(tst) &&
    pairp(tail(tst)) &&
    (tail(tail(tst)) === null) &&
    symbolp(nth(1n, tst)) &&
    (!(nth(1n, tst) === null)) &&
    (!(al_eq(nth(1n, tst), true))))) {
    const bn = xaAirLCwBiHead(head(tst), env, ctx);
    const k = ((bn === null) ? null : xaAirLPredKind(bn));
    if ((k === null)) {
      return cons(env, env);
    } else {
      return cons(xaAirLCwNarrow(nth(1n, tst), k, env), env);
    }
  } else {
    return cons(env, env);
  }
}

/** Then-scope of an `and` of tests: each atomic conjunct narrows the scope seen by the rest. */
export function xaAirLCwRefineAnd(conj: unknown, env: unknown, ctx: unknown): unknown {
  if ((!pairp(conj))) {
    return env;
  } else {
    return xaAirLCwRefineAnd(tail(conj), head(xaAirLCwRefineAtom(head(conj), env, ctx)), ctx);
  }
}

/** Branch scopes of a test: an atomic test, its builtin `null`/`not` negation (scopes swapped), or an `and` form. */
export function xaAirLCwRefine(tst: unknown, env: unknown, ctx: unknown): unknown {
  const bn = ((pairp(tst) && al_truthy(xaAirProperListP(tst))) ? xaAirLCwBiHead(head(tst), env, ctx) : null);
  if (((al_equal(bn, "null") || al_equal(bn, "not")) &&
    pairp(tail(tst)) &&
    (tail(tail(tst)) === null))) {
    const r = xaAirLCwRefineAtom(nth(1n, tst), env, ctx);
    return cons(tail(r), head(r));
  } else if (al_equal(bn, "and")) {
    return cons(xaAirLCwRefineAnd(tail(tst), env, ctx), env);
  } else {
    return xaAirLCwRefineAtom(tst, env, ctx);
  }
}

/** Pair each `and` operand with its scope (narrowed by the atomic tests before it), in reverse order. */
export function xaAirLCwAndScopes(args: unknown, env: unknown, ctx: unknown, acc: unknown): unknown {
  if ((!pairp(args))) {
    return acc;
  } else {
    return xaAirLCwAndScopes(tail(args), head(xaAirLCwRefineAtom(head(args), env, ctx)), ctx, cons(cons(head(args), env), acc));
  }
}

/** Prepend frames for reversed `(expr . scope)` pairs, popping every value but the last. */
export function xaAirLCwPushScopedRev(rpairs: unknown, ks: unknown, lastP: unknown): unknown {
  if ((rpairs === null)) {
    return ks;
  } else {
    return xaAirLCwPushScopedRev(tail(rpairs), (
      al_truthy(lastP)
        ? cons([sym("ev"), head(head(rpairs)), tail(head(rpairs))], ks)
        : cons([sym("ev"), head(head(rpairs)), tail(head(rpairs))], cons([sym("pop")], ks))
    ), null);
  }
}

/** Prepend frames for reversed `or` operands, projecting each non-final result to its non-nil slot-0 kind. */
export function xaAirLCwPushOrRev(rargs: unknown, env: unknown, ks: unknown, lastP: unknown): unknown {
  if ((rargs === null)) {
    return ks;
  } else {
    return xaAirLCwPushOrRev(tail(rargs), env, cons([sym("ev"), head(rargs), env], (al_truthy(lastP) ? ks : cons([sym("one-nonnil")], ks))), null);
  }
}

/** True when some `cond` clause always matches (an unshadowed `t`/`else`/`otherwise` test, or a literal test with a body). */
export function xaAirLCwCondHasDef(cls: unknown, env: unknown, fnSigs: unknown): unknown {
  if ((cls === null)) {
    return null;
  } else if ((pairp(head(cls)) &&
    al_truthy((() => {
      const tst = head(head(cls));
      return al_or(
        xaAirLCwCondDefaultP(tst, head(env), fnSigs),
        () => (pairp(tail(head(cls))) && (numberp(tst) || stringp(tst)))
      );
    })()))) {
    return true;
  } else {
    return xaAirLCwCondHasDef(tail(cls), env, fnSigs);
  }
}

/**
 * Prepend the frames of reversed `cond` clauses: a default yields its body (or `t`), a 1-element clause its test value,
 * any other clause its body (in the test's then-scope) after the popped test. Malformed clauses yield `'none`.
 */
export function xaAirLCwPushCondRev(rcls: unknown, env: unknown, ctx: unknown, ks: unknown): unknown {
  if ((rcls === null)) {
    return ks;
  } else {
    const cl = head(rcls);
    const fnSigs = al_vec_ref(ctx, 1n);
    return xaAirLCwPushCondRev(tail(rcls), env, ctx, (
      (!(pairp(cl) && al_truthy(xaAirProperListP(cl))))
        ? cons([sym("push"), sym("none")], ks)
        : (() => {
          const tst = head(cl);
          const body = tail(cl);
          const dflt = al_or(
            xaAirLCwCondDefaultP(tst, head(env), fnSigs),
            () => (al_bool((!(body === null))) && (numberp(tst) || stringp(tst)))
          );
          if ((al_truthy(dflt) && (body === null))) {
            return cons([sym("push"), "symbol"], ks);
          } else if (al_truthy(dflt)) {
            return xaAirLCwPushSeq(body, env, ks);
          } else if ((body === null)) {
            return cons([sym("ev"), tst, env], cons([sym("one")], ks));
          } else {
            return cons(
              [sym("ev"), tst, env],
              cons([sym("pop")], xaAirLCwPushSeq(body, head(xaAirLCwRefine(tst, env, ctx)), ks))
            );
          }
        })()
    ));
  }
}

/** Prepend the frames of reversed `case` clauses (keys are literal data; empty bodies yield `nil`). */
export function xaAirLCwPushCaseRev(rcls: unknown, env: unknown, ks: unknown): unknown {
  if ((rcls === null)) {
    return ks;
  } else {
    const cl = head(rcls);
    return xaAirLCwPushCaseRev(tail(rcls), env, (
      (!(pairp(cl) && al_truthy(xaAirProperListP(cl))))
        ? cons([sym("push"), sym("none")], ks)
        : xaAirLCwPushSeq(tail(cl), env, ks)
    ));
  }
}

/** True when some `case` clause is a `t`/`else` default. */
export function xaAirLCwCaseHasDef(cls: unknown): unknown {
  if ((cls === null)) {
    return null;
  } else if ((pairp(head(cls)) && al_truthy(xaAirLIsCaseDefaultP(head(head(cls)))))) {
    return true;
  } else {
    return xaAirLCwCaseHasDef(tail(cls));
  }
}

/** Collect `(name rhs)` pairs of a `let` binding list via `xa-air-l-let-bind-name`, or `'bad` for a malformed binding. */
export function xaAirLCwLetPairs(bs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return reverse(acc);
  } else if ((!pairp(bs))) {
    return sym("bad");
  } else {
    const b0 = xaAirLLetBindName(head(bs));
    if ((b0 === null)) {
      return sym("bad");
    } else {
      return xaAirLCwLetPairs(tail(bs), cons(b0, acc));
    }
  }
}

/** Project the names (`which` = 0) or right-hand sides (`which` = 1) of `(name rhs)` binding pairs. */
export function xaAirLCwPairCol(ps: unknown, which: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaAirLCwPairCol(tail(ps), which, cons(nth(which, head(ps)), acc));
  }
}

/** Evaluate the next `let*` binding's right-hand side (bound by a `lets` frame), or queue the body once all are bound. */
export function xaAirLCwLetsStep(bs: unknown, body: unknown, env: unknown, ks: unknown, vs: unknown, ctx: unknown): unknown {
  if ((bs === null)) {
    return xaAirLCwRun(xaAirLCwPushSeq(body, env, ks), vs, ctx);
  } else {
    const b0 = (pairp(bs) ? xaAirLLetBindName(head(bs)) : null);
    if ((b0 === null)) {
      return xaAirLCwRun(ks, cons(sym("none"), vs), ctx);
    } else {
      return xaAirLCwEv(nth(1n, b0), env, cons([sym("lets"), head(b0), tail(bs), body, env], ks), vs, ctx);
    }
  }
}

/**
 * Queue the next `->>` step as a call whose last argument is the threaded value already on the kind stack, resolving
 * the step head like `xa-air-l-eval-thread-step`.
 */
export function xaAirLCwThread(steps: unknown, env: unknown, ks: unknown, vs: unknown, ctx: unknown): unknown {
  if ((steps === null)) {
    return xaAirLCwRun(ks, vs, ctx);
  } else {
    const step = head(steps);
    if ((pairp(step) && (!al_truthy(xaAirProperListP(step))))) {
      return xaAirLCwRun(ks, cons(sym("none"), xaAirLCwDrop(vs, 1n)), ctx);
    } else {
      const hd = (pairp(step) ? head(step) : step);
      const eargs = (pairp(step) ? tail(step) : null);
      const argc = al_wrap((xaListLen(eargs) + 1n));
      const k1 = cons([sym("thread"), tail(steps), env], ks);
      if (((hd === null) || (!symbolp(hd)))) {
        return xaAirLCwRun(xaAirLCwPushArgs(cons(hd, eargs), env, cons([sym("popn"), al_wrap((argc + 1n)), sym("none")], k1)), vs, ctx);
      } else {
        const hn = symbolToString(hd);
        if (head(env).has(hd)) {
          return xaAirLCwRun(xaAirLCwPushArgs(eargs, env, cons([sym("popn"), argc, sym("none")], k1)), vs, ctx);
        } else if (al_truthy(xaBiAliasP(hn))) {
          return xaAirLCwRun(xaAirLCwPushArgs(eargs, env, cons([sym("bit"), xaBiName(hn), argc], k1)), vs, ctx);
        } else if (al_truthy(xaSbHasP(hn, al_vec_ref(ctx, 1n)))) {
          if ((argc === nth(0n, xaSbGetVal(hn, al_vec_ref(ctx, 1n))))) {
            return xaAirLCwRun(xaAirLCwPushArgs(eargs, env, cons([sym("callt"), hn, argc], k1)), vs, ctx);
          } else {
            return xaAirLCwRun(xaAirLCwPushArgs(eargs, env, cons([sym("popn"), argc, sym("none")], k1)), vs, xaAirLCwEscape(hn, ctx));
          }
        } else {
          return xaAirLCwRun(xaAirLCwPushArgs(eargs, env, cons([sym("bit"), hn, argc], k1)), vs, ctx);
        }
      }
    }
  }
}

/**
 * Queue a call whose head symbol resolves like `xa-air-l-plan-call-opts`: `__xa_b_` alias, lexical closure, user
 * function (a direct call site, or an escape on an arity mismatch), then builtin.
 */
export function xaAirLCwEvCall(hd: unknown, args: unknown, argc: unknown, env: unknown, ks: unknown, vs: unknown, ctx: unknown): unknown {
  if (head(env).has(hd)) {
    return xaAirLCwRun(xaAirLCwPushArgs(args, env, cons([sym("popn"), argc, sym("none")], ks)), vs, ctx);
  } else {
    const hn = symbolToString(hd);
    const c0 = ((al_len(hn) > 0n) ? al_at(hn, 0n) : 0n);
    const isAl = ((c0 === 95n) ? xaBiAliasP(hn) : null);
    if (((al_eq(hd, sym("vec")) || (al_truthy(isAl) && al_eq(hd, sym("__xa_b_vec")))) &&
      (al_truthy(isAl) || (!(al_truthy(xaSbHasP(hn, al_vec_ref(ctx, 1n)))))) &&
      (!(xaAirLCwVecLitKind(args, argc) === null)))) {
      return xaAirLCwRun(xaAirLCwPushArgs(args, env, cons([sym("popn"), argc, xaAirLCwVecLitKind(args, argc)], ks)), vs, ctx);
    } else if (al_truthy(isAl)) {
      return xaAirLCwRun(xaAirLCwPushArgs(args, env, cons(xaRecCwBiFrame(xaBiName(hn), args, argc), ks)), vs, ctx);
    } else {
      const sig = xaSbGetVal(hn, al_vec_ref(ctx, 1n));
      if ((sig === null)) {
        return xaAirLCwRun(xaAirLCwPushArgs(args, env, cons(xaRecCwBiFrame(hn, args, argc), ks)), vs, ctx);
      } else if ((argc === nth(0n, sig))) {
        return xaAirLCwRun(xaAirLCwPushArgs(args, env, cons([sym("call"), hn, argc, sig], ks)), vs, ctx);
      } else {
        return xaAirLCwRun(xaAirLCwPushArgs(args, env, cons([sym("popn"), argc, sym("none")], ks)), vs, xaAirLCwEscape(hn, ctx));
      }
    }
  }
}

/** True when leading byte `c0` can begin a special form dispatched by `xa-air-l-cw-ev-list`. */
export function xaAirLCwSpecialC0P(c0: unknown): unknown {
  return (
    al_bool((c0 === 45n)) ||
    (
      al_bool((c0 >= 95n)) &&
      (al_bool((c0 <= 119n)) && al_bool((((26174589n >> (al_wrap((c0 - 95n)) & 63n)) & 1n) === 1n)))
    )
  );
}

/** Element count of a proper list, or -1 for an improper one (xa-air-proper-list-p and xa-list-len in one pass). */
export function xaAirLCwPlen(xs: unknown, n: bigint): bigint {
  if ((xs === null)) {
    return n;
  } else if (pairp(xs)) {
    return xaAirLCwPlen(tail(xs), al_wrap((n + 1n)));
  } else {
    return -1n;
  }
}

/**
 * Dispatch a list form, mirroring the special forms of `xa-air-l-eval-call` (anything malformed yields `'none`, since
 * lowering rejects it anyway). `e` is a pair, so it is a proper list exactly when its argument list is.
 */
export function xaAirLCwEvList(e: unknown, env: unknown, ks: unknown, vs: unknown, ctx: unknown): unknown {
  return xaAirLCwEvForm(e, xaAirLCwPlen(tail(e), 0n), env, ks, vs, ctx);
}

/** xa-air-l-cw-ev-list for a form with argument count `argc` (-1 for an improper list). */
export function xaAirLCwEvForm(e: unknown, argc: unknown, env: unknown, ks: unknown, vs: unknown, ctx: unknown): unknown {
  if ((argc < 0n)) {
    return xaAirLCwRun(ks, cons(sym("none"), vs), ctx);
  } else {
    const hd = head(e);
    const args = tail(e);
    if ((!symbolp(hd))) {
      return xaAirLCwRun(xaAirLCwPushArgs(e, env, cons([sym("popn"), al_wrap((argc + 1n)), sym("none")], ks)), vs, ctx);
    } else if (al_eq(hd, sym("if"))) {
      if (((argc < 2n) || (argc > 3n))) {
        return xaAirLCwRun(ks, cons(sym("none"), vs), ctx);
      } else {
        const rf = xaAirLCwRefine(nth(0n, args), env, ctx);
        return xaAirLCwEv(nth(0n, args), env, cons(
          [sym("pop")],
          cons(
            [sym("ev"), nth(1n, args), head(rf)],
            cons(
              ((argc === 3n) ? [sym("ev"), nth(2n, args), tail(rf)] : [sym("push"), "nil"]),
              cons([sym("join"), 2n], ks)
            )
          )
        ), vs, ctx);
      }
    } else if (al_eq(hd, sym("let"))) {
      const sp = (pairp(args) ? xaAirLCwLetSplit(head(args), null, null) : sym("bad"));
      if (al_eq(sp, sym("bad"))) {
        return xaAirLCwRun(ks, cons(sym("none"), vs), ctx);
      } else {
        return xaAirLCwRun(xaAirLCwPushArgs(tail(sp), env, cons([sym("letb"), head(sp), tail(args), env], ks)), vs, ctx);
      }
    } else if (al_eq(hd, sym("let*"))) {
      if ((pairp(args) && al_truthy(xaAirProperListP(head(args))))) {
        return xaAirLCwLetsStep(head(args), tail(args), env, ks, vs, ctx);
      } else {
        return xaAirLCwRun(ks, cons(sym("none"), vs), ctx);
      }
    } else if (al_eq(hd, sym("cond"))) {
      const hasdef = xaAirLCwCondHasDef(args, env, al_vec_ref(ctx, 1n));
      const tail_2 = (
        al_truthy(hasdef)
          ? cons([sym("join"), argc], ks)
          : cons([sym("push"), "nil"], cons([sym("join"), al_wrap((argc + 1n))], ks))
      );
      return xaAirLCwRun(xaAirLCwPushCondRev(reverse(args), env, ctx, tail_2), vs, ctx);
    } else if (al_eq(hd, sym("quote"))) {
      return xaAirLCwRun(ks, cons(((argc === 1n) ? xaAirLCwDatumKind(head(args)) : sym("none")), vs), ctx);
    } else if (al_eq(hd, sym("and"))) {
      if ((args === null)) {
        return xaAirLCwRun(ks, cons("symbol", vs), ctx);
      } else if ((tail(args) === null)) {
        return xaAirLCwEv(head(args), env, ks, vs, ctx);
      } else {
        return xaAirLCwRun(xaAirLCwPushScopedRev(xaAirLCwAndScopes(args, env, ctx, null), cons([sym("push"), "nil"], cons([sym("join"), 2n], ks)), true), vs, ctx);
      }
    } else if (al_eq(hd, sym("or"))) {
      if ((args === null)) {
        return xaAirLCwRun(ks, cons("nil", vs), ctx);
      } else {
        return xaAirLCwRun(xaAirLCwPushOrRev(reverse(args), env, cons([sym("join"), argc], ks), true), vs, ctx);
      }
    } else if ((al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena")))) {
      return xaAirLCwRun(xaAirLCwPushSeq(args, env, ks), vs, ctx);
    } else if (al_eq(hd, sym("case"))) {
      if ((argc < 1n)) {
        return xaAirLCwRun(ks, cons(sym("none"), vs), ctx);
      } else {
        const cls = tail(args);
        const ncl = xaListLen(cls);
        const tail_2 = (
          al_truthy(xaAirLCwCaseHasDef(cls))
            ? cons([sym("join"), ncl], ks)
            : cons([sym("push"), "nil"], cons([sym("join"), al_wrap((ncl + 1n))], ks))
        );
        return xaAirLCwEv(head(args), env, cons([sym("pop")], xaAirLCwPushCaseRev(reverse(cls), env, tail_2)), vs, ctx);
      }
    } else if (al_eq(hd, sym("__xa_vec_lit"))) {
      const k = (
        ((argc >= 1n) &&
          numberp(head(args)) &&
          (!f64p(head(args))) &&
          al_truthy(xaAirLFixnumFits(head(args))))
          ? [sym("r"), head(args), head(args), argc]
          : [sym("s"), sym("tup"), argc]
      );
      return xaAirLCwRun(ks, cons(k, vs), ctx);
    } else if (al_eq(hd, sym("__xa_uniq"))) {
      if ((argc >= 2n)) {
        return xaAirLCwEv(nth(1n, args), env, ks, vs, ctx);
      } else {
        return xaAirLCwRun(ks, cons(sym("none"), vs), ctx);
      }
    } else if (al_eq(hd, sym("lambda"))) {
      if (((argc < 2n) || (!al_truthy(xaAirProperListP(head(args)))))) {
        return xaAirLCwRun(ks, cons(sym("none"), vs), ctx);
      } else {
        const lsq = xaAirLScanSetqNames(tail(args));
        const lvm = ((lsq === null) ? head(env) : xaAirLCwForget(mapKeys(lsq), head(env)));
        const br = xaAirLCwBindUnknown(head(args), cons(lvm, lsq), ctx);
        return xaAirLCwRun(xaAirLCwPushSeq(tail(args), head(br), cons([sym("popn"), 1n, "closure"], ks)), vs, tail(br));
      }
    } else if (al_eq(hd, sym("values"))) {
      return xaAirLCwRun(xaAirLCwPushArgs(args, env, cons([sym("values"), argc], ks)), vs, ctx);
    } else if ((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind")))) {
      if (((argc < 2n) || (!al_truthy(xaAirProperListP(head(args)))))) {
        return xaAirLCwRun(ks, cons(sym("none"), vs), ctx);
      } else {
        return xaAirLCwEv(nth(1n, args), env, cons([sym("mvbind"), head(args), tail(tail(args)), env], ks), vs, ctx);
      }
    } else if (al_eq(hd, sym("->>"))) {
      if ((argc < 1n)) {
        return xaAirLCwRun(ks, cons(sym("none"), vs), ctx);
      } else {
        return xaAirLCwEv(head(args), env, cons([sym("thread"), tail(args), env], ks), vs, ctx);
      }
    } else if (al_eq(hd, sym("__xa_setq"))) {
      if ((argc === 2n)) {
        return xaAirLCwEv(nth(1n, args), env, cons([sym("popn"), 1n, sym("none")], ks), vs, ctx);
      } else {
        return xaAirLCwRun(ks, cons(sym("none"), vs), ctx);
      }
    } else if ((al_eq(hd, sym("__xa_raw_f64_struct")) || al_eq(hd, sym("__xa_raw_i64_struct")))) {
      if ((argc < 1n)) {
        return xaAirLCwRun(ks, cons(sym("none"), vs), ctx);
      } else {
        return xaAirLCwRun(xaAirLCwPushArgs(tail(args), env, cons(
          [
            sym("popn"),
            al_wrap((argc - 1n)),
            xaAirLCwRawCtorKind(al_eq(hd, sym("__xa_raw_f64_struct")), args, argc)
          ],
          ks
        )), vs, ctx);
      }
    } else if (al_eq(hd, sym("__xa_raw_f64_ref"))) {
      if ((argc === 2n)) {
        return xaAirLCwRun(xaAirLCwPushArgs(args, env, cons([sym("rawref"), nth(1n, args)], ks)), vs, ctx);
      } else {
        return xaAirLCwRun(ks, cons(sym("none"), vs), ctx);
      }
    } else if ((al_eq(hd, sym("__xa_while")) ||
      al_eq(hd, sym("__xa_raw_i64_ref")) ||
      al_eq(hd, sym("__xa_plain_vec_p")) ||
      al_eq(hd, sym("__xa_raw_f64_struct_p")) ||
      al_eq(hd, sym("__xa_raw_i64_struct_p")) ||
      al_eq(hd, sym("__xa_lam_ret")))) {
      return xaAirLCwRun(xaAirLCwPushArgs(args, env, cons([sym("popn"), argc, sym("none")], ks)), vs, ctx);
    } else if (al_eq(hd, sym("catch-return"))) {
      return xaAirLCwRun(xaAirLCwPushSeq(args, env, cons([sym("popn"), 1n, sym("none")], ks)), vs, ctx);
    } else if (al_eq(hd, sym("return-val"))) {
      return xaAirLCwRun(xaAirLCwPushArgs(args, env, cons([sym("popn"), argc, sym("bot")], ks)), vs, ctx);
    } else if ((al_eq(hd, sym("def")) ||
      al_eq(hd, sym("def-")) ||
      al_eq(hd, sym("defun")) ||
      al_eq(hd, sym("defun-local")) ||
      al_eq(hd, sym("export")))) {
      return xaAirLCwRun(ks, cons(sym("none"), vs), ctx);
    } else {
      return xaAirLCwEvCall(hd, args, argc, env, ks, vs, ctx);
    }
  }
}

/** Evaluate one AST expression of the closed-world walk: push its kind, or the frames computing it, and resume. */
export function xaAirLCwEv(e: unknown, env: unknown, ks: unknown, vs: unknown, ctx: unknown): unknown {
  if ((e === null)) {
    return xaAirLCwRun(ks, cons("nil", vs), ctx);
  } else if (symbolp(e)) {
    const vk = (head(env).get(e) ?? null);
    if ((!(vk === null))) {
      return xaAirLCwRun(ks, cons(vk, vs), ctx);
    } else {
      const r = xaAirLCwSymKind(e, env, ctx);
      return xaAirLCwRun(ks, cons(head(r), vs), tail(r));
    }
  } else if (pairp(e)) {
    return xaAirLCwEvList(e, env, ks, vs, ctx);
  } else {
    return xaAirLCwRun(ks, cons(xaAirLCwDatumKind(e), vs), ctx);
  }
}

/** Elementwise AND of a candidate's guard proofs with whether each argument kind satisfies its parameter's guard. */
export function xaAirLCwAndProofs(pg: unknown, kinds: unknown, old: unknown, acc: unknown): unknown {
  if ((pg === null)) {
    return reverse(acc);
  } else {
    const ok = (
      pairp(old)
        ? (
          al_truthy(head(old))
            ? (
              (head(pg) === null)
                ? true
                : xaAirLCwSatP((pairp(kinds) ? xaAirLCwK1(head(kinds)) : sym("none")), head(pg))
            )
            : null
        )
        : null
    );
    return xaAirLCwAndProofs(tail(pg), (pairp(kinds) ? tail(kinds) : null), (pairp(old) ? tail(old) : null), cons((al_truthy(ok) ? true : null), acc));
  }
}

/**
 * Record one direct call of `nm` (argument kinds `kinds`, in order) against its hypotheses and, escaped or not, its
 * guard proofs, marking a candidate called (slot 12). While logging in `xa-air-l-cw-fix`, only appends the log event.
 */
export function xaAirLCwRecord(nm: unknown, kinds: unknown, ctx0: unknown): unknown {
  const lg = al_vec_ref(ctx0, 7n);
  if ((!(lg === null))) {
    if ((al_truthy(xaSbHasP(nm, al_vec_ref(ctx0, 0n))) || al_truthy(xaCwhEligP(nm, ctx0)))) {
      return xaAirLCwCtxSet(ctx0, 7n, cons(sym("log"), cons(cons(sym("rec"), cons(nm, kinds)), tail(lg))));
    } else {
      return ctx0;
    }
  } else {
    const ctx1 = xaCwhNote(nm, kinds, ctx0);
    const cs = al_vec_ref(ctx1, 12n);
    const candP = xaSbHasP(nm, al_vec_ref(ctx1, 0n));
    const ctx = (
      ((!al_truthy(candP)) || al_truthy(xaSbHasP(nm, cs)))
        ? ctx1
        : xaAirLCwCtxSet(ctx1, 12n, xaSbPut(nm, true, cs))
    );
    const pg = xaSbGetVal(nm, al_vec_ref(ctx, 0n));
    if ((!(pg === null))) {
      const old = xaSbGetVal(nm, al_vec_ref(ctx, 2n));
      const np = xaAirLCwAndProofs(pg, kinds, old, null);
      if (al_equal(np, old)) {
        return ctx;
      } else {
        return xaAirLCwCtxSet(ctx, 2n, xaSbPut(nm, np, al_vec_ref(ctx, 2n)));
      }
    } else {
      return ctx;
    }
  }
}

/** Single-value views of a kind list (builtin arguments). */
export function xaAirLCwK1All(ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    return xaAirLCwK1All(tail(ks), cons(xaAirLCwK1(head(ks)), acc));
  }
}

/**
 * True for the builtins whose xa-air-l-cw-bi-kind result reads their argument kinds (`vec-set`, `put`, `at`) or count
 * (`list`, `vec`); every other builtin's result kind depends on its name alone.
 */
export function xaAirLCwBiDepP(bn: unknown): unknown {
  return (
    al_equal(bn, "put") ||
    (
      al_equal(bn, "at") ||
      (
        al_equal(bn, "list") ||
        (
          al_equal(bn, "vec") ||
          (al_equal(bn, "vec-set") || (al_equal(bn, "cons") || al_equal(bn, "cdr")))
        )
      )
    )
  );
}

/**
 * Result kind of a builtin outside xa-air-l-cw-bi-dep-p through the context's per-module memo (result kinds are never
 * nil, so a nil read is a miss). Returns `(kind . ctx)`.
 */
export function xaAirLCwBiMemo(bn: unknown, ctx: unknown): unknown {
  const hit = xaSbGetVal(bn, al_vec_ref(ctx, 8n));
  if ((!(hit === null))) {
    return cons(hit, ctx);
  } else {
    const k = xaAirLCwBiKind(bn, 0n, null);
    return cons(k, xaAirLCwCtxSet(ctx, 8n, xaSbPut(bn, k, al_vec_ref(ctx, 8n))));
  }
}

/**
 * Frame interpreter of the closed-world walk over the continuation stack `ks` and kind stack `vs`, returning the final
 * `(vs . ctx)`; `ctx` is the closed-world context of xa-air-l-cw-ctx-set.
 */
export function xaAirLCwRun(ks: unknown, vs: unknown, ctx: unknown): unknown {
  if ((ks === null)) {
    return cons(vs, ctx);
  } else {
    const fr = head(ks);
    const rem = tail(ks);
    const tag = head(fr);
    if (al_eq(tag, sym("ev"))) {
      const d = tail(fr);
      return xaAirLCwEv(head(d), head(tail(d)), rem, vs, ctx);
    } else if (al_eq(tag, sym("evs"))) {
      const d = tail(fr);
      const xs = head(d);
      const env = tail(d);
      return xaAirLCwEv(head(xs), env, (pairp(tail(xs)) ? cons(cons(sym("evs"), cons(tail(xs), env)), rem) : rem), vs, ctx);
    } else if (al_eq(tag, sym("pop"))) {
      return xaAirLCwRun(rem, tail(vs), ctx);
    } else if (al_eq(tag, sym("push"))) {
      return xaAirLCwRun(rem, cons(head(tail(fr)), vs), ctx);
    } else if (al_eq(tag, sym("one"))) {
      return xaAirLCwRun(rem, cons(xaAirLCwK1(head(vs)), tail(vs)), ctx);
    } else if (al_eq(tag, sym("one-nonnil"))) {
      return xaAirLCwRun(rem, cons(xaAirLCwNonnil(head(vs)), tail(vs)), ctx);
    } else if (al_eq(tag, sym("popn"))) {
      const d = tail(fr);
      return xaAirLCwRun(rem, cons(head(tail(d)), xaAirLCwDrop(vs, head(d))), ctx);
    } else if (al_eq(tag, sym("join"))) {
      const pr = xaAirLCwPopJoin(vs, head(tail(fr)), sym("bot"));
      return xaAirLCwRun(rem, cons(head(pr), tail(pr)), ctx);
    } else if (al_eq(tag, sym("bi"))) {
      const d = tail(fr);
      const bn = head(d);
      const n = head(tail(d));
      if (al_truthy(xaAirLCwBiDepP(bn))) {
        const pr = xaAirLCwTake(vs, n, null);
        return xaAirLCwRun(rem, cons(xaAirLCwBiKind(bn, n, xaAirLCwK1All(head(pr), null)), tail(pr)), ctx);
      } else {
        const mk = xaAirLCwBiMemo(bn, ctx);
        return xaAirLCwRun(rem, cons(head(mk), xaAirLCwDrop(vs, n)), tail(mk));
      }
    } else if (al_eq(tag, sym("bit"))) {
      if (al_truthy(xaAirLCwBiDepP(nth(1n, fr)))) {
        const pr = xaAirLCwTake(vs, al_wrap((nth(2n, fr) - 1n)), null);
        const prev = (pairp(tail(pr)) ? head(tail(pr)) : sym("none"));
        return xaAirLCwRun(rem, cons(
          xaAirLCwBiKind(nth(1n, fr), nth(2n, fr), xaAirLCwK1All(xaAppendFast(head(pr), [prev]), null)),
          xaAirLCwDrop(tail(pr), 1n)
        ), ctx);
      } else {
        const mk = xaAirLCwBiMemo(nth(1n, fr), ctx);
        return xaAirLCwRun(rem, cons(head(mk), xaAirLCwDrop(vs, nth(2n, fr))), tail(mk));
      }
    } else if (al_eq(tag, sym("call"))) {
      const d = tail(fr);
      const nm = head(d);
      const pr = xaAirLCwTake(vs, head(tail(d)), null);
      const rk = xaSbGetVal(nm, al_vec_ref(ctx, 4n));
      return xaAirLCwRun(rem, cons(xaAirLCwRetKindRk(head(tail(tail(d))), rk), tail(pr)), xaAirLCwNoteCallRk(nm, al_bool((!(rk === null))), xaAirLCwRecord(nm, head(pr), ctx)));
    } else if (al_eq(tag, sym("callt"))) {
      const pr = xaAirLCwTake(vs, al_wrap((nth(2n, fr) - 1n)), null);
      const prev = (pairp(tail(pr)) ? head(tail(pr)) : sym("none"));
      return xaAirLCwRun(rem, cons(xaAirLCwRetKind(nth(1n, fr), ctx), xaAirLCwDrop(tail(pr), 1n)), xaAirLCwNoteCall(nth(1n, fr), xaAirLCwRecord(nth(1n, fr), xaAppendFast(head(pr), [prev]), ctx)));
    } else if (al_eq(tag, sym("values"))) {
      const pr = xaAirLCwTake(vs, nth(1n, fr), null);
      return xaAirLCwRun(rem, cons(cons(sym("mv"), xaAirLCwK1All(head(pr), null)), tail(pr)), ctx);
    } else if (al_eq(tag, sym("rawref"))) {
      const obj = xaAirLCwK1(nth(1n, vs));
      const idx = nth(1n, fr);
      return xaAirLCwRun(rem, cons(
        (al_eq(obj, sym("bot")) ? sym("bot") : ((!(numberp(idx) && (!f64p(idx)) && al_truthy(xaAirLFixnumFits(idx)) && (idx >= 1n))) ? sym("none") : ((al_equal(obj, "raw-f64-struct") ||
          (al_truthy(xaAirLCwStP(obj)) && al_equal(xaAirLCwStBase(obj), "raw-f64-struct"))) ? "f64" : sym("none")))),
        xaAirLCwDrop(vs, 2n)
      ), ctx);
    } else if (al_eq(tag, sym("letb"))) {
      const names = nth(1n, fr);
      const pr = xaAirLCwTake(vs, xaListLen(names), null);
      const br = xaAirLCwBindAll(names, head(pr), nth(3n, fr), ctx);
      return xaAirLCwRun(xaAirLCwPushSeq(nth(2n, fr), head(br), rem), tail(pr), tail(br));
    } else if (al_eq(tag, sym("lets"))) {
      const br = xaAirLCwBind(nth(1n, fr), head(vs), nth(4n, fr), ctx);
      return xaAirLCwLetsStep(nth(2n, fr), nth(3n, fr), head(br), rem, tail(vs), tail(br));
    } else if (al_eq(tag, sym("mvbind"))) {
      const br = xaAirLCwBindMv(nth(1n, fr), head(vs), nth(3n, fr), ctx);
      return xaAirLCwRun(xaAirLCwPushSeq(nth(2n, fr), head(br), rem), tail(vs), tail(br));
    } else if (al_eq(tag, sym("thread"))) {
      return xaAirLCwThread(nth(1n, fr), nth(2n, fr), rem, vs, ctx);
    } else if ((al_eq(tag, sym("rput")) ||
      al_eq(tag, sym("rget")) ||
      al_eq(tag, sym("rlit")) ||
      al_eq(tag, sym("vop")))) {
      const r = xaRecCwStep(fr, vs, ctx);
      return xaAirLCwRun(rem, head(r), tail(r));
    } else {
      return xaAirLCwRun(rem, vs, ctx);
    }
  }
}

/** Map each parameter's interned symbol to its runtime guard kind (unknown when unguarded or reassigned by `__xa_setq`). */
/** @unique vm: !map, -> !map */
export function xaAirLCwParamEnv(rnames: unknown, pguards: unknown, sq: unknown, vm: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((!pairp(rnames))) {
    return vm;
  } else {
    const nm = head(rnames);
    const g = (pairp(pguards) ? head(pguards) : null);
    const k = (((g === null) || ((!(sq === null)) && al_truthy(xaSbHasP(nm, sq)))) ? sym("none") : g);
    return xaAirLCwParamEnv(tail(rnames), (pairp(pguards) ? tail(pguards) : null), sq, (al_truthy(xaBiAliasP(nm)) ? vm : mapPut(vm, stringToSymbol(nm), k)));
  }
}

/** Mark candidates shadowed by a definition's parameter names as escaped. */
export function xaAirLCwMarkNames(rnames: unknown, ctx: unknown): unknown {
  if ((!pairp(rnames))) {
    return ctx;
  } else {
    return xaAirLCwMarkNames(tail(rnames), (stringp(head(rnames)) ? xaAirLCwEscape(head(rnames), ctx) : ctx));
  }
}

/**
 * Walk one definition body with its parameters' guard kinds in scope, returning `(body-kind . ctx)`. `sq` is the
 * body's `__xa_setq` name set (xa-air-l-scan-setq-names), computed once so repeated fixpoint walks reuse it.
 */
export function xaAirLCwWalkDefSq(d: unknown, sq: unknown, ctx: unknown): unknown {
  const body = nth(4n, d);
  const rnames = nth(9n, d);
  const env = cons(xaAirLCwParamEnv(rnames, xaCwhGuards(nth(0n, d), xaAirLCwGuards(d), ctx), sq, new Map()), sq);
  const r = xaAirLCwRun(xaAirLCwPushSeq(body, env, null), null, xaAirLCwMarkNames(rnames, ctx));
  return cons((pairp(head(r)) ? head(head(r)) : sym("none")), tail(r));
}

/**
 * Record every definition's direct calls and escapes (the final pass, with converged return kinds); returns
 * `(ctx . body-kinds)` (a name defined twice gets the unknown kind). `sqs` lists each definition's setq name set.
 */
export function xaAirLCwScanDefs(defs: unknown, sqs: unknown, ctx: unknown, bks: unknown): unknown {
  if ((defs === null)) {
    return cons(ctx, bks);
  } else {
    const r = xaAirLCwWalkDefSq(head(defs), head(sqs), ctx);
    const nm = nth(0n, head(defs));
    return xaAirLCwScanDefs(tail(defs), tail(sqs), tail(r), ((!stringp(nm)) ? bks : (al_truthy(xaSbHasP(nm, bks)) ? xaSbPut(nm, sym("none"), bks) : xaSbPut(nm, head(r), bks))));
  }
}

/** The setq name set (xa-air-l-scan-setq-names) of every definition body, in definition order. */
export function xaAirLCwSetqSets(defs: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else {
    return xaAirLCwSetqSets(tail(defs), cons(xaAirLScanSetqNames(nth(4n, head(defs))), acc));
  }
}

/** Def records with optional field 12 (struct guard info, used only by this analysis) dropped. */
export function xaAirLCwStripDefs(defs: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else {
    return xaAirLCwStripDefs(tail(defs), cons(xaDwsDefKeep(head(defs), xaAirLCwFirstN(head(defs), 12n, null)), acc));
  }
}

/**
 * Definitions whose call results are inferred from their bodies: neither the entry function nor return-guarded.
 * Maps each such name to `(def . setq-set)` (`sqs` lists the setq sets of `defs`).
 * Inferred definitions: every unguarded single-value def (plus `"list"`-guarded defs for proper-list refinement).
 */
export function xaAirLCwInferDefs(defs: unknown, sqs: unknown, dm: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return cons(dm, reverse(acc));
  } else {
    const d = head(defs);
    const rg = nth(7n, d);
    const listRg = (pairp(rg) && (al_bool((tail(rg) === null)) && al_equal(head(rg), "list")));
    if (((!(nth(5n, d) === null)) ||
      (pairp(rg) && (!al_truthy(listRg))) ||
      (!(stringp(nth(0n, d)))) ||
      al_truthy(xaSbHasP(nth(0n, d), dm)))) {
      return xaAirLCwInferDefs(tail(defs), tail(sqs), dm, acc);
    } else {
      return xaAirLCwInferDefs(tail(defs), tail(sqs), xaSbPut(nth(0n, d), cons(d, head(sqs)), dm), cons(nth(0n, d), acc));
    }
  }
}

/** Seed every inferred definition's return kind to `'bot` (least fixpoint start). */
export function xaAirLCwBotKinds(names: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaAirLCwBotKinds(tail(names), xaSbPut(head(names), sym("bot"), acc));
  }
}

/**
 * Push the forms of a body sequence onto the tail-self worklist as `(form . tail-p)` items: the last proper element
 * with flag `tl`, every other element (an improper tail atom included) non-tail.
 */
export function xaAirLCwTselfSeq(forms: unknown, tl: unknown, stk: unknown): unknown {
  if ((forms === null)) {
    return stk;
  } else if ((!pairp(forms))) {
    return cons(cons(forms, null), stk);
  } else if ((tail(forms) === null)) {
    return cons(cons(head(forms), tl), stk);
  } else {
    return xaAirLCwTselfSeq(tail(forms), tl, cons(cons(head(forms), null), stk));
  }
}

/** Push every element of a (possibly improper) list onto the tail-self worklist as non-tail. */
export function xaAirLCwTselfAll(xs: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if ((!pairp(xs))) {
    return cons(cons(xs, null), stk);
  } else {
    return xaAirLCwTselfAll(tail(xs), cons(cons(head(xs), null), stk));
  }
}

/** Push the clauses of a `cond` (test non-tail, body tail `tl`; a test-only or malformed clause wholly non-tail). */
export function xaAirLCwTselfCond(cls: unknown, tl: unknown, stk: unknown): unknown {
  if ((!pairp(cls))) {
    return xaAirLCwTselfAll(cls, stk);
  } else {
    const cl = head(cls);
    return xaAirLCwTselfCond(tail(cls), tl, (
      (pairp(cl) && al_truthy(xaAirProperListP(cl)) && pairp(tail(cl)))
        ? cons(cons(head(cl), null), xaAirLCwTselfSeq(tail(cl), tl, stk))
        : cons(cons(cl, null), stk)
    ));
  }
}

/** Push the clauses of a `case` (literal keys skipped, body tail `tl`; a malformed clause wholly non-tail). */
export function xaAirLCwTselfCase(cls: unknown, tl: unknown, stk: unknown): unknown {
  if ((!pairp(cls))) {
    return xaAirLCwTselfAll(cls, stk);
  } else {
    const cl = head(cls);
    return xaAirLCwTselfCase(tail(cls), tl, (
      (pairp(cl) && al_truthy(xaAirProperListP(cl)))
        ? xaAirLCwTselfSeq(tail(cl), tl, stk)
        : cons(cons(cl, null), stk)
    ));
  }
}

/**
 * Worklist of xa-air-l-cw-tail-self-p over `(form . tail-p)` items; nil at the first use of `self` that is not the head
 * of a tail-position call.
 */
export function xaAirLCwTselfLoop(stk: unknown, self: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const it = head(stk);
    const e = head(it);
    const tl = tail(it);
    const rem = tail(stk);
    if (al_eq(e, self)) {
      return null;
    } else if ((!pairp(e))) {
      return xaAirLCwTselfLoop(rem, self);
    } else {
      const hd = head(e);
      const args = tail(e);
      const argc = xaAirLCwPlen(args, 0n);
      if ((argc < 0n)) {
        return xaAirLCwTselfLoop(xaAirLCwTselfAll(e, rem), self);
      } else if (al_eq(hd, self)) {
        if (al_truthy(tl)) {
          return xaAirLCwTselfLoop(xaAirLCwTselfAll(args, rem), self);
        } else {
          return null;
        }
      } else if (al_eq(hd, sym("quote"))) {
        return xaAirLCwTselfLoop(rem, self);
      } else if ((al_eq(hd, sym("if")) && ((argc === 2n) || (argc === 3n)))) {
        return xaAirLCwTselfLoop(cons(cons(head(args), null), xaAirLCwTselfSeqAll(tail(args), tl, rem)), self);
      } else if (al_eq(hd, sym("cond"))) {
        return xaAirLCwTselfLoop(xaAirLCwTselfCond(args, tl, rem), self);
      } else if ((al_eq(hd, sym("case")) && (argc >= 1n))) {
        return xaAirLCwTselfLoop(cons(cons(head(args), null), xaAirLCwTselfCase(tail(args), tl, rem)), self);
      } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("let*"))) && (argc >= 1n))) {
        return xaAirLCwTselfLoop(xaAirLCwTselfBinds(head(args), xaAirLCwTselfSeq(tail(args), tl, rem)), self);
      } else if (((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) && (argc >= 2n))) {
        return xaAirLCwTselfLoop(xaAirLCwTselfAll(head(args), cons(cons(nth(1n, args), null), xaAirLCwTselfSeq(tail(tail(args)), tl, rem))), self);
      } else if ((al_eq(hd, sym("progn")) ||
        al_eq(hd, sym("with-arena")) ||
        al_eq(hd, sym("and")) ||
        al_eq(hd, sym("or")))) {
        return xaAirLCwTselfLoop(xaAirLCwTselfSeq(args, tl, rem), self);
      } else {
        return xaAirLCwTselfLoop(xaAirLCwTselfAll(e, rem), self);
      }
    }
  }
}

/**
 * Push every element of each `let` binding (name, type and right-hand side alike) onto the tail-self worklist as
 * non-tail, so a binding is never mistaken for a form headed by its name.
 */
export function xaAirLCwTselfBinds(bs: unknown, stk: unknown): unknown {
  if ((!pairp(bs))) {
    if ((bs === null)) {
      return stk;
    } else {
      return cons(cons(bs, null), stk);
    }
  } else if (pairp(head(bs))) {
    return xaAirLCwTselfBinds(tail(bs), xaAirLCwTselfAll(head(bs), stk));
  } else {
    return xaAirLCwTselfBinds(tail(bs), cons(cons(head(bs), null), stk));
  }
}

/** Push every element of a list onto the tail-self worklist with flag `tl` (both `if` branches). */
export function xaAirLCwTselfSeqAll(xs: unknown, tl: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    return xaAirLCwTselfSeqAll(tail(xs), tl, cons(cons(head(xs), tl), stk));
  } else {
    return stk;
  }
}

/**
 * True when every occurrence of definition `nm`'s name in its body heads a call in tail position. The walk then joins
 * the definition's own kind into the body kind and nowhere else (no argument, binding or test sees it), so when the
 * new kind `nk` is single-valued (every joined kind then is: an `mv` operand keeps a join `mv` unless `'none` absorbs
 * it) the semilattice laws give `F(nk) = F(old) = nk`: a re-walk caused only by that change logs the same body kind
 * and events and changes nothing, so xa-air-l-cw-fix skips it.
 */
export function xaAirLCwTailSelfP(nm: unknown, body: unknown): unknown {
  return xaAirLCwTselfLoop(xaAirLCwTselfSeq(body, true, null), stringToSymbol(nm));
}

/** Copy of a name list without `nm`. */
export function xaAirLCwDropName(names: unknown, nm: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else if (al_equal(head(names), nm)) {
    return xaAirLCwDropName(tail(names), nm, acc);
  } else {
    return xaAirLCwDropName(tail(names), nm, cons(head(names), acc));
  }
}

/** Queue each caller in a caller set that is not already queued; returns `(queue . queued-set)`. */
export function xaAirLCwEnqueue(names: unknown, q: unknown, qs: unknown): unknown {
  if ((names === null)) {
    return cons(q, qs);
  } else if (al_truthy(xaSbHasP(head(names), qs))) {
    return xaAirLCwEnqueue(tail(names), q, qs);
  } else {
    return xaAirLCwEnqueue(tail(names), cons(head(names), q), xaSbPut(head(names), true, qs));
  }
}

/**
 * Worklist least fixpoint of the inferred return kinds: reverses backward-BFS incremental queues (non-empty `logs`) so
 * seeded callees converge before their callers, preserving the unique monotone least fixpoint.
 */
export function xaAirLCwFix(q: unknown, qs: unknown, dm: unknown, ctx: unknown, fuel: unknown, logs: unknown): unknown {
  return xaAirLCwFixLoop(((al_len(logs) > 0n) ? reverse(q) : q), qs, dm, ctx, fuel, logs);
}

/** Replays one walk's escape and call events (xa-air-l-cw-escape / xa-air-l-cw-record, in walk order) into `ctx`. */
export function xaAirLCwReplay(evs: unknown, ctx: unknown): unknown {
  if ((evs === null)) {
    return ctx;
  } else if (al_eq(head(head(evs)), sym("esc"))) {
    return xaAirLCwReplay(tail(evs), xaAirLCwEscape(tail(head(evs)), ctx));
  } else {
    return xaAirLCwReplay(tail(evs), xaAirLCwRecord(head(tail(head(evs))), tail(tail(head(evs))), ctx));
  }
}

/**
 * xa-air-l-cw-scan-defs reusing the fixpoint: when the worklist drains, the last walk of every inferred definition
 * already saw the final return kinds (any later change would have re-queued it), so its body kind and its escape and
 * call events equal those of a fresh walk, and replaying the events in definition order reproduces the scan. Other
 * definitions (entry, return-guarded, a repeated name) are walked as before.
 */
export function xaAirLCwScanLogged(defs: unknown, sqs: unknown, dm: unknown, logs: unknown, ctx: unknown, bks: unknown): unknown {
  if ((defs === null)) {
    return cons(ctx, bks);
  } else {
    const d = head(defs);
    const nm = nth(0n, d);
    const lg = (stringp(nm) ? xaSbGetVal(nm, logs) : null);
    const de = ((lg === null) ? null : xaSbGetVal(nm, dm));
    const r = (
      (pairp(de) && al_eq(head(de), d))
        ? cons(head(lg), xaAirLCwReplay(tail(lg), ctx))
        : xaAirLCwWalkDefSq(d, head(sqs), ctx)
    );
    return xaAirLCwScanLogged(tail(defs), tail(sqs), dm, logs, tail(r), ((!stringp(nm)) ? bks : (al_truthy(xaSbHasP(nm, bks)) ? xaSbPut(nm, sym("none"), bks) : xaSbPut(nm, head(r), bks))));
  }
}

/** Map every inferred return kind to unknown. */
export function xaAirLCwNoneKinds(names: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaAirLCwNoneKinds(tail(names), xaSbPut(head(names), sym("none"), acc));
  }
}

/** Names the runtime or toolchain may invoke directly (stdlib hooks, `pvec` helpers, the CLI entry, `__xa_b_` aliases). */
export function xaAirLCwHookNameP(nm: string): boolean {
  return al_or(
    xaBiAliasP(nm),
    () => (
      (al_bool((al_len(nm) >= 7n)) && al_equal(al_sub(nm, 0n, 7n), "xa-std-")) ||
      (
        (al_bool((al_len(nm) >= 4n)) && al_equal(al_sub(nm, 0n, 4n), "pvec")) ||
        al_equal(nm, "xa-cli-main")
      )
    )
  );
}

/**
 * A definition's parameter guard kinds: scalar `h.check` kinds, plus struct kinds for parameters whose struct guard
 * wraps the body (def field 12, `(body3r use-params ptypes sdescs)`, present only for struct-guarded definitions).
 */
export function xaAirLCwGuards(d: unknown): unknown {
  const sg = ((xaListLen(d) > 12n) ? nth(12n, d) : null);
  if ((sg === null)) {
    return nth(6n, d);
  } else {
    return xaAirLCwGuardsLoop(nth(6n, d), nth(3n, sg), null);
  }
}

/** Zip scalar parameter guards with struct guard descriptors (a scalar guard wins; there is never both). */
export function xaAirLCwGuardsLoop(pg: unknown, sd: unknown, acc: unknown): unknown {
  if (((pg === null) && (sd === null))) {
    return reverse(acc);
  } else {
    const g = (pairp(pg) ? head(pg) : null);
    const d = (pairp(sd) ? head(sd) : null);
    const k = ((!(g === null)) ? g : ((d === null) ? null : (() => {
      const dk = xaAirLCwDescKind(d);
      if (al_eq(dk, sym("none"))) {
        return null;
      } else {
        return dk;
      }
    })()));
    return xaAirLCwGuardsLoop((pairp(pg) ? tail(pg) : null), (pairp(sd) ? tail(sd) : null), cons(k, acc));
  }
}

/**
 * Candidates: non-entry `def-` functions (never hook names, never named by an explicit `(export ...)`, which makes
 * them resolvable by `--call`) with at least one scalar or struct parameter guard, mapped to their guard kind lists.
 */
export function xaAirLCwCands(defs: unknown, locals: unknown, exports: unknown, tfn: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else {
    const d = head(defs);
    const nm = nth(0n, d);
    const localP = (stringp(nm) ? xaSbGetVal(nm, locals) : null);
    const keep = (
      al_truthy(localP)
        ? (
          al_bool((nth(5n, d) === null)) &&
          (
            al_bool((!(al_equal(nm, tfn)))) &&
            (
              al_bool((!al_truthy(xaAirLCwHookNameP(nm)))) &&
              (al_bool((!(al_truthy(xaSbHasP(nm, exports))))) && al_bool((!(al_truthy(xaSbHasP(nm, acc))))))
            )
          )
        )
        : null
    );
    const guards = (al_truthy(keep) ? xaAirLCwGuards(d) : null);
    return xaAirLCwCands(tail(defs), locals, exports, tfn, (
      (al_truthy(keep) && (al_truthy(xaAirLHasNonnilP(guards)) || pairp(nth(7n, d))))
        ? xaSbPut(nm, guards, acc)
        : acc
    ));
  }
}

/** Set of the explicitly exported function names (`(export ...)` entries, as strings). */
export function xaAirLCwExportSet(names: unknown, acc: unknown): unknown {
  if ((!pairp(names))) {
    return acc;
  } else if (stringp(head(names))) {
    return xaAirLCwExportSet(tail(names), xaSbPut(head(names), true, acc));
  } else if ((symbolp(head(names)) && (!(head(names) === null)))) {
    return xaAirLCwExportSet(tail(names), xaSbPut(symbolToString(head(names)), true, acc));
  } else {
    return xaAirLCwExportSet(tail(names), acc);
  }
}

/** Seed every candidate's guard proofs to all-true (one slot per parameter). */
export function xaAirLCwInitProofs(names: unknown, cands: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaAirLCwInitProofs(tail(names), cands, xaSbPut(head(names), xaAirLCwTrues(xaSbGetVal(head(names), cands), null), acc));
  }
}

/** One `t` per element of `xs`. */
export function xaAirLCwTrues(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaAirLCwTrues(tail(xs), cons(true, acc));
  }
}

/**
 * Imported fact for guard kind `g`: `fix`, `(kind K)` for a concrete AIR kind, or nil for the `int`/`list`/`number`
 * unions, whose values span several kinds (a fixnum-only `fix` fact on an `int` would let a BigInt be read as one).
 */
export function xaAirLCwKindFact(g: unknown): unknown {
  if (al_equal(g, "fix")) {
    return "fix";
  } else if (al_truthy(xaAirLGkIntP(g))) {
    return null;
  } else if ((!(xaAirKindInfo(g) === null))) {
    return ["kind", g];
  } else {
    return null;
  }
}

/**
 * Drop each proven guard of the guard kinds `cg` (a nil slot in the scalar guards `pg`; a struct/tuple/opt guard is
 * dropped by `xa-air-l-cw-rewrap-body`) and move its AIR kind onto the parameter spec as a fact (none for nullable `O`);
 * returns `(params . pguards)`.
 */
export function xaAirLCwRewriteParams(ps: unknown, cg: unknown, pg: unknown, proofs: unknown, pacc: unknown, gacc: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(pacc), reverse(gacc));
  } else {
    const p = head(ps);
    const g = (pairp(cg) ? head(cg) : null);
    const ok = ((!(g === null)) ? (pairp(proofs) ? head(proofs) : null) : null);
    const f = ((!al_truthy(ok)) ? null : (stringp(g) ? xaAirLCwKindFact(g) : (al_truthy(xaAirLCwOptP(g)) ? null : xaAirLCwKindFact(xaAirLCwStBase(g)))));
    return xaAirLCwRewriteParams(tail(ps), (pairp(cg) ? tail(cg) : null), (pairp(pg) ? tail(pg) : null), (pairp(proofs) ? tail(proofs) : null), cons(((f === null) ? p : [nth(0n, p), nth(1n, p), [f]]), pacc), cons(((al_truthy(ok) || (!pairp(pg))) ? null : head(pg)), gacc));
  }
}

/** Per-parameter flags: a struct/tuple/opt guard kind proven at every call site (its body-wrapping guard is dropped). */
export function xaAirLCwStDrops(cg: unknown, proofs: unknown, acc: unknown): unknown {
  if ((cg === null)) {
    return reverse(acc);
  } else {
    return xaAirLCwStDrops(tail(cg), (pairp(proofs) ? tail(proofs) : null), cons(
      (
        al_truthy(al_or(xaAirLCwStP(head(cg)), () => al_or(xaAirLCwOptP(head(cg)), () => xaRecCwKP(head(cg)))))
          ? (pairp(proofs) ? (al_truthy(head(proofs)) ? true : null) : null)
          : null
      ),
      acc
    ));
  }
}

/**
 * AIR refinement kind string for the inner type of a dropped `(O . inner)` parameter, or nil for unions
 * (the `int` union included: no single kind covers both a fixnum and a BigInt).
 */
export function xaAirLCwOptRefineKind(inner: unknown): unknown {
  if (al_equal(inner, "fix")) {
    return "fix";
  } else if (al_truthy(xaAirLGkIntP(inner))) {
    return null;
  } else if (stringp(inner)) {
    if ((!(xaAirKindInfo(inner) === null))) {
      return inner;
    } else {
      return null;
    }
  } else if ((al_truthy(xaAirLCwStP(inner)) || al_truthy(xaRecCwKP(inner)))) {
    return xaAirLCwStBase(inner);
  } else {
    return null;
  }
}

/**
 * Build extra `kst` entries for CW-dropped plain-vec (`(pn 104 len)`, plus `(pn 'st (nf . tag))` for an exact boxed
 * struct) and optional (`(pn 'opt kind)`) parameters.
 */
export function xaAirLCwDroppedKst(rnames: unknown, cg: unknown, proofs: unknown, acc: unknown): unknown {
  if (((rnames === null) || (cg === null))) {
    return acc;
  } else {
    const pn = head(rnames);
    const g = head(cg);
    const ok = (stringp(pn) ? (pairp(proofs) ? head(proofs) : null) : null);
    const pl = (al_truthy(ok) ? xaAirLCwStPlainLen(g) : null);
    const oknd = ((al_truthy(ok) && al_truthy(xaAirLCwOptP(g))) ? xaAirLCwOptRefineKind(tail(g)) : null);
    const sacc = (
      (numberp(pl) && al_eq(head(g), sym("s")) && al_eq(nth(1n, g), sym("struct")))
        ? [[pn, sym("st"), cons(nth(2n, g), nth(3n, g))]]
        : null
    );
    const nacc = (numberp(pl) ? cons([pn, sym("vs"), cons(104n, pl)], cons([pn, 104n, pl], xaAppendFast(sacc, acc))) : ((!(oknd === null)) ? cons([pn, sym("opt"), oknd], acc) : xaVlinSvCwDroppedVs(pn, g, ok, acc)));
    return xaAirLCwDroppedKst(tail(rnames), tail(cg), (pairp(proofs) ? tail(proofs) : null), nacc);
  }
}

/**
 * Rebuild a body from struct guard info `(body3r use-params ptypes sdescs)` exactly as `xa-air-l-cmod-build-def` does,
 * leaving out the struct guards of the dropped parameters.
 */
export function xaAirLCwRewrapBody(sgi: unknown, drops: unknown, cmod: unknown): unknown {
  const rp = xaAirLCmodRevParamTypes(nth(1n, sgi), xaVecnCwDropTypes(nth(2n, sgi), drops, null), null, null);
  return xaAirLStripContracts(xaVlinWrapParamGuards(rp[0], rp[1], nth(0n, sgi), cmod, nth(4n, sgi)));
}

/** True when single return guard list `rg` of a one-value definition is satisfied by its body kind `bk`. */
export function xaAirLCwRetProvenP(rg: unknown, rc: unknown, bk: unknown): unknown {
  return (
    pairp(rg)
      ? (
        (tail(rg) === null)
          ? (
            al_equal(rc, 1n)
              ? (
                (!(bk === null))
                  ? xaAirLCwSatP(bk, (stringp(head(rg)) ? head(rg) : xaAirLCwDescKind(head(rg))))
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** First `n` elements of a list. */
export function xaAirLCwFirstN(xs: unknown, n: unknown, acc: unknown): unknown {
  if (((xs === null) || (n <= 0n))) {
    return reverse(acc);
  } else {
    return xaAirLCwFirstN(tail(xs), al_wrap((n - 1n)), cons(head(xs), acc));
  }
}

/** Append extra `kst` entries onto a 10..12-element def tail `(fbip-pn [kst])`. */
export function xaAirLCwAppendKst(tail_2: unknown, extra: unknown): unknown {
  if ((extra === null)) {
    return tail_2;
  } else if ((tail_2 === null)) {
    return [null, extra];
  } else if ((tail(tail_2) === null)) {
    return [head(tail_2), extra];
  } else {
    return [head(tail_2), xaAppendFast(nth(1n, tail_2), extra)];
  }
}

/**
 * Rewrite non-escaped `def-` candidates (eliding proven scalar/struct/tuple/opt parameter guards and adding dropped
 * plain-vec/opt `kst` hints) and elide proven single return guards on all non-entry definitions; drops field 12.
 */
export function xaAirLCwRewriteDefs(defs: unknown, ctx: unknown, bks: unknown, cmod: unknown, tfn: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else {
    const d = head(defs);
    const nm = nth(0n, d);
    const live = (
      al_truthy(xaSbHasP(nm, al_vec_ref(ctx, 0n)))
        ? al_bool((!(al_truthy(xaSbHasP(nm, al_vec_ref(ctx, 3n))))))
        : null
    );
    const pf = (al_truthy(live) ? xaSbGetVal(nm, al_vec_ref(ctx, 2n)) : null);
    const d12 = xaAirLCwFirstN(d, 12n, null);
    const rgElide = (
      (nth(5n, d) === null)
        ? (
          (!(al_equal(nm, tfn)))
            ? xaAirLCwRetProvenP(nth(7n, d), nth(2n, d), xaSbGetVal(nm, bks))
            : null
        )
        : null
    );
    const rg = (al_truthy(rgElide) ? null : nth(7n, d));
    const nd = (al_truthy(live) ? (() => {
      const cg = xaAirLCwGuards(d);
      const pr = xaAirLCwRewriteParams(nth(1n, d), cg, nth(6n, d), pf, null, null);
      const sgi = ((xaListLen(d) > 12n) ? nth(12n, d) : null);
      const drops = xaAirLCwStDrops(cg, pf, null);
      const body = (
        ((!(sgi === null)) && al_truthy(xaAirLHasNonnilP(drops)))
          ? xaAirLCwRewrapBody(sgi, drops, cmod)
          : nth(4n, d)
      );
      const ekst = xaAirLCwDroppedKst(nth(9n, d), cg, pf, null);
      return xaAppendFast(
        [
          nth(0n, d),
          head(pr),
          nth(2n, d),
          nth(3n, d),
          body,
          nth(5n, d),
          tail(pr),
          rg,
          nth(8n, d),
          nth(9n, d)
        ],
        xaAirLCwAppendKst(xaAirLDefTail(d12, 10n), ekst)
      );
    })() : (al_truthy(rgElide) ? xaAppendFast(
      [
        nth(0n, d),
        nth(1n, d),
        nth(2n, d),
        nth(3n, d),
        nth(4n, d),
        nth(5n, d),
        nth(6n, d),
        null,
        nth(8n, d),
        nth(9n, d)
      ],
      xaAirLDefTail(d12, 10n)
    ) : d12));
    return xaAirLCwRewriteDefs(tail(defs), ctx, bks, cmod, tfn, cons(xaDwsDefKeep(d, nd), acc));
  }
}

/**
 * True when an AST body contains a form the raw-return lowering does not handle (`catch-return`, `return-val`,
 * `with-arena`, `__xa_setq`, `__xa_while`) anywhere (worklist walk).
 */
export function xaAirLRccBodyBadP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((!pairp(head(stk)))) {
    return xaAirLRccBodyBadP(tail(stk));
  } else {
    const e = head(stk);
    const hd = head(e);
    if ((symbolp(hd) &&
      al_truthy((() => {
        const hn = symbolToString(hd);
        return (
          al_equal(hn, "catch-return") ||
          (
            al_equal(hn, "return-val") ||
            (al_equal(hn, "with-arena") || (al_equal(hn, "__xa_setq") || al_equal(hn, "__xa_while")))
          )
        );
      })()))) {
      return true;
    } else {
      return xaAirLRccBodyBadP(xaAirLRccPushItems(e, tail(stk)));
    }
  }
}

/** Push the last body form of each `cond`/`case` clause (clauses with a body only). */
export function xaAirLRccPushClauses(cls: unknown, stk: unknown): unknown {
  if ((!pairp(cls))) {
    return stk;
  } else if ((pairp(head(cls)) && pairp(tail(head(cls))))) {
    return xaAirLRccPushClauses(tail(cls), xaAirLRccPushLast(tail(head(cls)), stk));
  } else {
    return xaAirLRccPushClauses(tail(cls), stk);
  }
}

/**
 * Over-approximate the user functions an expression calls in tail position (`fn-sigs` names, shadowing ignored):
 * walks `if` branches, `cond`/`case` clause bodies, the last form of `let`/`let*`/`progn`/`bind`/`mv-let`/`and`/`or`/
 * `__xa_uniq`/`with-arena`/`catch-return` and the last `->>` step. Returns the name set.
 */
export function xaAirLRccTails(stk: unknown, fnSigs: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((!pairp(e))) {
      return xaAirLRccTails(rem, fnSigs, acc);
    } else if ((!symbolp(head(e)))) {
      return xaAirLRccTails(rem, fnSigs, acc);
    } else {
      const hd = head(e);
      const args = tail(e);
      if (al_eq(hd, sym("if"))) {
        return xaAirLRccTails((pairp(args) ? xaAirLRccPushItems(tail(args), rem) : rem), fnSigs, acc);
      } else if ((al_eq(hd, sym("cond")) || al_eq(hd, sym("case")))) {
        return xaAirLRccTails(xaAirLRccPushClauses((al_eq(hd, sym("case")) ? (pairp(args) ? tail(args) : null) : args), rem), fnSigs, acc);
      } else if ((al_eq(hd, sym("let")) ||
        al_eq(hd, sym("let*")) ||
        al_eq(hd, sym("bind")) ||
        al_eq(hd, sym("mv-let")))) {
        return xaAirLRccTails((pairp(args) ? xaAirLRccPushLast(tail(args), rem) : rem), fnSigs, acc);
      } else if ((al_eq(hd, sym("progn")) ||
        al_eq(hd, sym("and")) ||
        al_eq(hd, sym("or")) ||
        al_eq(hd, sym("with-arena")) ||
        al_eq(hd, sym("catch-return")) ||
        al_eq(hd, sym("__xa_uniq")))) {
        return xaAirLRccTails(xaAirLRccPushLast(args, rem), fnSigs, acc);
      } else if (al_eq(hd, sym("->>"))) {
        const ls = ((pairp(args) && pairp(tail(args))) ? head(reverse(args)) : null);
        const lh = (symbolp(ls) ? ls : ((pairp(ls) && symbolp(head(ls))) ? head(ls) : null));
        return xaAirLRccTails(rem, fnSigs, (
          ((!(lh === null)) && al_truthy(xaSbHasP(symbolToString(lh), fnSigs)))
            ? xaSbPut(symbolToString(lh), true, acc)
            : acc
        ));
      } else {
        const hn = symbolToString(hd);
        return xaAirLRccTails(rem, fnSigs, (al_truthy(xaSbHasP(hn, fnSigs)) ? xaSbPut(hn, true, acc) : acc));
      }
    }
  }
}

/** Every `lambda` form inside an AST (worklist walk), as a list. */
export function xaAirLRccLambdas(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if ((!pairp(head(stk)))) {
    return xaAirLRccLambdas(tail(stk), acc);
  } else {
    const e = head(stk);
    return xaAirLRccLambdas(xaAirLRccPushItems(e, tail(stk)), (al_eq(head(e), sym("lambda")) ? cons(e, acc) : acc));
  }
}

/**
 * Tail-call map `callee -> (caller-set)` over all definitions; lambda bodies count as the caller "" (never raw).
 * A definition in set `skip` is only entered from outside (no tail-call cycle), so its own tail calls are left out.
 */
export function xaAirLRccTailMap(defs: unknown, fnSigs: unknown, skip: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else {
    const d = head(defs);
    const nm = nth(0n, d);
    const body = nth(4n, d);
    const t1 = (
      al_truthy(xaSbHasP(nm, skip))
        ? null
        : xaAirLRccTails(xaAirLRccPushLast(body, null), fnSigs, new Map())
    );
    const acc1 = xaAirLRccAddCallers(((t1 === null) ? null : mapKeys(t1)), (stringp(nm) ? nm : ""), acc);
    const lams = xaAirLRccLambdas([body], null);
    return xaAirLRccTailMap(tail(defs), fnSigs, skip, xaAirLRccLamTails(lams, fnSigs, acc1));
  }
}

/** Record each lambda body's tail callees with caller "". */
export function xaAirLRccLamTails(lams: unknown, fnSigs: unknown, acc: unknown): unknown {
  if ((lams === null)) {
    return acc;
  } else {
    const lm = head(lams);
    const body = ((pairp(tail(lm)) && pairp(tail(tail(lm)))) ? tail(tail(lm)) : null);
    const t1 = xaAirLRccTails(xaAirLRccPushLast(body, null), fnSigs, new Map());
    return xaAirLRccLamTails(tail(lams), fnSigs, xaAirLRccAddCallers(((t1 === null) ? null : mapKeys(t1)), "", acc));
  }
}

/** Add `caller` to the caller set of every callee in `callees`. */
export function xaAirLRccAddCallers(callees: unknown, caller: unknown, acc: unknown): unknown {
  if ((callees === null)) {
    return acc;
  } else {
    const cs = xaSbGetVal(head(callees), acc);
    return xaAirLRccAddCallers(tail(callees), caller, xaSbPut(head(callees), xaSbPut(caller, true, ((cs === null) ? new Map() : cs)), acc));
  }
}

/** True when some caller in `callers` other than `self` is outside the raw-return set `rset`. */
export function xaAirLRccBadCallerP(callers: unknown, self: unknown, rset: unknown): unknown {
  if ((callers === null)) {
    return null;
  } else if (((!(al_equal(head(callers), self))) && (!(al_truthy(xaSbHasP(head(callers), rset)))))) {
    return true;
  } else {
    return xaAirLRccBadCallerP(tail(callers), self, rset);
  }
}

/** One pass removing raw-return functions tail-called from outside the set; returns `(rset . changed)`. */
export function xaAirLRccRetPass(names: unknown, tmap: unknown, rset: unknown, changed: unknown): unknown {
  if ((names === null)) {
    return cons(rset, changed);
  } else {
    const nm = head(names);
    const cs = xaSbGetVal(nm, tmap);
    if (((!(cs === null)) && al_truthy(xaAirLRccBadCallerP(mapKeys(cs), nm, rset)))) {
      return xaAirLRccRetPass(tail(names), tmap, mapDel(rset, nm), true);
    } else {
      return xaAirLRccRetPass(tail(names), tmap, rset, changed);
    }
  }
}

/** Greatest fixpoint of the raw-return set (bounded; on exhaustion no function returns raw). */
export function xaAirLRccRetFix(tmap: unknown, rset: unknown, iters: unknown): unknown {
  if ((al_len(rset) === 0n)) {
    return rset;
  } else if ((iters <= 0n)) {
    return new Map();
  } else {
    const r = xaAirLRccRetPass(mapKeys(rset), tmap, rset, null);
    if (al_truthy(tail(r))) {
      return xaAirLRccRetFix(tmap, head(r), al_wrap((iters - 1n)));
    } else {
      return head(r);
    }
  }
}

/**
 * Parameter representation list of a live candidate: "f64" where its `f64` guard is proven at every call site and
 * the body never reassigns the parameter, else "val".
 */
export function xaAirLRccPtys(cg: unknown, proofs: unknown, rnames: unknown, sq: unknown, acc: unknown): unknown {
  if ((cg === null)) {
    return reverse(acc);
  } else {
    const ok = (
      al_equal(head(cg), "f64")
        ? (
          pairp(proofs)
            ? (
              al_truthy(head(proofs))
                ? (
                  pairp(rnames) &&
                  (
                    stringp(head(rnames)) &&
                    al_bool((!((!(sq === null)) && al_truthy(xaSbHasP(head(rnames), sq)))))
                  )
                )
                : null
            )
            : null
        )
        : null
    );
    return xaAirLRccPtys(tail(cg), (pairp(proofs) ? tail(proofs) : null), (pairp(rnames) ? tail(rnames) : null), sq, cons((al_truthy(ok) ? "f64" : "val"), acc));
  }
}

/** True when a representation list holds an "f64". */
export function xaAirLRccAnyF64P(ptys: unknown): unknown {
  if ((ptys === null)) {
    return null;
  } else if (al_equal(head(ptys), "f64")) {
    return true;
  } else {
    return xaAirLRccAnyF64P(tail(ptys));
  }
}

/**
 * Raw `f64` parameter budget of the target: the FP argument registers every raw position must fit in, since raw
 * values never travel in the GC-scanned TC extra-argument area (xmm0..xmm5 on Windows x64, xmm0..xmm7 on x86-64
 * SysV, d0..d7 on AArch64; wasm32 passes every parameter natively). GPR (`val`) positions past the register limit
 * still use that area, so the total parameter count is not limited.
 */
export function xaAirLRccFpCap(cmod: unknown): unknown {
  if (al_truthy(xaTgtWin64AbiP(xaCmodTargetDesc(cmod)))) {
    return 6n;
  } else {
    return 8n;
  }
}

/** Keeps the first `k` raw "f64" positions of a representation list and demotes the later ones to "val". */
export function xaAirLRccCapPtys(ptys: unknown, k: unknown, acc: unknown): unknown {
  if ((ptys === null)) {
    return reverse(acc);
  } else if (al_equal(head(ptys), "f64")) {
    return xaAirLRccCapPtys(tail(ptys), al_wrap((k - 1n)), cons(((k > 0n) ? "f64" : "val"), acc));
  } else {
    return xaAirLRccCapPtys(tail(ptys), k, cons(head(ptys), acc));
  }
}

/** Applies xa-air-l-rcc-cap-ptys to every entry of a ptys map, dropping entries left with no raw position. */
export function xaAirLRccCapMap(ks: unknown, pm: unknown, k: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const np = xaAirLRccCapPtys(xaSbGetVal(head(ks), pm), k, null);
    return xaAirLRccCapMap(tail(ks), pm, k, (al_truthy(xaAirLRccAnyF64P(np)) ? xaSbPut(head(ks), np, acc) : acc));
  }
}

/**
 * First pass over the original definitions: parameter representations of live candidates (any parameter count; the
 * FP register budget is applied afterwards by xa-air-l-rcc-cap-map), and the raw-return seed set (single `f64`
 * return guard, one result, a body the lowering supports). Returns `(ptys-map . rset)`.
 */
export function xaAirLRccSeed(defs: unknown, ctx: unknown, pm: unknown, rset: unknown): unknown {
  if ((defs === null)) {
    return cons(pm, rset);
  } else {
    const d = head(defs);
    const nm = nth(0n, d);
    const live = (
      stringp(nm)
        ? (
          al_truthy(xaSbHasP(nm, al_vec_ref(ctx, 0n)))
            ? al_bool((!(al_truthy(xaSbHasP(nm, al_vec_ref(ctx, 3n))))))
            : null
        )
        : null
    );
    const gs = (al_truthy(live) ? xaAirLCwGuards(d) : null);
    const ptys = (
      (al_truthy(live) && al_truthy(xaAirLRccAnyF64P(gs)))
        ? xaAirLRccPtys(gs, xaSbGetVal(nm, al_vec_ref(ctx, 2n)), nth(9n, d), xaAirLScanSetqNames(nth(4n, d)), null)
        : null
    );
    const rg = nth(7n, d);
    const rraw = (
      al_truthy(live)
        ? (
          al_equal(nth(2n, d), 1n) &&
          (
            pairp(rg) &&
            (
              al_bool((tail(rg) === null)) &&
              (
                al_equal(head(rg), "f64") &&
                (
                  al_bool((!(al_truthy(xaAirLDualNorawP(nm, ctx))))) &&
                  al_bool((!(al_truthy(xaAirLRccBodyBadP(nth(4n, d))))))
                )
              )
            )
          )
        )
        : null
    );
    return xaAirLRccSeed(tail(defs), ctx, (((!(ptys === null)) && al_truthy(xaAirLRccAnyF64P(ptys))) ? xaSbPut(nm, ptys, pm) : pm), (al_truthy(rraw) ? xaSbPut(nm, true, rset) : rset));
  }
}

/** Canonical builtin name of a call head (`__xa_b_` alias prefix stripped), or nil when the head is not a symbol. */
export function xaAirLRccHead(e: unknown): unknown {
  if ((pairp(e) && symbolp(head(e)))) {
    return xaBiName(symbolToString(head(e)));
  } else {
    return null;
  }
}

/**
 * Arity of an f64 builtin H->L lowering consumes unboxed: ternary fused ops, binary arithmetic/comparison, or unary
 * (`f64sqrt`, `f64->str`, and the conversions `f64->int`, `int` and `f64->bits`), else 0 (user functions shadow
 * builtins).
 */
export function xaAirLRccF64OpClass(hn: unknown, fnSigs: unknown): unknown {
  if (al_truthy(xaSbHasP(hn, fnSigs))) {
    return 0n;
  } else if ((al_equal(hn, "f64-fma") || al_equal(hn, "f32-fma"))) {
    return 3n;
  } else if ((al_equal(hn, "f64+") ||
    al_equal(hn, "f64-") ||
    al_equal(hn, "f64*") ||
    al_equal(hn, "f64/") ||
    al_equal(hn, "f64<") ||
    al_equal(hn, "f64>") ||
    al_equal(hn, "f64="))) {
    return 2n;
  } else if ((al_equal(hn, "f64sqrt") ||
    al_equal(hn, "f64-floor") ||
    al_equal(hn, "f64-ceil") ||
    al_equal(hn, "f64-trunc") ||
    al_equal(hn, "f64->str") ||
    al_equal(hn, "f64->int") ||
    al_equal(hn, "int") ||
    al_equal(hn, "f64->bits"))) {
    return 1n;
  } else {
    return 0n;
  }
}

/**
 * True when an expression is statically an f64: a literal, a proven-f64 parameter (`fpar`), an f64 builtin result, or
 * a call to a function with a single `f64` return guard.
 */
export function xaAirLRccKnownF64P(e: unknown, fpar: unknown, fnSigs: unknown): unknown {
  if (f64p(e)) {
    return true;
  } else if (symbolp(e)) {
    return xaSbHasP(symbolToString(e), fpar);
  } else {
    const hn = xaAirLRccHead(e);
    if ((hn === null)) {
      return null;
    } else if (al_equal(hn, "quote")) {
      return (pairp(tail(e)) && f64p(head(tail(e))));
    } else if (al_truthy(xaSbHasP(hn, fnSigs))) {
      const rg = nth(3n, xaSbGetVal(hn, fnSigs));
      return (pairp(rg) && (al_bool((tail(rg) === null)) && al_equal(head(rg), "f64")));
    } else {
      return (
        al_equal(hn, "f64-fma") ||
        (
          al_equal(hn, "f32-fma") ||
          (
            al_equal(hn, "f64+") ||
            (
              al_equal(hn, "f64-") ||
              (
                al_equal(hn, "f64*") ||
                (
                  al_equal(hn, "f64/") ||
                  (
                    al_equal(hn, "f64sqrt") ||
                    (
                      al_equal(hn, "f64-floor") ||
                      (
                        al_equal(hn, "f64-ceil") ||
                        (
                          al_equal(hn, "f64-trunc") ||
                          (
                            al_equal(hn, "f64") ||
                            (
                              al_equal(hn, "f64-vec-ref") ||
                              (
                                al_equal(hn, "f32-vec-ref") ||
                                (
                                  al_equal(hn, "f64-vec-dot") ||
                                  (
                                    al_equal(hn, "ffi-read-f64") ||
                                    (
                                      al_equal(hn, "ffi-read-f32") ||
                                      (
                                        al_equal(hn, "ffi-f64-dot-ptr") ||
                                        (
                                          al_equal(hn, "f32-vec-dot") ||
                                          (
                                            al_equal(hn, "f32-vec-dot-at") ||
                                            (al_equal(hn, "ext-bytes-f32-dot-at") || al_equal(hn, "ext-bytes-f32-l2-at"))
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
                )
              )
            )
          )
        )
      );
    }
  }
}

/** Push each form of a body: the last with context `ctx`, the others with 'none. */
export function xaAirLRccPushBody(forms: unknown, ctx: unknown, stk: unknown): unknown {
  if ((!pairp(forms))) {
    return stk;
  } else if ((!pairp(tail(forms)))) {
    return cons(cons(head(forms), ctx), stk);
  } else {
    return xaAirLRccPushBody(tail(forms), ctx, cons(cons(head(forms), sym("none")), stk));
  }
}

/** Push every element of a (possibly improper) list with context 'none. */
export function xaAirLRccPushNone(xs: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    return xaAirLRccPushNone(tail(xs), cons(cons(head(xs), sym("none")), stk));
  } else {
    return stk;
  }
}

/**
 * Push the bodies of `cond` clauses (tests 'none, bodies per `xa-air-l-rcc-push-body`), or of `case` clauses when
 * `case-p` (keys are data).
 */
export function xaAirLRccPushClausesCtx(cls: unknown, ctx: unknown, caseP: unknown, stk: unknown): unknown {
  if ((!pairp(cls))) {
    return stk;
  } else if ((!pairp(head(cls)))) {
    return xaAirLRccPushClausesCtx(tail(cls), ctx, caseP, stk);
  } else {
    const c = head(cls);
    const s1 = (al_truthy(caseP) ? stk : cons(cons(head(c), sym("none")), stk));
    return xaAirLRccPushClausesCtx(tail(cls), ctx, caseP, xaAirLRccPushBody(tail(c), ctx, s1));
  }
}

/**
 * True when every value `stk` can produce is statically an f64: the arms of `if`/`cond` and the last form of a
 * `let`/`let*`/`progn` are followed (worklist walk), each leaf passing `xa-air-l-rcc-known-f64-p`.
 */
export function xaAirLRccKnownF64TailsP(stk: unknown, fpar: unknown, fnSigs: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const e = head(stk);
    const hn0 = ((pairp(e) && symbolp(head(e))) ? symbolToString(head(e)) : "");
    if ((al_equal(hn0, "if") && pairp(tail(e)) && pairp(tail(tail(e))) && pairp(tail(tail(tail(e)))))) {
      return xaAirLRccKnownF64TailsP(cons(nth(2n, e), cons(nth(3n, e), tail(stk))), fpar, fnSigs);
    } else if (al_equal(hn0, "cond")) {
      return xaAirLRccKnownF64TailsP(xaAirLRccCondTails(tail(e), tail(stk)), fpar, fnSigs);
    } else if (((al_equal(hn0, "let") || al_equal(hn0, "let*")) && pairp(tail(e)) && pairp(tail(tail(e))))) {
      return xaAirLRccKnownF64TailsP(xaAirLRccPushLast(tail(tail(e)), tail(stk)), fpar, fnSigs);
    } else if (al_truthy(xaAirLRccKnownF64P(e, fpar, fnSigs))) {
      return xaAirLRccKnownF64TailsP(tail(stk), fpar, fnSigs);
    } else {
      return null;
    }
  }
}

/**
 * The last body form of every `cond` clause pushed onto `stk`; a clause without a body or a final clause other than
 * `t`/`else` makes the `cond` able to yield nil, so it pushes nil (never an f64).
 */
export function xaAirLRccCondTails(cls: unknown, stk: unknown): unknown {
  if ((!pairp(cls))) {
    return cons(null, stk);
  } else if ((!(pairp(head(cls)) && pairp(tail(head(cls)))))) {
    return cons(null, stk);
  } else if (((tail(cls) === null) &&
    symbolp(head(head(cls))) &&
    (al_equal(symbolToString(head(head(cls))), "t") ||
      al_equal(symbolToString(head(head(cls))), "else")))) {
    return xaAirLRccPushLast(tail(head(cls)), stk);
  } else {
    return xaAirLRccCondTails(tail(cls), xaAirLRccPushLast(tail(head(cls)), stk));
  }
}

/**
 * Push the operands of a binary/unary f64 builtin: an operand H->L lowering consumes unboxed gets context 'f64 (a
 * binary operand needs every value of the other operand statically f64, else the cold runtime fallback reads the box),
 * the others 'none.
 */
export function xaAirLRccPushF64Args(args: unknown, cls: unknown, fpar: unknown, fnSigs: unknown, stk: unknown): unknown {
  if (((cls === 2n) && pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null))) {
    const a = head(args);
    const b = head(tail(args));
    return cons(
      cons(b, (al_truthy(xaAirLRccKnownF64TailsP([a], fpar, fnSigs)) ? sym("f64") : sym("none"))),
      cons(
        cons(a, (al_truthy(xaAirLRccKnownF64TailsP([b], fpar, fnSigs)) ? sym("f64") : sym("none"))),
        stk
      )
    );
  } else if (((cls === 3n) && (xaListLen(args) === 3n))) {
    return xaAirLRccPushNoneCtx(args, sym("f64"), stk);
  } else if (((cls === 1n) && pairp(args) && (tail(args) === null))) {
    return cons(cons(head(args), sym("f64")), stk);
  } else {
    return xaAirLRccPushNone(args, stk);
  }
}

/**
 * Push the arguments of a raw-convention call: one at a raw-`f64` position gets context 'f64 (the caller unboxes it),
 * the others 'none.
 */
export function xaAirLRccPushCallArgs(args: unknown, ptys: unknown, stk: unknown): unknown {
  if ((!pairp(args))) {
    return stk;
  } else {
    return xaAirLRccPushCallArgs(tail(args), (pairp(ptys) ? tail(ptys) : null), cons(
      cons(head(args), ((pairp(ptys) && al_equal(head(ptys), "f64")) ? sym("f64") : sym("none"))),
      stk
    ));
  }
}

/**
 * Profitability check for a raw `f64` parameter `p`: true when every occurrence in the body is consumed unboxed (an f64
 * builtin operand, a raw-position argument of a raw-convention call in `pm`, a packed setter lane, or a tail result of
 * a raw-return function when `rraw`, also through the arms of an `if`/`cond` and the tail of a `let` in such a
 * position: H->L lowering keeps that join unboxed), so the callee never needs to box it. Worklist items are
 * `(expr . ctx)`, ctx 'tail, 'f64 (consumed unboxed) or 'none. Correctness does not depend on this (H->L lowering
 * boxes whenever a use needs the box).
 */
export function xaAirLRccUsesOkP(stk: unknown, p: unknown, rraw: unknown, fpar: unknown, pm: unknown, fnSigs: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const it = head(stk);
    const e = head(it);
    const tl = tail(it);
    const rem = tail(stk);
    if (symbolp(e)) {
      if ((al_equal(symbolToString(e), p) &&
        (!(al_eq(tl, sym("f64")))) &&
        (!(al_truthy(rraw) && al_eq(tl, sym("tail")))))) {
        return null;
      } else {
        return xaAirLRccUsesOkP(rem, p, rraw, fpar, pm, fnSigs);
      }
    } else if ((!pairp(e))) {
      return xaAirLRccUsesOkP(rem, p, rraw, fpar, pm, fnSigs);
    } else if ((!symbolp(head(e)))) {
      return xaAirLRccUsesOkP(xaAirLRccPushNone(e, rem), p, rraw, fpar, pm, fnSigs);
    } else {
      const hn0 = symbolToString(head(e));
      const hn = xaBiName(hn0);
      const args = tail(e);
      const cls = xaAirLRccF64OpClass(hn, fnSigs);
      return xaAirLRccUsesOkP(((al_equal(hn0, "quote") || al_equal(hn0, "__xa_vec_lit")) ? rem : (al_equal(hn0, "if") ? (
        pairp(args)
          ? cons(cons(head(args), sym("none")), xaAirLRccPushNoneCtx(tail(args), tl, rem))
          : rem
      ) : (al_equal(hn0, "cond") ? xaAirLRccPushClausesCtx(args, tl, null, rem) : (al_equal(hn0, "case") ? (
        pairp(args)
          ? cons(cons(head(args), sym("none")), xaAirLRccPushClausesCtx(tail(args), tl, true, rem))
          : rem
      ) : ((al_equal(hn0, "let") ||
        al_equal(hn0, "let*") ||
        al_equal(hn0, "bind") ||
        al_equal(hn0, "mv-let")) ? (
        pairp(args)
          ? cons(cons(head(args), sym("none")), xaAirLRccPushBody(tail(args), tl, rem))
          : rem
      ) : (al_equal(hn0, "progn") ? xaAirLRccPushBody(args, tl, rem) : ((al_equal(hn0, "and") || al_equal(hn0, "or")) ? xaAirLRccPushBody(args, (al_eq(tl, sym("f64")) ? sym("none") : tl), rem) : (al_equal(hn0, "lambda") ? xaAirLRccPushNone(args, rem) : ((cls > 0n) ? xaAirLRccPushF64Args(args, cls, fpar, fnSigs, rem) : (al_truthy(xaAirLRccFsetP(hn, args, fnSigs)) ? xaAirLRccPushSetArgs(args, rem) : (al_truthy(xaSbHasP(hn0, pm)) ? xaAirLRccPushCallArgs(args, xaSbGetVal(hn0, pm), rem) : xaAirLRccPushNone(args, rem)))))))))))), p, rraw, fpar, pm, fnSigs);
    }
  }
}

/**
 * True for a 3-argument `f64-vec-set` / `f32-vec-set` builtin call, whose lane value H->L lowering stores unboxed
 * (the packed setter's cold path re-boxes it), so a raw `f64` parameter in that position needs no box.
 */
export function xaAirLRccFsetP(hn: unknown, args: unknown, fnSigs: unknown): unknown {
  return (
    (
      al_equal(hn, "f64-vec-set") ||
      (
        al_equal(hn, "f32-vec-set") ||
        (al_equal(hn, "ffi-write-f64") || al_equal(hn, "ffi-write-f32"))
      )
    ) &&
    (
      al_bool((!(al_truthy(xaSbHasP(hn, fnSigs))))) &&
      (
        pairp(args) &&
        (pairp(tail(args)) && (pairp(tail(tail(args))) && al_bool((tail(tail(tail(args))) === null))))
      )
    )
  );
}

/** Push the operands of a packed f64/f32 setter: the vector and index with context 'none, the lane value 'f64. */
export function xaAirLRccPushSetArgs(args: unknown, stk: unknown): unknown {
  return cons(
    cons(nth(2n, args), sym("f64")),
    cons(cons(head(args), sym("none")), cons(cons(nth(1n, args), sym("none")), stk))
  );
}

/** Push every element of a list with context `ctx` (the branches of an `if`). */
export function xaAirLRccPushNoneCtx(xs: unknown, ctx: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    return xaAirLRccPushNoneCtx(tail(xs), ctx, cons(cons(head(xs), ctx), stk));
  } else {
    return stk;
  }
}

/** Proven-f64 parameter names of a function: the source names at the `f64` positions of `ptys`. */
export function xaAirLRccFpar(names: unknown, ptys: unknown, acc: unknown): unknown {
  if (((names === null) || (ptys === null))) {
    return acc;
  } else {
    return xaAirLRccFpar(tail(names), tail(ptys), ((al_equal(head(ptys), "f64") && stringp(head(names))) ? xaSbPut(head(names), true, acc) : acc));
  }
}

/** Re-check each raw position of one function's representation list; returns the new list. */
export function xaAirLRccRecheck(names: unknown, ptys: unknown, body: unknown, rraw: unknown, fpar: unknown, pm: unknown, fnSigs: unknown, acc: unknown): unknown {
  if ((ptys === null)) {
    return reverse(acc);
  } else {
    const ok = (
      (!(al_equal(head(ptys), "f64")))
        ? true
        : xaAirLRccUsesOkP(xaAirLRccPushBody(body, sym("tail"), null), head(names), rraw, fpar, pm, fnSigs)
    );
    return xaAirLRccRecheck(tail(names), tail(ptys), body, rraw, fpar, pm, fnSigs, cons((al_truthy(ok) ? head(ptys) : "val"), acc));
  }
}

/** One pass of the raw-parameter profitability fixpoint over `defs`; returns `(pm . changed)`. */
export function xaAirLRccParamPass(defs: unknown, pm0: unknown, pm: unknown, rset: unknown, fpars: unknown, fnSigs: unknown, changed: unknown): unknown {
  if ((defs === null)) {
    return cons(pm, changed);
  } else {
    const d = head(defs);
    const nm = nth(0n, d);
    const ptys = (stringp(nm) ? xaSbGetVal(nm, pm) : null);
    if ((ptys === null)) {
      return xaAirLRccParamPass(tail(defs), pm0, pm, rset, fpars, fnSigs, changed);
    } else {
      const np = xaAirLRccRecheck(nth(9n, d), ptys, nth(4n, d), xaSbHasP(nm, rset), xaSbGetVal(nm, fpars), pm, fnSigs, null);
      const same = al_equal(np, ptys);
      return xaAirLRccParamPass(tail(defs), pm0, (al_truthy(same) ? pm : (al_truthy(xaAirLRccAnyF64P(np)) ? xaSbPut(nm, np, pm) : mapDel(pm, nm))), rset, fpars, fnSigs, (al_truthy(changed) ? changed : al_bool((!al_truthy(same)))));
    }
  }
}

/** Greatest fixpoint of raw parameter positions (bounded; on exhaustion no parameter is raw). */
export function xaAirLRccParamFix(defs: unknown, pm: unknown, rset: unknown, fpars: unknown, fnSigs: unknown, iters: unknown): unknown {
  if ((al_len(pm) === 0n)) {
    return pm;
  } else if ((iters <= 0n)) {
    return new Map();
  } else {
    const r = xaAirLRccParamPass(defs, pm, pm, rset, fpars, fnSigs, null);
    if (al_truthy(tail(r))) {
      return xaAirLRccParamFix(defs, head(r), rset, fpars, fnSigs, al_wrap((iters - 1n)));
    } else {
      return head(r);
    }
  }
}

/**
 * Statically-f64 name sets of every function in `pm`: its proven-f64 parameters plus the let-bound names
 * xa-air-l-rcc-let-fpar finds through select chains up to 32 locals deep (a 4-way heap sift-down tournament is 6 deep).
 */
export function xaAirLRccFpars(defs: unknown, pm: unknown, fnSigs: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else {
    const d = head(defs);
    const nm = nth(0n, d);
    const ptys = (stringp(nm) ? xaSbGetVal(nm, pm) : null);
    return xaAirLRccFpars(tail(defs), pm, fnSigs, (
      (ptys === null)
        ? acc
        : xaSbPut(
          nm,
          xaAirLRccLetFpar(nth(4n, d), xaAirLRccFpar(nth(9n, d), ptys, new Map()), fnSigs, 32n),
          acc
        )
    ));
  }
}

/**
 * `fpar` plus the `let` / `let*` names of `body` every binding of which is statically an f64 (an f64 builtin result, a
 * name already in the set, or an `if` / `cond` / `let` all of whose tails are), so a binary f64 operand paired with
 * such a local counts as an unboxed use. A bounded fixpoint follows chains of such locals one link per pass, stopping at
 * a pass that adds nothing; a name bound anywhere to something else stays out. Only profitability depends on it.
 */
export function xaAirLRccLetFpar(body: unknown, fpar: unknown, fnSigs: unknown, iters: bigint): unknown {
  const r = xaAirLRccLetScan([body], fpar, fnSigs, new Map(), new Map());
  const nf = xaAirLRccLetMerge(mapKeys(head(r)), tail(r), fpar);
  if (((iters <= 0n) || (al_len(nf) === al_len(fpar)))) {
    return nf;
  } else {
    return xaAirLRccLetFpar(body, nf, fnSigs, al_wrap((iters - 1n)));
  }
}

/** Adds the names of `ks` absent from `bad` to `fpar`. */
export function xaAirLRccLetMerge(ks: unknown, bad: unknown, fpar: unknown): unknown {
  if ((ks === null)) {
    return fpar;
  } else if (al_truthy(xaSbHasP(head(ks), bad))) {
    return xaAirLRccLetMerge(tail(ks), bad, fpar);
  } else {
    return xaAirLRccLetMerge(tail(ks), bad, xaSbPut(head(ks), true, fpar));
  }
}

/**
 * Worklist walk over expressions `stk` classifying every `let` / `let*` binding name as statically f64 (`good`) or
 * not (`bad`); returns `(good . bad)`.
 */
export function xaAirLRccLetScan(stk: unknown, fpar: unknown, fnSigs: unknown, good: unknown, bad: unknown): unknown {
  if ((stk === null)) {
    return cons(good, bad);
  } else {
    const e = head(stk);
    const hn = ((pairp(e) && symbolp(head(e))) ? symbolToString(head(e)) : "");
    if ((!pairp(e))) {
      return xaAirLRccLetScan(tail(stk), fpar, fnSigs, good, bad);
    } else if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
      return xaAirLRccLetScan(tail(stk), fpar, fnSigs, good, bad);
    } else if (((al_equal(hn, "let") || al_equal(hn, "let*")) &&
      pairp(tail(e)) &&
      al_truthy(xaAirProperListP(head(tail(e)))))) {
      const r = xaAirLRccLetBinds(head(tail(e)), fpar, fnSigs, good, bad, tail(tail(e)), tail(stk));
      return xaAirLRccLetScan(nth(2n, r), fpar, fnSigs, nth(0n, r), nth(1n, r));
    } else {
      return xaAirLRccLetScan(xaAirLRccPushAll(e, tail(stk)), fpar, fnSigs, good, bad);
    }
  }
}

/**
 * Classifies the bindings `bs` of one `let` (see xa-air-l-rcc-let-scan), pushing their inits and the body forms `body`
 * onto `stk`; returns `(good bad stk)`.
 */
export function xaAirLRccLetBinds(bs: unknown, fpar: unknown, fnSigs: unknown, good: unknown, bad: unknown, body: unknown, stk: unknown): unknown {
  if ((!pairp(bs))) {
    return [good, bad, xaAirLRccPushAll(body, stk)];
  } else {
    const b = head(bs);
    const v = (symbolp(b) ? b : ((pairp(b) && pairp(head(b))) ? head(head(b)) : (pairp(b) ? head(b) : null)));
    const nm = (symbolp(v) ? symbolToString(v) : null);
    const init = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const ok = (
      (!(nm === null))
        ? (pairp(b) ? (pairp(tail(b)) ? xaAirLRccKnownF64TailsP([init], fpar, fnSigs) : null) : null)
        : null
    );
    return xaAirLRccLetBinds(tail(bs), fpar, fnSigs, ((al_truthy(ok) && (!(nm === null))) ? xaSbPut(nm, true, good) : good), (((!al_truthy(ok)) && (!(nm === null))) ? xaSbPut(nm, true, bad) : bad), body, (pairp(b) ? xaAirLRccPushAll(tail(b), stk) : stk));
  }
}

/** Pushes every element of a (possibly improper) list onto `stk`. */
export function xaAirLRccPushAll(xs: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    return xaAirLRccPushAll(tail(xs), cons(head(xs), stk));
  } else {
    return stk;
  }
}

/** Attach `(ptys . rty)` to the signature of every function with a raw parameter or a raw return. */
export function xaAirLRccAttach(names: unknown, pm: unknown, rset: unknown, arities: unknown, fnSigs: unknown): unknown {
  if ((names === null)) {
    return fnSigs;
  } else {
    const nm = head(names);
    const sig = xaSbGetVal(nm, fnSigs);
    const ptys0 = xaSbGetVal(nm, pm);
    const ptys = ((ptys0 === null) ? xaAirLNVals(xaSbGetVal(nm, arities), null) : ptys0);
    const rty = (al_truthy(xaSbHasP(nm, rset)) ? "f64" : "val");
    return xaAirLRccAttach(tail(names), pm, rset, arities, (
      ((!pairp(sig)) || (xaListLen(sig) < 5n))
        ? fnSigs
        : xaSbPut(
          nm,
          [nth(0n, sig), nth(1n, sig), nth(2n, sig), nth(3n, sig), nth(4n, sig), cons(ptys, rty)],
          fnSigs
        )
    ));
  }
}

/** Arity map of definitions. */
export function xaAirLRccArities(defs: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else {
    return xaAirLRccArities(tail(defs), (
      stringp(nth(0n, head(defs)))
        ? xaSbPut(nth(0n, head(defs)), xaListLen(nth(1n, head(defs))), acc)
        : acc
    ));
  }
}

/**
 * Choose the unboxed-f64 representations (original definitions `defs`, final closed-world context `ctx`, at most
 * `fcap` raw parameters per function) and return the updated signature table.
 */
export function xaAirLRccApply(defs: unknown, ctx: unknown, fcap: unknown, fnSigs: unknown): unknown {
  const sr = xaAirLRccSeed(defs, ctx, new Map(), new Map());
  const pmu = head(sr);
  const pm0 = xaAirLRccCapMap(mapKeys(pmu), pmu, fcap, new Map());
  const rset0 = tail(sr);
  const rset = (
    (al_len(rset0) === 0n)
      ? rset0
      : xaAirLRccRetFix(xaAirLRccTailMap(defs, rset0, xaAirLDualSkip(ctx), new Map()), rset0, al_wrap((al_len(rset0) + 2n)))
  );
  const pm = (
    (al_len(pm0) === 0n)
      ? pm0
      : (() => {
        const pdefs = xaAirLRccFilterDefs(defs, pmu, null);
        return xaAirLRccParamFix(pdefs, pm0, rset, xaAirLRccFpars(pdefs, pmu, fnSigs, new Map()), fnSigs, al_wrap((al_len(pm0) + 8n)));
      })()
  );
  const names = xaAirLRccUnion(mapKeys(pm), rset);
  if ((names === null)) {
    return fnSigs;
  } else {
    return xaAirLRccAttachDirect(names, pm, rset, fnSigs);
  }
}

/** Names of `xs` plus the keys of `m` not already in `xs`. */
export function xaAirLRccUnion(xs: unknown, m: unknown): unknown {
  return xaAirLRccUnionLoop(mapKeys(m), xaAirLRccNameSet(xs, new Map()), xs);
}

/** Set of names. */
export function xaAirLRccNameSet(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaAirLRccNameSet(tail(xs), xaSbPut(head(xs), true, acc));
  }
}

/** Append the names not in `seen`. */
export function xaAirLRccUnionLoop(ks: unknown, seen: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else if (al_truthy(xaSbHasP(head(ks), seen))) {
    return xaAirLRccUnionLoop(tail(ks), seen, acc);
  } else {
    return xaAirLRccUnionLoop(tail(ks), xaSbPut(head(ks), true, seen), cons(head(ks), acc));
  }
}

/** The `(ptys . rty)` representation of function `nm` in `fn-sigs`, or nil for the boxed convention. */
export function xaAirLRccOf(nm: unknown, fnSigs: unknown): unknown {
  const sig = (stringp(nm) ? xaSbGetVal(nm, fnSigs) : null);
  if ((pairp(sig) && (xaListLen(sig) > 5n))) {
    return nth(5n, sig);
  } else {
    return null;
  }
}

/** True when at least one non-entry definition carries a single-value return guard eligible for return-guard elision. */
export function xaAirLCwAnyRetguardP(defs: unknown, tfn: unknown): unknown {
  if ((defs === null)) {
    return null;
  } else if (al_truthy((() => {
    const d = head(defs);
    return (
      al_bool((nth(5n, d) === null)) &&
      (
        al_bool((!(al_equal(nth(0n, d), tfn)))) &&
        (al_equal(nth(2n, d), 1n) && (pairp(nth(7n, d)) && al_bool((tail(nth(7n, d)) === null))))
      )
    );
  })())) {
    return true;
  } else {
    return xaAirLCwAnyRetguardP(tail(defs), tfn);
  }
}

/** Closed-world guard elision and dual entries over resolved `(fn-sigs defs)`: off under `--trace` and `--no-typecheck`. */
export function xaAirLCwApply(sd: unknown, cmod: unknown, tfn: unknown): unknown {
  const fnSigs = (
    al_truthy(xaTgtWasmP(xaCmodTargetDesc(cmod)))
      ? xaSbPut(" ?wasm", true, nth(0n, sd))
      : nth(0n, sd)
  );
  const defs = nth(1n, sd);
  if (((!(xaCmodTraceFn(cmod) === null)) || al_truthy(xaCmodNoTypecheckP(cmod)))) {
    return [fnSigs, xaVlinSvStripDefs(defs, cmod)];
  } else {
    const locals = xaCmodXcmlocals(cmod);
    const exports = xaAirLCwExportSet(xaCmodXcmexports(cmod), new Map());
    const cands0 = xaAirLCwCands(defs, locals, exports, tfn, new Map());
    const dset = (
      al_truthy(xaAirLDualOnP(cmod))
        ? xaAirLDualCands(defs, locals, exports, fnSigs, cmod, tfn, cands0, new Map())
        : new Map()
    );
    const cands = xaAirLDualMerge(mapKeys(dset), dset, cands0);
    if (((al_len(cands) === 0n) && (!(al_truthy(xaAirLCwAnyRetguardP(defs, tfn)))))) {
      return [fnSigs, xaVlinSvStripDefs(defs, cmod)];
    } else {
      const sqs = xaAirLCwSetqSets(defs, null);
      const sr = xaAirLCwhSolveFast(defs, sqs, cands, fnSigs, xaCwhElig(defs, locals, exports, tfn, new Map()));
      const res = (
        (al_len(dset) > 0n)
          ? xaAirLDualFinish(defs, sqs, sr, dset, fnSigs, cmod, tfn)
          : [
            xaAirLRccApply(defs, head(sr), xaAirLRccFpCap(cmod), fnSigs),
            xaCwhApplyDefs(
              xaAirLCwRewriteDefs(defs, head(sr), tail(sr), cmod, tfn, null),
              sqs,
              al_vec_ref(head(sr), 10n),
              null
            )
          ]
      );
      return cons(mapPut(head(res), 0n, xaAirLCwSetqMap(defs, sqs, new Map())), tail(res));
    }
  }
}

/**
 * True for a single return guard descriptor the inline accessor can test without trapping: none, or one descriptor
 * `xa-air-l-sacc-gk-ok-p` accepts.
 */
export function xaAirLSaccRgOkP(rgs: unknown): unknown {
  if ((rgs === null)) {
    return true;
  } else if ((!pairp(rgs))) {
    return null;
  } else if ((!(tail(rgs) === null))) {
    return null;
  } else {
    return xaAirLSaccGkOkP(head(rgs));
  }
}

/**
 * True for a field guard descriptor that the non-trapping test (`xa-air-l-emit-guard-test-br`) and the trapping guard
 * (`xa-air-l-emit-one-retguard-nonopt`) both lower to the accessor's own return check: an `h.is`-testable kind, `int`
 * or `num`, a boxed or raw struct, an ADT, a `pvec`, a tuple, a typed length-indexed vector, a singleton symbol, or a
 * nullable or union of such descriptors. An untestable kind name stays excluded (the two forms would disagree).
 */
export function xaAirLSaccGkOkP(gk: unknown): unknown {
  if (stringp(gk)) {
    return al_or(xaAirLGkIntP(gk), () => xaAirLKindTestableP(xaAirLGkExpand(gk)));
  } else if ((!pairp(gk))) {
    return null;
  } else if (al_truthy(xaAirLGkOrP(gk))) {
    return xaAirLSaccGksOkP(tail(gk));
  } else if (al_eq(head(gk), sym("opt"))) {
    return xaAirLSaccGkOkP(xaAirLGkOptInner(gk));
  } else {
    return (
      al_eq(head(gk), sym("struct"))
        ? true
        : (
          al_eq(head(gk), sym("raw-f64-struct"))
            ? true
            : (
              al_eq(head(gk), sym("raw-i64-struct"))
                ? true
                : (
                  al_eq(head(gk), sym("adt"))
                    ? true
                    : (
                      al_eq(head(gk), sym("pvec"))
                        ? true
                        : (al_eq(head(gk), sym("tup")) ? true : al_or(xaAirLGkTvecP(gk), () => xaAirLGkSymlitP(gk)))
                    )
                )
            )
        )
    );
  }
}

/** True when every member of a union guard's (proper) member list passes `xa-air-l-sacc-gk-ok-p`. */
export function xaAirLSaccGksOkP(ms: unknown): unknown {
  if ((ms === null)) {
    return true;
  } else if ((!pairp(ms))) {
    return null;
  } else if (al_truthy(xaAirLSaccGkOkP(head(ms)))) {
    return xaAirLSaccGksOkP(tail(ms));
  } else {
    return null;
  }
}

/**
 * Field slot `k` when the single-form body `body` of a one-parameter definition is `(vec-ref p k)` on its parameter
 * `p` (the builtin, unshadowed by a definition or the parameter of that name) with a fixnum literal `k`, else nil.
 */
export function xaAirLSaccBodySlot(params: unknown, body: unknown, fnSigs: unknown): unknown {
  if (((!pairp(params)) || (!(tail(params) === null)) || (!pairp(body)) || (!(tail(body) === null)))) {
    return null;
  } else {
    const e = head(body);
    if ((al_truthy(xaAirProperListP(e)) &&
      (xaListLen(e) === 3n) &&
      symbolp(head(e)) &&
      symbolp(nth(1n, e)) &&
      al_eq(nth(1n, e), head(params)) &&
      (!(al_eq(head(e), head(params)))) &&
      numberp(nth(2n, e)) &&
      (!(f64p(nth(2n, e)))) &&
      al_truthy(xaAirLFixnumFits(nth(2n, e))))) {
      const hn = symbolToString(head(e));
      if (((al_equal(hn, "vec-ref") && (!(al_truthy(xaSbHasP(hn, fnSigs))))) ||
        (al_truthy(xaBiAliasP(hn)) && al_equal(xaBiName(hn), "vec-ref")))) {
        return nth(2n, e);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Accessor descriptor `(k nf tag rguards)` of scanned definition `d`, or nil when it is not an inlinable boxed struct
 * field accessor (one struct parameter, `(vec-ref p k)` body with `1 <= k <= nf`, one pure return, no raw convention).
 */
export function xaAirLSaccEntry(d: unknown, fnSigs: unknown, cmod: unknown): unknown {
  const fname = nth(0n, d);
  const fhit = xaSbGet(fname, xaCmodXcmfuns(cmod));
  const ftypes = head(xaCmodTyptbl(cmod));
  const thit = ((ftypes === null) ? null : xaSbGet(fname, ftypes));
  const sig = xaSbGetVal(fname, fnSigs);
  const k = ((fhit === null) ? null : xaAirLSaccBodySlot(nth(2n, tail(fhit)), nth(3n, tail(fhit)), fnSigs));
  const pts = ((thit === null) ? null : head(tail(thit)));
  const desc = ((pairp(pts) && (tail(pts) === null)) ? xaAirLCmodStructRetGuard(head(pts), cmod) : null);
  if ((numberp(k) &&
    pairp(desc) &&
    al_eq(head(desc), sym("struct")) &&
    (k >= 1n) &&
    (k <= nth(1n, desc)) &&
    (nth(5n, d) === null) &&
    (xaListLen(nth(1n, d)) === 1n) &&
    al_equal(nth(2n, d), 1n) &&
    pairp(sig) &&
    (xaListLen(sig) <= 6n) &&
    al_equal(nth(1n, sig), 1n) &&
    al_equal(nth(2n, sig), 0n) &&
    (xaAirLNthOrNil(sig, 5n) === null) &&
    al_truthy(xaAirLSaccRgOkP(nth(7n, d))))) {
    return [k, nth(1n, desc), nth(2n, desc), nth(7n, d)];
  } else {
    return null;
  }
}

/** Mark the signature of every inlinable boxed struct field accessor among `defs` with its descriptor. */
export function xaAirLSaccSigs(defs: unknown, fnSigs: unknown, cmod: unknown): unknown {
  if ((defs === null)) {
    return fnSigs;
  } else {
    const e = xaAirLSaccEntry(head(defs), fnSigs, cmod);
    const nm = nth(0n, head(defs));
    const sig = ((e === null) ? null : xaSbGetVal(nm, fnSigs));
    return xaAirLSaccSigs(tail(defs), (
      (e === null)
        ? fnSigs
        : xaSbPut(
          nm,
          [
            nth(0n, sig),
            nth(1n, sig),
            nth(2n, sig),
            nth(3n, sig),
            xaAirLNthOrNil(sig, 4n),
            null,
            sym("sacc"),
            e
          ],
          fnSigs
        )
    ), cmod);
  }
}

/**
 * Add -O2 accessor descriptors to the `(fn-sigs defs)` scan result; unchanged without -O2 or types, and in
 * instrumented builds (`--trace`, `--profile`, `--check-contracts`), which keep every call as written.
 */
export function xaAirLSaccApply(sd: unknown, cmod: unknown): unknown {
  if (((!al_truthy(xaCmodO2P(cmod))) ||
    (xaCmodTyptbl(cmod) === null) ||
    (!(xaCmodTraceFn(cmod) === null)) ||
    al_truthy(xaCmodNoTypecheckP(cmod)) ||
    (!(xaCmodXcmprof(cmod) === null)) ||
    al_truthy(xaCmodContractsP(cmod)))) {
    return sd;
  } else {
    return [xaAirLSaccSigs(nth(1n, sd), nth(0n, sd), cmod), nth(1n, sd)];
  }
}

/**
 * Attach the `-O2` inter-procedural length facts (`bcetbl`, see `xa-o2-bce-rel-merge`) to the parameters of each
 * `def-` definition they hold for: `(range 0 MAX-FIXNUM)` on a parameter every call passes a non-negative fixnum,
 * `(len-is K)` on one every call passes exactly `K` elements, and one `(len-class "cI")` per group of parameters
 * every call passes equally long values. The facts reach the entry parameters and their `body_0` copies, and every
 * self call (the back edge into either) is one of the calls the analysis checked, so they hold on every entry.
 */
export function xaAirLBceApply(sd: unknown, cmod: unknown): unknown {
  const bt = (al_truthy(xaCmodO2P(cmod)) ? xaLintblBce(xaCmodLintbl(cmod)) : null);
  if ((bt === null)) {
    return sd;
  } else {
    return [nth(0n, sd), xaAirLBceDefs(nth(1n, sd), bt, null)];
  }
}

/** Rebuild every definition record that has a `bcetbl` entry. */
export function xaAirLBceDefs(defs: unknown, bt: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else {
    const d = head(defs);
    const ent = ((pairp(d) && stringp(nth(0n, d))) ? xaSbGetVal(nth(0n, d), bt) : null);
    return xaAirLBceDefs(tail(defs), bt, cons((pairp(ent) ? xaAirLBceDef(d, ent) : d), acc));
  }
}

/** One definition record with its parameter specs (slot 1) extended by entry `(ge0s lelens eqls lenks)`. */
export function xaAirLBceDef(d: unknown, ent: unknown): unknown {
  const groups = xaAirLBceClasses(nth(2n, ent), null);
  return cons(
    nth(0n, d),
    cons(xaAirLBceParams(nth(1n, d), nth(0n, ent), nth(3n, ent), groups, null), tail(tail(d)))
  );
}

/** Group the parameter names linked by equal-length pairs `prs` into disjoint, transitively closed classes. */
export function xaAirLBceClasses(prs: unknown, groups: unknown): unknown {
  if ((prs === null)) {
    return groups;
  } else {
    return xaAirLBceClasses(tail(prs), xaAirLBceLink(head(head(prs)), tail(head(prs)), groups));
  }
}

/** Merge the classes of names `a` and `b`. */
export function xaAirLBceLink(a: unknown, b: unknown, groups: unknown): unknown {
  const ga = xaAirLBceGroupOf(a, groups);
  const gb = xaAirLBceGroupOf(b, groups);
  if (((!(ga === null)) && al_equal(ga, gb))) {
    return groups;
  } else {
    return cons(
      xaAirH2lBceUnion(((ga === null) ? [a] : ga), ((gb === null) ? [b] : gb)),
      xaAirLBceDropGroups(groups, ga, gb, null)
    );
  }
}

/** The class containing `nm`, else nil. */
export function xaAirLBceGroupOf(nm: unknown, groups: unknown): unknown {
  if ((groups === null)) {
    return null;
  } else if (al_truthy(xaAirH2lBceMemP(nm, head(groups)))) {
    return head(groups);
  } else {
    return xaAirLBceGroupOf(nm, tail(groups));
  }
}

/** `groups` without classes `ga` and `gb`. */
export function xaAirLBceDropGroups(groups: unknown, ga: unknown, gb: unknown, acc: unknown): unknown {
  if ((groups === null)) {
    return reverse(acc);
  } else if ((al_equal(head(groups), ga) || al_equal(head(groups), gb))) {
    return xaAirLBceDropGroups(tail(groups), ga, gb, acc);
  } else {
    return xaAirLBceDropGroups(tail(groups), ga, gb, cons(head(groups), acc));
  }
}

/** Index of the class containing `nm` in `groups`, else nil. */
export function xaAirLBceGroupIdx(nm: unknown, groups: unknown, i: unknown): unknown {
  if ((groups === null)) {
    return null;
  } else if (al_truthy(xaAirH2lBceMemP(nm, head(groups)))) {
    return i;
  } else {
    return xaAirLBceGroupIdx(nm, tail(groups), al_wrap((i + 1n)));
  }
}

/** Value paired with name `nm` in an association list of `(name . value)` cells, else nil. */
export function xaAirLBceAssoc(nm: unknown, al: unknown): unknown {
  if ((al === null)) {
    return null;
  } else if (al_equal(head(head(al)), nm)) {
    return tail(head(al));
  } else {
    return xaAirLBceAssoc(nm, tail(al));
  }
}

/** Parameter specs `(name type facts)` with the facts of each name added. */
export function xaAirLBceParams(ps: unknown, ge0s: unknown, lenks: unknown, groups: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const pn = (pairp(p) ? xaAirIdentStr(nth(0n, p)) : null);
    const f0 = ((pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) ? nth(2n, p) : null);
    const lk = (stringp(pn) ? xaAirLBceAssoc(pn, lenks) : null);
    const gi = (stringp(pn) ? xaAirLBceGroupIdx(pn, groups, 0n) : null);
    const f1 = (
      (stringp(pn) && al_truthy(xaAirH2lBceMemP(pn, ge0s)))
        ? cons(["range", 0n, 1152921504606846975n], f0)
        : f0
    );
    const f2 = (numberp(lk) ? cons(["len-is", lk], f1) : f1);
    const f3 = (numberp(gi) ? cons(["len-class", ("c" + numberToString(gi))], f2) : f2);
    return xaAirLBceParams(tail(ps), ge0s, lenks, groups, cons(((al_eq(f3, f0) || (!pairp(tail(p)))) ? p : [nth(0n, p), nth(1n, p), f3]), acc));
  }
}

/**
 * Extract function definitions and top-level forms from a compiler module (`cmod`), append `xa_main`,
 * and resolve return arities.
 */
export function xaAirLScanCmod(cmod0: unknown, topFn: unknown, extSigs: unknown): unknown {
  const cmod = xaBorCmodWithExt(xaRecCmodAddPreds(xaRstlLowerCmod(cmod0)));
  const tfn = ((topFn === null) ? "xa_main" : ((stringp(topFn) && (al_len(topFn) > 0n)) ? topFn : (() => {
    const ts = xaAirIdentStr(topFn);
    if (stringp(ts)) {
      return ts;
    } else {
      return "xa_main";
    }
  })()));
  const tt = xaCmodTyptbl(cmod);
  const ftypes = ((tt === null) ? null : head(tt));
  const ffi = xaCmodFfi(cmod);
  const exts = (pairp(ffi) ? head(ffi) : null);
  const sigsSeed = xaAirLCmodAddExterns(exts, ((extSigs === null) ? new Map() : extSigs));
  const dr = xaAirLCmodScanDefsLoop(xaCmodXcmfunord(cmod), xaCmodXcmfuns(cmod), cmod, ftypes, xaCmodFncaps(cmod), xaCmodTraceFn(cmod), sigsSeed, null);
  if (al_truthy(xaAirErrP(dr))) {
    return dr;
  } else {
    const fnSigs0 = head(tail(dr));
    const defsRev = tail(tail(dr));
    const tops = xaCmodXcmtops(cmod);
    const sr = (
      (tops === null)
        ? xaAirOk(xaAirLResolveRetcnts(reverse(defsRev), fnSigs0))
        : xaAirLScanTopLoop(tops, fnSigs0, defsRev, null, tfn)
    );
    if (al_truthy(xaAirErrP(sr))) {
      return sr;
    } else {
      return xaAirOk(
        xaAirLLoopOptApply(xaAirLStdGetorApply(
          xaAirLSaccApply(xaAirLBceApply(xaAirLCwApply(tail(sr), cmod, tfn), cmod), cmod),
          cmod
        ), cmod)
      );
    }
  }
}

/**
 * Marks every definition of an `-O2` module for the AIR-L loop pass (field 14: `'acr-preempt` under preemptive ACR,
 * else `t`, wasm32 included via SIMD128); lowering turns it into function attributes.
 */
export function xaAirLLoopOptApply(sd: unknown, cmod: unknown): unknown {
  const lo0 = (
    al_truthy(xaCmodO2P(cmod))
      ? (al_truthy(xaCmodAcrPreemptP(cmod)) ? sym("acr-preempt") : true)
      : null
  );
  const lo = ((al_truthy(lo0) && al_truthy(xaCmodOptSizeP(cmod))) ? cons(sym("size"), lo0) : lo0);
  const fast = al_equal(xaCmodFpContractKey(cmod), "fp-contract=fast");
  if ((al_truthy(lo) || al_truthy(fast))) {
    return cons(
      nth(0n, sd),
      cons(
        xaAirLLoopOptDefs(nth(1n, sd), (al_truthy(fast) ? cons(sym("fp-contract-fast"), lo) : lo), null),
        tail(tail(sd))
      )
    );
  } else {
    return sd;
  }
}

/** Tail-recursive definition loop of xa-air-l-loop-opt-apply. */
export function xaAirLLoopOptDefs(defs: unknown, tag: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else {
    const d = head(defs);
    return xaAirLLoopOptDefs(tail(defs), tag, cons(append(xaDwsPad13(d, 0n, ((xaListLen(d) > 13n) ? nth(13n, d) : null), null), [tag]), acc));
  }
}

/**
 * Determine module-wide `pureclop` for `cmod` lowering: true when requested because the capability
 * checker (`xa-check-fn-caps-mod`) already validated per-function `!dyn` requirements, so the
 * per-function declared-caps test in `xa-air-l-pure-clo-ok-p` is authoritative even when the
 * module has escaping effectful closures (`" ?xe " = 1`).
 */
export function xaAirLCmodPureCloP(cmod: unknown, pureCloVerified: unknown): unknown {
  return al_bool((!(pureCloVerified === null)));
}

/**
 * Lower an entire compiler module (`cmod`) into a target-independent AIR-H module with converged
 * interprocedural effects.
 */
export function xaAirLLowerModCmodOpts(cmod: unknown, topFn: unknown, opts: unknown): unknown {
  const op = xaAirLCmodParseOpts(opts);
  const modName = nth(0n, op);
  const pureCloVerified = xaAirLCmodPureCloP(cmod, nth(1n, op));
  const extSigs = nth(2n, op);
  const mn = (() => {
    const s = xaAirIdentStr(modName);
    if (stringp(s)) {
      return s;
    } else {
      return "module";
    }
  })();
  const tfn = ((topFn === null) ? "xa_main" : ((stringp(topFn) && (al_len(topFn) > 0n)) ? topFn : (() => {
    const ts = xaAirIdentStr(topFn);
    if (stringp(ts)) {
      return ts;
    } else {
      return "xa_main";
    }
  })()));
  const sr = xaAirLScanCmod(cmod, tfn, extSigs);
  if (al_truthy(xaAirErrP(sr))) {
    return sr;
  } else {
    const fnSigs = nth(0n, tail(sr));
    const defs = nth(1n, tail(sr));
    const cbMap = xaFfiCollectCallbackMap(cmod);
    const hasCb = (al_bool((!(cbMap === null))) && al_bool((al_len(cbMap) > 0n)));
    const hasExt = al_or(xaAirLHasExternCSigsP(fnSigs), () => hasCb);
    const st0 = xaAirLMkSt(fnSigs, xaAirLCbDataTbl(cbMap), null, 0n);
    const st0a = xaAirLStSetOpts(st0, pureCloVerified, null, null, tfn);
    const lr = xaAirLLowerDefsLoop(defs, st0a, null);
    if (al_truthy(xaAirErrP(lr))) {
      return lr;
    } else {
      const fns0 = head(tail(lr));
      const data = tail(tail(lr));
      const fns = xaAirLTagModLocals(xaAirLFixEffectsOpts(fns0, null), cmod, tfn, cbMap);
      const mattrs = ["target-independent"];
      return xaAirOk(xaAirMkMod(mn, data, fns, mattrs));
    }
  }
}

/** Public API: lower module forms to AIR-H with a custom entry function name and pure-closure verification flag. */
export function xaAirLowerModFormsOpts(modName: unknown, forms: unknown, topFnName: unknown, pureCloVerified: unknown): unknown {
  return xaAirLowerModFormsExt(modName, forms, topFnName, pureCloVerified, null);
}

/** Public API: lower module forms to AIR-H with a custom entry function name. */
export function xaAirLowerModForms(modName: unknown, forms: unknown, topFnName: unknown): unknown {
  return xaAirLowerModFormsOpts(modName, forms, topFnName, null);
}

/** Public API: lower module forms to AIR-H using the default `xa_main` entry function name. */
export function xaAirLowerForms(modName: unknown, forms: unknown): unknown {
  return xaAirLowerModForms(modName, forms, "xa_main");
}

/** Public API: parse an ALIEN source string and lower it into an AIR-H module. */
export function xaAirLowerStr(modName: unknown, src: unknown): unknown {
  if ((!stringp(src))) {
    return xaAirErr("air-lower: expected string source");
  } else {
    const forms = xaStdParseLisp(src);
    return xaAirLowerForms(modName, forms);
  }
}

/** Public API: parse, lower to AIR-H, verify, and pretty-print the module as AIR text. */
export function xaAirLowerToText(modName: unknown, src: unknown): unknown {
  const lr = xaAirLowerStr(modName, src);
  if (al_truthy(xaAirErrP(lr))) {
    return lr;
  } else {
    const mod = tail(lr);
    const privP = xaAirVHasAttrP(xaAirModAttrs(mod), "privileged");
    const vr = xaAirVerifyModOpts(mod, privP);
    if ((head(vr) === null)) {
      return xaAirErr(xaAirLJoinErrs(nth(1n, vr), ""));
    } else {
      return xaAirOk(xaAirPrintMod(mod));
    }
  }
}

