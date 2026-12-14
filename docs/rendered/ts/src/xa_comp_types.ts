// [Alien pure view (ts) | 189 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Builds a list of `n` `0` (`any`) gradual-type tags. */
export function xaTypMkZeros(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaTypMkZeros((n - 1n), cons(0n, acc));
  }
}

/** Returns the tail (result-producing) expression of a `progn`/`let`/clause body list. */
export function xaTypLastExpr(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xaTypLastExpr(tail(xs));
  }
}

/** Lattice join of two gradual types: ignores unreachable `"__err__"` branches and widens mismatches to `0` (`any`). */
export function xaTypJoin2(acc: unknown, val: unknown): unknown {
  if (al_equal(val, "__err__")) {
    return acc;
  } else if (al_equal(val, 0n)) {
    return 0n;
  } else if ((acc === null)) {
    return val;
  } else if (al_equal(acc, val)) {
    return acc;
  } else if (((al_equal(acc, 1n) && al_equal(val, "i64b")) || (al_equal(acc, "i64b") && al_equal(val, 1n)))) {
    return 1n;
  } else if (((al_equal(acc, "i64b") && al_equal(val, "int")) ||
    (al_equal(acc, "int") && al_equal(val, "i64b")))) {
    return "int";
  } else {
    return 0n;
  }
}

/** Tests whether a mono-pass descriptor is one of the numeric scalars (`1` is `i64`, `"i64b"` is signed 64-bit literal). */
export function xaTypNumBaseMonoP(d: unknown): unknown {
  return (
    al_equal(d, 1n) ||
    (al_equal(d, "i64b") || (al_equal(d, "int") || (al_equal(d, "num") || al_equal(d, "f64"))))
  );
}

/**
 * Mono-pass result type of a 2-argument `+`/`-`/`*`/`/`: keeps the legacy `f64 x f64 -> f64` and
 * `otherwise gradual` rules untouched, and adds the exact lattice once an `int` or `num` operand appears
 * (`i64 x int -> int`, `int x f64 -> num`, `num x anything-numeric -> num`), so an inexact result never
 * reaches an `i64`, `int` or `f64` slot unchecked.
 */
export function xaTypNumResMono(a: unknown, b: unknown): unknown {
  if ((al_equal(a, "f64") && al_equal(b, "f64"))) {
    return "f64";
  } else if (((al_truthy(xaTypNumBaseMonoP(a)) ? xaTypNumBaseMonoP(b) : null) === null)) {
    return 0n;
  } else if (((xaStrIn(a, "int", "num") === null) && (xaStrIn(b, "int", "num") === null))) {
    return 0n;
  } else if (((al_equal(a, 1n) || al_equal(a, "i64b") || al_equal(a, "int")) &&
    (al_equal(b, 1n) || al_equal(b, "i64b") || al_equal(b, "int")))) {
    return "int";
  } else {
    return "num";
  }
}

/**
 * Mono descriptor of an integer literal in Pass A: a 61-bit fixnum is `i64` (`1`); a BigInt inside the signed
 * 64-bit range stays gradual (`0`) in Pass A so Pass B (`xa-gtyp-int-lit-type` -> `"i64b"`) enforces flow-sensitive
 * `(? i64)` narrowing, strict-mode non-numeric rejections, and nominal newtype isolation; anything wider is `int`.
 */
export function xaTypIntLitType(x: unknown): unknown {
  if (al_truthy(xaFixnumFits(x))) {
    return 1n;
  } else if (((x >= -9223372036854775808n) && (x <= 9223372036854775807n))) {
    return 0n;
  } else {
    return "int";
  }
}

/**
 * Mono-pass type of a `quote` literal: `nil`/`t`/`f64`/number/string/symbol/vec map to their scalar type, a pair
 * literal is `"pair"` (or `"vec"` when it is a `__xa_vec_lit` wrapper), and anything unexpected stays gradual (`0`).
 */
export function xaTypQuoteType(qv: unknown): unknown {
  if ((qv === null)) {
    return 0n;
  } else if (al_eq(qv, true)) {
    return "bool";
  } else if (f64p(qv)) {
    return "f64";
  } else if (numberp(qv)) {
    return xaTypIntLitType(qv);
  } else if (stringp(qv)) {
    return "str";
  } else if (symbolp(qv)) {
    return xaSymMk(al_str(qv));
  } else if (pairp(qv)) {
    if ((symbolp(head(qv)) && al_equal(al_str(head(qv)), "__xa_vec_lit"))) {
      return "vec";
    } else {
      return "pair";
    }
  } else if (vecp(qv)) {
    return "vec";
  } else {
    return 0n;
  }
}

/** Queues short-circuit operands that must have the selected truth value. */
export function xaTypF64PushTests(tests: unknown, truth: unknown, stk: unknown): unknown {
  if (pairp(tests)) {
    return xaTypF64PushTests(tail(tests), truth, cons(cons(head(tests), truth), stk));
  } else {
    return stk;
  }
}

/**
 * Names the scalar type a 1-argument numeric predicate proves about its argument, or `nil` for every other
 * builtin: `f64p` proves `f64`, `integerp` proves the exact `int`, and `fixnump` proves the 61-bit `i64`.
 */
export function xaTypScalarPredTarget(name: unknown): unknown {
  if (al_equal(name, "f64p")) {
    return "f64";
  } else if (al_equal(name, "integerp")) {
    return "int";
  } else if (al_equal(name, "fixnump")) {
    return "i64";
  } else {
    return null;
  }
}

/** Collects `(local . proved-scalar-type)` facts from unshadowed `f64p` / `integerp` / `fixnump` calls along a test path. */
export function xaTypF64TestVars(stk: unknown, env: unknown, funs: unknown, mset: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const test = head(head(stk));
    const truth = tail(head(stk));
    const rem = tail(stk);
    if ((pairp(test) && symbolp(head(test)))) {
      const hn = al_str(head(test));
      const c0 = ((al_len(hn) > 0n) ? al_at(hn, 0n) : 0n);
      const args = tail(test);
      if (((al_truthy(truth) && (c0 === 97n) && al_equal(hn, "and")) ||
        ((truth === null) && (c0 === 111n) && al_equal(hn, "or")))) {
        return xaTypF64TestVars(xaTypF64PushTests(args, truth, rem), env, funs, mset, acc);
      } else if ((((c0 === 101n) || (c0 === 95n)) &&
        pairp(args) &&
        pairp(tail(args)) &&
        (tail(tail(args)) === null))) {
        const eqf = xaSymMonoEqFact(hn, args, env, funs, mset, truth);
        return xaTypF64TestVars(rem, env, funs, mset, ((eqf === null) ? acc : cons(eqf, acc)));
      } else if ((pairp(args) &&
        (tail(args) === null) &&
        ((c0 === 110n) || (c0 === 102n) || (c0 === 105n) || (c0 === 95n)))) {
        const isAl = ((c0 === 95n) ? xaBiAliasP(hn) : null);
        const name = (al_truthy(isAl) ? xaBiName(hn) : hn);
        const isnot = al_equal(name, "not");
        const tgt = (symbolp(head(args)) ? xaTypScalarPredFact(name, truth) : null);
        if ((!(al_truthy(isnot) || al_truthy(tgt)))) {
          return xaTypF64TestVars(rem, env, funs, mset, acc);
        } else if (((!al_truthy(isAl)) && (al_truthy(xaSbHasP(hn, env)) || al_truthy(xaSbHasP(hn, funs))))) {
          return xaTypF64TestVars(rem, env, funs, mset, acc);
        } else if (al_truthy(isnot)) {
          return xaTypF64TestVars(cons(cons(head(args), al_bool((truth === null))), rem), env, funs, mset, acc);
        } else {
          const vn = al_str(head(args));
          return xaTypF64TestVars(rem, env, funs, mset, (
            (al_truthy(xaSbHasP(vn, env)) && (xaSbHasP(vn, mset) === null))
              ? cons(cons(vn, tgt), acc)
              : acc
          ));
        }
      } else {
        return xaTypF64TestVars(rem, env, funs, mset, acc);
      }
    } else {
      return xaTypF64TestVars(rem, env, funs, mset, acc);
    }
  }
}

/**
 * Refined mono descriptor a local of current type `tp` takes once a scalar predicate proving `tgt` holds,
 * or `'dead` when no value of `tp` can satisfy the predicate (making the branch unreachable). `fixnump` and
 * `integerp` accept every exact-integer, `num` or gradual type, nullable or not, keeping `i64` (also from `opt:i64`).
 * A compound `(or ...)` / `(opt ...)` descriptor is refined, never killed: `(or int str)` under `integerp`
 * narrows to its integer member exactly as `(or f64 str)` under `f64p` narrows to `f64`. A newtype is read through
 * its erased base (`xa-typ-pred-refine-nt`).
 */
export function xaTypPredRefineOne(tp: unknown, tgt: unknown): unknown {
  if ((al_truthy(xaSymLitP(tgt)) || (pairp(tgt) && al_eq(head(tgt), sym("sym-not"))))) {
    return xaSymMonoRefine(tp, tgt);
  } else if (al_truthy(xaNtCodeP(tp))) {
    return xaTypPredRefineNt(tp, tgt);
  } else if ((al_truthy(xaTypIsOptP(tp)) && al_truthy(xaNtCodeP(xaTypOptInner(tp))))) {
    return xaTypPredRefineNt(xaTypOptInner(tp), tgt);
  } else if (al_equal(tgt, "f64")) {
    if ((al_equal(tp, 1n) ||
      (stringp(tp) &&
        (!(al_truthy(xaStrIn(tp, "f64", "opt:f64", "float", "any", "__err__", "num", "opt:num"))))))) {
      return sym("dead");
    } else {
      return "f64";
    }
  } else if (al_equal(tgt, "int")) {
    if ((al_equal(tp, 1n) || al_equal(tp, "opt:i64"))) {
      return 1n;
    } else if (((tp === null) || al_equal(tp, 0n))) {
      return "int";
    } else if ((stringp(tp) === null)) {
      return "int";
    } else if (al_truthy(xaStrIn(tp, "int", "num", "opt:int", "opt:num", "any", "__err__"))) {
      return "int";
    } else {
      return sym("dead");
    }
  } else {
    if ((al_equal(tp, 1n) || al_equal(tp, "opt:i64"))) {
      return 1n;
    } else if (((tp === null) || al_equal(tp, 0n))) {
      return 1n;
    } else if ((stringp(tp) === null)) {
      return 1n;
    } else if (al_truthy(xaStrIn(tp, "int", "num", "opt:int", "opt:num", "any", "__err__"))) {
      return 1n;
    } else {
      return sym("dead");
    }
  }
}

/**
 * Refined mono descriptor of a newtype local (nominal code `c`, a nullable one without its `opt:`) once a scalar
 * predicate proving `tgt` holds: the newtype is erased to its base, so `(fixnump uid)` holds for every `UserId`. It
 * stays itself (never the bare scalar, which would drop its identity) when its representation class
 * (`xa-nt-code-cls`: `f` for `f64`, `i` for `i64`, `o` for any other base) may pass the test, and the path is dead
 * only when the class cannot.
 */
export function xaTypPredRefineNt(c: unknown, tgt: unknown): unknown {
  const cls = xaNtCodeCls(c);
  if (al_equal(cls, "o")) {
    return c;
  } else if (al_equal(tgt, "f64")) {
    if (al_equal(cls, "f")) {
      return c;
    } else {
      return sym("dead");
    }
  } else {
    if (al_equal(cls, "i")) {
      return c;
    } else {
      return sym("dead");
    }
  }
}

/**
 * Refines immutable locals through `(local . proved-type)` facts and returns nil when one of them makes the
 * path unreachable.
 */
export function xaTypF64Refine(vars: unknown, env: unknown): unknown {
  if ((vars === null)) {
    return cons(true, env);
  } else {
    const vn = head(head(vars));
    const tgt = tail(head(vars));
    const nt = xaTypPredRefineFact(xaSbGetVal(vn, env), tgt);
    if (al_eq(nt, sym("dead"))) {
      return null;
    } else {
      return xaTypF64Refine(tail(vars), xaAvlPut(vn, nt, env));
    }
  }
}

/** Extracts `(vnm . struct-name)` from a `match`-generated boxed or raw struct predicate expression, or `nil`. */
export function xaStructMatchTestPair(test: unknown): unknown {
  if ((pairp(test) &&
    symbolp(head(test)) &&
    (al_equal(al_str(head(test)), "__xa_raw_f64_struct_p") ||
      al_equal(al_str(head(test)), "__xa_raw_i64_struct_p")) &&
    al_equal(xaListLen(tail(test)), 3n) &&
    symbolp(nth(1n, test)))) {
    const qtag = nth(3n, test);
    if ((pairp(qtag) &&
      al_equal(head(qtag), sym("quote")) &&
      pairp(tail(qtag)) &&
      symbolp(nth(1n, qtag)))) {
      const qs = al_str(nth(1n, qtag));
      if (((al_len(qs) >= 10n) && al_equal(al_sub(qs, 0n, 9n), "__struct_"))) {
        return cons(al_str(nth(1n, test)), al_sub(qs, 9n, al_len(qs)));
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if ((pairp(test) &&
    symbolp(head(test)) &&
    al_equal(al_str(head(test)), "and") &&
    al_equal(xaListLen(tail(test)), 2n))) {
    const p1 = nth(1n, test);
    const p2 = nth(2n, test);
    if ((pairp(p1) &&
      symbolp(head(p1)) &&
      (al_equal(al_str(head(p1)), "__xa_plain_vec_p") || al_equal(al_str(head(p1)), "__xa_b_vecp")) &&
      al_equal(xaListLen(tail(p1)), 1n) &&
      symbolp(nth(1n, p1)) &&
      pairp(p2) &&
      symbolp(head(p2)) &&
      al_equal(al_str(head(p2)), "and") &&
      al_equal(xaListLen(tail(p2)), 2n))) {
      const p2b = nth(2n, p2);
      if ((pairp(p2b) &&
        symbolp(head(p2b)) &&
        al_equal(al_str(head(p2b)), "__xa_b_eq") &&
        al_equal(xaListLen(tail(p2b)), 2n))) {
        const qtag = nth(2n, p2b);
        if ((pairp(qtag) &&
          al_equal(head(qtag), sym("quote")) &&
          pairp(tail(qtag)) &&
          symbolp(nth(1n, qtag)))) {
          const qs = al_str(nth(1n, qtag));
          if (((al_len(qs) >= 10n) && al_equal(al_sub(qs, 0n, 9n), "__struct_"))) {
            return cons(al_str(nth(1n, p1)), al_sub(qs, 9n, al_len(qs)));
          } else {
            return null;
          }
        } else {
          return null;
        }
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

/** Tests whether a `match`-generated struct predicate is statically guaranteed true in mono env `env`. */
export function xaTypStructMatchAlwaysTrueP(test: unknown, env: unknown, state: unknown): unknown {
  const pr = xaStructMatchTestPair(test);
  if ((pr === null)) {
    return null;
  } else {
    const vnm = head(pr);
    const sn = tail(pr);
    const hit = (al_truthy(xaSbHasP(vnm, nth(3n, state))) ? null : xaAvlGet(vnm, env));
    return (al_bool((!(hit === null))) && al_equal(tail(hit), ("struct:" + sn)));
  }
}

/** Applies float facts to the selected branch of a test, pruning unreachable `else` branches of `match` struct checks. */
export function xaTypF64TestEnv(test: unknown, truth: unknown, env: unknown, state: unknown): unknown {
  if (((truth === null) && al_truthy(xaTypStructMatchAlwaysTrueP(test, env, state)))) {
    return null;
  } else {
    return xaTypF64Refine(xaTypF64TestVars([cons(test, truth)], env, nth(5n, state), nth(3n, state), null), env);
  }
}

/** Looks up a variable's gradual type in the local type environment, defaulting to `0` (`any`). */
export function xaTypEnvGet(nm: unknown, env: unknown): unknown {
  const hit = xaAvlGet(nm, env);
  if ((hit === null)) {
    return 0n;
  } else {
    return tail(hit);
  }
}

/** Binds formal parameters to their declared gradual types in the local type environment (shadowing extras to `0`). */
export function xaTypEnvBindParams(params: unknown, ptypes: unknown, env: unknown): unknown {
  if ((params === null)) {
    return env;
  } else if ((ptypes === null)) {
    return xaTypEnvShadow(params, env);
  } else {
    return xaTypEnvBindParams(tail(params), tail(ptypes), xaAvlPut(al_str(head(params)), head(ptypes), env));
  }
}

/**
 * Refines dynamic locals through held-`f64p` facts as `xa-gtyp-f64p-kind` classifies them, returning nil only when
 * one makes the path unreachable; every other numeric fact is left to `xa-gtyp-narrow-pred-num`.
 */
export function xaGtypF64Refine(vars: unknown, env: unknown, subst: unknown): unknown {
  if ((vars === null)) {
    return cons(true, env);
  } else {
    const vn = head(head(vars));
    const k = (
      al_equal(tail(head(vars)), "f64")
        ? xaGtypF64pKind(xaSbGetVal(vn, head(env)), subst)
        : sym("keep")
    );
    if (al_eq(k, sym("dead"))) {
      return null;
    } else if (al_eq(k, sym("f64"))) {
      return xaGtypF64Refine(tail(vars), xaGtypEnvPut(vn, "f64", env), subst);
    } else {
      return xaGtypF64Refine(tail(vars), env, subst);
    }
  }
}

/** Tests whether a `match`-generated boxed or raw struct predicate is statically guaranteed true because `v` already holds non-nullable `struct:<name>`. */
export function xaGtypStructMatchAlwaysTrueP(test: unknown, env: unknown, state: unknown, subst: unknown): unknown {
  const pr = xaStructMatchTestPair(test);
  if ((pr === null)) {
    return null;
  } else {
    const vnm = head(pr);
    const sn = tail(pr);
    const hit = (al_truthy(xaSbHasP(vnm, al_vec_ref(state, 4n))) ? null : xaAvlGet(vnm, head(env)));
    const cur = ((hit === null) ? null : xaGtypDeref(tail(hit), subst));
    return (
      al_equal(cur, ("struct:" + sn)) ||
      (pairp(cur) && (al_equal(head(cur), "g") && al_equal(nth(1n, cur), sn)))
    );
  }
}

/**
 * Applies float facts after resolving any substitutions already established by the test, and prunes
 * unreachable `else` branches of `match`-generated struct checks when the scrutinee already has that struct type.
 */
export function xaGtypF64TestEnv(test: unknown, truth: unknown, env: unknown, state: unknown, subst: unknown): unknown {
  if (((truth === null) && al_truthy(xaGtypStructMatchAlwaysTrueP(test, env, state, subst)))) {
    return null;
  } else {
    return xaGtypF64Refine(xaTypF64TestVars([cons(test, truth)], head(env), al_vec_ref(state, 1n), al_vec_ref(state, 4n), null), env, subst);
  }
}

/** Shadows a list of newly bound variable names (bare or typed pairs) to `0` (`any`) in the gradual type environment. */
export function xaTypEnvShadow(syms: unknown, env: unknown): unknown {
  if ((syms === null)) {
    return env;
  } else {
    const nm = xaChkBinderName(head(syms));
    return xaTypEnvShadow(tail(syms), ((nm === null) ? env : xaAvlPut(al_str(nm), 0n, env)));
  }
}

/** Explicit-stack scan collecting `__xa_setq`-mutated variable names so the type inferencer widens them to `0` (`any`). */
export function xaTypScanMsetLoop(stk: unknown, mset: unknown): unknown {
  if ((stk === null)) {
    return mset;
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if ((pairp(expr) === null)) {
      return xaTypScanMsetLoop(rem, mset);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaTypScanMsetLoop(xaRevPrepend(expr, rem), mset);
      } else {
        const hn = al_str(hd);
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaTypScanMsetLoop(rem, mset);
        } else if (al_equal(hn, "__xa_setq")) {
          const nmset = ((pairp(args) && symbolp(head(args))) ? xaAvlPut(al_str(head(args)), true, mset) : mset);
          return xaTypScanMsetLoop((pairp(tail(args)) ? cons(nth(1n, args), rem) : rem), nmset);
        } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
          return xaTypScanMsetLoop(xaRevPrepend(tail(args), xaPushMcRhss(head(args), rem)), mset);
        } else if (al_equal(hn, "mv-let")) {
          return xaTypScanMsetLoop(xaRevPrepend(tail(args), rem), mset);
        } else if (al_equal(hn, "lambda")) {
          return xaTypScanMsetLoop(xaRevPrepend(nth(4n, xaParseLambdaHdr(args)), rem), mset);
        } else if (al_equal(hn, "case")) {
          return xaTypScanMsetLoop(cons(head(args), xaRefScanPushCase(tail(args), rem)), mset);
        } else if (al_equal(hn, "cond")) {
          return xaTypScanMsetLoop(xaLeafCondPush(args, rem), mset);
        } else {
          return xaTypScanMsetLoop(xaRevPrepend(args, rem), mset);
        }
      }
    }
  }
}

/**
 * Recognizes a `cond` catch-all that codegen also treats as unconditional: `t` unless a local `t` is in scope, or
 * `else`/`otherwise` unless bound as a local or a module function (the `xa-air-l-kw-free-p` rule).
 */
export function xaTypCondCatchAllP(test: unknown, lex: unknown, funs: unknown): unknown {
  if (((test === null) || (symbolp(test) === null))) {
    return null;
  } else if (al_equal(test, true)) {
    return al_bool((xaAvlGet("t", lex) === null));
  } else {
    const nm = al_str(test);
    return (
      (al_equal(nm, "else") || al_equal(nm, "otherwise")) &&
      (al_bool((xaAvlGet(nm, lex) === null)) && al_bool((xaSbHasP(nm, funs) === null)))
    );
  }
}

/**
 * Tests whether a mono gradual type never holds `nil` at runtime (fixnum, `f64`, string, symbol, slice, pid, packed
 * vector, `vec`, `pvec`, `map`, `pair`, function, future, tuple or struct/ADT); `any`, `bool`, `list` and `opt:*` may.
 */
export function xaTypNeverNilP(tp: unknown): unknown {
  if (al_equal(tp, 1n)) {
    return true;
  } else if (al_truthy(xaNormOrDescP(tp))) {
    return xaTypNeverNilAllP(tail(tp));
  } else if ((stringp(tp) === null)) {
    return null;
  } else if ((al_truthy(xaTypIsStructP(tp)) ||
    al_truthy(xaTypIsTupP(tp)) ||
    al_truthy(xaTypIsVecnP(tp)) ||
    al_truthy(xaSymLitP(tp)))) {
    return true;
  } else {
    return xaStrIn(
      tp,
      "f64",
      "str",
      "sym",
      "slice",
      "strbuf",
      "ext-bytes",
      "mut-bytes",
      "pid",
      "vec",
      "pvec",
      "map",
      "pair",
      "fn",
      "future",
      "i64-vec",
      "f64-vec",
      "f32-vec",
      "i32-vec",
      "u8-vec"
    );
  }
}

/** Tests whether every member of a closed-union descriptor never holds `nil` at runtime. */
export function xaTypNeverNilAllP(ms: unknown): unknown {
  if ((ms === null)) {
    return true;
  } else if (al_truthy(xaTypNeverNilP(head(ms)))) {
    return xaTypNeverNilAllP(tail(ms));
  } else {
    return null;
  }
}

/**
 * Recognizes a `cond` test naming an unmutated local whose mono type never holds `nil`, so the clause always runs;
 * with `defer` (checking only) an `opt:*` local also qualifies under `?has_gen`, as `xa-gtyp-check-mod` then checks
 * its flow-narrowed fallthrough precisely.
 */
export function xaTypCondLocalNeverNilP(test: unknown, env: unknown, state: unknown, defer: unknown): unknown {
  if (((test === null) || (symbolp(test) === null))) {
    return null;
  } else {
    const nm = al_str(test);
    const hit = xaAvlGet(nm, env);
    const stypes = nth(2n, state);
    return (
      (!(hit === null))
        ? (
          (xaSbHasP(nm, nth(3n, state)) === null)
            ? al_or(
              xaTypNeverNilP(tail(hit)),
              () => (
                al_truthy(defer)
                  ? (
                    al_truthy(xaTypIsOptP(tail(hit)))
                      ? ((!(stypes === null)) ? xaSbHasP(" ?has_gen", stypes) : null)
                      : null
                  )
                  : null
              )
            )
            : null
        )
        : null
    );
  }
}

/**
 * Collects reachable `cond` arm tails when no path can fall through the last clause: a catch-all ends the scan, while
 * a never-`nil` local test (`exh`) closes the fallthrough and later arms still join.
 */
export function xaTypCondExprs(cls: unknown, env: unknown, state: unknown, acc: unknown, exh: unknown): unknown {
  if ((cls === null)) {
    if (al_truthy(exh)) {
      return reverse(acc);
    } else {
      return null;
    }
  } else {
    const cl = head(cls);
    if (((pairp(cl) === null) || (pairp(tail(cl)) === null))) {
      return null;
    } else {
      const test = head(cl);
      const branch = xaTypF64TestEnv(test, true, env, state);
      const next = xaTypF64TestEnv(test, null, env, state);
      const nacc = (al_truthy(branch) ? cons(cons(xaTypLastExpr(tail(cl)), tail(branch)), acc) : acc);
      if (((next === null) || al_truthy(xaTypCondCatchAllP(test, env, nth(5n, state))))) {
        return reverse(nacc);
      } else {
        return xaTypCondExprs(tail(cls), tail(next), state, nacc, (al_truthy(exh) ? exh : xaTypCondLocalNeverNilP(test, env, state, null)));
      }
    }
  }
}

/** Extracts tail expressions of all `case` branches when an `else`/`t` default arm is present. */
export function xaTypCaseExprs(cls: unknown, hasdef: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    if (al_truthy(hasdef)) {
      return reverse(acc);
    } else {
      return null;
    }
  } else {
    const cl = head(cls);
    if (((pairp(cl) === null) || (pairp(tail(cl)) === null))) {
      return null;
    } else {
      const isdef = (al_truthy(hasdef) ? hasdef : xaCaseIsDefHeadP(head(cl)));
      return xaTypCaseExprs(tail(cls), isdef, cons(xaTypLastExpr(tail(cl)), acc));
    }
  }
}

/** Looks up a struct's 1-based field type directly in the `stypes` table, defaulting to `0`. */
export function xaTypStField(sname: unknown, idx: unknown, stypes: unknown): unknown {
  if ((stypes === null)) {
    return 0n;
  } else {
    const rec = xaSbGetVal(sname, stypes);
    if ((rec === null)) {
      return 0n;
    } else if (((idx < 1n) || (idx > head(rec)))) {
      return 0n;
    } else {
      return nth((idx - 1n), tail(rec));
    }
  }
}

/**
 * Checks whether `(quote __struct_<name>)` names a declared struct matching `hn`'s layout (`vec` vs raw f64/i64),
 * returning `(list st ftypes)` or `nil`.
 */
export function xaTypVecStructSpec(hn: unknown, args: unknown, stypes: unknown): unknown {
  if ((pairp(args) &&
    pairp(head(args)) &&
    symbolp(head(head(args))) &&
    al_equal(al_str(head(head(args))), "quote") &&
    pairp(tail(head(args))) &&
    (tail(tail(head(args))) === null) &&
    symbolp(nth(1n, head(args))))) {
    const qs = stringDowncase(al_str(nth(1n, head(args))));
    if (al_equal(qs, "__pvec")) {
      if ((al_equal(hn, "vec") && al_equal(xaListLen(args), 5n))) {
        return ["pvec", [0n, 0n, 0n, 0n]];
      } else {
        return null;
      }
    } else if (((al_len(qs) >= 10n) && al_equal(al_sub(qs, 0n, 9n), "__struct_"))) {
      const st = ("struct:" + al_sub(qs, 9n, al_len(qs)));
      const rec = xaSbGetVal(st, stypes);
      if (((!(rec === null)) && (head(rec) >= 0n) && al_equal(xaListLen(tail(args)), head(rec)))) {
        const ftypes = tail(rec);
        const isgen = xaTypStypesGenericP(st, stypes);
        const israwf64 = ((isgen === null) ? xaTypAllF64FieldsP(ftypes) : null);
        const israwi64 = ((israwf64 === null) ? ((isgen === null) ? xaTypAllI64FieldsP(ftypes) : null) : null);
        const repok = (al_equal(hn, "vec") ? (al_bool((israwf64 === null)) && al_bool((israwi64 === null))) : (al_equal(hn, "__xa_raw_f64_struct") ? israwf64 : israwi64));
        if (al_truthy(repok)) {
          return [st, ftypes];
        } else {
          return null;
        }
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

/** Checks whether `(vec <tagk> ...)` names a declared ADT variant with matching arity, returning `(list dstr ftypes)` or `nil`. */
export function xaTypVecAdtSpec(hn: unknown, args: unknown, stypes: unknown): unknown {
  if ((al_equal(hn, "vec") && pairp(args) && numberp(head(args)))) {
    const tagk = head(args);
    const dstr = xaSbGetVal(("datatag:" + al_str(tagk)), stypes);
    if ((dstr === null)) {
      return null;
    } else {
      const tname = al_sub(dstr, 7n, al_len(dstr));
      const dhit = xaSbGetVal(("data:" + tname), stypes);
      if ((dhit === null)) {
        return null;
      } else {
        const base = head(dhit);
        const vmeta = nth(1n, dhit);
        const idx = (tagk - base);
        if (((idx >= 0n) && (idx < xaListLen(vmeta)))) {
          const ftypes = nth(3n, nth(idx, vmeta));
          if (al_equal(xaListLen(tail(args)), xaListLen(ftypes))) {
            return [dstr, ftypes];
          } else {
            return null;
          }
        } else {
          return null;
        }
      }
    }
  } else {
    return null;
  }
}

/** Gives the generated nullary constructor's singleton literal its declared ADT type without retyping user literals. */
export function xaTypNullaryAdtLiteral(args: unknown, fn: unknown, stypes: unknown): unknown {
  if ((pairp(args) && (tail(args) === null) && numberp(head(args)) && (!f64p(head(args))))) {
    const tag = head(args);
    const spec = xaTypVecAdtSpec("vec", args, stypes);
    if ((spec === null)) {
      return null;
    } else {
      const ty = head(spec);
      const rec = xaSbGetVal(("data:" + al_sub(ty, 7n, al_len(ty))), stypes);
      const variant = nth((tag - head(rec)), nth(1n, rec));
      if (al_equal(fn, al_str(head(variant)))) {
        return ty;
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/** Advances explicit-stack field-type validation for a candidate struct/ADT `(vec tag ...)` constructor call. */
export function xaTypVecChkStep(st: unknown, fb: unknown, es: unknown, fts: unknown, env: unknown, kstk: unknown, state: unknown): unknown {
  if ((es === null)) {
    return xaTypCont(st, kstk, state);
  } else {
    const ft = head(fts);
    if (((ft === null) || al_equal(ft, 0n) || al_equal(ft, "bool"))) {
      return xaTypVecChkStep(st, fb, tail(es), tail(fts), env, kstk, state);
    } else {
      return xaTypEval(head(es), env, cons([12n, st, fb, tail(es), tail(fts), env, ft], kstk), state);
    }
  }
}

/**
 * Types `(vec tag ...)` and raw struct constructors as `"struct:<name>"` or `"pvec"` only when arity, layout,
 * and every element statically fit the declared fields; otherwise falls back to `"vec"` (or `0` for raw ops).
 */
export function xaTypEvalVec(hn: unknown, args: unknown, env: unknown, kstk: unknown, state: unknown): unknown {
  const stypes = nth(2n, state);
  const fb = (al_equal(hn, "vec") ? "vec" : 0n);
  const sp0 = xaTypVecStructSpec(hn, args, stypes);
  const sp = ((!(sp0 === null)) ? sp0 : xaTypVecAdtSpec(hn, args, stypes));
  if ((sp === null)) {
    return xaTypCont(fb, kstk, state);
  } else {
    return xaTypVecChkStep(nth(0n, sp), fb, tail(args), nth(1n, sp), env, kstk, state);
  }
}

/** Looks up a struct or ADT record in `stypes`, normalizing bare names with the `"struct:"` prefix. */
export function xaTypStypesRec(sname: unknown, stypes: unknown): unknown {
  if ((stypes === null)) {
    return null;
  } else {
    const hit = xaSbGetVal(sname, stypes);
    if ((!(hit === null))) {
      return hit;
    } else if (((al_len(sname) >= 7n) && al_equal(al_sub(sname, 0n, 7n), "struct:"))) {
      return null;
    } else {
      return xaSbGetVal(("struct:" + stringDowncase(sname)), stypes);
    }
  }
}

/**
 * Infers the result type of `vec-set`/`put` on a struct: preserves `"struct:<name>"` only if the updated
 * slot's value matches; an ADT target always widens to `"vec"` (its variant, hence field types, is unknown).
 */
export function xaTypVecsetStruct(hn: unknown, val: unknown, args: unknown, env: unknown, rem: unknown, state: unknown): unknown {
  const rec = xaTypStypesRec(val, nth(2n, state));
  const _seal = ((rec === null) ? true : xaRefVecsetSeal(hn, xaRefTypeNm(val)));
  if ((rec === null)) {
    return xaTypCont(val, rem, state);
  } else if ((head(rec) < 0n)) {
    return xaTypCont("vec", rem, state);
  } else {
    const nf = head(rec);
    const ftypes = tail(rec);
    const isgen = xaTypStypesGenericP(val, nth(2n, state));
    const israwf64 = (
      (isgen === null)
        ? ((nf >= 1n) ? ((nf <= 6n) ? xaTypAllF64FieldsP(ftypes) : null) : null)
        : null
    );
    const israwi64 = (
      al_truthy(israwf64)
        ? null
        : (
          (isgen === null)
            ? ((nf >= 1n) ? ((nf <= 6n) ? xaTypAllI64FieldsP(ftypes) : null) : null)
            : null
        )
    );
    if ((al_equal(xaListLen(args), 3n) &&
      numberp(nth(1n, args)) &&
      (nth(1n, args) >= 1n) &&
      (nth(1n, args) <= nf))) {
      const exp = (al_truthy(israwf64) ? "f64" : (al_truthy(israwi64) ? 1n : nth((nth(1n, args) - 1n), ftypes)));
      if (((exp === null) || al_equal(exp, 0n))) {
        return xaTypCont(val, rem, state);
      } else {
        return xaTypEval(nth(2n, args), env, cons([13n, val, exp], rem), state);
      }
    } else {
      return xaTypCont("vec", rem, state);
    }
  }
}

/**
 * Detects whether a function body is a single `__xa_raw_i64_ref` accessor (which may return arbitrary i64,
 * not guaranteed 61-bit fixnum).
 */
export function xaTypBodyIsRawI64RefP(body: unknown): unknown {
  if ((pairp(body) && (tail(body) === null))) {
    const e = head(body);
    return (pairp(e) && (symbolp(head(e)) && al_equal(al_str(head(e)), "__xa_raw_i64_ref")));
  } else {
    return null;
  }
}

/** Detects whether a function body is a raw-i64 struct constructor or single-field `vec-set` updater. */
export function xaTypBodyIsRawI64CtorP(body: unknown): unknown {
  if ((pairp(body) && (tail(body) === null))) {
    const e = head(body);
    if ((pairp(e) && symbolp(head(e)))) {
      const hn = al_str(head(e));
      if (al_equal(hn, "__xa_raw_i64_struct")) {
        return true;
      } else if (al_equal(hn, "vec-set")) {
        return (
          al_equal(xaListLen(tail(e)), 3n) &&
          (symbolp(nth(1n, e)) && (numberp(nth(2n, e)) && symbolp(nth(3n, e))))
        );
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

/** Verifies that `fname` was originally a pre-`-O2` generated raw-i64 field accessor (not a user wrapper expanded by `-O2`). */
export function xaTypStypesHasRi64RefP(fname: unknown, body: unknown, stypes: unknown): unknown {
  if ((xaTypBodyIsRawI64RefP(body) === null)) {
    return null;
  } else if (((!(stypes === null)) && al_truthy(xaSbHasP(" ?ri64_tracked", stypes)))) {
    return al_bool((!(xaSbGetVal((" ?ri64ref:" + fname), stypes) === null)));
  } else {
    return true;
  }
}

/** Verifies that `fname` was originally a pre-`-O2` generated raw-i64 constructor/updater (not a user wrapper expanded by `-O2`). */
export function xaTypStypesHasRi64CtorP(fname: unknown, body: unknown, stypes: unknown): unknown {
  if ((xaTypBodyIsRawI64CtorP(body) === null)) {
    return null;
  } else if (((!(stypes === null)) && al_truthy(xaSbHasP(" ?ri64_tracked", stypes)))) {
    return al_bool((!(xaSbGetVal((" ?ri64ctor:" + fname), stypes) === null)));
  } else {
    return true;
  }
}

/** Checks whether a function name is a genuine raw-i64 struct field accessor via `xa-typ-stypes-has-ri64-ref-p`. */
export function xaTypFnIsRawI64P(hn: unknown, funs: unknown, stypes: unknown): unknown {
  const frec = xaSbGetVal(hn, funs);
  if ((frec === null)) {
    return null;
  } else {
    return xaTypStypesHasRi64RefP(hn, nth(3n, frec), stypes);
  }
}

/**
 * Returns a struct field's gradual type. Under sound/inference modes (`(nth 4 state)` non-nil), only
 * unforgeable raw-f64 structs guarantee their field type (`"f64"`); boxed and raw-i64 structs widen to `0`.
 */
export function xaTypStFieldFor(sname: unknown, idx: unknown, state: unknown): unknown {
  const ft = xaTypStField(sname, idx, nth(2n, state));
  if ((nth(4n, state) === null)) {
    return ft;
  } else {
    const rec = xaTypStypesRec(sname, nth(2n, state));
    if (((!(rec === null)) &&
      (xaTypStypesGenericP(sname, nth(2n, state)) === null) &&
      (head(rec) >= 1n) &&
      (head(rec) <= 6n) &&
      al_truthy(xaTypAllF64FieldsP(tail(rec))) &&
      al_equal(ft, "f64"))) {
      return "f64";
    } else {
      return 0n;
    }
  }
}

/**
 * Looks up a callee's gradual return type (widening raw-i64 accessors in infer/sound mode and treating
 * direct self-calls as `"__err__"` bottom in return-inference mode).
 */
export function xaTypEvalFnRet(hn: unknown, kstk: unknown, state: unknown): unknown {
  const fhit = xaSbGetVal(hn, nth(1n, state));
  const rt = ((fhit === null) ? 0n : tail(fhit));
  if ((!(al_equal(rt, 0n)))) {
    if (((!(nth(4n, state) === null)) &&
      al_equal(rt, 1n) &&
      al_truthy(xaTypFnIsRawI64P(hn, nth(5n, state), nth(2n, state))))) {
      return xaTypCont(0n, kstk, state);
    } else {
      return xaTypCont(rt, kstk, state);
    }
  } else if ((al_eq(nth(4n, state), true) && al_equal(hn, head(state)))) {
    return xaTypCont("__err__", kstk, state);
  } else {
    return xaTypCont(0n, kstk, state);
  }
}

/**
 * Type-inference call dispatcher handling internal parallel ops, shadowing locals, struct/ADT constructors,
 * `vec-ref`/`at`/`put`, and builtins.
 */
export function xaTypEvalCall(hn0: unknown, args: unknown, env: unknown, kstk: unknown, state: unknown): unknown {
  if ((al_equal(hn0, "__xa_par_vec") || al_equal(hn0, "__xa_par_run"))) {
    return xaTypCont("vec", kstk, state);
  } else if (al_equal(hn0, "__xa_par_ref")) {
    return xaTypCont(0n, kstk, state);
  } else if (al_equal(hn0, "__xa_future")) {
    return xaTypCont("future", kstk, state);
  } else if (al_truthy(xaNtCastHeadP(hn0))) {
    return xaTypCont(xaNtCastCode(args, nth(2n, state), head(state)), kstk, state);
  } else if ((!(xaSbHasP(hn0, env) === null))) {
    return xaTypCont(0n, kstk, state);
  } else if (al_truthy(xaSbHasP(hn0, nth(5n, state)))) {
    const fhit = xaSbGetVal(hn0, nth(1n, state));
    const rt = ((fhit === null) ? 0n : tail(fhit));
    if ((al_equal(rt, 0n) &&
      (nth(4n, state) === null) &&
      al_truthy(xaPubStdNameP(hn0)) &&
      (xaSbGetVal((" ?user_std:" + hn0), nth(2n, state)) === null))) {
      const bt = xaTypBuiltinRet(hn0, xaListLen(args));
      if ((!(al_equal(bt, 0n)))) {
        return xaTypCont(bt, kstk, state);
      } else {
        return xaTypEvalFnRet(hn0, kstk, state);
      }
    } else {
      return xaTypEvalFnRet(hn0, kstk, state);
    }
  } else {
    const hn = xaBiName(hn0);
    const argc = xaListLen(args);
    if ((al_equal(hn, "error") || al_equal(hn, "__xa_contract_fail"))) {
      return xaTypCont("__err__", kstk, state);
    } else if (al_equal(hn, "not")) {
      return xaTypCont("bool", kstk, state);
    } else if (al_equal(hn, "cons")) {
      return xaTypCont((al_equal(argc, 2n) ? "pair" : 0n), kstk, state);
    } else if (al_equal(hn, "list")) {
      return xaTypCont(((argc > 0n) ? "list" : 0n), kstk, state);
    } else if ((al_equal(hn, "vec") ||
      al_equal(hn, "__xa_raw_f64_struct") ||
      al_equal(hn, "__xa_raw_i64_struct"))) {
      return xaTypEvalVec(hn, args, env, kstk, state);
    } else if (al_equal(hn, "__xa_raw_f64_ref")) {
      return xaTypCont("f64", kstk, state);
    } else if (al_equal(hn, "__xa_raw_i64_ref")) {
      return xaTypCont(0n, kstk, state);
    } else if ((al_equal(hn, "__xa_plain_vec_p") ||
      al_equal(hn, "__xa_raw_f64_struct_p") ||
      al_equal(hn, "__xa_raw_i64_struct_p"))) {
      return xaTypCont("bool", kstk, state);
    } else if (al_equal(hn, "vec-set")) {
      if ((argc >= 1n)) {
        return xaTypEval(head(args), env, cons([5n, args, env], kstk), state);
      } else {
        return xaTypCont("vec", kstk, state);
      }
    } else if (al_equal(hn, "vec-ref")) {
      if ((al_equal(argc, 2n) && numberp(nth(1n, args)) && (nth(1n, args) >= 1n))) {
        return xaTypEval(head(args), env, cons([4n, nth(1n, args)], kstk), state);
      } else {
        return xaTypCont(0n, kstk, state);
      }
    } else if ((al_equal(hn, "at") && al_equal(argc, 2n))) {
      return xaTypEval(head(args), env, cons([6n, nth(1n, args)], kstk), state);
    } else if ((al_equal(hn, "put") && al_equal(argc, 3n))) {
      return xaTypEval(head(args), env, cons([7n, args, env], kstk), state);
    } else if ((al_truthy(xaStrIn(hn, "get", "map-get")) &&
      al_equal(argc, 2n) &&
      al_truthy(xaRecKwLitP(nth(1n, args))))) {
      return xaTypEval(head(args), env, cons([15n, al_str(nth(1n, nth(1n, args)))], kstk), state);
    } else if ((al_equal(hn, "int") && al_equal(argc, 1n))) {
      return xaTypEval(head(args), env, cons([8n], kstk), state);
    } else if ((al_equal(hn, "mod") && al_equal(argc, 2n))) {
      return xaTypEval(nth(1n, args), env, cons([8n], kstk), state);
    } else if ((al_equal(argc, 2n) &&
      (al_equal(hn, "+") || al_equal(hn, "-") || al_equal(hn, "*") || al_equal(hn, "/")))) {
      return xaTypEval(head(args), env, cons([9n, nth(1n, args), env], kstk), state);
    } else if (al_truthy(xaVluBiP(hn, argc))) {
      return xaTypEval(head(args), env, cons([16n, ((al_equal(hn, "vec-append") && al_equal(argc, 2n)) ? nth(1n, args) : null), env], kstk), state);
    } else {
      const bt = xaTypBuiltinRet(hn, argc);
      if ((!(al_equal(bt, 0n)))) {
        return xaTypCont(bt, kstk, state);
      } else {
        return xaTypEvalFnRet(hn0, kstk, state);
      }
    }
  }
}

/**
 * Lowercase numeric-tower name the `(quote <T>)` tag of a typed `let`/`let*` binder declares, or nil for every
 * other tag. Only `int` and `num` are read here, and only when the module declares no struct or ADT shadowing
 * that name: they are the two annotations the generic pass reads back wider than a literal initializer's own
 * `i64` or `f64`, so Pass A must honour them or the two passes disagree about the binding's type.
 */
export function xaTypAnnNumName(tag: unknown, state: unknown): unknown {
  if ((pairp(tag) &&
    symbolp(head(tag)) &&
    al_equal(al_str(head(tag)), "quote") &&
    pairp(tail(tag)) &&
    (tail(tail(tag)) === null) &&
    symbolp(nth(1n, tag)) &&
    (!(nth(1n, tag) === null)))) {
    const s = stringDowncase(al_str(nth(1n, tag)));
    if ((!(xaTypStypesRec(s, nth(2n, state)) === null))) {
      return null;
    } else if (al_equal(s, "int")) {
      return "int";
    } else if ((al_equal(s, "num") || al_equal(s, "number"))) {
      return "num";
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Widens a typed binder's initializer type to the `int` or `num` the binder declares, leaving every other
 * inferred type exactly as it was: `(let (((x int) 5)) x)` infers `int`, not the literal's `i64`.
 */
export function xaTypAnnWiden(d: unknown, val: unknown): unknown {
  if (al_equal(d, "int")) {
    if ((al_equal(val, 1n) || al_equal(val, "i64b") || al_equal(val, "int"))) {
      return "int";
    } else {
      return val;
    }
  } else if (al_equal(d, "num")) {
    if ((al_equal(val, 1n) ||
      (stringp(val) && al_truthy(xaStrIn(val, "i64b", "int", "num", "f64", "float"))))) {
      return "num";
    } else {
      return val;
    }
  } else {
    return val;
  }
}

/** Type-inference step for `let`/`let*`, threading inferred initializer types into the body environment. */
export function xaTypEvalLet(isstar: unknown, args: unknown, env: unknown, kstk: unknown, state: unknown): unknown {
  const bnds = head(args);
  const body = tail(args);
  if ((body === null)) {
    return xaTypCont(0n, kstk, state);
  } else {
    const lastb = xaTypLastExpr(body);
    if ((bnds === null)) {
      return xaTypEval(lastb, env, kstk, state);
    } else {
      const b0 = head(bnds);
      const v0 = al_str(xaMacBndVar(b0));
      const fr = (al_truthy(isstar) ? [2n, v0, tail(bnds), lastb, env] : [1n, v0, tail(bnds), lastb, env, env]);
      return xaTypEval(nth(1n, b0), env, cons(fr, kstk), state);
    }
  }
}

/**
 * Legacy-pass view of a Wave-T18 pattern marker: a typed match chain (`__xa_mexh`) and a field default
 * (`__xa_mdflt`) are typed as their wrapped code; every binder, probe and narrowing marker is unknown (0), since
 * only the generic checker models narrowed pattern types.
 */
export function xaTypEvalMtyMarker(args: unknown, env: unknown, kstk: unknown, state: unknown): unknown {
  if (al_truthy(xaMtyLegacyInnerP(args))) {
    return xaTypEval(nth(1n, args), env, kstk, state);
  } else {
    return xaTypCont(0n, kstk, state);
  }
}

/**
 * Legacy-pass view of an ADT `match` field-read marker (see `xa-gtyp-mfld-spec`): the accessor call `(acc v)`
 * whose type the binder takes when `v` is statically the variant's monomorphic ADT (ignoring lexical shadowing of
 * `acc`, since runtime projection lowers directly to `__xa_b_vec-ref`), else nil.
 */
export function xaTypMfldCall(args: unknown, env: unknown): unknown {
  const spec = xaGtypMfldSpec(args);
  const rhs = ((spec === null) ? null : nth(1n, args));
  const vs = (
    (pairp(rhs) && pairp(tail(rhs)) && symbolp(nth(1n, rhs)) && (!(nth(1n, rhs) === null)))
      ? nth(1n, rhs)
      : null
  );
  const vh = ((vs === null) ? null : xaAvlGet(al_str(vs), env));
  if (((!(vh === null)) && al_equal(tail(vh), ("struct:" + nth(1n, spec))))) {
    return [head(spec), vs];
  } else {
    return null;
  }
}

/**
 * Legacy type of a generic ADT `match` field binder from the marker's instantiated raw-type hint (see
 * `xa-mac-mfld-hint`), when the matched value is statically that ADT and the accessor is unshadowed; else nil.
 */
export function xaTypMfldHint(args: unknown, env: unknown, state: unknown): unknown {
  const spec = xaGtypMfldSpec(args);
  const call = ((pairp(spec) && pairp(tail(tail(spec)))) ? xaTypMfldCall(args, env) : null);
  const ty = ((call === null) ? 0n : xaNormTypeIn(nth(2n, spec), nth(2n, state), true, null, true));
  if (al_equal(ty, 0n)) {
    return null;
  } else {
    return ty;
  }
}

/** Core explicit-stack gradual type inferencer computing the static type of an expression under `env` and `state`. */
export function xaTypEval(expr: unknown, env: unknown, kstk: unknown, state: unknown): unknown {
  if ((expr === null)) {
    return xaTypCont("nil", kstk, state);
  } else if (f64p(expr)) {
    return xaTypCont("f64", kstk, state);
  } else if (numberp(expr)) {
    return xaTypCont(xaTypIntLitType(expr), kstk, state);
  } else if (stringp(expr)) {
    return xaTypCont("str", kstk, state);
  } else if (symbolp(expr)) {
    const nm = al_str(expr);
    const hit = xaAvlGet(nm, env);
    if ((al_bool((hit === null)) === null)) {
      return xaTypCont(tail(hit), kstk, state);
    } else if (al_equal(nm, "t")) {
      return xaTypCont("bool", kstk, state);
    } else {
      return xaTypCont(0n, kstk, state);
    }
  } else if ((pairp(expr) === null)) {
    return xaTypCont(0n, kstk, state);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((symbolp(hd) === null)) {
      return xaTypCont(0n, kstk, state);
    } else {
      const hn = al_str(hd);
      if (al_equal(hn, "quote")) {
        return xaTypCont(xaTypQuoteType(head(args)), kstk, state);
      } else if (al_equal(hn, "__xa_vec_lit")) {
        return xaTypCont(al_or(xaTypNullaryAdtLiteral(args, nth(0n, state), nth(2n, state)), () => "vec"), kstk, state);
      } else if ((al_equal(hn, "progn") || al_equal(hn, "with-arena"))) {
        if ((args === null)) {
          return xaTypCont(0n, kstk, state);
        } else {
          return xaTypEval(xaTypLastExpr(args), env, kstk, state);
        }
      } else if (al_equal(hn, "__xa_uniq")) {
        if (al_truthy(xaMtyMarkerSpec(args))) {
          return xaTypEvalMtyMarker(args, env, kstk, state);
        } else if (al_truthy(xaTrdynMspec(args))) {
          return xaTypCont(0n, kstk, state);
        } else if (al_truthy(xaTypMfldHint(args, env, state))) {
          return xaTypCont(xaTypMfldHint(args, env, state), kstk, state);
        } else if (al_truthy(xaTypMfldCall(args, env))) {
          return xaTypEvalFnRet(al_str(head(xaTypMfldCall(args, env))), kstk, state);
        } else if ((pairp(tail(args)) && pairp(tail(tail(args))) && al_truthy(xaCcCopyTagP(nth(2n, args))))) {
          return xaTypEval(nth(1n, nth(2n, args)), env, kstk, state);
        } else if (pairp(tail(args))) {
          const d = (pairp(tail(tail(args))) ? xaTypAnnNumName(nth(2n, args), state) : null);
          return xaTypEval(nth(1n, args), env, ((d === null) ? kstk : cons([14n, d], kstk)), state);
        } else {
          return xaTypCont(0n, kstk, state);
        }
      } else if (al_equal(hn, "let")) {
        return xaTypEvalLet(null, args, env, kstk, state);
      } else if (al_equal(hn, "let*")) {
        return xaTypEvalLet(true, args, env, kstk, state);
      } else if (al_equal(hn, "mv-let")) {
        const body = tail(tail(args));
        if ((body === null)) {
          return xaTypCont(0n, kstk, state);
        } else {
          return xaTypEval(xaTypLastExpr(body), xaTypEnvShadow(head(args), env), kstk, state);
        }
      } else if (al_equal(hn, "lambda")) {
        return xaTypCont("fn", kstk, state);
      } else if (al_equal(hn, "__xa_setq")) {
        if (pairp(tail(args))) {
          return xaTypEval(nth(1n, args), env, kstk, state);
        } else {
          return xaTypCont(0n, kstk, state);
        }
      } else if (al_equal(hn, "if")) {
        if (al_equal(xaListLen(args), 3n)) {
          const yes = xaTypF64TestEnv(head(args), true, env, state);
          const no = xaTypF64TestEnv(head(args), null, env, state);
          if ((yes === null)) {
            if (al_truthy(no)) {
              return xaTypEval(nth(2n, args), tail(no), kstk, state);
            } else {
              return xaTypCont("__err__", kstk, state);
            }
          } else if ((no === null)) {
            return xaTypEval(nth(1n, args), tail(yes), kstk, state);
          } else {
            return xaTypEval(nth(1n, args), tail(yes), cons([0n, null, [nth(2n, args)], tail(no)], kstk), state);
          }
        } else {
          return xaTypCont(0n, kstk, state);
        }
      } else if (al_equal(hn, "cond")) {
        const es = xaTypCondExprs(args, env, state, null, null);
        if ((es === null)) {
          return xaTypCont(0n, kstk, state);
        } else {
          return xaTypEval(head(head(es)), tail(head(es)), cons([11n, null, tail(es)], kstk), state);
        }
      } else if (al_equal(hn, "case")) {
        if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
          return xaTypCont(0n, kstk, state);
        } else {
          const es = xaTypCaseExprs(tail(args), null, null);
          if ((es === null)) {
            return xaTypCont(0n, kstk, state);
          } else {
            return xaTypEval(head(es), env, cons([0n, null, tail(es), env], kstk), state);
          }
        }
      } else if (al_equal(hn, "and")) {
        if ((args === null)) {
          return xaTypCont("bool", kstk, state);
        } else {
          return xaTypEval(xaTypLastExpr(args), env, cons([3n], kstk), state);
        }
      } else if (al_equal(hn, "or")) {
        if ((args === null)) {
          return xaTypCont(0n, kstk, state);
        } else {
          return xaTypEval(head(args), env, cons([0n, null, tail(args), env], kstk), state);
        }
      } else if ((al_equal(hn, "__xa_while") || al_equal(hn, "catch-return") || al_equal(hn, "return-val"))) {
        return xaTypCont(0n, kstk, state);
      } else if (al_equal(hn, "values")) {
        if ((args === null)) {
          return xaTypCont("nil", kstk, state);
        } else {
          return xaTypCont(0n, kstk, state);
        }
      } else {
        return xaTypEvalCall(hn, args, env, kstk, state);
      }
    }
  }
}

/**
 * Continuation machine for `xa-typ-eval` handling branch joins, `let`/`let*` bindings, struct
 * indexing/updates, `int`, and `+`/`-`/`*`/`/` f64 propagation.
 */
export function xaTypCont(val: unknown, kstk: unknown, state: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      const nacc = xaTypJoin2(nth(1n, fr), val);
      const todo = nth(2n, fr);
      if (al_equal(nacc, 0n)) {
        return xaTypCont(0n, rem, state);
      } else if ((todo === null)) {
        return xaTypCont(((nacc === null) ? 0n : nacc), rem, state);
      } else {
        return xaTypEval(head(todo), nth(3n, fr), cons([0n, nacc, tail(todo), nth(3n, fr)], rem), state);
      }
    } else if (al_equal(kind, 11n)) {
      const joined = xaTypJoin2(nth(1n, fr), val);
      const todo = nth(2n, fr);
      if ((al_equal(joined, 0n) || (todo === null))) {
        return xaTypCont(joined, rem, state);
      } else {
        return xaTypEval(head(head(todo)), tail(head(todo)), cons([11n, joined, tail(todo)], rem), state);
      }
    } else if (al_equal(kind, 1n)) {
      const vn = nth(1n, fr);
      const btodo = nth(2n, fr);
      const lastb = nth(3n, fr);
      const oenv = nth(4n, fr);
      const cenv = nth(5n, fr);
      const btyp = ((al_equal(val, "__err__") || (!(xaSbHasP(vn, nth(3n, state)) === null))) ? 0n : val);
      const nenv = xaAvlPut(vn, btyp, cenv);
      if ((btodo === null)) {
        return xaTypEval(lastb, nenv, rem, state);
      } else {
        const bn = head(btodo);
        const nvn = al_str(xaMacBndVar(bn));
        return xaTypEval(nth(1n, bn), oenv, cons([1n, nvn, tail(btodo), lastb, oenv, nenv], rem), state);
      }
    } else if (al_equal(kind, 2n)) {
      const vn = nth(1n, fr);
      const btodo = nth(2n, fr);
      const lastb = nth(3n, fr);
      const cenv = nth(4n, fr);
      const btyp = ((al_equal(val, "__err__") || (!(xaSbHasP(vn, nth(3n, state)) === null))) ? 0n : val);
      const nenv = xaAvlPut(vn, btyp, cenv);
      if ((btodo === null)) {
        return xaTypEval(lastb, nenv, rem, state);
      } else {
        const bn = head(btodo);
        const nvn = al_str(xaMacBndVar(bn));
        return xaTypEval(nth(1n, bn), nenv, cons([2n, nvn, tail(btodo), lastb, nenv], rem), state);
      }
    } else if (al_equal(kind, 3n)) {
      return xaTypCont((al_equal(val, "bool") ? "bool" : 0n), rem, state);
    } else if (al_equal(kind, 4n)) {
      if (al_truthy(xaTypIsStructP(val))) {
        return xaTypCont(xaTypStFieldFor(val, nth(1n, fr), state), rem, state);
      } else {
        return xaTypCont(0n, rem, state);
      }
    } else if (al_equal(kind, 5n)) {
      if (al_truthy(xaTypIsStructP(val))) {
        return xaTypVecsetStruct("vec-set", val, nth(1n, fr), nth(2n, fr), rem, state);
      } else {
        return xaTypCont("vec", rem, state);
      }
    } else if (al_equal(kind, 6n)) {
      if ((al_equal(val, "str") ||
        al_equal(val, "slice") ||
        al_equal(val, "i32-vec") ||
        al_equal(val, "u8-vec"))) {
        return xaTypCont(1n, rem, state);
      } else if ((al_equal(val, "f64-vec") || al_equal(val, "f32-vec"))) {
        return xaTypCont("f64", rem, state);
      } else {
        const arg1 = nth(1n, fr);
        if ((al_truthy(xaTypIsStructP(val)) && numberp(arg1) && (arg1 >= 1n))) {
          return xaTypCont(xaTypStFieldFor(val, arg1, state), rem, state);
        } else {
          return xaTypCont(0n, rem, state);
        }
      }
    } else if (al_equal(kind, 7n)) {
      if ((al_equal(val, "map") ||
        al_equal(val, "vec") ||
        al_equal(val, "i64-vec") ||
        al_equal(val, "f64-vec") ||
        al_equal(val, "f32-vec") ||
        al_equal(val, "i32-vec") ||
        al_equal(val, "u8-vec"))) {
        return xaTypCont(val, rem, state);
      } else if (al_truthy(xaTypIsStructP(val))) {
        return xaTypVecsetStruct("put", val, nth(1n, fr), nth(2n, fr), rem, state);
      } else {
        return xaTypCont(0n, rem, state);
      }
    } else if (al_equal(kind, 8n)) {
      return xaTypCont((al_equal(val, 1n) ? 1n : ((al_equal(val, "int") || al_equal(val, "num")) ? "int" : 0n)), rem, state);
    } else if (al_equal(kind, 9n)) {
      if (al_truthy(xaTypNumBaseMonoP(val))) {
        return xaTypEval(nth(1n, fr), nth(2n, fr), cons([10n, val], rem), state);
      } else {
        return xaTypCont(0n, rem, state);
      }
    } else if (al_equal(kind, 10n)) {
      return xaTypCont(xaTypNumResMono(nth(1n, fr), val), rem, state);
    } else if (al_equal(kind, 12n)) {
      if (al_equal(val, nth(6n, fr))) {
        return xaTypVecChkStep(nth(1n, fr), nth(2n, fr), nth(3n, fr), nth(4n, fr), nth(5n, fr), rem, state);
      } else {
        return xaTypCont(nth(2n, fr), rem, state);
      }
    } else if (al_equal(kind, 13n)) {
      if (al_equal(val, "__err__")) {
        return xaTypCont("__err__", rem, state);
      } else {
        return xaTypCont((al_equal(val, nth(2n, fr)) ? nth(1n, fr) : "vec"), rem, state);
      }
    } else if (al_equal(kind, 14n)) {
      return xaTypCont(xaTypAnnWiden(nth(1n, fr), val), rem, state);
    } else if (al_equal(kind, 15n)) {
      return xaTypCont(xaRecMonoGet(val, nth(1n, fr)), rem, state);
    } else if (al_equal(kind, 16n)) {
      const k = xaVluMonoVecKind(val);
      if (stringp(k)) {
        return xaTypCont(k, rem, state);
      } else if ((!(nth(1n, fr) === null))) {
        return xaTypEval(nth(1n, fr), nth(2n, fr), cons([16n, null, null], rem), state);
      } else {
        return xaTypCont(0n, rem, state);
      }
    } else {
      return xaTypCont(0n, rem, state);
    }
  }
}

/** Evaluates `xa-typ-eval` and maps unreachable `"__err__"` bottom results back to `0` (`any`). */
export function xaTypInferVal(expr: unknown, env: unknown, state: unknown): unknown {
  const r = xaTypEval(expr, env, null, state);
  if (al_equal(r, "__err__")) {
    return 0n;
  } else {
    return r;
  }
}

/** Merges declared `i64` parameter types with inferred fixparam flags so codegen treats either as proven fixnum. */
export function xaTypMergeFpFlags(ptypes: unknown, pflags: unknown, acc: unknown): unknown {
  if ((ptypes === null)) {
    return reverse(acc);
  } else {
    const pt = head(ptypes);
    const pf = ((pflags === null) ? 0n : head(pflags));
    const nf = ((al_equal(pt, 1n) || al_equal(pf, 1n)) ? 1n : 0n);
    return xaTypMergeFpFlags(tail(ptypes), ((pflags === null) ? null : tail(pflags)), cons(nf, acc));
  }
}

/** Checks whether a fixparam flag list contains at least one proven fixnum (`1`) parameter. */
export function xaTypHasOneP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), 1n)) {
    return true;
  } else {
    return xaTypHasOneP(tail(xs));
  }
}

/**
 * Refines untyped (`0`) parameter slots in `ftypes` to `1` (`i64`) whenever inter-procedural fixparam
 * inference proved them fixnum.
 */
export function xaTypEnrichPtypes(ptypes: unknown, pflags: unknown, acc: unknown): unknown {
  if ((ptypes === null)) {
    return reverse(acc);
  } else {
    const pt = head(ptypes);
    const pf = ((pflags === null) ? 0n : head(pflags));
    const nt = ((al_equal(pt, 0n) && al_equal(pf, 1n)) ? 1n : pt);
    return xaTypEnrichPtypes(tail(ptypes), ((pflags === null) ? null : tail(pflags)), cons(nt, acc));
  }
}

/**
 * Converts a fixparam flag list (`1`/`0`) into a gradual parameter-type list for functions lacking explicit
 * annotations.
 */
export function xaTypFlagsToPtypes(pflags: unknown, acc: unknown): unknown {
  if ((pflags === null)) {
    return reverse(acc);
  } else {
    return xaTypFlagsToPtypes(tail(pflags), cons((al_equal(head(pflags), 1n) ? 1n : 0n), acc));
  }
}

/**
 * Synchronizes `ftypes` and `xcmfixparams` bidirectionally across all functions so declared `i64` params
 * and inferred fixparams reinforce each other.
 */
export function xaTypSyncFixLoop(names: unknown, funs: unknown, ftypes: unknown, fixp: unknown): unknown {
  if ((names === null)) {
    return cons(ftypes, fixp);
  } else {
    const fn = head(names);
    const fhit = xaSbGetVal(fn, ftypes);
    const pflags = xaSbGetVal(fn, fixp);
    if ((!(fhit === null))) {
      const ptypes = head(fhit);
      const ret = tail(fhit);
      const mflags = xaTypMergeFpFlags(ptypes, pflags, null);
      const nfixp = (al_truthy(xaTypHasOneP(mflags)) ? xaSbPut(fn, mflags, fixp) : fixp);
      const eptypes = ((pflags === null) ? ptypes : xaTypEnrichPtypes(ptypes, pflags, null));
      const nftypes = ((pflags === null) ? ftypes : xaSbPut(fn, cons(eptypes, ret), ftypes));
      return xaTypSyncFixLoop(tail(names), funs, nftypes, nfixp);
    } else if ((!(pflags === null))) {
      if (al_truthy(xaTypHasOneP(pflags))) {
        const nptypes = xaTypFlagsToPtypes(pflags, null);
        return xaTypSyncFixLoop(tail(names), funs, xaSbPut(fn, cons(nptypes, 0n), ftypes), fixp);
      } else {
        return xaTypSyncFixLoop(tail(names), funs, ftypes, fixp);
      }
    } else {
      return xaTypSyncFixLoop(tail(names), funs, ftypes, fixp);
    }
  }
}

/** Reuse mutability facts across the gradual passes, generic inference, and bottom-flag probes. */
export function xaTypBuildMsets(names: unknown, funs: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const fn = head(names);
    const body = nth(3n, (funs.get(fn) ?? null));
    const ms = ((body === null) ? null : xaTypScanMsetLoop(body, null));
    return xaTypBuildMsets(tail(names), funs, ((ms === null) ? acc : mapPut(acc, fn, ms)));
  }
}

/** Runs one inter-procedural gradual return-type inference pass over functions whose return type is still `0` (`any`). */
export function xaTypInferRound(names: unknown, funs: unknown, ftypes: unknown, stypes: unknown, msets: unknown): unknown {
  if ((names === null)) {
    return ftypes;
  } else {
    const fn = head(names);
    const fhit = xaSbGetVal(fn, ftypes);
    const ptypes = ((fhit === null) ? null : head(fhit));
    const ret = ((fhit === null) ? 0n : tail(fhit));
    if ((!(al_equal(ret, 0n)))) {
      return xaTypInferRound(tail(names), funs, ftypes, stypes, msets);
    } else {
      const frec = xaSbGetVal(fn, funs);
      const params = nth(2n, frec);
      const body = nth(3n, frec);
      if ((body === null)) {
        return xaTypInferRound(tail(names), funs, ftypes, stypes, msets);
      } else {
        const mset = (msets.get(fn) ?? null);
        const env0 = xaTypEnvBindParams(params, ptypes, null);
        const state = [fn, ftypes, stypes, mset, true, funs];
        const inf = xaTypInferVal(xaTypLastExpr(body), env0, state);
        if ((al_equal(inf, 0n) || al_equal(inf, "nil"))) {
          return xaTypInferRound(tail(names), funs, ftypes, stypes, msets);
        } else {
          const nptypes = ((ptypes === null) ? xaTypMkZeros(xaListLen(params), null) : ptypes);
          return xaTypInferRound(tail(names), funs, xaSbPut(fn, cons(nptypes, inf), ftypes), stypes, msets);
        }
      }
    }
  }
}

/**
 * Expected argument-type table for `f32-vec`, `i32-vec`, and `u8-vec` builtins indexed by call arity and
 * argument position.
 */
export function xaTypBuiltinVec3Arg(hn: unknown, argc: unknown, idx: unknown): unknown {
  if (((al_equal(argc, 1n) && al_truthy(xaStrIn(hn, "f32-vec-len", "f32-vec-sum"))) ||
    (al_equal(argc, 2n) && al_truthy(xaStrIn(hn, "f32-vec-dot", "f32-vec-add"))))) {
    return "f32-vec";
  } else if ((al_equal(argc, 2n) && al_equal(hn, "f32-vec-scale"))) {
    if (al_equal(idx, 0n)) {
      return "f32-vec";
    } else {
      return 0n;
    }
  } else if (((al_equal(argc, 2n) && al_equal(hn, "f32-vec-ref")) ||
    (al_equal(argc, 3n) && al_equal(hn, "f32-vec-set")))) {
    if (al_equal(idx, 0n)) {
      return "f32-vec";
    } else if (al_equal(idx, 1n)) {
      return 1n;
    } else {
      return 0n;
    }
  } else if ((al_equal(argc, 2n) && al_equal(hn, "f32-vec-make"))) {
    if (al_equal(idx, 0n)) {
      return 1n;
    } else {
      return 0n;
    }
  } else if (((al_equal(argc, 1n) && al_truthy(xaStrIn(hn, "i32-vec-len", "i32-vec-sum"))) ||
    (al_equal(argc, 2n) && al_truthy(xaStrIn(hn, "i32-vec-add", "i32-vec-dot"))))) {
    return "i32-vec";
  } else if (((al_equal(argc, 2n) && al_equal(hn, "i32-vec-ref")) ||
    (al_equal(argc, 3n) && al_equal(hn, "i32-vec-set")))) {
    if (al_equal(idx, 0n)) {
      return "i32-vec";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 2n) && al_equal(hn, "i32-vec-make"))) {
    return 1n;
  } else if ((al_equal(argc, 1n) && al_truthy(xaStrIn(hn, "u8-vec-len", "u8-vec-sum")))) {
    return "u8-vec";
  } else if (((al_equal(argc, 2n) &&
      al_truthy(xaStrIn(hn, "u8-vec-ref", "u8-vec-u16-at", "u8-vec-u32-at", "u8-vec-u56-at"))) ||
    (al_equal(argc, 3n) &&
      al_truthy(xaStrIn(hn, "u8-vec-set", "u8-vec-set-u16", "u8-vec-set-u32", "u8-vec-set-u56", "u8-vec-find"))) ||
    (al_equal(argc, 4n) && al_equal(hn, "u8-vec-fill")))) {
    if (al_equal(idx, 0n)) {
      return "u8-vec";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 2n) && al_equal(hn, "u8-vec-make"))) {
    return 1n;
  } else if ((al_equal(argc, 3n) && al_equal(hn, "u8-vec-copy-str"))) {
    if (al_equal(idx, 0n)) {
      return "u8-vec";
    } else if (al_equal(idx, 1n)) {
      return 1n;
    } else {
      return "str";
    }
  } else if ((al_equal(argc, 5n) && al_equal(hn, "u8-vec-copy-str-2d"))) {
    if (al_equal(idx, 0n)) {
      return "u8-vec";
    } else if (al_equal(idx, 4n)) {
      return "str";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 5n) && al_truthy(xaStrIn(hn, "u8-vec-copy", "u8-vec-eq-range")))) {
    if ((al_equal(idx, 0n) || al_equal(idx, 2n))) {
      return "u8-vec";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 6n) && al_equal(hn, "u8-vec-lut256"))) {
    if ((al_equal(idx, 0n) || al_equal(idx, 2n) || al_equal(idx, 4n))) {
      return "u8-vec";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 6n) && al_equal(hn, "u8-vec-swizzle4"))) {
    if ((al_equal(idx, 0n) || al_equal(idx, 2n))) {
      return "u8-vec";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 7n) && al_equal(hn, "u8-vec-deinterleave"))) {
    if ((al_equal(idx, 0n) || al_equal(idx, 3n))) {
      return "u8-vec";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 7n) && al_equal(hn, "u8-vec-interleave"))) {
    if ((al_equal(idx, 0n) || al_equal(idx, 2n))) {
      return "u8-vec";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 8n) && al_equal(hn, "u8-vec-blit-2d"))) {
    if ((al_equal(idx, 0n) || al_equal(idx, 3n))) {
      return "u8-vec";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 8n) && al_equal(hn, "u8-vec-byte-op"))) {
    if (al_equal(idx, 1n)) {
      return "u8-vec";
    } else if ((al_equal(idx, 3n) || al_equal(idx, 5n))) {
      return 0n;
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 8n) && al_equal(hn, "u8-vec-macc-u8"))) {
    if (al_equal(idx, 1n)) {
      return 1n;
    } else if ((al_equal(idx, 6n) || al_equal(idx, 7n))) {
      return "i64-vec";
    } else {
      return "u8-vec";
    }
  } else if ((al_equal(argc, 8n) && al_equal(hn, "u8-vec-resample-h"))) {
    if (al_equal(idx, 0n)) {
      return "i32-vec";
    } else if (al_equal(idx, 2n)) {
      return "u8-vec";
    } else if ((al_equal(idx, 1n) || al_equal(idx, 3n))) {
      return 1n;
    } else {
      return "i64-vec";
    }
  } else if ((al_equal(argc, 8n) && al_equal(hn, "u8-vec-resample-v16"))) {
    if (al_equal(idx, 0n)) {
      return "u8-vec";
    } else if (al_equal(idx, 2n)) {
      return "i32-vec";
    } else if ((al_equal(idx, 1n) || al_equal(idx, 3n))) {
      return 1n;
    } else {
      return "i64-vec";
    }
  } else if ((al_equal(argc, 9n) && al_equal(hn, "u8-vec-png-unfilter-row"))) {
    if ((al_equal(idx, 2n) || al_equal(idx, 6n))) {
      return "u8-vec";
    } else if (al_equal(idx, 4n)) {
      return 0n;
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 6n) && al_equal(hn, "u8-vec-vp8-lpf"))) {
    if (al_equal(idx, 1n)) {
      return "u8-vec";
    } else {
      return 1n;
    }
  } else {
    return null;
  }
}

/** Recognize the arity of each strbuf append for typing and ownership transfer. */
export function xaStrbufUpdateP(hn: unknown, argc: unknown): unknown {
  return al_or(
    (
      al_equal(argc, 2n)
        ? al_or(
          xaStrIn(hn, "strbuf-push-byte!", "strbuf-push-str!", "strbuf-push-i64!"),
          () => al_or(xaWordPushP(hn), () => xaWordPushfP(hn))
        )
        : null
    ),
    () => (
      al_equal(argc, (al_equal(hn, "strbuf-push-backref!") ? 3n : 4n))
        ? xaStrIn(hn, "strbuf-push-slice!", "strbuf-push-backref!")
        : null
    )
  );
}

/** Filters builtin signatures by initial byte before checking arity and argument position. */
export function xaTypBuiltinArgType(hn: unknown, argc: unknown, idx: unknown): unknown {
  if ((al_len(hn) === 0n)) {
    return 0n;
  } else {
    switch (al_at(hn, 0n)) {
      case 101n:
      {
        if ((al_equal(argc, 1n) && al_equal(hn, "ext-bytes-from-str"))) {
          return "str";
        } else if ((al_equal(argc, 1n) && al_equal(hn, "ext-bytes-len"))) {
          return "ext-bytes";
        } else if ((al_equal(argc, 2n) &&
          al_truthy(xaStrIn(
            hn,
            "ext-bytes-u8-at",
            "ext-bytes-u16-at",
            "ext-bytes-u32-at",
            "ext-bytes-i64-at",
            "ext-bytes-u64-at"
          )))) {
          if (al_equal(idx, 0n)) {
            return "ext-bytes";
          } else {
            return 1n;
          }
        } else if ((al_equal(argc, 2n) && al_equal(hn, "ext-bytes-eq"))) {
          return "ext-bytes";
        } else if ((al_equal(argc, 3n) && al_truthy(xaStrIn(hn, "ext-bytes-slice", "ext-bytes-to-str")))) {
          if (al_equal(idx, 0n)) {
            return "ext-bytes";
          } else {
            return 1n;
          }
        } else if ((al_equal(argc, 3n) && al_equal(hn, "ext-bytes-eq-str-at"))) {
          if (al_equal(idx, 0n)) {
            return "ext-bytes";
          } else if (al_equal(idx, 1n)) {
            return 1n;
          } else {
            return "str";
          }
        } else if ((al_equal(argc, 4n) && al_equal(hn, "ext-bytes-crc32c"))) {
          if (al_equal(idx, 1n)) {
            return "ext-bytes";
          } else {
            return 1n;
          }
        } else if ((al_equal(argc, 4n) && al_equal(hn, "ext-bytes-cmp-str-range"))) {
          if (al_equal(idx, 0n)) {
            return "ext-bytes";
          } else if (al_equal(idx, 3n)) {
            return "str";
          } else {
            return 1n;
          }
        } else if ((al_equal(argc, 4n) && al_truthy(xaStrIn(hn, "ext-bytes-f32-dot-at", "ext-bytes-f32-l2-at")))) {
          if (al_equal(idx, 0n)) {
            return "ext-bytes";
          } else if (al_equal(idx, 2n)) {
            return "f32-vec";
          } else {
            return 1n;
          }
        } else if ((al_equal(argc, 9n) && al_equal(hn, "ext-bytes-f32-dot-batch"))) {
          if (al_equal(idx, 0n)) {
            return "f32-vec";
          } else if (al_equal(idx, 1n)) {
            return "ext-bytes";
          } else if (al_equal(idx, 5n)) {
            return "i32-vec";
          } else if (al_equal(idx, 8n)) {
            return "f64-vec";
          } else {
            return 1n;
          }
        } else if ((al_equal(argc, 5n) && al_equal(hn, "ext-bytes-f32-certify-slab"))) {
          if (al_equal(idx, 0n)) {
            return "ext-bytes";
          } else {
            return 1n;
          }
        } else if ((al_equal(argc, 4n) && al_equal(hn, "ext-bytes-f32-beam-search"))) {
          if (al_equal(idx, 0n)) {
            return "f32-vec";
          } else if (al_equal(idx, 1n)) {
            return "ext-bytes";
          } else if (al_equal(idx, 2n)) {
            return "i64-vec";
          } else {
            return "f64-vec";
          }
        } else {
          return 0n;
        }
      }
      case 102n:
      {
        if ((al_equal(argc, 1n) && al_equal(hn, "ffi-ext-bytes-wrap"))) {
          return 1n;
        } else if ((al_equal(argc, 3n) && al_truthy(xaStrIn(hn, "ffi-f64-dot-ptr", "ffi-f64-dot-norm-ptr")))) {
          return "int";
        } else if (((al_equal(hn, "fx-") && (al_equal(argc, 1n) || al_equal(argc, 2n))) ||
          (al_equal(argc, 2n) &&
            al_truthy(xaStrIn(
              hn,
              "fx+",
              "fx*",
              "fx/",
              "fxmod",
              "fx<",
              "fx>",
              "fx<=",
              "fx>=",
              "fx=",
              "fxand",
              "fxor",
              "fxxor",
              "fxshl",
              "fxshr",
              "fxmulhi"
            ))))) {
          return 1n;
        } else if (((al_equal(argc, 1n) &&
            al_truthy(xaStrIn(hn, "f64sqrt", "f64-floor", "f64-ceil", "f64-trunc", "f64->int", "f64->str", "f64->bits"))) ||
          (al_equal(argc, 2n) &&
            al_truthy(xaStrIn(hn, "f64+", "f64-", "f64*", "f64/", "f64<", "f64>", "f64="))))) {
          return "f64";
        } else if (((al_equal(argc, 1n) && al_truthy(xaStrIn(hn, "f64-vec-len", "f64-vec-sum"))) ||
          (al_equal(argc, 2n) && al_truthy(xaStrIn(hn, "f64-vec-dot", "f64-vec-add", "f64-vec-mul"))))) {
          return "f64-vec";
        } else if ((al_equal(argc, 2n) && al_equal(hn, "f64-vec-scale"))) {
          if (al_equal(idx, 0n)) {
            return "f64-vec";
          } else {
            return "f64";
          }
        } else if ((al_equal(argc, 3n) && al_equal(hn, "f64-vec-set"))) {
          if (al_equal(idx, 0n)) {
            return "f64-vec";
          } else if (al_equal(idx, 1n)) {
            return 1n;
          } else {
            return 0n;
          }
        } else if ((al_equal(argc, 2n) && al_equal(hn, "f64-vec-ref"))) {
          if (al_equal(idx, 0n)) {
            return "f64-vec";
          } else {
            return 1n;
          }
        } else if ((al_equal(argc, 2n) && al_equal(hn, "f64-vec-make"))) {
          if (al_equal(idx, 0n)) {
            return 1n;
          } else {
            return 0n;
          }
        } else if ((al_equal(argc, 1n) && al_equal(hn, "force"))) {
          return "future";
        } else {
          const ty = xaTypBuiltinVec3Arg(hn, argc, idx);
          if ((ty === null)) {
            return 0n;
          } else {
            return ty;
          }
        }
      }
      case 105n:
      {
        if ((al_equal(argc, 1n) && al_truthy(xaStrIn(hn, "i64-popcnt", "i64-ctz", "i64-clz")))) {
          return "int";
        } else if ((al_equal(argc, 2n) && al_equal(hn, "i64-vec-make"))) {
          return 1n;
        } else if ((al_equal(argc, 1n) && al_truthy(xaStrIn(hn, "i64-vec-len", "i64-vec-sum")))) {
          return "i64-vec";
        } else if ((al_equal(argc, 2n) && al_equal(hn, "i64-vec-ref"))) {
          if (al_equal(idx, 0n)) {
            return "i64-vec";
          } else {
            return 1n;
          }
        } else if ((al_equal(argc, 3n) && al_equal(hn, "i64-vec-set"))) {
          if (al_equal(idx, 0n)) {
            return "i64-vec";
          } else if (al_equal(idx, 1n)) {
            return 1n;
          } else {
            return "int";
          }
        } else {
          const ty = xaTypBuiltinVec3Arg(hn, argc, idx);
          if ((ty === null)) {
            return 0n;
          } else {
            return ty;
          }
        }
      }
      case 117n:
      {
        const ty = xaTypBuiltinVec3Arg(hn, argc, idx);
        if ((ty === null)) {
          return xaWordArgType(hn, argc, idx);
        } else {
          return ty;
        }
      }
      case 98n:
      case 99n:
      case 104n:
      case 110n:
      case 115n:
      case 116n:
      {
        if ((al_equal(argc, 1n) && al_equal(hn, "strbuf-new"))) {
          return 1n;
        } else if ((al_equal(argc, 1n) && al_truthy(xaStrIn(hn, "strbuf-to-str", "strbuf-len", "strbuf-clear!")))) {
          return "strbuf";
        } else if (al_truthy(xaStrbufUpdateP(hn, argc))) {
          if (al_equal(idx, 0n)) {
            return "strbuf";
          } else if (al_equal(hn, "strbuf-push-i64!")) {
            return 0n;
          } else if ((al_equal(idx, 1n) && al_truthy(xaStrIn(hn, "strbuf-push-str!", "strbuf-push-slice!")))) {
            return "str";
          } else if (al_truthy(xaWordPushfP(hn))) {
            return "num";
          } else {
            if (al_truthy(xaWordPushP(hn))) {
              return "int";
            } else {
              return 1n;
            }
          }
        } else if (((al_equal(argc, 4n) && al_equal(hn, "bytes-find-byte-in")) ||
          (al_equal(argc, 3n) && al_truthy(xaStrIn(hn, "bytes-find-json-special", "bytes-skip-json-ws"))) ||
          (al_equal(argc, 2n) && al_equal(hn, "bytes-find-html-special")))) {
          if (al_equal(idx, 0n)) {
            return "str";
          } else {
            return 1n;
          }
        } else if ((al_equal(argc, 3n) && al_equal(hn, "bytes-span-eq"))) {
          if (al_equal(idx, 1n)) {
            return 1n;
          } else {
            return "str";
          }
        } else if ((al_truthy(xaStrIn(hn, "string-append", "cat")) ||
          (al_equal(argc, 2n) && al_equal(hn, "hmac-sha256")) ||
          (al_equal(argc, 1n) &&
            al_truthy(xaStrIn(hn, "string-length", "string-downcase", "string-to-symbol", "sha256", "try-parse-lisp"))))) {
          return "str";
        } else if (((al_equal(argc, 2n) && al_truthy(xaStrIn(hn, "string-ref", "char-code-at", "byte"))) ||
          (al_equal(argc, 3n) && al_truthy(xaStrIn(hn, "substring", "sub"))))) {
          if (al_equal(idx, 0n)) {
            return "str";
          } else {
            return 1n;
          }
        } else if ((al_equal(argc, 1n) && al_equal(hn, "symbol-to-string"))) {
          return "sym";
        } else if ((al_equal(argc, 1n) && al_equal(hn, "number-to-string"))) {
          return "int";
        } else if ((al_equal(argc, 2n) && al_equal(idx, 0n) && al_equal(hn, "send"))) {
          return "pid";
        } else if ((al_equal(argc, 2n) && al_equal(idx, 0n) && al_equal(hn, "has"))) {
          return "map";
        } else {
          return xaWordArgType(hn, argc, idx);
        }
      }
      case 100n:
      case 103n:
      case 109n:
      {
        if ((al_equal(argc, 1n) && al_equal(hn, "monitor"))) {
          return "pid";
        } else if ((al_equal(argc, 2n) && al_equal(hn, "mod"))) {
          return "int";
        } else if (((al_equal(argc, 1n) && al_truthy(xaStrIn(hn, "map-len", "map-keys"))) ||
          (al_equal(argc, 2n) &&
            (al_equal(hn, "map-merge") ||
              (al_equal(idx, 0n) && al_truthy(xaStrIn(hn, "map-get", "get", "map-has", "map-del", "del"))))) ||
          (al_equal(argc, 3n) &&
            al_equal(idx, 0n) &&
            al_truthy(xaStrIn(hn, "map-put", "map-get-or", "get-or"))) ||
          (al_equal(argc, 3n) && al_equal(idx, 2n) && al_equal(hn, "map-fold")))) {
          return "map";
        } else {
          return xaTypMutBytesArgType(hn, argc, idx);
        }
      }
      case 112n:
      {
        if (((al_equal(argc, 1n) && al_equal(hn, "pvec-len")) ||
          (al_equal(argc, 2n) && al_equal(idx, 0n) && al_truthy(xaStrIn(hn, "pvec-ref", "pvec-push"))) ||
          (al_equal(argc, 3n) && al_equal(idx, 0n) && al_truthy(xaStrIn(hn, "pvec-set", "pvec-get-or"))))) {
          return "pvec";
        } else if (((al_equal(argc, 2n) && al_equal(idx, 1n) && al_equal(hn, "pvec-ref")) ||
          (al_equal(argc, 3n) && al_equal(idx, 1n) && al_truthy(xaStrIn(hn, "pvec-set", "pvec-get-or"))))) {
          return 1n;
        } else if ((al_equal(argc, 2n) && al_equal(idx, 1n) && al_equal(hn, "pmap-vec"))) {
          return "vec";
        } else {
          return 0n;
        }
      }
      case 118n:
      {
        if ((al_equal(argc, 3n) && al_equal(hn, "vec-get-or"))) {
          if (al_equal(idx, 0n)) {
            return "vec";
          } else if (al_equal(idx, 1n)) {
            return 1n;
          } else {
            return 0n;
          }
        } else {
          return xaWordArgType(hn, argc, idx);
        }
      }
      case 97n:
      {
        if ((al_equal(argc, 2n) && al_equal(idx, 1n) && al_equal(hn, "at"))) {
          return 1n;
        } else {
          return xaWordArgType(hn, argc, idx);
        }
      }
      default:
      {
        return 0n;
      }
    }
  }
}

/**
 * Pushes a sequence of body expressions onto the bidirectional typecheck stack, passing `exp` only to the
 * final tail expression.
 */
export function xaTypChkPushSeq(exprs: unknown, env: unknown, exp: unknown, stk: unknown): unknown {
  if ((exprs === null)) {
    return stk;
  } else if ((tail(exprs) === null)) {
    return cons([head(exprs), env, exp], stk);
  } else {
    return xaTypChkPushSeq(tail(exprs), env, exp, cons([head(exprs), env, 0n], stk));
  }
}

/** Checks `let` initializers in outer scope and extends the type environment with inferred types of unmutated bindings. */
export function xaTypChkLetBnds(bnds: unknown, oenv: unknown, cenv: unknown, state: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return cons(cenv, stk);
  } else {
    const b = head(bnds);
    const vn = al_str(xaMacBndVar(b));
    const rhs = nth(1n, b);
    const tb = xaTypInferVal(rhs, oenv, state);
    const tbind = ((xaSbHasP(vn, nth(3n, state)) === null) ? tb : 0n);
    return xaTypChkLetBnds(tail(bnds), oenv, xaAvlPut(vn, tbind, cenv), state, cons([rhs, oenv, 0n], stk));
  }
}

/**
 * Checks `let*` initializers sequentially while threading each unmutated binding's inferred type into
 * subsequent bindings.
 */
export function xaTypChkLetstarBnds(bnds: unknown, cenv: unknown, state: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return cons(cenv, stk);
  } else {
    const b = head(bnds);
    const vn = al_str(xaMacBndVar(b));
    const rhs = nth(1n, b);
    const tb = xaTypInferVal(rhs, cenv, state);
    const tbind = ((xaSbHasP(vn, nth(3n, state)) === null) ? tb : 0n);
    return xaTypChkLetstarBnds(tail(bnds), xaAvlPut(vn, tbind, cenv), state, cons([rhs, cenv, 0n], stk));
  }
}

/**
 * Checks the value of a reachable test-only `cond` clause, which is its truthy test (`t` for a catch-all keyword): the
 * test's mono type minus `opt:` must be compatible with `exp`; a `nil`-typed test never takes the clause.
 */
export function xaTypChkTestOnly(test: unknown, env: unknown, exp: unknown, state: unknown): unknown {
  if (al_equal(exp, 0n)) {
    return true;
  } else {
    const tr = (
      al_truthy(xaTypCondCatchAllP(test, env, nth(5n, state)))
        ? "bool"
        : xaTypEval(test, env, null, state)
    );
    const vt = (al_truthy(xaTypIsOptP(tr)) ? xaTypOptInner(tr) : tr);
    if ((al_equal(tr, "nil") || al_equal(tr, "__err__"))) {
      return true;
    } else if (al_truthy(xaTypCompatP(vt, exp))) {
      return true;
    } else {
      throw new Error(("Type error in " + (head(state) + (": return expected " + (xaTypName(exp) + (", got " + xaTypName(vt)))))));
    }
  }
}

/**
 * Checks each reachable `cond` test and body with facts from preceding tests and its own guard, stopping after a
 * catch-all and checking the implicit `nil` fallthrough against `exp` unless a never-`nil` local test (`exh`) closed it.
 */
export function xaTypChkCondCls(cls: unknown, env: unknown, exp: unknown, stk: unknown, state: unknown, exh: unknown): unknown {
  if ((cls === null)) {
    if ((al_truthy(exh) || al_equal(exp, 0n))) {
      return stk;
    } else {
      return cons([null, env, exp], stk);
    }
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return xaTypChkCondCls(tail(cls), env, exp, stk, state, exh);
    } else {
      const test = head(cl);
      const testStk = cons([test, env, 0n], stk);
      const branch = xaTypF64TestEnv(test, true, env, state);
      const next = xaTypF64TestEnv(test, null, env, state);
      const bodyStk = (
        al_truthy(branch)
          ? (
            (tail(cl) === null)
              ? (() => {
                const _ok = xaTypChkTestOnly(test, env, exp, state);
                return testStk;
              })()
              : xaTypChkPushSeq(tail(cl), tail(branch), exp, testStk)
          )
          : testStk
      );
      if (((next === null) || al_truthy(xaTypCondCatchAllP(test, env, nth(5n, state))))) {
        return bodyStk;
      } else {
        return xaTypChkCondCls(tail(cls), tail(next), exp, bodyStk, state, (al_truthy(exh) ? exh : xaTypCondLocalNeverNilP(test, env, state, true)));
      }
    }
  }
}

/**
 * Pushes all `case` clause body sequences checked against `exp` onto the typecheck stack,
 * checking implicit `nil` fallthrough against `exp` when no `else`/`t` default arm is present.
 */
export function xaTypChkCaseCls(cls: unknown, hasdef: unknown, env: unknown, exp: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    if ((al_truthy(hasdef) || al_equal(exp, 0n))) {
      return stk;
    } else {
      return cons([null, env, exp], stk);
    }
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return xaTypChkCaseCls(tail(cls), hasdef, env, exp, stk);
    } else {
      const nd = (al_truthy(hasdef) ? hasdef : (pairp(tail(cl)) ? xaCaseIsDefHeadP(head(cl)) : null));
      const s1 = (
        (tail(cl) === null)
          ? (al_equal(exp, 0n) ? stk : cons([null, env, exp], stk))
          : xaTypChkPushSeq(tail(cl), env, exp, stk)
      );
      return xaTypChkCaseCls(tail(cls), nd, env, exp, s1);
    }
  }
}

/** Pushes a list of expressions onto the typecheck stack with unconstrained (`0`) expected return type. */
export function xaTypChkPushAll0(exprs: unknown, env: unknown, stk: unknown): unknown {
  if ((exprs === null)) {
    return stk;
  } else {
    return xaTypChkPushAll0(tail(exprs), env, cons([head(exprs), env, 0n], stk));
  }
}

/**
 * Defers an `opt:*` mismatch against a nil-accepting target to `xa-gtyp-check-mod-lim` when `?has_gen` is set,
 * because flow-sensitive nullable narrowing runs in `xa-gtyp-check-mod-lim` rather than the legacy mono pass.
 */
export function xaTypOptDeferP(ta: unknown, exp: unknown, stypes: unknown): unknown {
  return (
    al_truthy(xaTypOptLikeP(ta))
      ? (
        al_truthy(al_or(
          xaTypOptLikeP(exp),
          () => (al_equal(exp, "nil") || (al_equal(exp, "bool") || al_equal(exp, "list")))
        ))
          ? ((!(stypes === null)) ? xaSbHasP(" ?has_gen", stypes) : null)
          : null
      )
      : null
  );
}

/** Recognizes both nullable runtime descriptor forms: the `"opt:<inner>"` string and the `(opt . inner)` pair. */
export function xaTypOptLikeP(tp: unknown): unknown {
  return al_or(xaTypIsOptP(tp), () => (pairp(tp) && al_eq(head(tp), sym("opt"))));
}

/** Verifies every call argument's inferred gradual type is compatible with the callee's declared parameter type. */
export function xaTypChkFnArgs(hn: unknown, args: unknown, ptypes: unknown, env: unknown, state: unknown): unknown {
  if (((args === null) || (ptypes === null))) {
    return true;
  } else {
    const tk = head(ptypes);
    if (al_equal(tk, 0n)) {
      return xaTypChkFnArgs(hn, tail(args), tail(ptypes), env, state);
    } else {
      const ta = xaTypInferVal(head(args), env, state);
      if ((al_truthy(xaTypCompatP(ta, tk)) || al_truthy(xaTypOptDeferP(ta, tk, nth(2n, state))))) {
        return xaTypChkFnArgs(hn, tail(args), tail(ptypes), env, state);
      } else {
        throw new Error(("Type error in " + (head(state) + (": argument to " + (hn + (" expected " + (xaTypName(tk) + (", got " + xaTypName(ta)))))))));
      }
    }
  }
}

/** Tests whether a non-generic gradual type is statically known to be non-numeric (unwrapping `opt:` for coarse legacy checking). */
export function xaTypNonNumP(ta0: unknown): unknown {
  const ta = (al_truthy(xaTypIsOptP(ta0)) ? xaTypOptInner(ta0) : ta0);
  if (al_truthy(xaNormOrDescP(ta))) {
    return xaTypNonNumAllP(tail(ta));
  } else if ((pairp(ta) && al_eq(head(ta), sym("opt")))) {
    return xaTypNonNumP(tail(ta));
  } else {
    return (
      al_bool((!(al_equal(ta, 0n)))) &&
      (
        al_bool((!(al_equal(ta, 1n)))) &&
        (
          al_bool((!(al_equal(ta, "i64b")))) &&
          (
            al_bool((!(al_equal(ta, "int")))) &&
            (
              al_bool((!(al_equal(ta, "num")))) &&
              (al_bool((!(al_equal(ta, "f64")))) && al_bool((!(al_equal(ta, "__err__")))))
            )
          )
        )
      )
    );
  }
}

/**
 * Tests whether EVERY member of a closed-union descriptor is non-numeric. The legacy mono pass stays
 * permissive on a union that still has a numeric member, because flow-sensitive narrowing
 * (`(if (numberp x) (+ x 1) 0)`) is proved by `xa-gtyp-check-mod-lim`, which rejects the un-narrowed call.
 */
export function xaTypNonNumAllP(ms: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if ((xaTypNonNumP(head(ms)) === null)) {
    return null;
  } else if ((tail(ms) === null)) {
    return true;
  } else {
    return xaTypNonNumAllP(tail(ms));
  }
}

/**
 * Tests whether a non-generic gradual type is statically known not to be a pair or list (unwrapping `opt:` for coarse legacy
 * checking); `"nil"` is the empty list, so `(car nil)` / `(cdr nil)` stay legal and return `nil`.
 */
export function xaTypNonPairP(ta0: unknown): unknown {
  const ta = (al_truthy(xaTypIsOptP(ta0)) ? xaTypOptInner(ta0) : ta0);
  if (al_truthy(xaNormOrDescP(ta))) {
    return xaTypNonPairAllP(tail(ta));
  } else if ((pairp(ta) && al_eq(head(ta), sym("opt")))) {
    return xaTypNonPairP(tail(ta));
  } else {
    return (
      al_bool((!(al_equal(ta, 0n)))) &&
      (
        al_bool((!(al_equal(ta, "__err__")))) &&
        (
          al_bool((!(al_equal(ta, "nil")))) &&
          (al_bool((!(al_equal(ta, "pair")))) && al_bool((!(al_equal(ta, "list")))))
        )
      )
    );
  }
}

/**
 * Tests whether EVERY member of a closed-union descriptor is a non-pair type. The legacy mono pass stays
 * permissive on a union that still has a pair/list member; `xa-gtyp-check-mod-lim` rejects the
 * un-narrowed `car` / `cdr` call and accepts the `pairp`-narrowed one.
 */
export function xaTypNonPairAllP(ms: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if ((xaTypNonPairP(head(ms)) === null)) {
    return null;
  } else if ((tail(ms) === null)) {
    return true;
  } else {
    return xaTypNonPairAllP(tail(ms));
  }
}

/** Strips one or more leading `"opt:"` prefixes from a mono-pass type string, mapping `"i64"` back to `1`. */
export function xaTypUnwrapOptStr(t0: unknown): unknown {
  if ((stringp(t0) && (al_len(t0) >= 5n) && al_equal(al_sub(t0, 0n, 4n), "opt:"))) {
    const inner = al_sub(t0, 4n, al_len(t0));
    if (al_equal(inner, "i64")) {
      return 1n;
    } else {
      return xaTypUnwrapOptStr(inner);
    }
  } else {
    return t0;
  }
}

/** Unwraps `"opt:..."` on a non-mutated local variable in the else branch of an unshadowed `(null v)` / `(__xa_b_null v)` test. */
export function xaTypNullElseEnv(test: unknown, env: unknown, state: unknown): unknown {
  if ((pairp(test) &&
    symbolp(head(test)) &&
    pairp(tail(test)) &&
    (tail(tail(test)) === null) &&
    symbolp(nth(1n, test)))) {
    const rhn = al_str(head(test));
    const bn = xaBiName(rhn);
    const unshad = al_or(
      xaBiAliasP(rhn),
      () => (al_bool((xaSbHasP(rhn, env) === null)) && al_bool((xaSbHasP(rhn, nth(5n, state)) === null)))
    );
    if ((al_equal(bn, "null") && al_truthy(unshad))) {
      const vn = al_str(nth(1n, test));
      const mset = nth(4n, state);
      const cur = (al_truthy(xaSbHasP(vn, mset)) ? 0n : xaTypEnvGet(vn, env));
      if ((stringp(cur) && (al_len(cur) >= 5n) && al_equal(al_sub(cur, 0n, 4n), "opt:"))) {
        return xaAvlPut(vn, xaTypUnwrapOptStr(cur), env);
      } else {
        return env;
      }
    } else {
      return env;
    }
  } else {
    return env;
  }
}

/** Refines local variable types to `"pair"` inside truthy branches guarded by unshadowed `(pairp v)` (including `and` conjunctions). */
export function xaTypPairpEnvLoop(stk: unknown, env: unknown, state: unknown): unknown {
  if ((stk === null)) {
    return env;
  } else {
    const c = head(stk);
    const rem = tail(stk);
    if ((pairp(c) && symbolp(head(c)) && al_equal(al_str(head(c)), "and"))) {
      return xaTypPairpEnvLoop(xaRevPrepend(tail(c), rem), env, state);
    } else if ((pairp(c) &&
      symbolp(head(c)) &&
      al_equal(xaBiName(al_str(head(c))), "pairp") &&
      pairp(tail(c)) &&
      (tail(tail(c)) === null) &&
      symbolp(nth(1n, c)))) {
      const rhn = al_str(head(c));
      const unshad = al_or(
        xaBiAliasP(rhn),
        () => (al_bool((xaSbHasP(rhn, env) === null)) && al_bool((xaSbHasP(rhn, nth(5n, state)) === null)))
      );
      const vn = al_str(nth(1n, c));
      const mset = nth(4n, state);
      const cur = xaTypEnvGet(vn, env);
      return xaTypPairpEnvLoop(rem, (
        ((unshad === null) ||
          al_truthy(xaSbHasP(vn, mset)) ||
          al_equal(cur, "pair") ||
          al_equal(cur, "list"))
          ? env
          : xaAvlPut(vn, "pair", env)
      ), state);
    } else {
      return xaTypPairpEnvLoop(rem, env, state);
    }
  }
}

/**
 * Verifies every builtin call argument's inferred gradual type matches `xa-typ-bi-argk` (allowing
 * `"bool"` for `symbol-to-string` and rejecting known non-numeric / non-pair arguments).
 */
export function xaTypChkBiArgs(hn: unknown, argc: unknown, args: unknown, idx: unknown, env: unknown, state: unknown): unknown {
  if ((al_equal(idx, 0n) && al_truthy(xaVluBiP(hn, argc)))) {
    return xaVluMonoChkBi(hn, argc, args, env, state);
  } else if ((args === null)) {
    return true;
  } else {
    const tk = xaTypBiArgk(hn, argc, args, idx, env, state);
    if ((!(al_equal(tk, 0n)))) {
      const ta = xaTypInferVal(head(args), env, state);
      const ok = (
        (al_equal(hn, "symbol-to-string") && al_equal(argc, 1n))
          ? al_or(xaTypCompatP(ta, "sym"), () => xaTypCompatP(ta, "bool"))
          : xaTypCompatP(ta, tk)
      );
      if (al_truthy(ok)) {
        return xaTypChkBiArgs(hn, argc, tail(args), (idx + 1n), env, state);
      } else {
        throw new Error(("Type error in " + (head(state) + (": argument to " + (hn + (" expected " + (xaTypName(tk) + (", got " + xaTypName(ta)))))))));
      }
    } else if (al_truthy(xaStrIn(hn, "+", "-", "*", "/", "<", "<=", ">", ">="))) {
      const ta = xaTypInferVal(head(args), env, state);
      if (al_truthy(xaTypNonNumP(ta))) {
        throw new Error(("Type error in " + (head(state) + (": argument to " + (hn + (" expected numeric, got " + xaTypName(ta)))))));
      } else {
        return xaTypChkBiArgs(hn, argc, tail(args), (idx + 1n), env, state);
      }
    } else if (((al_equal(hn, "car") || al_equal(hn, "cdr")) && al_equal(argc, 1n) && (!numberp(head(args))))) {
      const ta = xaTypInferVal(head(args), env, state);
      if (al_truthy(xaTypNonPairP(ta))) {
        throw new Error(("Type error in " + (head(state) + (": argument to " + (hn + (" expected pair/list, got " + xaTypName(ta)))))));
      } else {
        return xaTypChkBiArgs(hn, argc, tail(args), (idx + 1n), env, state);
      }
    } else {
      return xaTypChkBiArgs(hn, argc, tail(args), (idx + 1n), env, state);
    }
  }
}

/**
 * Verifies an expression's inferred gradual type is compatible with its expected return type `exp`
 * (skipping `"__err__"` and deferring `opt:*` narrowing mismatches to `xa-gtyp-check-mod-lim`).
 */
export function xaTypChkRet(expr: unknown, env: unknown, exp: unknown, state: unknown): unknown {
  if (al_equal(exp, 0n)) {
    return true;
  } else {
    const tr = xaTypEval(expr, env, null, state);
    if (al_equal(tr, "__err__")) {
      return true;
    } else if (al_truthy(xaTypCompatP(tr, exp))) {
      return true;
    } else if (al_truthy(xaTypOptDeferP(tr, exp, nth(2n, state)))) {
      return true;
    } else {
      throw new Error(("Type error in " + (head(state) + (": return expected " + (xaTypName(exp) + (", got " + xaTypName(tr)))))));
    }
  }
}

/**
 * Bidirectional call-site checker validating return compatibility, callee/builtin argument types, and
 * recursively checking arguments.
 */
export function xaTypChkCall(hn: unknown, args: unknown, expr: unknown, env: unknown, exp: unknown, rem: unknown, state: unknown): unknown {
  const _nt = xaNtChkMonoCall(hn, args, expr, env, exp, state);
  const ok1 = (al_equal(exp, 0n) ? true : xaTypChkRet(expr, env, exp, state));
  const ok2 = (
    (xaSbHasP(hn, env) === null)
      ? (() => {
        const fhit = xaSbGetVal(hn, nth(1n, state));
        if ((!(fhit === null))) {
          const ptypes = head(fhit);
          if ((al_equal(xaListLen(args), xaListLen(ptypes)) &&
            ((al_truthy(xaRestAnyP(nth(2n, state))) ? xaSbGet((" ?rest:" + hn), nth(2n, state)) : null) === null))) {
            return xaTypChkFnArgs(hn, args, ptypes, env, state);
          } else {
            return true;
          }
        } else if ((xaSbHasP(hn, nth(5n, state)) === null)) {
          return xaTypChkBiArgs(xaBiName(hn), xaListLen(args), args, 0n, env, state);
        } else {
          return true;
        }
      })()
      : true
  );
  if ((al_truthy(ok1) && al_truthy(ok2))) {
    return xaTypChkLoop(xaTypChkPushAll0(args, env, rem), state);
  } else {
    return null;
  }
}

/**
 * Type-checks `__xa_setq` RHS compatibility against both the target variable's declared type and the
 * enclosing expected type.
 */
export function xaTypChkSetq(args: unknown, env: unknown, exp: unknown, rem: unknown, state: unknown): unknown {
  const rhs = (pairp(tail(args)) ? nth(1n, args) : null);
  const trhs = xaTypInferVal(rhs, env, state);
  const tv = ((pairp(args) && symbolp(head(args))) ? xaTypEnvGet(al_str(head(args)), env) : 0n);
  if (((!(al_equal(tv, 0n))) && (!(al_truthy(xaTypCompatP(trhs, tv)))))) {
    throw new Error(("Type error in " + (head(state) + (": setq expected " + (xaTypName(tv) + (", got " + xaTypName(trhs)))))));
  } else if (((!(al_equal(exp, 0n))) && (!(al_truthy(xaTypCompatP(trhs, exp)))))) {
    throw new Error(("Type error in " + (head(state) + (": return expected " + (xaTypName(exp) + (", got " + xaTypName(trhs)))))));
  } else {
    return xaTypChkLoop((pairp(tail(args)) ? cons([rhs, env, 0n], rem) : rem), state);
  }
}

/** Checks short-circuit operands with `f64p` and `(pairp v)` refinements from preceding tests. */
export function xaTypChkShortCircuit(args: unknown, truth: unknown, env: unknown, stk: unknown, state: unknown): unknown {
  if ((args === null)) {
    return stk;
  } else {
    const test = head(args);
    const next = xaTypF64TestEnv(test, truth, env, state);
    const s1 = cons([test, env, 0n], stk);
    if (al_truthy(next)) {
      const nenv = (al_truthy(truth) ? xaTypPairpEnvLoop([test], tail(next), state) : tail(next));
      return xaTypChkShortCircuit(tail(args), truth, nenv, s1, state);
    } else {
      return s1;
    }
  }
}

/** Explicit-stack bidirectional gradual typechecker enforcing declared parameter, builtin, `setq`, and return types. */
export function xaTypChkLoop(stk: unknown, state: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const item = head(stk);
    const rem = tail(stk);
    const expr = head(item);
    const env = nth(1n, item);
    const exp = nth(2n, item);
    if ((pairp(expr) === null)) {
      if ((al_truthy(xaNtChkSymVal(expr, env, nth(2n, state))) &&
        (al_equal(exp, 0n) || al_truthy(xaTypChkRet(expr, env, exp, state))))) {
        return xaTypChkLoop(rem, state);
      } else {
        return null;
      }
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaTypChkLoop(xaTypChkPushAll0(expr, env, rem), state);
      } else {
        switch (hd) {
          case sym("quote"):
          {
            if ((al_equal(exp, 0n) || al_truthy(xaTypChkRet(expr, env, exp, state)))) {
              return xaTypChkLoop(rem, state);
            } else {
              return null;
            }
          }
          case sym("progn"):
          case sym("with-arena"):
          {
            return xaTypChkLoop(xaTypChkPushSeq(args, env, exp, rem), state);
          }
          case sym("let"):
          {
            const res = xaTypChkLetBnds(head(args), env, env, state, rem);
            return xaTypChkLoop(xaTypChkPushSeq(tail(args), head(res), exp, tail(res)), state);
          }
          case sym("let*"):
          {
            const res = xaTypChkLetstarBnds(head(args), env, state, rem);
            return xaTypChkLoop(xaTypChkPushSeq(tail(args), head(res), exp, tail(res)), state);
          }
          case sym("mv-let"):
          {
            const s1 = cons([nth(1n, args), env, 0n], rem);
            const nenv = xaTypEnvShadow(head(args), env);
            return xaTypChkLoop(xaTypChkPushSeq(tail(tail(args)), nenv, exp, s1), state);
          }
          case sym("lambda"):
          {
            if (al_truthy(xaTypChkRet(expr, env, exp, state))) {
              const lh = xaParseLambdaHdr(args);
              const nenv = xaTypEnvShadow(nth(1n, lh), env);
              return xaTypChkLoop(xaTypChkPushAll0(nth(4n, lh), nenv, rem), state);
            } else {
              return null;
            }
          }
          case sym("if"):
          {
            const yes = (pairp(args) ? xaTypF64TestEnv(head(args), true, env, state) : cons(true, env));
            const no = (pairp(args) ? xaTypF64TestEnv(head(args), null, env, state) : cons(true, env));
            const tenv = ((al_truthy(yes) && pairp(args)) ? xaTypPairpEnvLoop([head(args)], tail(yes), state) : (al_truthy(yes) ? tail(yes) : env));
            const eenv = ((al_truthy(no) && pairp(args)) ? xaTypNullElseEnv(head(args), tail(no), state) : (al_truthy(no) ? tail(no) : env));
            const s1 = (al_truthy(no) ? cons([(pairp(tail(tail(args))) ? nth(2n, args) : null), eenv, exp], rem) : rem);
            const s2 = ((al_truthy(yes) && pairp(tail(args))) ? cons([nth(1n, args), tenv, exp], s1) : s1);
            const s3 = (pairp(args) ? cons([head(args), env, 0n], s2) : s2);
            return xaTypChkLoop(s3, state);
          }
          case sym("and"):
          case sym("or"):
          {
            if (al_truthy(xaTypChkRet(expr, env, exp, state))) {
              return xaTypChkLoop(xaTypChkShortCircuit(args, al_eq(hd, sym("and")), env, rem, state), state);
            } else {
              return null;
            }
          }
          case sym("cond"):
          {
            return xaTypChkLoop(xaTypChkCondCls(args, env, exp, rem, state, null), state);
          }
          case sym("case"):
          {
            const s1 = (pairp(args) ? cons([head(args), env, 0n], rem) : rem);
            const s2 = (pairp(tail(args)) ? xaTypChkCaseCls(tail(args), xaNtChkCaseMono(
              head(args),
              tail(args),
              env,
              state,
              xaSymCaseExhMono(head(args), tail(args), env, state)
            ), env, exp, s1) : (al_equal(exp, 0n) ? s1 : cons([null, env, exp], s1)));
            return xaTypChkLoop(s2, state);
          }
          case sym("error"):
          {
            if (((xaSbHasP("error", env) === null) && (xaSbHasP("error", nth(5n, state)) === null))) {
              return xaTypChkLoop(xaTypChkPushAll0(args, env, rem), state);
            } else {
              return xaTypChkCall("error", args, expr, env, exp, rem, state);
            }
          }
          default:
          {
            const hn = al_str(hd);
            if (((al_len(hn) > 0n) && (al_at(hn, 0n) === 95n))) {
              if (al_equal(hn, "__xa_vec_lit")) {
                if (al_truthy(xaTypChkRet(expr, env, exp, state))) {
                  return xaTypChkLoop(rem, state);
                } else {
                  return null;
                }
              } else if (al_equal(hn, "__xa_contract_fail")) {
                return xaTypChkLoop(xaTypChkPushAll0(args, env, rem), state);
              } else if (al_equal(hn, "__xa_uniq")) {
                if (al_truthy(xaMtyMarkerSpec(args))) {
                  if (al_truthy(xaMtyLegacyInnerP(args))) {
                    return xaTypChkLoop(cons([nth(1n, args), env, exp], rem), state);
                  } else {
                    return xaTypChkLoop(rem, state);
                  }
                } else if (al_truthy(xaTrdynMspec(args))) {
                  return xaTypChkLoop(rem, state);
                } else if ((!(xaGtypMfldSpec(args) === null))) {
                  if (al_truthy(xaTypChkRet(expr, env, exp, state))) {
                    return xaTypChkLoop(rem, state);
                  } else {
                    return null;
                  }
                } else if ((pairp(tail(args)) && pairp(tail(tail(args))) && al_truthy(xaCcCopyTagP(nth(2n, args))))) {
                  return xaTypChkLoop(cons([nth(1n, nth(2n, args)), env, exp], rem), state);
                } else if (pairp(tail(args))) {
                  return xaTypChkLoop(cons([nth(1n, args), env, exp], rem), state);
                } else {
                  return xaTypChkLoop(rem, state);
                }
              } else if (al_equal(hn, "__xa_setq")) {
                return xaTypChkSetq(args, env, exp, rem, state);
              } else {
                return xaTypChkCall(hn, args, expr, env, exp, rem, state);
              }
            } else {
              return xaTypChkCall(hn, args, expr, env, exp, rem, state);
            }
          }
        }
      }
    }
  }
}

/**
 * Normalizes a gradual base type to the generic unifier's representation (`nil` for any,
 * `"i64"`/`"f64"`/canonical string, or `("?" inner)` for `"opt:..."`).
 */
export function xaGtypNormBase(t0: unknown): unknown {
  if (((t0 === null) || al_equal(t0, 0n))) {
    return null;
  } else if (al_equal(t0, 1n)) {
    return "i64";
  } else if (stringp(t0)) {
    if (al_equal(t0, "any")) {
      return null;
    } else if ((al_equal(t0, "i64") || al_equal(t0, "fixnum"))) {
      return "i64";
    } else if (al_equal(t0, "int")) {
      return "int";
    } else if ((al_equal(t0, "num") || al_equal(t0, "number"))) {
      return "num";
    } else if (al_equal(t0, "float")) {
      return "f64";
    } else if (al_equal(t0, "boolean")) {
      return "bool";
    } else if (al_equal(t0, "string")) {
      return "str";
    } else if (al_equal(t0, "symbol")) {
      return "sym";
    } else if (al_equal(t0, "vector")) {
      return "vec";
    } else if (al_equal(t0, "pvec")) {
      return "pvec";
    } else if (al_equal(t0, "function")) {
      return "fn";
    } else if (al_truthy(xaTypIsVecnP(t0))) {
      const vk = xaTypVecnKind(t0);
      const vl = xaTypVecnLen(t0);
      if (((!(vl === null)) && (!al_truthy(xaVlinDescSuffixP(xaVecnDescSuffix(t0)))))) {
        return xaGtypMkVn(vk, (al_equal(vk, "vec") ? null : xaVecnPackedElem(vk)), vl);
      } else {
        return vk;
      }
    } else if (al_truthy(xaTypIsTupP(t0))) {
      return "vec";
    } else if (al_truthy(xaTypRecCodeP(t0))) {
      return xaGtrecFromCode(t0);
    } else if (al_truthy(xaTypIsOptP(t0))) {
      const in_ = xaTypOptInner(t0);
      return xaGtypMkOpt((al_equal(in_, 1n) ? "i64" : (al_truthy(xaTypRecCodeP(in_)) ? xaGtrecFromCode(in_) : in_)));
    } else {
      return t0;
    }
  } else if (al_truthy(xaNormOrDescP(t0))) {
    return xaGtypMkOr(xaGtypNormList(tail(t0), null));
  } else if ((pairp(t0) && al_eq(head(t0), sym("opt")) && al_truthy(xaNormOrDescP(tail(t0))))) {
    return xaGtypMkOpt(xaGtypMkOr(xaGtypNormList(tail(tail(t0)), null)));
  } else {
    return null;
  }
}

/**
 * Static type of an integer literal in the generic checker: a 61-bit fixnum is `i64`; a BigInt inside the
 * signed 64-bit range is `"i64b"` (compatible with `i64`, `int`, and `num`, never with non-numeric types or
 * nominal newtypes); anything wider is the exact `int`.
 */
export function xaGtypIntLitType(x: unknown): unknown {
  if (al_truthy(xaFixnumFits(x))) {
    return "i64";
  } else if (((x >= -9223372036854775808n) && (x <= 9223372036854775807n))) {
    return "i64b";
  } else {
    return "int";
  }
}

/**
 * Constructs a normalized nullable generic type `("?" t0)` (or `("?" t0 'inf)` when `inf` is non-nil for
 * inferred branch-join nullability), collapsing `any`, `bool`, `list`, `(list T)`, heterogeneous lists, `nil`, and nested `(? ...)`.
 */
export function xaGtypMkOptK(t0: unknown, inf: unknown): unknown {
  if ((t0 === null)) {
    return null;
  } else if (al_truthy(xaGtypEaP(t0))) {
    return ["ea"];
  } else if (al_truthy(xaGtypJaP(t0))) {
    return xaGtypMkJa([t0, "nil"]);
  } else if (al_equal(t0, "__err__")) {
    return "nil";
  } else if ((al_equal(t0, "bool") || al_equal(t0, "list") || al_equal(t0, "nil"))) {
    return t0;
  } else if ((pairp(t0) && al_equal(head(t0), "?"))) {
    if ((al_truthy(inf) && (!(xaNthSafe(2n, t0) === null)))) {
      return t0;
    } else {
      return ["?", nth(1n, t0)];
    }
  } else if ((pairp(t0) &&
    (al_equal(head(t0), "g") || al_equal(head(t0), "h")) &&
    al_equal(nth(1n, t0), "list"))) {
    return t0;
  } else {
    if (al_truthy(inf)) {
      return ["?", t0, sym("inf")];
    } else {
      return ["?", t0];
    }
  }
}

/** Constructs an explicit normalized nullable generic type `("?" t0)`. */
export function xaGtypMkOpt(t0: unknown): unknown {
  return xaGtypMkOptK(t0, null);
}

/** Tail-recursive structural membership test deduplicating closed-union members. */
export function xaGtypOrMemberP(m: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), m)) {
    return true;
  } else {
    return xaGtypOrMemberP(m, tail(xs));
  }
}

/**
 * Adds one member to a closed-union accumulator `(reversed-members . nullable-flag)`, flattening nested
 * `("or" ...)` and join-synthesized `("ja" ...)`, extracting `"nil"` / `("?" T)` nullability, dropping bottom
 * and duplicates; explicit `("ea")` yields `'ea`, inferred `nil` yields `'any`, and an overflowing `"ja"` yields `'over`.
 */
export function xaGtypOrAdd(m: unknown, acc: unknown): unknown {
  if (al_eq(acc, sym("ea"))) {
    return acc;
  } else if (al_truthy(xaGtypEaP(m))) {
    return sym("ea");
  } else if (al_eq(acc, sym("any"))) {
    return acc;
  } else if ((m === null)) {
    return sym("any");
  } else if (al_eq(acc, sym("over"))) {
    return acc;
  } else if (al_equal(m, "__err__")) {
    return acc;
  } else if (al_equal(m, "nil")) {
    return cons(head(acc), true);
  } else if (al_truthy(xaGtypJaP(m))) {
    if (al_eq(nth(1n, m), sym("over"))) {
      return sym("over");
    } else {
      return xaGtypOrAddList(nth(1n, m), acc);
    }
  } else if ((pairp(m) && al_equal(head(m), "?"))) {
    return xaGtypOrAdd(nth(1n, m), cons(head(acc), true));
  } else if ((pairp(m) && al_equal(head(m), "or"))) {
    return xaGtypOrAddList(nth(1n, m), acc);
  } else if (al_truthy(xaGtypOrMemberP(m, head(acc)))) {
    return acc;
  } else {
    return cons(cons(m, head(acc)), tail(acc));
  }
}

/** Folds a member list into a closed-union accumulator. */
export function xaGtypOrAddList(ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return acc;
  } else {
    return xaGtypOrAddList(tail(ms), xaGtypOrAdd(head(ms), acc));
  }
}

/**
 * Finalizes canonicalized union members into `T`, `("or" ms)` (or `("or" ms 'inf)` when `inf` is non-nil),
 * or their nullable `("?" ...)` wrapper.
 */
export function xaGtypMkOrFinK(rs: unknown, optp: unknown, inf: unknown): unknown {
  if ((rs === null)) {
    if (al_truthy(optp)) {
      return "nil";
    } else {
      return null;
    }
  } else if ((tail(rs) === null)) {
    if (al_truthy(optp)) {
      return xaGtypMkOpt(head(rs));
    } else {
      return head(rs);
    }
  } else {
    const u = (al_truthy(inf) ? ["or", rs, sym("inf")] : ["or", rs]);
    if (al_truthy(optp)) {
      return xaGtypMkOpt(u);
    } else {
      return u;
    }
  }
}

/** Finalizes canonicalized declared union members into `T`, `("or" ms)`, or their nullable `("?" ...)` wrapper. */
export function xaGtypMkOrFin(rs: unknown, optp: unknown): unknown {
  return xaGtypMkOrFinK(rs, optp, null);
}

/**
 * Maximum member count of one canonical closed union; it bounds the member-by-member search the unifier
 * runs for union subtyping.
 */
export function xaGtypOrLim(): unknown {
  return 32n;
}

/** Raises the closed-union member-budget diagnostic, naming the enclosing function when `subst` records `" ?fn"`. */
export function xaGtypOrBudgetErr(subst: unknown): unknown {
  const fn = ((subst === null) ? null : (subst.get(" ?fn") ?? null));
  throw new Error((
  stringp(fn)
    ? ("Type error in " + (fn + ": closed union exceeds the member type budget"))
    : "Type error: closed union exceeds the member type budget"
));
}

/**
 * Constructs the canonical closed-union type of `ms` under `subst`, carrying optional `'inf` provenance and naming
 * the enclosing function on member-budget overflow.
 */
export function xaGtypMkOrKIn(ms: unknown, inf: unknown, subst: unknown): unknown {
  const acc = xaGtypOrAddList(ms, cons(null, null));
  if (al_eq(acc, sym("ea"))) {
    return ["ea"];
  } else if (al_eq(acc, sym("any"))) {
    return null;
  } else if (al_eq(acc, sym("over"))) {
    return xaGtypOrBudgetErr(subst);
  } else {
    const rs = reverse(head(acc));
    if ((xaListLen(rs) > xaGtypOrLim())) {
      return xaGtypOrBudgetErr(subst);
    } else {
      return xaGtypMkOrFinK(rs, tail(acc), inf);
    }
  }
}

/** Constructs the canonical closed-union type of `ms` under `subst` (naming the enclosing function on budget overflow). */
export function xaGtypMkOrIn(ms: unknown, subst: unknown): unknown {
  return xaGtypMkOrKIn(ms, null, subst);
}

/**
 * Constructs the canonical closed-union type of `ms`, carrying the optional `'inf` provenance marker when
 * `inf` is non-nil (for inferred branch joins and narrowed symbol unions).
 */
export function xaGtypMkOrK(ms: unknown, inf: unknown): unknown {
  return xaGtypMkOrKIn(ms, inf, null);
}

/**
 * Constructs the canonical closed-union type of `ms`: flattened, deduplicated, `any`-absorbing, with
 * `"nil"` members hoisted into a surrounding `("?" ...)`.
 */
export function xaGtypMkOr(ms: unknown): unknown {
  return xaGtypMkOrKIn(ms, null, null);
}

/**
 * Tests whether `nil` is a value of some member of a closed union (`"nil"`, `"bool"`, a `list` of any
 * shape, or a nullable `(? T)` member), so `nil` may flow into `(or (list i64) str)` and `(or bool i64)`.
 */
export function xaGtypOrNilOkP(ms: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if ((al_equal(head(ms), "nil") ||
    al_equal(head(ms), "bool") ||
    al_equal(head(ms), "list") ||
    (pairp(head(ms)) && al_equal(head(head(ms)), "?")) ||
    (pairp(head(ms)) &&
      (al_equal(head(head(ms)), "g") || al_equal(head(head(ms)), "h")) &&
      al_equal(nth(1n, head(ms)), "list")))) {
    return true;
  } else {
    return xaGtypOrNilOkP(tail(ms));
  }
}

/**
 * Tests whether any member of a closed union is statically known not to be a vector-like value (including an
 * unrefined or non-vec rigid `("tp" ...)` parameter), so an un-narrowed union never reaches `vec-ref` / `vec-set`.
 */
export function xaGtypOrNonVecP(ms: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if ((pairp(head(ms)) &&
    al_equal(head(head(ms)), "tp") &&
    (!al_truthy(xaGtypVecTpP(head(ms)))) &&
    (!(stringp(xaGtypTpRefKind(head(ms))) && al_truthy(xaTypIsStructP(xaGtypTpRefKind(head(ms)))))))) {
    return true;
  } else if (al_truthy((() => {
    const k = xaGtypMemberKind(head(ms));
    return (al_bool((!(k === null))) && al_bool((xaStrIn(k, "vec", "tuple", "struct") === null)));
  })())) {
    return true;
  } else {
    return xaGtypOrNonVecP(tail(ms));
  }
}

/**
 * Tests whether a dereferenced type term carries no length or index at all (`pid`, `future`, `strbuf`, a function
 * value), so `len` / `vec-len` / `at` never silently report `i64` for a value that traps at runtime.
 */
export function xaGtypNoLenP(t0: unknown): unknown {
  return (
    al_equal(t0, "pid")
      ? true
      : (
        al_equal(t0, "future")
          ? true
          : (
            al_equal(t0, "strbuf")
              ? true
              : (
                (pairp(t0) && al_equal(head(t0), "fn"))
                  ? true
                  : (
                    pairp(t0)
                      ? (
                        (al_equal(head(t0), "g") || al_equal(head(t0), "m"))
                          ? xaStrIn(nth(1n, t0), "pid", "future")
                          : null
                      )
                      : null
                  )
              )
          )
      )
  );
}

/**
 * Tests whether any member of a closed union carries no length or index, so an un-narrowed union never
 * reaches `len` / `at`.
 */
export function xaGtypOrNonLenP(ms: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if (al_truthy((() => {
    const k = xaGtypMemberKind(head(ms));
    return (
      al_bool((!(k === null))) &&
      al_bool((xaStrIn(
        k,
        "str",
        "vec",
        "tuple",
        "struct",
        "map",
        "pvec",
        "list",
        "pair",
        "slice",
        "i64-vec",
        "f64-vec",
        "f32-vec",
        "i32-vec",
        "u8-vec",
        "nil"
      ) === null))
    );
  })())) {
    return true;
  } else {
    return xaGtypOrNonLenP(tail(ms));
  }
}

/**
 * Tests whether any member of a closed union is a value the runtime `at` never indexes: besides the members
 * `xa-gtyp-or-non-len-p` rejects, a map (`at` traps; use `get`) or a persistent vector (use `pvec-ref`).
 */
export function xaGtypOrNonIdxP(ms: unknown): unknown {
  if ((ms === null)) {
    return null;
  } else if ((pairp(head(ms)) &&
    al_equal(head(head(ms)), "tp") &&
    (!(al_truthy(xaStrIn(
      xaGtypTpRefKind(head(ms)),
      "vec",
      "str",
      "pair",
      "nil",
      "slice",
      "i64-vec",
      "f64-vec",
      "f32-vec",
      "i32-vec",
      "u8-vec"
    )))) &&
    (!(stringp(xaGtypTpRefKind(head(ms))) && al_truthy(xaTypIsStructP(xaGtypTpRefKind(head(ms)))))))) {
    return true;
  } else if (al_truthy((() => {
    const k = xaGtypMemberKind(head(ms));
    return (
      al_bool((!(k === null))) &&
      al_bool((xaStrIn(
        k,
        "str",
        "vec",
        "tuple",
        "struct",
        "list",
        "pair",
        "slice",
        "i64-vec",
        "f64-vec",
        "f32-vec",
        "i32-vec",
        "u8-vec",
        "nil"
      ) === null))
    );
  })())) {
    return true;
  } else {
    return xaGtypOrNonIdxP(tail(ms));
  }
}

/** Recognizes the canonical closed-union generic type term `("or" (m1 m2 ...))`. */
export function xaGtypOrP(tp: unknown): unknown {
  return (pairp(tp) && (al_equal(head(tp), "or") && pairp(nth(1n, tp))));
}

/** Constructs a 3-elem `("fn" ps r)` when effect is unconstrained (`nil`) or a 4-elem `("fn" ps r eff)` otherwise. */
export function xaGtypMkFn(fps: unknown, fret: unknown, eff: unknown): unknown {
  if ((eff === null)) {
    return ["fn", fps, fret];
  } else {
    return ["fn", fps, fret, eff];
  }
}

/** Returns the optional 4th effect slot `("eff" mask evars)` of a function type term, or `nil` if unconstrained. */
export function xaGtypFnEff(ft: unknown): unknown {
  if ((pairp(ft) && al_equal(head(ft), "fn"))) {
    return xaNthSafe(3n, ft);
  } else {
    return null;
  }
}

/** Formats a parsed effect `("eff" mask evars)` into readable surface syntax (`()`, `!io`, `!e`, `(!io !e)`). */
export function xaGtypFmtEffItems(cs: unknown, evs: unknown, acc: unknown): unknown {
  if ((!(cs === null))) {
    return xaGtypFmtEffItems(tail(cs), evs, cons(("!" + head(cs)), acc));
  } else if ((!(evs === null))) {
    const ev = head(evs);
    return xaGtypFmtEffItems(null, tail(evs), cons((stringp(ev) ? ("!" + ev) : "!e?"), acc));
  } else {
    return reverse(acc);
  }
}

/** Joins a non-empty list of formatted effect tokens with spaces inside parentheses. */
export function xaGtypFmtEffJoin(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return (acc + ")");
  } else {
    const sep = (al_equal(al_len(acc), 1n) ? "" : " ");
    return xaGtypFmtEffJoin(tail(xs), (acc + (sep + head(xs))));
  }
}

/** Pretty-prints an effect term `("eff" mask evars)` for type and capability diagnostics (formatting `nil` as `"dynamic"`). */
export function xaGtypFmtEff(eff: unknown): unknown {
  if ((eff === null)) {
    return "dynamic";
  } else {
    const mask = nth(1n, eff);
    const evs = nth(2n, eff);
    const cs = (al_equal(mask, 0n) ? null : xaMaskToCaps(mask));
    const items = xaGtypFmtEffItems(cs, evs, null);
    if ((items === null)) {
      return "()";
    } else if ((tail(items) === null)) {
      return head(items);
    } else {
      return xaGtypFmtEffJoin(items, "(");
    }
  }
}

/**
 * Generic-unifier term of an effect used as a type argument: a concrete capability (or `!pure`) becomes a
 * closed `("eff" mask ())`, and an effect variable resolves through `tmap` so an instantiated
 * effect-parameterized type substitutes the effect its use site supplied, else it stays rigid.
 */
export function xaGtypEffTerm(x: unknown, tmap: unknown): unknown {
  if (al_truthy(xaEffListTargP(x))) {
    const eff = xaParseFnTypeEff(x, null, null);
    const _chk = xaGtypChkEffVarNames(nth(2n, eff));
    return xaGtypSubstEff(eff, tmap);
  } else {
    const nm = xaEffTokenName(x);
    if (al_eq(nm, sym("cap"))) {
      return xaParseFnTypeEff(x, null, null);
    } else {
      const hit = xaAvlGet(("!" + nm), tmap);
      if (((!(hit === null)) && pairp(tail(hit)) && al_equal(head(tail(hit)), "eff"))) {
        return tail(hit);
      } else {
        return ["eff", 0n, [nm]];
      }
    }
  }
}

/** Tests whether an effect variable token (string or `("euv" id)`) already appears in `xs`. */
export function xaGtypEffVarMemP(v: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(v, head(xs))) {
    return true;
  } else {
    return xaGtypEffVarMemP(v, tail(xs));
  }
}

/** Prepends each effect variable of `xs` not already present in `acc`, keeping substituted effect sets duplicate-free. */
export function xaGtypEffAddUniq(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if (al_truthy(xaGtypEffVarMemP(head(xs), acc))) {
    return xaGtypEffAddUniq(tail(xs), acc);
  } else {
    return xaGtypEffAddUniq(tail(xs), cons(head(xs), acc));
  }
}

/**
 * Substitutes effect parameters bound in `tmap` into a parsed `("eff" mask evars)` term, so a field such as
 * `(fn (A) R !e)` of `(Router !io)` is read back with `!io` instead of the formal `!e`.
 */
export function xaGtypSubstEff(eff: unknown, tmap: unknown): unknown {
  if (((eff === null) || (tmap === null) || (nth(2n, eff) === null))) {
    return eff;
  } else {
    return xaGtypSubstEffLoop(nth(2n, eff), tmap, nth(1n, eff), null);
  }
}

/**
 * Tail-recursive worker of `xa-gtyp-subst-eff` folding each formal effect variable into the substituted
 * capability mask and deduplicated residual effect-variable list.
 */
export function xaGtypSubstEffLoop(evs: unknown, tmap: unknown, mask: unknown, acc: unknown): unknown {
  if ((evs === null)) {
    return ["eff", mask, reverse(acc)];
  } else {
    const ev = head(evs);
    const hit = (stringp(ev) ? xaAvlGet(("!" + ev), tmap) : null);
    if (((!(hit === null)) && pairp(tail(hit)) && al_equal(head(tail(hit)), "eff"))) {
      return xaGtypSubstEffLoop(tail(evs), tmap, (mask | nth(1n, tail(hit))), xaGtypEffAddUniq(nth(2n, tail(hit)), acc));
    } else {
      return xaGtypSubstEffLoop(tail(evs), tmap, mask, (al_truthy(xaGtypEffVarMemP(ev, acc)) ? acc : cons(ev, acc)));
    }
  }
}

/**
 * Rejects `!unique` and any other reserved word used as an effect VARIABLE. `!unique` reads as a
 * uniqueness annotation everywhere else in the surface syntax, so binding it as an effect parameter
 * would make `(Bad !unique)` mean two different things in two different passes.
 */
export function xaGtypChkEffVarName(nm: unknown): unknown {
  if (al_equal(nm, "unique")) {
    throw new Error("Type error: !unique is not a valid effect variable");
  } else {
    return true;
  }
}

/** Validates every effect variable name in an effect-list type argument against `xa-gtyp-chk-eff-var-name`. */
export function xaGtypChkEffVarNames(evs: unknown): unknown {
  if ((evs === null)) {
    return true;
  } else {
    const _c = xaGtypChkEffVarName(head(evs));
    return xaGtypChkEffVarNames(tail(evs));
  }
}

/**
 * Raises the kind mismatch between a declared type parameter and the argument written at a use site:
 * an effect parameter (`!e`) demands an effect argument (`!io`, `!pure`, `!e2`) and a type parameter
 * demands a type, because the two live in different kinds and are substituted by different machinery.
 */
export function xaGtypKindErr(hs: unknown, param: unknown, arg: unknown, wantEff: unknown): unknown {
  throw new Error(("Type error: Type " + (hs + ((al_truthy(wantEff) ? " expects an effect argument for " : " expects a type argument for ") + (param + (", got " + al_str(arg)))))));
}

/**
 * Checks every written type argument of a parameterized nominal type against its declared parameter's
 * kind. `params` keeps declaration order with effect parameters marked by their `!` prefix; a `nil`
 * `params` (a builtin container, or a type whose header is not recorded) admits no effect argument at all.
 */
export function xaGtypChkTargKinds(hs: unknown, params: unknown, args: unknown): unknown {
  if ((args === null)) {
    return true;
  } else {
    const p = (pairp(params) ? head(params) : null);
    const pstr = (stringp(p) ? p : "");
    const wantEff = (al_bool((al_len(pstr) > 0n)) && al_equal(al_at(pstr, 0n), 33n));
    const got = (al_truthy(xaEffListTargP(head(args))) ? sym("cap") : xaEffTokenName(head(args)));
    if ((al_truthy(wantEff) && (got === null))) {
      return xaGtypKindErr(hs, pstr, head(args), true);
    } else if (((wantEff === null) && (!(got === null)))) {
      return xaGtypKindErr(hs, (al_equal(pstr, "") ? "this position" : pstr), head(args), null);
    } else {
      return xaGtypChkTargKinds(hs, (pairp(params) ? tail(params) : null), tail(args));
    }
  }
}

/**
 * Primitive or declared type a bare type symbol names in the generic pass. A `num` or `number` the program
 * declares a struct, ADT or alias for resolves to that declaration; every other name keeps `xa-norm-sym-type`.
 */
export function xaGtypSymType(low: unknown, st0: unknown): unknown {
  if ((!(xaNtCodeOfRaw(stringToSymbol(low), st0) === null))) {
    return xaNtNormCode(stringToSymbol(low), st0);
  } else if ((al_truthy(xaNumPrimNameP(low)) && al_truthy(xaTdeclAnyP(low, st0)))) {
    return ("struct:" + low);
  } else {
    return xaNormSymType(low);
  }
}

/**
 * Explicit-stack evaluator instantiating a raw surface type expression into a generic-unifier term (`"tp"`,
 * `"uv"`, `"g"`, `"?"`, `"values"`, `"fn"`, or base string). A bare name resolves to its `tmap` binding, else
 * to a declared nullary type, else to an implicit module-wide type parameter, else to a builtin or struct name; in
 * a type argument slot its generic type uses as a vector length or row, a shadowed implicit parameter stays itself.
 */
export function xaGtypRawEval(rawt: unknown, tmap: unknown, st0: unknown, kstk: unknown): unknown {
  if (((rawt === null) || al_equal(rawt, 0n))) {
    return xaGtypRawCont(null, tmap, st0, kstk);
  } else if (al_equal(rawt, 1n)) {
    return xaGtypRawCont("i64", tmap, st0, kstk);
  } else if ((!(xaEffTokenName(rawt) === null))) {
    const _evn = xaGtypChkEffVarName(xaEffTokenName(rawt));
    return xaGtypRawCont(xaGtypEffTerm(rawt, tmap), tmap, st0, kstk);
  } else if (al_truthy(xaEffListTargP(rawt))) {
    return xaGtypRawCont(xaGtypEffTerm(rawt, tmap), tmap, st0, kstk);
  } else if ((!(xaVecnParse(rawt) === null))) {
    const pr = xaVecnParse(rawt);
    const vn = xaVecnRawLen(pr, rawt, tmap, st0);
    const vk = nth(0n, pr);
    if (al_equal(vk, "vec")) {
      return xaGtypRawEval(nth(1n, pr), tmap, st0, cons([10n, vk, vn], kstk));
    } else {
      return xaGtypRawCont(xaGtypMkVn(vk, xaVecnPackedElem(vk), vn), tmap, st0, kstk);
    }
  } else if ((al_truthy(xaNtNtuP(rawt)) || al_truthy(xaNtNtbP(rawt)))) {
    return xaGtypRawEval(nth(1n, rawt), tmap, st0, kstk);
  } else if (al_truthy(xaBorTypeP(rawt))) {
    return xaGtypRawEval(xaBorErase(rawt), tmap, st0, kstk);
  } else if (al_truthy(xaRecTypeP(rawt))) {
    return xaGtrecRawStart(rawt, tmap, st0, kstk);
  } else if (al_truthy(xaTypeIsUniqueP(rawt))) {
    const ubase = xaTypeUniqueBase(rawt);
    if ((pairp(rawt) && pairp(tail(rawt)))) {
      const args = tail(rawt);
      return xaGtypRawEval(head(args), tmap, st0, cons([0n, ubase, null, tail(args)], kstk));
    } else {
      return xaGtypRawCont(xaGtypNormBase(ubase), tmap, st0, kstk);
    }
  } else if (stringp(rawt)) {
    return xaGtypRawCont((al_equal(rawt, "any") ? ["ea"] : xaGtypNormBase(rawt)), tmap, st0, kstk);
  } else if (symbolp(rawt)) {
    const low = stringDowncase(al_str(rawt));
    const thit = xaAvlGet(low, tmap);
    if ((!(thit === null))) {
      return xaGtypRawCont(tail(thit), tmap, st0, kstk);
    } else if (al_equal(low, "any")) {
      return xaGtypRawCont(["ea"], tmap, st0, kstk);
    } else {
      const alltp = xaSbGetVal(" ?all_tparams", st0);
      if ((xaSbHasP(low, alltp) === null)) {
        return xaGtypRawCont(xaGtypNormBase(xaGtypSymType(low, st0)), tmap, st0, kstk);
      } else if ((xaTparamShadowedP(low, st0, true) === null)) {
        return xaGtypRawCont(["tp", low], tmap, st0, kstk);
      } else if (al_truthy(xaGtypLrSlotP(kstk, st0))) {
        return xaGtypRawCont(xaGtypLrTerm(low, tmap), tmap, st0, kstk);
      } else {
        return xaGtypRawCont(xaGtypNormBase(xaGtypSymType(low, st0)), tmap, st0, kstk);
      }
    }
  } else if ((pairp(rawt) && symbolp(head(rawt)))) {
    const hs = stringDowncase(al_str(head(rawt)));
    const tm = xaSbGetVal((" ?typmeta:" + hs), st0);
    if (((!(tm === null)) && (nth(0n, tm) > 0n))) {
      const args = tail(rawt);
      if ((args === null)) {
        return xaGtypRawCont(("struct:" + hs), tmap, st0, kstk);
      } else {
        const _kc = xaGtypChkTargKinds(hs, nth(1n, tm), args);
        return xaGtypRawEval(head(args), tmap, st0, cons([0n, hs, null, tail(args)], kstk));
      }
    } else if ((al_equal(hs, "vec") ||
      al_equal(hs, "list") ||
      al_equal(hs, "pvec") ||
      al_equal(hs, "map") ||
      al_equal(hs, "pair") ||
      al_equal(hs, "tuple") ||
      al_equal(hs, "pid") ||
      al_equal(hs, "future"))) {
      const args = tail(rawt);
      if ((args === null)) {
        return xaGtypRawCont(hs, tmap, st0, kstk);
      } else {
        const _kc = xaGtypChkTargKinds(hs, null, args);
        return xaGtypRawEval(head(args), tmap, st0, cons([0n, hs, null, tail(args)], kstk));
      }
    } else if (al_equal(hs, "or")) {
      const args = xaOrNilMembersAsType(tail(rawt), null);
      if ((args === null)) {
        return xaGtypRawCont(null, tmap, st0, kstk);
      } else if ((tail(args) === null)) {
        return xaGtypRawEval(head(args), tmap, st0, kstk);
      } else {
        return xaGtypRawEval(head(args), tmap, st0, cons([5n, null, tail(args)], kstk));
      }
    } else if (al_truthy(xaSymTypeQuoteP(rawt))) {
      return xaGtypRawCont(xaSymTypeQuoteNorm(rawt), tmap, st0, kstk);
    } else if (al_equal(hs, "?")) {
      if (pairp(tail(rawt))) {
        return xaGtypRawEval(nth(1n, rawt), tmap, st0, cons([4n], kstk));
      } else {
        return xaGtypRawCont(null, tmap, st0, kstk);
      }
    } else if (al_equal(hs, "fn")) {
      const args = tail(rawt);
      const alen = xaListLen(args);
      if (((al_equal(alen, 2n) || al_equal(alen, 3n)) && al_truthy(xaProperListP(head(args))))) {
        const fps = head(args);
        const fret = nth(1n, args);
        const feff = (al_equal(alen, 3n) ? xaGtypSubstEff(xaParseFnTypeEff(nth(2n, args), null, null), tmap) : null);
        if ((fps === null)) {
          return xaGtypRawEval(fret, tmap, st0, cons([2n, null, feff], kstk));
        } else {
          return xaGtypRawEval(head(fps), tmap, st0, cons([1n, null, tail(fps), fret, feff], kstk));
        }
      } else {
        return xaGtypRawCont("fn", tmap, st0, kstk);
      }
    } else if (al_equal(hs, "values")) {
      const args = tail(rawt);
      if ((args === null)) {
        return xaGtypRawCont(null, tmap, st0, kstk);
      } else if ((tail(args) === null)) {
        return xaGtypRawEval(head(args), tmap, st0, kstk);
      } else {
        return xaGtypRawEval(head(args), tmap, st0, cons([3n, null, tail(args)], kstk));
      }
    } else if ((al_equal(hs, "struct") && pairp(tail(rawt)) && symbolp(nth(1n, rawt)))) {
      return xaGtypRawCont(("struct:" + stringDowncase(al_str(nth(1n, rawt)))), tmap, st0, kstk);
    } else {
      const args = tail(rawt);
      if ((args === null)) {
        return xaGtypRawCont(("struct:" + hs), tmap, st0, kstk);
      } else {
        return xaGtypRawEval(head(args), tmap, st0, cons([0n, hs, null, tail(args)], kstk));
      }
    }
  } else {
    return xaGtypRawCont(null, tmap, st0, kstk);
  }
}

/** Continuation step of `xa-gtyp-raw-eval` assembling `("g" ...)`, `("fn" ...)`, `("values" ...)`, and `("?" ...)` terms. */
export function xaGtypRawCont(val: unknown, tmap: unknown, st0: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      const ndone = cons(val, nth(2n, fr));
      const todo = nth(3n, fr);
      if ((todo === null)) {
        return xaGtypRawCont(["g", nth(1n, fr), reverse(ndone)], tmap, st0, rem);
      } else {
        return xaGtypRawEval(head(todo), tmap, st0, cons([0n, nth(1n, fr), ndone, tail(todo)], rem));
      }
    } else if (al_equal(kind, 1n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaGtypRawEval(nth(3n, fr), tmap, st0, cons([2n, reverse(ndone), nth(4n, fr)], rem));
      } else {
        return xaGtypRawEval(head(todo), tmap, st0, cons([1n, ndone, tail(todo), nth(3n, fr), nth(4n, fr)], rem));
      }
    } else if (al_equal(kind, 2n)) {
      return xaGtypRawCont(xaGtypMkFn(nth(1n, fr), val, nth(2n, fr)), tmap, st0, rem);
    } else if (al_equal(kind, 3n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaGtypRawCont(["values", reverse(ndone), true], tmap, st0, rem);
      } else {
        return xaGtypRawEval(head(todo), tmap, st0, cons([3n, ndone, tail(todo)], rem));
      }
    } else if (al_equal(kind, 5n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaGtypRawCont(xaGtypMkOr(reverse(ndone)), tmap, st0, rem);
      } else {
        return xaGtypRawEval(head(todo), tmap, st0, cons([5n, ndone, tail(todo)], rem));
      }
    } else if (al_equal(kind, 10n)) {
      return xaGtypRawCont(xaGtypMkVn(nth(1n, fr), val, nth(2n, fr)), tmap, st0, rem);
    } else if (al_equal(kind, 11n)) {
      return xaGtrecRawCont(val, tmap, st0, fr, rem);
    } else {
      return xaGtypRawCont(xaGtypMkOpt(val), tmap, st0, rem);
    }
  }
}

/** Builds a rigid skolem substitution map (`tp -> ("tp" tp)`) for checking a generic function's own body. */
export function xaGtypSkolemTmap(tps: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return acc;
  } else {
    return xaGtypSkolemTmap(tail(tps), xaAvlPut(head(tps), ["tp", head(tps)], acc));
  }
}

/**
 * Rigid map of the plain (non-effect) parameters of type metadata `tm` (` ?typmeta:<n>`) for reading the raw field
 * types of an instance whose arguments are unknown: each stays the declaration's own parameter even where a declared
 * nullary type shares its name. Nil for a non-generic declaration.
 */
export function xaGtypTmOwnTmap(tm: unknown): unknown {
  const tps = (((tm === null) || (pairp(nth(1n, tm)) === null)) ? null : xaNtPlainTps(nth(1n, tm), null));
  if ((tps === null)) {
    return null;
  } else {
    return xaGtypSkolemTmap(tps, null);
  }
}

/** Instantiates a list of raw surface type expressions under a type-parameter substitution map `tmap`. */
export function xaGtypRawList(xs: unknown, tmap: unknown, st0: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaGtypRawList(tail(xs), tmap, st0, cons(xaGtypRawEval(head(xs), tmap, st0, null), acc));
  }
}

/** Zips formal generic type-parameter names with concrete type arguments into an AVL substitution map. */
export function xaGtypBindTmap(tps: unknown, targs: unknown, tmap: unknown): unknown {
  if (((tps === null) || (targs === null))) {
    return tmap;
  } else {
    return xaGtypBindTmap(tail(tps), tail(targs), xaAvlPut(head(tps), head(targs), tmap));
  }
}

/**
 * Allocates fresh unification variables `("uv" id)` for every generic type parameter referenced in a signature.
 * With the module's `st0` (an implicit module-wide parameter set), a name a declared nullary type shadows stays
 * that type in a type-name position (`xa-tparam-shadowed-p`), but a vector length or record row variable spelled
 * with it is still the implicit parameter and gets its variable under `xa-gtyp-lr-key`; `stk` is then the signature
 * `(rawps rawret)`. A nil `st0` marks `alltp` as the signature's own header scope.
 */
export function xaGtypFreshTmapLoop(stk: unknown, alltp: unknown, tmap: unknown, gid: unknown, st0: unknown): unknown {
  return xaGtypFreshTmapWalk(stk, alltp, tmap, gid, st0, stk, null);
}

/**
 * Worker of `xa-gtyp-fresh-tmap-loop`: `shd` collects the shadowed names met in `sig`, which then binds those it uses
 * as lengths or rows (`xa-gtyp-fresh-lr-loop`).
 */
export function xaGtypFreshTmapWalk(stk: unknown, alltp: unknown, tmap: unknown, gid: unknown, st0: unknown, sig: unknown, shd: unknown): unknown {
  if (((alltp === null) || (stk === null))) {
    if ((shd === null)) {
      return cons(tmap, gid);
    } else {
      return xaGtypFreshLrLoop(xaGtypLrRoots(sig), shd, tmap, gid, st0);
    }
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      const low = stringDowncase(al_str(x));
      if (((xaSbHasP(low, alltp) === null) || (!(xaSbHasP(low, tmap) === null)))) {
        return xaGtypFreshTmapWalk(rem, alltp, tmap, gid, st0, sig, shd);
      } else if (((st0 === null) || (xaTparamShadowedP(low, st0, true) === null))) {
        return xaGtypFreshTmapWalk(rem, alltp, xaAvlPut(low, ["uv", gid], tmap), (gid + 1n), st0, sig, shd);
      } else {
        return xaGtypFreshTmapWalk(rem, alltp, tmap, gid, st0, sig, xaAvlPut(low, true, shd));
      }
    } else if (pairp(x)) {
      return xaGtypFreshTmapWalk(cons(head(x), cons(tail(x), rem)), alltp, tmap, gid, st0, sig, shd);
    } else {
      return xaGtypFreshTmapWalk(rem, alltp, tmap, gid, st0, sig, shd);
    }
  }
}

/**
 * `tmap` key of an implicit parameter used as a vector length or record row variable while a declared nullary type
 * of the same name shadows it in type-name positions, so the two meanings of one spelling never share an entry.
 */
export function xaGtypLrKey(nm: unknown): unknown {
  return (" ?lr:" + nm);
}

/** Name a `tmap` key spells: the parameter inside an `xa-gtyp-lr-key`, else the key itself. */
export function xaGtypLrPlain(k: unknown): unknown {
  if ((stringp(k) && (al_len(k) > 5n) && al_truthy(stringEqAt(k, 0n, " ?lr:")))) {
    return al_sub(k, 5n, al_len(k));
  } else {
    return k;
  }
}

/**
 * Binding `(t . term)` of length or row variable `nm` in `tmap`: its own entry (a header parameter, or an implicit
 * one no declared type shadows), else its `xa-gtyp-lr-key` entry, else nil.
 */
export function xaGtypLrGet(nm: unknown, tmap: unknown): unknown {
  const hit = xaAvlGet(nm, tmap);
  if (((!(hit === null)) || (tmap === null) || (stringp(nm) === null))) {
    return hit;
  } else {
    return xaAvlGet(xaGtypLrKey(nm), tmap);
  }
}

/** `xa-gtyp-lr-plain` of every key in `ks`, in order. */
export function xaGtypLrPlainList(ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    return xaGtypLrPlainList(tail(ks), cons(xaGtypLrPlain(head(ks)), acc));
  }
}

/** Role-scan worklist (`xa-vecn-roles-push`) of a signature `(rawps rawret)`: each parameter type, then the result. */
export function xaGtypLrRoots(sig: unknown): unknown {
  return xaVecnRolesPushArgs(head(sig), (pairp(tail(sig)) ? [cons(nth(1n, sig), null)] : null));
}

/**
 * Gives each name of `shd` that the role-scan worklist `stk` meets as a vector length or a record row variable a
 * fresh variable under its `xa-gtyp-lr-key`. Returns `(tmap . gid)`.
 */
export function xaGtypFreshLrLoop(stk: unknown, shd: unknown, tmap: unknown, gid: unknown, st0: unknown): unknown {
  if ((stk === null)) {
    return cons(tmap, gid);
  } else {
    const it = head(stk);
    const typ = head(it);
    const rem = tail(stk);
    if (((!(tail(it) === null)) && symbolp(typ) && (!(typ === null)))) {
      const low = stringDowncase(al_str(typ));
      const k = xaGtypLrKey(low);
      if (((!(xaSbHasP(low, shd) === null)) && (xaSbHasP(k, tmap) === null))) {
        return xaGtypFreshLrLoop(rem, shd, xaAvlPut(k, ["uv", gid], tmap), (gid + 1n), st0);
      } else {
        return xaGtypFreshLrLoop(rem, shd, tmap, gid, st0);
      }
    } else if ((pairp(typ) && al_truthy(xaProperListP(typ)))) {
      return xaGtypFreshLrLoop(xaGtypLrPush(typ, rem, st0), shd, tmap, gid, st0);
    } else {
      return xaGtypFreshLrLoop(rem, shd, tmap, gid, st0);
    }
  }
}

/**
 * `xa-vecn-roles-push` of `typ`, except that each argument of a generic declared type application is pushed in the
 * role its parameter has inside that declaration (`xa-gtyp-tparam-role`).
 */
export function xaGtypLrPush(typ: unknown, rem: unknown, st0: unknown): unknown {
  if ((xaGtypGenAppTm(typ, st0) === null)) {
    return xaVecnRolesPush(typ, rem);
  } else {
    return xaGtypLrPushTargs(stringDowncase(al_str(head(typ))), tail(typ), 0n, st0, rem);
  }
}

/**
 * Type metadata (` ?typmeta:<name>`) of `typ` when it applies a declared generic struct, ADT or newtype, else nil
 * (a length-indexed vector, a record, a builtin container, or a non-generic head).
 */
export function xaGtypGenAppTm(typ: unknown, st0: unknown): unknown {
  const h = head(typ);
  const hs = ((symbolp(h) && (!(h === null))) ? stringDowncase(al_str(h)) : null);
  const tm = ((hs === null) ? null : xaSbGetVal((" ?typmeta:" + hs), st0));
  if (((tm === null) ||
    (!(nth(0n, tm) > 0n)) ||
    (!(xaVecnParse(typ) === null)) ||
    al_truthy(xaRecTypeP(typ)))) {
    return null;
  } else {
    return tm;
  }
}

/** Pushes the type arguments `args` of generic type `hs`, from parameter index `idx` on, each in its parameter's role. */
export function xaGtypLrPushTargs(hs: unknown, args: unknown, idx: unknown, st0: unknown, rem: unknown): unknown {
  if ((pairp(args) === null)) {
    return rem;
  } else {
    return xaGtypLrPushTargs(hs, tail(args), (idx + 1n), st0, cons(cons(head(args), xaGtypTparamRole(hs, idx, st0)), rem));
  }
}

/**
 * Role of the `idx`-th parameter of declared generic type `hs` inside its own definition: t when it only names vector
 * lengths, `row` when it only names record row variables, else nil (a value type, or no such parameter). Passing it
 * as an argument of a declared generic type counts as that type's own parameter's uses, followed transitively
 * (`xa-gtyp-trole-loop`), so nested and self- or mutually recursive length- or row-indexed types keep the role.
 */
export function xaGtypTparamRole(hs: unknown, idx: unknown, st0: unknown): unknown {
  const tm = xaSbGetVal((" ?typmeta:" + hs), st0);
  const p = (((tm === null) || (!(nth(0n, tm) > 0n))) ? null : xaNthSafe(idx, nth(1n, tm)));
  if ((stringp(p) === null)) {
    return null;
  } else {
    return xaGtypTroleLoop([cons(p, xaGtypTmRoleItems(tm))], xaAvlPut(xaGtypTroleKey(hs, idx), true, null), st0, null, null, null);
  }
}

/** Role-scan items (`xa-vecn-roles-push`) of the raw field types of type metadata `tm`, every variant's for an ADT. */
export function xaGtypTmRoleItems(tm: unknown): unknown {
  return xaVecnRolesPushArgs(
    (al_truthy(nth(3n, tm)) ? xaDataVarsRawTypes(nth(2n, tm), null) : nth(2n, tm)),
    null
  );
}

/** Visited-set key of the `idx`-th parameter of declared generic type `hs` in `xa-gtyp-trole-loop`. */
export function xaGtypTroleKey(hs: unknown, idx: unknown): unknown {
  return (hs + (" " + al_str(idx)));
}

/**
 * Explicit-stack worker of `xa-gtyp-tparam-role`. Each frame `(p . items)` scans role-scan items `(typ . role)` of one
 * declaration for uses of its parameter `p`, accumulating length (`ln`), row (`rw`) and value (`vl`) uses; `vis` holds
 * the `(type, index)` parameters already opened, so a recursive type ends. A value use settles the role at nil.
 */
export function xaGtypTroleLoop(frs: unknown, vis: unknown, st0: unknown, ln: unknown, rw: unknown, vl: unknown): unknown {
  if (((frs === null) || al_truthy(vl))) {
    if (al_truthy(vl)) {
      return null;
    } else if (al_truthy(ln)) {
      return true;
    } else if (al_truthy(rw)) {
      return sym("row");
    } else {
      return null;
    }
  } else if ((tail(head(frs)) === null)) {
    return xaGtypTroleLoop(tail(frs), vis, st0, ln, rw, vl);
  } else {
    const p = head(head(frs));
    const it = head(tail(head(frs)));
    const typ = head(it);
    const role = tail(it);
    const frs1 = cons(cons(p, tail(tail(head(frs)))), tail(frs));
    if ((al_eq(role, sym("row")) && symbolp(typ))) {
      return xaGtypTroleLoop(frs1, vis, st0, ln, (al_truthy(rw) ? rw : al_equal(stringDowncase(al_str(typ)), p)), vl);
    } else if ((al_truthy(role) && symbolp(typ))) {
      return xaGtypTroleLoop(frs1, vis, st0, (al_truthy(ln) ? ln : al_equal(xaVecnLenSymName(typ), p)), rw, vl);
    } else if (symbolp(typ)) {
      return xaGtypTroleLoop(frs1, vis, st0, ln, rw, al_equal(stringDowncase(al_str(typ)), p));
    } else if ((pairp(typ) && al_truthy(xaProperListP(typ)))) {
      const tm = xaGtypGenAppTm(typ, st0);
      if ((tm === null)) {
        return xaGtypTroleLoop(cons(cons(p, xaVecnRolesPush(typ, tail(head(frs1)))), tail(frs1)), vis, st0, ln, rw, vl);
      } else {
        return xaGtypTroleTargs(stringDowncase(al_str(head(typ))), tm, tail(typ), 0n, frs1, vis, st0, ln, rw, vl);
      }
    } else {
      return xaGtypTroleLoop(frs1, vis, st0, ln, rw, vl);
    }
  }
}

/**
 * Scans the arguments `args` of a declared generic application `hs` (metadata `tm`) from parameter index `idx` on, for
 * the parameter `p` of the top frame of `frs`. An argument spelling exactly `p` opens a frame below the top one for
 * `hs`'s own parameter at that index, once per `vis` entry; every other argument is pushed in value position.
 */
export function xaGtypTroleTargs(hs: unknown, tm: unknown, args: unknown, idx: unknown, frs: unknown, vis: unknown, st0: unknown, ln: unknown, rw: unknown, vl: unknown): unknown {
  if ((pairp(args) === null)) {
    return xaGtypTroleLoop(frs, vis, st0, ln, rw, vl);
  } else {
    const a = head(args);
    const top = head(frs);
    const q = xaNthSafe(idx, nth(1n, tm));
    const k = xaGtypTroleKey(hs, idx);
    if (((a === null) ||
      (symbolp(a) === null) ||
      (stringp(q) === null) ||
      (al_equal(stringDowncase(al_str(a)), head(top)) === null))) {
      return xaGtypTroleTargs(hs, tm, tail(args), (idx + 1n), cons(cons(head(top), cons(cons(a, null), tail(top))), tail(frs)), vis, st0, ln, rw, vl);
    } else if ((!(xaSbHasP(k, vis) === null))) {
      return xaGtypTroleTargs(hs, tm, tail(args), (idx + 1n), frs, vis, st0, ln, rw, vl);
    } else {
      return xaGtypTroleTargs(hs, tm, tail(args), (idx + 1n), cons(top, cons(cons(q, xaGtypTmRoleItems(tm)), tail(frs))), xaAvlPut(k, true, vis), st0, ln, rw, vl);
    }
  }
}

/**
 * True when the innermost frame of `xa-gtyp-raw-eval`'s stack `kstk` is a type argument slot that its declared
 * generic type uses as a vector length or record row variable (`xa-gtyp-tparam-role`).
 */
export function xaGtypLrSlotP(kstk: unknown, st0: unknown): unknown {
  const fr = (pairp(kstk) ? head(kstk) : null);
  return (
    pairp(fr) &&
    (
      al_equal(head(fr), 0n) &&
      (
        stringp(nth(1n, fr)) &&
        al_bool((!(xaGtypTparamRole(nth(1n, fr), xaListLen(nth(2n, fr)), st0) === null)))
      )
    )
  );
}

/** Term of implicit length or row variable `low` in `tmap` (`xa-gtyp-lr-get`), else its rigid `("tp" low)`. */
export function xaGtypLrTerm(low: unknown, tmap: unknown): unknown {
  const h = xaGtypLrGet(low, tmap);
  if ((h === null)) {
    return ["tp", low];
  } else {
    return tail(h);
  }
}

/** Marks type parameters absent from a variant's fields as bottom, so joins can use the other variant's payload type. */
export function xaGtypVariantBottom(params: unknown, used: unknown, tmap: unknown): unknown {
  if ((params === null)) {
    return tmap;
  } else {
    return xaGtypVariantBottom(tail(params), used, (al_truthy(xaSbHasP(head(params), used)) ? tmap : xaAvlPut(head(params), "__err__", tmap)));
  }
}

/** Refines a variant's return type without constraining any type parameter that its fields actually use. */
export function xaGtypVariantTmap(params: unknown, fields: unknown, tmap: unknown): unknown {
  return xaGtypVariantBottom(params, head(xaGtypFreshTmapLoop([fields], xaStrListToAvl(params, null), null, 0n, null)), tmap);
}

/** Allocates fresh unification variables for an explicit list of generic type-parameter names. */
export function xaGtypFreshFromList(tps: unknown, tmap: unknown, gid: unknown): unknown {
  if ((tps === null)) {
    return cons(tmap, gid);
  } else {
    const tp = head(tps);
    if ((xaSbHasP(tp, tmap) === null)) {
      return xaGtypFreshFromList(tail(tps), xaAvlPut(tp, ["uv", gid], tmap), (gid + 1n));
    } else {
      return xaGtypFreshFromList(tail(tps), tmap, gid);
    }
  }
}

/** Extracts the ordered list of allocated unification variables corresponding to a type's formal `tps`. */
export function xaGtypUvsFromTmap(tps: unknown, tmap: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return reverse(acc);
  } else {
    const hit = xaAvlGet(head(tps), tmap);
    return xaGtypUvsFromTmap(tail(tps), tmap, cons(((hit === null) ? null : tail(hit)), acc));
  }
}

/**
 * Substitution key of unification variable id `id`: the fixnum itself (hashed and compared without building a
 * string), else its printed form as before.
 */
export function xaGtypUvKey(id: unknown): unknown {
  if ((numberp(id) && (!f64p(id)))) {
    return id;
  } else {
    return al_str(id);
  }
}

/** Follows unification-variable chains without stripping join-synthesized `("ja" ...)` provenance; stored nil is `any`. */
export function xaGtypDerefRaw(tp: unknown, subst: unknown): unknown {
  if ((al_truthy(subst) && pairp(tp) && al_equal(head(tp), "uv"))) {
    const key = xaGtypUvKey(nth(1n, tp));
    const val = (subst.get(key) ?? null);
    if (al_truthy(val)) {
      return xaGtypDerefRaw(val, subst);
    } else if (subst.has(key)) {
      return null;
    } else {
      return tp;
    }
  } else {
    return tp;
  }
}

/**
 * Follows unification-variable chains without a presence pair; stored nil, explicit `("ea")`, and join-synthesized
 * `("ja" ...)` all mean `any`.
 */
export function xaGtypDeref(tp: unknown, subst: unknown): unknown {
  if (pairp(tp)) {
    if ((al_equal(head(tp), "ja") || al_equal(head(tp), "ea"))) {
      return null;
    } else if ((al_truthy(subst) && al_equal(head(tp), "uv"))) {
      const key = xaGtypUvKey(nth(1n, tp));
      const val = (subst.get(key) ?? null);
      if (al_truthy(val)) {
        return xaGtypDeref(val, subst);
      } else if (subst.has(key)) {
        return null;
      } else {
        return tp;
      }
    } else {
      return tp;
    }
  } else {
    return tp;
  }
}

/**
 * Size budget (term nodes) for one resolved/unified generic type: resolution copies shared sub-terms per occurrence,
 * so `(cons v v)` chains and nested generic calls (`(dup (dup ...))`) would otherwise grow exponentially.
 */
export function xaGtypSizeLim(): unknown {
  return 4096n;
}

/** Rejects a generic type operation whose node count `n` passed `lim`, naming the enclosing function recorded in `subst`. */
export function xaGtypSizeChkIn(n: unknown, lim: unknown, subst: unknown): unknown {
  if ((n > lim)) {
    const fn = ((subst === null) ? null : (subst.get(" ?fn") ?? null));
    throw new Error((
  stringp(fn)
    ? ("Type error: inferred type exceeds the type size budget (in " + (fn + ")"))
    : "Type error: inferred type exceeds the type size budget"
));
  } else {
    return true;
  }
}

/** Rejects a generic type operation whose node count `n` passed the budget with a clean compile-time error. */
export function xaGtypSizeChk(n: unknown, lim: unknown): unknown {
  return xaGtypSizeChkIn(n, lim, null);
}

/**
 * Module-wide generic inference work budget: 200000 charged type nodes in untrusted Tier-1 sandbox compiles (a
 * 32,768-node sandbox snippet plus stdlib uses about 20000-60000), else unbounded (`nil`) for trusted AOT/JIT builds
 * and the unforgeable compiler-internal defmacro scratch sandbox (`xa-macro-scratch`), which still enforces every
 * per-operation F1 alias/size/unify/join/fmt DoS budget.
 */
export function xaGtypWorkLim(mod: unknown): unknown {
  if (al_truthy(xaCmodSandboxP(mod))) {
    const cspec = xaCmodCaps(mod);
    if ((pairp(cspec) && al_eq(head(cspec), sym("xa-macro-scratch")))) {
      return null;
    } else {
      return 200000n;
    }
  } else {
    return null;
  }
}

/** Counts the nodes of generic type terms (dereferencing bound unification variables), stopping once past `lim`. */
export function xaGtypSizeN(stk: unknown, subst: unknown, n: unknown, lim: unknown): unknown {
  if (((stk === null) || (n > lim))) {
    return n;
  } else {
    const t0 = xaGtypDerefRaw(head(stk), subst);
    const rem = tail(stk);
    if ((pairp(t0) && (al_equal(head(t0), "g") || al_equal(head(t0), "m")))) {
      const s1 = xaRevPrepend(nth(2n, t0), rem);
      const lits = xaNthSafe(3n, t0);
      const s2 = (pairp(lits) ? xaRevPrepend(lits, s1) : s1);
      return xaGtypSizeN(s2, subst, (n + 1n), lim);
    } else if ((pairp(t0) && al_equal(head(t0), "h"))) {
      const lits = xaNthSafe(2n, t0);
      return xaGtypSizeN((pairp(lits) ? xaRevPrepend(lits, rem) : rem), subst, (n + 1n), lim);
    } else if ((pairp(t0) && al_equal(head(t0), "values"))) {
      return xaGtypSizeN(xaRevPrepend(nth(1n, t0), rem), subst, (n + 1n), lim);
    } else if (al_truthy(xaGtypOrP(t0))) {
      return xaGtypSizeN(xaRevPrepend(nth(1n, t0), rem), subst, (n + 1n), lim);
    } else if ((pairp(t0) && al_equal(head(t0), "?"))) {
      return xaGtypSizeN(cons(nth(1n, t0), rem), subst, (n + 1n), lim);
    } else if ((pairp(t0) && al_equal(head(t0), "fn"))) {
      return xaGtypSizeN(cons(nth(2n, t0), xaRevPrepend(nth(1n, t0), rem)), subst, (n + 1n), lim);
    } else if ((pairp(t0) && al_equal(head(t0), "u"))) {
      return xaGtypSizeN(cons(nth(1n, t0), cons(nth(2n, t0), rem)), subst, (n + 1n), lim);
    } else if (al_truthy(xaGtypVnP(t0))) {
      return xaGtypSizeN(cons(nth(2n, t0), rem), subst, (n + 1n), lim);
    } else if ((pairp(t0) && al_equal(head(t0), "poly"))) {
      return xaGtypSizeN(cons(nth(2n, t0), rem), subst, (n + 1n), lim);
    } else {
      return xaGtypSizeN(rem, subst, (n + 1n), lim);
    }
  }
}

/**
 * Checker state slots: fn, funs, ft2, st0, mset, grtbl, isinf, skolem map, wlim, raw-signature index,
 * `" ?strict_tc"`, precomputed monomorphic signature index, pre-normalized `ft2` index, `" ?has-user-std"`, and `" ?has-struct-data"`.
 */
export function xaGtypMakeState(fn: unknown, funs: unknown, ft2: unknown, st0: unknown, mset: unknown, grtbl: unknown, isinf: unknown, sktmap: unknown, wlim: unknown): unknown {
  return [
    fn,
    funs,
    ft2,
    st0,
    mset,
    grtbl,
    isinf,
    sktmap,
    wlim,
    xaSbGetVal(" ?gfn-index", st0),
    (al_bool((!(st0 === null))) && al_bool((!(xaSbGetVal(" ?strict_tc", st0) === null)))),
    xaSbGetVal(" ?gfn-mono", st0),
    xaSbGetVal(" ?ft2-norm", st0),
    (al_bool((!(st0 === null))) && al_bool((!(xaSbGetVal(" ?has-user-std", st0) === null)))),
    (al_bool((!(st0 === null))) && al_bool((!(xaSbGetVal(" ?has-struct-data", st0) === null))))
  ];
}

/**
 * Charges a sub-expression's type size (capped by `xa-gtyp-size-lim`) to the work clock kept in the fresh-id counter
 * of `dyn` whenever `state` carries a budget, failing once the clock passes it.
 */
export function xaGtypCharge(val: unknown, wlim: unknown, dyn: unknown): unknown {
  const w = (tail(dyn) + xaGtypSizeN([val], head(dyn), 0n, xaGtypSizeLim()));
  if ((w > wlim)) {
    throw new Error("Type error: type inference exceeds the sandbox work budget");
  } else {
    return cons(head(dyn), w);
  }
}

/**
 * Explicit-stack deep substitution replacing all bound unification variables inside `"g"`, `"m"`, `"h"`,
 * `"values"`, `"?"`, `"fn"`, and `"u"` types; every visited node counts toward `xa-gtyp-size-lim`.
 */
export function xaGtypResolveEval(tp: unknown, subst: unknown, kstk: unknown): unknown {
  if (((kstk === null) && (!pairp(tp)))) {
    return tp;
  } else {
    return xaGtypResolveEv(tp, subst, kstk, 0n);
  }
}

/**
 * Worker of `xa-gtyp-resolve-eval` threading the visited-node count `n`; `"ja"` leaves resolve their members under an
 * independent local budget so join provenance never inflates an enclosing type's size budget.
 */
export function xaGtypResolveEv(tp: unknown, subst: unknown, kstk: unknown, n: unknown): unknown {
  const d = xaGtypDerefRaw(tp, subst);
  const _c = xaGtypSizeChkIn(n, xaGtypSizeLim(), subst);
  if ((pairp(d) && (al_equal(head(d), "g") || al_equal(head(d), "m")) && pairp(nth(2n, d)))) {
    const args = nth(2n, d);
    const lits = xaNthSafe(3n, d);
    return xaGtypResolveEv(head(args), subst, cons([0n, head(d), nth(1n, d), null, tail(args), lits], kstk), (n + 1n));
  } else if ((pairp(d) && al_equal(head(d), "h") && pairp(xaNthSafe(2n, d)))) {
    const lits = nth(2n, d);
    return xaGtypResolveEv(head(lits), subst, cons([8n, nth(1n, d), null, tail(lits), xaGtypHetObl(d)], kstk), (n + 1n));
  } else if ((pairp(d) && al_equal(head(d), "values") && pairp(nth(1n, d)))) {
    const ts = nth(1n, d);
    const expl = xaNthSafe(2n, d);
    return xaGtypResolveEv(head(ts), subst, cons([5n, null, tail(ts), expl], kstk), (n + 1n));
  } else if (al_truthy(xaGtypOrP(d))) {
    const ms = nth(1n, d);
    return xaGtypResolveEv(head(ms), subst, cons([9n, null, tail(ms), xaNthSafe(2n, d)], kstk), (n + 1n));
  } else if ((al_truthy(xaGtypJaP(d)) && pairp(nth(1n, d)))) {
    const ms = nth(1n, d);
    return xaGtypResolveEv(head(ms), subst, cons([11n, null, tail(ms), (n + 1n)], kstk), 0n);
  } else if ((pairp(d) && al_equal(head(d), "?"))) {
    return xaGtypResolveEv(nth(1n, d), subst, cons([6n, xaNthSafe(2n, d)], kstk), (n + 1n));
  } else if ((pairp(d) && al_equal(head(d), "fn"))) {
    const fps = nth(1n, d);
    const fret = nth(2n, d);
    const feff = xaGtypFnEff(d);
    if ((fps === null)) {
      return xaGtypResolveEv(fret, subst, cons([2n, null, feff], kstk), (n + 1n));
    } else {
      return xaGtypResolveEv(head(fps), subst, cons([1n, null, tail(fps), fret, feff], kstk), (n + 1n));
    }
  } else if ((pairp(d) && al_equal(head(d), "u"))) {
    return xaGtypResolveEv(nth(1n, d), subst, cons([3n, nth(2n, d)], kstk), (n + 1n));
  } else if (al_truthy(xaGtypVnP(d))) {
    return xaGtypResolveEv(nth(2n, d), subst, cons([10n, nth(1n, d), xaVecnResolveLen(nth(3n, d), subst), xaNthSafe(4n, d)], kstk), (n + 1n));
  } else {
    return xaGtypResolveCont(d, subst, kstk, (n + 1n));
  }
}

/** Continuation step of `xa-gtyp-resolve-eval` rebuilding resolved `"g"`, `"h"`, `"values"`, `"?"`, `"fn"`, and `"u"` terms. */
export function xaGtypResolveCont(val: unknown, subst: unknown, kstk: unknown, n: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      const ndone = cons(val, nth(3n, fr));
      const todo = nth(4n, fr);
      const lits = nth(5n, fr);
      if ((todo === null)) {
        const rargs = reverse(ndone);
        if (pairp(lits)) {
          return xaGtypResolveEv(head(lits), subst, cons([7n, nth(1n, fr), nth(2n, fr), rargs, null, tail(lits)], rem), n);
        } else if ((!(lits === null))) {
          return xaGtypResolveCont([nth(1n, fr), nth(2n, fr), rargs, lits], subst, rem, n);
        } else {
          return xaGtypResolveCont(xaGtrecResolvedFix([nth(1n, fr), nth(2n, fr), rargs]), subst, rem, n);
        }
      } else {
        return xaGtypResolveEv(head(todo), subst, cons([0n, nth(1n, fr), nth(2n, fr), ndone, tail(todo), lits], rem), n);
      }
    } else if (al_equal(kind, 1n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaGtypResolveEv(nth(3n, fr), subst, cons([2n, reverse(ndone), nth(4n, fr)], rem), n);
      } else {
        return xaGtypResolveEv(head(todo), subst, cons([1n, ndone, tail(todo), nth(3n, fr), nth(4n, fr)], rem), n);
      }
    } else if (al_equal(kind, 2n)) {
      return xaGtypResolveCont(xaGtypMkFn(nth(1n, fr), val, nth(2n, fr)), subst, rem, n);
    } else if (al_equal(kind, 3n)) {
      return xaGtypResolveEv(nth(1n, fr), subst, cons([4n, val], rem), n);
    } else if (al_equal(kind, 4n)) {
      return xaGtypResolveCont(["u", nth(1n, fr), val], subst, rem, n);
    } else if (al_equal(kind, 5n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      const expl = nth(3n, fr);
      if ((todo === null)) {
        return xaGtypResolveCont((al_truthy(expl) ? ["values", reverse(ndone), true] : ["values", reverse(ndone)]), subst, rem, n);
      } else {
        return xaGtypResolveEv(head(todo), subst, cons([5n, ndone, tail(todo), expl], rem), n);
      }
    } else if (al_equal(kind, 6n)) {
      return xaGtypResolveCont(xaGtypMkOptK(val, nth(1n, fr)), subst, rem, n);
    } else if (al_equal(kind, 7n)) {
      const ndone = cons(val, nth(4n, fr));
      const todo = nth(5n, fr);
      if ((todo === null)) {
        return xaGtypResolveCont([nth(1n, fr), nth(2n, fr), nth(3n, fr), reverse(ndone)], subst, rem, n);
      } else {
        return xaGtypResolveEv(head(todo), subst, cons([7n, nth(1n, fr), nth(2n, fr), nth(3n, fr), ndone, tail(todo)], rem), n);
      }
    } else if (al_equal(kind, 9n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      const inf = nth(3n, fr);
      if ((todo === null)) {
        return xaGtypResolveCont(xaGtypMkOrKIn(reverse(ndone), inf, subst), subst, rem, n);
      } else {
        return xaGtypResolveEv(head(todo), subst, cons([9n, ndone, tail(todo), inf], rem), n);
      }
    } else if (al_equal(kind, 10n)) {
      return xaGtypResolveCont((
        (nth(2n, fr) === null)
          ? (al_equal(nth(1n, fr), "vec") ? ["g", "vec", [val]] : nth(1n, fr))
          : xaGtypMkVnK(nth(1n, fr), val, nth(2n, fr), nth(3n, fr))
      ), subst, rem, n);
    } else if (al_equal(kind, 11n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaGtypResolveCont(xaGtypMkJa(reverse(ndone)), subst, rem, nth(3n, fr));
      } else {
        return xaGtypResolveEv(head(todo), subst, cons([11n, ndone, tail(todo), nth(3n, fr)], rem), n);
      }
    } else {
      const ndone = cons(val, nth(2n, fr));
      const todo = nth(3n, fr);
      if ((todo === null)) {
        return xaGtypResolveCont(xaGtypMkH(nth(1n, fr), reverse(ndone), nth(4n, fr)), subst, rem, n);
      } else {
        return xaGtypResolveEv(head(todo), subst, cons([8n, nth(1n, fr), ndone, tail(todo), nth(4n, fr)], rem), n);
      }
    }
  }
}

/** Deeply resolves every type term in a list under `subst`. */
export function xaGtypResolveList(xs: unknown, subst: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaGtypResolveList(tail(xs), subst, cons(xaGtypResolveEval(head(xs), subst, null), acc));
  }
}

/** Explicit-stack pretty-printer formatting a generic/unifier/function/nullable/values/union type for diagnostics (bounded at 256 visited nodes). */
export function xaGtypFmtEval(tp: unknown, subst: unknown, kstk: unknown): unknown {
  return xaGtypFmtEvalN(tp, subst, kstk, 0n);
}

/** Worker of `xa-gtyp-fmt-eval` threading visited-node budget `n`, truncating huge DAGs to `"..."` once `n > 256`. */
export function xaGtypFmtEvalN(tp: unknown, subst: unknown, kstk: unknown, n: unknown): unknown {
  if ((n > 256n)) {
    return xaGtypFmtContN("...", subst, kstk, n);
  } else {
    const d = xaGtypDeref(tp, subst);
    const n1 = al_wrap((n + 1n));
    if ((d === null)) {
      return xaGtypFmtContN("any", subst, kstk, n1);
    } else if (al_equal(d, "__unk__")) {
      return xaGtypFmtContN("unknown", subst, kstk, n1);
    } else if (al_equal(d, "__het__")) {
      return xaGtypFmtContN("mixed", subst, kstk, n1);
    } else if (al_equal(d, "__err__")) {
      return xaGtypFmtContN("?", subst, kstk, n1);
    } else if (al_equal(d, "i64b")) {
      return xaGtypFmtContN("int", subst, kstk, n1);
    } else if (al_truthy(xaNtCodeP(d))) {
      return xaGtypFmtContN(xaNtCodeName(d), subst, kstk, n1);
    } else if (stringp(d)) {
      return xaGtypFmtContN((al_truthy(xaSymLitP(d)) ? xaSymDisp(d) : d), subst, kstk, n1);
    } else if ((pairp(d) && al_equal(head(d), "uv"))) {
      return xaGtypFmtContN("?", subst, kstk, n1);
    } else if ((pairp(d) && al_equal(head(d), "tp"))) {
      return xaGtypFmtContN(xaGtypTpFmtName(nth(1n, d)), subst, kstk, n1);
    } else if ((pairp(d) && al_equal(head(d), "h"))) {
      return xaGtypFmtContN((nth(1n, d) + " (heterogeneous)"), subst, kstk, n1);
    } else if ((pairp(d) && al_equal(head(d), "values"))) {
      const ts = nth(1n, d);
      if (pairp(ts)) {
        return xaGtypFmtEvalN(head(ts), subst, cons([0n, "values", "", tail(ts)], kstk), n1);
      } else {
        return xaGtypFmtContN("(values)", subst, kstk, n1);
      }
    } else if (al_truthy(xaGtypOrP(d))) {
      const ms = nth(1n, d);
      return xaGtypFmtEvalN(head(ms), subst, cons([0n, "or", "", tail(ms)], kstk), n1);
    } else if ((pairp(d) && al_equal(head(d), "?"))) {
      return xaGtypFmtEvalN(nth(1n, d), subst, cons([5n], kstk), n1);
    } else if (al_truthy(xaGtrecTermP(d))) {
      return xaGtypFmtContN(xaGtrecFmt(d, subst), subst, kstk, n1);
    } else if ((pairp(d) &&
      al_equal(head(d), "g") &&
      al_equal(nth(1n, d), "vec") &&
      pairp(nth(2n, d)) &&
      (xaGtypDeref(head(nth(2n, d)), subst) === null) &&
      (!(xaNthSafe(3n, d) === null)))) {
      return xaGtypFmtContN("vec", subst, kstk, n1);
    } else if ((pairp(d) && (al_equal(head(d), "g") || al_equal(head(d), "m")) && pairp(nth(2n, d)))) {
      const args = nth(2n, d);
      return xaGtypFmtEvalN(head(args), subst, cons([0n, nth(1n, d), "", tail(args)], kstk), n1);
    } else if ((pairp(d) && al_equal(head(d), "fn"))) {
      const fps = nth(1n, d);
      const fret = nth(2n, d);
      const feff = xaGtypFnEff(d);
      if ((fps === null)) {
        return xaGtypFmtEvalN(fret, subst, cons([2n, "", feff], kstk), n1);
      } else {
        return xaGtypFmtEvalN(head(fps), subst, cons([1n, "", tail(fps), fret, feff], kstk), n1);
      }
    } else if ((pairp(d) && al_equal(head(d), "u"))) {
      return xaGtypFmtEvalN(nth(1n, d), subst, cons([3n, nth(2n, d)], kstk), n1);
    } else if ((pairp(d) && al_equal(head(d), "eff"))) {
      return xaGtypFmtContN(xaGtypFmtEff(d), subst, kstk, n1);
    } else if (al_truthy(xaGtypVnP(d))) {
      if (al_equal(nth(1n, d), "vec")) {
        return xaGtypFmtEvalN(nth(2n, d), subst, cons([6n, "vec", xaVecnFmtLen(nth(3n, d), subst)], kstk), n1);
      } else {
        return xaGtypFmtContN(("(" + (nth(1n, d) + (" " + (xaVecnFmtLen(nth(3n, d), subst) + ")")))), subst, kstk, n1);
      }
    } else {
      return xaGtypFmtContN("any", subst, kstk, n1);
    }
  }
}

/** Continuation step of `xa-gtyp-fmt-eval-n` formatting `(Name Arg1 Arg2)`, `(? T)`, `(fn (A B) R [eff])`, and `(union A B)`. */
export function xaGtypFmtContN(val: unknown, subst: unknown, kstk: unknown, n: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if ((n > 256n)) {
      return xaGtypFmtContN("...", subst, rem, n);
    } else if (al_equal(kind, 0n)) {
      const nacc = (nth(2n, fr) + (" " + val));
      const todo = nth(3n, fr);
      if ((todo === null)) {
        return xaGtypFmtContN(("(" + (nth(1n, fr) + (nacc + ")"))), subst, rem, n);
      } else {
        return xaGtypFmtEvalN(head(todo), subst, cons([0n, nth(1n, fr), nacc, tail(todo)], rem), n);
      }
    } else if (al_equal(kind, 1n)) {
      const cur = nth(1n, fr);
      const nacc = (al_equal(al_len(cur), 0n) ? val : (cur + (" " + val)));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaGtypFmtEvalN(nth(3n, fr), subst, cons([2n, nacc, nth(4n, fr)], rem), n);
      } else {
        return xaGtypFmtEvalN(head(todo), subst, cons([1n, nacc, tail(todo), nth(3n, fr), nth(4n, fr)], rem), n);
      }
    } else if (al_equal(kind, 2n)) {
      const feff = nth(2n, fr);
      if (((feff === null) || (al_equal(nth(1n, feff), 0n) && (nth(2n, feff) === null)))) {
        return xaGtypFmtContN(("(fn (" + (nth(1n, fr) + (") " + (val + ")")))), subst, rem, n);
      } else {
        return xaGtypFmtContN(("(fn (" + (nth(1n, fr) + (") " + (val + (" " + (xaGtypFmtEff(feff) + ")")))))), subst, rem, n);
      }
    } else if (al_equal(kind, 3n)) {
      return xaGtypFmtEvalN(nth(1n, fr), subst, cons([4n, val], rem), n);
    } else if (al_equal(kind, 4n)) {
      return xaGtypFmtContN(("(union " + (nth(1n, fr) + (" " + (val + ")")))), subst, rem, n);
    } else if (al_equal(kind, 6n)) {
      return xaGtypFmtContN(("(" + (nth(1n, fr) + (" " + (val + (" " + (nth(2n, fr) + ")")))))), subst, rem, n);
    } else {
      return xaGtypFmtContN(("(? " + (val + ")")), subst, rem, n);
    }
  }
}

/** Explicit-stack occurs check preventing cyclic/infinite unification bindings (bounded by 4x `xa-gtyp-size-lim` nodes). */
export function xaGtypOccursP(uid: unknown, stk: unknown, subst: unknown): unknown {
  return xaGtypOccursN(uid, stk, subst, 0n);
}

/** Worker of `xa-gtyp-occurs-p` threading the visited-node count `n`. */
export function xaGtypOccursN(uid: unknown, stk: unknown, subst: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const t0 = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    const n1 = (n + 1n);
    const _c = xaGtypSizeChk(n1, (4n * xaGtypSizeLim()));
    if ((pairp(t0) && al_equal(head(t0), "uv"))) {
      if (al_equal(nth(1n, t0), uid)) {
        return true;
      } else {
        return xaGtypOccursN(uid, rem, subst, n1);
      }
    } else if ((pairp(t0) && (al_equal(head(t0), "g") || al_equal(head(t0), "m")))) {
      const s1 = xaRevPrepend(nth(2n, t0), rem);
      const lits = xaNthSafe(3n, t0);
      const s2 = (pairp(lits) ? xaRevPrepend(lits, s1) : s1);
      return xaGtypOccursN(uid, s2, subst, n1);
    } else if ((pairp(t0) && al_equal(head(t0), "h"))) {
      const lits = xaNthSafe(2n, t0);
      return xaGtypOccursN(uid, (pairp(lits) ? xaRevPrepend(lits, rem) : rem), subst, n1);
    } else if ((pairp(t0) && al_equal(head(t0), "values"))) {
      return xaGtypOccursN(uid, xaRevPrepend(nth(1n, t0), rem), subst, n1);
    } else if (al_truthy(xaGtypOrP(t0))) {
      return xaGtypOccursN(uid, xaRevPrepend(nth(1n, t0), rem), subst, n1);
    } else if ((pairp(t0) && al_equal(head(t0), "?"))) {
      return xaGtypOccursN(uid, cons(nth(1n, t0), rem), subst, n1);
    } else if ((pairp(t0) && al_equal(head(t0), "fn"))) {
      return xaGtypOccursN(uid, cons(nth(2n, t0), xaRevPrepend(nth(1n, t0), rem)), subst, n1);
    } else if ((pairp(t0) && al_equal(head(t0), "u"))) {
      return xaGtypOccursN(uid, cons(nth(1n, t0), cons(nth(2n, t0), rem)), subst, n1);
    } else if (al_truthy(xaGtypVnP(t0))) {
      return xaGtypOccursN(uid, cons(nth(2n, t0), cons(nth(3n, t0), rem)), subst, n1);
    } else if (al_truthy(xaVlinP(t0))) {
      return xaGtypOccursN(uid, xaVluPushVars(nth(2n, t0), rem), subst, n1);
    } else {
      return xaGtypOccursN(uid, rem, subst, n1);
    }
  }
}

/** Zips two parallel type-argument lists onto the unification constraint stack. */
export function xaGtypPushPairs<A, B>(xs: readonly A[], ys: readonly B[], stk: XaCompAnaPairList<A, B>): XaCompAnaPairList<A, B> {
  if (((xs === null) || (ys === null))) {
    return stk;
  } else {
    return xaGtypPushPairs(tail(xs), tail(ys), cons(cons(head(xs), head(ys)), stk));
  }
}

/**
 * Tests gradual compatibility between a parameterized container `("g"|"m" ctor args)` and a bare
 * container base name (`vec`, `list`/`pair`, `map`, `pvec`, `future`, `tuple`).
 */
export function xaGtypGradualCompatP(g: unknown, s: string): boolean {
  const c = nth(1n, g);
  if (al_equal(c, "vec")) {
    return al_equal(s, "vec");
  } else if (al_equal(c, "tuple")) {
    return al_equal(s, "vec");
  } else if (al_equal(c, "list")) {
    return (al_equal(s, "list") || al_equal(s, "pair"));
  } else if (al_equal(c, "map")) {
    return al_equal(s, "map");
  } else if (al_equal(c, "pair")) {
    return (al_equal(s, "pair") || al_equal(s, "list"));
  } else if (al_equal(c, "pvec")) {
    return al_equal(s, "pvec");
  } else if (al_equal(c, "future")) {
    return al_equal(s, "future");
  } else if (al_equal(c, "pid")) {
    return al_equal(s, "pid");
  } else {
    return null;
  }
}

/**
 * Tests gradual compatibility between a statically heterogeneous container `("h" ctor)` and a bare
 * container base string (allowing `"pair"` for `"list"`).
 */
export function xaGtypHetCompatStrP(h: unknown, s: string): boolean {
  const c = nth(1n, h);
  return (al_equal(c, s) || (al_equal(c, "list") && al_equal(s, "pair")));
}

/**
 * Tests whether a statically heterogeneous container `("h" ctor)` may unify with a parameterized type
 * `("g" ctor args)`, permitting only unconstrained `any` (`nil`) element slots.
 */
export function xaGtypHetCompatGP(h: unknown, g: unknown, subst: unknown): unknown {
  const hc = nth(1n, h);
  const gc = nth(1n, g);
  const gargs = nth(2n, g);
  if ((al_equal(hc, gc) && al_equal(xaListLen(gargs), 1n))) {
    return al_bool((xaGtypDeref(head(gargs), subst) === null));
  } else if ((al_equal(hc, "list") && al_equal(gc, "pair") && al_equal(xaListLen(gargs), 2n))) {
    return (
      al_bool((xaGtypDeref(nth(0n, gargs), subst) === null)) &&
      al_bool((xaGtypDeref(nth(1n, gargs), subst) === null))
    );
  } else {
    return null;
  }
}

/**
 * Type of a heterogeneous `(list ...)` literal: `("h" "list" ds)` records its distinct element types `ds` so
 * the literal can still flow into a closed-union element type such as `(list (or i64 str))`. It stays
 * element-less past `xa-gtyp-or-lim` distinct types or when an element type is not closed
 * (`xa-gtyp-het-closed-p`), so `ds` never holds a variable, skolem or function type that the instantiation,
 * generalization, erasure and effect-binding walkers would have to rewrite. An element-less literal still records
 * the resolved element types owing a negative effect claim as `("h" "list" nil obl)`, so the list owes them too.
 */
export function xaGtypMkHetList(ts: unknown, subst: unknown): unknown {
  const ds = xaGtypHetDistinct(ts, subst, null, 0n);
  if ((ds === null)) {
    return xaGtypMkH("list", null, xaGtypHetOblCollect(ts, subst, null));
  } else {
    return ["h", "list", ds];
  }
}

/**
 * Heterogeneous container type `("h" ctor ds obl)` with recorded element types `ds` and obligated element types
 * `obl` (`xa-gtyp-mk-het-list`), dropping empty trailing slots so a list owing nothing keeps its old shape.
 */
export function xaGtypMkH(ctor: unknown, ds: unknown, obl: unknown): unknown {
  if (pairp(obl)) {
    return ["h", ctor, (pairp(ds) ? ds : null), obl];
  } else if (pairp(ds)) {
    return ["h", ctor, ds];
  } else {
    return ["h", ctor];
  }
}

/** Obligation slot (slot 3) of a heterogeneous type: the element types owing a negative effect claim, else nil. */
export function xaGtypHetObl(h: unknown): unknown {
  const o = xaNthSafe(3n, h);
  if (pairp(o)) {
    return o;
  } else {
    return null;
  }
}

/**
 * Distinct resolved element types of `ts` that owe a negative effect claim at any depth (`xa-gtyp-eff-claim-neg-p`,
 * which reads a nested obligated list through its slot 3), appended to `acc`.
 */
export function xaGtypHetOblCollect(ts: unknown, subst: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return reverse(acc);
  } else {
    const d = xaGtypDeref(head(ts), subst);
    if (al_truthy(xaGtypEffClaimNegP(d, subst))) {
      const r = xaGtypResolveEval(d, subst, null);
      return xaGtypHetOblCollect(tail(ts), subst, (al_truthy(xaGtypOrMemberP(r, acc)) ? acc : cons(r, acc)));
    } else {
      return xaGtypHetOblCollect(tail(ts), subst, acc);
    }
  }
}

/** Union of two obligation slots (`xa-gtyp-het-obl`), keeping the order of `a` then the new members of `b`. */
export function xaGtypHetOblUnion(a: unknown, b: unknown): unknown {
  if ((b === null)) {
    return a;
  } else if (al_truthy(xaGtypOrMemberP(head(b), a))) {
    return xaGtypHetOblUnion(a, tail(b));
  } else {
    return xaGtypHetOblUnion(xaAppendFast(a, [head(b)]), tail(b));
  }
}

/**
 * Collects the distinct (`equal`) dereferenced element types of a heterogeneous list literal, or `nil` once
 * more than `xa-gtyp-or-lim` of them turn up or one of them is not closed.
 */
export function xaGtypHetDistinct(ts: unknown, subst: unknown, acc: unknown, n: unknown): unknown {
  if ((ts === null)) {
    return reverse(acc);
  } else {
    const d = xaGtypDeref(head(ts), subst);
    if (al_truthy(xaGtypOrMemberP(d, acc))) {
      return xaGtypHetDistinct(tail(ts), subst, acc, n);
    } else if ((n >= xaGtypOrLim())) {
      return null;
    } else if ((xaGtypHetClosedP([d], subst, 0n) === null)) {
      return null;
    } else {
      return xaGtypHetDistinct(tail(ts), subst, cons(d, acc), (n + 1n));
    }
  }
}

/**
 * Explicit-stack test that a type term is closed and first-order within a 64-node budget: no gradual `any`,
 * unbound unification variable, rigid skolem, generalized binding or function type (whose effects an
 * effect-polymorphic callee would have to bind) at any depth. Bound variables are followed through `subst`.
 */
export function xaGtypHetClosedP(stk: unknown, subst: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const t0 = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    if ((n > 64n)) {
      return null;
    } else if ((t0 === null)) {
      return null;
    } else if (stringp(t0)) {
      if ((al_equal(t0, "fn") || al_equal(t0, "__het__"))) {
        return null;
      } else {
        return xaGtypHetClosedP(rem, subst, (n + 1n));
      }
    } else if ((pairp(t0) === null)) {
      return null;
    } else if ((al_equal(head(t0), "g") || al_equal(head(t0), "m"))) {
      const s1 = xaRevPrepend(nth(2n, t0), rem);
      const lits = xaNthSafe(3n, t0);
      return xaGtypHetClosedP((pairp(lits) ? xaRevPrepend(lits, s1) : s1), subst, (n + 1n));
    } else if ((al_equal(head(t0), "h") && pairp(xaGtypHetObl(t0)))) {
      return null;
    } else if (al_equal(head(t0), "h")) {
      const lits = xaNthSafe(2n, t0);
      return xaGtypHetClosedP((pairp(lits) ? xaRevPrepend(lits, rem) : rem), subst, (n + 1n));
    } else if ((al_equal(head(t0), "or") || al_equal(head(t0), "values"))) {
      return xaGtypHetClosedP(xaRevPrepend(nth(1n, t0), rem), subst, (n + 1n));
    } else if (al_equal(head(t0), "?")) {
      return xaGtypHetClosedP(cons(nth(1n, t0), rem), subst, (n + 1n));
    } else if (al_equal(head(t0), "u")) {
      return xaGtypHetClosedP(cons(nth(1n, t0), cons(nth(2n, t0), rem)), subst, (n + 1n));
    } else {
      return null;
    }
  }
}

/**
 * True when a heterogeneous list type records its element types. Only a literal (`xa-gtyp-mk-het-list`) or a
 * branch join of two literals records them; a type-variable binding or a container-literal element join
 * strips them (`xa-gtyp-strip-vec-tp`), so a recorded list always covers every element the value can hold.
 */
export function xaGtypHetListElemsP(h: unknown): unknown {
  return (al_equal(nth(1n, h), "list") && pairp(xaNthSafe(2n, h)));
}

/** Tests whether a dereferenced element type is a closed union or a nullable closed union. */
export function xaGtypOrElemTypeP(d: unknown, subst: unknown): unknown {
  return al_or(
    xaGtypOrP(d),
    () => (pairp(d) ? (al_equal(head(d), "?") ? xaGtypOrP(xaGtypDeref(nth(1n, d), subst)) : null) : null)
  );
}

/**
 * True when a heterogeneous list literal type meets `(list E)` with a closed-union element `E`: the unifier
 * then checks every recorded element type against `E` on its own (`(list 1 "a")` into `(list (or i64 str))`).
 */
export function xaGtypHetOrElemP(h: unknown, g: unknown, subst: unknown): unknown {
  return (
    al_truthy(xaGtypHetListElemsP(h))
      ? (
        al_equal(nth(1n, g), "list")
          ? (
            al_equal(xaListLen(nth(2n, g)), 1n)
              ? xaGtypOrElemTypeP(xaGtypDeref(head(nth(2n, g)), subst), subst)
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Branch join of two heterogeneous list types: the result records the element types of both sides, or none
 * when either side records none; then it owes the obligations of both sides (slot 3, or a side's own recorded
 * obligated element types).
 */
export function xaGtypHetListJoin(h1: unknown, h2: unknown, subst: unknown): unknown {
  if ((al_truthy(xaGtypHetListElemsP(h1)) && al_truthy(xaGtypHetListElemsP(h2)))) {
    return xaGtypMkHetList(xaAppendFast(nth(2n, h1), nth(2n, h2)), subst);
  } else {
    return xaGtypMkH("list", null, xaGtypHetOblUnion(xaGtypHetOwnObl(h1, subst), xaGtypHetOwnObl(h2, subst)));
  }
}

/** Obligations a heterogeneous type owes: its slot 3, or the obligated members of its recorded element types. */
export function xaGtypHetOwnObl(h: unknown, subst: unknown): unknown {
  return xaGtypHetOblUnion(xaGtypHetObl(h), xaGtypHetOblCollect(xaGtypHetElems(h), subst, null));
}

/**
 * Element types a heterogeneous literal type `("h" ctor elems)` carries (one per literal slot or distinct closed
 * set from `xa-gtyp-mk-het-list`), or `nil` when it carries none (an `append` result or non-closed element).
 */
export function xaGtypHetElems(h: unknown): unknown {
  const es = xaNthSafe(2n, h);
  if (pairp(es)) {
    return es;
  } else {
    return null;
  }
}

/** Tests whether every rigid effect variable string in `evs1` appears in `evs2`. */
export function xaGtypEvarsSubsetP(evs1: unknown, evs2: unknown): unknown {
  if ((evs1 === null)) {
    return true;
  } else if (pairp(head(evs1))) {
    return xaGtypEvarsSubsetP(tail(evs1), evs2);
  } else if (al_truthy(xaStrInListP(head(evs1), evs2))) {
    return xaGtypEvarsSubsetP(tail(evs1), evs2);
  } else {
    return null;
  }
}

/** Tests whether an effect variable list contains an instantiated call-site effect unification variable `("euv" ...)`. */
export function xaGtypEvarsHasEuvP(evs: unknown): unknown {
  if ((evs === null)) {
    return null;
  } else if ((pairp(head(evs)) && al_equal(head(head(evs)), "euv"))) {
    return true;
  } else {
    return xaGtypEvarsHasEuvP(tail(evs));
  }
}

