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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Pushes a sequence onto the FBIP linear-spine verifier stack, passing `tail` only to the final expression. */
export function xaO2LinPushSeq(xs: unknown, tail_2: unknown, active: unknown, shad: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if ((tail(xs) === null)) {
    return cons([head(xs), tail_2, active, shad], stk);
  } else {
    return xaO2LinPushSeq(tail(xs), tail_2, active, shad, cons([head(xs), null, active, shad], stk));
  }
}

/** Pushes non-tail expressions onto the FBIP linear-spine verifier stack. */
export function xaO2LinPushAllNontail(xs: unknown, active: unknown, shad: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaO2LinPushAllNontail(tail(xs), active, shad, cons([head(xs), null, active, shad], stk));
  }
}

/** Validates and pushes `cond` tests (non-tail) and clause bodies onto the FBIP linear-spine verifier stack. */
export function xaO2LinPushCond(cls: unknown, tail_2: unknown, active: unknown, shad: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return cons(true, stk);
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return null;
    } else if ((tail(cl) === null)) {
      return xaO2LinPushCond(tail(cls), tail_2, active, shad, cons([head(cl), null, active, shad], stk));
    } else {
      return xaO2LinPushCond(tail(cls), tail_2, active, shad, cons([head(cl), null, active, shad], xaO2LinPushSeq(tail(cl), tail_2, active, shad, stk)));
    }
  }
}

/** Validates and pushes `case` clause bodies onto the FBIP linear-spine verifier stack. */
export function xaO2LinPushCase(cls: unknown, tail_2: unknown, active: unknown, shad: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return cons(true, stk);
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return null;
    } else {
      return xaO2LinPushCase(tail(cls), tail_2, active, shad, xaO2LinPushSeq(tail(cl), tail_2, active, shad, stk));
    }
  }
}

/** Finds a `let` binding `(tl (cdr active))` that transfers linear-spine ownership from `active` to `tl`. */
export function xaO2LinFindCdrAlias(bnds: unknown, active: unknown, shad: unknown, idx: unknown): unknown {
  if (((bnds === null) || (!(xaSbHasP("cdr", shad) === null)))) {
    return null;
  } else {
    const b = head(bnds);
    if (al_truthy(xaO2IsCdrOfP(nth(1n, b), active))) {
      return cons(idx, al_str(xaMacBndVar(b)));
    } else {
      return xaO2LinFindCdrAlias(tail(bnds), active, shad, (idx + 1n));
    }
  }
}

/** Collects all `let` RHSs other than the `cdr`-transfer binding for non-tail linearity checking. */
export function xaO2LinOtherRhss(bnds: unknown, skip: unknown, idx: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return reverse(acc);
  } else if (al_equal(idx, skip)) {
    return xaO2LinOtherRhss(tail(bnds), skip, (idx + 1n), acc);
  } else {
    return xaO2LinOtherRhss(tail(bnds), skip, (idx + 1n), cons(nth(1n, head(bnds)), acc));
  }
}

/** FBIP linear-spine step for `let`: handles ownership transfer via `(tl (cdr active))` when `active` is dead afterward. */
export function xaO2LinLet(args: unknown, tail_2: unknown, active: unknown, shad: unknown, rem: unknown): unknown {
  if (((pairp(args) === null) ||
    (pairp(tail(args)) === null) ||
    (xaO2ScLetBndsOkP(head(args)) === null))) {
    return null;
  } else {
    const bnds = head(args);
    const lbody = tail(args);
    const nshad = xaSymSetAddList(xaO2LetBndNames(bnds, null), shad);
    const ahit = (al_truthy(active) ? xaO2LinFindCdrAlias(bnds, active, shad, 0n) : null);
    if ((ahit === null)) {
      const isshad = (al_truthy(active) ? xaO2BndNamesHasP(bnds, active) : null);
      const nact = (al_truthy(isshad) ? null : active);
      const s1 = xaO2LinPushSeq(lbody, tail_2, nact, nshad, rem);
      return cons(true, xaO2LinPushAllNontail(xaO2CollectRhss(bnds, null), active, shad, s1));
    } else {
      const aidx = head(ahit);
      const aname = tail(ahit);
      if (al_truthy(xaO2LetOtherBindsP(bnds, aidx, 0n, aname))) {
        return null;
      } else if (((!(al_equal(aname, active))) && al_truthy(xaExprsUseVarP(lbody, active)))) {
        return null;
      } else {
        const orhs = xaO2LinOtherRhss(bnds, aidx, 0n, null);
        const s1 = xaO2LinPushSeq(lbody, tail_2, aname, nshad, rem);
        return cons(true, xaO2LinPushAllNontail(orhs, active, shad, s1));
      }
    }
  }
}

/** FBIP linear-spine step for `let*`: tracks sequential `cdr` ownership transfer and variable shadowing. */
export function xaO2LinLetstar(args: unknown, tail_2: unknown, active: unknown, shad: unknown, rem: unknown): unknown {
  if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
    return null;
  } else {
    const bnds = head(args);
    const lbody = tail(args);
    if ((bnds === null)) {
      return cons(true, xaO2LinPushSeq(lbody, tail_2, active, shad, rem));
    } else {
      const b0 = head(bnds);
      if (((pairp(b0) === null) || (pairp(tail(b0)) === null) || (symbolp(xaMacBndVar(b0)) === null))) {
        return null;
      } else {
        const v0 = al_str(xaMacBndVar(b0));
        const rhs0 = nth(1n, b0);
        const rest = tail(bnds);
        const rscope = ((rest === null) ? lbody : [cons(sym("let*"), cons(rest, lbody))]);
        const nshad = xaAvlPut(v0, true, shad);
        if ((al_truthy(active) && (xaSbHasP("cdr", shad) === null) && al_truthy(xaO2IsCdrOfP(rhs0, active)))) {
          if (((!(al_equal(v0, active))) && al_truthy(xaExprsUseVarP(rscope, active)))) {
            return null;
          } else {
            return cons(true, xaO2LinPushSeq(rscope, tail_2, v0, nshad, rem));
          }
        } else {
          const nact = ((al_truthy(active) && al_equal(v0, active)) ? null : active);
          const s1 = xaO2LinPushSeq(rscope, tail_2, nact, nshad, rem);
          return cons(true, cons([rhs0, null, active, shad], s1));
        }
      }
    }
  }
}

/**
 * Classifies parameter `k` in a self-TCO call as pass-through (`0`), `(cons e active)` (`1`), or reusable
 * `(cons e (cdr active))` (`2`).
 */
export function xaO2LinSelfArgK(ak: unknown, active: unknown, shad: unknown): unknown {
  if (al_truthy(xaO2IsVarP(ak, active))) {
    return cons(0n, null);
  } else if (((xaSbHasP("cdr", shad) === null) && al_truthy(xaO2IsCdrOfP(ak, active)))) {
    return cons(0n, null);
  } else if ((pairp(ak) &&
    symbolp(head(ak)) &&
    al_equal(al_str(head(ak)), "cons") &&
    (xaSbHasP("cons", shad) === null) &&
    al_equal(xaListLen(tail(ak)), 2n))) {
    const e = nth(1n, ak);
    const tl = nth(2n, ak);
    if (al_truthy(xaO2IsVarP(tl, active))) {
      return cons(1n, e);
    } else if (((xaSbHasP("cdr", shad) === null) && al_truthy(xaO2IsCdrOfP(tl, active)))) {
      return cons(2n, e);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Pushes all self-TCO call arguments other than linear parameter `k` as non-tail escape checks. */
export function xaO2LinPushOtherArgs(args: unknown, idx: unknown, k: unknown, active: unknown, shad: unknown, stk: unknown): unknown {
  if ((args === null)) {
    return stk;
  } else if (al_equal(idx, k)) {
    return xaO2LinPushOtherArgs(tail(args), (idx + 1n), k, active, shad, stk);
  } else {
    return xaO2LinPushOtherArgs(tail(args), (idx + 1n), k, active, shad, cons([head(args), null, active, shad], stk));
  }
}

/**
 * Explicit-stack FBIP linear-spine checker proving a list parameter never escapes and has at least one
 * reusable `(cons e (cdr xs))` self-TCO.
 */
export function xaO2LinLoop(stk: unknown, fname: unknown, arity: unknown, k: unknown, hasReuse: unknown): unknown {
  if ((stk === null)) {
    return hasReuse;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const expr = nth(0n, it);
    const tail_2 = nth(1n, it);
    const active = nth(2n, it);
    const shad = nth(3n, it);
    if (symbolp(expr)) {
      if ((al_truthy(active) && al_equal(al_str(expr), active))) {
        return null;
      } else {
        return xaO2LinLoop(rem, fname, arity, k, hasReuse);
      }
    } else if ((pairp(expr) === null)) {
      return xaO2LinLoop(rem, fname, arity, k, hasReuse);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaO2LinLoop(xaO2LinPushAllNontail(expr, active, shad, rem), fname, arity, k, hasReuse);
      } else {
        const hn = al_str(hd);
        if ((al_truthy(active) && al_equal(hn, active))) {
          return null;
        } else if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaO2LinLoop(rem, fname, arity, k, hasReuse);
        } else if (al_equal(hn, "with-arena")) {
          if ((al_truthy(active) && al_truthy(xaExprsUseVarP(args, active)))) {
            return null;
          } else {
            return xaO2LinLoop(xaO2LinPushAllNontail(args, null, shad, rem), fname, arity, k, hasReuse);
          }
        } else if (al_equal(hn, "__xa_uniq")) {
          return xaO2LinLoop((pairp(tail(args)) ? cons([nth(1n, args), tail_2, active, shad], rem) : rem), fname, arity, k, hasReuse);
        } else if (al_equal(hn, "if")) {
          return xaO2LinIf(args, tail_2, active, shad, rem, fname, arity, k, hasReuse);
        } else if ((al_equal(hn, "and") || al_equal(hn, "or") || al_equal(hn, "progn"))) {
          return xaO2LinLoop(xaO2LinPushSeq(args, tail_2, active, shad, rem), fname, arity, k, hasReuse);
        } else if (al_equal(hn, "cond")) {
          const cr = xaO2LinPushCond(args, tail_2, active, shad, rem);
          if ((cr === null)) {
            return null;
          } else {
            return xaO2LinLoop(tail(cr), fname, arity, k, hasReuse);
          }
        } else if (al_equal(hn, "case")) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
            return null;
          } else {
            const cr = xaO2LinPushCase(tail(args), tail_2, active, shad, cons([head(args), null, active, shad], rem));
            if ((cr === null)) {
              return null;
            } else {
              return xaO2LinLoop(tail(cr), fname, arity, k, hasReuse);
            }
          }
        } else if (al_equal(hn, "let")) {
          const lr = xaO2LinLet(args, tail_2, active, shad, rem);
          if ((lr === null)) {
            return null;
          } else {
            return xaO2LinLoop(tail(lr), fname, arity, k, hasReuse);
          }
        } else if (al_equal(hn, "let*")) {
          const lr = xaO2LinLetstar(args, tail_2, active, shad, rem);
          if ((lr === null)) {
            return null;
          } else {
            return xaO2LinLoop(tail(lr), fname, arity, k, hasReuse);
          }
        } else if (al_equal(hn, "mv-let")) {
          if (((pairp(args) === null) ||
            (pairp(tail(args)) === null) ||
            (pairp(tail(tail(args))) === null) ||
            (xaO2ScAllSymsP(head(args)) === null))) {
            return null;
          } else {
            const vars = head(args);
            const nact = ((al_truthy(active) && al_truthy(xaEuvSymInListP(vars, active))) ? null : active);
            const nshad = xaSymSetAddList(vars, shad);
            const s1 = xaO2LinPushSeq(tail(tail(args)), tail_2, nact, nshad, rem);
            return xaO2LinLoop(cons([nth(1n, args), null, active, shad], s1), fname, arity, k, hasReuse);
          }
        } else if (al_equal(hn, "lambda")) {
          if (((pairp(args) === null) || (xaO2ScAllSymsP(head(args)) === null))) {
            return null;
          } else if ((al_truthy(active) &&
            (!(al_truthy(xaEuvSymInListP(head(args), active)))) &&
            al_truthy(xaExprsUseVarP(tail(args), active)))) {
            return null;
          } else {
            const nshad = xaSymSetAddList(head(args), shad);
            return xaO2LinLoop(xaO2LinPushAllNontail(tail(args), null, nshad, rem), fname, arity, k, hasReuse);
          }
        } else if (al_equal(hn, "__xa_setq")) {
          if (((pairp(args) === null) || (symbolp(head(args)) === null) || (pairp(tail(args)) === null))) {
            return null;
          } else if ((al_truthy(active) && al_equal(al_str(head(args)), active))) {
            return null;
          } else {
            return xaO2LinLoop(cons([nth(1n, args), null, active, shad], rem), fname, arity, k, hasReuse);
          }
        } else if ((al_truthy(active) && al_truthy(xaO2LinSafeReadP(hn, args, active, shad)))) {
          return xaO2LinLoop(rem, fname, arity, k, hasReuse);
        } else if ((al_equal(hn, fname) && (xaSbHasP(hn, shad) === null))) {
          if (((tail_2 === null) || (active === null) || (!(al_equal(xaListLen(args), arity))))) {
            return null;
          } else {
            const akres = xaO2LinSelfArgK(nth(k, args), active, shad);
            if ((akres === null)) {
              return null;
            } else {
              const kind = head(akres);
              const nreuse = (al_equal(kind, 2n) ? true : hasReuse);
              const s1 = xaO2LinPushOtherArgs(args, 0n, k, active, shad, rem);
              const s2 = (al_equal(kind, 0n) ? s1 : cons([tail(akres), null, active, shad], s1));
              return xaO2LinLoop(s2, fname, arity, k, nreuse);
            }
          }
        } else {
          return xaO2LinLoop(xaO2LinPushAllNontail(args, active, shad, rem), fname, arity, k, hasReuse);
        }
      }
    }
  }
}

/** FBIP linear-spine step for 2- and 3-arg `if`, keeping condition non-tail and propagating `tail` to branches. */
export function xaO2LinIf(args: unknown, tail_2: unknown, active: unknown, shad: unknown, rem: unknown, fname: unknown, arity: unknown, k: unknown, hasReuse: unknown): unknown {
  const argc = xaListLen(args);
  if (al_equal(argc, 2n)) {
    const s1 = cons([nth(1n, args), tail_2, active, shad], rem);
    return xaO2LinLoop(cons([head(args), null, active, shad], s1), fname, arity, k, hasReuse);
  } else if (al_equal(argc, 3n)) {
    const s1 = cons([nth(2n, args), tail_2, active, shad], rem);
    const s2 = cons([nth(1n, args), tail_2, active, shad], s1);
    return xaO2LinLoop(cons([head(args), null, active, shad], s2), fname, arity, k, hasReuse);
  } else {
    return xaO2LinLoop(xaO2LinPushAllNontail(args, active, shad, rem), fname, arity, k, hasReuse);
  }
}

/** Whitelist of non-escaping reads (`car`, `null`, `pairp`) permitted on an active FBIP linear-spine variable. */
export function xaO2LinSafeReadP(hn: unknown, args: unknown, active: unknown, shad: unknown): unknown {
  if (((!(xaSbHasP(hn, shad) === null)) || (!(al_equal(xaListLen(args), 1n))))) {
    return null;
  } else {
    const a0 = head(args);
    if (al_equal(hn, "car")) {
      return xaO2IsVarP(a0, active);
    } else if ((al_equal(hn, "null") || al_equal(hn, "pairp"))) {
      return al_or(
        xaO2IsVarP(a0, active),
        () => ((xaSbHasP("cdr", shad) === null) ? xaO2IsCdrOfP(a0, active) : null)
      );
    } else {
      return null;
    }
  }
}

/** Verifies whether parameter `k` of a function satisfies FBIP linear-spine ownership across its body. */
export function xaO2CheckLinearBody(fname: unknown, arity: unknown, k: unknown, pname: unknown, params: unknown, body: unknown): unknown {
  const shad0 = xaSymSetAddList(params, null);
  return xaO2LinLoop(xaO2LinPushSeq(body, true, pname, shad0, null), fname, arity, k, null);
}

/** Ensures `car`, `cdr`, `null`, and `pairp` are unshadowed before certifying a function for FBIP linear-spine reuse. */
export function xaO2LinReadsUnshadowedP(bs: unknown): unknown {
  return (
    al_bool((xaO2ShadowedP("car", bs) === null)) &&
    (
      al_bool((xaO2ShadowedP("cdr", bs) === null)) &&
      (
        al_bool((xaO2ShadowedP("null", bs) === null)) &&
        al_bool((xaO2ShadowedP("pairp", bs) === null))
      )
    )
  );
}

/** Computes initial per-parameter FBIP linear-spine candidate flags for unmutated, uncaptured parameters. */
export function xaO2LinInitFlags(fname: unknown, arity: unknown, params: unknown, idx: unknown, allparams: unknown, body: unknown, mset: unknown, cset: unknown, has1: unknown, acc: unknown, bs: unknown): unknown {
  if ((params === null)) {
    if (al_truthy(has1)) {
      return cons(true, reverse(acc));
    } else {
      return null;
    }
  } else {
    const pn = al_str(head(params));
    const ok = (
      (xaSbHasP(pn, mset) === null)
        ? (
          (xaSbHasP(pn, cset) === null)
            ? (
              al_truthy(xaO2LinReadsUnshadowedP(bs))
                ? xaO2CheckLinearBody(fname, arity, idx, pn, allparams, body)
                : null
            )
            : null
        )
        : null
    );
    const flg = (al_truthy(ok) ? 1n : 0n);
    const nh = (al_truthy(ok) ? true : has1);
    return xaO2LinInitFlags(fname, arity, tail(params), (idx + 1n), allparams, body, mset, cset, nh, cons(flg, acc), bs);
  }
}

/** Spine-walking step for `xa-o2-body-mentions-tbl-loop` pushing only nested compound subforms onto `stk`. */
export function xaO2BodyMentionsSpine(e: unknown, stk: unknown, tbl: unknown): unknown {
  if (pairp(e)) {
    const hd = head(e);
    if (symbolp(hd)) {
      if (al_truthy(xaSbHasP(al_str(hd), tbl))) {
        return true;
      } else {
        return xaO2BodyMentionsSpine(tail(e), stk, tbl);
      }
    } else if (pairp(hd)) {
      return xaO2BodyMentionsSpine(tail(e), cons(hd, stk), tbl);
    } else {
      return xaO2BodyMentionsSpine(tail(e), stk, tbl);
    }
  } else if ((symbolp(e) && al_truthy(xaSbHasP(al_str(e), tbl)))) {
    return true;
  } else {
    return xaO2BodyMentionsTblLoop(stk, tbl);
  }
}

/** Fast O(AST) membership scan returning true if any symbol in `stk` appears as a key in `tbl`. */
export function xaO2BodyMentionsTblLoop(stk: unknown, tbl: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (pairp(e)) {
      return xaO2BodyMentionsSpine(e, rem, tbl);
    } else if (symbolp(e)) {
      if (al_truthy(xaSbHasP(al_str(e), tbl))) {
        return true;
      } else {
        return xaO2BodyMentionsTblLoop(rem, tbl);
      }
    } else {
      return xaO2BodyMentionsTblLoop(rem, tbl);
    }
  }
}

/**
 * Explicit-stack single-pass bitmask scan of a function body for FBIP eligibility:
 * bit 0 = self-call `fname`, bit 1 = `cons`, bit 2 = vector-set/`put`/`axpy`, bit 3 = `map-put`/`put`, bit 4 = `reverse`.
 * Walks all sub-forms without skipping `quote`/`__xa_vec_lit` heads so executable `(case k (quote ...))` /
 * `(let ((quote ...)))` forms are never missed; exact FBIP verifiers run next on matching candidates.
 */
export function xaO2FbipBodyMaskLoop(stk: unknown, fname: unknown, mask: unknown): unknown {
  if (((stk === null) || (mask === 31n))) {
    return mask;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if ((pairp(e) === null)) {
      return xaO2FbipBodyMaskLoop(rem, fname, mask);
    } else {
      const hd = head(e);
      if (symbolp(hd)) {
        const hn = al_str(hd);
        const m1 = (al_equal(hn, fname) ? (mask | 1n) : mask);
        const m2 = (al_equal(hn, "cons") ? (m1 | 2n) : (al_equal(hn, "put") ? (m1 | 12n) : (al_equal(hn, "map-put") ? (m1 | 8n) : (al_equal(hn, "reverse") ? (m1 | 16n) : ((al_equal(hn, "i64-vec-set") ||
          al_equal(hn, "vec-set") ||
          al_equal(hn, "f64-vec-set") ||
          al_equal(hn, "f32-vec-set") ||
          al_equal(hn, "i32-vec-set") ||
          al_equal(hn, "u8-vec-set") ||
          al_equal(hn, "u8-vec-set-u16") ||
          al_equal(hn, "u8-vec-set-u32") ||
          al_equal(hn, "u8-vec-set-u56") ||
          al_equal(hn, "f64-vec-axpy")) ? (m1 | 4n) : m1)))));
        return xaO2FbipBodyMaskLoop(cons(tail(e), rem), fname, m2);
      } else {
        return xaO2FbipBodyMaskLoop(cons(hd, cons(tail(e), rem)), fname, mask);
      }
    }
  }
}

/**
 * Verifies an external call-site argument builds a freshly owned list spine (`nil`, `list`, or nested
 * `cons` ending in fresh spine).
 */
export function xaO2FreshSpineP(expr: unknown, shad: unknown, mod: unknown): unknown {
  if ((expr === null)) {
    return true;
  } else if (symbolp(expr)) {
    return (al_equal(al_str(expr), "nil") && al_bool((xaSbHasP("nil", shad) === null)));
  } else if ((pairp(expr) === null)) {
    return null;
  } else {
    const hd = head(expr);
    if ((symbolp(hd) === null)) {
      return null;
    } else {
      const hn = al_str(hd);
      if (al_equal(hn, "list")) {
        return (
          al_bool((xaSbHasP("list", shad) === null)) &&
          al_bool((xaSbGet("list", xaCmodXcmfuns(mod)) === null))
        );
      } else if (al_equal(hn, "cons")) {
        if (((xaSbHasP("cons", shad) === null) &&
          (xaSbGet("cons", xaCmodXcmfuns(mod)) === null) &&
          pairp(tail(expr)) &&
          pairp(tail(tail(expr))) &&
          (tail(tail(tail(expr))) === null))) {
          return xaO2FreshSpineP(nth(2n, expr), shad, mod);
        } else {
          return null;
        }
      } else if (al_equal(hn, "quote")) {
        return (
          pairp(tail(expr)) &&
          (al_bool((nth(1n, expr) === null)) && al_bool((tail(tail(expr)) === null)))
        );
      } else {
        return null;
      }
    }
  }
}

/** Intersects an external call site's fresh-spine proofs against a callee's FBIP linear-spine parameter flags. */
export function xaO2LinMergeExt(args: unknown, flags: unknown, shad: unknown, mod: unknown, acc: unknown): unknown {
  if ((flags === null)) {
    return reverse(acc);
  } else {
    const flg = head(flags);
    if (al_equal(flg, 0n)) {
      return xaO2LinMergeExt(tail(args), tail(flags), shad, mod, cons(0n, acc));
    } else if (al_truthy(xaO2FreshSpineP(head(args), shad, mod))) {
      return xaO2LinMergeExt(tail(args), tail(flags), shad, mod, cons(1n, acc));
    } else {
      return xaO2LinMergeExt(tail(args), tail(flags), shad, mod, cons(0n, acc));
    }
  }
}

/**
 * Records a direct call site against the FBIP linear-spine table, marking escape on arity mismatch and
 * skipping self-calls.
 */
export function xaO2LinRecordCall(hname: unknown, args: unknown, curfn: unknown, shad: unknown, mod: unknown, tbl: unknown): unknown {
  const hit = xaSbGet(hname, tbl);
  if ((hit === null)) {
    return tbl;
  } else {
    const ent = tail(hit);
    if (al_equal(nth(1n, ent), 1n)) {
      return tbl;
    } else {
      const frec = tail(xaSbGet(hname, xaCmodXcmfuns(mod)));
      if ((!(al_equal(xaListLen(args), nth(1n, frec))))) {
        return xaFpMarkEscape(hname, tbl);
      } else if (al_equal(hname, curfn)) {
        return tbl;
      } else {
        const nflags = xaO2LinMergeExt(args, nth(2n, ent), shad, mod, null);
        return xaSbPut(hname, [1n, 0n, nflags], tbl);
      }
    }
  }
}

/**
 * Explicit-stack call-site and escape scanner verifying all external callers pass fresh spines to FBIP
 * linear-spine callees.
 */
export function xaO2LinScanLoop(stk: unknown, curfn: unknown, mod: unknown, tbl: unknown): unknown {
  if ((stk === null)) {
    return tbl;
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const expr = head(top);
    const shad = tail(top);
    if (symbolp(expr)) {
      const nm = al_str(expr);
      if ((xaSbHasP(nm, shad) === null)) {
        return xaO2LinScanLoop(rem, curfn, mod, xaFpMarkEscape(nm, tbl));
      } else {
        return xaO2LinScanLoop(rem, curfn, mod, tbl);
      }
    } else if ((pairp(expr) === null)) {
      return xaO2LinScanLoop(rem, curfn, mod, tbl);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaO2LinScanLoop(xaPushExprsWith(shad, rem, expr), curfn, mod, tbl);
      } else {
        const hn = al_str(hd);
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaO2LinScanLoop(rem, curfn, mod, tbl);
        } else if (al_equal(hn, "case")) {
          return xaO2LinScanLoop(cons(cons(head(args), shad), xaPushCaseClauses(tail(args), shad, rem)), curfn, mod, tbl);
        } else if (al_equal(hn, "let")) {
          const bnds = head(args);
          const s1 = xaPushLetRhss(bnds, shad, rem);
          const nshad = xaSymSetAddList(xaO2LetBndNames(bnds, null), shad);
          return xaO2LinScanLoop(xaPushExprsWith(nshad, s1, tail(args)), curfn, mod, tbl);
        } else if (al_equal(hn, "let*")) {
          const res = xaO2OrdPushLetstar(head(args), shad, rem);
          return xaO2LinScanLoop(xaPushExprsWith(head(res), tail(res), tail(args)), curfn, mod, tbl);
        } else if (al_equal(hn, "mv-let")) {
          const s1 = cons(cons(nth(1n, args), shad), rem);
          const nshad = xaSymSetAddList(head(args), shad);
          return xaO2LinScanLoop(xaPushExprsWith(nshad, s1, tail(tail(args))), curfn, mod, tbl);
        } else if (al_equal(hn, "lambda")) {
          const nshad = xaSymSetAddList(head(args), shad);
          return xaO2LinScanLoop(xaPushExprsWith(nshad, rem, tail(args)), curfn, mod, tbl);
        } else if (al_equal(hn, "cond")) {
          return xaO2LinScanLoop(xaPushCondClauses(args, shad, rem), curfn, mod, tbl);
        } else if (al_equal(hn, "__xa_setq")) {
          return xaO2LinScanLoop(cons(cons(nth(1n, args), shad), rem), curfn, mod, tbl);
        } else {
          const tbl2 = ((xaSbHasP(hn, shad) === null) ? xaO2LinRecordCall(hn, args, curfn, shad, mod, tbl) : tbl);
          return xaO2LinScanLoop(xaPushExprsWith(shad, rem, args), curfn, mod, tbl2);
        }
      }
    }
  }
}

/** Scans every function body in the module to validate external callers of FBIP linear-spine candidates. */
export function xaO2LinScanDefuns(names: unknown, mod: unknown, tbl: unknown): unknown {
  if ((names === null)) {
    return tbl;
  } else {
    const fn = head(names);
    const frec = tail(xaSbGet(fn, xaCmodXcmfuns(mod)));
    const body = nth(3n, frec);
    if ((xaO2BodyMentionsTblLoop(body, tbl) === null)) {
      return xaO2LinScanDefuns(tail(names), mod, tbl);
    } else {
      const shad0 = xaSymSetAddList(nth(2n, frec), null);
      const stk0 = xaPushExprsWith(shad0, null, body);
      const tbl2 = xaO2LinScanLoop(stk0, fn, mod, tbl);
      return xaO2LinScanDefuns(tail(names), mod, tbl2);
    }
  }
}

/**
 * Rejects FBIP linear-spine analysis module-wide if any user function redefines `car`, `cdr`, `cons`,
 * `null`, or `pairp`.
 */
export function xaO2LinOpsShadowedP(funs: unknown): unknown {
  return (
    al_bool((!(xaSbGet("car", funs) === null))) ||
    (
      al_bool((!(xaSbGet("cdr", funs) === null))) ||
      (
        al_bool((!(xaSbGet("cons", funs) === null))) ||
        (al_bool((!(xaSbGet("null", funs) === null))) || al_bool((!(xaSbGet("pairp", funs) === null))))
      )
    )
  );
}

/** Collects parameter names whose finalized FBIP linear-ownership flag remained `1`. */
export function xaO2LinCollectNames(params: unknown, flags: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return reverse(acc);
  } else if (al_equal(head(flags), 1n)) {
    return xaO2LinCollectNames(tail(params), tail(flags), cons(al_str(head(params)), acc));
  } else {
    return xaO2LinCollectNames(tail(params), tail(flags), acc);
  }
}

/** Extracts proven linear-spine parameter name lists for called, non-escaped functions into the FBIP table. */
export function xaO2LinFinalize(names: unknown, funs: unknown, rawtbl: unknown, out: unknown): unknown {
  if ((names === null)) {
    return out;
  } else {
    const fn = head(names);
    const hit = xaSbGet(fn, rawtbl);
    if ((hit === null)) {
      return xaO2LinFinalize(tail(names), funs, rawtbl, out);
    } else {
      const ent = tail(hit);
      if ((al_equal(nth(0n, ent), 1n) && al_equal(nth(1n, ent), 0n))) {
        const params = nth(2n, tail(xaSbGet(fn, funs)));
        const pnames = xaO2LinCollectNames(params, nth(2n, ent), null);
        if ((pnames === null)) {
          return xaO2LinFinalize(tail(names), funs, rawtbl, out);
        } else {
          return xaO2LinFinalize(tail(names), funs, rawtbl, xaSbPut(fn, pnames, out));
        }
      } else {
        return xaO2LinFinalize(tail(names), funs, rawtbl, out);
      }
    }
  }
}

/**
 * Verifies an external argument expression allocates a fresh, unaliased vector (`vec`, `vec-make`, `(apply vec ...)`,
 * `*-vec-make`/`from-list`/`set`/`add`/`scale`/`axpy`).
 */
export function xaO2FreshVecP(expr: unknown, shad: unknown, mod: unknown): unknown {
  const uexpr = (
    (pairp(expr) &&
      symbolp(head(expr)) &&
      al_equal(al_str(head(expr)), "__xa_uniq") &&
      pairp(tail(tail(expr))))
      ? nth(2n, expr)
      : expr
  );
  if (((pairp(uexpr) === null) || (symbolp(head(uexpr)) === null))) {
    return null;
  } else {
    const hn = al_str(head(uexpr));
    const funs = xaCmodXcmfuns(mod);
    if (((!(xaSbHasP(hn, shad) === null)) || (!(xaSbGet(hn, funs) === null)))) {
      return null;
    } else {
      const argc = xaListLen(tail(uexpr));
      if (al_equal(hn, "vec")) {
        return true;
      } else if ((al_equal(hn, "apply") && (argc >= 2n) && symbolp(nth(1n, uexpr)))) {
        const fnm = al_str(nth(1n, uexpr));
        return (
          al_equal(fnm, "__xa_b_vec") ||
          (
            al_equal(fnm, "vec") &&
            (al_bool((xaSbHasP(fnm, shad) === null)) && al_bool((xaSbGet(fnm, funs) === null)))
          )
        );
      } else if (al_equal(argc, 1n)) {
        return xaStrIn(
          hn,
          "i64-vec-from-list",
          "f64-vec-from-list",
          "f32-vec-from-list",
          "i32-vec-from-list",
          "u8-vec-from-list"
        );
      } else if (al_equal(argc, 2n)) {
        return xaStrIn(
          hn,
          "vec-make",
          "i64-vec-make",
          "f64-vec-make",
          "f64-vec-add",
          "f64-vec-mul",
          "f64-vec-scale",
          "f32-vec-make",
          "f32-vec-add",
          "f32-vec-scale",
          "i32-vec-make",
          "i32-vec-add",
          "u8-vec-make"
        );
      } else if (al_equal(argc, 3n)) {
        return xaStrIn(
          hn,
          "i64-vec-set",
          "vec-set",
          "f64-vec-set",
          "f64-vec-axpy",
          "f32-vec-set",
          "i32-vec-set",
          "u8-vec-set",
          "u8-vec-set-u16",
          "u8-vec-set-u32",
          "u8-vec-set-u56"
        );
      } else {
        return null;
      }
    }
  }
}

/** Pushes a sequence onto the FBIP flat-vector linear-ownership stack, forwarding `tail` only to the last form. */
export function xaO2VlinPushSeq(xs: unknown, tail_2: unknown, active: unknown, shad: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if ((tail(xs) === null)) {
    return cons([head(xs), tail_2, active, shad], stk);
  } else {
    return xaO2VlinPushSeq(tail(xs), tail_2, active, shad, cons([head(xs), null, active, shad], stk));
  }
}

/** Pushes non-tail expressions onto the FBIP flat-vector linear-ownership stack. */
export function xaO2VlinPushNontail(xs: unknown, active: unknown, shad: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaO2VlinPushNontail(tail(xs), active, shad, cons([head(xs), null, active, shad], stk));
  }
}

/** Pushes all self-TCO arguments except flat-vector parameter `k` as non-tail non-escape checks. */
export function xaO2VlinPushOtherArgs(args: unknown, idx: unknown, k: unknown, active: unknown, shad: unknown, stk: unknown): unknown {
  if ((args === null)) {
    return stk;
  } else if (al_equal(idx, k)) {
    return xaO2VlinPushOtherArgs(tail(args), (idx + 1n), k, active, shad, stk);
  } else {
    return xaO2VlinPushOtherArgs(tail(args), (idx + 1n), k, active, shad, cons([head(args), null, active, shad], stk));
  }
}

/** Validates and pushes `cond` tests (non-tail) and clause bodies onto the FBIP flat-vector linearity stack. */
export function xaO2VlinPushCond(cls: unknown, tail_2: unknown, active: unknown, shad: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return cons(true, stk);
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return null;
    } else {
      const s1 = (pairp(tail(cl)) ? xaO2VlinPushSeq(tail(cl), tail_2, active, shad, stk) : stk);
      return xaO2VlinPushCond(tail(cls), tail_2, active, shad, cons([head(cl), null, active, shad], s1));
    }
  }
}

/** Validates and pushes `case` clause bodies onto the FBIP flat-vector linearity stack. */
export function xaO2VlinPushCase(cls: unknown, tail_2: unknown, active: unknown, shad: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return cons(true, stk);
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return null;
    } else {
      return xaO2VlinPushCase(tail(cls), tail_2, active, shad, xaO2VlinPushSeq(tail(cl), tail_2, active, shad, stk));
    }
  }
}

/** Verifies `let` bindings have bare symbol binders before FBIP flat-vector linearity analysis. */
export function xaO2VlinLetBndsOkP(bnds: unknown): unknown {
  if ((bnds === null)) {
    return true;
  } else {
    const b = head(bnds);
    if ((pairp(b) && symbolp(head(b)) && pairp(tail(b)))) {
      return xaO2VlinLetBndsOkP(tail(bnds));
    } else {
      return null;
    }
  }
}

/** Sequentially queues `let*` RHSs and tracks shadowing of the active FBIP flat-vector variable. */
export function xaO2VlinLetstarStep(bnds: unknown, lbody: unknown, tail_2: unknown, active: unknown, shad: unknown, rem: unknown): unknown {
  if ((bnds === null)) {
    return cons(true, xaO2VlinPushSeq(lbody, tail_2, active, shad, rem));
  } else {
    const b0 = head(bnds);
    if (((pairp(b0) === null) || (symbolp(head(b0)) === null) || (pairp(tail(b0)) === null))) {
      return null;
    } else {
      const v0 = al_str(head(b0));
      const nact = ((al_truthy(active) && al_equal(v0, active)) ? null : active);
      const nshad = xaAvlPut(v0, true, shad);
      return xaO2VlinLetstarStep(tail(bnds), lbody, tail_2, nact, nshad, cons([nth(1n, b0), null, active, shad], rem));
    }
  }
}

/**
 * Whitelist of non-escaping vector reads (`*-vec-len`/`sum`/`ref`/`dot`/`find`/`p`, `at`, `len`) allowed on
 * an active FBIP vector.
 */
export function xaO2VlinSafeReadPush(hn: unknown, args: unknown, active: unknown, shad: unknown, funs: unknown, rem: unknown): unknown {
  if (((!(xaSbHasP(hn, shad) === null)) || (!(xaSbGet(hn, funs) === null)))) {
    return null;
  } else {
    const argc = xaListLen(args);
    if (al_equal(argc, 1n)) {
      if ((al_truthy(xaStrIn(
          hn,
          "i64-vec-len",
          "i64-vec-sum",
          "vec-len",
          "f64-vec-len",
          "f64-vec-sum",
          "f64-vecp",
          "f32-vec-len",
          "f32-vec-sum",
          "f32-vecp",
          "i32-vec-len",
          "i32-vec-sum",
          "i32-vecp",
          "u8-vec-len",
          "u8-vec-sum",
          "u8-vecp",
          "len",
          "vecp",
          "i64-vecp"
        )) &&
        al_truthy(xaO2IsVarP(head(args), active)))) {
        return cons(true, rem);
      } else {
        return null;
      }
    } else if (al_equal(argc, 2n)) {
      if (al_truthy(xaStrIn(
        hn,
        "i64-vec-ref",
        "vec-ref",
        "f64-vec-ref",
        "f32-vec-ref",
        "i32-vec-ref",
        "u8-vec-ref",
        "u8-vec-u16-at",
        "u8-vec-u32-at",
        "u8-vec-u56-at",
        "at"
      ))) {
        if (al_truthy(xaO2IsVarP(head(args), active))) {
          return cons(true, cons([nth(1n, args), null, active, shad], rem));
        } else {
          return null;
        }
      } else if (al_truthy(xaStrIn(hn, "f64-vec-dot", "f32-vec-dot", "i32-vec-dot"))) {
        const a0 = head(args);
        const a1 = nth(1n, args);
        if (al_truthy(xaO2IsVarP(a0, active))) {
          if (al_truthy(xaO2IsVarP(a1, active))) {
            return cons(true, rem);
          } else {
            return cons(true, cons([a1, null, active, shad], rem));
          }
        } else if (al_truthy(xaO2IsVarP(a1, active))) {
          return cons(true, cons([a0, null, active, shad], rem));
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if ((al_equal(argc, 3n) && al_equal(hn, "u8-vec-find") && al_truthy(xaO2IsVarP(head(args), active)))) {
      return cons(
        true,
        cons([nth(1n, args), null, active, shad], cons([nth(2n, args), null, active, shad], rem))
      );
    } else if ((al_equal(argc, 5n) && al_equal(hn, "u8-vec-eq-range"))) {
      const a0 = head(args);
      const a2 = nth(2n, args);
      const o1 = [nth(1n, args), null, active, shad];
      const o3 = [nth(3n, args), null, active, shad];
      const o4 = [nth(4n, args), null, active, shad];
      const base = cons(o1, cons(o3, cons(o4, rem)));
      if (al_truthy(xaO2IsVarP(a0, active))) {
        if (al_truthy(xaO2IsVarP(a2, active))) {
          return cons(true, base);
        } else {
          return cons(true, cons([a2, null, active, shad], base));
        }
      } else if (al_truthy(xaO2IsVarP(a2, active))) {
        return cons(true, cons([a0, null, active, shad], base));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Recognizes pass-through (`0`) or in-place updatable (`1`: `*-vec-set`, `put`, `f64-vec-axpy`) self-TCO
 * arguments for flat-vector FBIP.
 */
export function xaO2VlinSelfArgK(ak: unknown, active: unknown, shad: unknown, funs: unknown): unknown {
  if (al_truthy(xaO2IsVarP(ak, active))) {
    return cons(0n, null);
  } else if (((pairp(ak) === null) || (symbolp(head(ak)) === null))) {
    return null;
  } else {
    const op = al_str(head(ak));
    const args = tail(ak);
    if (((!(xaSbHasP(op, shad) === null)) || (!(xaSbGet(op, funs) === null)))) {
      return null;
    } else if ((!(al_equal(xaListLen(args), 3n)))) {
      return null;
    } else if ((al_equal(op, "i64-vec-set") ||
      al_equal(op, "vec-set") ||
      al_equal(op, "f64-vec-set") ||
      al_equal(op, "put") ||
      al_equal(op, "f32-vec-set") ||
      al_equal(op, "i32-vec-set") ||
      al_equal(op, "u8-vec-set") ||
      al_equal(op, "u8-vec-set-u16") ||
      al_equal(op, "u8-vec-set-u32") ||
      al_equal(op, "u8-vec-set-u56"))) {
      if (al_truthy(xaO2IsVarP(head(args), active))) {
        return cons(1n, [nth(1n, args), nth(2n, args)]);
      } else {
        return null;
      }
    } else if ((al_equal(op, "f64-vec-axpy") && al_truthy(xaO2IsVarP(nth(2n, args), active)))) {
      return cons(1n, [head(args), nth(1n, args)]);
    } else {
      return null;
    }
  }
}

/**
 * Explicit-stack FBIP flat-vector linearity checker proving a vector parameter never escapes and has an
 * in-place self-TCO update.
 */
export function xaO2VlinLoop(stk: unknown, fname: unknown, arity: unknown, k: unknown, funs: unknown, hasReuse: unknown): unknown {
  if ((stk === null)) {
    return hasReuse;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const expr = nth(0n, it);
    const tail_2 = nth(1n, it);
    const active = nth(2n, it);
    const shad = nth(3n, it);
    if (symbolp(expr)) {
      if ((al_truthy(active) && al_equal(al_str(expr), active))) {
        if (al_truthy(tail_2)) {
          return xaO2VlinLoop(rem, fname, arity, k, funs, hasReuse);
        } else {
          return null;
        }
      } else {
        return xaO2VlinLoop(rem, fname, arity, k, funs, hasReuse);
      }
    } else if ((pairp(expr) === null)) {
      return xaO2VlinLoop(rem, fname, arity, k, funs, hasReuse);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaO2VlinLoop(xaO2VlinPushNontail(expr, active, shad, rem), fname, arity, k, funs, hasReuse);
      } else {
        const hn = al_str(hd);
        if ((al_truthy(active) && al_equal(hn, active))) {
          return null;
        } else if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaO2VlinLoop(rem, fname, arity, k, funs, hasReuse);
        } else if (al_equal(hn, "with-arena")) {
          if ((al_truthy(active) && al_truthy(xaExprsUseVarP(args, active)))) {
            return null;
          } else {
            return xaO2VlinLoop(xaO2VlinPushNontail(args, null, shad, rem), fname, arity, k, funs, hasReuse);
          }
        } else if (al_equal(hn, "__xa_uniq")) {
          return xaO2VlinLoop((pairp(tail(args)) ? cons([nth(1n, args), tail_2, active, shad], rem) : rem), fname, arity, k, funs, hasReuse);
        } else if (al_equal(hn, "if")) {
          const argc = xaListLen(args);
          if (al_equal(argc, 2n)) {
            const s1 = cons([nth(1n, args), tail_2, active, shad], rem);
            return xaO2VlinLoop(cons([head(args), null, active, shad], s1), fname, arity, k, funs, hasReuse);
          } else if (al_equal(argc, 3n)) {
            const s1 = cons([nth(2n, args), tail_2, active, shad], rem);
            const s2 = cons([nth(1n, args), tail_2, active, shad], s1);
            return xaO2VlinLoop(cons([head(args), null, active, shad], s2), fname, arity, k, funs, hasReuse);
          } else {
            return xaO2VlinLoop(xaO2VlinPushNontail(args, active, shad, rem), fname, arity, k, funs, hasReuse);
          }
        } else if ((al_equal(hn, "and") || al_equal(hn, "or") || al_equal(hn, "progn"))) {
          return xaO2VlinLoop(xaO2VlinPushSeq(args, tail_2, active, shad, rem), fname, arity, k, funs, hasReuse);
        } else if (al_equal(hn, "cond")) {
          const cr = xaO2VlinPushCond(args, tail_2, active, shad, rem);
          if ((cr === null)) {
            return null;
          } else {
            return xaO2VlinLoop(tail(cr), fname, arity, k, funs, hasReuse);
          }
        } else if (al_equal(hn, "case")) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
            return null;
          } else {
            const cr = xaO2VlinPushCase(tail(args), tail_2, active, shad, cons([head(args), null, active, shad], rem));
            if ((cr === null)) {
              return null;
            } else {
              return xaO2VlinLoop(tail(cr), fname, arity, k, funs, hasReuse);
            }
          }
        } else if (al_equal(hn, "let")) {
          if (((pairp(args) === null) ||
            (pairp(tail(args)) === null) ||
            (xaO2VlinLetBndsOkP(head(args)) === null))) {
            return null;
          } else {
            const bnds = head(args);
            const nact = ((al_truthy(active) && al_truthy(xaEuvBndsHasP(bnds, active))) ? null : active);
            const nshad = xaSymSetAddList(xaLetBindNames(bnds, null), shad);
            const s1 = xaO2VlinPushSeq(tail(args), tail_2, nact, nshad, rem);
            return xaO2VlinLoop(xaO2VlinPushNontail(xaO2CollectRhss(bnds, null), active, shad, s1), fname, arity, k, funs, hasReuse);
          }
        } else if (al_equal(hn, "let*")) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
            return null;
          } else {
            const lr = xaO2VlinLetstarStep(head(args), tail(args), tail_2, active, shad, rem);
            if ((lr === null)) {
              return null;
            } else {
              return xaO2VlinLoop(tail(lr), fname, arity, k, funs, hasReuse);
            }
          }
        } else if (al_equal(hn, "mv-let")) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null) || (pairp(tail(tail(args))) === null))) {
            return null;
          } else {
            const nact = ((al_truthy(active) && al_truthy(xaEuvSymInListP(head(args), active))) ? null : active);
            const nshad = xaSymSetAddList(head(args), shad);
            const s1 = xaO2VlinPushSeq(tail(tail(args)), tail_2, nact, nshad, rem);
            return xaO2VlinLoop(cons([nth(1n, args), null, active, shad], s1), fname, arity, k, funs, hasReuse);
          }
        } else if (al_equal(hn, "lambda")) {
          if (((pairp(args) === null) ||
            (al_truthy(active) &&
              (!(al_truthy(xaEuvSymInListP(head(args), active)))) &&
              al_truthy(xaExprsUseVarP(tail(args), active))))) {
            return null;
          } else {
            const nshad = xaSymSetAddList(head(args), shad);
            return xaO2VlinLoop(xaO2VlinPushNontail(tail(args), null, nshad, rem), fname, arity, k, funs, hasReuse);
          }
        } else if (al_equal(hn, "__xa_setq")) {
          if (((pairp(args) === null) || (symbolp(head(args)) === null) || (pairp(tail(args)) === null))) {
            return null;
          } else if ((al_truthy(active) && al_equal(al_str(head(args)), active))) {
            return null;
          } else {
            return xaO2VlinLoop(cons([nth(1n, args), null, active, shad], rem), fname, arity, k, funs, hasReuse);
          }
        } else {
          const sr = (al_truthy(active) ? xaO2VlinSafeReadPush(hn, args, active, shad, funs, rem) : null);
          if ((al_bool((sr === null)) === null)) {
            return xaO2VlinLoop(tail(sr), fname, arity, k, funs, hasReuse);
          } else if ((al_equal(hn, fname) && (xaSbHasP(hn, shad) === null))) {
            if (((tail_2 === null) || (active === null) || (!(al_equal(xaListLen(args), arity))))) {
              return null;
            } else {
              const akres = xaO2VlinSelfArgK(nth(k, args), active, shad, funs);
              if ((akres === null)) {
                return null;
              } else {
                const kind = head(akres);
                const nreuse = (al_equal(kind, 1n) ? true : hasReuse);
                const s1 = xaO2VlinPushOtherArgs(args, 0n, k, active, shad, rem);
                const s2 = (al_equal(kind, 0n) ? s1 : xaO2VlinPushNontail(tail(akres), active, shad, s1));
                return xaO2VlinLoop(s2, fname, arity, k, funs, nreuse);
              }
            }
          } else {
            return xaO2VlinLoop(xaO2VlinPushNontail(args, active, shad, rem), fname, arity, k, funs, hasReuse);
          }
        }
      }
    }
  }
}

/** Verifies whether parameter `k` of a function satisfies FBIP flat-vector linear ownership across its body. */
export function xaO2CheckVlinBody(fname: unknown, arity: unknown, k: unknown, pname: unknown, params: unknown, body: unknown, funs: unknown): unknown {
  const shad0 = xaSymSetAddList(params, null);
  return xaO2VlinLoop(xaO2VlinPushSeq(body, true, pname, shad0, null), fname, arity, k, funs, null);
}

/** Computes initial per-parameter FBIP flat-vector candidate flags for unmutated, uncaptured parameters. */
export function xaO2VlinInitFlags(fname: unknown, arity: unknown, params: unknown, idx: unknown, allparams: unknown, body: unknown, mset: unknown, cset: unknown, has1: unknown, funs: unknown, acc: unknown): unknown {
  if ((params === null)) {
    if (al_truthy(has1)) {
      return cons(true, reverse(acc));
    } else {
      return null;
    }
  } else {
    const pn = al_str(head(params));
    const ok = (
      (xaSbHasP(pn, mset) === null)
        ? (
          (xaSbHasP(pn, cset) === null)
            ? xaO2CheckVlinBody(fname, arity, idx, pn, allparams, body, funs)
            : null
        )
        : null
    );
    const flg = (al_truthy(ok) ? 1n : 0n);
    const nh = (al_truthy(ok) ? true : has1);
    return xaO2VlinInitFlags(fname, arity, tail(params), (idx + 1n), allparams, body, mset, cset, nh, funs, cons(flg, acc));
  }
}

/** Intersects an external call site's fresh-vector proofs against a callee's flat-vector FBIP parameter flags. */
export function xaO2VlinMergeExt(args: unknown, flags: unknown, shad: unknown, mod: unknown, acc: unknown): unknown {
  if ((flags === null)) {
    return reverse(acc);
  } else {
    const flg = head(flags);
    if (al_equal(flg, 0n)) {
      return xaO2VlinMergeExt(tail(args), tail(flags), shad, mod, cons(0n, acc));
    } else if (al_truthy(xaO2FreshVecP(head(args), shad, mod))) {
      return xaO2VlinMergeExt(tail(args), tail(flags), shad, mod, cons(1n, acc));
    } else {
      return xaO2VlinMergeExt(tail(args), tail(flags), shad, mod, cons(0n, acc));
    }
  }
}

/**
 * Intersects self-call arguments against flat-vector FBIP flags, accepting fresh vectors or unshadowed
 * parameter pass-through/in-place updates.
 */
export function xaO2VlinMergeSelf(args: unknown, params: unknown, flags: unknown, shad: unknown, lshad: unknown, mod: unknown, acc: unknown): unknown {
  if ((flags === null)) {
    return reverse(acc);
  } else {
    const flg = head(flags);
    const a0 = head(args);
    const pn = al_str(head(params));
    if (al_equal(flg, 0n)) {
      return xaO2VlinMergeSelf(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(0n, acc));
    } else if ((al_truthy(xaO2FreshVecP(a0, shad, mod)) ||
      ((xaSbHasP(pn, lshad) === null) &&
        (!(xaO2VlinSelfArgK(a0, pn, shad, xaCmodXcmfuns(mod)) === null))))) {
      return xaO2VlinMergeSelf(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(1n, acc));
    } else {
      return xaO2VlinMergeSelf(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(0n, acc));
    }
  }
}

/**
 * Records a direct call site against the flat-vector FBIP table, marking escape on arity mismatch and
 * validating both external and self-calls.
 */
export function xaO2VlinRecordCall(hname: unknown, args: unknown, curfn: unknown, shad: unknown, lshad: unknown, mod: unknown, tbl: unknown): unknown {
  const hit = xaSbGet(hname, tbl);
  if ((hit === null)) {
    return tbl;
  } else {
    const ent = tail(hit);
    if (al_equal(nth(1n, ent), 1n)) {
      return tbl;
    } else {
      const frec = tail(xaSbGet(hname, xaCmodXcmfuns(mod)));
      if ((!(al_equal(xaListLen(args), nth(1n, frec))))) {
        return xaFpMarkEscape(hname, tbl);
      } else if (al_equal(hname, curfn)) {
        const nflags = xaO2VlinMergeSelf(args, nth(2n, frec), nth(2n, ent), shad, lshad, mod, null);
        return xaSbPut(hname, [nth(0n, ent), 0n, nflags], tbl);
      } else {
        const nflags = xaO2VlinMergeExt(args, nth(2n, ent), shad, mod, null);
        return xaSbPut(hname, [1n, 0n, nflags], tbl);
      }
    }
  }
}

/**
 * Explicit-stack call-site and escape scanner verifying all callers pass fresh or linear vectors to
 * flat-vector FBIP callees.
 */
export function xaO2VlinScanLoop(stk: unknown, curfn: unknown, mod: unknown, tbl: unknown): unknown {
  if ((stk === null)) {
    return tbl;
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const expr = nth(0n, top);
    const shad = nth(1n, top);
    const lshad = nth(2n, top);
    if (symbolp(expr)) {
      const nm = al_str(expr);
      if ((xaSbHasP(nm, shad) === null)) {
        return xaO2VlinScanLoop(rem, curfn, mod, xaFpMarkEscape(nm, tbl));
      } else {
        return xaO2VlinScanLoop(rem, curfn, mod, tbl);
      }
    } else if ((pairp(expr) === null)) {
      return xaO2VlinScanLoop(rem, curfn, mod, tbl);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaO2VlinScanLoop(xaO2RlinPush3(expr, shad, lshad, rem), curfn, mod, tbl);
      } else {
        switch (hd) {
          case sym("quote"):
          {
            return xaO2VlinScanLoop(rem, curfn, mod, tbl);
          }
          case sym("case"):
          {
            return xaO2VlinScanLoop(cons([head(args), shad, lshad], xaO2RlinPushCase3(tail(args), shad, lshad, rem)), curfn, mod, tbl);
          }
          case sym("let"):
          {
            const bnds = head(args);
            const s1 = xaO2RlinPushRhss3(bnds, shad, lshad, rem);
            const bnames = xaO2LetBndNames(bnds, null);
            const nshad = xaSymSetAddList(bnames, shad);
            const nlshad = xaSymSetAddList(bnames, lshad);
            return xaO2VlinScanLoop(xaO2RlinPush3(tail(args), nshad, nlshad, s1), curfn, mod, tbl);
          }
          case sym("let*"):
          {
            const res = xaO2RlinScanLetstar(head(args), shad, lshad, rem);
            return xaO2VlinScanLoop(xaO2RlinPush3(tail(args), nth(0n, res), nth(1n, res), nth(2n, res)), curfn, mod, tbl);
          }
          case sym("mv-let"):
          {
            const s1 = cons([nth(1n, args), shad, lshad], rem);
            const nshad = xaSymSetAddList(head(args), shad);
            const nlshad = xaSymSetAddList(head(args), lshad);
            return xaO2VlinScanLoop(xaO2RlinPush3(tail(tail(args)), nshad, nlshad, s1), curfn, mod, tbl);
          }
          case sym("lambda"):
          {
            const nshad = xaSymSetAddList(head(args), shad);
            const nlshad = xaSymSetAddList(head(args), lshad);
            return xaO2VlinScanLoop(xaO2RlinPush3(tail(args), nshad, nlshad, rem), curfn, mod, tbl);
          }
          case sym("cond"):
          {
            return xaO2VlinScanLoop(xaO2RlinPushCond3(args, shad, lshad, rem), curfn, mod, tbl);
          }
          default:
          {
            const hn = al_str(hd);
            if (((al_len(hn) > 0n) && (al_at(hn, 0n) === 95n))) {
              if (al_equal(hn, "__xa_vec_lit")) {
                return xaO2VlinScanLoop(rem, curfn, mod, tbl);
              } else if (al_equal(hn, "__xa_setq")) {
                return xaO2VlinScanLoop(cons([nth(1n, args), shad, lshad], rem), curfn, mod, tbl);
              } else {
                const tbl2 = (
                  (xaSbHasP(hn, shad) === null)
                    ? xaO2VlinRecordCall(hn, args, curfn, shad, lshad, mod, tbl)
                    : tbl
                );
                return xaO2VlinScanLoop(xaO2RlinPush3(args, shad, lshad, rem), curfn, mod, tbl2);
              }
            } else {
              const tbl2 = (
                (xaSbHasP(hn, shad) === null)
                  ? xaO2VlinRecordCall(hn, args, curfn, shad, lshad, mod, tbl)
                  : tbl
              );
              return xaO2VlinScanLoop(xaO2RlinPush3(args, shad, lshad, rem), curfn, mod, tbl2);
            }
          }
        }
      }
    }
  }
}

/** Scans every function body in the module to validate callers of flat-vector FBIP candidates. */
export function xaO2VlinScanDefuns(names: unknown, mod: unknown, tbl: unknown): unknown {
  if ((names === null)) {
    return tbl;
  } else {
    const fn = head(names);
    const frec = tail(xaSbGet(fn, xaCmodXcmfuns(mod)));
    const body = nth(3n, frec);
    if ((xaO2BodyMentionsTblLoop(body, tbl) === null)) {
      return xaO2VlinScanDefuns(tail(names), mod, tbl);
    } else {
      const shad0 = xaSymSetAddList(nth(2n, frec), null);
      const stk0 = xaO2RlinPush3(body, shad0, null, null);
      const tbl2 = xaO2VlinScanLoop(stk0, fn, mod, tbl);
      return xaO2VlinScanDefuns(tail(names), mod, tbl2);
    }
  }
}

/** Extracts the FBIP linear-spine (cons-list) ownership map from slot 0 of `lintbl`. */
export function xaLintblCons(ltbl: unknown): unknown {
  if (pairp(ltbl)) {
    return head(ltbl);
  } else {
    return null;
  }
}

/** Extracts the FBIP flat-vector ownership map from slot 1 of `lintbl`. */
export function xaLintblVec(ltbl: unknown): unknown {
  if ((pairp(ltbl) && pairp(tail(ltbl)))) {
    return head(tail(ltbl));
  } else {
    return null;
  }
}

/** Extracts the FBIP HAMT map ownership map from slot 2 of `lintbl`. */
export function xaLintblMap(ltbl: unknown): unknown {
  if ((pairp(ltbl) && pairp(tail(ltbl)) && pairp(tail(tail(ltbl))))) {
    return head(tail(tail(ltbl)));
  } else {
    return null;
  }
}

/** Extracts the FBIP in-place `reverse` ownership map (`rlin`) from slot 3 of `lintbl`. */
export function xaLintblRev(ltbl: unknown): unknown {
  if ((pairp(ltbl) && pairp(tail(ltbl)) && pairp(tail(tail(ltbl))) && pairp(tail(tail(tail(ltbl)))))) {
    return head(tail(tail(tail(ltbl))));
  } else {
    return null;
  }
}

/** Extracts the non-allocating function set (`noalloc`) from slot 4 of `lintbl`. */
export function xaLintblNoalloc(ltbl: unknown): unknown {
  if ((pairp(ltbl) &&
    pairp(tail(ltbl)) &&
    pairp(tail(tail(ltbl))) &&
    pairp(tail(tail(tail(ltbl)))) &&
    pairp(tail(tail(tail(tail(ltbl))))))) {
    return head(tail(tail(tail(tail(ltbl)))));
  } else {
    return null;
  }
}

/** Extracts the total/trap-free pure function set (`totaltbl`) from slot 5 of `lintbl`. */
export function xaLintblTotal(lt: unknown): unknown {
  return xaNthSafe(5n, lt);
}

/** Extracts the inter-procedural bounds-check-elimination table (`bcetbl`) from slot 6 of `lintbl`. */
export function xaLintblBce(lt: unknown): unknown {
  return xaNthSafe(6n, lt);
}

/**
 * Extracts proven linear-ownership parameter name lists for called, non-escaped functions (shared by `vlin`
 * and `rlin`).
 */
export function xaO2VlinFinalize(names: unknown, funs: unknown, rawtbl: unknown, out: unknown): unknown {
  if ((names === null)) {
    return out;
  } else {
    const fn = head(names);
    const hit = xaSbGet(fn, rawtbl);
    if ((hit === null)) {
      return xaO2VlinFinalize(tail(names), funs, rawtbl, out);
    } else {
      const ent = tail(hit);
      if ((al_equal(nth(0n, ent), 1n) && al_equal(nth(1n, ent), 0n))) {
        const params = nth(2n, tail(xaSbGet(fn, funs)));
        const pnames = xaO2LinCollectNames(params, nth(2n, ent), null);
        if ((pnames === null)) {
          return xaO2VlinFinalize(tail(names), funs, rawtbl, out);
        } else {
          return xaO2VlinFinalize(tail(names), funs, rawtbl, xaSbPut(fn, pnames, out));
        }
      } else {
        return xaO2VlinFinalize(tail(names), funs, rawtbl, out);
      }
    }
  }
}

/** Verifies an external call-site argument allocates a fresh empty map (`make-map` or `map`). */
export function xaO2FreshMapP(expr: unknown, shad: unknown, mod: unknown): unknown {
  const uexpr = (
    (pairp(expr) &&
      symbolp(head(expr)) &&
      al_equal(al_str(head(expr)), "__xa_uniq") &&
      pairp(tail(tail(expr))))
      ? nth(2n, expr)
      : expr
  );
  if (((pairp(uexpr) === null) || (symbolp(head(uexpr)) === null) || (!(tail(uexpr) === null)))) {
    return null;
  } else {
    const hn = al_str(head(uexpr));
    const funs = xaCmodXcmfuns(mod);
    if (((!(xaSbHasP(hn, shad) === null)) || (!(xaSbGet(hn, funs) === null)))) {
      return null;
    } else {
      return (al_equal(hn, "make-map") || al_equal(hn, "map"));
    }
  }
}

/** Pushes a sequence onto the FBIP HAMT map linearity stack, forwarding `tail` only to the final expression. */
export function xaO2MlinPushSeq(xs: unknown, tail_2: unknown, active: unknown, shad: unknown, canread: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if ((tail(xs) === null)) {
    return cons([head(xs), tail_2, active, shad, canread], stk);
  } else {
    return xaO2MlinPushSeq(tail(xs), tail_2, active, shad, canread, cons([head(xs), null, active, shad, canread], stk));
  }
}

/** Pushes non-tail expressions onto the FBIP HAMT map linearity stack. */
export function xaO2MlinPushNontail(xs: unknown, active: unknown, shad: unknown, canread: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaO2MlinPushNontail(tail(xs), active, shad, canread, cons([head(xs), null, active, shad, canread], stk));
  }
}

/** Allows returning the active HAMT map at most once inside a tail `(values ...)` form without aliasing. */
export function xaO2MlinPushValues(args: unknown, active: unknown, shad: unknown, stk: unknown, seen: unknown): unknown {
  if ((args === null)) {
    return stk;
  } else {
    const a = head(args);
    if (((seen === null) && al_truthy(xaO2IsVarP(a, active)))) {
      return xaO2MlinPushValues(tail(args), active, shad, cons([a, true, active, shad, true], stk), true);
    } else {
      return xaO2MlinPushValues(tail(args), active, shad, cons([a, null, active, shad, true], stk), seen);
    }
  }
}

/** Pushes non-linear self-TCO arguments with `canread=nil` so the map cannot be read or leaked in sibling args. */
export function xaO2MlinPushOtherArgs(args: unknown, idx: unknown, k: unknown, active: unknown, shad: unknown, stk: unknown): unknown {
  if ((args === null)) {
    return stk;
  } else if (al_equal(idx, k)) {
    return xaO2MlinPushOtherArgs(tail(args), (idx + 1n), k, active, shad, stk);
  } else {
    return xaO2MlinPushOtherArgs(tail(args), (idx + 1n), k, active, shad, cons([head(args), null, active, shad, null], stk));
  }
}

/** Validates and pushes `cond` tests (non-tail) and clause bodies onto the FBIP HAMT map linearity stack. */
export function xaO2MlinPushCond(cls: unknown, tail_2: unknown, active: unknown, shad: unknown, canread: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return cons(true, stk);
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return null;
    } else {
      const s1 = (pairp(tail(cl)) ? xaO2MlinPushSeq(tail(cl), tail_2, active, shad, canread, stk) : stk);
      return xaO2MlinPushCond(tail(cls), tail_2, active, shad, canread, cons([head(cl), null, active, shad, canread], s1));
    }
  }
}

/** Validates and pushes `case` clause bodies onto the FBIP HAMT map linearity stack. */
export function xaO2MlinPushCase(cls: unknown, tail_2: unknown, active: unknown, shad: unknown, canread: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return cons(true, stk);
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return null;
    } else {
      return xaO2MlinPushCase(tail(cls), tail_2, active, shad, canread, xaO2MlinPushSeq(tail(cl), tail_2, active, shad, canread, stk));
    }
  }
}

/** Sequentially queues `let*` RHSs and tracks shadowing of the active FBIP HAMT map parameter. */
export function xaO2MlinLetstarStep(bnds: unknown, lbody: unknown, tail_2: unknown, active: unknown, shad: unknown, canread: unknown, rem: unknown): unknown {
  if ((bnds === null)) {
    return cons(true, xaO2MlinPushSeq(lbody, tail_2, active, shad, canread, rem));
  } else {
    const b0 = head(bnds);
    if (((pairp(b0) === null) || (symbolp(head(b0)) === null) || (pairp(tail(b0)) === null))) {
      return null;
    } else {
      const v0 = al_str(head(b0));
      const nact = ((al_truthy(active) && al_equal(v0, active)) ? null : active);
      const nshad = xaAvlPut(v0, true, shad);
      return xaO2MlinLetstarStep(tail(bnds), lbody, tail_2, nact, nshad, canread, cons([nth(1n, b0), null, active, shad, canread], rem));
    }
  }
}

/**
 * Whitelist of non-escaping map reads (`map-len`, `len`, `map-get`, `get`, `map-has`, `has`) allowed when
 * `canread` is true.
 */
export function xaO2MlinSafeReadPush(hn: unknown, args: unknown, active: unknown, shad: unknown, funs: unknown, canread: unknown, rem: unknown): unknown {
  if (((canread === null) || (!(xaSbHasP(hn, shad) === null)) || (!(xaSbGet(hn, funs) === null)))) {
    return null;
  } else {
    const argc = xaListLen(args);
    if (al_equal(argc, 1n)) {
      if (((al_equal(hn, "map-len") || al_equal(hn, "len")) && al_truthy(xaO2IsVarP(head(args), active)))) {
        return cons(true, rem);
      } else {
        return null;
      }
    } else if ((al_equal(argc, 2n) &&
      (al_equal(hn, "map-get") ||
        al_equal(hn, "get") ||
        al_equal(hn, "map-has") ||
        al_equal(hn, "has")) &&
      al_truthy(xaO2IsVarP(head(args), active)))) {
      return cons(true, cons([nth(1n, args), null, active, shad, null], rem));
    } else {
      return null;
    }
  }
}

/**
 * Explicit-stack walk of a self-call argument of an `-O2` linear candidate `active` over `(expr . shad)` items:
 * accepts the parameter itself, an update chain on it (`mode` `'m`: `put`/`map-put` target slot 0; `'r`: the `cons`
 * tail) and joins of those (`if`, catch-all `cond`/`case`, `let`/`let*`, `progn`, diverging arms). Returns
 * `(kind . checks)`, kind 1 when some arm updates and 0 when every arm passes the parameter through, `checks` every
 * other subexpression (tests, keys, values, binder right-hand sides, diverging arms) the caller's linearity scan
 * proves never mentions `active`; nil when the argument has any other shape.
 */
export function xaO2JoinArgWalk(stk: unknown, mode: unknown, active: unknown, funs: unknown, upd: unknown, checks: unknown): unknown {
  if ((stk === null)) {
    return cons((al_truthy(upd) ? 1n : 0n), checks);
  } else {
    const e = head(head(stk));
    const sh = tail(head(stk));
    if (symbolp(e)) {
      if (al_truthy(xaO2IsVarP(e, active))) {
        return xaO2JoinArgWalk(tail(stk), mode, active, funs, upd, checks);
      } else {
        return null;
      }
    } else if ((!(pairp(e) && symbolp(head(e)) && (!(head(e) === null)) && al_truthy(xaProperListP(e))))) {
      return null;
    } else {
      const r = xaO2JoinFormStep(al_str(head(e)), tail(e), sh, mode, active, funs);
      if ((r === null)) {
        return null;
      } else {
        return xaO2JoinArgWalk(xaAppendFast(head(r), tail(stk)), mode, active, funs, (al_truthy(upd) ? upd : nth(1n, r)), xaAppendFast(nth(2n, r), checks));
      }
    }
  }
}

/**
 * One xa-o2-join-arg-walk step for the form `(hn . args)`: `(arms upd-p checks)`, or nil for a shape it rejects (a
 * two-armed `if` or a `cond`/`case` without a catch-all falls through to nil, which is no linear value). `funs` is the
 * module function table, or `'none` when unknown, in which case a shadowable `error` never counts as diverging.
 */
export function xaO2JoinFormStep(hn: unknown, args: unknown, sh: unknown, mode: unknown, active: unknown, funs: unknown): unknown {
  const argc = xaListLen(args);
  if (al_equal(hn, "if")) {
    if (al_equal(argc, 3n)) {
      return [[cons(nth(1n, args), sh), cons(nth(2n, args), sh)], null, [head(args)]];
    } else {
      return null;
    }
  } else if (al_equal(hn, "progn")) {
    if ((argc > 0n)) {
      return [[cons(xaO2JoinLast(args), sh)], null, xaO2JoinButlast(args, null)];
    } else {
      return null;
    }
  } else if (al_equal(hn, "cond")) {
    return xaO2JoinCond(args, sh, funs, null, null);
  } else if (al_equal(hn, "case")) {
    if ((argc > 1n)) {
      return xaO2JoinCase(tail(args), sh, null, [head(args)]);
    } else {
      return null;
    }
  } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
    return xaO2JoinLet(args, sh, active);
  } else if ((al_equal(hn, "return-val") || al_equal(hn, "__xa_b_error"))) {
    return [null, null, args];
  } else if ((al_truthy(xaSbHasP(hn, sh)) || al_eq(funs, sym("none")) || (!(xaSbGet(hn, funs) === null)))) {
    if ((al_eq(mode, sym("r")) &&
      al_equal(hn, "cons") &&
      al_equal(argc, 2n) &&
      (xaSbHasP(hn, sh) === null))) {
      return [[cons(nth(1n, args), sh)], true, [head(args)]];
    } else {
      return null;
    }
  } else if ((al_equal(hn, "error") || al_equal(hn, "__xa_contract_fail"))) {
    return [null, null, args];
  } else if ((al_eq(mode, sym("m")) &&
    al_equal(argc, 3n) &&
    (al_equal(hn, "put") || al_equal(hn, "map-put")))) {
    return [[cons(head(args), sh)], true, tail(args)];
  } else if ((al_eq(mode, sym("r")) && al_equal(argc, 2n) && al_equal(hn, "cons"))) {
    return [[cons(nth(1n, args), sh)], true, [head(args)]];
  } else {
    return null;
  }
}

/**
 * `cond` step: every clause needs a body and the last test must be a catch-all, else nil. Returns the last body forms
 * as arms and the tests plus the other body forms as checks.
 */
export function xaO2JoinCond(cls: unknown, sh: unknown, funs: unknown, arms: unknown, checks: unknown): unknown {
  if ((!(pairp(cls) &&
    pairp(head(cls)) &&
    al_truthy(xaProperListP(head(cls))) &&
    pairp(tail(head(cls)))))) {
    return null;
  } else if (pairp(tail(cls))) {
    return xaO2JoinCond(tail(cls), sh, funs, cons(cons(xaO2JoinLast(tail(head(cls))), sh), arms), cons(head(head(cls)), xaO2JoinButlast(tail(head(cls)), checks)));
  } else if (al_truthy(xaTypCondCatchAllP(head(head(cls)), sh, (al_eq(funs, sym("none")) ? null : funs)))) {
    return [
      cons(cons(xaO2JoinLast(tail(head(cls))), sh), arms),
      null,
      xaO2JoinButlast(tail(head(cls)), checks)
    ];
  } else {
    return null;
  }
}

/**
 * `case` step: every clause needs a body and the last head must be a `t`/`else` default, else nil. Clause keys are
 * data, so only the key expression (already in `checks`) and the non-final body forms are checks.
 */
export function xaO2JoinCase(cls: unknown, sh: unknown, arms: unknown, checks: unknown): unknown {
  if ((!(pairp(cls) &&
    pairp(head(cls)) &&
    al_truthy(xaProperListP(head(cls))) &&
    pairp(tail(head(cls)))))) {
    return null;
  } else if (pairp(tail(cls))) {
    return xaO2JoinCase(tail(cls), sh, cons(cons(xaO2JoinLast(tail(head(cls))), sh), arms), xaO2JoinButlast(tail(head(cls)), checks));
  } else if (al_truthy(xaCaseIsDefHeadP(head(head(cls))))) {
    return [
      cons(cons(xaO2JoinLast(tail(head(cls))), sh), arms),
      null,
      xaO2JoinButlast(tail(head(cls)), checks)
    ];
  } else {
    return null;
  }
}

/**
 * `let`/`let*` step: the body's last form is the arm (its binders shadow operator names), the right-hand sides and
 * the other body forms are checks; nil for a malformed binding or one that rebinds `active`.
 */
export function xaO2JoinLet(args: unknown, sh: unknown, active: unknown): unknown {
  if ((pairp(args) &&
    pairp(tail(args)) &&
    al_truthy(xaProperListP(head(args))) &&
    al_truthy(xaO2JoinBndsOkP(head(args), active)))) {
    const nsh = xaSymSetAddList(xaO2LetBndNames(head(args), null), sh);
    return [
      [cons(xaO2JoinLast(tail(args)), nsh)],
      null,
      xaO2CollectRhss(head(args), xaO2JoinButlast(tail(args), null))
    ];
  } else {
    return null;
  }
}

/** True when every binding of a walked `let` is `(name rhs)` with a symbol name other than `active`. */
export function xaO2JoinBndsOkP(bnds: unknown, active: unknown): unknown {
  if ((bnds === null)) {
    return true;
  } else if ((pairp(head(bnds)) &&
    symbolp(head(head(bnds))) &&
    (!(head(head(bnds)) === null)) &&
    pairp(tail(head(bnds))) &&
    (tail(tail(head(bnds))) === null) &&
    (!(al_truthy(xaO2IsVarP(head(head(bnds)), active)))))) {
    return xaO2JoinBndsOkP(tail(bnds), active);
  } else {
    return null;
  }
}

/** Last element of a non-empty proper list. */
export function xaO2JoinLast(xs: unknown): unknown {
  if (pairp(tail(xs))) {
    return xaO2JoinLast(tail(xs));
  } else {
    return head(xs);
  }
}

/** Every element but the last of a non-empty proper list, prepended in reverse onto `acc`. */
export function xaO2JoinButlast(xs: unknown, acc: unknown): unknown {
  if (pairp(tail(xs))) {
    return xaO2JoinButlast(tail(xs), cons(head(xs), acc));
  } else {
    return acc;
  }
}

/**
 * Recognizes a pass-through (`0`) or in-place updating (`1`: a `map-put`/`put` chain) self-TCO argument for HAMT map
 * FBIP, also through joins (xa-o2-join-arg-walk): `(kind . checks)`, `checks` being the expressions that may not
 * mention the map, or nil.
 */
export function xaO2MlinSelfArgK(ak: unknown, active: unknown, shad: unknown, funs: unknown): unknown {
  return xaO2JoinArgWalk([cons(ak, shad)], sym("m"), active, funs, null, null);
}

/**
 * Explicit-stack FBIP HAMT map linearity checker proving a map parameter never aliases and has an in-place
 * `map-put` self-TCO.
 */
export function xaO2MlinLoop(stk: unknown, fname: unknown, arity: unknown, k: unknown, funs: unknown, hasReuse: unknown): unknown {
  if ((stk === null)) {
    return hasReuse;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const expr = nth(0n, it);
    const tail_2 = nth(1n, it);
    const active = nth(2n, it);
    const shad = nth(3n, it);
    const canread = nth(4n, it);
    if (symbolp(expr)) {
      if ((al_truthy(active) && al_equal(al_str(expr), active))) {
        if ((al_truthy(tail_2) && al_truthy(canread))) {
          return xaO2MlinLoop(rem, fname, arity, k, funs, hasReuse);
        } else {
          return null;
        }
      } else {
        return xaO2MlinLoop(rem, fname, arity, k, funs, hasReuse);
      }
    } else if ((pairp(expr) === null)) {
      return xaO2MlinLoop(rem, fname, arity, k, funs, hasReuse);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaO2MlinLoop(xaO2MlinPushNontail(expr, active, shad, canread, rem), fname, arity, k, funs, hasReuse);
      } else {
        const hn = al_str(hd);
        if ((al_truthy(active) && al_equal(hn, active))) {
          return null;
        } else if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaO2MlinLoop(rem, fname, arity, k, funs, hasReuse);
        } else if (al_equal(hn, "with-arena")) {
          if ((al_truthy(active) && al_truthy(xaExprsUseVarP(args, active)))) {
            return null;
          } else {
            return xaO2MlinLoop(xaO2MlinPushNontail(args, null, shad, canread, rem), fname, arity, k, funs, hasReuse);
          }
        } else if (al_equal(hn, "__xa_uniq")) {
          return xaO2MlinLoop((pairp(tail(args)) ? cons([nth(1n, args), tail_2, active, shad, canread], rem) : rem), fname, arity, k, funs, hasReuse);
        } else if (al_equal(hn, "if")) {
          const argc = xaListLen(args);
          if (al_equal(argc, 2n)) {
            const s1 = cons([nth(1n, args), tail_2, active, shad, canread], rem);
            return xaO2MlinLoop(cons([head(args), null, active, shad, canread], s1), fname, arity, k, funs, hasReuse);
          } else if (al_equal(argc, 3n)) {
            const s1 = cons([nth(2n, args), tail_2, active, shad, canread], rem);
            const s2 = cons([nth(1n, args), tail_2, active, shad, canread], s1);
            return xaO2MlinLoop(cons([head(args), null, active, shad, canread], s2), fname, arity, k, funs, hasReuse);
          } else {
            return xaO2MlinLoop(xaO2MlinPushNontail(args, active, shad, canread, rem), fname, arity, k, funs, hasReuse);
          }
        } else if ((al_equal(hn, "and") || al_equal(hn, "or") || al_equal(hn, "progn"))) {
          return xaO2MlinLoop(xaO2MlinPushSeq(args, tail_2, active, shad, canread, rem), fname, arity, k, funs, hasReuse);
        } else if (al_equal(hn, "values")) {
          if ((al_truthy(tail_2) && al_truthy(active) && al_truthy(canread))) {
            return xaO2MlinLoop(xaO2MlinPushValues(args, active, shad, rem, null), fname, arity, k, funs, hasReuse);
          } else {
            return xaO2MlinLoop(xaO2MlinPushNontail(args, active, shad, canread, rem), fname, arity, k, funs, hasReuse);
          }
        } else if (al_equal(hn, "cond")) {
          const cr = xaO2MlinPushCond(args, tail_2, active, shad, canread, rem);
          if ((cr === null)) {
            return null;
          } else {
            return xaO2MlinLoop(tail(cr), fname, arity, k, funs, hasReuse);
          }
        } else if (al_equal(hn, "case")) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
            return null;
          } else {
            const cr = xaO2MlinPushCase(tail(args), tail_2, active, shad, canread, cons([head(args), null, active, shad, canread], rem));
            if ((cr === null)) {
              return null;
            } else {
              return xaO2MlinLoop(tail(cr), fname, arity, k, funs, hasReuse);
            }
          }
        } else if (al_equal(hn, "let")) {
          if (((pairp(args) === null) ||
            (pairp(tail(args)) === null) ||
            (xaO2VlinLetBndsOkP(head(args)) === null))) {
            return null;
          } else {
            const bnds = head(args);
            const nact = ((al_truthy(active) && al_truthy(xaEuvBndsHasP(bnds, active))) ? null : active);
            const nshad = xaSymSetAddList(xaLetBindNames(bnds, null), shad);
            const s1 = xaO2MlinPushSeq(tail(args), tail_2, nact, nshad, canread, rem);
            return xaO2MlinLoop(xaO2MlinPushNontail(xaO2CollectRhss(bnds, null), active, shad, canread, s1), fname, arity, k, funs, hasReuse);
          }
        } else if (al_equal(hn, "let*")) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
            return null;
          } else {
            const lr = xaO2MlinLetstarStep(head(args), tail(args), tail_2, active, shad, canread, rem);
            if ((lr === null)) {
              return null;
            } else {
              return xaO2MlinLoop(tail(lr), fname, arity, k, funs, hasReuse);
            }
          }
        } else if (al_equal(hn, "mv-let")) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null) || (pairp(tail(tail(args))) === null))) {
            return null;
          } else {
            const nact = ((al_truthy(active) && al_truthy(xaEuvSymInListP(head(args), active))) ? null : active);
            const nshad = xaSymSetAddList(head(args), shad);
            const s1 = xaO2MlinPushSeq(tail(tail(args)), tail_2, nact, nshad, canread, rem);
            return xaO2MlinLoop(cons([nth(1n, args), null, active, shad, canread], s1), fname, arity, k, funs, hasReuse);
          }
        } else if (al_equal(hn, "lambda")) {
          if (((pairp(args) === null) ||
            (al_truthy(active) &&
              (!(al_truthy(xaEuvSymInListP(head(args), active)))) &&
              al_truthy(xaExprsUseVarP(tail(args), active))))) {
            return null;
          } else {
            const nshad = xaSymSetAddList(head(args), shad);
            return xaO2MlinLoop(xaO2MlinPushNontail(tail(args), null, nshad, canread, rem), fname, arity, k, funs, hasReuse);
          }
        } else if (al_equal(hn, "__xa_setq")) {
          if (((pairp(args) === null) || (symbolp(head(args)) === null) || (pairp(tail(args)) === null))) {
            return null;
          } else if ((al_truthy(active) && al_equal(al_str(head(args)), active))) {
            return null;
          } else {
            return xaO2MlinLoop(cons([nth(1n, args), null, active, shad, canread], rem), fname, arity, k, funs, hasReuse);
          }
        } else {
          const sr = (al_truthy(active) ? xaO2MlinSafeReadPush(hn, args, active, shad, funs, canread, rem) : null);
          if ((al_bool((sr === null)) === null)) {
            return xaO2MlinLoop(tail(sr), fname, arity, k, funs, hasReuse);
          } else if ((al_equal(hn, fname) && (xaSbHasP(hn, shad) === null))) {
            if (((tail_2 === null) ||
              (active === null) ||
              (canread === null) ||
              (!(al_equal(xaListLen(args), arity))))) {
              return null;
            } else {
              const akres = xaO2MlinSelfArgK(nth(k, args), active, shad, funs);
              if ((akres === null)) {
                return null;
              } else {
                const kind = head(akres);
                const nreuse = (al_equal(kind, 1n) ? true : hasReuse);
                const s1 = xaO2MlinPushOtherArgs(args, 0n, k, active, shad, rem);
                const s2 = xaO2MlinPushNontail(tail(akres), active, shad, null, s1);
                return xaO2MlinLoop(s2, fname, arity, k, funs, nreuse);
              }
            }
          } else {
            return xaO2MlinLoop(xaO2MlinPushNontail(args, active, shad, canread, rem), fname, arity, k, funs, hasReuse);
          }
        }
      }
    }
  }
}

/** Verifies whether parameter `k` of a function satisfies FBIP HAMT map linear ownership across its body. */
export function xaO2CheckMlinBody(fname: unknown, arity: unknown, k: unknown, pname: unknown, params: unknown, body: unknown, funs: unknown): unknown {
  const shad0 = xaSymSetAddList(params, null);
  return xaO2MlinLoop(xaO2MlinPushSeq(body, true, pname, shad0, true, null), fname, arity, k, funs, null);
}

/** Computes initial per-parameter FBIP HAMT map candidate flags for unmutated, uncaptured parameters. */
export function xaO2MlinInitFlags(fname: unknown, arity: unknown, params: unknown, idx: unknown, allparams: unknown, body: unknown, mset: unknown, cset: unknown, has1: unknown, funs: unknown, acc: unknown): unknown {
  if ((params === null)) {
    if (al_truthy(has1)) {
      return cons(true, reverse(acc));
    } else {
      return null;
    }
  } else {
    const pn = al_str(head(params));
    const ok = (
      (xaSbHasP(pn, mset) === null)
        ? (
          (xaSbHasP(pn, cset) === null)
            ? xaO2CheckMlinBody(fname, arity, idx, pn, allparams, body, funs)
            : null
        )
        : null
    );
    const flg = (al_truthy(ok) ? 1n : 0n);
    const nh = (al_truthy(ok) ? true : has1);
    return xaO2MlinInitFlags(fname, arity, tail(params), (idx + 1n), allparams, body, mset, cset, nh, funs, cons(flg, acc));
  }
}

/** Intersects an external call site's fresh-map proofs against a callee's HAMT map FBIP parameter flags. */
export function xaO2MlinMergeExt(args: unknown, flags: unknown, shad: unknown, mod: unknown, acc: unknown): unknown {
  if ((flags === null)) {
    return reverse(acc);
  } else {
    const flg = head(flags);
    if (al_equal(flg, 0n)) {
      return xaO2MlinMergeExt(tail(args), tail(flags), shad, mod, cons(0n, acc));
    } else if (al_truthy(xaO2FreshMapP(head(args), shad, mod))) {
      return xaO2MlinMergeExt(tail(args), tail(flags), shad, mod, cons(1n, acc));
    } else {
      return xaO2MlinMergeExt(tail(args), tail(flags), shad, mod, cons(0n, acc));
    }
  }
}

/**
 * Intersects self-call arguments against HAMT map FBIP flags, accepting fresh maps or unshadowed
 * parameter pass-through/`map-put`/`put` updates.
 */
export function xaO2MlinMergeSelf(args: unknown, params: unknown, flags: unknown, shad: unknown, lshad: unknown, mod: unknown, acc: unknown): unknown {
  if ((flags === null)) {
    return reverse(acc);
  } else {
    const flg = head(flags);
    const a0 = head(args);
    const pn = al_str(head(params));
    if (al_equal(flg, 0n)) {
      return xaO2MlinMergeSelf(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(0n, acc));
    } else if ((al_truthy(xaO2FreshMapP(a0, shad, mod)) ||
      ((xaSbHasP(pn, lshad) === null) &&
        (!(xaO2MlinSelfArgK(a0, pn, shad, xaCmodXcmfuns(mod)) === null))))) {
      return xaO2MlinMergeSelf(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(1n, acc));
    } else {
      return xaO2MlinMergeSelf(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(0n, acc));
    }
  }
}

/**
 * Records a direct call site against the HAMT map FBIP table, marking escape on arity mismatch and
 * validating both external and self-calls.
 */
export function xaO2MlinRecordCall(hname: unknown, args: unknown, curfn: unknown, shad: unknown, lshad: unknown, mod: unknown, tbl: unknown): unknown {
  const hit = xaSbGet(hname, tbl);
  if ((hit === null)) {
    return tbl;
  } else {
    const ent = tail(hit);
    if (al_equal(nth(1n, ent), 1n)) {
      return tbl;
    } else {
      const frec = tail(xaSbGet(hname, xaCmodXcmfuns(mod)));
      if ((!(al_equal(xaListLen(args), nth(1n, frec))))) {
        return xaFpMarkEscape(hname, tbl);
      } else if (al_equal(hname, curfn)) {
        const nflags = xaO2MlinMergeSelf(args, nth(2n, frec), nth(2n, ent), shad, lshad, mod, null);
        return xaSbPut(hname, [nth(0n, ent), 0n, nflags], tbl);
      } else {
        const nflags = xaO2MlinMergeExt(args, nth(2n, ent), shad, mod, null);
        return xaSbPut(hname, [1n, 0n, nflags], tbl);
      }
    }
  }
}

/** Explicit-stack call-site and escape scanner verifying all callers pass fresh or linear maps to HAMT map FBIP callees. */
export function xaO2MlinScanLoop(stk: unknown, curfn: unknown, mod: unknown, tbl: unknown): unknown {
  if ((stk === null)) {
    return tbl;
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const expr = nth(0n, top);
    const shad = nth(1n, top);
    const lshad = nth(2n, top);
    if (symbolp(expr)) {
      const nm = al_str(expr);
      if ((xaSbHasP(nm, shad) === null)) {
        return xaO2MlinScanLoop(rem, curfn, mod, xaFpMarkEscape(nm, tbl));
      } else {
        return xaO2MlinScanLoop(rem, curfn, mod, tbl);
      }
    } else if ((pairp(expr) === null)) {
      return xaO2MlinScanLoop(rem, curfn, mod, tbl);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaO2MlinScanLoop(xaO2RlinPush3(expr, shad, lshad, rem), curfn, mod, tbl);
      } else {
        const hn = al_str(hd);
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaO2MlinScanLoop(rem, curfn, mod, tbl);
        } else if (al_equal(hn, "case")) {
          return xaO2MlinScanLoop(cons([head(args), shad, lshad], xaO2RlinPushCase3(tail(args), shad, lshad, rem)), curfn, mod, tbl);
        } else if (al_equal(hn, "let")) {
          const bnds = head(args);
          const s1 = xaO2RlinPushRhss3(bnds, shad, lshad, rem);
          const bnames = xaO2LetBndNames(bnds, null);
          const nshad = xaSymSetAddList(bnames, shad);
          const nlshad = xaSymSetAddList(bnames, lshad);
          return xaO2MlinScanLoop(xaO2RlinPush3(tail(args), nshad, nlshad, s1), curfn, mod, tbl);
        } else if (al_equal(hn, "let*")) {
          const res = xaO2RlinScanLetstar(head(args), shad, lshad, rem);
          return xaO2MlinScanLoop(xaO2RlinPush3(tail(args), nth(0n, res), nth(1n, res), nth(2n, res)), curfn, mod, tbl);
        } else if (al_equal(hn, "mv-let")) {
          const s1 = cons([nth(1n, args), shad, lshad], rem);
          const nshad = xaSymSetAddList(head(args), shad);
          const nlshad = xaSymSetAddList(head(args), lshad);
          return xaO2MlinScanLoop(xaO2RlinPush3(tail(tail(args)), nshad, nlshad, s1), curfn, mod, tbl);
        } else if (al_equal(hn, "lambda")) {
          const nshad = xaSymSetAddList(head(args), shad);
          const nlshad = xaSymSetAddList(head(args), lshad);
          return xaO2MlinScanLoop(xaO2RlinPush3(tail(args), nshad, nlshad, rem), curfn, mod, tbl);
        } else if (al_equal(hn, "cond")) {
          return xaO2MlinScanLoop(xaO2RlinPushCond3(args, shad, lshad, rem), curfn, mod, tbl);
        } else if (al_equal(hn, "__xa_setq")) {
          return xaO2MlinScanLoop(cons([nth(1n, args), shad, lshad], rem), curfn, mod, tbl);
        } else {
          const tbl2 = (
            (xaSbHasP(hn, shad) === null)
              ? xaO2MlinRecordCall(hn, args, curfn, shad, lshad, mod, tbl)
              : tbl
          );
          return xaO2MlinScanLoop(xaO2RlinPush3(args, shad, lshad, rem), curfn, mod, tbl2);
        }
      }
    }
  }
}

/** Scans every function body in the module to validate callers of HAMT map FBIP candidates. */
export function xaO2MlinScanDefuns(names: unknown, mod: unknown, tbl: unknown): unknown {
  if ((names === null)) {
    return tbl;
  } else {
    const fn = head(names);
    const frec = tail(xaSbGet(fn, xaCmodXcmfuns(mod)));
    const body = nth(3n, frec);
    if ((xaO2BodyMentionsTblLoop(body, tbl) === null)) {
      return xaO2MlinScanDefuns(tail(names), mod, tbl);
    } else {
      const shad0 = xaSymSetAddList(nth(2n, frec), null);
      const stk0 = xaO2RlinPush3(body, shad0, null, null);
      const tbl2 = xaO2MlinScanLoop(stk0, fn, mod, tbl);
      return xaO2MlinScanDefuns(tail(names), mod, tbl2);
    }
  }
}

/** Extracts proven HAMT map linear-ownership parameter lists for called, non-escaped functions. */
export function xaO2MlinFinalize(names: unknown, funs: unknown, rawtbl: unknown, out: unknown): unknown {
  if ((names === null)) {
    return out;
  } else {
    const fn = head(names);
    const hit = xaSbGet(fn, rawtbl);
    if ((hit === null)) {
      return xaO2MlinFinalize(tail(names), funs, rawtbl, out);
    } else {
      const ent = tail(hit);
      if ((al_equal(nth(0n, ent), 1n) && al_equal(nth(1n, ent), 0n))) {
        const params = nth(2n, tail(xaSbGet(fn, funs)));
        const pnames = xaO2LinCollectNames(params, nth(2n, ent), null);
        if ((pnames === null)) {
          return xaO2MlinFinalize(tail(names), funs, rawtbl, out);
        } else {
          return xaO2MlinFinalize(tail(names), funs, rawtbl, xaSbPut(fn, pnames, out));
        }
      } else {
        return xaO2MlinFinalize(tail(names), funs, rawtbl, out);
      }
    }
  }
}

/**
 * Disables FBIP in-place `reverse` analysis module-wide if any user function shadows `cons`, `reverse`,
 * `null`, `pairp`, `list`, or `values`.
 */
export function xaO2RlinOpsShadowedP(funs: unknown): unknown {
  return (
    al_bool((!(xaSbGet("cons", funs) === null))) ||
    (
      al_bool((!(xaSbGet("reverse", funs) === null))) ||
      (
        al_bool((!(xaSbGet("null", funs) === null))) ||
        (
          al_bool((!(xaSbGet("pairp", funs) === null))) ||
          (al_bool((!(xaSbGet("list", funs) === null))) || al_bool((!(xaSbGet("values", funs) === null))))
        )
      )
    )
  );
}

/** Pushes a sequence onto the FBIP `rlin` stack, passing `tail` only to the last expression. */
export function xaO2RlinPushSeq(xs: unknown, tail_2: unknown, active: unknown, shad: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if ((tail(xs) === null)) {
    return cons([head(xs), tail_2, active, shad], stk);
  } else {
    return xaO2RlinPushSeq(tail(xs), tail_2, active, shad, cons([head(xs), null, active, shad], stk));
  }
}

/** Pushes non-tail expressions onto the FBIP `rlin` stack. */
export function xaO2RlinPushNontail(xs: unknown, active: unknown, shad: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaO2RlinPushNontail(tail(xs), active, shad, cons([head(xs), null, active, shad], stk));
  }
}

/** Collects all arguments of a self-TCO call except the accumulator at parameter index `k`. */
export function xaO2RlinOtherArgs(args: unknown, idx: unknown, k: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else if (al_equal(idx, k)) {
    return xaO2RlinOtherArgs(tail(args), (idx + 1n), k, acc);
  } else {
    return xaO2RlinOtherArgs(tail(args), (idx + 1n), k, cons(head(args), acc));
  }
}

/** Validates and pushes `cond` tests (non-tail) and clause bodies onto the FBIP `rlin` stack. */
export function xaO2RlinPushCond(cls: unknown, tail_2: unknown, active: unknown, shad: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return cons(true, stk);
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return null;
    } else {
      const s1 = (pairp(tail(cl)) ? xaO2RlinPushSeq(tail(cl), tail_2, active, shad, stk) : stk);
      return xaO2RlinPushCond(tail(cls), tail_2, active, shad, cons([head(cl), null, active, shad], s1));
    }
  }
}

/** Validates and pushes `case` clause bodies onto the FBIP `rlin` stack. */
export function xaO2RlinPushCase(cls: unknown, tail_2: unknown, active: unknown, shad: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return cons(true, stk);
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return null;
    } else {
      return xaO2RlinPushCase(tail(cls), tail_2, active, shad, xaO2RlinPushSeq(tail(cl), tail_2, active, shad, stk));
    }
  }
}

/** Sequentially queues `let*` RHSs and tracks shadowing of the active FBIP `rlin` accumulator. */
export function xaO2RlinLetstarStep(bnds: unknown, lbody: unknown, tail_2: unknown, active: unknown, shad: unknown, rem: unknown): unknown {
  if ((bnds === null)) {
    return cons(true, xaO2RlinPushSeq(lbody, tail_2, active, shad, rem));
  } else {
    const b0 = head(bnds);
    if (((pairp(b0) === null) || (symbolp(head(b0)) === null) || (pairp(tail(b0)) === null))) {
      return null;
    } else {
      const v0 = al_str(head(b0));
      const nact = ((al_truthy(active) && al_equal(v0, active)) ? null : active);
      const nshad = xaAvlPut(v0, true, shad);
      return xaO2RlinLetstarStep(tail(bnds), lbody, tail_2, nact, nshad, cons([nth(1n, b0), null, active, shad], rem));
    }
  }
}

/** Recognizes `(reverse active)` in tail position for in-place destructive list reversal. */
export function xaO2RlinRevOfP(expr: unknown, active: unknown, shad: unknown): unknown {
  return (
    pairp(expr)
      ? (
        symbolp(head(expr))
          ? (
            al_equal(al_str(head(expr)), "reverse")
              ? (
                (xaSbHasP("reverse", shad) === null)
                  ? (al_equal(xaListLen(tail(expr)), 1n) ? xaO2IsVarP(nth(1n, expr), active) : null)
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
 * Splits a tail `(values ...)` arg list to verify `(reverse active)` occurs at most once alongside
 * non-aliasing siblings.
 */
export function xaO2RlinValuesSplit(args: unknown, active: unknown, shad: unknown, revseen: unknown, others: unknown): unknown {
  if ((args === null)) {
    return cons(revseen, reverse(others));
  } else {
    const a = head(args);
    if (((revseen === null) && al_truthy(xaO2RlinRevOfP(a, active, shad)))) {
      return xaO2RlinValuesSplit(tail(args), active, shad, true, others);
    } else {
      return xaO2RlinValuesSplit(tail(args), active, shad, revseen, cons(a, others));
    }
  }
}

/** Whitelist of non-escaping predicates (`null`, `pairp`) permitted on an active `rlin` accumulator. */
export function xaO2RlinSafePredP(hn: unknown, args: unknown, active: unknown, shad: unknown): unknown {
  return (
    (xaSbHasP(hn, shad) === null)
      ? (
        al_equal(xaListLen(args), 1n)
          ? ((al_equal(hn, "null") || al_equal(hn, "pairp")) ? xaO2IsVarP(head(args), active) : null)
          : null
      )
      : null
  );
}

/**
 * Explicit-stack FBIP `rlin` verifier proving an accumulator is only extended via `cons`, never escapes,
 * and ends in tail `reverse`.
 */
export function xaO2RlinLoop(stk: unknown, fname: unknown, arity: unknown, k: unknown, hasRev: unknown): unknown {
  if ((stk === null)) {
    return hasRev;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const expr = nth(0n, it);
    const tail_2 = nth(1n, it);
    const active = nth(2n, it);
    const shad = nth(3n, it);
    if ((active === null)) {
      return xaO2RlinLoop(rem, fname, arity, k, hasRev);
    } else if (symbolp(expr)) {
      if (al_equal(al_str(expr), active)) {
        return null;
      } else {
        return xaO2RlinLoop(rem, fname, arity, k, hasRev);
      }
    } else if ((pairp(expr) === null)) {
      return xaO2RlinLoop(rem, fname, arity, k, hasRev);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaO2RlinLoop(xaO2RlinPushNontail(expr, active, shad, rem), fname, arity, k, hasRev);
      } else {
        const hn = al_str(hd);
        if (al_equal(hn, active)) {
          return null;
        } else if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaO2RlinLoop(rem, fname, arity, k, hasRev);
        } else if (al_equal(hn, "with-arena")) {
          if (al_truthy(xaExprsUseVarP(args, active))) {
            return null;
          } else {
            return xaO2RlinLoop(rem, fname, arity, k, hasRev);
          }
        } else if (al_equal(hn, "__xa_uniq")) {
          return xaO2RlinLoop((pairp(tail(args)) ? cons([nth(1n, args), tail_2, active, shad], rem) : rem), fname, arity, k, hasRev);
        } else if (al_equal(hn, "if")) {
          const argc = xaListLen(args);
          if (al_equal(argc, 2n)) {
            const s1 = cons([nth(1n, args), tail_2, active, shad], rem);
            return xaO2RlinLoop(cons([head(args), null, active, shad], s1), fname, arity, k, hasRev);
          } else if (al_equal(argc, 3n)) {
            const s1 = cons([nth(2n, args), tail_2, active, shad], rem);
            const s2 = cons([nth(1n, args), tail_2, active, shad], s1);
            return xaO2RlinLoop(cons([head(args), null, active, shad], s2), fname, arity, k, hasRev);
          } else {
            return null;
          }
        } else if (al_equal(hn, "progn")) {
          return xaO2RlinLoop(xaO2RlinPushSeq(args, tail_2, active, shad, rem), fname, arity, k, hasRev);
        } else if (al_equal(hn, "cond")) {
          const cr = xaO2RlinPushCond(args, tail_2, active, shad, rem);
          if ((cr === null)) {
            return null;
          } else {
            return xaO2RlinLoop(tail(cr), fname, arity, k, hasRev);
          }
        } else if (al_equal(hn, "case")) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
            return null;
          } else {
            const cr = xaO2RlinPushCase(tail(args), tail_2, active, shad, cons([head(args), null, active, shad], rem));
            if ((cr === null)) {
              return null;
            } else {
              return xaO2RlinLoop(tail(cr), fname, arity, k, hasRev);
            }
          }
        } else if (al_equal(hn, "let")) {
          if (((pairp(args) === null) ||
            (pairp(tail(args)) === null) ||
            (xaO2VlinLetBndsOkP(head(args)) === null))) {
            return null;
          } else {
            const bnds = head(args);
            const bnames = xaO2LetBndNames(bnds, null);
            const nact = (al_truthy(xaEuvSymInListP(bnames, active)) ? null : active);
            const nshad = xaSymSetAddList(bnames, shad);
            const s1 = xaO2RlinPushSeq(tail(args), tail_2, nact, nshad, rem);
            return xaO2RlinLoop(xaO2RlinPushNontail(xaO2CollectRhss(bnds, null), active, shad, s1), fname, arity, k, hasRev);
          }
        } else if (al_equal(hn, "let*")) {
          if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
            return null;
          } else {
            const lr = xaO2RlinLetstarStep(head(args), tail(args), tail_2, active, shad, rem);
            if ((lr === null)) {
              return null;
            } else {
              return xaO2RlinLoop(tail(lr), fname, arity, k, hasRev);
            }
          }
        } else if (al_equal(hn, "mv-let")) {
          if (((pairp(args) === null) ||
            (pairp(tail(args)) === null) ||
            (pairp(tail(tail(args))) === null) ||
            (xaO2ScAllSymsP(head(args)) === null))) {
            return null;
          } else {
            const vars = head(args);
            const nact = (al_truthy(xaEuvSymInListP(vars, active)) ? null : active);
            const nshad = xaSymSetAddList(vars, shad);
            const s1 = xaO2RlinPushSeq(tail(tail(args)), tail_2, nact, nshad, rem);
            return xaO2RlinLoop(cons([nth(1n, args), null, active, shad], s1), fname, arity, k, hasRev);
          }
        } else if (al_equal(hn, "lambda")) {
          if (((pairp(args) === null) || (xaO2ScAllSymsP(head(args)) === null))) {
            return null;
          } else if (((!(al_truthy(xaEuvSymInListP(head(args), active)))) &&
            al_truthy(xaExprsUseVarP(tail(args), active)))) {
            return null;
          } else {
            return xaO2RlinLoop(rem, fname, arity, k, hasRev);
          }
        } else if (al_equal(hn, "__xa_setq")) {
          if (((pairp(args) === null) || (symbolp(head(args)) === null) || (pairp(tail(args)) === null))) {
            return null;
          } else if (al_equal(al_str(head(args)), active)) {
            return null;
          } else {
            return xaO2RlinLoop(cons([nth(1n, args), null, active, shad], rem), fname, arity, k, hasRev);
          }
        } else if (al_equal(hn, "__xa_while")) {
          if (al_truthy(xaExprsUseVarP(args, active))) {
            return null;
          } else {
            return xaO2RlinLoop(rem, fname, arity, k, hasRev);
          }
        } else if (al_truthy(xaO2RlinSafePredP(hn, args, active, shad))) {
          return xaO2RlinLoop(rem, fname, arity, k, hasRev);
        } else if (al_truthy(xaO2RlinRevOfP(expr, active, shad))) {
          if ((tail_2 === null)) {
            return null;
          } else {
            return xaO2RlinLoop(rem, fname, arity, k, true);
          }
        } else if ((al_equal(hn, "values") && al_truthy(tail_2) && (xaSbHasP("values", shad) === null))) {
          const vr = xaO2RlinValuesSplit(args, active, shad, null, null);
          if (al_truthy(head(vr))) {
            if (al_truthy(xaExprsUseVarP(tail(vr), active))) {
              return null;
            } else {
              return xaO2RlinLoop(xaO2RlinPushNontail(tail(vr), active, shad, rem), fname, arity, k, true);
            }
          } else {
            return xaO2RlinLoop(xaO2RlinPushNontail(args, active, shad, rem), fname, arity, k, hasRev);
          }
        } else if ((al_equal(hn, fname) && (xaSbHasP(hn, shad) === null))) {
          if (((tail_2 === null) || (!(al_equal(xaListLen(args), arity))))) {
            return null;
          } else {
            const chk = xaO2RlinSelfChecks(nth(k, args), xaO2RlinOtherArgs(args, 0n, k, null), active, shad);
            if (al_eq(chk, sym("bad"))) {
              return null;
            } else {
              return xaO2RlinLoop(xaO2RlinPushNontail(chk, active, shad, rem), fname, arity, k, hasRev);
            }
          }
        } else {
          return xaO2RlinLoop(xaO2RlinPushNontail(args, active, shad, rem), fname, arity, k, hasRev);
        }
      }
    }
  }
}

/** Verifies whether parameter `k` qualifies for FBIP in-place `reverse` across its function body. */
export function xaO2CheckRlinBody(fname: unknown, arity: unknown, k: unknown, pname: unknown, params: unknown, body: unknown): unknown {
  const shad0 = xaSymSetAddList(params, null);
  return xaO2RlinLoop(xaO2RlinPushSeq(body, true, pname, shad0, null), fname, arity, k, null);
}

/** Counts occurrences of a parameter name to reject duplicate parameter names in `rlin` candidates. */
export function xaO2RlinCountSym(pn: unknown, params: unknown, cnt: unknown): unknown {
  if ((params === null)) {
    return cnt;
  } else if (al_equal(al_str(head(params)), pn)) {
    return xaO2RlinCountSym(pn, tail(params), (cnt + 1n));
  } else {
    return xaO2RlinCountSym(pn, tail(params), cnt);
  }
}

/** Computes initial per-parameter `rlin` candidate flags for unique, unmutated, uncaptured parameters. */
export function xaO2RlinInitFlags(fname: unknown, arity: unknown, params: unknown, idx: unknown, allparams: unknown, body: unknown, mset: unknown, cset: unknown, has1: unknown, acc: unknown): unknown {
  if ((params === null)) {
    if (al_truthy(has1)) {
      return cons(true, reverse(acc));
    } else {
      return null;
    }
  } else {
    const pn = al_str(head(params));
    const ok = (
      (!(al_equal(pn, "nil")))
        ? (
          (!(al_equal(pn, "t")))
            ? (
              (xaSbHasP(pn, mset) === null)
                ? (
                  (xaSbHasP(pn, cset) === null)
                    ? (
                      al_equal(xaO2RlinCountSym(pn, allparams, 0n), 1n)
                        ? xaO2CheckRlinBody(fname, arity, idx, pn, allparams, body)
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
    const flg = (al_truthy(ok) ? 1n : 0n);
    const nh = (al_truthy(ok) ? true : has1);
    return xaO2RlinInitFlags(fname, arity, tail(params), (idx + 1n), allparams, body, mset, cset, nh, cons(flg, acc));
  }
}

/** Pushes expressions paired with `(shad lshad)` onto the `rlin` call-site scanner stack. */
export function xaO2RlinPush3(xs: unknown, shad: unknown, lshad: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaO2RlinPush3(tail(xs), shad, lshad, cons([head(xs), shad, lshad], stk));
  }
}

/** Pushes `let` initializer RHSs paired with `(shad lshad)` onto the `rlin` call-site scanner stack. */
export function xaO2RlinPushRhss3(bnds: unknown, shad: unknown, lshad: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return stk;
  } else {
    const b = head(bnds);
    if ((pairp(b) && pairp(tail(b)))) {
      return xaO2RlinPushRhss3(tail(bnds), shad, lshad, cons([nth(1n, b), shad, lshad], stk));
    } else {
      return xaO2RlinPushRhss3(tail(bnds), shad, lshad, stk);
    }
  }
}

/** Pushes all `cond` clause expressions paired with `(shad lshad)` onto the `rlin` call-site scanner stack. */
export function xaO2RlinPushCond3(cls: unknown, shad: unknown, lshad: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      return xaO2RlinPushCond3(tail(cls), shad, lshad, xaO2RlinPush3(cl, shad, lshad, stk));
    } else {
      return xaO2RlinPushCond3(tail(cls), shad, lshad, stk);
    }
  }
}

/** Pushes all `case` clause bodies paired with `(shad lshad)` onto the `rlin` call-site scanner stack. */
export function xaO2RlinPushCase3(cls: unknown, shad: unknown, lshad: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      return xaO2RlinPushCase3(tail(cls), shad, lshad, xaO2RlinPush3(tail(cl), shad, lshad, stk));
    } else {
      return xaO2RlinPushCase3(tail(cls), shad, lshad, stk);
    }
  }
}

/** Queues `let*` RHSs while extending both `shad` and local-shadow `lshad` for `rlin` call-site scanning. */
export function xaO2RlinScanLetstar(bnds: unknown, shad: unknown, lshad: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return [shad, lshad, stk];
  } else {
    const b = head(bnds);
    if (((pairp(b) === null) || (pairp(tail(b)) === null))) {
      return xaO2RlinScanLetstar(tail(bnds), shad, lshad, stk);
    } else {
      const s1 = cons([nth(1n, b), shad, lshad], stk);
      const vn = al_str(xaMacBndVar(b));
      return xaO2RlinScanLetstar(tail(bnds), xaAvlPut(vn, true, shad), xaAvlPut(vn, true, lshad), s1);
    }
  }
}

/**
 * Tests whether a self-call passes accumulator `pn` directly, via `(cons _ pn)` or through a join of those
 * (xa-o2-join-arg-walk).
 */
export function xaO2RlinSelfPassP(arg: unknown, pn: unknown, shad: unknown): unknown {
  return al_bool((!(xaO2JoinArgWalk([cons(arg, shad)], sym("r"), pn, sym("none"), null, null) === null)));
}

/**
 * Expressions of an `rlin` self-call that may not mention the accumulator `active` (the other arguments and the
 * accumulator argument's join checks), or `'bad` when the accumulator argument has another shape or one mentions it.
 */
export function xaO2RlinSelfChecks(ak: unknown, others: unknown, active: unknown, shad: unknown): unknown {
  const jr = xaO2JoinArgWalk([cons(ak, shad)], sym("r"), active, sym("none"), null, null);
  if ((jr === null)) {
    return sym("bad");
  } else {
    const chk = xaAppendFast(tail(jr), others);
    if (al_truthy(xaExprsUseVarP(chk, active))) {
      return sym("bad");
    } else {
      return chk;
    }
  }
}

/**
 * Intersects self-call arguments against `rlin` flags, accepting fresh spines or unshadowed `pn`/`(cons _
 * pn)` pass-through.
 */
export function xaO2RlinMergeSelf(args: unknown, params: unknown, flags: unknown, shad: unknown, lshad: unknown, mod: unknown, acc: unknown): unknown {
  if ((flags === null)) {
    return reverse(acc);
  } else {
    const flg = head(flags);
    const a0 = head(args);
    const pn = al_str(head(params));
    if (al_equal(flg, 0n)) {
      return xaO2RlinMergeSelf(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(0n, acc));
    } else if ((al_truthy(xaO2FreshSpineP(a0, shad, mod)) ||
      ((xaSbHasP(pn, lshad) === null) && al_truthy(xaO2RlinSelfPassP(a0, pn, shad))))) {
      return xaO2RlinMergeSelf(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(1n, acc));
    } else {
      return xaO2RlinMergeSelf(tail(args), tail(params), tail(flags), shad, lshad, mod, cons(0n, acc));
    }
  }
}

/**
 * Records a direct call site against the `rlin` table, verifying fresh spines on external calls and
 * pass-through on self-calls.
 */
export function xaO2RlinRecordCall(hname: unknown, args: unknown, curfn: unknown, shad: unknown, lshad: unknown, mod: unknown, tbl: unknown): unknown {
  const hit = xaSbGet(hname, tbl);
  if ((hit === null)) {
    return tbl;
  } else {
    const ent = tail(hit);
    if (al_equal(nth(1n, ent), 1n)) {
      return tbl;
    } else {
      const frec = tail(xaSbGet(hname, xaCmodXcmfuns(mod)));
      if ((!(al_equal(xaListLen(args), nth(1n, frec))))) {
        return xaFpMarkEscape(hname, tbl);
      } else if (al_equal(hname, curfn)) {
        const nflags = xaO2RlinMergeSelf(args, nth(2n, frec), nth(2n, ent), shad, lshad, mod, null);
        return xaSbPut(hname, [nth(0n, ent), 0n, nflags], tbl);
      } else {
        const nflags = xaO2LinMergeExt(args, nth(2n, ent), shad, mod, null);
        return xaSbPut(hname, [1n, 0n, nflags], tbl);
      }
    }
  }
}

/** Explicit-stack call-site and escape scanner verifying all callers supply freshly owned spines to `rlin` callees. */
export function xaO2RlinScanLoop(stk: unknown, curfn: unknown, mod: unknown, tbl: unknown): unknown {
  if ((stk === null)) {
    return tbl;
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const expr = nth(0n, top);
    const shad = nth(1n, top);
    const lshad = nth(2n, top);
    if (symbolp(expr)) {
      const nm = al_str(expr);
      if ((xaSbHasP(nm, shad) === null)) {
        return xaO2RlinScanLoop(rem, curfn, mod, xaFpMarkEscape(nm, tbl));
      } else {
        return xaO2RlinScanLoop(rem, curfn, mod, tbl);
      }
    } else if ((pairp(expr) === null)) {
      return xaO2RlinScanLoop(rem, curfn, mod, tbl);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaO2RlinScanLoop(xaO2RlinPush3(expr, shad, lshad, rem), curfn, mod, tbl);
      } else {
        const hn = al_str(hd);
        if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
          return xaO2RlinScanLoop(rem, curfn, mod, tbl);
        } else if (al_equal(hn, "case")) {
          return xaO2RlinScanLoop(cons([head(args), shad, lshad], xaO2RlinPushCase3(tail(args), shad, lshad, rem)), curfn, mod, tbl);
        } else if (al_equal(hn, "let")) {
          const bnds = head(args);
          const s1 = xaO2RlinPushRhss3(bnds, shad, lshad, rem);
          const bnames = xaO2LetBndNames(bnds, null);
          const nshad = xaSymSetAddList(bnames, shad);
          const nlshad = xaSymSetAddList(bnames, lshad);
          return xaO2RlinScanLoop(xaO2RlinPush3(tail(args), nshad, nlshad, s1), curfn, mod, tbl);
        } else if (al_equal(hn, "let*")) {
          const res = xaO2RlinScanLetstar(head(args), shad, lshad, rem);
          return xaO2RlinScanLoop(xaO2RlinPush3(tail(args), nth(0n, res), nth(1n, res), nth(2n, res)), curfn, mod, tbl);
        } else if (al_equal(hn, "mv-let")) {
          const s1 = cons([nth(1n, args), shad, lshad], rem);
          const nshad = xaSymSetAddList(head(args), shad);
          const nlshad = xaSymSetAddList(head(args), lshad);
          return xaO2RlinScanLoop(xaO2RlinPush3(tail(tail(args)), nshad, nlshad, s1), curfn, mod, tbl);
        } else if (al_equal(hn, "lambda")) {
          const nshad = xaSymSetAddList(head(args), shad);
          const nlshad = xaSymSetAddList(head(args), lshad);
          return xaO2RlinScanLoop(xaO2RlinPush3(tail(args), nshad, nlshad, rem), curfn, mod, tbl);
        } else if (al_equal(hn, "cond")) {
          return xaO2RlinScanLoop(xaO2RlinPushCond3(args, shad, lshad, rem), curfn, mod, tbl);
        } else if (al_equal(hn, "__xa_setq")) {
          return xaO2RlinScanLoop(cons([nth(1n, args), shad, lshad], rem), curfn, mod, tbl);
        } else {
          const tbl2 = (
            (xaSbHasP(hn, shad) === null)
              ? xaO2RlinRecordCall(hn, args, curfn, shad, lshad, mod, tbl)
              : tbl
          );
          return xaO2RlinScanLoop(xaO2RlinPush3(args, shad, lshad, rem), curfn, mod, tbl2);
        }
      }
    }
  }
}

/** Scans every function body in the module to validate callers of FBIP `rlin` candidates. */
export function xaO2RlinScanDefuns(names: unknown, mod: unknown, tbl: unknown): unknown {
  if ((names === null)) {
    return tbl;
  } else {
    const fn = head(names);
    const frec = tail(xaSbGet(fn, xaCmodXcmfuns(mod)));
    const body = nth(3n, frec);
    if ((xaO2BodyMentionsTblLoop(body, tbl) === null)) {
      return xaO2RlinScanDefuns(tail(names), mod, tbl);
    } else {
      const shad0 = xaSymSetAddList(nth(2n, frec), null);
      const stk0 = xaO2RlinPush3(body, shad0, null, null);
      const tbl2 = xaO2RlinScanLoop(stk0, fn, mod, tbl);
      return xaO2RlinScanDefuns(tail(names), mod, tbl2);
    }
  }
}

/** Explicit-stack scan checking whether an AST constructs any unboxed `__xa_raw_f64_struct` or `__xa_raw_i64_struct`. */
export function xaO2HasRawStructLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (symbolp(e)) {
      const nm = al_str(e);
      if ((al_equal(nm, "__xa_raw_f64_struct") || al_equal(nm, "__xa_raw_i64_struct"))) {
        return true;
      } else {
        return xaO2HasRawStructLoop(rem);
      }
    } else if (pairp(e)) {
      if ((symbolp(head(e)) &&
        (al_equal(al_str(head(e)), "quote") || al_equal(al_str(head(e)), "__xa_vec_lit")))) {
        return xaO2HasRawStructLoop(rem);
      } else {
        return xaO2HasRawStructLoop(cons(head(e), cons(tail(e), rem)));
      }
    } else {
      return xaO2HasRawStructLoop(rem);
    }
  }
}

/** Track up to 2 distinct using blocks per var: `(list b0)` or `(list b0 b1)` or `'many`. */
// local
function xaAirR1MarkUse(v: unknown, b: bigint, um: unknown): unknown {
  const cur = (um.get(v) ?? null);
  if ((cur === null)) {
    return mapPut(um, v, [b]);
  } else if (al_eq(cur, sym("many"))) {
    return um;
  } else if (al_equal(head(cur), b)) {
    return um;
  } else if ((tail(cur) === null)) {
    return mapPut(um, v, [head(cur), b]);
  } else if (al_equal(head(tail(cur)), b)) {
    return um;
  } else {
    return mapPut(um, v, sym("many"));
  }
}

// local
function xaAirR1MarkBargs(as: unknown, b: bigint, um: unknown): unknown {
  if ((as === null)) {
    return um;
  } else {
    const a = head(as);
    return xaAirR1MarkBargs(tail(as), b, (al_eq(xaAirVOpTag(a), sym("var")) ? xaAirR1MarkUse(xaAirVOpArg1(a), b, um) : um));
  }
}

// local
function xaAirR1MarkOps(as: unknown, b: bigint, um: unknown): unknown {
  if ((as === null)) {
    return um;
  } else {
    const a = head(as);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("var"))) {
      return xaAirR1MarkOps(tail(as), b, xaAirR1MarkUse(xaAirVOpArg1(a), b, um));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR1MarkOps(tail(as), b, xaAirR1MarkBargs(xaAirVOpArg2(a), b, um));
    } else if (al_eq(tg, sym("sw-arm"))) {
      const br = xaAirVOpArg2(a);
      return xaAirR1MarkOps(tail(as), b, (al_eq(xaAirVOpTag(br), sym("blk-ref")) ? xaAirR1MarkBargs(xaAirVOpArg2(br), b, um) : um));
    } else {
      return xaAirR1MarkOps(tail(as), b, um);
    }
  }
}

// local
function xaAirR1UsesInsts(insts: readonly unknown[], i: bigint, n: bigint, b: bigint, um: unknown): unknown {
  if ((i >= n)) {
    return um;
  } else {
    return xaAirR1UsesInsts(insts, al_wrap((i + 1n)), n, b, xaAirR1MarkOps(xaAirInstArgs(al_vec_ref(insts, i)), b, um));
  }
}

export function xaAirR1UsesBlks(blocks: readonly unknown[], b: bigint, nb: bigint, um: unknown): unknown {
  if ((b >= nb)) {
    return um;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const um1 = xaAirR1UsesInsts(insts, 0n, al_len(insts), b, um);
    const um2 = ((tm === null) ? um1 : xaAirR1MarkOps(xaAirTermArgs(tm), b, um1));
    return xaAirR1UsesBlks(blocks, al_wrap((b + 1n)), nb, um2);
  }
}

/** Never sink `l.sext`/`l.zext` away from their producing `l.load`/`l.loadx` (preserves fused `movslq`/`movzbl`). */
export function xaAirR1PureSinkOpP(op: unknown): unknown {
  return (
    al_equal(op, "l.add") ||
    (
      al_equal(op, "l.sub") ||
      (
        al_equal(op, "l.and") ||
        (
          al_equal(op, "l.or") ||
          (
            al_equal(op, "l.xor") ||
            (
              al_equal(op, "l.shl") ||
              (
                al_equal(op, "l.sar") ||
                (
                  al_equal(op, "l.shr") ||
                  (al_equal(op, "l.trunc") || (al_equal(op, "l.fix.word") || al_equal(op, "h.const")))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** True when no var operand of `as` has GC-managed `val` type (safe to sink across any block without extending GC roots). */
export function xaAirR1NoValArgsP(as: unknown, vt: unknown): unknown {
  if ((as === null)) {
    return true;
  } else if ((al_eq(xaAirVOpTag(head(as)), sym("var")) &&
    al_equal(al_str(xaAirVValType(xaAirVOpArg1(head(as)), vt)), "val"))) {
    return null;
  } else {
    return xaAirR1NoValArgsP(tail(as), vt);
  }
}

/** True when instruction `ins` is a pinned op (such as `h.refine`) that must stay in the leading prefix of its block. */
export function xaAirR1PinnedInstP(ins: unknown): unknown {
  const op = xaAirInstOp(ins);
  const opstr = (stringp(op) ? op : al_str(op));
  if (al_equal(opstr, "h.refine")) {
    return true;
  } else {
    const info = xaAirOpInfo(opstr);
    return (al_bool((!(info === null))) && al_bool((!((nth(5n, info) & 4n) === 0n))));
  }
}

/** Strictly tail-recursive check whether variable name `dn` appears in fact S-expression worklist `wl`. */
// local
function xaAirR1SexpHasVarWl(wl: unknown, dn: unknown): unknown {
  if ((wl === null)) {
    return null;
  } else if (pairp(head(wl))) {
    return xaAirR1SexpHasVarWl(cons(head(head(wl)), cons(tail(head(wl)), tail(wl))), dn);
  } else if (((stringp(head(wl)) || symbolp(head(wl))) && al_equal(al_str(head(wl)), dn))) {
    return true;
  } else {
    return xaAirR1SexpHasVarWl(tail(wl), dn);
  }
}

/** True when any leading pinned instruction in `v` references `dn` in its operands or facts. */
export function xaAirR1PinnedUsesVarP(v: readonly unknown[], i: bigint, n: bigint, dn: unknown): unknown {
  if (((i >= n) || (!(al_truthy(xaAirR1PinnedInstP(al_vec_ref(v, i))))))) {
    return null;
  } else {
    const ins = al_vec_ref(v, i);
    const hit = al_or(
      xaAirSbbOpsUsesAnyP(xaAirInstArgs(ins), mapPut(new Map(), dn, true)),
      () => xaAirR1SexpHasVarWl(xaAirInstFacts(ins), dn)
    );
    if (al_truthy(hit)) {
      return true;
    } else {
      return xaAirR1PinnedUsesVarP(v, al_wrap((i + 1n)), n, dn);
    }
  }
}

/** True when block `tid`'s leading pinned-op prefix references variable `dn`. */
export function xaAirR1BlkPinnedUsesP(blocks: readonly unknown[], tid: bigint, dn: unknown): unknown {
  const insts = xaAirBlkInsts(al_vec_ref(blocks, tid));
  return xaAirR1PinnedUsesVarP(insts, 0n, al_len(insts), dn);
}

/** Append remaining instructions `v[i..n)` onto reverse accumulator `acc` and return a forward vector. */
// local
function xaAirR1CopyTail(v: readonly unknown[], i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirR1CopyTail(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), acc));
  }
}

/** Push leading pinned instructions `v[i..p)` in reverse onto `acc`, returning `(cons p acc)`. */
// local
function xaAirR1PushPinned(v: readonly unknown[], i: bigint, n: bigint, acc: unknown): unknown {
  if (((i >= n) || (!(al_truthy(xaAirR1PinnedInstP(al_vec_ref(v, i))))))) {
    return cons(i, acc);
  } else {
    return xaAirR1PushPinned(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), acc));
  }
}

// local
function xaAirR1SinkScanBlk(blocks: readonly unknown[], insts: readonly unknown[], i: bigint, b: bigint, coldM: unknown, um: unknown, vt: unknown, taken: unknown, sinkM: unknown, csubM: unknown, sunkFrom: unknown, kept: unknown, chg: unknown): unknown {
  if ((i < 0n)) {
    return [xaAirListToVec(kept), taken, sinkM, csubM, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const op = al_str(xaAirInstOp(ins));
    const dn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    const tgts = ((dn === null) ? null : (um.get(dn) ?? null));
    const can = (
      pairp(tgts)
        ? (
          (!(al_eq(tgts, sym("many"))))
            ? (
              (!csubM.has(b))
                ? (al_truthy(xaAirR1PureSinkOpP(op)) ? xaAirR1NoValArgsP(xaAirInstArgs(ins), vt) : null)
                : null
            )
            : null
        )
        : null
    );
    if ((al_truthy(can) &&
      (tail(tgts) === null) &&
      (!(head(tgts) === b)) &&
      coldM.has(head(tgts)) &&
      (!csubM.has(head(tgts))) &&
      (!(al_truthy(xaAirR1BlkPinnedUsesP(blocks, head(tgts), dn)))))) {
      const t0 = head(tgts);
      return xaAirR1SinkScanBlk(blocks, insts, al_wrap((i - 1n)), b, coldM, um, vt, taken, mapPut(sinkM, t0, cons(ins, (sinkM.get(t0) ?? null))), csubM, sunkFrom, kept, true);
    } else if ((al_truthy(can) &&
      pairp(tail(tgts)) &&
      (tail(tail(tgts)) === null) &&
      (!(head(tgts) === b)) &&
      (!(head(tail(tgts)) === b)) &&
      coldM.has(head(tgts)) &&
      coldM.has(head(tail(tgts))) &&
      (!sunkFrom.has(head(tgts))) &&
      (!sunkFrom.has(head(tail(tgts)))) &&
      (!sinkM.has(head(tgts))) &&
      (!sinkM.has(head(tail(tgts)))) &&
      (!csubM.has(head(tgts))) &&
      (!csubM.has(head(tail(tgts)))) &&
      (!(al_truthy(xaAirR1BlkPinnedUsesP(blocks, head(tgts), dn)))) &&
      (!(al_truthy(xaAirR1BlkPinnedUsesP(blocks, head(tail(tgts)), dn)))))) {
      const t0 = head(tgts);
      const t1 = head(tail(tgts));
      const dn2 = xaAirOptLoopFreshBlk(("_r1c_" + dn + "_"), "", t1, vt, taken);
      const d0 = head(ds);
      const ins2 = xaAirMkInst(
        [[dn2, xaAirVDstType(d0)]],
        op,
        xaAirInstArgs(ins),
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      const sm1 = mapPut(sinkM, t0, cons(ins, (sinkM.get(t0) ?? null)));
      const sm2 = mapPut(sm1, t1, cons(ins2, (sm1.get(t1) ?? null)));
      const cs1 = mapPut(csubM, t1, mapPut((csubM.has(t1) ? (csubM.get(t1) ?? null) : new Map()), dn, [sym("var"), dn2]));
      return xaAirR1SinkScanBlk(blocks, insts, al_wrap((i - 1n)), b, coldM, um, vt, mapPut(taken, dn2, true), sm2, cs1, sunkFrom, kept, true);
    } else {
      return xaAirR1SinkScanBlk(blocks, insts, al_wrap((i - 1n)), b, coldM, um, vt, taken, sinkM, csubM, sunkFrom, cons(ins, kept), chg);
    }
  }
}

// local
function xaAirR1ColdSet(blocks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const isC = xaAirOptLicmTagP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "cold");
    return xaAirR1ColdSet(blocks, al_wrap((b + 1n)), nb, (al_truthy(isC) ? mapPut(m, b, true) : m));
  }
}

// local
function xaAirR1SinkBlks(blocks: readonly unknown[], rrpo: unknown, coldM: unknown, um: unknown, vt: unknown, taken: unknown, sinkM: unknown, csubM: unknown, sunkFrom: unknown, edits: unknown, chg: unknown): unknown {
  if ((rrpo === null)) {
    return [edits, sinkM, csubM, chg];
  } else if (coldM.has(head(rrpo))) {
    return xaAirR1SinkBlks(blocks, tail(rrpo), coldM, um, vt, taken, sinkM, csubM, sunkFrom, edits, chg);
  } else {
    const b = head(rrpo);
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaAirR1SinkScanBlk(blocks, insts, al_wrap((al_len(insts) - 1n)), b, coldM, um, vt, taken, sinkM, csubM, sunkFrom, null, null);
    const bchg = nth(4n, r);
    const ed1 = (
      al_truthy(bchg)
        ? mapPut(edits, b, xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          nth(0n, r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        ))
        : edits
    );
    return xaAirR1SinkBlks(blocks, tail(rrpo), coldM, um, vt, nth(1n, r), nth(2n, r), nth(3n, r), (al_truthy(bchg) ? mapPut(sunkFrom, b, true) : sunkFrom), ed1, (al_truthy(chg) ? chg : bchg));
  }
}

/** Tail-recursively split leading pinned instructions of list `ys` and insert forward-ordered `xs` after them. */
// local
function xaAirR1PrependListLoop(xs: unknown, ys: unknown, acc: unknown): unknown {
  if ((pairp(ys) && al_truthy(xaAirR1PinnedInstP(head(ys))))) {
    return xaAirR1PrependListLoop(xs, tail(ys), cons(head(ys), acc));
  } else {
    return xaRevPrepend(xaRevPrepend(xs, acc), ys);
  }
}

/** Insert forward-ordered instructions `xs` immediately after the leading pinned-op prefix of list `ys`. */
export function xaAirR1PrependList(xs: unknown, ys: unknown): unknown {
  if ((xs === null)) {
    return ys;
  } else {
    return xaAirR1PrependListLoop(xs, ys, null);
  }
}

/** Insert forward-ordered instructions `xs` immediately after the leading pinned-op prefix of `v`. */
export function xaAirR1PrependVec(xs: unknown, v: readonly unknown[], i: bigint, n: bigint, acc: unknown): unknown {
  const pr = xaAirR1PushPinned(v, i, n, null);
  const p = head(pr);
  const a1 = xaRevPrepend(xs, tail(pr));
  return xaAirR1CopyTail(v, p, n, a1);
}

// local
function xaAirR1SubstInsts(insts: readonly unknown[], i: bigint, n: bigint, sm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    const nas = xaAirOptSubstOps(xaAirInstArgs(ins), sm, null);
    return xaAirR1SubstInsts(insts, al_wrap((i + 1n)), n, sm, cons(
      xaAirMkInst(
        xaAirInstDsts(ins),
        xaAirInstOp(ins),
        nas,
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      ),
      acc
    ));
  }
}

export function xaAirR1SinkApply(blocks: readonly unknown[], b: bigint, nb: bigint, edits: unknown, sinkM: unknown, csubM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const b0 = (edits.has(b) ? (edits.get(b) ?? null) : al_vec_ref(blocks, b));
    const snk = (sinkM.get(b) ?? null);
    const csm = (csubM.get(b) ?? null);
    const i0 = xaAirBlkInsts(b0);
    const i1 = ((csm === null) ? i0 : xaAirR1SubstInsts(i0, 0n, al_len(i0), csm, null));
    const t0 = xaAirBlkTerm(b0);
    const t1 = (
      ((csm === null) || (t0 === null))
        ? t0
        : xaAirMkTerm(
          xaAirTermOp(t0),
          xaAirOptSubstOps(xaAirTermArgs(t0), csm, null),
          xaAirTermSrc(t0),
          xaAirTermAttrs(t0)
        )
    );
    const i2 = ((snk === null) ? i1 : xaAirR1PrependVec(snk, i1, 0n, al_len(i1), reverse(snk)));
    const b1 = (
      ((snk === null) && (csm === null))
        ? b0
        : xaAirMkBlk(b, xaAirBlkName(b0), xaAirBlkParams(b0), i2, t1, xaAirBlkAttrs(b0))
    );
    return xaAirR1SinkApply(blocks, al_wrap((b + 1n)), nb, edits, sinkM, csubM, cons(b1, acc));
  }
}

/** Public entry R1-B: Sink pure non-val-operand instructions used solely in 1-2 cold blocks (3 rounds for chains). */
// local
function xaAirOptR1SinkOnce(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const vt = xaAirFnValtbl(fn);
  const coldM = xaAirR1ColdSet(blocks, 0n, nb, new Map());
  if ((al_len(coldM) === 0n)) {
    return fn;
  } else {
    const pri = xaAirOptBlksPri(blocks, xaAirFnBlkidx(fn));
    const rpo = nth(1n, pri);
    if ((!(xaListLen(rpo) === nb))) {
      return fn;
    } else {
      const um = xaAirR1UsesBlks(blocks, 0n, nb, new Map());
      const r = xaAirR1SinkBlks(blocks, reverse(rpo), coldM, um, vt, new Map(), new Map(), new Map(), new Map(), new Map(), null);
      if ((!(al_truthy(nth(3n, r))))) {
        return fn;
      } else {
        return xaAirOptRebuildFn(fn, xaAirR1SinkApply(blocks, 0n, nb, nth(0n, r), nth(1n, r), nth(2n, r), null));
      }
    }
  }
}

export function xaAirOptR1SinkColdFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const f1 = xaAirOptR1SinkOnce(fn);
    if (al_eq(f1, fn)) {
      return fn;
    } else {
      const f2 = xaAirOptR1SinkOnce(f1);
      if (al_eq(f2, f1)) {
        return f1;
      } else {
        return xaAirOptR1SinkOnce(f2);
      }
    }
  }
}

/** Match single-pred `B2` with 0 params and 1 inst `(c2 = l.ult (i K2) ln; br c2 B3 Trap)` where `K2 >= k1`. */
// local
function xaAirR1MatchC2(blk: unknown, k1: bigint, ln: unknown, trap: unknown): unknown {
  const ps = xaAirBlkParams(blk);
  const insts = xaAirBlkInsts(blk);
  const tm = xaAirBlkTerm(blk);
  if ((pairp(ps) ||
    (!(al_len(insts) === 1n)) ||
    (tm === null) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
    return null;
  } else {
    const i0 = al_vec_ref(insts, 0n);
    const d0 = xaAirInstDsts(i0);
    const a0 = xaAirInstArgs(i0);
    const tas = xaAirTermArgs(tm);
    if ((al_equal(al_str(xaAirInstOp(i0)), "l.ult") &&
      pairp(d0) &&
      (tail(d0) === null) &&
      (xaListLen(a0) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, a0)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0n, a0)))) &&
      (xaAirVOpArg1(nth(0n, a0)) >= k1) &&
      (xaAirVOpArg1(nth(0n, a0)) <= 1073741823n) &&
      al_eq(xaAirVOpTag(nth(1n, a0)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, a0)), ln) &&
      (xaListLen(tas) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, tas)), xaAirVDstName(head(d0))) &&
      al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) &&
      (xaAirVOpArg2(nth(2n, tas)) === null) &&
      al_equal(xaAirVOpArg1(nth(2n, tas)), trap))) {
      return [xaAirVOpArg1(nth(0n, a0)), xaAirVDstName(head(d0)), nth(1n, tas)];
    } else {
      return null;
    }
  }
}

/**
 * Match single-pred `B2` with 0 params and 2 insts `(v2 = l.add base (i K2); c2 = l.ult v2 ln; br c2 B3 F2)`
 * where `base` is either `x` (so `d = K2`) or `x`'s base `bx` (`x = l.add bx K1`, so `d = K2 - K1`), `1 <= d <= 16`.
 */
// local
function xaAirR1MatchBw2(blk: unknown, x: unknown, ln: unknown, bx: unknown, k1: bigint): unknown {
  const ps = xaAirBlkParams(blk);
  const insts = xaAirBlkInsts(blk);
  const tm = xaAirBlkTerm(blk);
  if ((pairp(ps) ||
    (!(al_len(insts) === 2n)) ||
    (tm === null) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
    return null;
  } else {
    const i0 = al_vec_ref(insts, 0n);
    const i1 = al_vec_ref(insts, 1n);
    const d0 = xaAirInstDsts(i0);
    const d1 = xaAirInstDsts(i1);
    const a0 = xaAirInstArgs(i0);
    const a1 = xaAirInstArgs(i1);
    const tas = xaAirTermArgs(tm);
    const isAdd = (
      al_equal(al_str(xaAirInstOp(i0)), "l.add")
        ? (
          pairp(d0)
            ? (
              (tail(d0) === null)
                ? (
                  (xaListLen(a0) === 2n)
                    ? (
                      al_eq(xaAirVOpTag(nth(0n, a0)), sym("var"))
                        ? (
                          al_eq(xaAirVOpTag(nth(1n, a0)), sym("imm-i"))
                            ? xaAirS3FixnumP(xaAirVOpArg1(nth(1n, a0)))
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
    const b0 = (al_truthy(isAdd) ? xaAirVOpArg1(nth(0n, a0)) : null);
    const k2 = (al_truthy(isAdd) ? xaAirVOpArg1(nth(1n, a0)) : -1n);
    const dk = ((al_truthy(isAdd) && al_equal(b0, x)) ? k2 : ((al_truthy(isAdd) && (!(bx === null)) && al_equal(b0, bx)) ? al_wrap((k2 - k1)) : -1n));
    if (((dk >= 1n) &&
      (dk <= 16n) &&
      al_equal(al_str(xaAirInstOp(i1)), "l.ult") &&
      pairp(d1) &&
      (tail(d1) === null) &&
      (xaListLen(a1) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, a1)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, a1)), xaAirVDstName(head(d0))) &&
      al_eq(xaAirVOpTag(nth(1n, a1)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, a1)), ln) &&
      (xaListLen(tas) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, tas)), xaAirVDstName(head(d1))) &&
      al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
      (xaAirVOpArg2(nth(1n, tas)) === null) &&
      al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))) {
      return [dk, xaAirVDstName(head(d0)), xaAirVDstName(head(d1)), xaAirVOpArg1(nth(1n, tas)), nth(2n, tas), i0];
    } else {
      return null;
    }
  }
}

/** Unwrap `x = (l.add bx (i K1))` (`1 <= K1 <= 16`) in `def-m`, returning `(cons bx K1)` or `(cons nil 0)`. */
// local
function xaAirR1AddkOf(x: unknown, defM: unknown): unknown {
  const ins = (defM.get(x) ?? null);
  if (((ins === null) || (!(al_equal(al_str(xaAirInstOp(ins)), "l.add"))))) {
    return cons(null, 0n);
  } else {
    const as = xaAirInstArgs(ins);
    if (((xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
      (xaAirVOpArg1(nth(1n, as)) >= 1n) &&
      (xaAirVOpArg1(nth(1n, as)) <= 16n))) {
      return cons(xaAirVOpArg1(nth(0n, as)), xaAirVOpArg1(nth(1n, as)));
    } else {
      return cons(null, 0n);
    }
  }
}

/** Compute map of all blocks dominated by `root` under `idom` (for SSA-dominance checks). */
export function xaAirR1DomSet(blocks: readonly unknown[], b: bigint, nb: bigint, root: bigint, idom: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    return xaAirR1DomSet(blocks, al_wrap((b + 1n)), nb, root, idom, (al_truthy(xaAirR1DomP(root, b, idom, nb)) ? mapPut(m, b, true) : m));
  }
}

/**
 * Scan blocks for C1 (const-const same-trap `l.ult`) and C2 (different-fallback `x <u ln` + `x+d <u ln`).
 * Tracks bypassed inner blocks in `skip-m` so a bypassed `B2` can never be chained as a new outer block.
 */
// local
function xaAirR1BceScan(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, idom: unknown, predCnt: unknown, lenM: unknown, defM: unknown, vt: unknown, taken: unknown, limM: unknown, insM: unknown, preM: unknown, skipM: unknown, edits: unknown, extra: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [edits, insM, preM, extra, chg];
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const n = al_len(insts);
    const tm = xaAirBlkTerm(blk);
    if (((n < 1n) ||
      (tm === null) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
      edits.has(b) ||
      skipM.has(b))) {
      return xaAirR1BceScan(blocks, al_wrap((b + 1n)), nb, blkidx, idom, predCnt, lenM, defM, vt, taken, limM, insM, preM, skipM, edits, extra, chg);
    } else {
      const last = al_vec_ref(insts, al_wrap((n - 1n)));
      const ld = xaAirInstDsts(last);
      const la = xaAirInstArgs(last);
      const tas = xaAirTermArgs(tm);
      const okUlt = (
        al_equal(al_str(xaAirInstOp(last)), "l.ult") &&
        (
          pairp(ld) &&
          (
            al_bool((tail(ld) === null)) &&
            (
              al_bool((xaListLen(la) === 2n)) &&
              (
                al_eq(xaAirVOpTag(nth(1n, la)), sym("var")) &&
                (
                  al_bool((xaListLen(tas) === 3n)) &&
                  (
                    al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
                    (
                      al_equal(xaAirVOpArg1(nth(0n, tas)), xaAirVDstName(head(ld))) &&
                      (
                        al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
                        (
                          al_bool((xaAirVOpArg2(nth(1n, tas)) === null)) &&
                          al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref"))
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
      const b2id = (al_truthy(okUlt) ? (blkidx.get(xaAirVOpArg1(nth(1n, tas))) ?? null) : null);
      const b2Ok = (
        al_bool((!(b2id === null))) &&
        (
          al_bool((!(b2id === b))) &&
          (
            al_equal((predCnt.get(b2id) ?? null), 1n) &&
            (al_bool((!edits.has(b2id))) && (al_bool((!skipM.has(b2id))) && al_bool((!preM.has(b2id)))))
          )
        )
      );
      const ln = (al_truthy(okUlt) ? xaAirVOpArg1(nth(1n, la)) : null);
      const c1nm = (al_truthy(okUlt) ? xaAirVDstName(head(ld)) : null);
      if ((al_truthy(b2Ok) &&
        al_eq(xaAirVOpTag(nth(0n, la)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0n, la)))) &&
        (xaAirVOpArg1(nth(0n, la)) >= 0n) &&
        (xaAirVOpArg2(nth(2n, tas)) === null) &&
        al_truthy((() => {
          const mc = xaAirR1MatchC2(al_vec_ref(blocks, b2id), xaAirVOpArg1(nth(0n, la)), ln, xaAirVOpArg1(nth(2n, tas)));
          return (
            (!(mc === null))
              ? (
                (!(al_truthy(xaAirSbbBrefUsesAnyP(
                  xaAirVOpArg2(nth(2n, mc)),
                  mapPut(mapPut(new Map(), c1nm, true), nth(1n, mc), true)
                ))))
                  ? xaAirSbbNoEscapeP(
                    blocks,
                    0n,
                    nb,
                    mapPut(mapPut(new Map(), b, true), b2id, true),
                    mapPut(mapPut(new Map(), c1nm, true), nth(1n, mc), true)
                  )
                  : null
              )
              : null
          );
        })()))) {
        const mc = xaAirR1MatchC2(al_vec_ref(blocks, b2id), xaAirVOpArg1(nth(0n, la)), ln, xaAirVOpArg1(nth(2n, tas)));
        const nlast = xaAirMkInst(
          ld,
          "l.ult",
          [[sym("imm-i"), nth(0n, mc)], nth(1n, la)],
          xaAirInstFacts(last),
          xaAirInstSrc(last),
          xaAirInstAttrs(last)
        );
        const ninsts = xaAirListToVec(reverse(cons(nlast, xaAirOptGvnPrefix(insts, 0n, al_wrap((n - 1n)), null))));
        const ntm = xaAirMkTerm("br", [nth(0n, tas), nth(2n, mc), nth(2n, tas)], xaAirTermSrc(tm), xaAirTermAttrs(tm));
        const nblk = xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), ninsts, ntm, xaAirBlkAttrs(blk));
        return xaAirR1BceScan(blocks, al_wrap((b + 1n)), nb, blkidx, idom, predCnt, lenM, defM, vt, taken, limM, insM, preM, mapPut(skipM, b2id, true), mapPut(edits, b, nblk), extra, true);
      } else if ((al_truthy(b2Ok) &&
        al_eq(xaAirVOpTag(nth(0n, la)), sym("var")) &&
        lenM.has(ln) &&
        (!(al_truthy(xaAirSbbBrefUsesAnyP(xaAirVOpArg2(nth(2n, tas)), mapPut(new Map(), c1nm, true))))) &&
        al_truthy((() => {
          const x = xaAirVOpArg1(nth(0n, la));
          const ak = xaAirR1AddkOf(x, defM);
          const mb = xaAirR1MatchBw2(al_vec_ref(blocks, b2id), x, ln, head(ak), tail(ak));
          if ((mb === null)) {
            return null;
          } else {
            const b3id = (blkidx.get(nth(3n, mb)) ?? null);
            const v2nm = nth(1n, mb);
            const c2nm = nth(2n, mb);
            const f2r = nth(4n, mb);
            const f2Clean = al_bool((!(al_truthy(xaAirSbbBrefUsesAnyP(
              xaAirVOpArg2(f2r),
              mapPut(mapPut(mapPut(new Map(), v2nm, true), c2nm, true), c1nm, true)
            )))));
            const v2Dead = xaAirSbbNoEscapeP(blocks, 0n, nb, mapPut(new Map(), b2id, true), mapPut(new Map(), v2nm, true));
            const b3Ok = (
              (!(b3id === null))
                ? (
                  (!(b3id === b))
                    ? (
                      (!(b3id === b2id))
                        ? (
                          al_equal((predCnt.get(b3id) ?? null), 1n)
                            ? (
                              (xaAirBlkParams(al_vec_ref(blocks, b3id)) === null)
                                ? (
                                  (!preM.has(b3id))
                                    ? (
                                      (!skipM.has(b3id))
                                        ? (
                                          (!(al_truthy(xaAirR1BlkPinnedUsesP(blocks, b3id, v2nm))))
                                            ? xaAirSbbNoEscapeP(
                                              blocks,
                                              0n,
                                              nb,
                                              mapPut(xaAirR1DomSet(blocks, 0n, nb, b3id, idom, new Map()), b2id, true),
                                              mapPut(new Map(), v2nm, true)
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
            return (
              al_truthy(f2Clean)
                ? (
                  al_truthy((al_truthy(v2Dead) ? v2Dead : b3Ok))
                    ? xaAirSbbNoEscapeP(
                      blocks,
                      0n,
                      nb,
                      mapPut(mapPut(new Map(), b, true), b2id, true),
                      mapPut(mapPut(new Map(), c1nm, true), c2nm, true)
                    )
                    : null
                )
                : null
            );
          }
        })()))) {
        const x = xaAirVOpArg1(nth(0n, la));
        const ak = xaAirR1AddkOf(x, defM);
        const mb = xaAirR1MatchBw2(al_vec_ref(blocks, b2id), x, ln, head(ak), tail(ak));
        const k = nth(0n, mb);
        const v2nm = nth(1n, mb);
        const b3nm = nth(3n, mb);
        const b3id = (blkidx.get(b3nm) ?? null);
        const f2ref = nth(4n, mb);
        const i0 = nth(5n, mb);
        const v2Dead = xaAirSbbNoEscapeP(blocks, 0n, nb, mapPut(new Map(), b2id, true), mapPut(new Map(), v2nm, true));
        const lkey = (ln + ":" + numberToString(k));
        const hit = (limM.get(lkey) ?? null);
        const lmNm = ((!(hit === null)) ? hit : xaAirOptLoopFreshBlk(("_r1l_" + ln + "_"), "", k, vt, taken));
        const geNm = (
          (!(hit === null))
            ? null
            : xaAirOptLoopFreshBlk(("_r1g_" + ln + "_"), "", k, vt, mapPut(taken, lmNm, true))
        );
        const dmNm = (
          (!(hit === null))
            ? null
            : xaAirOptLoopFreshBlk(("_r1d_" + ln + "_"), "", k, vt, mapPut(mapPut(taken, lmNm, true), geNm, true))
        );
        const tk0 = ((!(hit === null)) ? taken : mapPut(mapPut(mapPut(taken, lmNm, true), geNm, true), dmNm, true));
        const cfNm = xaAirOptLoopFreshBlk(("_r1f_" + numberToString(b) + "_"), "", k, vt, tk0);
        const csNm = xaAirOptLoopFreshBlk(("_r1s_" + numberToString(b) + "_"), "", k, vt, mapPut(tk0, cfNm, true));
        const bsNm = xaAirOptLoopFreshBlk(
          ("r1bw_sl_" + numberToString(b) + "_"),
          "",
          k,
          blkidx,
          mapPut(mapPut(tk0, cfNm, true), csNm, true)
        );
        const tk1 = mapPut(mapPut(mapPut(tk0, cfNm, true), csNm, true), bsNm, true);
        const ex = (
          (!(hit === null))
            ? null
            : [
              xaAirMkInst([[geNm, "b1"]], "l.uge", [[sym("var"), ln], [sym("imm-i"), k]], null, null, null),
              xaAirMkInst([[dmNm, "i64"]], "l.sub", [[sym("var"), ln], [sym("imm-i"), k]], null, null, null),
              xaAirMkInst(
                [[lmNm, "i64"]],
                "l.select",
                [[sym("var"), geNm], [sym("var"), dmNm], [sym("imm-i"), 0n]],
                null,
                null,
                null
              )
            ]
        );
        const db = (lenM.get(ln) ?? null);
        const insM1 = ((ex === null) ? insM : mapPut(insM, db, cons(cons(ln, ex), (insM.get(db) ?? null))));
        const nlast = xaAirMkInst(
          [[cfNm, "b1"]],
          "l.ult",
          [[sym("var"), x], [sym("var"), lmNm]],
          xaAirInstFacts(last),
          xaAirInstSrc(last),
          xaAirInstAttrs(last)
        );
        const ninsts = xaAirListToVec(reverse(cons(nlast, xaAirOptGvnPrefix(insts, 0n, al_wrap((n - 1n)), null))));
        const ntm = xaAirMkTerm(
          "br",
          [[sym("var"), cfNm], [sym("blk-ref"), b3nm, null], [sym("blk-ref"), bsNm, null]],
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        );
        const nblk = xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), ninsts, ntm, xaAirBlkAttrs(blk));
        const sins = xaAirMkInst([[csNm, "b1"]], "l.ult", [[sym("var"), x], [sym("var"), ln]], null, null, null);
        const stm = xaAirMkTerm("br", [[sym("var"), csNm], f2ref, nth(2n, tas)], xaAirTermSrc(tm), xaAirTermAttrs(tm));
        const sblk = xaAirMkBlk(-1n, bsNm, null, xaAirListToVec([sins]), stm, ["cold"]);
        const preM1 = (al_truthy(v2Dead) ? preM : mapPut(preM, b3id, [i0]));
        return xaAirR1BceScan(blocks, al_wrap((b + 1n)), nb, blkidx, idom, predCnt, lenM, defM, vt, tk1, ((hit === null) ? mapPut(limM, lkey, lmNm) : limM), insM1, preM1, mapPut(skipM, b2id, true), mapPut(edits, b, nblk), cons(sblk, extra), true);
      } else {
        return xaAirR1BceScan(blocks, al_wrap((b + 1n)), nb, blkidx, idom, predCnt, lenM, defM, vt, taken, limM, insM, preM, skipM, edits, extra, chg);
      }
    }
  }
}

// local
function xaAirR1BceMerge(blocks: readonly unknown[], b: bigint, nb: bigint, edits: unknown, insM: unknown, preM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const b0 = (edits.has(b) ? (edits.get(b) ?? null) : al_vec_ref(blocks, b));
    const ps = (insM.get(b) ?? null);
    const pr = (preM.get(b) ?? null);
    const i0 = ((ps === null) ? xaAirBlkInsts(b0) : xaAirBpApplyIns(xaAirBlkInsts(b0), ps));
    const i1 = ((pr === null) ? i0 : xaAirR1PrependVec(pr, i0, 0n, al_len(i0), reverse(pr)));
    const b1 = (
      ((ps === null) && (pr === null))
        ? b0
        : xaAirMkBlk(
          xaAirBlkId(b0),
          xaAirBlkName(b0),
          xaAirBlkParams(b0),
          i1,
          xaAirBlkTerm(b0),
          xaAirBlkAttrs(b0)
        )
    );
    return xaAirR1BceMerge(blocks, al_wrap((b + 1n)), nb, edits, insM, preM, cons(b1, acc));
  }
}

/** Public entry R1-C: Consecutive const-ult + different-fallback `(x <u len) && (x+d <u len)` BCE window merge. */
export function xaAirOptR1BceWinFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    if ((nb < 3n)) {
      return fn;
    } else {
      const blkidx = xaAirFnBlkidx(fn);
      const vt = xaAirFnValtbl(fn);
      const idom = nth(2n, xaAirOptBlksPri(blocks, blkidx));
      const lenM = xaAirBpObjlenDefBlk(blocks, 0n, nb, vt, new Map());
      const sc = xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map());
      const predCnt = xaAirOptLDpPredCounts(blocks, 0n, nb, blkidx, new Map());
      const r = xaAirR1BceScan(blocks, 0n, nb, blkidx, idom, predCnt, lenM, nth(0n, sc), vt, new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), null, null);
      if ((!(al_truthy(nth(4n, r))))) {
        return fn;
      } else {
        const mblks = xaAirR1BceMerge(blocks, 0n, nb, nth(0n, r), nth(1n, r), nth(2n, r), null);
        const ex = reverse(nth(3n, r));
        const fblks = ((ex === null) ? mblks : xaAirOptLAppendBlks(mblks, 0n, nb, ex, null));
        return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, fblks));
      }
    }
  }
}

/** Verify a single-function AIR text passes `xa-air-verify-mod` both before and after the selected pass (`'cs` or `'u2`). */
// local
function xaAirR1StPassOkP(src: unknown, modName: unknown, kind: unknown): unknown {
  const p = xaAirParseStr(src);
  const m0 = (al_truthy(xaAirErrP(p)) ? null : tail(p));
  const v0 = ((m0 === null) ? null : xaAirVerifyMod(m0));
  const f0 = ((m0 === null) ? null : head(xaAirModFuncs(m0)));
  const f1 = ((f0 === null) ? null : (al_eq(kind, sym("cs")) ? xaAirOptLColdSinkFn(f0) : head(xaAirOptUiv2FnEx(f0))));
  const v1 = ((f1 === null) ? null : xaAirVerifyMod(xaAirMkMod(modName, null, [f1], null)));
  return (
    al_bool((!(v0 === null))) &&
    (
      al_bool((!(head(v0) === null))) &&
      (al_bool((!(v1 === null))) && al_bool((!(head(v1) === null))))
    )
  );
}

/** Check `xa-air-opt-l-cold-sink-fn` preserves leading `h.refine` prefixes and skips defs consumed by pinned ops. */
export function xaAirR1StCsPinOkP(): unknown {
  const s1 = ("(air-module r2_cs_pin1\n" + "  (func f_cs1 ((v val) (n i64) (c0 b1)) -> (i64)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val) (n i64) (c0 b1)) (jump (hdr (i 0))))\n" + "    (block hdr ((i i64)) (attrs loop-header)\n" + "      (= (k i64) (l.add i (i 12345))) (= (cc b1) (l.lt i n)) (br cc body ex_chk))\n" + "    (block body () (= (i1 i64) (l.add i (i 1))) (jump (hdr i1)))\n" + "    (block ex_chk () (br c0 ex_ref ex_alt))\n" + "    (block ex_ref () (= (vr val) (h.refine v (fact (kind vec))))\n" + "      (= (ln i64) (l.load (type i64) vr (i 3))) (= (r i64) (l.add k ln)) (ret r))\n" + "    (block ex_alt () (ret (i 0)))))\n");
  const s2 = ("(air-module r2_cs_pin2\n" + "  (func f_cs2 ((n i64) (c0 b1)) -> (i64)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((n i64) (c0 b1)) (jump (hdr (i 0))))\n" + "    (block hdr ((i i64)) (attrs loop-header)\n" + "      (= (k i64) (l.shl i (i 3))) (= (kv val) (l.fix.word k) (attr tag0 t))\n" + "      (= (cc b1) (l.lt i n)) (br cc body ex_chk))\n" + "    (block body () (= (i1 i64) (l.add i (i 1))) (jump (hdr i1)))\n" + "    (block ex_chk () (br c0 ex_ref ex_alt))\n" + "    (block ex_ref () (= (kr val) (h.refine kv (fact fix)))\n" + "      (= (kb i64) (l.val.bits kr)) (ret kb))\n" + "    (block ex_alt () (ret (i 0)))))\n");
  return (
    al_truthy(xaAirR1StPassOkP(s1, "r2_cs_pin1", sym("cs")))
      ? xaAirR1StPassOkP(s2, "r2_cs_pin2", sym("cs"))
      : null
  );
}

/** Check `xa-air-opt-uiv2-fn-ex` preserves leading `h.refine` on exits/headers and rejects pinned uses of unboxed params. */
export function xaAirR1StUiv2PinOkP(): unknown {
  const s1 = ("(air-module r2_u2_pin1\n" + "  (func f_u21 ((v val) (n val (fix)) (c0 b1)) -> (val)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val) (n val (fix)) (c0 b1)) (= (z val) (h.const (i 0)) (facts fix)) (jump (hdr z)))\n" + "    (block hdr ((bi val (fix))) (attrs loop-header)\n" + "      (= (ib i64) (l.val.bits bi)) (= (nb i64) (l.val.bits n)) (= (cc b1) (l.lt ib nb)) (br cc body ex_chk))\n" + "    (block body () (= (i8 i64) (l.add ib (i 8))) (= (ni val) (l.fix.word i8) (attr tag0 t)) (jump (hdr ni)))\n" + "    (block ex_chk () (br c0 ex_ref ex_alt))\n" + "    (block ex_ref () (= (vr val) (h.refine v (fact (kind vec)))) (= (ln i64) (l.load (type i64) vr (i 3))) (ret bi))\n" + "    (block ex_alt () (ret n))))\n");
  const s2 = ("(air-module r2_u2_pin2\n" + "  (func f_u22 ((v val) (n val (fix))) -> (val)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val) (n val (fix))) (= (z val) (h.const (i 0)) (facts fix)) (jump (hdr z)))\n" + "    (block hdr ((bi val (fix))) (attrs loop-header)\n" + "      (= (vr val) (h.refine v (fact (kind vec))))\n" + "      (= (ib i64) (l.val.bits bi)) (= (nb i64) (l.val.bits n)) (= (cc b1) (l.lt ib nb)) (br cc body done))\n" + "    (block body () (= (i8 i64) (l.add ib (i 8))) (= (ni val) (l.fix.word i8) (attr tag0 t)) (jump (hdr ni)))\n" + "    (block done () (ret n))))\n");
  const s3 = ("(air-module r2_u2_pin3\n" + "  (func f_u23 ((n val (fix)) (c0 b1)) -> (val)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((n val (fix)) (c0 b1)) (= (z val) (h.const (i 0)) (facts fix)) (jump (hdr z)))\n" + "    (block hdr ((bi val (fix))) (attrs loop-header)\n" + "      (= (ib i64) (l.val.bits bi)) (= (nb i64) (l.val.bits n)) (= (cc b1) (l.lt ib nb)) (br cc body ex_chk))\n" + "    (block body () (= (i8 i64) (l.add ib (i 8))) (= (ni val) (l.fix.word i8) (attr tag0 t)) (jump (hdr ni)))\n" + "    (block ex_chk () (br c0 ex_ref ex_alt))\n" + "    (block ex_ref () (= (br1 val) (h.refine bi (fact fix))) (ret br1))\n" + "    (block ex_alt () (ret n))))\n");
  return (
    al_truthy(xaAirR1StPassOkP(s1, "r2_u2_pin1", sym("u2")))
      ? (
        al_truthy(xaAirR1StPassOkP(s2, "r2_u2_pin2", sym("u2")))
          ? xaAirR1StPassOkP(s3, "r2_u2_pin3", sym("u2"))
          : null
      )
      : null
  );
}

/** Check `xa-air-pwf-chain-inst-p` rejects pinned `h.refine` ops from straight-line PWF store-chain cloning. */
export function xaAirR1StPwfPinOkP(): unknown {
  const refIns = xaAirMkInst(
    [["r", "val"]],
    "h.refine",
    [[sym("var"), "v"], [sym("imm-fact"), "fix"]],
    null,
    null,
    null
  );
  return al_bool((!al_truthy(xaAirPwfChainInstP(refIns))));
}

