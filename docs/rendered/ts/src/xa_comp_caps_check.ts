// [Alien pure view (ts) | 168 fns, 0 structs | 0 effectful]
// effects: pmap=2
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function _alVecMax(v: any): number {
  if (Array.isArray(v) || v instanceof Float64Array) return 33554432;
  if (v instanceof Float32Array || v instanceof Int32Array) return 134217724;
  if (v instanceof Uint8Array) return 268435456;
  return -1;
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

/**
 * Seeds candidate non-`!dyn` indirect-calling functions whose only dynamic calls target unshadowed parameters
 * (a function passing an unchecked `'dyn` value to an effect-typed callback parameter never qualifies).
 */
export function xaFncapInitCands(names: unknown, fncaps: unknown, funs: unknown, info: unknown, globs: unknown, stypes: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const fn = head(names);
    const rec = xaSbGetVal(fn, info);
    if (((rec === null) || (nth(1n, rec) === null) || al_truthy(xaFncapTargsHasDynP(nth(10n, rec))))) {
      return xaFncapInitCands(tail(names), fncaps, funs, info, globs, stypes, acc);
    } else {
      const chit = xaSbGet(fn, fncaps);
      const cspec = (((chit === null) || (tail(chit) === null)) ? null : tail(chit));
      const dcaps = ((cspec === null) ? null : head(cspec));
      const hasdyn = xaStrInListP("dyn", dcaps);
      if (al_truthy(hasdyn)) {
        return xaFncapInitCands(tail(names), fncaps, funs, info, globs, stypes, acc);
      } else {
        const frec = xaSbGetVal(fn, funs);
        if (((frec === null) || (nth(3n, frec) === null))) {
          return xaFncapInitCands(tail(names), fncaps, funs, info, globs, stypes, acc);
        } else {
          const pnames = xaPureParamNames(nth(2n, frec), null);
          const pmap = xaFncapParamIdxMap(pnames, 0n, null);
          const pidxs = xaFncapParamIndLoop(
            xaPushExprsWith(null, null, nth(3n, frec)),
            pmap,
            pnames,
            funs,
            info,
            globs,
            stypes,
            null
          );
          if ((al_eq(pidxs, sym("bad")) || (pidxs === null))) {
            return xaFncapInitCands(tail(names), fncaps, funs, info, globs, stypes, acc);
          } else {
            return xaFncapInitCands(tail(names), fncaps, funs, info, globs, stypes, xaSbPut(fn, cons(true, pidxs), acc));
          }
        }
      }
    }
  }
}

/** Pushes a list of expressions tagged with `(sh . all-lex)` onto the call-site verification stack. */
export function xaFncapSPush(exprs: unknown, sh: unknown, allLex: unknown, stk: unknown): unknown {
  if ((exprs === null)) {
    return stk;
  } else {
    return xaFncapSPush(tail(exprs), sh, allLex, cons([head(exprs), sh, allLex], stk));
  }
}

/** Pushes `let` RHS expressions onto the call-site verification stack. */
export function xaFncapSPushLetRhss(bnds: unknown, sh: unknown, allLex: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return stk;
  } else {
    const b = head(bnds);
    const s1 = ((pairp(b) && pairp(tail(b))) ? cons([nth(1n, b), sh, allLex], stk) : stk);
    return xaFncapSPushLetRhss(tail(bnds), sh, allLex, s1);
  }
}

/** Pushes sequential `let*` RHS expressions onto the call-site verification stack, returning `(final-sh final-lex . stk)`. */
export function xaFncapSPushLetstar(bnds: unknown, sh: unknown, allLex: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return cons(cons(sh, allLex), stk);
  } else {
    const b = head(bnds);
    const s1 = ((pairp(b) && pairp(tail(b))) ? cons([nth(1n, b), sh, allLex], stk) : stk);
    const bns = xaO2LetBndNames([b], null);
    const nsh = xaSymSetAddList(bns, sh);
    const nlex = xaSymSetAddList(bns, allLex);
    return xaFncapSPushLetstar(tail(bnds), nsh, nlex, s1);
  }
}

/** Pushes `cond` clause expressions onto the call-site verification stack. */
export function xaFncapSPushCond(cls: unknown, sh: unknown, allLex: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    const s1 = (pairp(cl) ? xaFncapSPush(cl, sh, allLex, stk) : stk);
    return xaFncapSPushCond(tail(cls), sh, allLex, s1);
  }
}

/** Pushes `case` arm bodies onto the call-site verification stack. */
export function xaFncapSPushCase(cls: unknown, sh: unknown, allLex: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    const s1 = (pairp(cl) ? xaFncapSPush(tail(cl), sh, allLex, stk) : stk);
    return xaFncapSPushCase(tail(cls), sh, allLex, s1);
  }
}

/**
 * Tests whether one argument passed to a candidate pure HO function is statically pure and indirection-free (a function
 * with effect-typed callback parameters never is: the candidate calls it with unchecked arguments).
 */
export function xaFncapPureHoArgP(arg: unknown, sh: unknown, allLex: unknown, curFn: unknown, curPmap: unknown, targetFn: unknown, targetIdx: unknown, funs: unknown, info: unknown, globs: unknown, fncaps: unknown, stypes: unknown): unknown {
  if (((!(curFn === null)) &&
    al_equal(curFn, targetFn) &&
    symbolp(arg) &&
    (xaSbHasP(al_str(arg), sh) === null))) {
    const ph = xaAvlGet(al_str(arg), curPmap);
    return (al_bool((!(ph === null))) && al_equal(tail(ph), targetIdx));
  } else if (al_truthy(xaFncapIsInlineLamP(arg))) {
    const lh = xaParseLambdaHdr(tail(arg));
    const nbnd = xaSymSetAddList(nth(1n, lh), allLex);
    const lr = xaFncapAnalyzeLamWork(
      [[nbnd, nth(4n, lh)]],
      funs,
      0n,
      null,
      null,
      null,
      null,
      null,
      null,
      null,
      0n,
      null,
      null,
      null,
      [stypes, ((curFn === null) ? "<top-level>" : curFn), null]
    );
    return (
      al_bool((nth(1n, lr) === null)) &&
      (
        al_bool((xaFncapLamEffP(lr, funs, info, globs, fncaps, stypes) === null)) &&
        al_bool((xaFncapHasUnknownExtP(nth(3n, lr), funs, globs) === null))
      )
    );
  } else if ((symbolp(arg) && (xaSbHasP(al_str(arg), allLex) === null))) {
    const anm = al_str(arg);
    if (al_truthy(xaSbHasP(anm, funs))) {
      const arec = xaSbGetVal(anm, info);
      return (
        al_equal(xaFncapFnMask(anm, info, globs), 0n) &&
        (
          al_bool((xaFncapUnknownExtP(anm, funs, info, globs) === null)) &&
          (
            al_bool((xaFncapFnHasdynP(anm, fncaps, info, globs) === null)) &&
            (
              (al_bool((stypes === null)) || al_bool((xaSbGetVal((" ?fneffdecl:" + anm), stypes) === null))) &&
              (
                al_bool((!(arec === null))) &&
                (al_bool((nth(1n, arec) === null)) && al_bool((xaFncapCalleeEffParams(anm, stypes) === null)))
              )
            )
          )
        )
      );
    } else {
      return (
        al_bool((!(xaBuiltinInfo(xaBiName(anm)) === null))) &&
        (
          al_bool((xaExternCP(anm, stypes) === null)) &&
          (al_bool((xaOpRequiredCap(anm) === null)) && al_bool((xaFncapHoKind(anm) === null)))
        )
      );
    }
  } else {
    return null;
  }
}

/** Verifies every dynamically-called parameter index of `target-fn` receives a statically pure argument at one call site. */
export function xaFncapCandArgsOkP(pidxs: unknown, args: unknown, sh: unknown, allLex: unknown, curFn: unknown, curPmap: unknown, targetFn: unknown, funs: unknown, info: unknown, globs: unknown, fncaps: unknown, stypes: unknown): unknown {
  if ((pidxs === null)) {
    return true;
  } else if (al_truthy(xaFncapPureHoArgP(nth(head(pidxs), args), sh, allLex, curFn, curPmap, targetFn, head(pidxs), funs, info, globs, fncaps, stypes))) {
    return xaFncapCandArgsOkP(tail(pidxs), args, sh, allLex, curFn, curPmap, targetFn, funs, info, globs, fncaps, stypes);
  } else {
    return null;
  }
}

/** Walks expressions to disqualify any candidate HO function that escapes as a value or receives a non-pure arg. */
export function xaFncapVerifySitesLoop(stk: unknown, curFn: unknown, curPmap: unknown, funs: unknown, info: unknown, globs: unknown, fncaps: unknown, stypes: unknown, cands: unknown): unknown {
  if (((stk === null) || (cands === null))) {
    return cands;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const expr = nth(0n, it);
    const sh = nth(1n, it);
    const allLex = nth(2n, it);
    if (symbolp(expr)) {
      const nm = al_str(expr);
      if (((xaSbHasP(nm, allLex) === null) && (!(xaSbGetVal(nm, cands) === null)))) {
        return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, xaSbPut(nm, null, cands));
      } else {
        return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
      }
    } else if ((pairp(expr) === null)) {
      return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaFncapVerifySitesLoop(xaFncapSPush(expr, sh, allLex, rem), curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
      } else {
        switch (hd) {
          case sym("quote"):
          {
            return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
          }
          case sym("let"):
          {
            if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
              return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
            } else {
              const bnds = head(args);
              const s1 = xaFncapSPushLetRhss(bnds, sh, allLex, rem);
              const bns = xaO2LetBndNames(bnds, null);
              const nsh = xaSymSetAddList(bns, sh);
              const nlex = xaSymSetAddList(bns, allLex);
              return xaFncapVerifySitesLoop(xaFncapSPush(tail(args), nsh, nlex, s1), curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
            }
          }
          case sym("let*"):
          {
            if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
              return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
            } else {
              const lr = xaFncapSPushLetstar(head(args), sh, allLex, rem);
              const nsh = head(head(lr));
              const nlex = tail(head(lr));
              return xaFncapVerifySitesLoop(xaFncapSPush(tail(args), nsh, nlex, tail(lr)), curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
            }
          }
          case sym("mv-let"):
          case sym("bind"):
          {
            if (((pairp(args) === null) || (pairp(tail(args)) === null) || (pairp(tail(tail(args))) === null))) {
              return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
            } else {
              const pns = xaPureParamNames(head(args), null);
              const nsh = xaSymSetAddList(pns, sh);
              const nlex = xaSymSetAddList(pns, allLex);
              const s1 = cons([nth(1n, args), sh, allLex], xaFncapSPush(tail(tail(args)), nsh, nlex, rem));
              return xaFncapVerifySitesLoop(s1, curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
            }
          }
          case sym("lambda"):
          {
            if ((pairp(args) === null)) {
              return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
            } else {
              const lh = xaParseLambdaHdr(args);
              const pns = nth(1n, lh);
              const nsh = xaSymSetAddList(pns, sh);
              const nlex = xaSymSetAddList(pns, allLex);
              return xaFncapVerifySitesLoop(xaFncapSPush(nth(4n, lh), nsh, nlex, rem), curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
            }
          }
          case sym("cond"):
          {
            return xaFncapVerifySitesLoop(xaFncapSPushCond(args, sh, allLex, rem), curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
          }
          case sym("case"):
          {
            if ((pairp(args) === null)) {
              return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
            } else {
              return xaFncapVerifySitesLoop(cons([head(args), sh, allLex], xaFncapSPushCase(tail(args), sh, allLex, rem)), curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
            }
          }
          case sym("if"):
          case sym("and"):
          case sym("or"):
          case sym("progn"):
          case sym("catch-return"):
          case sym("return-val"):
          case sym("values"):
          case sym("with-arena"):
          {
            return xaFncapVerifySitesLoop(xaFncapSPush(args, sh, allLex, rem), curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
          }
          default:
          {
            const hn = al_str(hd);
            if (al_equal(hn, "__xa_vec_lit")) {
              return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
            } else if ((al_equal(hn, "__xa_setq") || al_equal(hn, "__xa_uniq"))) {
              const s1 = (pairp(tail(args)) ? cons([nth(1n, args), sh, allLex], rem) : rem);
              return xaFncapVerifySitesLoop(s1, curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
            } else if (al_equal(hn, "__xa_while")) {
              return xaFncapVerifySitesLoop(xaFncapSPush(args, sh, allLex, rem), curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
            } else if (((xaSbHasP(hn, allLex) === null) && (!(xaSbGetVal(hn, cands) === null)))) {
              const ce = xaSbGetVal(hn, cands);
              const frec = xaSbGetVal(hn, funs);
              const ok = (
                (!(frec === null))
                  ? (
                    (xaListLen(args) === nth(1n, frec))
                      ? xaFncapCandArgsOkP(tail(ce), args, sh, allLex, curFn, curPmap, hn, funs, info, globs, fncaps, stypes)
                      : null
                  )
                  : null
              );
              const cands1 = (al_truthy(ok) ? cands : xaSbPut(hn, null, cands));
              return xaFncapVerifySitesLoop(xaFncapSPush(args, sh, allLex, rem), curFn, curPmap, funs, info, globs, fncaps, stypes, cands1);
            } else {
              return xaFncapVerifySitesLoop(xaFncapSPush(args, sh, allLex, rem), curFn, curPmap, funs, info, globs, fncaps, stypes, cands);
            }
          }
        }
      }
    }
  }
}

/** Runs call-site and escape verification for candidate pure HO functions across all module function bodies. */
export function xaFncapVerifyAllFns(names: unknown, funs: unknown, info: unknown, globs: unknown, fncaps: unknown, stypes: unknown, cands: unknown): unknown {
  if (((names === null) || (cands === null))) {
    return cands;
  } else {
    const fn = head(names);
    const frec = xaSbGetVal(fn, funs);
    if (((frec === null) || (nth(3n, frec) === null))) {
      return xaFncapVerifyAllFns(tail(names), funs, info, globs, fncaps, stypes, cands);
    } else {
      const pnames = xaPureParamNames(nth(2n, frec), null);
      const pmap = xaFncapParamIdxMap(pnames, 0n, null);
      const plex = xaSymSetAddList(pnames, null);
      const cands1 = xaFncapVerifySitesLoop(xaFncapSPush(nth(3n, frec), null, plex, null), fn, pmap, funs, info, globs, fncaps, stypes, cands);
      return xaFncapVerifyAllFns(tail(names), funs, info, globs, fncaps, stypes, cands1);
    }
  }
}

/**
 * Computes verified pure-HO candidates for whole-program `has-ee` builds (functions whose only dynamic calls
 * target unshadowed parameters, never escape as values, and receive only statically pure indirection-free args).
 */
export function xaFncapSafeIndInfo(names: unknown, funs: unknown, info: unknown, globs: unknown, fncaps: unknown, stypes: unknown, xcmtops: unknown): unknown {
  const __th_1 = null;
  const __th_2 = xaFncapInitCands(names, fncaps, funs, info, globs, stypes, __th_1);
  const __th_3 = xaFncapVerifyAllFns(names, funs, info, globs, fncaps, stypes, __th_2);
  return xaFncapVerifySitesLoop(xaFncapSPush(xcmtops, null, null, null), null, null, funs, info, globs, fncaps, stypes, __th_3);
}

/**
 * Pass 2 of capability enforcement: requires `!dyn` on any function making an UNACCOUNTED dynamic closure
 * call when `has-ee` is set. A call whose target the effect checker already charges (`'tracked`, a callback
 * read out of an effect-parameterized container or struct field) is exempt, and never counts as the
 * `PURE_IND_CALL` an escaping effectful closure may not be linked against.
 */
export function xaFncapPass2Loop(names: unknown, fncaps: unknown, info: unknown, stypes: unknown, hasEe: unknown, hasPi: unknown, safeInfo: unknown): unknown {
  if ((names === null)) {
    return hasPi;
  } else {
    const fn = head(names);
    const rec = xaSbGetVal(fn, info);
    if ((rec === null)) {
      return xaFncapPass2Loop(tail(names), fncaps, info, stypes, hasEe, hasPi, safeInfo);
    } else {
      const pi0 = xaFncapCheckPmapInd(fn, nth(6n, rec), nth(7n, rec), info, stypes, hasEe, hasPi);
      if ((nth(1n, rec) === null)) {
        return xaFncapPass2Loop(tail(names), fncaps, info, stypes, hasEe, pi0, safeInfo);
      } else {
        const chit = xaSbGet(fn, fncaps);
        const cspec = (((chit === null) || (tail(chit) === null)) ? null : tail(chit));
        const dcaps = ((cspec === null) ? null : head(cspec));
        const trkd = al_eq(nth(1n, rec), sym("tracked"));
        const hasdyn = xaStrInListP("dyn", dcaps);
        if (al_truthy(hasEe)) {
          if ((al_truthy(hasdyn) ||
            al_truthy(trkd) ||
            ((!(safeInfo === null)) && (!(xaSbGetVal(fn, safeInfo) === null))))) {
            return xaFncapPass2Loop(tail(names), fncaps, info, stypes, hasEe, pi0, safeInfo);
          } else {
            throw new Error(("Capability error in " + (fn + ": dynamic closure call requires !dyn when module has escaping effectful closures")));
          }
        } else {
          return xaFncapPass2Loop(tail(names), fncaps, info, stypes, hasEe, (al_truthy(pi0) ? pi0 : (al_bool((hasdyn === null)) && al_bool((trkd === null)))), safeInfo);
        }
      }
    }
  }
}

/** Collects verified non-escaping `'fn` target names from `targs` (recursing into `'lamrec`) into `globs` as `" ?xcok <name>" -> mask`. */
export function xaFncapMarkTargsCloOk(stk: unknown, info: unknown, globs: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const ta = head(stk);
    const rem = tail(stk);
    const kind = nth(3n, ta);
    const aval = nth(4n, ta);
    if (al_eq(kind, sym("fn"))) {
      const m = xaFncapFnMask(aval, info, globs);
      return xaFncapMarkTargsCloOk(rem, info, globs, ((!(al_equal(m, 0n))) ? xaSbPut((" ?xcok " + stringDowncase(aval)), m, acc) : acc));
    } else if (al_eq(kind, sym("lamrec"))) {
      return xaFncapMarkTargsCloOk(xaAppendFast(nth(9n, aval), rem), info, globs, acc);
    } else {
      return xaFncapMarkTargsCloOk(rem, info, globs, acc);
    }
  }
}

/** Records `" ?xcok <name>"` for every verified effect-typed/effect-poly `'fn` argument across all functions in `info`. */
export function xaFncapMarkAllCloOk(names: unknown, info: unknown, globs: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const rec = xaSbGetVal(head(names), info);
    return xaFncapMarkAllCloOk(tail(names), info, globs, (
      ((rec === null) || (nth(10n, rec) === null))
        ? acc
        : xaFncapMarkTargsCloOk(nth(10n, rec), info, globs, acc)
    ));
  }
}

/**
 * Records `" ?xsafe <fn>" -> pidxs` in `globs` for every verified pure higher-order candidate in `safe-info` (its
 * dynamically called parameter indices), so `xa-gtyp-chk-pure-ho-args` checks each argument passed there against the
 * types the checker inferred, including the parameters of an unannotated lambda, which this pass cannot see.
 */
export function xaFncapMarkSafe(names: unknown, safeInfo: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const ce = xaSbGetVal(head(names), safeInfo);
    return xaFncapMarkSafe(tail(names), safeInfo, (
      (pairp(ce) && pairp(tail(ce)))
        ? xaSbPut((" ?xsafe " + stringDowncase(head(names))), tail(ce), acc)
        : acc
    ));
  }
}

/**
 * Top-level per-function capability verifier enforcing pure-by-default, effect-annotated/polymorphic function
 * bounds, `!dyn` isolation, worker purity, and `.xao2` ` ?xf`/` ?xe`/` ?xi` metadata.
 */
export function xaCheckFnCapsMod(mod: unknown, checkModP: unknown): unknown {
  "Enforce pure-by-default functions, effect-checked closures, !dyn, and cross-XAO2 caps across module.";
  const _cbv = xaFfiCheckCallbacksEarly(mod);
  const names = xaCmodXcmfunord(mod);
  const funs = xaCmodXcmfuns(mod);
  const globs0 = xaCmodXcmglobs(mod);
  const fncaps = xaCmodFncaps(mod);
  const tt0 = xaCmodTyptbl(mod);
  const stypes = ((tt0 === null) ? null : head(tail(tt0)));
  const modcaps = xaCmodCaps(mod);
  const hasmc = al_bool((!(modcaps === null)));
  const allowed = (al_truthy(hasmc) ? tail(modcaps) : null);
  const notc = al_bool((!(xaNthSafe(6n, xaCmodCflags(mod)) === null)));
  const utPre = xaUqBuildTbl(funs, xaCmodUtbl(mod), globs0);
  const upstr = xaFncapBuildUpstr(utPre);
  const fidx = xaFncapBuildIdx(stypes, upstr);
  const ir = xaFncapInitInfoPar(names, fncaps, funs, globs0, stypes, notc, fidx, xaCmodSandboxP(mod));
  const info0 = nth(0n, ir);
  const depnames = nth(1n, ir);
  const hasu0 = nth(2n, ir);
  const uqfns = nth(3n, ir);
  const lafns = nth(4n, ir);
  const sqfns = nth(5n, ir);
  const info1 = xaFncapFpLoop(depnames, fncaps, info0, globs0, stypes);
  const trec = xaFncapScanExprs(
    xaCmodXcmtops(mod),
    null,
    funs,
    globs0,
    [stypes, "<top-level>", null, notc, null, null, fidx]
  );
  const hasu = (hasu0 | nth(9n, trec));
  const p1 = xaFncapPass1Loop(names, fncaps, funs, info1, globs0, stypes, checkModP, allowed, hasmc, null);
  const ee1 = head(p1);
  const globs1 = tail(p1);
  const _ttg = xaFncapCheckTargsLoop("<top-level>", null, nth(10n, trec), funs, fncaps, info1, globs0, stypes);
  const _tpf = xaFncapCheckPmapfns("<top-level>", nth(6n, trec), funs, info1, globs0);
  const _tpl = xaFncapCheckPelams("<top-level>", nth(7n, trec), funs, info1, globs0, fncaps, stypes);
  const ee2 = xaFncapCheckEscbis("<top-level>", null, true, nth(8n, trec), ee1);
  const ee3 = xaFncapCheckEscfns("<top-level>", null, true, nth(4n, trec), funs, info1, globs0, ee2);
  const ee4 = xaFncapCheckElams(
    "<top-level>",
    null,
    true,
    nth(5n, trec),
    funs,
    info1,
    globs0,
    fncaps,
    stypes,
    ee3
  );
  const hasEe = (
    al_truthy(ee4)
      ? ee4
      : al_or(
        xaFncapTargsDynEeP(nth(10n, trec), funs, fncaps, info1, globs0, stypes),
        () => al_or(
          xaFncapDepsExtDyneffP(nth(2n, trec), info1, globs0),
          () => al_or(
            xaFncapTargsContEeP(nth(10n, trec), null, funs, info1, globs0, stypes),
            () => xaFncapAnyContEeP(names, funs, info1, globs0, stypes)
          )
        )
      )
  );
  const pi0 = xaFncapCheckPmapInd("<top-level>", nth(6n, trec), nth(7n, trec), info1, stypes, hasEe, null);
  const _tind = (
    (al_eq(nth(1n, trec), true) && al_truthy(hasEe))
      ? (() => { throw new Error("Capability error: top-level dynamic closure call not allowed when module has escaping effectful closures"); })()
      : (() => {
        const tmask0 = xaFncapMergeDeps(nth(2n, trec), info1, globs0, nth(0n, trec));
        const tmask = xaFncapMergeTargs(nth(10n, trec), fncaps, info1, globs0, stypes, tmask0);
        if ((!(al_equal((tmask & 256n), 0n)))) {
          throw new Error("Capability error in <top-level>: requires !dyn (top-level has no !dyn declaration)");
        } else {
          return true;
        }
      })()
  );
  const safeInfo = (
    (al_truthy(hasEe) && al_equal(xaCmodXcmobjpfx(mod), ""))
      ? xaFncapSafeIndInfo(names, funs, info1, globs0, fncaps, stypes, xaCmodXcmtops(mod))
      : null
  );
  const pi1 = xaFncapPass2Loop(names, fncaps, info1, stypes, hasEe, pi0, safeInfo);
  const hasPi = (al_truthy(pi1) ? pi1 : al_eq(nth(1n, trec), true));
  const globs1b = xaFncapMarkTargsCloOk(nth(10n, trec), info1, globs0, xaFncapMarkAllCloOk(names, info1, globs0, globs1));
  const globs1c = ((safeInfo === null) ? globs1b : xaFncapMarkSafe(mapKeys(safeInfo), safeInfo, globs1b));
  const globs2 = xaSbPut(
    " ?xi ",
    (al_truthy(hasPi) ? 1n : 0n),
    xaSbPut(" ?xe ", (al_truthy(hasEe) ? 1n : 0n), globs1c)
  );
  const mod1 = xaCmodWithV(mod, mapPut(tail(tail(tail(mod))), 2n, globs2));
  const hasRealU = al_bool((!(al_equal((hasu & 1n), 0n))));
  const hasLetAnn = al_bool((!(al_equal((hasu & 2n), 0n))));
  const ut0 = xaCmodUtbl(mod1);
  const ut1 = (al_truthy(xaSbHasP(" ?saw_uq_scan", ut0)) ? ut0 : xaSbPut(" ?saw_uq_scan", true, ut0));
  const ut2 = (
    (al_truthy(hasRealU) && (xaSbHasP(" ?has_uniq_use", ut1) === null))
      ? xaSbPut(" ?has_uniq_use", true, ut1)
      : ut1
  );
  const ut3 = (
    ((globs0 === null) && (xaSbHasP(" ?no_xu", ut2) === null))
      ? xaSbPut(" ?no_xu", true, ut2)
      : ut2
  );
  const ut4 = xaSbPut(
    " ?saw_uq_mentions",
    true,
    xaSbPut(
      " ?uq_hasu_funs",
      ((al_len(uqfns) === 0n) ? null : uqfns),
      xaSbPut(" ?saw_uq_hasu", true, xaSbPut(" ?setq_fns", sqfns, xaSbPut(" ?saw_setq_scan", true, ut3)))
    )
  );
  const mod2 = xaCmodSetUtbl(mod1, ut4);
  if (al_truthy(hasLetAnn)) {
    const tt = xaCmodTyptbl(mod2);
    const ft = ((tt === null) ? null : head(tt));
    const __th_1 = ((tt === null) ? null : head(tail(tt)));
    const __th_2 = xaSbPut(" ?has_gen", true, __th_1);
    const __th_3 = xaSbPut(" ?has_let_ann", true, __th_2);
    const __th_4 = xaSbPut(" ?let_ann_fns", lafns, __th_3);
    const __th_5 = [ft, __th_4];
    return xaCmodSetTyptbl(mod2, __th_5);
  } else {
    return mod2;
  }
}

/** Tests whether unique variable id `uid` has already been consumed in the `dead` state `(map . uid-list)`. */
export function xaUqDeadHasP(uid: unknown, dead: unknown): unknown {
  return xaSbHasP(uid, head(dead));
}

/** Marks unique variable id `uid` as consumed in `dead` (idempotently recording it in both map and branch log). */
export function xaUqDeadMark(uid: unknown, dead: unknown): unknown {
  if (al_truthy(xaUqDeadHasP(uid, dead))) {
    return dead;
  } else {
    return cons(xaSbPut(uid, true, head(dead)), cons(uid, tail(dead)));
  }
}

/** Joins consumed uids produced inside a branch (stopping at pre-branch tail) into acc. */
export function xaUqDeadJoin(brUids: unknown, stopUids: unknown, acc: unknown): unknown {
  if (((brUids === null) || al_eq(brUids, stopUids))) {
    return acc;
  } else {
    return xaUqDeadJoin(tail(brUids), stopUids, xaUqDeadMark(head(brUids), acc));
  }
}

/** Extracts the lexical variable ownership AVL map from slot 0 of a uniqueness environment. */
export function xaUqEnvVars(env: unknown): unknown {
  return nth(0n, env);
}

/** Extracts the enclosing `__xa_while` loop nesting depth from slot 1 of a uniqueness environment. */
export function xaUqEnvLdepth(env: unknown): unknown {
  return nth(1n, env);
}

/** Extracts the enclosing `with-arena` nesting depth from slot 2 of a uniqueness environment. */
export function xaUqEnvAdepth(env: unknown): unknown {
  return nth(2n, env);
}

/**
 * Extracts the closure-entry `uid` floor from slot 3 of a uniqueness environment: the first uid the innermost closure
 * binds, so only an outer `!T` variable (uid below it) counts as captured.
 */
export function xaUqEnvLamfloor(env: unknown): unknown {
  return nth(3n, env);
}

/** Replaces slot 0 (`vars`) in a uniqueness environment while preserving loop/arena/lambda depths. */
export function xaUqEnvSetVars(env: unknown, nvars: unknown): unknown {
  return [nvars, xaUqEnvLdepth(env), xaUqEnvAdepth(env), xaUqEnvLamfloor(env)];
}

/** Binds a list of non-unique (shared) variables into `vars` with monotonically increasing uids. */
export function xaUqBindSharedList(syms: unknown, vars: unknown, ld: unknown, ad: unknown, uid: unknown): unknown {
  if ((syms === null)) {
    return cons(vars, uid);
  } else {
    const nm = al_str(head(syms));
    return xaUqBindSharedList(tail(syms), xaAvlPut(nm, [null, ld, ad, uid], vars), ld, ad, (uid + 1n));
  }
}

/** Binds a function's formal parameters with their optional `!T` unique container base types at depth 0. */
export function xaUqBindParams(params: unknown, puniques: unknown, vars: unknown, uid: unknown): unknown {
  if ((params === null)) {
    return cons(vars, uid);
  } else {
    const nm = al_str(head(params));
    const ub = ((puniques === null) ? null : head(puniques));
    const rpu = ((puniques === null) ? null : tail(puniques));
    const ent = [ub, 0n, 0n, uid];
    return xaUqBindParams(tail(params), rpu, xaAvlPut(nm, ent, vars), (uid + 1n));
  }
}

/** Consumes a `'uvar` ownership token into `'ufresh` (rejecting double-use or consuming outer unique vars inside loops). */
export function xaUqConsumeAny(val: unknown, env: unknown, dead: unknown, fn: unknown): unknown {
  if ((pairp(val) && al_eq(head(val), sym("uvar")))) {
    const ubase = nth(1n, val);
    const vuid = nth(2n, val);
    const vnm = nth(3n, val);
    const vbld = nth(4n, val);
    if (al_truthy(xaUqDeadHasP(vuid, dead))) {
      throw new Error(("Uniqueness error: aliased/double use of unique variable " + vnm));
    } else if ((vbld < xaUqEnvLdepth(env))) {
      throw new Error(("Uniqueness error: cannot consume outer unique variable " + (vnm + " inside loop")));
    } else {
      return cons([sym("ufresh"), ubase], xaUqDeadMark(vuid, dead));
    }
  } else {
    return cons(val, dead);
  }
}

/** True when `base` is one of the six vector container bases produced by the family-polymorphic `vec-*` builtins. */
export function xaUqVecxBaseP(base: unknown): unknown {
  return xaStrIn(base, "vec", "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec");
}

/** Exact vector family base of a polymorphic `vec-*` call's first argument when it is a `!T`/`&T` variable, else `"!vecx"`. */
export function xaUqVecxResBase(args: unknown, env: unknown): unknown {
  if ((pairp(args) && symbolp(head(args)))) {
    const hit = xaAvlGet(al_str(head(args)), xaUqEnvVars(env));
    if ((hit === null)) {
      return "!vecx";
    } else {
      const slot = nth(0n, tail(hit));
      const b = (stringp(slot) ? slot : (al_truthy(xaBorSlotP(slot)) ? nth(1n, slot) : null));
      if ((stringp(b) && al_truthy(xaUqVecxBaseP(b)))) {
        return b;
      } else {
        return "!vecx";
      }
    }
  } else {
    return "!vecx";
  }
}

/**
 * Requires a value to be an unconsumed unique handle matching `want` (or `"!any"`), consuming `'uvar` and
 * verifying container base type.
 */
export function xaUqConsumeToUniq(val: unknown, want: unknown, msg: unknown, env: unknown, dead: unknown): unknown {
  if (al_eq(val, sym("err"))) {
    return cons((al_equal(want, "!any") ? sym("err") : [sym("ufresh"), want]), dead);
  } else if ((pairp(val) && al_eq(head(val), sym("uvar")))) {
    const ubase = nth(1n, val);
    const vuid = nth(2n, val);
    const vnm = nth(3n, val);
    const vbld = nth(4n, val);
    if ((!(al_equal(want, "!any") || al_equal(ubase, want)))) {
      throw new Error((msg + (" (expected !" + (want + (", got !" + (ubase + ")"))))));
    } else if (al_truthy(xaUqDeadHasP(vuid, dead))) {
      throw new Error(("Uniqueness error: aliased/double use of unique variable " + vnm));
    } else if ((vbld < xaUqEnvLdepth(env))) {
      throw new Error(("Uniqueness error: cannot consume outer unique variable " + (vnm + " inside loop")));
    } else {
      return cons([sym("ufresh"), ubase], xaUqDeadMark(vuid, dead));
    }
  } else if ((pairp(val) && al_eq(head(val), sym("ufresh")))) {
    const ubase = nth(1n, val);
    if ((al_equal(want, "!any") || al_equal(ubase, want))) {
      return cons(val, dead);
    } else if ((al_equal(ubase, "!vecx") && al_truthy(xaUqVecxBaseP(want)))) {
      return cons([sym("ufresh"), want], dead);
    } else {
      throw new Error((msg + (" (expected !" + (want + (", got !" + (ubase + ")"))))));
    }
  } else {
    throw new Error(msg);
  }
}

/**
 * Joins uniqueness ownership results across control-flow branches: preserves `'ufresh` only when both
 * reachable branches yield the same `!T`; a borrowed (`ubor`) arm makes the whole join borrowed.
 */
export function xaUqJoinVals(v1: unknown, v2: unknown): unknown {
  if (al_truthy(xaBorValP(v1))) {
    return v1;
  } else if (al_truthy(xaBorValP(v2))) {
    return v2;
  } else if (al_eq(v1, sym("err"))) {
    return v2;
  } else if (al_eq(v2, sym("err"))) {
    return v1;
  } else if ((pairp(v1) && pairp(v2) && al_eq(head(v1), sym("ufresh")) && al_eq(head(v2), sym("ufresh")))) {
    const b1 = nth(1n, v1);
    const b2 = nth(1n, v2);
    if (al_equal(b1, b2)) {
      return v1;
    } else if ((al_equal(b1, "!vecx") && al_truthy(xaUqVecxBaseP(b2)))) {
      return v2;
    } else if ((al_equal(b2, "!vecx") && al_truthy(xaUqVecxBaseP(b1)))) {
      return v1;
    } else {
      return sym("shared");
    }
  } else {
    return sym("shared");
  }
}

/** Unary read-only builtins (predicates, lengths, sums) that borrow a `!T` argument without consuming ownership. */
export function xaUqRo1argP(hn: unknown): unknown {
  return xaStrIn(
    hn,
    "null",
    "not",
    "pairp",
    "symbolp",
    "stringp",
    "numberp",
    "functionp",
    "futurep",
    "vecp",
    "pvecp",
    "__xa_plain_vec_p",
    "mapp",
    "pidp",
    "slicep",
    "f64p",
    "i64-vecp",
    "f64-vecp",
    "f32-vecp",
    "i32-vecp",
    "u8-vecp",
    "len",
    "length",
    "vec-len",
    "i64-vec-len",
    "f64-vec-len",
    "f32-vec-len",
    "i32-vec-len",
    "u8-vec-len",
    "map-len",
    "map-keys",
    "strbuf-len",
    "strbuf-to-str",
    "strbufp",
    "i64-vec-sum",
    "f64-vec-sum",
    "f32-vec-sum",
    "i32-vec-sum",
    "u8-vec-sum"
  );
}

/**
 * Binary read-only builtins (indexing, map lookups, equality, dot products) that borrow `!T` arguments
 * without consuming ownership.
 */
export function xaUqRo2argP(hn: unknown): unknown {
  return xaStrIn(
    hn,
    "vec-ref",
    "__xa_par_ref",
    "i64-vec-ref",
    "f64-vec-ref",
    "f32-vec-ref",
    "i32-vec-ref",
    "u8-vec-ref",
    "u8-vec-u16-at",
    "u8-vec-u32-at",
    "u8-vec-u56-at",
    "at",
    "get",
    "has",
    "map-get",
    "map-has",
    "eq",
    "equal",
    "f64-vec-dot",
    "f32-vec-dot",
    "i32-vec-dot",
    "__xa_raw_f64_ref",
    "__xa_raw_i64_ref"
  );
}

/**
 * Maps fresh-allocating container constructors (`vec`, `make-map`, non-empty `map` literals,
 * `*-vec-make`/`from-list`/`add`/`scale`) to their `!T` base type.
 */
export function xaUqFreshProdType(hn: unknown, argc: unknown): unknown {
  if ((al_equal(argc, 1n) && al_equal(hn, "strbuf-new"))) {
    return "strbuf";
  } else if (al_truthy(xaStrIn(hn, "vec", "__xa_par_vec"))) {
    return "vec";
  } else if ((al_equal(hn, "make-map") && al_equal(argc, 0n))) {
    return "map";
  } else if ((al_equal(hn, "map") && al_equal(al_mod(argc, 2n), 0n))) {
    return "map";
  } else if (((al_equal(argc, 2n) && al_truthy(xaStrIn(hn, "i64-vec-make", "ffi-read-i64-vec"))) ||
    (al_equal(argc, 1n) && al_equal(hn, "i64-vec-from-list")))) {
    return "i64-vec";
  } else if (((al_equal(argc, 1n) && al_equal(hn, "f64-vec-from-list")) ||
    (al_equal(argc, 2n) &&
      al_truthy(xaStrIn(hn, "f64-vec-make", "f64-vec-add", "f64-vec-mul", "f64-vec-scale", "ffi-read-f64-vec"))))) {
    return "f64-vec";
  } else if (((al_equal(argc, 1n) && al_equal(hn, "f32-vec-from-list")) ||
    (al_equal(argc, 2n) && al_truthy(xaStrIn(hn, "f32-vec-make", "f32-vec-add", "f32-vec-scale"))))) {
    return "f32-vec";
  } else if (((al_equal(argc, 1n) && al_equal(hn, "i32-vec-from-list")) ||
    (al_equal(argc, 2n) && al_truthy(xaStrIn(hn, "i32-vec-make", "i32-vec-add"))))) {
    return "i32-vec";
  } else if (((al_equal(argc, 1n) && al_equal(hn, "u8-vec-from-list")) ||
    (al_equal(argc, 2n) &&
      al_truthy(xaStrIn(hn, "u8-vec-make", "ffi-read-bytes", "sys-fd-read-bytes"))))) {
    return "u8-vec";
  } else if (((al_equal(argc, 2n) && al_truthy(xaStrIn(hn, "vec-append", "vec-push", "vec-take", "vec-drop"))) ||
    (al_equal(argc, 3n) && al_equal(hn, "vec-sub")) ||
    (al_equal(argc, 1n) && al_equal(hn, "vec-tail")))) {
    return "!vecx";
  } else {
    return null;
  }
}

/** Recognizes fresh-allocating vector/SIMD builtins that only borrow all their input arguments read-only. */
export function xaUqFreshRoP(hn: unknown, argc: unknown): unknown {
  return al_or(
    (
      al_equal(argc, 2n)
        ? xaStrIn(
          hn,
          "f64-vec-add",
          "f64-vec-mul",
          "f64-vec-scale",
          "f32-vec-add",
          "f32-vec-scale",
          "i32-vec-add",
          "vec-append",
          "vec-take",
          "vec-drop"
        )
        : null
    ),
    () => (
      (al_equal(argc, 3n) && al_equal(hn, "vec-sub")) ||
      (al_equal(argc, 1n) && al_equal(hn, "vec-tail"))
    )
  );
}

/**
 * Index of the packed vector an in-place SIMD builtin updates while only borrowing its other arguments (the f32
 * gather-dot builtins update their trailing out f64-vec, the f64 beam builtins and beam step their leading f64-vec,
 * the diversity selection its leading i32-vec and `u8-vec-blit-2d` its destination u8-vec), else -1.
 */
export function xaUqRoUpdIdx(hn: unknown, argc: unknown): unknown {
  if ((al_equal(argc, 8n) && al_equal(hn, "f32-vec-dot-batch"))) {
    return 7n;
  } else if ((al_equal(argc, 9n) && al_equal(hn, "ext-bytes-f32-dot-batch"))) {
    return 8n;
  } else if ((al_equal(argc, 4n) && al_equal(hn, "ext-bytes-f32-beam-search"))) {
    return 3n;
  } else if ((al_equal(argc, 9n) && al_equal(hn, "u8-vec-png-unfilter-row"))) {
    return 2n;
  } else if (((al_equal(argc, 8n) && al_equal(hn, "u8-vec-byte-op")) ||
    (al_equal(argc, 6n) && al_truthy(xaStrIn(hn, "i32-vec-vp8l-xform", "u8-vec-vp8-lpf"))))) {
    return 1n;
  } else if (((al_equal(argc, 8n) &&
      al_truthy(xaStrIn(hn, "u8-vec-blit-2d", "u8-vec-macc-u8", "u8-vec-resample-h", "u8-vec-resample-v16"))) ||
    (al_equal(argc, 7n) &&
      al_truthy(xaStrIn(
        hn,
        "u8-vec-deinterleave",
        "u8-vec-interleave",
        "secret-slot-aead-seal-into",
        "secret-slot-aead-open-into",
        "i32-vec-argon2-fill-block",
        "i64-vec-jpeg-fdct8x8"
      ))) ||
    (al_equal(argc, 6n) && al_truthy(xaStrIn(hn, "u8-vec-lut256", "u8-vec-swizzle4"))) ||
    (al_equal(argc, 5n) && al_truthy(xaStrIn(hn, "u8-vec-copy", "i32-vec-jpeg-idct8x8"))))) {
    return 0n;
  } else if ((al_equal(argc, 7n) && al_equal(hn, "f32-vec-dot-rows"))) {
    return 6n;
  } else if ((al_equal(argc, 6n) && al_truthy(xaStrIn(hn, "u8-vec-hamming-rows", "u8-vec-adc-rows")))) {
    return 5n;
  } else if (((al_equal(argc, 4n) && al_equal(hn, "f64-beam-reset")) ||
    (al_equal(argc, 7n) && al_equal(hn, "f64-beam-merge")) ||
    (al_equal(argc, 2n) && al_equal(hn, "f64-beam-pop")) ||
    (al_equal(argc, 3n) && al_equal(hn, "f64-beam-sort")) ||
    (al_equal(argc, 10n) && al_equal(hn, "f32-vec-rng-select")) ||
    (al_equal(argc, 10n) && al_equal(hn, "f32-beam-step")) ||
    (al_equal(argc, 10n) && al_equal(hn, "f32-beam-search")) ||
    (al_equal(argc, 4n) && al_truthy(xaStrIn(hn, "i64-vec-ntt", "i64-vec-pqmul", "i64-vec-ecc"))))) {
    return 0n;
  } else {
    return -1n;
  }
}

/** Arguments of a call except the one at index tidx, in order. */
export function xaUqDropNth(args: unknown, tidx: unknown, i: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else if (al_equal(i, tidx)) {
    return xaUqDropNth(tail(args), tidx, (i + 1n), acc);
  } else {
    return xaUqDropNth(tail(args), tidx, (i + 1n), cons(head(args), acc));
  }
}

/** Borrow pairs `bs` without those naming variable `nm`, in order. */
export function xaUqDropBorrowNm(bs: unknown, nm: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return reverse(acc);
  } else if (al_equal(tail(head(bs)), nm)) {
    return xaUqDropBorrowNm(tail(bs), nm, acc);
  } else {
    return xaUqDropBorrowNm(tail(bs), nm, cons(head(bs), acc));
  }
}

/**
 * Borrows the sibling arguments `ro` of an xa-uq-ro-upd-idx updater must keep alive. `u8-vec-blit-2d` and
 * `u8-vec-copy` may also read their own bare-symbol destination as the source (an in-place move/scroll): the runtime
 * reads every source byte before the call's writes reach it, so that borrow is exempt from the consumed-in-sibling check.
 */
export function xaUqRoUpdBorrows(hn: unknown, ro: unknown, targ: unknown, env: unknown): unknown {
  const bs = xaUqCollectRoBorrows(ro, env, null);
  if ((al_truthy(xaStrIn(
      hn,
      "u8-vec-blit-2d",
      "u8-vec-copy",
      "u8-vec-byte-op",
      "u8-vec-lut256",
      "u8-vec-swizzle4",
      "u8-vec-deinterleave",
      "u8-vec-interleave",
      "u8-vec-macc-u8",
      "u8-vec-png-unfilter-row",
      "i32-vec-vp8l-xform",
      "i64-vec-jpeg-fdct8x8",
      "secret-slot-aead-seal-into",
      "secret-slot-aead-open-into",
      "i32-vec-argon2-fill-block"
    )) &&
    symbolp(targ) &&
    (!(targ === null)))) {
    return xaUqDropBorrowNm(bs, al_str(targ), null);
  } else {
    return bs;
  }
}

/**
 * Evaluates an xa-uq-ro-upd-idx updater: borrow the other arguments read-only, then consume the updated packed vector
 * (uniqueness flows to the result, as for `f64-vec-axpy`) and reject a borrowed `!T` consumed by that target.
 */
export function xaUqEvalRoUpd(hn: unknown, args: unknown, tidx: unknown, env: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  const ro = xaUqDropNth(args, tidx, 0n, null);
  const targ = nth(tidx, args);
  const bs = xaUqRoUpdBorrows(hn, ro, targ, env);
  const k3 = ((bs === null) ? kstk : cons([sym("chk-borrows"), bs], kstk));
  const k2 = cons([sym("ro-upd-done"), env, xaAirLRoUpdBase(hn), hn], k3);
  return xaUqEvalRoArgsLoop(ro, env, dead, uid, cons([sym("ro-upd-target"), targ, env], k2), state);
}

/**
 * Maps an in-place container updater (`*-vec-set`, `f64-vec-axpy`, `map-put`, `map-del`, `put`) to the `!T`
 * base type it returns.
 */
export function xaUqUpdResultBase(hn: unknown, vbase: unknown): unknown {
  if (al_equal(hn, "i64-vec-set")) {
    return "i64-vec";
  } else if ((al_equal(hn, "f64-vec-set") ||
    al_equal(hn, "f64-vec-axpy") ||
    al_equal(hn, "ffi-read-f64-vec-into!"))) {
    return "f64-vec";
  } else if (al_equal(hn, "f32-vec-set")) {
    return "f32-vec";
  } else if (al_equal(hn, "i32-vec-set")) {
    return "i32-vec";
  } else if (al_truthy(xaStrIn(
    hn,
    "u8-vec-set",
    "u8-vec-set-u16",
    "u8-vec-set-u32",
    "u8-vec-set-u56",
    "u8-vec-copy-str",
    "u8-vec-copy-str-2d",
    "u8-vec-fill"
  ))) {
    return "u8-vec";
  } else if (al_equal(hn, "vec-set")) {
    return "vec";
  } else if ((al_equal(hn, "map-put") || al_equal(hn, "map-del") || al_equal(hn, "del"))) {
    return "map";
  } else {
    return vbase;
  }
}

/**
 * Returns the argument index of the consumed container target for an in-place updater (`2` for
 * `f64-vec-axpy`, `0` for `*-set`/`put`/`del`, else `-1`).
 */
export function xaUqUpdTargetIdx(hn: unknown, argc: unknown): unknown {
  if ((al_truthy(xaStrbufUpdateP(hn, argc)) || (al_equal(argc, 1n) && al_equal(hn, "strbuf-clear!")))) {
    return 0n;
  } else if ((al_equal(argc, 3n) && al_equal(hn, "f64-vec-axpy"))) {
    return 2n;
  } else if (((al_equal(argc, 3n) &&
      (al_equal(hn, "put") ||
        al_equal(hn, "vec-set") ||
        al_equal(hn, "i64-vec-set") ||
        al_equal(hn, "f64-vec-set") ||
        al_equal(hn, "f32-vec-set") ||
        al_equal(hn, "i32-vec-set") ||
        al_equal(hn, "u8-vec-set") ||
        al_equal(hn, "u8-vec-set-u16") ||
        al_equal(hn, "u8-vec-set-u32") ||
        al_equal(hn, "u8-vec-set-u56") ||
        al_equal(hn, "u8-vec-copy-str") ||
        al_equal(hn, "map-put") ||
        al_equal(hn, "ffi-read-f64-vec-into!"))) ||
    (al_equal(argc, 4n) && al_equal(hn, "u8-vec-fill")) ||
    (al_equal(argc, 5n) && al_equal(hn, "u8-vec-copy-str-2d")) ||
    (al_equal(argc, 2n) && (al_equal(hn, "map-del") || al_equal(hn, "del"))))) {
    return 0n;
  } else {
    return -1n;
  }
}

/**
 * Looks up a variable in the uniqueness env, rejecting use-after-consume and closure capture, returning
 * `'shared` on borrow or `'uvar` on move.
 */
export function xaUqSymReadableEnt(nm: unknown, borrowP: unknown, env: unknown, dead: unknown): unknown {
  const hit = xaAvlGet(nm, xaUqEnvVars(env));
  if ((hit === null)) {
    return sym("shared");
  } else {
    const ent = tail(hit);
    const ubase = nth(0n, ent);
    if (((ubase === null) || al_truthy(xaBorSlotP(ubase)))) {
      if ((ubase === null)) {
        return sym("shared");
      } else {
        return xaBorRead(nm, ubase, nth(3n, ent), borrowP, env);
      }
    } else {
      const vbld = nth(1n, ent);
      const vbad = nth(2n, ent);
      const vuid = nth(3n, ent);
      if (al_truthy(xaUqDeadHasP(vuid, dead))) {
        throw new Error(((
  al_truthy(borrowP)
    ? "Uniqueness error: use after consume of "
    : "Uniqueness error: aliased/double use of unique variable "
) + nm));
      } else if ((vuid < xaUqEnvLamfloor(env))) {
        throw new Error(("Uniqueness error: cannot capture unique variable in closure: " + nm));
      } else if (al_truthy(borrowP)) {
        return sym("shared");
      } else {
        return [sym("uvar"), ubase, vuid, nm, vbld, vbad];
      }
    }
  }
}

/**
 * Tests whether a function's parameter-uniqueness list contains at least one `!T` parameter (a base string; a
 * `(bor . base)` borrow slot never counts, so a borrowing function stays first-class and host-callable).
 */
export function xaUqAnyNonnullP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (stringp(head(xs))) {
    return true;
  } else {
    return xaUqAnyNonnullP(tail(xs));
  }
}

/** Looks up a function's uniqueness signature in `utbl` (trying exact name then lowercased name). */
export function xaUqUtblGet(fname: unknown, utbl: unknown): unknown {
  const h = xaSbGet(fname, utbl);
  if ((h === null)) {
    return xaSbGet(stringDowncase(fname), utbl);
  } else {
    return h;
  }
}

/** Checks whether a named function requires any `!unique` parameter in `utbl`. */
export function xaUqHasUniqParamP(fname: unknown, state: unknown): unknown {
  const uhit = xaUqUtblGet(fname, nth(1n, state));
  return (
    (!(uhit === null))
      ? ((!(tail(uhit) === null)) ? xaUqAnyNonnullP(head(tail(uhit))) : null)
      : null
  );
}

/**
 * Rejects first-class value references to functions with `!unique` parameters (which cannot be checked
 * across `funcall`/`apply`).
 */
export function xaUqChkFnVal(sym_2: unknown, env: unknown, state: unknown): unknown {
  const nm = al_str(sym_2);
  if (((xaSbHasP(nm, xaUqEnvVars(env)) === null) && al_truthy(xaUqHasUniqParamP(nm, state)))) {
    throw new Error(("Uniqueness error: function with !unique parameter cannot escape as a first-class value or be called via funcall/apply: " + nm));
  } else {
    return true;
  }
}

/** Rejects `(function 'fn)` references to functions with `!unique` parameters. */
export function xaUqChkQuoteFn(arg: unknown, env: unknown, state: unknown): unknown {
  if ((pairp(arg) &&
    symbolp(head(arg)) &&
    al_equal(al_str(head(arg)), "quote") &&
    pairp(tail(arg)) &&
    symbolp(nth(1n, arg)))) {
    const qnm = al_str(nth(1n, arg));
    if (al_truthy(xaUqHasUniqParamP(qnm, state))) {
      throw new Error(("Uniqueness error: function with !unique parameter cannot escape as a first-class value or be called via funcall/apply: " + qnm));
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/** Evaluates a sequence of forms in the uniqueness checker, forwarding only the final form's ownership result. */
export function xaUqEvalSeq(forms: unknown, env: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  if ((forms === null)) {
    return xaUqCont(sym("shared"), dead, uid, kstk, state);
  } else if ((tail(forms) === null)) {
    return xaUqEval(head(forms), null, env, dead, uid, kstk, state);
  } else {
    return xaUqEval(head(forms), null, env, dead, uid, cons([sym("seq"), tail(forms), env], kstk), state);
  }
}

/**
 * Core explicit-stack affine/linear uniqueness checker evaluating literals, variable borrows/moves, and
 * special/call forms.
 */
export function xaUqEval(expr: unknown, borrowP: unknown, env: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  if (((expr === null) || numberp(expr) || stringp(expr) || al_eq(expr, true))) {
    return xaUqCont(sym("shared"), dead, uid, kstk, state);
  } else if (symbolp(expr)) {
    const _fchk = xaUqChkFnVal(expr, env, state);
    return xaUqCont(xaUqSymReadableEnt(al_str(expr), borrowP, env, dead), dead, uid, kstk, state);
  } else if ((pairp(expr) === null)) {
    return xaUqCont(sym("shared"), dead, uid, kstk, state);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((symbolp(hd) === null)) {
      return xaUqEvalFnArgs(expr, 0n, null, null, env, dead, uid, kstk, state);
    } else {
      const hn = al_str(hd);
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaUqCont(sym("shared"), dead, uid, kstk, state);
      } else {
        return xaUqEvalForm(hn, args, borrowP, env, dead, uid, kstk, state);
      }
    }
  }
}

/**
 * Recognizes compiler-generated `(__xa_par_ref gsym idx)` extraction forms inside `par-let` to restore `!T`
 * fresh ownership.
 */
export function xaUqParRefFormP(rhs: unknown): unknown {
  return (
    pairp(rhs) &&
    (
      symbolp(head(rhs)) &&
      (
        al_equal(al_str(head(rhs)), "__xa_par_ref") &&
        (
          pairp(tail(rhs)) &&
          (
            symbolp(head(tail(rhs))) &&
            (
              pairp(tail(tail(rhs))) &&
              (numberp(head(tail(tail(rhs)))) && al_bool((tail(tail(tail(rhs))) === null)))
            )
          )
        )
      )
    )
  );
}

/**
 * Special-form dispatcher for the uniqueness checker handling `__xa_uniq`, `with-arena`, `let*`, `mv-let`,
 * `lambda`, loops, branches, and calls.
 */
export function xaUqEvalForm(hn: unknown, args: unknown, borrowP: unknown, env: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  if (al_equal(hn, "__xa_uniq")) {
    const ubase = (pairp(args) ? head(args) : null);
    const rhs = (pairp(tail(args)) ? nth(1n, args) : null);
    if (al_truthy(xaCcCopyTagP(xaNthSafe(2n, args)))) {
      return xaUqEval(rhs, null, env, dead, uid, cons([sym("ret-fresh"), ubase], kstk), state);
    } else if (((ubase === null) && al_eq(xaNthSafe(2n, args), sym("cc-borrow")))) {
      return xaUqEval(rhs, true, env, dead, uid, cons([sym("ret-shared")], kstk), state);
    } else if ((ubase === null)) {
      if (pairp(tail(args))) {
        return xaUqEval(rhs, borrowP, env, dead, uid, kstk, state);
      } else {
        return xaUqCont(sym("shared"), dead, uid, kstk, state);
      }
    } else if ((pairp(tail(args)) && al_truthy(xaUqParRefFormP(rhs)))) {
      return xaUqEvalRoArgs(tail(rhs), env, dead, uid, cons([sym("ret-fresh"), ubase], kstk), state);
    } else {
      return xaUqEval(rhs, null, env, dead, uid, cons([sym("uniq-cast"), ubase, env], kstk), state);
    }
  } else if (al_equal(hn, "progn")) {
    return xaUqEvalSeq(args, env, dead, uid, kstk, state);
  } else if (al_equal(hn, "with-arena")) {
    const aenv = [xaUqEnvVars(env), xaUqEnvLdepth(env), (xaUqEnvAdepth(env) + 1n), xaUqEnvLamfloor(env)];
    return xaUqEvalSeq(args, aenv, dead, uid, kstk, state);
  } else if (al_equal(hn, "let")) {
    if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
      return xaUqCont(sym("shared"), dead, uid, kstk, state);
    } else {
      return xaUqEvalLet(head(args), tail(args), env, dead, uid, kstk, state);
    }
  } else if (al_equal(hn, "let*")) {
    if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
      return xaUqCont(sym("shared"), dead, uid, kstk, state);
    } else {
      return xaUqEvalLetstar(head(args), tail(args), env, dead, uid, kstk, state);
    }
  } else if (al_equal(hn, "mv-let")) {
    if (((pairp(args) === null) || (pairp(tail(args)) === null) || (pairp(tail(tail(args))) === null))) {
      return xaUqCont(sym("shared"), dead, uid, kstk, state);
    } else {
      return xaUqEval(nth(1n, args), null, env, dead, uid, cons([sym("mvlet"), head(args), tail(tail(args)), env], kstk), state);
    }
  } else if (al_equal(hn, "lambda")) {
    if ((pairp(args) === null)) {
      return xaUqCont(sym("shared"), dead, uid, kstk, state);
    } else {
      const lh = xaParseLambdaHdr(args);
      const ps = nth(0n, lh);
      const _lchk = (
        al_truthy(tail(xaParseParamUniques(ps, null, null)))
          ? (() => { throw new Error("Uniqueness error: lambda cannot have !unique parameters"); })()
          : true
      );
      const pnames = nth(1n, lh);
      const pr = xaUqBindSharedList(pnames, xaUqEnvVars(env), xaUqEnvLdepth(env), xaUqEnvAdepth(env), uid);
      const lenv = [head(pr), xaUqEnvLdepth(env), xaUqEnvAdepth(env), uid];
      return xaUqEvalSeq(nth(4n, lh), lenv, dead, tail(pr), cons([sym("lambda-done")], kstk), state);
    }
  } else if (al_equal(hn, "__xa_while")) {
    const wenv = [xaUqEnvVars(env), (xaUqEnvLdepth(env) + 1n), xaUqEnvAdepth(env), xaUqEnvLamfloor(env)];
    if ((pairp(args) === null)) {
      return xaUqCont(sym("shared"), dead, uid, kstk, state);
    } else {
      const tst = head(args);
      return xaUqEval(tst, symbolp(tst), wenv, dead, uid, cons([sym("while-body"), tail(args), wenv], kstk), state);
    }
  } else if (al_equal(hn, "if")) {
    return xaUqEvalIf(args, env, dead, uid, kstk, state);
  } else if (al_equal(hn, "cond")) {
    return xaUqEvalCond(args, env, dead, tail(dead), null, sym("err"), uid, kstk, state);
  } else if (al_equal(hn, "case")) {
    return xaUqEvalCase(args, env, dead, uid, kstk, state);
  } else if (al_equal(hn, "and")) {
    return xaUqEvalAndor(true, args, borrowP, env, dead, uid, kstk, state);
  } else if (al_equal(hn, "or")) {
    return xaUqEvalAndor(null, args, null, env, dead, uid, kstk, state);
  } else if (al_equal(hn, "__xa_setq")) {
    return xaUqEvalSetq(args, env, dead, uid, kstk, state);
  } else if (al_equal(hn, "function")) {
    const _fnchk = (
      pairp(args)
        ? (
          symbolp(head(args))
            ? xaUqChkFnVal(head(args), env, state)
            : xaUqChkQuoteFn(head(args), env, state)
        )
        : true
    );
    return xaUqCont(sym("shared"), dead, uid, kstk, state);
  } else if ((al_equal(hn, "catch-return") || al_equal(hn, "return-val") || al_equal(hn, "values"))) {
    if (al_equal(hn, "return-val")) {
      return xaUqEvalFnArgs(args, 0n, null, hn, env, dead, uid, cons([sym("ret-err")], kstk), state);
    } else {
      return xaUqEvalFnArgs(args, 0n, null, hn, env, dead, uid, cons([sym("drop-shared"), env], kstk), state);
    }
  } else {
    return xaUqEvalCall(hn, args, borrowP, env, dead, uid, kstk, state);
  }
}

/**
 * Initiates parallel `let` uniqueness checking by evaluating initializers sequentially under outer `env`
 * before binding all vars.
 */
export function xaUqEvalLet(bnds: unknown, body: unknown, env: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  if ((bnds === null)) {
    return xaUqEvalSeq(body, env, dead, uid, kstk, state);
  } else {
    const b0 = head(bnds);
    if (((pairp(b0) === null) || (pairp(tail(b0)) === null))) {
      return xaUqEvalLet(tail(bnds), body, env, dead, uid, kstk, state);
    } else {
      return xaUqEval(nth(1n, b0), null, env, dead, uid, cons([sym("let-bnd"), b0, null, tail(bnds), body, env], kstk), state);
    }
  }
}

/** Initiates sequential `let*` uniqueness checking binding each initializer's ownership before evaluating the next. */
export function xaUqEvalLetstar(bnds: unknown, body: unknown, env: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  if ((bnds === null)) {
    return xaUqEvalSeq(body, env, dead, uid, kstk, state);
  } else {
    const b0 = head(bnds);
    if (((pairp(b0) === null) || (pairp(tail(b0)) === null))) {
      return xaUqEvalLetstar(tail(bnds), body, env, dead, uid, kstk, state);
    } else {
      return xaUqEval(nth(1n, b0), null, env, dead, uid, cons([sym("letstar-bnd"), b0, tail(bnds), body, env], kstk), state);
    }
  }
}

/** Uniqueness checker step for `if`: borrows bare-symbol conditions and branches on the pre-branch `dead` state. */
export function xaUqEvalIf(args: unknown, env: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  const argc = xaListLen(args);
  if (((argc < 2n) || (argc > 3n))) {
    return xaUqEvalFnArgs(args, 0n, null, null, env, dead, uid, cons([sym("drop-shared"), env], kstk), state);
  } else {
    const tst = head(args);
    const els = (al_equal(argc, 3n) ? nth(2n, args) : null);
    return xaUqEval(tst, symbolp(tst), env, dead, uid, cons([sym("if-thn"), nth(1n, args), els, al_equal(argc, 3n), env], kstk), state);
  }
}

/** Uniqueness checker driver for `cond` threading test-consumed `dead` states and joining consumed uids across arms. */
export function xaUqEvalCond(cls: unknown, env: unknown, tdead: unknown, rootuids: unknown, accdead: unknown, accval: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  if ((cls === null)) {
    const fdead = ((accdead === null) ? tdead : xaUqDeadJoin(tail(tdead), rootuids, accdead));
    return xaUqCont(((accdead === null) ? sym("shared") : xaUqJoinVals(accval, sym("shared"))), fdead, uid, kstk, state);
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return xaUqEvalCond(tail(cls), env, tdead, rootuids, accdead, accval, uid, kstk, state);
    } else {
      const tst = head(cl);
      const hasb = pairp(tail(cl));
      const isdef = (
        al_truthy(hasb)
          ? ((tail(cls) === null) ? xaTypCondCatchAllP(tst, xaUqEnvVars(env), nth(0n, state)) : null)
          : null
      );
      return xaUqEval(tst, (al_truthy(hasb) ? symbolp(tst) : null), env, tdead, uid, cons([sym("cond-tst"), cl, tail(cls), isdef, env, rootuids, accdead, accval], kstk), state);
    }
  }
}

/** Uniqueness checker entry for `case`: borrows bare-symbol keys before branching across arms via `xa-uq-eval-case-cls`. */
export function xaUqEvalCase(args: unknown, env: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  if ((pairp(args) === null)) {
    return xaUqCont(sym("shared"), dead, uid, kstk, state);
  } else {
    const keye = head(args);
    return xaUqEval(keye, symbolp(keye), env, dead, uid, cons([sym("case-key"), tail(args), env], kstk), state);
  }
}

/** Evaluates every `case` clause against the pre-branch `dead` state and joins their consumed sets and ownership values. */
export function xaUqEvalCaseCls(cls: unknown, hasdef: unknown, predead: unknown, accdead: unknown, accval: unknown, env: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  if ((cls === null)) {
    const fdead = ((accdead === null) ? predead : (al_truthy(hasdef) ? accdead : xaUqDeadJoin(tail(predead), tail(predead), accdead)));
    const fval = ((accdead === null) ? sym("shared") : (al_truthy(hasdef) ? accval : xaUqJoinVals(accval, sym("shared"))));
    return xaUqCont(fval, fdead, uid, kstk, state);
  } else {
    const cl = head(cls);
    if (((pairp(cl) === null) || (pairp(tail(cl)) === null))) {
      return xaUqEvalCaseCls(tail(cls), hasdef, predead, accdead, accval, env, uid, kstk, state);
    } else {
      const nd = (al_truthy(hasdef) ? hasdef : xaCaseIsDefHeadP(head(cl)));
      return xaUqEvalSeq(tail(cl), env, predead, uid, cons([sym("case-cl"), tail(cls), nd, predead, accdead, accval, env], kstk), state);
    }
  }
}

/**
 * Uniqueness checker step for short-circuiting `and`/`or` (borrowing prefix symbol tests in `and` and
 * joining consumed sets).
 */
export function xaUqEvalAndor(isand: unknown, args: unknown, borrowP: unknown, env: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  if ((args === null)) {
    return xaUqCont(sym("shared"), dead, uid, kstk, state);
  } else if ((tail(args) === null)) {
    return xaUqEval(head(args), (al_truthy(isand) ? borrowP : null), env, dead, uid, kstk, state);
  } else {
    const e0 = head(args);
    return xaUqEval(e0, (al_truthy(isand) ? symbolp(e0) : null), env, dead, uid, cons([sym("andor"), isand, tail(args), (al_truthy(isand) ? borrowP : null), env], kstk), state);
  }
}

/** Enforces `with-arena` outer-mutation bans and rejects assigning to `!unique` variables in `__xa_setq`. */
export function xaUqEvalSetq(args: unknown, env: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  if ((pairp(args) === null)) {
    return xaUqCont(sym("shared"), dead, uid, kstk, state);
  } else {
    const v = head(args);
    if (symbolp(v)) {
      const vn = al_str(v);
      const hit = xaAvlGet(vn, xaUqEnvVars(env));
      const _pchk = xaBorpChkSetq(vn, hit, kstk);
      if (((xaUqEnvAdepth(env) > 0n) && ((hit === null) || (nth(2n, tail(hit)) < xaUqEnvAdepth(env))))) {
        throw new Error("with-arena forbids mutating outer/global state");
      } else if (((!(hit === null)) && al_truthy(xaBorSlotP(nth(0n, tail(hit)))))) {
        return xaBorErrSlot(vn, nth(0n, tail(hit)), "be assigned");
      } else if (((!(hit === null)) && (!(nth(0n, tail(hit)) === null)))) {
        throw new Error(("Uniqueness error: cannot assign to unique variable " + vn));
      } else if (pairp(tail(args))) {
        return xaUqEval(nth(1n, args), null, env, dead, uid, cons([sym("drop-shared"), env, sym("setq")], kstk), state);
      } else {
        return xaUqCont(sym("shared"), dead, uid, kstk, state);
      }
    } else if (pairp(tail(args))) {
      return xaUqEval(nth(1n, args), null, env, dead, uid, cons([sym("drop-shared"), env, sym("setq")], kstk), state);
    } else {
      return xaUqCont(sym("shared"), dead, uid, kstk, state);
    }
  }
}

/**
 * Evaluates call arguments left-to-right in the uniqueness checker, validating each `!T` parameter slot via `call-arg`;
 * a bare symbol lent to a `&` borrow slot is read in borrow mode, so a lent `!T` variable stays owned.
 */
export function xaUqEvalFnArgs(args: unknown, idx: unknown, pu: unknown, fname: unknown, env: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  if ((args === null)) {
    return xaUqCont(sym("shared"), dead, uid, kstk, state);
  } else {
    const pt = ((pu === null) ? null : head(pu));
    const rpu = ((pu === null) ? null : tail(pu));
    const a0 = (
      al_truthy(xaBorSlotP(pt))
        ? head(xaNtUnprojArgs([head(args)], xaNthSafe(4n, state), xaUqEnvVars(env), null))
        : head(args)
    );
    return xaUqEval(a0, (al_truthy(xaBorSlotP(pt)) ? symbolp(a0) : null), env, dead, uid, cons([sym("call-arg"), pt, tail(args), (idx + 1n), rpu, fname, env], kstk), state);
  }
}

/** Collects `(vuid . var-name)` pairs for every bare-symbol `!T` argument borrowed by a call so sibling args cannot consume them. */
export function xaUqCollectRoBorrows(args: unknown, env: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else {
    const a0 = head(args);
    if (symbolp(a0)) {
      const nm = al_str(a0);
      const hit = xaAvlGet(nm, xaUqEnvVars(env));
      if (((!(hit === null)) && (!(nth(0n, tail(hit)) === null)))) {
        return xaUqCollectRoBorrows(tail(args), env, cons(cons(nth(3n, tail(hit)), nm), acc));
      } else {
        return xaUqCollectRoBorrows(tail(args), env, acc);
      }
    } else {
      return xaUqCollectRoBorrows(tail(args), env, acc);
    }
  }
}

/** Verifies that no `!T` variable borrowed by an earlier argument of a call was consumed by a later sibling argument. */
export function xaUqCheckBorrows(borrows: unknown, dead: unknown): unknown {
  if ((borrows === null)) {
    return true;
  } else {
    const b = head(borrows);
    if (al_truthy(xaUqDeadHasP(head(b), dead))) {
      throw new Error(("Uniqueness error: cannot consume borrowed unique variable " + (tail(b) + " in sibling argument")));
    } else {
      return xaUqCheckBorrows(tail(borrows), dead);
    }
  }
}

/** Evaluates read-only builtin arguments, borrowing bare-symbol `!T` variables while rejecting consumption in sibling args. */
export function xaUqEvalRoArgsLoop(args: unknown, env: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  if ((args === null)) {
    return xaUqCont(sym("shared"), dead, uid, kstk, state);
  } else {
    const a0 = head(args);
    return xaUqEval(a0, symbolp(a0), env, dead, uid, cons([sym("ro-arg"), tail(args), env], kstk), state);
  }
}

/** Entry point for read-only builtin argument evaluation that guards all borrowed `!T` symbols against sibling consumption. */
export function xaUqEvalRoArgs(args0: unknown, env: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  const args = xaNtUnprojArgs(args0, xaNthSafe(4n, state), xaUqEnvVars(env), null);
  const bs = xaUqCollectRoBorrows(args, env, null);
  return xaUqEvalRoArgsLoop(args, env, dead, uid, ((bs === null) ? kstk : cons([sym("chk-borrows"), bs], kstk)), state);
}

/**
 * Evaluates `(vec-push v x)`: borrows only the receiver `v` read-only (a newtype field projection `(buf-val b)`
 * borrows its owner `b`), treats the pushed element `x` as a storing position (rejecting `&T` borrows and consuming
 * `!T` owners), guards `v` against sibling consumption, and returns fresh.
 */
export function xaUqEvalVecPush(bhn: unknown, args: unknown, env: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  const roArg = xaNtUnprojArgs([nth(0n, args)], xaNthSafe(4n, state), xaUqEnvVars(env), null);
  const bs = xaUqCollectRoBorrows(roArg, env, null);
  const rbase = xaUqVecxResBase(args, env);
  const k1 = cons([sym("ret-fresh"), rbase], kstk);
  const k2 = ((bs === null) ? k1 : cons([sym("chk-borrows"), bs], k1));
  return xaUqEvalRoArgsLoop(roArg, env, dead, uid, cons([sym("call-arg"), null, [nth(1n, args)], 1n, null, bhn, env], k2), state);
}

/**
 * Call dispatcher for the uniqueness checker handling parallel ops, user fns with `!T` params/returns,
 * read-only borrows, updaters, and fresh constructors.
 */
export function xaUqEvalCall(hn: unknown, args: unknown, borrowP: unknown, env: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  if ((al_truthy(xaNtCastHeadP(hn)) && pairp(tail(args)))) {
    return xaUqEval(nth(1n, args), borrowP, env, dead, uid, kstk, state);
  } else if (al_equal(hn, "__xa_par_vec")) {
    return xaUqEvalFnArgs(args, 0n, null, hn, env, dead, uid, cons([sym("ret-fresh"), "vec"], kstk), state);
  } else if (al_equal(hn, "__xa_par_ref")) {
    if (al_equal(xaListLen(args), 2n)) {
      return xaUqEvalRoArgs(args, env, dead, uid, kstk, state);
    } else {
      return xaUqEvalFnArgs(args, 0n, null, hn, env, dead, uid, cons([sym("ret-shared")], kstk), state);
    }
  } else if ((al_equal(hn, "__xa_par_run") && al_truthy(xaBorpShapeP(args)))) {
    return xaBorpEval(args, env, dead, uid, kstk, state);
  } else if ((al_equal(hn, "__xa_par_run") || al_equal(hn, "__xa_future"))) {
    return xaUqEvalFnArgs(args, 0n, null, hn, env, dead, uid, cons([sym("ret-shared")], kstk), state);
  } else {
    const isBi = xaBiAliasP(hn);
    const bhn = (al_truthy(isBi) ? xaBiName(hn) : hn);
    const vars = xaUqEnvVars(env);
    const funs = nth(0n, state);
    if (((isBi === null) && (!(xaSbHasP(hn, vars) === null)))) {
      const _chk = xaUqSymReadableEnt(hn, null, env, dead);
      return xaUqEvalFnArgs(args, 0n, null, bhn, env, dead, uid, cons([sym("ret-shared")], kstk), state);
    } else {
      const stypes = xaNthSafe(4n, state);
      if (((al_equal(bhn, "map-get-or") || al_equal(bhn, "get-or") || al_equal(bhn, "vec-get-or")) &&
        al_equal(xaListLen(args), 3n) &&
        (al_truthy(isBi) || (stypes === null) || (xaSbGetVal((" ?user_std:" + bhn), stypes) === null)))) {
        const roPair = cons(head(xaNtUnprojArgs([nth(0n, args)], stypes, vars, null)), [nth(1n, args)]);
        const bs = xaUqCollectRoBorrows(roPair, env, null);
        const k1 = cons([sym("ret-shared")], kstk);
        const k2 = ((bs === null) ? k1 : cons([sym("chk-borrows"), bs], k1));
        return xaUqEvalRoArgsLoop(roPair, env, dead, uid, cons([sym("call-arg"), null, [nth(2n, args)], 2n, null, bhn, env], k2), state);
      } else {
        const frec = (
          al_truthy(isBi)
            ? null
            : (() => {
              const fh0 = xaSbGetVal(hn, funs);
              if ((fh0 === null)) {
                return xaSbGetVal(stringDowncase(hn), funs);
              } else {
                return fh0;
              }
            })()
        );
        if ((!(frec === null))) {
          const utbl = nth(1n, state);
          const uhit = xaUqUtblGet(hn, utbl);
          const pu = (((uhit === null) || (tail(uhit) === null)) ? null : head(tail(uhit)));
          const ru = (((uhit === null) || (tail(uhit) === null)) ? null : tail(tail(uhit)));
          const bs = xaBorCollectLent(xaNtUnprojArgs(args, xaNthSafe(4n, state), vars, null), pu, env, null);
          const k1 = cons([sym("ret-fn"), ru], kstk);
          return xaUqEvalFnArgs(args, 0n, pu, hn, env, dead, uid, ((bs === null) ? k1 : cons([sym("chk-borrows"), bs], k1)), state);
        } else {
          const argc = xaListLen(args);
          if ((al_equal(bhn, "error") || al_equal(bhn, "__xa_contract_fail"))) {
            return xaUqEvalFnArgs(args, 0n, null, bhn, env, dead, uid, cons([sym("ret-err")], kstk), state);
          } else if ((al_equal(argc, 2n) && al_equal(bhn, "vec-make"))) {
            return xaUqEvalFnArgs([head(args)], 0n, null, bhn, env, dead, uid, cons([sym("vmk-init"), nth(1n, args), env], kstk), state);
          } else if ((al_equal(argc, 2n) && al_equal(bhn, "vec-push"))) {
            return xaUqEvalVecPush(bhn, args, env, dead, uid, kstk, state);
          } else if (al_truthy(xaUqApplyVecP(bhn, args, env, state))) {
            return xaUqEvalFnArgs(args, 0n, null, bhn, env, dead, uid, cons([sym("ret-fresh"), "vec"], kstk), state);
          } else if (((al_equal(argc, 1n) && al_truthy(xaUqRo1argP(bhn))) ||
            (al_equal(argc, 2n) && al_truthy(xaUqRo2argP(bhn))) ||
            (al_equal(argc, 3n) &&
              al_truthy(xaStrIn(bhn, "u8-vec-find", "__xa_raw_f64_struct_p", "__xa_raw_i64_struct_p"))) ||
            (al_equal(argc, 4n) &&
              al_truthy(xaStrIn(
                bhn,
                "crc32c-u8-vec",
                "crc32-ieee-u8-vec",
                "adler32-update",
                "ext-bytes-f32-dot-at",
                "ext-bytes-f32-l2-at"
              ))) ||
            (al_equal(argc, 5n) &&
              al_truthy(xaStrIn(bhn, "fd-pwrite-u8", "fd-pwrite-u8-slice", "f32-vec-dot-at", "u8-vec-eq-range"))))) {
            return xaUqEvalRoArgs(args, env, dead, uid, kstk, state);
          } else if ((xaUqRoUpdIdx(bhn, argc) >= 0n)) {
            return xaUqEvalRoUpd(bhn, args, xaUqRoUpdIdx(bhn, argc), env, dead, uid, kstk, state);
          } else {
            const tidx = xaUqUpdTargetIdx(bhn, argc);
            if ((tidx >= 0n)) {
              return xaUqEvalUpd(bhn, args, argc, tidx, env, dead, uid, kstk, state);
            } else {
              const fprod = xaUqFreshProdType(bhn, argc);
              if ((!(fprod === null))) {
                const rbase = (al_equal(fprod, "!vecx") ? xaUqVecxResBase(args, env) : fprod);
                if (al_truthy(xaUqFreshRoP(bhn, argc))) {
                  return xaUqEvalRoArgs(args, env, dead, uid, cons([sym("ret-fresh"), rbase], kstk), state);
                } else {
                  return xaUqEvalFnArgs(args, 0n, null, bhn, env, dead, uid, cons([sym("ret-fresh"), rbase], kstk), state);
                }
              } else {
                const _qchk = (
                  ((al_equal(bhn, "funcall") || al_equal(bhn, "apply")) && pairp(args))
                    ? xaUqChkQuoteFn(head(args), env, state)
                    : true
                );
                return xaUqEvalFnArgs(args, 0n, null, bhn, env, dead, uid, cons([sym("ret-shared")], kstk), state);
              }
            }
          }
        }
      }
    }
  }
}

/**
 * `(apply vec ...)` whose callee is the builtin `vec` (the `__xa_b_vec` alias, or a bare `vec` no local, user
 * function or global shadows): rt_b_apply always returns a freshly allocated vector, an empty one included, and the
 * spread list's elements are shared values (a list never holds a live `!T` handle), so the result is a fresh `!vec`.
 */
export function xaUqApplyVecP(bhn: unknown, args: unknown, env: unknown, state: unknown): unknown {
  return (
    al_equal(bhn, "apply")
      ? (
        pairp(args)
          ? (
            pairp(tail(args))
              ? (
                symbolp(head(args))
                  ? (() => {
                    const fnm = al_str(head(args));
                    return (
                      al_equal(fnm, "__xa_b_vec") ||
                      (
                        al_equal(fnm, "vec") &&
                        (
                          al_bool((xaSbHasP(fnm, xaUqEnvVars(env)) === null)) &&
                          (
                            al_bool((xaSbGetVal(fnm, nth(0n, state)) === null)) &&
                            al_bool((xaSbHasP(fnm, nth(2n, state)) === null))
                          )
                        )
                      )
                    );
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

/**
 * True when `e` is a direct call of a builtin fresh constructor (`vec`, `vec-make`, `(apply vec ...)`, `make-map`,
 * `*-vec-make` ...) no local or user function shadows: a plain-typed fresh value nobody else names, which a
 * vec-make fill may share across its slots (each slot then holds a shared, never `!T`, reference).
 */
export function xaUqPlainFreshCallP(e: unknown, env: unknown, state: unknown): unknown {
  return (
    pairp(e)
      ? (
        symbolp(head(e))
          ? (
            (!(head(e) === null))
              ? (() => {
                const hn = al_str(head(e));
                const bhn = xaBiName(hn);
                const args = tail(e);
                const argc = xaListLen(args);
                return (
                  al_truthy(al_or(
                    xaBiAliasP(hn),
                    () => (
                      al_bool((xaSbHasP(hn, xaUqEnvVars(env)) === null)) &&
                      al_bool((xaSbGetVal(hn, nth(0n, state)) === null))
                    )
                  ))
                    ? (
                      (!(xaUqFreshProdType(bhn, argc) === null))
                        ? true
                        : (
                          (al_equal(argc, 2n) && al_equal(bhn, "vec-make"))
                            ? true
                            : xaUqApplyVecP(bhn, args, env, state)
                        )
                    )
                    : null
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/**
 * `vec-make` continuations: after the count, evaluate the fill (`vmk-init`), then reject a fill of `!T` type (a
 * unique variable, an update of one or a `-> !T` call), since every one of the n slots would alias that unique
 * handle, and return a fresh `!vec` (`vmk-chk`). A direct builtin fresh-constructor fill stays allowed.
 */
export function xaUqContVmk(kind: unknown, fr: unknown, val: unknown, dead: unknown, uid: unknown, rem: unknown, state: unknown): unknown {
  if (al_eq(kind, sym("vmk-init"))) {
    const c = xaUqConsumeAny(val, nth(2n, fr), dead, nth(3n, state));
    const plain = xaUqPlainFreshCallP(nth(1n, fr), nth(2n, fr), state);
    return xaUqEval(nth(1n, fr), null, nth(2n, fr), tail(c), uid, cons([sym("vmk-chk"), nth(2n, fr), plain], rem), state);
  } else if (al_truthy(xaBorValP(val))) {
    return xaBorErr(val, "be stored in vec-make");
  } else if ((pairp(val) &&
    (al_eq(head(val), sym("uvar")) || (al_eq(head(val), sym("ufresh")) && (nth(2n, fr) === null))))) {
    throw new Error(("Uniqueness error: vec-make cannot replicate unique value !" + (al_str(nth(1n, val)) + " into every slot")));
  } else {
    const c = xaUqConsumeAny(val, nth(1n, fr), dead, nth(3n, state));
    return xaUqCont([sym("ufresh"), "vec"], tail(c), uid, rem, state);
  }
}

/**
 * Evaluates in-place container updaters (`*-vec-set`, `f64-vec-axpy`, `map-put`, `map-del`, `put`),
 * consuming the target and propagating `'ufresh`.
 */
export function xaUqEvalUpd(hn: unknown, args: unknown, argc: unknown, tidx: unknown, env: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  const targ = nth(tidx, args);
  if (symbolp(targ)) {
    const _fchk = xaUqChkFnVal(targ, env, state);
    const _alive = xaUqSymReadableEnt(al_str(targ), null, env, dead);
    const _bchk = (al_truthy(xaBorValP(_alive)) ? xaBorErr(_alive, ("be updated by " + hn)) : true);
    if (al_equal(hn, "f64-vec-axpy")) {
      return xaUqEval(nth(0n, args), null, env, dead, uid, cons([sym("upd-sym-axpy"), targ, nth(1n, args), env], kstk), state);
    } else {
      return xaUqEvalFnArgs(tail(args), 0n, null, hn, env, dead, uid, cons([sym("upd-sym-finish"), hn, targ, env], kstk), state);
    }
  } else if (al_equal(hn, "f64-vec-axpy")) {
    return xaUqEval(nth(0n, args), null, env, dead, uid, cons([sym("upd-cmpd-axpy"), nth(1n, args), nth(2n, args), env], kstk), state);
  } else {
    return xaUqEval(head(args), null, env, dead, uid, cons([sym("upd-cmpd-target"), hn, tail(args), env], kstk), state);
  }
}

/**
 * Primary continuation handler for `xa-uq-eval` managing sequences, `__xa_uniq` casts, `let`/`let*`,
 * `mv-let`, `lambda`, and loops.
 */
export function xaUqCont(val: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  if ((kstk === null)) {
    return [val, dead, uid];
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_eq(kind, sym("seq"))) {
      const c = xaUqConsumeAny(val, nth(2n, fr), dead, nth(3n, state));
      return xaUqEvalSeq(nth(1n, fr), nth(2n, fr), tail(c), uid, rem, state);
    } else if (al_eq(kind, sym("uniq-cast"))) {
      const ubase = nth(1n, fr);
      const msg = ("Uniqueness error: non-unique value bound to !" + ubase);
      const _bchk = (
        al_truthy(xaBorValP(val))
          ? xaBorErr(val, ("be bound to the unique binder " + xaBorCastBinder(rem)))
          : true
      );
      const c = xaUqConsumeToUniq(val, ubase, msg, nth(2n, fr), dead);
      return xaUqCont(head(c), tail(c), uid, rem, state);
    } else if (al_eq(kind, sym("let-bnd"))) {
      const b0 = nth(1n, fr);
      const done = nth(2n, fr);
      const btodo = nth(3n, fr);
      const body = nth(4n, fr);
      const env = nth(5n, fr);
      const c = xaUqConsumeAny(val, env, dead, nth(3n, state));
      const vn = al_str(xaMacBndVar(b0));
      const rhs = nth(1n, b0);
      const isuniq = (pairp(rhs) && (symbolp(head(rhs)) && al_equal(al_str(head(rhs)), "__xa_uniq")));
      const ubase = (al_truthy(isuniq) ? head(tail(rhs)) : null);
      const ndone = cons([vn, (al_truthy(xaBorValP(val)) ? xaBorAliasSlot(val) : ubase)], done);
      if ((btodo === null)) {
        const pr = xaUqBindLetList(reverse(ndone), xaUqEnvVars(env), xaUqEnvLdepth(env), xaUqEnvAdepth(env), uid);
        return xaUqEvalSeq(body, xaUqEnvSetVars(env, head(pr)), tail(c), tail(pr), rem, state);
      } else {
        const bn = head(btodo);
        return xaUqEval(nth(1n, bn), null, env, tail(c), uid, cons([sym("let-bnd"), bn, ndone, tail(btodo), body, env], rem), state);
      }
    } else if (al_eq(kind, sym("letstar-bnd"))) {
      const b0 = nth(1n, fr);
      const btodo = nth(2n, fr);
      const body = nth(3n, fr);
      const env = nth(4n, fr);
      const c = xaUqConsumeAny(val, env, dead, nth(3n, state));
      const vn = al_str(xaMacBndVar(b0));
      const rhs = nth(1n, b0);
      const ubase = (
        (pairp(rhs) && symbolp(head(rhs)) && al_equal(al_str(head(rhs)), "__xa_uniq"))
          ? head(tail(rhs))
          : null
      );
      const ent = [
        (al_truthy(xaBorValP(val)) ? xaBorAliasSlot(val) : ubase),
        xaUqEnvLdepth(env),
        xaUqEnvAdepth(env),
        uid
      ];
      const nenv = xaUqEnvSetVars(env, xaAvlPut(vn, ent, xaUqEnvVars(env)));
      return xaUqEvalLetstar(btodo, body, nenv, tail(c), (uid + 1n), rem, state);
    } else if (al_eq(kind, sym("mvlet"))) {
      const env = nth(3n, fr);
      const c = xaUqConsumeAny(val, env, dead, nth(3n, state));
      const pnames = xaPureParamNames(nth(1n, fr), null);
      const pr = (
        al_truthy(xaBorValP(val))
          ? xaBorBindAliasList(
            pnames,
            xaUqEnvVars(env),
            xaUqEnvLdepth(env),
            xaUqEnvAdepth(env),
            uid,
            xaBorAliasSlot(val)
          )
          : xaUqBindSharedList(pnames, xaUqEnvVars(env), xaUqEnvLdepth(env), xaUqEnvAdepth(env), uid)
      );
      return xaUqEvalSeq(nth(2n, fr), xaUqEnvSetVars(env, head(pr)), tail(c), tail(pr), rem, state);
    } else if (al_eq(kind, sym("lambda-done"))) {
      return xaUqCont(sym("shared"), dead, uid, rem, state);
    } else if (al_eq(kind, sym("while-body"))) {
      const wenv = nth(2n, fr);
      const c = xaUqConsumeAny(val, wenv, dead, nth(3n, state));
      return xaUqEvalSeq(nth(1n, fr), wenv, tail(c), uid, cons([sym("drop-shared"), wenv], rem), state);
    } else if (al_eq(kind, sym("par-branch"))) {
      return xaBorpCont(fr, val, dead, uid, rem, state);
    } else if (al_eq(kind, sym("drop-shared"))) {
      const c = xaUqConsumeAny(val, nth(1n, fr), dead, nth(3n, state));
      return xaUqCont(xaBorDrop(val, xaNthSafe(2n, fr)), tail(c), uid, rem, state);
    } else {
      return xaUqCont2(kind, fr, val, dead, uid, rem, state);
    }
  }
}

/**
 * Branch continuation handler for `xa-uq-eval` joining consumed uid sets and ownership tokens across `if`,
 * `cond`, and `case` arms.
 */
export function xaUqCont2(kind: unknown, fr: unknown, val: unknown, dead: unknown, uid: unknown, rem: unknown, state: unknown): unknown {
  if (al_eq(kind, sym("if-thn"))) {
    const env = nth(4n, fr);
    const c = xaUqConsumeAny(val, env, dead, nth(3n, state));
    const predead = tail(c);
    return xaUqEval(nth(1n, fr), null, env, predead, uid, cons([sym("if-els"), nth(2n, fr), nth(3n, fr), predead, env], rem), state);
  } else if (al_eq(kind, sym("if-els"))) {
    const env = nth(4n, fr);
    const c = xaUqConsumeAny(val, env, dead, nth(3n, state));
    const predead = nth(3n, fr);
    if (al_truthy(nth(2n, fr))) {
      return xaUqEval(nth(1n, fr), null, env, predead, uid, cons([sym("if-done"), head(c), tail(c), predead, env], rem), state);
    } else {
      return xaUqCont(xaUqJoinVals(head(c), sym("shared")), tail(c), uid, rem, state);
    }
  } else if (al_eq(kind, sym("if-done"))) {
    const env = nth(4n, fr);
    const c = xaUqConsumeAny(val, env, dead, nth(3n, state));
    const predead = nth(3n, fr);
    const jdead = xaUqDeadJoin(tail(tail(c)), tail(predead), nth(2n, fr));
    return xaUqCont(xaUqJoinVals(nth(1n, fr), head(c)), jdead, uid, rem, state);
  } else if (al_eq(kind, sym("cond-tst"))) {
    const cl = nth(1n, fr);
    const rest = nth(2n, fr);
    const isdef = nth(3n, fr);
    const env = nth(4n, fr);
    const rootuids = nth(5n, fr);
    const accdead = nth(6n, fr);
    const accval = nth(7n, fr);
    const hasb = pairp(tail(cl));
    const ctst = (al_truthy(hasb) ? cons(val, dead) : xaUqConsumeAny(val, env, dead, nth(3n, state)));
    const ntdead = tail(ctst);
    if (al_truthy(hasb)) {
      return xaUqEvalSeq(tail(cl), env, ntdead, uid, cons([sym("cond-arm"), rest, isdef, ntdead, rootuids, accdead, accval, env], rem), state);
    } else {
      const naccdead = ((accdead === null) ? ntdead : xaUqDeadJoin(tail(ntdead), rootuids, accdead));
      const naccval = ((accdead === null) ? xaBorTv(val) : xaUqJoinVals(accval, xaBorTv(val)));
      return xaUqEvalCond(rest, env, ntdead, rootuids, naccdead, naccval, uid, rem, state);
    }
  } else if (al_eq(kind, sym("cond-arm"))) {
    const rest = nth(1n, fr);
    const isdef = nth(2n, fr);
    const ntdead = nth(3n, fr);
    const rootuids = nth(4n, fr);
    const accdead = nth(5n, fr);
    const accval = nth(6n, fr);
    const env = nth(7n, fr);
    const c = xaUqConsumeAny(val, env, dead, nth(3n, state));
    const naccdead = ((accdead === null) ? tail(c) : xaUqDeadJoin(tail(tail(c)), rootuids, accdead));
    const naccval = ((accdead === null) ? head(c) : xaUqJoinVals(accval, head(c)));
    if (al_truthy(isdef)) {
      const fdead = xaUqDeadJoin(tail(ntdead), rootuids, naccdead);
      return xaUqCont(naccval, fdead, uid, rem, state);
    } else {
      return xaUqEvalCond(rest, env, ntdead, rootuids, naccdead, naccval, uid, rem, state);
    }
  } else if (al_eq(kind, sym("case-key"))) {
    const env = nth(2n, fr);
    const c = xaUqConsumeAny(val, env, dead, nth(3n, state));
    return xaUqEvalCaseCls(nth(1n, fr), null, tail(c), null, sym("err"), env, uid, rem, state);
  } else if (al_eq(kind, sym("case-cl"))) {
    const env = nth(6n, fr);
    const c = xaUqConsumeAny(val, env, dead, nth(3n, state));
    const predead = nth(3n, fr);
    const accdead = nth(4n, fr);
    const accval = nth(5n, fr);
    const naccdead = ((accdead === null) ? tail(c) : xaUqDeadJoin(tail(tail(c)), tail(predead), accdead));
    const naccval = ((accdead === null) ? head(c) : xaUqJoinVals(accval, head(c)));
    return xaUqEvalCaseCls(nth(1n, fr), nth(2n, fr), predead, naccdead, naccval, env, uid, rem, state);
  } else {
    return xaUqCont3(kind, fr, val, dead, uid, rem, state);
  }
}

/**
 * Call/short-circuit continuation handler for `xa-uq-eval` managing `and`/`or`, `!T` call arguments,
 * borrows, and return-ownership frames.
 */
export function xaUqCont3(kind: unknown, fr: unknown, val: unknown, dead: unknown, uid: unknown, rem: unknown, state: unknown): unknown {
  if (al_eq(kind, sym("andor"))) {
    const isand = nth(1n, fr);
    const rest = nth(2n, fr);
    const borrowP = nth(3n, fr);
    const env = nth(4n, fr);
    const c = (al_truthy(isand) ? cons(val, dead) : xaUqConsumeAny(val, env, dead, nth(3n, state)));
    const rem2 = (((isand === null) && al_truthy(xaBorValP(val))) ? cons([sym("bor-join"), val], rem) : rem);
    if ((tail(rest) === null)) {
      return xaUqEval(head(rest), borrowP, env, tail(c), uid, (al_truthy(borrowP) ? rem2 : cons([sym("drop-shared"), env, sym("andor")], rem2)), state);
    } else {
      return xaUqEvalAndor(isand, rest, borrowP, env, tail(c), uid, rem2, state);
    }
  } else if (al_eq(kind, sym("call-arg"))) {
    const pt = nth(1n, fr);
    const rest = nth(2n, fr);
    const idx = nth(3n, fr);
    const rpu = nth(4n, fr);
    const fname = nth(5n, fr);
    const env = nth(6n, fr);
    const _bchk = (al_truthy(xaBorValP(val)) ? xaBorCallArg(val, pt, idx, fname) : true);
    const c = (
      ((pt === null) || al_truthy(xaBorSlotP(pt)))
        ? xaUqConsumeAny(val, env, dead, nth(3n, state))
        : (() => {
          const emsg = (
            al_equal(pt, "!any")
              ? ("Uniqueness error: non-unique value passed to !T param of " + fname)
              : ("Uniqueness error: non-unique value passed to !param of " + (fname + (" (expected !" + (pt + ")"))))
          );
          return xaUqConsumeToUniq(val, pt, emsg, env, dead);
        })()
    );
    return xaUqEvalFnArgs(rest, idx, rpu, fname, env, tail(c), uid, rem, state);
  } else if (al_eq(kind, sym("ro-arg"))) {
    const rest = nth(1n, fr);
    const env = nth(2n, fr);
    const c = xaUqConsumeAny(val, env, dead, nth(3n, state));
    return xaUqEvalRoArgsLoop(rest, env, tail(c), uid, rem, state);
  } else if (al_eq(kind, sym("chk-borrows"))) {
    const _ok = xaUqCheckBorrows(nth(1n, fr), dead);
    return xaUqCont(val, dead, uid, rem, state);
  } else if (al_eq(kind, sym("ro-upd-target"))) {
    return xaUqEval(nth(1n, fr), null, nth(2n, fr), dead, uid, rem, state);
  } else if (al_eq(kind, sym("ro-upd-done"))) {
    const _bchk = (al_truthy(xaBorValP(val)) ? xaBorErr(val, ("be updated by " + nth(3n, fr))) : true);
    const c = xaUqConsumeAny(val, nth(1n, fr), dead, nth(3n, state));
    const wasu = (pairp(head(c)) && al_eq(head(head(c)), sym("ufresh")));
    return xaUqCont((al_truthy(wasu) ? [sym("ufresh"), nth(2n, fr)] : sym("shared")), tail(c), uid, rem, state);
  } else if (al_eq(kind, sym("ret-shared"))) {
    return xaUqCont(sym("shared"), dead, uid, rem, state);
  } else if (al_eq(kind, sym("bor-join"))) {
    return xaUqCont(xaUqJoinVals(nth(1n, fr), val), dead, uid, rem, state);
  } else if (al_eq(kind, sym("ret-err"))) {
    return xaUqCont(sym("err"), dead, uid, rem, state);
  } else if (al_eq(kind, sym("ret-fresh"))) {
    return xaUqCont([sym("ufresh"), nth(1n, fr)], dead, uid, rem, state);
  } else if (al_eq(kind, sym("ret-fn"))) {
    const ru = nth(1n, fr);
    return xaUqCont(((ru === null) ? sym("shared") : [sym("ufresh"), ru]), dead, uid, rem, state);
  } else {
    return xaUqCont4(kind, fr, val, dead, uid, rem, state);
  }
}

/**
 * Updater continuation handler for `xa-uq-eval` completing symbol and compound-target `f64-vec-axpy` and
 * `*-set`/`put` ownership transfers. An `f64-vec-axpy` result is always unique: a consumed unique `y` is updated in
 * place (`rt_fbip_f64_vec_axpy`), and a shared one is never written, since `rt_b_f64_vec_axpy` (the FBIP routine's
 * own fallback too) always returns a freshly allocated vector, an empty one included.
 */
export function xaUqCont4(kind: unknown, fr: unknown, val: unknown, dead: unknown, uid: unknown, rem: unknown, state: unknown): unknown {
  if (al_eq(kind, sym("upd-sym-axpy"))) {
    const targ = nth(1n, fr);
    const a1 = nth(2n, fr);
    const env = nth(3n, fr);
    const c = xaUqConsumeAny(val, env, dead, nth(3n, state));
    return xaUqEval(a1, symbolp(a1), env, tail(c), uid, cons([sym("upd-sym-finish"), "f64-vec-axpy", targ, env], rem), state);
  } else if (al_eq(kind, sym("upd-sym-finish"))) {
    const hn = nth(1n, fr);
    const targ = nth(2n, fr);
    const env = nth(3n, fr);
    const cs = (
      al_equal(hn, "f64-vec-axpy")
        ? cons(val, dead)
        : xaUqConsumeAny(val, env, dead, nth(3n, state))
    );
    const c1 = xaUqSymReadableEnt(al_str(targ), null, env, tail(cs));
    if ((pairp(c1) && al_eq(head(c1), sym("uvar")))) {
      const cu = xaUqConsumeAny(c1, env, tail(cs), nth(3n, state));
      return xaUqCont([sym("ufresh"), xaUqUpdResultBase(hn, nth(1n, c1))], tail(cu), uid, rem, state);
    } else if (al_equal(hn, "f64-vec-axpy")) {
      return xaUqCont([sym("ufresh"), "f64-vec"], tail(cs), uid, rem, state);
    } else {
      return xaUqCont(sym("shared"), tail(cs), uid, rem, state);
    }
  } else if (al_eq(kind, sym("upd-cmpd-axpy"))) {
    const a1 = nth(1n, fr);
    const a2 = nth(2n, fr);
    const env = nth(3n, fr);
    const c = xaUqConsumeAny(val, env, dead, nth(3n, state));
    const bs = xaUqCollectRoBorrows([a1], env, null);
    return xaUqEval(a1, symbolp(a1), env, tail(c), uid, cons([sym("upd-cmpd-axpy2"), a2, env, bs], rem), state);
  } else if (al_eq(kind, sym("upd-cmpd-axpy2"))) {
    const env = nth(2n, fr);
    const bs = nth(3n, fr);
    const c = xaUqConsumeAny(val, env, dead, nth(3n, state));
    const k3 = cons([sym("upd-cmpd-axpy3"), env], rem);
    return xaUqEval(nth(1n, fr), null, env, tail(c), uid, ((bs === null) ? k3 : cons([sym("chk-borrows"), bs], k3)), state);
  } else if (al_eq(kind, sym("upd-cmpd-axpy3"))) {
    const c = xaUqConsumeAny(val, nth(1n, fr), dead, nth(3n, state));
    const _bchk = (al_truthy(xaBorValP(val)) ? xaBorErr(val, "be updated by f64-vec-axpy") : true);
    return xaUqCont([sym("ufresh"), "f64-vec"], tail(c), uid, rem, state);
  } else if (al_eq(kind, sym("upd-cmpd-target"))) {
    const hn = nth(1n, fr);
    const rest = nth(2n, fr);
    const env = nth(3n, fr);
    const _bchk = (al_truthy(xaBorValP(val)) ? xaBorErr(val, ("be updated by " + hn)) : true);
    const c = xaUqConsumeAny(val, env, dead, nth(3n, state));
    const v0 = head(c);
    const resbase = ((pairp(v0) && al_eq(head(v0), sym("ufresh"))) ? xaUqUpdResultBase(hn, nth(1n, v0)) : null);
    return xaUqEvalFnArgs(rest, 0n, null, hn, env, tail(c), uid, cons([sym("upd-cmpd-done"), resbase], rem), state);
  } else if ((al_eq(kind, sym("vmk-init")) || al_eq(kind, sym("vmk-chk")))) {
    return xaUqContVmk(kind, fr, val, dead, uid, rem, state);
  } else {
    const resbase = nth(1n, fr);
    return xaUqCont(((resbase === null) ? sym("shared") : [sym("ufresh"), resbase]), dead, uid, rem, state);
  }
}

/** Binds all parallel `let` variables (shared or `!T`) into `vars` with fresh monotonic uids. */
export function xaUqBindLetList(pairs: unknown, vars: unknown, ld: unknown, ad: unknown, uid: unknown): unknown {
  if ((pairs === null)) {
    return cons(vars, uid);
  } else {
    const p = head(pairs);
    const vn = nth(0n, p);
    const ub = nth(1n, p);
    const ent = [ub, ld, ad, uid];
    return xaUqBindLetList(tail(pairs), xaAvlPut(vn, ent, vars), ld, ad, (uid + 1n));
  }
}

/** Checks whether a function name in `utbl` declares at least one `!unique` parameter. */
export function xaUqFnHasUparamP(nm: unknown, utbl: unknown): unknown {
  const uhit = xaUqUtblGet(nm, utbl);
  return (
    (!(uhit === null))
      ? ((!(tail(uhit) === null)) ? xaUqAnyNonnullP(head(tail(uhit))) : null)
      : null
  );
}

/** Inserts `nm` and its lowercased spelling into the `(sym-map . low-map)` lookup pair for `!unique`-param functions. */
export function xaUqUpsetAdd(nm: unknown, sm: unknown, lm: unknown): unknown {
  const low = stringDowncase(nm);
  const sm1 = mapPut(sm, stringToSymbol(nm), true);
  const sm2 = (al_equal(low, nm) ? sm1 : mapPut(sm1, stringToSymbol(low), true));
  return cons(sm2, mapPut(lm, low, true));
}

/** Builds the `(sym-map . low-map)` pair from an explicit list of candidate `!unique`-param function names. */
export function xaUqUpsetFromList(fns: unknown, utbl: unknown, sm: unknown, lm: unknown): unknown {
  if ((fns === null)) {
    if ((al_len(sm) === 0n)) {
      return null;
    } else {
      return cons(sm, lm);
    }
  } else {
    const fn = head(fns);
    if (al_truthy(xaUqFnHasUparamP(fn, utbl))) {
      const pr = xaUqUpsetAdd(fn, sm, lm);
      return xaUqUpsetFromList(tail(fns), utbl, head(pr), tail(pr));
    } else {
      return xaUqUpsetFromList(tail(fns), utbl, sm, lm);
    }
  }
}

/** Fallback builder scanning all non-metadata keys of `utbl` for `!unique`-param functions. */
export function xaUqUpsetFromKeys(ks: unknown, utbl: unknown, sm: unknown, lm: unknown): unknown {
  if ((ks === null)) {
    if ((al_len(sm) === 0n)) {
      return null;
    } else {
      return cons(sm, lm);
    }
  } else {
    const k = head(ks);
    if ((stringp(k) &&
      (!((al_len(k) >= 2n) && al_truthy(stringEqAt(k, 0n, " ?")))) &&
      al_truthy(xaUqFnHasUparamP(k, utbl)))) {
      const pr = xaUqUpsetAdd(k, sm, lm);
      return xaUqUpsetFromKeys(tail(ks), utbl, head(pr), tail(pr));
    } else {
      return xaUqUpsetFromKeys(tail(ks), utbl, sm, lm);
    }
  }
}

/** Builds the module's `(sym-map . low-map)` of `!unique`-param functions (or `nil` when none exist). */
export function xaUqBuildUpset(utbl: unknown): unknown {
  if ((utbl === null)) {
    return null;
  } else if (al_truthy(xaSbHasP(" ?saw_fnmeta", utbl))) {
    return xaUqUpsetFromList(xaSbGetVal(" ?uq_pfns", utbl), utbl, new Map(), new Map());
  } else {
    return xaUqUpsetFromKeys(mapKeys(utbl), utbl, new Map(), new Map());
  }
}

/** Tests whether symbol `a` matches any `!unique`-param function name (exact or case-folded). */
export function xaUqSymInUpsetP(a: unknown, sm: unknown, lm: unknown): unknown {
  if (sm.has(a)) {
    return true;
  } else {
    const s = al_str(a);
    const n = al_len(s);
    return (al_truthy(xaStrHasUpperP(s, 0n, n)) ? al_bool(lm.has(stringDowncase(s))) : null);
  }
}

/** Spine-walking step testing whether any symbol in a non-datum expression list mentions a `!unique`-param function. */
export function xaUqMentionsSpine(e: unknown, stk: unknown, sm: unknown, lm: unknown): unknown {
  if (pairp(e)) {
    const a = head(e);
    if (pairp(a)) {
      return xaUqMentionsSpine(tail(e), cons(a, stk), sm, lm);
    } else if (symbolp(a)) {
      if (al_truthy(xaUqSymInUpsetP(a, sm, lm))) {
        return true;
      } else {
        return xaUqMentionsSpine(tail(e), stk, sm, lm);
      }
    } else {
      return xaUqMentionsSpine(tail(e), stk, sm, lm);
    }
  } else if ((symbolp(e) && al_truthy(xaUqSymInUpsetP(e, sm, lm)))) {
    return true;
  } else {
    return xaUqMentionsLoop(stk, sm, lm);
  }
}

/** Explicit-stack scan testing whether an expression list mentions any `!unique`-param function (including `(quote f)`). */
export function xaUqMentionsLoop(stk: unknown, sm: unknown, lm: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    if ((pairp(e) === null)) {
      if ((symbolp(e) && al_truthy(xaUqSymInUpsetP(e, sm, lm)))) {
        return true;
      } else {
        return xaUqMentionsLoop(tail(stk), sm, lm);
      }
    } else if (al_eq(head(e), sym("quote"))) {
      if ((pairp(tail(e)) && symbolp(head(tail(e))) && al_truthy(xaUqSymInUpsetP(head(tail(e)), sm, lm)))) {
        return true;
      } else {
        return xaUqMentionsLoop(tail(stk), sm, lm);
      }
    } else if (al_eq(head(e), sym("__xa_vec_lit"))) {
      return xaUqMentionsLoop(tail(stk), sm, lm);
    } else {
      return xaUqMentionsSpine(e, tail(stk), sm, lm);
    }
  }
}

/**
 * Runs affine/linear uniqueness and `with-arena` purity checking on a slice of function names, skipping functions
 * proven free of `!unique` signatures, `with-arena`/`__xa_uniq`/unique lambdas, and `!unique`-param references.
 */
export function xaUqCheckFunsFast(names: unknown, funs: unknown, utbl: unknown, globs: unknown, stypes: unknown, sawHasu: unknown, hasuMap: unknown, upset: unknown): unknown {
  if ((names === null)) {
    return true;
  } else {
    const fn = head(names);
    const frec = xaSbGetVal(fn, funs);
    if (((frec === null) || (nth(3n, frec) === null))) {
      return xaUqCheckFunsFast(tail(names), funs, utbl, globs, stypes, sawHasu, hasuMap, upset);
    } else {
      const params = nth(2n, frec);
      const body = nth(3n, frec);
      const uhit = xaUqUtblGet(fn, utbl);
      const pu = (((uhit === null) || (tail(uhit) === null)) ? null : head(tail(uhit)));
      const ru = (((uhit === null) || (tail(uhit) === null)) ? null : tail(tail(uhit)));
      const need = (
        (!(pu === null))
          ? true
          : (
            (!(ru === null))
              ? true
              : al_or(
                (
                  al_truthy(sawHasu)
                    ? (al_bool((!(hasuMap === null))) && al_bool(hasuMap.has(fn)))
                    : xaUqScanExprsP(body)
                ),
                () => ((!(upset === null)) ? xaUqMentionsLoop(body, head(upset), tail(upset)) : null)
              )
          )
      );
      if ((need === null)) {
        return xaUqCheckFunsFast(tail(names), funs, utbl, globs, stypes, sawHasu, hasuMap, upset);
      } else {
        const bp = xaUqBindParams(params, xaBorEnvPu(pu, fn, null), null, 1n);
        const env0 = [head(bp), 0n, 0n, 0n];
        const res = xaUqEvalSeq(body, env0, cons(null, null), tail(bp), null, [funs, utbl, globs, fn, stypes]);
        const _bret = (al_truthy(xaBorValP(nth(0n, res))) ? xaBorErr(nth(0n, res), "be returned") : true);
        const _rchk = (
          (ru === null)
            ? true
            : xaUqConsumeToUniq(nth(0n, res), ru, ("Uniqueness error in " + (fn + (": return must be unique !" + ru))), env0, nth(1n, res))
        );
        return xaUqCheckFunsFast(tail(names), funs, utbl, globs, stypes, sawHasu, hasuMap, upset);
      }
    }
  }
}

/** `pmap-vec` worker entry checking uniqueness over one slice of functions (returns `t` or raises on first error). */
export function xaUqCheckChunkWorker(task: unknown): unknown {
  return xaUqCheckFunsFast(al_at(task, 0n), al_at(task, 1n), al_at(task, 2n), al_at(task, 3n), al_at(task, 4n), al_at(task, 5n), al_at(task, 6n), al_at(task, 7n));
}

/** Builds the vector of chunk tasks for parallel `xa-uq-check-funs-par`. */
export function xaUqMkCheckTasks(chunks: unknown, funs: unknown, utbl: unknown, globs: unknown, stypes: unknown, sawHasu: unknown, hasuMap: unknown, upset: unknown, acc: unknown): unknown {
  if ((chunks === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaUqMkCheckTasks(tail(chunks), funs, utbl, globs, stypes, sawHasu, hasuMap, upset, cons([head(chunks), funs, utbl, globs, stypes, sawHasu, hasuMap, upset], acc));
  }
}

/**
 * Runs uniqueness checking across `names`, parallelizing via `pmap-vec` only for large modules (>=1024 non-sandbox
 * functions) so smaller compiles never pay an early multicore promotion barrier.
 */
export function xaUqCheckFunsPar(names: unknown, funs: unknown, utbl: unknown, globs: unknown, stypes: unknown, sb: unknown): unknown {
  const sawHasu = xaSbHasP(" ?saw_uq_hasu", utbl);
  const sawMent = xaSbHasP(" ?saw_uq_mentions", utbl);
  const hasuMap = (al_truthy(sawHasu) ? xaSbGetVal(" ?uq_hasu_funs", utbl) : null);
  const upset = (al_truthy(sawMent) ? null : xaUqBuildUpset(utbl));
  const n = xaListLen(names);
  if (((sb === null) && (!(upset === null)) && (n >= 1024n))) {
    const nw = 8n;
    const chunks = xaO2SplitNamesLoop(names, nw, al_wrap(al_div(n, nw)), al_mod(n, nw), null);
    const tasks = xaUqMkCheckTasks(chunks, funs, utbl, globs, stypes, sawHasu, hasuMap, upset, null);
    const _rv = pmapVec(xaUqCheckChunkWorker, tasks);
    return true;
  } else {
    return xaUqCheckFunsFast(names, funs, utbl, globs, stypes, sawHasu, hasuMap, upset);
  }
}

/**
 * Runs affine/linear uniqueness and `with-arena` purity checking on every function body, verifying `!T`
 * return annotations.
 */
export function xaUqCheckFunsLoop(names: unknown, funs: unknown, utbl: unknown, globs: unknown, stypes: unknown): unknown {
  return xaUqCheckFunsPar(names, funs, utbl, globs, stypes, true);
}

/** Runs affine/linear uniqueness and `with-arena` purity checking across top-level expressions. */
export function xaUqCheckTopsLoop(tops: unknown, funs: unknown, utbl: unknown, globs: unknown, stypes: unknown, dead: unknown, uid: unknown): unknown {
  if ((tops === null)) {
    return true;
  } else {
    const e = head(tops);
    const res = xaUqEval(e, null, [null, 0n, 0n, 0n], dead, uid, null, [funs, utbl, globs, "<top-level>", stypes]);
    const c = xaUqConsumeAny(nth(0n, res), [null, 0n, 0n, 0n], nth(1n, res), "<top-level>");
    return xaUqCheckTopsLoop(tail(tops), funs, utbl, globs, stypes, tail(c), nth(2n, res));
  }
}

/** Decodes an external `.xao2` ` ?xu <fn>` bitmask into a parameter-uniqueness list (`"!any"` for set bits). */
export function xaUqMaskToPu(umask: unknown, idx: unknown, ar: unknown, acc: unknown): unknown {
  if ((idx >= ar)) {
    return reverse(acc);
  } else {
    const isU = ((idx < 60n) ? al_bool((!(al_equal((umask & al_wrap((1n << (idx & 63n)))), 0n)))) : null);
    return xaUqMaskToPu(umask, (idx + 1n), ar, cons((al_truthy(isU) ? "!any" : null), acc));
  }
}

/**
 * Populates `utbl` with external `.xao2` ` ?xu <fn>` uniqueness parameter masks so cross-module calls
 * enforce `!T` ownership.
 */
export function xaUqBuildTblLoop(ks: unknown, globs: unknown, funs: unknown, utbl: unknown): unknown {
  if ((ks === null)) {
    return utbl;
  } else {
    const k = head(ks);
    if (((al_len(k) >= 6n) && al_truthy(stringEqAt(k, 0n, " ?xu ")))) {
      const nm = al_sub(k, 5n, al_len(k));
      const vhit = xaSbGet(k, globs);
      const umask = ((vhit === null) ? 0n : tail(vhit));
      if ((numberp(umask) && (umask > 0n))) {
        const fhit = xaSbGet(nm, funs);
        if (((!(fhit === null)) && (xaSbHasP(nm, utbl) === null))) {
          const ar = nth(1n, tail(fhit));
          if ((ar > 0n)) {
            const pu = xaUqMaskToPu(umask, 0n, ar, null);
            const ut1 = xaSbPut(" ?has_uniq", true, xaSbPut(nm, cons(pu, null), utbl));
            const ut2 = (
              al_truthy(xaSbHasP(" ?saw_fnmeta", ut1))
                ? xaSbPut(" ?uq_pfns", cons(nm, xaSbGetVal(" ?uq_pfns", ut1)), ut1)
                : ut1
            );
            return xaUqBuildTblLoop(tail(ks), globs, funs, ut2);
          } else {
            return xaUqBuildTblLoop(tail(ks), globs, funs, utbl);
          }
        } else {
          return xaUqBuildTblLoop(tail(ks), globs, funs, utbl);
        }
      } else {
        return xaUqBuildTblLoop(tail(ks), globs, funs, utbl);
      }
    } else {
      return xaUqBuildTblLoop(tail(ks), globs, funs, utbl);
    }
  }
}

/** Augments the module's uniqueness table with external `.xao2` uniqueness metadata from `globs`. */
export function xaUqBuildTbl(funs: unknown, utbl: unknown, globs: unknown): unknown {
  if (((globs === null) || al_truthy(xaSbHasP(" ?no_xu", utbl)))) {
    return utbl;
  } else {
    const ks = mapKeys(globs);
    return xaBorBuildExt(ks, globs, funs, utbl, xaUqBuildTblLoop(ks, globs, funs, utbl));
  }
}

/** Fallback scan checking whether any entry in `utbl` holds a non-nil uniqueness signature. */
export function xaUqUtblAnyNonnilP(ks: unknown, utbl: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if ((!(xaSbGetVal(head(ks), utbl) === null))) {
    return true;
  } else {
    return xaUqUtblAnyNonnilP(tail(ks), utbl);
  }
}

/** Fast-path check testing whether the module has any `!T`-annotated function signatures. */
export function xaUqUtblNonemptyP(utbl: unknown): unknown {
  if ((utbl === null)) {
    return null;
  } else if ((al_truthy(xaSbHasP(" ?saw_fnmeta", utbl)) || al_truthy(xaSbHasP(" ?saw_uq_scan", utbl)))) {
    return xaSbHasP(" ?has_uniq", utbl);
  } else {
    return xaUqUtblAnyNonnilP(mapKeys(utbl), utbl);
  }
}

/**
 * Checks whether a `lambda` parameter list contains any `!T` uniqueness annotation (which triggers
 * uniqueness checking to reject it).
 */
export function xaUqPsHasUniqP(ps: unknown): unknown {
  if ((pairp(ps) === null)) {
    return null;
  } else {
    const p = head(ps);
    if ((pairp(p) && pairp(tail(p)) && al_truthy(xaTypeIsUniqueP(nth(1n, p))))) {
      return true;
    } else {
      return xaUqPsHasUniqP(tail(ps));
    }
  }
}

/** Fast-path scan detecting whether an expression tree uses `__xa_uniq`, `with-arena`, or `!T` lambda params. */
export function xaUqScanExprsP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((pairp(e) === null)) {
      return xaUqScanExprsP(rem);
    } else {
      const hd = head(e);
      const args = tail(e);
      if (symbolp(hd)) {
        const hn = al_str(hd);
        if ((al_equal(hn, "with-arena") || al_equal(hn, "vec-make") || al_equal(hn, "__xa_b_vec-make"))) {
          return true;
        } else if (al_equal(hn, "__xa_uniq")) {
          if ((pairp(args) && (!(head(args) === null)))) {
            return true;
          } else {
            return xaUqScanExprsP((pairp(tail(args)) ? cons(nth(1n, args), rem) : rem));
          }
        } else if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaUqScanExprsP(rem);
        } else if (al_equal(hn, "lambda")) {
          if ((pairp(args) && al_truthy(xaUqPsHasUniqP(head(args))))) {
            return true;
          } else {
            const lbody = (pairp(args) ? nth(4n, xaParseLambdaHdr(args)) : null);
            return xaUqScanExprsP((pairp(lbody) ? cons(lbody, rem) : rem));
          }
        } else {
          return xaUqScanExprsP((pairp(args) ? cons(args, rem) : rem));
        }
      } else {
        const s1 = (pairp(args) ? cons(args, rem) : rem);
        const s2 = (pairp(hd) ? cons(hd, s1) : s1);
        return xaUqScanExprsP(s2);
      }
    }
  }
}

/** Fast-path scan checking whether any function body in the module requires running the uniqueness/arena checker. */
export function xaUqScanFunsUsesP(names: unknown, funs: unknown): unknown {
  if ((names === null)) {
    return null;
  } else {
    const frec = xaSbGetVal(head(names), funs);
    if (((!(frec === null)) && (!(nth(3n, frec) === null)) && al_truthy(xaUqScanExprsP(nth(3n, frec))))) {
      return true;
    } else {
      return xaUqScanFunsUsesP(tail(names), funs);
    }
  }
}

/**
 * Top-level uniqueness (`!vec`/`!map`/`!*-vec`) and `with-arena` purity verifier, fast-skipping modules
 * with no unique or arena constructs.
 */
export function xaCheckUniqueMod(mod: unknown): unknown {
  "Enforce linear uniqueness (!vec/!map/!*-vec) and with-arena purity across module.";
  const names = xaCmodXcmfunord(mod);
  const funs = xaCmodXcmfuns(mod);
  const globs = xaCmodXcmglobs(mod);
  const utbl = xaUqBuildTbl(funs, xaCmodUtbl(mod), globs);
  const tops = xaCmodXcmtops(mod);
  if (((xaUqUtblNonemptyP(utbl) === null) &&
    al_truthy((
      al_truthy(xaSbHasP(" ?saw_uq_scan", utbl))
        ? al_bool((xaSbHasP(" ?has_uniq_use", utbl) === null))
        : (al_bool((xaUqScanFunsUsesP(names, funs) === null)) && al_bool((xaUqScanExprsP(tops) === null)))
    )))) {
    return mod;
  } else {
    const tt = xaCmodTyptbl(mod);
    const stypes = ((tt === null) ? null : head(tail(tt)));
    const _ok1 = xaUqCheckFunsPar(names, funs, utbl, globs, stypes, xaCmodSandboxP(mod));
    const _ok2 = xaUqCheckTopsLoop(tops, funs, utbl, globs, stypes, cons(null, null), 1n);
    return mod;
  }
}

/** Rest-map entry of a name: `(fixed-count . lambda-p)`, or `nil` when the name is not a variadic callee. */
export function xaRstlGet(nm: unknown, rmap: unknown): unknown {
  const hit = xaSbGet(nm, rmap);
  if ((hit === null)) {
    return null;
  } else {
    return tail(hit);
  }
}

/** Fixed-parameter count of a rest-map entry, or `-1` for a plain or shadowed name. */
export function xaRstlK(ent: unknown): unknown {
  if ((ent === null)) {
    return -1n;
  } else {
    return head(ent);
  }
}

/** Shadows a binder name so a local binding of a variadic function name never packs its call sites. */
export function xaRstlMask(nm: unknown, rmap: unknown): unknown {
  return xaSbPut(nm, cons(-1n, null), rmap);
}

/** Shadows one binder spec (bare `x` or typed `(x T)`) in the rest map. */
export function xaRstlMaskBinder(b: unknown, rmap: unknown): unknown {
  const nm = xaChkBinderName(b);
  if ((nm === null)) {
    return rmap;
  } else {
    return xaRstlMask(al_str(nm), rmap);
  }
}

/** Shadows every binder of a `lambda`, `bind`, or `mv-let` parameter list. */
export function xaRstlMaskBinders(bs: unknown, rmap: unknown): unknown {
  if ((pairp(bs) === null)) {
    return rmap;
  } else {
    return xaRstlMaskBinders(tail(bs), xaRstlMaskBinder(head(bs), rmap));
  }
}

/** Drops the `&rest` marker from a parameter list, leaving the rest binder as the final fixed parameter. */
export function xaRstlStripLoop(ps: unknown, acc: unknown): unknown {
  if ((pairp(ps) === null)) {
    return reverse(acc);
  } else if (al_truthy(xaRestMarkerP(head(ps)))) {
    return xaRstlStripLoop(tail(ps), acc);
  } else {
    return xaRstlStripLoop(tail(ps), cons(head(ps), acc));
  }
}

/** Compiled parameter list of a variadic function or lambda: the `&rest` marker names no slot of its own. */
export function xaRstlStripParams(ps: unknown): unknown {
  if ((xaRestMarkerIdx(ps, 0n) < 0n)) {
    return ps;
  } else {
    return xaRstlStripLoop(ps, null);
  }
}

/** Fixed-parameter count a `(lambda ...)` literal declares before `&rest`, or `-1` when it is not variadic. */
export function xaRstlLamRidx(e: unknown): unknown {
  if ((pairp(e) &&
    al_truthy(xaProperListP(e)) &&
    symbolp(head(e)) &&
    al_equal(stringDowncase(al_str(head(e))), "lambda") &&
    pairp(tail(e)) &&
    al_truthy(xaProperListP(nth(1n, e))))) {
    return xaRestMarkerIdx(nth(1n, e), 0n);
  } else {
    return -1n;
  }
}

/** Builds the rest list of one call site: `nil` for no extra arguments, else a shadow-proof `list` call. */
export function xaRstlPack(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    return cons(sym("__xa_b_list"), xs);
  }
}

/** Splits a call's argument list after the `k` fixed arguments, returning `(fixed . extra)`. */
export function xaRstlSplit(args: unknown, k: unknown, acc: unknown): unknown {
  if (((k <= 0n) || (pairp(args) === null))) {
    return cons(reverse(acc), args);
  } else {
    return xaRstlSplit(tail(args), (k - 1n), cons(head(args), acc));
  }
}

/**
 * Rebuilds a variadic call from its final argument list: `("d" . hd)` is a direct call and
 * `("f" hd . callee)` a `funcall`/`apply` head whose callee expression is already rewritten.
 */
export function xaRstlRebuild(shape: unknown, args: unknown): unknown {
  if (al_equal(head(shape), "d")) {
    return cons(tail(shape), args);
  } else {
    return cons(head(tail(shape)), cons(tail(tail(shape)), args));
  }
}

/**
 * True when a rewritten `apply` tail is syntactically a proper list, so the lowering can skip the runtime
 * check: the shadow-proof `__xa_b_list` the packer emits, a literal `nil`, a `list` call naming the builtin
 * (no local binder and no module function or global called `list`, see `xa-rstl-mask-user-builtins`), and
 * a quoted proper list are the only shapes proven here.
 */
export function xaRstlTailProperP(e: unknown, rmap: unknown): unknown {
  if ((e === null)) {
    return true;
  } else if ((pairp(e) === null)) {
    return null;
  } else if ((xaProperListP(e) === null)) {
    return null;
  } else if ((symbolp(head(e)) === null)) {
    return null;
  } else {
    const hn = stringDowncase(al_str(head(e)));
    if (al_equal(hn, "__xa_b_list")) {
      return true;
    } else if (al_equal(hn, "quote")) {
      return (pairp(tail(e)) ? xaProperListP(nth(1n, e)) : null);
    } else if (al_equal(hn, "list")) {
      return al_bool((xaRstlGet("list", rmap) === null));
    } else {
      return null;
    }
  }
}

/**
 * Re-raises `apply`'s own diagnostic for a tail the guard has just proved is not a proper list. The packed
 * call shape has no runtime `apply` op left to raise it, so the runtime one is called on a tail that is
 * certain to fail, which words the error exactly as the evaluator does. `error` and `str` never run: they
 * only give this branch the diverging type the call's result type needs.
 */
export function xaRstlApplyRaise(): unknown {
  return [
    sym("__xa_b_error"),
    [sym("__xa_b_str"), [sym("__xa_b_apply"), sym("__xa_b_list"), sym("__xa_rest_apply_tail")]]
  ];
}

/** Wraps a lowered `apply` body in the proper-list guard, leaving a statically proven tail untouched. */
export function xaRstlApplyGuard(body: unknown, proper: unknown): unknown {
  if (al_truthy(proper)) {
    return body;
  } else {
    return [sym("if"), [sym("xa-std-proper-list-p"), sym("__xa_rest_apply_tail")], body, xaRstlApplyRaise()];
  }
}

/**
 * Rewrites `(apply f a1 ... an L)` when every fixed argument is supplied syntactically: the surplus
 * leading arguments are appended in front of `L` to form the packed rest list.
 */
export function xaRstlApplyWide(shape: unknown, lead: unknown, k: unknown, tail_2: unknown): unknown {
  const sp = xaRstlSplit(lead, k, null);
  const extra = tail(sp);
  const rst = ((extra === null) ? tail_2 : [sym("__xa_b_append"), xaRstlPack(extra), tail_2]);
  return xaRstlRebuild(shape, xaAppendFast(head(sp), [rst]));
}

/** Temporary name holding the i-th leading argument of a narrow `apply` rewrite. */
export function xaRstlTmpSym(i: unknown): unknown {
  return stringToSymbol(("__xa_rest_apply_a" + al_str(i)));
}

/**
 * Binds each leading `apply` argument to its own temporary, in source order, so hoisting the rest list
 * out in front of them cannot reorder their side effects.
 */
export function xaRstlApplyBnds(lead: unknown, i: unknown, acc: unknown): unknown {
  if ((pairp(lead) === null)) {
    return reverse(acc);
  } else {
    return xaRstlApplyBnds(tail(lead), (i + 1n), cons([xaRstlTmpSym(i), head(lead)], acc));
  }
}

/** The temporaries standing in for the leading `apply` arguments, in order. */
export function xaRstlApplyNames(lead: unknown, i: unknown, acc: unknown): unknown {
  if ((pairp(lead) === null)) {
    return reverse(acc);
  } else {
    return xaRstlApplyNames(tail(lead), (i + 1n), cons(xaRstlTmpSym(i), acc));
  }
}

/** Temporary symbol holding the i-th tail cursor (`__xa_rest_apply_tail` for 0, `__xa_rest_apply_t<i>` for i > 0). */
export function xaRstlTailSym(i: unknown): unknown {
  if ((i === 0n)) {
    return sym("__xa_rest_apply_tail");
  } else {
    return stringToSymbol(("__xa_rest_apply_t" + al_str(i)));
  }
}

/** Builds the fixed-argument extractions `(__xa_b_car t_0) ... (__xa_b_car t_{n-1})` from the narrowed tail cursors. */
export function xaRstlStepCars(i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaRstlStepCars((i + 1n), n, cons([sym("__xa_b_car"), xaRstlTailSym(i)], acc));
  }
}

/**
 * Diagnostic for an `apply` whose rest list is too short to cover the callee's fixed parameters, worded
 * exactly as the evaluator and the runtime's own arity errors word it, trailing newline included, so an
 * `xa-try` sees the same message in every mode. Using the constant count `got` avoids emitting a `len` call
 * on an un-narrowed non-list tail inside dead branches.
 */
export function xaRstlApplyErrN(shape: unknown, k: unknown, got: unknown): unknown {
  return [
    sym("__xa_b_error"),
    ("Arity mismatch: " + ((al_equal(head(shape), "d") ? al_str(tail(shape)) : "function") + (" expects at least " + (al_str(k) + ((al_equal(k, 1n) ? " argument, got " : " arguments, got ") + (al_str(got) + "\n"))))))
  ];
}

/**
 * Tail-recursively builds the nested `let` + `pairp` ladder from `i = need - 1` down to `0` so each cursor
 * variable is narrowed to `pair` before its `car`/`cdr` and short proper lists report exact constant count `nlead + i`.
 */
export function xaRstlApplyShortLoop(shape: unknown, k: unknown, nlead: unknown, i: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    const ti = xaRstlTailSym(i);
    const chk = [sym("if"), [sym("__xa_b_pairp"), ti], acc, xaRstlApplyErrN(shape, k, (nlead + i))];
    const step = ((i > 0n) ? [sym("let"), [[ti, [sym("__xa_b_cdr"), xaRstlTailSym((i - 1n))]]], chk] : chk);
    return xaRstlApplyShortLoop(shape, k, nlead, (i - 1n), step);
  }
}

/**
 * Rewrites `(apply f a1 ... an L)` when `L` still has to supply `need` fixed arguments: temporaries bind
 * the leading arguments and then `L`, the proper-list guard rejects a tail `apply` would reject, a nested
 * `pairp` ladder narrows each cursor and rejects a short list, and each cursor supplies one fixed argument
 * plus the final packed rest list.
 */
export function xaRstlApplyNarrow(shape: unknown, lead: unknown, need: unknown, tail_2: unknown, proper: unknown): unknown {
  const nlead = xaListLen(lead);
  const bnds = xaAppendFast(xaRstlApplyBnds(lead, 0n, null), [[sym("__xa_rest_apply_tail"), tail_2]]);
  const call = xaRstlRebuild(shape, xaAppendFast(
    xaRstlApplyNames(lead, 0n, null),
    xaAppendFast(xaRstlStepCars(0n, need, null), [[sym("__xa_b_cdr"), xaRstlTailSym((need - 1n))]])
  ));
  const short = xaRstlApplyShortLoop(shape, (nlead + need), nlead, (need - 1n), call);
  return [sym("let*"), bnds, xaRstlApplyGuard(short, proper)];
}

/**
 * Rewrites one `apply` argument list `(a1 ... an L)` against a variadic callee with `k` fixed parameters.
 * A tail that is not statically a proper list is bound to a temporary and checked once before it is
 * sliced or forwarded: the packed call shape replaces the runtime `apply` op, so without that check a
 * non-list or dotted tail would silently land in the rest slot instead of raising.
 */
export function xaRstlMkApply(shape: unknown, args: unknown, k: unknown, rmap: unknown): unknown {
  const n = (xaListLen(args) - 1n);
  const sp = xaRstlSplit(args, n, null);
  const lead = head(sp);
  const tl = head(tail(sp));
  const proper = xaRstlTailProperP(tl, rmap);
  if ((al_truthy(proper) &&
    pairp(tl) &&
    symbolp(head(tl)) &&
    (!(al_equal(stringDowncase(al_str(head(tl))), "quote"))) &&
    ((n + xaListLen(tail(tl))) >= k))) {
    return xaRstlMkCall(shape, xaAppendFast(lead, tail(tl)), k);
  } else if ((n < k)) {
    return xaRstlApplyNarrow(shape, lead, (k - n), tl, proper);
  } else if (al_truthy(proper)) {
    return xaRstlApplyWide(shape, lead, k, tl);
  } else {
    return [
      sym("let*"),
      xaAppendFast(xaRstlApplyBnds(lead, 0n, null), [[sym("__xa_rest_apply_tail"), tl]]),
      xaRstlApplyGuard(xaRstlApplyWide(shape, xaRstlApplyNames(lead, 0n, null), k, sym("__xa_rest_apply_tail")), null)
    ];
  }
}

/** Packs a direct or `funcall` variadic call site from its rewritten argument list. */
export function xaRstlMkCall(shape: unknown, args: unknown, k: unknown): unknown {
  const sp = xaRstlSplit(args, k, null);
  return xaRstlRebuild(shape, xaAppendFast(head(sp), [xaRstlPack(tail(sp))]));
}

/**
 * Raises the diagnostic for a `&rest` function or lambda value that leaves the statically packable call
 * positions. Its compiled signature is the packed `fixed + 1` one, so letting the reference escape would
 * call it against the un-packed source shape.
 */
export function xaRstlEscapeErr(): unknown {
  throw new Error(("Type error: a &rest function or lambda must be called directly, through funcall/apply, " + "or bound by let/let*; it cannot escape as a value"));
}

/** Rewrites a list of expressions, then hands the rebuilt list to the frame on top of the stack. */
export function xaRstlList(xs: unknown, rmap: unknown, kstk: unknown): unknown {
  if ((pairp(xs) === null)) {
    return xaRstlCont(null, kstk);
  } else {
    return xaRstlExpr(head(xs), rmap, cons([0n, null, tail(xs), rmap], kstk));
  }
}

/** Rewrites the callee of a `funcall`/`apply`, where a `&rest` lambda name or literal is a legal operand. */
export function xaRstlCallee(e: unknown, rmap: unknown, kstk: unknown): unknown {
  if (symbolp(e)) {
    return xaRstlCont(e, kstk);
  } else if ((xaRstlLamRidx(e) >= 0n)) {
    return xaRstlLambda(e, rmap, kstk);
  } else {
    return xaRstlExpr(e, rmap, kstk);
  }
}

/**
 * Rewrites a `(lambda params . body)` literal, dropping its `&rest` marker and masking its parameters.
 * The marker is validated here because stripping it runs before the typechecker sees the lambda. The
 * `-> RetType` and capability prefixes are spliced back untouched: a type expression is not an expression,
 * so walking it would pack or reject a type whose head happens to name a variadic function.
 */
export function xaRstlLambda(e: unknown, rmap: unknown, kstk: unknown): unknown {
  const ps = nth(1n, e);
  const ridx = xaRestMarkerIdx(ps, 0n);
  const _sh = ((ridx < 0n) ? true : xaChkRestTail(xaNthCdrSafe((ridx + 1n), ps)));
  const _ty = ((ridx < 0n) ? true : xaChkRestTailType(xaNthCdrSafe((ridx + 1n), ps)));
  const sig = xaSplitDefunSig(tail(tail(e)));
  const pre0 = [head(e), xaRstlStripParams(ps)];
  const pre1 = (al_truthy(head(sig)) ? xaAppendFast(pre0, [sym("->"), nth(1n, sig)]) : pre0);
  const pre = (al_truthy(nth(2n, sig)) ? xaAppendFast(pre1, [nth(3n, sig)]) : pre1);
  return xaRstlList(nth(4n, sig), xaRstlMaskBinders(ps, rmap), cons([1n, pre], kstk));
}

/** The `n`-th tail of a list, or `nil` when the list is shorter (used to reach a `&rest` tail). */
export function xaNthCdrSafe(n: unknown, xs: unknown): unknown {
  if ((n <= 0n)) {
    return xs;
  } else if (pairp(xs)) {
    return xaNthCdrSafe((n - 1n), tail(xs));
  } else {
    return null;
  }
}

/** Rewrites `let`/`let*` bindings left to right, threading `&rest` lambda bindings into the body scope. */
export function xaRstlLet(hd: unknown, bnds: unknown, body: unknown, rmapInit: unknown, rmapBody: unknown, star: unknown, kstk: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return xaRstlList(body, rmapBody, cons([1n, [hd, null]], kstk));
  } else {
    const b0 = head(bnds);
    return xaRstlInit(nth(1n, b0), rmapInit, cons(
      [2n, hd, null, tail(bnds), body, rmapInit, rmapBody, star, head(b0), xaRstlInitRidx(nth(1n, b0))],
      kstk
    ));
  }
}

/**
 * Unwraps the `__xa_uniq` tag the macro rewriter puts around a typed `let`/`let*` initializer, returning
 * the initializer it wraps or `nil` when the expression is not such a wrapper.
 */
export function xaRstlUniqInner(e: unknown): unknown {
  if ((pairp(e) &&
    al_truthy(xaProperListP(e)) &&
    symbolp(head(e)) &&
    al_equal(al_str(head(e)), "__xa_uniq") &&
    al_equal(xaListLen(e), 4n))) {
    return nth(2n, e);
  } else {
    return null;
  }
}

/**
 * Fixed-parameter count a `let`/`let*` initializer declares, seen through the `__xa_uniq` tag a typed
 * binder adds, or `-1` when the initializer is not a `&rest` lambda.
 */
export function xaRstlInitRidx(e: unknown): unknown {
  const k = xaRstlLamRidx(e);
  if ((k >= 0n)) {
    return k;
  } else {
    return xaRstlLamRidx(xaRstlUniqInner(e));
  }
}

/**
 * Rewrites a `let` binding initializer, where a `&rest` lambda literal is a legal right-hand side, both
 * bare and inside the `__xa_uniq` tag a typed binder wraps it in.
 */
export function xaRstlInit(e: unknown, rmap: unknown, kstk: unknown): unknown {
  const inner = xaRstlUniqInner(e);
  if ((xaRstlLamRidx(e) >= 0n)) {
    return xaRstlLambda(e, rmap, kstk);
  } else if ((xaRstlLamRidx(inner) >= 0n)) {
    return xaRstlLambda(inner, rmap, cons([9n, [head(e), nth(1n, e)], [nth(3n, e)]], kstk));
  } else {
    return xaRstlExpr(e, rmap, kstk);
  }
}

/**
 * Binds one `let`/`let*` variable in the body scope: a `&rest` lambda initializer records its fixed
 * count so its call sites pack, every other initializer only shadows the name.
 */
export function xaRstlBindVar(bvar: unknown, k: unknown, rmap: unknown): unknown {
  const nm = xaChkBinderName(bvar);
  if ((nm === null)) {
    return rmap;
  } else if ((k >= 0n)) {
    return xaSbPut(al_str(nm), cons(k, true), rmap);
  } else {
    return xaRstlMask(al_str(nm), rmap);
  }
}

/** Rewrites `case` clause bodies, keeping each clause's datum head intact. */
export function xaRstlCaseCls(pfx: unknown, done: unknown, todo: unknown, rmap: unknown, kstk: unknown): unknown {
  if ((pairp(todo) === null)) {
    return xaRstlCont(xaAppendFast(pfx, reverse(done)), kstk);
  } else {
    const cl = head(todo);
    if ((pairp(cl) === null)) {
      return xaRstlCaseCls(pfx, cons(cl, done), tail(todo), rmap, kstk);
    } else {
      return xaRstlList(tail(cl), rmap, cons([5n, pfx, done, tail(todo), rmap, head(cl)], kstk));
    }
  }
}

/** Rewrites `cond` clauses, where the test and every body form is an ordinary expression. */
export function xaRstlCondCls(pfx: unknown, done: unknown, todo: unknown, rmap: unknown, kstk: unknown): unknown {
  if ((pairp(todo) === null)) {
    return xaRstlCont(xaAppendFast(pfx, reverse(done)), kstk);
  } else {
    const cl = head(todo);
    if ((pairp(cl) === null)) {
      return xaRstlCondCls(pfx, cons(cl, done), tail(todo), rmap, kstk);
    } else {
      return xaRstlList(cl, rmap, cons([7n, pfx, done, tail(todo), rmap], kstk));
    }
  }
}

/** Fixed-parameter count of a `funcall`/`apply` callee expression, or `-1` when it is not variadic. */
export function xaRstlCalleeK(e: unknown, rmap: unknown): unknown {
  if (symbolp(e)) {
    return xaRstlK(xaRstlGet(al_str(e), rmap));
  } else if (pairp(e)) {
    return xaRstlLamRidx(e);
  } else {
    return -1n;
  }
}

/**
 * Call shape a rewritten variadic callee rebuilds into: a direct call for a module function named by a
 * symbol, otherwise a shadow-proof `funcall` on the closure value.
 */
export function xaRstlCalleeShape(orig: unknown, rewritten: unknown, rmap: unknown): unknown {
  const ent = (symbolp(orig) ? xaRstlGet(al_str(orig), rmap) : null);
  if ((symbolp(orig) && (!(ent === null)) && (tail(ent) === null))) {
    return cons("d", orig);
  } else {
    return cons("f", cons(sym("__xa_b_funcall"), rewritten));
  }
}

/**
 * Rejects a `&rest` function used as a `->>` pipeline step, where the threaded value would silently
 * become one more fixed argument instead of a packed rest element.
 */
export function xaRstlThreadChk(steps: unknown, rmap: unknown): unknown {
  if ((pairp(steps) === null)) {
    return true;
  } else {
    const s = head(steps);
    const nm = (symbolp(s) ? al_str(s) : ((pairp(s) && symbolp(head(s))) ? al_str(head(s)) : null));
    if (((!(nm === null)) && (xaRstlK(xaRstlGet(nm, rmap)) >= 0n))) {
      throw new Error(("Type error: &rest function " + (nm + " cannot be a ->> pipeline step")));
    } else {
      return xaRstlThreadChk(tail(steps), rmap);
    }
  }
}

/**
 * Rewrites one expression, packing every statically known variadic call site it contains. A `&rest`
 * lambda literal in head position is an immediate application, so it packs like a `funcall` instead of
 * being walked as an escaping operand.
 */
export function xaRstlExpr(e: unknown, rmap: unknown, kstk: unknown): unknown {
  if (symbolp(e)) {
    if ((xaRstlK(xaRstlGet(al_str(e), rmap)) >= 0n)) {
      return xaRstlEscapeErr();
    } else {
      return xaRstlCont(e, kstk);
    }
  } else if ((pairp(e) === null)) {
    return xaRstlCont(e, kstk);
  } else if ((xaProperListP(e) === null)) {
    return xaRstlCont(e, kstk);
  } else if ((xaRstlLamRidx(head(e)) >= 0n)) {
    return xaRstlCallee(head(e), rmap, cons([8n, tail(e), rmap, xaRstlLamRidx(head(e)), null, head(e)], kstk));
  } else if ((symbolp(head(e)) === null)) {
    return xaRstlList(e, rmap, kstk);
  } else {
    return xaRstlForm(head(e), al_str(head(e)), tail(e), rmap, kstk);
  }
}

/**
 * True when a name is bound by an enclosing binder or masked as a module definition, so a head spelled
 * `funcall` or `apply` names that value instead of the builtin.
 */
export function xaRstlShadowedP(nm: unknown, rmap: unknown): unknown {
  return al_bool((!(xaSbGet(nm, rmap) === null)));
}

/**
 * Dispatches one compound form: `quote` and `#(...)` literals are data and stay untouched, binding forms
 * rescope the rest map, an unshadowed `funcall`/`apply` resolves its callee first, and every other head
 * falls through to a plain argument rewrite. A shadowed `funcall`/`apply` (a local binder, or a module
 * function masked by `xa-rstl-mask-user-builtins`) names that value, not the builtin: the call is an
 * ordinary call whose operands are all ordinary arguments, so a `&rest` name among them escapes exactly
 * as it would into any other function.
 */
export function xaRstlForm(hd: unknown, hn: unknown, args: unknown, rmap: unknown, kstk: unknown): unknown {
  if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
    return xaRstlCont(cons(hd, args), kstk);
  } else if (al_equal(hn, "lambda")) {
    if ((xaRestMarkerIdx((pairp(args) ? head(args) : null), 0n) >= 0n)) {
      return xaRstlEscapeErr();
    } else {
      return xaRstlLambda(cons(hd, args), rmap, kstk);
    }
  } else if (((al_equal(hn, "let") || al_equal(hn, "let*")) && pairp(args))) {
    return xaRstlLet(hd, head(args), tail(args), rmap, rmap, al_equal(hn, "let*"), kstk);
  } else if (((al_equal(hn, "bind") || al_equal(hn, "mv-let")) && pairp(args) && pairp(tail(args)))) {
    return xaRstlExpr(nth(1n, args), rmap, cons([6n, hd, head(args), tail(tail(args)), rmap], kstk));
  } else if ((al_equal(hn, "case") && pairp(args))) {
    return xaRstlExpr(head(args), rmap, cons([4n, hd, tail(args), rmap], kstk));
  } else if (al_equal(hn, "cond")) {
    return xaRstlCondCls([hd], null, args, rmap, kstk);
  } else if (al_equal(hn, "->>")) {
    const _ok = xaRstlThreadChk((pairp(args) ? tail(args) : null), rmap);
    return xaRstlList(args, rmap, cons([1n, [hd]], kstk));
  } else if (((al_equal(hn, "funcall") || al_equal(hn, "apply")) &&
    pairp(args) &&
    (xaRstlShadowedP(hn, rmap) === null) &&
    (xaRstlCalleeK(head(args), rmap) >= 0n) &&
    (al_equal(hn, "funcall") || pairp(tail(args))))) {
    return xaRstlCallee(head(args), rmap, cons(
      [8n, tail(args), rmap, xaRstlCalleeK(head(args), rmap), al_equal(hn, "apply"), head(args)],
      kstk
    ));
  } else {
    const k = xaRstlK(xaRstlGet(hn, rmap));
    if ((k < 0n)) {
      return xaRstlList(args, rmap, cons([1n, [hd]], kstk));
    } else {
      return xaRstlList(args, rmap, cons([3n, cons("d", hd), k, null, rmap], kstk));
    }
  }
}

/** Continuation handler rebuilding each rewritten form and packing the variadic call sites. */
export function xaRstlCont(val: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((pairp(todo) === null)) {
        return xaRstlCont(reverse(ndone), rem);
      } else {
        return xaRstlExpr(head(todo), nth(3n, fr), cons([0n, ndone, tail(todo), nth(3n, fr)], rem));
      }
    } else if (al_equal(kind, 1n)) {
      return xaRstlCont(xaAppendFast(nth(1n, fr), val), rem);
    } else if (al_equal(kind, 2n)) {
      const hd = nth(1n, fr);
      const bvar = nth(8n, fr);
      const ndone = cons([bvar, val], nth(2n, fr));
      const btodo = nth(3n, fr);
      const body = nth(4n, fr);
      const star = nth(7n, fr);
      const nbodyMap = xaRstlBindVar(bvar, nth(9n, fr), nth(6n, fr));
      const ninitMap = (al_truthy(star) ? nbodyMap : nth(5n, fr));
      if ((pairp(btodo) === null)) {
        return xaRstlList(body, nbodyMap, cons([1n, [hd, reverse(ndone)]], rem));
      } else {
        return xaRstlInit(nth(1n, head(btodo)), ninitMap, cons(
          [
            2n,
            hd,
            ndone,
            tail(btodo),
            body,
            ninitMap,
            nbodyMap,
            star,
            head(head(btodo)),
            xaRstlInitRidx(nth(1n, head(btodo)))
          ],
          rem
        ));
      }
    } else if (al_equal(kind, 3n)) {
      return xaRstlCont((
        (nth(3n, fr) === null)
          ? xaRstlMkCall(nth(1n, fr), val, nth(2n, fr))
          : xaRstlMkApply(nth(1n, fr), val, nth(2n, fr), nth(4n, fr))
      ), rem);
    } else if (al_equal(kind, 4n)) {
      return xaRstlCaseCls([nth(1n, fr), val], null, nth(2n, fr), nth(3n, fr), rem);
    } else if (al_equal(kind, 5n)) {
      return xaRstlCaseCls(nth(1n, fr), cons(cons(nth(5n, fr), val), nth(2n, fr)), nth(3n, fr), nth(4n, fr), rem);
    } else if (al_equal(kind, 6n)) {
      return xaRstlList(nth(3n, fr), xaRstlMaskBinders(nth(2n, fr), nth(4n, fr)), cons([1n, [nth(1n, fr), nth(2n, fr), val]], rem));
    } else if (al_equal(kind, 7n)) {
      return xaRstlCondCls(nth(1n, fr), cons(val, nth(2n, fr)), nth(3n, fr), nth(4n, fr), rem);
    } else if (al_equal(kind, 8n)) {
      return xaRstlList(nth(1n, fr), nth(2n, fr), cons(
        [3n, xaRstlCalleeShape(nth(5n, fr), val, nth(2n, fr)), nth(3n, fr), nth(4n, fr), nth(2n, fr)],
        rem
      ));
    } else {
      return xaRstlCont(xaAppendFast(nth(1n, fr), cons(val, nth(2n, fr))), rem);
    }
  }
}

/** Rewrites one top-level expression or function body form list. */
export function xaRstlBody(body: unknown, rmap: unknown): unknown {
  return xaRstlList(body, rmap, null);
}

/**
 * Collects variadic functions as rest-map entries keyed by function name, reading the fixed-parameter
 * counts `xa-scan-record-rest` (own definitions) and `xa-xif-apply-sig-if` (imported sibling signatures)
 * stored under `" ?rest:<name>"`. A name already in `acc` that carries no entry is masked, so a local
 * non-variadic definition shadows a same-named imported variadic one instead of packing its call sites.
 */
export function xaRstlCollect(names: unknown, st0: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const fn = head(names);
    const rhit = xaSbGet((" ?rest:" + fn), st0);
    return xaRstlCollect(tail(names), st0, ((!(rhit === null)) ? xaSbPut(fn, cons(tail(rhit), null), acc) : ((xaRstlGet(fn, acc) === null) ? acc : xaRstlMask(fn, acc))));
  }
}

/**
 * Cheap structural pre-check for a `&rest` marker anywhere in code, so a module with no variadic function
 * and no `&rest` lambda skips the rewrite entirely. `quote` and `#(...)` data are skipped: a datum is never a
 * parameter list, and `quote` / `__xa_vec_lit` are rejected as binder names, so no parameter list starts
 * with them. A `quasiquote` template is not data (its unquoted operands are code), so `xa-rstl-has-rest-qq`
 * searches it whole. Atoms are tested in place by the spine walker below (the inline `eq` is
 * `xa-rest-marker-p`), so the scan allocates one stack cell per nested list rather than two per cons.
 */
export function xaRstlHasRestLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    if ((pairp(e) === null)) {
      if (al_eq(e, sym("&rest"))) {
        return true;
      } else {
        return xaRstlHasRestLoop(tail(stk));
      }
    } else if (al_truthy(xaRstlDatumFormP(e))) {
      return xaRstlHasRestLoop(tail(stk));
    } else if (al_eq(head(e), sym("quasiquote"))) {
      return xaRstlHasRestQq(tail(e), null, tail(stk));
    } else if ((al_eq(head(e), sym("case")) && pairp(tail(e)))) {
      return xaRstlHasRestCase(tail(tail(e)), cons(head(tail(e)), tail(stk)));
    } else {
      return xaRstlHasRestSpine(e, tail(stk));
    }
  }
}

/**
 * Searches an unexpanded `quasiquote` template for `xa-rstl-has-rest-loop`, then resumes its stack `stk`.
 * The pre-check of `xa-air-rest-apply-plp-p` runs before quasiquote expansion, and a `,`/`,@` operand is code
 * even inside a `quote` or `#(...)` sub-template (`` `#(,x) `` and `` `(quote ,x) `` both evaluate `x`), so
 * nothing in the template is skipped as a datum: every atom is tested, and nested lists and raw vectors wait on
 * the template's own worklist `qs`. A `&rest` symbol that is only template data is a harmless false positive.
 */
export function xaRstlHasRestQq(e: unknown, qs: unknown, stk: unknown): unknown {
  if (pairp(e)) {
    const a = head(e);
    if ((pairp(a) || vecp(a))) {
      return xaRstlHasRestQq(tail(e), cons(a, qs), stk);
    } else if (al_eq(a, sym("&rest"))) {
      return true;
    } else {
      return xaRstlHasRestQq(tail(e), qs, stk);
    }
  } else if (vecp(e)) {
    return xaRstlHasRestQq(xaQqVecToList(e, (al_len(e) - 1n), null), qs, stk);
  } else if (al_eq(e, sym("&rest"))) {
    return true;
  } else if (pairp(qs)) {
    return xaRstlHasRestQq(head(qs), tail(qs), stk);
  } else {
    return xaRstlHasRestLoop(stk);
  }
}

/**
 * Walks the clauses of a `case` form for `xa-rstl-has-rest-loop`, mirroring `xa-rstl-case-cls`: a clause head
 * is a datum, possibly the symbol `quote` (a clause written `'(...)` matches the symbol `quote`), so only that
 * head is skipped and every body form is pushed as code instead of the clause being skipped as a quoted list.
 */
export function xaRstlHasRestCase(cls: unknown, stk: unknown): unknown {
  if ((pairp(cls) === null)) {
    if (al_eq(cls, sym("&rest"))) {
      return true;
    } else {
      return xaRstlHasRestLoop(stk);
    }
  } else if (pairp(head(cls))) {
    return xaRstlHasRestCase(tail(cls), xaRstlPushForms(tail(head(cls)), stk));
  } else if (al_eq(head(cls), sym("&rest"))) {
    return true;
  } else {
    return xaRstlHasRestCase(tail(cls), stk);
  }
}

/** Pushes every form of a body list (and a dotted tail atom) onto the `xa-rstl-has-rest-loop` stack. */
export function xaRstlPushForms(xs: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    return xaRstlPushForms(tail(xs), cons(head(xs), stk));
  } else if ((xs === null)) {
    return stk;
  } else {
    return cons(xs, stk);
  }
}

/**
 * Walks one list spine for `xa-rstl-has-rest-loop`: an atom element or dotted tail is tested on the spot and
 * every nested list is pushed for the outer loop.
 */
export function xaRstlHasRestSpine(e: unknown, stk: unknown): unknown {
  if (pairp(e)) {
    const a = head(e);
    if (pairp(a)) {
      return xaRstlHasRestSpine(tail(e), cons(a, stk));
    } else if (al_eq(a, sym("&rest"))) {
      return true;
    } else {
      return xaRstlHasRestSpine(tail(e), stk);
    }
  } else if (al_eq(e, sym("&rest"))) {
    return true;
  } else {
    return xaRstlHasRestLoop(stk);
  }
}

/** True for a `(quote ...)` or `(__xa_vec_lit ...)` literal, whose contents are data rather than code. */
export function xaRstlDatumFormP(e: unknown): unknown {
  const h = head(e);
  return (al_eq(h, sym("quote")) || al_eq(h, sym("__xa_vec_lit")));
}

/** True when any function body or top-level form still contains a `&rest` lambda. */
export function xaRstlAnyLamRestP(names: unknown, funs: unknown, tops: unknown): unknown {
  if (al_truthy(xaRstlHasRestLoop(tops))) {
    return true;
  } else if ((names === null)) {
    return null;
  } else {
    const frec = xaSbGetVal(head(names), funs);
    if (((!(frec === null)) && al_truthy(xaRstlHasRestLoop(nth(3n, frec))))) {
      return true;
    } else {
      return xaRstlAnyLamRestP(tail(names), funs, tops);
    }
  }
}

/**
 * Lowers one function record: compiled parameters lose the `&rest` marker, the recorded arity becomes
 * `fixed + 1`, and the body's variadic call sites pack their extra arguments.
 */
export function xaRstlFnLoop(names: unknown, funs: unknown, rmap: unknown): unknown {
  if ((names === null)) {
    return funs;
  } else {
    const fn = head(names);
    const frec = xaSbGetVal(fn, funs);
    if ((frec === null)) {
      return xaRstlFnLoop(tail(names), funs, rmap);
    } else {
      const ps = xaRstlStripParams(nth(2n, frec));
      const nbody = xaRstlBody(nth(3n, frec), xaRstlMaskBinders(nth(2n, frec), rmap));
      const nrec = [nth(0n, frec), xaListLen(ps), ps, nbody];
      return xaRstlFnLoop(tail(names), xaSbPut(fn, nrec, funs), rmap);
    }
  }
}

/**
 * Masks one builtin name the module redefines as a function or global (a variadic user definition keeps its
 * own rest-map entry).
 */
export function xaRstlMaskUserName(nm: unknown, funs: unknown, globs: unknown, rmap: unknown): unknown {
  if (((al_truthy(xaSbHasP(nm, funs)) || al_truthy(xaSbHasP(nm, globs))) &&
    (xaRstlGet(nm, rmap) === null))) {
    return xaRstlMask(nm, rmap);
  } else {
    return rmap;
  }
}

/**
 * Rest map the rewrite runs with: a module function or global named `list`, `apply` or `funcall` shadows
 * the builtin, so the name is masked. `xa-rstl-tail-proper-p` then stops taking a `(list ...)` tail of
 * `apply` as a proven proper list, and a call through a user `apply`/`funcall` is an ordinary call.
 */
export function xaRstlMaskUserBuiltins(funs: unknown, globs: unknown, rmap: unknown): unknown {
  return xaRstlMaskUserName("funcall", funs, globs, xaRstlMaskUserName("apply", funs, globs, xaRstlMaskUserName("list", funs, globs, rmap)));
}

/**
 * Lowers every `&rest` function, lambda and call site of a scanned module to fixed arity, leaving the
 * module unchanged when it declares no variadic function, imports none, and contains no `&rest` lambda.
 * Imported variadic siblings (` ?rest_ext`, filled from their XIF1 stubs) are collected first so a
 * cross-unit call packs exactly like a same-file one; the module's own definitions override them. The
 * pass runs once per module: `" ?rest_lowered"` records that its variadic call sites are packed, so the
 * safety-net call in `xa-air-l-scan-cmod` never packs a second rest list around the first, and the soft
 * `" ?rest_none"` (which `xa-typ-st-has-only-ho-p` ignores, so no typing decision changes) records that the
 * scan found nothing, so that call does not rescan the module either.
 */
export function xaRstlLowerCmod(cmod: unknown): unknown {
  const tt = xaCmodTyptbl(cmod);
  const ft = ((tt === null) ? null : head(tt));
  const st0 = ((tt === null) ? null : head(tail(tt)));
  if ((al_truthy(xaSbHasP(" ?rest_lowered", st0)) || al_truthy(xaSbHasP(" ?rest_none", st0)))) {
    return cmod;
  } else {
    const names = xaCmodXcmfunord(cmod);
    const funs = xaCmodXcmfuns(cmod);
    const tops = xaCmodXcmtops(cmod);
    const rmap = (
      al_truthy(xaRestAnyP(st0))
        ? xaRstlCollect(names, st0, xaRstlCollect(xaSbGetVal(" ?rest_ext", st0), st0, null))
        : null
    );
    if (((!(rmap === null)) || al_truthy(xaRstlAnyLamRestP(names, funs, tops)))) {
      const rmap1 = xaRstlMaskUserBuiltins(funs, xaCmodXcmglobs(cmod), rmap);
      return xaCmodUpd(
        xaCmodSetTyptbl(cmod, [ft, xaSbPut(" ?rest_lowered", true, st0)]),
        _funs,
        xaRstlFnLoop(names, funs, rmap1),
        _tops,
        xaRstlBody(tops, rmap1)
      );
    } else if ((st0 === null)) {
      return cmod;
    } else {
      return xaCmodSetTyptbl(cmod, [ft, xaSbPut(" ?rest_none", true, st0)]);
    }
  }
}

/**
 * Splits a `(trait ...)` form's arguments for `xa-check-internal-loop`: validates the header, `:super` clauses
 * and body-less method headers with `xa-chk-decl-loop`, while pushing default `(def ...)` / `(defun ...)`
 * members onto `rem` as top-level forms so quoted literals (`'ok`) and expressions in their bodies are checked
 * as code rather than rejected as declaration binders.
 */
export function xaChkTraitArgs(args: unknown, rem: unknown): unknown {
  if ((pairp(args) === null)) {
    return rem;
  } else {
    const it = head(args);
    if ((pairp(it) &&
      symbolp(head(it)) &&
      al_truthy((() => {
        const h = stringDowncase(al_str(head(it)));
        return (al_equal(h, "def") || al_equal(h, "defun"));
      })()))) {
      return xaChkTraitArgs(tail(args), cons(cons(it, true), rem));
    } else {
      const _dok = xaChkDeclLoop([it]);
      return xaChkTraitArgs(tail(args), rem);
    }
  }
}

/** Counts the `!`-prefixed effect parameters of one declaration's type-parameter list. */
export function xaGtypEvNeff(tps: unknown, n: unknown): unknown {
  if ((pairp(tps) === null)) {
    return n;
  } else {
    return xaGtypEvNeff(tail(tps), (
      (stringp(head(tps)) && (al_len(head(tps)) > 1n) && (al_at(head(tps), 0n) === 33n))
        ? (n + 1n)
        : n
    ));
  }
}

/**
 * Total effect parameters across every variance declaration: each changing fixpoint pass demotes at least one of
 * them, so this count plus one bounds `xa-gtyp-ev-fix` without ever truncating a converging iteration.
 */
export function xaGtypEvNparams(decls: unknown, n: unknown): unknown {
  if ((decls === null)) {
    return n;
  } else {
    return xaGtypEvNparams(tail(decls), xaGtypEvNeff(nth(1n, head(decls)), n));
  }
}

/**
 * Folds one normalized operand base into the exactness class of an arithmetic or comparison call: `exact` while
 * every known operand is `i64`/`int`, `f64` while every one is `f64`, nil while none is known, and `bad` on a
 * `num` operand or an exact-with-float mix, both of which the runtime, `alien-verify` and Lean 4 reject.
 */
export function xaNumExactJoin(acc: unknown, t0: unknown): unknown {
  if (al_eq(acc, sym("bad"))) {
    return sym("bad");
  } else if (al_equal(t0, "num")) {
    return sym("bad");
  } else if (al_truthy(xaStrIn(t0, "i64", "i64b", "int"))) {
    if (((acc === null) || al_eq(acc, sym("exact")))) {
      return sym("exact");
    } else {
      return sym("bad");
    }
  } else if (al_equal(t0, "f64")) {
    if (((acc === null) || al_eq(acc, sym("f64")))) {
      return sym("f64");
    } else {
      return sym("bad");
    }
  } else {
    return acc;
  }
}

/** The one diagnostic both passes raise when an arithmetic or comparison call mixes exactness. */
export function xaNumExactErr(fname: unknown, hn: unknown): unknown {
  throw new Error(("Type error in " + (fname + (": operands of " + (hn + " must be all exact integers or all f64")))));
}

/**
 * Exactness class of a generic-pass builtin call's already-inferred argument types (a flow-refined rigid
 * parameter `("tp" a kind)` counts as its refined kind, so a `numberp`-refined `int` never mixes with `f64`).
 */
export function xaGtypNumFold(args: unknown, subst: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else {
    const t0 = xaGtypDeref(head(args), subst);
    return xaGtypNumFold(tail(args), subst, xaNumExactJoin(acc, al_or(xaGtypTpRefKind(t0), () => t0)));
  }
}

/**
 * Argument gate of the generic arithmetic and comparison builtins: the exactness rule, then the known-non-numeric
 * check (`=` keeps its gradual argument contract and is held only to exactness).
 */
export function xaGtypChkNumOps(hn: unknown, args: unknown, state: unknown, dyn: unknown): unknown {
  const _x = (
    al_eq(xaGtypNumFold(args, head(dyn), null), sym("bad"))
      ? xaNumExactErr(al_vec_ref(state, 0n), hn)
      : true
  );
  if (al_equal(hn, "=")) {
    return dyn;
  } else {
    return xaGtypChkNumArgs(hn, args, state, dyn);
  }
}

/** Exactness class of a Pass A builtin call's operands, read through the generic checker's base normalization. */
export function xaTypNumFold(args: unknown, env: unknown, state: unknown, acc: unknown): unknown {
  if ((pairp(args) === null)) {
    return acc;
  } else {
    return xaTypNumFold(tail(args), env, state, xaNumExactJoin(acc, xaGtypNormBase(xaTypInferVal(head(args), env, state))));
  }
}

/**
 * Expected argument type at position `idx` of a builtin call, gated by the all-operand exactness rule of the
 * arithmetic and comparison builtins: at position 0 a `num` operand or an exact-with-float mix is rejected
 * before any single position is checked, because the runtime traps on both.
 */
export function xaTypBiArgk(hn: unknown, argc: unknown, args: unknown, idx: unknown, env: unknown, state: unknown): unknown {
  const _x = (
    (al_equal(idx, 0n) &&
      al_truthy(xaStrIn(hn, "+", "-", "*", "/", "<", "<=", ">", ">=", "=")) &&
      al_eq(xaTypNumFold(args, env, state, null), sym("bad")))
      ? xaNumExactErr(head(state), hn)
      : true
  );
  return xaTypBuiltinArgType(hn, argc, idx);
}

/** Lowercase names of a symbol list, dropping every element that is not a symbol. */
export function xaTrLows(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else {
    return xaTrLows(tail(xs), (symbolp(head(xs)) ? cons(stringDowncase(al_str(head(xs))), acc) : acc));
  }
}

/**
 * Constraint slot of a blanket-impl coherence record: one `("<tparam>" "<trait>" ...)` entry per constrained type
 * parameter, the shape `xal-xif-impl-constraints-p` validates (an unconstrained parameter contributes none). The walk
 * stops at `:where`: a constraint there names its trait first, and the impl's transported templates carry it.
 */
export function xaTrBimplCons(xs: unknown, acc: unknown): unknown {
  if (((pairp(xs) === null) || al_truthy(xaTrefWhereKwP(head(xs))))) {
    return reverse(acc);
  } else {
    const e = ((pairp(head(xs)) && al_truthy(xaProperListP(head(xs)))) ? xaTrLows(head(xs), null) : null);
    return xaTrBimplCons(tail(xs), ((xaListLen(e) >= 2n) ? cons(e, acc) : acc));
  }
}

/**
 * Validates the optional constraint slot of a seeded `__xa_impl_meta` record, mirroring
 * `xal-xif-impl-constraints-p` in `tools/xa_xao_linker.aln` so both ends accept the same records.
 */
export function xaTrValidImplConsP(cs: unknown): unknown {
  if ((cs === null)) {
    return true;
  } else if ((pairp(cs) === null)) {
    return null;
  } else if ((pairp(head(cs)) &&
    al_truthy(xaProperListP(head(cs))) &&
    (xaListLen(head(cs)) >= 2n) &&
    al_truthy(xaTrValidSupersP(head(cs))))) {
    return xaTrValidImplConsP(tail(cs));
  } else {
    return null;
  }
}

