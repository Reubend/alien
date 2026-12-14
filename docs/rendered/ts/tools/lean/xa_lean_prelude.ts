// [Alien pure view (ts) | 129 fns, 0 structs | 0 effectful]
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
function al_list_head_or(xs: any, d: any): any { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Expands type aliases in one type expression with a shared step/node budget, rejecting cycles, arity errors, and DoS blowups. */
export function xalTaExpandTypeBudget(ty: unknown, taenv: unknown, subst: unknown, active: unknown, depth: unknown, budget: unknown): unknown {
  const amap = (pairp(taenv) ? head(taenv) : taenv);
  const tmap = (pairp(taenv) ? tail(taenv) : null);
  if ((budget <= 0n)) {
    return cons(null, "Type error: type alias expansion limit exceeded");
  } else if ((depth <= 0n)) {
    return cons(null, "Type error: type alias expansion depth exceeded");
  } else if ((ty === null)) {
    return cons(true, cons(null, al_wrap((budget - 1n))));
  } else if (symbolp(ty)) {
    const b1 = al_wrap((budget - 1n));
    if (((!(subst === null)) && subst.has(ty))) {
      const val = (subst.get(ty) ?? null);
      const b2 = xalTaChargeSize([val], b1);
      if ((b2 < 0n)) {
        return cons(null, "Type error: type alias expansion limit exceeded");
      } else {
        return cons(true, cons(val, b2));
      }
    } else if (((!(amap === null)) && amap.has(ty))) {
      const arec = (amap.get(ty) ?? null);
      const atps = al_at(arec, 1n);
      const atarget = al_at(arec, 2n);
      if ((!(atps === null))) {
        return cons(
          null,
          ("Type error: type alias " + al_str(ty) + " expects " + al_str(xalProperListLen(atps)) + " type arguments, got 0")
        );
      } else if (active.has(ty)) {
        return cons(null, ("Type error: cyclic type alias involving " + al_str(ty)));
      } else {
        return xalTaExpandTypeBudget(atarget, taenv, new Map(), mapPut(active, ty, true), al_wrap((depth - 1n)), b1);
      }
    } else {
      return cons(true, cons(ty, b1));
    }
  } else if ((pairp(ty) &&
    al_truthy(xalProperListP(ty)) &&
    symbolp(head(ty)) &&
    (!(head(ty) === null)) &&
    (!(al_truthy(xalnTagP(ty, true)))))) {
    const hd = head(ty);
    const args = tail(ty);
    const n = xalProperListLen(args);
    const s = xalUnbangTypeStr(hd);
    const b1 = al_wrap((budget - 1n));
    if ((al_eq(hd, sym("quote")) || al_truthy(xalT18CtrTypeP(ty)))) {
      return cons(true, cons(ty, b1));
    } else if (al_truthy(xalT14RefTypeP(ty))) {
      return xalLetOk(
        (er(xalTaExpandTypeBudget(head(tail(ty)), taenv, subst, active, depth, b1)))(),
        cons(true, cons(cons(hd, cons(head(er), tail(tail(ty)))), tail(er)))
      );
    } else if (al_equal(s, "?")) {
      if ((!(n === 1n))) {
        return cons(null, ("Type error: nullable type ? expects 1 type argument, got " + al_str(n)));
      } else {
        return xalLetOk(
          (er(xalTaExpandTypeBudget(head(args), taenv, subst, active, depth, b1)))(),
          cons(true, cons(xalTaMakeOpt(head(er)), tail(er)))
        );
      }
    } else if (al_equal(s, "pid")) {
      if ((!(n === 1n))) {
        return cons(null, ("Type error: pid type expects 1 type argument, got " + al_str(n)));
      } else {
        return xalLetOk(
          (er(xalTaExpandTypeBudget(head(args), taenv, subst, active, depth, b1)))(),
          cons(true, cons([sym("pid"), head(er)], tail(er)))
        );
      }
    } else if (al_equal(s, "or")) {
      if ((n < 2n)) {
        return cons(null, ("Type error: union type or expects at least 2 type arguments, got " + al_str(n)));
      } else {
        return xalLetOk(
          (eargs(xalTaExpandTypeListBudget(args, taenv, subst, active, depth, b1, null)))(flat(xalTaFlattenOr(head(eargs), null, null))),
          (() => {
            const hasNil = head(flat);
            const mems = tail(flat);
            if ((mems === null)) {
              return cons(null, "Type error: union type or cannot contain only nil");
            } else if (al_truthy(hasNil)) {
              if ((tail(mems) === null)) {
                return cons(true, cons(xalTaMakeOpt(head(mems)), tail(eargs)));
              } else {
                return cons(true, cons([sym("?"), cons(sym("or"), mems)], tail(eargs)));
              }
            } else if ((tail(mems) === null)) {
              return cons(true, cons(head(mems), tail(eargs)));
            } else {
              return cons(true, cons(cons(sym("or"), mems), tail(eargs)));
            }
          })()
        );
      }
    } else if (al_equal(s, "tuple")) {
      if ((n < 1n)) {
        return cons(null, "Type error: tuple type expects at least 1 type argument");
      } else {
        return xalLetOk(
          (eargs(xalTaExpandTypeListBudget(args, taenv, subst, active, depth, b1, null)))(),
          cons(true, cons(cons(hd, head(eargs)), tail(eargs)))
        );
      }
    } else if (al_equal(s, "values")) {
      if ((n < 1n)) {
        return cons(null, "Type error: values type expects at least 1 type argument");
      } else {
        return xalLetOk(
          (eargs(xalTaExpandTypeListBudget(args, taenv, subst, active, depth, b1, null)))(),
          cons(true, cons(cons(hd, head(eargs)), tail(eargs)))
        );
      }
    } else if (al_equal(s, "future")) {
      if ((!(n === 1n))) {
        return cons(null, ("Type error: future type expects 1 type argument, got " + al_str(n)));
      } else {
        return xalLetOk(
          (er(xalTaExpandTypeBudget(head(args), taenv, subst, active, depth, b1)))(),
          cons(true, cons([hd, head(er)], tail(er)))
        );
      }
    } else if ((al_equal(s, "fn") || al_equal(s, "function"))) {
      if ((((n === 2n) || (n === 3n)) && al_truthy(xalProperListP(head(args))))) {
        return xalLetOk(
          (ep(xalTaExpandTypeListBudget(head(args), taenv, subst, active, depth, b1, null)))(er(xalTaExpandTypeBudget(head(tail(args)), taenv, subst, active, depth, tail(ep)))),
          (
            (n === 2n)
              ? cons(true, cons([hd, head(ep), head(er)], tail(er)))
              : (() => {
                const se = xalTaSubstEff(nth(2n, args), subst);
                const b2 = xalTaChargeSize([se], tail(er));
                if ((b2 < 0n)) {
                  return cons(null, "Type error: type alias expansion limit exceeded");
                } else {
                  return cons(true, cons([hd, head(ep), head(er), se], b2));
                }
              })()
          )
        );
      } else {
        return cons(null, ("Type error: malformed function type " + formatSexp(ty)));
      }
    } else if (((!(subst === null)) && subst.has(hd))) {
      return cons(null, ("Type error: type parameter " + al_str(hd) + " cannot take type arguments"));
    } else if (((!(amap === null)) && amap.has(hd))) {
      const arec = (amap.get(hd) ?? null);
      const atps = al_at(arec, 1n);
      const atarget = al_at(arec, 2n);
      const expected = xalProperListLen(atps);
      if ((expected === 0n)) {
        return cons(null, ("Type error: type alias " + al_str(hd) + " takes no type arguments"));
      } else if ((!(n === expected))) {
        return cons(
          null,
          ("Type error: type alias " + al_str(hd) + " expects " + al_str(expected) + " type arguments, got " + al_str(n))
        );
      } else if (active.has(hd)) {
        return cons(null, ("Type error: cyclic type alias involving " + al_str(hd)));
      } else {
        return xalLetOk(
          (eargs(
            xalTaExpandAppArgsBudget(
              args,
              xalTmapEntryFromParams(atps),
              taenv,
              subst,
              active,
              al_wrap((depth - 1n)),
              b1,
              null
            )
          ))(),
          (() => {
            const subst2 = xalTaBindSubst(atps, head(eargs), new Map());
            return xalTaExpandTypeBudget(atarget, taenv, subst2, mapPut(active, hd, true), al_wrap((depth - 1n)), tail(eargs));
          })()
        );
      }
    } else {
      const ent = ((tmap === null) ? null : (tmap.get(hd) ?? null));
      if ((pairp(ent) && (n === xalProperListLen(ent)))) {
        return xalLetOk(
          (eargs(xalTaExpandAppArgsBudget(args, ent, taenv, subst, active, depth, b1, null)))(),
          cons(true, cons(cons(hd, xalT14StoreAdtArgs(hd, head(eargs), amap)), tail(eargs)))
        );
      } else {
        return xalLetOk(
          (eargs(xalTaExpandTypeListBudget(args, taenv, subst, active, depth, b1, null)))(),
          cons(true, cons(cons(hd, head(eargs)), tail(eargs)))
        );
      }
    }
  } else {
    return cons(true, cons(ty, al_wrap((budget - 1n))));
  }
}

/** Expands type aliases in one type expression under a fresh 4096-node expansion budget. */
export function xalTaExpandType(ty: unknown, amap: unknown, subst: unknown, active: unknown, depth: unknown): unknown {
  return xalLetOk((r(xalTaExpandTypeBudget(ty, amap, subst, active, depth, 4096n)))(), cons(true, head(r)));
}

/** Expands type aliases across parameter annotations and refinement predicates of a function or lambda header. */
export function xalTaExpandParams(ps: unknown, amap: unknown, subst: unknown, depth: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return cons(true, reverse(acc));
  } else if ((!pairp(ps))) {
    return cons(true, xalAppendFast(reverse(acc), ps));
  } else {
    const p = head(ps);
    if ((pairp(p) && al_truthy(xalProperListP(p)) && (xalProperListLen(p) === 2n) && symbolp(head(p)))) {
      return xalLetOk(
        (et(xalTaExpandType(head(tail(p)), amap, subst, new Map(), depth)))(),
        xalTaExpandParams(tail(ps), amap, subst, depth, cons([head(p), et], acc))
      );
    } else if ((pairp(p) && al_truthy(xalProperListP(p)) && (xalProperListLen(p) === 3n) && symbolp(head(p)))) {
      return xalLetOk(
        (et(xalTaExpandType(head(tail(p)), amap, subst, new Map(), depth)))(ep(xalTaExpandExpr(nth(2n, p), amap, subst, depth))),
        xalTaExpandParams(tail(ps), amap, subst, depth, cons([head(p), et, ep], acc))
      );
    } else {
      return xalTaExpandParams(tail(ps), amap, subst, depth, cons(p, acc));
    }
  }
}

/** Expands type aliases inside typed `let`/`let*`/`par-let` bindings and their initializer expressions. */
export function xalTaExpandLetBinds(bnds: unknown, amap: unknown, subst: unknown, depth: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(bnds);
    if ((pairp(b) && al_truthy(xalProperListP(b)) && (xalProperListLen(b) === 2n))) {
      const lhs = head(b);
      const rhs = head(tail(b));
      return xalLetOk(
        (elhs(
          (
            (pairp(lhs) &&
              al_truthy(xalProperListP(lhs)) &&
              (xalProperListLen(lhs) === 2n) &&
              symbolp(head(lhs)))
              ? xalLetOk(
                (et(xalTaExpandType(head(tail(lhs)), amap, subst, new Map(), depth)))(),
                cons(true, [head(lhs), et])
              )
              : cons(true, lhs)
          )
        ))(erhs(xalTaExpandExpr(rhs, amap, subst, depth))),
        xalTaExpandLetBinds(tail(bnds), amap, subst, depth, cons([elhs, erhs], acc))
      );
    } else {
      return xalTaExpandLetBinds(tail(bnds), amap, subst, depth, cons(b, acc));
    }
  }
}

/** Expands type aliases inside typed `bind`/`mv-let` binder lists while leaving bare variable symbols intact. */
export function xalTaExpandMvBinders(bnds: unknown, amap: unknown, subst: unknown, depth: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return cons(true, reverse(acc));
  } else {
    const b = head(bnds);
    if ((pairp(b) && al_truthy(xalProperListP(b)) && (xalProperListLen(b) === 2n) && symbolp(head(b)))) {
      return xalLetOk(
        (et(xalTaExpandType(head(tail(b)), amap, subst, new Map(), depth)))(),
        xalTaExpandMvBinders(tail(bnds), amap, subst, depth, cons([head(b), et], acc))
      );
    } else {
      return xalTaExpandMvBinders(tail(bnds), amap, subst, depth, cons(b, acc));
    }
  }
}

/** Expands type annotations nested inside `cond` clause tests and bodies. */
export function xalTaExpandCondCls(cls: unknown, amap: unknown, subst: unknown, depth: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return cons(true, reverse(acc));
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xalProperListP(cl)))) {
      return xalLetOk(
        (ecl(xalTaExpandExprList(cl, amap, subst, depth, null)))(),
        xalTaExpandCondCls(tail(cls), amap, subst, depth, cons(ecl, acc))
      );
    } else {
      return xalTaExpandCondCls(tail(cls), amap, subst, depth, cons(cl, acc));
    }
  }
}

/** Expands type annotations nested inside `case` clause bodies while leaving datum keys intact. */
export function xalTaExpandCaseCls(cls: unknown, amap: unknown, subst: unknown, depth: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return cons(true, reverse(acc));
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xalProperListP(cl)) && pairp(tail(cl)))) {
      return xalLetOk(
        (eb(xalTaExpandExprList(tail(cl), amap, subst, depth, null)))(),
        xalTaExpandCaseCls(tail(cls), amap, subst, depth, cons(cons(head(cl), eb), acc))
      );
    } else {
      return xalTaExpandCaseCls(tail(cls), amap, subst, depth, cons(cl, acc));
    }
  }
}

/** Expands type annotations nested inside `match` `:when` guards and arm bodies while preserving patterns. */
export function xalTaExpandMatchCls(cls: unknown, amap: unknown, subst: unknown, depth: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return cons(true, reverse(acc));
  } else {
    const cl = head(cls);
    const sr = xalSplitMatchClause(cl);
    if ((al_at(sr, 0n) === null)) {
      return xalTaExpandMatchCls(tail(cls), amap, subst, depth, cons(cl, acc));
    } else {
      const pat = al_at(sr, 1n);
      const hasg = al_at(sr, 2n);
      const guard = al_at(sr, 3n);
      const body = al_at(sr, 4n);
      return xalLetOk(
        (eg((al_truthy(hasg) ? xalTaExpandExpr(guard, amap, subst, depth) : cons(true, null))))(eb(xalTaExpandExprList(body, amap, subst, depth, null))),
        (() => {
          const ncl = (al_truthy(hasg) ? cons(pat, cons(sym(":when"), cons(eg, eb))) : cons(pat, eb));
          return xalTaExpandMatchCls(tail(cls), amap, subst, depth, cons(ncl, acc));
        })()
      );
    }
  }
}

/** Expands type aliases across a list of expressions. */
export function xalTaExpandExprList(xs: unknown, amap: unknown, subst: unknown, depth: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else {
    return xalLetOk(
      (ex(xalTaExpandExpr(head(xs), amap, subst, depth)))(),
      xalTaExpandExprList(tail(xs), amap, subst, depth, cons(ex, acc))
    );
  }
}

/** Recursively expands type aliases inside typed `let`/`lambda` annotations within an expression without altering quoted datums. */
export function xalTaExpandExpr(expr: unknown, amap: unknown, subst: unknown, depth: unknown): unknown {
  if (((!pairp(expr)) || (!al_truthy(xalProperListP(expr))))) {
    return cons(true, expr);
  } else if ((!symbolp(head(expr)))) {
    return xalTaExpandExprList(expr, amap, subst, depth, null);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")))) {
      return cons(true, expr);
    } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("let*")) || al_eq(hd, sym("par-let"))) &&
      pairp(args) &&
      al_truthy(xalProperListP(head(args))))) {
      return xalLetOk(
        (eb(xalTaExpandLetBinds(head(args), amap, subst, depth, null)))(ebd(xalTaExpandExprList(tail(args), amap, subst, depth, null))),
        cons(true, cons(hd, cons(eb, ebd)))
      );
    } else if (((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) && pairp(args) && pairp(tail(args)))) {
      return xalLetOk(
        (eb(
          (
            al_truthy(xalProperListP(head(args)))
              ? xalTaExpandMvBinders(head(args), amap, subst, depth, null)
              : cons(true, head(args))
          )
        ))(
          ep(xalTaExpandExpr(head(tail(args)), amap, subst, depth)),
          ebd(xalTaExpandExprList(tail(tail(args)), amap, subst, depth, null))
        ),
        cons(true, cons(hd, cons(eb, cons(ep, ebd))))
      );
    } else if ((al_eq(hd, sym("lambda")) && pairp(args) && al_truthy(xalProperListP(head(args))))) {
      return xalLetOk(
        (ep(xalTaExpandParams(head(args), amap, subst, depth, null)))(),
        (() => {
          const rest = tail(args);
          if ((pairp(rest) &&
            al_truthy(xalArrowSymP(head(rest))) &&
            pairp(tail(rest)) &&
            pairp(tail(tail(rest))))) {
            return xalLetOk(
              (ert(xalTaExpandType(head(tail(rest)), amap, subst, new Map(), depth)))(ebd(xalTaExpandExprList(tail(tail(rest)), amap, subst, depth, null))),
              cons(true, cons(hd, cons(ep, cons(head(rest), cons(ert, ebd)))))
            );
          } else {
            return xalLetOk(
              (ebd(xalTaExpandExprList(rest, amap, subst, depth, null)))(),
              cons(true, cons(hd, cons(ep, ebd)))
            );
          }
        })()
      );
    } else if (al_eq(hd, sym("cond"))) {
      return xalLetOk((ec(xalTaExpandCondCls(args, amap, subst, depth, null)))(), cons(true, cons(hd, ec)));
    } else if ((al_eq(hd, sym("case")) && pairp(args))) {
      return xalLetOk(
        (es(xalTaExpandExpr(head(args), amap, subst, depth)))(ec(xalTaExpandCaseCls(tail(args), amap, subst, depth, null))),
        cons(true, cons(hd, cons(es, ec)))
      );
    } else if ((al_eq(hd, sym("match")) && pairp(args))) {
      return xalLetOk(
        (es(xalTaExpandExpr(head(args), amap, subst, depth)))(ec(xalTaExpandMatchCls(tail(args), amap, subst, depth, null))),
        cons(true, cons(hd, cons(es, ec)))
      );
    } else {
      return xalLetOk((ea(xalTaExpandExprList(args, amap, subst, depth, null)))(), cons(true, cons(hd, ea)));
    }
  }
}

/** Expands type aliases across field type annotations of a `struct` or `data` variant. */
export function xalTaExpandStructFields(fields: unknown, amap: unknown, subst: unknown, depth: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return cons(true, reverse(acc));
  } else {
    const fld = head(fields);
    if ((pairp(fld) &&
      al_truthy(xalProperListP(fld)) &&
      (xalProperListLen(fld) === 2n) &&
      symbolp(head(fld)))) {
      return xalLetOk(
        (et(xalTaExpandType(head(tail(fld)), amap, subst, new Map(), depth)))(),
        xalTaExpandStructFields(tail(fields), amap, subst, depth, cons([head(fld), et], acc))
      );
    } else {
      return xalTaExpandStructFields(tail(fields), amap, subst, depth, cons(fld, acc));
    }
  }
}

/** Expands type aliases across all variant field types of a `data` declaration. */
export function xalTaExpandDataVars(vs: unknown, amap: unknown, subst: unknown, depth: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return cons(true, reverse(acc));
  } else {
    const v = head(vs);
    if ((pairp(v) && al_truthy(xalProperListP(v)) && symbolp(head(v)))) {
      return xalLetOk(
        (ef(xalTaExpandStructFields(tail(v), amap, subst, depth, null)))(),
        xalTaExpandDataVars(tail(vs), amap, subst, depth, cons(cons(head(v), ef), acc))
      );
    } else {
      return xalTaExpandDataVars(tail(vs), amap, subst, depth, cons(v, acc));
    }
  }
}

/** Pre-scans top-level forms to validate `def`/`type` headers and index type aliases, `struct`/`data` param kinds, and Wave 1 tparams. */
export function xalTaCollectLoop(forms: unknown, amap: unknown, aorder: unknown, baseTmap: unknown, allTmap: unknown, sdTparams: unknown): unknown {
  if ((forms === null)) {
    return cons(true, [amap, reverse(aorder), baseTmap, allTmap, xalTmapWithTparams(allTmap, sdTparams)]);
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "type")) {
        if ((!(al_truthy(xalProperListP(f)) && (xalProperListLen(f) === 3n)))) {
          return cons(
            null,
            "Type error: malformed type alias (expected (type Name Target) or (type (Name tp1 ...) Target))"
          );
        } else {
          return xalLetOk(
            hr(xalParseTypeAliasHeaderChecked(head(tail(f))))(),
            (() => {
              const aname = al_at(hr, 0n);
              const allPs = al_at(hr, 1n);
              const vtps = al_at(hr, 2n);
              const eps = al_at(hr, 3n);
              const ar = xalTmapEntryFromParams(allPs);
              if (amap.has(aname)) {
                return cons(null, ("Type error: duplicate type alias " + al_str(aname)));
              } else if (baseTmap.has(aname)) {
                return cons(null, ("Type error: type alias " + al_str(aname) + " conflicts with type declaration"));
              } else {
                return xalTaCollectLoop(tail(forms), mapPut(amap, aname, [aname, allPs, nth(2n, f), vtps, eps]), cons(aname, aorder), baseTmap, mapPut(allTmap, aname, ar), sdTparams);
              }
            })()
          );
        }
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct") || al_equal(hn, "data"))) {
        if ((al_truthy(xalProperListP(f)) && (xalProperListLen(f) >= 2n))) {
          const hdr = xalParseTypeHeader(head(tail(f)));
          if ((hdr === null)) {
            return cons(null, ("Type error: invalid " + hn + " header " + formatSexp(head(tail(f)))));
          } else {
            const tn = al_at(hdr, 0n);
            const tps = al_at(hdr, 2n);
            const ar = xalTmapEntryFromParams(al_at(hdr, 1n));
            if (amap.has(tn)) {
              return cons(null, ("Type error: type alias " + al_str(tn) + " conflicts with type declaration"));
            } else {
              return xalTaCollectLoop(tail(forms), amap, aorder, mapPut(baseTmap, tn, ar), mapPut(allTmap, tn, ar), xalRevAppend(tps, sdTparams));
            }
          }
        } else {
          return xalTaCollectLoop(tail(forms), amap, aorder, baseTmap, allTmap, sdTparams);
        }
      } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local"))) {
        if ((al_truthy(xalProperListP(f)) && (xalProperListLen(f) >= 2n))) {
          return xalLetOk(
            _hr(xalParseDefunHeaderChecked(head(tail(f))))(),
            xalTaCollectLoop(tail(forms), amap, aorder, baseTmap, allTmap, sdTparams)
          );
        } else {
          return xalTaCollectLoop(tail(forms), amap, aorder, baseTmap, allTmap, sdTparams);
        }
      } else {
        return xalTaCollectLoop(tail(forms), amap, aorder, baseTmap, allTmap, sdTparams);
      }
    } else {
      return xalTaCollectLoop(tail(forms), amap, aorder, baseTmap, allTmap, sdTparams);
    }
  }
}

/** Validates every declared type alias for direct/mutual cycles, arity errors, undeclared effect vars, and well-formed expanded targets. */
export function xalTaValidateAll(aorder: unknown, amap: unknown, baseTmap: unknown, allTmap: unknown): unknown {
  if ((aorder === null)) {
    return cons(true, null);
  } else {
    const aname = head(aorder);
    const arec = (amap.get(aname) ?? null);
    const allPs = al_at(arec, 1n);
    const atarget = al_at(arec, 2n);
    const vtps = al_at(arec, 3n);
    const eps = al_at(arec, 4n);
    const epset = ((eps === null) ? null : xalModStrListToMap(eps, new Map()));
    const idSubst = xalTaIdSubst(allPs, new Map());
    const taenv = cons(amap, allTmap);
    return xalLetOk(
      (et(xalTaExpandType(atarget, taenv, idSubst, mapPut(new Map(), aname, true), 64n)))(),
      (
        ((!(et === null)) &&
          (!(al_eq(et, true))) &&
          (!(al_eq(et, sym("_")))) &&
          al_truthy(xalTypeExprPWithEff(et, xalTmapWithTparams(baseTmap, vtps), epset, true, null)))
          ? xalTaValidateAll(tail(aorder), amap, baseTmap, allTmap)
          : cons(null, ("Type error: invalid target type in type alias " + al_str(aname)))
      )
    );
  }
}

/** Rewrites all top-level declarations and expressions with type aliases expanded, dropping `(type ...)` forms. */
export function xalTaRwFormsLoop(forms: unknown, amap: unknown, allTmap: unknown, wave1Tmap: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return cons(true, reverse(acc));
  } else {
    const f = head(forms);
    const taenv = cons(amap, allTmap);
    if ((pairp(f) && al_truthy(xalProperListP(f)) && symbolp(head(f)) && (!(head(f) === null)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "type")) {
        return xalTaRwFormsLoop(tail(forms), amap, allTmap, wave1Tmap, acc);
      } else if (al_equal(hn, "export")) {
        return xalTaRwFormsLoop(tail(forms), amap, allTmap, wave1Tmap, cons(f, acc));
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        const hdr = (pairp(tail(f)) ? xalParseTypeHeader(head(tail(f))) : null);
        if ((hdr === null)) {
          return xalTaRwFormsLoop(tail(forms), amap, allTmap, wave1Tmap, cons(f, acc));
        } else {
          const allPs = al_at(hdr, 1n);
          const tparams = al_at(hdr, 2n);
          const subst = xalTaIdSubst(allPs, new Map());
          const fields = xalDefstructRawFieldsWith(tail(tail(f)), allTmap, tparams);
          return xalLetOk(
            (ef(xalTaExpandStructFields(fields, taenv, subst, 64n, null)))(),
            (() => {
              const nf = (
                (pairp(ef) && (tail(ef) === null) && pairp(head(ef)))
                  ? [head(f), head(tail(f)), ef]
                  : cons(head(f), cons(head(tail(f)), ef))
              );
              return xalTaRwFormsLoop(tail(forms), amap, allTmap, wave1Tmap, cons(nf, acc));
            })()
          );
        }
      } else if (al_equal(hn, "data")) {
        const hdr = (pairp(tail(f)) ? xalParseTypeHeader(head(tail(f))) : null);
        if ((hdr === null)) {
          return xalTaRwFormsLoop(tail(forms), amap, allTmap, wave1Tmap, cons(f, acc));
        } else {
          const subst = xalTaIdSubst(al_at(hdr, 1n), new Map());
          return xalLetOk(
            (ev(xalTaExpandDataVars(tail(tail(f)), taenv, subst, 64n, null)))(),
            xalTaRwFormsLoop(tail(forms), amap, allTmap, wave1Tmap, cons(cons(sym("data"), cons(head(tail(f)), ev)), acc))
          );
        }
      } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local"))) {
        if (((xalProperListLen(f) < 4n) || (!(al_truthy(xalProperListP(nth(2n, f))))))) {
          return xalTaRwFormsLoop(tail(forms), amap, allTmap, wave1Tmap, cons(f, acc));
        } else {
          return xalLetOk(
            hr(xalParseDefunHeaderChecked(head(tail(f))))(),
            (() => {
              const tparams = al_at(hr, 1n);
              const eparams = al_at(hr, 2n);
              const epset = ((eparams === null) ? null : xalModStrListToMap(eparams, new Map()));
              const subst = xalTaIdSubst(xalAppendFast(tparams, eparams), new Map());
              const tmapFn = ((tparams === null) ? wave1Tmap : xalTmapWithTparams(allTmap, tparams));
              const resIsTp = xalTparamsHasNameP(tparams, "result");
              return xalLetOk(
                (ep(xalTaExpandParams(nth(2n, f), taenv, subst, 64n, null)))(),
                (() => {
                  const sig = xalModSplitDefunSig(tail(tail(tail(f))));
                  const hasret = al_at(sig, 0n);
                  const hascap = al_at(sig, 2n);
                  const rawcap = al_at(sig, 3n);
                  return xalLetOk(
                    (er(
                      (
                        al_truthy(hasret)
                          ? (() => {
                            const rr = xalSplitRetRefinementIn(al_at(sig, 1n), tmapFn, epset, resIsTp);
                            const rt0 = head(rr);
                            const rp0 = tail(rr);
                            return xalLetOk(
                              (ert(xalTaExpandType(rt0, taenv, subst, new Map(), 64n)))(),
                              (
                                (rp0 === null)
                                  ? cons(true, ert)
                                  : xalLetOk((erp(xalTaExpandExpr(rp0, taenv, subst, 64n)))(), cons(true, [ert, erp]))
                              )
                            );
                          })()
                          : cons(true, null)
                      )
                    ))(eb(xalTaExpandExprList(al_at(sig, 4n), taenv, subst, 64n, null))),
                    (() => {
                      const withcap = (al_truthy(hascap) ? cons(rawcap, eb) : eb);
                      const nrest = (al_truthy(hasret) ? cons(sym("->"), cons(er, withcap)) : withcap);
                      const nf = cons(head(f), cons(head(tail(f)), cons(ep, nrest)));
                      return xalTaRwFormsLoop(tail(forms), amap, allTmap, wave1Tmap, cons(nf, acc));
                    })()
                  );
                })()
              );
            })()
          );
        }
      } else if ((al_equal(hn, "law") || al_equal(hn, "bidi-law") || al_equal(hn, "verify-theorem"))) {
        if (al_truthy(xalLawFormValidP(f))) {
          return xalLetOk(
            (el(xalTaExpandExpr(nth(3n, f), taenv, new Map(), 64n)))(er(xalTaExpandExpr(nth(4n, f), taenv, new Map(), 64n))),
            xalTaRwFormsLoop(tail(forms), amap, allTmap, wave1Tmap, cons([head(f), head(tail(f)), nth(2n, f), el, er], acc))
          );
        } else {
          return xalTaRwFormsLoop(tail(forms), amap, allTmap, wave1Tmap, cons(f, acc));
        }
      } else {
        return xalLetOk(
          (ex(xalTaExpandExpr(f, taenv, new Map(), 64n)))(),
          xalTaRwFormsLoop(tail(forms), amap, allTmap, wave1Tmap, cons(ex, acc))
        );
      }
    } else {
      return xalTaRwFormsLoop(tail(forms), amap, allTmap, wave1Tmap, cons(f, acc));
    }
  }
}

/** Fast worklist scan checking whether a target symbol appears anywhere in a parsed form list. */
export function xalHasSymLoop(stk: unknown, target: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (al_eq(e, target)) {
      return true;
    } else if (pairp(e)) {
      return xalHasSymLoop(cons(head(e), cons(tail(e), rem)), target);
    } else {
      return xalHasSymLoop(rem, target);
    }
  }
}

/** Fast worklist scan checking whether `?`, `or`, or `pid` (case-insensitively) appears anywhere in a parsed form list. */
export function xalHasNormTypeSymLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((al_eq(e, sym("?")) || al_eq(e, sym("or")) || al_eq(e, sym("pid")))) {
      return true;
    } else if ((symbolp(e) && (!(e === null)) && (!(al_eq(e, true))))) {
      const s = al_str(e);
      if (((al_len(s) <= 3n) &&
        al_truthy((() => {
          const low = stringDowncase(s);
          return (al_equal(low, "or") || al_equal(low, "pid"));
        })()))) {
        return true;
      } else {
        return xalHasNormTypeSymLoop(rem);
      }
    } else if (pairp(e)) {
      return xalHasNormTypeSymLoop(cons(head(e), cons(tail(e), rem)));
    } else {
      return xalHasNormTypeSymLoop(rem);
    }
  }
}

/** Validates function type-parameter headers, expands `(type ...)` aliases, and normalizes `(? (? T))`, `(or ...)`, and `(pid M)` before purity/type checks. */
export function xalExpandTypeAliases(forms: unknown): unknown {
  return xalLetOk(
    (col(xalTaCollectLoop(forms, new Map(), null, new Map(), new Map(), null)))(),
    (() => {
      const amap = mapPut(al_at(col, 0n), 0n, xalT14DataNames(forms, new Map()));
      const aorder = al_at(col, 1n);
      const baseTmap = al_at(col, 2n);
      const allTmap = al_at(col, 3n);
      const wave1Tmap = al_at(col, 4n);
      if (((aorder === null) && (!al_truthy(xalHasNormTypeSymLoop([forms]))))) {
        return cons(true, forms);
      } else {
        return xalLetOk(
          (_ok(xalTaValidateAll(aorder, amap, baseTmap, allTmap)))(),
          xalTaRwFormsLoop(forms, amap, allTmap, wave1Tmap, null)
        );
      }
    })()
  );
}

/** Enforce Lean-extraction purity and type-annotation validity across pre-parsed `defun`, `struct`, `data`, laws, and top-level forms. */
export function xalVerifyPurityWithParsed(parsed: unknown, tmap: unknown, fnTmap: unknown, allowed: unknown, effects: unknown, vmap: unknown): unknown {
  if ((parsed === null)) {
    return cons(true, null);
  } else {
    const it = head(parsed);
    const tag = al_at(it, 0n);
    const f = al_at(it, 1n);
    if (al_eq(tag, sym("defun"))) {
      const drec = al_at(it, 2n);
      const ftps = al_at(drec, 12n);
      const feps = al_at(drec, 13n);
      const hasRest = al_at(drec, 14n);
      const restName = al_at(drec, 15n);
      const restTy = al_at(drec, 16n);
      const epset = ((feps === null) ? null : xalModStrListToMap(feps, new Map()));
      const localFnTmap = ((ftps === null) ? fnTmap : xalTmapWithTparams(tmap, ftps));
      if ((!(al_at(drec, 10n) === null))) {
        return cons(null, al_at(drec, 10n));
      } else if ((!(al_truthy(xalCheckOptTypesValidEffP(al_at(drec, 3n), localFnTmap, epset, true, null)) &&
        ((al_at(drec, 4n) === null) ||
          al_truthy(xalTypeExprPWithEff(al_at(drec, 4n), localFnTmap, epset, true, null)))))) {
        return cons(null, ("invalid type annotation in defun " + al_str(al_at(drec, 0n))));
      } else if ((al_truthy(hasRest) &&
        al_truthy(xalTparamsHasNameP(al_at(drec, 1n), stringDowncase(al_str(restName)))))) {
        return cons(
          null,
          ("Type error: duplicate &rest parameter " + al_str(restName) + " in defun " + al_str(al_at(drec, 0n)))
        );
      } else if ((al_truthy(hasRest) &&
        (!(restTy === null)) &&
        (!(al_truthy(xalRestListTypeP(restTy, localFnTmap, epset)))))) {
        return cons(null, ("Type error: invalid &rest parameter type in defun " + al_str(al_at(drec, 0n))));
      } else if (al_eq(al_at(drec, 9n), sym("effect"))) {
        if (((!(al_at(drec, 6n) === null)) ||
          (!(al_at(drec, 7n) === null)) ||
          (!(al_at(drec, 8n) === null)))) {
          return cons(
            null,
            ("Lean verify error: effectful function " + al_str(al_at(drec, 0n)) + " cannot have requires/ensures/decreases contracts")
          );
        } else {
          return xalVerifyPurityWithParsed(tail(parsed), tmap, fnTmap, allowed, effects, vmap);
        }
      } else if (al_truthy(hasRest)) {
        return cons(
          null,
          ("Lean verify error: variadic &rest parameter in defun " + al_str(al_at(drec, 0n)) + " is unsupported in pure Lean extraction")
        );
      } else if ((!(al_truthy(xalOptTypesPureOkP(al_at(drec, 3n))) &&
        ((al_at(drec, 4n) === null) || al_truthy(xalTypePureOkP(al_at(drec, 4n))))))) {
        return cons(
          null,
          ("purity violation in defun " + al_str(al_at(drec, 0n)) + ": impure concurrency or effectful function type is unsupported in pure Lean extraction")
        );
      } else {
        const fname = al_str(al_at(drec, 0n));
        const bnd0 = xalT18PureAddTypedParams(al_at(drec, 1n), al_at(drec, 3n), new Map());
        const ensBnd = mapPut(bnd0, sym("result"), true);
        const stk0 = xalPurePush(reverse(al_at(drec, 2n)), bnd0, null);
        const stk1 = xalPurePush(reverse(al_at(drec, 8n)), bnd0, stk0);
        const stk2 = xalPurePush(reverse(al_at(drec, 7n)), ensBnd, stk1);
        const stk3 = xalPurePush(reverse(al_at(drec, 6n)), bnd0, stk2);
        return xalLetOk(
          (res(xalCheckExprPureLoop(stk3, ("defun " + fname), allowed, effects, vmap, localFnTmap, epset)))(),
          xalVerifyPurityWithParsed(tail(parsed), tmap, fnTmap, allowed, effects, vmap)
        );
      }
    } else if (al_eq(tag, sym("struct"))) {
      const srec = al_at(it, 2n);
      const tm2 = xalTmapWithTparams(tmap, al_at(srec, 4n));
      const seps = ((al_len(srec) >= 6n) ? al_at(srec, 5n) : null);
      const sepset = ((seps === null) ? null : xalModStrListToMap(seps, new Map()));
      if ((!(al_truthy(xalCheckOptTypesValidEffP(al_at(srec, 2n), tm2, sepset, null, null))))) {
        return cons(null, ("invalid type annotation in struct " + al_str(al_at(srec, 0n))));
      } else if ((!(al_truthy(xalOptTypesPureOkP(al_at(srec, 2n)))))) {
        return cons(
          null,
          ("purity violation in struct " + al_str(al_at(srec, 0n)) + ": impure concurrency or effectful function type is unsupported in pure Lean extraction")
        );
      } else {
        return xalVerifyPurityWithParsed(tail(parsed), tmap, fnTmap, allowed, effects, vmap);
      }
    } else if (al_eq(tag, sym("data"))) {
      const darec = al_at(it, 2n);
      const tm2 = xalTmapWithTparams(tmap, al_at(darec, 2n));
      const deps = ((al_len(darec) >= 4n) ? al_at(darec, 3n) : null);
      const depset = ((deps === null) ? null : xalModStrListToMap(deps, new Map()));
      if ((!(al_truthy(xalCheckVariantsTypesValidEffP(al_at(darec, 1n), tm2, depset))))) {
        return cons(null, ("invalid type annotation in data " + al_str(al_at(darec, 0n))));
      } else if ((!(al_truthy(xalVariantsTypesPureOkP(al_at(darec, 1n)))))) {
        return cons(
          null,
          ("purity violation in data " + al_str(al_at(darec, 0n)) + ": impure concurrency or effectful function type is unsupported in pure Lean extraction")
        );
      } else {
        return xalVerifyPurityWithParsed(tail(parsed), tmap, fnTmap, allowed, effects, vmap);
      }
    } else if ((!pairp(f))) {
      if ((vecp(f) || symbolp(f))) {
        return xalLetOk(
          (res(xalCheckExprPureLoop([cons(f, new Map())], "top-level", allowed, effects, vmap, tmap, null)))(),
          xalVerifyPurityWithParsed(tail(parsed), tmap, fnTmap, allowed, effects, vmap)
        );
      } else {
        return xalVerifyPurityWithParsed(tail(parsed), tmap, fnTmap, allowed, effects, vmap);
      }
    } else {
      const hd = head(f);
      if (al_truthy(xalImpureOpP(hd))) {
        return cons(null, ("purity violation at top level: forbidden impure form (" + al_str(hd) + " ...)"));
      } else if ((al_eq(hd, sym("export")) || al_eq(hd, sym("extern-c")) || al_eq(hd, sym("export-c")))) {
        return xalVerifyPurityWithParsed(tail(parsed), tmap, fnTmap, allowed, effects, vmap);
      } else if ((al_eq(hd, sym("law")) || al_eq(hd, sym("bidi-law")) || al_eq(hd, sym("verify-theorem")))) {
        if (al_truthy(xalLawFormValidP(f))) {
          const lname = al_str(head(tail(f)));
          const lbnd = xalPureAddSyms(nth(2n, f), new Map());
          const stk0 = xalPurePush([nth(4n, f), nth(3n, f)], lbnd, null);
          return xalLetOk(
            (res(xalCheckExprPureLoop(stk0, ("law " + lname), allowed, effects, vmap, tmap, null)))(),
            xalVerifyPurityWithParsed(tail(parsed), tmap, fnTmap, allowed, effects, vmap)
          );
        } else {
          return xalMalformedLaw(f);
        }
      } else {
        return xalLetOk(
          (res(xalCheckExprPureLoop([cons(f, new Map())], "top-level", allowed, effects, vmap, tmap, null)))(),
          xalVerifyPurityWithParsed(tail(parsed), tmap, fnTmap, allowed, effects, vmap)
        );
      }
    }
  }
}

/** Detects top-level declarations that shadow a modeled builtin or special form, which would break soundness. */
export function xalModeledNameConflict(names: unknown): unknown {
  if ((names === null)) {
    return null;
  } else {
    const name = head(names);
    if ((al_truthy(xalPureBuiltinP(name)) ||
      al_truthy(xalPureSpecialP(name)) ||
      al_truthy(xalUnmodeledBytesP(name)))) {
      return name;
    } else {
      return xalModeledNameConflict(tail(names));
    }
  }
}

/** Single-pass purity gate and top-level parser that expands type aliases, rejects shadowed modeled operators, verifies purity in a scratch arena, and returns parsed records. */
export function xalVerifyPurityAndParse(forms0: unknown): unknown {
  return xalLetOk(
    t12forms(xalT12DesugarForms(forms0))(forms(xalExpandTypeAliases(t12forms))),
    (() => {
      const tmap = xalCollectTypeNamesLoop(forms, new Map());
      const ae = xalCollectAllowedOpsLoop(forms, tmap, new Map(), new Map(), null);
      const allowed = al_at(ae, 0n);
      const effects = al_at(ae, 1n);
      const parsed = al_at(ae, 2n);
      const vmap = xalCollectVmapFromParsed(parsed, new Map());
      const fnTmap = xalCollectAllTparamsTmap(parsed, tmap);
      const conflict = al_or(xalModeledNameConflict(mapKeys(allowed)), () => xalModeledNameConflict(mapKeys(effects)));
      if ((conflict === null)) {
        const okR = xalVerifyPurityWithParsed(parsed, tmap, fnTmap, allowed, effects, vmap);
        if ((head(okR) === null)) {
          return okR;
        } else {
          return cons(true, cons(tmap, parsed));
        }
      } else {
        return cons(null, ("Lean verify error: declaration shadows modeled operator " + al_str(conflict)));
      }
    })()
  );
}

/** Top-level purity-verification pass: collects type/op tables, rejects builtin shadowing, and checks all forms. */
export function xalVerifyPurityLoop(forms: unknown): unknown {
  const r = xalVerifyPurityAndParse(forms);
  if ((head(r) === null)) {
    return r;
  } else {
    return cons(true, null);
  }
}

/** Inserts each variant of a `data` declaration into the extractor's variant metadata map. */
export function xalRegVariantsLoop(tname: string, vs: readonly unknown[], tparams: XalSymlist, vmap: XalSymanyumap): XalSymanyumap {
  if ((vs === null)) {
    return vmap;
  } else {
    const v = head(vs);
    const vname = al_at(v, 0n);
    const fields = al_at(v, 1n);
    const ftypes = al_at(v, 2n);
    return xalRegVariantsLoop(tname, tail(vs), tparams, mapPut(vmap, vname, [tname, vname, fields, ftypes, tparams]));
  }
}

/** Registers typed struct field getters and functional updaters in the struct-op dispatch table. */
export function xalRegStructOpsFields(sn: string, fields: XalSymlist, ftypes: readonly unknown[], tparams: XalSymlist, sopMap: XalSymanyumap): XalSymanyumap {
  if ((fields === null)) {
    return sopMap;
  } else {
    const fn = head(fields);
    const ft = al_list_head_or(ftypes, null);
    const gsym = xalStructOpSymGet(sn, fn);
    const ssym = xalStructOpSymSet(sn, fn);
    const m1: XalSymanyumap = mapPut(sopMap, gsym, [sym("get"), sn, fn, ft, tparams]);
    const m2: XalSymanyumap = mapPut(m1, ssym, [sym("set"), sn, fn, ft, tparams]);
    return xalRegStructOpsFields(sn, tail(fields), (pairp(ftypes) ? tail(ftypes) : null), tparams, m2);
  }
}

/** Registers constructor and field ops for typed structs so the typed Lean emitter can lower them directly. */
export function xalRegStructOps(srec: readonly unknown[], sopMap: XalSymanyumap): XalSymanyumap {
  if ((al_at(srec, 3n) === null)) {
    return sopMap;
  } else {
    const sn = al_at(srec, 0n);
    const fields = al_at(srec, 1n);
    const ftypes = al_at(srec, 2n);
    const tparams = al_at(srec, 4n);
    const mksym = xalStructOpSymMake(sn);
    const m1: XalSymanyumap = mapPut(sopMap, mksym, [sym("make"), sn, fields, ftypes, tparams]);
    return xalRegStructOpsFields(sn, fields, ftypes, tparams, m1);
  }
}

/** Partition pre-parsed top-level records into pure defuns, type declarations, laws, and other expressions while indexing def/struct/data/variant/struct-op maps. */
export function xalCollectParsedLoop(parsed: readonly unknown[], defuns: readonly unknown[], tdecls: readonly unknown[], laws: readonly unknown[], topOther: readonly unknown[], defMap: XalSymanyumap, structMap: XalSymanyumap, dataMap: XalSymanyumap, variantMap: XalSymanyumap, sopMap: XalSymanyumap): unknown {
  if ((parsed === null)) {
    return [reverse(defuns), reverse(tdecls), reverse(laws), defMap, [structMap, dataMap, variantMap, sopMap], reverse(topOther)];
  } else {
    const it = head(parsed);
    const tag = al_at(it, 0n);
    const f = al_at(it, 1n);
    if (al_eq(tag, sym("defun"))) {
      const drec = al_at(it, 2n);
      if (al_eq(al_at(drec, 9n), sym("effect"))) {
        return xalCollectParsedLoop(tail(parsed), defuns, tdecls, laws, topOther, defMap, structMap, dataMap, variantMap, sopMap);
      } else {
        const nm = al_at(drec, 0n);
        return xalCollectParsedLoop(tail(parsed), cons(drec, defuns), tdecls, laws, topOther, mapPut(defMap, nm, drec), structMap, dataMap, variantMap, sopMap);
      }
    } else if (al_eq(tag, sym("struct"))) {
      const srec = al_at(it, 2n);
      const sn = al_at(srec, 0n);
      return xalCollectParsedLoop(tail(parsed), defuns, cons(cons(sym("struct"), srec), tdecls), laws, topOther, defMap, mapPut(structMap, sn, srec), dataMap, variantMap, xalRegStructOps(srec, sopMap));
    } else if (al_eq(tag, sym("data"))) {
      const darec = al_at(it, 2n);
      const tn = al_at(darec, 0n);
      const vs = al_at(darec, 1n);
      const tps = al_at(darec, 2n);
      return xalCollectParsedLoop(tail(parsed), defuns, cons(cons(sym("data"), darec), tdecls), laws, topOther, defMap, structMap, mapPut(dataMap, tn, darec), xalRegVariantsLoop(tn, vs, tps, variantMap), sopMap);
    } else if ((pairp(f) &&
      (al_truthy(xalnTagP(f, sym("law"))) ||
        al_truthy(xalnTagP(f, sym("bidi-law"))) ||
        al_truthy(xalnTagP(f, sym("verify-theorem")))) &&
      (xalProperListLen(f) >= 5n) &&
      symbolp(head(tail(f))))) {
      return xalCollectParsedLoop(tail(parsed), defuns, tdecls, cons(f, laws), topOther, defMap, structMap, dataMap, variantMap, sopMap);
    } else if ((pairp(f) &&
      (al_truthy(xalnTagP(f, sym("export"))) ||
        al_truthy(xalnTagP(f, sym("extern-c"))) ||
        al_truthy(xalnTagP(f, sym("export-c")))))) {
      return xalCollectParsedLoop(tail(parsed), defuns, tdecls, laws, topOther, defMap, structMap, dataMap, variantMap, sopMap);
    } else {
      return xalCollectParsedLoop(tail(parsed), defuns, tdecls, laws, cons(f, topOther), defMap, structMap, dataMap, variantMap, sopMap);
    }
  }
}

/** Prepends an element to a small list only if it is not already present. */
export function xalAddUniq<A>(x: A, xs: readonly A[]): readonly A[] {
  if (al_truthy(member(x, xs))) {
    return xs;
  } else {
    return cons(x, xs);
  }
}

/** Walks an expression worklist to collect all distinct user-defined functions called in a body. */
export function xalCollectCallsLoop(stk: unknown, defMap: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if ((!pairp(expr))) {
      return xalCollectCallsLoop(rem, defMap, acc);
    } else {
      const hd = head(expr);
      if ((!symbolp(hd))) {
        return xalCollectCallsLoop(xalRevAppend(expr, rem), defMap, acc);
      } else if (al_eq(hd, sym("quote"))) {
        return xalCollectCallsLoop(rem, defMap, acc);
      } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
        pairp(tail(expr)))) {
        const binds = head(tail(expr));
        const body = tail(tail(expr));
        const stk1 = xalRevAppend(body, rem);
        const stk2 = (al_truthy(xalProperListP(binds)) ? xalPushBindVals(binds, stk1) : stk1);
        return xalCollectCallsLoop(stk2, defMap, acc);
      } else if (((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) &&
        pairp(tail(expr)) &&
        pairp(tail(tail(expr))))) {
        return xalCollectCallsLoop(xalRevAppend(tail(tail(expr)), rem), defMap, acc);
      } else if ((al_eq(hd, sym("lambda")) && pairp(tail(expr)) && pairp(tail(tail(expr))))) {
        const rest = tail(tail(expr));
        const body = (
          (pairp(rest) &&
            al_truthy(xalArrowSymP(head(rest))) &&
            pairp(tail(rest)) &&
            pairp(tail(tail(rest))))
            ? tail(tail(rest))
            : rest
        );
        return xalCollectCallsLoop(xalRevAppend(body, rem), defMap, acc);
      } else if (al_eq(hd, sym("cond"))) {
        return xalCollectCallsLoop(xalPushCondClauses(tail(expr), rem), defMap, acc);
      } else if ((al_eq(hd, sym("case")) && pairp(tail(expr)))) {
        const scrut = head(tail(expr));
        const stk1 = xalPushCaseClauses(tail(tail(expr)), rem);
        return xalCollectCallsLoop(cons(scrut, stk1), defMap, acc);
      } else if ((al_eq(hd, sym("match")) && pairp(tail(expr)))) {
        const scrut = head(tail(expr));
        const mr = xalPushMatchClauses(tail(tail(expr)), rem);
        const stk1 = (al_truthy(head(mr)) ? tail(mr) : xalPushCaseClauses(tail(tail(expr)), rem));
        return xalCollectCallsLoop(cons(scrut, stk1), defMap, acc);
      } else {
        const acc1 = (defMap.has(hd) ? xalAddUniq(hd, acc) : acc);
        if (al_truthy(xalProperListP(tail(expr)))) {
          return xalCollectCallsLoop(xalRevAppend(tail(expr), rem), defMap, acc1);
        } else {
          return xalCollectCallsLoop(rem, defMap, acc1);
        }
      }
    }
  }
}

/** Omit functions without callees so the SCC pass can skip terminal edges. */
export function xalBuildCallgraphLoop(defuns: readonly unknown[], defMap: unknown, cg: XalSymlistumap): XalSymlistumap {
  if ((defuns === null)) {
    return cg;
  } else {
    const d = head(defuns);
    const nm = al_at(d, 0n);
    const body = al_at(d, 2n);
    const callees = xalCollectCallsLoop(body, defMap, null);
    return xalBuildCallgraphLoop(tail(defuns), defMap, ((callees === null) ? cg : mapPut(cg, nm, callees)));
  }
}

/** Strips direct self-edges from the call graph to isolate cross-function dependencies. */
export function xalBuildNoselfCgLoop(defuns: unknown, cg: unknown, acc: unknown): unknown {
  if ((defuns === null)) {
    return acc;
  } else {
    const nm = al_at(head(defuns), 0n);
    const callees = xalRemoveSym(nm, (cg.get(nm) ?? null), null);
    return xalBuildNoselfCgLoop(tail(defuns), cg, mapPut(acc, nm, callees));
  }
}

/**
 * Gabow's SCC walk keeps pending edge lists and symbol finish markers on
 * the DFS stack. Active vertices retain their preorder until their component
 * closes. Candidates contains the possible roots in descending preorder.
 * Pops Gabow SCC root candidates with higher preorder numbers when a back-edge merges components.
 */
export function xalSccTrim(candidates: unknown, preorder: unknown): unknown {
  if ((cdar(candidates) > preorder)) {
    return xalSccTrim(tail(candidates), preorder);
  } else {
    return candidates;
  }
}

/** Pops vertices of a multi-node strongly connected component and marks every member as mutually recursive. */
export function xalSccClose(active: unknown, root: unknown, seen: unknown, cyclic: unknown): unknown {
  const fn = caar(active);
  const rest = tail(active);
  const seen1 = mapPut(seen, fn, sym("done"));
  const cyclic1 = mapPut(cyclic, fn, sym("mutual"));
  if (al_eq(fn, root)) {
    return [rest, seen1, cyclic1];
  } else {
    return xalSccClose(rest, root, seen1, cyclic1);
  }
}

/** Tail-recursive Gabow DFS pass over the call graph identifying self-recursive and mutually recursive fns. */
export function xalSccScan(stack: unknown, cg: unknown, seen: unknown, active: unknown, candidates: unknown, preorder: unknown, cyclic: unknown): unknown {
  const item = head(stack);
  const rest = tail(stack);
  if ((stack === null)) {
    return cons(seen, cyclic);
  } else if ((item === null)) {
    return xalSccScan(rest, cg, seen, active, candidates, preorder, cyclic);
  } else if (symbolp(item)) {
    if ((!(al_eq(item, caar(candidates))))) {
      return xalSccScan(rest, cg, seen, active, candidates, preorder, cyclic);
    } else if (al_eq(item, caar(active))) {
      return xalSccScan(rest, cg, mapPut(seen, item, sym("done")), tail(active), tail(candidates), preorder, (al_truthy(member(item, (cg.get(item) ?? null))) ? mapPut(cyclic, item, sym("self")) : cyclic));
    } else {
      const closed = xalSccClose(active, item, seen, cyclic);
      return xalSccScan(rest, cg, al_at(closed, 1n), al_at(closed, 0n), tail(candidates), preorder, al_at(closed, 2n));
    }
  } else {
    const fn = head(item);
    const pending = ((tail(item) === null) ? rest : cons(tail(item), rest));
    const index = (seen.get(fn) ?? null);
    if (numberp(index)) {
      return xalSccScan(pending, cg, seen, active, xalSccTrim(candidates, index), preorder, cyclic);
    } else if ((index === null)) {
      const outgoing = (cg.get(fn) ?? null);
      if ((outgoing === null)) {
        return xalSccScan(pending, cg, seen, active, candidates, preorder, cyclic);
      } else {
        const entry = cons(fn, preorder);
        return xalSccScan(cons(outgoing, cons(fn, pending)), cg, mapPut(seen, fn, preorder), cons(entry, active), cons(entry, candidates), al_wrap((preorder + 1n)), cyclic);
      }
    } else {
      return xalSccScan(pending, cg, seen, active, candidates, preorder, cyclic);
    }
  }
}

/** A root whose callees are all leaves cannot be in a component with a cycle. */
export function xalSccNonterminalEdgeP(edges: unknown, cg: unknown): unknown {
  return (
    (!(edges === null))
      ? (cg.has(head(edges)) ? true : xalSccNonterminalEdgeP(tail(edges), cg))
      : null
  );
}

/** Launches Gabow SCC scans from each unvisited function that has at least one non-leaf callee. */
export function xalFindCyclesLoop(defuns: unknown, cg: unknown, seen: unknown, cyclic: unknown): unknown {
  if ((defuns === null)) {
    return cyclic;
  } else {
    const fn = al_at(head(defuns), 0n);
    const outgoing = (cg.get(fn) ?? null);
    if (((!seen.has(fn)) && al_truthy(xalSccNonterminalEdgeP(outgoing, cg)))) {
      const entry = cons(fn, 1n);
      const scan = xalSccScan([outgoing, fn], cg, mapPut(seen, fn, 1n), [entry], [entry], 2n, cyclic);
      return xalFindCyclesLoop(tail(defuns), cg, head(scan), tail(scan));
    } else {
      return xalFindCyclesLoop(tail(defuns), cg, seen, cyclic);
    }
  }
}

/** Computes the map of all self-recursive and mutually recursive functions requiring termination fuel or wf. */
export function xalFindCycles(defuns: unknown, cg: unknown): unknown {
  return xalFindCyclesLoop(defuns, cg, new Map(), new Map());
}

/** Add a caller to each callee's reverse edge list, used only when a recursive component exists. */
// local
function xalAddCaller(deps: XalSymlist, caller: string, rev: XalSymlistumap): XalSymlistumap {
  if ((deps === null)) {
    return rev;
  } else {
    const callee = head(deps);
    const callers = (rev.get(callee) ?? null);
    return xalAddCaller(tail(deps), caller, mapPut(rev, callee, cons(caller, callers)));
  }
}

/** Reverse the call graph so needs-fuel reaches callers without rescanning unrelated definitions. */
// local
function xalReverseCallgraph(fns: XalSymlist, cg: unknown, rev: XalSymlistumap): XalSymlistumap {
  if ((fns === null)) {
    return rev;
  } else {
    const caller = head(fns);
    return xalReverseCallgraph(tail(fns), cg, xalAddCaller((cg.get(caller) ?? null), caller, rev));
  }
}

/** Seed a reachability worklist with the neighbors of already-marked recursive definitions. */
// local
function xalFuelSeed(roots: XalSymlist, edges: unknown, work: XalSymlist): XalSymlist {
  if ((roots === null)) {
    return work;
  } else {
    return xalFuelSeed(tail(roots), edges, xalRevAppend((edges.get(head(roots)) ?? null), work));
  }
}

/** Visit each reached definition once; a non-nil domain limits the walk to fuel-taking functions. */
// local
function xalFuelReach(work: XalSymlist, edges: unknown, domain: unknown, marked: unknown): unknown {
  if ((work === null)) {
    return marked;
  } else {
    const name = head(work);
    const rest = tail(work);
    if ((marked.has(name) || ((!(domain === null)) && (!domain.has(name))))) {
      return xalFuelReach(rest, edges, domain, marked);
    } else {
      return xalFuelReach(xalRevAppend((edges.get(name) ?? null), rest), edges, domain, mapPut(marked, name, true));
    }
  }
}

/**
 * Partition defuns:
 *  1) pure-nonfuel: not in nf (emitted in topological order, NO fuel arg)
 *  2) mutual-fuel: in cyc-map OR (in nf and called by some mutual-fuel fn)
 *  3) wrapper-fuel: in nf and not in mutual-fuel (emitted after mutual block)
 * Compute both fuel closures without changing function emission order or the SCC classification.
 */
// local
function xalFuelClosures(cg: unknown, cyc: unknown): unknown {
  if ((al_len(cyc) === 0n)) {
    return [cyc, cyc];
  } else {
    const roots = mapKeys(cyc);
    const rev = xalReverseCallgraph(mapKeys(cg), cg, new Map());
    const nf = xalFuelReach(xalFuelSeed(roots, rev, null), rev, null, cyc);
    const mut = xalFuelReach(xalFuelSeed(roots, cg, null), cg, nf, cyc);
    return [nf, mut];
  }
}

/**
 * Topological sort for acyclic subsets of defuns
 * Checks whether all tracked dependencies of a function or type have already been emitted.
 */
export function xalDepsReadyP<K, V>(deps: readonly K[], allowed: ReadonlyMap<K, V>, emitted: ReadonlyMap<K, V>): boolean {
  if ((deps === null)) {
    return true;
  } else {
    const d = head(deps);
    if ((allowed.has(d) && (!emitted.has(d)))) {
      return null;
    } else {
      return xalDepsReadyP(tail(deps), allowed, emitted);
    }
  }
}

/** Selects the first remaining function whose in-subset callees are already emitted, preserving source order. */
export function xalTopoPick(rem: unknown, allowed: unknown, emitted: unknown, cg: unknown, skipped: unknown): unknown {
  if ((rem === null)) {
    return cons(null, reverse(skipped));
  } else {
    const d = head(rem);
    const nm = al_at(d, 0n);
    if (al_truthy(xalDepsReadyP((cg.get(nm) ?? null), allowed, emitted))) {
      return cons(d, xalAppendFast(reverse(skipped), tail(rem)));
    } else {
      return xalTopoPick(tail(rem), allowed, emitted, cg, cons(d, skipped));
    }
  }
}

/** Repeatedly picks ready definitions to topologically sort an acyclic subset of functions. */
export function xalTopoSortLoop(rem: unknown, allowed: unknown, emitted: unknown, cg: unknown, acc: unknown): unknown {
  if ((rem === null)) {
    return reverse(acc);
  } else {
    const d0 = head(rem);
    const nm0 = al_at(d0, 0n);
    if (al_truthy(xalDepsReadyP((cg.get(nm0) ?? null), allowed, emitted))) {
      return xalTopoSortLoop(tail(rem), allowed, mapPut(emitted, nm0, true), cg, cons(d0, acc));
    } else {
      const pick = xalTopoPick(tail(rem), allowed, emitted, cg, [d0]);
      if ((head(pick) === null)) {
        return xalAppendFast(reverse(acc), rem);
      } else {
        const d = head(pick);
        const nm = al_at(d, 0n);
        return xalTopoSortLoop(tail(pick), allowed, mapPut(emitted, nm, true), cg, cons(d, acc));
      }
    }
  }
}

/** Indexes the names of a defun subset into a fast membership map for topological sorting. */
export function xalBuildAllowedMap(defuns: readonly unknown[], m: XalSymuset): XalSymuset {
  if ((defuns === null)) {
    return m;
  } else {
    return xalBuildAllowedMap(tail(defuns), mapPut(m, al_at(head(defuns), 0n), true));
  }
}

/** Emits an acyclic list of functions in callee-before-caller order required by Lean 4. */
export function xalTopoSort(defuns: unknown, cg: unknown): unknown {
  return xalTopoSortLoop(defuns, xalBuildAllowedMap(defuns, new Map()), new Map(), cg, null);
}

/**
 * Type Declaration Validation (duplicate variant / type names) & Dependency Topo-Sort
 * Rejects duplicate constructor names across `data` declarations to prevent ambiguous tag/pattern lowering.
 */
export function xalCheckDupVariantsInVs(tname: unknown, vs: unknown, seen: unknown): unknown {
  if ((vs === null)) {
    return cons(true, seen);
  } else {
    const vn = al_at(head(vs), 0n);
    if (seen.has(vn)) {
      return cons(
        null,
        ("duplicate data variant '" + al_str(vn) + "' in data " + al_str(tname) + " (already declared in " + al_str((seen.get(vn) ?? null)) + ")")
      );
    } else {
      return xalCheckDupVariantsInVs(tname, tail(vs), mapPut(seen, vn, tname));
    }
  }
}

/** Validates that all struct/data type names and ADT constructor names are globally unique. */
export function xalCheckDupTdeclsLoop(tdecls: unknown, seenTypes: unknown, seenVariants: unknown): unknown {
  if ((tdecls === null)) {
    return cons(true, null);
  } else {
    const td = head(tdecls);
    const kind = head(td);
    const rec = tail(td);
    const tname = al_at(rec, 0n);
    if (seenTypes.has(tname)) {
      return cons(null, ("duplicate type declaration: " + al_str(tname)));
    } else {
      const st2 = mapPut(seenTypes, tname, true);
      if (al_eq(kind, sym("data"))) {
        return xalLetOk(
          (vr(xalCheckDupVariantsInVs(tname, al_at(rec, 1n), seenVariants)))(),
          xalCheckDupTdeclsLoop(tail(tdecls), st2, vr)
        );
      } else {
        return xalCheckDupTdeclsLoop(tail(tdecls), st2, seenVariants);
      }
    }
  }
}

/** Extracts the declared type name from a tagged `(struct . rec)` or `(data . rec)` declaration. */
export function xalTdeclName(td: unknown): unknown {
  return al_at(tail(td), 0n);
}

/** Maps every declared struct/data type name to t for type-dependency resolution. */
export function xalBuildTdeclNameMap(tdecls: readonly unknown[], m: XalSymuset): XalSymuset {
  if ((tdecls === null)) {
    return m;
  } else {
    return xalBuildTdeclNameMap(tail(tdecls), mapPut(m, xalTdeclName(head(tdecls)), true));
  }
}

/** Collects non-self references to user-declared types inside a single type expression. */
export function xalCollectTyDeps(ty: unknown, selfName: unknown, tmap: unknown, acc: unknown): unknown {
  if (symbolp(ty)) {
    if (((!(al_eq(ty, selfName))) && tmap.has(ty))) {
      return xalAddUniq(ty, acc);
    } else {
      return acc;
    }
  } else if ((pairp(ty) && al_truthy(xalProperListP(ty)))) {
    return xalCollectTylistDeps(ty, selfName, tmap, acc);
  } else {
    return acc;
  }
}

/** Collects user-type dependencies across a list of field or argument type expressions. */
export function xalCollectTylistDeps(tys: unknown, selfName: unknown, tmap: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return acc;
  } else {
    return xalCollectTylistDeps(tail(tys), selfName, tmap, xalCollectTyDeps(head(tys), selfName, tmap, acc));
  }
}

/** Collects user-type dependencies referenced across all variants of a `data` declaration. */
export function xalCollectVariantsDeps(vs: unknown, selfName: unknown, tmap: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return acc;
  } else {
    return xalCollectVariantsDeps(tail(vs), selfName, tmap, xalCollectTylistDeps(al_at(head(vs), 2n), selfName, tmap, acc));
  }
}

/** Constructs the dependency graph among user-declared struct and data types for emission ordering. */
export function xalBuildTdeclDeps(tdecls: readonly unknown[], tmap: XalSymset, depmap: XalSymlistumap): XalSymlistumap {
  if ((tdecls === null)) {
    return depmap;
  } else {
    const td = head(tdecls);
    const kind = head(td);
    const rec = tail(td);
    const tn = al_at(rec, 0n);
    const deps = (
      al_eq(kind, sym("data"))
        ? xalCollectVariantsDeps(al_at(rec, 1n), tn, tmap, null)
        : xalCollectTylistDeps(al_at(rec, 2n), tn, tmap, null)
    );
    return xalBuildTdeclDeps(tail(tdecls), tmap, mapPut(depmap, tn, deps));
  }
}

/** Picks the next struct/data declaration whose referenced user types have already been emitted. */
export function xalTdeclTopoPick(rem: unknown, allowed: unknown, emitted: unknown, depmap: unknown, skipped: unknown): unknown {
  if ((rem === null)) {
    return cons(null, reverse(skipped));
  } else {
    const td = head(rem);
    const tn = xalTdeclName(td);
    if (al_truthy(xalDepsReadyP((depmap.get(tn) ?? null), allowed, emitted))) {
      return cons(td, xalAppendFast(reverse(skipped), tail(rem)));
    } else {
      return xalTdeclTopoPick(tail(rem), allowed, emitted, depmap, cons(td, skipped));
    }
  }
}

/** Topologically sorts type declarations and fails closed on cyclic mutual type dependencies. */
export function xalTdeclTopoSortLoop(rem: unknown, allowed: unknown, emitted: unknown, depmap: unknown, acc: unknown): unknown {
  if ((rem === null)) {
    return cons(true, reverse(acc));
  } else {
    const pick = xalTdeclTopoPick(rem, allowed, emitted, depmap, null);
    if ((head(pick) === null)) {
      return cons(null, ("cyclic type dependency involving: " + al_str(xalTdeclName(head(rem)))));
    } else {
      const td = head(pick);
      const tn = xalTdeclName(td);
      return xalTdeclTopoSortLoop(tail(pick), allowed, mapPut(emitted, tn, true), depmap, cons(td, acc));
    }
  }
}

/** Orders struct and data declarations so Lean sees every referenced type before its dependents. */
export function xalTopoSortTdecls(tdecls: unknown): unknown {
  const tmap = xalBuildTdeclNameMap(tdecls, new Map());
  const depmap = xalBuildTdeclDeps(tdecls, tmap, new Map());
  return xalTdeclTopoSortLoop(tdecls, tmap, new Map(), depmap, null);
}

/**
 * Pure-Int Expression Detector (for optional unboxed Int -> Int sibling emission)
 * Returns the 61-bit fixnum wrap modulus 2^61 computed via bigints to avoid fixnum overflow.
 */
export function xalFxModConst(): unknown {
  return ((1048576n * 1048576n) * 2097152n);
}

/** Returns the signed 61-bit fixnum half-range 2^60. */
export function xalFxHalfConst(): unknown {
  return ((1048576n * 1048576n) * 1048576n);
}

/** Recognizes division and modulo operators that require nonzero divisors for total Int companions. */
export function xalDivOpP(op: unknown): unknown {
  switch (op) {
    case sym("/"):
    {
      return true;
    }
    case sym("mod"):
    {
      return true;
    }
    case sym("fx/"):
    {
      return true;
    }
    case sym("fxmod"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Distinguishes fixnum division/modulo (whose divisor wraps mod 2^61) from unbounded division. */
export function xalFxDivOpP(op: unknown): unknown {
  switch (op) {
    case sym("fx/"):
    {
      return true;
    }
    case sym("fxmod"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Tests whether a literal divisor evaluates to zero (including multiples of 2^61 for fixnum ops). */
export function xalZeroLitP(expr: unknown, isFx: unknown): unknown {
  return (
    numberp(expr)
      ? (al_truthy(isFx) ? al_bool((al_mod(expr, xalFxModConst()) === 0n)) : al_bool((expr === 0n)))
      : null
  );
}

/** Confirms a divisor is a compile-time nonzero integer literal so unboxed Int lowering cannot divide by zero. */
export function xalNonzeroLitP(expr: unknown, isFx: unknown): unknown {
  return (numberp(expr) && al_bool((!(al_truthy(xalZeroLitP(expr, isFx))))));
}

/** Recognizes integer arithmetic/bitwise operators that strictly accept two arguments. */
export function xalIntBinOnlyOpP(op: unknown): unknown {
  switch (op) {
    case sym("/"):
    {
      return true;
    }
    case sym("mod"):
    {
      return true;
    }
    case sym("fx/"):
    {
      return true;
    }
    case sym("fxmod"):
    {
      return true;
    }
    case sym("fxand"):
    {
      return true;
    }
    case sym("fxor"):
    {
      return true;
    }
    case sym("fxxor"):
    {
      return true;
    }
    case sym("fxshl"):
    {
      return true;
    }
    case sym("fxshr"):
    {
      return true;
    }
    case sym("fxmulhi"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Recognizes integer arithmetic and bitwise operators eligible for unboxed Lean `Int` companion emission. */
export function xalIntArithOpP(op: unknown): unknown {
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
    case sym("fx+"):
    {
      return true;
    }
    case sym("fx-"):
    {
      return true;
    }
    case sym("fx*"):
    {
      return true;
    }
    case sym("fx/"):
    {
      return true;
    }
    case sym("fxmod"):
    {
      return true;
    }
    case sym("fxand"):
    {
      return true;
    }
    case sym("fxor"):
    {
      return true;
    }
    case sym("fxxor"):
    {
      return true;
    }
    case sym("fxshl"):
    {
      return true;
    }
    case sym("fxshr"):
    {
      return true;
    }
    case sym("fxmulhi"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Recognizes numeric comparison operators eligible as conditions inside unboxed `Int` expressions. */
export function xalIntCmpOpP(op: unknown): unknown {
  switch (op) {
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
    case sym("fx<"):
    {
      return true;
    }
    case sym("fx>"):
    {
      return true;
    }
    case sym("fx<="):
    {
      return true;
    }
    case sym("fx>="):
    {
      return true;
    }
    case sym("fx="):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Checks whether an `if` test is a binary integer comparison over pure-Int subexpressions. */
export function xalPureIntCondP(expr: unknown, vars: unknown): unknown {
  return (
    pairp(expr)
      ? (
        symbolp(head(expr))
          ? (
            al_truthy(xalIntCmpOpP(head(expr)))
              ? (
                (xalProperListLen(expr) === 3n)
                  ? (al_truthy(xalPureIntExprP(nth(1n, expr), vars)) ? xalPureIntExprP(nth(2n, expr), vars) : null)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Verifies that every argument expression in an integer operator call is pure-Int. */
export function xalPureIntArgsP(args: unknown, vars: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if (al_truthy(xalPureIntExprP(head(args), vars))) {
    return xalPureIntArgsP(tail(args), vars);
  } else {
    return null;
  }
}

/** Checks that all let/let* bindings in a pure-Int function have integer-compatible types and values. */
export function xalPureIntBindsP(binds: unknown, vars: unknown, seqP: unknown): unknown {
  if ((binds === null)) {
    return cons(true, vars);
  } else {
    const b = head(binds);
    const lp = ((pairp(b) && (xalProperListLen(b) === 2n)) ? xalLetLhsParts(head(b)) : null);
    if (((!(lp === null)) &&
      ((al_at(lp, 1n) === null) || al_eq(xalScalarKind(al_at(lp, 2n)), sym("int"))) &&
      al_truthy(xalPureIntExprP(head(tail(b)), vars)))) {
      return xalPureIntBindsP(tail(binds), (al_truthy(seqP) ? cons(al_at(lp, 0n), vars) : vars), seqP);
    } else {
      return cons(null, null);
    }
  }
}

/** Extracts bound variable names from a let binding list to extend the pure-Int variable environment. */
export function xalBindNames(binds: unknown, acc: unknown): unknown {
  if ((binds === null)) {
    return acc;
  } else {
    const b = head(binds);
    const vsym = (pairp(b) ? xalLetLhsSym(head(b)) : null);
    return xalBindNames(tail(binds), ((vsym === null) ? acc : cons(vsym, acc)));
  }
}

/** Decides whether an expression stays strictly within total unboxed `Int` arithmetic for companion emission. */
export function xalPureIntExprP(expr: unknown, vars: unknown): unknown {
  if (numberp(expr)) {
    return true;
  } else if (symbolp(expr)) {
    return al_bool((!(member(expr, vars) === null)));
  } else if ((!pairp(expr))) {
    return null;
  } else if ((!symbolp(head(expr)))) {
    return null;
  } else if ((!al_truthy(xalProperListP(expr)))) {
    return null;
  } else {
    const hd = head(expr);
    const len_2 = xalProperListLen(expr);
    if (al_truthy(xalDivOpP(hd))) {
      return (
        (len_2 === 3n)
          ? (
            al_truthy(xalNonzeroLitP(nth(2n, expr), xalFxDivOpP(hd)))
              ? xalPureIntExprP(nth(1n, expr), vars)
              : null
          )
          : null
      );
    } else if (al_truthy(xalIntBinOnlyOpP(hd))) {
      return ((len_2 === 3n) ? xalPureIntArgsP(tail(expr), vars) : null);
    } else if (al_truthy(xalIntArithOpP(hd))) {
      return ((len_2 >= 2n) ? xalPureIntArgsP(tail(expr), vars) : null);
    } else if ((al_eq(hd, sym("if")) && (len_2 === 4n))) {
      return (
        al_truthy(xalPureIntCondP(nth(1n, expr), vars))
          ? (al_truthy(xalPureIntExprP(nth(2n, expr), vars)) ? xalPureIntExprP(nth(3n, expr), vars) : null)
          : null
      );
    } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let"))) &&
      (len_2 === 3n) &&
      al_truthy(xalProperListP(head(tail(expr)))))) {
      return (
        al_truthy(xalLetBindsNoDupP(head(tail(expr)), new Map()))
          ? (() => {
            const rb = xalPureIntBindsP(head(tail(expr)), vars, null);
            return (
              al_truthy(head(rb))
                ? xalPureIntExprP(nth(2n, expr), xalBindNames(head(tail(expr)), vars))
                : null
            );
          })()
          : null
      );
    } else if ((al_eq(hd, sym("let*")) && (len_2 === 3n) && al_truthy(xalProperListP(head(tail(expr)))))) {
      const rb = xalPureIntBindsP(head(tail(expr)), vars, true);
      return (al_truthy(head(rb)) ? xalPureIntExprP(nth(2n, expr), tail(rb)) : null);
    } else {
      return null;
    }
  }
}

/** Tests whether a function has a single-expression pure-Int body eligible for an unboxed `_int` sibling. */
export function xalDefunPureIntP(d: unknown): unknown {
  const params = al_at(d, 1n);
  const body = al_at(d, 2n);
  return ((xalProperListLen(body) === 1n) ? xalPureIntExprP(head(body), params) : null);
}

/** Identifies Lean 4 reserved words, tactics, and kernel axioms that must be suffixed when sanitizing names. */
export function xalLeanKeywordP(s: unknown): unknown {
  const n = al_len(s);
  if (((n < 2n) || (n > 13n))) {
    return null;
  } else {
    switch (al_at(s, 0n)) {
      case 97n:
      {
        return (
          al_equal(s, "abbrev") ||
          (al_equal(s, "axiom") || (al_equal(s, "at") || (al_equal(s, "as") || al_equal(s, "admit"))))
        );
      }
      case 98n:
      {
        return al_equal(s, "by");
      }
      case 99n:
      {
        return (al_equal(s, "class") || (al_equal(s, "calc") || al_equal(s, "casesOn")));
      }
      case 100n:
      {
        return (al_equal(s, "def") || (al_equal(s, "do") || al_equal(s, "deriving")));
      }
      case 101n:
      {
        return (
          al_equal(s, "end") ||
          (
            al_equal(s, "else") ||
            (
              al_equal(s, "example") ||
              (al_equal(s, "extends") || (al_equal(s, "exists") || al_equal(s, "export")))
            )
          )
        );
      }
      case 102n:
      {
        return (
          al_equal(s, "fun") ||
          (
            al_equal(s, "for") ||
            (
              al_equal(s, "from") ||
              (al_equal(s, "fuel") || (al_equal(s, "false") || al_equal(s, "forall")))
            )
          )
        );
      }
      case 104n:
      {
        return (al_equal(s, "have") || al_equal(s, "hiding"));
      }
      case 105n:
      {
        return (
          al_equal(s, "if") ||
          (
            al_equal(s, "in") ||
            (
              al_equal(s, "import") ||
              (al_equal(s, "inductive") || (al_equal(s, "instance") || al_equal(s, "is")))
            )
          )
        );
      }
      case 108n:
      {
        return (al_equal(s, "let") || al_equal(s, "lemma"));
      }
      case 109n:
      {
        return (al_equal(s, "match") || (al_equal(s, "mutual") || al_equal(s, "macro")));
      }
      case 110n:
      {
        return (al_equal(s, "namespace") || (al_equal(s, "noncomputable") || al_equal(s, "noConfusion")));
      }
      case 111n:
      {
        return (al_equal(s, "open") || (al_equal(s, "opaque") || al_equal(s, "of")));
      }
      case 112n:
      {
        return (
          al_equal(s, "partial") ||
          (al_equal(s, "private") || (al_equal(s, "protected") || al_equal(s, "prop")))
        );
      }
      case 114n:
      {
        return (al_equal(s, "return") || (al_equal(s, "rec") || al_equal(s, "renaming")));
      }
      case 115n:
      {
        return (
          al_equal(s, "structure") ||
          (
            al_equal(s, "section") ||
            (
              al_equal(s, "show") ||
              (
                al_equal(s, "syntax") ||
                (al_equal(s, "set_option") || (al_equal(s, "sorry") || al_equal(s, "sorryAx")))
              )
            )
          )
        );
      }
      case 116n:
      {
        return (
          al_equal(s, "then") ||
          (
            al_equal(s, "theorem") ||
            (al_equal(s, "try") || (al_equal(s, "true") || (al_equal(s, "type") || al_equal(s, "to"))))
          )
        );
      }
      case 117n:
      {
        return (al_equal(s, "universe") || al_equal(s, "using"));
      }
      case 118n:
      {
        return al_equal(s, "variable");
      }
      case 119n:
      {
        return (al_equal(s, "with") || al_equal(s, "where"));
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Checks whether a byte is an ASCII alphanumeric or underscore allowed directly in Lean identifiers. */
export function xalIsIdentChar(c: unknown): unknown {
  return (
    (al_bool((c >= 97n)) && al_bool((c <= 122n))) ||
    (
      (al_bool((c >= 65n)) && al_bool((c <= 90n))) ||
      ((al_bool((c >= 48n)) && al_bool((c <= 57n))) || al_bool((c === 95n)))
    )
  );
}

/** Translates Alien punctuation characters (`-`, `?`, `!`, `+`, etc.) into readable Lean identifier fragments. */
export function xalSanChar(c: unknown): unknown {
  if ((c === 45n)) {
    return "_";
  } else if ((c === 46n)) {
    return "_";
  } else if ((c === 47n)) {
    return "_";
  } else if ((c === 63n)) {
    return "_p";
  } else if ((c === 33n)) {
    return "_bang";
  } else if ((c === 43n)) {
    return "_plus";
  } else if ((c === 42n)) {
    return "_star";
  } else if ((c === 61n)) {
    return "_eq";
  } else if ((c === 60n)) {
    return "_lt";
  } else if ((c === 62n)) {
    return "_gt";
  } else {
    return ("_c" + al_str(c) + "_");
  }
}

/** Sanitizes each byte of a symbol name into a Lean-safe identifier string. */
export function xalSanLoop(s: unknown, i: unknown, n: unknown, start: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    if (((acc === null) && (start === 0n))) {
      return s;
    } else {
      const acc1 = ((start < n) ? cons(al_sub(s, start, n), acc) : acc);
      return bytesConcat(reverse(acc1));
    }
  } else {
    const c = al_at(s, i);
    if (al_truthy(xalIsIdentChar(c))) {
      return xalSanLoop(s, al_wrap((i + 1n)), n, start, acc);
    } else {
      const acc1 = ((i > start) ? cons(al_sub(s, start, i), acc) : acc);
      return xalSanLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(xalSanChar(c), acc1));
    }
  }
}

/** Maps an Alien top-level or type symbol to a Lean 4 identifier while avoiding keywords and reserved prefixes. */
export function xalLeanIdent(sym_2: unknown): unknown {
  const raw = (symbolp(sym_2) ? al_str(sym_2) : sym_2);
  const san = xalSanLoop(raw, 0n, al_len(raw), 0n, null);
  const san1 = ((al_len(san) === 0n) ? "v_empty" : san);
  const c0 = al_at(san1, 0n);
  const san2 = (((c0 >= 48n) && (c0 <= 57n)) ? ("v_" + san1) : san1);
  const san3 = (
    (al_at(san2, 0n) === 95n)
      ? (
        (al_truthy(xalStrStartsWithP(san2, "__xal_")) ||
          al_truthy(xalStrStartsWithP(san2, "_xa_result")) ||
          al_truthy(xalStrStartsWithP(san2, "_h_req")) ||
          al_equal(san2, "_h") ||
          al_equal(san2, "_"))
          ? ("u" + san2)
          : san2
      )
      : san2
  );
  if (al_truthy(xalLeanKeywordP(san3))) {
    return (san3 + "_v");
  } else {
    return san3;
  }
}

/**
 * Encode lexical identifiers injectively in a namespace reserved by
 * xal-lean-ident. A local cannot capture a different local or an emitted helper.
 */
export function xalVarEncodeLoop(raw: unknown, i: unknown, n: unknown, start: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    if (((acc === null) && (start === 0n))) {
      return raw;
    } else {
      const acc1 = ((start < n) ? cons(al_sub(raw, start, n), acc) : acc);
      return bytesConcat(reverse(acc1));
    }
  } else {
    const byte = al_at(raw, i);
    if ((al_truthy(xalIsIdentChar(byte)) && (!(byte === 95n)))) {
      return xalVarEncodeLoop(raw, al_wrap((i + 1n)), n, start, acc);
    } else {
      const acc1 = ((i > start) ? cons(al_sub(raw, start, i), acc) : acc);
      return xalVarEncodeLoop(raw, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(("_" + al_str(byte) + "_"), acc1));
    }
  }
}

/** Encodes a local variable name injectively into the `__xal_var_` namespace so locals cannot clash or shadow helpers. */
export function xalLeanVar(sym_2: unknown): unknown {
  const raw = al_str(sym_2);
  return ("__xal_var_" + xalVarEncodeLoop(raw, 0n, al_len(raw), 0n, null));
}

/** Escapes quotes, backslashes, and control characters for Lean 4 string literals. */
export function xalEscLoop(s: unknown, i: unknown, n: unknown, start: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    if (((acc === null) && (start === 0n))) {
      return s;
    } else {
      const acc1 = ((start < n) ? cons(al_sub(s, start, n), acc) : acc);
      return bytesConcat(reverse(acc1));
    }
  } else {
    const c = al_at(s, i);
    const esc = (() => {
      switch (c) {
        case 34n:
        {
          return "\\\"";
        }
        case 92n:
        {
          return "\\\\";
        }
        case 10n:
        {
          return "\\n";
        }
        case 13n:
        {
          return "\\r";
        }
        case 9n:
        {
          return "\\t";
        }
        default:
        {
          return null;
        }
      }
    })();
    if ((esc === null)) {
      return xalEscLoop(s, al_wrap((i + 1n)), n, start, acc);
    } else {
      const acc1 = ((i > start) ? cons(al_sub(s, start, i), acc) : acc);
      return xalEscLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(esc, acc1));
    }
  }
}

/** Wraps an Alien string in escaped double quotes for Lean 4 source emission. */
export function xalLeanStr(s: unknown): unknown {
  return ("\"" + xalEscLoop(s, 0n, al_len(s), 0n, null) + "\"");
}

/**
 * Injective model tag of a data variant: the length-prefixed type name fixes the type/variant boundary, so
 * (data a_b (c)) and (data a (b_c)) get distinct tags (__data_3:a_b:c vs __data_1:a:b_c).  Only this prefix ever
 * starts a tag; every other AVal.err message is a short fixed word (type, div0, not-fixnum, ...).
 */
export function xalDataTag(ty: unknown, variant: unknown): unknown {
  return ("__data_" + al_str(al_len(al_str(ty))) + ":" + al_str(ty) + ":" + al_str(variant));
}

/** Formats a Lean 4 integer literal, parenthesizing negative numbers to prevent application precedence bugs. */
export function xalLeanInt(n: unknown): unknown {
  if ((n < 0n)) {
    return ("(" + al_str(n) + ")");
  } else {
    return al_str(n);
  }
}

/** Lists wildcard patterns for every `AVal` constructor to auto-generate off-diagonal `decAVal` branches. */
export function xalAvalCtorPats(): unknown {
  return [
    ".nil",
    ".int _",
    ".float _",
    ".str _",
    ".sym _",
    ".pair _ _",
    ".vec _",
    ".rawStruct _ _ _",
    ".i64vec _",
    ".f64vec _",
    ".f32vec _",
    ".i32vec _",
    ".u8vec _",
    ".map _",
    ".err _",
    ".strbuf _"
  ];
}

/** Prebuild the two fixed fragments of each disequality clause, sharing them across the matrix. */
export function xalDecavalFragments(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xalDecavalFragments(tail(ps), cons(cons(("  | " + p + ", "), (p + " => isFalse (by intro h; cases h)\n")), acc));
  }
}

/** Emit the off-diagonal clauses in constructor order, omitting the shared diagonal entry. */
export function xalDecavalOffdiagInner(p1: unknown, all: unknown, acc: unknown): unknown {
  if ((all === null)) {
    return acc;
  } else {
    const p2 = head(all);
    return xalDecavalOffdiagInner(p1, tail(all), (al_eq(p1, p2) ? acc : cons(tail(p2), cons(head(p1), acc))));
  }
}

/** Assemble the complete matrix in one final join to keep Lean branch order stable. */
export function xalDecavalOffdiagLoop(ps: unknown, all: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xalDecavalOffdiagLoop(tail(ps), all, xalDecavalOffdiagInner(head(ps), all, acc));
  }
}

/** Generate every distinct constructor case so `DecidableEq AVal` needs no overlapping catch-all. */
export function xalEmitDecavalOffdiag(): unknown {
  const ps = xalDecavalFragments(xalAvalCtorPats(), null);
  return xalDecavalOffdiagLoop(ps, ps, null);
}

/**
 * Wave-T11 `fixnump` prelude chunk: `t` exactly for an exact integer inside Alien's 61-bit tagged-fixnum range
 * [-2^60, 2^60 - 1], so a wider BigInt, a float and every non-number are nil and a true `fixnump` test soundly
 * narrows an `int` or `num` value into the `i64` domain.
 */
// local
function xalEmitPreludeFix61(): string {
  return bytesConcat(
    [
      "@[simp] def aIsFix61 : AVal -> AVal\n",
      "  | AVal.int n => if decide (-1152921504606846976 ≤ n ∧ n ≤ 1152921504606846975) then aTrue else AVal.nil\n",
      "  | _ => AVal.nil\n"
    ]
  );
}

/** Declare the boxed value type shared by the model and the generated definitions. */
// local
function xalEmitPreludeAval(): string {
  return bytesConcat(
    [
      "set_option linter.unusedVariables false\n",
      "set_option linter.unusedSectionVars false\n\n",
      "inductive AVal where\n",
      "  | nil : AVal\n",
      "  | int : Int -> AVal\n",
      "  | float : UInt64 -> AVal\n",
      "  | str : List UInt8 -> AVal\n",
      "  | sym : String -> AVal\n",
      "  | pair : AVal -> AVal -> AVal\n",
      "  | vec : List AVal -> AVal\n",
      "  | rawStruct : Nat -> String -> List AVal -> AVal\n",
      "  | i64vec : List Int -> AVal\n",
      "  | f64vec : List UInt64 -> AVal\n",
      "  | f32vec : List UInt32 -> AVal\n",
      "  | i32vec : List Int -> AVal\n",
      "  | u8vec : List Int -> AVal\n",
      "  | map : List (AVal × AVal) -> AVal\n",
      "  | err : String -> AVal\n",
      "  | strbuf : List UInt8 -> AVal\n",
      "  deriving Repr, BEq\n\n"
    ]
  );
}

/** Emit structural DecidableEq for AVal separately from runtime value equality. */
// local
function xalEmitPreludeDecidableEquality(): string {
  return bytesConcat(
    [
      "mutual\n",
      "def decAVal : (a b : AVal) -> Decidable (a = b)\n",
      "  | .nil, .nil => isTrue rfl\n",
      "  | .int a, .int b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
      "  | .float a, .float b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
      "  | .str a, .str b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
      "  | .sym a, .sym b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
      "  | .pair a1 a2, .pair b1 b2 =>\n",
      "    match decAVal a1 b1, decAVal a2 b2 with\n",
      "    | isTrue h1, isTrue h2 => isTrue (by subst h1; subst h2; rfl)\n",
      "    | isFalse h1, _ => isFalse (by intro he; cases he; exact h1 rfl)\n",
      "    | _, isFalse h2 => isFalse (by intro he; cases he; exact h2 rfl)\n",
      "  | .vec xs, .vec ys =>\n",
      "    match decAValList xs ys with\n",
      "    | isTrue h => isTrue (by subst h; rfl)\n",
      "    | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
      "  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys =>\n",
      "    if hk : k1 = k2 then\n",
      "      if ht : t1 = t2 then\n",
      "        match decAValList xs ys with\n",
      "        | isTrue h => isTrue (by subst hk; subst ht; subst h; rfl)\n",
      "        | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
      "      else isFalse (by intro he; cases he; exact ht rfl)\n",
      "    else isFalse (by intro he; cases he; exact hk rfl)\n",
      "  | .i64vec xs, .i64vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
      "  | .f64vec xs, .f64vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
      "  | .f32vec xs, .f32vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
      "  | .i32vec xs, .i32vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
      "  | .u8vec xs, .u8vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
      "  | .map xs, .map ys =>\n",
      "    match decAValPairs xs ys with\n",
      "    | isTrue h => isTrue (by subst h; rfl)\n",
      "    | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
      "  | .err a, .err b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
      "  | .strbuf a, .strbuf b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
      xalEmitDecavalOffdiag(),
      "def decAValList : (xs ys : List AVal) -> Decidable (xs = ys)\n",
      "  | [], [] => isTrue rfl\n",
      "  | x :: xs, y :: ys =>\n",
      "    match decAVal x y, decAValList xs ys with\n",
      "    | isTrue h1, isTrue h2 => isTrue (by subst h1; subst h2; rfl)\n",
      "    | isFalse h1, _ => isFalse (by intro he; cases he; exact h1 rfl)\n",
      "    | _, isFalse h2 => isFalse (by intro he; cases he; exact h2 rfl)\n",
      "  | [], _ :: _ | _ :: _, [] => isFalse (by intro h; cases h)\n",
      "def decAValPairs : (xs ys : List (AVal × AVal)) -> Decidable (xs = ys)\n",
      "  | [], [] => isTrue rfl\n",
      "  | (k1, v1) :: xs, (k2, v2) :: ys =>\n",
      "    match decAVal k1 k2, decAVal v1 v2, decAValPairs xs ys with\n",
      "    | isTrue hk, isTrue hv, isTrue hr => isTrue (by subst hk; subst hv; subst hr; rfl)\n",
      "    | isFalse hk, _, _ => isFalse (by intro he; cases he; exact hk rfl)\n",
      "    | _, isFalse hv, _ => isFalse (by intro he; cases he; exact hv rfl)\n",
      "    | _, _, isFalse hr => isFalse (by intro he; cases he; exact hr rfl)\n",
      "  | [], _ :: _ | _ :: _, [] => isFalse (by intro h; cases h)\n",
      "end\n\n",
      "instance : DecidableEq AVal := decAVal\n\n"
    ]
  );
}

/** Declare the abstract interpreter for unmodelled values and the basic truth predicates. */
// local
function xalEmitPreludeInterpretation(): string {
  return bytesConcat(
    [
      "instance : Inhabited AVal := ⟨AVal.nil⟩\n",
      "-- Unspecified operations take an explicit interpretation, with no global instance or default result.\n",
      "class AValModel where\n",
      "  unmodelled : String -> AVal -> AVal\n",
      "  isPid : AVal -> Bool\n",
      "  isUnmodelledTag : String -> AVal -> Bool\n\n",
      "variable [AValModel]\n\n",
      "def aUnmodelled (tag : String) (v : AVal) : AVal := AValModel.unmodelled tag v\n\n",
      "-- Arithmetic over two UNVALIDATED ints could operate on floats at runtime; leave its result unspecified.\n",
      "def aUtdInt (op : String) (a b : Int) : Int :=\n",
      "  match aUnmodelled op (AVal.pair (AVal.int a) (AVal.int b)) with\n",
      "  | AVal.int n => n\n",
      "  | _ => 0\n\n",
      "abbrev aTrue : AVal := AVal.sym \"t\"\n",
      "@[simp] def aBool (b : Bool) : AVal := if b then aTrue else AVal.nil\n",
      "@[simp] def aTruth : AVal -> Bool | AVal.nil => false | _ => true\n",
      "@[simp] def aIsErr : AVal -> Bool | AVal.err _ => true | _ => false\n",
      "@[simp] theorem aTruth_aBool (b : Bool) : aTruth (aBool b) = b := by cases b <;> rfl\n\n"
    ]
  );
}

/** Emit exact arithmetic, wrapped fixnum operations, and scalar comparisons. */
// local
function xalEmitPreludeNumbers(): string {
  return bytesConcat(
    [
      "@[simp] def aAdd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a + b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a + Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
      "@[simp] def aSub : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a - b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a - Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
      "@[simp] def aMul : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a * b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a * Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
      "@[simp] def aDiv : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if b == 0 then AVal.err \"div0\" else AVal.int (Int.fdiv a b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a / Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
      "@[simp] def aMod : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if b == 0 then AVal.err \"div0\" else AVal.int (Int.fmod a b) | _, _ => AVal.err \"type\"\n",
      "abbrev aFxModVal : Int := 2305843009213693952\n",
      "abbrev aFxHalf   : Int := 1152921504606846976\n",
      "@[simp] def aIsFix (n : Int) : Bool := decide (n >= -aFxHalf ∧ n < aFxHalf)\n",
      "@[simp] def aFxWrap (n : Int) : Int :=\n",
      "  let m := Int.emod n aFxModVal\n",
      "  if m >= aFxHalf then m - aFxModVal else m\n",
      "@[simp] def aFxAddInt (a b : Int) : Int := aFxWrap (aFxWrap a + aFxWrap b)\n",
      "@[simp] def aFxSubInt (a b : Int) : Int := aFxWrap (aFxWrap a - aFxWrap b)\n",
      "@[simp] def aFxMulInt (a b : Int) : Int := aFxWrap (aFxWrap a * aFxWrap b)\n",
      "-- rt_b_fxmulhi: floor(a * b / 2^60) of the exact product, wrapped like fx* (only -2^60 * -2^60 wraps).\n",
      "@[simp] def aFxMulHiInt (a b : Int) : Int := aFxWrap (Int.fdiv (aFxWrap a * aFxWrap b) aFxHalf)\n",
      "@[simp] def aFxDivInt (a b : Int) : Int :=\n",
      "  let b' := aFxWrap b\n",
      "  if b' == 0 then 0 else aFxWrap (Int.fdiv (aFxWrap a) b')\n",
      "private theorem aFxWrap_of_bounds {n : Int} (h1 : -aFxHalf ≤ n) (h2 : n < aFxHalf) : aFxWrap n = n := by\n",
      "  simp only [aFxWrap, aFxModVal, aFxHalf] at *\n",
      "  by_cases hn : 0 ≤ n\n",
      "  · have hm : Int.emod n 2305843009213693952 = n := Int.emod_eq_of_lt hn (by omega)\n",
      "    rw [hm]; split <;> omega\n",
      "  · have hm : Int.emod n 2305843009213693952 = n + 2305843009213693952 := by\n",
      "      have h1 : Int.emod (n + 2305843009213693952) 2305843009213693952 = Int.emod n 2305843009213693952 :=\n",
      "        Int.add_emod_right n 2305843009213693952\n",
      "      rw [← h1]; exact Int.emod_eq_of_lt (by omega) (by omega)\n",
      "    rw [hm]; split <;> omega\n",
      "private theorem aFxWrap_bound_lo (n : Int) : -aFxHalf ≤ aFxWrap n := by\n",
      "  simp only [aFxWrap, aFxModVal, aFxHalf]\n",
      "  have h0 : 0 ≤ Int.emod n 2305843009213693952 := Int.emod_nonneg n (by omega)\n",
      "  have h1 : Int.emod n 2305843009213693952 < 2305843009213693952 := Int.emod_lt_of_pos n (by omega)\n",
      "  split <;> omega\n",
      "private theorem aFxWrap_bound_hi (n : Int) : aFxWrap n < aFxHalf := by\n",
      "  simp only [aFxWrap, aFxModVal, aFxHalf]\n",
      "  have h0 : 0 ≤ Int.emod n 2305843009213693952 := Int.emod_nonneg n (by omega)\n",
      "  have h1 : Int.emod n 2305843009213693952 < 2305843009213693952 := Int.emod_lt_of_pos n (by omega)\n",
      "  split <;> omega\n",
      "private theorem aFxWrap_idem (n : Int) : aFxWrap (aFxWrap n) = aFxWrap n :=\n",
      "  aFxWrap_of_bounds (aFxWrap_bound_lo n) (aFxWrap_bound_hi n)\n",
      "private theorem aFxWrap_aFxAddInt (a b : Int) : aFxWrap (aFxAddInt a b) = aFxAddInt a b := aFxWrap_idem _\n",
      "private theorem aFxWrap_aFxSubInt (a b : Int) : aFxWrap (aFxSubInt a b) = aFxSubInt a b := aFxWrap_idem _\n",
      "private theorem aFxWrap_aFxMulInt (a b : Int) : aFxWrap (aFxMulInt a b) = aFxMulInt a b := aFxWrap_idem _\n",
      "private theorem aFxWrap_aFxDivInt (a b : Int) : aFxWrap (aFxDivInt a b) = aFxDivInt a b := by\n",
      "  simp only [aFxDivInt]; split\n",
      "  · exact aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
      "  · exact aFxWrap_idem _\n",
      "private theorem aFxMulInt_of_small {a b : Int} (ha0 : -1000000000 ≤ a) (ha1 : a ≤ 1000000000) (hb0 : -1000000000 ≤ b) (hb1 : b ≤ 1000000000) : aFxMulInt a b = a * b := by\n",
      "  have hwa : aFxWrap a = a := aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
      "  have hwb : aFxWrap b = b := aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
      "  have h1 : 0 ≤ (1000000000 + a) * (1000000000 - b) := Int.mul_nonneg (by omega) (by omega)\n",
      "  have h2 : 0 ≤ (1000000000 - a) * (1000000000 + b) := Int.mul_nonneg (by omega) (by omega)\n",
      "  have h3 : (1000000000 + a) * (1000000000 - b) + (1000000000 - a) * (1000000000 + b) = 2000000000000000000 - 2 * (a * b) := by grind\n",
      "  have h4 : 0 ≤ (1000000000 + a) * (1000000000 + b) := Int.mul_nonneg (by omega) (by omega)\n",
      "  have h5 : 0 ≤ (1000000000 - a) * (1000000000 - b) := Int.mul_nonneg (by omega) (by omega)\n",
      "  have h6 : (1000000000 + a) * (1000000000 + b) + (1000000000 - a) * (1000000000 - b) = 2000000000000000000 + 2 * (a * b) := by grind\n",
      "  have hp1 : -aFxHalf ≤ a * b := by simp only [aFxHalf]; omega\n",
      "  have hp2 : a * b < aFxHalf := by simp only [aFxHalf]; omega\n",
      "  simp only [aFxMulInt, hwa, hwb, aFxWrap_of_bounds hp1 hp2]\n",
      "@[simp] def aFxModInt (a b : Int) : Int :=\n",
      "  let b' := aFxWrap b\n",
      "  if b' == 0 then 0 else aFxWrap (Int.fmod (aFxWrap a) b')\n",
      "@[simp] def aFxAndInt (a b : Int) : Int :=\n",
      "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat &&& (Int.emod b aFxModVal).toNat))\n",
      "@[simp] def aFxOrInt (a b : Int) : Int :=\n",
      "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat ||| (Int.emod b aFxModVal).toNat))\n",
      "@[simp] def aFxXorInt (a b : Int) : Int :=\n",
      "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat ^^^ (Int.emod b aFxModVal).toNat))\n",
      "@[simp] def aFxShlInt (a b : Int) : Int :=\n",
      "  let s := (Int.emod (aFxWrap b) 64).toNat\n",
      "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat <<< s))\n",
      "@[simp] def aFxShrInt (a b : Int) : Int :=\n",
      "  let s := (Int.emod (aFxWrap b) 64).toNat\n",
      "  aFxWrap (Int.fdiv (aFxWrap a) ((2 : Int) ^ s))\n",
      "@[simp] def aFxAdd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxAddInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aFxSub : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxSubInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aFxMul : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxMulInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aFxMulHi : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxMulHiInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aFxDiv : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if !(aIsFix a && aIsFix b) then AVal.err \"not-fixnum\" else if b == 0 then AVal.err \"div0\" else AVal.int (aFxWrap (Int.fdiv a b)) | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aFxMod : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if !(aIsFix a && aIsFix b) then AVal.err \"not-fixnum\" else if b == 0 then AVal.err \"div0\" else AVal.int (aFxWrap (Int.fmod a b)) | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aFxAnd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxAndInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aFxOr  : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxOrInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aFxXor : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxXorInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aFxShl : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxShlInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aFxShr : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxShrInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aFxShlLit : AVal -> Int -> AVal | AVal.int a, k => if aIsFix a then AVal.int (aFxShlInt a k) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aFxShrLit : AVal -> Int -> AVal | AVal.int a, k => if aIsFix a then AVal.int (aFxShrInt a k) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aLt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a < b)) | AVal.float a, AVal.float b => aBool (Float.ofBits a < Float.ofBits b) | _, _ => AVal.err \"type\"\n",
      "@[simp] def aGt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a > b)) | AVal.float a, AVal.float b => aBool (Float.ofBits b < Float.ofBits a) | _, _ => AVal.err \"type\"\n",
      "@[simp] def aLe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a <= b)) | _, _ => AVal.err \"type\"\n",
      "@[simp] def aGe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a >= b)) | _, _ => AVal.err \"type\"\n",
      "@[simp] def aNumEq : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a = b)) | AVal.float a, AVal.float b => aBool (Float.ofBits a == Float.ofBits b) | _, _ => AVal.err \"type\"\n",
      "@[simp] def aFxLt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a < b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aFxGt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a > b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aFxLe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a <= b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aFxGe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a >= b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aFxEq : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a = b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
      "@[simp] def aEq : AVal -> AVal -> AVal\n",
      "  | AVal.nil, AVal.nil => aTrue\n",
      "  | AVal.sym a, AVal.sym b => aBool (decide (a = b))\n",
      "  | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a = b)) else if aIsFix a || aIsFix b then AVal.nil else AVal.err \"eq-bigint\"\n",
      "  | AVal.nil, _ | _, AVal.nil | AVal.sym _, _ | _, AVal.sym _ => AVal.nil\n",
      "  | AVal.int a, _ => if aIsFix a then AVal.nil else AVal.err \"eq-bigint\"\n",
      "  | _, AVal.int b => if aIsFix b then AVal.nil else AVal.err \"eq-bigint\"\n",
      "  | _, _ => AVal.err \"eq-heap\"\n"
    ]
  );
}

/** Emit recursive value equality and the NaN scans used by equality and map operations. */
// local
function xalEmitPreludeValueEquality(): string {
  return bytesConcat(
    [
      "@[simp] def aPairListAny (p : AVal × AVal -> Bool) : List (AVal × AVal) -> Bool\n",
      "  | [] => false\n",
      "  | hd :: tl => p hd || aPairListAny p tl\n",
      "@[simp] def aPairListAll (p : AVal × AVal -> Bool) : List (AVal × AVal) -> Bool\n",
      "  | [] => true\n",
      "  | hd :: tl => p hd && aPairListAll p tl\n",
      "@[simp] def aF64ListEq : List UInt64 -> List UInt64 -> Bool\n",
      "  | [], [] => true\n",
      "  | x :: xs, y :: ys => (Float.ofBits x == Float.ofBits y) && aF64ListEq xs ys\n",
      "  | _, _ => false\n",
      "@[simp] def aF32ListEq : List UInt32 -> List UInt32 -> Bool\n",
      "  | [], [] => true\n",
      "  | x :: xs, y :: ys => ((Float32.ofBits x).toFloat == (Float32.ofBits y).toFloat) && aF32ListEq xs ys\n",
      "  | _, _ => false\n",
      "mutual\n",
      "@[simp] def aValEq : AVal -> AVal -> Bool\n",
      "  | .nil, .nil => true\n",
      "  | .int a, .int b => decide (a = b)\n",
      "  | .float a, .float b => Float.ofBits a == Float.ofBits b\n",
      "  | .str a, .str b => decide (a = b)\n",
      "  | .sym a, .sym b => decide (a = b)\n",
      "  | .pair a1 a2, .pair b1 b2 => aValEq a1 b1 && aValEq a2 b2\n",
      "  | .vec xs, .vec ys => aValListEq xs ys\n",
      "  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys => decide (k1 = k2 ∧ t1 = t2) && aValListEq xs ys\n",
      "  | .rawStruct _ t xs, .vec (.sym t' :: ys) => decide (t = t') && aValListEq xs ys\n",
      "  | .vec (.sym t' :: xs), .rawStruct _ t ys => decide (t' = t) && aValListEq xs ys\n",
      "  | .i64vec xs, .i64vec ys => decide (xs = ys)\n",
      "  | .f64vec xs, .f64vec ys => aF64ListEq xs ys\n",
      "  | .f32vec xs, .f32vec ys => aF32ListEq xs ys\n",
      "  | .i32vec xs, .i32vec ys => decide (xs = ys)\n",
      "  | .u8vec xs, .u8vec ys => decide (xs = ys)\n",
      "  | .map xs, .map ys => aMapFwdEq xs ys && aPairListAll (fun q => aMapMemEq xs q.1 q.2) ys\n",
      "  | .err a, .err b => decide (a = b)\n",
      "  | _, _ => false\n",
      "@[simp] def aValListEq : List AVal -> List AVal -> Bool\n",
      "  | [], [] => true\n",
      "  | x :: xs, y :: ys => aValEq x y && aValListEq xs ys\n",
      "  | _, _ => false\n",
      "@[simp] def aMapFwdEq : List (AVal × AVal) -> List (AVal × AVal) -> Bool\n",
      "  | [], _ => true\n",
      "  | (k, v) :: rest, ys => aPairListAny (fun q => aValEq k q.1 && aValEq v q.2) ys && aMapFwdEq rest ys\n",
      "@[simp] def aMapMemEq : List (AVal × AVal) -> AVal -> AVal -> Bool\n",
      "  | [], _, _ => false\n",
      "  | (k, v) :: rest, k', v' => (aValEq k k' && aValEq v v') || aMapMemEq rest k' v'\n",
      "end\n",
      "@[simp] def aF64IsNaN (b : UInt64) : Bool :=\n",
      "  ((b &&& (0x7FF0000000000000 : UInt64)) == (0x7FF0000000000000 : UInt64)) &&\n",
      "  ((b &&& (0x000FFFFFFFFFFFFF : UInt64)) != (0 : UInt64))\n",
      "@[simp] def aF32IsNaN (b : UInt32) : Bool :=\n",
      "  ((b &&& (0x7F800000 : UInt32)) == (0x7F800000 : UInt32)) &&\n",
      "  ((b &&& (0x007FFFFF : UInt32)) != (0 : UInt32))\n",
      "@[simp] def aF64ListHasNaN : List UInt64 -> Bool\n",
      "  | [] => false\n",
      "  | x :: xs => aF64IsNaN x || aF64ListHasNaN xs\n",
      "@[simp] def aF32ListHasNaN : List UInt32 -> Bool\n",
      "  | [] => false\n",
      "  | x :: xs => aF32IsNaN x || aF32ListHasNaN xs\n",
      "mutual\n",
      "-- A builder is also opaque here: runtime `equal` on a strbuf is unspecified, so every comparison with one\n",
      "-- (equal, case, assoc, member, map keys) stays model-dependent.\n",
      "@[simp] def aHasNaN : AVal -> Bool\n",
      "  | .float b => aF64IsNaN b\n",
      "  | .strbuf _ => true\n",
      "  | .f64vec xs => aF64ListHasNaN xs\n",
      "  | .f32vec xs => aF32ListHasNaN xs\n",
      "  | .pair a b => aHasNaN a || aHasNaN b\n",
      "  | .vec xs => aHasNaNList xs\n",
      "  | .rawStruct _ _ xs => aHasNaNList xs\n",
      "  | .map xs => aHasNaNPairs xs\n",
      "  | _ => false\n",
      "@[simp] def aHasNaNList : List AVal -> Bool\n",
      "  | [] => false\n",
      "  | x :: xs => aHasNaN x || aHasNaNList xs\n",
      "@[simp] def aHasNaNPairs : List (AVal × AVal) -> Bool\n",
      "  | [] => false\n",
      "  | (k, v) :: xs => aHasNaN k || aHasNaN v || aHasNaNPairs xs\n",
      "end\n"
    ]
  );
}

/** Recognize the length-prefixed marker used for runtime ADT tags. */
// local
function xalEmitPreludeDataTagMarker(): string {
  return bytesConcat(
    [
      "@[simp] def aIsDataTagStr (s : String) : Bool :=\n",
      "  match s.toList with\n",
      "  | '_' :: '_' :: 'd' :: 'a' :: 't' :: 'a' :: '_' :: _ => true\n",
      "  | _ => false\n"
    ]
  );
}

/** Emit guarded equality, pattern matching, and basic pair and predicate operations. */
// local
function xalEmitPreludeMatching(): string {
  return bytesConcat(
    [
      "mutual\n",
      "@[simp] def aHasDataTagIntCmp : AVal -> AVal -> Bool\n",
      "  | .err s, .int _ => aIsDataTagStr s\n",
      "  | .int _, .err s => aIsDataTagStr s\n",
      "  | .pair a1 a2, .pair b1 b2 => aHasDataTagIntCmp a1 b1 || aHasDataTagIntCmp a2 b2\n",
      "  | .vec xs, .vec ys => decide (xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
      "  | .rawStruct _ t xs, .vec (.sym t' :: ys) => decide (t = t' ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
      "  | .vec (.sym t' :: xs), .rawStruct _ t ys => decide (t' = t ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
      "  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys => decide (k1 = k2 ∧ t1 = t2 ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
      "  | .map xs, .map ys => aHasDataTagIntCmpMap xs ys\n",
      "  | _, _ => false\n",
      "@[simp] def aHasDataTagIntCmpList : List AVal -> List AVal -> Bool\n",
      "  | [], [] => false\n",
      "  | x :: xs, y :: ys => aHasDataTagIntCmp x y || aHasDataTagIntCmpList xs ys\n",
      "  | _, _ => false\n",
      "@[simp] def aHasDataTagIntCmpMap : List (AVal × AVal) -> List (AVal × AVal) -> Bool\n",
      "  | [], _ => false\n",
      "  | (k, v) :: rest, ys => aPairListAny (fun q => aHasDataTagIntCmp k q.1 || aHasDataTagIntCmp v q.2) ys || aHasDataTagIntCmpMap rest ys\n",
      "end\n",
      "@[simp] def aEqual (a b : AVal) : AVal :=\n",
      "  if aHasNaN a || aHasNaN b then aUnmodelled \"equal-nan\" (AVal.pair a b)\n",
      "  else if aHasDataTagIntCmp a b then aUnmodelled \"equal-data-tag\" (AVal.pair a b)\n",
      "  else aBool (aValEq a b)\n",
      "-- An undecidable key comparison yields a marker over the scrutinee AND every remaining key: a 1-element list\n",
      "-- keeps the single-key \"case-opaque\" form expected by `alien-fuzz`'s `aCaseHit_int`, while multi-key lists use\n",
      "-- \"case-opaque-list\" over the remaining vector so neither later keys nor a 1-key vector can collide.\n",
      "@[simp] def aCaseHit (sc : AVal) : List AVal -> AVal\n",
      "  | [] => AVal.nil\n",
      "  | [k] =>\n",
      "    if aHasNaN sc || aHasNaN k || aHasDataTagIntCmp sc k then aUnmodelled \"case-opaque\" (AVal.pair sc k)\n",
      "    else if aValEq sc k then aTrue\n",
      "    else AVal.nil\n",
      "  | k :: k2 :: rest =>\n",
      "    if aHasNaN sc || aHasNaN k || aHasDataTagIntCmp sc k then aUnmodelled \"case-opaque-list\" (AVal.pair sc (AVal.vec (k :: k2 :: rest)))\n",
      "    else if aValEq sc k then aTrue\n",
      "    else aCaseHit sc (k2 :: rest)\n",
      "@[simp] def aPatEq (a b : AVal) : Option Bool :=\n",
      "  if aHasNaN a || aHasNaN b || aHasDataTagIntCmp a b then none else some (aValEq a b)\n",
      "@[simp] def aPatAnd : Option Bool -> Option Bool -> Option Bool\n",
      "  | some false, _ => some false\n",
      "  | some true, b => b\n",
      "  | none, some false => some false\n",
      "  | none, _ => none\n",
      "@[simp] def aPatOr : Option Bool -> Option Bool -> Option Bool\n",
      "  | some true, _ => some true\n",
      "  | some false, b => b\n",
      "  | none, _ => none\n",
      "-- Selects a `match` arm from its pattern test: a decided test picks the arm or the fallthrough outright, while\n",
      "-- an undecidable (none) test yields the model-dependent marker u, so BOTH the arm body and the fallthrough stay\n",
      "-- live under `if aTruth ...` and neither side's free variables can be discarded by the model.\n",
      "@[simp] def aPatTake : Option Bool -> AVal -> AVal\n",
      "  | some true, _ => aTrue\n",
      "  | some false, _ => AVal.nil\n",
      "  | none, u => u\n\n",
      "@[simp] def aCons (h t : AVal) : AVal := AVal.pair h t\n",
      "@[simp] def aCar : AVal -> AVal | AVal.pair h _ => h | _ => AVal.nil\n",
      "@[simp] def aListHeadOr : AVal -> AVal -> AVal | AVal.pair h _, _ => h | AVal.nil, d => d | _, _ => AVal.err \"list-head-or\"\n",
      "@[simp] def aCdr : AVal -> AVal | AVal.pair _ t => t | _ => AVal.nil\n",
      "@[simp] def aCadr (x : AVal) : AVal := aCar (aCdr x)\n",
      "@[simp] def aCddr (x : AVal) : AVal := aCdr (aCdr x)\n",
      "@[simp] def aCaar (x : AVal) : AVal := aCar (aCar x)\n",
      "@[simp] def aCdar (x : AVal) : AVal := aCdr (aCar x)\n",
      "@[simp] def aList : List AVal -> AVal | [] => AVal.nil | h :: t => AVal.pair h (aList t)\n",
      "@[simp] def aNull : AVal -> AVal | AVal.nil => aTrue | _ => AVal.nil\n",
      "@[simp] def aNot (x : AVal) : AVal := aBool (!aTruth x)\n",
      "@[simp] def aPairp : AVal -> AVal | AVal.pair _ _ => aTrue | _ => AVal.nil\n",
      "@[simp] def aNumP : AVal -> AVal | AVal.int _ => aTrue | _ => AVal.nil\n",
      xalEmitPreludeFix61(),
      "@[simp] def aSymP : AVal -> AVal | AVal.sym _ => aTrue | _ => AVal.nil\n",
      "@[simp] def aStrP : AVal -> AVal | AVal.str _ => aTrue | _ => AVal.nil\n",
      "@[simp] def aVecP : AVal -> AVal | AVal.vec _ => aTrue | AVal.rawStruct _ _ _ => aTrue | _ => AVal.nil\n",
      "@[simp] def aI64VecP : AVal -> AVal | AVal.i64vec _ => aTrue | _ => AVal.nil\n",
      "@[simp] def aF64VecP : AVal -> AVal | AVal.f64vec _ => aTrue | _ => AVal.nil\n",
      "@[simp] def aF32VecP : AVal -> AVal | AVal.f32vec _ => aTrue | _ => AVal.nil\n",
      "@[simp] def aI32VecP : AVal -> AVal | AVal.i32vec _ => aTrue | _ => AVal.nil\n",
      "@[simp] def aU8VecP : AVal -> AVal | AVal.u8vec _ => aTrue | _ => AVal.nil\n",
      "@[simp] def aMapP : AVal -> AVal | AVal.map _ => aTrue | _ => AVal.nil\n\n"
    ]
  );
}

/** Emit map operations and the disjoint-key rewrite laws in the equality stage. */
// local
function xalEmitPreludeMaps(): string {
  return bytesConcat(
    [
      "-- Keep common scalar keys reducible in kernel computations. Compound keys use native structural equality.\n",
      "@[simp] def aKeyEq : AVal -> AVal -> Bool\n",
      "  | .sym x, .sym y => decide (x = y)\n",
      "  | .str x, .str y => decide (x = y)\n",
      "  | .int x, .int y => decide (x = y)\n",
      "  | .nil, .nil => true\n",
      "  | x, y => aValEq x y\n",
      "@[simp] def aMapEmpty : AVal := AVal.map []\n",
      "@[simp] def aMapAnyDataTagCmp (k : AVal) : List (AVal × AVal) -> Bool\n",
      "  | [] => false\n",
      "  | (k', _) :: rest => aHasDataTagIntCmp k k' || aMapAnyDataTagCmp k rest\n",
      "@[simp] theorem aMapAnyDataTagCmp_sym (s : String) (kvs : List (AVal × AVal)) :\n",
      "    aMapAnyDataTagCmp (AVal.sym s) kvs = false := by\n",
      "  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
      "@[simp] theorem aMapAnyDataTagCmp_str (s : List UInt8) (kvs : List (AVal × AVal)) :\n",
      "    aMapAnyDataTagCmp (AVal.str s) kvs = false := by\n",
      "  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
      "@[simp] theorem aMapAnyDataTagCmp_nil (kvs : List (AVal × AVal)) :\n",
      "    aMapAnyDataTagCmp AVal.nil kvs = false := by\n",
      "  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
      "@[simp] def aMapGetList (k : AVal) : List (AVal × AVal) -> AVal\n",
      "  | [] => AVal.nil\n",
      "  | (k', v') :: rest => if aKeyEq k k' then v' else aMapGetList k rest\n",
      "@[simp] def aMapGet : AVal -> AVal -> AVal\n",
      "  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-get-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-get-data-tag\" (AVal.pair (AVal.map kvs) k) else aMapGetList k kvs\n",
      "  | _, _ => AVal.nil\n",
      "@[simp] def aMapGetOrList (k d : AVal) : List (AVal × AVal) -> AVal\n",
      "  | [] => d\n",
      "  | (k', v') :: rest => if aKeyEq k k' then v' else aMapGetOrList k d rest\n",
      "-- Wave-T15: call-by-value `map-get-or` evaluates all three arguments, so an error in any of them propagates\n",
      "-- even when the key is present (a trapping default is never discarded).\n",
      "@[simp] def aMapGetOr : AVal -> AVal -> AVal -> AVal\n",
      "  | AVal.err e, _, _ => AVal.err e\n",
      "  | _, AVal.err e, _ => AVal.err e\n",
      "  | _, _, AVal.err e => AVal.err e\n",
      "  | AVal.map kvs, k, d => if aHasNaN k then aUnmodelled \"map-get-or-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-get-or-data-tag\" (AVal.pair (AVal.map kvs) k) else aMapGetOrList k d kvs\n",
      "  | _, _, _ => AVal.err \"map-get-or\"\n",
      "@[simp] def aMapRemoveList (k : AVal) : List (AVal × AVal) -> List (AVal × AVal)\n",
      "  | [] => []\n",
      "  | (k', v') :: rest => if aKeyEq k k' then aMapRemoveList k rest else (k', v') :: aMapRemoveList k rest\n",
      "@[simp] def aMapPut : AVal -> AVal -> AVal -> AVal\n",
      "  | AVal.map kvs, k, v => if aHasNaN k then aUnmodelled \"map-put-nan\" (AVal.pair (AVal.map kvs) (AVal.pair k v)) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-put-data-tag\" (AVal.pair (AVal.map kvs) (AVal.pair k v)) else AVal.map ((k, v) :: aMapRemoveList k kvs)\n",
      "  | m, k, v => if aHasNaN k then aUnmodelled \"map-put-nan\" (AVal.pair m (AVal.pair k v)) else AVal.map [(k, v)]\n",
      "@[simp] def aMapHasList (k : AVal) : List (AVal × AVal) -> Bool\n",
      "  | [] => false\n",
      "  | (k', _) :: rest => if aKeyEq k k' then true else aMapHasList k rest\n",
      "@[simp] def aMapHas : AVal -> AVal -> AVal\n",
      "  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-has-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-has-data-tag\" (AVal.pair (AVal.map kvs) k) else aBool (aMapHasList k kvs)\n",
      "  | _, _ => AVal.nil\n",
      "@[simp] def aMapDel : AVal -> AVal -> AVal\n",
      "  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-del-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-del-data-tag\" (AVal.pair (AVal.map kvs) k) else AVal.map (aMapRemoveList k kvs)\n",
      "  | _, _ => AVal.map []\n",
      "@[simp] def aMapLen : AVal -> AVal | AVal.map kvs => AVal.int kvs.length | _ => AVal.nil\n",
      "-- Wave-T15 record predicates: boolean presence, no duplicate keys, and the entry count as a Nat.\n",
      "@[simp] def aMapHasB : AVal -> AVal -> Bool | AVal.map kvs, k => aMapHasList k kvs | _, _ => false\n",
      "@[simp] def aMapNoDupList : List (AVal × AVal) -> Bool\n",
      "  | [] => true\n",
      "  | (k, _) :: rest => !(aMapHasList k rest) && aMapNoDupList rest\n",
      "@[simp] def aMapNoDup : AVal -> Bool | AVal.map kvs => aMapNoDupList kvs | _ => false\n",
      "@[simp] def aMapLenN : AVal -> Nat | AVal.map kvs => kvs.length | _ => 0\n",
      "-- Distinct key classes share no matching stored key.\n",
      "def aKeysDisjoint (k1 k2 : AVal) : Prop :=\n",
      "  aKeyEq k2 k1 = false ∧ ∀ key, aKeyEq k1 key = true → aKeyEq k2 key = false\n",
      "@[simp] theorem aMapGetList_remove_ne (k1 k2 : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
      "    aMapGetList k2 (aMapRemoveList k1 kvs) = aMapGetList k2 kvs := by\n",
      "  induction kvs with\n",
      "  | nil => rfl\n",
      "  | cons hd tl ih =>\n",
      "    obtain ⟨k, v⟩ := hd\n",
      "    cases hk : aKeyEq k1 k with\n",
      "    | false => simp [-aKeyEq, aMapGetList, aMapRemoveList, hk, ih]\n",
      "    | true => simp [-aKeyEq, aMapGetList, aMapRemoveList, hk, h.2 k hk, ih]\n",
      "@[simp] theorem aMapGetOrList_remove_ne (k1 k2 d : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
      "    aMapGetOrList k2 d (aMapRemoveList k1 kvs) = aMapGetOrList k2 d kvs := by\n",
      "  induction kvs with\n",
      "  | nil => rfl\n",
      "  | cons hd tl ih =>\n",
      "    obtain ⟨k, v⟩ := hd\n",
      "    cases hk : aKeyEq k1 k with\n",
      "    | false => simp [-aKeyEq, aMapGetOrList, aMapRemoveList, hk, ih]\n",
      "    | true => simp [-aKeyEq, aMapGetOrList, aMapRemoveList, hk, h.2 k hk, ih]\n",
      "@[simp] theorem aMapHasList_remove_ne (k1 k2 : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
      "    aMapHasList k2 (aMapRemoveList k1 kvs) = aMapHasList k2 kvs := by\n",
      "  induction kvs with\n",
      "  | nil => rfl\n",
      "  | cons hd tl ih =>\n",
      "    obtain ⟨k, v⟩ := hd\n",
      "    cases hk : aKeyEq k1 k with\n",
      "    | false => simp [-aKeyEq, aMapHasList, aMapRemoveList, hk, ih]\n",
      "    | true => simp [-aKeyEq, aMapHasList, aMapRemoveList, hk, h.2 k hk, ih]\n"
    ]
  );
}

/** Emit vector reads and runtime shape guards for typed values. */
// local
function xalEmitPreludeShapes(): string {
  return bytesConcat(
    [
      "-- aVecRaw: raw element read (used only by data-constructor tag tests). A data-constructor tag is a runtime-assigned\n",
      "-- numeric id (compilation dependent, printed as a number), modelled by the err marker `AVal.err tag`; aVecRef therefore\n",
      "-- returns the model-dependent aUnmodelled for any err element (a data tag, or the product of a trap).\n",
      "@[simp] def aVecRaw : AVal -> AVal -> AVal\n",
      "  | AVal.err e, _ => AVal.err e\n",
      "  | AVal.vec xs, AVal.int i =>\n",
      "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "    if ridx < 0 then AVal.nil else (xs[ridx.toNat]?.getD AVal.nil)\n",
      "  | AVal.rawStruct _ tag fs, AVal.int i =>\n",
      "    let xs := AVal.sym tag :: fs\n",
      "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "    if ridx < 0 then AVal.nil else (xs[ridx.toNat]?.getD AVal.nil)\n",
      "  | _, _ => AVal.nil\n",
      "@[simp] def aVecRef (v i : AVal) : AVal :=\n",
      "  match aVecRaw v i with\n",
      "  | AVal.err _ => aUnmodelled \"vec-ref-err\" (AVal.pair v i)\n",
      "  | x => x\n",
      "@[simp] def aPatDataTag (sv : AVal) (tag : String) : Option Bool :=\n",
      "  match aVecRaw sv (AVal.int 0) with\n",
      "  | AVal.err t => if aIsDataTagStr t then some (decide (t = tag)) else some false\n",
      "  | AVal.int _ => none\n",
      "  | _ => some false\n",
      "@[simp] def aVecGetOr (v i d : AVal) : AVal :=\n",
      "  match v, i with\n",
      "  | AVal.err _, _ => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
      "  | AVal.vec xs, AVal.int idx =>\n",
      "    let ridx := if idx < 0 then idx + Int.ofNat xs.length else idx\n",
      "    if ridx < 0 then d\n",
      "    else match xs[ridx.toNat]? with\n",
      "      | none => d\n",
      "      | some (AVal.err _) => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
      "      | some x => x\n",
      "  | AVal.vec _, _ => AVal.err \"vec-get-or-index\"\n",
      "  | AVal.rawStruct _ tag fs, AVal.int idx =>\n",
      "    let xs := AVal.sym tag :: fs\n",
      "    let ridx := if idx < 0 then idx + Int.ofNat xs.length else idx\n",
      "    if ridx < 0 then d\n",
      "    else match xs[ridx.toNat]? with\n",
      "      | none => d\n",
      "      | some (AVal.err _) => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
      "      | some x => x\n",
      "  | AVal.rawStruct _ _ _, _ => AVal.err \"vec-get-or-index\"\n",
      "  | _, _ => AVal.err \"vec-get-or-vec\"\n",
      "@[simp] def aVecLen : AVal -> AVal\n",
      "  | AVal.vec xs => AVal.int xs.length\n",
      "  | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1)\n",
      "  | _ => AVal.nil\n",
      "-- Typed i64 range guards (runtime: a typed i64 parameter / return / struct or data field outside the 61-bit fixnum range\n",
      "-- raises \"i64 overflow\"; all-i64 (raw) struct fields accept the full signed 64-bit range; a non-integer raises a type\n",
      "-- error).  A violated guard yields the unspecified-behaviour marker AVal.err or model-dependent aUnmodelled.\n",
      "@[simp] def aIn61 : AVal -> Bool\n",
      "  | AVal.int n => decide (-1152921504606846976 <= n ∧ n <= 1152921504606846975)\n",
      "  | _ => false\n",
      "@[simp] def aIn64 : AVal -> Bool\n",
      "  | AVal.int n => decide (-9223372036854775808 <= n ∧ n <= 9223372036854775807)\n",
      "  | _ => false\n",
      "-- Wave-T11 exact `int` and numeric `num`: an `int` is an arbitrary-precision mathematical integer with NO\n",
      "-- fix61 range (a typed `int` parameter / return / field only has to BE an integer at runtime), and a `num`\n",
      "-- is the numeric union i64 | int | f64.  Neither carries a 61-bit assumption, so no fx wrap/trap fact is\n",
      "-- ever available from them; the extractor fails closed on every fx op over `int` and on all arithmetic\n",
      "-- over `num` instead of modelling it.\n",
      "@[simp] def aIsInt : AVal -> Bool | AVal.int _ => true | _ => false\n",
      "@[simp] def aIsNum : AVal -> Bool | AVal.int _ => true | AVal.float _ => true | _ => false\n",
      "@[simp] def aGuard (ok : Bool) (v : AVal) : AVal := if ok then v else AVal.err \"i64-range\"\n",
      "@[simp] def aRet61 (v : AVal) : AVal := if aIn61 v then v else AVal.err \"i64-range\"\n",
      "@[simp] def aGuardTy (ok : Bool) (x v : AVal) : AVal := if ok then v else aUnmodelled \"type\" (AVal.pair x v)\n",
      "@[simp] def aGuardUnion (ok : Bool) (x v : AVal) : AVal := if ok then v else aUnmodelled \"union\" (AVal.pair x v)\n",
      "@[simp] def aGuardUnmodelled (tag : String) (x v : AVal) : AVal := aUnmodelled tag (AVal.pair x v)\n",
      "@[simp] def aGuardOptUnmodelled (tag : String) (x v : AVal) : AVal :=\n",
      "  match x with\n",
      "  | AVal.nil => v\n",
      "  | _ => aUnmodelled tag (AVal.pair x v)\n",
      "def aIsPid (v : AVal) : Bool := AValModel.isPid v\n"
    ]
  );
}

/** Connect the truth predicate to the canonical true and nil values. */
// local
function xalEmitPreludeTruthIf(): string {
  return bytesConcat(["@[simp] theorem aTruth_if_true_nil (b : Bool) : (match (if b = true then aTrue else AVal.nil) with | AVal.nil => false | _ => true) = b := by cases b <;> rfl\n"]);
}

/** Emit vector writes and the remaining typed container and data guards. */
// local
function xalEmitPreludeShapePredicates(): string {
  return bytesConcat(
    [
      "def aIsUnmodelledTag (tag : String) (v : AVal) : Bool := AValModel.isUnmodelledTag tag v\n",
      "@[simp] def aIsBoolMember : AVal -> Bool\n",
      "  | AVal.nil => true\n",
      "  | AVal.sym \"t\" => true\n",
      "  | v => aIsUnmodelledTag \"bool\" v\n",
      "@[simp] def aIsUnion : List (AVal -> Bool) -> AVal -> Bool\n",
      "  | [], _ => false\n",
      "  | p :: ps, v => p v || aIsUnion ps v\n",
      "@[simp] def aIsFloat : AVal -> Bool | AVal.float _ => true | _ => false\n",
      "@[simp] def aVecSet : AVal -> AVal -> AVal -> AVal\n",
      "  | AVal.vec xs, AVal.int i, v =>\n",
      "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "    if ridx < 0 then AVal.vec xs else AVal.vec (xs.set ridx.toNat v)\n",
      "  | AVal.rawStruct k tag fs, AVal.int i, v =>\n",
      "    let n := fs.length + 1\n",
      "    let ridx := if i < 0 then i + Int.ofNat n else i\n",
      "    if ridx < 0 || ridx >= Int.ofNat n then AVal.err \"oob\"\n",
      "    else if ridx == 0 then AVal.vec (v :: fs)\n",
      "    else\n",
      "      let fs' := fs.set (ridx - 1).toNat v\n",
      "      if k == 0 && aIn64 v then AVal.rawStruct 0 tag fs'\n",
      "      else if k == 1 && aIsFloat v then AVal.rawStruct 1 tag fs'\n",
      "      else AVal.vec (AVal.sym tag :: fs')\n",
      "  | AVal.rawStruct _ _ _, _, _ => AVal.err \"oob\"\n",
      "  | x, _, _ => x\n",
      "@[simp] def aIsStr : AVal -> Bool | AVal.str _ => true | _ => false\n",
      "@[simp] def aIsSym : AVal -> Bool | AVal.sym _ => true | _ => false\n",
      "@[simp] def aIsPair : AVal -> Bool | AVal.pair _ _ => true | _ => false\n",
      "@[simp] def aIsList : AVal -> Bool | AVal.nil => true | AVal.pair _ _ => true | _ => false\n",
      "@[simp] def aIsVec : AVal -> Bool | AVal.vec _ => true | AVal.rawStruct _ _ _ => true | _ => false\n",
      "@[simp] def aIsPvec : AVal -> Bool\n",
      "  | AVal.vec [AVal.sym \"__pvec\", AVal.int cnt, AVal.int sh, root, AVal.vec tail] =>\n",
      "    decide (0 <= cnt ∧ cnt <= 1152921504606846975 ∧ 5 <= sh ∧ sh <= 60 ∧ sh % 5 = 0 ∧ tail.length = 32) &&\n",
      "    (match root with | AVal.nil => true | AVal.vec r => decide (r.length = 32) | _ => false)\n",
      "  | _ => false\n",
      "@[simp] def aIsMap : AVal -> Bool | AVal.map _ => true | _ => false\n",
      "@[simp] def aIsI64Vec : AVal -> Bool | AVal.i64vec _ => true | _ => false\n",
      "@[simp] def aIsF64Vec : AVal -> Bool | AVal.f64vec _ => true | _ => false\n",
      "@[simp] def aIsF32Vec : AVal -> Bool | AVal.f32vec _ => true | _ => false\n",
      "@[simp] def aIsI32Vec : AVal -> Bool | AVal.i32vec _ => true | _ => false\n",
      "@[simp] def aIsU8Vec : AVal -> Bool | AVal.u8vec _ => true | _ => false\n",
      "@[simp] def aIsOpt (p : AVal -> Bool) : AVal -> Bool\n",
      "  | AVal.nil => true\n",
      "  | v => p v\n",
      "@[simp] def aIsTuple (n : Nat) : AVal -> Bool\n",
      "  | AVal.vec xs => decide (xs.length = n)\n",
      "  | _ => false\n",
      "-- Plain-vec length guard matching AOT's subtag-104 check (rejects rawStruct subtags 120/152;\n",
      "-- boxed structs are subtag-104 vectors of nf + 1 elements incl. their slot-0 tag, matching aIsTuple and vec-len).\n",
      "@[simp] def aIsVecLen (n : Nat) : AVal -> Bool\n",
      "  | AVal.vec xs => decide (xs.length = n)\n",
      "  | _ => false\n",
      "@[simp] def aIsI64VecLen (n : Nat) : AVal -> Bool\n",
      "  | AVal.i64vec xs => decide (xs.length = n)\n",
      "  | _ => false\n",
      "@[simp] def aIsI32VecLen (n : Nat) : AVal -> Bool\n",
      "  | AVal.i32vec xs => decide (xs.length = n)\n",
      "  | _ => false\n",
      "@[simp] def aIsU8VecLen (n : Nat) : AVal -> Bool\n",
      "  | AVal.u8vec xs => decide (xs.length = n)\n",
      "  | _ => false\n",
      "@[simp] def aIsF64VecLen (n : Nat) : AVal -> Bool\n",
      "  | AVal.f64vec xs => decide (xs.length = n)\n",
      "  | _ => false\n",
      "@[simp] def aIsF32VecLen (n : Nat) : AVal -> Bool\n",
      "  | AVal.f32vec xs => decide (xs.length = n)\n",
      "  | _ => false\n",
      "@[simp] def aIsRawStruct (kind : Nat) (tag : String) (nf : Nat) : AVal -> Bool\n",
      "  | AVal.rawStruct k t fs => decide (k = kind ∧ t = tag ∧ fs.length = nf)\n",
      "  | _ => false\n",
      "@[simp] def aIsBoxedStruct (tag : String) (nf : Nat) : AVal -> Bool\n",
      "  | AVal.vec (AVal.sym t :: fs) => decide (t = tag ∧ fs.length = nf)\n",
      "  | _ => false\n",
      "@[simp] def aIsDataTag (tag : String) : AVal -> Bool\n",
      "  | AVal.vec (AVal.err t :: _) => if aIsDataTagStr t then decide (t = tag) else false\n",
      "  | AVal.vec (AVal.int k :: rest) => aIsUnmodelledTag (\"data:\" ++ tag) (AVal.vec (AVal.int k :: rest))\n",
      "  | _ => false\n"
    ]
  );
}

/** Emit lane-specific vector models without changing the staged module boundary. */
// local
function xalEmitPreludeVectors(): string {
  return bytesConcat(
    [
      "@[simp] def aI64VecMake : AVal -> AVal -> AVal\n",
      "  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.i64vec (List.replicate n.toNat v)\n",
      "  | _, _ => AVal.err \"type\"\n",
      "@[simp] def aPairListToInts : AVal -> List Int\n",
      "  | AVal.pair (AVal.int h) t => h :: aPairListToInts t\n",
      "  | AVal.pair _ t => 0 :: aPairListToInts t\n",
      "  | _ => []\n",
      "@[simp] def aI64VecFromList (xs : AVal) : AVal := AVal.i64vec (aPairListToInts xs)\n",
      "@[simp] def aI64VecLen : AVal -> AVal | AVal.i64vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
      "@[simp] def aI64VecRef : AVal -> AVal -> AVal\n",
      "  | AVal.i64vec xs, AVal.int i =>\n",
      "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "    if ridx < 0 then AVal.nil\n",
      "    else match xs[ridx.toNat]? with\n",
      "      | some v => AVal.int v\n",
      "      | none => AVal.nil\n",
      "  | _, _ => AVal.err \"type\"\n",
      "@[simp] def aI64VecSet : AVal -> AVal -> AVal -> AVal\n",
      "  | AVal.i64vec xs, AVal.int i, AVal.int v =>\n",
      "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "    if ridx < 0 then AVal.i64vec xs else AVal.i64vec (xs.set ridx.toNat v)\n",
      "  | x, _, _ => x\n",
      "@[simp] def aSumInts : List Int -> Int\n",
      "  | [] => 0\n",
      "  | n :: rest => n + aSumInts rest\n",
      "@[simp] def aI64VecSum : AVal -> AVal | AVal.i64vec xs => AVal.int (aSumInts xs) | _ => AVal.err \"type\"\n",
      "@[simp] def aI64VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
      "@[simp] def aI64VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat v\n",
      "@[simp] def aI64VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
      "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "  if ridx < 0 then 0 else (xs[ridx.toNat]?.getD 0)\n",
      "@[simp] def aI64VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
      "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "  if ridx < 0 then xs else xs.set ridx.toNat v\n",
      "@[simp] theorem aI64VecLenTyped_set (xs : List Int) (i v : Int) :\n",
      "    aI64VecLenTyped (aI64VecSetTyped xs i v) = aI64VecLenTyped xs := by\n",
      "  unfold aI64VecLenTyped aI64VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
      "@[simp] def aValToFloat : AVal -> Float\n",
      "  | AVal.float bits => Float.ofBits bits\n",
      "  | AVal.int n => Int.toFloat n\n",
      "  | _ => 0.0\n",
      "@[simp] def aValToF64Bits (v : AVal) : UInt64 := (aValToFloat v).toBits\n",
      "@[simp] def aF64VecRef : AVal -> AVal -> AVal\n",
      "  | AVal.f64vec xs, AVal.int i =>\n",
      "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "    if ridx < 0 then AVal.nil\n",
      "    else match xs[ridx.toNat]? with\n",
      "      | some b => AVal.float b\n",
      "      | none => AVal.nil\n",
      "  | _, _ => AVal.err \"type\"\n",
      "@[simp] def aF64VecSet : AVal -> AVal -> AVal -> AVal\n",
      "  | AVal.f64vec xs, AVal.int i, v =>\n",
      "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "    if ridx < 0 then AVal.f64vec xs else AVal.f64vec (xs.set ridx.toNat (aValToF64Bits v))\n",
      "  | x, _, _ => x\n",
      "-- Round an integer's magnitude directly to f32, using the significand's low bit for ties.\n",
      "@[simp] def aIntToF32Bits (n : Int) : UInt32 :=\n",
      "  let mag := n.natAbs\n",
      "  let e := mag.log2\n",
      "  let sign : Nat := if n < 0 then 2147483648 else 0\n",
      "  if mag = 0 then 0\n",
      "  else if e > 127 then UInt32.ofNat (sign + 2139095040)\n",
      "  else\n",
      "    let step := 2 ^ (e - 23)\n",
      "    let q := mag / step\n",
      "    let r := mag % step\n",
      "    let mant := if e < 23 then q * 2 ^ (23 - e)\n",
      "                else if 2 * r > step ∨ (2 * r = step ∧ q % 2 = 1) then q + 1 else q\n",
      "    UInt32.ofNat (sign + (e + 126) * 8388608 + mant)\n",
      "@[simp] def aIntToF32Float (n : Int) : Float := (Float32.ofBits (aIntToF32Bits n)).toFloat\n",
      "@[simp] def aValToF32Bits : AVal -> UInt32\n",
      "  | AVal.int n => aIntToF32Bits n\n",
      "  | v => (aValToFloat v).toFloat32.toBits\n",
      "@[simp] def aI32Wrap (n : Int) : Int :=\n",
      "  let m := n % 4294967296\n",
      "  if m >= 2147483648 then m - 4294967296 else m\n",
      "@[simp] def aU8Wrap (n : Int) : Int := n % 256\n",
      "@[simp] def aF32VecMake : AVal -> AVal -> AVal\n",
      "  | AVal.int n, v => if n < 0 then AVal.nil else AVal.f32vec (List.replicate n.toNat (aValToF32Bits v))\n",
      "  | _, _ => AVal.err \"type\"\n",
      "@[simp] def aPairListToF32Bits : AVal -> List UInt32\n",
      "  | AVal.pair h t => aValToF32Bits h :: aPairListToF32Bits t\n",
      "  | _ => []\n",
      "@[simp] def aF32VecFromList (xs : AVal) : AVal := AVal.f32vec (aPairListToF32Bits xs)\n",
      "@[simp] def aF32VecLen : AVal -> AVal | AVal.f32vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
      "@[simp] def aF32VecRef : AVal -> AVal -> AVal\n",
      "  | AVal.f32vec xs, AVal.int i =>\n",
      "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "    if ridx < 0 then AVal.nil\n",
      "    else match xs[ridx.toNat]? with\n",
      "      | some b => AVal.float (Float32.ofBits b).toFloat.toBits\n",
      "      | none => AVal.nil\n",
      "  | _, _ => AVal.err \"type\"\n",
      "@[simp] def aF32VecSet : AVal -> AVal -> AVal -> AVal\n",
      "  | AVal.f32vec xs, AVal.int i, v =>\n",
      "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "    if ridx < 0 then AVal.f32vec xs else AVal.f32vec (xs.set ridx.toNat (aValToF32Bits v))\n",
      "  | x, _, _ => x\n",
      "@[simp] def aF32VecAdd : AVal -> AVal -> AVal\n",
      "  | AVal.f32vec xs, AVal.f32vec ys =>\n",
      "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
      "    else AVal.f32vec (List.zipWith (fun a b => (Float32.ofBits a + Float32.ofBits b).toBits) xs ys)\n",
      "  | _, _ => AVal.err \"type\"\n",
      "@[simp] def aF32VecScale : AVal -> AVal -> AVal\n",
      "  | AVal.f32vec xs, s =>\n",
      "    let sb := aValToF32Bits s\n",
      "    AVal.f32vec (xs.map (fun a => (Float32.ofBits a * Float32.ofBits sb).toBits))\n",
      "  | _, _ => AVal.err \"type\"\n",
      "@[simp] def aF32VecDot : AVal -> AVal -> AVal\n",
      "  | AVal.f32vec xs, AVal.f32vec ys =>\n",
      "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
      "    else AVal.float (List.foldl (fun acc p => acc + (Float32.ofBits p.1).toFloat * (Float32.ofBits p.2).toFloat) 0.0 (xs.zip ys)).toBits\n",
      "  | _, _ => AVal.err \"type\"\n",
      "@[simp] def aF32VecSum : AVal -> AVal\n",
      "  | AVal.f32vec xs => AVal.float (xs.foldl (fun acc b => acc + (Float32.ofBits b).toFloat) 0.0).toBits\n",
      "  | _ => AVal.err \"type\"\n"
    ]
  );
}

/** Emit narrow integer vectors and the typed lane helpers in their original order. */
// local
function xalEmitPreludeSmallVectors(): string {
  return bytesConcat(
    [
      "@[simp] def aI32VecMake : AVal -> AVal -> AVal\n",
      "  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.i32vec (List.replicate n.toNat (aI32Wrap v))\n",
      "  | _, _ => AVal.err \"type\"\n",
      "@[simp] def aPairListToI32s : AVal -> List Int\n",
      "  | AVal.pair (AVal.int h) t => aI32Wrap h :: aPairListToI32s t\n",
      "  | AVal.pair _ t => 0 :: aPairListToI32s t\n",
      "  | _ => []\n",
      "@[simp] def aI32VecFromList (xs : AVal) : AVal := AVal.i32vec (aPairListToI32s xs)\n",
      "@[simp] def aI32VecLen : AVal -> AVal | AVal.i32vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
      "@[simp] def aI32VecRef : AVal -> AVal -> AVal\n",
      "  | AVal.i32vec xs, AVal.int i =>\n",
      "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "    if ridx < 0 then AVal.nil\n",
      "    else match xs[ridx.toNat]? with\n",
      "      | some v => AVal.int (aI32Wrap v)\n",
      "      | none => AVal.nil\n",
      "  | _, _ => AVal.err \"type\"\n",
      "@[simp] def aI32VecSet : AVal -> AVal -> AVal -> AVal\n",
      "  | AVal.i32vec xs, AVal.int i, AVal.int v =>\n",
      "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "    if ridx < 0 then AVal.i32vec xs else AVal.i32vec (xs.set ridx.toNat (aI32Wrap v))\n",
      "  | x, _, _ => x\n",
      "@[simp] def aI32VecAdd : AVal -> AVal -> AVal\n",
      "  | AVal.i32vec xs, AVal.i32vec ys =>\n",
      "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
      "    else AVal.i32vec (List.zipWith (fun a b => aI32Wrap (a + b)) xs ys)\n",
      "  | _, _ => AVal.err \"type\"\n",
      "@[simp] def aI32VecDot : AVal -> AVal -> AVal\n",
      "  | AVal.i32vec xs, AVal.i32vec ys =>\n",
      "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
      "    else AVal.int (List.foldl (fun acc p => acc + aI32Wrap p.1 * aI32Wrap p.2) 0 (xs.zip ys))\n",
      "  | _, _ => AVal.err \"type\"\n",
      "@[simp] def aI32VecSum : AVal -> AVal | AVal.i32vec xs => AVal.int (aSumInts (xs.map aI32Wrap)) | _ => AVal.err \"type\"\n",
      "@[simp] def aU8VecMake : AVal -> AVal -> AVal\n",
      "  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.u8vec (List.replicate n.toNat (aU8Wrap v))\n",
      "  | _, _ => AVal.err \"type\"\n",
      "@[simp] def aPairListToU8s : AVal -> List Int\n",
      "  | AVal.pair (AVal.int h) t => aU8Wrap h :: aPairListToU8s t\n",
      "  | AVal.pair _ t => 0 :: aPairListToU8s t\n",
      "  | _ => []\n",
      "@[simp] def aU8VecFromList (xs : AVal) : AVal := AVal.u8vec (aPairListToU8s xs)\n",
      "@[simp] def aU8VecLen : AVal -> AVal | AVal.u8vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
      "@[simp] def aU8VecRef : AVal -> AVal -> AVal\n",
      "  | AVal.u8vec xs, AVal.int i =>\n",
      "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "    if ridx < 0 then AVal.nil\n",
      "    else match xs[ridx.toNat]? with\n",
      "      | some v => AVal.int (aU8Wrap v)\n",
      "      | none => AVal.nil\n",
      "  | _, _ => AVal.err \"type\"\n",
      "@[simp] def aU8VecSet : AVal -> AVal -> AVal -> AVal\n",
      "  | AVal.u8vec xs, AVal.int i, AVal.int v =>\n",
      "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "    if ridx < 0 then AVal.u8vec xs else AVal.u8vec (xs.set ridx.toNat (aU8Wrap v))\n",
      "  | x, _, _ => x\n",
      "@[simp] def aU8FindList (target : Int) (idx : Int) : List Int -> Int\n",
      "  | [] => -1\n",
      "  | x :: xs => if x == target then idx else aU8FindList target (idx + 1) xs\n",
      "@[simp] def aU8VecFind : AVal -> AVal -> AVal -> AVal\n",
      "  | AVal.u8vec xs, AVal.int ch, AVal.int start =>\n",
      "    if start < 0 || start > Int.ofNat xs.length then AVal.err \"oob\"\n",
      "    else AVal.int (aU8FindList (aU8Wrap ch) start (xs.drop start.toNat))\n",
      "  | _, _, _ => AVal.err \"type\"\n",
      "@[simp] def aU8VecSum : AVal -> AVal | AVal.u8vec xs => AVal.int (aSumInts (xs.map aU8Wrap)) | _ => AVal.err \"type\"\n",
      "@[simp] def aI32VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
      "@[simp] def aI32VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat (aI32Wrap v)\n",
      "@[simp] def aI32VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
      "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "  if ridx < 0 then 0 else aI32Wrap (xs[ridx.toNat]?.getD 0)\n",
      "@[simp] def aI32VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
      "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "  if ridx < 0 then xs else xs.set ridx.toNat (aI32Wrap v)\n",
      "@[simp] def aI32VecAddTyped (xs ys : List Int) : List Int := List.zipWith (fun a b => aI32Wrap (a + b)) xs ys\n",
      "@[simp] def aI32VecDotTyped (xs ys : List Int) : Int :=\n",
      "  List.foldl (fun acc p => acc + aI32Wrap p.1 * aI32Wrap p.2) 0 (xs.zip ys)\n",
      "@[simp] def aI32VecSumTyped (xs : List Int) : Int := aSumInts (xs.map aI32Wrap)\n",
      "@[simp] theorem aI32VecLenTyped_set (xs : List Int) (i v : Int) :\n",
      "    aI32VecLenTyped (aI32VecSetTyped xs i v) = aI32VecLenTyped xs := by\n",
      "  unfold aI32VecLenTyped aI32VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
      "@[simp] def aU8VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
      "@[simp] def aU8VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat (aU8Wrap v)\n",
      "@[simp] def aU8VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
      "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "  if ridx < 0 then 0 else aU8Wrap (xs[ridx.toNat]?.getD 0)\n",
      "@[simp] def aU8VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
      "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "  if ridx < 0 then xs else xs.set ridx.toNat (aU8Wrap v)\n",
      "@[simp] theorem aU8VecLenTyped_set (xs : List Int) (i v : Int) :\n",
      "    aU8VecLenTyped (aU8VecSetTyped xs i v) = aU8VecLenTyped xs := by\n",
      "  unfold aU8VecLenTyped aU8VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
      "@[simp] def aU8VecFindTyped (xs : List Int) (ch start : Int) : Int :=\n",
      "  if start < 0 || start >= Int.ofNat xs.length then -1\n",
      "  else aU8FindList (aU8Wrap ch) start (xs.drop start.toNat)\n",
      "@[simp] def aF32Cast (x : Float) : Float := x.toFloat32.toFloat\n",
      "@[simp] def aF32VecLenTyped (xs : List Float) : Int := Int.ofNat xs.length\n",
      "@[simp] def aF32VecMakeTyped (n : Int) (v : Float) : List Float := if n < 0 then [] else List.replicate n.toNat (aF32Cast v)\n",
      "@[simp] def aF32VecRefTyped (xs : List Float) (i : Int) : Float :=\n",
      "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "  if ridx < 0 then 0.0 else aF32Cast (xs[ridx.toNat]?.getD 0.0)\n",
      "@[simp] def aF32VecSetTyped (xs : List Float) (i : Int) (v : Float) : List Float :=\n",
      "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
      "  if ridx < 0 then xs else xs.set ridx.toNat (aF32Cast v)\n",
      "@[simp] theorem aF32VecLenTyped_set (xs : List Float) (i : Int) (v : Float) :\n",
      "    aF32VecLenTyped (aF32VecSetTyped xs i v) = aF32VecLenTyped xs := by\n",
      "  unfold aF32VecLenTyped aF32VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
      "@[simp] def aF32VecAddTyped (xs ys : List Float) : List Float :=\n",
      "  List.zipWith (fun a b => (a.toFloat32 + b.toFloat32).toFloat) xs ys\n",
      "@[simp] def aF32VecScaleTyped (xs : List Float) (s : Float) : List Float :=\n",
      "  let s32 := s.toFloat32\n",
      "  xs.map (fun a => (a.toFloat32 * s32).toFloat)\n",
      "@[simp] theorem aF32VecLenTyped_scale (xs : List Float) (s : Float) :\n",
      "    aF32VecLenTyped (aF32VecScaleTyped xs s) = aF32VecLenTyped xs := by\n",
      "  simp [aF32VecLenTyped, aF32VecScaleTyped]\n",
      "@[simp] def aF32VecDotTyped (xs ys : List Float) : Float :=\n",
      "  List.foldl (fun acc p => acc + (p.1.toFloat32.toFloat * p.2.toFloat32.toFloat)) 0.0 (xs.zip ys)\n",
      "@[simp] def aF32VecSumTyped (xs : List Float) : Float :=\n",
      "  xs.foldl (fun acc x => acc + x.toFloat32.toFloat) 0.0\n"
    ]
  );
}

/** Emit list access and the runtime equality semantics of association and membership. */
// local
function xalEmitPreludeListOperations(): string {
  return bytesConcat(
    [
      "@[simp] def aAppend : AVal -> AVal -> AVal | AVal.pair h t, b => AVal.pair h (aAppend t b) | _, b => b\n",
      "@[simp] def aRevAcc : AVal -> AVal -> AVal | AVal.pair h t, acc => aRevAcc t (AVal.pair h acc) | _, acc => acc\n",
      "@[simp] def aReverse (xs : AVal) : AVal := aRevAcc xs AVal.nil\n",
      "@[simp] def aLenAcc : AVal -> Int -> Int | AVal.pair _ t, n => aLenAcc t (n + 1) | _, n => n\n",
      "-- runtime `length`: pair chain length; vector element count; string byte count; 0 for every other value (incl. typed vectors, maps, atoms)\n",
      "@[simp] def aLength : AVal -> AVal | AVal.vec xs => AVal.int xs.length | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1) | AVal.str s => AVal.int (Int.ofNat s.length) | xs => AVal.int (aLenAcc xs 0)\n",
      "@[simp] def aNthNat : Nat -> AVal -> AVal\n",
      "  | 0, AVal.pair h _ => h\n",
      "  | n + 1, AVal.pair _ t => aNthNat n t\n",
      "  | _, _ => AVal.nil\n",
      "@[simp] def aNth : AVal -> AVal -> AVal\n",
      "  | AVal.int i, xs => if i < 0 then AVal.nil else aNthNat i.toNat xs\n",
      "  | _, _ => AVal.nil\n",
      "-- A key whose comparison with an element pairs a data-constructor tag with an integer (equal at runtime when the\n",
      "-- integer is the tag's numeric id) makes the rest of the search kernel-opaque, exactly like `equal` and `case`.\n",
      "@[simp] def aAssocList (k : AVal) : AVal -> AVal\n",
      "  | AVal.pair (AVal.pair k' v') rest =>\n",
      "    if aHasDataTagIntCmp k k' then aUnmodelled \"assoc-data-tag\" (AVal.pair k (AVal.pair (AVal.pair k' v') rest))\n",
      "    else if aKeyEq k k' then AVal.pair k' v' else aAssocList k rest\n",
      "  | AVal.pair _ rest => aAssocList k rest\n",
      "  | _ => AVal.nil\n",
      "@[simp] def aAssoc (k xs : AVal) : AVal :=\n",
      "  if aHasNaN k then aUnmodelled \"assoc-nan\" (AVal.pair k xs) else aAssocList k xs\n",
      "@[simp] def aMemberList (x : AVal) : AVal -> AVal\n",
      "  | AVal.pair h t =>\n",
      "    if aHasDataTagIntCmp x h then aUnmodelled \"member-data-tag\" (AVal.pair x (AVal.pair h t))\n",
      "    else if aKeyEq x h then AVal.pair h t else aMemberList x t\n",
      "  | _ => AVal.nil\n",
      "@[simp] def aMember (x xs : AVal) : AVal :=\n",
      "  if aHasNaN x then aUnmodelled \"member-nan\" (AVal.pair x xs) else aMemberList x xs\n"
    ]
  );
}

/** Emit byte-aware string access, symbol folding, and basic text conversions. */
// local
function xalEmitPreludeStrings(): string {
  return bytesConcat(
    [
      "@[simp] def aStrLen : AVal -> AVal | AVal.str s => AVal.int (Int.ofNat s.length) | _ => AVal.err \"not-str\"\n",
      "@[simp] def aStrAppend : AVal -> AVal -> AVal | AVal.str a, AVal.str b => AVal.str (a ++ b) | _, _ => AVal.err \"not-str\"\n",
      "-- Runtime interns symbols from strings with ASCII-only case folding (A-Z -> a-z; bytes >= 0x80 untouched).\n",
      "@[simp] def aFoldSym (s : String) : String := String.ofList (s.toList.map Char.toLower)\n",
      "-- A symbol name is text: interning a byte string that is not UTF-8 is model-dependent.\n",
      "@[simp] def aBytesToSym (bs : List UInt8) : AVal :=\n",
      "  match aDecodeUtf8 bs with\n",
      "  | some s => AVal.sym (aFoldSym s)\n",
      "  | none => aUnmodelled \"non-utf8-sym\" (AVal.str bs)\n",
      "@[simp] def aSymToStr : AVal -> AVal | AVal.sym s => AVal.str (aUtf8 s) | AVal.nil => AVal.str (aUtf8 \"nil\") | _ => AVal.err \"not-sym\"\n",
      "@[simp] def aStrToSym : AVal -> AVal | AVal.str s => aBytesToSym s | _ => AVal.err \"not-str\"\n",
      "@[simp] def aNumToStr : AVal -> AVal\n",
      "  | AVal.int n => AVal.str (aUtf8 (toString n))\n",
      "  | AVal.float b => aUnmodelled \"number-to-string-float\" (AVal.float b)\n",
      "  | _ => AVal.err \"not-num\"\n"
    ]
  );
}

/** Emit generic indexed operations after their specialized container models are available. */
// local
function xalEmitPreludeIndexedContainers(): string {
  return bytesConcat(
    [
      "@[simp] def aLen : AVal -> AVal\n",
      "  | AVal.str s => AVal.int (Int.ofNat s.length)\n",
      "  | AVal.vec xs => AVal.int xs.length\n",
      "  | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1)\n",
      "  | AVal.i64vec xs => AVal.int xs.length\n",
      "  | AVal.f64vec xs => AVal.int xs.length\n",
      "  | AVal.f32vec xs => AVal.int xs.length\n",
      "  | AVal.i32vec xs => AVal.int xs.length\n",
      "  | AVal.u8vec xs => AVal.int xs.length\n",
      "  | AVal.map kvs => AVal.int kvs.length\n",
      "  | AVal.pair h t => AVal.int (aLenAcc (AVal.pair h t) 0)\n",
      "  | AVal.nil => AVal.int 0\n",
      "  | _ => AVal.err \"type\"\n",
      "@[simp] def aAt : AVal -> AVal -> AVal\n",
      "  | AVal.vec xs, AVal.int i => aVecRef (AVal.vec xs) (AVal.int i)\n",
      "  | AVal.rawStruct k tag fs, AVal.int i => aVecRef (AVal.rawStruct k tag fs) (AVal.int i)\n",
      "  | AVal.i64vec xs, AVal.int i => aI64VecRef (AVal.i64vec xs) (AVal.int i)\n",
      "  | AVal.f64vec xs, AVal.int i => aF64VecRef (AVal.f64vec xs) (AVal.int i)\n",
      "  | AVal.f32vec xs, AVal.int i => aF32VecRef (AVal.f32vec xs) (AVal.int i)\n",
      "  | AVal.i32vec xs, AVal.int i => aI32VecRef (AVal.i32vec xs) (AVal.int i)\n",
      "  | AVal.u8vec xs, AVal.int i => aU8VecRef (AVal.u8vec xs) (AVal.int i)\n",
      "  | AVal.str s, AVal.int i => aCharCodeAt (AVal.str s) (AVal.int i)\n",
      "  | AVal.pair h t, AVal.int i => aNth (AVal.int i) (AVal.pair h t)\n",
      "  | AVal.nil, AVal.int _ => AVal.nil\n",
      "-- Map indexing differs across runtimes. Preserve both operands in the model-dependent result.\n",
      "  | AVal.map kvs, k => aUnmodelled \"at-map\" (AVal.pair (AVal.map kvs) k)\n",
      "  | _, _ => AVal.err \"type\"\n",
      "@[simp] def aPut : AVal -> AVal -> AVal -> AVal\n",
      "  | AVal.map kvs, k, v => aMapPut (AVal.map kvs) k v\n",
      "  | AVal.vec xs, AVal.int i, v => aVecSet (AVal.vec xs) (AVal.int i) v\n",
      "  | AVal.rawStruct k tag fs, i, v => aVecSet (AVal.rawStruct k tag fs) i v\n",
      "  | AVal.i64vec xs, AVal.int i, v => aI64VecSet (AVal.i64vec xs) (AVal.int i) v\n",
      "  | AVal.f64vec xs, AVal.int i, v => aF64VecSet (AVal.f64vec xs) (AVal.int i) v\n",
      "  | AVal.f32vec xs, AVal.int i, v => aF32VecSet (AVal.f32vec xs) (AVal.int i) v\n",
      "  | AVal.i32vec xs, AVal.int i, v => aI32VecSet (AVal.i32vec xs) (AVal.int i) v\n",
      "  | AVal.u8vec xs, AVal.int i, v => aU8VecSet (AVal.u8vec xs) (AVal.int i) v\n",
      "  | _, k, v => AVal.map [(k, v)]\n"
    ]
  );
}

/** Emit the runtime printer, symbol escaping, and lenient integer parsing. */
// local
function xalEmitPreludePrinting(): string {
  return bytesConcat(
    [
      "-- Runtime printer (str of compound values). Escapes only \\t \\n \\r \" \\ inside strings; (quote x) prints as 'x;\n",
      "-- vectors print without a fixed depth cutoff (bounded by runtime stack trap); typed vectors / maps print as #<kind:N>.\n",
      "@[simp] def aEscList : List Char -> List Char\n",
      "  | [] => []\n",
      "  | c :: t => (if c = '\\n' then ['\\\\', 'n'] else if c = '\\t' then ['\\\\', 't'] else if c = '\\r' then ['\\\\', 'r'] else if c = '\"' then ['\\\\', '\"'] else if c = '\\\\' then ['\\\\', '\\\\'] else [c]) ++ aEscList t\n",
      "@[simp] def aIsQuoteSym : AVal -> Bool | AVal.sym s => decide (s = \"quote\") | _ => false\n",
      "-- Symbols print as their name unless the plain name would not read back (empty, nil, integer-like, \".\", leading #, ASCII A-Z, or any of whitespace ( ) ; ' \" ` , | \\): then |name| with | and \\ escaped.\n",
      "@[simp] def aSymBadChar (c : Char) : Bool := c = ' ' || c = '\\t' || c = '\\n' || c = '\\r' || c = '(' || c = ')' || c = ';' || c = '\\'' || c = '\"' || c = '`' || c = ',' || c = '|' || c = '\\\\' || (decide ('A' ≤ c) && decide (c ≤ 'Z'))\n",
      "@[simp] def aAllDigits : List Char -> Bool\n",
      "  | [] => true\n",
      "  | c :: t => decide ('0' ≤ c) && decide (c ≤ '9') && aAllDigits t\n",
      "@[simp] def aIntLike : List Char -> Bool\n",
      "  | [] => false\n",
      "  | c :: t => if c = '-' then (!t.isEmpty && aAllDigits t) else aAllDigits (c :: t)\n",
      "-- f64-literal-like names ([+-]? D+ (. D+)? ([eE] [+-]? D+)? with a fraction or exponent) also print as |name|: the readers turn them into floats.\n",
      "@[simp] def aSpanDig : List Char -> Nat × List Char\n",
      "  | [] => (0, [])\n",
      "  | c :: t => if decide ('0' ≤ c) && decide (c ≤ '9') then ((aSpanDig t).1 + 1, (aSpanDig t).2) else (0, c :: t)\n",
      "@[simp] def aSkipSign : List Char -> List Char\n",
      "  | [] => []\n",
      "  | c :: t => if c = '-' || c = '+' then t else c :: t\n",
      "@[simp] def aFloatTail (hasFrac : Bool) : List Char -> Bool\n",
      "  | [] => hasFrac\n",
      "  | c :: t => if c = 'e' || c = 'E' then (decide (0 < (aSpanDig (aSkipSign t)).1) && (aSpanDig (aSkipSign t)).2.isEmpty) else false\n",
      "@[simp] def aFloatFrac : List Char -> Bool\n",
      "  | '.' :: t => decide (0 < (aSpanDig t).1) && aFloatTail true (aSpanDig t).2\n",
      "  | l => aFloatTail false l\n",
      "@[simp] def aFloatLike (l : List Char) : Bool := decide (0 < (aSpanDig (aSkipSign l)).1) && aFloatFrac (aSpanDig (aSkipSign l)).2\n",
      "@[simp] def aSymNeedsBar (s : String) : Bool := s.isEmpty || decide (s = \"nil\") || decide (s = \".\") || decide (s.toList.head? = some '#') || aIntLike s.toList || aFloatLike s.toList || s.toList.any aSymBadChar\n",
      "@[simp] def aBarEsc : List Char -> List Char\n",
      "  | [] => []\n",
      "  | c :: t => (if c = '|' then ['\\\\', '|'] else if c = '\\\\' then ['\\\\', '\\\\'] else [c]) ++ aBarEsc t\n",
      "@[simp] def aSymRepr (s : String) : String := if aSymNeedsBar s then \"|\" ++ String.ofList (aBarEsc s.toList) ++ \"|\" else s\n",
      "mutual\n",
      "@[simp] def aHasUnprintable : AVal -> Bool\n",
      "  | .float _ => true\n",
      "  | .err _ => true\n",
      "  | .strbuf _ => true\n",
      "  | .str s => (aDecodeUtf8 s).isNone\n",
      "  | .pair a b => aHasUnprintable a || aHasUnprintable b\n",
      "  | .vec xs => aHasUnprintableList xs\n",
      "  | .rawStruct k _ xs => k == 1 || aHasUnprintableList xs\n",
      "  | _ => false\n",
      "@[simp] def aHasUnprintableList : List AVal -> Bool\n",
      "  | [] => false\n",
      "  | x :: xs => aHasUnprintable x || aHasUnprintableList xs\n",
      "end\n",
      "mutual\n",
      "@[simp] def aPrint : AVal -> String\n",
      "  | .nil => \"nil\"\n",
      "  | .int n => toString n\n",
      "  | .float _ => \"#<float>\"\n",
      "  | .str s => match aDecodeUtf8 s with | some t => \"\\\"\" ++ String.ofList (aEscList t.toList) ++ \"\\\"\" | none => \"#<bytes>\"\n",
      "  | .sym s => aSymRepr s\n",
      "  | .pair (.sym \"quote\") (.pair x .nil) => \"'\" ++ aPrint x\n",
      "  | .pair h t => \"(\" ++ aPrint h ++ aPrintTail t ++ \")\"\n",
      "  | .vec xs => \"#(\" ++ aPrintItems xs ++ \")\"\n",
      "  | .rawStruct _ tag xs => \"#(\" ++ aSymRepr tag ++ aPrintItemsTail xs ++ \")\"\n",
      "  | .i64vec xs => \"#<i64-vec:\" ++ toString xs.length ++ \">\"\n",
      "  | .f64vec xs => \"#<f64-vec:\" ++ toString xs.length ++ \">\"\n",
      "  | .f32vec xs => \"#<f32-vec:\" ++ toString xs.length ++ \">\"\n",
      "  | .i32vec xs => \"#<i32-vec:\" ++ toString xs.length ++ \">\"\n",
      "  | .u8vec xs => \"#<u8-vec:\" ++ toString xs.length ++ \">\"\n",
      "  | .map kvs => \"#<map:\" ++ toString kvs.length ++ \">\"\n",
      "  | .err _ => \"#<err>\"\n",
      "  | .strbuf _ => \"#<strbuf>\"\n",
      "@[simp] def aPrintTail : AVal -> String\n",
      "  | .nil => \"\"\n",
      "  | .pair h t => \" \" ++ aPrint h ++ aPrintTail t\n",
      "  | x => \" . \" ++ aPrint x\n",
      "@[simp] def aPrintItems : List AVal -> String\n",
      "  | [] => \"\"\n",
      "  | x :: xs => aPrint x ++ aPrintItemsTail xs\n",
      "@[simp] def aPrintItemsTail : List AVal -> String\n",
      "  | [] => \"\"\n",
      "  | x :: xs => \" \" ++ aPrint x ++ aPrintItemsTail xs\n",
      "end\n",
      "@[simp] def aStr : AVal -> AVal\n",
      "  | AVal.str s => AVal.str s\n",
      "  | AVal.sym s => AVal.str (aUtf8 s)\n",
      "  | AVal.int n => AVal.str (aUtf8 (toString n))\n",
      "  | AVal.nil => AVal.str (aUtf8 \"nil\")\n",
      "  | v => if aHasUnprintable v then aUnmodelled \"str\" v else AVal.str (aUtf8 (aPrint v))\n",
      "@[simp] def aSym : AVal -> AVal\n",
      "  | AVal.sym s => AVal.sym s\n",
      "  | AVal.str s => aBytesToSym s\n",
      "  | _ => AVal.err \"type\"\n",
      "-- Runtime integer parse (int / string-to-number on strings): skip leading ASCII blanks (9 10 13 32 only),\n",
      "-- optional single '+'/'-', then the maximal run of ASCII digits (value 0 if none); trailing text ignored; arbitrary precision.\n",
      "@[simp] def aSkipWs : List UInt8 -> List UInt8\n",
      "  | c :: t => if c = 32 || c = 10 || c = 13 || c = 9 then aSkipWs t else c :: t\n",
      "  | [] => []\n",
      "@[simp] def aDigitsAcc : List UInt8 -> Int -> Int\n",
      "  | c :: t, acc => if 48 <= c.toNat && c.toNat <= 57 then aDigitsAcc t (acc * 10 + Int.ofNat (c.toNat - 48)) else acc\n",
      "  | [], acc => acc\n",
      "@[simp] def aParseIntChars : List UInt8 -> Int\n",
      "  | 45 :: t => - aDigitsAcc t 0\n",
      "  | 43 :: t => aDigitsAcc t 0\n",
      "  | t => aDigitsAcc t 0\n",
      "@[simp] def aInt : AVal -> AVal\n",
      "  | AVal.int n => AVal.int n\n",
      "  | AVal.str s => AVal.int (aParseIntChars (aSkipWs s))\n",
      "  | AVal.float b => aUnmodelled \"int-float\" (AVal.float b)\n",
      "  | _ => AVal.err \"not-num\"\n",
      "\n"
    ]
  );
}

/**
 * Generate one source of truth for standalone extraction and the self-test module build.
 * Chunks carry their self-test module suffix, but standalone extraction concatenates them in source order.
 */
// local
function xalEmitPreludeParts(): readonly [string, string][] {
  return [
    cons("Core", (xalEmitPreludeAval() + xalEmitPreludeBytesCore())),
    cons("Dec", xalEmitPreludeDecidableEquality()),
    cons("Core", xalEmitPreludeInterpretation()),
    cons("Numbers", xalEmitPreludeNumbers()),
    cons("Equality", xalEmitPreludeValueEquality()),
    cons("Core", xalEmitPreludeDataTagMarker()),
    cons("Equality", (xalEmitPreludeMatching() + xalEmitPreludeMaps())),
    cons("Shape", xalEmitPreludeShapes()),
    cons("Core", xalEmitPreludeTruthIf()),
    cons("Shape", xalEmitPreludeShapePredicates()),
    cons("Vectors", (xalEmitPreludeVectors() + xalEmitPreludeSmallVectors())),
    cons("Equality", xalEmitPreludeListOperations()),
    cons("Text", xalEmitPreludeStrings()),
    cons("", (xalEmitPreludeBytes() + xalEmitPreludeIndexedContainers())),
    cons("Text", xalEmitPreludePrinting()),
    cons("", xalEmitPreludeT18()),
    cons("", xalEmitPreludeT21c())
  ];
}

/** Emit the full prelude in its original declaration order for ordinary extraction. */
export function xalEmitPreludeBody(): string {
  return bytesConcat(
    xalListMap(
      ((p: [string, string]): string => {
        return p[1];
      }),
      xalEmitPreludeParts()
    )
  );
}

/** Alien's Minimal Formal Core Prelude (pure Lean 4 Init only, ZERO Mathlib, ZERO sorry, exact DecidableEq) */
export function xalEmitPrelude(modName: unknown): unknown {
  return bytesConcat(
    [
      "-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
      "namespace ",
      modName,
      "\n\n",
      xalEmitPreludeBody()
    ]
  );
}

/** Emits the standalone shared AlienPrelude.lean module compiled once and imported by extracted bridges. */
export function xalEmitPreludeStandalone(): string {
  return (xalEmitPrelude("AlienPrelude") + "\nend AlienPrelude\n");
}

/** Emits a proof-gate-compliant header importing AlienPrelude without `export` (valid under run_verify.aln). */
export function xalEmitPreludeOpen(modName: unknown): string {
  return bytesConcat(
    [
      "-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
      "import AlienPrelude\n\n",
      "namespace ",
      modName,
      "\n\n",
      "set_option linter.unusedVariables false\n",
      "set_option linter.unusedSectionVars false\n\n",
      "open AlienPrelude\n",
      "variable [AValModel]\n\n"
    ]
  );
}

/** Returns the space-separated export list of all AlienPrelude declarations re-exported into each self-test namespace. */
export function xalEmitPreludeExports(): unknown {
  return bytesConcat(
    [
      "AVal AValModel decAVal decAValList decAValPairs aUnmodelled aUtdInt aTrue aBool aTruth aIsErr aTruth_aBool ",
      "aAdd aSub aMul aDiv aMod aFxModVal aFxHalf aIsFix aFxWrap aFxAddInt ",
      "aFxSubInt aFxMulInt aFxMulHiInt aFxDivInt aFxModInt aFxAndInt aFxOrInt aFxXorInt aFxShlInt aFxShrInt aFxAdd ",
      "aFxSub aFxMul aFxMulHi aFxDiv aFxMod aFxAnd aFxOr aFxXor aFxShl aFxShr aFxShlLit ",
      "aFxShrLit aLt aGt aLe aGe aNumEq aFxLt aFxGt aFxLe aFxGe ",
      "aFxEq aEq aPairListAny aPairListAll aF64ListEq aF32ListEq aValEq aValListEq aMapFwdEq aMapMemEq ",
      "aF64IsNaN aF32IsNaN aF64ListHasNaN aF32ListHasNaN aHasNaN aHasNaNList aHasNaNPairs aIsDataTagStr aHasDataTagIntCmp aHasDataTagIntCmpList aHasDataTagIntCmpMap aEqual aCaseHit aPatEq aPatAnd aPatOr aPatTake aPatDataTag aCons ",
      "aCar aListHeadOr aCdr aCadr aCddr aCaar aCdar aList aNull aNot ",
      "aPairp aNumP aIsFix61 aSymP aStrP aVecP aI64VecP aF64VecP aF32VecP aI32VecP aU8VecP ",
      "aMapP aKeyEq aMapEmpty aMapAnyDataTagCmp aMapAnyDataTagCmp_sym aMapAnyDataTagCmp_str aMapAnyDataTagCmp_nil aMapGetList aMapGet aMapGetOrList aMapGetOr aMapRemoveList aMapPut aMapHasList ",
      "aMapHas aMapDel aMapLen aMapHasB aMapNoDupList aMapNoDup aMapLenN aKeysDisjoint aMapGetList_remove_ne aMapGetOrList_remove_ne aMapHasList_remove_ne aVecRaw aVecRef aVecGetOr ",
      "aVecSet aVecLen aIn61 aIn64 aIsInt aIsNum aGuard aRet61 aGuardTy aGuardUnion aGuardUnmodelled aGuardOptUnmodelled aIsPid aTruth_if_true_nil aIsUnmodelledTag aIsBoolMember aIsUnion aIsFloat aIsStr aIsSym aIsPair aIsList aIsVec aIsPvec aIsMap aIsI64Vec aIsF64Vec aIsF32Vec aIsI32Vec aIsU8Vec aIsOpt aIsTuple aIsVecLen aIsI64VecLen aIsI32VecLen aIsU8VecLen aIsF64VecLen aIsF32VecLen aIsRawStruct aIsBoxedStruct aIsDataTag aI64VecMake aPairListToInts aI64VecFromList aI64VecLen ",
      "aI64VecRef aI64VecSet aSumInts aI64VecSum aI64VecLenTyped aI64VecMakeTyped aI64VecRefTyped aI64VecSetTyped aI64VecLenTyped_set aValToFloat ",
      "aValToF64Bits aF64VecRef aF64VecSet aIntToF32Bits aIntToF32Float aValToF32Bits aI32Wrap aU8Wrap aF32VecMake aPairListToF32Bits ",
      "aF32VecFromList aF32VecLen aF32VecRef aF32VecSet aF32VecAdd aF32VecScale aF32VecDot aF32VecSum aI32VecMake aPairListToI32s ",
      "aI32VecFromList aI32VecLen aI32VecRef aI32VecSet aI32VecAdd aI32VecDot aI32VecSum aU8VecMake aPairListToU8s aU8VecFromList ",
      "aU8VecLen aU8VecRef aU8VecSet aU8FindList aU8VecFind aU8VecSum aI32VecLenTyped aI32VecMakeTyped aI32VecRefTyped aI32VecSetTyped ",
      "aI32VecAddTyped aI32VecDotTyped aI32VecSumTyped aI32VecLenTyped_set aU8VecLenTyped aU8VecMakeTyped aU8VecRefTyped aU8VecSetTyped aU8VecLenTyped_set aU8VecFindTyped ",
      "aF32Cast aF32VecLenTyped aF32VecMakeTyped aF32VecRefTyped aF32VecSetTyped aF32VecLenTyped_set aF32VecAddTyped aF32VecScaleTyped aF32VecLenTyped_scale aF32VecDotTyped ",
      "aF32VecSumTyped aAppend aRevAcc aReverse aLenAcc aLength aNthNat aNth aAssocList aAssoc ",
      "aMemberList aMember aStrLen aStrAppend aFoldSym aSymToStr aStrToSym aNumToStr aSubstring aCharCodeAt ",
      "aLen aAt aPut aEscList aIsQuoteSym aSymBadChar aAllDigits aIntLike aSpanDig aSkipSign ",
      "aFloatTail aFloatFrac aFloatLike aSymNeedsBar aBarEsc aSymRepr aHasUnprintable aHasUnprintableList aPrint aPrintTail ",
      "aPrintItems aPrintItemsTail aStr aSym aSkipWs aDigitsAcc aParseIntChars aInt aBytesToSym ",
      xalEmitPreludeBytesExports(),
      xalEmitPreludeT18Exports(),
      xalEmitPreludeT21cExports()
    ]
  );
}

/** Emits a self-test header importing the precompiled AlienPrelude .olean and re-exporting all prelude names into mod-name. */
export function xalEmitPreludeImport(modName: unknown): unknown {
  return bytesConcat(
    [
      "-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
      "import AlienPrelude\n\n",
      "namespace ",
      modName,
      "\n\n",
      "set_option linter.unusedVariables false\n\n",
      "open AlienPrelude\n",
      "export AlienPrelude (",
      xalEmitPreludeExports(),
      ")\n",
      "namespace AVal\n",
      "export AlienPrelude.AVal (nil int float str sym pair vec rawStruct i64vec f64vec f32vec i32vec u8vec map err strbuf)\n",
      "end AVal\n\n",
      "set_option linter.unusedSectionVars false\n",
      "variable [AValModel]\n\n"
    ]
  );
}

/** Extracts the struct-declaration map from the translator's 4-slot type environment vector. */
export function xalTenvSmap(tenv: unknown): unknown {
  if ((tenv === null)) {
    return null;
  } else {
    return al_at(tenv, 0n);
  }
}

/** Extracts the `data` ADT declaration map from the translator's type environment vector. */
export function xalTenvDmap(tenv: unknown): unknown {
  if ((tenv === null)) {
    return null;
  } else {
    return al_at(tenv, 1n);
  }
}

/** Extracts the constructor-variant lookup map from the translator's type environment vector. */
export function xalTenvVmap(tenv: unknown): unknown {
  if ((tenv === null)) {
    return null;
  } else {
    return al_at(tenv, 2n);
  }
}

/** Extracts the typed struct-operation dispatch map from the translator's type environment vector. */
export function xalTenvSop(tenv: unknown): unknown {
  if ((tenv === null)) {
    return null;
  } else {
    return al_at(tenv, 3n);
  }
}

/** Extracts the Wave-T15 structural record shape registry from slot 5 of `tenv`, or nil when absent. */
export function xalTenvRmap(tenv: unknown): unknown {
  if (((!(tenv === null)) && (al_len(tenv) >= 6n))) {
    return al_at(tenv, 5n);
  } else {
    return null;
  }
}

/** Returns a copy of `tenv` carrying the structural record shape registry `rmap` in slot 5. */
export function xalTenvWithRmap(tenv: unknown, rmap: unknown): unknown {
  if ((tenv === null)) {
    return null;
  } else {
    return [
      al_at(tenv, 0n),
      al_at(tenv, 1n),
      al_at(tenv, 2n),
      al_at(tenv, 3n),
      ((al_len(tenv) >= 5n) ? al_at(tenv, 4n) : null),
      rmap
    ];
  }
}

/** Emits a list of quoted S-expression elements as Lean `AVal` datum expressions. */
export function xalEmitDatumList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xalEmitDatumList(tail(xs), cons(xalEmitDatum(head(xs)), acc));
  }
}

/** Translates a quoted Alien datum (scalar, symbol, vector literal, or pair tree) into a Lean `AVal` literal. */
export function xalEmitDatum(d: unknown): unknown {
  if ((d === null)) {
    return "AVal.nil";
  } else if (al_eq(d, true)) {
    return "aTrue";
  } else if (numberp(d)) {
    return ("(AVal.int " + xalLeanInt(d) + ")");
  } else if (stringp(d)) {
    return ("(AVal.str " + xalLeanBytes(d) + ")");
  } else if (symbolp(d)) {
    return ("(AVal.sym " + xalLeanStr(al_str(d)) + ")");
  } else if (vecp(d)) {
    return ("(AVal.vec [" + xalJoin(xalEmitDatumList(xalVecToList(d), null), ", ") + "])");
  } else if ((pairp(d) && al_eq(head(d), sym("__xa_vec_lit")) && al_truthy(xalProperListP(tail(d))))) {
    return ("(AVal.vec [" + xalJoin(xalEmitDatumList(tail(d), null), ", ") + "])");
  } else if (pairp(d)) {
    return ("(AVal.pair " + xalEmitDatum(head(d)) + " " + xalEmitDatum(tail(d)) + ")");
  } else {
    return "AVal.nil";
  }
}

/** Translates a list of argument expressions into Lean `AVal` expressions in source order. */
export function xalEmitExprList(xs: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xalEmitExprList(tail(xs), nf, intVars, tenv, bvars, cons(xalEmitExpr(head(xs), nf, intVars, tenv, bvars), acc));
  }
}

/** Left-folds a binary Lean function name over emitted argument strings for variadic operators. */
export function xalFoldLeft(op: unknown, items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    return xalFoldLeft(op, tail(items), ("(" + op + " " + acc + " " + head(items) + ")"));
  }
}

/** Right-folds a binary Lean function name (such as `aAppend`) over a reversed argument list. */
export function xalFoldRightRev(op: unknown, ritems: unknown, acc: unknown): unknown {
  if ((ritems === null)) {
    return acc;
  } else {
    return xalFoldRightRev(op, tail(ritems), ("(" + op + " " + head(ritems) + " " + acc + ")"));
  }
}

/** Emits sequential `progn`/`with-arena` expressions via chained Lean `let _ := ...;` bindings. */
export function xalEmitProgn(exprs: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown): unknown {
  if ((exprs === null)) {
    return "AVal.nil";
  } else if ((tail(exprs) === null)) {
    return xalEmitExpr(head(exprs), nf, intVars, tenv, bvars);
  } else {
    return ("(let _ := " + xalEmitExpr(head(exprs), nf, intVars, tenv, bvars) + "; " + xalEmitProgn(tail(exprs), nf, intVars, tenv, bvars) + ")");
  }
}

/** Emits short-circuiting `and` using `aTruth`, returning the final value or `AVal.nil`. */
export function xalEmitAnd(args: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown): unknown {
  if ((args === null)) {
    return "aTrue";
  } else if ((tail(args) === null)) {
    return xalEmitExpr(head(args), nf, intVars, tenv, bvars);
  } else {
    return ("(if aTruth " + xalEmitExpr(head(args), nf, intVars, tenv, bvars) + " then " + xalEmitAnd(tail(args), nf, intVars, tenv, bvars) + " else AVal.nil)");
  }
}

/** Emits short-circuiting `or`, binding each test to `__xal_or` so truthy operands evaluate once. */
export function xalEmitOr(args: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown): unknown {
  if ((args === null)) {
    return "AVal.nil";
  } else if ((tail(args) === null)) {
    return xalEmitExpr(head(args), nf, intVars, tenv, bvars);
  } else {
    return ("(let __xal_or := " + xalEmitExpr(head(args), nf, intVars, tenv, bvars) + "; if aTruth __xal_or then __xal_or else " + xalEmitOr(tail(args), nf, intVars, tenv, bvars) + ")");
  }
}

/** Recognizes an unshadowed `t` cond clause as an unconditional fallback branch. */
export function xalEmitCondDefaultP(test: unknown, intVars: unknown, tenv: unknown, bvars: unknown): unknown {
  return (
    al_eq(test, true) &&
    (al_bool((!(al_truthy(member(test, bvars))))) && al_bool((!(al_truthy(member(test, intVars))))))
  );
}

/** Translates `cond` clauses into nested Lean `if aTruth ... then ... else ...` expressions. */
export function xalEmitCond(clauses: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown): unknown {
  if ((clauses === null)) {
    return "AVal.nil";
  } else {
    const cl = head(clauses);
    const test = head(cl);
    const body = tail(cl);
    const isDef = xalEmitCondDefaultP(test, intVars, tenv, bvars);
    const bstr = ((body === null) ? (al_truthy(isDef) ? "aTrue" : xalEmitExpr(test, nf, intVars, tenv, bvars)) : xalEmitProgn(body, nf, intVars, tenv, bvars));
    if (al_truthy(isDef)) {
      return bstr;
    } else {
      return ("(if aTruth " + xalEmitExpr(test, nf, intVars, tenv, bvars) + " then " + bstr + " else " + xalEmitCond(tail(clauses), nf, intVars, tenv, bvars) + ")");
    }
  }
}

