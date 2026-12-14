// [Alien pure view (ts) | 73 fns, 0 structs | 0 effectful]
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}

/**
 * Higher-order builtin typing (`xa-gtyp-eval-ho-bi-core`) after `apply` through an unknown or bare `fn` callee checks
 * its arguments as `any` parameters would (`xa-gtyp-chk-apply-unk-callee`); returns `nil` if unhandled.
 */
export function xaGtypEvalHoBi(hn: unknown, argc: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  return xaGtypEvalHoBiCore(hn, argc, args_orig, arg_vals, env, state, xaGtypChkApplyUnkCallee(hn, arg_vals, args_orig, env, state, dyn));
}

/** Checks that every callable member of `ft` (a single `fn` or a union of functions) has an effect allowed in `state`. */
// local
function xaGtypChkFnEffList(hn: unknown, ms: unknown, state: unknown, subst: unknown): unknown {
  if ((ms === null)) {
    return true;
  } else {
    const _ok = xaGtypChkFnEffVal(hn, head(ms), state, subst);
    return xaGtypChkFnEffList(hn, tail(ms), state, subst);
  }
}

/** Checks that `ft` (a function type or closed union containing function types) only uses effects allowed in `state`. */
// local
function xaGtypChkFnEffVal(hn: unknown, ft: unknown, state: unknown, subst: unknown): unknown {
  const d = xaGtypDeref(ft, subst);
  if ((pairp(d) && al_equal(head(d), "fn"))) {
    return xaGtypChkCallEffAllowed(hn, xaGtypFnEff(d), state);
  } else if (al_truthy(xaGtypOrP(d))) {
    return xaGtypChkFnEffList(hn, nth(1n, d), state, subst);
  } else {
    return true;
  }
}

/**
 * Type-checks `(map-fold fn init m)`: unifies `m`'s key/value types into `fn`'s `(acc k v)` parameters,
 * enforces callback effect bounds and `--strict-types` pid/record soundness, checks the second fold step with
 * `fn`'s return type, and joins `init` with it via `xa-gtyp-strict-fold-acc-join`.
 */
// local
function xaGtypApplyMapFold(hn: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  const gid = tail(dyn);
  const uk = ["uv", gid];
  const uv = ["uv", (gid + 1n)];
  const uacc = ["uv", (gid + 2n)];
  const uret = ["uv", (gid + 3n)];
  const fexp = ["fn", [uacc, uk, uv], uret];
  const dyn0 = cons(head(dyn), (gid + 4n));
  const tm = xaGtypVnUnindex(xaGtypDeref(nth(2n, arg_vals), head(dyn0)));
  const isGmap = (
    pairp(tm) &&
    ((al_equal(head(tm), "g") || al_equal(head(tm), "m")) && al_equal(nth(1n, tm), "map"))
  );
  const isRec = xaGtrecTermP(tm);
  const isUnkM = (al_bool((tm === null)) || (al_equal(tm, "map") || (pairp(tm) && al_equal(head(tm), "uv"))));
  const dyn1 = (al_truthy(isRec) ? (() => {
    const fv = xaGtrecFlat(tm, head(dyn0));
    const rr = xaGtypRecValType(tm, dyn0, al_vec_ref(state, 10n));
    const rv = head(rr);
    const rdyn = tail(rr);
    if (((al_eq(rv, sym("open")) || al_eq(rv, sym("het"))) &&
      al_truthy(xaGtrecNegClaimP(xaGtrecFFields(fv), head(rdyn))))) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + ": map-fold cannot widen a record whose fields make a negative effect claim to any")));
    } else if (al_eq(rv, sym("open"))) {
      if (al_truthy(al_vec_ref(state, 10n))) {
        throw new Error(("Type error in " + (al_vec_ref(state, 0n) + ": map-fold on an open record leaves extra keys untyped under --strict-types")));
      } else {
        return cons(xaGtypAbsorbUnkDeep(uv, xaAvlPut(xaGtypUvKey(gid), "sym", head(rdyn))), tail(rdyn));
      }
    } else if (al_eq(rv, sym("empty"))) {
      return cons(xaAvlPut(xaGtypUvKey(gid), "sym", head(rdyn)), tail(rdyn));
    } else if (al_eq(rv, sym("het"))) {
      return cons(xaGtypAbsorbUnkDeep(uv, xaAvlPut(xaGtypUvKey(gid), "sym", head(rdyn))), tail(rdyn));
    } else {
      return cons(
        xaAvlPut(xaGtypUvKey((gid + 1n)), rv, xaAvlPut(xaGtypUvKey(gid), "sym", head(rdyn))),
        tail(rdyn)
      );
    }
  })() : (al_truthy(isUnkM) ? cons(xaGtypAbsorbUnkDeep(uv, xaGtypAbsorbUnkDeep(uk, head(dyn0))), tail(dyn0)) : ((al_truthy(isGmap) || al_equal(tm, "__err__")) ? dyn0 : (() => { throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to map-fold expected map, got " + xaGtypFmtEval(tm, head(dyn0), null))))); })())));
  const mexp = (al_truthy(isGmap) ? ["g", "map", [uk, uv]] : null);
  const exps = [fexp, uacc, mexp];
  const dyn2 = xaGtypChkArgPairs(hn, arg_vals, exps, state, dyn1);
  const _pe = xaGtypStrictPidChkErasure(hn, arg_vals, exps, state, dyn2);
  const _sl = xaGtypChkStrictLamArgs(args_orig, exps, state, dyn2);
  const dyn3 = xaGtypRefineLambdaArgs(hn, args_orig, arg_vals, exps, env, state, dyn2);
  const ft = xaGtypDeref(nth(0n, arg_vals), head(dyn3));
  const _efok = xaGtypChkFnEffVal(hn, ft, state, head(dyn3));
  const tinit = xaGtypOwnUvOrNil(xaGtypResolveEval(uacc, head(dyn3), null), (gid + 2n));
  const tret = xaGtypOwnUvOrNil(xaGtypResolveEval(uret, head(dyn3), null), (gid + 3n));
  const dyn4 = (
    ((!(tret === null)) && (!(al_equal(tret, "__err__"))))
      ? (() => {
        const gid4 = tail(dyn3);
        const uret2 = ["uv", gid4];
        const rk = xaGtypResolveEval(uk, head(dyn3), null);
        const rv = xaGtypResolveEval(uv, head(dyn3), null);
        const fexp2 = ["fn", [tret, rk, rv], uret2];
        const f0 = nth(0n, args_orig);
        const dyn4a = cons(head(dyn3), (gid4 + 1n));
        if ((pairp(f0) && symbolp(head(f0)) && al_equal(al_str(head(f0)), "lambda"))) {
          return xaGtypRefineLambdaArgs(hn, [f0], [nth(0n, arg_vals)], [fexp2], env, state, dyn4a);
        } else {
          return xaGtypChkArgPairs(hn, [nth(0n, arg_vals)], [fexp2], state, dyn4a);
        }
      })()
      : dyn3
  );
  return xaGtypStrictFoldAccJoin(tinit, tret, dyn4, al_vec_ref(state, 10n));
}

/**
 * Type inference and checking for higher-order builtins (`funcall`, `apply`, `spawn`, `xa-try`, `pmap-vec`, `pmap`,
 * `pfold`, `map-fold`); returns `nil` if unhandled. `apply` and `spawn` route through `xa-gtyp-eval-apply-like` in
 * every mode, so a spawned function's claiming parameters (a refined newtype, an effect contract) are checked as a
 * direct call checks them; `xa-try` erases its thunk's result into the `any` slot of its `#(ok val)` vector, so the
 * thunk is checked as an `any` argument (`xa-gtyp-chk-any-args`).
 */
export function xaGtypEvalHoBiCore(hn: unknown, argc: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  if ((al_equal(hn, "map-fold") && al_equal(argc, 3n))) {
    return xaGtypApplyMapFold(hn, args_orig, arg_vals, env, state, dyn);
  } else if ((al_equal(hn, "funcall") && pairp(arg_vals))) {
    const _sl0 = (pairp(args_orig) ? xaGtypChkStrictLamArgs([head(args_orig)], null, state, dyn) : true);
    return xaGtypCallFnType(
      "funcall",
      head(arg_vals),
      tail(arg_vals),
      (pairp(args_orig) ? tail(args_orig) : null),
      env,
      state,
      dyn
    );
  } else if ((al_equal(hn, "apply") &&
    al_equal(argc, 2n) &&
    (!(xaGtypApplyVecElem(args_orig, arg_vals, env, state, head(dyn)) === null)))) {
    return cons(["g", "vec", [head(xaGtypApplyVecElem(args_orig, arg_vals, env, state, head(dyn)))]], dyn);
  } else if ((al_equal(hn, "apply") && pairp(arg_vals))) {
    return xaGtypEvalApplyLike("apply", args_orig, arg_vals, env, state, dyn);
  } else if ((al_equal(hn, "spawn") && al_equal(argc, 2n) && pairp(arg_vals))) {
    return xaGtypEvalApplyLike("spawn", args_orig, arg_vals, env, state, dyn);
  } else if ((al_equal(hn, "xa-try") && al_equal(argc, 1n))) {
    const _tk = xaGtypChkXatryThunk(head(arg_vals), state, head(dyn));
    const dyn1 = xaGtypChkAnyArgs(hn, arg_vals, state, dyn);
    return cons(xaGtypXatryRet(head(arg_vals), state, head(dyn1)), dyn1);
  } else if (((al_equal(hn, "pmap-vec") || al_equal(hn, "pmap")) && al_equal(argc, 2n))) {
    const ctor = (al_equal(hn, "pmap-vec") ? "vec" : "list");
    const gid = tail(dyn);
    const ua = ["uv", gid];
    const ub = ["uv", (gid + 1n)];
    const fexp = ["fn", [ua], ub];
    const cexp = ["g", ctor, [ua]];
    const dyn1 = xaGtypHoHetChk(hn, nth(1n, arg_vals), state, cons(head(dyn), (gid + 2n)));
    const dyn2 = xaGtypChkArgPairs(hn, arg_vals, [fexp, cexp], state, dyn1);
    const _pe = xaGtypStrictPidChkErasure(hn, arg_vals, [fexp, cexp], state, dyn2);
    const _sl = xaGtypChkStrictLamArgs(args_orig, [fexp, cexp], state, dyn2);
    const dyn3 = xaGtypRefineLambdaArgs(hn, args_orig, arg_vals, [fexp, cexp], env, state, dyn2);
    const _wp = xaGtypChkWorkerPure(hn, head(arg_vals), state, dyn3);
    const rb = xaGtypResolveEval(ub, head(dyn3), null);
    if (((rb === null) || (xaGtypOwnUvOrNil(rb, (gid + 1n)) === null))) {
      return cons(ctor, dyn3);
    } else {
      return cons(["g", ctor, [rb]], dyn3);
    }
  } else if ((al_equal(hn, "pfold") && al_equal(argc, 4n))) {
    const gid = tail(dyn);
    const ua = ["uv", gid];
    const ub = ["uv", (gid + 1n)];
    const uacc = ["uv", (gid + 2n)];
    const uret = ["uv", (gid + 3n)];
    const fexp = ["fn", [ua], ub];
    const cexp = ["fn", [uacc, ub], uret];
    const dyn0 = xaGtypHoHetChk(hn, nth(3n, arg_vals), state, cons(head(dyn), (gid + 4n)));
    const txs = xaGtypVnUnindex(xaGtypDeref(nth(3n, arg_vals), head(dyn0)));
    const dyn1 = ((al_equal(txs, "i64-vec") || al_equal(txs, "i32-vec") || al_equal(txs, "u8-vec")) ? xaGtypChkArgPairs(hn, ["i64"], [ua], state, dyn0) : ((al_equal(txs, "f64-vec") || al_equal(txs, "f32-vec")) ? xaGtypChkArgPairs(hn, ["f64"], [ua], state, dyn0) : (((txs === null) || (pairp(txs) && al_equal(head(txs), "uv"))) ? cons(xaGtypAbsorbUnkDeep(ua, head(dyn0)), tail(dyn0)) : dyn0)));
    const xexp = ((al_equal(txs, "vec") ||
      (pairp(txs) && al_equal(head(txs), "h") && al_equal(nth(1n, txs), "vec")) ||
      (pairp(txs) &&
        al_equal(head(txs), "g") &&
        (al_equal(nth(1n, txs), "vec") || al_equal(nth(1n, txs), "tuple")))) ? ["g", "vec", [ua]] : ((al_equal(txs, "list") ||
      al_equal(txs, "pair") ||
      al_equal(txs, "nil") ||
      (pairp(txs) && al_equal(head(txs), "h") && al_equal(nth(1n, txs), "list")) ||
      (pairp(txs) &&
        al_equal(head(txs), "g") &&
        (al_equal(nth(1n, txs), "list") || al_equal(nth(1n, txs), "pair")))) ? ["g", "list", [ua]] : ((al_truthy(xaGtypPackedVecStrP(txs)) ||
      (txs === null) ||
      al_equal(txs, "__err__") ||
      (pairp(txs) && al_equal(head(txs), "uv"))) ? null : (() => { throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to pfold expected vec/list/packed-vec, got " + xaGtypFmtEval(txs, head(dyn1), null))))); })())));
    const exps = [fexp, cexp, uacc, xexp];
    const dyn2 = xaGtypChkArgPairs(hn, arg_vals, exps, state, dyn1);
    const _pe = xaGtypStrictPidChkErasure(hn, arg_vals, exps, state, dyn2);
    const _sl = xaGtypChkStrictLamArgs(args_orig, exps, state, dyn2);
    const dyn3 = xaGtypRefineLambdaArgs(hn, args_orig, arg_vals, exps, env, state, dyn2);
    const _wp = xaGtypChkWorkersPure(hn, [nth(0n, arg_vals), nth(1n, arg_vals)], state, dyn3);
    const tinit0 = xaGtypResolveEval(uacc, head(dyn3), null);
    const tinit = xaGtypOwnUvOrNil(tinit0, (gid + 2n));
    const tret0 = xaGtypResolveEval(uret, head(dyn3), null);
    const tret = xaGtypOwnUvOrNil(tret0, (gid + 3n));
    const dyn4 = (
      ((!(tret === null)) && (!(al_equal(tret, "__err__"))))
        ? (() => {
          const gid4 = tail(dyn3);
          const uret2 = ["uv", gid4];
          const cexp2 = ["fn", [tret, xaGtypResolveEval(ub, head(dyn3), null)], uret2];
          const c0 = nth(1n, args_orig);
          const dyn4a = cons(head(dyn3), (gid4 + 1n));
          if ((pairp(c0) && symbolp(head(c0)) && al_equal(al_str(head(c0)), "lambda"))) {
            return xaGtypRefineLambdaArgs(hn, [c0], [nth(1n, arg_vals)], [cexp2], env, state, dyn4a);
          } else {
            return xaGtypChkArgPairs(hn, [nth(1n, arg_vals)], [cexp2], state, dyn4a);
          }
        })()
        : dyn3
    );
    return xaGtypStrictFoldAccJoin(tinit, tret, dyn4, al_vec_ref(state, 10n));
  } else {
    return null;
  }
}

/**
 * Refuses an element-less heterogeneous collection `tc` owing an effect obligation (slot 3), or outside
 * `--strict-types` (which keeps the elements opaque) a refined type parameter whose instance owes one, as the
 * collection of a higher-order builtin, whose callback would receive its elements as `any`
 * (`xa-gtyp-vecref-neg-chk`); returns `dyn`.
 */
export function xaGtypHoHetChk(hn: unknown, tc: unknown, state: unknown, dyn: unknown): unknown {
  const d = xaGtypDeref(tc, head(dyn));
  if (((pairp(d) && al_equal(head(d), "h") && (xaGtypHetElems(d) === null)) ||
    (pairp(d) && al_equal(head(d), "tp") && (al_vec_ref(state, 10n) === null)))) {
    return tail(xaGtypVecrefNegChk(hn, d, null, state, cons(null, dyn)));
  } else {
    return dyn;
  }
}

/** Evaluates a call site in the generic typechecker and forwards its result to the same charged continuation. */
export function xaGtypApplyCall(hn: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, kstk: unknown, state: unknown, dyn: unknown): unknown {
  const res = xaGtypApplyCallVal(hn, args_orig, arg_vals, env, state, dyn);
  if (((kstk === null) && (al_vec_ref(state, 8n) === null))) {
    return res;
  } else {
    return xaGtypCont(head(res), env, kstk, state, tail(res));
  }
}

/** Collects unification variable ids present in a call's instantiated parameter types `iptypes` into an AVL set. */
export function xaGtypCollectUvsLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((!pairp(x))) {
      return xaGtypCollectUvsLoop(rem, acc);
    } else if (al_equal(head(x), "uv")) {
      return xaGtypCollectUvsLoop(rem, xaAvlPut(al_str(nth(1n, x)), true, acc));
    } else {
      return xaGtypCollectUvsLoop(cons(head(x), cons(tail(x), rem)), acc);
    }
  }
}

/** Replaces any unbound UV in `uvset` (introduced by an untyped `nil` call argument) with `nil` (`any`) in a resolved return type. */
export function xaGtypEraseUvsetEval(t0: unknown, uvset: unknown, kstk: unknown): unknown {
  if ((!pairp(t0))) {
    return xaGtypEraseUvsetCont(t0, uvset, kstk);
  } else if (al_equal(head(t0), "uv")) {
    return xaGtypEraseUvsetCont((al_truthy(xaSbHasP(al_str(nth(1n, t0)), uvset)) ? null : t0), uvset, kstk);
  } else if ((al_equal(head(t0), "g") || al_equal(head(t0), "m"))) {
    const as = nth(2n, t0);
    if ((as === null)) {
      return xaGtypEraseUvsetCont(t0, uvset, kstk);
    } else {
      return xaGtypEraseUvsetEval(head(as), uvset, cons([0n, head(t0), nth(1n, t0), null, tail(as)], kstk));
    }
  } else if (al_equal(head(t0), "fn")) {
    const ps = nth(1n, t0);
    const rt = nth(2n, t0);
    const ef = xaGtypFnEff(t0);
    if ((ps === null)) {
      return xaGtypEraseUvsetEval(rt, uvset, cons([2n, null, ef], kstk));
    } else {
      return xaGtypEraseUvsetEval(head(ps), uvset, cons([1n, null, tail(ps), rt, ef], kstk));
    }
  } else if (al_equal(head(t0), "values")) {
    const ts = nth(1n, t0);
    if ((ts === null)) {
      return xaGtypEraseUvsetCont(t0, uvset, kstk);
    } else {
      return xaGtypEraseUvsetEval(head(ts), uvset, cons([5n, null, tail(ts), xaNthSafe(2n, t0)], kstk));
    }
  } else if (al_equal(head(t0), "?")) {
    return xaGtypEraseUvsetEval(nth(1n, t0), uvset, cons([6n], kstk));
  } else if (al_truthy(xaGtypOrP(t0))) {
    const ms = nth(1n, t0);
    return xaGtypEraseUvsetEval(head(ms), uvset, cons([9n, null, tail(ms), xaNthSafe(2n, t0)], kstk));
  } else if (al_equal(head(t0), "u")) {
    return xaGtypEraseUvsetEval(nth(1n, t0), uvset, cons([3n, nth(2n, t0)], kstk));
  } else if (al_equal(head(t0), "vn")) {
    const len0 = (al_truthy(xaVluLenHasUvInP(nth(3n, t0), uvset)) ? null : nth(3n, t0));
    return xaGtypEraseUvsetEval(nth(2n, t0), uvset, cons([10n, nth(1n, t0), len0, xaNthSafe(4n, t0)], kstk));
  } else {
    return xaGtypEraseUvsetCont(t0, uvset, kstk);
  }
}

/** Continuation dispatcher for `xa-gtyp-erase-uvset-eval`. */
export function xaGtypEraseUvsetCont(val: unknown, uvset: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      const ndone = cons(val, nth(3n, fr));
      const rest = nth(4n, fr);
      if ((rest === null)) {
        return xaGtypEraseUvsetCont([nth(1n, fr), nth(2n, fr), reverse(ndone)], uvset, rem);
      } else {
        return xaGtypEraseUvsetEval(head(rest), uvset, cons([0n, nth(1n, fr), nth(2n, fr), ndone, tail(rest)], rem));
      }
    } else if (al_equal(kind, 1n)) {
      const ndone = cons(val, nth(1n, fr));
      const rest = nth(2n, fr);
      if ((rest === null)) {
        return xaGtypEraseUvsetEval(nth(3n, fr), uvset, cons([2n, reverse(ndone), nth(4n, fr)], rem));
      } else {
        return xaGtypEraseUvsetEval(head(rest), uvset, cons([1n, ndone, tail(rest), nth(3n, fr), nth(4n, fr)], rem));
      }
    } else if (al_equal(kind, 2n)) {
      return xaGtypEraseUvsetCont(xaGtypMkFn(nth(1n, fr), val, nth(2n, fr)), uvset, rem);
    } else if (al_equal(kind, 3n)) {
      return xaGtypEraseUvsetEval(nth(1n, fr), uvset, cons([4n, val], rem));
    } else if (al_equal(kind, 4n)) {
      return xaGtypEraseUvsetCont(["u", nth(1n, fr), val], uvset, rem);
    } else if (al_equal(kind, 5n)) {
      const ndone = cons(val, nth(1n, fr));
      const rest = nth(2n, fr);
      const expl = nth(3n, fr);
      if ((rest === null)) {
        return xaGtypEraseUvsetCont((al_truthy(expl) ? ["values", reverse(ndone), true] : ["values", reverse(ndone)]), uvset, rem);
      } else {
        return xaGtypEraseUvsetEval(head(rest), uvset, cons([5n, ndone, tail(rest), expl], rem));
      }
    } else if (al_equal(kind, 9n)) {
      const ndone = cons(val, nth(1n, fr));
      const rest = nth(2n, fr);
      const inf = nth(3n, fr);
      if ((rest === null)) {
        return xaGtypEraseUvsetCont(xaGtypMkOrK(reverse(ndone), inf), uvset, rem);
      } else {
        return xaGtypEraseUvsetEval(head(rest), uvset, cons([9n, ndone, tail(rest), inf], rem));
      }
    } else if (al_equal(kind, 10n)) {
      return xaGtypEraseUvsetCont((
        (nth(2n, fr) === null)
          ? (al_equal(nth(1n, fr), "vec") ? ["g", "vec", [val]] : nth(1n, fr))
          : xaGtypMkVnK(nth(1n, fr), val, nth(2n, fr), nth(3n, fr))
      ), uvset, rem);
    } else {
      return xaGtypEraseUvsetCont(xaGtypMkOpt(val), uvset, rem);
    }
  }
}

/**
 * Explicit-stack walk pairing an instantiated type `pt` with an actual type, classifying the occurrences of the
 * unification variable `uid` in `pt`: 0 none, 1 every occurrence meets bottom ("__err__"), 2 some may hold a value.
 * Occurrences under constructors other than `"g"` (functions, maps, unions, ...) conservatively count as values.
 */
export function xaGtypOccBotLoop(stk: unknown, uid: unknown, subst: unknown, st: unknown): unknown {
  if (((stk === null) || al_equal(st, 2n))) {
    return st;
  } else {
    const pt = head(head(stk));
    const at = tail(head(stk));
    const rem = tail(stk);
    if ((pairp(pt) && al_equal(head(pt), "uv"))) {
      if (al_equal(nth(1n, pt), uid)) {
        return xaGtypOccBotLoop(rem, uid, subst, (al_equal(xaGtypDeref(at, subst), "__err__") ? (al_equal(st, 0n) ? 1n : st) : 2n));
      } else {
        return xaGtypOccBotLoop(rem, uid, subst, st);
      }
    } else if ((pairp(pt) && al_equal(head(pt), "?"))) {
      const d = xaGtypDeref(at, subst);
      if ((al_equal(d, "__err__") || al_equal(d, "nil"))) {
        return xaGtypOccBotLoop(cons(cons(nth(1n, pt), "__err__"), rem), uid, subst, st);
      } else if ((pairp(d) && al_equal(head(d), "?"))) {
        return xaGtypOccBotLoop(cons(cons(nth(1n, pt), nth(1n, d)), rem), uid, subst, st);
      } else {
        return xaGtypOccBotLoop(cons(cons(nth(1n, pt), d), rem), uid, subst, st);
      }
    } else if ((pairp(pt) && al_equal(head(pt), "g"))) {
      const d = xaGtypDeref(at, subst);
      const pargs = nth(2n, pt);
      if (al_equal(d, "__err__")) {
        return xaGtypOccBotLoop(xaGtypPushPairs(pargs, pargs, rem), uid, subst, st);
      } else if ((pairp(d) &&
        al_equal(head(d), "g") &&
        al_equal(nth(1n, d), nth(1n, pt)) &&
        al_equal(xaListLen(nth(2n, d)), xaListLen(pargs)))) {
        return xaGtypOccBotLoop(xaGtypPushPairs(pargs, nth(2n, d), rem), uid, subst, st);
      } else {
        return xaGtypOccBotLoop(xaGtypOccUnknown(pargs, rem), uid, subst, st);
      }
    } else if ((pairp(pt) && al_truthy(xaGtypOccursP(uid, [pt], null)))) {
      return 2n;
    } else {
      return xaGtypOccBotLoop(rem, uid, subst, st);
    }
  }
}

/** Pairs every sub-type with `nil` (an unknown actual) for `xa-gtyp-occ-bot-loop`. */
export function xaGtypOccUnknown(pts: unknown, stk: unknown): unknown {
  if ((pts === null)) {
    return stk;
  } else {
    return xaGtypOccUnknown(tail(pts), cons(cons(head(pts), null), stk));
  }
}

/**
 * Lists the names in `qs` whose marker variables ("p:<q>") in a return template meet bottom at every occurrence
 * of an inferred body type.
 */
export function xaGtypBotQs(qs: unknown, template: unknown, inf: unknown, acc: unknown): unknown {
  if ((qs === null)) {
    return reverse(acc);
  } else {
    return xaGtypBotQs(tail(qs), template, inf, (
      al_equal(xaGtypOccBotLoop([cons(template, inf)], ("p:" + head(qs)), null, 0n), 1n)
        ? cons(head(qs), acc)
        : acc
    ));
  }
}

/** Maps every type parameter name of a return type to its marker variable ("uv" "p:<q>") for return templates. */
export function xaGtypMarkerTmap(qs: unknown, tmap: unknown): unknown {
  if ((qs === null)) {
    return tmap;
  } else {
    return xaGtypMarkerTmap(tail(qs), xaAvlPut(head(qs), ["uv", ("p:" + head(qs))], tmap));
  }
}

/** Lists the type parameter names bound in a (possibly empty) type-parameter map. */
export function xaGtypTmapNames(tmap: unknown): unknown {
  if ((tmap === null)) {
    return null;
  } else {
    return mapKeys(tmap);
  }
}

/**
 * Fresh variables for the type parameters a polymorphic function's signature `(rawps rawret)` mentions: its own
 * explicit `(def (name tp ...) ...)` parameters, then the module-wide data/struct parameters no declared nullary type
 * shadows (or that it uses as a length or row variable).
 */
export function xaGtypFnTparamTmap(fn: unknown, rawps: unknown, rawret: unknown, st0: unknown): unknown {
  const sig = [rawps, rawret];
  const fr = xaGtypFreshTmapLoop(sig, xaStrListToAvl(xaSbGetVal((" ?gfntp:" + fn), st0), null), null, 0n, null);
  return head(xaGtypFreshTmapLoop(sig, xaSbGetVal(" ?all_tparams", st0), head(fr), tail(fr), st0));
}

/**
 * Probes a polymorphic body's result with selected parameters overridden to bottom, reusing its mutability facts. The
 * probe's substitution carries `" ?probe"`: it only computes bottom flags, so bottom sink checks stay off there.
 */
export function xaGtypProbeBody(fn: unknown, funs: unknown, ft2: unknown, st0: unknown, msets: unknown, grtbl: unknown, tmap: unknown, wlim: unknown, w: unknown): unknown {
  const frec = xaSbGetVal(fn, funs);
  const rawps = head(xaSbGetVal((" ?gfn:" + fn), st0));
  const body = nth(3n, frec);
  const sktmap = xaGtypSkolemTmap(xaSbGetVal((" ?gfntp:" + fn), st0), null);
  const ptmap = xaGtypTmapMerge(xaGtypTmapNames(tmap), tmap, sktmap);
  const ptypes = xaGtypRawList(rawps, ptmap, st0, null);
  const env0 = xaGtypEnvBindParams(nth(2n, frec), ptypes, cons(null, null));
  const state = xaGtypMakeState(fn, funs, ft2, st0, (msets.get(fn) ?? null), grtbl, true, sktmap, wlim);
  const d0 = xaGtypWithFn(fn, xaGtypInitDyn(st0, wlim, w));
  const er = xaGtypEval(
    xaTypLastExpr(body),
    env0,
    null,
    state,
    cons(xaAvlPut(" ?probe", true, head(d0)), tail(d0))
  );
  return cons(xaGtypResolveEval(head(er), head(tail(er)), null), ((wlim === null) ? w : tail(tail(er))));
}

/** Copies the entries named in `ks` from `src` over `dst`. */
export function xaGtypTmapMerge(ks: unknown, src: unknown, dst: unknown): unknown {
  if ((ks === null)) {
    return dst;
  } else {
    return xaGtypTmapMerge(tail(ks), src, xaAvlPut(head(ks), tail(xaAvlGet(head(ks), src)), dst));
  }
}

/** Keeps parameters whose result slots stay bottom when every corresponding input slot is bottom. */
export function xaGtypPresQs(qs: unknown, bot: unknown, template: unknown, fn: unknown, funs: unknown, ft2: unknown, st0: unknown, msets: unknown, grtbl: unknown, acc: unknown, wlim: unknown, w: unknown): unknown {
  if ((qs === null)) {
    return cons(reverse(acc), w);
  } else if (al_truthy(member(head(qs), bot))) {
    return xaGtypPresQs(tail(qs), bot, template, fn, funs, ft2, st0, msets, grtbl, cons(head(qs), acc), wlim, w);
  } else {
    const pr = xaGtypProbeBody(fn, funs, ft2, st0, msets, grtbl, xaAvlPut(head(qs), "__err__", null), wlim, w);
    const inf = head(pr);
    return xaGtypPresQs(tail(qs), bot, template, fn, funs, ft2, st0, msets, grtbl, (
      al_equal(xaGtypOccBotLoop([cons(template, inf)], ("p:" + head(qs)), null, 0n), 1n)
        ? cons(head(qs), acc)
        : acc
    ), wlim, tail(pr));
  }
}

/** Re-probes each function with surviving bottom flags, in order, without rewriting unchanged entries. */
export function xaGtypFlagsRound(cands: unknown, funs: unknown, ft2: unknown, st0: unknown, msets: unknown, grtbl: unknown, changed: unknown, wlim: unknown, w: unknown): unknown {
  if ((cands === null)) {
    return [grtbl, changed, w];
  } else {
    const c = head(cands);
    const fn = nth(0n, c);
    const template = nth(1n, c);
    const bkey = nth(3n, c);
    const pkey = nth(4n, c);
    const bot0 = xaSbGetVal(bkey, grtbl);
    const pres0 = xaSbGetVal(pkey, grtbl);
    if (((bot0 === null) && (pres0 === null))) {
      return xaGtypFlagsRound(tail(cands), funs, ft2, st0, msets, grtbl, changed, wlim, w);
    } else {
      const bp = (
        (bot0 === null)
          ? cons(null, w)
          : xaGtypProbeBody(fn, funs, ft2, st0, msets, grtbl, null, wlim, w)
      );
      const bot1 = ((bot0 === null) ? null : xaGtypBotQs(bot0, template, head(bp), null));
      const pr = xaGtypPresQs(pres0, bot1, template, fn, funs, ft2, st0, msets, grtbl, null, wlim, tail(bp));
      const pres1 = head(pr);
      const bchg = al_bool((!(al_equal(bot0, bot1))));
      const pchg = al_bool((!(al_equal(pres0, pres1))));
      const gr1 = (al_truthy(bchg) ? xaSbPut(bkey, bot1, grtbl) : grtbl);
      const gr2 = (al_truthy(pchg) ? xaSbPut(pkey, pres1, gr1) : gr1);
      return xaGtypFlagsRound(tail(cands), funs, ft2, st0, msets, gr2, (al_truthy(changed) ? changed : (al_truthy(bchg) ? bchg : pchg)), wlim, tail(pr));
    }
  }
}

/** Iterates optimistic bottom flags to convergence, or drops all flags at the round cap. */
export function xaGtypFlagsFix(cands: unknown, funs: unknown, ft2: unknown, st0: unknown, msets: unknown, grtbl: unknown, rounds: unknown, wlim: unknown, w: unknown): unknown {
  if ((rounds > 64n)) {
    return cons(xaGtypFlagsClear(cands, grtbl), w);
  } else {
    const r = xaGtypFlagsRound(cands, funs, ft2, st0, msets, grtbl, null, wlim, w);
    if (al_truthy(nth(1n, r))) {
      return xaGtypFlagsFix(cands, funs, ft2, st0, msets, nth(0n, r), (rounds + 1n), wlim, nth(2n, r));
    } else {
      return cons(nth(0n, r), nth(2n, r));
    }
  }
}

/** Drops the bottom flags of every candidate when the fixpoint fails to converge. */
export function xaGtypFlagsClear(cands: unknown, grtbl: unknown): unknown {
  if ((cands === null)) {
    return grtbl;
  } else {
    const c = head(cands);
    return xaGtypFlagsClear(tail(cands), xaSbPut(nth(4n, c), null, xaSbPut(nth(3n, c), null, grtbl)));
  }
}

/** Seeds the optimistic fixpoint: every return-template parameter starts flagged both bottom and bottom-preserving. */
export function xaGtypFlagsSeed(cands: unknown, grtbl: unknown): unknown {
  if ((cands === null)) {
    return grtbl;
  } else {
    const c = head(cands);
    return xaGtypFlagsSeed(tail(cands), xaSbPut(nth(4n, c), nth(2n, c), xaSbPut(nth(3n, c), nth(2n, c), grtbl)));
  }
}

/** Collects polymorphic return templates and their flag keys in declaration order. */
export function xaGtypFlagCands(names: unknown, funs: unknown, st0: unknown, grtbl: unknown, decl: unknown, acc: unknown): unknown {
  return xaGtypFlagCandsIdx(names, funs, st0, xaSbGetVal(" ?gfn-index", st0), grtbl, decl, acc);
}

/** Indexed inner loop for `xa-gtyp-flag-cands` reusing `" ?gfn-index"` to avoid per-function key concatenation. */
export function xaGtypFlagCandsIdx(names: unknown, funs: unknown, st0: unknown, gidx: unknown, grtbl: unknown, decl: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const fn = head(names);
    const ghit = ((gidx === null) ? xaSbGetVal((" ?gfn:" + fn), st0) : (gidx.get(fn) ?? null));
    const rawret = ((ghit === null) ? null : tail(ghit));
    const inf = ((al_truthy(decl) || al_truthy(rawret)) ? null : xaSbGetVal(fn, grtbl));
    const raw = (al_truthy(decl) ? rawret : (al_truthy(inf) ? head(ghit) : null));
    if (((ghit === null) || (raw === null) || (nth(3n, (funs.get(fn) ?? null)) === null))) {
      return xaGtypFlagCandsIdx(tail(names), funs, st0, gidx, grtbl, decl, acc);
    } else {
      const qs = xaGtypTmapNames(xaGtypFnTparamTmap(fn, (al_truthy(decl) ? null : raw), (al_truthy(decl) ? raw : null), st0));
      const c = (
        (qs === null)
          ? null
          : (() => {
            const tm = xaGtypMarkerTmap(qs, null);
            const tpl = (
              al_truthy(decl)
                ? xaGtypRawEval(raw, tm, st0, null)
                : nth(0n, xaGtypFreshUvsEval(inf, tm, null, null, 0n))
            );
            return [fn, tpl, qs, (" ?bot:" + fn), (" ?pres:" + fn)];
          })()
      );
      return xaGtypFlagCandsIdx(tail(names), funs, st0, gidx, grtbl, decl, ((c === null) ? acc : cons(c, acc)));
    }
  }
}

/**
 * Instantiates a polymorphic callee's result: a parameter whose result slots its body proves empty becomes bottom,
 * and so does a bottom-preserving parameter whose every argument slot is bottom; the rest keep their variables.
 */
export function xaGtypCallRetTmap(hn: unknown, tmap: unknown, iptypes: unknown, arg_vals: unknown, subst: unknown, grtbl: unknown): unknown {
  if ((tmap === null)) {
    return null;
  } else {
    const bot = xaSbGetVal((" ?bot:" + hn), grtbl);
    const pres = xaSbGetVal((" ?pres:" + hn), grtbl);
    return xaGtypCallRetPres(pres, iptypes, arg_vals, subst, xaGtypCallRetBot(bot, tmap));
  }
}

/** Binds every body-proven bottom parameter to "__err__". */
export function xaGtypCallRetBot(qs: unknown, tmap: unknown): unknown {
  if ((qs === null)) {
    return tmap;
  } else {
    return xaGtypCallRetBot(tail(qs), xaAvlPut(head(qs), "__err__", tmap));
  }
}

/**
 * Binds a bottom-preserving parameter to "__err__" when its variable is still unbound and all of its argument slots
 * are bottom.
 */
export function xaGtypCallRetPres(qs: unknown, iptypes: unknown, arg_vals: unknown, subst: unknown, tmap: unknown): unknown {
  if ((qs === null)) {
    return tmap;
  } else {
    const hit = xaAvlGet(head(qs), tmap);
    const u = ((hit === null) ? null : tail(hit));
    const d = ((pairp(u) && al_equal(head(u), "uv")) ? xaGtypDeref(u, subst) : null);
    const allbot = (
      pairp(d) &&
      (
        al_equal(head(d), "uv") &&
        al_equal(xaGtypOccBotLoop(xaGtypPushPairs(iptypes, arg_vals, null), nth(1n, u), subst, 0n), 1n)
      )
    );
    return xaGtypCallRetPres(tail(qs), iptypes, arg_vals, subst, (al_truthy(allbot) ? xaAvlPut(head(qs), "__err__", tmap) : tmap));
  }
}

/**
 * Erases the call's own unbound type variables in its result (`uvset` built from `terms`) to `any`, so a parameter
 * the arguments do not determine and the body does not prove empty never acts as bottom in a later join.
 */
export function xaGtypEraseCallUvs(r0: unknown, terms: unknown): unknown {
  if ((!pairp(r0))) {
    return r0;
  } else {
    const uvset = xaGtypCollectUvsLoop(terms, null);
    if ((uvset === null)) {
      return r0;
    } else {
      return xaGtypEraseUvsetEval(r0, uvset, null);
    }
  }
}

/** Extracts each thunk's primary return type for `__xa_par_vec` so `par-let` bindings preserve static types as a tuple. */
export function xaGtypParVecSlots(arg_vals: unknown, subst: unknown, acc: unknown): unknown {
  if ((arg_vals === null)) {
    return ["g", "tuple", reverse(acc)];
  } else {
    const da = xaGtypDeref(head(arg_vals), subst);
    return xaGtypParVecSlots(tail(arg_vals), subst, cons(((pairp(da) && al_equal(head(da), "fn")) ? xaGtypPrimaryType(nth(2n, da), subst) : null), acc));
  }
}

/** Computes optional expected argument types for `vec-set`/`put` so `--strict-types` checks untyped lambda values against concrete container slots. */
export function xaGtypVecsetStrictExps(args_orig: unknown, arg_vals: unknown, subst: unknown): unknown {
  const t0 = xaGtypDeref(nth(0n, arg_vals), subst);
  if ((pairp(t0) &&
    al_equal(head(t0), "g") &&
    al_equal(nth(1n, t0), "vec") &&
    al_equal(xaListLen(nth(2n, t0)), 1n))) {
    return [null, null, head(nth(2n, t0))];
  } else if ((pairp(t0) &&
    al_equal(head(t0), "g") &&
    al_equal(nth(1n, t0), "map") &&
    al_equal(xaListLen(nth(2n, t0)), 2n))) {
    return [null, nth(0n, nth(2n, t0)), nth(1n, nth(2n, t0))];
  } else if ((pairp(t0) && al_equal(head(t0), "g") && al_equal(nth(1n, t0), "tuple"))) {
    const idx = nth(1n, args_orig);
    const ts = nth(2n, t0);
    const n = xaListLen(ts);
    if ((numberp(idx) && (!f64p(idx)))) {
      const ridx = ((idx < 0n) ? (n + idx) : idx);
      if (((ridx >= 0n) && (ridx < n))) {
        return [null, null, nth(ridx, ts)];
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

/** True when every return type in `xs` is bottom (`"__err__"`). */
export function xaGtypGenUnionAllErrP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_equal(head(xs), "__err__")) {
    return xaGtypGenUnionAllErrP(tail(xs));
  } else {
    return null;
  }
}

/** True when any return type in `xs` is a multi-value `("values" ...)` term. */
export function xaGtypGenUnionHasValsP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((pairp(head(xs)) && al_equal(head(head(xs)), "values"))) {
    return true;
  } else {
    return xaGtypGenUnionHasValsP(tail(xs));
  }
}

/** Joins a list of multi-value return types with `xa-gtyp-join2-strict`. */
export function xaGtypGenUnionJoinVals(xs: unknown, acc: unknown, dyn: unknown): unknown {
  if ((xs === null)) {
    return cons(acc, dyn);
  } else {
    const jr = xaGtypJoin2Strict(acc, head(xs), dyn, true);
    return xaGtypGenUnionJoinVals(tail(xs), head(jr), tail(jr));
  }
}

/**
 * Pre-checks that every closed-union member in `ms` is concrete (not `any` or an open `uv`) and fits a fresh
 * instantiation of the 1-arg generic callee described by `spec`, without side effects on failure.
 */
export function xaGtypGenUnionFitsP(ms: unknown, spec: unknown, dyn: unknown): unknown {
  if ((ms === null)) {
    return true;
  } else {
    const dm = xaGtypDeref(head(ms), head(dyn));
    if (((dm === null) || (pairp(dm) && al_equal(head(dm), "uv")))) {
      return null;
    } else {
      const rawps = al_vec_ref(spec, 1n);
      const rawret = al_vec_ref(spec, 2n);
      const fntps = al_vec_ref(spec, 4n);
      const fneff = al_vec_ref(spec, 5n);
      const alltp = al_vec_ref(spec, 6n);
      const st0 = al_vec_ref(spec, 11n);
      const fr0 = xaGtypFreshFromList(fntps, null, tail(dyn));
      const fr = xaGtypFreshTmapLoop([rawps, rawret], alltp, head(fr0), tail(fr0), st0);
      const tmap1 = head(fr);
      const dyn1 = cons(head(dyn), tail(fr));
      const iptypes0 = xaGtypRawList(rawps, tmap1, st0, null);
      const iptypes = ((fneff === null) ? iptypes0 : xaGtypInstEffPtypes(iptypes0, fneff, null));
      const fit = xaGtypArgPairsFit([dm], iptypes, dyn1, 0n);
      if ((head(fit) < 0n)) {
        return xaGtypGenUnionFitsP(tail(ms), spec, tail(fit));
      } else {
        return null;
      }
    }
  }
}

/**
 * Evaluates a 1-arg generic call over every member of a closed union `ms` (already proven by
 * `xa-gtyp-gen-union-fits-p`), checking effects and generic recheck refs per member and combining all member
 * return types into a canonical closed union (or strict join for multi-value returns).
 */
export function xaGtypGenUnionEval(ms: unknown, spec: unknown, state: unknown, dyn: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    const rets = reverse(acc);
    if ((rets === null)) {
      return cons(null, dyn);
    } else if (al_truthy(xaGtypGenUnionHasValsP(rets))) {
      return xaGtypGenUnionJoinVals(tail(rets), head(rets), dyn);
    } else if (al_truthy(xaGtypGenUnionAllErrP(rets))) {
      return cons("__err__", dyn);
    } else {
      return cons(xaGtypMkOr(rets), dyn);
    }
  } else {
    const hn = al_vec_ref(spec, 0n);
    const rawps = al_vec_ref(spec, 1n);
    const rawret = al_vec_ref(spec, 2n);
    const fhit = al_vec_ref(spec, 3n);
    const fntps = al_vec_ref(spec, 4n);
    const fneff = al_vec_ref(spec, 5n);
    const alltp = al_vec_ref(spec, 6n);
    const grhit = al_vec_ref(spec, 7n);
    const isinf = al_vec_ref(spec, 8n);
    const curfn = al_vec_ref(spec, 9n);
    const ft2 = al_vec_ref(spec, 10n);
    const st0 = al_vec_ref(spec, 11n);
    const grtbl = al_vec_ref(spec, 12n);
    const dm = xaGtypDeref(head(ms), head(dyn));
    const av = [dm];
    const fr0 = xaGtypFreshFromList(fntps, null, tail(dyn));
    const fr = xaGtypFreshTmapLoop([rawps, rawret], alltp, head(fr0), tail(fr0), st0);
    const tmap1 = head(fr);
    const dyn1 = cons(head(dyn), tail(fr));
    const iptypes0 = xaGtypRawList(rawps, tmap1, st0, null);
    const iptypes = ((fneff === null) ? iptypes0 : xaGtypInstEffPtypes(iptypes0, fneff, null));
    const dyn2a = xaGtypStrictPidFix(hn, av, iptypes, state, tail(xaGtypArgPairsFit(av, iptypes, dyn1, 0n)));
    const _pe = xaGtypStrictPidChkErasure(hn, av, iptypes, state, dyn2a);
    const dyn2 = xaGtypEffTpNoteRef(hn, xaGtypTmapNames(tmap1), tmap1, state, dyn2a);
    const emap = (
      (fneff === null)
        ? null
        : xaGtypBindRetOnly(
          hn,
          rawps,
          fneff,
          st0,
          xaGtypBindEffWork(xaGtypPushEffPairs(iptypes0, av, null, null), fneff, head(dyn2), null, null)
        )
    );
    const _effok = (
      (fneff === null)
        ? true
        : xaGtypChkCallEffAllowed(
          hn,
          xaGtypEffSubstOne(xaGtypFnCapEff(hn, st0), fneff, emap, sym("subst"), null),
          state
        )
    );
    const rr = ((!(rawret === null)) ? (() => {
      const rtmap = xaGtypCallRetTmap(hn, tmap1, iptypes, av, head(dyn2), grtbl);
      const iret0 = xaGtypRawEval(rawret, rtmap, st0, null);
      const iret = ((fneff === null) ? iret0 : xaGtypRwEffEval(iret0, fneff, emap, sym("substt"), null));
      const r0 = xaGtypResolveEval(iret, head(dyn2), null);
      return cons(xaGtypEraseCallUvs(r0, cons(iret, iptypes)), dyn2);
    })() : (al_truthy(xaGtypWidenedP(grhit)) ? cons(null, dyn2) : ((!(grhit === null)) ? (() => {
      const rtmap = xaGtypCallRetTmap(hn, tmap1, iptypes, av, head(dyn2), grtbl);
      const ufr = xaGtypFreshUvsEval(grhit, rtmap, null, null, tail(dyn2));
      const dyn3 = cons(head(dyn2), nth(2n, ufr));
      const iret = (
        (fneff === null)
          ? nth(0n, ufr)
          : xaGtypRwEffEval(nth(0n, ufr), fneff, emap, sym("substt"), null)
      );
      const r0 = xaGtypResolveEval(iret, head(dyn3), null);
      return cons(xaGtypEraseCallUvs(r0, [iret]), dyn3);
    })() : ((al_truthy(isinf) && al_equal(hn, curfn)) ? cons("__err__", dyn2) : (() => {
      const rbase = ((fhit === null) ? null : xaGtypNormBase(tail(fhit)));
      const iret = (al_truthy(xaTypStypesGenericP(rbase, st0)) ? null : rbase);
      return cons(xaGtypResolveEval(iret, head(dyn2), null), dyn2);
    })()))));
    return xaGtypGenUnionEval(tail(ms), spec, state, tail(rr), cons(head(rr), acc));
  }
}

/**
 * Attempts per-member checking of a 1-arg generic call on closed-union members `ms`, returning `(ret . dyn)`
 * when every member fits or `nil` to fall back to the normal raising path.
 */
export function xaGtypGenUnionTry(ms: unknown, spec: unknown, state: unknown, dyn: unknown): unknown {
  if (al_truthy(xaGtypGenUnionFitsP(ms, spec, dyn))) {
    return xaGtypGenUnionEval(ms, spec, state, dyn, null);
  } else {
    return null;
  }
}

/**
 * Rejects a call through a function VALUE that would put an argument value into a bottom slot of the function's
 * parameter type (`xa-gtyp-bot-sink-bad-p`): the function was checked or joined assuming that slot empty, as for the
 * `(fn ((Opt __err__)) i64)` join of `(mk (None))` and a `pf` trusting `(Opt (Router !pure))`.
 */
export function xaGtypChkBotSinks(callee: unknown, args: unknown, fps: unknown, state: unknown, dyn: unknown): unknown {
  if (((pairp(args) === null) || (pairp(fps) === null))) {
    return true;
  } else if (al_truthy(xaGtypBotSinkBadP(head(args), head(fps), head(dyn)))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": argument to " + (callee + (" expected " + (xaGtypFmtEval(head(fps), head(dyn), null) + (", got " + xaGtypFmtEval(head(args), head(dyn), null)))))))));
  } else {
    return xaGtypChkBotSinks(callee, tail(args), tail(fps), state, dyn);
  }
}

/**
 * Core generic call-site type inference/checking handling polymorphic user functions, higher-order calls,
 * `(future T)` thunks, generic structs/ADTs, tuples, and builtins.
 */
export function xaGtypApplyCallVal(hn: unknown, args_orig: unknown, arg_vals0: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  const arg_vals = xaGtypPrimaryList(arg_vals0, head(dyn), null);
  const hlen = al_len(hn);
  const hc0 = ((hlen > 0n) ? al_at(hn, 0n) : 0n);
  if ((hlen === 0n)) {
    if (pairp(arg_vals)) {
      return xaGtypCallFnType(
        "<expr>",
        head(arg_vals),
        tail(arg_vals),
        (pairp(args_orig) ? tail(args_orig) : null),
        env,
        state,
        dyn
      );
    } else {
      return cons(null, dyn);
    }
  } else if (((hc0 === 95n) && al_truthy(xaGtypApcvSysHeadP(hn, arg_vals, env, state, dyn)))) {
    return xaGtypApplyCallValSys(hn, args_orig, arg_vals, state, dyn);
  } else if (((hc0 === 120n) &&
    al_equal(hn, "xa-try") &&
    pairp(arg_vals) &&
    (tail(arg_vals) === null) &&
    al_truthy(xaGtypBuiltinHeadP(hn, env, state)) &&
    al_truthy(xaGtypFnArityPosP(head(arg_vals), dyn)))) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": xa-try expects a 0-argument thunk, got " + (al_str(xaListLen(nth(1n, xaGtypDeref(head(arg_vals), head(dyn))))) + "-arg function")))));
  } else {
    const ebh = xaAvlGet(hn, head(env));
    if ((!(ebh === null))) {
      const ir = xaGtypEnvLookupInst(tail(ebh), dyn);
      return xaGtypCallFnType(hn, head(ir), arg_vals, args_orig, env, state, tail(ir));
    } else {
      const argc = al_len(arg_vals);
      const curfn = al_vec_ref(state, 0n);
      const funs = al_vec_ref(state, 1n);
      const ft2 = al_vec_ref(state, 2n);
      const st0 = al_vec_ref(state, 3n);
      const isinf = al_vec_ref(state, 6n);
      const ghit = xaGtypRawSignature(hn, state);
      const isSp = xaGtypStdPolyP(hn);
      const ustd = (
        al_truthy(isSp)
          ? (
            al_bool((!(al_vec_ref(state, 13n) === null))) &&
            al_bool((!(xaSbGetVal((" ?user_std:" + hn), st0) === null)))
          )
          : null
      );
      const isUfn = (al_truthy(isSp) ? null : ((!(ghit === null)) ? true : xaSbHasP(hn, funs)));
      if (al_truthy(xaGtrecOpSiteP(hn, argc, args_orig, arg_vals, (al_truthy(isSp) ? ustd : isUfn), head(dyn)))) {
        const _sl = xaGtypChkStrictLamArgs(args_orig, null, state, dyn);
        return xaGtypRecUpdKeepNeg(hn, arg_vals, xaGtrecOp(hn, args_orig, arg_vals, state, dyn), state);
      } else if ((al_truthy(isSp) && (!al_truthy(ustd)) && al_truthy(xaGtypRawsigUntypedP(ghit)))) {
        const _sl = xaGtypChkStrictLamArgs(args_orig, null, state, dyn);
        return xaGtypEvalStdPoly(hn, argc, args_orig, arg_vals, state, dyn);
      } else if ((al_truthy(isUfn) || (al_truthy(isSp) && ((!(ghit === null)) || al_truthy(xaSbHasP(hn, funs)))))) {
        return xaGtypApcvUser(hn, args_orig, arg_vals, env, state, dyn, argc, ghit, curfn, ft2, st0, isinf);
      } else {
        return xaGtypApcvBi(hn, args_orig, arg_vals, env, state, dyn, argc);
      }
    }
  }
}

/**
 * Tests whether `hn` is one of the privileged `__xa_*` system builtins that `apply-call-val` handles directly: parallel
 * splits (`__xa_par_vec`, `__xa_par_run`, `__xa_par_ref`), bare `__xa_future`, and the 0-arg `__xa_b_xa-try` thunk check.
 */
// local
function xaGtypApcvSysHeadP(hn: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown): unknown {
  if (al_equal(hn, "__xa_par_vec")) {
    return true;
  } else if (al_equal(hn, "__xa_par_run")) {
    return true;
  } else if (al_equal(hn, "__xa_par_ref")) {
    return true;
  } else if (al_equal(hn, "__xa_future")) {
    return true;
  } else if ((al_equal(hn, "__xa_b_xa-try") &&
    pairp(arg_vals) &&
    (tail(arg_vals) === null) &&
    al_truthy(xaGtypBuiltinHeadP(hn, env, state)) &&
    al_truthy(xaGtypFnArityPosP(head(arg_vals), dyn)))) {
    return true;
  } else {
    return null;
  }
}

/**
 * Types a privileged `__xa_*` system call: `par-vec` threads worker purity and tuple shape, `par-run` carries the
 * thunk's return, `par-ref` indexes a tuple literal, `__xa_future` wraps a pure lambda's return, and `__xa_b_xa-try`
 * without a 0-arg thunk raises.
 */
// local
function xaGtypApplyCallValSys(hn: unknown, args_orig: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  if (al_equal(hn, "__xa_par_vec")) {
    const _wp = xaGtypChkWorkersPure("par-let", arg_vals, state, dyn);
    return cons(xaGtypParVecSlots(arg_vals, head(dyn), null), dyn);
  } else if (al_equal(hn, "__xa_par_run")) {
    return cons((pairp(arg_vals) ? xaGtypDeref(head(arg_vals), head(dyn)) : "vec"), dyn);
  } else if (al_equal(hn, "__xa_par_ref")) {
    if ((al_equal(xaListLen(arg_vals), 2n) &&
      numberp(nth(1n, args_orig)) &&
      (!(f64p(nth(1n, args_orig)))))) {
      const pv = xaGtypDeref(nth(0n, arg_vals), head(dyn));
      const idx = nth(1n, args_orig);
      if ((pairp(pv) &&
        al_equal(head(pv), "g") &&
        al_equal(nth(1n, pv), "tuple") &&
        (idx >= 0n) &&
        (idx < xaListLen(nth(2n, pv))))) {
        return cons(xaGtypResolveEval(nth(idx, nth(2n, pv)), head(dyn), null), dyn);
      } else {
        return cons(null, dyn);
      }
    } else {
      return cons(null, dyn);
    }
  } else if (al_equal(hn, "__xa_future")) {
    const t0 = (pairp(arg_vals) ? xaGtypDeref(head(arg_vals), head(dyn)) : null);
    const _wp = xaGtypChkWorkerPure("future", t0, state, dyn);
    if ((pairp(t0) && al_equal(head(t0), "fn"))) {
      return cons(["g", "future", [xaGtypPrimaryType(nth(2n, t0), head(dyn))]], dyn);
    } else {
      return cons("future", dyn);
    }
  } else {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": xa-try expects a 0-argument thunk, got " + (al_str(xaListLen(nth(1n, xaGtypDeref(head(arg_vals), head(dyn))))) + "-arg function")))));
  }
}

/**
 * `apply-call-val` user/generic/mono function arm: splits into three sub-cases by whether `midx` holds a mono entry,
 * `ghit` is absent (plain concrete signature), or the generic raw-signature path with fresh tmap, lit args, and effect
 * polymorphism.
 */
// local
function xaGtypApcvUser(hn: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown, argc: unknown, ghit: unknown, curfn: unknown, ft2: unknown, st0: unknown, isinf: unknown): unknown {
  const grhit = xaSbGetVal(hn, al_vec_ref(state, 5n));
  const _ph = xaGtypChkPureHoArgs(hn, arg_vals, state, dyn);
  const midx = al_vec_ref(state, 11n);
  const mono = ((al_truthy(ghit) && al_truthy(midx)) ? (midx.get(hn) ?? null) : null);
  if ((!(mono === null))) {
    return xaGtypApcvMono(hn, args_orig, arg_vals, env, state, dyn, argc, grhit, curfn, ft2, st0, isinf, mono);
  } else if ((ghit === null)) {
    return xaGtypApcvPlain(hn, args_orig, arg_vals, env, state, dyn, argc, grhit, curfn, ft2, st0, isinf);
  } else {
    return xaGtypApcvGen(hn, args_orig, arg_vals, env, state, dyn, argc, ghit, grhit, curfn, ft2, st0, isinf, al_vec_ref(state, 5n));
  }
}

/**
 * `apcv-user` sub-case: a monomorphized generic entry `(mono ...)` was precomputed for `(hn, argc)`; checks arg
 * counts/types/strictness and, when the mono carries an exact return, returns it, else falls through to the generic or
 * concrete signature's result.
 */
// local
function xaGtypApcvMono(hn: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown, argc: unknown, grhit: unknown, curfn: unknown, ft2: unknown, st0: unknown, isinf: unknown, mono: unknown): unknown {
  if ((!(argc === al_at(mono, 0n)))) {
    return cons(null, dyn);
  } else {
    const iptypes = al_at(mono, 1n);
    const dyn2 = (
      al_truthy(al_at(mono, 5n))
        ? (() => {
          const dyn2a = xaGtypChkAnyArgs(hn, arg_vals, state, dyn);
          const _sl = (
            al_truthy(al_vec_ref(state, 10n))
              ? xaGtypChkStrictLamArgs(args_orig, iptypes, state, dyn2a)
              : true
          );
          return dyn2a;
        })()
        : (() => {
          const hasc = al_at(mono, 4n);
          const la = (
            al_truthy(hasc)
              ? xaGtypLitArgs(args_orig, arg_vals, iptypes, env, state, dyn, null)
              : cons(arg_vals, dyn)
          );
          const dyn2a = xaGtypChkArgPairs(hn, head(la), iptypes, state, tail(la));
          const _pe = xaGtypStrictPidChkErasure(hn, head(la), iptypes, state, dyn2a);
          const _sl = (
            al_truthy(al_vec_ref(state, 10n))
              ? xaGtypChkStrictLamArgs(args_orig, iptypes, state, dyn2a)
              : true
          );
          if (al_truthy(hasc)) {
            return xaGtypRefineLambdaArgs(hn, args_orig, arg_vals, iptypes, env, state, dyn2a);
          } else {
            return dyn2a;
          }
        })()
    );
    if (al_truthy(al_at(mono, 2n))) {
      return cons(al_at(mono, 3n), dyn2);
    } else if (al_truthy(xaGtypWidenedP(grhit))) {
      return cons(null, dyn2);
    } else if ((!(grhit === null))) {
      const ufr = xaGtypFreshUvsEval(grhit, null, null, null, tail(dyn2));
      const dyn3 = cons(head(dyn2), nth(2n, ufr));
      const r0 = xaGtypResolveEval(nth(0n, ufr), head(dyn3), null);
      return cons(xaGtypEraseCallUvs(r0, [nth(0n, ufr)]), dyn3);
    } else if ((al_truthy(isinf) && al_equal(hn, curfn))) {
      return cons("__err__", dyn2);
    } else {
      const fhit = xaSbGetVal(hn, ft2);
      const rbase = ((fhit === null) ? null : xaGtypNormBase(tail(fhit)));
      const iret = (al_truthy(xaTypStypesGenericP(rbase, st0)) ? null : rbase);
      return cons(xaGtypResolveEval(iret, head(dyn2), null), dyn2);
    }
  }
}

/**
 * `apcv-user` sub-case: no raw-signature for `hn` (`ghit` absent); uses the pre-indexed `fnent` or the `ft2`
 * concrete signature, checks args against `ptypes`, and threads the inferred return (or the generic `grhit` fresh
 * uvar) back.
 */
// local
function xaGtypApcvPlain(hn: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown, argc: unknown, grhit: unknown, curfn: unknown, ft2: unknown, st0: unknown, isinf: unknown): unknown {
  const fnidx = al_vec_ref(state, 12n);
  const fnent = ((fnidx === null) ? null : (fnidx.get(hn) ?? null));
  const fhit = ((!(fnent === null)) ? null : xaSbGetVal(hn, ft2));
  const ptypes = ((!(fnent === null)) ? al_at(fnent, 1n) : ((fhit === null) ? null : xaGtypNormList(head(fhit), null)));
  const hasf = (al_bool((!(fnent === null))) || al_bool((!(fhit === null))));
  const par = ((!(fnent === null)) ? al_at(fnent, 0n) : xaListLen(ptypes));
  const _sl = (
    al_truthy(al_vec_ref(state, 10n))
      ? xaGtypChkStrictLamArgs(args_orig, ptypes, state, dyn)
      : true
  );
  const _nt = xaNtGchkCall(hn, argc, arg_vals, state, dyn);
  const dyn1 = (al_truthy(xaGtypGenPredCallP(hn, argc, state)) ? dyn : ((al_truthy(hasf) && (argc === par) && ((fnent === null) || (al_at(fnent, 4n) === null))) ? (() => {
    const la = (
      ((fnent === null) || al_truthy(al_at(fnent, 3n)))
        ? xaGtypLitArgs(args_orig, arg_vals, ptypes, env, state, dyn, null)
        : cons(arg_vals, dyn)
    );
    const dn = xaGtypChkArgPairs(hn, head(la), ptypes, state, tail(la));
    const _pe = xaGtypStrictPidChkErasure(hn, head(la), ptypes, state, dn);
    return dn;
  })() : (((hasf === null) || (argc === par)) ? xaGtypChkAnyArgs(hn, arg_vals, state, dyn) : dyn)));
  if (al_truthy(xaGtypWidenedP(grhit))) {
    return cons(null, dyn1);
  } else if ((!(grhit === null))) {
    const fr = xaGtypFreshUvsEval(grhit, null, null, null, tail(dyn1));
    const rt = xaGtypResolveEval(nth(0n, fr), head(dyn1), null);
    return cons(rt, cons(head(dyn1), nth(2n, fr)));
  } else if ((al_truthy(isinf) && al_equal(hn, curfn))) {
    return cons("__err__", dyn1);
  } else if ((!(fnent === null))) {
    return cons(al_at(fnent, 2n), dyn1);
  } else {
    const rbase = ((fhit === null) ? null : xaGtypNormBase(tail(fhit)));
    const rt = (al_truthy(xaTypStypesGenericP(rbase, st0)) ? null : rbase);
    return cons(rt, dyn1);
  }
}

/**
 * `apcv-user` sub-case: full generic raw-signature path. Builds a fresh tmap, maps raw params and return through it,
 * threads effect-polymorphic `fneff` substitution, tries a union-fanout when `argc` is 1, and otherwise checks args
 * before computing the return value.
 */
// local
function xaGtypApcvGen(hn: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown, argc: unknown, ghit: unknown, grhit: unknown, curfn: unknown, ft2: unknown, st0: unknown, isinf: unknown, grtbl: unknown): unknown {
  const rawps = head(ghit);
  const rawret = tail(ghit);
  if ((!(al_equal(argc, xaListLen(rawps))))) {
    return cons(null, dyn);
  } else {
    const fhit = xaSbGetVal(hn, ft2);
    const fntps = xaSbGetVal((" ?gfntp:" + hn), st0);
    const fneff = xaSbGetVal((" ?gfneff:" + hn), st0);
    const fr0 = xaGtypFreshFromList(fntps, null, tail(dyn));
    const alltp = xaSbGetVal(" ?all_tparams", st0);
    const fr = xaGtypFreshTmapLoop([rawps, rawret], alltp, head(fr0), tail(fr0), st0);
    const tmap1 = head(fr);
    const dyn1 = cons(head(dyn), tail(fr));
    const iptypes0 = xaGtypRawList(rawps, tmap1, st0, null);
    const iptypes = ((fneff === null) ? iptypes0 : xaGtypInstEffPtypes(iptypes0, fneff, null));
    const la = xaGtypLitArgs(args_orig, arg_vals, iptypes, env, state, dyn1, null);
    const d0 = (al_equal(argc, 1n) ? xaGtypDeref(head(head(la)), head(tail(la))) : null);
    const ucheck = (
      (al_equal(argc, 1n) &&
        al_truthy(xaGtypOrP(d0)) &&
        pairp(nth(1n, d0)) &&
        pairp(tail(nth(1n, d0))) &&
        (xaListLen(nth(1n, d0)) <= xaGtypOrLim()) &&
        (head(xaGtypArgPairsFit(head(la), iptypes, tail(la), 0n)) >= 0n))
        ? xaGtypGenUnionTry(nth(1n, d0), [hn, rawps, rawret, fhit, fntps, fneff, alltp, grhit, isinf, curfn, ft2, st0, grtbl], state, dyn)
        : null
    );
    if ((!(ucheck === null))) {
      return ucheck;
    } else {
      return xaGtypApcvGenCheck(hn, args_orig, arg_vals, env, state, dyn, argc, rawps, rawret, fhit, fneff, tmap1, iptypes0, iptypes, la, grhit, curfn, ft2, st0, isinf, grtbl);
    }
  }
}

/**
 * Finalizes `apcv-gen`: checks args, applies strict-lam/arg refinements, substitutes `fneff` into the return type and
 * through the capability check, and returns either the raw-return projection, a fresh-uvar generic return, or the
 * concrete fn-type return.
 */
// local
function xaGtypApcvGenCheck(hn: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown, argc: unknown, rawps: unknown, rawret: unknown, fhit: unknown, fneff: unknown, tmap1: unknown, iptypes0: unknown, iptypes: unknown, la: unknown, grhit: unknown, curfn: unknown, ft2: unknown, st0: unknown, isinf: unknown, grtbl: unknown): unknown {
  const dyn2a = xaVluChkArgPairsTmap(hn, head(la), iptypes, tmap1, state, tail(la));
  const _pe = xaGtypStrictPidChkErasure(hn, head(la), iptypes, state, dyn2a);
  const _sl = xaGtypChkStrictLamArgs(args_orig, iptypes, state, dyn2a);
  const dyn2b = xaGtypRefineLambdaArgs(hn, args_orig, arg_vals, iptypes, env, state, dyn2a);
  const dyn2 = xaGtypEffTpNoteRef(hn, xaGtypTmapNames(tmap1), tmap1, state, dyn2b);
  const emap = (
    (fneff === null)
      ? null
      : xaGtypBindRetOnly(
        hn,
        rawps,
        fneff,
        st0,
        xaGtypBindEffWork(xaGtypPushEffPairs(iptypes0, arg_vals, null, null), fneff, head(dyn2), null, null)
      )
  );
  const _effok = (
    (fneff === null)
      ? true
      : xaGtypChkCallEffAllowed(
        hn,
        xaGtypEffSubstOne(xaGtypFnCapEff(hn, st0), fneff, emap, sym("subst"), null),
        state
      )
  );
  if ((!(rawret === null))) {
    const rtmap = xaGtypCallRetTmap(hn, tmap1, iptypes, arg_vals, head(dyn2), grtbl);
    const iret0 = xaGtypRawEval(rawret, rtmap, st0, null);
    const iret = ((fneff === null) ? iret0 : xaGtypRwEffEval(iret0, fneff, emap, sym("substt"), null));
    const r0 = xaGtypResolveEval(iret, head(dyn2), null);
    return cons(xaGtypEraseCallUvs(r0, cons(iret, iptypes)), dyn2);
  } else if (al_truthy(xaGtypWidenedP(grhit))) {
    return cons(null, dyn2);
  } else if ((!(grhit === null))) {
    const rtmap = xaGtypCallRetTmap(hn, tmap1, iptypes, arg_vals, head(dyn2), grtbl);
    const ufr = xaGtypFreshUvsEval(grhit, rtmap, null, null, tail(dyn2));
    const dyn3 = cons(head(dyn2), nth(2n, ufr));
    const iret = (
      (fneff === null)
        ? nth(0n, ufr)
        : xaGtypRwEffEval(nth(0n, ufr), fneff, emap, sym("substt"), null)
    );
    const r0 = xaGtypResolveEval(iret, head(dyn3), null);
    return cons(xaGtypEraseCallUvs(r0, [iret]), dyn3);
  } else if ((al_truthy(isinf) && al_equal(hn, curfn))) {
    return cons("__err__", dyn2);
  } else {
    const rbase = ((fhit === null) ? null : xaGtypNormBase(tail(fhit)));
    const iret = (al_truthy(xaTypStypesGenericP(rbase, st0)) ? null : rbase);
    return cons(xaGtypResolveEval(iret, head(dyn2), null), dyn2);
  }
}

/**
 * `apply-call-val` builtin arm: fast monomorphic bi-switch on `(at hn 0)`, then slow-path for `error`, `vec`, `at`,
 * `put`, `vec-make`, packed vectors, higher-order (`map`/`filter`/...), and `eval-bi-poly`-dispatched ops.
 */
// local
function xaGtypApcvBi(hn: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown, argc: unknown): unknown {
  const hn_2 = xaBiName(hn);
  const _dop = xaTrdynBiOpaque(hn_2, arg_vals, state, dyn);
  const _nte = xaNtGchkCall(hn_2, argc, arg_vals, state, dyn);
  const fastBi = (al_truthy(xaNtCastHeadP(hn_2)) ? sym("slow") : xaGtypApcvFastBi(hn_2, argc, arg_vals, state));
  if (al_truthy(xaNtCastHeadP(hn_2))) {
    return cons(xaNtGcastTerm(args_orig, state), dyn);
  } else if ((!(al_eq(fastBi, sym("slow"))))) {
    return cons(fastBi, dyn);
  } else if ((al_equal(hn_2, "error") || al_equal(hn_2, "__xa_contract_fail"))) {
    const _sl = xaGtypChkStrictLamArgs(args_orig, null, state, dyn);
    return cons("__err__", dyn);
  } else if (al_equal(hn_2, "not")) {
    const _sl = xaGtypChkStrictLamArgs(args_orig, null, state, dyn);
    return cons("bool", dyn);
  } else if ((al_equal(hn_2, "vec") ||
    al_equal(hn_2, "__xa_raw_f64_struct") ||
    al_equal(hn_2, "__xa_raw_i64_struct"))) {
    const _sl = xaGtypChkStrictLamArgs(args_orig, null, state, dyn);
    return xaGtypEvalVec(hn_2, args_orig, arg_vals, state, dyn);
  } else if (al_equal(hn_2, "__xa_raw_f64_ref")) {
    return cons("f64", dyn);
  } else if (al_equal(hn_2, "__xa_raw_i64_ref")) {
    return cons("i64", dyn);
  } else if ((al_equal(hn_2, "__xa_plain_vec_p") ||
    al_equal(hn_2, "__xa_raw_f64_struct_p") ||
    al_equal(hn_2, "__xa_raw_i64_struct_p"))) {
    return cons("bool", dyn);
  } else if (((al_equal(hn_2, "vec-ref") || al_equal(hn_2, "at")) && al_equal(argc, 2n))) {
    const _sl = xaGtypChkStrictLamArgs(args_orig, null, state, dyn);
    const dyn1 = (al_equal(hn_2, "at") ? xaGtypChkBiArgs(hn_2, argc, arg_vals, 0n, state, dyn) : dyn);
    return xaGtypEvalVecref(hn_2, args_orig, arg_vals, env, state, dyn1);
  } else if (((al_equal(hn_2, "vec-set") || al_equal(hn_2, "put")) && al_equal(argc, 3n))) {
    const _sl = xaGtypChkStrictLamArgs(
      args_orig,
      xaGtypVecsetStrictExps(args_orig, arg_vals, head(dyn)),
      state,
      dyn
    );
    return xaGtypUpdKeepNeg(
      hn_2,
      tail(arg_vals),
      xaGtypEvalVecset(hn_2, args_orig, arg_vals, state, dyn),
      state
    );
  } else if ((al_equal(hn_2, "vec-make") && al_equal(argc, 2n))) {
    const _sl = xaGtypChkStrictLamArgs(args_orig, null, state, dyn);
    return xaGtypEvalVecMake(args_orig, arg_vals, env, state, dyn);
  } else if (al_truthy(xaVluBiP(hn_2, argc))) {
    const _sl = (al_equal(hn_2, "vec-push") ? true : xaGtypChkStrictLamArgs(args_orig, null, state, dyn));
    return xaVluEvalBi(hn_2, argc, args_orig, arg_vals, env, state, dyn);
  } else if (al_truthy(xaGtypPackedBiP(hn_2, argc))) {
    const _sl = xaGtypChkStrictLamArgs(args_orig, null, state, dyn);
    const pres = xaGtypEvalPackedVecn(hn_2, argc, args_orig, arg_vals, env, state, dyn);
    if ((!(pres === null))) {
      return pres;
    } else {
      const dyn1 = xaGtypChkBiArgs(hn_2, argc, arg_vals, 0n, state, dyn);
      return cons(xaGtypNormBase(xaTypBuiltinRet(hn_2, argc)), dyn1);
    }
  } else {
    return xaGtypApcvBiSlow(hn_2, args_orig, arg_vals, env, state, dyn, argc);
  }
}

/**
 * Fast monomorphic typing lookup for a handful of builtins keyed by `(at hn 0)`; returns the result base type or
 * `'slow` to fall through.
 */
// local
function xaGtypApcvFastBi(hn: unknown, argc: unknown, arg_vals: unknown, state: unknown): unknown {
  if (((al_vec_ref(state, 10n) === null) && (al_len(hn) > 0n))) {
    switch (al_at(hn, 0n)) {
      case 98n:
      {
        if ((al_equal(argc, 2n) && al_equal(hn, "byte"))) {
          const t0 = nth(0n, arg_vals);
          const t1 = nth(1n, arg_vals);
          if ((((t0 === null) || al_equal(t0, "str")) && ((t1 === null) || al_equal(t1, "i64")))) {
            return "i64";
          } else {
            return sym("slow");
          }
        } else {
          return sym("slow");
        }
      }
      case 99n:
      {
        if ((al_equal(argc, 2n) && al_equal(hn, "cat"))) {
          const t0 = nth(0n, arg_vals);
          const t1 = nth(1n, arg_vals);
          if ((((t0 === null) || al_equal(t0, "str")) && ((t1 === null) || al_equal(t1, "str")))) {
            return "str";
          } else {
            return sym("slow");
          }
        } else {
          return sym("slow");
        }
      }
      case 101n:
      {
        if ((al_equal(argc, 2n) && (al_equal(hn, "eq") || al_equal(hn, "equal")))) {
          return xaTrdynEqChk(arg_vals, state, "bool");
        } else {
          return sym("slow");
        }
      }
      case 102n:
      {
        if ((al_equal(argc, 1n) && al_equal(hn, "f64p"))) {
          return "bool";
        } else if ((al_equal(argc, 2n) && (al_len(hn) >= 3n) && (al_at(hn, 1n) === 120n))) {
          const t0 = nth(0n, arg_vals);
          const t1 = nth(1n, arg_vals);
          if ((((t0 === null) || al_equal(t0, "i64")) && ((t1 === null) || al_equal(t1, "i64")))) {
            if (al_truthy(xaStrIn(
              hn,
              "fx+",
              "fx-",
              "fx*",
              "fx/",
              "fxmod",
              "fxand",
              "fxor",
              "fxxor",
              "fxshl",
              "fxshr",
              "fxmulhi"
            ))) {
              return "i64";
            } else if (al_truthy(xaStrIn(hn, "fx=", "fx<", "fx>", "fx<=", "fx>="))) {
              return "bool";
            } else {
              return sym("slow");
            }
          } else {
            return sym("slow");
          }
        } else {
          return sym("slow");
        }
      }
      case 109n:
      {
        if ((al_equal(argc, 1n) && al_equal(hn, "mapp"))) {
          return "bool";
        } else {
          return sym("slow");
        }
      }
      case 110n:
      {
        if ((al_equal(argc, 1n) && (al_equal(hn, "null") || al_equal(hn, "not") || al_equal(hn, "numberp")))) {
          return "bool";
        } else {
          return sym("slow");
        }
      }
      case 112n:
      {
        if ((al_equal(argc, 1n) && al_equal(hn, "pairp"))) {
          return "bool";
        } else {
          return sym("slow");
        }
      }
      case 115n:
      {
        if ((al_equal(argc, 1n) && al_equal(hn, "str"))) {
          return "str";
        } else if ((al_equal(argc, 1n) && (al_equal(hn, "symbolp") || al_equal(hn, "stringp")))) {
          return "bool";
        } else {
          return sym("slow");
        }
      }
      case 118n:
      {
        if ((al_equal(argc, 1n) && al_equal(hn, "vecp"))) {
          return "bool";
        } else {
          return sym("slow");
        }
      }
      default:
      {
        return sym("slow");
      }
    }
  } else {
    return sym("slow");
  }
}

/**
 * `apcv-bi` slow-path fallback: higher-order builtin override, then `eval-bi-poly`-handled polymorphic ops, and
 * finally the generic numeric/comparison/`int` bi result or the declared builtin return.
 */
// local
function xaGtypApcvBiSlow(hn: unknown, args_orig: unknown, arg_vals: unknown, env: unknown, state: unknown, dyn: unknown, argc: unknown): unknown {
  const hores = xaGtypEvalHoBi(hn, argc, args_orig, arg_vals, env, state, dyn);
  if ((!(hores === null))) {
    return hores;
  } else {
    const _sl = xaGtypChkStrictLamArgs(args_orig, null, state, dyn);
    const pres = xaGtypEvalBiPoly(hn, argc, args_orig, arg_vals, state, dyn);
    if ((!(pres === null))) {
      return pres;
    } else {
      const dyn1 = xaGtypChkBiArgs(hn, argc, arg_vals, 0n, state, dyn);
      if ((al_equal(hn, "int") && al_equal(argc, 1n))) {
        const t0 = xaGtypDeref(head(arg_vals), head(dyn1));
        return cons(
          ((al_equal(t0, "f64") || al_equal(t0, "i64")) ? "i64" : ((al_equal(t0, "int") || al_equal(t0, "num")) ? "int" : null)),
          dyn1
        );
      } else if (al_truthy(xaStrIn(hn, "+", "-", "*", "/"))) {
        const dyn2 = xaGtypChkNumOps(hn, arg_vals, state, dyn1);
        return cons(((argc > 0n) ? xaGtypNumResType(arg_vals, head(dyn2), "i64") : "i64"), dyn2);
      } else if ((al_equal(hn, "mod") && al_equal(argc, 2n))) {
        return cons(xaGtypNumResType(tail(arg_vals), head(dyn1), "i64"), dyn1);
      } else if (al_truthy(xaStrIn(hn, "<", "<=", ">", ">=", "="))) {
        const dyn2 = xaGtypChkNumOps(hn, arg_vals, state, dyn1);
        return cons("bool", dyn2);
      } else if (al_truthy(xaStrIn(hn, "assoc", "member"))) {
        return xaGtypUpdKeepNeg(hn, arg_vals, cons(xaGtypNormBase(xaTypBuiltinRet(hn, argc)), dyn1), state);
      } else {
        return cons(xaGtypBiRetType(hn, argc), dyn1);
      }
    }
  }
}

/** Builds `(arm-progn . refined-arm-env)` work items for every `case` clause using `xa-gtyp-case-arm-env`. */
export function xaGtypPushCaseItems(scrut: unknown, cls: unknown, env: unknown, state: unknown, dyn: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return reverse(acc);
  } else {
    const cl = head(cls);
    if (((pairp(cl) === null) || (pairp(tail(cl)) === null))) {
      return xaGtypPushCaseItems(scrut, tail(cls), env, state, dyn, acc);
    } else {
      const aenv = xaGtypCaseArmEnv(scrut, cl, env, state, dyn);
      return xaGtypPushCaseItems(scrut, tail(cls), env, state, dyn, cons(cons(xaMacMkProgn(tail(cl)), aenv), acc));
    }
  }
}

/** Checks whether a `case` form has an `else`/`t` default arm (required to avoid widening its join type to `nil`). */
export function xaGtypCaseHasDefP(cls: unknown, hasdef: unknown): unknown {
  if ((cls === null)) {
    return hasdef;
  } else {
    const cl = head(cls);
    if (((pairp(cl) === null) || (pairp(tail(cl)) === null))) {
      return null;
    } else {
      return xaGtypCaseHasDefP(tail(cls), (al_truthy(hasdef) ? hasdef : xaCaseIsDefHeadP(head(cl))));
    }
  }
}

/** Expected argument type for `mut-bytes-*` builtins at `(argc, idx)`, or `0` (any). */
export function xaTypMutBytesArgType(hn: unknown, argc: unknown, idx: unknown): unknown {
  if ((!(al_truthy(stringEqAt(hn, 0n, "mut-bytes-"))))) {
    return 0n;
  } else if ((al_equal(argc, 1n) && al_equal(hn, "mut-bytes-len"))) {
    return "mut-bytes";
  } else if ((al_equal(argc, 2n) &&
    al_truthy(xaStrIn(hn, "mut-bytes-u8-at", "mut-bytes-u16-at", "mut-bytes-u32-at", "mut-bytes-i64-at")))) {
    if (al_equal(idx, 0n)) {
      return "mut-bytes";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 3n) &&
    al_truthy(xaStrIn(hn, "mut-bytes-set-u8!", "mut-bytes-set-u16!", "mut-bytes-set-u32!")))) {
    if (al_equal(idx, 0n)) {
      return "mut-bytes";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 3n) && al_equal(hn, "mut-bytes-set-i64!"))) {
    if (al_equal(idx, 0n)) {
      return "mut-bytes";
    } else if (al_equal(idx, 1n)) {
      return 1n;
    } else {
      return "int";
    }
  } else if ((al_equal(argc, 4n) && al_equal(hn, "mut-bytes-fill!"))) {
    if (al_equal(idx, 0n)) {
      return "mut-bytes";
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 5n) && al_equal(hn, "mut-bytes-copy-from!"))) {
    if (al_equal(idx, 0n)) {
      return "mut-bytes";
    } else if (al_equal(idx, 2n)) {
      return 0n;
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 6n) && al_equal(hn, "mut-bytes-swizzle4!"))) {
    if (al_equal(idx, 0n)) {
      return "mut-bytes";
    } else if (al_equal(idx, 2n)) {
      return 0n;
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 9n) &&
    al_truthy(xaStrIn(hn, "mut-bytes-color-conv!", "mut-bytes-png-unfilter-row!")))) {
    if (al_equal(idx, 2n)) {
      return "mut-bytes";
    } else if ((al_equal(idx, 4n) || al_equal(idx, 6n))) {
      return 0n;
    } else {
      return 1n;
    }
  } else if ((al_equal(argc, 9n) && al_equal(hn, "mut-bytes-yuv420-to-rgba!"))) {
    if (al_equal(idx, 0n)) {
      return "mut-bytes";
    } else if ((al_equal(idx, 2n) || al_equal(idx, 3n) || al_equal(idx, 4n))) {
      return 0n;
    } else {
      return 1n;
    }
  } else {
    return 0n;
  }
}

/**
 * Tests whether a resolved generic type never holds `nil` at runtime: scalar, string, symbol, slice, pid, packed
 * vector, struct/ADT, function and non-`list` container types; `any`, `bool`, `list`, `(? T)` and variables may.
 */
export function xaGtypNeverNilP(tp: unknown): unknown {
  if (stringp(tp)) {
    return al_or(
      xaTypIsStructP(tp),
      () => al_or(
        xaSymLitP(tp),
        () => xaStrIn(
          tp,
          "i64",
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
        )
      )
    );
  } else if ((pairp(tp) === null)) {
    return null;
  } else if (al_equal(head(tp), "fn")) {
    return true;
  } else if ((al_equal(head(tp), "g") || al_equal(head(tp), "m"))) {
    return (stringp(nth(1n, tp)) && al_bool((!(al_equal(nth(1n, tp), "list")))));
  } else if (al_equal(head(tp), "h")) {
    return al_equal(nth(1n, tp), "vec");
  } else if (al_equal(head(tp), "vn")) {
    return true;
  } else if (al_equal(head(tp), "or")) {
    return xaGtypNeverNilAllP(nth(1n, tp));
  } else {
    return null;
  }
}

/** Tests whether every member of a closed union never holds `nil` at runtime. */
export function xaGtypNeverNilAllP(ms: unknown): unknown {
  if ((ms === null)) {
    return true;
  } else if (al_truthy(xaGtypNeverNilP(head(ms)))) {
    return xaGtypNeverNilAllP(tail(ms));
  } else {
    return null;
  }
}

/**
 * Recognizes a `cond` test naming an unmutated local whose flow-refined generic type never holds `nil`, so the clause
 * always runs (a nullable, `bool` or untyped local keeps the fallthrough).
 */
export function xaGtypCondLocalNeverNilP(test: unknown, env: unknown, state: unknown, subst: unknown): unknown {
  if (((test === null) || (symbolp(test) === null))) {
    return null;
  } else {
    const nm = al_str(test);
    const hit = xaAvlGet(nm, head(env));
    return (
      (!(hit === null))
        ? (
          (xaSbHasP(nm, al_vec_ref(state, 4n)) === null)
            ? xaGtypNeverNilP(xaGtypDeref(tail(hit), subst))
            : null
        )
        : null
    );
  }
}

/**
 * Pushes the paired structural children of `a` and `b` so `xa-gtyp-ja-wash-loop` detects any join-synthesized `"ja"`
 * paired against a negative-obligation member at top level or inside a compound type (including het-vec vs tuple).
 */
// local
function xaGtypJaWashPush(a: unknown, b: unknown, rem: unknown, subst: unknown): unknown {
  if ((pairp(a) && al_equal(head(a), "?") && pairp(b) && al_equal(head(b), "?"))) {
    return cons(cons(nth(1n, a), nth(1n, b)), rem);
  } else if ((pairp(a) && al_equal(head(a), "?"))) {
    return cons(cons(nth(1n, a), b), rem);
  } else if ((pairp(b) && al_equal(head(b), "?"))) {
    return cons(cons(a, nth(1n, b)), rem);
  } else if ((pairp(a) && al_equal(head(a), "u"))) {
    return cons(cons(nth(1n, a), b), cons(cons(nth(2n, a), b), rem));
  } else if ((pairp(b) && al_equal(head(b), "u"))) {
    return cons(cons(a, nth(1n, b)), cons(cons(a, nth(2n, b)), rem));
  } else if (((pairp(a) === null) || (pairp(b) === null))) {
    return rem;
  } else if ((al_truthy(xaGtrecTermP(a)) && al_truthy(xaGtrecTermP(b)))) {
    return xaGtrecClaimPairs(a, b, rem);
  } else if ((al_equal(head(a), "values") &&
    al_equal(head(b), "values") &&
    al_equal(xaListLen(nth(1n, a)), xaListLen(nth(1n, b))))) {
    return xaGtypPushPairs(nth(1n, a), nth(1n, b), rem);
  } else if (((al_equal(head(a), "g") || al_equal(head(a), "m")) &&
    (al_equal(head(b), "g") || al_equal(head(b), "m")) &&
    al_equal(nth(1n, a), nth(1n, b)) &&
    al_equal(xaListLen(nth(2n, a)), xaListLen(nth(2n, b))))) {
    return xaGtypPushPairs(nth(2n, a), nth(2n, b), rem);
  } else if ((al_equal(head(a), "g") &&
    al_equal(head(b), "g") &&
    al_equal(nth(1n, a), "list") &&
    al_equal(xaListLen(nth(2n, a)), 1n) &&
    al_equal(nth(1n, b), "pair") &&
    al_equal(xaListLen(nth(2n, b)), 2n))) {
    const r1 = cons(cons(head(nth(2n, a)), head(nth(2n, b))), rem);
    if (al_equal(xaGtypDeref(nth(1n, nth(2n, b)), subst), "nil")) {
      return r1;
    } else {
      return cons(cons(a, nth(1n, nth(2n, b))), r1);
    }
  } else if ((al_equal(head(a), "g") &&
    al_equal(head(b), "g") &&
    al_equal(nth(1n, a), "pair") &&
    al_equal(xaListLen(nth(2n, a)), 2n) &&
    al_equal(nth(1n, b), "list") &&
    al_equal(xaListLen(nth(2n, b)), 1n))) {
    const r1 = cons(cons(head(nth(2n, a)), head(nth(2n, b))), rem);
    if (al_equal(xaGtypDeref(nth(1n, nth(2n, a)), subst), "nil")) {
      return r1;
    } else {
      return cons(cons(nth(1n, nth(2n, a)), b), r1);
    }
  } else if ((al_equal(head(a), "fn") &&
    al_equal(head(b), "fn") &&
    al_equal(xaListLen(nth(1n, a)), xaListLen(nth(1n, b))))) {
    return cons(cons(nth(2n, a), nth(2n, b)), rem);
  } else if ((al_truthy(xaGtypHetVecSlotsP(a)) &&
    al_truthy(xaGtypHetVecSlotsP(b)) &&
    al_equal(xaListLen(nth(2n, a)), xaListLen(nth(2n, b))))) {
    return xaGtypPushPairs(nth(2n, a), nth(2n, b), rem);
  } else if ((al_truthy(xaGtypHetVecSlotsP(a)) &&
    al_equal(head(b), "g") &&
    al_equal(nth(1n, b), "tuple") &&
    al_equal(xaListLen(nth(2n, a)), xaListLen(nth(2n, b))))) {
    return xaGtypPushPairs(nth(2n, a), nth(2n, b), rem);
  } else if ((al_truthy(xaGtypHetVecSlotsP(b)) &&
    al_equal(head(a), "g") &&
    al_equal(nth(1n, a), "tuple") &&
    al_equal(xaListLen(nth(2n, a)), xaListLen(nth(2n, b))))) {
    return xaGtypPushPairs(nth(2n, a), nth(2n, b), rem);
  } else if ((al_equal(head(a), "g") &&
    al_equal(nth(1n, a), "vec") &&
    pairp(xaNthSafe(3n, a)) &&
    al_equal(head(b), "g") &&
    al_equal(nth(1n, b), "tuple") &&
    al_equal(xaListLen(nth(3n, a)), xaListLen(nth(2n, b))))) {
    return xaGtypPushPairs(nth(3n, a), nth(2n, b), rem);
  } else if ((al_equal(head(b), "g") &&
    al_equal(nth(1n, b), "vec") &&
    pairp(xaNthSafe(3n, b)) &&
    al_equal(head(a), "g") &&
    al_equal(nth(1n, a), "tuple") &&
    al_equal(xaListLen(nth(3n, b)), xaListLen(nth(2n, a))))) {
    return xaGtypPushPairs(nth(2n, a), nth(3n, b), rem);
  } else {
    return rem;
  }
}

/**
 * Worklist worker of `xa-gtyp-ja-wash-p`: true when some paired slot puts a non-explicit `any` (`nil` or `("ja" ...)`)
 * against a type owing a negative effect obligation, so unification must not silently wash that slot; fails closed on overflow.
 */
// local
function xaGtypJaWashLoop(stk: unknown, subst: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const pr = head(stk);
    const a = xaGtypDerefRaw(head(pr), subst);
    const b = xaGtypDerefRaw(tail(pr), subst);
    const rem = tail(stk);
    if ((n > (4n * xaGtypSizeLim()))) {
      return true;
    } else if ((al_truthy(xaGtypEaP(a)) ||
      al_truthy(xaGtypEaP(b)) ||
      al_equal(a, "__err__") ||
      al_equal(b, "__err__"))) {
      return xaGtypJaWashLoop(rem, subst, (n + 1n));
    } else if (((pairp(a) && al_equal(head(a), "eff")) || (pairp(b) && al_equal(head(b), "eff")))) {
      return xaGtypJaWashLoop(rem, subst, (n + 1n));
    } else if ((((a === null) || al_truthy(xaGtypJaP(a))) && al_truthy(xaGtypEffClaimNegP(b, subst)))) {
      return true;
    } else if ((((b === null) || al_truthy(xaGtypJaP(b))) && al_truthy(xaGtypEffClaimNegP(a, subst)))) {
      return true;
    } else if (((a === null) || (b === null) || al_truthy(xaGtypJaP(a)) || al_truthy(xaGtypJaP(b)))) {
      return xaGtypJaWashLoop(rem, subst, (n + 1n));
    } else {
      return xaGtypJaWashLoop(xaGtypJaWashPush(a, b, rem, subst), subst, (n + 1n));
    }
  }
}

/**
 * True when unifying `t1` and `t2` would silently wash a non-explicit `any` (`nil` or `("ja" ...)`) slot into a
 * negative-obligation member at top level or inside a compound type.
 */
export function xaGtypJaWashP(t1: unknown, t2: unknown, subst: unknown): unknown {
  return (
    al_truthy((
      pairp(t1)
        ? true
        : (
          pairp(t2)
            ? true
            : al_or(
              (stringp(t1) ? xaTypIsStructP(t1) : null),
              () => (stringp(t2) ? xaTypIsStructP(t2) : null)
            )
        )
    ))
      ? xaGtypJaWashLoop([cons(t1, t2)], subst, 0n)
      : null
  );
}

/**
 * Finalizes a non-exhaustive `cond`/`case` join `acc`: keeps `(? acc)` when `acc` owes a negative effect obligation so
 * the implicit `nil` fallthrough never widens the obligation away, preserves explicit `("ea")` and join-synthesized
 * provenance `("ja" ...)` for concrete or `"ja"` accumulators, and keeps inferred `nil` for `nil`/`"__err__"`.
 */
export function xaGtypJoinNonexh(acc: unknown, subst: unknown): unknown {
  const d = xaGtypDerefRaw(acc, subst);
  if (al_truthy(xaGtypEaP(d))) {
    return ["ea"];
  } else if (((d === null) || al_equal(d, "__err__"))) {
    return null;
  } else if (al_truthy(xaGtypEffClaimNegP(d, subst))) {
    return xaGtypJoinNilWith(d, true);
  } else {
    return xaGtypMkJa([d, "nil"]);
  }
}

/**
 * Evaluates each reachable `cond` test before refining the environments for its body and fallthrough; `exh` records
 * that a never-`nil` local test already closed the fallthrough, and `tacc` holds pre-joined test-only clause types.
 */
export function xaGtypEvalCond(cls: unknown, env: unknown, arms: unknown, tacc: unknown, kstk: unknown, state: unknown, dyn: unknown, exh: unknown): unknown {
  if ((cls === null)) {
    return xaGtypJoinCondArms(arms, tacc, exh, env, kstk, state, dyn);
  } else if (pairp(head(cls))) {
    return xaGtypEval(head(head(cls)), env, cons([7n, cls, env, arms, exh, tacc], kstk), state, dyn);
  } else {
    return xaGtypEvalCond(tail(cls), env, arms, tacc, kstk, state, dyn, exh);
  }
}

/**
 * Joins the reachable `cond` bodies after the last reachable test, seeding the accumulator with pre-joined
 * test-only clause types `tacc`; a non-exhaustive `cond` finalizes via `xa-gtyp-join-nonexh`.
 */
export function xaGtypJoinCondArms(arms: unknown, tacc: unknown, exhaustive: unknown, env: unknown, kstk: unknown, state: unknown, dyn: unknown): unknown {
  const items = reverse(arms);
  if ((items === null)) {
    return xaGtypCont(
      (al_equal(tacc, "__err__") ? null : (al_truthy(exhaustive) ? tacc : xaGtypJoinNonexh(tacc, head(dyn)))),
      env,
      kstk,
      state,
      dyn
    );
  } else {
    return xaGtypEval(
      head(head(items)),
      tail(head(items)),
      cons([1n, tacc, tail(items), exhaustive], kstk),
      state,
      dyn
    );
  }
}

/** Tail-recursive helper pairing each expression in a list with its active generic type environment. */
export function xaGtypPushPairsEnvLoop<A, B>(xs: readonly A[], env: B, acc: XaCompAnaPairList<A, B>): XaCompAnaPairList<A, B> {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaGtypPushPairsEnvLoop(tail(xs), env, cons(cons(head(xs), env), acc));
  }
}

/** Pairs a list of expressions with `env` for sequential generic type evaluation. */
export function xaGtypPushPairsEnv<A, B>(xs: readonly A[], env: B): XaCompAnaPairList<A, B> {
  return xaGtypPushPairsEnvLoop(xs, env, null);
}

/** Pairs reachable short-circuit operands with flow-sensitive `then` (for `and`) or `else` (for `or`) refinements. */
export function xaGtypShortCircuitItems(args: unknown, truth: unknown, env: unknown, state: unknown, dyn: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const val = head(args);
    const done = cons(cons(val, env), acc);
    const next = xaGtypF64TestEnv(val, truth, env, state, head(dyn));
    if (al_truthy(next)) {
      const nenv = (
        al_truthy(truth)
          ? xaGtypIfThenEnv(val, tail(next), state, dyn)
          : xaGtypIfElseEnv(val, tail(next), state, dyn)
      );
      return xaGtypShortCircuitItems(tail(args), truth, nenv, state, dyn, done);
    } else {
      return reverse(done);
    }
  }
}

/**
 * Explicit-stack scan of tail positions (`if`/`cond`/`case` arms, `let`/`let*`/`progn` bodies) for a literal
 * `lambda`, so a typed `fn` let binding checks such branch lambdas bidirectionally instead of only by unification.
 */
export function xaGtypTailLambdaP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((pairp(e) && symbolp(head(e)) && al_truthy(xaProperListP(e)))) {
      const hn = al_str(head(e));
      const args = tail(e);
      if (al_equal(hn, "lambda")) {
        return true;
      } else if (al_equal(hn, "if")) {
        return xaGtypTailLambdaP((pairp(args) ? xaRevPrepend(tail(args), rem) : rem));
      } else if ((al_equal(hn, "progn") || al_equal(hn, "let") || al_equal(hn, "let*"))) {
        const body = (al_equal(hn, "progn") ? args : (pairp(args) ? tail(args) : null));
        return xaGtypTailLambdaP((pairp(body) ? cons(xaGtypLastElt(body), rem) : rem));
      } else if ((al_equal(hn, "cond") || al_equal(hn, "case"))) {
        return xaGtypTailLambdaP(xaGtypPushClauseTails((al_equal(hn, "case") ? (pairp(args) ? tail(args) : null) : args), rem));
      } else if (al_equal(hn, "or")) {
        return xaGtypTailLambdaP(xaRevPrepend(args, rem));
      } else if (al_equal(hn, "and")) {
        return xaGtypTailLambdaP((pairp(args) ? cons(xaGtypLastElt(args), rem) : rem));
      } else {
        return xaGtypTailLambdaP(rem);
      }
    } else {
      return xaGtypTailLambdaP(rem);
    }
  }
}

/** Returns the last element of a non-empty proper list. */
export function xaGtypLastElt(xs: unknown): unknown {
  if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xaGtypLastElt(tail(xs));
  }
}

/** Pushes the final body expression of every well-formed `cond`/`case` clause onto worklist `rem`. */
export function xaGtypPushClauseTails(cls: unknown, rem: unknown): unknown {
  if ((pairp(cls) === null)) {
    return rem;
  } else if ((pairp(head(cls)) && al_truthy(xaProperListP(head(cls))) && pairp(tail(head(cls))))) {
    return xaGtypPushClauseTails(tail(cls), cons(xaGtypLastElt(tail(head(cls))), rem));
  } else {
    return xaGtypPushClauseTails(tail(cls), rem);
  }
}

/** Evaluates sequence operands without propagating their final type, retaining each work charge. */
export function xaGtypEvalDiscardArgs(args: unknown, env: unknown, kstk: unknown, state: unknown, dyn: unknown): unknown {
  if ((args === null)) {
    return xaGtypCont(null, env, kstk, state, dyn);
  } else {
    return xaGtypEval(
      head(args),
      env,
      cons([4n, xaGtypPushPairsEnv(tail(args), env), null, null], kstk),
      state,
      dyn
    );
  }
}

/**
 * Types `(catch-return body...)` and `(return-val e)` (`hn`): in gradual mode both return `any`, while under
 * `--strict-types` `return-val` returns bottom `"__err__"` (never returns normally) and `catch-return` returns opaque
 * `"__unk__"` so a dynamic `return-val` cannot forge a nominal, typed pid, or scalar return. The escaped value is
 * always checked as an `any` argument (`xa-gtyp-chk-any-args`).
 */
export function xaGtypEvalEscape(hn: unknown, args: unknown, env: unknown, kstk: unknown, state: unknown, dyn: unknown): unknown {
  const ret = (
    al_truthy(al_vec_ref(state, 10n))
      ? (al_equal(hn, "return-val") ? "__err__" : "__unk__")
      : null
  );
  if ((args === null)) {
    return xaGtypCont(ret, env, kstk, state, dyn);
  } else {
    return xaGtypEval(
      head(args),
      env,
      cons([4n, xaGtypPushPairsEnv(tail(args), env), true, [12n, ret, env, hn]], kstk),
      state,
      dyn
    );
  }
}

/**
 * `(accessor type)` spec of an ADT `match` field-read marker `(__xa_uniq nil (vec-ref v i) nil (quote spec))`
 * emitted by `xa-mac-adt-fld-proj`, or nil for any other `__xa_uniq` form (Wave-T18 `__xa_` specs included).
 */
export function xaGtypMfldSpec(args: unknown): unknown {
  if ((pairp(args) &&
    (xaMtyMarkerSpec(args) === null) &&
    (head(args) === null) &&
    pairp(tail(args)) &&
    pairp(tail(tail(args))) &&
    (nth(2n, args) === null) &&
    pairp(tail(tail(tail(args)))) &&
    (tail(tail(tail(tail(args)))) === null))) {
    const q = nth(3n, args);
    if ((pairp(q) &&
      al_equal(head(q), sym("quote")) &&
      pairp(tail(q)) &&
      pairp(nth(1n, q)) &&
      symbolp(head(nth(1n, q))) &&
      pairp(tail(nth(1n, q))) &&
      stringp(nth(1n, nth(1n, q))) &&
      (xaTrdynMspec(args) === null))) {
      return nth(1n, q);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Types an ADT `match` field binder directly against the generated accessor's module signature (`xa-gtyp-apcv-user`),
 * bypassing local lexical shadowing of `acc` because runtime projection lowers to `__xa_b_vec-ref` and never calls
 * the shadowed local. Under `--strict-types`, rigid type parameters evaluate `rhs` directly, while a non-ADT scrutinee
 * or missing accessor binds a fresh opaque rigid type instead of `any`. A matched union holding a newtype over the
 * ADT is refused (`xa-mty-chk-nom-member`): the variant test passes the newtype's erased values too.
 */
export function xaGtypEvalMfld(rhs: unknown, spec: unknown, env: unknown, kstk: unknown, state: unknown, dyn: unknown): unknown {
  const vs = (
    (pairp(rhs) && pairp(tail(rhs)) && symbolp(nth(1n, rhs)) && (!(nth(1n, rhs) === null)))
      ? nth(1n, rhs)
      : null
  );
  const acc = al_str(head(spec));
  const tname = nth(1n, spec);
  const av = ((vs === null) ? null : xaGtypTryAtomVal(vs, head(env)));
  const vt = ((av === null) ? null : xaGtypDeref(tail(av), head(dyn)));
  const adtP = (
    (stringp(vt) && al_equal(vt, ("struct:" + tname))) ||
    (pairp(vt) && (al_equal(head(vt), "g") && al_equal(nth(1n, vt), tname)))
  );
  const strictP = al_vec_ref(state, 10n);
  const _nt = ((al_truthy(adtP) || (vt === null)) ? true : xaMtyChkNomMember(vt, tname, xaMtyCx(state, dyn)));
  if ((al_truthy(strictP) && pairp(vt) && al_equal(head(vt), "tp"))) {
    return xaGtypEval(rhs, env, kstk, state, dyn);
  } else if ((al_truthy(strictP) && (!(vt === null)) && (!al_truthy(adtP)))) {
    const gid = tail(dyn);
    return xaGtypCont(
      ["tp", cons(null, ("#mf:" + al_str(gid)))],
      env,
      kstk,
      state,
      cons(head(dyn), (gid + 1n))
    );
  } else if ((vs === null)) {
    if (al_truthy(strictP)) {
      const gid = tail(dyn);
      return xaGtypCont(
        ["tp", cons(null, ("#mf:" + al_str(gid)))],
        env,
        kstk,
        state,
        cons(head(dyn), (gid + 1n))
      );
    } else {
      return xaGtypCont(null, env, kstk, state, dyn);
    }
  } else {
    const ghit = xaGtypRawSignature(acc, state);
    const res = xaGtypApcvUser(acc, [vs], [(al_truthy(adtP) ? vt : null)], env, state, dyn, 1n, ghit, al_vec_ref(state, 0n), al_vec_ref(state, 2n), al_vec_ref(state, 3n), al_vec_ref(state, 6n));
    if (((kstk === null) && (al_vec_ref(state, 8n) === null))) {
      return res;
    } else {
      return xaGtypCont(head(res), env, kstk, state, tail(res));
    }
  }
}

/**
 * Checks a typed uniqueness/let-annotation wrapper (including bidirectional typed-lambda, effect, and branch checks),
 * preserving parameter static types across contract snapshot wrappers.
 */
export function xaGtypEvalUniq(args: unknown, env: unknown, kstk: unknown, state: unknown, dyn: unknown): unknown {
  if (al_truthy(xaMtyMarkerSpec(args))) {
    return xaMtyEval(xaMtyMarkerSpec(args), args, env, kstk, state, dyn);
  } else if (al_truthy(xaTrdynMspec(args))) {
    return xaTrdynEvalMarker(args, env, kstk, state, dyn);
  } else if (al_truthy(xaGtypMfldSpec(args))) {
    return xaGtypEvalMfld(nth(1n, args), xaGtypMfldSpec(args), env, kstk, state, dyn);
  } else if ((pairp(tail(args)) && pairp(tail(tail(args))) && al_truthy(xaCcCopyTagP(nth(2n, args))))) {
    return xaGtypEval(nth(1n, nth(2n, args)), env, kstk, state, dyn);
  } else if ((pairp(tail(args)) &&
    pairp(tail(tail(args))) &&
    pairp(nth(2n, args)) &&
    al_equal(head(nth(2n, args)), sym("quote")) &&
    pairp(tail(nth(2n, args))))) {
    const rawt = nth(1n, nth(2n, args));
    const declt = xaGtypRawEval(rawt, al_vec_ref(state, 7n), al_vec_ref(state, 3n), null);
    const rhs = nth(1n, args);
    if ((pairp(declt) &&
      al_equal(head(declt), "fn") &&
      pairp(rhs) &&
      symbolp(head(rhs)) &&
      al_equal(al_str(head(rhs)), "lambda") &&
      pairp(tail(rhs)))) {
      const lh = xaParseLambdaHdr(tail(rhs));
      const rawps = nth(0n, lh);
      const hasret = nth(2n, lh);
      const rawret = nth(3n, lh);
      const lbody = nth(4n, lh);
      const fps = nth(1n, declt);
      const fret = nth(2n, declt);
      const deff = xaGtypFnEff(declt);
      if ((!(al_equal(xaListLen(rawps), xaListLen(fps))))) {
        throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": let binding expected " + (xaGtypFmtEval(declt, head(dyn), null) + (", got " + (al_str(xaListLen(rawps)) + "-arg lambda")))))));
      } else {
        const br = xaGtypBindLamExpected(rawps, fps, env, state, dyn);
        const nenv = head(br);
        const dyn0 = tail(br);
        const leff = xaGtypLamEffBody(lbody, nenv, state, head(dyn0));
        const _efchk = (
          ((!(deff === null)) && (!(al_truthy(xaGtypEffSubP(leff, deff)))))
            ? (() => { throw new Error(("Capability error in " + (al_vec_ref(state, 0n) + (": function effect " + (xaGtypFmtEff(leff) + (" exceeds expected " + xaGtypFmtEff(deff))))))); })()
            : true
        );
        const dyn1 = (
          al_truthy(hasret)
            ? (() => {
              const _rv = xaGtypValidateBodyType(rawret, state);
              const dret = xaGtypRawEval(rawret, al_vec_ref(state, 7n), al_vec_ref(state, 3n), null);
              const d1 = xaGtypChkLoop(xaGtypChkPushSeq(lbody, nenv, dret, null), state, dyn0);
              const ur = xaGtypUnifyOne(dret, fret, d1);
              if (al_truthy(head(ur))) {
                return tail(ur);
              } else {
                throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": let binding expected return " + (xaGtypFmtEval(fret, head(d1), null) + (", got " + xaGtypFmtEval(dret, head(d1), null)))))));
              }
            })()
            : xaGtypChkLoop(xaGtypChkPushSeq(lbody, nenv, fret, null), state, dyn0)
        );
        return xaGtypCont(xaGtypResolveEval(declt, head(dyn1), null), env, kstk, state, dyn1);
      }
    } else if ((pairp(declt) && al_equal(head(declt), "fn") && al_truthy(xaGtypTailLambdaP([rhs])))) {
      const dyn1 = xaGtypChkLoop([[rhs, env, declt]], state, dyn);
      return xaGtypCont(xaGtypResolveEval(declt, head(dyn1), null), env, kstk, state, dyn1);
    } else if (((!(declt === null)) &&
      pairp(rhs) &&
      symbolp(head(rhs)) &&
      (xaGtrecTopRecP(declt, head(dyn)) === null) &&
      (al_truthy(xaStrIn(al_str(head(rhs)), "if", "cond", "case", "progn", "let", "let*", "mv-let")) ||
        (al_equal(al_str(head(rhs)), "lambda") &&
          al_truthy((() => {
            const u = xaGtypUnwrapOpt(declt, head(dyn));
            return (pairp(u) && al_equal(head(u), "fn"));
          })())) ||
        (al_equal(al_str(head(rhs)), "vec") &&
          al_truthy((() => {
            const u = xaGtypUnwrapOpt(declt, head(dyn));
            return (pairp(u) && (al_equal(head(u), "g") && al_equal(nth(1n, u), "tuple")));
          })())) ||
        (al_equal(al_str(head(rhs)), "values") && pairp(declt) && al_equal(head(declt), "values"))))) {
      const dyn1 = xaGtypChkLoop([[rhs, env, declt]], state, dyn);
      return xaGtypCont(xaGtypResolveEval(declt, head(dyn1), null), env, kstk, state, dyn1);
    } else {
      return xaGtypEval(rhs, env, cons([11n, declt, env, rhs], kstk), state, dyn);
    }
  } else if (pairp(tail(args))) {
    return xaGtypEval(nth(1n, args), env, kstk, state, dyn);
  } else {
    return xaGtypCont(null, env, kstk, state, dyn);
  }
}

/** Fast zero-frame evaluator for atomic arguments (literals and non-scheme local variables); returns `('ok . typ)` or `nil`. */
export function xaGtypTryAtomVal(e: unknown, lex: unknown): unknown {
  if ((e === null)) {
    return cons(sym("ok"), "nil");
  } else if (f64p(e)) {
    return cons(sym("ok"), "f64");
  } else if (numberp(e)) {
    if (al_truthy(xaFixnumFits(e))) {
      return cons(sym("ok"), "i64");
    } else if (((e >= -9223372036854775808n) && (e <= 9223372036854775807n))) {
      return cons(sym("ok"), "i64b");
    } else {
      return cons(sym("ok"), "int");
    }
  } else if (stringp(e)) {
    return cons(sym("ok"), "str");
  } else if (symbolp(e)) {
    const nm = al_str(e);
    const bh = xaAvlGet(nm, lex);
    if ((!(bh === null))) {
      const typ = tail(bh);
      if ((pairp(typ) && al_equal(head(typ), "poly"))) {
        return null;
      } else if ((typ === null)) {
        return [sym("ok")];
      } else {
        return cons(sym("ok"), typ);
      }
    } else if (al_eq(e, true)) {
      return cons(sym("ok"), "bool");
    } else {
      return null;
    }
  } else if ((pairp(e) === null)) {
    return cons(sym("ok"), null);
  } else {
    return null;
  }
}

