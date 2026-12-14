// [Alien pure view (ts) | 196 fns, 0 structs | 0 effectful]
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_int(x: any): any { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
  if (typeof x === "bigint") return x;
  if (typeof x === "number") { if (!Number.isFinite(x)) throw new RangeError("int of a non-finite float"); return BigInt(Math.trunc(x)); }
  if (typeof x === "string") { const m = /^[ \t\n\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }
  throw new TypeError("int: unsupported operand");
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

/** Extract the first section tagged `tag` from an `(ev 1 ...)` evidence element, or nil. */
export function xavT2FindEvSec(ev: unknown, tag: string): unknown {
  if ((!(pairp(ev) && (xavListLen(ev) >= 2n) && al_equal(xavAirId(head(ev)), "ev")))) {
    return null;
  } else {
    return xavT2FindSecLoop(tail(tail(ev)), tag);
  }
}

/** Tail loop finding a section tagged `tag` in evidence sections `xs`. */
// local
function xavT2FindSecLoop(xs: unknown, tag: string): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if ((pairp(head(xs)) && al_equal(xavAirId(head(head(xs))), tag))) {
    return head(xs);
  } else {
    return xavT2FindSecLoop(tail(xs), tag);
  }
}

/** Extract the `(tier2-v1 ...)` section from an `(ev 1 ...)` evidence element, or nil. */
export function xavT2FindSection(ev: unknown): unknown {
  return xavT2FindEvSec(ev, "tier2-v1");
}

/** Extract the AIR function name from an `(ev 1 ... (air-fn NAME) ...)` evidence element, or nil. */
export function xavT2FindAirFnTag(ev: unknown): unknown {
  const s = xavT2FindEvSec(ev, "air-fn");
  if ((pairp(s) && (xavListLen(s) === 2n))) {
    return xavAirId(nth(1n, s));
  } else {
    return null;
  }
}

/** True when convention descriptor `conv` contains `tag`. */
export function xavT2ConvHasP(conv: unknown, tag: string): boolean {
  if ((conv === null)) {
    return null;
  } else if (pairp(conv)) {
    return al_or(xavT2ConvHasP(head(conv), tag), () => xavT2ConvHasP(tail(conv), tag));
  } else {
    return al_equal(xavAirId(conv), tag);
  }
}

/** True when representation `r` is SIMD (list `(vec ...)` or `"simd"`). */
// local
function xavT2RepSimdP(r: unknown): boolean {
  return ((pairp(r) && al_equal(xavAirId(head(r)), "vec")) || al_equal(xavAirId(r), "simd"));
}

/** True when representation `r` is scalar FP (`f64` or `f32`). */
// local
function xavT2RepFpP(r: unknown): boolean {
  const id = xavAirId(r);
  return (al_equal(id, "f64") || al_equal(id, "f32"));
}

/** True when any representation in `reps` is SIMD. */
// local
function xavT2AnySimdP(reps: unknown): boolean {
  if ((!pairp(reps))) {
    return null;
  } else if (al_truthy(xavT2RepSimdP(head(reps)))) {
    return true;
  } else {
    return xavT2AnySimdP(tail(reps));
  }
}

/** FP register name at index `fidx` for `arch` ("x64" or "a64"). */
// local
function xavT2FpRegName(arch: string, fidx: bigint): string {
  if (al_equal(arch, "a64")) {
    return ("d" + al_str(((fidx < 8n) ? fidx : al_wrap((fidx + 8n)))));
  } else {
    return ("xmm" + al_str(fidx));
  }
}

/** Independently recompute `(layout-rows . m-tier2)` for `arch`, convention `conv`, and parameter reps `preps`. */
export function xavT2RecomputeLayout(arch: string, conv: unknown, preps: unknown): unknown {
  const v2P = (
    al_truthy(xavT2ConvHasP(conv, "raw-f64-v2"))
      ? al_bool((!al_truthy(xavT2AnySimdP(preps))))
      : null
  );
  const a64P = al_equal(arch, "a64");
  const gcap = (al_truthy(a64P) ? 8n : 6n);
  const fcap = ((!al_truthy(v2P)) ? 8n : (al_truthy(a64P) ? 16n : 15n));
  return xavT2RecomputeLoop(arch, v2P, gcap, fcap, preps, 0n, 0n, 0n, 0n, 0n, null);
}

/** Tail loop for xav-t2-recompute-layout building `(POS REP CLASS LOC)` entries. */
// local
function xavT2RecomputeLoop(arch: string, v2P: boolean, gcap: bigint, fcap: bigint, reps: unknown, pos: bigint, gi: bigint, fi: bigint, t2: bigint, ei: bigint, acc: unknown): unknown {
  if ((!pairp(reps))) {
    return cons(reverse(acc), t2);
  } else {
    const r = head(reps);
    const simdP = xavT2RepSimdP(r);
    const fpP = xavT2RepFpP(r);
    if ((al_truthy(v2P) && al_truthy(fpP) && (fi < fcap))) {
      return xavT2RecomputeLoop(arch, v2P, gcap, fcap, tail(reps), al_wrap((pos + 1n)), gi, al_wrap((fi + 1n)), t2, ei, cons([pos, r, "fp", xavT2FpRegName(arch, fi)], acc));
    } else if ((al_truthy(v2P) && al_truthy(fpP) && (fi < 32n))) {
      return xavT2RecomputeLoop(arch, v2P, gcap, fcap, tail(reps), al_wrap((pos + 1n)), gi, al_wrap((fi + 1n)), al_wrap((t2 + 1n)), ei, cons([pos, r, "tier2", t2], acc));
    } else if ((al_truthy(v2P) && al_truthy(fpP))) {
      return xavT2RecomputeLoop(arch, v2P, gcap, fcap, tail(reps), al_wrap((pos + 1n)), gi, al_wrap((fi + 1n)), t2, ei, cons([pos, r, "boxed", null], acc));
    } else if (((!al_truthy(v2P)) && (al_truthy(fpP) || al_truthy(simdP)) && (fi < fcap))) {
      return xavT2RecomputeLoop(arch, v2P, gcap, fcap, tail(reps), al_wrap((pos + 1n)), gi, al_wrap((fi + 1n)), t2, ei, cons([pos, r, "fp", xavT2FpRegName(arch, fi)], acc));
    } else if (((!al_truthy(v2P)) && (al_truthy(fpP) || al_truthy(simdP)))) {
      return xavT2RecomputeLoop(arch, v2P, gcap, fcap, tail(reps), al_wrap((pos + 1n)), gi, al_wrap((fi + 1n)), t2, al_wrap((ei + (al_truthy(simdP) ? 2n : 1n))), cons([pos, r, "extra", [ei, (al_truthy(simdP) ? "simd" : "fp")]], acc));
    } else if ((gi < gcap)) {
      return xavT2RecomputeLoop(arch, v2P, gcap, fcap, tail(reps), al_wrap((pos + 1n)), al_wrap((gi + 1n)), fi, t2, ei, cons([pos, r, "gpr", gi], acc));
    } else {
      return xavT2RecomputeLoop(arch, v2P, gcap, fcap, tail(reps), al_wrap((pos + 1n)), al_wrap((gi + 1n)), fi, t2, al_wrap((ei + 1n)), cons([pos, r, "extra", [ei, "gpr"]], acc));
    }
  }
}

/** Compare two representation S-expressions (handles atoms and `(vec ...)` lists). */
// local
function xavT2RepEqP(a: unknown, b: unknown): boolean {
  if ((pairp(a) && pairp(b))) {
    return (al_truthy(xavT2RepEqP(head(a), head(b))) ? xavT2RepEqP(tail(a), tail(b)) : null);
  } else if ((pairp(a) || pairp(b))) {
    return null;
  } else {
    return al_equal(xavAirId(a), xavAirId(b));
  }
}

/** Compare two representation lists element-by-element. */
// local
function xavT2RepsEqP(xs: unknown, ys: unknown): boolean {
  if (((xs === null) && (ys === null))) {
    return true;
  } else if (((!pairp(xs)) || (!pairp(ys)))) {
    return null;
  } else if (al_truthy(xavT2RepEqP(head(xs), head(ys)))) {
    return xavT2RepsEqP(tail(xs), tail(ys));
  } else {
    return null;
  }
}

/** Compare one dumped layout row `(POS REP CLASS LOC)` against an expected recomputed row. */
// local
function xavT2RowEqP(got: unknown, exp: unknown): boolean {
  return (
    pairp(got)
      ? (
        (xavListLen(got) === 4n)
          ? (
            al_equal(nth(0n, got), nth(0n, exp))
              ? (
                al_truthy(xavT2RepEqP(nth(1n, got), nth(1n, exp)))
                  ? (
                    al_equal(xavAirId(nth(2n, got)), nth(2n, exp))
                      ? (() => {
                        const gl = nth(3n, got);
                        const el = nth(3n, exp);
                        if ((stringp(el) && al_equal(xavAirId(gl), el))) {
                          return true;
                        } else if ((al_truthy(fixnump(el)) && al_equal(gl, el))) {
                          return true;
                        } else if (((el === null) && (gl === null))) {
                          return true;
                        } else if ((pairp(el) &&
                          pairp(gl) &&
                          (xavListLen(gl) === 2n) &&
                          al_equal(nth(0n, gl), nth(0n, el)) &&
                          al_equal(xavAirId(nth(1n, gl)), nth(1n, el)))) {
                          return true;
                        } else {
                          return null;
                        }
                      })()
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** True when dumped layout row list `gots` matches recomputed rows `exps` entry for entry. */
// local
function xavT2LayoutEqP(gots: unknown, exps: unknown): boolean {
  if (((gots === null) && (exps === null))) {
    return true;
  } else if (((!pairp(gots)) || (!pairp(exps)))) {
    return null;
  } else if (al_truthy(xavT2RowEqP(head(gots), head(exps)))) {
    return xavT2LayoutEqP(tail(gots), tail(exps));
  } else {
    return null;
  }
}

/** 16-byte aligned Tier-2 stack reservation in bytes for `m` slots. */
export function xavT2Bytes(m: bigint): bigint {
  if ((m <= 0n)) {
    return 0n;
  } else {
    return al_wrap((al_wrap(al_div(al_wrap((al_wrap((m * 8n)) + 15n)), 16n)) * 16n));
  }
}

/** Extract `(attr abi VAL)` payload from an AIR-L S-expr instruction/terminator's trailing clauses, or nil. */
// local
function xavT2ClausesAbi(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if ((pairp(head(xs)) &&
    (xavListLen(head(xs)) >= 3n) &&
    al_equal(xavAirId(head(head(xs))), "attr") &&
    al_equal(xavAirId(nth(1n, head(xs))), "abi"))) {
    return nth(2n, head(xs));
  } else {
    return xavT2ClausesAbi(tail(xs));
  }
}

/** Collect all `(func ...)` forms from AIR-L module `lmod` in order. */
export function xavT2LmodFuncs(lmod: unknown): unknown {
  if ((!(pairp(lmod) && al_equal(xavAirId(head(lmod)), "air-module")))) {
    return null;
  } else {
    return xavT2LmodFuncsLoop(tail(tail(lmod)), null);
  }
}

/** Tail loop collecting `(func ...)` items from `items`. */
// local
function xavT2LmodFuncsLoop(items: unknown, acc: unknown): unknown {
  if ((!pairp(items))) {
    return reverse(acc);
  } else {
    const it = head(items);
    return xavT2LmodFuncsLoop(tail(items), ((pairp(it) && al_equal(xavAirId(head(it)), "func") && pairp(tail(it))) ? cons(it, acc) : acc));
  }
}

/** Build map `air-fn-name -> (func ...)` from list of AIR-L functions `afns`. */
// local
function xavT2AirFnMap(afns: unknown, acc: unknown): unknown {
  if ((!pairp(afns))) {
    return acc;
  } else {
    const it = head(afns);
    return xavT2AirFnMap(tail(afns), mapPut(acc, xavAirId(nth(1n, it)), it));
  }
}

/** Find matching `(func NAME ...)` form in AIR-L module `lmod` for MIR label `fn-name` (exact or `fn_` prefixed). */
export function xavT2FindAirFn(lmod: unknown, fnName: string): unknown {
  const afns = xavT2LmodFuncs(lmod);
  return xavT2FindFnLoop(afns, fnName);
}

/** Tail loop scanning `afns` for a `(func NAME ...)` matching `fn-name`. */
// local
function xavT2FindFnLoop(afns: unknown, fnName: string): unknown {
  if ((!pairp(afns))) {
    return null;
  } else {
    const it = head(afns);
    const nm = xavAirId(nth(1n, it));
    if ((al_equal(nm, fnName) || al_equal(("fn_" + nm), fnName))) {
      return it;
    } else {
      return xavT2FindFnLoop(tail(afns), fnName);
    }
  }
}

/**
 * Bind one MIR entry `fe` to its AIR-L function from `lmod` (using `(air-fn NAME)`, exact name, or positional `pos-afn`).
 * Returns `(values ok msg afn)`.
 */
// local
function xavT2BindOneAirFn(fe: readonly unknown[], fnName: string, afnMap: unknown, posAfn: unknown, hasLmod: boolean): unknown {
  if ((!al_truthy(hasLmod))) {
    return [true, "OK", null];
  } else {
    const ev = ((xavListLen(fe) === 7n) ? nth(6n, fe) : null);
    const tag = ((ev === null) ? null : xavT2FindAirFnTag(ev));
    const byTag = ((stringp(tag) && afnMap.has(tag)) ? (afnMap.get(tag) ?? null) : null);
    const byNm = (afnMap.has(fnName) ? (afnMap.get(fnName) ?? null) : (((al_len(fnName) > 3n) &&
      al_truthy(stringEqAt(fnName, 0n, "fn_")) &&
      afnMap.has(al_sub(fnName, 3n, al_len(fnName)))) ? (afnMap.get(al_sub(fnName, 3n, al_len(fnName))) ?? null) : null));
    if ((stringp(tag) && (byTag === null))) {
      return [null, (fnName + ": (air-fn " + tag + ") names unknown AIR-L function"), null];
    } else if (((!(byTag === null)) &&
      (!(posAfn === null)) &&
      (!(al_equal(xavAirId(nth(1n, byTag)), xavAirId(nth(1n, posAfn))))))) {
      return [null, (fnName + ": (air-fn " + tag + ") disagrees with positional AIR-L binding " + xavAirId(nth(1n, posAfn))), null];
    } else if ((!(byTag === null))) {
      return [true, "OK", byTag];
    } else if ((!(byNm === null))) {
      return [true, "OK", byNm];
    } else if ((!(posAfn === null))) {
      return [true, "OK", posAfn];
    } else {
      return [null, (fnName + ": no AIR-L function binding for MIR entry"), null];
    }
  }
}

/** Extract `(params-reps rets-reps fn-attrs blocks)` from a parsed AIR-L `(func NAME PARAMS -> RETS [ATTRS] BLOCKS...)`. */
export function xavT2AirFnParts(afn: unknown): unknown {
  if ((!(pairp(afn) && (xavListLen(afn) >= 5n)))) {
    return null;
  } else {
    const params = nth(2n, afn);
    const preps = xavT2ParamReps(params, null);
    const rreps = nth(4n, afn);
    const rest = tail(tail(tail(tail(tail(afn)))));
    const hasA = (pairp(rest) && (pairp(head(rest)) && al_equal(xavAirId(head(head(rest))), "attrs")));
    const attrs = (al_truthy(hasA) ? tail(head(rest)) : null);
    const blks = (al_truthy(hasA) ? tail(rest) : rest);
    return [preps, rreps, attrs, blks];
  }
}

/** Extract parameter rep types from AIR-L parameter list `((name type) ...)`. */
// local
function xavT2ParamReps(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xavT2ParamReps(tail(ps), cons(((pairp(p) && pairp(tail(p))) ? nth(1n, p) : "val"), acc));
  }
}

/** Derive convention list (`(raw-f64-v2 raw-mv)` / `(raw-f64-v2)` / `(raw-mv)` / `'legacy`) from AIR-L function attrs. */
// local
function xavT2AirConv(attrs: unknown): unknown {
  const c0 = (al_truthy(xavT2ConvHasP(attrs, "raw-mv")) ? ["raw-mv"] : null);
  const c1 = (al_truthy(xavT2ConvHasP(attrs, "raw-f64-v2")) ? cons("raw-f64-v2", c0) : c0);
  if ((c1 === null)) {
    return "legacy";
  } else {
    return c1;
  }
}

/** True when two convention descriptors represent the exact same subset of `{raw-f64-v2, raw-mv}`. */
// local
function xavT2ConvEqP(a: unknown, b: unknown): boolean {
  return (
    al_eq(xavT2ConvHasP(a, "raw-f64-v2"), xavT2ConvHasP(b, "raw-f64-v2")) &&
    al_eq(xavT2ConvHasP(a, "raw-mv"), xavT2ConvHasP(b, "raw-mv"))
  );
}

/** Extract destination binding rep types from an AIR-L `=` LHS: either `(v ty)` or `((v1 t1) (v2 t2) ...)`. */
// local
function xavT2LhsReps(lhs: unknown): unknown {
  if ((!pairp(lhs))) {
    return null;
  } else if (pairp(head(lhs))) {
    return xavT2ParamReps(lhs, null);
  } else if (pairp(tail(lhs))) {
    return [nth(1n, lhs)];
  } else {
    return null;
  }
}

/** Extract callee symbol name from an AIR-L call RHS `(call (sym NAME) ...)`, or nil. */
// local
function xavT2CallCallee(rhs: unknown): unknown {
  if ((pairp(rhs) &&
    pairp(tail(rhs)) &&
    pairp(nth(1n, rhs)) &&
    al_equal(xavAirId(head(nth(1n, rhs))), "sym") &&
    pairp(tail(nth(1n, rhs))))) {
    return xavAirId(nth(1n, nth(1n, rhs)));
  } else {
    return null;
  }
}

/** Verify AIR-L call-vs-callee `(abi ...)` agreement across every function in `lmod` (Sections 6.1 & 6.2). */
export function xavT2CheckAirAbiMod(lmod: unknown): [boolean, string] {
  const afns = xavT2LmodFuncs(lmod);
  if ((afns === null)) {
    return [true, "OK"];
  } else {
    const fmap = xavT2AirFnMap(afns, new Map());
    return xavT2CheckAirAbiFns(afns, fmap);
  }
}

/** Check all AIR-L functions in `afns` against callee map `fmap`. */
// local
function xavT2CheckAirAbiFns(afns: unknown, fmap: unknown): [boolean, string] {
  if ((!pairp(afns))) {
    return [true, "OK"];
  } else {
    const afn = head(afns);
    const fnm = xavAirId(nth(1n, afn));
    const parts = xavT2AirFnParts(afn);
    if ((parts === null)) {
      return xavT2CheckAirAbiFns(tail(afns), fmap);
    } else {
      const [ok, msg] = xavT2CheckAirAbiBlks(fnm, nth(3n, parts), fmap);
      if ((!al_truthy(ok))) {
        return [null, msg];
      } else {
        return xavT2CheckAirAbiFns(tail(afns), fmap);
      }
    }
  }
}

/** Check all blocks of `fnm` for AIR-L call-vs-callee `(abi ...)` agreement. */
// local
function xavT2CheckAirAbiBlks(fnm: string, blks: unknown, fmap: unknown): [boolean, string] {
  if ((!pairp(blks))) {
    return [true, "OK"];
  } else {
    const blk = head(blks);
    if ((!(pairp(blk) && al_equal(xavAirId(head(blk)), "block")))) {
      return xavT2CheckAirAbiBlks(fnm, tail(blks), fmap);
    } else {
      const b0 = tail(tail(tail(blk)));
      const body = ((pairp(b0) && pairp(head(b0)) && al_equal(xavAirId(head(head(b0))), "attrs")) ? tail(b0) : b0);
      const [ok, msg] = xavT2CheckAirAbiBody(fnm, body, fmap);
      if ((!al_truthy(ok))) {
        return [null, msg];
      } else {
        return xavT2CheckAirAbiBlks(fnm, tail(blks), fmap);
      }
    }
  }
}

/** Check every call/tailcall form in one AIR-L block body against `fmap` (fast symbol identity check before string alloc). */
// local
function xavT2CheckAirAbiBody(fnm: string, forms: unknown, fmap: unknown): [boolean, string] {
  if ((!pairp(forms))) {
    return [true, "OK"];
  } else {
    const f = head(forms);
    const fh = (pairp(f) ? head(f) : null);
    const isEq = (
      pairp(f) &&
      (
        (al_eq(fh, sym("=")) || (stringp(fh) && al_equal(fh, "="))) &&
        (pairp(tail(f)) && pairp(tail(tail(f))))
      )
    );
    const rhs = (al_truthy(isEq) ? nth(2n, f) : f);
    const rh = (pairp(rhs) ? head(rhs) : null);
    const isDir = (
      al_eq(rh, sym("call"))
        ? true
        : (
          al_eq(rh, sym("call.u"))
            ? true
            : (
              al_eq(rh, sym("tailcall"))
                ? true
                : (
                  al_eq(rh, sym("tailcall.u"))
                    ? true
                    : al_or(
                      (
                        stringp(rh)
                          ? (() => {
                            const op = stringDowncase(rh);
                            return (
                              al_equal(op, "call") ||
                              (al_equal(op, "call.u") || (al_equal(op, "tailcall") || al_equal(op, "tailcall.u")))
                            );
                          })()
                          : null
                      ),
                      () => (
                        symbolp(rh)
                          ? (
                            (!(rh === null))
                              ? (() => {
                                const s = al_str(rh);
                                return (
                                  (al_len(s) > 0n)
                                    ? (
                                      (al_at(s, 0n) <= 90n)
                                        ? (() => {
                                          const op = stringDowncase(s);
                                          return (
                                            al_equal(op, "call") ||
                                            (al_equal(op, "call.u") || (al_equal(op, "tailcall") || al_equal(op, "tailcall.u")))
                                          );
                                        })()
                                        : null
                                    )
                                    : null
                                );
                              })()
                              : null
                          )
                          : null
                      )
                    )
                )
            )
        )
    );
    const cname = (al_truthy(isDir) ? xavT2CallCallee(rhs) : null);
    if (((cname === null) || (!fmap.has(cname)))) {
      return xavT2CheckAirAbiBody(fnm, tail(forms), fmap);
    } else {
      const lhs = (al_truthy(isEq) ? nth(1n, f) : null);
      const cls = (al_truthy(isEq) ? tail(tail(tail(f))) : (pairp(f) ? tail(f) : null));
      const callee = (fmap.get(cname) ?? null);
      const cp = xavT2AirFnParts(callee);
      const fconv = xavT2AirConv(nth(2n, cp));
      const needP = al_bool((!(al_equal(fconv, "legacy"))));
      const abi = xavT2ClausesAbi(cls);
      if ((al_truthy(needP) && (abi === null))) {
        return [null, (fnm + ": call to " + cname + " missing required (abi ...) clause")];
      } else if (((!al_truthy(needP)) && (!(abi === null)))) {
        return [null, (fnm + ": unexpected (abi ...) clause on call to legacy callee " + cname)];
      } else if ((abi === null)) {
        return xavT2CheckAirAbiBody(fnm, tail(forms), fmap);
      } else if ((!(pairp(abi) &&
        (xavListLen(abi) === 3n) &&
        pairp(nth(1n, abi)) &&
        al_equal(xavAirId(head(nth(1n, abi))), "params") &&
        pairp(nth(2n, abi)) &&
        al_equal(xavAirId(head(nth(2n, abi))), "rets")))) {
        return [null, (fnm + ": malformed (abi ...) clause on call to " + cname)];
      } else if ((!(al_truthy(xavT2ConvEqP(nth(0n, abi), fconv))))) {
        return [null, (fnm + ": (abi ...) CONVS disagrees with callee " + cname + " header")];
      } else if ((!(al_truthy(xavT2RepsEqP(tail(nth(1n, abi)), nth(0n, cp)))))) {
        return [null, (fnm + ": (abi ...) param reps disagree with callee " + cname + " header")];
      } else if ((!(al_truthy(xavT2RepsEqP(tail(nth(2n, abi)), nth(1n, cp)))))) {
        return [null, (fnm + ": (abi ...) ret reps disagree with callee " + cname + " header")];
      } else if ((al_truthy(isEq) &&
        al_truthy(xavT2ConvHasP(fconv, "raw-mv")) &&
        (!(al_truthy(xavT2RepsEqP(xavT2LhsReps(lhs), nth(1n, cp))))))) {
        return [null, (fnm + ": raw-mv call destination reps disagree with callee " + cname + " return reps")];
      } else {
        return xavT2CheckAirAbiBody(fnm, tail(forms), fmap);
      }
    }
  }
}

/** Extract AIR-L operand identifier string (`var` symbol name or `"_imm"` for immediate forms). */
// local
function xavT2SexpOpVid(op: unknown): string {
  if (pairp(op)) {
    return "_imm";
  } else {
    return xavAirId(op);
  }
}

/** Map Tier-2 slot index `J -> AIR-VID` for a call's argument list `cargs` under recomputed layout `rows`. */
// local
function xavT2CallSlotVids(cargs: unknown, rows: unknown, acc: unknown): unknown {
  if (((!pairp(cargs)) || (!pairp(rows)))) {
    return acc;
  } else if (al_equal(nth(2n, head(rows)), "tier2")) {
    return xavT2CallSlotVids(tail(cargs), tail(rows), mapPut(acc, nth(3n, head(rows)), xavT2SexpOpVid(head(cargs))));
  } else {
    return xavT2CallSlotVids(tail(cargs), tail(rows), acc);
  }
}

/**
 * Scan AIR-L blocks for Tier-2 calls and forbidden Tier-2 tailcalls: `(call-specs max-m bad-tc-p)`, where each
 * call-spec is `(callee-name m-call slot-vid-map)`.
 */
export function xavT2ScanAirCalls(arch: string, blks: unknown, acc: unknown, maxm: bigint, badTc: boolean): unknown {
  if ((!pairp(blks))) {
    return [reverse(acc), maxm, badTc];
  } else {
    const blk = head(blks);
    if ((!(pairp(blk) && al_equal(xavAirId(head(blk)), "block")))) {
      return xavT2ScanAirCalls(arch, tail(blks), acc, maxm, badTc);
    } else {
      const b0 = tail(tail(tail(blk)));
      const body = ((pairp(b0) && pairp(head(b0)) && al_equal(xavAirId(head(head(b0))), "attrs")) ? tail(b0) : b0);
      const r = xavT2ScanAirBody(arch, body, acc, maxm, badTc);
      return xavT2ScanAirCalls(arch, tail(blks), nth(0n, r), nth(1n, r), nth(2n, r));
    }
  }
}

/** Scan one AIR-L block's instructions and terminator for `(attr abi ...)` Tier-2 calls/tailcalls. */
// local
function xavT2ScanAirBody(arch: string, forms: unknown, acc: unknown, maxm: bigint, badTc: boolean): unknown {
  if ((!pairp(forms))) {
    return [acc, maxm, badTc];
  } else {
    const f = head(forms);
    const isEq = (pairp(f) && (al_equal(xavAirId(head(f)), "=") && al_bool((xavListLen(f) >= 3n))));
    const rhs = (al_truthy(isEq) ? nth(2n, f) : f);
    const cls = (al_truthy(isEq) ? tail(tail(tail(f))) : (pairp(f) ? tail(f) : null));
    const op = (pairp(rhs) ? xavAirId(head(rhs)) : "");
    const abi = xavT2ClausesAbi(cls);
    if ((abi === null)) {
      return xavT2ScanAirBody(arch, tail(forms), acc, maxm, badTc);
    } else {
      const convs = (pairp(abi) ? nth(0n, abi) : null);
      const preps = (
        (pairp(abi) &&
          pairp(tail(abi)) &&
          pairp(nth(1n, abi)) &&
          al_equal(xavAirId(head(nth(1n, abi))), "params"))
          ? tail(nth(1n, abi))
          : null
      );
      const rc = xavT2RecomputeLayout(arch, convs, preps);
      const rows = head(rc);
      const m = tail(rc);
      if (((al_equal(op, "call") || al_equal(op, "call.u")) && (m > 0n))) {
        const cname = xavT2CallCallee(rhs);
        const cargs = ((pairp(rhs) && pairp(tail(rhs))) ? tail(tail(rhs)) : null);
        const svmap = xavT2CallSlotVids(cargs, rows, new Map());
        return xavT2ScanAirBody(arch, tail(forms), cons([((cname === null) ? "" : cname), m, svmap], acc), ((m > maxm) ? m : maxm), badTc);
      } else if (((al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) && (m > 0n))) {
        return xavT2ScanAirBody(arch, tail(forms), acc, maxm, true);
      } else {
        return xavT2ScanAirBody(arch, tail(forms), acc, maxm, badTc);
      }
    }
  }
}

/** True when AIR-L instruction stream contains any use of parameter name `pnm`. */
// local
function xavT2SexpHasIdP(x: unknown, pnm: string): boolean {
  if (pairp(x)) {
    return al_or(xavT2SexpHasIdP(head(x), pnm), () => xavT2SexpHasIdP(tail(x), pnm));
  } else {
    return al_equal(xavAirId(x), pnm);
  }
}

/** Build map `slot-j -> param-name` for all Tier-2 incoming params, and count live ones in `blks`. */
// local
function xavT2InParamInfo(params: unknown, rows: unknown, blks: unknown, slotM: unknown, pset: unknown, live: bigint): unknown {
  if (((!pairp(params)) || (!pairp(rows)))) {
    return [slotM, pset, live];
  } else {
    const pnm = (pairp(head(params)) ? xavAirId(head(head(params))) : "");
    const row = head(rows);
    const pset1 = ((al_len(pnm) > 0n) ? mapPut(pset, pnm, true) : pset);
    if (al_equal(nth(2n, row), "tier2")) {
      return xavT2InParamInfo(tail(params), tail(rows), blks, mapPut(slotM, nth(3n, row), pnm), pset1, (al_truthy(xavT2BlksUseP(blks, pnm)) ? al_wrap((live + 1n)) : live));
    } else {
      return xavT2InParamInfo(tail(params), tail(rows), blks, slotM, pset1, live);
    }
  }
}

/** True when any block body in `blks` references `pnm`. */
// local
function xavT2BlksUseP(blks: unknown, pnm: string): boolean {
  if ((!pairp(blks))) {
    return null;
  } else {
    const blk = head(blks);
    const b0 = ((pairp(blk) && (xavListLen(blk) >= 4n)) ? tail(tail(tail(blk))) : null);
    const body = ((pairp(b0) && pairp(head(b0)) && al_equal(xavAirId(head(head(b0))), "attrs")) ? tail(b0) : b0);
    if (al_truthy(xavT2SexpHasIdP(body, pnm))) {
      return true;
    } else {
      return xavT2BlksUseP(tail(blks), pnm);
    }
  }
}

/** Index of first call instruction (`bl`/`blr` on a64, op `9`/`59` on x64) in `imap`, or `n`. */
// local
function xavT2FirstCallIdx(arch: string, imap: unknown, i: bigint, n: bigint): bigint {
  if ((i >= n)) {
    return n;
  } else {
    const ins = al_vec_ref(imap, i);
    if (al_truthy((
      al_equal(arch, "a64")
        ? (pairp(ins) && (al_eq(head(ins), sym("bl")) || al_eq(head(ins), sym("blr"))))
        : (pairp(ins) && (al_equal(head(ins), 9n) || al_equal(head(ins), 59n)))
    ))) {
      return i;
    } else {
      return xavT2FirstCallIdx(arch, imap, al_wrap((i + 1n)), n);
    }
  }
}

/**
 * Destination register written by Tier-2 incoming load instruction `ins` for slot `j`, or -1 if `ins` is not a valid
 * load from `[fp + 16 + 8*j]`.
 */
// local
function xavT2InLoadDst(arch: string, ins: unknown, j: bigint): bigint {
  const want = al_wrap((16n + al_wrap((8n * j))));
  if (al_equal(arch, "a64")) {
    if ((pairp(ins) &&
      (al_eq(head(ins), sym("ldr-d")) || al_eq(head(ins), sym("ldr-x"))) &&
      (xavListLen(ins) >= 4n) &&
      al_equal(nth(2n, ins), 29n) &&
      al_equal(nth(3n, ins), want) &&
      al_truthy(fixnump(nth(1n, ins))))) {
      return nth(1n, ins);
    } else if ((pairp(ins) &&
      (al_eq(head(ins), sym("ldp-d-off")) || al_eq(head(ins), sym("ldp-off"))) &&
      (xavListLen(ins) >= 5n) &&
      al_equal(nth(3n, ins), 29n) &&
      al_truthy(fixnump(nth(4n, ins))))) {
      if (((nth(4n, ins) === al_wrap((j + 2n))) && al_truthy(fixnump(nth(1n, ins))))) {
        return nth(1n, ins);
      } else if (((al_wrap((nth(4n, ins) + 1n)) === al_wrap((j + 2n))) && al_truthy(fixnump(nth(2n, ins))))) {
        return nth(2n, ins);
      } else {
        return -1n;
      }
    } else {
      return -1n;
    }
  } else if ((pairp(ins) &&
    (al_equal(head(ins), 2n) || al_equal(head(ins), 95n)) &&
    (xavListLen(ins) >= 4n) &&
    al_equal(nth(2n, ins), 5n) &&
    al_equal(nth(3n, ins), want) &&
    al_truthy(fixnump(nth(1n, ins))))) {
    return nth(1n, ins);
  } else {
    return -1n;
  }
}

/** Return true when `xs` has at least `n` cons cells (O(n) without walking the entire tail). */
// local
function xavT2AtLeastP(xs: unknown, n: bigint): boolean {
  if ((n <= 0n)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else {
    return xavT2AtLeastP(tail(xs), al_wrap((n - 1n)));
  }
}

/**
 * Validate `(entry-copy START END (J AIR-VID MACH-IDX LOC) ...)` against `imap` and bound `slot-m`.
 * Returns `(values ok msg cdef-map)` where `cdef-map` maps `MACH-IDX -> (list (cons dst-reg air-vid) ...)`.
 */
// local
function xavT2CheckEntry(arch: string, fnName: string, ec: unknown, mIn: bigint, liveIn: bigint, slotM: unknown, imap: unknown): unknown {
  if ((!(pairp(ec) &&
    (xavListLen(ec) >= 3n) &&
    al_equal(xavAirId(head(ec)), "entry-copy") &&
    al_truthy(fixnump(nth(1n, ec))) &&
    al_truthy(fixnump(nth(2n, ec)))))) {
    return [null, (fnName + ": malformed tier2-v1 entry-copy clause"), new Map()];
  } else {
    const s0 = nth(1n, ec);
    const e0 = nth(2n, ec);
    const rows = tail(tail(tail(ec)));
    if (((mIn === 0n) && (!(rows === null)))) {
      return [null, (fnName + ": non-empty entry-copy for M-IN=0"), new Map()];
    } else if (((liveIn > 0n) && (xavListLen(rows) < liveIn))) {
      return [null, (fnName + ": missing Tier-2 entry-copy row for live incoming parameter"), new Map()];
    } else if (((mIn === 0n) && (rows === null))) {
      return [true, "OK", new Map()];
    } else {
      const n = al_len(imap);
      const firstCall = ((rows === null) ? n : xavT2FirstCallIdx(arch, imap, 0n, n));
      if (((!(rows === null)) && ((s0 < 0n) || (e0 > n) || (s0 > e0) || (e0 > firstCall)))) {
        return [null, (fnName + ": Tier-2 entry-copy range lies after first call or out of bounds"), new Map()];
      } else {
        const [ok, msg, seen, cdefs] = xavT2CheckEntryRows(arch, fnName, rows, s0, e0, mIn, slotM, imap, new Map(), new Map());
        if ((!al_truthy(ok))) {
          return [null, msg, cdefs];
        } else {
          const [ok2, msg2] = xavT2CheckNoStrayInLoads(arch, fnName, imap, 0n, n, s0, e0, mIn);
          return [ok2, msg2, cdefs];
        }
      }
    }
  }
}

/** Check every `(J AIR-VID MACH-IDX LOC)` row in `entry-copy`: in-range `J`, unique `J`, `AIR-VID` & `LOC` match. */
// local
function xavT2CheckEntryRows(arch: string, fnName: string, rows: unknown, s0: bigint, e0: bigint, mIn: bigint, slotM: unknown, imap: unknown, seen: unknown, cdefs: unknown): unknown {
  if ((!pairp(rows))) {
    return [true, "OK", seen, cdefs];
  } else {
    const r = head(rows);
    if ((!(pairp(r) &&
      (xavListLen(r) === 4n) &&
      al_truthy(fixnump(nth(0n, r))) &&
      al_truthy(fixnump(nth(2n, r))) &&
      al_truthy(fixnump(nth(3n, r)))))) {
      return [null, (fnName + ": malformed entry-copy row (expected (J AIR-VID MACH-IDX LOC))"), seen, cdefs];
    } else {
      const j = nth(0n, r);
      const vid = xavAirId(nth(1n, r));
      const idx = nth(2n, r);
      const loc = nth(3n, r);
      const dst = (((idx >= 0n) && (idx < al_len(imap))) ? xavT2InLoadDst(arch, al_vec_ref(imap, idx), j) : -1n);
      const expVid = (slotM.has(j) ? (slotM.get(j) ?? null) : null);
      if (((j < 0n) || (j >= mIn))) {
        return [null, (fnName + ": entry-copy slot out of range: " + al_str(j)), seen, cdefs];
      } else if (seen.has(j)) {
        return [null, (fnName + ": duplicate entry-copy row for slot " + al_str(j)), seen, cdefs];
      } else if ((stringp(expVid) && (!(al_equal(vid, expVid))))) {
        return [null, (fnName + ": entry-copy AIR-VID '" + vid + "' disagrees with layout param '" + expVid + "'"), seen, cdefs];
      } else if (((idx < s0) || (idx >= e0))) {
        return [null, (fnName + ": entry-copy load outside [START, END)"), seen, cdefs];
      } else if ((dst < 0n)) {
        return [null, (fnName + ": entry-copy instruction does not load [fp + 16 + 8*J] for slot " + al_str(j)), seen, cdefs];
      } else if ((!(dst === loc))) {
        return [null, (fnName + ": entry-copy LOC (" + al_str(loc) + ") disagrees with load destination (" + al_str(dst) + ")"), seen, cdefs];
      } else {
        const __th_1 = (cdefs.has(idx) ? (cdefs.get(idx) ?? null) : null);
        const __th_2 = cons(cons(dst, vid), __th_1);
        const __th_3 = mapPut(cdefs, idx, __th_2);
        return xavT2CheckEntryRows(arch, fnName, tail(rows), s0, e0, mIn, slotM, imap, mapPut(seen, j, true), __th_3);
      }
    }
  }
}

/** Reject any load from `[fp + 16, fp + 16 + 8*m-in)` outside `[s0, e0)`. */
// local
function xavT2CheckNoStrayInLoads(arch: string, fnName: string, imap: unknown, i: bigint, n: bigint, s0: bigint, e0: bigint, mIn: bigint): unknown {
  if (((mIn <= 0n) || (i >= n))) {
    return [true, "OK"];
  } else if (((i >= s0) && (i < e0))) {
    return xavT2CheckNoStrayInLoads(arch, fnName, imap, al_wrap((i + 1n)), n, s0, e0, mIn);
  } else {
    const ins = al_vec_ref(imap, i);
    const hi = al_wrap((16n + al_wrap((8n * mIn))));
    const hit = ((!pairp(ins)) ? null : (al_equal(arch, "a64") ? (() => {
      const op = head(ins);
      const w = xavA64LoadWidth(op);
      const di = xavA64DynIndex(ins);
      if (((w > 0n) && (di < 0n))) {
        const b = (
          (al_eq(op, sym("ldp-off")) ||
            al_eq(op, sym("ldp-post")) ||
            al_eq(op, sym("ldp-d-off")) ||
            al_eq(op, sym("ldp-q-off")))
            ? xavI3(ins)
            : xavI2(ins)
        );
        const lo = xavA64LoadOff(ins);
        return (al_equal(b, 29n) && (al_bool((lo < hi)) && al_bool((al_wrap((lo + w)) > 16n))));
      } else {
        return null;
      }
    })() : (() => {
      const [mk, base, disp, w] = xavAmirMemInfo(ins);
      return (
        (al_bool((mk === 1n)) || al_bool((mk === 2n))) &&
        (al_bool((base === 5n)) && (al_bool((disp < hi)) && al_bool((al_wrap((disp + w)) > 16n))))
      );
    })()));
    if (al_truthy(hit)) {
      return [null, (fnName + "@" + al_str(i) + ": Tier-2 incoming slot read outside entry-copy window")];
    } else {
      return xavT2CheckNoStrayInLoads(arch, fnName, imap, al_wrap((i + 1n)), n, s0, e0, mIn);
    }
  }
}

/**
 * Source register + class (`"fp"` or `"gpr"`) stored to outgoing Tier-2 slot `j` by `ins`, or nil if `ins` does not
 * store `[sp + 8*j]`.
 */
// local
function xavT2OutStoreSrc(arch: string, ins: unknown, j: bigint): unknown {
  const want = al_wrap((8n * j));
  if (al_equal(arch, "a64")) {
    if ((pairp(ins) &&
      al_eq(head(ins), sym("str-d")) &&
      (xavListLen(ins) >= 4n) &&
      al_equal(nth(2n, ins), 31n) &&
      al_equal(nth(3n, ins), want) &&
      al_truthy(fixnump(nth(1n, ins))))) {
      return cons("fp", nth(1n, ins));
    } else if ((pairp(ins) &&
      al_eq(head(ins), sym("str-x")) &&
      (xavListLen(ins) >= 4n) &&
      al_equal(nth(2n, ins), 31n) &&
      al_equal(nth(3n, ins), want) &&
      al_truthy(fixnump(nth(1n, ins))))) {
      return cons("gpr", nth(1n, ins));
    } else if ((pairp(ins) &&
      (al_eq(head(ins), sym("stp-d-off")) || al_eq(head(ins), sym("stp-off"))) &&
      (xavListLen(ins) >= 5n) &&
      al_equal(nth(3n, ins), 31n) &&
      al_truthy(fixnump(nth(4n, ins))))) {
      const cls = (al_eq(head(ins), sym("stp-d-off")) ? "fp" : "gpr");
      if (((nth(4n, ins) === j) && al_truthy(fixnump(nth(1n, ins))))) {
        return cons(cls, nth(1n, ins));
      } else if (((al_wrap((nth(4n, ins) + 1n)) === j) && al_truthy(fixnump(nth(2n, ins))))) {
        return cons(cls, nth(2n, ins));
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if ((pairp(ins) &&
    al_equal(head(ins), 96n) &&
    (xavListLen(ins) >= 4n) &&
    al_equal(nth(1n, ins), 4n) &&
    al_equal(nth(2n, ins), want) &&
    al_truthy(fixnump(nth(3n, ins))))) {
    return cons("fp", nth(3n, ins));
  } else if ((pairp(ins) &&
    al_equal(head(ins), 3n) &&
    (xavListLen(ins) >= 4n) &&
    al_equal(nth(1n, ins), 4n) &&
    al_equal(nth(2n, ins), want) &&
    al_truthy(fixnump(nth(3n, ins))))) {
    return cons("gpr", nth(3n, ins));
  } else {
    return null;
  }
}

/** True when machine instruction `ins` changes `sp` or transfers control between a Tier-2 store and its call. */
// local
function xavT2BarInstP(arch: string, ins: unknown): boolean {
  if ((!pairp(ins))) {
    return null;
  } else if (al_equal(arch, "a64")) {
    const op = head(ins);
    return (
      al_eq(op, sym("lbl")) ||
      (
        al_eq(op, sym("b")) ||
        (
          al_eq(op, sym("bcond")) ||
          (
            al_eq(op, sym("cbz")) ||
            (
              al_eq(op, sym("cbnz")) ||
              (
                al_eq(op, sym("tbz")) ||
                (
                  al_eq(op, sym("tbnz")) ||
                  (
                    al_eq(op, sym("bl")) ||
                    (
                      al_eq(op, sym("blr")) ||
                      (
                        al_eq(op, sym("br")) ||
                        (
                          al_eq(op, sym("ret")) ||
                          (
                            al_eq(op, sym("brk")) ||
                            (
                              al_eq(op, sym("stp-pre")) ||
                              (
                                al_eq(op, sym("ldp-post")) ||
                                (
                                  (
                                    al_eq(op, sym("sub-i")) ||
                                    (
                                      al_eq(op, sym("add-i")) ||
                                      (
                                        al_eq(op, sym("sub-i12")) ||
                                        (
                                          al_eq(op, sym("add-i12")) ||
                                          (
                                            al_eq(op, sym("sub-r")) ||
                                            (
                                              al_eq(op, sym("add-r")) ||
                                              (al_eq(op, sym("sub-ext")) || (al_eq(op, sym("add-ext")) || al_eq(op, sym("mov-rr"))))
                                            )
                                          )
                                        )
                                      )
                                    )
                                  ) &&
                                  (pairp(tail(ins)) && al_equal(nth(1n, ins), 31n))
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
  } else {
    const op = head(ins);
    return (
      al_equal(op, 0n)
        ? true
        : (
          al_equal(op, 5n)
            ? true
            : (
              al_equal(op, 6n)
                ? true
                : (
                  al_equal(op, 7n)
                    ? true
                    : (
                      al_equal(op, 8n)
                        ? true
                        : (
                          al_equal(op, 9n)
                            ? true
                            : (
                              al_equal(op, 18n)
                                ? true
                                : (
                                  al_equal(op, 19n)
                                    ? true
                                    : (
                                      al_equal(op, 20n)
                                        ? true
                                        : (
                                          al_equal(op, 21n)
                                            ? true
                                            : (
                                              al_equal(op, 59n)
                                                ? true
                                                : (
                                                  al_equal(op, 60n)
                                                    ? true
                                                    : (() => {
                                                      const [_rm, wm, _xr, _xw] = xavAmirRwMasks(ins);
                                                      return al_bool((!((wm & 16n) === 0n)));
                                                    })()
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

/** Check that no control-flow or `sp`-modifying instruction appears in `[lo, hi)` of `imap`. */
// local
function xavT2NoBarP(arch: string, imap: unknown, lo: bigint, hi: bigint): boolean {
  if ((lo >= hi)) {
    return true;
  } else if (al_truthy(xavT2BarInstP(arch, al_vec_ref(imap, lo)))) {
    return null;
  } else {
    return xavT2NoBarP(arch, imap, al_wrap((lo + 1n)), hi);
  }
}

/** Map x86-64 SysV ABI argument index `0..5` to physical register number (`rdi=7, rsi=6, rdx=2, rcx=1, r8=8, r9=9`). */
// local
function xavT2X64GprArg(i: bigint): bigint {
  if ((i === 0n)) {
    return 7n;
  } else if ((i === 1n)) {
    return 6n;
  } else if ((i === 2n)) {
    return 2n;
  } else if ((i === 3n)) {
    return 1n;
  } else if ((i === 4n)) {
    return 8n;
  } else {
    return 9n;
  }
}

/** Parse FP register number from `"xmmN"` or `"dN"`. */
// local
function xavT2FpRegNum(nm: string): bigint {
  const n = al_len(nm);
  if (((n > 3n) && al_truthy(stringEqAt(nm, 0n, "xmm")))) {
    return al_int(al_sub(nm, 3n, n));
  } else if (((n > 1n) && al_truthy(stringEqAt(nm, 0n, "d")))) {
    return al_int(al_sub(nm, 1n, n));
  } else {
    return -1n;
  }
}

/** Seed initial value-token map (`"g:R"` / `"f:R"` / `"m:DISP" -> token`) from entry register parameters and closure-self. */
// local
function xavT2SeedEntryTokens(arch: string, params: unknown, rows: unknown, acc: unknown): unknown {
  if (((!pairp(params)) || (!pairp(rows)))) {
    const ck = (al_equal(arch, "a64") ? "g:9" : "g:10");
    if (acc.has(ck)) {
      return acc;
    } else {
      return mapPut(acc, ck, "clo:self");
    }
  } else {
    const pnm = (pairp(head(params)) ? xavAirId(head(head(params))) : "");
    const row = head(rows);
    const cls = nth(2n, row);
    const loc = nth(3n, row);
    const tok = ("param:" + pnm);
    if ((al_equal(cls, "gpr") && al_truthy(fixnump(loc)))) {
      const r = (al_equal(arch, "a64") ? loc : xavT2X64GprArg(loc));
      return xavT2SeedEntryTokens(arch, tail(params), tail(rows), mapPut(acc, ("g:" + al_str(r)), tok));
    } else if ((al_equal(cls, "fp") && stringp(loc))) {
      const r = xavT2FpRegNum(loc);
      return xavT2SeedEntryTokens(arch, tail(params), tail(rows), ((r >= 0n) ? mapPut(acc, ("f:" + al_str(r)), tok) : acc));
    } else if ((al_equal(cls, "extra") && pairp(loc) && al_truthy(fixnump(head(loc))))) {
      const off = al_wrap((512n + al_wrap((8n * head(loc)))));
      return xavT2SeedEntryTokens(arch, tail(params), tail(rows), mapPut(acc, ("tc:" + al_str(off)), tok));
    } else {
      return xavT2SeedEntryTokens(arch, tail(params), tail(rows), acc);
    }
  }
}

/** Apply `cdefs` bindings at `idx` (list of `(dst-reg . vid)`) onto token map `tmap` for `ins`. */
// local
function xavT2ApplyCdefs(arch: string, ins: unknown, binds: unknown, tmap: unknown): unknown {
  if ((!pairp(binds))) {
    return tmap;
  } else {
    const b = head(binds);
    const r = head(b);
    const vid = tail(b);
    const fpP = (
      al_equal(arch, "a64")
        ? (pairp(ins) && (al_eq(head(ins), sym("ldr-d")) || al_eq(head(ins), sym("ldp-d-off"))))
        : (pairp(ins) && al_equal(head(ins), 95n))
    );
    const k = ((al_truthy(fpP) ? "f:" : "g:") + al_str(r));
    return xavT2ApplyCdefs(arch, ins, tail(binds), mapPut(tmap, k, ("param:" + vid)));
  }
}

/** True when token key `k` names an ABI callee-saved register on `arch` (x64: rbx/rbp/r12..r15; a64: x19..x29/d8..d15). */
// local
function xavT2CalleeSavedKeyP(arch: string, k: string): boolean {
  if (al_equal(arch, "a64")) {
    if (((al_len(k) > 2n) && al_truthy(stringEqAt(k, 0n, "g:")))) {
      const r = al_int(al_sub(k, 2n, al_len(k)));
      return (al_bool((r >= 19n)) && al_bool((r <= 29n)));
    } else if (((al_len(k) > 2n) && al_truthy(stringEqAt(k, 0n, "f:")))) {
      const r = al_int(al_sub(k, 2n, al_len(k)));
      return (al_bool((r >= 8n)) && al_bool((r <= 15n)));
    } else {
      return null;
    }
  } else if (((al_len(k) > 2n) && al_truthy(stringEqAt(k, 0n, "g:")))) {
    const r = al_int(al_sub(k, 2n, al_len(k)));
    return (al_bool((r === 3n)) || (al_bool((r === 5n)) || (al_bool((r >= 12n)) && al_bool((r <= 15n)))));
  } else {
    return null;
  }
}

/**
 * Clear volatile register keys and all `"tc:*"` keys across a call, keeping frame spill slots (`"m:*"`),
 * call counters (`"cc:*"`/`"rcc:*"`), `"sp"`, `"f64clean"`, and ABI callee-saved registers.
 */
// local
function xavT2KeepCallTokens(arch: string, ks: unknown, tmap: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return acc;
  } else {
    const k = head(ks);
    return xavT2KeepCallTokens(arch, tail(ks), tmap, (
      (stringp(k) &&
        (((al_len(k) >= 2n) && al_truthy(stringEqAt(k, 0n, "m:"))) ||
          al_truthy(xavT2CcKeyP(k)) ||
          al_truthy(xavT2UsKeyP(k)) ||
          al_equal(k, "sp") ||
          al_equal(k, "f64clean") ||
          al_truthy(xavT2CalleeSavedKeyP(arch, k))))
        ? mapPut(acc, k, (tmap.get(k) ?? null))
        : acc
    ));
  }
}

/** Remove every `<pfx><DISP>` key in `tmap` whose 8-byte interval `[DISP, DISP+8)` overlaps `[lo, hi)`. */
// local
function xavT2DropPfxOverlap(ks: unknown, pfx: string, plen: bigint, lo: bigint, hi: bigint, tmap: unknown): unknown {
  if ((!pairp(ks))) {
    return tmap;
  } else {
    const k = head(ks);
    if ((stringp(k) && (al_len(k) > plen) && al_truthy(stringEqAt(k, 0n, pfx)))) {
      const d = al_int(al_sub(k, plen, al_len(k)));
      if (((d < hi) && (lo < al_wrap((d + 8n))))) {
        return xavT2DropPfxOverlap(tail(ks), pfx, plen, lo, hi, mapDel(tmap, k));
      } else {
        return xavT2DropPfxOverlap(tail(ks), pfx, plen, lo, hi, tmap);
      }
    } else {
      return xavT2DropPfxOverlap(tail(ks), pfx, plen, lo, hi, tmap);
    }
  }
}

/** Remove every `"m:DISP"` key in `tmap` whose 8-byte interval `[DISP, DISP+8)` overlaps `[lo, hi)`. */
// local
function xavT2DropMemOverlap(ks: unknown, lo: bigint, hi: bigint, tmap: unknown): unknown {
  return xavT2DropPfxOverlap(ks, "m:", 2n, lo, hi, tmap);
}

/** Remove every `"tc:OFF"` key in `tmap` whose 8-byte interval `[OFF, OFF+8)` overlaps `[lo, hi)`. */
// local
function xavT2DropTcOverlap(ks: unknown, lo: bigint, hi: bigint, tmap: unknown): unknown {
  return xavT2DropPfxOverlap(ks, "tc:", 3n, lo, hi, tmap);
}

/** Remove all `"m:*"` keys from `tmap` when an aliased or unknown-base store may clobber frame spill slots. */
// local
function xavT2DropAllMem(ks: unknown, tmap: unknown): unknown {
  if ((!pairp(ks))) {
    return tmap;
  } else {
    const k = head(ks);
    if ((stringp(k) && (al_len(k) > 2n) && al_truthy(stringEqAt(k, 0n, "m:")))) {
      return xavT2DropAllMem(tail(ks), mapDel(tmap, k));
    } else {
      return xavT2DropAllMem(tail(ks), tmap);
    }
  }
}

/** Remove all `"tc:*"` keys from `tmap` when a TC-derived store may clobber TC extra-arg slots. */
// local
function xavT2DropAllTc(ks: unknown, tmap: unknown): unknown {
  if ((!pairp(ks))) {
    return tmap;
  } else {
    const k = head(ks);
    if ((stringp(k) && (al_len(k) > 3n) && al_truthy(stringEqAt(k, 0n, "tc:")))) {
      return xavT2DropAllTc(tail(ks), mapDel(tmap, k));
    } else {
      return xavT2DropAllTc(tail(ks), tmap);
    }
  }
}

/**
 * Filter `tmap` across a catch-unwind edge: keep only frame spills (`"m:*"`), `"sp"`, `"f64clean"`, and call counters
 * (`"cc:*"`/`"rcc:*"`); drop all registers, `"tc:*"`, and `"hclean"` (callee may have mutated the heap before unwinding).
 */
// local
function xavT2CatchKeepTokens(ks: unknown, tmap: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return acc;
  } else {
    const k = head(ks);
    return xavT2CatchKeepTokens(tail(ks), tmap, (
      (stringp(k) &&
        (((al_len(k) >= 2n) && al_truthy(stringEqAt(k, 0n, "m:"))) ||
          al_truthy(xavT2CcKeyP(k)) ||
          al_truthy(xavT2UsKeyP(k)) ||
          al_equal(k, "sp") ||
          al_equal(k, "f64clean")))
        ? mapPut(acc, k, (tmap.get(k) ?? null))
        : acc
    ));
  }
}

/** Stringify a label operand safely (handles symbols, strings, and numeric local labels without crashing `cat`). */
// local
function xavT2LblStr(x: unknown): string {
  const id = xavAirId(x);
  if (stringp(id)) {
    return id;
  } else {
    return al_str(x);
  }
}

/** Parse `"fp:DISP"` token into integer `DISP`, or return `nil`. */
// local
function xavT2ParseFpOff(tok: unknown): unknown {
  if ((stringp(tok) && (al_len(tok) > 3n) && al_truthy(stringEqAt(tok, 0n, "fp:")))) {
    return al_int(al_sub(tok, 3n, al_len(tok)));
  } else {
    return null;
  }
}

/** True when `imap` at index `i` is an x86-64 epilogue `mov rsp, rbp; pop rbp; ret/jmp`. */
// local
function xavT2X64EpiP(imap: unknown, i: bigint, n: bigint): boolean {
  return (
    (al_wrap((i + 2n)) < n)
      ? (
        al_equal(al_vec_ref(imap, i), [1n, 4n, 5n])
          ? (
            al_equal(al_vec_ref(imap, al_wrap((i + 1n))), [19n, 5n])
              ? (() => {
                const t2 = al_vec_ref(imap, al_wrap((i + 2n)));
                return (pairp(t2) && (al_equal(head(t2), 21n) || (al_equal(head(t2), 7n) || al_equal(head(t2), 60n))));
              })()
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Prove constant `sp = fp + pro-sp` at every label/branch/call across `imap[0..n)` (allowing balanced intra-block
 * AArch64 scratch-spill `sub-i/add-i 31 31 K` pairs), or return `nil` on any unbalanced or unknown `sp`/`fp` write.
 */
// local
function xavT2ProveFrameSp(arch: string, imap: unknown, i: bigint, n: bigint, proSp: unknown, curSp: unknown, inPro: boolean, seenBp: boolean): unknown {
  if ((i >= n)) {
    if ((al_truthy(seenBp) && al_truthy(fixnump(proSp)) && (curSp === proSp))) {
      return proSp;
    } else {
      return null;
    }
  } else {
    const ins = al_vec_ref(imap, i);
    const op = (pairp(ins) ? head(ins) : null);
    if (al_equal(arch, "a64")) {
      if (al_equal(ins, [sym("mov-rr"), 29n, 31n])) {
        if ((al_truthy(inPro) && (!al_truthy(seenBp)))) {
          return xavT2ProveFrameSp(arch, imap, al_wrap((i + 1n)), n, 0n, 0n, true, true);
        } else {
          return null;
        }
      } else if ((al_eq(op, sym("sub-i")) &&
        (xavListLen(ins) >= 4n) &&
        al_equal(nth(1n, ins), 31n) &&
        al_equal(nth(2n, ins), 31n) &&
        al_truthy(fixnump(nth(3n, ins))))) {
        if ((!(al_truthy(seenBp) && al_truthy(fixnump(proSp))))) {
          return null;
        } else if (al_truthy(inPro)) {
          const ns = al_wrap((proSp - nth(3n, ins)));
          return xavT2ProveFrameSp(arch, imap, al_wrap((i + 1n)), n, ns, ns, true, true);
        } else {
          return xavT2ProveFrameSp(arch, imap, al_wrap((i + 1n)), n, proSp, al_wrap((curSp - nth(3n, ins))), null, true);
        }
      } else if ((al_eq(op, sym("add-i")) &&
        (xavListLen(ins) >= 4n) &&
        al_equal(nth(1n, ins), 31n) &&
        al_equal(nth(2n, ins), 31n) &&
        al_truthy(fixnump(nth(3n, ins))))) {
        if ((al_truthy(seenBp) && al_truthy(fixnump(proSp)) && (!al_truthy(inPro)))) {
          return xavT2ProveFrameSp(arch, imap, al_wrap((i + 1n)), n, proSp, al_wrap((curSp + nth(3n, ins))), null, true);
        } else {
          return null;
        }
      } else if ((al_equal(ins, [sym("mov-rr"), 31n, 29n]) &&
        (al_wrap((i + 1n)) < n) &&
        al_equal(al_vec_ref(imap, al_wrap((i + 1n))), [sym("ldp-post"), 29n, 30n, 31n, 2n]))) {
        return xavT2ProveFrameSp(arch, imap, al_wrap((i + 2n)), n, proSp, proSp, null, seenBp);
      } else if ((al_truthy(seenBp) &&
        (((al_eq(op, sym("sub-i")) ||
              al_eq(op, sym("add-i")) ||
              al_eq(op, sym("sub-r")) ||
              al_eq(op, sym("add-r")) ||
              al_eq(op, sym("mov-rr"))) &&
            pairp(tail(ins)) &&
            (al_equal(nth(1n, ins), 31n) || al_equal(nth(1n, ins), 29n))) ||
          al_eq(op, sym("stp-pre")) ||
          al_eq(op, sym("ldp-post"))))) {
        return null;
      } else {
        const cf = (
          al_bool((i > 0n)) &&
          (
            al_eq(op, sym("lbl")) ||
            (
              al_eq(op, sym("b")) ||
              (
                al_eq(op, sym("bcond")) ||
                (
                  al_eq(op, sym("cbz")) ||
                  (
                    al_eq(op, sym("cbnz")) ||
                    (
                      al_eq(op, sym("tbz")) ||
                      (al_eq(op, sym("tbnz")) || (al_eq(op, sym("bl")) || al_eq(op, sym("blr"))))
                    )
                  )
                )
              )
            )
          )
        );
        if ((al_truthy(seenBp) && al_truthy(cf) && al_truthy(fixnump(proSp)) && (!(curSp === proSp)))) {
          return null;
        } else {
          return xavT2ProveFrameSp(arch, imap, al_wrap((i + 1n)), n, proSp, curSp, (al_truthy(inPro) ? (al_bool((!al_truthy(seenBp))) || al_bool((!al_truthy(cf)))) : null), seenBp);
        }
      }
    } else if (al_equal(ins, [1n, 5n, 4n])) {
      if ((al_truthy(inPro) && (!al_truthy(seenBp)))) {
        return xavT2ProveFrameSp(arch, imap, al_wrap((i + 1n)), n, 0n, 0n, true, true);
      } else {
        return null;
      }
    } else if (((al_equal(op, 20n) || al_equal(op, 18n)) &&
      al_truthy(inPro) &&
      al_truthy(seenBp) &&
      al_truthy(fixnump(proSp)))) {
      const ns = al_wrap((proSp - 8n));
      return xavT2ProveFrameSp(arch, imap, al_wrap((i + 1n)), n, ns, ns, true, true);
    } else if ((al_equal(op, 12n) &&
      (xavListLen(ins) >= 3n) &&
      al_equal(nth(1n, ins), 4n) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      if ((al_truthy(inPro) && al_truthy(seenBp) && al_truthy(fixnump(proSp)))) {
        const ns = al_wrap((proSp - nth(2n, ins)));
        return xavT2ProveFrameSp(arch, imap, al_wrap((i + 1n)), n, ns, ns, true, true);
      } else {
        return null;
      }
    } else if (al_truthy(xavT2X64EpiP(imap, i, n))) {
      return xavT2ProveFrameSp(arch, imap, al_wrap((i + 2n)), n, proSp, proSp, null, seenBp);
    } else if ((al_truthy(seenBp) &&
      (al_equal(op, 18n) ||
        al_equal(op, 19n) ||
        al_equal(op, 20n) ||
        al_truthy((() => {
          const [_rm, wm, _xr, _xw] = xavAmirRwMasks(ins);
          return al_bool((!((wm & 48n) === 0n)));
        })())))) {
      return null;
    } else {
      const pro1 = (
        al_truthy(inPro)
          ? (
            al_bool((!al_truthy(seenBp))) ||
            al_bool((!((i > 0n) &&
              (al_equal(op, 0n) ||
                al_equal(op, 5n) ||
                al_equal(op, 7n) ||
                al_equal(op, 9n) ||
                al_equal(op, 59n)))))
          )
          : null
      );
      return xavT2ProveFrameSp(arch, imap, al_wrap((i + 1n)), n, proSp, curSp, pro1, seenBp);
    }
  }
}

/** Build `MIR-label -> AIR-fn-name` map across `fents` from each entry's `(ev 1 (air-fn ...) ...)` tag. */
// local
function xavT2LblToAirMap(fents: unknown, acc: unknown): unknown {
  if ((!pairp(fents))) {
    return acc;
  } else {
    const fe = head(fents);
    const lbl = ((pairp(fe) && stringp(nth(0n, fe))) ? nth(0n, fe) : null);
    const anm = ((pairp(fe) && (xavListLen(fe) >= 7n)) ? xavT2FindAirFnTag(nth(6n, fe)) : null);
    return xavT2LblToAirMap(tail(fents), ((stringp(lbl) && stringp(anm)) ? mapPut(acc, lbl, anm) : acc));
  }
}

/**
 * Update token map across a direct or indirect call: drop volatile regs, `tc:*`, and `hclean` (except for pure
 * runtime `rt_f64_unbox`), keep `m:*`/`cc:*`/`rcc:*`/`sp`/callee-saved, model runtime `rt_f64_unbox(arg0)` as
 * `(load <arg0> 3)`, bind `f:0`/`g:0` to `"call:C#K"` for user AIR calls resolved via `lbl-to-air` (`"cc:C"`), and
 * isolate runtime symbols in `"rtcall:T#K"` / `"rcc:T"` so they never collide with user AIR call ordinals.
 */
// local
function xavT2StepCallTok(arch: string, tgt: unknown, lblToAir: unknown, idx: bigint, tmap: unknown): unknown {
  if ((al_equal(arch, "x64") &&
    stringp(tgt) &&
    (!lblToAir.has(tgt)) &&
    al_equal(tgt, "rt_x64_wr_slow"))) {
    return mapPut(mapDel(tmap, "g:11"), "g:10", ("inst:" + al_str(idx)));
  } else {
    const t1 = xavT2KeepCallTokens(arch, mapKeys(tmap), tmap, new Map());
    if ((!stringp(tgt))) {
      return t1;
    } else if (((!lblToAir.has(tgt)) && al_equal(tgt, "rt_f64_unbox"))) {
      const t1c = (tmap.has("hclean") ? mapPut(t1, "hclean", "1") : t1);
      const a0k = (al_equal(arch, "a64") ? "g:0" : "g:7");
      const a0t = (tmap.has(a0k) ? (tmap.get(a0k) ?? null) : null);
      if (stringp(a0t)) {
        return mapPut(t1c, "f:0", ("(load " + a0t + " 3)"));
      } else {
        const ck = "rcc:rt_f64_unbox";
        const k = (t1c.has(ck) ? (t1c.get(ck) ?? null) : 0n);
        if (al_truthy(fixnump(k))) {
          const ctok = ("rtcall:rt_f64_unbox#" + al_str(k));
          return mapPut(mapPut(mapPut(t1c, ck, al_wrap((k + 1n))), "f:0", ctok), "g:0", ctok);
        } else {
          const itok = ("inst:" + al_str(idx));
          return mapPut(mapPut(mapPut(t1c, ck, "?"), "f:0", itok), "g:0", itok);
        }
      }
    } else {
      const isAir = al_bool(lblToAir.has(tgt));
      const t1a = (
        ((!al_truthy(isAir)) && al_equal(tgt, "rt_w1d_vec_writable") && tmap.has("hclean"))
          ? mapPut(t1, "hclean", "1")
          : t1
      );
      const cname = (al_truthy(isAir) ? (lblToAir.get(tgt) ?? null) : tgt);
      const ck = ((al_truthy(isAir) ? "cc:" : "rcc:") + cname);
      const pfx = (al_truthy(isAir) ? "call:" : "rtcall:");
      const k = (t1a.has(ck) ? (t1a.get(ck) ?? null) : 0n);
      const uk = ("us:" + cname);
      const me = al_str(idx);
      const pvU = al_map_get_or(t1a, uk, null);
      const nu = ((pvU === null) ? me : (al_equal(pvU, me) ? me : "!"));
      const t1u = (al_truthy(isAir) ? mapPut(t1a, uk, nu) : t1a);
      if (al_truthy(fixnump(k))) {
        const ctok = (pfx + cname + "#" + al_str(k));
        return mapPut(mapPut(mapPut(t1u, ck, al_wrap((k + 1n))), "f:0", ctok), "g:0", ctok);
      } else if ((al_truthy(isAir) && al_equal(nu, me))) {
        const ctok = ("call:" + cname + "#0");
        const t1b = xavT2DropTokSub(mapKeys(t1u), ctok, t1u);
        return mapPut(mapPut(mapPut(t1b, ck, "?"), "f:0", ctok), "g:0", ctok);
      } else {
        const itok = ("inst:" + al_str(idx));
        return mapPut(mapPut(mapPut(t1u, ck, "?"), "f:0", itok), "g:0", itok);
      }
    }
  }
}

/** Decode ARM64 8-bit VFP `fmov` immediate `imm8` into its exact 64-bit IEEE-754 decimal bit string. */
// local
function xavT2A64FmovImm8Str(imm8: bigint): string {
  const sgn = ((imm8 >> 7n) & 1n);
  const b6 = ((imm8 >> 6n) & 1n);
  const nb6 = al_wrap((1n - b6));
  const e10 = ((imm8 >> 4n) & 3n);
  const exp11 = (al_wrap((nb6 << 10n)) | (al_wrap((((b6 === 1n) ? 255n : 0n) << 2n)) | e10));
  const mant = (imm8 & 15n);
  const p48 = 281474976710656n;
  const p52 = 4503599627370496n;
  const mag = ((exp11 * p52) + (mant * p48));
  return al_str(((sgn === 0n) ? mag : (mag - 18446744073709551616n)));
}

/** Lexicographical `<` on two strings (for canonical commutative expression tokens). */
// local
function xavT2StrLtP(a: string, b: string): boolean {
  return xavT2StrLtLoop(a, b, 0n, al_len(a), al_len(b));
}

/** Tail loop for xav-t2-str-lt-p. */
// local
function xavT2StrLtLoop(a: string, b: string, i: bigint, na: bigint, nb: bigint): boolean {
  if ((i >= na)) {
    return al_bool((na < nb));
  } else if ((i >= nb)) {
    return null;
  } else {
    const ca = al_at(a, i);
    const cb = al_at(b, i);
    if ((ca < cb)) {
      return true;
    } else if ((ca > cb)) {
      return null;
    } else {
      return xavT2StrLtLoop(a, b, al_wrap((i + 1n)), na, nb);
    }
  }
}

/** Canonical structural expression token for binary FP op `op` (`"fadd"`, `"fsub"`, `"fmul"`, `"fdiv"`). */
// local
function xavT2BinTok(op: string, ta: string, tb: string): string {
  if (((al_equal(op, "fadd") || al_equal(op, "fmul")) && al_truthy(xavT2StrLtP(tb, ta)))) {
    return ("(" + op + " " + tb + " " + ta + ")");
  } else {
    return ("(" + op + " " + ta + " " + tb + ")");
  }
}

/** Look up expected token for AIR-L operand `op` in `air-toks` (variable name or inline `(i N)` immediate), or nil. */
// local
function xavT2AirOpTok(op: unknown, airToks: unknown): unknown {
  if ((pairp(op) &&
    (xavListLen(op) === 2n) &&
    al_equal(xavAirId(head(op)), "i") &&
    numberp(nth(1n, op)))) {
    return ("imm:" + al_str(nth(1n, op)));
  } else if ((!pairp(op))) {
    const id = xavAirId(op);
    if (airToks.has(id)) {
      return (airToks.get(id) ?? null);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Extract parameter name list from an AIR-L block's param list `((p0 t0) ...)`. */
// local
function xavT2AirBlkPnames(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xavT2AirBlkPnames(tail(ps), cons((pairp(p) ? xavAirId(head(p)) : ""), acc));
  }
}

/** Target block name of a bare label `lbl` or parameterized branch target `(lbl a0 ...)`. */
// local
function xavT2AirArmTgt(arm: unknown): string {
  return xavAirId((pairp(arm) ? head(arm) : arm));
}

/** Record incoming edge arguments of branch target `arm` (`lbl` or `(lbl a0 ...)`) into `jmap`. */
// local
function xavT2AirAddArm(arm: unknown, jmap: unknown): unknown {
  const tgt = xavT2AirArmTgt(arm);
  if ((al_len(tgt) > 0n)) {
    return mapPut(jmap, tgt, cons((pairp(arm) ? tail(arm) : null), al_map_get_or(jmap, tgt, null)));
  } else {
    return jmap;
  }
}

/** Record incoming edge arguments of `switch` case pairs `((k arm) ...)` into `jmap`. */
// local
function xavT2AirAddSwArms(cases: unknown, jmap: unknown): unknown {
  if ((!pairp(cases))) {
    return jmap;
  } else {
    const c = head(cases);
    return xavT2AirAddSwArms(tail(cases), ((pairp(c) && (xavListLen(c) >= 2n)) ? xavT2AirAddArm(nth(1n, c), jmap) : jmap));
  }
}

/** Record incoming edge arguments from an AIR-L terminator (`jump`, `br`, `switch`) into `jmap`. */
// local
function xavT2AirAddTermJumps(term: unknown, jmap: unknown): unknown {
  if ((!pairp(term))) {
    return jmap;
  } else {
    const op = xavAirId(head(term));
    const n = xavListLen(term);
    if ((al_equal(op, "jump") && (n >= 2n))) {
      if (pairp(nth(1n, term))) {
        return xavT2AirAddArm(nth(1n, term), jmap);
      } else {
        const tgt = xavAirId(nth(1n, term));
        if ((al_len(tgt) > 0n)) {
          return mapPut(jmap, tgt, cons(tail(tail(term)), al_map_get_or(jmap, tgt, null)));
        } else {
          return jmap;
        }
      }
    } else if ((al_equal(op, "br") && (n >= 4n))) {
      return xavT2AirAddArm(nth(3n, term), xavT2AirAddArm(nth(2n, term), jmap));
    } else if ((al_equal(op, "switch") && (n >= 3n))) {
      return xavT2AirAddSwArms(tail(tail(tail(term))), xavT2AirAddArm(nth(2n, term), jmap));
    } else {
      return jmap;
    }
  }
}

/** Collect `(bname -> param-names)` and `(bname -> list-of-incoming-arg-lists)` across AIR-L blocks `blks`. */
// local
function xavT2AirCollectJumps(blks: unknown, bparams: unknown, jmap: unknown): unknown {
  if ((!pairp(blks))) {
    return [bparams, jmap];
  } else {
    const blk = head(blks);
    if ((!(pairp(blk) && al_equal(xavAirId(head(blk)), "block") && (xavListLen(blk) >= 4n)))) {
      return xavT2AirCollectJumps(tail(blks), bparams, jmap);
    } else {
      const bnm = xavAirId(nth(1n, blk));
      const bps = xavT2AirBlkPnames(nth(2n, blk), null);
      const bp1 = (pairp(bps) ? mapPut(bparams, bnm, bps) : bparams);
      const b0 = tail(tail(tail(blk)));
      const body = ((pairp(b0) && pairp(head(b0)) && al_equal(xavAirId(head(head(b0))), "attrs")) ? tail(b0) : b0);
      const term = (pairp(body) ? head(reverse(body)) : null);
      const jm1 = xavT2AirAddTermJumps(term, jmap);
      return xavT2AirCollectJumps(tail(blks), bp1, jm1);
    }
  }
}

/** Return the joined expected token (unanimous or 2-way `(phi A B)`) for block param `k` across all incoming edges, or nil. */
// local
function xavT2AirJumpParamTok(jlists: unknown, k: bigint, airToks: unknown, cur: unknown): unknown {
  if ((!pairp(jlists))) {
    return cur;
  } else {
    const args = head(jlists);
    const tok = ((k < xavListLen(args)) ? xavT2AirOpTok(nth(k, args), airToks) : null);
    if ((!stringp(tok))) {
      return null;
    } else if ((cur === null)) {
      return xavT2AirJumpParamTok(tail(jlists), k, airToks, tok);
    } else {
      const m = xavT2PhiMeet(cur, tok);
      if (stringp(m)) {
        return xavT2AirJumpParamTok(tail(jlists), k, airToks, m);
      } else {
        return null;
      }
    }
  }
}

/** Bind block parameters `pnames` of one block whose incoming `(jump ...)` arguments all agree on one expected token. */
// local
function xavT2AirBindBparams(pnames: unknown, k: bigint, jlists: unknown, airToks: unknown): unknown {
  if ((!pairp(pnames))) {
    return airToks;
  } else {
    const pn = head(pnames);
    const tok = (
      ((al_len(pn) > 0n) && (!airToks.has(pn)))
        ? xavT2AirJumpParamTok(jlists, k, airToks, null)
        : null
    );
    return xavT2AirBindBparams(tail(pnames), al_wrap((k + 1n)), jlists, (stringp(tok) ? mapPut(airToks, pn, tok) : airToks));
  }
}

/** Propagate unanimous incoming `(jump ...)` tokens into all AIR-L block parameters. */
// local
function xavT2AirPropBparams(bks: unknown, bparams: unknown, jmap: unknown, airToks: unknown): unknown {
  if ((!pairp(bks))) {
    return airToks;
  } else {
    const b = head(bks);
    const jlists = al_map_get_or(jmap, b, null);
    return xavT2AirPropBparams(tail(bks), bparams, jmap, (pairp(jlists) ? xavT2AirBindBparams((bparams.get(b) ?? null), 0n, jlists, airToks) : airToks));
  }
}

/** Extract successor block names from an AIR-L block terminator (`jump`, `br`, `switch`). */
// local
function xavT2AirTermSuccs(term: unknown): unknown {
  if ((!pairp(term))) {
    return null;
  } else {
    const op = xavAirId(head(term));
    const n = xavListLen(term);
    if ((al_equal(op, "jump") && (n >= 2n))) {
      return [xavT2AirArmTgt(nth(1n, term))];
    } else if ((al_equal(op, "br") && (n >= 4n))) {
      return [xavT2AirArmTgt(nth(2n, term)), xavT2AirArmTgt(nth(3n, term))];
    } else if ((al_equal(op, "switch") && (n >= 3n))) {
      return xavT2AirSwitchSuccs(tail(tail(tail(term))), [xavT2AirArmTgt(nth(2n, term))]);
    } else {
      return null;
    }
  }
}

/** Collect target block names from AIR-L `switch` case pairs `((k lbl) ...)`. */
// local
function xavT2AirSwitchSuccs(cases: unknown, acc: unknown): unknown {
  if ((!pairp(cases))) {
    return acc;
  } else {
    const c = head(cases);
    return xavT2AirSwitchSuccs(tail(cases), ((pairp(c) && (xavListLen(c) >= 2n)) ? cons(xavT2AirArmTgt(nth(1n, c)), acc) : acc));
  }
}

/** True when any statement in AIR-L block body `forms` may write mutable heap memory. */
// local
function xavT2AirBlkWritesP(forms: unknown): boolean {
  if ((!pairp(forms))) {
    return null;
  } else {
    const f = head(forms);
    const isEq = (pairp(f) && (al_equal(xavAirId(head(f)), "=") && al_bool((xavListLen(f) >= 3n))));
    const rhs = (al_truthy(isEq) ? nth(2n, f) : f);
    const op = (pairp(rhs) ? xavAirId(head(rhs)) : "");
    if ((stringp(op) && al_truthy(xavT2AirHeapWriteP(op, rhs)))) {
      return true;
    } else {
      return xavT2AirBlkWritesP(tail(forms));
    }
  }
}

/** Mark all block names in `succs` as heap-dirty in `hdirty`, returning `(values hdirty chg)`. */
// local
function xavT2AirMarkDirty(succs: unknown, hdirty: unknown, chg: boolean): unknown {
  if ((!pairp(succs))) {
    return [hdirty, chg];
  } else {
    const s = head(succs);
    if ((stringp(s) && (!hdirty.has(s)))) {
      return xavT2AirMarkDirty(tail(succs), mapPut(hdirty, s, true), true);
    } else {
      return xavT2AirMarkDirty(tail(succs), hdirty, chg);
    }
  }
}

/** One pass propagating AIR-L heap-dirty status across block terminators. */
// local
function xavT2AirDirtyPass(blks: unknown, hdirty: unknown, chg: boolean): unknown {
  if ((!pairp(blks))) {
    return [hdirty, chg];
  } else {
    const blk = head(blks);
    if ((!(pairp(blk) && al_equal(xavAirId(head(blk)), "block") && (xavListLen(blk) >= 4n)))) {
      return xavT2AirDirtyPass(tail(blks), hdirty, chg);
    } else {
      const bnm = xavAirId(nth(1n, blk));
      const b0 = tail(tail(tail(blk)));
      const body = ((pairp(b0) && pairp(head(b0)) && al_equal(xavAirId(head(head(b0))), "attrs")) ? tail(b0) : b0);
      if ((hdirty.has(bnm) || al_truthy(xavT2AirBlkWritesP(body)))) {
        const term = (pairp(body) ? head(reverse(body)) : null);
        const [hd1, chg1] = xavT2AirMarkDirty(xavT2AirTermSuccs(term), hdirty, chg);
        return xavT2AirDirtyPass(tail(blks), hd1, chg1);
      } else {
        return xavT2AirDirtyPass(tail(blks), hdirty, chg);
      }
    }
  }
}

/** Compute the fixed-point set of AIR-L block names whose entry is reachable after any heap store or call. */
// local
function xavT2AirDirtyFix(blks: unknown, hdirty: unknown, steps: bigint): unknown {
  if ((steps <= 0n)) {
    return hdirty;
  } else {
    const [hd1, chg] = xavT2AirDirtyPass(blks, hdirty, null);
    if (al_truthy(chg)) {
      return xavT2AirDirtyFix(blks, hd1, al_wrap((steps - 1n)));
    } else {
      return hd1;
    }
  }
}

/** True when s-expr `x` contains `(kind f64)` (boxed f64 fact on an AIR-L parameter or `=` statement). */
// local
function xavT2HasF64KindP(x: unknown): boolean {
  if ((!pairp(x))) {
    return null;
  } else if (((xavListLen(x) === 2n) &&
    al_equal(xavAirId(head(x)), "kind") &&
    al_equal(xavAirId(nth(1n, x)), "f64"))) {
    return true;
  } else {
    return al_or(xavT2HasF64KindP(head(x)), () => xavT2HasF64KindP(tail(x)));
  }
}

/** Record any parameter in `ps` carrying `(kind f64)` into boxed-f64 set `f64v`. */
// local
function xavT2AirF64Params(ps: unknown, f64v: unknown): unknown {
  if ((!pairp(ps))) {
    return f64v;
  } else {
    const p = head(ps);
    const pnm = (pairp(p) ? xavAirId(head(p)) : "");
    return xavT2AirF64Params(tail(ps), (((al_len(pnm) > 0n) && al_truthy(xavT2HasF64KindP(p))) ? mapPut(f64v, pnm, true) : f64v));
  }
}

/** Poison any callee key in `m2` that is absent from `m1`. */
// local
function xavT2AirCcntMeet2(ks: unknown, m1: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return acc;
  } else {
    const k = head(ks);
    return xavT2AirCcntMeet2(tail(ks), m1, (m1.has(k) ? acc : mapPut(acc, k, "?")));
  }
}

/** Meet two AIR per-callee call-ordinal maps: keep equal counters, poison any disagreeing or one-sided callee to `"?"`. */
// local
function xavT2AirCcntMeet(ks: unknown, m1: unknown, m2: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return xavT2AirCcntMeet2(mapKeys(m2), m1, acc);
  } else {
    const k = head(ks);
    return xavT2AirCcntMeet(tail(ks), m1, m2, (
      (m2.has(k) && al_equal((m1.get(k) ?? null), (m2.get(k) ?? null)))
        ? mapPut(acc, k, (m1.get(k) ?? null))
        : mapPut(acc, k, "?")
    ));
  }
}

/** Extract the body statement list from an AIR-L `(block BNM PARAMS [(attrs ...)] ...)` form. */
// local
function xavT2AirBlkBody(blk: unknown): unknown {
  const b0 = tail(tail(tail(blk)));
  if ((pairp(b0) && pairp(head(b0)) && al_equal(xavAirId(head(head(b0))), "attrs"))) {
    return tail(b0);
  } else {
    return b0;
  }
}

/** Build `(values entry-bnm bmap)` mapping AIR-L block names to body statement lists. */
// local
function xavT2AirBmap(blks: unknown, acc: unknown, entry: unknown): unknown {
  if ((!pairp(blks))) {
    return [entry, acc];
  } else {
    const blk = head(blks);
    if ((pairp(blk) && al_equal(xavAirId(head(blk)), "block") && (xavListLen(blk) >= 4n))) {
      const bnm = xavAirId(nth(1n, blk));
      return xavT2AirBmap(tail(blks), mapPut(acc, bnm, xavT2AirBlkBody(blk)), ((entry === null) ? bnm : entry));
    } else {
      return xavT2AirBmap(tail(blks), acc, entry);
    }
  }
}

/**
 * Step per-callee call counters `cc` and active catch handlers `act` across one AIR-L block body `forms`,
 * recording `(handler-bnm cc outer-act)` catch-unwind edges in `cedges`.
 */
// local
function xavT2AirCcntStepBody(forms: unknown, cc: unknown, act: unknown, cedges: unknown): unknown {
  if ((!pairp(forms))) {
    return [cc, act, cedges];
  } else {
    const f = head(forms);
    const isEq = (pairp(f) && (al_equal(xavAirId(head(f)), "=") && al_bool((xavListLen(f) >= 3n))));
    const rhs = (al_truthy(isEq) ? nth(2n, f) : f);
    const op = (pairp(rhs) ? xavAirId(head(rhs)) : "");
    const n = (pairp(rhs) ? xavListLen(rhs) : 0n);
    if ((al_equal(op, "h.catch.enter") &&
      (n >= 2n) &&
      pairp(nth(1n, rhs)) &&
      al_equal(xavAirId(head(nth(1n, rhs))), "blk") &&
      (xavListLen(nth(1n, rhs)) >= 2n))) {
      const hb = xavAirId(nth(1n, nth(1n, rhs)));
      const act1 = mapPut(act, hb, true);
      return xavT2AirCcntStepBody(tail(forms), cc, act1, cons([hb, cc, mapDel(act1, hb)], cedges));
    } else if ((al_equal(op, "call") ||
      al_equal(op, "call.dir") ||
      al_equal(op, "l.call.dir") ||
      al_equal(op, "call.clo") ||
      al_equal(op, "call.ind") ||
      al_equal(op, "call.rt"))) {
      const ce1 = ((al_len(act) > 0n) ? xavT2PushCatchEdges(mapKeys(act), cc, act, cedges) : cedges);
      const cname = (
        ((al_equal(op, "call") || al_equal(op, "call.dir") || al_equal(op, "l.call.dir")) && (n >= 2n))
          ? xavT2AirCallName(nth(1n, rhs))
          : null
      );
      const cc1 = (
        (stringp(cname) && (al_len(cname) > 0n))
          ? (() => {
            const k = (cc.has(cname) ? (cc.get(cname) ?? null) : 0n);
            return mapPut(cc, cname, (al_truthy(fixnump(k)) ? al_wrap((k + 1n)) : "?"));
          })()
          : cc
      );
      return xavT2AirCcntStepBody(tail(forms), cc1, act, ce1);
    } else {
      return xavT2AirCcntStepBody(tail(forms), cc, act, cedges);
    }
  }
}

/** Propagate `(out-cc, out-act)` into AIR successor block names `succs`, meeting `ccnt` and enqueueing changed blocks. */
// local
function xavT2AirCcntMeetSuccs(succs: unknown, outCc: unknown, outAct: unknown, inM: unknown, actM: unknown, wl: unknown): unknown {
  if ((!pairp(succs))) {
    return [inM, actM, wl];
  } else {
    const s = head(succs);
    const oldA = al_map_get_or(actM, s, new Map());
    const newA = ((al_len(outAct) === 0n) ? oldA : xavT2SetUnion(mapKeys(outAct), outAct, oldA));
    const aChg = al_bool((!(al_len(newA) === al_len(oldA))));
    const actM1 = (al_truthy(aChg) ? mapPut(actM, s, newA) : actM);
    if ((!inM.has(s))) {
      return xavT2AirCcntMeetSuccs(tail(succs), outCc, outAct, mapPut(inM, s, outCc), actM1, cons(s, wl));
    } else {
      const old = (inM.get(s) ?? null);
      const m = xavT2AirCcntMeet(mapKeys(old), old, outCc, new Map());
      const chg = (
        al_truthy(aChg)
          ? aChg
          : (
            al_bool((!(al_len(m) === al_len(old)))) ||
            al_bool((!(al_truthy(xavT2TmapEqP(mapKeys(m), m, old)))))
          )
      );
      return xavT2AirCcntMeetSuccs(tail(succs), outCc, outAct, (al_truthy(chg) ? mapPut(inM, s, m) : inM), actM1, (al_truthy(chg) ? cons(s, wl) : wl));
    }
  }
}

/** Propagate collected AIR catch-unwind edges `((hb cc outer-act) ...)` into handler entry maps. */
// local
function xavT2AirCcntMeetCedges(cedges: unknown, inM: unknown, actM: unknown, wl: unknown): unknown {
  if ((!pairp(cedges))) {
    return [inM, actM, wl];
  } else {
    const e = head(cedges);
    const [in1, am1, wl1] = xavT2AirCcntMeetSuccs([nth(0n, e)], nth(1n, e), nth(2n, e), inM, actM, wl);
    return xavT2AirCcntMeetCedges(tail(cedges), in1, am1, wl1);
  }
}

/** CFG worklist computing path-sensitive per-block entry call-ordinal maps (`bnm -> ccnt`), failing closed on timeout. */
// local
function xavT2AirCcntWl(bmap: unknown, inM: unknown, actM: unknown, wl: unknown, steps: bigint): unknown {
  if ((!pairp(wl))) {
    return inM;
  } else if ((steps <= 0n)) {
    return new Map();
  } else {
    const b = head(wl);
    const body = al_map_get_or(bmap, b, null);
    const cc0 = al_map_get_or(inM, b, new Map());
    const act0 = al_map_get_or(actM, b, new Map());
    if ((!pairp(body))) {
      return xavT2AirCcntWl(bmap, inM, actM, tail(wl), al_wrap((steps - 1n)));
    } else {
      const [outCc, outAct, cedges] = xavT2AirCcntStepBody(body, cc0, act0, null);
      const succs = xavT2AirTermSuccs(head(reverse(body)));
      const [in1, am1, wl1] = xavT2AirCcntMeetSuccs(succs, outCc, outAct, inM, actM, tail(wl));
      const [in2, am2, wl2] = xavT2AirCcntMeetCedges(cedges, in1, am1, wl1);
      return xavT2AirCcntWl(bmap, in2, am2, wl2, al_wrap((steps - 1n)));
    }
  }
}

/** Compute path-sensitive per-block entry call-ordinal map (`bnm -> ccnt`) over AIR-L blocks `blks`. */
// local
function xavT2AirCcntFix(blks: unknown): unknown {
  const [entry, bmap] = xavT2AirBmap(blks, new Map(), null);
  if ((entry === null)) {
    return new Map();
  } else {
    return xavT2AirCcntWl(bmap, mapPut(new Map(), entry, new Map()), new Map(), [entry], al_wrap((32n * al_wrap((2n + xavListLen(blks))))));
  }
}

/** Fixed-point iteration of AIR-L expected-token discovery across block bodies and `(jump ...)` block params. */
// local
function xavT2AirTokFix(blks: unknown, entry: unknown, bmap: unknown, bparams: unknown, jmap: unknown, hdirty: unknown, inCcnt: unknown, inUs: unknown, acc: unknown, f64v: unknown, steps: bigint): unknown {
  const inPc = xavT2AirPcFix(entry, bmap, bparams, acc, xavT2AirBlkWritesP, xavT2AirTermSuccs);
  const r = xavT2AirTokBlks(blks, hdirty, inCcnt, inPc, inUs, acc, f64v);
  const acc1 = nth(0n, r);
  const f64v1 = nth(1n, r);
  const acc2 = xavT2AirPropBparams(mapKeys(bparams), bparams, jmap, acc1);
  if (((steps <= 1n) || ((al_len(acc2) === al_len(acc)) && (al_len(f64v1) === al_len(f64v))))) {
    return acc2;
  } else {
    return xavT2AirTokFix(blks, entry, bmap, bparams, jmap, hdirty, inCcnt, inUs, acc2, f64v1, al_wrap((steps - 1n)));
  }
}

/** Build expected value-token map (`AIR-VID -> expected-token`) across all parameters and AIR-L blocks `blks`. */
// local
function xavT2BuildAirTokens(params: unknown, blks: unknown): unknown {
  const [bparams, jmap] = xavT2AirCollectJumps(blks, new Map(), new Map());
  const [entry, bmap] = xavT2AirBmap(blks, new Map(), null);
  const hdirty = xavT2AirDirtyFix(blks, new Map(), al_wrap((2n + xavListLen(blks))));
  const inCcnt = xavT2AirCcntFix(blks);
  const inUs = xavT2AirUsFix(entry, bmap, xavT2AirTermSuccs);
  const f64v0 = xavT2AirF64Params(params, new Map());
  return xavT2AirTokFix(blks, entry, bmap, bparams, jmap, hdirty, inCcnt, inUs, xavT2AirTokParams(params, new Map()), f64v0, 6n);
}

/** Seed expected token map with `"param:<pnm>"` for every function parameter. */
// local
function xavT2AirTokParams(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else {
    const p = head(ps);
    const pnm = (pairp(p) ? xavAirId(head(p)) : "");
    return xavT2AirTokParams(tail(ps), ((al_len(pnm) > 0n) ? mapPut(acc, pnm, ("param:" + pnm)) : acc));
  }
}

/** True when AIR-L operation `op` / `rhs` may write mutable heap memory (invalidating subsequent `l.load` tokens). */
// local
function xavT2AirHeapWriteP(op: string, rhs: unknown): boolean {
  if ((al_truthy(xavStrStartsWithP(op, "l.store")) ||
    al_truthy(xavStrStartsWithP(op, "l.atomic")) ||
    al_equal(op, "call") ||
    al_equal(op, "call.dir") ||
    al_equal(op, "l.call.dir") ||
    al_equal(op, "call.clo") ||
    al_equal(op, "call.ind"))) {
    return true;
  } else if ((al_equal(op, "call.rt") && pairp(rhs) && (xavListLen(rhs) >= 2n))) {
    const cn = xavT2AirCallName(nth(1n, rhs));
    return al_bool((!(al_equal(cn, "rt_f64_unbox") || al_equal(cn, "rt_w1d_vec_writable"))));
  } else {
    return null;
  }
}

/**
 * Walk AIR-L blocks `blks` recording expected tokens for constants, copies, refinements, FP ops, conversions & calls
 * using each block's CFG-computed entry call-ordinal map (`in-ccnt`), clean phi-epoch (`in-pc`), and single-site (`in-us`).
 */
// local
function xavT2AirTokBlks(blks: unknown, hdirty: unknown, inCcnt: unknown, inPc: unknown, inUs: unknown, acc: unknown, f64v: unknown): unknown {
  if ((!pairp(blks))) {
    return [acc, f64v];
  } else {
    const blk = head(blks);
    if ((!(pairp(blk) && al_equal(xavAirId(head(blk)), "block") && (xavListLen(blk) >= 4n)))) {
      return xavT2AirTokBlks(tail(blks), hdirty, inCcnt, inPc, inUs, acc, f64v);
    } else {
      const bnm = xavAirId(nth(1n, blk));
      const f64v0 = xavT2AirF64Params(nth(2n, blk), f64v);
      const body = xavT2AirBlkBody(blk);
      const cc0 = al_map_get_or(inCcnt, bnm, null);
      const pc0 = al_map_get_or(inPc, bnm, new Map());
      const us0 = al_map_get_or(inUs, bnm, new Map());
      const r = xavT2AirTokBody(body, bnm, 0n, acc, cc0, f64v0, al_bool((!hdirty.has(bnm))), pc0, us0);
      return xavT2AirTokBlks(tail(blks), hdirty, inCcnt, inPc, inUs, nth(0n, r), nth(2n, r));
    }
  }
}

/** Extract callee name string from AIR-L direct call operand `(sym NAME)` or bare symbol/string, or nil. */
// local
function xavT2AirCallName(op: unknown): unknown {
  if ((pairp(op) && (xavListLen(op) >= 2n) && al_equal(xavAirId(head(op)), "sym"))) {
    return xavAirId(nth(1n, op));
  } else if ((!pairp(op))) {
    return xavAirId(op);
  } else {
    return null;
  }
}

/** True when `l.load` form `rhs` is an immutable boxed-f64 payload load `(l.load (type f64) X (i 3))` with `X` in `f64v`. */
// local
function xavT2AirF64UnboxLoadP(rhs: unknown, f64v: unknown): boolean {
  return (
    al_bool((xavListLen(rhs) >= 4n)) &&
    (
      pairp(nth(3n, rhs)) &&
      (
        al_equal(xavAirId(head(nth(3n, rhs))), "i") &&
        (
          al_equal(nth(1n, nth(3n, rhs)), 3n) &&
          (
            pairp(nth(1n, rhs)) &&
            (
              al_bool((xavListLen(nth(1n, rhs)) >= 2n)) &&
              (
                al_equal(xavAirId(head(nth(1n, rhs))), "type") &&
                (
                  al_equal(xavAirId(nth(1n, nth(1n, rhs))), "f64") &&
                  (al_bool((!(pairp(nth(2n, rhs))))) && al_bool(f64v.has(xavAirId(nth(2n, rhs)))))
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
 * Record expected tokens for one AIR-L block body `forms`, tracking path-sensitive per-callee call ordinals in `ccnt`
 * (or `nil` if unreachable), boxed-f64 value IDs in `f64v`, `hclean`, per-phi clean epoch `pc`, and single-site map `us`.
 */
// local
function xavT2AirTokBody(forms: unknown, bnm: string, si: bigint, acc: unknown, ccnt: unknown, f64v: unknown, hclean: boolean, pc: unknown, us: unknown): unknown {
  if ((!pairp(forms))) {
    return [acc, ccnt, f64v, hclean];
  } else {
    const f = head(forms);
    const isEq = (
      pairp(f) &&
      (
        al_equal(xavAirId(head(f)), "=") &&
        (al_bool((xavListLen(f) >= 3n)) && (pairp(nth(1n, f)) && al_bool((!(pairp(head(nth(1n, f))))))))
      )
    );
    if ((!al_truthy(isEq))) {
      const fop = (pairp(f) ? xavAirId(head(f)) : "");
      const hw = (stringp(fop) ? xavT2AirHeapWriteP(fop, f) : null);
      const hc1 = (al_truthy(hw) ? null : hclean);
      const pc1 = (al_truthy(hw) ? new Map() : pc);
      const cn0 = (
        ((al_equal(fop, "call") || al_equal(fop, "call.dir") || al_equal(fop, "l.call.dir")) &&
          (xavListLen(f) >= 2n))
          ? xavT2AirCallName(nth(1n, f))
          : null
      );
      const cc1 = (
        ((!(ccnt === null)) && stringp(cn0) && (al_len(cn0) > 0n))
          ? (() => {
            const k = (ccnt.has(cn0) ? (ccnt.get(cn0) ?? null) : 0n);
            return mapPut(ccnt, cn0, (al_truthy(fixnump(k)) ? al_wrap((k + 1n)) : "?"));
          })()
          : ccnt
      );
      const us1 = (
        (stringp(cn0) && (al_len(cn0) > 0n))
          ? (() => {
            const sid = (bnm + ":" + al_str(si));
            const pv = al_map_get_or(us, cn0, null);
            return mapPut(us, cn0, ((pv === null) ? sid : (al_equal(pv, sid) ? sid : "!")));
          })()
          : us
      );
      return xavT2AirTokBody(tail(forms), bnm, al_wrap((si + 1n)), acc, cc1, f64v, hc1, pc1, us1);
    } else {
      const vid = xavAirId(head(nth(1n, f)));
      const rhs = nth(2n, f);
      const op = (pairp(rhs) ? xavAirId(head(rhs)) : "");
      const n = (pairp(rhs) ? xavListLen(rhs) : 0n);
      const hw = (stringp(op) ? xavT2AirHeapWriteP(op, rhs) : null);
      const hc1 = (al_truthy(hw) ? null : hclean);
      const pc1 = (al_truthy(hw) ? new Map() : pc);
      const isF64b = (
        al_equal(op, "h.f64.box")
          ? true
          : al_or(
            xavT2HasF64KindP(tail(tail(f))),
            () => (
              (al_equal(op, "l.copy") || al_equal(op, "h.refine")) &&
              (
                al_bool((n >= 2n)) &&
                (al_bool((!(pairp(nth(1n, rhs))))) && al_bool(f64v.has(xavAirId(nth(1n, rhs)))))
              )
            )
          )
      );
      const f64v1 = (al_truthy(isF64b) ? mapPut(f64v, vid, true) : f64v);
      if (((al_equal(op, "call") || al_equal(op, "call.dir") || al_equal(op, "l.call.dir")) && (n >= 2n))) {
        const cname = xavT2AirCallName(nth(1n, rhs));
        const sid = (bnm + ":" + al_str(si));
        const pv = ((stringp(cname) && (al_len(cname) > 0n)) ? al_map_get_or(us, cname, null) : null);
        const nu = ((pv === null) ? sid : (al_equal(pv, sid) ? sid : "!"));
        const us1 = ((stringp(cname) && (al_len(cname) > 0n)) ? mapPut(us, cname, nu) : us);
        if ((stringp(cname) && (al_len(cname) > 0n) && (!(ccnt === null)))) {
          const k = (ccnt.has(cname) ? (ccnt.get(cname) ?? null) : 0n);
          if (al_truthy(fixnump(k))) {
            const tok = ("call:" + cname + "#" + al_str(k));
            return xavT2AirTokBody(tail(forms), bnm, al_wrap((si + 1n)), mapPut(acc, vid, tok), mapPut(ccnt, cname, al_wrap((k + 1n))), f64v1, null, new Map(), us1);
          } else {
            const acc1 = (al_equal(nu, sid) ? mapPut(acc, vid, ("call:" + cname + "#0")) : acc);
            return xavT2AirTokBody(tail(forms), bnm, al_wrap((si + 1n)), acc1, mapPut(ccnt, cname, "?"), f64v1, null, new Map(), us1);
          }
        } else {
          return xavT2AirTokBody(tail(forms), bnm, al_wrap((si + 1n)), acc, ccnt, f64v1, null, new Map(), us1);
        }
      } else {
        const tok = ((al_equal(op, "l.bitcast") && (n >= 3n)) ? xavT2AirOpTok(nth(2n, rhs), acc) : (((al_equal(op, "l.const.i64") || al_equal(op, "l.const") || al_equal(op, "l.const.f64")) &&
          (n >= 2n) &&
          pairp(nth(1n, rhs)) &&
          al_equal(xavAirId(head(nth(1n, rhs))), "i") &&
          numberp(nth(1n, nth(1n, rhs)))) ? ("imm:" + al_str(nth(1n, nth(1n, rhs)))) : ((al_equal(op, "h.const") &&
          (n >= 2n) &&
          pairp(nth(1n, rhs)) &&
          al_equal(xavAirId(head(nth(1n, rhs))), "i") &&
          al_truthy(fixnump(nth(1n, nth(1n, rhs))))) ? ("imm:" + al_str(al_wrap((nth(1n, nth(1n, rhs)) << 3n)))) : (((al_equal(op, "l.copy") ||
            al_equal(op, "h.refine") ||
            al_equal(op, "l.bits.f64") ||
            al_equal(op, "l.f64.bits")) &&
          (n >= 2n)) ? xavT2AirOpTok(nth(1n, rhs), acc) : (((al_equal(op, "l.fadd") ||
            al_equal(op, "l.fsub") ||
            al_equal(op, "l.fmul") ||
            al_equal(op, "l.fdiv") ||
            al_equal(op, "l.fmin") ||
            al_equal(op, "l.fmax")) &&
          (n >= 3n)) ? (() => {
          const ta = xavT2AirOpTok(nth(1n, rhs), acc);
          const tb = xavT2AirOpTok(nth(2n, rhs), acc);
          if ((stringp(ta) && stringp(tb))) {
            return xavT2BinTok(al_sub(op, 2n, al_len(op)), ta, tb);
          } else {
            return null;
          }
        })() : ((al_equal(op, "l.fneg") && (n >= 2n)) ? (() => {
          const ta = xavT2AirOpTok(nth(1n, rhs), acc);
          if (stringp(ta)) {
            return ("(fneg " + ta + ")");
          } else {
            return null;
          }
        })() : (((al_equal(op, "l.fsqrt") ||
            al_equal(op, "l.ffloor") ||
            al_equal(op, "l.fceil") ||
            al_equal(op, "l.ftrunc")) &&
          (n >= 2n)) ? (() => {
          const ta = xavT2AirOpTok(nth(1n, rhs), acc);
          const tag = (al_equal(op, "l.fsqrt") ? "(fsqrt " : (al_equal(op, "l.ffloor") ? "(ffloor " : (al_equal(op, "l.fceil") ? "(fceil " : "(ftrunc ")));
          if (stringp(ta)) {
            return (tag + ta + ")");
          } else {
            return null;
          }
        })() : (((al_equal(op, "l.cvt.f64.i64") || al_equal(op, "l.i64.to.f64")) && (n >= 2n)) ? (() => {
          const ta = xavT2AirOpTok(nth(1n, rhs), acc);
          if (stringp(ta)) {
            return ("(i2f " + ta + ")");
          } else {
            return null;
          }
        })() : (al_equal(op, "l.clo.self") ? "clo:self" : ((al_equal(op, "h.f64.unbox") && (n >= 2n)) ? (() => {
          const ta = xavT2AirOpTok(nth(1n, rhs), acc);
          if (stringp(ta)) {
            return ("(load " + ta + " 3)");
          } else {
            return null;
          }
        })() : ((al_equal(op, "call.rt") &&
          (n >= 3n) &&
          al_equal(xavT2AirCallName(nth(1n, rhs)), "rt_f64_unbox")) ? (() => {
          const ta = xavT2AirOpTok(nth(2n, rhs), acc);
          if (stringp(ta)) {
            return ("(load " + ta + " 3)");
          } else {
            return null;
          }
        })() : ((al_equal(op, "l.load") &&
          (n >= 4n) &&
          pairp(nth(3n, rhs)) &&
          al_equal(xavAirId(head(nth(3n, rhs))), "i") &&
          al_truthy(fixnump(nth(1n, nth(3n, rhs))))) ? (() => {
          const ta = xavT2AirOpTok(nth(2n, rhs), acc);
          if ((stringp(ta) &&
            (al_truthy(hclean) || al_truthy(xavT2AirF64UnboxLoadP(rhs, f64v1)) || pc.has(ta)))) {
            return ("(load " + ta + " " + al_str(nth(1n, nth(3n, rhs))) + ")");
          } else {
            return null;
          }
        })() : (((al_equal(op, "l.cvt.f64.f32") || al_equal(op, "l.f32.to.f64")) && (n >= 2n)) ? (() => {
          const ta = xavT2AirOpTok(nth(1n, rhs), acc);
          if (stringp(ta)) {
            return ("(f32tof64 " + ta + ")");
          } else {
            return null;
          }
        })() : null)))))))))))));
        return xavT2AirTokBody(tail(forms), bnm, al_wrap((si + 1n)), (stringp(tok) ? mapPut(acc, vid, tok) : acc), ccnt, f64v1, hc1, pc1, us);
      }
    }
  }
}

/** Parse `(rodata (LBL BITS) ...)` rows into a `lbl -> str(bits)` map. */
// local
function xavT2ParseRodataRows(rows: unknown, acc: unknown): unknown {
  if ((!pairp(rows))) {
    return acc;
  } else {
    const r = head(rows);
    return xavT2ParseRodataRows(tail(rows), (
      (pairp(r) && (xavListLen(r) === 2n) && stringp(nth(0n, r)) && numberp(nth(1n, r)))
        ? mapPut(acc, nth(0n, r), al_str(nth(1n, r)))
        : acc
    ));
  }
}

/** Extract optional `lbl -> str(bits)` rodata constant pool map from `(ev 1 ... (rodata ...) ...)`. */
// local
function xavT2RodataMap(ev: unknown): unknown {
  const ro = xavT2FindEvSec(ev, "rodata");
  if (pairp(ro)) {
    return xavT2ParseRodataRows(tail(ro), new Map());
  } else {
    return new Map();
  }
}

/** True when observed MIR token `tok` exactly equals expected AIR-L token `exp-tok` (fail-closed, no wildcards). */
// local
function xavT2TokMatchP(tok: unknown, expTok: string): boolean {
  return (stringp(tok) && al_equal(tok, expTok));
}

/** Invalidate every register in `[0, nreg)` whose bit is set in `mask` to fresh token `tok` under prefix `pfx`. */
// local
function xavT2InvalMask(mask: bigint, r: bigint, nreg: bigint, pfx: string, tok: string, tmap: unknown): unknown {
  if (((mask === 0n) || (r >= nreg))) {
    return tmap;
  } else if ((!((mask & 1n) === 0n))) {
    return xavT2InvalMask((mask >> 1n), al_wrap((r + 1n)), nreg, pfx, tok, mapPut(tmap, (pfx + al_str(r)), tok));
  } else {
    return xavT2InvalMask((mask >> 1n), al_wrap((r + 1n)), nreg, pfx, tok, tmap);
  }
}

/** True when x86-64 MIR opcode `op` writes neither GPRs nor XMMs (stores, branches, compares, fences, nops). */
// local
function xavT2X64NowriteOpP(op: unknown): boolean {
  return (
    al_truthy(fixnump(op))
      ? (() => {
        switch (op) {
          case 0n:
          case 3n:
          case 5n:
          case 6n:
          case 7n:
          case 8n:
          case 9n:
          case 10n:
          case 13n:
          case 17n:
          case 18n:
          case 20n:
          case 21n:
          case 22n:
          case 28n:
          case 39n:
          case 41n:
          case 43n:
          case 45n:
          case 46n:
          case 47n:
          case 48n:
          case 49n:
          case 50n:
          case 51n:
          case 59n:
          case 60n:
          case 71n:
          case 75n:
          case 91n:
          case 96n:
          case 98n:
          case 105n:
          case 107n:
          case 115n:
          case 122n:
          case 128n:
          case 136n:
          case 142n:
          case 144n:
          case 150n:
          case 151n:
          case 178n:
          case 186n:
          case 188n:
          case 190n:
          case 191n:
          case 211n:
          case 248n:
          case 267n:
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })()
      : null
  );
}

/**
 * Fallback x86-64 token invalidation using exact `xav-amir-rw-masks` (fails closed on unknown opcodes by invalidating
 * both `g:dst` and `f:dst`).
 */
// local
function xavT2StepTokX64Default(ins: unknown, idx: bigint, tmap: unknown): unknown {
  const [_rm, wm, _xr, xw] = xavAmirRwMasks(ins);
  const tok = ("inst:" + al_str(idx));
  if (((!(wm === 0n)) || (!(xw === 0n)))) {
    return xavT2InvalMask(xw, 0n, 16n, "f:", tok, xavT2InvalMask(wm, 0n, 16n, "g:", tok, tmap));
  } else if (((!al_truthy(xavT2X64NowriteOpP(head(ins)))) &&
    (xavListLen(ins) >= 2n) &&
    al_truthy(fixnump(nth(1n, ins))))) {
    const d = al_str(nth(1n, ins));
    return mapPut(mapPut(tmap, ("g:" + d), tok), ("f:" + d), tok);
  } else {
    return tmap;
  }
}

/**
 * Resolve x86-64 base register `base` (`5`=rbp, `4`=rsp via `"sp"`, or `g:base` `"fp:D"`) to its fp-relative offset,
 * or `nil` when unknown.
 */
// local
function xavT2X64BaseFpOff(base: bigint, tmap: unknown): unknown {
  if ((base === 5n)) {
    return 0n;
  } else if ((base === 4n)) {
    if (tmap.has("sp")) {
      return xavT2ParseFpOff((tmap.get("sp") ?? null));
    } else {
      return null;
    }
  } else {
    const bk = ("g:" + al_str(base));
    if (tmap.has(bk)) {
      return xavT2ParseFpOff((tmap.get(bk) ?? null));
    } else {
      return null;
    }
  }
}

/**
 * True when `tok` provably names a heap/rodata object disjoint from the current stack frame (`param:*`, `call:*`,
 * `rtcall:*`, `(load ...)`, `rodata:*`, or `clo:self`).
 */
// local
function xavT2HeapBaseTokP(tok: unknown): boolean {
  return (
    stringp(tok)
      ? al_or(
        xavStrStartsWithP(tok, "param:"),
        () => al_or(
          xavStrStartsWithP(tok, "call:"),
          () => al_or(
            xavStrStartsWithP(tok, "rtcall:"),
            () => al_or(
              xavStrStartsWithP(tok, "(load "),
              () => al_or(
                xavStrStartsWithP(tok, "(phi "),
                () => al_or(xavStrStartsWithP(tok, "rodata:"), () => al_equal(tok, "clo:self"))
              )
            )
          )
        )
      )
      : null
  );
}

/** True when `tok` is a fresh in-function runtime `rtcall:rt_alloc*#k` box-initialization base token. */
// local
function xavT2FreshAllocTokP(tok: unknown): boolean {
  return (stringp(tok) ? xavStrStartsWithP(tok, "rtcall:rt_alloc") : null);
}

/** Parse `"tc:off:DISP"` token into integer `DISP`, or return `nil`. */
// local
function xavT2ParseTcOff(tok: unknown): unknown {
  if ((stringp(tok) && (al_len(tok) > 7n) && al_truthy(stringEqAt(tok, 0n, "tc:off:")))) {
    return al_int(al_sub(tok, 7n, al_len(tok)));
  } else {
    return null;
  }
}

/** Parse `"imm:N"` token into bounded fixnum `N` (`|N| <= 1<<30`) for pointer arithmetic, or return `nil`. */
// local
function xavT2ParseImmFx(tok: unknown): unknown {
  if ((stringp(tok) && (al_len(tok) > 4n) && al_truthy(stringEqAt(tok, 0n, "imm:")))) {
    const v = stringToNumber(al_sub(tok, 4n, al_len(tok)));
    if ((al_truthy(fixnump(v)) && (v >= -1073741824n) && (v <= 1073741824n))) {
      return v;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Advance a TC catch-stack (`"tc:catch"`) or TC offset (`"tc:off:D"`) token by `delta`, promoting offsets `>= 8704`
 * into `"tc:catch"`, or return `nil`.
 */
// local
function xavT2TcAdd(tok: unknown, delta: bigint): unknown {
  if ((al_equal(tok, "tc:catch") && (delta >= 0n))) {
    return "tc:catch";
  } else {
    const d = xavT2ParseTcOff(tok);
    if ((!al_truthy(fixnump(d)))) {
      return null;
    } else {
      const no = al_wrap((d + delta));
      if ((no >= 8704n)) {
        return "tc:catch";
      } else if ((no >= 0n)) {
        return ("tc:off:" + al_str(no));
      } else {
        return null;
      }
    }
  }
}

/**
 * Step x86-64 `add`/`sub reg, imm` (`11`/`12`): track `rsp` fp-offset, carry `fp:D±imm` on frame-derived GPRs,
 * advance `tc:off:D`/`tc:catch`, and drop frame spills on `rbp` writes.
 */
// local
function xavT2X64StepAddsub(op: bigint, dst: bigint, imm: bigint, idx: bigint, tmap: unknown): unknown {
  const delta = ((op === 12n) ? al_wrap((0n - imm)) : imm);
  if ((dst === 4n)) {
    const so = (tmap.has("sp") ? xavT2ParseFpOff((tmap.get("sp") ?? null)) : null);
    if (al_truthy(fixnump(so))) {
      return mapPut(tmap, "sp", ("fp:" + al_str(al_wrap((so + delta)))));
    } else {
      return tmap;
    }
  } else if ((dst === 5n)) {
    return xavT2DropAllMem(mapKeys(tmap), mapDel(mapPut(tmap, "g:5", ("inst:" + al_str(idx))), "sp"));
  } else {
    const dk = ("g:" + al_str(dst));
    const cur = al_map_get_or(tmap, dk, null);
    const boff = xavT2ParseFpOff(cur);
    const tc1 = xavT2TcAdd(cur, delta);
    if (al_truthy(fixnump(boff))) {
      return mapPut(tmap, dk, ("fp:" + al_str(al_wrap((boff + delta)))));
    } else if (stringp(tc1)) {
      return mapPut(tmap, dk, tc1);
    } else {
      return mapPut(tmap, dk, ("inst:" + al_str(idx)));
    }
  }
}

/**
 * Step x86-64 memory store `ins` classified by `xav-amir-mem-info`: preserve `m:*` ONLY on proven frame offsets
 * (invalidating overlaps & recording 8-byte `mov`/`movsd`), proven TC catch-stack slots (`"tc:catch"`), or provably
 * heap bases (`xav-t2-heap-base-tok-p`, clearing `"hclean"`); any unknown/SIB/non-heap base drops ALL `m:*` & `hclean`.
 */
// local
function xavT2StepStoreX64(ins: unknown, idx: bigint, mkind: bigint, base: bigint, disp: bigint, width: bigint, tmap: unknown): unknown {
  const op = head(ins);
  const boff = ((mkind === 7n) ? null : xavT2X64BaseFpOff(base, tmap));
  const bt = ((mkind === 7n) ? null : al_map_get_or(tmap, ("g:" + al_str(base)), null));
  const t1 = (al_equal(bt, "tc:catch") ? xavT2DropAllTc(mapKeys(tmap), tmap) : (al_truthy(fixnump(boff)) ? (() => {
    const lo = al_wrap((boff + disp));
    const hi = al_wrap((lo + ((width > 0n) ? width : 8n)));
    const td = xavT2DropMemOverlap(mapKeys(tmap), lo, hi, tmap);
    if ((al_equal(op, 3n) &&
      (width === 8n) &&
      (xavListLen(ins) >= 4n) &&
      al_truthy(fixnump(nth(3n, ins))))) {
      const sk = ("g:" + al_str(nth(3n, ins)));
      return mapPut(td, ("m:" + al_str(lo)), (tmap.has(sk) ? (tmap.get(sk) ?? null) : ("inst:" + al_str(idx))));
    } else if ((al_equal(op, 96n) &&
      (width === 8n) &&
      (xavListLen(ins) >= 4n) &&
      al_truthy(fixnump(nth(3n, ins))))) {
      const sk = ("f:" + al_str(nth(3n, ins)));
      return mapPut(td, ("m:" + al_str(lo)), (tmap.has(sk) ? (tmap.get(sk) ?? null) : ("inst:" + al_str(idx))));
    } else if ((al_equal(op, 142n) &&
      (width === 8n) &&
      (xavListLen(ins) >= 4n) &&
      al_truthy(fixnump(nth(3n, ins))) &&
      (nth(3n, ins) >= -2147483648n) &&
      (nth(3n, ins) <= 2147483647n))) {
      return mapPut(td, ("m:" + al_str(lo)), ("imm:" + al_str(nth(3n, ins))));
    } else {
      return td;
    }
  })() : (((!(mkind === 7n)) && ((base === 4n) || (base === 5n))) ? xavT2DropAllMem(mapKeys(tmap), tmap) : (((!(mkind === 7n)) && al_truthy(xavT2HeapBaseTokP(bt))) ? (() => {
    const t0 = xavT2DropHclean(tmap);
    const ov = (al_bool((width <= 0n)) || (al_bool((disp < 11n)) && al_bool((3n < al_wrap((disp + width))))));
    if ((al_truthy(ov) && (!al_truthy(xavT2FreshAllocTokP(bt))))) {
      return mapDel(t0, "f64clean");
    } else {
      return t0;
    }
  })() : xavT2DropAllMem(mapKeys(tmap), mapDel(xavT2DropHclean(tmap), "f64clean"))))));
  if ((mkind === 4n)) {
    return xavT2StepTokX64Default(ins, idx, t1);
  } else {
    return t1;
  }
}

/**
 * Advance value-token map `tmap` across one x86-64 MIR instruction `ins` at `idx` using exact opcode semantics from
 * `xa_irv_mir.aln` / `xa_irv_dataflow.aln`, rodata map `rmap`, proven frame `pro-sp`, and `lbl-to-air`.
 */
// local
function xavT2StepTokX64(ins: unknown, idx: bigint, rmap: unknown, proSp: unknown, lblToAir: unknown, tmap: unknown): unknown {
  if ((!pairp(ins))) {
    return tmap;
  } else {
    const op = head(ins);
    if (al_equal(op, 0n)) {
      return tmap;
    } else if ((al_equal(op, 9n) || al_equal(op, 59n))) {
      const tgt = ((al_equal(op, 9n) && pairp(tail(ins)) && stringp(nth(1n, ins))) ? nth(1n, ins) : null);
      return xavT2StepCallTok("x64", tgt, lblToAir, idx, tmap);
    } else if (((al_equal(op, 71n) || al_equal(op, 150n)) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))))) {
      return xavT2DropTcOverlap(mapKeys(tmap), nth(1n, ins), al_wrap((nth(1n, ins) + 8n)), tmap);
    } else if (al_equal(ins, [1n, 5n, 4n])) {
      return mapPut(mapPut(tmap, "sp", "fp:0"), "g:5", "fp:0");
    } else if ((al_equal(op, 1n) &&
      (xavListLen(ins) >= 3n) &&
      al_equal(nth(1n, ins), 4n) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      const boff = xavT2X64BaseFpOff(nth(2n, ins), tmap);
      if (al_truthy(fixnump(boff))) {
        return mapPut(tmap, "sp", ("fp:" + al_str(boff)));
      } else {
        return mapDel(tmap, "sp");
      }
    } else if ((al_equal(op, 1n) && (xavListLen(ins) >= 3n) && al_equal(nth(1n, ins), 5n))) {
      return xavT2DropAllMem(mapKeys(tmap), mapDel(mapPut(tmap, "g:5", ("inst:" + al_str(idx))), "sp"));
    } else if (((al_equal(op, 12n) || al_equal(op, 11n)) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      return xavT2X64StepAddsub(op, nth(1n, ins), nth(2n, ins), idx, tmap);
    } else if ((al_equal(op, 18n) || al_equal(op, 20n))) {
      const so = (tmap.has("sp") ? xavT2ParseFpOff((tmap.get("sp") ?? null)) : null);
      if (al_truthy(fixnump(so))) {
        const ns = al_wrap((so - 8n));
        return mapPut(xavT2DropMemOverlap(mapKeys(tmap), ns, so, tmap), "sp", ("fp:" + al_str(ns)));
      } else {
        return xavT2DropAllMem(mapKeys(tmap), tmap);
      }
    } else if ((al_equal(op, 19n) && (xavListLen(ins) >= 2n) && al_truthy(fixnump(nth(1n, ins))))) {
      const dst = nth(1n, ins);
      const so = (tmap.has("sp") ? xavT2ParseFpOff((tmap.get("sp") ?? null)) : null);
      const t1 = ((dst === 5n) ? xavT2DropAllMem(mapKeys(tmap), mapDel(tmap, "sp")) : (al_truthy(fixnump(so)) ? mapPut(tmap, "sp", ("fp:" + al_str(al_wrap((so + 8n))))) : tmap));
      return mapPut(t1, ("g:" + al_str(dst)), ("inst:" + al_str(idx)));
    } else if ((al_equal(op, 54n) || al_equal(op, 55n) || al_equal(op, 243n) || al_equal(op, 244n))) {
      return xavT2StepTokX64Default(ins, idx, xavT2DropAllMem(mapKeys(tmap), mapDel(xavT2DropHclean(tmap), "f64clean")));
    } else if ((al_equal(op, 4n) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      numberp(nth(2n, ins)))) {
      return mapPut(tmap, ("g:" + al_str(nth(1n, ins))), ("imm:" + al_str(nth(2n, ins))));
    } else if (((al_equal(op, 24n) || al_equal(op, 27n) || al_equal(op, 163n)) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_equal(nth(1n, ins), nth(2n, ins)))) {
      return mapPut(tmap, ("g:" + al_str(nth(1n, ins))), "imm:0");
    } else if ((al_equal(op, 168n) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_equal(nth(1n, ins), nth(2n, ins)))) {
      return mapPut(tmap, ("f:" + al_str(nth(1n, ins))), "imm:0");
    } else if ((al_equal(op, 113n) &&
      (xavListLen(ins) >= 4n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_equal(nth(2n, ins), nth(3n, ins)))) {
      return mapPut(tmap, ("f:" + al_str(nth(1n, ins))), "imm:0");
    } else if ((al_equal(op, 180n) && (xavListLen(ins) >= 3n) && al_truthy(fixnump(nth(1n, ins))))) {
      const lbl = xavT2LblStr(nth(2n, ins));
      return mapPut(tmap, ("f:" + al_str(nth(1n, ins))), (rmap.has(lbl) ? ("imm:" + (rmap.get(lbl) ?? null)) : ("rodata:" + lbl)));
    } else if ((al_equal(op, 14n) &&
      (xavListLen(ins) >= 4n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))) &&
      al_truthy(fixnump(nth(3n, ins))))) {
      const boff = xavT2X64BaseFpOff(nth(2n, ins), tmap);
      const tc1 = xavT2TcAdd(al_map_get_or(tmap, ("g:" + al_str(nth(2n, ins))), null), nth(3n, ins));
      return mapPut(tmap, ("g:" + al_str(nth(1n, ins))), (al_truthy(fixnump(boff)) ? ("fp:" + al_str(al_wrap((boff + nth(3n, ins))))) : (stringp(tc1) ? tc1 : ("inst:" + al_str(idx)))));
    } else if ((al_equal(op, 1n) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      const sr = nth(2n, ins);
      const dk = ("g:" + al_str(nth(1n, ins)));
      if ((sr === 5n)) {
        return mapPut(tmap, dk, "fp:0");
      } else if ((sr === 4n)) {
        return mapPut(tmap, dk, (tmap.has("sp") ? (tmap.get("sp") ?? null) : ("inst:" + al_str(idx))));
      } else {
        const sk = ("g:" + al_str(sr));
        return mapPut(tmap, dk, (tmap.has(sk) ? (tmap.get(sk) ?? null) : ("inst:" + al_str(idx))));
      }
    } else if (((al_equal(op, 94n) || al_equal(op, 152n)) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      const sk = ("f:" + al_str(nth(2n, ins)));
      const dk = ("f:" + al_str(nth(1n, ins)));
      return mapPut(tmap, dk, (tmap.has(sk) ? (tmap.get(sk) ?? null) : ("inst:" + al_str(idx))));
    } else if ((al_truthy(fixnump(op)) &&
      (((op >= 86n) && (op <= 89n)) || (op === 184n) || (op === 185n)) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      const dk = ("f:" + al_str(nth(1n, ins)));
      const sk = ("f:" + al_str(nth(2n, ins)));
      const ta = (tmap.has(dk) ? (tmap.get(dk) ?? null) : null);
      const tb = (tmap.has(sk) ? (tmap.get(sk) ?? null) : null);
      const bop = ((op === 86n) ? "fadd" : ((op === 87n) ? "fsub" : ((op === 88n) ? "fmul" : ((op === 89n) ? "fdiv" : ((op === 184n) ? "fmin" : "fmax")))));
      return mapPut(tmap, dk, ((stringp(ta) && stringp(tb)) ? xavT2BinTok(bop, ta, tb) : ("inst:" + al_str(idx))));
    } else if (((al_equal(op, 90n) ||
        (al_equal(op, 262n) &&
          (xavListLen(ins) >= 4n) &&
          al_truthy(fixnump(nth(3n, ins))) &&
          (nth(3n, ins) >= 9n) &&
          (nth(3n, ins) <= 11n))) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      const dk = ("f:" + al_str(nth(1n, ins)));
      const sk = ("f:" + al_str(nth(2n, ins)));
      const ta = (tmap.has(sk) ? (tmap.get(sk) ?? null) : null);
      const tag = (al_equal(op, 90n) ? "(fsqrt " : ((nth(3n, ins) === 9n) ? "(ffloor " : ((nth(3n, ins) === 10n) ? "(fceil " : "(ftrunc ")));
      return mapPut(tmap, dk, (stringp(ta) ? (tag + ta + ")") : ("inst:" + al_str(idx))));
    } else if (((al_equal(op, 92n) || al_equal(op, 116n)) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      const dk = ("f:" + al_str(nth(1n, ins)));
      const sk = ((al_equal(op, 92n) ? "g:" : "f:") + al_str(nth(2n, ins)));
      const ta = (tmap.has(sk) ? (tmap.get(sk) ?? null) : null);
      const tag = (al_equal(op, 92n) ? "(i2f " : "(f32tof64 ");
      return mapPut(tmap, dk, (stringp(ta) ? (tag + ta + ")") : ("inst:" + al_str(idx))));
    } else if (((al_equal(op, 79n) || al_equal(op, 259n)) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      const sk = ("g:" + al_str(nth(2n, ins)));
      const dk = ("f:" + al_str(nth(1n, ins)));
      return mapPut(tmap, dk, (tmap.has(sk) ? (tmap.get(sk) ?? null) : ("inst:" + al_str(idx))));
    } else if (((al_equal(op, 80n) || al_equal(op, 260n)) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      const sk = ("f:" + al_str(nth(2n, ins)));
      const dk = ("g:" + al_str(nth(1n, ins)));
      return mapPut(tmap, dk, (tmap.has(sk) ? (tmap.get(sk) ?? null) : ("inst:" + al_str(idx))));
    } else if ((al_equal(op, 70n) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      const off = nth(2n, ins);
      const tk = ("tc:" + al_str(nth(2n, ins)));
      const dk = ("g:" + al_str(nth(1n, ins)));
      return mapPut(tmap, dk, (tmap.has(tk) ? (tmap.get(tk) ?? null) : ((off === 208n) ? "tc:catch" : ((off === 0n) ? "tc:off:0" : ("inst:" + al_str(idx))))));
    } else if (((al_equal(op, 2n) || al_equal(op, 95n)) &&
      (xavListLen(ins) >= 4n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))) &&
      al_truthy(fixnump(nth(3n, ins))))) {
      const boff = xavT2X64BaseFpOff(nth(2n, ins), tmap);
      const bk = ("g:" + al_str(nth(2n, ins)));
      const bt = (tmap.has(bk) ? (tmap.get(bk) ?? null) : null);
      const dk = ((al_equal(op, 95n) ? "f:" : "g:") + al_str(nth(1n, ins)));
      if (al_truthy(fixnump(boff))) {
        const mk = ("m:" + al_str(al_wrap((boff + nth(3n, ins)))));
        return mapPut(tmap, dk, (tmap.has(mk) ? (tmap.get(mk) ?? null) : ("inst:" + al_str(idx))));
      } else if ((al_truthy(xavT2HeapBaseTokP(bt)) &&
        (tmap.has("hclean") ||
          ((nth(3n, ins) === 3n) && tmap.has("f64clean")) ||
          tmap.has(("pc:" + bt))))) {
        return mapPut(tmap, dk, ("(load " + bt + " " + al_str(nth(3n, ins)) + ")"));
      } else {
        return mapPut(tmap, dk, ("inst:" + al_str(idx)));
      }
    } else {
      const [mkind, base, disp, width] = xavAmirMemInfo(ins);
      if (((mkind === 3n) || (mkind === 4n) || (mkind === 5n) || (mkind === 7n))) {
        return xavT2StepStoreX64(ins, idx, mkind, base, disp, width, tmap);
      } else {
        return xavT2StepTokX64Default(ins, idx, tmap);
      }
    }
  }
}

/** Power-of-two multiplier for AArch64 16-bit lane shift `sh` (`0..3` or `0/16/32/48`), or `0` if invalid. */
// local
function xavT2U16Mult(sh: bigint): unknown {
  if ((sh === 0n)) {
    return 1n;
  } else if (((sh === 1n) || (sh === 16n))) {
    return 65536n;
  } else if (((sh === 2n) || (sh === 32n))) {
    return 4294967296n;
  } else if (((sh === 3n) || (sh === 48n))) {
    return 281474976710656n;
  } else {
    return 0n;
  }
}

/** Shift unsigned 16-bit immediate `imm` left by `sh` (AArch64 hw `0..3` or bit-shift `0/16/32/48`) as full 64-bit integer. */
// local
function xavT2U16Shift(imm: bigint, sh: bigint): unknown {
  return ((imm & 65535n) * xavT2U16Mult(sh));
}

/** Replace the 16-bit lane at shift `sh` of unsigned 64-bit integer `ov` with `(imm & 0xffff)` (AArch64 `movk`). */
// local
function xavT2U16Insert(ov: unknown, imm: bigint, sh: bigint): unknown {
  const m = xavT2U16Mult(sh);
  if (al_equal(m, 0n)) {
    return null;
  } else {
    const oldLane = al_mod(al_div(ov, m), 65536n);
    return ((ov - (oldLane * m)) + ((imm & 65535n) * m));
  }
}

/** Format unsigned 64-bit integer `u` as signed two's-complement decimal string matching AIR-L `(i N)`. */
// local
function xavT2U64Sstr(u: unknown): string {
  return al_str(((u >= 9223372036854775808n) ? (u - 18446744073709551616n) : u));
}

/** True when AArch64 MIR opcode `op` writes no GPR/FP destination register (stores, branches, compares, barriers). */
// local
function xavT2A64NowriteOpP(op: unknown): boolean {
  switch (op) {
    case sym("str-x"):
    case sym("str-d"):
    case sym("stur-x"):
    case sym("stur-d"):
    case sym("str-w"):
    case sym("str-h"):
    case sym("str-b"):
    case sym("str-q"):
    case sym("stur-q"):
    case sym("stp-off"):
    case sym("stp-d-off"):
    case sym("stp-pre"):
    case sym("stp-q-off"):
    case sym("cmp-r"):
    case sym("cmp-i"):
    case sym("cmn-i"):
    case sym("tst-i"):
    case sym("tst-r"):
    case sym("fcmp-d"):
    case sym("fcmp-s"):
    case sym("b"):
    case sym("bcond"):
    case sym("cbz"):
    case sym("cbnz"):
    case sym("tbz"):
    case sym("tbnz"):
    case sym("ret"):
    case sym("br"):
    case sym("nop"):
    case sym("dmb"):
    case sym("dsb"):
    case sym("isb"):
    case sym("svc"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Fallback AArch64 token invalidation: uses exact `xav-a64-fp-dest-mask` for all FP/SIMD ops (including `fsqrt-d`)
 * and invalidates `g:dst` for GPR-writing ops.
 */
// local
function xavT2StepTokA64Default(ins: unknown, idx: bigint, tmap: unknown): unknown {
  const fm = xavA64FpDestMask(ins);
  const tok = ("inst:" + al_str(idx));
  if ((!(fm === 0n))) {
    return xavT2InvalMask(fm, 0n, 32n, "f:", tok, tmap);
  } else if (((!al_truthy(xavT2A64NowriteOpP(head(ins)))) &&
    (xavListLen(ins) >= 2n) &&
    al_truthy(fixnump(nth(1n, ins))))) {
    return mapPut(tmap, ("g:" + al_str(nth(1n, ins))), tok);
  } else {
    return tmap;
  }
}

/** Classify AArch64 fixed-offset store byte span `[lo, hi)` relative to `base`, returning `(values is-store base lo hi)`. */
// local
function xavT2A64StoreSpan(ins: readonly unknown[]): [boolean, bigint, bigint, bigint] {
  const op = head(ins);
  switch (op) {
    case sym("stur-x"):
    case sym("str-x"):
    case sym("stur-d"):
    case sym("str-d"):
    {
      const o = xavI3(ins);
      return [true, xavI2(ins), o, al_wrap((o + 8n))];
    }
    case sym("stur-w"):
    case sym("str-w"):
    case sym("stur-s"):
    case sym("str-s"):
    {
      const o = xavI3(ins);
      return [true, xavI2(ins), o, al_wrap((o + 4n))];
    }
    case sym("stur-h"):
    case sym("str-h"):
    {
      const o = xavI3(ins);
      return [true, xavI2(ins), o, al_wrap((o + 2n))];
    }
    case sym("stur-b"):
    case sym("str-b"):
    {
      const o = xavI3(ins);
      return [true, xavI2(ins), o, al_wrap((o + 1n))];
    }
    case sym("stur-q"):
    case sym("str-q"):
    {
      const o = xavI3(ins);
      return [true, xavI2(ins), o, al_wrap((o + 16n))];
    }
    case sym("stp-off"):
    case sym("stp-d-off"):
    case sym("stp-pre"):
    {
      const o = al_wrap((8n * xavI4(ins)));
      return [true, xavI3(ins), o, al_wrap((o + 16n))];
    }
    case sym("stp-q-off"):
    {
      const o = al_wrap((16n * xavI4(ins)));
      return [true, xavI3(ins), o, al_wrap((o + 32n))];
    }
    default:
    {
      return [null, -1n, 0n, 0n];
    }
  }
}

/** True when AArch64 instruction `ins` is a register-indexed or atomic store (unknown byte offset -> drop all `m:*`). */
// local
function xavT2A64DynStoreP(ins: readonly unknown[]): boolean {
  switch (head(ins)) {
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
    case sym("stlr-x"):
    case sym("stlr-w"):
    case sym("stlr-h"):
    case sym("stlr-b"):
    case sym("stlxr-x"):
    case sym("stlxr-w"):
    case sym("stlxr-h"):
    case sym("stlxr-b"):
    case sym("casal-x"):
    case sym("casal-w"):
    case sym("casal-h"):
    case sym("casal-b"):
    case sym("ldaddal-x"):
    case sym("ldaddal-w"):
    case sym("ldaddal-h"):
    case sym("ldaddal-b"):
    case sym("swpal-x"):
    case sym("swpal-w"):
    case sym("swpal-h"):
    case sym("swpal-b"):
    case sym("ldsetal-x"):
    case sym("ldsetal-w"):
    case sym("ldclral-x"):
    case sym("ldclral-w"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Resolve AArch64 base register `base` (`29`=x29, `31`=sp via `"sp"`, `28`=TC `'tc`, or `g:base` `"fp:D"`). */
// local
function xavT2A64BaseFpOff(base: bigint, tmap: unknown): unknown {
  if ((base === 29n)) {
    return 0n;
  } else if ((base === 28n)) {
    return sym("tc");
  } else if ((base === 31n)) {
    if (tmap.has("sp")) {
      return xavT2ParseFpOff((tmap.get("sp") ?? null));
    } else {
      return null;
    }
  } else {
    const bk = ("g:" + al_str(base));
    if (tmap.has(bk)) {
      return xavT2ParseFpOff((tmap.get(bk) ?? null));
    } else {
      return null;
    }
  }
}

/** Look up AArch64 stored source value token (`fp-p` for `dN`, else `xN` with `31` = `xzr` -> `"imm:0"`). */
// local
function xavT2A64SrcTok(r: bigint, fpP: boolean, idx: bigint, tmap: unknown): string {
  if (((!al_truthy(fpP)) && (r === 31n))) {
    return "imm:0";
  } else {
    const sk = ((al_truthy(fpP) ? "f:" : "g:") + al_str(r));
    if (tmap.has(sk)) {
      return (tmap.get(sk) ?? null);
    } else {
      return ("inst:" + al_str(idx));
    }
  }
}

/**
 * Step AArch64 fixed-offset store `ins` spanning `[lo, hi)` relative to `base`: preserve `m:*` ONLY on `x28` TC
 * stores, proven TC catch-stack slots (`"tc:catch"`), proven frame offsets (invalidating overlaps & recording 8-byte
 * `str`/`stur`/`stp`), or provably heap bases (`xav-t2-heap-base-tok-p`, clearing `"hclean"`); any unknown/non-heap
 * base drops ALL `m:*` & `hclean`.
 */
// local
function xavT2StepStoreA64(ins: unknown, idx: bigint, base: bigint, lo: bigint, hi: bigint, tmap: unknown): unknown {
  const op = head(ins);
  const boff = xavT2A64BaseFpOff(base, tmap);
  const bt = al_map_get_or(tmap, ("g:" + al_str(base)), null);
  if (al_eq(boff, sym("tc"))) {
    return xavT2DropTcOverlap(mapKeys(tmap), lo, hi, tmap);
  } else if (al_equal(bt, "tc:catch")) {
    return xavT2DropAllTc(mapKeys(tmap), tmap);
  } else if (al_truthy(fixnump(boff))) {
    const elo = al_wrap((boff + lo));
    const ehi = al_wrap((boff + hi));
    const td = xavT2DropMemOverlap(mapKeys(tmap), elo, ehi, tmap);
    if (((al_eq(op, sym("str-x")) ||
        al_eq(op, sym("str-d")) ||
        al_eq(op, sym("stur-x")) ||
        al_eq(op, sym("stur-d"))) &&
      (xavListLen(ins) >= 4n) &&
      al_truthy(fixnump(nth(1n, ins))))) {
      return mapPut(td, ("m:" + al_str(elo)), xavT2A64SrcTok(nth(1n, ins), (al_eq(op, sym("str-d")) || al_eq(op, sym("stur-d"))), idx, tmap));
    } else if (((al_eq(op, sym("stp-off")) || al_eq(op, sym("stp-d-off"))) &&
      (xavListLen(ins) >= 5n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      const fpP = al_eq(op, sym("stp-d-off"));
      const t1 = mapPut(td, ("m:" + al_str(elo)), xavT2A64SrcTok(nth(1n, ins), fpP, idx, tmap));
      return mapPut(t1, ("m:" + al_str(al_wrap((elo + 8n)))), xavT2A64SrcTok(nth(2n, ins), fpP, idx, tmap));
    } else if ((al_eq(op, sym("stp-pre")) && (base === 31n))) {
      return mapPut(td, "sp", ("fp:" + al_str(elo)));
    } else {
      return td;
    }
  } else if (((base === 29n) || (base === 31n))) {
    return xavT2DropAllMem(mapKeys(tmap), tmap);
  } else if (((!(base === 28n)) && al_truthy(xavT2HeapBaseTokP(bt)))) {
    const t0 = xavT2DropHclean(tmap);
    if (((lo < 11n) && (3n < hi) && (!al_truthy(xavT2FreshAllocTokP(bt))))) {
      return mapDel(t0, "f64clean");
    } else {
      return t0;
    }
  } else {
    return xavT2DropAllMem(mapKeys(tmap), mapDel(xavT2DropHclean(tmap), "f64clean"));
  }
}

/**
 * Step AArch64 `sub-i`/`add-i`/`add-i12`: propagate `fp:D±imm` (including `sp` updates) and exact TC catch-stack
 * offsets (`tc:off:D` -> `tc:catch` at `>= 8704`).
 */
// local
function xavT2A64StepAddsubI(op: unknown, dst: bigint, src: bigint, imm: bigint, idx: bigint, tmap: unknown): unknown {
  const delta = (al_eq(op, sym("sub-i")) ? al_wrap((0n - imm)) : imm);
  const boff = xavT2A64BaseFpOff(src, tmap);
  if ((dst === 29n)) {
    return xavT2DropAllMem(mapKeys(tmap), mapDel(mapPut(tmap, "g:29", ("inst:" + al_str(idx))), "sp"));
  } else if (al_truthy(fixnump(boff))) {
    const tok = ("fp:" + al_str(al_wrap((boff + delta))));
    if ((dst === 31n)) {
      return mapPut(tmap, "sp", tok);
    } else {
      return mapPut(tmap, ("g:" + al_str(dst)), tok);
    }
  } else if (al_eq(boff, sym("tc"))) {
    const tc1 = xavT2TcAdd("tc:off:0", delta);
    return mapPut(tmap, ("g:" + al_str(dst)), (stringp(tc1) ? tc1 : ("inst:" + al_str(idx))));
  } else {
    const tc1 = xavT2TcAdd(al_map_get_or(tmap, ("g:" + al_str(src)), null), delta);
    return mapPut(tmap, ("g:" + al_str(dst)), (stringp(tc1) ? tc1 : ("inst:" + al_str(idx))));
  }
}

/** Step AArch64 `add-r`/`sub-r`: carry `fp:D±K` forward when one operand is `fp:D` and the offset is `imm:K`. */
// local
function xavT2A64StepAddsubR(op: unknown, dst: bigint, s1: bigint, s2: bigint, idx: bigint, tmap: unknown): unknown {
  if ((dst === 29n)) {
    return xavT2DropAllMem(mapKeys(tmap), mapDel(mapPut(tmap, "g:29", ("inst:" + al_str(idx))), "sp"));
  } else if ((dst === 31n)) {
    return tmap;
  } else {
    const b1 = ((s1 === 31n) ? null : xavT2A64BaseFpOff(s1, tmap));
    const k2 = xavT2ParseImmFx(((s2 === 31n) ? "imm:0" : al_map_get_or(tmap, ("g:" + al_str(s2)), null)));
    const b2 = ((al_eq(op, sym("add-r")) && (!(s2 === 31n))) ? xavT2A64BaseFpOff(s2, tmap) : null);
    const k1 = (
      al_eq(op, sym("add-r"))
        ? xavT2ParseImmFx(((s1 === 31n) ? "imm:0" : al_map_get_or(tmap, ("g:" + al_str(s1)), null)))
        : null
    );
    const dk = ("g:" + al_str(dst));
    if ((al_truthy(fixnump(b1)) && al_truthy(fixnump(k2)))) {
      return mapPut(tmap, dk, ("fp:" + al_str((al_eq(op, sym("sub-r")) ? al_wrap((b1 - k2)) : al_wrap((b1 + k2))))));
    } else if ((al_truthy(fixnump(b2)) && al_truthy(fixnump(k1)))) {
      return mapPut(tmap, dk, ("fp:" + al_str(al_wrap((b2 + k1)))));
    } else {
      return mapPut(tmap, dk, ("inst:" + al_str(idx)));
    }
  }
}

/**
 * Advance value-token map `tmap` across one AArch64 MIR instruction `ins` at `idx` using rodata map `rmap`, proven
 * frame `pro-sp`, and `lbl-to-air`.
 */
// local
function xavT2StepTokA64(ins: unknown, idx: bigint, rmap: unknown, proSp: unknown, lblToAir: unknown, tmap: unknown): unknown {
  if ((!pairp(ins))) {
    return tmap;
  } else {
    const op = head(ins);
    if (al_eq(op, sym("lbl"))) {
      return tmap;
    } else if ((al_eq(op, sym("bl")) || al_eq(op, sym("blr")))) {
      const tgt = ((al_eq(op, sym("bl")) && pairp(tail(ins)) && stringp(nth(1n, ins))) ? nth(1n, ins) : null);
      return xavT2StepCallTok("a64", tgt, lblToAir, idx, tmap);
    } else if (al_equal(ins, [sym("mov-rr"), 29n, 31n])) {
      return mapPut(mapPut(tmap, "sp", "fp:0"), "g:29", "fp:0");
    } else if (al_equal(ins, [sym("mov-rr"), 31n, 29n])) {
      return mapPut(tmap, "sp", "fp:0");
    } else if ((al_eq(op, sym("fmov-di")) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      return mapPut(tmap, ("f:" + al_str(nth(1n, ins))), ("imm:" + xavT2A64FmovImm8Str(nth(2n, ins))));
    } else if ((al_eq(op, sym("v-movi0")) && (xavListLen(ins) >= 2n) && al_truthy(fixnump(nth(1n, ins))))) {
      return mapPut(tmap, ("f:" + al_str(nth(1n, ins))), "imm:0");
    } else if ((al_eq(op, sym("movz")) &&
      (xavListLen(ins) >= 4n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))) &&
      al_truthy(fixnump(nth(3n, ins))))) {
      return mapPut(tmap, ("g:" + al_str(nth(1n, ins))), ("imm:" + xavT2U64Sstr(xavT2U16Shift(nth(2n, ins), nth(3n, ins)))));
    } else if ((al_eq(op, sym("movn")) &&
      (xavListLen(ins) >= 4n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))) &&
      al_truthy(fixnump(nth(3n, ins))))) {
      return mapPut(tmap, ("g:" + al_str(nth(1n, ins))), ("imm:" + xavT2U64Sstr((18446744073709551615n - xavT2U16Shift(nth(2n, ins), nth(3n, ins))))));
    } else if ((al_eq(op, sym("movk")) &&
      (xavListLen(ins) >= 4n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))) &&
      al_truthy(fixnump(nth(3n, ins))))) {
      const dk = ("g:" + al_str(nth(1n, ins)));
      const old = (tmap.has(dk) ? (tmap.get(dk) ?? null) : null);
      if ((stringp(old) && (al_len(old) > 4n) && al_truthy(stringEqAt(old, 0n, "imm:")))) {
        const ov0 = stringToNumber(al_sub(old, 4n, al_len(old)));
        const ov = ((ov0 < 0n) ? (ov0 + 18446744073709551616n) : ov0);
        const nv = xavT2U16Insert(ov, nth(2n, ins), nth(3n, ins));
        return mapPut(tmap, dk, ((nv === null) ? ("inst:" + al_str(idx)) : ("imm:" + xavT2U64Sstr(nv))));
      } else {
        return mapPut(tmap, dk, ("inst:" + al_str(idx)));
      }
    } else if (((al_eq(op, sym("adrp")) || al_eq(op, sym("adr-lbl"))) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))))) {
      return mapPut(tmap, ("g:" + al_str(nth(1n, ins))), ("rodata:" + xavT2LblStr(nth(2n, ins))));
    } else if ((al_eq(op, sym("add-lo12")) && (xavListLen(ins) >= 4n) && al_truthy(fixnump(nth(1n, ins))))) {
      return mapPut(tmap, ("g:" + al_str(nth(1n, ins))), ("rodata:" + xavT2LblStr(nth(3n, ins))));
    } else if ((al_eq(op, sym("mov-rr")) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      const sr = nth(2n, ins);
      const dk = ("g:" + al_str(nth(1n, ins)));
      if ((sr === 29n)) {
        return mapPut(tmap, dk, "fp:0");
      } else if ((sr === 31n)) {
        return mapPut(tmap, dk, al_map_get_or(tmap, "sp", ("inst:" + al_str(idx))));
      } else {
        const sk = ("g:" + al_str(sr));
        return mapPut(tmap, dk, (tmap.has(sk) ? (tmap.get(sk) ?? null) : ("inst:" + al_str(idx))));
      }
    } else if (((al_eq(op, sym("fmov-dd")) || al_eq(op, sym("v-mov"))) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      const sk = ("f:" + al_str(nth(2n, ins)));
      const dk = ("f:" + al_str(nth(1n, ins)));
      return mapPut(tmap, dk, (tmap.has(sk) ? (tmap.get(sk) ?? null) : ("inst:" + al_str(idx))));
    } else if ((al_eq(op, sym("fmov-dx")) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      const dk = ("f:" + al_str(nth(1n, ins)));
      const sk = ("g:" + al_str(nth(2n, ins)));
      return mapPut(tmap, dk, ((nth(2n, ins) === 31n) ? "imm:0" : (tmap.has(sk) ? (tmap.get(sk) ?? null) : ("inst:" + al_str(idx)))));
    } else if ((al_eq(op, sym("fmov-xd")) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      const sk = ("f:" + al_str(nth(2n, ins)));
      const dk = ("g:" + al_str(nth(1n, ins)));
      return mapPut(tmap, dk, (tmap.has(sk) ? (tmap.get(sk) ?? null) : ("inst:" + al_str(idx))));
    } else if (((al_eq(op, sym("fadd-d")) ||
        al_eq(op, sym("fsub-d")) ||
        al_eq(op, sym("fmul-d")) ||
        al_eq(op, sym("fdiv-d")) ||
        al_eq(op, sym("fmin-d")) ||
        al_eq(op, sym("fmax-d"))) &&
      (xavListLen(ins) >= 4n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))) &&
      al_truthy(fixnump(nth(3n, ins))))) {
      const dk = ("f:" + al_str(nth(1n, ins)));
      const ta = (
        tmap.has(("f:" + al_str(nth(2n, ins))))
          ? (tmap.get(("f:" + al_str(nth(2n, ins)))) ?? null)
          : null
      );
      const tb = (
        tmap.has(("f:" + al_str(nth(3n, ins))))
          ? (tmap.get(("f:" + al_str(nth(3n, ins)))) ?? null)
          : null
      );
      const bop = (al_eq(op, sym("fadd-d")) ? "fadd" : (al_eq(op, sym("fsub-d")) ? "fsub" : (al_eq(op, sym("fmul-d")) ? "fmul" : (al_eq(op, sym("fdiv-d")) ? "fdiv" : (al_eq(op, sym("fmin-d")) ? "fmin" : "fmax")))));
      return mapPut(tmap, dk, ((stringp(ta) && stringp(tb)) ? xavT2BinTok(bop, ta, tb) : ("inst:" + al_str(idx))));
    } else if (((al_eq(op, sym("fneg-d")) ||
        al_eq(op, sym("fsqrt-d")) ||
        al_eq(op, sym("frintm-d")) ||
        al_eq(op, sym("frintp-d")) ||
        al_eq(op, sym("frintz-d")) ||
        al_eq(op, sym("fcvt-ds")) ||
        al_eq(op, sym("scvtf-dx"))) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      const dk = ("f:" + al_str(nth(1n, ins)));
      const sk = ((al_eq(op, sym("scvtf-dx")) ? "g:" : "f:") + al_str(nth(2n, ins)));
      const ta = ((al_eq(op, sym("scvtf-dx")) && (nth(2n, ins) === 31n)) ? "imm:0" : (tmap.has(sk) ? (tmap.get(sk) ?? null) : null));
      const tag = (al_eq(op, sym("fneg-d")) ? "(fneg " : (al_eq(op, sym("fsqrt-d")) ? "(fsqrt " : (al_eq(op, sym("frintm-d")) ? "(ffloor " : (al_eq(op, sym("frintp-d")) ? "(fceil " : (al_eq(op, sym("frintz-d")) ? "(ftrunc " : (al_eq(op, sym("scvtf-dx")) ? "(i2f " : "(f32tof64 "))))));
      return mapPut(tmap, dk, (stringp(ta) ? (tag + ta + ")") : ("inst:" + al_str(idx))));
    } else if (((al_eq(op, sym("sub-i")) || al_eq(op, sym("add-i")) || al_eq(op, sym("add-i12"))) &&
      (xavListLen(ins) >= 4n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))) &&
      al_truthy(fixnump(nth(3n, ins))))) {
      const imm = (al_eq(op, sym("add-i12")) ? al_wrap((nth(3n, ins) << 12n)) : nth(3n, ins));
      return xavT2A64StepAddsubI(op, nth(1n, ins), nth(2n, ins), imm, idx, tmap);
    } else if (((al_eq(op, sym("add-r")) || al_eq(op, sym("sub-r"))) &&
      (xavListLen(ins) >= 4n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))) &&
      al_truthy(fixnump(nth(3n, ins))))) {
      return xavT2A64StepAddsubR(op, nth(1n, ins), nth(2n, ins), nth(3n, ins), idx, tmap);
    } else if (((al_eq(op, sym("ldr-x")) ||
        al_eq(op, sym("ldr-d")) ||
        al_eq(op, sym("ldur-x")) ||
        al_eq(op, sym("ldur-d"))) &&
      (xavListLen(ins) >= 4n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))) &&
      al_truthy(fixnump(nth(3n, ins))))) {
      const boff = xavT2A64BaseFpOff(nth(2n, ins), tmap);
      const bk = ("g:" + al_str(nth(2n, ins)));
      const bt = (tmap.has(bk) ? (tmap.get(bk) ?? null) : null);
      const dk = (((al_eq(op, sym("ldr-d")) || al_eq(op, sym("ldur-d"))) ? "f:" : "g:") + al_str(nth(1n, ins)));
      if (al_truthy(fixnump(boff))) {
        const mk = ("m:" + al_str(al_wrap((boff + nth(3n, ins)))));
        return mapPut(tmap, dk, (tmap.has(mk) ? (tmap.get(mk) ?? null) : ("inst:" + al_str(idx))));
      } else if ((al_eq(boff, sym("tc")) && (al_eq(op, sym("ldr-x")) || al_eq(op, sym("ldur-x"))))) {
        const off = nth(3n, ins);
        const tk = ("tc:" + al_str(nth(3n, ins)));
        return mapPut(tmap, dk, (tmap.has(tk) ? (tmap.get(tk) ?? null) : ((off === 208n) ? "tc:catch" : ("inst:" + al_str(idx)))));
      } else if (((nth(3n, ins) === 0n) &&
        stringp(bt) &&
        (al_len(bt) > 7n) &&
        al_truthy(stringEqAt(bt, 0n, "rodata:")))) {
        const lbl = al_sub(bt, 7n, al_len(bt));
        return mapPut(tmap, dk, (rmap.has(lbl) ? ("imm:" + (rmap.get(lbl) ?? null)) : bt));
      } else if ((al_truthy(xavT2HeapBaseTokP(bt)) &&
        (tmap.has("hclean") ||
          ((nth(3n, ins) === 3n) && tmap.has("f64clean")) ||
          tmap.has(("pc:" + bt))))) {
        return mapPut(tmap, dk, ("(load " + bt + " " + al_str(nth(3n, ins)) + ")"));
      } else {
        return mapPut(tmap, dk, ("inst:" + al_str(idx)));
      }
    } else if (((al_eq(op, sym("ldp-off")) || al_eq(op, sym("ldp-d-off"))) &&
      (xavListLen(ins) >= 5n) &&
      al_truthy(fixnump(nth(3n, ins))) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_truthy(fixnump(nth(2n, ins))) &&
      al_truthy(fixnump(nth(4n, ins))))) {
      const boff = xavT2A64BaseFpOff(nth(3n, ins), tmap);
      const pfx = (al_eq(op, sym("ldp-d-off")) ? "f:" : "g:");
      if (al_truthy(fixnump(boff))) {
        const d0 = al_wrap((boff + al_wrap((nth(4n, ins) * 8n))));
        const m1 = ("m:" + al_str(d0));
        const m2 = ("m:" + al_str(al_wrap((d0 + 8n))));
        const t1 = mapPut(tmap, (pfx + al_str(nth(1n, ins))), (tmap.has(m1) ? (tmap.get(m1) ?? null) : ("inst:" + al_str(idx))));
        return mapPut(t1, (pfx + al_str(nth(2n, ins))), (tmap.has(m2) ? (tmap.get(m2) ?? null) : ("inst:" + al_str(idx))));
      } else {
        return mapPut(mapPut(tmap, (pfx + al_str(nth(1n, ins))), ("inst:" + al_str(idx))), (pfx + al_str(nth(2n, ins))), ("inst:" + al_str(idx)));
      }
    } else if (al_truthy(xavT2A64DynStoreP(ins))) {
      const b = ((xavListLen(ins) >= 3n) ? nth(2n, ins) : -1n);
      const bt = (al_truthy(fixnump(b)) ? al_map_get_or(tmap, ("g:" + al_str(b)), null) : null);
      const t1 = (
        (al_truthy(fixnump(b)) &&
          (!(b === 29n)) &&
          (!(b === 31n)) &&
          (!(b === 28n)) &&
          al_truthy(xavT2HeapBaseTokP(bt)))
          ? mapDel(xavT2DropHclean(tmap), "f64clean")
          : xavT2DropAllMem(mapKeys(tmap), mapDel(xavT2DropHclean(tmap), "f64clean"))
      );
      return xavT2StepTokA64Default(ins, idx, t1);
    } else {
      const [isSt, base, lo, hi] = xavT2A64StoreSpan(ins);
      if (al_truthy(isSt)) {
        return xavT2StepStoreA64(ins, idx, base, lo, hi, tmap);
      } else {
        return xavT2StepTokA64Default(ins, idx, tmap);
      }
    }
  }
}

/** True when token map key `k` is a per-callee call ordinal (`"cc:C"` or `"rcc:T"`). */
// local
function xavT2CcKeyP(k: unknown): boolean {
  return (
    stringp(k)
      ? al_or(
        ((al_len(k) >= 3n) ? stringEqAt(k, 0n, "cc:") : null),
        () => ((al_len(k) >= 4n) ? stringEqAt(k, 0n, "rcc:") : null)
      )
      : null
  );
}

/** Poison any `"cc:C"` key present in `m2` that is absent from `m1`. */
// local
function xavT2TmapMeetCc2(ks: unknown, m1: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return acc;
  } else {
    const k = head(ks);
    return xavT2TmapMeetCc2(tail(ks), m1, ((al_truthy(xavT2CcKeyP(k)) && (!m1.has(k))) ? mapPut(acc, k, "?") : acc));
  }
}

/**
 * Meet two token maps `m1` and `m2`: keep equal `(k . v)`, join 2-way `(phi A B)` base tokens on value keys (minting
 * `"pc:<phi>"` when neither side carried `phi` dirty), join `"us:*"` single-site call maps, and poison `"cc:C"` to `"?"`.
 */
// local
function xavT2TmapMeet(ks: unknown, m1: unknown, m2: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return xavT2TmapMeetUs2(mapKeys(m2), m1, m2, xavT2TmapMeetCc2(mapKeys(m2), m1, acc));
  } else {
    const k = head(ks);
    return xavT2TmapMeet(tail(ks), m1, m2, ((m2.has(k) && al_equal((m1.get(k) ?? null), (m2.get(k) ?? null))) ? mapPut(acc, k, (m1.get(k) ?? null)) : (al_truthy(xavT2UsKeyP(k)) ? mapPut(acc, k, (m2.has(k) ? "!" : (m1.get(k) ?? null))) : ((m2.has(k) && al_truthy(xavT2ValKeyP(k))) ? (() => {
      const j = xavT2PhiMeet((m1.get(k) ?? null), (m2.get(k) ?? null));
      if (stringp(j)) {
        const a1 = mapPut(acc, k, j);
        if ((al_truthy(xavStrStartsWithP(j, "(phi ")) && al_truthy(xavT2PhiCanMintP(m1, m2, j)))) {
          return mapPut(a1, ("pc:" + j), "1");
        } else {
          return a1;
        }
      } else {
        return acc;
      }
    })() : (al_truthy(xavT2CcKeyP(k)) ? mapPut(acc, k, "?") : acc)))));
  }
}

/** True when token maps `m1` and `m2` have identical keys and equal values. */
// local
function xavT2TmapEqP(ks: unknown, m1: unknown, m2: unknown): boolean {
  if ((!pairp(ks))) {
    return true;
  } else if ((m2.has(head(ks)) && al_equal((m1.get(head(ks)) ?? null), (m2.get(head(ks)) ?? null)))) {
    return xavT2TmapEqP(tail(ks), m1, m2);
  } else {
    return null;
  }
}

/** True when AArch64 opcode `op` terminates a basic block. */
// local
function xavT2A64TermP(op: unknown): boolean {
  switch (op) {
    case sym("b"):
    case sym("br"):
    case sym("ret"):
    case sym("bcond"):
    case sym("cbz"):
    case sym("cbnz"):
    case sym("tbz"):
    case sym("tbnz"):
    case sym("brk"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Build `(bmap l2b)` for an AArch64 instruction vector `imap[0..n)`. */
// local
function xavT2A64IndexLoop(imap: unknown, idx: bigint, n: bigint, curS: bigint, nb: bigint, prevTerm: boolean, blksRev: unknown, l2b: unknown): unknown {
  if ((idx >= n)) {
    const b2 = ((idx > curS) ? cons(cons(curS, idx), blksRev) : blksRev);
    return [xavT2ListToVec(reverse(b2)), l2b];
  } else {
    const ins = al_vec_ref(imap, idx);
    const op = (pairp(ins) ? head(ins) : null);
    const isLbl = al_eq(op, sym("lbl"));
    const split = ((idx > curS) ? (al_truthy(isLbl) ? isLbl : prevTerm) : null);
    const blks1 = (al_truthy(split) ? cons(cons(curS, idx), blksRev) : blksRev);
    const ns = (al_truthy(split) ? idx : curS);
    const nb1 = (al_truthy(split) ? al_wrap((nb + 1n)) : nb);
    const l2b1 = ((al_truthy(isLbl) && pairp(tail(ins))) ? mapPut(l2b, xavLblKey(nth(1n, ins)), nb1) : l2b);
    return xavT2A64IndexLoop(imap, al_wrap((idx + 1n)), n, ns, nb1, xavT2A64TermP(op), blks1, l2b1);
  }
}

/** Build `tbl-lbl -> target-lbls` map from AArch64 jump-table metadata `jtbls`. */
// local
function xavT2A64JtblMap(jtbls: unknown, acc: unknown): unknown {
  if ((!pairp(jtbls))) {
    return acc;
  } else {
    const jt = head(jtbls);
    return xavT2A64JtblMap(tail(jtbls), ((pairp(jt) && stringp(head(jt))) ? mapPut(acc, head(jt), tail(jt)) : acc));
  }
}

/** Scan AArch64 block `[i, e)` backwards for a jump-table label reference in `jtbl-m`, returning its slot list or nil. */
// local
function xavT2A64FindJtbl(imap: unknown, s: bigint, i: bigint, jtblM: unknown): unknown {
  if ((i < s)) {
    return null;
  } else {
    const ins = al_vec_ref(imap, i);
    const op = (pairp(ins) ? head(ins) : null);
    const lbl = (((al_eq(op, sym("adrp")) || al_eq(op, sym("adr-lbl"))) && (xavListLen(ins) >= 3n)) ? xavAirId(nth(2n, ins)) : ((al_eq(op, sym("add-lo12")) && (xavListLen(ins) >= 4n)) ? xavAirId(nth(3n, ins)) : null));
    if ((stringp(lbl) && jtblM.has(lbl))) {
      return (jtblM.get(lbl) ?? null);
    } else {
      return xavT2A64FindJtbl(imap, s, al_wrap((i - 1n)), jtblM);
    }
  }
}

/** Resolve AArch64 jump-table label list `slots` into intra-function block IDs via `l2b`. */
// local
function xavT2A64JtblSuccs(slots: unknown, l2b: unknown, acc: unknown): unknown {
  if ((!pairp(slots))) {
    return acc;
  } else {
    const tk = xavLblKey(head(slots));
    return xavT2A64JtblSuccs(tail(slots), l2b, (l2b.has(tk) ? cons((l2b.get(tk) ?? null), acc) : acc));
  }
}

/** Compute intra-function CFG successor block IDs for AArch64 block `b` in `[0, nb)`. */
// local
function xavT2A64BlkSuccs(b: bigint, nb: bigint, bmap: unknown, imap: unknown, l2b: unknown, jtblM: unknown): unknown {
  const rng = al_at(bmap, b);
  const s = head(rng);
  const e = tail(rng);
  const ins0 = al_vec_ref(imap, al_wrap((e - 1n)));
  const op0 = (pairp(ins0) ? head(ins0) : null);
  const fall = ((al_wrap((b + 1n)) < nb) ? [al_wrap((b + 1n))] : null);
  switch (op0) {
    case sym("ret"):
    case sym("brk"):
    {
      return null;
    }
    case sym("b"):
    {
      const tk = (pairp(tail(ins0)) ? xavLblKey(nth(1n, ins0)) : null);
      if (((!(tk === null)) && l2b.has(tk))) {
        return [(l2b.get(tk) ?? null)];
      } else {
        return null;
      }
    }
    case sym("bcond"):
    case sym("cbz"):
    case sym("cbnz"):
    case sym("tbz"):
    case sym("tbnz"):
    {
      const tgt = (((al_eq(op0, sym("tbz")) || al_eq(op0, sym("tbnz"))) && (xavListLen(ins0) >= 4n)) ? nth(3n, ins0) : ((xavListLen(ins0) >= 3n) ? nth(2n, ins0) : null));
      const tk = ((tgt === null) ? null : xavLblKey(tgt));
      if (((!(tk === null)) && l2b.has(tk))) {
        return cons((l2b.get(tk) ?? null), fall);
      } else {
        return fall;
      }
    }
    case sym("br"):
    {
      if ((al_len(jtblM) > 0n)) {
        const slots = xavT2A64FindJtbl(imap, s, al_wrap((e - 2n)), jtblM);
        if (pairp(slots)) {
          return xavT2A64JtblSuccs(slots, l2b, null);
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
    default:
    {
      return fall;
    }
  }
}

/**
 * Return target local block ID when `ins` takes the address of a local label (`(15 dst lbl)` on x64,
 * `(adr-lbl dst lbl)` / `(adr-lbl-add dst lbl ...)` on AArch64), or `-1` otherwise.
 */
// local
function xavT2InstAddrBlk(arch: string, ins: unknown, l2b: unknown): bigint {
  if ((!(pairp(ins) && (xavListLen(ins) >= 3n)))) {
    return -1n;
  } else if (al_equal(arch, "a64")) {
    if ((al_eq(head(ins), sym("adr-lbl")) || al_eq(head(ins), sym("adr-lbl-add")))) {
      const k = xavLblKey(nth(2n, ins));
      if (l2b.has(k)) {
        return (l2b.get(k) ?? null);
      } else {
        return -1n;
      }
    } else {
      return -1n;
    }
  } else if (al_equal(head(ins), 15n)) {
    const k = xavLblKey(nth(2n, ins));
    if (l2b.has(k)) {
      return (l2b.get(k) ?? null);
    } else {
      return -1n;
    }
  } else {
    return -1n;
  }
}

/** True when `ins` is a direct or indirect call instruction on `arch`. */
// local
function xavT2InstCallP(arch: string, ins: unknown): boolean {
  return (
    pairp(ins)
      ? (
        al_equal(arch, "a64")
          ? (al_eq(head(ins), sym("bl")) || al_eq(head(ins), sym("blr")))
          : (al_equal(head(ins), 9n) || al_equal(head(ins), 59n))
      )
      : null
  );
}

/** Append `(hb ct outer-act)` catch-unwind edges for every active handler block `hb` in `hks`. */
// local
function xavT2PushCatchEdges(hks: unknown, ct: unknown, act1: unknown, acc: unknown): unknown {
  if ((!pairp(hks))) {
    return acc;
  } else {
    const hb = head(hks);
    return xavT2PushCatchEdges(tail(hks), ct, act1, cons([hb, ct, mapDel(act1, hb)], acc));
  }
}

/** Union keys of `m1` into `m2`. */
// local
function xavT2SetUnion(ks: unknown, m1: unknown, m2: unknown): unknown {
  if ((!pairp(ks))) {
    return m2;
  } else {
    const k = head(ks);
    return xavT2SetUnion(tail(ks), m1, (m2.has(k) ? m2 : mapPut(m2, k, true)));
  }
}

/**
 * Step value tokens through one basic block `[i, end)`, tracking active catch handlers `act`, collecting catch-unwind
 * edges `cedges`, and optionally recording pre-instruction snapshots for `want-idxs`.
 */
// local
function xavT2StepBlk(arch: string, imap: unknown, i: bigint, end: bigint, l2b: unknown, cdefs: unknown, rmap: unknown, proSp: unknown, lblToAir: unknown, wantIdxs: unknown, snapP: boolean, tmap: unknown, snaps: unknown, act: unknown, cedges: unknown): unknown {
  if ((i >= end)) {
    return [tmap, snaps, act, cedges];
  } else {
    const snaps1 = ((al_truthy(snapP) && wantIdxs.has(i)) ? mapPut(snaps, i, tmap) : snaps);
    const ins = al_vec_ref(imap, i);
    const hb = (al_truthy(snapP) ? -1n : xavT2InstAddrBlk(arch, ins, l2b));
    const act1 = ((hb >= 0n) ? mapPut(act, hb, true) : act);
    const cedges1 = (al_truthy(snapP) ? cedges : ((hb >= 0n) ? cons([hb, xavT2CatchKeepTokens(mapKeys(tmap), tmap, new Map()), mapDel(act1, hb)], cedges) : (((al_len(act1) > 0n) && al_truthy(xavT2InstCallP(arch, ins))) ? xavT2PushCatchEdges(mapKeys(act1), xavT2CatchKeepTokens(mapKeys(tmap), tmap, new Map()), act1, cedges) : cedges)));
    const t1 = (cdefs.has(i) ? xavT2ApplyCdefs(arch, ins, (cdefs.get(i) ?? null), tmap) : (al_equal(arch, "a64") ? xavT2StepTokA64(ins, i, rmap, proSp, lblToAir, tmap) : xavT2StepTokX64(ins, i, rmap, proSp, lblToAir, tmap)));
    return xavT2StepBlk(arch, imap, al_wrap((i + 1n)), end, l2b, cdefs, rmap, proSp, lblToAir, wantIdxs, snapP, t1, snaps1, act1, cedges1);
  }
}

/**
 * Propagate exit token map `out-t` and active handler set `out-act` to every CFG successor in `succs`, returning
 * `(values in-m act-m wl)`.
 */
// local
function xavT2TokMeetSuccs(succs: unknown, outT: unknown, outAct: unknown, inM: unknown, actM: unknown, wl: unknown): unknown {
  if ((!pairp(succs))) {
    return [inM, actM, wl];
  } else {
    const s = head(succs);
    const oldA = al_map_get_or(actM, s, new Map());
    const newA = ((al_len(outAct) === 0n) ? oldA : xavT2SetUnion(mapKeys(outAct), outAct, oldA));
    const aChg = al_bool((!(al_len(newA) === al_len(oldA))));
    const actM1 = (al_truthy(aChg) ? mapPut(actM, s, newA) : actM);
    if ((!inM.has(s))) {
      return xavT2TokMeetSuccs(tail(succs), outT, outAct, mapPut(inM, s, outT), actM1, cons(s, wl));
    } else {
      const old = (inM.get(s) ?? null);
      const j = xavT2TmapMeet(mapKeys(old), old, outT, new Map());
      const tChg = al_bool((!((al_len(j) === al_len(old)) && al_truthy(xavT2TmapEqP(mapKeys(j), j, old)))));
      if ((al_truthy(tChg) || al_truthy(aChg))) {
        return xavT2TokMeetSuccs(tail(succs), outT, outAct, (al_truthy(tChg) ? mapPut(inM, s, j) : inM), actM1, cons(s, wl));
      } else {
        return xavT2TokMeetSuccs(tail(succs), outT, outAct, inM, actM1, wl);
      }
    }
  }
}

/** Propagate catch-unwind `(hb ct outer-act)` edges into `in-m` / `act-m` / `wl`, returning `(values in-m act-m wl)`. */
// local
function xavT2TokMeetCedges(cedges: unknown, inM: unknown, actM: unknown, wl: unknown): unknown {
  if ((!pairp(cedges))) {
    return [inM, actM, wl];
  } else {
    const ce = head(cedges);
    const [inM1, actM1, wl1] = xavT2TokMeetSuccs([nth(0n, ce)], nth(1n, ce), nth(2n, ce), inM, actM, wl);
    return xavT2TokMeetCedges(tail(cedges), inM1, actM1, wl1);
  }
}

/** CFG worklist solver computing converged block-entry token maps `in-m` for x86-64 or AArch64 (including catch edges). */
// local
function xavT2TokWl(arch: string, wl: unknown, inM: unknown, actM: unknown, nb: bigint, bmap: unknown, imap: unknown, llist: unknown, l2b: unknown, fnName: string, hasJtbl: boolean, jmap: unknown, cdefs: unknown, rmap: unknown, proSp: unknown, lblToAir: unknown, fuel: bigint): [boolean, string, ReadonlyMap<unknown, unknown>] {
  if ((wl === null)) {
    return [true, "OK", inM];
  } else if ((fuel <= 0n)) {
    return [null, (fnName + ": Tier-2 token CFG dataflow exceeded step budget"), inM];
  } else {
    const b = head(wl);
    const br = al_at(bmap, b);
    const t0 = (inM.get(b) ?? null);
    const a0 = al_map_get_or(actM, b, new Map());
    const [outT, _sn, outA, cedges] = xavT2StepBlk(arch, imap, head(br), tail(br), l2b, cdefs, rmap, proSp, lblToAir, null, null, t0, null, a0, null);
    const [inMc, actMc, wlc] = xavT2TokMeetCedges(cedges, inM, actM, tail(wl));
    if (al_equal(arch, "a64")) {
      const succs = xavT2A64BlkSuccs(b, nb, bmap, imap, l2b, jmap);
      const [inM1, actM1, wl1] = xavT2TokMeetSuccs(succs, outT, outA, inMc, actMc, wlc);
      return xavT2TokWl(arch, wl1, inM1, actM1, nb, bmap, imap, llist, l2b, fnName, hasJtbl, jmap, cdefs, rmap, proSp, lblToAir, al_wrap((fuel - 1n)));
    } else {
      const [succs, _ij, err, _dt] = xavAmirBlockSuccs(b, nb, bmap, imap, llist, l2b, fnName, hasJtbl, jmap);
      if ((!(err === null))) {
        return [null, (fnName + ": Tier-2 token CFG error: " + err), inM];
      } else {
        const [inM1, actM1, wl1] = xavT2TokMeetSuccs(succs, outT, outA, inMc, actMc, wlc);
        return xavT2TokWl(arch, wl1, inM1, actM1, nb, bmap, imap, llist, l2b, fnName, hasJtbl, jmap, cdefs, rmap, proSp, lblToAir, al_wrap((fuel - 1n)));
      }
    }
  }
}

/** Snapshot pre-instruction token maps for every index in `want-idxs` from converged block-entry maps `in-m`. */
// local
function xavT2SnapBlocks(arch: string, b: bigint, nb: bigint, bmap: unknown, imap: unknown, l2b: unknown, inM: unknown, cdefs: unknown, rmap: unknown, proSp: unknown, lblToAir: unknown, wantIdxs: unknown, snaps: unknown): unknown {
  if ((b >= nb)) {
    return snaps;
  } else if ((!inM.has(b))) {
    return xavT2SnapBlocks(arch, al_wrap((b + 1n)), nb, bmap, imap, l2b, inM, cdefs, rmap, proSp, lblToAir, wantIdxs, snaps);
  } else {
    const br = al_at(bmap, b);
    const [_out, snaps1, _oa, _ce] = xavT2StepBlk(arch, imap, head(br), tail(br), l2b, cdefs, rmap, proSp, lblToAir, wantIdxs, true, (inM.get(b) ?? null), snaps, new Map(), null);
    return xavT2SnapBlocks(arch, al_wrap((b + 1n)), nb, bmap, imap, l2b, inM, cdefs, rmap, proSp, lblToAir, wantIdxs, snaps1);
  }
}

/** Run CFG worklist value-token dataflow over `fent`/`imap` and snapshot converged store-time token maps for `want-idxs`. */
// local
function xavT2RunTokensCfg(arch: string, fnName: string, fent: unknown, imap: unknown, cdefs: unknown, rmap: unknown, proSp: unknown, lblToAir: unknown, wantIdxs: unknown, tmap0: unknown): [boolean, string, ReadonlyMap<unknown, unknown>] {
  const n = al_len(imap);
  if ((n <= 0n)) {
    return [true, "OK", new Map()];
  } else if (al_equal(arch, "a64")) {
    const [bmap, l2b] = xavT2A64IndexLoop(imap, 0n, n, 0n, 0n, null, null, new Map());
    const nb = al_len(bmap);
    const jtbls = ((xavListLen(fent) >= 6n) ? nth(5n, fent) : null);
    const jmap = xavT2A64JtblMap(jtbls, new Map());
    const [ok, msg, inM] = xavT2TokWl("a64", [0n], mapPut(new Map(), 0n, tmap0), new Map(), nb, bmap, imap, null, l2b, fnName, null, jmap, cdefs, rmap, proSp, lblToAir, al_wrap((128n + al_wrap((nb * 32n)))));
    if ((!al_truthy(ok))) {
      return [null, msg, new Map()];
    } else {
      return [true, "OK", xavT2SnapBlocks("a64", 0n, nb, bmap, imap, l2b, inM, cdefs, rmap, proSp, lblToAir, wantIdxs, new Map())];
    }
  } else {
    const ix = xavIndexFn(nth(4n, fent));
    const bmap = nth(2n, ix);
    const nb = nth(3n, ix);
    const l2b = nth(4n, ix);
    const llist = nth(5n, ix);
    const hasJtbl = (al_bool((xavListLen(fent) >= 6n)) && pairp(nth(5n, fent)));
    const jmap = (
      al_truthy(hasJtbl)
        ? (() => {
          const [jok, _je, jm, _cl] = xavAmirBuildJtblMap(nth(5n, fent), l2b, fnName, new Map(), new Map());
          if (al_truthy(jok)) {
            return jm;
          } else {
            return new Map();
          }
        })()
        : new Map()
    );
    const [ok, msg, inM] = xavT2TokWl("x64", [0n], mapPut(new Map(), 0n, tmap0), new Map(), nb, bmap, imap, llist, l2b, fnName, hasJtbl, jmap, cdefs, rmap, proSp, lblToAir, al_wrap((128n + al_wrap((nb * 32n)))));
    if ((!al_truthy(ok))) {
      return [null, msg, new Map()];
    } else {
      return [true, "OK", xavT2SnapBlocks("x64", 0n, nb, bmap, imap, l2b, inM, cdefs, rmap, proSp, lblToAir, wantIdxs, new Map())];
    }
  }
}

/** Collect all store instruction indices from `(calls ...)` records into a set for token snapshotting. */
// local
function xavT2CollectStoreIdxs(recs: unknown, acc: unknown): unknown {
  if ((!pairp(recs))) {
    return acc;
  } else {
    const rec = head(recs);
    return xavT2CollectStoreIdxs(tail(recs), (
      (pairp(rec) && (xavListLen(rec) >= 3n))
        ? xavT2CollectSlotIdxs(tail(tail(tail(rec))), acc)
        : acc
    ));
  }
}

/** Helper for xav-t2-collect-store-idxs over one call's slot list `(J AIR-VID MACH-IDX)`. */
// local
function xavT2CollectSlotIdxs(slots: unknown, acc: unknown): unknown {
  if ((!pairp(slots))) {
    return acc;
  } else {
    const s = head(slots);
    return xavT2CollectSlotIdxs(tail(slots), (
      (pairp(s) && (xavListLen(s) === 3n) && al_truthy(fixnump(nth(2n, s))))
        ? mapPut(acc, nth(2n, s), true)
        : acc
    ));
  }
}

/**
 * Verify one `(CALL-IDX CALLEE M-CALL (J AIR-VID MACH-IDX) ...)` record against `imap`, matched AIR call `ac`, and
 * value-token snapshots `snaps`.
 */
// local
function xavT2CheckOneCall(arch: string, fnName: string, rec: unknown, ac: unknown, imap: unknown, n: bigint, outBytes: bigint, pset: unknown, snaps: unknown, usedC: unknown, usedS: unknown): unknown {
  if ((!(pairp(rec) &&
    (xavListLen(rec) >= 3n) &&
    al_truthy(fixnump(nth(0n, rec))) &&
    al_truthy(fixnump(nth(2n, rec)))))) {
    return [null, (fnName + ": malformed tier2-v1 call record"), usedC, usedS];
  } else {
    const cidx = nth(0n, rec);
    const clbl = xavAirId(nth(1n, rec));
    const mc = nth(2n, rec);
    const slots = tail(tail(tail(rec)));
    const cins = (((cidx >= 0n) && (cidx < n)) ? al_vec_ref(imap, cidx) : null);
    const mirTgt = ((al_equal(arch, "a64") && pairp(cins) && al_eq(head(cins), sym("bl")) && pairp(tail(cins))) ? xavAirId(nth(1n, cins)) : (((!(al_equal(arch, "a64"))) && pairp(cins) && al_equal(head(cins), 9n) && pairp(tail(cins))) ? xavAirId(nth(1n, cins)) : null));
    if (((cidx < 0n) || (cidx >= n))) {
      return [null, (fnName + ": tier2-v1 call index out of bounds"), usedC, usedS];
    } else if (usedC.has(cidx)) {
      return [null, (fnName + "@" + al_str(cidx) + ": duplicate tier2-v1 call record"), usedC, usedS];
    } else if ((mirTgt === null)) {
      return [null, (fnName + "@" + al_str(cidx) + ": tier2-v1 call index is not a direct call"), usedC, usedS];
    } else if ((!(al_equal(clbl, mirTgt)))) {
      return [null, (fnName + "@" + al_str(cidx) + ": tier2-v1 callee '" + clbl + "' disagrees with MIR target '" + mirTgt + "'"), usedC, usedS];
    } else if (((!(ac === null)) && (!(mc === nth(1n, ac))))) {
      return [null, (fnName + "@" + al_str(cidx) + ": tier2-v1 M-CALL (" + al_str(mc) + ") disagrees with AIR-L layout (" + al_str(nth(1n, ac)) + ")"), usedC, usedS];
    } else if (((mc <= 0n) || (al_wrap((mc * 8n)) > outBytes) || (!(xavListLen(slots) === mc)))) {
      return [null, (fnName + "@" + al_str(cidx) + ": tier2-v1 call slot count mismatch or exceeds OUT-BYTES"), usedC, usedS];
    } else {
      const [ok, msg, usedS1] = xavT2CheckCallSlots(arch, fnName, slots, cidx, mc, ((ac === null) ? null : nth(2n, ac)), imap, pset, snaps, new Map(), new Map(), usedS);
      return [ok, msg, mapPut(usedC, cidx, true), usedS1];
    }
  }
}

/** Verify every `(J AIR-VID MACH-IDX)` slot of a Tier-2 call record, including full AIR-VID value-token checks. */
// local
function xavT2CheckCallSlots(arch: string, fnName: string, slots: unknown, cidx: bigint, mc: bigint, svmap: unknown, imap: unknown, airToks: unknown, snaps: unknown, seen: unknown, tokVids: unknown, used: unknown): unknown {
  if ((!pairp(slots))) {
    return [true, "OK", used];
  } else {
    const s = head(slots);
    if ((!(pairp(s) &&
      (xavListLen(s) === 3n) &&
      al_truthy(fixnump(nth(0n, s))) &&
      al_truthy(fixnump(nth(2n, s)))))) {
      return [null, (fnName + ": malformed tier2-v1 call slot entry (expected (J AIR-VID MACH-IDX))"), used];
    } else {
      const j = nth(0n, s);
      const vid = xavAirId(nth(1n, s));
      const sidx = nth(2n, s);
      const expVid = (((!(svmap === null)) && svmap.has(j)) ? (svmap.get(j) ?? null) : null);
      const srcP = (((sidx >= 0n) && (sidx < cidx)) ? xavT2OutStoreSrc(arch, al_vec_ref(imap, sidx), j) : null);
      const tmap = (snaps.has(sidx) ? (snaps.get(sidx) ?? null) : new Map());
      const sk = ((srcP === null) ? "" : ((al_equal(head(srcP), "fp") ? "f:" : "g:") + al_str(tail(srcP))));
      const tok = (((al_len(sk) > 0n) && tmap.has(sk)) ? (tmap.get(sk) ?? null) : null);
      const expTok = (airToks.has(vid) ? (airToks.get(vid) ?? null) : null);
      if (((j < 0n) || (j >= mc))) {
        return [null, (fnName + ": tier2-v1 call slot index out of range: " + al_str(j)), used];
      } else if (seen.has(j)) {
        return [null, (fnName + ": duplicate Tier-2 store to out slot " + al_str(j)), used];
      } else if ((stringp(expVid) && (!(al_equal(vid, expVid))))) {
        return [null, (fnName + "@" + al_str(cidx) + ": slot " + al_str(j) + " AIR-VID '" + vid + "' disagrees with AIR-L arg '" + expVid + "'"), used];
      } else if (((sidx < 0n) || (sidx >= cidx))) {
        return [null, (fnName + ": Tier-2 store not before its call"), used];
      } else if ((srcP === null)) {
        return [null, (fnName + "@" + al_str(sidx) + ": instruction is not a Tier-2 store to [sp + 8*J]"), used];
      } else if ((!(al_truthy(xavT2NoBarP(arch, imap, al_wrap((sidx + 1n)), cidx))))) {
        return [null, (fnName + "@" + al_str(sidx) + ": sp change or control transfer between Tier-2 store and call"), used];
      } else if ((!stringp(expTok))) {
        return [null, (fnName + "@" + al_str(sidx) + ": Tier-2 out slot " + al_str(j) + " has unmodeled AIR value '" + vid + "'"), used];
      } else if ((!(al_truthy(xavT2TokMatchP(tok, expTok))))) {
        return [null, (fnName + "@" + al_str(sidx) + ": Tier-2 out slot " + al_str(j) + " stores token '" + (stringp(tok) ? tok : "<undef>") + "', expected '" + expTok + "' for '" + vid + "'"), used];
      } else {
        return xavT2CheckCallSlots(arch, fnName, tail(slots), cidx, mc, svmap, imap, airToks, snaps, mapPut(seen, j, true), tokVids, mapPut(used, sidx, true));
      }
    }
  }
}

/** Verify all `(calls ...)` records against derived `air-calls` (1-to-1) and reject any stray `[sp + 8*J]` store. */
// local
function xavT2CheckCalls(arch: string, fnName: string, cs: unknown, airCalls: unknown, outBytes: bigint, totBytes: bigint, imap: unknown, pset: unknown, snaps: unknown): unknown {
  if ((!(pairp(cs) && al_equal(xavAirId(head(cs)), "calls")))) {
    return [null, (fnName + ": malformed tier2-v1 calls clause")];
  } else {
    const recs = tail(cs);
    const n = al_len(imap);
    const expCnt = xavListLen(airCalls);
    if (((outBytes > 0n) && (totBytes < outBytes))) {
      return [null, (fnName + ": frame tot-bytes smaller than Tier-2 OUT-BYTES")];
    } else if ((!(xavListLen(recs) === expCnt))) {
      return [null, (fnName + ": tier2-v1 calls count (" + al_str(xavListLen(recs)) + ") disagrees with derived AIR-L Tier-2 call count (" + al_str(expCnt) + ")")];
    } else {
      const [ok, msg, _uc, used] = xavT2CheckCallsLoop(arch, fnName, recs, airCalls, imap, n, outBytes, pset, snaps, new Map(), new Map());
      if ((!al_truthy(ok))) {
        return [null, msg];
      } else {
        return xavT2CheckNoStrayOutStores(arch, fnName, imap, 0n, n, outBytes, used);
      }
    }
  }
}

/** Tail loop checking each `(calls ...)` record in `recs` paired with its derived AIR-L call spec `acs`. */
// local
function xavT2CheckCallsLoop(arch: string, fnName: string, recs: unknown, acs: unknown, imap: unknown, n: bigint, outBytes: bigint, pset: unknown, snaps: unknown, uc: unknown, us: unknown): unknown {
  if ((!pairp(recs))) {
    return [true, "OK", uc, us];
  } else {
    const ac = (pairp(acs) ? head(acs) : null);
    const [ok, msg, uc1, us1] = xavT2CheckOneCall(arch, fnName, head(recs), ac, imap, n, outBytes, pset, snaps, uc, us);
    if ((!al_truthy(ok))) {
      return [null, msg, uc1, us1];
    } else {
      return xavT2CheckCallsLoop(arch, fnName, tail(recs), (pairp(acs) ? tail(acs) : null), imap, n, outBytes, pset, snaps, uc1, us1);
    }
  }
}

/**
 * Reject any `[sp + disp]` overlapping `[0, out-bytes)` store at base `sp` depth not covered by `used` (ignoring
 * AArch64 temporary `(sub-i 31 31 16) (str-x 16 31 0)` scratch spills).
 */
// local
function xavT2CheckNoStrayOutStores(arch: string, fnName: string, imap: unknown, i: bigint, n: bigint, outBytes: bigint, used: unknown): unknown {
  if (((outBytes <= 0n) || (i >= n))) {
    return [true, "OK"];
  } else if (used.has(i)) {
    return xavT2CheckNoStrayOutStores(arch, fnName, imap, al_wrap((i + 1n)), n, outBytes, used);
  } else {
    const ins = al_vec_ref(imap, i);
    const prev = ((i > 0n) ? al_vec_ref(imap, al_wrap((i - 1n))) : null);
    const a64TmpSpill = (
      al_equal(arch, "a64") &&
      (al_equal(ins, [sym("str-x"), 16n, 31n, 0n]) && al_equal(prev, [sym("sub-i"), 31n, 31n, 16n]))
    );
    const hit = ((al_truthy(a64TmpSpill) || (!pairp(ins))) ? null : (al_equal(arch, "a64") ? (() => {
      const [isSt, base, lo, hi] = xavT2A64StoreSpan(ins);
      return (
        al_truthy(isSt)
          ? (al_bool((base === 31n)) && (al_bool((lo < outBytes)) && al_bool((hi > 0n))))
          : null
      );
    })() : (() => {
      const [mk, base, disp, w] = xavAmirMemInfo(ins);
      return (
        (al_bool((mk === 3n)) || (al_bool((mk === 4n)) || al_bool((mk === 5n)))) &&
        (al_bool((base === 4n)) && (al_bool((disp < outBytes)) && al_bool((al_wrap((disp + w)) > 0n))))
      );
    })()));
    if (al_truthy(hit)) {
      return [null, (fnName + "@" + al_str(i) + ": stray store into Tier-2 outgoing stack area")];
    } else {
      return xavT2CheckNoStrayOutStores(arch, fnName, imap, al_wrap((i + 1n)), n, outBytes, used);
    }
  }
}

/** True when `imap` contains at least one call instruction (`bl`/`blr` on a64, op `9`/`59` on x64). */
// local
function xavT2HasAnyCallP(arch: string, imap: unknown, i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(imap, i);
    if (al_truthy((
      al_equal(arch, "a64")
        ? (pairp(ins) && (al_eq(head(ins), sym("bl")) || al_eq(head(ins), sym("blr"))))
        : (pairp(ins) && (al_equal(head(ins), 9n) || al_equal(head(ins), 59n)))
    ))) {
      return true;
    } else {
      return xavT2HasAnyCallP(arch, imap, al_wrap((i + 1n)), n);
    }
  }
}

/**
 * Reject any TC `mv-count` (216), `mv-roots` (232..263), non-zero `mv-marker` (224), or zero `mv-marker` clear in a
 * call-free `raw-mv` function (where no dynamic MV call exists).
 */
// local
function xavT2CheckRawMvNoTc(arch: string, fnName: string, imap: unknown, i: bigint, n: bigint): unknown {
  const hasCall = xavT2HasAnyCallP(arch, imap, 0n, n);
  return xavT2CheckRawMvNoTcLoop(arch, fnName, imap, i, n, hasCall);
}

/** Tail loop of xav-t2-check-raw-mv-no-tc. */
// local
function xavT2CheckRawMvNoTcLoop(arch: string, fnName: string, imap: unknown, i: bigint, n: bigint, hasCall: boolean): unknown {
  if ((i >= n)) {
    return [true, "OK"];
  } else {
    const ins = al_vec_ref(imap, i);
    const hit = ((!pairp(ins)) ? null : (al_equal(arch, "a64") ? (() => {
      const [isSt, base, lo, hi] = xavT2A64StoreSpan(ins);
      if ((al_truthy(isSt) && (base === 28n) && (lo < 264n) && (hi > 216n))) {
        return al_bool((!(al_truthy(hasCall) &&
          (al_eq(head(ins), sym("str-x")) || al_eq(head(ins), sym("stur-x"))) &&
          al_equal(nth(1n, ins), 31n) &&
          (lo === 224n))));
      } else {
        return null;
      }
    })() : ((al_equal(head(ins), 71n) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      (nth(1n, ins) < 264n) &&
      (al_wrap((nth(1n, ins) + 8n)) > 216n)) ? (() => {
      const off = nth(1n, ins);
      const reg = nth(2n, ins);
      const prev = ((i > 0n) ? al_vec_ref(imap, al_wrap((i - 1n))) : null);
      const zeroClr = (al_truthy(hasCall) ? (al_bool((off === 224n)) && al_equal(prev, [163n, reg, reg])) : null);
      return al_bool((!al_truthy(zeroClr)));
    })() : ((al_equal(head(ins), 150n) &&
      (xavListLen(ins) >= 3n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      (nth(1n, ins) < 264n) &&
      (al_wrap((nth(1n, ins) + 8n)) > 216n)) ? al_bool((!(al_truthy(hasCall) && (nth(1n, ins) === 224n) && al_equal(nth(2n, ins), 0n)))) : null))));
    if (al_truthy(hit)) {
      return [null, (fnName + "@" + al_str(i) + ": raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263)")];
    } else {
      return xavT2CheckRawMvNoTcLoop(arch, fnName, imap, al_wrap((i + 1n)), n, hasCall);
    }
  }
}

/** True when AIR-L function `afn` requires Tier-2 or `raw-mv` evidence. */
// local
function xavT2AirFnNeedsEvP(arch: string, afn: unknown): boolean {
  if ((afn === null)) {
    return null;
  } else {
    const parts = xavT2AirFnParts(afn);
    if ((parts === null)) {
      return null;
    } else {
      const attrs = nth(2n, parts);
      const acalls = xavT2ScanAirCalls(arch, nth(3n, parts), null, 0n, null);
      return al_or(
        xavT2ConvHasP(attrs, "raw-f64-v2"),
        () => al_or(xavT2ConvHasP(attrs, "raw-mv"), () => (pairp(nth(0n, acalls)) ? true : nth(2n, acalls)))
      );
    }
  }
}

/** Core Tier-2 + raw-mv verifier for one bound MIR entry `fent` against its bound AIR-L function `afn`. */
// local
function xavTier2VerifyBound(arch: string, fent: readonly unknown[], imap: unknown, afn: unknown, v2P: boolean, hasLmod: boolean, lblToAir: unknown): [boolean, string] {
  const flen = xavListLen(fent);
  const fnName = ((pairp(fent) && stringp(nth(0n, fent))) ? nth(0n, fent) : "?");
  const totBytes = ((pairp(fent) && (flen >= 3n) && al_truthy(fixnump(nth(2n, fent)))) ? nth(2n, fent) : 0n);
  const needT2 = al_or((al_truthy(v2P) ? hasLmod : null), () => xavT2AirFnNeedsEvP(arch, afn));
  if (((flen < 7n) && al_truthy(needT2))) {
    return [null, (fnName + ": missing required (ev 1 (tier2-v1 ...)) evidence")];
  } else if ((flen < 7n)) {
    return [true, "OK"];
  } else {
    const t2 = xavT2FindSection(nth(6n, fent));
    if (((t2 === null) && (!al_truthy(needT2)))) {
      return [true, "OK"];
    } else if ((t2 === null)) {
      return [null, (fnName + ": (ev 1 ...) evidence missing required (tier2-v1 ...) section")];
    } else if ((!(xavListLen(t2) === 7n))) {
      return [null, (fnName + ": malformed (tier2-v1 ...) section (expected 7 elements)")];
    } else {
      const sig = nth(1n, t2);
      const layCl = nth(2n, t2);
      const mIn = nth(3n, t2);
      const outB = nth(4n, t2);
      const ec = nth(5n, t2);
      const cs = nth(6n, t2);
      const sigOk = (
        pairp(sig) &&
        (
          al_bool((xavListLen(sig) === 4n)) &&
          (
            al_equal(xavAirId(head(sig)), "sig") &&
            (
              pairp(nth(1n, sig)) &&
              (
                al_equal(xavAirId(head(nth(1n, sig))), "params") &&
                (pairp(nth(2n, sig)) && al_equal(xavAirId(head(nth(2n, sig))), "rets"))
              )
            )
          )
        )
      );
      const layOk = (
        pairp(layCl)
          ? (
            al_equal(xavAirId(head(layCl)), "layout")
              ? (al_truthy(fixnump(mIn)) ? fixnump(outB) : null)
              : null
          )
          : null
      );
      if ((!(al_truthy(sigOk) && al_truthy(layOk)))) {
        return [null, (fnName + ": malformed tier2-v1 sig/layout header")];
      } else if ((afn === null)) {
        const sigConv = nth(3n, sig);
        if (((!al_truthy(hasLmod)) &&
          al_equal(xavAirId(sigConv), "legacy") &&
          (mIn === 0n) &&
          (outB === 0n))) {
          const recomp = xavT2RecomputeLayout(arch, sigConv, tail(nth(1n, sig)));
          if (al_truthy(xavT2LayoutEqP(tail(layCl), head(recomp)))) {
            return [true, "OK"];
          } else {
            return [null, (fnName + ": tier2-v1 layout disagrees with recomputed signature layout")];
          }
        } else {
          return [null, (fnName + ": tier2-v1 evidence requires a bound AIR-L function")];
        }
      } else {
        const parts = xavT2AirFnParts(afn);
        const airPreps = nth(0n, parts);
        const airRreps = nth(1n, parts);
        const airConv = xavT2AirConv(nth(2n, parts));
        const airBlks = nth(3n, parts);
        const sigPreps = tail(nth(1n, sig));
        const sigRreps = tail(nth(2n, sig));
        const sigConv = nth(3n, sig);
        const recomp = xavT2RecomputeLayout(arch, airConv, airPreps);
        const expRows = head(recomp);
        const expMin = tail(recomp);
        const acalls = xavT2ScanAirCalls(arch, airBlks, null, 0n, null);
        const airCallList = nth(0n, acalls);
        const expOb = xavT2Bytes(nth(1n, acalls));
        const pinfo = (
          (expMin === 0n)
            ? null
            : xavT2InParamInfo(nth(2n, afn), expRows, airBlks, new Map(), new Map(), 0n)
        );
        const slotM = ((pinfo === null) ? new Map() : nth(0n, pinfo));
        const liveIn = ((pinfo === null) ? 0n : nth(2n, pinfo));
        if ((!(al_truthy(xavT2RepsEqP(sigPreps, airPreps)) &&
          al_truthy(xavT2RepsEqP(sigRreps, airRreps)) &&
          al_truthy(xavT2ConvEqP(sigConv, airConv))))) {
          return [null, (fnName + ": tier2-v1 sig disagrees with bound AIR-L function header")];
        } else if ((!(al_truthy(xavT2LayoutEqP(tail(layCl), expRows))))) {
          return [null, (fnName + ": tier2-v1 layout disagrees with recomputed signature layout")];
        } else if ((!(mIn === expMin))) {
          return [null, (fnName + ": tier2-v1 M-IN disagrees with recomputed layout")];
        } else if (al_truthy(nth(2n, acalls))) {
          return [null, (fnName + ": forbidden Tier-2 tailcall in AIR-L")];
        } else if ((!(outB === expOb))) {
          return [null, (fnName + ": tier2-v1 OUT-BYTES disagrees with derived AIR-L Tier-2 calls")];
        } else {
          const rawMvP = xavT2ConvHasP(airConv, "raw-mv");
          const needImap = (
            (mIn > 0n)
              ? true
              : (
                (outB > 0n)
                  ? true
                  : (
                    pairp(airCallList)
                      ? true
                      : (
                        al_truthy(rawMvP)
                          ? rawMvP
                          : ((pairp(cs) && pairp(tail(cs))) ? true : (pairp(ec) ? xavT2AtLeastP(ec, 4n) : null))
                      )
                  )
              )
          );
          const imap1 = ((!al_truthy(needImap)) ? [] : (vecp(imap) ? imap : (() => {
            const ins = ((pairp(fent) && (flen >= 5n)) ? nth(4n, fent) : null);
            if (pairp(ins)) {
              return xavT2ListToVec(ins);
            } else {
              return [];
            }
          })()));
          const [ok1, msg1, cdefs] = xavT2CheckEntry(arch, fnName, ec, mIn, liveIn, slotM, imap1);
          if ((!al_truthy(ok1))) {
            return [null, msg1];
          } else {
            const wantS = (
              (pairp(cs) && pairp(tail(cs)) && al_equal(xavAirId(head(cs)), "calls"))
                ? xavT2CollectStoreIdxs(tail(cs), new Map())
                : new Map()
            );
            const hasWs = al_bool((al_len(wantS) > 0n));
            const rmap = (al_truthy(hasWs) ? xavT2RodataMap(nth(6n, fent)) : new Map());
            const proSp = (
              (!al_truthy(hasWs))
                ? null
                : xavT2ProveFrameSp(arch, imap1, 0n, al_len(imap1), null, null, true, null)
            );
            const tmap0 = (
              (!al_truthy(hasWs))
                ? new Map()
                : xavT2SeedEntryTokens(arch, nth(2n, afn), expRows, mapPut(mapPut(new Map(), "hclean", "1"), "f64clean", "1"))
            );
            const [okS, msgS, snaps] = (
  (!al_truthy(hasWs))
    ? [true, "OK", new Map()]
    : xavT2RunTokensCfg(arch, fnName, fent, imap1, cdefs, rmap, proSp, lblToAir, wantS, tmap0)
);
            if ((!al_truthy(okS))) {
              return [null, msgS];
            } else {
              const airToks = (pairp(airCallList) ? xavT2BuildAirTokens(nth(2n, afn), airBlks) : new Map());
              const [ok2, msg2] = xavT2CheckCalls(arch, fnName, cs, airCallList, outB, totBytes, imap1, airToks, snaps);
              if ((!al_truthy(ok2))) {
                return [null, msg2];
              } else if (al_truthy(rawMvP)) {
                return xavT2CheckRawMvNoTc(arch, fnName, imap1, 0n, al_len(imap1));
              } else {
                return [true, "OK"];
              }
            }
          }
        }
      }
    }
  }
}

/** Fill mutable `!vec` `v` from index `i` with elements of list `xs` in O(N) in place. */
// local
/** @unique v: (!vec any) */
function xavT2FillVec(xs: unknown, v: readonly unknown[], i: bigint): readonly unknown[] {
  if ((!pairp(xs))) {
    return v;
  } else {
    return xavT2FillVec(tail(xs), mapPut(v, i, head(xs)), al_wrap((i + 1n)));
  }
}

/** Convert proper list `xs` into a vector of the same elements in O(N). */
// local
function xavT2ListToVec(xs: unknown): readonly unknown[] {
  const n = xavListLen(xs);
  if ((n <= 0n)) {
    return [];
  } else {
    return xavT2FillVec(xs, new Array(al_idx(n)).fill(null), 0n);
  }
}

/** Count leading GPR `val` return lanes in `rreps` (ignoring `f64` lanes, stopping at any non-`val` GPR like `i64`). */
// local
function xavT2RawMvValPrefix(rreps: unknown, acc: bigint): bigint {
  if ((!pairp(rreps))) {
    return acc;
  } else {
    const id = xavAirId(head(rreps));
    if ((al_equal(id, "f64") || al_equal(id, "f32"))) {
      return xavT2RawMvValPrefix(tail(rreps), acc);
    } else if (al_equal(id, "val")) {
      return xavT2RawMvValPrefix(tail(rreps), al_wrap((acc + 1n)));
    } else {
      return acc;
    }
  }
}

/** Bitmask of the first `nv` x86-64 GPR return registers (`rax=0, rdx=2, rcx=1, r8=8`). */
// local
function xavT2X64RetMask(nv: bigint): bigint {
  if ((nv <= 0n)) {
    return 0n;
  } else if ((nv === 1n)) {
    return 1n;
  } else if ((nv === 2n)) {
    return 5n;
  } else if ((nv === 3n)) {
    return 7n;
  } else {
    return 263n;
  }
}

/** Bitmask of incoming x86-64 GPR argument registers for `ng` GPR parameters (`rdi=7, rsi=6, rdx=2, rcx=1, r8=8, r9=9`). */
// local
function xavT2X64EntryGprMask(preps: unknown, gi: bigint, acc: bigint): bigint {
  if (((!pairp(preps)) || (gi >= 6n))) {
    return acc;
  } else if ((al_truthy(xavT2RepFpP(head(preps))) || al_truthy(xavT2RepSimdP(head(preps))))) {
    return xavT2X64EntryGprMask(tail(preps), gi, acc);
  } else {
    return xavT2X64EntryGprMask(tail(preps), al_wrap((gi + 1n)), (acc | al_wrap((1n << (xavT2X64GprArg(gi) & 63n)))));
  }
}

/** Intersect two frame-slot sets (`disp -> t`). */
// local
function xavT2SetInter(ks: unknown, a: unknown, b: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return acc;
  } else {
    const k = head(ks);
    return xavT2SetInter(tail(ks), a, b, (b.has(k) ? mapPut(acc, k, true) : acc));
  }
}

/** Update must-defined GPR bitmask `defs` across x86-64 direct call `(9 tgt)` using `cand`, `mvmin`, and `(rax-only . cca-set)`. */
// local
function xavT2X64CallDefs(tgt: unknown, defs: bigint, cand: unknown, mvmin: unknown, rtP: unknown): bigint {
  if (al_equal(tgt, "rt_x64_wr_slow")) {
    return (defs & 63487n);
  } else if ((stringp(tgt) && head(rtP).has(tgt))) {
    return (defs | 1n);
  } else if ((stringp(tgt) && tail(rtP).has(tgt))) {
    return ((defs & 65465n) | 1n);
  } else if ((stringp(tgt) && al_truthy(xavStrEndsWithP(tgt, "$f64")))) {
    return (defs & 61480n);
  } else {
    const ntgt = (stringp(tgt) ? xavNormCalleeFn(tgt) : null);
    const c1 = ((stringp(ntgt) && cand.has(ntgt)) ? (cand.get(ntgt) ?? null) : 1n);
    const c2 = ((stringp(ntgt) && mvmin.has(ntgt)) ? (mvmin.get(ntgt) ?? null) : 1n);
    const cnv = ((c1 > c2) ? c1 : c2);
    return ((defs & 61480n) | xavT2X64RetMask(cnv));
  }
}

/**
 * Step must-defined GPR bitmask `defs` and must-written `[rbp+disp]` frame-slot set `slots` through x86-64 basic
 * block `[i, end)` under candidate `raw-mv` map `cand` and already-verified `mvmin`. Returns `(values ok out-defs out-slots)`.
 */
// local
function xavT2CfgBlkStep(imap: unknown, i: bigint, end: bigint, need: bigint, defs: bigint, slots: unknown, cand: unknown, mvmin: unknown, rtP: unknown): [boolean, bigint, ReadonlyMap<unknown, unknown>] {
  if ((i >= end)) {
    return [true, defs, slots];
  } else {
    const ins = al_vec_ref(imap, i);
    const op = (pairp(ins) ? head(ins) : -1n);
    if (al_equal(op, 21n)) {
      if (((defs & need) === need)) {
        return xavT2CfgBlkStep(imap, al_wrap((i + 1n)), end, need, defs, slots, cand, mvmin, rtP);
      } else {
        return [null, defs, slots];
      }
    } else if (al_equal(op, 9n)) {
      const tgt = ((pairp(tail(ins)) && stringp(nth(1n, ins))) ? nth(1n, ins) : null);
      const d1 = xavT2X64CallDefs(tgt, defs, cand, mvmin, rtP);
      return xavT2CfgBlkStep(imap, al_wrap((i + 1n)), end, need, d1, slots, cand, mvmin, rtP);
    } else if (al_equal(op, 59n)) {
      return xavT2CfgBlkStep(imap, al_wrap((i + 1n)), end, need, ((defs & 61480n) | 1n), slots, cand, mvmin, rtP);
    } else if ((al_equal(op, 141n) &&
      (xavListLen(ins) >= 2n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      (i > 0n) &&
      al_truthy((() => {
        const prev = al_vec_ref(imap, al_wrap((i - 1n)));
        return (
          pairp(prev) &&
          (
            al_equal(head(prev), 140n) &&
            (al_bool((xavListLen(prev) >= 3n)) && al_equal(nth(2n, prev), nth(1n, ins)))
          )
        );
      })()))) {
      const dst = nth(1n, ins);
      const d1 = (defs | al_wrap((1n << (dst & 63n))));
      return xavT2CfgBlkStep(imap, al_wrap((i + 1n)), end, need, d1, ((dst === 5n) ? new Map() : slots), cand, mvmin, rtP);
    } else if ((al_equal(op, 76n) &&
      (xavListLen(ins) >= 4n) &&
      al_equal(nth(1n, ins), "le") &&
      al_truthy(fixnump(nth(2n, ins))) &&
      al_truthy(fixnump(nth(3n, ins))) &&
      (i > 0n))) {
      const dst = nth(2n, ins);
      const src = nth(3n, ins);
      const prev = al_vec_ref(imap, al_wrap((i - 1n)));
      const mvK = ((dst === 2n) ? 1n : ((dst === 1n) ? 2n : ((dst === 8n) ? 3n : -1n)));
      const mvCmov = (
        al_bool((mvK > 0n)) &&
        (al_equal(prev, [10n, 11n, mvK]) && al_bool((!((defs & al_wrap((1n << (src & 63n)))) === 0n))))
      );
      const d1 = (al_truthy(mvCmov) ? (defs | al_wrap((1n << (dst & 63n)))) : defs);
      return xavT2CfgBlkStep(imap, al_wrap((i + 1n)), end, need, d1, slots, cand, mvmin, rtP);
    } else if ((al_equal(op, 3n) &&
      (xavListLen(ins) >= 4n) &&
      al_equal(nth(1n, ins), 5n) &&
      al_truthy(fixnump(nth(2n, ins))) &&
      al_truthy(fixnump(nth(3n, ins))))) {
      const disp = nth(2n, ins);
      const src = nth(3n, ins);
      const known = ((defs | 12304n) & 65535n);
      const srcOk = al_bool((!((known & al_wrap((1n << (src & 63n)))) === 0n)));
      const s1 = (al_truthy(srcOk) ? mapPut(slots, disp, true) : mapDel(slots, disp));
      return xavT2CfgBlkStep(imap, al_wrap((i + 1n)), end, need, defs, s1, cand, mvmin, rtP);
    } else if ((al_equal(op, 142n) &&
      (xavListLen(ins) >= 4n) &&
      al_equal(nth(1n, ins), 5n) &&
      al_truthy(fixnump(nth(2n, ins))))) {
      return xavT2CfgBlkStep(imap, al_wrap((i + 1n)), end, need, defs, mapPut(slots, nth(2n, ins), true), cand, mvmin, rtP);
    } else if ((al_equal(op, 2n) &&
      (xavListLen(ins) >= 4n) &&
      al_truthy(fixnump(nth(1n, ins))) &&
      al_equal(nth(2n, ins), 5n) &&
      al_truthy(fixnump(nth(3n, ins))))) {
      const dst = nth(1n, ins);
      const disp = nth(3n, ins);
      const bit = al_wrap((1n << (dst & 63n)));
      const d1 = (slots.has(disp) ? (defs | bit) : (defs & (bit ^ 65535n)));
      return xavT2CfgBlkStep(imap, al_wrap((i + 1n)), end, need, d1, ((dst === 5n) ? new Map() : slots), cand, mvmin, rtP);
    } else {
      const [rm, wm, _xr, _xw] = xavAmirRwMasks(ins);
      const fullW = al_bool((!(al_equal(op, 76n) ||
        al_equal(op, 140n) ||
        al_equal(op, 78n) ||
        al_equal(op, 139n) ||
        al_equal(op, 53n))));
      const rm16 = (rm & 65535n);
      const wm16 = (wm & 65535n);
      const known = ((defs | 12304n) & 65535n);
      const undefR = (rm16 & (known ^ 65535n));
      const d1 = ((al_truthy(fullW) && (undefR === 0n)) ? (defs | wm16) : ((!(undefR === 0n)) ? (defs & (wm16 ^ 65535n)) : defs));
      const s1 = ((!((wm & 32n) === 0n)) ? new Map() : slots);
      return xavT2CfgBlkStep(imap, al_wrap((i + 1n)), end, need, d1, s1, cand, mvmin, rtP);
    }
  }
}

/** Propagate `(out-defs . out-slots)` to every CFG successor in `succs` using must-def meet, returning `(values in-m wl)`. */
// local
function xavT2CfgMeetSuccs(succs: unknown, outDefs: bigint, outSlots: unknown, inM: unknown, wl: unknown): unknown {
  if ((!pairp(succs))) {
    return [inM, wl];
  } else {
    const s = head(succs);
    if ((!inM.has(s))) {
      return xavT2CfgMeetSuccs(tail(succs), outDefs, outSlots, mapPut(inM, s, cons(outDefs, outSlots)), cons(s, wl));
    } else {
      const old = (inM.get(s) ?? null);
      const od = head(old);
      const os = tail(old);
      const nd = (od & outDefs);
      const ns = xavT2SetInter(mapKeys(os), os, outSlots, new Map());
      if (((nd === od) && (al_len(ns) === al_len(os)))) {
        return xavT2CfgMeetSuccs(tail(succs), outDefs, outSlots, inM, wl);
      } else {
        return xavT2CfgMeetSuccs(tail(succs), outDefs, outSlots, mapPut(inM, s, cons(nd, ns)), cons(s, wl));
      }
    }
  }
}

/** Forward must-def CFG worklist checking that every reachable `ret` defines all bits in `need`. */
// local
function xavT2CfgWl(wl: unknown, inM: unknown, need: bigint, nb: bigint, bmap: unknown, imap: unknown, llist: unknown, l2b: unknown, fnName: string, hasJtbl: boolean, jmap: unknown, cand: unknown, mvmin: unknown, rtP: unknown, fuel: bigint): boolean {
  if ((wl === null)) {
    return true;
  } else if ((fuel <= 0n)) {
    return null;
  } else {
    const b = head(wl);
    const br = al_at(bmap, b);
    const st0 = (inM.get(b) ?? null);
    const [ok, outD, outS] = xavT2CfgBlkStep(imap, head(br), tail(br), need, head(st0), tail(st0), cand, mvmin, rtP);
    if ((!al_truthy(ok))) {
      return null;
    } else {
      const [succs, _ij, err, _dt] = xavAmirBlockSuccs(b, nb, bmap, imap, llist, l2b, fnName, hasJtbl, jmap);
      if ((!(err === null))) {
        return null;
      } else {
        const [inM1, wl1] = xavT2CfgMeetSuccs(succs, outD, outS, inM, tail(wl));
        return xavT2CfgWl(wl1, inM1, need, nb, bmap, imap, llist, l2b, fnName, hasJtbl, jmap, cand, mvmin, rtP, al_wrap((fuel - 1n)));
      }
    }
  }
}

/**
 * Seed every address-taken local label block `(15 dst lbl)` in `imap[i..n)` with zero must-def state `(0 . {})`
 * into `(values in-m wl)` so catch handlers and their post-join successors are checked by `xav-t2-cfg-wl`.
 */
// local
function xavT2SeedX64AddrBlks(imap: unknown, i: bigint, n: bigint, l2b: unknown, inM: unknown, wl: unknown): unknown {
  if ((i >= n)) {
    return [inM, wl];
  } else {
    const ins = al_vec_ref(imap, i);
    const hb = xavT2InstAddrBlk("x64", ins, l2b);
    if (((hb >= 0n) && (!inM.has(hb)))) {
      return xavT2SeedX64AddrBlks(imap, al_wrap((i + 1n)), n, l2b, mapPut(inM, hb, cons(0n, new Map())), cons(hb, wl));
    } else {
      return xavT2SeedX64AddrBlks(imap, al_wrap((i + 1n)), n, l2b, inM, wl);
    }
  }
}

/**
 * Path-sensitive CFG must-def check for x86-64 MIR entry `fe`: every path to every `ret` must define all `nv` GPR
 * return registers (`rax`, `rdx`, `rcx`, `r8`). Fails closed on missing `icache`, unresolved CFG edges, or fuel limit.
 */
// local
function xavT2X64RetPathsOkP(fnName: string, fe: unknown, nv: bigint, entryM: bigint, icache: unknown, cand: unknown, mvmin: unknown, rtP: unknown): boolean {
  const idxRes = (((!(icache === null)) && icache.has(fnName)) ? (icache.get(fnName) ?? null) : null);
  if ((idxRes === null)) {
    return null;
  } else {
    const imap = nth(1n, idxRes);
    const bmap = nth(2n, idxRes);
    const nb = nth(3n, idxRes);
    const l2b = nth(4n, idxRes);
    const llist = nth(5n, idxRes);
    const hasJtbl = (al_bool((xavListLen(fe) >= 6n)) && pairp(nth(5n, fe)));
    const jmap = (
      al_truthy(hasJtbl)
        ? (() => {
          const [jok, _je, jm, _cl] = xavAmirBuildJtblMap(nth(5n, fe), l2b, fnName, new Map(), new Map());
          if (al_truthy(jok)) {
            return jm;
          } else {
            return new Map();
          }
        })()
        : new Map()
    );
    const need = xavT2X64RetMask(nv);
    if ((nb <= 0n)) {
      return null;
    } else {
      const [inM0, wl0] = xavT2SeedX64AddrBlks(imap, 0n, al_len(imap), l2b, mapPut(new Map(), 0n, cons(entryM, new Map())), [0n]);
      return xavT2CfgWl(wl0, inM0, need, nb, bmap, imap, llist, l2b, fnName, hasJtbl, jmap, cand, mvmin, rtP, al_wrap((64n + al_wrap((nb * 16n)))));
    }
  }
}

/** Collect candidate `raw-mv` entries from `fents` + bound `lmod` AIR-L headers: `(values cand meta)`. */
// local
function xavT2SeedMvminCands(fents: unknown, posAfns: unknown, fmap: unknown, cand: unknown, meta: unknown): unknown {
  if ((!pairp(fents))) {
    return [cand, meta];
  } else {
    const fe = head(fents);
    const posAfn = (pairp(posAfns) ? head(posAfns) : null);
    const fnName = ((pairp(fe) && stringp(nth(0n, fe))) ? nth(0n, fe) : null);
    if ((!stringp(fnName))) {
      return xavT2SeedMvminCands(tail(fents), (pairp(posAfns) ? tail(posAfns) : null), fmap, cand, meta);
    } else {
      const [ok, _msg, afn] = xavT2BindOneAirFn(fe, fnName, fmap, posAfn, true);
      const parts = ((al_truthy(ok) && (!(afn === null))) ? xavT2AirFnParts(afn) : null);
      const airConv = ((parts === null) ? "legacy" : xavT2AirConv(nth(2n, parts)));
      const nv = (
        ((!(parts === null)) && al_truthy(xavT2ConvHasP(airConv, "raw-mv")))
          ? xavT2RawMvValPrefix(nth(1n, parts), 0n)
          : 0n
      );
      const entryM = ((parts === null) ? 12304n : (12304n | xavT2X64EntryGprMask(nth(0n, parts), 0n, 0n)));
      return xavT2SeedMvminCands(tail(fents), (pairp(posAfns) ? tail(posAfns) : null), fmap, ((nv >= 2n) ? mapPut(cand, fnName, nv) : cand), ((nv >= 2n) ? cons([fnName, nv, entryM, fe], meta) : meta));
    }
  }
}

/** One greatest-fixpoint pruning pass of candidate `raw-mv` map `cand` via path-sensitive CFG must-def checks. */
// local
function xavT2MvminCfgPass(meta: unknown, cand: unknown, mvmin: unknown, icache: unknown, rtP: unknown, chg: boolean): unknown {
  if ((!pairp(meta))) {
    return [cand, chg];
  } else {
    const m = head(meta);
    const fnName = nth(0n, m);
    if ((!cand.has(fnName))) {
      return xavT2MvminCfgPass(tail(meta), cand, mvmin, icache, rtP, chg);
    } else if (al_truthy(xavT2X64RetPathsOkP(fnName, nth(3n, m), nth(1n, m), nth(2n, m), icache, cand, mvmin, rtP))) {
      return xavT2MvminCfgPass(tail(meta), cand, mvmin, icache, rtP, chg);
    } else {
      return xavT2MvminCfgPass(tail(meta), mapDel(cand, fnName), mvmin, icache, rtP, true);
    }
  }
}

/** Iterate path-sensitive CFG must-def pruning to its greatest fixpoint (fails closed to empty map on fuel exhaustion). */
// local
function xavT2MvminCfgFix(meta: unknown, cand: unknown, mvmin: unknown, icache: unknown, rtP: unknown, steps: bigint): unknown {
  if ((steps <= 0n)) {
    return new Map();
  } else {
    const [c2, chg] = xavT2MvminCfgPass(meta, cand, mvmin, icache, rtP, null);
    if (al_truthy(chg)) {
      return xavT2MvminCfgFix(meta, c2, mvmin, icache, rtP, al_wrap((steps - 1n)));
    } else {
      return c2;
    }
  }
}

/** Merge verified `raw-mv` counts from `cand` into `mvmin` (taking max per function). */
// local
function xavT2MergeMvmin(ks: unknown, cand: unknown, mvmin: unknown): unknown {
  if ((!pairp(ks))) {
    return mvmin;
  } else {
    const k = head(ks);
    const nv = (cand.get(k) ?? null);
    const cur = al_map_get_or(mvmin, k, 0n);
    return xavT2MergeMvmin(tail(ks), cand, ((nv > cur) ? mapPut(mvmin, k, nv) : mvmin));
  }
}

/**
 * Collect direct/indirect/conditional tailcall targets of x86-64 MIR `imap` (`op 5/6/7/8` to any non-local non-trap
 * target, or non-jump-table `op 60` as `'indirect`); targets outside `fset` (such as `rt_*` helpers) record `'indirect`.
 */
// local
function xavT2X64TailEdges(imap: unknown, i: bigint, n: bigint, l2b: unknown, fset: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(imap, i);
    const op = (pairp(ins) ? head(ins) : -1n);
    if ((al_equal(op, 5n) || al_equal(op, 6n) || al_equal(op, 7n) || al_equal(op, 8n))) {
      const tgt = ((al_equal(op, 5n) || al_equal(op, 6n)) ? ((xavListLen(ins) >= 3n) ? nth(2n, ins) : null) : (pairp(tail(ins)) ? nth(1n, ins) : null));
      if (((tgt === null) || l2b.has(xavLblKey(tgt)) || al_truthy(xavTrapLabelP(tgt)))) {
        return xavT2X64TailEdges(imap, al_wrap((i + 1n)), n, l2b, fset, acc);
      } else if ((stringp(tgt) && fset.has(tgt))) {
        return xavT2X64TailEdges(imap, al_wrap((i + 1n)), n, l2b, fset, cons(tgt, acc));
      } else {
        return xavT2X64TailEdges(imap, al_wrap((i + 1n)), n, l2b, fset, cons(sym("indirect"), acc));
      }
    } else if (al_equal(op, 60n)) {
      const [_jl, tlbl] = xavAmirJtblLoadSite(imap, 0n, al_wrap((i - 1n)), xavI1(ins), 3n);
      if ((tlbl === null)) {
        return xavT2X64TailEdges(imap, al_wrap((i + 1n)), n, l2b, fset, cons(sym("indirect"), acc));
      } else {
        return xavT2X64TailEdges(imap, al_wrap((i + 1n)), n, l2b, fset, acc);
      }
    } else {
      return xavT2X64TailEdges(imap, al_wrap((i + 1n)), n, l2b, fset, acc);
    }
  }
}

/** Collect `(fn-name . targets)` tail-edge list across `fents` using indexed `(imap, l2b)` from `icache`. */
// local
function xavT2CollectTailEdges(fents: unknown, fset: unknown, icache: unknown, acc: unknown): unknown {
  if ((!pairp(fents))) {
    return acc;
  } else {
    const fe = head(fents);
    const fnName = ((pairp(fe) && stringp(nth(0n, fe))) ? nth(0n, fe) : null);
    const idxRes = (
      (stringp(fnName) && (!(icache === null)) && icache.has(fnName))
        ? (icache.get(fnName) ?? null)
        : null
    );
    const ts = (
      (idxRes === null)
        ? (stringp(fnName) ? [sym("indirect")] : null)
        : xavT2X64TailEdges(nth(1n, idxRes), 0n, nth(0n, idxRes), nth(4n, idxRes), fset, null)
    );
    return xavT2CollectTailEdges(tail(fents), fset, icache, ((ts === null) ? acc : cons(cons(fnName, ts), acc)));
  }
}

/** Minimum `mvmin` count across tailcall targets `ts` (indirect or unknown -> 1). */
// local
function xavT2MvminTcs(ts: unknown, mvmin: unknown, acc: bigint): bigint {
  if ((!pairp(ts))) {
    return acc;
  } else {
    const t0 = head(ts);
    const ck = (stringp(t0) ? al_map_get_or(mvmin, t0, 1n) : 1n);
    return xavT2MvminTcs(tail(ts), mvmin, ((ck < acc) ? ck : acc));
  }
}

/** One greatest-fixpoint pruning pass of `mvmin` over tail-call edges `edges`. */
// local
function xavT2MvminPass(edges: unknown, mvmin: unknown, chg: boolean): unknown {
  if ((!pairp(edges))) {
    return [mvmin, chg];
  } else {
    const e = head(edges);
    const fn = head(e);
    const ov = al_map_get_or(mvmin, fn, 1n);
    const nv = xavT2MvminTcs(tail(e), mvmin, ov);
    if ((nv === ov)) {
      return xavT2MvminPass(tail(edges), mvmin, chg);
    } else {
      return xavT2MvminPass(tail(edges), ((nv <= 1n) ? mapDel(mvmin, fn) : mapPut(mvmin, fn, nv)), true);
    }
  }
}

/** Iterate `mvmin` tail-edge fixpoint to convergence (fails closed to empty map on fuel exhaustion). */
// local
function xavT2MvminFix(edges: unknown, mvmin: unknown, steps: bigint): unknown {
  if ((steps <= 0n)) {
    return new Map();
  } else {
    const [m2, chg] = xavT2MvminPass(edges, mvmin, null);
    if (al_truthy(chg)) {
      return xavT2MvminFix(edges, m2, al_wrap((steps - 1n)));
    } else {
      return m2;
    }
  }
}

/** Build set of all MIR function names in `fents`. */
// local
function xavT2FnNameSet(fents: unknown, acc: unknown): unknown {
  if ((!pairp(fents))) {
    return acc;
  } else {
    const fe = head(fents);
    return xavT2FnNameSet(tail(fents), ((pairp(fe) && stringp(nth(0n, fe))) ? mapPut(acc, nth(0n, fe), true) : acc));
  }
}

/**
 * Augment `mvmin` map ONLY from bound AIR-L `raw-mv` headers whose CFG passes path-sensitive must-def checks along
 * every path to every `ret`, then re-run the tail-edge greatest fixpoint (never trusts dumped `tier2-v1` `sig`).
 */
export function xavT2SeedRawMvMvmin(fents: unknown, lmod: unknown, mvmin: unknown, icache: unknown): unknown {
  const afns = xavT2LmodFuncs(lmod);
  if (((afns === null) || (!pairp(fents)))) {
    return mvmin;
  } else {
    const fmap = xavT2AirFnMap(afns, new Map());
    const posOk = al_bool((xavListLen(fents) === xavListLen(afns)));
    const [cand0, meta] = xavT2SeedMvminCands(fents, (al_truthy(posOk) ? afns : null), fmap, new Map(), null);
    if ((al_len(cand0) === 0n)) {
      return mvmin;
    } else {
      const rtP = cons(xavRtRaxOnlySet(), xavRtCcaPreserveSet());
      const cand1 = xavT2MvminCfgFix(meta, cand0, mvmin, icache, rtP, al_wrap((2n + al_len(cand0))));
      const m1 = xavT2MergeMvmin(mapKeys(cand1), cand1, mvmin);
      const fset = xavT2FnNameSet(fents, new Map());
      const edges = xavT2CollectTailEdges(fents, fset, icache, null);
      if ((edges === null)) {
        return m1;
      } else {
        return xavT2MvminFix(edges, m1, al_wrap((2n + al_wrap((3n * xavListLen(fents))))));
      }
    }
  }
}

/** Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed 1-to-1 MIR<->AIR binding for `arch`. */
export function xavTier2VerifyMod(arch: string, fents: unknown, lmod: unknown, v2P: boolean): [boolean, string] {
  const afns = xavT2LmodFuncs(lmod);
  const hasLmod = pairp(afns);
  const lblToAir = xavT2LblToAirMap(fents, new Map());
  if ((!al_truthy(hasLmod))) {
    return xavTier2VerifyLoop(arch, fents, null, new Map(), new Map(), v2P, null, lblToAir);
  } else {
    const [okA, msgA] = xavT2CheckAirAbiMod(lmod);
    if ((!al_truthy(okA))) {
      return [null, msgA];
    } else {
      const fmap = xavT2AirFnMap(afns, new Map());
      const nf = xavListLen(fents);
      const na = xavListLen(afns);
      if (((nf > 0n) && (!(nf === na)))) {
        return [null, ("MIR entry count (" + al_str(nf) + ") disagrees with AIR-L function count (" + al_str(na) + ")")];
      } else {
        return xavTier2VerifyLoop(arch, fents, afns, fmap, new Map(), v2P, true, lblToAir);
      }
    }
  }
}

/** Tail loop verifying each MIR entry paired 1-to-1 with its bound AIR-L function (positional + tag + no duplicates). */
// local
function xavTier2VerifyLoop(arch: string, fents: unknown, posAfns: unknown, fmap: unknown, seenAfns: unknown, v2P: boolean, hasLmod: boolean, lblToAir: unknown): [boolean, string] {
  if ((!pairp(fents))) {
    return [true, "OK"];
  } else {
    const fe = head(fents);
    const posAfn = (pairp(posAfns) ? head(posAfns) : null);
    const fnName = ((pairp(fe) && stringp(nth(0n, fe))) ? nth(0n, fe) : "?");
    const [okB, msgB, afn] = xavT2BindOneAirFn(fe, fnName, fmap, posAfn, hasLmod);
    if ((!al_truthy(okB))) {
      return [null, msgB];
    } else {
      const anm = ((al_truthy(hasLmod) && (!(afn === null))) ? xavAirId(nth(1n, afn)) : null);
      if ((stringp(anm) && seenAfns.has(anm))) {
        return [null, (fnName + ": AIR-L function '" + anm + "' already bound to MIR entry '" + (seenAfns.get(anm) ?? null) + "'")];
      } else {
        const [ok, msg] = xavTier2VerifyBound(arch, fe, null, afn, v2P, hasLmod, lblToAir);
        if ((!al_truthy(ok))) {
          return [null, msg];
        } else {
          return xavTier2VerifyLoop(arch, tail(fents), (pairp(posAfns) ? tail(posAfns) : null), fmap, (stringp(anm) ? mapPut(seenAfns, anm, fnName) : seenAfns), v2P, hasLmod, lblToAir);
        }
      }
    }
  }
}

/** Collect set of bound AIR-L `raw-mv` function names across MIR entries `fents` (empty map when `lmod` is absent). */
// local
function xavT2RawMvSetLoop(fents: unknown, posAfns: unknown, fmap: unknown, acc: XaiStrSet): XaiStrSet {
  if ((!pairp(fents))) {
    return acc;
  } else {
    const fe = head(fents);
    const pafn = (pairp(posAfns) ? head(posAfns) : null);
    const nextP = (pairp(posAfns) ? tail(posAfns) : null);
    const fnName = ((pairp(fe) && stringp(nth(0n, fe))) ? nth(0n, fe) : null);
    if ((!stringp(fnName))) {
      return xavT2RawMvSetLoop(tail(fents), nextP, fmap, acc);
    } else {
      const [ok, _msg, afn] = xavT2BindOneAirFn(fe, fnName, fmap, pafn, true);
      const parts = ((al_truthy(ok) && (!(afn === null))) ? xavT2AirFnParts(afn) : null);
      const conv = ((parts === null) ? "legacy" : xavT2AirConv(nth(2n, parts)));
      return xavT2RawMvSetLoop(tail(fents), nextP, fmap, (al_truthy(xavT2ConvHasP(conv, "raw-mv")) ? mapPut(acc, fnName, true) : acc));
    }
  }
}

/** Map each bound AIR-L `raw-mv` MIR function name in `fents` to `t` (empty map when `lmod` is absent). */
export function xavT2RawMvSet(fents: unknown, lmod: unknown): XaiStrSet {
  const afns = ((lmod === null) ? null : xavT2LmodFuncs(lmod));
  if (((afns === null) || (!pairp(fents)))) {
    return new Map();
  } else {
    return xavT2RawMvSetLoop(fents, ((xavListLen(fents) === xavListLen(afns)) ? afns : null), xavT2AirFnMap(afns, new Map()), new Map());
  }
}

/** Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed MIR<->AIR binding across all x86-64 entries. */
export function xavX64Tier2VerifyMod(fents: unknown, lmod: unknown, v2P: boolean): [boolean, string] {
  return xavTier2VerifyMod("x64", fents, lmod, v2P);
}

/** Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed MIR<->AIR binding across all AArch64 entries. */
export function xavA64Tier2VerifyMod(fents: unknown, lmod: unknown, v2P: boolean): [boolean, string] {
  return xavTier2VerifyMod("a64", fents, lmod, v2P);
}

