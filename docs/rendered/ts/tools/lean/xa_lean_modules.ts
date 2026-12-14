// [Alien pure view (ts) | 174 fns, 0 structs | 1 effectful]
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_list_head_or(xs: any, d: any): any { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Recursively verifies that every typed-vector op (`i64`/`i32`/`u8`/`f32`) has provable bounds, ranges, or matching lengths. */
export function xalCheckI64vecExpr(expr: unknown, vt: unknown, fnName: unknown, vmap: unknown): unknown {
  if (vecp(expr)) {
    return cons(true, null);
  } else if ((!pairp(expr))) {
    return cons(true, null);
  } else {
    const hd = head(expr);
    if ((!symbolp(hd))) {
      if (al_truthy(xalProperListP(expr))) {
        return xalCheckI64vecList(expr, vt, fnName, vmap);
      } else {
        return cons(true, null);
      }
    } else if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")))) {
      return cons(true, null);
    } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
      pairp(tail(expr)) &&
      al_truthy(xalProperListP(head(tail(expr)))))) {
      return xalLetOk(
        (rb(xalCheckI64vecLetBinds(head(tail(expr)), vt, vt, al_eq(hd, sym("let*")), fnName, vmap)))(),
        xalCheckI64vecList(tail(tail(expr)), rb, fnName, vmap)
      );
    } else if (((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) &&
      pairp(tail(expr)) &&
      pairp(tail(tail(expr))))) {
      return xalLetOk(
        (rv(xalCheckI64vecExpr(nth(2n, expr), vt, fnName, vmap)))(),
        (() => {
          const vt1 = (
            al_truthy(xalProperListP(head(tail(expr))))
              ? xalVtClearSyms(vt, xalExtractBindSyms(head(tail(expr)), null))
              : vt
          );
          return xalCheckI64vecList(tail(tail(tail(expr))), vt1, fnName, vmap);
        })()
      );
    } else if ((al_eq(hd, sym("lambda")) && pairp(tail(expr)))) {
      const vt1 = (
        al_truthy(xalProperListP(head(tail(expr))))
          ? xalBindLambdaVlenParams(
            head(tail(expr)),
            xalVtClearSyms(vt, xalExtractBindSyms(head(tail(expr)), null))
          )
          : vt
      );
      const rest = tail(tail(expr));
      const body = (
        (pairp(rest) &&
          al_truthy(xalArrowSymP(head(rest))) &&
          pairp(tail(rest)) &&
          pairp(tail(tail(rest))))
          ? tail(tail(rest))
          : rest
      );
      return xalCheckI64vecList(body, vt1, fnName, vmap);
    } else if ((al_eq(hd, sym("if")) &&
      al_truthy(xalProperListP(expr)) &&
      ((xalProperListLen(expr) === 3n) || (xalProperListLen(expr) === 4n)))) {
      const condE = nth(1n, expr);
      return xalLetOk(
        (rc(xalCheckI64vecExpr(condE, vt, fnName, vmap)))(),
        (() => {
          const rt = xalCheckI64vecExpr(nth(2n, expr), xalVtAddNzFromPred(condE, vt), fnName, vmap);
          if ((head(rt) === null)) {
            return rt;
          } else if ((xalProperListLen(expr) === 4n)) {
            return xalCheckI64vecExpr(nth(3n, expr), xalVtAddNzFromPred([sym("not"), condE], vt), fnName, vmap);
          } else {
            return cons(true, null);
          }
        })()
      );
    } else if (al_eq(hd, sym("cond"))) {
      return xalCheckI64vecCond(tail(expr), vt, fnName, vmap);
    } else if (((al_eq(hd, sym("match")) || al_eq(hd, sym("case"))) && pairp(tail(expr)))) {
      return xalLetOk(
        (rs(xalCheckI64vecExpr(head(tail(expr)), vt, fnName, vmap)))(),
        xalCheckI64vecMatchClauses(tail(tail(expr)), vt, al_eq(hd, sym("match")), fnName, vmap)
      );
    } else if (al_truthy(xalT21cVecxOpP(hd))) {
      const args = tail(expr);
      const ra = (
        al_truthy(xalProperListP(args))
          ? xalCheckI64vecList(args, vt, fnName, vmap)
          : cons(true, null)
      );
      if ((head(ra) === null)) {
        return ra;
      } else {
        return xalT21cAuditVecxExpr(hd, args, vt, fnName);
      }
    } else if (al_truthy(xalVecSafeOpP(hd))) {
      const args = tail(expr);
      const ra = (
        al_truthy(xalProperListP(args))
          ? xalCheckI64vecList(args, vt, fnName, vmap)
          : cons(true, null)
      );
      if ((head(ra) === null)) {
        return ra;
      } else if ((al_truthy(xalProperListP(args)) && al_truthy(xalVecSafeP(hd, args, vt)))) {
        return cons(true, null);
      } else {
        return cons(
          null,
          ("Lean verify error: unsafe " + al_str(hd) + " in " + fnName + " (missing provable bounds, range, or matching length guard)")
        );
      }
    } else {
      if (al_truthy(xalProperListP(tail(expr)))) {
        return xalCheckI64vecList(tail(expr), vt, fnName, vmap);
      } else {
        return cons(true, null);
      }
    }
  }
}

/** Audits `requires` clauses for typed-vector safety while accumulating their predicate facts into `vt`. */
export function xalCheckI64vecReqs(reqs: unknown, vt: unknown, fnName: unknown, vmap: unknown): unknown {
  if ((reqs === null)) {
    return cons(true, vt);
  } else {
    return xalLetOk(
      (r(xalCheckI64vecExpr(head(reqs), vt, fnName, vmap)))(),
      xalCheckI64vecReqs(tail(reqs), xalVtAddNzFromPred(head(reqs), vt), fnName, vmap)
    );
  }
}

/** Worklist scan checking whether any expression references a typed-vector safe op so top-level i64-vec checking can skip irrelevant forms. */
export function xalHasVecSafeOpLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if (pairp(expr)) {
      const hd = head(expr);
      const tl = tail(expr);
      if (symbolp(hd)) {
        if ((al_truthy(xalVecSafeOpP(hd)) || al_truthy(xalT21cVecxOpP(hd)))) {
          return true;
        } else {
          return xalHasVecSafeOpLoop(((tl === null) ? rem : cons(tl, rem)));
        }
      } else if (pairp(hd)) {
        return xalHasVecSafeOpLoop(((tl === null) ? cons(hd, rem) : cons(hd, cons(tl, rem))));
      } else {
        return xalHasVecSafeOpLoop(((tl === null) ? rem : cons(tl, rem)));
      }
    } else if (vecp(expr)) {
      return xalHasVecSafeOpLoop(rem);
    } else {
      return xalHasVecSafeOpLoop(rem);
    }
  }
}

/** One pass verifying non-recursive zero-`requires` defuns whose bodies statically match their declared packed-vector return length. */
// local
function xalCollectDefunRetVlensPass(defuns: unknown, smap: unknown, dmap: unknown, acc: unknown, changed: unknown): unknown {
  if ((defuns === null)) {
    return cons(changed, acc);
  } else {
    const d = head(defuns);
    const nm = al_at(d, 0n);
    const vl = xalPackedVecTypeLen(al_at(d, 4n));
    if (((vl === null) || acc.has(nm) || (!(al_at(d, 6n) === null)) || (!(al_at(d, 12n) === null)))) {
      return xalCollectDefunRetVlensPass(tail(defuns), smap, dmap, acc, changed);
    } else {
      const vt0a = xalBindI64ParamsOnly(al_at(d, 1n), al_at(d, 3n), new Map(), smap, dmap, null);
      const vt0 = ((mapKeys(acc) === null) ? vt0a : mapPut(vt0a, 14n, acc));
      if (al_equal(xalPrognExactVecLen(al_at(d, 2n), vt0, null), vl)) {
        return xalCollectDefunRetVlensPass(tail(defuns), smap, dmap, mapPut(acc, nm, cons(vl, xalParamVlensList(al_at(d, 3n), null))), true);
      } else {
        return xalCollectDefunRetVlensPass(tail(defuns), smap, dmap, acc, changed);
      }
    }
  }
}

/** Fixed-point collection of `{fn-sym -> (ret-len . param-vlens)}` only for zero-`requires` defuns with verified body length. */
// local
function xalCollectDefunRetVlens(defuns: unknown, smap: unknown, dmap: unknown, acc: unknown): unknown {
  const res = xalCollectDefunRetVlensPass(defuns, smap, dmap, acc, null);
  if (al_truthy(head(res))) {
    return xalCollectDefunRetVlens(defuns, smap, dmap, tail(res));
  } else {
    return tail(res);
  }
}

/** Runs the typed-vector soundness audit across every pure function's preconditions, body, postconditions, and measures. */
// local
function xalCheckI64vecDefunsLoop(defuns: unknown, smap: unknown, dmap: unknown, vmap: unknown, fnVlens: unknown): unknown {
  if ((defuns === null)) {
    return cons(true, null);
  } else {
    const d = head(defuns);
    const body = al_at(d, 2n);
    const reqs = al_at(d, 6n);
    const ens = al_at(d, 7n);
    const decs = al_at(d, 8n);
    const stk = xalRevAppend(reqs, xalRevAppend(ens, xalRevAppend(decs, body)));
    if ((!al_truthy(xalHasVecSafeOpLoop(stk)))) {
      return xalCheckI64vecDefunsLoop(tail(defuns), smap, dmap, vmap, fnVlens);
    } else {
      const nm = al_str(al_at(d, 0n));
      const params = al_at(d, 1n);
      const ptypes = al_at(d, 3n);
      const retTy = al_at(d, 4n);
      const fnTparams = al_at(d, 12n);
      const smap1 = xalMapDelSyms(smap, fnTparams);
      const dmap1 = xalMapDelSyms(dmap, fnTparams);
      const retK = xalTypeKind(retTy, smap1, dmap1);
      const allowBig = (pairp(retK) ? xalnTagP(retK, sym("struct")) : null);
      const vt0a = xalBindI64ParamsOnly(params, ptypes, new Map(), smap1, dmap1, allowBig);
      const vt0 = ((mapKeys(fnVlens) === null) ? vt0a : mapPut(vt0a, 14n, fnVlens));
      return xalLetOk(
        (vt(xalCheckI64vecReqs(reqs, vt0, nm, vmap)))(
          rb(xalCheckI64vecList(body, vt, nm, vmap)),
          re(xalCheckI64vecList(ens, vt, nm, vmap)),
          rd(xalCheckI64vecList(decs, vt, nm, vmap))
        ),
        xalCheckI64vecDefunsLoop(tail(defuns), smap, dmap, vmap, fnVlens)
      );
    }
  }
}

/** Entry point running the typed-vector soundness audit across all pure functions with verified return-length propagation. */
export function xalCheckI64vecDefuns(defuns: unknown, smap: unknown, dmap: unknown, vmap: unknown): unknown {
  return xalCheckI64vecDefunsLoop(defuns, smap, dmap, vmap, xalCollectDefunRetVlens(defuns, smap, dmap, new Map()));
}

/** Verify typed-vector safety across both sides of every parsed `law`, `bidi-law`, or `verify-theorem`. */
export function xalCheckI64vecLaws(laws: unknown, vmap: unknown): unknown {
  if ((laws === null)) {
    return cons(true, null);
  } else {
    const f = head(laws);
    return xalLetOk(
      (r(xalCheckI64vecList([nth(3n, f), nth(4n, f)], new Map(), ("law " + al_str(head(tail(f)))), vmap)))(),
      xalCheckI64vecLaws(tail(laws), vmap)
    );
  }
}

/** Verify typed-vector safety for non-declaration top-level expressions when a vector-safe op is present. */
export function xalCheckI64vecTopOther(topOther: unknown, vmap: unknown): unknown {
  if ((topOther === null)) {
    return cons(true, null);
  } else {
    return xalLetOk(
      (r(xalCheckI64vecExpr(head(topOther), new Map(), "top-level", vmap)))(),
      xalCheckI64vecTopOther(tail(topOther), vmap)
    );
  }
}

/** Run typed-vector safety verification across pre-parsed defuns, laws, and (when vector-safe ops appear) other top-level expressions. */
export function xalCheckI64vecParsed(defuns: unknown, laws: unknown, topOther: unknown, tenv: unknown): unknown {
  const smap = xalTenvSmap(tenv);
  const dmap = xalTenvDmap(tenv);
  const vmap = xalTenvVmap(tenv);
  return xalLetOk(
    (rd(xalCheckI64vecDefuns(defuns, smap, dmap, vmap)))(rl(((laws === null) ? cons(true, null) : xalCheckI64vecLaws(laws, vmap)))),
    (
      ((topOther === null) || (!al_truthy(xalHasVecSafeOpLoop(topOther))))
        ? cons(true, null)
        : xalCheckI64vecTopOther(topOther, vmap)
    )
  );
}

/**
 * Classifies a type annotation as the exact `int` ('intx), the numeric union `num` ('num), or neither,
 * looking through `(? T)` and `(or ...)` so an optional or union-typed value keeps its tag.
 */
export function xalInTagOfType(ty: unknown): unknown {
  if (al_truthy(xalIntExactTypeP(ty))) {
    return sym("intx");
  } else if (al_truthy(xalNumTypeP(ty))) {
    return sym("num");
  } else if ((!(pairp(ty) && al_truthy(xalProperListP(ty)) && symbolp(head(ty)) && (!(head(ty) === null))))) {
    return null;
  } else {
    const h = xalUnbangTypeStr(head(ty));
    if ((al_equal(h, "?") && (xalProperListLen(tail(ty)) === 1n))) {
      return xalInTagOfType(head(tail(ty)));
    } else if (al_equal(h, "or")) {
      return xalInTagOfList(tail(ty), null);
    } else {
      return null;
    }
  }
}

/** Joins the tags of a union's members: `num` dominates, then `intx`. */
export function xalInTagOfList(tys: unknown, acc: unknown): unknown {
  if ((!pairp(tys))) {
    return acc;
  } else {
    const tg = xalInTagOfType(head(tys));
    return xalInTagOfList(tail(tys), (al_eq(acc, sym("num")) ? acc : ((tg === null) ? acc : tg)));
  }
}

/** Element type of a container type, the type a `car`, `at`, `nth` or `vec-ref` read yields. */
export function xalInElemTy(ty: unknown): unknown {
  if ((!(pairp(ty) && al_truthy(xalProperListP(ty)) && symbolp(head(ty)) && (!(head(ty) === null))))) {
    return null;
  } else {
    const h = xalUnbangTypeStr(head(ty));
    const n = xalProperListLen(tail(ty));
    if (((al_equal(h, "list") || al_equal(h, "pvec")) && (n === 1n))) {
      return head(tail(ty));
    } else if ((al_equal(h, "vec") && (n >= 1n))) {
      return head(tail(ty));
    } else if ((al_equal(h, "pair") && (n === 2n))) {
      return head(tail(ty));
    } else if ((al_equal(h, "?") && (n === 1n))) {
      return xalInElemTy(head(tail(ty)));
    } else {
      return null;
    }
  }
}

/** Recognizes every fixnum-only (`fx`-prefixed) operator, whose wrap/trap semantics need a proved fix61 range. */
export function xalInFxOpP(op: unknown): unknown {
  return (
    symbolp(op)
      ? (
        (!(op === null))
          ? (
            (!(al_eq(op, true)))
              ? (() => {
                const s = stringDowncase(al_str(op));
                return (
                  al_bool((al_len(s) >= 3n)) &&
                  (al_bool((al_at(s, 0n) === 102n)) && al_bool((al_at(s, 1n) === 120n)))
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** Recognizes the arithmetic and comparison operators that have no faithful model over the `num` union. */
export function xalInArithOpP(op: unknown): unknown {
  switch (op) {
    case sym("+"):
    {
      return true;
    }
    case sym("-"):
    {
      return true;
    }
    case sym("*"):
    {
      return true;
    }
    case sym("/"):
    {
      return true;
    }
    case sym("mod"):
    {
      return true;
    }
    case sym("rem"):
    {
      return true;
    }
    case sym("<"):
    {
      return true;
    }
    case sym(">"):
    {
      return true;
    }
    case sym("<="):
    {
      return true;
    }
    case sym(">="):
    {
      return true;
    }
    case sym("="):
    {
      return true;
    }
    case sym("eq"):
    {
      return true;
    }
    case sym("equal"):
    {
      return true;
    }
    default:
    {
      return xalInFxOpP(op);
    }
  }
}

/** Recognizes the integer arithmetic heads whose result type is the join of their operand types. */
export function xalInArithHeadP(op: unknown): unknown {
  switch (op) {
    case sym("+"):
    {
      return true;
    }
    case sym("-"):
    {
      return true;
    }
    case sym("*"):
    {
      return true;
    }
    case sym("/"):
    {
      return true;
    }
    case sym("mod"):
    {
      return true;
    }
    case sym("rem"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Recognizes the reads that yield a container's element type. */
export function xalInElemReadP(op: unknown): unknown {
  switch (op) {
    case sym("car"):
    {
      return true;
    }
    case sym("cadr"):
    {
      return true;
    }
    case sym("at"):
    {
      return true;
    }
    case sym("nth"):
    {
      return true;
    }
    case sym("vec-ref"):
    {
      return true;
    }
    case sym("pvec-ref"):
    {
      return true;
    }
    case sym("list-head-or"):
    {
      return true;
    }
    case sym("vec-get-or"):
    {
      return true;
    }
    case sym("pvec-get-or"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Recognizes the packed-vector operations whose element argument the runtime range-checks as `i64` or `f32`. */
export function xalInPackedOpP(op: unknown): unknown {
  switch (op) {
    case sym("i64-vec-make"):
    {
      return true;
    }
    case sym("i64-vec-set"):
    {
      return true;
    }
    case sym("i32-vec-make"):
    {
      return true;
    }
    case sym("i32-vec-set"):
    {
      return true;
    }
    case sym("u8-vec-make"):
    {
      return true;
    }
    case sym("u8-vec-set"):
    {
      return true;
    }
    case sym("f32-vec-make"):
    {
      return true;
    }
    case sym("f32-vec-set"):
    {
      return true;
    }
    case sym("f32-vec-scale"):
    {
      return true;
    }
    case sym("f64-vec-make"):
    {
      return true;
    }
    case sym("f64-vec-set"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Joins two static types at a control-flow merge for tag purposes: the more dangerous tag wins. */
export function xalInJoinTy(a: unknown, b: unknown): unknown {
  const ta = xalInTagOfType(a);
  const tb = xalInTagOfType(b);
  if ((al_eq(ta, sym("num")) || al_eq(tb, sym("num")))) {
    return sym("num");
  } else if (al_eq(ta, sym("intx"))) {
    return a;
  } else if (al_eq(tb, sym("intx"))) {
    return b;
  } else {
    return null;
  }
}

/** Joins the static types of a list of alternatives. */
export function xalInJoinList(es: unknown, env: unknown, acc: unknown): unknown {
  if ((!pairp(es))) {
    return acc;
  } else {
    return xalInJoinList(tail(es), env, xalInJoinTy(acc, xalInTyOf(head(es), env)));
  }
}

/** Static type of the last expression of a body, the value a `let`, `progn` or clause produces. */
export function xalInLastTy(es: unknown, env: unknown): unknown {
  if ((!pairp(es))) {
    return null;
  } else if ((!pairp(tail(es)))) {
    return xalInTyOf(head(es), env);
  } else {
    return xalInLastTy(tail(es), env);
  }
}

/** Static types of the bodies of `cond`, `case` or `match` clauses, joined. */
export function xalInClausesTy(cls: unknown, env: unknown, skip: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return acc;
  } else {
    const cl = head(cls);
    return xalInClausesTy(tail(cls), env, skip, (
      (pairp(cl) && al_truthy(xalProperListP(cl)))
        ? xalInJoinTy(acc, xalInLastTy((al_truthy(skip) ? tail(cl) : cl), env))
        : acc
    ));
  }
}

/** Extends the variable-type environment with one `let`/`let*` binding list. */
export function xalInBindEnv(binds: unknown, env: unknown, cur: unknown, seqP: unknown): unknown {
  if ((!pairp(binds))) {
    return cur;
  } else {
    const b = head(binds);
    if ((!(pairp(b) && (xalProperListLen(b) === 2n)))) {
      return xalInBindEnv(tail(binds), env, cur, seqP);
    } else {
      const lp = xalLetLhsParts(head(b));
      return xalInBindEnv(tail(binds), env, (
        (lp === null)
          ? cur
          : xalInEnvPut(cur, al_at(lp, 0n), (
            al_truthy(al_at(lp, 1n))
              ? al_at(lp, 2n)
              : xalInTyOf(head(tail(b)), (al_truthy(seqP) ? cur : env))
          ))
      ), seqP);
    }
  }
}

/** Records one variable's static type (nil clears a shadowed outer binding). */
export function xalInEnvPut(env: unknown, nm: unknown, ty: unknown): unknown {
  if ((symbolp(nm) && (!(nm === null)) && (!(al_eq(nm, true))))) {
    return [mapPut(al_at(env, 0n), nm, ty), al_at(env, 1n), al_at(env, 2n), al_at(env, 3n), al_at(env, 4n)];
  } else {
    return env;
  }
}

/** Clears a list of binder names so an inner binder never inherits an outer type. */
export function xalInEnvClear(env: unknown, names: unknown): unknown {
  if ((names === null)) {
    return env;
  } else {
    return xalInEnvClear(xalInEnvPut(env, head(names), null), tail(names));
  }
}

/** Extends the environment with a typed parameter list (`(x int)` annotations; bare names clear). */
export function xalInEnvParams(ps: unknown, env: unknown): unknown {
  if ((!pairp(ps))) {
    return env;
  } else {
    const p = head(ps);
    const nm = (pairp(p) ? head(p) : p);
    const ty = ((pairp(p) && (xalProperListLen(p) >= 2n)) ? head(tail(p)) : null);
    return xalInEnvParams(tail(ps), xalInEnvPut(env, nm, ty));
  }
}

/**
 * Binds a `match` pattern: a bare variable takes the scrutinee's type, a data-variant pattern binds each
 * field to its declared field type, and every other binder is cleared.
 */
export function xalInBindPat(pat: unknown, sty: unknown, env: unknown): unknown {
  const vmap = al_at(env, 2n);
  const env0 = xalInEnvClear(env, xalCollectPatVars(pat, vmap, null));
  if ((symbolp(pat) && (!(pat === null)) && (!(al_eq(pat, true))) && (!vmap.has(pat)))) {
    return xalInEnvPut(env0, pat, sty);
  } else {
    return xalInBindPatFields(pat, env0, vmap);
  }
}

/** Binds the positional fields of a data-variant pattern to their declared field types, at any depth. */
export function xalInBindPatFields(pat: unknown, env: unknown, vmap: unknown): unknown {
  if ((!(pairp(pat) && al_truthy(xalProperListP(pat))))) {
    return env;
  } else if ((symbolp(head(pat)) && (!(head(pat) === null)) && vmap.has(head(pat)))) {
    return xalInBindPatArgs(tail(pat), al_at((vmap.get(head(pat)) ?? null), 3n), env, vmap);
  } else {
    return xalInBindPatList(pat, env, vmap);
  }
}

/** Binds one data-variant pattern's arguments to the variant's declared field types. */
export function xalInBindPatArgs(args: unknown, ftypes: unknown, env: unknown, vmap: unknown): unknown {
  if ((!pairp(args))) {
    return env;
  } else {
    const a = head(args);
    const ft = al_list_head_or(ftypes, null);
    const env1 = (
      (symbolp(a) && (!(a === null)) && (!(al_eq(a, true))))
        ? xalInEnvPut(env, a, ft)
        : xalInBindPatFields(a, env, vmap)
    );
    return xalInBindPatArgs(tail(args), (pairp(ftypes) ? tail(ftypes) : null), env1, vmap);
  }
}

/** Walks a sub-pattern list rebinding every nested data-variant pattern it contains. */
export function xalInBindPatList(xs: unknown, env: unknown, vmap: unknown): unknown {
  if ((!pairp(xs))) {
    return env;
  } else {
    return xalInBindPatList(tail(xs), xalInBindPatFields(head(xs), env, vmap), vmap);
  }
}

/** Static types of a `match`/`recv-match` arm body list, joined, with pattern binders bound. */
export function xalInMatchTy(cls: unknown, sty: unknown, env: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return acc;
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xalProperListP(cl))))) {
      return xalInMatchTy(tail(cls), sty, env, acc);
    } else {
      const sr = xalSplitMatchClause(cl);
      if ((al_at(sr, 0n) === null)) {
        return xalInMatchTy(tail(cls), sty, env, acc);
      } else {
        return xalInMatchTy(tail(cls), sty, env, xalInJoinTy(acc, xalInLastTy(al_at(sr, 4n), xalInBindPat(al_at(sr, 1n), sty, env))));
      }
    }
  }
}

/** Binds the targets of a `bind`/`mv-let` to the component types of a direct `(values ...)` producer. */
export function xalInBindMv(vars: unknown, prod: unknown, env: unknown): unknown {
  const vs = xalMvBinderSyms(vars, null);
  if ((pairp(prod) && al_truthy(xalnTagP(prod, sym("values"))) && al_truthy(xalProperListP(prod)))) {
    return xalInBindMvLoop(vs, tail(prod), env);
  } else {
    return xalInEnvClear(env, vs);
  }
}

/** Binds each `bind` target to the static type of the matching `(values ...)` component. */
export function xalInBindMvLoop(vs: unknown, es: unknown, env: unknown): unknown {
  if ((vs === null)) {
    return env;
  } else {
    return xalInBindMvLoop(tail(vs), (pairp(es) ? tail(es) : null), xalInEnvPut(env, head(vs), (pairp(es) ? xalInTyOf(head(es), env) : null)));
  }
}

/**
 * Static type of an applied lambda `((lambda (p ...) body) arg ...)`, with its parameters bound to the
 * argument types so a value passed into an untyped lambda keeps its type.
 */
export function xalInLambdaAppTy(hd: unknown, args: unknown, env: unknown): unknown {
  if ((!(al_truthy(xalProperListP(hd)) &&
    (xalProperListLen(hd) >= 3n) &&
    al_truthy(xalProperListP(head(tail(hd))))))) {
    return null;
  } else {
    return xalInLastTy(tail(tail(hd)), xalInLambdaEnv(head(tail(hd)), args, env));
  }
}

/** Binds an applied lambda's parameters to the static types of the arguments at the call. */
export function xalInLambdaEnv(ps: unknown, args: unknown, env: unknown): unknown {
  if ((!pairp(ps))) {
    return env;
  } else {
    const p = head(ps);
    const nm = (pairp(p) ? head(p) : p);
    const dty = ((pairp(p) && (xalProperListLen(p) >= 2n)) ? head(tail(p)) : null);
    const aty = (pairp(args) ? xalInTyOf(head(args), env) : null);
    return xalInLambdaEnv(tail(ps), (pairp(args) ? tail(args) : null), xalInEnvPut(env, nm, ((dty === null) ? aty : dty)));
  }
}

/**
 * Static type of an expression: tracked variables, callee results, struct and variant field reads, element
 * reads, arithmetic joins and every control-flow merge.  nil means "not tracked", never "safe to wrap".
 */
export function xalInTyOf(e: unknown, env: unknown): unknown {
  if (numberp(e)) {
    return null;
  } else if ((symbolp(e) && (!(e === null)) && (!(al_eq(e, true))))) {
    return al_map_get_or(al_at(env, 0n), e, null);
  } else if ((!(pairp(e) && al_truthy(xalProperListP(e))))) {
    return null;
  } else if ((pairp(head(e)) && al_eq(head(head(e)), sym("lambda")))) {
    return xalInLambdaAppTy(head(e), tail(e), env);
  } else if ((!(symbolp(head(e)) && (!(head(e) === null))))) {
    return null;
  } else if ((al_at(env, 0n)).has(head(e))) {
    return null;
  } else {
    const hd = head(e);
    const args = tail(e);
    const n = xalProperListLen(tail(e));
    if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("quasiquote")))) {
      return null;
    } else if ((al_eq(hd, sym("if")) && (n >= 3n))) {
      return xalInJoinTy(xalInTyOf(nth(2n, e), env), xalInTyOf(nth(3n, e), env));
    } else if ((al_eq(hd, sym("if")) && (n === 2n))) {
      return xalInTyOf(nth(2n, e), env);
    } else if (al_eq(hd, sym("progn"))) {
      return xalInLastTy(args, env);
    } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("let*")) || al_eq(hd, sym("par-let"))) &&
      (n >= 1n) &&
      al_truthy(xalProperListP(head(args))))) {
      return xalInLastTy(tail(args), xalInBindEnv(head(args), env, env, al_bool((!(al_eq(hd, sym("let")))))));
    } else if (al_eq(hd, sym("cond"))) {
      return xalInClausesTy(args, env, true, null);
    } else if ((al_eq(hd, sym("case")) && (n >= 1n))) {
      return xalInClausesTy(tail(args), env, true, null);
    } else if (((al_eq(hd, sym("match")) || al_eq(hd, sym("recv-match"))) && (n >= 1n))) {
      return xalInMatchTy(tail(args), xalInTyOf(head(args), env), env, null);
    } else if (((al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let"))) &&
      (n >= 2n) &&
      al_truthy(xalProperListP(head(args))))) {
      return xalInLastTy(tail(tail(args)), xalInBindMv(head(args), nth(1n, args), env));
    } else if ((al_eq(hd, sym("with-arena")) && (n >= 1n))) {
      return xalInLastTy(args, env);
    } else if ((al_eq(hd, sym("catch-return")) && (n >= 1n))) {
      return xalInLastTy(args, env);
    } else if (al_truthy(xalInArithHeadP(hd))) {
      return xalInJoinList(args, env, null);
    } else if ((al_truthy(xalInElemReadP(hd)) && (n >= 1n))) {
      return xalInElemTy(xalInTyOf((al_eq(hd, sym("nth")) ? nth(2n, e) : head(args)), env));
    } else if ((al_at(env, 3n)).has(hd)) {
      const rec = ((al_at(env, 3n)).get(hd) ?? null);
      if (al_eq(al_at(rec, 0n), sym("get"))) {
        return al_at(rec, 3n);
      } else if (al_eq(al_at(rec, 0n), sym("make"))) {
        return al_at(rec, 1n);
      } else {
        return null;
      }
    } else if ((al_at(env, 1n)).has(hd)) {
      return ((al_at(env, 1n)).get(hd) ?? null);
    } else {
      return null;
    }
  }
}

/** The static tag of an expression: the only two tags this pass acts on. */
export function xalInTag(e: unknown, env: unknown): unknown {
  return xalInTagOfType(xalInTyOf(e, env));
}

/** Reports the first argument carrying a rejected tag, or nil when every argument is acceptable. */
export function xalInBadArg(args: unknown, env: unknown, wantNumOnly: unknown): unknown {
  if ((!pairp(args))) {
    return null;
  } else {
    const tg = xalInTag(head(args), env);
    if ((al_eq(tg, sym("num")) || ((!al_truthy(wantNumOnly)) && al_eq(tg, sym("intx"))))) {
      return cons(tg, head(args));
    } else {
      return xalInBadArg(tail(args), env, wantNumOnly);
    }
  }
}

/** Rejects an operator application whose operand is statically `int` (fx ops) or `num` (all arithmetic). */
export function xalInCheckOp(hd: unknown, args: unknown, env: unknown, where: unknown): unknown {
  const isFx = xalInFxOpP(hd);
  const isAr = xalInArithOpP(hd);
  if ((!(al_truthy(isFx) || al_truthy(isAr)))) {
    return cons(true, null);
  } else {
    const bad = xalInBadArg(args, env, al_bool((!al_truthy(isFx))));
    if ((bad === null)) {
      return cons(true, null);
    } else if (al_eq(head(bad), sym("intx"))) {
      return cons(
        null,
        ("Type error: fixnum-only operator " + al_str(hd) + " applied to the exact integer " + formatSexp(tail(bad)) + " in " + where + ": an int carries no 61-bit fixnum range")
      );
    } else {
      return cons(
        null,
        ("Type error: operator " + al_str(hd) + " applied to the num value " + formatSexp(tail(bad)) + " in " + where + ": arithmetic over num is unmodelled float arithmetic")
      );
    }
  }
}

/**
 * Rejects an `int` or `num` value flowing into a position the runtime range-checks as `i64`: narrowing is
 * never free, so it fails closed instead of extracting an unchecked boundary.
 */
export function xalInCheckNarrow(ty: unknown, e: unknown, env: unknown, where: unknown, what: unknown): unknown {
  const tg = xalInTag(e, env);
  if (((tg === null) || (!(al_truthy(xalI64TypeP(ty)) || al_truthy(xalF64TypeP(ty)))))) {
    return cons(true, null);
  } else {
    return cons(
      null,
      ("Type error: " + (al_eq(tg, sym("intx")) ? "exact integer " : "num value ") + formatSexp(e) + " flows into the " + xalUnbangTypeStr(ty) + " " + what + " in " + where + ": narrowing needs a proved 61-bit fixnum range")
    );
  }
}

/** Checks every argument of a call against the callee's declared parameter types. */
export function xalInCheckArgs(args: unknown, ptypes: unknown, env: unknown, where: unknown, callee: unknown): unknown {
  if (((!pairp(args)) || (!pairp(ptypes)))) {
    return cons(true, null);
  } else {
    return xalLetOk(
      (r(xalInCheckNarrow(head(ptypes), head(args), env, where, ("parameter of " + callee))))(),
      xalInCheckArgs(tail(args), tail(ptypes), env, where, callee)
    );
  }
}

/** Checks the element arguments of a packed-vector operation, whose values the runtime range-checks. */
export function xalInCheckPacked(args: unknown, env: unknown, where: unknown, op: unknown): unknown {
  if ((!pairp(args))) {
    return cons(true, null);
  } else {
    const tg = xalInTag(head(args), env);
    if ((tg === null)) {
      return xalInCheckPacked(tail(args), env, where, op);
    } else {
      return cons(
        null,
        ("Type error: " + (al_eq(tg, sym("intx")) ? "exact integer " : "num value ") + formatSexp(head(args)) + " passed to " + al_str(op) + " in " + where + ": a packed vector element needs a proved 61-bit fixnum range")
      );
    }
  }
}

/** Threads the audit across a list of expressions, stopping at the first rejection. */
export function xalInCheckList(es: unknown, env: unknown, where: unknown): unknown {
  if ((!pairp(es))) {
    return cons(true, null);
  } else {
    return xalLetOk((r(xalInCheckExpr(head(es), env, where)))(), xalInCheckList(tail(es), env, where));
  }
}

/** Checks one `let`/`let*` binding list and returns the extended environment. */
export function xalInCheckBinds(binds: unknown, env: unknown, cur: unknown, seqP: unknown, where: unknown): unknown {
  if ((!pairp(binds))) {
    return cons(true, cur);
  } else {
    const b = head(binds);
    if ((!(pairp(b) && (xalProperListLen(b) === 2n)))) {
      return xalInCheckBinds(tail(binds), env, cur, seqP, where);
    } else {
      const ev = (al_truthy(seqP) ? cur : env);
      const lp = xalLetLhsParts(head(b));
      return xalLetOk(
        (r(xalInCheckExpr(head(tail(b)), ev, where)))(
          _n(
            (
              ((!(lp === null)) && al_truthy(al_at(lp, 1n)))
                ? xalInCheckNarrow(al_at(lp, 2n), head(tail(b)), ev, where, "binder")
                : cons(true, null)
            )
          )
        ),
        xalInCheckBinds(tail(binds), env, (
          (lp === null)
            ? cur
            : xalInEnvPut(cur, al_at(lp, 0n), (al_truthy(al_at(lp, 1n)) ? al_at(lp, 2n) : xalInTyOf(head(tail(b)), ev)))
        ), seqP, where)
      );
    }
  }
}

/** Audits every arm of a `match`/`recv-match` with its pattern binders bound. */
export function xalInCheckMatch(cls: unknown, sty: unknown, env: unknown, where: unknown): unknown {
  if ((!pairp(cls))) {
    return cons(true, null);
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xalProperListP(cl))))) {
      return xalInCheckMatch(tail(cls), sty, env, where);
    } else {
      const sr = xalSplitMatchClause(cl);
      if ((al_at(sr, 0n) === null)) {
        return xalInCheckMatch(tail(cls), sty, env, where);
      } else {
        const env2 = xalInBindPat(al_at(sr, 1n), sty, env);
        return xalLetOk(
          (rg((al_truthy(al_at(sr, 2n)) ? xalInCheckExpr(al_at(sr, 3n), env2, where) : cons(true, null))))(rb(xalInCheckList(al_at(sr, 4n), env2, where))),
          xalInCheckMatch(tail(cls), sty, env, where)
        );
      }
    }
  }
}

/** Audits `case` clause bodies only: a clause head holds literal keys, never an applied operator. */
export function xalInCheckCase(cls: unknown, env: unknown, where: unknown): unknown {
  if ((!pairp(cls))) {
    return cons(true, null);
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xalProperListP(cl))))) {
      return xalInCheckCase(tail(cls), env, where);
    } else {
      return xalLetOk((rb(xalInCheckList(tail(cl), env, where)))(), xalInCheckCase(tail(cls), env, where));
    }
  }
}

/** Collects the binder names of a parameter list so they shadow any outer binding. */
export function xalInParamSyms(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const nm = (pairp(head(ps)) ? head(head(ps)) : head(ps));
    return xalInParamSyms(tail(ps), ((symbolp(nm) && (!(nm === null)) && (!(al_eq(nm, true)))) ? cons(nm, acc) : acc));
  }
}

/**
 * Recognizes `(fixnump x)` on a tracked variable: the Wave-T11 test whose true branch proves the value
 * is an exact integer inside the 61-bit fixnum range, so an `int` or `num` receiver narrows to `i64` there.
 */
export function xalInFixnumpTestP(e: unknown, env: unknown): boolean {
  return (
    pairp(e)
      ? (
        al_truthy(xalProperListP(e))
          ? (
            al_bool((xalProperListLen(e) === 2n)) &&
            (
              al_eq(head(e), sym("fixnump")) &&
              (
                al_bool((!((al_at(env, 0n)).has(sym("fixnump"))))) &&
                (
                  symbolp(head(tail(e))) &&
                  (al_bool((!(head(tail(e)) === null))) && al_bool((!(al_eq(head(tail(e)), true)))))
                )
              )
            )
          )
          : null
      )
      : null
  );
}

/** Recursively audits one expression for every Wave-T11 fail-closed rule. */
export function xalInCheckExpr(e: unknown, env: unknown, where: unknown): unknown {
  if ((!(pairp(e) && al_truthy(xalProperListP(e))))) {
    return cons(true, null);
  } else if ((pairp(head(e)) && al_eq(head(head(e)), sym("lambda")))) {
    return xalLetOk(
      (ra(xalInCheckList(tail(e), env, where)))(),
      xalInCheckList(tail(tail(head(e))), xalInLambdaEnv(head(tail(head(e))), tail(e), env), where)
    );
  } else {
    const hd = head(e);
    const args = tail(e);
    const n = xalProperListLen(tail(e));
    if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("quasiquote")))) {
      return cons(true, null);
    } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("let*")) || al_eq(hd, sym("par-let"))) &&
      (n >= 1n) &&
      al_truthy(xalProperListP(head(args))))) {
      return xalLetOk(
        (env2(xalInCheckBinds(head(args), env, env, al_bool((!(al_eq(hd, sym("let"))))), where)))(),
        xalInCheckList(tail(args), env2, where)
      );
    } else if ((al_eq(hd, sym("lambda")) && (n >= 1n) && al_truthy(xalProperListP(head(args))))) {
      return xalInCheckList(tail(args), xalInEnvParams(head(args), xalInEnvClear(env, xalInParamSyms(head(args), null))), where);
    } else if ((al_eq(hd, sym("if")) && (n >= 2n) && al_truthy(xalInFixnumpTestP(head(args), env)))) {
      return xalLetOk(
        (rc(xalInCheckExpr(head(args), env, where)))(rt(xalInCheckExpr(nth(1n, args), xalInEnvPut(env, head(tail(head(args))), sym("i64")), where))),
        xalInCheckList(tail(tail(args)), env, where)
      );
    } else if (((al_eq(hd, sym("match")) || al_eq(hd, sym("recv-match"))) && (n >= 1n))) {
      return xalLetOk(
        (rs(xalInCheckExpr(head(args), env, where)))(
          rn(
            (
              al_truthy(xalInPatsAllVarP(tail(args)))
                ? cons(true, null)
                : xalInCheckNoNum(head(args), env, where, "match")
            )
          )
        ),
        xalInCheckMatch(tail(args), xalInTyOf(head(args), env), env, where)
      );
    } else if ((al_eq(hd, sym("case")) && (n >= 1n))) {
      return xalLetOk(
        (rs(xalInCheckExpr(head(args), env, where)))(rn(xalInCheckNoNum(head(args), env, where, "case"))),
        xalInCheckCase(tail(args), env, where)
      );
    } else if (((al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let"))) &&
      (n >= 2n) &&
      al_truthy(xalProperListP(head(args))))) {
      return xalLetOk(
        (rp(xalInCheckExpr(nth(1n, args), env, where)))(),
        xalInCheckList(tail(tail(args)), xalInBindMv(head(args), nth(1n, args), env), where)
      );
    } else if ((!(symbolp(hd) && (!(hd === null)) && (!(al_eq(hd, true)))))) {
      return xalInCheckList(e, env, where);
    } else if ((al_at(env, 0n)).has(hd)) {
      return xalInCheckList(args, env, where);
    } else {
      return xalLetOk(
        (ro(xalInCheckOp(hd, args, env, where)))(
          rp(
            (
              al_truthy(xalInPackedOpP(hd))
                ? xalInCheckPacked(tail(args), env, where, hd)
                : cons(true, null)
            )
          ),
          rc(
            (
              (al_at(env, 4n)).has(hd)
                ? xalInCheckArgs(args, ((al_at(env, 4n)).get(hd) ?? null), env, where, al_str(hd))
                : cons(true, null)
            )
          ),
          rs(
            (
              (al_at(env, 3n)).has(hd)
                ? xalInCheckSop(((al_at(env, 3n)).get(hd) ?? null), args, env, where, hd)
                : cons(true, null)
            )
          ),
          rv(
            (
              (al_at(env, 2n)).has(hd)
                ? xalInCheckArgs(args, al_at(((al_at(env, 2n)).get(hd) ?? null), 3n), env, where, al_str(hd))
                : cons(true, null)
            )
          )
        ),
        xalInCheckList(args, env, where)
      );
    }
  }
}

/**
 * Rejects dispatching on a `num` scrutinee: a literal key is compared with the runtime's `equal`, which
 * parts company with the model on a float value.
 */
export function xalInCheckNoNum(e: unknown, env: unknown, where: unknown, what: unknown): unknown {
  if ((!(al_eq(xalInTag(e, env), sym("num"))))) {
    return cons(true, null);
  } else {
    return cons(
      null,
      ("Type error: " + what + " dispatches on the num value " + formatSexp(e) + " in " + where + ": a num key comparison is unmodelled float equality")
    );
  }
}

/** True when every pattern of a `match` is a plain binder, which never compares the scrutinee. */
export function xalInPatsAllVarP(cls: unknown): unknown {
  if ((!pairp(cls))) {
    return true;
  } else if ((!(pairp(head(cls)) && al_truthy(xalProperListP(head(cls)))))) {
    return true;
  } else {
    const sr = xalSplitMatchClause(head(cls));
    return (
      al_truthy((
        (al_at(sr, 0n) === null)
          ? true
          : (() => {
            const pat = al_at(sr, 1n);
            return (symbolp(pat) && al_bool((!(pat === null))));
          })()
      ))
        ? xalInPatsAllVarP(tail(cls))
        : null
    );
  }
}

/** Checks a struct constructor or `-with-` updater argument against the declared field type. */
export function xalInCheckSop(rec: unknown, args: unknown, env: unknown, where: unknown, op: unknown): unknown {
  if (al_eq(al_at(rec, 0n), sym("make"))) {
    return xalInCheckArgs(args, al_at(rec, 3n), env, where, al_str(op));
  } else if (al_eq(al_at(rec, 0n), sym("set"))) {
    if ((pairp(args) && pairp(tail(args)))) {
      return xalInCheckNarrow(al_at(rec, 3n), nth(1n, args), env, where, ("field of " + al_str(op)));
    } else {
      return cons(true, null);
    }
  } else {
    return cons(true, null);
  }
}

/**
 * Indexes every pure function's declared return type and parameter types, so a callee result keeps its tag
 * and an argument is checked against the parameter the runtime range-checks.
 */
export function xalInCollectSigs(defuns: unknown, rets: unknown, ptys: unknown): unknown {
  if ((defuns === null)) {
    return cons(rets, ptys);
  } else {
    return xalInCollectSigs(tail(defuns), (() => {
      const rt = al_at(head(defuns), 4n);
      if ((rt === null)) {
        return rets;
      } else {
        return mapPut(rets, al_at(head(defuns), 0n), rt);
      }
    })(), mapPut(ptys, al_at(head(defuns), 0n), al_at(head(defuns), 3n)));
  }
}

/** Rebuilds `(name type)` pairs from a parsed defun's parallel parameter and parameter-type lists. */
export function xalInZipParams(names: unknown, types: unknown, acc: unknown): unknown {
  if ((!pairp(names))) {
    return reverse(acc);
  } else {
    return xalInZipParams(tail(names), (pairp(types) ? tail(types) : null), cons([head(names), al_list_head_or(types, null)], acc));
  }
}

/**
 * Audits one function: its body, its contracts (where `result` carries the declared return type), its
 * termination measures, and the narrowing its own return position performs.
 */
export function xalInCheckDefuns(defuns: unknown, env: unknown): unknown {
  if ((defuns === null)) {
    return cons(true, null);
  } else {
    const d = head(defuns);
    const nm = ("function " + al_str(al_at(d, 0n)));
    const ret = al_at(d, 4n);
    const env1 = xalInEnvParams(xalInZipParams(al_at(d, 1n), al_at(d, 3n), null), env);
    const env2 = xalInEnvPut(env1, sym("result"), ret);
    return xalLetOk(
      (rb(xalInCheckList(al_at(d, 2n), env1, nm)))(
        rr(
          (
            (ret === null)
              ? cons(true, null)
              : xalInCheckNarrow(ret, xalInBodyExpr(al_at(d, 2n)), env1, nm, "return")
          )
        ),
        rq(xalInCheckList(al_at(d, 6n), env2, nm)),
        re(xalInCheckList(al_at(d, 7n), env2, nm)),
        rd(xalInCheckList(al_at(d, 8n), env2, nm))
      ),
      xalInCheckDefuns(tail(defuns), env)
    );
  }
}

/** The expression a function's body returns, the one its declared return type range-checks. */
export function xalInBodyExpr(body: unknown): unknown {
  if ((!pairp(body))) {
    return null;
  } else if ((!pairp(tail(body)))) {
    return head(body);
  } else {
    return xalInBodyExpr(tail(body));
  }
}

/** Audits both sides of every law under its quantified binders. */
export function xalInCheckLaws(laws: unknown, env: unknown): unknown {
  if ((laws === null)) {
    return cons(true, null);
  } else {
    const f = head(laws);
    const env2 = xalInEnvParams(nth(2n, f), xalInEnvClear(env, xalInParamSyms(nth(2n, f), null)));
    return xalLetOk(
      (r(xalInCheckList([nth(3n, f), nth(4n, f)], env2, ("law " + al_str(head(tail(f)))))))(),
      xalInCheckLaws(tail(laws), env)
    );
  }
}

/** Entry point of the Wave-T11 exact-int / num audit over all parsed defuns, laws and top-level forms. */
export function xalCheckIntnumParsed(defuns: unknown, laws: unknown, topOther: unknown, tenv: unknown): unknown {
  const sigs = xalInCollectSigs(defuns, new Map(), new Map());
  const env = [new Map(), head(sigs), xalTenvVmap(tenv), xalTenvSop(tenv), tail(sigs)];
  return xalLetOk(
    (rd(xalInCheckDefuns(defuns, env)))(rl(xalInCheckLaws(laws, env))),
    xalInCheckList(topOther, env, "top-level")
  );
}

/** Checks whether a byte is an ASCII letter or underscore allowed to start a module path segment. */
export function xalModSegStartP(c: unknown): unknown {
  return (
    (al_bool((c >= 65n)) && al_bool((c <= 90n))) ||
    ((al_bool((c >= 97n)) && al_bool((c <= 122n))) || al_bool((c === 95n)))
  );
}

/** Checks whether a byte is allowed inside a module path segment (alphanumeric, `_`, or `-`). */
export function xalModSegCharP(c: unknown): unknown {
  return al_or(
    xalModSegStartP(c),
    () => ((al_bool((c >= 48n)) && al_bool((c <= 57n))) || al_bool((c === 45n)))
  );
}

/** Verifies that every trailing character of a module segment satisfies `xal-mod-seg-char-p`. */
export function xalModValidSegLoop(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xalModSegCharP(al_at(s, i)))) {
    return xalModValidSegLoop(s, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** Validates a single module alias or segment name (1–64 chars, valid start and body characters). */
export function xalModValidSegP(s: unknown): unknown {
  return (
    stringp(s)
      ? (
        (al_len(s) >= 1n)
          ? (
            (al_len(s) <= 64n)
              ? (al_truthy(xalModSegStartP(al_at(s, 0n))) ? xalModValidSegLoop(s, 1n, al_len(s)) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** Validates a dot-separated module path, enforcing non-empty segments and at most 8 segments. */
export function xalModValidNameLoop(s: unknown, i: unknown, n: unknown, segLen: unknown, segCnt: unknown): unknown {
  if ((i >= n)) {
    return (al_bool((segLen > 0n)) && al_bool((segCnt <= 8n)));
  } else {
    const c = al_at(s, i);
    if ((c === 46n)) {
      if (((segLen === 0n) || (segCnt >= 8n))) {
        return null;
      } else {
        return xalModValidNameLoop(s, al_wrap((i + 1n)), n, 0n, al_wrap((segCnt + 1n)));
      }
    } else if ((segLen === 0n)) {
      if (al_truthy(xalModSegStartP(c))) {
        return xalModValidNameLoop(s, al_wrap((i + 1n)), n, 1n, segCnt);
      } else {
        return null;
      }
    } else if (al_truthy(xalModSegCharP(c))) {
      return xalModValidNameLoop(s, al_wrap((i + 1n)), n, al_wrap((segLen + 1n)), segCnt);
    } else {
      return null;
    }
  }
}

/** Validates a full dotted module name (1–64 chars, <= 8 segments) matching the compiler's module grammar. */
export function xalModValidNameP(s: unknown): unknown {
  return (
    stringp(s)
      ? (
        (al_len(s) >= 1n)
          ? ((al_len(s) <= 64n) ? xalModValidNameLoop(s, 0n, al_len(s), 0n, 1n) : null)
          : null
      )
      : null
  );
}

/** Fast pre-check detecting whether a file contains any top-level `(module ...)` or `(import ...)` forms. */
export function xalModHasFormsP(forms: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)) && (!(al_truthy(xalnTagP(f, true)))))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "module") || al_equal(hn, "import"))) {
        return true;
      } else {
        return xalModHasFormsP(tail(forms));
      }
    } else {
      return xalModHasFormsP(tail(forms));
    }
  }
}

/** Ensures a module-local declaration/export symbol contains no `/` and returns its lowercased name. */
export function xalModCheckNoSlashSym(sym_2: unknown, what: unknown): unknown {
  if (((!symbolp(sym_2)) || (sym_2 === null) || al_eq(sym_2, true))) {
    return cons(null, ("Module error: expected identifier for " + what));
  } else {
    const s = al_str(sym_2);
    if ((xalLastSlashLoop(s, 0n, -1n) >= 0n)) {
      return cons(null, ("Module error: identifier cannot contain '/': " + s));
    } else {
      return cons(true, stringDowncase(s));
    }
  }
}

/** Converts a list of symbols/strings into a lowercased membership map (e.g. generic type params). */
export function xalModStrListToMap(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    return xalModStrListToMap(tail(xs), mapPut(m, stringDowncase(al_str(head(xs))), true));
  }
}

/** Adds bare or `(name type)` parameter symbols (ignoring `&rest`) into a lowercased lexical-scope map. */
export function xalModSymListToStrMap(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const nm = (pairp(head(xs)) ? head(head(xs)) : head(xs));
    return xalModSymListToStrMap(tail(xs), (
      (symbolp(nm) && (!al_truthy(xalRestSymP(nm))))
        ? mapPut(m, stringDowncase(al_str(nm)), true)
        : m
    ));
  }
}

/** Copies key-value entries from a source map into a destination map. */
export function xalModMergeMaps(dst: unknown, srcKeys: unknown, src: unknown): unknown {
  if ((srcKeys === null)) {
    return dst;
  } else {
    return xalModMergeMaps(mapPut(dst, head(srcKeys), (src.get(head(srcKeys)) ?? null)), tail(srcKeys), src);
  }
}

/** Pre-scans a module body for `struct`/`defstruct`/`data`/`type` declarations to map local type names to generic arity. */
export function xalModCollectBodyTnames(body: unknown, tmap: unknown): unknown {
  if ((body === null)) {
    return tmap;
  } else {
    const f = head(body);
    if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)) && (xalProperListLen(f) >= 2n))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type"))) {
        const hdr = xalParseTypeHeader(head(tail(f)));
        if ((!(hdr === null))) {
          return xalModCollectBodyTnames(tail(body), mapPut(tmap, al_at(hdr, 0n), xalTmapEntryFromParams(al_at(hdr, 1n))));
        } else {
          return xalModCollectBodyTnames(tail(body), tmap);
        }
      } else {
        return xalModCollectBodyTnames(tail(body), tmap);
      }
    } else {
      return xalModCollectBodyTnames(tail(body), tmap);
    }
  }
}

/** Extracts the field name symbol from either a bare field or typed `(field type)` specifier. */
export function xalModFieldNameSym(spec: unknown): unknown {
  if (pairp(spec)) {
    return head(spec);
  } else {
    return spec;
  }
}

/** Registers a module struct's generated getter (`S-f`) and updater (`S-with-f`) names in the module defmap. */
export function xalModAddStructDefs(nstr: unknown, fields: unknown, defmap: unknown): unknown {
  if ((fields === null)) {
    return cons(true, defmap);
  } else {
    return xalLetOk(
      (fnm(xalModCheckNoSlashSym(xalModFieldNameSym(head(fields)), ("field of struct " + nstr))))(),
      (() => {
        const d1 = mapPut(defmap, (nstr + "-" + fnm), true);
        const d2 = mapPut(d1, (nstr + "-with-" + fnm), true);
        return xalModAddStructDefs(nstr, tail(fields), d2);
      })()
    );
  }
}

/** Registers a module ADT variant's generated field accessor names (`V-f`) in the module defmap. */
export function xalModAddDataVarDefs(vn: unknown, fspecs: unknown, defmap: unknown): unknown {
  if ((fspecs === null)) {
    return cons(true, defmap);
  } else {
    return xalLetOk(
      (fr(xalModCheckNoSlashSym(xalModFieldNameSym(head(fspecs)), ("field of variant " + vn))))(),
      xalModAddDataVarDefs(vn, tail(fspecs), mapPut(defmap, (vn + "-" + fr), true))
    );
  }
}

/** Registers all variant constructors, predicates, field getters, and nullary/ctor tags for a module `data` form. */
export function xalModAddDataVars(tname: unknown, vars: unknown, defmap: unknown, adtset: unknown, mname: unknown): unknown {
  if ((vars === null)) {
    return cons(true, cons(defmap, adtset));
  } else {
    const v = head(vars);
    const vsym = (symbolp(v) ? v : (pairp(v) ? head(v) : null));
    return xalLetOk(
      (vn(xalModCheckNoSlashSym(vsym, ("variant of " + tname))))(),
      (() => {
        const fspecs = (symbolp(v) ? null : (al_truthy(xalProperListP(tail(v))) ? tail(v) : null));
        const d1 = mapPut(mapPut(defmap, (vn + "-p"), true), vn, true);
        return xalLetOk(
          (dr(xalModAddDataVarDefs(vn, fspecs, d1)))(),
          (() => {
            const a1 = mapPut(adtset, vn, ((fspecs === null) ? sym("nullary") : sym("ctor")));
            return xalModAddDataVars(tname, tail(vars), dr, a1, mname);
          })()
        );
      })()
    );
  }
}

/** Validates and collects exported symbol names from an `(export ...)` form inside a module. */
export function xalModAddExportsLoop(syms: unknown, mname: unknown, exps: unknown): unknown {
  if ((syms === null)) {
    return cons(true, exps);
  } else {
    return xalLetOk(
      (sr(xalModCheckNoSlashSym(head(syms), ("export in module " + mname))))(),
      xalModAddExportsLoop(tail(syms), mname, cons(sr, exps))
    );
  }
}

/**
 * Registers every member name of a module-scoped trait (bodyless specs, default `def` methods and Wave-T15
 * `(:type Elem)` associated types) in the module defmap, so they qualify to `m/cmp` / `m/elem` and can be exported.
 */
export function xalModScanTraitMethods(xs: unknown, mname: unknown, defmap: unknown): unknown {
  if ((xs === null)) {
    return cons(true, defmap);
  } else if ((!pairp(xs))) {
    return cons(null, ("Trait error: malformed trait body in module " + mname));
  } else if (al_truthy(xalModSuperKwP(head(xs)))) {
    if ((!pairp(tail(xs)))) {
      return cons(null, ("Trait error: :super needs a supertrait list in module " + mname));
    } else {
      return xalModScanTraitMethods(tail(tail(xs)), mname, defmap);
    }
  } else if ((!(pairp(head(xs)) && al_truthy(xalProperListP(head(xs))) && pairp(tail(head(xs)))))) {
    return cons(null, ("Trait error: malformed method spec in module " + mname));
  } else {
    const m = head(xs);
    const h = (symbolp(head(m)) ? stringDowncase(al_str(head(m))) : "");
    const isDef = (al_equal(h, "def") || al_equal(h, "defun"));
    const nm = ((al_truthy(isDef) || al_equal(h, ":type")) ? head(tail(m)) : head(m));
    return xalLetOk(
      (hr((al_truthy(isDef) ? xalParseDefunHeaderChecked(nm) : cons(true, [nm, null]))))(nr(xalModCheckNoSlashSym((al_truthy(isDef) ? al_at(hr, 0n) : nm), ("trait method in module " + mname)))),
      xalModScanTraitMethods(tail(xs), mname, mapPut(defmap, nr, true))
    );
  }
}

/** Returns (cons t (vec (reverse exps) defmap typmap adtset (reverse imps))) or (cons nil err) */
export function xalModScanBody(body: unknown, mname: unknown, bodyTmap: unknown, exps: unknown, defmap: unknown, typmap: unknown, adtset: unknown, imps: unknown): unknown {
  if ((body === null)) {
    return cons(true, [reverse(exps), defmap, typmap, adtset, reverse(imps)]);
  } else {
    const f = head(body);
    if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "module")) {
        return cons(null, "Module error: nested modules are not allowed");
      } else if (al_equal(hn, "import")) {
        const imps1 = (
          (al_truthy(xalProperListP(f)) &&
            pairp(tail(f)) &&
            symbolp(head(tail(f))) &&
            (!(head(tail(f)) === null)) &&
            (!(al_eq(head(tail(f)), true))))
            ? cons(stringDowncase(al_str(head(tail(f)))), imps)
            : imps
        );
        return xalModScanBody(tail(body), mname, bodyTmap, exps, defmap, typmap, adtset, imps1);
      } else if (al_equal(hn, "export")) {
        if ((!al_truthy(xalProperListP(f)))) {
          return cons(null, ("Module error: invalid export form in module " + mname));
        } else {
          return xalLetOk(
            (er(xalModAddExportsLoop(tail(f), mname, exps)))(),
            xalModScanBody(tail(body), mname, bodyTmap, er, defmap, typmap, adtset, imps)
          );
        }
      } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local"))) {
        if ((!(al_truthy(xalProperListP(f)) && (xalProperListLen(f) >= 2n)))) {
          return cons(null, ("Module error: malformed " + hn + " in module " + mname));
        } else if ((al_truthy(xalModWhereDefP(f)) || al_truthy(xalModConstrainedDefP(f)))) {
          return xalLetOk(
            (nr(xalModCheckNoSlashSym(head(head(tail(f))), (hn + " in module " + mname))))(),
            xalModScanBody(tail(body), mname, bodyTmap, exps, mapPut(defmap, nr, true), typmap, adtset, imps)
          );
        } else {
          return xalLetOk(
            hr(xalParseDefunHeaderChecked(head(tail(f))))(nr(xalModCheckNoSlashSym(al_at(hr, 0n), (hn + " in module " + mname)))),
            xalModScanBody(tail(body), mname, bodyTmap, exps, mapPut(defmap, nr, true), typmap, adtset, imps)
          );
        }
      } else if (al_equal(hn, "defvar")) {
        if ((!(al_truthy(xalProperListP(f)) && (xalProperListLen(f) >= 2n)))) {
          return cons(null, ("Module error: malformed " + hn + " in module " + mname));
        } else {
          return xalLetOk(
            (nr(xalModCheckNoSlashSym(head(tail(f)), (hn + " in module " + mname))))(),
            xalModScanBody(tail(body), mname, bodyTmap, exps, mapPut(defmap, nr, true), typmap, adtset, imps)
          );
        }
      } else if (al_equal(hn, "type")) {
        if ((!(al_truthy(xalProperListP(f)) && (xalProperListLen(f) === 3n)))) {
          return cons(null, ("Type error: malformed type alias in module " + mname));
        } else {
          return xalLetOk(
            hr(xalParseTypeAliasHeaderChecked(head(tail(f))))(aname(xalModCheckNoSlashSym(al_at(hr, 0n), ("type alias in module " + mname)))),
            xalModScanBody(tail(body), mname, bodyTmap, exps, mapPut(defmap, aname, true), mapPut(typmap, aname, xalTmapEntryFromParams(al_at(hr, 1n))), adtset, imps)
          );
        }
      } else if ((al_equal(hn, "law") || al_equal(hn, "bidi-law") || al_equal(hn, "verify-theorem"))) {
        if ((al_truthy(xalProperListP(f)) && (xalProperListLen(f) >= 5n))) {
          return xalLetOk(
            (nr(xalModCheckNoSlashSym(head(tail(f)), (hn + " in module " + mname))))(),
            xalModScanBody(tail(body), mname, bodyTmap, exps, defmap, typmap, adtset, imps)
          );
        } else {
          return xalModScanBody(tail(body), mname, bodyTmap, exps, defmap, typmap, adtset, imps);
        }
      } else if (al_equal(hn, "trait")) {
        if ((!(al_truthy(xalProperListP(f)) &&
          (xalProperListLen(f) >= 3n) &&
          pairp(head(tail(f))) &&
          al_truthy(xalProperListP(head(tail(f))))))) {
          return cons(null, ("Trait error: malformed trait in module " + mname));
        } else {
          return xalLetOk(
            (tn(xalModCheckNoSlashSym(head(head(tail(f))), ("trait in module " + mname))))(dr(xalModScanTraitMethods(tail(tail(f)), mname, mapPut(defmap, tn, true)))),
            xalModScanBody(tail(body), mname, bodyTmap, exps, dr, xalModAssocTypmap(tail(tail(f)), xalProperListLen(tail(head(tail(f)))), typmap), adtset, imps)
          );
        }
      } else if (al_equal(hn, "impl")) {
        return xalModScanBody(tail(body), mname, bodyTmap, exps, defmap, typmap, adtset, imps);
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        if ((!(al_truthy(xalProperListP(f)) && pairp(tail(f))))) {
          return cons(null, ("Module error: invalid struct in module " + mname));
        } else {
          const hdr = xalParseTypeHeader(head(tail(f)));
          if ((hdr === null)) {
            return cons(null, ("Module error: invalid struct header in module " + mname));
          } else {
            return xalLetOk(
              (sname(xalModCheckNoSlashSym(al_at(hdr, 0n), ("struct in module " + mname))))(),
              (() => {
                const tparams = al_at(hdr, 2n);
                const fields = xalDefstructRawFieldsWith(tail(tail(f)), bodyTmap, tparams);
                const pres = xalParseParamList(fields);
                if (((head(pres) === null) || (!(al_at(tail(pres), 3n) === null)))) {
                  return cons(null, ("Module error: invalid struct fields in " + sname));
                } else {
                  const d0 = mapPut(mapPut(mapPut(defmap, (sname + "-p"), true), ("make-" + sname), true), sname, true);
                  return xalLetOk(
                    (dr(xalModAddStructDefs(sname, fields, d0)))(),
                    xalModScanBody(tail(body), mname, bodyTmap, exps, dr, mapPut(typmap, sname, xalTmapEntryFromParams(al_at(hdr, 1n))), adtset, imps)
                  );
                }
              })()
            );
          }
        }
      } else if (al_equal(hn, "data")) {
        if ((!(al_truthy(xalProperListP(f)) && pairp(tail(f))))) {
          return cons(null, ("Module error: invalid data type in module " + mname));
        } else {
          const hdr = xalParseTypeHeader(head(tail(f)));
          if ((hdr === null)) {
            return cons(null, ("Module error: invalid data header in module " + mname));
          } else {
            return xalLetOk(
              (tname(xalModCheckNoSlashSym(al_at(hdr, 0n), ("data type in module " + mname))))(),
              (() => {
                const d0 = mapPut(mapPut(defmap, (tname + "-p"), true), tname, true);
                return xalLetOk(
                  (vr(xalModAddDataVars(tname, tail(tail(f)), d0, adtset, mname)))(),
                  xalModScanBody(tail(body), mname, bodyTmap, exps, head(vr), mapPut(typmap, tname, xalTmapEntryFromParams(al_at(hdr, 1n))), tail(vr), imps)
                );
              })()
            );
          }
        }
      } else {
        return xalModScanBody(tail(body), mname, bodyTmap, exps, defmap, typmap, adtset, imps);
      }
    } else {
      return xalModScanBody(tail(body), mname, bodyTmap, exps, defmap, typmap, adtset, imps);
    }
  }
}

/**
 * Collects each module-scoped trait's method names, so exporting the trait exports its methods too (a trait
 * is useless to an importer without them, and the compiler exports them with it).
 */
export function xalModTraitMethodsMap(body: unknown, acc: unknown): unknown {
  if ((!pairp(body))) {
    return acc;
  } else {
    const f = head(body);
    if ((pairp(f) &&
      al_truthy(xalProperListP(f)) &&
      symbolp(head(f)) &&
      (!(head(f) === null)) &&
      al_equal(stringDowncase(al_str(head(f))), "trait") &&
      pairp(tail(f)) &&
      pairp(head(tail(f))) &&
      symbolp(head(head(tail(f)))))) {
      return xalModTraitMethodsMap(tail(body), mapPut(acc, stringDowncase(al_str(head(head(tail(f))))), xalModTraitMethodNames(tail(tail(f)), null)));
    } else {
      return xalModTraitMethodsMap(tail(body), acc);
    }
  }
}

/**
 * Member names declared by one trait body: bodyless specs, default `def` methods and, as in the compiler's
 * module pass, associated types, so exporting a trait exports its `m/Elem` with it.
 */
export function xalModTraitMethodNames(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else if (al_truthy(xalModSuperKwP(head(xs)))) {
    if (pairp(tail(xs))) {
      return xalModTraitMethodNames(tail(tail(xs)), acc);
    } else {
      return reverse(acc);
    }
  } else if ((pairp(head(xs)) &&
    al_truthy(xalProperListP(head(xs))) &&
    pairp(tail(head(xs))) &&
    symbolp(head(head(xs))) &&
    (!(head(head(xs)) === null)))) {
    const m = head(xs);
    const h = stringDowncase(al_str(head(m)));
    const nm = ((al_equal(h, "def") || al_equal(h, "defun")) ? (pairp(head(tail(m))) ? head(head(tail(m))) : head(tail(m))) : (al_equal(h, ":type") ? head(tail(m)) : head(m)));
    return xalModTraitMethodNames(tail(xs), ((symbolp(nm) && (!(nm === null))) ? cons(stringDowncase(al_str(nm)), acc) : acc));
  } else {
    return xalModTraitMethodNames(tail(xs), acc);
  }
}

/** Adds the method names of every exported trait to a module's export map. */
export function xalModAddTraitExports(keys: unknown, tmeths: unknown, exps: unknown): unknown {
  if ((keys === null)) {
    return exps;
  } else {
    return xalModAddTraitExports(tail(keys), tmeths, (tmeths.has(head(keys)) ? xalModStrListToMap((tmeths.get(head(keys)) ?? null), exps) : exps));
  }
}

/** Verifies that every symbol listed in a module's `(export ...)` clauses is actually defined in that module. */
export function xalModVerifyExports(exps: unknown, defmap: unknown, mname: unknown, acc: unknown): unknown {
  if ((exps === null)) {
    return cons(true, acc);
  } else {
    const e = head(exps);
    if ((!defmap.has(e))) {
      return cons(null, ("Module error: exported symbol " + e + " is not defined in module " + mname));
    } else {
      return xalModVerifyExports(tail(exps), defmap, mname, mapPut(acc, e, true));
    }
  }
}

/** Module record in modmap: (vec expmap defmap typmap adtset imps) */
export function xalModCollectLoop(forms: unknown, topSymTmap: unknown, modmap: unknown, modOrder: unknown, topdefs: unknown, toptypes: unknown, topadt: unknown): unknown {
  if ((forms === null)) {
    return cons(true, [modmap, reverse(modOrder), topdefs, toptypes, topadt]);
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "module")) {
        if (((!al_truthy(xalProperListP(f))) ||
          (!pairp(tail(f))) ||
          (!symbolp(head(tail(f)))) ||
          (head(tail(f)) === null) ||
          al_eq(head(tail(f)), true))) {
          return cons(null, "Module error: expected (module name ...)");
        } else {
          const mname = stringDowncase(al_str(head(tail(f))));
          if ((!al_truthy(xalModValidNameP(mname)))) {
            return cons(null, ("Module error: invalid module name " + al_str(head(tail(f)))));
          } else if (modmap.has(mname)) {
            return cons(null, ("Module error: duplicate module " + mname));
          } else {
            const body = tail(tail(f));
            const bodyTmap = xalModCollectBodyTnames(body, topSymTmap);
            return xalLetOk(
              (sc(xalModScanBody(body, mname, bodyTmap, null, new Map(), new Map(), new Map(), null)))(),
              (() => {
                const exps = al_at(sc, 0n);
                const defmap = al_at(sc, 1n);
                const typmap = al_at(sc, 2n);
                const adtset = al_at(sc, 3n);
                const imps = al_at(sc, 4n);
                return xalLetOk(
                  (vr0(xalModVerifyExports(exps, defmap, mname, new Map())))(),
                  (() => {
                    const tmeths = xalModTraitMethodsMap(body, new Map());
                    const vr = xalModAddTraitExports(mapKeys(vr0), tmeths, vr0);
                    const mrec = [vr, defmap, typmap, adtset, imps];
                    return xalModCollectLoop(tail(forms), topSymTmap, mapPut(modmap, mname, mrec), cons(mname, modOrder), topdefs, toptypes, topadt);
                  })()
                );
              })()
            );
          }
        }
      } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local"))) {
        if ((!(al_truthy(xalProperListP(f)) && (xalProperListLen(f) >= 2n)))) {
          return xalModCollectLoop(tail(forms), topSymTmap, modmap, modOrder, topdefs, toptypes, topadt);
        } else if ((al_truthy(xalModWhereDefP(f)) || al_truthy(xalModConstrainedDefP(f)))) {
          return xalLetOk(
            (nr(xalModCheckNoSlashSym(head(head(tail(f))), hn)))(),
            xalModCollectLoop(tail(forms), topSymTmap, modmap, modOrder, mapPut(topdefs, nr, true), toptypes, topadt)
          );
        } else {
          return xalLetOk(
            hr(xalParseDefunHeaderChecked(head(tail(f))))(nr(xalModCheckNoSlashSym(al_at(hr, 0n), hn))),
            xalModCollectLoop(tail(forms), topSymTmap, modmap, modOrder, mapPut(topdefs, nr, true), toptypes, topadt)
          );
        }
      } else if (al_equal(hn, "defvar")) {
        if ((!(al_truthy(xalProperListP(f)) && (xalProperListLen(f) >= 2n)))) {
          return xalModCollectLoop(tail(forms), topSymTmap, modmap, modOrder, topdefs, toptypes, topadt);
        } else {
          return xalLetOk(
            (nr(xalModCheckNoSlashSym(head(tail(f)), hn)))(),
            xalModCollectLoop(tail(forms), topSymTmap, modmap, modOrder, mapPut(topdefs, nr, true), toptypes, topadt)
          );
        }
      } else if (al_equal(hn, "type")) {
        if ((!(al_truthy(xalProperListP(f)) && (xalProperListLen(f) === 3n)))) {
          return cons(null, "Type error: malformed type alias");
        } else {
          return xalLetOk(
            hr(xalParseTypeAliasHeaderChecked(head(tail(f))))(aname(xalModCheckNoSlashSym(al_at(hr, 0n), "type alias"))),
            xalModCollectLoop(tail(forms), topSymTmap, modmap, modOrder, topdefs, mapPut(toptypes, aname, xalTmapEntryFromParams(al_at(hr, 1n))), topadt)
          );
        }
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        if ((!(al_truthy(xalProperListP(f)) && pairp(tail(f))))) {
          return xalModCollectLoop(tail(forms), topSymTmap, modmap, modOrder, topdefs, toptypes, topadt);
        } else {
          const hdr = xalParseTypeHeader(head(tail(f)));
          if ((hdr === null)) {
            return xalModCollectLoop(tail(forms), topSymTmap, modmap, modOrder, topdefs, toptypes, topadt);
          } else {
            return xalLetOk(
              (sr(xalModCheckNoSlashSym(al_at(hdr, 0n), "struct")))(),
              xalModCollectLoop(tail(forms), topSymTmap, modmap, modOrder, topdefs, mapPut(toptypes, sr, xalTmapEntryFromParams(al_at(hdr, 1n))), topadt)
            );
          }
        }
      } else if (al_equal(hn, "data")) {
        if ((!(al_truthy(xalProperListP(f)) && pairp(tail(f))))) {
          return xalModCollectLoop(tail(forms), topSymTmap, modmap, modOrder, topdefs, toptypes, topadt);
        } else {
          const hdr = xalParseTypeHeader(head(tail(f)));
          if ((hdr === null)) {
            return xalModCollectLoop(tail(forms), topSymTmap, modmap, modOrder, topdefs, toptypes, topadt);
          } else {
            return xalLetOk(
              (tr(xalModCheckNoSlashSym(al_at(hdr, 0n), "data")))(vr(xalModAddDataVars(tr, tail(tail(f)), topdefs, topadt, ""))),
              xalModCollectLoop(tail(forms), topSymTmap, modmap, modOrder, head(vr), mapPut(toptypes, tr, xalTmapEntryFromParams(al_at(hdr, 1n))), tail(vr))
            );
          }
        }
      } else {
        return xalModCollectLoop(tail(forms), topSymTmap, modmap, modOrder, topdefs, toptypes, topadt);
      }
    } else {
      return xalModCollectLoop(tail(forms), topSymTmap, modmap, modOrder, topdefs, toptypes, topadt);
    }
  }
}

/** Formats a circular module import path (`a -> b -> a`) from the DFS active stack for error reporting. */
export function xalModFmtCycleLoop(active: unknown, target: unknown, acc: unknown): unknown {
  if ((active === null)) {
    return xalJoin(cons(target, acc), " -> ");
  } else {
    const m = head(active);
    if (al_equal(m, target)) {
      return xalJoin(cons(m, acc), " -> ");
    } else {
      return xalModFmtCycleLoop(tail(active), target, cons(m, acc));
    }
  }
}

/** Pushes known imported module names onto the cycle-detection DFS stack. */
export function xalModPushCycleDeps(imps: unknown, modmap: unknown, stk: unknown): unknown {
  if ((imps === null)) {
    return stk;
  } else {
    const imp = head(imps);
    if (modmap.has(imp)) {
      return xalModPushCycleDeps(tail(imps), modmap, cons(cons(sym("visit"), imp), stk));
    } else {
      return xalModPushCycleDeps(tail(imps), modmap, stk);
    }
  }
}

/** Tail-recursive 3-color DFS over module imports that fails closed on circular module dependencies. */
export function xalModCycleDfsLoop(stk: unknown, visiting: unknown, active: unknown, visited: unknown, modmap: unknown): unknown {
  if ((stk === null)) {
    return cons(true, null);
  } else {
    const fr = head(stk);
    const rem = tail(stk);
    const tag = head(fr);
    const mname = tail(fr);
    if (al_eq(tag, sym("finish"))) {
      return xalModCycleDfsLoop(rem, mapDel(visiting, mname), tail(active), mapPut(visited, mname, true), modmap);
    } else if (visited.has(mname)) {
      return xalModCycleDfsLoop(rem, visiting, active, visited, modmap);
    } else if (visiting.has(mname)) {
      return cons(
        null,
        ("Module error: circular import detected: " + xalModFmtCycleLoop(active, mname, [mname]))
      );
    } else {
      const imps = al_at((modmap.get(mname) ?? null), 4n);
      const st1 = cons(cons(sym("finish"), mname), rem);
      const st2 = xalModPushCycleDeps(reverse(imps), modmap, st1);
      return xalModCycleDfsLoop(st2, mapPut(visiting, mname, true), cons(mname, active), visited, modmap);
    }
  }
}

/** Builds the initial DFS worklist of `(visit . mod-name)` frames in module declaration order. */
export function xalModInitCycleStk(modOrder: unknown, acc: unknown): unknown {
  if ((modOrder === null)) {
    return reverse(acc);
  } else {
    return xalModInitCycleStk(tail(modOrder), cons(cons(sym("visit"), head(modOrder)), acc));
  }
}

/** Checks the entire module dependency graph for circular imports before flattening. */
export function xalModCheckCycles(modOrder: unknown, modmap: unknown): unknown {
  return xalModCycleDfsLoop(xalModInitCycleStk(modOrder, null), new Map(), null, new Map(), modmap);
}

/** Validates every symbol in an `(import mod :only (...))` list against the target module's export map. */
export function xalModParseOnlyList(syms: unknown, tname: unknown, expmap: unknown, onlyset: unknown): unknown {
  if ((syms === null)) {
    return cons(true, onlyset);
  } else {
    return xalLetOk(
      (s(xalModCheckNoSlashSym(head(syms), (":only import of " + tname))))(),
      (
        (!expmap.has(s))
          ? cons(null, ("Module error: symbol " + s + " is not exported by module " + tname))
          : xalModParseOnlyList(tail(syms), tname, expmap, mapPut(onlyset, s, true))
      )
    );
  }
}

/** Parses `:as` alias and `:only` filter options on an `(import ...)` declaration, rejecting duplicates/unknowns. */
export function xalModParseImpOpts(opts: unknown, tname: unknown, expmap: unknown, alias: unknown, onlyset: unknown, hasonly: unknown): unknown {
  if ((opts === null)) {
    return cons(true, [alias, onlyset, hasonly]);
  } else {
    const kw = head(opts);
    if ((!symbolp(kw))) {
      return cons(null, ("Module error: invalid import option in import of " + tname));
    } else {
      const ks = stringDowncase(al_str(kw));
      if (al_equal(ks, ":as")) {
        if ((!(alias === null))) {
          return cons(null, ("Module error: duplicate :as option in import of " + tname));
        } else if (((!pairp(tail(opts))) ||
          (!symbolp(head(tail(opts)))) ||
          (head(tail(opts)) === null) ||
          al_eq(head(tail(opts)), true))) {
          return cons(null, ("Module error: invalid :as option in import of " + tname));
        } else {
          const al = stringDowncase(al_str(head(tail(opts))));
          if ((!al_truthy(xalModValidSegP(al)))) {
            return cons(null, ("Module error: invalid import alias " + al_str(head(tail(opts)))));
          } else {
            return xalModParseImpOpts(tail(tail(opts)), tname, expmap, al, onlyset, hasonly);
          }
        }
      } else if (al_equal(ks, ":only")) {
        if ((al_truthy(hasonly) || (!pairp(tail(opts))) || (!al_truthy(xalProperListP(head(tail(opts))))))) {
          return cons(null, ("Module error: invalid :only option in import of " + tname));
        } else {
          return xalLetOk(
            (xalModParseOnlyList(head(tail(opts)), tname, expmap, new Map()))(),
            xalModParseImpOpts(tail(tail(opts)), tname, expmap, alias, or, true)
          );
        }
      } else {
        return cons(null, ("Module error: unknown import option " + ks));
      }
    }
  }
}

/** Binds unqualified imported names in scope while rejecting conflicts with local defs or other imports. */
export function xalModBindUnqualKeys(keys: unknown, tname: unknown, curmod: unknown, localdefs: unknown, unqual: unknown): unknown {
  if ((keys === null)) {
    return cons(true, unqual);
  } else {
    const k = head(keys);
    if (((!(curmod === null)) && localdefs.has(k))) {
      return cons(
        null,
        ("Module error: ambiguous import of " + k + " conflicts with local definition in " + curmod)
      );
    } else {
      const prev = (unqual.get(k) ?? null);
      const nq = (tname + "/" + k);
      if (((!(prev === null)) && (!(al_equal(tail(prev), nq))))) {
        return cons(
          null,
          ("Module error: ambiguous unqualified import of " + k + " from " + head(prev) + " and " + tname)
        );
      } else {
        return xalModBindUnqualKeys(tail(keys), tname, curmod, localdefs, mapPut(unqual, k, cons(tname, nq)));
      }
    }
  }
}

/** Validates an `(import ...)` form (self-import, unknown module, alias clash) and updates unqualified/alias maps. */
export function xalModProcessImport(impform: unknown, curmod: unknown, localdefs: unknown, unqual: unknown, aliases: unknown, modmap: unknown): unknown {
  if (((!al_truthy(xalProperListP(impform))) ||
    (!pairp(tail(impform))) ||
    (!symbolp(head(tail(impform)))) ||
    (head(tail(impform)) === null) ||
    al_eq(head(tail(impform)), true))) {
    return cons(null, "Module error: invalid import declaration");
  } else {
    const tname = stringDowncase(al_str(head(tail(impform))));
    if ((!al_truthy(xalModValidNameP(tname)))) {
      return cons(null, ("Module error: invalid module name " + al_str(head(tail(impform)))));
    } else if (((!(curmod === null)) && al_equal(tname, curmod))) {
      return cons(null, ("Module error: module cannot import itself: " + curmod));
    } else if ((!modmap.has(tname))) {
      return cons(null, ("Module error: unknown module " + tname));
    } else {
      const mrec = (modmap.get(tname) ?? null);
      const expmap = al_at(mrec, 0n);
      return xalLetOk(
        (op(xalModParseImpOpts(tail(tail(impform)), tname, expmap, null, new Map(), null)))(),
        (() => {
          const alias = al_at(op, 0n);
          const onlyset = al_at(op, 1n);
          const hasonly = al_at(op, 2n);
          const allowed = (al_truthy(hasonly) ? onlyset : expmap);
          const qallowed = ((alias === null) ? expmap : allowed);
          const apfx = ((alias === null) ? tname : alias);
          const aprev = (aliases.get(apfx) ?? null);
          if (((!(aprev === null)) && (!(al_equal(al_at(aprev, 0n), tname))))) {
            return cons(null, ("Module error: duplicate import alias " + apfx));
          } else {
            const naliases = mapPut(aliases, apfx, [tname, qallowed, expmap]);
            if ((alias === null)) {
              return xalLetOk(
                (ur(xalModBindUnqualKeys(mapKeys(allowed), tname, curmod, localdefs, unqual)))(),
                cons(true, cons(ur, naliases))
              );
            } else {
              return cons(true, cons(unqual, naliases));
            }
          }
        })()
      );
    }
  }
}

/**
 * env = (vec curmod defmap typmap adtset unqual aliases modmap tpset toptypes)
 * Returns the generic arity of an exported type in a target module, or nil if absent or unexported.
 */
export function xalModTypeArityInMod(tmod: unknown, nm: unknown, modmap: unknown): unknown {
  if ((!modmap.has(tmod))) {
    return null;
  } else {
    const mrec = (modmap.get(tmod) ?? null);
    const expmap = al_at(mrec, 0n);
    const typmap = al_at(mrec, 2n);
    if ((expmap.has(nm) && typmap.has(nm))) {
      return (typmap.get(nm) ?? null);
    } else {
      return null;
    }
  }
}

/** Tests whether a name is an exported `struct` or `data` type of a given module. */
export function xalModIsExportedTypeP(tmod: unknown, nm: unknown, modmap: unknown): unknown {
  return al_bool((!(xalModTypeArityInMod(tmod, nm, modmap) === null)));
}

/** Tests whether a symbol name is recorded as a nullary ADT constructor in an `adtset` map. */
export function xalModIsNullaryAdtP(nm: unknown, adtset: unknown): unknown {
  return (
    al_bool((!(adtset === null))) &&
    (al_bool(adtset.has(nm)) && al_eq((adtset.get(nm) ?? null), sym("nullary")))
  );
}

/** Checks whether an unqualified match-pattern symbol resolves to a local or imported nullary ADT constructor. */
export function xalModIsAdtCtorP(nm: unknown, unqual: unknown, env: unknown): unknown {
  const curmod = al_at(env, 0n);
  const adtset = al_at(env, 3n);
  const modmap = al_at(env, 6n);
  if (((!(curmod === null)) && al_truthy(xalModIsNullaryAdtP(nm, adtset)))) {
    return true;
  } else if (((unqual === null) || (!unqual.has(nm)))) {
    return null;
  } else {
    const tmod = head((unqual.get(nm) ?? null));
    if ((!modmap.has(tmod))) {
      return null;
    } else {
      const mrec = (modmap.get(tmod) ?? null);
      return ((al_at(mrec, 0n)).has(nm) ? xalModIsNullaryAdtP(nm, al_at(mrec, 3n)) : null);
    }
  }
}

/** Rewrites a value or type symbol to its canonical `mod/name` form, enforcing export/import visibility rules. */
export function xalModRwSym(s: unknown, lex: unknown, istype: unknown, env: unknown): unknown {
  if (((!symbolp(s)) || (s === null) || al_eq(s, true))) {
    return cons(true, s);
  } else {
    const nm = stringDowncase(al_str(s));
    if ((al_equal(nm, "/") || al_equal(nm, "fx/") || al_equal(nm, "f64/"))) {
      return cons(true, s);
    } else if (((!(lex === null)) && lex.has(nm))) {
      return cons(true, s);
    } else {
      const curmod = al_at(env, 0n);
      const defmap = al_at(env, 1n);
      const typmap = al_at(env, 2n);
      const unqual = al_at(env, 4n);
      const aliases = al_at(env, 5n);
      const modmap = al_at(env, 6n);
      const sl = xalLastSlashLoop(nm, 0n, -1n);
      if ((sl >= 0n)) {
        const pfx = al_sub(nm, 0n, sl);
        const mem = al_sub(nm, al_wrap((sl + 1n)), al_len(nm));
        if (((al_len(pfx) === 0n) || (al_len(mem) === 0n))) {
          return cons(null, ("Module error: invalid qualified symbol " + nm));
        } else if ((!aliases.has(pfx))) {
          if ((!modmap.has(pfx))) {
            return cons(null, ("Module error: undefined alias " + pfx + " in " + nm));
          } else {
            const expmap = al_at((modmap.get(pfx) ?? null), 0n);
            if ((!expmap.has(mem))) {
              return cons(null, ("Module error: symbol " + mem + " is not exported by module " + pfx));
            } else {
              return cons(null, ("Module error: module " + pfx + " is not imported for " + nm));
            }
          }
        } else {
          const arec = (aliases.get(pfx) ?? null);
          const tm = al_at(arec, 0n);
          const impAllowed = al_at(arec, 1n);
          const expAllowed = al_at(arec, 2n);
          if ((!expAllowed.has(mem))) {
            return cons(null, ("Module error: symbol " + mem + " is not exported by module " + tm));
          } else if ((!impAllowed.has(mem))) {
            return cons(null, ("Module error: symbol " + mem + " is not imported from module " + tm));
          } else {
            return cons(true, stringToSymbol((tm + "/" + mem)));
          }
        }
      } else if (al_truthy(istype)) {
        if (((!(curmod === null)) && (!(typmap === null)) && typmap.has(nm))) {
          return cons(true, stringToSymbol((curmod + "/" + nm)));
        } else if (((!(unqual === null)) && unqual.has(nm))) {
          const uhit = (unqual.get(nm) ?? null);
          if (al_truthy(xalModIsExportedTypeP(head(uhit), nm, modmap))) {
            return cons(true, stringToSymbol(tail(uhit)));
          } else {
            return cons(true, s);
          }
        } else {
          return cons(true, s);
        }
      } else if (((!(curmod === null)) && (!(defmap === null)) && defmap.has(nm))) {
        return cons(true, stringToSymbol((curmod + "/" + nm)));
      } else if (((!(unqual === null)) && unqual.has(nm))) {
        return cons(true, stringToSymbol(tail((unqual.get(nm) ?? null))));
      } else {
        return cons(true, s);
      }
    }
  }
}

/** Adds unqualified imported exported types and their generic arities to the active type-arity map. */
export function xalModCollectTypsUnqual(ks: unknown, unqual: unknown, modmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const tmod = head((unqual.get(k) ?? null));
    const ar = xalModTypeArityInMod(tmod, k, modmap);
    return xalModCollectTypsUnqual(tail(ks), unqual, modmap, ((ar === null) ? acc : mapPut(acc, k, ar)));
  }
}

/** Combines top-level types, current-module types, and unqualified imported types into a unified type-arity map. */
export function xalModAllTypesEnv(env: unknown): unknown {
  const typmap = al_at(env, 2n);
  const unqual = al_at(env, 4n);
  const modmap = al_at(env, 6n);
  const toptypes = al_at(env, 8n);
  const base0 = ((toptypes === null) ? new Map() : toptypes);
  const base1 = ((typmap === null) ? base0 : xalModMergeMaps(base0, mapKeys(typmap), typmap));
  return xalModCollectTypsUnqual(((unqual === null) ? null : mapKeys(unqual)), unqual, modmap, base1);
}

/** Converts a string-keyed type-arity map into a symbol-keyed map for `xal-defstruct-raw-fields-with`. */
export function xalModToSymTmap(keys: unknown, m: unknown, acc: unknown): unknown {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    return xalModToSymTmap(tail(keys), m, mapPut(acc, stringToSymbol(k), (m.get(k) ?? null)));
  }
}

/** Resolves the generic arity of a local, unqualified-imported, top-level, or alias-qualified type symbol. */
export function xalModTypeAritySym(t0: unknown, env: unknown): unknown {
  if (((!symbolp(t0)) || (t0 === null) || al_eq(t0, true))) {
    return null;
  } else {
    const nm = stringDowncase(al_str(t0));
    const sl = xalLastSlashLoop(nm, 0n, -1n);
    const modmap = al_at(env, 6n);
    if ((sl >= 0n)) {
      const pfx = al_sub(nm, 0n, sl);
      const mem = al_sub(nm, al_wrap((sl + 1n)), al_len(nm));
      const aliases = al_at(env, 5n);
      if (((al_len(pfx) > 0n) && (al_len(mem) > 0n) && (!(aliases === null)) && aliases.has(pfx))) {
        const arec = (aliases.get(pfx) ?? null);
        const tm = al_at(arec, 0n);
        if ((al_at(arec, 1n)).has(mem)) {
          return xalModTypeArityInMod(tm, mem, modmap);
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else {
      const tpset = al_at(env, 7n);
      const typmap = al_at(env, 2n);
      const unqual = al_at(env, 4n);
      const toptypes = al_at(env, 8n);
      if (((!(tpset === null)) && tpset.has(nm))) {
        return 0n;
      } else if (((!(typmap === null)) && typmap.has(nm))) {
        return (typmap.get(nm) ?? null);
      } else if (((!(unqual === null)) && unqual.has(nm))) {
        return xalModTypeArityInMod(head((unqual.get(nm) ?? null)), nm, modmap);
      } else if (((!(toptypes === null)) && toptypes.has(nm))) {
        return (toptypes.get(nm) ?? null);
      } else {
        return null;
      }
    }
  }
}

/** Validates a list of type arguments against the module flattener's visibility environment. */
export function xalModTypeExprListP(xs: unknown, env: unknown, allowBang: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && al_truthy(xalModTypeExprPWith(head(xs), env, allowBang, true)))) {
    return xalModTypeExprListP(tail(xs), env, allowBang);
  } else {
    return null;
  }
}

/** Validates union `(or T1 T2 ...)` members in module-flattening visibility: forbids `!unique` and all-nil unions. */
export function xalModOrMemberListP(xs: unknown, env: unknown, hasNonNil: unknown): unknown {
  if ((xs === null)) {
    return hasNonNil;
  } else if ((!pairp(xs))) {
    return null;
  } else if ((head(xs) === null)) {
    return xalModOrMemberListP(tail(xs), env, hasNonNil);
  } else if (al_truthy(xalModTypeExprPWith(head(xs), env, null, true))) {
    return xalModOrMemberListP(tail(xs), env, true);
  } else {
    return null;
  }
}

/** Validates positional type and effect arguments in module-flattening visibility against a declaration's param-kind list. */
// local
function xalModCheckTypeAppArgsP(args: unknown, kinds: unknown, env: unknown): unknown {
  if (((args === null) && (kinds === null))) {
    return true;
  } else if (((args === null) || (kinds === null) || (!pairp(args)) || (!pairp(kinds)))) {
    return null;
  } else if (al_eq(head(kinds), sym("eff"))) {
    if (al_truthy(xalFnEffSpecShapeP(head(args)))) {
      return xalModCheckTypeAppArgsP(tail(args), tail(kinds), env);
    } else {
      return null;
    }
  } else if (al_truthy(xalModTypeExprPWith(head(args), env, null, true))) {
    return xalModCheckTypeAppArgsP(tail(args), tail(kinds), env);
  } else {
    return null;
  }
}

/** Recognizes built-in and module-visible user type expressions while enforcing `!` and type-arg placement rules. */
export function xalModTypeExprPWith(expr: unknown, env: unknown, allowBang: unknown, inArg: unknown): unknown {
  if ((expr === null)) {
    return al_bool((inArg === null));
  } else if (symbolp(expr)) {
    if ((al_eq(expr, true) || al_eq(expr, sym("_")))) {
      return al_bool((inArg === null));
    } else if (al_truthy(xalSymBangP(expr))) {
      return (al_truthy(allowBang) ? xalKnownTypeSymP(expr) : null);
    } else {
      const ar = xalModTypeAritySym(expr, env);
      return al_or(xalKnownTypeSymP(expr), () => xalTmapEntryIsZeroP(ar));
    }
  } else if ((pairp(expr) &&
    al_truthy(xalProperListP(expr)) &&
    symbolp(head(expr)) &&
    (!(head(expr) === null)) &&
    (!(al_truthy(xalnTagP(expr, true)))))) {
    const hd = head(expr);
    const args = tail(expr);
    const hasBang = xalSymBangP(hd);
    const s = xalUnbangTypeStr(hd);
    const n = xalProperListLen(args);
    if (al_truthy(hasBang)) {
      return (
        al_truthy(allowBang)
          ? (al_equal(s, "vec") ? ((n === 1n) ? xalModTypeExprPWith(head(args), env, null, true) : ((n === 2n) ? (
            al_truthy(xalModTypeExprPWith(head(args), env, null, true))
              ? xalT21cLenSlotKP(head(tail(args)))
              : null
          ) : null)) : (al_truthy(xalPackedVecBaseP(s)) ? ((n === 1n) ? xalT21cLenSlotKP(head(args)) : null) : (al_equal(s, "map") ? ((n === 2n) ? xalModTypeExprListP(args, env, null) : null) : null)))
          : null
      );
    } else if (al_equal(s, "vec")) {
      if ((n === 1n)) {
        return xalModTypeExprPWith(head(args), env, null, true);
      } else if ((n === 2n)) {
        return (
          al_truthy(xalModTypeExprPWith(head(args), env, null, true))
            ? xalT21cLenSlotKP(head(tail(args)))
            : null
        );
      } else {
        return null;
      }
    } else if (al_truthy(xalPackedVecBaseP(s))) {
      return ((n === 1n) ? xalT21cLenSlotKP(head(args)) : null);
    } else if ((al_equal(s, "list") ||
      al_equal(s, "pvec") ||
      al_equal(s, "?") ||
      al_equal(s, "future") ||
      al_equal(s, "pid"))) {
      return ((n === 1n) ? xalModTypeExprPWith(head(args), env, null, true) : null);
    } else if (al_equal(s, "or")) {
      return ((n >= 2n) ? xalModOrMemberListP(args, env, null) : null);
    } else if ((al_equal(s, "map") || al_equal(s, "pair"))) {
      return ((n === 2n) ? xalModTypeExprListP(args, env, null) : null);
    } else if (al_equal(s, "tuple")) {
      return ((n >= 1n) ? xalModTypeExprListP(args, env, null) : null);
    } else if (al_equal(s, "values")) {
      return ((inArg === null) ? ((n >= 1n) ? xalModTypeExprListP(args, env, null) : null) : null);
    } else if (al_equal(s, "struct")) {
      return (
        (n === 1n)
          ? (
            symbolp(head(args))
              ? (
                (!(head(args) === null))
                  ? (
                    (!(al_eq(head(args), true)))
                      ? (
                        (!al_truthy(xalKnownTypeSymP(head(args))))
                          ? xalTmapEntryIsZeroP(xalModTypeAritySym(head(args), env))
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
    } else if ((al_equal(s, "fn") || al_equal(s, "function"))) {
      return (
        ((n === 2n) || (n === 3n))
          ? (
            al_truthy(xalProperListP(head(args)))
              ? (
                al_truthy(xalModTypeExprListP(head(args), env, null))
                  ? (
                    al_truthy(xalModTypeExprPWith(head(tail(args)), env, null, true))
                      ? ((n === 2n) ? true : xalFnEffSpecShapeP(nth(2n, args)))
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
    } else {
      const ar = xalModTypeAritySym(hd, env);
      return (
        pairp(ar)
          ? ((n === xalProperListLen(ar)) ? xalModCheckTypeAppArgsP(args, ar, env) : null)
          : null
      );
    }
  } else {
    return null;
  }
}

/**
 * Tail-recursive type rewriter: returns (cons t new-type) or (cons nil err)
 * CPS helper initiating tail-recursive rewriting over a list of type-expression components.
 */
export function xalModRwTypeList(xs: unknown, tpset: unknown, env: unknown, kstk: unknown): unknown {
  if ((xs === null)) {
    return xalModRwTypeCont(cons(true, null), tpset, env, kstk);
  } else {
    return xalModRwTypeEval(head(xs), tpset, env, cons([null, tail(xs)], kstk));
  }
}

/** CPS evaluator rewriting type symbols in a type expression while leaving `!`-prefixed linear types intact. */
export function xalModRwTypeEval(texpr: unknown, tpset: unknown, env: unknown, kstk: unknown): unknown {
  if (symbolp(texpr)) {
    if (((texpr === null) || al_eq(texpr, true))) {
      return xalModRwTypeCont(cons(true, texpr), tpset, env, kstk);
    } else {
      const s = al_str(texpr);
      if ((((al_len(s) > 0n) && (al_at(s, 0n) === 33n)) ||
        al_equal(stringDowncase(s), "dyn") ||
        al_equal(s, "="))) {
        return xalModRwTypeCont(cons(true, texpr), tpset, env, kstk);
      } else {
        return xalModRwTypeCont(xalModRwSym(texpr, tpset, true, env), tpset, env, kstk);
      }
    }
  } else if (al_truthy(xalT21DynTypeP(texpr))) {
    return xalModRwTypeCont(xalT21RwDynType(texpr, tpset, env), tpset, env, kstk);
  } else if ((pairp(texpr) && al_truthy(xalProperListP(texpr)))) {
    return xalModRwTypeList(texpr, tpset, env, kstk);
  } else {
    return xalModRwTypeCont(cons(true, texpr), tpset, env, kstk);
  }
}

/** CPS continuation reconstructing rewritten compound type lists without recursion depth limits. */
export function xalModRwTypeCont(res: unknown, tpset: unknown, env: unknown, kstk: unknown): unknown {
  if ((head(res) === null)) {
    return res;
  } else if ((kstk === null)) {
    return res;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const ndone = cons(tail(res), al_at(fr, 0n));
    const todo = al_at(fr, 1n);
    if ((todo === null)) {
      return xalModRwTypeCont(cons(true, reverse(ndone)), tpset, env, rem);
    } else {
      return xalModRwTypeEval(head(todo), tpset, env, cons([ndone, tail(todo)], rem));
    }
  }
}

/** Rewrites all module-local and imported type names inside a type expression into qualified `mod/type` symbols. */
export function xalModRwType(texpr: unknown, tpset: unknown, env: unknown): unknown {
  const effTp = ((tpset === null) ? al_at(env, 7n) : tpset);
  return xalModRwTypeEval(texpr, effTp, env, null);
}

/** Tail-recursive match-pattern rewriter: returns (cons t (cons new-pat pvars)) or (cons nil err) */
export function xalModPatEval(pat: unknown, headp: unknown, env: unknown, pvars: unknown, kstk: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || stringp(pat))) {
    return xalModPatCont(cons(true, pat), pvars, env, kstk);
  } else if (symbolp(pat)) {
    const sn = stringDowncase(al_str(pat));
    if (al_equal(sn, "_")) {
      return xalModPatCont(cons(true, pat), pvars, env, kstk);
    } else if (al_truthy(headp)) {
      return xalModPatCont(xalModRwSym(pat, null, null, env), pvars, env, kstk);
    } else if (((xalLastSlashLoop(sn, 0n, -1n) >= 0n) || al_truthy(xalModIsAdtCtorP(sn, al_at(env, 4n), env)))) {
      return xalModPatCont(xalModRwSym(pat, null, null, env), pvars, env, kstk);
    } else {
      return xalModPatCont(cons(true, pat), mapPut(pvars, sn, true), env, kstk);
    }
  } else if (((!pairp(pat)) || (!al_truthy(xalProperListP(pat))))) {
    return xalModPatCont(cons(true, pat), pvars, env, kstk);
  } else {
    const hd = head(pat);
    if (((!symbolp(hd)) || (hd === null) || al_eq(hd, true))) {
      return xalModPatCont(cons(true, pat), pvars, env, kstk);
    } else {
      const hn = stringDowncase(al_str(hd));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xalModPatCont(cons(true, pat), pvars, env, kstk);
      } else {
        return xalLetOk(
          (hdr(
            (
              (al_equal(hn, "cons") || al_equal(hn, "vec") || al_equal(hn, "list") || al_equal(hn, "or"))
                ? cons(true, hd)
                : xalModRwSym(hd, null, null, env)
            )
          ))(),
          xalModPatList(tail(pat), env, pvars, cons([0n, hdr, null], kstk))
        );
      }
    }
  }
}

/** CPS helper rewriting sub-patterns of a compound `match` pattern while collecting bound pattern vars. */
export function xalModPatList(xs: unknown, env: unknown, pvars: unknown, kstk: unknown): unknown {
  if ((xs === null)) {
    return xalModPatCont(cons(true, null), pvars, env, kstk);
  } else {
    return xalModPatEval(head(xs), null, env, pvars, cons([1n, null, tail(xs)], kstk));
  }
}

/** CPS continuation reassembling rewritten `match` patterns and threading collected pattern variables. */
export function xalModPatCont(res: unknown, pvars: unknown, env: unknown, kstk: unknown): unknown {
  if ((head(res) === null)) {
    return res;
  } else if ((kstk === null)) {
    return cons(true, cons(tail(res), pvars));
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const tag = al_at(fr, 0n);
    if ((tag === 0n)) {
      return xalModPatCont(cons(true, cons(al_at(fr, 1n), tail(res))), pvars, env, rem);
    } else {
      const ndone = cons(tail(res), al_at(fr, 1n));
      const todo = al_at(fr, 2n);
      if ((todo === null)) {
        return xalModPatCont(cons(true, reverse(ndone)), pvars, env, rem);
      } else {
        return xalModPatEval(head(todo), null, env, pvars, cons([1n, ndone, tail(todo)], rem));
      }
    }
  }
}

/** Rewrites type annotations on typed `bind`/`mv-let` binders `(x T)` while preserving bare variable symbols. */
export function xalModRwMvBinders(bnds: unknown, tpset: unknown, env: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(bnds);
    if ((pairp(b) && al_truthy(xalProperListP(b)) && (xalProperListLen(b) === 2n) && symbolp(head(b)))) {
      return xalLetOk(
        (tr(xalModRwType(head(tail(b)), tpset, env)))(),
        xalModRwMvBinders(tail(bnds), tpset, env, cons([head(b), tr], acc))
      );
    } else {
      return xalModRwMvBinders(tail(bnds), tpset, env, cons(b, acc));
    }
  }
}

/** Rewrites any type annotation on a `let`/`let*` binding LHS `(x ty)` without qualifying the bound variable name. */
export function xalModRwBndPair(b: unknown, tpset: unknown, env: unknown): unknown {
  if ((!pairp(b))) {
    return cons(true, b);
  } else {
    const lhs = head(b);
    if ((pairp(lhs) && al_truthy(xalProperListP(lhs)) && pairp(tail(lhs)) && (tail(tail(lhs)) === null))) {
      return xalLetOk((tr(xalModRwType(head(tail(lhs)), tpset, env)))(), cons(true, [head(lhs), tr]));
    } else {
      return cons(true, lhs);
    }
  }
}

/** Extracts the lowercased bound variable name from a bare or typed `let` binding LHS. */
export function xalModBndVarName(lhs: unknown): unknown {
  const s = (pairp(lhs) ? head(lhs) : lhs);
  if ((symbolp(s) && (!(s === null)) && (!(al_eq(s, true))))) {
    return stringDowncase(al_str(s));
  } else {
    return null;
  }
}

/** Adds all variable names from a parallel `let` binding list into the lexical-shadowing map. */
export function xalModAddBndsLex(bnds: unknown, lex: unknown): unknown {
  if ((bnds === null)) {
    return lex;
  } else {
    const b = head(bnds);
    const vn = (pairp(b) ? xalModBndVarName(head(b)) : null);
    return xalModAddBndsLex(tail(bnds), ((vn === null) ? lex : mapPut(lex, vn, true)));
  }
}

/** Rewrites parameter type annotations and refinement predicates in a function or lambda parameter list. */
export function xalModRwParamsLoop(ps: unknown, lex: unknown, env: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return cons(true, cons(reverse(acc), lex));
  } else if ((!pairp(ps))) {
    return cons(null, "Module error: malformed parameter list");
  } else {
    const p = head(ps);
    if (symbolp(p)) {
      return xalModRwParamsLoop(tail(ps), lex, env, cons(p, acc));
    } else if ((pairp(p) && al_truthy(xalProperListP(p)) && (xalProperListLen(p) === 2n))) {
      return xalLetOk(
        (tr(xalModRwType(head(tail(p)), null, env)))(),
        xalModRwParamsLoop(tail(ps), lex, env, cons([head(p), tr], acc))
      );
    } else if ((pairp(p) && al_truthy(xalProperListP(p)) && (xalProperListLen(p) === 3n))) {
      return xalLetOk(
        (tr(xalModRwType(head(tail(p)), null, env)))(pr(xalModRwExprEval(nth(2n, p), lex, env, null))),
        xalModRwParamsLoop(tail(ps), lex, env, cons([head(p), tr, pr], acc))
      );
    } else {
      return xalModRwParamsLoop(tail(ps), lex, env, cons(p, acc));
    }
  }
}

/** Extends lexical scope with parameter names before rewriting their type annotations and refinement clauses. */
export function xalModRwParams(ps: unknown, lex: unknown, env: unknown): unknown {
  const nlex = (al_truthy(xalProperListP(ps)) ? xalModSymListToStrMap(ps, ((lex === null) ? new Map() : lex)) : ((lex === null) ? new Map() : lex));
  return xalModRwParamsLoop(ps, nlex, env, null);
}

/**
 * Tail-recursive expression rewriter: returns (cons t new-expr) or (cons nil err)
 * CPS helper rewriting a list of expressions under a shared lexical environment.
 */
export function xalModRwExprList(xs: unknown, lex: unknown, env: unknown, kstk: unknown): unknown {
  if ((xs === null)) {
    return xalModRwExprCont(cons(true, null), lex, env, kstk);
  } else {
    return xalModRwExprEval(head(xs), lex, env, cons([0n, null, tail(xs), lex], kstk));
  }
}

/** CPS helper rewriting each `cond` clause's test and body expressions in sequence. */
export function xalModRwCondStep(cls: unknown, ndone: unknown, lex: unknown, env: unknown, kstk: unknown): unknown {
  if ((cls === null)) {
    return xalModRwExprCont(cons(true, reverse(ndone)), lex, env, kstk);
  } else {
    const cl0 = head(cls);
    if ((pairp(cl0) && al_truthy(xalProperListP(cl0)))) {
      return xalModRwExprList(cl0, lex, env, cons([5n, ndone, tail(cls), lex], kstk));
    } else {
      return cons(null, "Module error: malformed cond clause");
    }
  }
}

/** CPS helper rewriting `case` clause bodies while leaving quoted datum key lists untouched. */
export function xalModRwCaseStep(cls: unknown, ndone: unknown, lex: unknown, env: unknown, kstk: unknown): unknown {
  if ((cls === null)) {
    return xalModRwExprCont(cons(true, reverse(ndone)), lex, env, kstk);
  } else {
    const cl0 = head(cls);
    if ((pairp(cl0) && al_truthy(xalProperListP(cl0)))) {
      return xalModRwExprList(tail(cl0), lex, env, cons([7n, ndone, tail(cls), head(cl0), lex], kstk));
    } else {
      return cons(null, "Module error: malformed case clause");
    }
  }
}

/** CPS helper rewriting `match` arm patterns, optional `:when` guards, and bodies under pattern-extended lexical scope. */
export function xalModRwMatchStep(cls: unknown, ndone: unknown, lex: unknown, env: unknown, kstk: unknown): unknown {
  if ((cls === null)) {
    return xalModRwExprCont(cons(true, reverse(ndone)), lex, env, kstk);
  } else {
    const cl0 = head(cls);
    const sr = xalSplitMatchClause(cl0);
    if ((al_at(sr, 0n) === null)) {
      return cons(null, "Module error: malformed match clause");
    } else {
      const pat = al_at(sr, 1n);
      const hasg = al_at(sr, 2n);
      const guard = al_at(sr, 3n);
      const body = al_at(sr, 4n);
      return xalLetOk(
        (pr(xalModPatEval(pat, null, env, ((lex === null) ? new Map() : lex), null)))(),
        (() => {
          const npat = head(pr);
          const clex = tail(pr);
          if (al_truthy(hasg)) {
            return xalModRwExprEval(guard, clex, env, cons([9n, ndone, tail(cls), npat, body, clex, lex], kstk));
          } else {
            return xalModRwExprList(body, clex, env, cons([8n, ndone, tail(cls), npat, null, null, lex], kstk));
          }
        })()
      );
    }
  }
}

/** CPS expression rewriter qualifying module/imported references while respecting lexical shadowing and special forms. */
export function xalModRwExprEval(expr: unknown, lex: unknown, env: unknown, kstk: unknown): unknown {
  if (vecp(expr)) {
    return xalModRwExprCont(cons(true, expr), lex, env, kstk);
  } else if ((!pairp(expr))) {
    if (symbolp(expr)) {
      return xalModRwExprCont(xalModRwSym(expr, lex, null, env), lex, env, kstk);
    } else {
      return xalModRwExprCont(cons(true, expr), lex, env, kstk);
    }
  } else if ((!al_truthy(xalProperListP(expr)))) {
    return xalModRwExprCont(cons(true, expr), lex, env, kstk);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if (((!symbolp(hd)) || (hd === null) || al_eq(hd, true))) {
      return xalModRwExprList(expr, lex, env, kstk);
    } else {
      const hn = stringDowncase(al_str(hd));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xalModRwExprCont(cons(true, expr), lex, env, kstk);
      } else if (al_equal(hn, "module")) {
        return cons(null, "Module error: module must be at top level");
      } else if ((al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*"))) {
        if (((!pairp(args)) || (!al_truthy(xalProperListP(head(args)))))) {
          return xalModRwExprCont(cons(true, expr), lex, env, kstk);
        } else {
          const bnds = head(args);
          const body = tail(args);
          if ((bnds === null)) {
            return xalModRwExprList(body, lex, env, cons([1n, [hd, null]], kstk));
          } else {
            const b0 = head(bnds);
            if ((!(pairp(b0) && al_truthy(xalProperListP(b0)) && (xalProperListLen(b0) === 2n)))) {
              return xalModRwExprCont(cons(true, expr), lex, env, kstk);
            } else {
              return xalLetOk(
                (lr(xalModRwBndPair(b0, null, env)))(),
                xalModRwExprEval(head(tail(b0)), lex, env, cons([2n, hd, null, tail(bnds), body, lr, lex, al_equal(hn, "let*"), lex], kstk))
              );
            }
          }
        }
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
        if (((!pairp(args)) || (!pairp(tail(args))) || (!al_truthy(xalProperListP(head(args)))))) {
          return xalModRwExprCont(cons(true, expr), lex, env, kstk);
        } else {
          return xalLetOk(
            (nbnds(xalModRwMvBinders(head(args), null, env, null)))(),
            (() => {
              const nlex = xalModSymListToStrMap(nbnds, ((lex === null) ? new Map() : lex));
              return xalModRwExprEval(head(tail(args)), lex, env, cons([3n, hd, nbnds, tail(tail(args)), nlex], kstk));
            })()
          );
        }
      } else if (al_equal(hn, "lambda")) {
        if ((!pairp(args))) {
          return xalModRwExprCont(cons(true, expr), lex, env, kstk);
        } else {
          return xalLetOk(
            (pr(xalModRwParams(head(args), lex, env)))(),
            (() => {
              const nparams = head(pr);
              const nlex = tail(pr);
              const rest = tail(args);
              if ((pairp(rest) &&
                al_truthy(xalArrowSymP(head(rest))) &&
                pairp(tail(rest)) &&
                pairp(tail(tail(rest))))) {
                return xalLetOk(
                  (rt(xalModRwType(head(tail(rest)), null, env)))(),
                  xalModRwExprList(tail(tail(rest)), nlex, env, cons([1n, [hd, nparams, head(rest), rt]], kstk))
                );
              } else {
                return xalModRwExprList(rest, nlex, env, cons([1n, [hd, nparams]], kstk));
              }
            })()
          );
        }
      } else if (al_equal(hn, "case")) {
        if ((!pairp(args))) {
          return xalModRwExprCont(cons(true, expr), lex, env, kstk);
        } else {
          return xalModRwExprEval(head(args), lex, env, cons([4n, hd, tail(args), lex], kstk));
        }
      } else if (al_equal(hn, "cond")) {
        return xalModRwCondStep(args, null, lex, env, cons([1n, [hd]], kstk));
      } else if (al_equal(hn, "match")) {
        if ((!pairp(args))) {
          return xalModRwExprCont(cons(true, expr), lex, env, kstk);
        } else {
          return xalModRwExprEval(head(args), lex, env, cons([6n, hd, tail(args), lex], kstk));
        }
      } else if ((al_equal(hn, "pack-dyn") && (xalProperListLen(args) === 2n))) {
        return xalLetOk(
          (sp(xalT21RwDynSpec(head(args), null, env)))(),
          xalModRwExprList(tail(args), lex, env, cons([1n, [hd, sp]], kstk))
        );
      } else if ((al_equal(hn, "if") ||
        al_equal(hn, "and") ||
        al_equal(hn, "or") ||
        al_equal(hn, "progn") ||
        al_equal(hn, "while") ||
        al_equal(hn, "with-arena") ||
        al_equal(hn, "values") ||
        al_equal(hn, "future") ||
        al_equal(hn, "->>"))) {
        return xalModRwExprList(args, lex, env, cons([1n, [hd]], kstk));
      } else if ((al_equal(hn, "setq") || al_equal(hn, "defvar"))) {
        if ((!pairp(args))) {
          return xalModRwExprCont(cons(true, expr), lex, env, kstk);
        } else {
          return xalLetOk(
            (vr(xalModRwSym(head(args), lex, null, env)))(),
            xalModRwExprList(tail(args), lex, env, cons([1n, [hd, vr]], kstk))
          );
        }
      } else {
        return xalLetOk(
          (hr(xalModRwSym(hd, lex, null, env)))(),
          xalModRwExprList(args, lex, env, cons([1n, [hr]], kstk))
        );
      }
    }
  }
}

/** CPS continuation machine reassembling rewritten expressions across list, `let`/`let*`, `bind`, `case`, `cond`, and `match` frames. */
export function xalModRwExprCont(res: unknown, lex: unknown, env: unknown, kstk: unknown): unknown {
  if ((head(res) === null)) {
    return res;
  } else if ((kstk === null)) {
    return res;
  } else {
    const val = tail(res);
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = al_at(fr, 0n);
    switch (kind) {
      case 0n:
      {
        const ndone = cons(val, al_at(fr, 1n));
        const todo = al_at(fr, 2n);
        const clex = al_at(fr, 3n);
        if ((todo === null)) {
          return xalModRwExprCont(cons(true, reverse(ndone)), lex, env, rem);
        } else {
          return xalModRwExprEval(head(todo), clex, env, cons([0n, ndone, tail(todo), clex], rem));
        }
      }
      case 1n:
      {
        return xalModRwExprCont(cons(true, xalAppendFast(al_at(fr, 1n), val)), lex, env, rem);
      }
      case 2n:
      {
        const hd = al_at(fr, 1n);
        const ndone = cons([al_at(fr, 5n), val], al_at(fr, 2n));
        const btodo = al_at(fr, 3n);
        const body = al_at(fr, 4n);
        const curlex = al_at(fr, 6n);
        const isstar = al_at(fr, 7n);
        const baselex = al_at(fr, 8n);
        const vn = xalModBndVarName(al_at(fr, 5n));
        const nextlex = (
          (al_truthy(isstar) && (!(vn === null)))
            ? mapPut(((curlex === null) ? new Map() : curlex), vn, true)
            : curlex
        );
        if ((btodo === null)) {
          const rbnds = reverse(ndone);
          const flex = (
            al_truthy(isstar)
              ? nextlex
              : xalModAddBndsLex(rbnds, ((baselex === null) ? new Map() : baselex))
          );
          return xalModRwExprList(body, flex, env, cons([1n, [hd, rbnds]], rem));
        } else {
          const bn = head(btodo);
          if ((!(pairp(bn) && al_truthy(xalProperListP(bn)) && (xalProperListLen(bn) === 2n)))) {
            return cons(null, "Module error: malformed let/let* binding");
          } else {
            return xalLetOk(
              (lr(xalModRwBndPair(bn, null, env)))(),
              xalModRwExprEval(head(tail(bn)), nextlex, env, cons([2n, hd, ndone, tail(btodo), body, lr, nextlex, isstar, baselex], rem))
            );
          }
        }
      }
      case 3n:
      {
        return xalModRwExprList(al_at(fr, 3n), al_at(fr, 4n), env, cons([1n, [al_at(fr, 1n), al_at(fr, 2n), val]], rem));
      }
      case 4n:
      {
        return xalModRwCaseStep(al_at(fr, 2n), null, al_at(fr, 3n), env, cons([1n, [al_at(fr, 1n), val]], rem));
      }
      case 5n:
      {
        return xalModRwCondStep(al_at(fr, 2n), cons(val, al_at(fr, 1n)), al_at(fr, 3n), env, rem);
      }
      case 6n:
      {
        return xalModRwMatchStep(al_at(fr, 2n), null, al_at(fr, 3n), env, cons([1n, [al_at(fr, 1n), val]], rem));
      }
      case 7n:
      {
        const ncl = cons(al_at(fr, 3n), val);
        return xalModRwCaseStep(al_at(fr, 2n), cons(ncl, al_at(fr, 1n)), al_at(fr, 4n), env, rem);
      }
      case 8n:
      {
        const npat = al_at(fr, 3n);
        const hasg = al_at(fr, 4n);
        const gval = al_at(fr, 5n);
        const ncl = (al_truthy(hasg) ? cons(npat, cons(sym(":when"), cons(gval, val))) : cons(npat, val));
        return xalModRwMatchStep(al_at(fr, 2n), cons(ncl, al_at(fr, 1n)), al_at(fr, 6n), env, rem);
      }
      case 9n:
      {
        return xalModRwExprList(al_at(fr, 4n), al_at(fr, 5n), env, cons([8n, al_at(fr, 1n), al_at(fr, 2n), al_at(fr, 3n), true, val, al_at(fr, 6n)], rem));
      }
      default:
      {
        return xalModRwExprCont(cons(true, vec(...val)), lex, env, rem);
      }
    }
  }
}

/** Entry point rewriting all module-qualified and imported references inside a single expression. */
export function xalModRwExpr(expr: unknown, lex: unknown, env: unknown): unknown {
  return xalModRwExprEval(expr, lex, env, null);
}

/** Rewrites a list of top-level or contract expressions sequentially under a lexical environment. */
export function xalModRwExprsLoop(xs: unknown, lex: unknown, env: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else {
    return xalLetOk(
      (er(xalModRwExpr(head(xs), lex, env)))(),
      xalModRwExprsLoop(tail(xs), lex, env, cons(er, acc))
    );
  }
}

/** Decides whether a 2-element module return spec `(t0 p0)` is a return refinement `(ty pred)` vs a compound type. */
export function xalModRetIsRefinementP(rawret: unknown, env: unknown): unknown {
  const t0 = head(rawret);
  const p0 = head(tail(rawret));
  const tpset = al_at(env, 7n);
  const resIsTp = (al_bool((!(tpset === null))) && al_bool(tpset.has("result")));
  if ((al_eq(p0, sym("result")) &&
    (!al_truthy(resIsTp)) &&
    (!(al_truthy(xalModTypeExprPWith(p0, env, null, true)))))) {
    return true;
  } else if ((!pairp(p0))) {
    return null;
  } else if (symbolp(t0)) {
    const ts = stringDowncase(al_str(t0));
    const mres = ((!al_truthy(resIsTp)) ? xalRetMentionsResultP(p0) : null);
    if ((al_equal(ts, "values") ||
      al_equal(ts, "fn") ||
      al_equal(ts, "function") ||
      al_equal(ts, "struct") ||
      al_equal(ts, "?") ||
      al_equal(ts, "tuple") ||
      al_equal(ts, "or"))) {
      return null;
    } else if ((al_equal(ts, "list") ||
      al_equal(ts, "vec") ||
      al_equal(ts, "pvec") ||
      al_equal(ts, "!vec") ||
      al_equal(ts, "map") ||
      al_equal(ts, "!map") ||
      al_equal(ts, "pair") ||
      al_equal(ts, "future") ||
      al_equal(ts, "pid"))) {
      if (((!al_truthy(mres)) &&
        symbolp(head(p0)) &&
        al_equal(stringDowncase(al_str(head(p0))), "or") &&
        al_truthy(xalModTypeExprPWith(p0, env, null, true)))) {
        return null;
      } else {
        return (al_truthy(mres) ? mres : xalRetPredHeadP(p0));
      }
    } else {
      const ent = xalModTypeAritySym(t0, env);
      const ar = xalTmapEntryArity(ent);
      if ((ar > 0n)) {
        if (((ar === 1n) &&
          (!al_truthy(mres)) &&
          pairp(ent) &&
          al_truthy((
            al_eq(head(ent), sym("eff"))
              ? xalFnEffSpecShapeP(p0)
              : xalModTypeExprPWith(p0, env, null, true)
          )))) {
          return null;
        } else if (al_truthy(mres)) {
          return true;
        } else {
          return null;
        }
      } else {
        return true;
      }
    }
  } else {
    return true;
  }
}

/** Rewrites a function's return type and optional `(ty pred)` refinement predicate (with `result` in lexical scope). */
export function xalModRwRetSig(rawret: unknown, lex: unknown, env: unknown): unknown {
  if ((pairp(rawret) &&
    al_truthy(xalProperListP(rawret)) &&
    (xalProperListLen(rawret) === 2n) &&
    al_truthy(xalModRetIsRefinementP(rawret, env)))) {
    const t0 = head(rawret);
    const p0 = head(tail(rawret));
    return xalLetOk(
      (tr(xalModRwType(t0, null, env)))(),
      (() => {
        const elex = mapPut(((lex === null) ? new Map() : lex), "result", true);
        return xalLetOk((pr(xalModRwExpr(p0, elex, env)))(), cons(true, [tr, pr]));
      })()
    );
  } else {
    return xalModRwType(rawret, null, env);
  }
}

/** Splits the tail of a `def`/`defun` after parameters into optional `-> ret`, optional `!cap`, and body forms. */
export function xalModSplitDefunSig(rest: unknown): unknown {
  const hasret = (
    pairp(rest)
      ? (al_truthy(xalArrowSymP(head(rest))) ? (pairp(tail(rest)) && pairp(tail(tail(rest)))) : null)
      : null
  );
  const rawret = (al_truthy(hasret) ? head(tail(rest)) : null);
  const afterret = (al_truthy(hasret) ? tail(tail(rest)) : rest);
  const hascap = (pairp(afterret) ? (pairp(tail(afterret)) ? xalCapFormP(head(afterret)) : null) : null);
  const rawcap = (al_truthy(hascap) ? head(afterret) : null);
  const bforms = (al_truthy(hascap) ? tail(afterret) : afterret);
  return [hasret, rawret, hascap, rawcap, bforms];
}

/** Rewrites leading `requires`/`ensures`/`decreases` clauses (adding `result` for `ensures`) followed by body expressions. */
export function xalModRwContractsBody(xs: unknown, lex: unknown, env: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else {
    const f = head(xs);
    if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "ensures")) {
        const elex = mapPut(((lex === null) ? new Map() : lex), "result", true);
        return xalLetOk(
          (er(xalModRwExprsLoop(tail(f), elex, env, null)))(),
          xalModRwContractsBody(tail(xs), lex, env, cons(cons(head(f), er), acc))
        );
      } else if ((al_equal(hn, "requires") || al_equal(hn, "decreases"))) {
        return xalLetOk(
          (er(xalModRwExprsLoop(tail(f), lex, env, null)))(),
          xalModRwContractsBody(tail(xs), lex, env, cons(cons(head(f), er), acc))
        );
      } else {
        return xalLetOk((er(xalModRwExprsLoop(xs, lex, env, null)))(), cons(true, xalAppendFast(reverse(acc), er)));
      }
    } else {
      return xalLetOk((er(xalModRwExprsLoop(xs, lex, env, null)))(), cons(true, xalAppendFast(reverse(acc), er)));
    }
  }
}

/** Rewrites field type annotations inside a `struct` or `data` variant definition under its generic type parameters. */
export function xalModRwStructFields(fields: unknown, tpset: unknown, env: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return cons(true, reverse(acc));
  } else {
    const sp = head(fields);
    if ((pairp(sp) && pairp(tail(sp)))) {
      return xalLetOk(
        (tr(xalModRwType(head(tail(sp)), tpset, env)))(),
        xalModRwStructFields(tail(fields), tpset, env, cons([head(sp), tr], acc))
      );
    } else {
      return xalModRwStructFields(tail(fields), tpset, env, cons(sp, acc));
    }
  }
}

/** Qualifies every variant constructor name of a module `data` declaration and rewrites its field types. */
export function xalModRwDataVars(vars: unknown, curmod: unknown, tpset: unknown, env: unknown, acc: unknown): unknown {
  if ((vars === null)) {
    return cons(true, reverse(acc));
  } else {
    const v = head(vars);
    if (symbolp(v)) {
      const nv = ((curmod === null) ? v : stringToSymbol((curmod + "/" + stringDowncase(al_str(v)))));
      return xalModRwDataVars(tail(vars), curmod, tpset, env, cons(nv, acc));
    } else if (pairp(v)) {
      const vn = stringDowncase(al_str(head(v)));
      const nv = ((curmod === null) ? head(v) : stringToSymbol((curmod + "/" + vn)));
      return xalLetOk(
        (fr(xalModRwStructFields(tail(v), tpset, env, null)))(),
        xalModRwDataVars(tail(vars), curmod, tpset, env, cons(cons(nv, fr), acc))
      );
    } else {
      return xalModRwDataVars(tail(vars), curmod, tpset, env, cons(v, acc));
    }
  }
}

/** Qualifies a `struct` or `data` header type name with `curmod/` while preserving generic type parameters. */
export function xalModRwTopHdr(hdr: unknown, curmod: unknown): unknown {
  if ((curmod === null)) {
    return hdr;
  } else if (symbolp(hdr)) {
    return stringToSymbol((curmod + "/" + stringDowncase(al_str(hdr))));
  } else {
    return cons(stringToSymbol((curmod + "/" + stringDowncase(al_str(head(hdr))))), tail(hdr));
  }
}

/** Qualifies a module `def`/`defun` name (preserving explicit type parameters) and rewrites its parameters, return signature, contracts, and body. */
export function xalModRwDefForm(f: unknown, env: unknown): unknown {
  if (((!al_truthy(xalProperListP(f))) || (xalProperListLen(f) < 4n))) {
    return cons(true, f);
  } else {
    return xalLetOk(
      hr(xalParseDefunHeaderChecked(head(tail(f))))(),
      (() => {
        const curmod = al_at(env, 0n);
        const fnm = al_at(hr, 0n);
        const tparams = al_at(hr, 1n);
        const nfnm = ((curmod === null) ? fnm : stringToSymbol((curmod + "/" + stringDowncase(al_str(fnm)))));
        const nhdr = (symbolp(head(tail(f))) ? nfnm : cons(nfnm, tail(head(tail(f)))));
        const tpset = ((tparams === null) ? null : xalModStrListToMap(tparams, new Map()));
        const env2 = (
          (tpset === null)
            ? env
            : [
              al_at(env, 0n),
              al_at(env, 1n),
              al_at(env, 2n),
              al_at(env, 3n),
              al_at(env, 4n),
              al_at(env, 5n),
              al_at(env, 6n),
              tpset,
              al_at(env, 8n)
            ]
        );
        return xalLetOk(
          (pr(xalModRwParams(nth(2n, f), null, env2)))(),
          (() => {
            const nparams = head(pr);
            const lex0 = tail(pr);
            const sig = xalModSplitDefunSig(tail(tail(tail(f))));
            const hasret = al_at(sig, 0n);
            return xalLetOk(
              (rr((al_truthy(hasret) ? xalModRwRetSig(al_at(sig, 1n), lex0, env2) : cons(true, null))))(),
              (() => {
                const hascap = al_at(sig, 2n);
                const rawcap = al_at(sig, 3n);
                return xalLetOk(
                  (br(xalModRwContractsBody(al_at(sig, 4n), lex0, env2, null)))(),
                  (() => {
                    const withcap = (al_truthy(hascap) ? cons(rawcap, br) : br);
                    const nrest = (al_truthy(hasret) ? cons(sym("->"), cons(rr, withcap)) : withcap);
                    return cons(true, cons(head(f), cons(nhdr, cons(nparams, nrest))));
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

/** Qualifies a module `law`/`bidi-law`/`verify-theorem` name and rewrites its LHS/RHS under its quantified vars. */
export function xalModRwLawForm(f: unknown, env: unknown): unknown {
  if ((!al_truthy(xalLawFormValidP(f)))) {
    return xalMalformedLaw(f);
  } else {
    const curmod = al_at(env, 0n);
    const lnm = head(tail(f));
    const nlnm = ((curmod === null) ? lnm : stringToSymbol((curmod + "/" + stringDowncase(al_str(lnm)))));
    const vars = nth(2n, f);
    const lex = xalModSymListToStrMap(vars, new Map());
    return xalLetOk(
      (lr(xalModRwExpr(nth(3n, f), lex, env)))(rr(xalModRwExpr(nth(4n, f), lex, env))),
      cons(true, [head(f), nlnm, vars, lr, rr])
    );
  }
}

/** Qualifies a module-scoped trait or trait-method name with `curmod/`, leaving a top-level name untouched. */
export function xalModQualName(nm: unknown, curmod: unknown): unknown {
  if ((curmod === null)) {
    return nm;
  } else {
    return stringToSymbol((curmod + "/" + stringDowncase(al_str(nm))));
  }
}

/** Builds the module rewriting env with one trait or impl type-variable set in scope. */
export function xalModEnvWithTpset(env: unknown, tpset: unknown): unknown {
  return [
    al_at(env, 0n),
    al_at(env, 1n),
    al_at(env, 2n),
    al_at(env, 3n),
    al_at(env, 4n),
    al_at(env, 5n),
    al_at(env, 6n),
    tpset,
    al_at(env, 8n)
  ];
}

/** Recognizes the `:super` trait-header keyword in any ASCII case. */
export function xalModSuperKwP(x: unknown): unknown {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), ":super")));
}

/** Resolves one supertrait reference `(Eq a)` or `Eq` to its qualified trait name under import visibility. */
export function xalModRwSuperOne(s: unknown, env: unknown): unknown {
  if ((pairp(s) && al_truthy(xalProperListP(s)) && symbolp(head(s)) && (!(head(s) === null)))) {
    return xalLetOk((tr(xalModRwSym(head(s), null, null, env)))(), cons(true, cons(tr, tail(s))));
  } else if ((symbolp(s) && (!(s === null)))) {
    return xalModRwSym(s, null, null, env);
  } else {
    return cons(null, "Trait error: malformed supertrait reference");
  }
}

/** Resolves every supertrait of a `:super ((Eq a) (Show a))` list. */
export function xalModRwSuperMany(ss: unknown, env: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return cons(true, reverse(acc));
  } else {
    return xalLetOk((sr(xalModRwSuperOne(head(ss), env)))(), xalModRwSuperMany(tail(ss), env, cons(sr, acc)));
  }
}

/** Resolves a `:super` argument, accepting one supertrait application or a list of them. */
export function xalModRwSuperList(ss: unknown, env: unknown): unknown {
  if ((pairp(ss) && al_truthy(xalProperListP(ss)) && symbolp(head(ss)) && (!(head(ss) === null)))) {
    return xalModRwSuperOne(ss, env);
  } else if ((pairp(ss) && al_truthy(xalProperListP(ss)))) {
    return xalModRwSuperMany(ss, env, null);
  } else {
    return cons(null, "Trait error: malformed :super supertrait list");
  }
}

/**
 * Rejects a trait or trait-method name that another name already owns in this scope: the flattener rewrites
 * call sites by name, so a trait method shadowed by an unqualified import would be silently uncallable.
 */
export function xalModCheckTraitName(nm: unknown, curmod: unknown, env: unknown, what: unknown): unknown {
  const want = xalModQualName(nm, curmod);
  return xalLetOk(
    (got(xalModRwSym(nm, null, null, env)))(),
    (
      al_eq(got, want)
        ? cons(true, want)
        : cons(
          null,
          ("Trait error: " + what + " " + stringDowncase(al_str(nm)) + " collides with the imported name " + stringDowncase(al_str(got)))
        )
    )
  );
}

/** Rewrites one bodyless trait method spec, qualifying its name and rewriting its types and contracts. */
export function xalModRwTraitSpec(m: unknown, curmod: unknown, env2: unknown): unknown {
  if ((!(pairp(m) &&
    al_truthy(xalProperListP(m)) &&
    (xalProperListLen(m) >= 4n) &&
    symbolp(head(m)) &&
    (!(head(m) === null)) &&
    al_eq(nth(2n, m), sym("->"))))) {
    return cons(null, "Trait error: malformed method spec in a module trait");
  } else {
    return xalLetOk(
      (_n(xalModCheckNoSlashSym(head(m), "trait method")))(
        nnm(xalModCheckTraitName(head(m), curmod, env2, "trait method")),
        pr(xalModRwParams(head(tail(m)), null, env2))
      ),
      (() => {
        const lex0 = tail(pr);
        const tail0 = tail(tail(tail(tail(m))));
        const hasCap = (
          pairp(tail0)
            ? al_or(
              xalSymBangP(head(tail0)),
              () => (pairp(head(tail0)) ? xalSymBangP(head(head(tail0))) : null)
            )
            : null
        );
        const tail1 = (al_truthy(hasCap) ? tail(tail0) : tail0);
        return xalLetOk(
          (rr(xalModRwRetSig(nth(3n, m), lex0, env2)))(cr(xalModRwContractsBody(tail1, lex0, env2, null))),
          (() => {
            const tail2 = (al_truthy(hasCap) ? cons(head(tail0), cr) : cr);
            return cons(true, cons(nnm, cons(head(pr), cons(sym("->"), cons(rr, tail2)))));
          })()
        );
      })()
    );
  }
}

/** Rewrites a trait body: `:super` options, associated types, bodyless method specs and default-method `def` forms. */
export function xalModRwTraitBody(xs: unknown, curmod: unknown, env2: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(xs))) {
    return cons(null, "Trait error: malformed trait body");
  } else if (al_truthy(xalModSuperKwP(head(xs)))) {
    if ((!pairp(tail(xs)))) {
      return cons(null, "Trait error: :super needs a supertrait list");
    } else {
      return xalLetOk(
        (sr(xalModRwSuperList(head(tail(xs)), env2)))(),
        xalModRwTraitBody(tail(tail(xs)), curmod, env2, cons(sr, cons(head(xs), acc)))
      );
    }
  } else if (al_truthy(xalModAssocEntryP(head(xs)))) {
    return xalLetOk(
      (ar(xalModRwAssocDecl(head(xs), curmod, env2)))(),
      xalModRwTraitBody(tail(xs), curmod, env2, cons(ar, acc))
    );
  } else if ((pairp(head(xs)) &&
    al_truthy(xalProperListP(head(xs))) &&
    symbolp(head(head(xs))) &&
    (!(head(head(xs)) === null)) &&
    al_truthy((() => {
      const h = stringDowncase(al_str(head(head(xs))));
      return (al_equal(h, "def") || al_equal(h, "defun"));
    })()))) {
    return xalLetOk(
      hr(xalParseDefunHeaderChecked(head(tail(head(xs)))))(
        _c(xalModCheckTraitName(al_at(hr, 0n), curmod, env2, "trait default method")),
        dr(xalModRwDefForm(head(xs), env2))
      ),
      xalModRwTraitBody(tail(xs), curmod, env2, cons(dr, acc))
    );
  } else {
    return xalLetOk(
      (mr(xalModRwTraitSpec(head(xs), curmod, env2)))(),
      xalModRwTraitBody(tail(xs), curmod, env2, cons(mr, acc))
    );
  }
}

/**
 * True when every entry of a trait header's parameter list is a non-nil symbol; distinctness, keywords and
 * reserved spellings are still checked by the trait passes after flattening, as for a top-level trait.
 */
export function xalModTyvarListP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!(pairp(xs) && symbolp(head(xs)) && (!(head(xs) === null)) && (!(al_eq(head(xs), true)))))) {
    return null;
  } else {
    return xalModTyvarListP(tail(xs));
  }
}

/** A Wave-T15 associated type entry `(:type Name ...)` of a trait or impl body. */
export function xalModAssocEntryP(e: unknown): unknown {
  return (
    pairp(e) &&
    (
      symbolp(head(e)) &&
      (al_bool((!(head(e) === null))) && al_equal(stringDowncase(al_str(head(e))), ":type"))
    )
  );
}

/**
 * Records every associated type a module trait declares in the module typmap with the trait's arity, as the
 * compiler's module scan does, so `Elem` and `(Elem c)` resolve to `m/elem` in the module's type scope.
 */
export function xalModAssocTypmap(xs: unknown, n: unknown, typmap: unknown): unknown {
  if ((!pairp(xs))) {
    return typmap;
  } else if ((al_truthy(xalModAssocEntryP(head(xs))) &&
    pairp(tail(head(xs))) &&
    symbolp(head(tail(head(xs)))) &&
    (!(head(tail(head(xs))) === null)))) {
    return xalModAssocTypmap(tail(xs), n, mapPut(typmap, stringDowncase(al_str(head(tail(head(xs))))), n));
  } else {
    return xalModAssocTypmap(tail(xs), n, typmap);
  }
}

/**
 * Rewrites a trait's `(:type Name Bound ...)` declaration: the name becomes the member `m/name` (the spelling
 * the module's type scope resolves it to) and each bound resolves as a trait name.
 */
export function xalModRwAssocDecl(e: unknown, curmod: unknown, env: unknown): unknown {
  if ((!(al_truthy(xalProperListP(e)) && pairp(tail(e))))) {
    return cons(null, "Trait error: malformed associated type declaration, expected (:type Name Bound ...)");
  } else {
    return xalLetOk(
      (_n(xalModCheckNoSlashSym(head(tail(e)), "associated type")))(bs(xalModRwSuperMany(tail(tail(e)), env, null))),
      cons(true, cons(head(e), cons(xalModQualName(head(tail(e)), curmod), bs)))
    );
  }
}

/**
 * Rewrites an impl's `(:type Name T)` binding: the name resolves through the module's type scope and imports
 * to the trait's `m/name` member (an unresolvable one stays bare and the trait pass refuses it), `T` as a type.
 */
export function xalModRwAssocBind(e: unknown, env: unknown, tpset: unknown): unknown {
  if ((!(al_truthy(xalProperListP(e)) &&
    (xalProperListLen(e) === 3n) &&
    symbolp(head(tail(e))) &&
    (!(head(tail(e)) === null))))) {
    return cons(null, "Trait error: malformed associated type binding, expected (:type Name T)");
  } else {
    return xalLetOk(
      (nr(xalModRwSym(head(tail(e)), null, true, env)))(tr(xalModRwType(nth(2n, e), tpset, env))),
      cons(true, [head(e), nr, tr])
    );
  }
}

/**
 * Flattens one `(trait (Ord a ...) ...)` declaration, qualifying the trait and all of its method and associated
 * type names. A Wave-T15 trait may take several type parameters; all of them stay unqualified in its members.
 */
export function xalModRwTraitForm(f: unknown, env: unknown): unknown {
  const curmod = al_at(env, 0n);
  const hdr = ((al_truthy(xalProperListP(f)) && pairp(tail(f))) ? head(tail(f)) : null);
  if ((!(pairp(hdr) &&
    al_truthy(xalProperListP(hdr)) &&
    (xalProperListLen(hdr) >= 2n) &&
    symbolp(head(hdr)) &&
    (!(head(hdr) === null)) &&
    (!(al_eq(head(hdr), true))) &&
    al_truthy(xalModTyvarListP(tail(hdr)))))) {
    return cons(null, "Trait error: malformed trait header, expected (TraitName tyvar ...)");
  } else {
    return xalLetOk(
      (_n(xalModCheckNoSlashSym(head(hdr), "trait name")))(ntn(xalModCheckTraitName(head(hdr), curmod, env, "trait"))),
      (() => {
        const tvs = tail(hdr);
        const tpset = xalModStrListToMap(tvs, new Map());
        const env2 = xalModEnvWithTpset(env, tpset);
        const nhdr = cons(ntn, tvs);
        return xalLetOk(
          (mr(xalModRwTraitBody(tail(tail(f)), curmod, env2, null)))(),
          cons(true, cons(head(f), cons(nhdr, mr)))
        );
      })()
    );
  }
}

/** Rewrites one impl member `def`, renaming it to the trait method it implements (resolved through imports). */
export function xalModRwImplMember(f: unknown, env: unknown, tpfx: unknown): unknown {
  if ((!(pairp(f) &&
    al_truthy(xalProperListP(f)) &&
    (xalProperListLen(f) >= 4n) &&
    symbolp(head(f)) &&
    (!(head(f) === null))))) {
    return cons(null, "Trait error: an impl member must be a (def name params -> type body) form");
  } else {
    const hn = stringDowncase(al_str(head(f)));
    if ((!(al_equal(hn, "def") || al_equal(hn, "defun")))) {
      return cons(null, ("Trait error: unsupported form (" + hn + ") inside an impl block"));
    } else {
      return xalLetOk(
        hr(xalParseDefunHeaderChecked(head(tail(f))))(
          mn(xalModCheckNoSlashSym(al_at(hr, 0n), "impl member")),
          dr(xalModRwDefForm(f, env))
        ),
        cons(true, cons(head(dr), cons(xalSymPerm((tpfx + mn)), tail(tail(dr)))))
      );
    }
  }
}

/**
 * Rewrites every member of an impl block in source order under the trait's own module prefix; an associated
 * type binding resolves its name in the type scope instead.
 */
export function xalModRwImplMembers(ms: unknown, env: unknown, tpfx: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return cons(true, reverse(acc));
  } else {
    return xalLetOk(
      (mr(
        (
          al_truthy(xalModAssocEntryP(head(ms)))
            ? xalModRwAssocBind(head(ms), env, al_at(env, 7n))
            : xalModRwImplMember(head(ms), env, tpfx)
        )
      ))(),
      xalModRwImplMembers(tail(ms), env, tpfx, cons(mr, acc))
    );
  }
}

/** Module prefix (`m/` or the empty string) of a resolved trait symbol, the prefix its methods carry. */
export function xalModTraitPrefix(tr: unknown): unknown {
  return head(xalModSplitPrefix(tr));
}

/**
 * Rewrites an `(Ord T ...)` impl head: the trait name through import visibility, every type (one per
 * Wave-T15 trait parameter) as a type expression.
 */
export function xalModRwImplHead(hdr: unknown, env: unknown, tpset: unknown): unknown {
  if ((!(pairp(hdr) &&
    al_truthy(xalProperListP(hdr)) &&
    (xalProperListLen(hdr) >= 2n) &&
    symbolp(head(hdr)) &&
    (!(head(hdr) === null)) &&
    (!(al_eq(head(hdr), true)))))) {
    return cons(null, "Trait error: malformed impl header, expected (TraitName ConcreteType ...)");
  } else {
    return xalLetOk(
      (tr(xalModRwSym(head(hdr), null, null, env)))(tys(xalModRwTypeAll(tail(hdr), tpset, env, null))),
      cons(true, cons(tr, tys))
    );
  }
}

/** Rewrites every type of a list as a type expression. */
export function xalModRwTypeAll(ts: unknown, tpset: unknown, env: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return cons(true, reverse(acc));
  } else {
    return xalLetOk(
      (r(xalModRwType(head(ts), tpset, env)))(),
      xalModRwTypeAll(tail(ts), tpset, env, cons(r, acc))
    );
  }
}

/** Collects the type variables of a parameterized impl's `((a Ord) b !e :where ...)` parameter list. */
export function xalModImplCstrTvs(cs: unknown, acc: unknown): unknown {
  if ((!pairp(cs))) {
    return acc;
  } else if (al_eq(head(cs), sym(":where"))) {
    return acc;
  } else {
    return xalModImplCstrTvs(tail(cs), ((pairp(head(cs)) && symbolp(head(head(cs)))) ? mapPut(acc, stringDowncase(al_str(head(head(cs)))), true) : ((symbolp(head(cs)) && (!(head(cs) === null)) && (!al_truthy(xalSymBangP(head(cs))))) ? mapPut(acc, stringDowncase(al_str(head(cs))), true) : acc)));
  }
}

/** Resolves the trait names inside a parameterized impl's parameter list `((a Ord) b !e :where ...)`. */
export function xalModRwImplCstrs(cs: unknown, env: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(cs))) {
    return cons(null, "Trait error: malformed impl constraint list");
  } else if (al_eq(head(cs), sym(":where"))) {
    return xalLetOk(
      (wr(xalModRwWhereCons(tail(cs), env, null)))(),
      cons(true, xalModRevOnto(acc, cons(head(cs), wr)))
    );
  } else if ((symbolp(head(cs)) && (!(head(cs) === null)) && (!(al_eq(head(cs), true))))) {
    return xalModRwImplCstrs(tail(cs), env, cons(head(cs), acc));
  } else if ((!(pairp(head(cs)) && al_truthy(xalProperListP(head(cs))) && (xalProperListLen(head(cs)) >= 2n)))) {
    return cons(null, "Trait error: malformed impl constraint, expected (tyvar Trait ...)");
  } else {
    return xalLetOk(
      (br(xalModRwSuperMany(tail(head(cs)), env, null)))(),
      xalModRwImplCstrs(tail(cs), env, cons(cons(head(head(cs)), br), acc))
    );
  }
}

/** Flattens one `(impl ...)` block, plain or parameterized, qualifying its trait, types and member names. */
export function xalModRwImplForm(f: unknown, env: unknown): unknown {
  if ((!(al_truthy(xalProperListP(f)) && (xalProperListLen(f) >= 2n)))) {
    return cons(null, "Trait error: malformed impl block");
  } else {
    const a1 = head(tail(f));
    if (al_truthy(xalT15PimplP(f))) {
      if ((!(al_truthy(xalProperListP(f)) && (xalProperListLen(f) >= 3n)))) {
        return cons(null, "Trait error: a parameterized impl needs a trait head after its constraints");
      } else {
        const tpset = xalModImplCstrTvs(a1, new Map());
        const env2 = xalModEnvWithTpset(env, tpset);
        return xalLetOk(
          (cr(xalModRwImplCstrs(a1, env2, null)))(hr(xalModRwImplHead(nth(2n, f), env2, tpset))),
          xalLetOk(
            (mr(xalModRwImplMembers(tail(tail(tail(f))), env2, xalModTraitPrefix(head(hr)), null)))(),
            cons(true, cons(head(f), cons(cr, cons(hr, mr))))
          )
        );
      }
    } else {
      return xalLetOk(
        (hr(xalModRwImplHead(a1, env, new Map())))(),
        xalLetOk(
          (mr(xalModRwImplMembers(tail(tail(f)), env, xalModTraitPrefix(head(hr)), null)))(),
          cons(true, cons(head(f), cons(hr, mr)))
        )
      );
    }
  }
}

/**
 * Rewrites the type-parameter list of a module-scoped constrained generic, resolving every trait name through
 * import visibility; `!e` effect binders are carried through unchanged. In a Wave-T15 `:where` header (`wm`) a
 * bare type variable is allowed before `:where` and the constraint tail is rewritten by `xal-mod-rw-where-cons`.
 */
export function xalModRwGenHdr(xs: unknown, env: unknown, wm: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(xs))) {
    return cons(null, "Trait error: malformed constrained generic header");
  } else if ((al_truthy(wm) && al_eq(head(xs), sym(":where")))) {
    return xalLetOk(
      (wr(xalModRwWhereCons(tail(xs), env, null)))(),
      cons(true, xalModRevOnto(acc, cons(head(xs), wr)))
    );
  } else if (al_truthy(xalSymBangP(head(xs)))) {
    return xalModRwGenHdr(tail(xs), env, wm, cons(head(xs), acc));
  } else if ((al_truthy(wm) && symbolp(head(xs)) && (!(head(xs) === null)))) {
    return xalModRwGenHdr(tail(xs), env, wm, cons(head(xs), acc));
  } else if ((!(pairp(head(xs)) &&
    al_truthy(xalProperListP(head(xs))) &&
    (xalProperListLen(head(xs)) >= 2n) &&
    symbolp(head(head(xs)))))) {
    return cons(
      null,
      "Trait error: every type parameter of a constrained generic must be a (tyvar Trait ...) constraint"
    );
  } else {
    return xalLetOk(
      (br(xalModRwSuperMany(tail(head(xs)), env, null)))(),
      xalModRwGenHdr(tail(xs), env, wm, cons(cons(head(head(xs)), br), acc))
    );
  }
}

/** Prepends the reverse of `acc` onto `tail`. */
export function xalModRevOnto(acc: unknown, tail_2: unknown): unknown {
  if ((acc === null)) {
    return tail_2;
  } else {
    return xalModRevOnto(tail(acc), cons(head(acc), tail_2));
  }
}

/**
 * Rewrites the constraints of a Wave-T15 `:where` tail exactly as the compiler's module pass does: each trait
 * name resolves through import visibility, and every type argument and both sides of an `(= (m/Elem c) T)`
 * equality are rewritten as types with the header's type variables (in `env`'s type-parameter set) kept.
 */
export function xalModRwWhereCons(cs: unknown, env: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(cs))) {
    return cons(null, "Trait error: malformed :where constraint list");
  } else {
    const c = head(cs);
    if ((pairp(c) && al_truthy(xalProperListP(c)) && al_eq(head(c), sym("=")))) {
      return xalLetOk(
        (r(xalModRwTypeAll(tail(c), al_at(env, 7n), env, null)))(),
        xalModRwWhereCons(tail(cs), env, cons(cons(head(c), r), acc))
      );
    } else if ((pairp(c) &&
      al_truthy(xalProperListP(c)) &&
      symbolp(head(c)) &&
      (!(head(c) === null)) &&
      (!(al_eq(head(c), true))))) {
      return xalLetOk(
        (tn(xalModRwSym(head(c), null, null, env)))(r(xalModRwTypeAll(tail(c), al_at(env, 7n), env, null))),
        xalModRwWhereCons(tail(cs), env, cons(cons(tn, r), acc))
      );
    } else {
      return xalModRwWhereCons(tail(cs), env, cons(c, acc));
    }
  }
}

/**
 * Collects the type variables bound by a constrained generic header (bare or `(tyvar Trait ...)`, up to a
 * `:where` tail) so its parameter types and constraints resolve locally.
 */
export function xalModGenTvs(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return acc;
  } else if (al_eq(head(xs), sym(":where"))) {
    return acc;
  } else if ((pairp(head(xs)) && symbolp(head(head(xs))))) {
    return xalModGenTvs(tail(xs), mapPut(acc, stringDowncase(al_str(head(head(xs)))), true));
  } else if ((symbolp(head(xs)) && (!(head(xs) === null)) && (!al_truthy(xalSymBangP(head(xs)))))) {
    return xalModGenTvs(tail(xs), mapPut(acc, stringDowncase(al_str(head(xs))), true));
  } else {
    return xalModGenTvs(tail(xs), acc);
  }
}

/**
 * Flattens a module-scoped constrained generic `(def (f (a Ord)) ...)` or Wave-T15 `(def (f a b :where ...) ...)`:
 * the function name is qualified and every trait bound and constraint is resolved, so the trait passes see an
 * ordinary top-level generic over `m/ord`.
 */
export function xalModRwGenericDef(f: unknown, env: unknown): unknown {
  const curmod = al_at(env, 0n);
  const hdr = head(tail(f));
  const fnm = head(hdr);
  const wm = xalModWhereDefP(f);
  const env2 = xalModEnvWithTpset(env, xalModGenTvs(tail(hdr), new Map()));
  return xalLetOk(
    (_n(xalModCheckNoSlashSym(fnm, "constrained generic")))(
      nf(xalModCheckTraitName(fnm, curmod, env, "constrained generic")),
      cr(xalModRwGenHdr(tail(hdr), env2, wm, null))
    ),
    xalLetOk(
      (pr(xalModRwParams(nth(2n, f), null, env2)))(),
      (() => {
        const lex0 = tail(pr);
        const sig = xalModSplitDefunSig(tail(tail(tail(f))));
        const hasret = al_at(sig, 0n);
        return xalLetOk(
          (rr((al_truthy(hasret) ? xalModRwRetSig(al_at(sig, 1n), lex0, env2) : cons(true, null))))(br(xalModRwContractsBody(al_at(sig, 4n), lex0, env2, null))),
          (() => {
            const withcap = (al_truthy(al_at(sig, 2n)) ? cons(al_at(sig, 3n), br) : br);
            const nrest = (al_truthy(hasret) ? cons(sym("->"), cons(rr, withcap)) : withcap);
            return cons(true, cons(head(f), cons(cons(nf, cr), cons(head(pr), nrest))));
          })()
        );
      })()
    )
  );
}

/** True for a `def` whose generic header carries a Wave-T15 `:where` constraint tail. */
export function xalModWhereDefP(f: unknown): unknown {
  return (
    al_truthy(xalProperListP(f))
      ? (
        pairp(tail(f))
          ? (
            pairp(head(tail(f)))
              ? (
                al_truthy(xalProperListP(head(tail(f))))
                  ? (
                    symbolp(head(head(tail(f)))) &&
                    (
                      al_bool((!(head(head(tail(f))) === null))) &&
                      al_bool((!(member(sym(":where"), tail(head(tail(f)))) === null)))
                    )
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

/** True for a `def` whose header carries a `(tyvar Trait ...)` trait constraint. */
export function xalModConstrainedDefP(f: unknown): unknown {
  return (
    al_truthy(xalProperListP(f))
      ? (
        pairp(tail(f))
          ? (
            pairp(head(tail(f)))
              ? (
                al_truthy(xalProperListP(head(tail(f))))
                  ? (
                    symbolp(head(head(tail(f))))
                      ? ((!(head(head(tail(f))) === null)) ? xalT9cHasConstraintP(tail(head(tail(f)))) : null)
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

/** Flattens `(module ...)` blocks and `(import ...)` forms into qualified top-level forms matching compiler semantics. */
export function xalModRwTopList(forms: unknown, env: unknown, stk: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    if ((stk === null)) {
      return cons(true, reverse(acc));
    } else {
      const top = head(stk);
      return xalModRwTopList(tail(top), head(top), tail(stk), acc);
    }
  } else {
    const f = head(forms);
    const curmod = al_at(env, 0n);
    if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "module")) {
        const mname = stringDowncase(al_str(head(tail(f))));
        const mrec = ((al_at(env, 6n)).get(mname) ?? null);
        const menv = [
          mname,
          al_at(mrec, 1n),
          al_at(mrec, 2n),
          al_at(mrec, 3n),
          new Map(),
          new Map(),
          al_at(env, 6n),
          null,
          al_at(env, 8n)
        ];
        return xalModRwTopList(tail(tail(f)), menv, cons(cons(env, tail(forms)), stk), acc);
      } else if (al_equal(hn, "import")) {
        return xalLetOk(
          (ir(xalModProcessImport(f, curmod, al_at(env, 1n), al_at(env, 4n), al_at(env, 5n), al_at(env, 6n))))(),
          (() => {
            const nenv = [
              curmod,
              al_at(env, 1n),
              al_at(env, 2n),
              al_at(env, 3n),
              head(ir),
              tail(ir),
              al_at(env, 6n),
              null,
              al_at(env, 8n)
            ];
            return xalModRwTopList(tail(forms), nenv, stk, acc);
          })()
        );
      } else if (al_equal(hn, "export")) {
        if ((curmod === null)) {
          return xalModRwTopList(tail(forms), env, stk, cons(f, acc));
        } else {
          return xalModRwTopList(tail(forms), env, stk, acc);
        }
      } else if (al_equal(hn, "type")) {
        if ((!(al_truthy(xalProperListP(f)) && (xalProperListLen(f) === 3n)))) {
          return cons(null, "Type error: malformed type alias");
        } else {
          return xalLetOk(
            hr(xalParseTypeAliasHeaderChecked(head(tail(f))))(),
            (() => {
              const tpset = xalModStrListToMap(al_at(hr, 2n), new Map());
              const nhdr = xalModRwTopHdr(head(tail(f)), curmod);
              return xalLetOk(
                (tr(xalModRwType(nth(2n, f), tpset, env)))(),
                xalModRwTopList(tail(forms), env, stk, cons([sym("type"), nhdr, tr], acc))
              );
            })()
          );
        }
      } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local"))) {
        if ((al_truthy(xalModWhereDefP(f)) || al_truthy(xalModConstrainedDefP(f)))) {
          return xalLetOk((gr(xalModRwGenericDef(f, env)))(), xalModRwTopList(tail(forms), env, stk, cons(gr, acc)));
        } else {
          return xalLetOk((dr(xalModRwDefForm(f, env)))(), xalModRwTopList(tail(forms), env, stk, cons(dr, acc)));
        }
      } else if ((al_equal(hn, "law") || al_equal(hn, "bidi-law") || al_equal(hn, "verify-theorem"))) {
        return xalLetOk((lr(xalModRwLawForm(f, env)))(), xalModRwTopList(tail(forms), env, stk, cons(lr, acc)));
      } else if (al_equal(hn, "trait")) {
        return xalLetOk((tr(xalModRwTraitForm(f, env)))(), xalModRwTopList(tail(forms), env, stk, cons(tr, acc)));
      } else if (al_equal(hn, "impl")) {
        return xalLetOk((ir(xalModRwImplForm(f, env)))(), xalModRwTopList(tail(forms), env, stk, cons(ir, acc)));
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        const hdr = (pairp(tail(f)) ? xalParseTypeHeader(head(tail(f))) : null);
        if ((hdr === null)) {
          return cons(null, "Module error: invalid struct definition");
        } else {
          const tparams = al_at(hdr, 2n);
          const tpset = xalModStrListToMap(tparams, new Map());
          const allTm = xalModAllTypesEnv(env);
          const symTm = xalModToSymTmap(mapKeys(allTm), allTm, new Map());
          const fields = xalDefstructRawFieldsWith(tail(tail(f)), symTm, tparams);
          const nhdr = xalModRwTopHdr(head(tail(f)), curmod);
          return xalLetOk(
            (fr(xalModRwStructFields(fields, tpset, env, null)))(),
            xalModRwTopList(tail(forms), env, stk, cons(cons(head(f), cons(nhdr, fr)), acc))
          );
        }
      } else if (al_equal(hn, "data")) {
        const hdr = (pairp(tail(f)) ? xalParseTypeHeader(head(tail(f))) : null);
        if ((hdr === null)) {
          return cons(null, "Module error: invalid data definition");
        } else {
          const tpset = xalModStrListToMap(al_at(hdr, 2n), new Map());
          const nhdr = xalModRwTopHdr(head(tail(f)), curmod);
          return xalLetOk(
            (vr(xalModRwDataVars(tail(tail(f)), curmod, tpset, env, null)))(),
            xalModRwTopList(tail(forms), env, stk, cons(cons(sym("data"), cons(nhdr, vr)), acc))
          );
        }
      } else if (al_equal(hn, "defvar")) {
        if ((!(xalProperListLen(f) === 3n))) {
          return xalModRwTopList(tail(forms), env, stk, cons(f, acc));
        } else {
          const nv = (
            (curmod === null)
              ? head(tail(f))
              : stringToSymbol((curmod + "/" + stringDowncase(al_str(head(tail(f))))))
          );
          return xalLetOk(
            (rr(xalModRwExpr(nth(2n, f), null, env)))(),
            xalModRwTopList(tail(forms), env, stk, cons([head(f), nv, rr], acc))
          );
        }
      } else {
        return xalLetOk((er(xalModRwExpr(f, null, env)))(), xalModRwTopList(tail(forms), env, stk, cons(er, acc)));
      }
    } else {
      return xalLetOk((er(xalModRwExpr(f, null, env)))(), xalModRwTopList(tail(forms), env, stk, cons(er, acc)));
    }
  }
}

/** Top-level module flattener: collects modules, checks import cycles, validates exports, and rewrites all forms. */
export function xalExpandModules(forms: unknown): unknown {
  if ((!al_truthy(xalModHasFormsP(forms)))) {
    return cons(true, forms);
  } else {
    const topSymTmap = xalModCollectBodyTnames(forms, new Map());
    return xalLetOk(
      (col(xalModCollectLoop(forms, topSymTmap, new Map(), null, new Map(), new Map(), new Map())))(_cyc(xalModCheckCycles(al_at(col, 1n), al_at(col, 0n)))),
      (() => {
        const env0 = [
          null,
          al_at(col, 2n),
          al_at(col, 3n),
          al_at(col, 4n),
          new Map(),
          new Map(),
          al_at(col, 0n),
          null,
          al_at(col, 3n)
        ];
        return xalModRwTopList(forms, env0, null, null);
      })()
    );
  }
}

/** True for an exact borrow head name (lowercased), never a prefix: `&rest` and `&open` are not borrows. */
export function xalT18cLeanBorHeadP(s: unknown): boolean {
  return (
    stringp(s) &&
    (
      al_equal(s, "&vec") ||
      (
        al_equal(s, "&map") ||
        (
          al_equal(s, "&record") ||
          (
            al_equal(s, "&strbuf") ||
            (
              al_equal(s, "&i64-vec") ||
              (
                al_equal(s, "&f64-vec") ||
                (al_equal(s, "&f32-vec") || (al_equal(s, "&i32-vec") || al_equal(s, "&u8-vec")))
              )
            )
          )
        )
      )
    )
  );
}

/** The base type of a borrow type (`(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`); any other type unchanged. */
export function xalT18cLeanEraseType(ty: unknown): unknown {
  if ((symbolp(ty) && (!(ty === null)) && al_truthy(xalT18cLeanBorHeadP(stringDowncase(al_str(ty)))))) {
    return stringToSymbol(al_sub(al_str(ty), 1n, al_len(al_str(ty))));
  } else if ((pairp(ty) &&
    symbolp(head(ty)) &&
    (!(head(ty) === null)) &&
    al_truthy(xalT18cLeanBorHeadP(stringDowncase(al_str(head(ty))))))) {
    return cons(stringToSymbol(al_sub(al_str(head(ty)), 1n, al_len(al_str(head(ty))))), tail(ty));
  } else {
    return ty;
  }
}

/** Reverses `acc` in front of an (improper) tail. */
export function xalT18cLeanRevTail(acc: unknown, tail_2: unknown): unknown {
  if ((acc === null)) {
    return tail_2;
  } else {
    return xalT18cLeanRevTail(tail(acc), cons(head(acc), tail_2));
  }
}

/** A parameter list with the top-level type of every `(name Type ...)` parameter erased. */
export function xalT18cLeanEraseParams(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return xalT18cLeanRevTail(acc, ps);
  } else {
    const p = head(ps);
    return xalT18cLeanEraseParams(tail(ps), cons(
      (
        (pairp(p) && pairp(tail(p)))
          ? cons(head(p), cons(xalT18cLeanEraseType(head(tail(p))), tail(tail(p))))
          : p
      ),
      acc
    ));
  }
}

/** One top-level form with borrow parameter types erased (`def` / `def-` and long forms; `module` bodies). */
export function xalT18cLeanEraseForm(f: unknown): unknown {
  if ((!(pairp(f) && symbolp(head(f)) && (!(head(f) === null)) && pairp(tail(f))))) {
    return f;
  } else {
    const h = stringDowncase(al_str(head(f)));
    if (((al_equal(h, "def") ||
        al_equal(h, "def-") ||
        al_equal(h, "defun") ||
        al_equal(h, "defun-local")) &&
      pairp(tail(tail(f))))) {
      return cons(
        head(f),
        cons(head(tail(f)), cons(xalT18cLeanEraseParams(head(tail(tail(f))), null), tail(tail(tail(f)))))
      );
    } else if (al_equal(h, "module")) {
      return cons(head(f), cons(head(tail(f)), xalT18cLeanEraseForms(tail(tail(f)), null)));
    } else {
      return f;
    }
  }
}

/** Every top-level form with borrow parameter types erased. */
export function xalT18cLeanEraseForms(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return xalT18cLeanRevTail(acc, forms);
  } else {
    return xalT18cLeanEraseForms(tail(forms), cons(xalT18cLeanEraseForm(head(forms)), acc));
  }
}

/** Self-test source using `&` borrow parameters (`bor` t) or the same program with plain base types (`bor` nil). */
export function xalT18cLeanStSrc(bor: boolean): string {
  return ("(def rd ((v " + (al_truthy(bor) ? "(&vec i64)" : "(vec i64)") + ") (m " + (al_truthy(bor) ? "(&map str i64)" : "(map str i64)") + ")) -> i64\n" + "  (+ (len v) (map-get-or m \"k\" 0)))\n" + "(def- tot ((v " + (al_truthy(bor) ? "(&vec i64)" : "(vec i64)") + ") (i i64) (acc i64)) -> i64\n" + "  (if (>= i (len v)) acc (tot v (+ i 1) (+ acc 1))))\n");
}

/**
 * Wave-T18 self-check: extracting a program with `&` borrow parameters gives byte-identical Lean to the same program
 * with plain base types (the erasure is exact), and a borrow type outside a parameter fails closed.
 */
/** @caps !io */
export function xalStT18cLeanErasure(): boolean {
  const pb = xalParseLispGuarded(xalT18cLeanStSrc(true));
  const pp = xalParseLispGuarded(xalT18cLeanStSrc(null));
  const pf = xalParseLispGuarded("(struct S (a (&vec i64)))\n(def f ((s S)) -> i64 1)\n");
  const ok = (
    al_truthy(head(pb))
      ? (
        al_truthy(head(pp))
          ? (
            al_truthy(head(pf))
              ? (() => {
                const [ok1, r1, _d1, _l1] = xalTranslateProgramRoots(xalT18cLeanEraseForms(tail(pb), null), "T18c", null, null);
                const [ok2, r2, _d2, _l2] = xalTranslateProgramRoots(tail(pp), "T18c", null, null);
                const [ok3, _r3, _d3, _l3] = xalTranslateProgramRoots(xalT18cLeanEraseForms(tail(pf), null), "T18c", null, null);
                return (
                  al_truthy(ok1)
                    ? (al_truthy(ok2) ? (al_equal(r1, r2) && al_bool((ok3 === null))) : null)
                    : null
                );
              })()
              : null
          )
          : null
      )
      : null
  );
  print(((al_truthy(ok) ? "[PASS] " : "[FAIL] ") + "Wave-T18 & borrow erasure: borrow program extracts byte-identically to its base-type twin; a borrow field fails closed"));
  return ok;
}

