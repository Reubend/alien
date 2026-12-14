// [Alien pure view (ts) | 123 fns, 0 structs | 0 effectful]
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

/**
 * Polymorphic type inference and checking for built-in length, list, pair, and map primitives (`vec-len`, `len`,
 * `list`, `cons`, `car`/`cdr`/`cadr`/`cddr`, `nth`/`elt`, `reverse`, `append`, `make-map`/`map-*`); returns `nil` if unhandled.
 */
export function xaGtypEvalBiPoly(hn: unknown, argc: unknown, args_orig: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  return al_or(
    xaGtypEvalBiPolyVec(hn, argc, arg_vals, state, dyn),
    () => al_or(
      xaGtypEvalBiPolyActor(hn, argc, arg_vals, state, dyn),
      () => al_or(
        xaGtypEvalBiPolyCons(hn, argc, args_orig, arg_vals, state, dyn),
        () => al_or(
          xaGtypReadNegChk(hn, head(arg_vals), state, xaGtypEvalBiPolyCxr(hn, argc, arg_vals, state, dyn)),
          () => al_or(
            xaGtypReadNegChk(hn, head(arg_vals), state, xaGtypEvalBiPolyCaar(hn, argc, arg_vals, state, dyn)),
            () => al_or(
              xaGtypReadNegChk(hn, (al_equal(hn, "nth") ? nth(1n, arg_vals) : head(arg_vals)), state, xaGtypEvalBiPolySeq(hn, argc, args_orig, arg_vals, state, dyn)),
              () => xaGtypEvalBiPolyMap(hn, argc, args_orig, arg_vals, state, dyn)
            )
          )
        )
      )
    )
  );
}

/**
 * `eval-bi-poly` answer `res` of a read (`car`/`cdr`/`cadr`/`cddr`, `nth`, `elt`) from the container type `tc`, refused
 * when it is `any` while `tc` owes a negative effect obligation (`xa-gtyp-vecref-neg-chk`), as a heterogeneous
 * `(list 1 pure-g)` does; nil when the bucket did not handle the call.
 */
// local
function xaGtypReadNegChk(hn: unknown, tc: unknown, state: unknown, res: unknown): unknown {
  if ((res === null)) {
    return null;
  } else {
    return xaGtypVecrefNegChk(hn, tc, null, state, res);
  }
}

/** `eval-bi-poly` bucket for `vec-len`/`len`: bare-tagged arguments raise, every other shape resolves to `i64`. */
// local
function xaGtypEvalBiPolyVec(hn: unknown, argc: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  if ((al_equal(hn, "vec-len") && al_equal(argc, 1n))) {
    const t0 = xaGtypDeref(head(arg_vals), head(dyn));
    if ((pairp(t0) && al_equal(head(t0), "?"))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-len expected non-nullable vec, got " + xaGtypFmtEval(t0, head(dyn), null)))));
    } else if (al_truthy(xaGtypIsPvecTypeP(t0))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-len expected vec, got " + xaGtypFmtEval(t0, head(dyn), null)))));
    } else if ((al_truthy(xaGtypNoLenP(t0)) ||
      (al_truthy(xaGtypOrP(t0)) && al_truthy(xaGtypOrNonVecP(nth(1n, t0)))))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-len expected vec, got " + xaGtypFmtEval(t0, head(dyn), null)))));
    } else if ((al_truthy(xaGtypVecTpP(t0)) ||
      (stringp(xaGtypTpRefKind(t0)) && al_truthy(xaTypIsStructP(xaGtypTpRefKind(t0)))) ||
      al_equal(t0, "__err__") ||
      (pairp(t0) &&
        al_equal(head(t0), "g") &&
        (!(al_truthy(xaStrIn(nth(1n, t0), "list", "pair", "map", "pvec", "future", "pid"))))))) {
      return cons("i64", dyn);
    } else if ((pairp(t0) && al_equal(head(t0), "tp"))) {
      const dyn1 = xaGtypChkArgPairs(hn, arg_vals, ["vec"], state, dyn);
      return cons("i64", dyn1);
    } else if ((al_truthy(xaGtypNonvecKnownP(t0)) && al_truthy(xaGtypGenCtxP(state)))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to vec-len expected vec, got " + xaGtypFmtEval(t0, head(dyn), null)))));
    } else {
      return cons("i64", dyn);
    }
  } else if ((al_equal(hn, "len") && al_equal(argc, 1n))) {
    const t0 = xaGtypDeref(head(arg_vals), head(dyn));
    if ((al_truthy(xaGtypNoLenP(t0)) ||
      (al_truthy(xaGtypOrP(t0)) && al_truthy(xaGtypOrNonLenP(nth(1n, t0)))) ||
      (al_truthy(xaGtypNolenKnownP(t0)) && al_truthy(xaGtypGenCtxP(state))))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to len expected str, vec, map, slice, or list, got " + xaGtypFmtEval(t0, head(dyn), null)))));
    } else {
      return cons("i64", dyn);
    }
  } else {
    return null;
  }
}

/**
 * `eval-bi-poly` bucket for concurrency ops (`force`, `send`, `monitor`): verifies `(future T)` / `(pid M)` shapes
 * and feeds unknown destinations through unification variables so later calls narrow them.
 */
// local
function xaGtypEvalBiPolyActor(hn: unknown, argc: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  if ((al_equal(hn, "force") && al_equal(argc, 1n))) {
    const t0 = xaGtypDeref(head(arg_vals), head(dyn));
    if (((t0 === null) || al_equal(t0, "__err__") || al_equal(t0, "future"))) {
      return cons(null, dyn);
    } else if (al_equal(xaGtypTpRefKind(t0), "future")) {
      return xaGtypVecrefNegChk(
        hn,
        t0,
        null,
        state,
        cons((al_truthy(al_vec_ref(state, 10n)) ? xaGtypTpElem(t0, "#v") : null), dyn)
      );
    } else if ((pairp(t0) &&
      al_equal(head(t0), "g") &&
      al_equal(nth(1n, t0), "future") &&
      al_equal(xaListLen(nth(2n, t0)), 1n))) {
      return cons(xaGtypResolveEval(head(nth(2n, t0)), head(dyn), null), dyn);
    } else if ((pairp(t0) && al_equal(head(t0), "uv"))) {
      const gid = tail(dyn);
      const uv = ["uv", gid];
      const dyn1 = cons(head(dyn), (gid + 1n));
      const dyn2 = xaGtypChkArgPairs(hn, arg_vals, [["g", "future", [uv]]], state, dyn1);
      return cons(xaGtypResolveEval(uv, head(dyn2), null), dyn2);
    } else {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to force expected future, got " + xaGtypFmtEval(t0, head(dyn), null)))));
    }
  } else if ((al_equal(hn, "send") && al_equal(argc, 2n))) {
    const t0 = xaGtypDeref(nth(0n, arg_vals), head(dyn));
    if (((t0 === null) || al_equal(t0, "__err__") || al_equal(t0, "pid"))) {
      return cons(null, dyn);
    } else if ((pairp(t0) && al_equal(head(t0), "uv"))) {
      const gid = tail(dyn);
      const uv = ["uv", gid];
      const __th_1 = cons(head(dyn), (gid + 1n));
      const __th_2 = xaGtypChkArgPairs(hn, [nth(0n, arg_vals)], [["g", "pid", [uv]]], state, __th_1);
      const __th_3 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], [uv], state, __th_2);
      return cons(null, __th_3);
    } else if ((pairp(t0) &&
      al_equal(head(t0), "g") &&
      al_equal(nth(1n, t0), "pid") &&
      al_equal(xaListLen(nth(2n, t0)), 1n))) {
      return cons(null, xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], [head(nth(2n, t0))], state, dyn));
    } else if ((al_truthy(xaGtypOrP(t0)) && al_truthy(xaGtypAllPidP(nth(1n, t0))))) {
      return cons(null, xaGtypSendOrMsg(nth(1n, t0), nth(1n, arg_vals), state, dyn));
    } else {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to send expected pid, got " + xaGtypFmtEval(t0, head(dyn), null)))));
    }
  } else if ((al_equal(hn, "monitor") && al_equal(argc, 1n))) {
    const t0 = xaGtypDeref(head(arg_vals), head(dyn));
    if (((t0 === null) || al_equal(t0, "__err__") || al_equal(t0, "pid"))) {
      return cons(null, dyn);
    } else if ((pairp(t0) && al_equal(head(t0), "uv"))) {
      return cons(null, dyn);
    } else if ((pairp(t0) && al_equal(head(t0), "g") && al_equal(nth(1n, t0), "pid"))) {
      return cons(null, dyn);
    } else if ((al_truthy(xaGtypOrP(t0)) && al_truthy(xaGtypAllPidP(nth(1n, t0))))) {
      return cons(null, dyn);
    } else {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to monitor expected pid, got " + xaGtypFmtEval(t0, head(dyn), null)))));
    }
  } else {
    return null;
  }
}

/**
 * `eval-bi-poly` bucket for `list`/`cons`: builds a closed union for a `list`, specializes `cons` into `(list E)`
 * when the tail is a known list (filling bottom slots), otherwise forms `(pair A B)`.
 */
// local
function xaGtypEvalBiPolyCons(hn: unknown, argc: unknown, args_orig: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  if (al_equal(hn, "list")) {
    if ((arg_vals === null)) {
      return cons("nil", dyn);
    } else {
      const jr = xaGtypJoinList(arg_vals, dyn, al_vec_ref(state, 10n));
      const jt = head(jr);
      const dyn1 = tail(jr);
      if (al_equal(jt, "__het__")) {
        const sub1 = head(dyn1);
        const hl = xaGtypMkHetList(arg_vals, sub1);
        if ((al_truthy(al_vec_ref(state, 10n)) &&
          (xaNthSafe(2n, hl) === null) &&
          al_truthy(xaGtypAnyFnP(arg_vals, sub1)) &&
          (xaGtypAnyTpP(arg_vals, sub1) === null))) {
          return cons(["g", "list", [xaGtypMkOr(xaGtypResolveList(arg_vals, sub1, null))]], dyn1);
        } else {
          return cons(hl, dyn1);
        }
      } else if (al_equal(jt, "__err__")) {
        const gid = tail(dyn1);
        return cons(["g", "list", [["uv", gid]]], cons(head(dyn1), (gid + 1n)));
      } else if ((jt === null)) {
        return cons("list", dyn1);
      } else {
        return cons(["g", "list", [jt]], dyn1);
      }
    }
  } else if ((al_equal(hn, "cons") && al_equal(argc, 2n))) {
    return xaGtypEvalBiConsArm(args_orig, arg_vals, state, dyn);
  } else {
    return null;
  }
}

/**
 * `cons` arm helper: keeps the `(list E)` shape when consing onto a known list (filling `E`'s bottoms from the head,
 * and strict-joining typed pids when compatible), and otherwise synthesizes `(pair A B)`.
 */
// local
function xaGtypEvalBiConsArm(args_orig: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  const ta0 = xaGtypDerefRaw(nth(0n, arg_vals), head(dyn));
  const ta = xaGtypStripVecTp(ta0);
  const tb = xaGtypDerefRaw(nth(1n, arg_vals), head(dyn));
  if ((al_truthy(xaGtypLitNilP(nth(1n, args_orig))) || al_equal(tb, "nil"))) {
    if (((ta === null) || al_equal(ta, "__err__"))) {
      return cons("pair", dyn);
    } else {
      return cons(["g", "pair", [ta, "nil"]], dyn);
    }
  } else if ((pairp(tb) &&
    al_equal(head(tb), "g") &&
    al_equal(nth(1n, tb), "list") &&
    al_equal(xaListLen(nth(2n, tb)), 1n))) {
    const eb = xaGtypDeref(head(nth(2n, tb)), head(dyn));
    const sp = al_vec_ref(state, 10n);
    if (al_truthy(xaGtypJaWashP(ta, head(nth(2n, tb)), head(dyn)))) {
      return cons(["g", "pair", [ta, tb]], dyn);
    } else if ((al_truthy(sp) &&
      (al_truthy(xaGtypTypeHasTypedPidP(ta, head(dyn))) ||
        al_truthy(xaGtypTypeHasTypedPidP(eb, head(dyn)))) &&
      al_truthy(head(xaGtypCompatOne(ta0, xaGtypBotExp(ta, head(nth(2n, tb)), head(dyn)), dyn))))) {
      const jr = xaGtypJoinList([ta, eb], dyn, true);
      if (((head(jr) === null) || al_equal(head(jr), "__het__"))) {
        return cons(["g", "pair", [ta, tb]], dyn);
      } else {
        return cons(["g", "list", [head(jr)]], tail(jr));
      }
    } else {
      const ur = xaGtypCompatOne(ta0, xaGtypBotExp(ta, head(nth(2n, tb)), head(dyn)), dyn);
      if (al_truthy(head(ur))) {
        const dyn1 = tail(ur);
        const rt = xaGtypResolveEval(tb, head(dyn1), null);
        return cons(
          (
            al_truthy(xaGtypLitBotP(rt))
              ? ["g", "list", [xaGtypBotKeep(ta, head(nth(2n, rt)), head(dyn1))]]
              : rt
          ),
          dyn1
        );
      } else {
        return cons(["g", "pair", [ta, tb]], dyn);
      }
    }
  } else {
    return cons(["g", "pair", [ta, tb]], dyn);
  }
}

/**
 * `eval-bi-poly` bucket for `car`/`cdr`/`cadr`/`cddr`: shared pair/list projection semantics with `opt`-aware wrap
 * and gen-ctx strict-type errors for statically non-pair arguments.
 */
// local
function xaGtypEvalBiPolyCxr(hn: unknown, argc: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  if ((al_equal(hn, "car") && al_equal(argc, 1n))) {
    const subst = head(dyn);
    const t0 = xaGtypDeref(head(arg_vals), subst);
    const uw = xaGtypUnwrapOptLoop(t0, subst, null);
    const base = head(uw);
    const optp = tail(uw);
    if ((al_equal(base, "nil") || al_equal(xaGtypTpRefKind(base), "nil"))) {
      return cons("nil", dyn);
    } else if (al_equal(xaGtypTpRefKind(base), "pair")) {
      return cons(
        (al_truthy(al_vec_ref(state, 10n)) ? xaGtypOptRes(xaGtypTpElem(base, "#0"), optp, subst) : null),
        dyn
      );
    } else if ((pairp(base) &&
      al_equal(head(base), "g") &&
      al_equal(nth(1n, base), "pair") &&
      al_equal(xaListLen(nth(2n, base)), 2n))) {
      return cons(xaGtypOptRes(nth(0n, nth(2n, base)), optp, subst), dyn);
    } else if ((pairp(base) &&
      al_equal(head(base), "g") &&
      al_equal(nth(1n, base), "list") &&
      al_equal(xaListLen(nth(2n, base)), 1n))) {
      return cons(xaGtypOptRes(nth(0n, nth(2n, base)), optp, subst), dyn);
    } else if ((pairp(base) && al_equal(head(base), "h") && al_equal(nth(1n, base), "list"))) {
      return xaGtypHlistCarRes(base, optp, state, dyn);
    } else if ((al_truthy(xaGtypNonPairP(base)) &&
      ((!(xaSbHasP(" ?has_gen", al_vec_ref(state, 3n)) === null)) ||
        (!(xaSbGetVal(al_vec_ref(state, 0n), al_vec_ref(state, 2n)) === null)) ||
        (!(xaSbGetVal((" ?gfn:" + al_vec_ref(state, 0n)), al_vec_ref(state, 3n)) === null))))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to car expected pair/list, got " + xaGtypFmtEval(t0, subst, null)))));
    } else {
      return cons(null, dyn);
    }
  } else if ((al_equal(hn, "cdr") && al_equal(argc, 1n))) {
    const subst = head(dyn);
    const t0 = xaGtypDeref(head(arg_vals), subst);
    const uw = xaGtypUnwrapOptLoop(t0, subst, null);
    const base = head(uw);
    const optp = tail(uw);
    if ((al_equal(base, "nil") || al_equal(xaGtypTpRefKind(base), "nil"))) {
      return cons("nil", dyn);
    } else if (al_equal(xaGtypTpRefKind(base), "pair")) {
      return cons(
        (al_truthy(al_vec_ref(state, 10n)) ? xaGtypOptRes(xaGtypTpElem(base, "#1"), optp, subst) : null),
        dyn
      );
    } else if ((pairp(base) &&
      al_equal(head(base), "g") &&
      al_equal(nth(1n, base), "pair") &&
      al_equal(xaListLen(nth(2n, base)), 2n))) {
      return cons(xaGtypOptRes(nth(1n, nth(2n, base)), optp, subst), dyn);
    } else if ((pairp(base) &&
      al_equal(head(base), "g") &&
      al_equal(nth(1n, base), "list") &&
      al_equal(xaListLen(nth(2n, base)), 1n))) {
      return cons(xaGtypOptRes(base, optp, subst), dyn);
    } else if (al_truthy(xaGtypHlistCdrKeepP(base, state, subst))) {
      return cons(xaGtypOptRes(base, optp, subst), dyn);
    } else if ((al_truthy(xaGtypNonPairP(base)) &&
      ((!(xaSbHasP(" ?has_gen", al_vec_ref(state, 3n)) === null)) ||
        (!(xaSbGetVal(al_vec_ref(state, 0n), al_vec_ref(state, 2n)) === null)) ||
        (!(xaSbGetVal((" ?gfn:" + al_vec_ref(state, 0n)), al_vec_ref(state, 3n)) === null))))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to cdr expected pair/list, got " + xaGtypFmtEval(t0, subst, null)))));
    } else {
      return cons(null, dyn);
    }
  } else if ((al_equal(hn, "cadr") && al_equal(argc, 1n))) {
    const subst = head(dyn);
    const t0 = xaGtypDeref(head(arg_vals), subst);
    const uw = xaGtypUnwrapOptLoop(t0, subst, null);
    const base = head(uw);
    const optp = tail(uw);
    if ((al_equal(base, "nil") || al_equal(xaGtypTpRefKind(base), "nil"))) {
      return cons("nil", dyn);
    } else if (al_equal(xaGtypTpRefKind(base), "pair")) {
      return cons(
        (
          al_truthy(al_vec_ref(state, 10n))
            ? xaGtypOptRes(xaGtypTpElem(base, "#1#0"), optp, subst)
            : null
        ),
        dyn
      );
    } else if ((pairp(base) &&
      al_equal(head(base), "g") &&
      al_equal(nth(1n, base), "list") &&
      al_equal(xaListLen(nth(2n, base)), 1n))) {
      return cons(xaGtypOptRes(nth(0n, nth(2n, base)), optp, subst), dyn);
    } else if ((pairp(base) && al_equal(head(base), "h") && al_equal(nth(1n, base), "list"))) {
      return xaGtypHlistCarRes(base, optp, state, dyn);
    } else if ((pairp(base) &&
      al_equal(head(base), "g") &&
      al_equal(nth(1n, base), "pair") &&
      al_equal(xaListLen(nth(2n, base)), 2n))) {
      const bw = xaGtypUnwrapOptLoop(nth(1n, nth(2n, base)), subst, optp);
      const tb = head(bw);
      const opt2 = tail(bw);
      if ((al_equal(tb, "nil") || al_equal(xaGtypTpRefKind(tb), "nil"))) {
        return cons("nil", dyn);
      } else if (al_equal(xaGtypTpRefKind(tb), "pair")) {
        return cons(
          (al_truthy(al_vec_ref(state, 10n)) ? xaGtypOptRes(xaGtypTpElem(tb, "#0"), opt2, subst) : null),
          dyn
        );
      } else if ((pairp(tb) &&
        al_equal(head(tb), "g") &&
        al_equal(nth(1n, tb), "pair") &&
        al_equal(xaListLen(nth(2n, tb)), 2n))) {
        return cons(xaGtypOptRes(nth(0n, nth(2n, tb)), opt2, subst), dyn);
      } else if ((pairp(tb) &&
        al_equal(head(tb), "g") &&
        al_equal(nth(1n, tb), "list") &&
        al_equal(xaListLen(nth(2n, tb)), 1n))) {
        return cons(xaGtypOptRes(nth(0n, nth(2n, tb)), opt2, subst), dyn);
      } else if ((al_truthy(xaGtypNonPairP(tb)) &&
        ((!(xaSbHasP(" ?has_gen", al_vec_ref(state, 3n)) === null)) ||
          (!(xaSbGetVal(al_vec_ref(state, 0n), al_vec_ref(state, 2n)) === null)) ||
          (!(xaSbGetVal((" ?gfn:" + al_vec_ref(state, 0n)), al_vec_ref(state, 3n)) === null))))) {
        throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to cadr expected pair/list, got " + xaGtypFmtEval(t0, subst, null)))));
      } else {
        return cons(null, dyn);
      }
    } else if ((al_truthy(xaGtypNonPairP(base)) &&
      ((!(xaSbHasP(" ?has_gen", al_vec_ref(state, 3n)) === null)) ||
        (!(xaSbGetVal(al_vec_ref(state, 0n), al_vec_ref(state, 2n)) === null)) ||
        (!(xaSbGetVal((" ?gfn:" + al_vec_ref(state, 0n)), al_vec_ref(state, 3n)) === null))))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to cadr expected pair/list, got " + xaGtypFmtEval(t0, subst, null)))));
    } else {
      return cons(null, dyn);
    }
  } else if ((al_equal(hn, "cddr") && al_equal(argc, 1n))) {
    const subst = head(dyn);
    const t0 = xaGtypDeref(head(arg_vals), subst);
    const uw = xaGtypUnwrapOptLoop(t0, subst, null);
    const base = head(uw);
    const optp = tail(uw);
    if ((al_equal(base, "nil") || al_equal(xaGtypTpRefKind(base), "nil"))) {
      return cons("nil", dyn);
    } else if (al_equal(xaGtypTpRefKind(base), "pair")) {
      return cons(
        (
          al_truthy(al_vec_ref(state, 10n))
            ? xaGtypOptRes(xaGtypTpElem(base, "#1#1"), optp, subst)
            : null
        ),
        dyn
      );
    } else if ((pairp(base) &&
      al_equal(head(base), "g") &&
      al_equal(nth(1n, base), "list") &&
      al_equal(xaListLen(nth(2n, base)), 1n))) {
      return cons(xaGtypOptRes(base, optp, subst), dyn);
    } else if (al_truthy(xaGtypHlistCdrKeepP(base, state, subst))) {
      return cons(xaGtypOptRes(base, optp, subst), dyn);
    } else if ((pairp(base) &&
      al_equal(head(base), "g") &&
      al_equal(nth(1n, base), "pair") &&
      al_equal(xaListLen(nth(2n, base)), 2n))) {
      const bw = xaGtypUnwrapOptLoop(nth(1n, nth(2n, base)), subst, optp);
      const tb = head(bw);
      const opt2 = tail(bw);
      if ((al_equal(tb, "nil") || al_equal(xaGtypTpRefKind(tb), "nil"))) {
        return cons("nil", dyn);
      } else if (al_equal(xaGtypTpRefKind(tb), "pair")) {
        return cons(
          (al_truthy(al_vec_ref(state, 10n)) ? xaGtypOptRes(xaGtypTpElem(tb, "#1"), opt2, subst) : null),
          dyn
        );
      } else if ((pairp(tb) &&
        al_equal(head(tb), "g") &&
        al_equal(nth(1n, tb), "pair") &&
        al_equal(xaListLen(nth(2n, tb)), 2n))) {
        return cons(xaGtypOptRes(nth(1n, nth(2n, tb)), opt2, subst), dyn);
      } else if ((pairp(tb) &&
        al_equal(head(tb), "g") &&
        al_equal(nth(1n, tb), "list") &&
        al_equal(xaListLen(nth(2n, tb)), 1n))) {
        return cons(xaGtypOptRes(tb, opt2, subst), dyn);
      } else if ((al_truthy(xaGtypNonPairP(tb)) &&
        ((!(xaSbHasP(" ?has_gen", al_vec_ref(state, 3n)) === null)) ||
          (!(xaSbGetVal(al_vec_ref(state, 0n), al_vec_ref(state, 2n)) === null)) ||
          (!(xaSbGetVal((" ?gfn:" + al_vec_ref(state, 0n)), al_vec_ref(state, 3n)) === null))))) {
        throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to cddr expected pair/list, got " + xaGtypFmtEval(t0, subst, null)))));
      } else {
        return cons(null, dyn);
      }
    } else if ((al_truthy(xaGtypNonPairP(base)) &&
      ((!(xaSbHasP(" ?has_gen", al_vec_ref(state, 3n)) === null)) ||
        (!(xaSbGetVal(al_vec_ref(state, 0n), al_vec_ref(state, 2n)) === null)) ||
        (!(xaSbGetVal((" ?gfn:" + al_vec_ref(state, 0n)), al_vec_ref(state, 3n)) === null))))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to cddr expected pair/list, got " + xaGtypFmtEval(t0, subst, null)))));
    } else {
      return cons(null, dyn);
    }
  } else {
    return null;
  }
}

/**
 * `eval-bi-poly` bucket for `caar`/`cdar` and rigid-tp `assoc`/`member`: preserves opaque derived element types
 * under `--strict-types` so narrowed rigid pair/list parameters never erase to `any`.
 */
// local
function xaGtypEvalBiPolyCaar(hn: unknown, argc: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  if (((al_equal(hn, "caar") || al_equal(hn, "cdar")) && al_equal(argc, 1n))) {
    const subst = head(dyn);
    const t0 = xaGtypDeref(head(arg_vals), subst);
    const uw = xaGtypUnwrapOptLoop(t0, subst, null);
    const base = head(uw);
    const optp = tail(uw);
    const isCaar = al_equal(hn, "caar");
    if ((al_equal(base, "nil") || al_equal(xaGtypTpRefKind(base), "nil"))) {
      return cons("nil", dyn);
    } else if (al_equal(xaGtypTpRefKind(base), "pair")) {
      return cons(
        (
          al_truthy(al_vec_ref(state, 10n))
            ? xaGtypOptRes(xaGtypTpElem(base, (al_truthy(isCaar) ? "#0#0" : "#0#1")), optp, subst)
            : null
        ),
        dyn
      );
    } else if ((pairp(base) &&
      al_equal(head(base), "g") &&
      ((al_equal(nth(1n, base), "list") && al_equal(xaListLen(nth(2n, base)), 1n)) ||
        (al_equal(nth(1n, base), "pair") && al_equal(xaListLen(nth(2n, base)), 2n))))) {
      const aw = xaGtypUnwrapOptLoop(nth(0n, nth(2n, base)), subst, optp);
      const ta = head(aw);
      const opt2 = tail(aw);
      if ((al_equal(ta, "nil") || al_equal(xaGtypTpRefKind(ta), "nil"))) {
        return cons("nil", dyn);
      } else if (al_equal(xaGtypTpRefKind(ta), "pair")) {
        return cons(
          (
            al_truthy(al_vec_ref(state, 10n))
              ? xaGtypOptRes(xaGtypTpElem(ta, (al_truthy(isCaar) ? "#0" : "#1")), opt2, subst)
              : null
          ),
          dyn
        );
      } else if ((pairp(ta) &&
        al_equal(head(ta), "g") &&
        al_equal(nth(1n, ta), "pair") &&
        al_equal(xaListLen(nth(2n, ta)), 2n))) {
        return cons(xaGtypOptRes(nth((al_truthy(isCaar) ? 0n : 1n), nth(2n, ta)), opt2, subst), dyn);
      } else if ((pairp(ta) &&
        al_equal(head(ta), "g") &&
        al_equal(nth(1n, ta), "list") &&
        al_equal(xaListLen(nth(2n, ta)), 1n))) {
        return cons(xaGtypOptRes((al_truthy(isCaar) ? nth(0n, nth(2n, ta)) : ta), opt2, subst), dyn);
      } else if ((al_truthy(xaGtypNonPairP(ta)) &&
        ((!(xaSbHasP(" ?has_gen", al_vec_ref(state, 3n)) === null)) ||
          (!(xaSbGetVal(al_vec_ref(state, 0n), al_vec_ref(state, 2n)) === null)) ||
          (!(xaSbGetVal((" ?gfn:" + al_vec_ref(state, 0n)), al_vec_ref(state, 3n)) === null))))) {
        throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" expected nested pair/list, got " + xaGtypFmtEval(t0, subst, null)))))));
      } else {
        return cons(null, dyn);
      }
    } else if ((al_truthy(xaGtypNonPairP(base)) &&
      ((!(xaSbHasP(" ?has_gen", al_vec_ref(state, 3n)) === null)) ||
        (!(xaSbGetVal(al_vec_ref(state, 0n), al_vec_ref(state, 2n)) === null)) ||
        (!(xaSbGetVal((" ?gfn:" + al_vec_ref(state, 0n)), al_vec_ref(state, 3n)) === null))))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" expected pair/list, got " + xaGtypFmtEval(t0, subst, null)))))));
    } else {
      return cons(null, dyn);
    }
  } else if (((al_equal(hn, "assoc") || al_equal(hn, "member")) && al_equal(argc, 2n))) {
    return xaGtypEvalAssocMember(hn, xaGtypDeref(nth(1n, arg_vals), head(dyn)), state, dyn);
  } else {
    return null;
  }
}

/**
 * `eval-bi-poly` bucket for sequence ops (`nth`, `elt`, `reverse`, `append`): carries indexed element types, tuples
 * delegate to `vecref`, and reverse keeps the full list shape.
 */
// local
function xaGtypEvalBiPolySeq(hn: unknown, argc: unknown, args_orig: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  if ((al_equal(hn, "nth") && al_equal(argc, 2n))) {
    const t1 = xaGtypDeref(nth(1n, arg_vals), head(dyn));
    if ((pairp(t1) &&
      al_equal(head(t1), "g") &&
      al_equal(nth(1n, t1), "list") &&
      al_equal(xaListLen(nth(2n, t1)), 1n))) {
      const dyn1 = xaGtypChkArgPairs(hn, [nth(0n, arg_vals)], ["i64"], state, dyn);
      return cons(xaGtypResolveEval(head(nth(2n, t1)), head(dyn1), null), dyn1);
    } else if ((pairp(t1) &&
      al_equal(head(t1), "g") &&
      al_equal(nth(1n, t1), "pair") &&
      al_equal(xaListLen(nth(2n, t1)), 2n))) {
      const dyn1 = xaGtypChkArgPairs(hn, [nth(0n, arg_vals)], ["i64"], state, dyn);
      return xaGtypPairNth(head(args_orig), t1, state, dyn1);
    } else if ((al_equal(t1, "nil") || al_equal(xaGtypTpRefKind(t1), "nil"))) {
      const dyn1 = xaGtypChkArgPairs(hn, [nth(0n, arg_vals)], ["i64"], state, dyn);
      return cons("nil", dyn1);
    } else if ((pairp(t1) && al_equal(head(t1), "h") && al_equal(nth(1n, t1), "list"))) {
      const dyn1 = xaGtypChkArgPairs(hn, [nth(0n, arg_vals)], ["i64"], state, dyn);
      return xaGtypHlistElem(xaNthSafe(2n, t1), state, dyn1);
    } else {
      const gid = tail(dyn);
      const uv = ["uv", gid];
      const dyn1 = cons(head(dyn), (gid + 1n));
      const dyn2 = xaGtypChkArgPairs(hn, arg_vals, ["i64", ["g", "list", [uv]]], state, dyn1);
      const rt = xaGtypResolveEval(uv, head(dyn2), null);
      return cons(xaGtypOwnUvOrNil(rt, gid), dyn2);
    }
  } else if ((al_equal(hn, "elt") && al_equal(argc, 2n))) {
    const t0 = xaGtypDeref(nth(0n, arg_vals), head(dyn));
    if ((pairp(t0) &&
      al_equal(head(t0), "g") &&
      al_equal(xaListLen(nth(2n, t0)), 1n) &&
      (al_equal(nth(1n, t0), "list") || al_equal(nth(1n, t0), "vec")))) {
      const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
      return cons(xaGtypResolveEval(head(nth(2n, t0)), head(dyn1), null), dyn1);
    } else if ((pairp(t0) &&
      al_equal(head(t0), "g") &&
      al_equal(nth(1n, t0), "pair") &&
      al_equal(xaListLen(nth(2n, t0)), 2n))) {
      const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
      return xaGtypPairNth(nth(1n, args_orig), t0, state, dyn1);
    } else if ((pairp(t0) &&
      al_equal(head(t0), "h") &&
      (al_equal(nth(1n, t0), "list") || al_equal(nth(1n, t0), "vec")))) {
      const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
      const idx = nth(1n, args_orig);
      const lits = xaNthSafe(2n, t0);
      if ((al_equal(nth(1n, t0), "vec") && pairp(lits) && numberp(idx) && (!f64p(idx)))) {
        const n = xaListLen(lits);
        const ridx = ((idx < 0n) ? (n + idx) : idx);
        if (((ridx >= 0n) && (ridx < n))) {
          return cons(xaGtypResolveEval(nth(ridx, lits), head(dyn1), null), dyn1);
        } else {
          return xaGtypVecrefHetDyn(lits, state, dyn1);
        }
      } else if (al_equal(nth(1n, t0), "list")) {
        return xaGtypHlistElem(lits, state, dyn1);
      } else {
        return xaGtypVecrefHetDyn(lits, state, dyn1);
      }
    } else if ((al_equal(t0, "str") || al_equal(xaGtypTpRefKind(t0), "str"))) {
      const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
      return cons("str", dyn1);
    } else if (al_equal(xaGtypTpRefKind(t0), "nil")) {
      const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
      return cons("nil", dyn1);
    } else if (al_truthy(xaStrIn(xaGtypTpRefKind(t0), "vec", "pair"))) {
      const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
      return cons((al_truthy(al_vec_ref(state, 10n)) ? xaGtypTpElem(t0, "#e") : null), dyn1);
    } else if (((pairp(t0) && al_equal(head(t0), "g") && al_equal(nth(1n, t0), "tuple")) ||
      al_truthy(xaGtypNomStructOrAdtP(t0)))) {
      return xaGtypEvalVecref("at", args_orig, arg_vals, cons(null, null), state, dyn);
    } else if ((pairp(t0) && al_equal(head(t0), "?"))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to elt expected non-nullable sequence, got " + xaGtypFmtEval(t0, head(dyn), null)))));
    } else if ((al_truthy(xaGtypIsPvecTypeP(t0)) ||
      al_equal(t0, "map") ||
      (al_truthy(xaGtypScalarStrP(t0)) && (!(al_equal(t0, "str"))) && (!(al_equal(t0, "nil")))) ||
      (pairp(t0) && al_equal(head(t0), "fn")) ||
      (pairp(t0) &&
        al_equal(head(t0), "tp") &&
        (!(al_truthy(xaStrIn(xaGtypTpRefKind(t0), "vec", "str", "pair", "nil"))))) ||
      (al_truthy(xaGtypOrP(t0)) && al_truthy(xaGtypOrNonIdxP(nth(1n, t0)))) ||
      (pairp(t0) &&
        (al_equal(head(t0), "g") || al_equal(head(t0), "m")) &&
        (al_equal(nth(1n, t0), "map") || al_equal(nth(1n, t0), "future"))))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to elt expected sequence, got " + xaGtypFmtEval(t0, head(dyn), null)))));
    } else {
      const dyn1 = xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], ["i64"], state, dyn);
      return cons(null, dyn1);
    }
  } else if ((al_equal(hn, "reverse") && al_equal(argc, 1n))) {
    const t0 = xaGtypDeref(head(arg_vals), head(dyn));
    if ((al_equal(t0, "nil") || al_equal(xaGtypTpRefKind(t0), "nil"))) {
      return cons("nil", dyn);
    } else if (al_equal(xaGtypTpRefKind(t0), "pair")) {
      return cons(xaGtypTpDerived(t0, "#rev", "pair"), dyn);
    } else if ((pairp(t0) &&
      al_equal(head(t0), "g") &&
      al_equal(nth(1n, t0), "list") &&
      al_equal(xaListLen(nth(2n, t0)), 1n))) {
      return cons(t0, dyn);
    } else if ((pairp(t0) &&
      al_equal(head(t0), "g") &&
      al_equal(nth(1n, t0), "pair") &&
      al_equal(xaListLen(nth(2n, t0)), 2n))) {
      return xaGtypReversePair(t0, state, dyn);
    } else if ((pairp(t0) && al_equal(head(t0), "h") && al_equal(nth(1n, t0), "list"))) {
      return cons(t0, dyn);
    } else {
      return cons(null, dyn);
    }
  } else if (al_equal(hn, "append")) {
    const _ok = xaGtypChkAppendArgs(arg_vals, state, head(dyn));
    return xaGtypEvalAppend(arg_vals, dyn, al_vec_ref(state, 10n));
  } else {
    return null;
  }
}

/**
 * `eval-bi-poly` bucket for `map` ops (make-map/map, map-put, map-get/get, map-has/has, map-del/del, map-keys,
 * map-merge, map-from-pairs): generic unification with k/v uvars seeded on unknown destinations.
 */
// local
function xaGtypEvalBiPolyMap(hn: unknown, argc: unknown, args_orig: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  if (((al_equal(hn, "make-map") || al_equal(hn, "map")) && al_equal(argc, 0n))) {
    const gid = tail(dyn);
    return cons(["m", "map", [["uv", gid], ["uv", (gid + 1n)]]], cons(head(dyn), (gid + 2n)));
  } else if ((al_equal(hn, "map-put") && al_equal(argc, 3n))) {
    const tm = xaGtypDeref(nth(0n, arg_vals), head(dyn));
    if (((tm === null) || al_equal(tm, "map"))) {
      return xaGtypUpdKeepNeg(hn, tail(arg_vals), cons("map", dyn), state);
    } else if (al_equal(xaGtypTpRefKind(tm), "map")) {
      return xaGtypUpdKeepNeg(hn, tail(arg_vals), cons(xaGtypTpDerived(tm, "#p", "map"), dyn), state);
    } else if ((pairp(tm) &&
      al_equal(head(tm), "m") &&
      al_equal(nth(1n, tm), "map") &&
      al_equal(xaListLen(nth(2n, tm)), 2n))) {
      return xaGtypPutInferredMapChk(hn, nth(2n, tm), nth(1n, arg_vals), nth(2n, arg_vals), state, dyn);
    } else {
      const gid = tail(dyn);
      const uk = ["uv", gid];
      const uv = ["uv", (gid + 1n)];
      const mexp = ["g", "map", [uk, uv]];
      const dyn1 = cons(head(dyn), (gid + 2n));
      const dyn2 = xaGtypChkArgPairs(hn, arg_vals, [mexp, uk, uv], state, dyn1);
      return cons(xaGtypResolveEval(mexp, head(dyn2), null), dyn2);
    }
  } else if (((al_equal(hn, "map-get") || al_equal(hn, "get")) && al_equal(argc, 2n))) {
    const tm = xaGtypDeref(nth(0n, arg_vals), head(dyn));
    if (al_equal(xaGtypTpRefKind(tm), "map")) {
      return xaGtypVecrefNegChk(
        hn,
        tm,
        null,
        state,
        cons((al_truthy(al_vec_ref(state, 10n)) ? xaGtypTpElem(tm, "#v") : null), dyn)
      );
    } else if ((pairp(tm) &&
      al_equal(head(tm), "m") &&
      al_equal(nth(1n, tm), "map") &&
      al_equal(xaListLen(nth(2n, tm)), 2n))) {
      const mk0 = xaGtypDeref(nth(0n, nth(2n, tm)), head(dyn));
      const ek = (al_equal(mk0, "__het__") ? null : mk0);
      const dyn1 = xaGtypChkArgPairs(hn, tail(arg_vals), [ek], state, dyn);
      return cons(xaGtypGetClaimVal(nth(1n, nth(2n, tm)), head(dyn1)), dyn1);
    } else {
      const gid = tail(dyn);
      const uk = ["uv", gid];
      const uv = ["uv", (gid + 1n)];
      const mexp = ["g", "map", [uk, uv]];
      const dyn1 = xaGtypChkArgPairs(hn, arg_vals, [mexp, uk], state, cons(head(dyn), (gid + 2n)));
      return cons(xaGtypGetClaimVal(uv, head(dyn1)), dyn1);
    }
  } else if (((al_equal(hn, "map-has") || al_equal(hn, "has")) && al_equal(argc, 2n))) {
    const tm = xaGtypDeref(nth(0n, arg_vals), head(dyn));
    if (al_equal(xaGtypTpRefKind(tm), "map")) {
      return cons("bool", dyn);
    } else if ((pairp(tm) &&
      al_equal(head(tm), "m") &&
      al_equal(nth(1n, tm), "map") &&
      al_equal(xaListLen(nth(2n, tm)), 2n))) {
      const mk0 = xaGtypDeref(nth(0n, nth(2n, tm)), head(dyn));
      const ek = (al_equal(mk0, "__het__") ? null : mk0);
      return cons("bool", xaGtypChkArgPairs(hn, tail(arg_vals), [ek], state, dyn));
    } else {
      const gid = tail(dyn);
      const uk = ["uv", gid];
      const uv = ["uv", (gid + 1n)];
      const mexp = ["g", "map", [uk, uv]];
      const __th_1 = cons(head(dyn), (gid + 2n));
      const __th_2 = xaGtypChkArgPairs(hn, arg_vals, [mexp, uk], state, __th_1);
      return cons("bool", __th_2);
    }
  } else if (((al_equal(hn, "map-del") || al_equal(hn, "del")) && al_equal(argc, 2n))) {
    const tm = xaGtypDeref(nth(0n, arg_vals), head(dyn));
    if (((tm === null) || al_equal(tm, "map"))) {
      return cons("map", dyn);
    } else if (al_equal(xaGtypTpRefKind(tm), "map")) {
      return cons(xaGtypTpDerived(tm, "#d", "map"), dyn);
    } else if ((pairp(tm) &&
      al_equal(head(tm), "m") &&
      al_equal(nth(1n, tm), "map") &&
      al_equal(xaListLen(nth(2n, tm)), 2n))) {
      const mk0 = xaGtypDeref(nth(0n, nth(2n, tm)), head(dyn));
      const ek = (al_equal(mk0, "__het__") ? null : mk0);
      const dyn1 = xaGtypChkArgPairs(hn, tail(arg_vals), [ek], state, dyn);
      return cons(xaGtypResolveEval(tm, head(dyn1), null), dyn1);
    } else {
      const gid = tail(dyn);
      const uk = ["uv", gid];
      const uv = ["uv", (gid + 1n)];
      const mexp = ["g", "map", [uk, uv]];
      const dyn1 = cons(head(dyn), (gid + 2n));
      const dyn2 = xaGtypChkArgPairs(hn, arg_vals, [mexp, uk], state, dyn1);
      return cons(xaGtypResolveEval(mexp, head(dyn2), null), dyn2);
    }
  } else if ((al_equal(hn, "map-keys") && al_equal(argc, 1n))) {
    const gid = tail(dyn);
    const uk = ["uv", gid];
    const uv = ["uv", (gid + 1n)];
    const mexp = ["g", "map", [uk, uv]];
    const dyn1 = cons(head(dyn), (gid + 2n));
    const dyn2 = xaGtypChkArgPairs(hn, arg_vals, [mexp], state, dyn1);
    const rk = xaGtypResolveEval(uk, head(dyn2), null);
    if (((xaGtypOwnUvOrNil(rk, gid) === null) || al_equal(rk, "__het__"))) {
      const _n = xaGtypVecrefNegChk(hn, xaGtypDeref(head(arg_vals), head(dyn)), null, state, cons(null, dyn2));
      return cons("list", dyn2);
    } else {
      return cons(["g", "list", [rk]], dyn2);
    }
  } else if ((al_equal(hn, "map-merge") && al_equal(argc, 2n))) {
    return xaGtypEvalBiPolyMapMerge(hn, arg_vals, state, dyn);
  } else if ((al_equal(hn, "map-from-pairs") && al_equal(argc, 1n))) {
    const t0 = xaGtypDeref(head(arg_vals), head(dyn));
    if ((pairp(t0) &&
      al_equal(head(t0), "h") &&
      al_equal(nth(1n, t0), "list") &&
      al_truthy(al_vec_ref(state, 10n)) &&
      pairp(xaNthSafe(2n, t0)))) {
      const hr = xaGtypMapFromPairsHlist(xaNthSafe(2n, t0), state, dyn);
      if ((!(hr === null))) {
        return xaGtypUpdKeepNeg(hn, arg_vals, hr, state);
      } else {
        const gid = tail(dyn);
        const pexp = ["g", "list", [["g", "pair", [["uv", gid], ["uv", (gid + 1n)]]]]];
        const dyn2 = xaGtypChkArgPairs(hn, arg_vals, [pexp], state, cons(head(dyn), (gid + 2n)));
        return xaGtypUpdKeepNeg(hn, arg_vals, cons("map", dyn2), state);
      }
    } else if (((t0 === null) ||
      al_equal(t0, "__err__") ||
      al_equal(t0, "list") ||
      (pairp(t0) && al_equal(head(t0), "h") && al_equal(nth(1n, t0), "list")))) {
      return xaGtypUpdKeepNeg(hn, arg_vals, cons("map", dyn), state);
    } else {
      const gid = tail(dyn);
      const uk = ["uv", gid];
      const uv = ["uv", (gid + 1n)];
      const pexp = ["g", "list", [["g", "pair", [uk, uv]]]];
      const dyn1 = cons(head(dyn), (gid + 2n));
      const dyn2 = xaGtypChkArgPairs(hn, arg_vals, [pexp], state, dyn1);
      const rk = xaGtypResolveEval(uk, head(dyn2), null);
      const rv = xaGtypResolveEval(uv, head(dyn2), null);
      if (((xaGtypOwnUvOrNil(rk, gid) === null) || (xaGtypOwnUvOrNil(rv, (gid + 1n)) === null))) {
        return xaGtypUpdKeepNeg(hn, arg_vals, cons("map", dyn2), state);
      } else {
        return cons(["g", "map", [rk, rv]], dyn2);
      }
    }
  } else {
    return null;
  }
}

/**
 * `map-merge` arm of `xa-gtyp-eval-bi-poly-map`: preserves refined rigid-map provenance and strict-mode typed-pid
 * protocols across merged maps.
 */
// local
function xaGtypEvalBiPolyMapMerge(hn: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  const t0 = xaGtypDeref(nth(0n, arg_vals), head(dyn));
  const t1 = xaGtypDeref(nth(1n, arg_vals), head(dyn));
  if ((al_equal(t0, "__err__") || al_equal(t1, "__err__"))) {
    return cons("__err__", dyn);
  } else if ((al_equal(xaGtypTpRefKind(t0), "map") || al_equal(xaGtypTpRefKind(t1), "map"))) {
    const gid = tail(dyn);
    const m0 = ["g", "map", [["uv", gid], ["uv", (gid + 1n)]]];
    const m1 = ["g", "map", [["uv", (gid + 2n)], ["uv", (gid + 3n)]]];
    const dyn1 = xaGtypChkArgPairs(hn, arg_vals, [m0, m1], state, cons(head(dyn), (gid + 4n)));
    const base = (al_equal(xaGtypTpRefKind(t0), "map") ? t0 : t1);
    return xaGtypUpdKeepNeg(hn, [t0, t1], cons(xaGtypTpDerived(base, "#m", "map"), dyn1), state);
  } else if (((t0 === null) || al_equal(t0, "map") || (t1 === null) || al_equal(t1, "map"))) {
    const gid = tail(dyn);
    const m0 = ["g", "map", [["uv", gid], ["uv", (gid + 1n)]]];
    const m1 = ["g", "map", [["uv", (gid + 2n)], ["uv", (gid + 3n)]]];
    return xaGtypUpdKeepNeg(
      hn,
      [t0, t1],
      (() => {
        const __th_1 = cons(head(dyn), (gid + 4n));
        const __th_2 = xaGtypChkArgPairs(hn, arg_vals, [m0, m1], state, __th_1);
        return cons("map", __th_2);
      })(),
      state
    );
  } else if ((pairp(t0) &&
    al_equal(head(t0), "m") &&
    al_equal(nth(1n, t0), "map") &&
    pairp(t1) &&
    al_equal(head(t1), "m") &&
    al_equal(nth(1n, t1), "map"))) {
    return xaGtypMergeInferredMaps(hn, nth(2n, t0), nth(2n, t1), state, dyn);
  } else {
    const gid = tail(dyn);
    const uk = ["uv", gid];
    const uv = ["uv", (gid + 1n)];
    const mexp = ["g", "map", [uk, uv]];
    const dyn1 = cons(head(dyn), (gid + 2n));
    const dyn2 = xaGtypChkArgPairs(hn, arg_vals, [mexp, mexp], state, dyn1);
    const rm = xaGtypResolveEval(mexp, head(dyn2), null);
    return xaGtypStrictPidMerge2(nth(0n, arg_vals), nth(1n, arg_vals), rm, dyn2, al_vec_ref(state, 10n));
  }
}

/** Normalizes a list of gradual base types into generic-unifier base terms. */
export function xaGtypNormList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaGtypNormList(tail(xs), cons(xaGtypNormBase(head(xs)), acc));
  }
}

/** Replaces the slot at index `k` with gradual `(list any)` when the rest parameter carries no annotation. */
export function xaRestFixLoop(ts: unknown, k: unknown, i: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return reverse(acc);
  } else if ((al_equal(i, k) && (head(ts) === null))) {
    return xaRestFixLoop(tail(ts), k, (i + 1n), cons(["g", "list", [null]], acc));
  } else {
    return xaRestFixLoop(tail(ts), k, (i + 1n), cons(head(ts), acc));
  }
}

/**
 * Types an unannotated `&rest xs` binder as gradual `(list any)` inside the function body, using the
 * rest index recorded at scan time (the compiled parameter list no longer carries the `&rest` marker).
 */
export function xaRestFixPtypes(fname: unknown, st0: unknown, ptypes: unknown): unknown {
  const rhit = (al_truthy(xaRestAnyP(st0)) ? xaSbGet((" ?rest:" + fname), st0) : null);
  if ((rhit === null)) {
    return ptypes;
  } else {
    return xaRestFixLoop(ptypes, tail(rhit), 0n, null);
  }
}

/** Continuation step of `xa-gtyp-fresh-uvs-eval` rebuilding instantiated `"g"`, `"m"`, `"h"`, `"values"`, `"?"`, `"fn"`, and `"u"` terms. */
export function xaGtypFreshUvsCont(val: unknown, tmap: unknown, uvmap: unknown, kstk: unknown, gid: unknown): unknown {
  if ((kstk === null)) {
    return [val, uvmap, gid];
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      const ndone = cons(val, nth(3n, fr));
      const todo = nth(4n, fr);
      if ((todo === null)) {
        return xaGtypFreshUvsCont([nth(1n, fr), nth(2n, fr), reverse(ndone)], tmap, uvmap, rem, gid);
      } else {
        return xaGtypFreshUvsEval(head(todo), tmap, uvmap, cons([0n, nth(1n, fr), nth(2n, fr), ndone, tail(todo)], rem), gid);
      }
    } else if (al_equal(kind, 1n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaGtypFreshUvsEval(nth(3n, fr), tmap, uvmap, cons([2n, reverse(ndone), nth(4n, fr)], rem), gid);
      } else {
        return xaGtypFreshUvsEval(head(todo), tmap, uvmap, cons([1n, ndone, tail(todo), nth(3n, fr), nth(4n, fr)], rem), gid);
      }
    } else if (al_equal(kind, 2n)) {
      return xaGtypFreshUvsCont(xaGtypMkFn(nth(1n, fr), val, nth(2n, fr)), tmap, uvmap, rem, gid);
    } else if (al_equal(kind, 3n)) {
      return xaGtypFreshUvsEval(nth(1n, fr), tmap, uvmap, cons([4n, val], rem), gid);
    } else if (al_equal(kind, 4n)) {
      return xaGtypFreshUvsCont(["u", nth(1n, fr), val], tmap, uvmap, rem, gid);
    } else if (al_equal(kind, 5n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      const expl = nth(3n, fr);
      if ((todo === null)) {
        return xaGtypFreshUvsCont((al_truthy(expl) ? ["values", reverse(ndone), true] : ["values", reverse(ndone)]), tmap, uvmap, rem, gid);
      } else {
        return xaGtypFreshUvsEval(head(todo), tmap, uvmap, cons([5n, ndone, tail(todo), expl], rem), gid);
      }
    } else if (al_equal(kind, 9n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      const inf = nth(3n, fr);
      if ((todo === null)) {
        return xaGtypFreshUvsCont(xaGtypMkOrK(reverse(ndone), inf), tmap, uvmap, rem, gid);
      } else {
        return xaGtypFreshUvsEval(head(todo), tmap, uvmap, cons([9n, ndone, tail(todo), inf], rem), gid);
      }
    } else if (al_equal(kind, 10n)) {
      return xaGtypFreshUvsCont((
        (nth(2n, fr) === null)
          ? (al_equal(nth(1n, fr), "vec") ? ["g", "vec", [val]] : nth(1n, fr))
          : xaGtypMkVnK(nth(1n, fr), val, nth(2n, fr), nth(3n, fr))
      ), tmap, uvmap, rem, gid);
    } else if (al_equal(kind, 11n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaGtypFreshUvsCont(xaGtypMkJa(reverse(ndone)), tmap, uvmap, rem, gid);
      } else {
        return xaGtypFreshUvsEval(head(todo), tmap, uvmap, cons([11n, ndone, tail(todo)], rem), gid);
      }
    } else {
      return xaGtypFreshUvsCont(xaGtypMkOpt(val), tmap, uvmap, rem, gid);
    }
  }
}

/** Refreshes skolem `"tp"` parameters and `"uv"` variables in an inferred generic/function/nullable/values/union type at each call site. */
export function xaGtypFreshUvsEval(tp: unknown, tmap: unknown, uvmap: unknown, kstk: unknown, gid: unknown): unknown {
  if ((pairp(tp) && al_equal(head(tp), "tp") && (!(tmap === null)))) {
    const th = (stringp(nth(1n, tp)) ? xaGtypLrGet(nth(1n, tp), tmap) : null);
    return xaGtypFreshUvsCont(((th === null) ? tp : tail(th)), tmap, uvmap, kstk, gid);
  } else if ((pairp(tp) && al_equal(head(tp), "uv"))) {
    const uk = al_str(nth(1n, tp));
    const uh = xaAvlGet(uk, uvmap);
    if ((!(uh === null))) {
      return xaGtypFreshUvsCont(tail(uh), tmap, uvmap, kstk, gid);
    } else {
      const nv = ["uv", gid];
      return xaGtypFreshUvsCont(nv, tmap, xaAvlPut(uk, nv, uvmap), kstk, (gid + 1n));
    }
  } else if ((pairp(tp) && (al_equal(head(tp), "g") || al_equal(head(tp), "m")) && pairp(nth(2n, tp)))) {
    const args = nth(2n, tp);
    return xaGtypFreshUvsEval(head(args), tmap, uvmap, cons([0n, head(tp), nth(1n, tp), null, tail(args)], kstk), gid);
  } else if ((pairp(tp) && al_equal(head(tp), "values") && pairp(nth(1n, tp)))) {
    const ts = nth(1n, tp);
    return xaGtypFreshUvsEval(head(ts), tmap, uvmap, cons([5n, null, tail(ts), xaNthSafe(2n, tp)], kstk), gid);
  } else if (al_truthy(xaGtypOrP(tp))) {
    const ms = nth(1n, tp);
    return xaGtypFreshUvsEval(head(ms), tmap, uvmap, cons([9n, null, tail(ms), xaNthSafe(2n, tp)], kstk), gid);
  } else if ((al_truthy(xaGtypJaP(tp)) && pairp(nth(1n, tp)))) {
    const ms = nth(1n, tp);
    return xaGtypFreshUvsEval(head(ms), tmap, uvmap, cons([11n, null, tail(ms)], kstk), gid);
  } else if ((pairp(tp) && al_equal(head(tp), "?"))) {
    return xaGtypFreshUvsEval(nth(1n, tp), tmap, uvmap, cons([6n], kstk), gid);
  } else if ((pairp(tp) && al_equal(head(tp), "fn"))) {
    const fps = nth(1n, tp);
    const fret = nth(2n, tp);
    const feff = xaGtypFnEff(tp);
    if ((fps === null)) {
      return xaGtypFreshUvsEval(fret, tmap, uvmap, cons([2n, null, feff], kstk), gid);
    } else {
      return xaGtypFreshUvsEval(head(fps), tmap, uvmap, cons([1n, null, tail(fps), fret, feff], kstk), gid);
    }
  } else if ((pairp(tp) && al_equal(head(tp), "u"))) {
    return xaGtypFreshUvsEval(nth(1n, tp), tmap, uvmap, cons([3n, nth(2n, tp)], kstk), gid);
  } else if (al_truthy(xaGtypVnP(tp))) {
    const lr = xaVecnFreshLen(nth(3n, tp), tmap, uvmap, gid);
    return xaGtypFreshUvsEval(nth(2n, tp), tmap, nth(1n, lr), cons([10n, nth(1n, tp), nth(0n, lr), xaNthSafe(4n, tp)], kstk), nth(2n, lr));
  } else {
    return xaGtypFreshUvsCont(tp, tmap, uvmap, kstk, gid);
  }
}

/** Continuation step of `xa-gtyp-inst-poly-eval` rebuilding instantiated let-polymorphic terms. */
export function xaGtypInstPolyCont(val: unknown, min_gid: unknown, uvmap: unknown, kstk: unknown, gid: unknown): unknown {
  if ((kstk === null)) {
    return [val, uvmap, gid];
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      const ndone = cons(val, nth(3n, fr));
      const todo = nth(4n, fr);
      if ((todo === null)) {
        return xaGtypInstPolyCont([nth(1n, fr), nth(2n, fr), reverse(ndone)], min_gid, uvmap, rem, gid);
      } else {
        return xaGtypInstPolyEval(head(todo), min_gid, uvmap, cons([0n, nth(1n, fr), nth(2n, fr), ndone, tail(todo)], rem), gid);
      }
    } else if (al_equal(kind, 1n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaGtypInstPolyEval(nth(3n, fr), min_gid, uvmap, cons([2n, reverse(ndone), nth(4n, fr)], rem), gid);
      } else {
        return xaGtypInstPolyEval(head(todo), min_gid, uvmap, cons([1n, ndone, tail(todo), nth(3n, fr), nth(4n, fr)], rem), gid);
      }
    } else if (al_equal(kind, 2n)) {
      return xaGtypInstPolyCont(xaGtypMkFn(nth(1n, fr), val, nth(2n, fr)), min_gid, uvmap, rem, gid);
    } else if (al_equal(kind, 3n)) {
      return xaGtypInstPolyEval(nth(1n, fr), min_gid, uvmap, cons([4n, val], rem), gid);
    } else if (al_equal(kind, 4n)) {
      return xaGtypInstPolyCont(["u", nth(1n, fr), val], min_gid, uvmap, rem, gid);
    } else if (al_equal(kind, 5n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      const expl = nth(3n, fr);
      if ((todo === null)) {
        return xaGtypInstPolyCont((al_truthy(expl) ? ["values", reverse(ndone), true] : ["values", reverse(ndone)]), min_gid, uvmap, rem, gid);
      } else {
        return xaGtypInstPolyEval(head(todo), min_gid, uvmap, cons([5n, ndone, tail(todo), expl], rem), gid);
      }
    } else if (al_equal(kind, 9n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      const inf = nth(3n, fr);
      if ((todo === null)) {
        return xaGtypInstPolyCont(xaGtypMkOrK(reverse(ndone), inf), min_gid, uvmap, rem, gid);
      } else {
        return xaGtypInstPolyEval(head(todo), min_gid, uvmap, cons([9n, ndone, tail(todo), inf], rem), gid);
      }
    } else if (al_equal(kind, 10n)) {
      return xaGtypInstPolyCont((
        (nth(2n, fr) === null)
          ? (al_equal(nth(1n, fr), "vec") ? ["g", "vec", [val]] : nth(1n, fr))
          : xaGtypMkVnK(nth(1n, fr), val, nth(2n, fr), nth(3n, fr))
      ), min_gid, uvmap, rem, gid);
    } else if (al_equal(kind, 11n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaGtypInstPolyCont(xaGtypMkJa(reverse(ndone)), min_gid, uvmap, rem, gid);
      } else {
        return xaGtypInstPolyEval(head(todo), min_gid, uvmap, cons([11n, ndone, tail(todo)], rem), gid);
      }
    } else {
      return xaGtypInstPolyCont(xaGtypMkOpt(val), min_gid, uvmap, rem, gid);
    }
  }
}

/** Instantiates only lambda-local unification variables (`uid >= min_gid`) of a let-bound polymorphic function type. */
export function xaGtypInstPolyEval(tp: unknown, min_gid: unknown, uvmap: unknown, kstk: unknown, gid: unknown): unknown {
  if ((pairp(tp) && al_equal(head(tp), "uv") && (nth(1n, tp) >= min_gid))) {
    const uk = al_str(nth(1n, tp));
    const uh = xaAvlGet(uk, uvmap);
    if ((!(uh === null))) {
      return xaGtypInstPolyCont(tail(uh), min_gid, uvmap, kstk, gid);
    } else {
      const nv = ["uv", gid];
      return xaGtypInstPolyCont(nv, min_gid, xaAvlPut(uk, nv, uvmap), kstk, (gid + 1n));
    }
  } else if ((pairp(tp) && (al_equal(head(tp), "g") || al_equal(head(tp), "m")) && pairp(nth(2n, tp)))) {
    const args = nth(2n, tp);
    return xaGtypInstPolyEval(head(args), min_gid, uvmap, cons([0n, head(tp), nth(1n, tp), null, tail(args)], kstk), gid);
  } else if ((pairp(tp) && al_equal(head(tp), "values") && pairp(nth(1n, tp)))) {
    const ts = nth(1n, tp);
    return xaGtypInstPolyEval(head(ts), min_gid, uvmap, cons([5n, null, tail(ts), xaNthSafe(2n, tp)], kstk), gid);
  } else if (al_truthy(xaGtypOrP(tp))) {
    const ms = nth(1n, tp);
    return xaGtypInstPolyEval(head(ms), min_gid, uvmap, cons([9n, null, tail(ms), xaNthSafe(2n, tp)], kstk), gid);
  } else if ((al_truthy(xaGtypJaP(tp)) && pairp(nth(1n, tp)))) {
    const ms = nth(1n, tp);
    return xaGtypInstPolyEval(head(ms), min_gid, uvmap, cons([11n, null, tail(ms)], kstk), gid);
  } else if ((pairp(tp) && al_equal(head(tp), "?"))) {
    return xaGtypInstPolyEval(nth(1n, tp), min_gid, uvmap, cons([6n], kstk), gid);
  } else if ((pairp(tp) && al_equal(head(tp), "fn"))) {
    const fps = nth(1n, tp);
    const fret = nth(2n, tp);
    const feff = xaGtypFnEff(tp);
    if ((fps === null)) {
      return xaGtypInstPolyEval(fret, min_gid, uvmap, cons([2n, null, feff], kstk), gid);
    } else {
      return xaGtypInstPolyEval(head(fps), min_gid, uvmap, cons([1n, null, tail(fps), fret, feff], kstk), gid);
    }
  } else if ((pairp(tp) && al_equal(head(tp), "u"))) {
    return xaGtypInstPolyEval(nth(1n, tp), min_gid, uvmap, cons([3n, nth(2n, tp)], kstk), gid);
  } else if (al_truthy(xaGtypVnP(tp))) {
    const lr = xaVluInstPolyLen(nth(3n, tp), min_gid, uvmap, gid);
    return xaGtypInstPolyEval(nth(2n, tp), min_gid, nth(1n, lr), cons([10n, nth(1n, tp), nth(0n, lr), xaNthSafe(4n, tp)], kstk), nth(2n, lr));
  } else {
    return xaGtypInstPolyCont(tp, min_gid, uvmap, kstk, gid);
  }
}

/** Checks whether any type term in `stk` contains an unbound unification variable with `uid >= min_gid`. */
export function xaGtypHasUvGeP(stk: unknown, min_gid: unknown, subst: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const t0 = xaGtypDerefRaw(head(stk), subst);
    const rem = tail(stk);
    if ((pairp(t0) && al_equal(head(t0), "uv"))) {
      if ((nth(1n, t0) >= min_gid)) {
        return true;
      } else {
        return xaGtypHasUvGeP(rem, min_gid, subst);
      }
    } else if ((pairp(t0) && (al_equal(head(t0), "g") || al_equal(head(t0), "m")))) {
      return xaGtypHasUvGeP(xaRevPrepend(nth(2n, t0), rem), min_gid, subst);
    } else if ((pairp(t0) && al_equal(head(t0), "values"))) {
      return xaGtypHasUvGeP(xaRevPrepend(nth(1n, t0), rem), min_gid, subst);
    } else if (al_truthy(xaGtypOrP(t0))) {
      return xaGtypHasUvGeP(xaRevPrepend(nth(1n, t0), rem), min_gid, subst);
    } else if ((al_truthy(xaGtypJaP(t0)) && pairp(nth(1n, t0)))) {
      return xaGtypHasUvGeP(xaRevPrepend(nth(1n, t0), rem), min_gid, subst);
    } else if ((pairp(t0) && al_equal(head(t0), "?"))) {
      return xaGtypHasUvGeP(cons(nth(1n, t0), rem), min_gid, subst);
    } else if ((pairp(t0) && al_equal(head(t0), "fn"))) {
      return xaGtypHasUvGeP(cons(nth(2n, t0), xaRevPrepend(nth(1n, t0), rem)), min_gid, subst);
    } else if ((pairp(t0) && al_equal(head(t0), "u"))) {
      return xaGtypHasUvGeP(cons(nth(1n, t0), cons(nth(2n, t0), rem)), min_gid, subst);
    } else if (al_truthy(xaGtypVnP(t0))) {
      if (al_truthy(xaVluLenHasUvGeP(nth(3n, t0), min_gid, subst))) {
        return true;
      } else {
        return xaGtypHasUvGeP(cons(nth(2n, t0), rem), min_gid, subst);
      }
    } else {
      return xaGtypHasUvGeP(rem, min_gid, subst);
    }
  }
}

/**
 * Tests whether the current function being checked has no declared parameter or return type annotations
 * and `--strict-types` is not active (gradual untyped legacy mode).
 */
export function xaGtypCurfnUntypedP(state: unknown): unknown {
  const fn = al_vec_ref(state, 0n);
  return (
    (al_vec_ref(state, 10n) === null)
      ? ((!(al_equal(fn, "<top>"))) ? xaGtypRawsigUntypedP(xaGtypRawSignature(fn, state)) : null)
      : null
  );
}

/** Widens one inferred (non-explicit) `"nil"`, `("?" T 'inf)`, or single-arg container carrying it. */
export function xaGtypWidenInfOptOne(t0: unknown): unknown {
  if (al_equal(t0, "nil")) {
    return null;
  } else if ((pairp(t0) && al_equal(head(t0), "?") && (!(xaNthSafe(2n, t0) === null)))) {
    return null;
  } else if ((pairp(t0) &&
    al_equal(head(t0), "g") &&
    (al_equal(nth(1n, t0), "list") || al_equal(nth(1n, t0), "vec")) &&
    pairp(nth(2n, t0)) &&
    al_truthy((() => {
      const e0 = head(nth(2n, t0));
      return (pairp(e0) && (al_equal(head(e0), "?") && al_bool((!(xaNthSafe(2n, e0) === null)))));
    })()))) {
    return nth(1n, t0);
  } else {
    return t0;
  }
}

/** Maps `xa-gtyp-widen-inf-opt-one` across every slot of an inferred `("values" ts)` list. */
export function xaGtypWidenInfOptList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaGtypWidenInfOptList(tail(xs), cons(xaGtypWidenInfOptOne(head(xs)), acc));
  }
}

/**
 * Widens inferred (non-explicit) `"nil"`, `("?" T 'inf)`, single-arg containers carrying it, and
 * unannotated `("values" ts)` slots for unannotated gradual defs.
 */
export function xaGtypWidenInfOpt(t0: unknown): unknown {
  if ((pairp(t0) && al_equal(head(t0), "values") && (xaNthSafe(2n, t0) === null))) {
    return ["values", xaGtypWidenInfOptList(nth(1n, t0), null)];
  } else {
    return xaGtypWidenInfOptOne(t0);
  }
}

/**
 * Generalizes an unmutated `let`/`let*`-bound `("fn" ...)` carrying local UVs (`uid >= bgid`) into `("poly" bgid fn)`,
 * widening inferred (not explicit) `("?" T 'inf)` bindings only in unannotated `let`s of completely untyped gradual defs.
 */
export function xaGtypBindValType(vn: unknown, val: unknown, bgid: unknown, mset: unknown, subst: unknown, state: unknown): unknown {
  if ((al_equal(val, "__err__") || (!(xaSbHasP(vn, mset) === null)))) {
    return null;
  } else {
    const rval = xaGtypResolveEval(val, subst, null);
    if ((pairp(rval) && al_equal(head(rval), "fn") && al_truthy(xaGtypHasUvGeP([rval], bgid, subst)))) {
      const refs = ((subst === null) ? null : (subst.get(" ?efftp-refs") ?? null));
      const prefs = ((refs === null) ? null : xaGtypEffRefsGe(refs, bgid, subst, null));
      if ((prefs === null)) {
        return ["poly", bgid, rval];
      } else {
        return ["poly", bgid, rval, prefs];
      }
    } else if (al_truthy(xaGtypCurfnUntypedP(state))) {
      return xaGtypWidenInfOpt(rval);
    } else {
      return rval;
    }
  }
}

/** Instantiates a `("poly" min_gid tp)` local binding on use, or returns a monomorphic binding unchanged. */
export function xaGtypEnvLookupInst(tp: unknown, dyn: unknown): unknown {
  if ((pairp(tp) && al_equal(head(tp), "poly"))) {
    const ir = xaGtypInstPolyEval(nth(2n, tp), nth(1n, tp), null, null, tail(dyn));
    const prefs = xaNthSafe(3n, tp);
    const s0 = head(dyn);
    const s1 = (
      (prefs === null)
        ? s0
        : xaAvlPut(
          " ?efftp-refs",
          xaGtypEffRemapRefs(
            prefs,
            nth(1n, ir),
            s0,
            ((s0 === null) ? null : (s0.get(" ?efftp-refs") ?? null))
          ),
          s0
        )
    );
    return cons(nth(0n, ir), cons(s1, nth(2n, ir)));
  } else {
    return cons(tp, dyn);
  }
}

/** Reports whether any type in `xs` derefs to a concrete/rigid type (neither `nil` nor an unbound `"uv"`). */
export function xaGtypAnyConcreteP(xs: unknown, subst: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const d = xaGtypDeref(head(xs), subst);
    if (((!(d === null)) && (!(pairp(d) && al_equal(head(d), "uv"))))) {
      return true;
    } else {
      return xaGtypAnyConcreteP(tail(xs), subst);
    }
  }
}

/** Reports whether a function type `("fn" fps fret)` carries at least one concrete/rigid parameter or return type. */
export function xaGtypFnHasConcreteP(ft: unknown, subst: unknown): unknown {
  return (
    pairp(ft)
      ? (al_equal(head(ft), "fn") ? xaGtypAnyConcreteP(cons(nth(2n, ft), nth(1n, ft)), subst) : null)
      : null
  );
}

/** Checks whether an `ft2` gradual signature `(ptypes . rtype)` has all-0 (completely unannotated) types. */
export function xaGtypFhitUntypedP(fhit: unknown): unknown {
  if ((fhit === null)) {
    return true;
  } else {
    return (al_equal(tail(fhit), 0n) ? xaGtypAllZeroP(head(fhit)) : null);
  }
}

/** Predicate returning `t` when every element in a normalized parameter type list is `0` (`any`). */
export function xaGtypAllZeroP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!(al_equal(head(xs), 0n)))) {
    return null;
  } else {
    return xaGtypAllZeroP(tail(xs));
  }
}

/** Builds a list of `n` `nil` (`any`) parameter slots for unannotated fixed-arity user functions. */
export function xaGtypMkNils(n: bigint, acc: readonly unknown[]): readonly unknown[] {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaGtypMkNils((n - 1n), cons(null, acc));
  }
}

/** Generic return type of builtin `hn` at arity `argc`, preserving multi-value builtins like `ffi-f64-dot-norm-ptr`. */
export function xaGtypBiRetType(hn: unknown, argc: unknown): unknown {
  if ((al_equal(argc, 3n) && al_equal(hn, "ffi-f64-dot-norm-ptr"))) {
    return ["values", ["f64", "f64"], true];
  } else if ((al_equal(argc, 2n) && al_equal(hn, "mod"))) {
    return "int";
  } else {
    return xaGtypNormBase(xaTypBuiltinRet(hn, argc));
  }
}

/** Collects expected normalized parameter types for a fixed-arity builtin used as a first-class value. */
export function xaGtypBiArgTypes(bi: unknown, arity: unknown, idx: unknown, acc: unknown): unknown {
  if ((idx >= arity)) {
    return reverse(acc);
  } else {
    return xaGtypBiArgTypes(bi, arity, (idx + 1n), cons(xaGtypNormBase(xaTypBuiltinArgType(bi, arity, idx)), acc));
  }
}

/** Extracts the primary (first) value type when a multi-value `("values" ts ...)` appears in a single-value position. */
export function xaGtypPrimaryType(val: unknown, subst: unknown): unknown {
  const d = xaGtypDeref(val, subst);
  if ((pairp(d) && al_equal(head(d), "values"))) {
    if (pairp(nth(1n, d))) {
      return head(nth(1n, d));
    } else {
      return "nil";
    }
  } else {
    return val;
  }
}

/** Fast predicate testing whether any argument type in `xs` resolves to a multi-value `("values" ...)` tuple. */
export function xaGtypPrimaryListNeedP(xs: unknown, subst: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const x = head(xs);
    if ((pairp(x) &&
      al_truthy((() => {
        const d = xaGtypDeref(x, subst);
        return (pairp(d) && al_equal(head(d), "values"));
      })()))) {
      return true;
    } else {
      return xaGtypPrimaryListNeedP(tail(xs), subst);
    }
  }
}

/** Applies `xa-gtyp-primary-type` to every element of a call-argument type list, reusing `xs` when none is `"values"`. */
export function xaGtypPrimaryList(xs: unknown, subst: unknown, acc: unknown): unknown {
  if (((acc === null) && (xaGtypPrimaryListNeedP(xs, subst) === null))) {
    return xs;
  } else {
    return xaGtypPrimaryListLoop(xs, subst, acc);
  }
}

/** Rebuilding loop for `xa-gtyp-primary-list` when at least one element resolves to `"values"`. */
export function xaGtypPrimaryListLoop(xs: unknown, subst: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaGtypPrimaryListLoop(tail(xs), subst, cons(xaGtypPrimaryType(head(xs), subst), acc));
  }
}

/** Looks up a module or external `.xao2` function's computed capability effect `("eff" mask efdecl)` from ` ?xfglobs` (` ?xf`/` ?xc`) and ` ?fneffdecl:` in `st0`. */
export function xaGtypFnCapEff(nm: unknown, st0: unknown): unknown {
  if ((st0 === null)) {
    return null;
  } else {
    const globs = xaSbGetVal(" ?xfglobs", st0);
    const hit = ((globs === null) ? null : xaSbGet((" ?xf " + stringDowncase(nm)), globs));
    const efdecl = (al_truthy(xaSbHasP(" ?has_fneffdecl", st0)) ? xaSbGetVal((" ?fneffdecl:" + nm), st0) : null);
    if ((!(hit === null))) {
      return ["eff", tail(hit), efdecl];
    } else {
      const xhit = ((globs === null) ? null : xaFncapExtLookup(nm, globs));
      if ((!(xhit === null))) {
        return ["eff", tail(xhit), efdecl];
      } else if ((!(efdecl === null))) {
        return ["eff", 0n, efdecl];
      } else {
        return null;
      }
    }
  }
}

/** Replaces rigid effect variable names belonging to `fneff` with named `("euv" ev)` placeholders at a polymorphic call site. */
export function xaGtypInstEffVars(evs: unknown, fneff: unknown, acc: unknown): unknown {
  if ((evs === null)) {
    return reverse(acc);
  } else {
    const ev = head(evs);
    return xaGtypInstEffVars(tail(evs), fneff, cons(((stringp(ev) && al_truthy(xaStrInListP(ev, fneff))) ? ["euv", ev] : ev), acc));
  }
}

/** Checks whether any rigid effect variable name in `evs` belongs to `fneff`. */
export function xaGtypEvarsAnyInP(evs: unknown, fneff: unknown): unknown {
  if ((evs === null)) {
    return null;
  } else if ((stringp(head(evs)) && al_truthy(xaStrInListP(head(evs), fneff)))) {
    return true;
  } else {
    return xaGtypEvarsAnyInP(tail(evs), fneff);
  }
}

/**
 * Substitutes each rigid effect variable in `evs` using `emap`. A variable bound to an UNKNOWN effect stands for
 * `!dyn` (bit 256): always for `'ndyn` (an argument of unknown type met it where nothing but this checker
 * accounts for it, such as the nominal `!e` of `(Router !e)`) and, for a nominal effect argument of a TYPE
 * (`nomty`), for `'dyn` too, so an unknown effect never reads back as a definite one a later `(Router !pure)`
 * could claim. An unbound variable (no argument mentions it, or the argument was the `nil` literal) and any
 * other `'dyn` binding (whose callable the capability pass's typed-effect argument checks account for)
 * contribute nothing; when nothing else remains (`open`) the result is `nil`, the unconstrained effect.
 */
export function xaGtypSubstEffVarsLoop(evs: unknown, fneff: unknown, emap: unknown, mask: unknown, outevs: unknown, nomty: unknown, open: unknown): unknown {
  if ((evs === null)) {
    if ((al_truthy(open) && al_equal(mask, 0n) && (outevs === null))) {
      return null;
    } else {
      return ["eff", mask, outevs];
    }
  } else {
    const ev = head(evs);
    if ((stringp(ev) && al_truthy(xaStrInListP(ev, fneff)))) {
      const hit = xaAvlGet(ev, emap);
      const hv = ((hit === null) ? null : tail(hit));
      if ((al_eq(hv, sym("ndyn")) || (al_truthy(nomty) && al_eq(hv, sym("dyn"))))) {
        return xaGtypSubstEffVarsLoop(tail(evs), fneff, emap, (mask | 256n), outevs, nomty, open);
      } else if (((hv === null) || al_eq(hv, sym("dyn")))) {
        return xaGtypSubstEffVarsLoop(tail(evs), fneff, emap, mask, outevs, nomty, true);
      } else {
        return xaGtypSubstEffVarsLoop(tail(evs), fneff, emap, (mask | nth(1n, hv)), xaFncapUnionCaps(nth(2n, hv), outevs), nomty, open);
      }
    } else {
      return xaGtypSubstEffVarsLoop(tail(evs), fneff, emap, mask, ((stringp(ev) && al_truthy(xaStrInListP(ev, outevs))) ? outevs : cons(ev, outevs)), nomty, open);
    }
  }
}

/** Drops the effect variables of `fneff` from `evs`, keeping every other entry in order. */
export function xaGtypEvarsMinus(evs: unknown, fneff: unknown, acc: unknown): unknown {
  if ((evs === null)) {
    return reverse(acc);
  } else if ((stringp(head(evs)) && al_truthy(xaStrInListP(head(evs), fneff)))) {
    return xaGtypEvarsMinus(tail(evs), fneff, acc);
  } else {
    return xaGtypEvarsMinus(tail(evs), fneff, cons(head(evs), acc));
  }
}

/**
 * Rewrites one `("eff" mask evars)` record under `mode`: `'inst` (call-site placeholders), `'erase` (a
 * first-class reference, which no call instantiates), `'subst` (a call's charge via `emap`) or `'substt` (an
 * instantiated TYPE via `emap`). `nomp` marks a nominal effect argument (`!e` of `(Router !e)`) rather than a
 * function type's effect slot: erasing one, or substituting a `'dyn` binding into one, yields `!dyn` instead of
 * the unconstrained `nil`, which would let the value pass for `(Router !pure)` and charge nothing.
 */
export function xaGtypEffSubstOne(ef: unknown, fneff: unknown, emap: unknown, mode: unknown, nomp: unknown): unknown {
  if (((ef === null) || (fneff === null))) {
    return ef;
  } else if (al_eq(mode, sym("inst"))) {
    return ["eff", nth(1n, ef), xaGtypInstEffVars(nth(2n, ef), fneff, null)];
  } else if (al_eq(mode, sym("erase"))) {
    if ((xaGtypEvarsAnyInP(nth(2n, ef), fneff) === null)) {
      return ef;
    } else if (al_truthy(nomp)) {
      return ["eff", (nth(1n, ef) | 256n), xaGtypEvarsMinus(nth(2n, ef), fneff, null)];
    } else {
      return null;
    }
  } else {
    if (al_truthy(xaGtypEvarsAnyInP(nth(2n, ef), fneff))) {
      return xaGtypSubstEffVarsLoop(nth(2n, ef), fneff, emap, nth(1n, ef), null, (al_truthy(nomp) ? al_eq(mode, sym("substt")) : null), null);
    } else {
      return ef;
    }
  }
}

/** Explicit-stack type rewriter instantiating, substituting, or erasing `fneff` effect vars anywhere in `ty`. */
export function xaGtypRwEffEval(ty: unknown, fneff: unknown, emap: unknown, mode: unknown, kstk: unknown): unknown {
  if (((ty === null) || (fneff === null) || (pairp(ty) === null))) {
    return xaGtypRwEffCont(ty, fneff, emap, mode, kstk);
  } else {
    const tg = head(ty);
    if (al_equal(tg, "fn")) {
      const ps = nth(1n, ty);
      const rt = nth(2n, ty);
      const ef = xaGtypEffSubstOne(xaGtypFnEff(ty), fneff, emap, mode, null);
      if ((ps === null)) {
        return xaGtypRwEffEval(rt, fneff, emap, mode, cons([1n, null, ef], kstk));
      } else {
        return xaGtypRwEffEval(head(ps), fneff, emap, mode, cons([0n, null, tail(ps), rt, ef], kstk));
      }
    } else if (al_equal(tg, "?")) {
      return xaGtypRwEffEval(nth(1n, ty), fneff, emap, mode, cons([2n, xaNthSafe(2n, ty)], kstk));
    } else if (al_equal(tg, "values")) {
      const ts = nth(1n, ty);
      const fl = xaNthSafe(2n, ty);
      if ((ts === null)) {
        return xaGtypRwEffCont(ty, fneff, emap, mode, kstk);
      } else {
        return xaGtypRwEffEval(head(ts), fneff, emap, mode, cons([3n, null, tail(ts), fl], kstk));
      }
    } else if ((al_equal(tg, "g") || al_equal(tg, "m"))) {
      const args = nth(2n, ty);
      const lits = xaNthSafe(3n, ty);
      if ((args === null)) {
        return xaGtypRwEffCont(ty, fneff, emap, mode, kstk);
      } else {
        return xaGtypRwEffEval(head(args), fneff, emap, mode, cons([4n, tg, nth(1n, ty), null, tail(args), lits], kstk));
      }
    } else if (al_equal(tg, "or")) {
      const ms = nth(1n, ty);
      if ((pairp(ms) === null)) {
        return xaGtypRwEffCont(ty, fneff, emap, mode, kstk);
      } else {
        return xaGtypRwEffEval(head(ms), fneff, emap, mode, cons([5n, null, tail(ms), xaNthSafe(2n, ty)], kstk));
      }
    } else if (al_equal(tg, "u")) {
      return xaGtypRwEffEval(nth(1n, ty), fneff, emap, mode, cons([6n, nth(2n, ty)], kstk));
    } else if (al_equal(tg, "eff")) {
      return xaGtypRwEffCont(xaGtypEffSubstOne(ty, fneff, emap, mode, true), fneff, emap, mode, kstk);
    } else if (al_equal(tg, "vn")) {
      return xaGtypRwEffEval(nth(2n, ty), fneff, emap, mode, cons([8n, nth(1n, ty), nth(3n, ty), xaNthSafe(4n, ty)], kstk));
    } else {
      return xaGtypRwEffCont(ty, fneff, emap, mode, kstk);
    }
  }
}

/** Continuation step for `xa-gtyp-rw-eff-eval` rebuilding rewritten function, optional, values, unique, union, and container types. */
export function xaGtypRwEffCont(val: unknown, fneff: unknown, emap: unknown, mode: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const k = head(fr);
    if (al_equal(k, 0n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaGtypRwEffEval(nth(3n, fr), fneff, emap, mode, cons([1n, reverse(ndone), nth(4n, fr)], rem));
      } else {
        return xaGtypRwEffEval(head(todo), fneff, emap, mode, cons([0n, ndone, tail(todo), nth(3n, fr), nth(4n, fr)], rem));
      }
    } else if (al_equal(k, 1n)) {
      return xaGtypRwEffCont(xaGtypMkFn(nth(1n, fr), val, nth(2n, fr)), fneff, emap, mode, rem);
    } else if (al_equal(k, 2n)) {
      const inf = nth(1n, fr);
      return xaGtypRwEffCont(((inf === null) ? ["?", val] : ["?", val, inf]), fneff, emap, mode, rem);
    } else if (al_equal(k, 3n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        const fl = nth(3n, fr);
        return xaGtypRwEffCont(((fl === null) ? ["values", reverse(ndone)] : ["values", reverse(ndone), fl]), fneff, emap, mode, rem);
      } else {
        return xaGtypRwEffEval(head(todo), fneff, emap, mode, cons([3n, ndone, tail(todo), nth(3n, fr)], rem));
      }
    } else if (al_equal(k, 5n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      const inf = nth(3n, fr);
      if ((todo === null)) {
        return xaGtypRwEffCont(xaGtypMkOrK(reverse(ndone), inf), fneff, emap, mode, rem);
      } else {
        return xaGtypRwEffEval(head(todo), fneff, emap, mode, cons([5n, ndone, tail(todo), inf], rem));
      }
    } else if (al_equal(k, 6n)) {
      return xaGtypRwEffEval(nth(1n, fr), fneff, emap, mode, cons([7n, val], rem));
    } else if (al_equal(k, 7n)) {
      return xaGtypRwEffCont(["u", nth(1n, fr), val], fneff, emap, mode, rem);
    } else if (al_equal(k, 8n)) {
      return xaGtypRwEffCont(xaGtypMkVnK(nth(1n, fr), val, nth(2n, fr), nth(3n, fr)), fneff, emap, mode, rem);
    } else {
      const ndone = cons(val, nth(3n, fr));
      const todo = nth(4n, fr);
      if ((todo === null)) {
        const lits = nth(5n, fr);
        return xaGtypRwEffCont((
          (lits === null)
            ? [nth(1n, fr), nth(2n, fr), reverse(ndone)]
            : [nth(1n, fr), nth(2n, fr), reverse(ndone), lits]
        ), fneff, emap, mode, rem);
      } else {
        return xaGtypRwEffEval(head(todo), fneff, emap, mode, cons([4n, nth(1n, fr), nth(2n, fr), ndone, tail(todo), nth(5n, fr)], rem));
      }
    }
  }
}

/** Applies `xa-gtyp-rw-eff-eval` to every type in `pts`. */
export function xaGtypRwEffList(pts: unknown, fneff: unknown, emap: unknown, mode: unknown, acc: unknown): unknown {
  if ((pts === null)) {
    return reverse(acc);
  } else {
    return xaGtypRwEffList(tail(pts), fneff, emap, mode, cons(xaGtypRwEffEval(head(pts), fneff, emap, mode, null), acc));
  }
}

/**
 * Merges an actual effect `aef` (or `'dyn` when `nil`) into `emap` for each effect variable in `pevs` belonging to
 * `fneff`. A non-nil `invp` marks an INVARIANT occurrence (the effect argument of a nominal type such as `(Sink !e)`),
 * where a second, different actual effect is a type error rather than a bitwise union: `(Sink !pure)` and `(Sink !io)`
 * are unrelated types, so one `!e` can never stand for both.
 */
export function xaGtypBindEffEvarsK(pevs: unknown, aef: unknown, fneff: unknown, emap: unknown, invp: unknown): unknown {
  if ((pevs === null)) {
    return emap;
  } else {
    const ev = head(pevs);
    if ((stringp(ev) && al_truthy(xaStrInListP(ev, fneff)))) {
      const hit = xaAvlGet(ev, emap);
      const _ic = xaGtypChkEffInvariant(ev, hit, aef, invp);
      const nval = (((!(hit === null)) && al_eq(tail(hit), sym("ndyn"))) ? sym("ndyn") : ((aef === null) ? sym("dyn") : ((hit === null) ? aef : (al_eq(tail(hit), sym("dyn")) ? sym("dyn") : ["eff", (nth(1n, tail(hit)) | nth(1n, aef)), xaFncapUnionCaps(nth(2n, aef), nth(2n, tail(hit)))]))));
      return xaGtypBindEffEvarsK(tail(pevs), aef, fneff, xaAvlPut(ev, nval, emap), invp);
    } else {
      return xaGtypBindEffEvarsK(tail(pevs), aef, fneff, emap, invp);
    }
  }
}

/**
 * Rejects a second, different effect bound to the same effect variable at an invariant occurrence, comparing
 * effect sets order-insensitively and rejecting a definite non-!dyn effect paired with an unknown/dynamic one.
 */
export function xaGtypChkEffInvariant(ev: unknown, hit: unknown, aef: unknown, invp: unknown): unknown {
  if (((invp === null) || (hit === null) || (aef === null))) {
    return true;
  } else if ((al_eq(tail(hit), sym("dyn")) || al_eq(tail(hit), sym("ndyn")))) {
    if (al_truthy(xaGtypEffDefiniteP(aef))) {
      throw new Error(("Type error: effect argument !" + (ev + (" of an invariant type is bound to both !dyn and " + xaGtypFmtEff(aef)))));
    } else {
      return true;
    }
  } else if ((xaGtypEffEqP(tail(hit), aef) === null)) {
    throw new Error(("Type error: effect argument !" + (ev + (" of an invariant type is bound to both " + (xaGtypFmtEff(tail(hit)) + (" and " + xaGtypFmtEff(aef)))))));
  } else {
    return true;
  }
}

/**
 * Marks each effect variable of `fneff` in `evs` as `'ndyn` in invariant map `imap`, rejecting a conflict with an
 * already-pinned definite non-!dyn invariant effect.
 */
export function xaGtypBindEffInvUnk(evs: unknown, fneff: unknown, imap: unknown): unknown {
  if ((evs === null)) {
    return imap;
  } else {
    const ev = head(evs);
    if ((stringp(ev) && al_truthy(xaStrInListP(ev, fneff)))) {
      const hit = xaAvlGet(ev, imap);
      if (((!(hit === null)) && pairp(tail(hit)) && al_truthy(xaGtypEffDefiniteP(tail(hit))))) {
        throw new Error(("Type error: effect argument !" + (ev + (" of an invariant type is bound to both " + (xaGtypFmtEff(tail(hit)) + " and !dyn")))));
      } else {
        return xaGtypBindEffInvUnk(tail(evs), fneff, xaAvlPut(ev, sym("ndyn"), imap));
      }
    } else {
      return xaGtypBindEffInvUnk(tail(evs), fneff, imap);
    }
  }
}

/**
 * Covariant binding of effect variables, used where a wider effect still accepts a narrower actual one
 * (a callback parameter's own `(fn ... !e)` annotation).
 */
export function xaGtypBindEffEvars(pevs: unknown, aef: unknown, fneff: unknown, emap: unknown): unknown {
  return xaGtypBindEffEvarsK(pevs, aef, fneff, emap, null);
}

/** Pushes parallel `(param-type . actual-type)` pairs onto a worklist `stk`. */
export function xaGtypPushTypePairs(ps: unknown, as: unknown, stk: unknown): unknown {
  if (((ps === null) || (as === null))) {
    return stk;
  } else {
    return xaGtypPushTypePairs(tail(ps), tail(as), cons(cons(head(ps), head(as)), stk));
  }
}

/** Pushes parallel `(list param-type actual-type invp)` items onto the effect-binding worklist `stk`. */
export function xaGtypPushEffPairs(ps: unknown, as: unknown, invp: unknown, stk: unknown): unknown {
  if (((ps === null) || (as === null))) {
    return stk;
  } else {
    return xaGtypPushEffPairs(tail(ps), tail(as), invp, cons([head(ps), head(as), invp], stk));
  }
}

/** Pushes `(list pt at_i invp)` for every actual type in `ats` onto `stk`. */
export function xaGtypPushEffOneToAll(pt: unknown, ats: unknown, invp: unknown, stk: unknown): unknown {
  if ((ats === null)) {
    return stk;
  } else {
    return xaGtypPushEffOneToAll(pt, tail(ats), invp, cons([pt, head(ats), invp], stk));
  }
}

/** Pushes `(list pt_i at invp)` for every parameter type in `pts` onto `stk`. */
export function xaGtypPushEffAllToOne(pts: unknown, at: unknown, invp: unknown, stk: unknown): unknown {
  if ((pts === null)) {
    return stk;
  } else {
    return xaGtypPushEffAllToOne(tail(pts), at, invp, cons([head(pts), at, invp], stk));
  }
}

/**
 * Tests whether a union member has the same head shape as the actual argument type, so only the member
 * that can really be instantiated at this call site contributes effect bindings.
 */
export function xaGtypEffOrShapeP(m: unknown, at: unknown): unknown {
  return (pairp(m) && (pairp(at) && al_equal(head(m), head(at))));
}

/**
 * Pushes the shape-matching members of a closed union onto the effect-binding worklist, carrying `invp`
 * so a union-wrapped callback (`(or (fn (i64) i64 !e) i64)`) still binds `!e` from the actual argument.
 */
export function xaGtypPushEffOr(ms: unknown, at: unknown, invp: unknown, stk: unknown): unknown {
  if ((ms === null)) {
    return stk;
  } else if (al_truthy(xaGtypEffOrShapeP(head(ms), at))) {
    return xaGtypPushEffOr(tail(ms), at, invp, cons([head(ms), at, invp], stk));
  } else {
    return xaGtypPushEffOr(tail(ms), at, invp, stk);
  }
}

/**
 * Pushes the shape-matching cross product of a union parameter's members and a union ACTUAL's members, so
 * `(or (Router !e) i64)` still binds `!e` when the argument is itself the union `(or (Router !io) i64)`.
 */
export function xaGtypPushEffOrOrs(ms: unknown, ats: unknown, invp: unknown, stk: unknown): unknown {
  if ((ats === null)) {
    return stk;
  } else {
    return xaGtypPushEffOrOrs(ms, tail(ats), invp, xaGtypPushEffOr(ms, head(ats), invp, stk));
  }
}

/**
 * Element terms an actual vector-like type offers to one parameter element position: `(vec T)` and
 * `(vec T N)` offer their element, a heterogeneous or tuple term offers each slot, so a cross-tag
 * coercion (`(vec (fn ... !e))` from `(vec (fn ... !io) 2)`) never drops the effect binding.
 */
export function xaGtypEffVecElems(at: unknown): unknown {
  if ((pairp(at) === null)) {
    return null;
  } else if (al_equal(head(at), "vn")) {
    return [nth(2n, at)];
  } else if ((al_equal(head(at), "g") && al_truthy(xaStrIn(nth(1n, at), "vec", "tuple", "list", "pvec")))) {
    return nth(2n, at);
  } else if ((al_equal(head(at), "h") && al_truthy(xaStrIn(nth(1n, at), "vec", "list")))) {
    return nth(2n, at);
  } else {
    return null;
  }
}

/**
 * Tests whether a parameter type tag names a sequence container whose single element position accepts
 * every slot of a differently tagged actual sequence (`(list T)` from a `(pair A B)`, `(vec T)` from a tuple).
 */
export function xaGtypEffSeqTagP(nm: unknown): unknown {
  return xaStrIn(nm, "vec", "list", "pvec", "tuple");
}

/**
 * Marks every effect variable of `fneff` in `evs` as bound to an UNKNOWN effect `val` (`'dyn` or `'ndyn`, see
 * `xa-gtyp-subst-eff-vars-loop`); `'ndyn` absorbs every other binding and `'dyn` absorbs all but `'ndyn`.
 */
export function xaGtypBindEffMark(evs: unknown, fneff: unknown, emap: unknown, val: unknown): unknown {
  if ((evs === null)) {
    return emap;
  } else {
    const ev = head(evs);
    if ((stringp(ev) && al_truthy(xaStrInListP(ev, fneff)))) {
      const hit = xaAvlGet(ev, emap);
      return xaGtypBindEffMark(tail(evs), fneff, (((!(hit === null)) && al_eq(tail(hit), sym("ndyn"))) ? emap : xaAvlPut(ev, val, emap)), val);
    } else {
      return xaGtypBindEffMark(tail(evs), fneff, emap, val);
    }
  }
}

/** Tags every type in `pts` with invariant flag `invp`, prepending `(cons ty invp)` items onto `acc`. */
export function xaGtypTagInvList(pts: unknown, invp: unknown, acc: unknown): unknown {
  if ((pairp(pts) === null)) {
    return acc;
  } else {
    return xaGtypTagInvList(tail(pts), invp, cons(cons(head(pts), invp), acc));
  }
}

/**
 * Tags each type argument of a `("g"/"m" name args)` term with per-position invariance (`'strict` and `'contra`
 * force `t`), prepending `(cons arg ninv)` items onto `acc`.
 */
export function xaGtypTagInvG(name: unknown, mode: unknown, args: unknown, invp: unknown, idx: unknown, subst: unknown, acc: unknown): unknown {
  if ((pairp(args) === null)) {
    return acc;
  } else {
    const m = xaGtypInvModeAt(name, mode, idx, subst);
    const ninv = (al_truthy(invp) ? invp : (al_eq(m, sym("strict")) || al_eq(m, sym("contra"))));
    return xaGtypTagInvG(name, mode, tail(args), invp, (idx + 1n), subst, cons(cons(head(args), ninv), acc));
  }
}

/**
 * Pushes paired `("g"/"m" name args)` parameter and actual types onto `xa-gtyp-bind-eff-work`'s worklist using
 * each argument position's computed variance (`'strict` and `'contra` force `ninv = t`).
 */
export function xaGtypPushEffGPairs(name: unknown, mode: unknown, pts: unknown, ats: unknown, invp: unknown, idx: unknown, subst: unknown, acc: unknown): unknown {
  if (((pairp(pts) === null) || (pairp(ats) === null))) {
    return acc;
  } else {
    const m = xaGtypInvModeAt(name, mode, idx, subst);
    const ninv = (((invp === null) && al_truthy(xaGtypEffCovAtP(name, idx, subst))) ? sym("cov") : ((al_truthy(invp) || al_eq(m, sym("strict")) || al_eq(m, sym("contra"))) ? true : null));
    return xaGtypPushEffGPairs(name, mode, tail(pts), tail(ats), invp, (idx + 1n), subst, cons([head(pts), head(ats), ninv], acc));
  }
}

/**
 * Splits the effect variables a worklist of `(type . invp)` items mentions into `(fnevs . nomevs)`:
 * covariant callback effect slots go to `fnevs`, while nominal effect arguments (`!e` of `(Router !e)`),
 * function parameter types, and anything nested inside an invariant (`'strict`) or contravariant (`'contra`)
 * container/nominal position go to `nomevs`.
 */
export function xaGtypTypeEvarsSplit(stk: unknown, fnevs: unknown, nomevs: unknown, subst: unknown): unknown {
  if ((stk === null)) {
    return cons(fnevs, nomevs);
  } else {
    const it = head(stk);
    const t0 = head(it);
    const invp = tail(it);
    const rem = tail(stk);
    if ((pairp(t0) === null)) {
      return xaGtypTypeEvarsSplit(rem, fnevs, nomevs, subst);
    } else if (al_equal(head(t0), "eff")) {
      return xaGtypTypeEvarsSplit(rem, fnevs, xaFncapUnionCaps(nth(2n, t0), nomevs), subst);
    } else if (al_equal(head(t0), "fn")) {
      const ef = xaGtypFnEff(t0);
      const r1 = cons(cons(nth(2n, t0), invp), xaGtypTagInvList(nth(1n, t0), true, rem));
      if (al_truthy(invp)) {
        return xaGtypTypeEvarsSplit(r1, fnevs, (pairp(ef) ? xaFncapUnionCaps(nth(2n, ef), nomevs) : nomevs), subst);
      } else {
        return xaGtypTypeEvarsSplit(r1, (pairp(ef) ? xaFncapUnionCaps(nth(2n, ef), fnevs) : fnevs), nomevs, subst);
      }
    } else if ((al_equal(head(t0), "g") || al_equal(head(t0), "m"))) {
      const lits = xaNthSafe(3n, t0);
      const nm = nth(1n, t0);
      return xaGtypTypeEvarsSplit(xaGtypTagInvG(nm, xaGtypInvMode(nm), nth(2n, t0), invp, 0n, subst, (pairp(lits) ? xaGtypTagInvList(lits, invp, rem) : rem)), fnevs, nomevs, subst);
    } else if (al_equal(head(t0), "h")) {
      const lits = xaNthSafe(2n, t0);
      return xaGtypTypeEvarsSplit((pairp(lits) ? xaGtypTagInvList(lits, invp, rem) : rem), fnevs, nomevs, subst);
    } else if ((al_equal(head(t0), "or") || al_equal(head(t0), "values"))) {
      return xaGtypTypeEvarsSplit(xaGtypTagInvList(nth(1n, t0), invp, rem), fnevs, nomevs, subst);
    } else if (al_equal(head(t0), "?")) {
      return xaGtypTypeEvarsSplit(cons(cons(nth(1n, t0), invp), rem), fnevs, nomevs, subst);
    } else if (al_equal(head(t0), "u")) {
      return xaGtypTypeEvarsSplit(cons(cons(nth(1n, t0), invp), cons(cons(nth(2n, t0), invp), rem)), fnevs, nomevs, subst);
    } else if (al_equal(head(t0), "vn")) {
      return xaGtypTypeEvarsSplit(cons(cons(nth(2n, t0), invp), rem), fnevs, nomevs, subst);
    } else {
      return xaGtypTypeEvarsSplit(rem, fnevs, nomevs, subst);
    }
  }
}

/**
 * Binds every effect variable of `fneff` mentioned in `pts` (under invariant flag `invp` and substitution `subst`)
 * to an unknown effect, updating `(emap . imap)`: covariant slots mark `'dyn` in `emap`, nominal/invariant/
 * contravariant slots mark `'ndyn` in `imap`.
 */
export function xaGtypBindEffUnknownPair(pts: unknown, invp: unknown, fneff: unknown, subst: unknown, emap: unknown, imap: unknown): unknown {
  const sp = xaGtypTypeEvarsSplit(xaGtypTagInvList(pts, invp, null), null, null, subst);
  return cons(
    xaGtypBindEffMark(head(sp), fneff, emap, sym("dyn")),
    xaGtypBindEffInvUnk(tail(sp), fneff, imap)
  );
}

/**
 * Reconciles invariant (`imap`) and covariant (`emap`) effect bindings for every callee effect parameter:
 * each invariant binding pins the parameter's exact effect, and any covariant binding must be a sub-effect of it.
 */
export function xaGtypReconcileEffMaps(fneff: unknown, emap: unknown, imap: unknown): unknown {
  if ((fneff === null)) {
    return emap;
  } else {
    const ev = head(fneff);
    const ihit = xaAvlGet(ev, imap);
    const chit = xaAvlGet(ev, emap);
    if ((ihit === null)) {
      return xaGtypReconcileEffMaps(tail(fneff), emap, imap);
    } else if ((al_eq(tail(ihit), sym("ndyn")) || al_eq(tail(ihit), sym("dyn")))) {
      const nval = (
        (al_eq(tail(ihit), sym("ndyn")) || ((!(chit === null)) && al_eq(tail(chit), sym("ndyn"))))
          ? sym("ndyn")
          : sym("dyn")
      );
      return xaGtypReconcileEffMaps(tail(fneff), xaAvlPut(ev, nval, emap), imap);
    } else if ((chit === null)) {
      return xaGtypReconcileEffMaps(tail(fneff), xaAvlPut(ev, tail(ihit), emap), imap);
    } else if ((al_eq(tail(chit), sym("dyn")) || al_eq(tail(chit), sym("ndyn")))) {
      if (al_truthy(xaGtypEffDefiniteP(tail(ihit)))) {
        throw new Error(("Type error: effect argument !" + (ev + (" of an invariant type is bound to both " + (xaGtypFmtEff(tail(ihit)) + " and !dyn")))));
      } else {
        return xaGtypReconcileEffMaps(tail(fneff), xaAvlPut(ev, tail(ihit), emap), imap);
      }
    } else if (al_truthy(xaGtypEffSubP(tail(chit), tail(ihit)))) {
      return xaGtypReconcileEffMaps(tail(fneff), xaAvlPut(ev, tail(ihit), emap), imap);
    } else {
      throw new Error(("Type error: effect argument !" + (ev + (" of an invariant type is bound to both " + (xaGtypFmtEff(tail(ihit)) + (" and " + xaGtypFmtEff(tail(chit))))))));
    }
  }
}

/**
 * Effect variables of `fneff` that no raw parameter type in `rawps` mentions: only the return type publishes
 * them, so no argument can bind them.
 */
export function xaGtypRetOnlyEvars(rawps: unknown, fneff: unknown): unknown {
  if ((fneff === null)) {
    return null;
  } else {
    return xaGtypEvarsMinus(fneff, xaFncapRawtEvars(rawps, null), null);
  }
}

/**
 * The `("eff" mask nil)` record of `fn`'s own inferred capabilities when it has return-only effect variables
 * and some capability, else nil. Every callable `fn`'s body builds into its result is charged to `fn`, so those
 * capabilities bound what a callback typed with such a variable can do; a function with none keeps the variable
 * polymorphic, as the phantom effect argument of a generated constructor (`make-Phantom`) needs.
 */
export function xaGtypRetOnlyEff(fn: unknown, rawps: unknown, fneff: unknown, st0: unknown): unknown {
  if ((xaGtypRetOnlyEvars(rawps, fneff) === null)) {
    return null;
  } else {
    const ce = xaGtypFnCapEff(fn, st0);
    const m = (pairp(ce) ? nth(1n, ce) : 0n);
    if ((numberp(m) && (!(al_equal(m, 0n))))) {
      return ["eff", m, null];
    } else {
      return null;
    }
  }
}

/** Binds each effect variable of `evs` the call left unbound in `emap` to `eff`. */
export function xaGtypBindRoLoop(evs: unknown, eff: unknown, emap: unknown): unknown {
  if ((evs === null)) {
    return emap;
  } else if ((!(xaAvlGet(head(evs), emap) === null))) {
    return xaGtypBindRoLoop(tail(evs), eff, emap);
  } else {
    return xaGtypBindRoLoop(tail(evs), eff, xaAvlPut(head(evs), eff, emap));
  }
}

/**
 * Binds the return-only effect variables of a call to `hn` to `hn`'s own capabilities (`xa-gtyp-ret-only-eff`),
 * so `(specs ls)` of `(def (specs !e) ((ls (list i64))) -> (list (ChildSpec sym sym !e)) (!io !actors !e) ...)`
 * reads back as `(list (ChildSpec sym sym (!io !actors)))`, never as a polymorphic result passing for `!pure`.
 */
export function xaGtypBindRetOnly(hn: unknown, rawps: unknown, fneff: unknown, st0: unknown, emap: unknown): unknown {
  const eff = xaGtypRetOnlyEff(hn, rawps, fneff, st0);
  if ((eff === null)) {
    return emap;
  } else {
    return xaGtypBindRoLoop(xaGtypRetOnlyEvars(rawps, fneff), eff, emap);
  }
}

/**
 * Extends the skolem type map of `fn`'s body check so each return-only effect variable reads as `fn`'s own
 * capabilities (`xa-gtyp-ret-only-eff`), exactly what every call site binds it to.
 */
export function xaGtypRetOnlyTmap(fn: unknown, rawps: unknown, st0: unknown, tmap: unknown): unknown {
  const fneff = ((st0 === null) ? null : xaSbGetVal((" ?gfneff:" + fn), st0));
  const eff = xaGtypRetOnlyEff(fn, rawps, fneff, st0);
  if ((eff === null)) {
    return tmap;
  } else {
    return xaGtypRoTmapLoop(xaGtypRetOnlyEvars(rawps, fneff), eff, tmap);
  }
}

/** Maps the effect token `!ev` of each `ev` in `evs` to `eff` in `tmap`. */
export function xaGtypRoTmapLoop(evs: unknown, eff: unknown, tmap: unknown): unknown {
  if ((evs === null)) {
    return tmap;
  } else {
    return xaGtypRoTmapLoop(tail(evs), eff, xaAvlPut(("!" + head(evs)), eff, tmap));
  }
}

/**
 * True when actual type `at` says nothing about the effects the structured parameter type `pt` carries: gradual
 * `any`, an unbound unification variable, the heterogeneous-slot marker, a heterogeneous literal that records no
 * element types, or a bare container name standing for any instance of `pt`. A `(Router !e)` parameter met by
 * such an argument cannot bind `!e`; leaving it unbound would charge nothing for the callbacks inside.
 */
export function xaGtypEffAtUnknownP(pt: unknown, at: unknown): unknown {
  if ((at === null)) {
    return true;
  } else if (al_equal(at, "__het__")) {
    return true;
  } else if (stringp(at)) {
    return ((al_equal(head(pt), "g") || al_equal(head(pt), "m")) ? xaGtypGradualCompatP(pt, at) : null);
  } else if (al_equal(head(at), "uv")) {
    return true;
  } else if (al_equal(head(at), "h")) {
    return al_bool((xaGtypHetElems(at) === null));
  } else {
    return null;
  }
}

/**
 * Explicit-worklist matcher binding callee effect parameters `fneff` from instantiated param types and actual arg
 * types. Each worklist entry carries `(list pt at invp)` so nominal effect arguments and types nested inside a
 * strict invariant container (`(pid M)`) pin exact bindings in `imap`, while covariant callback occurrences collect
 * lower bounds in `emap` checked as sub-effects by `xa-gtyp-reconcile-eff-maps`.
 */
export function xaGtypBindEffWork(stk: unknown, fneff: unknown, subst: unknown, emap: unknown, imap: unknown): unknown {
  if ((stk === null)) {
    return xaGtypReconcileEffMaps(fneff, emap, imap);
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const pt = nth(0n, it);
    const at = xaGtypDeref(nth(1n, it), subst);
    const invp = nth(2n, it);
    if (((pt === null) || (pairp(pt) === null) || al_equal(at, "nil") || al_equal(at, "__err__"))) {
      return xaGtypBindEffWork(rem, fneff, subst, emap, imap);
    } else {
      const tg = head(pt);
      if (((xaStrIn(tg, "eff", "fn", "?", "or") === null) && al_truthy(xaGtypEffAtUnknownP(pt, at)))) {
        const res = xaGtypBindEffUnknownPair([pt], invp, fneff, subst, emap, imap);
        return xaGtypBindEffWork(rem, fneff, subst, head(res), tail(res));
      } else if ((pairp(at) && al_equal(head(at), "u"))) {
        return xaGtypBindEffWork(cons([pt, nth(1n, at), invp], cons([pt, nth(2n, at), invp], rem)), fneff, subst, emap, imap);
      } else if (((!(al_equal(tg, "or"))) && al_truthy(xaGtypOrP(at)))) {
        return xaGtypBindEffWork(xaGtypPushEffOneToAll(pt, nth(1n, at), invp, rem), fneff, subst, emap, imap);
      } else if (((!(al_equal(tg, "?"))) && pairp(at) && al_equal(head(at), "?"))) {
        return xaGtypBindEffWork(cons([pt, nth(1n, at), invp], rem), fneff, subst, emap, imap);
      } else if (al_equal(tg, "fn")) {
        const pef = xaGtypFnEff(pt);
        const atfn = (pairp(at) && al_equal(head(at), "fn"));
        const aef0 = (al_truthy(atfn) ? xaGtypFnEff(at) : null);
        const aef = ((pairp(aef0) && al_truthy(xaGtypEvarsHasEuvP(nth(2n, aef0)))) ? null : aef0);
        const hasp = ((!(pef === null)) ? xaGtypEvarsAnyInP(nth(2n, pef), fneff) : null);
        const emap1 = (
          ((invp === null) && al_truthy(hasp))
            ? xaGtypBindEffEvars(nth(2n, pef), aef, fneff, emap)
            : emap
        );
        const imap1 = (
          ((!(invp === null)) && al_truthy(hasp))
            ? (
              (!(aef === null))
                ? xaGtypBindEffEvarsK(nth(2n, pef), aef, fneff, imap, true)
                : xaGtypBindEffInvUnk(nth(2n, pef), fneff, imap)
            )
            : imap
        );
        if (al_truthy(atfn)) {
          return xaGtypBindEffWork(xaGtypPushEffPairs(nth(1n, pt), nth(1n, at), true, cons([nth(2n, pt), nth(2n, at), invp], rem)), fneff, subst, emap1, imap1);
        } else {
          const r1 = xaGtypBindEffUnknownPair([nth(2n, pt)], invp, fneff, subst, emap1, imap1);
          const r2 = xaGtypBindEffUnknownPair(nth(1n, pt), true, fneff, subst, head(r1), tail(r1));
          return xaGtypBindEffWork(rem, fneff, subst, head(r2), tail(r2));
        }
      } else if (al_equal(tg, "?")) {
        if ((pairp(at) && al_equal(head(at), "?"))) {
          return xaGtypBindEffWork(cons([nth(1n, pt), nth(1n, at), invp], rem), fneff, subst, emap, imap);
        } else if (al_equal(at, "nil")) {
          return xaGtypBindEffWork(rem, fneff, subst, emap, imap);
        } else {
          return xaGtypBindEffWork(cons([nth(1n, pt), at, invp], rem), fneff, subst, emap, imap);
        }
      } else if (((al_equal(tg, "g") || al_equal(tg, "m")) &&
        pairp(at) &&
        (al_equal(head(at), "g") || al_equal(head(at), "m")) &&
        al_equal(nth(1n, pt), nth(1n, at)))) {
        return xaGtypBindEffWork(xaGtypPushEffGPairs(nth(1n, pt), xaGtypInvMode(nth(1n, pt)), nth(2n, pt), nth(2n, at), invp, 0n, subst, rem), fneff, subst, emap, imap);
      } else if ((al_equal(tg, "g") &&
        al_equal(nth(1n, pt), "pair") &&
        al_equal(xaListLen(nth(2n, pt)), 2n) &&
        pairp(at) &&
        (al_equal(head(at), "g") || al_equal(head(at), "h")) &&
        al_equal(nth(1n, at), "list") &&
        pairp(nth(2n, at)))) {
        return xaGtypBindEffWork(cons([nth(0n, nth(2n, pt)), head(nth(2n, at)), invp], cons([nth(1n, nth(2n, pt)), at, invp], rem)), fneff, subst, emap, imap);
      } else if ((al_equal(tg, "g") &&
        al_equal(nth(1n, pt), "list") &&
        al_equal(xaListLen(nth(2n, pt)), 1n) &&
        pairp(at) &&
        al_equal(head(at), "g") &&
        al_equal(nth(1n, at), "pair") &&
        al_equal(xaListLen(nth(2n, at)), 2n))) {
        return xaGtypBindEffWork(cons([head(nth(2n, pt)), nth(0n, nth(2n, at)), invp], cons([pt, nth(1n, nth(2n, at)), invp], rem)), fneff, subst, emap, imap);
      } else if ((al_equal(tg, "g") &&
        al_equal(nth(1n, pt), "tuple") &&
        pairp(nth(2n, pt)) &&
        pairp(xaGtypEffVecElems(at)))) {
        const es = xaGtypEffVecElems(at);
        return xaGtypBindEffWork((
          al_equal(xaListLen(es), xaListLen(nth(2n, pt)))
            ? xaGtypPushEffPairs(nth(2n, pt), es, invp, rem)
            : xaGtypPushEffAllToOne(nth(2n, pt), head(es), invp, rem)
        ), fneff, subst, emap, imap);
      } else if ((al_equal(tg, "g") &&
        al_truthy(xaGtypEffSeqTagP(nth(1n, pt))) &&
        al_equal(xaListLen(nth(2n, pt)), 1n) &&
        pairp(xaGtypEffVecElems(at)))) {
        return xaGtypBindEffWork(xaGtypPushEffOneToAll(head(nth(2n, pt)), xaGtypEffVecElems(at), invp, rem), fneff, subst, emap, imap);
      } else if (al_equal(tg, "or")) {
        const ats = ((pairp(at) && al_equal(head(at), "or")) ? nth(1n, at) : [at]);
        const sel = xaGtypPushEffOrOrs(nth(1n, pt), ats, invp, null);
        return xaGtypBindEffWork(xaRevPrepend(((sel === null) ? xaGtypPushEffAllToOne(nth(1n, pt), at, invp, null) : sel), rem), fneff, subst, emap, imap);
      } else if ((al_equal(tg, "values") && pairp(at) && al_equal(head(at), "values"))) {
        return xaGtypBindEffWork(xaGtypPushEffPairs(nth(1n, pt), nth(1n, at), invp, rem), fneff, subst, emap, imap);
      } else if (al_equal(tg, "vn")) {
        const es = xaGtypEffVecElems(at);
        return xaGtypBindEffWork(((es === null) ? rem : xaGtypPushEffOneToAll(nth(2n, pt), es, invp, rem)), fneff, subst, emap, imap);
      } else if ((al_equal(tg, "eff") && al_eq(invp, sym("cov")))) {
        const defp = (
          pairp(at) &&
          (al_equal(head(at), "eff") && al_bool((xaGtypEvarsHasEuvP(nth(2n, at)) === null)))
        );
        const inp = xaGtypEvarsAnyInP(nth(2n, pt), fneff);
        return xaGtypBindEffWork(rem, fneff, subst, ((al_truthy(defp) && al_truthy(inp)) ? xaGtypBindEffEvars(nth(2n, pt), at, fneff, emap) : emap), (((at === null) || (inp === null)) ? imap : (al_truthy(defp) ? imap : xaGtypBindEffInvUnk(nth(2n, pt), fneff, imap))));
      } else if (al_equal(tg, "eff")) {
        return xaGtypBindEffWork(rem, fneff, subst, emap, (((at === null) || (xaGtypEvarsAnyInP(nth(2n, pt), fneff) === null)) ? imap : ((pairp(at) && al_equal(head(at), "eff") && (xaGtypEvarsHasEuvP(nth(2n, at)) === null)) ? xaGtypBindEffEvarsK(nth(2n, pt), at, fneff, imap, true) : xaGtypBindEffInvUnk(nth(2n, pt), fneff, imap))));
      } else {
        const res = xaGtypBindEffUnknownPair([pt], invp, fneff, subst, emap, imap);
        return xaGtypBindEffWork(rem, fneff, subst, head(res), tail(res));
      }
    }
  }
}

/** Instantiates rigid effect parameters `fneff` inside instantiated callee parameter types `iptypes` at a call site. */
export function xaGtypInstEffPtypes(pts: unknown, fneff: unknown, acc: unknown): unknown {
  return xaGtypRwEffList(pts, fneff, null, sym("inst"), acc);
}

/** Unwraps an optional `("p" min_gid inner)` poly-scheme wrapper when inspecting local function types. */
export function xaGtypUnwrapPoly(vt: unknown): unknown {
  if ((pairp(vt) && al_equal(head(vt), "p"))) {
    return nth(2n, vt);
  } else {
    return vt;
  }
}

/**
 * Analyzes a callable argument executed by a higher-order form (`xa-try`, `spawn`, `pmap*`, `pfold`, `__xa_future`,
 * `__xa_par_run`, `funcall`/`apply`, or an effect-polymorphic callee) inside a lambda body, returning
 * `(list nstk nmask nevs)` or `nil` when the callee is dynamic/unknown (an `extern-c` name is never a builtin).
 */
export function xaGtypLamEffHoArg(targ: unknown, shad: unknown, env: unknown, state: unknown, subst: unknown, rem: unknown, mask: unknown, evs: unknown): unknown {
  if (al_truthy(xaFncapIsInlineLamP(targ))) {
    const lh = xaParseLambdaHdr(tail(targ));
    const nshad = xaSymSetAddList(nth(1n, lh), shad);
    return [xaPushExprsWith(nshad, rem, nth(4n, lh)), mask, evs];
  } else if (symbolp(targ)) {
    const tn = al_str(targ);
    if (al_truthy(xaSbHasP(tn, shad))) {
      return null;
    } else if ((!(xaAvlGet(tn, head(env)) === null))) {
      const vt = xaGtypDeref(xaGtypUnwrapPoly(tail(xaAvlGet(tn, head(env)))), subst);
      if ((pairp(vt) && al_equal(head(vt), "fn") && (!(xaGtypFnEff(vt) === null)))) {
        const ve = xaGtypFnEff(vt);
        if (al_truthy(xaGtypEvarsHasEuvP(nth(2n, ve)))) {
          return null;
        } else {
          return [rem, (mask | nth(1n, ve)), xaFncapUnionCaps(nth(2n, ve), evs)];
        }
      } else {
        return null;
      }
    } else if (al_truthy(xaSbHasP(tn, al_vec_ref(state, 1n)))) {
      if (((!(xaSbGetVal((" ?fneffdecl:" + tn), al_vec_ref(state, 3n)) === null)) ||
        (!(xaFncapCalleeEffParams(tn, al_vec_ref(state, 3n)) === null)))) {
        return null;
      } else {
        const fe = xaGtypFnCapEff(tn, al_vec_ref(state, 3n));
        if ((fe === null)) {
          return null;
        } else {
          return [rem, (mask | nth(1n, fe)), evs];
        }
      }
    } else if (((xaExternCP(tn, al_vec_ref(state, 3n)) === null) && (!(xaBuiltinInfo(xaBiName(tn)) === null)))) {
      const bn = xaBiName(tn);
      const thk = xaFncapHoKind(bn);
      if ((!(thk === null))) {
        return null;
      } else {
        const rc = xaOpRequiredCap(bn);
        return [rem, ((rc === null) ? mask : (mask | xaCapOneMask(rc))), evs];
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Explicit-stack predicate testing whether a raw type mentions an effect var in `efdecl`, either on a nested
 * `(fn ... eff)` annotation or as the effect ARGUMENT of an effect-parameterized nominal type (`(Router !e)`);
 * missing the second form made every lambda that captures such a value look dynamic-effect.
 */
export function xaGtypRawtHasEvarP(stk: unknown, efdecl: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const t0 = head(stk);
    const rem = tail(stk);
    if ((pairp(t0) && al_truthy(xaProperListP(t0)) && symbolp(head(t0)))) {
      const hs = stringDowncase(al_str(head(t0)));
      const as = tail(t0);
      if ((al_equal(hs, "fn") && al_equal(xaListLen(as), 3n) && al_truthy(xaProperListP(nth(0n, as))))) {
        const pe = xaParseFnTypeEff(nth(2n, as), null, null);
        if (((!(pe === null)) && al_truthy(xaFncapAnyInListP(nth(2n, pe), efdecl)))) {
          return true;
        } else {
          return xaGtypRawtHasEvarP(cons(nth(1n, as), xaRevPrepend(nth(0n, as), rem)), efdecl);
        }
      } else if ((al_equal(hs, "fn") && al_equal(xaListLen(as), 2n) && al_truthy(xaProperListP(nth(0n, as))))) {
        return xaGtypRawtHasEvarP(cons(nth(1n, as), xaRevPrepend(nth(0n, as), rem)), efdecl);
      } else if (al_truthy(xaEffListTargP(t0))) {
        return xaGtypRawtHasEvarP(xaRevPrepend(t0, rem), efdecl);
      } else {
        return xaGtypRawtHasEvarP(xaRevPrepend(as, rem), efdecl);
      }
    } else {
      const ev = xaEffTokenName(t0);
      if ((stringp(ev) && al_truthy(xaStrInListP(ev, efdecl)))) {
        return true;
      } else {
        return xaGtypRawtHasEvarP(rem, efdecl);
      }
    }
  }
}

/** Verifies that every declared effect variable in `efdecl` occurs somewhere inside callee raw parameter types `rawps`. */
export function xaGtypRawpsCoverEfdeclP(efdecl: unknown, rawps: unknown): unknown {
  if ((efdecl === null)) {
    return true;
  } else if (al_truthy(xaGtypRawtHasEvarP(rawps, [head(efdecl)]))) {
    return xaGtypRawpsCoverEfdeclP(tail(efdecl), rawps);
  } else {
    return null;
  }
}

/** Pushes `(rawp . elem)` pairs for every element of `xs` onto a poly-arg matching worklist `stk`. */
export function xaGtypLamEffPushOneToAll(rawp: unknown, xs: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaGtypLamEffPushOneToAll(rawp, tail(xs), cons(cons(rawp, head(xs)), stk));
  }
}

/** Pushes all non-tail expressions of a non-empty `progn` onto `rem`, returning `(last-expr . new-rem)`. */
export function xaGtypLamEffPushProgn(xs: unknown, shad: unknown, rem: unknown): unknown {
  if ((tail(xs) === null)) {
    return cons(head(xs), rem);
  } else {
    return xaGtypLamEffPushProgn(tail(xs), shad, cons(cons(head(xs), shad), rem));
  }
}

/**
 * Explicit-stack folder extracting `(mask . evs)` contributed to `efdecl` from `(raw-param-type . var-type)` pairs for
 * local variables passed to top-level or nested (`?`, `list`, `vec`, `pair`, `tuple`, etc.) effect-polymorphic params.
 */
export function xaGtypLamEffTyFold(stk: unknown, efdecl: unknown, subst: unknown, mask: unknown, evs: unknown): unknown {
  if ((stk === null)) {
    return cons(mask, evs);
  } else {
    const pr = head(stk);
    const rem = tail(stk);
    const rawp = head(pr);
    const vt = xaGtypDeref(xaGtypUnwrapPoly(tail(pr)), subst);
    if ((!(al_truthy(xaGtypRawtHasEvarP([rawp], efdecl))))) {
      return xaGtypLamEffTyFold(rem, efdecl, subst, mask, evs);
    } else if ((pairp(vt) && al_equal(head(vt), "u"))) {
      return xaGtypLamEffTyFold(cons(cons(rawp, nth(1n, vt)), cons(cons(rawp, nth(2n, vt)), rem)), efdecl, subst, mask, evs);
    } else if (((!(xaEffTokenName(rawp) === null)) || al_truthy(xaEffListTargP(rawp)))) {
      if ((pairp(vt) && al_equal(head(vt), "eff") && (xaGtypEvarsHasEuvP(nth(2n, vt)) === null))) {
        return xaGtypLamEffTyFold(rem, efdecl, subst, (mask | nth(1n, vt)), xaFncapUnionCaps(nth(2n, vt), evs));
      } else {
        return null;
      }
    } else if ((!(pairp(rawp) && al_truthy(xaProperListP(rawp)) && symbolp(head(rawp))))) {
      return null;
    } else {
      const hs0 = stringDowncase(al_str(head(rawp)));
      const hs = (((al_len(hs0) > 1n) && al_equal(al_at(hs0, 0n), 33n)) ? al_sub(hs0, 1n, al_len(hs0)) : hs0);
      const as = tail(rawp);
      if ((al_equal(hs, "fn") && al_equal(xaListLen(as), 3n) && al_truthy(xaProperListP(nth(0n, as))))) {
        if ((!(pairp(vt) && al_equal(head(vt), "fn")))) {
          return null;
        } else {
          const pe = xaParseFnTypeEff(nth(2n, as), null, null);
          const hasOut = ((!(pe === null)) ? xaFncapAnyInListP(nth(2n, pe), efdecl) : null);
          const hasIn = xaGtypRawtHasEvarP(cons(nth(1n, as), nth(0n, as)), efdecl);
          const ve = xaGtypFnEff(vt);
          if ((al_truthy(hasOut) && ((ve === null) || al_truthy(xaGtypEvarsHasEuvP(nth(2n, ve)))))) {
            return null;
          } else {
            const m1 = (al_truthy(hasOut) ? (mask | nth(1n, ve)) : mask);
            const e1 = (al_truthy(hasOut) ? xaFncapUnionCaps(nth(2n, ve), evs) : evs);
            if (al_truthy(hasIn)) {
              if ((!(al_equal(xaListLen(nth(0n, as)), xaListLen(nth(1n, vt)))))) {
                return null;
              } else {
                return xaGtypLamEffTyFold(cons(cons(nth(1n, as), nth(2n, vt)), xaGtypPushTypePairs(nth(0n, as), nth(1n, vt), rem)), efdecl, subst, m1, e1);
              }
            } else {
              return xaGtypLamEffTyFold(rem, efdecl, subst, m1, e1);
            }
          }
        }
      } else if ((al_equal(hs, "fn") && al_equal(xaListLen(as), 2n) && al_truthy(xaProperListP(nth(0n, as))))) {
        if ((pairp(vt) &&
          al_equal(head(vt), "fn") &&
          al_equal(xaListLen(nth(0n, as)), xaListLen(nth(1n, vt))))) {
          return xaGtypLamEffTyFold(cons(cons(nth(1n, as), nth(2n, vt)), xaGtypPushTypePairs(nth(0n, as), nth(1n, vt), rem)), efdecl, subst, mask, evs);
        } else {
          return null;
        }
      } else if ((al_equal(hs, "?") && al_equal(xaListLen(as), 1n))) {
        if (al_equal(vt, "nil")) {
          return xaGtypLamEffTyFold(rem, efdecl, subst, mask, evs);
        } else if ((pairp(vt) && al_equal(head(vt), "?"))) {
          return xaGtypLamEffTyFold(cons(cons(head(as), nth(1n, vt)), rem), efdecl, subst, mask, evs);
        } else {
          return xaGtypLamEffTyFold(cons(cons(head(as), vt), rem), efdecl, subst, mask, evs);
        }
      } else if ((al_equal(hs, "list") && al_equal(xaListLen(as), 1n) && al_equal(vt, "nil"))) {
        return xaGtypLamEffTyFold(rem, efdecl, subst, mask, evs);
      } else if ((al_equal(hs, "list") &&
        al_equal(xaListLen(as), 1n) &&
        pairp(vt) &&
        al_equal(head(vt), "g") &&
        al_equal(nth(1n, vt), "pair") &&
        al_equal(xaListLen(nth(2n, vt)), 2n))) {
        return xaGtypLamEffTyFold(cons(cons(head(as), nth(0n, nth(2n, vt))), cons(cons(rawp, nth(1n, nth(2n, vt))), rem)), efdecl, subst, mask, evs);
      } else if ((al_equal(hs, "vec") &&
        al_equal(xaListLen(as), 1n) &&
        pairp(vt) &&
        al_equal(head(vt), "g") &&
        al_equal(nth(1n, vt), "tuple"))) {
        return xaGtypLamEffTyFold(xaGtypLamEffPushOneToAll(head(as), nth(2n, vt), rem), efdecl, subst, mask, evs);
      } else if ((al_equal(hs, "tuple") &&
        pairp(vt) &&
        al_equal(head(vt), "g") &&
        al_equal(nth(1n, vt), "vec") &&
        pairp(xaNthSafe(3n, vt)) &&
        al_equal(xaListLen(nth(3n, vt)), xaListLen(as)))) {
        return xaGtypLamEffTyFold(xaGtypPushTypePairs(as, nth(3n, vt), rem), efdecl, subst, mask, evs);
      } else if ((pairp(vt) && al_equal(head(vt), "h") && pairp(xaNthSafe(2n, vt)))) {
        if ((al_equal(hs, nth(1n, vt)) && al_equal(xaListLen(as), 1n))) {
          return xaGtypLamEffTyFold(xaGtypLamEffPushOneToAll(head(as), nth(2n, vt), rem), efdecl, subst, mask, evs);
        } else if ((al_equal(hs, "tuple") &&
          al_equal(nth(1n, vt), "vec") &&
          al_equal(xaListLen(as), xaListLen(nth(2n, vt))))) {
          return xaGtypLamEffTyFold(xaGtypPushTypePairs(as, nth(2n, vt), rem), efdecl, subst, mask, evs);
        } else {
          return null;
        }
      } else if ((pairp(vt) &&
        (al_equal(head(vt), "g") || al_equal(head(vt), "m")) &&
        al_equal(nth(1n, vt), hs) &&
        al_equal(xaListLen(nth(2n, vt)), xaListLen(as)))) {
        return xaGtypLamEffTyFold(xaGtypPushTypePairs(as, nth(2n, vt), rem), efdecl, subst, mask, evs);
      } else {
        return null;
      }
    }
  }
}

/**
 * Explicit-stack worker matching call arguments against effect-polymorphic raw parameter types (including nested
 * `(? (fn ... !e))`, `(list (fn ... !e))`, `(vec ...)`, `(pair ...)`, `(tuple ...)`, and typed local vars).
 */
export function xaGtypLamEffPolyWork(stk: unknown, efdecl: unknown, shad: unknown, env: unknown, state: unknown, subst: unknown, rem: unknown, mask: unknown, evs: unknown): unknown {
  if ((stk === null)) {
    return [rem, mask, evs];
  } else {
    const pr = head(stk);
    const srem = tail(stk);
    const rawp = head(pr);
    const arg = tail(pr);
    if ((!(al_truthy(xaGtypRawtHasEvarP([rawp], efdecl))))) {
      return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, cons(cons(arg, shad), rem), mask, evs);
    } else if ((pairp(arg) &&
      al_truthy(xaProperListP(arg)) &&
      symbolp(head(arg)) &&
      al_equal(al_str(head(arg)), "if") &&
      al_equal(xaListLen(tail(arg)), 3n))) {
      return xaGtypLamEffPolyWork(cons(cons(rawp, nth(2n, arg)), cons(cons(rawp, nth(3n, arg)), srem)), efdecl, shad, env, state, subst, cons(cons(nth(1n, arg), shad), rem), mask, evs);
    } else if ((pairp(arg) &&
      al_truthy(xaProperListP(arg)) &&
      symbolp(head(arg)) &&
      al_equal(al_str(head(arg)), "progn") &&
      pairp(tail(arg)))) {
      const pgr = xaGtypLamEffPushProgn(tail(arg), shad, rem);
      return xaGtypLamEffPolyWork(cons(cons(rawp, head(pgr)), srem), efdecl, shad, env, state, subst, tail(pgr), mask, evs);
    } else if ((!(pairp(rawp) && al_truthy(xaProperListP(rawp)) && symbolp(head(rawp))))) {
      return null;
    } else {
      const hs0 = stringDowncase(al_str(head(rawp)));
      const hs = (((al_len(hs0) > 1n) && al_equal(al_at(hs0, 0n), 33n)) ? al_sub(hs0, 1n, al_len(hs0)) : hs0);
      const as = tail(rawp);
      const lhit = (
        (symbolp(arg) && (!(arg === null)) && (xaSbHasP(al_str(arg), shad) === null))
          ? xaAvlGet(al_str(arg), head(env))
          : null
      );
      if ((al_equal(hs, "fn") && al_equal(xaListLen(as), 3n) && al_truthy(xaProperListP(nth(0n, as))))) {
        if (al_truthy(xaGtypRawtHasEvarP(cons(nth(1n, as), nth(0n, as)), efdecl))) {
          if ((lhit === null)) {
            return null;
          } else {
            const tr = xaGtypLamEffTyFold([cons(rawp, tail(lhit))], efdecl, subst, mask, evs);
            if ((tr === null)) {
              return null;
            } else {
              return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr));
            }
          }
        } else {
          const r = xaGtypLamEffHoArg(arg, shad, env, state, subst, rem, mask, evs);
          if ((r === null)) {
            return null;
          } else {
            return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, nth(0n, r), nth(1n, r), nth(2n, r));
          }
        }
      } else if ((al_equal(hs, "?") && al_equal(xaListLen(as), 1n))) {
        if (((arg === null) || al_equal(arg, [sym("quote"), null]))) {
          return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, mask, evs);
        } else if ((!(lhit === null))) {
          const tr = xaGtypLamEffTyFold([cons(rawp, tail(lhit))], efdecl, subst, mask, evs);
          if ((tr === null)) {
            return null;
          } else {
            return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr));
          }
        } else {
          return xaGtypLamEffPolyWork(cons(cons(head(as), arg), srem), efdecl, shad, env, state, subst, rem, mask, evs);
        }
      } else if ((al_equal(hs, "list") && al_equal(xaListLen(as), 1n))) {
        if (((arg === null) || al_equal(arg, [sym("quote"), null]))) {
          return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, mask, evs);
        } else if ((!(lhit === null))) {
          const tr = xaGtypLamEffTyFold([cons(rawp, tail(lhit))], efdecl, subst, mask, evs);
          if ((tr === null)) {
            return null;
          } else {
            return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr));
          }
        } else if ((pairp(arg) && al_truthy(xaProperListP(arg)) && symbolp(head(arg)))) {
          const ahn = al_str(head(arg));
          const abn = xaBiName(ahn);
          if ((al_truthy(xaSbHasP(ahn, shad)) ||
            al_truthy(xaSbHasP(ahn, al_vec_ref(state, 1n))) ||
            (!(xaAvlGet(ahn, head(env)) === null)) ||
            al_truthy(xaExternCP(ahn, al_vec_ref(state, 3n))))) {
            return null;
          } else if (al_equal(abn, "list")) {
            return xaGtypLamEffPolyWork(xaGtypLamEffPushOneToAll(head(as), tail(arg), srem), efdecl, shad, env, state, subst, rem, mask, evs);
          } else if ((al_equal(abn, "cons") && al_equal(xaListLen(tail(arg)), 2n))) {
            return xaGtypLamEffPolyWork(cons(cons(head(as), nth(1n, arg)), cons(cons(rawp, nth(2n, arg)), srem)), efdecl, shad, env, state, subst, rem, mask, evs);
          } else {
            return null;
          }
        } else {
          return null;
        }
      } else if ((al_equal(hs, "vec") && al_equal(xaListLen(as), 1n))) {
        if ((!(lhit === null))) {
          const tr = xaGtypLamEffTyFold([cons(rawp, tail(lhit))], efdecl, subst, mask, evs);
          if ((tr === null)) {
            return null;
          } else {
            return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr));
          }
        } else if ((pairp(arg) && al_truthy(xaProperListP(arg)) && symbolp(head(arg)))) {
          const ahn = al_str(head(arg));
          const abn = xaBiName(ahn);
          if (((xaSbHasP(ahn, shad) === null) &&
            (xaSbHasP(ahn, al_vec_ref(state, 1n)) === null) &&
            (xaAvlGet(ahn, head(env)) === null) &&
            (xaExternCP(ahn, al_vec_ref(state, 3n)) === null) &&
            al_equal(abn, "vec"))) {
            return xaGtypLamEffPolyWork(xaGtypLamEffPushOneToAll(head(as), tail(arg), srem), efdecl, shad, env, state, subst, rem, mask, evs);
          } else {
            return null;
          }
        } else {
          return null;
        }
      } else if ((al_equal(hs, "pair") && al_equal(xaListLen(as), 2n))) {
        if ((!(lhit === null))) {
          const tr = xaGtypLamEffTyFold([cons(rawp, tail(lhit))], efdecl, subst, mask, evs);
          if ((tr === null)) {
            return null;
          } else {
            return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr));
          }
        } else if ((pairp(arg) &&
          al_truthy(xaProperListP(arg)) &&
          symbolp(head(arg)) &&
          al_equal(xaListLen(tail(arg)), 2n))) {
          const ahn = al_str(head(arg));
          const abn = xaBiName(ahn);
          if (((xaSbHasP(ahn, shad) === null) &&
            (xaSbHasP(ahn, al_vec_ref(state, 1n)) === null) &&
            (xaAvlGet(ahn, head(env)) === null) &&
            (xaExternCP(ahn, al_vec_ref(state, 3n)) === null) &&
            al_equal(abn, "cons"))) {
            return xaGtypLamEffPolyWork(cons(cons(nth(0n, as), nth(1n, arg)), cons(cons(nth(1n, as), nth(2n, arg)), srem)), efdecl, shad, env, state, subst, rem, mask, evs);
          } else {
            return null;
          }
        } else {
          return null;
        }
      } else if (al_equal(hs, "tuple")) {
        if ((!(lhit === null))) {
          const tr = xaGtypLamEffTyFold([cons(rawp, tail(lhit))], efdecl, subst, mask, evs);
          if ((tr === null)) {
            return null;
          } else {
            return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr));
          }
        } else if ((pairp(arg) &&
          al_truthy(xaProperListP(arg)) &&
          symbolp(head(arg)) &&
          al_equal(xaListLen(tail(arg)), xaListLen(as)))) {
          const ahn = al_str(head(arg));
          const abn = xaBiName(ahn);
          if (((xaSbHasP(ahn, shad) === null) &&
            (xaSbHasP(ahn, al_vec_ref(state, 1n)) === null) &&
            (xaAvlGet(ahn, head(env)) === null) &&
            (xaExternCP(ahn, al_vec_ref(state, 3n)) === null) &&
            al_equal(abn, "vec"))) {
            return xaGtypLamEffPolyWork(xaGtypPushTypePairs(as, tail(arg), srem), efdecl, shad, env, state, subst, rem, mask, evs);
          } else {
            return null;
          }
        } else {
          return null;
        }
      } else {
        if ((lhit === null)) {
          return null;
        } else {
          const tr = xaGtypLamEffTyFold([cons(rawp, tail(lhit))], efdecl, subst, mask, evs);
          if ((tr === null)) {
            return null;
          } else {
            return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr));
          }
        }
      }
    }
  }
}

/**
 * Analyzes positional call arguments to an effect-polymorphic callee inside `xa-gtyp-lam-eff-loop`, folding top-level
 * and nested (`?`, `list`, `vec`, `pair`, `tuple`, etc.) effect-variable args into `(mask, evs)` or returning `nil`.
 */
export function xaGtypLamEffPolyArgs(args: unknown, rawps: unknown, efdecl: unknown, shad: unknown, env: unknown, state: unknown, subst: unknown, rem: unknown, mask: unknown, evs: unknown): unknown {
  return xaGtypLamEffPolyWork(xaGtypPushTypePairs(rawps, args, null), efdecl, shad, env, state, subst, rem, mask, evs);
}

/** Scans every thunk inside `(__xa_par_vec ...)` for `xa-gtyp-lam-eff-loop`, returning `nil` if any thunk is dynamic. */
export function xaGtypLamEffParVec(elems: unknown, shad: unknown, env: unknown, state: unknown, subst: unknown, rem: unknown, mask: unknown, evs: unknown): unknown {
  if ((elems === null)) {
    return [rem, mask, evs];
  } else {
    const r = xaGtypLamEffHoArg(head(elems), shad, env, state, subst, rem, mask, evs);
    if ((r === null)) {
      return null;
    } else {
      return xaGtypLamEffParVec(tail(elems), shad, env, state, subst, nth(0n, r), nth(1n, r), nth(2n, r));
    }
  }
}

/** Explicit-stack fast scanner computing `("eff" mask evars)` of a lambda body under `env` and `state` (`nil` if dynamic/unknown). */
export function xaGtypLamEffLoop(stk: unknown, env: unknown, state: unknown, subst: unknown, mask: unknown, evs: unknown): unknown {
  if ((stk === null)) {
    return ["eff", mask, evs];
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const expr = head(it);
    const shad = tail(it);
    if ((pairp(expr) === null)) {
      return xaGtypLamEffLoop(rem, env, state, subst, mask, evs);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return null;
      } else {
        const hn = al_str(hd);
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaGtypLamEffLoop(rem, env, state, subst, mask, evs);
        } else if (al_equal(hn, "let")) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
            return xaGtypLamEffLoop(rem, env, state, subst, mask, evs);
          } else {
            const bnds = head(args);
            const s1 = xaFncapPushLetRhss(bnds, shad, rem);
            const nshad = xaSymSetAddList(xaO2LetBndNames(bnds, null), shad);
            return xaGtypLamEffLoop(xaPushExprsWith(nshad, s1, tail(args)), env, state, subst, mask, evs);
          }
        } else if (al_equal(hn, "let*")) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
            return xaGtypLamEffLoop(rem, env, state, subst, mask, evs);
          } else {
            const lr = xaFncapPushLetstar(head(args), shad, rem);
            return xaGtypLamEffLoop(xaPushExprsWith(head(lr), tail(lr), tail(args)), env, state, subst, mask, evs);
          }
        } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null) || (pairp(tail(tail(args))) === null))) {
            return xaGtypLamEffLoop(rem, env, state, subst, mask, evs);
          } else {
            const nshad = xaSymSetAddList(xaPureParamNames(head(args), null), shad);
            const s1 = cons(cons(nth(1n, args), shad), xaPushExprsWith(nshad, rem, tail(tail(args))));
            return xaGtypLamEffLoop(s1, env, state, subst, mask, evs);
          }
        } else if (al_equal(hn, "lambda")) {
          return xaGtypLamEffLoop(rem, env, state, subst, mask, evs);
        } else if (al_equal(hn, "cond")) {
          return xaGtypLamEffLoop(xaFncapPushCond(args, shad, rem), env, state, subst, mask, evs);
        } else if (al_equal(hn, "case")) {
          if ((pairp(args) === null)) {
            return xaGtypLamEffLoop(rem, env, state, subst, mask, evs);
          } else {
            return xaGtypLamEffLoop(cons(cons(head(args), shad), xaFncapPushCase(tail(args), shad, rem)), env, state, subst, mask, evs);
          }
        } else if ((al_equal(hn, "if") ||
          al_equal(hn, "and") ||
          al_equal(hn, "or") ||
          al_equal(hn, "progn") ||
          al_equal(hn, "values") ||
          al_equal(hn, "with-arena") ||
          al_equal(hn, "catch-return") ||
          al_equal(hn, "return-val") ||
          al_equal(hn, "__xa_while"))) {
          return xaGtypLamEffLoop(xaPushExprsWith(shad, rem, args), env, state, subst, mask, evs);
        } else if ((al_equal(hn, "__xa_uniq") || al_equal(hn, "__xa_setq"))) {
          return xaGtypLamEffLoop((pairp(tail(args)) ? cons(cons(nth(1n, args), shad), rem) : rem), env, state, subst, mask, evs);
        } else if (al_truthy(xaSbHasP(hn, shad))) {
          return null;
        } else if ((!(xaAvlGet(hn, head(env)) === null))) {
          const vt = xaGtypDeref(xaGtypUnwrapPoly(tail(xaAvlGet(hn, head(env)))), subst);
          if ((pairp(vt) && al_equal(head(vt), "fn") && (!(xaGtypFnEff(vt) === null)))) {
            const ve = xaGtypFnEff(vt);
            if (al_truthy(xaGtypEvarsHasEuvP(nth(2n, ve)))) {
              return null;
            } else {
              return xaGtypLamEffLoop(xaPushExprsWith(shad, rem, args), env, state, subst, (mask | nth(1n, ve)), xaFncapUnionCaps(nth(2n, ve), evs));
            }
          } else {
            return null;
          }
        } else if (al_truthy(xaSbHasP(hn, al_vec_ref(state, 1n)))) {
          const st0 = al_vec_ref(state, 3n);
          const fe = xaGtypFnCapEff(hn, st0);
          const efdecl = xaSbGetVal((" ?fneffdecl:" + hn), st0);
          if ((fe === null)) {
            return null;
          } else if ((efdecl === null)) {
            return xaGtypLamEffLoop(xaPushExprsWith(shad, rem, args), env, state, subst, (mask | nth(1n, fe)), evs);
          } else {
            const ghit = xaGtypRawSignature(hn, state);
            const rawps = ((ghit === null) ? null : head(ghit));
            if (((ghit === null) ||
              (!(xaListLen(args) === xaListLen(rawps))) ||
              (!(al_truthy(xaGtypRawpsCoverEfdeclP(efdecl, rawps)))))) {
              return null;
            } else {
              const pr = xaGtypLamEffPolyArgs(args, rawps, efdecl, shad, env, state, subst, rem, (mask | nth(1n, fe)), evs);
              if ((pr === null)) {
                return null;
              } else {
                return xaGtypLamEffLoop(nth(0n, pr), env, state, subst, nth(1n, pr), nth(2n, pr));
              }
            }
          }
        } else if (al_truthy(xaExternCP(hn, al_vec_ref(state, 3n)))) {
          return xaGtypLamEffLoop(xaPushExprsWith(shad, rem, args), env, state, subst, (mask | xaCapOneMask("ffi")), evs);
        } else {
          const bn = xaBiName(hn);
          const rc = xaOpCallRequiredCap(bn, args);
          const hk = xaFncapHoKind(bn);
          if (al_equal(hk, 3n)) {
            if ((pairp(args) === null)) {
              return null;
            } else {
              const sr0 = xaPushExprsWith(shad, rem, tail(args));
              const r0 = xaGtypLamEffHoArg(head(args), shad, env, state, subst, sr0, mask, evs);
              if ((r0 === null)) {
                return null;
              } else {
                return xaGtypLamEffLoop(nth(0n, r0), env, state, subst, nth(1n, r0), nth(2n, r0));
              }
            }
          } else if ((!(hk === null))) {
            const hrc = xaFncapHoReq(hk);
            const m0 = ((hrc === null) ? mask : (mask | xaCapOneMask(hrc)));
            if (al_equal(hk, 7n)) {
              if ((pairp(args) &&
                (tail(args) === null) &&
                pairp(head(args)) &&
                symbolp(head(head(args))) &&
                al_equal(al_str(head(head(args))), "__xa_par_vec"))) {
                const pr = xaGtypLamEffParVec(tail(head(args)), shad, env, state, subst, rem, m0, evs);
                if ((pr === null)) {
                  return null;
                } else {
                  return xaGtypLamEffLoop(nth(0n, pr), env, state, subst, nth(1n, pr), nth(2n, pr));
                }
              } else {
                return null;
              }
            } else if (al_equal(hk, 5n)) {
              if ((pairp(args) && pairp(tail(args)))) {
                const sr0 = xaPushExprsWith(shad, rem, tail(tail(args)));
                const r0 = xaGtypLamEffHoArg(head(args), shad, env, state, subst, sr0, m0, evs);
                if ((r0 === null)) {
                  return null;
                } else {
                  const r1 = xaGtypLamEffHoArg(nth(1n, args), shad, env, state, subst, nth(0n, r0), nth(1n, r0), nth(2n, r0));
                  if ((r1 === null)) {
                    return null;
                  } else {
                    return xaGtypLamEffLoop(nth(0n, r1), env, state, subst, nth(1n, r1), nth(2n, r1));
                  }
                }
              } else {
                return null;
              }
            } else {
              if ((pairp(args) === null)) {
                return null;
              } else {
                const sr0 = xaPushExprsWith(shad, rem, tail(args));
                const r0 = xaGtypLamEffHoArg(head(args), shad, env, state, subst, sr0, m0, evs);
                if ((r0 === null)) {
                  return null;
                } else {
                  return xaGtypLamEffLoop(nth(0n, r0), env, state, subst, nth(1n, r0), nth(2n, r0));
                }
              }
            }
          } else if ((!(rc === null))) {
            return xaGtypLamEffLoop(xaPushExprsWith(shad, rem, args), env, state, subst, (mask | xaCapOneMask(rc)), evs);
          } else {
            return xaGtypLamEffLoop(xaPushExprsWith(shad, rem, args), env, state, subst, mask, evs);
          }
        }
      }
    }
  }
}

/** Computes the static capability effect `("eff" mask evars)` of a lambda body (or `nil` if it performs dynamic calls). */
export function xaGtypLamEffBody(body: unknown, env: unknown, state: unknown, subst: unknown): unknown {
  return xaGtypLamEffLoop(xaPushExprsWith(null, null, body), env, state, subst, 0n, null);
}

/** Validates an inline surface type annotation inside a `lambda`/`bind`/`mv-let` against `st0`, function type params, and effect vars. */
export function xaGtypValidateBodyType(rawt: unknown, state: unknown): unknown {
  const curfn = al_vec_ref(state, 0n);
  const st0 = al_vec_ref(state, 3n);
  const fntps = xaSbGetVal((" ?gfntp:" + curfn), st0);
  const tpset = ((fntps === null) ? null : xaStrListToAvl(fntps, null));
  const fneff = xaSbGetVal((" ?gfneff:" + curfn), st0);
  const effset = ((fneff === null) ? null : xaStrListToAvl(fneff, null));
  const _v1 = xaNormTypeValidateLoop([cons(rawt, null)], st0, true, tpset, true);
  return xaValidateFnTypeEffs([rawt], effset);
}

/** `xa-gtyp-validate-body-type` for a `lambda` parameter or `bind`/`mv-let` binder, where `(values ...)` is never valid. */
export function xaGtypValidateBinderType(rawt: unknown, state: unknown): unknown {
  const _vchk = xaChkNotValuesType(rawt);
  return xaGtypValidateBodyType(rawt, state);
}

/**
 * Allocates parameter bindings for a `(lambda rawps ...)`: typed params use their declared types,
 * while untyped params allocate fresh UVs (or raise under `--strict-types` when `check-strict` is set).
 */
export function xaGtypAllocLamParams(rawps: unknown, env: unknown, gid: unknown, acc: unknown, state: unknown, checkStrict: unknown): unknown {
  if ((rawps === null)) {
    return [env, reverse(acc), gid];
  } else {
    const p = head(rawps);
    const st0 = al_vec_ref(state, 3n);
    const strictP = (
      al_truthy(checkStrict)
        ? (al_bool((!(st0 === null))) && al_bool((!(xaSbGetVal(" ?strict_tc", st0) === null))))
        : null
    );
    if (al_truthy(xaRestMarkerP(p))) {
      const _rok = xaChkRestTailType(tail(rawps));
      const rp = (pairp(tail(rawps)) ? head(tail(rawps)) : null);
      if ((rp === null)) {
        return [env, reverse(acc), gid];
      } else if (pairp(rp)) {
        return xaGtypAllocLamParams(tail(rawps), env, gid, acc, state, checkStrict);
      } else {
        const lt = ["g", "list", [null]];
        return xaGtypAllocLamParams(tail(tail(rawps)), xaGtypEnvPut(al_str(rp), lt, env), gid, cons(lt, acc), state, checkStrict);
      }
    } else if (pairp(p)) {
      const nm = al_str(head(p));
      const rawt = nth(1n, p);
      const _v = xaGtypValidateBinderType(rawt, state);
      const pt = xaGtypRawEval(rawt, al_vec_ref(state, 7n), st0, null);
      return xaGtypAllocLamParams(tail(rawps), xaGtypEnvPut(nm, pt, env), gid, cons(pt, acc), state, checkStrict);
    } else {
      const nm = al_str(p);
      if (al_truthy(strictP)) {
        throw new Error(("Strict type error in " + (al_vec_ref(state, 0n) + (": untyped lambda parameter " + nm))));
      } else {
        const uv = ["uv", gid];
        return xaGtypAllocLamParams(tail(rawps), xaGtypEnvPut(nm, uv, env), (gid + 1n), cons(uv, acc), state, checkStrict);
      }
    }
  }
}

/**
 * Binds `lambda` parameters against expected `(fn (fps...) ...)` parameter types, checking explicit annotations
 * contravariantly (`expected <: declared`) and enforcing `--strict-types` when expected param is `any`.
 */
export function xaGtypBindLamExpected(rawps: unknown, fps: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  if (((rawps === null) || (fps === null))) {
    return cons(env, dyn);
  } else {
    const p = head(rawps);
    const fp = head(fps);
    const st0 = al_vec_ref(state, 3n);
    const strictP = (al_bool((!(st0 === null))) && al_bool((!(xaSbGetVal(" ?strict_tc", st0) === null))));
    if (al_truthy(xaRestMarkerP(p))) {
      return xaGtypBindLamExpected(tail(rawps), fps, env, state, dyn);
    } else if (pairp(p)) {
      const nm = al_str(head(p));
      const rawt = nth(1n, p);
      const _v = xaGtypValidateBinderType(rawt, state);
      const pt = xaGtypRawEval(rawt, al_vec_ref(state, 7n), st0, null);
      const ur = xaGtypUnifyOne(fp, pt, dyn);
      if (al_truthy(head(ur))) {
        return xaGtypBindLamExpected(tail(rawps), tail(fps), xaGtypEnvPut(nm, pt, env), state, tail(ur));
      } else {
        throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": lambda parameter " + (nm + (" declared " + (xaGtypFmtEval(pt, head(dyn), null) + (" incompatible with expected " + xaGtypFmtEval(fp, head(dyn), null)))))))));
      }
    } else {
      const nm = al_str(p);
      const dfp = xaGtypDeref(fp, head(dyn));
      if ((al_truthy(strictP) && (dfp === null))) {
        throw new Error(("Strict type error in " + (al_vec_ref(state, 0n) + (": untyped lambda parameter " + nm))));
      } else {
        return xaGtypBindLamExpected(tail(rawps), tail(fps), xaGtypEnvPut(nm, fp, env), state, dyn);
      }
    }
  }
}

/**
 * Binds `mv-let`/`bind` variables slot-by-slot against `ts` (`nil` pads extra untyped slots), validating explicit
 * annotations and unifying each annotated slot against its produced type.
 */
export function xaGtypBindMvletSlots(vars: unknown, ts: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  if ((vars === null)) {
    return cons(env, dyn);
  } else {
    const v = head(vars);
    const nm = al_str(xaChkBinderName(v));
    const st = (pairp(ts) ? head(ts) : "nil");
    const rts = (pairp(ts) ? tail(ts) : null);
    const st0 = al_vec_ref(state, 3n);
    if (pairp(v)) {
      const rawt = nth(1n, v);
      const _v = xaGtypValidateBinderType(rawt, state);
      const declt = xaGtypRawEval(rawt, al_vec_ref(state, 7n), st0, null);
      if (((declt === null) || al_equal(st, "__err__"))) {
        return xaGtypBindMvletSlots(tail(vars), rts, xaGtypEnvPut(nm, declt, env), state, dyn);
      } else {
        const dst = xaGtypDeref(st, head(dyn));
        const _sa = (
          (al_truthy(al_vec_ref(state, 10n)) && (dst === null) && (xaGtypEaP(declt) === null))
            ? (() => { throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": bind variable " + (nm + (" expected " + (xaGtypFmtEval(declt, head(dyn), null) + ", got any"))))))); })()
            : true
        );
        const _pe = xaGtypStrictPidChkErasure(("bind " + nm), [st], [declt], state, dyn);
        const _bc = xaGtrecChkBinderCast(st, declt, head(dyn), "bind binder");
        const _nt = xaNtGchkRefined(st, declt, state, dyn);
        const ur = xaGtypUnifyOne(st, declt, dyn);
        if (al_truthy(head(ur))) {
          const dyn1 = tail(ur);
          return xaGtypBindMvletSlots(tail(vars), rts, xaGtypEnvPut(nm, xaGtypResolveEval(declt, head(dyn1), null), env), state, dyn1);
        } else {
          throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": bind variable " + (nm + (" expected " + (xaGtypFmtEval(declt, head(dyn), null) + (", got " + xaGtypFmtEval(st, head(dyn), null)))))))));
        }
      }
    } else {
      return xaGtypBindMvletSlots(tail(vars), rts, xaGtypEnvPut(nm, (al_equal(st, "__err__") ? null : xaGtypResolveEval(st, head(dyn), null)), env), state, dyn);
    }
  }
}

/**
 * Binds `mv-let`/`bind` variables when the producer type `prod` is unknown (`any`/`"__err__"`/`"uv"`), validating
 * any explicit annotations and binding unannotated variables to `nil`. Effects are erased at runtime, so a binder
 * annotated with a definite effect claim (`(r (Router !pure))`) never accepts a producer of unknown type; under
 * `--strict-types`, no typed binder accepts an `any` producer.
 */
export function xaGtypBindMvletAny(vars: unknown, prod: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  if ((vars === null)) {
    return cons(env, dyn);
  } else {
    const v = head(vars);
    const nm = al_str(xaChkBinderName(v));
    const st0 = al_vec_ref(state, 3n);
    if (pairp(v)) {
      const rawt = nth(1n, v);
      const _v = xaGtypValidateBinderType(rawt, state);
      const declt = xaGtypRawEval(rawt, al_vec_ref(state, 7n), st0, null);
      const _rc = (al_equal(prod, "__err__") ? true : xaGtrecChkBinderCast(null, declt, head(dyn), "bind binder"));
      const _nt = (al_equal(prod, "__err__") ? true : xaNtGchkRefined(null, declt, state, dyn));
      const _c = (
        ((!(al_equal(prod, "__err__"))) &&
          (al_truthy(xaGtypEffCastBadP(declt, head(dyn))) ||
            (al_truthy(al_vec_ref(state, 10n)) && (!(declt === null)) && (xaGtypEaP(declt) === null))))
          ? (() => { throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": bind/mv-let binder " + (nm + (" expected " + (xaGtypFmtEval(declt, head(dyn), null) + ", got any"))))))); })()
          : true
      );
      return xaGtypBindMvletAny(tail(vars), prod, xaGtypEnvPut(nm, declt, env), state, dyn);
    } else {
      return xaGtypBindMvletAny(tail(vars), prod, xaGtypEnvPut(
        nm,
        (
          (al_truthy(al_vec_ref(state, 10n)) && (prod === null) && (xaGtypCurfnUntypedP(state) === null))
            ? "__unk__"
            : null
        ),
        env
      ), state, dyn);
    }
  }
}

/**
 * Type-checks `mv-let`/`bind` binders against producer type `pt`, enforcing slot arity on typed `bind`, declared
 * `-> (values ...)`, and `--strict-types` while keeping legacy untyped nil-padding semantics intact.
 */
export function xaGtypBindMvlet(vars: unknown, pt: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  const dpt = xaGtypDeref(pt, head(dyn));
  const nvars = xaListLen(vars);
  const hasAnn = xaPureTypedBinderP(vars);
  const st0 = al_vec_ref(state, 3n);
  const strictP = (al_bool((!(st0 === null))) && al_bool((!(xaSbGetVal(" ?strict_tc", st0) === null))));
  if ((pairp(dpt) && al_equal(head(dpt), "values"))) {
    const ts = nth(1n, dpt);
    const nts = xaListLen(ts);
    const expl = al_bool((!(xaNthSafe(2n, dpt) === null)));
    if (((!(al_equal(nvars, nts))) && (al_truthy(hasAnn) || al_truthy(strictP) || al_truthy(expl)))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": bind/mv-let expected " + (al_str(nvars) + (" values, got " + al_str(nts)))))));
    } else {
      return xaGtypBindMvletSlots(vars, ts, env, state, dyn);
    }
  } else if (((dpt === null) || al_equal(dpt, "__err__") || (pairp(dpt) && al_equal(head(dpt), "uv")))) {
    if ((al_equal(nvars, 1n) && pairp(dpt) && al_equal(head(dpt), "uv") && pairp(head(vars)))) {
      return xaGtypBindMvletSlots(vars, [dpt], env, state, dyn);
    } else {
      return xaGtypBindMvletAny(vars, dpt, env, state, dyn);
    }
  } else if (al_equal(nvars, 1n)) {
    return xaGtypBindMvletSlots(vars, [dpt], env, state, dyn);
  } else if ((al_truthy(hasAnn) || al_truthy(strictP))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": bind/mv-let expected " + (al_str(nvars) + (" values, got single value " + xaGtypFmtEval(dpt, head(dyn), null)))))));
  } else {
    return xaGtypBindMvletSlots(vars, [dpt], env, state, dyn);
  }
}

/** Looks up a raw signature without constructing a prefixed string at each call or function reference. */
export function xaGtypRawSignature(nm: unknown, state: unknown): unknown {
  return xaSbGetVal(nm, al_vec_ref(state, 9n));
}

/** Infers a first-class function type `("fn" params ret [eff])` for a top-level function or builtin reference. */
export function xaGtypFnRefType(nm: unknown, state: unknown, dyn: unknown): unknown {
  const funs = al_vec_ref(state, 1n);
  const ft2 = al_vec_ref(state, 2n);
  const st0 = al_vec_ref(state, 3n);
  const grtbl = al_vec_ref(state, 5n);
  const frec = xaSbGetVal(nm, funs);
  const ghit = xaGtypRawSignature(nm, state);
  const fhit = xaSbGetVal(nm, ft2);
  const grhit0 = xaSbGetVal(nm, grtbl);
  const grw = xaGtypWidenedP(grhit0);
  const grhit = (al_truthy(grw) ? null : grhit0);
  const feff = xaGtypFnCapEff(nm, st0);
  if (((!(ghit === null)) && (!al_truthy(xaGtypRawsigUntypedP(ghit))))) {
    const rawps = head(ghit);
    const rawret = tail(ghit);
    const fntps = xaSbGetVal((" ?gfntp:" + nm), st0);
    const fneff = xaSbGetVal((" ?gfneff:" + nm), st0);
    const fr0 = xaGtypFreshFromList(fntps, null, tail(dyn));
    const alltp = xaSbGetVal(" ?all_tparams", st0);
    const fr = xaGtypFreshTmapLoop([rawps, rawret], alltp, head(fr0), tail(fr0), st0);
    const tmap1 = head(fr);
    const gid1 = tail(fr);
    const subst1 = xaVluNoteTmapNames(tmap1, head(xaGtypEffTpNoteRef(nm, xaGtypTmapNames(tmap1), tmap1, state, dyn)));
    const iptypes0 = xaGtypRawList(rawps, tmap1, st0, null);
    const iptypes = ((fneff === null) ? iptypes0 : xaGtypInstEffPtypes(iptypes0, fneff, null));
    const feff1 = ((fneff === null) ? feff : xaGtypEffSubstOne(feff, fneff, null, sym("erase"), null));
    if ((!(rawret === null))) {
      const iret0 = xaGtypRawEval(rawret, tmap1, st0, null);
      const iret = ((fneff === null) ? iret0 : xaGtypRwEffEval(iret0, fneff, null, sym("erase"), null));
      return cons(xaGtypMkFn(iptypes, iret, feff1), cons(subst1, gid1));
    } else if ((!(grhit === null))) {
      const ufr = xaGtypFreshUvsEval(grhit, tmap1, null, null, gid1);
      const iret = (
        (fneff === null)
          ? nth(0n, ufr)
          : xaGtypRwEffEval(nth(0n, ufr), fneff, null, sym("erase"), null)
      );
      return cons(xaGtypMkFn(iptypes, iret, feff1), cons(subst1, nth(2n, ufr)));
    } else if (al_truthy(grw)) {
      return cons(xaGtypMkFn(iptypes, null, feff1), cons(subst1, gid1));
    } else {
      const rbase = ((fhit === null) ? null : xaGtypNormBase(tail(fhit)));
      const iret = (al_truthy(xaTypStypesGenericP(rbase, st0)) ? null : rbase);
      return cons(xaGtypMkFn(iptypes, iret, feff1), cons(subst1, gid1));
    }
  } else if (((!(fhit === null)) && (!al_truthy(xaGtypFhitUntypedP(fhit))))) {
    const ptypes = xaGtypNormList(head(fhit), null);
    if ((!(grhit === null))) {
      const ufr = xaGtypFreshUvsEval(grhit, null, null, null, tail(dyn));
      return cons(xaGtypMkFn(ptypes, nth(0n, ufr), feff), cons(head(dyn), nth(2n, ufr)));
    } else if (al_truthy(grw)) {
      return cons(xaGtypMkFn(ptypes, null, feff), dyn);
    } else {
      const rbase = xaGtypNormBase(tail(fhit));
      const iret = (al_truthy(xaTypStypesGenericP(rbase, st0)) ? null : rbase);
      return cons(xaGtypMkFn(ptypes, iret, feff), dyn);
    }
  } else if ((!(frec === null))) {
    if (((!(grhit === null)) && (!(al_equal(grhit, "fn"))))) {
      const ptypes = xaGtypMkNils(nth(1n, frec), null);
      const ufr = xaGtypFreshUvsEval(grhit, null, null, null, tail(dyn));
      return cons(xaGtypMkFn(ptypes, nth(0n, ufr), feff), cons(head(dyn), nth(2n, ufr)));
    } else {
      return cons(xaGtypMkFn(xaGtypMkNils(nth(1n, frec), null), null, feff), dyn);
    }
  } else {
    const bi = xaBiName(nm);
    const binfo = xaBuiltinInfo(bi);
    if ((binfo === null)) {
      return cons(null, dyn);
    } else if ((al_truthy(al_vec_ref(state, 10n)) &&
      (al_vec_ref(state, 6n) === null) &&
      (al_equal(bi, "funcall") || al_equal(bi, "apply") || al_equal(bi, "spawn")))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": cannot use higher-order builtin " + (bi + " as a first-class value under --strict-types")))));
    } else if ((head(binfo) < 0n)) {
      return cons("fn", dyn);
    } else {
      const ar = head(binfo);
      const ps = xaGtypBiArgTypes(bi, ar, 0n, null);
      const rt = xaGtypBiRetType(bi, ar);
      const rc = xaOpRequiredCap(bi);
      const beff = (
        (!(xaFncapHoKind(bi) === null))
          ? null
          : ["eff", ((rc === null) ? 0n : xaCapOneMask(rc)), null]
      );
      return cons(xaGtypMkFn(ps, rt, beff), dyn);
    }
  }
}

/** Verifies that calling a function value with declared effect `feff` is permitted by the enclosing function's declared caps and effect vars. */
export function xaGtypChkCallEffAllowed(callee: unknown, feff: unknown, state: unknown): unknown {
  const curfn = al_vec_ref(state, 0n);
  const st0 = al_vec_ref(state, 3n);
  if (((feff === null) ||
    (st0 === null) ||
    al_equal(curfn, "<top>") ||
    al_truthy(al_vec_ref(state, 6n)))) {
    return true;
  } else {
    const globs = xaSbGetVal(" ?xfglobs", st0);
    const dhit = ((globs === null) ? null : xaSbGet((" ?xd " + stringDowncase(curfn)), globs));
    if ((dhit === null)) {
      return true;
    } else {
      const dmask = tail(dhit);
      if ((!(al_equal((dmask & 256n), 0n)))) {
        return true;
      } else {
        const efdecl = xaSbGetVal((" ?fneffdecl:" + curfn), st0);
        const allowed = ["eff", dmask, efdecl];
        if (al_truthy(xaGtypEffSubP(feff, allowed))) {
          return true;
        } else {
          throw new Error(("Capability error in " + (curfn + (": calling " + (callee + (" requires effect " + (xaGtypFmtEff(feff) + (" not declared on " + curfn))))))));
        }
      }
    }
  }
}

/**
 * Effect parameters of the function being checked. They are rigid inside its body, so a call through a callback
 * typed with one is charged that very variable instead of instantiating it from the call's own arguments (which
 * would let `(funcall (R2-h x) pure-router)` read `x`'s `!e` as `!pure`).
 */
export function xaGtypScopeEvars(state: unknown): unknown {
  const st0 = al_vec_ref(state, 3n);
  if ((st0 === null)) {
    return null;
  } else {
    return xaSbGetVal((" ?gfneff:" + al_vec_ref(state, 0n)), st0);
  }
}

/**
 * Checks a higher-order call (`funcall`, local fn variable, or direct expression call) against a callee type: exact
 * arity for every `("fn" ...)` term, argument types (fitting list/vector literals as direct calls do via
 * `xa-gtyp-lit-args`), effect bounds, and bidirectional checking of literal lambda arguments. An unknown or bare `fn`
 * callee checks nothing, so an argument owing a negative effect obligation is refused (`xa-gtyp-chk-any-args`), and a
 * `functionp`-refined type parameter whose instance owes one is not called at all (`xa-gtyp-tp-fn-neg-chk`).
 */
export function xaGtypCallFnType(callee: unknown, ftype: unknown, arg_vals: unknown, args_orig: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  const ft = xaGtypDeref(ftype, head(dyn));
  if (((ft === null) || al_equal(ft, "fn") || al_equal(ft, "__err__"))) {
    if ((al_truthy(al_vec_ref(state, 10n)) &&
      (!(al_equal(ft, "__err__"))) &&
      al_truthy(xaGtypAnyTypedPidP(arg_vals, head(dyn))))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": cannot pass typed (pid ...) argument to untyped callable " + (callee + " under --strict-types")))));
    } else {
      const _sl = xaGtypChkStrictLamArgs(args_orig, null, state, dyn);
      return cons(null, (al_equal(ft, "__err__") ? dyn : xaGtypChkAnyArgs(callee, arg_vals, state, dyn)));
    }
  } else if (al_equal(xaGtypTpRefKind(ft), "fn")) {
    if ((al_truthy(al_vec_ref(state, 10n)) && pairp(arg_vals))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": cannot call functionp-refined type parameter " + (callee + (" of type " + (xaGtypFmtEval(ft, head(dyn), null) + " with arguments under --strict-types")))))));
    } else {
      const _ng = xaGtypTpFnNegChk(callee, ft, state, head(dyn));
      const _sl = xaGtypChkStrictLamArgs(args_orig, null, state, dyn);
      return cons(
        (al_truthy(al_vec_ref(state, 10n)) ? xaGtypTpElem(ft, "#r") : null),
        xaGtypChkAnyArgs(callee, arg_vals, state, dyn)
      );
    }
  } else if ((pairp(ft) && al_equal(head(ft), "fn"))) {
    const fps = nth(1n, ft);
    const fret = nth(2n, ft);
    const feff = xaGtypFnEff(ft);
    const want = xaListLen(fps);
    const got = xaListLen(arg_vals);
    if ((!(al_equal(want, got)))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": call to " + (callee + (" expects " + (al_str(want) + ((al_equal(want, 1n) ? " argument, got " : " arguments, got ") + al_str(got)))))))));
    } else {
      const evs = xaGtypEvarsMinus(((feff === null) ? null : nth(2n, feff)), xaGtypScopeEvars(state), null);
      const hasEv = pairp(evs);
      const fps1 = (al_truthy(hasEv) ? xaGtypInstEffPtypes(fps, evs, null) : fps);
      const la = xaGtypLitArgs(args_orig, arg_vals, fps1, env, state, dyn, null);
      const dyn1 = xaGtypChkArgPairs(callee, head(la), fps1, state, tail(la));
      const _bs = xaGtypChkBotSinks(callee, head(la), fps1, state, dyn1);
      const _pe = xaGtypStrictPidChkErasure(callee, head(la), fps1, state, dyn1);
      const _sl = xaGtypChkStrictLamArgs(args_orig, fps1, state, dyn1);
      const dyn2 = xaGtypRefineLambdaArgs(callee, args_orig, arg_vals, fps1, env, state, dyn1);
      const emap = (
        al_truthy(hasEv)
          ? xaGtypBindEffWork(xaGtypPushEffPairs(fps, arg_vals, null, null), evs, head(dyn2), null, null)
          : null
      );
      const feff2 = ((emap === null) ? feff : xaGtypEffSubstOne(feff, evs, emap, sym("subst"), null));
      const _efok = xaGtypChkCallEffAllowed(callee, feff2, state);
      const fret2 = ((emap === null) ? fret : xaGtypRwEffEval(fret, evs, emap, sym("substt"), null));
      return cons(xaVluWidenCallRet(xaGtypResolveEval(fret2, head(dyn2), null), cons(fret2, fps1)), dyn2);
    }
  } else if ((pairp(ft) && al_equal(head(ft), "uv"))) {
    const _sl = xaGtypChkStrictLamArgs(args_orig, null, state, dyn);
    const gid = tail(dyn);
    const ruv = ["uv", gid];
    const dyn1 = cons(head(dyn), (gid + 1n));
    const ur = xaGtypUnifyOne(ft, ["fn", arg_vals, ruv], dyn1);
    if (al_truthy(head(ur))) {
      return cons(xaGtypResolveEval(ruv, head(tail(ur)), null), tail(ur));
    } else {
      return cons(null, dyn1);
    }
  } else {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": cannot call non-function " + (callee + (" of type " + xaGtypFmtEval(ft, head(dyn), null)))))));
  }
}

/** Counts occurrences of an unbound unification variable `uid` across a worklist of type terms. */
export function xaGtypCountUv(uid: unknown, stk: unknown, subst: unknown, cnt: unknown): unknown {
  if ((stk === null)) {
    return cnt;
  } else {
    const t0 = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    if ((pairp(t0) && al_equal(head(t0), "uv"))) {
      return xaGtypCountUv(uid, rem, subst, (al_equal(nth(1n, t0), uid) ? (cnt + 1n) : cnt));
    } else if ((pairp(t0) && (al_equal(head(t0), "g") || al_equal(head(t0), "m")))) {
      const s1 = xaRevPrepend(nth(2n, t0), rem);
      const lits = xaNthSafe(3n, t0);
      const s2 = (pairp(lits) ? xaRevPrepend(lits, s1) : s1);
      return xaGtypCountUv(uid, s2, subst, cnt);
    } else if ((pairp(t0) && al_equal(head(t0), "h"))) {
      const lits = xaNthSafe(2n, t0);
      return xaGtypCountUv(uid, (pairp(lits) ? xaRevPrepend(lits, rem) : rem), subst, cnt);
    } else if ((pairp(t0) && al_equal(head(t0), "values"))) {
      return xaGtypCountUv(uid, xaRevPrepend(nth(1n, t0), rem), subst, cnt);
    } else if (al_truthy(xaGtypOrP(t0))) {
      return xaGtypCountUv(uid, xaRevPrepend(nth(1n, t0), rem), subst, cnt);
    } else if ((pairp(t0) && al_equal(head(t0), "?"))) {
      return xaGtypCountUv(uid, cons(nth(1n, t0), rem), subst, cnt);
    } else if ((pairp(t0) && al_equal(head(t0), "u"))) {
      return xaGtypCountUv(uid, cons(nth(1n, t0), cons(nth(2n, t0), rem)), subst, cnt);
    } else if ((pairp(t0) && al_equal(head(t0), "fn"))) {
      return xaGtypCountUv(uid, cons(nth(2n, t0), xaRevPrepend(nth(1n, t0), rem)), subst, cnt);
    } else if (al_truthy(xaGtypVnP(t0))) {
      return xaGtypCountUv(uid, cons(nth(2n, t0), cons(nth(3n, t0), rem)), subst, cnt);
    } else if (al_truthy(xaVlinP(t0))) {
      return xaGtypCountUv(uid, xaVluPushVars(nth(2n, t0), rem), subst, cnt);
    } else {
      return xaGtypCountUv(uid, rem, subst, cnt);
    }
  }
}

/** Widens unconstrained, disconnected lambda-parameter UVs (count == 1) to `nil` (`any`) for gradual interop. */
export function xaGtypCleanOrphanUvs(puvs: unknown, rparams: unknown, allterms: unknown, subst: unknown, acc: unknown): unknown {
  if (((puvs === null) || (rparams === null))) {
    return reverse(acc);
  } else {
    const ou = head(puvs);
    const rp = head(rparams);
    if ((pairp(ou) &&
      al_equal(head(ou), "uv") &&
      pairp(rp) &&
      al_equal(head(rp), "uv") &&
      al_equal(nth(1n, ou), nth(1n, rp)) &&
      al_equal(xaGtypCountUv(nth(1n, ou), allterms, subst, 0n), 1n))) {
      return xaGtypCleanOrphanUvs(tail(puvs), tail(rparams), allterms, subst, cons(null, acc));
    } else {
      return xaGtypCleanOrphanUvs(tail(puvs), tail(rparams), allterms, subst, cons(rp, acc));
    }
  }
}

/** Checks whether a `(lambda ...)` expression has any unannotated parameter, returning the first such name or `nil`. */
export function xaGtypFirstUntypedParam(rawps: unknown): unknown {
  if ((rawps === null)) {
    return null;
  } else if (al_truthy(xaRestMarkerP(head(rawps)))) {
    return xaGtypFirstUntypedParam(tail(rawps));
  } else if (symbolp(head(rawps))) {
    return al_str(head(rawps));
  } else {
    return xaGtypFirstUntypedParam(tail(rawps));
  }
}

/** Finds the first unannotated parameter in `rawps` whose corresponding expected type in `fps` is `any` or an unbound UV. */
export function xaGtypFirstUnconcreteParam(rawps: unknown, fps: unknown, subst: unknown): unknown {
  if ((rawps === null)) {
    return null;
  } else if (symbolp(head(rawps))) {
    const ft = (pairp(fps) ? xaGtypDeref(head(fps), subst) : null);
    if (((ft === null) || (pairp(ft) && al_equal(head(ft), "uv")))) {
      return al_str(head(rawps));
    } else {
      return xaGtypFirstUnconcreteParam(tail(rawps), (pairp(fps) ? tail(fps) : null), subst);
    }
  } else {
    return xaGtypFirstUnconcreteParam(tail(rawps), (pairp(fps) ? tail(fps) : null), subst);
  }
}

/** Dereferences `t0` and strips one or more enclosing `("?" ...)` optional wrappers for bidirectional checking. */
export function xaGtypUnwrapOpt(t0: unknown, subst: unknown): unknown {
  const d = xaGtypDeref(t0, subst);
  if ((pairp(d) && al_equal(head(d), "?"))) {
    return xaGtypUnwrapOpt(nth(1n, d), subst);
  } else {
    return d;
  }
}

/**
 * Enforces under `--strict-types` that any inline `(lambda ...)` call argument without concrete `(fn (E ...) R)`
 * expected parameter types cannot omit explicit parameter type annotations.
 */
export function xaGtypChkStrictLamArgs(args_orig: unknown, exps: unknown, state: unknown, dyn: unknown): unknown {
  if (((al_vec_ref(state, 10n) === null) || (args_orig === null))) {
    return true;
  } else {
    const ao = head(args_orig);
    const et = (pairp(exps) ? xaGtypUnwrapOpt(head(exps), head(dyn)) : null);
    const rexp = (pairp(exps) ? tail(exps) : null);
    if ((pairp(ao) && symbolp(head(ao)) && al_equal(al_str(head(ao)), "lambda") && pairp(tail(ao)))) {
      const rawps = nth(1n, ao);
      const bad = (
        (pairp(et) && al_equal(head(et), "fn") && al_equal(xaListLen(rawps), xaListLen(nth(1n, et))))
          ? xaGtypFirstUnconcreteParam(rawps, nth(1n, et), head(dyn))
          : xaGtypFirstUntypedParam(rawps)
      );
      if ((!(bad === null))) {
        throw new Error(("Strict type error in " + (al_vec_ref(state, 0n) + (": untyped lambda parameter " + bad))));
      } else {
        return xaGtypChkStrictLamArgs(tail(args_orig), rexp, state, dyn);
      }
    } else {
      return xaGtypChkStrictLamArgs(tail(args_orig), rexp, state, dyn);
    }
  }
}

/**
 * Unconditionally re-checks literal `(lambda ...)` call arguments against resolved expected parameter and return types
 * (supporting optional typed lambda params and `-> RetType`); also re-checks branch expressions with tail lambdas.
 */
export function xaGtypRefineLambdaArgs(hn: unknown, args_orig: unknown, arg_vals: unknown, exps: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  if (((args_orig === null) || (arg_vals === null) || (exps === null))) {
    return dyn;
  } else {
    const ao = head(args_orig);
    const et = (pairp(ao) ? xaGtypUnwrapOpt(head(exps), head(dyn)) : null);
    if ((pairp(et) &&
      al_equal(head(et), "fn") &&
      pairp(ao) &&
      symbolp(head(ao)) &&
      al_equal(al_str(head(ao)), "lambda") &&
      pairp(tail(ao)) &&
      pairp(tail(tail(ao))) &&
      al_equal(xaListLen(nth(1n, ao)), xaListLen(nth(1n, et))))) {
      const lh = xaParseLambdaHdr(tail(ao));
      const rawps = nth(0n, lh);
      const hasret = nth(2n, lh);
      const rawret = nth(3n, lh);
      const lbody = nth(4n, lh);
      const fps = xaGtypResolveList(nth(1n, et), head(dyn), null);
      const fret = xaGtypDeref(nth(2n, et), head(dyn));
      const br = xaGtypBindLamExpected(rawps, fps, env, state, dyn);
      const nenv = head(br);
      const dyn0 = tail(br);
      if (al_truthy(hasret)) {
        const _rv = xaGtypValidateBodyType(rawret, state);
        const declret = xaGtypRawEval(rawret, al_vec_ref(state, 7n), al_vec_ref(state, 3n), null);
        const dyn1 = xaGtypChkLoop(xaGtypChkPushSeq(lbody, nenv, declret, null), state, dyn0);
        if ((fret === null)) {
          return xaGtypRefineLambdaArgs(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn1);
        } else {
          const dyn1b = (
            (al_truthy(al_vec_ref(state, 10n)) &&
              al_truthy(xaGtypTypeHasBarePidP(fret, head(dyn1))) &&
              al_truthy(xaGtypTypeHasTypedPidP(declret, head(dyn1))))
              ? (() => {
                const rb = xaGtypStrictPidRebindLoop([cons(declret, nth(2n, et))], dyn1, 0n, null);
                if (al_truthy(head(rb))) {
                  return tail(rb);
                } else {
                  return dyn1;
                }
              })()
              : dyn1
          );
          const fretb = xaGtypDeref(nth(2n, et), head(dyn1b));
          const ur = xaGtypCompatOne(declret, fretb, dyn1b);
          if ((al_truthy(head(ur)) &&
            ((al_vec_ref(state, 10n) === null) ||
              (xaGtypStrictPidBareErasureLoop([cons(declret, fretb)], tail(ur), 0n) === null)))) {
            return xaGtypRefineLambdaArgs(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, tail(ur));
          } else {
            throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" expected return " + (xaGtypFmtEval(fretb, head(dyn1b), null) + (", got " + xaGtypFmtEval(declret, head(dyn1b), null)))))))));
          }
        }
      } else if (((!(fret === null)) && (!(pairp(fret) && al_equal(head(fret), "uv"))))) {
        if ((al_truthy(al_vec_ref(state, 10n)) && al_truthy(xaGtypTypeHasBarePidP(fret, head(dyn0))))) {
          const er = xaGtypEval(xaMacMkProgn(lbody), nenv, null, state, dyn0);
          const tr = head(er);
          const dyn1 = tail(er);
          if (((!(tr === null)) &&
            (!(al_equal(tr, "__err__"))) &&
            al_truthy(xaGtypTypeHasTypedPidP(tr, head(dyn1))))) {
            const rb = xaGtypStrictPidRebindLoop([cons(tr, nth(2n, et))], dyn1, 0n, null);
            if (al_truthy(head(rb))) {
              const dyn2 = tail(rb);
              const nfret = xaGtypDeref(nth(2n, et), head(dyn2));
              const dyn3 = xaGtypChkLoop(xaGtypChkPushSeq(lbody, nenv, nfret, null), state, dyn2);
              return xaGtypRefineLambdaArgs(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn3);
            } else if (al_truthy(xaGtypStrictPidBareErasureLoop([cons(tr, fret)], dyn1, 0n))) {
              throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" expected return " + (xaGtypFmtEval(fret, head(dyn1), null) + (", got " + xaGtypFmtEval(tr, head(dyn1), null)))))))));
            } else {
              const dyn2 = xaGtypChkLoop(xaGtypChkPushSeq(lbody, nenv, fret, null), state, dyn1);
              return xaGtypRefineLambdaArgs(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn2);
            }
          } else {
            const dyn2 = xaGtypChkLoop(xaGtypChkPushSeq(lbody, nenv, fret, null), state, dyn1);
            return xaGtypRefineLambdaArgs(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn2);
          }
        } else {
          const dyn1 = xaGtypChkLoop(xaGtypChkPushSeq(lbody, nenv, fret, null), state, dyn0);
          return xaGtypRefineLambdaArgs(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn1);
        }
      } else {
        const er = xaGtypEval(xaMacMkProgn(lbody), nenv, null, state, dyn0);
        const tr = head(er);
        const dyn1 = tail(er);
        if (((tr === null) || al_equal(tr, "__err__") || (fret === null))) {
          return xaGtypRefineLambdaArgs(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, (
            ((tr === null) && (!(fret === null)))
              ? cons(xaGtypAbsorbUnkDeep(fret, head(dyn1)), tail(dyn1))
              : dyn1
          ));
        } else {
          const ur = xaGtypCompatOne(tr, fret, dyn1);
          if (al_truthy(head(ur))) {
            return xaGtypRefineLambdaArgs(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, tail(ur));
          } else {
            throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" expected return " + (xaGtypFmtEval(fret, head(dyn1), null) + (", got " + xaGtypFmtEval(tr, head(dyn1), null)))))))));
          }
        }
      }
    } else if ((pairp(et) &&
      al_equal(head(et), "fn") &&
      pairp(ao) &&
      al_truthy(xaGtypTailLambdaP([ao])) &&
      al_truthy(xaGtypFnHasConcreteP(et, head(dyn))))) {
      const dyn1 = xaGtypChkLoop([[ao, env, xaGtypResolveEval(et, head(dyn), null)]], state, dyn);
      return xaGtypRefineLambdaArgs(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn1);
    } else {
      return xaGtypRefineLambdaArgs(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn);
    }
  }
}

/**
 * Rejects a parallel worker (a `pmap`/`pmap-vec`/`pfold` callable, a `par-let` thunk or a `future` body) whose type
 * `wt` carries a definite effect other than `!pure`. Workers run on other threads with no capability at all, so an
 * effect a worker body performs, such as the instantiated `!io` of `(dispatch r x)` on an `(Router !io)`, is an
 * error rather than a charge on the enclosing function. An unknown effect is left to the capability pass.
 */
export function xaGtypChkWorkerPure(hn: unknown, wt: unknown, state: unknown, dyn: unknown): unknown {
  const ft = xaGtypDeref(wt, head(dyn));
  if ((pairp(ft) && al_equal(head(ft), "fn"))) {
    return xaGtypChkWorkerEff(hn, xaGtypFnEff(ft), state);
  } else if (al_truthy(xaGtypOrP(ft))) {
    return xaGtypChkWorkersPure(hn, nth(1n, ft), state, dyn);
  } else {
    return true;
  }
}

/** `xa-gtyp-chk-worker-pure` for a worker whose static effect `ef` is already known (`nil` when unknown). */
export function xaGtypChkWorkerEff(hn: unknown, ef: unknown, state: unknown): unknown {
  if ((pairp(ef) &&
    al_equal(head(ef), "eff") &&
    ((!(al_equal(nth(1n, ef), 0n))) || (!(nth(2n, ef) === null))))) {
    throw new Error(("Capability error in " + (al_vec_ref(state, 0n) + (": parallel worker of " + (hn + (" must be pure, got effect " + xaGtypFmtEff(ef)))))));
  } else {
    return true;
  }
}

/** Applies `xa-gtyp-chk-worker-pure` to every worker type in `wts`. */
export function xaGtypChkWorkersPure(hn: unknown, wts: unknown, state: unknown, dyn: unknown): unknown {
  if ((wts === null)) {
    return true;
  } else {
    const _w = xaGtypChkWorkerPure(hn, head(wts), state, dyn);
    return xaGtypChkWorkersPure(hn, tail(wts), state, dyn);
  }
}

/**
 * `(list T)` when `(apply vec lst)` spreads a list `lst` of element type `T` into the unshadowed `vec` builtin, else
 * nil. The vector holds exactly the list's elements, so it is typed `(vec T)` rather than `any`, which a binding
 * such as `((entries (vec (Route v w !e))) (apply vec routes))` could not accept for its definite effect claim.
 */
export function xaGtypApplyVecElem(args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, subst: unknown): unknown {
  if ((pairp(args_orig) &&
    symbolp(head(args_orig)) &&
    al_equal(xaBiName(al_str(head(args_orig))), "vec") &&
    al_truthy(xaGtypBuiltinHeadP(al_str(head(args_orig)), env, state)))) {
    const lt = xaGtypDeref(nth(1n, arg_vals), subst);
    if ((pairp(lt) &&
      al_equal(head(lt), "g") &&
      al_equal(nth(1n, lt), "list") &&
      al_equal(xaListLen(nth(2n, lt)), 1n))) {
      return [xaGtypResolveEval(head(nth(2n, lt)), subst, null)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Result type of `(get m k)`: `any`, as for every map lookup, except that a value type `vt` making a definite effect
 * claim (`xa-gtyp-eff-claim-p`), owing one (`xa-gtyp-eff-claim-neg-p`), or under `--strict-types` carrying a typed
 * `(pid M)`, nominal newtype, function type, or rigid type parameter (`xa-gtyp-strict-keep-val-p`) is kept.
 */
export function xaGtypGetClaimVal(vt: unknown, subst: unknown): unknown {
  const r = xaGtypResolveEval(vt, subst, null);
  if (((!(r === null)) &&
    (al_truthy(xaGtypEffClaimP([r], subst, 0n)) ||
      al_truthy(xaGtypEffClaimNegP(r, subst)) ||
      al_truthy(xaGtypStrictKeepValP(r, subst))))) {
    return r;
  } else {
    return null;
  }
}

/**
 * At a direct call of `hn`, a verified pure higher-order function (`" ?xsafe <hn>"` from the capability pass: its
 * dynamic calls of the parameters at those indices need no `!dyn`), refuses an argument there whose function type
 * trusts a parameter making a definite effect claim (`xa-gtyp-eff-claim-p`), such as `(r (Router !pure))` or an
 * unannotated lambda parameter inferred as one: `hn` calls it with values of unchecked type, so an `!io` router
 * could run inside that "pure" function uncharged.
 */
export function xaGtypChkPureHoArgs(hn: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  const st0 = al_vec_ref(state, 3n);
  const globs = ((st0 === null) ? null : xaSbGetVal(" ?xfglobs", st0));
  const pidxs = ((globs === null) ? null : xaSbGetVal((" ?xsafe " + stringDowncase(hn)), globs));
  if ((pidxs === null)) {
    return true;
  } else {
    return xaGtypChkPureHoIdxs(hn, pidxs, arg_vals, state, dyn);
  }
}

/** Worker of `xa-gtyp-chk-pure-ho-args` over the dynamically called parameter indices `pidxs`. */
export function xaGtypChkPureHoIdxs(hn: unknown, pidxs: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  if ((pidxs === null)) {
    return true;
  } else {
    const at = xaGtypDeref(xaNthSafe(head(pidxs), arg_vals), head(dyn));
    if ((pairp(at) &&
      al_equal(head(at), "fn") &&
      al_truthy(xaGtypEffClaimP(nth(1n, at), head(dyn), 0n)))) {
      throw new Error(("Capability error in " + (hn + (": dynamic closure call requires !dyn when module has escaping effectful closures (argument " + (al_str((head(pidxs) + 1n)) + (" passed in " + (al_vec_ref(state, 0n) + (" has type " + (xaGtypFmtEval(at, head(dyn), null) + ", whose parameter types make effect claims the dynamic call cannot check)")))))))));
    } else {
      return xaGtypChkPureHoIdxs(hn, tail(pidxs), arg_vals, state, dyn);
    }
  }
}

/**
 * Checks the arguments `avs` (source forms `aos`) of `(apply f a1 ... an xs)`, or of `(spawn f xs)`, against `f`'s
 * parameter types `ps` as a direct call would (`xa-gtyp-chk-apply-each-claim`): builtin `hn` hands them over
 * unchecked (`apply` types its result from `ps` themselves), so a positional argument meets the parameter it fills, and
 * every element the spread list `xs` may hold meets each parameter it may fill (`xa-gtyp-chk-apply-rest-claims`).
 * Returns the updated `dyn`.
 */
export function xaGtypChkApplyClaims(hn: unknown, avs: unknown, aos: unknown, ps: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  if (((avs === null) || (ps === null))) {
    return dyn;
  } else if ((tail(avs) === null)) {
    return xaGtypChkApplyRestClaims(hn, xaGtypDeref(head(avs), head(dyn)), (pairp(aos) ? head(aos) : null), ps, env, state, dyn);
  } else {
    return xaGtypChkApplyClaims(hn, tail(avs), (pairp(aos) ? tail(aos) : null), tail(ps), env, state, xaGtypChkClaimArg(hn, head(avs), head(ps), state, dyn));
  }
}

/**
 * Checks one argument type `ta` (nil when unknown) that builtin `hn` passes to the parameter type `tk` it fills
 * (`xa-gtyp-chk-apply-each-claim`).
 */
export function xaGtypChkClaimArg(hn: unknown, ta: unknown, tk: unknown, state: unknown, dyn: unknown): unknown {
  return xaGtypChkApplyEachClaim(hn, [ta], tk, state, dyn);
}

/**
 * `xa-gtyp-chk-apply-claims` for the spread list of type `lt` and source form `lo` against the parameters `ps` it
 * fills: `nil` fills nothing, a literal `(list e1 ... en)` fills them in order (each element typed on its own), a
 * `(pair A B)` fills one with `A` and the rest from `B`, a `(list E)` fills each with `E`, a heterogeneous list of
 * recorded element types may put any of them anywhere, an element-less one owing obligations (slot 3) may put any of
 * them or an unknown value anywhere, a union or `(? L)` may be any of its lists, and any other list holds elements of
 * unknown type (a refined type parameter owing an obligation is refused there, `xa-gtyp-vecref-neg-chk`).
 */
export function xaGtypChkApplyRestClaims(hn: unknown, lt: unknown, lo: unknown, ps: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  if (((ps === null) || al_equal(lt, "nil") || al_equal(xaGtypTpRefKind(lt), "nil"))) {
    return dyn;
  } else if (al_truthy(xaGtypOrP(lt))) {
    return xaGtypChkApplyRestOr(hn, nth(1n, lt), ps, env, state, dyn);
  } else if ((pairp(lt) && al_equal(head(lt), "?"))) {
    return xaGtypChkApplyRestClaims(hn, xaGtypDeref(nth(1n, lt), head(dyn)), null, ps, env, state, dyn);
  } else if ((pairp(lo) &&
    symbolp(head(lo)) &&
    al_equal(xaBiName(al_str(head(lo))), "list") &&
    al_truthy(xaGtypBuiltinHeadP(al_str(head(lo)), env, state)) &&
    al_truthy(xaProperListP(lo)))) {
    return xaGtypChkApplyLitClaims(hn, tail(lo), ps, env, state, dyn);
  } else if ((pairp(lt) && al_equal(head(lt), "tp"))) {
    const _n = (
      al_truthy(al_vec_ref(state, 10n))
        ? true
        : xaGtypVecrefNegChk(hn, lt, null, state, cons(null, dyn))
    );
    return xaGtypChkApplySameClaims(hn, [(al_truthy(al_vec_ref(state, 10n)) ? xaGtypTpElem(lt, "#e") : null)], ps, state, dyn);
  } else if ((pairp(lt) &&
    al_equal(head(lt), "g") &&
    al_equal(nth(1n, lt), "pair") &&
    al_equal(xaListLen(nth(2n, lt)), 2n))) {
    const dyn1 = xaGtypChkClaimArg(hn, nth(0n, nth(2n, lt)), head(ps), state, dyn);
    return xaGtypChkApplyRestClaims(hn, xaGtypDeref(nth(1n, nth(2n, lt)), head(dyn1)), null, tail(ps), env, state, dyn1);
  } else if ((pairp(lt) &&
    al_equal(head(lt), "g") &&
    al_equal(nth(1n, lt), "list") &&
    al_equal(xaListLen(nth(2n, lt)), 1n))) {
    return xaGtypChkApplySameClaims(hn, [head(nth(2n, lt))], ps, state, dyn);
  } else if ((pairp(lt) &&
    al_equal(head(lt), "h") &&
    al_equal(nth(1n, lt), "list") &&
    pairp(xaNthSafe(2n, lt)))) {
    return xaGtypChkApplySameClaims(hn, nth(2n, lt), ps, state, dyn);
  } else if ((pairp(lt) && al_equal(head(lt), "h") && pairp(xaGtypHetObl(lt)))) {
    return xaGtypChkApplySameClaims(hn, cons(null, xaGtypHetObl(lt)), ps, state, dyn);
  } else {
    return xaGtypChkApplySameClaims(hn, [null], ps, state, dyn);
  }
}

/** `xa-gtyp-chk-apply-rest-claims` for each member type of a spread list union `ms`, any of which `hn` may spread. */
export function xaGtypChkApplyRestOr(hn: unknown, ms: unknown, ps: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  if ((ms === null)) {
    return dyn;
  } else {
    return xaGtypChkApplyRestOr(hn, tail(ms), ps, env, state, xaGtypChkApplyRestClaims(hn, xaGtypDeref(head(ms), head(dyn)), null, ps, env, state, dyn));
  }
}

/** Types each element form of a literal spread list in `env` and checks it against the parameter it fills. */
export function xaGtypChkApplyLitClaims(hn: unknown, es: unknown, ps: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  if (((es === null) || (ps === null))) {
    return dyn;
  } else {
    const er = xaGtypEval(head(es), env, null, state, dyn);
    return xaGtypChkApplyLitClaims(hn, tail(es), tail(ps), env, state, xaGtypChkClaimArg(hn, head(er), head(ps), state, tail(er)));
  }
}

/** Checks every possible spread-list element type in `ets` (nil when unknown) against every parameter in `ps`. */
export function xaGtypChkApplySameClaims(hn: unknown, ets: unknown, ps: unknown, state: unknown, dyn: unknown): unknown {
  if ((ps === null)) {
    return dyn;
  } else {
    return xaGtypChkApplySameClaims(hn, ets, tail(ps), state, xaGtypChkApplyEachClaim(hn, ets, head(ps), state, dyn));
  }
}

/**
 * Checks the possible types `ets` (nil when unknown) of the value builtin `hn` passes to a parameter of type `tk`, as
 * a direct call checks its argument. A parameter making a definite effect claim (`xa-gtyp-eff-claim-p`), or under
 * `--strict-types` carrying a typed `(pid M)` protocol (`xa-gtyp-type-has-typed-pid-p`, including through generic
 * struct/ADT fields) or a `fn` type (`xa-gtyp-type-has-fn-p`), is unified with each of them and raises the direct
 * call's type error on a mismatch, and so is every one of them that owes a negative effect obligation
 * (`xa-gtyp-eff-claim-neg-p`). Any other value is unified with the parameter in turn (`xa-gtyp-apply-soft-loop`),
 * so its open variables, such as the `A` of `(def (id A) ((x A)) -> A x)`, are bound to the types they receive:
 * `(apply id (list r))` then types as `r` does, never as an open variable a later use could claim as `(Router !pure)`.
 */
export function xaGtypChkApplyEachClaim(hn: unknown, ets: unknown, tk: unknown, state: unknown, dyn: unknown): unknown {
  const _bs = xaGtypChkApplySinks(hn, ets, tk, state, dyn);
  const sp = al_vec_ref(state, 10n);
  if ((al_truthy(xaGtypEffClaimP([tk], head(dyn), 0n)) ||
    al_truthy(xaGtypTypeHasNtP(tk, al_vec_ref(state, 3n), head(dyn))) ||
    (al_truthy(sp) &&
      (al_truthy(xaGtypTypeHasTypedPidP(tk, head(dyn))) || al_truthy(xaGtypTypeHasFnP(tk, head(dyn))))))) {
    return xaGtypChkApplyHardLoop(hn, ets, tk, state, dyn);
  } else {
    const neg = xaGtypApplyNegEts(ets, head(dyn), true, null);
    const dyn1 = ((neg === null) ? dyn : xaGtypChkApplyHardLoop(hn, neg, tk, state, dyn));
    const rest = ((neg === null) ? ets : xaGtypApplyNegEts(ets, head(dyn), null, null));
    return xaGtypApplySoftLoop(rest, tk, dyn1, dyn1, sp);
  }
}

/** The members of `ets` that owe a negative effect obligation (`want` t) or that owe none (`want` nil), in order. */
export function xaGtypApplyNegEts(ets: unknown, subst: unknown, want: unknown, acc: unknown): unknown {
  if ((ets === null)) {
    return reverse(acc);
  } else {
    return xaGtypApplyNegEts(tail(ets), subst, want, (
      al_eq(al_bool((!(al_truthy(xaGtypEffClaimNegP(head(ets), subst))))), al_bool((!al_truthy(want))))
        ? cons(head(ets), acc)
        : acc
    ));
  }
}

/**
 * Rejects a value of `ets` that builtin `hn` would pass into a bottom slot of the parameter type `tk`
 * (`xa-gtyp-chk-bot-sinks`); returns nil when none does.
 */
export function xaGtypChkApplySinks(hn: unknown, ets: unknown, tk: unknown, state: unknown, dyn: unknown): unknown {
  if ((ets === null)) {
    return null;
  } else {
    const _bs = xaGtypChkBotSinks(hn, [head(ets)], [tk], state, dyn);
    return xaGtypChkApplySinks(hn, tail(ets), tk, state, dyn);
  }
}

/** Worker of `xa-gtyp-chk-apply-each-claim` for a claiming, newtype, strict typed-pid, or strict function parameter `tk`. */
export function xaGtypChkApplyHardLoop(hn: unknown, ets: unknown, tk: unknown, state: unknown, dyn: unknown): unknown {
  if ((ets === null)) {
    return dyn;
  } else {
    const ta = head(ets);
    if (((ta === null) &&
      al_truthy(al_vec_ref(state, 10n)) &&
      (al_truthy(xaGtypTypeHasTypedPidP(tk, head(dyn))) ||
        al_truthy(xaGtypTypeHasFnP(tk, head(dyn))) ||
        al_truthy(xaGtypTypeHasNtP(tk, al_vec_ref(state, 3n), head(dyn)))))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (hn + (" expected " + (xaGtypFmtEval(tk, head(dyn), null) + ", got any")))))));
    } else {
      return xaGtypChkApplyHardLoop(hn, tail(ets), tk, state, xaGtypChkArgPairs(hn, [ta], [tk], state, dyn));
    }
  }
}

/**
 * Worker of `xa-gtyp-chk-apply-each-claim` for a non-claiming parameter type `tk`: unifies it with each of `ets` in
 * turn. Under `--strict-types`, an unknown (`nil`) or mismatching argument drops bindings made since `dyn0` and binds
 * open variables of `tk` to fresh unforgeable opaque rigid types (`xa-gtyp-absorb-opaque-deep`) so `apply` never erases
 * a generic or heterogeneous argument's protocol to `any`; in gradual mode, open variables absorb gradual `any`.
 */
export function xaGtypApplySoftLoop(ets: unknown, tk: unknown, dyn0: unknown, dyn: unknown, strictP: unknown): unknown {
  if ((ets === null)) {
    return dyn;
  } else if ((al_truthy(strictP) && (head(ets) === null))) {
    return xaGtypAbsorbOpaqueDeep(tk, cons(head(dyn0), tail(dyn)));
  } else {
    const ur = xaGtypCompatOne(head(ets), tk, dyn);
    if (al_truthy(head(ur))) {
      return xaGtypApplySoftLoop(tail(ets), tk, dyn0, tail(ur), strictP);
    } else if (al_truthy(strictP)) {
      return xaGtypAbsorbOpaqueDeep(tk, cons(head(dyn0), tail(dyn)));
    } else {
      return cons(xaGtypAbsorbUnkDeep(tk, head(dyn0)), tail(dyn));
    }
  }
}

