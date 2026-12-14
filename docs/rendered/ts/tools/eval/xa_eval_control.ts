// [Alien pure view (ts) | 113 fns, 0 structs | 30 effectful]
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
function al_vec_get_or(v: any, i: any, d: any): any { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
}
function al_list_head_or(xs: any, d: any): any { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Skip the actor-state lookup below both non-tail stack limits. */
export function xaeDepthLimitP(d: bigint, genv: readonly unknown[]): boolean {
  return ((d >= 2500n) ? ((d >= 12000n) ? true : al_at(genv, 4n)) : null);
}

/** Syncs unboxed depth `d` into genv slot 8 only when crossing from the fast `-d` evaluator into a cold helper. */
export function xaeSyncDepth(genv: readonly unknown[], d: bigint): readonly unknown[] {
  if ((d === xaeGenvDepth(genv))) {
    return genv;
  } else {
    return xaeGenvWithDepth(genv, d);
  }
}

/** Restores original genv slot 8 after a cold helper returns `(values v ng)` from a depth-synced call. */
export function xaeUnsyncDepth(genv: readonly unknown[], gSync: readonly unknown[], ng: readonly unknown[]): readonly unknown[] {
  if (al_eq(ng, gSync)) {
    return genv;
  } else {
    const d0 = xaeGenvDepth(genv);
    if ((d0 === xaeGenvDepth(ng))) {
      return ng;
    } else {
      return xaeGenvWithDepth(ng, d0);
    }
  }
}

/** Fast non-tail evaluation threading unboxed depth `d` without allocating a genv copy per subexpression. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalNtRawD(expr: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if (pairp(expr)) {
    if (al_truthy(xaeDepthLimitM(d, genv))) {
      return xaeRaise("Maximum recursion depth exceeded");
    } else {
      return xaeEvalRawD(expr, lenv, genv, al_wrap((d + 1n)));
    }
  } else {
    return xaeEvalRawD(expr, lenv, genv, d);
  }
}

/**
 * Non-tail evaluation: bounds native recursion depth (clean LispError instead of
 * SIGSEGV) and isolates pending typed-return checks of the enclosing tail chain.
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalNtRaw(expr: unknown, lenv: unknown, genv: unknown): unknown {
  return xaeEvalNtRawD(expr, lenv, genv, xaeGenvDepth(genv));
}

/** Fast single-value non-tail evaluation threading unboxed depth `d`, with inline 2-frame lexical hit fast path. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalNtD(expr: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if (symbolp(expr)) {
    if ((pairp(lenv) && al_eq(head(head(lenv)), expr))) {
      return [tail(head(lenv)), genv];
    } else if ((pairp(lenv) && pairp(tail(lenv)) && al_eq(head(head(tail(lenv))), expr))) {
      return [tail(head(tail(lenv))), genv];
    } else {
      const v = xaeEnvLookup(expr, lenv, genv);
      return [(al_truthy(functionp(v)) ? xaeChkNotTraitValue(expr, v) : v), genv];
    }
  } else if (pairp(expr)) {
    if (al_truthy(xaeDepthLimitM(d, genv))) {
      return xaeRaise("Maximum recursion depth exceeded");
    } else {
      const [v, ng] = xaeEvalRawD(expr, lenv, genv, al_wrap((d + 1n)));
      return [xaeSingleM(v), ng];
    }
  } else {
    return [expr, genv];
  }
}

/** Evaluates atoms directly and truncates any multi-value expression result to its first value. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalNt(expr: unknown, lenv: unknown, genv: unknown): unknown {
  return xaeEvalNtD(expr, lenv, genv, xaeGenvDepth(genv));
}

/** Non-tail closure application from a builtin (pmap, xa-try, ...). */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeApplyNt(fn: unknown, args: unknown, genv: unknown): unknown {
  const d = xaeGenvDepth(genv);
  if (al_truthy(xaeDepthLimitP(d, genv))) {
    return xaeRaise("Maximum recursion depth exceeded");
  } else {
    const [v, ng] = xaeApplyTailD(fn, args, genv, al_wrap((d + 1n)));
    return [xaeSingle(v), ng];
  }
}

/**
 * Task boundary (pmap, pmap-vec, pfold, force, par-let): like the compiled runtime's task barrier a (return-val ...) inside a task body
 * cannot unwind into the caller's catch-return; it raises "return-val outside catch-return" (a plain error) instead. This is a flag in
 * the evaluator state (not a native catch-return record, so deep pmap recursion does not use up the catch-return table): set while a
 * task body runs, cleared inside a catch-return of that body, checked by return-val. Like a compiled task, the body also starts with
 * a fresh with-arena budget (the 64-level limit is per task, not inherited from the caller's open scopes).
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeApplyTask(fn: unknown, args: unknown, genv: unknown): unknown {
  const b0 = xaeGenvBarrier(genv);
  const a0 = xaeGenvArenaDepth(genv);
  const c0 = xaeGenvCaps(genv);
  const [v, ng] = xaeApplyTail(fn, args, xaeGenvWithCaps(xaeGenvWithArenaDepth(xaeGenvWithBarrier(genv, true), 0n), 0n));
  return [v, xaeGenvWithCaps(xaeGenvWithArenaDepth(xaeGenvWithBarrier(ng, b0), a0), c0)];
}

/** Applies a parallel-task body in non-tail position under both the recursion-depth cap and task barrier. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeApplyTaskNt(fn: unknown, args: unknown, genv: unknown): unknown {
  const d = xaeGenvDepth(genv);
  if (al_truthy(xaeDepthLimitP(d, genv))) {
    return xaeRaise("Maximum recursion depth exceeded");
  } else {
    const [v, ng] = xaeApplyTask(fn, args, xaeGenvWithDepth(genv, al_wrap((d + 1n))));
    return [xaeSingle(v), xaeGenvWithDepth(ng, d)];
  }
}

/** Evaluates an implicit progn body sequentially with explicit unboxed depth `d`, preserving tail position on the last form. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalSeqD(forms: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((forms === null)) {
    return [null, genv];
  } else if ((tail(forms) === null)) {
    return xaeEvalRawD(head(forms), lenv, genv, d);
  } else {
    const [_v, ng] = xaeEvalNtRawD(head(forms), lenv, genv, d);
    return xaeEvalSeqD(tail(forms), lenv, ng, d);
  }
}

/** Evaluates call arguments left-to-right in single-value non-tail context with unboxed depth `d`. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalArgsLoopD(exprs: unknown, lenv: unknown, genv: unknown, d: bigint, acc: unknown): unknown {
  if ((exprs === null)) {
    return [reverse(acc), genv];
  } else if (pairp(exprs)) {
    const [v, ng] = xaeEvalNtD(head(exprs), lenv, genv, d);
    return xaeEvalArgsLoopD(tail(exprs), lenv, ng, d, cons(v, acc));
  } else {
    return xaeRaise("Malformed argument list");
  }
}

/** Builds short (0..3) call argument lists directly with unboxed depth `d`, preserving left-to-right effects and errors. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalArgsD(exprs: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((exprs === null)) {
    return [null, genv];
  } else if (pairp(exprs)) {
    const [a, ng1] = xaeEvalNtD(head(exprs), lenv, genv, d);
    const r1 = tail(exprs);
    if ((r1 === null)) {
      return [[a], ng1];
    } else if (pairp(r1)) {
      const [b, ng2] = xaeEvalNtD(head(r1), lenv, ng1, d);
      const r2 = tail(r1);
      if ((r2 === null)) {
        return [[a, b], ng2];
      } else if (pairp(r2)) {
        const [c, ng3] = xaeEvalNtD(head(r2), lenv, ng2, d);
        const r3 = tail(r2);
        if ((r3 === null)) {
          return [[a, b, c], ng3];
        } else {
          return xaeEvalArgsLoopD(r3, lenv, ng3, d, [c, b, a]);
        }
      } else {
        return xaeRaise("Malformed argument list");
      }
    } else {
      return xaeRaise("Malformed argument list");
    }
  } else {
    return xaeRaise("Malformed argument list");
  }
}

/** Parses a let/let* binding LHS (bare symbol or typed pair), validating any ! uniqueness annotation. */
export function xaeExtractBindLhs(lhs: unknown): unknown {
  if (symbolp(lhs)) {
    return lhs;
  } else if ((pairp(lhs) && symbolp(head(lhs)) && pairp(tail(lhs)) && (tail(tail(lhs)) === null))) {
    const _chk = xaeValidateTypeExprBangs(head(tail(lhs)));
    return head(lhs);
  } else {
    return null;
  }
}

/**
 * Bind parallel let initializers against the original lexical scope, while building
 * the body scope directly in reverse binding order. Duplicate names are case-insensitive.
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalLetBndsD(bnds: unknown, lenv: unknown, genv: unknown, d: bigint, bodyEnv: XaeLenv, seen: unknown, who: unknown): unknown {
  if ((bnds === null)) {
    return [bodyEnv, genv];
  } else if (pairp(bnds)) {
    const b = head(bnds);
    const rest = tail(bnds);
    if (((seen === null) &&
      (rest === null) &&
      pairp(b) &&
      symbolp(head(b)) &&
      (!(head(b) === null)) &&
      pairp(tail(b)) &&
      (tail(tail(b)) === null))) {
      const vsym = head(b);
      const [v, ng0] = xaeEvalNtD(head(tail(b)), lenv, genv, d);
      return [cons(cons(vsym, v), bodyEnv), xaeGenvMarkHotIf(vsym, ng0)];
    } else {
      const lhs = (pairp(b) ? head(b) : null);
      const vsym = (
        (pairp(b) && pairp(tail(b)) && (tail(tail(b)) === null))
          ? (symbolp(lhs) ? lhs : xaeT21aExtractBindLhs(lhs, xaeGenvStructs(genv)))
          : null
      );
      if ((!(vsym === null))) {
        const key = stringDowncase(al_str(vsym));
        if ((al_truthy(seen) && seen.has(key))) {
          return xaeRaise(("Duplicate binding " + al_str(vsym) + " in " + who));
        } else {
          const [v, ng0] = xaeEvalNtD(head(tail(b)), lenv, genv, d);
          const ng1 = xaeGenvMarkHotIf(vsym, ng0);
          const nextEnv = cons(cons(vsym, v), bodyEnv);
          if (symbolp(lhs)) {
            if ((rest === null)) {
              return [nextEnv, ng1];
            } else {
              return xaeEvalLetBndsD(rest, lenv, ng1, d, nextEnv, mapPut((al_truthy(seen) ? seen : new Map()), key, true), who);
            }
          } else {
            const [_ok, ng] = xaeT12CheckTypedBinder(lhs, cons(cons(vsym, v), lenv), ng1, who);
            if ((rest === null)) {
              return [nextEnv, ng];
            } else {
              return xaeEvalLetBndsD(rest, lenv, ng, d, nextEnv, mapPut((al_truthy(seen) ? seen : new Map()), key, true), who);
            }
          }
        }
      } else {
        return xaeRaise(("Invalid " + who + " binding: " + xaeFormatSexp(b)));
      }
    }
  } else {
    return xaeRaise(("Malformed " + who + " bindings list"));
  }
}

/** Evaluates sequential let* bindings left-to-right, fast-pathing plain untyped symbol binders. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalLetstarBndsD(bnds: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((bnds === null)) {
    return [lenv, genv];
  } else if (pairp(bnds)) {
    const b = head(bnds);
    if ((pairp(b) && pairp(tail(b)) && (tail(tail(b)) === null))) {
      const lhs = head(b);
      const vsym = (symbolp(lhs) ? lhs : xaeT21aExtractBindLhs(lhs, xaeGenvStructs(genv)));
      if ((!(vsym === null))) {
        const [v, ng0] = xaeEvalNtD(head(tail(b)), lenv, genv, d);
        const nlenv = cons(cons(vsym, v), lenv);
        const ng1 = xaeGenvMarkHotIf(vsym, ng0);
        if (symbolp(lhs)) {
          return xaeEvalLetstarBndsD(tail(bnds), nlenv, ng1, d);
        } else {
          const [_ok, ng2] = xaeT12CheckTypedBinder(lhs, nlenv, ng1, "let*");
          return xaeEvalLetstarBndsD(tail(bnds), nlenv, ng2, d);
        }
      } else {
        return xaeRaise(("Invalid let* binding: " + xaeFormatSexp(b)));
      }
    } else {
      return xaeRaise(("Invalid let* binding: " + xaeFormatSexp(b)));
    }
  } else {
    return xaeRaise("Malformed let* bindings list");
  }
}

/** Binds mv-let/bind target variables to positional multi-values, padding missing values with nil. */
export function xaeBindMvVars(vars: XaeSymList, mvals: readonly unknown[], lenv: XaeLenv): XaeLenv {
  if ((vars === null)) {
    return lenv;
  } else {
    const v = al_list_head_or(mvals, null);
    const rm = (pairp(mvals) ? tail(mvals) : null);
    return xaeBindMvVars(tail(vars), rm, cons(cons(head(vars), v), lenv));
  }
}

/** Checks whether a case key equals any datum in a clause's datum list. */
export function xaeCaseMatchList(key: unknown, datums: unknown): unknown {
  if ((datums === null)) {
    return null;
  } else if (pairp(datums)) {
    if (al_truthy(xaeEqual(key, head(datums)))) {
      return true;
    } else {
      return xaeCaseMatchList(key, tail(datums));
    }
  } else {
    return xaeRaise("Malformed case datum list");
  }
}

/** Validates that a case clause datum list is a proper list before matching. */
export function xaeCaseCheckDatums(ds: unknown): unknown {
  if (al_truthy(xaeCaseProperP(ds))) {
    return ds;
  } else {
    return xaeRaise("Malformed case datum list");
  }
}

/** Proper-list predicate specialized for validating case clause datum lists. */
export function xaeCaseProperP(ds: unknown): unknown {
  if ((ds === null)) {
    return true;
  } else if (pairp(ds)) {
    return xaeCaseProperP(tail(ds));
  } else {
    return null;
  }
}

/** Detects disallowed f64 literals in a case clause head or datum list for AOT compiler parity. */
export function xaeCaseFloatKeyP(chd: unknown): unknown {
  if (f64p(chd)) {
    return true;
  } else if (pairp(chd)) {
    if (f64p(head(chd))) {
      return true;
    } else {
      return xaeCaseFloatKeyP(tail(chd));
    }
  } else {
    return null;
  }
}

/** Recognizes unshadowed t, else, or otherwise cond tests so shadowed variables still evaluate normally. */
export function xaeCondDefaultP(tst: unknown, lenv: unknown, genv: unknown): unknown {
  if (al_eq(tst, true)) {
    return al_bool((xaeLenvFind(true, lenv) === null));
  } else if ((al_eq(tst, sym("else")) || al_eq(tst, sym("otherwise")))) {
    return (al_bool((xaeLenvFind(tst, lenv) === null)) && al_bool((!xaeGenvBindings(genv).has(tst))));
  } else {
    return null;
  }
}

/**
 * Preserve the task barrier for par-let and use the same parallel lexical binding rules as let; each binding runs as a
 * task with a fresh with-arena budget.
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalParLetBndsD(bnds: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  const b0 = xaeGenvBarrier(genv);
  const a0 = xaeGenvArenaDepth(genv);
  const c0 = xaeGenvCaps(genv);
  const [bodyEnv, ng] = xaeEvalLetBndsD(bnds, lenv, xaeGenvWithCaps(xaeGenvWithArenaDepth(xaeGenvWithBarrier(genv, true), 0n), 0n), d, lenv, null, "par-let");
  return [bodyEnv, xaeGenvWithCaps(xaeGenvWithArenaDepth(xaeGenvWithBarrier(ng, b0), a0), c0)];
}

/** Evaluates a catch-return block, clearing the task barrier inside and restoring depth/type-check/barrier/arena state on exit. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalCatch(body: unknown, lenv: unknown, genv: unknown): unknown {
  const d0 = xaeGenvDepth(genv);
  const c0 = xaeGenvChk(genv);
  const b0 = xaeGenvBarrier(genv);
  const a0 = xaeGenvArenaDepth(genv);
  const caught = (() => {
    try {
      const [v, ng] = xaeEvalNtRaw(cons(sym("progn"), body), lenv, xaeGenvWithBarrier(genv, null));
      return [xaeOkSentinel, v, ng];
    } catch (_rv) {
      return _rv;
    }
  })();
  if ((vecp(caught) &&
    (al_len(caught) === 3n) &&
    (al_eq(al_at(caught, 0n), xaeOkSentinel) || al_eq(al_at(caught, 0n), xaeRetSentinel)))) {
    return [al_at(caught, 1n), xaeGenvWithArenaDepth(
      xaeGenvWithBarrier(xaeGenvWithChk(xaeGenvWithDepth(al_at(caught, 2n), d0), c0), b0),
      a0
    )];
  } else {
    throw caught;
  }
}

/** Evaluates a with-arena body non-tail with explicit depth `d`, enforcing the 64-level nesting limit and restoring depth on exit. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalWithArenaD(args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  const ad = xaeGenvArenaDepth(genv);
  if ((ad >= 64n)) {
    return xaeRaiseNonl("with-arena nesting depth exceeded");
  } else {
    const deeper = xaeGenvWithArenaDepth(genv, al_wrap((ad + 1n)));
    const [v, ng] = xaeEvalSeqD(args, lenv, deeper, d);
    return [v, (al_eq(ng, deeper) ? genv : xaeGenvWithArenaDepth(ng, ad))];
  }
}

/** Binds positional call arguments to parameter names while enforcing exact arity. */
export function xaeBindParamsLoop(params: XaeSymList, args: readonly unknown[], lenv: XaeLenv, fnName: unknown, nDone: bigint): XaeLenv {
  if ((params === null)) {
    if ((args === null)) {
      return lenv;
    } else {
      return xaeRaiseArity(fnName, nDone, al_wrap((nDone + xaeProperListLenLoop(args, 0n))));
    }
  } else if ((args === null)) {
    return xaeRaiseArity(fnName, al_wrap((nDone + xaeProperListLenLoop(params, 0n))), nDone);
  } else {
    return xaeBindParamsLoop(tail(params), tail(args), cons(cons(head(params), head(args)), lenv), fnName, al_wrap((nDone + 1n)));
  }
}

/**
 * Splits call arguments at fixed-param count k, packing any trailing arguments into one final list
 * and raising a minimum-arity error when fewer than k arguments are supplied.
 */
export function xaePackRestArgsLoop(args: readonly unknown[], k: bigint, i: bigint, acc: readonly unknown[], fnName: unknown): readonly unknown[] {
  if ((i >= k)) {
    return xaeRevAppend(acc, [args]);
  } else if ((args === null)) {
    return xaeRaiseArityMin(fnName, k, i);
  } else {
    return xaePackRestArgsLoop(tail(args), k, al_wrap((i + 1n)), cons(head(args), acc), fnName);
  }
}

/** Packs trailing arguments of a variadic &rest call into the final positional slot after k fixed args. */
export function xaePackRestArgs(args: readonly unknown[], k: bigint, fnName: unknown): readonly unknown[] {
  if ((k === 0n)) {
    return [args];
  } else {
    return xaePackRestArgsLoop(args, k, 0n, null, fnName);
  }
}

/**
 * Identifies apply targets exempt from the 1030-argument cap: the variadic builtins (+, *, list, vec,
 * append, string-append, cat) and any &rest callee, whose arguments collapse into the single packed rest
 * slot before the call, exactly as the compiled front end packs them.
 */
export function xaeLargeApplyBuiltinP(fn: unknown): boolean {
  if (((!al_truthy(functionp(fn))) || al_truthy(xaeFuturep(fn)))) {
    return null;
  } else {
    const desc = fn();
    if (al_eq(al_at(desc, 0n), sym("xae-builtin"))) {
      const bn = al_at(desc, 1n);
      return (
        al_eq(bn, sym("+")) ||
        (
          al_eq(bn, sym("*")) ||
          (
            al_eq(bn, sym("list")) ||
            (
              al_eq(bn, sym("vec")) ||
              (al_eq(bn, sym("append")) || (al_eq(bn, sym("string-append")) || al_eq(bn, sym("cat"))))
            )
          )
        )
      );
    } else if (al_eq(al_at(desc, 0n), sym("xae-clo"))) {
      return al_bool((al_vec_get_or(desc, 12n, -1n) >= 0n));
    } else {
      return null;
    }
  }
}

/** Extracts the display name of an apply target for argument-limit mismatch diagnostics. */
export function xaeCalleeApplyName(fn: XaeCallable): string {
  const desc = fn();
  if (al_eq(al_at(desc, 0n), sym("xae-clo"))) {
    return xaeArityDisplayName(al_at(desc, 5n));
  } else if (al_eq(al_at(desc, 0n), sym("xae-raw-ctor"))) {
    return xaeArityDisplayName(al_at(desc, 6n));
  } else {
    return "function";
  }
}

/** Raises the compiled-runtime-parity error when apply exceeds 1030 arguments on a non-exempt callable. */
export function xaeRaiseApplyLimit(fn: unknown): unknown {
  if (((!al_truthy(functionp(fn))) || al_truthy(xaeFuturep(fn)))) {
    return xaeRaise("Not callable");
  } else {
    return xaeRaise(("Arity mismatch: apply of " + xaeCalleeApplyName(fn) + " with more than 1030 arguments exceeds the apply argument limit of 1030 (only +, *, list, vec, append and string-append accept longer lists)"));
  }
}

/** Validates the final apply list argument is proper, checking the 1030-arg cap lazily only if length reaches 1031. */
export function xaeWalkApplyTail(cur: unknown, cnt: bigint, fn: unknown): unknown {
  if ((cur === null)) {
    return cnt;
  } else if (pairp(cur)) {
    const ncnt = al_wrap((cnt + 1n));
    if ((ncnt === 1031n)) {
      if (al_truthy(xaeLargeApplyBuiltinP(fn))) {
        return xaeWalkApplyTailUnbounded(tail(cur), ncnt);
      } else {
        return xaeRaiseApplyLimit(fn);
      }
    } else {
      return xaeWalkApplyTail(tail(cur), ncnt, fn);
    }
  } else {
    return xaeRaise(("apply expects a proper list as its last argument, got " + xaeTypeName(cur)));
  }
}

/** Validates properness of an apply tail list beyond 1030 args for exempt variadic builtins. */
export function xaeWalkApplyTailUnbounded(cur: unknown, cnt: bigint): unknown {
  if ((cur === null)) {
    return cnt;
  } else if (pairp(cur)) {
    return xaeWalkApplyTailUnbounded(tail(cur), al_wrap((cnt + 1n)));
  } else {
    return xaeRaise(("apply expects a proper list as its last argument, got " + xaeTypeName(cur)));
  }
}

/** Flattens apply's prefix arguments with its validated final list, fast-pathing 0 and 1 prefix args. */
export function xaeFlattenApplyArgs(fn: unknown, xs: unknown, acc: unknown, npfx: bigint): unknown {
  if ((tail(xs) === null)) {
    const lastL = head(xs);
    const _chk0 = (((npfx > 1030n) && (!al_truthy(xaeLargeApplyBuiltinP(fn)))) ? xaeRaiseApplyLimit(fn) : null);
    const _tot = ((npfx > 1030n) ? xaeWalkApplyTailUnbounded(lastL, npfx) : xaeWalkApplyTail(lastL, npfx, fn));
    if ((acc === null)) {
      return lastL;
    } else if ((tail(acc) === null)) {
      return cons(head(acc), lastL);
    } else {
      return xaeRevAppend(acc, lastL);
    }
  } else {
    return xaeFlattenApplyArgs(fn, tail(xs), cons(head(xs), acc), al_wrap((npfx + 1n)));
  }
}

/** Evaluates requires or ensures contract predicates under --check-contracts, raising on any falsy clause. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeCheckContractList(exprs: unknown, lenv: unknown, genv: unknown, kind: unknown, cname: unknown): unknown {
  if ((exprs === null)) {
    return [true, genv];
  } else {
    const e = head(exprs);
    const [v, ng] = xaeEvalNt(e, lenv, genv);
    if (al_truthy(v)) {
      return xaeCheckContractList(tail(exprs), lenv, ng, kind, cname);
    } else {
      return xaeRaise(("Contract violation (" + kind + ") in " + cname + ": " + xaeFormatSexp(e)));
    }
  }
}

/** Evaluates decreases termination measures under --check-contracts, requiring non-negative integer values. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeCheckDecreasesList(exprs: unknown, lenv: unknown, genv: unknown, cname: unknown): unknown {
  if ((exprs === null)) {
    return [true, genv];
  } else {
    const e = head(exprs);
    const [v, ng] = xaeEvalNt(e, lenv, genv);
    if ((numberp(v) && (v >= 0n))) {
      return xaeCheckDecreasesList(tail(exprs), lenv, ng, cname);
    } else {
      return xaeRaise(("Contract violation (decreases) in " + cname + ": " + xaeFormatSexp(e)));
    }
  }
}

/** Fast-path parameter binder for 0, 1, 2, and 3 positional args before falling back to xae-bind-params-loop. */
export function xaeBindParamsFast(params: XaeSymList, args: readonly unknown[], lenv: XaeLenv, fnName: unknown): XaeLenv {
  if ((params === null)) {
    if ((args === null)) {
      return lenv;
    } else {
      return xaeBindParamsLoop(params, args, lenv, fnName, 0n);
    }
  } else if ((args === null)) {
    return xaeBindParamsLoop(params, args, lenv, fnName, 0n);
  } else if ((tail(params) === null)) {
    if ((tail(args) === null)) {
      return cons(cons(head(params), head(args)), lenv);
    } else {
      return xaeBindParamsLoop(params, args, lenv, fnName, 0n);
    }
  } else if ((tail(args) === null)) {
    return xaeBindParamsLoop(params, args, lenv, fnName, 0n);
  } else if ((tail(tail(params)) === null)) {
    if ((tail(tail(args)) === null)) {
      return cons(cons(head(tail(params)), head(tail(args))), cons(cons(head(params), head(args)), lenv));
    } else {
      return xaeBindParamsLoop(params, args, lenv, fnName, 0n);
    }
  } else if ((tail(tail(args)) === null)) {
    return xaeBindParamsLoop(params, args, lenv, fnName, 0n);
  } else if ((tail(tail(tail(params))) === null)) {
    if ((tail(tail(tail(args))) === null)) {
      return cons(
        cons(head(tail(tail(params))), head(tail(tail(args)))),
        cons(cons(head(tail(params)), head(tail(args))), cons(cons(head(params), head(args)), lenv))
      );
    } else {
      return xaeBindParamsLoop(params, args, lenv, fnName, 0n);
    }
  } else {
    return xaeBindParamsLoop(params, args, lenv, fnName, 0n);
  }
}

/** Dispatches the hottest pure builtins directly without syncing depth into genv, falling back to xae-dispatch-builtin. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeDispatchBuiltinD(bname: string, argVals: unknown, genv: unknown, d: bigint): unknown {
  switch (bname) {
    case sym("="):
    {
      return [xaeBNumEq(argVals, genv), genv];
    }
    case sym("-"):
    {
      return [xaeBSub(argVals, genv), genv];
    }
    case sym("+"):
    {
      return [xaeBAdd(argVals, genv), genv];
    }
    case sym("*"):
    {
      return [xaeBMul(argVals, genv), genv];
    }
    case sym("cons"):
    {
      return [xaeBCons(argVals, genv), genv];
    }
    case sym("car"):
    {
      return [xaeBCar(argVals, genv), genv];
    }
    case sym("cdr"):
    {
      return [xaeBCdr(argVals, genv), genv];
    }
    case sym("list"):
    {
      return [xaeBList(argVals, genv), genv];
    }
    case sym("null"):
    {
      return [xaeBNull(argVals, genv), genv];
    }
    case sym("not"):
    {
      return [xaeBNot(argVals, genv), genv];
    }
    case sym("eq"):
    {
      return [xaeBEq(argVals, genv), genv];
    }
    case sym("<"):
    {
      return [xaeBLt(argVals, genv), genv];
    }
    case sym(">"):
    {
      return [xaeBGt(argVals, genv), genv];
    }
    case sym("<="):
    {
      return [xaeBLe(argVals, genv), genv];
    }
    case sym(">="):
    {
      return [xaeBGe(argVals, genv), genv];
    }
    case sym("fx+"):
    {
      return [xaeBFxAdd(argVals, genv), genv];
    }
    case sym("fx-"):
    {
      return [xaeBFxSub(argVals, genv), genv];
    }
    case sym("fx*"):
    {
      return [xaeBFxMul(argVals, genv), genv];
    }
    case sym("fx="):
    {
      return [xaeBFxEq(argVals, genv), genv];
    }
    case sym("fx<"):
    {
      return [xaeBFxLt(argVals, genv), genv];
    }
    case sym("fx>"):
    {
      return [xaeBFxGt(argVals, genv), genv];
    }
    case sym("fx<="):
    {
      return [xaeBFxLe(argVals, genv), genv];
    }
    case sym("fx>="):
    {
      return [xaeBFxGe(argVals, genv), genv];
    }
    case sym("pairp"):
    {
      return [xaeBPairp(argVals, genv), genv];
    }
    case sym("equal"):
    {
      return [xaeBEqual(argVals, genv), genv];
    }
    case sym("cadr"):
    {
      return [xaeBCadr(argVals, genv), genv];
    }
    case sym("cddr"):
    {
      return [xaeBCddr(argVals, genv), genv];
    }
    case sym("mod"):
    {
      return [xaeBMod(argVals, genv), genv];
    }
    case sym("get"):
    case sym("map-get"):
    {
      return [xaeBMapGet(argVals, genv), genv];
    }
    case sym("put"):
    {
      return [xaeBPut(argVals, genv), genv];
    }
    case sym("map-put"):
    {
      return [xaeBMapPut(argVals, genv), genv];
    }
    case sym("numberp"):
    case sym("integerp"):
    {
      return [xaeBNumberp(argVals, genv), genv];
    }
    case sym("symbolp"):
    {
      return [xaeBSymbolp(argVals, genv), genv];
    }
    default:
    {
      const gSync = xaeSyncDepth(genv, d);
      const [v, ng] = xaeDispatchBuiltin(bname, argVals, gSync);
      return [v, xaeUnsyncDepth(genv, gSync, ng)];
    }
  }
}

/**
 * Applies an interpreted closure under its narrowed capability context: when the closure's declared capabilities
 * narrow the running context, the call runs in the narrowed context and the caller's is restored on return (a
 * non-tail frame, at most one per distinct narrowing along a call chain since contexts only shrink); otherwise it
 * stays a tail call.
 */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeApplyCloCapsD(desc: unknown, argVals: unknown, genv: unknown, d: bigint): unknown {
  const dc = ((al_len(desc) > 13n) ? al_at(desc, 13n) : -1n);
  if ((al_truthy(fixnump(dc)) && (dc < 0n))) {
    return xaeApplyCloD(desc, argVals, genv, d);
  } else {
    const ctx = ((al_len(genv) > 18n) ? al_at(genv, 18n) : 767n);
    const nctx = xaeCapsNarrow(ctx, (al_truthy(fixnump(dc)) ? dc : xaeCapsResolve(dc, argVals, genv)));
    if ((nctx === ctx)) {
      return xaeApplyCloD(desc, argVals, genv, d);
    } else {
      const [res, ng] = xaeApplyCloD(desc, argVals, mapPut(genv, 18n, nctx), d);
      return [res, mapPut(ng, 18n, ctx)];
    }
  }
}

/** Tail-applies a decoded callable descriptor `desc` with explicit unboxed depth `d`. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeApplyDescD(desc: unknown, argVals: unknown, genv: unknown, d: bigint): unknown {
  const kind = al_at(desc, 0n);
  if (al_eq(kind, sym("xae-clo"))) {
    return xaeApplyCloCapsD(desc, argVals, genv, d);
  } else {
    return xaeApplyDescOtherD(kind, desc, argVals, genv, d);
  }
}

/** Applies an interpreted closure: fast-paths untyped and plain-typed same-env defs before general guards/contracts. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeApplyCloD(desc: unknown, argVals: unknown, genv: unknown, d: bigint): unknown {
  const params = al_at(desc, 1n);
  const body = al_at(desc, 2n);
  const clenv = al_at(desc, 3n);
  const cgenv = al_at(desc, 4n);
  const cname = al_at(desc, 5n);
  const flags = al_at(desc, 11n);
  const sameEnv = al_eq(al_at(cgenv, 7n), al_at(genv, 7n));
  if (((flags === 0n) && al_truthy(sameEnv))) {
    const callLenv = xaeBindParamsFast(params, argVals, clenv, cname);
    if ((pairp(body) && (tail(body) === null))) {
      return xaeEvalRawD(head(body), callLenv, genv, d);
    } else {
      return xaeEvalSeqD(body, callLenv, genv, d);
    }
  } else if ((al_truthy(sameEnv) && ((flags & -135n) === 0n))) {
    const callLenv = xaeBindParamsFast(params, argVals, clenv, cname);
    if ((!((flags & 2n) === 0n))) {
      xaeCheckPtypes(al_at(desc, 9n), argVals, al_at(genv, 5n), cname);
    }
    return xaeCallTypedBodyD(body, callLenv, genv, flags, al_at(desc, 10n), cname, d);
  } else {
    const reqs = al_at(desc, 6n);
    const ens = al_at(desc, 7n);
    const decs = al_at(desc, 8n);
    const ptypes = al_at(desc, 9n);
    const rawRt = al_at(desc, 10n);
    const useGenv0 = (
      al_truthy(sameEnv)
        ? genv
        : xaeGenvWithCaps(
          xaeGenvWithArenaDepth(
            xaeGenvWithNestTry(
              xaeGenvWithTryDepth(
                xaeGenvWithBarrier(xaeGenvWithDepth(cgenv, d), xaeGenvBarrier(genv)),
                xaeGenvTryDepth(genv)
              ),
              xaeGenvNestTry(genv)
            ),
            xaeGenvArenaDepth(genv)
          ),
          xaeGenvCaps(genv)
        )
    );
    const useGenv = (
      ((!((flags & 32n) === 0n)) && (al_at(useGenv0, 16n) === 0n))
        ? mapPut(useGenv0, 16n, 1n)
        : useGenv0
    );
    const chkCtr = xaeGenvCtr(useGenv);
    const hasRt = al_bool((!((flags & 4n) === 0n)));
    const hasLg = al_bool((!((flags & 64n) === 0n)));
    const effArgs = (((flags & 16n) === 0n) ? argVals : xaePackRestArgs(argVals, al_at(desc, 12n), cname));
    const callLenv = xaeBindParamsFast(params, effArgs, clenv, cname);
    const _ptchk = (
      (!((flags & 2n) === 0n))
        ? (
          ((flags & 8n) === 0n)
            ? (() => {
              xaeCheckPtypes(ptypes, effArgs, al_at(useGenv, 5n), cname);
              if (al_truthy(hasLg)) {
                return xaeT21CheckEntryGuards(ptypes, rawRt, effArgs, cname);
              } else {
                return true;
              }
            })()
            : xaeCheckLamPtypes(params, ptypes, effArgs, al_at(useGenv, 5n))
        )
        : null
    );
    const rt = (
      (al_truthy(hasRt) && al_truthy(hasLg) && ((flags & 8n) === 0n))
        ? xaeT21RtLenvar(rawRt, ptypes, effArgs)
        : rawRt
    );
    if ((((chkCtr === null) || ((flags & 1n) === 0n)) && al_truthy(sameEnv))) {
      if (al_truthy(hasRt)) {
        return xaeEvalSeqRtD(body, callLenv, useGenv, rt, cname, d);
      } else {
        return xaeEvalSeqD(body, callLenv, useGenv, d);
      }
    } else {
      const gSync = xaeSyncDepth(useGenv, d);
      const [_rq, ng1] = (
  ((reqs === null) || (chkCtr === null))
    ? [true, gSync]
    : xaeCheckContractList(reqs, callLenv, gSync, "requires", cname)
);
      const [_dc, ng2] = (
  ((decs === null) || (chkCtr === null))
    ? [true, ng1]
    : xaeCheckDecreasesList(decs, callLenv, ng1, cname)
);
      if (((ens === null) || (chkCtr === null))) {
        if (al_truthy(sameEnv)) {
          const ng2u = xaeUnsyncDepth(useGenv, gSync, ng2);
          if (al_truthy(hasRt)) {
            return xaeEvalSeqRtD(body, callLenv, ng2u, rt, cname, d);
          } else {
            return xaeEvalSeqD(body, callLenv, ng2u, d);
          }
        } else {
          const [res, _ng3] = (
  al_truthy(hasRt)
    ? xaeEvalSeqRtD(body, callLenv, ng2, rt, cname, d)
    : xaeEvalSeqD(body, callLenv, ng2, d)
);
          return [res, genv];
        }
      } else {
        const [res, ng3] = (
  al_truthy(hasRt)
    ? xaeEvalSeqRtD(body, callLenv, ng2, rt, cname, d)
    : xaeEvalSeqD(body, callLenv, ng2, d)
);
        const ensLenv = xaeT12BindEnsResults(res, callLenv);
        const [_en, ng4] = xaeCheckContractList(ens, ensLenv, ng3, "ensures", cname);
        return [res, (al_truthy(sameEnv) ? xaeUnsyncDepth(useGenv, gSync, ng4) : genv)];
      }
    }
  }
}

/** Tail-applies a builtin, raw constructor or trait dispatcher descriptor. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeApplyDescOtherD(kind: unknown, desc: unknown, argVals: unknown, genv: unknown, d: bigint): unknown {
  if (al_eq(kind, sym("xae-builtin"))) {
    const bname = al_at(desc, 1n);
    if (al_eq(bname, sym("funcall"))) {
      if ((argVals === null)) {
        return xaeRaiseArityMin("funcall", 1n, 0n);
      } else {
        return xaeApplyTailD(head(argVals), tail(argVals), genv, d);
      }
    } else if (al_eq(bname, sym("apply"))) {
      if (((argVals === null) || (tail(argVals) === null))) {
        return xaeRaiseArityMin("apply", 2n, xaeProperListLenLoop(argVals, 0n));
      } else {
        return xaeApplyTailD(head(argVals), xaeFlattenApplyArgs(head(argVals), tail(argVals), null, 0n), genv, d);
      }
    } else {
      return xaeDispatchBuiltinD(bname, argVals, genv, d);
    }
  } else if (al_eq(kind, sym("xae-raw-ctor"))) {
    const params = al_at(desc, 1n);
    const tag = al_at(desc, 2n);
    const rkind = al_at(desc, 3n);
    const ptypes = al_at(desc, 4n);
    const cgenv = al_at(desc, 5n);
    const cname = al_at(desc, 6n);
    const reqs = al_at(desc, 7n);
    const sameEnv = al_eq(xaeGenvId(cgenv), xaeGenvId(genv));
    const smap = xaeGenvStructs((al_truthy(sameEnv) ? genv : cgenv));
    const clenv = xaeBindParamsFast(params, argVals, null, cname);
    if ((!(ptypes === null))) {
      xaeCheckPtypes(ptypes, argVals, smap, cname);
    }
    const [_rq, ng] = (
  ((reqs === null) || (xaeGenvCtr(genv) === null))
    ? [true, genv]
    : xaeCheckContractList(reqs, clenv, genv, "requires", cname)
);
    return [xaeMakeRawStruct(rkind, vec(...(cons(tag, argVals)))), ng];
  } else if (al_eq(kind, sym("xae-trait-disp"))) {
    const tr = al_at(desc, 1n);
    const m = al_at(desc, 2n);
    const self = al_at(desc, 3n);
    const ar = al_at(desc, 4n);
    const n = xaeProperListLenLoop(argVals, 0n);
    if ((!(n === ar))) {
      return xaeRaise(("Type error: trait method " + m + " expects " + al_str(ar) + " arguments"));
    } else {
      const smap = al_at(genv, 5n);
      const trec = (smap.get(((al_len(desc) > 5n) ? al_at(desc, 5n) : xaeTraitKey(tr))) ?? null);
      if (((self === 0n) && pairp(argVals) && al_truthy(xaeT18bDynValP(head(argVals))))) {
        return xaeT18bDispDyn(head(argVals), tr, m, argVals, smap, genv, d);
      } else if (((!(trec === null)) && al_truthy(xaeT15MpTraitP(trec)))) {
        return xaeT15DispMp(trec, tr, m, argVals, smap, genv, d);
      } else {
        const sv = nth(self, argVals);
        const rty = xaeTraitDispKeyTrec(trec, tr, m, self, argVals, smap);
        const ty = ((rty === null) ? xaeTraitValTyname(sv, smap) : rty);
        const impl = ((rty === null) ? null : xaeLookupImpl(tr, ty, smap));
        if ((impl === null)) {
          return xaeRaise(("Type error: type " + ty + " does not implement trait " + tr + " (calling trait method " + m + ")"));
        } else {
          const msym = ((al_len(desc) > 6n) ? al_at(desc, 6n) : stringToSymbol(m));
          const fn = (
            ((impl.get(msym) ?? null) === null)
              ? null
              : ((al_at(genv, 0n)).get(xaeImplFnSym(tr, ty, m)) ?? null)
          );
          if ((!al_truthy(functionp(fn)))) {
            return xaeRaise(("Type error: impl of trait " + tr + " for type " + ty + " defines no method " + m));
          } else {
            const _at = xaeTraitChkArgTysTrec(trec, tr, m, ty, argVals, smap);
            return xaeApplyTailD(fn, argVals, genv, d);
          }
        }
      }
    }
  } else {
    return xaeRaise("Not callable");
  }
}

/** Tail-applies builtins or interpreted closures with explicit unboxed depth `d` and single descriptor lookup. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeApplyTailD(fn: unknown, argVals: unknown, genv: unknown, d: bigint): unknown {
  if ((!al_truthy(functionp(fn)))) {
    return xaeRaise("Not callable");
  } else {
    return xaeApplyDescD(fn(), argVals, genv, d);
  }
}

/** Inlines the tail entry for a plain closure body, constructing its frame only once. */
// macro
export function xaeCallPlainBody(body: unknown, frame: unknown, genv: unknown, depth: unknown): unknown {
  return [sym("let"), [[sym("body#"), body], [sym("frame#"), frame]], [sym("if"), [sym("and"), [sym("pairp"), sym("body#")], [sym("null"), [sym("cdr"), sym("body#")]]], [sym("xae-eval-raw-d"), [sym("car"), sym("body#")], sym("frame#"), genv, depth], [sym("xae-eval-seq-d"), sym("body#"), sym("frame#"), genv, depth]]];
}

/** Evaluates argument expressions before applying a descriptor through the general call path. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeEvalCallArgsD(desc: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  const [argVals, ng] = xaeEvalArgsD(args, lenv, genv, d);
  return xaeApplyDescD(desc, argVals, ng, d);
}

/** Walks the paired formal/actual spines up to four slots before any operand is evaluated. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeCallPlainD(desc: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  const params = al_at(desc, 1n);
  const body = al_at(desc, 2n);
  const clenv = al_at(desc, 3n);
  if (((params === null) && (args === null))) {
    return xaeCallPlainBody(body, clenv, genv, d);
  } else if ((!(pairp(params) && pairp(args)))) {
    return xaeEvalCallArgsD(desc, args, lenv, genv, d);
  } else {
    const p1 = tail(params);
    const a1 = tail(args);
    if (((p1 === null) && (a1 === null))) {
      const [v0, ng1] = xaeEvalNtD(head(args), lenv, genv, d);
      return xaeCallPlainBody(body, cons(cons(head(params), v0), clenv), ng1, d);
    } else if ((!(pairp(p1) && pairp(a1)))) {
      return xaeEvalCallArgsD(desc, args, lenv, genv, d);
    } else {
      const p2 = tail(p1);
      const a2 = tail(a1);
      if (((p2 === null) && (a2 === null))) {
        const [v0, ng1] = xaeEvalNtD(head(args), lenv, genv, d);
        const [v1, ng2] = xaeEvalNtD(head(a1), lenv, ng1, d);
        return xaeCallPlainBody(body, cons(cons(head(p1), v1), cons(cons(head(params), v0), clenv)), ng2, d);
      } else if ((!(pairp(p2) && pairp(a2)))) {
        return xaeEvalCallArgsD(desc, args, lenv, genv, d);
      } else {
        const p3 = tail(p2);
        const a3 = tail(a2);
        if (((p3 === null) && (a3 === null))) {
          const [v0, ng1] = xaeEvalNtD(head(args), lenv, genv, d);
          const [v1, ng2] = xaeEvalNtD(head(a1), lenv, ng1, d);
          const [v2, ng3] = xaeEvalNtD(head(a2), lenv, ng2, d);
          return xaeCallPlainBody(body, cons(cons(head(p2), v2), cons(cons(head(p1), v1), cons(cons(head(params), v0), clenv))), ng3, d);
        } else if ((pairp(p3) && (tail(p3) === null) && pairp(a3) && (tail(a3) === null))) {
          const [v0, ng1] = xaeEvalNtD(head(args), lenv, genv, d);
          const [v1, ng2] = xaeEvalNtD(head(a1), lenv, ng1, d);
          const [v2, ng3] = xaeEvalNtD(head(a2), lenv, ng2, d);
          const [v3, ng4] = xaeEvalNtD(head(a3), lenv, ng3, d);
          return xaeCallPlainBody(body, cons(
            cons(head(p3), v3),
            cons(cons(head(p2), v2), cons(cons(head(p1), v1), cons(cons(head(params), v0), clenv)))
          ), ng4, d);
        } else {
          return xaeEvalCallArgsD(desc, args, lenv, genv, d);
        }
      }
    }
  }
}

/**
 * Fast typed body entry for `xae-call-typed-d` avoiding genv slot-10 copies when bit 7 (`no-tc`) is set,
 * hot builtins are unshadowed, and no enclosing tail-return check frame matches the current depth.
 */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeCallTypedBodyD(body: unknown, frame: unknown, genv: unknown, flags: bigint, rt: unknown, cname: unknown, d: bigint): unknown {
  if (((flags & 4n) === 0n)) {
    return xaeCallPlainBody(body, frame, genv, d);
  } else if (((!((flags & 128n) === 0n)) &&
    (al_at(genv, 16n) === 0n) &&
    al_truthy((() => {
      const cur = al_at(genv, 10n);
      return (al_bool((cur === null)) || al_bool((!(head(cur) === d))));
    })()))) {
    if (al_truthy(xaeDepthLimitM(d, genv))) {
      return xaeRaise("Maximum recursion depth exceeded");
    } else {
      const [res, ng] = (
  (pairp(body) && (tail(body) === null))
    ? xaeEvalRawD(head(body), frame, genv, al_wrap((d + 1n)))
    : xaeEvalSeqD(body, frame, genv, al_wrap((d + 1n)))
);
      return [(
        (al_eq(rt, 1n) && al_truthy(fixnump(res)))
          ? res
          : xaeCheckRets([rt], res, al_at(ng, 5n), cname)
      ), ng];
    }
  } else {
    return xaeEvalSeqRtD(body, frame, genv, rt, cname, d);
  }
}

/** Inline scalar parameter type check (0=any, 1=i64 fixnum) falling back to `xae-check-ptypes` for compound types or errors. */
// macro
export function xaePtOkFast(pt: unknown, v: unknown): unknown {
  return [sym("or"), [sym("eq"), pt, 0n], [sym("and"), [sym("eq"), pt, 1n], [sym("fixnump"), v]]];
}

/**
 * Directly evaluates 1..3 arguments for a plain-typed same-environment closure (flags in {2,4,6,130,132,134})
 * without allocating an argument list or calling `xae-apply-clo-d`.
 */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeCallTypedD(desc: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  const params = al_at(desc, 1n);
  const body = al_at(desc, 2n);
  const clenv = al_at(desc, 3n);
  const cname = al_at(desc, 5n);
  const pts = al_at(desc, 9n);
  const rt = al_at(desc, 10n);
  const flags = al_at(desc, 11n);
  if (((params === null) && (args === null))) {
    return xaeCallTypedBodyD(body, clenv, genv, flags, rt, cname, d);
  } else if ((!(pairp(params) && pairp(args)))) {
    return xaeEvalCallArgsD(desc, args, lenv, genv, d);
  } else {
    const p1 = tail(params);
    const a1 = tail(args);
    if (((p1 === null) && (a1 === null))) {
      const [v0, ng1] = xaeEvalNtD(head(args), lenv, genv, d);
      if (((!((flags & 2n) === 0n)) && pairp(pts) && (!(al_truthy(xaePtOkFast(head(pts), v0)))))) {
        xaeCheckPtypes(pts, [v0], al_at(ng1, 5n), cname);
      }
      return xaeCallTypedBodyD(body, cons(cons(head(params), v0), clenv), ng1, flags, rt, cname, d);
    } else if ((!(pairp(p1) && pairp(a1)))) {
      return xaeEvalCallArgsD(desc, args, lenv, genv, d);
    } else {
      const p2 = tail(p1);
      const a2 = tail(a1);
      if (((p2 === null) && (a2 === null))) {
        const [v0, ng1] = xaeEvalNtD(head(args), lenv, genv, d);
        const [v1, ng2] = xaeEvalNtD(head(a1), lenv, ng1, d);
        if (((!((flags & 2n) === 0n)) &&
          pairp(pts) &&
          ((!(al_truthy(xaePtOkFast(head(pts), v0)))) ||
            (pairp(tail(pts)) && (!(al_truthy(xaePtOkFast(head(tail(pts)), v1)))))))) {
          xaeCheckPtypes(pts, [v0, v1], al_at(ng2, 5n), cname);
        }
        return xaeCallTypedBodyD(body, cons(cons(head(p1), v1), cons(cons(head(params), v0), clenv)), ng2, flags, rt, cname, d);
      } else if ((pairp(p2) && (tail(p2) === null) && pairp(a2) && (tail(a2) === null))) {
        const [v0, ng1] = xaeEvalNtD(head(args), lenv, genv, d);
        const [v1, ng2] = xaeEvalNtD(head(a1), lenv, ng1, d);
        const [v2, ng3] = xaeEvalNtD(head(a2), lenv, ng2, d);
        if ((!((flags & 2n) === 0n))) {
          xaeCheckPtypes(pts, [v0, v1, v2], al_at(ng3, 5n), cname);
        }
        return xaeCallTypedBodyD(body, cons(cons(head(p2), v2), cons(cons(head(p1), v1), cons(cons(head(params), v0), clenv))), ng3, flags, rt, cname, d);
      } else {
        return xaeEvalCallArgsD(desc, args, lenv, genv, d);
      }
    }
  }
}

/** Directly evaluates up to four arguments for a plain or simple-typed same-environment closure. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeCallFnDirectD(fn: unknown, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((!al_truthy(functionp(fn)))) {
    const [_argVals, _ng] = xaeEvalArgsD(args, lenv, genv, d);
    return xaeRaise("Not callable");
  } else {
    const desc = fn();
    if ((al_eq(al_at(desc, 0n), sym("xae-clo")) &&
      al_eq(al_at(al_at(desc, 4n), 7n), al_at(genv, 7n)) &&
      al_truthy((() => {
        const dc = ((al_len(desc) > 13n) ? al_at(desc, 13n) : -1n);
        return al_or(
          (al_truthy(fixnump(dc)) ? al_bool((dc < 0n)) : null),
          () => xaeCapsKeepsP(((al_len(genv) > 18n) ? al_at(genv, 18n) : 767n), dc)
        );
      })()))) {
      const fl = al_at(desc, 11n);
      if ((fl === 0n)) {
        return xaeCallPlainD(desc, args, lenv, genv, d);
      } else if (((fl & -135n) === 0n)) {
        return xaeCallTypedD(desc, args, lenv, genv, d);
      } else {
        return xaeEvalCallArgsD(desc, args, lenv, genv, d);
      }
    } else {
      return xaeEvalCallArgsD(desc, args, lenv, genv, d);
    }
  }
}

/** Tail-applies builtins or interpreted closures, enforcing arity, runtime type guards, contracts, and typed TCO. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeApplyTail(fn: unknown, argVals: unknown, genv: unknown): unknown {
  return xaeApplyTailD(fn, argVals, genv, xaeGenvDepth(genv));
}

/** Matches a fixed-length (list ...) pattern element-by-element against a runtime list value. */
export function xaeMatchListElems(pats: unknown, val: unknown, lenv: unknown, genv: unknown): unknown {
  if ((pats === null)) {
    if ((val === null)) {
      return cons(true, lenv);
    } else {
      return null;
    }
  } else if ((!pairp(val))) {
    return null;
  } else {
    const r1 = xaeMatchPat(head(pats), head(val), lenv, genv);
    if ((r1 === null)) {
      return null;
    } else {
      return xaeMatchListElems(tail(pats), tail(val), tail(r1), genv);
    }
  }
}

/** Matches positional sub-patterns against vector or struct/ADT payload slots starting at a given index. */
export function xaeMatchVecElems(pats: unknown, val: unknown, idx: unknown, n: unknown, lenv: unknown, genv: unknown): unknown {
  if ((idx >= n)) {
    return cons(true, lenv);
  } else {
    const r1 = xaeMatchPat(head(pats), al_at(val, idx), lenv, genv);
    if ((r1 === null)) {
      return null;
    } else {
      return xaeMatchVecElems(tail(pats), val, al_wrap((idx + 1n)), n, tail(r1), genv);
    }
  }
}

/** Evaluates an (or ...) pattern left-to-right, returning bindings from the first matching alternative. */
export function xaeMatchOrPats(pats: unknown, val: unknown, lenv: unknown, genv: unknown): unknown {
  if ((pats === null)) {
    return null;
  } else {
    const r1 = xaeMatchPat(head(pats), val, lenv, genv);
    if (al_truthy(r1)) {
      return r1;
    } else {
      return xaeMatchOrPats(tail(pats), val, lenv, genv);
    }
  }
}

/** Looks up a struct descriptor in the registry with case-insensitive symbol fallback. */
export function xaeStructLookup(s: unknown, smap: XaeSymMap): unknown {
  return al_or(
    (smap.get(s) ?? null),
    () => (symbolp(s) ? (smap.get(stringToSymbol(stringDowncase(al_str(s)))) ?? null) : null)
  );
}

/** Looks up an ADT variant descriptor (vtag . arity) in the registry under its dedicated __dvar: namespace. */
export function xaeDvarLookup(s: unknown, smap: XaeSymMap): unknown {
  if (symbolp(s)) {
    return (smap.get(stringToSymbol(("__dvar:" + stringDowncase(al_str(s))))) ?? null);
  } else {
    return null;
  }
}

/** Tests whether a symbol names a registered ADT variant (stored under __dvar: so structs and variants never collide). */
export function xaeIsAdtVariantSymP(s: unknown, smap: XaeSymMap): boolean {
  return al_bool((!(xaeDvarLookup(s, smap) === null)));
}

/** Determines whether a match form targets an ADT so exhaustiveness, wildcard, and t/else rules match AOT. */
export function xaeIsAdtMatchP(cls: unknown, smap: XaeSymMap): boolean {
  if (((cls === null) || (!pairp(cls)))) {
    return null;
  } else {
    const cl = head(cls);
    if ((!pairp(cl))) {
      return xaeIsAdtMatchP(tail(cls), smap);
    } else {
      const pat = head(cl);
      if ((pairp(pat) && symbolp(head(pat)))) {
        if (al_truthy(xaeIsAdtVariantSymP(head(pat), smap))) {
          return true;
        } else {
          return xaeIsAdtMatchP(tail(cls), smap);
        }
      } else if (symbolp(pat)) {
        const sn = stringDowncase(al_str(pat));
        if ((al_equal(sn, "_") || al_equal(sn, "else") || al_equal(sn, "t") || al_equal(sn, "nil"))) {
          return xaeIsAdtMatchP(tail(cls), smap);
        } else if (al_truthy(xaeIsAdtVariantSymP(pat, smap))) {
          return true;
        } else {
          return xaeIsAdtMatchP(tail(cls), smap);
        }
      } else {
        return xaeIsAdtMatchP(tail(cls), smap);
      }
    }
  }
}

/**
 * Normalizes a bare top-level else clause head to the non-binding wildcard _ in every match and recv-match
 * (top-level t only in ADT matches), like the compiler; an else nested in a pattern is an ordinary variable.
 */
export function xaeNormTopPat(pat: unknown, isAdt: unknown): unknown {
  if ((symbolp(pat) && (!(pat === null)) && al_equal(stringDowncase(al_str(pat)), "else"))) {
    return sym("_");
  } else if ((al_truthy(isAdt) && al_eq(pat, true))) {
    return sym("_");
  } else {
    return pat;
  }
}

/** Finds the payload matching a constructor tag, keeping raw kinds distinct from plain vectors. */
// local
function xaePatternPayload(val: unknown, tag: unknown, n: bigint, smap: XaeSymMap): unknown {
  if ((!al_truthy(xaeVecp(val)))) {
    return null;
  } else if (symbolp(tag)) {
    const rk = al_map_get_or(smap, stringToSymbol(("__raw_tag:" + al_str(tag))), null);
    const raw = xaeRawStructP(val);
    const payload = ((rk === null) ? (al_truthy(raw) ? null : val) : ((al_truthy(raw) && al_eq(xaeRawStructRkind(val), rk)) ? xaeRawStructInner(val) : null));
    if ((al_truthy(payload) && (al_len(payload) === n) && al_eq(al_at(payload, 0n), tag))) {
      return payload;
    } else {
      return null;
    }
  } else if (((!al_truthy(xaeRawStructP(val))) && (al_len(val) === n) && al_equal(al_at(val, 0n), tag))) {
    return val;
  } else {
    return null;
  }
}

/** Resolves an ADT or struct pattern and checks its arity before inspecting the scrutinee. */
// local
function xaeMatchConstructor(hd: unknown, pargs: unknown, val: unknown, lenv: unknown, genv: unknown): unknown {
  const smap = xaeGenvStructs(genv);
  const st = al_or(xaeDvarLookup(hd, smap), () => xaeStructLookup(hd, smap));
  if ((st === null)) {
    return xaeRaise(("match: unknown pattern head: " + al_str(hd)));
  } else if ((!(xaeProperListLenLoop(pargs, 0n) === tail(st)))) {
    return xaeRaise(("match: wrong arity for struct " + al_str(hd)));
  } else {
    const n = al_wrap((tail(st) + 1n));
    const payload = xaePatternPayload(val, head(st), n, smap);
    if (al_truthy(payload)) {
      return xaeMatchVecElems(pargs, payload, 1n, n, lenv, genv);
    } else {
      return null;
    }
  }
}

/** Matches a single pattern (literal, variable, wildcard, list, cons, vec, or, struct, ADT variant) against a value. */
export function xaeMatchPat(pat: unknown, val: unknown, lenv: unknown, genv: unknown): unknown {
  if ((pat === null)) {
    if ((val === null)) {
      return cons(true, lenv);
    } else {
      return null;
    }
  } else if (al_eq(pat, true)) {
    if (al_eq(val, true)) {
      return cons(true, lenv);
    } else {
      return null;
    }
  } else if ((numberp(pat) || stringp(pat))) {
    if (al_equal(val, pat)) {
      return cons(true, lenv);
    } else {
      return null;
    }
  } else if (symbolp(pat)) {
    if (al_eq(pat, sym("_"))) {
      return cons(true, lenv);
    } else if (al_eq(pat, null)) {
      if ((val === null)) {
        return cons(true, lenv);
      } else {
        return null;
      }
    } else if (al_eq(pat, true)) {
      if (al_eq(val, true)) {
        return cons(true, lenv);
      } else {
        return null;
      }
    } else {
      const st = xaeDvarLookup(pat, xaeGenvStructs(genv));
      if ((!(st === null))) {
        const vtag = head(st);
        const nf = tail(st);
        if ((!(nf === 0n))) {
          return xaeRaise(("match: wrong arity for variant " + al_str(pat)));
        } else if ((al_truthy(xaePlainVecP(val)) && (al_len(val) === 1n) && al_eq(al_at(val, 0n), vtag))) {
          return cons(true, lenv);
        } else {
          return null;
        }
      } else {
        return cons(true, cons(cons(pat, val), lenv));
      }
    }
  } else if ((!pairp(pat))) {
    if (al_truthy(xaeEqual(val, pat))) {
      return cons(true, lenv);
    } else {
      return null;
    }
  } else {
    const hd = head(pat);
    const pargs = tail(pat);
    if ((!symbolp(hd))) {
      return xaeRaise("match: invalid pattern");
    } else if (al_eq(hd, sym("quote"))) {
      if ((pairp(pargs) && al_truthy(xaeEqual(val, head(pargs))))) {
        return cons(true, lenv);
      } else {
        return null;
      }
    } else if (al_eq(hd, sym("__xa_vec_lit"))) {
      if (al_truthy(xaeEqual(val, vec(...pargs)))) {
        return cons(true, lenv);
      } else {
        return null;
      }
    } else if (al_eq(hd, sym("list"))) {
      return xaeMatchListElems(pargs, val, lenv, genv);
    } else if (al_eq(hd, sym("cons"))) {
      if ((!(pairp(pargs) && pairp(tail(pargs)) && (tail(tail(pargs)) === null)))) {
        return xaeRaise("match: cons pattern expects 2 args");
      } else if ((!pairp(val))) {
        return null;
      } else {
        const r1 = xaeMatchPat(head(pargs), head(val), lenv, genv);
        if ((r1 === null)) {
          return null;
        } else {
          return xaeMatchPat(head(tail(pargs)), tail(val), tail(r1), genv);
        }
      }
    } else if (al_eq(hd, sym("vec"))) {
      const k = xaeProperListLenLoop(pargs, 0n);
      if (al_truthy(xaeVecp(val))) {
        const iv = xaeVecUnwrap(val);
        if ((al_len(iv) === k)) {
          return xaeMatchVecElems(pargs, iv, 0n, k, lenv, genv);
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if (al_eq(hd, sym("or"))) {
      return xaeMatchOrPats(pargs, val, lenv, genv);
    } else if (al_truthy(xaeT18RecPatP(pat))) {
      return xaeT18MatchRecord(pat, val, lenv, genv);
    } else if (al_truthy(xaeT18TyPatP(pat))) {
      return xaeT18MatchType(pat, val, lenv, genv);
    } else {
      return xaeMatchConstructor(hd, pargs, val, lenv, genv);
    }
  }
}

/** Checks a sequence of sub-patterns for duplicate bound variable names. */
export function xaePatCheckDupsList(pats: unknown, genv: unknown, seen: unknown): unknown {
  if ((pats === null)) {
    return seen;
  } else if ((!pairp(pats))) {
    return xaeRaise("match: invalid pattern list");
  } else {
    return xaePatCheckDupsList(tail(pats), genv, xaePatCheckDups(head(pats), genv, seen));
  }
}

/** Checks duplicate variables within each (or ...) alternative against the shared outer seen set. */
export function xaePatCheckDupsOr(pats: unknown, genv: unknown, baseSeen: unknown, mergedSeen: unknown): unknown {
  if ((pats === null)) {
    return mergedSeen;
  } else if ((!pairp(pats))) {
    return xaeRaise("match: invalid or pattern");
  } else {
    const bseen = xaePatCheckDups(head(pats), genv, baseSeen);
    return xaePatCheckDupsOr(tail(pats), genv, baseSeen, mapMerge(mergedSeen, bseen));
  }
}

/** Rejects duplicate pattern variable bindings within a match arm for compiler parity. */
export function xaePatCheckDups(pat: unknown, genv: unknown, seen: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || stringp(pat))) {
    return seen;
  } else if (symbolp(pat)) {
    if ((al_eq(pat, sym("_")) || al_eq(pat, null) || al_eq(pat, true))) {
      return seen;
    } else {
      const st = xaeDvarLookup(pat, xaeGenvStructs(genv));
      if ((!(st === null))) {
        return seen;
      } else if (seen.has(pat)) {
        return xaeRaise(("Match error: duplicate pattern variable " + al_str(pat)));
      } else {
        return mapPut(seen, pat, true);
      }
    }
  } else if ((!pairp(pat))) {
    return seen;
  } else {
    const hd = head(pat);
    const pargs = tail(pat);
    if ((!symbolp(hd))) {
      return xaeRaise("match: invalid pattern");
    } else if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")))) {
      if (al_truthy(xaeCaseProperP(pargs))) {
        return seen;
      } else {
        return xaeRaise("match: invalid pattern list");
      }
    } else if (al_eq(hd, sym("or"))) {
      return xaePatCheckDupsOr(pargs, genv, seen, seen);
    } else if (al_truthy(xaeT18RecPatP(pat))) {
      return xaeT18PatDupsRec(pat, genv, seen);
    } else if (al_truthy(xaeT18TyPatP(pat))) {
      return xaePatCheckDups(head(xaeT18ParseTyPat(pat)), genv, seen);
    } else {
      return xaePatCheckDupsList(pargs, genv, seen);
    }
  }
}

/**
 * Collects the variables one or-pattern alternative binds (a nested or-pattern contributes its first
 * alternative), mirroring the compiler's binder-consistency rule.
 */
export function xaePatOrVars(pat: unknown, genv: unknown, acc: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || stringp(pat))) {
    return acc;
  } else if (symbolp(pat)) {
    if ((al_eq(pat, sym("_")) || al_eq(pat, null) || al_eq(pat, true))) {
      return acc;
    } else {
      const st = xaeDvarLookup(pat, xaeGenvStructs(genv));
      if ((!(st === null))) {
        return acc;
      } else {
        return mapPut(acc, pat, true);
      }
    }
  } else if (((!pairp(pat)) || (!symbolp(head(pat))))) {
    return acc;
  } else if ((al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
    return acc;
  } else if (al_truthy(xaeT18RecPatP(pat))) {
    return xaeT18PatOrVarsRec(pat, genv, acc);
  } else if (al_truthy(xaeT18TyPatP(pat))) {
    if (pairp(tail(pat))) {
      return xaePatOrVars(head(tail(pat)), genv, acc);
    } else {
      return acc;
    }
  } else if (al_eq(head(pat), sym("or"))) {
    if (pairp(tail(pat))) {
      return xaePatOrVars(head(tail(pat)), genv, acc);
    } else {
      return acc;
    }
  } else {
    return xaePatOrVarsList(tail(pat), genv, acc);
  }
}

/** Folds xae-pat-or-vars over the sub-patterns of a compound pattern. */
export function xaePatOrVarsList(pats: unknown, genv: unknown, acc: unknown): unknown {
  if (pairp(pats)) {
    return xaePatOrVarsList(tail(pats), genv, xaePatOrVars(head(pats), genv, acc));
  } else {
    return acc;
  }
}

/** Tests whether every key of a variable list is present in a variable map. */
export function xaeVarKeysInP(ks: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (m.has(head(ks))) {
    return xaeVarKeysInP(tail(ks), m);
  } else {
    return null;
  }
}

/** Rejects an or-pattern alternative whose bound variables differ from the first alternative's. */
export function xaePatCheckOrAlts(alts: unknown, genv: unknown, ref: unknown): unknown {
  if ((alts === null)) {
    return true;
  } else {
    const vs = xaePatOrVars(head(alts), genv, new Map());
    if (((al_len(vs) === al_len(ref)) && al_truthy(xaeVarKeysInP(mapKeys(vs), ref)))) {
      return xaePatCheckOrAlts(tail(alts), genv, ref);
    } else {
      return xaeRaise("Match error: or-pattern alternatives must bind identical variables");
    }
  }
}

/**
 * Validates every or-pattern nested anywhere in a match pattern (non-empty proper list, identical binders),
 * raising the compiler's diagnostics.
 */
export function xaePatCheckOrs(pat: unknown, genv: unknown): unknown {
  if (((!pairp(pat)) || (!symbolp(head(pat))))) {
    return true;
  } else if ((al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
    return true;
  } else if (al_truthy(xaeT18TyPatP(pat))) {
    if (pairp(tail(pat))) {
      return xaePatCheckOrs(head(tail(pat)), genv);
    } else {
      return true;
    }
  } else if (al_truthy(xaeT18RecPatP(pat))) {
    return xaePatCheckOrsList(tail(xaeT18RecExtractItems(tail(pat), null, null)), genv);
  } else {
    if (al_eq(head(pat), sym("or"))) {
      if (((tail(pat) === null) || (xaeProperListLenLoop(tail(pat), 0n) < 0n))) {
        xaeRaise("Match error: invalid or-pattern");
      } else {
        xaePatCheckOrAlts(tail(tail(pat)), genv, xaePatOrVars(head(tail(pat)), genv, new Map()));
      }
    } else {
      true;
    }
    return xaePatCheckOrsList(tail(pat), genv);
  }
}

/** Applies xae-pat-check-ors to each sub-pattern of a compound pattern. */
export function xaePatCheckOrsList(pats: unknown, genv: unknown): unknown {
  if (pairp(pats)) {
    xaePatCheckOrs(head(pats), genv);
    return xaePatCheckOrsList(tail(pats), genv);
  } else {
    return true;
  }
}

/** Parses a match clause into #(pat has-guard guard-expr body-forms), validating optional :when guards. */
export function xaeSplitMatchClause(cl: unknown): unknown {
  if (((!pairp(cl)) || (xaeProperListLenLoop(cl, 0n) < 0n))) {
    return xaeRaise("Match error: invalid match clause");
  } else {
    const pat = head(cl);
    const crest = tail(cl);
    if ((pairp(crest) && symbolp(head(crest)) && al_equal(stringDowncase(al_str(head(crest))), ":when"))) {
      if ((!pairp(tail(crest)))) {
        return xaeRaise("Match error: :when expects guard expression");
      } else if ((!pairp(tail(tail(crest))))) {
        return xaeRaise("Match error: missing body after :when guard");
      } else {
        return [pat, true, head(tail(crest)), tail(tail(crest))];
      }
    } else {
      return [pat, null, true, crest];
    }
  }
}

/** Validates all match arms up front for syntax, duplicate binders, T18 patterns, and unreachable arms after ADT wildcards. */
export function xaeValidateMatchClauses(cls: unknown, genv: unknown, isAdt: unknown, tpset: unknown): unknown {
  if ((cls === null)) {
    return true;
  } else if ((!pairp(cls))) {
    return xaeRaise("Malformed match clauses");
  } else {
    const sc = xaeSplitMatchClause(head(cls));
    const pat = al_at(sc, 0n);
    const npat = xaeNormTopPat(pat, al_eq(isAdt, true));
    xaePatCheckDups(npat, genv, new Map());
    xaePatCheckOrs(npat, genv);
    xaeT18ValidatePatRt(npat, xaeGenvStructs(genv), tpset, null);
    if ((al_eq(isAdt, true) &&
      (!(al_truthy(al_at(sc, 1n)))) &&
      al_eq(npat, sym("_")) &&
      pairp(tail(cls)))) {
      return xaeRaise("Match error: unreachable arm after wildcard");
    } else {
      return xaeValidateMatchClauses(tail(cls), genv, isAdt, tpset);
    }
  }
}

/** Evaluates match arms in order with explicit unboxed depth `d`, preserving tail-call optimization for arm bodies. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalMatchClausesD(scrut: unknown, cls: unknown, lenv: unknown, genv: unknown, isAdt: unknown, d: bigint): unknown {
  if ((cls === null)) {
    if (al_truthy(isAdt)) {
      return xaeRaiseNonl("Match failure");
    } else {
      return [null, genv];
    }
  } else if ((!pairp(cls))) {
    return xaeRaise("Malformed match clauses");
  } else {
    const sc = xaeSplitMatchClause(head(cls));
    const pat = al_at(sc, 0n);
    const hasg = al_at(sc, 1n);
    const guard = al_at(sc, 2n);
    const body = al_at(sc, 3n);
    const res = xaeMatchPat(xaeNormTopPat(pat, al_eq(isAdt, true)), scrut, lenv, genv);
    if ((res === null)) {
      return xaeEvalMatchClausesD(scrut, tail(cls), lenv, genv, isAdt, d);
    } else {
      const [alenv, ng0] = xaeT18FinishArmD(tail(res), lenv, genv, d);
      const mg = (
        ((xaeGenvHotRedef(ng0) === 0n) && al_truthy(xaeLenvHasHotBiP(alenv, lenv)))
          ? mapPut(ng0, 16n, 1n)
          : ng0
      );
      if ((!al_truthy(hasg))) {
        if ((body === null)) {
          return [null, mg];
        } else {
          return xaeEvalSeqD(body, alenv, mg, d);
        }
      } else {
        const [gv, ng] = xaeEvalNtD(guard, alenv, mg, d);
        if (al_truthy(gv)) {
          if ((body === null)) {
            return [null, ng];
          } else {
            return xaeEvalSeqD(body, alenv, ng, d);
          }
        } else {
          return xaeEvalMatchClausesD(scrut, tail(cls), lenv, ng, isAdt, d);
        }
      }
    }
  }
}

/** Recognizes built-in Alien type names and reserved keywords that cannot be used as generic type parameters. */
export function xaeKnownTypeSymP(sym_2: unknown): unknown {
  if ((!symbolp(sym_2))) {
    return null;
  } else {
    const s = stringDowncase(al_str(sym_2));
    return (
      al_equal(s, "i64") ||
      (
        al_equal(s, "int") ||
        (
          al_equal(s, "fixnum") ||
          (
            al_equal(s, "num") ||
            (
              al_equal(s, "number") ||
              (
                al_equal(s, "f64") ||
                (
                  al_equal(s, "float") ||
                  (
                    al_equal(s, "bool") ||
                    (
                      al_equal(s, "boolean") ||
                      (
                        al_equal(s, "str") ||
                        (
                          al_equal(s, "string") ||
                          (
                            al_equal(s, "sym") ||
                            (
                              al_equal(s, "symbol") ||
                              (
                                al_equal(s, "slice") ||
                                (
                                  al_equal(s, "strbuf") ||
                                  (
                                    al_equal(s, "f64-vec") ||
                                    (
                                      al_equal(s, "i64-vec") ||
                                      (
                                        al_equal(s, "f32-vec") ||
                                        (
                                          al_equal(s, "i32-vec") ||
                                          (
                                            al_equal(s, "u8-vec") ||
                                            (
                                              al_equal(s, "vec") ||
                                              (
                                                al_equal(s, "vector") ||
                                                (
                                                  al_equal(s, "pvec") ||
                                                  (
                                                    al_equal(s, "map") ||
                                                    (
                                                      al_equal(s, "record") ||
                                                      (
                                                        al_equal(s, "pid") ||
                                                        (
                                                          al_equal(s, "any") ||
                                                          (
                                                            al_equal(s, "t") ||
                                                            (
                                                              al_equal(s, "nil") ||
                                                              (
                                                                al_equal(s, "_") ||
                                                                (
                                                                  al_equal(s, "list") ||
                                                                  (
                                                                    al_equal(s, "pair") ||
                                                                    (
                                                                      al_equal(s, "fn") ||
                                                                      (
                                                                        al_equal(s, "function") ||
                                                                        (
                                                                          al_equal(s, "values") ||
                                                                          (
                                                                            al_equal(s, "future") ||
                                                                            (
                                                                              al_equal(s, "tuple") ||
                                                                              (
                                                                                al_equal(s, "?") ||
                                                                                (
                                                                                  al_equal(s, "struct") ||
                                                                                  (
                                                                                    al_equal(s, "dyn") ||
                                                                                    (
                                                                                      al_equal(s, "data") ||
                                                                                      (al_equal(s, "type") || (al_equal(s, "module") || al_equal(s, "import")))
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
  }
}

/** Recognizes built-in atomic type names valid bare in type positions (excluding declaration keywords and non-atomic ctors). */
export function xaeAtomicTypeSymP(sym_2: unknown): unknown {
  if ((!symbolp(sym_2))) {
    return null;
  } else {
    const s = stringDowncase(al_str(sym_2));
    return (
      al_equal(s, "i64") ||
      (
        al_equal(s, "int") ||
        (
          al_equal(s, "fixnum") ||
          (
            al_equal(s, "num") ||
            (
              al_equal(s, "number") ||
              (
                al_equal(s, "f64") ||
                (
                  al_equal(s, "float") ||
                  (
                    al_equal(s, "bool") ||
                    (
                      al_equal(s, "boolean") ||
                      (
                        al_equal(s, "str") ||
                        (
                          al_equal(s, "string") ||
                          (
                            al_equal(s, "sym") ||
                            (
                              al_equal(s, "symbol") ||
                              (
                                al_equal(s, "slice") ||
                                (
                                  al_equal(s, "f64-vec") ||
                                  (
                                    al_equal(s, "i64-vec") ||
                                    (
                                      al_equal(s, "f32-vec") ||
                                      (
                                        al_equal(s, "i32-vec") ||
                                        (
                                          al_equal(s, "u8-vec") ||
                                          (
                                            al_equal(s, "vec") ||
                                            (
                                              al_equal(s, "vector") ||
                                              (
                                                al_equal(s, "pvec") ||
                                                (
                                                  al_equal(s, "map") ||
                                                  (
                                                    al_equal(s, "pid") ||
                                                    (
                                                      al_equal(s, "any") ||
                                                      (
                                                        al_equal(s, "t") ||
                                                        (
                                                          al_equal(s, "nil") ||
                                                          (
                                                            al_equal(s, "_") ||
                                                            (
                                                              al_equal(s, "list") ||
                                                              (
                                                                al_equal(s, "pair") ||
                                                                (
                                                                  al_equal(s, "fn") ||
                                                                  (al_equal(s, "function") || (al_equal(s, "future") || al_equal(s, "strbuf")))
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
        )
      )
    );
  }
}

/**
 * Built-in type names a user declaration (a trait, a trait constraint or a `(type ...)` alias) may not take.
 * `num` / `number` became builtin types in Wave-T11, but the compiler deliberately keeps them out of its reserved
 * list (`xa-numeric-type-name-p`), so any declaration may shadow them and a pre-existing `(trait (Num a) ...)` or
 * `(type num i64)` keeps working in `alien-eval` exactly as it does natively.
 */
export function xaeUserTypeNameClashP(sym_2: unknown): boolean {
  return (
    al_truthy(xaeKnownTypeSymP(sym_2))
      ? (() => {
        const s = stringDowncase(al_str(sym_2));
        return al_bool((!(al_equal(s, "num") || al_equal(s, "number"))));
      })()
      : null
  );
}

/** Lists the container base types eligible for ! uniqueness/FBIP annotations. */
export function xaeTypeFbipBaseP(s: unknown): unknown {
  return (
    al_equal(s, "vec") ||
    (
      al_equal(s, "map") ||
      (
        al_equal(s, "record") ||
        (
          al_equal(s, "strbuf") ||
          (
            al_equal(s, "i64-vec") ||
            (
              al_equal(s, "f64-vec") ||
              (al_equal(s, "f32-vec") || (al_equal(s, "i32-vec") || al_equal(s, "u8-vec")))
            )
          )
        )
      )
    )
  );
}

/** Tests whether a symbol starts with '!' (used for capability and uniqueness type annotations). */
export function xaeSymBangP(x: unknown): unknown {
  return (
    symbolp(x)
      ? (() => {
        const s = al_str(x);
        return (al_bool((al_len(s) > 0n)) && al_bool((al_at(s, 0n) === 33n)));
      })()
      : null
  );
}

/** Checks whether a surface type expression carries a top-level !-prefixed uniqueness annotation. */
export function xaeTypeHasTopBangP(texpr: unknown): boolean {
  return al_or(xaeSymBangP(texpr), () => (pairp(texpr) ? xaeSymBangP(head(texpr)) : null));
}

/** Checks whether a symbol has the syntactic shape of a single !cap/!e/!pure effect atom (length >= 2). */
export function xaeFnEffSymShapeP(x: unknown): boolean {
  return (
    symbolp(x)
      ? (() => {
        const s = al_str(x);
        return (al_bool((al_len(s) >= 2n)) && al_bool((al_at(s, 0n) === 33n)));
      })()
      : null
  );
}

/** Checks whether a non-empty list is a proper list of !-prefixed effect symbols. */
export function xaeFnEffListShapeP(xs: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && al_truthy(xaeFnEffSymShapeP(head(xs))))) {
    return xaeFnEffListShapeP(tail(xs));
  } else {
    return null;
  }
}

/** Checks whether an optional third argument to (fn (A ...) R eff) has valid effect clause syntax. */
export function xaeFnEffShapeP(eff: unknown): boolean {
  if ((eff === null)) {
    return true;
  } else if (al_truthy(xaeFnEffSymShapeP(eff))) {
    return true;
  } else if (pairp(eff)) {
    return xaeFnEffListShapeP(eff);
  } else {
    return null;
  }
}

/** Raises a Type error when a (fn (A ...) R eff) effect clause fails basic syntactic shape validation. */
export function xaeValidateFnEffShape(eff: unknown): unknown {
  if (al_truthy(xaeFnEffShapeP(eff))) {
    return true;
  } else {
    return xaeRaise(("Type error: invalid fn effect specifier " + xaeFormatSexp(eff)));
  }
}

/** Validates every effect symbol inside a (fn (A ...) R (!cap1 !e ...)) effect list against builtin caps and effset. */
export function xaeValidateFnEffList(xs: unknown, effset: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return xaeRaise("Type error: invalid fn effect list");
  } else {
    const c = head(xs);
    if ((!al_truthy(xaeFnEffSymShapeP(c)))) {
      return xaeRaise(("Type error: invalid fn effect specifier " + xaeFormatSexp(c)));
    } else {
      const low = stringDowncase(al_str(c));
      const base = al_sub(low, 1n, al_len(low));
      if ((al_truthy(xaeCapNameValidP(base)) || effset.has(low))) {
        return xaeValidateFnEffList(tail(xs), effset);
      } else {
        return xaeRaise(("Type error: unknown effect " + low));
      }
    }
  }
}

/** Validates a (fn (A ...) R eff) effect clause: (), !pure, a single !cap/declared !e, or a proper list of !cap/declared !e. */
export function xaeValidateFnEff(eff: unknown, effset: unknown): unknown {
  if ((eff === null)) {
    return true;
  } else if (symbolp(eff)) {
    if ((!al_truthy(xaeFnEffSymShapeP(eff)))) {
      return xaeRaise(("Type error: invalid fn effect specifier " + xaeFormatSexp(eff)));
    } else {
      const low = stringDowncase(al_str(eff));
      const base = al_sub(low, 1n, al_len(low));
      if ((al_equal(base, "pure") || al_truthy(xaeCapNameValidP(base)) || effset.has(low))) {
        return true;
      } else {
        return xaeRaise(("Type error: unknown effect " + low));
      }
    }
  } else if (pairp(eff)) {
    return xaeValidateFnEffList(eff, effset);
  } else {
    return xaeRaise(("Type error: invalid fn effect specifier " + xaeFormatSexp(eff)));
  }
}

/** Validates a !-prefixed uniqueness type annotation and returns its lowercase base container name. */
export function xaeCheckBangType(typ: unknown): unknown {
  const s = (stringp(typ) ? typ : al_str(typ));
  const base = ((al_len(s) > 1n) ? stringDowncase(al_sub(s, 1n, al_len(s))) : "");
  if (al_truthy(xaeTypeFbipBaseP(base))) {
    return base;
  } else {
    return xaeRaise("Uniqueness annotation ! only supported on vec/map/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec");
  }
}

/** Validates every type expression element in a proper type argument list with the given allow-bang policy (disallowing (values ...)). */
export function xaeValidateTypeExprList(xs: unknown, allowBang: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    xaeValidateTypeExprBangsIn(head(xs), allowBang, null);
    return xaeValidateTypeExprList(tail(xs), allowBang);
  } else {
    return xaeRaise("Type error: malformed type argument list");
  }
}

/** Validates !-uniqueness annotations (disallowing nested !), return-only (values ...), container arities, and non-type/reserved/wildcard args. */
export function xaeValidateTypeExprBangsIn(texpr: unknown, allowBang: unknown, allowVal: unknown): unknown {
  if ((texpr === null)) {
    if (al_eq(allowBang, true)) {
      return true;
    } else {
      return xaeRaise("Type error: invalid type argument nil");
    }
  } else if (symbolp(texpr)) {
    const s = stringDowncase(al_str(texpr));
    if (al_truthy(xaeSymBangP(texpr))) {
      if (al_eq(allowBang, true)) {
        xaeCheckBangType(texpr);
        return true;
      } else {
        return xaeRaise("Type error: uniqueness annotation ! is only allowed at top level");
      }
    } else if ((al_equal(s, "?") || al_equal(s, "tuple") || al_equal(s, "dyn"))) {
      return xaeRaise(("Type error: invalid type expression " + s));
    } else if ((!(al_eq(allowBang, true)))) {
      if ((al_equal(s, "values") ||
        al_equal(s, "struct") ||
        al_equal(s, "data") ||
        al_equal(s, "type") ||
        al_equal(s, "module") ||
        al_equal(s, "import") ||
        al_equal(s, "_") ||
        al_equal(s, "nil") ||
        al_equal(s, "t"))) {
        return xaeRaise(("Type error: invalid type argument " + s));
      } else {
        return true;
      }
    } else {
      return true;
    }
  } else if (pairp(texpr)) {
    if ((symbolp(head(texpr)) && (!(head(texpr) === null)) && (xaeProperListLenLoop(texpr, 0n) >= 0n))) {
      const hd = head(texpr);
      const args = tail(texpr);
      const isb = xaeSymBangP(hd);
      const s = (al_truthy(isb) ? xaeCheckBangType(hd) : stringDowncase(al_str(hd)));
      const n = xaeProperListLenLoop(args, 0n);
      if (al_truthy(xaeT12QuoteTypeP(texpr))) {
        xaeT12ChkSingleton(texpr);
        return true;
      } else if (al_truthy(xaeT12RefineShapeP(texpr))) {
        return xaeValidateTypeExprBangsIn(head(texpr), null, null);
      } else if ((al_truthy(isb) && (!(al_eq(allowBang, true))))) {
        return xaeRaise("Type error: uniqueness annotation ! is only allowed at top level");
      } else if ((al_truthy(isb) && al_equal(s, "vec"))) {
        if ((n === 1n)) {
          return xaeValidateTypeExprList(args, null);
        } else if (al_truthy(xaeVecLenFormP(args, n, "!vec"))) {
          return xaeValidateTypeExprBangsIn(head(args), null, null);
        } else {
          return xaeRaise("Type error: !vec expects 1 type argument");
        }
      } else if ((al_truthy(isb) && al_equal(s, "map"))) {
        if ((!(n === 2n))) {
          return xaeRaise("Type error: !map expects 2 type arguments");
        } else {
          return xaeValidateTypeExprList(args, null);
        }
      } else if ((al_truthy(isb) && al_truthy(xaeTypedVecHeadP(s)))) {
        if (al_truthy(xaeTypedVecLenFormP(args, n, ("!" + s)))) {
          return true;
        } else {
          return xaeRaise(("Type error: uniqueness annotation !" + s + " cannot be parameterized"));
        }
      } else if (al_truthy(isb)) {
        return xaeRaise(("Type error: uniqueness annotation !" + s + " cannot be parameterized"));
      } else if (al_equal(s, "vec")) {
        if ((n === 1n)) {
          return xaeValidateTypeExprList(args, null);
        } else if (al_truthy(xaeVecLenFormP(args, n, "vec"))) {
          return xaeValidateTypeExprBangsIn(head(args), null, null);
        } else {
          return xaeRaise("Type error: vec expects 1 type argument");
        }
      } else if (al_truthy(xaeTypedVecHeadP(s))) {
        if (al_truthy(xaeTypedVecLenFormP(args, n, s))) {
          return true;
        } else {
          return xaeRaise(("Type error: type " + s + " expects 0 type arguments, got " + al_str(n)));
        }
      } else if ((al_equal(s, "list") || al_equal(s, "pvec") || al_equal(s, "?") || al_equal(s, "future"))) {
        if ((!(n === 1n))) {
          return xaeRaise(("Type error: " + s + " expects 1 type argument"));
        } else {
          return xaeValidateTypeExprList(args, null);
        }
      } else if ((al_equal(s, "map") || al_equal(s, "pair"))) {
        if ((!(n === 2n))) {
          return xaeRaise(("Type error: " + s + " expects 2 type arguments"));
        } else {
          return xaeValidateTypeExprList(args, null);
        }
      } else if (al_equal(s, "pid")) {
        if ((!(n === 1n))) {
          return xaeRaise("Type error: pid expects 1 type argument");
        } else {
          return xaeValidateTypeExprList(args, null);
        }
      } else if (al_equal(s, "or")) {
        if ((n < 2n)) {
          return xaeRaise("Type error: or expects at least 2 type arguments");
        } else if ((!al_truthy(xaeUnionHasNonnilP(args)))) {
          return xaeRaise("Type error: union type or cannot contain only nil");
        } else {
          return xaeValidateUnionMembersShape(args);
        }
      } else if (al_equal(s, "values")) {
        if ((!al_truthy(allowVal))) {
          return xaeRaise(("Type error: (values ...) is only allowed as a return type, got " + xaeFormatSexp(texpr)));
        } else if ((n < 1n)) {
          return xaeRaise("Type error: values expects at least 1 type argument");
        } else {
          return xaeValidateTypeExprList(args, null);
        }
      } else if (al_equal(s, "tuple")) {
        if ((n < 1n)) {
          return xaeRaise("Type error: tuple expects at least 1 type argument");
        } else {
          return xaeValidateTypeExprList(args, null);
        }
      } else if (al_equal(s, "struct")) {
        if (((!(n === 1n)) || (!symbolp(head(args))) || (head(args) === null))) {
          return xaeRaise("Type error: invalid struct type specifier");
        } else {
          return true;
        }
      } else if (al_equal(s, "dyn")) {
        return xaeT18bValidateDynBangs(texpr, args);
      } else if ((al_equal(s, "fn") || al_equal(s, "function"))) {
        if ((((!(n === 2n)) && (!(n === 3n))) || (xaeProperListLenLoop(head(args), 0n) < 0n))) {
          return xaeRaise(("Type error: invalid " + s + " type specifier"));
        } else {
          xaeValidateTypeExprList(head(args), null);
          xaeValidateTypeExprBangsIn(head(tail(args)), null, true);
          if ((n === 3n)) {
            return xaeValidateFnEffShape(nth(2n, args));
          } else {
            return true;
          }
        }
      } else {
        return xaeValidateTargListShape(args);
      }
    } else {
      return xaeRaise(("Type error: invalid type expression " + xaeFormatSexp(texpr)));
    }
  } else {
    if (al_eq(allowBang, true)) {
      return xaeRaise(("Type error: invalid type expression " + xaeFormatSexp(texpr)));
    } else {
      return xaeRaise(("Type error: invalid type argument " + xaeFormatSexp(texpr)));
    }
  }
}

/** Top-level entry validating !-uniqueness annotations, non-return (values ...) bans, and container type arguments. */
export function xaeValidateTypeExprBangs(texpr: unknown): unknown {
  return xaeValidateTypeExprBangsIn(texpr, true, null);
}

/** Recognizes built-in parameterized type constructors (vec, pvec, list, map, pair, values, fn, function, struct, ?, tuple, future, pid, or). */
export function xaeBuiltinTypeCtorP(s: unknown): unknown {
  return (
    al_equal(s, "vec") ||
    (
      al_equal(s, "pvec") ||
      (
        al_equal(s, "list") ||
        (
          al_equal(s, "map") ||
          (
            al_equal(s, "pair") ||
            (
              al_equal(s, "values") ||
              (
                al_equal(s, "fn") ||
                (
                  al_equal(s, "function") ||
                  (
                    al_equal(s, "struct") ||
                    (
                      al_equal(s, "dyn") ||
                      (
                        al_equal(s, "?") ||
                        (al_equal(s, "tuple") || (al_equal(s, "future") || (al_equal(s, "pid") || al_equal(s, "or"))))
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

/** Largest element count a length-indexed vector type may declare, matching the compiler's static bound. */
export function xaeVecLenMax(): bigint {
  return 1048576n;
}

/**
 * Classifies a length-index argument of (vec T N) / (f64-vec N): t for a usable index (an in-range integer or a
 * Wave-T12 length variable), nil when the argument is not an index at all (so the caller reports its own arity
 * error), and a range error for an out-of-bounds integer.
 */
export function xaeVecLenIndexP(x: unknown, disp: string): boolean {
  if (al_truthy(xaeT21F64LitP(x))) {
    return null;
  } else if (pairp(x)) {
    xaeT21ParseData(x, null);
    return true;
  } else if (al_truthy(xaeT12LenSymP(x))) {
    return true;
  } else if (((!numberp(x)) || f64p(x))) {
    return null;
  } else if (((x >= 0n) && (x <= xaeVecLenMax()))) {
    return true;
  } else {
    return xaeRaise(("Type error: " + disp + " length index " + al_str(x) + " is out of range 0.." + al_str(xaeVecLenMax())));
  }
}

/** Non-raising length-index predicate used by the shape-only type recognizers that must never abort a disambiguation. */
export function xaeVecLenOkP(x: unknown): boolean {
  return al_or(
    xaeT12LenSymP(x),
    () => al_or(
      xaeT21LenShapeP(x),
      () => (numberp(x) && (al_bool((!f64p(x))) && (al_bool((x >= 0n)) && al_bool((x <= xaeVecLenMax())))))
    )
  );
}

/** Recognizes the five unboxed typed-array heads that accept a length index, e.g. (f64-vec 4). */
export function xaeTypedVecHeadP(s: string): boolean {
  return (
    al_equal(s, "f64-vec") ||
    (
      al_equal(s, "i64-vec") ||
      (al_equal(s, "f32-vec") || (al_equal(s, "i32-vec") || al_equal(s, "u8-vec")))
    )
  );
}

/** Runtime descriptor prefix of a length-indexed typed array, keyed by its unbanged head name. */
export function xaeTypedVecPfx(s: string): string {
  if (al_equal(s, "f64-vec")) {
    return "f64vn:";
  } else if (al_equal(s, "i64-vec")) {
    return "i64vn:";
  } else if (al_equal(s, "f32-vec")) {
    return "f32vn:";
  } else if (al_equal(s, "i32-vec")) {
    return "i32vn:";
  } else {
    return "u8vn:";
  }
}

/** True for a (vec T N) / (!vec T N) argument list, raising on an out-of-range integer index. */
export function xaeVecLenFormP(args: unknown, n: bigint, disp: string): boolean {
  return ((n === 2n) ? xaeVecLenIndexP(head(tail(args)), disp) : null);
}

/** True for a (f64-vec N) .. (u8-vec N) argument list, raising on an out-of-range integer index. */
export function xaeTypedVecLenFormP(args: unknown, n: bigint, disp: string): boolean {
  return ((n === 1n) ? xaeVecLenIndexP(head(args), disp) : null);
}

/**
 * Recognizes a single !-prefixed symbol that names an effect rather than a uniqueness annotation, so it can be told
 * apart from `!vec`/`!map` container sigils wherever an effect argument is legal.
 */
export function xaeEffSymShapeP(x: unknown): boolean {
  return (
    al_truthy(xaeSymBangP(x))
      ? (() => {
        const base = xaeUnbangTypeStr(x);
        return (al_bool((al_len(base) > 0n)) && al_bool((!al_truthy(xaeTypeFbipBaseP(base)))));
      })()
      : null
  );
}

/** True when every element of a proper list `xs` is a non-`!pure` effect symbol (shape of `(!io !actors)`). */
export function xaeEffListElemsShapeP(xs: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    const h = head(xs);
    return (
      al_truthy(xaeEffSymShapeP(h))
        ? ((!(al_equal(xaeUnbangTypeStr(h), "pure"))) ? xaeEffListElemsShapeP(tail(xs)) : null)
        : null
    );
  } else {
    return null;
  }
}

/** Recognizes an effect type argument shape: a single `!`-effect symbol or a non-empty list `(!io !actors)`. */
export function xaeEffArgShapeP(x: unknown): boolean {
  return al_or(xaeEffSymShapeP(x), () => (pairp(x) ? xaeEffListElemsShapeP(x) : null));
}

/** Validates every element of an effect-list type argument against concrete capabilities and enclosing effect params. */
export function xaeEffListTypeArgP(xs: unknown, effset: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    const low = stringDowncase(al_str(head(xs)));
    const base = al_sub(low, 1n, al_len(low));
    return (
      al_truthy(al_or(xaeCapNameValidP(base), () => al_bool(effset.has(low))))
        ? xaeEffListTypeArgP(tail(xs), effset)
        : null
    );
  } else {
    return null;
  }
}

/** True for a non-empty proper list of effect symbols such as `(!io !fs)` or `(!io !e)` (shape only). */
export function xaeEffListShapeP(x: unknown): boolean {
  return (pairp(x) ? xaeEffListElemsShapeP(x) : null);
}

/** True when a lowercased parameter string from a declaration header is an `!e` effect parameter. */
export function xaeTparamIsEffP(s: string): boolean {
  return (al_bool((al_len(s) > 1n)) && al_bool((al_at(s, 0n) === 33n)));
}

/**
 * Accepts an effect type argument (`(Router !io)`, `(Router !pure)`, `(Router !e)`, or `(Router (!io !fs))`):
 * a concrete capability, `!pure`, a declared effect parameter, or a non-empty list of capabilities/effect vars.
 */
export function xaeEffTypeArgP(x: unknown, effset: unknown): boolean {
  if (al_truthy(xaeEffSymShapeP(x))) {
    const low = stringDowncase(al_str(x));
    const base = al_sub(low, 1n, al_len(low));
    return (al_equal(base, "pure") ? true : al_or(xaeCapNameValidP(base), () => al_bool(effset.has(low))));
  } else if ((pairp(x) && al_truthy(xaeEffListElemsShapeP(x)))) {
    return xaeEffListTypeArgP(x, effset);
  } else {
    return null;
  }
}

/**
 * Validates one positional argument of a user-declared parameterized type against its formal parameter kind.
 * Effect slots of a type alias are checked lazily, as the compiler's alias expander does: an argument is validated
 * only where the expanded body uses it (an unused `(Phantom i64)` is accepted, while `(Handler i64)` fails once the
 * expansion substitutes `i64` into its `fn` effect clause). Effect slots of a nominal struct/data accept one effect
 * symbol or a non-empty effect list, and value slots reject every effect argument.
 */
export function xaeValidateTargPos(x: unknown, fp: unknown, isAlias: unknown, tname: string, smap: unknown, tpset: unknown, effset: unknown): unknown {
  if ((fp === null)) {
    if (al_truthy(xaeEffArgShapeP(x))) {
      if (al_truthy(xaeEffTypeArgP(x, effset))) {
        return true;
      } else {
        return xaeRaise(("Type error: unknown effect " + stringDowncase(al_str(x))));
      }
    } else {
      return xaeValidateTypeExpr(x, smap, tpset, effset, true, null);
    }
  } else if (al_truthy(xaeTparamIsEffP(fp))) {
    if (al_truthy(isAlias)) {
      return true;
    } else if ((x === null)) {
      return xaeRaise("Type error: invalid type argument nil");
    } else if (al_truthy(xaeEffArgShapeP(x))) {
      if (al_truthy(xaeEffTypeArgP(x, effset))) {
        return true;
      } else {
        return xaeRaise(("Type error: unknown effect " + stringDowncase(al_str(x))));
      }
    } else {
      return xaeRaise(("Type error: type " + tname + " expects an effect argument for " + fp + ", got " + xaeFormatSexp(x)));
    }
  } else {
    return xaeValidateTypeExpr(x, smap, tpset, effset, true, null);
  }
}

/** Validates every positional argument of a user-declared parameterized type against its formal parameters. */
export function xaeValidateTargListPos(xs: unknown, dparams: unknown, isAlias: unknown, tname: string, smap: unknown, tpset: unknown, effset: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    xaeValidateTargPos(head(xs), (pairp(dparams) ? head(dparams) : null), isAlias, tname, smap, tpset, effset);
    return xaeValidateTargListPos(tail(xs), (pairp(dparams) ? tail(dparams) : null), isAlias, tname, smap, tpset, effset);
  } else {
    return xaeRaise("Type error: malformed type argument list");
  }
}

/** Shape-only mirror of xae-validate-targ-list-pos for the !-annotation pass, where no declaration table is known yet. */
export function xaeValidateTargListShape(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    if (((head(xs) === null) ||
      al_truthy(xaeEffArgShapeP(head(xs))) ||
      al_truthy(xaeEffListShapeP(head(xs))))) {
      true;
    } else {
      xaeValidateTypeExprBangsIn(head(xs), null, null);
    }
    return xaeValidateTargListShape(tail(xs));
  } else {
    return xaeRaise("Type error: malformed type argument list");
  }
}

/**
 * Validates and lowercases generic type parameters and !-prefixed effect parameters for struct/data/type headers,
 * rejecting reserved names, slashes, concrete capability binders, and duplicates.
 */
export function xaeParseTparamsLoop(ps: unknown, nstr: unknown, seen: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    if ((!symbolp(p))) {
      return xaeRaise(("Type error: invalid type parameter " + al_str(p) + " in " + nstr));
    } else {
      const raw = al_str(p);
      const low = stringDowncase(raw);
      if (al_truthy(xaeT15KwSymP(low))) {
        return xaeRaise(("Type error: keyword " + low + " is not a type parameter"));
      } else if (((al_len(raw) === 0n) || (stringFind(raw, "/", 0n) >= 0n))) {
        return xaeRaise(("Type error: invalid type parameter " + raw + " in " + nstr));
      } else if ((al_at(raw, 0n) === 33n)) {
        const base = ((al_len(low) > 1n) ? al_sub(low, 1n, al_len(low)) : "");
        if (((al_len(base) === 0n) ||
          al_equal(base, "pure") ||
          al_equal(base, "unique") ||
          al_truthy(xaeCapNameValidP(base)) ||
          al_truthy(xaeTypeFbipBaseP(base)))) {
          return xaeRaise(("Type error: invalid effect parameter " + raw + " in " + nstr));
        } else if (seen.has(low)) {
          return xaeRaise(("Type error: duplicate effect parameter " + low + " in " + nstr));
        } else {
          return xaeParseTparamsLoop(tail(ps), nstr, mapPut(seen, low, true), cons(low, acc));
        }
      } else if (al_truthy(xaeKnownTypeSymP(p))) {
        return xaeRaise(("Type error: invalid type parameter " + raw + " in " + nstr));
      } else if (seen.has(low)) {
        return xaeRaise(("Type error: duplicate type parameter " + low + " in " + nstr));
      } else {
        return xaeParseTparamsLoop(tail(ps), nstr, mapPut(seen, low, true), cons(low, acc));
      }
    }
  }
}

/**
 * Validates the trait names of one `(tp Trait ...)` constrained type parameter, rejecting non-symbols,
 * reserved type names, and repeats.
 */
export function xaeParseTconTraits(ts: unknown, nstr: string, low: string, seen: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return reverse(acc);
  } else {
    const tr = head(ts);
    if (((!symbolp(tr)) ||
      (tr === null) ||
      al_eq(tr, true) ||
      al_truthy(xaeSymBangP(tr)) ||
      al_truthy(xaeUserTypeNameClashP(tr)))) {
      return xaeRaise(("Type error: invalid trait constraint on type parameter " + low + " in " + nstr));
    } else {
      const tlow = stringDowncase(al_str(tr));
      if (seen.has(tlow)) {
        return xaeRaise(("Type error: duplicate trait constraint " + tlow + " on type parameter " + low + " in " + nstr));
      } else {
        return xaeParseTconTraits(tail(ts), nstr, low, mapPut(seen, tlow, true), cons(tlow, acc));
      }
    }
  }
}

/** Parses one `(tp Trait ...)` constrained generic type-parameter entry of a def header into (values tp traits). */
export function xaeParseTconEntry(p: unknown, nstr: string, seen: unknown): unknown {
  if (((xaeProperListLenLoop(p, 0n) < 2n) || (!symbolp(head(p))) || (head(p) === null))) {
    return xaeRaise(("Type error: malformed trait constraint in " + nstr));
  } else {
    const raw = al_str(head(p));
    const low = stringDowncase(raw);
    if (((al_len(raw) === 0n) ||
      (stringFind(raw, "/", 0n) >= 0n) ||
      (al_at(raw, 0n) === 33n) ||
      al_truthy(xaeKnownTypeSymP(head(p))))) {
      return xaeRaise(("Type error: invalid type parameter " + raw + " in " + nstr));
    } else if (seen.has(low)) {
      return xaeRaise(("Type error: duplicate type parameter " + low + " in " + nstr));
    } else {
      return [low, xaeParseTconTraits(tail(p), nstr, low, new Map(), null)];
    }
  }
}

/**
 * Validates generic type parameters, `(a Trait ...)` trait constraints, `:where` constraints, and `!`-prefixed effect
 * parameters in a def/defun header, returning (values tparams eparams constraints where-constraints).
 */
export function xaeParseFnTparamsLoop(ps: unknown, nstr: unknown, seen: unknown, tpacc: unknown, epacc: unknown, cacc: unknown): unknown {
  if ((ps === null)) {
    return [reverse(tpacc), reverse(epacc), reverse(cacc), null];
  } else {
    const p = head(ps);
    if (pairp(p)) {
      const [clow, ctraits] = xaeParseTconEntry(p, nstr, seen);
      return xaeParseFnTparamsLoop(tail(ps), nstr, mapPut(seen, clow, true), cons(clow, tpacc), epacc, cons(cons(clow, ctraits), cacc));
    } else if ((!symbolp(p))) {
      return xaeRaise(("Type error: invalid type parameter " + al_str(p) + " in " + nstr));
    } else {
      const raw = al_str(p);
      const low = stringDowncase(raw);
      if (al_equal(low, ":where")) {
        const wc = xaeT15ParseWhereTail(tail(ps), nstr, seen);
        return [reverse(tpacc), reverse(epacc), reverse(cacc), wc];
      } else if (al_truthy(xaeT15KwSymP(low))) {
        return xaeRaise(("Type error: keyword " + low + " is not a type parameter"));
      } else if (((al_len(raw) === 0n) || (stringFind(raw, "/", 0n) >= 0n))) {
        return xaeRaise(("Type error: invalid type parameter " + raw + " in " + nstr));
      } else if ((al_at(raw, 0n) === 33n)) {
        const base = ((al_len(low) > 1n) ? al_sub(low, 1n, al_len(low)) : "");
        if (((al_len(base) === 0n) ||
          al_equal(base, "pure") ||
          al_equal(base, "unique") ||
          al_truthy(xaeCapNameValidP(base)) ||
          al_truthy(xaeTypeFbipBaseP(base)))) {
          return xaeRaise(("Type error: invalid effect parameter " + raw + " in " + nstr));
        } else if (seen.has(low)) {
          return xaeRaise(("Type error: duplicate effect parameter " + low + " in " + nstr));
        } else {
          return xaeParseFnTparamsLoop(tail(ps), nstr, mapPut(seen, low, true), tpacc, cons(low, epacc), cacc);
        }
      } else if (al_truthy(xaeKnownTypeSymP(p))) {
        return xaeRaise(("Type error: invalid type parameter " + raw + " in " + nstr));
      } else if (seen.has(low)) {
        return xaeRaise(("Type error: duplicate type parameter " + low + " in " + nstr));
      } else {
        return xaeParseFnTparamsLoop(tail(ps), nstr, mapPut(seen, low, true), cons(low, tpacc), epacc, cacc);
      }
    }
  }
}

/** Parses a struct or data type header (bare name or generic (Name T ...)) into #(name arity tparams). */
export function xaeParseTypeHdr(hdr: unknown, errpfx: unknown): unknown {
  if ((symbolp(hdr) && (!(hdr === null)))) {
    const raw = al_str(hdr);
    const _chk = xaeT15ChkDeclTypeName(raw, errpfx);
    return [stringDowncase(raw), 0n, null];
  } else if ((pairp(hdr) &&
    (xaeProperListLenLoop(hdr, 0n) >= 0n) &&
    symbolp(head(hdr)) &&
    (!(head(hdr) === null)))) {
    const raw = al_str(head(hdr));
    const _chk = xaeT15ChkDeclTypeName(raw, errpfx);
    const nstr = stringDowncase(raw);
    if ((!pairp(tail(hdr)))) {
      return xaeRaise(("Type error: generic " + nstr + " expects at least 1 type parameter"));
    } else {
      const tps = xaeParseTparamsLoop(tail(hdr), nstr, new Map(), null);
      return [nstr, xaeProperListLenLoop(tps, 0n), tps];
    }
  } else {
    return xaeRaise((errpfx + ": expected type name"));
  }
}

/** Extracts the function or type name symbol from a plain symbol or generic (Name T ...) header, or nil if invalid. */
export function xaeDefHdrName(hdr: unknown): unknown {
  if ((symbolp(hdr) && (!(hdr === null)))) {
    return hdr;
  } else if ((pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null)))) {
    return head(hdr);
  } else {
    return null;
  }
}

/**
 * Parses a def/def-/defun/defun-local header (name or (name tp1 (tp2 Trait ...) ... !e ... [:where ...])) into
 * #(name-sym tparams tpset eparams effset constraints where-constraints).
 */
export function xaeParseFnHdr(hdr: unknown): unknown {
  if ((symbolp(hdr) && (!(hdr === null)))) {
    return [hdr, null, new Map(), null, new Map(), null, null];
  } else if (pairp(hdr)) {
    if ((xaeProperListLenLoop(hdr, 0n) < 0n)) {
      return xaeRaise("Type error: malformed generic function header");
    } else if (((!symbolp(head(hdr))) || (head(hdr) === null))) {
      return xaeRaise("Type error: invalid generic function header");
    } else if ((!pairp(tail(hdr)))) {
      return xaeRaise(("Type error: generic " + stringDowncase(al_str(head(hdr))) + " expects at least 1 type parameter"));
    } else {
      const nstr = stringDowncase(al_str(head(hdr)));
      const [tps, eps, cns, wcons] = xaeParseFnTparamsLoop(tail(hdr), nstr, new Map(), null, null, null);
      const tpset = xaeTparamSet(tps, new Map());
      const cns2 = xaeT15MergeUnaryWcons(wcons, tpset, cns);
      return [head(hdr), tps, tpset, eps, xaeTparamSet(eps, new Map()), cns2, wcons];
    }
  } else {
    return xaeRaise("defun requires name, params, and body");
  }
}

