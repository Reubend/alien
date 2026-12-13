// [Alien pure view (ts) | 140 fns, 0 structs | 0 effectful]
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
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

/** Evaluate all expressions in a (decreases ...) tuple into non-negative integer measure term IDs. */
export function xanVcEvalMeasures(decs: unknown, env: unknown, st: unknown, genv: unknown, acc: unknown): unknown {
  if ((decs === null)) {
    return cons(true, cons(reverse(acc), st));
  } else {
    return xanLetOk(
      (r(xanVcEvalMeasureExpr(head(decs), env, st, genv)))(),
      xanVcEvalMeasures(tail(decs), env, tail(r), genv, cons(head(r), acc))
    );
  }
}

/**
 * Build lexicographic strict decrease negated states:
 * Must prove: all cur_j >= 0, all arg_j >= 0, AND (arg_0 < cur_0 \/ (arg_0 = cur_0 /\ arg_1 < cur_1) \/ ...)
 */
export function xanVcProveAllNonneg(ids: unknown, st: unknown, desc: unknown): unknown {
  if ((ids === null)) {
    return cons(true, st);
  } else {
    return xanLetOk(
      (r(xanVcProveLe(st, xanLinVarC(head(ids), -1n), (desc + " >= 0"))))(),
      xanVcProveAllNonneg(tail(ids), r, desc)
    );
  }
}

/**
 * V-06: the compiled `decreases` check traps unless every int measure is >= 0 on entry, so prove that under the
 * requires for recursive and non-recursive functions alike (list/vector lengths and ADT sizes are never negative).
 */
export function xanVcProveEntryMeasures(decs: unknown, env: unknown, st: unknown, genv: unknown, nm: unknown): unknown {
  if ((decs === null)) {
    return cons(true, st);
  } else {
    return xanLetOk(
      (er(xanVcEval(head(decs), env, st, genv, null)))(),
      (
        (!(xanProperListLen(er) === 1n))
          ? cons(null, "decreases measure must be deterministic (single branch)")
          : (() => {
            const b = head(er);
            const id = al_at(b, 0n);
            const k = al_at(b, 1n);
            const s1 = al_at(b, 2n);
            if (al_truthy(xanIntKP(k))) {
              return xanLetOk(
                (s2(xanVcProveLe(s1, xanLinVarC(id, -1n), ("decreases measure >= 0 on entry to " + al_str(nm)))))(),
                xanVcProveEntryMeasures(tail(decs), env, s2, genv, nm)
              );
            } else {
              return xanVcProveEntryMeasures(tail(decs), env, s1, genv, nm);
            }
          })()
      )
    );
  }
}

/** Preserve updated VC and certificate counters from a sub-proof without leaking temporary path hypotheses. */
export function xanStWithCounts(st: unknown, nVc: unknown, nCert: unknown): unknown {
  return [
    al_at(st, 0n),
    al_at(st, 1n),
    al_at(st, 2n),
    al_at(st, 3n),
    al_at(st, 4n),
    al_at(st, 5n),
    nVc,
    nCert,
    xanStEvs(st),
    xanStMode(st)
  ];
}

/**
 * Lex decrease check: cur-ids and arg-ids (non-empty same length).
 * To prove (a0 < c0 \/ (a0 = c0 /\ rest)):
 * Refute (a0 > c0) AND refute (a0 = c0 /\ ~rest), NEVER leaking temporary a0 = c0 into returned state!
 */
export function xanVcProveLexDec(curIds: unknown, argIds: unknown, st: unknown): unknown {
  if ((curIds === null)) {
    return cons(null, "Verification failed: decreases measure did not strictly decrease");
  } else {
    const c0 = head(curIds);
    const a0 = head(argIds);
    return xanLetOk(
      (st1(xanVcProveLe(st, xanLinDiff(a0, c0), "decreases measure <= previous")))(),
      (() => {
        const stEq = xanStAddEqInt(st1, xanLinDiff(a0, c0));
        if ((tail(curIds) === null)) {
          const dr = xanStCheckDead(stEq);
          if (al_eq(head(dr), sym("dead"))) {
            return cons(true, xanStBumpVc(st1, 1n, 1n));
          } else if (al_eq(head(dr), sym("kernel-err"))) {
            return cons(null, tail(dr));
          } else {
            return cons(null, "Verification failed: decreases measure not strictly smaller");
          }
        } else {
          return xanLetOk(
            (r2(xanVcProveLexDec(tail(curIds), tail(argIds), stEq)))(),
            cons(true, xanStWithCounts(st1, al_at(r2, 6n), al_at(r2, 7n)))
          );
        }
      })()
    );
  }
}

/** Collect entry and recursive-call sizeof term IDs for all ADT parameters in fixed parameter order. */
export function xanVcCollectAdtSizes(adtPs: unknown, argIds: unknown, st: unknown, cAcc: unknown, aAcc: unknown): unknown {
  if ((adtPs === null)) {
    return [reverse(cAcc), reverse(aAcc), st];
  } else {
    const p = head(adtPs);
    const pidx = head(p);
    const pvid = tail(p);
    const avid = nth(pidx, argIds);
    const sr1 = xanStSizeof(st, pvid);
    const sr2 = xanStSizeof(tail(sr1), avid);
    return xanVcCollectAdtSizes(tail(adtPs), argIds, tail(sr2), cons(head(sr1), cAcc), cons(head(sr2), aAcc));
  }
}

/**
 * Structural ADT termination: FIXED global lexicographic order over (sizeof(adt_0), ..., sizeof(adt_{k-1})).
 * Every sizeof(t) >= 1 >= 0, so lex order over Nat^k is strictly well-founded across all call sites!
 */
export function xanVcProveAdtDec(adtPs: unknown, argIds: unknown, st: unknown): unknown {
  if ((adtPs === null)) {
    return cons(null, "Verification failed: recursive call requires (decreases ...) or ADT structural param");
  } else {
    const sv = xanVcCollectAdtSizes(adtPs, argIds, st, null, null);
    const cids = al_at(sv, 0n);
    const aids = al_at(sv, 1n);
    const st1 = al_at(sv, 2n);
    return xanVcProveLexDec(cids, aids, st1);
  }
}

/** Return true if any type expression in a list mentions a symbol from tps. */
export function xanTypeListHasTparamP(xs: unknown, tps: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xanTypeHasTparamP(head(xs), tps))) {
    return true;
  } else {
    return xanTypeListHasTparamP(tail(xs), tps);
  }
}

/** Return true if a type expression mentions any function type parameter from tps (recursively). */
export function xanTypeHasTparamP(ty: unknown, tps: unknown): unknown {
  if ((tps === null)) {
    return null;
  } else if (symbolp(ty)) {
    return al_bool((!(member(ty, tps) === null)));
  } else if ((pairp(ty) && al_truthy(xanProperListP(ty)) && symbolp(head(ty)))) {
    const hd = head(ty);
    const s = stringDowncase(al_str(head(ty)));
    if ((al_eq(hd, sym("__xan_nom")) || al_equal(s, "struct"))) {
      return null;
    } else if ((al_equal(s, "fn") &&
      ((xanProperListLen(ty) === 3n) || (xanProperListLen(ty) === 4n)) &&
      al_truthy(xanProperListP(head(tail(ty)))))) {
      return al_or(xanTypeListHasTparamP(head(tail(ty)), tps), () => xanTypeHasTparamP(nth(2n, ty), tps));
    } else {
      return xanTypeListHasTparamP(tail(ty), tps);
    }
  } else {
    return null;
  }
}

/** Apply per-slot utd wrapping to a polymorphic (values ...) return kind for slots mentioning tps. */
export function xanMarkPolyRetList(rawTys: unknown, instKs: unknown, tps: unknown, acc: unknown): unknown {
  if (((rawTys === null) || (instKs === null))) {
    return reverse(acc);
  } else {
    return xanMarkPolyRetList(tail(rawTys), tail(instKs), tps, cons(xanMarkPolyRetKind(head(rawTys), head(instKs), tps), acc));
  }
}

/** Return true if any semantic kind in a list contains an abstract (tparam . sym) kind. */
export function xanKindListHasTparamP(ks: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xanKindHasTparamP(head(ks)))) {
    return true;
  } else {
    return xanKindListHasTparamP(tail(ks));
  }
}

/** Return true if a semantic kind contains an abstract (tparam . sym) kind. */
export function xanKindHasTparamP(k: unknown): unknown {
  if ((!pairp(k))) {
    return null;
  } else if (al_eq(head(k), sym("tparam"))) {
    return true;
  } else if ((al_eq(head(k), sym("utd")) ||
    al_eq(head(k), sym("list")) ||
    al_eq(head(k), sym("vec")) ||
    al_eq(head(k), sym("pvec")) ||
    al_eq(head(k), sym("opt")) ||
    al_eq(head(k), sym("pid")))) {
    return xanKindHasTparamP(tail(k));
  } else if ((al_eq(head(k), sym("tuple")) || al_eq(head(k), sym("values")) || al_eq(head(k), sym("union")))) {
    return xanKindListHasTparamP(tail(k));
  } else if ((al_eq(head(k), sym("map")) || al_eq(head(k), sym("pair")))) {
    return al_or(xanKindHasTparamP(head(tail(k))), () => xanKindHasTparamP(tail(tail(k))));
  } else if (al_eq(head(k), sym("fn"))) {
    return al_or(xanKindListHasTparamP(head(tail(k))), () => xanKindHasTparamP(tail(tail(k))));
  } else if (al_eq(head(k), sym("fn-eff"))) {
    return al_or(xanKindListHasTparamP(head(tail(tail(k)))), () => xanKindHasTparamP(tail(tail(tail(k)))));
  } else if ((al_eq(head(k), sym("struct")) || al_eq(head(k), sym("data")))) {
    return xanKindListHasTparamP(tail(tail(k)));
  } else {
    return null;
  }
}

/** Mark instantiated return kinds (and individual (values ...) slots) mentioning unguarded type parameters as utd (C6). */
export function xanMarkPolyRetKind(rawRt: unknown, instK: unknown, tps: unknown): unknown {
  if ((tps === null)) {
    return instK;
  } else if ((al_truthy(xanValuesKindP(instK)) &&
    pairp(rawRt) &&
    symbolp(head(rawRt)) &&
    al_equal(stringDowncase(al_str(head(rawRt))), "values"))) {
    return cons(sym("values"), xanMarkPolyRetList(tail(rawRt), tail(instK), tps, null));
  } else if ((al_truthy(xanTypeHasTparamP(rawRt, tps)) && (!al_truthy(xanKindHasTparamP(instK))))) {
    return xanUtdKind(instK);
  } else {
    return instK;
  }
}

/**
 * Bind callee params to argument ids/kinds: a guarded scalar/non-bool/non-opt/non-tuple param (gs flag) binds an
 * unvalidated argument with the formal kind; polymorphic, bool, (? T), and tuple params keep their actual kind.
 */
export function xanVcBindCallEnv(pnames: unknown, aids: unknown, aks: unknown, pks: unknown, gs: unknown, env: unknown): unknown {
  if ((pnames === null)) {
    return env;
  } else {
    const ak = head(aks);
    const pk = head(pks);
    const bk = (
      (al_truthy(xanUtdP(ak)) &&
        al_truthy(head(gs)) &&
        (!(pk === null)) &&
        (!al_truthy(xanBoolOrOptBoolP(pk))) &&
        (!al_truthy(xanOptKindP(pk))) &&
        (!al_truthy(xanUnionKindP(pk))) &&
        (!al_truthy(xanTupleKindP(pk))))
        ? pk
        : ak
    );
    return xanVcBindCallEnv(tail(pnames), tail(aids), tail(aks), tail(pks), tail(gs), mapPut(env, head(pnames), cons(head(aids), bk)));
  }
}

/**
 * Per-parameter validation flags of a signature (xan-vc-bind-call-env, xan-vc-guard-int-args): a parameter mentioning a
 * function type parameter is never trusted as its formal kind, since its guard checks only the outer shape.
 */
export function xanSigParamGuards(sig: unknown): unknown {
  const tps = al_at(sig, 8n);
  const ptys = al_at(sig, 9n);
  if ((tps === null)) {
    return xanRepeatKind(xanProperListLen(al_at(sig, 0n)), true, null);
  } else {
    return xanListMap(
      ((pt) => {
        return al_bool((!(al_truthy(xanTypeHasTparamP(pt, tps)))));
      }),
      ptys
    );
  }
}

/**
 * Per-parameter runtime-guard flags of a signature for xan-vc-contract-guard-check: the compiler emits an entry guard for
 * every parameter whose declared type has a checked code (xan-field-type-guarded-p mirrors xa-norm-type-in), so a
 * polymorphic `(list a)`, `(vec a)`, `(G a)`, `(tuple a i64)`, `(map k v)`, `(pair a b)` or `(fn (a) b)` parameter is
 * guarded too; only a bare type parameter, `any`, `bool` and their `(? T)` forms are not.
 */
export function xanSigParamGuardedP(sig: unknown): unknown {
  const tps = al_at(sig, 8n);
  const ptys = al_at(sig, 9n);
  if ((tps === null)) {
    return xanRepeatKind(xanProperListLen(al_at(sig, 0n)), true, null);
  } else {
    return xanListMap(
      ((pt) => {
        return xanFieldTypeGuardedP(pt, tps);
      }),
      ptys
    );
  }
}

/** Does a signature's return type mention any function type parameter (unguarded polymorphic return, C6)? */
export function xanSigRetBareTparamP(sig: unknown): unknown {
  return xanTypeHasTparamP(al_at(sig, 10n), al_at(sig, 8n));
}

/** Trap-event kind of a runtime return/field guard check: fix61 for i64, else the guarded kind's printed form. */
export function xanEvGuardKind(k: unknown): unknown {
  if (al_eq(k, sym("int"))) {
    return sym("fix");
  } else if (al_eq(k, sym("exint"))) {
    return sym("int");
  } else {
    return cons(sym("ret"), formatSexp(k));
  }
}

/**
 * Apply an inlined callee's runtime return guard to its result branches: an unvalidated result of a guarded concrete
 * non-values/non-bool/non-opt/non-tuple kind is validated by the return guard (a trap event); unguarded, values, bool,
 * (? T) and tuple results, and every result inside a contract (mode 'off, where no guard runs), stay utd.
 */
export function xanVcGuardRetBrs(brs: unknown, retK: unknown, guarded: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const k = al_at(b, 1n);
    const effRet = xanUnwrapSingleVal(retK);
    if ((al_truthy(guarded) &&
      (!al_truthy(xanValuesKindP(retK))) &&
      al_truthy(xanUtdP(k)) &&
      (!(al_eq(xanStMode(al_at(b, 2n)), sym("off")))) &&
      (!al_truthy(xanBoolOrOptBoolP(effRet))) &&
      (!al_truthy(xanOptKindP(effRet))) &&
      (!al_truthy(xanUnionKindP(effRet))) &&
      (!al_truthy(xanTupleKindP(effRet))) &&
      al_truthy(xanKindCompatP(tail(k), effRet)))) {
      return xanLetOk(
        (se(xanStEvent(al_at(b, 2n), xanEvGuardKind(effRet), [al_at(b, 0n)])))(),
        xanVcGuardRetBrs(tail(brs), retK, guarded, cons(
          [
            al_at(b, 0n),
            effRet,
            (al_eq(effRet, sym("int")) ? xanStAssumeRange(se, al_at(b, 0n), xanFxMin(), xanFxMax()) : se)
          ],
          acc
        ))
      );
    } else {
      return xanVcGuardRetBrs(tail(brs), retK, guarded, cons(b, acc));
    }
  }
}

/**
 * Verify call argument count and kind compatibility against a function or constructor signature; the callee's
 * or constructor's runtime guard re-validates an unvalidated (utd) argument's top-level shape.
 */
export function xanVcCheckArgKinds(aks: unknown, pkinds: unknown, fnNm: unknown): unknown {
  if (((aks === null) && (pkinds === null))) {
    return cons(true, null);
  } else if (((aks === null) || (pkinds === null))) {
    return xanErrCat("Arity mismatch in call to ", al_str(fnNm));
  } else if ((!(al_truthy(xanKindGuardCompatP(head(aks), head(pkinds), true))))) {
    return cons(
      null,
      ("Type mismatch in call to " + al_str(fnNm) + ": expected " + al_str(head(pkinds)) + ", got " + al_str(head(aks)))
    );
  } else {
    return xanVcCheckArgKinds(tail(aks), tail(pkinds), fnNm);
  }
}

/**
 * Constant vector literals #(...) / (__xa_vec_lit ...) have kind 'vec and exact length n.
 * Elements can be heterogeneous quoted datums, so do NOT assert element types.
 */
export function xanVcEvalVecLit(st: unknown, n: unknown): unknown {
  const ar = xanStAllocFresh(st, [sym("var"), "__vec_lit", sym("vec")]);
  return cons(true, [[head(ar), sym("vec"), xanStAssumeVlen(tail(ar), head(ar), n)]]);
}

/** Evaluate one quoted datum inside a vector literal against an expected tuple slot kind. */
export function xanVcEvalVecLitDatum(el: unknown, ek: unknown, st: unknown): unknown {
  if (numberp(el)) {
    const cr = xanStIntConst(st, el);
    const id = head(cr);
    const s1 = tail(cr);
    if ((!(al_truthy(xanKindCompatP(sym("int"), ek))))) {
      return cons(null, ("Tuple literal element type mismatch: expected " + al_str(ek) + ", got int"));
    } else {
      return xanLetOk(
        (s2(
          (
            (al_eq(ek, sym("int")) || al_truthy(xanKindOptOrUnionHasIntP(ek)))
              ? xanVcProveRange(s1, id, xanFxMin(), xanFxMax(), "tuple literal i64 element fix61")
              : cons(true, s1)
          )
        ))(),
        cons(true, cons(id, s2))
      );
    }
  } else if (stringp(el)) {
    if ((!(al_truthy(xanKindCompatP(sym("str"), ek))))) {
      return cons(null, ("Tuple literal element type mismatch: expected " + al_str(ek) + ", got str"));
    } else {
      const ar = xanStLit(st, el, sym("str"));
      const lr = xanStVlen(tail(ar), head(ar));
      const s2 = xanStAddEqInt(tail(lr), xanLinAdd(xanLinVar(head(lr)), xanLinConst((0n - al_len(el)))));
      return cons(true, cons(head(ar), s2));
    }
  } else if (al_eq(el, true)) {
    if ((!(al_truthy(xanKindCompatP(sym("bool"), ek))))) {
      return cons(null, ("Tuple literal element type mismatch: expected " + al_str(ek) + ", got bool"));
    } else {
      return cons(true, cons(xanStTrueId(), st));
    }
  } else if ((el === null)) {
    if (al_truthy(xanListKindP(ek))) {
      const ar = xanStLit(st, null, ek);
      const lr = xanStVlen(tail(ar), head(ar));
      const s2 = xanStAddEqInt(tail(lr), xanLinVar(head(lr)));
      return cons(true, cons(head(ar), s2));
    } else if (al_truthy(xanOptKindP(ek))) {
      const ar = xanStLit(st, null, ek);
      return cons(true, cons(head(ar), tail(ar)));
    } else if (al_eq(ek, sym("bool"))) {
      return cons(true, cons(xanStFalseId(), st));
    } else {
      return cons(null, ("Tuple literal element type mismatch: expected " + al_str(ek) + ", got nil"));
    }
  } else if (symbolp(el)) {
    if ((!(al_truthy(xanKindCompatP(sym("sym"), ek))))) {
      return cons(null, ("Tuple literal element type mismatch: expected " + al_str(ek) + ", got sym"));
    } else {
      const ar = xanStLit(st, el, sym("sym"));
      return cons(true, cons(head(ar), tail(ar)));
    }
  } else if (vecp(el)) {
    return xanLetOk(
      (brs(xanVcEvalVecLitTyped(st, xanVecToList(el), ek)))(),
      (() => {
        const b = head(brs);
        if ((!(al_truthy(xanKindCompatP(al_at(b, 1n), ek))))) {
          return cons(
            null,
            ("Tuple literal nested vector mismatch: expected " + al_str(ek) + ", got " + al_str(al_at(b, 1n)))
          );
        } else {
          return cons(true, cons(al_at(b, 0n), al_at(b, 2n)));
        }
      })()
    );
  } else {
    return cons(null, "Unsupported datum in tuple vector literal");
  }
}

/** Check all quoted elements of a vector literal against expected tuple element kinds. */
export function xanVcEvalTupleLitElems(els: unknown, eks: unknown, st: unknown, acc: unknown): unknown {
  if (((els === null) && (eks === null))) {
    return cons(true, cons(reverse(acc), st));
  } else if (((els === null) || (eks === null))) {
    return cons(null, "Tuple literal arity mismatch");
  } else {
    return xanLetOk(
      (r(xanVcEvalVecLitDatum(head(els), head(eks), st)))(),
      xanVcEvalTupleLitElems(tail(els), tail(eks), tail(r), cons(head(r), acc))
    );
  }
}

/** Evaluate a vector literal against an optional expected tuple kind, verifying arity and per-slot types. */
export function xanVcEvalVecLitTyped(st: unknown, els: unknown, expK: unknown): unknown {
  const tupK = (al_truthy(xanTupleKindP(expK)) ? expK : ((al_truthy(xanOptKindP(expK)) && al_truthy(xanTupleKindP(tail(expK)))) ? tail(expK) : null));
  if ((tupK === null)) {
    return xanVcEvalVecLit(st, xanProperListLen(els));
  } else {
    const eks = tail(tupK);
    const m = xanProperListLen(eks);
    const n = xanProperListLen(els);
    if ((!(n === m))) {
      return cons(null, ("Tuple literal arity mismatch: expected " + al_str(m) + ", got " + al_str(n)));
    } else {
      return xanLetOk(
        (er(xanVcEvalTupleLitElems(els, eks, st, null)))(),
        (() => {
          const ids = head(er);
          const s1 = tail(er);
          const ar = xanStApp(s1, "tuple", sym("tuple"), ids, tupK);
          const tid = head(ar);
          const s2 = xanStAssumeTupleLen(tail(ar), tid, tupK);
          return cons(true, [[tid, tupK, s2]]);
        })()
      );
    }
  }
}

/** Verify every element kind in a (vec ...) construction fits an expected homogeneous element kind and fix61 bounds. */
export function xanVcCheckVecHomogElems(aids: unknown, aks: unknown, ek: unknown, st: unknown): unknown {
  if ((aids === null)) {
    return cons(true, st);
  } else {
    const aid = head(aids);
    const ak = head(aks);
    if ((!(al_truthy(xanKindGuardCompatP(ak, ek, true))))) {
      return cons(null, ("vec element type mismatch: expected " + al_str(ek) + ", got " + al_str(ak)));
    } else {
      return xanLetOk(
        (s1(
          (
            (al_eq(ak, sym("int")) && (al_eq(ek, sym("int")) || al_truthy(xanKindOptOrUnionHasIntP(ek))))
              ? xanVcProveRange(st, aid, xanFxMin(), xanFxMax(), "vec i64 element fix61")
              : cons(true, st)
          )
        ))(),
        xanVcCheckVecHomogElems(tail(aids), tail(aks), ek, s1)
      );
    }
  }
}

/** Check whether any kind in a list is unvalidated (utd) or invalid for an inferred tuple slot. */
export function xanVcInferTupleKinds(aks: unknown, hasUtd: unknown, acc: unknown): unknown {
  if ((aks === null)) {
    return cons(true, cons(reverse(acc), hasUtd));
  } else {
    const ak = head(aks);
    if ((al_truthy(xanKindHasAnyP(ak)) || al_truthy(xanValuesKindP(ak)))) {
      return cons(null, "vec element has unmodeled/multi-value kind");
    } else {
      return xanVcInferTupleKinds(tail(aks), (al_truthy(hasUtd) ? hasUtd : xanUtdP(ak)), cons(xanStripUtd(ak), acc));
    }
  }
}

/** Prove fix61 bounds on every validated int slot of a constructed tuple. */
export function xanVcProveTupleSlotRanges(aids: unknown, aks: unknown, eks: unknown, st: unknown): unknown {
  if ((aids === null)) {
    return cons(true, st);
  } else {
    const aid = head(aids);
    const ak = head(aks);
    const ek = head(eks);
    return xanLetOk(
      (s1(
        (
          (al_eq(ak, sym("int")) && (al_eq(ek, sym("int")) || al_truthy(xanKindOptOrUnionHasIntP(ek))))
            ? xanVcProveRange(st, aid, xanFxMin(), xanFxMax(), "tuple i64 element fix61")
            : cons(true, st)
        )
      ))(),
      xanVcProveTupleSlotRanges(tail(aids), tail(aks), tail(eks), s1)
    );
  }
}

/** Return true if any semantic kind in a list is unvalidated (utd). */
export function xanAnyUtdP(ks: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xanUtdP(head(ks)))) {
    return true;
  } else {
    return xanAnyUtdP(tail(ks));
  }
}

/** Build symbolic tuple or vector terms across all branches of a (vec e1 ... eN) call. */
export function xanVcEvalVecCtorBrs(brs: unknown, mode: unknown, targetK: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const aids = al_at(b, 0n);
    const aks = al_at(b, 1n);
    const st = al_at(b, 2n);
    const n = xanProperListLen(aids);
    if (al_eq(mode, sym("tuple"))) {
      const eks = tail(targetK);
      return xanLetOk(
        (_tc(xanVcCheckArgKinds(aks, eks, sym("tuple"))))(s1(xanVcProveTupleSlotRanges(aids, aks, eks, st))),
        (() => {
          const ar = xanStApp(xanT12AddUtdFacts(s1, aids, aks), "tuple", sym("tuple"), aids, targetK);
          const tid = head(ar);
          const s2 = xanStAssumeTupleLen(tail(ar), tid, targetK);
          const rk = (al_truthy(xanAnyUtdP(aks)) ? xanUtdKind(targetK) : targetK);
          return xanVcEvalVecCtorBrs(tail(brs), mode, targetK, cons([tid, rk, s2], acc));
        })()
      );
    } else if (al_eq(mode, sym("pvec-typed"))) {
      const ek = tail(targetK);
      return xanLetOk(
        (s1(xanVcCheckVecHomogElems(aids, aks, ek, st)))(),
        (() => {
          const ar = xanStApp(xanT12AddUtdFacts(s1, aids, aks), "vec", sym("vec"), aids, targetK);
          return xanVcEvalVecCtorBrs(tail(brs), mode, targetK, cons([head(ar), targetK, xanStAssumeVlen(tail(ar), head(ar), n)], acc));
        })()
      );
    } else if (al_eq(mode, sym("raw-vec"))) {
      const ar = xanStAllocFresh(st, [sym("var"), "__vec", sym("vec")]);
      return xanVcEvalVecCtorBrs(tail(brs), mode, targetK, cons([head(ar), sym("vec"), xanStAssumeVlen(tail(ar), head(ar), n)], acc));
    } else {
      return xanLetOk(
        (ir(xanVcInferTupleKinds(aks, null, null)))(),
        (() => {
          const eks = head(ir);
          const hasUtd = tail(ir);
          const tupK = cons(sym("tuple"), eks);
          return xanLetOk(
            (s1(xanVcProveTupleSlotRanges(aids, aks, eks, st)))(),
            (() => {
              const ar = xanStApp(xanT12AddUtdFacts(s1, aids, aks), "tuple", sym("tuple"), aids, tupK);
              const tid = head(ar);
              const s2 = xanStAssumeTupleLen(tail(ar), tid, tupK);
              const rk = (al_truthy(hasUtd) ? xanUtdKind(tupK) : tupK);
              return xanVcEvalVecCtorBrs(tail(brs), mode, targetK, cons([tid, rk, s2], acc));
            })()
          );
        })()
      );
    }
  }
}

/** Symbolically evaluate (vec e1 ... eN), validating tuple arity/slots when expected or inferring a tuple/vec kind. */
export function xanVcEvalVecCtor(args: unknown, env: unknown, st: unknown, genv: unknown, expK: unknown): unknown {
  const alen = xanProperListLen(args);
  const innerEk = (al_truthy(xanOptKindP(expK)) ? tail(expK) : expK);
  if (al_truthy(xanTupleKindP(innerEk))) {
    const m = xanProperListLen(tail(innerEk));
    if ((!(alen === m))) {
      return cons(null, ("Tuple arity mismatch: expected " + al_str(m) + " elements, got " + al_str(alen)));
    } else {
      return xanLetOk(
        (ar(xanVcEvalArgsTyped(args, tail(innerEk), env, st, genv)))(),
        xanVcEvalVecCtorBrs(ar, sym("tuple"), innerEk, null)
      );
    }
  } else if ((pairp(innerEk) && al_eq(head(innerEk), sym("vec")))) {
    if (al_truthy(xanT18RefContainerKindP(innerEk))) {
      return xanT18EvalVecCtorRef(args, env, st, genv, innerEk);
    } else {
      return xanLetOk(
        (ar(xanVcEvalArgsTyped(args, xanRepeatKind(alen, tail(innerEk), null), env, st, genv)))(),
        xanVcEvalVecCtorBrs(ar, sym("pvec-typed"), innerEk, null)
      );
    }
  } else if ((al_eq(innerEk, sym("vec")) || (alen === 0n))) {
    return xanLetOk(
      (ar(xanVcEvalArgs(args, env, st, genv)))(),
      xanVcEvalVecCtorBrs(ar, sym("raw-vec"), sym("vec"), null)
    );
  } else {
    return xanLetOk(
      (ar(xanVcEvalArgs(args, env, st, genv)))(),
      xanVcEvalVecCtorBrs(ar, sym("infer"), null, null)
    );
  }
}

/** Peel any synthetic narrowing wrapper (opt-unwrap / union-narrow) to obtain the underlying symbolic root term ID. */
export function xanVcNarrowRootVid(vid: unknown, terms: unknown): unknown {
  if ((!terms.has(vid))) {
    return vid;
  } else {
    const d = (terms.get(vid) ?? null);
    if ((al_eq(al_at(d, 0n), sym("app")) &&
      (al_eq(al_at(d, 1n), sym("opt-unwrap")) ||
        (pairp(al_at(d, 1n)) && al_eq(head(al_at(d, 1n)), sym("union-narrow")))) &&
      pairp(al_at(d, 2n)))) {
      return head(al_at(d, 2n));
    } else {
      return vid;
    }
  }
}

/** Narrow a union or nullable (? T) variable binding under predicate op with branch polarity across (env . state) pairs. */
export function xanVcNarrowVarPredInEsts(sym_2: unknown, op: unknown, polarity: unknown, ests: unknown, acc: unknown): unknown {
  if ((ests === null)) {
    return reverse(acc);
  } else {
    const es = head(ests);
    const env1 = head(es);
    const st1 = tail(es);
    if ((!env1.has(sym_2))) {
      return xanVcNarrowVarPredInEsts(sym_2, op, polarity, tail(ests), cons(es, acc));
    } else {
      const bk = (env1.get(sym_2) ?? null);
      const vid = head(bk);
      const k = tail(bk);
      const wasUtd = xanUtdP(k);
      const baseK = xanStripUtd(k);
      if ((!(al_truthy(xanOptKindP(baseK)) || al_truthy(xanUnionKindP(baseK))))) {
        return xanVcNarrowVarPredInEsts(sym_2, op, polarity, tail(ests), cons(es, acc));
      } else {
        const newK = xanNarrowKindByPred(op, polarity, baseK);
        if (((newK === null) || al_equal(newK, baseK))) {
          return xanVcNarrowVarPredInEsts(sym_2, op, polarity, tail(ests), cons(es, acc));
        } else {
          const effUtd = (al_truthy(wasUtd) ? wasUtd : xanBoolOrOptBoolP(newK));
          const nk = (al_truthy(effUtd) ? xanUtdKind(newK) : newK);
          const rootVid = xanVcNarrowRootVid(vid, al_at(st1, 1n));
          const uidPair = (
            al_eq(newK, sym("null"))
              ? cons(vid, st1)
              : xanStApp(st1, ("union-narrow:" + al_str(newK)), cons(sym("union-narrow"), newK), [rootVid], newK)
          );
          const uid = head(uidPair);
          const s2 = tail(uidPair);
          const s3 = (((!al_truthy(effUtd)) && al_eq(newK, sym("int"))) ? xanStAssumeRange(s2, uid, xanFxMin(), xanFxMax()) : (((!al_truthy(effUtd)) && al_truthy(xanTupleKindP(newK))) ? xanStAssumeTupleLen(s2, uid, newK) : (((!al_truthy(effUtd)) &&
            al_truthy(xanListKindP(newK)) &&
            ((al_eq(op, sym("pairp")) && al_truthy(polarity)) ||
              (al_eq(op, sym("null")) && (!al_truthy(polarity))))) ? (() => {
            const lr = xanStVlen(s2, uid);
            return xanStAddLe(tail(lr), xanLinAdd(xanLinVarC(head(lr), -1n), xanLinConst(1n)));
          })() : (((!al_truthy(effUtd)) &&
            al_truthy(xanListKindP(newK)) &&
            al_eq(op, sym("null")) &&
            al_truthy(polarity)) ? (() => {
            const lr = xanStVlen(s2, uid);
            return xanStAddEqInt(tail(lr), xanLinVar(head(lr)));
          })() : s2))));
          return xanVcNarrowVarPredInEsts(sym_2, op, polarity, tail(ests), cons(cons(mapPut(env1, sym_2, cons(uid, nk)), s3), acc));
        }
      }
    }
  }
}

/**
 * Narrow one `(env . state)` pair under `(fixnump x)`. In the TRUE branch an `int`, `num` or
 * untyped receiver becomes the bounded `i64` kind, carrying the tagged-fixnum range and (when the
 * receiver was already an exact integer) an equality with the value it narrows. The FALSE branch is
 * returned untouched: `(not (fixnump x))` proves nothing about a value that need not be an integer.
 */
export function xanVcNarrowFixnumInEsts(sym_2: unknown, polarity: unknown, ests: unknown, acc: unknown): unknown {
  if ((ests === null)) {
    return reverse(acc);
  } else {
    const es = head(ests);
    const env1 = head(es);
    const st1 = tail(es);
    if (((!al_truthy(polarity)) || (!env1.has(sym_2)))) {
      return xanVcNarrowFixnumInEsts(sym_2, polarity, tail(ests), cons(es, acc));
    } else {
      const bk = (env1.get(sym_2) ?? null);
      const vid = head(bk);
      const k = tail(bk);
      const newK = xanFixnumpTrueKind(k);
      if ((newK === null)) {
        return xanVcNarrowFixnumInEsts(sym_2, polarity, tail(ests), cons(es, acc));
      } else {
        const rootVid = xanVcNarrowRootVid(vid, al_at(st1, 1n));
        const ur = xanStApp(st1, "fixnum-narrow", cons(sym("fixnum-narrow"), newK), [rootVid], newK);
        const uid = head(ur);
        const s2 = xanStAssumeRange(tail(ur), uid, xanFxMin(), xanFxMax());
        const s3 = (
          al_truthy(xanFixnumpIntSrcP(k))
            ? xanStAddEqInt(s2, xanLinAdd(xanLinVar(uid), xanLinVarC(vid, -1n)))
            : s2
        );
        return xanVcNarrowFixnumInEsts(sym_2, polarity, tail(ests), cons(cons(mapPut(env1, sym_2, cons(uid, newK)), s3), acc));
      }
    }
  }
}

/** Fold flow-sensitive narrowing over conjuncts of (and c1 c2 ...). */
export function xanVcNarrowNonnullAnd(cs: unknown, ests: unknown): unknown {
  if ((cs === null)) {
    return ests;
  } else {
    return xanVcNarrowNonnullAnd(tail(cs), xanVcNarrowNonnullEsts(head(cs), true, ests));
  }
}

/** Fold flow-sensitive narrowing over falsy disjuncts of (or c1 c2 ...). */
export function xanVcNarrowNonnullOrFalse(cs: unknown, ests: unknown): unknown {
  if ((cs === null)) {
    return ests;
  } else {
    return xanVcNarrowNonnullOrFalse(tail(cs), xanVcNarrowNonnullEsts(head(cs), null, ests));
  }
}

/** Narrow union (or ...) and nullable (? T) variables in (env . state) pairs under discriminating predicates and boolean connectives. */
export function xanVcNarrowNonnullEsts(condE: unknown, polarity: unknown, ests: unknown): unknown {
  if (((ests === null) ||
    (!pairp(condE)) ||
    (!al_truthy(xanProperListP(condE))) ||
    (!symbolp(head(condE))))) {
    return ests;
  } else {
    const hd = head(condE);
    const args = tail(condE);
    const n = xanProperListLen(args);
    const env0 = head(head(ests));
    if ((al_eq(hd, sym("not")) && (n === 1n) && (!env0.has(sym("not"))))) {
      return xanVcNarrowNonnullEsts(head(args), al_bool((!al_truthy(polarity))), ests);
    } else if ((al_eq(hd, sym("and")) && al_truthy(polarity) && (!env0.has(sym("and"))))) {
      return xanVcNarrowNonnullAnd(args, ests);
    } else if ((al_eq(hd, sym("or")) && (!al_truthy(polarity)) && (!env0.has(sym("or"))))) {
      return xanVcNarrowNonnullOrFalse(args, ests);
    } else if ((al_truthy(xanNarrowPredOpP(hd)) && (n === 1n) && symbolp(head(args)) && (!env0.has(hd)))) {
      if (al_eq(hd, sym("fixnump"))) {
        return xanVcNarrowFixnumInEsts(head(args), polarity, ests, null);
      } else {
        return xanVcNarrowVarPredInEsts(head(args), hd, polarity, ests, null);
      }
    } else if (((al_eq(hd, sym("eq")) || al_eq(hd, sym("equal"))) && (n === 2n) && (!env0.has(hd)))) {
      return xanT12NarrowSymEqEsts(head(args), head(tail(args)), polarity, ests, null);
    } else {
      return ests;
    }
  }
}

/** Return true if any kind in a list is a multi-value (values ...) kind (nested values are forbidden). */
export function xanVcHasValuesKindP(ks: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xanValuesKindP(head(ks)))) {
    return true;
  } else {
    return xanVcHasValuesKindP(tail(ks));
  }
}

/** Ensure every branch produced by a 1-arg (values e) wrapper is a single value (never forwarding multi-value (values ...)). */
export function xanVcCheckSingleValueBrs(brs: unknown): unknown {
  if ((brs === null)) {
    return cons(true, null);
  } else if (al_truthy(xanValuesKindP(al_at(head(brs), 1n)))) {
    return cons(null, "Nested multi-value (values ...) cannot be wrapped inside 1-arg (values ...)");
  } else {
    return xanVcCheckSingleValueBrs(tail(brs));
  }
}

/** Pack evaluated multi-arg (values e1 ... eN) branches into symbolic (app 'values aids (values k1 ... kN)) terms. */
export function xanVcEvalValuesBrs(brs: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const aids = al_at(b, 0n);
    const aks = al_at(b, 1n);
    const st = al_at(b, 2n);
    if (al_truthy(xanVcHasValuesKindP(aks))) {
      return cons(null, "Nested (values ...) is not allowed inside (values ...)");
    } else {
      const vk = cons(sym("values"), aks);
      const ar = xanStApp(st, "values", sym("values"), aids, vk);
      return xanVcEvalValuesBrs(tail(brs), cons([head(ar), vk, tail(ar)], acc));
    }
  }
}

/** Resolve typed bind/mv-let binder specs into expected kinds (nil for bare binders), rejecting unique '!' and future. */
export function xanVcResolveBindSpecs(pspecs: unknown, genv: unknown, ctx: unknown, acc: unknown): unknown {
  if ((pspecs === null)) {
    return cons(true, reverse(acc));
  } else {
    const sp = head(pspecs);
    if ((!(al_truthy(al_at(sp, 1n))))) {
      return xanVcResolveBindSpecs(tail(pspecs), genv, ctx, cons(null, acc));
    } else {
      return xanLetOk(
        (rk(xanVcResolveLocalKind(al_at(sp, 2n), genv, null, (ctx + " binder '" + al_str(al_at(sp, 0n)) + "'"))))(),
        (
          al_truthy(xanTypeIsUniqueP(head(rk)))
            ? cons(null, ("Unique '!' type is forbidden in " + ctx + " binder '" + al_str(al_at(sp, 0n)) + "'"))
            : xanVcResolveBindSpecs(tail(pspecs), genv, ctx, cons(tail(rk), acc))
        )
      );
    }
  }
}

/** Return true if every entry in a binder-kind list carries an explicit resolved kind. */
export function xanVcAllNonnullP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((head(xs) === null)) {
    return null;
  } else {
    return xanVcAllNonnullP(tail(xs));
  }
}

/**
 * Project opaque multi-value return slots into deterministic (val-slot i) symbolic terms, preserving utd/bool/opt-bool.
 * Inside a contract (mode 'off) the producing call never runs, so no slot inherits the callee's verified fix61/tuple
 * facts: each slot is an unvalidated term (an actual bind of the same call in a body hash-conses to that term and adds
 * its facts there).
 */
export function xanVcProjectValSlots(vid: unknown, slotKs: unknown, idx: unknown, st: unknown, idsAcc: unknown, ksAcc: unknown): unknown {
  if ((slotKs === null)) {
    return [reverse(idsAcc), reverse(ksAcc), st];
  } else {
    const sk = head(slotKs);
    const baseSk = xanStripUtd(sk);
    const inContract = al_eq(xanStMode(st), sym("off"));
    const bk = (al_truthy(xanUtdP(sk)) ? sk : (al_truthy(inContract) ? xanUtdKind(baseSk) : (al_truthy(xanBoolOrOptBoolP(sk)) ? xanUtdKind(sk) : sk)));
    const ar = xanStApp(st, ("val-slot:" + al_str(idx)), cons(sym("val-slot"), idx), [vid], baseSk);
    const sid = head(ar);
    const s1 = tail(ar);
    const s2 = (al_truthy(inContract) ? s1 : (al_eq(bk, sym("int")) ? xanStAssumeRange(s1, sid, xanFxMin(), xanFxMax()) : (al_truthy(xanTupleKindP(bk)) ? xanStAssumeTupleLen(s1, sid, bk) : s1)));
    return xanVcProjectValSlots(vid, tail(slotKs), al_wrap((idx + 1n)), s2, cons(sid, idsAcc), cons(bk, ksAcc));
  }
}

/** Bind extracted multi-value slot terms into env while checking explicit binder type annotations and fix61 bounds. */
export function xanVcBindOneSlotList(names: unknown, bks: unknown, slotIds: unknown, slotKs: unknown, env: unknown, st: unknown, ctx: unknown): unknown {
  if (((names === null) && (slotIds === null))) {
    return cons(true, cons(env, st));
  } else if (((names === null) || (slotIds === null))) {
    return cons(null, ("Arity mismatch in " + ctx));
  } else {
    const nm = head(names);
    const bk = head(bks);
    const sid = head(slotIds);
    const sk = head(slotKs);
    if ((bk === null)) {
      return xanVcBindOneSlotList(tail(names), tail(bks), tail(slotIds), tail(slotKs), mapPut(env, nm, cons(sid, sk)), st, ctx);
    } else if ((!(al_truthy(xanKindGuardCompatP(sk, bk, true))))) {
      return cons(
        null,
        ("Type mismatch in " + ctx + " for binder '" + al_str(nm) + "': expected " + al_str(bk) + ", got " + al_str(sk))
      );
    } else {
      return xanLetOk(
        (s1(
          (
            (al_eq(sk, sym("int")) && (al_eq(bk, sym("int")) || al_truthy(xanKindOptOrUnionHasIntP(bk))))
              ? xanVcProveRange(st, sid, xanFxMin(), xanFxMax(), (ctx + " i64 binder fix61"))
              : cons(true, st)
          )
        ))(),
        (() => {
          const boundK = ((al_eq(bk, sym("exint")) || al_eq(bk, sym("num"))) ? (al_truthy(xanUtdP(sk)) ? cons(sym("utd"), bk) : bk) : (al_truthy(xanUtdP(sk)) ? sk : ((al_truthy(xanOptKindP(bk)) || al_truthy(xanUnionKindP(bk))) ? bk : (al_eq(bk, sym("bool")) ? (al_eq(sk, sym("null")) ? sym("bool") : sk) : sk))));
          return xanVcBindOneSlotList(tail(names), tail(bks), tail(slotIds), tail(slotKs), mapPut(env, nm, cons(sid, boundK)), s1, ctx);
        })()
      );
    }
  }
}

/** Convert direct (values ...) producer arg branches into bound (env . state) pairs for bind/mv-let. */
export function xanVcBindFromArgBrs(names: unknown, bks: unknown, abrs: unknown, env: unknown, ctx: unknown, acc: unknown): unknown {
  if ((abrs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(abrs);
    return xanLetOk(
      (es(xanVcBindOneSlotList(names, bks, al_at(b, 0n), al_at(b, 1n), env, al_at(b, 2n), ctx)))(),
      xanVcBindFromArgBrs(names, bks, tail(abrs), env, ctx, cons(es, acc))
    );
  }
}

/** Convert general producer evaluation branches into bound (env . state) pairs for bind/mv-let. */
export function xanVcBindFromProdBrs(names: unknown, bks: unknown, pbrs: unknown, env: unknown, ctx: unknown, acc: unknown): unknown {
  if ((pbrs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(pbrs);
    const pid = al_at(b, 0n);
    const pk = al_at(b, 1n);
    const st = al_at(b, 2n);
    const pd = ((al_at(st, 1n)).get(pid) ?? null);
    const pv = ((al_eq(al_at(pd, 0n), sym("app")) &&
      al_eq(al_at(pd, 1n), sym("values")) &&
      al_truthy(xanValuesKindP(pk))) ? [al_at(pd, 2n), tail(pk), st] : (al_truthy(xanValuesKindP(pk)) ? xanVcProjectValSlots(pid, tail(pk), 0n, st, null, null) : [[pid], [pk], st]));
    return xanLetOk(
      (es(xanVcBindOneSlotList(names, bks, al_at(pv, 0n), al_at(pv, 1n), env, al_at(pv, 2n), ctx)))(),
      xanVcBindFromProdBrs(names, bks, tail(pbrs), env, ctx, cons(es, acc))
    );
  }
}

/** Symbolically evaluate (bind specs prod body...) and (mv-let specs prod body...) with full (values ...) propagation. */
export function xanVcEvalBind(hd: unknown, args: unknown, env: unknown, st: unknown, genv: unknown, expK: unknown): unknown {
  if ((xanProperListLen(args) < 3n)) {
    return xanErrCat("Malformed ", al_str(hd));
  } else {
    const ctx = al_str(hd);
    const rawSpecs = nth(0n, args);
    const prod = nth(1n, args);
    const body = tail(tail(args));
    return xanLetOk(
      (bv(xanParseBindSpecs(rawSpecs, ctx)))(bks(xanVcResolveBindSpecs(al_at(bv, 1n), genv, ctx, null))),
      (() => {
        const names = al_at(bv, 0n);
        const nb = xanProperListLen(names);
        if ((pairp(prod) && al_truthy(xanProperListP(prod)) && al_eq(head(prod), sym("values")))) {
          if ((!(xanProperListLen(tail(prod)) === nb))) {
            return cons(
              null,
              ("Arity mismatch in " + ctx + ": expected " + al_str(nb) + " value(s), got " + al_str(xanProperListLen(tail(prod))))
            );
          } else {
            return xanLetOk(
              (abrs(xanVcEvalArgsTyped(tail(prod), bks, env, st, genv)))(ests(xanVcBindFromArgBrs(names, bks, abrs, env, ctx, null))),
              xanVcEvalOverEsts(body, ests, genv, expK, null)
            );
          }
        } else {
          const prodEk = (al_truthy(xanVcAllNonnullP(bks)) ? ((nb === 1n) ? head(bks) : cons(sym("values"), bks)) : null);
          return xanLetOk(
            (pbrs(xanVcEval(prod, env, st, genv, prodEk)))(ests(xanVcBindFromProdBrs(names, bks, pbrs, env, ctx, null))),
            xanVcEvalOverEsts(body, ests, genv, expK, null)
          );
        }
      })()
    );
  }
}

/**
 * Resolve mixed bare/typed lambda parameter specs against optional expected fn parameter kinds, rejecting unique '!'.
 * Returns `(cons t (cons fn-pkinds env-pkinds))`: unannotated params emit zero AOT entry guard, so `env-pkinds` binds them as unvalidated (`utd`).
 */
export function xanVcResolveLambdaParams(pspecs: unknown, expPks: unknown, genv: unknown, fnAcc: unknown, envAcc: unknown): unknown {
  if ((pspecs === null)) {
    return cons(true, cons(reverse(fnAcc), reverse(envAcc)));
  } else {
    const sp = head(pspecs);
    const epk = (pairp(expPks) ? head(expPks) : null);
    const nextEpks = (pairp(expPks) ? tail(expPks) : null);
    if (al_truthy(al_at(sp, 1n))) {
      return xanLetOk(
        (rk(
          xanVcResolveLocalKind(
            al_at(sp, 2n),
            genv,
            null,
            ("lambda parameter '" + al_str(al_at(sp, 0n)) + "'")
          )
        ))(),
        (
          al_truthy(xanTypeIsUniqueP(head(rk)))
            ? cons(null, ("Unique '!' type is forbidden in lambda parameter '" + al_str(al_at(sp, 0n)) + "'"))
            : xanVcResolveLambdaParams(tail(pspecs), nextEpks, genv, cons(tail(rk), fnAcc), cons(tail(rk), envAcc))
        )
      );
    } else {
      const fk = ((epk === null) ? sym("any") : epk);
      const ek = ((epk === null) ? sym("any") : xanUtdKind(epk));
      return xanVcResolveLambdaParams(tail(pspecs), nextEpks, genv, cons(fk, fnAcc), cons(ek, envAcc));
    }
  }
}

/** Return per-parameter runtime-guard booleans for lambda specs (t only for explicitly annotated ((x T)) params). */
export function xanVcLambdaParamGuards(pspecs: unknown, acc: unknown): unknown {
  if ((pspecs === null)) {
    return reverse(acc);
  } else {
    return xanVcLambdaParamGuards(tail(pspecs), cons(al_bool((!(al_at(head(pspecs), 1n) === null))), acc));
  }
}

/**
 * Validate one exit branch against an expected return kind (handling 1-arg/multi-arg values, (? i64), utd, and fix61).
 * `guarded-ret-p` is true only when AOT emits a runtime return guard (`def` non-`values` return or `lambda` with explicit
 * `-> RetType`); without it an unvalidated (utd) result is rejected instead of being promoted.
 * True when `body` is a synthesized erased bool-newtype identity helper `((__xan_nt_bool_id x))`.
 */
// local
function xanVcBoolNtIdBodyP(body: unknown): boolean {
  return (
    pairp(body) &&
    (
      al_bool((tail(body) === null)) &&
      (pairp(head(body)) && al_eq(head(head(body)), sym("__xan_nt_bool_id")))
    )
  );
}

/** Check return-value compatibility, runtime return-guard trap events, and fix61 bounds against `ret-k`. */
export function xanVcCheckRetValueEx(rid: unknown, rk: unknown, retK: unknown, guardedRetP: unknown, allowBoolId: unknown, st: unknown, nm: unknown): unknown {
  const effRet = xanUnwrapSingleVal(retK);
  const effRk = xanUnwrapSingleVal(rk);
  if (((guardedRetP === null) &&
    (al_truthy(xanUtdP(effRk)) ||
      (al_truthy(xanValuesKindP(effRk)) && al_truthy(xanAnyUtdP(tail(effRk))))))) {
    return cons(
      null,
      ("Unvalidated value cannot be returned across unguarded return in " + nm + ": " + al_str(rk))
    );
  } else if ((!(al_truthy(xanKindGuardCompatP(effRk, effRet, (al_truthy(allowBoolId) ? xanBoolOrOptBoolP(effRet) : null)))))) {
    return cons(null, ("Return type mismatch in " + nm + ": expected " + al_str(retK) + ", got " + al_str(rk)));
  } else if ((al_truthy(xanValuesKindP(effRet)) && al_truthy(xanValuesKindP(effRk)))) {
    const rd = ((al_at(st, 1n)).get(rid) ?? null);
    if ((al_eq(al_at(rd, 0n), sym("app")) && al_eq(al_at(rd, 1n), sym("values")))) {
      return xanVcCheckValuesRetRanges(al_at(rd, 2n), tail(effRk), tail(effRet), guardedRetP, st, nm);
    } else if (((guardedRetP === null) && al_truthy(xanAnyUtdP(tail(effRk))))) {
      return cons(null, ("Unvalidated value cannot be returned in unguarded (values ...) in " + nm));
    } else if (al_truthy(guardedRetP)) {
      const pv = xanVcProjectValSlots(rid, tail(effRk), 0n, st, null, null);
      return xanVcCheckValuesRetRanges(al_at(pv, 0n), al_at(pv, 1n), tail(effRet), guardedRetP, al_at(pv, 2n), nm);
    } else {
      return cons(true, st);
    }
  } else if (al_truthy(xanKindOptOrUnionHasIntP(effRet))) {
    if (al_eq(effRk, sym("int"))) {
      return xanVcProveRange(st, rid, xanFxMin(), xanFxMax(), ("return " + al_str(effRet) + " fix61 in " + nm));
    } else if (al_truthy(xanUtdP(effRk))) {
      return cons(null, ("Unvalidated value cannot be returned as " + al_str(effRet) + " in " + nm));
    } else {
      return cons(true, st);
    }
  } else if (((guardedRetP === null) && al_truthy(xanUtdP(effRk)) && (!al_truthy(xanBoolOrOptBoolP(effRet))))) {
    return cons(null, ("Unvalidated value cannot be returned without runtime return guard in " + nm));
  } else if ((!(al_eq(effRet, sym("int"))))) {
    if ((al_truthy(guardedRetP) && al_truthy(xanUtdP(effRk)) && (!al_truthy(xanBoolOrOptBoolP(effRet))))) {
      return xanStEvent(st, xanEvGuardKind(effRet), [rid]);
    } else {
      return cons(true, st);
    }
  } else if (al_truthy(xanUtdP(effRk))) {
    if (al_truthy(guardedRetP)) {
      return xanLetOk(
        (se(xanStEvent(st, sym("fix"), [rid])))(),
        cons(true, xanStAssumeRange(se, rid, xanFxMin(), xanFxMax()))
      );
    } else {
      return cons(null, ("Unvalidated value cannot be returned across unguarded i64 return in " + nm));
    }
  } else {
    return xanVcProveRange(st, rid, xanFxMin(), xanFxMax(), ("return i64 fix61 in " + nm));
  }
}

/** Wrapper preserving the 6-argument `xan-vc-check-ret-value` signature with `allow-bool-id = nil`. */
export function xanVcCheckRetValue(rid: unknown, rk: unknown, retK: unknown, guardedRetP: unknown, st: unknown, nm: unknown): unknown {
  return xanVcCheckRetValueEx(rid, rk, retK, guardedRetP, null, st, nm);
}

/** Verify all exit branches of a lambda body against an explicit or inferred return kind, utd soundness, and fix61 bounds. */
export function xanVcCheckLambdaBrs(brs: unknown, retK: unknown, hasRet: unknown, infK: unknown, vcAcc: unknown, certAcc: unknown): unknown {
  if ((brs === null)) {
    if ((infK === null)) {
      return cons(null, "Lambda body produced no reachable branches");
    } else {
      return cons(true, [infK, vcAcc, certAcc]);
    }
  } else {
    const b = head(brs);
    const rid = al_at(b, 0n);
    const rk = al_at(b, 1n);
    const st = al_at(b, 2n);
    if ((!(retK === null))) {
      return xanLetOk(
        (stR(xanVcCheckRetValue(rid, rk, retK, hasRet, st, "lambda")))(),
        xanVcCheckLambdaBrs(tail(brs), retK, hasRet, retK, al_wrap((vcAcc + al_at(stR, 6n))), al_wrap((certAcc + al_at(stR, 7n))))
      );
    } else {
      const effRk = xanUnwrapSingleVal(rk);
      if ((al_truthy(xanUtdP(effRk)) ||
        (al_truthy(xanValuesKindP(effRk)) && al_truthy(xanAnyUtdP(tail(effRk)))))) {
        return cons(null, ("Unvalidated value cannot be returned from unannotated lambda: " + al_str(rk)));
      } else {
        const nextK = ((infK === null) ? effRk : (al_truthy(xanKindCompatP(effRk, infK)) ? infK : (al_truthy(xanKindCompatP(infK, effRk)) ? effRk : null)));
        if (((nextK === null) || al_truthy(xanKindHasAnyP(nextK)))) {
          return cons(
            null,
            ("Lambda branches have incompatible or unmodeled return types: " + al_str(infK) + " vs " + al_str(rk))
          );
        } else {
          return xanLetOk(
            (stR(xanVcCheckRetValue(rid, effRk, nextK, null, st, "lambda")))(),
            xanVcCheckLambdaBrs(tail(brs), null, null, nextK, al_wrap((vcAcc + al_at(stR, 6n))), al_wrap((certAcc + al_at(stR, 7n))))
          );
        }
      }
    }
  }
}

/** Symbolically verify (lambda params [-> RetType] body...) and return a pure fn-typed term without leaking inner hyps. */
export function xanVcEvalLambda(expr: unknown, env: unknown, st: unknown, genv: unknown, expK: unknown): unknown {
  return xanLetOk(
    (lv(xanSplitLambda(expr, "verified function")))(),
    (
      al_truthy(al_at(lv, 6n))
        ? cons(
          null,
          "Verification error: variadic &rest lambda is not modeled in verified pure code (fails closed)"
        )
        : (() => {
          const pnames = al_at(lv, 0n);
          const pspecs = al_at(lv, 1n);
          const hasRet = al_at(lv, 3n);
          const rawRet = al_at(lv, 4n);
          const body = al_at(lv, 5n);
          const np = xanProperListLen(pnames);
          const pguards = xanVcLambdaParamGuards(pspecs, null);
          const innerEk = (al_truthy(xanOptKindP(expK)) ? tail(expK) : expK);
          const ekBody = ((pairp(innerEk) && al_eq(head(innerEk), sym("fn"))) ? tail(innerEk) : ((pairp(innerEk) && al_eq(head(innerEk), sym("fn-eff"))) ? tail(tail(innerEk)) : null));
          const expPks = ((pairp(ekBody) && (xanProperListLen(head(ekBody)) === np)) ? head(ekBody) : null);
          const expRk = (pairp(ekBody) ? tail(ekBody) : null);
          return xanLetOk(
            (pkPair(xanVcResolveLambdaParams(pspecs, expPks, genv, null, null)))(
              retK(
                (
                  al_truthy(hasRet)
                    ? xanLetOk(
                      (rk(xanVcResolveLocalKind(rawRet, genv, true, "lambda return type")))(),
                      (
                        al_truthy(xanTypeIsUniqueP(head(rk)))
                          ? cons(null, ("Unique '!' type is forbidden in lambda return type: " + al_str(head(rk))))
                          : cons(true, tail(rk))
                      )
                    )
                    : cons(true, expRk)
                )
              )
            ),
            (() => {
              const pkinds = head(pkPair);
              const envPkinds = tail(pkPair);
              const baseVc = al_at(st, 6n);
              const baseCert = al_at(st, 7n);
              const stIn = xanStWithEvs(xanStWithCounts(st, 0n, 0n), null, null);
              const pv = xanVcAllocParamsG(pnames, envPkinds, pguards, 0n, stIn, env, null, null, true);
              const st1 = al_at(pv, 0n);
              const lamEnv = al_at(pv, 1n);
              const gLam = xanGeForLambda(genv);
              return xanLetOk(
                (brs(xanVcEvalProgn(body, lamEnv, st1, gLam, retK)))(chk(xanVcCheckLambdaBrs(brs, retK, hasRet, null, 0n, 0n))),
                (() => {
                  const finalRk = al_at(chk, 0n);
                  const fnK = cons(sym("fn"), cons(pkinds, finalRk));
                  const stCnt = xanStWithCounts(st, al_wrap((baseVc + al_at(chk, 1n))), al_wrap((baseCert + al_at(chk, 2n))));
                  const lamDesc = [pnames, pkinds, pguards, hasRet, finalRk, body, env];
                  const ar = xanStAllocFresh(stCnt, [sym("var"), "__lambda", xanT12TermKindView(fnK), lamDesc]);
                  return cons(true, [[head(ar), fnK, tail(ar)]]);
                })()
              );
            })()
          );
        })()
    )
  );
}

/** Partition symbolic `or` operand branches into truthy short-circuit results and falsy continuation states. */
export function xanVcEvalOrSplitBrs(brs: unknown, tbrAcc: unknown, fstAcc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, cons(reverse(tbrAcc), reverse(fstAcc)));
  } else {
    const b = head(brs);
    const vid = al_at(b, 0n);
    const k = al_at(b, 1n);
    const s1 = al_at(b, 2n);
    if ((!al_truthy(xanBoolishKindP(k)))) {
      return xanErrCat("Expected bool operand in value-position 'or', got ", al_str(k));
    } else {
      return xanLetOk(
        (tPr(xanVcPruneStates([xanStAddTne(s1, vid, xanStFalseId())], null)))(fPr(xanVcPruneStates([xanStAddTeq(s1, vid, xanStFalseId())], null))),
        (() => {
          const tbrs = xanVcStsToBrs(tPr, vid, k, null);
          return xanVcEvalOrSplitBrs(tail(brs), xanRevAppend(tbrs, tbrAcc), xanRevAppend(fPr, fstAcc));
        })()
      );
    }
  }
}

/** Evaluate remaining value-position `or` operands across every narrowed falsy (env . state) pair. */
export function xanVcEvalOrOnEsts(args: unknown, ests: unknown, genv: unknown, expK: unknown, acc: unknown): unknown {
  if ((ests === null)) {
    return cons(true, reverse(acc));
  } else {
    const es = head(ests);
    return xanLetOk(
      (r(xanVcEvalOr(args, head(es), tail(es), genv, expK)))(),
      xanVcEvalOrOnEsts(args, tail(ests), genv, expK, xanRevAppend(r, acc))
    );
  }
}

/** Symbolically evaluate short-circuiting value-position `(or ...)` without duplicating operand effects or capturing temps. */
export function xanVcEvalOr(args: unknown, env: unknown, st: unknown, genv: unknown, expK: unknown): unknown {
  if ((args === null)) {
    return cons(true, [[xanStFalseId(), sym("bool"), st]]);
  } else if ((tail(args) === null)) {
    return xanVcEval(head(args), env, st, genv, expK);
  } else {
    return xanLetOk(
      (er(xanVcEval(head(args), env, st, genv, null)))(
        sp(xanVcEvalOrSplitBrs(er, null, null)),
        fbrs(xanVcEvalOrOnEsts(tail(args), xanVcNarrowNonnullEsts(head(args), null, xanVcTagEnv(env, tail(sp), null)), genv, expK, null))
      ),
      cons(true, xanAppendFast(head(sp), fbrs))
    );
  }
}

/** Evaluate remaining value-position `and` operands across every narrowed truthy (env . state) pair. */
export function xanVcEvalAndOnEsts(args: unknown, ests: unknown, genv: unknown, expK: unknown, acc: unknown): unknown {
  if ((ests === null)) {
    return cons(true, reverse(acc));
  } else {
    const es = head(ests);
    return xanLetOk(
      (r(xanVcEvalAnd(args, head(es), tail(es), genv, expK)))(),
      xanVcEvalAndOnEsts(args, tail(ests), genv, expK, xanRevAppend(r, acc))
    );
  }
}

/** Symbolically evaluate short-circuiting value-position `(and ...)` returning the final operand or false on short-circuit. */
export function xanVcEvalAnd(args: unknown, env: unknown, st: unknown, genv: unknown, expK: unknown): unknown {
  if ((args === null)) {
    return cons(true, [[xanStTrueId(), sym("bool"), st]]);
  } else if ((tail(args) === null)) {
    return xanVcEval(head(args), env, st, genv, expK);
  } else {
    return xanLetOk(
      (cr(xanVcEvalCond(head(args), env, st, genv)))(
        tbrs(xanVcEvalAndOnEsts(tail(args), xanVcNarrowNonnullEsts(head(args), true, xanVcTagEnv(env, head(cr), null)), genv, expK, null)),
        fbrs(xanVcEvalOnSts(null, env, tail(cr), genv, expK, null))
      ),
      cons(true, xanAppendFast(tbrs, fbrs))
    );
  }
}

/** Main Symbolic Expression Evaluator -> (cons t (list (vec val-id kind st))) | (cons nil err) */
export function xanVcEval(expr: unknown, env: unknown, st: unknown, genv: unknown, expK: unknown): unknown {
  if (numberp(expr)) {
    const cr = xanStIntConst(st, expr);
    return cons(true, [[head(cr), sym("int"), tail(cr)]]);
  } else if (al_eq(expr, true)) {
    return cons(true, [[xanStTrueId(), sym("bool"), st]]);
  } else if ((expr === null)) {
    if (((!(expK === null)) && al_truthy(xanListKindP(expK)))) {
      const ar = xanStLit(st, null, expK);
      const lr = xanStVlen(tail(ar), head(ar));
      const s2 = xanStAddEqInt(tail(lr), xanLinVar(head(lr)));
      return cons(true, [[head(ar), expK, s2]]);
    } else if (((!(expK === null)) && al_truthy(xanOptKindP(expK)))) {
      const ar = xanStLit(st, null, expK);
      return cons(true, [[head(ar), expK, tail(ar)]]);
    } else if (al_eq(expK, sym("bool"))) {
      return cons(true, [[xanStFalseId(), sym("bool"), st]]);
    } else {
      return cons(true, [[xanStFalseId(), sym("null"), st]]);
    }
  } else if (stringp(expr)) {
    const ar = xanStLit(st, expr, sym("str"));
    const lr = xanStVlen(tail(ar), head(ar));
    const s2 = xanStAddEqInt(tail(lr), xanLinAdd(xanLinVar(head(lr)), xanLinConst((0n - al_len(expr)))));
    return cons(true, [[head(ar), sym("str"), s2]]);
  } else if (vecp(expr)) {
    if ((pairp(expK) && al_eq(head(expK), sym("vec")) && al_truthy(xanT18RefContainerKindP(expK)))) {
      return xanT18EvalVecLitRef(st, xanVecToList(expr), expK, genv);
    } else {
      return xanVcEvalVecLitTyped(st, xanVecToList(expr), expK);
    }
  } else if (symbolp(expr)) {
    if (env.has(expr)) {
      const bk = (env.get(expr) ?? null);
      return cons(true, [[head(bk), tail(bk), st]]);
    } else if ((xanGeVmap(genv).has(expr) && (al_at((xanGeVmap(genv).get(expr) ?? null), 2n) === null))) {
      return cons(
        null,
        ("Nullary ADT constructor '" + al_str(expr) + "' must be called as (" + al_str(expr) + ") in expression position")
      );
    } else {
      return xanErrCat("Unbound variable in verified function: ", al_str(expr));
    }
  } else if ((pairp(expr) && al_truthy(xanProperListP(expr)) && symbolp(head(expr)))) {
    return xanVcEvalApp(head(expr), tail(expr), xanProperListLen(tail(expr)), expr, env, st, genv, expK);
  } else {
    return cons(null, "Unsupported expression in verified function");
  }
}

/** Symbolically evaluate a two-way `(if c then [else])`, narrowing each arm and inferring a shared kind when exp-k is nil. */
export function xanVcEvalIf(args: unknown, alen: unknown, env: unknown, st: unknown, genv: unknown, expK: unknown): unknown {
  const condE = nth(0n, args);
  const tE = nth(1n, args);
  const eE = ((alen === 3n) ? nth(2n, args) : null);
  return xanLetOk(
    (cr(xanVcEvalCond(condE, env, st, genv)))(),
    (() => {
      const tEsts = xanVcNarrowNonnullEsts(condE, true, xanVcTagEnv(env, head(cr), null));
      const fEsts = xanVcNarrowNonnullEsts(condE, null, xanVcTagEnv(env, tail(cr), null));
      const tr0 = xanVcEvalOverEsts([tE], tEsts, genv, expK, null);
      if (al_truthy(head(tr0))) {
        const tk = (
          ((expK === null) &&
            pairp(tail(tr0)) &&
            (!(al_eq(al_at(head(tail(tr0)), 1n), sym("empty-list")))))
            ? xanStripUtd(al_at(head(tail(tr0)), 1n))
            : expK
        );
        const er0 = xanVcEvalOverEsts([eE], fEsts, genv, tk, null);
        const er1 = (
          ((head(er0) === null) && (expK === null) && (!(tk === null)))
            ? xanVcEvalOverEsts([eE], fEsts, genv, null, null)
            : er0
        );
        if (al_truthy(head(er1))) {
          return cons(true, xanAppendFast(tail(tr0), tail(er1)));
        } else {
          return er1;
        }
      } else if ((!(expK === null))) {
        return tr0;
      } else {
        return xanLetOk(
          (er0(xanVcEvalOverEsts([eE], fEsts, genv, null, null)))(),
          (() => {
            const ek = (
              (pairp(er0) && (!(al_eq(al_at(head(er0), 1n), sym("empty-list")))))
                ? xanStripUtd(al_at(head(er0), 1n))
                : null
            );
            if ((ek === null)) {
              return tr0;
            } else {
              return xanLetOk(
                (tr1(xanVcEvalOverEsts([tE], tEsts, genv, ek, null)))(),
                cons(true, xanAppendFast(tr1, er0))
              );
            }
          })()
        );
      }
    })()
  );
}

/** Evaluate an application whose head is a symbol: literals, and/or, conditions, arithmetic and control flow. */
export function xanVcEvalApp(hd: unknown, args: unknown, alen: unknown, expr: unknown, env: unknown, st: unknown, genv: unknown, expK: unknown): unknown {
  if (env.has(hd)) {
    return cons(null, ("Hygiene violation: cannot call local variable '" + al_str(hd) + "'"));
  } else if (al_eq(hd, sym("__xan_float"))) {
    return cons(null, "Unsupported float literal syntax in Alien");
  } else if ((al_eq(hd, sym("__xan_nt_bool_id")) && (alen === 1n))) {
    return xanVcEval(head(args), env, st, genv, expK);
  } else if (((al_eq(hd, sym("vec-set")) || al_eq(hd, sym("pvec-set")) || al_eq(hd, sym("put"))) &&
    (alen >= 1n) &&
    al_truthy(xanT12StructValuedP(head(args), env, xanGeSmap(genv), xanGeDmap(genv))))) {
    return cons(
      null,
      ("Raw positional write (" + al_str(hd) + ") on a declared struct/ADT value is rejected: " + "it could install a field violating that type's declared invariant")
    );
  } else if ((al_eq(hd, sym("quote")) && (alen === 1n))) {
    const qv = head(args);
    if (symbolp(qv)) {
      const ar = xanStLit(st, qv, sym("sym"));
      return cons(true, [[head(ar), xanT12SymLitKind(qv), tail(ar)]]);
    } else if ((qv === null)) {
      const lk = (((!(expK === null)) && al_truthy(xanListKindP(expK))) ? expK : sym("empty-list"));
      const ar = xanStLit(st, null, lk);
      const lr = xanStVlen(tail(ar), head(ar));
      const s2 = xanStAddEqInt(tail(lr), xanLinVar(head(lr)));
      return cons(true, [[head(ar), lk, s2]]);
    } else {
      return cons(null, "Unsupported quoted literal in verified contract");
    }
  } else if (al_eq(hd, sym("__xa_vec_lit"))) {
    if ((pairp(expK) && al_eq(head(expK), sym("vec")) && al_truthy(xanT18RefContainerKindP(expK)))) {
      return xanT18EvalVecLitRef(st, args, expK, genv);
    } else {
      return xanVcEvalVecLitTyped(st, args, expK);
    }
  } else if (al_eq(hd, sym("and"))) {
    return xanVcEvalAnd(args, env, st, genv, expK);
  } else if (al_eq(hd, sym("or"))) {
    return xanVcEvalOr(args, env, st, genv, expK);
  } else if ((al_eq(hd, sym("<")) ||
    al_eq(hd, sym("<=")) ||
    al_eq(hd, sym(">")) ||
    al_eq(hd, sym(">=")) ||
    al_eq(hd, sym("=")) ||
    al_eq(hd, sym("fx<")) ||
    al_eq(hd, sym("fx<=")) ||
    al_eq(hd, sym("fx>")) ||
    al_eq(hd, sym("fx>=")) ||
    al_eq(hd, sym("fx=")) ||
    al_eq(hd, sym("equal")) ||
    al_eq(hd, sym("eq")) ||
    al_eq(hd, sym("not")) ||
    al_eq(hd, sym("null")) ||
    al_eq(hd, sym("pairp")) ||
    al_eq(hd, sym("fixnump")) ||
    al_truthy(xanTypePredOpP(hd)))) {
    return xanLetOk(
      (cr(xanVcEvalCond(expr, env, st, genv)))(),
      (() => {
        const tbrs = xanVcStsToBrs(head(cr), xanStTrueId(), sym("bool"), null);
        const fbrs = xanVcStsToBrs(tail(cr), xanStFalseId(), sym("bool"), null);
        return cons(true, xanAppendFast(tbrs, fbrs));
      })()
    );
  } else if ((al_eq(hd, sym("-")) && (alen === 1n))) {
    return xanVcEval([sym("-"), 0n, head(args)], env, st, genv, expK);
  } else if (((al_eq(hd, sym("+")) || al_eq(hd, sym("*")) || al_eq(hd, sym("-"))) && (alen >= 2n))) {
    if ((alen === 2n)) {
      return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcEvalArithOp(hd, null, ar, null));
    } else {
      return xanVcEval(cons(hd, cons([hd, nth(0n, args), nth(1n, args)], tail(tail(args)))), env, st, genv, expK);
    }
  } else if (((al_eq(hd, sym("/")) || al_eq(hd, sym("mod"))) && (alen === 2n))) {
    return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcEvalArithOp(hd, null, ar, null));
  } else if (((al_eq(hd, sym("fx+")) ||
      al_eq(hd, sym("fx-")) ||
      al_eq(hd, sym("fx*")) ||
      al_eq(hd, sym("fx/")) ||
      al_eq(hd, sym("fxmod")) ||
      al_eq(hd, sym("fxshl"))) &&
    (alen === 2n))) {
    return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcEvalArithOp(hd, true, ar, null));
  } else if ((al_eq(hd, sym("if")) && ((alen === 2n) || (alen === 3n)))) {
    return xanVcEvalIf(args, alen, env, st, genv, expK);
  } else if (al_eq(hd, sym("cond"))) {
    return xanVcEvalCondClauses(args, [cons(env, st)], genv, expK, null);
  } else if ((al_eq(hd, sym("case")) && (alen >= 2n))) {
    return xanLetOk(
      (ccr(xanCaseValidateClauses(tail(args), null, null)))(sr(xanVcEval(head(args), env, st, genv, null))),
      xanVcEvalCaseBrs(tail(args), sr, env, genv, expK, null)
    );
  } else if ((al_eq(hd, sym("match")) && (alen >= 2n))) {
    return xanLetOk(
      (sr(xanVcEval(head(args), env, st, genv, null)))(),
      xanVcEvalMatchBrs(tail(args), sr, env, genv, expK, null)
    );
  } else {
    return xanVcEvalAppB(hd, args, alen, expr, env, st, genv, expK);
  }
}

/** Map membership is an opaque boolean over already-validated map and key terms. It never reads a value slot. */
// local
function xanVcMapMembership(brs: unknown, acc: readonly unknown[]): XanRespair {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const br = head(brs);
    const ids = al_at(br, 0n);
    const ks = al_at(br, 1n);
    const mk = head(ks);
    const kk = head(tail(ks));
    if ((pairp(mk) &&
      al_eq(head(mk), sym("map")) &&
      pairp(tail(mk)) &&
      (al_eq(kk, sym("str")) || al_eq(kk, sym("sym")) || al_eq(kk, sym("int"))) &&
      al_equal(kk, head(tail(mk))))) {
      const ar = xanStApp(al_at(br, 2n), "map-has", sym("map-has"), ids, sym("bool"));
      return xanVcMapMembership(tail(brs), cons([head(ar), sym("bool"), tail(ar)], acc));
    } else {
      return cons(null, "map-has requires a typed map and a validated scalar key");
    }
  }
}

/** Evaluate bindings, values, lambdas, constructors, vector/stdlib ops and user calls, rejecting unmodeled ops. */
export function xanVcEvalAppB(hd: unknown, args: unknown, alen: unknown, expr: unknown, env: unknown, st: unknown, genv: unknown, expK: unknown): unknown {
  if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*")))) {
    if ((alen < 2n)) {
      return xanErrCat("Malformed ", al_str(hd));
    } else {
      return xanLetOk(
        (br(xanVcEvalLetBinds(head(args), env, [cons(env, st)], al_eq(hd, sym("let*")), genv)))(),
        xanVcEvalOverEsts(tail(args), br, genv, expK, null)
      );
    }
  } else if ((al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let")))) {
    return xanVcEvalBind(hd, args, env, st, genv, expK);
  } else if (al_eq(hd, sym("values"))) {
    if ((alen === 0n)) {
      return cons(null, "Malformed (values): requires at least 1 argument");
    } else if ((alen === 1n)) {
      const ek1 = (
        (al_truthy(xanValuesKindP(expK)) && (xanProperListLen(tail(expK)) === 1n))
          ? head(tail(expK))
          : expK
      );
      return xanLetOk(
        (er(xanVcEval(head(args), env, st, genv, ek1)))(_sv(xanVcCheckSingleValueBrs(er))),
        cons(true, er)
      );
    } else {
      const slotEks = (
        (al_truthy(xanValuesKindP(expK)) && (xanProperListLen(tail(expK)) === alen))
          ? tail(expK)
          : null
      );
      return xanLetOk((ar(xanVcEvalArgsTyped(args, slotEks, env, st, genv)))(), xanVcEvalValuesBrs(ar, null));
    }
  } else if (al_eq(hd, sym("lambda"))) {
    return xanVcEvalLambda(expr, env, st, genv, expK);
  } else if ((al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena")))) {
    return xanVcEvalProgn(args, env, st, genv, expK);
  } else if ((al_eq(hd, sym("cons")) && (alen === 2n))) {
    const isPair = (pairp(expK) && al_eq(head(expK), sym("pair")));
    const headEk = (al_truthy(isPair) ? head(tail(expK)) : ((pairp(expK) && al_eq(head(expK), sym("list"))) ? (al_truthy(xanT12RefKP(tail(expK))) ? xanT12RefKBase(tail(expK)) : tail(expK)) : null));
    const tailEk = (al_truthy(isPair) ? tail(tail(expK)) : (((!(expK === null)) && al_truthy(xanListKindP(expK))) ? expK : sym("empty-list")));
    return xanLetOk(
      (ar(xanVcEvalArgsTyped(args, [headEk, tailEk], env, st, genv)))(),
      xanT18EvalConsBrs(ar, expK, genv, null)
    );
  } else if (al_eq(hd, sym("list"))) {
    if ((args === null)) {
      return xanVcEval(null, env, st, genv, (((!(expK === null)) && al_truthy(xanListKindP(expK))) ? expK : sym("empty-list")));
    } else {
      return xanVcEval([sym("cons"), head(args), cons(sym("list"), tail(args))], env, st, genv, expK);
    }
  } else if (al_eq(hd, sym("vec"))) {
    return xanVcEvalVecCtor(args, env, st, genv, expK);
  } else if ((al_eq(hd, sym("i64-vec-len")) ||
    al_eq(hd, sym("i32-vec-len")) ||
    al_eq(hd, sym("u8-vec-len")) ||
    al_eq(hd, sym("f32-vec-len")) ||
    al_eq(hd, sym("i64-vec-make")) ||
    al_eq(hd, sym("i32-vec-make")) ||
    al_eq(hd, sym("u8-vec-make")) ||
    al_eq(hd, sym("f32-vec-make")) ||
    al_eq(hd, sym("i64-vec-ref")) ||
    al_eq(hd, sym("i32-vec-ref")) ||
    al_eq(hd, sym("u8-vec-ref")) ||
    al_eq(hd, sym("f32-vec-ref")) ||
    al_eq(hd, sym("i64-vec-set")) ||
    al_eq(hd, sym("i32-vec-set")) ||
    al_eq(hd, sym("u8-vec-set")) ||
    al_eq(hd, sym("f32-vec-set")) ||
    al_eq(hd, sym("i32-vec-add")) ||
    al_eq(hd, sym("f32-vec-add")) ||
    al_eq(hd, sym("i32-vec-dot")) ||
    al_eq(hd, sym("f32-vec-scale")) ||
    al_eq(hd, sym("u8-vec-find")) ||
    al_eq(hd, sym("i64-vec-sum")) ||
    al_eq(hd, sym("i32-vec-sum")) ||
    al_eq(hd, sym("u8-vec-sum")) ||
    al_eq(hd, sym("vec-len")) ||
    al_eq(hd, sym("len")) ||
    al_eq(hd, sym("length")))) {
    return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcEvalVecOp(hd, ar, null));
  } else if (al_truthy(xanT21cVecxOpP(hd))) {
    return xanT21cEvalVecx(hd, args, alen, env, st, genv, expK);
  } else if ((al_eq(hd, sym("vec-ref")) ||
    al_eq(hd, sym("at")) ||
    al_eq(hd, sym("vec-make")) ||
    al_eq(hd, sym("vec-set")) ||
    al_eq(hd, sym("car")) ||
    al_eq(hd, sym("cdr")) ||
    al_eq(hd, sym("nth")) ||
    al_eq(hd, sym("pvec-empty")) ||
    al_eq(hd, sym("pvec-len")) ||
    al_eq(hd, sym("pvec-ref")) ||
    al_eq(hd, sym("pvec-set")) ||
    al_eq(hd, sym("pvec-push")) ||
    al_eq(hd, sym("make-map")) ||
    al_eq(hd, sym("map")) ||
    al_eq(hd, sym("has")) ||
    al_eq(hd, sym("map-has")) ||
    al_eq(hd, sym("get")) ||
    al_eq(hd, sym("map-get")) ||
    al_eq(hd, sym("put")) ||
    al_eq(hd, sym("map-put")) ||
    al_eq(hd, sym("del")) ||
    al_eq(hd, sym("map-del")))) {
    return xanT18EvalOp(hd, args, alen, env, st, genv, expK);
  } else if (((al_eq(hd, sym("has")) || al_eq(hd, sym("map-has"))) && (alen === 2n))) {
    return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcMapMembership(ar, null));
  } else if ((al_eq(hd, sym("map-get-or")) ||
    al_eq(hd, sym("get-or")) ||
    al_eq(hd, sym("vec-get-or")) ||
    al_eq(hd, sym("pvec-get-or")))) {
    return xanLetOk(
      (ar(xanVcEvalArgsTyped(args, [null, null, expK], env, st, genv)))(),
      xanT18EvalGetOrRef(hd, ar, genv, null)
    );
  } else if (al_eq(hd, sym("list-head-or"))) {
    return xanLetOk(
      (ar(xanVcEvalArgsTyped(args, [sym("empty-list"), expK], env, st, genv)))(),
      xanT18EvalGetOrRef(hd, ar, genv, null)
    );
  } else if (al_eq(hd, sym("try-parse-lisp"))) {
    return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcEvalSafeStdlib(hd, ar, null));
  } else if (xanGeVmap(genv).has(hd)) {
    const eks = xanVcExpectedAdtArgKs(hd, genv, expK);
    return xanLetOk(
      (ar(xanVcEvalArgsTyped(args, eks, env, st, genv)))(),
      xanVcEvalAdtCtor(hd, ar, genv, expK, null)
    );
  } else if (xanGeSopmap(genv).has(hd)) {
    const sinfo = (xanGeSopmap(genv).get(hd) ?? null);
    const eks = xanVcExpectedStructArgKs(sinfo, genv, expK);
    return xanLetOk(
      (ar(xanVcEvalArgsTyped(args, eks, env, st, genv)))(),
      xanVcEvalStructOp(sinfo, ar, genv, expK, null)
    );
  } else if (xanGeTsigs(genv).has(hd)) {
    const sig = (xanGeTsigs(genv).get(hd) ?? null);
    const pkinds = ((al_at(sig, 8n) === null) ? al_at(sig, 1n) : null);
    return xanLetOk(
      (ar(xanVcEvalArgsTyped(args, pkinds, env, st, genv)))(),
      xanVcEvalFnCall(hd, ar, genv, expK, null)
    );
  } else if (((alen === 1n) && (!(xanT21aNomPredTarget(hd, xanGeSmap(genv), xanGeDmap(genv)) === null)))) {
    return xanT21aEvalNomPred(
      xanT21aNomPredTarget(hd, xanGeSmap(genv), xanGeDmap(genv)),
      hd,
      args,
      env,
      st,
      genv
    );
  } else {
    return cons(null, ("Unsupported or unmodeled op in verified contract/body: (" + al_str(hd) + " ...)"));
  }
}

/** Wrap each path state in a list with a shared symbolic result term ID and kind. */
export function xanVcStsToBrs(sts: unknown, vid: unknown, k: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return reverse(acc);
  } else {
    return xanVcStsToBrs(tail(sts), vid, k, cons([vid, k, head(sts)], acc));
  }
}

/** Symbolically evaluate an expression on every state in a list while enforcing the 128-branch cap. */
export function xanVcEvalOnSts(expr: unknown, env: unknown, sts: unknown, genv: unknown, expK: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, reverse(acc));
  } else {
    return xanLetOk(
      (r(xanVcEval(expr, env, head(sts), genv, expK)))(),
      (() => {
        const nacc = xanRevAppend(r, acc);
        if ((xanProperListLen(nacc) > 128n)) {
          return cons(null, "Verification failed: branch limit (128) exceeded");
        } else {
          return xanVcEvalOnSts(expr, env, tail(sts), genv, expK, nacc);
        }
      })()
    );
  }
}

/** Evaluate a cond test predicate across (env . state) pairs, returning narrowed true and false (env . state) lists. */
export function xanVcCondMapEsts(pred: unknown, ests: unknown, genv: unknown, tacc: unknown, facc: unknown): unknown {
  if ((ests === null)) {
    return cons(true, cons(reverse(tacc), reverse(facc)));
  } else {
    const es = head(ests);
    const env1 = head(es);
    const st1 = tail(es);
    return xanLetOk(
      (r(xanVcEvalCond(pred, env1, st1, genv)))(),
      xanVcCondMapEsts(pred, tail(ests), genv, xanRevAppend(xanVcNarrowNonnullEsts(pred, true, xanVcTagEnv(env1, head(r), null)), tacc), xanRevAppend(xanVcNarrowNonnullEsts(pred, null, xanVcTagEnv(env1, tail(r), null)), facc))
    );
  }
}

/** Convert fallthrough (env . state) pairs of a cond expression into nil/false return branches. */
export function xanVcEstsToFalseBrs(ests: unknown, acc: unknown): unknown {
  if ((ests === null)) {
    return reverse(acc);
  } else {
    return xanVcEstsToFalseBrs(tail(ests), cons([xanStFalseId(), sym("bool"), tail(head(ests))], acc));
  }
}

/** Symbolically evaluate cond clauses sequentially with nullable narrowing, returning false/nil on fallthrough. */
export function xanVcEvalCondClauses(cls: unknown, ests: unknown, genv: unknown, expK: unknown, acc: unknown): unknown {
  if ((ests === null)) {
    return cons(true, reverse(acc));
  } else if ((cls === null)) {
    if (((!(expK === null)) && (al_truthy(xanListKindP(expK)) || al_truthy(xanOptKindP(expK))))) {
      return xanLetOk(
        (fr(xanVcEvalOverEsts([null], ests, genv, expK, null)))(),
        cons(true, xanRevAppend(acc, fr))
      );
    } else {
      return cons(true, xanRevAppend(acc, xanVcEstsToFalseBrs(ests, null)));
    }
  } else {
    const cl = head(cls);
    const test = head(cl);
    const body = tail(cl);
    return xanLetOk(
      (cr(xanVcCondMapEsts(test, ests, genv, null, null)))(),
      (() => {
        const tests = head(cr);
        const fests = tail(cr);
        return xanLetOk(
          (tr(xanVcEvalOverEsts(body, tests, genv, expK, null)))(),
          xanVcEvalCondClauses(tail(cls), fests, genv, expK, xanRevAppend(tr, acc))
        );
      })()
    );
  }
}

/** Validate case clause structure and reject duplicate default (t/else) branches or improper datum lists. */
export function xanCaseValidateClauses(cls: unknown, seenDef: unknown, seenKeys: unknown): unknown {
  if ((cls === null)) {
    return cons(true, null);
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xanProperListP(cl)) && (xanProperListLen(cl) >= 2n)))) {
      return cons(null, "Malformed case clause");
    } else {
      const keys = head(cl);
      if ((al_eq(keys, sym("else")) || al_eq(keys, true))) {
        if (al_truthy(seenDef)) {
          return cons(null, "Duplicate else clause in case");
        } else {
          return xanCaseValidateClauses(tail(cls), true, seenKeys);
        }
      } else if ((pairp(keys) && (!al_truthy(xanProperListP(keys))))) {
        return cons(null, "Malformed case datum list");
      } else {
        return xanLetOk(
          (sk2(xanCaseAddKeys((pairp(keys) ? keys : ((keys === null) ? null : [keys])), seenKeys)))(),
          xanCaseValidateClauses(tail(cls), seenDef, sk2)
        );
      }
    }
  }
}

/** Type-prefixed tag of a case datum (compiler parity with xa-chk-case-key-tag: distinct types never collide). */
export function xanCaseKeyTag(k: unknown): unknown {
  if ((k === null)) {
    return "o:nil";
  } else if (symbolp(k)) {
    return ("y:" + stringDowncase(al_str(k)));
  } else if (numberp(k)) {
    return ("n:" + al_str(k));
  } else if (stringp(k)) {
    return ("s:" + k);
  } else {
    return ("o:" + formatSexp(k));
  }
}

/** Add a clause's datums to the seen tags, failing like the compiler on any key repeated across or within arms. */
export function xanCaseAddKeys(ks: unknown, seen: unknown): unknown {
  if ((!pairp(ks))) {
    return cons(true, seen);
  } else {
    const tag = xanCaseKeyTag(head(ks));
    if (al_truthy(member(tag, seen))) {
      return cons(null, ("Duplicate case key " + ((head(ks) === null) ? "nil" : al_str(head(ks)))));
    } else {
      return xanCaseAddKeys(tail(ks), cons(tag, seen));
    }
  }
}

/** Split a state across a case clause's default marker, single datum, or datum list. */
export function xanVcCaseMatchKeys(keys: unknown, sv: unknown, sk: unknown, st: unknown): unknown {
  if ((al_eq(keys, sym("else")) || al_eq(keys, true))) {
    return cons(true, cons([st], null));
  } else if ((keys === null)) {
    return cons(true, cons(null, [st]));
  } else if ((pairp(keys) && al_truthy(xanProperListP(keys)))) {
    return xanVcCaseMatchKeyList(keys, sv, sk, [st], null);
  } else {
    return xanVcCaseMatchKeyList([keys], sv, sk, [st], null);
  }
}

/** Match a case clause's list of literal datums sequentially, accumulating matched and unmatched states. */
export function xanVcCaseMatchKeyList(ks: unknown, sv: unknown, sk: unknown, remSts: unknown, macc: unknown): unknown {
  if (((ks === null) || (remSts === null))) {
    return cons(true, cons(reverse(macc), remSts));
  } else {
    const k = head(ks);
    return xanLetOk(
      (r(xanVcCaseOneKey(k, sv, sk, remSts, null, null)))(),
      xanVcCaseMatchKeyList(tail(ks), sv, sk, tail(r), xanRevAppend(head(r), macc))
    );
  }
}

/** Split states on equality/disequality against one integer, symbol, or string case datum. */
export function xanVcCaseOneKey(k: unknown, sv: unknown, sk: unknown, sts: unknown, macc: unknown, facc: unknown): unknown {
  if ((sts === null)) {
    return xanLetOk(
      (mp(xanVcPruneStates(reverse(macc), null)))(fp(xanVcPruneStates(reverse(facc), null))),
      cons(true, cons(mp, fp))
    );
  } else {
    const st = head(sts);
    if ((numberp(k) && al_truthy(xanIntKP(sk)))) {
      return xanVcCaseOneKey(k, sv, sk, tail(sts), cons(xanStAddEqInt(st, xanLinAdd(xanLinVar(sv), xanLinConst((0n - k)))), macc), cons(
        xanStAddLe(st, xanLinAdd(xanLinVarC(sv, -1n), xanLinConst((k + 1n)))),
        cons(xanStAddLe(st, xanLinAdd(xanLinVar(sv), xanLinConst((1n + (0n - k))))), facc)
      ));
    } else if ((symbolp(k) && al_eq(xanT12SymView(xanStripUtd(sk)), sym("sym")))) {
      const lr = xanStLit(st, k, sym("sym"));
      return xanVcCaseOneKey(k, sv, sk, tail(sts), cons(xanStAddTeq(tail(lr), sv, head(lr)), macc), cons(xanStAddTne(tail(lr), sv, head(lr)), facc));
    } else if ((stringp(k) && al_eq(sk, sym("str")))) {
      const lr = xanStLit(st, k, sym("str"));
      return xanVcCaseOneKey(k, sv, sk, tail(sts), cons(xanStAddTeq(tail(lr), sv, head(lr)), macc), cons(xanStAddTne(tail(lr), sv, head(lr)), facc));
    } else {
      return cons(null, "Unsupported case key type in verified function");
    }
  }
}

/** Symbolically evaluate case clauses across surviving scrutinee states, returning nil on fallthrough. */
export function xanVcEvalCaseClauses(cls: unknown, sv: unknown, sk: unknown, env: unknown, sts: unknown, genv: unknown, expK: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, reverse(acc));
  } else if ((cls === null)) {
    if (((!(expK === null)) && al_truthy(xanListKindP(expK)))) {
      return xanLetOk(
        (fr(xanVcEvalOnSts(null, env, sts, genv, expK, null)))(),
        cons(true, xanRevAppend(acc, fr))
      );
    } else {
      return cons(true, xanRevAppend(acc, xanVcStsToBrs(sts, xanStFalseId(), sym("bool"), null)));
    }
  } else {
    const cl = head(cls);
    const keys = head(cl);
    const body = tail(cl);
    return xanLetOk(
      (mr(xanVcCaseSplitSts(keys, sv, sk, sts, null, null)))(br(xanVcEvalOverEsts(body, xanVcTagEnv(env, head(mr), null), genv, expK, null))),
      xanVcEvalCaseClauses(tail(cls), sv, sk, env, tail(mr), genv, expK, xanRevAppend(br, acc))
    );
  }
}

/** Partition a list of scrutinee states into those matching a case clause's keys and those falling through. */
export function xanVcCaseSplitSts(keys: unknown, sv: unknown, sk: unknown, sts: unknown, macc: unknown, facc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, cons(reverse(macc), reverse(facc)));
  } else {
    return xanLetOk(
      (r(xanVcCaseMatchKeys(keys, sv, sk, head(sts))))(),
      xanVcCaseSplitSts(keys, sv, sk, tail(sts), xanRevAppend(head(r), macc), xanRevAppend(tail(r), facc))
    );
  }
}

/**
 * Dispatch symbolic case evaluation across every branch returned by evaluating the scrutinee.
 * The Wave-T12 arm audit (closed-union membership and exhaustiveness) belongs to the scrutinee's DECLARED
 * type, so it runs only at inline depth 0, on the function's own specification. Inside an inlined callee the
 * scrutinee kind is narrowed by the call site (a literal `(idem 'get)` argument makes it the singleton
 * `'get`), under which every arm for another member would read as unreachable; each callee is audited on its
 * own spec pass instead, so nothing is lost by skipping it here.
 */
export function xanVcEvalCaseBrs(cls: unknown, sbrs: unknown, env: unknown, genv: unknown, expK: unknown, acc: unknown): unknown {
  if ((sbrs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(sbrs);
    if (al_truthy(xanValuesKindP(al_at(b, 1n)))) {
      return cons(null, "Multi-value (values ...) cannot be used as case scrutinee");
    } else {
      return xanLetOk(
        (_ex(((xanGeIdepth(genv) === 0n) ? xanT12CaseSymsetCheck(cls, al_at(b, 1n)) : cons(true, null))))(r(xanVcEvalCaseClauses(cls, al_at(b, 0n), al_at(b, 1n), env, [al_at(b, 2n)], genv, expK, null))),
        xanVcEvalCaseBrs(cls, tail(sbrs), env, genv, expK, xanRevAppend(r, acc))
      );
    }
  }
}

/** Dispatch symbolic match evaluation across every branch returned by evaluating the scrutinee. */
export function xanVcEvalMatchBrs(cls: unknown, sbrs: unknown, env: unknown, genv: unknown, expK: unknown, acc: unknown): unknown {
  if ((sbrs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(sbrs);
    if (al_truthy(xanValuesKindP(al_at(b, 1n)))) {
      return cons(null, "Multi-value (values ...) cannot be used as match scrutinee");
    } else {
      return xanLetOk(
        (r(
          xanVcEvalMatchClauses(
            cls,
            al_at(b, 0n),
            al_at(b, 1n),
            env,
            [al_at(b, 2n)],
            new Map(),
            genv,
            expK,
            null
          )
        ))(),
        xanVcEvalMatchBrs(cls, tail(sbrs), env, genv, expK, xanRevAppend(r, acc))
      );
    }
  }
}

/** Symbolically evaluate (cons h t), supporting typed `(pair A B)` construction as well as proper lists with vlen(cons) = vlen(t) + 1. */
export function xanVcEvalConsBrs(brs: unknown, expK: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const hid = nth(0n, al_at(b, 0n));
    const tid = nth(1n, al_at(b, 0n));
    const hk = nth(0n, al_at(b, 1n));
    const tk = nth(1n, al_at(b, 1n));
    const st = al_at(b, 2n);
    if ((pairp(expK) && al_eq(head(expK), sym("pair")))) {
      const ak = head(tail(expK));
      const bk = tail(tail(expK));
      if ((!(al_truthy(xanKindCompatP(xanStripUtd(hk), ak))))) {
        return cons(null, ("cons pair car type mismatch: expected " + al_str(ak) + ", got " + al_str(hk)));
      } else if ((!(al_truthy(xanKindCompatP(xanStripUtd(tk), bk))))) {
        return cons(null, ("cons pair cdr type mismatch: expected " + al_str(bk) + ", got " + al_str(tk)));
      } else {
        return xanLetOk(
          (s0(
            (
              (al_eq(hk, sym("int")) && (al_eq(ak, sym("int")) || al_truthy(xanKindOptOrUnionHasIntP(ak))))
                ? xanVcProveRange(st, hid, xanFxMin(), xanFxMax(), "cons pair car i64 fix61")
                : cons(true, st)
            )
          ))(
            s1(
              (
                (al_eq(tk, sym("int")) && (al_eq(bk, sym("int")) || al_truthy(xanKindOptOrUnionHasIntP(bk))))
                  ? xanVcProveRange(s0, tid, xanFxMin(), xanFxMax(), "cons pair cdr i64 fix61")
                  : cons(true, s0)
              )
            )
          ),
          (() => {
            const ar = xanStApp(s1, "cons", sym("cons"), [hid, tid], expK);
            return xanVcEvalConsBrs(tail(brs), expK, cons([head(ar), expK, tail(ar)], acc));
          })()
        );
      }
    } else if ((!al_truthy(xanListKindP(tk)))) {
      return xanErrCat("cons tail must be a list in verified function, got ", al_str(tk));
    } else if ((pairp(tk) &&
      al_eq(head(tk), sym("list")) &&
      (!(al_truthy(xanKindCompatP(xanStripUtd(hk), tail(tk))))))) {
      return cons(null, ("cons element type mismatch: expected " + al_str(tail(tk)) + ", got " + al_str(hk)));
    } else {
      const lk = (al_eq(tk, sym("empty-list")) ? cons(sym("list"), xanStripUtd(hk)) : (al_eq(tk, sym("list")) ? sym("list") : tk));
      return xanLetOk(
        (s0(
          (
            (pairp(lk) &&
              al_eq(head(lk), sym("list")) &&
              (al_eq(tail(lk), sym("int")) || al_truthy(xanKindOptOrUnionHasIntP(tail(lk)))) &&
              al_eq(hk, sym("int")))
              ? xanVcProveRange(st, hid, xanFxMin(), xanFxMax(), "cons i64 element fix61")
              : cons(true, st)
          )
        ))(),
        (() => {
          const ar = xanStApp(s0, "cons", sym("cons"), [hid, tid], lk);
          const cid = head(ar);
          const l1 = xanStVlen(tail(ar), tid);
          const l2 = xanStVlen(tail(l1), cid);
          const s3 = xanStAddEqInt(
            tail(l2),
            xanLinSub(xanLinVar(head(l2)), xanLinAdd(xanLinVar(head(l1)), xanLinConst(1n)))
          );
          return xanVcEvalConsBrs(tail(brs), expK, cons([cid, lk, s3], acc));
        })()
      );
    }
  }
}

/**
 * Does the compiler emit a runtime check for a declared struct/ADT field type (on the generated accessor's return, the
 * constructor's parameter and the updater's new value)? Mirrors `xa-norm-type-in`: only a type parameter of the
 * declaration, `any`/`val`, `bool` and their `(? T)` forms erase to an unchecked code; every other field type is checked,
 * in generic declarations too (a concrete `i64`, `str`, `(list a)`, `(? i64)` or `(tuple ...)` field of `(G a)`).
 */
export function xanFieldTypeGuardedP(ty0: unknown, tps: unknown): unknown {
  const ty = xanT12FtyBase(ty0);
  if (symbolp(ty)) {
    const s = stringDowncase(al_str(ty));
    return al_bool((!((!(member(ty, tps) === null)) ||
      al_equal(s, "any") ||
      al_equal(s, "val") ||
      al_equal(s, "t") ||
      al_equal(s, "nil") ||
      al_equal(s, "bool") ||
      al_equal(s, "boolean"))));
  } else if ((pairp(ty) &&
    al_truthy(xanProperListP(ty)) &&
    symbolp(head(ty)) &&
    (xanProperListLen(ty) === 2n) &&
    al_equal(stringDowncase(al_str(head(ty))), "?"))) {
    return xanFieldTypeGuardedP(head(tail(ty)), tps);
  } else {
    return true;
  }
}

/**
 * Per-field runtime-guard flags (`xan-field-type-guarded-p`) of a struct's or ADT variant's `(name . type)` field specs,
 * used for constructor/updater range assumptions, contract fail-closed checks and accessor trap events.
 */
export function xanFieldGuards(fspecs: unknown, tps: unknown, acc: unknown): unknown {
  if ((fspecs === null)) {
    return reverse(acc);
  } else {
    return xanFieldGuards(tail(fspecs), tps, cons(xanFieldTypeGuardedP(tail(head(fspecs)), tps), acc));
  }
}

/** ADT constructor call (C a1 ... ak) */
export function xanVcEvalAdtCtor(cname: unknown, brs: unknown, genv: unknown, expK: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const aids = al_at(b, 0n);
    const aks = al_at(b, 1n);
    const st = al_at(b, 2n);
    const vrec = (xanGeVmap(genv).get(cname) ?? null);
    const dname = al_at(vrec, 0n);
    const fspecs = al_at(vrec, 2n);
    const drec = (xanGeDmap(genv).get(dname) ?? null);
    const tps = al_at(drec, 0n);
    if (al_truthy(xanTypeMentionsFutureP(dname, xanGeSmap(genv), xanGeDmap(genv), new Map()))) {
      return cons(
        null,
        ("Verification error: ADT '" + al_str(dname) + "' contains future/(future T) and fails closed in pure verification")
      );
    } else if ((!(xanProperListLen(aids) === xanProperListLen(fspecs)))) {
      return xanErrCat("Arity mismatch in ADT constructor ", al_str(cname));
    } else {
      const tpSet = xanModBindSyms(tps, new Map());
      const initBind = (
        (pairp(expK) && al_eq(head(expK), sym("data")) && al_eq(head(tail(expK)), dname))
          ? xanBindTparams(tps, tail(tail(expK)), new Map())
          : new Map()
      );
      const ftys = xanExtractFieldTypes(fspecs, null);
      const ur = xanUnifyList(ftys, aks, tpSet, initBind);
      if ((head(ur) === null)) {
        return xanErrCat("Type mismatch in ADT constructor ", al_str(cname));
      } else {
        const tr = xanResolveTpArgs(tps, tail(ur), null);
        if ((head(tr) === null)) {
          return xanErrCat("Cannot infer type parameters for ADT constructor ", al_str(cname));
        } else {
          const targs = tail(tr);
          const tpBind = xanBindTparams(tps, targs, new Map());
          const fkr = xanVcFieldKinds(fspecs, xanGeSmap(genv), xanGeDmap(genv), tpBind, null);
          if (((head(fkr) === null) || (head(xanVcCheckArgKinds(aks, tail(fkr), cname)) === null))) {
            return xanErrCat("Field type mismatch in ADT constructor ", al_str(cname));
          } else {
            const rk = cons(sym("data"), cons(dname, targs));
            const gs = xanFieldGuards(fspecs, tps, null);
            const ar = xanStApp(st, ("ctor:" + al_str(cname)), cons(sym("ctor"), cname), aids, rk);
            const cid = head(ar);
            return xanLetOk(
              (_ul(
                xanT14UtdInvArgs(
                  aks,
                  aids,
                  st,
                  tail(fkr),
                  xanGeSmap(genv),
                  xanGeDmap(genv),
                  ("constructor " + al_str(cname))
                )
              ))(
                cchk(
                  (
                    al_eq(xanStMode(st), sym("off"))
                      ? xanVcContractGuardCheck(aks, tail(fkr), gs, cname)
                      : cons(true, null)
                  )
                ),
                se((al_truthy(xanAnyUtdP(aks)) ? xanStEvent(tail(ar), sym("ctor"), [cid]) : cons(true, tail(ar)))),
                brng(
                  xanVcGuardIntArgs(
                    aids,
                    aks,
                    tail(fkr),
                    gs,
                    xanFxMin(),
                    xanFxMax(),
                    xanT12AddUtdFacts(xanStAddIntFacts(se, aids, aks), aids, aks),
                    ("ADT " + al_str(cname) + " i64 field fix61")
                  )
                ),
                finv(xanT12ProveFieldInvsIn(fspecs, tpBind, aids, aks, brng, genv, al_str(cname)))
              ),
              (() => {
                const sr = xanStSizeof(finv, cid);
                const s2 = xanVcAddAdtSizeofEq(
                  head(sr),
                  aids,
                  xanListMap(
                    ((k) => {
                      return xanStripUtd(k);
                    }),
                    aks
                  ),
                  tail(sr)
                );
                return xanVcEvalAdtCtor(cname, tail(brs), genv, expK, cons([cid, rk, s2], acc));
              })()
            );
          }
        }
      }
    }
  }
}

/**
 * Struct ops: make-S, S-f, S-with-f
 * Populate the struct-op lookup map with accessor ('get) and updater ('with) descriptors for a struct's fields.
 */
export function xanBuildSopmapFields(sn: unknown, sstr: unknown, srec: unknown, fields: unknown, idx: unknown, m: unknown): unknown {
  if ((fields === null)) {
    return m;
  } else {
    const f = head(fields);
    const fstr = stringDowncase(al_str(head(f)));
    const m1 = mapPut(m, stringToSymbol((sstr + "-" + fstr)), [sym("get"), sn, srec, idx, tail(f)]);
    const m2 = mapPut(m1, stringToSymbol((sstr + "-with-" + fstr)), [sym("with"), sn, srec, idx, tail(f)]);
    return xanBuildSopmapFields(sn, sstr, srec, tail(fields), al_wrap((idx + 1n)), m2);
  }
}

/** Map every symbol alias in a list to a shared descriptor value. */
export function xanPutSymList(syms: unknown, val: unknown, m: unknown): unknown {
  if ((syms === null)) {
    return m;
  } else {
    return xanPutSymList(tail(syms), val, mapPut(m, head(syms), val));
  }
}

/** Build the complete struct-op lookup table mapping make-S, S-f, and S-with-f to their descriptors. */
export function xanBuildSopmap(snames: unknown, smap: unknown, m: unknown): unknown {
  if ((snames === null)) {
    return m;
  } else {
    const sn = head(snames);
    const sstr = stringDowncase(al_str(sn));
    const srec = (smap.get(sn) ?? null);
    const __th_1 = m;
    const __th_2 = xanPutSymList(xanStructMakeSyms(sn), [sym("make"), sn, srec], __th_1);
    const __th_3 = xanBuildSopmapFields(sn, sstr, srec, al_at(srec, 1n), 0n, __th_2);
    return xanBuildSopmap(tail(snames), smap, __th_3);
  }
}

/** Return true if every field of a struct has integer kind 'int. */
export function xanStructFieldsAllIntP(fspecs: unknown, smap: unknown, dmap: unknown): unknown {
  if ((fspecs === null)) {
    return true;
  } else if (al_eq(xanTypeKind(tail(head(fspecs)), smap, dmap, null), sym("int"))) {
    return xanStructFieldsAllIntP(tail(fspecs), smap, dmap);
  } else {
    return null;
  }
}

/** Detect monomorphic 1..6-field all-i64 structs that the compiler stores as raw 64-bit integers instead of fix61. */
export function xanStructIsRawI64P(srec: unknown, smap: unknown, dmap: unknown): unknown {
  const tps = al_at(srec, 0n);
  const fspecs = al_at(srec, 1n);
  const nf = xanProperListLen(fspecs);
  return (
    (tps === null)
      ? ((nf >= 1n) ? ((nf <= 6n) ? xanStructFieldsAllIntP(fspecs, smap, dmap) : null) : null)
      : null
  );
}

/** Symbolically evaluate make-S, S-f, and S-with-f (lowering updaters to make-S), checking field types and int bounds. */
export function xanVcEvalStructOp(sinfo: unknown, brs: unknown, genv: unknown, expK: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const aids = al_at(b, 0n);
    const aks = al_at(b, 1n);
    const st = al_at(b, 2n);
    const kind = al_at(sinfo, 0n);
    const sn = al_at(sinfo, 1n);
    const srec = al_at(sinfo, 2n);
    const tps = al_at(srec, 0n);
    const fspecs = al_at(srec, 1n);
    const isRaw = (
      (!(al_truthy(stringEqAt(stringDowncase(al_str(sn)), 0n, xanT15RecPfx()))))
        ? xanStructIsRawI64P(srec, xanGeSmap(genv), xanGeDmap(genv))
        : null
    );
    const intLo = (al_truthy(isRaw) ? xanI64RawMin() : xanFxMin());
    const intHi = (al_truthy(isRaw) ? xanI64RawMax() : xanFxMax());
    if (al_truthy(xanTypeMentionsFutureP(sn, xanGeSmap(genv), xanGeDmap(genv), new Map()))) {
      return cons(
        null,
        ("Verification error: struct '" + al_str(sn) + "' contains future/(future T) and fails closed in pure verification")
      );
    } else if (al_eq(kind, sym("make"))) {
      if ((!(xanProperListLen(aids) === xanProperListLen(fspecs)))) {
        return xanErrCat("Arity mismatch in make-", al_str(sn));
      } else {
        const tpSet = xanModBindSyms(tps, new Map());
        const initBind = (
          (pairp(expK) && al_eq(head(expK), sym("struct")) && al_eq(head(tail(expK)), sn))
            ? xanBindTparams(tps, tail(tail(expK)), new Map())
            : new Map()
        );
        const ftys = xanExtractFieldTypes(fspecs, null);
        const ur = xanUnifyList(ftys, aks, tpSet, initBind);
        if ((head(ur) === null)) {
          return xanErrCat("Type mismatch in make-", al_str(sn));
        } else {
          const tr = xanResolveTpArgs(tps, tail(ur), null);
          if ((head(tr) === null)) {
            return xanErrCat("Cannot infer type params for make-", al_str(sn));
          } else {
            const targs = tail(tr);
            const tpBind = xanBindTparams(tps, targs, new Map());
            const fkr = xanVcFieldKinds(fspecs, xanGeSmap(genv), xanGeDmap(genv), tpBind, null);
            if (((head(fkr) === null) || (head(xanVcCheckArgKinds(aks, tail(fkr), sn)) === null))) {
              return xanErrCat("Field type mismatch in make-", al_str(sn));
            } else {
              const rk = cons(sym("struct"), cons(sn, targs));
              const gs = xanFieldGuards(fspecs, tps, null);
              const ar = xanStApp(st, ("smake:" + al_str(sn)), cons(sym("smake"), sn), aids, rk);
              return xanLetOk(
                (_ul(xanT14UtdInvArgs(aks, aids, st, tail(fkr), xanGeSmap(genv), xanGeDmap(genv), ("make-" + al_str(sn)))))(
                  cchk(
                    (
                      al_eq(xanStMode(st), sym("off"))
                        ? xanVcContractGuardCheck(aks, tail(fkr), gs, ("make-" + al_str(sn)))
                        : cons(true, null)
                    )
                  ),
                  se(
                    (
                      al_truthy(xanAnyUtdP(aks))
                        ? xanStEvent(tail(ar), sym("make"), [head(ar)])
                        : cons(true, tail(ar))
                    )
                  ),
                  brng(
                    xanVcGuardIntArgs(
                      aids,
                      aks,
                      tail(fkr),
                      gs,
                      intLo,
                      intHi,
                      xanStAddIntFacts(se, aids, aks),
                      ("make-" + al_str(sn) + (al_truthy(isRaw) ? " i64 raw64" : " i64 fix61"))
                    )
                  ),
                  finv(xanT12ProveFieldInvs(fspecs, aids, aks, brng, genv, ("make-" + al_str(sn))))
                ),
                xanVcEvalStructOp(sinfo, tail(brs), genv, expK, cons([head(ar), rk, finv], acc))
              );
            }
          }
        }
      }
    } else if (al_eq(kind, sym("get"))) {
      if ((!(xanProperListLen(aids) === 1n))) {
        return xanErrCat("Struct accessor expects 1 arg for ", al_str(sn));
      } else {
        const sk = xanStripUtd(nth(0n, aks));
        const sid = nth(0n, aids);
        const fidx = al_at(sinfo, 3n);
        const fty = al_at(sinfo, 4n);
        if ((!(pairp(sk) && al_eq(head(sk), sym("struct")) && al_eq(head(tail(sk)), sn)))) {
          return xanErrCat("Struct accessor type mismatch for ", al_str(sn));
        } else {
          const tpBind = xanBindTparams(tps, tail(tail(sk)), new Map());
          const fk = xanTypeKind(fty, xanGeSmap(genv), xanGeDmap(genv), tpBind);
          if ((fk === null)) {
            return cons(null, "Could not resolve struct field type");
          } else {
            const inContract = al_eq(xanStMode(st), sym("off"));
            const checked = (
              al_bool((tps === null)) &&
              (
                al_bool((!al_truthy(xanBoolOrOptBoolP(fk)))) &&
                (
                  al_bool((!al_truthy(xanOptKindP(fk)))) &&
                  (
                    al_bool((!al_truthy(xanUnionKindP(fk)))) &&
                    (
                      al_bool((!al_truthy(xanTupleKindP(fk)))) &&
                      al_bool((!(al_truthy(xanUtdP(nth(0n, aks))) &&
                        al_truthy(xanT12KindHasInvP(fk, xanGeSmap(genv), xanGeDmap(genv))))))
                    )
                  )
                )
              )
            );
            const fieldGuarded = xanFieldTypeGuardedP(fty, tps);
            const rk = ((al_truthy(checked) && (!al_truthy(inContract))) ? fk : xanUtdKind(fk));
            const ar = xanStApp(
              st,
              ("sget:" + al_str(sn) + ":" + al_str(fidx)),
              cons(sym("sget"), cons(sn, fidx)),
              [sid],
              fk
            );
            const gid = head(ar);
            const s1 = tail(ar);
            const mayTrap = al_or(
              xanUtdP(nth(0n, aks)),
              () => (al_truthy(fieldGuarded) ? al_bool((!al_truthy(isRaw))) : null)
            );
            return xanLetOk(
              (s1e(
                (
                  al_truthy(mayTrap)
                    ? xanStEvent(s1, cons(sym("acc"), (al_str(sn) + ":" + al_str(fidx))), [sid])
                    : cons(true, s1)
                )
              ))(),
              (() => {
                const s1b = (
                  (al_truthy(checked) && al_eq(fk, sym("int")) && (!al_truthy(inContract)))
                    ? xanStAssumeRange(s1e, gid, intLo, intHi)
                    : s1e
                );
                const sd = ((al_at(s1b, 1n)).get(sid) ?? null);
                const s2 = (
                  (al_eq(al_at(sd, 0n), sym("app")) &&
                    pairp(al_at(sd, 1n)) &&
                    al_eq(head(al_at(sd, 1n)), sym("smake")) &&
                    al_eq(tail(al_at(sd, 1n)), sn))
                    ? xanT18LinkOptSmake(s1b, gid, nth(fidx, al_at(sd, 2n)), fk)
                    : s1b
                );
                return xanLetOk(
                  (asts(xanT12AccessorSts((al_truthy(xanUtdP(nth(0n, aks))) ? null : fty), gid, rk, s2, genv)))(),
                  xanVcEvalStructOp(sinfo, tail(brs), genv, expK, xanRevAppend(xanVcStsToBrs(asts, gid, rk, null), acc))
                );
              })()
            );
          }
        }
      }
    } else if (al_eq(kind, sym("with"))) {
      return xanVcEvalStructWith(sinfo, brs, genv, expK, acc, aids, aks, st, sn, tps, fspecs, isRaw, intLo, intHi);
    } else {
      return cons(null, "Unknown struct op");
    }
  }
}

/**
 * Symbolically evaluates one `S-with-f` updater branch for `xan-vc-eval-struct-op`, lowering it to `make-S` over the
 * projected fields so every accessor keeps working.
 */
export function xanVcEvalStructWith(sinfo: unknown, brs: unknown, genv: unknown, expK: unknown, acc: unknown, aids: unknown, aks: unknown, st: unknown, sn: unknown, tps: unknown, fspecs: unknown, isRaw: unknown, intLo: unknown, intHi: unknown): unknown {
  if ((!(xanProperListLen(aids) === 2n))) {
    return xanErrCat("Struct updater expects 2 args for ", al_str(sn));
  } else {
    const sk = xanStripUtd(nth(0n, aks));
    const sid = nth(0n, aids);
    const vid = nth(1n, aids);
    const vk = nth(1n, aks);
    const fidx = al_at(sinfo, 3n);
    const fty = al_at(sinfo, 4n);
    if ((!(pairp(sk) && al_eq(head(sk), sym("struct")) && al_eq(head(tail(sk)), sn)))) {
      return xanErrCat("Struct updater type mismatch for ", al_str(sn));
    } else {
      const tpBind = xanBindTparams(tps, tail(tail(sk)), new Map());
      const fk = xanTypeKind(fty, xanGeSmap(genv), xanGeDmap(genv), tpBind);
      const fg = xanFieldTypeGuardedP(fty, tps);
      if (((fk === null) || (!(al_truthy(xanKindGuardCompatP(vk, fk, true)))))) {
        return xanErrCat("Struct updater value type mismatch for ", al_str(sn));
      } else {
        return xanLetOk(
          (_ul(xanT14UtdInvArgs([vk], [vid], st, [fk], xanGeSmap(genv), xanGeDmap(genv), (al_str(sn) + "-with"))))(
            cchk(
              (
                al_eq(xanStMode(st), sym("off"))
                  ? xanVcContractGuardCheck([nth(0n, aks), vk], [sk, fk], [true, fg], (stringDowncase(al_str(sn)) + "-with-" + al_str(head(nth(fidx, fspecs)))))
                  : cons(true, null)
              )
            ),
            se(
              (
                (al_truthy(xanUtdP(nth(0n, aks))) || al_truthy(xanUtdP(vk)))
                  ? xanStEvent(st, cons(sym("with"), (al_str(sn) + ":" + al_str(fidx))), [sid, vid])
                  : cons(true, st)
              )
            ),
            brng(
              xanVcGuardIntArgs(
                [vid],
                [vk],
                [fk],
                [fg],
                intLo,
                intHi,
                se,
                (al_str(sn) + "-with i64" + (al_truthy(isRaw) ? " raw64" : " fix61"))
              )
            ),
            finv(
              xanT12ProveFieldInvs(
                [nth(fidx, fspecs)],
                [vid],
                [vk],
                brng,
                genv,
                (stringDowncase(al_str(sn)) + "-with-" + al_str(head(nth(fidx, fspecs))))
              )
            ),
            fr(xanVcBuildUpdatedFields(sn, fspecs, tpBind, sid, fidx, vid, 0n, finv, genv, null))
          ),
          (() => {
            const fids = head(fr);
            const s1 = tail(fr);
            const rk2 = (al_truthy(xanUtdP(nth(0n, aks))) ? xanUtdKind(sk) : sk);
            const ar = xanStApp(s1, ("smake:" + al_str(sn)), cons(sym("smake"), sn), fids, sk);
            return xanVcEvalStructOp(sinfo, tail(brs), genv, expK, cons([head(ar), rk2, tail(ar)], acc));
          })()
        );
      }
    }
  }
}

/** Build the field-ID vector for S-with-f(s, v) by projecting unchanged fields via sget and substituting v at fidx. */
export function xanVcBuildUpdatedFields(sn: unknown, fspecs: unknown, tpBind: unknown, sid: unknown, fidx: unknown, vid: unknown, cur: unknown, st: unknown, genv: unknown, acc: unknown): unknown {
  if ((fspecs === null)) {
    return cons(true, cons(reverse(acc), st));
  } else if ((cur === fidx)) {
    return xanVcBuildUpdatedFields(sn, tail(fspecs), tpBind, sid, fidx, vid, al_wrap((cur + 1n)), st, genv, cons(vid, acc));
  } else {
    const fk = xanTypeKind(tail(head(fspecs)), xanGeSmap(genv), xanGeDmap(genv), tpBind);
    if ((fk === null)) {
      return cons(null, "Could not resolve struct field type");
    } else {
      const ar = xanStApp(
        st,
        ("sget:" + al_str(sn) + ":" + al_str(cur)),
        cons(sym("sget"), cons(sn, cur)),
        [sid],
        fk
      );
      return xanVcBuildUpdatedFields(sn, tail(fspecs), tpBind, sid, fidx, vid, al_wrap((cur + 1n)), tail(ar), genv, cons(head(ar), acc));
    }
  }
}

/** Instantiate a monomorphic or polymorphic function signature against call-site argument and expected return kinds. */
export function xanVcInstFnSig(sig: unknown, aks: unknown, expK: unknown, smap: unknown, dmap: unknown, fname: unknown): unknown {
  const fnTps = al_at(sig, 8n);
  if ((fnTps === null)) {
    return cons(true, [al_at(sig, 1n), al_at(sig, 2n), null]);
  } else {
    const ptypes = al_at(sig, 9n);
    const retTy = al_at(sig, 10n);
    const tpSet = xanModBindSyms(fnTps, new Map());
    const ur0 = xanUnifyList(ptypes, aks, tpSet, new Map());
    if ((head(ur0) === null)) {
      return xanErrCat("Type mismatch in polymorphic call to ", al_str(fname));
    } else {
      const ur1 = ((!(expK === null)) ? xanUnifyOne(retTy, expK, tpSet, tail(ur0)) : ur0);
      if ((head(ur1) === null)) {
        return xanErrCat("Return type mismatch in polymorphic call to ", al_str(fname));
      } else {
        const tr = xanResolveTpArgs(fnTps, xanT12BindLengthTps(ptypes, retTy, fnTps, tail(ur1)), null);
        if ((head(tr) === null)) {
          return xanErrCat("Cannot infer type parameters in call to ", al_str(fname));
        } else if (al_truthy(xanT12KindsHaveRefP(tail(tr)))) {
          return xanErrCat("Cannot instantiate polymorphic function with refined type argument: ", al_str(fname));
        } else {
          const tpBind = xanBindTparams(fnTps, tail(tr), new Map());
          const pkr = xanTypedParamKindsIn(ptypes, smap, dmap, tpBind, null);
          const rk = xanTypeKind(retTy, smap, dmap, tpBind);
          if (((head(pkr) === null) || (rk === null))) {
            return xanErrCat("Could not instantiate polymorphic signature of ", al_str(fname));
          } else {
            return cons(true, [tail(pkr), rk, tpBind]);
          }
        }
      }
    }
  }
}

/**
 * Contracts never run, so a call inside a requires/ensures/decreases/law predicate must not lean on its parameter guards:
 * an unvalidated argument for a runtime-guarded (non-bool, non-any) parameter fails closed instead of being assumed.
 */
export function xanVcContractGuardCheck(aks: unknown, pkinds: unknown, gs: unknown, fname: unknown): unknown {
  if (((aks === null) || (pkinds === null) || (gs === null))) {
    return cons(true, null);
  } else if ((al_truthy(head(gs)) &&
    al_truthy(xanUtdP(head(aks))) &&
    (!(al_eq(head(pkinds), sym("any")))) &&
    (!al_truthy(xanBoolOrOptBoolP(head(pkinds)))))) {
    return cons(
      null,
      ("Contract calls " + al_str(fname) + " with an unvalidated argument for a runtime-guarded parameter; " + "contracts never run that guard, so the call is unmodeled (validate the value first)")
    );
  } else {
    return xanVcContractGuardCheck(tail(aks), tail(pkinds), tail(gs), fname);
  }
}

/** User Function Call Evaluator (Preconditions, Termination, IH / Non-Rec Inlining) */
export function xanVcEvalFnCall(fname: unknown, brs: unknown, genv: unknown, expK: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(brs);
    const aids = al_at(b, 0n);
    const aks = al_at(b, 1n);
    const st0 = al_at(b, 2n);
    const sig = (xanGeTsigs(genv).get(fname) ?? null);
    const pnames = al_at(sig, 0n);
    const formalRetK = al_at(sig, 2n);
    const reqs = al_at(sig, 3n);
    const ens = al_at(sig, 4n);
    const decs = al_at(sig, 5n);
    const isRec = al_at(sig, 6n);
    return xanLetOk(
      (inst(xanVcInstFnSig(sig, aks, expK, xanGeSmap(genv), xanGeDmap(genv), fname)))(),
      (() => {
        const pkinds = al_at(inst, 0n);
        const rawRetK = al_at(inst, 1n);
        const retK = xanUnwrapSingleVal(rawRetK);
        const instTpBind = al_at(inst, 2n);
        const gCall = (
          xanGeFnmap(genv).has(fname)
            ? (() => {
              const dc = (xanGeFnmap(genv).get(fname) ?? null);
              const otctx = xanGeTctx(genv);
              const ntctx = [
                al_at(otctx, 0n),
                al_at(otctx, 1n),
                instTpBind,
                xanModBindSyms(al_at(dc, 10n), new Map()),
                xanModBindSyms(al_at(dc, 11n), new Map())
              ];
              return xanGeWithInline(genv, xanGeIdepth(genv), ntctx);
            })()
            : xanGeWithScope(genv, xanGeIdepth(genv), instTpBind)
        );
        const gs = xanSigParamGuards(sig);
        const retGuarded = (
          al_bool((!al_truthy(xanSigRetBareTparamP(sig)))) &&
          al_bool((!al_truthy(xanValuesKindP(formalRetK))))
        );
        const resK = xanUnwrapSingleVal(xanMarkPolyRetKind(al_at(sig, 10n), rawRetK, al_at(sig, 8n)));
        const inContract = al_eq(xanStMode(st0), sym("off"));
        const boolNtId = (
          xanGeFnmap(genv).has(fname)
            ? xanVcBoolNtIdBodyP(al_at((xanGeFnmap(genv).get(fname) ?? null), 9n))
            : null
        );
        const outK = (
          ((al_truthy(inContract) && (!al_truthy(xanValuesKindP(resK)))) ||
            (al_truthy(boolNtId) && (!al_truthy(xanValuesKindP(resK)))))
            ? xanUtdKind(resK)
            : resK
        );
        return xanLetOk(
          (cAr(xanT18CheckContainerArgs(aids, aks, pkinds, st0, gCall, fname, null)))(),
          (() => {
            const st0_2 = head(cAr);
            const aks_2 = tail(cAr);
            return xanLetOk(
              (tchk(xanVcCheckArgKinds(aks_2, pkinds, fname)))(
                _ul(
                  xanT14UtdInvArgs(
                    aks_2,
                    aids,
                    st0_2,
                    pkinds,
                    xanGeSmap(genv),
                    xanGeDmap(genv),
                    ("call to " + al_str(fname))
                  )
                ),
                cchk(
                  (
                    al_truthy(inContract)
                      ? xanVcContractGuardCheck(aks_2, pkinds, xanSigParamGuardedP(sig), fname)
                      : cons(true, null)
                  )
                ),
                stA0(
                  xanVcGuardIntArgs(
                    aids,
                    aks_2,
                    pkinds,
                    gs,
                    xanFxMin(),
                    xanFxMax(),
                    st0_2,
                    ("call to " + al_str(fname) + " i64 arg fix61")
                  )
                ),
                stA(
                  (
                    (instTpBind === null)
                      ? cons(true, stA0)
                      : xanT12ProveSymsetArgs(aids, aks_2, pkinds, stA0, gCall, fname)
                  )
                )
              ),
              (() => {
                const cenv = xanVcBindCallEnv(pnames, aids, aks_2, pkinds, gs, new Map());
                return xanLetOk(
                  (st1r(xanVcProvePredsOnSt(reqs, cenv, xanStEvOff(stA), gCall, ("requires of " + al_str(fname)))))(),
                  (() => {
                    const st1 = xanStEvRestore(st1r, stA);
                    if (al_eq(fname, xanGeCurFn(genv))) {
                      return xanLetOk(
                        (s3r(
                          (
                            (!(xanGeCurDecs(genv) === null))
                              ? xanLetOk(
                                (mr(xanVcEvalMeasures(decs, cenv, xanStEvOff(st1), gCall, null)))(),
                                (() => {
                                  const argDecs = head(mr);
                                  const s2 = tail(mr);
                                  return xanLetOk(
                                    (nn1(xanVcProveAllNonneg(xanGeCurDecs(genv), s2, "decreases current")))(nn2(xanVcProveAllNonneg(argDecs, nn1, "decreases recursive"))),
                                    xanVcProveLexDec(xanGeCurDecs(genv), argDecs, nn2)
                                  );
                                })()
                              )
                              : xanVcProveAdtDec(xanGeCurAdts(genv), aids, st1)
                          )
                        ))(),
                        (() => {
                          const s3 = xanStEvRestore(s3r, st1);
                          const ar = xanStApp(s3, ("fn:" + al_str(fname)), cons(sym("fn"), fname), aids, retK);
                          const rid = head(ar);
                          return xanLetOk(
                            (s4e(xanStEvent(tail(ar), cons(sym("call"), al_str(fname)), aids)))(),
                            (() => {
                              const s4 = (al_truthy(inContract) ? s4e : (al_eq(xanUnwrapSingleVal(formalRetK), sym("int")) ? xanStAssumeRange(s4e, rid, xanFxMin(), xanFxMax()) : ((al_truthy(retGuarded) && al_truthy(xanTupleKindP(resK))) ? xanStAssumeTupleLen(s4e, rid, resK) : s4e)));
                              const ihEnv = mapPut(cenv, sym("result"), cons(rid, resK));
                              return xanLetOk(
                                (ihr(xanVcAssumePreds((al_truthy(inContract) ? null : ens), ihEnv, [xanStEvOff(s4)], gCall)))(),
                                xanVcEvalFnCall(fname, tail(brs), genv, expK, xanRevAppend(xanVcStsToBrs(xanStEvRestoreList(ihr, s4, null), rid, outK, null), acc))
                              );
                            })()
                          );
                        })()
                      );
                    } else if (((!al_truthy(isRec)) && (xanGeIdepth(genv) < 4n) && xanGeFnmap(genv).has(fname))) {
                      const d = (xanGeFnmap(genv).get(fname) ?? null);
                      const genvIn = xanGeWithInline(gCall, al_wrap((xanGeIdepth(genv) + 1n)), xanGeTctx(gCall));
                      return xanLetOk(
                        (ir(xanVcEvalProgn(al_at(d, 9n), cenv, st1, genvIn, retK)))(gr(xanVcGuardRetBrs(ir, retK, retGuarded, null))),
                        xanVcEvalFnCall(fname, tail(brs), genv, expK, xanRevAppend(gr, acc))
                      );
                    } else {
                      const ar = xanStApp(st1, ("fn:" + al_str(fname)), cons(sym("fn"), fname), aids, retK);
                      const rid = head(ar);
                      return xanLetOk(
                        (s2e(xanStEvent(tail(ar), cons(sym("call"), al_str(fname)), aids)))(),
                        (() => {
                          const s2 = (al_truthy(inContract) ? s2e : (al_eq(xanUnwrapSingleVal(formalRetK), sym("int")) ? xanStAssumeRange(s2e, rid, xanFxMin(), xanFxMax()) : ((al_truthy(retGuarded) && al_truthy(xanTupleKindP(resK))) ? xanStAssumeTupleLen(s2e, rid, resK) : s2e)));
                          const eEnv = mapPut(cenv, sym("result"), cons(rid, resK));
                          return xanLetOk(
                            (er(xanVcAssumePreds((al_truthy(inContract) ? null : ens), eEnv, [xanStEvOff(s2)], gCall)))(),
                            xanVcEvalFnCall(fname, tail(brs), genv, expK, xanRevAppend(xanVcStsToBrs(xanStEvRestoreList(er, s2, null), rid, outK, null), acc))
                          );
                        })()
                      );
                    }
                  })()
                );
              })()
            );
          })()
        );
      })()
    );
  }
}

/**
 * Allocate fresh symbolic variables for a function's or lambda's parameters with per-param runtime-guard flags;
 * unguarded (bare lambda) and bool/(? bool) parameters are bound as unvalidated (utd) without fix61/tuple assumptions.
 */
export function xanVcAllocParamsG(pnames: unknown, pkinds: unknown, pguards: unknown, idx: unknown, st: unknown, env: unknown, pids: unknown, adtPs: unknown, boundI64P: unknown): unknown {
  if ((pnames === null)) {
    return [st, env, reverse(pids), reverse(adtPs)];
  } else {
    const pn = head(pnames);
    const pk = head(pkinds);
    const pg = (pairp(pguards) ? head(pguards) : true);
    const nextPgs = (pairp(pguards) ? tail(pguards) : null);
    const ar = xanStAllocFresh(st, [sym("var"), al_str(pn), xanT12TermKindView(xanStripUtd(pk))]);
    const vid = head(ar);
    const s1 = ((al_truthy(pg) && al_truthy(boundI64P) && al_eq(pk, sym("int"))) ? xanStAssumeRange(tail(ar), vid, xanFxMin(), xanFxMax()) : ((al_truthy(pg) && al_truthy(xanTupleKindP(pk))) ? xanStAssumeTupleLen(tail(ar), vid, pk) : tail(ar)));
    const bk = ((!al_truthy(pg)) ? xanUtdKind(pk) : ((al_truthy(xanBoolOrOptBoolP(pk)) || al_truthy(xanKindHasAnyP(pk))) ? xanUtdKind(pk) : pk));
    const nadt = (
      (al_truthy(pg) && pairp(pk) && al_eq(head(pk), sym("data")))
        ? cons(cons(idx, vid), adtPs)
        : adtPs
    );
    return xanVcAllocParamsG(tail(pnames), tail(pkinds), nextPgs, al_wrap((idx + 1n)), s1, mapPut(env, pn, cons(vid, bk)), cons(vid, pids), nadt, boundI64P);
  }
}

/**
 * Allocate fresh symbolic variables for a function's parameters, assuming fix61 bounds on i64 and exact vlen on tuples;
 * `bool` and `(? bool)` parameters are never canonicalized at entry, so they are bound as unvalidated (V-04/H2).
 */
export function xanVcAllocParams(pnames: unknown, pkinds: unknown, idx: unknown, st: unknown, env: unknown, pids: unknown, adtPs: unknown, boundI64P: unknown): unknown {
  return xanVcAllocParamsG(pnames, pkinds, null, idx, st, env, pids, adtPs, boundI64P);
}

/**
 * Discharge return compatibility and fix61 bounds across all slots of a multi-value (values T1 ... TN) return.
 * Only guarded lambda `-> (values ...)` may promote `(utd . int)` via its runtime slot guard (a logged or justified 'fix
 * trap event; any other checked slot's guard on an unvalidated value is a trap event too); unguarded
 * `def -> (values ...)` rejects unvalidated slots.
 */
export function xanVcCheckValuesRetRanges(aids: unknown, aks: unknown, rks: unknown, guardedRetP: unknown, st: unknown, nm: unknown): unknown {
  if (((aids === null) && (rks === null))) {
    return cons(true, st);
  } else if (((aids === null) || (rks === null))) {
    return cons(null, ("Return values arity mismatch in " + nm));
  } else {
    const aid = head(aids);
    const ak = head(aks);
    const rk = head(rks);
    if ((!(al_truthy(xanKindGuardCompatP(ak, rk, null))))) {
      return cons(
        null,
        ("Return values slot type mismatch in " + nm + ": expected " + al_str(rk) + ", got " + al_str(ak))
      );
    } else if ((al_truthy(xanKindOptOrUnionHasIntP(rk)) && al_truthy(xanUtdP(ak)))) {
      return cons(null, ("Unvalidated value cannot be returned as " + al_str(rk) + " in " + nm));
    } else if (((guardedRetP === null) && al_truthy(xanUtdP(ak)))) {
      return cons(null, ("Unvalidated value cannot be returned in unguarded (values ...) slot in " + nm));
    } else {
      return xanLetOk(
        (s1(
          ((al_truthy(guardedRetP) && al_eq(rk, sym("int")) && al_truthy(xanUtdP(ak))) ? xanLetOk(
            (se(xanStEvent(st, sym("fix"), [aid])))(),
            cons(true, xanStAssumeRange(se, aid, xanFxMin(), xanFxMax()))
          ) : ((al_truthy(guardedRetP) &&
            al_truthy(xanUtdP(ak)) &&
            (!(al_eq(rk, sym("any")))) &&
            (!al_truthy(xanBoolOrOptBoolP(rk)))) ? xanStEvent(st, xanEvGuardKind(rk), [aid]) : ((al_eq(ak, sym("int")) && (al_eq(rk, sym("int")) || al_truthy(xanKindOptOrUnionHasIntP(rk)))) ? xanVcProveRange(st, aid, xanFxMin(), xanFxMax(), ("return values i64 fix61 in " + nm)) : cons(true, st))))
        ))(),
        xanVcCheckValuesRetRanges(tail(aids), tail(aks), tail(rks), guardedRetP, s1, nm)
      );
    }
  }
}

/** Check return type, fix61 return bounds and ensures on every exit branch; rejects ensures on multi-value returns. */
export function xanVcCheckEnsuresOnBrs(brs: unknown, retK: unknown, ens: unknown, baseEnv: unknown, genv: unknown, nm: unknown, allowBoolId: unknown, vcAcc: unknown, certAcc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, cons(vcAcc, certAcc));
  } else {
    const b = head(brs);
    const rid = al_at(b, 0n);
    const rk = al_at(b, 1n);
    const st = al_at(b, 2n);
    const effRet = xanUnwrapSingleVal(retK);
    const guardedRetP = al_bool((!al_truthy(xanValuesKindP(retK))));
    return xanLetOk(
      (cRr(xanT18CheckContainerRet(rid, rk, retK, st, genv, al_str(nm))))(stR(xanVcCheckRetValueEx(rid, tail(cRr), retK, guardedRetP, allowBoolId, head(cRr), al_str(nm)))),
      ((ens === null) ? xanVcCheckEnsuresOnBrs(tail(brs), retK, ens, baseEnv, genv, nm, allowBoolId, al_wrap((vcAcc + al_at(stR, 6n))), al_wrap((certAcc + al_at(stR, 7n)))) : (al_truthy(xanMultiValuesKindP(effRet)) ? cons(
        null,
        ("Verification error in " + al_str(nm) + ": ensures is not supported on multi-value (values ...) return")
      ) : (() => {
        const resEnvK = ((al_truthy(xanOptKindP(effRet)) &&
          (al_eq(rk, sym("null")) || al_truthy(xanNonnullValidatedKindP(rk)))) ? rk : ((al_truthy(xanUnionKindP(effRet)) && (!al_truthy(xanUtdP(rk)))) ? rk : effRet));
        const eenv = mapPut(baseEnv, sym("result"), cons(rid, resEnvK));
        return xanLetOk(
          (sf(xanVcProvePredsOnSt(ens, eenv, xanStEvOff(stR), genv, ("ensures in " + al_str(nm)))))(),
          xanVcCheckEnsuresOnBrs(tail(brs), retK, ens, baseEnv, genv, nm, allowBoolId, al_wrap((vcAcc + al_at(sf, 6n))), al_wrap((certAcc + al_at(sf, 7n))))
        );
      })()))
    );
  }
}

/** Progressively assume requires predicates across (env . state) pairs while narrowing non-null (? T) vars. */
export function xanVcAssumePredsEsts(preds: unknown, ests: unknown, genv: unknown): unknown {
  if ((preds === null)) {
    return cons(true, ests);
  } else {
    return xanLetOk(
      (r(xanVcCondMapEsts(head(preds), ests, genv, null, null)))(),
      xanVcAssumePredsEsts(tail(preds), head(r), genv)
    );
  }
}

/**
 * Evaluate a function's own `requires` clauses as a contract (mode 'off: no guard is assumed and no trap event is
 * logged, since compiled code never runs them), then reset every resulting (env . state) pair to an empty trap-event log
 * in normal mode, so the body (or each --equiv-orig pass) starts from the facts alone and never from a requires event.
 */
export function xanVcAssumeRequiresEsts(reqs: unknown, env0: unknown, st: unknown, genv: unknown): unknown {
  return xanLetOk(
    (ests(xanVcAssumePredsEsts(reqs, [cons(env0, xanStEvOff(st))], genv)))(),
    cons(true, xanStEvResetEsts(ests, null))
  );
}

/** Verify a single typed defun -> (cons t (vec has-spec vc-cnt cert-cnt)) | (cons nil err) */
export function xanVcVerifyTypedDefun(d: unknown, sig: unknown, smap: unknown, dmap: unknown, vmap: unknown, fnmap: unknown, tsigs: unknown, cg: unknown, sopmap: unknown, tmap: unknown, normAmap: unknown): unknown {
  const nm = al_at(d, 0n);
  const pnames = al_at(sig, 0n);
  const pkinds = al_at(sig, 1n);
  const retK = al_at(sig, 2n);
  const reqs = al_at(sig, 3n);
  const ens = al_at(sig, 4n);
  const decs = al_at(sig, 5n);
  const isRec = al_at(sig, 6n);
  const inMut = al_at(sig, 7n);
  const fnTps = al_at(d, 10n);
  const fnEps = al_at(d, 11n);
  const bnd = xanModBindSyms(pnames, new Map());
  const ebnd = mapPut(bnd, sym("result"), true);
  const cCalls = xanCollectCallsList(
    reqs,
    fnmap,
    bnd,
    xanCollectCallsList(ens, fnmap, ebnd, xanCollectCallsList(decs, fnmap, bnd, null))
  );
  if ((al_truthy(isRec) && al_truthy(inMut))) {
    return cons(
      null,
      ("Verification error in " + al_str(nm) + ": mutually recursive typed function is not supported")
    );
  } else if ((al_truthy(isRec) && (decs === null) && (!al_truthy(xanHasAdtKindP(pkinds))))) {
    return cons(
      null,
      ("Verification error in " + al_str(nm) + ": recursive typed function requires (decreases ...) or ADT structural param")
    );
  } else if (al_truthy(member(nm, cCalls))) {
    return cons(
      null,
      ("Verification error in " + al_str(nm) + ": function cannot call itself (or mutual cycle) inside requires/ensures/decreases")
    );
  } else {
    const st0 = xanStInit();
    const pv = xanVcAllocParams(pnames, pkinds, 0n, st0, new Map(), null, null, true);
    const st1 = al_at(pv, 0n);
    const env0 = al_at(pv, 1n);
    const pids = al_at(pv, 2n);
    const adtPs = al_at(pv, 3n);
    const tpBind = ((fnTps === null) ? null : xanBindFnTparams(fnTps, new Map()));
    const tctx = [tmap, normAmap, tpBind, xanModBindSyms(fnTps, new Map()), xanModBindSyms(fnEps, new Map())];
    const gCt = [smap, dmap, vmap, fnmap, tsigs, cg, null, pids, null, adtPs, 0n, sopmap, tctx];
    const g0 = [smap, dmap, vmap, fnmap, tsigs, cg, nm, pids, null, adtPs, 0n, sopmap, tctx];
    return xanLetOk(
      (reqEsts(xanVcAssumeRequiresEsts(reqs, env0, st1, gCt)))(),
      (
        (reqEsts === null)
          ? cons(
            null,
            ("Verification error in " + al_str(nm) + ": requires precondition is unsatisfiable (vacuous contract rejected)")
          )
          : xanVcVerifyDefunOnReqSts(d, sig, reqEsts, g0, gCt, decs, ens, retK, 0n, 0n)
      )
    );
  }
}

/** Return true if any parameter kind in a list is an ADT ('data) eligible for structural recursion. */
export function xanHasAdtKindP(ks: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if ((pairp(head(ks)) && al_eq(head(head(ks)), sym("data")))) {
    return true;
  } else {
    return xanHasAdtKindP(tail(ks));
  }
}

/** Evaluate entry decreases measures, symbolically run a defun body, and prove ensures over each requires branch. */
export function xanVcVerifyDefunOnReqSts(d: unknown, sig: unknown, reqEsts: unknown, g0: unknown, gCt: unknown, decs: unknown, ens: unknown, retK: unknown, vcAcc: unknown, certAcc: unknown): unknown {
  if ((reqEsts === null)) {
    return cons(
      true,
      [
        (
          al_bool((!(al_at(sig, 3n) === null))) ||
          (al_bool((!(ens === null))) || al_bool((!(decs === null))))
        ),
        vcAcc,
        certAcc
      ]
    );
  } else {
    const nm = al_at(d, 0n);
    const es = head(reqEsts);
    const env0 = head(es);
    const st = tail(es);
    return xanLetOk(
      (mr(
        (
          (!(decs === null))
            ? xanVcEvalMeasures(decs, env0, xanStEvOff(st), gCt, null)
            : cons(true, cons(null, st))
        )
      ))(
        stM0(
          (
            (decs === null)
              ? cons(true, tail(mr))
              : xanVcProveEntryMeasures(decs, env0, tail(mr), gCt, nm)
          )
        ),
        stM(cons(true, xanStEvRestore(stM0, st)))
      ),
      (() => {
        const curDecs = head(mr);
        const g1 = [
          al_at(g0, 0n),
          al_at(g0, 1n),
          al_at(g0, 2n),
          al_at(g0, 3n),
          al_at(g0, 4n),
          al_at(g0, 5n),
          al_at(g0, 6n),
          al_at(g0, 7n),
          curDecs,
          al_at(g0, 9n),
          0n,
          al_at(g0, 11n),
          al_at(g0, 12n)
        ];
        return xanLetOk(
          (br(xanVcEvalProgn(al_at(d, 9n), env0, stM, g1, retK)))(er(xanVcCheckEnsuresOnBrs(br, retK, ens, env0, gCt, nm, xanVcBoolNtIdBodyP(al_at(d, 9n)), 0n, 0n))),
          xanVcVerifyDefunOnReqSts(d, sig, tail(reqEsts), g0, gCt, decs, ens, retK, al_wrap((vcAcc + head(er))), al_wrap((certAcc + tail(er))))
        );
      })()
    );
  }
}

/**
 * Safety check for untyped pure functions (strict fail-closed whitelist: rejects trapping ops,
 * unproved arithmetic/vec/fx ops, bare nullary ADTs, non-values bind, non-exhaustive match,
 * recursion, and calls to typed/contracted functions)
 * Remove shadowed variable names from the untyped safety checker's constant-vector environment.
 */
export function xanDelSyms(syms: unknown, env: unknown): unknown {
  if ((syms === null)) {
    return env;
  } else {
    return xanDelSyms(tail(syms), mapDel(env, head(syms)));
  }
}

/** Recognize a constant (f64 <number>) literal form in the untyped safety checker. */
export function xanUntypedF64LitP(e: unknown): unknown {
  return (
    pairp(e)
      ? (
        al_truthy(xanProperListP(e))
          ? (
            al_eq(head(e), sym("f64")) &&
            (al_bool((xanProperListLen(tail(e)) === 1n)) && numberp(head(tail(e))))
          )
          : null
      )
      : null
  );
}

/** Verify a compile-time constant vector element satisfies its typed-vector domain in untyped code. */
export function xanUntypedElemConstOkP(vt: unknown, e: unknown): unknown {
  if (al_eq(vt, sym("u8vec"))) {
    return (numberp(e) && (al_bool((e >= 0n)) && al_bool((e <= 255n))));
  } else if (al_eq(vt, sym("i32vec"))) {
    return (numberp(e) && (al_bool((e >= xanI32Min())) && al_bool((e <= xanI32Max()))));
  } else if (al_eq(vt, sym("i64vec"))) {
    return (numberp(e) && (al_bool((e >= xanI64RawMin())) && al_bool((e <= xanI64RawMax()))));
  } else if ((al_eq(vt, sym("f32vec")) || al_eq(vt, sym("f64vec")))) {
    return (numberp(e) ? true : xanUntypedF64LitP(e));
  } else {
    return null;
  }
}

/** Verify every constant element in a literal list fits its target typed-vector domain. */
export function xanUntypedElemListOkP(vt: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xanUntypedElemConstOkP(vt, head(xs)))) {
    return xanUntypedElemListOkP(vt, tail(xs));
  } else {
    return null;
  }
}

/** Return true if a literal is an integer within signed 61-bit fixnum bounds. */
export function xanUntypedIsFxLit(x: unknown): unknown {
  return (numberp(x) && (al_bool((x >= xanFxMin())) && al_bool((x <= xanFxMax()))));
}

/** Check that every argument in a list is a provably safe integer-constant expression. */
export function xanUntypedIntConstListP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xanUntypedIntConstExprP(head(xs)))) {
    return xanUntypedIntConstListP(tail(xs));
  } else {
    return null;
  }
}

/** Check that an untyped arithmetic expression consists solely of integer constants with non-zero divisors. */
export function xanUntypedIntConstExprP(e: unknown): unknown {
  if (numberp(e)) {
    return true;
  } else if ((pairp(e) && al_truthy(xanProperListP(e)) && symbolp(head(e)))) {
    const hd = head(e);
    const args = tail(e);
    const alen = xanProperListLen(tail(e));
    if (((al_eq(hd, sym("+")) || al_eq(hd, sym("*"))) && (alen >= 2n))) {
      return xanUntypedIntConstListP(args);
    } else if ((al_eq(hd, sym("-")) && ((alen === 1n) || (alen === 2n)))) {
      return xanUntypedIntConstListP(args);
    } else if (((al_eq(hd, sym("/")) || al_eq(hd, sym("mod"))) &&
      (alen === 2n) &&
      numberp(nth(1n, args)) &&
      (!(nth(1n, args) === 0n)))) {
      return xanUntypedIntConstExprP(nth(0n, args));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Verify that a fixnum operation in untyped code operates on constant fixnums with no overflow or div-by-zero. */
export function xanUntypedFxConstOkP(op: unknown, args: unknown): unknown {
  if ((!(xanProperListLen(args) === 2n))) {
    return null;
  } else {
    const a = nth(0n, args);
    const b = nth(1n, args);
    if ((!(al_truthy(xanUntypedIsFxLit(a)) && al_truthy(xanUntypedIsFxLit(b))))) {
      return null;
    } else if (al_eq(op, sym("fx+"))) {
      return xanUntypedIsFxLit((a + b));
    } else if (al_eq(op, sym("fx-"))) {
      return xanUntypedIsFxLit((a - b));
    } else if (al_eq(op, sym("fx*"))) {
      return xanUntypedIsFxLit((a * b));
    } else if (al_eq(op, sym("fx/"))) {
      return ((!(b === 0n)) ? xanUntypedIsFxLit(al_div(a, b)) : null);
    } else if (al_eq(op, sym("fxmod"))) {
      return ((!(b === 0n)) ? xanUntypedIsFxLit(al_mod(a, b)) : null);
    } else if ((al_eq(op, sym("fx<")) ||
      al_eq(op, sym("fx<=")) ||
      al_eq(op, sym("fx>")) ||
      al_eq(op, sym("fx>=")) ||
      al_eq(op, sym("fx=")) ||
      al_eq(op, sym("fxand")) ||
      al_eq(op, sym("fxor")) ||
      al_eq(op, sym("fxxor")))) {
      return true;
    } else if (al_eq(op, sym("fxshl"))) {
      return ((b >= 0n) ? ((b <= 60n) ? xanUntypedIsFxLit((a * xanPow2Loop(b, 1n))) : null) : null);
    } else if (al_eq(op, sym("fxshr"))) {
      return (al_bool((b >= 0n)) && al_bool((b <= 60n)));
    } else {
      return null;
    }
  }
}

/** Recognize any i64-vec-*, i32-vec-*, u8-vec-*, f32-vec-*, or f64-vec-* operator name. */
export function xanIsTypedVecOpP(hd: unknown): unknown {
  const s = stringDowncase(al_str(hd));
  return al_or(
    xanStrStartsWithP(s, "i64-vec-"),
    () => al_or(
      xanStrStartsWithP(s, "i32-vec-"),
      () => al_or(
        xanStrStartsWithP(s, "u8-vec-"),
        () => al_or(xanStrStartsWithP(s, "f32-vec-"), () => xanStrStartsWithP(s, "f64-vec-"))
      )
    )
  );
}

/** Returns (cons vec-kind len) or nil */
export function xanUntypedConstVecInfo(expr: unknown, env: ReadonlyMap<string, unknown>): unknown {
  if (symbolp(expr)) {
    return al_map_get_or(env, expr, null);
  } else if ((pairp(expr) && al_truthy(xanProperListP(expr)) && symbolp(head(expr)))) {
    const hd = head(expr);
    const args = tail(expr);
    if (((al_eq(hd, sym("i64-vec-make")) ||
        al_eq(hd, sym("i32-vec-make")) ||
        al_eq(hd, sym("u8-vec-make")) ||
        al_eq(hd, sym("f32-vec-make")) ||
        al_eq(hd, sym("f64-vec-make"))) &&
      (xanProperListLen(args) === 2n))) {
      const vt = (() => {
        switch (hd) {
          case sym("i64-vec-make"):
          {
            return sym("i64vec");
          }
          case sym("i32-vec-make"):
          {
            return sym("i32vec");
          }
          case sym("u8-vec-make"):
          {
            return sym("u8vec");
          }
          case sym("f32-vec-make"):
          {
            return sym("f32vec");
          }
          default:
          {
            return sym("f64vec");
          }
        }
      })();
      const n = nth(0n, args);
      const v = nth(1n, args);
      if ((numberp(n) &&
        (n >= 0n) &&
        (n <= xanVcVecCapFor(vt)) &&
        al_truthy(xanUntypedElemConstOkP(vt, v)))) {
        return cons(vt, n);
      } else {
        return null;
      }
    } else if (((al_eq(hd, sym("i64-vec-set")) ||
        al_eq(hd, sym("i32-vec-set")) ||
        al_eq(hd, sym("u8-vec-set")) ||
        al_eq(hd, sym("f32-vec-set")) ||
        al_eq(hd, sym("f64-vec-set"))) &&
      (xanProperListLen(args) === 3n))) {
      const want = (() => {
        switch (hd) {
          case sym("i64-vec-set"):
          {
            return sym("i64vec");
          }
          case sym("i32-vec-set"):
          {
            return sym("i32vec");
          }
          case sym("u8-vec-set"):
          {
            return sym("u8vec");
          }
          case sym("f32-vec-set"):
          {
            return sym("f32vec");
          }
          default:
          {
            return sym("f64vec");
          }
        }
      })();
      const vi = xanUntypedConstVecInfo(head(args), env);
      if (((!(vi === null)) && al_eq(head(vi), want))) {
        return vi;
      } else {
        return null;
      }
    } else if (((al_eq(hd, sym("i64-vec-from-list")) ||
        al_eq(hd, sym("i32-vec-from-list")) ||
        al_eq(hd, sym("u8-vec-from-list")) ||
        al_eq(hd, sym("f32-vec-from-list")) ||
        al_eq(hd, sym("f64-vec-from-list"))) &&
      (xanProperListLen(args) === 1n))) {
      const vt = (() => {
        switch (hd) {
          case sym("i64-vec-from-list"):
          {
            return sym("i64vec");
          }
          case sym("i32-vec-from-list"):
          {
            return sym("i32vec");
          }
          case sym("u8-vec-from-list"):
          {
            return sym("u8vec");
          }
          case sym("f32-vec-from-list"):
          {
            return sym("f32vec");
          }
          default:
          {
            return sym("f64vec");
          }
        }
      })();
      const a = head(args);
      const els = ((pairp(a) && al_eq(head(a), sym("quote")) && al_truthy(xanProperListP(head(tail(a))))) ? head(tail(a)) : ((pairp(a) && al_eq(head(a), sym("list")) && al_truthy(xanProperListP(tail(a)))) ? tail(a) : sym("bad")));
      if (((!(al_eq(els, sym("bad")))) &&
        (xanProperListLen(els) <= xanVcVecCapFor(vt)) &&
        al_truthy(xanUntypedElemListOkP(vt, els)))) {
        return cons(vt, xanProperListLen(els));
      } else {
        return null;
      }
    } else if (((al_eq(hd, sym("i32-vec-add")) ||
        al_eq(hd, sym("f32-vec-add")) ||
        al_eq(hd, sym("f64-vec-add"))) &&
      (xanProperListLen(args) === 2n))) {
      const want = (() => {
        switch (hd) {
          case sym("i32-vec-add"):
          {
            return sym("i32vec");
          }
          case sym("f32-vec-add"):
          {
            return sym("f32vec");
          }
          default:
          {
            return sym("f64vec");
          }
        }
      })();
      const v1 = xanUntypedConstVecInfo(nth(0n, args), env);
      const v2 = xanUntypedConstVecInfo(nth(1n, args), env);
      if (((!(v1 === null)) &&
        (!(v2 === null)) &&
        al_eq(head(v1), want) &&
        al_eq(head(v2), want) &&
        (tail(v1) === tail(v2)))) {
        return v1;
      } else {
        return null;
      }
    } else if (((al_eq(hd, sym("f32-vec-scale")) || al_eq(hd, sym("f64-vec-scale"))) &&
      (xanProperListLen(args) === 2n))) {
      const want = (al_eq(hd, sym("f32-vec-scale")) ? sym("f32vec") : sym("f64vec"));
      const vi = xanUntypedConstVecInfo(nth(0n, args), env);
      const k = nth(1n, args);
      if (((!(vi === null)) && al_eq(head(vi), want) && al_truthy(xanUntypedF64LitP(k)))) {
        return vi;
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

/** Require untyped match expressions to include at least one unguarded irrefutable catch-all clause. */
export function xanUntypedMatchHasCatchallP(cls: unknown, vmap: unknown): unknown {
  if ((cls === null)) {
    return null;
  } else {
    const sr = xanSplitMatchClause(head(cls));
    if ((al_truthy(al_at(sr, 0n)) &&
      (!(al_truthy(al_at(sr, 2n)))) &&
      al_truthy(xanPatIrrefutableP(al_at(sr, 1n), vmap)))) {
      return true;
    } else {
      return xanUntypedMatchHasCatchallP(tail(cls), vmap);
    }
  }
}

/** Run the fail-closed untyped safety whitelist across a sequence of expressions. */
export function xanUntypedSafetyList(xs: unknown, bvars: unknown, env: unknown, tsigs: unknown, vmap: unknown, sopmap: unknown, fnmap: unknown, ctx: unknown): unknown {
  if ((xs === null)) {
    return cons(true, null);
  } else {
    return xanLetOk(
      (r(xanUntypedSafetyExpr(head(xs), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
      xanUntypedSafetyList(tail(xs), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
    );
  }
}

/** Audit untyped let/let* /par-let bindings while tracking statically known constant-vector lengths. */
export function xanUntypedSafetyBinds(bs: unknown, bvars: unknown, outBvars: unknown, env: unknown, outEnv: unknown, seqP: unknown, tsigs: unknown, vmap: unknown, sopmap: unknown, fnmap: unknown, ctx: unknown): unknown {
  if ((bs === null)) {
    return cons(true, cons(outBvars, outEnv));
  } else {
    const b = head(bs);
    const lp = xanLetLhsParts(head(b));
    const nm = head(lp);
    const ty = tail(lp);
    const rhs = head(tail(b));
    const curBv = (al_truthy(seqP) ? outBvars : bvars);
    const curEnv = (al_truthy(seqP) ? outEnv : env);
    return xanLetOk(
      (r(xanUntypedSafetyExpr(rhs, curBv, curEnv, tsigs, vmap, sopmap, fnmap, ctx)))(),
      (() => {
        const vi = xanUntypedConstVecInfo(rhs, curEnv);
        const want = (al_truthy(ty) ? xanTypeKind(ty, null, null, null) : null);
        const got = ((!(vi === null)) ? head(vi) : (stringp(rhs) ? sym("str") : (((rhs === null) || al_eq(rhs, true)) ? sym("bool") : (al_truthy(xanUntypedIntConstExprP(rhs)) ? sym("int") : null))));
        const nbv = mapPut(outBvars, nm, true);
        const nenv = ((!(vi === null)) ? mapPut(outEnv, nm, vi) : mapDel(outEnv, nm));
        if ((al_truthy(ty) &&
          (!(al_eq(want, sym("any")) ||
            (al_truthy(want) && al_truthy(got) && al_truthy(xanKindCompatP(got, want))))))) {
          return cons(null, ("Cannot verify typed let binding " + al_str(nm) + " in untyped " + ctx));
        } else {
          return xanUntypedSafetyBinds(tail(bs), bvars, nbv, env, nenv, seqP, tsigs, vmap, sopmap, fnmap, ctx);
        }
      })()
    );
  }
}

/** Fail an untyped-function safety audit with a "Safety error in untyped <ctx>: <msg>" Result. */
// local
function xanUsFail(ctx: unknown, msg: unknown): unknown {
  return cons(null, ("Safety error in untyped " + ctx + ": " + msg));
}

/** Strict fail-closed safety checker for untyped pure functions, rejecting trapping ops, recursion, and typed-callee calls. */
export function xanUntypedSafetyExpr(expr: unknown, bvars: unknown, env: unknown, tsigs: unknown, vmap: unknown, sopmap: unknown, fnmap: unknown, ctx: unknown): unknown {
  if ((numberp(expr) || stringp(expr) || (expr === null) || al_eq(expr, true) || vecp(expr))) {
    return cons(true, null);
  } else if (symbolp(expr)) {
    if (bvars.has(expr)) {
      return cons(true, null);
    } else if (vmap.has(expr)) {
      return xanUsFail(ctx, ("nullary/ADT constructor '" + al_str(expr) + "' cannot be used bare in expression position"));
    } else {
      return xanUsFail(ctx, ("unbound or unverified symbol '" + al_str(expr) + "'"));
    }
  } else if ((!pairp(expr))) {
    return xanUsFail(ctx, "unsupported literal value");
  } else if ((!al_truthy(xanProperListP(expr)))) {
    return xanUsFail(ctx, "improper list expression");
  } else {
    const hd = head(expr);
    const args = tail(expr);
    const alen = xanProperListLen(args);
    if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")))) {
      return cons(true, null);
    } else if (al_eq(hd, sym("__xan_float"))) {
      return xanUsFail(ctx, "unsupported float literal syntax in Alien");
    } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*")))) {
      return xanLetOk(
        (br(xanUntypedSafetyBinds(head(args), bvars, bvars, env, env, al_eq(hd, sym("let*")), tsigs, vmap, sopmap, fnmap, ctx)))(),
        xanUntypedSafetyList(tail(args), head(br), tail(br), tsigs, vmap, sopmap, fnmap, ctx)
      );
    } else if ((al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let")))) {
      const rawVars = head(args);
      const prod = head(tail(args));
      const body = tail(tail(args));
      return xanLetOk(
        (bv(xanParseBindSpecs(rawVars, (al_str(hd) + " in " + ctx))))(),
        (al_truthy(al_at(bv, 2n)) ? xanUsFail(ctx, ("typed " + al_str(hd) + " binders require type annotations on enclosing function")) : ((!(pairp(prod) &&
          al_eq(head(prod), sym("values")) &&
          al_truthy(xanProperListP(prod)) &&
          (xanProperListLen(al_at(bv, 0n)) === xanProperListLen(tail(prod))))) ? xanUsFail(ctx, (al_str(hd) + " requires (values ...) producer with matching arity")) : xanLetOk(
          (pr(xanUntypedSafetyList(tail(prod), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
          xanUntypedSafetyList(body, xanModBindSyms(al_at(bv, 0n), bvars), xanDelSyms(al_at(bv, 0n), env), tsigs, vmap, sopmap, fnmap, ctx)
        )))
      );
    } else if ((al_eq(hd, sym("if")) && ((alen === 2n) || (alen === 3n)))) {
      return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if (((al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena"))) && (alen >= 1n))) {
      return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if ((al_eq(hd, sym("and")) || al_eq(hd, sym("or")))) {
      return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if ((al_eq(hd, sym("not")) && (alen === 1n))) {
      return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if (al_eq(hd, sym("cond"))) {
      return xanUntypedSafetyCond(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if ((al_eq(hd, sym("case")) && (alen >= 2n))) {
      return xanLetOk(
        (ccr(xanCaseValidateClauses(tail(args), null, null)))(sr(xanUntypedSafetyExpr(head(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx))),
        xanUntypedSafetyCase(tail(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
      );
    } else if ((al_eq(hd, sym("match")) && (alen >= 2n))) {
      if ((!(al_truthy(xanUntypedMatchHasCatchallP(tail(args), vmap))))) {
        return xanUsFail(ctx, "match requires an unconditional wildcard/variable catch-all clause");
      } else {
        return xanLetOk(
          (sr(xanUntypedSafetyExpr(head(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
          xanUntypedSafetyMatch(tail(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        );
      }
    } else if (tsigs.has(hd)) {
      const sig = (tsigs.get(hd) ?? null);
      if (((al_at(sig, 0n) === null) &&
        (al_at(sig, 3n) === null) &&
        (al_at(sig, 8n) === null) &&
        (alen === 0n))) {
        return cons(true, null);
      } else {
        return xanUsFail(ctx, ("cannot call typed/contracted function '" + al_str(hd) + "' from untyped function (add type annotations to caller)"));
      }
    } else if (((al_eq(hd, sym("null")) ||
        al_eq(hd, sym("pairp")) ||
        al_eq(hd, sym("numberp")) ||
        al_eq(hd, sym("fixnump")) ||
        al_eq(hd, sym("stringp")) ||
        al_eq(hd, sym("symbolp")) ||
        al_eq(hd, sym("vecp")) ||
        al_eq(hd, sym("pvecp")) ||
        al_eq(hd, sym("mapp")) ||
        al_eq(hd, sym("pidp")) ||
        al_eq(hd, sym("f64p")) ||
        al_eq(hd, sym("slicep")) ||
        al_eq(hd, sym("strbufp")) ||
        al_eq(hd, sym("ext-bytes-p")) ||
        al_eq(hd, sym("mut-bytes-p")) ||
        al_eq(hd, sym("functionp")) ||
        al_eq(hd, sym("i64-vecp")) ||
        al_eq(hd, sym("f64-vecp")) ||
        al_eq(hd, sym("f32-vecp")) ||
        al_eq(hd, sym("i32-vecp")) ||
        al_eq(hd, sym("u8-vecp")) ||
        al_eq(hd, sym("str"))) &&
      (alen === 1n))) {
      return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if (((al_eq(hd, sym("equal")) || al_eq(hd, sym("cons"))) && (alen === 2n))) {
      return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if ((al_eq(hd, sym("list")) || al_eq(hd, sym("vec")))) {
      return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if ((al_eq(hd, sym("map")) && (al_mod(alen, 2n) === 0n))) {
      return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if (((al_eq(hd, sym("make-map")) || al_eq(hd, sym("pvec-empty"))) && (alen === 0n))) {
      return cons(true, null);
    } else if ((al_eq(hd, sym("f64")) && (alen === 1n) && numberp(head(args)))) {
      return cons(true, null);
    } else if ((al_eq(hd, sym("fx+")) ||
      al_eq(hd, sym("fx-")) ||
      al_eq(hd, sym("fx*")) ||
      al_eq(hd, sym("fx/")) ||
      al_eq(hd, sym("fxmod")) ||
      al_eq(hd, sym("fx<")) ||
      al_eq(hd, sym("fx<=")) ||
      al_eq(hd, sym("fx>")) ||
      al_eq(hd, sym("fx>=")) ||
      al_eq(hd, sym("fx=")) ||
      al_eq(hd, sym("fxand")) ||
      al_eq(hd, sym("fxor")) ||
      al_eq(hd, sym("fxxor")) ||
      al_eq(hd, sym("fxshl")) ||
      al_eq(hd, sym("fxshr")))) {
      if (al_truthy(xanUntypedFxConstOkP(hd, args))) {
        return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
      } else {
        return xanUsFail(ctx, ("unprovable fixnum bounds/overflow in (" + al_str(hd) + " ...)"));
      }
    } else if ((al_eq(hd, sym("+")) ||
      al_eq(hd, sym("-")) ||
      al_eq(hd, sym("*")) ||
      al_eq(hd, sym("/")) ||
      al_eq(hd, sym("mod")))) {
      if (al_truthy(xanUntypedIntConstExprP(expr))) {
        return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
      } else {
        return xanUsFail(ctx, ("unprovable integer operands/divisor in (" + al_str(hd) + " ...)"));
      }
    } else if ((al_eq(hd, sym("<")) ||
      al_eq(hd, sym("<=")) ||
      al_eq(hd, sym(">")) ||
      al_eq(hd, sym(">=")) ||
      al_eq(hd, sym("=")))) {
      if (((alen === 2n) && al_truthy(xanUntypedIntConstListP(args)))) {
        return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
      } else {
        return xanUsFail(ctx, ("unprovable integer comparison in (" + al_str(hd) + " ...)"));
      }
    } else if ((al_eq(hd, sym("eq")) && (alen === 2n))) {
      const a = nth(0n, args);
      const b = nth(1n, args);
      if (((pairp(a) && al_eq(head(a), sym("quote")) && symbolp(head(tail(a)))) ||
        (pairp(b) && al_eq(head(b), sym("quote")) && symbolp(head(tail(b)))) ||
        (a === null) ||
        (b === null) ||
        al_eq(a, true) ||
        al_eq(b, true) ||
        al_truthy(xanUntypedIsFxLit(a)) ||
        al_truthy(xanUntypedIsFxLit(b)))) {
        return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
      } else {
        return xanUsFail(ctx, "eq on potentially heap/bigint values");
      }
    } else {
      return xanUntypedSafetyOps(hd, args, alen, expr, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    }
  }
}

/**
 * Untyped safety audit of typed vector ops (constant caps, kinds and bounds) and arity-checked untyped user calls,
 * failing closed on every other unverified or potentially trapping op.
 */
export function xanUntypedSafetyOps(hd: unknown, args: unknown, alen: unknown, expr: unknown, bvars: unknown, env: unknown, tsigs: unknown, vmap: unknown, sopmap: unknown, fnmap: unknown, ctx: unknown): unknown {
  if ((al_eq(hd, sym("i64-vec-make")) ||
    al_eq(hd, sym("i32-vec-make")) ||
    al_eq(hd, sym("u8-vec-make")) ||
    al_eq(hd, sym("f32-vec-make")) ||
    al_eq(hd, sym("f64-vec-make")))) {
    const vt = (() => {
      switch (hd) {
        case sym("i64-vec-make"):
        {
          return sym("i64vec");
        }
        case sym("i32-vec-make"):
        {
          return sym("i32vec");
        }
        case sym("u8-vec-make"):
        {
          return sym("u8vec");
        }
        case sym("f32-vec-make"):
        {
          return sym("f32vec");
        }
        default:
        {
          return sym("f64vec");
        }
      }
    })();
    if (((alen === 2n) &&
      numberp(nth(0n, args)) &&
      (nth(0n, args) >= 0n) &&
      (nth(0n, args) <= xanVcVecCapFor(vt)) &&
      al_truthy(xanUntypedElemConstOkP(vt, nth(1n, args))))) {
      return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else {
      return xanUsFail(ctx, ("unprovable cap/element domain in " + al_str(hd)));
    }
  } else if ((al_eq(hd, sym("i64-vec-from-list")) ||
    al_eq(hd, sym("i32-vec-from-list")) ||
    al_eq(hd, sym("u8-vec-from-list")) ||
    al_eq(hd, sym("f32-vec-from-list")) ||
    al_eq(hd, sym("f64-vec-from-list")))) {
    if ((!(xanUntypedConstVecInfo(expr, env) === null))) {
      return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else {
      return xanUsFail(ctx, ("unprovable literal list/domain in " + al_str(hd)));
    }
  } else if ((al_eq(hd, sym("i64-vec-len")) ||
    al_eq(hd, sym("i32-vec-len")) ||
    al_eq(hd, sym("u8-vec-len")) ||
    al_eq(hd, sym("f32-vec-len")) ||
    al_eq(hd, sym("f64-vec-len")) ||
    al_eq(hd, sym("i64-vec-sum")) ||
    al_eq(hd, sym("i32-vec-sum")) ||
    al_eq(hd, sym("u8-vec-sum")) ||
    al_eq(hd, sym("f32-vec-sum")) ||
    al_eq(hd, sym("f64-vec-sum")))) {
    const want = (() => {
      switch (hd) {
        case sym("i64-vec-len"):
        case sym("i64-vec-sum"):
        {
          return sym("i64vec");
        }
        case sym("i32-vec-len"):
        case sym("i32-vec-sum"):
        {
          return sym("i32vec");
        }
        case sym("u8-vec-len"):
        case sym("u8-vec-sum"):
        {
          return sym("u8vec");
        }
        case sym("f32-vec-len"):
        case sym("f32-vec-sum"):
        {
          return sym("f32vec");
        }
        default:
        {
          return sym("f64vec");
        }
      }
    })();
    const vi = ((alen === 1n) ? xanUntypedConstVecInfo(nth(0n, args), env) : null);
    if (((!(vi === null)) && al_eq(head(vi), want))) {
      return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else {
      return xanUsFail(ctx, ("unprovable vector type in " + al_str(hd)));
    }
  } else if ((al_eq(hd, sym("i64-vec-ref")) ||
    al_eq(hd, sym("i32-vec-ref")) ||
    al_eq(hd, sym("u8-vec-ref")) ||
    al_eq(hd, sym("f32-vec-ref")) ||
    al_eq(hd, sym("f64-vec-ref")))) {
    const want = (() => {
      switch (hd) {
        case sym("i64-vec-ref"):
        {
          return sym("i64vec");
        }
        case sym("i32-vec-ref"):
        {
          return sym("i32vec");
        }
        case sym("u8-vec-ref"):
        {
          return sym("u8vec");
        }
        case sym("f32-vec-ref"):
        {
          return sym("f32vec");
        }
        default:
        {
          return sym("f64vec");
        }
      }
    })();
    const vi = ((alen === 2n) ? xanUntypedConstVecInfo(nth(0n, args), env) : null);
    const idx = ((alen === 2n) ? nth(1n, args) : null);
    if (((!(vi === null)) && al_eq(head(vi), want) && numberp(idx) && (idx >= 0n) && (idx < tail(vi)))) {
      return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else {
      return xanUsFail(ctx, ("unprovable kind/bounds in " + al_str(hd)));
    }
  } else if ((al_eq(hd, sym("i64-vec-set")) ||
    al_eq(hd, sym("i32-vec-set")) ||
    al_eq(hd, sym("u8-vec-set")) ||
    al_eq(hd, sym("f32-vec-set")) ||
    al_eq(hd, sym("f64-vec-set")))) {
    const want = (() => {
      switch (hd) {
        case sym("i64-vec-set"):
        {
          return sym("i64vec");
        }
        case sym("i32-vec-set"):
        {
          return sym("i32vec");
        }
        case sym("u8-vec-set"):
        {
          return sym("u8vec");
        }
        case sym("f32-vec-set"):
        {
          return sym("f32vec");
        }
        default:
        {
          return sym("f64vec");
        }
      }
    })();
    const vi = ((alen === 3n) ? xanUntypedConstVecInfo(nth(0n, args), env) : null);
    const idx = ((alen === 3n) ? nth(1n, args) : null);
    const val = ((alen === 3n) ? nth(2n, args) : null);
    if (((!(vi === null)) &&
      al_eq(head(vi), want) &&
      numberp(idx) &&
      (idx >= 0n) &&
      (idx < tail(vi)) &&
      al_truthy(xanUntypedElemConstOkP(want, val)))) {
      return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else {
      return xanUsFail(ctx, ("unprovable kind/bounds/domain in " + al_str(hd)));
    }
  } else if ((al_eq(hd, sym("i32-vec-add")) ||
    al_eq(hd, sym("f32-vec-add")) ||
    al_eq(hd, sym("f64-vec-add")) ||
    al_eq(hd, sym("i32-vec-dot")) ||
    al_eq(hd, sym("f32-vec-dot")) ||
    al_eq(hd, sym("f64-vec-dot")))) {
    const want = (() => {
      switch (hd) {
        case sym("i32-vec-add"):
        case sym("i32-vec-dot"):
        {
          return sym("i32vec");
        }
        case sym("f32-vec-add"):
        case sym("f32-vec-dot"):
        {
          return sym("f32vec");
        }
        default:
        {
          return sym("f64vec");
        }
      }
    })();
    const v1 = ((alen === 2n) ? xanUntypedConstVecInfo(nth(0n, args), env) : null);
    const v2 = ((alen === 2n) ? xanUntypedConstVecInfo(nth(1n, args), env) : null);
    if (((!(v1 === null)) &&
      (!(v2 === null)) &&
      al_eq(head(v1), want) &&
      al_eq(head(v2), want) &&
      (tail(v1) === tail(v2)))) {
      return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else {
      return xanUsFail(ctx, ("unprovable kind/equal lengths in " + al_str(hd)));
    }
  } else if ((al_eq(hd, sym("f32-vec-scale")) || al_eq(hd, sym("f64-vec-scale")))) {
    const want = (al_eq(hd, sym("f32-vec-scale")) ? sym("f32vec") : sym("f64vec"));
    const vi = ((alen === 2n) ? xanUntypedConstVecInfo(nth(0n, args), env) : null);
    const k = ((alen === 2n) ? nth(1n, args) : null);
    if (((!(vi === null)) && al_eq(head(vi), want) && al_truthy(xanUntypedF64LitP(k)))) {
      return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else {
      return xanUsFail(ctx, ("unprovable kind/float scalar in " + al_str(hd)));
    }
  } else if (al_eq(hd, sym("u8-vec-find"))) {
    const vi = ((alen === 3n) ? xanUntypedConstVecInfo(nth(0n, args), env) : null);
    const b = ((alen === 3n) ? nth(1n, args) : null);
    const s = ((alen === 3n) ? nth(2n, args) : null);
    if (((!(vi === null)) &&
      al_eq(head(vi), sym("u8vec")) &&
      numberp(b) &&
      (b >= 0n) &&
      (b <= 255n) &&
      numberp(s) &&
      (s >= 0n) &&
      (s <= tail(vi)))) {
      return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else {
      return xanUsFail(ctx, "unprovable kind/bounds in u8-vec-find");
    }
  } else if (al_truthy(xanIsTypedVecOpP(hd))) {
    return xanUsFail(ctx, ("unverified typed vector op " + al_str(hd)));
  } else if ((fnmap.has(hd) && (!tsigs.has(hd)) && (!sopmap.has(hd)) && (!vmap.has(hd)))) {
    const fd = (fnmap.get(hd) ?? null);
    const wantN = xanProperListLen(al_at(fd, 1n));
    if (al_truthy(al_at(fd, 12n))) {
      return xanUsFail(ctx, ("cannot call variadic &rest function " + al_str(hd)));
    } else if ((!(alen === wantN))) {
      return xanUsFail(ctx, ("arity mismatch calling " + al_str(hd)));
    } else {
      return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    }
  } else {
    return xanUsFail(ctx, ("unverified or potentially trapping op (" + al_str(hd) + " ...) requires type annotations"));
  }
}

/** Audit all cond clauses under the untyped safety whitelist. */
export function xanUntypedSafetyCond(cls: unknown, bvars: unknown, env: unknown, tsigs: unknown, vmap: unknown, sopmap: unknown, fnmap: unknown, ctx: unknown): unknown {
  if ((cls === null)) {
    return cons(true, null);
  } else {
    return xanLetOk(
      (r(xanUntypedSafetyList(head(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
      xanUntypedSafetyCond(tail(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
    );
  }
}

/** Audit all case branch bodies under the untyped safety whitelist. */
export function xanUntypedSafetyCase(cls: unknown, bvars: unknown, env: unknown, tsigs: unknown, vmap: unknown, sopmap: unknown, fnmap: unknown, ctx: unknown): unknown {
  if ((cls === null)) {
    return cons(true, null);
  } else {
    return xanLetOk(
      (r(xanUntypedSafetyList(tail(head(cls)), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
      xanUntypedSafetyCase(tail(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
    );
  }
}

/** Audit match :when guards and bodies under the untyped safety whitelist while tracking shadowed pattern variables. */
export function xanUntypedSafetyMatch(cls: unknown, bvars: unknown, env: unknown, tsigs: unknown, vmap: unknown, sopmap: unknown, fnmap: unknown, ctx: unknown): unknown {
  if ((cls === null)) {
    return cons(true, null);
  } else {
    const sr = xanSplitMatchClause(head(cls));
    const pvars = xanPatVarList(al_at(sr, 1n), vmap, null);
    const bv1 = xanModBindSyms(pvars, bvars);
    const env1 = xanDelSyms(pvars, env);
    return xanLetOk(
      (gr(
        (
          al_truthy(al_at(sr, 2n))
            ? xanUntypedSafetyExpr(al_at(sr, 3n), bv1, env1, tsigs, vmap, sopmap, fnmap, ctx)
            : cons(true, null)
        )
      ))(br(xanUntypedSafetyList(al_at(sr, 4n), bv1, env1, tsigs, vmap, sopmap, fnmap, ctx))),
      xanUntypedSafetyMatch(tail(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
    );
  }
}

/** Verify a law / bidi-law / verify-theorem */
export function xanVcVerifyLaw(lawForm: unknown, smap: unknown, dmap: unknown, vmap: unknown, fnmap: unknown, tsigs: unknown, cg: unknown, sopmap: unknown, tmap: unknown, normAmap: unknown): unknown {
  const lnm = nth(1n, lawForm);
  const lvars = nth(2n, lawForm);
  const lhs = nth(3n, lawForm);
  const rhs = nth(4n, lawForm);
  if (al_truthy(xanKCheckPolyLaw(lvars, lhs, rhs))) {
    return cons(true, cons(1n, 1n));
  } else {
    const pkinds = xanRepeatKind(xanProperListLen(lvars), sym("int"), null);
    const st0 = xanStInit();
    const pv = xanVcAllocParams(lvars, pkinds, 0n, st0, new Map(), null, null, null);
    const st1 = al_at(pv, 0n);
    const env0 = al_at(pv, 1n);
    const tctx = [tmap, normAmap, null, new Map(), new Map()];
    const g0 = [smap, dmap, vmap, fnmap, tsigs, cg, null, al_at(pv, 2n), null, null, 0n, sopmap, tctx];
    return xanLetOk(
      (sf(xanVcProvePred([sym("equal"), lhs, rhs], env0, xanStEvOff(st1), g0, ("law " + al_str(lnm)))))(),
      cons(true, cons(al_at(sf, 6n), al_at(sf, 7n)))
    );
  }
}

/** Build a list repeating a single semantic kind n times (for universally quantified law variables). */
export function xanRepeatKind(n: unknown, k: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xanRepeatKind(al_wrap((n - 1n)), k, cons(k, acc));
  }
}

/** Return true if any element in a parameter-type list carries an explicit type annotation. */
export function xanHasAnyNonnullP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((!(head(xs) === null))) {
    return true;
  } else {
    return xanHasAnyNonnullP(tail(xs));
  }
}

/** Bind a function's explicit type parameters to distinct opaque (tparam . sym) kinds for parametric verification. */
export function xanBindFnTparams(tps: unknown, m: unknown): unknown {
  if ((tps === null)) {
    return m;
  } else {
    return xanBindFnTparams(tail(tps), mapPut(m, head(tps), cons(sym("tparam"), head(tps))));
  }
}

/** Resolve every parameter type annotation in a typed signature under a type-parameter binding map. */
export function xanTypedParamKindsIn(ptypes: unknown, smap: unknown, dmap: unknown, tpBind: unknown, acc: unknown): unknown {
  if ((ptypes === null)) {
    return cons(true, reverse(acc));
  } else {
    const k = xanTypeKind(head(ptypes), smap, dmap, tpBind);
    if ((k === null)) {
      return cons(null, null);
    } else {
      return xanTypedParamKindsIn(tail(ptypes), smap, dmap, tpBind, cons(k, acc));
    }
  }
}

/**
 * Build typed signatures table for all fully-typed pure defuns (reject partially-typed signatures and pure future types!)
 * Build a typed signature vector for a defun; when allow-eff-p is true, also builds signatures for typed !e functions.
 */
export function xanTryBuildTsigCore(d: unknown, smap: unknown, dmap: unknown, recursion: unknown, allowEffP: unknown): unknown {
  const nm = al_at(d, 0n);
  const pnames = al_at(d, 1n);
  const ptypes = al_at(d, 2n);
  const retTy = al_at(d, 3n);
  const capMode = al_at(d, 4n);
  const reqs = al_at(d, 6n);
  const ens = al_at(d, 7n);
  const decs = al_at(d, 8n);
  const fnTps = al_at(d, 10n);
  const fnEps = al_at(d, 11n);
  const hasC = (al_bool((!(reqs === null))) || (al_bool((!(ens === null))) || al_bool((!(decs === null)))));
  const hasT = (
    (!(retTy === null))
      ? true
      : al_or(
        xanHasAnyNonnullP(ptypes),
        () => (al_bool((!(fnTps === null))) || al_bool((!(fnEps === null))))
      )
  );
  if ((((!al_truthy(allowEffP)) && al_eq(capMode, sym("effect"))) ||
    (!(al_truthy(hasC) || al_truthy(hasT))))) {
    return cons(true, null);
  } else if (al_truthy(al_at(d, 12n))) {
    return cons(
      null,
      ("Verification error in " + al_str(nm) + ": variadic &rest function is not modeled in pure verification (fails closed)")
    );
  } else if ((((!(retTy === null)) && al_truthy(xanTypeMentionsFutureP(retTy, smap, dmap, new Map()))) ||
    al_truthy(xanTypeListMentionsFutureP(ptypes, smap, dmap, new Map())))) {
    return cons(
      null,
      ("Verification error in " + al_str(nm) + ": future / (future T) is impure concurrency and fails closed in pure verification")
    );
  } else {
    const tpBind = ((fnTps === null) ? null : xanBindFnTparams(fnTps, new Map()));
    const retK = ((retTy === null) ? null : xanTypeKind(retTy, smap, dmap, tpBind));
    const pkr = xanTypedParamKindsIn(ptypes, smap, dmap, tpBind, null);
    if (((retK === null) || (head(pkr) === null))) {
      return cons(
        null,
        ("Verification error in " + al_str(nm) + ": cannot verify contract or partially-typed/unmodeled signature")
      );
    } else {
      const kind = (recursion.get(nm) ?? null);
      return cons(
        true,
        [
          pnames,
          tail(pkr),
          retK,
          reqs,
          ens,
          decs,
          (al_eq(kind, sym("self")) || al_eq(kind, sym("mutual"))),
          al_eq(kind, sym("mutual")),
          fnTps,
          ptypes,
          retTy
        ]
      );
    }
  }
}

/** Build a typed signature vector for a pure defun, skipping effectful and untyped functions. */
export function xanTryBuildTsig(d: unknown, smap: unknown, dmap: unknown, recursion: unknown): unknown {
  return xanTryBuildTsigCore(d, smap, dmap, recursion, null);
}

/** Build the verified typed-signature table for all fully-typed pure defuns, rejecting partially-typed signatures. */
export function xanBuildTsigs(defuns: unknown, smap: unknown, dmap: unknown, recursion: unknown, tsigs: unknown): unknown {
  if ((defuns === null)) {
    return cons(true, tsigs);
  } else {
    const d = head(defuns);
    return xanLetOk(
      (r(xanTryBuildTsig(d, smap, dmap, recursion)))(),
      (() => {
        const tsigs1 = ((r === null) ? tsigs : mapPut(tsigs, al_at(d, 0n), r));
        return xanBuildTsigs(tail(defuns), smap, dmap, recursion, tsigs1);
      })()
    );
  }
}

/** Audit all pure defuns for purity, caps, hygiene, typed bind/lambda, and match exhaustiveness (and validate typed bind/lambda in effectful bodies). */
export function xanAuditAllDefuns(defuns: unknown, allowed: unknown, effects: unknown, dmap: unknown, smap: unknown, vmap: unknown, tmap: unknown, normAmap: unknown): unknown {
  if ((defuns === null)) {
    return cons(true, null);
  } else {
    const d = head(defuns);
    const nm = al_at(d, 0n);
    const capMode = al_at(d, 4n);
    const name = al_str(nm);
    const tctx = [tmap, normAmap, xanModBindSyms(al_at(d, 10n), new Map()), xanModBindSyms(al_at(d, 11n), new Map())];
    if (al_eq(capMode, sym("effect"))) {
      return xanLetOk(
        (_er(xanAuditEffExprList(al_at(d, 9n), xanModBindSyms(al_at(d, 1n), new Map()), tctx, name)))(),
        xanAuditAllDefuns(tail(defuns), allowed, effects, dmap, smap, vmap, tmap, normAmap)
      );
    } else if (al_truthy(al_at(d, 12n))) {
      return cons(
        null,
        ("Verification error in " + name + ": variadic &rest function is not modeled in pure verification (fails closed)")
      );
    } else {
      const bnd = xanModBindSyms(al_at(d, 1n), new Map());
      const reqs = al_at(d, 6n);
      const ens = al_at(d, 7n);
      const decs = al_at(d, 8n);
      const empty = cons(true, null);
      return xanLetOk(
        (r1(
          (
            (reqs === null)
              ? empty
              : xanAuditExprList(reqs, bnd, ("requires of " + name), allowed, effects, dmap, smap, vmap, tctx)
          )
        ))(
          r2(
            (
              (ens === null)
                ? empty
                : xanAuditExprList(
                  ens,
                  mapPut(bnd, sym("result"), true),
                  ("ensures of " + name),
                  allowed,
                  effects,
                  dmap,
                  smap,
                  vmap,
                  tctx
                )
            )
          ),
          r3(
            (
              (decs === null)
                ? empty
                : xanAuditExprList(decs, bnd, ("decreases of " + name), allowed, effects, dmap, smap, vmap, tctx)
            )
          ),
          r4(xanAuditExprList(al_at(d, 9n), bnd, name, allowed, effects, dmap, smap, vmap, tctx))
        ),
        xanAuditAllDefuns(tail(defuns), allowed, effects, dmap, smap, vmap, tmap, normAmap)
      );
    }
  }
}

/** Audit all top-level law/bidi-law/verify-theorem forms for duplicate names, purity, and hygiene. */
export function xanAuditAllLaws(laws: unknown, allowed: unknown, effects: unknown, dmap: unknown, smap: unknown, vmap: unknown, seen: unknown, tmap: unknown, normAmap: unknown): unknown {
  if ((laws === null)) {
    return cons(true, null);
  } else {
    const f = head(laws);
    const name = nth(1n, f);
    const lnm = al_str(name);
    const bnd = xanModBindSyms(nth(2n, f), new Map());
    const tctx = [tmap, normAmap, new Map(), new Map()];
    if (seen.has(name)) {
      return cons(null, ("Duplicate law name '" + lnm + "'"));
    } else {
      return xanLetOk(
        (r1(xanAuditExpr(nth(3n, f), bnd, ("law " + lnm), allowed, effects, dmap, smap, vmap, tctx)))(r2(xanAuditExpr(nth(4n, f), bnd, ("law " + lnm), allowed, effects, dmap, smap, vmap, tctx))),
        xanAuditAllLaws(tail(laws), allowed, effects, dmap, smap, vmap, mapPut(seen, name, true), tmap, normAmap)
      );
    }
  }
}

/** Verify every pure defun (full certifying VC verification for typed defuns; fail-closed whitelist for untyped). */
export function xanVerifyAllDefuns(defuns: unknown, smap: unknown, dmap: unknown, vmap: unknown, fnmap: unknown, tsigs: unknown, cg: unknown, sopmap: unknown, recursion: unknown, tmap: unknown, normAmap: unknown, specs: unknown, vcs: unknown, certs: unknown): unknown {
  if ((defuns === null)) {
    return cons(true, [specs, vcs, certs]);
  } else {
    const d = head(defuns);
    const nm = al_at(d, 0n);
    const capMode = al_at(d, 4n);
    if (al_eq(capMode, sym("effect"))) {
      return xanVerifyAllDefuns(tail(defuns), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, recursion, tmap, normAmap, specs, vcs, certs);
    } else if (tsigs.has(nm)) {
      return xanLetOk(
        (res(xanVcVerifyTypedDefun(d, (tsigs.get(nm) ?? null), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, normAmap)))(),
        xanVerifyAllDefuns(tail(defuns), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, recursion, tmap, normAmap, (al_truthy(al_at(res, 0n)) ? al_wrap((specs + 1n)) : specs), al_wrap((vcs + al_at(res, 1n))), al_wrap((certs + al_at(res, 2n))))
      );
    } else {
      const known = (recursion.get(nm) ?? null);
      const outgoing = ((known === null) ? (cg.get(nm) ?? null) : null);
      const directSelf = member(nm, outgoing);
      const next = (
        ((outgoing === null) || al_truthy(directSelf))
          ? recursion
          : xanCgScanRoot(nm, outgoing, cg, recursion)
      );
      const kind = ((known === null) ? (next.get(nm) ?? null) : known);
      if ((al_truthy(directSelf) || al_eq(kind, sym("self")) || al_eq(kind, sym("mutual")))) {
        return cons(
          null,
          ("Verification error in " + al_str(nm) + ": recursive untyped pure function is not supported (add type annotations and decreases/ADT measure)")
        );
      } else {
        const bvars = xanModBindSyms(al_at(d, 1n), new Map());
        return xanLetOk(
          (sr(xanUntypedSafetyList(al_at(d, 9n), bvars, new Map(), tsigs, vmap, sopmap, fnmap, al_str(nm))))(),
          xanVerifyAllDefuns(tail(defuns), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, next, tmap, normAmap, specs, vcs, certs)
        );
      }
    }
  }
}

/** Verify every law, bidi-law, and verify-theorem via kernel polynomial equality or certifying LIA/CC VCs. */
export function xanVerifyAllLaws(laws: unknown, smap: unknown, dmap: unknown, vmap: unknown, fnmap: unknown, tsigs: unknown, cg: unknown, sopmap: unknown, tmap: unknown, normAmap: unknown, lcnt: unknown, vcs: unknown, certs: unknown): unknown {
  if ((laws === null)) {
    return cons(true, [lcnt, vcs, certs]);
  } else {
    return xanLetOk(
      (vr(xanVcVerifyLaw(head(laws), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, normAmap)))(),
      xanVerifyAllLaws(tail(laws), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, normAmap, al_wrap((lcnt + 1n)), al_wrap((vcs + head(vr))), al_wrap((certs + tail(vr))))
    );
  }
}

/**
 * Normalize one struct/defstruct form's parenthesized field list `(struct S ((f T) ...))` (as emitted by the
 * `newtype` macro) into the flat `(struct S (f T) ...)` shape, mirroring the compiler's field-list reader.
 */
export function xanNormStructForm(f: unknown): unknown {
  if ((pairp(f) &&
    (al_eq(head(f), sym("struct")) || al_eq(head(f), sym("defstruct"))) &&
    pairp(tail(f)) &&
    pairp(tail(tail(f))) &&
    (tail(tail(tail(f))) === null))) {
    const f0 = head(tail(tail(f)));
    if ((pairp(f0) && al_truthy(xanProperListP(f0)) && pairp(head(f0)))) {
      return cons(head(f), cons(head(tail(f)), f0));
    } else {
      return f;
    }
  } else {
    return f;
  }
}

/** Apply xan-norm-struct-form to every top-level form and to every form directly inside a module body. */
export function xanNormStructForms(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return reverse(acc);
  } else {
    const f = head(forms);
    return xanNormStructForms(tail(forms), cons(
      (
        (pairp(f) && al_eq(head(f), sym("module")) && pairp(tail(f)) && al_truthy(xanProperListP(f)))
          ? cons(sym("module"), cons(head(tail(f)), xanNormStructForms(tail(tail(f)), null)))
          : xanNormStructForm(f)
      ),
      acc
    ));
  }
}

/**
 * Compiler match semantics: a bare top-level `else` clause head is the non-binding catch-all, so it is rewritten to
 * `_` once up front and every later pattern pass treats any remaining `else` as an ordinary binder.
 */
export function xanMnormClauses(cls: unknown, racc: unknown): unknown {
  if ((cls === null)) {
    return cons(true, reverse(racc));
  } else if ((!pairp(cls))) {
    return cons(true, xanRevAppend(racc, cls));
  } else if ((pairp(head(cls)) &&
    symbolp(head(head(cls))) &&
    (!(head(head(cls)) === null)) &&
    al_equal(stringDowncase(al_str(head(head(cls)))), "else"))) {
    return xanMnormClauses(tail(cls), cons(cons(sym("_"), tail(head(cls))), racc));
  } else {
    return xanMnormClauses(tail(cls), cons(head(cls), racc));
  }
}

/** Normalizes the clause heads of one `match`/`recv-match` form. */
export function xanMnormMatchForm(e: unknown): unknown {
  if (al_eq(head(e), sym("recv-match"))) {
    return xanLetOk((ncls(xanMnormClauses(tail(e), null)))(), cons(true, cons(head(e), ncls)));
  } else if (pairp(tail(e))) {
    return xanLetOk(
      (ncls(xanMnormClauses(tail(tail(e)), null)))(),
      cons(true, cons(head(e), cons(head(tail(e)), ncls)))
    );
  } else {
    return cons(true, e);
  }
}

/**
 * Explicit-stack rewriter applying `xan-mnorm-match-form` to every `match`/`recv-match` in an expression tree;
 * quoted data is left untouched. Returns `(t . expr)`.
 */
export function xanMnormEval(e: unknown, kstk: unknown): unknown {
  if (((!pairp(e)) ||
    (!al_truthy(xanProperListP(e))) ||
    al_eq(head(e), sym("quote")) ||
    al_eq(head(e), sym("__xa_vec_lit")) ||
    al_eq(head(e), sym("__xan_float")) ||
    al_eq(head(e), sym("quasiquote")))) {
    return xanMnormCont(cons(true, e), kstk);
  } else {
    const r = (
      (al_eq(head(e), sym("match")) || al_eq(head(e), sym("recv-match")))
        ? xanMnormMatchForm(e)
        : cons(true, e)
    );
    if ((head(r) === null)) {
      return r;
    } else {
      return xanMnormEval(head(tail(r)), cons([null, tail(tail(r))], kstk));
    }
  }
}

/** Continuation step of `xan-mnorm-eval` rebuilding normalized lists bottom-up. */
export function xanMnormCont(res: unknown, kstk: unknown): unknown {
  if ((head(res) === null)) {
    return res;
  } else if ((kstk === null)) {
    return res;
  } else {
    const fr = head(kstk);
    const done = cons(tail(res), al_at(fr, 0n));
    const todo = al_at(fr, 1n);
    if ((todo === null)) {
      return xanMnormCont(cons(true, reverse(done)), tail(kstk));
    } else {
      return xanMnormEval(head(todo), cons([done, tail(todo)], tail(kstk)));
    }
  }
}

/** Most files have no match syntax; skip the rebuilding traversal unless a match head may be present. */
// local
function xanMnormNeededP(e: unknown, pending: readonly unknown[]): boolean {
  if (pairp(e)) {
    const hd = head(e);
    return (
      al_eq(hd, sym("match"))
        ? true
        : (al_eq(hd, sym("recv-match")) ? true : xanMnormNeededP(hd, cons(tail(e), pending)))
    );
  } else if ((pending === null)) {
    return null;
  } else {
    return xanMnormNeededP(head(pending), tail(pending));
  }
}

