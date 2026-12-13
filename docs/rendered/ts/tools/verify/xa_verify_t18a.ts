// [Alien pure view (ts) | 146 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Lowercased name of a non-nil symbol, or "" for anything else. */
// local
function xanT18aNm(x: unknown): string {
  if ((symbolp(x) && (!(x === null)))) {
    return stringDowncase(al_str(x));
  } else {
    return "";
  }
}

/** True for one of the four reserved optional-binding form names. */
export function xanT18aBformP(x: unknown): boolean {
  const s = xanT18aNm(x);
  return (
    al_equal(s, "if-some") ||
    (al_equal(s, "when-some") || (al_equal(s, "if-match") || al_equal(s, "when-match")))
  );
}

/** A bindable variable of a binding form: a name symbol that is not a keyword. */
// local
function xanT18aVarP(x: unknown): boolean {
  return (al_truthy(xanNameSymP(x)) ? al_bool((!al_truthy(xanT15KwP(x)))) : null);
}

/** Shallow scan for a symbol spelling the reserved `__xt18a_` prefix; quoted data is skipped. */
// local
function xanT18aFindRes(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (pairp(head(stk))) {
    if (al_eq(head(head(stk)), sym("quote"))) {
      return xanT18aFindRes(tail(stk));
    } else {
      return xanT18aFindRes(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
    }
  } else if (al_truthy(xanStrContainsP(xanT18aNm(head(stk)), "__xt18a_"))) {
    return head(stk);
  } else {
    return xanT18aFindRes(tail(stk));
  }
}

/** Fast path: does the program spell any Wave-T18A head (`record`, `:` or a binding form) outside quoted data? */
// local
function xanT18aPresentP(stk: unknown): boolean {
  if ((stk === null)) {
    return null;
  } else if (pairp(head(stk))) {
    if (al_eq(head(head(stk)), sym("quote"))) {
      return xanT18aPresentP(tail(stk));
    } else {
      return xanT18aPresentP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
    }
  } else if (al_truthy((() => {
    const s = xanT18aNm(head(stk));
    return (al_equal(s, "record") ? true : (al_equal(s, ":") ? true : xanT18aBformP(head(stk))));
  })())) {
    return true;
  } else {
    return xanT18aPresentP(tail(stk));
  }
}

/** Wave-T18A pre-pass entry: reject reserved spellings, then validate and lower every form. */
export function xanT18aDesugar(forms: unknown): unknown {
  const rs = xanT18aFindRes([forms]);
  if ((!(rs === null))) {
    return cons(null, ("Reserved verifier name is not allowed in source: " + al_str(rs)));
  } else if ((!al_truthy(xanT18aPresentP([forms])))) {
    return cons(true, xanT18aAdtPass(forms, xanT18aVariants(forms, new Map())));
  } else {
    return xanLetOk(
      (fs(xanT18aDxList(forms, 0n, null)))(),
      cons(true, xanT18aAdtPass(fs, xanT18aVariants(fs, new Map())))
    );
  }
}

/** Rewrite every element of a list at gensym depth `d`. */
// local
function xanT18aDxList(xs: unknown, d: bigint, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return cons(true, xanAppendFast(reverse(acc), xs));
  } else {
    return xanLetOk((e(xanT18aDx(head(xs), d)))(), xanT18aDxList(tail(xs), d, cons(e, acc)));
  }
}

/** Name a definition form binds, or nil. */
// local
function xanT18aDefName(e: unknown): unknown {
  if ((!pairp(tail(e)))) {
    return null;
  } else if (pairp(head(tail(e)))) {
    return head(head(tail(e)));
  } else {
    return head(tail(e));
  }
}

/** Rewrite one expression: binding forms are lowered, `match` arms re-encoded, `case` datums and quoted data kept. */
// local
function xanT18aDx(e: unknown, d: bigint): unknown {
  if ((!(pairp(e) && al_truthy(xanProperListP(e))))) {
    return cons(true, e);
  } else if (al_eq(head(e), sym("quote"))) {
    return cons(true, e);
  } else if (al_truthy(xanT18aBformP(head(e)))) {
    return xanLetOk((lo(xanT18aLowerBform(e, d)))(), xanT18aDx(lo, al_wrap((d + 1n))));
  } else if (((al_truthy(xanDefHeadP(head(e))) || al_eq(head(e), sym("defmacro"))) &&
    al_truthy(xanT18aBformP(xanT18aDefName(e))))) {
    return cons(null, ("Cannot redefine builtin/special op '" + xanT18aNm(xanT18aDefName(e)) + "'"));
  } else if (al_eq(head(e), sym("match"))) {
    return xanT18aDxMatch(e, d);
  } else if ((al_eq(head(e), sym("case")) && pairp(tail(e)))) {
    return xanLetOk(
      (k(xanT18aDx(head(tail(e)), d)))(cls(xanT18aDxCase(tail(tail(e)), d, null))),
      cons(true, cons(sym("case"), cons(k, cls)))
    );
  } else if (al_eq(head(e), sym("->>"))) {
    const bad = xanT18aBadStep(tail(e));
    if ((bad === null)) {
      return xanT18aDxList(e, d, null);
    } else {
      return cons(null, ("Invalid ->> step: " + formatSexp(bad)));
    }
  } else {
    return xanT18aDxList(e, d, null);
  }
}

/** `case` clauses: datums verbatim, bodies rewritten. */
// local
function xanT18aDxCase(cls: unknown, d: bigint, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return cons(true, reverse(acc));
  } else if ((!(pairp(head(cls)) && al_truthy(xanProperListP(head(cls)))))) {
    return xanT18aDxCase(tail(cls), d, cons(head(cls), acc));
  } else {
    return xanLetOk(
      (b(xanT18aDxList(tail(head(cls)), d, null)))(),
      xanT18aDxCase(tail(cls), d, cons(cons(head(head(cls)), b), acc))
    );
  }
}

/** First `->>` step headed by a binding form (a bad thread head, like every other special form), or nil. */
// local
function xanT18aBadStep(steps: unknown): unknown {
  if ((!pairp(steps))) {
    return null;
  } else if ((al_truthy(xanT18aBformP(head(steps))) ||
    (pairp(head(steps)) && al_truthy(xanT18aBformP(head(head(steps))))))) {
    return head(steps);
  } else {
    return xanT18aBadStep(tail(steps));
  }
}

/** Gensym `__xt18a_g<d>_<i>`: depth-indexed so a nested form never captures an outer one's temporaries. */
// local
function xanT18aGs(d: bigint, i: bigint): unknown {
  return stringToSymbol(("__xt18a_g" + al_str(d) + "_" + al_str(i)));
}

/** Validate one binding-list entry `(x e)` or `((x T) e)`. */
// local
function xanT18aBindOkP(b: unknown): boolean {
  return (
    pairp(b)
      ? (
        al_truthy(xanProperListP(b))
          ? (
            (xanProperListLen(b) === 2n)
              ? al_or(
                xanT18aVarP(head(b)),
                () => (
                  pairp(head(b))
                    ? (
                      al_truthy(xanProperListP(head(b)))
                        ? ((xanProperListLen(head(b)) === 2n) ? xanT18aVarP(head(head(b))) : null)
                        : null
                    )
                    : null
                )
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Parse the binding part of `if-some` / `when-some` into a list of `(lhs e)` entries, or an error. */
// local
function xanT18aParseBinds(b: unknown, who: string): unknown {
  const msg = (who + ": expected (var expr) or ((var expr) ...) with valid variable symbols");
  if ((!(pairp(b) && al_truthy(xanProperListP(b))))) {
    return cons(null, msg);
  } else if (symbolp(head(b))) {
    if (al_truthy(xanT18aBindOkP(b))) {
      return cons(true, [b]);
    } else {
      return cons(null, msg);
    }
  } else if (al_truthy(xanListAllP(
    ((x) => {
      return xanT18aBindOkP(x);
    }),
    b
  ))) {
    return cons(true, b);
  } else {
    return cons(null, msg);
  }
}

/** `(if (null g1) dflt (if (null g2) dflt ... inner))` over a list of gensyms. */
// local
function xanT18aNest(gs: unknown, dflt: unknown, inner: unknown): unknown {
  if ((gs === null)) {
    return inner;
  } else {
    return [sym("if"), [sym("null"), head(gs)], dflt, xanT18aNest(tail(gs), dflt, inner)];
  }
}

/** `let*` binding each user binder (exactly as written, typed or not) to its gensym, matching compiler `xa-mpat-if-some`. */
// local
function xanT18aUserLet(bs: unknown, gs: unknown, body: unknown): unknown {
  return [sym("let*"), xanT18aZipBinds(bs, gs, null), body];
}

/** Pair binders with gensyms: `((lhs1 g1) ...)`. */
// local
function xanT18aZipBinds(bs: unknown, gs: unknown, acc: unknown): unknown {
  if (((bs === null) || (gs === null))) {
    return reverse(acc);
  } else {
    return xanT18aZipBinds(tail(bs), tail(gs), cons([head(head(bs)), head(gs)], acc));
  }
}

/**
 * Lower `(if-some binds then else)`: one else, no capture, every binder re-narrowed before `then` (exact: a later
 * gensym is non-nil only when every earlier one was).
 */
// local
function xanT18aLowerSome(bs: unknown, then: unknown, els: unknown, d: bigint): unknown {
  const gs = xanT18aGens(xanProperListLen(bs), d, 0n, null);
  const inits = xanT18aInitsFull(bs, gs, null, null);
  const lastG = head(reverse(gs));
  const body = xanT18aNest(reverse(tail(reverse(gs))), els, xanT18aUserLet(bs, gs, then));
  return [sym("let*"), inits, [sym("if"), [sym("null"), lastG], els, body]];
}

/** Gensyms g0 .. g(n-1) at depth `d`. */
// local
function xanT18aGens(n: bigint, d: bigint, i: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xanT18aGens(n, d, al_wrap((i + 1n)), cons(xanT18aGs(d, i), acc));
  }
}

/** Initializers with each earlier binder in scope: `(gi (if (null g1) nil ... (let ((b1 g1) ...) ei)))`. */
// local
function xanT18aInitsFull(bs: unknown, gs: unknown, pbs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return reverse(acc);
  } else {
    const pgs = xanT18aTaken(gs, xanProperListLen(pbs));
    const e = head(tail(head(bs)));
    const init = ((pbs === null) ? e : xanT18aNest(pgs, null, xanT18aUserLet(reverse(pbs), pgs, e)));
    return xanT18aInitsFull(tail(bs), gs, cons(head(bs), pbs), cons([nth(xanProperListLen(pbs), gs), init], acc));
  }
}

/** First `n` elements of a list. */
// local
function xanT18aTaken(xs: unknown, n: bigint): unknown {
  if (((n <= 0n) || (!pairp(xs)))) {
    return null;
  } else {
    return cons(head(xs), xanT18aTaken(tail(xs), al_wrap((n - 1n))));
  }
}

/** `(progn body ...)` or nil for an empty body. */
// local
function xanT18aProgn(body: unknown): unknown {
  if ((body === null)) {
    return null;
  } else {
    return cons(sym("progn"), body);
  }
}

/** Lower one binding form (contract section 5), with the expander's diagnostics. */
// local
function xanT18aLowerBform(e: unknown, d: bigint): unknown {
  const s = xanT18aNm(head(e));
  const n = xanProperListLen(e);
  if (al_equal(s, "if-some")) {
    if ((n < 3n)) {
      return cons(null, "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
    } else if ((n > 4n)) {
      return cons(null, "if-some: expected at most 1 else expression");
    } else {
      return xanLetOk(
        (bs(xanT18aParseBinds(nth(1n, e), "if-some")))(),
        cons(true, xanT18aLowerSome(bs, nth(2n, e), ((n === 4n) ? nth(3n, e) : null), d))
      );
    }
  } else if (al_equal(s, "when-some")) {
    if ((n < 2n)) {
      return cons(null, "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
    } else {
      return xanLetOk(
        (bs(xanT18aParseBinds(nth(1n, e), "when-some")))(),
        cons(true, xanT18aLowerSome(bs, xanT18aProgn(tail(tail(e))), null, d))
      );
    }
  } else if (al_equal(s, "if-match")) {
    if (((n < 4n) || (n > 5n))) {
      return cons(null, "if-match: expected (if-match pattern expr then [else])");
    } else {
      return cons(
        true,
        [sym("match"), nth(2n, e), [nth(1n, e), nth(3n, e)], [sym("_"), ((n === 5n) ? nth(4n, e) : null)]]
      );
    }
  } else {
    if ((n < 3n)) {
      return cons(null, "when-match: expected (when-match pattern expr body ...)");
    } else {
      return cons(
        true,
        [sym("match"), nth(2n, e), [nth(1n, e), xanT18aProgn(tail(tail(tail(e))))], [sym("_"), null]]
      );
    }
  }
}

/** Pattern rewrite result: `(vec t pattern defaults)` with defaults in written order, or `(vec nil msg nil)`. */
// local
function xanT18aPr(p: unknown, ds: unknown): unknown {
  return [true, p, ds];
}

/** Failure result of the pattern rewrite. */
// local
function xanT18aPbad(msg: string): unknown {
  return [null, msg, null];
}

/** The malformed-field diagnostic. */
// local
function xanT18aBadField(it: unknown): unknown {
  return xanT18aPbad(("Match error: malformed record field pattern " + formatSexp(it) + ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"));
}

/** The pun / defaulted-binder diagnostic for a `t` or `nil` binder. */
// local
function xanT18aTnilErr(it: unknown, k: string, nm: string): unknown {
  return xanT18aPbad(("Match error: record pattern pun " + formatSexp(it) + " cannot bind " + nm + "; write (" + k + " name)"));
}

/** `t` or `nil` (also spelled as symbols), the literals that may never bind. */
// local
function xanT18aTnilP(x: unknown): boolean {
  return (
    al_bool((x === null)) ||
    (al_eq(x, true) || (al_equal(xanT18aNm(x), "t") || al_equal(xanT18aNm(x), "nil")))
  );
}

/** Split record items into `(fields . open-p)`, or nil when an `&open` is not last. */
// local
function xanT18aRecItems(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(acc), null);
  } else if (al_equal(xanT18aNm(head(xs)), "&open")) {
    if ((tail(xs) === null)) {
      return cons(reverse(acc), true);
    } else {
      return null;
    }
  } else {
    return xanT18aRecItems(tail(xs), cons(head(xs), acc));
  }
}

/** Parse one field item into `(vec t (key mode sub dflt))` (mode `req`, `opt` or `dflt`), or a failure. */
// local
function xanT18aParseField(it: unknown): unknown {
  if ((!(pairp(it) && al_truthy(xanProperListP(it))))) {
    return xanT18aBadField(it);
  } else {
    const k = head(it);
    const ks = xanT18aNm(k);
    const n = xanProperListLen(it);
    const opt2 = (al_bool((n >= 2n)) && al_equal(xanT18aNm(nth(1n, it)), ":opt"));
    if ((!al_truthy(xanT15KwP(k)))) {
      return xanT18aPbad(("Match error: record pattern key must be a keyword symbol, got " + formatSexp(k)));
    } else if ((n === 1n)) {
      const nm = al_sub(ks, 1n, al_len(ks));
      if ((al_equal(nm, "t") || al_equal(nm, "nil"))) {
        return xanT18aTnilErr(it, ks, nm);
      } else {
        return [true, [ks, sym("req"), stringToSymbol(nm), null], null];
      }
    } else if (((n === 2n) && (!al_truthy(opt2)))) {
      return [true, [ks, sym("req"), nth(1n, it), null], null];
    } else if (((n === 3n) && al_truthy(opt2))) {
      return [true, [ks, sym("opt"), nth(2n, it), null], null];
    } else if (((n === 4n) && al_truthy(opt2))) {
      const x = nth(2n, it);
      if (al_truthy(xanT18aTnilP(x))) {
        return xanT18aTnilErr(it, ks, ((x === null) ? "nil" : xanT18aNm(x)));
      } else if (symbolp(x)) {
        return [true, [ks, sym("dflt"), x, nth(3n, it)], null];
      } else {
        return xanT18aPbad(("Match error: record pattern default for " + ks + " needs a binder or _ (a refutable pattern cannot follow a default)"));
      }
    } else {
      return xanT18aBadField(it);
    }
  }
}

/**
 * A literal sub-pattern of a record field becomes a class test followed by the literal, the same runtime test,
 * so the model never compares an unvalidated map value against a literal directly.
 */
// local
function xanT18aLitLower(p: unknown): unknown {
  if (stringp(p)) {
    return [sym("__xt18a_ty"), [sym("quote"), sym("str")], p];
  } else if (numberp(p)) {
    return [
      sym("__xt18a_ty"),
      [sym("quote"), (((p >= xanFxMin()) && (p <= xanFxMax())) ? sym("i64") : sym("int"))],
      p
    ];
  } else if ((p === null)) {
    return [sym("__xt18a_ty"), [sym("quote"), null], sym("_")];
  } else if (al_eq(p, true)) {
    return [sym("__xt18a_ty"), [sym("quote"), [sym("quote"), true]], sym("_")];
  } else if ((pairp(p) && al_eq(head(p), sym("quote")))) {
    return [sym("__xt18a_ty"), [sym("quote"), p], sym("_")];
  } else {
    return p;
  }
}

/** Rewrite the fields of one record pattern in written order, threading the arm's default list. */
// local
function xanT18aRwFields(its: unknown, inor: boolean, seen: unknown, ds: unknown, acc: unknown): unknown {
  if ((its === null)) {
    return [true, reverse(acc), ds];
  } else {
    const fr = xanT18aParseField(head(its));
    if ((al_at(fr, 0n) === null)) {
      return fr;
    } else {
      const f = al_at(fr, 1n);
      const k = nth(0n, f);
      const mode = nth(1n, f);
      if (seen.has(k)) {
        return xanT18aPbad(("Match error: duplicate record pattern key " + k));
      } else if ((al_truthy(inor) && al_eq(mode, sym("dflt")))) {
        return xanT18aPbad("Match error: record pattern defaults are not allowed inside an or pattern");
      } else if (al_eq(mode, sym("dflt"))) {
        const enc = [
          sym("__xt18a_f"),
          [sym("quote"), [stringToSymbol(k), sym("dflt"), xanProperListLen(ds)]],
          nth(2n, f)
        ];
        return xanT18aRwFields(tail(its), inor, mapPut(seen, k, true), xanAppendFast(ds, [nth(3n, f)]), cons(enc, acc));
      } else {
        const sr = xanT18aRwPat(nth(2n, f), inor, ds);
        if ((al_at(sr, 0n) === null)) {
          return sr;
        } else {
          return xanT18aRwFields(tail(its), inor, mapPut(seen, k, true), al_at(sr, 2n), cons(
            [sym("__xt18a_f"), [sym("quote"), [stringToSymbol(k), mode, 0n]], xanT18aLitLower(al_at(sr, 1n))],
            acc
          ));
        }
      }
    }
  }
}

/**
 * Rewrite a pattern: `(record ...)` and `(: p T)` get their reserved encodings, every other compound pattern
 * is rewritten argument by argument (an `or` marks its alternatives), literals and binders are kept.
 */
// local
function xanT18aRwPat(p: unknown, inor: boolean, ds: unknown): unknown {
  const hn = ((pairp(p) && al_truthy(xanProperListP(p))) ? xanT18aNm(head(p)) : "");
  if (al_equal(hn, "")) {
    return xanT18aPr(p, ds);
  } else if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit") || al_equal(hn, "__xan_float"))) {
    return xanT18aPr(p, ds);
  } else if (al_equal(hn, "record")) {
    const ir = xanT18aRecItems(tail(p), null);
    if ((ir === null)) {
      return xanT18aPbad("Match error: &open must end a record pattern");
    } else {
      const fr = xanT18aRwFields(head(ir), inor, new Map(), ds, null);
      if ((al_at(fr, 0n) === null)) {
        return fr;
      } else {
        return xanT18aPr(cons(
          sym("__xt18a_rec"),
          cons([sym("quote"), [(al_truthy(tail(ir)) ? sym("open") : sym("closed"))]], al_at(fr, 1n))
        ), al_at(fr, 2n));
      }
    }
  } else if (al_equal(hn, ":")) {
    if ((!(xanProperListLen(p) === 3n))) {
      return xanT18aPbad(("Match error: type pattern expects (: pattern type), got " + formatSexp(p)));
    } else {
      const sr = xanT18aRwPat(nth(1n, p), inor, ds);
      if ((al_at(sr, 0n) === null)) {
        return sr;
      } else {
        return xanT18aPr([sym("__xt18a_ty"), [sym("quote"), nth(2n, p)], al_at(sr, 1n)], al_at(sr, 2n));
      }
    }
  } else {
    const ar = xanT18aRwPatList(tail(p), (al_truthy(inor) ? inor : al_equal(hn, "or")), ds, null);
    if ((al_at(ar, 0n) === null)) {
      return ar;
    } else {
      return xanT18aPr(cons(head(p), al_at(ar, 1n)), al_at(ar, 2n));
    }
  }
}

/** Rewrite a list of sub-patterns left to right. */
// local
function xanT18aRwPatList(ps: unknown, inor: boolean, ds: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return [true, reverse(acc), ds];
  } else {
    const r = xanT18aRwPat(head(ps), inor, ds);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xanT18aRwPatList(tail(ps), inor, al_at(r, 2n), cons(al_at(r, 1n), acc));
    }
  }
}

/** Binder-like symbols of a rewritten pattern (every non-head symbol outside quoted data). */
// local
function xanT18aPatSyms(p: unknown, acc: unknown): unknown {
  if ((symbolp(p) && (!(p === null)))) {
    return cons(p, acc);
  } else if ((!(pairp(p) && al_truthy(xanProperListP(p))))) {
    return acc;
  } else if (al_eq(head(p), sym("quote"))) {
    return acc;
  } else {
    return xanT18aPatSymsList(tail(p), acc);
  }
}

/** xan-t18a-pat-syms over a list. */
// local
function xanT18aPatSymsList(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    return xanT18aPatSymsList(tail(ps), xanT18aPatSyms(head(ps), acc));
  }
}

/** First symbol of an expression (outside quoted data) that is in `names`, or nil. */
// local
function xanT18aMentions(stk: unknown, names: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (pairp(head(stk))) {
    if (al_eq(head(head(stk)), sym("quote"))) {
      return xanT18aMentions(tail(stk), names);
    } else {
      return xanT18aMentions(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), names);
    }
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    (!(al_eq(head(stk), sym("_")))) &&
    al_truthy(member(head(stk), names)))) {
    return head(stk);
  } else {
    return xanT18aMentions(tail(stk), names);
  }
}

/** True for a rewritten record or type pattern head. */
export function xanT18aNewPatP(p: unknown): boolean {
  return (pairp(p) && (al_eq(head(p), sym("__xt18a_rec")) || al_eq(head(p), sym("__xt18a_ty"))));
}

/**
 * Rewrite one match clause, returning `(vec t clause typed-p)`: the pattern is re-encoded, the guard and body
 * rewritten, and the arm's defaults moved into a synthetic `:when (__xt18a_dg (__xt18a_ds d ...) guard)`.
 */
// local
function xanT18aDxArm(cl: unknown, d: bigint): unknown {
  const sr = xanSplitMatchClause(cl);
  if ((al_at(sr, 0n) === null)) {
    return [true, cl, null];
  } else {
    const pr = xanT18aRwPat(al_at(sr, 1n), null, null);
    if ((al_at(pr, 0n) === null)) {
      return pr;
    } else {
      const ds = al_at(pr, 2n);
      const hit = xanT18aMentions([ds], xanT18aPatSyms(al_at(pr, 1n), null));
      if ((!(hit === null))) {
        return xanT18aPbad(("Unmodelled record pattern default: a default names " + al_str(hit) + ", a binder of its own arm (a default sees only the scope enclosing the match)"));
      } else {
        return xanT18aArmOut(al_at(pr, 1n), ds, sr, d);
      }
    }
  }
}

/** Rewrite the guard, body and defaults of a clause and assemble it. */
// local
function xanT18aArmOut(pat: unknown, ds: unknown, sr: unknown, d: bigint): unknown {
  const gr = (al_truthy(al_at(sr, 2n)) ? xanT18aDx(al_at(sr, 3n), d) : cons(true, true));
  const br = xanT18aDxList(al_at(sr, 4n), d, null);
  const dr = xanT18aDxList(ds, d, null);
  if ((head(gr) === null)) {
    return [null, tail(gr), null];
  } else if ((head(br) === null)) {
    return [null, tail(br), null];
  } else if ((head(dr) === null)) {
    return [null, tail(dr), null];
  } else {
    const g = ((!(ds === null)) ? [sym("__xt18a_dg"), cons(sym("__xt18a_ds"), tail(dr)), tail(gr)] : (al_truthy(al_at(sr, 2n)) ? tail(gr) : null));
    return [
      true,
      ((g === null) ? cons(pat, tail(br)) : cons(pat, cons(sym(":when"), cons(g, tail(br))))),
      xanT18aNewPatP(pat)
    ];
  }
}

/**
 * Rewrite every arm; a typed match (a top-level record or type arm) gains the `__xt18a_end` arm that models its
 * runtime `Match failure` fallthrough.
 */
// local
function xanT18aDxArms(cls: unknown, d: bigint, typed: boolean, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return cons(true, reverse((al_truthy(typed) ? cons([sym("__xt18a_end"), null], acc) : acc)));
  } else {
    const r = xanT18aDxArm(head(cls), d);
    if ((al_at(r, 0n) === null)) {
      return cons(null, al_at(r, 1n));
    } else {
      return xanT18aDxArms(tail(cls), d, (al_truthy(typed) ? typed : al_at(r, 2n)), cons(al_at(r, 1n), acc));
    }
  }
}

/**
 * `match`: scrutinee and arms rewritten; the top-level literal arms of a typed match become class tests followed
 * by the literal (the same runtime test), so a `nil` or string arm also works on a union scrutinee.
 */
// local
function xanT18aDxMatch(e: unknown, d: bigint): unknown {
  if ((!pairp(tail(e)))) {
    return cons(true, e);
  } else {
    return xanLetOk(
      (s(xanT18aDx(head(tail(e)), d)))(cls(xanT18aDxArms(tail(tail(e)), d, null, null))),
      cons(
        true,
        cons(
          sym("match"),
          cons(
            s,
            (
              al_truthy(xanT18aTypedClsP(cls))
                ? xanListMap(
                  ((cl) => {
                    return xanT18aLowerTop(cl);
                  }),
                  cls
                )
                : cls
            )
          )
        )
      )
    );
  }
}

/** Variant name -> data type name over every `data` declaration of the program (module bodies included). */
// local
function xanT18aVariants(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else if ((!(pairp(head(forms)) && pairp(tail(head(forms)))))) {
    return xanT18aVariants(tail(forms), acc);
  } else if (al_equal(xanT18aNm(head(head(forms))), "module")) {
    return xanT18aVariants(tail(forms), xanT18aVariants(tail(tail(head(forms))), acc));
  } else if (al_equal(xanT18aNm(head(head(forms))), "data")) {
    const dn = (pairp(head(tail(head(forms)))) ? head(head(tail(head(forms)))) : head(tail(head(forms))));
    return xanT18aVariants(tail(forms), xanT18aPutVariants(tail(tail(head(forms))), dn, acc));
  } else {
    return xanT18aVariants(tail(forms), acc);
  }
}

/** Record the variants of one data declaration. */
// local
function xanT18aPutVariants(vs: unknown, dn: unknown, acc: unknown): unknown {
  if ((!pairp(vs))) {
    return acc;
  } else if (pairp(head(vs))) {
    return xanT18aPutVariants(tail(vs), dn, mapPut(acc, head(head(vs)), dn));
  } else if (symbolp(head(vs))) {
    return xanT18aPutVariants(tail(vs), dn, mapPut(acc, head(vs), dn));
  } else {
    return xanT18aPutVariants(tail(vs), dn, acc);
  }
}

/** Data type of a top-level variant arm pattern, or nil. */
// local
function xanT18aArmData(pat: unknown, vars: unknown): unknown {
  if ((symbolp(pat) && (!(pat === null)) && vars.has(pat))) {
    return (vars.get(pat) ?? null);
  } else if ((pairp(pat) && symbolp(head(pat)) && (!(head(pat) === null)) && vars.has(head(pat)))) {
    return (vars.get(head(pat)) ?? null);
  } else {
    return null;
  }
}

/** Typed by its variant arms (contract section 4): a `nil` arm beside variant arms, or variants of two data types. */
// local
function xanT18aAdtTypedP(cls: unknown, vars: unknown): boolean {
  const ds = xanT18aFilter(((x) => {
    return al_bool((!(x === null)));
  }), xanT18aMap(((cl) => {
    if (pairp(cl)) {
      return xanT18aArmData(head(cl), vars);
    } else {
      return null;
    }
  }), cls));
  return (
    (!(ds === null))
      ? al_or(
        xanListAnyP(
          ((cl) => {
            return (pairp(cl) && al_bool((head(cl) === null)));
          }),
          cls
        ),
        () => xanListAnyP(
          ((d) => {
            return al_bool((!(al_eq(d, head(ds)))));
          }),
          ds
        )
      )
      : null
  );
}

/**
 * Second pass over the rewritten program: matches typed by their variant arms gain the fallthrough arm, and in every
 * typed match a variant arm first tests its data type (so it reads from a value narrowed to that type).
 */
// local
function xanT18aAdtPass(e: unknown, vars: unknown): unknown {
  if ((!(pairp(e) && al_truthy(xanProperListP(e))))) {
    return e;
  } else if (al_eq(head(e), sym("quote"))) {
    return e;
  } else if ((al_eq(head(e), sym("match")) && pairp(tail(e)))) {
    const cls = xanT18aMap(((cl) => {
      if (pairp(cl)) {
        return cons(head(cl), xanT18aAdtPass(tail(cl), vars));
      } else {
        return cl;
      }
    }), tail(tail(e)));
    const typed = al_or(xanT18aTypedClsP(cls), () => xanT18aAdtTypedP(cls, vars));
    const cls2 = ((!al_truthy(typed)) ? cls : (al_truthy(xanT18aTypedClsP(cls)) ? cls : xanAppendFast(
      xanT18aMap(((cl) => {
        return xanT18aLowerTop(cl);
      }), cls),
      [[sym("__xt18a_end"), null]]
    )));
    return cons(
      sym("match"),
      cons(
        xanT18aAdtPass(head(tail(e)), vars),
        (
          al_truthy(typed)
            ? xanT18aMap(((cl) => {
              return xanT18aWrapVariant(cl, vars);
            }), cls2)
            : cls2
        )
      )
    );
  } else {
    return xanT18aMap(((x) => {
      return xanT18aAdtPass(x, vars);
    }), e);
  }
}

/** A variant arm of a typed match tests its data type first: `(__xt18a_ty (quote D) pattern)`. */
// local
function xanT18aWrapVariant(cl: unknown, vars: unknown): unknown {
  const d = (pairp(cl) ? xanT18aArmData(head(cl), vars) : null);
  if ((d === null)) {
    return cl;
  } else {
    return cons([sym("__xt18a_ty"), [sym("quote"), d], head(cl)], tail(cl));
  }
}

/** Untyped map (the pre-pass walks arbitrary source data). */
// local
function xanT18aMap(f: unknown, xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else {
    return cons(f(head(xs)), xanT18aMap(f, tail(xs)));
  }
}

/** Lower the literal pattern of one clause (the `__xt18a_end` marker and non-literals are kept). */
// local
function xanT18aLowerTop(cl: unknown): unknown {
  if ((pairp(cl) && (!(al_eq(head(cl), sym("__xt18a_end")))))) {
    return cons(xanT18aLitLower(head(cl)), tail(cl));
  } else {
    return cl;
  }
}

/**
 * Class of a type pattern's type: `fix` (i64 / fixnum), `int`, `num`, `float`, `str`, `sym`, `bool`, `nilc`,
 * `any`, `list`, `vec`, `map`, `(pk pred kind)` for packed vectors, `(symlit "s")`, `(nom kind)` for a declared
 * 0-arity struct or data type, `(rec kind)` for a structural record, `(opt C)` and `(or C ...)`. Returns
 * `(cons t class)`, or the fail-closed `Unmodelled type pattern <T>` / `Match error: type pattern cannot test <T>`.
 */
export function xanT18aTyClass(ty: unknown, genv: unknown): unknown {
  if ((ty === null)) {
    return cons(true, sym("nilc"));
  } else if (symbolp(ty)) {
    return xanT18aTyClassSym(ty, genv);
  } else if ((!(pairp(ty) && al_truthy(xanProperListP(ty))))) {
    return xanT18aCannot(ty);
  } else {
    return xanT18aTyClassForm(ty, genv);
  }
}

/** The fail-closed diagnostic of a type with no model in alien-verify. */
// local
function xanT18aUnmod(ty: unknown): unknown {
  return cons(null, ("Unmodelled type pattern " + formatSexp(ty)));
}

/** The expander's diagnostic for a type with no runtime test. */
// local
function xanT18aCannot(ty: unknown): unknown {
  return cons(null, ("Match error: type pattern cannot test " + formatSexp(ty)));
}

/** Class of a bare type name. */
// local
function xanT18aTyClassSym(ty: unknown, genv: unknown): unknown {
  const s = xanT18aNm(ty);
  const tctx = xanGeTctx(genv);
  const tps = ((tctx === null) ? new Map() : al_at(tctx, 3n));
  const pk = xanPackedVecKind(s);
  if ((al_equal(s, "i64") || al_equal(s, "fixnum"))) {
    return cons(true, sym("fix"));
  } else if ((al_equal(s, "int") || al_equal(s, "integer"))) {
    return cons(true, sym("int"));
  } else if ((al_equal(s, "num") || al_equal(s, "number"))) {
    return cons(true, sym("num"));
  } else if ((al_equal(s, "f64") || al_equal(s, "float"))) {
    return cons(true, sym("float"));
  } else if ((al_equal(s, "str") || al_equal(s, "string"))) {
    return cons(true, sym("str"));
  } else if ((al_equal(s, "sym") || al_equal(s, "symbol"))) {
    return cons(true, sym("sym"));
  } else if ((al_equal(s, "bool") || al_equal(s, "boolean"))) {
    return cons(true, sym("bool"));
  } else if ((al_equal(s, "any") || al_equal(s, "val"))) {
    return cons(true, sym("any"));
  } else if (al_equal(s, "list")) {
    return cons(true, sym("list"));
  } else if ((al_equal(s, "vec") || al_equal(s, "vector"))) {
    return cons(true, sym("vec"));
  } else if (al_equal(s, "map")) {
    return cons(true, sym("map"));
  } else if ((!(pk === null))) {
    return cons(true, [sym("pk"), stringToSymbol((s + "p")), pk]);
  } else if (al_truthy(member(s, ["fn", "function", "slice", "pid", "future", "strbuf", "ext-bytes", "mut-bytes", "pvec"]))) {
    return xanT18aUnmod(ty);
  } else if (((!(tps === null)) && tps.has(ty))) {
    return xanT18aCannot(ty);
  } else {
    return xanT18aTyClassNamed(ty, genv);
  }
}

/** Class of a declared name (struct, data, alias): resolve it through the function's type context. */
// local
function xanT18aTyClassNamed(ty: unknown, genv: unknown): unknown {
  if ((xanGeTctx(genv) === null)) {
    return xanT18aCannot(ty);
  } else {
    const rr = xanVcResolveLocalKind(ty, genv, null, "type pattern");
    if ((head(rr) === null)) {
      return xanT18aCannot(ty);
    } else {
      const ex = head(tail(rr));
      const k = tail(tail(rr));
      if ((pairp(k) && al_eq(head(k), sym("struct")) && (tail(tail(k)) === null))) {
        return cons(
          true,
          (
            al_truthy(xanStrContainsP(xanT18aNm(head(tail(k))), xanT15RecPfx()))
              ? [sym("rec"), k]
              : [sym("nom"), k]
          )
        );
      } else if ((pairp(k) && al_eq(head(k), sym("data")) && (tail(tail(k)) === null))) {
        return cons(true, [sym("nom"), k]);
      } else if ((pairp(k) && (al_eq(head(k), sym("struct")) || al_eq(head(k), sym("data"))))) {
        return xanT18aUnmod(ty);
      } else if (al_equal(ex, ty)) {
        return xanT18aCannot(ty);
      } else {
        return xanT18aAliasClass(ty, ex, genv);
      }
    }
  }
}

/**
 * An alias expands to a structural type: classify the expansion, failing closed on a refined alias (a pattern
 * tests only the base, so its binder may not carry the refinement).
 */
// local
function xanT18aAliasClass(ty: unknown, ex: unknown, genv: unknown): unknown {
  if ((pairp(ex) && al_eq(head(ex), sym("__xan_ref")))) {
    return xanT18aUnmod(ty);
  } else {
    const r = xanT18aTyClass(ex, genv);
    if (al_truthy(head(r))) {
      return r;
    } else {
      return cons(null, tail(r));
    }
  }
}

/** Class of a compound type form. */
// local
function xanT18aTyClassForm(ty: unknown, genv: unknown): unknown {
  const s = xanT18aNm(head(ty));
  const n = xanProperListLen(tail(ty));
  if ((al_equal(s, "quote") && (n === 1n) && al_truthy(xanNameSymP(head(tail(ty)))))) {
    return cons(true, [sym("symlit"), xanT18aNm(head(tail(ty)))]);
  } else if ((al_equal(s, "quote") && (n === 1n) && al_eq(head(tail(ty)), true))) {
    return cons(true, [sym("symlit"), "t"]);
  } else if ((al_equal(s, "?") && (n === 1n))) {
    return xanLetOk((c(xanT18aTyClass(head(tail(ty)), genv)))(), cons(true, [sym("opt"), c]));
  } else if ((al_equal(s, "or") && (n >= 2n))) {
    return xanLetOk((cs(xanT18aTyClassList(tail(ty), genv, null)))(), cons(true, cons(sym("or"), cs)));
  } else if ((al_equal(s, "list") && (n === 1n))) {
    return cons(true, sym("list"));
  } else if (((al_equal(s, "vec") && (n >= 1n)) || al_equal(s, "tuple"))) {
    return cons(true, sym("vec"));
  } else if ((al_equal(s, "map") && (n === 2n))) {
    return cons(true, sym("map"));
  } else if ((al_equal(s, "__xan_nom") && (n === 1n))) {
    return xanT18aTyClassNamed(head(tail(ty)), genv);
  } else if (al_truthy(member(s, ["fn", "pid", "future", "pvec", "record", "!record", "pair", "values", "__xan_ref"]))) {
    return xanT18aUnmod(ty);
  } else if (al_truthy(xanT15RecFormP(ty))) {
    return xanT18aUnmod(ty);
  } else {
    return xanT18aTyClassNamed(ty, genv);
  }
}

/** Classes of the members of an `or` type. */
// local
function xanT18aTyClassList(tys: unknown, genv: unknown, acc: unknown): unknown {
  if ((tys === null)) {
    return cons(true, reverse(acc));
  } else {
    return xanLetOk((c(xanT18aTyClass(head(tys), genv)))(), xanT18aTyClassList(tail(tys), genv, cons(c, acc)));
  }
}

/** Can a value of atomic member kind `m` pass class `c`'s runtime test: `yes` (always), `no` (never) or `maybe`? */
export function xanT18aCm(c: unknown, m0: unknown): unknown {
  const m = (al_truthy(xanT12RefKP(m0)) ? xanT12RefKBase(m0) : m0);
  if (al_eq(c, sym("any"))) {
    return sym("yes");
  } else if ((al_eq(m, sym("any")) || (pairp(m) && al_eq(head(m), sym("tparam"))) || al_truthy(xanUtdP(m)))) {
    return sym("maybe");
  } else if (pairp(c)) {
    return xanT18aCmForm(c, m);
  } else {
    return xanT18aCmLeaf(c, m);
  }
}

/** xan-t18a-cm for the scalar and container leaf classes. */
// local
function xanT18aCmLeaf(c: unknown, m: unknown): unknown {
  const lst = (
    al_eq(m, sym("null"))
      ? true
      : (
        al_eq(m, sym("empty-list"))
          ? true
          : al_or(
            xanListKindP(m),
            () => (al_eq(m, sym("pair")) || (pairp(m) && al_eq(head(m), sym("pair"))))
          )
      )
  );
  const nilv = (al_eq(m, sym("null")) || al_eq(m, sym("empty-list")));
  switch (c) {
    case sym("fix"):
    {
      if (al_eq(m, sym("int"))) {
        return sym("yes");
      } else if ((al_eq(m, sym("exint")) || al_eq(m, sym("num")))) {
        return sym("maybe");
      } else if (al_truthy(else_)) {
        return sym("no");
      } else {
        return null;
      }
    }
    case sym("int"):
    {
      if (al_truthy(xanIntKP(m))) {
        return sym("yes");
      } else if (al_eq(m, sym("num"))) {
        return sym("maybe");
      } else if (al_truthy(else_)) {
        return sym("no");
      } else {
        return null;
      }
    }
    case sym("num"):
    {
      if ((al_truthy(xanIntKP(m)) || al_eq(m, sym("num")) || al_eq(m, sym("float")))) {
        return sym("yes");
      } else if (al_truthy(else_)) {
        return sym("no");
      } else {
        return null;
      }
    }
    case sym("float"):
    {
      if (al_eq(m, sym("float"))) {
        return sym("yes");
      } else if (al_eq(m, sym("num"))) {
        return sym("maybe");
      } else if (al_truthy(else_)) {
        return sym("no");
      } else {
        return null;
      }
    }
    case sym("str"):
    {
      if (al_eq(m, sym("str"))) {
        return sym("yes");
      } else {
        return sym("no");
      }
    }
    case sym("sym"):
    {
      if ((al_eq(m, sym("sym")) || al_truthy(xanT12SymsetKP(m)))) {
        return sym("yes");
      } else if (al_eq(m, sym("bool"))) {
        return sym("maybe");
      } else if (al_truthy(else_)) {
        return sym("no");
      } else {
        return null;
      }
    }
    case sym("bool"):
    {
      if ((al_eq(m, sym("bool")) || al_truthy(nilv))) {
        return sym("yes");
      } else if ((al_truthy(lst) || al_eq(m, sym("sym")))) {
        return sym("maybe");
      } else if (al_truthy(xanT12SymsetKP(m))) {
        if (al_truthy(member("t", tail(m)))) {
          return sym("maybe");
        } else {
          return sym("no");
        }
      } else if (al_truthy(else_)) {
        return sym("no");
      } else {
        return null;
      }
    }
    case sym("nilc"):
    {
      if (al_truthy(nilv)) {
        return sym("yes");
      } else if ((al_eq(m, sym("bool")) || al_truthy(lst))) {
        return sym("maybe");
      } else if (al_truthy(else_)) {
        return sym("no");
      } else {
        return null;
      }
    }
    case sym("list"):
    {
      if (al_truthy(lst)) {
        return sym("yes");
      } else if (al_eq(m, sym("bool"))) {
        return sym("maybe");
      } else if (al_truthy(else_)) {
        return sym("no");
      } else {
        return null;
      }
    }
    case sym("vec"):
    {
      if (((!al_truthy(xanT18aRecKindP(m))) &&
        (al_truthy(xanVecKindP(m)) ||
          al_truthy(xanTupleKindP(m)) ||
          al_eq(m, sym("pvec")) ||
          (pairp(m) &&
            (al_eq(head(m), sym("pvec")) || al_eq(head(m), sym("struct")) || al_eq(head(m), sym("data"))))))) {
        return sym("yes");
      } else {
        return sym("no");
      }
    }
    case sym("map"):
    {
      if ((al_eq(m, sym("map")) ||
        (pairp(m) && al_eq(head(m), sym("map"))) ||
        al_truthy(xanT18aRecKindP(m)))) {
        return sym("yes");
      } else {
        return sym("no");
      }
    }
    default:
    {
      return sym("maybe");
    }
  }
}

/** True for the struct kind a structural record (Wave-T15 encoding) has. */
// local
function xanT18aRecKindP(m: unknown): boolean {
  return (
    pairp(m)
      ? (
        al_eq(head(m), sym("struct"))
          ? xanStrContainsP(xanT18aNm(head(tail(m))), xanT15RecPfx())
          : null
      )
      : null
  );
}

/** xan-t18a-cm for compound classes. */
// local
function xanT18aCmForm(c: unknown, m: unknown): unknown {
  const hd = head(c);
  if (al_eq(hd, sym("pk"))) {
    if (al_eq(m, nth(2n, c))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  } else if (al_eq(hd, sym("symlit"))) {
    if (al_truthy(xanT12SymsetKP(m))) {
      if (al_truthy(member(head(tail(c)), tail(m)))) {
        if ((tail(tail(m)) === null)) {
          return sym("yes");
        } else {
          return sym("maybe");
        }
      } else {
        return sym("no");
      }
    } else if (al_eq(m, sym("sym"))) {
      return sym("maybe");
    } else if (al_eq(m, sym("bool"))) {
      if (al_equal(head(tail(c)), "t")) {
        return sym("maybe");
      } else {
        return sym("no");
      }
    } else {
      return sym("no");
    }
  } else if (al_eq(hd, sym("nom"))) {
    if (al_equal(m, head(tail(c)))) {
      return sym("yes");
    } else if ((pairp(m) && (al_eq(head(m), sym("struct")) || al_eq(head(m), sym("data"))))) {
      return sym("no");
    } else if ((al_truthy(xanVecKindP(m)) ||
      al_truthy(xanTupleKindP(m)) ||
      al_eq(m, sym("pvec")) ||
      (pairp(m) && al_eq(head(m), sym("pvec"))))) {
      return sym("maybe");
    } else {
      return sym("no");
    }
  } else if (al_eq(hd, sym("rec"))) {
    if (al_equal(m, head(tail(c)))) {
      return sym("yes");
    } else if ((al_truthy(xanT18aRecKindP(m)) ||
      al_eq(m, sym("map")) ||
      (pairp(m) && al_eq(head(m), sym("map"))))) {
      return sym("maybe");
    } else {
      return sym("no");
    }
  } else if (al_eq(hd, sym("opt"))) {
    return xanT18aCmOr2(xanT18aCm(sym("nilc"), m), xanT18aCm(head(tail(c)), m));
  } else {
    return xanT18aCmOr(tail(c), m, sym("no"));
  }
}

/** Join of two verdicts (a value passes `(? C)` when it passes `nilc` or `C`): yes if either is yes, no if both are. */
// local
function xanT18aCmOr2(a: unknown, b: unknown): unknown {
  if ((al_eq(a, sym("yes")) || al_eq(b, sym("yes")))) {
    return sym("yes");
  } else if ((al_eq(a, sym("maybe")) || al_eq(b, sym("maybe")))) {
    return sym("maybe");
  } else {
    return sym("no");
  }
}

/** Join of the member verdicts of an `or` class: yes if any part says yes, no if all say no. */
// local
function xanT18aCmOr(cs: unknown, m: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return acc;
  } else {
    const r = xanT18aCm(head(cs), m);
    if (al_eq(r, sym("yes"))) {
      return sym("yes");
    } else if (al_eq(r, sym("maybe"))) {
      return xanT18aCmOr(tail(cs), m, sym("maybe"));
    } else {
      return xanT18aCmOr(tail(cs), m, acc);
    }
  }
}

/** Natural kind of a value that passed class `c`'s runtime test when its static kind says nothing, or nil. */
// local
function xanT18aNatKind(c: unknown): unknown {
  if (pairp(c)) {
    switch (head(c)) {
      case sym("pk"):
      {
        return nth(2n, c);
      }
      case sym("symlit"):
      {
        return cons(sym("symset-inf"), [head(tail(c))]);
      }
      case sym("opt"):
      {
        const k = xanT18aNatKind(head(tail(c)));
        if ((k === null)) {
          return null;
        } else {
          return xanMakeUnionKind([sym("null"), k]);
        }
      }
      case sym("or"):
      {
        const ks = xanListMap(
          ((x) => {
            return xanT18aNatKind(x);
          }),
          tail(c)
        );
        if (al_truthy(member(null, ks))) {
          return null;
        } else {
          return xanMakeUnionKind(ks);
        }
      }
      default:
      {
        return null;
      }
    }
  } else {
    switch (c) {
      case sym("fix"):
      {
        return sym("int");
      }
      case sym("int"):
      {
        return sym("exint");
      }
      case sym("num"):
      {
        return sym("num");
      }
      case sym("float"):
      {
        return sym("float");
      }
      case sym("str"):
      {
        return sym("str");
      }
      case sym("sym"):
      {
        return sym("sym");
      }
      case sym("bool"):
      {
        return sym("bool");
      }
      case sym("nilc"):
      {
        return sym("null");
      }
      case sym("list"):
      {
        return sym("list");
      }
      case sym("vec"):
      {
        return sym("vec");
      }
      case sym("map"):
      {
        return sym("map");
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Atomic member kinds of a scrutinee kind with refinement views stripped to their runtime base. */
// local
function xanT18aMembers(k: unknown): unknown {
  return xanListMap(
    ((m) => {
      if (al_truthy(xanT12RefKP(m))) {
        return xanT12RefKBase(m);
      } else {
        return m;
      }
    }),
    xanKindAtomicMembers(k)
  );
}

/** Runtime view of a scrutinee kind: an unvalidated value may hold anything (`any`); refinements are stripped. */
// local
function xanT18aBase(sk0: unknown): unknown {
  if (al_truthy(xanUtdP(sk0))) {
    return sym("any");
  } else {
    return xanMakeUnionKind(xanT18aMembers(sk0));
  }
}

/** Split one state on a 1-argument runtime predicate, pruning dead states: `(cons t (vec true-sts false-sts))`. */
// local
function xanT18aPredSplit(op: unknown, sv: unknown, k: unknown, st: unknown): unknown {
  const sp = xanVcSplitTypePredOne(op, sv, k, st);
  return xanLetOk(
    (tp(xanVcPruneStates(head(sp), null)))(fp(xanVcPruneStates(tail(sp), null))),
    cons(true, [tp, fp])
  );
}

/**
 * Split one state on `fixnump`: the true side is an exact integer inside [-2^60, 2^60-1] (the range itself is
 * attached to the narrowed binder); neither side is pruned by kind, as `fixnump` refines `numberp`.
 */
// local
function xanT18aFixSplit(sv: unknown, st: unknown): unknown {
  const root = xanVcNarrowRootVid(sv, al_at(st, 1n));
  const ar = xanStApp(st, "pred:fixnump", cons(sym("pred"), sym("fixnump")), [root], sym("bool"));
  const tSt = xanStAssertValTagEq(xanStAddTne(tail(ar), head(ar), xanStFalseId()), root, 1n);
  const fSt = xanStAddTeq(tail(ar), head(ar), xanStFalseId());
  return xanLetOk(
    (tp(xanVcPruneStates([tSt], null)))(fp(xanVcPruneStates([fSt], null))),
    cons(true, [tp, fp])
  );
}

/** Split one state on identity with a symbol literal (`t` is the canonical true term). */
// local
function xanT18aEqSplit(sv: unknown, s: string, st: unknown): unknown {
  const lr = (al_equal(s, "t") ? cons(xanStTrueId(), st) : xanStLit(st, stringToSymbol(s), sym("sym")));
  const s1 = tail(lr);
  return xanLetOk(
    (tp(xanVcPruneStates([xanStAddTeq(s1, sv, head(lr))], null)))(fp(xanVcPruneStates([xanStAddTne(s1, sv, head(lr))], null))),
    cons(true, [tp, fp])
  );
}

/** Split every state of a list by class `c`, accumulating both sides. */
// local
function xanT18aSplitSts(c: unknown, ty: unknown, sv: unknown, k: unknown, sts: unknown, tacc: unknown, facc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, [tacc, facc]);
  } else {
    return xanLetOk(
      (r(xanT18aClsSplit(c, ty, sv, k, head(sts))))(),
      xanT18aSplitSts(c, ty, sv, k, tail(sts), xanAppendFast(tacc, al_at(r, 0n)), xanAppendFast(facc, al_at(r, 1n)))
    );
  }
}

/** Two-step split: `c1` first, then `c2` on the states `c1` rejected (bool, list, num, `(? T)`). */
// local
function xanT18aSplit2(c1: unknown, c2: unknown, ty: unknown, sv: unknown, k: unknown, st: unknown): unknown {
  return xanLetOk(
    (r1(xanT18aClsSplit(c1, ty, sv, k, st)))(r2(xanT18aSplitSts(c2, ty, sv, k, al_at(r1, 1n), null, null))),
    cons(true, [xanAppendFast(al_at(r1, 0n), al_at(r2, 0n)), al_at(r2, 1n)])
  );
}

/** Sequential split over the parts of an `or` class. */
// local
function xanT18aSplitOr(cs: unknown, ty: unknown, sv: unknown, k: unknown, sts: unknown, tacc: unknown): unknown {
  if ((cs === null)) {
    return cons(true, [tacc, sts]);
  } else {
    return xanLetOk(
      (r(xanT18aSplitSts(head(cs), ty, sv, k, sts, null, null)))(),
      xanT18aSplitOr(tail(cs), ty, sv, k, al_at(r, 1n), xanAppendFast(tacc, al_at(r, 0n)))
    );
  }
}

/** Runtime split of one state by the exact runtime test of class `c` (contract section 3). */
// local
function xanT18aClsSplit(c: unknown, ty: unknown, sv: unknown, k: unknown, st: unknown): unknown {
  if (al_eq(c, sym("any"))) {
    return cons(true, [[st], null]);
  } else if (al_eq(c, sym("fix"))) {
    return xanT18aFixSplit(sv, st);
  } else if (pairp(c)) {
    switch (head(c)) {
      case sym("pk"):
      {
        return xanT18aPredSplit(nth(1n, c), sv, k, st);
      }
      case sym("symlit"):
      {
        return xanT18aEqSplit(sv, head(tail(c)), st);
      }
      case sym("opt"):
      {
        return xanT18aSplit2(sym("nilc"), head(tail(c)), ty, sv, k, st);
      }
      case sym("or"):
      {
        return xanT18aSplitOr(tail(c), ty, sv, k, [st], null);
      }
      default:
      {
        return cons(null, ("Unmodelled type pattern " + formatSexp(ty) + " against a value of kind " + al_str(k)));
      }
    }
  } else {
    switch (c) {
      case sym("int"):
      {
        return xanT18aPredSplit(sym("numberp"), sv, k, st);
      }
      case sym("float"):
      {
        return xanT18aPredSplit(sym("f64p"), sv, k, st);
      }
      case sym("str"):
      {
        return xanT18aPredSplit(sym("stringp"), sv, k, st);
      }
      case sym("sym"):
      {
        return xanT18aPredSplit(sym("symbolp"), sv, k, st);
      }
      case sym("nilc"):
      {
        return xanT18aPredSplit(sym("null"), sv, k, st);
      }
      case sym("vec"):
      {
        return xanT18aPredSplit(sym("vecp"), sv, k, st);
      }
      case sym("map"):
      {
        return xanT18aPredSplit(sym("mapp"), sv, k, st);
      }
      case sym("list"):
      {
        return xanT18aSplit2(sym("nilc"), [sym("pk"), sym("pairp"), sym("pair")], ty, sv, k, st);
      }
      case sym("bool"):
      {
        return xanT18aSplit2(sym("nilc"), [sym("symlit"), "t"], ty, sv, k, st);
      }
      case sym("num"):
      {
        return xanT18aSplit2(sym("int"), sym("float"), ty, sv, k, st);
      }
      default:
      {
        return cons(null, ("Unmodelled type pattern " + formatSexp(ty)));
      }
    }
  }
}

/** Runtime predicates whose kind-level verdicts can decide a union exactly. */
// local
function xanT18aPreds(): unknown {
  return [
    sym("numberp"),
    sym("stringp"),
    sym("f64p"),
    sym("symbolp"),
    sym("null"),
    sym("pairp"),
    sym("vecp"),
    sym("mapp"),
    sym("pvecp"),
    sym("i64-vecp"),
    sym("i32-vecp"),
    sym("u8-vecp"),
    sym("f32-vecp"),
    sym("f64-vecp"),
    sym("pidp"),
    sym("slicep"),
    sym("strbufp"),
    sym("ext-bytes-p"),
    sym("mut-bytes-p"),
    sym("functionp")
  ];
}

/** Does `(op v)` with polarity `pol` select exactly the `yes` members (no member undecided either way)? */
// local
function xanT18aExactP(op: unknown, pol: boolean, ms: unknown, vs: unknown): boolean {
  if ((ms === null)) {
    return true;
  } else if (al_eq(head(vs), sym("maybe"))) {
    return null;
  } else {
    const p = xanPredKindMatch(op, head(ms));
    const want = (al_truthy(pol) ? al_eq(head(vs), sym("yes")) : al_eq(head(vs), sym("no")));
    return (
      (!(al_eq(p, sym("maybe"))))
        ? (al_eq(al_eq(p, sym("yes")), want) ? xanT18aExactP(op, pol, tail(ms), tail(vs)) : null)
        : null
    );
  }
}

/** First `(op . pol)` deciding the member verdicts exactly, or nil. */
// local
function xanT18aFindPred(ops: unknown, ms: unknown, vs: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if (al_truthy(xanT18aExactP(head(ops), true, ms, vs))) {
    return cons(head(ops), true);
  } else if (al_truthy(xanT18aExactP(head(ops), null, ms, vs))) {
    return cons(head(ops), null);
  } else {
    return xanT18aFindPred(tail(ops), ms, vs);
  }
}

/** Members whose verdict is `yes`. */
// local
function xanT18aYesMembers(ms: unknown, vs: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else if (al_eq(head(vs), sym("yes"))) {
    return xanT18aYesMembers(tail(ms), tail(vs), cons(head(ms), acc));
  } else {
    return xanT18aYesMembers(tail(ms), tail(vs), acc);
  }
}

/**
 * The binder value of a state that passed a test, at kind `k`: a `union-narrow` view of the scrutinee's root
 * term (so later narrowing peels it), carrying the fixnum range when `k` is `int`.
 */
// local
function xanT18aNarrow(sv: unknown, k: unknown, st: unknown): unknown {
  if (al_eq(k, sym("null"))) {
    return [sv, sym("null"), st];
  } else {
    const root = xanVcNarrowRootVid(sv, al_at(st, 1n));
    const ur = xanStApp(st, ("union-narrow:" + al_str(k)), cons(sym("union-narrow"), k), [root], k);
    const s2 = (al_eq(k, sym("int")) ? xanStAssumeRange(tail(ur), head(ur), xanFxMin(), xanFxMax()) : tail(ur));
    return [head(ur), k, s2];
  }
}

/** Narrowed binder values for every matched state. */
// local
function xanT18aNarrowAll(sv: unknown, k: unknown, sts: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return reverse(acc);
  } else {
    return xanT18aNarrowAll(sv, k, tail(sts), cons(xanT18aNarrow(sv, k, head(sts)), acc));
  }
}

/**
 * Split one state by type pattern class `c`: `(cons t (vec matched-values fall-states))` where each matched
 * value is `(vec vid kind st)`. Static kinds decide what they can; an exact predicate narrows a union; anything
 * else runs the class's own runtime test and gives the binder the class's natural kind.
 */
export function xanT18aTySplit(c: unknown, ty: unknown, sv: unknown, sk0: unknown, st: unknown): unknown {
  const base = xanT18aBase(sk0);
  const ms = xanT18aMembers(base);
  const vs = xanListMap(
    ((m) => {
      return xanT18aCm(c, m);
    }),
    ms
  );
  if (al_truthy(xanListAllP(
    ((v) => {
      return al_eq(v, sym("yes"));
    }),
    vs
  ))) {
    return cons(true, [[[sv, sk0, st]], null]);
  } else if (al_truthy(xanListAllP(
    ((v) => {
      return al_eq(v, sym("no"));
    }),
    vs
  ))) {
    return cons(true, [null, [st]]);
  } else if (al_truthy(xanListAnyP(
    ((m) => {
      return xanT18aRecKindP(m);
    }),
    ms
  ))) {
    return cons(
      null,
      ("Unmodelled type pattern " + formatSexp(ty) + " against a value of kind " + al_str(base) + " (structural record member)")
    );
  } else {
    const fp = xanT18aFindPred(xanT18aPreds(), ms, vs);
    if ((!(fp === null))) {
      return xanT18aTySplitPred(head(fp), tail(fp), sv, base, xanMakeUnionKind(xanT18aYesMembers(ms, vs, null)), st);
    } else if (al_truthy(xanT18aNominalMembersP(ms, vs))) {
      return xanT18aMemberSplit(sv, ms, vs, st);
    } else {
      return xanT18aTySplitCls(c, ty, sv, base, st);
    }
  }
}

/** Members that are pairwise-disjoint runtime classes decided by the verdicts: distinct struct / data types and nil. */
// local
function xanT18aNominalMembersP(ms: unknown, vs: unknown): boolean {
  return (
    al_truthy(xanListAllP(
      ((v) => {
        return al_bool((!(al_eq(v, sym("maybe")))));
      }),
      vs
    ))
      ? xanListAllP(
        ((m) => {
          return (
            al_eq(m, sym("null")) ||
            (
              pairp(m) &&
              (
                (al_eq(head(m), sym("struct")) || al_eq(head(m), sym("data"))) &&
                (al_bool((tail(tail(m)) === null)) && al_bool((!al_truthy(xanT18aRecKindP(m)))))
              )
            )
          );
        }),
        ms
      )
      : null
  );
}

/**
 * Case split on which member a value of a union of disjoint nominal types holds: a member-index term keyed by the
 * exact member list (a value holds exactly one of them), so a later test of the same scrutinee closes the split.
 */
// local
function xanT18aMemberSplit(sv: unknown, ms: unknown, vs: unknown, st: unknown): unknown {
  const root = xanVcNarrowRootVid(sv, al_at(st, 1n));
  const ir = xanStApp(st, ("t18a-member:" + formatSexp(ms)), sym("t18a-member"), [root], sym("int"));
  return xanT18aMemberStates(sv, head(ir), ms, vs, 0n, tail(ir), null, null);
}

/** One state per member: matched members bind the value narrowed to that member, the others fall through. */
// local
function xanT18aMemberStates(sv: unknown, mid: bigint, ms: unknown, vs: unknown, i: bigint, st: unknown, macc: unknown, facc: unknown): unknown {
  if ((ms === null)) {
    return xanLetOk((fp(xanVcPruneStates(reverse(facc), null)))(), cons(true, [reverse(macc), fp]));
  } else {
    const si = xanStAddEqInt(st, xanLinAdd(xanLinVar(mid), xanLinConst((0n - i))));
    return xanLetOk(
      (pr(xanVcPruneStates([si], null)))(),
      ((pr === null) ? xanT18aMemberStates(sv, mid, tail(ms), tail(vs), al_wrap((i + 1n)), st, macc, facc) : (al_eq(head(vs), sym("yes")) ? xanT18aMemberStates(sv, mid, tail(ms), tail(vs), al_wrap((i + 1n)), st, cons(xanT18aNarrow(sv, head(ms), head(pr)), macc), facc) : xanT18aMemberStates(sv, mid, tail(ms), tail(vs), al_wrap((i + 1n)), st, macc, cons(head(pr), facc))))
    );
  }
}

/**
 * Exact-predicate split: the matched side narrows to the `yes` members (an unchecked `bool` stays unvalidated);
 * the rejected side is case-split on the runtime tags of the `no` members, so later arms can close it.
 */
// local
function xanT18aTySplitPred(op: unknown, pol: boolean, sv: unknown, base: unknown, nk: unknown, st: unknown): unknown {
  return xanLetOk(
    (r(xanT18aPredSplit(op, sv, base, st)))(),
    (() => {
      const ms = (al_truthy(pol) ? al_at(r, 0n) : al_at(r, 1n));
      const fs = (al_truthy(pol) ? al_at(r, 1n) : al_at(r, 0n));
      const k = (al_truthy(xanBoolOrOptBoolP(nk)) ? xanUtdKind(nk) : nk);
      const tags = xanT18aNoTags(xanT18aMembers(base), xanListMap(
        ((m) => {
          return xanT18aCmOrYes(op, pol, m);
        }),
        xanT18aMembers(base)
      ), null);
      return xanLetOk(
        (fs2(((tags === null) ? cons(true, fs) : xanT18aTagSplit(sv, fs, tags, null))))(),
        cons(true, [xanT18aNarrowAll(sv, k, ms, null), fs2])
      );
    })()
  );
}

/** Membership of `m` on the rejected side of `(op v)` with polarity `pol`: `no` when the predicate selects it. */
// local
function xanT18aCmOrYes(op: unknown, pol: boolean, m: unknown): unknown {
  const p = al_eq(xanPredKindMatch(op, m), sym("yes"));
  if (al_eq(p, pol)) {
    return sym("yes");
  } else {
    return sym("no");
  }
}

/** Distinct runtime tags of the rejected members, or nil when one has none (then no case split is made). */
// local
function xanT18aNoTags(ms: unknown, vs: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else if (al_eq(head(vs), sym("yes"))) {
    return xanT18aNoTags(tail(ms), tail(vs), acc);
  } else {
    const tg = xanKindDisjointTag(head(ms));
    if ((tg === null)) {
      return null;
    } else if (al_truthy(member(tg, acc))) {
      return xanT18aNoTags(tail(ms), tail(vs), acc);
    } else {
      return xanT18aNoTags(tail(ms), tail(vs), cons(tg, acc));
    }
  }
}

/** One state per possible runtime tag of the value (a validated union holds one of its members' tags). */
// local
function xanT18aTagSplit(sv: unknown, sts: unknown, tags: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return xanVcPruneStates(reverse(acc), null);
  } else {
    const root = xanVcNarrowRootVid(sv, al_at(head(sts), 1n));
    return xanT18aTagSplit(sv, tail(sts), tags, xanRevAppend(
      xanListMap(
        ((tg) => {
          return xanStAssertValTagEq(head(sts), root, tg);
        }),
        tags
      ),
      acc
    ));
  }
}

/** Class-test split: the matched side gets the class's natural kind (its runtime test establishes it). */
// local
function xanT18aTySplitCls(c: unknown, ty: unknown, sv: unknown, base: unknown, st: unknown): unknown {
  const nk = xanT18aNatKind(c);
  if ((nk === null)) {
    return cons(
      null,
      ("Unmodelled type pattern " + formatSexp(ty) + " against a value of kind " + al_str(base))
    );
  } else {
    return xanLetOk(
      (r(xanT18aClsSplit(c, ty, sv, base, st)))(),
      cons(
        true,
        [xanT18aSameInt(sv, base, xanT18aNarrowAll(sv, nk, al_at(r, 0n), null), null), al_at(r, 1n)]
      )
    );
  }
}

/** A fixnum view of an exact-integer scrutinee equals it (LIA), as the `fixnump` narrowing of a typed `if` does. */
// local
function xanT18aSameInt(sv: unknown, base: unknown, brs: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return reverse(acc);
  } else if ((al_eq(al_at(head(brs), 1n), sym("int")) && al_truthy(xanIntKP(base)))) {
    const b = head(brs);
    return xanT18aSameInt(sv, base, tail(brs), cons(
      [
        al_at(b, 0n),
        sym("int"),
        xanStAddEqInt(al_at(b, 2n), xanLinAdd(xanLinVar(al_at(b, 0n)), xanLinVarC(sv, -1n)))
      ],
      acc
    ));
  } else {
    return xanT18aSameInt(sv, base, tail(brs), cons(head(brs), acc));
  }
}

/** Value kind of a map kind (`any` for a bare `map`). */
// local
function xanT18aMapVk(k: unknown): unknown {
  if ((pairp(k) && al_eq(head(k), sym("map")) && pairp(tail(k)))) {
    return tail(tail(k));
  } else {
    return sym("any");
  }
}

/** True for a bare or parameterized map kind. */
// local
function xanT18aMapKP(k: unknown): boolean {
  return (al_eq(k, sym("map")) || (pairp(k) && al_eq(head(k), sym("map"))));
}

/**
 * Map views of a scrutinee: `(cons t (vec rows fall-states))`, each row `(vec map-term value-kind st)`. A value
 * that may not be a map is split on `mapp` first; a structural record (struct-encoded) fails closed.
 */
// local
function xanT18aMapView(sv: unknown, sk0: unknown, st: unknown): unknown {
  const base = xanT18aBase(sk0);
  const ms = xanT18aMembers(base);
  const maps = xanT18aFilter(((m) => {
    return xanT18aMapKP(m);
  }), ms);
  const anyp = xanListAnyP(
    ((m) => {
      return xanT18aOpaqueP(m);
    }),
    ms
  );
  if (al_truthy(xanT18aMapKP(base))) {
    return cons(true, [[[sv, xanT18aMapVk(base), st]], null]);
  } else if (al_truthy(xanListAnyP(
    ((m) => {
      return xanT18aRecKindP(m);
    }),
    ms
  ))) {
    return cons(
      null,
      ("Unmodelled record pattern on a structural record value of kind " + al_str(base) + " (alien-verify models record patterns over map values)")
    );
  } else if (((maps === null) && (!al_truthy(anyp)))) {
    return cons(true, [null, [st]]);
  } else {
    const mk = (((!al_truthy(anyp)) && (tail(maps) === null)) ? head(maps) : sym("map"));
    return xanLetOk(
      (r(xanT18aPredSplit(sym("mapp"), sv, base, st)))(),
      cons(
        true,
        [
          xanListMap(
            ((b) => {
              return [al_at(b, 0n), xanT18aMapVk(mk), al_at(b, 2n)];
            }),
            xanT18aNarrowAll(sv, mk, al_at(r, 0n), null)
          ),
          al_at(r, 1n)
        ]
      )
    );
  }
}

/** Keep the elements satisfying `pred`. */
// local
function xanT18aFilter(pred: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(pred(head(xs)))) {
    return cons(head(xs), xanT18aFilter(pred, tail(xs)));
  } else {
    return xanT18aFilter(pred, tail(xs));
  }
}

/** A member kind that says nothing about the runtime value (`any`, a type parameter or an unvalidated kind). */
// local
function xanT18aOpaqueP(m: unknown): boolean {
  return (
    al_eq(m, sym("any"))
      ? true
      : ((pairp(m) && al_eq(head(m), sym("tparam"))) ? true : xanUtdP(m))
  );
}

/** Match a sub-pattern against one value on one state (field values are never trusted invariant carriers). */
// local
function xanT18aSub(p: unknown, vid: unknown, k: unknown, env: unknown, st: unknown, genv: unknown): unknown {
  return xanVcMatchArmSts(p, vid, k, env, [st], genv, null, null, null, null);
}

/** Pending defaults of an arm, in written order, under a reserved environment key. */
// local
function xanT18aPendKey(): unknown {
  return sym("__xt18a_pend");
}

/** Rows `(vec env st present-count)` from matched `(env . st)` pairs. */
// local
function xanT18aRows(ests: unknown, cnt: bigint, acc: unknown): unknown {
  if ((ests === null)) {
    return acc;
  } else {
    return xanT18aRows(tail(ests), cnt, cons([head(head(ests)), tail(head(ests)), cnt], acc));
  }
}

/**
 * One field on one row: probe presence (`map-has`, the same term user code reads) and the value, then apply the
 * field's mode. Returns `(cons t (vec rows fall-states))`.
 */
// local
function xanT18aFieldRow(k: unknown, mode: unknown, idx: bigint, sub: unknown, mid: unknown, vk: unknown, row: unknown, genv: unknown): unknown {
  const env = al_at(row, 0n);
  const cnt = al_at(row, 2n);
  const kr = xanStLit(al_at(row, 1n), k, sym("sym"));
  const hr = xanStApp(tail(kr), "map-has", sym("map-has"), [mid, head(kr)], sym("bool"));
  const vr = xanStApp(tail(hr), "t18a-map-get", sym("t18a-map-get"), [mid, head(kr)], vk);
  const s0 = tail(vr);
  const uk = xanUtdKind(vk);
  return xanLetOk(
    (ps(xanVcPruneStates([xanStAddTne(s0, head(hr), xanStFalseId())], null)))(as(xanVcPruneStates([xanStAddTeq(s0, head(hr), xanStFalseId())], null))),
    (al_eq(mode, sym("dflt")) ? cons(
      true,
      [
        xanAppendFast(
          xanListMap(
            ((s) => {
              return [(al_eq(sub, sym("_")) ? env : mapPut(env, sub, cons(head(vr), uk))), s, al_wrap((cnt + 1n))];
            }),
            ps
          ),
          xanListMap(
            ((s) => {
              return [
                mapPut(env, xanT18aPendKey(), xanAppendFast(al_map_get_or(env, xanT18aPendKey(), null), [cons(sub, idx)])),
                s,
                cnt
              ];
            }),
            as
          )
        ),
        null
      ]
    ) : xanT18aFieldSub(mode, sub, head(vr), uk, env, cnt, ps, as, genv))
  );
}

/**
 * Required / optional field: the sub-pattern runs on the present value; an absent optional key matches it
 * against nil, an absent required key falls through.
 */
// local
function xanT18aFieldSub(mode: unknown, sub: unknown, vid: unknown, uk: unknown, env: unknown, cnt: bigint, ps: unknown, as: unknown, genv: unknown): unknown {
  return xanLetOk(
    (pr(((ps === null) ? cons(true, [null, null]) : xanT18aSub(sub, vid, uk, env, head(ps), genv))))(
      ar(
        (
          ((as === null) || al_eq(mode, sym("req")))
            ? cons(true, [null, null])
            : xanT18aSub(sub, xanStFalseId(), sym("null"), env, head(as), genv)
        )
      )
    ),
    cons(
      true,
      [
        xanT18aRows(al_at(ar, 0n), cnt, xanT18aRows(al_at(pr, 0n), al_wrap((cnt + 1n)), null)),
        xanAppendFast(al_at(pr, 1n), xanAppendFast(al_at(ar, 1n), (al_eq(mode, sym("req")) ? as : null)))
      ]
    )
  );
}

/** Apply one field to every row. */
// local
function xanT18aFieldRows(f: unknown, mid: unknown, vk: unknown, rows: unknown, genv: unknown, racc: unknown, facc: unknown): unknown {
  if ((rows === null)) {
    return cons(true, [racc, facc]);
  } else {
    const spec = head(tail(head(tail(f))));
    return xanLetOk(
      (r(xanT18aFieldRow(nth(0n, spec), nth(1n, spec), nth(2n, spec), nth(2n, f), mid, vk, head(rows), genv)))(),
      xanT18aFieldRows(f, mid, vk, tail(rows), genv, xanAppendFast(racc, al_at(r, 0n)), xanAppendFast(facc, al_at(r, 1n)))
    );
  }
}

/** Apply the fields in written order (a nested record's probes run only on rows where its parent field matched). */
// local
function xanT18aFields(fs: unknown, mid: unknown, vk: unknown, rows: unknown, genv: unknown, facc: unknown): unknown {
  if (((fs === null) || (rows === null))) {
    return cons(true, [rows, facc]);
  } else {
    return xanLetOk(
      (r(xanT18aFieldRows(head(fs), mid, vk, rows, genv, null, null)))(),
      xanT18aFields(tail(fs), mid, vk, al_at(r, 0n), genv, xanAppendFast(facc, al_at(r, 1n)))
    );
  }
}

/**
 * Number of distinct literal keys a state's hypotheses prove present in map term `mid` (`map-has` terms
 * recorded as not false): a sound lower bound on the map's length.
 */
// local
function xanT18aKnownKeys(mid: unknown, st: unknown): unknown {
  return xanProperListLen(xanT18aKnownLoop(mid, al_at(st, 1n), al_at(st, 5n), null));
}

/** Loop of xan-t18a-known-keys over the term-disequality hypotheses. */
// local
function xanT18aKnownLoop(mid: unknown, terms: unknown, tnes: unknown, acc: unknown): unknown {
  if ((tnes === null)) {
    return acc;
  } else {
    const p = head(tnes);
    const hid = ((tail(p) === xanStFalseId()) ? head(p) : ((head(p) === xanStFalseId()) ? tail(p) : -1n));
    const d = (terms.has(hid) ? (terms.get(hid) ?? null) : null);
    const kid = (
      ((!(d === null)) &&
        al_eq(al_at(d, 0n), sym("app")) &&
        al_eq(al_at(d, 1n), sym("map-has")) &&
        pairp(al_at(d, 2n)) &&
        (head(al_at(d, 2n)) === mid) &&
        pairp(tail(al_at(d, 2n))) &&
        al_truthy(xanT18aLitSymTermP(head(tail(al_at(d, 2n))), terms)))
        ? head(tail(al_at(d, 2n)))
        : null
    );
    return xanT18aKnownLoop(mid, terms, tail(tnes), (((kid === null) || al_truthy(member(kid, acc))) ? acc : cons(kid, acc)));
  }
}

/** True for a hash-consed symbol literal term (distinct ids are distinct symbols). */
// local
function xanT18aLitSymTermP(tid: unknown, terms: unknown): boolean {
  const d = (terms.has(tid) ? (terms.get(tid) ?? null) : null);
  return (
    al_bool((!(d === null))) &&
    (
      al_eq(al_at(d, 0n), sym("app")) &&
      (
        pairp(al_at(d, 1n)) &&
        (
          al_eq(head(al_at(d, 1n)), sym("lit")) &&
          (
            symbolp(tail(al_at(d, 1n))) &&
            (al_bool((!(tail(al_at(d, 1n)) === null))) && al_eq(al_at(d, 3n), sym("sym")))
          )
        )
      )
    )
  );
}

/**
 * Closed record: the map's length equals the number of listed keys present on the row (and is at least the
 * number of distinct keys the path already proves present).
 */
// local
function xanT18aClosedRows(mid: unknown, rows: unknown, macc: unknown, facc: unknown): unknown {
  if ((rows === null)) {
    return cons(true, [macc, facc]);
  } else {
    const row = head(rows);
    const cnt = al_at(row, 2n);
    const lr = xanStApp(al_at(row, 1n), "t18a-map-len", sym("t18a-map-len"), [mid], sym("int"));
    const lid = head(lr);
    const s1 = xanStAddLe(tail(lr), xanLinAdd(xanLinVarC(lid, -1n), xanLinConst(xanT18aKnownKeys(mid, tail(lr)))));
    return xanLetOk(
      (mp(xanVcPruneStates([xanStAddEqInt(s1, xanLinAdd(xanLinVar(lid), xanLinConst((0n - cnt))))], null)))(
        fp(
          xanVcPruneStates(
            [
              xanStAddLe(s1, xanLinAdd(xanLinVar(lid), xanLinConst((1n - cnt)))),
              xanStAddLe(s1, xanLinAdd(xanLinVarC(lid, -1n), xanLinConst((cnt + 1n))))
            ],
            null
          )
        )
      ),
      xanT18aClosedRows(mid, tail(rows), xanAppendFast(
        macc,
        xanListMap(
          ((s) => {
            return cons(al_at(row, 0n), s);
          }),
          mp
        )
      ), xanAppendFast(facc, fp))
    );
  }
}

/** A record pattern on one map view. */
// local
function xanT18aRecRow(closed: unknown, fs: unknown, mv: unknown, env: unknown, genv: unknown): unknown {
  return xanLetOk(
    (r(xanT18aFields(fs, al_at(mv, 0n), al_at(mv, 1n), [[env, al_at(mv, 2n), 0n]], genv, null)))(),
    (
      al_truthy(closed)
        ? xanLetOk(
          (c(xanT18aClosedRows(al_at(mv, 0n), al_at(r, 0n), null, null)))(),
          cons(true, [al_at(c, 0n), xanAppendFast(al_at(r, 1n), al_at(c, 1n))])
        )
        : cons(
          true,
          [
            xanListMap(
              ((row) => {
                return cons(al_at(row, 0n), al_at(row, 1n));
              }),
              al_at(r, 0n)
            ),
            al_at(r, 1n)
          ]
        )
    )
  );
}

/** A record pattern on every map view. */
// local
function xanT18aRecViews(closed: unknown, fs: unknown, mvs: unknown, env: unknown, genv: unknown, macc: unknown, facc: unknown): unknown {
  if ((mvs === null)) {
    return cons(true, [macc, facc]);
  } else {
    return xanLetOk(
      (r(xanT18aRecRow(closed, fs, head(mvs), env, genv)))(),
      xanT18aRecViews(closed, fs, tail(mvs), env, genv, xanAppendFast(macc, al_at(r, 0n)), xanAppendFast(facc, al_at(r, 1n)))
    );
  }
}

/** True for a pattern this shard models (`__xt18a_end` is the typed-match fallthrough marker). */
export function xanT18aPatP(pat: unknown): boolean {
  return (
    al_eq(pat, sym("__xt18a_end"))
      ? true
      : al_or(xanT18aNewPatP(pat), () => (pairp(pat) && al_eq(head(pat), sym("__xt18a_srec"))))
  );
}

/** Match a Wave-T18A pattern on one state: `(cons t (vec matched-(env . st) fall-states))` like xan-vc-match-pat. */
export function xanT18aVcMatchPat(pat: unknown, sv: unknown, sk0: unknown, env: unknown, st: unknown, genv: unknown, trustInv: unknown): unknown {
  if (al_eq(pat, sym("__xt18a_end"))) {
    return cons(
      null,
      "Match failure: a typed match falls through every arm on a reachable path (runtime error \"Match failure\")"
    );
  } else if (al_eq(head(pat), sym("__xt18a_ty"))) {
    const ty = head(tail(head(tail(pat))));
    return xanLetOk(
      (c(xanT18aTyClass(ty, genv)))(
        cs(xanT18aBoolCases(sv, sk0, st)),
        sp(xanT18aTySplitSts(c, ty, sv, sk0, cs, null, null))
      ),
      xanT18aTySubs(nth(2n, pat), al_at(sp, 0n), env, genv, trustInv, null, al_at(sp, 1n))
    );
  } else if (al_eq(head(pat), sym("__xt18a_srec"))) {
    return xanT18aVcSrec(pat, sv, sk0, env, st, genv);
  } else {
    return xanLetOk(
      (mv(xanT18aMapView(sv, sk0, st)))(r(xanT18aRecViews(al_eq(head(head(tail(head(tail(pat))))), sym("closed")), tail(tail(pat)), al_at(mv, 0n), env, genv, null, null))),
      cons(true, [al_at(r, 0n), xanAppendFast(al_at(mv, 1n), al_at(r, 1n))])
    );
  }
}

/** Type pattern split over several states: `(cons t (vec matched-values fall-states))` as `xan-t18a-ty-split`. */
// local
function xanT18aTySplitSts(c: unknown, ty: unknown, sv: unknown, sk0: unknown, sts: unknown, macc: unknown, facc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, [macc, facc]);
  } else {
    return xanLetOk(
      (r(xanT18aTySplit(c, ty, sv, sk0, head(sts))))(),
      xanT18aTySplitSts(c, ty, sv, sk0, tail(sts), xanAppendFast(macc, al_at(r, 0n)), xanAppendFast(facc, al_at(r, 1n)))
    );
  }
}

/**
 * Case split of a validated scrutinee with a `bool` member (a validated `bool` is exactly `t` or `nil`): the value is
 * `t` (symbol tag), `nil` (null tag) or, when other members remain, neither (tagged by those members when each has a
 * disjoint tag), so the `t` and `nil` arms of a typed match each close their half. An unvalidated value is not split.
 */
// local
function xanT18aBoolCases(sv: unknown, sk0: unknown, st: unknown): unknown {
  const ms = (al_truthy(xanUtdP(sk0)) ? null : xanT18aMembers(xanT18aBase(sk0)));
  if ((!(al_truthy(member(sym("bool"), ms))))) {
    return cons(true, [st]);
  } else {
    const root = xanVcNarrowRootVid(sv, al_at(st, 1n));
    const others = xanT18aFilter(((m) => {
      return al_bool((!(al_eq(m, sym("bool")))));
    }), ms);
    const tags = xanT18aNoTags(others, xanListMap(
      ((m) => {
        return sym("no");
      }),
      others
    ), null);
    const rest = xanT18aBoolNe(sv, root, st);
    const rs = ((others === null) ? null : ((tags === null) ? [rest] : xanListMap(
      ((tg) => {
        return xanStAssertValTagEq(rest, root, tg);
      }),
      tags
    )));
    return xanVcPruneStates(
      cons(
        xanT18aBoolIs(sv, root, xanStTrueId(), 3n, st),
        cons(xanT18aBoolIs(sv, root, xanStFalseId(), 14n, st), rs)
      ),
      null
    );
  }
}

/** State where the scrutinee (its narrowed view and root term alike, one runtime value) is the boolean term `b`. */
// local
function xanT18aBoolIs(sv: unknown, root: unknown, b: bigint, tag: bigint, st: unknown): unknown {
  return xanStAssertValTagEq(xanStAddTeq(xanStAddTeq(st, sv, b), root, b), root, tag);
}

/** State where the scrutinee is neither `t` nor `nil`. */
// local
function xanT18aBoolNe(sv: unknown, root: unknown, st: unknown): unknown {
  const s1 = xanStAddTne(xanStAddTne(st, sv, xanStTrueId()), sv, xanStFalseId());
  return xanStAddTne(xanStAddTne(s1, root, xanStTrueId()), root, xanStFalseId());
}

/**
 * The inner pattern of a type pattern on every narrowed value.
 * A value narrowed to a data type is expanded into its variants first, as the ADT match does for its scrutinee.
 */
// local
function xanT18aTySubs(p: unknown, brs: unknown, env: unknown, genv: unknown, trustInv: unknown, macc: unknown, facc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, [macc, facc]);
  } else {
    const b = head(brs);
    const k = al_at(b, 1n);
    const adt = (pairp(k) && al_eq(head(k), sym("data")));
    return xanLetOk(
      (sts(
        (
          al_truthy(adt)
            ? xanVcExpandAdtSts(al_at(b, 0n), k, [al_at(b, 2n)], genv, null)
            : cons(true, [al_at(b, 2n)])
        )
      ))(
        r(
          xanVcMatchArmSts(
            p,
            al_at(b, 0n),
            k,
            env,
            sts,
            genv,
            null,
            (al_truthy(trustInv) ? al_bool((!al_truthy(xanUtdP(k)))) : null),
            null,
            null
          )
        )
      ),
      xanT18aTySubs(p, tail(brs), env, genv, trustInv, xanAppendFast(macc, al_at(r, 0n)), xanAppendFast(facc, al_at(r, 1n)))
    );
  }
}

/** Synthetic guard carrying an arm's defaults: `(__xt18a_dg (__xt18a_ds d ...) guard)`. */
export function xanT18aDgP(g: unknown): boolean {
  return (
    pairp(g) &&
    (
      al_eq(head(g), sym("__xt18a_dg")) &&
      (pairp(tail(g)) && (pairp(head(tail(g))) && al_eq(head(head(tail(g))), sym("__xt18a_ds"))))
    )
  );
}

/** True when a clause guard is a real `:when` guard (not only the carrier of defaults). */
export function xanT18aRealGuardP(hasg: unknown, g: unknown): boolean {
  return (al_truthy(hasg) ? al_bool((!(al_truthy(xanT18aDgP(g)) && al_eq(nth(2n, g), true)))) : null);
}

/**
 * Guard phase of a match arm: phase 2 first (every pending default of each matched state, in written order,
 * evaluated in the scope enclosing the match), then the real `:when` guard. Returns `(cons t (run . guard-false))`.
 */
export function xanT18aGuardEsts(hasg: unknown, guard: unknown, ests: unknown, env: unknown, genv: unknown): unknown {
  if (al_truthy(xanT18aDgP(guard))) {
    return xanLetOk(
      (e2(xanT18aRunDflts(ests, tail(head(tail(guard))), env, genv, null)))(),
      (
        al_eq(nth(2n, guard), true)
          ? cons(true, cons(e2, null))
          : xanVcEvalGuardEsts(nth(2n, guard), e2, genv, null, null)
      )
    );
  } else if (al_truthy(xanListAnyP(
    ((es) => {
      return al_bool(head(es).has(xanT18aPendKey()));
    }),
    ests
  ))) {
    return cons(null, "Internal verifier error: record pattern defaults without their carrier guard");
  } else if (al_truthy(hasg)) {
    return xanVcEvalGuardEsts(guard, ests, genv, null, null);
  } else {
    return cons(true, cons(ests, null));
  }
}

/** Run the pending defaults of every matched state. */
// local
function xanT18aRunDflts(ests: unknown, ds: unknown, env: unknown, genv: unknown, acc: unknown): unknown {
  if ((ests === null)) {
    return cons(true, acc);
  } else {
    const es = head(ests);
    const pend = al_map_get_or(head(es), xanT18aPendKey(), null);
    return xanLetOk(
      (r(xanT18aRunPend(pend, ds, env, [cons(mapDel(head(es), xanT18aPendKey()), tail(es))], genv)))(),
      (
        (al_wrap((xanProperListLen(acc) + xanProperListLen(r))) > 128n)
          ? cons(null, "Verification failed: branch limit (128) exceeded")
          : xanT18aRunDflts(tail(ests), ds, env, genv, xanAppendFast(acc, r))
      )
    );
  }
}

/** Evaluate pending defaults `(binder . index)` in order on every state, binding each result. */
// local
function xanT18aRunPend(pend: unknown, ds: unknown, env: unknown, ests: unknown, genv: unknown): unknown {
  if ((pend === null)) {
    return cons(true, ests);
  } else {
    return xanLetOk(
      (r(xanT18aEvalDflt(head(head(pend)), nth(tail(head(pend)), ds), env, ests, genv, null)))(),
      xanT18aRunPend(tail(pend), ds, env, r, genv)
    );
  }
}

/** One default on every state: evaluated with the enclosing environment, bound into the arm's environment. */
// local
function xanT18aEvalDflt(b: unknown, d: unknown, env: unknown, ests: unknown, genv: unknown, acc: unknown): unknown {
  if ((ests === null)) {
    return cons(true, acc);
  } else {
    const es = head(ests);
    return xanLetOk(
      (brs(xanVcEval(d, env, tail(es), genv, null)))(),
      xanT18aEvalDflt(b, d, env, tail(ests), genv, xanAppendFast(
        acc,
        xanListMap(
          ((br) => {
            return cons(
              (al_eq(b, sym("_")) ? head(es) : mapPut(head(es), b, cons(al_at(br, 0n), al_at(br, 1n)))),
              al_at(br, 2n)
            );
          }),
          brs
        )
      ))
    );
  }
}

/** A typed match carries the `__xt18a_end` arm (its static exhaustiveness belongs to the compiler's checker). */
export function xanT18aTypedClsP(cls: unknown): boolean {
  return (
    pairp(cls)
      ? xanListAnyP(
        ((cl) => {
          return (pairp(cl) && al_eq(head(cl), sym("__xt18a_end")));
        }),
        cls
      )
      : null
  );
}

/** Pattern heads the audit walks as structure: record, field and type encodings. */
export function xanT18aPatHeadP(hd: unknown): boolean {
  return (
    al_eq(hd, sym("__xt18a_rec")) ||
    (
      al_eq(hd, sym("__xt18a_f")) ||
      (
        al_eq(hd, sym("__xt18a_ty")) ||
        (al_eq(hd, sym("__xt18a_srec")) || al_eq(hd, sym("__xt18a_sf")))
      )
    )
  );
}

/** Expression heads of the synthetic default carrier. */
export function xanT18aExprHeadP(hd: unknown): boolean {
  return (al_eq(hd, sym("__xt18a_dg")) || al_eq(hd, sym("__xt18a_ds")));
}

/**
 * True when every arm of a match can run on a structural record scrutinee: record, type, wildcard and
 * fallthrough-marker patterns only.
 */
export function xanT18aT15ArmsP(cls: unknown): boolean {
  return xanListAllP(
    ((cl) => {
      return (
        pairp(cl)
          ? (() => {
            const p = head(cl);
            return (al_eq(p, sym("_")) ? true : (al_eq(p, sym("__xt18a_end")) ? true : xanT18aNewPatP(p)));
          })()
          : null
      );
    }),
    cls
  );
}

/**
 * Wave-T15 delegation for `(match r ...)` on a record value `r`: record patterns are resolved against the record's
 * declared fields (accessors, presence flags, closedness) and the arms are rewritten by the Wave-T15 walker.
 */
export function xanT18aT15Match(e: unknown, sr: unknown, wenv: unknown, want: unknown): unknown {
  const rc = al_at(wenv, 1n);
  const cls = xanListMap(
    ((cl) => {
      return cons(xanT18aT15Pat(head(cl), al_at(sr, 2n), rc), tail(cl));
    }),
    tail(tail(e))
  );
  const r = xanT15RwArms(cls, wenv, want, true, null, null);
  if ((al_at(r, 0n) === null)) {
    return r;
  } else {
    return xanT15Ok(cons(sym("match"), cons(al_at(sr, 1n), al_at(r, 1n))), xanT15JoinKinds(al_at(r, 2n)));
  }
}

/** Resolve one pattern against record shape `sname` (other patterns are kept). */
// local
function xanT18aT15Pat(p: unknown, sname: string, rc: unknown): unknown {
  if ((pairp(p) && al_eq(head(p), sym("__xt18a_ty")))) {
    return [sym("__xt18a_ty"), head(tail(p)), xanT18aT15Pat(nth(2n, p), sname, rc)];
  } else if ((pairp(p) && al_eq(head(p), sym("__xt18a_rec")) && (al_at(rc, 1n)).has(sname))) {
    const ri = ((al_at(rc, 1n)).get(sname) ?? null);
    const fs = tail(tail(p));
    const listed = xanListMap(
      ((f) => {
        return al_str(head(head(tail(head(tail(f))))));
      }),
      fs
    );
    return cons(
      sym("__xt18a_srec"),
      cons(
        [
          sym("quote"),
          [
            al_eq(head(head(tail(head(tail(p))))), sym("closed")),
            al_at(ri, 1n),
            xanT18aT15Unlisted(ri, al_at(ri, 2n), listed, null)
          ]
        ],
        xanListMap(
          ((f) => {
            return xanT18aT15Field(f, ri, rc);
          }),
          fs
        )
      )
    );
  } else {
    return p;
  }
}

/**
 * Presence of every declared key a pattern does not list: `t` (required, always present), `(slot accessor)` (a
 * never-nil optional key) or its flag accessor.
 */
// local
function xanT18aT15Unlisted(ri: unknown, fs: unknown, listed: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else if (al_truthy(member(al_at(head(fs), 0n), listed))) {
    return xanT18aT15Unlisted(ri, tail(fs), listed, acc);
  } else {
    return xanT18aT15Unlisted(ri, tail(fs), listed, cons(
      (al_truthy(al_at(head(fs), 1n)) ? true : (al_truthy(xanT15NonnilTyP(al_at(head(fs), 2n))) ? [sym("slot"), xanT15RecOp(al_at(ri, 0n), xanT15Kfield(al_at(head(fs), 3n)))] : xanT15RecOp(al_at(ri, 0n), xanT15Hfield(al_at(head(fs), 3n))))),
      acc
    ));
  }
}

/**
 * One field: `(__xt18a_sf (quote (k mode idx value-accessor presence-accessor)) sub)`; an undeclared key has no
 * accessors, a required key no presence flag, and an optional key of a never-nil type is present exactly when its
 * slot is non-nil (`slot`, the Wave-T15 get-or rule); a record sub-pattern of a record-typed field is resolved too.
 */
// local
function xanT18aT15Field(f: unknown, ri: unknown, rc: unknown): unknown {
  const spec = head(tail(head(tail(f))));
  const k = al_str(head(spec));
  const fd = xanT18aT15FieldOf(al_at(ri, 2n), k);
  const kacc = ((fd === null) ? null : xanT15RecOp(al_at(ri, 0n), xanT15Kfield(al_at(fd, 3n))));
  const hacc = (((fd === null) || al_truthy(al_at(fd, 1n))) ? null : (al_truthy(xanT15NonnilTyP(al_at(fd, 2n))) ? sym("slot") : xanT15RecOp(al_at(ri, 0n), xanT15Hfield(al_at(fd, 3n)))));
  const fty = ((fd === null) ? null : al_at(fd, 2n));
  const sub = (
    (symbolp(fty) && (!(fty === null)) && (al_at(rc, 1n)).has(al_str(fty)))
      ? xanT18aT15Pat(nth(2n, f), al_str(fty), rc)
      : nth(2n, f)
  );
  return [sym("__xt18a_sf"), [sym("quote"), [head(spec), nth(1n, spec), nth(2n, spec), kacc, hacc]], sub];
}

/** Declared field of a record shape by key. */
// local
function xanT18aT15FieldOf(fs: unknown, k: string): unknown {
  if ((fs === null)) {
    return null;
  } else if (al_equal(al_at(head(fs), 0n), k)) {
    return head(fs);
  } else {
    return xanT18aT15FieldOf(tail(fs), k);
  }
}

/** Evaluate accessor `acc` on the scrutinee through a reserved binder, reusing the struct model's facts. */
// local
function xanT18aAccEnv(sv: unknown, sk: unknown, env: unknown): unknown {
  return mapPut(env, sym("__xt18a_s"), cons(sv, sk));
}

/** One resolved field on one row `(vec env st)`: returns `(cons t (vec rows fall-states))`. */
// local
function xanT18aSfieldRow(spec: unknown, sub: unknown, sv: unknown, sk: unknown, rclosed: boolean, row: unknown, genv: unknown): unknown {
  const env = al_at(row, 0n);
  const st = al_at(row, 1n);
  const mode = nth(1n, spec);
  const kacc = nth(3n, spec);
  const hacc = nth(4n, spec);
  if (((kacc === null) && (!al_truthy(rclosed)))) {
    return cons(
      null,
      ("Unmodelled record pattern: key " + al_str(head(spec)) + " is not declared by an open record type")
    );
  } else if ((kacc === null)) {
    return xanT18aSfieldAbsent(spec, sub, env, st, genv);
  } else if (al_eq(hacc, sym("slot"))) {
    return xanT18aSfieldSlot(spec, sub, sv, sk, env, st, genv);
  } else {
    return xanLetOk(
      (pr(
        (
          (hacc === null)
            ? cons(true, cons([st], null))
            : xanVcEvalCond([hacc, sym("__xt18a_s")], xanT18aAccEnv(sv, sk, env), st, genv)
        )
      ))(
        vr(xanT18aSfieldPresent(spec, sub, sv, sk, env, head(pr), genv, null, null)),
        ar(xanT18aSfieldAbsentAll(spec, sub, env, tail(pr), genv, null, null))
      ),
      cons(
        true,
        [xanAppendFast(al_at(vr, 0n), al_at(ar, 0n)), xanAppendFast(al_at(vr, 1n), al_at(ar, 1n))]
      )
    );
  }
}

/** Never-nil optional field: read the slot once; its nil side is the absent key, its non-nil side the present value. */
// local
function xanT18aSfieldSlot(spec: unknown, sub: unknown, sv: unknown, sk: unknown, env: unknown, st: unknown, genv: unknown): unknown {
  return xanLetOk(
    (brs(xanVcEval([nth(3n, spec), sym("__xt18a_s")], xanT18aAccEnv(sv, sk, env), st, genv, null)))(vs(xanT18aViewsAll(brs, genv, null))),
    (() => {
      const nils = xanT18aFilter(((v) => {
        return al_eq(al_at(v, 1n), sym("null"));
      }), vs);
      const vals = xanT18aFilter(((v) => {
        return al_bool((!(al_eq(al_at(v, 1n), sym("null")))));
      }), vs);
      return xanLetOk(
        (pr(xanT18aSfieldViews(nth(1n, spec), sub, env, vals, genv, null, null)))(
          ar(
            xanT18aSfieldAbsentAll(spec, sub, env, xanListMap(
              ((v) => {
                return al_at(v, 2n);
              }),
              nils
            ), genv, null, null)
          )
        ),
        cons(
          true,
          [xanAppendFast(al_at(pr, 0n), al_at(ar, 0n)), xanAppendFast(al_at(pr, 1n), al_at(ar, 1n))]
        )
      );
    })()
  );
}

/** Non-nil views of every read branch. */
// local
function xanT18aViewsAll(brs: unknown, genv: unknown, acc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, acc);
  } else {
    return xanLetOk(
      (vs(xanT18aNonnullViews(head(brs), genv)))(),
      xanT18aViewsAll(tail(brs), genv, xanAppendFast(acc, vs))
    );
  }
}

/** Present field on every state: read the value and match (or bind) the sub-pattern. */
// local
function xanT18aSfieldPresent(spec: unknown, sub: unknown, sv: unknown, sk: unknown, env: unknown, sts: unknown, genv: unknown, racc: unknown, facc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, [racc, facc]);
  } else {
    return xanLetOk(
      (brs(xanVcEval([nth(3n, spec), sym("__xt18a_s")], xanT18aAccEnv(sv, sk, env), head(sts), genv, null)))(r(xanT18aSfieldBrs(nth(1n, spec), sub, env, brs, genv, null, null))),
      xanT18aSfieldPresent(spec, sub, sv, sk, env, tail(sts), genv, xanAppendFast(racc, al_at(r, 0n)), xanAppendFast(facc, al_at(r, 1n)))
    );
  }
}

/**
 * Match or bind the sub-pattern on every read value branch; a nullable slot is split on `null` first so the
 * non-nil side carries the narrowed kind (exact: a nil value simply matches the sub-pattern against nil).
 */
// local
function xanT18aSfieldBrs(mode: unknown, sub: unknown, env: unknown, brs: unknown, genv: unknown, racc: unknown, facc: unknown): unknown {
  if ((brs === null)) {
    return cons(true, [racc, facc]);
  } else {
    const b = head(brs);
    return xanLetOk(
      (vs(xanT18aNonnullViews(b, genv)))(),
      xanLetOk(
        (r(xanT18aSfieldViews(mode, sub, env, vs, genv, null, null)))(),
        xanT18aSfieldBrs(mode, sub, env, tail(brs), genv, xanAppendFast(racc, al_at(r, 0n)), xanAppendFast(facc, al_at(r, 1n)))
      )
    );
  }
}

/** Views `(vec vid kind st)` of a read value: itself, or for a nullable kind its nil and narrowed non-nil sides. */
// local
function xanT18aNonnullViews(b: unknown, genv: unknown): unknown {
  if ((!(al_truthy(xanOptKindP(xanStripUtd(al_at(b, 1n))))))) {
    return cons(true, [b]);
  } else {
    const env = mapPut(new Map(), sym("__xt18a_v"), cons(al_at(b, 0n), al_at(b, 1n)));
    return xanLetOk(
      (cr(xanVcEvalCond([sym("null"), sym("__xt18a_v")], env, al_at(b, 2n), genv)))(),
      (() => {
        const nn = xanVcNarrowNonnullEsts([sym("null"), sym("__xt18a_v")], null, xanVcTagEnv(env, tail(cr), null));
        return cons(
          true,
          xanAppendFast(
            xanListMap(
              ((s) => {
                return [xanStFalseId(), sym("null"), s];
              }),
              head(cr)
            ),
            xanListMap(
              ((es) => {
                const bk = (head(es).get(sym("__xt18a_v")) ?? null);
                return [head(bk), tail(bk), tail(es)];
              }),
              nn
            )
          )
        );
      })()
    );
  }
}

/** Match or bind the sub-pattern on each value view. */
// local
function xanT18aSfieldViews(mode: unknown, sub: unknown, env: unknown, vs: unknown, genv: unknown, racc: unknown, facc: unknown): unknown {
  if ((vs === null)) {
    return cons(true, [racc, facc]);
  } else if (al_eq(mode, sym("dflt"))) {
    const b = head(vs);
    return xanT18aSfieldViews(mode, sub, env, tail(vs), genv, cons(
      [(al_eq(sub, sym("_")) ? env : mapPut(env, sub, cons(al_at(b, 0n), al_at(b, 1n)))), al_at(b, 2n)],
      racc
    ), facc);
  } else {
    const b = head(vs);
    return xanLetOk(
      (r(xanVcMatchArmSts(sub, al_at(b, 0n), al_at(b, 1n), env, [al_at(b, 2n)], genv, null, null, null, null)))(),
      xanT18aSfieldViews(mode, sub, env, tail(vs), genv, xanAppendFast(
        racc,
        xanListMap(
          ((es) => {
            return [head(es), tail(es)];
          }),
          al_at(r, 0n)
        )
      ), xanAppendFast(facc, al_at(r, 1n)))
    );
  }
}

/** Absent field on every state. */
// local
function xanT18aSfieldAbsentAll(spec: unknown, sub: unknown, env: unknown, sts: unknown, genv: unknown, racc: unknown, facc: unknown): unknown {
  if ((sts === null)) {
    return cons(true, [racc, facc]);
  } else {
    return xanLetOk(
      (r(xanT18aSfieldAbsent(spec, sub, env, head(sts), genv)))(),
      xanT18aSfieldAbsentAll(spec, sub, env, tail(sts), genv, xanAppendFast(racc, al_at(r, 0n)), xanAppendFast(facc, al_at(r, 1n)))
    );
  }
}

/** Absent field on one state: a required key falls through, an optional one matches nil, a default is pending. */
// local
function xanT18aSfieldAbsent(spec: unknown, sub: unknown, env: unknown, st: unknown, genv: unknown): unknown {
  const mode = nth(1n, spec);
  if (al_eq(mode, sym("req"))) {
    return cons(true, [null, [st]]);
  } else if (al_eq(mode, sym("dflt"))) {
    return cons(
      true,
      [
        [
          [
            mapPut(env, xanT18aPendKey(), xanAppendFast(al_map_get_or(env, xanT18aPendKey(), null), [cons(sub, nth(2n, spec))])),
            st
          ]
        ],
        null
      ]
    );
  } else {
    return xanLetOk(
      (r(xanVcMatchArmSts(sub, xanStFalseId(), sym("null"), env, [st], genv, null, null, null, null)))(),
      cons(
        true,
        [
          xanListMap(
            ((es) => {
              return [head(es), tail(es)];
            }),
            al_at(r, 0n)
          ),
          al_at(r, 1n)
        ]
      )
    );
  }
}

/** Apply one resolved field to every row. */
// local
function xanT18aSfieldRows(f: unknown, sv: unknown, sk: unknown, rclosed: boolean, rows: unknown, genv: unknown, racc: unknown, facc: unknown): unknown {
  if ((rows === null)) {
    return cons(true, [racc, facc]);
  } else {
    return xanLetOk(
      (r(xanT18aSfieldRow(head(tail(head(tail(f)))), nth(2n, f), sv, sk, rclosed, head(rows), genv)))(),
      xanT18aSfieldRows(f, sv, sk, rclosed, tail(rows), genv, xanAppendFast(racc, al_at(r, 0n)), xanAppendFast(facc, al_at(r, 1n)))
    );
  }
}

/** Closed pattern on a closed record: every declared key the pattern does not list must be absent. */
// local
function xanT18aUnlistedRows(accs: unknown, sv: unknown, sk: unknown, rows: unknown, genv: unknown, facc: unknown): unknown {
  if (((accs === null) || (rows === null))) {
    return cons(true, [rows, facc]);
  } else if (al_eq(head(accs), true)) {
    return cons(
      true,
      [
        null,
        xanAppendFast(
          facc,
          xanListMap(
            ((r) => {
              return al_at(r, 1n);
            }),
            rows
          )
        )
      ]
    );
  } else if (pairp(head(accs))) {
    return xanLetOk(
      (r(xanT18aSlotRows(head(tail(head(accs))), sv, sk, rows, genv, null, null)))(),
      xanT18aUnlistedRows(tail(accs), sv, sk, al_at(r, 0n), genv, xanAppendFast(facc, al_at(r, 1n)))
    );
  } else {
    return xanLetOk(
      (r(xanT18aFlagRows(head(accs), sv, sk, rows, genv, null, null)))(),
      xanT18aUnlistedRows(tail(accs), sv, sk, al_at(r, 0n), genv, xanAppendFast(facc, al_at(r, 1n)))
    );
  }
}

/** Split rows on a never-nil optional slot: nil (absent) rows continue, non-nil (present) ones fall through. */
// local
function xanT18aSlotRows(kacc: unknown, sv: unknown, sk: unknown, rows: unknown, genv: unknown, racc: unknown, facc: unknown): unknown {
  if ((rows === null)) {
    return cons(true, [racc, facc]);
  } else {
    const row = head(rows);
    return xanLetOk(
      (brs(
        xanVcEval(
          [kacc, sym("__xt18a_s")],
          xanT18aAccEnv(sv, sk, al_at(row, 0n)),
          al_at(row, 1n),
          genv,
          null
        )
      ))(vs(xanT18aViewsAll(brs, genv, null))),
      xanT18aSlotRows(kacc, sv, sk, tail(rows), genv, xanAppendFast(
        racc,
        xanListMap(
          ((v) => {
            return [al_at(row, 0n), al_at(v, 2n)];
          }),
          xanT18aFilter(((v) => {
            return al_eq(al_at(v, 1n), sym("null"));
          }), vs)
        )
      ), xanAppendFast(
        facc,
        xanListMap(
          ((v) => {
            return al_at(v, 2n);
          }),
          xanT18aFilter(((v) => {
            return al_bool((!(al_eq(al_at(v, 1n), sym("null")))));
          }), vs)
        )
      ))
    );
  }
}

/** Split rows on a presence flag: absent rows continue, present ones fall through. */
// local
function xanT18aFlagRows(hacc: unknown, sv: unknown, sk: unknown, rows: unknown, genv: unknown, racc: unknown, facc: unknown): unknown {
  if ((rows === null)) {
    return cons(true, [racc, facc]);
  } else {
    const row = head(rows);
    return xanLetOk(
      (cr(xanVcEvalCond([hacc, sym("__xt18a_s")], xanT18aAccEnv(sv, sk, al_at(row, 0n)), al_at(row, 1n), genv)))(),
      xanT18aFlagRows(hacc, sv, sk, tail(rows), genv, xanAppendFast(
        racc,
        xanListMap(
          ((s) => {
            return [al_at(row, 0n), s];
          }),
          tail(cr)
        )
      ), xanAppendFast(facc, head(cr)))
    );
  }
}

/** A resolved record pattern on a structural record value (validated by its typed boundary). */
export function xanT18aVcSrec(pat: unknown, sv: unknown, sk0: unknown, env: unknown, st: unknown, genv: unknown): unknown {
  const spec = head(tail(head(tail(pat))));
  const pclosed = nth(0n, spec);
  const rclosed = nth(1n, spec);
  if ((!al_truthy(xanT18aRecKindP(sk0)))) {
    return cons(
      null,
      ("Unmodelled record pattern on a value of kind " + al_str(sk0) + " (a structural record is expected)")
    );
  } else if ((al_truthy(pclosed) && (!al_truthy(rclosed)))) {
    return cons(null, "Unmodelled record pattern: a closed pattern on an open record type");
  } else {
    return xanLetOk(
      (r(xanT18aSfields(tail(tail(pat)), sv, sk0, rclosed, [[env, st]], genv, null)))(
        c(
          (
            al_truthy(pclosed)
              ? xanT18aUnlistedRows(nth(2n, spec), sv, sk0, al_at(r, 0n), genv, null)
              : cons(true, [al_at(r, 0n), null])
          )
        )
      ),
      cons(
        true,
        [
          xanListMap(
            ((row) => {
              return cons(al_at(row, 0n), al_at(row, 1n));
            }),
            al_at(c, 0n)
          ),
          xanAppendFast(al_at(r, 1n), al_at(c, 1n))
        ]
      )
    );
  }
}

/** Apply the resolved fields in written order. */
// local
function xanT18aSfields(fs: unknown, sv: unknown, sk: unknown, rclosed: boolean, rows: unknown, genv: unknown, facc: unknown): unknown {
  if (((fs === null) || (rows === null))) {
    return cons(true, [rows, facc]);
  } else {
    return xanLetOk(
      (r(xanT18aSfieldRows(head(fs), sv, sk, rclosed, rows, genv, null, null)))(),
      xanT18aSfields(tail(fs), sv, sk, rclosed, al_at(r, 0n), genv, xanAppendFast(facc, al_at(r, 1n)))
    );
  }
}

