// [Alien pure view (ts) | 87 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** A bindable name: a symbol other than nil and t. */
// local
function xalT18aNameSymP(x: unknown): boolean {
  return (symbolp(x) && (al_bool((!(x === null))) && al_bool((!(al_eq(x, true))))));
}

/** Lowercased name of a non-nil symbol, or "" for anything else. */
// local
function xalT18aNm(x: unknown): string {
  if ((symbolp(x) && (!(x === null)))) {
    return stringDowncase(al_str(x));
  } else {
    return "";
  }
}

/** True for one of the four reserved optional-binding form names. */
export function xalT18aBformP(x: unknown): boolean {
  const s = xalT18aNm(x);
  return (
    al_equal(s, "if-some") ||
    (al_equal(s, "when-some") || (al_equal(s, "if-match") || al_equal(s, "when-match")))
  );
}

/** A bindable variable of a binding form: a name symbol that is not a keyword. */
// local
function xalT18aVarP(x: unknown): boolean {
  return (al_truthy(xalT18aNameSymP(x)) ? al_bool((!al_truthy(xalT15KwP(x)))) : null);
}

/** Shallow scan for a symbol spelling the reserved `__xt18a_` prefix; quoted data is skipped. */
// local
function xalT18aFindRes(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (pairp(head(stk))) {
    if (al_eq(head(head(stk)), sym("quote"))) {
      return xalT18aFindRes(tail(stk));
    } else {
      return xalT18aFindRes(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
    }
  } else if (al_truthy(xalStrContainsP(xalT18aNm(head(stk)), "__xt18a_"))) {
    return head(stk);
  } else {
    return xalT18aFindRes(tail(stk));
  }
}

/** Fast path: does the program spell any Wave-T18A head (`record`, `:` or a binding form) outside quoted data? */
// local
function xalT18aPresentP(stk: unknown): boolean {
  if ((stk === null)) {
    return null;
  } else if (pairp(head(stk))) {
    if (al_eq(head(head(stk)), sym("quote"))) {
      return xalT18aPresentP(tail(stk));
    } else {
      return xalT18aPresentP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
    }
  } else if (al_truthy((() => {
    const s = xalT18aNm(head(stk));
    return (al_equal(s, "record") ? true : (al_equal(s, ":") ? true : xalT18aBformP(head(stk))));
  })())) {
    return true;
  } else {
    return xalT18aPresentP(tail(stk));
  }
}

/** Wave-T18A pre-pass entry: reject reserved spellings, then validate and lower every form. */
export function xalT18aDesugar(forms: unknown): unknown {
  const rs = xalT18aFindRes([forms]);
  if ((!(rs === null))) {
    return cons(null, ("Reserved extractor name is not allowed in source: " + al_str(rs)));
  } else if ((!al_truthy(xalT18aPresentP([forms])))) {
    return cons(true, xalT18aAdtPass(forms, xalT18aVariants(forms, new Map())));
  } else {
    return xalLetOk(
      (fs(xalT18aDxList(forms, 0n, null)))(),
      xalT18aTyPass(xalT18aAdtPass(fs, xalT18aVariants(fs, new Map())), xalT18aTyCtx(fs, new Map(), new Map()), null, null)
    );
  }
}

/** Rewrite every element of a list at gensym depth `d`. */
// local
function xalT18aDxList(xs: unknown, d: bigint, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return cons(true, xalAppendFast(reverse(acc), xs));
  } else {
    return xalLetOk((e(xalT18aDx(head(xs), d)))(), xalT18aDxList(tail(xs), d, cons(e, acc)));
  }
}

/** Name a definition form binds, or nil. */
// local
function xalT18aDefName(e: unknown): unknown {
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
function xalT18aDx(e: unknown, d: bigint): unknown {
  if ((!(pairp(e) && al_truthy(xalProperListP(e))))) {
    return cons(true, e);
  } else if (al_eq(head(e), sym("quote"))) {
    return cons(true, e);
  } else if (al_truthy(xalT18aBformP(head(e)))) {
    return xalLetOk((lo(xalT18aLowerBform(e, d)))(), xalT18aDx(lo, al_wrap((d + 1n))));
  } else if (((al_truthy(xalT15cDefHeadP(head(e))) || al_eq(head(e), sym("defmacro"))) &&
    al_truthy(xalT18aBformP(xalT18aDefName(e))))) {
    return cons(null, ("Cannot redefine builtin/special op '" + xalT18aNm(xalT18aDefName(e)) + "'"));
  } else if (al_eq(head(e), sym("match"))) {
    return xalT18aDxMatch(e, d);
  } else if ((al_eq(head(e), sym("case")) && pairp(tail(e)))) {
    return xalLetOk(
      (k(xalT18aDx(head(tail(e)), d)))(cls(xalT18aDxCase(tail(tail(e)), d, null))),
      cons(true, cons(sym("case"), cons(k, cls)))
    );
  } else if (al_eq(head(e), sym("->>"))) {
    const bad = xalT18aBadStep(tail(e));
    if ((bad === null)) {
      return xalT18aDxList(e, d, null);
    } else {
      return cons(null, ("Invalid ->> step: " + formatSexp(bad)));
    }
  } else {
    return xalT18aDxList(e, d, null);
  }
}

/** `case` clauses: datums verbatim, bodies rewritten. */
// local
function xalT18aDxCase(cls: unknown, d: bigint, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return cons(true, reverse(acc));
  } else if ((!(pairp(head(cls)) && al_truthy(xalProperListP(head(cls)))))) {
    return xalT18aDxCase(tail(cls), d, cons(head(cls), acc));
  } else {
    return xalLetOk(
      (b(xalT18aDxList(tail(head(cls)), d, null)))(),
      xalT18aDxCase(tail(cls), d, cons(cons(head(head(cls)), b), acc))
    );
  }
}

/** First `->>` step headed by a binding form (a bad thread head, like every other special form), or nil. */
// local
function xalT18aBadStep(steps: unknown): unknown {
  if ((!pairp(steps))) {
    return null;
  } else if ((al_truthy(xalT18aBformP(head(steps))) ||
    (pairp(head(steps)) && al_truthy(xalT18aBformP(head(head(steps))))))) {
    return head(steps);
  } else {
    return xalT18aBadStep(tail(steps));
  }
}

/** Gensym `__xt18a_g<d>_<i>`: depth-indexed so a nested form never captures an outer one's temporaries. */
// local
function xalT18aGs(d: bigint, i: bigint): unknown {
  return stringToSymbol(("__xt18a_g" + al_str(d) + "_" + al_str(i)));
}

/** Validate one binding-list entry `(x e)` or `((x T) e)`. */
// local
function xalT18aBindOkP(b: unknown): boolean {
  return (
    pairp(b)
      ? (
        al_truthy(xalProperListP(b))
          ? (
            (xalProperListLen(b) === 2n)
              ? al_or(
                xalT18aVarP(head(b)),
                () => (
                  pairp(head(b))
                    ? (
                      al_truthy(xalProperListP(head(b)))
                        ? ((xalProperListLen(head(b)) === 2n) ? xalT18aVarP(head(head(b))) : null)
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
function xalT18aParseBinds(b: unknown, who: string): unknown {
  const msg = (who + ": expected (var expr) or ((var expr) ...) with valid variable symbols");
  if ((!(pairp(b) && al_truthy(xalProperListP(b))))) {
    return cons(null, msg);
  } else if (symbolp(head(b))) {
    if (al_truthy(xalT18aBindOkP(b))) {
      return cons(true, [b]);
    } else {
      return cons(null, msg);
    }
  } else if (al_truthy(xalListAllP(
    ((x) => {
      return xalT18aBindOkP(x);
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
function xalT18aNest(gs: unknown, dflt: unknown, inner: unknown): unknown {
  if ((gs === null)) {
    return inner;
  } else {
    return [sym("if"), [sym("null"), head(gs)], dflt, xalT18aNest(tail(gs), dflt, inner)];
  }
}

/** `let` binding each user binder (exactly as written, typed or not) to its gensym. */
// local
function xalT18aUserLet(bs: unknown, gs: unknown, body: unknown): unknown {
  return [sym("let"), xalT18aZipBinds(bs, gs, null), body];
}

/** Pair binders with gensyms: `((lhs1 g1) ...)`. */
// local
function xalT18aZipBinds(bs: unknown, gs: unknown, acc: unknown): unknown {
  if (((bs === null) || (gs === null))) {
    return reverse(acc);
  } else {
    return xalT18aZipBinds(tail(bs), tail(gs), cons([head(head(bs)), head(gs)], acc));
  }
}

/**
 * Lower `(if-some binds then else)`: one else, no capture, every binder re-narrowed before `then` (exact: a later
 * gensym is non-nil only when every earlier one was).
 */
// local
function xalT18aLowerSome(bs: unknown, then: unknown, els: unknown, d: bigint): unknown {
  const gs = xalT18aGens(xalProperListLen(bs), d, 0n, null);
  const inits = xalT18aInitsFull(bs, gs, null, null);
  const lastG = head(reverse(gs));
  const body = xalT18aNest(reverse(tail(reverse(gs))), els, xalT18aUserLet(bs, gs, then));
  return [sym("let*"), inits, [sym("if"), [sym("null"), lastG], els, body]];
}

/** Gensyms g0 .. g(n-1) at depth `d`. */
// local
function xalT18aGens(n: bigint, d: bigint, i: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xalT18aGens(n, d, al_wrap((i + 1n)), cons(xalT18aGs(d, i), acc));
  }
}

/** Initializers with each earlier binder in scope: `(gi (if (null g1) nil ... (let ((b1 g1) ...) ei)))`. */
// local
function xalT18aInitsFull(bs: unknown, gs: unknown, pbs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return reverse(acc);
  } else {
    const pgs = xalT18aTaken(gs, xalProperListLen(pbs));
    const e = head(tail(head(bs)));
    const init = ((pbs === null) ? e : xalT18aNest(pgs, null, xalT18aUserLet(reverse(pbs), pgs, e)));
    return xalT18aInitsFull(tail(bs), gs, cons(head(bs), pbs), cons([nth(xalProperListLen(pbs), gs), init], acc));
  }
}

/** First `n` elements of a list. */
// local
function xalT18aTaken(xs: unknown, n: bigint): unknown {
  if (((n <= 0n) || (!pairp(xs)))) {
    return null;
  } else {
    return cons(head(xs), xalT18aTaken(tail(xs), al_wrap((n - 1n))));
  }
}

/** `(progn body ...)` or nil for an empty body. */
// local
function xalT18aProgn(body: unknown): unknown {
  if ((body === null)) {
    return null;
  } else {
    return cons(sym("progn"), body);
  }
}

/** Lower one binding form (contract section 5), with the expander's diagnostics. */
// local
function xalT18aLowerBform(e: unknown, d: bigint): unknown {
  const s = xalT18aNm(head(e));
  const n = xalProperListLen(e);
  if (al_equal(s, "if-some")) {
    if ((n < 3n)) {
      return cons(null, "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
    } else if ((n > 4n)) {
      return cons(null, "if-some: expected at most 1 else expression");
    } else {
      return xalLetOk(
        (bs(xalT18aParseBinds(nth(1n, e), "if-some")))(),
        cons(true, xalT18aLowerSome(bs, nth(2n, e), ((n === 4n) ? nth(3n, e) : null), d))
      );
    }
  } else if (al_equal(s, "when-some")) {
    if ((n < 2n)) {
      return cons(null, "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
    } else {
      return xalLetOk(
        (bs(xalT18aParseBinds(nth(1n, e), "when-some")))(),
        cons(true, xalT18aLowerSome(bs, xalT18aProgn(tail(tail(e))), null, d))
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
        [sym("match"), nth(2n, e), [nth(1n, e), xalT18aProgn(tail(tail(tail(e))))], [sym("_"), null]]
      );
    }
  }
}

/** Pattern rewrite result: `(vec t pattern defaults)` with defaults in written order, or `(vec nil msg nil)`. */
// local
function xalT18aPr(p: unknown, ds: unknown): unknown {
  return [true, p, ds];
}

/** Failure result of the pattern rewrite. */
// local
function xalT18aPbad(msg: string): unknown {
  return [null, msg, null];
}

/** The malformed-field diagnostic. */
// local
function xalT18aBadField(it: unknown): unknown {
  return xalT18aPbad(("Match error: malformed record field pattern " + formatSexp(it) + ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"));
}

/** The pun / defaulted-binder diagnostic for a `t` or `nil` binder. */
// local
function xalT18aTnilErr(it: unknown, k: string, nm: string): unknown {
  return xalT18aPbad(("Match error: record pattern pun " + formatSexp(it) + " cannot bind " + nm + "; write (" + k + " name)"));
}

/** `t` or `nil` (also spelled as symbols), the literals that may never bind. */
// local
function xalT18aTnilP(x: unknown): boolean {
  return (
    al_bool((x === null)) ||
    (al_eq(x, true) || (al_equal(xalT18aNm(x), "t") || al_equal(xalT18aNm(x), "nil")))
  );
}

/** Split record items into `(fields . open-p)`, or nil when an `&open` is not last. */
// local
function xalT18aRecItems(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(acc), null);
  } else if (al_equal(xalT18aNm(head(xs)), "&open")) {
    if ((tail(xs) === null)) {
      return cons(reverse(acc), true);
    } else {
      return null;
    }
  } else {
    return xalT18aRecItems(tail(xs), cons(head(xs), acc));
  }
}

/** Parse one field item into `(vec t (key mode sub dflt))` (mode `req`, `opt` or `dflt`), or a failure. */
// local
function xalT18aParseField(it: unknown): unknown {
  if ((!(pairp(it) && al_truthy(xalProperListP(it))))) {
    return xalT18aBadField(it);
  } else {
    const k = head(it);
    const ks = xalT18aNm(k);
    const n = xalProperListLen(it);
    const opt2 = (al_bool((n >= 2n)) && al_equal(xalT18aNm(nth(1n, it)), ":opt"));
    if ((!al_truthy(xalT15KwP(k)))) {
      return xalT18aPbad(("Match error: record pattern key must be a keyword symbol, got " + formatSexp(k)));
    } else if ((n === 1n)) {
      const nm = al_sub(ks, 1n, al_len(ks));
      if ((al_equal(nm, "t") || al_equal(nm, "nil"))) {
        return xalT18aTnilErr(it, ks, nm);
      } else {
        return [true, [ks, sym("req"), stringToSymbol(nm), null], null];
      }
    } else if (((n === 2n) && (!al_truthy(opt2)))) {
      return [true, [ks, sym("req"), nth(1n, it), null], null];
    } else if (((n === 3n) && al_truthy(opt2))) {
      return [true, [ks, sym("opt"), nth(2n, it), null], null];
    } else if (((n === 4n) && al_truthy(opt2))) {
      const x = nth(2n, it);
      if (al_truthy(xalT18aTnilP(x))) {
        return xalT18aTnilErr(it, ks, ((x === null) ? "nil" : xalT18aNm(x)));
      } else if (symbolp(x)) {
        return [true, [ks, sym("dflt"), x, nth(3n, it)], null];
      } else {
        return xalT18aPbad(("Match error: record pattern default for " + ks + " needs a binder or _ (a refutable pattern cannot follow a default)"));
      }
    } else {
      return xalT18aBadField(it);
    }
  }
}

/**
 * A literal sub-pattern of a record field becomes a class test followed by the literal, the same runtime test,
 * so the model never compares an unvalidated map value against a literal directly.
 */
// local
function xalT18aLitLower(p: unknown): unknown {
  if (stringp(p)) {
    return [sym("__xt18a_ty"), [sym("quote"), sym("str")], p];
  } else if (numberp(p)) {
    return [
      sym("__xt18a_ty"),
      [
        sym("quote"),
        (((p >= -1152921504606846976n) && (p <= 1152921504606846975n)) ? sym("i64") : sym("int"))
      ],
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
function xalT18aRwFields(its: unknown, inor: boolean, seen: unknown, ds: unknown, acc: unknown): unknown {
  if ((its === null)) {
    return [true, reverse(acc), ds];
  } else {
    const fr = xalT18aParseField(head(its));
    if ((al_at(fr, 0n) === null)) {
      return fr;
    } else {
      const f = al_at(fr, 1n);
      const k = nth(0n, f);
      const mode = nth(1n, f);
      if (seen.has(k)) {
        return xalT18aPbad(("Match error: duplicate record pattern key " + k));
      } else if ((al_truthy(inor) && al_eq(mode, sym("dflt")))) {
        return xalT18aPbad("Match error: record pattern defaults are not allowed inside an or pattern");
      } else if (al_eq(mode, sym("dflt"))) {
        const enc = [
          sym("__xt18a_f"),
          [sym("quote"), [stringToSymbol(k), sym("dflt"), xalProperListLen(ds)]],
          nth(2n, f)
        ];
        return xalT18aRwFields(tail(its), inor, mapPut(seen, k, true), xalAppendFast(ds, [nth(3n, f)]), cons(enc, acc));
      } else {
        const sr = xalT18aRwPat(nth(2n, f), inor, ds);
        if ((al_at(sr, 0n) === null)) {
          return sr;
        } else {
          return xalT18aRwFields(tail(its), inor, mapPut(seen, k, true), al_at(sr, 2n), cons(
            [sym("__xt18a_f"), [sym("quote"), [stringToSymbol(k), mode, 0n]], xalT18aLitLower(al_at(sr, 1n))],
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
function xalT18aRwPat(p: unknown, inor: boolean, ds: unknown): unknown {
  const hn = ((pairp(p) && al_truthy(xalProperListP(p))) ? xalT18aNm(head(p)) : "");
  if (al_equal(hn, "")) {
    return xalT18aPr(p, ds);
  } else if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit") || al_equal(hn, "__xan_float"))) {
    return xalT18aPr(p, ds);
  } else if (al_equal(hn, "record")) {
    const ir = xalT18aRecItems(tail(p), null);
    if ((ir === null)) {
      return xalT18aPbad("Match error: &open must end a record pattern");
    } else {
      const fr = xalT18aRwFields(head(ir), inor, new Map(), ds, null);
      if ((al_at(fr, 0n) === null)) {
        return fr;
      } else {
        return xalT18aPr(cons(
          sym("__xt18a_rec"),
          cons([sym("quote"), [(al_truthy(tail(ir)) ? sym("open") : sym("closed"))]], al_at(fr, 1n))
        ), al_at(fr, 2n));
      }
    }
  } else if (al_equal(hn, ":")) {
    if ((!(xalProperListLen(p) === 3n))) {
      return xalT18aPbad(("Match error: type pattern expects (: pattern type), got " + formatSexp(p)));
    } else {
      const sr = xalT18aRwPat(nth(1n, p), inor, ds);
      if ((al_at(sr, 0n) === null)) {
        return sr;
      } else {
        return xalT18aPr([sym("__xt18a_ty"), [sym("quote"), nth(2n, p)], al_at(sr, 1n)], al_at(sr, 2n));
      }
    }
  } else {
    const ar = xalT18aRwPatList(tail(p), (al_truthy(inor) ? inor : al_equal(hn, "or")), ds, null);
    if ((al_at(ar, 0n) === null)) {
      return ar;
    } else {
      return xalT18aPr(cons(head(p), al_at(ar, 1n)), al_at(ar, 2n));
    }
  }
}

/** Rewrite a list of sub-patterns left to right. */
// local
function xalT18aRwPatList(ps: unknown, inor: boolean, ds: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return [true, reverse(acc), ds];
  } else {
    const r = xalT18aRwPat(head(ps), inor, ds);
    if ((al_at(r, 0n) === null)) {
      return r;
    } else {
      return xalT18aRwPatList(tail(ps), inor, al_at(r, 2n), cons(al_at(r, 1n), acc));
    }
  }
}

/** Binder-like symbols of a rewritten pattern (every non-head symbol outside quoted data). */
// local
function xalT18aPatSyms(p: unknown, acc: unknown): unknown {
  if ((symbolp(p) && (!(p === null)))) {
    return cons(p, acc);
  } else if ((!(pairp(p) && al_truthy(xalProperListP(p))))) {
    return acc;
  } else if (al_eq(head(p), sym("quote"))) {
    return acc;
  } else {
    return xalT18aPatSymsList(tail(p), acc);
  }
}

/** xal-t18a-pat-syms over a list. */
// local
function xalT18aPatSymsList(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    return xalT18aPatSymsList(tail(ps), xalT18aPatSyms(head(ps), acc));
  }
}

/** First symbol of an expression (outside quoted data) that is in `names`, or nil. */
// local
function xalT18aMentions(stk: unknown, names: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (pairp(head(stk))) {
    if (al_eq(head(head(stk)), sym("quote"))) {
      return xalT18aMentions(tail(stk), names);
    } else {
      return xalT18aMentions(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), names);
    }
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    (!(al_eq(head(stk), sym("_")))) &&
    al_truthy(member(head(stk), names)))) {
    return head(stk);
  } else {
    return xalT18aMentions(tail(stk), names);
  }
}

/** True for a rewritten record or type pattern head. */
export function xalT18aNewPatP(p: unknown): boolean {
  return (pairp(p) && (al_eq(head(p), sym("__xt18a_rec")) || al_eq(head(p), sym("__xt18a_ty"))));
}

/**
 * Rewrite one match clause, returning `(vec t clause typed-p)`: the pattern is re-encoded, the guard and body
 * rewritten, and the arm's defaults moved into a synthetic `:when (__xt18a_dg (__xt18a_ds d ...) guard)`.
 */
// local
function xalT18aDxArm(cl: unknown, d: bigint): unknown {
  const sr = xalSplitMatchClause(cl);
  if ((al_at(sr, 0n) === null)) {
    return [true, cl, null];
  } else {
    const pr = xalT18aRwPat(al_at(sr, 1n), null, null);
    if ((al_at(pr, 0n) === null)) {
      return pr;
    } else {
      const ds = al_at(pr, 2n);
      const hit = xalT18aMentions([ds], xalT18aPatSyms(al_at(pr, 1n), null));
      if ((!(hit === null))) {
        return xalT18aPbad(("Unmodelled record pattern default: a default names " + al_str(hit) + ", a binder of its own arm (a default sees only the scope enclosing the match)"));
      } else {
        return xalT18aArmOut(al_at(pr, 1n), ds, sr, d);
      }
    }
  }
}

/** Rewrite the guard, body and defaults of a clause and assemble it. */
// local
function xalT18aArmOut(pat: unknown, ds: unknown, sr: unknown, d: bigint): unknown {
  const gr = (al_truthy(al_at(sr, 2n)) ? xalT18aDx(al_at(sr, 3n), d) : cons(true, true));
  const br = xalT18aDxList(al_at(sr, 4n), d, null);
  const dr = xalT18aDxList(ds, d, null);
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
      xalT18aNewPatP(pat)
    ];
  }
}

/**
 * Rewrite every arm; a typed match (a top-level record or type arm) gains the `__xt18a_end` arm that models its
 * runtime `Match failure` fallthrough.
 */
// local
function xalT18aDxArms(cls: unknown, d: bigint, typed: boolean, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return cons(true, reverse((al_truthy(typed) ? cons([sym("__xt18a_end"), null], acc) : acc)));
  } else {
    const r = xalT18aDxArm(head(cls), d);
    if ((al_at(r, 0n) === null)) {
      return cons(null, al_at(r, 1n));
    } else {
      return xalT18aDxArms(tail(cls), d, (al_truthy(typed) ? typed : al_at(r, 2n)), cons(al_at(r, 1n), acc));
    }
  }
}

/**
 * `match`: scrutinee and arms rewritten; the top-level literal arms of a typed match become class tests followed
 * by the literal (the same runtime test), so a `nil` or string arm also works on a union scrutinee.
 */
// local
function xalT18aDxMatch(e: unknown, d: bigint): unknown {
  if ((!pairp(tail(e)))) {
    return cons(true, e);
  } else {
    return xalLetOk(
      (s(xalT18aDx(head(tail(e)), d)))(cls(xalT18aDxArms(tail(tail(e)), d, null, null))),
      cons(
        true,
        cons(
          sym("match"),
          cons(
            s,
            (
              al_truthy(xalT18aTypedClsP(cls))
                ? xalListMap(
                  ((cl) => {
                    return xalT18aLowerTop(cl);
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
function xalT18aVariants(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else if ((!(pairp(head(forms)) && pairp(tail(head(forms)))))) {
    return xalT18aVariants(tail(forms), acc);
  } else if (al_equal(xalT18aNm(head(head(forms))), "module")) {
    return xalT18aVariants(tail(forms), xalT18aVariants(tail(tail(head(forms))), acc));
  } else if (al_equal(xalT18aNm(head(head(forms))), "data")) {
    const dn = (pairp(head(tail(head(forms)))) ? head(head(tail(head(forms)))) : head(tail(head(forms))));
    return xalT18aVariants(tail(forms), xalT18aPutVariants(tail(tail(head(forms))), dn, acc));
  } else {
    return xalT18aVariants(tail(forms), acc);
  }
}

/** Record the variants of one data declaration. */
// local
function xalT18aPutVariants(vs: unknown, dn: unknown, acc: unknown): unknown {
  if ((!pairp(vs))) {
    return acc;
  } else if (pairp(head(vs))) {
    return xalT18aPutVariants(tail(vs), dn, mapPut(acc, head(head(vs)), dn));
  } else if (symbolp(head(vs))) {
    return xalT18aPutVariants(tail(vs), dn, mapPut(acc, head(vs), dn));
  } else {
    return xalT18aPutVariants(tail(vs), dn, acc);
  }
}

/** Data type of a top-level variant arm pattern, or nil. */
// local
function xalT18aArmData(pat: unknown, vars: unknown): unknown {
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
function xalT18aAdtTypedP(cls: unknown, vars: unknown): boolean {
  const ds = xalT18aFilter(((x) => {
    return al_bool((!(x === null)));
  }), xalT18aMap(((cl) => {
    if (pairp(cl)) {
      return xalT18aArmData(head(cl), vars);
    } else {
      return null;
    }
  }), cls));
  return (
    (!(ds === null))
      ? al_or(
        xalT18aAnyP(((cl) => {
          return (pairp(cl) && al_bool((head(cl) === null)));
        }), cls),
        () => xalT18aAnyP(((d) => {
          return al_bool((!(al_eq(d, head(ds)))));
        }), ds)
      )
      : null
  );
}

/**
 * Second pass over the rewritten program: matches typed by their variant arms gain the fallthrough arm, and in every
 * typed match a variant arm first tests its data type (so it reads from a value narrowed to that type).
 */
// local
function xalT18aAdtPass(e: unknown, vars: unknown): unknown {
  if ((!(pairp(e) && al_truthy(xalProperListP(e))))) {
    return e;
  } else if (al_eq(head(e), sym("quote"))) {
    return e;
  } else if ((al_eq(head(e), sym("match")) && pairp(tail(e)))) {
    const cls = xalT18aMap(((cl) => {
      if (pairp(cl)) {
        return cons(head(cl), xalT18aAdtPass(tail(cl), vars));
      } else {
        return cl;
      }
    }), tail(tail(e)));
    const typed = al_or(xalT18aTypedClsP(cls), () => xalT18aAdtTypedP(cls, vars));
    const cls2 = ((!al_truthy(typed)) ? cls : (al_truthy(xalT18aTypedClsP(cls)) ? cls : xalAppendFast(
      xalT18aMap(((cl) => {
        return xalT18aLowerTop(cl);
      }), cls),
      [[sym("__xt18a_end"), null]]
    )));
    return cons(
      sym("match"),
      cons(
        xalT18aAdtPass(head(tail(e)), vars),
        (
          al_truthy(typed)
            ? xalT18aMap(((cl) => {
              return xalT18aWrapVariant(cl, vars);
            }), cls2)
            : cls2
        )
      )
    );
  } else {
    return xalT18aMap(((x) => {
      return xalT18aAdtPass(x, vars);
    }), e);
  }
}

/** A variant arm of a typed match tests its data type first: `(__xt18a_ty (quote D) pattern)`. */
// local
function xalT18aWrapVariant(cl: unknown, vars: unknown): unknown {
  const d = (pairp(cl) ? xalT18aArmData(head(cl), vars) : null);
  if ((d === null)) {
    return cl;
  } else {
    return cons([sym("__xt18a_ty"), [sym("quote"), d], head(cl)], tail(cl));
  }
}

/** Lower the literal pattern of one clause (the `__xt18a_end` marker and non-literals are kept). */
// local
function xalT18aLowerTop(cl: unknown): unknown {
  if ((pairp(cl) && (!(al_eq(head(cl), sym("__xt18a_end")))))) {
    return cons(xalT18aLitLower(head(cl)), tail(cl));
  } else {
    return cl;
  }
}

/**
 * Type context of the pre-pass: `(vec aliases nominals)` over every declaration in the program (modules included):
 * plain aliases map a name to its body, nominals map a struct or data name to its type-parameter count.
 */
// local
function xalT18aTyCtx(forms: unknown, aliases: unknown, noms: unknown): unknown {
  if ((!pairp(forms))) {
    return [aliases, noms];
  } else if ((!(pairp(head(forms)) && pairp(tail(head(forms)))))) {
    return xalT18aTyCtx(tail(forms), aliases, noms);
  } else {
    const f = head(forms);
    const hd = xalT18aNm(head(f));
    const nm = (pairp(head(tail(f))) ? head(head(tail(f))) : head(tail(f)));
    const np = (pairp(head(tail(f))) ? xalProperListLen(tail(head(tail(f)))) : 0n);
    if (al_equal(hd, "module")) {
      const c = xalT18aTyCtx(tail(tail(f)), aliases, noms);
      return xalT18aTyCtx(tail(forms), al_at(c, 0n), al_at(c, 1n));
    } else if ((al_equal(hd, "type") && symbolp(head(tail(f))) && pairp(tail(tail(f))))) {
      return xalT18aTyCtx(tail(forms), mapPut(aliases, xalT18aNm(head(tail(f))), (aliases.has(xalT18aNm(head(tail(f)))) ? sym("__xt18a_dup") : nth(2n, f))), noms);
    } else if (al_truthy(member(hd, ["struct", "defstruct", "data"]))) {
      return xalT18aTyCtx(tail(forms), aliases, mapPut(noms, xalT18aNm(nm), np));
    } else {
      return xalT18aTyCtx(tail(forms), aliases, noms);
    }
  }
}

/** Builtin type names a type pattern tests directly. */
// local
function xalT18aBuiltinTyP(s: string): boolean {
  return al_bool((!(member(
    s,
    [
      "i64",
      "fixnum",
      "int",
      "integer",
      "num",
      "number",
      "f64",
      "float",
      "str",
      "string",
      "sym",
      "symbol",
      "bool",
      "boolean",
      "any",
      "val",
      "list",
      "vec",
      "vector",
      "map",
      "i64-vec",
      "i32-vec",
      "u8-vec",
      "f32-vec",
      "f64-vec"
    ]
  ) === null)));
}

/**
 * Expand and check a type pattern's type: `(cons t type)` over builtins, 0-arity declared nominals, quoted symbols
 * and the `?` / `or` / container forms, or the fail-closed diagnostic.
 */
// local
function xalT18aTyExp(ty: unknown, ctx: unknown, tps: unknown, depth: bigint): unknown {
  const s = xalT18aNm((pairp(ty) ? head(ty) : ty));
  if ((depth > 16n)) {
    return cons(null, ("Match error: type pattern cannot test " + formatSexp(ty)));
  } else if ((ty === null)) {
    return cons(true, null);
  } else if (symbolp(ty)) {
    if (al_truthy(xalT18aBuiltinTyP(s))) {
      return cons(true, ty);
    } else if (al_truthy(member(s, ["fn", "function", "slice", "pid", "future", "strbuf", "pvec"]))) {
      return cons(null, ("Unmodelled type pattern " + formatSexp(ty)));
    } else if (al_truthy(member(ty, tps))) {
      return cons(null, ("Match error: type pattern cannot test " + formatSexp(ty)));
    } else if ((al_at(ctx, 1n)).has(s)) {
      if ((((al_at(ctx, 1n)).get(s) ?? null) === 0n)) {
        return cons(true, ty);
      } else {
        return cons(null, ("Unmodelled type pattern " + formatSexp(ty)));
      }
    } else if ((al_at(ctx, 0n)).has(s)) {
      return xalT18aAliasExp(ty, ((al_at(ctx, 0n)).get(s) ?? null), ctx, tps, depth);
    } else {
      return cons(null, ("Match error: type pattern cannot test " + formatSexp(ty)));
    }
  } else if ((!(pairp(ty) && al_truthy(xalProperListP(ty))))) {
    return cons(null, ("Match error: type pattern cannot test " + formatSexp(ty)));
  } else if ((al_equal(s, "quote") &&
    (xalProperListLen(ty) === 2n) &&
    (al_eq(head(tail(ty)), true) || al_truthy(xalT18aNameSymP(head(tail(ty))))))) {
    return cons(true, ty);
  } else if ((al_equal(s, "?") && (xalProperListLen(ty) === 2n))) {
    return xalLetOk(
      (x(xalT18aTyExp(head(tail(ty)), ctx, tps, al_wrap((depth + 1n)))))(),
      cons(true, [sym("?"), x])
    );
  } else if ((al_equal(s, "or") && (xalProperListLen(ty) >= 3n))) {
    return xalLetOk((xs(xalT18aTyExpList(tail(ty), ctx, tps, depth, null)))(), cons(true, cons(sym("or"), xs)));
  } else if (al_truthy(member(s, ["list", "vec", "tuple", "map"]))) {
    return cons(true, (al_equal(s, "tuple") ? sym("vec") : stringToSymbol(s)));
  } else {
    return cons(null, ("Unmodelled type pattern " + formatSexp(ty)));
  }
}

/** xal-t18a-ty-exp over the members of an `or` type. */
// local
function xalT18aTyExpList(tys: unknown, ctx: unknown, tps: unknown, depth: bigint, acc: unknown): unknown {
  if ((tys === null)) {
    return cons(true, reverse(acc));
  } else {
    return xalLetOk(
      (x(xalT18aTyExp(head(tys), ctx, tps, al_wrap((depth + 1n)))))(),
      xalT18aTyExpList(tail(tys), ctx, tps, depth, cons(x, acc))
    );
  }
}

/**
 * Expand an alias body: a record or refined alias fails closed (a pattern tests only the runtime class, and
 * alien-lean models record shapes only at typed boundaries), an ambiguous alias cannot be tested.
 */
// local
function xalT18aAliasExp(ty: unknown, body: unknown, ctx: unknown, tps: unknown, depth: bigint): unknown {
  const bh = (pairp(body) ? xalT18aNm(head(body)) : "");
  if (al_eq(body, sym("__xt18a_dup"))) {
    return cons(null, ("Match error: type pattern cannot test " + formatSexp(ty)));
  } else if ((al_equal(bh, "record") || al_equal(bh, "!record"))) {
    return cons(null, ("Unmodelled type pattern " + formatSexp(ty)));
  } else if ((pairp(body) &&
    (xalProperListLen(body) >= 3n) &&
    symbolp(head(tail(body))) &&
    (!(al_truthy(member(
      bh,
      ["or", "?", "list", "vec", "tuple", "map", "quote", "fn", "pid", "future", "pvec", "pair"]
    )))))) {
    return cons(null, ("Unmodelled type pattern " + formatSexp(ty)));
  } else {
    const r = xalT18aTyExp(body, ctx, tps, al_wrap((depth + 1n)));
    if (al_truthy(head(r))) {
      return r;
    } else if (al_truthy(xalStrContainsP(tail(r), "Unmodelled"))) {
      return cons(null, ("Unmodelled type pattern " + formatSexp(ty)));
    } else {
      return r;
    }
  }
}

/** Type parameters a definition header declares (keywords such as `:where` and constraint lists excluded). */
// local
function xalT18aDefTps(f: unknown): unknown {
  if ((pairp(tail(f)) && pairp(head(tail(f))))) {
    return xalT18aFilterSyms(tail(head(tail(f))), null);
  } else {
    return null;
  }
}

/** Plain symbols of a header tail, stopping at the first keyword. */
// local
function xalT18aFilterSyms(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else if (al_truthy(xalT15KwP(head(xs)))) {
    return reverse(acc);
  } else if (al_truthy(xalT18aNameSymP(head(xs)))) {
    return xalT18aFilterSyms(tail(xs), cons(head(xs), acc));
  } else {
    return xalT18aFilterSyms(tail(xs), acc);
  }
}

/** Prepend reversed list `rxs` onto `tail`, preserving improper dotted tails without tripping list guards. */
// local
function xalT18aRevOnto(rxs: unknown, tail_2: unknown): unknown {
  if ((rxs === null)) {
    return tail_2;
  } else {
    return xalT18aRevOnto(tail(rxs), cons(head(rxs), tail_2));
  }
}

/**
 * Rewrite every type pattern's type (inside its quote) through xal-t18a-ty-exp, tracking the enclosing type
 * parameters; returns `(cons t forms)` or the first diagnostic.
 */
// local
function xalT18aTyPass(e: unknown, ctx: unknown, tps: unknown, acc: unknown): unknown {
  if ((!pairp(e))) {
    return cons(true, xalT18aRevOnto(acc, e));
  } else {
    return xalLetOk((x(xalT18aTyNode(head(e), ctx, tps)))(), xalT18aTyPass(tail(e), ctx, tps, cons(x, acc)));
  }
}

/** One node of xal-t18a-ty-pass. */
// local
function xalT18aTyNode(e: unknown, ctx: unknown, tps: unknown): unknown {
  if ((!pairp(e))) {
    return cons(true, e);
  } else if (al_eq(head(e), sym("quote"))) {
    return cons(true, e);
  } else if ((al_eq(head(e), sym("__xt18a_ty")) && (xalProperListLen(e) === 3n))) {
    return xalLetOk(
      (ty(xalT18aTyExp(head(tail(head(tail(e)))), ctx, tps, 0n)))(p(xalT18aTyNode(nth(2n, e), ctx, tps))),
      cons(true, [sym("__xt18a_ty"), [sym("quote"), ty], p])
    );
  } else if (al_truthy(xalT15cDefHeadP(head(e)))) {
    return xalT18aTyPass(e, ctx, xalAppendFast(xalT18aDefTps(e), tps), null);
  } else {
    return xalT18aTyPass(e, ctx, tps, null);
  }
}

/** True for a pattern encoding this shard emits. */
export function xalT18aPatP(pat: unknown): boolean {
  return (pairp(pat) && (al_eq(head(pat), sym("__xt18a_rec")) || al_eq(head(pat), sym("__xt18a_ty"))));
}

/** Lean key of a record field key symbol. */
// local
function xalT18aKey(k: unknown): string {
  return ("(AVal.sym " + xalLeanStr(stringDowncase(al_str(k))) + ")");
}

/** `(aMapGet sv key)`, a field's value (nil when the key is absent). */
// local
function xalT18aGet(sv: string, k: unknown): string {
  return ("(aMapGet " + sv + " " + xalT18aKey(k) + ")");
}

/** `(aMapHasB sv key)`, a field's presence. */
// local
function xalT18aHas(sv: string, k: unknown): string {
  return ("(aMapHasB " + sv + " " + xalT18aKey(k) + ")");
}

/** The field specs `(k mode idx sub)` of a record pattern encoding. */
// local
function xalT18aFields(pat: unknown): unknown {
  return xalListMap(
    ((f) => {
      const sp = head(tail(head(tail(f))));
      return [nth(0n, sp), nth(1n, sp), nth(2n, sp), nth(2n, f)];
    }),
    tail(tail(pat))
  );
}

/** Lean `Option Bool` test of a type pattern's runtime class (contract section 3); `i64` is aIsFix61, never `int`. */
export function xalT18aTyTest(ty: unknown, sv: string, vmap: unknown, smap: unknown): unknown {
  const s = xalT18aNm(ty);
  if ((ty === null)) {
    return ("(some (decide (" + sv + " = AVal.nil)))");
  } else if ((al_equal(s, "i64") || al_equal(s, "fixnum"))) {
    return ("(some (aTruth (aIsFix61 " + sv + ")))");
  } else if ((al_equal(s, "int") || al_equal(s, "integer"))) {
    return ("(some (aIsInt " + sv + "))");
  } else if ((al_equal(s, "num") || al_equal(s, "number"))) {
    return ("(some (aIsNum " + sv + "))");
  } else if ((al_equal(s, "f64") || al_equal(s, "float"))) {
    return ("(some (aIsFloat " + sv + "))");
  } else if ((al_equal(s, "str") || al_equal(s, "string"))) {
    return ("(some (aIsStr " + sv + "))");
  } else if ((al_equal(s, "sym") || al_equal(s, "symbol"))) {
    return ("(some (aIsSym " + sv + "))");
  } else if ((al_equal(s, "bool") || al_equal(s, "boolean"))) {
    return ("(some (decide (" + sv + " = aTrue) || decide (" + sv + " = AVal.nil)))");
  } else if ((al_equal(s, "any") || al_equal(s, "val"))) {
    return "(some true)";
  } else if (al_equal(s, "list")) {
    return ("(some (aIsList " + sv + "))");
  } else if ((al_equal(s, "vec") || al_equal(s, "vector"))) {
    return ("(some (aTruth (aVecP " + sv + ")))");
  } else if (al_equal(s, "map")) {
    return ("(some (aTruth (aMapP " + sv + ")))");
  } else if (al_truthy(member(s, ["i64-vec", "i32-vec", "u8-vec", "f32-vec", "f64-vec"]))) {
    return ("(some (aTruth (" + tail(assoc(
      s,
      [
        cons("i64-vec", "aI64VecP"),
        cons("i32-vec", "aI32VecP"),
        cons("u8-vec", "aU8VecP"),
        cons("f32-vec", "aF32VecP"),
        cons("f64-vec", "aF64VecP")
      ]
    )) + " " + sv + ")))");
  } else if (pairp(ty)) {
    return xalT18aTyTestForm(ty, sv, vmap, smap);
  } else if (((!(smap === null)) && smap.has(ty))) {
    return ("(some (" + xalStructGuardPred(ty, (smap.get(ty) ?? null)) + " " + sv + "))");
  } else if ((!(xalT18aVariantTags(ty, vmap) === null))) {
    return ("(some (" + xalJoin(
      xalListMap(
        ((tg) => {
          return ("aIsDataTag " + xalLeanStr(tg) + " " + sv);
        }),
        xalT18aVariantTags(ty, vmap)
      ),
      " || "
    ) + "))");
  } else {
    return "none";
  }
}

/** Compound type tests: a quoted symbol, `(? T)` and `(or T ...)`. */
// local
function xalT18aTyTestForm(ty: unknown, sv: string, vmap: unknown, smap: unknown): unknown {
  const s = xalT18aNm(head(ty));
  if (al_equal(s, "quote")) {
    return ("(some (decide (" + sv + " = " + xalEmitDatum(head(tail(ty))) + ")))");
  } else if (al_equal(s, "?")) {
    return ("(aPatOr (some (decide (" + sv + " = AVal.nil))) " + xalT18aTyTest(head(tail(ty)), sv, vmap, smap) + ")");
  } else if (al_equal(s, "or")) {
    const ts = xalListMap(
      ((x) => {
        return xalT18aTyTest(x, sv, vmap, smap);
      }),
      tail(ty)
    );
    return xalFoldLeft("aPatOr", tail(ts), head(ts));
  } else {
    return "none";
  }
}

/** Data tags of every variant of data type `d` (by its declared name), or nil when `d` is not a data type. */
// local
function xalT18aVariantTags(d: unknown, vmap: unknown): unknown {
  if ((vmap === null)) {
    return null;
  } else {
    return xalT18aVtagsLoop(mapKeys(vmap), vmap, xalT18aNm(d), null);
  }
}

/** Loop of xal-t18a-variant-tags. */
// local
function xalT18aVtagsLoop(ks: unknown, vmap: unknown, dn: string, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const vi = (vmap.get(head(ks)) ?? null);
    return xalT18aVtagsLoop(tail(ks), vmap, dn, (
      al_equal(xalT18aNm(al_at(vi, 0n)), dn)
        ? cons(xalDataTag(al_at(vi, 0n), al_at(vi, 1n)), acc)
        : acc
    ));
  }
}

/** Conditions of a record or type pattern, appended to the reversed accumulator like xal-aval-pat-conds. */
export function xalT18aPatConds(pat: unknown, sv: string, vmap: unknown, smap: unknown, acc: unknown): unknown {
  if (al_eq(head(pat), sym("__xt18a_ty"))) {
    return xalAvalPatConds(
      nth(2n, pat),
      sv,
      vmap,
      smap,
      cons(xalT18aTyTest(head(tail(head(tail(pat)))), sv, vmap, smap), acc)
    );
  } else {
    const fs = xalT18aFields(pat);
    const acc1 = xalT18aFieldConds(fs, sv, vmap, smap, cons(("(some (aTruth (aMapP " + sv + ")))"), acc));
    if (al_eq(head(head(tail(head(tail(pat))))), sym("closed"))) {
      return cons(("(some (decide (aMapLenN " + sv + " = " + xalT18aCount(fs, sv) + ")))"), acc1);
    } else {
      return acc1;
    }
  }
}

/**
 * Field conditions in written order: presence for a required key, the sub-pattern over the value (nil when an
 * optional key is absent), nothing for a defaulted field.
 */
// local
function xalT18aFieldConds(fs: unknown, sv: string, vmap: unknown, smap: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return acc;
  } else {
    const f = head(fs);
    const k = nth(0n, f);
    const mode = nth(1n, f);
    return xalT18aFieldConds(tail(fs), sv, vmap, smap, (al_eq(mode, sym("dflt")) ? acc : (al_eq(mode, sym("req")) ? xalAvalPatConds(
      nth(3n, f),
      xalT18aGet(sv, k),
      vmap,
      smap,
      cons(("(some " + xalT18aHas(sv, k) + ")"), acc)
    ) : xalAvalPatConds(nth(3n, f), xalT18aGet(sv, k), vmap, smap, acc))));
  }
}

/** Number of listed keys present, as a Lean Nat expression (a closed pattern requires it to equal the map's length). */
// local
function xalT18aCount(fs: unknown, sv: string): string {
  if ((fs === null)) {
    return "0";
  } else {
    return xalJoin(
      xalListMap(
        ((f) => {
          return ("(if " + xalT18aHas(sv, head(f)) + " then 1 else 0)");
        }),
        fs
      ),
      " + "
    );
  }
}

/**
 * Bindings of a record or type pattern: field values (a defaulted binder reads the value when present, else the
 * arm's evaluated default `__xal_t18d<i>`).
 */
export function xalT18aPatBinds(pat: unknown, sv: string, vmap: unknown, smap: unknown, bnds: unknown, bvs: unknown): unknown {
  if (al_eq(head(pat), sym("__xt18a_ty"))) {
    return xalAvalPatBinds(nth(2n, pat), sv, vmap, smap, bnds, bvs);
  } else {
    return xalT18aFieldBinds(xalT18aFields(pat), sv, vmap, smap, bnds, bvs);
  }
}

/** Loop of xal-t18a-pat-binds over the fields. */
// local
function xalT18aFieldBinds(fs: unknown, sv: string, vmap: unknown, smap: unknown, bnds: unknown, bvs: unknown): unknown {
  if ((fs === null)) {
    return cons(bnds, bvs);
  } else {
    const f = head(fs);
    const k = nth(0n, f);
    const sub = nth(3n, f);
    if (al_eq(nth(1n, f), sym("dflt"))) {
      return xalT18aFieldBinds(tail(fs), sv, vmap, smap, (
        al_eq(sub, sym("_"))
          ? bnds
          : cons(
            cons(
              xalLeanVar(sub),
              ("(if " + xalT18aHas(sv, k) + " then " + xalT18aGet(sv, k) + " else __xal_t18d" + al_str(nth(2n, f)) + ")")
            ),
            bnds
          )
      ), (al_eq(sub, sym("_")) ? bvs : cons(sub, bvs)));
    } else {
      const r = xalAvalPatBinds(sub, xalT18aGet(sv, k), vmap, smap, bnds, bvs);
      return xalT18aFieldBinds(tail(fs), sv, vmap, smap, head(r), tail(r));
    }
  }
}

/** Presence expressions `(idx . has-expr)` of every defaulted field of a pattern, in written depth-first order. */
// local
function xalT18aDfltPresence(pat: unknown, sv: string, vmap: unknown, smap: unknown, acc: unknown): unknown {
  if ((!(pairp(pat) && al_truthy(xalProperListP(pat)) && symbolp(head(pat))))) {
    return acc;
  } else if (al_eq(head(pat), sym("__xt18a_ty"))) {
    return xalT18aDfltPresence(nth(2n, pat), sv, vmap, smap, acc);
  } else if (al_eq(head(pat), sym("__xt18a_rec"))) {
    return xalT18aDfltFields(xalT18aFields(pat), sv, vmap, smap, acc);
  } else if (al_eq(head(pat), sym("quote"))) {
    return acc;
  } else if ((al_eq(head(pat), sym("cons")) && (xalProperListLen(pat) === 3n))) {
    return xalT18aDfltPresence(nth(2n, pat), ("(aCdr " + sv + ")"), vmap, smap, xalT18aDfltPresence(nth(1n, pat), ("(aCar " + sv + ")"), vmap, smap, acc));
  } else if (al_eq(head(pat), sym("list"))) {
    return xalT18aDfltPresence(xalDesugarListPat(tail(pat)), sv, vmap, smap, acc);
  } else if (al_eq(head(pat), sym("vec"))) {
    return xalT18aDfltVec(tail(pat), sv, 0n, vmap, smap, acc);
  } else if ((((!(vmap === null)) && vmap.has(head(pat))) || ((!(smap === null)) && smap.has(head(pat))))) {
    return xalT18aDfltVec(tail(pat), sv, 1n, vmap, smap, acc);
  } else {
    return acc;
  }
}

/** xal-t18a-dflt-presence over vector, struct and variant slots. */
// local
function xalT18aDfltVec(ps: unknown, sv: string, i: bigint, vmap: unknown, smap: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    return xalT18aDfltVec(tail(ps), sv, al_wrap((i + 1n)), vmap, smap, xalT18aDfltPresence(head(ps), ("(aVecRef " + sv + " (AVal.int " + al_str(i) + "))"), vmap, smap, acc));
  }
}

/** xal-t18a-dflt-presence over record fields (a nested record's defaults follow its parent field's). */
// local
function xalT18aDfltFields(fs: unknown, sv: string, vmap: unknown, smap: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return acc;
  } else {
    const f = head(fs);
    return xalT18aDfltFields(tail(fs), sv, vmap, smap, (
      al_eq(nth(1n, f), sym("dflt"))
        ? xalAppendFast(acc, [cons(nth(2n, f), xalT18aHas(sv, nth(0n, f)))])
        : xalT18aDfltPresence(nth(3n, f), xalT18aGet(sv, nth(0n, f)), vmap, smap, acc)
    ));
  }
}

/** Synthetic guard carrying an arm's defaults: `(__xt18a_dg (__xt18a_ds d ...) guard)`. */
export function xalT18aDgP(g: unknown): boolean {
  return (
    pairp(g) &&
    (
      al_eq(head(g), sym("__xt18a_dg")) &&
      (pairp(tail(g)) && (pairp(head(tail(g))) && al_eq(head(head(tail(g))), sym("__xt18a_ds"))))
    )
  );
}

/** Clauses this shard emits itself: the typed-match fallthrough marker and arms carrying defaults. */
export function xalT18aClauseP(sr: unknown): boolean {
  return (
    al_eq(al_at(sr, 1n), sym("__xt18a_end"))
      ? true
      : (al_truthy(al_at(sr, 2n)) ? xalT18aDgP(al_at(sr, 3n)) : null)
  );
}

/** A typed match carries the `__xt18a_end` arm. */
export function xalT18aTypedClsP(cls: unknown): boolean {
  if ((!pairp(cls))) {
    return null;
  } else if ((pairp(head(cls)) && al_eq(head(head(cls)), sym("__xt18a_end")))) {
    return true;
  } else {
    return xalT18aTypedClsP(tail(cls));
  }
}

/** Prepare a T18a default-carrying match arm as `(cons cond-str-or-nil arm-body)` without recursing on REST. */
export function xalT18aPrepClause(sr: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown): unknown {
  const pat = al_at(sr, 1n);
  const guard = al_at(sr, 3n);
  const ds = tail(head(tail(guard)));
  const g = nth(2n, guard);
  const body = ((al_at(sr, 4n) === null) ? [null] : al_at(sr, 4n));
  const vmap = xalTenvVmap(tenv);
  const smap = xalTenvSmap(tenv);
  const conds = reverse(xalAvalPatConds(pat, "__xal_m", vmap, smap, null));
  const bres = xalAvalPatBinds(pat, "__xal_m", vmap, smap, null, null);
  const newBvs = xalAppendFast(tail(bres), bvars);
  const iv2 = xalRemoveSyms(tail(bres), intVars);
  const raw = xalEmitProgn(body, nf, iv2, tenv, newBvs);
  const inner = (
    al_eq(g, true)
      ? raw
      : ("(if aTruth " + xalEmitExpr(g, nf, iv2, tenv, newBvs) + " then " + raw + " else __xal_fall ())")
  );
  const arm = xalT18aWrapDflts(xalT18aDfltPresence(pat, "__xal_m", vmap, smap, null), ds, xalAvalWrapBindsRev(head(bres), inner), nf, intVars, tenv, bvars);
  return cons(((conds === null) ? null : xalAvalJoinPatConds(conds)), arm);
}

/**
 * Emit a shard clause: the fallthrough marker yields `AVal.err "Match failure"`; an arm with defaults tests its
 * pattern, then evaluates each absent default in written order in the scope enclosing the match (an `AVal.err`
 * default is the arm's result, never a fallthrough), then binds, then runs the real guard and the body.
 */
export function xalT18aEmitClause(sr: unknown, rest: unknown, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown, isAdt: unknown): unknown {
  if (al_eq(al_at(sr, 1n), sym("__xt18a_end"))) {
    return "(AVal.err \"Match failure\")";
  } else {
    const pr = xalT18aPrepClause(sr, nf, intVars, tenv, bvars);
    const cstr = head(pr);
    const arm = tail(pr);
    const nextStr = xalEmitMatchClauses(rest, nf, intVars, tenv, bvars, isAdt);
    return ("(let __xal_fall := fun (_ : Unit) => " + nextStr + "; " + ((cstr === null) ? arm : xalMatchPatTestAs(cstr, arm, nextStr, "__xal_fall ()")) + ")");
  }
}

/**
 * Wrap an arm in its defaults, first default outermost: `__xal_t18d<i>` is nil when the key is present (the default
 * is never evaluated) and the default's value otherwise; an `AVal.err` default is returned as the arm's result.
 */
// local
function xalT18aWrapDflts(pres: unknown, ds: unknown, inner: string, nf: unknown, intVars: unknown, tenv: unknown, bvars: unknown): string {
  if ((pres === null)) {
    return inner;
  } else {
    const p = head(pres);
    const v = ("__xal_t18d" + al_str(head(p)));
    return ("(let " + v + " := (if " + tail(p) + " then AVal.nil else " + xalEmitExpr(nth(head(p), ds), nf, intVars, tenv, bvars) + "); " + "if aIsErr " + v + " then " + v + " else " + xalT18aWrapDflts(tail(pres), ds, inner, nf, intVars, tenv, bvars) + ")");
  }
}

/** Expression heads of the synthetic default carrier (the purity audit walks their arguments as expressions). */
export function xalT18aExprHeadP(hd: unknown): boolean {
  return (al_eq(hd, sym("__xt18a_dg")) || al_eq(hd, sym("__xt18a_ds")));
}

/** Keep the elements satisfying `pred`. */
// local
function xalT18aFilter(pred: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(pred(head(xs)))) {
    return cons(head(xs), xalT18aFilter(pred, tail(xs)));
  } else {
    return xalT18aFilter(pred, tail(xs));
  }
}

/** True when some element satisfies `pred`. */
// local
function xalT18aAnyP(pred: unknown, xs: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(pred(head(xs)))) {
    return true;
  } else {
    return xalT18aAnyP(pred, tail(xs));
  }
}

/** Untyped map (the pre-pass walks arbitrary source data). */
// local
function xalT18aMap(f: unknown, xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else {
    return cons(f(head(xs)), xalT18aMap(f, tail(xs)));
  }
}

