// [Alien pure view (ts) | 37 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** True when `pat` is a `(record ...)` pattern form. */
export function xaoT18RecPatP(pat: unknown): boolean {
  return (
    pairp(pat)
      ? (
        al_truthy(xaoProperListP(pat))
          ? (
            al_truthy(xaoNonNilSymP(head(pat)))
              ? al_equal(stringDowncase(al_str(head(pat))), "record")
              : null
          )
          : null
      )
      : null
  );
}

/** True when `pat` is a `(: ...)` type pattern form. */
export function xaoT18TyPatP(pat: unknown): boolean {
  return (
    pairp(pat)
      ? (
        al_truthy(xaoProperListP(pat))
          ? (al_truthy(xaoNonNilSymP(head(pat))) ? al_equal(stringDowncase(al_str(head(pat))), ":") : null)
          : null
      )
      : null
  );
}

/** True when `x` is the keyword symbol `:opt` (case-insensitive). */
export function xaoT18OptKwP(x: unknown): boolean {
  return (al_truthy(xaoNonNilSymP(x)) ? al_equal(stringDowncase(al_str(x)), ":opt") : null);
}

/** True when `x` is a keyword symbol (`:foo`, length >= 2). */
export function xaoT18KwSymP(x: unknown): boolean {
  return (
    al_truthy(xaoNonNilSymP(x))
      ? (() => {
        const s = al_str(x);
        return (al_bool((al_len(s) > 1n)) && al_bool((al_at(s, 0n) === 58n)));
      })()
      : null
  );
}

/** Extracts the bound variable symbol from a pun key `:host` -> `host`, or nil for `:_`/`:t`/`:nil`. */
export function xaoT18PunSym(k: unknown): unknown {
  if ((!al_truthy(xaoT18KwSymP(k)))) {
    return null;
  } else {
    const ks = al_str(k);
    const bstr = al_sub(ks, 1n, al_len(ks));
    const blow = stringDowncase(bstr);
    if ((al_equal(blow, "_") || al_equal(blow, "t") || al_equal(blow, "nil"))) {
      return null;
    } else {
      return stringToSymbol(bstr);
    }
  }
}

/** True when `x` is a valid non-nil, non-t, non-keyword variable symbol for binding forms. */
export function xaoT18ValidVarSymP(x: unknown): boolean {
  if (((!al_truthy(xaoNonNilSymP(x))) || al_eq(x, true))) {
    return null;
  } else {
    const s = stringDowncase(al_str(x));
    return (
      al_bool((!(al_equal(s, "nil")))) &&
      (al_bool((!(al_equal(s, "t")))) && al_bool((!al_truthy(xaoT18KwSymP(x)))))
    );
  }
}

/**
 * Collects bound variables from `(record fpat ... [&open])` args: puns, sub-pattern binders, and default binders
 * (never keys, `:opt`, `&open`, or default expressions).
 */
export function xaoT18CollectRecPatVars(args: unknown, acc: unknown): unknown {
  if ((!pairp(args))) {
    return acc;
  } else {
    const el = head(args);
    return xaoT18CollectRecPatVars(tail(args), (
      (pairp(el) && al_truthy(xaoProperListP(el)))
        ? (() => {
          const n = xaoProperListLen(el);
          if ((n === 1n)) {
            const bs = xaoT18PunSym(head(el));
            if ((bs === null)) {
              return acc;
            } else {
              return cons(bs, acc);
            }
          } else if (((n === 2n) && (!al_truthy(xaoT18OptKwP(head(tail(el))))))) {
            return xaoCollectMatchSubpatVars(head(tail(el)), acc);
          } else if (((n === 3n) && al_truthy(xaoT18OptKwP(head(tail(el)))))) {
            return xaoCollectMatchSubpatVars(nth(2n, el), acc);
          } else if (((n === 4n) && al_truthy(xaoT18OptKwP(head(tail(el)))) && al_truthy(xaoNonNilSymP(nth(2n, el))))) {
            const bx = nth(2n, el);
            const blow = stringDowncase(al_str(bx));
            if ((al_equal(blow, "_") || al_equal(blow, "t") || al_equal(blow, "nil"))) {
              return acc;
            } else {
              return cons(bx, acc);
            }
          } else {
            return acc;
          }
        })()
        : acc
    ));
  }
}

/** Collects every record default expression nested inside `pat`, skipping quoted data, types in `(: p T)`, and keys. */
export function xaoT18CollectPatDflts(pat: unknown, acc: unknown): unknown {
  if ((!(pairp(pat) && al_truthy(xaoProperListP(pat)) && al_truthy(xaoNonNilSymP(head(pat)))))) {
    return acc;
  } else if ((al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
    return acc;
  } else if (al_truthy(xaoT18TyPatP(pat))) {
    if ((pairp(tail(pat)) && pairp(tail(tail(pat))))) {
      return xaoT18CollectPatDflts(head(tail(pat)), acc);
    } else {
      return acc;
    }
  } else if (al_truthy(xaoT18RecPatP(pat))) {
    return xaoT18CollectRecDflts(tail(pat), acc);
  } else {
    return xaoT18CollectPatsDflts(tail(pat), acc);
  }
}

/** Helper collecting default expressions from record field patterns. */
// local
function xaoT18CollectRecDflts(args: unknown, acc: unknown): unknown {
  if ((!pairp(args))) {
    return acc;
  } else {
    const el = head(args);
    return xaoT18CollectRecDflts(tail(args), (
      (pairp(el) && al_truthy(xaoProperListP(el)))
        ? (() => {
          const n = xaoProperListLen(el);
          if (((n === 2n) && (!al_truthy(xaoT18OptKwP(head(tail(el))))))) {
            return xaoT18CollectPatDflts(head(tail(el)), acc);
          } else if (((n === 3n) && al_truthy(xaoT18OptKwP(head(tail(el)))))) {
            return xaoT18CollectPatDflts(nth(2n, el), acc);
          } else if (((n === 4n) && al_truthy(xaoT18OptKwP(head(tail(el)))))) {
            return cons(nth(3n, el), acc);
          } else {
            return acc;
          }
        })()
        : acc
    ));
  }
}

/** Helper collecting default expressions across a list of sub-patterns. */
// local
function xaoT18CollectPatsDflts(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else {
    return xaoT18CollectPatsDflts(tail(ps), xaoT18CollectPatDflts(head(ps), acc));
  }
}

/** Verifies every binding in a multi-binding `if-some`/`when-some` list has a valid variable symbol. */
// local
function xaoT18SomeBndsVarsOkP(bnds: unknown): boolean {
  if ((bnds === null)) {
    return true;
  } else {
    const b = head(bnds);
    const v = xaoBindVarSym(b);
    if (al_truthy(xaoT18ValidVarSymP(v))) {
      return xaoT18SomeBndsVarsOkP(tail(bnds));
    } else {
      return null;
    }
  }
}

/**
 * Parses `(if-some bnds then [else])` or `(when-some bnds body ...)` into
 * `#(is-single norm-bnds body-list has-else else-expr)`, or nil if malformed.
 */
export function xaoT18ParseSome(expr: unknown, tctx: unknown): unknown {
  if ((!(pairp(expr) && al_truthy(xaoProperListP(expr)) && al_truthy(xaoNonNilSymP(head(expr)))))) {
    return null;
  } else {
    const hd = head(expr);
    const isIf = al_eq(hd, sym("if-some"));
    const isWh = al_eq(hd, sym("when-some"));
    const args = tail(expr);
    const n = xaoProperListLen(args);
    if ((!(al_truthy(isIf) || al_truthy(isWh)))) {
      return null;
    } else if ((al_truthy(isIf) && ((n < 2n) || (n > 3n)))) {
      return null;
    } else if ((al_truthy(isWh) && (n < 2n))) {
      return null;
    } else {
      const bnds = head(args);
      if ((!(pairp(bnds) && al_truthy(xaoProperListP(bnds))))) {
        return null;
      } else {
        const nb = (symbolp(head(bnds)) ? (
          ((xaoProperListLen(bnds) === 2n) && al_truthy(xaoT18ValidVarSymP(head(bnds))))
            ? cons(true, [[head(bnds), head(tail(bnds))]])
            : null
        ) : (pairp(head(bnds)) ? (
          (al_truthy(xaoValidLetBindsWithP(bnds, null, tctx)) && al_truthy(xaoT18SomeBndsVarsOkP(bnds)))
            ? cons(null, bnds)
            : null
        ) : null));
        if ((nb === null)) {
          return null;
        } else if (al_truthy(isIf)) {
          return [head(nb), tail(nb), [head(tail(args))], al_bool((n === 3n)), ((n === 3n) ? nth(2n, args) : null)];
        } else {
          return [head(nb), tail(nb), tail(args), null, null];
        }
      }
    }
  }
}

/**
 * Parses `(if-match pat e then [else])` or `(when-match pat e body ...)` into
 * `#(pat e body-list has-else else-expr)`, or nil if malformed.
 */
export function xaoT18ParseIfmatch(expr: unknown): unknown {
  if ((!(pairp(expr) && al_truthy(xaoProperListP(expr)) && al_truthy(xaoNonNilSymP(head(expr)))))) {
    return null;
  } else {
    const hd = head(expr);
    const isIf = al_eq(hd, sym("if-match"));
    const isWh = al_eq(hd, sym("when-match"));
    const args = tail(expr);
    const n = xaoProperListLen(args);
    if ((!(al_truthy(isIf) || al_truthy(isWh)))) {
      return null;
    } else if ((al_truthy(isIf) && ((n < 3n) || (n > 4n)))) {
      return null;
    } else if ((al_truthy(isWh) && (n < 3n))) {
      return null;
    } else if (al_truthy(isIf)) {
      return [
        head(args),
        head(tail(args)),
        [nth(2n, args)],
        al_bool((n === 4n)),
        ((n === 4n) ? nth(3n, args) : null)
      ];
    } else {
      return [head(args), head(tail(args)), tail(tail(args)), null, null];
    }
  }
}

/** Pushes record default expressions from `pat` onto `xao-improper-loop`'s worklist at depth 0. */
export function xaoT18ImproperPushPat(pat: unknown, stk: unknown): unknown {
  return xaoImproperPush(xaoT18CollectPatDflts(pat, null), 0n, stk);
}

/** Validates `->>` steps inside record pattern default expressions of `pat`. */
export function xaoT18CheckThreadPat(pat: unknown, macros: unknown): unknown {
  return xaoCheckThreadList(xaoT18CollectPatDflts(pat, null), macros);
}

/** Validates `->>` steps across `if-some`/`when-some` initializers and branch bodies. */
export function xaoT18CheckThreadSome(args: unknown, macros: unknown): unknown {
  if ((!(pairp(args) && pairp(tail(args))))) {
    return null;
  } else {
    const bnds = head(args);
    const err = ((!(pairp(bnds) && al_truthy(xaoProperListP(bnds)))) ? null : (symbolp(head(bnds)) ? (pairp(tail(bnds)) ? xaoCheckThreadExpr(head(tail(bnds)), macros) : null) : xaoCheckThreadBnds(bnds, macros)));
    if ((err === null)) {
      return xaoCheckThreadList(tail(args), macros);
    } else {
      return err;
    }
  }
}

/** Validates `->>` steps across `if-match`/`when-match` scrutinee, pattern defaults, and branch bodies. */
export function xaoT18CheckThreadIfmatch(args: unknown, macros: unknown): unknown {
  if ((!(pairp(args) && pairp(tail(args))))) {
    return null;
  } else {
    const e0 = xaoT18CheckThreadPat(head(args), macros);
    if ((!(e0 === null))) {
      return e0;
    } else {
      const e1 = xaoCheckThreadExpr(head(tail(args)), macros);
      if ((e1 === null)) {
        return xaoCheckThreadList(tail(tail(args)), macros);
      } else {
        return e1;
      }
    }
  }
}

/** Pushes record defaults inside `pat` paired with enclosing `sh` onto the purity worklist. */
export function xaoT18PushPatDfltsSh(pat: unknown, sh: unknown, stk: unknown): unknown {
  return xaoPushExprsSh(xaoT18CollectPatDflts(pat, null), sh, stk);
}

/** Purity worklist expansion for `if-some`/`when-some` (sequential binders over then/body; enclosing `sh` for else). */
export function xaoT18PushSomeSh(expr: unknown, sh: unknown, rem: unknown, tctx: unknown): unknown {
  const sp = xaoT18ParseSome(expr, tctx);
  if ((sp === null)) {
    return null;
  } else {
    const __th_1 = (al_truthy(al_at(sp, 3n)) ? cons(cons(al_at(sp, 4n), sh), rem) : rem);
    const __th_2 = xaoPushLetstarSh(al_at(sp, 1n), sh, al_at(sp, 2n), __th_1);
    return cons(true, __th_2);
  }
}

/** Purity worklist expansion for `if-match`/`when-match` (pat binders over then/body; enclosing `sh` for e, defaults, else). */
export function xaoT18PushIfmatchSh(expr: unknown, sh: unknown, rem: unknown): unknown {
  const sp = xaoT18ParseIfmatch(expr);
  if ((sp === null)) {
    return null;
  } else {
    const pat = al_at(sp, 0n);
    const pvars = xaoCollectMatchPatVars(pat, null);
    const csh = xaoShadowAddSyms(pvars, sh);
    const __th_1 = (al_truthy(al_at(sp, 3n)) ? cons(cons(al_at(sp, 4n), sh), rem) : rem);
    const __th_2 = xaoPushExprsSh(al_at(sp, 2n), csh, __th_1);
    const __th_3 = xaoT18PushPatDfltsSh(pat, sh, __th_2);
    const __th_4 = cons(cons(al_at(sp, 1n), sh), __th_3);
    return cons(true, __th_4);
  }
}

/**
 * Walks a `(record ...)` pattern in `xao-pat-walk`: puns and default binders taint as `'num`; sub-patterns walk with
 * unknown field type (fail-closed); keys and default expressions are never binders.
 */
export function xaoT18PatWalkRec(args: unknown, ctors: unknown, aliases: unknown, acc: unknown): unknown {
  if ((!pairp(args))) {
    return acc;
  } else {
    const el = head(args);
    return xaoT18PatWalkRec(tail(args), ctors, aliases, (
      (pairp(el) && al_truthy(xaoProperListP(el)))
        ? (() => {
          const n = xaoProperListLen(el);
          if ((n === 1n)) {
            const bs = xaoT18PunSym(head(el));
            if ((bs === null)) {
              return acc;
            } else {
              return xaoPatAccPut(acc, bs, sym("num"));
            }
          } else if (((n === 2n) && (!al_truthy(xaoT18OptKwP(head(tail(el))))))) {
            return xaoPatWalk(head(tail(el)), null, null, null, null, ctors, aliases, acc);
          } else if (((n === 3n) && al_truthy(xaoT18OptKwP(head(tail(el)))))) {
            return xaoPatWalk(nth(2n, el), null, null, null, null, ctors, aliases, acc);
          } else if (((n === 4n) && al_truthy(xaoT18OptKwP(head(tail(el)))) && al_truthy(xaoNonNilSymP(nth(2n, el))))) {
            const bx = nth(2n, el);
            const blow = stringDowncase(al_str(bx));
            if ((al_equal(blow, "_") || al_equal(blow, "t") || al_equal(blow, "nil"))) {
              return acc;
            } else {
              return xaoPatAccPut(acc, bx, sym("num"));
            }
          } else {
            return acc;
          }
        })()
        : acc
    ));
  }
}

/** Walks a `(: p T)` pattern in `xao-pat-walk`: only `p` is walked (under type `T`); `T` is never a binder. */
export function xaoT18PatWalkTy(args: unknown, ctors: unknown, aliases: unknown, acc: unknown): unknown {
  if ((pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null))) {
    return xaoPatWalk(head(args), head(tail(args)), aliases, null, null, ctors, aliases, acc);
  } else {
    return acc;
  }
}

/** Pushes record defaults inside `pat` paired with enclosing `iv0` onto the taint worklist. */
export function xaoT18TaintPushPatDflts(pat: unknown, iv0: unknown, stk: unknown): unknown {
  return xaoTaintPushList(xaoT18CollectPatDflts(pat, null), iv0, stk);
}

/** Pushes `if-some`/`when-some` initializers, then/body, and optional else onto the taint worklist. */
export function xaoT18TaintPushSome(e: unknown, shadow: unknown, iv: unknown, tctx: unknown, rem: unknown): unknown {
  const sp = xaoT18ParseSome(e, tctx);
  if ((sp === null)) {
    return cons(cons(head(e), iv), cons(cons(tail(e), iv), rem));
  } else {
    const bnds = al_at(sp, 1n);
    const body = al_at(sp, 2n);
    const allEs = (al_truthy(al_at(sp, 3n)) ? cons(al_at(sp, 4n), body) : body);
    const muts = xaoCollectSetqVarsList(allEs, xaoBindsRhsSetqSyms(bnds, null));
    const iv0 = xaoIntvarsDelMutSyms(muts, iv);
    const stk0 = (al_truthy(al_at(sp, 3n)) ? cons(cons(al_at(sp, 4n), iv0), rem) : rem);
    return xaoTaintPushLetstar(bnds, body, shadow, iv0, muts, tctx, stk0);
  }
}

/** Pushes `if-match`/`when-match` scrutinee, defaults, then/body, and optional else onto the taint worklist. */
export function xaoT18TaintPushIfmatch(e: unknown, shadow: unknown, iv: unknown, tctx: unknown, rem: unknown): unknown {
  const sp = xaoT18ParseIfmatch(e);
  if ((sp === null)) {
    return cons(cons(head(e), iv), cons(cons(tail(e), iv), rem));
  } else {
    const pat = al_at(sp, 0n);
    const scrut = al_at(sp, 1n);
    const scrutK = xaoScrutineePvarKindCtx(scrut, xaoExprMayBeNonIntCtxP(scrut, shadow, iv, tctx), shadow, iv, tctx);
    const iv0 = xaoIntvarsDelMutSyms(xaoCollectSetqVars(scrut, null), iv);
    const civ = xaoMatchClauseIv(pat, scrut, scrutK, shadow, iv0, tctx);
    const __th_1 = (al_truthy(al_at(sp, 3n)) ? cons(cons(al_at(sp, 4n), iv0), rem) : rem);
    const __th_2 = xaoTaintPushList(al_at(sp, 2n), civ, __th_1);
    const __th_3 = xaoT18TaintPushPatDflts(pat, iv0, __th_2);
    return cons(cons(scrut, iv), __th_3);
  }
}

/** Non-int branch push for `if-some`/`when-some` (`when-some` and 2-arg `if-some` may return nil, hence non-int). */
export function xaoT18NiPushSome(e: unknown, sh: unknown, iv: unknown, tctx: unknown, rem: unknown): unknown {
  const sp = xaoT18ParseSome(e, tctx);
  if (((sp === null) || (!(al_truthy(al_at(sp, 3n)))))) {
    return cons(null, null);
  } else {
    const bnds = al_at(sp, 1n);
    const thenE = head(al_at(sp, 2n));
    const elseE = al_at(sp, 4n);
    const muts = xaoCollectSetqVarsList([thenE, elseE], xaoBindsRhsSetqSyms(bnds, null));
    const iv0 = xaoIntvarsDelMutSyms(muts, iv);
    const [bsh, biv] = xaoLetstarFinalEnvsCtx(bnds, sh, iv0, muts, tctx);
    return cons(true, cons([thenE, bsh, biv], cons([elseE, sh, iv0], rem)));
  }
}

/** Non-int branch push for `if-match`/`when-match` (`when-match` and 3-arg `if-match` may return nil, hence non-int). */
export function xaoT18NiPushIfmatch(e: unknown, sh: unknown, iv: unknown, tctx: unknown, rem: unknown): unknown {
  const sp = xaoT18ParseIfmatch(e);
  if (((sp === null) || (!(al_truthy(al_at(sp, 3n)))))) {
    return cons(null, null);
  } else {
    const pat = al_at(sp, 0n);
    const scrut = al_at(sp, 1n);
    const thenE = head(al_at(sp, 2n));
    const elseE = al_at(sp, 4n);
    const scrutK = xaoScrutineePvarKindCtx(scrut, xaoExprMayBeNonIntCtxP(scrut, sh, iv, tctx), sh, iv, tctx);
    const iv0 = xaoIntvarsDelMutSyms(xaoCollectSetqVars(scrut, null), iv);
    const pvars = xaoCollectMatchPatVars(pat, null);
    const csh = xaoShadowAddSyms(pvars, sh);
    const civ = xaoMatchClauseIv(pat, scrut, scrutK, sh, iv0, tctx);
    return cons(true, cons([thenE, csh, civ], cons([elseE, sh, iv0], rem)));
  }
}

/** Depth-bounded pattern default optimizer (capped at depth 256 so hostile deep patterns stay untouched without stack overflow). */
export function xaoT18OptPatD(pat: unknown, laws: unknown, maxIters: bigint, nodeCap: bigint, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: boolean, epset: unknown, depth: bigint): unknown {
  if ((depth >= 256n)) {
    return [pat, true, null, null];
  } else if ((!(pairp(pat) && al_truthy(xaoProperListP(pat)) && al_truthy(xaoNonNilSymP(head(pat)))))) {
    return [pat, true, null, null];
  } else if ((al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
    return [pat, true, null, null];
  } else if (al_truthy(xaoT18TyPatP(pat))) {
    if ((pairp(tail(pat)) && pairp(tail(tail(pat))))) {
      const [op, ok, chg, certs] = xaoT18OptPatD(head(tail(pat)), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, al_wrap((depth + 1n)));
      return [(al_truthy(chg) ? cons(head(pat), cons(op, tail(tail(pat)))) : pat), ok, chg, certs];
    } else {
      return [pat, true, null, null];
    }
  } else if (al_truthy(xaoT18RecPatP(pat))) {
    const [oflds, ok, chg, certs] = xaoT18OptRecFields(tail(pat), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, al_wrap((depth + 1n)), null, null, true, null);
    return [(al_truthy(chg) ? cons(head(pat), oflds) : pat), ok, chg, certs];
  } else {
    const [osubs, ok, chg, certs] = xaoT18OptPatList(tail(pat), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, al_wrap((depth + 1n)), null, null, true, null);
    return [(al_truthy(chg) ? cons(head(pat), osubs) : pat), ok, chg, certs];
  }
}

/**
 * Optimizes ONLY default expressions `dflt` inside `(:k :opt x dflt)` anywhere in `pat`, using the enclosing
 * `shadow` and `int-vars`; never rewrites inside `T` of `(: p T)`, record keys, or binders.
 */
export function xaoT18OptPat(pat: unknown, laws: unknown, maxIters: bigint, nodeCap: bigint, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: boolean, epset: unknown): unknown {
  return xaoT18OptPatD(pat, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, 0n);
}

/** Helper optimizing default expressions and nested sub-patterns across `(record ...)` field patterns. */
// local
function xaoT18OptRecFields(xs: unknown, laws: unknown, maxIters: bigint, nodeCap: bigint, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: boolean, epset: unknown, depth: bigint, acc: unknown, certs: unknown, allOk: boolean, anyChg: boolean): unknown {
  if ((xs === null)) {
    return [reverse(acc), allOk, anyChg, certs];
  } else {
    const el = head(xs);
    const [nel, ok, chg, lcerts] = (
  (pairp(el) && al_truthy(xaoProperListP(el)))
    ? (() => {
      const n = xaoProperListLen(el);
      if (((n === 2n) && (!al_truthy(xaoT18OptKwP(head(tail(el))))))) {
        const [op, ok1, chg1, cs1] = xaoT18OptPatD(head(tail(el)), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth);
        return [(al_truthy(chg1) ? [head(el), op] : el), ok1, chg1, cs1];
      } else if (((n === 3n) && al_truthy(xaoT18OptKwP(head(tail(el)))))) {
        const [op, ok1, chg1, cs1] = xaoT18OptPatD(nth(2n, el), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth);
        return [(al_truthy(chg1) ? [head(el), head(tail(el)), op] : el), ok1, chg1, cs1];
      } else if (((n === 4n) && al_truthy(xaoT18OptKwP(head(tail(el)))))) {
        const [od, _ds, ok1, chg1, pc1] = xaoOptimizeExprRecD(
      nth(3n, el),
      laws,
      maxIters,
      nodeCap,
      impureFns,
      shadow,
      intVars,
      hasSetq,
      epset,
      depth
    );
        return [(al_truthy(chg1) ? [head(el), head(tail(el)), nth(2n, el), od] : el), ok1, chg1, (al_truthy(chg1) ? [pc1] : null)];
      } else {
        return [el, true, null, null];
      }
    })()
    : [el, true, null, null]
);
    return xaoT18OptRecFields(tail(xs), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth, cons(nel, acc), xaoAppendFast(lcerts, certs), (al_truthy(allOk) ? ok : null), (al_truthy(anyChg) ? anyChg : chg));
  }
}

/** Helper mapping `xao-t18-opt-pat-d` across sub-patterns of a compound pattern. */
// local
function xaoT18OptPatList(xs: unknown, laws: unknown, maxIters: bigint, nodeCap: bigint, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: boolean, epset: unknown, depth: bigint, acc: unknown, certs: unknown, allOk: boolean, anyChg: boolean): unknown {
  if ((xs === null)) {
    return [reverse(acc), allOk, anyChg, certs];
  } else {
    const [op, ok, chg, lcerts] = xaoT18OptPatD(head(xs), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth);
    return xaoT18OptPatList(tail(xs), laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth, cons(op, acc), xaoAppendFast(lcerts, certs), (al_truthy(allOk) ? ok : null), (al_truthy(anyChg) ? anyChg : chg));
  }
}

/** Optimizes `(if-some bnds then [else])` or `(when-some bnds body ...)` with sequential binder scoping. */
export function xaoT18OptSome(hd: unknown, expr: unknown, laws: unknown, maxIters: bigint, nodeCap: bigint, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: boolean, epset: unknown, depth: bigint): unknown {
  const sp = xaoT18ParseSome(expr, epset);
  if ((sp === null)) {
    return [expr, null, true, null, null];
  } else {
    const isSingle = al_at(sp, 0n);
    const bnds = al_at(sp, 1n);
    const body = al_at(sp, 2n);
    const hasElse = al_at(sp, 3n);
    const elseE = al_at(sp, 4n);
    const allEs = (al_truthy(hasElse) ? cons(elseE, body) : body);
    const muts = (al_truthy(hasSetq) ? xaoCollectSetqVarsList(allEs, xaoBindsRhsSetqSyms(bnds, null)) : null);
    const iv0 = ((muts === null) ? intVars : xaoIntvarsDelMutSyms(muts, intVars));
    const [obnds, bsh, biv, binfo] = xaoOptLetstarBindings(
  bnds,
  laws,
  maxIters,
  nodeCap,
  impureFns,
  shadow,
  iv0,
  hasSetq,
  epset,
  muts,
  depth,
  null,
  null,
  true,
  null
);
    const ok1 = al_at(binfo, 0n);
    const chg1 = al_at(binfo, 1n);
    const bcerts = al_at(binfo, 2n);
    const [obody, ok2, chg2, bodyCerts] = xaoOptExprListD(
  body,
  laws,
  maxIters,
  nodeCap,
  impureFns,
  bsh,
  biv,
  hasSetq,
  epset,
  depth,
  null,
  null,
  true,
  null
);
    const [oelse, ok3, chg3, ecert] = (
  al_truthy(hasElse)
    ? (() => {
      const [oe, _es, okc, chgc, epc] = xaoOptimizeExprRecD(elseE, laws, maxIters, nodeCap, impureFns, shadow, iv0, hasSetq, epset, depth);
      return [oe, okc, chgc, [epc]];
    })()
    : [null, true, null, null]
);
    const anyc = (al_truthy(chg1) ? chg1 : (al_truthy(chg2) ? chg2 : chg3));
    const rbnds = (al_truthy(isSingle) ? head(obnds) : obnds);
    const tail_2 = (al_truthy(hasElse) ? [head(obody), oelse] : obody);
    const out = (al_truthy(anyc) ? cons(hd, cons(rbnds, tail_2)) : expr);
    const certs = xaoAppendFast(xaoBcertsPcerts(bcerts, null), xaoAppendFast(bodyCerts, ecert));
    return [out, null, (al_truthy(ok1) ? (al_truthy(ok2) ? ok3 : null) : null), anyc, (al_truthy(anyc) ? [sym("opaque"), certs] : null)];
  }
}

/** Optimizes `(if-match pat e then [else])` or `(when-match pat e body ...)` with pattern scoping over then/body only. */
export function xaoT18OptIfmatch(hd: unknown, expr: unknown, laws: unknown, maxIters: bigint, nodeCap: bigint, impureFns: unknown, shadow: unknown, intVars: unknown, hasSetq: boolean, epset: unknown, depth: bigint): unknown {
  const sp = xaoT18ParseIfmatch(expr);
  if ((sp === null)) {
    return [expr, null, true, null, null];
  } else {
    const pat = al_at(sp, 0n);
    const scrut = al_at(sp, 1n);
    const body = al_at(sp, 2n);
    const hasElse = al_at(sp, 3n);
    const elseE = al_at(sp, 4n);
    const [oscrut, _ss, ok0, chg0, spc] = xaoOptimizeExprRecD(
  scrut,
  laws,
  maxIters,
  nodeCap,
  impureFns,
  shadow,
  intVars,
  hasSetq,
  epset,
  depth
);
    const scrutK = xaoScrutineePvarKindCtx(
      scrut,
      xaoExprMayBeNonIntCtxP(scrut, shadow, intVars, epset),
      shadow,
      intVars,
      epset
    );
    const iv0 = xaoDropSetqIv(scrut, hasSetq, intVars);
    const [opat, ok1, chg1, pcerts] = xaoT18OptPatD(pat, laws, maxIters, nodeCap, impureFns, shadow, iv0, hasSetq, epset, depth);
    const iv1 = xaoDropSetqIvList(xaoT18CollectPatDflts(pat, null), hasSetq, iv0);
    const pvars = xaoCollectMatchPatVars(pat, null);
    const csh = xaoShadowAddSyms(pvars, shadow);
    const civ = xaoMatchClauseIv(pat, scrut, scrutK, shadow, iv1, epset);
    const [obody, ok2, chg2, bcerts] = xaoOptExprListD(
  body,
  laws,
  maxIters,
  nodeCap,
  impureFns,
  csh,
  civ,
  hasSetq,
  epset,
  depth,
  null,
  null,
  true,
  null
);
    const [oelse, ok3, chg3, ecert] = (
  al_truthy(hasElse)
    ? (() => {
      const [oe, _es, okc, chgc, epc] = xaoOptimizeExprRecD(elseE, laws, maxIters, nodeCap, impureFns, shadow, iv0, hasSetq, epset, depth);
      return [oe, okc, chgc, [epc]];
    })()
    : [null, true, null, null]
);
    const anyc = (al_truthy(chg0) ? chg0 : (al_truthy(chg1) ? chg1 : (al_truthy(chg2) ? chg2 : chg3)));
    const tail_2 = (al_truthy(hasElse) ? [head(obody), oelse] : obody);
    const out = (al_truthy(anyc) ? cons(hd, cons(opat, cons(oscrut, tail_2))) : expr);
    const certs = cons(spc, xaoAppendFast(pcerts, xaoAppendFast(bcerts, ecert)));
    return [out, null, (al_truthy(ok0) ? (al_truthy(ok1) ? (al_truthy(ok2) ? ok3 : null) : null) : null), anyc, (al_truthy(anyc) ? [sym("opaque"), certs] : null)];
  }
}

/** Verifies that two patterns `p1` and `p2` differ ONLY in one record default expression, justified in enclosing `shadow`/`int-vars`. */
export function xaoT18VstepPat(p1: unknown, p2: unknown, ruleName: unknown, dir: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, tctx: unknown): boolean {
  if (al_equal(p1, p2)) {
    return null;
  } else if ((!(pairp(p1) &&
    pairp(p2) &&
    al_truthy(xaoProperListP(p1)) &&
    al_truthy(xaoProperListP(p2)) &&
    al_truthy(xaoNonNilSymP(head(p1))) &&
    al_eq(head(p1), head(p2)) &&
    al_truthy(xaoListLenEq(p1, xaoProperListLen(p2)))))) {
    return null;
  } else if ((al_eq(head(p1), sym("quote")) || al_eq(head(p1), sym("__xa_vec_lit")))) {
    return null;
  } else if (al_truthy(xaoT18TyPatP(p1))) {
    return (
      al_truthy(xaoListLenEq(p1, 3n))
        ? (
          al_equal(nth(2n, p1), nth(2n, p2))
            ? xaoT18VstepPat(head(tail(p1)), head(tail(p2)), ruleName, dir, lawMap, impureFns, shadow, intVars, tctx)
            : null
        )
        : null
    );
  } else if (al_truthy(xaoT18RecPatP(p1))) {
    const d = xaoFindSingleDiffLoop(tail(p1), tail(p2), null);
    return (
      (!(d === null))
        ? xaoT18VstepRecField(head(tail(d)), tail(tail(d)), ruleName, dir, lawMap, impureFns, shadow, intVars, tctx)
        : null
    );
  } else {
    const d = xaoFindSingleDiffLoop(tail(p1), tail(p2), null);
    return (
      (!(d === null))
        ? xaoT18VstepPat(head(tail(d)), tail(tail(d)), ruleName, dir, lawMap, impureFns, shadow, intVars, tctx)
        : null
    );
  }
}

/**
 * Verifies a single-field difference in a `(record ...)` pattern: only sub-patterns or the default expression may differ
 * (keys, `:opt`, and binders must match verbatim).
 */
// local
function xaoT18VstepRecField(f1: unknown, f2: unknown, ruleName: unknown, dir: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, tctx: unknown): boolean {
  if ((!(pairp(f1) &&
    pairp(f2) &&
    al_truthy(xaoProperListP(f1)) &&
    al_truthy(xaoProperListP(f2)) &&
    al_truthy(xaoListLenEq(f1, xaoProperListLen(f2))) &&
    al_equal(head(f1), head(f2))))) {
    return null;
  } else {
    const n = xaoProperListLen(f1);
    if (((n === 2n) && (!al_truthy(xaoT18OptKwP(head(tail(f1))))))) {
      return xaoT18VstepPat(head(tail(f1)), head(tail(f2)), ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
    } else if (((n === 3n) &&
      al_truthy(xaoT18OptKwP(head(tail(f1)))) &&
      al_equal(head(tail(f1)), head(tail(f2))))) {
      return xaoT18VstepPat(nth(2n, f1), nth(2n, f2), ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
    } else if (((n === 4n) &&
      al_truthy(xaoT18OptKwP(head(tail(f1)))) &&
      al_equal(head(tail(f1)), head(tail(f2))) &&
      al_equal(nth(2n, f1), nth(2n, f2)))) {
      return xaoVerifyOneStepCtxEff(
        nth(3n, f1),
        nth(3n, f2),
        ruleName,
        dir,
        lawMap,
        impureFns,
        shadow,
        intVars,
        tctx
      );
    } else {
      return null;
    }
  }
}

/** Congruence step verifier for `if-some` and `when-some` (bindings sequentially, then/body under final envs, else under enclosing envs). */
export function xaoT18VstepSome(hd: unknown, from: unknown, to_2: unknown, ruleName: unknown, dir: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, tctx: unknown): boolean {
  const sp1 = xaoT18ParseSome(from, tctx);
  const sp2 = xaoT18ParseSome(to_2, tctx);
  if (((sp1 === null) ||
    (sp2 === null) ||
    (!(al_eq(al_at(sp1, 0n), al_at(sp2, 0n)))) ||
    (!(al_eq(al_at(sp1, 3n), al_at(sp2, 3n)))))) {
    return null;
  } else {
    const b1 = al_at(sp1, 1n);
    const b2 = al_at(sp2, 1n);
    const bd1 = al_at(sp1, 2n);
    const bd2 = al_at(sp2, 2n);
    const hasElse = al_at(sp1, 3n);
    const el1 = al_at(sp1, 4n);
    const el2 = al_at(sp2, 4n);
    const allEs = (al_truthy(hasElse) ? cons(el1, bd1) : bd1);
    const muts = xaoCollectSetqVarsList(allEs, xaoBindsRhsSetqSyms(b1, null));
    const iv0 = xaoIntvarsDelMutSyms(muts, intVars);
    if ((al_equal(b1, b2) && al_equal(bd1, bd2) && al_truthy(hasElse))) {
      return xaoVerifyOneStepCtxEff(el1, el2, ruleName, dir, lawMap, impureFns, shadow, iv0, tctx);
    } else if ((al_equal(b1, b2) && al_equal(el1, el2))) {
      const [bsh, biv] = xaoLetstarFinalEnvsCtx(b1, shadow, iv0, muts, tctx);
      const d = xaoFindSingleDiffPrefix(bd1, bd2, biv, null);
      return (
        (!(d === null))
          ? (() => {
            const rec = tail(d);
            return xaoVerifyOneStepCtxEff(
              al_at(rec, 0n),
              al_at(rec, 1n),
              ruleName,
              dir,
              lawMap,
              impureFns,
              bsh,
              al_at(rec, 2n),
              tctx
            );
          })()
          : null
      );
    } else if ((al_equal(bd1, bd2) && al_equal(el1, el2))) {
      const d = xaoFindLetstarBindDiffCtx(b1, b2, shadow, iv0, muts, null, tctx);
      return (
        (!(d === null))
          ? (() => {
            const rec = tail(d);
            return xaoVerifyOneStepCtxEff(
              al_at(rec, 0n),
              al_at(rec, 1n),
              ruleName,
              dir,
              lawMap,
              impureFns,
              al_at(rec, 2n),
              al_at(rec, 3n),
              tctx
            );
          })()
          : null
      );
    } else {
      return null;
    }
  }
}

/** Congruence step verifier for `if-match` and `when-match`. */
export function xaoT18VstepIfmatch(hd: unknown, from: unknown, to_2: unknown, ruleName: unknown, dir: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, tctx: unknown): boolean {
  const sp1 = xaoT18ParseIfmatch(from);
  const sp2 = xaoT18ParseIfmatch(to_2);
  if (((sp1 === null) || (sp2 === null) || (!(al_eq(al_at(sp1, 3n), al_at(sp2, 3n)))))) {
    return null;
  } else {
    const p1 = al_at(sp1, 0n);
    const p2 = al_at(sp2, 0n);
    const s1 = al_at(sp1, 1n);
    const s2 = al_at(sp2, 1n);
    const bd1 = al_at(sp1, 2n);
    const bd2 = al_at(sp2, 2n);
    const hasElse = al_at(sp1, 3n);
    const el1 = al_at(sp1, 4n);
    const el2 = al_at(sp2, 4n);
    const iv0 = xaoIntvarsDelMutSyms(xaoCollectSetqVars(s1, null), intVars);
    if ((al_equal(p1, p2) && al_equal(bd1, bd2) && al_equal(el1, el2))) {
      return xaoVerifyOneStepCtxEff(s1, s2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
    } else if ((al_equal(s1, s2) && al_equal(bd1, bd2) && al_equal(el1, el2))) {
      return xaoT18VstepPat(p1, p2, ruleName, dir, lawMap, impureFns, shadow, iv0, tctx);
    } else if ((al_equal(p1, p2) && al_equal(s1, s2) && al_equal(bd1, bd2) && al_truthy(hasElse))) {
      return xaoVerifyOneStepCtxEff(el1, el2, ruleName, dir, lawMap, impureFns, shadow, iv0, tctx);
    } else if ((al_equal(p1, p2) && al_equal(s1, s2) && al_equal(el1, el2))) {
      const pvars = xaoCollectMatchPatVars(p1, null);
      const csh = xaoShadowAddSyms(pvars, shadow);
      const iv1 = xaoIntvarsDelMutSyms(xaoCollectSetqVarsList(xaoT18CollectPatDflts(p1, null), null), iv0);
      const scrutK = xaoScrutineePvarKindCtx(
        s1,
        xaoExprMayBeNonIntCtxP(s1, shadow, intVars, tctx),
        shadow,
        intVars,
        tctx
      );
      const civ = xaoMatchClauseIv(p1, s1, scrutK, shadow, iv1, tctx);
      const d = xaoFindSingleDiffPrefix(bd1, bd2, civ, null);
      return (
        (!(d === null))
          ? (() => {
            const rec = tail(d);
            return xaoVerifyOneStepCtxEff(
              al_at(rec, 0n),
              al_at(rec, 1n),
              ruleName,
              dir,
              lawMap,
              impureFns,
              csh,
              al_at(rec, 2n),
              tctx
            );
          })()
          : null
      );
    } else {
      return null;
    }
  }
}

