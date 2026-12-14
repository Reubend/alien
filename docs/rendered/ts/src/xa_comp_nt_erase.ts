// [Alien pure view (ts) | 69 fns, 0 structs | 1 effectful]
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
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}

/** True when stypes `st` declares at least one newtype, so the module needs erasure. */
export function xaNteNeededP(st: unknown): unknown {
  return (al_bool((!(st === null))) && al_bool((!(xaSbGetVal(" ?nt", st) === null))));
}

/** Erased base code of newtype `n`, following its resolved raw base (`any` when unknown). */
export function xaNteNameCode(n: unknown, st: unknown): unknown {
  const rep = xaNtRep(n, st);
  if ((rep === null)) {
    return 0n;
  } else {
    return xaNteCode(xaNormTypeIn(head(rep), st, true, null, true), st);
  }
}

/** Nullable form of an erased code, mirroring `xa-norm-opt-type-in`. */
export function xaNteOpt(c: unknown): unknown {
  if ((al_equal(c, 0n) || al_equal(c, "bool") || al_equal(c, "list"))) {
    return c;
  } else if (al_equal(c, 1n)) {
    return "opt:i64";
  } else if ((stringp(c) && al_truthy(xaTypIsOptP(c)))) {
    return c;
  } else if (stringp(c)) {
    return ("opt:" + c);
  } else {
    return c;
  }
}

/** Erases one code: nominal strings, their nullable strings and every member of compound descriptors. */
export function xaNteCode(c: unknown, st: unknown): unknown {
  if (al_truthy(xaNtCodeP(c))) {
    return xaNteNameCode(xaNtCodeName(c), st);
  } else if ((stringp(c) && (al_len(c) > 7n) && al_truthy(stringEqAt(c, 0n, "opt:nt:")))) {
    return xaNteOpt(head(xaNteCodes([al_sub(c, 4n, al_len(c))], st, null)));
  } else if ((pairp(c) && (al_eq(head(c), sym("or")) || al_eq(head(c), sym("or-inf"))))) {
    return xaNteUnion(head(c), xaNteCodes(tail(c), st, null));
  } else if ((pairp(c) && al_eq(head(c), sym("opt")))) {
    return cons(sym("opt"), head(xaNteCodes([tail(c)], st, null)));
  } else if (pairp(c)) {
    return xaNteCodes(c, st, null);
  } else {
    return c;
  }
}

/** Erases each code of a list, keeping an improper tail. */
export function xaNteCodes(xs: unknown, st: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    return xaRevPrepend(acc, xaNteCode(xs, st));
  } else {
    return xaNteCodes(tail(xs), st, cons(xaNteCode(head(xs), st), acc));
  }
}

/** Re-normalizes an erased union: duplicates merge, an `any` member widens to `any`, one member stands alone. */
export function xaNteUnion(hd: unknown, ms: unknown): unknown {
  const u = xaNteDedupe(ms, null);
  if ((!(member(0n, u) === null))) {
    return 0n;
  } else if ((u === null)) {
    return 0n;
  } else if ((tail(u) === null)) {
    return head(u);
  } else {
    return cons(hd, u);
  }
}

/** Members of `ms` without duplicates, in first-occurrence order. */
export function xaNteDedupe(ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else if (al_truthy(member(head(ms), acc))) {
    return xaNteDedupe(tail(ms), acc);
  } else {
    return xaNteDedupe(tail(ms), cons(head(ms), acc));
  }
}

/** Erases the codes of every function-type entry `(params . ret)` of a table. */
export function xaNteFtab(ft: unknown, st: unknown): unknown {
  if ((ft === null)) {
    return ft;
  } else {
    return xaNteFtabLoop(mapKeys(ft), ft, st);
  }
}

/** Loop of `xa-nte-ftab` over the table's keys. */
export function xaNteFtabLoop(ks: unknown, ft: unknown, st: unknown): unknown {
  if ((ks === null)) {
    return ft;
  } else {
    const e = (ft.get(head(ks)) ?? null);
    return xaNteFtabLoop(tail(ks), (pairp(e) ? mapPut(ft, head(ks), xaNteCode(e, st)) : ft), st);
  }
}

/** Erases the struct and ADT field codes of stypes (`struct:<n>`, `data:<n>`) and marks the module erased. */
export function xaNteSt0(st: unknown): unknown {
  return xaSbPut(" ?nt_erased", true, xaNteSt0Loop(mapKeys(st), st, st));
}

/** Loop of `xa-nte-st0`; codes are read through the unerased table `st0`. */
export function xaNteSt0Loop(ks: unknown, st: unknown, st0: unknown): unknown {
  if ((ks === null)) {
    return st;
  } else {
    const k = head(ks);
    return xaNteSt0Loop(tail(ks), (
      (stringp(k) &&
        (al_truthy(stringEqAt(k, 0n, "struct:")) || al_truthy(stringEqAt(k, 0n, "data:"))))
        ? mapPut(st, k, xaNteCode((st.get(k) ?? null), st0))
        : st
    ), st0);
  }
}

/** Newtype names recorded in stypes. */
export function xaNteNames(st: unknown): unknown {
  const ns = xaSbGetVal(" ?nt_names", st);
  if (pairp(ns)) {
    return ns;
  } else {
    return null;
  }
}

/** Adds the four helpers of newtype `n` to helper map `hm` as `name -> (kind n code raw)`. */
export function xaNteAddHelpers(n: unknown, st: unknown, hm: unknown): unknown {
  const m = xaSbGetVal((" ?ntmeta:" + n), st);
  const rep = xaNtRep(n, st);
  const fld = nth(4n, m);
  const code = xaNteNameCode(n, st);
  const raw = head(rep);
  const mp = xaSplitModPrefix(n);
  const h1 = mapPut(hm, (head(mp) + ("make-" + tail(mp))), [sym("mk"), n, code, raw]);
  const h2 = mapPut(h1, (n + ("-" + fld)), [sym("acc"), n, code, raw]);
  const h3 = mapPut(h2, (n + ("-with-" + fld)), [sym("with"), n, code, raw]);
  if (al_truthy(nth(2n, rep))) {
    return h3;
  } else {
    return mapPut(h3, (n + "-p"), [sym("pred"), n, code, raw]);
  }
}

/** Helper map of every newtype in stypes. */
export function xaNteHelpers(ns: unknown, st: unknown, hm: unknown): unknown {
  if ((ns === null)) {
    return hm;
  } else {
    return xaNteHelpers(tail(ns), st, xaNteAddHelpers(head(ns), st, hm));
  }
}

/** Adds the names a binding list or parameter list binds. */
export function xaNteBindNames(bs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return acc;
  } else if ((symbolp(bs) && (!(bs === null)))) {
    return mapPut(acc, stringDowncase(al_str(bs)), true);
  } else if ((pairp(bs) === null)) {
    return acc;
  } else if ((symbolp(head(bs)) && (!(head(bs) === null)))) {
    return xaNteBindNames(tail(bs), mapPut(acc, stringDowncase(al_str(head(bs))), true));
  } else if ((pairp(head(bs)) && symbolp(head(head(bs))) && (!(head(head(bs)) === null)))) {
    return xaNteBindNames(tail(bs), mapPut(acc, stringDowncase(al_str(head(head(bs)))), true));
  } else {
    return xaNteBindNames(tail(bs), acc);
  }
}

/**
 * True when expression `e` (already erased) statically has base kind `code` in context `cx`
 * (`(hm ft st pcodes lenv notc)`): literals, typed parameters, guard forms, known builtin and user results.
 */
export function xaNteKnownP(e: unknown, code: unknown, cx: unknown): unknown {
  return (al_equal(code, 0n) || al_equal(xaNteKindOf(e, cx), code));
}

/**
 * Statically known base kind of an erased expression, or nil: fixnum, f64 and string literals (a BigInt literal
 * is not a fixnum), variables of the kind environment, guard forms, and known builtin and user results.
 */
export function xaNteKindOf(e: unknown, cx: unknown): unknown {
  if (f64p(e)) {
    return "f64";
  } else if (numberp(e)) {
    if (al_truthy(xaFixnumFits(e))) {
      return 1n;
    } else {
      return null;
    }
  } else if (stringp(e)) {
    return "str";
  } else if ((symbolp(e) && (!(e === null)))) {
    return xaSbGetVal(stringDowncase(al_str(e)), nth(4n, cx));
  } else if ((pairp(e) === null)) {
    return null;
  } else if ((symbolp(head(e)) === null)) {
    return null;
  } else if ((al_equal(al_str(head(e)), "quote") &&
    pairp(tail(e)) &&
    (numberp(nth(1n, e)) || f64p(nth(1n, e)) || stringp(nth(1n, e))))) {
    return xaNteKindOf(nth(1n, e), cx);
  } else if (al_equal(al_str(head(e)), "quote")) {
    return null;
  } else {
    return xaNteCallKind(stringDowncase(al_str(head(e))), e, cx);
  }
}

/** Call arm of `xa-nte-kind-of`: a guard identity, a user function or builtin result code. */
export function xaNteCallKind(hn: unknown, e: unknown, cx: unknown): unknown {
  const fe = xaSbGetVal(hn, nth(1n, cx));
  if (al_equal(hn, "__xa_ntguard")) {
    return nth(1n, e);
  } else if (al_truthy(xaSbHasP(hn, nth(6n, cx)))) {
    return null;
  } else if (pairp(fe)) {
    if (al_equal(tail(fe), 0n)) {
      return null;
    } else {
      return tail(fe);
    }
  } else if ((!(xaSbGetVal(hn, nth(0n, cx)) === null))) {
    return null;
  } else {
    const bt = xaTypBuiltinRet(xaBiName(hn), xaListLen(tail(e)));
    if ((al_equal(bt, 0n) || pairp(bt))) {
      return null;
    } else {
      return bt;
    }
  }
}

/**
 * Guard identity for an erased helper operand: the operand itself when its kind is known, else a let-bound
 * representation test raising the AIR entry-guard error.
 */
export function xaNteGuardExpr(e: unknown, code: unknown, raw: unknown, cx: unknown): unknown {
  if (al_truthy(xaNteKnownP(e, code, cx))) {
    return e;
  } else {
    const g = stringToSymbol("__xa_ntg");
    return [
      sym("__xa_ntguard"),
      code,
      [
        sym("let"),
        [[g, e]],
        [sym("if"), xaNtRepTest(g, raw, nth(2n, cx)), g, [sym("__xa_b_error"), "Runtime type error\n"]]
      ]
    ];
  }
}

/** Rewrites one helper call (exact arity) into its guard identity, or nil to keep the call. */
export function xaNteCall(h: unknown, args: unknown, cx: unknown): unknown {
  const kind = nth(0n, h);
  const code = nth(2n, h);
  const raw = nth(3n, h);
  const n = xaListLen(args);
  if ((al_eq(kind, sym("mk")) && al_equal(n, 1n))) {
    return xaNteGuardExpr(head(args), code, raw, cx);
  } else if ((al_eq(kind, sym("acc")) && al_equal(n, 1n))) {
    return xaNteGuardExpr(head(args), code, raw, cx);
  } else if ((al_eq(kind, sym("with")) && al_equal(n, 2n))) {
    const u = xaNteGuardExpr(head(args), code, raw, cx);
    const v = xaNteGuardExpr(nth(1n, args), code, raw, cx);
    if ((symbolp(u) || numberp(u) || stringp(u))) {
      return v;
    } else {
      return [sym("let"), [[stringToSymbol("__xa_ntu0"), u]], v];
    }
  } else if ((al_eq(kind, sym("pred")) && al_equal(n, 1n))) {
    const a = head(args);
    if ((symbolp(a) && (!(a === null)))) {
      return xaNtRepTest(a, raw, nth(2n, cx));
    } else {
      return [
        sym("let"),
        [[stringToSymbol("__xa_ntg"), a]],
        xaNtRepTest(stringToSymbol("__xa_ntg"), raw, nth(2n, cx))
      ];
    }
  } else {
    return null;
  }
}

/**
 * Erases one expression: casts vanish, unshadowed helper calls become guard identities, quoted data, vector literals,
 * and `case` datum keys are kept verbatim, and `cond` clauses are erased element by element.
 */
export function xaNteExpr(e: unknown, cx: unknown): unknown {
  if ((pairp(e) === null)) {
    return e;
  } else if ((symbolp(head(e)) === null)) {
    return xaNteList(e, cx, null);
  } else if ((head(e) === null)) {
    return xaNteList(e, cx, null);
  } else {
    const hn = stringDowncase(al_str(head(e)));
    if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
      return e;
    } else if ((al_truthy(xaNtCastHeadP(hn)) && pairp(tail(e)) && pairp(tail(tail(e))))) {
      return xaNteExpr(nth(2n, e), cx);
    } else if ((al_equal(hn, "case") && pairp(tail(e)))) {
      return cons(head(e), cons(head(xaNteList([nth(1n, e)], cx, null)), xaNteCaseCls(tail(tail(e)), cx, null)));
    } else if (al_equal(hn, "cond")) {
      return cons(head(e), xaNteCondCls(tail(e), cx, null));
    } else if ((al_equal(hn, "let") && pairp(tail(e)) && al_truthy(xaAsmProperListP(nth(1n, e))))) {
      return xaNteLet(e, cx);
    } else if ((al_equal(hn, "let*") && pairp(tail(e)) && al_truthy(xaAsmProperListP(nth(1n, e))))) {
      const r = xaNteLetstarBinds(nth(1n, e), cx, null);
      return cons(head(e), cons(head(r), xaNteList(tail(tail(e)), tail(r), null)));
    } else if ((al_truthy(xaStrIn(hn, "lambda", "fn-lambda")) && pairp(tail(e)))) {
      return cons(head(e), cons(nth(1n, e), xaNteList(tail(tail(e)), xaNteCxForget(cx, nth(1n, e)), null)));
    } else if ((al_truthy(xaStrIn(hn, "mv-let", "bind", "multiple-value-bind")) &&
      pairp(tail(e)) &&
      pairp(tail(tail(e))))) {
      return cons(
        head(e),
        cons(
          nth(1n, e),
          cons(
            head(xaNteList([nth(2n, e)], cx, null)),
            xaNteList(tail(tail(tail(e))), xaNteCxForget(cx, nth(1n, e)), null)
          )
        )
      );
    } else {
      const h = xaSbGetVal(hn, nth(0n, cx));
      const args = xaNteList(tail(e), cx, null);
      const r = ((pairp(h) && (xaSbHasP(hn, nth(6n, cx)) === null)) ? xaNteCall(h, args, cx) : null);
      if ((r === null)) {
        return cons(head(e), args);
      } else {
        return r;
      }
    }
  }
}

/** Erases `case` clause bodies while keeping each clause's datum key head verbatim. */
export function xaNteCaseCls(cls: unknown, cx: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return reverse(acc);
  } else if ((pairp(cls) === null)) {
    return xaRevPrepend(acc, cls);
  } else if ((pairp(head(cls)) && al_truthy(xaAsmProperListP(head(cls))))) {
    return xaNteCaseCls(tail(cls), cx, cons(cons(head(head(cls)), xaNteList(tail(head(cls)), cx, null)), acc));
  } else {
    return xaNteCaseCls(tail(cls), cx, cons(head(cls), acc));
  }
}

/** Erases each test and body expression of `cond` clauses without treating the clause pair as a call. */
export function xaNteCondCls(cls: unknown, cx: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return reverse(acc);
  } else if ((pairp(cls) === null)) {
    return xaRevPrepend(acc, cls);
  } else if ((pairp(head(cls)) && al_truthy(xaAsmProperListP(head(cls))))) {
    return xaNteCondCls(tail(cls), cx, cons(xaNteList(head(cls), cx, null), acc));
  } else {
    return xaNteCondCls(tail(cls), cx, cons(head(cls), acc));
  }
}

/** Context `cx` with the names a binder list binds removed from the kind environment and added to lexical shadows. */
export function xaNteCxForget(cx: unknown, bs: unknown): unknown {
  const env = xaNteForgetEnv(mapKeys(xaNteBindNames(bs, new Map())), nth(4n, cx));
  const shad = xaNteBindNames(bs, nth(6n, cx));
  return [nth(0n, cx), nth(1n, cx), nth(2n, cx), nth(3n, cx), env, nth(5n, cx), shad];
}

/** Removes every name of `ns` from kind environment `env`. */
export function xaNteForgetEnv(ns: unknown, env: unknown): unknown {
  if (((ns === null) || (env === null))) {
    return env;
  } else {
    return xaNteForgetEnv(tail(ns), mapDel(env, head(ns)));
  }
}

/**
 * Erases `let*` bindings in order, each initializer seeing the kinds and shadows of earlier binders; returns
 * `(bindings . cx)` with the body context.
 */
export function xaNteLetstarBinds(bs: unknown, cx: unknown, acc: unknown): unknown {
  if ((pairp(bs) === null)) {
    return cons(xaRevPrepend(acc, bs), cx);
  } else if ((pairp(head(bs)) && al_truthy(xaAsmProperListP(head(bs))))) {
    const b = cons(head(head(bs)), xaNteList(tail(head(bs)), cx, null));
    const nenv = xaNteLetEnv([b], nth(4n, cx), cx);
    const nshad = xaNteBindNames([b], nth(6n, cx));
    return xaNteLetstarBinds(tail(bs), xaNteCxEnvShad(cx, nenv, nshad), cons(b, acc));
  } else {
    return xaNteLetstarBinds(tail(bs), cx, cons(head(bs), acc));
  }
}

/** Context `cx` with updated kind environment `env` and lexical shadow set `shad`. */
export function xaNteCxEnvShad(cx: unknown, env: unknown, shad: unknown): unknown {
  return [nth(0n, cx), nth(1n, cx), nth(2n, cx), nth(3n, cx), env, nth(5n, cx), shad];
}

/** Erases a `let`, recording each binder's known base kind and lexical shadow for the body. */
export function xaNteLet(e: unknown, cx: unknown): unknown {
  const bs = xaNteLetBinds(nth(1n, e), cx, null);
  const lenv = xaNteLetEnv(bs, nth(4n, cx), cx);
  const shad = xaNteBindNames(bs, nth(6n, cx));
  const cx2 = [nth(0n, cx), nth(1n, cx), nth(2n, cx), nth(3n, cx), lenv, nth(5n, cx), shad];
  return cons(head(e), cons(bs, xaNteList(tail(tail(e)), cx2, null)));
}

/** Erased binding list of a `let`. */
export function xaNteLetBinds(bs: unknown, cx: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return reverse(acc);
  } else if ((pairp(head(bs)) && al_truthy(xaAsmProperListP(head(bs))))) {
    return xaNteLetBinds(tail(bs), cx, cons(cons(head(head(bs)), xaNteList(tail(head(bs)), cx, null)), acc));
  } else {
    return xaNteLetBinds(tail(bs), cx, cons(head(bs), acc));
  }
}

/**
 * Kind environment after a `let`: rebound names are forgotten, then two-element bindings whose erased initializer
 * has a statically known base kind (literal, guard, typed result) are recorded.
 */
export function xaNteLetEnv(bs: unknown, env: unknown, cx: unknown): unknown {
  if ((bs === null)) {
    return env;
  } else if ((pairp(head(bs)) && symbolp(head(head(bs))) && (!(head(head(bs)) === null)))) {
    const nm = stringDowncase(al_str(head(head(bs))));
    const init = ((pairp(tail(head(bs))) && (tail(tail(head(bs))) === null)) ? nth(1n, head(bs)) : null);
    const k0 = ((pairp(tail(head(bs))) && (tail(tail(head(bs))) === null)) ? xaNteKindOf(init, cx) : null);
    const k = (al_equal(k0, 0n) ? null : k0);
    return xaNteLetEnv(tail(bs), (
      (k === null)
        ? ((env === null) ? env : mapDel(env, nm))
        : mapPut(((env === null) ? new Map() : env), nm, k)
    ), cx);
  } else {
    return xaNteLetEnv(tail(bs), env, cx);
  }
}

/** Erases each element of a list, keeping an improper tail. */
export function xaNteList(xs: unknown, cx: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    return xaRevPrepend(acc, xs);
  } else {
    return xaNteList(tail(xs), cx, cons(xaNteExpr(head(xs), cx), acc));
  }
}

/** Parameter kind environment `name -> erased code` of one function from its parameter list and erased codes. */
export function xaNteParamEnv(ps: unknown, codes: unknown, acc: unknown): unknown {
  if (((pairp(ps) === null) || (pairp(codes) === null))) {
    return acc;
  } else {
    const p = head(ps);
    const nm = ((symbolp(p) && (!(p === null))) ? stringDowncase(al_str(p)) : ((pairp(p) && symbolp(head(p)) && (!(head(p) === null))) ? stringDowncase(al_str(head(p))) : null));
    return xaNteParamEnv(tail(ps), tail(codes), (((nm === null) || al_equal(head(codes), 0n)) ? acc : mapPut(acc, nm, head(codes))));
  }
}

/** Erases the bodies of every function in `names` (the record's slot 3 holds its body forms). */
export function xaNteFuns(names: unknown, funs: unknown, hm: unknown, ft: unknown, st: unknown, notc: unknown): unknown {
  if ((names === null)) {
    return funs;
  } else {
    const frec = xaSbGetVal(head(names), funs);
    if (((pairp(frec) === null) || (pairp(tail(tail(tail(frec)))) === null))) {
      return xaNteFuns(tail(names), funs, hm, ft, st, notc);
    } else {
      const fe = xaSbGetVal(head(names), ft);
      const penv = xaNteParamEnv(nth(2n, frec), (pairp(fe) ? head(fe) : null), new Map());
      const shad = xaNteBindNames(nth(2n, frec), new Map());
      const cx = [hm, ft, st, null, penv, notc, shad];
      const nbody = xaNteList(nth(3n, frec), cx, null);
      const nrec = cons(
        nth(0n, frec),
        cons(nth(1n, frec), cons(nth(2n, frec), cons(nbody, tail(tail(tail(tail(frec)))))))
      );
      return xaNteFuns(tail(names), mapPut(funs, head(names), nrec), hm, ft, st, notc);
    }
  }
}

/** Replaces the `__xa_ntguard` markers the rewriting left with their plain guard expressions. */
export function xaNteUnmark(e: unknown): unknown {
  if ((pairp(e) === null)) {
    return e;
  } else if ((symbolp(head(e)) && al_equal(al_str(head(e)), "quote"))) {
    return e;
  } else if ((symbolp(head(e)) && al_equal(al_str(head(e)), "__xa_ntguard"))) {
    return xaNteUnmark(nth(2n, e));
  } else {
    return xaNteUnmarkList(e, null);
  }
}

/** List loop of `xa-nte-unmark`. */
export function xaNteUnmarkList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    return xaRevPrepend(acc, xs);
  } else {
    return xaNteUnmarkList(tail(xs), cons(xaNteUnmark(head(xs)), acc));
  }
}

/**
 * Erases a module whose stypes declare newtypes: tables, fixed-parameter codes, function bodies and top-level
 * forms; sets ` ?nt_erased`. `ft` and `st` are the tables to erase and store.
 */
export function xaNteCmodWith(mod: unknown, ft: unknown, st: unknown): unknown {
  const hm = xaNteHelpers(xaNteNames(st), st, new Map());
  const notc = al_bool((!(xaNthSafe(6n, xaCmodCflags(mod)) === null)));
  const keep = (al_truthy(xaCmodContractsP(mod)) ? true : null);
  const hm2 = (al_truthy(keep) ? xaNteDropRefined(hm, st) : hm);
  const ft1 = xaNteFtab(ft, st);
  const funs = xaNteFuns(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), hm2, ft1, st, notc);
  const tops = xaCmodXcmtops(mod);
  const ntops = (
    (tops === null)
      ? tops
      : xaNteList(tops, [hm2, ft1, st, null, new Map(), notc, new Map()], null)
  );
  const pfx = xaCmodXcmobjpfx(mod);
  const ord = (
    (stringp(pfx) && (al_len(pfx) > 0n))
      ? xaCmodXcmfunord(mod)
      : xaNteLiveOrd(xaCmodXcmfunord(mod), funs, hm2, ntops, xaCmodXcmexports(mod))
  );
  const v = tail(tail(tail(mod)));
  const fix = xaCmodXcmfixparams(mod);
  const mod1 = xaCmodWithV(
    mod,
    mapPut(mapPut(mapPut(mapPut(v, 0n, funs), 1n, ord), 4n, ntops), 17n, ((fix === null) ? fix : xaNteCode(fix, st)))
  );
  return xaCmodSetTyptbl(mod1, [ft1, xaNteSt0(st)]);
}

/**
 * Adds every symbol name occurring in the forms of proper list `cur` (quoted data skipped) to set `acc`, keeping
 * the pending list tails on `stk` so a nested list costs one cons instead of one per element.
 */
export function xaNteSyms(cur: unknown, stk: unknown, acc: unknown): unknown {
  if ((!pairp(cur))) {
    if ((stk === null)) {
      return acc;
    } else {
      return xaNteSyms(head(stk), tail(stk), acc);
    }
  } else {
    const e = head(cur);
    if ((symbolp(e) && (!(e === null)))) {
      return xaNteSyms(tail(cur), stk, mapPut(acc, stringDowncase(al_str(e)), true));
    } else if ((pairp(e) === null)) {
      return xaNteSyms(tail(cur), stk, acc);
    } else if ((symbolp(head(e)) && al_equal(al_str(head(e)), "quote"))) {
      return xaNteSyms(tail(cur), stk, acc);
    } else if (al_truthy(xaAsmProperListP(e))) {
      return xaNteSyms(e, ((tail(cur) === null) ? stk : cons(tail(cur), stk)), acc);
    } else {
      return xaNteSyms(tail(cur), stk, acc);
    }
  }
}

/** Symbols referenced by the bodies of the non-helper functions of `names`. */
export function xaNteRefSyms(names: unknown, funs: unknown, hm: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    const frec = xaSbGetVal(head(names), funs);
    return xaNteRefSyms(tail(names), funs, hm, (
      (al_truthy(xaSbHasP(head(names), hm)) || (pairp(frec) === null))
        ? acc
        : xaNteSyms([nth(3n, frec)], null, acc)
    ));
  }
}

/**
 * Function order without the erased helpers nothing references any more (exported helpers stay), so an erased
 * program carries no dead wrapper functions.
 */
export function xaNteLiveOrd(names: unknown, funs: unknown, hm: unknown, tops: unknown, exps: unknown): unknown {
  const refs = xaNteRefSyms(names, funs, hm, xaNteSyms([tops], null, new Map()));
  return xaNteLiveOrdLoop(names, hm, refs, exps, null);
}

/** Filter loop of `xa-nte-live-ord`. */
export function xaNteLiveOrdLoop(names: unknown, hm: unknown, refs: unknown, exps: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else if ((al_truthy(xaSbHasP(head(names), hm)) &&
    (xaSbHasP(head(names), refs) === null) &&
    (member(head(names), exps) === null))) {
    return xaNteLiveOrdLoop(tail(names), hm, refs, exps, acc);
  } else {
    return xaNteLiveOrdLoop(tail(names), hm, refs, exps, cons(head(names), acc));
  }
}

/** Drops the helpers of refined newtypes from the rewrite map, so under `--check-contracts` they stay calls. */
export function xaNteDropRefined(hm: unknown, st: unknown): unknown {
  return xaNteDropRefinedLoop(mapKeys(hm), hm, st);
}

/** Loop of `xa-nte-drop-refined`. */
export function xaNteDropRefinedLoop(ks: unknown, hm: unknown, st: unknown): unknown {
  if ((ks === null)) {
    return hm;
  } else {
    const h = (hm.get(head(ks)) ?? null);
    const m = xaSbGetVal((" ?ntmeta:" + nth(1n, h)), st);
    return xaNteDropRefinedLoop(tail(ks), (
      (pairp(m) && (!(nth(5n, m) === null)) && (!(al_eq(nth(0n, h), sym("pred")))))
        ? mapDel(hm, head(ks))
        : hm
    ), st);
  }
}

/** Erases `mod` once (idempotent through ` ?nt_erased`); a module without newtypes is returned unchanged. */
export function xaNteCmod(mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const st = ((tt === null) ? null : head(tail(tt)));
  if (((xaNteNeededP(st) === null) || al_truthy(xaSbHasP(" ?nt_erased", st)))) {
    return mod;
  } else {
    return xaNteFinish(xaNteCmodWith(mod, head(tt), st));
  }
}

/** Removes the internal guard markers from the erased module's function bodies and top-level forms. */
export function xaNteFinish(mod: unknown): unknown {
  const funs = xaNteFinishFuns(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod));
  const tops = xaCmodXcmtops(mod);
  const v = tail(tail(tail(mod)));
  return xaCmodWithV(
    mod,
    mapPut(mapPut(v, 0n, funs), 4n, ((tops === null) ? tops : xaNteUnmarkList(tops, null)))
  );
}

/** Loop of `xa-nte-finish` over function records. */
export function xaNteFinishFuns(names: unknown, funs: unknown): unknown {
  if ((names === null)) {
    return funs;
  } else {
    const frec = xaSbGetVal(head(names), funs);
    return xaNteFinishFuns(tail(names), (
      (pairp(frec) && pairp(tail(tail(tail(frec)))))
        ? mapPut(funs, head(names), cons(
          nth(0n, frec),
          cons(
            nth(1n, frec),
            cons(nth(2n, frec), cons(xaNteUnmarkList(nth(3n, frec), null), tail(tail(tail(tail(frec))))))
          )
        ))
        : funs
    ));
  }
}

/** True when a code tree still holds a nominal code. */
export function xaNteCodeLeftP(c: unknown): unknown {
  return xaNtCodeHasNtP(c);
}

/** First function-type entry of `ks` that still holds a nominal code, or nil. */
export function xaNteFtLeft(ks: unknown, ft: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xaNteCodeLeftP((ft.get(head(ks)) ?? null)))) {
    return head(ks);
  } else {
    return xaNteFtLeft(tail(ks), ft);
  }
}

/**
 * True when a form of proper list `cur` still holds a cast (quoted data skipped); pending list tails wait on `stk`,
 * so the walk conses once per nested list and converts each head symbol to a string once.
 */
export function xaNteCastLeftP(cur: unknown, stk: unknown): unknown {
  if ((!pairp(cur))) {
    if ((stk === null)) {
      return null;
    } else {
      return xaNteCastLeftP(head(stk), tail(stk));
    }
  } else if ((pairp(head(cur)) === null)) {
    return xaNteCastLeftP(tail(cur), stk);
  } else {
    const e = head(cur);
    const hs = ((symbolp(head(e)) && (!(head(e) === null))) ? al_str(head(e)) : null);
    if (al_equal(hs, "quote")) {
      return xaNteCastLeftP(tail(cur), stk);
    } else if ((al_truthy(hs) && al_truthy(xaNtCastHeadP(hs)))) {
      return true;
    } else if (al_truthy(xaAsmProperListP(e))) {
      return xaNteCastLeftP(e, ((tail(cur) === null) ? stk : cons(tail(cur), stk)));
    } else {
      return xaNteCastLeftP(tail(cur), stk);
    }
  }
}

/** First function of `names` whose body still holds a cast, or nil. */
export function xaNteFnCastLeft(names: unknown, funs: unknown): unknown {
  if ((names === null)) {
    return null;
  } else if (al_truthy((() => {
    const frec = xaSbGetVal(head(names), funs);
    return (pairp(frec) ? xaNteCastLeftP([nth(3n, frec)], null) : null);
  })())) {
    return head(names);
  } else {
    return xaNteFnCastLeft(tail(names), funs);
  }
}

/**
 * Fails the build when a module with newtypes reaches a representation consumer unerased, or when any nominal
 * code or cast survived erasure.
 */
export function xaNteAssertDone(mod: unknown): unknown {
  const tt = xaCmodTyptbl(mod);
  const ft = ((tt === null) ? null : head(tt));
  const st = ((tt === null) ? null : head(tail(tt)));
  if ((xaNteNeededP(st) === null)) {
    return mod;
  } else if ((xaSbHasP(" ?nt_erased", st) === null)) {
    throw new Error("Internal error: newtype erasure did not run");
  } else {
    const fl = ((ft === null) ? null : xaNteFtLeft(mapKeys(ft), ft));
    const cl = xaNteFnCastLeft(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod));
    if ((!(fl === null))) {
      throw new Error(("Internal error: newtype code nt:" + (fl + " survived erasure")));
    } else if ((!(cl === null))) {
      throw new Error(("Internal error: newtype code nt:" + (cl + " survived erasure")));
    } else {
      return mod;
    }
  }
}

/**
 * Shared frontend tail: with no newtype, today's `-O2` precheck, transforms and type pass byte for byte; with one,
 * nominal checks and erasure first, then a rebuilt `-O2` table, the `-O2` steps on the erased module and the
 * final type pass. Returns `(module . deferred-check)` like `xa-air-prep-cmod-tail`.
 */
/** @caps (!jit !try) */
export function xaNteStage(mod1c: unknown, mres0: unknown, o2: unknown, preDone: unknown, deferGtyp: unknown): unknown {
  const tt = xaCmodTyptbl(mod1c);
  const st = ((tt === null) ? null : head(tail(tt)));
  if ((xaNteNeededP(st) === null)) {
    const mod1pre = (al_truthy(o2) ? xaO2PrecheckModWith(mod1c, mres0) : mod1c);
    const mod1t0 = (al_truthy(o2) ? nth(0n, xaO2TransformModMresOpts(mod1pre, mres0, preDone)) : mod1pre);
    const mod1t = (
      al_eq(o2, sym("size"))
        ? xaCmodSetO2(mod1t0, cons(sym("size"), tail(xaCmodXcmo2(mod1t0))))
        : mod1t0
    );
    return xaInferTypesModCore(mod1t, al_bool((!al_truthy(preDone))), true, deferGtyp);
  } else {
    const notc = al_bool((!(xaNthSafe(6n, xaCmodCflags(mod1c)) === null)));
    const mode = (
      al_truthy(notc)
        ? xaNteCmod(mod1c)
        : head(xaInferTypesModCore(mod1c, al_bool((!al_truthy(preDone))), null, null))
    );
    const _d = xaNteAssertDone(mode);
    const mres1 = (al_truthy(o2) ? xaO2MresBuild(xaCmodXcmfunord(mode), xaCmodXcmfuns(mode), null) : null);
    const mod1pre = (al_truthy(o2) ? xaO2PrecheckModWith(mode, mres1) : mode);
    const mod1t0 = (al_truthy(o2) ? nth(0n, xaO2TransformModMresOpts(mod1pre, mres1, true)) : mod1pre);
    const mod1t = (
      al_eq(o2, sym("size"))
        ? xaCmodSetO2(mod1t0, cons(sym("size"), tail(xaCmodXcmo2(mod1t0))))
        : mod1t0
    );
    const tr = xaInferTypesModCore(mod1t, null, true, null);
    return cons(xaNteAssertDone(head(tr)), tail(tr));
  }
}

/** Validates a seven-element `(__xa_newtype_meta name ntparams tparams base field preds)` record. */
export function xaNteValidMetaP(m: unknown): unknown {
  return (
    pairp(m)
      ? (
        al_truthy(xaAsmProperListP(m))
          ? (
            al_equal(xaListLen(m), 7n)
              ? (
                al_truthy(xaNteLcNameP(nth(1n, m)))
                  ? (
                    numberp(nth(2n, m))
                      ? (
                        (nth(2n, m) >= 0n)
                          ? (
                            al_truthy(xaAsmProperListP(nth(3n, m)))
                              ? (
                                al_equal(xaListLen(nth(3n, m)), nth(2n, m))
                                  ? (
                                    al_truthy(xaNteLcNamesP(nth(3n, m)))
                                      ? (
                                        al_truthy((
                                          symbolp(nth(4n, m))
                                            ? true
                                            : (
                                              pairp(nth(4n, m))
                                                ? (al_truthy(xaAsmProperListP(nth(4n, m))) ? symbolp(head(nth(4n, m))) : null)
                                                : null
                                            )
                                        ))
                                          ? (
                                            (!(nth(4n, m) === null))
                                              ? (
                                                al_truthy(xaNteCleanP([nth(4n, m)]))
                                                  ? (
                                                    al_truthy(xaNteLcNameP(nth(5n, m)))
                                                      ? (al_truthy(xaAsmProperListP(nth(6n, m))) ? xaNteCleanP([nth(6n, m)]) : null)
                                                      : null
                                                  )
                                                  : null
                                              )
                                              : null
                                          )
                                          : null
                                      )
                                      : null
                                  )
                                  : null
                              )
                              : null
                          )
                          : null
                      )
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

/** True for a non-empty lowercase name string. */
export function xaNteLcNameP(s: unknown): unknown {
  return (stringp(s) && (al_bool((al_len(s) > 0n)) && al_equal(stringDowncase(s), s)));
}

/** True when every element is a non-empty lowercase name string. */
export function xaNteLcNamesP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xaNteLcNameP(head(xs)))) {
    return xaNteLcNamesP(tail(xs));
  } else {
    return null;
  }
}

/** True when a published form tree holds no internal `__xa_` symbol and no non-data atom. */
export function xaNteCleanP(stk: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else if (pairp(head(stk))) {
    return xaNteCleanP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    al_truthy(stringEqAt(stringDowncase(al_str(head(stk))), 0n, "__xa_")))) {
    return null;
  } else if (((head(stk) === null) || symbolp(head(stk)) || numberp(head(stk)) || stringp(head(stk)))) {
    return xaNteCleanP(tail(stk));
  } else {
    return null;
  }
}

/** Lowercased newtype names of the records among `metas` (raw meta forms). */
export function xaNteMetaNames(metas: unknown, acc: unknown): unknown {
  if ((pairp(metas) === null)) {
    return acc;
  } else if (al_truthy(xaNtMetaFormP(head(metas)))) {
    return xaNteMetaNames(tail(metas), cons(nth(1n, head(metas)), acc));
  } else {
    return xaNteMetaNames(tail(metas), acc);
  }
}

/**
 * Lowercased symbol name with one leading `!` (unique) or `&` (borrow) sigil stripped, matching the linker's
 * `xal-t21a-strip-sigil`, so `&Buf` and `!Buf` mention newtype `buf`.
 */
export function xaNteStripSigil(s: unknown): unknown {
  if (((al_len(s) > 1n) && (al_equal(al_sub(s, 0n, 1n), "!") || al_equal(al_sub(s, 0n, 1n), "&")))) {
    return al_sub(s, 1n, al_len(s));
  } else {
    return s;
  }
}

/**
 * True when a form tree mentions one of the newtype names `ns` as a symbol, bare or behind a `!` / `&` sigil (quoted
 * data included: signature stubs carry types only).
 */
export function xaNteMentionsP(stk: unknown, ns: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    al_truthy(member(xaNteStripSigil(stringDowncase(al_str(head(stk)))), ns)))) {
    return true;
  } else if (pairp(head(stk))) {
    return xaNteMentionsP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), ns);
  } else {
    return xaNteMentionsP(tail(stk), ns);
  }
}

/**
 * True when an interface needs the `(__xa_xif_feat "t21")` marker: it publishes a newtype record or a signature
 * that mentions a newtype (local or imported).
 */
export function xaNteIfaceT21P(pubMetas: unknown, defs: unknown, ns: unknown): unknown {
  return (
    (!(xaNteMetaNames(pubMetas, null) === null))
      ? true
      : ((!(ns === null)) ? xaNteMentionsP([defs, pubMetas], ns) : null)
  );
}

/** True when one interface item is a Wave-T21 record: a newtype record, or a signature mentioning a newtype of `ns`. */
export function xaNteItemT21P(it: unknown, ns: unknown): unknown {
  if (al_truthy(xaXifItemKindP(it, "xif-meta"))) {
    return al_or(
      xaNtMetaFormP(nth(1n, it)),
      () => (
        (!(ns === null))
          ? (pairp(nth(1n, it)) ? xaNteMentionsP([tail(nth(1n, it))], ns) : null)
          : null
      )
    );
  } else if (al_truthy(xaXifItemKindP(it, "xif-sig"))) {
    return ((!(ns === null)) ? xaNteMentionsP([nth(3n, it)], ns) : null);
  } else {
    return null;
  }
}

/** Newtype names published by the newtype records among interface items. */
export function xaNteItemNames(items: unknown, acc: unknown): unknown {
  if ((pairp(items) === null)) {
    return acc;
  } else if ((al_truthy(xaXifItemKindP(head(items), "xif-meta")) &&
    al_truthy(xaNtMetaFormP(nth(1n, head(items)))))) {
    return xaNteItemNames(tail(items), cons(nth(1n, nth(1n, head(items))), acc));
  } else {
    return xaNteItemNames(tail(items), acc);
  }
}

/**
 * Group check over interface items: a Wave-T21 record outside any producer group, or inside a group whose
 * `(xif-unit <idx> <t21-p>)` boundary says nil, is rejected. Returns the items with the boundaries dropped.
 */
export function xaNteChkGroups(items: unknown, ns: unknown, cur: unknown, ok: unknown, acc: unknown): unknown {
  if ((pairp(items) === null)) {
    return reverse(acc);
  } else if (al_truthy(xaXifItemKindP(head(items), "xif-unit"))) {
    const b = head(items);
    return xaNteChkGroups(tail(items), ns, (pairp(tail(b)) ? nth(1n, b) : "?"), (pairp(tail(b)) && (pairp(tail(tail(b))) && al_bool((!(nth(2n, b) === null))))), acc);
  } else if (((ok === null) && al_truthy(xaNteItemT21P(head(items), ns)))) {
    throw new Error(("cross-unit interface of " + ((numberp(cur) ? al_str(cur) : al_str(cur)) + " uses Wave-T21 records without the t21 marker")));
  } else {
    return xaNteChkGroups(tail(items), ns, cur, ok, cons(head(items), acc));
  }
}

/** True when interface items carry at least one producer boundary. */
export function xaNteHasUnitsP(items: unknown): unknown {
  if ((pairp(items) === null)) {
    return null;
  } else if (al_truthy(xaXifItemKindP(head(items), "xif-unit"))) {
    return true;
  } else {
    return xaNteHasUnitsP(tail(items));
  }
}

/**
 * Validates and flattens linker-provided interface items: without boundaries a list must hold no Wave-T21 record
 * unless it carries the t21 marker of a direct (single-producer) import; with boundaries every group is checked.
 */
export function xaNteItems(items: unknown): unknown {
  const ns = xaNteItemNames(items, null);
  if (al_truthy(xaNteHasUnitsP(items))) {
    return xaNteChkGroups(items, ns, "?", null, null);
  } else if ((ns === null)) {
    return items;
  } else if (al_truthy(xaNteHasT21MarkerP(items))) {
    return items;
  } else {
    return xaNteChkGroups(items, ns, "?", null, null);
  }
}

/** True when interface items include the `(__xa_xif_feat "t21")` marker. */
export function xaNteHasT21MarkerP(items: unknown): unknown {
  if ((pairp(items) === null)) {
    return null;
  } else if ((al_truthy(xaXifItemKindP(head(items), "xif-meta")) &&
    pairp(nth(1n, head(items))) &&
    symbolp(head(nth(1n, head(items)))) &&
    al_equal(al_str(head(nth(1n, head(items)))), "__xa_xif_feat") &&
    al_equal(tail(nth(1n, head(items))), ["t21"]))) {
    return true;
  } else {
    return xaNteHasT21MarkerP(tail(items));
  }
}

/**
 * User spelling of a published signature: internal `(__xa_ntu N B)` prints as the bare affine `N` and
 * `(__xa_ntb N B)` as `&N`, so XIF1 text never carries internal heads.
 */
export function xaNteUserSpell(e: unknown): unknown {
  if ((pairp(e) === null)) {
    return e;
  } else if (al_truthy(xaNtNtuP(e))) {
    return nth(1n, e);
  } else if (al_truthy(xaNtNtbP(e))) {
    const r = nth(1n, e);
    if (pairp(r)) {
      return cons(stringToSymbol(("&" + al_str(head(r)))), tail(r));
    } else {
      return stringToSymbol(("&" + al_str(r)));
    }
  } else {
    return xaNteSpellList(e, null);
  }
}

/** List loop of `xa-nte-user-spell`, keeping an improper tail. */
export function xaNteSpellList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    return xaRevPrepend(acc, xs);
  } else {
    return xaNteSpellList(tail(xs), cons(xaNteUserSpell(head(xs)), acc));
  }
}

/**
 * Ownership reconstruction for imported signatures: every `(xif-sig name arity stub)` stub has its `!N`, `&N` and
 * bare affine `N` types rewritten from the imported newtype records before slot extraction (no-op without one).
 */
export function xaNteRwItems(items: unknown, ifm: unknown): unknown {
  if ((xaNteMetaNames(ifm, null) === null)) {
    return items;
  } else {
    return xaNteRwItemsLoop(items, xaNtCollectBases(ifm, new Map()), null);
  }
}

/** Loop of `xa-nte-rw-items`. */
export function xaNteRwItemsLoop(items: unknown, tbl: unknown, acc: unknown): unknown {
  if ((pairp(items) === null)) {
    return reverse(acc);
  } else if ((al_truthy(xaXifItemKindP(head(items), "xif-sig")) && pairp(tail(tail(tail(head(items))))))) {
    const it = head(items);
    return xaNteRwItemsLoop(tail(items), tbl, cons([head(it), nth(1n, it), nth(2n, it), xaNtRwExpr(nth(3n, it), tbl)], acc));
  } else {
    return xaNteRwItemsLoop(tail(items), tbl, cons(head(items), acc));
  }
}

